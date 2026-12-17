/**
 *    Name:        engine/vcStringManager.c
 *    Description: the engine's vcStringManager class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Opens a gap of arg1 bytes in a vcStringManager's pool where entry arg0's text starts: moves the rest
   up, clears the gap, adds the size to the offsets from that entry on and to the pool's used bytes. */
void ObjectStringTableOpenGap(uint32_t string_manager, uint32_t index, uint32_t byte_count)
{
	uint8_t count_low_byte = 0;
	uint32_t byte_count_2 = 0, eax = 0, ecx = 0, entry_offset = 0, gap_ptr = 0, i = 0;
	uint32_t byte_count_3 = 0;

	byte_count_3 = byte_count;
	i = index;
	byte_count_2 = byte_count;
	entry_offset = (i * 5u) << 2;
	eax = MEM32(entry_offset + vcStringManager_entries(string_manager) + 0x10u);
	ecx = vcStringManager_text(string_manager) + eax;
	x86_call(crt_memmove, 0x001118BEu, 3, ecx + byte_count_2, ecx, vcStringManager_text_size(string_manager) - eax - byte_count_2);
	ecx = byte_count_2;
	gap_ptr = MEM32(entry_offset + vcStringManager_entries(string_manager) + 0x10u) + vcStringManager_text(string_manager);
	count_low_byte = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(gap_ptr, 0u, ecx);
	x86_rep_stos8(gap_ptr + ecx * 4u, 0u, count_low_byte & 3u);
	if ((uint32_t)vcStringManager_entry_count(string_manager) <= i)
	{
		vcStringManager_text_used(string_manager) += byte_count_3;
		return;
	}
	do
	{
		eax = vcStringManager_entries(string_manager);
		ecx = MEM32(entry_offset + eax + 0x10u);
		eax = entry_offset + eax + 0x10u;
		if ((int32_t)ecx > -1)
			MEM32(eax) = ecx + byte_count_3;
		entry_offset += 0x14u;
		i++;
	} while (i < (uint32_t)vcStringManager_entry_count(string_manager));
	vcStringManager_text_used(string_manager) += byte_count_3;
}

/* The create callback of vcStringManager: allocates its 0x18 bytes and clears them (no text, no
   entries). */
uint32_t vcStringManager_Create(uint32_t edx)
{
	uint32_t vc_string_manager = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x00111939u, 2, 1u, 0x18u);
	vc_string_manager = g_eax;
	vcStringManager_text_size(vc_string_manager) = 0;
	vcStringManager_text(vc_string_manager) = 0u;
	vcStringManager_text_used(vc_string_manager) = 0;
	vcStringManager_entry_count(vc_string_manager) = 0;
	vcStringManager_entries(vc_string_manager) = 0u;
	vcStringManager_free_index(vc_string_manager) = 0;
	return vc_string_manager;
}

/* Grows a string manager's data buffer by edx bytes and its 0x14-byte entry array by arg0 entries,
   reallocating and copying with crt_calloc/crt_free and initializing new entries from the empty-string
   globals 0x1A8AD8/0x1A8ADA. */
