/**
 *    Name:        engine/vcMusic.c
 *    Description: the engine's vcMusic class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Returns in p_eax the index (0-3) of the music part: the entry at ecx+0x8C indexed by ecx+0x88 when
   ecx+0x80 is set, otherwise the count of the entries starting at ecx+0x14+(ecx+0x88<<4) whose value is
   below ecx+0xC0, which is also left in p_edx. */
void MusicGetPartIndex(uint32_t ecx, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_edi)
{
	*p_edx = vcMusic_part_active(ecx);
	*p_eax = 0u;
	if (*p_edx != 0u)
	{
		*p_eax = MEM32(ecx + vcMusic_current_part(ecx) * 4u + 0x8Cu);
		return;
	}
	*p_edx = vcMusic_ring_offset(ecx);
	ecx = ((uint32_t)vcMusic_current_part(ecx) << 4) + ecx + 0x14u;
	do
	{
		if (*p_edx <= MEM32(ecx))
			break;
		(*p_eax)++;
		ecx += 4u;
	} while ((int32_t)*p_eax < 3);
}

/* Cancels the object's pending I/O with xapi_CancelIo, waits for it with xapi_GetOverlappedResult and
   closes the handle at field 0xA4 with xapi_CloseHandle (or closes it directly when field 0xC4 is
   clear). */
void MusicFileCancelAndClose(uint32_t music, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ecx = 0, edi = 0, esi_2 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = music;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 8u);
	eax = MEM32(esi_2 + 0xA4u);
	if (eax == 0xFFFFFFFFu)
	{
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		*p_eax = eax;
		*p_esi = esi_2;
		return;
	}
	if (MEM32(esi_2 + 0xC4u) == 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2 + 0xA4u);
		x86_call(xapi_CloseHandle, 0x001293AFu, 0);
		eax = g_eax;
		*p_edx = g_edx;
		MEM32(esi_2 + 0xA4u) = 0xFFFFFFFFu;
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		*p_eax = eax;
		*p_esi = esi_2;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(xapi_CancelIo, 0x00129371u, 0);
	edi = esi_2 + 0xC8u;
	g_esp = g_esp + 4u;
	do
	{
		ecx = MEM32(esi_2 + 0xA4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		eax = g_esp + 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		eax = x86_call(xapi_GetOverlappedResult, 0x00129394u, 0);
		g_esp = g_esp + 0x10u;
	} while (eax == 0u);
	MEM32(esi_2 + 0xC4u) = 0u;
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(esi_2 + 0xA4u);
	x86_call(xapi_CloseHandle, 0x001293AFu, 0);
	eax = g_eax;
	*p_edx = g_edx;
	MEM32(esi_2 + 0xA4u) = 0xFFFFFFFFu;
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_esi = esi_2;
}

/* Stops and releases each of the object's DirectSound buffers with IDirectSoundBuffer_Stop,
   IDirectSoundBuffer_SetBufferData and IDirectSoundBuffer_Release, frees its crt_free allocations and
   closes its handles at 0xE8 and 0xD8 with xapi_CloseHandle. */
uint32_t MusicBufferDestroy(uint32_t edx, uint32_t edi, uint32_t object)
{
	uint32_t buffer_bytes = 0, buffer_data = 0, eax = 0, edi_2 = 0, edx_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ptr = 0, sound_buffer = 0, vc_music = 0;
	uint32_t t1 = 0;

	esi = object;
	vc_music = esi;
	MusicFileCancelAndClose(vc_music, &ignored, &edx, &esi, &edi);
	sound_buffer = MEM32(esi);
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Stop, 0x001293D7u, 1, sound_buffer);
	ignored = g_eax;
	edx = g_edx;
	buffer_bytes = 0u;
	buffer_data = 0u;
	sound_buffer = MEM32(esi);
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x001293E3u, 3, sound_buffer, buffer_data, buffer_bytes);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = MEM32(esi);
	sound_buffer = edx_2;
	g_edx = edx_2;
	x86_call(IDirectSoundBuffer_Release, 0x001293EBu, 1, sound_buffer);
	edx_2 = g_edx;
	eax = MEM32(esi + 0xB4u);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx_2;
		x86_call(crt_free, 0x001293FBu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
	}
	ptr = MEM32(esi + 0xB8u);
	g_edx = edx_2;
	x86_call(crt_free, 0x0012940Au, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	handle = MEM32(esi + 0xE8u);
	x86_call(xapi_CloseHandle, 0x00129419u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_edx;
	handle = MEM32(esi + 0xD8u);
	x86_call(xapi_CloseHandle, 0x00129425u, 1, handle);
	ignored = g_eax;
	edx_2 = g_edx;
	esi += 4u;
	edi_2 = 3u;
	do
	{
		sound_buffer = MEM32(esi);
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_Stop, 0x00129438u, 1, sound_buffer);
		ignored = g_eax;
		edx_2 = g_edx;
		buffer_bytes = 0u;
		buffer_data = 0u;
		sound_buffer = MEM32(esi);
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x00129444u, 3, sound_buffer, buffer_data, buffer_bytes);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		edx_2 = MEM32(esi);
		sound_buffer = edx_2;
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_Release, 0x0012944Cu, 1, sound_buffer);
		edx_2 = g_edx;
		ptr = MEM32(esi + 0xA4u);
		g_edx = edx_2;
		x86_call(crt_free, 0x00129458u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		esi += 4u;
		t1 = edi_2;
		edi_2 = t1 - 1u;
	} while (t1 != 1u);
	MusicStream = 0u;
	MusicHandle = 0u;
	return edx_2;
}

