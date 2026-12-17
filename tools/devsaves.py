#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Developer saves: the change from disc 1 to disc 2 without playing disc 1 to its end.

  python tools/devsaves.py end1 [--from BACKUP] [--out FILE]    a copy of a backup memory in which each of Deep
                                                                Fear's saves has disc 1's last story flag set
  python tools/devsaves.py disc2 [--from BACKUP] [--out FILE]   a copy in which each save says disc 2
  python tools/devsaves.py check [--disc PATH]                  both copies, played:
      the end of disc 1: disc 1 started with the end1 copy and games/deepfear/movies/load_game.txt played; the
          save loads, John goes through a door, the game writes what goes on to disc 2 and asks for it, the port
          puts disc 2 in, and disc 2 goes on by itself in the room John went into, and clears what was written
      the same with no disc 2: the game's screen stays, and what it wrote for disc 2 is kept; disc 1 started
          again with disc 2 beside it asks for disc 2 as it starts, and disc 2 goes on in that room
      a disc 2 save on disc 1: disc 1 started with the disc2 copy and games/deepfear/movies/disc_change.txt
          played; the game asks for disc 2, the port puts it in, and disc 2 loads the save

Options: --from BACKUP  the backup memory to start from (default: work/deepfear/check/load_game_start.bup, the one
                        'dev.py check all' leaves, with the save new_game.txt makes; else work/deepfear/backup.bin)
         --out FILE     where to write the copy (default: work/deepfear/devsaves/end1-backup.bin or
                        disc2-backup.bin)
         --disc PATH    your disc image, as for tools/dev.py (disc 2 is looked for beside it)

The end of disc 1. The game keeps its story as a table of flags, one byte each, in the VDP1's memory at 0x25C46000;
a save holds the table at offset 0x80 of its data. On disc 1, whenever John goes into another room (0x060280EE),
the game looks at flag 0x319 (the one record of the rooms' scripts that names it is in room 01-13's,
M011303.SF): set, it writes what goes on to disc 2 into its save file, a second record beside the save (from
offset 0xA0C of the data), and shows "insert disc 2". Disc 2 finds that record as it starts, goes on from it
with no title and no Load Game, and clears it. So a save with that one flag set reaches the game's own end of
disc 1 at the first door, where playing there takes hours; the rest of the story is the save's, so disc 2 goes
on from an early room, which its program loads as disc 1's does.

A disc 2 save on disc 1. Deep Fear keeps, in each save, the number of the disc it was made on: the byte at 0x0A0A
of the save's data, which the game copies to 0x060B8F3E as it loads it (the routine at 0x06025C84). Load Game then
compares it with the disc in the drive (0x0606341F): on disc 1, a save of disc 2's shows the "insert disc 2"
screen, the same screen and the same routine as at the end of disc 1 (games/deepfear/src/deepfear.h); on disc 2,
a save of disc 1's shows "insert disc 1", which disc_change.txt plays. So a disc 1 save with that byte made 2
reaches the change from disc 1 to disc 2 in the first minute.

