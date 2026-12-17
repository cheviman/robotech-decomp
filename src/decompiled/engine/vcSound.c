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
void SpeechIsLoadedThunk(uint32_t *p_loaded, uint32_t *p_ecx)
{
	SpeechIsLoaded(p_loaded, p_ecx);
}

/* Returns the result of SpeechIsPlaying. */
uint32_t SpeechIsPlayingThunk(void)
{
	return SpeechIsPlaying();
}

typedef volatile struct
{
	uint8_t gap_0[8];
	uint32_t at_8[2];
} DirectSoundLoadEffectsImageFile_Locals;

/* Opens the effects image file at 0x1A8A3C with xapi_CreateFileA, seeks and reads it with xapi_ReadFile
   into crt_malloc memory, hands the data to IDirectSound_DownloadEffectsImage, then crt_free's it and
   closes the handle with xapi_CloseHandle. */
void DirectSoundLoadEffectsImageFile(void)
{
	DirectSoundLoadEffectsImageFile_Locals *local = NULL;
	uint32_t arg0 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (DirectSoundLoadEffectsImageFile_Locals *)XBOX_PTR(frame);
	x86_call(xapi_CreateFileA, 0x0010C68Du, 6, DirectSoundEffectsImagePath_VA, 0x80000000u, 0u, 0u, 3u, 0u);
	eax = g_eax;
	edx = g_edx;
	edi = eax;
	if (edi == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	g_edx = edx;
	x86_call(xapi_SetFilePointer, 0x0010C6A9u, 4, edi, 0u, 0u, 2u);
	eax = g_eax;
	edx = g_edx;
	ebx = eax;
	g_edx = edx;
	x86_call(xapi_SetFilePointer, 0x0010C6B7u, 4, edi, 0u, 0u, 0u);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_malloc, 0x0010C6BDu, 1, ebx);
	eax = g_eax;
	esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	x86_call(xapi_ReadFile, 0x0010C6D5u, 5, edi, esi, ebx, frame, 0u);
	eax = g_eax;
	edx = g_edx;
	if (eax == 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0010C6DFu, 1, esi);
		x86_call(xapi_CloseHandle, 0x0010C6E8u, 1, edi);
		g_esp = g_esp + 0x10u;
		return;
	}
	edx = frame + 8u;
	arg0 = DirectSound;
	local->at_8[0] = 0xFFFFFFFFu;
	local->at_8[1] = 1u;
	g_edx = edx;
	x86_call(IDirectSound_DownloadEffectsImage, 0x0010C718u, 5, arg0, esi, ebx, edx, frame + 4u);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0010C720u, 1, esi);
	x86_call(xapi_CloseHandle, 0x0010C729u, 1, edi);
	g_esp = g_esp + 0x10u;
}

/* Creates the speech's streaming buffer (XADPCM, 44100 Hz) into SpeechStreamBuffer. */
void SpeechStreamCreateBuffer(void)
{
	uint32_t ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	x86_rep_stos32(frame + 0x14u, 0u, 6u);
	edx = frame + 0x14u;
	MEM32(frame + 0x10u) = 0u;
	ecx = frame;
	MEM16(frame) = 0x69u;
	MEM16(frame + 2u) = 1u;
	MEM32(frame + 4u) = 0xAC44u;
	MEM16(frame + 0xCu) = 0x24u;
	MEM32(frame + 8u) = 0x60E6u;
	MEM16(frame + 0xEu) = 4u;
	MEM16(frame + 0x10u) = 2u;
	MEM16(frame + 0x12u) = 0x40u;
	MEM32(frame + 0x14u) = 0x18u;
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x20u) = ecx;
	MEM32(frame + 0x18u) = 0x180u;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(DirectSoundCreateBuffer, 0x0010C7CAu, 2, edx, SpeechStreamBuffer_VA);
	g_esp = g_esp + 0x2Cu;
}

/* Creates a DirectSound buffer sized from arg0 with DirectSoundCreateBuffer and, when a distance is
   given, configures it with IDirectSoundBuffer_SetI3DL2Source, IDirectSoundBuffer_SetMinDistance and
   IDirectSoundBuffer_SetMaxDistance. */
uint32_t DirectSoundCreatePositionalBuffer(uint16_t channels, uint32_t sample_rate, uint32_t positional)
{
	uint32_t carry = 0;
	uint16_t eax = 0;
	uint32_t arg0 = 0, ecx = 0, edx = 0, esi = 0, frame = 0, positional_2 = 0, sample_rate_2 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	sample_rate_2 = sample_rate;
	MEM32(frame + 4u) = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	MEM32(frame + 0x14u) = 0u;
	eax = (uint16_t)channels;
	MEM16(frame + 6u) = eax;
	eax = (uint16_t)((eax * 9u) << 2);
	MEM32(frame + 8u) = sample_rate_2;
	MEM16(frame + 0x10u) = eax;
	x86_rep_stos32(frame + 0x18u, 0u, 6u);
	positional_2 = positional;
	edx = ((uint16_t)eax * sample_rate_2) >> 6;
	esi = 0u;
	ecx = positional_2;
	carry = ecx != 0u;
	ecx = 0u - ecx;
	MEM32(frame + 0xCu) = edx;
	edx = frame;
	MEM32(frame + 0x24u) = frame + 4u;
	MEM32(frame) = 0u;
	MEM16(frame + 4u) = 0x69u;
	MEM16(frame + 0x12u) = 4u;
	MEM16(frame + 0x14u) = 2u;
	MEM16(frame + 0x16u) = 0x40u;
	MEM32(frame + 0x18u) = 0x18u;
	MEM32(frame + 0x20u) = 0u;
	ecx = ((ecx - ecx - carry) & 0x10u) + 0x80u;
	MEM32(frame + 0x1Cu) = ecx;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(DirectSoundCreateBuffer, 0x0010C87Du, 2, frame + 0x18u, edx);
	if (positional_2 != 0u)
	{
		arg0 = MEM32(frame);
		MEM32(frame + 0x30u) = esi;
		MEM32(frame + 0x34u) = esi;
		MEM32(frame + 0x38u) = 0xFFFFD8F0u;
		MEM32(frame + 0x3Cu) = 0xFFFFD8F0u;
		MEM32(frame + 0x40u) = esi;
		MEM32(frame + 0x44u) = esi;
		MEM32(frame + 0x48u) = esi;
		MEM32(frame + 0x4Cu) = esi;
		MEM32(frame + 0x50u) = esi;
		x86_call(IDirectSoundBuffer_SetI3DL2Source, 0x0010C8BAu, 3, arg0, frame + 0x30u, esi);
		x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010C8CBu, 3, MEM32(frame), 0x42C80000u, 1u);
		x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010C8DCu, 3, MEM32(frame), 0x43FA0000u, 1u);
	}
	g_esp = g_esp + 0x54u;
	return MEM32(frame);
}

/* Walks the buffer table from 0x239754 to 0x23A154 clearing each entry with
   IDirectSoundBuffer_SetBufferData and IDirectSoundBuffer_Release, then releases the buffer at 0x227708. */
uint32_t DirectSoundReleaseBuffers(uint32_t edx)
{
	uint32_t eax = 0, sound_voice_buffer_ptr = 0, speech_buffer = 0, voice_ptr = 0;

	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		eax = MEM32(sound_voice_buffer_ptr);
		if (eax != 0u)
		{
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010C907u, 3, eax, 0u, 0u);
			edx = g_edx;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Release, 0x0010C90Fu, 1, MEM32(sound_voice_buffer_ptr));
			edx = g_edx;
		}
		voice_ptr = sound_voice_buffer_ptr - 0x14u;
		eax = 0u;
		sound_voice_buffer_ptr += 0x28u;
		x86_rep_stos32(voice_ptr, 0u, 0xAu);
	} while ((int32_t)sound_voice_buffer_ptr < 0x23A154);
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x0010C934u, 3, SpeechStreamBuffer, eax, eax);
	speech_buffer = SpeechStreamBuffer;
	g_edx = speech_buffer;
	x86_call(IDirectSoundBuffer_Release, 0x0010C940u, 1, speech_buffer);
	speech_buffer = g_edx;
	return speech_buffer;
}

/* Lowers the 64 voices to the volume of 0.45 of the master (SoundSystemApplyMasterVolume gives them
   0.75) while a spoken line plays, and stops the fade back (SoundFadeStepsLeft -1). */
uint32_t SoundVoicesDuck(void)
{
	uint32_t edx = 0, sound_voice_buffer_ptr = 0, volume = 0;
	uint64_t t1 = 0;
	double f0 = 0;

	f0 = x87_round(1.0 - x87_round((double)SoundMasterVolumeApplied * 0.45000002f));
	t1 = x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	edx = t1 >> 32;
	volume = 0xFFFFD8F0u - t1;
	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetVolume, 0x0010C999u, 2, MEM32(sound_voice_buffer_ptr), volume);
		edx = g_edx;
		sound_voice_buffer_ptr += 0x28u;
	} while ((int32_t)sound_voice_buffer_ptr < 0x23A154);
	SoundFadeStepsLeft = 0xFFFFFFFFu;
	return edx;
}

/* Fades every sound buffer in the 0x239754 array by calling IDirectSoundBuffer_SetVolume while the
   global fade counter 0x1B8160 is non-negative, then for each buffer whose IDirectSoundBuffer_GetStatus
   shows it stopped, releases it with IDirectSoundBuffer_SetBufferData and vcObjectRelease. */
void SoundFadeAndReleaseBuffers(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, frame = 0, sound_voice_buffer_ptr = 0, voice_offset = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	MEM32(frame) = *p_ecx;
	eax = SoundFadeStepsLeft;
	ebx = 0u;
	if ((int32_t)eax >= 0)
	{
		f0 = x87_round(1.0 - x87_round(x87_round(x87_round(1.0 - x87_round(x87_round((double)(int32_t)SoundFadeStepsLeft * 0.06666667f) * 0.4f)) * (double)SoundMasterVolumeApplied) * 0.75));
		edi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
		voice_offset = 0u;
		do
		{
			x86_call(IDirectSoundBuffer_SetVolume, 0x0010CA2Du, 2, MEM32(voice_offset + SoundVoice_buffer_VA(SoundVoices_VA)), edi);
			eax = g_eax;
			voice_offset += 0x28u;
		} while (voice_offset < 0xA00u);
		SoundFadeStepsLeft = SoundFadeStepsLeft - 1u;
	}
	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	edi = 0x40u;
	do
	{
		if (MEM32(sound_voice_buffer_ptr - 0x10u) == ebx && MEM32(sound_voice_buffer_ptr - 0xCu) == ebx)
		{
			edx = MEM32(sound_voice_buffer_ptr);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_GetStatus, 0x0010CA5Fu, 2, edx, frame);
			eax = g_eax;
			edx = g_edx;
			if (eax == 0u && (MEM8(frame) & 5u) == 0u)
			{
				g_edx = edx;
				x86_call(IDirectSoundBuffer_SetBufferData, 0x0010CA74u, 3, MEM32(sound_voice_buffer_ptr), ebx, ebx);
				eax = g_eax;
				t1 = MEM32(sound_voice_buffer_ptr + 4u);
				MEM32(sound_voice_buffer_ptr - 0x10u) = 1u;
				if (t1 == ebx)
				{
					g_eax = eax;
					eax = vcObjectRelease(MEM32(sound_voice_buffer_ptr - 8u));
				}
				MEM32(sound_voice_buffer_ptr - 8u) = ebx;
				MEM32(sound_voice_buffer_ptr + 4u) = ebx;
			}
		}
		t2 = edi;
		edi = t2 - 1u;
		sound_voice_buffer_ptr += 0x28u;
	} while (t2 != 1u);
	*p_ecx = MEM32(frame);
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Picks, in the vcSnd's range of voices (stereo 0 to 7; mono 8 to 15, or 16 to 63 for a positional one),
   the one started longest ago that is neither looping nor paused; -1 for none. */
void SoundVoiceFindOldest(uint32_t positional, uint32_t *p_eax, uint32_t *p_snd, uint32_t *p_edx)
{
	uint32_t snd = *p_snd;
	uint32_t last_voice = 0, oldest_time = 0, start_time = 0, voice_time_ptr = 0;

	oldest_time = *p_eax;
	*p_eax = 0xFFFFFFFFu;
	if ((((uint8_t)vcSnd_flags(snd)) & 1u) == 0u)
	{
		snd = 0u;
		last_voice = 7u;
	}
	else if (positional == 0u)
	{
		snd = 8u;
		last_voice = 0xFu;
	}
	else
	{
		snd = 0x10u;
		last_voice = 0x3Fu;
	}
	voice_time_ptr = snd * 5u * 8u + SoundVoices_VA;
	if (last_voice < snd)
	{
		*p_snd = snd;
		*p_edx = voice_time_ptr;
		return;
	}
	voice_time_ptr += 0x24u;
	do
	{
		start_time = MEM32(voice_time_ptr);
		if (start_time < oldest_time && MEM32(voice_time_ptr - 0xCu) == 0u && MEM32(voice_time_ptr - 0x1Cu) == 0u)
		{
			*p_eax = snd;
			oldest_time = start_time;
		}
		snd++;
		voice_time_ptr += 0x28u;
	} while (snd <= last_voice);
	*p_snd = snd;
	*p_edx = voice_time_ptr;
}

/* Picks the first idle voice of the vcSnd's range (stereo 0 to 7; mono 8 to 15, or 16 to 63 for a
   positional one); -1 for none. */
void SoundVoiceFindIdle(uint32_t positional, uint32_t *p_snd, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t snd = *p_snd;

	if ((((uint8_t)vcSnd_flags(snd)) & 1u) == 0u)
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
	uint32_t buffer = 0, eax = 0, voice_ptr = 0, voice_serial = 0;

	eax = vcSound_voice(sound);
	if (eax != 0u)
	{
		voice_ptr = (eax & 0xFFu) * 5u;
		voice_serial = MEM32(voice_ptr * 8u + SoundVoices_VA);
		voice_ptr = voice_ptr * 8u + SoundVoices_VA;
		eax = eax >> 8;
		if (voice_serial == eax)
		{
			buffer = SoundVoice_buffer(voice_ptr);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010CC26u, 1, buffer);
			eax = x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010CC2Eu, 2, buffer, 0u);
			SoundVoice_idle(voice_ptr) = 1u;
		}
	}
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
} SpeechStreamIsLoaded_Locals;

