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
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, pad3_pressed = 0, pad3_start = 0, pressed_2 = 0, pressed_3 = 0, vc_pad_pressed_a_ptr = 0, vc_pad_pressed_start_ptr = 0;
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
		vcPadClearPresses(ecx, &ignored, &ignored_2);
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
	vcPadClearPresses(stack, &ignored, &ignored_2);
	return 1u;
}

/* Plays the movie of a name on the whole screen, to its end, or until MovieSkipPressed where can_skip is
   set. Hands back 0 if there is no such movie. */
uint32_t MoviePlay(uint32_t name, uint32_t can_skip, uint32_t any_button)
{
	uint32_t eax = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, name_2 = 0;
	uint32_t any_button_3 = 0, can_skip_2 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	can_skip_2 = can_skip;
	any_button_3 = any_button;
	name_2 = name;
	if (name_2 == 0u)
	{
		g_esp = g_esp + 0x68u;
		return 0u;
	}
	eax = vcMovieOpen(frame, name_2);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x68u;
		return 0u;
	}
	esi = can_skip_2;
	edi = any_button_3;
	do
	{
		vcMovieDrawFrame(frame);
		vcPadUpdate();
		SoundUpdate(&ignored, &ignored_2);
		if (esi != 0u)
		{
			eax = MovieSkipPressed(edi);
			if (eax != 0u)
				break;
		}
		eax = vcMovieIsPlaying(frame);
	} while (eax != 0u);
	vcMovieClose(frame);
	g_esp = g_esp + 0x68u;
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
	uint32_t eax = 0;

	eax = vcMovie_bink(movie);
	if (eax == 0u)
		return 0u;
	carry = BINK_frame_num(eax) < BINK_frames(eax);
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Opens the movie of a name (vcMoviePath and ".bik", BinkOpen) and makes the texture its frames are
   drawn into. Hands back 0 if Bink does not open it. */
