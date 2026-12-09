/**
 *    Name:        engine/vcSound.c
 *    Description: the engine's vcSound class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Passes its two pointer arguments straight to SpeechIsLoaded. */
void SpeechIsLoadedThunk(uint32_t *p_eax, uint32_t *p_ecx)
{
	SpeechIsLoaded(p_eax, p_ecx);
}

/* Returns the result of SpeechIsPlaying. */
uint32_t SpeechIsPlayingThunk(void)
{
	return SpeechIsPlaying();
}

/* Opens the effects image file at 0x1A8A3C with xapi_CreateFileA, seeks and reads it with xapi_ReadFile
   into crt_malloc memory, hands the data to IDirectSound_DownloadEffectsImage, then crt_free's it and
   closes the handle with xapi_CloseHandle. */
void DirectSoundLoadEffectsImageFile(void)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ptr = 0, size = 0;

	arg5 = 0u;
	arg4 = 3u;
	arg3 = 0u;
	arg2 = 0u;
	arg1 = 0x80000000u;
	arg0 = DirectSoundEffectsImagePath_VA;
	g_esp = g_esp - 0x10u;
	x86_call(xapi_CreateFileA, 0x0010C68Du, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	eax = g_eax;
	edx = g_edx;
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	arg3 = 2u;
	arg2 = 0u;
	arg1 = 0u;
	arg0 = edi;
	g_edx = edx;
	x86_call(xapi_SetFilePointer, 0x0010C6A9u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx = g_edx;
	arg3 = 0u;
	arg2 = 0u;
	arg1 = 0u;
	arg0 = edi;
	ebx = eax;
	g_edx = edx;
	x86_call(xapi_SetFilePointer, 0x0010C6B7u, 4, arg0, arg1, arg2, arg3);
	ignored = g_eax;
	edx = g_edx;
	size = ebx;
	g_edx = edx;
	x86_call(crt_malloc, 0x0010C6BDu, 1, size);
	eax = g_eax;
	edx = g_edx;
	esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	arg4 = 0u;
	arg3 = g_esp;
	arg2 = ebx;
	arg1 = esi;
	arg0 = edi;
	x86_call(xapi_ReadFile, 0x0010C6D5u, 5, arg0, arg1, arg2, arg3, arg4);
	eax = g_eax;
	edx = g_edx;
	if (eax == 0u)
	{
		ptr = esi;
		g_edx = edx;
		x86_call(crt_free, 0x0010C6DFu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		handle = edi;
		x86_call(xapi_CloseHandle, 0x0010C6E8u, 1, handle);
		ignored = g_eax;
		ignored_3 = g_edx;
		g_esp = g_esp + 0x10u;
		return;
	}
	arg4 = g_esp + 4u;
	edx = g_esp + 8u;
	arg3 = edx;
	arg2 = ebx;
	arg1 = esi;
	arg0 = DirectSound;
	MEM32(g_esp + 8u) = 0xFFFFFFFFu;
	MEM32(g_esp + 0xCu) = 1u;
	g_edx = edx;
	x86_call(IDirectSound_DownloadEffectsImage, 0x0010C718u, 5, arg0, arg1, arg2, arg3, arg4);
	edx = g_edx;
	ptr = esi;
	g_edx = edx;
	x86_call(crt_free, 0x0010C720u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	handle = edi;
	x86_call(xapi_CloseHandle, 0x0010C729u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_edx;
	g_esp = g_esp + 0x10u;
}

/* Creates the speech's streaming buffer (XADPCM, 44100 Hz) into SpeechStreamBuffer. */
void SpeechStreamCreateBuffer(void)
{
	uint32_t arg0 = 0, arg1 = 0, ecx = 0, edx = 0;

	g_esp = g_esp - 0x2Cu;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	x86_rep_stos32(g_esp + 0x14u, 0u, 6u);
	arg1 = SpeechStreamBuffer_VA;
	edx = g_esp + 0x14u;
	MEM32(g_esp + 0x10u) = 0u;
	ecx = g_esp;
	arg0 = edx;
	MEM16(g_esp) = 0x69u;
	MEM16(g_esp + 2u) = 1u;
	MEM32(g_esp + 4u) = 0xAC44u;
	MEM16(g_esp + 0xCu) = 0x24u;
	MEM32(g_esp + 8u) = 0x60E6u;
	MEM16(g_esp + 0xEu) = 4u;
	MEM16(g_esp + 0x10u) = 2u;
	MEM16(g_esp + 0x12u) = 0x40u;
	MEM32(g_esp + 0x14u) = 0x18u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = ecx;
	MEM32(g_esp + 0x18u) = 0x180u;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(DirectSoundCreateBuffer, 0x0010C7CAu, 2, arg0, arg1);
	edx = g_edx;
	g_esp = g_esp + 0x2Cu;
}

/* Creates a DirectSound buffer sized from arg0 with DirectSoundCreateBuffer and, when a distance is
   given, configures it with IDirectSoundBuffer_SetI3DL2Source, IDirectSoundBuffer_SetMinDistance and
   IDirectSoundBuffer_SetMaxDistance. */
uint32_t DirectSoundCreatePositionalBuffer(uint16_t channels, uint32_t sample_rate, uint32_t positional)
{
	uint32_t carry = 0;
	uint16_t eax = 0;
	uint32_t apply_mode = 0, arg0 = 0, arg1 = 0, arg2 = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, max_distance = 0, min_distance = 0, sample_rate_2 = 0, sound_buffer = 0;
	uint32_t saved_positional = 0;

	g_esp = g_esp - 0x54u;
	saved_positional = positional;
	sample_rate_2 = sample_rate;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	eax = (uint16_t)channels;
	MEM16(g_esp + 6u) = eax;
	eax = (uint16_t)((eax * 9u) << 2);
	MEM32(g_esp + 8u) = sample_rate_2;
	MEM16(g_esp + 0x10u) = eax;
	x86_rep_stos32(g_esp + 0x18u, 0u, 6u);
	edi = saved_positional;
	edx = ((uint16_t)eax * sample_rate_2) >> 6;
	esi = 0u;
	ecx = edi;
	carry = ecx != 0u;
	ecx = 0u - ecx;
	MEM32(g_esp + 0xCu) = edx;
	edx = g_esp;
	MEM32(g_esp + 0x24u) = g_esp + 4u;
	arg1 = edx;
	arg0 = g_esp + 0x18u;
	MEM32(g_esp) = 0u;
	MEM16(g_esp + 4u) = 0x69u;
	MEM16(g_esp + 0x12u) = 4u;
	MEM16(g_esp + 0x14u) = 2u;
	MEM16(g_esp + 0x16u) = 0x40u;
	MEM32(g_esp + 0x18u) = 0x18u;
	MEM32(g_esp + 0x20u) = 0u;
	ecx = ((ecx - ecx - carry) & 0x10u) + 0x80u;
	MEM32(g_esp + 0x1Cu) = ecx;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(DirectSoundCreateBuffer, 0x0010C87Du, 2, arg0, arg1);
	edx = g_edx;
	if (edi != 0u)
	{
		arg2 = esi;
		arg1 = g_esp + 0x30u;
		arg0 = MEM32(g_esp);
		MEM32(g_esp + 0x30u) = esi;
		MEM32(g_esp + 0x34u) = esi;
		MEM32(g_esp + 0x38u) = 0xFFFFD8F0u;
		MEM32(g_esp + 0x3Cu) = 0xFFFFD8F0u;
		MEM32(g_esp + 0x40u) = esi;
		MEM32(g_esp + 0x44u) = esi;
		MEM32(g_esp + 0x48u) = esi;
		MEM32(g_esp + 0x4Cu) = esi;
		MEM32(g_esp + 0x50u) = esi;
		x86_call(IDirectSoundBuffer_SetI3DL2Source, 0x0010C8BAu, 3, arg0, arg1, arg2);
		apply_mode = 1u;
		min_distance = 0x42C80000u;
		sound_buffer = MEM32(g_esp);
		x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010C8CBu, 3, sound_buffer, min_distance, apply_mode);
		apply_mode = 1u;
		max_distance = 0x43FA0000u;
		sound_buffer = MEM32(g_esp);
		x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010C8DCu, 3, sound_buffer, max_distance, apply_mode);
	}
	eax_2 = MEM32(g_esp);
	g_esp = g_esp + 0x54u;
	return eax_2;
}

/* Walks the buffer table from 0x239754 to 0x23A154 clearing each entry with
   IDirectSoundBuffer_SetBufferData and IDirectSoundBuffer_Release, then releases the buffer at 0x227708. */
uint32_t DirectSoundReleaseBuffers(uint32_t edx)
{
	uint32_t buffer_bytes = 0, buffer_data = 0, eax = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, sound_buffer = 0;

	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			buffer_bytes = 0u;
			buffer_data = 0u;
			sound_buffer = eax;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010C907u, 3, sound_buffer, buffer_data, buffer_bytes);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			sound_buffer = MEM32(esi);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Release, 0x0010C90Fu, 1, sound_buffer);
			edx = g_edx;
		}
		edi = esi - 0x14u;
		eax = 0u;
		esi += 0x28u;
		x86_rep_stos32(edi, 0u, 0xAu);
	} while ((int32_t)esi < 0x23A154);
	buffer_bytes = eax;
	buffer_data = eax;
	sound_buffer = SpeechStreamBuffer;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x0010C934u, 3, sound_buffer, buffer_data, buffer_bytes);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = SpeechStreamBuffer;
	sound_buffer = edx_2;
	g_edx = edx_2;
	x86_call(IDirectSoundBuffer_Release, 0x0010C940u, 1, sound_buffer);
	edx_2 = g_edx;
	return edx_2;
}

/* Lowers the 64 voices to the volume of 0.45 of the master (SoundSystemApplyMasterVolume gives them
   0.75) while a spoken line plays, and stops the fade back (SoundFadeStepsLeft -1). */
uint32_t SoundVoicesDuck(void)
{
	uint32_t edi = 0, edx = 0, esi = 0, ignored = 0, sound_buffer = 0, volume = 0;
	uint64_t t1 = 0;
	double f0 = 0;

	f0 = x87_round(1.0 - x87_round((double)SoundMasterVolumeApplied * 0.45000002f));
	t1 = x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	edx = t1 >> 32;
	edi = 0xFFFFD8F0u - t1;
	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		volume = edi;
		sound_buffer = MEM32(esi);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetVolume, 0x0010C999u, 2, sound_buffer, volume);
		ignored = g_eax;
		edx = g_edx;
		esi += 0x28u;
	} while ((int32_t)esi < 0x23A154);
	SoundFadeStepsLeft = 0xFFFFFFFFu;
	return edx;
}

/* Fades every sound buffer in the 0x239754 array by calling IDirectSoundBuffer_SetVolume while the
   global fade counter 0x1B8160 is non-negative, then for each buffer whose IDirectSoundBuffer_GetStatus
   shows it stopped, releases it with IDirectSoundBuffer_SetBufferData and vcObjectRelease. */
void SoundFadeAndReleaseBuffers(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg0 = 0, arg1 = 0, buffer_bytes = 0, buffer_data = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, sound_buffer = 0, volume = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_ecx;
	eax = SoundFadeStepsLeft;
	ebx = 0u;
	if ((int32_t)eax >= 0)
	{
		f0 = x87_round(1.0 - x87_round(x87_round(x87_round(1.0 - x87_round(x87_round((double)(int32_t)SoundFadeStepsLeft * 0.06666667f) * 0.4f)) * (double)SoundMasterVolumeApplied) * 0.75));
		edi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
		esi = 0u;
		do
		{
			volume = edi;
			sound_buffer = MEM32(esi + SoundVoice_buffer_VA(SoundVoices_VA));
			x86_call(IDirectSoundBuffer_SetVolume, 0x0010CA2Du, 2, sound_buffer, volume);
			eax = g_eax;
			ignored = g_edx;
			esi += 0x28u;
		} while (esi < 0xA00u);
		SoundFadeStepsLeft = SoundFadeStepsLeft - 1u;
	}
	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	edi = 0x40u;
	do
	{
		if (MEM32(esi - 0x10u) == ebx && MEM32(esi - 0xCu) == ebx)
		{
			edx = MEM32(esi);
			arg1 = g_esp;
			arg0 = edx;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_GetStatus, 0x0010CA5Fu, 2, arg0, arg1);
			eax = g_eax;
			edx = g_edx;
			if (eax == 0u && (MEM8(g_esp) & 5u) == 0u)
			{
				buffer_bytes = ebx;
				buffer_data = ebx;
				sound_buffer = MEM32(esi);
				g_edx = edx;
				x86_call(IDirectSoundBuffer_SetBufferData, 0x0010CA74u, 3, sound_buffer, buffer_data, buffer_bytes);
				eax = g_eax;
				ignored_2 = g_ecx;
				edx = g_edx;
				t1 = MEM32(esi + 4u);
				MEM32(esi - 0x10u) = 1u;
				if (t1 == ebx)
				{
					handle = MEM32(esi - 8u);
					g_eax = eax;
					x86_call(vcObjectRelease_entry, 0x0010CA89u, 1, handle);
					eax = g_eax;
					ignored_2 = g_ecx;
					ignored = g_edx;
				}
				MEM32(esi - 8u) = ebx;
				MEM32(esi + 4u) = ebx;
			}
		}
		t2 = edi;
		edi = t2 - 1u;
		esi += 0x28u;
	} while (t2 != 1u);
	*p_ecx = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Picks, in the vcSnd's range of voices (stereo 0 to 7; mono 8 to 15, or 16 to 63 for a positional one),
   the one started longest ago that is neither looping nor paused; -1 for none. */
void SoundVoiceFindOldest(uint32_t positional, uint32_t *p_eax, uint32_t *p_snd, uint32_t *p_edx)
{
	uint32_t snd = *p_snd;
	uint32_t ebx = 0, edi = 0, edx = 0, esi = 0;

	ebx = *p_eax;
	*p_eax = 0xFFFFFFFFu;
	if ((MEM8(vcSnd_flags_VA(snd)) & 1u) == 0u)
	{
		snd = 0u;
		edi = 7u;
	}
	else if (positional == 0u)
	{
		snd = 8u;
		edi = 0xFu;
	}
	else
	{
		snd = 0x10u;
		edi = 0x3Fu;
	}
	edx = snd * 5u * 8u + SoundVoices_VA;
	if (edi < snd)
	{
		*p_snd = snd;
		*p_edx = edx;
		return;
	}
	edx += 0x24u;
	do
	{
		esi = MEM32(edx);
		if (esi < ebx && MEM32(edx - 0xCu) == 0u && MEM32(edx - 0x1Cu) == 0u)
		{
			*p_eax = snd;
			ebx = esi;
		}
		snd++;
		edx += 0x28u;
	} while (snd <= edi);
	*p_snd = snd;
	*p_edx = edx;
}

/* Picks the first idle voice of the vcSnd's range (stereo 0 to 7; mono 8 to 15, or 16 to 63 for a
   positional one); -1 for none. */
void SoundVoiceFindIdle(uint32_t positional, uint32_t *p_snd, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t snd = *p_snd;

	if ((MEM8(vcSnd_flags_VA(snd)) & 1u) == 0u)
	{
		snd = 0u;
		*p_ecx = 7u;
	}
	else if (positional == 0u)
	{
		snd = 8u;
		*p_ecx = 0xFu;
	}
	else
	{
		snd = 0x10u;
		*p_ecx = 0x3Fu;
	}
	*p_edx = snd * 5u * 8u + SoundVoices_VA;
	if (*p_ecx < snd)
	{
		snd = 0xFFFFFFFFu;
		*p_snd = snd;
		return;
	}
	*p_edx += 4u;
	do
	{
		if (MEM32(*p_edx) != 0u)
		{
			*p_snd = snd;
			return;
		}
		snd++;
		*p_edx += 0x28u;
	} while (snd <= *p_ecx);
	snd = 0xFFFFFFFFu;
	*p_snd = snd;
}