void ObjectStringTableReserve(uint32_t extra_bytes, uint32_t string_manager, uint32_t entry_count)
{
	uint8_t copy_low_byte = 0, count_low_byte = 0;
	uint32_t added_entries = 0, block = 0, buffer_ptr = 0, buffer_ptr_2 = 0, dest_ptr = 0, ecx = 0, edx = 0, entries = 0, entries_2 = 0, entry_count_2 = 0, free_index = 0, i = 0, text = 0, text_size = 0;
	uint32_t saved_edx = 0, entry_count_3 = 0;

	entry_count_3 = entry_count;
	text_size = vcStringManager_text_size(string_manager) + extra_bytes;
	g_edx = extra_bytes;
	x86_call(crt_calloc, 0x00111960u, 2, text_size, 1u);
	block = g_eax;
	edx = block;
	ecx = text_size;
	count_low_byte = (uint8_t)ecx;
	ecx = ecx >> 2;
	dest_ptr = edx;
	x86_rep_stos32(dest_ptr, 0u, ecx);
	x86_rep_stos8(dest_ptr + ecx * 4u, 0u, count_low_byte & 3u);
	text = vcStringManager_text(string_manager);
	saved_edx = edx;
	if (text != 0u)
	{
		ecx = vcStringManager_text_size(string_manager);
		copy_low_byte = (uint8_t)ecx;
		ecx = ecx >> 2;
		dest_ptr = edx;
		x86_rep_movs32(dest_ptr, text, ecx);
		x86_rep_movs8(dest_ptr + ecx * 4u, text + ecx * 4u, copy_low_byte & 3u);
		g_edx = edx;
		x86_call(crt_free, 0x0011199Fu, 1, vcStringManager_text(string_manager));
		edx = saved_edx;
	}
	vcStringManager_text_size(string_manager) = text_size;
	added_entries = entry_count_3;
	vcStringManager_text(string_manager) = edx;
	if (added_entries != 0u)
	{
		edx = vcStringManager_entry_count(string_manager) + added_entries;
		g_edx = edx;
		x86_call(crt_calloc, 0x001119C4u, 2, edx, 0x14u);
		block = g_eax;
		edx = block;
		ecx = ((vcStringManager_entry_count(string_manager) + added_entries) * 5u) << 2;
		count_low_byte = (uint8_t)ecx;
		ecx = ecx >> 2;
		dest_ptr = edx;
		x86_rep_stos32(dest_ptr, 0u, ecx);
		x86_rep_stos8(dest_ptr + ecx * 4u, 0u, 0u);
		entries_2 = vcStringManager_entries(string_manager);
		saved_edx = edx;
		if (entries_2 != 0u)
		{
			ecx = (vcStringManager_entry_count(string_manager) * 5u) << 2;
			copy_low_byte = (uint8_t)ecx;
			ecx = ecx >> 2;
			dest_ptr = edx;
			x86_rep_movs32(dest_ptr, entries_2, ecx);
			x86_rep_movs8(dest_ptr + ecx * 4u, entries_2 + ecx * 4u, 0u);
		}
		i = vcStringManager_entry_count(string_manager);
		if (i < i + added_entries)
		{
			buffer_ptr_2 = edx + i * 5u * 4u;
			do
			{
				MEM32(buffer_ptr_2 + 0x10u) = 0xFFFFFFFFu;
				buffer_ptr = buffer_ptr_2;
				MEM16(buffer_ptr) = MEM16(StringTableEmptyEntryName_VA);
				MEM8(buffer_ptr + 2u) = MEM8(StringTableEmptyEntryName_VA + 0x2u);
				i++;
				buffer_ptr_2 += 0x14u;
			} while (i < vcStringManager_entry_count(string_manager) + added_entries);
		}
		entries = vcStringManager_entries(string_manager);
		if (entries != 0u)
		{
			g_edx = edx;
			x86_call(crt_free, 0x00111A5Eu, 1, entries);
			edx = saved_edx;
		}
		vcStringManager_entry_count(string_manager) += added_entries;
		vcStringManager_entries(string_manager) = edx;
	}
	entry_count_2 = vcStringManager_entry_count(string_manager);
	free_index = 0u;
	if (entry_count_2 == 0u)
	{
		vcStringManager_free_index(string_manager) = entry_count_2;
		return;
	}
	ecx = vcStringManager_entries(string_manager) + 0x10u;
	while (MEM32(ecx) != 0xFFFFFFFFu)
	{
		free_index++;
		ecx += 0x14u;
		if ((uint32_t)vcStringManager_entry_count(string_manager) <= free_index)
		{
			vcStringManager_free_index(string_manager) = entry_count_2;
			return;
		}
	}
	vcStringManager_free_index(string_manager) = free_index;
}

/* Initializes a string manager with ebx entries, allocating its data buffer and entry array with
   crt_calloc, freeing any old buffers with crt_free, and setting the entry count and current index to
   zero. */
