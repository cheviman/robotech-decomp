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
void MusicGetPartIndex(uint32_t vc_music, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_edi)
{
	*p_edx = vcMusic_part_active(vc_music);
	*p_eax = 0u;
	if (*p_edx != 0u)
	{
		*p_eax = vcMusic_next_chunk(vc_music)[(int32_t)((uint32_t)vcMusic_current_part(vc_music))];
		return;
	}
	*p_edx = vcMusic_ring_offset(vc_music);
	vc_music = ((uint32_t)vcMusic_current_part(vc_music) << 4) + vc_music + 0x14u;
	do
	{
		if (*p_edx <= MEM32(vc_music))
			break;
		(*p_eax)++;
		vc_music += 4u;
	} while ((int32_t)*p_eax < 3);
}

typedef volatile struct
{
	uint32_t at_0;
} MusicFileCancelAndClose_Locals;

/* Cancels the object's pending I/O with xapi_CancelIo, waits for it with xapi_GetOverlappedResult and
   closes the handle at field 0xA4 with xapi_CloseHandle (or closes it directly when field 0xC4 is
   clear). */
void MusicFileCancelAndClose(uint32_t music, uint32_t *p_eax, uint32_t *p_edx)
{
	MusicFileCancelAndClose_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, overlapped = 0, vc_music = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (MusicFileCancelAndClose_Locals *)XBOX_PTR(frame);
	local->at_0 = music;
	vc_music = local->at_0;
	eax = vcMusic_stream_file(vc_music);
	if (eax == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 4u;
		*p_eax = eax;
		return;
	}
	if (vcMusic_loading(vc_music) == 0u)
	{
		x86_call(xapi_CloseHandle, 0x001293AFu, 1, vcMusic_stream_file(vc_music));
		eax = g_eax;
		*p_edx = g_edx;
		vcMusic_stream_file(vc_music) = 0xFFFFFFFFu;
		g_esp = g_esp + 4u;
		*p_eax = eax;
		return;
	}
	x86_call(xapi_CancelIo, 0x00129371u, 1, eax);
	overlapped = vc_music + 0xC8u;
	do
	{
		x86_call(xapi_GetOverlappedResult, 0x00129394u, 4, vcMusic_stream_file(vc_music), overlapped, frame, 0u);
		eax = g_eax;
	} while (eax == 0u);
	vcMusic_loading(vc_music) = 0u;
	x86_call(xapi_CloseHandle, 0x001293AFu, 1, vcMusic_stream_file(vc_music));
	eax = g_eax;
	*p_edx = g_edx;
	vcMusic_stream_file(vc_music) = 0xFFFFFFFFu;
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Stops and releases each of the object's DirectSound buffers with IDirectSoundBuffer_Stop,
   IDirectSoundBuffer_SetBufferData and IDirectSoundBuffer_Release, frees its crt_free allocations and
   closes its handles at 0xE8 and 0xD8 with xapi_CloseHandle. */
uint32_t MusicBufferDestroy(uint32_t edx, uint32_t object)
{
	uint32_t buffer_ptr = 0, edx_2 = 0, ignored = 0, parts_left = 0, read_buffer = 0;
	uint32_t t1 = 0;

	buffer_ptr = object;
	MusicFileCancelAndClose(buffer_ptr, &ignored, &edx);
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Stop, 0x001293D7u, 1, vcMusic_stream_buffer(buffer_ptr));
	edx = g_edx;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x001293E3u, 3, vcMusic_stream_buffer(buffer_ptr), 0u, 0u);
	edx_2 = vcMusic_stream_buffer(buffer_ptr);
	g_edx = edx_2;
	x86_call(IDirectSoundBuffer_Release, 0x001293EBu, 1, edx_2);
	edx_2 = g_edx;
	read_buffer = vcMusic_read_buffer(buffer_ptr);
	if (read_buffer != 0u)
	{
		g_edx = edx_2;
		x86_call(crt_free, 0x001293FBu, 1, read_buffer);
		edx_2 = g_edx;
	}
	g_edx = edx_2;
	x86_call(crt_free, 0x0012940Au, 1, vcMusic_stream_data(buffer_ptr));
	x86_call(xapi_CloseHandle, 0x00129419u, 1, MEM32(buffer_ptr + 0xE8u));
	x86_call(xapi_CloseHandle, 0x00129425u, 1, vcMusic_overlapped(buffer_ptr)[4]);
	edx_2 = g_edx;
	buffer_ptr += 4u;
	parts_left = 3u;
	do
	{
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_Stop, 0x00129438u, 1, MEM32(buffer_ptr));
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x00129444u, 3, MEM32(buffer_ptr), 0u, 0u);
		edx_2 = MEM32(buffer_ptr);
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_Release, 0x0012944Cu, 1, edx_2);
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(crt_free, 0x00129458u, 1, MEM32(buffer_ptr + 0xA4u));
		edx_2 = g_edx;
		buffer_ptr += 4u;
		t1 = parts_left;
		parts_left = t1 - 1u;
	} while (t1 != 1u);
	MusicStream = 0u;
	MusicHandle = 0u;
	return edx_2;
}