/* Decodes the channel index from the low byte of the handle at arg0+0x10, then stops that channel's
   IDirectSoundBuffer with IDirectSoundBuffer_Stop, rewinds it with IDirectSoundBuffer_SetCurrentPosition
   and marks the slot free (field +4 = 1). */
uint32_t SoundChannelStopBuffer(uint32_t edx, uint32_t sound)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, play_position = 0, sound_buffer = 0;

	eax = vcSound_voice(sound);
	if (eax != 0u)
	{
		esi = (eax & 0xFFu) * 5u;
		ecx = MEM32(esi * 8u + SoundVoices_VA);
		esi = esi * 8u + SoundVoices_VA;
		eax = eax >> 8;
		if (ecx == eax)
		{
			edi = MEM32(esi + 0x14u);
			sound_buffer = edi;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010CC26u, 1, sound_buffer);
			ignored = g_eax;
			edx = g_edx;
			play_position = 0u;
			sound_buffer = edi;
			eax = x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010CC2Eu, 2, sound_buffer, play_position);
			MEM32(esi + 4u) = 1u;
		}
	}
	return eax;
}

/* Whether the line's first read is done (xapi_GetOverlappedResult); 1 with no file open. */
void SpeechStreamIsLoaded(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, ignored = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_ecx;
	eax = SpeechStreamFile;
	if (eax == 0xFFFFFFFFu)
	{
		eax = 1u;
		*p_ecx = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_eax = eax;
		return;
	}
	if ((uint32_t)SpeechStreamFirstReadDone == 0u && (uint32_t)SpeechStreamPaused == 0u)
	{
		arg3 = 0u;
		arg2 = g_esp;
		arg1 = SpeechStreamOverlapped_VA;
		arg0 = eax;
		x86_call(xapi_GetOverlappedResult, 0x0010CC78u, 4, arg0, arg1, arg2, arg3);
		eax = g_eax;
		ignored = g_edx;
		if (eax != 0u)
			SpeechStreamFirstReadDone = 1u;
	}
	eax = SpeechStreamFirstReadDone;
	*p_ecx = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Whether a spoken line is playing (SpeechStreamPlaying). */
uint32_t SpeechStreamIsPlaying(void)
{
	uint32_t eax = 0;

	eax = SpeechStreamPlaying;
	return eax;
}

/* With a line open, ducks the other voices (SoundVoicesDuck) and plays its buffer, looped while there
   are bytes left to read. */
void SpeechStreamPlay(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, esi = 0, ignored = 0, play_flags = 0, reserved = 0, reserved_2 = 0, sound_buffer = 0;

	eax = SpeechStreamFile;
	esi = 0u;
	if (eax == 0xFFFFFFFFu)
	{
		*p_eax = eax;
		return;
	}
	eax = SpeechStreamBytesLeft;
	SpeechStreamPlaying = 1u;
	if ((int32_t)eax > 0)
		esi = 1u;
	SoundVoicesDuck();
	play_flags = esi;
	reserved_2 = 0u;
	reserved = 0u;
	sound_buffer = SpeechStreamBuffer;
	x86_call(IDirectSoundBuffer_Play, 0x0010CCDAu, 4, sound_buffer, reserved, reserved_2, play_flags);
	eax = g_eax;
	*p_ecx = g_ecx;
	ignored = g_edx;
	*p_eax = eax;
}

/* Stops the speech's buffer and closes its file, and starts the 15 steps that bring the other voices
   back from the duck (SoundFadeStepsLeft); one not playing yet only has its read cancelled and its file
   closed. */
void SpeechStreamClose(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, file_handle = 0, handle = 0, ignored = 0, play_position = 0, sound_buffer = 0;

	eax = SpeechStreamFile;
	if (eax == 0xFFFFFFFFu)
	{
		*p_eax = eax;
		return;
	}
	if ((uint32_t)SpeechStreamPlaying == 0u)
	{
		file_handle = eax;
		x86_call(xapi_CancelIo, 0x0010CD2Bu, 1, file_handle);
		handle = SpeechStreamFile;
		x86_call(xapi_CloseHandle, 0x0010CD36u, 1, handle);
		eax = g_eax;
		*p_edx = g_edx;
	}
	else
	{
		sound_buffer = SpeechStreamBuffer;
		g_edx = *p_edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010CCFFu, 1, sound_buffer);
		ignored = g_eax;
		*p_edx = g_edx;
		play_position = 0u;
		sound_buffer = SpeechStreamBuffer;
		ignored = x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010CD0Du, 2, sound_buffer, play_position);
		handle = SpeechStreamFile;
		x86_call(xapi_CloseHandle, 0x0010CD19u, 1, handle);
		eax = g_eax;
		*p_edx = g_edx;
		SoundFadeStepsLeft = 0xFu;
	}
	SpeechStreamFile = 0xFFFFFFFFu;
	SpeechStreamPlaying = 0u;
	SpeechStreamPaused = 0u;
	*p_eax = eax;
}

/* Once a SoundUpdate while a line plays: reads the next 0x9000 bytes into the half of SpeechStreamData
   the buffer has left, sets the play region on the last chunk and closes the stream when it has played. */
void SpeechStreamRefill(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t zero = 0, carry = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, play_flags = 0, play_length = 0, play_start = 0, reserved = 0, reserved_2 = 0, sound_buffer = 0;
	uint32_t stack_1C = 0;
	uint32_t t1 = 0;

	*p_eax = SpeechStreamPaused;
	g_esp = g_esp - 0xCu;
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_eax = SpeechStreamPlaying;
	if (*p_eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_edx = SpeechStreamBuffer;
	arg2 = g_esp + 8u;
	arg1 = g_esp;
	arg0 = *p_edx;
	g_edx = *p_edx;
	x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x0010CD94u, 3, arg0, arg1, arg2);
	ignored = g_eax;
	*p_edx = g_edx;
	arg1 = g_esp + 4u;
	arg0 = SpeechStreamBuffer;
	g_edx = *p_edx;
	x86_call(IDirectSoundBuffer_GetStatus, 0x0010CDA5u, 2, arg0, arg1);
	ignored = g_eax;
	*p_edx = g_edx;
	if (MEM32(g_esp + 4u) == 0u)
	{
		g_esp = g_esp + 0xCu;
		SpeechStreamClose(p_eax, p_edx);
		return;
	}
	*p_edx = SpeechStreamBytesLeft;
	*p_eax = MEM32(g_esp);
	if ((int32_t)*p_edx <= 0)
	{
		ecx = SpeechStreamEndOffset;
		if (ecx <= *p_eax && *p_eax < 0x9000u)
		{
			g_esp = g_esp + 0xCu;
			SpeechStreamClose(p_eax, p_edx);
			return;
		}
		if ((int32_t)ecx < 0 || *p_eax >= 0x9000u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		*p_edx = SpeechStreamBuffer;
		play_flags = 0u;
		reserved_2 = 0u;
		reserved = 0u;
		sound_buffer = *p_edx;
		g_edx = *p_edx;
		x86_call(IDirectSoundBuffer_Play, 0x0010CF06u, 4, sound_buffer, reserved, reserved_2, play_flags);
		ignored = g_eax;
		ignored_3 = g_ecx;
		*p_edx = g_edx;
		play_length = SpeechStreamEndOffset;
		play_start = 0u;
		sound_buffer = SpeechStreamBuffer;
		g_edx = *p_edx;
		x86_call(IDirectSoundBuffer_SetPlayRegion, 0x0010CF1Au, 3, sound_buffer, play_start, play_length);
		*p_eax = g_eax;
		*p_edx = g_edx;
		SpeechStreamEndOffset = 0xFFFFFFFFu;
		g_esp = g_esp + 0xCu;
		return;
	}
	carry = *p_eax < 0x9000u;
	ecx = SpeechStreamRefillToggle;
	if (*p_eax <= 0x9000u)
	{
		if (carry == 0u || ecx != 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		esi = SpeechStreamData_VA + 0x9000u;
	}
	else if (ecx != 0u)
		esi = SpeechStreamData_VA;
	else
	{
		carry = *p_eax < 0x9000u;
		if (carry == 0u || ecx != 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		esi = SpeechStreamData_VA + 0x9000u;
	}
	t1 = *p_edx;
	SpeechOverlapped_offset(SpeechStreamOverlapped_VA) = SpeechStreamFileOffset;
	if ((int32_t)t1 > 0x9000)
	{
		arg4 = SpeechStreamOverlapped_VA;
		arg3 = 0u;
		arg2 = 0x9000u;
		arg1 = esi;
		arg0 = SpeechStreamFile;
		x86_call(xapi_ReadFile, 0x0010CE9Eu, 5, arg0, arg1, arg2, arg3, arg4);
		ignored = g_eax;
		ignored_2 = g_edx;
		SpeechStreamFileOffset = SpeechStreamFileOffset + 0x9000u;
		*p_edx = SpeechStreamRefillToggle;
		zero = *p_edx == 0u;
		*p_eax = SpeechStreamBytesLeft - 0x9000u;
		SpeechStreamBytesLeft = *p_eax;
		SpeechStreamRefillToggle = zero;
		g_esp = g_esp + 0xCu;
		return;
	}
	stack_1C = 0u;
	x86_rep_stos32(esi, 0u, 0x2400u);
	arg1 = esi;
	arg0 = SpeechStreamFile;
	arg2 = 0x9000u;
	arg3 = stack_1C;
	arg4 = SpeechStreamOverlapped_VA;
	x86_call(xapi_ReadFile, 0x0010CE2Cu, 5, arg0, arg1, arg2, arg3, arg4);
	ignored = g_eax;
	ignored_2 = g_edx;
	*p_eax = SpeechStreamRefillToggle;
	SpeechStreamEndOffset = SpeechStreamBytesLeft - SpeechStreamData_VA + esi;
	if (*p_eax != 0u)
	{
		*p_edx = SpeechStreamRefillToggle;
		zero = *p_edx == 0u;
		*p_eax = SpeechStreamBytesLeft - 0x9000u;
		SpeechStreamBytesLeft = *p_eax;
		SpeechStreamRefillToggle = zero;
		g_esp = g_esp + 0xCu;
		return;
	}
	play_flags = 0u;
	reserved_2 = 0u;
	reserved = 0u;
	sound_buffer = SpeechStreamBuffer;
	x86_call(IDirectSoundBuffer_Play, 0x0010CE5Cu, 4, sound_buffer, reserved, reserved_2, play_flags);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	play_length = SpeechStreamEndOffset;
	play_start = 0u;
	sound_buffer = SpeechStreamBuffer;
	x86_call(IDirectSoundBuffer_SetPlayRegion, 0x0010CE70u, 3, sound_buffer, play_start, play_length);
	ignored = g_eax;
	ignored_2 = g_edx;
	SpeechStreamEndOffset = 0xFFFFFFFFu;
	*p_edx = SpeechStreamRefillToggle;
	zero = *p_edx == 0u;
	*p_eax = SpeechStreamBytesLeft - 0x9000u;
	SpeechStreamBytesLeft = *p_eax;
	SpeechStreamRefillToggle = zero;
	g_esp = g_esp + 0xCu;
}

/* Pauses the sound: stops the 64 voices and the speech's buffer, marking them paused for
   SoundSystemRestartBuffers. */
void SoundStopAllVoices(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t ebx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, sound_buffer = 0, volume = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	ebx = 1u;
	SoundsSuspended = 1u;
	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	edi = 0x40u;
	do
	{
		if (MEM32(esi - 0x10u) == 0u)
		{
			sound_buffer = MEM32(esi);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010CFB7u, 1, sound_buffer);
			ignored = g_eax;
			edx = g_edx;
			MEM32(esi - 0xCu) = ebx;
		}
		t1 = edi;
		edi = t1 - 1u;
		esi += 0x28u;
	} while (t1 != 1u);
	if (SpeechStreamFile != 0xFFFFFFFFu)
	{
		sound_buffer = SpeechStreamBuffer;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010CFD5u, 1, sound_buffer);
		ignored = g_eax;
		edx = g_edx;
		SpeechStreamPaused = ebx;
	}
	f0 = x87_round(1.0 - x87_round((double)SoundMasterVolumeApplied * 0.75));
	edi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		edx_2 = MEM32(esi);
		volume = edi;
		sound_buffer = edx_2;
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_SetVolume, 0x0010D01Bu, 2, sound_buffer, volume);
		*p_eax = g_eax;
		edx_2 = g_edx;
		esi += 0x28u;
	} while ((int32_t)esi < 0x23A154);
	SoundFadeStepsLeft = 0xFFFFFFFFu;
	*p_edx = edx_2;
}

/* After SoundStopAllVoices: with arg0 0 plays the paused voices and the speech again; with 1 releases
   the voices that do not loop and closes the speech (SpeechStreamClose). */
void SoundSystemRestartBuffers(uint32_t release, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t buffer_bytes = 0, buffer_data = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, play_flags = 0, release_2 = 0, reserved = 0, reserved_2 = 0, sound_buffer = 0;
	uint32_t saved_edi = 0, saved_edi_2 = 0;
	uint32_t t1 = 0;

	release_2 = release;
	edi = 0u;
	SoundsSuspended = 0u;
	esi = SoundVoice_sound_VA(SoundVoices_VA);
	ebx = 0x40u;
	do
	{
		if (MEM32(esi - 4u) != edi)
		{
			saved_edi = edi;
			saved_edi_2 = edi;
			if (release_2 == edi || MEM32(esi + 0xCu) != edi)
			{
				reserved = edi;
				sound_buffer = MEM32(esi + 8u);
				reserved_2 = saved_edi_2;
				play_flags = saved_edi;
				g_edx = edx;
				x86_call(IDirectSoundBuffer_Play, 0x0010D099u, 4, sound_buffer, reserved, reserved_2, play_flags);
				ignored = g_eax;
				ignored_2 = g_ecx;
				edx = g_edx;
			}
			else
			{
				sound_buffer = MEM32(esi + 8u);
				buffer_data = saved_edi_2;
				buffer_bytes = saved_edi;
				g_edx = edx;
				x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D079u, 3, sound_buffer, buffer_data, buffer_bytes);
				ignored = g_eax;
				ignored_2 = g_ecx;
				edx = g_edx;
				edx = MEM32(esi);
				handle = edx;
				MEM32(esi - 8u) = 1u;
				g_edx = edx;
				x86_call(vcObjectRelease_entry, 0x0010D088u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				edx = g_edx;
				MEM32(esi) = edi;
			}
		}
		MEM32(esi - 4u) = edi;
		t1 = ebx;
		ebx = t1 - 1u;
		esi += 0x28u;
	} while (t1 != 1u);
	if (release_2 != edi)
	{
		*p_edx = edx;
		SpeechStreamClose(p_eax, p_edx);
		return;
	}
	*p_eax = SpeechStreamFile;
	esi = 0u;
	if (*p_eax == 0xFFFFFFFFu)
	{
		*p_edx = edx;
		return;
	}
	if ((int32_t)edi < SpeechStreamBytesLeft || (int32_t)edi < SpeechStreamEndOffset)
		esi = 1u;
	edx = SoundVoicesDuck();
	play_flags = esi;
	reserved_2 = edi;
	reserved = edi;
	sound_buffer = SpeechStreamBuffer;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Play, 0x0010D0E4u, 4, sound_buffer, reserved, reserved_2, play_flags);
	*p_eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	SpeechStreamPaused = edi;
	*p_edx = edx;
}

/* The voice a vcSnd is to play on: an idle one of its range (SoundVoiceFindIdle), else the oldest
   (SoundVoiceFindOldest); -1 for none. */
