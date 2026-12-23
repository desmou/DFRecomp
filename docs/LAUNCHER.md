# The launchers, for Windows and Linux

Part of [Deep Fear Recomp](../README.md).

One program, `Deep-Fear-Recomp-Windows-x64.exe` on Windows and `deep-fear-recomp` on Linux, that carries this
repository's sources, has the game built from your own discs on your PC, and starts it. Nothing of the game is in it.
Since v0.1.5 it is the launcher the maintainer's recomps share, desmou/recomp-launcher (version 2, GPL-3.0-only;
[`src/recomp-launcher.txt`](../src/recomp-launcher.txt) records the commit), taken whole into `src/recomp-launcher` by
`scripts/update_launcher.py` and never edited here. What is Deep Fear's is [`release/game.json`](../release/game.json):
its names, colours, the title DEEP over FEAR, the depth gauge down the sidebar, the porthole on the Home page, the
icon, the Saturn's buttons on Controls, the two discs and the game's settings. The Saturn's part (how a Saturn game is
built, started and set) is the shared launcher's `consoles/saturn.json`.

## Building it

```sh
python release/package.py --fetch-windows-tools
```

builds from the committed files (it stops while a tracked file has changes) and writes
`dist/<version>-<sixteen digits>/`: `Deep-Fear-Recomp-Windows-x64.exe`, `Deep-Fear-Recomp-v<version>-Windows-x64.zip`
(the same program with `recomplauncher.json`, for RecompLauncher), `Deep-Fear-Recomp-v<version>-Linux-x64.tar.gz` (the
folder `Deep-Fear-Recomp/` with the Linux program, `recomplauncher.json`, the Read me, the notes and the notices) and
`SHA256SUMS`. `--fetch-windows-tools` downloads the pinned LLVM-MinGW and WinSparkle the first time; the Linux program
is cross-compiled with the same clang against the Linux build-tool pack. `python release/package.py --help` lists the
rest. What each program carries is the files the profile names (`carried`: `scripts/`, `games/`, `satrecomp/` but its
Android part, `docs/`, `tools/dev.py`, `VERSION` and the documents), as Git keeps them; never a disc image, a save, an
archive or a program, nor a file over 2 MiB. `python release/package.py --check` checks without building, and
`python release/check_release.py dist/<folder>` checks a release folder as RecompLauncher would pick from it.

Then `python release/update_tools.py sign dist/<folder>` signs the update feed, with the private half of this
project's key (`%USERPROFILE%\.config\deep-fear-recomp\update-signing.key`, kept outside the repository).

## What a player does

1. Starts the program, and chooses **Choose disc…**: the image of either Deep Fear (Europe) Saturn disc, its `.cue`
   file with the `.bin` files beside it, or an `.iso`. The other disc is looked for beside it (in the same folder, a
   folder in it, or a folder beside it) and told apart by its header. Without disc 2 the game plays to the end of
   disc 1 and then asks for it ([DISCS.md](DISCS.md)); Build & updates has **Add disc…** for a disc kept elsewhere.
2. A downloaded launcher asks where it is to live: installed for this Windows user (with a Start menu shortcut), or
   portable (everything in a `Data` folder beside it).
3. Waits while the game is built: about six minutes on a fast PC once the build tools are there, most of it the game
   playing its four input recordings to find its code (`scripts/build_game.py`).
4. Clicks **Play**.

The first build needs the internet: for the build tools (one pinned pack, about 200 MB, checked against its SHA-256;
a copy of the same version another recomp project put on the PC is used instead), and for the sources of two small
libraries the toolkit's build fetches. About 1 GB of disk is used, most of it the tools. The disc images are only ever
read, and are needed every time the game is played.

## Where things are kept

| | Installed (Windows) | Portable | Linux, installed |
| --- | --- | --- | --- |
| The launcher | `%LOCALAPPDATA%\Programs\Deep Fear Recomp\<build>\Deep Fear Recomp.exe` | the program's folder | `~/.local/bin/deep-fear-recomp` |
| Your files: `launcher.ini` (the disc, the window), `settings.ini` (the game's settings), `saves/` | `%APPDATA%\Deep Fear Recomp` | `Data` beside the program | `~/.local/share/deep-fear-recomp` |
| What can be made again: `Installations/<16 digits>/MK-81804/` (the build), `Tools/`, `Source/`, `logs/` | `%LOCALAPPDATA%\Deep Fear Recomp` | `Data` | the same as your files |

An installed launcher records its folder and version under `HKCU\Software\Deep Fear Recomp`; it has no entry in
Windows' list of installed apps, and is removed by deleting its three folders and the Start menu shortcut (back up
`saves` first). The digits under `Installations` name what a build is made from (the setup scripts, the game's sources, the
toolkit, the recordings, `VERSION`): a launcher made from other sources builds the game again, keeps the previous
build, and removes older ones.

A launcher before v0.1.5 kept everything in `%LOCALAPPDATA%\Deep Fear Recomp` (Linux: `~/.local/share/Deep Fear
Recomp`), with the installed launcher alone in `%LOCALAPPDATA%\Programs\Deep Fear Recomp`. The first start of v0.1.5
moves your files to their new place, leaves a link where the `saves` folder was, writes every step to `logs\moved.log`, and
says once where they went. The launcher left in the old place hands over to the new one, so a pinned shortcut keeps
working. Its Options page's widescreen and smooth motion move into the game's `settings.ini`.

## The pages

- **Home**: Choose disc…, Build game or Play, whichever is next, and how far a build is.
- **Controls**: Controller (Automatic, Saturn pad, 3D Control Pad), Rumble (Off, Low, Medium, High), Run-ahead (Off,
  1 frame, 2 frames), Touch controls (Automatic, On, Off), and what each Saturn button is on a keyboard and on a
  gamepad.