/* Copies edx bytes out of the ring buffer (arg1, eax bytes long) from the offset stored at *arg2 into
   arg0, in two pieces when the read passes the end of the ring, and stores the offset it ends at back in
   *arg2 (SoundStreamBufferUpdate reads the stream's data this way). */
uint32_t CircularBufferRead(uint32_t eax, uint32_t edx, uint32_t destination, uint32_t buffer, uint32_t offset)
{
	uint8_t eax_3 = 0;
	uint32_t destination_2 = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, offset_2 = 0;
	uint32_t saved_buffer = 0, saved_destination = 0;

	saved_destination = destination;
	saved_buffer = buffer;
	offset_2 = offset;
	ebx = eax;
	eax_2 = MEM32(offset_2);
	esi = buffer + eax_2;
	destination_2 = destination;
	if ((int32_t)ebx < (int32_t)(eax_2 + edx))
	{
		ebx -= eax_2;
		ecx = ebx;
		eax_3 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_movs32(destination_2, esi, ecx);
		x86_rep_movs8(destination_2 + ecx * 4u, esi + ecx * 4u, eax_3 & 3u);
		esi = saved_buffer;
		edx -= ebx;
		edi = ebx + saved_destination;
		ecx = edx;
		eax_3 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_movs32(edi, esi, ecx);
		x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, eax_3 & 3u);
		MEM32(offset_2) = edx;
		return edx;
	}
	ecx = edx;
	eax_3 = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_movs32(destination_2, esi, ecx);
	x86_rep_movs8(destination_2 + ecx * 4u, esi + ecx * 4u, eax_3 & 3u);
	eax_2 = MEM32(offset_2) + edx;
	edx_2 = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, ebx);
	MEM32(offset_2) = edx_2;
	return edx_2;
}

/* Services a streaming DirectSound buffer: gets its play position with
   IDirectSoundBuffer_GetCurrentPosition and status with IDirectSoundBuffer_GetStatus, refills it from
   the file read by xapi_ReadFile (opened via xapi_CreateFileA, tracked with xapi_GetOverlappedResult and
   xapi_CloseHandle, allocated with crt_malloc and freed with crt_free), then sets volume with
   IDirectSoundBuffer_SetVolume and plays it with IDirectSoundBuffer_Play. */
