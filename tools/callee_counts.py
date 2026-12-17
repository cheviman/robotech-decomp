"""
Name:        callee_counts.py
Description: the words a call hands a function written by hand that counts its arguments by its callers,
             where the caller's code does not say them: what the C written by hand reads
Version:     0.1.0
Created:     17-12-2026
Modified:    17-12-2026
Author:      Sebastian Toyos

A function whose machine code takes the address of its arguments (recompiled.Summary.escapes) leaves the
count to its callers: decompile.site_count reads it from the caller's code, the words the caller frees for
the call. Where the caller frees them later together with other calls' (MSVC pops the words of several
calls at once, or leaves them to the function's end), the code does not say which are this call's, and a
caller with such a call keeps all its stack in memory (decompile.calls_problem: "calls a function that
counts its arguments by its callers, with no count"), so that the callee finds them where the original
pushed them. On 17-12-2026 three functions were so, 680 lines of the guest's stack:
MissionCompleteScreenDrawText (vcFormat), SniperScreen_Startup (vcObjectGet), PlayerRespawnUnit
(GameObjectSendMessage).

Where the callee is written by hand (src/game/, tools/hand_functions.py), the port runs that C, not the
machine code, and the C says how many words it reads:
  - one written as cdecl reads its prototype's arguments and no more (vcObjectGet(type, name): the
    original takes the address of its name, the C does not);
  - one written with a variable list (vcFormat, vcFormatAppend: "VARARGS") reads its fixed arguments and,
    through the crt's vsprintf, the words its format asks for: where the format is a string of the XBE
    pushed right before the call (the last of the fixed arguments, nothing jumping in between), as many as
    its conversions take, as vsprintf takes them (a word each, two for a double or an I64 number, one more
    for each '*').
Anything else stays not said (None).
"""
import re

import hand_functions
from x86 import disassembler

# a conversion of MSVC's printf family: flags, width, precision, size, the conversion
CONVERSION = re.compile(rb"%([-+ #0]*)(\*|\d*)(?:\.(\*|\d*))?(I64|I32|ll|hh|[hlLwI])?([diouxXcCsSpneEfgGaAZ%])")
DOUBLES = b"eEfgGaA"
FORMAT_LONGEST = 0x400      # vcFormat's buffer: a format longer would overrun it


def format_words(program, address):
    """The words vsprintf reads for the format string at 'address' in the XBE; None where it is no string
    there (no NUL within FORMAT_LONGEST bytes) or has a conversion it does not know."""
    data = program.read(address, FORMAT_LONGEST)
    if not data or b"\0" not in data:
        return None
    text = data[:data.index(b"\0")]
    words, at = 0, 0
    while True:
        at = text.find(b"%", at)
        if at < 0:
            return words
        found = CONVERSION.match(text, at)
        if found is None:
            return None
        flags, width, precision, size, kind = found.groups()
        at = found.end()
        if kind == b"%":
            continue
        words += (width == b"*") + (precision == b"*")
        words += 2 if kind in DOUBLES or size in (b"I64", b"ll") else 1


def said(program, caller, return_address):
    """The words the call of 'caller' that returns to 'return_address' hands its callee, by the callee's C
    written by hand; None where that does not say them."""
    instructions = program.function(caller).instructions
    call = next((instruction for instruction in instructions.values()
                 if instruction.next == return_address and instruction.flow == disassembler.FLOW_CALL), None)
    if call is None or not call.targets:
        return None
    written = hand_functions.hand_functions()[0].get(call.targets[0])
    if written is None:
        return None
    _, _, convention, fixed, _ = written
    if convention == "CDECL":
        return fixed
    if convention != "VARARGS" or not fixed:
        return None
    before = next((instruction for instruction in instructions.values() if instruction.next == call.address), None)
    jumped = any(call.address in instruction.targets for instruction in instructions.values()
                 if instruction.flow != disassembler.FLOW_CALL)
    if before is None or jumped or before.mnemonic != "push" or before.operands[0].kind != "imm":
        return None
    asked = format_words(program, before.operands[0].imm)
    return None if asked is None else fixed + asked
