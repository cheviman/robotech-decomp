"""
Name:        scenario.py
Description: runs the game through scripted scenarios and compares every dumped frame with the reference
Version:     0.4.0
Created:     25-10-2026
Modified:    30-11-2026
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
    py -3 tools/scenario.py --repeat 20 force_of_arms   # twenty times, to see how often it comes out apart

A run has to end by itself once its last frame is presented. One that ends any
other way fails, even with every frame dumped and exit code 0 (the window
closed). A run that fails is kept in analysis/scenarios_failed/NAME_DATE/: its
log, the first frame that differs, the last one dumped and what was run
(result.txt). Each run's result is a line of analysis/scenarios_runs.tsv.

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
import datetime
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
FAILED = os.path.join(REPO, "analysis", "scenarios_failed")
RUNS_LOG = os.path.join(REPO, "analysis", "scenarios_runs.tsv")
LEAVING = "presented: leaving (ROBOTECH_EXIT_FRAME)"    # what src/d3d11_bridge.c logs as a whole run ends
TOLD = ("[CRASH]", "[WATCHDOG]", "[LIBRARY OUT]")    # how the log says why a run ended some other way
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


def how_it_ended(code, log):
    """What is wrong with how a run ended, or None. 'code' is its exit code (None: killed for taking too
    long) and 'log' what it wrote to stderr."""
    told = next((": " + line for line in log.splitlines() if line.startswith(TOLD)), "")
    if code is None:
        return "it took too long and was killed" + told
    if code:
        # (an exception's code comes as Windows gives it: 0xC0000005, an access violation)
        return "exit code %s%s" % ("0x%08X" % (code & 0xFFFFFFFF) if not 0 < code < 256 else code, told)
    if LEAVING not in log:
        return "it ended before its last frame with exit code 0 (the window closed, or the game quit)" + told
    return None


def build_id():
    """(the commit checked out, with a "+" when tracked files have changes; the executable's hash)."""
    def git(*args):
        try:
            return subprocess.run(["git", "--no-optional-locks"] + list(args), cwd=REPO, capture_output=True,
                                  text=True, check=True).stdout.strip()
        except (OSError, subprocess.CalledProcessError):
            return ""
    commit = git("rev-parse", "--short", "HEAD") or "-"
    if git("status", "--porcelain", "--untracked-files=no"):
        commit += "+"
    return commit, hashlib.md5(open(EXE, "rb").read()).hexdigest()[:8]


def keep_failed(name, why, code, seconds, build, differ):
    """Copies what tells why a run failed out of the folder the scenario's next run empties; returns where."""
    out = os.path.join(RUNS, name)
    kept = os.path.join(FAILED, "%s_%s" % (name, datetime.datetime.now().strftime("%Y%m%d-%H%M%S")))
    os.makedirs(kept)
    dumps = sorted(os.path.basename(path) for path in glob.glob(os.path.join(out, "f*.bmp")))
    first = ["f%s.bmp" % key for key in differ if not key.startswith("save:")][:1]
    for found in sorted(set(["stderr.txt"] + first + dumps[-1:])):
        if os.path.exists(os.path.join(out, found)):
            shutil.copy2(os.path.join(out, found), kept)
    with open(os.path.join(kept, "result.txt"), "w", encoding="utf-8", newline="\n") as f:
        for key, value in (("scenario", name), ("result", why), ("exit", code), ("seconds", "%.1f" % seconds),
                           ("commit", build[0]), ("exe", build[1]), ("dumps", len(dumps)),
                           ("differ", " ".join(differ) or "-")):
            f.write("%-8s %s\n" % (key, value))
    return os.path.relpath(kept, REPO).replace("\\", "/")


def run(name, sc):
    """Runs a scenario: ({frame or saved file: its hash}, what is wrong with how it ended or None, its exit
    code or None, the seconds it took)."""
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
    log = os.path.join(out, "stderr.txt")
    started = time.monotonic()
    with open(log, "w") as err:
        try:
            code = subprocess.run([EXE], cwd=REPO, env=env, stdout=subprocess.DEVNULL, stderr=err,
                                  timeout=sc["frames"] // 60 * 4 + 120).returncode
        except subprocess.TimeoutExpired:
            code = None
    seconds = time.monotonic() - started
    ended = how_it_ended(code, open(log, encoding="utf-8", errors="replace").read())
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
    return frames, ended, code, seconds


def load_reference(path):
    ref = {}
    for line in open(path, encoding="utf-8"):
        line = line.split("#")[0].split()
        if len(line) == 2:
            ref[line[0]] = line[1]
    return ref


def compare(frames, ref):
    """(what differs from the reference or None, the frames and files of it that differ)."""
    differ = [k for k in sorted(ref) if frames.get(k) != ref[k]]
    extra = sorted(k for k in frames if k.startswith("save:") and k not in ref)
    if not differ and not extra:
        return None, []
    return "%d of %d differ from the reference, the first %s%s" % (
        len(differ), len(ref), differ[0] if differ else "-",
        ("; saved too: " + ", ".join(extra)) if extra else ""), differ


def once(name, sc, args, ref_path):
    """Runs a scenario once and checks it, or saves its reference: (what is wrong or None, the frames and
    files that differ, the exit code, the seconds, how many frames and files it has)."""
    frames, ended, code, seconds = run(name, sc)
    expected_count = sc["frames"] // sc["dump"]
    dumped = sum(1 for k in frames if not k.startswith("save:"))
    why, differ = None, []
    if dumped < expected_count:
        why = "ran %d of %d dumps: the game stopped early" % (dumped, expected_count)
    elif args.save:
        if ended is None:
            with open(ref_path, "w", encoding="utf-8", newline="\n") as f:
                f.write("# tools/scenario.py --save: each dumped frame (or saved file) and its hash\n")
                for key, h in sorted(frames.items()):
                    f.write("%s %s\n" % (key, h))
    elif not os.path.exists(ref_path):
        why = "no reference yet (--save)"
    else:
        why, differ = compare(frames, load_reference(ref_path))
    return "; ".join(part for part in (why, ended) if part) or None, differ, code, seconds, len(frames)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="scenarios to run (all by default)")
    ap.add_argument("--save", action="store_true", help="write the frames as the references")
    ap.add_argument("--repeat", type=int, default=1, metavar="N", help="run each scenario N times")
    ap.add_argument("--fixes", choices=["on", "off"],
                    help="run with the port's fixes on or off, whatever each scenario says")
    args = ap.parse_args()
    if args.repeat < 1 or (args.save and args.repeat > 1):
        ap.error("--repeat takes 1 or more, and only 1 with --save")
    if not os.path.exists(EXE):
        sys.exit("no build at %s" % os.path.relpath(EXE, REPO))
    names = args.names or sorted(os.path.splitext(os.path.basename(p))[0]
                                 for p in glob.glob(os.path.join(SCENARIOS, "*.txt")))
    build = build_id()
    failed = 0
    for name in names:
        sc = load(os.path.join(SCENARIOS, name + ".txt"))
        if args.fixes:
            sc["fixes"] = args.fixes
        wrong = 0
        for number in range(1, args.repeat + 1):
            why, differ, code, seconds, count = once(name, sc, args, os.path.join(SCENARIOS, name + ".frames"))
            with open(RUNS_LOG, "a", encoding="utf-8", newline="\n") as f:
                f.write("\t".join([datetime.datetime.now().isoformat(" ", "seconds"), build[0], build[1], name,
                                   str(code), "%.1f" % seconds, why or "ok"]) + "\n")
            label = "%-10s " % name + ("%d of %d: " % (number, args.repeat) if args.repeat > 1 else "")
            if why:
                wrong += 1
                print("%s%s (%s)" % (label, why, keep_failed(name, why, code, seconds, build, differ)), flush=True)
            elif args.save:
                print("%s%d frames and files saved as the reference" % (label, count), flush=True)
            else:
                print("%s%d frames and files, all as the reference" % (label, count), flush=True)
        if args.repeat > 1:
            print("%-10s %d of %d runs failed" % (name, wrong, args.repeat), flush=True)
        failed += bool(wrong)
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
