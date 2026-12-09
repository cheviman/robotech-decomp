"""
Name:        originals.py
Description: writes the recompiled C runtime with its functions renamed orig_..., for tests/crt/test_crt.c
Version:     0.1.0
Created:     08-12-2026
Modified:    08-12-2026
Author:      Sebastian Toyos

    py -3 tests/crt/originals.py src/recomp/gen/xdk/crt.c OUT.c

The build of test_crt runs it. OUT.c includes crt.c with each of its functions renamed, so that they and the
ones written by hand are in one program, and has the table of the originals by their guest address, which
the recompiled code's indirect calls find them by.
"""
import os
import re
import sys


def main():
    source, out = sys.argv[1], sys.argv[2]
    with open(source, encoding="utf-8") as file:
        text = file.read()
    names = re.findall(r"^void (\w+)\(void\)\s*$", text, re.M)
    found = re.findall(r"^ \* Original: (0x[0-9A-Fa-f]+)[^\n]*\n(?:(?! \* Original: ).)*?^void (\w+)\(void\)\s*$",
                       text, re.M | re.S)
    if [name for _, name in found] != names:
        sys.exit("originals.py: not every function of %s says its address" % source)
    with open(out, "w", encoding="utf-8", newline="\n") as file:
        file.write("/* Written by tests/crt/originals.py. */\n")
        file.writelines("#define %s orig_%s\n" % (name, name) for name in names)
        file.write('#include "%s"\n\n' % os.path.abspath(source).replace("\\", "/"))
        file.write("struct crt_original { uint32_t address; void (*function)(void); };\n")
        file.write("const struct crt_original crt_originals[] = {\n")
        file.writelines("    { %su, orig_%s },\n" % (address, name) for address, name in found)
        file.write("    { 0u, 0 },\n};\n")


if __name__ == "__main__":
    main()
