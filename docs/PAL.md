# PAL

Part of [Deep Fear Recomp](../README.md).

*Deep Fear* came out in Europe, and Europe's Saturns were PAL: 50 frames a second, of 313 lines, with a
picture 256 lines high where an American or Japanese Saturn's is 224 or 240. The game is made for that,
so the port gives it a PAL Saturn. `games/deepfear/game.cfg` says `video = pal`, and the toolkit then:

- runs 50 frames a second, of 313 lines (312.5 when interlaced), at the PAL dot clocks (28.4375 and
  26.6875 MHz: 15,625 lines a second in both widths). The window is paced by that, so by 49.92 a second;
- has the VDP2 say PAL in its status register, and show 256 lines when the game asks for them (the
  vertical resolution of 2 that only a PAL Saturn has);
- gives Europe's area code (`0x0C`) wherever the system reports it (the SMPC, and the toolkit's own
  routines in place of the BIOS's), and counts the clock's time from frames at 50 a second;
- on an arcade monitor (CRT output, on the Display tab), sets a mode of 288 lines at
  the same rate.

A game whose `game.cfg` does not say `video = pal` runs exactly as before: the NTSC games on the toolkit
(Mega Man 8 and Shining the Holy Ark among them) were checked frame by frame after the change, and their
runs are the same.

The game draws a new picture every other frame, 25 a second, as it did on a PAL Saturn. Smooth motion
puts pictures in between ([SMOOTH_MOTION.md](SMOOTH_MOTION.md)).

## No 60 Hz mode

Some European Saturns were modified to run at 60 Hz, and PAL games then ran faster and with the bottom
of the picture cut. The port could do the same, but *Deep Fear* does not play correctly that way, so it
is not offered:

- The game times everything in frames and never asks which kind of Saturn it is on. Its code reads the
  VDP2's status register in two places, both in SGL's vertical blank: one tests the interlaced field and
  the other bit 9; neither looks at the PAL bit. Only Sega's start-up code looks at it, to make the
  screen with the Sega logo 224 or 256 lines high. So at 60 Hz the air would run out, John would walk,
  monsters would move and scenes would go by 6/5 as fast, by the clock.
- What the game streams from the CD (the ADX voices in the scenes, the movies) plays at the same speed
  whatever the frame rate, so at 60 Hz the voices would fall behind the scenes' timing.
- The game asks for the 256-line picture, which an NTSC Saturn does not have: at 60 Hz, 32 lines of it
  would go.

The frame rate is the game's, and the pictures in between that smooth motion adds are where 60 or 120 a
second come from.