/* Whether the line's first read is done (xapi_GetOverlappedResult); 1 with no file open. */
void SpeechStreamIsLoaded(uint32_t *p_eax, uint32_t *p_ecx)
{
	SpeechStreamIsLoaded_Locals *local = NULL;
	uint32_t eax = 0, frame = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (SpeechStreamIsLoaded_Locals *)XBOX_PTR(frame);
	local->at_0 = *p_ecx;
	eax = SpeechStreamFile;
	if (eax == 0xFFFFFFFFu)
	{
		eax = 1u;
		*p_ecx = local->at_0;
		g_esp = g_esp + 4u;
		*p_eax = eax;
		return;
	}
	if ((uint32_t)SpeechStreamFirstReadDone == 0u && (uint32_t)SpeechStreamPaused == 0u)
	{
		x86_call(xapi_GetOverlappedResult, 0x0010CC78u, 4, eax, SpeechStreamOverlapped_VA, frame, 0u);
		eax = g_eax;
		if (eax != 0u)
			SpeechStreamFirstReadDone = 1u;
	}
	eax = SpeechStreamFirstReadDone;
	*p_ecx = local->at_0;
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Whether a spoken line is playing (SpeechStreamPlaying). */
uint32_t SpeechStreamIsPlaying(void)
{
	return SpeechStreamPlaying;
}

/* With a line open, ducks the other voices (SoundVoicesDuck) and plays its buffer, looped while there
   are bytes left to read. */
void SpeechStreamPlay(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, play_flags = 0;

	eax = SpeechStreamFile;
	play_flags = 0u;
	if (eax == 0xFFFFFFFFu)
	{
		*p_eax = eax;
		return;
	}
	eax = SpeechStreamBytesLeft;
	SpeechStreamPlaying = 1u;
	if ((int32_t)eax > 0)
		play_flags = 1u;
	SoundVoicesDuck();
	x86_call(IDirectSoundBuffer_Play, 0x0010CCDAu, 4, SpeechStreamBuffer, 0u, 0u, play_flags);
	eax = g_eax;
	*p_ecx = g_ecx;
	*p_eax = eax;
}

/* Stops the speech's buffer and closes its file, and starts the 15 steps that bring the other voices
   back from the duck (SoundFadeStepsLeft); one not playing yet only has its read cancelled and its file
   closed. */
void SpeechStreamClose(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0;

	eax = SpeechStreamFile;
	if (eax == 0xFFFFFFFFu)
	{
		*p_eax = eax;
		return;
	}
	if ((uint32_t)SpeechStreamPlaying == 0u)
	{
		x86_call(xapi_CancelIo, 0x0010CD2Bu, 1, eax);
		x86_call(xapi_CloseHandle, 0x0010CD36u, 1, SpeechStreamFile);
		eax = g_eax;
		*p_edx = g_edx;
	}
	else
	{
		g_edx = *p_edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010CCFFu, 1, SpeechStreamBuffer);
		x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010CD0Du, 2, SpeechStreamBuffer, 0u);
		x86_call(xapi_CloseHandle, 0x0010CD19u, 1, SpeechStreamFile);
		eax = g_eax;
		*p_edx = g_edx;
		SoundFadeStepsLeft = 0xFu;
	}
	SpeechStreamFile = 0xFFFFFFFFu;
	SpeechStreamPlaying = 0u;
	SpeechStreamPaused = 0u;
	*p_eax = eax;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} SpeechStreamRefill_Locals;

/* Once a SoundUpdate while a line plays: reads the next 0x9000 bytes into the half of SpeechStreamData
   the buffer has left, sets the play region on the last chunk and closes the stream when it has played. */
void SpeechStreamRefill(uint32_t *p_eax, uint32_t *p_edx)
{
	SpeechStreamRefill_Locals *local = NULL;
	uint32_t zero = 0, carry = 0;
	uint32_t chunk_ptr = 0, ecx = 0, frame = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (SpeechStreamRefill_Locals *)XBOX_PTR(frame);
	*p_eax = SpeechStreamPaused;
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
	g_edx = *p_edx;
	x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x0010CD94u, 3, *p_edx, frame, frame + 8u);
	*p_edx = g_edx;
	g_edx = *p_edx;
	x86_call(IDirectSoundBuffer_GetStatus, 0x0010CDA5u, 2, SpeechStreamBuffer, frame + 4u);
	*p_edx = g_edx;
	if (local->at_4 == 0u)
	{
		g_esp = g_esp + 0xCu;
		SpeechStreamClose(p_eax, p_edx);
		return;
	}
	*p_edx = SpeechStreamBytesLeft;
	*p_eax = local->at_0;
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
		g_edx = *p_edx;
		x86_call(IDirectSoundBuffer_Play, 0x0010CF06u, 4, *p_edx, 0u, 0u, 0u);
		*p_edx = g_edx;
		g_edx = *p_edx;
		x86_call(IDirectSoundBuffer_SetPlayRegion, 0x0010CF1Au, 3, SpeechStreamBuffer, 0u, SpeechStreamEndOffset);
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
		chunk_ptr = SpeechStreamData_VA + 0x9000u;
	}
	else if (ecx != 0u)
		chunk_ptr = SpeechStreamData_VA;
	else
	{
		carry = *p_eax < 0x9000u;
		if (carry == 0u || ecx != 0u)
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		chunk_ptr = SpeechStreamData_VA + 0x9000u;
	}
	SpeechOverlapped_offset(SpeechStreamOverlapped_VA) = SpeechStreamFileOffset;
	if ((int32_t)*p_edx > 0x9000)
	{
		x86_call(xapi_ReadFile, 0x0010CE9Eu, 5, SpeechStreamFile, chunk_ptr, 0x9000u, 0u, SpeechStreamOverlapped_VA);
		SpeechStreamFileOffset = SpeechStreamFileOffset + 0x9000u;
		*p_edx = SpeechStreamRefillToggle;
		zero = *p_edx == 0u;
		*p_eax = SpeechStreamBytesLeft - 0x9000u;
		SpeechStreamBytesLeft = *p_eax;
		SpeechStreamRefillToggle = zero;
		g_esp = g_esp + 0xCu;
		return;
	}
	x86_rep_stos32(chunk_ptr, 0u, 0x2400u);
	x86_call(xapi_ReadFile, 0x0010CE2Cu, 5, SpeechStreamFile, chunk_ptr, 0x9000u, 0u, SpeechStreamOverlapped_VA);
	*p_eax = SpeechStreamRefillToggle;
	SpeechStreamEndOffset = SpeechStreamBytesLeft - SpeechStreamData_VA + chunk_ptr;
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
	x86_call(IDirectSoundBuffer_Play, 0x0010CE5Cu, 4, SpeechStreamBuffer, 0u, 0u, 0u);
	x86_call(IDirectSoundBuffer_SetPlayRegion, 0x0010CE70u, 3, SpeechStreamBuffer, 0u, SpeechStreamEndOffset);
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
	uint32_t ebx = 0, edi = 0, sound_voice_buffer_ptr = 0, voice_buffer = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	ebx = 1u;
	SoundsSuspended = 1u;
	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	edi = 0x40u;
	do
	{
		if (MEM32(sound_voice_buffer_ptr - 0x10u) == 0u)
		{
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010CFB7u, 1, MEM32(sound_voice_buffer_ptr));
			edx = g_edx;
			MEM32(sound_voice_buffer_ptr - 0xCu) = ebx;
		}
		t1 = edi;
		edi = t1 - 1u;
		sound_voice_buffer_ptr += 0x28u;
	} while (t1 != 1u);
	if (SpeechStreamFile != 0xFFFFFFFFu)
	{
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010CFD5u, 1, SpeechStreamBuffer);
		SpeechStreamPaused = ebx;
	}
	f0 = x87_round(1.0 - x87_round((double)SoundMasterVolumeApplied * 0.75));
	edi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		voice_buffer = MEM32(sound_voice_buffer_ptr);
		g_edx = voice_buffer;
		x86_call(IDirectSoundBuffer_SetVolume, 0x0010D01Bu, 2, voice_buffer, edi);
		*p_eax = g_eax;
		voice_buffer = g_edx;
		sound_voice_buffer_ptr += 0x28u;
	} while ((int32_t)sound_voice_buffer_ptr < 0x23A154);
	SoundFadeStepsLeft = 0xFFFFFFFFu;
	*p_edx = voice_buffer;
}

/* After SoundStopAllVoices: with arg0 0 plays the paused voices and the speech again; with 1 releases
   the voices that do not loop and closes the speech (SpeechStreamClose). */
void SoundSystemRestartBuffers(uint32_t release, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t edi = 0, play_flags = 0, release_2 = 0, sound_voice_sound_ptr = 0, voices_left = 0;
	uint32_t saved_edi = 0, saved_edi_2 = 0;
	uint32_t t1 = 0;

	release_2 = release;
	edi = 0u;
	SoundsSuspended = 0u;
	sound_voice_sound_ptr = SoundVoice_sound_VA(SoundVoices_VA);
	voices_left = 0x40u;
	do
	{
		if (MEM32(sound_voice_sound_ptr - 4u) != edi)
		{
			saved_edi = edi;
			saved_edi_2 = edi;
			if (release_2 == edi || MEM32(sound_voice_sound_ptr + 0xCu) != edi)
			{
				g_edx = edx;
				x86_call(IDirectSoundBuffer_Play, 0x0010D099u, 4, MEM32(sound_voice_sound_ptr + 8u), edi, saved_edi_2, saved_edi);
				edx = g_edx;
			}
			else
			{
				g_edx = edx;
				x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D079u, 3, MEM32(sound_voice_sound_ptr + 8u), saved_edi_2, saved_edi);
				edx = MEM32(sound_voice_sound_ptr);
				MEM32(sound_voice_sound_ptr - 8u) = 1u;
				vcObjectRelease(edx);
				MEM32(sound_voice_sound_ptr) = edi;
			}
		}
		MEM32(sound_voice_sound_ptr - 4u) = edi;
		t1 = voices_left;
		voices_left = t1 - 1u;
		sound_voice_sound_ptr += 0x28u;
	} while (t1 != 1u);
	if (release_2 != edi)
	{
		*p_edx = edx;
		SpeechStreamClose(p_eax, p_edx);
		return;
	}
	*p_eax = SpeechStreamFile;
	play_flags = 0u;
	if (*p_eax == 0xFFFFFFFFu)
	{
		*p_edx = edx;
		return;
	}
	if ((int32_t)edi < SpeechStreamBytesLeft || (int32_t)edi < SpeechStreamEndOffset)
		play_flags = 1u;
	edx = SoundVoicesDuck();
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Play, 0x0010D0E4u, 4, SpeechStreamBuffer, edi, edi, play_flags);
	*p_eax = g_eax;
	edx = g_edx;
	SpeechStreamPaused = edi;
	*p_edx = edx;
}

/* The voice a vcSnd is to play on: an idle one of its range (SoundVoiceFindIdle), else the oldest
   (SoundVoiceFindOldest); -1 for none. */
void SoundVoiceChoose(uint32_t positional, uint32_t time, uint32_t *p_voice, uint32_t *p_sound, uint32_t *p_edx)
{
	uint32_t eax = 0, snd = 0, snd_record = 0, vc_snd = 0;
	uint32_t time_2 = 0;

	time_2 = time;
	snd = vcSound_snd(*p_sound);
	if (snd == vcObjectCacheHandle)
	{
		snd_record = vcObjectCacheData;
		eax = snd_record;
		SoundVoiceFindIdle(positional, &eax, p_sound, p_edx);
		if (eax == 0xFFFFFFFFu)
		{
			eax = time_2;
			*p_sound = snd_record;
			SoundVoiceFindOldest(positional, &eax, p_sound, p_edx);
		}
		*p_voice = eax;
		return;
	}
	if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
	{
		snd_record = 0u;
		eax = snd_record;
		SoundVoiceFindIdle(positional, &eax, p_sound, p_edx);
		if (eax == 0xFFFFFFFFu)
		{
			eax = time_2;
			*p_sound = snd_record;
			SoundVoiceFindOldest(positional, &eax, p_sound, p_edx);
		}
		*p_voice = eax;
		return;
	}
	vcObjectCacheHandle = snd;
	vc_snd = MEM32((snd & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd >> 16)));
	vcObjectCacheData = vc_snd;
	snd_record = vc_snd;
	eax = snd_record;
	SoundVoiceFindIdle(positional, &eax, p_sound, p_edx);
	if (eax == 0xFFFFFFFFu)
	{
		eax = time_2;
		*p_sound = snd_record;
		SoundVoiceFindOldest(positional, &eax, p_sound, p_edx);
	}
	*p_voice = eax;
}

/* Keeps the master volume (SoundMasterVolumeApplied) and gives the 64 voices the volume of 0.75 of it
   and the speech's buffer that of the whole. */
void SoundSystemApplyMasterVolume(uint32_t volume, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edi = 0, edx = 0, sound_voice_buffer_ptr = 0;
	uint32_t volume_3 = 0;
	double f0 = 0;

	volume_3 = volume;
	f0 = x87_round(1.0 - x87_round(x87_float(volume) * 0.75));
	edi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	SoundMasterVolumeApplied_BITS = volume;
	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		x86_call(IDirectSoundBuffer_SetVolume, 0x0010D1B9u, 2, MEM32(sound_voice_buffer_ptr), edi);
		sound_voice_buffer_ptr += 0x28u;
	} while ((int32_t)sound_voice_buffer_ptr < 0x23A154);
	f0 = x87_round(1.0 - x87_float(volume_3));
	edx = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetVolume, 0x0010D1FAu, 2, SpeechStreamBuffer, edx);
	*p_eax = g_eax;
	edx = g_edx;
	*p_edx = edx;
}

/* Plays a vcSnd once on the voice SoundVoiceChoose gives, taking a reference on it. Hands back the
   voice's number with its play count above it (SoundVoice.play_count), 0 when it cannot. */