void SoundVoiceChoose(uint32_t ebx, uint32_t time, uint32_t *p_eax, uint32_t *p_sound, uint32_t *p_edx)
{
	uint32_t eax = 0, edi = 0, positional = 0, snd = 0;
	uint32_t saved_time = 0;

	saved_time = time;
	snd = vcSound_snd(*p_sound);
	if (snd == vcObjectCacheHandle)
	{
		edi = vcObjectCacheData;
		positional = ebx;
		eax = edi;
		SoundVoiceFindIdle(positional, &eax, p_sound, p_edx);
		if (eax == 0xFFFFFFFFu)
		{
			eax = saved_time;
			positional = ebx;
			*p_sound = edi;
			SoundVoiceFindOldest(positional, &eax, p_sound, p_edx);
		}
		*p_eax = eax;
		return;
	}
	if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		positional = ebx;
		eax = edi;
		SoundVoiceFindIdle(positional, &eax, p_sound, p_edx);
		if (eax == 0xFFFFFFFFu)
		{
			eax = saved_time;
			positional = ebx;
			*p_sound = edi;
			SoundVoiceFindOldest(positional, &eax, p_sound, p_edx);
		}
		*p_eax = eax;
		return;
	}
	vcObjectCacheHandle = snd;
	eax = MEM32((snd & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(snd >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edi = eax;
	positional = ebx;
	eax = edi;
	SoundVoiceFindIdle(positional, &eax, p_sound, p_edx);
	if (eax == 0xFFFFFFFFu)
	{
		eax = saved_time;
		positional = ebx;
		*p_sound = edi;
		SoundVoiceFindOldest(positional, &eax, p_sound, p_edx);
	}
	*p_eax = eax;
}

/* Keeps the master volume (SoundMasterVolumeApplied) and gives the 64 voices the volume of 0.75 of it
   and the speech's buffer that of the whole. */
void SoundSystemApplyMasterVolume(uint32_t volume, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, sound_buffer = 0, volume_2 = 0;
	uint32_t saved_volume = 0;
	double f0 = 0;

	saved_volume = volume;
	f0 = x87_round(1.0 - x87_round(x87_float(volume) * 0.75));
	edi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	SoundMasterVolumeApplied_BITS = volume;
	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		volume_2 = edi;
		sound_buffer = MEM32(esi);
		x86_call(IDirectSoundBuffer_SetVolume, 0x0010D1B9u, 2, sound_buffer, volume_2);
		ignored = g_eax;
		ignored_2 = g_edx;
		esi += 0x28u;
	} while ((int32_t)esi < 0x23A154);
	f0 = x87_round(1.0 - x87_float(saved_volume));
	edx = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	volume_2 = edx;
	sound_buffer = SpeechStreamBuffer;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetVolume, 0x0010D1FAu, 2, sound_buffer, volume_2);
	*p_eax = g_eax;
	edx = g_edx;
	*p_edx = edx;
}

/* Plays a vcSnd once on the voice SoundVoiceChoose gives, taking a reference on it. Hands back the
   voice's number with its play count above it (SoundVoice.play_count), 0 when it cannot. */
void SoundVoicePlayOnce(uint32_t sound, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t buffer_bytes = 0, buffer_data = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, play_flags = 0, play_position = 0, reserved = 0, reserved_2 = 0, snd = 0, snd_2 = 0, sound_buffer = 0, time = 0;
	uint32_t saved_eax = 0, stack = 0, saved_sound = 0;

	saved_sound = sound;
	*p_ecx = sound;
	snd = vcSound_snd(*p_ecx);
	if (snd != vcObjectCacheHandle)
	{
		if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = snd;
			eax = MEM32((snd & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(snd >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack = eax;
		}
	}
	else
		stack = vcObjectCacheData;
	eax = vcGameTime;
	time = eax;
	ebx = 0u;
	saved_eax = eax;
	SoundVoiceChoose(ebx, time, &eax, p_ecx, &edx);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	esi = edi * 5u;
	ebx = MEM32(esi * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
	esi = esi * 8u + SoundVoices_VA;
	ebp = 0u;
	if (ebx == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	if (MEM32(esi + 0xCu) != ebp)
	{
		sound_buffer = ebx;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010D2A8u, 1, sound_buffer);
		ignored = g_eax;
		edx = g_edx;
		buffer_bytes = ebp;
		buffer_data = ebp;
		sound_buffer = MEM32(esi + 0x14u);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D2B3u, 3, sound_buffer, buffer_data, buffer_bytes);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		if (MEM32(esi + 0x18u) == ebp)
		{
			handle = MEM32(esi + 0xCu);
			x86_call(vcObjectRelease_entry, 0x0010D2C1u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
		}
		MEM32(esi + 0xCu) = ebp;
		MEM32(esi) = ebp;
		MEM32(esi + 0x18u) = ebp;
		MEM32(esi + 8u) = ebp;
	}
	eax = stack;
	edx = MEM32(eax + 0x1Cu);
	buffer_bytes = edx;
	buffer_data = MEM32(eax + 0x20u);
	sound_buffer = ebx;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D2E1u, 3, sound_buffer, buffer_data, buffer_bytes);
	eax = g_eax;
	*p_ecx = g_ecx;
	edx = g_edx;
	if (eax != 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	play_position = ebp;
	sound_buffer = ebx;
	ignored = x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010D2ECu, 2, sound_buffer, play_position);
	play_flags = ebp;
	reserved_2 = ebp;
	reserved = ebp;
	sound_buffer = ebx;
	x86_call(IDirectSoundBuffer_Play, 0x0010D2F5u, 4, sound_buffer, reserved, reserved_2, play_flags);
	eax = g_eax;
	*p_ecx = g_ecx;
	ignored_3 = g_edx;
	if (eax != 0u)
	{
		MEM32(esi + 4u) = 1u;
		MEM32(esi + 0xCu) = ebp;
		MEM32(esi + 0x18u) = ebp;
		eax = 0u;
		*p_eax = eax;
		return;
	}
	MEM32(esi + 4u) = ebp;
	snd_2 = vcSound_snd(saved_sound);
	MEM32(esi + 0x24u) = saved_eax;
	*p_ecx = snd_2;
	MEM32(esi) = MEM32(esi) + 1u;
	handle = *p_ecx;
	MEM32(esi + 0xCu) = snd_2;
	MEM8(esi + 3u) = 0u;
	MEM32(esi + 0x18u) = ebp;
	g_ecx = *p_ecx;
	x86_call(vcObjectAddRef_entry, 0x0010D320u, 1, handle);
	ignored = g_eax;
	*p_ecx = g_ecx;
	ignored_3 = g_edx;
	eax = (MEM32(esi) << 8) | (edi & 0xFFu);
	*p_eax = eax;
}

/* A jump to SoundVoicePlayOnce. */
void SoundVoicePlayOnceThunk(uint32_t sound, uint32_t *p_eax, uint32_t *p_ecx)
{
	SoundVoicePlayOnce(sound, p_eax, p_ecx);
}

/* Plays a vcSnd looped on the voice SoundVoiceChoose gives (SoundVoice.looping), as SoundVoicePlayOnce
   does once. */
uint32_t SoundVoicePlayLooped(uint32_t sound)
{
	uint32_t buffer_bytes = 0, buffer_data = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, play_flags = 0, play_position = 0, reserved = 0, reserved_2 = 0, snd = 0, snd_2 = 0, sound_buffer = 0, time = 0, vc_sound = 0;
	uint32_t saved_eax = 0, stack = 0, saved_sound = 0;

	saved_sound = sound;
	vc_sound = sound;
	snd_2 = vcSound_snd(vc_sound);
	if (snd_2 != vcObjectCacheHandle)
	{
		if (snd_2 == 0u || (snd_2 & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = snd_2;
			eax = MEM32((snd_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(snd_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack = eax;
		}
	}
	else
		stack = vcObjectCacheData;
	eax = vcGameTime;
	time = eax;
	ebx = 0u;
	saved_eax = eax;
	SoundVoiceChoose(ebx, time, &eax, &vc_sound, &edx);
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	esi = edi * 5u;
	ebx = MEM32(esi * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
	esi = esi * 8u + SoundVoices_VA;
	ebp = 0u;
	if (ebx == 0u)
	{
		eax = 0u;
		return eax;
	}
	if (MEM32(esi + 0xCu) != ebp)
	{
		sound_buffer = ebx;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010D408u, 1, sound_buffer);
		ignored = g_eax;
		edx = g_edx;
		buffer_bytes = ebp;
		buffer_data = ebp;
		sound_buffer = MEM32(esi + 0x14u);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D413u, 3, sound_buffer, buffer_data, buffer_bytes);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		if (MEM32(esi + 0x18u) == ebp)
		{
			handle = MEM32(esi + 0xCu);
			x86_call(vcObjectRelease_entry, 0x0010D421u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
		}
		MEM32(esi + 0xCu) = ebp;
	}
	if (MEM32(esi + 0xCu) != vcSound_snd(saved_sound))
	{
		eax = stack;
		edx = MEM32(eax + 0x20u);
		buffer_bytes = MEM32(eax + 0x1Cu);
		buffer_data = edx;
		sound_buffer = ebx;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D444u, 3, sound_buffer, buffer_data, buffer_bytes);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		if (eax != 0u)
		{
			MEM32(esi + 4u) = 1u;
			MEM32(esi + 0xCu) = ebp;
			MEM32(esi + 0x18u) = ebp;
			eax = 0u;
			return eax;
		}
	}
	if (MEM32(esi + 4u) == ebp)
	{
		play_position = ebp;
		sound_buffer = ebx;
		ignored = x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010D454u, 2, sound_buffer, play_position);
	}
	play_flags = 1u;
	reserved_2 = ebp;
	reserved = ebp;
	sound_buffer = ebx;
	x86_call(IDirectSoundBuffer_Play, 0x0010D45Eu, 4, sound_buffer, reserved, reserved_2, play_flags);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	if (eax != 0u)
	{
		MEM32(esi + 4u) = 1u;
		MEM32(esi + 0xCu) = ebp;
		MEM32(esi + 0x18u) = ebp;
		eax = 0u;
		return eax;
	}
	MEM32(esi + 4u) = ebp;
	snd = vcSound_snd(saved_sound);
	MEM32(esi) = MEM32(esi) + 1u;
	handle = snd;
	MEM32(esi + 0xCu) = snd;
	MEM32(esi + 0x24u) = saved_eax;
	MEM8(esi + 3u) = 0u;
	MEM32(esi + 0x18u) = 1u;
	x86_call(vcObjectAddRef_entry, 0x0010D48Au, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = (MEM32(esi) << 8) | (edi & 0xFFu);
	return eax;
}

/* Updates the sound manager each frame: sets the listener position and orientation with
   IDirectSound_SetPosition and IDirectSound_SetOrientation, stops the buffers of the given sound
   objects, picks free or expired buffer slots for the given sounds, and for each sets the buffer data
   with IDirectSoundBuffer_SetBufferData, min/max distance with IDirectSoundBuffer_SetMinDistance and
   IDirectSoundBuffer_SetMaxDistance, position with IDirectSoundBuffer_SetPosition and starts it with
   IDirectSoundBuffer_Play, then calls IDirectSound_CommitDeferredSettings. */
void SoundSystemUpdate(uint32_t listener, uint32_t ended_count, uint32_t ended_handles, uint32_t started_count, uint32_t started_handles, uint32_t *p_eax, uint32_t *p_edx)
{
	bool L_10D70E = false, L_10D76D = false;
	uint32_t apply_mode = 0, apply_mode_2 = 0, apply_mode_3 = 0, buffer_bytes = 0, buffer_data = 0, direct_sound = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, front_x = 0, front_y = 0, front_z = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_distance = 0, min_distance = 0, play_flags = 0, position_x = 0, position_y = 0, position_z = 0, reserved = 0, reserved_2 = 0, sound_buffer = 0, top_x = 0, top_y = 0, top_z = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_20 = 0, stack_24 = 0, saved_started_handles = 0, saved_started_count = 0, saved_ended_handles = 0, stack_1FFFFC = 0, saved_listener = 0;
	uint32_t t1 = 0;

	saved_listener = listener;
	stack_1FFFFC = ended_count;
	saved_ended_handles = ended_handles;
	saved_started_count = started_count;
	saved_started_handles = started_handles;
	esi = listener;
	apply_mode = 1u;
	position_z = MEM32(esi + 0x30u);
	stack = vcGameTime;
	position_y = MEM32(esi + 0x2Cu);
	position_x = MEM32(esi + 0x28u);
	direct_sound = DirectSound;
	x86_call(IDirectSound_SetPosition, 0x0010D4EEu, 5, direct_sound, position_x, position_y, position_z, apply_mode);
	apply_mode_3 = 1u;
	top_z = MEM32(esi + 0x20u);
	top_y = MEM32(esi + 0x14u);
	top_x = MEM32(esi + 8u);
	front_z = MEM32(esi + 0x24u);
	front_y = MEM32(esi + 0x18u);
	front_x = MEM32(esi + 0xCu);
	direct_sound = DirectSound;
	x86_call(IDirectSound_SetOrientation, 0x0010D514u, 8, direct_sound, front_x, front_y, front_z, top_x, top_y, top_z, apply_mode_3);
	direct_sound = DirectSound;
	x86_call(IDirectSound_CommitDeferredSettings, 0x0010D51Fu, 1, direct_sound);
	ignored = g_eax;
	ignored_2 = g_edx;
	ebp = stack_1FFFFC;
	edx = 0u;
	ebx = 0u;
	if ((int32_t)ebp > 0)
	{
		do
		{
			eax = MEM32(saved_ended_handles + ebx * 4u);
			if (eax != vcObjectCacheHandle)
			{
				if (eax == edx || (eax & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
				}
			}
			else
				eax = vcObjectCacheData;
			eax = MEM32(eax + 0x10u);
			esi = (eax & 0xFFu) * 5u;
			ecx = MEM32(esi * 8u + SoundVoices_VA);
			esi = esi * 8u + SoundVoices_VA;
			if (ecx == eax >> 8)
			{
				edi = MEM32(esi + 0x14u);
				if (edi != edx)
				{
					sound_buffer = edi;
					g_edx = edx;
					x86_call(IDirectSoundBuffer_Stop, 0x0010D5A9u, 1, sound_buffer);
					ignored = g_eax;
					edx = g_edx;
					buffer_bytes = 0u;
					buffer_data = 0u;
					sound_buffer = edi;
					g_edx = edx;
					x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D5B3u, 3, sound_buffer, buffer_data, buffer_bytes);
					ignored = g_eax;
					ignored_3 = g_ecx;
					edx = g_edx;
					MEM32(esi + 0xCu) = 0u;
				}
				edx = 0u;
				MEM32(esi + 4u) = 1u;
				MEM32(esi + 0x18u) = 0u;
				MEM32(esi + 8u) = 0u;
			}
			ebx++;
		} while ((int32_t)ebx < (int32_t)ebp);
		esi = saved_listener;
	}
	stack_8 = edx;
	if ((int32_t)edx < (int32_t)saved_started_count)
	{
		do
		{
			eax = MEM32(saved_started_handles + stack_8 * 4u);
			if (eax != vcObjectCacheHandle)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					edi = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					edi = eax;
				}
			}
			else
				edi = vcObjectCacheData;
			eax = MEM32(edi);
			if (eax != vcObjectCacheHandle)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					stack_1FFFFC = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					stack_1FFFFC = eax;
				}
			}
			else
				stack_1FFFFC = vcObjectCacheData;
			eax = MEM32(edi);
			if (eax != vcObjectCacheHandle)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
				}
			}
			else
				eax = vcObjectCacheData;
			t1 = MEM32(eax) & 1u;
			esi = t1;
			if (t1 == 0u)
			{
				eax = 0u;
				ecx = 7u;
			}
			else
			{
				eax = 0x10u;
				ecx = 0x3Fu;
			}
			edx = eax * 5u * 8u + SoundVoices_VA;
			if (eax <= ecx)
			{
				edx += 4u;
				for (;;)
				{
					if (MEM32(edx) != 0u)
					{
						stack_C = eax;
						L_10D76D = eax != 0xFFFFFFFFu;
						if (!L_10D76D)
							L_10D70E = true;
					}
					if (L_10D76D)
						break;
					if (L_10D70E)
						break;
					edx += 0x28u;
					eax++;
					if (eax <= ecx)
						continue;
					L_10D70E = true;
					break;
				}
			}
			if (!L_10D76D)
			{
				L_10D70E = false;
				ebx = stack;
				ebp = 0xFFFFFFFFu;
				if (esi == 0u)
				{
					eax = 0u;
					esi = 7u;
				}
				else
				{
					eax = 0x10u;
					esi = 0x3Fu;
				}
				ecx = eax * 5u * 8u + SoundVoices_VA;
				if (eax <= esi)
				{
					ecx += 0x24u;
					do
					{
						edx = MEM32(ecx);
						if (edx < ebx && MEM32(ecx - 0xCu) == 0u && MEM32(ecx - 0x1Cu) == 0u)
						{
							ebp = eax;
							ebx = edx;
						}
						ecx += 0x28u;
						eax++;
					} while (eax <= esi);
				}
				stack_C = ebp;
				if (ebp == 0xFFFFFFFFu)
					break;
				eax = ebp;
			}
			L_10D76D = false;
			esi = eax * 5u;
			eax = stack_1FFFFC;
			edx = MEM32(eax + 0x20u);
			ebx = MEM32(esi * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
			buffer_bytes = MEM32(eax + 0x1Cu);
			esi = esi * 8u + SoundVoices_VA;
			buffer_data = edx;
			sound_buffer = ebx;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D790u, 3, sound_buffer, buffer_data, buffer_bytes);
			eax = g_eax;
			ignored_3 = g_ecx;
			edx = g_edx;
			if (eax == 0u)
			{
				if (FLOAT_AT(edi + 0x30u) <= 0.0f)
					MEM32(edi + 0x30u) = 0x40A00000u;
				ebp = MEM8(edi + 0x14u) & 1u;
				if (FLOAT_AT(edi + 0x30u) != FLOAT_AT(esi + 0x1Cu) || FLOAT_AT(edi + 0x34u) != FLOAT_AT(esi + 0x20u))
				{
					stack_20 = 1u;
					if (!(FLOAT_AT(edi + 0x30u) > FLOAT_AT(esi + 0x20u)))
					{
						if (!(FLOAT_AT(edi + 0x34u) < FLOAT_AT(esi + 0x1Cu)))
						{
							max_distance = MEM32(edi + 0x34u);
							sound_buffer = ebx;
							apply_mode_2 = stack_20;
							x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010D820u, 3, sound_buffer, max_distance, apply_mode_2);
							stack_20 = 1u;
							stack_24 = MEM32(edi + 0x30u);
							sound_buffer = ebx;
							min_distance = stack_24;
							apply_mode_2 = stack_20;
							x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010D82Cu, 3, sound_buffer, min_distance, apply_mode_2);
						}
						else
						{
							min_distance = MEM32(edi + 0x30u);
							sound_buffer = ebx;
							apply_mode_2 = stack_20;
							x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010D808u, 3, sound_buffer, min_distance, apply_mode_2);
							apply_mode_2 = 1u;
							max_distance = MEM32(edi + 0x34u);
							sound_buffer = ebx;
							x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010D814u, 3, sound_buffer, max_distance, apply_mode_2);
						}
					}
					else
					{
						max_distance = MEM32(edi + 0x34u);
						sound_buffer = ebx;
						apply_mode_2 = stack_20;
						x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010D7E9u, 3, sound_buffer, max_distance, apply_mode_2);
						stack_20 = 1u;
						stack_24 = MEM32(edi + 0x30u);
						sound_buffer = ebx;
						min_distance = stack_24;
						apply_mode_2 = stack_20;
						x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010D82Cu, 3, sound_buffer, min_distance, apply_mode_2);
					}
				}
				MEM32(esi + 0x20u) = MEM32(edi + 0x34u);
				MEM32(esi + 0x1Cu) = MEM32(edi + 0x30u);
				apply_mode = 1u;
				position_z = MEM32(edi + 0x20u);
				position_y = MEM32(edi + 0x1Cu);
				position_x = MEM32(edi + 0x18u);
				sound_buffer = ebx;
				x86_call(IDirectSoundBuffer_SetPosition, 0x0010D84Cu, 5, sound_buffer, position_x, position_y, position_z, apply_mode);
				play_flags = ebp;
				reserved_2 = 0u;
				reserved = 0u;
				sound_buffer = ebx;
				x86_call(IDirectSoundBuffer_Play, 0x0010D857u, 4, sound_buffer, reserved, reserved_2, play_flags);
				ignored = g_eax;
				ignored_3 = g_ecx;
				ignored_2 = g_edx;
				ecx = MEM32(esi);
				MEM32(esi + 4u) = 0u;
				edx = MEM32(edi);
				MEM32(esi) = ecx + 1u;
				MEM32(esi + 0x24u) = stack;
				MEM8(esi + 3u) = 0u;
				ecx = (MEM32(esi) << 8) | (stack_C & 0xFFu);
				MEM32(esi + 0xCu) = edx;
				MEM32(esi + 0x18u) = ebp;
				MEM32(edi + 0x10u) = ecx;
			}
			eax = stack_8 + 1u;
			stack_8 = eax;
		} while ((int32_t)eax < (int32_t)saved_started_count);
		esi = saved_listener;
	}
	edi = 0u;
	if ((int32_t)MEM32(esi + 0x94u) <= 0)
	{
		direct_sound = DirectSound;
		g_edx = edx;
		x86_call(IDirectSound_CommitDeferredSettings, 0x0010D95Fu, 1, direct_sound);
		eax = g_eax;
		edx = g_edx;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	esi += 0x98u;
	do
	{
		eax = MEM32(esi);
		if (eax != vcObjectCacheHandle)
		{
			if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				vcObjectCacheHandle = eax;
				eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		ecx = MEM32(eax + 0x10u);
		edx = (ecx & 0xFFu) * 5u;
		ebx = MEM32(edx * 8u + SoundVoices_VA);
		edx = edx * 8u + SoundVoices_VA;
		if (ebx == ecx >> 8)
		{
			apply_mode = 1u;
			position_z = MEM32(eax + 0x20u);
			position_y = MEM32(eax + 0x1Cu);
			position_x = MEM32(eax + 0x18u);
			sound_buffer = MEM32(edx + 0x14u);
			x86_call(IDirectSoundBuffer_SetPosition, 0x0010D93Eu, 5, sound_buffer, position_x, position_y, position_z, apply_mode);
		}
		edx = saved_listener;
		esi += 4u;
		edi++;
	} while ((int32_t)edi < (int32_t)MEM32(edx + 0x94u));
	direct_sound = DirectSound;
	g_edx = edx;
	x86_call(IDirectSound_CommitDeferredSettings, 0x0010D95Fu, 1, direct_sound);
	eax = g_eax;
	edx = g_edx;
	*p_eax = eax;
	*p_edx = edx;
}

/* If 0x23A148 is set calls SoundSystemRestartBuffers, then walks the sound buffer slots from 0x239744 to
   0x23A154 and for each slot whose field at -0x10 is zero calls IDirectSoundBuffer_Stop and
   IDirectSoundBuffer_SetBufferData to release it. */
void SoundSystemReleaseAllBuffers(uint32_t edx)
{
	uint32_t buffer_bytes = 0, buffer_data = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, release = 0, sound_buffer = 0;
	uint32_t t1 = 0;

	edi = 0u;
	if ((uint32_t)SoundsSuspended != 0u)
	{
		release = 1u;
		SoundSystemRestartBuffers(release, &ignored, &edx);
	}
	esi = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		t1 = MEM32(esi - 0x10u);
		MEM32(esi - 0xCu) = edi;
		if (t1 == edi)
		{
			sound_buffer = MEM32(esi);
			MEM32(esi + 0x10u) = edi;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010D9A3u, 1, sound_buffer);
			ignored = g_eax;
			edx = g_edx;
			buffer_bytes = edi;
			buffer_data = edi;
			sound_buffer = MEM32(esi);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D9ADu, 3, sound_buffer, buffer_data, buffer_bytes);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			if (MEM32(esi + 4u) != edi)
			{
				MEM32(esi - 8u) = edi;
				MEM32(esi - 0x10u) = 1u;
				MEM32(esi - 0xCu) = edi;
			}
		}
		esi += 0x28u;
	} while ((int32_t)esi < 0x23A154);
}

