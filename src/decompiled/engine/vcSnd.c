/**
 *    Name:        engine/vcSnd.c
 *    Description: the engine's vcSnd class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The load_chunk callback of vcSnd: reads the sound's wave: its 0x12-byte format into the record, the
   size of its data, then the data itself into a new buffer. The time at +4 is worked out from the
   format's byte rate and the size, plus 250. */
uint32_t vcSnd_LoadChunk(uint32_t file, uint32_t snd)
{
	uint32_t bytes = 0, data = 0, data_size_ptr = 0, edx = 0, file_2 = 0, format = 0, vc_snd = 0;

	file_2 = file;
	vc_snd = snd;
	format = vc_snd + 8u;
	vcFileReadIfOpen(file_2, format, 0x12u);
	data_size_ptr = format + 0x14u;
	vcFileReadU32(file_2, data_size_ptr);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_malloc, 0x0010CACAu, 1, MEM32(data_size_ptr));
	data = g_eax;
	bytes = MEM32(data_size_ptr);
	MEM32(format + 0x18u) = data;
	vcFileReadIfOpen(file_2, data, bytes);
	vcSnd_play_time_ms(vc_snd) = x86_udiv64(0u, WaveFormatEx_avg_bytes_per_sec(format) * 0x3E8u, MEM32(data_size_ptr)) + 0xFAu;
	data = 1u;
	return data;
}

/* Frees a vcSnd's data and clears its fields from +8 on. */
uint32_t vcSndFreeData(uint32_t edx, uint32_t snd)
{
	uint32_t vc_snd = 0;

	vc_snd = snd;
	g_edx = edx;
	x86_call(crt_free, 0x0010CB11u, 1, vcSnd_data(vc_snd));
	edx = g_edx;
	x86_rep_stos32(vc_snd + 8u, 0u, 7u);
	return edx;
}

/* The create callback of vcSnd: allocates its 0x24 bytes, zeroed. */
uint32_t vcSnd_Create(uint32_t edx)
{
	uint32_t vc_snd = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0010DFD9u, 2, 1u, 0x24u);
	vc_snd = g_eax;
	return vc_snd;
}

/* The destroy callback of vcSnd: frees its sound channel (vcSndFreeData) and the record. */
uint32_t vcSnd_Destroy(uint32_t edx, uint32_t snd)
{
	uint32_t eax = 0, snd_2 = 0;

	snd_2 = snd;
	edx = vcSndFreeData(edx, snd_2);
	g_edx = edx;
	x86_call(crt_free, 0x0010DFF6u, 1, snd_2);
	eax = g_eax;
	return eax;
}

/* Hands back the size of a vcSnd: 0x24 bytes. */
uint32_t vcSnd_GetSize(void)
{
	return 0x24u;
}

/* The load callback of vcSnd: reads the one word of its record (and, in files of version 0, a block of
   bytes before it), then its wave through the class's load_chunk callback (vcObjectLoadChunk). */
uint32_t vcSnd_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t snd)
{
	uint32_t file_2 = 0, frame = 0;
	uint32_t handle_3 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	handle_3 = handle;
	file_2 = file;
	if (version == 0u)
		vcFileReadBytes(file_2, frame, 0x40u);
	vcFileReadU32(file_2, snd);
	vcObjectLoadChunk(file_2, handle_3);
	g_esp = g_esp + 0x40u;
	return 1u;
}

/* The in_use callback of vcSnd: calls DoNothing and says no, so a vcSnd is never kept in the release
   queue. */
uint32_t vcSnd_InUse(void)
{
	DoNothing();
	return 0u;
}

void vcSnd_LoadChunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSnd_LoadChunk(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSndFreeData_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcSndFreeData(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSnd_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSnd_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSnd_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSnd_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSnd_GetSize_entry(void)
{
	g_eax = vcSnd_GetSize();
	g_esp += 4u;
}

void vcSnd_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSnd_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSnd_InUse_entry(void)
{
	g_eax = vcSnd_InUse();
	g_esp += 4u;
}
