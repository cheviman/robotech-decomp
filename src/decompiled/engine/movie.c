/**
 *    Name:        engine/movie.c
 *    Description: the engine's movies: Bink played on the screen
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Whether a pad has just pressed A or START, or any of its buttons where any_button is set; takes that
   pad's presses away. */
uint32_t MovieSkipPressed(uint32_t any_button)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, port = 0;
	uint32_t stack = 0;

	stack = any_button;
	edx = vcPad_pressed_start(vcPads(3));
	if (stack == 0u)
	{
		esi = vcPad_pressed_a(vcPads(3));
		edi = vcPad_pressed_start(vcPads(2));
		ecx = 0u;
		eax = vcPad_pressed_start_VA(vcPads_VA);
		ebx = vcPad_pressed_a(vcPads(2));
		for (;;)
		{
			if ((int32_t)eax < 0x2BE1F0)
			{
				if (vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || ebx != 0u || edi != 0u || esi != 0u)
					break;
				zero = edx == 0u;
			}
			else
			{
				if (MEM32(eax - 0x14u) != 0u)
					break;
				zero = MEM32(eax) == 0u;
			}
			if (zero == 0u)
				break;
			eax += 0x210u;
			ecx++;
			if ((int32_t)eax >= 0x2BEA30)
			{
				eax = 0u;
				return eax;
			}
		}
		port = ecx;
		vcPadClearPresses(port, &ignored, &ignored_2, &esi, &ignored_3);
		eax = 1u;
		return eax;
	}
	ecx = vcPad_pressed_back(vcPads(3));
	esi = vcPad_pressed_right_thumb(vcPads(3));
	edi = vcPad_pressed_left_thumb(vcPads(3));
	ebx = vcPad_pressed_right_trigger(vcPads(3));
	stack = 0u;
	eax = vcPad_pressed_a_VA(vcPads_VA);
	for (;;)
	{
		if ((int32_t)eax < 0x2BE1DC)
		{
			if (vcPad_pressed_x(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_y(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_white(vcPads(0)) != 0u || vcPad_pressed_black(vcPads(0)) != 0u || vcPad_pressed_left_trigger(vcPads(0)) != 0u || vcPad_pressed_right_trigger(vcPads(0)) != 0u || vcPad_pressed_left_thumb(vcPads(0)) != 0u || vcPad_pressed_right_thumb(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_x(vcPads(1)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_y(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_white(vcPads(1)) != 0u || vcPad_pressed_black(vcPads(1)) != 0u || vcPad_pressed_left_trigger(vcPads(1)) != 0u || vcPad_pressed_right_trigger(vcPads(1)) != 0u || vcPad_pressed_left_thumb(vcPads(1)) != 0u || vcPad_pressed_right_thumb(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_x(vcPads(2)) != 0u || vcPad_pressed_a(vcPads(2)) != 0u || vcPad_pressed_y(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_white(vcPads(2)) != 0u || vcPad_pressed_black(vcPads(2)) != 0u || vcPad_pressed_left_trigger(vcPads(2)) != 0u || vcPad_pressed_right_trigger(vcPads(2)) != 0u || vcPad_pressed_left_thumb(vcPads(2)) != 0u || vcPad_pressed_right_thumb(vcPads(2)) != 0u || vcPad_pressed_start(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_x(vcPads(3)) != 0u || vcPad_pressed_a(vcPads(3)) != 0u || vcPad_pressed_y(vcPads(3)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u || vcPad_pressed_white(vcPads(3)) != 0u || vcPad_pressed_black(vcPads(3)) != 0u || vcPad_pressed_left_trigger(vcPads(3)) != 0u || ebx != 0u || edi != 0u || esi != 0u || edx != 0u)
				break;
			zero = ecx == 0u;
		}
		else
		{
			if (MEM32(eax - 4u) != 0u || MEM32(eax) != 0u || MEM32(eax + 4u) != 0u || MEM32(eax + 8u) != 0u || MEM32(eax + 0xCu) != 0u || MEM32(eax + 0x10u) != 0u || MEM32(eax - 0x14u) != 0u || MEM32(eax - 0xCu) != 0u || MEM32(eax - 0x2Cu) != 0u || MEM32(eax - 0x28u) != 0u || MEM32(eax + 0x14u) != 0u)
				break;
			zero = MEM32(eax + 0x18u) == 0u;
		}
		if (zero == 0u)
			break;
		eax += 0x210u;
		stack = stack + 1u;
		if ((int32_t)eax >= 0x2BEA1C)
		{
			eax = 0u;
			return eax;
		}
	}
	port = stack;
	vcPadClearPresses(port, &ignored, &ignored_2, &esi, &ignored_3);
	eax = 1u;
	return eax;
}

/* Gives Bink the engine's DirectSound to play the movies' sound with (BinkSetSoundSystem,
   BinkOpenDirectSound). */
uint32_t vcMovieSetSoundSystem(uint32_t edx)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0;

	eax = DirectSound;
	if (eax != 0u)
	{
		arg1 = eax;
		arg0 = 0x175370u;
		g_edx = edx;
		eax = x86_call(BinkSetSoundSystem, 0x00118714u, 2, arg0, arg1);
	}
	return eax;
}

/* Whether a movie has frames left to show. */
uint32_t vcMovieIsPlaying(uint32_t movie)
{
	uint32_t carry = 0;
	uint32_t eax = 0;

	eax = MEM32(movie);
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	carry = MEM32(eax + 0xCu) < MEM32(eax + 8u);
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Writes where a movie is: the data's folder, the platform's, vcMovie and the name. */
uint32_t vcMoviePath(uint32_t edx, uint32_t buffer, uint32_t name)
{
	uint8_t ecx = 0;
	uint32_t arg2 = 0, arg3 = 0, arg4 = 0, eax = 0, edx_2 = 0, format = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0, saved_buffer = 0;

	saved_buffer = buffer;
	eax = name;
	if (eax == 0u)
	{
		eax = x86_call(vcGetDataDir_entry, 0x0014075Du, 0);
		edx_2 = saved_buffer;
		do
		{
			ecx = MEM8(eax);
			eax++;
			MEM8(edx_2) = ecx;
			edx_2++;
		} while (ecx != 0u);
		return eax;
	}
	saved_eax = eax;
	eax = x86_call(vcGetPlatformName_entry, 0x0014073Eu, 0);
	saved_eax_2 = eax;
	eax = x86_call(vcGetDataDir_entry, 0x00140744u, 0);
	arg2 = eax;
	format = FormatMoviePath_VA;
	buffer = saved_buffer;
	arg3 = saved_eax_2;
	arg4 = saved_eax;
	g_edx = edx;
	eax = x86_call(crt_sprintf, 0x00140754u, 5, buffer, format, arg2, arg3, arg4);
	return eax;
}

void MovieSkipPressed_entry(void)
{
	g_eax = MovieSkipPressed(ARG32(0));
	g_esp += 4u;
}

void vcMovieSetSoundSystem_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMovieSetSoundSystem(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMovieIsPlaying_entry(void)
{
	g_eax = vcMovieIsPlaying(ARG32(0));
	g_esp += 4u;
}

void vcMoviePath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMoviePath(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