void StringManagerInit(uint32_t edx, uint32_t entry_count, uint32_t vc_string_manager, uint32_t text_size)
{
	uint32_t block_ptr = 0, block_ptr_2 = 0, block_ptr_3 = 0, block_ptr_4 = 0, ecx = 0, edi = 0, edx_2 = 0, entries = 0, text = 0, text_size_2 = 0;
	uint32_t block_ptr_5 = 0;
	uint32_t t1 = 0;

	text_size_2 = text_size;
	g_edx = edx;
	x86_call(crt_calloc, 0x00111AAEu, 2, text_size_2, 1u);
	block_ptr_2 = g_eax;
	block_ptr_4 = block_ptr_2;
	ecx = text_size_2;
	edx_2 = ecx;
	ecx = ecx >> 2;
	block_ptr_5 = block_ptr_4;
	x86_rep_stos32(block_ptr_4, 0u, ecx);
	x86_rep_stos8(block_ptr_4 + ecx * 4u, 0u, edx_2 & 3u);
	text = vcStringManager_text(vc_string_manager);
	if (text != 0u)
	{
		g_edx = edx_2;
		x86_call(crt_free, 0x00111AD6u, 1, text);
		edx_2 = g_edx;
	}
	vcStringManager_text(vc_string_manager) = block_ptr_5;
	vcStringManager_text_size(vc_string_manager) = text_size_2;
	vcStringManager_text_used(vc_string_manager) = 4;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x00111AF1u, 2, entry_count, 0x14u);
	block_ptr_2 = g_eax;
	ecx = (entry_count * 5u) << 2;
	edx_2 = ecx;
	block_ptr = block_ptr_2;
	ecx = ecx >> 2;
	block_ptr_4 = block_ptr;
	x86_rep_stos32(block_ptr_4, 0u, ecx);
	x86_rep_stos8(block_ptr_4 + ecx * 4u, 0u, 0u);
	if (entry_count == 0u)
	{
		entries = vcStringManager_entries(vc_string_manager);
		if (entries != 0u)
		{
			g_edx = edx_2;
			x86_call(crt_free, 0x00111B4Fu, 1, entries);
		}
		vcStringManager_entries(vc_string_manager) = block_ptr;
		vcStringManager_entry_count(vc_string_manager) = entry_count;
		vcStringManager_free_index(vc_string_manager) = 0;
		return;
	}
	block_ptr_2 = block_ptr;
	edi = entry_count;
	do
	{
		MEM32(block_ptr_2 + 0x10u) = 0xFFFFFFFFu;
		edx_2 = (edx_2 & ~0xFFFFu) | MEM16(StringTableEmptyEntryName_VA);
		block_ptr_3 = block_ptr_2;
		MEM16(block_ptr_3) = edx_2;
		edx_2 = (edx_2 & ~0xFFu) | MEM8(StringTableEmptyEntryName_VA + 0x2u);
		t1 = edi;
		edi = t1 - 1u;
		MEM8(block_ptr_3 + 2u) = edx_2;
		block_ptr_2 += 0x14u;
	} while (t1 != 1u);
	entries = vcStringManager_entries(vc_string_manager);
	if (entries != 0u)
	{
		g_edx = edx_2;
		x86_call(crt_free, 0x00111B4Fu, 1, entries);
	}
	vcStringManager_entries(vc_string_manager) = block_ptr;
	vcStringManager_entry_count(vc_string_manager) = entry_count;
	vcStringManager_free_index(vc_string_manager) = 0;
}

/* The destroy callback of vcStringManager: frees its text (+4), its table of entries (+0xC) and the
   record. */
uint32_t vcStringManager_Destroy(uint32_t edx, uint32_t manager)
{
	uint32_t eax = 0, entries = 0, text = 0, vc_string_manager = 0;

	vc_string_manager = manager;
	text = vcStringManager_text(vc_string_manager);
	if (text != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00111B82u, 1, text);
		edx = g_edx;
	}
	entries = vcStringManager_entries(vc_string_manager);
	if (entries != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00111B92u, 1, entries);
		edx = g_edx;
	}
	g_edx = edx;
	x86_call(crt_free, 0x00111B9Bu, 1, vc_string_manager);
	eax = g_eax;
	return eax;
}

