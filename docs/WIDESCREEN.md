# Widescreen (experimental)

Part of [Deep Fear Recomp](../README.md).

Off by default. Where it is turned on:

- the launcher's Display page: **Aspect ratio**, Widescreen (16:9, experimental);
- RecompLauncher: **Aspect ratio**, Widescreen (16:9, experimental);
- the Display page of the menu that Esc opens: **Widescreen (experimental)**, the same setting (`widescreen` in the
  game's `settings.ini`, which the launcher reads and writes too);
- by hand: `--widescreen`, or `--aspect=16:9` to the launcher.

With it on the picture is 16:9, and every screen of the game is shown at 4:3 in the middle of it, with black at
the sides: the rooms, the scenes, the films, the title, the menus and the map. It shows no more of the game than
the 4:3 picture does. The menu's row says so:

> A 16:9 picture with the game at 4:3 in the middle and black at the sides: every room is a picture made for a
> 4:3 screen, and so are the films, the menus and the map, so there is nothing more to show at the sides.
> Experimental. The launcher's switch changes with it.

It is for a 16:9 screen that should not stretch the picture, and for the same switch as the other Saturn
recomps (Shining the Holy Ark, Mega Man 8), whose games do show more at the sides. Stretching the 4:3 picture
to the screen is not widescreen, and the menu's Picture shape setting already does it (Fill, on the Display
page).

## Why every screen stays 4:3

The plan was to find which of *Deep Fear*'s rooms are real-time 3D and which are pictures drawn beforehand,
widen the 3D ones and the view the game culls against, and keep the rest at 4:3 with black at the sides: the
text, the menus, the map and the movies, and every room with a picture behind it. Every room has one:

- **Every room is a picture.** All 206 rooms (`A*.ATR`) have their pictures (`S*.C00` and on, one for each
  camera). The two discs hold the same rooms and scenes, file for file and of the same sizes; only their
  films differ. The VDP1 draws the one for the camera as a single sprite, 336 dots wide and 240 tall,
  from x −8 to 328 (a sprite with command word `0x0012`). The Saturn's own picture is 320 by 256. With the
  VDP2's layers hidden (`SATRECOMP_HIDE_LAYERS=0x3E`, software renderer), the room is still all there. Only
  John, the people with him and the monsters are 3D models, drawn over it.
- **So are the scenes.** The scenes drawn by the game (`MV*.NMO`: the E-Pool, Clancy's on the Control Deck,
  the ERS sub) put the same 3D people over a picture too: their own (`MV*.BG0`, 22 of the 47) or the room's.
  The close-ups (the sub, the elevator with Mookie) are not 3D at all: they are TrueMotion films
  (`MOVIE/MV004M01.AVI`, `MV008M01.AVI`), 320 by 176.
- **The sides would be empty.** A 16:9 picture of the same 256 lines is 427 dots wide, 53 more on each side.
  The room's picture has 8 of them.

So no frame of the game is real-time 3D scenery, and by the rule for rooms drawn beforehand every frame keeps
to 4:3.

## What the sides showed

A build with every frame shown wide (`Game::wideScene` always on, not committed), over `new_game.txt` in a
hidden window on the GPU, showed what the extra width would bring into view that the 4:3 picture hides:

- **A room** (the 2F Passageway, frame 8400): the room's 8 dots more at each side, then a dotted pattern of one
  of the VDP2's layers at both sides, and at the left, over it, pieces of the VDP1's memory: John's textures,
  laid out as a sheet, which the game keeps off the 4:3 picture. No walls, no floor, no doors or monsters.
- **The films** (frames 16500 and 19200 to 21600): the picture stays 320 dots wide, and beyond it are the same
  textures and a cursor the game keeps off the 4:3 picture.
- **The people:** none of the polygons drawn over the rooms passed x 268 in the recordings, and widening the
  view that the game's 3D library tests each corner against (the margin at `0x060FFF8C`) changed nothing the
  VDP1 drew. People standing beyond the room's picture would be over that pattern and those textures.

What came into view is the game's working memory, not more of a room: no enemies, doors or unfinished
geometry, because there are none beyond the picture. The widescreen that is offered covers all of it with
black.

Only the rooms and scenes the recordings reach were seen wide, up to the first monster. The others were
looked at through their files, which are all of these kinds.

## How it is made

`games/deepfear/src/widescreen.cpp` gives the toolkit's widescreen three things:

- `Game::pillarbox`, true for every frame: each is shown at 4:3 in the middle of the 16:9 picture, with black
  at the sides;
- `Game::wideExperimental`: the row is "Widescreen (experimental)";
- `Game::wideHelp`: the row's own words, above, in place of the toolkit's ("more of the stage at the sides"),
  which would not be true here. The toolkit gained `Game::wideHelp` for this (satrecomp `9a516d7`, for any
  game).

`game.cfg` says `widescreen = yes`, so the launchers have Aspect ratio (the shared launcher's Saturn settings,
`consoles/saturn.json`, which pass `--widescreen` too) and `recomplauncher.json` has it.

## Checked

- **On.** The four recordings in widescreen on the GPU, a picture every 50 frames, 766 of them (the logos,
  the films, the title and its Option screen, the rooms, the in-game menu, the map, the game over, disc 2's
  logos, title and "Now Loading..."): each is 940 by 448, and nothing at all is drawn outside the 704 columns
  in the middle (118 to 821), which is 4:3. No pattern, no textures, no cursor at the sides.
- **Off is the Saturn.** With widescreen and smooth motion built in and off, the four recordings give the same
  state hashes at every frame and the same pictures, byte for byte, one every 100 frames, as a build with
  neither (`widescreen = no`, and neither `motion.cpp` nor `widescreen.cpp`):
  [ENHANCEMENTS.md](ENHANCEMENTS.md#for-every-step).
- **The switches.** The menu's row and its words (Display page), the setting saved as the menu sets it
  (`widescreen=1` in `settings.ini`), and the launcher's Options page drawn with the switch beside Start in
  full screen. Not tried: a 16:9 screen, full screen, by eye.
