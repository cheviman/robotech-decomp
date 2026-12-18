"""
    Name:        limits.py
    Description: the engine's and the game's fixed limits a setting can raise: reads symbols/limits.txt
                 for tools/symbols.py header and tools/decompile.py
    Version:     0.1.0
    Created:     17-12-2026
    Modified:    17-12-2026
    Author:      Sebastian Toyos

symbols/limits.txt says, for each limit, its name, the original's count, which of the game's variables
make its room (and move to a bigger home when the count is raised) and where in the decompiled C the
count is written as a number. Its header has the format. Three tools read it:
  - tools/symbols.py header writes symbols.h's part: LIMIT_NAME, the count (port_limit_value[], the
    original's unless ROBOTECH_LIMIT_NAME is set), and for each variable with a home its NAME_VA from
    port_home_va[], the original's address unless the count is raised;
  - tools/decompile.py writes each 'use' into the function's C as it writes src/decompiled/;
  - src/port_limits.c (by hand) reads the settings and gives the homes their place.

With every setting unset the counts and the addresses are the original's: the C does what the game's
code does, reading two numbers from memory instead of two constants.

    py -3 tools/limits.py            # the limits, their homes and their uses, and checks that each
                                     # use is in src/decompiled/ as many times as it says
"""
import glob
import os
import re
import shlex
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
LIMITS = os.path.join(REPO, "symbols", "limits.txt")
DECOMPILED = os.path.join(REPO, "src", "decompiled")
NAME_RE = re.compile(r"[A-Z][A-Z0-9_]*$")


class LimitsError(Exception):
    pass


def load(path=LIMITS):
    """{'limits': {NAME: {'default', 'note', 'index'}}, 'homes': {VAR: {'limit', 'per', 'tail', 'index',
    'note'}}, 'uses': {FUNCTION: [(LIMIT, text, c, count)]}} from symbols/limits.txt; empty when there is
    none."""
    found = {"limits": {}, "homes": {}, "uses": {}}
    if not os.path.exists(path):
        return found
    for number, raw in enumerate(open(path, encoding="utf-8"), 1):
        line = raw.split(" #", 1)[0].strip() if not raw.lstrip().startswith("#") else ""
        note = raw.split(" #", 1)[1].strip() if " #" in raw and not raw.lstrip().startswith("#") else ""
        if not line:
            continue
        try:
            words = shlex.split(line, posix=True)
        except ValueError as problem:
            raise LimitsError("%s:%d: %s" % (path, number, problem))
        kind = words[0]
        where = "%s:%d" % (os.path.relpath(path, REPO), number)
        if kind == "limit" and len(words) in (3, 4):
            name, default = words[1], int(words[2], 0)
            most = int(words[3], 0) if len(words) > 3 else 0
            if not NAME_RE.match(name) or name in found["limits"]:
                raise LimitsError("%s: limit %s: a new name in capitals" % (where, name))
            if most and most < default:
                raise LimitsError("%s: limit %s: its most is below its count" % (where, name))
            found["limits"][name] = {"default": default, "most": most, "note": note, "index": len(found["limits"])}
        elif kind == "home" and len(words) in (3, 4, 5):
            var, limit = words[1], words[2]
            per = int(words[3], 0) if len(words) > 3 else 1
            tail = int(words[4], 0) if len(words) > 4 else 0
            if limit not in found["limits"] or var in found["homes"]:
                raise LimitsError("%s: home %s: of no limit above, or twice" % (where, var))
            found["homes"][var] = {"limit": limit, "per": per, "tail": tail, "note": note,
                                   "index": len(found["homes"])}
        elif kind == "use" and len(words) in (5, 6):
            function, limit, text, c = words[1:5]
            count = int(words[5], 0) if len(words) > 5 else 1
            # (its C says the count, or reaches a variable with the limit's home by its name)
            homed = [var for var, home in found["homes"].items() if home["limit"] == limit]
            if limit not in found["limits"] or not ("LIMIT_" + limit in c or any(var in c for var in homed)):
                raise LimitsError("%s: use in %s: of no limit above, or its C has neither LIMIT_%s nor %s"
                                  % (where, function, limit, " nor ".join(homed) or "a variable of its home"))
            found["uses"].setdefault(function, []).append((limit, text, c, count))
        else:
            raise LimitsError("%s: not a limit, home or use line: %s" % (where, line))
    return found


