# Third-party notices

This project is built on [satrecomp](https://github.com/tmcleroy/satrecomp) by Tommy McLeroy
(GPL-3.0-only). A copy of the toolkit is in `satrecomp/`, made by its `tools/sync-toolkit.sh`;
`satrecomp/COMMIT` records the commit it came from.

The copy is not satrecomp as published: it is satrecomp at commit `0a17107` with changes made for
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) from 2026-12-10, for
[Shining the Holy Ark Recomp](https://github.com/desmou/STHARecomp) from 2026-12-14 (both GPL-3.0-only, by
this project's maintainer), and for this project on 2026-12-16, all under the same license. Each is made for
any game, and a game that does not ask for one runs as before.

For Mega Man 8 Recomp:

- vertical cell scroll for the VDP2's NBG0 and NBG1;
- widescreen for a game without a 3D floor, which a game's sources can mark experimental;
- pictures in between the game's frames, for smooth motion on a 120 Hz screen (two commits, and a fix for
  building with GCC);
- colour calculation between the VDP2's layers;
- a VSync setting on the launcher;
- a filter on the data sectors the CD drive reads;
- rumble that a game's sources ask for, passed to the gamepad, on unless the player turns it off;
- `<cstddef>` included for `offsetof` in the GPU renderer, for Linux.

For Shining the Holy Ark Recomp:

- the CD drive's "set filter range" command, and mosaic of 1 by 1 dots not counted as left undone;
- widescreen for a 3D view drawn inside a user clipping rectangle (the rectangle, and a VDP2 window that
  matches it, widened with the picture; a cover of one colour across the picture stretched over the wide
  sides; the rest of the VDP1's work kept to 4:3);
- smooth motion drawn by the game itself (the frames that made a picture run again from a copy of the
  machine, and what the VDP1 draws then shown in between), asked about every new picture;
- an FPS counter on the Display page, its readout drawn on the pictures in between too.

For this project:

- the CD drive's selector: its filters and partitions, and a sector's information for one sector;
- a PAL Saturn, for a European game (`video = pal` in `game.cfg`): 50 frames of 313 lines, the PAL dot clocks,
  the VDP2's PAL status and 256 lines, Europe's area code;
- `tools/check.sh`: a backup memory that every run starts from (`BACKUP`), and more arguments for the game
  (`ARGS`);
- a game on several discs: `--other-disc`, one disc in the drive at a time, the drive's disc change, the
  menu's Change disc, the BIOS's CD player starting the console again from the disc in the drive, save states
  that hold the disc, and the launcher finding the other disc beside the one chosen;
- the 3D Control Pad's analog mode, for a game whose sources say it knows it, with the stick in input
  recordings; then Controller on the Controls page (Automatic, Saturn pad or 3D Control Pad);
- no widescreen for a game whose scenes are as wide as the hardware's picture (`widescreen = no`), and a PAL
  game's rates in the Display page's texts;
- smooth motion at 60 and 120 a second for a machine of 50 frames: the pictures in between put at the rate's
  own ticks, and the game's swap of pictures learned, so that they fall evenly;
- a game's own words for the menu's Widescreen row (`Game::wideHelp`);
- the CD drive's play command keeping the pickup where it is when its mode says so.

Everything the toolkit itself includes or downloads when building (SDL 3, Dear ImGui, libchdr, the
Inter font and others) is listed, with its license, in
[satrecomp/THIRD_PARTY_NOTICES.md](satrecomp/THIRD_PARTY_NOTICES.md) and
[satrecomp/recomp-common/THIRD_PARTY_NOTICES.md](satrecomp/recomp-common/THIRD_PARTY_NOTICES.md).
A program given out as a binary must carry those licenses.

The launchers are the shared launcher of this project's maintainer, desmou/recomp-launcher (GPL-3.0-only), taken
whole into `src/recomp-launcher` (`src/recomp-launcher.txt` records the commit); `release/game.json` is this game's
part. Its first parts came from the launchers of Shining the Holy Ark Recomp, Mega Man 8 Recomp and
[Command Mission Recomp](https://github.com/desmou/MMXCMRecomp) (all GPL-3.0-only, the same maintainer). The setup in
`scripts/` (`build_game.py`, `prepare_windows.ps1` and `prepare_linux.sh`) is adapted from Shining the Holy Ark
Recomp's, itself from Mega Man 8 Recomp's.

The Windows launcher is built with [LLVM-MinGW](https://github.com/mstorsjo/llvm-mingw) and has its runtime libraries
linked in; it carries the updater, [WinSparkle](https://github.com/vslavik/winsparkle) 0.9.4's `WinSparkle.dll`,
which the packager downloads pinned by its SHA-256 and the launcher unpacks beside its other files. Their licenses are
in `release/notices/`, and each launcher carries them (in its `Notices` folder once unpacked). The build tools a player's setup downloads are the
`cmake-clang-v1` pack of [retcomm-toolchains](https://github.com/TechnicallyComputers/retcomm-toolchains): LLVM,
CMake, Ninja, Python, SDL 3 and zlib, each under its own license (on Linux, with a system root of Ubuntu 22.04's C and
C++ libraries). None of them is in this repository.

The Linux launcher draws the same window with [Dear ImGui](https://github.com/ocornut/imgui) (MIT license) and the
[Inter](https://github.com/rsms/inter) typeface (SIL Open Font License 1.1), which the packager downloads pinned by
their SHA-256, and has SDL 3 (zlib license) and GCC's libstdc++ (GPL with the GCC Runtime Library Exception) linked
into it, from the Linux build-tool pack. Their licenses go beside it in the release's tarball, as
`Notices/linux-launcher.txt`.

No game data, disc image, BIOS or generated translated code is part of this repository, and no picture
or sound recorded from the game. The files in `games/deepfear/movies/` are lists of button presses.
*Deep Fear* and *Sega Saturn* are trademarks of Sega.
