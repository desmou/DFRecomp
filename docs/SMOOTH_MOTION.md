# Smooth motion: 60 and 120 pictures a second

Part of [Deep Fear Recomp](../README.md).

Off unless asked for. *Deep Fear* is a PAL game: the Saturn runs 50 frames a second, and the game draws a
new picture every other frame, 25 a second ([PAL.md](PAL.md)). On a 60 Hz screen a 50 Hz game judders, as
each picture is held for two refreshes or for three. Smooth motion puts a picture on every refresh of a 60 Hz
or 120 Hz screen instead, each drawn by the game itself, with John and the others in the room part of the
way between two of its own pictures. Turn it on with Smooth motion on the Display page of the menu that Esc
opens, Smooth motion on the launcher's Options page or in RecompLauncher's settings, or
`--features smooth_motion=1` (60) or `=2` (120):

```sh
python tools/dev.py run -- --features smooth_motion=1
```

**Does it take the judder away?** In play, yes, for what moves: on a screen of the rate chosen John, the man
with him and the monsters move a step each refresh, evenly. The rooms do not move anyway: each is a picture
from a fixed camera ([WIDESCREEN.md](WIDESCREEN.md)). What it leaves as it was: the movies (15 pictures a
second, as on the Saturn), among them the close-ups (the sub, the elevator), which are movies too, the menus
and the title, and the people's arms and legs, which the game's animation still moves 25 times a second.
Those show a 50 Hz game on a 60 Hz screen as before.

To see it working, turn on FPS counter on the same Display page. NEW counts the pictures that were new: 25 a
second in the rooms with smooth motion off, and 60 or 120 with it while somebody moves.

## How

Nothing is guessed from the pictures, as a television's motion smoothing does. The game draws every picture
itself, and runs exactly as before:

- **Where the people are.** The game draws each person as a model of parts, from the place and the turns in
  their record, which two small routines give the two drawers (John's, and everybody else's). In a frame that
  counts, `games/deepfear/src/motion.cpp` keeps what each drawer was given, frame by frame.
- **Pictures in between, drawn by the game.** After a frame in which the VDP1 drew a new picture, the port
  runs the frames that made it again, from a copy of the machine taken before them, with the same buttons.
  When a drawer asks where someone is, it is given a place and turns part of the way from the picture before
  to the new one. The person's record is left alone, so nothing else in the game sees it. The port keeps
  what the VDP1 then draws and puts the machine back.
- **At the screen's refreshes.** 60 and 120 do not go a whole number of times into 50 frames a second, so
  the pictures are not a set number a frame, as Shining the Holy Ark's are. They are put at the rate's own
  ticks instead: at 60, one or two in a frame (1, 1, 1, 1, 2), at 120, two or three. Each is drawn at its
  tick's moment: as far from the picture before to the new one as the tick is into the frames that show the
  new picture. So the people move the same distance at every tick, however the ticks fall against the frames
  (`satrecomp/docs/FEATURES.md`, Smooth motion). On a screen of the rate chosen each picture waits for its
  refresh, and the screen sets the pace (the game at 100% of its speed on a 60.00 Hz screen). On a screen of
  another rate the pictures go up by the clock at their ticks' times.
- **Only where someone moved.** A picture gets pictures in between when somebody it draws moved since the
  picture before, within 4 frames, by at most 24 units and a turn of at most 22.5 degrees. In the recordings
  John walks and runs at most 13.1 a picture, and the most anyone turned was 17 degrees (a monster). A jump
  (a door, a scene, someone put somewhere else) is left as the game shows it: the drawers are not called for
  22 frames or more around every jump further than that. `DF_MOTION_LOG=1` writes each place given and what
  each picture got; `DF_MOTION_TEST=t` draws every picture with the people that far from the picture before,
  to check the drawing alone.

## What was measured

All of it in pictures written to files by runs with no window, and in a hidden window for the timing:

- **The pictures in between are the game's own.** Four of the walk's pictures at 60 (fractions 0.046, 0.214,
  0.462 and 0.878 of the way) are byte for byte the game's own picture drawn with `DF_MOTION_TEST` at the same
  fraction.