/* Copies edx bytes out of the ring buffer (arg1, eax bytes long) from the offset stored at *arg2 into
   arg0, in two pieces when the read passes the end of the ring, and stores the offset it ends at back in
   *arg2 (SoundStreamBufferUpdate reads the stream's data this way). */
uint32_t CircularBufferRead(uint32_t ring_size, uint32_t byte_count, uint32_t destination, uint32_t buffer, uint32_t offset)
{
	uint8_t copy_low_byte = 0;
	uint32_t buffer_2 = 0, copy_count = 0, destination_2 = 0, destination_rest = 0, offset_2 = 0, ring_bytes = 0, ring_offset = 0, source_ptr = 0;

	offset_2 = offset;
	ring_bytes = ring_size;
	ring_offset = MEM32(offset_2);
	source_ptr = buffer + ring_offset;
	destination_2 = destination;
	if ((int32_t)ring_bytes < (int32_t)(ring_offset + byte_count))
	{
		ring_bytes -= ring_offset;
		copy_count = ring_bytes;
		copy_low_byte = (uint8_t)copy_count;
		copy_count = copy_count >> 2;
		x86_rep_movs32(destination_2, source_ptr, copy_count);
		x86_rep_movs8(destination_2 + copy_count * 4u, source_ptr + copy_count * 4u, copy_low_byte & 3u);
		buffer_2 = buffer;
		byte_count -= ring_bytes;
		destination_rest = ring_bytes + destination;
		copy_count = byte_count;
		copy_low_byte = (uint8_t)copy_count;
		copy_count = copy_count >> 2;
		x86_rep_movs32(destination_rest, buffer_2, copy_count);
		x86_rep_movs8(destination_rest + copy_count * 4u, buffer_2 + copy_count * 4u, copy_low_byte & 3u);
		MEM32(offset_2) = byte_count;
		return byte_count;
	}
	copy_count = byte_count;
	copy_low_byte = (uint8_t)copy_count;
	copy_count = copy_count >> 2;
	x86_rep_movs32(destination_2, source_ptr, copy_count);
	x86_rep_movs8(destination_2 + copy_count * 4u, source_ptr + copy_count * 4u, copy_low_byte & 3u);
	ring_offset = MEM32(offset_2) + byte_count;
	byte_count = x86_srem64((uint32_t)((int32_t)ring_offset >> 31), ring_offset, ring_bytes);
	MEM32(offset_2) = byte_count;
	return byte_count;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
	uint32_t at_8;
	uint8_t gap_C[8];
	uint32_t at_14;
} SoundStreamBufferUpdate_Locals;

/* Services a streaming DirectSound buffer: gets its play position with
   IDirectSoundBuffer_GetCurrentPosition and status with IDirectSoundBuffer_GetStatus, refills it from
   the file read by xapi_ReadFile (opened via xapi_CreateFileA, tracked with xapi_GetOverlappedResult and
   xapi_CloseHandle, allocated with crt_malloc and freed with crt_free), then sets volume with
   IDirectSoundBuffer_SetVolume and plays it with IDirectSoundBuffer_Play. */
