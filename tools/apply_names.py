"""
Name:        apply_names.py
Description: writes the names of symbols/symbols.txt into the disassembly (analysis/disasm/functions.json)
             before recompiling
Version:     0.3.0
Created:     25-10-2026
Modified:    08-12-2026
Author:      Sebastian Toyos

    py -3 tools/apply_names.py

The recompiler emits whatever `name` an entry of functions.json carries, as
the C function name, in call sites and in the dispatch table. tools.disasm
rewrites functions.json from scratch, so this runs after it every time
(pipeline.py does), and every run starts from the disassembler's own names,
so a name symbols.txt no longer gives does not stay behind.

symbols.txt is the one place names live (tools/symbols.py); the names in it
are already the C's, prefixes for clashes included.

Before the names, a start of symbols/seed_functions.json the disassembly does
not have is cut out of the entry it sits in. The project's C comes from the
disassembly of 26-10-2026, which is not made again (README.md), so a function
found since cannot get in by tools.disasm: SpawnStateTrigger_StateMachine was
run together with the function before it, past that one's jump table.
"""
import json
import os
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FUNCS = os.path.join(REPO, "analysis", "disasm", "functions.json")
SEEDS = os.path.join(REPO, "symbols", "seed_functions.json")
XBE = os.path.join(REPO, "analysis", "default.xbe")
ANALYSIS_JSON = os.path.join(REPO, "analysis", "default_analysis.json")
sys.path.insert(0, os.path.join(REPO, "tools"))
import symbols  # noqa: E402


def split_at_seeds(funcs):
    """The seeds that are no entry's start cut out of the entry they sit in, which ends before the padding
    and the jump table that come before them (the disassembler's entries end before their tables, and the
    lifter reads all of an entry as code); the calls of each part go with it. 'funcs' is changed; the starts
    cut are handed back."""
    starts = {int(f["start"], 16) for f in funcs}
    missing = sorted(int(s["start"], 16) for s in json.load(open(SEEDS)))
    missing = [seed for seed in missing if seed not in starts]
    if not missing:
        return []
    import capstone
    image = open(XBE, "rb").read()
    sections = [(int(s["virtual_addr"], 16), int(s["raw_addr"], 16), s["raw_size"])
                for s in json.load(open(ANALYSIS_JSON))["sections"]]
    disassembler = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)

    def code(low, high):
        for base, raw, size in sections:
            if base <= low < base + size:
                return image[raw + low - base:raw + high - base]
        sys.exit("apply_names: no section has 0x%08X" % low)

    def decoded(low, high):
        return list(disassembler.disasm_lite(code(low, high), low))

    def called(instructions):
        return {int(operand, 16) for _, _, mnemonic, operand in instructions
                if mnemonic == "call" and operand.startswith("0x")}

    cut = []
    for seed in missing:
        whole = next((f for f in funcs if int(f["start"], 16) < seed < int(f["end"], 16)), None)
        if whole is None:
            continue    # between two entries: tools.disasm takes it from the seeds
        start, end = int(whole["start"], 16), int(whole["end"], 16)
        padding = bytes([0x90, 0xCC])       # nop, int3
        before = start + len(code(start, seed).rstrip(padding))
        while start < int.from_bytes(code(before - 4, before), "little") < before - 4:     # the table's words
            before -= 4
        before = start + len(code(start, before).rstrip(padding))
        first, second = decoded(start, before), decoded(seed, end)
        new = dict(whole, start="0x%08X" % seed, end="0x%08X" % end, size=end - seed,
                   name="sub_%08X" % seed, detection_method="seed_split", num_instructions=len(second),
                   calls_to=["0x%08X" % a for a in sorted(called(second))], called_by=[])
        gone = called(second) - called(first)
        whole.update(end="0x%08X" % before, size=before - start,
                     num_instructions=max(whole["num_instructions"] - len(second), 0),
                     calls_to=[a for a in whole["calls_to"] if int(a, 16) not in gone])
        funcs.insert(funcs.index(whole) + 1, new)
        for f in funcs:
            target = int(f["start"], 16)
            callers = {int(a, 16) for a in f["called_by"]}
            if target in gone:
                callers.discard(start)
            if target in called(second):
                callers.add(seed)
            f["called_by"] = ["0x%08X" % a for a in sorted(callers)]
        cut.append(seed)
    return cut


def main():
    wanted = symbols.load()["func"]
    funcs = json.load(open(FUNCS))
    for seed in split_at_seeds(funcs):
        print("cut out of the entry before it: 0x%08X (symbols/seed_functions.json)" % seed)
    by_start = {int(f["start"], 16): f for f in funcs}
    for f in funcs:
        if f.get("detection_method") != "entry_point":
            f["name"] = "sub_%08X" % int(f["start"], 16)
    applied, missing = 0, []
    for a, name in sorted(wanted.items()):
        f = by_start.get(a)
        if not f:
            missing.append((a, name))
            continue
        if f.get("detection_method") == "entry_point":
            # main.c calls the entry by this name (the template's contract)
            f["name"] = "xbe_entry_point"
            continue
        f["name"] = name
        applied += 1
    with open(FUNCS, "w", newline="\n") as fh:
        json.dump(funcs, fh, indent=2)
    print("named %d functions from symbols/symbols.txt" % applied)
    for a, name in missing:
        print("  not a disasm entry, skipped: 0x%08X %s" % (a, name))


if __name__ == "__main__":
    main()