uint32_t SoundStreamBufferUpdate(uint32_t edx)
{
	uint32_t carry = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, buffer = 0, destination = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, offset = 0, play_flags = 0, ptr = 0, reserved = 0, reserved_2 = 0, size = 0, sound_buffer = 0, volume = 0;
	uint32_t saved_ebx = 0, stack = 0, stack_40 = 0;
	uint32_t t1 = 0, t2 = 0;

	eax = MusicStream;
	ebx = 0u;
	g_esp = g_esp - 0x18u;
	if (eax == 0u || MEM32(eax + 0x7Cu) == ebx || MEM32(eax + 0x84u) != ebx)
	{
		g_esp = g_esp + 0x18u;
		return edx;
	}
	ecx = MEM32(eax + 0x88u);
	if (ecx != 0xFFFFFFFFu)
	{
		arg2 = g_esp;
		arg1 = g_esp + 0xCu;
		arg0 = MEM32(eax + ecx * 4u + 4u);
		x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x00129548u, 3, arg0, arg1, arg2);
		ignored = g_eax;
		ignored_2 = g_edx;
		eax = MusicStream;
	}
	arg2 = g_esp;
	arg1 = g_esp + 0x10u;
	arg0 = MEM32(eax);
	x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x00129560u, 3, arg0, arg1, arg2);
	ignored = g_eax;
	ignored_2 = g_edx;
	eax = MusicStream;
	if (MEM32(eax + 0x80u) == ebx)
	{
		arg2 = ebx;
		arg1 = g_esp + 8u;
		arg0 = MEM32(eax);
		x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x00129795u, 3, arg0, arg1, arg2);
		eax = g_eax;
		ignored_2 = g_edx;
		edx = 0xFFF0u;
		carry = MEM32(g_esp + 8u) < 0xFFF0u;
		esi = MusicStream;
		t1 = eax - eax - carry;
		MEM32(g_esp + 0x14u) = 0u - t1;
		eax = MEM32(esi + 0xBCu);
		if (0u == t1)
		{
			if (eax != ebx)
			{
				offset = esi + 0xC0u;
				buffer = MEM32(esi + 0xB4u);
				destination = MEM32(esi + 0xB8u);
				eax = MEM32(esi + MEM32(esi + 0x88u) * 4u + 0x98u);
				edx = CircularBufferRead(eax, edx, destination, buffer, offset);
				MEM32(esi + 0xBCu) = ebx;
			}
			g_esp = g_esp + 0x18u;
			return edx;
		}
		if (eax != ebx)
		{
			g_esp = g_esp + 0x18u;
			return edx;
		}
		offset = esi + 0xC0u;
		buffer = MEM32(esi + 0xB4u);
		destination = MEM32(esi + 0xB8u) + edx;
		eax = MEM32(esi + MEM32(esi + 0x88u) * 4u + 0x98u);
		edx = CircularBufferRead(eax, edx, destination, buffer, offset);
		MEM32(esi + 0xBCu) = 1u;
		g_esp = g_esp + 0x18u;
		return edx;
	}
	arg1 = g_esp + 4u;
	arg0 = MEM32(eax + MEM32(eax + 0x88u) * 4u + 4u);
	x86_call(IDirectSoundBuffer_GetStatus, 0x00129586u, 2, arg0, arg1);
	ignored = g_eax;
	ignored_2 = g_edx;
	eax = MusicStream;
	edx = MEM32(eax + 0xE4u);
	ecx = MEM32(eax + 0xE0u);
	if ((int32_t)ecx <= (int32_t)edx)
	{
		if (MEM32(eax + 0xC4u) == ebx)
		{
			if (MEM32(g_esp + 4u) != ebx)
			{
				g_esp = g_esp + 0x18u;
				return edx;
			}
			volume = ecx;
			sound_buffer = MEM32(eax);
			x86_call(IDirectSoundBuffer_SetVolume, 0x00129763u, 2, sound_buffer, volume);
			ignored = g_eax;
			ignored_2 = g_edx;
			edx_2 = MEM32(MusicStream);
			play_flags = 1u;
			reserved_2 = ebx;
			reserved = ebx;
			sound_buffer = edx_2;
			g_edx = edx_2;
			x86_call(IDirectSoundBuffer_Play, 0x00129775u, 4, sound_buffer, reserved, reserved_2, play_flags);
			ignored = g_eax;
			ignored_3 = g_ecx;
			edx_2 = g_edx;
			MEM32(MusicStream + 0x80u) = ebx;
			g_esp = g_esp + 0x18u;
			return edx_2;
		}
		if (MEM32(eax + 0xDCu) != ebx)
		{
			ecx = MEM32(eax + 0x88u);
			edx_2 = MEM32(eax + (MEM32(eax + ecx * 4u + 0x8Cu) + ecx * 4u + 4u) * 4u);
			MEM32(eax + 0xC0u) = edx_2;
			x86_rep_movs32(MEM32(eax + 0xB8u), MEM32(eax + 0xB4u) + edx_2, 0x7FF8u);
			MEM32(eax + 0xBCu) = 1u;
			MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) + 0x1FFE0u;
			MEM32(eax + 0xC4u) = ebx;
			handle = MEM32(eax + 0xA4u);
			x86_call(xapi_CloseHandle, 0x00129734u, 1, handle);
			ignored = g_eax;
			edx_2 = g_edx;
			eax = MusicStream;
			MEM32(eax + 0xA4u) = 0xFFFFFFFFu;
			MEM32(eax + 0xDCu) = ebx;
			g_esp = g_esp + 0x18u;
			return edx_2;
		}
		arg3 = ebx;
		arg2 = g_esp + 8u;
		edx = eax + 0xC8u;
		arg1 = edx;
		arg0 = MEM32(eax + 0xA4u);
		g_edx = edx;
		x86_call(xapi_GetOverlappedResult, 0x001296D2u, 4, arg0, arg1, arg2, arg3);
		eax = g_eax;
		edx = g_edx;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x18u;
			return edx;
		}
		eax = MusicStream;
		ecx = MEM32(eax + 0x88u);
		edx_2 = MEM32(eax + (MEM32(eax + ecx * 4u + 0x8Cu) + ecx * 4u + 4u) * 4u);
		MEM32(eax + 0xC0u) = edx_2;
		x86_rep_movs32(MEM32(eax + 0xB8u), MEM32(eax + 0xB4u) + edx_2, 0x7FF8u);
		MEM32(eax + 0xBCu) = 1u;
		MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) + 0x1FFE0u;
		MEM32(eax + 0xC4u) = ebx;
		handle = MEM32(eax + 0xA4u);
		x86_call(xapi_CloseHandle, 0x00129734u, 1, handle);
		ignored = g_eax;
		edx_2 = g_edx;
		eax = MusicStream;
		MEM32(eax + 0xA4u) = 0xFFFFFFFFu;
		MEM32(eax + 0xDCu) = ebx;
		g_esp = g_esp + 0x18u;
		return edx_2;
	}
	if ((int32_t)edx >= -0x2710)
	{
		volume = edx;
		edx_2 = MEM32(eax);
		sound_buffer = edx_2;
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_SetVolume, 0x00129687u, 2, sound_buffer, volume);
		ignored = g_eax;
		edx_2 = g_edx;
		eax = MusicStream;
		MEM32(eax + 0xE4u) = MEM32(eax + 0xE4u) - 0xA6u;
		g_esp = g_esp + 0x18u;
		return edx_2;
	}
	MEM32(eax + 0xE4u) = ecx;
	ecx = MEM32(eax + 0xB4u);
	if (ecx != ebx)
	{
		ptr = ecx;
		g_edx = edx;
		x86_call(crt_free, 0x001295C1u, 1, ptr);
		ignored = g_eax;
		ignored_3 = g_ecx;
		edx = g_edx;
		eax = MusicStream;
	}
	MEM32(eax + 0xD0u) = ebx;
	MEM32(eax + 0xD4u) = ebx;
	esi = (MEM32(eax + MEM32(eax + 0x88u) * 4u + 0x98u) + 0x7FFu) & ~0x7FFu;
	size = esi;
	g_edx = edx;
	x86_call(crt_malloc, 0x001295F4u, 1, size);
	eax = g_eax;
	edx = g_edx;
	ecx = MusicStream;
	saved_ebx = ebx;
	edi = 1u;
	stack = 1u;
	MEM32(ecx + 0xB4u) = eax;
	stack_40 = MEM32(ecx + 0x88u);
	handle = MusicHandle;
	eax = x86_call(vcObjectGetName_entry, 0x00129629u, 1, handle);
	arg1 = eax;
	format = FormatSoundStreamFile_VA;
	arg2 = stack_40;
	eax = x86_call(vcFormat_entry, 0x00129637u, 3, format, arg1, arg2);
	arg0 = eax;
	arg1 = 0x80000000u;
	arg2 = stack;
	arg3 = saved_ebx;
	arg4 = 3u;
	arg5 = 0x60000080u;
	x86_call(xapi_CreateFileA, 0x00129640u, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	eax = g_eax;
	ignored_2 = g_edx;
	ecx = MusicStream;
	arg4 = ecx + 0xC8u;
	arg3 = ebx;
	MEM32(ecx + 0xA4u) = eax;
	arg2 = esi;
	arg1 = MEM32(ecx + 0xB4u);
	arg0 = eax;
	x86_call(xapi_ReadFile, 0x00129662u, 5, arg0, arg1, arg2, arg3, arg4);
	eax = g_eax;
	edx_2 = g_edx;
	t2 = eax;
	eax = MusicStream;
	if (t2 != 0u)
		MEM32(eax + 0xDCu) = edi;
	MEM32(eax + 0xC4u) = edi;
	g_esp = g_esp + 0x18u;
	return edx_2;
}