The game's own code and data are not changed: only a copy of a backup memory, which is the game's, so it is kept
in work/ and never committed. Neither copy is the state of a game played to the end of disc 1: the saves are of
the Navy Area, early in disc 1.
"""
import argparse
import os
import shutil
import subprocess
import sys

sys.dont_write_bytecode = True
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import dev  # noqa: E402

ROOT = dev.ROOT
WORK = os.path.join(ROOT, "work", dev.GAME)
OUT = {"end1": os.path.join(WORK, "devsaves", "end1-backup.bin"),
       "disc2": os.path.join(WORK, "devsaves", "disc2-backup.bin")}
SAVE_NAME = b"DEEPFEAR_"
DISC_BYTE = 0x0A0A  # the disc the save was made on, in the save's data
FLAGS = 0x80  # the story flags, one byte each, in the save's data
LAST_FLAG_OF_DISC_1 = 0x319  # set, the next room John goes into on disc 1 ends it
BLOCK = 64  # the internal backup memory's blocks, as the toolkit keeps it (one byte each, no gaps)


def save_files(memory):
    """Each of the game's saves in a backup memory image: (its first block, the blocks of its data in order)."""
    files = []
    for first in range(len(memory) // BLOCK):
        start = first * BLOCK
        if memory[start:start + 4] != b"\x80\x00\x00\x00" or memory[start + 4:start + 4 + len(SAVE_NAME)] != SAVE_NAME:
            continue
        blocks = []
        position = 30  # after the name (11), the language (1), the comment (10), the date (4) and the size (4)
        while True:
            value = (memory[place(first, blocks, position)] << 8) | memory[place(first, blocks, position + 1)]
            position += 2
            if value == 0:
                break
            blocks.append(value)
        files.append((first, blocks, position))
    return files


def place(first, blocks, position):
    """Where a byte of a save's stream (its header, its list of blocks, then its data) is in the image."""
    if position < BLOCK - 4:
        return first * BLOCK + 4 + position
    position -= BLOCK - 4
    return blocks[position // (BLOCK - 4)] * BLOCK + 4 + position % (BLOCK - 4)


def make(what, source, out):
    with open(source, "rb") as f:
        memory = bytearray(f.read())
    files = save_files(memory)
    if not files:
        sys.exit(f"devsaves.py: no save of Deep Fear's in {source}")
    for first, blocks, data in files:
        name = memory[first * BLOCK + 4:first * BLOCK + 15].decode("ascii", "replace")
        if what == "disc2":
            at = place(first, blocks, data + DISC_BYTE)
            print(f"devsaves.py: {name}: made on disc {memory[at]}, now disc 2")
            memory[at] = 2
        else:
            at = place(first, blocks, data + FLAGS + LAST_FLAG_OF_DISC_1)
            print(f"devsaves.py: {name}: story flag 0x{LAST_FLAG_OF_DISC_1:X} was {memory[at]}, now 1")
            memory[at] = 1
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "wb") as f:
        f.write(memory)
    print(f"devsaves.py: {out}")


def same(a, b):
    with open(a, "rb") as f, open(b, "rb") as g:
        return f.read() == g.read()


def default_source():
    for path in (os.path.join(WORK, "check", "load_game_start.bup"), os.path.join(WORK, "backup.bin")):
        if os.path.exists(path):
            return path
    sys.exit("devsaves.py: no backup memory with a save: run 'python tools/dev.py check all' first, or give --from")


CHECK_BACKUP = os.path.join(WORK, "devsaves", "check-backup.bin")


def play(port, discs, what, recording, frames, peek, other=True):
    """Disc 1 started with the copy WHAT (None: the backup memory the last run left) and RECORDING played (None: no
    input), with disc 2 beside it or not: the lines the port wrote, and the peeks before and after the game asked
    for disc 2 ([frame, value...] each)."""
    if what:
        shutil.copyfile(OUT[what], CHECK_BACKUP)
    env = dict(os.environ, SDL_AUDIODRIVER="dummy", SATRECOMP_PEEK=peek)
    cmd = [port, "--disc", discs[1], *(["--other-disc", discs[2]] if other else []), "--backup", CHECK_BACKUP,
           "--headless", "--mute", "--frames", str(frames)]
    if recording:
        cmd += ["--movie", os.path.join(ROOT, "games", dev.GAME, "movies", recording)]
    result = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
    lines = result.stderr.splitlines()
    asked = [i for i, line in enumerate(lines) if "the game asked for disc 2: it is in" in line]
    before = [line.split()[2:] for line in lines[:asked[0]] if line.startswith("peek")] if asked else []
    after = [line.split()[2:] for line in lines[asked[0] + 1:] if line.startswith("peek")] if asked else []
    return result.returncode, lines, len(asked), before, after


def check(args):
    discs = dev.find_discs(dev.find_disc(args.disc))
    if 1 not in discs or 2 not in discs:
        sys.exit("devsaves.py: both discs are needed (disc 2 is looked for beside disc 1)")
    build = dev.Build("satrecomp")
    port = os.path.join(ROOT, build.port)
    if not os.path.exists(port):
        sys.exit("devsaves.py: build the game first (python tools/dev.py build)")
    source = args.source or default_source()
    failed = 0

    # The end of disc 1: John's room (0x060B6CEC, its area and number in the top half) and the disc in the drive
    # (0x0606341F, the low byte of 0x0606341C)
    make("end1", source, OUT["end1"])
    code, lines, asked, before, after = play(port, discs, "end1", "load_game.txt", 3400, "060B6CEC,0606341C")
    rooms = [int(p[0], 16) >> 16 for p in before if int(p[0], 16)]
    last_room = rooms[-1] if rooms else None
    on_disc2 = [int(p[0], 16) >> 16 for p in after if (int(p[1], 16) & 0xFF) == 2 and int(p[0], 16)]
    wrong = any("asked for disc 1" in line for line in lines)
    cleared = same(CHECK_BACKUP, OUT["end1"])  # (disc 2 clears what disc 1 wrote for it once it has gone on)
    if code == 0 and asked == 1 and not wrong and last_room and on_disc2 and on_disc2[0] == last_room and cleared:
        print(f"OK: the end of disc 1: John went into room {last_room >> 8:02X}-{last_room & 0xFF:02X}, the game asked "
              f"for disc 2, the port put it in, and disc 2 went on by itself in that room")
    else:
        failed += 1
        print(f"FAIL: the end of disc 1: asked for disc 2 {asked} times, disc 1 asked for: {wrong}, the last room on "
              f"disc 1: {last_room}, the rooms on disc 2: {on_disc2[:3]}, what was written for disc 2 cleared: "
              f"{cleared} (exit {code})")

    # The same with no disc 2: the game's screen stays, with what it wrote for disc 2 kept; then disc 1 started
    # again with disc 2 beside it, and no input: disc 1's boot program asks for disc 2 at once
    code, lines, asked, _, _ = play(port, discs, "end1", "load_game.txt", 2700, "0606341C", other=False)
    missing = any("the game asks for disc 2, which it was not given" in line for line in lines)
    kept = not same(CHECK_BACKUP, OUT["end1"])
    code2, lines, asked2, _, after = play(port, discs, None, None, 1500, "060B6CEC,0606341C")
    again = [int(p[0], 16) >> 16 for p in after if (int(p[1], 16) & 0xFF) == 2 and int(p[0], 16)]
    cleared = same(CHECK_BACKUP, OUT["end1"])
    if code == 0 and code2 == 0 and missing and asked == 0 and kept and asked2 == 1 and again and \
            again[0] == last_room and cleared:
        print("OK: the end of disc 1 with no disc 2: the game's screen stayed and the port said disc 2 was needed; "
              "disc 1 started again with disc 2 beside it asked for it at once, and disc 2 went on in that room")
    else:
        failed += 1
        print(f"FAIL: the end of disc 1 with no disc 2: the port said so: {missing}, kept for disc 2: {kept}; started "
              f"again: asked for disc 2 {asked2} times, the rooms on disc 2: {again[:3]}, cleared: {cleared} "
              f"(exit {code}, {code2})")

    # A disc 2 save on disc 1: John's life back from the save, and disc 2 the disc the game says is in
    make("disc2", source, OUT["disc2"])
    code, lines, asked, _, after = play(port, discs, "disc2", "disc_change.txt", 2400, "060B62DC,0606341C")
    wrong = any("asked for disc 1" in line for line in lines)
    loaded = any(int(p[0], 16) != 0 and (int(p[1], 16) & 0xFF) == 2 for p in after if len(p) >= 2)
    if code == 0 and asked == 1 and not wrong and loaded:
        print("OK: disc 1 with a disc 2 save: the game asked for disc 2, the port put it in, and disc 2 loaded the save")
    else:
        failed += 1
        print(f"FAIL: disc 1 with a disc 2 save: asked for disc 2 {asked} times, disc 1 asked for: {wrong}, the save "
              f"loaded on disc 2: {loaded} (exit {code})")
    return 1 if failed else 0


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("what", choices=["end1", "disc2", "check"])
    parser.add_argument("--from", dest="source")
    parser.add_argument("--out")
    parser.add_argument("--disc")
    args = parser.parse_args()
    if args.what in OUT:
        make(args.what, args.source or default_source(), args.out or OUT[args.what])
        return 0
    return check(args)


if __name__ == "__main__":
    sys.exit(main())
