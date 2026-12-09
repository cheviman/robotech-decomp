"""
Name:        typed_values.py
Description: what a handle resolves to and what a call hands back, for the decompiler's typing
Version:     0.1.0
Created:     29-11-2026
Modified:    29-11-2026
Author:      Sebastian Toyos

The typing (Typing in tools/decompile.py, over tools/core/decompiler/pointers.py) knows a pointer to a
structure where symbols.txt says a parameter is one, or where it is read from a field that points at one.
This adds two more places it starts:

- **A handle.** The game names its objects by a number (GameObjectEntry.handle) and gets the object's
  record with GameObjectFromHandle(handle, &eax, ...), or straight from GameObjectLastObject when the
  handle is GameObjectLastHandle, the one resolved last. symbols.txt says what a handle resolves to with
  an @: `param F REG NAME @STRUCT`, `field OWNER OFFSET NAME u32 @STRUCT`, `ADDRESS var NAME u32[N] @STRUCT`.
  A handle is followed as a pointer is (copies into registers, stack slots and temporaries; a read of a
  handle field through a typed pointer, of a handle variable at its address or at an index), but it points
  at nothing: what GameObjectFromHandle hands back in eax for it is a STRUCT, and so is GameObjectLastObject
  where the handle was resolved or compared with GameObjectLastHandle just before (on both ways out of the
  comparison: the slow way calls GameObjectFromHandle with it, which leaves its object there too). The two
  ways meet with the same STRUCT, so the merge keeps it. Any other call forgets what GameObjectLastObject
  holds.
- **A call's result.** `ret FUNCTION [REG] STRUCT` (REG eax unless said: a result the C writes through
  p_REG): after a call of FUNCTION its result REG points at a STRUCT; `ret FUNCTION [REG] @STRUCT`, it is
  a handle of one.

Both stay in the function, as the typing's other kinds: a callee learns nothing from its caller, a caller
from a callee, but what a ret line says.

The handles' kinds are kept in the typing's state under keys of their own, ("handle", where), so that the
core never takes one for a pointer: pointers.access() has no structure by that name to look up, and no
writer sees them.
"""
import re

from decompiler import pointers
from v60 import ir

from x86.profile import ARG0, EAX, NAMES

RESOLVE = "GameObjectFromHandle"        # (handle, &eax, &ecx, &edx): eax the object's record
LAST_HANDLE = "GameObjectLastHandle"
LAST_OBJECT = "GameObjectLastObject"
LAST = ("handle", "last")               # the state's key: the structure GameObjectLastObject points at now
REGISTERS = {name: index for index, name in NAMES.items()}


def handle_key(node):
    """The state's key for the handle a register, temporary or stack slot holds; None for anything else."""
    if isinstance(node, ir.Reg):
        return "handle", node.index
    if isinstance(node, ir.Temp):
        return "handle", "temp", node.name
    if isinstance(node, ir.Stack):
        return "handle", "stack", node.offset
    return None


