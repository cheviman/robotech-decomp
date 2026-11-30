"""
Name:        check_pads.py
Description: checks which of the host's pads the game finds, and the match two of them play
Version:     0.1.0
Created:     30-11-2026
Modified:    30-11-2026
Author:      Sebastian Toyos

No scenario can see a second pad: their scripts press the first one's buttons, and what else is plugged in
is the machine's. This runs the build's own executable, copied beside a stand-in for Windows' XInput
(tests/pads/xinput1_4.c) that has the pads each check says, and follows the pads' handles in the game's
memory (vcPadHandles: what it opened, and 0 where nothing is open). Most end at the menu; three go on to
a versus match, which the menu has only with two pads. Two look at a frame of it, with the vertex
programs on the CPU and on the GPU: the black line the game draws between the players' halves of the
screen has to be the one there is, and in its place. The other one has the second pad put in while the
game runs, and its rumble has to reach Windows.

    py -3 tools/check_pads.py                  # every check, on the build's executable
    py -3 tools/check_pads.py --exe FILE       # on another one (the build before a change)

The stand-in is built with the game, into build/tests/, never beside its executable. Like a scenario with
"movies no", the runs take a copy of the game without its movies (analysis/game_nomovies, made from game/
the first time), and like any scenario they have to run alone. What each wrote stays in
analysis/pads/NAME/.
"""
import argparse
import os
import re
import shutil
import struct
import subprocess
import sys

import scenario
import symbols

REPO = scenario.REPO
STAND_IN = os.path.join(REPO, "build", "tests", "xinput1_4.dll")    # CMakeLists.txt, xinput_stand_in
RUNS = os.path.join(REPO, "analysis", "pads")
FRAMES = 1500
HANDLE = 0x58490000     # src/input_bridge.c's HANDLE_BASE: a pad's handle is this and its port

ONE, TWO, OUT = [[0, 1], [0], [0], [0]], [[0, 1], [0, 1], [0], [0]], [[0, 1], [0, 1, 0], [0], [0]]

# From the menu to a match in versus mode's first level: New Game, down to Versus Mode, the level, the first
# player's Veritech; the second player's, with the second pad; the match's options, and the start
VERSUS = "0:150:a,0:400:down,0:450:a,0:600:a,0:750:a,1:930:a,0:1050:a,1:1100:a,0:1200:a,1:1250:a"
VERSUS_FRAMES = 3000        # some 450 of the match
VERSUS_PICTURE = 2990       # the frame of it looked at
# Its rows that are black from side to side, the first and the last: the line, five rows of each half. Each
# player's view draws it whole, cut to its half. With the vertices already on the screen taken to the
# viewport once more there were two, 117 to 119 and 360 and 361 (the fix of 30-11-2026)
LINE = [(235, 244)]

# name: the stand-in's pads (HOST_PADS); the steps each port's handle has to take, 1 open and 0 not, the
# first the one it starts with; and, where it has them, a pad script of the port's, the stand-in's presses
# (HOST_PADS_SCRIPT), settings of the port's, how many frames it runs, the players its level has to have
# (PlayerCount), the black rows its frame VERSUS_PICTURE has to have and what the stand-in has to tell (a
# regular expression)
CHECKS = {
    "none":           {"pads": "", "handles": ONE},
    "one":            {"pads": "0", "handles": ONE},
    "two":            {"pads": "0,1", "handles": TWO},
    "four":           {"pads": "0,1,2,3", "handles": [[0, 1]] * 4},
    "second_only":    {"pads": "2", "handles": [[0, 1], [0], [0, 1], [0]]},
    # put in while the game runs, and taken out again
    "put_in":         {"pads": "0,1@400", "handles": TWO},
    "taken_out":      {"pads": "0,1@300-500", "handles": OUT},
    "there_then_out": {"pads": "0,1@0-400", "handles": OUT},
    # a run nobody plays has only the pad its script presses, whatever is plugged in
    "scripted":       {"pads": "0,1", "handles": ONE, "script": "f900:a"},
    "versus":         {"pads": "0,1", "handles": TWO, "press": VERSUS, "frames": VERSUS_FRAMES, "players": 2,
                       "line": LINE},
    "versus_gpu":     {"pads": "0,1", "handles": TWO, "press": VERSUS, "frames": VERSUS_FRAMES, "players": 2,
                       "line": LINE, "settings": {"ROBOTECH_VP_GPU": "1"}},
    # the game asks whether a pad has motors only when it is put in while it runs, and sets them as it loads
    # a level (that call of Windows' came back to the port's own XInputSetState, without end: 30-11-2026)
    "rumble":         {"pads": "0,1@100", "handles": TWO, "press": VERSUS, "frames": VERSUS_FRAMES, "players": 2,
                       "told": r"(?m)^read \d+: pad 1 motors [1-9]\d* \d+$"},
}