/* Switches the music object to part arg1: when the part changes it recomputes the chunk index with
   MusicGetChunkIndex, then calls IDirectSoundBuffer_SetPlayRegion, IDirectSoundBuffer_Play and
   IDirectSoundBuffer_Stop on the part's buffers and sets the started flags at +0x7C/+0x80. */
void MusicPlayPart(uint32_t handle, uint32_t part, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, play_flags = 0, play_length = 0, play_start = 0, reserved = 0, reserved_2 = 0, sound_buffer = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0xC4u);
	ecx = 0u;
	if (eax != 0u)
	{
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	ebx = MEM32(esi + 0x88u);
	edi = part;
	if (ebx != edi)
	{
		if ((int32_t)ebx >= 0)
		{
			ecx = esi;
			MusicGetPartIndex(ecx, &eax, &edx, &edi);
			t1 = (eax + 1u) & 0x80000003u;
			eax = t1;
			if ((int32_t)t1 < 0)
				eax = ((eax - 1u) | 0xFFFFFFFCu) + 1u;
			MEM32(esi + ebx * 4u + 0x8Cu) = eax;
		}
		ecx = 1u;
	}
	eax = MEM32(esi + 0x7Cu);
	if (eax != 0u && ecx == 0u)
	{
		MEM32(esi + 0x7Cu) = 1u;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	if (MEM32(esi + 0x80u) == 0u)
	{
		carry = eax != 0u;
		eax = 0u - eax;
		MEM32(esi + 0xE4u) = ((eax - eax - carry) & 0x2674u) - 0x271Au;
	}
	else
	{
		edx_2 = MEM32(esi + 0x88u);
		sound_buffer = MEM32(esi + edx_2 * 4u + 4u);
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_Stop, 0x001298F7u, 1, sound_buffer);
		ignored = g_eax;
		edx_2 = g_edx;
		MEM32(esi + 0xE4u) = 0xFFFFD8E6u;
	}
	MEM32(esi + 0x88u) = edi;
	eax = MEM32(esi + edi * 4u + 0x8Cu) + edi * 5u;
	ecx = MEM32(esi + eax * 4u + 0x40u);
	play_length = MEM32(esi + eax * 4u + 0x44u) - ecx;
	play_start = ecx;
	sound_buffer = MEM32(esi + edi * 4u + 4u);
	x86_call(IDirectSoundBuffer_SetPlayRegion, 0x00129940u, 3, sound_buffer, play_start, play_length);
	ignored = g_eax;
	ignored_2 = g_edx;
	edx = MEM32(esi + edi * 4u + 4u);
	play_flags = 2u;
	reserved_2 = 0u;
	reserved = 0u;
	sound_buffer = edx;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Play, 0x00129950u, 4, sound_buffer, reserved, reserved_2, play_flags);
	ignored = g_eax;
	ignored_3 = g_ecx;
	edx = g_edx;
	sound_buffer = MEM32(esi);
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Stop, 0x00129958u, 1, sound_buffer);
	eax = g_eax;
	edx = g_edx;
	MEM32(esi + 0x80u) = 1u;
	MEM32(esi + 0x7Cu) = 1u;
	*p_eax = eax;
	*p_edx = edx;
}

