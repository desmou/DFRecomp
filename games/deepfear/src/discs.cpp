// SPDX-License-Identifier: GPL-3.0-only
// The two discs: the game's request for the other one answered at once.
//
// Deep Fear asks for a disc with a picture (deepfear.h): "insert disc 2" at the end of disc 1, once it has saved what
// goes on to disc 2 (and again as disc 1 starts, while that is still in the backup memory), and "insert disc 1"
// when a disc 1 save is loaded on disc 2. Then it waits for A+B+C+Start, which goes back to the BIOS's CD player,
// and that starts the disc in the drive. Here, as the game asks (the picture routine called from one of those
// places, for its picture), the port is asked for that disc (lift.h, AskForDisc): it puts it in and starts the
// console again, as the player would by changing the disc and pressing A+B+C+Start. The game then starts from that
// disc's logos, and goes on from what was saved. Without the other disc the screen stays, and the port says which
// disc is wanted.
#include <cstdint>
#include <iterator>

#include "deepfear.h"
#include "lift.h"
#include "parts.h"

namespace deepfear {

using satrecomp::Guest;

namespace {
    bool PictureShown(Guest &guest) {
        const uint32_t from = guest.PR();
        const bool askDisc2 = from == kAskDisc2Return || from == kAskDisc2AtBootReturn;
        if (askDisc2 && guest.String(guest.R(4), 16) == "CHG_DISC.SPR") {
            satrecomp::AskForDisc(2);
        } else if (from == kAskDisc1Return && guest.String(guest.R(4), 16) == "WRONG.SPR") {
            satrecomp::AskForDisc(1);
        }
        return false; // (the game's own routine shows the picture all the same)
    }
} // namespace

void RegisterDiscs() {
    using namespace satrecomp;
    static bool registered = false;
    if (registered) {
        return; // (RegisterGame can be called twice)
    }
    registered = true;
    static const Lift lifts[] = {
        {"ShowPicture", kShowPicture, kShowPictureSize, kShowPictureHash, PictureShown},
    };
    RegisterLifts(lifts, std::size(lifts));
}

} // namespace deepfear
