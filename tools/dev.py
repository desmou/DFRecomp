#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-only
"""The steps of satrecomp/build.mk for a system without make (plain Windows).

  python tools/dev.py prepare                 all a fresh tree needs before playing: build, run the input
                                              recording so that the code it reaches is recorded, build again
                                              with that code translated, and build the launcher
  python tools/dev.py launcher                build the launcher and start it: your disc image, settings,
                                              controllers, Play
  python tools/dev.py build                   translate the block database to C++ and build the game
  python tools/dev.py run [-- ARGS]           run it (windowed)
  python tools/dev.py record [-- ARGS]        run it and add every block of code it reaches to the block database
  python tools/dev.py check [FRAMES] [MOVIE]  interpreter against translated code, and two runs alike
  python tools/dev.py check all [--off]       the same for every recording, each for its frames (--off: with
                                              every feature off; otherwise as they are by default)

Options: --sr PATH   the toolkit (default: satrecomp, the copy in this repository). ../satrecomp builds
                     against a clone of the toolkit instead, into build/<game>-dev.
         --disc PATH your disc image (.cue, .chd or .iso). Otherwise the DISC environment variable,
                     DISC in local.mk, or the first image in disc/. The other disc is looked for beside
                     it (in its folder, the folders in it and those beside it), and given to the game too.

Needs cmake, ninja and a GCC or clang C++20 compiler on PATH, and SDL 3 and zlib where CMake finds
them. 'check' also needs a POSIX sh (Git Bash has one). ARGS go to the game as they are
(--headless --frames N --movie FILE --shot-every N:PREFIX --stats, and so on). The launcher's build
downloads SDL 3, Dear ImGui and a font.

On Windows the programs are linked with -static, so that the compiler's own libraries are not needed
beside them: where SDL 3 and zlib are static libraries too, they start from Explorer as they are.
"""
import argparse
import glob
import os
import re
import shutil
import subprocess
import sys

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
GAME = "deepfear"
# Blocks to translate: the game's own code (work RAM above the BIOS's area), as build.mk has it
GEN_REGIONS = ["--region", "00200000-00300000", "--region", "06002000-08000000"]
# The input recordings a fresh tree is prepared with, how many frames each is run for, and the disc each starts
# from. They are played in turn from one backup memory, empty at first: load_game.txt and disc_change.txt load the
# save that new_game.txt makes, and title_options.txt finds it at the title. disc_change.txt needs disc 2 (and disc 1
# beside it), and is left out without it.
RECORDINGS = [("new_game.txt", 25100, 1), ("load_game.txt", 6700, 1), ("disc_change.txt", 3900, 2),
              ("title_options.txt", 2600, 1)]
SYNC = bytes([0] + [0xFF] * 10 + [0])
# (Windows: no need of the compiler's runtime libraries beside the programs)
LINK = ["-DCMAKE_EXE_LINKER_FLAGS=-static"] if os.name == "nt" else []


def run(cmd, quiet=False, env=None):
    result = subprocess.run(cmd, cwd=ROOT, env=env, stdout=subprocess.DEVNULL if quiet else None)
    if result.returncode != 0:
        sys.exit(result.returncode)


def say(text):
    print(f"dev.py: {text}", flush=True)


def find_disc(given):
    if given:
        return given
    if os.environ.get("DISC"):
        return os.environ["DISC"]
    local = os.path.join(ROOT, "local.mk")
    if os.path.exists(local):
        with open(local, encoding="utf-8") as f:
            for line in f:
                m = re.match(r"\s*DISC\s*[:?]?=\s*(.+?)\s*$", line)
                if m:
                    return m.group(1).strip('"')
    for pattern in ("disc/*.cue", "disc/*.chd", "disc/*.iso"):
        found = sorted(glob.glob(os.path.join(ROOT, pattern)))
        if found:
            return found[0]
    sys.exit("dev.py: no disc image: give --disc PATH, set DISC (the environment, or local.mk), or put one in disc/")


def disc_header(image):
    """The Saturn header (the first 256 bytes of the data track) of a .cue's or an .iso's disc; None if unreadable."""
    try:
        track = image
        if image.lower().endswith(".cue"):
            with open(image, encoding="utf-8", errors="replace") as f:
                found = re.search(r'^\s*FILE\s+(?:"([^"]+)"|(\S+))', f.read(), re.IGNORECASE | re.MULTILINE)
            if not found:
                return None
            track = os.path.join(os.path.dirname(image), found.group(1) or found.group(2))
        with open(track, "rb") as f:
            start = f.read(16 + 256)
    except OSError:
        return None
    header = start[16:] if start[:12] == SYNC else start[:256]
    return header if header[:16] == b"SEGA SEGASATURN " else None


def disc_number(header):
    """A disc's number in the set, from its header's "CD-n/2" (1 if it does not say)."""
    found = re.match(rb"CD-(\d+)/\d+", header[0x38:0x40])
    return int(found.group(1)) if found else 1