void SoundVoicePlayOnce(uint32_t sound, uint32_t *p_voice, uint32_t *p_ecx)
{
	uint32_t buffer = 0, ebp = 0, edx = 0, result = 0, snd = 0, snd_2 = 0, vc_snd = 0, voice = 0, voice_2 = 0, voice_ptr = 0;
	uint32_t result_3 = 0, result_2 = 0, sound_3 = 0;

	sound_3 = sound;
	*p_ecx = sound;
	snd = vcSound_snd(*p_ecx);
	if (snd != vcObjectCacheHandle)
	{
		if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
			result_2 = 0u;
		else
		{
			vcObjectCacheHandle = snd;
			vc_snd = MEM32((snd & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd >> 16)));
			vcObjectCacheData = vc_snd;
			result_2 = vc_snd;
		}
	}
	else
		result_2 = vcObjectCacheData;
	result = vcGameTime;
	result_3 = result;
	SoundVoiceChoose(0u, result, &voice, p_ecx, &edx);
	voice_2 = voice;
	if (voice_2 == 0xFFFFFFFFu)
	{
		result = 0u;
		*p_voice = result;
		return;
	}
	voice_ptr = voice_2 * 5u;
	buffer = MEM32(voice_ptr * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
	voice_ptr = voice_ptr * 8u + SoundVoices_VA;
	ebp = 0u;
	if (buffer == 0u)
	{
		result = 0u;
		*p_voice = result;
		return;
	}
	if (SoundVoice_sound(voice_ptr) != ebp)
	{
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010D2A8u, 1, buffer);
		edx = g_edx;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D2B3u, 3, SoundVoice_buffer(voice_ptr), ebp, ebp);
		if (SoundVoice_looping(voice_ptr) == ebp)
			vcObjectRelease(SoundVoice_sound(voice_ptr));
		SoundVoice_sound(voice_ptr) = ebp;
		SoundVoice_play_count(voice_ptr) = ebp;
		SoundVoice_looping(voice_ptr) = ebp;
		SoundVoice_paused(voice_ptr) = ebp;
	}
	result = result_2;
	edx = MEM32(result + 0x1Cu);
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D2E1u, 3, buffer, MEM32(result + 0x20u), edx);
	result = g_eax;
	*p_ecx = g_ecx;
	if (result != 0u)
	{
		result = 0u;
		*p_voice = result;
		return;
	}
	x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010D2ECu, 2, buffer, ebp);
	x86_call(IDirectSoundBuffer_Play, 0x0010D2F5u, 4, buffer, ebp, ebp, ebp);
	result = g_eax;
	*p_ecx = g_ecx;
	if (result != 0u)
	{
		SoundVoice_idle(voice_ptr) = 1u;
		SoundVoice_sound(voice_ptr) = ebp;
		SoundVoice_looping(voice_ptr) = ebp;
		result = 0u;
		*p_voice = result;
		return;
	}
	SoundVoice_idle(voice_ptr) = ebp;
	snd_2 = vcSound_snd(sound_3);
	SoundVoice_start_time(voice_ptr) = result_3;
	*p_ecx = snd_2;
	SoundVoice_play_count(voice_ptr)++;
	SoundVoice_sound(voice_ptr) = snd_2;
	MEM8(SoundVoice_play_count_VA(voice_ptr) + 0x3u) = 0u;
	SoundVoice_looping(voice_ptr) = ebp;
	vcObjectAddRef(*p_ecx);
	result = (SoundVoice_play_count(voice_ptr) << 8) | (voice_2 & 0xFFu);
	*p_voice = result;
}

/* A jump to SoundVoicePlayOnce. */
void SoundVoicePlayOnceThunk(uint32_t sound, uint32_t *p_voice, uint32_t *p_ecx)
{
	SoundVoicePlayOnce(sound, p_voice, p_ecx);
}

/* Plays a vcSnd looped on the voice SoundVoiceChoose gives (SoundVoice.looping), as SoundVoicePlayOnce
   does once. */
uint32_t SoundVoicePlayLooped(uint32_t sound)
{
	uint32_t buffer = 0, eax = 0, ebp = 0, edx = 0, snd = 0, snd_2 = 0, vc_snd = 0, vc_sound = 0, voice = 0, voice_2 = 0, voice_ptr = 0;
	uint32_t saved_eax = 0, stack = 0, sound_3 = 0;

	sound_3 = sound;
	vc_sound = sound;
	snd_2 = vcSound_snd(vc_sound);
	if (snd_2 != vcObjectCacheHandle)
	{
		if (snd_2 == 0u || (snd_2 & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = snd_2;
			vc_snd = MEM32((snd_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd_2 >> 16)));
			vcObjectCacheData = vc_snd;
			stack = vc_snd;
		}
	}
	else
		stack = vcObjectCacheData;
	eax = vcGameTime;
	saved_eax = eax;
	SoundVoiceChoose(0u, eax, &voice, &vc_sound, &edx);
	voice_2 = voice;
	if (voice_2 == 0xFFFFFFFFu)
		return 0u;
	voice_ptr = voice_2 * 5u;
	buffer = MEM32(voice_ptr * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
	voice_ptr = voice_ptr * 8u + SoundVoices_VA;
	ebp = 0u;
	if (buffer == 0u)
		return 0u;
	if (SoundVoice_sound(voice_ptr) != ebp)
	{
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x0010D408u, 1, buffer);
		edx = g_edx;
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D413u, 3, SoundVoice_buffer(voice_ptr), ebp, ebp);
		if (SoundVoice_looping(voice_ptr) == ebp)
			vcObjectRelease(SoundVoice_sound(voice_ptr));
		SoundVoice_sound(voice_ptr) = ebp;
	}
	if (SoundVoice_sound(voice_ptr) != vcSound_snd(sound_3))
	{
		eax = stack;
		edx = MEM32(eax + 0x20u);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D444u, 3, buffer, edx, MEM32(eax + 0x1Cu));
		eax = g_eax;
		if (eax != 0u)
		{
			SoundVoice_idle(voice_ptr) = 1u;
			SoundVoice_sound(voice_ptr) = ebp;
			SoundVoice_looping(voice_ptr) = ebp;
			return 0u;
		}
	}
	if (SoundVoice_idle(voice_ptr) == ebp)
		x86_call(IDirectSoundBuffer_SetCurrentPosition, 0x0010D454u, 2, buffer, ebp);
	x86_call(IDirectSoundBuffer_Play, 0x0010D45Eu, 4, buffer, ebp, ebp, 1u);
	eax = g_eax;
	if (eax != 0u)
	{
		SoundVoice_idle(voice_ptr) = 1u;
		SoundVoice_sound(voice_ptr) = ebp;
		SoundVoice_looping(voice_ptr) = ebp;
		return 0u;
	}
	SoundVoice_idle(voice_ptr) = ebp;
	snd = vcSound_snd(sound_3);
	SoundVoice_play_count(voice_ptr)++;
	SoundVoice_sound(voice_ptr) = snd;
	SoundVoice_start_time(voice_ptr) = saved_eax;
	MEM8(SoundVoice_play_count_VA(voice_ptr) + 0x3u) = 0u;
	SoundVoice_looping(voice_ptr) = 1u;
	vcObjectAddRef(snd);
	return (SoundVoice_play_count(voice_ptr) << 8) | (voice_2 & 0xFFu);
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
	uint32_t audible_sound = 0, buffer_2 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, ended_count_copy = 0, ended_sound = 0, esi = 0, flags_bits = 0, i = 0, i_2 = 0, i_3 = 0, i_4 = 0, play_count = 0, snd = 0, snd_record = 0, started_sound = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vc_snd = 0, voice = 0, voice_2 = 0, voice_ptr = 0, voice_ptr_2 = 0;
	uint32_t stack = 0, stack_8 = 0, i_5 = 0, min_range = 0, started_handles_2 = 0, started_count_2 = 0, ended_handles_2 = 0, stack_1FFFFC = 0, listener_2 = 0;
	uint32_t t1 = 0;

	listener_2 = listener;
	stack_1FFFFC = ended_count;
	ended_handles_2 = ended_handles;
	started_count_2 = started_count;
	started_handles_2 = started_handles;
	esi = listener;
	stack = vcGameTime;
	x86_call(IDirectSound_SetPosition, 0x0010D4EEu, 5, DirectSound, Vector3_x_BITS(SoundListener_position_VA(esi)), Vector3_y_BITS(SoundListener_position_VA(esi)), Vector3_z_BITS(SoundListener_position_VA(esi)), 1u);
	x86_call(IDirectSound_SetOrientation, 0x0010D514u, 8, DirectSound, Matrix3x3_xz_BITS(SoundListener_axes_VA(esi)), Matrix3x3_yz_BITS(SoundListener_axes_VA(esi)), Matrix3x3_zz_BITS(SoundListener_axes_VA(esi)), Matrix3x3_xy_BITS(SoundListener_axes_VA(esi)), Matrix3x3_yy_BITS(SoundListener_axes_VA(esi)), Matrix3x3_zy_BITS(SoundListener_axes_VA(esi)), 1u);
	x86_call(IDirectSound_CommitDeferredSettings, 0x0010D51Fu, 1, DirectSound);
	ended_count_copy = stack_1FFFFC;
	edx = 0u;
	i_3 = 0u;
	if ((int32_t)ended_count_copy > 0)
	{
		do
		{
			vc_object_cache_handle = MEM32(ended_handles_2 + i_3 * 4u);
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if (vc_object_cache_handle == edx || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					ended_sound = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					ended_sound = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = ended_sound;
				}
			}
			else
				ended_sound = vcObjectCacheData;
			voice = vcSound_voice(ended_sound);
			voice_ptr = (voice & 0xFFu) * 5u;
			ecx = MEM32(voice_ptr * 8u + SoundVoices_VA);
			voice_ptr = voice_ptr * 8u + SoundVoices_VA;
			if (ecx == voice >> 8)
			{
				buffer_2 = SoundVoice_buffer(voice_ptr);
				if (buffer_2 != edx)
				{
					g_edx = edx;
					x86_call(IDirectSoundBuffer_Stop, 0x0010D5A9u, 1, buffer_2);
					edx = g_edx;
					g_edx = edx;
					x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D5B3u, 3, buffer_2, 0u, 0u);
					SoundVoice_sound(voice_ptr) = 0u;
				}
				edx = 0u;
				SoundVoice_idle(voice_ptr) = 1u;
				SoundVoice_looping(voice_ptr) = 0u;
				SoundVoice_paused(voice_ptr) = 0u;
			}
			i_3++;
		} while ((int32_t)i_3 < (int32_t)ended_count_copy);
		esi = listener_2;
	}
	stack_8 = edx;
	if ((int32_t)edx < (int32_t)started_count_2)
	{
		do
		{
			vc_object_cache_handle = MEM32(started_handles_2 + stack_8 * 4u);
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					started_sound = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					started_sound = vc_object_cache_data;
				}
			}
			else
				started_sound = vcObjectCacheData;
			snd = vcSound_snd(started_sound);
			if (snd != vcObjectCacheHandle)
			{
				if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
					stack_1FFFFC = 0u;
				else
				{
					vcObjectCacheHandle = snd;
					vc_snd = MEM32((snd & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd >> 16)));
					vcObjectCacheData = vc_snd;
					stack_1FFFFC = vc_snd;
				}
			}
			else
				stack_1FFFFC = vcObjectCacheData;
			snd = vcSound_snd(started_sound);
			if (snd != vcObjectCacheHandle)
			{
				if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
					snd_record = 0u;
				else
				{
					vcObjectCacheHandle = snd;
					snd_record = MEM32((snd & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd >> 16)));
					vcObjectCacheData = snd_record;
				}
			}
			else
				snd_record = vcObjectCacheData;
			t1 = vcSnd_flags(snd_record) & 1u;
			flags_bits = t1;
			if (t1 == 0u)
			{
				i = 0u;
				ecx = 7u;
			}
			else
			{
				i = 0x10u;
				ecx = 0x3Fu;
			}
			edx = i * 5u * 8u + SoundVoices_VA;
			if (i <= ecx)
			{
				edx += 4u;
				for (;;)
				{
					if (MEM32(edx) != 0u)
					{
						i_5 = i;
						L_10D76D = i != 0xFFFFFFFFu;
						if (!L_10D76D)
							L_10D70E = true;
					}
					if (L_10D76D)
						break;
					if (L_10D70E)
						break;
					edx += 0x28u;
					i++;
					if (i <= ecx)
						continue;
					L_10D70E = true;
					break;
				}
			}
			if (!L_10D76D)
			{
				L_10D70E = false;
				ebx = stack;
				i_2 = 0xFFFFFFFFu;
				if (flags_bits == 0u)
				{
					i = 0u;
					esi = 7u;
				}
				else
				{
					i = 0x10u;
					esi = 0x3Fu;
				}
				ecx = i * 5u * 8u + SoundVoices_VA;
				if (i <= esi)
				{
					ecx += 0x24u;
					do
					{
						edx = MEM32(ecx);
						if (edx < ebx && MEM32(ecx - 0xCu) == 0u && MEM32(ecx - 0x1Cu) == 0u)
						{
							i_2 = i;
							ebx = edx;
						}
						ecx += 0x28u;
						i++;
					} while (i <= esi);
				}
				i_5 = i_2;
				if (i_2 == 0xFFFFFFFFu)
					break;
				i = i_2;
			}
			L_10D76D = false;
			voice_ptr = i * 5u;
			snd_record = stack_1FFFFC;
			edx = vcSnd_data(snd_record);
			ebx = MEM32(voice_ptr * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
			voice_ptr = voice_ptr * 8u + SoundVoices_VA;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D790u, 3, ebx, edx, vcSnd_data_size(snd_record));
			eax = g_eax;
			edx = g_edx;
			if (eax == 0u)
			{
				if ((double)vcSound_min_range(started_sound) <= 0.0f)
					vcSound_min_range(started_sound) = 5.0;
				ended_count_copy = ((uint8_t)vcSound_held(started_sound)) & 1u;
				if ((double)vcSound_min_range(started_sound) != (double)SoundVoice_min_distance(voice_ptr) || (double)vcSound_max_range(started_sound) != (double)SoundVoice_max_distance(voice_ptr))
				{
					if (!((double)vcSound_min_range(started_sound) > (double)SoundVoice_max_distance(voice_ptr)))
					{
						if (!((double)vcSound_max_range(started_sound) < (double)SoundVoice_min_distance(voice_ptr)))
						{
							x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010D820u, 3, ebx, vcSound_max_range_BITS(started_sound), 1u);
							min_range = vcSound_min_range_BITS(started_sound);
							x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010D82Cu, 3, ebx, min_range, 1u);
						}
						else
						{
							x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010D808u, 3, ebx, vcSound_min_range_BITS(started_sound), 1u);
							x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010D814u, 3, ebx, vcSound_max_range_BITS(started_sound), 1u);
						}
					}
					else
					{
						x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010D7E9u, 3, ebx, vcSound_max_range_BITS(started_sound), 1u);
						min_range = vcSound_min_range_BITS(started_sound);
						x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010D82Cu, 3, ebx, min_range, 1u);
					}
				}
				SoundVoice_max_distance(voice_ptr) = vcSound_max_range(started_sound);
				SoundVoice_min_distance(voice_ptr) = vcSound_min_range(started_sound);
				x86_call(IDirectSoundBuffer_SetPosition, 0x0010D84Cu, 5, ebx, Vector3_x_BITS(vcSound_position_VA(started_sound)), Vector3_y_BITS(vcSound_position_VA(started_sound)), Vector3_z_BITS(vcSound_position_VA(started_sound)), 1u);
				x86_call(IDirectSoundBuffer_Play, 0x0010D857u, 4, ebx, 0u, 0u, ended_count_copy);
				play_count = SoundVoice_play_count(voice_ptr);
				SoundVoice_idle(voice_ptr) = 0u;
				edx = vcSound_snd(started_sound);
				SoundVoice_play_count(voice_ptr) = play_count + 1u;
				SoundVoice_start_time(voice_ptr) = stack;
				MEM8(SoundVoice_play_count_VA(voice_ptr) + 0x3u) = 0u;
				voice_2 = (SoundVoice_play_count(voice_ptr) << 8) | (i_5 & 0xFFu);
				SoundVoice_sound(voice_ptr) = edx;
				SoundVoice_looping(voice_ptr) = ended_count_copy;
				vcSound_voice(started_sound) = voice_2;
			}
			eax = stack_8 + 1u;
			stack_8 = eax;
		} while ((int32_t)eax < (int32_t)started_count_2);
		esi = listener_2;
	}
	i_4 = 0u;
	if ((int32_t)MEM32(esi + 0x94u) <= 0)
	{
		g_edx = edx;
		x86_call(IDirectSound_CommitDeferredSettings, 0x0010D95Fu, 1, DirectSound);
		eax = g_eax;
		edx = g_edx;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	esi += 0x98u;
	do
	{
		vc_object_cache_handle = MEM32(esi);
		if (vc_object_cache_handle != vcObjectCacheHandle)
		{
			if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
				audible_sound = 0u;
			else
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				audible_sound = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = audible_sound;
			}
		}
		else
			audible_sound = vcObjectCacheData;
		voice_2 = vcSound_voice(audible_sound);
		voice_ptr_2 = (voice_2 & 0xFFu) * 5u;
		ebx = MEM32(voice_ptr_2 * 8u + SoundVoices_VA);
		voice_ptr_2 = voice_ptr_2 * 8u + SoundVoices_VA;
		if (ebx == voice_2 >> 8)
			x86_call(IDirectSoundBuffer_SetPosition, 0x0010D93Eu, 5, SoundVoice_buffer(voice_ptr_2), Vector3_x_BITS(vcSound_position_VA(audible_sound)), Vector3_y_BITS(vcSound_position_VA(audible_sound)), Vector3_z_BITS(vcSound_position_VA(audible_sound)), 1u);
		edx = listener_2;
		esi += 4u;
		i_4++;
	} while ((int32_t)i_4 < (int32_t)MEM32(edx + 0x94u));
	g_edx = edx;
	x86_call(IDirectSound_CommitDeferredSettings, 0x0010D95Fu, 1, DirectSound);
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
	uint32_t edi = 0, ignored = 0, sound_buffer = 0, sound_voice_buffer_ptr = 0;
	uint32_t t1 = 0;

	edi = 0u;
	if ((uint32_t)SoundsSuspended != 0u)
		SoundSystemRestartBuffers(1u, &ignored, &edx);
	sound_voice_buffer_ptr = SoundVoice_buffer_VA(SoundVoices_VA);
	do
	{
		t1 = MEM32(sound_voice_buffer_ptr - 0x10u);
		MEM32(sound_voice_buffer_ptr - 0xCu) = edi;
		if (t1 == edi)
		{
			sound_buffer = MEM32(sound_voice_buffer_ptr);
			MEM32(sound_voice_buffer_ptr + 0x10u) = edi;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010D9A3u, 1, sound_buffer);
			edx = g_edx;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010D9ADu, 3, MEM32(sound_voice_buffer_ptr), edi, edi);
			edx = g_edx;
			if (MEM32(sound_voice_buffer_ptr + 4u) != edi)
			{
				MEM32(sound_voice_buffer_ptr - 8u) = edi;
				MEM32(sound_voice_buffer_ptr - 0x10u) = 1u;
				MEM32(sound_voice_buffer_ptr - 0xCu) = edi;
			}
		}
		sound_voice_buffer_ptr += 0x28u;
	} while ((int32_t)sound_voice_buffer_ptr < 0x23A154);
}

