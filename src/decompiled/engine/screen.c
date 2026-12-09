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
void ScreenClearViewport(uint32_t camera, uint32_t clear_color, uint32_t color, uint32_t clear_depth, uint32_t depth, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t esi = 0, ignored = 0, rect = 0;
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
	*p_eax = g_eax;
	*p_edx = g_edx;
}

/* Calls vcScreenShow to show the screen. */
void ScreenShow(uint32_t *p_eax, uint32_t *p_edx)
{
	g_edx = *p_edx;
	x86_call(vcScreenShow_entry, 0x00000000u, 0);
	*p_eax = g_eax;
	*p_edx = g_edx;
}

/* Stores the video mode (0x23D2F8) when it differs: the video mode dialog sets 1 for 480 progressive
   scan and 0 for the NTSC or PAL it started from. */
void vcScreenSetVideoMode(uint32_t video_mode)
{
	uint32_t video_mode_2 = 0;

	video_mode_2 = video_mode;
	if ((uint32_t)vcVideoMode != video_mode_2)
		vcVideoMode = video_mode_2;
}

/* Sets the gamma ramp, red, green and blue alike: entry i is 255 x (i / 255) to the power 1 /
   vcScreenGamma, at most 255. */
uint32_t vcScreenSetGamma(uint32_t esi)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ecx = 0, esi_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x308u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	f0 = x87_round(1.0 / (double)vcScreenGamma);
	eax = g_esp + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MEMF(g_esp + 0xCu) = (float)f0;
	x86_call(D3DDevice_GetGammaRamp, 0x00115D71u, 0);
	esi_2 = 0u;
	g_esp = g_esp + 4u;
	MEM32(g_esp + 4u) = 0u;
	do
	{
		eax_2 = (uint8_t)x87_ftol(x87_round(x87_CIpow(0x115D93u, x87_round((double)(int32_t)MEM32(g_esp + 4u) * 0.003921569f), FLOAT_AT(g_esp + 8u)) * 255.0));
		if ((uint8_t)eax_2 > 0xFFu)
			eax_2 = 0xFFu;
		MEM8(g_esp + esi_2 + 0x20Cu) = eax_2;
		MEM8(g_esp + esi_2 + 0x10Cu) = eax_2;
		MEM8(g_esp + esi_2 + 0xCu) = eax_2;
		esi_2++;
		MEM32(g_esp + 4u) = esi_2;
	} while ((int32_t)esi_2 < 0x100);
	ecx = g_esp + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	eax = x86_call(D3DDevice_SetGammaRamp, 0x00115DCFu, 0);
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x308u;
	return eax;
}

void ScreenClearViewport_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	ScreenClearViewport(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void ScreenShow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	ScreenShow(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcScreenSetVideoMode_entry(void)
{
	vcScreenSetVideoMode(ARG32(0));
	g_esp += 4u;
}

void vcScreenSetGamma_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcScreenSetGamma(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
