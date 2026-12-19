// SPDX-License-Identifier: GPL-3.0-only
// The parts of the game's own sources: each registers the routines it replaces and what else it has.
#pragma once

namespace deepfear {

void RegisterColours();    // colours.cpp
void RegisterDiscs();  // discs.cpp
void RegisterRumble();     // rumble.cpp
void RegisterMotion();     // motion.cpp
void RegisterWidescreen(); // widescreen.cpp

} // namespace deepfear