uint32_t SoundStreamBufferUpdate(uint32_t edx)
{
	SoundStreamBufferUpdate_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t current_part = 0, eax = 0, ebx = 0, edi = 0, edx_2 = 0, frame = 0, object_name = 0, read_buffer = 0, read_buffer_2 = 0, read_size = 0, ring_offset = 0, second_half_filled = 0, stream_file = 0, vc_music = 0, vc_music_2 = 0, vc_music_3 = 0, volume = 0, volume_2 = 0;
	uint32_t current_part_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (SoundStreamBufferUpdate_Locals *)XBOX_PTR(frame);
	vc_music = MusicStream;
	ebx = 0u;
	if (vc_music == 0u || vcMusic_playing(vc_music) == ebx || vcMusic_paused(vc_music) != ebx)
	{
		g_esp = g_esp + 0x18u;
		return edx;
	}
	current_part = vcMusic_current_part(vc_music);
	if (current_part != 0xFFFFFFFFu)
	{
		x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x00129548u, 3, vcMusic_part_buffers(vc_music)[(int32_t)current_part], frame + 0xCu, frame);
		vc_music = MusicStream;
	}
	x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x00129560u, 3, vcMusic_stream_buffer(vc_music), frame + 0x10u, frame);
	vc_music = MusicStream;
	if (vcMusic_part_active(vc_music) == ebx)
	{
		x86_call(IDirectSoundBuffer_GetCurrentPosition, 0x00129795u, 3, vcMusic_stream_buffer(vc_music), frame + 8u, ebx);
		eax = g_eax;
		edx = 0xFFF0u;
		carry = local->at_8 < 0xFFF0u;
		vc_music_3 = MusicStream;
		t1 = eax - eax - carry;
		local->at_14 = 0u - t1;
		second_half_filled = vcMusic_second_half_filled(vc_music_3);
		if (0u == t1)
		{
			if (second_half_filled != ebx)
			{
				edx = CircularBufferRead(vcMusic_part_sizes(vc_music_3)[(int32_t)((uint32_t)vcMusic_current_part(vc_music_3))], edx, vcMusic_stream_data(vc_music_3), vcMusic_read_buffer(vc_music_3), vc_music_3 + 0xC0u);
				vcMusic_second_half_filled(vc_music_3) = ebx;
			}
			g_esp = g_esp + 0x18u;
			return edx;
		}
		if (second_half_filled != ebx)
		{
			g_esp = g_esp + 0x18u;
			return edx;
		}
		edx = CircularBufferRead(vcMusic_part_sizes(vc_music_3)[(int32_t)((uint32_t)vcMusic_current_part(vc_music_3))], edx, vcMusic_stream_data(vc_music_3) + edx, vcMusic_read_buffer(vc_music_3), vc_music_3 + 0xC0u);
		vcMusic_second_half_filled(vc_music_3) = 1u;
		g_esp = g_esp + 0x18u;
		return edx;
	}
	x86_call(IDirectSoundBuffer_GetStatus, 0x00129586u, 2, vcMusic_part_buffers(vc_music)[(int32_t)((uint32_t)vcMusic_current_part(vc_music))], frame + 4u);
	vc_music = MusicStream;
	edx = vcMusic_fade_volume(vc_music);
	volume = vcMusic_volume(vc_music);
	if ((int32_t)volume <= (int32_t)edx)
	{
		if (vcMusic_loading(vc_music) == ebx)
		{
			if (local->at_4 != ebx)
			{
				g_esp = g_esp + 0x18u;
				return edx;
			}
			x86_call(IDirectSoundBuffer_SetVolume, 0x00129763u, 2, vcMusic_stream_buffer(vc_music), volume);
			edx_2 = vcMusic_stream_buffer(MusicStream);
			g_edx = edx_2;
			x86_call(IDirectSoundBuffer_Play, 0x00129775u, 4, edx_2, ebx, ebx, 1u);
			edx_2 = g_edx;
			vcMusic_part_active(MusicStream) = ebx;
			g_esp = g_esp + 0x18u;
			return edx_2;
		}
		if (vcMusic_read_done(vc_music) != ebx)
		{
			current_part = vcMusic_current_part(vc_music);
			ring_offset = vcMusic_part_buffers(vc_music)[(int32_t)((vcMusic_next_chunk(vc_music)[(int32_t)current_part] + current_part * 4u + 4u) - 1)];
			vcMusic_ring_offset(vc_music) = ring_offset;
			x86_rep_movs32(vcMusic_stream_data(vc_music), vcMusic_read_buffer(vc_music) + ring_offset, 0x7FF8u);
			vcMusic_second_half_filled(vc_music) = 1u;
			vcMusic_ring_offset(vc_music) += 0x1FFE0u;
			vcMusic_loading(vc_music) = ebx;
			x86_call(xapi_CloseHandle, 0x00129734u, 1, vcMusic_stream_file(vc_music));
			edx_2 = g_edx;
			vc_music = MusicStream;
			vcMusic_stream_file(vc_music) = 0xFFFFFFFFu;
			vcMusic_read_done(vc_music) = ebx;
			g_esp = g_esp + 0x18u;
			return edx_2;
		}
		edx = vc_music + 0xC8u;
		g_edx = edx;
		x86_call(xapi_GetOverlappedResult, 0x001296D2u, 4, vcMusic_stream_file(vc_music), edx, frame + 8u, ebx);
		eax = g_eax;
		edx = g_edx;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x18u;
			return edx;
		}
		vc_music = MusicStream;
		current_part = vcMusic_current_part(vc_music);
		ring_offset = vcMusic_part_buffers(vc_music)[(int32_t)((vcMusic_next_chunk(vc_music)[(int32_t)current_part] + current_part * 4u + 4u) - 1)];
		vcMusic_ring_offset(vc_music) = ring_offset;
		x86_rep_movs32(vcMusic_stream_data(vc_music), vcMusic_read_buffer(vc_music) + ring_offset, 0x7FF8u);
		vcMusic_second_half_filled(vc_music) = 1u;
		vcMusic_ring_offset(vc_music) += 0x1FFE0u;
		vcMusic_loading(vc_music) = ebx;
		x86_call(xapi_CloseHandle, 0x00129734u, 1, vcMusic_stream_file(vc_music));
		edx_2 = g_edx;
		vc_music = MusicStream;
		vcMusic_stream_file(vc_music) = 0xFFFFFFFFu;
		vcMusic_read_done(vc_music) = ebx;
		g_esp = g_esp + 0x18u;
		return edx_2;
	}
	if ((int32_t)edx >= -0x2710)
	{
		volume_2 = edx;
		edx_2 = vcMusic_stream_buffer(vc_music);
		g_edx = edx_2;
		x86_call(IDirectSoundBuffer_SetVolume, 0x00129687u, 2, edx_2, volume_2);
		edx_2 = g_edx;
		vc_music = MusicStream;
		vcMusic_fade_volume(vc_music) -= 0xA6u;
		g_esp = g_esp + 0x18u;
		return edx_2;
	}
	vcMusic_fade_volume(vc_music) = volume;
	read_buffer_2 = vcMusic_read_buffer(vc_music);
	if (read_buffer_2 != ebx)
	{
		g_edx = edx;
		x86_call(crt_free, 0x001295C1u, 1, read_buffer_2);
		edx = g_edx;
		vc_music = MusicStream;
	}
	vcMusic_overlapped(vc_music)[2] = ebx;
	vcMusic_overlapped(vc_music)[3] = ebx;
	read_size = (vcMusic_part_sizes(vc_music)[(int32_t)((uint32_t)vcMusic_current_part(vc_music))] + 0x7FFu) & ~0x7FFu;
	g_edx = edx;
	x86_call(crt_malloc, 0x001295F4u, 1, read_size);
	read_buffer = g_eax;
	vc_music_2 = MusicStream;
	edi = 1u;
	vcMusic_read_buffer(vc_music_2) = read_buffer;
	current_part_2 = vcMusic_current_part(vc_music_2);
	object_name = vcObjectGetName(MusicHandle);
	eax = x86_call(vcFormat_entry, 0x00129637u, 3, FormatSoundStreamFile_VA, object_name, current_part_2);
	x86_call(xapi_CreateFileA, 0x00129640u, 6, eax, 0x80000000u, 1u, ebx, 3u, 0x60000080u);
	stream_file = g_eax;
	vc_music_2 = MusicStream;
	vcMusic_stream_file(vc_music_2) = stream_file;
	x86_call(xapi_ReadFile, 0x00129662u, 5, stream_file, vcMusic_read_buffer(vc_music_2), read_size, ebx, vc_music_2 + 0xC8u);
	eax = g_eax;
	edx_2 = g_edx;
	t2 = eax;
	vc_music = MusicStream;
	if (t2 != 0u)
		vcMusic_read_done(vc_music) = edi;
	vcMusic_loading(vc_music) = edi;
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
	uint32_t current_part = 0, eax = 0, ecx = 0, new_part = 0, part_chunk_bound_index = 0, stopped_part = 0, vc_music = 0, vc_music_2 = 0, vc_music_handle = 0;
	uint32_t t1 = 0;

	vc_music_handle = handle;
	if (vc_music_handle != vcObjectCacheHandle)
	{
		if (vc_music_handle == 0u || (vc_music_handle & ~0xFFFFFFu) != 0u)
			vc_music_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_music_handle;
			edx = vcClassByType(vc_music_handle >> 16);
			vc_music = MEM32((vc_music_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_music;
			vc_music_2 = vc_music;
		}
	}
	else
		vc_music_2 = vcObjectCacheData;
	eax = vcMusic_loading(vc_music_2);
	ecx = 0u;
	if (eax != 0u)
	{
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	current_part = vcMusic_current_part(vc_music_2);
	new_part = part;
	if (current_part != new_part)
	{
		if ((int32_t)current_part >= 0)
		{
			MusicGetPartIndex(vc_music_2, &eax, &edx, &new_part);
			t1 = (eax + 1u) & 0x80000003u;
			eax = t1;
			if ((int32_t)t1 < 0)
				eax = ((eax - 1u) | 0xFFFFFFFCu) + 1u;
			vcMusic_next_chunk(vc_music_2)[(int32_t)current_part] = eax;
		}
		ecx = 1u;
	}
	eax = vcMusic_playing(vc_music_2);
	if (eax != 0u && ecx == 0u)
	{
		vcMusic_playing(vc_music_2) = 1u;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	if (vcMusic_part_active(vc_music_2) == 0u)
	{
		carry = eax != 0u;
		eax = 0u - eax;
		vcMusic_fade_volume(vc_music_2) = ((eax - eax - carry) & 0x2674u) - 0x271Au;
	}
	else
	{
		stopped_part = vcMusic_current_part(vc_music_2);
		g_edx = stopped_part;
		x86_call(IDirectSoundBuffer_Stop, 0x001298F7u, 1, vcMusic_part_buffers(vc_music_2)[(int32_t)stopped_part]);
		vcMusic_fade_volume(vc_music_2) = -0x271A;
	}
	vcMusic_current_part(vc_music_2) = new_part;
	part_chunk_bound_index = vcMusic_next_chunk(vc_music_2)[(int32_t)new_part] + new_part * 5u;
	ecx = vcMusic_part_chunk_bounds(vc_music_2)[(int32_t)part_chunk_bound_index];
	x86_call(IDirectSoundBuffer_SetPlayRegion, 0x00129940u, 3, vcMusic_part_buffers(vc_music_2)[(int32_t)new_part], ecx, vcMusic_part_chunk_bounds(vc_music_2)[(int32_t)(part_chunk_bound_index + 1)] - ecx);
	edx = vcMusic_part_buffers(vc_music_2)[(int32_t)new_part];
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Play, 0x00129950u, 4, edx, 0u, 0u, 2u);
	edx = g_edx;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_Stop, 0x00129958u, 1, vcMusic_stream_buffer(vc_music_2));
	eax = g_eax;
	edx = g_edx;
	vcMusic_part_active(vc_music_2) = 1u;
	vcMusic_playing(vc_music_2) = 1u;
	*p_eax = eax;
	*p_edx = edx;
}

