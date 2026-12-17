// SPDX-License-Identifier: GPL-3.0-only
// Widescreen (experimental, off by default): a 16:9 picture with every screen of the game at 4:3 in the middle.
//
// The rule for a wide picture here: what the game draws in real time in 3D is widened, and what was made for a 4:3
// screen keeps to it, in the middle with black at the sides: the text, the menus, the map, the films, and every room
// whose background is a picture drawn beforehand. In Deep Fear that is every room: each of the 206 (A*.ATR, the same
// files on both discs) has a picture for each camera (S*.C00 and on), drawn by the VDP1 as one sprite 336 dots across
// for a picture of 320, and John and the monsters are drawn over it. The scenes the game draws put their people over a
// picture too, their own (MV*.BG0) or the room's, and the close-ups are TrueMotion films. So no frame is real-time 3D
// scenery, and every frame keeps to 4:3 (Game::pillarbox). Forced wide, the sides showed one of the VDP2's patterns
// and John's textures from the VDP1's memory, nothing of a room (docs/WIDESCREEN.md).
#include "game.h"
#include "parts.h"

namespace deepfear {

namespace {
    bool MadeFor43() {
        return true; // (each kind of frame the game has, as above)
    }
} // namespace

void RegisterWidescreen() {
    satrecomp::Game &game = satrecomp::TheGame();
    game.pillarbox = MadeFor43;
    game.wideExperimental = true;
    game.wideHelp = "A 16:9 picture with the game at 4:3 in the middle and black at the sides: every room is a picture "
                    "made for a 4:3 screen, and so are the films, the menus and the map, so there is nothing more to show "
                    "at the sides. Experimental. The launcher's switch changes with it.";
}

} // namespace deepfear