/* Pauses the music object: when the flag at +0x7C is set and it is not already paused (+0x84 == 0) it
   calls IDirectSoundBuffer_Stop on the current part's buffer and on buffer 0, then sets +0x84. */
uint32_t MusicPause(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, sound_buffer = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0x7Cu);
	if (eax != 0u)
	{
		eax = MEM32(esi + 0x84u);
		if (eax == 0u)
		{
			if (MEM32(esi + 0x80u) != 0u)
			{
				edx = MEM32(esi + 0x88u);
				sound_buffer = MEM32(esi + edx * 4u + 4u);
				g_edx = edx;
				x86_call(IDirectSoundBuffer_Stop, 0x001299E5u, 1, sound_buffer);
				ignored = g_eax;
				edx = g_edx;
			}
			sound_buffer = MEM32(esi);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x001299EDu, 1, sound_buffer);
			eax = g_eax;
			edx = g_edx;
			MEM32(esi + 0x84u) = 1u;
		}
	}
	return eax;
}

/* Resumes the music object: when +0x7C and +0x84 are set it calls IDirectSoundBuffer_Play on buffer 0 or
   on the current part's buffer depending on the flag at +0x80, and clears +0x84. */
uint32_t MusicResume(uint32_t handle)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, play_flags = 0, reserved = 0, reserved_2 = 0, sound_buffer = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0x7Cu);
	if (eax == 0u)
		return eax;
	eax = MEM32(esi + 0x84u);
	if (eax == 0u)
		return eax;
	if (MEM32(esi + 0x80u) == 0u)
	{
		play_flags = 1u;
		reserved_2 = 0u;
		reserved = 0u;
		sound_buffer = MEM32(esi);
		x86_call(IDirectSoundBuffer_Play, 0x00129A95u, 4, sound_buffer, reserved, reserved_2, play_flags);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		MEM32(esi + 0x84u) = 0u;
		return eax;
	}
	play_flags = 0u;
	reserved_2 = 0u;
	reserved = 0u;
	sound_buffer = MEM32(esi + MEM32(esi + 0x88u) * 4u + 4u);
	x86_call(IDirectSoundBuffer_Play, 0x00129A7Bu, 4, sound_buffer, reserved, reserved_2, play_flags);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(esi + 0x84u) = 0u;
	return eax;
}

/* Releases the music object: stops the part and main buffers with IDirectSoundBuffer_Stop, closes the
   stream with MusicFileCancelAndClose, and resets the state fields +0x7C, +0x80, +0x84, +0x88 and +0xBC. */
