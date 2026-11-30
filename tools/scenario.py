"""
Name:        scenario.py
Description: runs the game through scripted scenarios and compares every dumped frame with the reference
Version:     0.3.0
Created:     25-10-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

A scenario (tests/scenarios/NAME.txt) is a pad script by frame, how many
frames to run and how often to dump one. The game runs it with the clock tied
to the frames (ROBOTECH_VIRTUAL_CLOCK, src/clock_bridge.c) and an empty save
folder of its own (ROBOTECH_SAVE_DIR), so two runs of one build present the
same frames; each dumped frame's hash is compared with the
reference kept beside the scenario (NAME.frames), which the build before a
change wrote. A function rewritten by hand has to leave every frame as it was.

    py -3 tools/scenario.py              # every scenario, against its reference
    py -3 tools/scenario.py menu         # one
    py -3 tools/scenario.py --save       # the current build's frames become the references
    py -3 tools/scenario.py --fixes off loading_disks   # a fix's scenario without its fix: it has to fail

Scenario lines (# starts a comment):
    script  f<frame>:<button>[+<button>][:<hold>],...   (src/input_bridge.c's pad script)
    frames  N        run until frame N is presented
    dump    K        dump every K-th frame
    movies  no       run from a copy of the game without its movies (analysis/game_nomovies,
                     made from game/ the first time), which boots to the menu in seconds
    saves   compare  compare the files the game saved too (their hashes, by path)
    fixes   on       run with the port's fixes of the game's own bugs (src/port_fixes.c), for the
                     scenario of a fix; without the line they are off (ROBOTECH_FIXES=0), since the
                     references are the original's frames, bugs included
    disk    NAME     start from a copy of tests/scenarios/NAME/ as the hard disk, not an empty one
    code    f<frame> TEXT
                     enter TEXT as a code at the game menu from that frame: with L and R held,
                     left, up, down, A, right, B, START (MainMenuScreen's sequence) open a keyboard,
                     the cursor goes to each letter, OK, and A dismisses the game's answer; the
                     presses are added to the script. WEWILLWIN unlocks every mission.

xboxrecomp's runtime has no deterministic time and no frame comparison, so
this is the project's own; the frames come from the Direct3D 11 bridge
(ROBOTECH_D3D11_DUMP), the exit from ROBOTECH_EXIT_FRAME.
"""
import argparse
import glob
import hashlib
import os
import shutil
import subprocess
import sys
import time

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
SCENARIOS = os.path.join(REPO, "tests", "scenarios")
EXE = os.path.join(REPO, "build", "Release", "robotech_battlecry.exe")
GAME = os.path.join(REPO, "game")
NOMOVIES = os.path.join(REPO, "analysis", "game_nomovies")
RUNS = os.path.join(REPO, "analysis", "scenarios")
DISK_TIME = time.mktime((2002, 10, 7, 12, 0, 0, 0, 0, -1))   # a scenario's hard disk: its files' date


# MainMenuScreen's code entry: the seven presses it waits for while L and R are held, and its
# keyboard's characters, ten a row, with OK under the last row's right end; the cursor starts on OK
# and wraps round both ways.
CODE_SEQUENCE = ["left", "up", "down", "a", "right", "b", "start"]
CODE_KEYS = ["ABCDEFGHIJ", "KLMNOPQRST", "UVWXYZ0123", "456789.!$%"]


def code_script(start, text):
    """The pad script entering TEXT as a code from the game menu at frame START, and the frame its
    answer is dismissed at."""
    out = ["f%d:lt+rt:250" % start]
    out += ["f%d:%s" % (start + 40 + 30 * i, b) for i, b in enumerate(CODE_SEQUENCE)]
    t = start + 250
    row, col = 4, 9

    def press(button):
        nonlocal t
        out.append("f%d:%s:4" % (t, button))
        t += 10

    def across(to):
        right = (to - col) % 10
        for _ in range(right if right <= 5 else 10 - right):
            press("right" if right <= 5 else "left")

    press("up")
    row = 3
    for ch in text:
        rows = [r for r, keys in enumerate(CODE_KEYS) if ch in keys]
        if not rows:
            raise ValueError("%r is not on the code keyboard" % ch)
        while row != rows[0]:
            press("up" if rows[0] < row else "down")
            row += -1 if rows[0] < row else 1
        across(CODE_KEYS[rows[0]].index(ch))
        col = CODE_KEYS[rows[0]].index(ch)
        press("a")
    while row != 3:
        press("down")
        row += 1
    across(9)
    press("down")
    press("a")
    out.append("f%d:a" % (t + 40))
    return ",".join(out), t + 40


def load(path):
    out = {"script": "", "frames": 600, "dump": 60, "movies": "yes", "saves": "no", "fixes": "off", "disk": ""}
    codes = []
    for line in open(path, encoding="utf-8"):
        line = line.split("#")[0].strip()
        if not line:
            continue
        key, _, value = line.partition(" ")
        if key == "code":
            at, _, text = value.strip().partition(" ")
            codes.append(code_script(int(at.lstrip("f")), text.strip())[0])
            continue
        out[key] = value.strip()
    out["script"] = ",".join(s for s in [out["script"]] + codes if s)
    out["frames"], out["dump"] = int(out["frames"]), int(out["dump"])
    return out