/* Pauses the music object: when the flag at +0x7C is set and it is not already paused (+0x84 == 0) it
   calls IDirectSoundBuffer_Stop on the current part's buffer and on buffer 0, then sets +0x84. */
uint32_t MusicPause(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, vc_music = 0, vc_music_2 = 0, vc_music_handle = 0;

	vc_music_handle = handle;
	if (vc_music_handle != vcObjectCacheHandle)
	{
		if (vc_music_handle == 0u || (vc_music_handle & ~0xFFFFFFu) != 0u)
			vc_music_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_music_handle;
			edx = vcClassByType(vc_music_handle >> 16);
			vc_music = MEM32((vc_music_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_music;
			vc_music_2 = vc_music;
		}
	}
	else
		vc_music_2 = vcObjectCacheData;
	eax = vcMusic_playing(vc_music_2);
	if (eax != 0u)
	{
		eax = vcMusic_paused(vc_music_2);
		if (eax == 0u)
		{
			if (vcMusic_part_active(vc_music_2) != 0u)
			{
				edx = vcMusic_current_part(vc_music_2);
				g_edx = edx;
				x86_call(IDirectSoundBuffer_Stop, 0x001299E5u, 1, vcMusic_part_buffers(vc_music_2)[(int32_t)edx]);
				edx = g_edx;
			}
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x001299EDu, 1, vcMusic_stream_buffer(vc_music_2));
			eax = g_eax;
			vcMusic_paused(vc_music_2) = 1u;
		}
	}
	return eax;
}

