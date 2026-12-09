"""
Name:        code_left.py
Description: the game's code that is in no function of the C, counted by the instructions each entry reaches
Version:     0.1.0
Created:     9-12-2026
Modified:    9-12-2026
Author:      Sebastian Toyos

tools/faithful.py counts the bytes of the entries (functions and pieces of them) that are in no function of the
C by the ranges of analysis/disasm/functions.json. The ranges of a function's own entry can end before its
code does (a piece that sits after a `ret` and is reached by a jump from inside the function: AIConditionNotEngaged's
test of its argument), and jump tables, byte tables and padding sit in the ranges too, so that count has bytes
that are no code left behind, and its entries are partly the aliases of code the C already has.

This counts what is left as code: the bytes of the instructions that each entry not in C reaches, by the flow
of the disassembler's decode (branches, jumps, calls' returns), that no function of the C or of the hand-written
ones reaches itself. An entry that is a piece of a function in C, or an alias of one, reaches only what that
function reaches, and has none of its own.

    py -u tools/code_left.py            # the figures and the entries with code of their own
"""
import json
import os
import sys
import time

TOOLS = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(TOOLS, "core"))
sys.path.insert(0, os.path.join(TOOLS, "console"))
sys.path.insert(0, TOOLS)

import faithful        # noqa: E402
import hand_functions  # noqa: E402
import symbols         # noqa: E402
from x86 import disassembler  # noqa: E402


def reached(program, entry):
    """The bytes of the instructions that run from 'entry', by the decode of its function."""
    function = program.function(entry)
    seen = {}
    todo = [entry]
    while todo:
        at = todo.pop()
        instruction = function.instructions.get(at)
        if instruction is None or at in seen:
            continue
        seen[at] = instruction
        if instruction.flow in (disassembler.FLOW_BRANCH, disassembler.FLOW_JUMP, disassembler.FLOW_COMPUTED):
            todo.extend(target for target in instruction.targets if target in function.instructions)
        if instruction.flow in (disassembler.FLOW_NONE, disassembler.FLOW_CALL, disassembler.FLOW_BRANCH):
            todo.append(instruction.next)
    found = set()
    for at, instruction in seen.items():
        found.update(range(at, at + instruction.length))
    return found


def code_left():
    """(the entries with code of their own in no function of the C: [(entry, name, bytes)], the bytes together,
    the entries of the game that are not in C)."""
    sym = symbols.load()
    spans = {int(f["start"], 16): (int(f["end"], 16), f["section"])
             for f in json.load(open(faithful.FUNCTIONS, encoding="utf-8"))}
    game, left, in_c = faithful.left_entries(sym, spans)
    by_hand = set(hand_functions.hand_functions()[0])
    program = disassembler.Program(sym["func"])
    covered = set()
    for entry in game:
        if entry in in_c or entry in by_hand:
            covered |= reached(program, entry)
    rows = []
    together = set()
    for entry in sorted(left):
        own = reached(program, entry) - covered
        if own:
            rows.append((entry, sym["func"].get(entry) or "sub_%08X" % entry, len(own)))
            together |= own
    return rows, len(together), len(left)


def main():
    start = time.time()
    rows, size, entries = code_left()
    print("%d entries not in C (tools/faithful.py), %d of them with code of their own in no function of the C: "
          "%d bytes (%.0f s)" % (entries, len(rows), size, time.time() - start))
    for entry, name, own in sorted(rows, key=lambda row: -row[2]):
        print("%08X %-46s %6d" % (entry, name, own))


if __name__ == "__main__":
    main()
