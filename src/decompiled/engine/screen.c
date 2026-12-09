/**
 *    Name:        engine/screen.c
 *    Description: the engine's screen: the Direct3D device, its title-safe part, clearing and showing it
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets the screen viewport from the object's field at +0x2C0 with vcScreenSetViewport and clears it with
   vcScreenClear. */
uint32_t ScreenClearViewport(uint32_t camera, uint32_t clear_color, uint32_t color, uint32_t clear_depth, uint32_t depth)
{
	uint32_t eax = 0, esi = 0, ignored = 0, rect = 0;
	uint32_t saved_depth = 0, saved_clear_depth = 0, saved_color = 0, saved_clear_color = 0;

	saved_clear_color = clear_color;
	saved_color = color;
	saved_clear_depth = clear_depth;
	saved_depth = depth;
	esi = camera + 0x2C0u;
	rect = esi;
	x86_call(vcScreenSetViewport_entry, 0x00113001u, 1, rect);
	ignored = g_edx;
	depth = saved_depth;
	clear_depth = saved_clear_depth;
	color = saved_color;
	clear_color = saved_clear_color;
	rect = esi;
	x86_call(vcScreenClear_entry, 0x0011301Bu, 5, rect, clear_color, color, clear_depth, depth);
	eax = g_eax;
	ignored = g_edx;
	return eax;
}

/* Calls vcScreenShow to show the screen. */
uint32_t ScreenShow(void)
{
	uint32_t eax = 0, ignored = 0;

	g_edx = 0u;
	x86_call(vcScreenShow_entry, 0x00000000u, 0);
	eax = g_eax;
	ignored = g_edx;
	return eax;
}

/* Stores the video mode (0x23D2F8) when it differs: the video mode dialog sets 1 for 480 progressive
   scan and 0 for the NTSC or PAL it started from. */
void vcScreenSetVideoMode(uint32_t video_mode)
{
	uint32_t eax = 0;

	eax = video_mode;
	if ((uint32_t)vcVideoMode != eax)
		vcVideoMode = eax;
}

void ScreenClearViewport_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenClearViewport(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenShow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenShow();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcScreenSetVideoMode_entry(void)
{
	vcScreenSetVideoMode(ARG32(0));
	g_esp += 4u;
}