- **Display**: Window mode (Windowed, Fullscreen, Borderless), Window size (2x to 6x), Scaling mode (Fit, Whole
  pixels, Stretch), Frame rate (Original, 60 or 120 fps: [SMOOTH_MOTION.md](SMOOTH_MOTION.md)), Aspect ratio
  (Original (4:3), Widescreen (16:9, experimental) or Square pixels: [WIDESCREEN.md](WIDESCREEN.md)), VSync, CRT
  output (Off, TV, Arcade monitor) and CRT screen (Auto, Main, Second, Third, Fourth).
- **Graphics**: Scaling filter (Sharp, Smooth, or one of RetroArch's shaders: CRT Geom, CRT Lottes, CRT Royale, CRT
  Guest, CRT Light, four kinds of scanlines, xBRZ, ScaleFX, Your own).
- **Interface**: FPS counter.
- **Build & updates**: Build again, the discs the game reads (with Add disc… and Forget added), the log, the folders,
  the Read me, the version, and on Windows Check for Updates… and Check for launcher updates automatically.

Every setting is kept in the game's own `settings.ini`, so the launcher, the game's menu (Esc while playing) and
RecompLauncher show and change the same choice. Window mode is there too (an earlier launcher kept it in
`launcher.ini`); F11 and Alt+Enter switch it while playing, and keep it. Window size, CRT output and CRT screen take
effect when the game next starts. The keys and gamepads are set in the game's own menu.

## Settings in three places

Every setting a player can change is in three places, under the same name, choices and default: the game's menu, this
launcher and RecompLauncher (the shared launcher's `docs/RULES.md` and `docs/SETTINGS.md`), all three reading and
writing the same key of `settings.ini`. The menu's tabs are the standard's: the Saturn runtime gives each setting its
tab, name and choices (`satrecomp/port/settings_standard.cpp`), and the shared launcher's `consoles/saturn.json`
offers the same.

One departure from the standard's names, recorded as its rules ask: Window size's choices are written 2x to 6x, not
2× to 6×, in all three places, because the menu's dot font has no ×.

A `settings.ini` from an earlier version is read into today's keys once, by the launcher (the profile's `moves`) and
by the game as it starts: Scaling's Whole pixels and Picture shape's whole window become Scaling mode, Scaling's
Smooth and the Shader become Scaling filter, Picture shape's square pixels become Aspect ratio's Square pixels, and
Full screen as borderless becomes Window mode's Borderless. `launcher.ini`'s `fullscreen` line becomes Window mode.

## Updates

The Windows launcher updates itself through [WinSparkle](https://github.com/vslavik/winsparkle) 0.9.4. Each release
carries an update feed, `appcast.xml`, signed with this project's own Ed25519 key; the launcher checks the feed and the
program it names with the public half, [`release/update-public-key.txt`](../release/update-public-key.txt), built into
it. The launchers from v0.1.0 on take an update the same way (the new program is started with `--apply-update` and
takes the old one's place). A launcher RecompLauncher manages leaves its updates to RecompLauncher. On Linux, download
the new tarball and start the program in it: it offers to update the installed one.

## For RecompLauncher, and for scripts

```text
--prepare-content --game=DISC [--other-disc=DISC]
--play [--game=DISC] [--other-disc=DISC] [--windowed|--fullscreen|--borderless] [--window-size=2x|3x|4x|5x|6x]
       [--scaling-mode=fit|whole|stretch] [--smooth-motion=off|60|120] [--aspect=4:3|16:9|square] [--vsync=off|on]
       [--crt-output=off|tv|arcade] [--crt-screen=auto|main|second|third|fourth] [--controller=automatic|saturn|3d]
       [--rumble=off|low|medium|high] [--run-ahead=off|1|2] [--touch-controls=automatic|on|off]
       [--scaling-filter=sharp|smooth|crt-geom|crt-lottes|crt-royale|crt-guest|crt-light|scanlines-light|scanlines-strong|scanlines-ossc|scanlines-dark|xbrz|scalefx|your-own]
       [--fps-counter=off|on]
--verify
```

`--prepare-content` builds with no window and prints `progress <0..1> <text>` lines. `--play` starts the game and
waits for it; the discs given are for that start alone. A setting given to `--play` is written to the game's
`settings.ini` (the window for that start alone; the word `menu` RecompLauncher's earlier profile passed leaves it
as it is). `--verify` runs the built game's first 600 frames with no window. With `RECOMPLAUNCHER=1` or
`RECOMPLAUNCHER_DATA` set, the folder RecompLauncher names takes the place of both of yours.

[`recomplauncher.json`](../recomplauncher.json) tells [RecompLauncher](https://recomplauncher.com) all of this: what
to ask the player for (disc 1, and disc 2 as an add-on), the setup step, how to start the game, where saves, settings
and logs are, and its settings (window, aspect ratio, smooth motion, controller, scaling, VSync), each with In-game
setting first. Its `prepare.done` names the folder a build is made in: `python release/package.py --write-manifest`
rewrites it when what a build is made from changes, and the packager refuses to package while it is behind. The game
is not in RecompLauncher's catalog yet; [`release/launcher-catalogs.json`](../release/launcher-catalogs.json) records
the patterns to ask for.

## Checks

`python -B -m unittest discover -s tests -p "test_*.py"` runs the shared launcher's checks of this game
(`tests/test_shared_launcher.py`): the copy of the launcher, the profile, `recomplauncher.json`, what the packages
carry, the release check and the update feed. The shared launcher's own tests (in its repository) build both
launchers for a made-up Saturn game and draw their pages.
