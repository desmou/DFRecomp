# Rumble

Part of [Deep Fear Recomp](../README.md).

The Saturn's pad had no motor, so the game never asks for this: it is added. High by default, for
a gamepad that can rumble; Rumble on the Controls tab of the launcher, of the menu that Esc opens
(or Start and Back together on a gamepad) or of RecompLauncher makes it Medium, Low or Off, and
`--features rumble=1` turns it off for one run.

| What happens | Rumble |
| --- | --- |
| John is killed | Strong, 0.6 s |
| John is hurt | Medium, 0.15 to 0.25 s: longer and stronger the more of his life the hit took |
| John fires | A short kick, 0.1 s |
| A monster is killed | A tap of the small motor, at most one every 10 frames |

These are the strengths that Mega Man 7, V and 8 Recomp and Shining the Holy Ark Recomp use, put to a
game where the player shoots. The lengths are the ones those ports share.

## How it knows

Two routines of the game's are watched as they run, and nothing is changed: both carry on as they
were (`games/deepfear/src/rumble.cpp`; the addresses are in `games/deepfear/src/deepfear.h`). Each is
known by a hash of its code, so a disc whose code differs there shakes nothing rather than the wrong
thing.

- **The gauges** (`0x06007440`) are brought up to date by the game once a frame, while John can be
  played: not in the movies, the menus or the scenes. Each time, John's life (16.16 at `0x060B62DC`:
  1000 at the start), his weapon (the byte at `0x060B62C0` and the table it is read from) and the
  rounds the gauges show (the word at `0x0605A4FE`: the clips left times a clip's size, and the rounds
  in the clip) are compared with the last time.
  - **Hurt**: life went down by 10 or more. A blow takes 180 in the first fight.
  - **Killed**: life went down to 0 or below.
  - **Fired**: the rounds shown went down by one to three, with the same weapon, while John is alive.
    A new clip, a weapon changed or the gauges shown again after a menu do not count.
- **A monster killed** (`0x0600D66C`) is called for an actor that dies, again on every frame of its
  death. The first call for an actor that is not John and not dying yet is the tap (the state byte at
  `+61` of its record of 76 bytes from `0x060B6150` tells).
- **A saved state loaded**, or a gap of more than 6 frames since the gauges were last seen (a menu, a
  scene, a room loading), starts the watching again, so that what it brings back is not taken for a
  hit or a shot. Frames run ahead (Run-ahead in the menu) are not watched.

## Checking it

`DF_RUMBLE_LOG=1` prints each moment as it comes, with the frame and the values that changed.
With Rumble off, it prints what would have shaken. `SATRECOMP_RUMBLE_LOG=1` prints what is asked of
the gamepad. Over the recordings in `games/deepfear/movies/`:

- `new_game.txt`: John is hurt at frames 22077 (life 1000 to 820) and 22283 (820 to 640), fires ten
  times from 22561 (85 rounds to 75), and the monster is killed at 22807, tapped once.
- `load_game.txt`: John is hurt five times from frame 2620, and killed at 3464.

Nothing shakes in the movies, the menus, the item and map screens or the scenes. It has not yet been
felt on a real gamepad.