/* Resumes the music object: when +0x7C and +0x84 are set it calls IDirectSoundBuffer_Play on buffer 0 or
   on the current part's buffer depending on the flag at +0x80, and clears +0x84. */
uint32_t MusicResume(uint32_t handle)
{
	uint32_t eax = 0, vc_music = 0, vc_music_2 = 0, vc_music_handle = 0;

	vc_music_handle = handle;
	if (vc_music_handle != vcObjectCacheHandle)
	{
		if (vc_music_handle == 0u || (vc_music_handle & ~0xFFFFFFu) != 0u)
			vc_music_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_music_handle;
			vc_music = MEM32((vc_music_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_music_handle >> 16)));
			vcObjectCacheData = vc_music;
			vc_music_2 = vc_music;
		}
	}
	else
		vc_music_2 = vcObjectCacheData;
	eax = vcMusic_playing(vc_music_2);
	if (eax == 0u)
		return eax;
	eax = vcMusic_paused(vc_music_2);
	if (eax == 0u)
		return eax;
	if (vcMusic_part_active(vc_music_2) == 0u)
	{
		x86_call(IDirectSoundBuffer_Play, 0x00129A95u, 4, vcMusic_stream_buffer(vc_music_2), 0u, 0u, 1u);
		eax = g_eax;
		vcMusic_paused(vc_music_2) = 0u;
		return eax;
	}
	x86_call(IDirectSoundBuffer_Play, 0x00129A7Bu, 4, vcMusic_part_buffers(vc_music_2)[(int32_t)((uint32_t)vcMusic_current_part(vc_music_2))], 0u, 0u, 0u);
	eax = g_eax;
	vcMusic_paused(vc_music_2) = 0u;
	return eax;
}

