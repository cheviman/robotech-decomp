"""
Description: a register that holds one constant wherever it is read reads as that constant: its reads become the
literal and its assignments go, as the core's cleanup takes out what nothing reads any more.
Version: 1.0

The core already does this inside a block (expressions.propagate_constants): "ebx = 1u; if (x == ebx)" in one block
is "if (x == 1u)". The compiler keeps a constant in a register the whole function long, though, across its calls and
branches (ebx = 0 at the start, then "if (count == ebx)", "MEM32(p) = ebx" in every block after), and those webs
were left to the writer, which named them after their register or, worse, by what they meet (a name read wrong in
"if (forced != cleared)"). Here the same is done across the blocks: what each register holds where each block starts
is worked out over the function's graph, as variables.py finds which definitions reach a read (the same
definitions: an assignment, a call that hands the register back, nothing else), and a read every definition reaching
which sets the same constant is that constant. A read the function's entry, a call or any other value reaches
too stays the register.

The constant is put in the IR, not in the text: the printer then sees a constant where the core's own rules want
one (a signed comparison with 0, an address that is a variable's, a mask), and a register worked out from it
("eax = eax + 1" where eax is 0) is a constant in its turn: the analysis goes round until nothing changes. What
the register's assignments were for goes then with the core's cleanup (cleanup.eliminate, run again), and one that
something still reads without naming it (a call that takes the register as its argument, the function's result)
stays, and its variable with it.

Only the seven registers a function keeps its own values in (not ESP, the guest's stack pointer, nor the
arguments, the x87's depths or the decompiler's own registers) and none that is a global variable of the C.
"""

import json
import threading

from decompiler import expressions
from v60 import ir

from x86.profile import EAX, EBP, EBX, ECX, EDI, EDX, ESI

REGISTERS = (EAX, ECX, EDX, EBX, EBP, ESI, EDI)
TOP = "top"         # (a value that is no one constant, or one not known: the entry's, a call's)
ROUNDS = 8          # (rounds of the analysis at most: a constant worked out from another makes one more)

# what the rule did, over the build (--hint-stats style counts, for the report): reads that became a constant, by
# where they are; assignments of a constant the cleanup took out after; and the hand names (symbols.txt local
# lines) of the assignments taken out, by (function entry, instruction address, register)
COUNTS = {}
GONE_SITES = set()
LOCK = threading.Lock()


def merged(old, new):
    """What a register holds where two ways meet: the one constant both hold, else TOP (None: nothing reaches)."""
    if old is None:
        return new
    if new is None or old is TOP or new is TOP:
        return old if new is None else TOP
    return old if old.value == new.value else TOP


def written(statement, flow, call_results, context):
    """{register: the constant it is set to, or TOP} for the registers 'statement' writes (as variables.py's
    statement_defs, and what the analysis' summaries say a call or an effect may write besides)."""
    found = {}
    if isinstance(statement, ir.SetReg):
        if statement.index in REGISTERS and statement.index not in context:
            value = statement.value
            found[statement.index] = value if isinstance(value, ir.Const) and value.bits == 32 else TOP
        return found
    if isinstance(statement, (ir.Call, ir.TailCall, ir.Effect)):
        registers = set(call_results.get(id(statement), ()))
        if not isinstance(statement, ir.TailCall):
            registers |= {variable[1] for variable in flow.statement_writes(statement) if variable[0] == "r"}
        return {index: TOP for index in registers if index in REGISTERS}
    if not isinstance(statement, (ir.SetTemp, ir.SetFlag, ir.SetStack, ir.Store)):
        return {index: TOP for index in REGISTERS}    # (no statement the x86 code has: nothing is known after it)
    return found


def block_starts(function, flow, call_results, context):
    """{label: {register: the constant it holds where the block starts, or TOP}} for the blocks the entry
    reaches (what the entry holds is TOP)."""
    blocks = function.blocks
    start = {function.entry: {index: TOP for index in REGISTERS}}
    pending = [function.entry]
    while pending:
        label = pending.pop()
        state = dict(start[label])
        for statement in blocks[label].statements:
            state.update(written(statement, flow, call_results, context))
        for successor in blocks[label].successors():
            old = start.get(successor)
            new = state if old is None else {index: merged(old.get(index), state.get(index)) for index in REGISTERS}
            if new != old:
                start[successor] = dict(new)
                pending.append(successor)
    return start