uint32_t vcMovieOpen(uint32_t arg0, uint32_t arg1)
{
	uint32_t zero = 0;
	uint8_t eax = 0;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x104u;
	frame = g_esp;
	esi = arg0;
	ebp = x87_ftol(x87_round(x87_round(x87_round(x87_round((double)SoundMasterVolumeApplied * (double)SoundMasterVolumeApplied) * (double)SoundMasterVolumeApplied) * 0.75) * 32768.0));
	x86_rep_stos32(esi, 0u, 0x1Au);
	vcMoviePath(frame, arg1);
	ebx = 0u;
	edi = frame - 1u;
	do
	{
		eax = MEM8(edi + 1u);
		edi++;
	} while (eax != ebx);
	eax = MEM8(0x1A8B50u);
	MEM32(edi) = MEM32(0x1A8B4Cu);
	MEM8(edi + 4u) = eax;
	eax_2 = x86_call(vcFormat_entry, 0x001187CCu, 2, vcFileOnDiscFormat_VA, frame);
	eax_2 = x86_call(BinkOpen, 0x001187D5u, 2, eax_2, 0x4000u);
	MEM32(esi) = eax_2;
	if (eax_2 == ebx)
	{
		g_esp = g_esp + 0x104u;
		return 0u;
	}
	eax_2 = x86_call(D3DDevice_CreateTexture2, 0x001187F0u, 7, MEM32(eax_2), MEM32(eax_2 + 4u), 1u, 1u, ebx, 0x1Eu, 3u);
	zero = eax_2 - ebx == 0u;
	MEM32(esi + 4u) = eax_2;
	if ((int32_t)(((zero == 0u) - 1u) & 0x8007000Eu) < 0)
	{
		x86_call(BinkClose, 0x0011880Bu, 1, MEM32(esi));
		MEM32(esi) = ebx;
		g_esp = g_esp + 0x104u;
		return 0u;
	}
	x86_call(BinkSetVolume, 0x00118824u, 3, MEM32(esi), ebx, ebp);
	eax_2 = MEM32(esi);
	ecx = MEM32(eax_2);
	edx = 0x280u - ecx;
	f0 = (double)(int32_t)edx;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	edx = MEM32(eax_2 + 4u);
	f0 = x87_round(f0 * 0.5);
	edi = 0x1E0u - edx;
	f1 = (double)(int32_t)edi;
	if ((int32_t)edi < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	f1 = x87_round(f1 * 0.5);
	f2 = (double)(int32_t)ecx;
	if ((int32_t)ecx < 0)
		f2 = x87_round(f2 + 4.2949673e+09f);
	f2 = x87_round(f2 + f0);
	f3 = (double)(int32_t)edx;
	if ((int32_t)edx < 0)
		f3 = x87_round(f3 + 4.2949673e+09f);
	f3 = x87_round(f3 + f1);
	MEM32(esi + 0x10u) = ebx;
	MEMF(esi + 8u) = (float)f0;
	MEM32(esi + 0x14u) = 0x3F800000u;
	MEM32(esi + 0x28u) = ebx;
	MEMF(esi + 0xCu) = (float)f3;
	MEM32(esi + 0x2Cu) = 0x3F800000u;
	t1 = f3;
	MEM32(esi + 0x40u) = ebx;
	MEMF(esi + 0x20u) = (float)f0;
	MEM32(esi + 0x44u) = 0x3F800000u;
	MEM32(esi + 0x58u) = ebx;
	MEMF(esi + 0x24u) = (float)f1;
	MEM32(esi + 0x5Cu) = 0x3F800000u;
	MEM32(esi + 0x18u) = ebx;
	MEMF(esi + 0x38u) = (float)f2;
	t2 = f2;
	MEMF(esi + 0x3Cu) = (float)t1;
	t3 = f1;
	MEMF(esi + 0x50u) = (float)t2;
	MEMF(esi + 0x54u) = (float)t3;
	f0 = (double)(int32_t)MEM32(eax_2 + 4u);
	if ((int32_t)MEM32(eax_2 + 4u) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(esi + 0x1Cu) = (float)f0;
	MEM32(esi + 0x30u) = ebx;
	MEM32(esi + 0x34u) = ebx;
	f0 = (double)(int32_t)MEM32(eax_2);
	if ((int32_t)MEM32(eax_2) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(esi + 0x48u) = (float)f0;
	f0 = (double)(int32_t)MEM32(eax_2 + 4u);
	if ((int32_t)MEM32(eax_2 + 4u) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(esi + 0x4Cu) = (float)f0;
	f0 = (double)(int32_t)MEM32(eax_2);
	if ((int32_t)MEM32(eax_2) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(esi + 0x60u) = (float)f0;
	MEM32(esi + 0x64u) = ebx;
	g_esp = g_esp + 0x104u;
	return 1u;
}

/* Closes a movie (BinkClose) and lets go of its texture. */
void vcMovieClose(uint32_t arg0)
{
	uint32_t eax = 0, esi = 0;

	esi = arg0;
	eax = MEM32(esi);
	if (eax != 0u)
	{
		x86_call(BinkClose, 0x00118951u, 1, eax);
		MEM32(esi) = 0u;
	}
	if (MEM32(esi + 4u) != 0u)
	{
		x86_call(D3DDevice_SetTexture, 0x00118967u, 2, 0u, 0u);
		x86_call(D3DResource_Release, 0x00118970u, 1, MEM32(esi + 4u));
		MEM32(esi + 4u) = 0u;
	}
}

typedef volatile struct
{
	uint32_t at_0[2];
} vcMovieDrawFrame_Locals;

/* Where it is time for it (BinkWait), has Bink work out the movie's next frame (BinkDoFrame), copies it
   into the texture (BinkCopyToBuffer), draws that on the whole screen, shows it and goes on to the frame
   after (BinkNextFrame). Hands back the number of the frame it is at then, -1 past the last; where it is
   not time yet, only that number. */
void vcMovieDrawFrame(uint32_t arg0)
{
	vcMovieDrawFrame_Locals *local = NULL;
	uint32_t d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, d3_d_dirty_flags_3 = 0, d3_d_dirty_flags_4 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (vcMovieDrawFrame_Locals *)XBOX_PTR(frame);
	esi = arg0;
	eax = x86_call(BinkWait, 0x00118990u, 1, MEM32(esi));
	if (eax != 0u)
	{
		g_esp = g_esp + 8u;
		return;
	}
	x86_call(BinkDoFrame, 0x001189A8u, 1, MEM32(esi));
	ebx = 0u;
	x86_call(D3DTexture_LockRect, 0x001189BBu, 5, MEM32(esi + 4u), 0u, frame, 0u, 0u);
	eax = MEM32(esi);
	edi = 3u;
	x86_call(BinkCopyToBuffer, 0x001189D9u, 7, eax, local->at_0[1], local->at_0[0], MEM32(eax + 4u), 0u, 0u, 3u);
	x86_call(D3DDevice_Clear, 0x001189ECu, 6, 0u, 0u, 0xF0u, 0u, 0x3F800000u, 0u);
	RenderMaterialBind(0u, 0u);
	if (vcRenderStates(92) != 0u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(92) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(92) = ebx;
	}
	if (vcRenderStates(59) != ebx)
	{
		vcRenderStates(59) = ebx;
		g_ecx = 0x40304u;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00118A34u, 0);
	}
	if (vcRenderStates(60) != ebx)
	{
		vcRenderStates(60) = ebx;
		g_ecx = 0x40300u;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00118A4Eu, 0);
	}
	if (vcRenderStates(64) != ebx)
	{
		vcRenderStates(64) = ebx;
		g_ecx = 0x4035Cu;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00118A68u, 0);
	}
	edx = 0x207u;
	if (vcRenderStates(57) != 0x207u)
	{
		vcRenderStates(57) = edx;
		g_ecx = 0x40354u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00118A86u, 0);
	}
	if (vcRenderStates(102) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(102) = ebx;
	}
	eax = 0x1B02u;
	if (vcRenderStates(139) != 0x1B02u)
	{
		vcRenderStates(139) = eax;
		x86_call(D3DDevice_SetRenderState_FillMode, 0x00118AC3u, 1, eax);
	}
	if (vcRenderStates(151) != ebx)
	{
		vcRenderStates(151) = ebx;
		x86_call(D3DDevice_SetRenderState_EdgeAntiAlias, 0x00118AD7u, 1, ebx);
	}
	eax = 2u;
	edx = 0x800u;
	if (vcRenderTextureStageStates(12) != 2u)
	{
		d3_d_dirty_flags_3 = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_3;
		D3D__TextureState(12) = eax;
	}
	if (vcRenderTextureStageStates(14) != eax)
	{
		d3_d_dirty_flags_3 = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(14) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_3;
		D3D__TextureState(14) = eax;
	}
	if (vcRenderTextureStageStates(16) != eax)
	{
		d3_d_dirty_flags_3 = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(16) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_3;
		D3D__TextureState(16) = eax;
	}
	if (vcRenderTextureStageStates(18) != eax)
	{
		d3_d_dirty_flags_3 = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(18) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_3;
		D3D__TextureState(18) = eax;
	}
	ecx = 1u;
	if (vcRenderTextureStageStates(0) != edi)
	{
		d3_d_dirty_flags_4 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(0) = edi;
		D3D__DirtyFlags = d3_d_dirty_flags_4;
		D3D__TextureState(0) = edi;
	}
	if (vcRenderTextureStageStates(1) != edi)
	{
		d3_d_dirty_flags_4 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(1) = edi;
		D3D__DirtyFlags = d3_d_dirty_flags_4;
		D3D__TextureState(1) = edi;
	}
	if (vcRenderTextureStageStates(3) != eax)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(4) != eax)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(4) = eax;
	}
	if (vcRenderTextureStageStates(5) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(5) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(5) = ebx;
	}
	if (vcRenderTextureStageStates(44) != ecx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(44) = ecx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(44) = ecx;
	}
	if (vcRenderTextureStageStates(48) != ecx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(48) = ecx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(48) = ecx;
	}
	VertexShaderSetCurrent(0x104u);
	x86_call(D3DDevice_SetTexture, 0x00118C65u, 2, ebx, MEM32(esi + 4u));
	x86_call(D3DDevice_DrawVerticesUP, 0x00118C74u, 4, 6u, 4u, esi + 8u, 0x18u);
	x86_call(D3DDevice_Swap, 0x00118C7Au, 1, ebx);
	x86_call(BinkNextFrame, 0x00118C82u, 1, MEM32(esi));
	ecx = MEM32(esi);
	g_esp = g_esp + 8u;
}

/* Writes where a movie is: the data's folder, the platform's, vcMovie and the name. */
void vcMoviePath(uint32_t buffer, uint32_t name)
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
		return;
	}
	name_3 = name_2;
	result = vcGetPlatformName();
	result_2 = result;
	data_dir = vcGetDataDir();
	x86_call(crt_sprintf, 0x00140754u, 5, buffer, FormatMoviePath_VA, data_dir, result_2, name_3);
}

void MovieSkipPressed_entry(void)
{
	g_eax = MovieSkipPressed(ARG32(0));
	g_esp += 4u;
}

void MoviePlay_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MoviePlay(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void vcMovieOpen_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMovieOpen(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMovieClose_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMovieClose(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMovieDrawFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMovieDrawFrame(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMoviePath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMoviePath(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