def indexed_parts(address):
    """(the two terms, the constant) of an address "term + term [+ constant]", or None."""
    terms, constant = [], [0]

    def gather(node, sign):
        if isinstance(node, ir.Const):
            constant[0] += sign * node.value
        elif isinstance(node, ir.Op) and node.name == "add" and node.bits == 32:
            gather(node.args[0], sign)
            gather(node.args[1], sign)
        elif isinstance(node, ir.Op) and node.name == "sub" and node.bits == 32 and isinstance(node.args[1], ir.Const):
            gather(node.args[0], sign)
            constant[0] -= sign * node.args[1].value
        else:
            terms.append(node)
    gather(address, 1)
    if len(terms) != 2:
        return None
    return terms, ((constant[0] & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000


def scaled(node):
    """(what is scaled, by how much): i of i * k and of i << n; the term itself, by 1."""
    if isinstance(node, ir.Op) and node.name in ("mul", "shl") and len(node.args) == 2 \
            and isinstance(node.args[1], ir.Const):
        return node.args[0], node.args[1].value if node.name == "mul" else 1 << node.args[1].value
    return node, 1


def indexed_hit(address, state):
    """(structure, offset in its record, the base's node, the index's node, the bytes one of the index counts)
    of an access "base + index * size [+ offset]" whose base points at a record of that structure, else None.
    The offset is where element 0 would be: the writer looks there for an array of elements that size."""
    parts = indexed_parts(address)
    if parts is None:
        return None
    terms, constant = parts
    found = []
    for base, other in (terms, terms[::-1]):
        key = base.index if isinstance(base, ir.Reg) else ("temp", base.name) if isinstance(base, ir.Temp) \
            else ("stack", base.offset) if isinstance(base, ir.Stack) else None
        kind = state.get(key) if key is not None else None
        if kind is not None and kind[0] in pointers.STRUCTS:
            found.append((kind, base, other))
    if len(found) != 1:
        return None
    kind, base, other = found[0]
    # (the writer spells the field from the record's start: a pointer into a record is left as it is)
    if kind[1] or not 0 <= constant < pointers.STRUCTS[kind[0]]:
        return None
    index, size = scaled(other)
    return kind[0], constant, base, index, size


def element_place(arrays, hit):
    """(structure, offset) of the element of an array of 4-byte values an indexed_hit() counts from: where the
    access's constant lies, or one element on where that is the first of the next array (elements[i - 1], as
    X86Writer.indexed_element takes it); None where there is no such array."""
    here, after = arrays.get((hit[0], hit[1])), arrays.get((hit[0], hit[1] + 4))
    if after is not None and after != here:
        return hit[0], hit[1] + 4
    return (hit[0], hit[1]) if here is not None else None


def held(state, key):
    """The structure the handle under 'key' resolves to, or None. (A handle's kind in the state is
    ("@", STRUCT): a tuple as the core's kinds, whose first word no structure has.)"""
    kind = state.get(key)
    return kind[1] if kind is not None and kind[0] == "@" else None


def written_key(statement):
    """The state's handle key of what a SetReg, SetTemp or a pointer-wide SetStack writes, else None."""
    if isinstance(statement, ir.SetReg):
        return "handle", statement.index
    if isinstance(statement, ir.SetTemp):
        return "handle", "temp", statement.temp.name
    if isinstance(statement, ir.SetStack):
        return "handle", "stack", statement.offset
    return None


def field_walk(sym, pick):
    """{(struct, offset): what pick(field) says} for every structure's fields, its base's (where it names
    none there) and the fields of the records in place in it (field ... INNER, INNER[N]), as
    decompile.pointer_fields walks them."""
    import symbols
    found = {}

    def walk(owner, name, start, size, depth):
        seen, at = set(), name
        while at in sym["structs"] and at not in seen:
            seen.add(at)
            for field in sym["structs"][at]["fields"]:
                offset = start + field["offset"]
                value = pick(field)
                if value is not None:
                    # (a field TYPE[N] says it of each of its N elements: the handles of Entity.lock_targets)
                    kind, count = symbols.field_shape(field) if field.get("embed") is None else (None, None)
                    for number in range(count if count and count > 0 else 1):
                        place = offset + number * symbols.WIDTHS.get(kind, 4)
                        if place < size:
                            found.setdefault((owner, place), value)
                if field.get("embed") and depth < 8:
                    kind, count = symbols.field_shape(field)
                    one = sym["structs"].get(kind, {}).get("size", 0)
                    for number in (range(count if count and count > 0 else 1) if one else ()):
                        walk(owner, kind, offset + number * one, size, depth + 1)
            at = sym["structs"][at].get("base")
    for name, st in sym["structs"].items():
        walk(name, name, 0, st.get("size", 0), 0)
    return found


class Values:
    """symbols.txt's handles and call results, as the typing reads them (Typing.values)."""

    def __init__(self, sym, program, flow, built, found):
        declared = {name for name, st in sym["structs"].items() if st.get("size")}
        by_name = {}
        for entry in set(built) | set(flow.outside):
            real = flow.aliases.get(entry, entry)
            if real in program.functions:
                by_name.setdefault(program.functions[real][1], set()).add(entry)
        self.refused = []           # (line kind, words, why)
        # a parameter that is a handle: {entry: {("handle", register): STRUCT}}, the hints' form
        self.hints, self.params = {}, 0
        for (function, register), struct in sorted(sym.get("param_handles", {}).items()):
            entries = {entry for entry in by_name.get(function, ()) if entry in built}
            index = REGISTERS.get(register)
            if struct not in declared:
                self.refused.append(("param", (function, register, "@" + struct), "no struct line for %s" % struct))
            elif not entries:
                self.refused.append(("param", (function, register, "@" + struct), "not decompiled"))
            elif any(("r", index) not in found[entry].params for entry in entries):
                self.refused.append(("param", (function, register, "@" + struct),
                                     "its signature does not take %s" % register))
            else:
                for entry in entries:
                    self.hints.setdefault(entry, {})[("handle", index)] = ("@", struct)
                    self.params += 1
        # a field that holds a handle, through a typed pointer: {(struct, offset): STRUCT}
        self.fields = field_walk(sym, lambda field: field.get("handle") if field.get("handle") in declared
                                 and re.match(r"^u32(\[\d+\])?$", field["type"]) else None)
        # a variable that holds a handle (each element of a u32[N]): {address: STRUCT}
        self.variables = {}
        for address, var in sym["vars"].items():
            struct = var.get("handle")
            if struct is None:
                continue
            if struct not in declared:
                self.refused.append(("var", (var["name"], "@" + struct), "no struct line for %s" % struct))
                continue
            kind, _, rest = var["type"].partition("[")
            count = int(rest.rstrip("]")) if rest.rstrip("]") else 1
            for number in range(count):
                self.variables[address + 4 * number] = struct
        # what a call hands back: {target entry: {register: kind}}, kind (STRUCT, 0) or ("handle", STRUCT)
        self.results, self.rets = {}, 0
        for (function, register), (struct, handle) in sorted(sym.get("results", {}).items()):
            index = REGISTERS.get(register)
            entries = by_name.get(function, set())
            words = (function, register, ("@" if handle else "") + struct)
            if struct not in declared:
                self.refused.append(("ret", words, "no struct line for %s" % struct))
            elif not entries:
                self.refused.append(("ret", words, "no call of it in the decompiled C"))
            elif any(entry in found and ("r", index) not in found[entry].results for entry in entries):
                self.refused.append(("ret", words, "it hands back no %s" % register))
            else:
                for entry in entries:
                    self.results.setdefault(entry, {})[index] = ("handle", struct) if handle else (struct, 0)
                self.rets += 1
        addresses = {var["name"]: address for address, var in sym["vars"].items()}
        self.last_handle, self.last_object = addresses.get(LAST_HANDLE), addresses.get(LAST_OBJECT)
        self.resolve = {entry for entry in by_name.get(RESOLVE, ()) if entry in found}
        self.flow, self.functions = flow, built
        self.marks, self.marked = {}, set()
        # an element of an array field by its number (record + index * size) is followed too (decompile.py),
        # in the fields that are arrays of 4-byte values: {(struct, offset of each element): which field}
        self.indexed = False

        def four(field):
            if field.get("embed") is not None:
                return None
            import symbols
            kind, count = symbols.field_shape(field)
            return (field["name"], field["offset"]) if count and count > 0 and symbols.WIDTHS.get(kind) == 4 else None
        self.arrays = field_walk(sym, four)

    def with_hints(self, hints):
        """The typing's hints with the handle parameters' added."""
        out = {entry: dict(kinds) for entry, kinds in hints.items()}
        for entry, kinds in self.hints.items():
            out.setdefault(entry, {}).update(kinds)
        return out

    # ---- one function ----

    def enter(self, entry):
        """Before the typing goes through a function: the first statement of each way out of a block that
        ends on a comparison, with the two things it compares (marks); take_marks() looks there whether one
        of them is GameObjectLastHandle (read there, or held in a register: ecx = GameObjectLastHandle;
        if (eax != ecx)) and the other a typed handle."""
        if entry in self.marked or self.last_handle is None:
            return
        self.marked.add(entry)
        function = self.functions[entry]
        for block in function.blocks.values():
            compared = []
            for expression in ir.statement_expressions(block.end) if block.end is not None else ():
                for node in ir.walk(expression):
                    if isinstance(node, ir.Op) and len(node.args) == 2 and                             any(self.last_read(arg) or isinstance(arg, ir.Reg) for arg in node.args):
                        compared.append(tuple(node.args))
            if not compared:
                continue
            for successor in block.successors():
                statements = function.blocks[successor].statements
                if statements:
                    self.marks.setdefault(id(statements[0]), []).extend(compared)

    def last_read(self, node):
        return isinstance(node, ir.Load) and node.bits == 32 and isinstance(node.address, ir.Const)             and node.address.value == self.last_handle

    def is_last(self, node, state):
        """True for GameObjectLastHandle, read or in a register that was set to it."""
        return self.last_read(node) or isinstance(node, ir.Reg) and ("lastreg", node.index) in state

    def handle_of(self, node, state, zeros=None):
        """The structure the handle 'node' computes resolves to, or None."""
        key = handle_key(node)
        if key is not None:
            return held(state, key)
        if isinstance(node, ir.Op) and node.name in ("zext", "fits") and len(node.args) == 1:
            return self.handle_of(node.args[0], state, zeros)
        if not isinstance(node, ir.Load) or node.bits != 32:
            return None
        base = pointers.constant_base(node.address)
        if base is not None and base in self.variables:
            return self.variables[base]
        hit = pointers.access(node.address, state, zeros)
        if hit is not None and hit[0] in pointers.STRUCTS:
            return self.fields.get((hit[0], hit[1]))
        if self.indexed:
            # an element of an array of handles by its number: what the field's elements are handles of
            hit = indexed_hit(node.address, state)
            place = element_place(self.arrays, hit) if hit is not None and hit[4] == 4 else None
            if place is not None:
                return self.fields.get(place)
        return None

    def before(self, statement, state, zeros):
        """Before the typing steps over 'statement': the comparison's mark taken in, and what the
        statement's value is as a handle (worked out on the state before it). Puts what
        GameObjectLastObject points at into the typing's targets for the step; after() takes it out."""
        self.take_marks(statement, state, zeros)
        value = None
        key = written_key(statement)
        if key is not None and (not isinstance(statement, ir.SetStack) or statement.bits == 32):
            value = self.handle_of(statement.value, state, zeros)
            if isinstance(statement, ir.SetReg) and self.is_last(statement.value, state):
                value = LAST_HANDLE     # (a register set to GameObjectLastHandle: see after())
        handed = None
        if isinstance(statement, ir.Call) and statement.slot is None:
            targets = set(self.flow.call_targets(statement))
            if targets and targets <= self.resolve:
                handed = held(state, ("handle", ARG0)) or False
        self.show_last(state)
        return value, handed

    def take_marks(self, statement, state, zeros):
        compared = self.marks.get(id(statement))
        if compared:
            structs = set()
            for one, other in compared:
                for handle, last in ((one, other), (other, one)):
                    if self.is_last(last, state) and not self.is_last(handle, state):
                        structs.add(self.handle_of(handle, state, zeros))
            structs.discard(None)
            if len(structs) == 1:
                state[LAST] = ("@", structs.pop())

    def show_last(self, state):
        if self.last_object is not None and LAST in state:
            pointers.TARGETS[("global", self.last_object)] = (state[LAST][1], 32)

    def hide_last(self):
        if self.last_object is not None:
            pointers.TARGETS.pop(("global", self.last_object), None)

    def after(self, statement, state, worked_out):
        """After the typing's step: the handle the statement wrote, the object GameObjectFromHandle hands
        back, the result a ret line types; a register a call writes holds no handle after it."""
        self.hide_last()
        value, handed = worked_out
        key = written_key(statement)
        if isinstance(statement, ir.SetReg):
            state.pop(("lastreg", statement.index), None)
            if value == LAST_HANDLE:
                state[("lastreg", statement.index)] = ("=", 0)
                value = None
        if key is not None:
            if value is not None and (not isinstance(statement, ir.SetStack) or statement.bits == 32):
                state[key] = ("@", value)
            else:
                state.pop(key, None)
            return
        if not isinstance(statement, (ir.Call, ir.Effect)):
            return
        for variable in self.flow.statement_writes(statement):
            if variable[0] == "r":
                state.pop(("handle", variable[1]), None)
                state.pop(("lastreg", variable[1]), None)
        if not isinstance(statement, ir.Call):
            return
        state.pop(LAST, None)
        if statement.slot is not None:
            return
        targets = list(self.flow.call_targets(statement))
        if handed is not None:
            # GameObjectFromHandle (handed False: a handle not typed): its eax is the handle's object, which
            # GameObjectLastObject holds too
            if handed:
                state[EAX] = (handed, 0)
                state[LAST] = ("@", handed)
            return
        said = [self.results.get(target) for target in targets]
        if said and all(kinds is not None and kinds == said[0] for kinds in said):
            for index, kind in said[0].items():
                if kind[0] == "handle":
                    state[("handle", index)] = ("@", kind[1])    # (a number: no pointer, whatever the step left)
                    if state.get(index, ("",))[0] in pointers.STRUCTS:
                        state.pop(index, None)
                else:
                    state[index] = kind
                    state.pop(("handle", index), None)

    def note(self, statement, state, zeros):
        """Before the typing notes the accesses of 'statement' (its record pass): as before()."""
        self.take_marks(statement, state, zeros)
        self.show_last(state)
