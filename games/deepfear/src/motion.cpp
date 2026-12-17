// SPDX-License-Identifier: GPL-3.0-only
// Smooth motion: the game draws pictures in between its own, with John and the monsters part of the way.
//
// The game makes a picture every other frame (25 a second). A room is a picture drawn beforehand, seen from a
// fixed camera (the VDP1 draws it as one sprite, 336 dots across), and what moves in it is John and whoever is
// with him or after him, drawn over it in 3D. Each is drawn by the game as a model of parts, from its place and its
// turns in its record (deepfear.h, the actors), read through two small routines when the model is drawn
// (kGetActorPos, kGetActorAngles). So a picture in between is the game's own: the port runs the frames that
// made the newest picture again (an in-between run, runtime/game.h Game::betweenRuns), and when a drawer of
// the game's asks for an actor's place and turns, it is given them part of the way from the picture before's
// (PlaceAsked); the actor's record is left as it is, so the game's own workings see nothing of it. Which they
// were is kept here from the frames that count (not those run again, nor run ahead), with the frame each was
// asked for in: by the time the port runs a picture's frames again, the game has often drawn the next
// picture's already, so the place asked for in a run is matched with the one asked for in the same frame when
// it counted, and the one before that is the picture before's. Only the two drawers' calls are answered so
// (their return addresses, and both drawers known by a hash of their code); the game's other calls of the
// same routines (its logic) are left alone. The port makes in-between pictures only while something drawn so
// has moved (BetweenWanted).
//
// The parts of a model are still turned as the game's animation has them, 25 times a second. At a cut to another
// camera the game shows John for one picture where the old camera had him, over the new room (so on the Saturn
// too); the pictures in between do the same.
//
// DF_MOTION_TEST=t (a fraction): every picture is drawn with the actors that much of the way from the picture
// before's, for checking this alone without in-between runs (0: each actor as the picture before showed it;
// 1: as the game has it). DF_MOTION_LOG=1: each place asked for by a drawer in the frames that count ("motion"
// frame, drawer, actor, x y z, the three turns), and with the feature on each place given in an in-between run
// ("between" frame, fraction, drawer, actor, x y z, the facing) and how many of the actors drawn in each new
// picture moved ("picture").
#include <algorithm>
#include <cmath>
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
    // What a drawer is given of an actor: its place (16.16) and its three turns (0x10000 a whole turn), and the
    // model it is drawn as (a different one in the same record is another actor)
    struct Pose {
        int32_t place[3];
        uint16_t turn[3];
        uint16_t model;
        bool operator==(const Pose &) const = default;
    };

    uint32_t Record(uint32_t actor) {
        return kActors + kActorSize * (actor & 0xFFFF);
    }

    Pose Read(Guest &guest, uint32_t actor) {
        const uint32_t record = Record(actor);
        Pose p;
        for (int i = 0; i < 3; i++) {
            p.place[i] = static_cast<int32_t>(guest.Read32(record + kActorPlace + 4 * i));
            p.turn[i] = guest.Read16(record + kActorTurns + 2 * i);
        }
        p.model = guest.Read16(record + kActorModel);
        return p;
    }

    int32_t Between(int32_t from, int32_t to, double t) {
        return static_cast<int32_t>(from + std::llround((static_cast<double>(to) - from) * t));
    }
    // (an angle the short way round)
    uint16_t BetweenAngle(uint16_t from, uint16_t to, double t) {
        return static_cast<uint16_t>(from + std::lround(static_cast<int16_t>(to - from) * t));
    }

    Pose Between(const Pose &from, const Pose &to, double t) {
        Pose p = to;
        for (int i = 0; i < 3; i++) {
            p.place[i] = Between(from.place[i], to.place[i], t);
            p.turn[i] = BetweenAngle(from.turn[i], to.turn[i], t);
        }
        return p;
    }

    // From one picture's pose to the next's, a move an actor makes, which a picture in between can show part of
    // the way: not a jump (a new room, another actor in the record, the game putting it somewhere). Over the two
    // recordings of the setup (10,052 places asked for by the drawers) John walks and runs at most 13.1 a picture
    // and the most anyone turned was 3,123 (a monster); once the game put John 39.6 away in one picture (frame
    // 14272 of new_game.txt). Where an actor jumps further (a new room, a scene), the drawers have not been called
    // for 22 frames or more.
    constexpr int64_t kMostMove = 24 << 16;     // (16.16)
    constexpr int kMostTurn = 0x1000;           // (a sixteenth of a turn)
    constexpr uint64_t kMostFramesBetween = 4;  // (a picture of the game's takes 2)

    bool Smooth(const Pose &a, const Pose &b) {
        if (a.model != b.model || a == b) {
            return false;
        }
        for (int i = 0; i < 3; i++) {
            if (std::abs(static_cast<int64_t>(b.place[i]) - a.place[i]) > kMostMove ||
                std::abs(static_cast<int16_t>(b.turn[i] - a.turn[i])) > kMostTurn) {
                return false;
            }
        }
        return true;
    }

    // The poses the drawers were given in the frames that count, the last few for each actor, with the frames
    // they were asked for in
    struct Seen {
        uint64_t frame = 0;
        Pose pose{};
    };
    constexpr unsigned kKept = 4;
    struct History {
        Seen seen[kKept];
        uint64_t count = 0;
        const Seen &Back(uint64_t n) const { // (0: the newest)
            return seen[(count - 1 - n) % kKept];
        }
    };
    constexpr unsigned kActorsMost = 256; // (the drawers take the actor's number as a byte)
    History g_history[kActorsMost];
    uint64_t g_pictureFrame = 0; // (the frame the picture before was drawn in: BetweenWanted)
    uint64_t g_loads = 0;
    bool g_codeKnown = false, g_codeChecked = false;
    double g_test = -1; // (DF_MOTION_TEST)
    bool g_log = false; // (DF_MOTION_LOG)

    uint64_t HashOf(Guest &guest, uint32_t address, uint32_t size) {
        uint8_t code[0x400];
        for (uint32_t i = 0; i < size; i++) {
            code[i] = guest.Read8(address + i);
        }
        return satrecomp::LiftHash(code, size);
    }

    // Which drawer is asking, if one is (1 or 2), by where it goes back to: `place`, the call for the place, or
    // the one for the turns; 0 another caller
    int Drawer(Guest &guest, bool place) {
        if (!g_codeChecked) {
            g_codeChecked = true;
            g_codeKnown = HashOf(guest, kDrawActor, kDrawActorSize) == kDrawActorHash &&
                          HashOf(guest, kDrawOther, kDrawOtherSize) == kDrawOtherHash;
        }
        if (!g_codeKnown) {
            return 0;
        }
        const uint32_t from = guest.PR();
        if (place) {
            return from == kDrawActorAsksPlace ? 1 : from == kDrawOtherAsksPlace ? 2 : 0;
        }
        return from == kDrawActorAsksTurns ? 1 : from == kDrawOtherAsksTurns ? 2 : 0;
    }

    // As kGetActorPos and kGetActorAngles do, one after the other (the drawers call the one and then the other):
    // the place to *r5, *r6, *r7 and, kept for the call that follows, the turns
    Pose g_given{};
    bool g_givenTurns = false;

    void GivePlace(Guest &guest, const Pose &p) {
        for (int i = 0; i < 3; i++) {
            guest.Write32(guest.R(5 + i), static_cast<uint32_t>(p.place[i]));
        }
        guest.R(1) = static_cast<uint32_t>(p.place[2]);
        guest.R(2) = Record(guest.R(4));
        guest.R(3) = kActors;
        guest.Return(20);
    }

    // A drawer asks for an actor's place (kGetActorPos; r4 the actor, r5 r6 r7 where to put x y z)
    bool PlaceAsked(Guest &guest) {
        g_givenTurns = false;
        const int drawer = Drawer(guest, true);
        if (drawer == 0) {
            return false; // (the game's logic: as ever)
        }
        const uint32_t actor = guest.R(4) & 0xFF;
        const Pose now = Read(guest, actor);
        const double t = satrecomp::BetweenFraction();
        History &h = g_history[actor];
        if (t >= 0) {
            // An in-between run: the frames that made the newest picture again. The pose the drawer was given in
            // this frame when it counted, and the one before that: the actor is drawn that much of the way from
            // the one to the other.
            for (uint64_t n = 0; n + 1 < std::min<uint64_t>(h.count, kKept); n++) {
                const Seen &seen = h.Back(n), &before = h.Back(n + 1);
                if (seen.frame == satrecomp::FrameNumber() && seen.pose == now) {
                    if (seen.frame - before.frame <= kMostFramesBetween && Smooth(before.pose, now)) {
                        g_given = Between(before.pose, now, t);
                        g_givenTurns = true;
                        if (g_log) {
                            std::fprintf(stderr, "between %llu %.6f %d %u %d %d %d %u\n",
                                         static_cast<unsigned long long>(seen.frame), t, drawer, actor, g_given.place[0],
                                         g_given.place[1], g_given.place[2], g_given.turn[1]);
                        }
                        GivePlace(guest, g_given);
                        return true;
                    }
                    break;
                }
            }
            return false;
        }
        if (satrecomp::RunningAhead()) {
            return false; // (frames that will be taken back)
        }
        if (satrecomp::StateLoads() != g_loads) {
            g_loads = satrecomp::StateLoads();
            for (History &each : g_history) {
                each.count = 0;
            }
            g_pictureFrame = 0;
        }
        const uint64_t frame = satrecomp::FrameNumber();
        if (h.count == 0 || h.Back(0).frame != frame) {
            h.seen[h.count % kKept] = {frame, now};
            h.count++;
        }
        if (g_log) {
            std::fprintf(stderr, "motion %llu %d %u %d %d %d %u %u %u\n", static_cast<unsigned long long>(frame), drawer, actor,
                         now.place[0], now.place[1], now.place[2], now.turn[0], now.turn[1], now.turn[2]);
        }
        if (g_test >= 0 && h.count > 1 && frame - h.Back(1).frame <= kMostFramesBetween && Smooth(h.Back(1).pose, now)) {
            g_given = Between(h.Back(1).pose, now, g_test);
            g_givenTurns = true;
            GivePlace(guest, g_given);
            return true;
        }
        return false; // (the game's routine gives the place)
    }

    // The same drawer asks for the actor's turns next (kGetActorAngles; r4 the actor, r5 r6 r7 where to put them)
    bool TurnsAsked(Guest &guest) {
        if (!g_givenTurns) {
            return false;
        }
        g_givenTurns = false;
        if (Drawer(guest, false) == 0) {
            return false;
        }
        for (int i = 0; i < 3; i++) {
            guest.Write16(guest.R(5 + i), g_given.turn[i]);
        }
        guest.R(1) = static_cast<uint32_t>(static_cast<int32_t>(static_cast<int16_t>(g_given.turn[2])));
        guest.R(2) = Record(guest.R(4)) + kActorTurns + 4;
        guest.R(3) = kActors;
        guest.Return(20);
        return true;
    }

    // The VDP1 has drawn a new picture in this frame: pictures in between it and the one before if an actor drawn
    // in it moved from the picture before, and did not jump. Its poses are the last asked for before this frame
    // (one asked for in it is the next picture's), and since the picture before was drawn.
    bool BetweenWanted() {
        const uint64_t drawnIn = satrecomp::FrameNumber(), before = g_pictureFrame;
        g_pictureFrame = drawnIn;
        int moved = 0, drawn = 0;
        for (const History &h : g_history) {
            for (uint64_t n = 0; n + 1 < std::min<uint64_t>(h.count, kKept); n++) {
                const Seen &seen = h.Back(n), &previous = h.Back(n + 1);
                if (seen.frame >= drawnIn) {
                    continue;
                }
                if (seen.frame >= before) {
                    drawn++;
                    moved += seen.frame - previous.frame <= kMostFramesBetween && Smooth(previous.pose, seen.pose);
                }
                break;
            }
        }
        if (g_log) {
            std::fprintf(stderr, "picture %llu: %d drawn, %d moved\n", static_cast<unsigned long long>(drawnIn), drawn, moved);
        }
        return moved > 0;
    }
} // namespace

void RegisterMotion() {
    using namespace satrecomp;
    static bool registered = false;
    if (registered) {
        return; // (RegisterGame can be called twice)
    }
    registered = true;
    if (const char *test = std::getenv("DF_MOTION_TEST")) {
        g_test = std::atof(test);
    }
    g_log = std::getenv("DF_MOTION_LOG") != nullptr;
    static const Lift lifts[] = {
        {"GetActorPos", kGetActorPos, kGetActorPosSize, kGetActorPosHash, PlaceAsked},
        {"GetActorAngles", kGetActorAngles, kGetActorAnglesSize, kGetActorAnglesHash, TurnsAsked},
    };
    RegisterLifts(lifts, std::size(lifts));
    TheGame().betweenRuns = BetweenWanted;
}

} // namespace deepfear
