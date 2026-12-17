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
that something is polygons the game draws anyway, beyond the 4:3 picture. *Deep Fear*'s rooms are not
3D:

- **Each room is one picture drawn beforehand.** The VDP1 draws it as a single sprite, 336 dots wide
  and 240 tall, from x −8 to 328 (a sprite with command word `0x0012`). The Saturn's own picture is 320
  by 256. With the VDP2's layers hidden (`SATRECOMP_HIDE_LAYERS=0x3E`, software renderer), the room is
  still all there. John, the people with him and the monsters are 3D models drawn over it.
- **The sides would be empty.** A 16:9 picture of the same 256 lines is 427 dots wide, 53 more on each
  side. The room's picture has 8 of them. With the toolkit's widescreen forced on for every frame
  (`Game::wideScene`), the sides showed those 8 dots, then a pattern of one of the VDP2's layers: no
  walls, no floor.
- **Nothing more to uncover.** None of the polygons drawn over the rooms passed x 268 in the recordings.
  Widening the view that the game's 3D library tests each corner against (the margin at `0x060FFF8C`)
  changed nothing the VDP1 drew.

Stretching the 4:3 picture to the screen is not widescreen either, and the port's Picture shape
setting already does it (Fill, on the Display page).

## How it is left out

A game says in its `game.cfg` that it cannot be wide: `widescreen = no` (`games/deepfear/game.cfg`).
The toolkit then registers no widescreen row, turns `--widescreen` into a 4:3 picture and leaves the
switch out of its own launcher (`satrecomp/docs/FEATURES.md`, Widescreen). This project's launcher
(`launcher/LauncherWin.cpp`, `LauncherLinux.cpp`) has no such switch either. It still accepts the
`--aspect=16:9` and `--aspect=4:3` launch options, so an old launch option does not stop the game
starting, and gives 4:3 for both.