void MusicRelease(uint32_t handle, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_edi)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, music = 0, sound_buffer = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	if (MEM32(esi + 0x7Cu) != 0u && MEM32(esi + 0x84u) == 0u)
	{
		if (MEM32(esi + 0x80u) != 0u)
		{
			edx = MEM32(esi + 0x88u);
			sound_buffer = MEM32(esi + edx * 4u + 4u);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x00129B25u, 1, sound_buffer);
			ignored = g_eax;
			edx = g_edx;
		}
		sound_buffer = MEM32(esi);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x00129B2Du, 1, sound_buffer);
		ignored = g_eax;
		edx = g_edx;
	}
	music = esi;
	MusicFileCancelAndClose(music, &eax, &edx, &esi, p_edi);
	MEM32(esi + 0xBCu) = 1u;
	MEM32(esi + 0x88u) = 0xFFFFFFFFu;
	MEM32(esi + 0x80u) = 0u;
	MEM32(esi + 0x84u) = 0u;
	MEM32(esi + 0x7Cu) = 0u;
	*p_eax = eax;
	*p_edx = edx;
}

/* Converts arg1 to a DirectSound volume, stores it at +0xE0 and calls IDirectSoundBuffer_SetVolume on
   buffer 0 and on the three part buffers. */
uint32_t MusicSetBufferVolumes(uint32_t handle, uint32_t volume)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, sound_buffer = 0, volume_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	f0 = x87_round(1.0 - x87_float(volume));
	volume_2 = volume;
	esi = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	volume = esi;
	sound_buffer = MEM32(edi);
	MusicBufferVolume_BITS = volume_2;
	x86_call(IDirectSoundBuffer_SetVolume, 0x00129BF9u, 2, sound_buffer, volume);
	ignored = g_eax;
	ignored_2 = g_edx;
	MEM32(edi + 0xE0u) = esi;
	ebx = 3u;
	edi += 4u;
	do
	{
		volume = esi;
		sound_buffer = MEM32(edi);
		x86_call(IDirectSoundBuffer_SetVolume, 0x00129C10u, 2, sound_buffer, volume);
		eax = g_eax;
		ignored_2 = g_edx;
		t1 = ebx;
		ebx = t1 - 1u;
		edi += 4u;
	} while (t1 != 1u);
	return eax;
}

/* The load_chunk callback of vcMusic: opens the music's own file again by the object's name and builds
   its DirectSound buffers from it: three buffers for the parts, each filled with the data read for it,
   and a streaming buffer with the two events its refills signal, and sets their volumes
   (MusicSetBufferVolumes). */
