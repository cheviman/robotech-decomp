"""
Name:        typed_values.py
Description: what a handle resolves to and what a call hands back, for the decompiler's typing
Version:     0.2.0
Created:     29-11-2026
Modified:    16-12-2026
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

- **A handle resolved inline.** The engine looks a vc object's handle up itself, as vcObjectGet does: the
  class vcClassByType[handle >> 16], its table of instances at +0x6C, and the record at (handle & 0xFFFF) *
  0x4C in it, whose first word is the object. The values on the way are followed (the index, the type, the
  class, the table, the record: VALUE kinds under ("vc", where)), and the word read at the record of a
  typed handle points at its STRUCT. The look-up is kept in a cache of one (vcObjectCacheHandle and
  vcObjectCacheData), followed as GameObjectLastHandle and GameObjectLastObject are: a handle compared with
  or stored in vcObjectCacheHandle says what vcObjectCacheData points at, until the next call. A handle of 0
  or out of range takes a way of its own that sets the object's register to 0: a null STRUCT, so that the
  ways meet with the STRUCT kept (the compiler's test for it, handle & 0xFF000000, names that way out).

All stay in the function, as the typing's other kinds: a callee learns nothing from its caller, a caller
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
# the inline resolve of a vc object's handle (see the description above)
CLASS_BY_TYPE = "vcClassByType"         # each type's class
CACHE_HANDLE = "vcObjectCacheHandle"    # the handle looked up last, inline
CACHE_OBJECT = "vcObjectCacheData"      # its object
CACHED = ("handle", "cached")           # the state's key: the structure vcObjectCacheData points at now
CLASS_TABLE = 0x6C                      # vcClass.instances
INSTANCE = 0x4C                         # a record of that table, its object first
OUT_OF_RANGE = 0xFF000000               # no handle has these bits set
NO_HANDLE = ("vc", "none")              # the state's key: the structure of the handle that was found to be none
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


def number(node):
    """The constant 'node' is, however widened; None for anything else."""
    while isinstance(node, ir.Op) and node.name in ("sext", "zext", "fits", "trunc") and node.args:
        node = node.args[0]
    return node.value if isinstance(node, ir.Const) else None


def value_key(node):
    """The state's key for what a register, temporary or stack slot holds of a handle being resolved."""
    key = handle_key(node)
    return ("vc",) + key[1:] if key is not None else None


