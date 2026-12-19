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
// "Insert disc 2" too from disc 1's boot program (1ST.BIN, its own copy of the picture's name): disc 1 started
// with what the end of disc 1 wrote for disc 2 still in the backup memory (disc 2 clears it once it has gone on)
constexpr uint32_t kAskDisc2AtBootReturn = 0x0600462E;

// John and the monsters: the game's actors, records of 76 bytes from kActors, John the first. The routine that kills
// one (r4: its number) sets its state (record + kActorState) to kDying; the game calls it again in every frame of
// the death. Its code and literal pool
constexpr uint32_t kActors = 0x060B6150, kActorSize = 76, kActorState = 61;
constexpr uint8_t kDying = 3;
// In an actor's record: the model it is drawn as (a word), its place (x y z, 16.16) and its three turns (words,
// 0x10000 a whole turn: the second is where it faces)
constexpr uint32_t kActorModel = 2, kActorPlace = 16, kActorTurns = 28;
// The routines that give a drawer an actor's place and turns from its record (r4 its number; r5 r6 r7 where to put
// them), code and literal pool; and the two drawers of a model of parts (r4 the actor; kDrawActor draws John,
// kDrawOther whoever else is about: the man he walks with, a monster) that call them, one after the other, with
// where each goes back to after each call (smooth motion: motion.cpp)
constexpr uint32_t kGetActorPos = 0x0600DB54, kGetActorPosSize = 0x24;
constexpr uint64_t kGetActorPosHash = 0x8B1740D107C987F0ull;
constexpr uint32_t kGetActorAngles = 0x0600DB78, kGetActorAnglesSize = 0x30;
constexpr uint64_t kGetActorAnglesHash = 0xF2951241D1C16487ull;
constexpr uint32_t kDrawActor = 0x06008DD8, kDrawActorSize = 0xCC;
constexpr uint64_t kDrawActorHash = 0x5E64BE00D20CF2F4ull;
constexpr uint32_t kDrawActorAsksPlace = 0x06008E20, kDrawActorAsksTurns = 0x06008E32;
constexpr uint32_t kDrawOther = 0x06008920, kDrawOtherSize = 0x2B0;
constexpr uint64_t kDrawOtherHash = 0xEF257A5271384A5Aull;
constexpr uint32_t kDrawOtherAsksPlace = 0x06008968, kDrawOtherAsksTurns = 0x0600897A;
constexpr uint32_t kKillActor = 0x0600D66C, kKillActorSize = 0x54;
constexpr uint64_t kKillActorHash = 0x75B308F2D82FE82Dull;
// John's life: 16.16, 1000 at the start (the HP bar); its whole part is the word here. The routine that hurts him
// takes it down at 0x06016D7E
constexpr uint32_t kLife = 0x060B62DC;
// The weapon in his hands: its number (a byte), and the table of the weapons he has (a pointer to records of 24
// bytes in the VDP1's memory: +8 rounds in the clip, +9 a clip's rounds, +10 clips). The HUD shows, from these,
// every round he has for it (clips - 1 times a clip and the rounds in this one), each frame, as the word kRoundsShown
// (0x060074B0); kRoundsOther is set when the HUD shows something else there
constexpr uint32_t kWeapon = 0x060B62C0, kWeaponTable = 0x0605A5F4;
constexpr uint32_t kRoundsShown = 0x0605A4FE, kRoundsOther = 0x0605AA26;
// The routine that brings the HUD up to date (the air, the life, the rounds), called once a frame of the game's while
// John can be played (not in menus, scenes or movies): the first 0x100 bytes checked, code and literal pool
constexpr uint32_t kUpdateHud = 0x06007440, kUpdateHudSize = 0x100;
constexpr uint64_t kUpdateHudHash = 0x05E996D9864F2558ull;
// The air left in the area, in tenths (the big number at the top right shows it whole): it goes down 0.3 every 120
// frames, and 0.2 with each shot
constexpr uint32_t kAir = 0x060B6316;

// The list of copies to the video chips that the game makes at the next vertical blank: the routine that adds one
// (r4 from, r5 to, r6 bytes), code and literal pool. The list's count is the word at GBR + kQueueCount (at most
// kQueueMost: a copy past that is not added) and the byte at GBR + kQueuePending says it has copies to make. The
// vertical blank's handler makes them, clears both, and calls kAfterCopies straight after (the first part checked,
// code and literal pool); kQueueFlush is that part of the handler, with its literal pool
constexpr uint32_t kQueueTransfer = 0x0604CA80, kQueueTransferSize = 0x5C;
constexpr uint64_t kQueueTransferHash = 0x4853AAF4314F8A98ull;
constexpr uint32_t kQueueCount = 24, kQueuePending = 26, kQueueMost = 20;
constexpr uint32_t kQueueFlush = 0x0605533C, kQueueFlushSize = 0x200;
constexpr uint64_t kQueueFlushHash = 0xD31678CA6B01708Bull;
constexpr uint32_t kAfterCopies = 0x0604B2A8, kAfterCopiesSize = 0x68;
constexpr uint64_t kAfterCopiesHash = 0x5C107A8166C13D1Eull;
// Where the game loads the file of a screen's pictures (the ITEM, WEAPON and MAP menus): the screen's colours
// first, then its tiles; the largest seen there is 104 KB
constexpr uint32_t kFileBuffer = 0x06063420, kFileBufferSize = 0x20000;

} // namespace deepfear
