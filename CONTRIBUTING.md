# Contributing

Bug reports and pull requests are welcome. The port is early: the README's Status says what is
known to be wrong and what nobody has looked at yet.

## The hard rules

- **Nothing from the game.** No disc image and no file from a disc, no picture, sound or text taken
  out of the game, no memory dump, no block list and no translated code. `work/` and `build/` are
  made from your disc on your computer and git ignores them. The input recordings in
  `games/deepfear/movies/` are lists of button presses and are fine.
- **No BIOS image**, nothing from Sega's development kits, nothing from leaked material.
- **No code from an emulator**, and none from another project unless its license allows it and
  `THIRD_PARTY_NOTICES.md` says where it came from. What is here about the game's routines and the
  disc's formats was found out from the running game and from public descriptions; say in a pull
  request where yours comes from.
- **No personal paths, names or addresses** in the files.
- **`satrecomp/` is not changed here.** It is a copy of the toolkit. A change to the toolkit goes
  to a clone of [satrecomp](https://github.com/tmcleroy/satrecomp), by its own CONTRIBUTING.md, and
  is copied in with `sh satrecomp/tools/sync-toolkit.sh`.

`sh tools/audit.sh` looks for the first and fourth of these and for a changed toolkit copy.

## Reporting a problem

Say which system you are on, what you did and what you saw. A picture of what is wrong helps, and
so does an input recording that leads to it (`--record FILE` when the game is started by hand;
`--movie FILE` plays it back). Please attach nothing else from the game.

## Checking a change

The game cannot run in CI, which has no disc. On your own computer, with your disc:

```sh
python tools/dev.py check all          # each recording, each for all its frames
python tools/dev.py check all --off    # the same with every feature off
# or one: python tools/dev.py check 9000 games/deepfear/movies/new_game.txt
```

Each must say OK twice: the interpreter and the translated code give the same state for every frame,
and two runs are alike. `new_game.txt` is 25,100 frames long (power on to the first fight and the menus
after it) and `load_game.txt` 6,700 (that game's save loaded at the title of a new run, a game over, and
Load Game again); `disc_change.txt` 3,900 (power on from disc 2, that save loaded there, the port putting
disc 1 in, the save loaded again on disc 1, and a walk on the 3D Control Pad's stick); `title_options.txt`
2,600 (the title's Option screen, each row changed, DEFAULT and EXIT). Each after the first starts from
the backup memory the ones before it leave, which `dev.py` makes first; with make, give it as `BACKUP=`
(`make check` passes it to `check.sh`, and `OTHER_DISC=` the disc beside). A change to what happens past
the title is checked with all of them. `disc_change.txt` needs disc 2: `dev.py` finds it beside disc 1,
and leaves the recording out, saying so, when it is not there.

`python tools/devsaves.py check` (after `check all`) reaches the end of disc 1, and a disc 2 save on disc 1,
from copies of that backup memory with the save changed ([docs/DISCS.md](docs/DISCS.md)). The copies stay in
`work/`, which git ignores: they hold the game's saves, so never commit them.

## License

What you contribute is given under GPL-3.0-only, as the rest is.
