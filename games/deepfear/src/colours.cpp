// SPDX-License-Identifier: GPL-3.0-only
// The colours of the screens the game loads, kept until they are in place.
//
// When the game opens a screen such as the ITEM menu, it loads the screen's file into one place in work RAM
// (kFileBuffer): the screen's colours first, then its tiles. The tiles go to the video chip at once; the colours are
// added to the list of copies made at the next vertical blank (kQueueTransfer), from where they are in the file.
// Then the game goes on to its next file (the items' pictures), into the same place. A Saturn's drive takes a while
// to find where a new read starts, longer than is left before the vertical blank, so the colours were copied before
// that file came. This port's drive gives the first sector at once, so the copy took the next file's first bytes:
// the menu was drawn in the wrong colours (letters with parts missing, speckled pictures).
//
// So when a copy of colours from that place is added to the list, they are kept here. Once the vertical blank has
// made its copies (kAfterCopies, called by its handler straight after), they are put in if the colours hold what the
// place holds now and not what was kept. The game's own code runs as ever, and takes as long.
//
// DF_COLOURS_LOG=1 prints each time colours are kept and put back.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>
#include <vector>

#include "deepfear.h"
#include "game.h"
#include "lift.h"
#include "parts.h"

namespace deepfear {

using satrecomp::Guest;

namespace {
    struct Kept {
        uint32_t target = 0;       // (where the copy goes, as the game gave it)
        uint32_t source = 0;       // (where it came from)
        std::vector<uint8_t> bytes;
    };
    std::vector<Kept> g_kept;
    uint32_t g_gbr = 0;
    uint64_t g_loads = 0;
    bool g_codeKnown = false, g_codeChecked = false;
    const bool g_log = std::getenv("DF_COLOURS_LOG") != nullptr;

    constexpr uint32_t Physical(uint32_t address) {
        return address & 0x07FFFFFF;
    }
    constexpr bool InColourRam(uint32_t address, uint32_t size) {
        return Physical(address) >= 0x05F00000 && Physical(address) + size <= 0x05F01000;
    }
    constexpr bool InFileBuffer(uint32_t address, uint32_t size) {
        return Physical(address) >= kFileBuffer && Physical(address) + size <= kFileBuffer + kFileBufferSize;
    }

    // The vertical blank's handler is the one studied: it makes the copies, clears the list, and then calls
    // kAfterCopies
    bool CodeKnown(Guest &guest) {
        if (!g_codeChecked) {
            g_codeChecked = true;
            uint8_t code[kQueueFlushSize];
            for (uint32_t i = 0; i < kQueueFlushSize; i++) {
                code[i] = guest.Read8(kQueueFlush + i);
            }
            g_codeKnown = satrecomp::LiftHash(code, kQueueFlushSize) == kQueueFlushHash;
        }
        return g_codeKnown;
    }

    // (a save state loaded: what was kept belongs to another time)
    void ForgetIfLoaded() {
        if (satrecomp::StateLoads() != g_loads) {
            g_loads = satrecomp::StateLoads();
            g_kept.clear();
        }
    }

    bool TransferQueued(Guest &guest) {
        ForgetIfLoaded();
        if (!CodeKnown(guest)) {
            return false;
        }
        const uint32_t source = guest.R(4), target = guest.R(5), size = guest.R(6);
        const uint32_t gbr = guest.GBR();
        if (size == 0 || guest.Read16(gbr + kQueueCount) + 1u > kQueueMost) {
            return false; // (the game adds nothing)
        }
        // (a later copy to the same place: what was kept for it earlier is not put over that)
        std::erase_if(g_kept, [&](const Kept &k) {
            return Physical(k.target) < Physical(target) + size && Physical(target) < Physical(k.target) + k.bytes.size();
        });
        if (InColourRam(target, size) && InFileBuffer(source, size)) {
            Kept kept{target, source, std::vector<uint8_t>(size)};
            for (uint32_t i = 0; i < size; i++) {
                kept.bytes[i] = guest.Read8(source + i);
            }
            g_kept.push_back(std::move(kept));
            g_gbr = gbr;
            if (g_log) {
                std::fprintf(stderr, "colours: %u bytes for %08X kept from %08X\n", size, target, source);
            }
        }
        return false; // (the game's own routine adds the copy all the same)
    }

    bool CopiesMade(Guest &guest) {
        ForgetIfLoaded();
        if (g_kept.empty() || guest.Read8(g_gbr + kQueuePending) != 0) {
            return false; // (nothing kept, or the copies are still to be made)
        }
        for (const Kept &kept : g_kept) {
            const uint32_t size = static_cast<uint32_t>(kept.bytes.size());
            bool asNow = true, asKept = true; // (the colours as the place holds them now; as they were kept)
            for (uint32_t i = 0; i < size && (asNow || asKept); i++) {
                const uint8_t colour = guest.Read8(kept.target + i);
                asNow = asNow && colour == guest.Read8(kept.source + i);
                asKept = asKept && colour == kept.bytes[i];
            }
            if (asNow && !asKept) {
                guest.CopyIn(kept.target, kept.bytes.data(), size);
                if (g_log) {
                    std::fprintf(stderr, "colours: %u bytes for %08X put back (the copy came after %08X was loaded again)\n", size,
                                 kept.target, kept.source);
                }
            }
        }
        g_kept.clear();
        return false; // (the game's own routine runs as ever)
    }
} // namespace

void RegisterColours() {
    using namespace satrecomp;
    static bool registered = false;
    if (registered) {
        return; // (RegisterGame can be called twice)
    }
    registered = true;
    static const Lift lifts[] = {
        {"QueueTransfer", kQueueTransfer, kQueueTransferSize, kQueueTransferHash, TransferQueued},
        {"AfterCopies", kAfterCopies, kAfterCopiesSize, kAfterCopiesHash, CopiesMade},
    };
    RegisterLifts(lifts, std::size(lifts));
}

} // namespace deepfear