/* Releases the music object: stops the part and main buffers with IDirectSoundBuffer_Stop, closes the
   stream with MusicFileCancelAndClose, and resets the state fields +0x7C, +0x80, +0x84, +0x88 and +0xBC. */
void MusicRelease(uint32_t handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t vc_music = 0, vc_music_2 = 0, vc_music_handle = 0;

	vc_music_handle = handle;
	if (vc_music_handle != vcObjectCacheHandle)
	{
		if (vc_music_handle == 0u || (vc_music_handle & ~0xFFFFFFu) != 0u)
			vc_music_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_music_handle;
			edx = vcClassByType(vc_music_handle >> 16);
			vc_music = MEM32((vc_music_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_music;
			vc_music_2 = vc_music;
		}
	}
	else
		vc_music_2 = vcObjectCacheData;
	if (vcMusic_playing(vc_music_2) != 0u && vcMusic_paused(vc_music_2) == 0u)
	{
		if (vcMusic_part_active(vc_music_2) != 0u)
		{
			edx = vcMusic_current_part(vc_music_2);
			g_edx = edx;
			x86_call(IDirectSoundBuffer_Stop, 0x00129B25u, 1, vcMusic_part_buffers(vc_music_2)[(int32_t)edx]);
			edx = g_edx;
		}
		g_edx = edx;
		x86_call(IDirectSoundBuffer_Stop, 0x00129B2Du, 1, vcMusic_stream_buffer(vc_music_2));
		edx = g_edx;
	}
	MusicFileCancelAndClose(vc_music_2, p_eax, &edx);
	vcMusic_second_half_filled(vc_music_2) = 1u;
	vcMusic_current_part(vc_music_2) = -1;
	vcMusic_part_active(vc_music_2) = 0u;
	vcMusic_paused(vc_music_2) = 0u;
	vcMusic_playing(vc_music_2) = 0u;
	*p_edx = edx;
}

/* Converts arg1 to a DirectSound volume, stores it at +0xE0 and calls IDirectSoundBuffer_SetVolume on
   buffer 0 and on the three part buffers. */
uint32_t MusicSetBufferVolumes(uint32_t handle, uint32_t volume)
{
	uint32_t buffer_ptr = 0, buffers_left = 0, ds_volume = 0, eax = 0, stream_buffer = 0, vc_music = 0, vc_music_handle = 0, volume_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	vc_music_handle = handle;
	if (vc_music_handle != vcObjectCacheHandle)
	{
		if (vc_music_handle == 0u || (vc_music_handle & ~0xFFFFFFu) != 0u)
			buffer_ptr = 0u;
		else
		{
			vcObjectCacheHandle = vc_music_handle;
			vc_music = MEM32((vc_music_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_music_handle >> 16)));
			vcObjectCacheData = vc_music;
			buffer_ptr = vc_music;
		}
	}
	else
		buffer_ptr = vcObjectCacheData;
	f0 = x87_round(1.0 - x87_float(volume));
	volume_2 = volume;
	ds_volume = 0xFFFFD8F0u - x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(f0 * f0) * f0)) * -1e+04));
	stream_buffer = vcMusic_stream_buffer(buffer_ptr);
	MusicBufferVolume_BITS = volume_2;
	x86_call(IDirectSoundBuffer_SetVolume, 0x00129BF9u, 2, stream_buffer, ds_volume);
	vcMusic_volume(buffer_ptr) = ds_volume;
	buffers_left = 3u;
	buffer_ptr += 4u;
	do
	{
		x86_call(IDirectSoundBuffer_SetVolume, 0x00129C10u, 2, MEM32(buffer_ptr), ds_volume);
		eax = g_eax;
		t1 = buffers_left;
		buffers_left = t1 - 1u;
		buffer_ptr += 4u;
	} while (t1 != 1u);
	return eax;
}

