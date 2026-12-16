/**
 *    Name:        engine/vcSFXBank.c
 *    Description: the engine's vcSFXBank class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcSFXBank class destroy: frees the bank sound data (+0x104) if it has some, then the bank. */
uint32_t vcSFXBank_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, sound_data = 0, vc_sfx_bank = 0;

	vc_sfx_bank = object;
	DoNothing();
	sound_data = vcSFXBank_sound_data(vc_sfx_bank);
	if (sound_data != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0013CD73u, 1, sound_data);
		edx = g_edx;
	}
	g_edx = edx;
	x86_call(crt_free, 0x0013CD7Cu, 1, vc_sfx_bank);
	eax = g_eax;
	return eax;
}

/* The vcSFXBank class load: frees the sound data it had, reads the bank three sizes (+0x100, +0x108,
   +0x10C), the table of numbers the first gives and the sound data (+0x104, as many bytes as +0x10C
   says), then its chunk (vcObjectLoadChunk). */
uint32_t vcSFXBank_Load(uint32_t edx, uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, edx_2 = 0, file_2 = 0, sound_data = 0, sound_data_read_ptr = 0, sound_data_size_ptr = 0, table_count_ptr = 0, vc_sfx_bank = 0;
	uint32_t saved_sound_data_read_ptr = 0, saved_handle = 0;

	saved_handle = handle;
	vc_sfx_bank = object;
	sound_data = vcSFXBank_sound_data(vc_sfx_bank);
	if (sound_data != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0013CDA8u, 1, sound_data);
	}
	file_2 = file;
	table_count_ptr = vc_sfx_bank + 0x100u;
	vcFileReadU32(file_2, table_count_ptr);
	sound_data_size_ptr = vc_sfx_bank + 0x108u;
	vcFileReadU32(file_2, sound_data_size_ptr);
	sound_data_read_ptr = vc_sfx_bank + 0x10Cu;
	saved_sound_data_read_ptr = sound_data_read_ptr;
	vcFileReadU32(file_2, sound_data_read_ptr);
	vcFileReadU32s(file_2, vc_sfx_bank, MEM32(table_count_ptr));
	edx_2 = g_edx;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013CDEFu, 2, MEM32(sound_data_size_ptr), 1u);
	eax = g_eax;
	bytes = MEM32(saved_sound_data_read_ptr);
	vcSFXBank_sound_data(vc_sfx_bank) = eax;
	vcFileReadIfOpen(file_2, eax, bytes);
	vcObjectLoadChunk(file_2, saved_handle);
	return 1u;
}

/* The vcSFXBank size in bytes: 0x110 plus the size of its sound data (+0x108). */
uint32_t vcSFXBank_GetSize(uint32_t object)
{
	uint32_t eax = 0;

	eax = vcDefault_ReturnZero();
	eax = eax + vcSFXBank_sound_data_size(object) + 0x110u;
	return eax;
}

/* Searches the string table at edi+0x104 (count at edi+0x100) for a case-insensitive match to arg0 using
   crt_stricmp and returns its index, or -1. */
uint32_t StringTableFindIndex(uint32_t edi, uint32_t name)
{
	uint32_t eax = 0, ebx = 0, i = 0, name_2 = 0;

	name_2 = name;
	i = 0u;
	ebx = 0xFFFFFFFFu;
	if ((int32_t)MEM32(edi + 0x100u) > 0)
	{
		do
		{
			if ((int32_t)ebx >= 0)
				break;
			eax = x86_call(crt_stricmp, 0x0013CE7Au, 2, name_2, MEM32(edi + i * 4u) + MEM32(edi + 0x104u));
			if (eax == 0u)
				ebx = i;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(edi + 0x100u));
	}
	return ebx;
}

/* Finds the string with StringTableFindIndex, otherwise appends its bytes to the table's data buffer
   (growing it with crt_calloc/crt_free) and stores its index in the count array, then marks the owning
   object changed with vcObjectMarkChanged. */
