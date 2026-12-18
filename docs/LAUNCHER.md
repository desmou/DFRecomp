# The launchers, for Windows and Linux

Part of [Deep Fear Recomp](../README.md).

One program, `Deep-Fear-Recomp-Windows-x64.exe` on Windows and
`Deep-Fear-Recomp-Linux-x64` on Linux, that carries this repository's sources, has the game
built from your own disc on your PC, and starts it. Nothing of the game is in it. It is
[Shining the Holy Ark Recomp](https://github.com/desmou/STHARecomp)'s launcher, by the same maintainer, with
this game's second disc found beside the first and its updates turned on as
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp)'s are; their window and packaging code came from
[Command Mission Recomp](https://github.com/desmou/MMXCMRecomp)'s.
The Linux one has the same window, pages and files; what is its own is in [On Linux](#on-linux).

## Building it

With the build tools on the search path (clang++ of an LLVM-MinGW toolchain with its windres, and
zlib; the `cmake-clang-v1` pack's `env` script sets all of it):

```sh
python launcher/package.py
```

writes `dist/<version>-<sixteen digits>/Deep-Fear-Recomp-Windows-x64.exe`, about 6 MB (half of
it the updater, WinSparkle: [Updates](#updates)), and beside it
`Deep-Fear-Recomp-v<version>-Windows-x64.zip`: the same program with `recomplauncher.json`, for
RecompLauncher (below). It also writes `Deep-Fear-Recomp-v<version>-Linux-x64.tar.gz`: the Linux
program, about 7 MB, with `recomplauncher.json` and `THIRD-PARTY-LICENSES.txt`. The same clang makes it
(clang is a cross-compiler for Linux as it is), with the system root, SDL 3 and zlib of the Linux
build-tool pack, which `package.py` downloads once (about 830 MB, pinned by its SHA-256) and unpacks only
those parts of; Dear ImGui and the Inter typeface come pinned too, as the toolkit's launcher pins them.
`DF_UPDATE_TOOLS` names the folder these downloads are kept in (another recomp project's, say, to
download them once for both). `--system windows` or `--system linux` builds one of them. What goes
into each is the files git tracks here that a player's build or the Read me button needs
(`launcher/package.py` lists them, and refuses the file types of disc images, saves and programs);
`python launcher/package.py --check` says how many without building.

## What a player does

1. Starts the program, and chooses where it lives: **Install** (for this Windows user, with a Start
   menu shortcut) or **Keep it in this folder** (portable: a `Data` folder beside the program). A
   program with a `Data` folder beside it already is portable and does not ask.
2. Clicks **Choose disc…** and picks the image of either Deep Fear (Europe) Saturn disc: its `.cue`
   file with the `.bin` files beside it, or an `.iso`. The other disc is looked for beside it (in the
   same folder, a folder in it, or a folder beside it), told apart by its header, and the line on the
   Home page says whether it was found. The game is built from disc 1. Without disc 2 the game plays to
   the end of disc 1 and then asks for it ([DISCS.md](DISCS.md)).
3. Waits while the game is built: about six minutes on a fast PC once the build tools are there (5 min 55 s
   on an i9-12900K), most of it the game playing its four input recordings to find its code
   (`scripts/build_game.py`). The window shows how far it is.
4. Clicks **Play**.

The first build needs the internet: for the build tools (one pinned pack, about 200 MB, checked
against its SHA-256; a copy of the same version that another recomp project already put on the PC is
used instead), and for the sources of two small libraries the toolkit's build fetches, each pinned
the same way. About 1 GB of disk is used, most of it the tools.

The disc image is only ever read, and is needed every time the game is played.

## Where things are kept

Everything is in one folder: `Data` beside the program when it is portable, and
`%LOCALAPPDATA%\Deep Fear Recomp` when it is installed. The installed program itself is
`%LOCALAPPDATA%\Programs\Deep Fear Recomp\Deep Fear Recomp.exe`, and the Start
menu shortcut is `Deep Fear Recomp`. Neither needs administrator rights, and nothing goes in
the registry. To remove an installed launcher, delete those two folders and the shortcut (back up
`saves` first). The folder, named `Data` below for both:

| Path | What |
| --- | --- |
| `Data/Source/<16 digits>/` | The sources, unpacked from the program |
| `Data/Tools/` | The build tools, if the PC had none to share |
| `Data/Installations/<16 digits>/MK-81804/` | What is built from the disc: `native/deepfear.exe`, and `ready` once it has been built and started |
| `Data/launcher.ini` | The disc chosen, and the Options page's choices (widescreen, full screen, smooth motion) |
| `Data/settings.ini`, `Data/saves/` | The game's own settings, and its saves |
| `Data/logs/` | `setup.log` and `play.log` |
| `Data/Updater/` | The updater's files, once it is on ([Updates](#updates)) |

The digits under `Installations` name what a build is made from (the game's sources, the toolkit,
the recording, the build scripts). A launcher made from other sources builds the game again and
then removes the older build.

## On Linux

The `Deep-Fear-Recomp-v<version>-Linux-x64.tar.gz` file holds the program. Unpack it into a
folder of your own and start `Deep-Fear-Recomp-Linux-x64`. The first time, it asks where it
is to live, as the Windows one does: **Install** copies it to `~/.local/bin/deep-fear-recomp`,
with an entry in your applications menu (`~/.local/share/applications/deep-fear-recomp.desktop`
and its icon), and keeps its `Data` folder in `~/.local/share/Deep Fear Recomp`; **Keep it in
this folder** puts `Data` beside the program. Then **Choose disc…**, as on Windows; you can also drop
the disc image on the window, or start the program with its path.

It runs on any 64-bit x86 Linux with glibc 2.35 or newer: Ubuntu 22.04 and later, Fedora 36 and later,
Debian 12, Arch, SteamOS 3 (in desktop mode on a Steam Deck). It needs no packages of its own. SDL opens
X11 or Wayland, and the sound system, itself. Choose disc… uses the desktop's own file chooser (through
xdg-desktop-portal, or zenity where that is missing); with neither, drop the disc on the window.

The setup (`scripts/prepare_linux.sh`) needs the internet the first time, for the Linux build-tool
pack: about 830 MB to download and 2.6 GB unpacked, with its own compiler and system root, so nothing
from your distribution is needed but `curl` or `wget` and `unzip`, `bsdtar` or `python3` to unpack it.
A copy of the same pack that another recomp project put in `~/.local/share/retcomm/toolchains/` is
used instead. The game it builds is `Data/Installations/<16 digits>/MK-81804/native/deepfear`.

The Linux launcher has no updater: the Build page has **Releases page** in place of the update
buttons.

## The pages

- **Home**: Choose disc…, Build game or Play, whichever is next, and how far a build is.
- **Options**: Widescreen (16:9, experimental), starting in full screen, and Smooth motion, used the next
  time the game starts. Widescreen keeps every screen at 4:3 in the middle ([WIDESCREEN.md](WIDESCREEN.md)),
  and the menu's Widescreen row changes the switch with it. Smooth motion is As set in the game's menu (the
  default: the menu's Display page decides), Off, 60 a second or 120 a second; any but the first is given to
  the game each time it starts, over the menu's ([SMOOTH_MOTION.md](SMOOTH_MOTION.md)). RecompLauncher's own
  Smooth motion setting comes before the page's. The rest of the options (the picture, the sound, run-ahead,
  the controller, the keys and gamepads) are in the port's own menu, which Esc opens while playing.
- **Controls**: what each Saturn button is on a keyboard and on a gamepad.
- **Build**: Build again, Choose another disc…, the log, the Data folder, the Read me, and the
  version; on Windows Check for updates and Check for updates once a day ([Updates](#updates)), and on
  Linux **Releases page**.

## Updates

The Windows launcher updates itself as Mega Man 8 Recomp's does, through
[WinSparkle](https://github.com/vslavik/winsparkle) 0.9.4 (pinned by its SHA-256). Each release carries an
update feed, `appcast.xml`, signed with this project's own Ed25519 key. `launcher/package.py` writes it into
the release folder beside the program when the private half of the key is on the PC that makes the release
(`%USERPROFILE%\.config\deep-fear-recomp\update-signing.key`, kept outside the repository; `launcher/appcast.py
feed` writes it by hand), with `launcher/notes-<version>.md` as its notes. The launcher checks the feed and the
program it names with the public half, `launcher/update-key.pub`, built into it. **Check for updates** on the Build page asks at once, and **Check for
updates once a day** asks by itself. A launcher RecompLauncher manages leaves its updates to RecompLauncher.
The Linux launcher has no updater: its Build page has **Releases page**.

## For RecompLauncher, and for scripts

```text
--install
--prepare-content [--game=DISC] [--rebuild]
--play [--game=DISC] [--other-disc=DISC] [--fullscreen|--windowed] [--aspect=16:9|4:3]
       [--scaling=menu|sharp|whole|smooth] [--vsync=off|on] [--smooth-motion=menu|off|60|120]
       [--controller=menu|automatic|saturn|3d]
```

`--install` installs the program for this Windows user (on Linux, for this user as Install does), with no
window, and prints where. `--prepare-content` builds with no window and prints `progress <0..1> <text>`
lines; a disc that is not the right one gets `wrong-input game <reason>` and exit code 2. `--play` starts
the game and waits for it; `--other-disc` gives disc 2 where it is not beside the first; `--aspect` (16:9 for
widescreen, 4:3 without), `--scaling`, `--vsync`, `--smooth-motion` and `--controller` are for that start alone
(the game's own settings are left as they are when they are not given). With `RECOMPLAUNCHER=1` or
`RECOMPLAUNCHER_DATA` set, the folder RecompLauncher names takes the place of `Data`.

[`recomplauncher.json`](../recomplauncher.json), at the top of this repository, tells
[RecompLauncher](https://recomplauncher.com) all of this: what to ask the player for (disc 1, and disc 2 as
an add-on, each told apart by its header), the setup step, how to start the game, where saves, settings and
logs are, and the options it shows (window, aspect ratio, smooth motion, controller, scaling, VSync). It has no `dumps` entry (the disc's record for RecompLauncher's verified badge)
yet: that is to be Redump's record of the data track, checked against Redump itself. It reaches players
only in the release zip and the Linux tarball. Its `start` and `prepare` name both programs, and each
system runs its own. Its `prepare.done` names the folder a build is made in, which changes whenever what
a build is made from does: `launcher/package.py` refuses to package while the file is behind, and says
what to write. To try it, unpack the zip into a folder and add that folder in RecompLauncher under
Settings → Developers → Developer tools → Add a build.

The game is not in RecompLauncher's catalog. Its release files are named as Mega Man 8 Recomp's are,
whose catalog entry picks them by these patterns: `Deep-Fear-Recomp-Windows-x64.exe` for
Windows and `Deep-Fear-Recomp-*-Linux-x64.tar.gz` for Linux. `launcher/release_check.py`
checks that RecompLauncher would pick exactly one right file for each system by those patterns and by the
file names alone; `package.py` runs it on every folder it makes, and CI on the Linux build. It carries a
port of RecompLauncher's rules at a pinned commit, and `--self-test` runs them on known cases.

Starting the program with the path of a disc image (or dropping the image on it) opens the window
and sets the game up from that disc.

## Trying it without a window

```text
--screenshot PREFIX [PERCENT] [building]    each page as PREFIX-<page>.png
--selftest PREFIX DISC                      a whole setup, as a click on Choose disc… starts it
```

Neither shows a window. `DF_DATA` names another folder than `Data` for a test, and
`DF_TOOL_CACHE` another place for the tools.

## Not there yet

- Nobody has played through either launcher by hand yet. Each was run from an empty folder with disc 1,
  then `--play` started the game, which reached its title in a hidden window:
  - the Windows one with `--prepare-content` and `RECOMPLAUNCHER_DATA` set, as RecompLauncher runs it
    (5 min 55 s, with the build tools already on the PC);
  - the Windows one Portable, with a `Data` folder beside it (5 min 54 s);
  - the Linux one on Ubuntu 22.04 under WSL, the same way as RecompLauncher (7 min 50 s, the 833 MB of
    build tools downloaded first).

  Their pages were drawn with `--screenshot`. The window used by hand, the file chooser, a dropped disc
  and Install have not been tried.
- Updates are on. v0.1.1 is the first version the feed offers, and the update from v0.1.0 through it has
  not been tried yet ([Updates](#updates)). The Windows program is not signed, so Windows SmartScreen may warn about it.
- A `.chd` image is refused by the setup's disc check, though the game itself reads one.
- The game program is not a Unicode program, so Windows gives it its paths in the PC's code page for
  such programs. Accented letters in the launcher's folder or the disc's are fine on a Western PC. With
  letters that code page lacks, a disc image is given to the game by its folder's short name, where the
  drive keeps short names, and refused with a message where it does not; a launcher folder with such
  letters is refused by the setup, with a message that says to move it.
- No entry in Windows' list of installed apps: an installed launcher is removed by hand (above).
- The setup's `prepare_windows.ps1` shows no progress while the tools download.
