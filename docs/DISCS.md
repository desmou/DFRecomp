# The two discs

Part of [Deep Fear Recomp](../README.md).

*Deep Fear* is on two discs. The game is built from disc 1 and starts from it; disc 2 is optional for
building, but the game needs it at the end of disc 1. Keep the two images together and the port changes
discs for you: there is nothing to swap and no reset to press.

## What happens when the game wants the other disc

On a Saturn the game shows a screen asking for the other disc, and waits until you have changed it and
pressed A+B+C+Start, which goes back to the console's start screen; that starts the disc in the drive.
Here the port answers the screen at once:

- **At the end of disc 1** the game saves what it takes on to disc 2, then asks for it. The port puts
  disc 2 in and starts the console again; on disc 2's title, **Load Game** goes on from there.
- **A disc 1 save loaded on disc 2** ("This is disc 2. There are no files that allow you to start.
  Please insert disc 1."): the port puts disc 1 in and starts the console again, and Load Game on disc
  1's title goes on from the save. `games/deepfear/movies/disc_change.txt` plays exactly this.
- **A disc 2 save loaded on disc 1** shows the "insert disc 2" screen, and gets the same answer as the
  end of disc 1.

A note at the top of the picture says which disc went in. Without the other disc the screen stays, and
the note says which disc the game wants: quit, put that disc beside the first, and play again.

You can start from either disc. The game is the same program on both, but for the number of the disc,
and both are translated.

## Changing the disc yourself

- **The menu's Game page, Change disc**, puts the other disc in, as opening the lid and changing the disc
  does. Deep Fear notices at once and goes back to the start screen, which starts the new disc.
- **Reset game** (the menu) starts the console again from the disc in the drive.
- **A+B+C+Start** on the title goes back to the console's start screen, as on a Saturn, and that starts
  the disc in the drive.
- **Save states** (F5 and F9, or the menu) hold which disc was in, and put it back when loaded. A state
  saved with a disc in the drive that the game was not given is refused, with a word saying so.

## Where to put disc 2

- **The launcher** looks for disc 2 beside the disc you chose: in the same folder, a folder in it, or
  a folder beside it (so two folders as the images usually come, `Deep Fear (Europe) (Disc 1)` and
  `Deep Fear (Europe) (Disc 2)`, side by side, are found). The line under the disc says whether it was
  found. It is told apart by its header (the same product number, `MK-81804`, and `CD-2/2` in place of
  `CD-1/2`), not by its name. If you chose disc 2, disc 1 is found beside it the same way, and the game
  is built from disc 1.
- **RecompLauncher**: the game's page has a line for disc 2 under Add-ons. The setup and the game read
  each disc's header, so the two lines may be either way round.
- **Running the game yourself**: `--other-disc PATH` beside `--disc PATH`
  (`build/deepfear/deepfear --disc "Disc 1.cue" --other-disc "Disc 2.cue"`). `python tools/dev.py run`
  looks for it beside your disc as the launcher does.

A disc image is only ever read: never copied, moved or changed.

## How it is done

The toolkit (satrecomp, `docs/FEATURES.md`, "A game on several discs") has the drive and the rest: the
discs given with `--other-disc`, one in the drive at a time, which the game's files, sectors and CD music
come from; the drive's disc change; the BIOS's CD player (`SYS_EXECDMP`, where a game goes on A+B+C+Start),
which starts the console again from the disc in the drive; the menu's Change disc; and save states that
hold the disc.

Deep Fear's own part is `games/deepfear/src/discs.cpp`. Both of its screens show a picture through one
routine (`0x06004994`): `CHG_DISC.SPR` for "insert disc 2" and `WRONG.SPR` for "insert disc 1". That
routine, guarded by the hash of its code, is watched: when it is called from one of the two screens for
its picture, the port is asked for that disc, puts it in and starts the console again at the end of the
frame. The "insert disc 2" screen calls it after the game's save, so nothing is lost. The game's own code
runs as it is.

## Checked

- **From disc 2 to disc 1:** `disc_change.txt`, in `python tools/dev.py check all`: a disc 1 save loaded on
  disc 2, the port puts disc 1 in, and disc 1's Load Game goes on at the Navy Area.
- **From disc 1 to disc 2:** the end of disc 1 is hours in, and no disc 2 save is in a recording. The game
  keeps in each save the number of the disc it was made on (the byte at `0x0A0A` of the save's data), and
  compares it with the disc in the drive as it loads; so `python tools/dev.py check all`, then
  `python tools/devsaves.py check`, makes a copy of the backup memory in which the save says disc 2 (in
  `work/`, never committed), starts disc 1 with it and plays `disc_change.txt`. The game shows "insert
  disc 2", the port puts disc 2 in and starts the console again, disc 2's Load Game reads the save and
  play goes on at the Navy Area on disc 2. What the game saves for disc 2 at the end of disc 1 is not
  known, so that save itself has not been loaded.
- **The menu's Change disc**, **Reset game**, and **save states** holding the disc: see the README's
  Status.
