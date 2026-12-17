// SPDX-License-Identifier: GPL-3.0-only
// Deep Fear's routines and memory that the port's own sources use: addresses in the European release's program
// (1ST.BIN, the same on both discs but for the disc's number), with the hash of the code checked at each
// (runtime/lift.h, tools/lifthash.py).
#pragma once

#include <cstdint>

namespace deepfear {

// The routine that shows a full-screen picture, a file named in r4 (the logos, and the two screens of the disc
// change): its code and literal pool
constexpr uint32_t kShowPicture = 0x06004994, kShowPictureSize = 0x64;
constexpr uint64_t kShowPictureHash = 0x2CA37510790D046Dull;
// The two screens that ask for the other disc, by the picture they show, and where each calls kShowPicture from
// (its return address): "insert disc 2" (CHG_DISC.SPR: at the end of disc 1, after the game saved what it takes on
// to disc 2; or a disc 2 save loaded on disc 1), and "this is disc 2, insert disc 1" (WRONG.SPR: a disc 1 save
// loaded, or a new game begun, on disc 2). Each then waits for A+B+C+Start, which goes back to the BIOS's CD player.
constexpr uint32_t kAskDisc2Return = 0x060258BC, kAskDisc1Return = 0x06025A36;

} // namespace deepfear