def place(statement, node):
    """Where a read is, for COUNTS: in a memory address, in what a store writes, in a condition, else elsewhere."""
    addresses = [statement.address] if isinstance(statement, ir.Store) else []
    for expression in ir.statement_expressions(statement):
        addresses += [load.address for load in ir.walk(expression) if isinstance(load, ir.Load)]
    if any(each is node for address in addresses for each in ir.walk(address)):
        return "address"
    if isinstance(statement, ir.Store):
        return "stored"
    if isinstance(statement, (ir.Branch, ir.Switch)):
        return "condition"
    return "other"


def replace(function, starts, flow, call_results, context, counts):
    """Each read of a register that holds one constant there becomes it; how many changed."""
    changed = 0
    for label, start in starts.items():
        block = function.blocks[label]
        state = dict(start)
        for statement in block.statements + [block.end]:
            if statement is None:
                continue
            reads = [node for expression in ir.statement_expressions(statement) for node in ir.walk(expression)
                     if isinstance(node, ir.Reg) and node.index in REGISTERS and node.index not in context
                     and isinstance(state.get(node.index), ir.Const)]
            if reads:
                for node in reads:
                    where = place(statement, node)
                    counts[where] = counts.get(where, 0) + 1
                ids = {id(node) for node in reads}

                def change(node, ids=ids, state=state):
                    if id(node) in ids:
                        constant = state[node.index]
                        return constant if constant.bits == node.bits else ir.Const(constant.value, node.bits)
                    return None
                ir.map_statement(statement, change)
                ir.map_statement(statement, expressions.simplify_node)
                changed += len(reads)
            if statement is not block.end:
                state.update(written(statement, flow, call_results, context))
    return changed


def constant_sets(function):
    """{id(statement): (statement, its origin)} of the assignments of a constant to one of REGISTERS."""
    return {id(statement): (statement, getattr(statement, "origin", None))
            for block in function.blocks.values() for statement in block.statements
            if isinstance(statement, ir.SetReg) and statement.index in REGISTERS
            and isinstance(statement.value, ir.Const)}


def fold(function, flow, call_results, context, after, start, eliminate, whole=()):
    """The rule on one tidied function, in place: (after, start) as cleanup.eliminate gives them, again where
    anything changed. 'eliminate()' runs the core's cleanup on the function as decompile.py does."""
    counts = {}
    before = constant_sets(function)
    total = 0
    for _ in range(ROUNDS):
        changed = replace(function, block_starts(function, flow, call_results, context), flow, call_results,
                          context, counts)
        if not changed:
            break
        total += changed
    if not total:
        return after, start
    after, start = eliminate()
    expressions.tidy(function, flow, after, whole)
    expressions.simplify_function(function)
    left = constant_sets(function)
    gone = [(statement, origin) for key, (statement, origin) in before.items() if key not in left]
    with LOCK:
        COUNTS["functions"] = COUNTS.get("functions", 0) + 1
        COUNTS["reads"] = COUNTS.get("reads", 0) + total
        for where, count in counts.items():
            COUNTS["reads in " + where] = COUNTS.get("reads in " + where, 0) + count
        COUNTS["assignments gone"] = COUNTS.get("assignments gone", 0) + len(gone)
        GONE_SITES.update((function.entry, origin, statement.index) for statement, origin in gone
                          if origin is not None)
    return after, start


def report(path=None):
    """One line of what the rule did over the build (and, with 'path', its counts and the instructions of the
    assignments gone, for the hand names they had, in a JSON file); the counts start again after it, for the
    analysis worked out again (decompile.py's write)."""
    line = "constant webs: %d reads made the constant in %d functions (%s), %d assignments of a constant gone" % (
        COUNTS.get("reads", 0), COUNTS.get("functions", 0),
        ", ".join("%s %d" % (key[len("reads in "):], value) for key, value in sorted(COUNTS.items())
                  if key.startswith("reads in ")),
        COUNTS.get("assignments gone", 0))
    if path is not None:
        with open(path, "w") as out:
            json.dump({"counts": COUNTS, "gone": ["0x%08X 0x%08X %d" % site for site in sorted(GONE_SITES)]}, out,
                      indent=1)
    COUNTS.clear()
    GONE_SITES.clear()
    return line
