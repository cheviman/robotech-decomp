"""
Name:        world_census.py
Description: every piece of state the executable keeps outside the guest's memory, by the object file it is
             in: what a second world would need its own copy of
Version:     0.1.0
Created:     17-12-2026
Modified:    17-12-2026
Author:      Sebastian Toyos

The game's own state is in the guest's 64 MB (and the windows the runtime maps beside it). Everything else
lives in the host executable's data: the CPU's registers as globals, the runtime's tables, the bridges'
state, the statics of the C written by hand. This lists that, from the objects the build linked: for each
object, the variables in its writable sections (.data, .bss) and its thread-local one (.tls), with their
size where the object says it, read with dumpbin /symbols. Read-only data (.rdata) is left out: it is the
same in every world.

The objects are the build's own (build/robotech_battlecry.dir/Release/*.obj) and the members of
xboxrecomp's libraries that the link pulled in (the map's list of contributions, given with --map; without
it every member of the libraries is listed), each taken out with lib /EXTRACT into build/census/members. Compiler-made symbols (string literals, float constants, guard
variables) are left out.

    py -u tools/world_census.py --map build/world_census.map -o build/tanda-1216/m-worlds/census.tsv

The output is a TSV: module, object, section (data, bss, tls), symbol, storage (external or static), size.
A summary by module and section goes to stdout.
"""
import argparse
import collections
import concurrent.futures
import glob
import os
import re
import subprocess
import sys
import time

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
DUMPBIN = glob.glob(r"C:\Program Files (x86)\Microsoft Visual Studio\18\BuildTools\VC\Tools\MSVC\*\bin\Hostx64\x64"
                    r"\dumpbin.exe")
LIB = DUMPBIN[0][:-len("dumpbin.exe")] + "lib.exe" if DUMPBIN else None

# what dumpbin prints for a symbol: index, value, section, type, storage, | name
SYMBOL = re.compile(r"^[0-9A-F]{3,} ([0-9A-F]{8}) (SECT[0-9A-F]+|UNDEF|ABS|DEBUG)\s+(notype(?: \(\))?|\S+)\s+"
                    r"(External|Static|Label|Section)\s+\| (\S+)")
LENGTH = re.compile(r"^\s+Section length\s+([0-9A-F]+)")
COMPILER_MADE = re.compile(r"^(\$SG|__real@|__xmm@|__ymm@|\?\?_C@|\?\?_R|__imp_|\$|\.|_tls_|__guard|__security|"
                           r"\?\$TSS|__@@|_Init_thread)")


def module_of(obj, lib):
    """Which part of the program an object is: the toolkit's library it came from, or the build's folder."""
    if lib:
        return "xboxrecomp/" + os.path.splitext(os.path.basename(lib))[0]
    name = os.path.basename(obj)
    return "obj/" + name


def section_kind(name):
    if name.startswith(".tls"):
        return "tls"
    if name.startswith(".bss"):
        return "bss"
    if name.startswith(".data"):
        return "data"
    return None


def read_symbols(path):
    """{(member, ...): [(section kind, symbol, storage, size)]} for an object or each member of a library."""
    out = subprocess.run([DUMPBIN[0], "/symbols", path], capture_output=True, text=True,
                         errors="replace").stdout
    members = collections.OrderedDict()
    member = path
    sections = {}           # SECTn -> (name, length)
    pending = None
    for line in out.splitlines():
        if pending:
            lm = LENGTH.match(line)
            if lm:
                sections[pending[0]] = (pending[1], int(lm.group(1), 16))
            pending = None
        m = SYMBOL.match(line)
        if not m:
            continue
        value, sect, typ, storage, name = m.groups()
        if storage == "Static" and name.startswith(".") and value == "00000000":
            pending = (sect, name)
            continue
        if not sect.startswith("SECT") or "()" in typ or storage not in ("External", "Static"):
            continue
        section = sections.get(sect)
        if not section:
            continue
        kind = section_kind(section[0])
        if not kind or COMPILER_MADE.match(name):
            continue
        members.setdefault(member, []).append((kind, name, storage.lower(), int(value, 16), section[1], sect))
    # sizes: the distance to the next symbol of the same section, or to its end
    sized = collections.OrderedDict()
    for member, symbols in members.items():
        by_section = collections.defaultdict(list)
        for s in symbols:
            by_section[s[5]].append(s)
        rows = []
        for sect, syms in by_section.items():
            syms.sort(key=lambda s: s[3])
            for i, s in enumerate(syms):
                end = syms[i + 1][3] if i + 1 < len(syms) else s[4]
                rows.append((s[0], s[1], s[2], max(end - s[3], 0)))
        sized[member] = rows
    return sized


