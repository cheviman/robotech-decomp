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
	uint32_t bytes = 0, eax = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, size = 0, snd_2 = 0, to = 0;

	file_2 = file;
	snd_2 = snd;
	bytes = 0x12u;
	esi = snd_2 + 8u;
	to = esi;
	file_3 = file_2;
	x86_call(vcFileReadIfOpen_entry, 0x0010CAB8u, 3, file_3, to, bytes);
	ignored = g_eax;
	ignored_2 = g_edx;
	edi = esi + 0x14u;
	to = edi;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0010CAC2u, 2, file_3, to);
	edx = g_edx;
	size = MEM32(edi);
	g_edx = edx;
	x86_call(crt_malloc, 0x0010CACAu, 1, size);
	eax = g_eax;
	edx = g_edx;
	bytes = MEM32(edi);
	to = eax;
	file_3 = file_2;
	MEM32(esi + 0x18u) = eax;
	x86_call(vcFileReadIfOpen_entry, 0x0010CAD7u, 3, file_3, to, bytes);
	ignored = g_eax;
	ignored_2 = g_edx;
	MEM32(snd_2 + 4u) = x86_udiv64(0u, MEM32(esi + 8u) * 0x3E8u, MEM32(edi)) + 0xFAu;
	eax = 1u;
	return eax;
}

/* Frees a vcSnd's data and clears its fields from +8 on. */
uint32_t vcSndFreeData(uint32_t edx, uint32_t snd)
{
	uint32_t data = 0, ignored = 0, ignored_2 = 0, vc_snd = 0;

	vc_snd = snd;
	data = vcSnd_data(vc_snd);
	g_edx = edx;
	x86_call(crt_free, 0x0010CB11u, 1, data);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	x86_rep_stos32(vc_snd + 8u, 0u, 7u);
	return edx;
}

/* The create callback of vcSnd: allocates its 0x24 bytes, zeroed. */
uint32_t vcSnd_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x24u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0010DFD9u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The destroy callback of vcSnd: frees its sound channel (vcSndFreeData) and the record. */
uint32_t vcSnd_Destroy(uint32_t edx, uint32_t snd)
{
	uint32_t eax = 0, ignored = 0, ptr = 0, snd_2 = 0;

	snd_2 = snd;
	snd = snd_2;
	edx = vcSndFreeData(edx, snd);
	ptr = snd_2;
	g_edx = edx;
	x86_call(crt_free, 0x0010DFF6u, 1, ptr);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* Hands back the size of a vcSnd: 0x24 bytes. */
uint32_t vcSnd_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x24u;
	return eax;
}

/* The load callback of vcSnd: reads the one word of its record (and, in files of version 0, a block of
   bytes before it), then its wave through the class's load_chunk callback (vcObjectLoadChunk). */
uint32_t vcSnd_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t snd)
{
	uint32_t bytes = 0, eax = 0, file_2 = 0, file_3 = 0, handle_2 = 0, ignored = 0, to = 0, vc_snd = 0;
	uint32_t saved_snd = 0, saved_handle = 0;

	g_esp = g_esp - 0x40u;
	saved_handle = handle;
	saved_snd = snd;
	file_2 = file;
	if (version == 0u)
	{
		bytes = 0x40u;
		to = g_esp;
		file_3 = file_2;
		x86_call(vcFileReadBytes_entry, 0x0010E02Eu, 3, file_3, to, bytes);
	}
	vc_snd = saved_snd;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0010E03Cu, 2, file_3, vc_snd);
	ignored = g_edx;
	handle_2 = saved_handle;
	file_3 = file_2;
	x86_call(vcObjectLoadChunk_entry, 0x0010E047u, 2, file_3, handle_2);
	eax = 1u;
	g_esp = g_esp + 0x40u;
	return eax;
}

/* The in_use callback of vcSnd: calls DoNothing and says no, so a vcSnd is never kept in the release
   queue. */
uint32_t vcSnd_InUse(void)
{
	uint32_t eax = 0;

	DoNothing();
	eax = 0u;
	return eax;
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
