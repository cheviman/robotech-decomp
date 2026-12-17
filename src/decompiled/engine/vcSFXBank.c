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
	uint32_t result = 0, sound_data = 0, vc_sfx_bank = 0;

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
	result = g_eax;
	return result;
}

/* The vcSFXBank class load: frees the sound data it had, reads the bank three sizes (+0x100, +0x108,
   +0x10C), the table of numbers the first gives and the sound data (+0x104, as many bytes as +0x10C
   says), then its chunk (vcObjectLoadChunk). */
uint32_t vcSFXBank_Load(uint32_t edx, uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, edx_2 = 0, file_2 = 0, sound_data = 0, sound_data_read_ptr = 0, sound_data_size_ptr = 0, table_count_ptr = 0, vc_sfx_bank = 0;
	uint32_t sound_data_read_ptr_2 = 0, handle_3 = 0;

	handle_3 = handle;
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
	sound_data_read_ptr_2 = sound_data_read_ptr;
	vcFileReadU32(file_2, sound_data_read_ptr);
	vcFileReadU32s(file_2, vc_sfx_bank, MEM32(table_count_ptr));
	edx_2 = g_edx;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013CDEFu, 2, MEM32(sound_data_size_ptr), 1u);
	sound_data = g_eax;
	bytes = MEM32(sound_data_read_ptr_2);
	vcSFXBank_sound_data(vc_sfx_bank) = sound_data;
	vcFileReadIfOpen(file_2, sound_data, bytes);
	vcObjectLoadChunk(file_2, handle_3);
	return 1u;
}

/* The vcSFXBank size in bytes: 0x110 plus the size of its sound data (+0x108). */
uint32_t vcSFXBank_GetSize(uint32_t object)
{
	uint32_t bank_size = 0;

	bank_size = vcDefault_ReturnZero();
	bank_size = bank_size + vcSFXBank_sound_data_size(object) + 0x110u;
	return bank_size;
}

/* Searches the string table at edi+0x104 (count at edi+0x100) for a case-insensitive match to arg0 using
   crt_stricmp and returns its index, or -1. */
uint32_t StringTableFindIndex(uint32_t bank, uint32_t name)
{
	uint32_t comparison = 0, name_2 = 0, table_index = 0, table_index_2 = 0;

	name_2 = name;
	table_index = 0u;
	table_index_2 = 0xFFFFFFFFu;
	if (vcSFXBank_table_count(bank) > 0)
	{
		do
		{
			if ((int32_t)table_index_2 >= 0)
				break;
			comparison = x86_call(crt_stricmp, 0x0013CE7Au, 2, name_2, vcSFXBank_table(bank)[(int32_t)table_index] + vcSFXBank_sound_data(bank));
			if (comparison == 0u)
				table_index_2 = table_index;
			table_index++;
		} while ((int32_t)table_index < vcSFXBank_table_count(bank));
	}
	return table_index_2;
}

/* Finds the string with StringTableFindIndex, otherwise appends its bytes to the table's data buffer
   (growing it with crt_calloc/crt_free) and stores its index in the count array, then marks the owning
   object changed with vcObjectMarkChanged. */
uint32_t StringTableAddString(uint32_t bank, uint32_t name, uint32_t bank_handle)
{
	uint8_t character = 0, copy_low_byte = 0;
	uint32_t copy_count = 0, eax = 0, edi = 0, edx = 0, growth_bytes = 0, result = 0, sound_data = 0, sound_data_2 = 0, sound_data_3 = 0, sound_data_size = 0, source_ptr = 0, table_count = 0;
	uint32_t table_count_2 = 0, saved_edi = 0, bank_handle_2 = 0, name_2 = 0;

	name_2 = name;
	bank_handle_2 = bank_handle;
	source_ptr = name;
	result = StringTableFindIndex(bank, source_ptr);
	if ((int32_t)result >= 0)
		return result;
	eax = source_ptr;
	edx = eax + 1u;
	do
	{
		character = MEM8(eax);
		eax++;
	} while (character != 0u);
	eax -= edx;
	edx = vcSFXBank_sound_data_read(bank);
	edi = eax + 1u;
	table_count = vcSFXBank_table_count(bank);
	vcSFXBank_table_count(bank) = table_count + 1u;
	vcSFXBank_table(bank)[(int32_t)table_count] = edx;
	table_count_2 = table_count;
	sound_data_size = vcSFXBank_sound_data_size(bank);
	saved_edi = edi;
	if ((int32_t)(vcSFXBank_sound_data_read(bank) + edi) <= (int32_t)sound_data_size)
	{
		copy_count = edi;
		edi = vcSFXBank_sound_data(bank) + vcSFXBank_sound_data_read(bank);
		copy_low_byte = (uint8_t)copy_count;
		copy_count = copy_count >> 2;
		x86_rep_movs32(edi, source_ptr, copy_count);
		x86_rep_movs8(edi + copy_count * 4u, source_ptr + copy_count * 4u, copy_low_byte & 3u);
		vcSFXBank_sound_data_read(bank) += saved_edi;
		vcObjectMarkChanged(bank_handle_2);
		result = table_count_2;
		return result;
	}
	sound_data = vcSFXBank_sound_data(bank);
	growth_bytes = (uint32_t)((int32_t)(edi + 0x7Fu) >> 7) << 7;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CF1Du, 2, sound_data_size + growth_bytes, 1u);
	sound_data_3 = g_eax;
	vcSFXBank_sound_data(bank) = sound_data_3;
	if (sound_data != 0u)
	{
		copy_count = vcSFXBank_sound_data_size(bank);
		edx = copy_count;
		copy_count = copy_count >> 2;
		sound_data_2 = sound_data_3;
		x86_rep_movs32(sound_data_2, sound_data, copy_count);
		x86_rep_movs8(sound_data_2 + copy_count * 4u, sound_data + copy_count * 4u, edx & 3u);
		g_edx = edx;
		x86_call(crt_free, 0x0013CF4Au, 1, sound_data);
		edi = saved_edi;
	}
	source_ptr = name_2;
	vcSFXBank_sound_data_size(bank) += growth_bytes;
	copy_count = edi;
	edi = vcSFXBank_sound_data(bank) + vcSFXBank_sound_data_read(bank);
	copy_low_byte = (uint8_t)copy_count;
	copy_count = copy_count >> 2;
	x86_rep_movs32(edi, source_ptr, copy_count);
	x86_rep_movs8(edi + copy_count * 4u, source_ptr + copy_count * 4u, copy_low_byte & 3u);
	vcSFXBank_sound_data_read(bank) += saved_edi;
	vcObjectMarkChanged(bank_handle_2);
	result = table_count_2;
	return result;
}

