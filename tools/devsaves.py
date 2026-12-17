#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""Developer saves: a disc 2 save without playing disc 1 to its end, for checking the change from disc 1 to disc 2.

  python tools/devsaves.py disc2 [--from BACKUP] [--out FILE]   a copy of a backup memory in which each of Deep
                                                                Fear's saves says disc 2
  python tools/devsaves.py check [--disc PATH]                  disc 1 started with that copy and
                                                                games/deepfear/movies/disc_change.txt played:
                                                                the game asks for disc 2, the port puts it in,
                                                                and disc 2 loads the save

Options: --from BACKUP  the backup memory to start from (default: work/deepfear/check/load_game_start.bup, the one
                        'dev.py check all' leaves, with the save new_game.txt makes; else work/deepfear/backup.bin)
         --out FILE     where to write the copy (default: work/deepfear/devsaves/disc2-backup.bin)
         --disc PATH    your disc image, as for tools/dev.py (disc 2 is looked for beside it)

Deep Fear keeps, in each save, the number of the disc it was made on: the byte at 0x0A0A of the save's data, which
the game copies to 0x060B8F3E as it loads it (the routine at 0x06025C84). Load Game then compares it with the disc
in the drive (0x0606341F): on disc 1, a save of disc 2's shows the "insert disc 2" screen, the same screen and the
same routine as at the end of disc 1 (games/deepfear/src/deepfear.h); on disc 2, a save of disc 1's shows "insert
disc 1", which disc_change.txt plays. So a disc 1 save with that byte made 2 reaches the change from disc 1 to
disc 2 in the first minute, where playing there takes hours. The game's own code and data are not changed: only
a copy of a backup memory, which is the game's, so it is kept in work/ and never committed.

What it is not: the game's state at the end of disc 1. The save is still of the Navy Area, which disc 2's program
loads as disc 1's does; what the game saves at the end of disc 1 for disc 2 is not known yet.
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
OUT = os.path.join(WORK, "devsaves", "disc2-backup.bin")
SAVE_NAME = b"DEEPFEAR_"
DISC_BYTE = 0x0A0A  # the disc the save was made on, in the save's data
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


def make_disc2(source, out):
    with open(source, "rb") as f:
        memory = bytearray(f.read())
    files = save_files(memory)
    if not files:
        sys.exit(f"devsaves.py: no save of Deep Fear's in {source}")
    for first, blocks, data in files:
        at = place(first, blocks, data + DISC_BYTE)
        name = memory[first * BLOCK + 4:first * BLOCK + 15].decode("ascii", "replace")
        print(f"devsaves.py: {name}: made on disc {memory[at]}, now disc 2")
        memory[at] = 2
    os.makedirs(os.path.dirname(out), exist_ok=True)
    with open(out, "wb") as f:
        f.write(memory)
    print(f"devsaves.py: {out}")


def default_source():
    for path in (os.path.join(WORK, "check", "load_game_start.bup"), os.path.join(WORK, "backup.bin")):
        if os.path.exists(path):
            return path
    sys.exit("devsaves.py: no backup memory with a save: run 'python tools/dev.py check all' first, or give --from")


def check(args):
    discs = dev.find_discs(dev.find_disc(args.disc))
    if 1 not in discs or 2 not in discs:
        sys.exit("devsaves.py: both discs are needed (disc 2 is looked for beside disc 1)")
    build = dev.Build("satrecomp")
    port = os.path.join(ROOT, build.port)
    if not os.path.exists(port):
        sys.exit("devsaves.py: build the game first (python tools/dev.py build)")
    make_disc2(args.source or default_source(), OUT)
    backup = os.path.join(WORK, "devsaves", "check-backup.bin")
    shutil.copyfile(OUT, backup)
    env = dict(os.environ, SDL_AUDIODRIVER="dummy", SATRECOMP_PEEK="060B62DC,0606341C")
    cmd = [port, "--disc", discs[1], "--other-disc", discs[2], "--backup", backup, "--headless", "--mute",
           "--frames", "2400", "--movie", os.path.join(ROOT, "games", dev.GAME, "movies", "disc_change.txt")]
    result = subprocess.run(cmd, cwd=ROOT, env=env, capture_output=True, text=True, errors="replace")
    lines = result.stderr.splitlines()
    asked = [i for i, line in enumerate(lines) if "the game asked for disc 2: it is in" in line]
    wrong = any("asked for disc 1" in line for line in lines)
    after = [line.split() for line in lines[asked[0] + 1:] if line.startswith("peek")] if asked else []
    # (after the change: John's life back from the save, and disc 2 the disc the game says is in)
    loaded = any(int(p[2], 16) != 0 and (int(p[3], 16) & 0xFF) == 2 for p in after if len(p) >= 4)
    if result.returncode == 0 and len(asked) == 1 and not wrong and loaded:
        print("OK: disc 1 with a disc 2 save: the game asked for disc 2, the port put it in, and disc 2 loaded the save")
        return 0
    print(f"FAIL: asked for disc 2 {len(asked)} times, disc 1 asked for: {wrong}, the save loaded on disc 2: {loaded} "
          f"(exit {result.returncode})")
    return 1


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("what", choices=["disc2", "check"])
    parser.add_argument("--from", dest="source")
    parser.add_argument("--out", default=OUT)
    parser.add_argument("--disc")
    args = parser.parse_args()
    if args.what == "disc2":
        make_disc2(args.source or default_source(), args.out)
        return 0
    return check(args)


if __name__ == "__main__":
    sys.exit(main())
