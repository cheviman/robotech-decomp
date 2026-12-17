"""
Name:        typed_locals.py
Description: what the typing knows of a function's locals beyond its parameters: the structure a local line
             says, an element of a typed table by its number, a pointer kept in a stack slot
Version:     0.1.0
Created:     17-12-2026
Modified:    17-12-2026
Author:      Sebastian Toyos

The typing (NamedTyping in tools/decompile.py, over tools/core/decompiler/pointers.py) knows a pointer to a
structure where a parameter is one (param ... STRUCT), where it is read from a field that points at one, and
what typed_values.py adds (handles, ret lines). A local that holds an address worked out in the function is
typed by none of those, and every access through it is written MEM32(p + n). This adds, in the same typing:

- **A local line's STRUCT.** `local FUNCTION WHERE REG NAME STRUCT` (or @STRUCT, a handle of one): what the
  instruction at WHERE writes in REG points at a STRUCT; at "entry", what REG holds as the function starts.
  The core reads the same word in its games (tools/core/decompile.py, site_hints): the typing's own site
  hints take it, and a call's result named so keeps it after the call (the x86 typing forgets what a call
  writes, Typing.step).
- **An element of a typed table by its number.** `base + index * size [+ n]` where base is a typed record's
  array of records of that size (`field OWNER OFFSET NAME INNER[N]`), a table of them in place (`var NAME
  INNER[N]`, or a record of one in place, by its address), or a pointer to a record of the same size (records
  one after another): a pointer to one INNER, n bytes into it. EntityDeathRecord's stages, which the Startups
  fill through `death_stage = stage_count * 12 + EntityDeathRecord_stages_VA(...)`, are EntityDeathStages.
- **A typed pointer kept in a stack slot.** An access at the slot plus a displacement (a parameter kept in
  its slot over a call: entry_2 = entry, then MEM32(entry_2 + 0x18u)) is the field there: the core's
  access() takes "pointer + n" only through a register or a temporary.
- **A pointer that walks a table.** A pointer to an element moved by a constant past its record (slot += 12)
  points at another element: the core's kind_of keeps a pointer only inside its record.
- **A pointer into a record in place.** The core's pointers.NESTED, which the x86 build left empty: a pointer
  into a field that is a record of another structure (field ... INNER, INNER[N]) points at that record.

All of it stays in the function, as the typing's other kinds.
"""
import bisect
import re

from decompiler import pointers
from v60 import ir

from x86.profile import NAMES

REGISTERS = {name: index for index, name in NAMES.items()}


def gather(node):
    """(the terms, the constant) of an address "term + term ... [+ constant]" (32-bit adds, constants taken
    away); the constant from -2^31 up."""
    terms, constant = [], [0]

    def walk(node, sign):
        if isinstance(node, ir.Const):
            constant[0] += sign * node.value
        elif isinstance(node, ir.Op) and node.name == "add" and node.bits == 32:
            walk(node.args[0], sign)
            walk(node.args[1], sign)
        elif isinstance(node, ir.Op) and node.name == "sub" and node.bits == 32 and isinstance(node.args[1], ir.Const):
            walk(node.args[0], sign)
            constant[0] -= sign * node.args[1].value
        else:
            terms.append((node, sign))
    walk(node, 1)
    return terms, ((constant[0] & 0xFFFFFFFF) ^ 0x80000000) - 0x80000000


def scale(node):
    """(what is counted, the bytes one of it counts) of i * k, i << n, (i * k) * m...; (node, 1) for a term
    not scaled."""
    factor = 1
    while isinstance(node, ir.Op) and node.name in ("mul", "shl") and len(node.args) == 2 \
            and isinstance(node.args[1], ir.Const):
        factor *= node.args[1].value if node.name == "mul" else 1 << node.args[1].value
        node = node.args[0]
    return node, factor & 0xFFFFFFFF