def linked_members(map_path):
    """{library base name: set of member object names} from a link map's contributions, or None."""
    if not map_path:
        return None
    linked = collections.defaultdict(set)
    for line in open(map_path, encoding="utf-8", errors="replace"):
        m = re.search(r"\s([A-Za-z0-9_\-]+)(?:\.lib)?:([A-Za-z0-9_\-\.]+\.obj)\s*$", line)
        if m:
            linked[m.group(1).lower()].add(m.group(2).lower())
    return linked


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--build", default=os.path.join(REPO, "build"))
    ap.add_argument("--map", help="the link map (/MAP) of the executable, for the library members it pulled in")
    ap.add_argument("-o", "--out", required=True)
    args = ap.parse_args()
    if not DUMPBIN:
        sys.exit("dumpbin.exe not found")
    t0 = time.time()
    objs = sorted(glob.glob(os.path.join(args.build, "robotech_battlecry.dir", "Release", "**", "*.obj"),
                        recursive=True))
    libs = sorted(glob.glob(os.path.join(args.build, "xboxrecomp", "**", "Release", "*.lib"), recursive=True))
    linked = linked_members(args.map)
    # the libraries' members, each taken out to a file of its own (dumpbin does not name them)
    extracted = os.path.join(args.build, "census", "members")
    os.makedirs(extracted, exist_ok=True)
    jobs = [(o, None) for o in objs]
    for lib in libs:
        base = os.path.splitext(os.path.basename(lib))[0].lower()
        listed = subprocess.run([LIB, "/NOLOGO", "/LIST", lib], capture_output=True, text=True).stdout.split()
        for member in listed:
            name = os.path.basename(member.replace("/", "\\")).lower()
            if linked is not None and name not in linked.get(base, ()):
                continue
            out = os.path.join(extracted, base + "__" + name)
            subprocess.run([LIB, "/NOLOGO", "/EXTRACT:" + member, "/OUT:" + out, lib], capture_output=True)
            jobs.append((out, lib))
    print("%d objects, %d library members" % (len(objs), len(jobs) - len(objs)), flush=True)
    with concurrent.futures.ThreadPoolExecutor(16) as pool:
        results = list(pool.map(lambda j: read_symbols(j[0]), jobs))
    print("read in %.0fs" % (time.time() - t0), flush=True)
    rows = []
    for (path, lib), members in zip(jobs, results):
        if lib:
            obj = os.path.basename(path).split("__", 1)[1]
        else:
            obj = os.path.relpath(path, os.path.join(args.build, "robotech_battlecry.dir", "Release"))
        for member, symbols in members.items():
            for kind, name, storage, size in symbols:
                rows.append((module_of(obj, lib), obj, kind, name, storage, size))
    os.makedirs(os.path.dirname(os.path.abspath(args.out)), exist_ok=True)
    with open(args.out, "w", encoding="utf-8", newline="\n") as f:
        f.write("module\tobject\tsection\tsymbol\tstorage\tsize\n")
        for r in rows:
            f.write("%s\t%s\t%s\t%s\t%s\t%d\n" % r)
    summary = collections.defaultdict(lambda: [0, 0])
    for module, obj, kind, name, storage, size in rows:
        key = (module if module.startswith("xboxrecomp/") else obj, kind)
        summary[key][0] += 1
        summary[key][1] += size
    for (module, kind), (count, size) in sorted(summary.items()):
        print("%-48s %-5s %6d symbols %10d bytes" % (module, kind, count, size))
    print("%d symbols in all, in %.0fs" % (len(rows), time.time() - t0))


if __name__ == "__main__":
    main()