uint32_t StringTableAddString(uint32_t ebx, uint32_t name, uint32_t bank_handle)
{
	uint8_t ecx = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_eax = 0, saved_edi = 0, saved_bank_handle = 0, saved_name = 0;

	saved_name = name;
	saved_bank_handle = bank_handle;
	esi = name;
	eax = StringTableFindIndex(ebx, esi);
	if ((int32_t)eax >= 0)
		return eax;
	eax = esi;
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	eax -= edx;
	edx = MEM32(ebx + 0x10Cu);
	edi = eax + 1u;
	eax = MEM32(ebx + 0x100u);
	MEM32(ebx + 0x100u) = eax + 1u;
	MEM32(ebx + eax * 4u) = edx;
	saved_eax = eax;
	eax = MEM32(ebx + 0x108u);
	saved_edi = edi;
	if ((int32_t)(MEM32(ebx + 0x10Cu) + edi) <= (int32_t)eax)
	{
		ecx_2 = edi;
		edi = MEM32(ebx + 0x104u) + MEM32(ebx + 0x10Cu);
		edx_2 = (uint8_t)ecx_2;
		ecx_2 = ecx_2 >> 2;
		x86_rep_movs32(edi, esi, ecx_2);
		x86_rep_movs8(edi + ecx_2 * 4u, esi + ecx_2 * 4u, edx_2 & 3u);
		MEM32(ebx + 0x10Cu) = MEM32(ebx + 0x10Cu) + saved_edi;
		vcObjectMarkChanged(saved_bank_handle);
		eax = saved_eax;
		return eax;
	}
	esi = MEM32(ebx + 0x104u);
	ebp = (uint32_t)((int32_t)(edi + 0x7Fu) >> 7) << 7;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CF1Du, 2, eax + ebp, 1u);
	eax = g_eax;
	MEM32(ebx + 0x104u) = eax;
	if (esi != 0u)
	{
		ecx_2 = MEM32(ebx + 0x108u);
		edx = ecx_2;
		ecx_2 = ecx_2 >> 2;
		edi = eax;
		x86_rep_movs32(edi, esi, ecx_2);
		x86_rep_movs8(edi + ecx_2 * 4u, esi + ecx_2 * 4u, edx & 3u);
		g_edx = edx;
		x86_call(crt_free, 0x0013CF4Au, 1, esi);
		edi = saved_edi;
	}
	esi = saved_name;
	MEM32(ebx + 0x108u) = MEM32(ebx + 0x108u) + ebp;
	ecx_2 = edi;
	edi = MEM32(ebx + 0x104u) + MEM32(ebx + 0x10Cu);
	edx_2 = (uint8_t)ecx_2;
	ecx_2 = ecx_2 >> 2;
	x86_rep_movs32(edi, esi, ecx_2);
	x86_rep_movs8(edi + ecx_2 * 4u, esi + ecx_2 * 4u, edx_2 & 3u);
	MEM32(ebx + 0x10Cu) = MEM32(ebx + 0x10Cu) + saved_edi;
	vcObjectMarkChanged(saved_bank_handle);
	eax = saved_eax;
	return eax;
}

/* The vcSFXBank class create: a bank of 0x110 bytes with no sound data, whose string table starts with
   the names of 22 sounds the game always has (Transform13, BattloidLand1, Jetloop1M, Jetignite6,
   Gu11Long, Gu11Short1, Back and the screens cursor, cancel and info-box sounds), each added for the
   bank handle. */
uint32_t vcSFXBank_Create(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, ebx = 0, esi = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CFBEu, 2, 1u, 0x110u);
	eax = g_eax;
	esi = saved_handle;
	ebx = eax;
	MEM32(ebx + 0x104u) = 0u;
	MEM32(ebx + 0x100u) = 0u;
	MEM32(ebx + 0x108u) = 0u;
	MEM32(ebx + 0x10Cu) = 0u;
	StringTableAddString(ebx, Transform13WavText_VA, esi);
	StringTableAddString(ebx, BattlePodCollapseSfxText_VA, esi);
	StringTableAddString(ebx, BattloidLand1WavText_VA, esi);
	StringTableAddString(ebx, Jetloop1MWavText_VA, esi);
	StringTableAddString(ebx, Jetignite6WavText_VA, esi);
	StringTableAddString(ebx, Gu11LongWavText_VA, esi);
	StringTableAddString(ebx, Gu11Short1WavText_VA, esi);
	StringTableAddString(ebx, Firemissile4SfxText_VA, esi);
	StringTableAddString(ebx, CameraSfxText_VA, esi);
	StringTableAddString(ebx, ClickSfxText_VA, esi);
	StringTableAddString(ebx, BackWavText_VA, esi);
	StringTableAddString(ebx, ConfirmSSfxText_VA, esi);
	StringTableAddString(ebx, ScreensCursorWavText_VA, esi);
	StringTableAddString(ebx, ScreensCancelBackSWavText_VA, esi);
	StringTableAddString(ebx, TextInfoBoxSWavText_VA, esi);
	StringTableAddString(ebx, Trans2GuardMSfxText_VA, esi);
	StringTableAddString(ebx, GuardThrustLoop1MSfxText_VA, esi);
	StringTableAddString(ebx, JetBoostLoopMSfxText_VA, esi);
	StringTableAddString(ebx, TargetAcquiredMWavText_VA, esi);
	StringTableAddString(ebx, TargetSwitchWavText_VA, esi);
	StringTableAddString(ebx, MissileReleaseWavText_VA, esi);
	StringTableAddString(ebx, HeavyMissileLaunchMSfxText_VA, esi);
	return ebx;
}

/* Resolves an object from its handle through vcClassByType and the object cache, takes its name with
   vcObjectGetName, and adds that name to the string table with StringTableAddString, returning its
   index. */
uint32_t StringTableAddObjectName(uint32_t bank_handle, uint32_t object_handle)
{
	uint32_t bank_handle_2 = 0, eax = 0, ebx = 0, edx = 0;
	uint32_t saved_bank_handle = 0;

	bank_handle_2 = bank_handle;
	if (bank_handle_2 != vcObjectCacheHandle)
	{
		if (bank_handle_2 == 0u || (bank_handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			edx = vcClassByType(bank_handle_2 >> 16);
			vcObjectCacheHandle = bank_handle_2;
			ebx = MEM32((bank_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	saved_bank_handle = bank_handle_2;
	eax = vcObjectGetName(object_handle);
	eax = StringTableAddString(ebx, eax, saved_bank_handle);
	DoNothing();
	return eax;
}

void vcSFXBank_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSFXBank_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSFXBank_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSFXBank_Load(g_edx, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSFXBank_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSFXBank_GetSize(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableFindIndex_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableFindIndex(g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableAddString_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableAddString(g_ebx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSFXBank_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSFXBank_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringTableAddObjectName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StringTableAddObjectName(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
