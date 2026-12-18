# Changelog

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