/* Plays a positional sound for the object arg1: it looks up a free voice with SoundVoiceChoose, gives
   the voice's IDirectSoundBuffer the object's buffer data, min/max distances
   (IDirectSoundBuffer_SetMinDistance/SetMaxDistance) and arg2's position
   (IDirectSoundBuffer_SetPosition), then starts it with IDirectSoundBuffer_Play, skipping if the same
   object was played within 0x32 ticks of vcGameTime. */
void SoundPlayPositional(uint32_t sound_handle, uint32_t position)
{
	uint32_t apply_mode = 0, apply_mode_2 = 0, buffer_bytes = 0, buffer_data = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_distance = 0, min_distance = 0, play_flags = 0, reserved = 0, reserved_2 = 0, sound = 0, sound_buffer = 0, time = 0, vector3 = 0, x = 0, y = 0, z = 0;
	uint32_t saved_ecx = 0, stack = 0, stack_1C = 0, saved_position = 0, stack_1FFFFC = 0;

	stack_1FFFFC = sound_handle;
	saved_position = position;
	eax = stack_1FFFFC;
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	ecx = MEM32(edi);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack_1FFFFC = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			stack_1FFFFC = ecx;
		}
	}
	else
		stack_1FFFFC = eax;
	ecx = vcGameTime;
	edx = MEM32(edi);
	esi = SoundsSuspended;
	saved_ecx = ecx;
	eax = SoundVoice_start_time_VA(SoundVoices(16));
	do
	{
		if (MEM32(eax - 0x18u) == edx && ecx - MEM32(eax) < 0x32u && esi == 0u)
			return;
		eax += 0x28u;
	} while ((int32_t)eax < 0x23A13C);
	time = ecx;
	ebx = 1u;
	sound = edi;
	SoundVoiceChoose(ebx, time, &eax, &sound, &edx);
	ebp = eax;
	if (ebp != 0xFFFFFFFFu)
	{
		esi = ebp * 5u;
		ebx = MEM32(esi * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
		esi = esi * 8u + SoundVoices_VA;
		if (ebx == 0u)
			return;
		if (MEM32(esi + 0xCu) != 0u)
		{
			sound_buffer = ebx;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010DAF4u, 1, sound_buffer);
			ignored = g_eax;
			edx = g_edx;
			buffer_bytes = 0u;
			buffer_data = 0u;
			sound_buffer = MEM32(esi + 0x14u);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010DB01u, 3, sound_buffer, buffer_data, buffer_bytes);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			if (MEM32(esi + 0x18u) == 0u)
			{
				handle = MEM32(esi + 0xCu);
				x86_call(vcObjectRelease_entry, 0x0010DB11u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
			}
			MEM32(esi + 0xCu) = 0u;
		}
		eax = stack_1FFFFC;
		edx = MEM32(eax + 0x1Cu);
		buffer_bytes = edx;
		buffer_data = MEM32(eax + 0x20u);
		sound_buffer = ebx;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010DB2Du, 3, sound_buffer, buffer_data, buffer_bytes);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		if (eax != 0u)
			return;
		stack_1FFFFC = MEM8(edi + 0x14u) & 1u;
		if (FLOAT_AT(edi + 0x30u) < 5.0)
			MEM32(edi + 0x30u) = 0x40A00000u;
		if (FLOAT_AT(edi + 0x30u) != FLOAT_AT(esi + 0x1Cu) || FLOAT_AT(edi + 0x34u) != FLOAT_AT(esi + 0x20u))
		{
			stack = 1u;
			if (!(FLOAT_AT(edi + 0x30u) > FLOAT_AT(esi + 0x20u)))
			{
				if (!(FLOAT_AT(edi + 0x34u) < FLOAT_AT(esi + 0x1Cu)))
				{
					max_distance = MEM32(edi + 0x34u);
					sound_buffer = ebx;
					apply_mode = stack;
					x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010DBC1u, 3, sound_buffer, max_distance, apply_mode);
					stack = 1u;
					stack_1C = MEM32(edi + 0x30u);
					sound_buffer = ebx;
					min_distance = stack_1C;
					apply_mode = stack;
					x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010DBCDu, 3, sound_buffer, min_distance, apply_mode);
				}
				else
				{
					min_distance = MEM32(edi + 0x30u);
					sound_buffer = ebx;
					apply_mode = stack;
					x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010DBA9u, 3, sound_buffer, min_distance, apply_mode);
					apply_mode = 1u;
					max_distance = MEM32(edi + 0x34u);
					sound_buffer = ebx;
					x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010DBB5u, 3, sound_buffer, max_distance, apply_mode);
				}
			}
			else
			{
				max_distance = MEM32(edi + 0x34u);
				sound_buffer = ebx;
				apply_mode = stack;
				x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010DB8Au, 3, sound_buffer, max_distance, apply_mode);
				stack = 1u;
				stack_1C = MEM32(edi + 0x30u);
				sound_buffer = ebx;
				min_distance = stack_1C;
				apply_mode = stack;
				x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010DBCDu, 3, sound_buffer, min_distance, apply_mode);
			}
		}
		vector3 = saved_position;
		MEM32(esi + 0x20u) = MEM32(edi + 0x34u);
		MEM32(esi + 0x1Cu) = MEM32(edi + 0x30u);
		apply_mode_2 = 1u;
		z = Vector3_z_BITS(vector3);
		y = Vector3_y_BITS(vector3);
		x = Vector3_x_BITS(vector3);
		sound_buffer = ebx;
		x86_call(IDirectSoundBuffer_SetPosition, 0x0010DBF0u, 5, sound_buffer, x, y, z, apply_mode_2);
		play_flags = stack_1FFFFC;
		reserved_2 = 0u;
		reserved = 0u;
		sound_buffer = ebx;
		x86_call(IDirectSoundBuffer_Play, 0x0010DBFFu, 4, sound_buffer, reserved, reserved_2, play_flags);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi + 4u) = 0u;
		MEM32(esi + 0xCu) = MEM32(edi);
		MEM32(esi) = MEM32(esi) + 1u;
		handle = MEM32(esi + 0xCu);
		MEM32(esi + 0x24u) = saved_ecx;
		MEM8(esi + 3u) = 0u;
		MEM32(esi + 0x18u) = 0u;
		x86_call(vcObjectAddRef_entry, 0x0010DC21u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(edi + 0x10u) = (ebp & 0xFFu) | (MEM32(esi) << 8);
	}
}

/* Opens D:\media\Sounds\xbox\NAME.vo, a spoken line, for SpeechOpen: closes the one open, reads its
   first 0x12000 bytes (or all of a smaller one) into SpeechStreamData, sets the play region of
   SpeechStreamBuffer and leaves the rest to SpeechStreamBytesLeft for SpeechStreamRefill. */