def two_before(address):
    """The address two bytes before 'address', where the constant in it can be moved; None where not."""
    if isinstance(address, ir.Const):
        return ir.Const(address.value - 2, address.bits)
    if isinstance(address, ir.Op) and address.name == "add" and len(address.args) == 2 \
            and isinstance(address.args[1], ir.Const):
        offset = address.args[1].value - 2
        return address.args[0] if offset == 0 else \
            ir.Op("add", (address.args[0], ir.Const(offset & 0xFFFFFFFF, address.args[1].bits)), address.bits)
    return None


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
        self.class_by_type = addresses.get(CLASS_BY_TYPE)
        self.cache_handle, self.cache_object = addresses.get(CACHE_HANDLE), addresses.get(CACHE_OBJECT)
        # the caches of one: (the handle looked up, its object, the state's key for what the object is)
        self.caches = [cache for cache in ((self.last_handle, self.last_object, LAST),
                                           (self.cache_handle, self.cache_object, CACHED)) if cache[0] is not None]
        # the way out of a resolve for no handle: id of its first statement: the handle tested; and the ids of
        # its "register = 0"
        self.null_ways, self.nulls = {}, set()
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
        ends on a comparison (past the blocks of tests alone on the way, marked()), with the two things it
        compares (marks); take_marks() looks there whether one
        of them is a cache's handle, GameObjectLastHandle or vcObjectCacheHandle (read there, or held in a
        register: ecx = GameObjectLastHandle; if (eax != ecx)), and the other a typed handle. And the zeros
        a resolve's way out for no handle sets (nulls)."""
        if entry in self.marked or not self.caches:
            return
        self.marked.add(entry)
        function = self.functions[entry]
        sources = {}
        for label, block in function.blocks.items():
            for successor in block.successors():
                sources.setdefault(successor, set()).add(label)
        for label, block in function.blocks.items():
            compared = []
            for expression in ir.statement_expressions(block.end) if block.end is not None else ():
                for node in ir.walk(expression):
                    if isinstance(node, ir.Op) and len(node.args) == 2 and \
                            any(self.cache_read(arg) is not None or isinstance(arg, ir.Reg) for arg in node.args):
                        compared.append(tuple(node.args))
            if not compared:
                continue
            for statement in self.first_statements(function, label, sources):
                self.marks.setdefault(id(statement), []).extend(compared)
        self.find_nulls(function, sources)

    @staticmethod
    def first_statements(function, label, sources):
        """The first statement of each way out of block 'label'; where a way goes through blocks with no
        statement of their own (more tests: "if (handle == 0 || handle & 0xFF000000)"), of each block those
        lead to that is reached no other way."""
        found, through, pending = [], {label}, []
        for successor in function.blocks[label].successors():
            statements = function.blocks[successor].statements
            if statements:
                found.append(statements[0])
            elif sources[successor] <= through:
                through.add(successor)
                pending.append(successor)
        reached = []
        while pending:
            for successor in function.blocks[pending.pop()].successors():
                if function.blocks[successor].statements:
                    reached.append(successor)
                elif successor not in through and sources[successor] <= through:
                    through.add(successor)
                    pending.append(successor)
        return found + [function.blocks[successor].statements[0] for successor in dict.fromkeys(reached)
                        if sources[successor] <= through]

    def find_nulls(self, function, sources):
        """The block a resolve goes to for no handle, reached only by its tests of the handle (bits out of
        range, and compared with 0, which the compiler may hold in a register): each "register = 0" in it is
        the null object."""
        for block in function.blocks.values():
            tested = self.range_test(block.end)
            if tested is None:
                continue
            handle, target = tested
            zeros = []          # what the other ways in compare the handle with: 0, or a register that holds it
            for label in sources.get(target, ()):
                end = function.blocks[label].end
                if self.range_test(end) == tested:
                    continue
                zero = self.zero_test(end, handle, target)
                if zero is None:
                    break
                zeros.append(zero)
            else:
                statements = function.blocks[target].statements
                if statements:
                    self.null_ways[id(statements[0])] = handle
                    self.nulls.update(id(statement) for statement in statements
                                      if isinstance(statement, ir.SetReg)
                                      and (number(statement.value) == 0 or statement.value in zeros))

    @staticmethod
    def range_test(end):
        """(the handle, the way out for one out of range) of "if (handle & 0xFF000000)"; else None."""
        if not isinstance(end, ir.Branch):
            return None
        test = end.condition
        if not (isinstance(test, ir.Op) and test.name in ("ne", "eq") and number(test.args[1]) == 0):
            return None
        mask = test.args[0]
        if not (isinstance(mask, ir.Op) and mask.name == "and" and number(mask.args[1]) == OUT_OF_RANGE):
            return None
        return mask.args[0], end.target if test.name == "ne" else end.otherwise

    @staticmethod
    def zero_test(end, handle, target):
        """What "if (handle == that)" compares 'handle' with, where its way for equal is 'target'; else None."""
        if not isinstance(end, ir.Branch):
            return None
        test = end.condition
        if not (isinstance(test, ir.Op) and test.name in ("ne", "eq") and test.args[0] == handle
                and (number(test.args[1]) == 0 or isinstance(test.args[1], ir.Reg))):
            return None
        return test.args[1] if (end.target if test.name == "eq" else end.otherwise) == target else None

    def cache_read(self, node):
        """The cache (its place in self.caches) whose handle 'node' reads; None."""
        if isinstance(node, ir.Load) and node.bits == 32 and isinstance(node.address, ir.Const):
            for place, cache in enumerate(self.caches):
                if node.address.value == cache[0]:
                    return place
        return None

    def cached_in(self, node, state):
        """The cache whose handle 'node' is, read or in a register that was set to it; None."""
        if isinstance(node, ir.Reg):
            kind = state.get(("lastreg", node.index))
            return kind[1] if kind is not None else None
        return self.cache_read(node)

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
        if base is not None and base == self.cache_handle:
            return held(state, CACHED)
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

    def resolving(self, node, state, zeros=None):
        """What 'node' computes of a typed handle being resolved inline: ("low", STRUCT, k), k times its
        index (handle & 0xFFFF); ("high", STRUCT, k), k times its type (handle >> 16); ("class", STRUCT),
        ("table", STRUCT) its class's instances, ("record", STRUCT) its record there; ("object", STRUCT),
        the word read at that record; else None."""
        key = value_key(node)
        if key is not None:
            kind = state.get(key)
            return kind[1:] if kind is not None else None
        if isinstance(node, ir.Load):
            return self.resolving_load(node, state, zeros)
        if not isinstance(node, ir.Op) or not node.args:
            return None
        name, args = node.name, node.args
        if name in ("zext", "sext", "fits", "trunc"):
            if name == "trunc" and node.bits == 16:
                struct = self.handle_of(args[0], state, zeros)
                if struct is not None:
                    return "low", struct, 1
            return self.resolving(args[0], state, zeros)
        if len(args) != 2:
            return None
        other = number(args[1])
        if name == "and" and other == 0xFFFF:
            struct = self.handle_of(args[0], state, zeros)
            return ("low", struct, 1) if struct is not None else self.resolving(args[0], state, zeros)
        if name in ("shr", "sar") and other == 16:
            struct = self.handle_of(args[0], state, zeros)
            return ("high", struct, 1) if struct is not None else None
        if name in ("mul", "shl"):
            found = self.resolving(args[0], state, zeros)
            by = other
            if found is None and name == "mul":
                found, by = self.resolving(args[1], state, zeros), number(args[0])
            if found is None or by is None or found[0] not in ("low", "high"):
                return None
            return found[0], found[1], found[2] * by if name == "mul" else found[2] << by
        if name in ("add", "sub"):
            return self.summed(name, *(self.resolving(arg, state, zeros) for arg in args))
        return None

    @staticmethod
    def summed(name, one, two):
        """resolving() of a sum or difference of two of its values: the index or type times more, or the
        record (the table and INSTANCE times the index)."""
        if one is None or two is None or one[1] != two[1]:
            return None
        if one[0] == two[0] and one[0] in ("low", "high"):
            return one[0], one[1], one[2] + (two[2] if name == "add" else -two[2])
        pair = {one[0]: one, two[0]: two}
        if name == "add" and set(pair) == {"low", "table"} and pair["low"][2] == INSTANCE:
            return "record", one[1]
        return None

    def resolving_load(self, node, state, zeros):
        """resolving() of a read: the type or index of a typed handle read in halves, the class by the type,
        its table, the object at the record."""
        if node.bits == 16:
            # the handle's two halves where it lies: its index, and its type two bytes on
            struct = self.handle_of(ir.Load(node.address, 32), state, zeros)
            if struct is not None:
                return "low", struct, 1
            before = two_before(node.address)
            struct = self.handle_of(ir.Load(before, 32), state, zeros) if before is not None else None
            return ("high", struct, 1) if struct is not None else None
        if node.bits != 32:
            return None
        address = node.address
        if not (isinstance(address, ir.Op) and address.name == "add" and len(address.args) == 2):
            found = self.resolving(address, state, zeros)
            return ("object", found[1]) if found is not None and found[0] == "record" else None
        parts = [self.resolving(arg, state, zeros) for arg in address.args]
        found = self.summed("add", *parts)
        if found is not None:
            return ("object", found[1]) if found[0] == "record" else None
        for part, other in zip(parts, address.args[::-1]):
            by = number(other)
            if part is None or by is None:
                continue
            if by == self.class_by_type and part[0] == "high" and part[2] == 4:
                return "class", part[1]
            if by == CLASS_TABLE and part[0] == "class":
                return "table", part[1]
        return None

    def before(self, statement, state, zeros):
        """Before the typing steps over 'statement': the comparison's mark taken in, and what the
        statement's value is as a handle (worked out on the state before it). Puts what
        GameObjectLastObject points at into the typing's targets for the step; after() takes it out."""
        self.take_marks(statement, state, zeros)
        value, resolved, cache = None, None, None
        key = written_key(statement)
        if key is not None and (not isinstance(statement, ir.SetStack) or statement.bits == 32):
            value = self.handle_of(statement.value, state, zeros)
            resolved = self.resolving(statement.value, state, zeros)
            if isinstance(statement, ir.SetReg):
                cache = self.cached_in(statement.value, state)
        if isinstance(statement, ir.Store) and statement.bits == 32 and isinstance(statement.address, ir.Const):
            if statement.address.value == self.cache_handle:
                value = self.handle_of(statement.value, state, zeros)
            elif statement.address.value == self.cache_object:
                resolved = self.resolving(statement.value, state, zeros)
        handed = None
        if isinstance(statement, ir.Call) and statement.slot is None:
            targets = set(self.flow.call_targets(statement))
            if targets and targets <= self.resolve:
                handed = held(state, ("handle", ARG0)) or False
        handle = self.null_ways.get(id(statement))
        if handle is not None:
            struct = self.handle_of(handle, state, zeros)
            if struct is not None:
                state[NO_HANDLE] = ("@", struct)
            else:
                state.pop(NO_HANDLE, None)
        null = held(state, NO_HANDLE) if id(statement) in self.nulls else None
        self.show_last(state)
        return value, resolved, cache, null, handed

    def take_marks(self, statement, state, zeros):
        compared = self.marks.get(id(statement))
        if not compared:
            return
        for place, (_, _, key) in enumerate(self.caches):
            structs = set()
            for one, other in compared:
                for handle, last in ((one, other), (other, one)):
                    if self.cached_in(last, state) == place and self.cached_in(handle, state) != place:
                        structs.add(self.handle_of(handle, state, zeros))
            if key == CACHED and structs and (len(structs) > 1 or None in structs):
                # compared with a handle of no structure: what the cache holds now may be its object
                state.pop(key, None)
                continue
            structs.discard(None)
            if len(structs) == 1:
                state[key] = ("@", structs.pop())

    def show_last(self, state):
        for _, held_object, key in self.caches:
            if held_object is not None and key in state:
                pointers.TARGETS[("global", held_object)] = (state[key][1], 32)

    def hide_last(self):
        for _, held_object, _ in self.caches:
            if held_object is not None:
                pointers.TARGETS.pop(("global", held_object), None)

    def after(self, statement, state, worked_out):
        """After the typing's step: the handle the statement wrote, the object GameObjectFromHandle hands
        back, the result a ret line types; a register a call writes holds no handle after it."""
        self.hide_last()
        value, resolved, cache, null, handed = worked_out
        key = written_key(statement)
        if isinstance(statement, ir.SetReg):
            state.pop(("lastreg", statement.index), None)
            if cache is not None:
                state[("lastreg", statement.index)] = ("=", cache)     # a register set to a cache's handle
        if key is not None:
            whole = not isinstance(statement, ir.SetStack) or statement.bits == 32
            if value is not None and whole and (cache is None or self.caches[cache][2] == CACHED):
                state[key] = ("@", value)
            else:
                state.pop(key, None)
            halfway = ("vc",) + key[1:]
            if resolved is not None and whole and resolved[0] != "object":
                state[halfway] = ("v",) + resolved
            else:
                state.pop(halfway, None)
            struct = resolved[1] if resolved is not None and resolved[0] == "object" else null
            if struct is not None and whole:
                # the object looked up (or none): a pointer to its structure
                place = key[1] if isinstance(statement, ir.SetReg) else key[1:]
                state[place] = (struct, 0)
            return
        if isinstance(statement, ir.Store):
            if statement.bits == 32 and isinstance(statement.address, ir.Const):
                if statement.address.value == self.cache_handle:
                    if value is not None:
                        state[CACHED] = ("@", value)
                    else:
                        state.pop(CACHED, None)
                elif statement.address.value == self.cache_object and resolved is not None \
                        and resolved[0] == "object":
                    state[CACHED] = ("@", resolved[1])
            return
        if not isinstance(statement, (ir.Call, ir.Effect)):
            return
        for variable in self.flow.statement_writes(statement):
            if variable[0] == "r":
                state.pop(("handle", variable[1]), None)
                state.pop(("lastreg", variable[1]), None)
                state.pop(("vc", variable[1]), None)
        if not isinstance(statement, ir.Call):
            return
        state.pop(LAST, None)
        state.pop(CACHED, None)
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