/* Hands back the size of a vcStringManager: its text's bytes (the first word) plus 0x14 bytes for each
   of its entries (count at +0x10), plus 0x18. */
uint32_t vcStringManager_GetSize(uint32_t manager)
{
	return vcStringManager_text_size(manager) + vcStringManager_entry_count(manager) * 5u * 4u + 0x18u;
}

/* Stores arg0 as the global string table pointer at 0x23D284. */
void StringTableSet(uint32_t table)
{
	CurrentStringManager = table;
}

/* The copy callback of vcStringManager: sizes the new table like the other (StringManagerInit, which
   frees what it had), then copies its text, its entries (0x14 bytes each, their names too) and its other
   words. */
uint32_t vcStringManager_Copy(uint32_t edx, uint32_t handle, uint32_t source)
{
	uint8_t byte_value = 0, count_low_byte = 0;
	uint32_t buffer_ptr = 0, dest_record = 0, ecx = 0, edi = 0, entries = 0, entry_offset = 0, i = 0, text = 0, text_2 = 0, text_size = 0, vc_string_manager = 0, vc_string_manager_2 = 0, vc_string_manager_handle = 0;
	uint32_t stack = 0;

	vc_string_manager_handle = handle;
	if (vc_string_manager_handle != vcObjectCacheHandle)
	{
		if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = vc_string_manager_handle;
			edx = vcClassByType(vc_string_manager_handle >> 16);
			vc_string_manager = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_string_manager;
			stack = vc_string_manager;
		}
		edi = stack;
	}
	else
	{
		edi = vcObjectCacheData;
		stack = edi;
	}
	buffer_ptr = MEM32(edi + 0xCu);
	if (buffer_ptr != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00111C3Au, 1, buffer_ptr);
		edx = g_edx;
	}
	buffer_ptr = MEM32(edi + 4u);
	if (buffer_ptr != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00111C4Au, 1, buffer_ptr);
	}
	vc_string_manager_2 = source;
	text_size = vcStringManager_text_size(vc_string_manager_2);
	StringManagerInit(text_size, vcStringManager_entry_count(vc_string_manager_2), edi, text_size);
	entries = vcStringManager_entries(vc_string_manager_2);
	edi = MEM32(edi + 0xCu);
	dest_record = stack;
	ecx = (vcStringManager_entry_count(vc_string_manager_2) * 5u) << 2;
	count_low_byte = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_movs32(edi, entries, ecx);
	x86_rep_movs8(edi + ecx * 4u, entries + ecx * 4u, 0u);
	ecx = vcStringManager_text_size(vc_string_manager_2);
	text_2 = vcStringManager_text(vc_string_manager_2);
	text = vcStringManager_text(dest_record);
	byte_value = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_movs32(text, text_2, ecx);
	x86_rep_movs8(text + ecx * 4u, text_2 + ecx * 4u, byte_value & 3u);
	vcStringManager_free_index(dest_record) = vcStringManager_free_index(vc_string_manager_2);
	vcStringManager_text_used(dest_record) = vcStringManager_text_used(vc_string_manager_2);
	i = 0u;
	if ((uint32_t)vcStringManager_entry_count(vc_string_manager_2) == 0u)
	{
		buffer_ptr = 0u;
		return buffer_ptr;
	}
	entry_offset = 0u;
	do
	{
		buffer_ptr = vcStringManager_entries(vc_string_manager_2) + entry_offset;
		ecx = vcStringManager_entries(dest_record) + entry_offset;
		do
		{
			byte_value = MEM8(buffer_ptr);
			buffer_ptr++;
			MEM8(ecx) = byte_value;
			ecx++;
		} while (byte_value != 0u);
		MEM32(vcStringManager_entries(dest_record) + entry_offset + 0x10u) = MEM32(vcStringManager_entries(vc_string_manager_2) + entry_offset + 0x10u);
		i++;
		entry_offset += 0x14u;
	} while (i < (uint32_t)vcStringManager_entry_count(vc_string_manager_2));
	buffer_ptr = 0u;
	return buffer_ptr;
}

