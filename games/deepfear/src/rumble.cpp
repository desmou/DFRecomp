// SPDX-License-Identifier: GPL-3.0-only
// Rumble: the gamepad kicks when John fires, shakes when he is hurt (harder when he is killed), and taps when a
// monster is killed. The lengths and strengths are Mega Man 8's and Shining the Holy Ark's, for the same kinds of
// moment.
//
//   John killed        strong, 0.6 s        John hurt        medium, 0.15-0.25 s, more for a hit that took more
//   A shot fired       a kick, 0.1 s        Monster killed   a tap of the small motor, at most one every kTapFrames
//
// The Saturn's pad had no motor, so the game never asks for this. John's life and the rounds the HUD shows are
// compared each time the game brings its HUD up to date (kUpdateHud, watched: it runs once a frame of the game's
// while John can be played), with the time before: life lost is a hit, and a round fewer of the same weapon a shot
// (a reload leaves the number as it was, and a change of weapon is not a shot). After a gap (a menu, a scene, a
// movie, a load), a save state loaded, or a new game, nothing is compared: it starts again. A monster killed is the
// game's own routine for it (kKillActor, watched), the first time it is called for a death, for any actor but John.
//
// DF_RUMBLE_LOG=1 prints each moment as it comes, with the frame (also with Rumble off: what would have shaken);
// SATRECOMP_RUMBLE_LOG=1 prints what is asked of the gamepad.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <iterator>

#include "deepfear.h"
#include "game.h"
#include "lift.h"
#include "parts.h"

namespace deepfear {

using satrecomp::Guest;

namespace {
    constexpr uint64_t kTapFrames = 10;   // (200 ms at 50 frames a second: monsters killed together tap once)
    constexpr uint64_t kGapFrames = 6;    // (more than this between two HUD updates: something came between)
    constexpr int kSmallestHit = 10;      // (life lost in one go that counts as a hit: a hundredth of the start's)

    const bool g_log = std::getenv("DF_RUMBLE_LOG") != nullptr;

    uint8_t Byte(uint32_t address) {
        const uint8_t *p = satrecomp::Ram(address);
        return p ? *p : 0;
    }

    struct Seen {
        bool valid = false;
        uint64_t frame = 0;  // (the frame of the update)
        int life = 0;        // (whole points)
        int rounds = 0;      // (as the HUD shows them)
        uint8_t weapon = 0;
        uint32_t table = 0;
        uint8_t other = 0;   // (kRoundsOther: the HUD shows something else in place of the rounds)
    };
    Seen g_seen;
    uint64_t g_loads = 0;
    uint64_t g_frames = 0, g_lastTap = 0; // (frames run, not counting those run ahead; the last monster's tap)
    void (*g_frameBefore)() = nullptr;

    void Log(const char *what, int was, int now) {
        if (g_log) {
            std::fprintf(stderr, "rumble: frame %llu, %s (%d to %d)\n", static_cast<unsigned long long>(g_frames), what, was, now);
        }
    }

    bool HudUpdated(Guest &) {
        if (satrecomp::RunningAhead()) {
            return false; // (frames that will be taken back: the next real update is compared with the last real one)
        }
        Seen now;
        now.valid = true;
        now.frame = g_frames;
        now.life = static_cast<int16_t>(satrecomp::Ram16(kLife));
        now.rounds = static_cast<int16_t>(satrecomp::Ram16(kRoundsShown));
        now.weapon = Byte(kWeapon);
        now.table = satrecomp::Ram32(kWeaponTable);
        now.other = Byte(kRoundsOther);
        const Seen was = g_seen;
        g_seen = now;
        const uint64_t loads = satrecomp::StateLoads();
        if (loads != g_loads) {
            g_loads = loads;
            return false;
        }
        if (!was.valid || now.frame - was.frame > kGapFrames) {
            return false;
        }
        if (now.life < was.life && was.life > 0) {
            if (now.life <= 0) {
                Log("John killed", was.life, now.life);
                satrecomp::Rumble(0, 1.0f, 0.7f, 600);
            } else if (was.life - now.life >= kSmallestHit) {
                const float part = std::min(1.0f, static_cast<float>(was.life - now.life) / static_cast<float>(was.life));
                Log("John hurt", was.life, now.life);
                satrecomp::Rumble(0, 0.5f + 0.3f * part, 0.35f, 150 + static_cast<int>(100.0f * part));
            }
        }
        if (now.weapon == was.weapon && now.table == was.table && !now.other && !was.other && now.rounds < was.rounds &&
            was.rounds - now.rounds <= 3 && now.life > 0) {
            Log("shot", was.rounds, now.rounds);
            satrecomp::Rumble(0, 0.3f, 0.2f, 100);
        }
        return false; // (the game's own routine runs as ever)
    }

    bool ActorKilled(Guest &guest) {
        const uint32_t actor = guest.R(4) & 0xFFFF;
        // (the first call of a death: the routine is called again in each of its frames)
        if (actor != 0 && Byte(kActors + kActorSize * actor + kActorState) != kDying && !satrecomp::RunningAhead()) {
            if (g_frames - g_lastTap >= kTapFrames) {
                g_lastTap = g_frames;
                Log("monster killed", static_cast<int>(actor), static_cast<int>(guest.PR() & 0xFFFFFF));
                satrecomp::Rumble(0, 0.0f, 0.3f, 50);
            } else if (g_log) {
                std::fprintf(stderr, "rumble: frame %llu, (no tap: one %llu frames ago)\n", static_cast<unsigned long long>(g_frames),
                             static_cast<unsigned long long>(g_frames - g_lastTap));
            }
        }
        return false; // (the game's own routine runs as ever)
    }

    void AfterFrame() {
        if (g_frameBefore) {
            g_frameBefore();
        }
        if (!satrecomp::RunningAhead()) {
            g_frames++;
        }
    }
} // namespace

void RegisterRumble() {
    satrecomp::Game &game = satrecomp::TheGame();
    if (game.frame == AfterFrame) {
        return; // (RegisterGame can be called twice: the toolkit calls it again for a game that lifts no routines)
    }
    game.rumble = "The gamepad kicks when John fires, shakes when he is hurt (harder when he is killed), and taps when "
                  "a monster is killed. The Saturn's pad had no motor: this is added. For a gamepad that can rumble; on "
                  "until turned off here.";
    g_frameBefore = game.frame;
    game.frame = AfterFrame;
    static const satrecomp::Lift lifts[] = {
        {"UpdateHud", kUpdateHud, kUpdateHudSize, kUpdateHudHash, HudUpdated},
        {"KillActor", kKillActor, kKillActorSize, kKillActorHash, ActorKilled},
    };
    satrecomp::RegisterLifts(lifts, std::size(lifts));
}

} // namespace deepfear