/* Plays a positional sound for the object arg1: it looks up a free voice with SoundVoiceChoose, gives
   the voice's IDirectSoundBuffer the object's buffer data, min/max distances
   (IDirectSoundBuffer_SetMinDistance/SetMaxDistance) and arg2's position
   (IDirectSoundBuffer_SetPosition), then starts it with IDirectSoundBuffer_Play, skipping if the same
   object was played within 0x32 ticks of vcGameTime. */
void SoundPlayPositional(uint32_t sound_handle, uint32_t position)
{
	uint32_t buffer_2 = 0, eax = 0, edx = 0, esi = 0, game_time = 0, snd = 0, snd_2 = 0, sound = 0, sound_2 = 0, sound_voice_start_time_ptr = 0, time = 0, vc_class = 0, vc_snd = 0, vc_sound = 0, vc_sound_2 = 0, vc_sound_handle = 0, vector3 = 0, voice = 0, voice_2 = 0, voice_ptr = 0;
	uint32_t game_time_2 = 0, min_range = 0, position_2 = 0, stack_1FFFFC = 0;

	position_2 = position;
	vc_sound_handle = sound_handle;
	edx = vcObjectCacheHandle;
	if (vc_sound_handle != edx)
	{
		if (vc_sound_handle == 0u || (vc_sound_handle & ~0xFFFFFFu) != 0u)
		{
			vc_sound = vcObjectCacheData;
			vc_sound_2 = 0u;
		}
		else
		{
			edx = vc_sound_handle;
			vc_class = vcClassByType(vc_sound_handle >> 16);
			vcObjectCacheHandle = edx;
			vc_sound = MEM32((vc_sound_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_sound;
			vc_sound_2 = vc_sound;
		}
	}
	else
	{
		vc_sound = vcObjectCacheData;
		vc_sound_2 = vc_sound;
	}
	snd_2 = vcSound_snd(vc_sound_2);
	if (snd_2 != edx)
	{
		if (snd_2 == 0u || (snd_2 & ~0xFFFFFFu) != 0u)
			stack_1FFFFC = 0u;
		else
		{
			vcObjectCacheHandle = snd_2;
			vc_snd = MEM32((snd_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd_2 >> 16)));
			vcObjectCacheData = vc_snd;
			stack_1FFFFC = vc_snd;
		}
	}
	else
		stack_1FFFFC = vc_sound;
	game_time = vcGameTime;
	snd = vcSound_snd(vc_sound_2);
	esi = SoundsSuspended;
	game_time_2 = game_time;
	sound_voice_start_time_ptr = SoundVoice_start_time_VA(SoundVoices(16));
	do
	{
		if (MEM32(sound_voice_start_time_ptr - 0x18u) == snd && game_time - MEM32(sound_voice_start_time_ptr) < 0x32u && esi == 0u)
			return;
		sound_voice_start_time_ptr += 0x28u;
	} while ((int32_t)sound_voice_start_time_ptr < 0x23A13C);
	time = game_time;
	sound = vc_sound_2;
	SoundVoiceChoose(1u, time, &voice, &sound, &edx);
	voice_2 = voice;
	if (voice_2 != 0xFFFFFFFFu)
	{
		voice_ptr = voice_2 * 5u;
		buffer_2 = MEM32(voice_ptr * 8u + SoundVoice_buffer_VA(SoundVoices_VA));
		voice_ptr = voice_ptr * 8u + SoundVoices_VA;
		if (buffer_2 == 0u)
			return;
		if (SoundVoice_sound(voice_ptr) != 0u)
		{
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x0010DAF4u, 1, buffer_2);
			edx = g_edx;
			g_edx = edx;
			x86_call(IDirectSoundBuffer_SetBufferData, 0x0010DB01u, 3, SoundVoice_buffer(voice_ptr), 0u, 0u);
			if (SoundVoice_looping(voice_ptr) == 0u)
				vcObjectRelease(SoundVoice_sound(voice_ptr));
			SoundVoice_sound(voice_ptr) = 0u;
		}
		eax = stack_1FFFFC;
		edx = MEM32(eax + 0x1Cu);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x0010DB2Du, 3, buffer_2, MEM32(eax + 0x20u), edx);
		eax = g_eax;
		if (eax != 0u)
			return;
		stack_1FFFFC = ((uint8_t)vcSound_held(vc_sound_2)) & 1u;
		if ((double)vcSound_min_range(vc_sound_2) < 5.0)
			vcSound_min_range(vc_sound_2) = 5.0;
		if ((double)vcSound_min_range(vc_sound_2) != (double)SoundVoice_min_distance(voice_ptr) || (double)vcSound_max_range(vc_sound_2) != (double)SoundVoice_max_distance(voice_ptr))
		{
			if (!((double)vcSound_min_range(vc_sound_2) > (double)SoundVoice_max_distance(voice_ptr)))
			{
				if (!((double)vcSound_max_range(vc_sound_2) < (double)SoundVoice_min_distance(voice_ptr)))
				{
					x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010DBC1u, 3, buffer_2, vcSound_max_range_BITS(vc_sound_2), 1u);
					min_range = vcSound_min_range_BITS(vc_sound_2);
					x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010DBCDu, 3, buffer_2, min_range, 1u);
				}
				else
				{
					x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010DBA9u, 3, buffer_2, vcSound_min_range_BITS(vc_sound_2), 1u);
					x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010DBB5u, 3, buffer_2, vcSound_max_range_BITS(vc_sound_2), 1u);
				}
			}
			else
			{
				x86_call(IDirectSoundBuffer_SetMaxDistance, 0x0010DB8Au, 3, buffer_2, vcSound_max_range_BITS(vc_sound_2), 1u);
				min_range = vcSound_min_range_BITS(vc_sound_2);
				x86_call(IDirectSoundBuffer_SetMinDistance, 0x0010DBCDu, 3, buffer_2, min_range, 1u);
			}
		}
		vector3 = position_2;
		SoundVoice_max_distance(voice_ptr) = vcSound_max_range(vc_sound_2);
		SoundVoice_min_distance(voice_ptr) = vcSound_min_range(vc_sound_2);
		x86_call(IDirectSoundBuffer_SetPosition, 0x0010DBF0u, 5, buffer_2, Vector3_x_BITS(vector3), Vector3_y_BITS(vector3), Vector3_z_BITS(vector3), 1u);
		x86_call(IDirectSoundBuffer_Play, 0x0010DBFFu, 4, buffer_2, 0u, 0u, stack_1FFFFC);
		SoundVoice_idle(voice_ptr) = 0u;
		SoundVoice_sound(voice_ptr) = vcSound_snd(vc_sound_2);
		SoundVoice_play_count(voice_ptr)++;
		sound_2 = SoundVoice_sound(voice_ptr);
		SoundVoice_start_time(voice_ptr) = game_time_2;
		MEM8(SoundVoice_play_count_VA(voice_ptr) + 0x3u) = 0u;
		SoundVoice_looping(voice_ptr) = 0u;
		vcObjectAddRef(sound_2);
		vcSound_voice(vc_sound_2) = (voice_2 & 0xFFu) | (SoundVoice_play_count(voice_ptr) << 8);
	}
}

/* Opens D:\media\Sounds\xbox\NAME.vo, a spoken line, for SpeechOpen: closes the one open, reads its
   first 0x12000 bytes (or all of a smaller one) into SpeechStreamData, sets the play region of
   SpeechStreamBuffer and leaves the rest to SpeechStreamBytesLeft for SpeechStreamRefill. */