class Locals:
    """symbols.txt's local lines with a STRUCT and the element rule, as NamedTyping reads them (typing.locals)."""

    def __init__(self, sym, names, built, found):
        declared = {name: st["size"] for name, st in sym["structs"].items() if st.get("size")}
        by_name = {name: entry for entry, name in names.items() if entry in built}
        self.refused = []           # (the line's words, why)
        self.hints = {}             # entry -> {register: kind}, the "entry" lines'
        self.sites = {}             # (address, register) -> kind (STRUCT, 0)
        self.handle_sites = {}      # (address, register) -> STRUCT: what is written there is a handle of one
        self.lines = {}             # (address, register) -> the line's words, to tell the ones no statement wrote
        self.seen = set()
        for (function, where, register), (struct, handle) in sorted(sym.get("local_structs", {}).items(),
                                                                    key=lambda item: str(item[0])):
            words = (function, where if where == "entry" else "%08X" % where, register, ("@" if handle else "") + struct)
            entry, index = by_name.get(function), REGISTERS.get(register)
            if struct not in declared:
                self.refused.append((words, "no struct line for %s" % struct))
            elif entry is None:
                self.refused.append((words, "not decompiled" if function in sym["func"].values()
                                     else "no function of symbols.txt"))
            elif index is None:
                self.refused.append((words, "%s is no register the typing follows" % register))
            elif where == "entry":
                if ("r", index) not in found[entry].params:
                    self.refused.append((words, "its signature does not take %s" % register))
                else:
                    self.hints.setdefault(entry, {})[("handle", index) if handle else index] = \
                        ("@", struct) if handle else (struct, 0)
            else:
                (self.handle_sites if handle else self.sites)[(where, index)] = struct if handle else (struct, 0)
                self.lines[(where, index)] = words
        # the records in place in each structure, its base's and theirs included: {struct: [(start, INNER, size,
        # count or -1)]}, and the variables that are records in place: sorted [(address, end, struct)]
        self.declared = declared
        self.arrays = {}
        for name in declared:
            found_ = []
            self.walk(sym, name, 0, found_, set(), 0)
            self.arrays[name] = sorted(found_)
        self.places = []
        for address, var in sym["vars"].items():
            struct = var.get("struct")
            if struct in declared:
                count = var["type"].partition("[")[2].rstrip("]")
                many = int(count) if count.isdigit() else 1
                self.places.append((address, address + declared[struct] * many, struct))
        self.places.sort()
        self.starts = [place[0] for place in self.places]
        # the structures records of which lie one after another in a table: an array field's, a table's
        self.runs = {inner for found_ in self.arrays.values() for _start, inner, _size, many in found_ if many != 1}
        self.runs |= {var["struct"] for var in sym["vars"].values()
                      if var.get("struct") in declared and "[" in var["type"]}
        self.slot_hits = 0          # accesses at a typed stack slot plus a displacement (note), over the record pass
        self.typed = set()          # ids of the statements whose value the element rule typed (the build's line)

    def walk(self, sym, name, start, found, seen, depth):
        """The arrays of records in place in 'name' (at 'start' in its owner) into 'found'."""
        at = name
        while at in sym["structs"] and at not in seen and depth < 8:
            seen = seen | {at}
            for field in sym["structs"][at]["fields"]:
                inner = field.get("embed")
                if inner is None or inner not in self.declared:
                    continue
                count = field["type"].partition("[")[2].rstrip("]")
                many = int(count) if count.isdigit() else -1 if "[" in field["type"] else 1
                size = self.declared[inner]
                found.append((start + field["offset"], inner, size, many))
                for number in range(max(many, 1)):
                    self.walk(sym, inner, start + field["offset"] + number * size, found, seen, depth + 1)
            at = sym["structs"][at].get("base")

    def nested(self):
        """{struct: [(start, size, INNER)]} for the core's pointers.NESTED: a pointer into a record of another
        structure in place in one (field ... INNER, each record of INNER[N]) points at that record."""
        found = {}
        for name, arrays in self.arrays.items():
            for start, inner, size, many in arrays:
                for number in range(many if many > 0 else 0):
                    found.setdefault(name, []).append((start + number * size, size, inner))
        return found

    def with_hints(self, hints):
        """The typing's hints with the entry lines' added."""
        out = {entry: dict(kinds) for entry, kinds in hints.items()}
        for entry, kinds in self.hints.items():
            out.setdefault(entry, {}).update(kinds)
        return out

    def unseen(self):
        """The local lines with a STRUCT whose address and register no statement of the typing wrote."""
        return [(self.lines[key], "no statement at %08X writes %s" % (key[0], NAMES[key[1]]))
                for key in sorted(self.lines) if key not in self.seen]

    # ---- the element rule ----

    def in_record(self, struct, offset, size):
        """The kind of a pointer 'offset' bytes into a record of 'struct' moved by a number of records 'size'
        bytes long: an element of an array of records in place there, or a record of 'struct' itself where
        it is that long; None else."""
        best = None
        for start, inner, one, many in self.arrays.get(struct, ()):
            if one == size and start <= offset and (many < 0 or offset < start + many * one):
                best = inner, (offset - start) % one     # (the innermost: the last one found that holds it)
        if best is not None:
            return best
        if self.declared.get(struct) == size and 0 <= offset < size:
            return struct, offset
        return None

    def at_address(self, address):
        """(struct, offset into a record of it) of a variable that is records in place, at 'address'; None."""
        at = bisect.bisect_right(self.starts, address) - 1
        if at < 0 or not self.places[at][0] <= address < self.places[at][1]:
            return None
        start, _end, struct = self.places[at]
        return struct, (address - start) % self.declared[struct]

    def element(self, value, state, zeros):
        """The kind of the address 'value' where it is an element of a typed table by its number, or None."""
        if not isinstance(value, ir.Op) or value.bits != 32 or value.name not in ("add", "sub"):
            return None
        terms, constant = gather(value)
        if any(sign < 0 for _, sign in terms):
            return None
        terms = [term for term, _ in terms]
        if len(terms) == 1:
            index, size = scale(terms[0])
            place = self.at_address(constant & 0xFFFFFFFF) if size > 1 else None
            return self.in_record(place[0], place[1], size) if place is not None else None
        if len(terms) != 2:
            return None
        found = []
        for base, other in (terms, terms[::-1]):
            kind = pointers.kind_of(base, state, zeros)
            index, size = scale(other)
            if kind is not None and kind[0] in self.declared and size > 1:
                element = self.in_record(kind[0], kind[1] + constant, size)
                if element is not None:
                    found.append(element)
        return found[0] if len(found) == 1 else None

    def walked(self, value, state, zeros):
        """The kind of 'value' where it is a pointer to an element of a table (a structure records of which lie
        one after another in some table, self.runs) moved by a constant past its record: into another one of
        them (a pointer that walks the table: slot += 12). The core's kind_of leaves the record's bytes alone."""
        if not isinstance(value, ir.Op) or value.bits != 32 or value.name not in ("add", "sub"):
            return None
        terms, constant = gather(value)
        if len(terms) != 1 or terms[0][1] < 0:
            return None
        kind = pointers.kind_of(terms[0][0], state, zeros)
        if kind is None or kind[0] not in self.runs:
            return None
        return kind[0], (kind[1] + constant) % self.declared[kind[0]]

    # ---- in the typing's step ----

    def before(self, statement, state, zeros):
        """Before the typing's step of 'statement': what to put in the state after it (after()), from the state
        before it, where the value is read: (the state's key, its kind) of a value the element rule or the walk
        types."""
        if isinstance(statement, ir.SetReg):
            key = statement.index
        elif isinstance(statement, ir.SetTemp):
            key = ("temp", statement.temp.name)
        elif isinstance(statement, ir.SetStack) and statement.bits == 32:
            key = ("stack", statement.offset)
        else:
            return None
        kind = self.element(statement.value, state, zeros)
        if kind is None:
            kind = self.walked(statement.value, state, zeros)
        return (key, kind) if kind is not None else None

    def after(self, statement, state, zeros, pending):
        """After the typing's step of 'statement' (Typing.step and NamedTyping's): the site's STRUCT, and what
        before() found ('pending')."""
        origin = getattr(statement, "origin", None)
        if isinstance(statement, (ir.Call, ir.Effect)):
            # (what a local line says a call hands back: the x86 typing forgets what a call writes, Typing.step)
            written = [variable[1] for variable in statement_writes(self, statement) if variable[0] == "r"]
            for register in written:
                hinted = self.sites.get((origin, register))
                if hinted is not None:
                    self.seen.add((origin, register))
                    state[register] = hinted
                handle = self.handle_sites.get((origin, register))
                if handle is not None:
                    self.seen.add((origin, register))
                    state[("handle", register)] = ("@", handle)
                    state.pop(register, None)
            return
        if isinstance(statement, ir.SetReg):
            index = statement.index
            if (origin, index) in self.sites:
                self.seen.add((origin, index))      # (the core's site hints put it there)
                return
            handle = self.handle_sites.get((origin, index))
            if handle is not None:
                self.seen.add((origin, index))
                state[("handle", index)] = ("@", handle)
                state.pop(index, None)
                return
        if pending is None:
            return
        key, kind = pending
        old = state.get(key)
        if old is not None and old[0] in self.declared:
            return
        state[key] = kind
        self.typed.add(id(statement))

    def note(self, statement, state, record):
        """After the typing's note of 'statement': the accesses at a stack slot plus a displacement, where the
        slot holds a pointer to a structure (a parameter kept in its slot over a call: entry_2 = entry, then
        MEM32(entry_2 + 0x18u)), which the core's access() takes only through a register or a temporary."""
        found, accesses = record
        places = [(id(statement), statement.address, statement.bits)] if isinstance(statement, ir.Store) else []
        places += [(id(node), node.address, node.bits) for expression in ir.statement_expressions(statement)
                   for node in ir.walk(expression) if isinstance(node, ir.Load)]
        for key, address, bits in places:
            if key in found:
                continue
            base, displacement = address, 0
            if isinstance(address, ir.Op) and address.name in ("add", "sub") and len(address.args) == 2 \
                    and isinstance(address.args[1], ir.Const):
                base = address.args[0]
                displacement = address.args[1].value if address.name == "add" else -address.args[1].value
            if not isinstance(base, ir.Stack) or base.bits != 32:
                continue
            kind = state.get(("stack", base.offset))
            if kind is None or kind[0] not in self.declared:
                continue
            offset = pointers.signed(kind[1] + displacement)
            if not 0 <= offset < self.declared[kind[0]]:
                continue
            hit = pointers.in_field_array(kind[0], offset, base, kind[1], pointers.family_of(kind))
            accesses.append((hit[0], hit[1], bits))
            found.touched.append((hit[0], hit[1], bits, hit[4]))
            found[key] = hit
            self.slot_hits += 1

    flow = None


