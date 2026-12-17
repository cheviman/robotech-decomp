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
	uint32_t created = 0, name_2 = 0;

	name_2 = name;
	created = vcFileCreate(vcPadRecordingFile_VA, name_2);
	carry = created != 0u;
	created = 0u - created;
	created = 0u - (created - created - carry);
	return created;
}

typedef volatile struct
{
	uint32_t length;
	uint32_t first_word;
} vcFileReadCheckedBlock_Locals;

/* Opens the file whose name it is handed with vcFileOpen on vcPadRecordingFile, requires its first word
   to be 1 and reads its second, the block's length; when that is not more than the word its last
   argument points at, reads the block into the buffer it is handed and stores the length there. Hands
   back 1, or 0 when any of that fails. Arguments: the file's name, the buffer, a pointer to the buffer's
   size (vcPadPlaybackOpen's input file). */
uint32_t vcFileReadCheckedBlock(uint32_t name, uint32_t buffer, uint32_t size)
{
	vcFileReadCheckedBlock_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, name_2 = 0, size_2 = 0;
	uint32_t buffer_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (vcFileReadCheckedBlock_Locals *)XBOX_PTR(frame);
	buffer_2 = buffer;
	local->first_word = 0u;
	local->length = 0u;
	name_2 = name;
	eax = vcFileOpen(vcPadRecordingFile_VA, name_2);
	if (eax == 0u)
	{
		g_esp = g_esp + 8u;
		return 0u;
	}
	vcFileReadU32(vcPadRecordingFile_VA, frame + 4u);
	if (local->first_word != 1u)
	{
		g_esp = g_esp + 8u;
		return 0u;
	}
	vcFileReadU32(vcPadRecordingFile_VA, frame);
	size_2 = size;
	eax = local->length;
	if (MEM32(size_2) < eax)
	{
		g_esp = g_esp + 8u;
		return 0u;
	}
	vcFileReadIfOpen(vcPadRecordingFile_VA, buffer_2, eax);
	MEM32(size_2) = local->length;
	g_esp = g_esp + 8u;
	return 1u;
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