/* A text of a vcStringManager by its number: its record's offset (each record 0x14 bytes, the name in 16
   and the offset) from where its texts start. 0 for a number past its count or a record without a text. */
void vcStringManagerGetText(uint32_t manager, uint32_t number, uint32_t *p_text, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t cached_handle = 0, eax = 0, ecx = 0, number_2 = 0, record = 0, text_2 = 0, vc_class = 0, vc_string_manager = 0, vc_string_manager_handle = 0;

	vc_string_manager_handle = manager;
	ecx = vcObjectCacheData;
	cached_handle = vcObjectCacheHandle;
	if (vc_string_manager_handle != cached_handle)
	{
		if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
		{
			record = 0u;
			if (vc_string_manager_handle != cached_handle)
			{
				if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
					*p_edx = 0u;
				else
				{
					vc_class = vcClassByType(vc_string_manager_handle >> 16);
					cached_handle = vc_string_manager_handle;
					vcObjectCacheHandle = cached_handle;
					ecx = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
					vcObjectCacheData = ecx;
					*p_edx = ecx;
				}
			}
			else
				*p_edx = ecx;
		}
		else
		{
			vc_class = vcClassByType(vc_string_manager_handle >> 16);
			cached_handle = vc_string_manager_handle;
			vcObjectCacheHandle = cached_handle;
			ecx = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ecx;
			record = ecx;
			*p_edx = ecx;
		}
	}
	else
	{
		record = ecx;
		if (vc_string_manager_handle != cached_handle)
		{
			if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
				*p_edx = 0u;
			else
			{
				vc_class = vcClassByType(vc_string_manager_handle >> 16);
				cached_handle = vc_string_manager_handle;
				vcObjectCacheHandle = cached_handle;
				ecx = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
				vcObjectCacheData = ecx;
				*p_edx = ecx;
			}
		}
		else
			*p_edx = ecx;
	}
	number_2 = number;
	if (MEM32(*p_edx + 0x10u) <= number_2)
	{
		eax = 0u;
		*p_text = eax;
		*p_ecx = ecx;
		return;
	}
	if (vc_string_manager_handle == cached_handle)
	{
		*p_edx = MEM32(ecx + 0xCu);
		eax = (number_2 * 5u) << 2;
		if ((int32_t)MEM32(*p_edx + eax + 0x10u) <= -1)
		{
			eax = 0u;
			*p_text = eax;
			*p_ecx = ecx;
			return;
		}
		text_2 = vcStringManager_text(record);
		eax = MEM32(vcStringManager_entries(record) + eax + 0x10u) + text_2;
		*p_text = eax;
		*p_ecx = text_2;
		return;
	}
	if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		*p_edx = MEM32(ecx + 0xCu);
		eax = (number_2 * 5u) << 2;
		if ((int32_t)MEM32(*p_edx + eax + 0x10u) <= -1)
		{
			eax = 0u;
			*p_text = eax;
			*p_ecx = ecx;
			return;
		}
		text_2 = vcStringManager_text(record);
		eax = MEM32(vcStringManager_entries(record) + eax + 0x10u) + text_2;
		*p_text = eax;
		*p_ecx = text_2;
		return;
	}
	vcObjectCacheHandle = vc_string_manager_handle;
	vc_string_manager = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_string_manager_handle >> 16)));
	vcObjectCacheData = vc_string_manager;
	ecx = vc_string_manager;
	*p_edx = MEM32(ecx + 0xCu);
	eax = (number_2 * 5u) << 2;
	if ((int32_t)MEM32(*p_edx + eax + 0x10u) <= -1)
	{
		eax = 0u;
		*p_text = eax;
		*p_ecx = ecx;
		return;
	}
	text_2 = vcStringManager_text(record);
	eax = MEM32(vcStringManager_entries(record) + eax + 0x10u) + text_2;
	*p_text = eax;
	*p_ecx = text_2;
}