def start(exe, name, pads, script=None, frames=FRAMES, more=None):
    """Runs a copy of 'exe' beside the stand-in, with 'pads' (HOST_PADS): (its folder, its exit code or None,
    what it wrote to stderr)."""
    out = os.path.join(RUNS, name)
    shutil.rmtree(out, ignore_errors=True)
    os.makedirs(os.path.join(out, "saves"))
    shutil.copy2(exe, out)
    shutil.copy2(STAND_IN, out)
    env = {key: value for key, value in os.environ.items() if not key.startswith(("ROBOTECH_", "HOST_PADS"))}
    env.update({
        "HOST_PADS": pads,
        "HOST_PADS_LOG": os.path.join(out, "pads.txt"),
        "ROBOTECH_VIRTUAL_CLOCK": "1",
        "ROBOTECH_EXIT_FRAME": str(frames),
        "ROBOTECH_GAME_DIR": scenario.game_dir("no"),
        "ROBOTECH_SAVE_DIR": os.path.join(out, "saves"),
        "ROBOTECH_FIXES": "0",
        "RECOMP_WATCHDOG_SECS": str(frames // 60 * 3 + 60),
    })
    if script:
        env["ROBOTECH_PAD_SCRIPT"] = script
    env.update(more or {})
    log = os.path.join(out, "stderr.txt")
    with open(log, "w") as err:
        try:
            code = subprocess.run([os.path.join(out, os.path.basename(exe))], cwd=REPO, env=env,
                                  stdout=subprocess.DEVNULL, stderr=err, timeout=frames // 60 * 4 + 120).returncode
        except subprocess.TimeoutExpired:
            code = None
    return out, code, open(log, encoding="utf-8", errors="replace").read()


def black_rows(path):
    """The runs of a frame's rows that are black from side to side, [(first, last)], of a 24-bit BMP of the
    port's (its rows from the bottom up)."""
    data = open(path, "rb").read()
    start_at, = struct.unpack_from("<I", data, 10)
    width, height = struct.unpack_from("<ii", data, 18)
    pitch = (width * 3 + 3) & ~3
    runs = []
    for row in range(height):
        at = start_at + (height - 1 - row) * pitch
        if not any(data[at:at + width * 3]):
            if runs and runs[-1][1] == row - 1:
                runs[-1] = (runs[-1][0], row)
            else:
                runs.append((row, row))
    return runs


def check(exe, name):
    """What is wrong with a check, or None."""
    it = CHECKS[name]
    addresses = {var["name"]: address for address, var in symbols.load()["vars"].items()}
    base, players = addresses["vcPadHandles"], addresses["PlayerCount"]
    watched = ",".join("%X" % address for address in [base + 4 * port for port in range(4)] + [players])
    more = {"ROBOTECH_WATCH": watched, "HOST_PADS_SCRIPT": it.get("press", "")}
    more.update(it.get("settings", {}))
    if "line" in it:        # (its first frame is dumped too)
        more.update({"ROBOTECH_D3D11_DUMP": os.path.join(RUNS, name, "f"),
                     "ROBOTECH_D3D11_DUMP_EVERY": str(VERSUS_PICTURE)})
    out, code, log = start(exe, name, it["pads"], it.get("script"), it.get("frames", FRAMES), more)
    ended = scenario.how_it_ended(code, log)
    if ended:
        return ended
    steps, most = [[] for _ in range(4)], 0
    for address, value in re.findall(r"(?m)^\[WATCH\] frame \d+ 0x([0-9A-F]{8}) = 0x([0-9A-F]{8})$", log):
        address, value = int(address, 16), int(value, 16)
        if address == players:
            most = max(most, value)
            continue
        port = (address - base) // 4
        if value not in (0, HANDLE | port):
            return "port %d has the handle %08X" % (port, value)
        steps[port].append(int(value != 0))
    # the first value is the one of the first frame shown: where the pads are opened before it, there is no 0
    steps = [([0] if found[:1] == [1] else []) + found for found in steps]
    if steps != it["handles"]:
        return "the ports' handles went %s, not %s (1 open, 0 not)" % (steps, it["handles"])
    if "players" in it and most != it["players"]:
        return "the level had %d players at most, not %d" % (most, it["players"])
    pads_log = os.path.join(out, "pads.txt")
    told = open(pads_log, encoding="utf-8").read() if os.path.exists(pads_log) else ""
    if "told" in it and not re.search(it["told"], told):
        return "nothing in pads.txt as %s" % it["told"]
    if "line" in it:
        picture = os.path.join(out, "f%05d.bmp" % VERSUS_PICTURE)
        if not os.path.exists(picture):
            return "no picture of frame %d" % VERSUS_PICTURE
        found = black_rows(picture)
        if found != it["line"]:
            return "the rows black from side to side are %s, not %s" % (found, it["line"])
    if it.get("settings", {}).get("ROBOTECH_VP_GPU") == "1" and " on the GPU, " not in log:
        return "no vertex program was drawn on the GPU"
    return None


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("names", nargs="*", help="checks to make (all by default): " + ", ".join(CHECKS))
    ap.add_argument("--exe", default=scenario.EXE, help="the executable (default: the build's)")
    args = ap.parse_args()
    unknown = [name for name in args.names if name not in CHECKS]
    if unknown:
        ap.error("no such check: " + ", ".join(unknown))
    for needed in (args.exe, STAND_IN):
        if not os.path.exists(needed):
            sys.exit("no build at %s" % os.path.relpath(needed, REPO))
    failed = 0
    for name in args.names or CHECKS:
        why = check(os.path.abspath(args.exe), name)
        print("%-15s %s" % (name, why or "as it has to be"), flush=True)
        failed += why is not None
    print("%d of %d checks failed" % (failed, len(args.names or CHECKS)))
    sys.exit(1 if failed else 0)


if __name__ == "__main__":
    main()
