# Widescreen: not offered

Part of [Deep Fear Recomp](../README.md).

The other Saturn recomps (Shining the Holy Ark, Mega Man 8) can show their games wide. *Deep Fear*
cannot, so the port offers no widescreen at all. The launcher's Options page has no Widescreen switch.
RecompLauncher has no Aspect ratio setting, and the Display page of the menu that Esc opens has no
Widescreen row. `--widescreen` given by hand still gives the 4:3 picture, and the game says so:

```
widescreen: not for this game (its scenes are as wide as the hardware's picture): 4:3
```

## Why

A widescreen picture shows more at the sides only where the game has something there. In a 3D game,
that something is polygons the game draws anyway, beyond the 4:3 picture. The plan was to find which of
*Deep Fear*'s rooms are real-time 3D and which are pictures drawn beforehand, widen the 3D ones, and keep the
others at 4:3 with black at the sides, as the menus, the map and the movies would be. Every room is a picture
drawn beforehand, so every room stays 4:3, and nothing is left to widen:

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

## What the sides showed

A build with the switch let through and every frame shown wide (`Game::wideScene` always on, not committed),
over `new_game.txt` in a hidden window on the GPU:

- **A room** (the 2F Passageway, frame 8400): the room's 8 dots more at each side, then a dotted pattern of one
  of the VDP2's layers at both sides, and at the left, over it, pieces of the VDP1's memory: John's textures,
  laid out as a sheet, which the game keeps off the 4:3 picture. No walls, no floor, no doors or monsters.
- **The films** (frames 16500 and 19200 to 21600): the picture stays 320 dots wide, and beyond it are the same
  textures and a cursor the game keeps off the 4:3 picture.
- **The people:** none of the polygons drawn over the rooms passed x 268 in the recordings, and widening the
  view that the game's 3D library tests each corner against (the margin at `0x060FFF8C`) changed nothing the
  VDP1 drew. People standing beyond the room's picture would be over that pattern and those textures.

What came into view is the game's working memory, not more of a room: no enemies, doors or unfinished
geometry, because there are none beyond the picture. Stretching the 4:3 picture to the screen is not
widescreen either, and the port's Picture shape setting already does it (Fill, on the Display page).

Only the rooms and scenes the recordings reach were seen wide, up to the first monster. The others were
looked at through their files, which are all of these kinds.

## How it is left out

A game says in its `game.cfg` that it cannot be wide: `widescreen = no` (`games/deepfear/game.cfg`).
The toolkit then registers no widescreen row, turns `--widescreen` into a 4:3 picture and leaves the
switch out of its own launcher (`satrecomp/docs/FEATURES.md`, Widescreen). This project's launcher
(`launcher/LauncherWin.cpp`, `LauncherLinux.cpp`) has no such switch either. It still accepts the
`--aspect=16:9` and `--aspect=4:3` launch options, so an old launch option does not stop the game
starting, and gives 4:3 for both.