def statement_writes(locals_, statement):
    return locals_.flow.statement_writes(statement) if locals_.flow is not None else ()


def numbered_elsewhere(name, local_lines):
    """Whether 'name' (direction_2) is a number on a name another function's local line gives (direction):
    there the C numbers its own, which a name kept as it is would leave numbered."""
    found = re.fullmatch(r"(\w+)_\d+", name)
    if found is None:
        return False
    owners = OWNERS.get(id(local_lines))
    if owners is None:
        owners = OWNERS[id(local_lines)] = {}
        for (function, where, register), given in local_lines.items():
            owners.setdefault(given, set()).add(function)
    return bool(owners.get(found.group(1), set()) - owners.get(name, set()))


OWNERS = {}     # id of the local lines -> {name: the functions whose lines give it}

# ---- a byte or a half of an integer field (the x86 writer's) ----

def narrow_place(guest, struct, record, inner, bits, integer_types, depth=0):
    """(the C of the whole field, the bits its value is shifted by, the field's width) of the memory 'bits' wide
    'inner' bytes into the record of 'struct' at the C 'record' where it lies inside a wider integer field
    (the guest is little-endian: the bytes of a word are its value's, the low one first); None else."""
    found = guest.inside(struct, inner)
    if found is None:
        return None
    struct, offset, name, kind, count, within = found
    if guest.embeds(kind):
        if depth >= 8:
            return None
        number, rest = divmod(within, guest.unit(kind))
        return narrow_place(guest, kind, guest.embedded(struct, name, record, count, number), rest, bits,
                            integer_types, depth + 1)
    integer = integer_types.get(kind)
    if integer is None or integer[0] <= bits:
        return None
    one = integer[0] // 8
    element, byte = divmod(within, one)
    if byte + bits // 8 > one:
        return None
    return f"{struct}_{name}({record})" + ("" if count is None else f"[{element}]"), byte * 8, integer[0]