void SpeechStreamOpen(uint32_t edx, uint32_t name, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edx_2 = 0, esi_2 = 0, ignored = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = name;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	if (SpeechStreamFile != 0xFFFFFFFFu)
		SpeechStreamClose(&ignored, &edx);
	eax = SpeechStreamPlaying;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = 0u;
	SpeechOverlapped_offset(SpeechStreamOverlapped_VA) = 0u;
	SpeechOverlapped_offset_high(SpeechStreamOverlapped_VA) = 0u;
	SpeechStreamFileOffset = 0x12000u;
	if (eax != 0u)
		SpeechStreamClose(&ignored, &edx);
	eax = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x60000000u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 3u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x80000000u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x1A8A54u;
	eax = x86_call(vcFormat_entry, 0x0010DC96u, 0);
	g_esp = g_esp + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(xapi_CreateFileA, 0x0010DC9Fu, 0);
	eax = g_eax;
	ecx = g_ecx;
	SpeechStreamFile = eax;
	g_esp = g_esp + 0x1Cu;
	if (eax != 0xFFFFFFFFu)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		eax = x86_call(xapi_GetFileSize, 0x0010DCB4u, 0);
		ecx = SpeechStreamFile;
		g_esp = g_esp + 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = SpeechStreamOverlapped_VA;
		SpeechStreamBytesLeft = eax;
		SpeechStreamPlaying = esi_2;
		SpeechStreamRefillToggle = 1u;
		SpeechStreamPaused = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		if ((int32_t)eax > 0x12000)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x12000u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpeechStreamData_VA;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			eax = x86_call(xapi_ReadFile, 0x0010DD1Du, 0);
			SpeechStreamFirstReadDone = eax;
			g_esp = g_esp + 0x14u;
			if (eax == esi_2)
				x86_call(xapi_GetLastError, 0x0010DD2Bu, 0);
			edx_2 = SpeechStreamBuffer;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x12000u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx_2;
		}
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = (eax + 0x7FFu) & ~0x7FFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpeechStreamData_VA;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			eax = x86_call(xapi_ReadFile, 0x0010DCF8u, 0);
			g_esp = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpeechStreamBytesLeft;
			SpeechStreamFirstReadDone = eax;
			eax = SpeechStreamBuffer;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
		}
		x86_call(IDirectSoundBuffer_SetPlayRegion, 0x0010DD3Du, 0);
		eax = g_eax;
		ecx = g_ecx;
		SpeechStreamBytesLeft = SpeechStreamBytesLeft - 0x12000u;
		g_esp = g_esp + 0xCu;
	}
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Initializes the audio system with DirectSoundCreate and DirectSoundUseLightHRTF, creates the voice
   buffers with DirectSoundCreateBuffer (and DirectSoundCreatePositionalBuffer for the streaming voices),
   zeroes the voice tables, creates the mixing event with xapi_CreateEventA and sets the buffer volume
   with IDirectSoundBuffer_SetVolume. */
void SoundSystemInit(void)
{
	uint16_t channels = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, buffer_bytes = 0, buffer_data = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, positional = 0, sample_rate = 0, sound_buffer = 0, volume = 0, volume_2 = 0;

	ebx = 0u;
	arg1 = DirectSound_VA;
	arg0 = 0u;
	g_esp = g_esp - 0x30u;
	eax = x86_call(DirectSoundCreate, 0x0010DD62u, 2, arg0, arg1);
	if (eax != 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	DirectSoundLoadEffectsImageFile();
	x86_call(DirectSoundUseLightHRTF, 0x0010DD76u, 0);
	esi = SoundVoice_idle_VA(SoundVoices_VA);
	do
	{
		x86_rep_stos32(esi - 4u, 0u, 0xAu);
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		MEM16(g_esp + 6u) = 2u;
		MEM16(g_esp + 0x14u) = 2u;
		x86_rep_stos32(g_esp + 0x18u, 0u, 6u);
		edx = g_esp;
		arg1 = edx;
		ecx = g_esp + 4u;
		arg0 = g_esp + 0x18u;
		MEM32(esi) = 1u;
		MEM32(g_esp) = ebx;
		MEM16(g_esp + 4u) = 0x69u;
		MEM32(g_esp + 8u) = 0xBB80u;
		MEM16(g_esp + 0x10u) = 0x48u;
		MEM32(g_esp + 0xCu) = 0xD2F0u;
		MEM16(g_esp + 0x12u) = 4u;
		MEM16(g_esp + 0x16u) = 0x40u;
		MEM32(g_esp + 0x18u) = 0x18u;
		MEM32(g_esp + 0x20u) = ebx;
		MEM32(g_esp + 0x24u) = ecx;
		MEM32(g_esp + 0x1Cu) = 0x80u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(DirectSoundCreateBuffer, 0x0010DE1Du, 2, arg0, arg1);
		edx = g_edx;
		eax = MEM32(g_esp);
		if (eax != ebx)
			MEM32(esi + 0x10u) = eax;
		esi += 0x28u;
	} while ((int32_t)esi <= 0x23985C);
	esi = SoundVoice_idle_VA(SoundVoices(8));
	do
	{
		x86_rep_stos32(esi - 4u, 0u, 0xAu);
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		x86_rep_stos32(g_esp + 0x18u, 0u, 6u);
		arg1 = g_esp;
		ecx = g_esp + 0x18u;
		edx = g_esp + 4u;
		arg0 = ecx;
		MEM32(esi) = 1u;
		MEM32(g_esp) = ebx;
		MEM16(g_esp + 4u) = 0x69u;
		MEM16(g_esp + 6u) = 1u;
		MEM32(g_esp + 8u) = 0xBB80u;
		MEM16(g_esp + 0x10u) = 0x24u;
		MEM32(g_esp + 0xCu) = 0x6978u;
		MEM16(g_esp + 0x12u) = 4u;
		MEM16(g_esp + 0x14u) = 2u;
		MEM16(g_esp + 0x16u) = 0x40u;
		MEM32(g_esp + 0x18u) = 0x18u;
		MEM32(g_esp + 0x20u) = ebx;
		MEM32(g_esp + 0x24u) = edx;
		MEM32(g_esp + 0x1Cu) = 0x80u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(DirectSoundCreateBuffer, 0x0010DEDCu, 2, arg0, arg1);
		edx = g_edx;
		eax = MEM32(g_esp);
		if (eax != ebx)
			MEM32(esi + 0x10u) = eax;
		esi += 0x28u;
	} while ((int32_t)esi <= 0x23999C);
	esi = SoundVoice_idle_VA(SoundVoices(16));
	do
	{
		x86_rep_stos32(esi - 4u, 0u, 0xAu);
		channels = 1u;
		MEM32(esi) = 1u;
		sample_rate = 0xBB80u;
		positional = 1u;
		eax = DirectSoundCreatePositionalBuffer(channels, sample_rate, positional);
		if (eax != ebx)
			MEM32(esi + 0x10u) = eax;
		esi += 0x28u;
	} while ((int32_t)esi <= 0x23A11C);
	SpeechStreamCreateBuffer();
	SpeechOverlapped_internal(SpeechStreamOverlapped_VA) = 0u;
	arg3 = ebx;
	SpeechOverlapped_internal_high(SpeechStreamOverlapped_VA) = 0u;
	arg2 = ebx;
	SpeechOverlapped_offset(SpeechStreamOverlapped_VA) = 0u;
	arg1 = 1u;
	SpeechOverlapped_offset_high(SpeechStreamOverlapped_VA) = 0u;
	arg0 = ebx;
	SpeechStreamFirstReadDone = ebx;
	SpeechStreamBytesLeft = ebx;
	SpeechStreamPlaying = ebx;
	SpeechStreamFileOffset = ebx;
	SpeechOverlapped_event(SpeechStreamOverlapped_VA) = 0u;
	SpeechStreamFile = 0xFFFFFFFFu;
	x86_call(xapi_CreateEventA, 0x0010DF86u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx = g_edx;
	buffer_bytes = 0x12000u;
	SpeechOverlapped_event(SpeechStreamOverlapped_VA) = eax;
	buffer_data = SpeechStreamData_VA;
	sound_buffer = SpeechStreamBuffer;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x0010DFA0u, 3, sound_buffer, buffer_data, buffer_bytes);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	volume_2 = 0x3F800000u;
	SoundSystemApplyMasterVolume(volume_2, &ignored, &ignored_3);
	volume = ebx;
	sound_buffer = SpeechStreamBuffer;
	x86_call(IDirectSoundBuffer_SetVolume, 0x0010DFBAu, 2, sound_buffer, volume);
	ignored = g_eax;
	ignored_3 = g_edx;
	g_esp = g_esp + 0x30u;
}

/* The create callback of vcSound: allocates its 0x48 bytes, zeroed. */
uint32_t vcSound_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x48u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0010E129u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The destroy callback of vcSound: lets go of its vcSnd (the first word), takes its entry (+0x3C) out of
   the sounds' quadtree and frees it. */
uint32_t vcSound_Destroy(uint32_t sound)
{
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, quadtree_entry = 0, snd = 0, tree = 0, vc_sound = 0, vc_sound_2 = 0;

	vc_sound = sound;
	snd = vcSound_snd(vc_sound);
	x86_call(vcObjectRelease_entry, 0x0010E13Du, 1, snd);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	edx = SoundQuadtree;
	quadtree_entry = vcSound_quadtree_entry(vc_sound);
	tree = edx;
	vcQuadtreeRemove(tree, quadtree_entry, &ignored, &edx);
	vc_sound_2 = vc_sound;
	g_edx = edx;
	x86_call(crt_free, 0x0010E153u, 1, vc_sound_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* Hands back the size of a vcSound: 0x48 bytes, and with a what to count the size of its vcSnd too. */
uint32_t vcSound_GetSize(uint32_t sound, uint32_t what)
{
	uint32_t eax = 0, snd = 0, vc_sound = 0, what_2 = 0, what_3 = 0;

	what_2 = what;
	eax = 0x48u;
	if (what_2 != 0u)
	{
		vc_sound = sound;
		what_3 = what_2;
		snd = vcSound_snd(vc_sound);
		eax = x86_call(vcObjectGetSize_entry, 0x0010E17Au, 2, snd, what_3);
		eax += 0x48u;
	}
	return eax;
}

/* The in_use callback of vcSound: a sound without flag 1 is never in use; one with it stays in use until
   its time (+0xC, -1 for never) has passed, and then its entry leaves the sounds' quadtree and it is
   not. */
uint32_t vcSound_InUse(uint32_t sound, uint32_t time)
{
	uint32_t eax = 0, entry = 0, expire_time = 0, ignored = 0, ignored_2 = 0, quadtree_entry = 0, tree = 0, vc_sound = 0;

	vc_sound = sound;
	if ((MEM8(vcSound_flags_VA(vc_sound)) & 1u) == 0u)
	{
		eax = 0u;
		return eax;
	}
	expire_time = vcSound_expire_time(vc_sound);
	if (expire_time < time && expire_time != 0xFFFFFFFFu)
	{
		quadtree_entry = vcSound_quadtree_entry(vc_sound);
		if (quadtree_entry != 0u)
		{
			entry = quadtree_entry;
			tree = SoundQuadtree;
			vcQuadtreeRemove(tree, entry, &ignored, &ignored_2);
			vcSound_quadtree_entry(vc_sound) = 0u;
			eax = 0u;
			return eax;
		}
	}
	eax = 1u;
	return eax;
}

/* Destroys the quadtree at 0x23A254 with vcQuadtreeDestroy and releases the object at 0x23A258 with
   vcObjectRelease. */
uint32_t SoundSystemShutdown(uint32_t edx)
{
	uint32_t handle = 0, ignored = 0, ignored_2 = 0, tree = 0;

	tree = SoundQuadtree;
	vcQuadtreeDestroy(tree, &ignored, &edx);
	handle = SoundNameTable;
	SoundQuadtree = 0u;
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0010E201u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return edx;
}

/* Copies the NUL-terminated string at arg0 (the startup passes "Media\Sounds") into the sound directory
   buffer at 0x23A150 and returns the address past the terminator. */
uint32_t SoundsPathSet(uint32_t path)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0;

	eax = path;
	edx = SoundsPath_VA - eax;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	return eax;
}

/* Stores arg0 in 0x23A25C and, when it is zero, calls SoundSystemRestartBuffers, otherwise calls
   SoundStopAllVoices and SpeechStreamClose. */
void SoundPauseSet(uint32_t paused, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ignored = 0, paused_2 = 0, release = 0;

	paused_2 = paused;
	SoundPaused = paused_2;
	if (paused_2 == 0u)
	{
		release = 1u;
		SoundSystemRestartBuffers(release, p_eax, p_edx);
		return;
	}
	SoundStopAllVoices(&ignored, p_edx);
	SpeechStreamClose(p_eax, p_edx);
}

/* Stores arg0 in 0x1B8168, calls SoundSystemApplyMasterVolume with it and returns the previous value as
   a float in *p_f0. */
void SoundMasterVolumeSet(uint32_t volume, uint32_t *p_eax, uint32_t *p_edx, double *p_f0)
{
	uint32_t volume_2 = 0;
	uint32_t stack = 0;

	volume_2 = volume;
	volume = volume_2;
	stack = SoundMasterVolume_BITS;
	SoundMasterVolume_BITS = volume_2;
	SoundSystemApplyMasterVolume(volume, p_eax, p_edx);
	*p_f0 = x87_float(stack);
}

/* Initializes the sound system globals (0x2BF320 set to 1, lists at 0x2BF324, 0x2BF354 and 0x2BF378) by
   calling Matrix3x3Identity on each list and zeroing their counts and other fields. */
uint32_t vcSoundSystemInit(void)
{
	uint32_t edx = 0, ignored = 0, ignored_2 = 0, matrix = 0;

	matrix = SoundListenerAxes_VA;
	SoundPlayerCount = 1u;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	matrix = SoundPlayerAxes_VA;
	SoundListenerPosition_BITS(0) = 0u;
	SoundListenerPosition_BITS(1) = 0u;
	SoundListenerPosition_BITS(2) = 0u;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	matrix = SoundPlayerAxes(1);
	Matrix3x3Identity(matrix, &ignored, &edx);
	Vector3_x_BITS(SoundPlayerPositions(1)) = 0u;
	Vector3_y_BITS(SoundPlayerPositions(1)) = 0u;
	Vector3_z_BITS(SoundPlayerPositions(1)) = 0u;
	SoundAudibleCount = 0u;
	SoundEndedCount = 0u;
	return edx;
}

/* Searches for the value arg0 in the sound list at 0x2BF3B8 (count at 0x2BF3B4), and if found moves it
   to the list at 0x2BF43C (index at 0x2BF438), shifting the remaining elements down and decrementing the
   count. */
uint32_t vcSoundListMove(uint32_t esi, uint32_t sound_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = sound_handle;
	edx = SoundAudibleCount;
	eax = 0u;
	if ((int32_t)edx <= 0)
	{
		g_esp = g_esp + 8u;
		return esi;
	}
	ecx = MEM32(g_esp + 4u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	while (SoundAudibleHandles(eax) != ecx)
	{
		eax++;
		if ((int32_t)edx <= (int32_t)eax)
		{
			esi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 8u;
			return esi_2;
		}
	}
	SoundEndedHandles((uint32_t)SoundEndedCount) = ecx;
	ecx = SoundAudibleCount - 1u;
	SoundEndedCount = SoundEndedCount + 1u;
	if ((int32_t)eax < (int32_t)ecx)
	{
		do
		{
			SoundAudibleHandles(eax) = MEM32(eax * 4u + (SoundAudibleHandles_VA + 0x4u));
			eax++;
		} while ((int32_t)eax < (int32_t)(SoundAudibleCount - 1u));
	}
	SoundAudibleCount = SoundAudibleCount - 1u;
	esi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	return esi;
}

/* Sets the global sound player count at 0x2BF320 to arg0. */
uint32_t vcSoundSetPlayerCount(uint32_t player_count)
{
	uint32_t player_count_2 = 0;

	player_count_2 = player_count;
	SoundPlayerCount = player_count_2;
	return player_count_2;
}

/* Stores the listener orientation (9 floats at arg0) and position (3 floats at arg1) for player arg2
   into the sound system globals, using the single-player layout when the player count at 0x2BF320 is 1
   or less, otherwise indexing per-player arrays. */
void vcSoundSetListener(uint32_t orientation, uint32_t position, uint32_t player, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, matrix3x3 = 0, matrix3x3_2 = 0, player_2 = 0, vector3 = 0, vector3_2 = 0, z = 0, zz = 0;

	if (SoundPlayerCount <= 1)
	{
		matrix3x3 = orientation;
		SoundListenerAxes_BITS(0) = Matrix3x3_xx_BITS(matrix3x3);
		SoundListenerAxes_BITS(1) = Matrix3x3_xy_BITS(matrix3x3);
		SoundListenerAxes_BITS(2) = Matrix3x3_xz_BITS(matrix3x3);
		SoundListenerAxes_BITS(3) = Matrix3x3_yx_BITS(matrix3x3);
		SoundListenerAxes_BITS(4) = Matrix3x3_yy_BITS(matrix3x3);
		SoundListenerAxes_BITS(5) = Matrix3x3_yz_BITS(matrix3x3);
		SoundListenerAxes_BITS(6) = Matrix3x3_zx_BITS(matrix3x3);
		SoundListenerAxes_BITS(7) = Matrix3x3_zy_BITS(matrix3x3);
		zz = Matrix3x3_zz_BITS(matrix3x3);
		vector3 = position;
		SoundListenerAxes_BITS(8) = zz;
		SoundListenerPosition_BITS(0) = Vector3_x_BITS(vector3);
		*p_edx = Vector3_y_BITS(vector3);
		SoundListenerPosition_BITS(1) = *p_edx;
		z = Vector3_z_BITS(vector3);
		SoundListenerPosition_BITS(2) = z;
		*p_eax = z;
		return;
	}
	matrix3x3_2 = orientation;
	player_2 = player;
	eax = (player_2 * 9u) << 2;
	MEM32(eax + SoundPlayerAxes_VA) = Matrix3x3_xx_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_xy_VA(SoundPlayerAxes_VA)) = Matrix3x3_xy_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_xz_VA(SoundPlayerAxes_VA)) = Matrix3x3_xz_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_yx_VA(SoundPlayerAxes_VA)) = Matrix3x3_yx_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_yy_VA(SoundPlayerAxes_VA)) = Matrix3x3_yy_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_yz_VA(SoundPlayerAxes_VA)) = Matrix3x3_yz_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_zx_VA(SoundPlayerAxes_VA)) = Matrix3x3_zx_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_zy_VA(SoundPlayerAxes_VA)) = Matrix3x3_zy_BITS(matrix3x3_2);
	MEM32(eax + Matrix3x3_zz_VA(SoundPlayerAxes_VA)) = Matrix3x3_zz_BITS(matrix3x3_2);
	vector3_2 = position;
	eax = (player_2 * 3u) << 2;
	MEM32(eax + SoundPlayerPositions_VA) = Vector3_x_BITS(vector3_2);
	*p_edx = Vector3_y_BITS(vector3_2);
	MEM32(eax + Vector3_y_VA(SoundPlayerPositions_VA)) = *p_edx;
	MEM32(eax + Vector3_z_VA(SoundPlayerPositions_VA)) = Vector3_z_BITS(vector3_2);
	*p_eax = eax;
}

