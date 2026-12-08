/**
 *    Name:        engine/files.c
 *    Description: the engine's files: opening, reading and the paths of the game's media
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Calls vcFileCreate for the file named at 0x23D288 and returns 1 when the create succeeded, 0
   otherwise. */
uint32_t vcFileCreateSuccess(uint32_t name)
{
	uint32_t carry = 0;
	uint32_t eax = 0, file = 0, name_2 = 0;

	name_2 = name;
	file = vcPadRecordingFile_VA;
	eax = x86_call(vcFileCreate_entry, 0x001127FFu, 2, file, name_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Opens the file whose name it is handed with vcFileOpen on vcPadRecordingFile, requires its first word
   to be 1 and reads its second, the block's length; when that is not more than the word its last
   argument points at, reads the block into the buffer it is handed and stores the length there. Hands
   back 1, or 0 when any of that fails. Arguments: the file's name, the buffer, a pointer to the buffer's
   size (vcPadPlaybackOpen's input file). */
uint32_t vcFileReadCheckedBlock(uint32_t name, uint32_t buffer, uint32_t size)
{
	uint32_t bytes = 0, eax = 0, esi = 0, file = 0, ignored = 0, ignored_2 = 0, name_2 = 0, to = 0;
	uint32_t saved_size = 0, saved_buffer = 0;

	g_esp = g_esp - 8u;
	saved_buffer = buffer;
	saved_size = size;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp) = 0u;
	name_2 = name;
	file = vcPadRecordingFile_VA;
	eax = x86_call(vcFileOpen_entry, 0x0011283Cu, 2, file, name_2);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		return eax;
	}
	to = g_esp + 4u;
	file = vcPadRecordingFile_VA;
	x86_call(vcFileReadU32_entry, 0x00112852u, 2, file, to);
	ignored = g_edx;
	if (MEM32(g_esp + 4u) != 1u)
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		return eax;
	}
	to = g_esp;
	file = vcPadRecordingFile_VA;
	x86_call(vcFileReadU32_entry, 0x00112874u, 2, file, to);
	ignored = g_edx;
	esi = saved_size;
	eax = MEM32(g_esp);
	if (MEM32(esi) < eax)
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		return eax;
	}
	bytes = eax;
	to = saved_buffer;
	file = vcPadRecordingFile_VA;
	x86_call(vcFileReadIfOpen_entry, 0x0011289Cu, 3, file, to, bytes);
	ignored_2 = g_eax;
	ignored = g_edx;
	MEM32(esi) = MEM32(g_esp);
	eax = 1u;
	g_esp = g_esp + 8u;
	return eax;
}

void vcFileCreateSuccess_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcFileCreateSuccess(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcFileReadCheckedBlock_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcFileReadCheckedBlock(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