void SpeechStreamOpen(uint32_t edx, uint32_t name, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edx_2 = 0, esi_2 = 0, ignored = 0, speech_stream_bytes_left = 0, speech_stream_first_read_done = 0;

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
		speech_stream_bytes_left = x86_call(xapi_GetFileSize, 0x0010DCB4u, 0);
		ecx = SpeechStreamFile;
		g_esp = g_esp + 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = SpeechStreamOverlapped_VA;
		SpeechStreamBytesLeft = speech_stream_bytes_left;
		SpeechStreamPlaying = esi_2;
		SpeechStreamRefillToggle = 1u;
		SpeechStreamPaused = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		if ((int32_t)speech_stream_bytes_left > 0x12000)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x12000u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpeechStreamData_VA;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			speech_stream_first_read_done = x86_call(xapi_ReadFile, 0x0010DD1Du, 0);
			SpeechStreamFirstReadDone = speech_stream_first_read_done;
			g_esp = g_esp + 0x14u;
			if (speech_stream_first_read_done == esi_2)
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
			MEM32(g_esp) = (speech_stream_bytes_left + 0x7FFu) & ~0x7FFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpeechStreamData_VA;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			speech_stream_first_read_done = x86_call(xapi_ReadFile, 0x0010DCF8u, 0);
			g_esp = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = SpeechStreamBytesLeft;
			SpeechStreamFirstReadDone = speech_stream_first_read_done;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, event = 0, frame = 0, ignored = 0, ignored_3 = 0, sound_voice_idle_ptr = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	ebx = 0u;
	eax = x86_call(DirectSoundCreate, 0x0010DD62u, 2, 0u, DirectSound_VA);
	if (eax != 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	DirectSoundLoadEffectsImageFile();
	x86_call(DirectSoundUseLightHRTF, 0x0010DD76u, 0);
	sound_voice_idle_ptr = SoundVoice_idle_VA(SoundVoices_VA);
	do
	{
		x86_rep_stos32(sound_voice_idle_ptr - 4u, 0u, 0xAu);
		MEM32(frame + 4u) = 0u;
		MEM32(frame + 8u) = 0u;
		MEM32(frame + 0xCu) = 0u;
		MEM32(frame + 0x10u) = 0u;
		MEM32(frame + 0x14u) = 0u;
		MEM16(frame + 6u) = 2u;
		MEM16(frame + 0x14u) = 2u;
		x86_rep_stos32(frame + 0x18u, 0u, 6u);
		edx = frame;
		ecx = frame + 4u;
		MEM32(sound_voice_idle_ptr) = 1u;
		MEM32(frame) = ebx;
		MEM16(frame + 4u) = 0x69u;
		MEM32(frame + 8u) = 0xBB80u;
		MEM16(frame + 0x10u) = 0x48u;
		MEM32(frame + 0xCu) = 0xD2F0u;
		MEM16(frame + 0x12u) = 4u;
		MEM16(frame + 0x16u) = 0x40u;
		MEM32(frame + 0x18u) = 0x18u;
		MEM32(frame + 0x20u) = ebx;
		MEM32(frame + 0x24u) = ecx;
		MEM32(frame + 0x1Cu) = 0x80u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(DirectSoundCreateBuffer, 0x0010DE1Du, 2, frame + 0x18u, edx);
		eax = MEM32(frame);
		if (eax != ebx)
			MEM32(sound_voice_idle_ptr + 0x10u) = eax;
		sound_voice_idle_ptr += 0x28u;
	} while ((int32_t)sound_voice_idle_ptr <= 0x23985C);
	sound_voice_idle_ptr = SoundVoice_idle_VA(SoundVoices(8));
	do
	{
		x86_rep_stos32(sound_voice_idle_ptr - 4u, 0u, 0xAu);
		MEM32(frame + 4u) = 0u;
		MEM32(frame + 8u) = 0u;
		MEM32(frame + 0xCu) = 0u;
		MEM32(frame + 0x10u) = 0u;
		MEM32(frame + 0x14u) = 0u;
		x86_rep_stos32(frame + 0x18u, 0u, 6u);
		ecx = frame + 0x18u;
		edx = frame + 4u;
		MEM32(sound_voice_idle_ptr) = 1u;
		MEM32(frame) = ebx;
		MEM16(frame + 4u) = 0x69u;
		MEM16(frame + 6u) = 1u;
		MEM32(frame + 8u) = 0xBB80u;
		MEM16(frame + 0x10u) = 0x24u;
		MEM32(frame + 0xCu) = 0x6978u;
		MEM16(frame + 0x12u) = 4u;
		MEM16(frame + 0x14u) = 2u;
		MEM16(frame + 0x16u) = 0x40u;
		MEM32(frame + 0x18u) = 0x18u;
		MEM32(frame + 0x20u) = ebx;
		MEM32(frame + 0x24u) = edx;
		MEM32(frame + 0x1Cu) = 0x80u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(DirectSoundCreateBuffer, 0x0010DEDCu, 2, ecx, frame);
		eax = MEM32(frame);
		if (eax != ebx)
			MEM32(sound_voice_idle_ptr + 0x10u) = eax;
		sound_voice_idle_ptr += 0x28u;
	} while ((int32_t)sound_voice_idle_ptr <= 0x23999C);
	sound_voice_idle_ptr = SoundVoice_idle_VA(SoundVoices(16));
	do
	{
		x86_rep_stos32(sound_voice_idle_ptr - 4u, 0u, 0xAu);
		channels = 1u;
		MEM32(sound_voice_idle_ptr) = 1u;
		eax = DirectSoundCreatePositionalBuffer(channels, 0xBB80u, 1u);
		if (eax != ebx)
			MEM32(sound_voice_idle_ptr + 0x10u) = eax;
		sound_voice_idle_ptr += 0x28u;
	} while ((int32_t)sound_voice_idle_ptr <= 0x23A11C);
	SpeechStreamCreateBuffer();
	SpeechOverlapped_internal(SpeechStreamOverlapped_VA) = 0u;
	SpeechOverlapped_internal_high(SpeechStreamOverlapped_VA) = 0u;
	SpeechOverlapped_offset(SpeechStreamOverlapped_VA) = 0u;
	SpeechOverlapped_offset_high(SpeechStreamOverlapped_VA) = 0u;
	SpeechStreamFirstReadDone = ebx;
	SpeechStreamBytesLeft = ebx;
	SpeechStreamPlaying = ebx;
	SpeechStreamFileOffset = ebx;
	SpeechOverlapped_event(SpeechStreamOverlapped_VA) = 0u;
	SpeechStreamFile = 0xFFFFFFFFu;
	x86_call(xapi_CreateEventA, 0x0010DF86u, 4, ebx, 1u, ebx, ebx);
	event = g_eax;
	edx = g_edx;
	SpeechOverlapped_event(SpeechStreamOverlapped_VA) = event;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x0010DFA0u, 3, SpeechStreamBuffer, SpeechStreamData_VA, 0x12000u);
	SoundSystemApplyMasterVolume(0x3F800000u, &ignored, &ignored_3);
	x86_call(IDirectSoundBuffer_SetVolume, 0x0010DFBAu, 2, SpeechStreamBuffer, ebx);
	g_esp = g_esp + 0x30u;
}

/* The create callback of vcSound: allocates its 0x48 bytes, zeroed. */
uint32_t vcSound_Create(uint32_t edx)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0010E129u, 2, 1u, 0x48u);
	eax = g_eax;
	return eax;
}

/* The destroy callback of vcSound: lets go of its vcSnd (the first word), takes its entry (+0x3C) out of
   the sounds' quadtree and frees it. */
uint32_t vcSound_Destroy(uint32_t sound)
{
	uint32_t eax = 0, edx = 0, ignored = 0, vc_sound = 0;

	vc_sound = sound;
	vcObjectRelease(vcSound_snd(vc_sound));
	edx = SoundQuadtree;
	vcQuadtreeRemove(edx, vcSound_quadtree_entry(vc_sound), &ignored, &edx);
	g_edx = edx;
	x86_call(crt_free, 0x0010E153u, 1, vc_sound);
	eax = g_eax;
	return eax;
}

/* Hands back the size of a vcSound: 0x48 bytes, and with a what to count the size of its vcSnd too. */
uint32_t vcSound_GetSize(uint32_t sound, uint32_t what)
{
	uint32_t size = 0, vc_sound = 0, what_2 = 0;

	what_2 = what;
	size = 0x48u;
	if (what_2 != 0u)
	{
		vc_sound = sound;
		size = vcObjectGetSize(vcSound_snd(vc_sound), what_2);
		size += 0x48u;
	}
	return size;
}

/* The in_use callback of vcSound: a sound without flag 1 is never in use; one with it stays in use until
   its time (+0xC, -1 for never) has passed, and then its entry leaves the sounds' quadtree and it is
   not. */
uint32_t vcSound_InUse(uint32_t sound, uint32_t time)
{
	uint32_t expire_time = 0, ignored = 0, ignored_2 = 0, quadtree_entry = 0, vc_sound = 0;

	vc_sound = sound;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
		return 0u;
	expire_time = vcSound_expire_time(vc_sound);
	if (expire_time < time && expire_time != 0xFFFFFFFFu)
	{
		quadtree_entry = vcSound_quadtree_entry(vc_sound);
		if (quadtree_entry != 0u)
		{
			vcQuadtreeRemove(SoundQuadtree, quadtree_entry, &ignored, &ignored_2);
			vcSound_quadtree_entry(vc_sound) = 0u;
			return 0u;
		}
	}
	return 1u;
}

/* Destroys the quadtree at 0x23A254 with vcQuadtreeDestroy and releases the object at 0x23A258 with
   vcObjectRelease. */
uint32_t SoundSystemShutdown(uint32_t edx)
{
	uint32_t handle = 0, ignored = 0;

	vcQuadtreeDestroy(SoundQuadtree, &ignored, &edx);
	handle = SoundNameTable;
	SoundQuadtree = 0u;
	vcObjectRelease(handle);
	return edx;
}

/* Copies the NUL-terminated string at arg0 (the startup passes "Media\Sounds") into the sound directory
   buffer at 0x23A150 and returns the address past the terminator. */
uint32_t SoundsPathSet(uint32_t path)
{
	uint8_t character = 0;
	uint32_t dest_delta = 0, source_ptr = 0;

	source_ptr = path;
	dest_delta = SoundsPath_VA - source_ptr;
	do
	{
		character = MEM8(source_ptr);
		MEM8(dest_delta + source_ptr) = character;
		source_ptr++;
	} while (character != 0u);
	return source_ptr;
}

/* Stores arg0 in 0x23A25C and, when it is zero, calls SoundSystemRestartBuffers, otherwise calls
   SoundStopAllVoices and SpeechStreamClose. */
void SoundPauseSet(uint32_t paused, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ignored = 0, paused_2 = 0;

	paused_2 = paused;
	SoundPaused = paused_2;
	if (paused_2 == 0u)
	{
		SoundSystemRestartBuffers(1u, p_eax, p_edx);
		return;
	}
	SoundStopAllVoices(&ignored, p_edx);
	SpeechStreamClose(p_eax, p_edx);
}

/* Stores arg0 in 0x1B8168, calls SoundSystemApplyMasterVolume with it and returns the previous value as
   a float in *p_f0. */
void SoundMasterVolumeSet(uint32_t volume, uint32_t *p_eax, uint32_t *p_edx, double *p_previous_volume)
{
	uint32_t volume_2 = 0;
	float stack = 0;

	volume_2 = volume;
	stack = SoundMasterVolume;
	SoundMasterVolume_BITS = volume_2;
	SoundSystemApplyMasterVolume(volume_2, p_eax, p_edx);
	*p_previous_volume = stack;
}

/* Initializes the sound system globals (0x2BF320 set to 1, lists at 0x2BF324, 0x2BF354 and 0x2BF378) by
   calling Matrix3x3Identity on each list and zeroing their counts and other fields. */
uint32_t vcSoundSystemInit(void)
{
	uint32_t edx = 0, ignored = 0, ignored_2 = 0;

	SoundPlayerCount = 1u;
	Matrix3x3Identity(SoundListenerAxes_VA, &ignored, &ignored_2);
	SoundListenerPosition(0) = 0.0f;
	SoundListenerPosition(1) = 0.0f;
	SoundListenerPosition(2) = 0.0f;
	Matrix3x3Identity(SoundPlayerAxes_VA, &ignored, &ignored_2);
	Matrix3x3Identity(SoundPlayerAxes(1), &ignored, &edx);
	Vector3_x(SoundPlayerPositions(1)) = 0.0f;
	Vector3_y(SoundPlayerPositions(1)) = 0.0f;
	Vector3_z(SoundPlayerPositions(1)) = 0.0f;
	SoundAudibleCount = 0u;
	SoundEndedCount = 0u;
	return edx;
}

/* Searches for the value arg0 in the sound list at 0x2BF3B8 (count at 0x2BF3B4), and if found moves it
   to the list at 0x2BF43C (index at 0x2BF438), shifting the remaining elements down and decrementing the
   count. */
void vcSoundListMove(uint32_t sound_handle)
{
	uint32_t audible_count = 0, last_index = 0, sound_audible_handle_index = 0, sound_handle_2 = 0;

	audible_count = SoundAudibleCount;
	sound_audible_handle_index = 0u;
	if ((int32_t)audible_count <= 0)
		return;
	sound_handle_2 = sound_handle;
	while (SoundAudibleHandles(sound_audible_handle_index) != sound_handle_2)
	{
		sound_audible_handle_index++;
		if ((int32_t)audible_count <= (int32_t)sound_audible_handle_index)
			return;
	}
	SoundEndedHandles((uint32_t)SoundEndedCount) = sound_handle_2;
	last_index = SoundAudibleCount - 1u;
	SoundEndedCount = SoundEndedCount + 1u;
	if ((int32_t)sound_audible_handle_index < (int32_t)last_index)
	{
		do
		{
			SoundAudibleHandles(sound_audible_handle_index) = MEM32(sound_audible_handle_index * 4u + (SoundAudibleHandles_VA + 0x4u));
			sound_audible_handle_index++;
		} while ((int32_t)sound_audible_handle_index < (int32_t)(SoundAudibleCount - 1u));
	}
	SoundAudibleCount = SoundAudibleCount - 1u;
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
	uint32_t matrix3x3 = 0, matrix3x3_2 = 0, player_2 = 0, sound_player_ax_offset = 0, sound_player_position_offset = 0, vector3 = 0, vector3_2 = 0, z = 0;
	float zz = 0;

	if (SoundPlayerCount <= 1)
	{
		matrix3x3 = orientation;
		SoundListenerAxes(0) = Matrix3x3_xx(matrix3x3);
		SoundListenerAxes(1) = Matrix3x3_xy(matrix3x3);
		SoundListenerAxes(2) = Matrix3x3_xz(matrix3x3);
		SoundListenerAxes(3) = Matrix3x3_yx(matrix3x3);
		SoundListenerAxes(4) = Matrix3x3_yy(matrix3x3);
		SoundListenerAxes(5) = Matrix3x3_yz(matrix3x3);
		SoundListenerAxes(6) = Matrix3x3_zx(matrix3x3);
		SoundListenerAxes(7) = Matrix3x3_zy(matrix3x3);
		zz = Matrix3x3_zz(matrix3x3);
		vector3 = position;
		SoundListenerAxes(8) = zz;
		SoundListenerPosition(0) = Vector3_x(vector3);
		*p_edx = Vector3_y_BITS(vector3);
		SoundListenerPosition_BITS(1) = *p_edx;
		z = Vector3_z_BITS(vector3);
		SoundListenerPosition_BITS(2) = z;
		*p_eax = z;
		return;
	}
	matrix3x3_2 = orientation;
	player_2 = player;
	sound_player_ax_offset = (player_2 * 9u) << 2;
	MEMF(sound_player_ax_offset + SoundPlayerAxes_VA) = Matrix3x3_xx(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_xy_VA(SoundPlayerAxes_VA)) = Matrix3x3_xy(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_xz_VA(SoundPlayerAxes_VA)) = Matrix3x3_xz(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_yx_VA(SoundPlayerAxes_VA)) = Matrix3x3_yx(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_yy_VA(SoundPlayerAxes_VA)) = Matrix3x3_yy(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_yz_VA(SoundPlayerAxes_VA)) = Matrix3x3_yz(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_zx_VA(SoundPlayerAxes_VA)) = Matrix3x3_zx(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_zy_VA(SoundPlayerAxes_VA)) = Matrix3x3_zy(matrix3x3_2);
	MEMF(sound_player_ax_offset + Matrix3x3_zz_VA(SoundPlayerAxes_VA)) = Matrix3x3_zz(matrix3x3_2);
	vector3_2 = position;
	sound_player_position_offset = (player_2 * 3u) << 2;
	MEMF(sound_player_position_offset + SoundPlayerPositions_VA) = Vector3_x(vector3_2);
	*p_edx = Vector3_y_BITS(vector3_2);
	MEM32(sound_player_position_offset + Vector3_y_VA(SoundPlayerPositions_VA)) = *p_edx;
	MEMF(sound_player_position_offset + Vector3_z_VA(SoundPlayerPositions_VA)) = Vector3_z(vector3_2);
	*p_eax = sound_player_position_offset;
}

