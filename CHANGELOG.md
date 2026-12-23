# Changelog

## 0.1.5

- The launcher is the one the maintainer's other recomps share (desmou/recomp-launcher, version 2), taken whole
  into `src/recomp-launcher`; `release/game.json` keeps what is Deep Fear's: its colours, DEEP over FEAR, the
  depth gauge down the sidebar, the porthole on Home, the icon, the Saturn's buttons on Controls and both discs.
  `launcher/` is gone; the release scripts are in `release/`.
- The settings are on the tabs every recomp has: Display (window mode, aspect ratio, smooth motion, VSync,
  scaling) and Controls (controller), and a Build & updates page. Aspect ratio, smooth motion, VSync, scaling
  and the controller are kept in the game's own `settings.ini`, so the launcher, the game's menu and
  RecompLauncher all show the same choice. The launcher.ini values of the earlier launcher (widescreen, smooth
  motion) are moved there once.
- A standard installation keeps the player's files (settings, saves, launcher.ini) in `%APPDATA%\Deep Fear
  Recomp`, and the build, tools and logs in `%LOCALAPPDATA%\Deep Fear Recomp`, as the other recomps do; the
  launcher moves them there itself on its first start, and keeps a record in `logs\moved.log`. On Linux the
  data folder is `~/.local/share/deep-fear-recomp`, with a link left at the old name.
- The Build & updates page lists the discs the game reads (disc 2 beside disc 1, or added by hand).
- Checked from the real 0.1.4 release, in test folders on Windows 11 and in WSL (Ubuntu 24.04). On Windows with
  `dist/0.1.5-f67dc86f09f9debb` (shared launcher 0ef5f6b; the final package, 6ee7c72, differs only in the Build
  page's list of discs): a standard installation that 0.1.4 had made and built from disc 1, with a save,
  widescreen and smooth motion in `launcher.ini` and changed settings in the game's `settings.ini`. 0.1.5
  downloaded and opened with no arguments asked to update it; on Yes the files moved to `%APPDATA%` and
  `%LOCALAPPDATA%` with a link and `logs\moved.log`, the player told so; widescreen and smooth motion in
  `settings.ini` beside the game's own settings; the save byte for byte; built again (608 s, with other builds
  running) and `--verify` (the first 600 frames, every block run recompiled). A Portable folder, 0.1.5 copied
  over its program and opened: its files left in place, built again (1037 s, the same), `--verify`. An earlier
  package of this version (shared 2451b4c) was also started as 0.1.4's updater starts it, on both kinds, with the
  same results (built again in 372 s and 384 s). On Linux, with `dist/0.1.5-a3d21faf08ec7231` (shared 83f30c9):
  the files moved from `~/.local/share/Deep Fear Recomp` to `deep-fear-recomp` with a link, the same checks,
  built again (393 s), `--verify`. Not checked: a play past the first 600 frames with this launcher, disc 2 with
  it, sound, or a controller.
- **Every setting in three places** (the shared launcher's `docs/RULES.md`): the game's menu has the standard's
  tabs (Controls, Display, Graphics, Interface) and every setting under the standard's name, and so do the
  launcher and RecompLauncher: Window mode (Windowed, Fullscreen, Borderless), Window size, Scaling mode (Fit,
  Whole pixels, Stretch), Frame rate (smooth motion's rates), Aspect ratio (with Square pixels), VSync, CRT
  output and CRT screen; Scaling filter (Sharp, Smooth and the shaders); Rumble (Off, Low, Medium, High),
  Run-ahead and Touch controls; FPS counter. A `settings.ini` from before is read into the new keys once, by the
  launcher and by the game.
- Checked again with the final package (shared launcher cff15ae) on 2026-12-23, in test folders on Windows 11 and
  in WSL (Ubuntu 24.04). From the real 0.1.4, a standard installation (the download opened with no arguments, its
  question answered Yes) and a Portable folder (0.1.5 copied over its program), each with full screen off,
  widescreen, smooth motion at 120 and the earlier Scaling's whole pixels: the settings moved to the standard's
  names (Window mode Windowed, Aspect ratio, Frame rate, Scaling mode Whole pixels), the save byte for byte,
  built again (455 s and 447 s) and `--verify` (the first 600 frames, every block run recompiled). On Linux the
  same from 0.1.4's own launcher, the files moved to `~/.local/share/deep-fear-recomp` with a link, built again
  (564 s), `--verify`. From empty folders: RecompLauncher's setup with disc 2 given beside disc 1 (7.1 min, with
  the build tools this PC keeps for every recomp) and a Portable setup with those hidden, so that it downloaded
  them from their publisher (7.7 min), each `--verify`. Not checked: a play past the first 600 frames, disc 2 in
  play, sound, or a controller.

## 0.1.4

- The colours of the ITEM screen, and of AIR and HP at the top of the picture from the first save on. A player
  found the inventory "corrupted" in 0.1.3: "Resuscitation Kit" read "Resusc'tat'on K't", the items' pictures
  were speckled and the frames yellow and grey; the air counter and the AIR and HP labels had gone dark too.
  The tiles were right and the colours wrong. When the game opens such a screen it loads the screen's file into
  one place in work RAM (the colours first, then the tiles), sends the tiles to the video chip at once, and adds
  the colours to the copies it makes at the next vertical blank, from the file. Then it reads its next file into
  the same place. A Saturn's drive takes longer than that to find where a new read starts; the port's drive
  gave the first sector 2 ms after it was asked for, so the copy took the next file's first bytes.
- The colours are now kept when that copy is asked for, and put in once the vertical blank has made its copies,
  where it took the other file's (`games/deepfear/src/colours.cpp`: two lifts that watch, guarded by hashes of
  the game's code, and of the vertical blank's handler). The game's own code runs as ever, so the recordings
  play as before. A seek time for the drive would be the fuller fix, but it would change when every load ends,
  and so where every input recording goes; this keeps the game's timing as it was.
- Checked in pictures from the recordings, one every 50 frames: every picture is as before up to the first
  save, and from there the HUD, the ITEM screen, the Resuscitation Kit's own screen, WEAPON, the area map and
  the floor map are in their colours, in the software renderer and on the GPU.

## 0.1.3

- Smooth motion said in plain words wherever a player reads about it: the launcher's Options page (Windows
  and Linux), RecompLauncher's setting, the README, and the help on the game's own Display page. They said
  how the pictures in between are made ("with the people part of the way"); they now say what a player sees
  and chooses: John and the others move more smoothly, the game draws extra pictures between its own 25 a
  second, 60 suits most screens and 120 a 120 Hz screen with a fast computer.
- The game menu's help is the toolkit's, for any game of 50 frames a second (satrecomp `5b6e1cb`). It was
  also longer than the menu's help panel, so its end was cut off; it now fits above the three choices.

## 0.1.2

- Smooth motion on the launcher's Options page, on Windows and on Linux: As set in the game's menu (the
  default), Off, 60 a second or 120 a second, kept in `Data/launcher.ini` (`smooth_motion`) as Mega Man 8
  Recomp's launcher keeps its own. Any but the first is given to the game each time it starts, and the menu's
  own setting is left as it was; RecompLauncher's Smooth motion setting still comes first. Until now only the
  game's menu and RecompLauncher had it.
- Checked with the Windows launcher, started with `--play` and the FPS counter on, on a 120 Hz screen: 120
  saved gave 120.0 pictures a second, 60 gave 59.6, the menu's (off) 49.9, and 120 saved with
  `--smooth-motion=off` from RecompLauncher 49.9. Choosing in its list saves the choice. The Linux launcher's
  page drawn under WSL with the choice it read.

## 0.1.1

- The sound while you play: the music and background sounds the game streams from the disc (ADX) were a loud,
  endless roar in every room, and for a moment before the opening film. The game makes its stream's play on
  the CD drive longer as it goes, with a play mode that keeps the pickup where it is; the toolkit's drive went
  back to the start each time, so the stream's first three sectors came round again and again, the game's
  decoder fell off ADX's 18-byte frames and made noise of them (its scale words, read in the wrong place, were
  random). The drive now keeps its place when the play's mode says so (satrecomp `ad7a869`, for any game).
  Mega Man 8 and Shining the Holy Ark keep the same state at every frame of their recordings.
- Checked in the sound of the four recordings, written to files: of 766 seconds, 451 were that loud before
  and 2 are now, a moment of the game's own as loud in 0.1.0; the films sound as before. The recordings reach
  every scene they did, a few frames apart here and there (the disc's timing is not the same), and the game
  over comes about 200 frames sooner in `load_game.txt`.

## 0.1.0

The first preview.

- *Deep Fear* (Europe, both discs, `MK-81804` `V1.001`) on satrecomp's own machine, with no BIOS image: the
  game's SH-2 code is translated to C++ from your own disc, on your computer. Four input recordings
  (`games/deepfear/movies/`) reach the code that is translated: power on through the opening, the first rooms,
  the air terminal's save, the elevator and the first monster, the menus; the save loaded again, a game over
  and a continue; disc 2 started with that save, the change to disc 1 and a walk on the 3D Control Pad's
  stick; and the title's Option screen. Every block they reach is translated, and the toolkit's check finds
  the translated code and the interpreter the same for all their frames, with every feature off and with the
  defaults.
- A PAL Saturn: 50 frames a second, 313 lines, the picture 320 by 256, Europe's area code
  ([docs/PAL.md](docs/PAL.md)). No 60 Hz mode: the game counts frames, so it would run 6/5 as fast.
- Both discs: the port answers the game's own "insert disc 2" and "insert disc 1" screens by changing to that
  disc and starting the console again, so a player who gave both never swaps anything; at the end of disc 1,
  disc 2 goes on by itself from what the game wrote for it. The menu's Change disc, Reset game and
  A+B+C+Start do it by hand; save states hold the disc. The launcher finds disc 2 beside disc 1
  ([docs/DISCS.md](docs/DISCS.md)).
- `tools/devsaves.py`, for developers: the end of disc 1 reached from a changed copy of a save, and checked.
- Rumble, on by default: a kick when John fires, a shake when he is hurt (more for a harder hit), a strong one
  when he is killed, and a tap when a monster is killed ([docs/RUMBLE.md](docs/RUMBLE.md)).
- Controller, on the Controls page: Automatic (the Saturn's 3D Control Pad while the left stick is in use, and
  the ordinary pad once the d-pad is pressed), Saturn pad, or 3D Control Pad. With the stick, John turns to
  where it points, as the camera sees the room, and walks there ([docs/CONTROLS.md](docs/CONTROLS.md)).
- Smooth motion, off by default: 60 or 120 pictures a second from the game's 25, each drawn by the game itself
  with John and the others part of the way. At 120 the game falls to half its speed while someone walks; 60
  keeps up ([docs/SMOOTH_MOTION.md](docs/SMOOTH_MOTION.md)).
- An FPS counter on the Display page: the pictures sent to the screen, the Saturn's frames and the new pictures.
- Widescreen, experimental and off by default: a 16:9 picture with every screen at 4:3 in the middle, as all 206
  rooms are pictures drawn beforehand, no wider than the screen, and the close-ups are movies
  ([docs/WIDESCREEN.md](docs/WIDESCREEN.md)).
- The launcher for Windows and Linux: it carries the sources, downloads its build tools once, builds the game
  from your disc and starts it. Standard or Portable install, updates signed with this project's own key, and
  `recomplauncher.json` for RecompLauncher, with both discs as inputs ([docs/LAUNCHER.md](docs/LAUNCHER.md)).