/* Calls SoundSystemReleaseAllBuffers to release the sound buffers, then sets 0x2BF320 and
   Matrix3x3Identity on the 0x2BF324, 0x2BF354 and 0x2BF378 transforms and clears the 0x2BF3A8-0x2BF3B4
   fields and 0x23A260. */
uint32_t SoundSystemReset(uint32_t edx)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, matrix = 0;

	SoundSystemReleaseAllBuffers(edx);
	matrix = SoundListenerAxes_VA;
	SoundPlayerCount = 1u;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	matrix = SoundPlayerAxes_VA;
	SoundListenerPosition_BITS(0) = 0u;
	SoundListenerPosition_BITS(1) = 0u;
	SoundListenerPosition_BITS(2) = 0u;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	matrix = SoundPlayerAxes(1);
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	eax = 0u;
	Vector3_x_BITS(SoundPlayerPositions(1)) = 0u;
	Vector3_y_BITS(SoundPlayerPositions(1)) = 0u;
	Vector3_z_BITS(SoundPlayerPositions(1)) = 0u;
	SoundAudibleCount = 0u;
	SoundPendingCount = 0u;
	return eax;
}

/* Opens a spoken line by name (SpeechStreamOpen); nothing while sound is paused. */
void SpeechOpen(uint32_t edx, uint32_t sound_name, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp, uint32_t *p_esi)
{
	*p_eax = SoundPaused;
	if (*p_eax != 0u)
	{
		return;
	}
	SpeechStreamOpen(edx, sound_name, p_eax, p_ecx, p_ebp, p_esi);
}

/* Whether the line asked for can be played (SpeechStreamIsLoaded); 1 while sound is paused. */
void SpeechIsLoaded(uint32_t *p_eax, uint32_t *p_ecx)
{
	if ((uint32_t)SoundPaused == 0u)
	{
		SpeechStreamIsLoaded(p_eax, p_ecx);
		return;
	}
	*p_eax = 1u;
}

/* Plays the line opened (SpeechStreamPlay); nothing while sound is paused. */
void SpeechPlay(uint32_t *p_eax, uint32_t *p_ecx)
{
	*p_eax = SoundPaused;
	if (*p_eax != 0u)
	{
		return;
	}
	SpeechStreamPlay(p_eax, p_ecx);
}

/* Whether a line is playing (SpeechStreamIsPlaying); 0 while sound is paused. */
uint32_t SpeechIsPlaying(void)
{
	uint32_t eax = 0;

	if ((uint32_t)SoundPaused == 0u)
		return SpeechStreamIsPlaying();
	eax = 0u;
	return eax;
}

/* Resolves the slot named by arg0 through vcClassByType and stores arg1 in it, calling vcObjectRelease
   on the old object, vcObjectAddRef and vcObjectReleaseLater on the new one, copying the new object's
   low flag bit into slot field 4 and setting slot field 0x44 from StringTableAddObjectName with
   MEM32(0x23A258). */