def find_discs(disc):
    """The discs of the game: {number: path}, the one given and those of the same product number beside it (in its
    folder, the folders in that and the folders beside it), numbered by their header's "CD-n/2"."""
    given = disc_header(disc)
    if given is None:
        return {1: disc}
    discs = {disc_number(given): disc}
    folder = os.path.dirname(os.path.abspath(disc))
    parent = os.path.dirname(folder)
    places = [os.path.join(folder, "*.cue"), os.path.join(folder, "*", "*.cue"), os.path.join(glob.escape(parent), "*", "*.cue")]
    for path in sorted(set(found for place in places for found in glob.glob(place))):
        header = disc_header(path)
        if header and header[0x20:0x2A] == given[0x20:0x2A]:
            discs.setdefault(disc_number(header), path)
    return discs


class Build:
    def __init__(self, sr):
        self.sr = sr
        # (a build against a clone of the toolkit is kept apart from the usual one)
        self.dir = f"build/{GAME}" + ("" if sr == "satrecomp" else "-dev")
        self.work = f"work/{GAME}"
        self.gen = f"{self.work}/gen"
        self.blocks = f"{self.work}/blocks.txt"
        self.port = f"{self.dir}/{GAME}" + (".exe" if os.name == "nt" else "")
        self.front = f"{self.dir}/{GAME}-launcher" + (".exe" if os.name == "nt" else "")

    def cfg(self, *args):
        return subprocess.run([sys.executable, f"{self.sr}/tools/gamecfg.py", *args, GAME], cwd=ROOT, check=True,
                              capture_output=True, text=True).stdout.strip()

    def build(self):
        os.makedirs(os.path.join(ROOT, self.gen), exist_ok=True)
        run([sys.executable, f"{self.sr}/tools/gamecfg.py", "--header", f"{self.gen}/game_info.h", GAME])
        if os.path.exists(os.path.join(ROOT, self.blocks)):
            run([sys.executable, f"{self.sr}/tools/recomp.py", "--blocks", self.blocks, "--ops",
                 f"{self.sr}/machine/sh2_ops.h", "--out", self.gen, "--stops", self.cfg("sync_points"), *GEN_REGIONS])
        run(["cmake", "-S", self.sr, "-B", self.dir, "-G", "Ninja", "-DCMAKE_BUILD_TYPE=Release", f"-DGAME={GAME}",
             f"-DGAME_DIR={ROOT}/games/{GAME}".replace("\\", "/"), f"-DWORK_DIR={ROOT}/{self.work}".replace("\\", "/"),
             "-DSATRECOMP_REFERENCE=OFF", *LINK], quiet=True)
        run(["ninja", "-C", self.dir, GAME])

    def launcher(self):
        # (as build.mk's 'launcher': built beside the game, which it starts)
        version = ""
        if os.path.exists(os.path.join(ROOT, "VERSION")):
            with open(os.path.join(ROOT, "VERSION"), encoding="utf-8") as f:
                version = f.read().strip()
        top = ROOT.replace("\\", "/")
        run(["cmake", "-S", f"{self.sr}/launcher", "-B", f"{self.dir}/launcher", "-G", "Ninja",
             f"-DCMAKE_RUNTIME_OUTPUT_DIRECTORY={top}/{self.dir}", f"-DGAME_DIR={top}/games/{GAME}",
             f"-DGAME_NAME={self.cfg('name')}", f"-DGAME_EXE={GAME}", f"-DDISC_NAME={self.cfg('disc_name')}",
             f"-DDISC_PRODUCT={self.cfg('disc_product')}", f"-DDISC_VERSION={self.cfg('disc_version')}",
             f"-DAPP_ID={self.cfg('app_id')}", f"-DHOME_ENV={GAME.upper()}_HOME", f"-DDISCLAIMER={self.cfg('disclaimer')}",
             f"-DGAME_VERSION={version}", f"-DUPDATE_REPO={self.cfg('update_repo')}", *LINK], quiet=True)
        run(["cmake", "--build", f"{self.dir}/launcher"])

    def play(self, discs, extra, backup=None, start=1):
        # (from disc 'start', the others given as well)
        others = [arg for number, path in sorted(discs.items()) if number != start for arg in ("--other-disc", path)]
        run([os.path.join(ROOT, self.port), "--disc", discs[start], *others, "--backup",
             backup or f"{self.work}/backup.bin", *extra])

    def play_recordings(self, discs, before, backup, extra=()):
        # The recordings up to 'before' (all of them if it is None) in turn, from an empty backup memory
        if os.path.exists(os.path.join(ROOT, backup)):
            os.remove(os.path.join(ROOT, backup))
        for name, frames, start in RECORDINGS:
            if name == before:
                return
            if start not in discs:
                continue
            say(f"playing {name} ({frames} frames, no window)")
            self.play(discs, ["--headless", "--frames", str(frames), "--movie", f"games/{GAME}/movies/{name}", *extra],
                      backup, start)

    def features_off(self):
        """Each feature as on the Saturn: its choice named Off (rumble's is not its first), the Saturn's pad for the
        controller, or else its first"""
        listing = subprocess.run([os.path.join(ROOT, self.port), "--list-features"], cwd=ROOT, check=True,
                                 capture_output=True, text=True).stdout
        off = []
        for line in listing.splitlines():
            if not line.strip():
                continue
            fields = line.split("\t")
            choices = fields[-1].split("|") if len(fields) >= 6 else []
            saturn = [i for i, choice in enumerate(choices) if choice == "Off" or choice.startswith("Saturn")]
            off.append(f"{fields[0]}={saturn[0]}" if saturn else "-" + fields[0])
        return off

    def check(self, discs, frames, movie, args="", start=1):
        sh = shutil.which("sh") or shutil.which("bash")
        if not sh:
            sys.exit("dev.py: 'check' runs the toolkit's check.sh, which needs a POSIX sh on PATH (Git Bash has one)")
        if self.sr == "satrecomp":
            run([sh, "satrecomp/tools/sync-toolkit.sh", "--check"])
        env = dict(os.environ, GAME=GAME, B=self.dir, DISC=discs[start], SR=self.sr, ARGS=args)
        others = [path for number, path in sorted(discs.items()) if number != start]
        if others:
            env["OTHER_DISC"] = others[0]
        # A recording that loads what an earlier one saved starts from the backup memory those leave
        name = os.path.basename(movie)
        if movie and name in [n for n, _, _ in RECORDINGS[1:]]:
            backup = f"{self.work}/check/{os.path.splitext(name)[0]}_start.bup"
            os.makedirs(os.path.join(ROOT, self.work, "check"), exist_ok=True)
            self.play_recordings(discs, name, backup, args.split())
            env["BACKUP"] = backup
        run([sh, f"{self.sr}/tools/check.sh", str(frames), movie], env=env)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("--sr", default="satrecomp")
    parser.add_argument("--disc")
    parser.add_argument("command", choices=["prepare", "launcher", "build", "run", "record", "check"])
    parser.add_argument("--off", action="store_true", help="check all: with every feature off")
    parser.add_argument("rest", nargs="*")
    argv = sys.argv[1:]
    extra = []
    if "--" in argv:
        split = argv.index("--")
        argv, extra = argv[:split], argv[split + 1:]
    args = parser.parse_args(argv)
    build = Build(args.sr.rstrip("/\\"))

    if args.command == "prepare":
        discs = find_discs(find_disc(args.disc))
        say("building (the game's code runs in the interpreter until it has been recorded)")
        build.build()
        # (in turn, from one backup memory, empty at first: a later recording loads what an earlier one saved)
        backup = f"{build.work}/recording-backup.bin"
        if os.path.exists(os.path.join(ROOT, backup)):
            os.remove(os.path.join(ROOT, backup))
        for name, frames, start in RECORDINGS:
            if start not in discs:
                say(f"leaving out {name}: it starts from disc {start}, which is not beside disc 1")
                continue
            say(f"recording the code that {name} reaches ({frames} frames, no window)")
            build.play(discs, ["--record-blocks", build.blocks, "--headless", "--frames", str(frames), "--movie",
                               f"games/{GAME}/movies/{name}"], backup, start)
        say("building again, with that code translated")
        build.build()
        say("building the launcher")
        build.launcher()
        say(f"ready: 'python tools/dev.py launcher' starts {build.front}; 'python tools/dev.py run' starts the game itself")
    elif args.command == "launcher":
        build.build()
        build.launcher()
        run([os.path.join(ROOT, build.front), *extra])
    elif args.command == "build":
        build.build()
    elif args.command == "run":
        build.build()
        build.play(find_discs(find_disc(args.disc)), extra)
    elif args.command == "record":
        build.build()
        build.play(find_discs(find_disc(args.disc)), ["--record-blocks", build.blocks, "--stats", *extra])
    elif args.command == "check":
        build.build()
        if args.rest and args.rest[0] == "all":
            off = args.off
            features = "--features " + ",".join(build.features_off()) if off else ""
            discs = find_discs(find_disc(args.disc))
            for name, frames, start in RECORDINGS:
                if start not in discs:
                    say(f"leaving out {name}: it starts from disc {start}, which is not beside disc 1")
                    continue
                say(f"checking {name} ({frames} frames{', every feature off' if off else ''})")
                build.check(discs, frames, f"games/{GAME}/movies/{name}", features, start)
            return
        frames = args.rest[0] if args.rest else "3000"
        movie = args.rest[1] if len(args.rest) > 1 else ""
        starts = {name: start for name, _, start in RECORDINGS}
        build.check(find_discs(find_disc(args.disc)), frames, movie, "", starts.get(os.path.basename(movie), 1))


if __name__ == "__main__":
    main()