def game_dir(movies):
    if movies != "no":
        return GAME
    if not os.path.isdir(NOMOVIES):
        def skip(_, names):
            return [n for n in names if n.lower() == "vcmovie"]
        shutil.copytree(GAME, NOMOVIES, ignore=skip)
    return NOMOVIES


def run(name, sc):
    out = os.path.join(RUNS, name)
    shutil.rmtree(out, ignore_errors=True)
    saves = os.path.join(out, "saves")
    if sc["disk"]:
        os.makedirs(out)
        shutil.copytree(os.path.join(SCENARIOS, sc["disk"]), saves)
        # the game shows a save's date, which is its files' on the host: one date for every run, in the
        # host's own time so that it reads the same in any time zone
        for root, dirs, names in os.walk(saves):
            for n in dirs + names:
                os.utime(os.path.join(root, n), (DISK_TIME, DISK_TIME))
    else:
        os.makedirs(saves)
    # each fix's own setting would win over ROBOTECH_FIXES
    env = {k: v for k, v in os.environ.items() if not k.startswith("ROBOTECH_FIX")}
    env.update({
        "ROBOTECH_VIRTUAL_CLOCK": "1",
        "ROBOTECH_PAD_SCRIPT": sc["script"],
        "ROBOTECH_D3D11_DUMP": os.path.join(out, "f"),
        "ROBOTECH_D3D11_DUMP_EVERY": str(sc["dump"]),
        "ROBOTECH_EXIT_FRAME": str(sc["frames"]),
        "ROBOTECH_GAME_DIR": game_dir(sc["movies"]),
        # its own empty save folder: what the game finds saved changes its menus
        "ROBOTECH_SAVE_DIR": saves,
        "ROBOTECH_FIXES": "1" if sc["fixes"] == "on" else "0",
        "RECOMP_WATCHDOG_SECS": str(sc["frames"] // 60 * 3 + 60),
    })
    with open(os.path.join(out, "stderr.txt"), "w") as err:
        subprocess.run([EXE], cwd=REPO, env=env, stdout=subprocess.DEVNULL, stderr=err,
                       timeout=sc["frames"] // 60 * 4 + 120)
    frames = {}
    for path in sorted(glob.glob(os.path.join(out, "f*.bmp"))):
        frame = int(os.path.basename(path)[1:-4])
        frames["%05d" % frame] = hashlib.md5(open(path, "rb").read()).hexdigest()
    if sc["saves"] == "compare":
        # the saves, not the partition images the runtime keeps beside them
        for root, _, names in os.walk(saves):
            for n in names:
                path = os.path.join(root, n)
                rel = os.path.relpath(path, saves).replace("\\", "/")
                if rel.startswith(("UDATA/", "TDATA/")):
                    frames["save:" + rel] = hashlib.md5(open(path, "rb").read()).hexdigest()
    return frames


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="scenarios to run (all by default)")
    ap.add_argument("--save", action="store_true", help="write the frames as the references")
    ap.add_argument("--fixes", choices=["on", "off"],
                    help="run with the port's fixes on or off, whatever each scenario says")
    args = ap.parse_args()
    if not os.path.exists(EXE):
        sys.exit("no build at %s" % os.path.relpath(EXE, REPO))
    names = args.names or sorted(os.path.splitext(os.path.basename(p))[0]
                                 for p in glob.glob(os.path.join(SCENARIOS, "*.txt")))
    failed = 0
    for name in names:
        sc = load(os.path.join(SCENARIOS, name + ".txt"))
        if args.fixes:
            sc["fixes"] = args.fixes
        frames = run(name, sc)
        ref_path = os.path.join(SCENARIOS, name + ".frames")
        expected_count = sc["frames"] // sc["dump"]
        dumped = sum(1 for k in frames if not k.startswith("save:"))
        if dumped < expected_count:
            print("%-10s ran %d of %d dumps: the game stopped early (analysis/scenarios/%s/stderr.txt)"
                  % (name, dumped, expected_count, name))
            failed += 1
            continue
        if args.save:
            with open(ref_path, "w", encoding="utf-8", newline="\n") as f:
                f.write("# tools/scenario.py --save: each dumped frame (or saved file) and its hash\n")
                for key, h in sorted(frames.items()):
                    f.write("%s %s\n" % (key, h))
            print("%-10s %d frames and files saved as the reference" % (name, len(frames)))
            continue
        if not os.path.exists(ref_path):
            print("%-10s no reference yet (--save)" % name)
            failed += 1
            continue
        ref = {}
        for line in open(ref_path, encoding="utf-8"):
            line = line.split("#")[0].split()
            if len(line) == 2:
                ref[line[0]] = line[1]
        differ = [k for k in sorted(ref) if frames.get(k) != ref[k]]
        extra = sorted(k for k in frames if k.startswith("save:") and k not in ref)
        if differ or extra:
            print("%-10s %d of %d differ from the reference, the first %s%s"
                  % (name, len(differ), len(ref), differ[0] if differ else "-",
                     ("; saved too: " + ", ".join(extra)) if extra else ""))
            failed += 1
        else:
            print("%-10s %d frames and files, all as the reference" % (name, len(ref)))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