uint32_t vcMusic_LoadChunk(uint32_t handle, uint32_t object)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, buffer_bytes = 0, buffer_data = 0, bytes = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file = 0, format = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, object_2 = 0, object_3 = 0, size = 0, sound_buffer = 0, to = 0, volume = 0;
	uint32_t t1 = 0, t2 = 0;

	handle_2 = handle;
	object_2 = object;
	handle = handle_2;
	MusicStream = object_2;
	MusicHandle = handle_2;
	g_esp = g_esp - 0x118u;
	eax = x86_call(vcObjectGetName_entry, 0x00129C49u, 1, handle);
	arg1 = eax;
	format = FormatMusicChunkFile_VA;
	eax = x86_call(vcFormat_entry, 0x00129C54u, 2, format, arg1);
	name = eax;
	file = g_esp + 0x34u;
	ignored = x86_call(vcFileOpen_entry, 0x00129C5Fu, 2, file, name);
	bytes = 0xC0u;
	to = g_esp + 0x58u;
	file = g_esp + 0x34u;
	x86_call(vcFileReadIfOpen_entry, 0x00129C76u, 3, file, to, bytes);
	ignored = g_eax;
	ignored_2 = g_edx;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM16(g_esp + 0xAu) = 2u;
	MEM16(g_esp + 0x18u) = 2u;
	x86_rep_stos32(g_esp + 0x1Cu, 0u, 6u);
	MEM16(g_esp + 8u) = 0x69u;
	MEM32(g_esp + 0xCu) = 0xAC44u;
	MEM16(g_esp + 0x14u) = 0x48u;
	MEM32(g_esp + 0x10u) = 0xC1CCu;
	MEM16(g_esp + 0x16u) = 4u;
	MEM16(g_esp + 0x1Au) = 0x40u;
	MEM32(g_esp + 0x1Cu) = 0x18u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = g_esp + 8u;
	MEM32(g_esp + 0x20u) = 0x180u;
	MEM32(g_esp) = object_2 + 4u;
	ebp = g_esp + 0x5Cu;
	edi = object_2 + 0x40u;
	MEM32(g_esp + 4u) = 3u;
	do
	{
		esi = MEM32(ebp - 4u);
		edx = MEM32(ebp);
		ecx = MEM32(ebp + 4u);
		eax = MEM32(ebp + 8u);
		MEM32(edi + 4u) = esi;
		esi += edx;
		MEM32(edi + 8u) = esi;
		esi += ecx;
		MEM32(edi + 0xCu) = esi;
		esi += eax;
		MEM32(edi) = 0u;
		size = esi;
		MEM32(edi + 0x10u) = esi;
		g_edx = edx;
		x86_call(crt_malloc, 0x00129D3Au, 1, size);
		eax = g_eax;
		edx = g_edx;
		bytes = esi;
		to = eax;
		edx = g_esp + 0x34u;
		file = edx;
		MEM32(MEM32(g_esp) + 0xA4u) = eax;
		g_edx = edx;
		x86_call(vcFileReadIfOpen_entry, 0x00129D50u, 3, file, to, bytes);
		ignored = g_eax;
		edx = g_edx;
		arg1 = MEM32(g_esp);
		ecx = g_esp + 0x1Cu;
		arg0 = ecx;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(DirectSoundCreateBuffer, 0x00129D62u, 2, arg0, arg1);
		edx = g_edx;
		buffer_bytes = esi;
		esi = MEM32(g_esp);
		edx = MEM32(esi + 0xA4u);
		buffer_data = edx;
		sound_buffer = MEM32(esi);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x00129D76u, 3, sound_buffer, buffer_data, buffer_bytes);
		ignored = g_eax;
		ignored_3 = g_ecx;
		edx = g_edx;
		edi += 0x14u;
		ebp += 0x10u;
		t1 = MEM32(g_esp + 4u);
		MEM32(g_esp) = esi + 4u;
		MEM32(g_esp + 4u) = t1 - 1u;
	} while (t1 != 1u);
	object_3 = object_2;
	ecx = g_esp + 0x1Cu;
	arg0 = ecx;
	MEM32(g_esp + 0x20u) = 0x80u;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(DirectSoundCreateBuffer, 0x00129DA1u, 2, arg0, object_3);
	edx = g_edx;
	size = 0x1FFE0u;
	MEM32(object_2 + 0xB4u) = 0u;
	g_edx = edx;
	x86_call(crt_malloc, 0x00129DB3u, 1, size);
	eax = g_eax;
	edx = g_edx;
	edx = MEM32(object_2);
	buffer_bytes = 0x1FFE0u;
	buffer_data = eax;
	sound_buffer = edx;
	MEM32(object_2 + 0xB8u) = eax;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x00129DCAu, 3, sound_buffer, buffer_data, buffer_bytes);
	ignored = g_eax;
	ignored_3 = g_ecx;
	edx = g_edx;
	arg3 = 0u;
	arg2 = 0u;
	arg1 = 0u;
	arg0 = 0u;
	MEM32(object_2 + 0xBCu) = 1u;
	MEM32(object_2 + 0x88u) = 0xFFFFFFFFu;
	MEM32(object_2 + 0x80u) = 0u;
	MEM32(object_2 + 0x7Cu) = 0u;
	MEM32(object_2 + 0xE4u) = 0u;
	eax = x86_call(xapi_CreateEventA, 0x00129DF6u, 4, arg0, arg1, arg2, arg3);
	arg3 = 0u;
	arg2 = 0u;
	arg1 = 0u;
	arg0 = 0u;
	MEM32(object_2 + 0xE8u) = eax;
	eax = x86_call(xapi_CreateEventA, 0x00129E05u, 4, arg0, arg1, arg2, arg3);
	MEM32(object_2 + 0xDCu) = 0u;
	esi = g_esp + 0xA4u - object_2;
	edi = g_esp + 0xA8u - object_2;
	ebp = g_esp + 0xACu - object_2;
	MEM32(object_2 + 0xD8u) = eax;
	edx = object_2 + 0x98u;
	eax = object_2 + 0x14u;
	MEM32(g_esp) = g_esp + 0xB0u - object_2;
	MEM32(g_esp + 4u) = 3u;
	do
	{
		ebx = MEM32(edi + eax);
		MEM32(edx - 0xCu) = 0u;
		MEM32(eax - 4u) = 0u;
		ecx = MEM32(esi + eax);
		MEM32(eax) = ecx;
		ecx += ebx;
		ebx = MEM32(eax + ebp);
		MEM32(eax + 4u) = ecx;
		ecx += ebx;
		ebx = MEM32(MEM32(g_esp) + eax);
		MEM32(eax + 8u) = ecx;
		ebx += ecx;
		ecx = MEM32(g_esp + 4u);
		MEM32(edx) = ebx;
		edx += 4u;
		t2 = ecx;
		MEM32(g_esp + 4u) = t2 - 1u;
		eax += 0x10u;
	} while (t2 != 1u);
	volume = MusicBufferVolume_BITS;
	handle = MusicHandle;
	MusicSetBufferVolumes(handle, volume);
	edx = g_esp + 0x34u;
	file = edx;
	g_edx = edx;
	x86_call(vcFileClose_entry, 0x00129EA5u, 1, file);
	ignored = g_eax;
	edx = g_edx;
	eax = 1u;
	g_esp = g_esp + 0x118u;
	return eax;
}

