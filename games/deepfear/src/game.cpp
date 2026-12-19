// SPDX-License-Identifier: GPL-3.0-only
// What the port has of its own for Deep Fear: the toolkit calls RegisterGame before the machine starts.
#include "game.h"
#include "parts.h"
#include <cstdio>
#include <cstdlib>

namespace satrecomp {
namespace {

// For the player's first setup (scripts/build_game.py): with DF_FRAME_PROGRESS set, a line `frame N` every
// that many frames, so that the setup can say how far the input recording has got. Nothing otherwise.
unsigned long long g_framesRun, g_every;

void CountFrame() {
    if (++g_framesRun % g_every == 0) {
        std::printf("frame %llu\n", g_framesRun);
        std::fflush(stdout);
    }
}

} // namespace

void RegisterGame() {
    // (the game takes the 3D Control Pad in analog mode: in play, John turns to where its stick points, as the camera
    // sees it, and walks there; in the menus the stick is the d-pad)
    TheGame().analogPad = "The gamepad's left stick as the Saturn's 3D Control Pad's: John turns to where it points, as the "
                          "camera sees it, and walks there, in place of turning with left and right and walking with up.";
    deepfear::RegisterColours();
    deepfear::RegisterDiscs();
    deepfear::RegisterMotion();
    deepfear::RegisterWidescreen();
    if (const char *every = std::getenv("DF_FRAME_PROGRESS")) {
        g_every = std::strtoull(every, nullptr, 10);
        if (g_every > 0) {
            TheGame().frame = CountFrame;
        }
    }
    deepfear::RegisterRumble(); // (after the line above: it runs that Game::frame too)
}

} // namespace satrecomp