uint32_t SoundSlotSetObject(uint32_t sound_handle, uint32_t snd_handle)
{
	uint32_t bank_handle = 0, check = 0, eax = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, sound_handle_2 = 0;
	uint32_t saved_snd_handle = 0;
	uint8_t t1 = 0;

	saved_snd_handle = snd_handle;
	sound_handle_2 = sound_handle;
	if (sound_handle_2 != vcObjectCacheHandle)
	{
		if (sound_handle_2 == 0u || (sound_handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = sound_handle_2;
			eax = MEM32((sound_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(sound_handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	handle = MEM32(edi);
	x86_call(vcObjectRelease_entry, 0x0010E6E3u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	esi = saved_snd_handle;
	handle = esi;
	x86_call(vcObjectAddRef_entry, 0x0010E6EDu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	check = 0u;
	handle = esi;
	MEM32(edi) = esi;
	x86_call(vcObjectReleaseLater_entry, 0x0010E6F7u, 2, handle, check);
	ignored = g_eax;
	ignored_3 = g_edx;
	if (esi == 0u)
	{
		object_handle = esi;
		bank_handle = SoundNameTable;
		eax = StringTableAddObjectName(bank_handle, object_handle);
		MEM32(edi + 0x44u) = eax;
		return eax;
	}
	if (esi != vcObjectCacheHandle)
	{
		if ((esi & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			ecx = vcClassByType(esi >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	t1 = MEM8(eax) & 1u;
	eax = MEM32(edi + 4u);
	if (t1 == 0u)
		eax &= ~1u;
	else
		eax |= 1u;
	MEM32(edi + 4u) = eax;
	object_handle = esi;
	bank_handle = SoundNameTable;
	eax = StringTableAddObjectName(bank_handle, object_handle);
	MEM32(edi + 0x44u) = eax;
	return eax;
}

/* Resolves the sound slot named by arg0 and, when the slot is present and its disabled bit in field 4 is
   clear, calls SoundVoicePlayOnce and stores the returned buffer in slot field 0x10, doing nothing when
   MEM32(0x23A25Cu) is set. */
uint32_t SoundSlotPlayBuffer(uint32_t sound_handle)
{
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, sound = 0;

	eax = SoundPaused;
	if (eax != 0u)
		return eax;
	eax = sound_handle;
	if (eax == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		if (esi != 0u && (MEM8(esi + 4u) & 1u) == 0u)
		{
			sound = esi;
			SoundVoicePlayOnce(sound, &eax, &ignored);
			MEM32(esi + 0x10u) = eax;
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		return eax;
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = esi;
	if (esi != 0u && (MEM8(esi + 4u) & 1u) == 0u)
	{
		sound = esi;
		SoundVoicePlayOnce(sound, &eax, &ignored);
		MEM32(esi + 0x10u) = eax;
	}
	return eax;
}

/* Resolves the sound slot named by arg0 and, when the slot is present, calls SoundVoicePlayOnceThunk and
   stores the returned buffer in slot field 0x10, returning immediately when MEM32(0x23A25Cu) is set. */
void SoundSlotPlayObject(uint32_t sound_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, edx = 0, esi = 0, sound = 0;

	eax = SoundPaused;
	if (eax != 0u)
	{
		*p_eax = eax;
		return;
	}
	eax = sound_handle;
	if (eax == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		if (esi != 0u)
		{
			sound = esi;
			SoundVoicePlayOnceThunk(sound, &eax, p_ecx);
			MEM32(esi + 0x10u) = eax;
		}
		*p_eax = eax;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		*p_eax = eax;
		return;
	}
	edx = vcClassByType(eax >> 16);
	*p_ecx = (eax & 0xFFFFu) * 0x4Cu;
	vcObjectCacheHandle = eax;
	esi = MEM32(*p_ecx + MEM32(edx + 0x6Cu));
	vcObjectCacheData = esi;
	if (esi != 0u)
	{
		sound = esi;
		SoundVoicePlayOnceThunk(sound, &eax, p_ecx);
		MEM32(esi + 0x10u) = eax;
	}
	*p_eax = eax;
}

/* Resolves the sound slot named by arg0 and, when the slot is present and its disabled bit in field 4 is
   clear, calls SoundVoicePlayLooped and stores the returned voice in slot field 0x10. */
void SoundSlotPlayVoice(uint32_t sound_handle)
{
	uint32_t eax = 0, edx = 0, esi = 0, sound = 0, sound_handle_2 = 0;

	sound_handle_2 = sound_handle;
	if (sound_handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		if (esi != 0u && (MEM8(esi + 4u) & 1u) == 0u)
		{
			sound = esi;
			eax = SoundVoicePlayLooped(sound);
			MEM32(esi + 0x10u) = eax;
		}
		return;
	}
	if (sound_handle_2 == 0u || (sound_handle_2 & ~0xFFFFFFu) != 0u)
		return;
	edx = vcClassByType(sound_handle_2 >> 16);
	vcObjectCacheHandle = sound_handle_2;
	esi = MEM32((sound_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = esi;
	if (esi != 0u && (MEM8(esi + 4u) & 1u) == 0u)
	{
		sound = esi;
		eax = SoundVoicePlayLooped(sound);
		MEM32(esi + 0x10u) = eax;
	}
}

/* Resolves the object from the handle in arg0 through vcObjectCacheHandle and vcClassByType, and unless
   the object's flag byte at offset 4 has bit 0 set, calls SoundChannelStopBuffer for it. */
void ObjectStopSoundChannelBuffer(uint32_t edx, uint32_t object_handle)
{
	uint32_t eax = 0, object_handle_2 = 0, sound = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u)
			return;
		sound = eax;
		SoundChannelStopBuffer(edx, sound);
		return;
	}
	if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
		return;
	vcObjectCacheHandle = object_handle_2;
	edx = vcClassByType(object_handle_2 >> 16);
	eax = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u)
		return;
	sound = eax;
	SoundChannelStopBuffer(edx, sound);
}

/* Creates a new object with vcObjectCreate, fetches the 0xF-typed object at arg0 with vcObjectGet,
   initializes the new object from it with SoundSlotSetObject, releases the definition with
   vcObjectRelease and returns the new object (its callers store the result as a cursor/cancel sound). */
uint32_t ObjectCreateFromDefinition(uint32_t snd_name)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, snd_handle = 0, sound_handle = 0, type = 0;
	uint32_t saved_snd_name = 0;

	saved_snd_name = snd_name;
	type = 0x1Du;
	x86_call(vcObjectCreate_entry, 0x0010E929u, 1, type);
	eax = g_eax;
	ignored = g_edx;
	esi = eax;
	name = saved_snd_name;
	type = 0xFu;
	eax = x86_call(vcObjectGet_entry, 0x0010E937u, 2, type, name);
	edi = eax;
	snd_handle = edi;
	sound_handle = esi;
	SoundSlotSetObject(sound_handle, snd_handle);
	handle = edi;
	x86_call(vcObjectRelease_entry, 0x0010E946u, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	eax = esi;
	return eax;
}

/* Walks the node arg0 and, when arg0's center is within its +0x28 radius of the point arg1, appends the
   +0x10 values of the linked-list entries whose distance from arg1 is under their +0xC radius into
   arg1's array (+0x14, count +0xC, capacity +0x10), then recurses into the +0xC/+0x10/+0x14 children and
   the +0x18 sibling. */
void SpatialTreeCollectNearPoint(uint32_t node, uint32_t query)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, query_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_query = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_query = query;
	query_2 = query;
	if (MEM32(query_2 + 0xCu) == MEM32(query_2 + 0x10u))
		return;
	edi = node;
	do
	{
		stack_C = edi + 0x1Cu;
		ebx = stack_C;
		ecx = saved_query;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_8 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		if (x87_float(stack_8) >= FLOAT_AT(edi + 0x28u))
			break;
		ebp = MEM32(edi);
		if (ebp != 0u)
		{
			edx = ebp;
			stack_C = edx;
			do
			{
				ebx = stack_C;
				ecx = saved_query;
				f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
				if (x87_float(stack) < FLOAT_AT(edx + 0xCu))
				{
					MEM32(MEM32(query_2 + 0x14u) + MEM32(query_2 + 0xCu) * 4u) = MEM32(edx + 0x10u);
					MEM32(query_2 + 0xCu) = MEM32(query_2 + 0xCu) + 1u;
				}
				if (MEM32(query_2 + 0xCu) == MEM32(query_2 + 0x10u))
					return;
				edx = MEM32(edx + 0x14u);
				stack_C = edx;
			} while (edx != ebp);
		}
		eax = MEM32(edi + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
		{
			query = query_2;
			node = eax;
			SpatialTreeCollectNearPoint(node, query);
		}
		eax = MEM32(edi + 0x10u);
		if (MEM32(eax + 4u) != 0u)
		{
			query = query_2;
			node = eax;
			SpatialTreeCollectNearPoint(node, query);
		}
		eax = MEM32(edi + 0x14u);
		if (MEM32(eax + 4u) != 0u)
		{
			query = query_2;
			node = eax;
			SpatialTreeCollectNearPoint(node, query);
		}
		edi = MEM32(edi + 0x18u);
	} while (MEM32(edi + 4u) != 0u && MEM32(query_2 + 0xCu) != MEM32(query_2 + 0x10u));
}

/* Walks the object cache at 0x2BF300, and for each object whose flag bit is set either inserts it via
   vcQuadtreeInsert or moves it via vcQuadtreeMove in the quadtree at 0x23A254, using vcSoundListMove to
   drop stale entries and SoundSystemUpdate on the rebuilt object list. */
void QuadtreeRefreshObjects(uint32_t *p_eax, uint32_t *p_edx)
{
	uint16_t ecx_2 = 0;
	uint32_t centre = 0, centre_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ended_count = 0, ended_handles = 0, entry = 0, esi = 0, ignored = 0, ignored_2 = 0, listener = 0, matrix = 0, node = 0, object = 0, point_a = 0, point_b = 0, position = 0, query = 0, radius = 0, radius_2 = 0, sound_handle = 0, sound_handle_2 = 0, started_count = 0, started_handles = 0, tree = 0, vc_quadtree_entry = 0;
	uint32_t stack = 0, stack_14C = 0, stack_150 = 0, stack_154 = 0, saved_eax = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	ebx = 1u;
	g_esp = g_esp - 0x144u;
	if (SoundPlayerCount > 1)
	{
		matrix = SoundListenerAxes_VA;
		Matrix3x3Identity(matrix, &ignored, &ignored_2);
		SoundListenerPosition_BITS(0) = 0u;
		SoundListenerPosition_BITS(1) = 0u;
		SoundListenerPosition_BITS(2) = 0u;
	}
	ecx = SoundListenerPosition_BITS(1);
	edx = SoundListenerPosition_BITS(2);
	MEM32(g_esp + 0x24u) = SoundListenerPosition_BITS(0);
	MEM32(g_esp + 0x38u) = g_esp + 0x44u;
	ebp = 0u;
	edi = 0u;
	t1 = SoundPlayerCount;
	eax = SoundPendingCount;
	MEM32(g_esp + 0x28u) = ecx;
	MEM32(g_esp + 0x2Cu) = edx;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0x20u;
	if ((int32_t)t1 <= (int32_t)ebx)
	{
		if ((int32_t)ebp < (int32_t)eax)
		{
			do
			{
				eax = SoundPendingHandles(edi);
				if (eax != vcObjectCacheHandle)
				{
					if (eax == ebp || (eax & ~0xFFFFFFu) != 0u)
						esi = 0u;
					else
					{
						edx = vcClassByType(eax >> 16);
						vcObjectCacheHandle = eax;
						esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
						vcObjectCacheData = esi;
					}
				}
				else
					esi = vcObjectCacheData;
				if ((MEM8(esi + 0x14u) & ebx) == 0u)
				{
					position = esi + 0x18u;
					sound_handle_2 = eax;
					SoundPlayPositional(sound_handle_2, position);
				}
				else
				{
					saved_eax = eax;
					if (MEM32(esi + 0x3Cu) != ebp)
					{
						sound_handle = saved_eax;
						esi = vcSoundListMove(esi, sound_handle);
						radius_2 = MEM32(esi + 0x34u);
						centre_2 = esi + 0x18u;
						entry = MEM32(esi + 0x3Cu);
						tree = SoundQuadtree;
						vcQuadtreeMove(tree, entry, centre_2, radius_2, &ignored, &ignored_2);
					}
					else
					{
						radius = MEM32(esi + 0x34u);
						centre = esi + 0x18u;
						tree = SoundQuadtree;
						object = saved_eax;
						vcQuadtreeInsert(tree, centre, radius, object, &vc_quadtree_entry, &ignored_2);
						MEM32(esi + 0x3Cu) = vc_quadtree_entry;
					}
				}
				edi++;
			} while ((int32_t)edi < SoundPendingCount);
		}
	}
	else if ((int32_t)ebp < (int32_t)eax)
	{
		stack_150 = g_esp;
		MEM32(g_esp + 0x40u) = SoundPlayerPositions(1);
		MEM32(g_esp + 0x3Cu) = g_esp + 0x18u;
		ebp = SoundPlayerAxes(1);
		do
		{
			eax = SoundPendingHandles(edi);
			if (eax != vcObjectCacheHandle)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					esi = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					esi = eax;
				}
			}
			else
				esi = vcObjectCacheData;
			edx = esi + 0x18u;
			stack_154 = edx;
			ecx = stack_154;
			eax = stack_150;
			f1 = x87_round((double)Vector3_y(SoundPlayerPositions(0)) - FLOAT_AT(ecx + 4u));
			t2 = x87_round((double)Vector3_z(SoundPlayerPositions(0)) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round((double)Vector3_x(SoundPlayerPositions(0)) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			stack_154 = edx;
			ebx = MEM32(g_esp + 0x40u);
			ecx = stack_154;
			eax = MEM32(g_esp + 0x3Cu);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
			point_b = g_esp;
			point_a = SoundListenerPosition_VA;
			f0 = Vector3DistanceSquared(point_a, point_b);
			stack_154 = float_to_bits((float)f0);
			point_b = g_esp + 0x18u;
			point_a = SoundListenerPosition_VA;
			f0 = Vector3DistanceSquared(point_a, point_b);
			if (!(f0 < x87_float(stack_154)))
			{
				stack_14C = g_esp;
				stack = g_esp + 0xCu;
				eax = stack;
				ecx = stack_14C;
				t4 = x87_round((double)Matrix3x3_zx(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 8u));
				t5 = x87_round((double)Matrix3x3_zy(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yy(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 4u)) + x87_round((double)Matrix3x3_xy(SoundPlayerAxes(0)) * FLOAT_AT(ecx))));
				t6 = x87_round((double)Matrix3x3_zz(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 8u));
				t7 = x87_round(t6 + x87_round(x87_round((double)Matrix3x3_yz(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 4u)) + x87_round((double)Matrix3x3_xz(SoundPlayerAxes(0)) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t4 + x87_round(x87_round((double)Matrix3x3_yx(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 4u)) + x87_round((double)Matrix3x3_xx(SoundPlayerAxes(0)) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
			}
			else
			{
				stack_154 = g_esp + 0x18u;
				stack = ebp;
				stack_14C = g_esp + 0xCu;
				eax = stack_14C;
				ebx = stack;
				ecx = stack_154;
				t8 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
				t9 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
				t10 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
				t11 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t11;
			}
			if ((MEM8(esi + 0x14u) & 1u) == 0u)
			{
				position = g_esp + 0xCu;
				sound_handle_2 = SoundPendingHandles(edi);
				SoundPlayPositional(sound_handle_2, position);
			}
			edi++;
		} while ((int32_t)edi < SoundPendingCount);
		ebp = 0u;
	}
	edx = SoundQuadtree;
	SoundPendingCount = ebp;
	query = g_esp + 0x24u;
	node = MEM32(edx + 4u);
	SpatialTreeCollectNearPoint(node, query);
	ebx = SoundAudibleCount;
	edi = MEM32(g_esp + 0x30u);
	esi = 0u;
	stack_150 = ebp;
	if ((int32_t)ebp < (int32_t)ebx)
	{
		ebp = vcObjectCacheHandle;
		do
		{
			eax = SoundAudibleHandles(esi);
			if (eax == 0u)
			{
				sound_handle = eax;
				esi = vcSoundListMove(esi, sound_handle);
				ebx = SoundAudibleCount;
			}
			else
			{
				ecx_2 = MEM16(esi * 4u + (SoundAudibleHandles_VA + 0x2u));
				if (ecx_2 >= 0x40u)
				{
					sound_handle = eax;
					esi = vcSoundListMove(esi, sound_handle);
					ebx = SoundAudibleCount;
				}
				else
				{
					edx = vcClassByType(ecx_2);
					if (edx == 0u)
					{
						sound_handle = eax;
						esi = vcSoundListMove(esi, sound_handle);
						ebx = SoundAudibleCount;
					}
					else
					{
						ecx = eax & 0xFFFFu;
						if ((int32_t)MEM32(edx + 0x64u) <= (int32_t)ecx || (int32_t)MEM32(ecx * 0x4Cu + MEM32(edx + 0x6Cu) + 4u) <= 0)
						{
							sound_handle = eax;
							esi = vcSoundListMove(esi, sound_handle);
							ebx = SoundAudibleCount;
						}
						else
						{
							if (eax != ebp && (eax & ~0xFFFFFFu) == 0u)
							{
								edx = vcClassByType(eax >> 16);
								ebp = eax;
								vcObjectCacheHandle = ebp;
								vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
							}
							ecx = 0u;
							if ((int32_t)edi <= 0)
							{
								sound_handle = eax;
								esi = vcSoundListMove(esi, sound_handle);
								ebx = SoundAudibleCount;
							}
							else
							{
								for (;;)
								{
									if (eax == MEM32(g_esp + 0x44u + ecx * 4u))
									{
										esi++;
										break;
									}
									ecx++;
									if ((int32_t)edi <= (int32_t)ecx)
									{
										sound_handle = eax;
										esi = vcSoundListMove(esi, sound_handle);
										ebx = SoundAudibleCount;
										break;
									}
								}
							}
						}
					}
				}
			}
		} while ((int32_t)esi < (int32_t)ebx);
		ebp = 0u;
	}
	ecx = 0u;
	if ((int32_t)ebp < (int32_t)edi)
	{
		do
		{
			eax = 0u;
			if ((int32_t)ebx <= (int32_t)ebp)
			{
				eax = stack_150;
				MEM32(g_esp + 0xC4u + eax * 4u) = MEM32(g_esp + 0x44u + ecx * 4u);
				stack_150 = eax + 1u;
			}
			else
			{
				edx = MEM32(g_esp + 0x44u + ecx * 4u);
				while (edx != SoundAudibleHandles(eax))
				{
					eax++;
					if ((int32_t)ebx <= (int32_t)eax)
					{
						eax = stack_150;
						MEM32(g_esp + 0xC4u + eax * 4u) = MEM32(g_esp + 0x44u + ecx * 4u);
						stack_150 = eax + 1u;
						break;
					}
				}
			}
			ecx++;
		} while ((int32_t)ecx < (int32_t)edi);
	}
	SoundAudibleCount = edi;
	x86_rep_movs32(SoundAudibleHandles_VA, g_esp + 0x44u, edi);
	started_handles = g_esp + 0xC4u;
	started_count = stack_150;
	ended_handles = SoundEndedHandles_VA;
	ended_count = SoundEndedCount;
	listener = SoundPlayerCount_VA;
	SoundSystemUpdate(listener, ended_count, ended_handles, started_count, started_handles, &eax, &edx);
	SoundEndedCount = ebp;
	g_esp = g_esp + 0x144u;
	*p_eax = eax;
	*p_edx = edx;
}

/* Queues a 3D sound to start at a point (SoundPendingHandles, 8 at most), unless the same sound is
   already queued over that range or has started there this frame; QuadtreeRefreshObjects starts what is
   queued. */
uint32_t SoundQueueAtPoint(uint32_t sound_handle, uint32_t sound, uint32_t position, uint32_t held)
{
	uint32_t check = 0, eax = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, node = 0, position_2 = 0, query = 0, sound_2 = 0, sphere_a = 0, sphere_b = 0;
	uint32_t saved_eax = 0, saved_held = 0, saved_sound_handle = 0;

	g_esp = g_esp - 0xB8u;
	saved_sound_handle = sound_handle;
	saved_held = held;
	eax = vcGameTime;
	position_2 = position;
	ecx = MEM32(position_2);
	MEM32(g_esp + 4u) = MEM32(position_2 + 4u);
	edx = SoundPendingCount;
	saved_eax = eax;
	eax = MEM32(position_2 + 8u);
	MEM32(g_esp) = ecx;
	MEM32(g_esp + 8u) = eax;
	MEM32(g_esp + 0x14u) = g_esp + 0x38u;
	MEM32(g_esp + 0x10u) = 0x20u;
	if ((int32_t)edx >= 8)
	{
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	ecx = MEM32(position_2);
	sound_2 = sound;
	MEM32(g_esp + 0x24u) = MEM32(sound_2 + 0x34u);
	eax = MEM32(position_2 + 4u);
	MEM32(g_esp + 0x18u) = ecx;
	ecx = MEM32(position_2 + 8u);
	edi = 0u;
	MEM32(g_esp + 0x1Cu) = eax;
	MEM32(g_esp + 0x20u) = ecx;
	if ((int32_t)edx > 0)
	{
		ecx = vcObjectCacheData;
		do
		{
			eax = SoundPendingHandles(edi);
			if (eax == vcObjectCacheHandle)
			{
				eax = ecx;
				if (eax != 0u && MEM32(eax) == MEM32(sound_2))
				{
					MEM32(g_esp + 0x34u) = MEM32(eax + 0x34u);
					MEM32(g_esp + 0x28u) = MEM32(eax + 0x18u);
					MEM32(g_esp + 0x2Cu) = MEM32(eax + 0x1Cu);
					sphere_b = g_esp + 0x28u;
					sphere_a = g_esp + 0x18u;
					MEM32(g_esp + 0x30u) = MEM32(eax + 0x20u);
					eax = SphereIntersectClassify(sphere_a, sphere_b);
					if (eax != 0u)
					{
						g_esp = g_esp + 0xB8u;
						return eax;
					}
					edx = SoundPendingCount;
					ecx = vcObjectCacheData;
				}
			}
			else if (eax != 0u && (eax & ~0xFFFFFFu) == 0u)
			{
				vcObjectCacheHandle = eax;
				ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
				vcObjectCacheData = ecx;
				eax = ecx;
				if (eax != 0u && MEM32(eax) == MEM32(sound_2))
				{
					MEM32(g_esp + 0x34u) = MEM32(eax + 0x34u);
					MEM32(g_esp + 0x28u) = MEM32(eax + 0x18u);
					MEM32(g_esp + 0x2Cu) = MEM32(eax + 0x1Cu);
					sphere_b = g_esp + 0x28u;
					sphere_a = g_esp + 0x18u;
					MEM32(g_esp + 0x30u) = MEM32(eax + 0x20u);
					eax = SphereIntersectClassify(sphere_a, sphere_b);
					if (eax != 0u)
					{
						g_esp = g_esp + 0xB8u;
						return eax;
					}
					edx = SoundPendingCount;
					ecx = vcObjectCacheData;
				}
			}
			edi++;
		} while ((int32_t)edi < (int32_t)edx);
	}
	ecx = SoundQuadtree;
	edi = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	query = g_esp;
	node = MEM32(ecx + 4u);
	SpatialTreeCollectNearPoint(node, query);
	if ((int32_t)MEM32(g_esp + 0xCu) > 0)
	{
		edx = vcObjectCacheHandle;
		ecx = vcObjectCacheData;
		do
		{
			eax = MEM32(g_esp + 0x38u + edi * 4u);
			if (eax != edx)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					edx = eax;
					ecx = vcClassByType(eax >> 16);
					vcObjectCacheHandle = edx;
					ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
					vcObjectCacheData = ecx;
					eax = ecx;
				}
			}
			else
				eax = ecx;
			if (MEM32(eax) == MEM32(sound_2))
			{
				eax = MEM32(eax + 8u) - saved_eax;
				if (eax < 0x64u)
				{
					g_esp = g_esp + 0xB8u;
					return eax;
				}
			}
			edi++;
		} while ((int32_t)edi < (int32_t)MEM32(g_esp + 0xCu));
	}
	edx = saved_sound_handle;
	SoundPendingHandles((uint32_t)SoundPendingCount) = edx;
	MEM32(sound_2 + 0x18u) = MEM32(position_2);
	MEM32(sound_2 + 0x1Cu) = MEM32(position_2 + 4u);
	ecx = saved_held;
	MEM32(sound_2 + 0x20u) = MEM32(position_2 + 8u);
	MEM32(sound_2 + 8u) = saved_eax;
	eax = MEM32(sound_2);
	MEM32(sound_2 + 0x14u) = ecx;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		eax = MEM32(eax + 4u) + MEM32(sound_2 + 8u) + 0x64u;
		MEM32(sound_2 + 0xCu) = eax;
		SoundPendingCount = SoundPendingCount + 1u;
		if ((ecx & 1u) == 0u)
		{
			check = 0u;
			handle = edx;
			g_eax = eax;
			x86_call(vcObjectReleaseLater_entry, 0x0010F19Cu, 2, handle, check);
			eax = g_eax;
			ignored = g_edx;
		}
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		eax = MEM32(eax + 4u) + MEM32(sound_2 + 8u) + 0x64u;
		MEM32(sound_2 + 0xCu) = eax;
		SoundPendingCount = SoundPendingCount + 1u;
		if ((ecx & 1u) == 0u)
		{
			check = 0u;
			handle = edx;
			g_eax = eax;
			x86_call(vcObjectReleaseLater_entry, 0x0010F19Cu, 2, handle, check);
			eax = g_eax;
			ignored = g_edx;
		}
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	eax = MEM32(eax + 4u) + MEM32(sound_2 + 8u) + 0x64u;
	MEM32(sound_2 + 0xCu) = eax;
	SoundPendingCount = SoundPendingCount + 1u;
	if ((ecx & 1u) == 0u)
	{
		check = 0u;
		handle = edx;
		g_eax = eax;
		x86_call(vcObjectReleaseLater_entry, 0x0010F19Cu, 2, handle, check);
		eax = g_eax;
		ignored = g_edx;
	}
	g_esp = g_esp + 0xB8u;
	return eax;
}

/* Plays a vcSound at a point: a sound that is not positional plays at once (SoundSlotPlayBuffer); a
   positional one only if none of its class is already playing near the point (SoundQueueAtPoint);
   nothing while the sound system is off (0x23A25C). */
uint32_t vcSoundPlayAtPoint(uint32_t sound_handle, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, held = 0, position_2 = 0, sound = 0;

	eax = sound_handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	if ((uint32_t)SoundPaused != 0u)
		return eax;
	if ((MEM8(ecx + 4u) & 1u) == 0u)
	{
		sound_handle = eax;
		eax = SoundSlotPlayBuffer(sound_handle);
		return eax;
	}
	held = 0u;
	position_2 = position;
	sound = ecx;
	sound_handle = eax;
	eax = SoundQueueAtPoint(sound_handle, sound, position_2, held);
	return eax;
}

/* Like vcSoundPlayAtPoint for a positional sound only (it does nothing for another), but keeps the
   sound's reference instead of letting it go later: the sound nodes and the pod scouts start theirs this
   way. */
uint32_t vcSoundPlayAtPointHeld(uint32_t sound_handle, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, held = 0, position_2 = 0, sound = 0;

	eax = sound_handle;
	if (eax == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		if ((MEM8(ecx + 4u) & 1u) != 0u)
		{
			held = 1u;
			position_2 = position;
			sound = ecx;
			sound_handle = eax;
			eax = SoundQueueAtPoint(sound_handle, sound, position_2, held);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		if ((MEM8(ecx + 4u) & 1u) != 0u)
		{
			held = 1u;
			position_2 = position;
			sound = ecx;
			sound_handle = eax;
			eax = SoundQueueAtPoint(sound_handle, sound, position_2, held);
		}
		return eax;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	if ((MEM8(ecx + 4u) & 1u) != 0u)
	{
		held = 1u;
		position_2 = position;
		sound = ecx;
		sound_handle = eax;
		eax = SoundQueueAtPoint(sound_handle, sound, position_2, held);
	}
	return eax;
}

/* Removes the object from the quadtree at MEM32(0x23A254) via vcQuadtreeRemove when the object's flag
   bit 1 is set, clearing its quadtree link and timing fields. */
uint32_t ObjectRemoveFromQuadtree(uint32_t object)
{
	uint32_t eax = 0, edi = 0, entry = 0, esi = 0, ignored = 0, tree = 0;

	eax = object;
	edi = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	if ((MEM8(esi + 4u) & 1u) == 0u)
		return eax;
	eax = MEM32(esi + 0x3Cu);
	if (eax != edi)
	{
		entry = eax;
		tree = SoundQuadtree;
		vcQuadtreeRemove(tree, entry, &eax, &ignored);
		MEM32(esi + 0x3Cu) = edi;
	}
	MEM32(esi + 0x14u) = edi;
	MEM32(esi + 8u) = edi;
	MEM32(esi + 0xCu) = edi;
	return eax;
}

/* Resolves the object handle and, if the object is flagged, copies a position vector into it and calls
   vcQuadtreeMove to update its quadtree node. */
uint32_t ObjectSetPosition(uint32_t object_handle, uint32_t position)
{
	uint32_t centre = 0, eax = 0, ecx = 0, edx = 0, entry = 0, ignored = 0, object_handle_2 = 0, radius = 0, tree = 0, vector3 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			eax = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(object_handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	if ((MEM8(eax + 4u) & 1u) != 0u)
	{
		vector3 = position;
		edx = eax + 0x18u;
		MEM32(edx) = Vector3_x_BITS(vector3);
		MEM32(eax + 0x1Cu) = Vector3_y_BITS(vector3);
		MEM32(eax + 0x20u) = Vector3_z_BITS(vector3);
		ecx = MEM32(eax + 0x3Cu);
		if (ecx != 0u)
		{
			radius = MEM32(eax + 0x34u);
			centre = edx;
			entry = ecx;
			tree = SoundQuadtree;
			vcQuadtreeMove(tree, entry, centre, radius, &eax, &ignored);
		}
	}
	return eax;
}

/* Sets the object's minimum and maximum range from arg1 and arg2, stores the inverse span, and calls
   vcQuadtreeMove to update its quadtree node. */
void SoundObjectSetRange(uint32_t sound, uint32_t min_range, uint32_t max_range)
{
	uint32_t centre = 0, eax = 0, ecx = 0, entry = 0, ignored = 0, ignored_2 = 0, radius = 0, sound_2 = 0, tree = 0;

	sound_2 = sound;
	if (sound_2 != vcObjectCacheHandle)
	{
		if (sound_2 == 0u || (sound_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = sound_2;
			eax = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(sound_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	if ((MEM8(eax + 4u) & 1u) != 0u)
	{
		MEM32(eax + 0x34u) = max_range;
		ecx = MEM32(eax + 0x3Cu);
		MEM32(eax + 0x30u) = min_range;
		MEMF(eax + 0x38u) = (float)x87_round(1.0 / x87_round(x87_float(max_range) - x87_float(min_range)));
		if (ecx != 0u)
		{
			radius = max_range;
			centre = eax + 0x18u;
			entry = ecx;
			tree = SoundQuadtree;
			vcQuadtreeMove(tree, entry, centre, radius, &ignored, &ignored_2);
		}
	}
}

/* Reads the object's minimum and maximum range into the pointers arg1 and arg2. */
void SoundObjectGetRange(uint32_t sound, uint32_t min_range, uint32_t max_range)
{
	uint32_t eax = 0, max_range_2 = 0, min_range_2 = 0, sound_2 = 0;

	sound_2 = sound;
	if (sound_2 != vcObjectCacheHandle)
	{
		if (sound_2 == 0u || (sound_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = sound_2;
			eax = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(sound_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	if ((MEM8(eax + 4u) & 1u) == 0u)
		return;
	min_range_2 = min_range;
	if (min_range_2 != 0u)
		MEM32(min_range_2) = MEM32(eax + 0x30u);
	max_range_2 = max_range;
	if (max_range_2 != 0u)
		MEM32(max_range_2) = MEM32(eax + 0x34u);
}

/* The copy callback of vcSound: fills the new sound with the 0x48 bytes of the other, then gives it the
   other's vcSnd (SoundSlotSetObject takes the reference). Hands back the new record. */
uint32_t vcSound_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, edx = 0, handle_2 = 0, snd = 0, sound_handle = 0, vc_sound = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_sound = source;
	x86_rep_movs32(ebx, vc_sound, 0x12u);
	MEM32(ebx) = 0u;
	snd = vcSound_snd(vc_sound);
	sound_handle = handle_2;
	SoundSlotSetObject(sound_handle, snd);
	eax = ebx;
	return eax;
}

/* The load callback of vcSound: reads its vcSnd (vcObjectLoad, given to SoundSlotSetObject) and its
   flags; a sound placed in the world (flag 1) then reads its position and three more words (+0x30,
   +0x34, +0x38). Hands back 1. */
uint32_t vcSound_Load(uint32_t handle, uint32_t sound_file, uint32_t sound)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebx = 0, file = 0, ignored = 0, ignored_2 = 0, snd_handle = 0, sound_file_2 = 0, sound_handle = 0, to = 0, vc_sound = 0;
	uint32_t saved_sound = 0, saved_handle = 0;

	saved_handle = handle;
	saved_sound = sound;
	sound_file_2 = sound_file;
	file = sound_file_2;
	eax = x86_call(vcObjectLoad_entry, 0x0010F53Du, 1, file);
	snd_handle = eax;
	sound_handle = saved_handle;
	SoundSlotSetObject(sound_handle, snd_handle);
	vc_sound = saved_sound;
	ebx = vc_sound + 4u;
	to = ebx;
	file = sound_file_2;
	x86_call(vcFileReadU32_entry, 0x0010F556u, 2, file, to);
	ignored_2 = g_edx;
	if ((MEM8(ebx) & 1u) != 0u)
	{
		count = 1u;
		buffer = vc_sound + 0x18u;
		file = sound_file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = vc_sound + 0x30u;
		file = sound_file_2;
		x86_call(vcFileReadU32_entry, 0x0010F575u, 2, file, to);
		ignored_2 = g_edx;
		to = vc_sound + 0x34u;
		file = sound_file_2;
		x86_call(vcFileReadU32_entry, 0x0010F57Fu, 2, file, to);
		ignored_2 = g_edx;
		to = vc_sound + 0x38u;
		file = sound_file_2;
		x86_call(vcFileReadU32_entry, 0x0010F589u, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = 1u;
	return eax;
}

/* Registers the vcSound class (class 0x1D) with its callbacks, after vcSnd's; makes the quadtree the
   placed sounds go in (0x23A254, over a square of 16000) and starts the sound system (SoundSystemInit). */
void vcSound_Register(void)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0;

	g_esp = g_esp - 0x6Cu;
	x86_call(vcSnd_Register_entry, 0x0010F5A9u, 0);
	x86_rep_stos32(g_esp + 0x10u, 0u, 0x17u);
	ecx = MEM32(VcSoundText_VA + 0x4u);
	arg2 = 0x100u;
	edx = g_esp;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	eax = MEM32(VcSoundText_VA);
	arg1 = edx;
	arg0 = 5u;
	MEM32(g_esp + 0x4Cu) = 0x13EE00u;
	MEM32(g_esp + 0x64u) = 0x10E160u;
	MEM32(g_esp + 0x44u) = 0x10E120u;
	MEM32(g_esp + 0x5Cu) = 0x10F4B0u;
	MEM32(g_esp + 0x48u) = 0x10E130u;
	MEM32(g_esp + 0x50u) = 0x10F530u;
	MEM32(g_esp + 0x60u) = 0x10E190u;
	MEM32(g_esp + 0x10u) = 0x1Du;
	MEM32(g_esp + 0x14u) = eax;
	MEM32(g_esp + 0x18u) = ecx;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x467A0000u;
	vcQuadtreeCreate(ecx, arg0, arg1, arg2, &eax, &edx);
	SoundQuadtree = eax;
	edx = vcSoundSystemInit();
	capacity = 0x200u;
	desc = g_esp + 0x10u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0010F65Bu, 2, desc, capacity);
	edx = g_edx;
	g_esp = g_esp + 0x6Cu;
}

/* Runs DirectSoundDoWork and then SoundStreamBufferUpdate and SpeechStreamRefill for the frame. */
void SoundUpdate(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;

	g_edx = edx;
	x86_call(DirectSoundDoWork, 0x00112B25u, 0);
	edx = g_edx;
	edx = SoundStreamBufferUpdate(edx);
	*p_edx = edx;
	SpeechStreamRefill(p_eax, p_edx);
}

void SpeechIsLoadedThunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SpeechIsLoadedThunk(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SpeechIsPlayingThunk_entry(void)
{
	g_eax = SpeechIsPlayingThunk();
	g_esp += 4u;
}

void DirectSoundLoadEffectsImageFile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectSoundLoadEffectsImageFile();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpeechStreamCreateBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpeechStreamCreateBuffer();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectSoundCreatePositionalBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DirectSoundCreatePositionalBuffer(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectSoundReleaseBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = DirectSoundReleaseBuffers(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundVoicesDuck_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = SoundVoicesDuck();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundFadeAndReleaseBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SoundFadeAndReleaseBuffers(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SoundVoiceFindOldest_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	SoundVoiceFindOldest(ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundVoiceFindIdle_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	SoundVoiceFindIdle(ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundChannelStopBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundChannelStopBuffer(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpeechStreamIsLoaded_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SpeechStreamIsLoaded(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SpeechStreamIsPlaying_entry(void)
{
	g_eax = SpeechStreamIsPlaying();
	g_esp += 4u;
}

void SpeechStreamPlay_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SpeechStreamPlay(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SpeechStreamClose_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SpeechStreamClose(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SpeechStreamRefill_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SpeechStreamRefill(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundStopAllVoices_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SoundStopAllVoices(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundSystemRestartBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SoundSystemRestartBuffers(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundVoiceChoose_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	SoundVoiceChoose(g_ebx, ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundSystemApplyMasterVolume_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SoundSystemApplyMasterVolume(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundVoicePlayOnce_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SoundVoicePlayOnce(ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SoundVoicePlayOnceThunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SoundVoicePlayOnceThunk(ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SoundVoicePlayLooped_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundVoicePlayLooped(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundSystemUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SoundSystemUpdate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundSystemReleaseAllBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SoundSystemReleaseAllBuffers(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundPlayPositional_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SoundPlayPositional(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpeechStreamOpen_entry(void)
{
	uint32_t ebx_kept = g_ebx, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	SpeechStreamOpen(g_edx, ARG32(0), &eax_out, &ecx_out, &ebp_out, &esi_out);
	g_ebx = ebx_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void SoundSystemInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SoundSystemInit();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSound_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSound_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSound_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSound_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSound_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSound_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSound_InUse_entry(void)
{
	g_eax = vcSound_InUse(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SoundSystemShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = SoundSystemShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundsPathSet_entry(void)
{
	g_eax = SoundsPathSet(ARG32(0));
	g_esp += 4u;
}

void SoundPauseSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SoundPauseSet(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundMasterVolumeSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	double f0_out;
	SoundMasterVolumeSet(ARG32(0), &eax_out, &edx_out, &f0_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void vcSoundSystemInit_entry(void)
{
	g_edx = vcSoundSystemInit();
	g_esp += 4u;
}

void vcSoundListMove_entry(void)
{
	g_esi = vcSoundListMove(g_esi, ARG32(0));
	g_esp += 4u;
}

void vcSoundSetPlayerCount_entry(void)
{
	g_eax = vcSoundSetPlayerCount(ARG32(0));
	g_esp += 4u;
}

void vcSoundSetListener_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcSoundSetListener(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundSystemReset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundSystemReset(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpeechOpen_entry(void)
{
	uint32_t ebx_kept = g_ebx, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	SpeechOpen(g_edx, ARG32(0), &eax_out, &ecx_out, &ebp_out, &esi_out);
	g_ebx = ebx_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void SpeechIsLoaded_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SpeechIsLoaded(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SpeechPlay_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SpeechPlay(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SpeechIsPlaying_entry(void)
{
	g_eax = SpeechIsPlaying();
	g_esp += 4u;
}

void SoundSlotSetObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundSlotSetObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundSlotPlayBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundSlotPlayBuffer(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundSlotPlayObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SoundSlotPlayObject(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SoundSlotPlayVoice_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SoundSlotPlayVoice(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectStopSoundChannelBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectStopSoundChannelBuffer(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectCreateFromDefinition_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectCreateFromDefinition(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpatialTreeCollectNearPoint_entry(void)
{
	SpatialTreeCollectNearPoint(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void QuadtreeRefreshObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	QuadtreeRefreshObjects(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SoundQueueAtPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SoundQueueAtPoint(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSoundPlayAtPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSoundPlayAtPoint(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSoundPlayAtPointHeld_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSoundPlayAtPointHeld(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectRemoveFromQuadtree_entry(void)
{
	g_eax = ObjectRemoveFromQuadtree(ARG32(0));
	g_esp += 4u;
}

void ObjectSetPosition_entry(void)
{
	g_eax = ObjectSetPosition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SoundObjectSetRange_entry(void)
{
	SoundObjectSetRange(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SoundObjectGetRange_entry(void)
{
	SoundObjectGetRange(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void vcSound_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSound_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSound_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSound_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSound_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcSound_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SoundUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SoundUpdate(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}
