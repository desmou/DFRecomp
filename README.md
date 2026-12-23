# Deep Fear Recomp

[![GitHub stars](https://img.shields.io/github/stars/desmou/DFRecomp?style=flat)](https://github.com/desmou/DFRecomp)
[![Windows and Linux preview](https://img.shields.io/github/v/release/desmou/DFRecomp?label=Windows%20%26%20Linux%20preview&color=blue)](https://github.com/desmou/DFRecomp/releases/latest)
[![GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue)](LICENSE)
[![CI](https://github.com/desmou/DFRecomp/actions/workflows/ci.yml/badge.svg)](https://github.com/desmou/DFRecomp/actions/workflows/ci.yml)

An unofficial native PC port, in progress, of the Sega Saturn game *Deep Fear* (Europe, 1998, two
discs), made by static recompilation on [satrecomp](https://github.com/tmcleroy/satrecomp). The game's
SH-2 code is translated to C++ ahead of time and runs on satrecomp's own machine: no emulator and no
BIOS image is part of the port.

> **An early preview, built on your own computer.** The game starts, its logos and opening movie play, the
> title and its options, a new game begins, and the first rooms and scenes, a save, the elevator, the first
> monster, a game over and Load Game play on translated code, checked in runs with no window; the story after
> the first monster has not been played. Both discs are used, and the port changes between them by itself,
> the end of disc 1 included. No game is
> downloaded: on Windows and Linux, [the launcher](https://github.com/desmou/DFRecomp/releases/latest)
> builds the port on your own computer from this source and your own discs; elsewhere you build it
> yourself ([Building](#building)). See [Status](#status) for what is wrong and what has not been looked at.

**No game files are included.** You need disc images you made from your own *Deep Fear* (Europe)
Saturn discs. This project cannot help you find game files.

## What the port adds

Each can be turned off. With everything off the game runs as it did on the Saturn.

- **Both discs, with no swapping.** When the game asks for the other disc (at the end of disc 1, or for a
  save made on the other disc), the port puts it in and starts again, as changing the disc and pressing
  A+B+C+Start does on a Saturn. Change disc on the menu's Gameplay tab does it by hand
  ([docs/DISCS.md](docs/DISCS.md)).
- **Rumble.** The Saturn's pad had no motor, so this is new: a gamepad that can rumble kicks when John
  fires, shakes when he is hurt (harder the more it hurt), shakes hard when he is killed, and taps when a
  monster is killed ([docs/RUMBLE.md](docs/RUMBLE.md)). High by default; Rumble on the Controls tab makes
  it Medium, Low or Off.
- **The 3D Control Pad's stick.** The game knows the Saturn's analog pad: John turns to where the stick
  points, as the camera sees the room, and walks there. Controller, on the Controls tab: Automatic (the
  default: the 3D Control Pad while the left stick is in use, the Saturn's pad once the d-pad is pressed),
  Saturn pad, or 3D Control Pad ([docs/CONTROLS.md](docs/CONTROLS.md)).
- **Smooth motion.** Makes John and the other characters move more smoothly. The game draws only 25 new
  pictures a second, so on a normal screen each one is held for two or three refreshes and movement looks
  slightly jerky. A higher frame rate has the game draw extra pictures in between, with the characters a
  little further along in each: 60 fps for most screens, or 120 fps for a 120 Hz screen. Original by
  default: Frame rate on the Display tab. The rooms are fixed backgrounds and stay as they are, the films
  and menus are unchanged, and the characters' arms and legs still move at the game's own rate. At 120
  fps the game slows to half its speed while someone walks (60 fps keeps up):
  [docs/SMOOTH_MOTION.md](docs/SMOOTH_MOTION.md).
- **FPS counter.** Three rates in the picture's top left corner, over the last second: the pictures sent
  to the screen (FPS, amber), the Saturn's frames (GAME, green, 50 at full speed) and how many of the
  pictures were new (NEW, blue): 25 in the rooms without smooth motion, 60 or 120 with it while somebody
  moves. Off by default: FPS counter on the Interface tab.
- **Widescreen (experimental).** A 16:9 picture with every screen at 4:3 in the middle and black at the
  sides: each room is a picture drawn beforehand, no wider than the Saturn's screen, and so are the
  films, the menus and the map, so it shows nothing more ([docs/WIDESCREEN.md](docs/WIDESCREEN.md)). Off
  by default: Aspect ratio on the Display tab.

Not offered: **a 60 Hz mode**, because the game times everything in frames of a PAL Saturn and would play
6/5 as fast ([docs/PAL.md](docs/PAL.md)).

## Settings

Every setting is in three places, under the same name, with the same choices and default: the launcher's
tabs, the game's menu (Esc while playing) and RecompLauncher's settings. A change takes effect at once,
but Window size, CRT output and CRT screen take effect when the game next starts.

| Tab | Settings |
| --- | --- |
| Controls | Controller, Rumble (Off, Low, Medium, High), Run-ahead, Touch controls |
| Display | Window mode (Windowed, Fullscreen, Borderless), Window size (2x to 6x), Scaling mode (Fit, Whole pixels, Stretch), Frame rate (Original, 60 or 120 fps), Aspect ratio (Original (4:3), Widescreen (16:9, experimental), Square pixels), VSync, CRT output, CRT screen |
| Graphics | Scaling filter (Sharp, Smooth, CRT and scanline shaders, xBRZ, ScaleFX, your own) |
| Interface | FPS counter |

Window size counts times the Saturn's 240 lines, written 2x to 6x: the menu's letters have no ×,
and the standard writes x then.

## The discs

| Header field | Disc 1 | Disc 2 |
| --- | --- | --- |
| Product number | `MK-81804` | `MK-81804` |
| Version | `V1.001` | `V1.001` |
| Release date | `19980713` | `19980713` |
| Area | `E` | `E` |
| Disc | `CD-1/2` | `CD-2/2` |
| Tracks | track 1 data (MODE1/2352), track 2 audio | the same |

Europe's release is a PAL game: it runs at 50 frames a second, and the port gives it a PAL Saturn
(the toolkit's `video = pal` in `games/deepfear/game.cfg`). The game is built from disc 1; disc 2 is
needed from the end of disc 1 on, and is looked for beside disc 1. Japan's release is not what this is
made from and has not been tried.

## Status

Seen in runs with no window and in a hidden one, driven by the input recordings in
`games/deepfear/movies/`. Version 0.1.0 was listened to, which is how the noise in the Sound row was found;
this version's sound has been measured, not yet heard. A player's report on 0.1.3 found the menu colours in
The game row.

| | |
| --- | --- |
| Start-up | Starts with no BIOS image, on a PAL Saturn (50 frames a second, 313 lines, the picture 320 by 256), from either disc. |
| Movies | Sega's logo and the opening, the movie under the sea, the close-ups of the ERS sub and the elevator, and disc 2's title movie play at the films' full 15 pictures a second, with no picture held back. Each was matched picture by picture and sound against sound with the film on the disc: over each film the pictures and the sound keep the same pace to within a millisecond, and each picture shows about 150 ms after its sound, as the game's own film player times it ([docs/ENHANCEMENTS.md](docs/ENHANCEMENTS.md#the-movies)). Whether a Saturn shows the same gap was not checked. Not listened to. |
| Sound | The music and background sounds the game streams from the disc (ADX: a room's own sound, and the moment before the opening film) play as the game asks. In 0.1.0 they were a loud, endless roar: the CD drive went back to the start of the stream each time the game made its play longer, so the game's decoder read noise (fixed in the toolkit, satrecomp `ad7a869`). Measured in the sound of the four recordings, written to files: of 766 seconds, 451 were that loud before (an RMS level over 6,000), and 2 are now, a moment of the game's own that is as loud in 0.1.0; the films sound as before. Not yet heard in this version. |
| The game | The title and its Option screen (each row changed, DEFAULT, EXIT), New Game, the ERS room and its ladder, the E-Pool scene with its voices, the 2F Passageway and its doors, Clancy's scene on the Control Deck and the Lv.1 Navy Key, the ERS sub to the Navy Area, the air running short and the AIR SYSTEM terminal, SAVE GAME, the elevator scene with Mookie, the Glock 17, the first monster (John hurt, the monster killed), the ITEM, WEAPON and map screens (the game has no status screen: HP and AIR are always at the top of the picture; the menu's FILE and OPTION were not opened). Then Load Game in a new process, a game over and Load Game again. In 0.1.3 the ITEM screen was in the wrong colours (letters with parts missing, speckled pictures), and from the first save on so were AIR and HP at the top of the picture: the game copies a screen's colours from its file at the next vertical blank, and the port's CD drive brought the next file in over them first. They are now kept for that copy (`games/deepfear/src/colours.cpp`); seen right in pictures of the recordings. |
| Translation | Every block those runs reach is translated; the toolkit's check finds the translated code and the interpreter the same for all 38,300 frames of the four recordings, and two runs alike, with every feature off and with the defaults. Run with `--stats`, the four recordings ran 1,541 million blocks, every one translated and none interpreted. |
| Discs | Disc 2 started with a disc 1 save asks for disc 1, and the port puts it in. The end of disc 1, reached from a developer's copy of the save with the story's last flag of disc 1 set (`tools/devsaves.py check`, never shipped): John walks into the next room, the game writes what it takes on and asks for disc 2, the port puts it in, and disc 2 goes on in that room by itself. Without disc 2 the game's own "Please change discs" screen stays and the port says what it needs; started again from disc 1 with disc 2 beside it, the game asks for disc 2 at once and goes on there. Disc 1 with a save that says disc 2 asks for disc 2, and disc 2 loads the save. Change disc in the menu, Reset and save states (F5, F9) work in a hidden window. |
| Smooth motion | Off by default; 60 or 120 a second. Measured in pictures written to files: every picture in between is the game's own drawing with the people part of the way, John moves the same step at every tick, and there are none in the movies, the menus or where nobody moved. With it built in and off, the pictures are byte for byte those of a build without it. In a hidden window on a 120 Hz screen, 60 kept full speed (60.00 pictures a second); 120 kept time with the screen while nobody moved, but the game fell to half its speed while John walked (an i9-12900K). Not watched on a real screen. |
| Widescreen | Off by default, experimental. The four recordings in widescreen on the GPU, a picture every 50 frames: every screen (the logos, the films, the title and its options, the rooms, the menu, the map, disc 2) at 4:3 in the middle, nothing drawn at the sides. With widescreen and smooth motion built in and off, the state at every frame and the pictures are byte for byte those of a build with neither. The menu's row and the launcher's switch seen in pictures. Not looked at on a 16:9 screen. |
| FPS counter | Off by default. Read in a hidden window while John walked: FPS 49.9, GAME 49.9, NEW 25 with smooth motion off; FPS 59.9, GAME 49.9, NEW 55.9 at 60; FPS 63.5, GAME 26.8, NEW 63.5 at 120. |
| Rumble | On by default, and can be turned off. Each moment read from the game as it runs, and checked in runs with no window: the hits, shots, death and monster killed in the recordings. Not felt on a real gamepad. |
| 3D Control Pad | A walk on the stick in `disc_change.txt`: John goes where it points, as the camera shows the room. Not tried with a real gamepad's stick; the 3D Control Pad choice's keys were checked by reading the code. |
| The launchers | Each built the game from an empty folder from disc 1 and started it with `--play`: the Windows one as RecompLauncher runs it and as a Portable install, and the Linux one on Ubuntu 22.04 under WSL. Not used by hand. |

Only the maintainer can check these, and they have not been checked yet: the sound by ear, a real
gamepad's rumble and stick, a long session in a window that is seen, smooth motion on a real 60 Hz and
120 Hz screen, and widescreen on a 16:9 screen.

What the toolkit needed for this game, and has now (`satrecomp/COMMIT`):

- The CD drive's selector: its filters and partitions, and a sector's information for one sector. The
  game reads its files through the drive itself, a sector at a time, into one partition while others
  fill (without it the game waited for ever at start-up, then took half a minute to load a room).
- A PAL Saturn, chosen in `game.cfg`: 50 frames a second of 313 lines, the PAL dot clocks, the VDP2's
  PAL status and Europe's area code. Games without it run exactly as before.
- A game on several discs: `--other-disc`, one disc in the drive at a time, the drive's disc change, the
  menu's Change disc, the BIOS's CD player starting the console again from the disc in the drive, and save
  states that hold the disc.
- The 3D Control Pad's analog mode, for a game that knows it, and Controller on the Controls tab.
- No widescreen for a game that cannot be wide (`widescreen = no`), and a PAL game's rates in the menu.
- A game's own words for the menu's Widescreen row (`Game::wideHelp`).
- A play that keeps the pickup where it is (the play command's mode): the game makes its music's play
  longer as it goes, and the drive went back to the start each time.
- Smooth motion at 60 and 120 a second on a machine of 50 frames: the pictures in between put at the
  rate's own ticks.

Rumble, the controller, smooth motion, widescreen and the FPS counter are made: [docs/ENHANCEMENTS.md](docs/ENHANCEMENTS.md)
says how each was made and checked, what was left out and why, and what else the game could have.

Not looked at yet: the story after the first monster, played (the end of disc 1 was reached from a
changed save, not by playing to it), the bosses, disc 2's own story, the CD audio track. The game draws
nothing in the VDP1 modes the graphics card leaves out (shadow, half transparency), and no mesh.

## The launcher

`python release/package.py --fetch-windows-tools` makes one program for Windows and one for Linux that carry this
repository's sources, build the game from your own discs on your PC (in about six minutes, with the
build tools they download once), and start it: [docs/LAUNCHER.md](docs/LAUNCHER.md). Since v0.1.5 they are the
launcher the maintainer's recomps share, taken into `src/recomp-launcher`, with this game's look and settings in
`release/game.json`. They are what a
[release](https://github.com/desmou/DFRecomp/releases) holds, with `recomplauncher.json` for
[RecompLauncher](https://recomplauncher.com). The
setup they run is `scripts/prepare_windows.ps1` or `scripts/prepare_linux.sh`, which bring the build
tools and run `scripts/build_game.py`:

```sh
scripts\prepare_windows.cmd --game "D:\Discs\Deep Fear (Europe) (Disc 1).cue" --build-root "D:\Games\DeepFear"
scripts/prepare_linux.sh --game "/path/to/Deep Fear (Europe) (Disc 1).cue" --build-root ~/Games/DeepFear
```

## Building

You need CMake, Ninja, Python 3, a GCC or clang C++20 compiler (MinGW-w64 on Windows; not MSVC),
SDL 3 and zlib. Tell the build where your disc image is, in a file `local.mk` that git ignores:

```make
DISC = C:/path/to/Deep Fear (Europe) (Disc 1).cue
```

A fresh tree has no translated code, because that is made from your disc. The first build runs
everything in the interpreter; running it records the code that runs, and the next build has that
translated. Code that no run reached still runs, in the interpreter.

Without make (plain Windows), `tools/dev.py` does all of it, and then builds the toolkit's launcher
(your disc image, settings, controllers, Play):

```sh
python tools/dev.py prepare
python tools/dev.py launcher
```

or step by step:

```sh
python tools/dev.py build
python tools/dev.py record -- --headless --frames 25100 --movie games/deepfear/movies/new_game.txt
python tools/dev.py record -- --headless --frames 6700 --movie games/deepfear/movies/load_game.txt
python tools/dev.py record -- --disc "Deep Fear (Europe) (Disc 2).cue" --other-disc "Deep Fear (Europe) (Disc 1).cue" \
    --headless --frames 3900 --movie games/deepfear/movies/disc_change.txt
python tools/dev.py record -- --headless --frames 2600 --movie games/deepfear/movies/title_options.txt
python tools/dev.py build
python tools/dev.py check all
python tools/dev.py run
```

With make (Linux, macOS, MSYS2):

```sh
make                                          # build/deepfear/deepfear (interpreter only at first)
make record ARGS="--headless --frames 25100 --movie games/deepfear/movies/new_game.txt"
make record ARGS="--headless --frames 6700 --movie games/deepfear/movies/load_game.txt"
make record DISC="Deep Fear (Europe) (Disc 2).cue" ARGS="--other-disc 'Deep Fear (Europe) (Disc 1).cue' --headless --frames 3900 --movie games/deepfear/movies/disc_change.txt"
make record ARGS="--headless --frames 2600 --movie games/deepfear/movies/title_options.txt"
make                                          # translate what was recorded, and rebuild
make check FRAMES=9000 MOVIE=games/deepfear/movies/new_game.txt
make run                                      # play, in a window
```

The four recordings are played in that order from no saves: `load_game.txt` loads at the title the
save that `new_game.txt` makes at the Navy Area's air terminal, `disc_change.txt` starts from disc 2
and loads that save there, so the game asks for disc 1 and the port puts it in ([docs/DISCS.md](docs/DISCS.md)),
and `title_options.txt` goes through the title's Option screen. Without disc 2 (`dev.py` looks for it
beside disc 1, as the launcher does) `disc_change.txt` is left out, and its
code is then not translated but interpreted: one routine, which disc 2 has at the place where disc 1 has
its own. `record` keeps saves in
`work/deepfear/backup.bin`, so move that file aside first if you have played; `prepare` and the
launcher's build use a backup memory of their own, empty at the start.

Generated files go to `work/deepfear/` (the block database, the translated C++, saves) and builds
to `build/deepfear/`. Both are made from the game and are never committed.

## Layout

| Path | What |
| --- | --- |
| `games/deepfear/` | `game.cfg` (the disc this is made from), `src/` (what the port has of its own) and `movies/` (input recordings for recording code and for the checks) |
| `satrecomp/` | A copy of the toolkit, made by its `tools/sync-toolkit.sh`. Never changed here: changes go to the toolkit's own repository and are copied in. `satrecomp/COMMIT` says which commit it is. |
| `tools/dev.py` | The build steps for a system without make |
| `tools/devsaves.py` | Developer saves (kept in `work/`, never shipped): the end of disc 1, and a disc 2 save, made from a disc 1 one and played (`check`) |
| `tools/audit.sh` | Checks that nothing from the game is committed |
| `scripts/` | A player's setup: the build tools, then the build from the disc (`build_game.py`) |
| `release/` | `game.json` (the launcher's profile of this game: its names, look, discs and settings), the release scripts (`package.py` makes the launchers), the notes of each release, the update key's public half |
| `src/recomp-launcher/` | The shared launcher, taken whole by `scripts/update_launcher.py` (`src/recomp-launcher.txt` records which commit). Never changed here. |
| `tests/` | The shared launcher's checks of this game |
| `recomplauncher.json` | What RecompLauncher needs to know to set the game up and start it |

## License

GPL-3.0-only (see [LICENSE](LICENSE)); third-party code is listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with, endorsed by or sponsored by Sega. *Deep Fear* and *Sega Saturn*
are trademarks of Sega. Developed with AI assistance (Claude).
