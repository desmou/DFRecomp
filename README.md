# Deep Fear Recomp

[![GitHub stars](https://img.shields.io/github/stars/desmou/DFRecomp?style=flat)](https://github.com/desmou/DFRecomp)
[![Windows and Linux preview](https://img.shields.io/github/v/release/desmou/DFRecomp?label=Windows%20%26%20Linux%20preview&color=blue)](https://github.com/desmou/DFRecomp/releases/latest)
[![GPL-3.0-only](https://img.shields.io/badge/license-GPL--3.0--only-blue)](LICENSE)
[![CI](https://github.com/desmou/DFRecomp/actions/workflows/ci.yml/badge.svg)](https://github.com/desmou/DFRecomp/actions/workflows/ci.yml)

An unofficial native PC port, in progress, of the Sega Saturn game *Deep Fear* (Europe, 1998, two
discs), made by static recompilation on [satrecomp](https://github.com/tmcleroy/satrecomp). The game's
SH-2 code is translated to C++ ahead of time and runs on satrecomp's own machine: no emulator and no
BIOS image is part of the port.

> **Just started.** The game starts on the PAL machine the toolkit now has, its logos, title and
> opening movie play, a new game begins, and the first rooms and the first scene play on translated
> code in runs with no window. See [Status](#status) for what has been looked at.

**No game files are included.** You need disc images you made from your own *Deep Fear* (Europe)
Saturn discs. This project cannot help you find game files.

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
(the toolkit's `video = pal` in `games/deepfear/game.cfg`). Japan's release is not what this is made
from and has not been tried.

## Status

Seen in runs with no window. Nobody has played it in a window or listened to it yet.

| | |
| --- | --- |
| Start-up | Starts with no BIOS image, on a PAL Saturn (50 frames a second, 313 lines, the picture 320 by 256). |
| Movies | The TrueMotion and ADX logos, the opening movie and the movie after the first scene play. |
| Title and new game | The title, its New Game and Option rows, and the loading of a new game. |
| The game | The ERS Room, the ladder down to the E-Pool with its room card, and the first scene there. |

What the toolkit needed for this game, and has now (`satrecomp/COMMIT`):

- The CD drive's selector: its filters and partitions, and a sector's information for one sector. The
  game reads its files through the drive itself, a sector at a time, into one partition while others
  fill (without it the game waited for ever at start-up, then took half a minute to load a room).
- A PAL Saturn, chosen in `game.cfg`: 50 frames a second of 313 lines, the PAL dot clocks, the VDP2's
  PAL status and Europe's area code. Games without it run exactly as before.

## The launcher

`python launcher/package.py` makes one program for Windows and one for Linux that carry this
repository's sources, build the game from your own disc on your PC (in about six minutes, with the
build tools they download once), and start it: [docs/LAUNCHER.md](docs/LAUNCHER.md). They are what a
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
    --headless --frames 3600 --movie games/deepfear/movies/disc_change.txt
python tools/dev.py build
python tools/dev.py check all
python tools/dev.py run
```

With make (Linux, macOS, MSYS2):

```sh
make                                          # build/deepfear/deepfear (interpreter only at first)
make record ARGS="--headless --frames 25100 --movie games/deepfear/movies/new_game.txt"
make record ARGS="--headless --frames 6700 --movie games/deepfear/movies/load_game.txt"
make record DISC="Deep Fear (Europe) (Disc 2).cue" ARGS="--other-disc 'Deep Fear (Europe) (Disc 1).cue' --headless --frames 3600 --movie games/deepfear/movies/disc_change.txt"
make                                          # translate what was recorded, and rebuild
make check FRAMES=9000 MOVIE=games/deepfear/movies/new_game.txt
make run                                      # play, in a window
```

The three recordings are played in that order from no saves: `load_game.txt` loads at the title the
save that `new_game.txt` makes at the Navy Area's air terminal, and `disc_change.txt` starts from disc 2
and loads that save there, so the game asks for disc 1 and the port puts it in ([docs/DISCS.md](docs/DISCS.md)).
Without disc 2 (`dev.py` looks for it beside disc 1, as the launcher does) the last is left out, and its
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
| `tools/audit.sh` | Checks that nothing from the game is committed |
| `scripts/` | A player's setup: the build tools, then the build from the disc (`build_game.py`) |
| `launcher/` | The launchers for Windows and Linux, and `package.py`, which makes them |
| `recomplauncher.json` | What RecompLauncher needs to know to set the game up and start it |

## License

GPL-3.0-only (see [LICENSE](LICENSE)); third-party code is listed in
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

This project is not affiliated with, endorsed by or sponsored by Sega. *Deep Fear* and *Sega Saturn*
are trademarks of Sega. Developed with AI assistance (Claude).