/* The vcSFXBank class create: a bank of 0x110 bytes with no sound data, whose string table starts with
   the names of 22 sounds the game always has (Transform13, BattloidLand1, Jetloop1M, Jetignite6,
   Gu11Long, Gu11Short1, Back and the screens cursor, cancel and info-box sounds), each added for the
   bank handle. */
uint32_t vcSFXBank_Create(uint32_t edx, uint32_t handle)
{
	uint32_t bank = 0, bank_handle = 0, new_bank = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CFBEu, 2, 1u, 0x110u);
	new_bank = g_eax;
	bank_handle = handle_2;
	bank = new_bank;
	MEM32(bank + 0x104u) = 0u;
	MEM32(bank + 0x100u) = 0u;
	MEM32(bank + 0x108u) = 0u;
	MEM32(bank + 0x10Cu) = 0u;
	StringTableAddString(bank, Transform13WavText_VA, bank_handle);
	StringTableAddString(bank, BattlePodCollapseSfxText_VA, bank_handle);
	StringTableAddString(bank, BattloidLand1WavText_VA, bank_handle);
	StringTableAddString(bank, Jetloop1MWavText_VA, bank_handle);
	StringTableAddString(bank, Jetignite6WavText_VA, bank_handle);
	StringTableAddString(bank, Gu11LongWavText_VA, bank_handle);
	StringTableAddString(bank, Gu11Short1WavText_VA, bank_handle);
	StringTableAddString(bank, Firemissile4SfxText_VA, bank_handle);
	StringTableAddString(bank, CameraSfxText_VA, bank_handle);
	StringTableAddString(bank, ClickSfxText_VA, bank_handle);
	StringTableAddString(bank, BackWavText_VA, bank_handle);
	StringTableAddString(bank, ConfirmSSfxText_VA, bank_handle);
	StringTableAddString(bank, ScreensCursorWavText_VA, bank_handle);
	StringTableAddString(bank, ScreensCancelBackSWavText_VA, bank_handle);
	StringTableAddString(bank, TextInfoBoxSWavText_VA, bank_handle);
	StringTableAddString(bank, Trans2GuardMSfxText_VA, bank_handle);
	StringTableAddString(bank, GuardThrustLoop1MSfxText_VA, bank_handle);
	StringTableAddString(bank, JetBoostLoopMSfxText_VA, bank_handle);
	StringTableAddString(bank, TargetAcquiredMWavText_VA, bank_handle);
	StringTableAddString(bank, TargetSwitchWavText_VA, bank_handle);
	StringTableAddString(bank, MissileReleaseWavText_VA, bank_handle);
	StringTableAddString(bank, HeavyMissileLaunchMSfxText_VA, bank_handle);
	new_bank = bank;
	return new_bank;
}

/* Resolves an object from its handle through vcClassByType and the object cache, takes its name with
   vcObjectGetName, and adds that name to the string table with StringTableAddString, returning its
   index. */
uint32_t StringTableAddObjectName(uint32_t bank_handle, uint32_t object_handle)
{
	uint32_t bank = 0, bank_handle_2 = 0, index = 0, object_name = 0, vc_class = 0;
	uint32_t bank_handle_4 = 0;

	bank_handle_2 = bank_handle;
	if (bank_handle_2 != vcObjectCacheHandle)
	{
		if (bank_handle_2 == 0u || (bank_handle_2 & ~0xFFFFFFu) != 0u)
			bank = 0u;
		else
		{
			vc_class = vcClassByType(bank_handle_2 >> 16);
			vcObjectCacheHandle = bank_handle_2;
			bank = MEM32((bank_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = bank;
		}
	}
	else
		bank = vcObjectCacheData;
	bank_handle_4 = bank_handle_2;
	object_name = vcObjectGetName(object_handle);
	index = StringTableAddString(bank, object_name, bank_handle_4);
	DoNothing();
	return index;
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
