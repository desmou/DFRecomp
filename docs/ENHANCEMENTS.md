# Enhancements

Part of [Deep Fear Recomp](../README.md). What the port adds of its own, as
[Shining the Holy Ark Recomp](https://github.com/desmou/STHARecomp) and
[Mega Man 8 Recomp](https://github.com/desmou/MM8Recomp) add theirs. It also covers what was looked at and
left out, and why. Each section says what was found about the game, what was made and how it was checked.

| What | State |
| --- | --- |
| Rumble | Done: on by default ([RUMBLE.md](RUMBLE.md)) |
| Controller: the 3D Control Pad's stick | Done: Automatic by default ([CONTROLS.md](CONTROLS.md)) |
| Widescreen | Not offered: the rooms are pictures drawn beforehand, no wider than the screen ([WIDESCREEN.md](WIDESCREEN.md)) |
| Smooth motion | Done: 60 and 120 a second, drawn by the game, off by default ([SMOOTH_MOTION.md](SMOOTH_MOTION.md)) |
| A 60 Hz mode | Not offered: the game times everything in frames ([PAL.md](PAL.md#no-60-hz-mode)) |
| FPS counter | Done: the toolkit's, with PAL rates in its text |
| VDP1 shadow, half transparency and mesh on the GPU | Nothing to do: the game uses none of them |
| The movies | Checked: full rate on both discs |
| The disc change | Done: [DISCS.md](DISCS.md) |

## For every step

- **Off is the Saturn.** Each feature can be turned off. With every feature off,
  `python tools/dev.py check all --off` passes for every recording: translated code and interpreter alike, two
  runs alike, for all their frames. With the defaults, `python tools/dev.py check all` passes as well.
- **What is found out about the game** (the addresses of its routines and of what it keeps in memory) goes in
  `games/deepfear/src/deepfear.h`, and the code in `games/deepfear/src/`, one file per feature (`rumble.cpp`,
  `motion.cpp`, `discs.cpp`). It is registered from `game.cpp`. A routine of the game is watched by a lift
  (`lift.h`: its address, size and hash), so a disc whose code differs there is left alone.
- **The toolkit** is changed only in its own clone (beside this repository, branch `df`), committed there, and
  copied in with `satrecomp/tools/sync-toolkit.sh`. Each change is made for any game, is listed in
  `THIRD_PARTY_NOTICES.md`, and was checked against Mega Man 8's and Shining the Holy Ark's recordings: both say
  OK twice on the toolkit's last commit.
- **Tests** run with no window and no sound (`--headless`, `SDL_AUDIODRIVER=dummy`) from the recordings in
  `games/deepfear/movies/`, or in a hidden window (`SATRECOMP_WINDOW_HIDDEN=1`, with `SATRECOMP_WINDOW_KEYS` for
  keys and the mouse). They are judged by what they print and by pictures (`--shot-every N:PREFIX`).
- **Nothing from the game** is committed (`tools/audit.sh`).

## STHA's way and MM8's

The port is made as Shining the Holy Ark's is (the same toolkit branch it started from, the same layout, the
same launchers and setup). Some things come from Mega Man 8's port, and where the two differ, STHA's way was
taken:

- **Updates: MM8's.** STHA's launcher has the updater's code, but its releases carry no feed. Here, as in MM8's,
  `launcher/appcast.py` signs a feed (`appcast.xml`) with a new Ed25519 key made for this project, and the
  Windows launcher checks for updates through WinSparkle with the public half (`launcher/update-key.pub`). The
  private half is kept outside the repository, at `%USERPROFILE%\.config\deep-fear-recomp\update-signing.key`.
- **The changelog: MM8's.** `CHANGELOG.md`, and `launcher/notes-<version>.md` for each release.
- **Rumble's lengths: MM8's.** They are the ones MM8, STHA and the other recomps share.
- **Developer saves: after MM8's.** MM8's `tools/devsaves.py` makes save states at a stage's start by setting the
  game's memory. Here `tools/devsaves.py` makes a disc 2 save from a disc 1 one (a byte of the save's data), to
  reach the change from disc 1 to disc 2 without playing disc 1 to its end. It is never shipped, and the save it
  makes is kept in `work/`.
- **The other disc: neither.** MM8's `--extra-disc` reads files from another release of the game. STHA has one
  disc. This game's two discs needed something new in the toolkit (a game on several discs: `--other-disc`, the
  drive's disc change, the menu's Change disc), made for any game ([DISCS.md](DISCS.md)).
- **Smooth motion: STHA's.** MM8's moves the VDP1's sprites part of the way by what the game names. STHA's has the
  game draw each picture in between itself (`Game::betweenRuns`). Here the people are 3D models drawn over a
  picture of the room, so only STHA's way applies.
- **Widescreen: neither.** Both offer it. This game's rooms cannot be wider ([WIDESCREEN.md](WIDESCREEN.md)).
- **The launchers: STHA's, with their own look.** The Win32 and Linux launchers are STHA's, with disc 2 found
  beside disc 1, the Controller setting, and the widescreen option left out. Their artwork is new and drawn
  in code, as STHA's crystal is: the icon (`launcher/launcher_icon.py`) and the Home page are a porthole on deep
  water, with light from above, bubbles, a warning lamp and a depth gauge, in dark teal with a lamp's orange.
  Nothing in them is taken from the game.
- **The README and the documents: STHA's.** The README follows STHA's voice and its order of sections, and this
  file follows STHA's `docs/ENHANCEMENTS.md`. The documents for each feature are named as both ports name them.

The PS2 recomps (Mega Man X7 and X8, and the rest on ps2-native-recomp) have more: frame generation, HDR,
button prompts, a stick dead zone, a free camera. Those are features of their toolkit, not of satrecomp, and
none of the Saturn recomps has them. The Saturn recomps share the toolkit's own: the menu, save states,
run-ahead, speed, pause, rebinding, CRT shaders, scaling and VSync, and Deep Fear has all of these.

## Rumble

The Saturn's pad had no motor, so this is new, and on by default: a kick when John fires, a shake when he is
hurt (longer and stronger the more of his life the hit took), a strong one when he is killed, and a tap when a
monster is killed. The table and how each is found are in [RUMBLE.md](RUMBLE.md).

**Found.** The game brings its gauges up to date once a frame while John can be played (`0x06007440`). John's
life, his weapon and the rounds the gauges show are all there, so a hit and a shot can be told from what
changes between two calls. Monsters die through one routine (`0x0600D66C`), called on every frame of a death.
Bosses and explosions, which MM8's table also has, were not found in what the recordings reach: the first
monster is the only one in them.

**Made.** `games/deepfear/src/rumble.cpp`: two lifts that watch, and change nothing. A saved state loaded, a
gap of more than 6 frames (a menu, a scene, a room loading) or frames run ahead start the watching again.

**Checked.** With `DF_RUMBLE_LOG=1`, over the recordings: the two hits and ten shots in `new_game.txt`, the
monster killed with one tap, five hits and the death in `load_game.txt`; nothing in the movies, the menus, the
scenes or the item and map screens. Not felt on a real gamepad.

## Controller: the 3D Control Pad's stick

**Found.** *Deep Fear* knows the Saturn's 3D Control Pad. In its analog mode the game turns John to where the
stick points, as the camera sees the room, and walks him there. On a Saturn without that pad, he turns with
left and right and walks with up and down.

**Made.** In the toolkit, for any game whose sources say it knows the pad (`Game::analogPad`): the SMPC answers
with the 3D Control Pad (peripheral ID `0x16`, the stick's x and y and the two triggers) while the gamepad's
left stick is in use, and with the ordinary pad when the d-pad or an arrow key is pressed. Controller, on the
Controls page, chooses Automatic (that), Saturn pad (the stick is the d-pad, as before), or 3D Control Pad
(always, with the d-pad and the keys pushing its stick all the way). Input recordings keep the stick in two
more columns. RecompLauncher has the setting too, and the launchers take `--controller=`.

**Checked.** `disc_change.txt` ends with a walk on the stick (right, then up and to the left): John walked to
where it pointed, as the camera showed the room, and the recording plays back the same. Half way gives the
same speed as all the way. The 3D Control Pad choice's keys and d-pad were checked by reading the code: a
recording cannot show them, as it holds what the game was given. Not tried with a real gamepad's stick.

## Widescreen: not offered

**Found.** Each room is one picture drawn beforehand: a VDP1 sprite 336 dots wide, from x −8 to 328, where the
screen shows 320. A 16:9 picture needs 53 more dots on each side, and the room has 8. Forced on with the
toolkit's widescreen, the sides showed a pattern from a VDP2 layer. The 3D people never passed x 268 in the
recordings, and widening the view the game culls against changed nothing. Details in
[WIDESCREEN.md](WIDESCREEN.md).

**Made.** In the toolkit, `widescreen = no` in a game's `game.cfg` (for any game whose scenes are as wide as
the hardware's picture): the port and the launcher offer no widescreen, and `--widescreen` gives 4:3 with a line
saying why. Both launchers accept `--aspect` and ignore it.

## Smooth motion

**Found.** The game draws a new picture every other frame, 25 a second. John and the others are models of
parts, drawn from a place and three turns that two small routines hand the two drawers. The rooms do not move,
because they are pictures. 60 and 120 do not go a whole number of times into PAL's 50 frames a second.

**Made.**
- **In the toolkit:** pictures in between for a game whose rate does not divide the screen's. They are put at
  the rate's own ticks (one or two a frame at 60, two or three at 120), each drawn as far along as its tick is
  into the frames that show the next picture. The game's swap of pictures is learned (here, two frames after it
  drew) so that the ticks fall evenly. NTSC games keep the way they had: STHA's and MM8's checks, and STHA's
  pictures in between at 60 and 120, are the same as before the change.
- **In the game:** `games/deepfear/src/motion.cpp` keeps what each drawer was given in the frames that count.
  In a run made again for a picture in between, it gives a place and turns part of the way, and leaves the
  game's own records alone. A picture gets pictures in between only when somebody moved a little: not at a jump,
  a cut, a door or a scene's change of place.

**Checked.** The pictures in between are the game's own drawing (byte for byte the same as the game drawing
with the people that far along). John moves the same step at every tick. None are made in the movies, the title
or the menus. Built in and off, the pictures are byte for byte those of a build without it. 60 keeps full speed
in a window; 120 falls to half speed while John walks, as Shining the Holy Ark's falls to two thirds while its
camera turns. Making 120 keep up would need the pictures put up on a thread of their own, which is left to the
maintainer. The measurements and what it costs are in [SMOOTH_MOTION.md](SMOOTH_MOTION.md). Not watched on a
real screen.

