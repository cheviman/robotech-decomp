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
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad3_pressed = 0, pad3_start = 0, pressed_2 = 0, pressed_3 = 0, vc_pad_pressed_a_ptr = 0, vc_pad_pressed_start_ptr = 0;
	uint32_t stack = 0;

	pad3_start = vcPad_pressed_start(vcPads(3));
	if (any_button == 0u)
	{
		pad3_pressed = vcPad_pressed_a(vcPads(3));
		pressed_2 = vcPad_pressed_start(vcPads(2));
		pressed_3 = vcPad_pressed_a(vcPads(2));
		ecx = 0u;
		vc_pad_pressed_start_ptr = vcPad_pressed_start_VA(vcPads_VA);
		for (;;)
		{
			if ((int32_t)vc_pad_pressed_start_ptr < 0x2BE1F0)
			{
				if (vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || pressed_3 != 0u || pressed_2 != 0u || pad3_pressed != 0u)
					break;
				zero = pad3_start == 0u;
			}
			else
			{
				if (MEM32(vc_pad_pressed_start_ptr - 0x14u) != 0u)
					break;
				zero = MEM32(vc_pad_pressed_start_ptr) == 0u;
			}
			if (zero == 0u)
				break;
			vc_pad_pressed_start_ptr += 0x210u;
			ecx++;
			if ((int32_t)vc_pad_pressed_start_ptr >= 0x2BEA30)
				return 0u;
		}
		vcPadClearPresses(ecx, &ignored, &ignored_2, &ignored_3);
		return 1u;
	}
	ecx = vcPad_pressed_back(vcPads(3));
	pad3_pressed = vcPad_pressed_right_thumb(vcPads(3));
	pressed_2 = vcPad_pressed_left_thumb(vcPads(3));
	pressed_3 = vcPad_pressed_right_trigger(vcPads(3));
	stack = 0u;
	vc_pad_pressed_a_ptr = vcPad_pressed_a_VA(vcPads_VA);
	for (;;)
	{
		if ((int32_t)vc_pad_pressed_a_ptr < 0x2BE1DC)
		{
			if (vcPad_pressed_x(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_y(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_white(vcPads(0)) != 0u || vcPad_pressed_black(vcPads(0)) != 0u || vcPad_pressed_left_trigger(vcPads(0)) != 0u || vcPad_pressed_right_trigger(vcPads(0)) != 0u || vcPad_pressed_left_thumb(vcPads(0)) != 0u || vcPad_pressed_right_thumb(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_x(vcPads(1)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_y(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_white(vcPads(1)) != 0u || vcPad_pressed_black(vcPads(1)) != 0u || vcPad_pressed_left_trigger(vcPads(1)) != 0u || vcPad_pressed_right_trigger(vcPads(1)) != 0u || vcPad_pressed_left_thumb(vcPads(1)) != 0u || vcPad_pressed_right_thumb(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_x(vcPads(2)) != 0u || vcPad_pressed_a(vcPads(2)) != 0u || vcPad_pressed_y(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_white(vcPads(2)) != 0u || vcPad_pressed_black(vcPads(2)) != 0u || vcPad_pressed_left_trigger(vcPads(2)) != 0u || vcPad_pressed_right_trigger(vcPads(2)) != 0u || vcPad_pressed_left_thumb(vcPads(2)) != 0u || vcPad_pressed_right_thumb(vcPads(2)) != 0u || vcPad_pressed_start(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_x(vcPads(3)) != 0u || vcPad_pressed_a(vcPads(3)) != 0u || vcPad_pressed_y(vcPads(3)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u || vcPad_pressed_white(vcPads(3)) != 0u || vcPad_pressed_black(vcPads(3)) != 0u || vcPad_pressed_left_trigger(vcPads(3)) != 0u || pressed_3 != 0u || pressed_2 != 0u || pad3_pressed != 0u || pad3_start != 0u)
				break;
			zero = ecx == 0u;
		}
		else
		{
			if (MEM32(vc_pad_pressed_a_ptr - 4u) != 0u || MEM32(vc_pad_pressed_a_ptr) != 0u || MEM32(vc_pad_pressed_a_ptr + 4u) != 0u || MEM32(vc_pad_pressed_a_ptr + 8u) != 0u || MEM32(vc_pad_pressed_a_ptr + 0xCu) != 0u || MEM32(vc_pad_pressed_a_ptr + 0x10u) != 0u || MEM32(vc_pad_pressed_a_ptr - 0x14u) != 0u || MEM32(vc_pad_pressed_a_ptr - 0xCu) != 0u || MEM32(vc_pad_pressed_a_ptr - 0x2Cu) != 0u || MEM32(vc_pad_pressed_a_ptr - 0x28u) != 0u || MEM32(vc_pad_pressed_a_ptr + 0x14u) != 0u)
				break;
			zero = MEM32(vc_pad_pressed_a_ptr + 0x18u) == 0u;
		}
		if (zero == 0u)
			break;
		vc_pad_pressed_a_ptr += 0x210u;
		stack = stack + 1u;
		if ((int32_t)vc_pad_pressed_a_ptr >= 0x2BEA1C)
			return 0u;
	}
	vcPadClearPresses(stack, &ignored, &ignored_2, &ignored_3);
	return 1u;
}

/* Gives Bink the engine's DirectSound to play the movies' sound with (BinkSetSoundSystem,
   BinkOpenDirectSound). */
void vcMovieSetSoundSystem(uint32_t edx)
{
	uint32_t direct_sound = 0;

	direct_sound = DirectSound;
	if (direct_sound != 0u)
	{
		g_edx = edx;
		x86_call(BinkSetSoundSystem, 0x00118714u, 2, BinkOpenDirectSound_VA, direct_sound);
	}
}

/* Whether a movie has frames left to show. */
uint32_t vcMovieIsPlaying(uint32_t movie)
{
	uint32_t carry = 0;
	uint32_t result = 0;

	result = vcMovie_bink(movie);
	if (result == 0u)
		return 0u;
	carry = BINK_frame_num(result) < BINK_frames(result);
	result = 0u - (result - result - carry);
	return result;
}

/* Writes where a movie is: the data's folder, the platform's, vcMovie and the name. */
uint32_t vcMoviePath(uint32_t edx, uint32_t buffer, uint32_t name)
{
	uint8_t character = 0;
	uint32_t data_dir = 0, dest_ptr = 0, name_2 = 0, result = 0;
	uint32_t name_3 = 0, result_2 = 0;

	name_2 = name;
	if (name_2 == 0u)
	{
		result = vcGetDataDir();
		dest_ptr = buffer;
		do
		{
			character = MEM8(result);
			result++;
			MEM8(dest_ptr) = character;
			dest_ptr++;
		} while (character != 0u);
		return result;
	}
	name_3 = name_2;
	result = vcGetPlatformName();
	result_2 = result;
	data_dir = vcGetDataDir();
	g_edx = edx;
	result = x86_call(crt_sprintf, 0x00140754u, 5, buffer, FormatMoviePath_VA, data_dir, result_2, name_3);
	return result;
}

void MovieSkipPressed_entry(void)
{
	g_eax = MovieSkipPressed(ARG32(0));
	g_esp += 4u;
}

void vcMovieSetSoundSystem_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMovieSetSoundSystem(g_edx);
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