/* Resolves an object handle with vcClassByType, adds a named string (arg1) and its text (arg2) to the
   object's embedded string table, growing it with ObjectStringTableReserve when needed, and calls
   vcObjectMarkChanged. */
void ObjectAddString(uint32_t object_handle, uint32_t name, uint32_t text, uint32_t *p_eax, uint32_t *p_edx)
{
	uint8_t character = 0, character_2 = 0;
	uint32_t byte_count = 0, eax = 0, ecx = 0, edi = 0, edx = 0, entry_count = 0, entry_count_2 = 0, free_index = 0, free_index_2 = 0, record = 0, text_2 = 0, text_bytes = 0, vc_class = 0, vc_string_manager_handle = 0;
	uint32_t free_index_3 = 0, name_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	name_2 = name;
	vc_string_manager_handle = object_handle;
	if (vc_string_manager_handle != vcObjectCacheHandle)
	{
		if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
			record = 0u;
		else
		{
			vc_class = vcClassByType(vc_string_manager_handle >> 16);
			vcObjectCacheHandle = vc_string_manager_handle;
			record = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = record;
		}
	}
	else
		record = vcObjectCacheData;
	text_2 = text;
	eax = text_2;
	edx = eax + 1u;
	do
	{
		character = MEM8(eax);
		eax++;
	} while (character != 0u);
	text_bytes = eax - edx + 4u;
	free_index = vcStringManager_free_index(record);
	free_index_3 = free_index;
	if ((uint32_t)vcStringManager_entry_count(record) <= free_index)
		ObjectStringTableReserve(0x324u, record, 0xAu);
	if ((uint32_t)vcStringManager_text_size(record) <= vcStringManager_text_used(record) + text_bytes)
	{
		entry_count_2 = vcStringManager_entry_count(record);
		eax = entry_count_2 - 1u;
		edx = vcStringManager_entries(record) + eax * 5u * 4u + 0x10u;
		while ((int32_t)MEM32(edx) <= -1)
		{
			eax--;
			edx -= 0x14u;
		}
		ObjectStringTableReserve((((entry_count_2 - eax) * 5u) << 4) + text_bytes + 4u, record, 0u);
		vc_string_manager_handle = object_handle_2;
	}
	free_index_2 = vcStringManager_free_index(record);
	eax = free_index_2 + 1u;
	if ((uint32_t)vcStringManager_entry_count(record) <= eax)
		eax = free_index_2;
	else
	{
		ecx = vcStringManager_entries(record) + eax * 5u * 4u + 0x10u;
		for (;;)
		{
			if ((int32_t)MEM32(ecx) > -1)
			{
				vc_string_manager_handle = object_handle_2;
				break;
			}
			eax++;
			ecx += 0x14u;
			if ((uint32_t)vcStringManager_entry_count(record) <= eax)
			{
				vc_string_manager_handle = object_handle_2;
				eax = free_index_2;
				break;
			}
		}
	}
	if (eax <= free_index_2)
	{
		MEM32(vcStringManager_entries(record) + free_index_2 * 5u * 4u + 0x10u) = vcStringManager_text_used(record);
		vcStringManager_text_used(record) += text_bytes;
	}
	else
	{
		byte_count = text_bytes;
		edi = MEM32(vcStringManager_entries(record) + eax * 5u * 4u + 0x10u);
		ObjectStringTableOpenGap(record, eax, byte_count);
		MEM32(vcStringManager_entries(record) + vcStringManager_free_index(record) * 5u * 4u + 0x10u) = edi;
		vc_string_manager_handle = object_handle_2;
	}
	edx = text_2;
	eax = MEM32(vcStringManager_entries(record) + vcStringManager_free_index(record) * 5u * 4u + 0x10u) + vcStringManager_text(record);
	do
	{
		character = MEM8(edx);
		edx++;
		MEM8(eax) = character;
		eax++;
	} while (character != 0u);
	ecx = name_2;
	edx = vcStringManager_entries(record) + vcStringManager_free_index(record) * 5u * 4u;
	do
	{
		character_2 = MEM8(ecx);
		ecx++;
		MEM8(edx) = character_2;
		edx++;
	} while (character_2 != 0u);
	entry_count = vcStringManager_entry_count(record);
	free_index = 0u;
	if (entry_count == 0u)
	{
		free_index = entry_count;
		vcStringManager_free_index(record) = free_index;
		vcObjectMarkChanged(vc_string_manager_handle);
		edx = g_edx;
		eax = free_index_3;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	ecx = vcStringManager_entries(record) + 0x10u;
	do
	{
		if (MEM32(ecx) == 0xFFFFFFFFu)
		{
			vcStringManager_free_index(record) = free_index;
			vcObjectMarkChanged(vc_string_manager_handle);
			edx = g_edx;
			eax = free_index_3;
			*p_eax = eax;
			*p_edx = edx;
			return;
		}
		free_index++;
		ecx += 0x14u;
	} while (free_index < (uint32_t)vcStringManager_entry_count(record));
	free_index = entry_count;
	vcStringManager_free_index(record) = free_index;
	vcObjectMarkChanged(vc_string_manager_handle);
	edx = g_edx;
	eax = free_index_3;
	*p_eax = eax;
	*p_edx = edx;
}

/* Passes the string number in arg0 and the string manager at 0x23D284 to vcStringManagerGetText and
   returns the text through the out-pointers. */
void vcStringManagerGetTextById(uint32_t text_number, uint32_t *p_text, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t number = 0;

	number = text_number;
	vcStringManagerGetText(CurrentStringManager, number, p_text, p_ecx, p_edx);
}

/* Fills the global buffer 0x23D274 with a random number string via crt_sprintf of vcRandomCosmetic
   modulo 100000, retrying with vcObjectCacheFindNamedEntryIndex until the name is unused, and returns
   the buffer. */
uint32_t vcGenerateUniqueRandomName(uint32_t search_handle)
{
	uint32_t entry_index = 0, name_number = 0, random_number = 0, searched_handle = 0;
	uint32_t search_handle_2 = 0;

	search_handle_2 = search_handle;
	random_number = vcRandomCosmetic();
	name_number = x86_urem64(0u, random_number, 0x186A0u);
	g_edx = name_number;
	x86_call(crt_sprintf, 0x0011216Fu, 3, RandomNameBuffer_VA, FormatUniqueRandomName_VA, name_number);
	searched_handle = search_handle_2;
	entry_index = vcObjectCacheFindNamedEntryIndex(searched_handle, RandomNameBuffer_VA);
	if (entry_index != 0xFFFFFFFFu)
	{
		do
		{
			random_number = vcRandomCosmetic();
			name_number = x86_urem64(0u, random_number, 0x186A0u);
			g_edx = name_number;
			x86_call(crt_sprintf, 0x001121A4u, 3, RandomNameBuffer_VA, FormatUniqueRandomName_VA, name_number);
			entry_index = vcObjectCacheFindNamedEntryIndex(searched_handle, RandomNameBuffer_VA);
		} while (entry_index != 0xFFFFFFFFu);
	}
	return RandomNameBuffer_VA;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint8_t gap_8[4];
	uint32_t handle;
	uint32_t file;
	uint32_t at_14[2];
	uint32_t unused_4;
	uint32_t unused_5;
	uint32_t unused_6;
} vcStringManager_Load_Locals;

/* The vcStringManager class load: a version 0 file holds the entries one by one, each with its 16-byte
   name and, when it has one, its text (ObjectAddString); a newer one holds the counts, the table of
   entries and the whole text in one block. Sizes the table first (StringManagerInit). Hands back 1. */
uint32_t vcStringManager_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t manager, uint32_t unused_4, uint32_t unused_5, uint32_t unused_6)
{
	vcStringManager_Load_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edx = 0, entry_count = 0, entry_count_3 = 0, entry_count_ptr = 0, file_2 = 0, file_3 = 0, frame = 0, ignored = 0, text_buffer = 0, total_entries = 0, vc_string_manager = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	local = (vcStringManager_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->at_14[0] = version;
	local->at_14[1] = manager;
	local->unused_4 = unused_4;
	local->unused_5 = unused_5;
	local->unused_6 = unused_6;
	if (local->at_14[0] != 0u)
	{
		vc_string_manager = local->at_14[1];
		file_2 = local->file;
		entry_count_ptr = vc_string_manager + 0x10u;
		vcFileReadU32(file_2, entry_count_ptr);
		vcFileReadU32(file_2, vc_string_manager);
		edx = g_edx;
		StringManagerInit(edx, MEM32(entry_count_ptr), vc_string_manager, vcStringManager_text_size(vc_string_manager));
		vcFileReadU32(file_2, vc_string_manager + 0x14u);
		vcFileReadU32(file_2, vc_string_manager + 8u);
		eax = MEM32(entry_count_ptr);
		ebx = 0u;
		local->at_14[1] = 0u;
		if (eax > 0u)
		{
			do
			{
				vcFileReadIfOpen(file_2, vcStringManager_entries(vc_string_manager) + ebx, 0x10u);
				vcFileReadU32(file_2, ebx + vcStringManager_entries(vc_string_manager) + 0x10u);
				total_entries = MEM32(entry_count_ptr);
				ebx += 0x14u;
				eax = local->at_14[1] + 1u;
				local->at_14[1] = eax;
			} while (eax < total_entries);
		}
		vcFileReadIfOpen(file_2, vcStringManager_text(vc_string_manager), vcStringManager_text_size(vc_string_manager));
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	file_3 = local->file;
	vcFileReadU32(file_3, frame);
	edx = g_edx;
	ebx = local->at_0;
	vc_string_manager = local->at_14[1];
	StringManagerInit(edx, ebx, vc_string_manager, ((ebx * 5u) << 4) + 8u);
	entry_count = vcStringManager_entry_count(vc_string_manager);
	ebx = 0u;
	local->at_14[1] = 0u;
	if (entry_count <= 0u)
	{
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	do
	{
		vcFileReadU32(file_3, frame + 4u);
		vcFileReadIfOpen(file_3, vcStringManager_entries(vc_string_manager) + ebx, 0x10u);
		if (local->at_4 != 0u)
		{
			vcFileReadU32(file_3, frame + 0x14u);
			edx = local->at_14[0];
			g_edx = edx;
			x86_call(crt_malloc, 0x00112249u, 1, edx);
			eax = g_eax;
			text_buffer = eax;
			vcFileReadIfOpen(file_3, text_buffer, local->at_14[0]);
			ObjectAddString(local->handle, vcStringManager_entries(vc_string_manager) + ebx, text_buffer, &ignored, &edx);
			g_edx = edx;
			x86_call(crt_free, 0x0011226Eu, 1, text_buffer);
		}
		entry_count_3 = vcStringManager_entry_count(vc_string_manager);
		ebx += 0x14u;
		eax = local->at_14[1] + 1u;
		local->at_14[1] = eax;
	} while (eax < entry_count_3);
	g_esp = g_esp + 0x28u;
	return 1u;
}

void ObjectStringTableOpenGap_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectStringTableOpenGap(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcStringManager_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcStringManager_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectStringTableReserve_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectStringTableReserve(g_edx, g_ebx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StringManagerInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StringManagerInit(g_edx, g_ebx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcStringManager_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcStringManager_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcStringManager_GetSize_entry(void)
{
	g_eax = vcStringManager_GetSize(ARG32(1));
	g_esp += 4u;
}

void StringTableSet_entry(void)
{
	StringTableSet(ARG32(0));
	g_esp += 4u;
}

void vcStringManager_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcStringManager_Copy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcStringManagerGetText_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	vcStringManagerGetText(ARG32(0), ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void ObjectAddString_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	ObjectAddString(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcStringManagerGetTextById_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	vcStringManagerGetTextById(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcGenerateUniqueRandomName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGenerateUniqueRandomName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcStringManager_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcStringManager_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
