"""
Name:        decompiled_c.py
Description: where the decompiler's C is, for the tools that read it
Version:     0.1.0
Created:     08-12-2026
Modified:    08-12-2026
Author:      Sebastian Toyos

tools/decompile.py build writes it into src/decompiled/, one .c for each source file of symbols.txt that
has a decompiled function (src/decompiled/game/ai.c...), as the recompiled C is laid out
(tools/organize_gen.py). decompiled.h and x86.h are beside the folders.
"""
import glob
import os

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
FOLDER = os.path.join(REPO, "src", "decompiled")


def paths(folder=FOLDER):
    """The .c files of the decompiled C under 'folder', in the order of their paths."""
    return sorted(glob.glob(os.path.join(folder, "**", "*.c"), recursive=True))


def text(folder=FOLDER):
    """All of it, one file after another."""
    return "".join(open(path, encoding="utf-8", errors="replace").read() for path in paths(folder))