def apply(function, text, limits=None):
    """The C of 'function' with its uses written in, each of its texts found as many times as the use says
    (LimitsError when not: the decompiled C has changed under it, and the use has to be looked at again)."""
    limits = limits if limits is not None else load()
    for limit, old, new, count in limits["uses"].get(function, ()):
        found = text.count(old)
        if found != count:
            raise LimitsError("%s: '%s' (LIMIT_%s) %d times in its C, not %d" % (function, old, limit, found, count))
        text = text.replace(old, new)
    return text


def header_lines(limits, homed):
    """symbols.h's part: the counts and the homes' addresses, as variables every file may define (the
    linker keeps one), with the original's values, and what src/port_limits.c needs to place the homes;
    'homed' {VAR: (its address, a record's bytes, its records)} for each variable with a home (LimitsError
    when its records are not the limit's count times the home's)."""
    if not limits["limits"]:
        return []
    out = ["/* The fixed limits a setting can raise (symbols/limits.txt, tools/limits.py): LIMIT_NAME is the count,",
           "   the original's unless ROBOTECH_LIMIT_NAME is set (src/port_limits.c reads it at the start), and a",
           "   variable with a home has its NAME_VA here, the original's address unless its count is raised. */",
           "#if defined(_MSC_VER)",
           "#define PORT_LIMITS_SHARED __declspec(selectany)",
           "#else",
           "#define PORT_LIMITS_SHARED __attribute__((weak))",
           "#endif",
           "enum port_limit {"]
    for name, limit in sorted(limits["limits"].items(), key=lambda item: item[1]["index"]):
        out.append("    PORT_LIMIT_%s,%s" % (name, ("   /* %s */" % limit["note"]) if limit["note"] else ""))
    out += ["    PORT_LIMIT_COUNT", "};",
            "PORT_LIMITS_SHARED uint32_t port_limit_value[PORT_LIMIT_COUNT] = {"
            + ", ".join("%du" % limit["default"] for limit in
                        sorted(limits["limits"].values(), key=lambda limit: limit["index"])) + "};",
            "PORT_LIMITS_SHARED const uint32_t port_limit_original[PORT_LIMIT_COUNT] = {"
            + ", ".join("%du" % limit["default"] for limit in
                        sorted(limits["limits"].values(), key=lambda limit: limit["index"])) + "};"]
    out.append("/* the most each may be set to, what the game can hold whatever the setting (0: no such bound) */")
    out.append("PORT_LIMITS_SHARED const uint32_t port_limit_most[PORT_LIMIT_COUNT] = {"
               + ", ".join("%du" % limit["most"] for limit in
                           sorted(limits["limits"].values(), key=lambda limit: limit["index"])) + "};")
    for name in sorted(limits["limits"], key=lambda name: limits["limits"][name]["index"]):
        out.append("#define LIMIT_%s (port_limit_value[PORT_LIMIT_%s])" % (name, name))
    if limits["homes"]:
        homes = sorted(limits["homes"].items(), key=lambda item: item[1]["index"])
        out.append("enum port_home {")
        for var, home in homes:
            out.append("    PORT_HOME_%s,   /* LIMIT_%s x %d records%s */" % (
                var, home["limit"], home["per"], (" and %d bytes after them" % home["tail"]) if home["tail"] else ""))
        for var, home in homes:
            records = limits["limits"][home["limit"]]["default"] * home["per"]
            if var not in homed or homed[var][2] != records:
                raise LimitsError("home %s: symbols.txt has %s records, not LIMIT_%s's %d x %d" % (
                    var, homed[var][2] if var in homed else "no", home["limit"],
                    limits["limits"][home["limit"]]["default"], home["per"]))
        out += ["    PORT_HOME_COUNT", "};",
                "PORT_LIMITS_SHARED uint32_t port_home_va[PORT_HOME_COUNT] = {"
                + ", ".join("0x%08Xu" % homed[var][0] for var, _ in homes) + "};",
                "/* where each home is taken from and how big it is: its limit, the original's address, the bytes",
                "   of the records each one of the limit's count has, and the bytes after the records that go",
                "   with them (a pool's cursor and count) */",
                "typedef struct PortHomePlace { uint32_t limit, original_va, unit, tail; } PortHomePlace;",
                "PORT_LIMITS_SHARED const PortHomePlace port_home_place[PORT_HOME_COUNT] = {"]
        out += ["    {PORT_LIMIT_%s, 0x%08Xu, 0x%Xu, 0x%Xu},   /* %s */" % (
            home["limit"], homed[var][0], homed[var][1] * home["per"], home["tail"], var) for var, home in homes]
        out.append("};")
    else:
        # (none: arrays of one that nothing reads, as C has no array of none)
        out += ["typedef struct PortHomePlace { uint32_t limit, original_va, unit, tail; } PortHomePlace;",
                "enum port_home { PORT_HOME_COUNT };",
                "PORT_LIMITS_SHARED uint32_t port_home_va[1] = {0u};",
                "PORT_LIMITS_SHARED const PortHomePlace port_home_place[1] = {{0u, 0u, 0u, 0u}};"]
    out += ["PORT_LIMITS_SHARED const char *const port_limit_name[PORT_LIMIT_COUNT] = {"
            + ", ".join('"%s"' % name for name in sorted(limits["limits"], key=lambda n: limits["limits"][n]["index"]))
            + "};", ""]
    return out


