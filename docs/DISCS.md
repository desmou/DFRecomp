# The two discs

Part of [Deep Fear Recomp](../README.md).

*Deep Fear* is on two discs. The game is built from disc 1 and starts from it; disc 2 is optional for
building, but the game needs it at the end of disc 1. Keep the two images together and the port changes
discs for you: there is nothing to swap and no reset to press.

## What happens when the game wants the other disc

On a Saturn the game shows a screen asking for the other disc, and waits until you have changed it and
pressed A+B+C+Start, which goes back to the console's start screen; that starts the disc in the drive.
Here the port answers the screen at once:

- **At the end of disc 1** the game writes what it takes on to disc 2 into its save file (a second record
  beside your save), then asks for disc 2. The port puts disc 2 in and starts the console again; disc 2 finds
  that record as it starts, goes on from it by itself ("Now Loading...", with no title and no Load Game), and
  clears it.
- **A disc 1 save loaded on disc 2** ("This is disc 2. There are no files that allow you to start.
  Please insert disc 1."): the port puts disc 1 in and starts the console again, and Load Game on disc
  1's title goes on from the save. `games/deepfear/movies/disc_change.txt` plays exactly this.
- **A disc 2 save loaded on disc 1** shows the "insert disc 2" screen, and gets the same answer as the
  end of disc 1.

A note at the top of the picture says which disc went in. Without the other disc the game's own screen stays
("Please change discs. Open the Sega Saturn CD door and replace disc 1 with disc 2..."), and the note says which
disc the game wants: quit, put that disc beside the first, and play again. Your save is still there, and what
the game wrote for disc 2 too: disc 1 sees it as it starts and asks for disc 2 straight away, the port puts it
in, and disc 2 goes on from where disc 1 ended.

You can start from either disc. The game is the same program on both, but for the number of the disc,
and both are translated.

## Changing the disc yourself

- **The menu's Gameplay tab, Change disc**, puts the other disc in, as opening the lid and changing the
  disc does. Deep Fear notices at once and goes back to the start screen, which starts the new disc.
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

How the game knows disc 1 has ended: it keeps its story as a table of flags, one byte each (in the VDP1's
memory at `0x25C46000`; a save holds the table from offset `0x80` of its data). On disc 1, each time John goes
into another room (the code at `0x060280EE`), the game looks at flag `0x319`; set, it writes the record for disc 2
and shows "insert disc 2". The only one of the rooms' scripts that names the flag is room 01-13's
(`M011303.SF`).

Deep Fear's own part is `games/deepfear/src/discs.cpp`. Both of its screens show a picture through one
routine (`0x06004994`): `CHG_DISC.SPR` for "insert disc 2" and `WRONG.SPR` for "insert disc 1". Disc 1's
boot program shows "insert disc 2" too, with its own copy of the name, when it finds the record for disc 2
still in the backup memory (the call at `0x0600462A`). That routine, guarded by the hash of its code, is
watched: when it is called from one of those three places for its picture, the port is asked for that disc, puts it in and starts the console again at the end of the
frame. The "insert disc 2" screen calls it after the game has written its record for disc 2, so nothing is
lost. The game's own code runs as it is.

## Checked

- **From disc 2 to disc 1:** `disc_change.txt`, in `python tools/dev.py check all`: a disc 1 save loaded on
  disc 2, the port puts disc 1 in, and disc 1's Load Game goes on at the Navy Area.
- **The end of disc 1, from disc 1 to disc 2:** it is hours in, so it is reached by a developer's route that is
  never shipped. After `python tools/dev.py check all`, `python tools/devsaves.py check` makes a copy of the
  backup memory in which the save has flag `0x319` set (in `work/`, never committed), starts disc 1 with it
  and plays `load_game.txt`: Load Game, and John walks from the Navy Area's 2F Passageway into the elevator
  and on to the next room (01-03). There the game's own end of disc 1 runs: it writes its record for disc 2
  (the save file changed by 122 bytes, from offset `0xA0C` of its data) and calls for "insert disc 2", which
  the port answers in the same frame, so that screen is not seen. The port puts disc 2 in and starts the
  console again, and disc 2, after its TrueMotion and ADX logos and "Now Loading...", has John in room 01-03,
  with no title or Load Game. By the end of the run disc 2 had cleared the record: the backup memory was byte for byte
  as it began. The rest of the story is the save's (early in disc 1), not that of a game played to the end.
- **The same with no disc 2:** the game's "Please change discs..." screen stays, and the port says
  `the game asks for disc 2, which it was not given` (and puts it on the picture in a window); the backup
  memory keeps what the game wrote for disc 2. Disc 1 started again with that backup memory and disc 2
  beside it, with no input, asks for disc 2 after its logos, the port puts it in, and disc 2 goes on in room
  01-03 and clears the record. `python tools/devsaves.py check` plays this too. (Before the port knew the
  boot program's call, disc 1 stayed on the screen there.)
- **A disc 2 save on disc 1:** `python tools/devsaves.py check` also makes a copy in which the save says disc 2
  (the byte at `0x0A0A` of its data, the disc a save was made on), starts disc 1 with it and plays
  `disc_change.txt`: the game shows "insert disc 2", the port puts disc 2 in, and disc 2's Load Game reads the
  save and play goes on at the Navy Area on disc 2. It prints OK for both.
- **The menu's Change disc:** in a window (hidden: `SATRECOMP_WINDOW_HIDDEN=1`, `SATRECOMP_WINDOW_KEYS`), disc 1
  with disc 2 beside it, `load_game.txt` playing; Esc at frame 1700 and a click on Change disc. The port said
  `disc 2 put in (the menu's Change disc)` and `back to the CD player: the console starts again from disc 2`,
  and disc 2's logos and title followed.
- **Reset game** and **save states** holding the disc: see the README's Status.