## A 60 Hz mode: not offered

The game times everything in frames, its streamed voices and movies keep their own pace, and its 256-line
picture does not fit an NTSC screen. So a 60 Hz Saturn would make it play 6/5 as fast, with the voices behind
the scenes ([PAL.md](PAL.md#no-60-hz-mode)). Smooth motion is what gives 60 and 120 a second.

## FPS counter

The toolkit's, as Shining the Holy Ark's port made it (its step 4): Off or On on the Display page, and no
launcher option. Three rates over the last second sit in the picture's top left corner: FPS (the pictures sent
to the screen), GAME (the Saturn's frames, 50 at full speed here) and NEW (the new pictures the VDP1 drew, and
the pictures in between). As in STHA's port, the game's sources need nothing for it: the graphics card counts
the new pictures. The toolkit's text for it now gives a PAL game's rates (NEW is 25 in the rooms without smooth
motion, and 60 or 120 with it while somebody moves) where it gave NTSC's.

**Checked** (hidden window, `load_game.txt`, John walking at frame 1960, then still on the title):

| Smooth motion | FPS | GAME | NEW |
| --- | --- | --- | --- |
| Off | 49.9 | 49.9 | 20.9 (the second after a door, frame 1907; 25.0 at frame 3300) |
| 60 a second | 59.9 | 49.9 | 55.9 |
| 120 a second | 63.5 | 26.8 | 63.5 |

NEW is 25 without smooth motion and close to the pictures sent with it, as it should be. At 120 the game
falls to half its speed while John walks (GAME 26.8): [SMOOTH_MOTION.md](SMOOTH_MOTION.md) says why.

## VDP1 drawing modes: nothing to do

The toolkit's graphics card draws all of the VDP1's modes but shadow, half transparency and the MSB, and it
says at exit how many commands asked for them. Over the three recordings (35,700 frames, on the GPU) none did.
A count added for the purpose (taken out again) found no command in the mesh mode either. So there was nothing
to move to the GPU, and no mesh to draw as transparency. The game asks for Gouraud shading (2.2 million
commands in the recordings), which the GPU already draws.

## The movies

The movies are TrueMotion films (Duck's, its logo first on both discs) with ADX sound (CRI's). Each picture
change was counted in pictures written for every frame:

| Disc | Movie | Pictures a second |
| --- | --- | --- |
| 1 | Sega's logo (frames 1220 to 1416 of `new_game.txt`) | 15.3 |
| 1 | The opening (1783 to 2607, Start pressed at 2600) | 15.1 |
| 1 | Under the sea, after the E-Pool scene (4551 to 5306) | 15.1 |
| 2 | The title's movie, left alone at the title (1635 to 4322, 54 s) | 15.1 |

The rooms and scenes between them run at 25. A TrueMotion film of 15 a second shows each picture for 3 or 4
of the Saturn's 50 frames, and the gaps measured were those, with now and then 2 or 5. No film stopped or ran
short of its rate.

The sound was written out as it went (`SATRECOMP_AUDIO_DUMP`, 108.2 s for 5,400 frames at 49.92 a second) and
measured frame by frame. Sega's logo is silent. The opening's sound begins in its dark first seconds and
stops at frame 2603, with Start pressed at 2600, as its pictures do (their last change is at 2607). The
undersea movie's sound runs from frame 4542 to 5303 and its pictures change from 4551 to 5306: the film and
its sound take the same time, so neither fell behind the other. Disc 2's title movie plays over the title's
music, so its ends cannot be told apart by level, and its sound was not compared. Not listened to.

## The disc change

Both directions, Change disc from the menu, save states with the disc, and what happens without the other
disc: [DISCS.md](DISCS.md).

## The toolkit's own, with this game

Checked in a hidden window on the final build, from `load_game.txt`:

- **The menu** (Esc) opens and closes, and its Game and Display pages are there.
- **Save states:** F5 at frame 1700, then F9 at 2300: the picture three frames after each is byte for byte the
  same.
- **Change disc** (clicked in the menu): "disc 2 put in (the menu's Change disc)", and disc 2's logos, title
  and title movie follow.
- **Reset** (clicked twice, as it asks): the game starts again from disc 1's logos.
- **Run-ahead** (1 frame), **speed** (1.5x: 300 frames in 200 of the window's passes, then Full again) and
  **pause** (P) work, with their notes.
- **Saves:** `load_game.txt` loads in a new process the save `new_game.txt` made, and `disc_change.txt` loads
  it from disc 2 (`dev.py check all`).
- **Export pictures** is not offered: it needs a game's sources to name its pictures, and neither Shining the
  Holy Ark's nor Mega Man 8's does.

A real gamepad, the keyboard by hand and the sound by ear are for the maintainer to try.

## Proposals: what else the game could have

Not made, and not started without the maintainer's word:

- **Export pictures**, for the room pictures and the files' screens, as the toolkit offers (`Game::exportPictures`).
  The rooms are on the discs as sprites, so they could be written as PNG files.
- **Bosses and explosions in the rumble table**, once a recording reaches a boss: the routine that kills a
  monster is already watched, and a boss would need telling apart.
- **Smooth motion for the close-up scenes** (the elevator's): their people are drawn by another routine, which
  could be given its places as the room's drawers are.