def check():
    """Each use found in src/decompiled/ as many times as it says, in its function."""
    limits = load()
    texts = {}
    for path in glob.glob(os.path.join(DECOMPILED, "**", "*.c"), recursive=True):
        text = open(path, encoding="utf-8").read()
        for match in re.finditer(r"(?m)^[a-z_0-9]+ \*?(\w+)\([^;{]*\)\n\{", text):
            end = text.find("\n}\n", match.end())
            texts[match.group(1)] = text[match.start():end + 3]
    problems = 0
    for function, uses in sorted(limits["uses"].items()):
        if function not in texts:
            print("  %s: in no file of src/decompiled/" % function)
            problems += 1
            continue
        pending = False
        for limit, old, new, count in uses:
            written = texts[function].count(new)
            if written >= count:
                continue
            found = texts[function].count(old)
            if found == count:
                pending = True      # (the C before this use: decompile.py build writes it in)
                continue
            print("  %s: '%s' found %d times, not %d, and '%s' %d (LIMIT_%s)" % (
                function, old, found, count, new, written, limit))
            problems += 1
        if pending:
            PENDING.append(function)
    if PENDING:
        print("  not written in yet (py -3.14 tools/decompile.py build): %s" % ", ".join(PENDING))
    return problems


PENDING = []


HEX_RE = re.compile(r"\b0x([0-9A-Fa-f]{5,8})u?\b")
COMMENT_RE = re.compile(r"/\*.*?\*/|//[^\n]*", re.S)


def literal_reaches(limits, places):
    """Where a C file of the port reaches a variable with a home by a number of its address, not by NAME_VA
    (that place would stay behind when the variable moves): the decompiled C, the C by hand, the bridges and
    the recompiled C. 'places' {VAR: (address, bytes)}; [(path, line, VAR, number)]."""
    paths = glob.glob(os.path.join(REPO, "src", "**", "*.c"), recursive=True)
    spans = sorted((address, address + size, var) for var, (address, size) in places.items())
    found = []
    for path in sorted(paths):
        # (the comments out, their lines kept: a comment that says an address reaches nothing)
        text = COMMENT_RE.sub(lambda m: re.sub(r"[^\n]", " ", m.group(0)),
                              open(path, encoding="utf-8", errors="replace").read())
        for number, line in enumerate(text.split("\n"), 1):
            for match in HEX_RE.finditer(line):
                value = int(match.group(1), 16)
                for low, high, var in spans:
                    if low <= value < high:
                        found.append((os.path.relpath(path, REPO), number, var, match.group(0)))
    return found


def main():
    limits = load()
    print("%d limits, %d homes, %d uses in %d functions" % (
        len(limits["limits"]), len(limits["homes"]), sum(len(u) for u in limits["uses"].values()),
        len(limits["uses"])))
    for name, limit in sorted(limits["limits"].items(), key=lambda item: item[1]["index"]):
        homes = [var for var, home in limits["homes"].items() if home["limit"] == name]
        uses = sum(count for uses in limits["uses"].values() for limit_, _, _, count in uses if limit_ == name)
        print("  %-20s %6d  homes: %s; %d uses" % (name, limit["default"], ", ".join(homes) or "none", uses))
    problems = check()
    if limits["homes"]:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
        import symbols
        sym = symbols.load()
        places = {}
        for address, var in sym["vars"].items():
            if var["name"] in limits["homes"]:
                unit, records = symbols.var_record(var, sym["structs"])
                # (and a record past the end: a loop's pointer to a field stops at the end plus the field's offset)
                places[var["name"]] = (address, unit * (records + 1) + limits["homes"][var["name"]]["tail"])
        for path, line, var, number in literal_reaches(limits, places):
            print("  %s:%d: %s is inside %s, which moves when its limit is raised" % (path, line, number, var))
            problems += 1
    print("%d problems" % problems)
    sys.exit(1 if problems else 0)


if __name__ == "__main__":
    main()