/* The load_chunk callback of vcMusic: opens the music's own file again by the object's name and builds
   its DirectSound buffers from it: three buffers for the parts, each filled with the data read for it,
   and a streaming buffer with the two events its refills signal, and sets their volumes
   (MusicSetBufferVolumes). */
uint32_t vcMusic_LoadChunk(uint32_t handle, uint32_t music)
{
	uint32_t buffer_bytes = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, object_name = 0, stream_data = 0, vc_music = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x118u;
	frame = g_esp;
	handle_2 = handle;
	vc_music = music;
	MusicStream = vc_music;
	MusicHandle = handle_2;
	object_name = vcObjectGetName(handle_2);
	eax = x86_call(vcFormat_entry, 0x00129C54u, 2, FormatMusicChunkFile_VA, object_name);
	vcFileOpen(frame + 0x34u, eax);
	vcFileReadIfOpen(frame + 0x34u, frame + 0x58u, 0xC0u);
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x18u) = 0u;
	MEM16(frame + 0xAu) = 2u;
	MEM16(frame + 0x18u) = 2u;
	x86_rep_stos32(frame + 0x1Cu, 0u, 6u);
	MEM16(frame + 8u) = 0x69u;
	MEM32(frame + 0xCu) = 0xAC44u;
	MEM16(frame + 0x14u) = 0x48u;
	MEM32(frame + 0x10u) = 0xC1CCu;
	MEM16(frame + 0x16u) = 4u;
	MEM16(frame + 0x1Au) = 0x40u;
	MEM32(frame + 0x1Cu) = 0x18u;
	MEM32(frame + 0x24u) = 0u;
	MEM32(frame + 0x28u) = frame + 8u;
	MEM32(frame + 0x20u) = 0x180u;
	MEM32(frame) = vc_music + 4u;
	ebp = frame + 0x5Cu;
	edi = vc_music + 0x40u;
	MEM32(frame + 4u) = 3u;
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
		MEM32(edi + 0x10u) = esi;
		g_edx = edx;
		x86_call(crt_malloc, 0x00129D3Au, 1, esi);
		eax = g_eax;
		edx = frame + 0x34u;
		MEM32(MEM32(frame) + 0xA4u) = eax;
		vcFileReadIfOpen(edx, eax, esi);
		ecx = frame + 0x1Cu;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(DirectSoundCreateBuffer, 0x00129D62u, 2, ecx, MEM32(frame));
		buffer_bytes = esi;
		esi = MEM32(frame);
		edx = MEM32(esi + 0xA4u);
		g_edx = edx;
		x86_call(IDirectSoundBuffer_SetBufferData, 0x00129D76u, 3, MEM32(esi), edx, buffer_bytes);
		edx = g_edx;
		edi += 0x14u;
		ebp += 0x10u;
		t1 = MEM32(frame + 4u);
		MEM32(frame) = esi + 4u;
		MEM32(frame + 4u) = t1 - 1u;
	} while (t1 != 1u);
	ecx = frame + 0x1Cu;
	MEM32(frame + 0x20u) = 0x80u;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(DirectSoundCreateBuffer, 0x00129DA1u, 2, ecx, vc_music);
	edx = g_edx;
	vcMusic_read_buffer(vc_music) = 0u;
	g_edx = edx;
	x86_call(crt_malloc, 0x00129DB3u, 1, 0x1FFE0u);
	stream_data = g_eax;
	edx = vcMusic_stream_buffer(vc_music);
	vcMusic_stream_data(vc_music) = stream_data;
	g_edx = edx;
	x86_call(IDirectSoundBuffer_SetBufferData, 0x00129DCAu, 3, edx, stream_data, 0x1FFE0u);
	vcMusic_second_half_filled(vc_music) = 1u;
	vcMusic_current_part(vc_music) = -1;
	vcMusic_part_active(vc_music) = 0u;
	vcMusic_playing(vc_music) = 0u;
	vcMusic_fade_volume(vc_music) = 0;
	eax = x86_call(xapi_CreateEventA, 0x00129DF6u, 4, 0u, 0u, 0u, 0u);
	MEM32(vc_music + 0xE8u) = eax;
	eax = x86_call(xapi_CreateEventA, 0x00129E05u, 4, 0u, 0u, 0u, 0u);
	vcMusic_read_done(vc_music) = 0u;
	esi = frame + 0xA4u - vc_music;
	edi = frame + 0xA8u - vc_music;
	ebp = frame + 0xACu - vc_music;
	vcMusic_overlapped(vc_music)[4] = eax;
	edx = vc_music + 0x98u;
	eax = vc_music + 0x14u;
	MEM32(frame) = frame + 0xB0u - vc_music;
	MEM32(frame + 4u) = 3u;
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
		ebx = MEM32(MEM32(frame) + eax);
		MEM32(eax + 8u) = ecx;
		ebx += ecx;
		ecx = MEM32(frame + 4u);
		MEM32(edx) = ebx;
		edx += 4u;
		t2 = ecx;
		MEM32(frame + 4u) = t2 - 1u;
		eax += 0x10u;
	} while (t2 != 1u);
	MusicSetBufferVolumes(MusicHandle, MusicBufferVolume_BITS);
	edx = frame + 0x34u;
	vcFileClose(edx);
	g_esp = g_esp + 0x118u;
	return 1u;
}