- **Evenly.** Over the walk in `load_game.txt` (frames 1911 to 1921), John's place in the pictures at 60 steps
  by 357,822 (5.46 units) at every tick, across the game's pictures as well as within them. At 60 the frames
  get 1, 1, 1, 1, 2 pictures; at 120, 2, 2, 3, 2, 3 and so on.
- **None where nothing moves.** Over the 25,100 frames of `new_game.txt` at 60, 3,119 of the game's 9,908
  pictures got pictures in between: those in the rooms with somebody walking, the scenes played in the rooms
  (Clancy's on the Control Deck) and the fight with the monster. None in the opening movie, the movie under
  the sea or the close-ups of the sub and the elevator (movies too, `MOVIE/MV004M01.AVI` and `MV008M01.AVI`),
  the logos or the title, or the item, weapon and map menus at the end. At the
  three camera cuts in `load_game.txt`'s walk (frames 1627, 1761 and 1907), the game itself holds John still
  for the picture at the cut (or takes him away, through a door), so none is made there either. A camera is
  never moved part of the way: the rooms are pictures.
- **Off is the Saturn.** With it built in and off, the four recordings (38,300 frames) give the same state
  every frame and the same pictures (383 of 383, one every 100 frames) as a build without it.
- **In a hidden window,** on a 120 Hz screen, over `load_game.txt` with the FPS counter on:
  - **60** (not that screen's rate, so by the clock): 60.00 pictures a second, 16.67 ms apart, all the way.
    While John walked (frame 1960) the counter read FPS 59.9, GAME 49.9, NEW 55.9: the game at full speed.
  - **120** (in time with the screen): 120.00 a second, 8.33 ms apart, while nobody moved. While John walked
    the game fell to half its speed: frames 1920 to 1980 took 2.4 s, and the counter read FPS 63.5, GAME 26.8,
    NEW 63.5. Over the 3,300 frames the game ran at 81% of its speed.
  - **Off:** 49.92 pictures a second, 20.03 ms apart; the counter read GAME 49.9 and NEW 25.0 while John
    walked.

## What it costs, and what is not known

- **The time.** Each picture in between is the game's frames run again: two frames' work for every tick.
  Measured on an i9-12900K with no window, over `load_game.txt` (a frame of the Saturn's lasts 20.03 ms):

  | | Off | 60 | 120 |
  | --- | --- | --- | --- |
  | The whole recording, 6,700 frames | 26.7 s (4.0 ms a frame) | 41.1 s (6.1) | 51.2 s (7.6) |
  | John walking, frames 1500 to 2000 (two runs) | 2.10 to 2.16 s (4.2) | 5.86 to 5.87 s (11.7) | 9.19 to 10.45 s (18.4 to 20.9) |

- **120 is too much while someone walks.** In time with a 120 Hz screen, each picture waits for its own
  refresh, and the frame's work waits for the pictures: two or three refreshes a frame, then the work. While
  nobody moves the work is small and the game keeps its speed. While John walks the work alone (18 to 21 ms)
  is about all of a frame, so the game falls to half its speed (above). The same happens to Shining the Holy
  Ark's 120, less so. To keep 120 at full speed would need the pictures put up on a thread of their own
  while the next frame is worked out, and less work for each picture in between: not yet decided (the
  maintainer's choice). 60 keeps its full speed.
- **What is seen is later.** The newest picture is seen two frames (1/25 s) after the game drew it, against
  one frame for Shining the Holy Ark's smooth motion: the ticks have to fall evenly over the frames that
  show a picture.
- Not with run-ahead, not while going a frame at a time or at another speed, and not while the menu is on the
  picture. It needs the graphics card's picture (`--video gpu`, the default in a window).
- **By eye:** not watched on a real 60 Hz or 120 Hz screen, and not timed in a window that is seen (a window
  that is seen may wait for the screen differently). That is for the maintainer to try.
- 50 and 100 a second (a whole number of pictures a frame, for a 50 Hz or 100 Hz screen) are not offered: few
  screens run at those rates, and 60 and 120 are what the other Saturn recomps offer.
