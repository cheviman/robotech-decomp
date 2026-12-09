/**
 *    Name:        engine/random.c
 *    Description: the engine's random numbers
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Takes one number from vcRandom's sequence and drops it, so the sequence moves on; vcPadUpdate calls
   it. */
void vcRandomAdvance(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_call(vcRandom_entry, 0x00000000u, 0);
	ignored = g_eax;
	ignored_2 = g_ecx;
}

void vcRandomAdvance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcRandomAdvance();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