/* The vcMusic class create: a zeroed record of 0xEC bytes. */
uint32_t vcMusic_Create(uint32_t edx)
{
	uint32_t record = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013EC9Cu, 2, 1u, 0xECu);
	record = g_eax;
	return record;
}

/* The vcMusic class destroy: frees its music buffer (MusicBufferDestroy) and the record. */
uint32_t vcMusic_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, object_2 = 0;

	object_2 = object;
	edx = MusicBufferDestroy(edx, object_2);
	g_edx = edx;
	x86_call(crt_free, 0x0013ECB6u, 1, object_2);
	eax = g_eax;
	return eax;
}

/* The vcMusic size in bytes: 0xEC, always. */
uint32_t vcMusic_GetSize(void)
{
	return 0xECu;
}

/* The vcMusic class load: reads nothing of its own, only the chunk of the object (vcObjectLoadChunk)
   that holds the music. Hands back 1. */
uint32_t vcMusic_Load(uint32_t handle, uint32_t file)
{
	uint32_t file_2 = 0, handle_2 = 0;

	file_2 = file;
	handle_2 = handle;
	vcObjectLoadChunk(file_2, handle_2);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t name_low;
	uint32_t name_high;
	uint8_t gap_C[24];
	uint32_t at_24[2];
	uint32_t size;
	uint32_t at_30[5];
	uint8_t gap_44[4];
	uint32_t at_48[4];
} vcMusic_Register_Locals;

/* Registers the vcMusic class (type 0x1B, file tag mus, room for 2 objects) with its callbacks and its
   chunk reader (vcMusic_LoadChunk). */
uint32_t vcMusic_Register(void)
{
	vcMusic_Register_Locals *local = NULL;
	uint32_t frame = 0, name_high = 0, name_low = 0, name_ptr = 0, size = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (vcMusic_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_high = MEM32(VcMusicText_VA + 0x4u);
	local->at_24[1] = 1u;
	local->at_30[0] = 1u;
	name_low = MEM32(VcMusicText_VA);
	local->at_0 = 0x1Bu;
	local->at_30[3] = vcDefault_ReturnArg3_VA;
	local->at_48[3] = vcMusic_GetSize_VA;
	local->at_30[1] = vcMusic_Create_VA;
	local->at_48[1] = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcMusic_Destroy_VA;
	local->at_30[4] = vcMusic_Load_VA;
	local->at_48[2] = vcDefault_ReturnZero_VA;
	local->name_low = name_low;
	local->name_high = name_high;
	local->at_24[0] = 0x73756Du;
	size = gcComponent_GetSize();
	name_ptr = frame;
	local->size = size;
	local->at_48[0] = vcMusic_LoadChunk_VA;
	vcRegisterClass(name_ptr, 2u);
	g_esp = g_esp + 0x5Cu;
	DoNothing();
	return name_ptr;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MusicFileCancelAndClose(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void MusicBufferDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = MusicBufferDestroy(g_edx, ARG32(1));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MusicRelease(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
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
	g_eax = vcMusic_Destroy(g_edx, ARG32(1));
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