/* The vcMusic class create: a zeroed record of 0xEC bytes. */
uint32_t vcMusic_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0xECu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013EC9Cu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcMusic class destroy: frees its music buffer (MusicBufferDestroy) and the record. */
uint32_t vcMusic_Destroy(uint32_t edx, uint32_t edi, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, object_2 = 0, ptr = 0;

	object_2 = object;
	object = object_2;
	edx = MusicBufferDestroy(edx, edi, object);
	ptr = object_2;
	g_edx = edx;
	x86_call(crt_free, 0x0013ECB6u, 1, ptr);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcMusic size in bytes: 0xEC, always. */
uint32_t vcMusic_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0xECu;
	return eax;
}

/* The vcMusic class load: reads nothing of its own, only the chunk of the object (vcObjectLoadChunk)
   that holds the music. Hands back 1. */
uint32_t vcMusic_Load(uint32_t handle, uint32_t file)
{
	uint32_t eax = 0, file_2 = 0, file_3 = 0, handle_2 = 0;

	file_2 = file;
	handle_2 = handle;
	file_3 = file_2;
	x86_call(vcObjectLoadChunk_entry, 0x0013ECDFu, 2, file_3, handle_2);
	eax = 1u;
	return eax;
}

/* Registers the vcMusic class (type 0x1B, file tag mus, room for 2 objects) with its callbacks and its
   chunk reader (vcMusic_LoadChunk). */
uint32_t vcMusic_Register(void)
{
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0;

	g_esp = g_esp - 0x5Cu;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	ecx = MEM32(VcMusicText_VA + 0x4u);
	MEM32(g_esp + 0x28u) = 1u;
	MEM32(g_esp + 0x30u) = 1u;
	eax = MEM32(VcMusicText_VA);
	MEM32(g_esp) = 0x1Bu;
	MEM32(g_esp + 0x3Cu) = 0x13FDD0u;
	MEM32(g_esp + 0x54u) = 0x13ECC0u;
	MEM32(g_esp + 0x34u) = 0x13EC90u;
	MEM32(g_esp + 0x4Cu) = 0x147480u;
	MEM32(g_esp + 0x38u) = 0x13ECA0u;
	MEM32(g_esp + 0x40u) = 0x13ECD0u;
	MEM32(g_esp + 0x50u) = 0x147480u;
	MEM32(g_esp + 4u) = eax;
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 0x24u) = 0x73756Du;
	eax = gcComponent_GetSize();
	edx = g_esp;
	capacity = 2u;
	desc = edx;
	MEM32(g_esp + 0x2Cu) = eax;
	MEM32(g_esp + 0x48u) = 0x129C20u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0013ED86u, 2, desc, capacity);
	edx = g_edx;
	g_esp = g_esp + 0x5Cu;
	DoNothing();
	return edx;
}

void MusicGetPartIndex_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t edi_out = g_edi;
	MusicGetPartIndex(g_ecx, &eax_out, &edx_out, &edi_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void MusicFileCancelAndClose_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	MusicFileCancelAndClose(ARG32(0), &eax_out, &edx_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void MusicBufferDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = MusicBufferDestroy(g_edx, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CircularBufferRead_entry(void)
{
	g_edx = CircularBufferRead(g_eax, g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SoundStreamBufferUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = SoundStreamBufferUpdate(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MusicPlayPart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MusicPlayPart(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void MusicPause_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MusicPause(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MusicResume_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MusicResume(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MusicRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t edi_out = g_edi;
	MusicRelease(ARG32(0), &eax_out, &edx_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void MusicSetBufferVolumes_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MusicSetBufferVolumes(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMusic_LoadChunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMusic_LoadChunk(ARG32(0), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMusic_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMusic_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMusic_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMusic_Destroy(g_edx, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMusic_GetSize_entry(void)
{
	g_eax = vcMusic_GetSize();
	g_esp += 4u;
}

void vcMusic_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMusic_Load(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMusic_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcMusic_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