def narrow_read(guest, struct, record, inner, bits, integer_types):
    """(C text, signed) of a read 'bits' wide inside a wider integer field, by the field's value:
    ((uint8_t)Trigger_state(p)) for its low byte, ((uint8_t)(Trigger_state(p) >> 8)) for the next; None where
    the read is not inside one such field."""
    found = narrow_place(guest, struct, record, inner, bits, integer_types)
    if found is None:
        return None
    whole, shift, _ = found
    return (f"((uint{bits}_t)({whole} >> {shift}))" if shift else f"((uint{bits}_t){whole})"), False


def narrow_store(guest, struct, record, inner, statement, integer_types):
    """'FIELD op= constant;' for a store 'bits' wide inside a wider integer field of the byte or half it reads
    there, and'ed, or'ed or xor'ed with a constant (MEM8(Trigger_state_VA(p)) = MEM8(...) | 2u is
    Trigger_state(p) |= 2u: the field's other bytes are written as they are); None for any other store."""
    value, bits = statement.value, statement.bits
    if not (isinstance(value, ir.Op) and value.name in ("and", "or", "xor") and value.bits == bits
            and len(value.args) == 2):
        return None
    left, right = value.args
    if isinstance(left, ir.Const):
        left, right = right, left
    if not (isinstance(right, ir.Const) and isinstance(left, ir.Load) and left.bits == bits
            and left.address == statement.address):
        return None
    found = narrow_place(guest, struct, record, inner, bits, integer_types)
    if found is None:
        return None
    whole, shift, width = found
    mask = (1 << bits) - 1
    constant = (right.value & mask) << shift
    if value.name == "and":
        constant = ((1 << width) - 1) & ~(((~right.value) & mask) << shift)
    symbol = {"and": "&=", "or": "|=", "xor": "^="}[value.name]
    return f"{whole} {symbol} 0x{constant:X}u;"


def record_field_name(worked, root, items):
    """The name of a web whose every value is the address of a field of a record that is a record of another
    structure in place, or an array of them (triangle + 0x64, CollisionTriangle.edges): the field's, as
    worked_out.field_address_name gives it. The writer asks it before it names a pointer by its structure:
    pointers.NESTED (decompile.py) types such a value as a pointer to the inner record, which would name it
    vector3; the field says more. None for any other web."""
    from x86.worked_out import stripped
    guest = worked.writer.emitter.guest
    names = set()
    for _, value in worked.made_values(items) or ():
        if not (isinstance(value, ir.Op) and value.name == "add" and len(value.args) == 2
                and isinstance(value.args[1], ir.Const)):
            return None
        base = stripped(value.args[0])
        roots = {worked.variables.webs.find(item) for item in worked.variables.uses.get(id(base), ())} \
            if isinstance(base, ir.Reg) else set()
        if len(roots) != 1 or root in roots:
            return None
        struct = worked.base_struct(roots.pop())
        found = guest.inside(struct, value.args[1].value) if struct is not None else None
        if found is None or found[5] or not guest.embeds(found[3]):
            return None
        names.add(found[2])
    return worked.local(names.pop()) if len(names) == 1 else None