/* Calls SoundSystemReleaseAllBuffers to release the sound buffers, then sets 0x2BF320 and
   Matrix3x3Identity on the 0x2BF324, 0x2BF354 and 0x2BF378 transforms and clears the 0x2BF3A8-0x2BF3B4
   fields and 0x23A260. */
uint32_t SoundSystemReset(uint32_t edx)
{
	uint32_t ignored = 0, ignored_2 = 0;

	SoundSystemReleaseAllBuffers(edx);
	SoundPlayerCount = 1u;
	Matrix3x3Identity(SoundListenerAxes_VA, &ignored, &ignored_2);
	SoundListenerPosition(0) = 0.0f;
	SoundListenerPosition(1) = 0.0f;
	SoundListenerPosition(2) = 0.0f;
	Matrix3x3Identity(SoundPlayerAxes_VA, &ignored, &ignored_2);
	Matrix3x3Identity(SoundPlayerAxes(1), &ignored, &ignored_2);
	Vector3_x(SoundPlayerPositions(1)) = 0.0f;
	Vector3_y(SoundPlayerPositions(1)) = 0.0f;
	Vector3_z(SoundPlayerPositions(1)) = 0.0f;
	SoundAudibleCount = 0u;
	SoundPendingCount = 0u;
	return 0u;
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
void SpeechIsLoaded(uint32_t *p_loaded, uint32_t *p_ecx)
{
	if ((uint32_t)SoundPaused == 0u)
	{
		SpeechStreamIsLoaded(p_loaded, p_ecx);
		return;
	}
	*p_loaded = 1u;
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
	if ((uint32_t)SoundPaused == 0u)
		return SpeechStreamIsPlaying();
	return 0u;
}

/* Resolves the slot named by arg0 through vcClassByType and stores arg1 in it, calling vcObjectRelease
   on the old object, vcObjectAddRef and vcObjectReleaseLater on the new one, copying the new object's
   low flag bit into slot field 4 and setting slot field 0x44 from StringTableAddObjectName with
   MEM32(0x23A258). */
uint32_t SoundSlotSetObject(uint32_t sound_handle, uint32_t snd_handle)
{
	uint32_t eax = 0, snd_handle_2 = 0, vc_class = 0, vc_sound = 0, vc_sound_2 = 0, vc_sound_handle = 0;
	uint8_t t1 = 0;

	vc_sound_handle = sound_handle;
	if (vc_sound_handle != vcObjectCacheHandle)
	{
		if (vc_sound_handle == 0u || (vc_sound_handle & ~0xFFFFFFu) != 0u)
			vc_sound_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_sound_handle;
			vc_sound = MEM32((vc_sound_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_sound_handle >> 16)));
			vcObjectCacheData = vc_sound;
			vc_sound_2 = vc_sound;
		}
	}
	else
		vc_sound_2 = vcObjectCacheData;
	vcObjectRelease(vcSound_snd(vc_sound_2));
	snd_handle_2 = snd_handle;
	vcObjectAddRef(snd_handle_2);
	vcSound_snd(vc_sound_2) = snd_handle_2;
	vcObjectReleaseLater(snd_handle_2, 0u);
	if (snd_handle_2 == 0u)
	{
		eax = StringTableAddObjectName(SoundNameTable, snd_handle_2);
		MEM32(vc_sound_2 + 0x44u) = eax;
		return eax;
	}
	if (snd_handle_2 != vcObjectCacheHandle)
	{
		if ((snd_handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vc_class = vcClassByType(snd_handle_2 >> 16);
			vcObjectCacheHandle = snd_handle_2;
			eax = MEM32((snd_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	t1 = MEM8(eax) & 1u;
	eax = vcSound_flags(vc_sound_2);
	if (t1 == 0u)
		eax &= ~1u;
	else
		eax |= 1u;
	vcSound_flags(vc_sound_2) = eax;
	eax = StringTableAddObjectName(SoundNameTable, snd_handle_2);
	MEM32(vc_sound_2 + 0x44u) = eax;
	return eax;
}

/* Resolves the sound slot named by arg0 and, when the slot is present and its disabled bit in field 4 is
   clear, calls SoundVoicePlayOnce and stores the returned buffer in slot field 0x10, doing nothing when
   MEM32(0x23A25Cu) is set. */
uint32_t SoundSlotPlayBuffer(uint32_t sound_handle)
{
	uint32_t ignored = 0, result = 0, vc_class = 0, vc_sound = 0;

	result = SoundPaused;
	if (result != 0u)
		return result;
	result = sound_handle;
	if (result == vcObjectCacheHandle)
	{
		vc_sound = vcObjectCacheData;
		if (vc_sound != 0u && (((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
		{
			SoundVoicePlayOnce(vc_sound, &result, &ignored);
			vcSound_voice(vc_sound) = result;
		}
		return result;
	}
	if (result == 0u || (result & ~0xFFFFFFu) != 0u)
		return result;
	vc_class = vcClassByType(result >> 16);
	vcObjectCacheHandle = result;
	vc_sound = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_sound;
	if (vc_sound != 0u && (((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
	{
		SoundVoicePlayOnce(vc_sound, &result, &ignored);
		vcSound_voice(vc_sound) = result;
	}
	return result;
}

/* Resolves the sound slot named by arg0 and, when the slot is present, calls SoundVoicePlayOnceThunk and
   stores the returned buffer in slot field 0x10, returning immediately when MEM32(0x23A25Cu) is set. */
void SoundSlotPlayObject(uint32_t sound_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t result = 0, vc_class = 0, vc_sound = 0;

	result = SoundPaused;
	if (result != 0u)
	{
		*p_eax = result;
		return;
	}
	result = sound_handle;
	if (result == vcObjectCacheHandle)
	{
		vc_sound = vcObjectCacheData;
		if (vc_sound != 0u)
		{
			SoundVoicePlayOnceThunk(vc_sound, &result, p_ecx);
			vcSound_voice(vc_sound) = result;
		}
		*p_eax = result;
		return;
	}
	if (result == 0u || (result & ~0xFFFFFFu) != 0u)
	{
		*p_eax = result;
		return;
	}
	vc_class = vcClassByType(result >> 16);
	*p_ecx = (result & 0xFFFFu) * 0x4Cu;
	vcObjectCacheHandle = result;
	vc_sound = MEM32(*p_ecx + vcClass_instances(vc_class));
	vcObjectCacheData = vc_sound;
	if (vc_sound != 0u)
	{
		SoundVoicePlayOnceThunk(vc_sound, &result, p_ecx);
		vcSound_voice(vc_sound) = result;
	}
	*p_eax = result;
}

/* Resolves the sound slot named by arg0 and, when the slot is present and its disabled bit in field 4 is
   clear, calls SoundVoicePlayLooped and stores the returned voice in slot field 0x10. */
void SoundSlotPlayVoice(uint32_t sound_handle)
{
	uint32_t vc_class = 0, vc_sound = 0, vc_sound_handle = 0, voice = 0;

	vc_sound_handle = sound_handle;
	if (vc_sound_handle == vcObjectCacheHandle)
	{
		vc_sound = vcObjectCacheData;
		if (vc_sound != 0u && (((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
		{
			voice = SoundVoicePlayLooped(vc_sound);
			vcSound_voice(vc_sound) = voice;
		}
		return;
	}
	if (vc_sound_handle == 0u || (vc_sound_handle & ~0xFFFFFFu) != 0u)
		return;
	vc_class = vcClassByType(vc_sound_handle >> 16);
	vcObjectCacheHandle = vc_sound_handle;
	vc_sound = MEM32((vc_sound_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_sound;
	if (vc_sound != 0u && (((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
	{
		voice = SoundVoicePlayLooped(vc_sound);
		vcSound_voice(vc_sound) = voice;
	}
}

/* Resolves the object from the handle in arg0 through vcObjectCacheHandle and vcClassByType, and unless
   the object's flag byte at offset 4 has bit 0 set, calls SoundChannelStopBuffer for it. */
void ObjectStopSoundChannelBuffer(uint32_t edx, uint32_t object_handle)
{
	uint32_t vc_sound = 0, vc_sound_handle = 0;

	vc_sound_handle = object_handle;
	if (vc_sound_handle == vcObjectCacheHandle)
	{
		vc_sound = vcObjectCacheData;
		if (vc_sound == 0u || (((uint8_t)vcSound_flags(vc_sound)) & 1u) != 0u)
			return;
		SoundChannelStopBuffer(edx, vc_sound);
		return;
	}
	if (vc_sound_handle == 0u || (vc_sound_handle & ~0xFFFFFFu) != 0u)
		return;
	vcObjectCacheHandle = vc_sound_handle;
	edx = vcClassByType(vc_sound_handle >> 16);
	vc_sound = MEM32((vc_sound_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
	vcObjectCacheData = vc_sound;
	if (vc_sound == 0u || (((uint8_t)vcSound_flags(vc_sound)) & 1u) != 0u)
		return;
	SoundChannelStopBuffer(edx, vc_sound);
}

/* Creates a new object with vcObjectCreate, fetches the 0xF-typed object at arg0 with vcObjectGet,
   initializes the new object from it with SoundSlotSetObject, releases the definition with
   vcObjectRelease and returns the new object (its callers store the result as a cursor/cancel sound). */
uint32_t ObjectCreateFromDefinition(uint32_t snd_name)
{
	uint32_t object_handle = 0, object_handle_2 = 0, object_handle_3 = 0;
	uint32_t snd_name_2 = 0;

	snd_name_2 = snd_name;
	object_handle = vcObjectCreate(0x1Du);
	object_handle_2 = object_handle;
	object_handle = vcObjectGet(0xFu, snd_name_2);
	object_handle_3 = object_handle;
	SoundSlotSetObject(object_handle_2, object_handle_3);
	vcObjectRelease(object_handle_3);
	return object_handle_2;
}

/* Walks the node arg0 and, when arg0's center is within its +0x28 radius of the point arg1, appends the
   +0x10 values of the linked-list entries whose distance from arg1 is under their +0xC radius into
   arg1's array (+0x14, count +0xC, capacity +0x10), then recurses into the +0xC/+0x10/+0x14 children and
   the +0x18 sibling. */
void SpatialTreeCollectNearPoint(uint32_t node, uint32_t query)
{
	uint32_t child = 0, first_item = 0, item = 0, point_ptr = 0, quadtree_near_query = 0, quadtree_near_query_2 = 0, tree_node = 0;
	uint32_t query_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	query_2 = query;
	quadtree_near_query = query;
	if ((uint32_t)QuadtreeNearQuery_count(quadtree_near_query) == (uint32_t)QuadtreeNearQuery_capacity(quadtree_near_query))
		return;
	tree_node = node;
	do
	{
		point_ptr = tree_node + 0x1Cu;
		quadtree_near_query_2 = query_2;
		f0 = x87_round((double)Vector3_x(point_ptr) - (double)Vector3_x(QuadtreeNearQuery_point_VA(quadtree_near_query_2)));
		f1 = x87_round((double)Vector3_y(point_ptr) - (double)Vector3_y(QuadtreeNearQuery_point_VA(quadtree_near_query_2)));
		f2 = x87_round((double)Vector3_z(point_ptr) - (double)Vector3_z(QuadtreeNearQuery_point_VA(quadtree_near_query_2)));
		if ((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) >= (double)vcQuadtreeNode_radius(tree_node))
			break;
		first_item = vcQuadtreeNode_first_entry(tree_node);
		if (first_item != 0u)
		{
			item = first_item;
			do
			{
				point_ptr = item;
				quadtree_near_query_2 = query_2;
				f0 = x87_round((double)Vector3_x(point_ptr) - (double)Vector3_x(QuadtreeNearQuery_point_VA(quadtree_near_query_2)));
				f1 = x87_round((double)Vector3_y(point_ptr) - (double)Vector3_y(QuadtreeNearQuery_point_VA(quadtree_near_query_2)));
				f2 = x87_round((double)Vector3_z(point_ptr) - (double)Vector3_z(QuadtreeNearQuery_point_VA(quadtree_near_query_2)));
				if ((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) < (double)vcQuadtreeEntry_radius(item))
				{
					MEM32(QuadtreeNearQuery_results(quadtree_near_query) + QuadtreeNearQuery_count(quadtree_near_query) * 4u) = vcQuadtreeEntry_object(item);
					QuadtreeNearQuery_count(quadtree_near_query)++;
				}
				if ((uint32_t)QuadtreeNearQuery_count(quadtree_near_query) == (uint32_t)QuadtreeNearQuery_capacity(quadtree_near_query))
					return;
				item = vcQuadtreeEntry_next(item);
			} while (item != first_item);
		}
		child = vcQuadtreeNode_children(tree_node)[0];
		if (child == 0u)
			break;
		if ((uint32_t)vcQuadtreeNode_entry_count(child) != 0u)
			SpatialTreeCollectNearPoint(child, quadtree_near_query);
		child = vcQuadtreeNode_children(tree_node)[1];
		if ((uint32_t)vcQuadtreeNode_entry_count(child) != 0u)
			SpatialTreeCollectNearPoint(child, quadtree_near_query);
		child = vcQuadtreeNode_children(tree_node)[2];
		if ((uint32_t)vcQuadtreeNode_entry_count(child) != 0u)
			SpatialTreeCollectNearPoint(child, quadtree_near_query);
		tree_node = vcQuadtreeNode_children(tree_node)[3];
	} while ((uint32_t)vcQuadtreeNode_entry_count(tree_node) != 0u && (uint32_t)QuadtreeNearQuery_count(quadtree_near_query) != (uint32_t)QuadtreeNearQuery_capacity(quadtree_near_query));
}

typedef volatile struct
{
	uint8_t gap_0[36];
	float at_24[3];
	uint32_t at_30[5];
} QuadtreeRefreshObjects_Locals;

/* Walks the object cache at 0x2BF300, and for each object whose flag bit is set either inserts it via
   vcQuadtreeInsert or moves it via vcQuadtreeMove in the quadtree at 0x23A254, using vcSoundListMove to
   drop stale entries and SoundSystemUpdate on the rebuilt object list. */
void QuadtreeRefreshObjects(uint32_t *p_eax, uint32_t *p_edx)
{
	QuadtreeRefreshObjects_Locals *local = NULL;
	uint16_t vc_class_by_type_index = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, position = 0, sound_audible_count = 0, sound_audible_handle_index = 0, sound_audible_handle_index_2 = 0, sound_pending_handle_index = 0, sound_record = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vector3 = 0;
	uint32_t stack = 0, vc_object_cache_handle_2 = 0;
	float stack_154 = 0;
	uint32_t t1 = 0;
	float sound_listener_position = 0, sound_listener_position_2 = 0;
	double distance_squared = 0, f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x144u;
	frame = g_esp;
	local = (QuadtreeRefreshObjects_Locals *)XBOX_PTR(frame);
	ebx = 1u;
	if (SoundPlayerCount > 1)
	{
		Matrix3x3Identity(SoundListenerAxes_VA, &ignored, &ignored_2);
		SoundListenerPosition(0) = 0.0f;
		SoundListenerPosition(1) = 0.0f;
		SoundListenerPosition(2) = 0.0f;
	}
	sound_listener_position = SoundListenerPosition(1);
	sound_listener_position_2 = SoundListenerPosition(2);
	local->at_24[0] = SoundListenerPosition(0);
	local->at_30[2] = frame + 0x44u;
	ebp = 0u;
	sound_pending_handle_index = 0u;
	t1 = SoundPlayerCount;
	eax = SoundPendingCount;
	local->at_24[1] = sound_listener_position;
	local->at_24[2] = sound_listener_position_2;
	local->at_30[0] = 0u;
	local->at_30[1] = 0x20u;
	if ((int32_t)t1 <= (int32_t)ebx)
	{
		if ((int32_t)ebp < (int32_t)eax)
		{
			do
			{
				vc_object_cache_handle = SoundPendingHandles(sound_pending_handle_index);
				if (vc_object_cache_handle != vcObjectCacheHandle)
				{
					if (vc_object_cache_handle == ebp || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
						sound_record = 0u;
					else
					{
						vc_class = vcClassByType(vc_object_cache_handle >> 16);
						vcObjectCacheHandle = vc_object_cache_handle;
						sound_record = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
						vcObjectCacheData = sound_record;
					}
				}
				else
					sound_record = vcObjectCacheData;
				if ((((uint8_t)vcSound_held(sound_record)) & ebx) == 0u)
					SoundPlayPositional(vc_object_cache_handle, sound_record + 0x18u);
				else
				{
					vc_object_cache_handle_2 = vc_object_cache_handle;
					if (vcSound_quadtree_entry(sound_record) != ebp)
					{
						vcSoundListMove(vc_object_cache_handle_2);
						vcQuadtreeMove(SoundQuadtree, vcSound_quadtree_entry(sound_record), sound_record + 0x18u, vcSound_max_range_BITS(sound_record), &ignored, &ignored_2);
					}
					else
					{
						vcQuadtreeInsert(SoundQuadtree, sound_record + 0x18u, vcSound_max_range_BITS(sound_record), vc_object_cache_handle_2, &vc_quadtree_entry, &ignored_2);
						vcSound_quadtree_entry(sound_record) = vc_quadtree_entry;
					}
				}
				sound_pending_handle_index++;
			} while ((int32_t)sound_pending_handle_index < SoundPendingCount);
		}
	}
	else if ((int32_t)ebp < (int32_t)eax)
	{
		stack = frame;
		local->at_30[4] = SoundPlayerPositions(1);
		local->at_30[3] = frame + 0x18u;
		ebp = SoundPlayerAxes(1);
		do
		{
			vc_object_cache_handle = SoundPendingHandles(sound_pending_handle_index);
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					sound_record = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					sound_record = vc_object_cache_data;
				}
			}
			else
				sound_record = vcObjectCacheData;
			position = sound_record + 0x18u;
			vector3 = position;
			eax = stack;
			f1 = x87_round((double)Vector3_y(SoundPlayerPositions(0)) - (double)Vector3_y(vector3));
			t2 = x87_round((double)Vector3_z(SoundPlayerPositions(0)) - (double)Vector3_z(vector3));
			MEMF(eax) = (float)x87_round((double)Vector3_x(SoundPlayerPositions(0)) - (double)Vector3_x(vector3));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			ebx = local->at_30[4];
			vector3 = position;
			eax = local->at_30[3];
			f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
			t3 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
			distance_squared = Vector3DistanceSquared(SoundListenerPosition_VA, frame);
			stack_154 = (float)distance_squared;
			distance_squared = Vector3DistanceSquared(SoundListenerPosition_VA, frame + 0x18u);
			if (!(distance_squared < stack_154))
			{
				eax = frame + 0xCu;
				ecx = frame;
				f1 = x87_round(x87_round((double)Matrix3x3_zy(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)Matrix3x3_yy(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 4u)) + x87_round((double)Matrix3x3_xy(SoundPlayerAxes(0)) * FLOAT_AT(ecx))));
				t4 = x87_round(x87_round((double)Matrix3x3_zz(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)Matrix3x3_yz(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 4u)) + x87_round((double)Matrix3x3_xz(SoundPlayerAxes(0)) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(x87_round((double)Matrix3x3_zx(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)Matrix3x3_yx(SoundPlayerAxes(0)) * FLOAT_AT(ecx + 4u)) + x87_round((double)Matrix3x3_xx(SoundPlayerAxes(0)) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t4;
			}
			else
			{
				eax = frame + 0xCu;
				ebx = ebp;
				ecx = frame + 0x18u;
				f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
				t5 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
			}
			if ((((uint8_t)vcSound_held(sound_record)) & 1u) == 0u)
				SoundPlayPositional(SoundPendingHandles(sound_pending_handle_index), frame + 0xCu);
			sound_pending_handle_index++;
		} while ((int32_t)sound_pending_handle_index < SoundPendingCount);
		ebp = 0u;
	}
	vc_quadtree = SoundQuadtree;
	SoundPendingCount = ebp;
	SpatialTreeCollectNearPoint(vcQuadtree_nodes(vc_quadtree), frame + 0x24u);
	ebx = SoundAudibleCount;
	sound_audible_count = local->at_30[0];
	sound_audible_handle_index_2 = 0u;
	stack = ebp;
	if ((int32_t)ebp < (int32_t)ebx)
	{
		ebp = vcObjectCacheHandle;
		do
		{
			eax = SoundAudibleHandles(sound_audible_handle_index_2);
			if (eax == 0u)
			{
				vcSoundListMove(eax);
				ebx = SoundAudibleCount;
			}
			else
			{
				vc_class_by_type_index = MEM16(sound_audible_handle_index_2 * 4u + (SoundAudibleHandles_VA + 0x2u));
				if (vc_class_by_type_index >= 0x40u)
				{
					vcSoundListMove(eax);
					ebx = SoundAudibleCount;
				}
				else
				{
					vc_class = vcClassByType(vc_class_by_type_index);
					if (vc_class == 0u)
					{
						vcSoundListMove(eax);
						ebx = SoundAudibleCount;
					}
					else
					{
						ecx = eax & 0xFFFFu;
						if (vcClass_capacity(vc_class) <= (int32_t)ecx || (int32_t)MEM32(ecx * 0x4Cu + vcClass_instances(vc_class) + 4u) <= 0)
						{
							vcSoundListMove(eax);
							ebx = SoundAudibleCount;
						}
						else
						{
							if (eax != ebp && (eax & ~0xFFFFFFu) == 0u)
							{
								vc_class = vcClassByType(eax >> 16);
								ebp = eax;
								vcObjectCacheHandle = ebp;
								vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
							}
							i = 0u;
							if ((int32_t)sound_audible_count <= 0)
							{
								vcSoundListMove(eax);
								ebx = SoundAudibleCount;
							}
							else
							{
								for (;;)
								{
									if (eax == MEM32(frame + 0x44u + i * 4u))
									{
										sound_audible_handle_index_2++;
										break;
									}
									i++;
									if ((int32_t)sound_audible_count <= (int32_t)i)
									{
										vcSoundListMove(eax);
										ebx = SoundAudibleCount;
										break;
									}
								}
							}
						}
					}
				}
			}
		} while ((int32_t)sound_audible_handle_index_2 < (int32_t)ebx);
		ebp = 0u;
	}
	i = 0u;
	if ((int32_t)ebp < (int32_t)sound_audible_count)
	{
		do
		{
			sound_audible_handle_index = 0u;
			if ((int32_t)ebx <= (int32_t)ebp)
			{
				eax = stack;
				MEM32(frame + 0xC4u + eax * 4u) = MEM32(frame + 0x44u + i * 4u);
				stack = eax + 1u;
			}
			else
			{
				*p_edx = MEM32(frame + 0x44u + i * 4u);
				while (*p_edx != SoundAudibleHandles(sound_audible_handle_index))
				{
					sound_audible_handle_index++;
					if ((int32_t)ebx <= (int32_t)sound_audible_handle_index)
					{
						eax = stack;
						MEM32(frame + 0xC4u + eax * 4u) = MEM32(frame + 0x44u + i * 4u);
						stack = eax + 1u;
						break;
					}
				}
			}
			i++;
		} while ((int32_t)i < (int32_t)sound_audible_count);
	}
	SoundAudibleCount = sound_audible_count;
	x86_rep_movs32(SoundAudibleHandles_VA, frame + 0x44u, sound_audible_count);
	SoundSystemUpdate(SoundPlayerCount_VA, SoundEndedCount, SoundEndedHandles_VA, stack, frame + 0xC4u, &eax, p_edx);
	SoundEndedCount = ebp;
	g_esp = g_esp + 0x144u;
	*p_eax = eax;
}

typedef volatile struct
{
	float at_0;
	float y;
	uint32_t at_8[4];
	float at_18;
	float y_2;
	float z;
	float max_range;
	float at_28[3];
	float max_range_2;
} SoundQueueAtPoint_Locals;

/* Queues a 3D sound to start at a point (SoundPendingHandles, 8 at most), unless the same sound is
   already queued over that range or has started there this frame; QuadtreeRefreshObjects starts what is
   queued. */
uint32_t SoundQueueAtPoint(uint32_t sound_handle, uint32_t sound, uint32_t position, uint32_t held)
{
	SoundQueueAtPoint_Locals *local = NULL;
	uint32_t cached_record = 0, eax = 0, edx = 0, frame = 0, held_2 = 0, i = 0, snd = 0, sound_pending_handle_index = 0, vc_class = 0, vc_object_cache_handle = 0, vc_quadtree = 0, vc_snd = 0, vc_sound = 0, vc_sound_2 = 0, vector3 = 0;
	uint32_t saved_eax = 0, sound_handle_2 = 0;
	float x = 0, y = 0, z = 0;

	g_esp = g_esp - 0xB8u;
	frame = g_esp;
	local = (SoundQueueAtPoint_Locals *)XBOX_PTR(frame);
	sound_handle_2 = sound_handle;
	eax = vcGameTime;
	vector3 = position;
	x = Vector3_x(vector3);
	local->y = Vector3_y(vector3);
	edx = SoundPendingCount;
	saved_eax = eax;
	eax = Vector3_z_BITS(vector3);
	local->at_0 = x;
	local->at_8[0] = eax;
	local->at_8[3] = frame + 0x38u;
	local->at_8[2] = 0x20u;
	if ((int32_t)edx >= 8)
	{
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	x = Vector3_x(vector3);
	vc_sound_2 = sound;
	local->max_range = vcSound_max_range(vc_sound_2);
	y = Vector3_y(vector3);
	local->at_18 = x;
	z = Vector3_z(vector3);
	sound_pending_handle_index = 0u;
	local->y_2 = y;
	local->z = z;
	if ((int32_t)edx > 0)
	{
		cached_record = vcObjectCacheData;
		do
		{
			vc_object_cache_handle = SoundPendingHandles(sound_pending_handle_index);
			if (vc_object_cache_handle == vcObjectCacheHandle)
			{
				vc_sound = cached_record;
				if (vc_sound != 0u && vcSound_snd(vc_sound) == vcSound_snd(vc_sound_2))
				{
					local->max_range_2 = vcSound_max_range(vc_sound);
					local->at_28[0] = Vector3_x(vcSound_position_VA(vc_sound));
					local->at_28[1] = Vector3_y(vcSound_position_VA(vc_sound));
					local->at_28[2] = Vector3_z(vcSound_position_VA(vc_sound));
					eax = SphereIntersectClassify(frame + 0x18u, frame + 0x28u);
					if (eax != 0u)
					{
						g_esp = g_esp + 0xB8u;
						return eax;
					}
					edx = SoundPendingCount;
					cached_record = vcObjectCacheData;
				}
			}
			else if (vc_object_cache_handle != 0u && (vc_object_cache_handle & ~0xFFFFFFu) == 0u)
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				cached_record = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = cached_record;
				vc_sound = cached_record;
				if (vc_sound != 0u && vcSound_snd(vc_sound) == vcSound_snd(vc_sound_2))
				{
					local->max_range_2 = vcSound_max_range(vc_sound);
					local->at_28[0] = Vector3_x(vcSound_position_VA(vc_sound));
					local->at_28[1] = Vector3_y(vcSound_position_VA(vc_sound));
					local->at_28[2] = Vector3_z(vcSound_position_VA(vc_sound));
					eax = SphereIntersectClassify(frame + 0x18u, frame + 0x28u);
					if (eax != 0u)
					{
						g_esp = g_esp + 0xB8u;
						return eax;
					}
					edx = SoundPendingCount;
					cached_record = vcObjectCacheData;
				}
			}
			sound_pending_handle_index++;
		} while ((int32_t)sound_pending_handle_index < (int32_t)edx);
	}
	vc_quadtree = SoundQuadtree;
	i = 0u;
	local->at_8[1] = 0u;
	SpatialTreeCollectNearPoint(vcQuadtree_nodes(vc_quadtree), frame);
	if ((int32_t)local->at_8[1] > 0)
	{
		edx = vcObjectCacheHandle;
		cached_record = vcObjectCacheData;
		do
		{
			eax = MEM32(frame + 0x38u + i * 4u);
			if (eax != edx)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					vc_sound = 0u;
				else
				{
					edx = eax;
					vc_class = vcClassByType(eax >> 16);
					vcObjectCacheHandle = edx;
					cached_record = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
					vcObjectCacheData = cached_record;
					vc_sound = cached_record;
				}
			}
			else
				vc_sound = cached_record;
			if (MEM32(vc_sound) == vcSound_snd(vc_sound_2))
			{
				eax = MEM32(vc_sound + 8u) - saved_eax;
				if (eax < 0x64u)
				{
					g_esp = g_esp + 0xB8u;
					return eax;
				}
			}
			i++;
		} while ((int32_t)i < (int32_t)local->at_8[1]);
	}
	edx = sound_handle_2;
	SoundPendingHandles((uint32_t)SoundPendingCount) = edx;
	Vector3_x(vcSound_position_VA(vc_sound_2)) = Vector3_x(vector3);
	Vector3_y(vcSound_position_VA(vc_sound_2)) = Vector3_y(vector3);
	held_2 = held;
	Vector3_z(vcSound_position_VA(vc_sound_2)) = Vector3_z(vector3);
	vcSound_queue_time(vc_sound_2) = saved_eax;
	snd = vcSound_snd(vc_sound_2);
	vcSound_held(vc_sound_2) = held_2;
	if (snd == vcObjectCacheHandle)
	{
		vc_snd = vcObjectCacheData;
		eax = vcSnd_play_time_ms(vc_snd) + vcSound_queue_time(vc_sound_2) + 0x64u;
		vcSound_expire_time(vc_sound_2) = eax;
		SoundPendingCount = SoundPendingCount + 1u;
		if ((held_2 & 1u) == 0u)
		{
			g_eax = eax;
			vcObjectReleaseLater(edx, 0u);
		}
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	if (snd == 0u || (snd & ~0xFFFFFFu) != 0u)
	{
		vc_snd = 0u;
		eax = vcSnd_play_time_ms(vc_snd) + vcSound_queue_time(vc_sound_2) + 0x64u;
		vcSound_expire_time(vc_sound_2) = eax;
		SoundPendingCount = SoundPendingCount + 1u;
		if ((held_2 & 1u) == 0u)
		{
			g_eax = eax;
			vcObjectReleaseLater(edx, 0u);
		}
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	vcObjectCacheHandle = snd;
	vc_snd = MEM32((snd & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(snd >> 16)));
	vcObjectCacheData = vc_snd;
	eax = vcSnd_play_time_ms(vc_snd) + vcSound_queue_time(vc_sound_2) + 0x64u;
	vcSound_expire_time(vc_sound_2) = eax;
	SoundPendingCount = SoundPendingCount + 1u;
	if ((held_2 & 1u) == 0u)
	{
		g_eax = eax;
		vcObjectReleaseLater(edx, 0u);
	}
	g_esp = g_esp + 0xB8u;
	return eax;
}

/* Plays a vcSound at a point: a sound that is not positional plays at once (SoundSlotPlayBuffer); a
   positional one only if none of its class is already playing near the point (SoundQueueAtPoint);
   nothing while the sound system is off (0x23A25C). */
uint32_t vcSoundPlayAtPoint(uint32_t sound_handle, uint32_t position)
{
	uint32_t position_2 = 0, result = 0, vc_class = 0, vc_sound = 0;

	result = sound_handle;
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			vc_sound = 0u;
		else
		{
			vc_class = vcClassByType(result >> 16);
			vcObjectCacheHandle = result;
			vc_sound = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_sound;
		}
	}
	else
		vc_sound = vcObjectCacheData;
	if ((uint32_t)SoundPaused != 0u)
		return result;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
	{
		result = SoundSlotPlayBuffer(result);
		return result;
	}
	position_2 = position;
	result = SoundQueueAtPoint(result, vc_sound, position_2, 0u);
	return result;
}

/* Like vcSoundPlayAtPoint for a positional sound only (it does nothing for another), but keeps the
   sound's reference instead of letting it go later: the sound nodes and the pod scouts start theirs this
   way. */
uint32_t vcSoundPlayAtPointHeld(uint32_t sound_handle, uint32_t position)
{
	uint32_t position_2 = 0, result = 0, vc_class = 0, vc_sound = 0;

	result = sound_handle;
	if (result == vcObjectCacheHandle)
	{
		vc_sound = vcObjectCacheData;
		if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) != 0u)
		{
			position_2 = position;
			result = SoundQueueAtPoint(result, vc_sound, position_2, 1u);
		}
		return result;
	}
	if (result == 0u || (result & ~0xFFFFFFu) != 0u)
	{
		vc_sound = 0u;
		if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) != 0u)
		{
			position_2 = position;
			result = SoundQueueAtPoint(result, vc_sound, position_2, 1u);
		}
		return result;
	}
	vc_class = vcClassByType(result >> 16);
	vcObjectCacheHandle = result;
	vc_sound = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_sound;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) != 0u)
	{
		position_2 = position;
		result = SoundQueueAtPoint(result, vc_sound, position_2, 1u);
	}
	return result;
}

/* Removes the object from the quadtree at MEM32(0x23A254) via vcQuadtreeRemove when the object's flag
   bit 1 is set, clearing its quadtree link and timing fields. */
uint32_t ObjectRemoveFromQuadtree(uint32_t object)
{
	uint32_t edi = 0, ignored = 0, result = 0, vc_sound = 0;

	result = object;
	edi = 0u;
	if (result != vcObjectCacheHandle)
	{
		if (result == edi || (result & ~0xFFFFFFu) != 0u)
			vc_sound = 0u;
		else
		{
			vcObjectCacheHandle = result;
			result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(result >> 16)));
			vcObjectCacheData = result;
			vc_sound = result;
		}
	}
	else
		vc_sound = vcObjectCacheData;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
		return result;
	result = vcSound_quadtree_entry(vc_sound);
	if (result != edi)
	{
		vcQuadtreeRemove(SoundQuadtree, result, &result, &ignored);
		vcSound_quadtree_entry(vc_sound) = edi;
	}
	vcSound_held(vc_sound) = edi;
	vcSound_queue_time(vc_sound) = edi;
	vcSound_expire_time(vc_sound) = edi;
	return result;
}

/* Resolves the object handle and, if the object is flagged, copies a position vector into it and calls
   vcQuadtreeMove to update its quadtree node. */
uint32_t ObjectSetPosition(uint32_t object_handle, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, object_handle_2 = 0, vector3 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			eax = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	if ((MEM8(eax + 4u) & 1u) != 0u)
	{
		vector3 = position;
		edx = eax + 0x18u;
		MEMF(edx) = Vector3_x(vector3);
		MEMF(eax + 0x1Cu) = Vector3_y(vector3);
		MEMF(eax + 0x20u) = Vector3_z(vector3);
		ecx = MEM32(eax + 0x3Cu);
		if (ecx != 0u)
			vcQuadtreeMove(SoundQuadtree, ecx, edx, MEM32(eax + 0x34u), &eax, &ignored);
	}
	return eax;
}

/* Sets the object's minimum and maximum range from arg1 and arg2, stores the inverse span, and calls
   vcQuadtreeMove to update its quadtree node. */
void SoundObjectSetRange(uint32_t sound, uint32_t min_range, uint32_t max_range)
{
	uint32_t ignored = 0, ignored_2 = 0, quadtree_entry = 0, radius = 0, sound_2 = 0, vc_sound = 0;

	sound_2 = sound;
	if (sound_2 != vcObjectCacheHandle)
	{
		if (sound_2 == 0u || (sound_2 & ~0xFFFFFFu) != 0u)
			vc_sound = 0u;
		else
		{
			vcObjectCacheHandle = sound_2;
			vc_sound = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(sound_2 >> 16)));
			vcObjectCacheData = vc_sound;
		}
	}
	else
		vc_sound = vcObjectCacheData;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) != 0u)
	{
		vcSound_max_range_BITS(vc_sound) = max_range;
		quadtree_entry = vcSound_quadtree_entry(vc_sound);
		vcSound_min_range_BITS(vc_sound) = min_range;
		vcSound_range_scale(vc_sound) = (float)x87_round(1.0 / x87_round(x87_float(max_range) - x87_float(min_range)));
		if (quadtree_entry != 0u)
		{
			radius = max_range;
			vcQuadtreeMove(SoundQuadtree, quadtree_entry, vc_sound + 0x18u, radius, &ignored, &ignored_2);
		}
	}
}

/* Reads the object's minimum and maximum range into the pointers arg1 and arg2. */
void SoundObjectGetRange(uint32_t sound, uint32_t min_range, uint32_t max_range)
{
	uint32_t max_range_2 = 0, min_range_2 = 0, sound_2 = 0, vc_sound = 0;

	sound_2 = sound;
	if (sound_2 != vcObjectCacheHandle)
	{
		if (sound_2 == 0u || (sound_2 & ~0xFFFFFFu) != 0u)
			vc_sound = 0u;
		else
		{
			vcObjectCacheHandle = sound_2;
			vc_sound = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(sound_2 >> 16)));
			vcObjectCacheData = vc_sound;
		}
	}
	else
		vc_sound = vcObjectCacheData;
	if ((((uint8_t)vcSound_flags(vc_sound)) & 1u) == 0u)
		return;
	min_range_2 = min_range;
	if (min_range_2 != 0u)
		MEMF(min_range_2) = vcSound_min_range(vc_sound);
	max_range_2 = max_range;
	if (max_range_2 != 0u)
		MEMF(max_range_2) = vcSound_max_range(vc_sound);
}

/* The copy callback of vcSound: fills the new sound with the 0x48 bytes of the other, then gives it the
   other's vcSnd (SoundSlotSetObject takes the reference). Hands back the new record. */
uint32_t vcSound_Copy(uint32_t handle, uint32_t source)
{
	uint32_t copy_record = 0, vc_class = 0, vc_sound = 0, vc_sound_handle = 0;

	vc_sound_handle = handle;
	if (vc_sound_handle != vcObjectCacheHandle)
	{
		if (vc_sound_handle == 0u || (vc_sound_handle & ~0xFFFFFFu) != 0u)
			copy_record = 0u;
		else
		{
			vc_class = vcClassByType(vc_sound_handle >> 16);
			vcObjectCacheHandle = vc_sound_handle;
			copy_record = MEM32((vc_sound_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = copy_record;
		}
	}
	else
		copy_record = vcObjectCacheData;
	vc_sound = source;
	x86_rep_movs32(copy_record, vc_sound, 0x12u);
	vcSound_snd(copy_record) = 0u;
	SoundSlotSetObject(vc_sound_handle, vcSound_snd(vc_sound));
	return copy_record;
}

/* The load callback of vcSound: reads its vcSnd (vcObjectLoad, given to SoundSlotSetObject) and its
   flags; a sound placed in the world (flag 1) then reads its position and three more words (+0x30,
   +0x34, +0x38). Hands back 1. */
uint32_t vcSound_Load(uint32_t handle, uint32_t sound_file, uint32_t sound)
{
	uint32_t flags_ptr = 0, ignored = 0, ignored_2 = 0, object_handle = 0, sound_file_2 = 0, vc_sound = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	sound_file_2 = sound_file;
	object_handle = vcObjectLoad(sound_file_2);
	SoundSlotSetObject(handle_2, object_handle);
	vc_sound = sound;
	flags_ptr = vc_sound + 4u;
	vcFileReadU32(sound_file_2, flags_ptr);
	if ((MEM8(flags_ptr) & 1u) != 0u)
	{
		FileReadTriples(sound_file_2, vc_sound + 0x18u, 1u, &ignored, &ignored_2);
		vcFileReadU32(sound_file_2, vc_sound + 0x30u);
		vcFileReadU32(sound_file_2, vc_sound + 0x34u);
		vcFileReadU32(sound_file_2, vc_sound + 0x38u);
	}
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint32_t at_10[3];
	uint8_t gap_1C[28];
	uint32_t at_38;
	uint8_t gap_3C[4];
	uint32_t at_40[5];
	uint8_t gap_54[8];
	uint32_t at_5C[3];
} vcSound_Register_Locals;

/* Registers the vcSound class (class 0x1D) with its callbacks, after vcSnd's; makes the quadtree the
   placed sounds go in (0x23A254, over a square of 16000) and starts the sound system (SoundSystemInit). */
void vcSound_Register(void)
{
	vcSound_Register_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, sound_quadtree = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (vcSound_Register_Locals *)XBOX_PTR(frame);
	vcSnd_Register();
	x86_rep_stos32(frame + 0x10u, 0u, 0x17u);
	ecx = MEM32(VcSoundText_VA + 0x4u);
	edx = frame;
	local->at_38 = 0u;
	local->at_40[0] = 0u;
	eax = MEM32(VcSoundText_VA);
	local->at_40[3] = vcDefault_CollectFirstChild_VA;
	local->at_5C[2] = vcSound_GetSize_VA;
	local->at_40[1] = vcSound_Create_VA;
	local->at_5C[0] = vcSound_Copy_VA;
	local->at_40[2] = vcSound_Destroy_VA;
	local->at_40[4] = vcSound_Load_VA;
	local->at_5C[1] = vcSound_InUse_VA;
	local->at_10[0] = 0x1Du;
	local->at_10[1] = eax;
	local->at_10[2] = ecx;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = 0x467A0000u;
	vcQuadtreeCreate(ecx, 5u, edx, 0x100u, &sound_quadtree, &edx);
	SoundQuadtree = sound_quadtree;
	edx = vcSoundSystemInit();
	vcRegisterClass(frame + 0x10u, 0x200u);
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
	vcSoundListMove(ARG32(0));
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
