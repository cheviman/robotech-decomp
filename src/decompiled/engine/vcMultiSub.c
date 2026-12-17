/**
 *    Name:        engine/vcMultiSub.c
 *    Description: the engine's vcMultiSub class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcMultiSub class create: a zeroed record of 0x3018 bytes. */
uint32_t vcMultiSub_Create(uint32_t edx)
{
	uint32_t vc_multi_sub = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013F4FCu, 2, 1u, 0x3018u);
	vc_multi_sub = g_eax;
	return vc_multi_sub;
}

/* The vcMultiSub class destroy: lets go of each entry object and of the objects in its list, frees the
   two arrays (+0x10, +0x14) and the record. */
uint32_t vcMultiSub_Destroy(uint32_t object)
{
	uint32_t edx = 0, element_ptr = 0, entry = 0, freed = 0, i = 0, j = 0, vc_multi_sub = 0;

	vc_multi_sub = object;
	i = 0u;
	entry = vcMultiSub_object_entries(vc_multi_sub);
	if (vcMultiSub_object_count(vc_multi_sub) > 0)
	{
		do
		{
			vcObjectRelease(MEM32(entry));
			j = 0u;
			if ((int32_t)MEM32(entry + 8u) > 0)
			{
				element_ptr = entry + 0xCu;
				do
				{
					vcObjectRelease(MEM32(element_ptr));
					j++;
					element_ptr += 4u;
				} while ((int32_t)j < (int32_t)MEM32(entry + 8u));
				vc_multi_sub = object;
			}
			i++;
			entry += 0x2Cu;
		} while ((int32_t)i < vcMultiSub_object_count(vc_multi_sub));
	}
	edx = vcMultiSub_raw_entries(vc_multi_sub);
	g_edx = edx;
	x86_call(crt_free, 0x0013F55Fu, 1, edx);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013F568u, 1, vcMultiSub_object_entries(vc_multi_sub));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013F56Eu, 1, vc_multi_sub);
	freed = g_eax;
	return freed;
}

/* The vcMultiSub class collect: collects each entry object and the objects in its list, and hands back
   the changed bits with theirs. */
uint32_t vcMultiSub_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, element_ptr = 0, entry = 0, i = 0, next_entry = 0, result = 0, vc_multi_sub = 0;
	uint32_t stack = 0, object_2 = 0;

	object_2 = object;
	vc_multi_sub = object;
	entry = vcMultiSub_object_entries(vc_multi_sub);
	stack = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) <= 0)
		return changed;
	changed_bits = changed;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(entry), list);
		changed_bits |= changed_2;
		i = 0u;
		if ((int32_t)MEM32(entry + 8u) > 0)
		{
			element_ptr = entry + 0xCu;
			do
			{
				changed_2 = vcObjectCollectChanged(MEM32(element_ptr), list);
				changed_bits |= changed_2;
				i++;
				element_ptr += 4u;
			} while ((int32_t)i < (int32_t)MEM32(entry + 8u));
			vc_multi_sub = object_2;
		}
		next_entry = stack + 1u;
		entry += 0x2Cu;
		stack = next_entry;
	} while ((int32_t)next_entry < vcMultiSub_object_count(vc_multi_sub));
	result = changed_bits;
	return result;
}

/* The vcMultiSub size in bytes: 0x3018 and what its two arrays take, plus the sizes of every entry
   objects when asked with the children. */
uint32_t vcMultiSub_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t ecx = 0, element_ptr = 0, entry = 0, entry_offset = 0, i = 0, next_entry = 0, object_count = 0, object_handle = 0, result = 0, size = 0, total_size = 0, vc_multi_sub = 0;
	uint32_t stack = 0, stack_8 = 0, object_2 = 0;

	object_2 = object;
	vc_multi_sub = object;
	object_count = vcMultiSub_object_count(vc_multi_sub);
	ecx = 0u;
	total_size = (((uint32_t)vcMultiSub_raw_count(vc_multi_sub) << 5) + object_count) * 4u + 0x3018u;
	if (with_children != 0u)
	{
		stack = ecx;
		if ((int32_t)object_count <= (int32_t)ecx)
		{
			result = total_size;
			return result;
		}
		stack_8 = ecx;
		do
		{
			entry = vcMultiSub_object_entries(vc_multi_sub);
			entry_offset = stack_8;
			object_handle = MEM32(entry + entry_offset);
			entry += entry_offset;
			size = vcObjectGetSize(object_handle, with_children);
			total_size += size;
			i = 0u;
			if ((int32_t)MEM32(entry + 8u) > 0)
			{
				element_ptr = entry + 0xCu;
				do
				{
					size = vcObjectGetSize(MEM32(element_ptr), with_children);
					total_size += size;
					element_ptr += 4u;
					i++;
				} while ((int32_t)i < (int32_t)MEM32(entry + 8u));
				vc_multi_sub = object_2;
			}
			next_entry = stack + 1u;
			stack = next_entry;
			stack_8 = stack_8 + 0x2Cu;
		} while ((int32_t)next_entry < vcMultiSub_object_count(vc_multi_sub));
	}
	result = total_size;
	return result;
}

/* The vcMultiSub class reload: skips its raw entries (0x80 bytes each, and 16 more), then reloads each
   entry object and the objects in its list, skipping 8 bytes after each entry. Hands back 1. */
uint32_t vcMultiSub_Reload(uint32_t file, uint32_t object)
{
	uint32_t eax = 0, element_ptr = 0, file_2 = 0, i = 0, list_count_ptr = 0, next_entry = 0, vc_multi_sub = 0;
	uint32_t stack = 0, stack_8 = 0;

	vc_multi_sub = object;
	file_2 = file;
	vcFileSkip(file_2, ((uint32_t)vcMultiSub_raw_count(vc_multi_sub) << 7) + 0x10u);
	list_count_ptr = vcMultiSub_object_entries(vc_multi_sub);
	eax = 0u;
	stack = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) <= 0)
		return 1u;
	list_count_ptr += 8u;
	stack_8 = eax;
	do
	{
		vcObjectReload(file_2, MEM32(vcMultiSub_object_entries(vc_multi_sub) + stack_8));
		vcFileSkip(file_2, 8u);
		i = 0u;
		if ((int32_t)MEM32(list_count_ptr) > 0)
		{
			element_ptr = list_count_ptr + 4u;
			do
			{
				vcObjectReload(file_2, MEM32(element_ptr));
				element_ptr += 4u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(list_count_ptr));
			vc_multi_sub = object;
		}
		list_count_ptr += 0x2Cu;
		next_entry = stack + 1u;
		stack = next_entry;
		stack_8 = stack_8 + 0x2Cu;
	} while ((int32_t)next_entry < vcMultiSub_object_count(vc_multi_sub));
	return 1u;
}

/* Frees the array at field 0x14 of the vcMultiSub and, when arg1 is positive, callocates arg1 0x80-byte
   entries, records arg1 in field 0 and copies arg2 into them. */
uint32_t vcMultiSubSetRawArray(uint32_t handle, uint32_t count, uint32_t entries)
{
	uint8_t byte_count = 0;
	uint32_t copy_length = 0, count_3 = 0, entries_2 = 0, old_entries = 0, raw_entries = 0, raw_entries_2 = 0, vc_multi_sub = 0, vc_multi_sub_2 = 0, vc_multi_sub_handle = 0;

	vc_multi_sub_handle = handle;
	if (vc_multi_sub_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_handle == 0u || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_handle;
			vc_multi_sub = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_handle >> 16)));
			vcObjectCacheData = vc_multi_sub;
			vc_multi_sub_2 = vc_multi_sub;
		}
	}
	else
		vc_multi_sub_2 = vcObjectCacheData;
	old_entries = vcMultiSub_raw_entries(vc_multi_sub_2);
	g_edx = old_entries;
	x86_call(crt_free, 0x0013F7C4u, 1, old_entries);
	old_entries = g_edx;
	count_3 = count;
	vcMultiSub_raw_entries(vc_multi_sub_2) = 0u;
	vcMultiSub_raw_count(vc_multi_sub_2) = 0;
	if ((int32_t)count_3 > 0)
	{
		g_edx = old_entries;
		x86_call(crt_calloc, 0x0013F7E7u, 2, count_3, 0x80u);
		raw_entries = g_eax;
		old_entries = g_edx;
		vcMultiSub_raw_entries(vc_multi_sub_2) = raw_entries;
		vcMultiSub_raw_count(vc_multi_sub_2) = count_3;
		entries_2 = entries;
		if (entries_2 != 0u)
		{
			copy_length = count_3 << 7;
			raw_entries_2 = raw_entries;
			byte_count = (uint8_t)copy_length;
			copy_length = copy_length >> 2;
			x86_rep_movs32(raw_entries_2, entries_2, copy_length);
			x86_rep_movs8(raw_entries_2 + copy_length * 4u, entries_2 + copy_length * 4u, 0u);
		}
	}
	return old_entries;
}

/* Releases via vcObjectRelease the objects held by each 0x2C-byte entry of the vcMultiSub's field 0x10
   array and either clears it or refills it with arg1 entries copied from arg2. */
void vcMultiSubSetObjectArray(uint32_t edx, uint32_t handle, uint32_t count, uint32_t entries)
{
	uint8_t byte_count = 0;
	uint32_t copy_length = 0, count_2 = 0, edi = 0, element_ptr = 0, entries_2 = 0, entry = 0, i = 0, next_entry = 0, object_entries = 0, object_entries_2 = 0, vc_multi_sub = 0, vc_multi_sub_2 = 0, vc_multi_sub_handle = 0;
	uint32_t stack = 0;

	vc_multi_sub_handle = handle;
	if (vc_multi_sub_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_handle == 0u || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_handle;
			edx = vcClassByType(vc_multi_sub_handle >> 16);
			vc_multi_sub = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_multi_sub;
			vc_multi_sub_2 = vc_multi_sub;
		}
	}
	else
		vc_multi_sub_2 = vcObjectCacheData;
	entry = vcMultiSub_object_entries(vc_multi_sub_2);
	edi = 0u;
	if (entry == 0u)
	{
		count_2 = count;
		if ((int32_t)edi < (int32_t)count_2)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x0013F8E4u, 2, count_2, 0x2Cu);
			object_entries = g_eax;
			entries_2 = entries;
			vcMultiSub_object_entries(vc_multi_sub_2) = object_entries;
			vcMultiSub_object_count(vc_multi_sub_2) = count_2;
			if (entries_2 != edi)
			{
				copy_length = count_2 * 0x2Cu;
				byte_count = (uint8_t)copy_length;
				copy_length = copy_length >> 2;
				object_entries_2 = object_entries;
				x86_rep_movs32(object_entries_2, entries_2, copy_length);
				x86_rep_movs8(object_entries_2 + copy_length * 4u, entries_2 + copy_length * 4u, byte_count & 3u);
			}
		}
		return;
	}
	stack = edi;
	if ((int32_t)edi < vcMultiSub_object_count(vc_multi_sub_2))
	{
		do
		{
			edx = MEM32(entry);
			vcObjectRelease(edx);
			i = 0u;
			if ((int32_t)MEM32(entry + 8u) > 0)
			{
				element_ptr = entry + 0xCu;
				do
				{
					vcObjectRelease(MEM32(element_ptr));
					element_ptr += 4u;
					i++;
				} while ((int32_t)i < (int32_t)MEM32(entry + 8u));
			}
			entry += 0x2Cu;
			next_entry = stack + 1u;
			stack = next_entry;
		} while ((int32_t)next_entry < vcMultiSub_object_count(vc_multi_sub_2));
	}
	g_edx = edx;
	x86_call(crt_free, 0x0013F8C9u, 1, vcMultiSub_object_entries(vc_multi_sub_2));
	edx = g_edx;
	edi = 0u;
	vcMultiSub_object_entries(vc_multi_sub_2) = 0u;
	vcMultiSub_object_count(vc_multi_sub_2) = 0;
	count_2 = count;
	if ((int32_t)edi < (int32_t)count_2)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013F8E4u, 2, count_2, 0x2Cu);
		object_entries = g_eax;
		entries_2 = entries;
		vcMultiSub_object_entries(vc_multi_sub_2) = object_entries;
		vcMultiSub_object_count(vc_multi_sub_2) = count_2;
		if (entries_2 != edi)
		{
			copy_length = count_2 * 0x2Cu;
			byte_count = (uint8_t)copy_length;
			copy_length = copy_length >> 2;
			object_entries_2 = object_entries;
			x86_rep_movs32(object_entries_2, entries_2, copy_length);
			x86_rep_movs8(object_entries_2 + copy_length * 4u, entries_2 + copy_length * 4u, byte_count & 3u);
		}
	}
}

/* Replaces entry arg1 of the vcMultiSub's 0x2C-byte array with arg4 after vcObjectAddRef and
   vcObjectRelease, or when arg4 is null releases the entry's child objects and zeroes its count, storing
   arg2 and arg3 as the entry's fields. */
void vcMultiSubSetObjectEntry(uint32_t handle, uint32_t index, uint32_t arg2, uint32_t list_count, uint32_t object_handle)
{
	uint32_t element_ptr = 0, entry = 0, i = 0, old_list_count = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_handle = 0;

	vc_multi_sub_handle = handle;
	if (vc_multi_sub_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_handle == 0u || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_handle;
			vc_multi_sub = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_handle >> 16)));
			vcObjectCacheData = vc_multi_sub;
		}
	}
	else
		vc_multi_sub = vcObjectCacheData;
	i = object_handle;
	entry = index * 0x2Cu + vcMultiSub_object_entries(vc_multi_sub);
	vcObjectAddRef(i);
	vcObjectRelease(vcMultiSubEntry_object(entry));
	if (i == 0u)
	{
		if (vcMultiSubEntry_list_count(entry) <= 0)
		{
			vcMultiSubEntry_list_count(entry) = 0;
			return;
		}
		element_ptr = entry + 0xCu;
		do
		{
			vcObjectRelease(MEM32(element_ptr));
			i++;
			element_ptr += 4u;
		} while ((int32_t)i < vcMultiSubEntry_list_count(entry));
		vcMultiSubEntry_list_count(entry) = 0;
		return;
	}
	if (i != vcObjectCacheHandle && (i & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(i >> 16);
		vcObjectCacheHandle = i;
		vcObjectCacheData = MEM32((i & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	vcMultiSubEntry_bone(entry) = arg2;
	old_list_count = vcMultiSubEntry_list_count(entry);
	vcMultiSubEntry_object(entry) = i;
	i = 0u;
	if ((int32_t)old_list_count <= 0)
	{
		vcMultiSubEntry_list_count(entry) = list_count;
		return;
	}
	element_ptr = entry + 0xCu;
	do
	{
		vcObjectRelease(MEM32(element_ptr));
		i++;
		element_ptr += 4u;
	} while ((int32_t)i < vcMultiSubEntry_list_count(entry));
	vcMultiSubEntry_list_count(entry) = list_count;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} vcMultiSub_Load_Locals;

/* The vcMultiSub class load: reads its four counts (raw entries, object entries, and two limits), makes
   the raw array and the object array, clamps the two limits (+8, +0xC) to 0x30, then reads each raw
   entry (0x3C bytes, a word and a 16-word block: 0x80 each), loads each object entry's object with its
   list of objects (vcMultiSubSetObjectEntry), and last the entries of the two limit tables (0x20 bytes,
   two words, a box with FileReadBox and a 16-word block each). Hands back 1. */
uint32_t vcMultiSub_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	vcMultiSub_Load_Locals *local = NULL;
	uint32_t attach_count = 0, bone_offset = 0, edx = 0, file_2 = 0, frame = 0, hit_node_count = 0, i = 0, list_count = 0, list_count_ptr = 0, list_slot = 0, next_bone = 0, next_entry = 0, node_ptr = 0, object_count_ptr = 0, object_handle = 0, vc_class = 0, vc_class_2 = 0, vc_multi_sub = 0, vc_multi_sub_3 = 0, vc_multi_sub_4 = 0, vc_multi_sub_handle = 0;
	uint32_t stack_1FFFF4 = 0, stack = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (vcMultiSub_Load_Locals *)XBOX_PTR(frame);
	stack = handle;
	vc_multi_sub = object;
	file_2 = file;
	vcFileReadU32(file_2, vc_multi_sub);
	object_count_ptr = vc_multi_sub + 4u;
	vcFileReadU32(file_2, object_count_ptr);
	vcFileReadU32(file_2, vc_multi_sub + 8u);
	vcFileReadU32(file_2, vc_multi_sub + 0xCu);
	vc_multi_sub_handle = stack;
	edx = vcMultiSubSetRawArray(vc_multi_sub_handle, vcMultiSub_raw_count(vc_multi_sub), 0u);
	vcMultiSubSetObjectArray(edx, vc_multi_sub_handle, MEM32(object_count_ptr), 0u);
	attach_count = vcMultiSub_attach_count(vc_multi_sub);
	if (vc_multi_sub_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_handle == 0u || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_4 = 0u;
		else
		{
			vc_class_2 = vcClassByType(vc_multi_sub_handle >> 16);
			vcObjectCacheHandle = vc_multi_sub_handle;
			vc_multi_sub_4 = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = vc_multi_sub_4;
		}
	}
	else
		vc_multi_sub_4 = vcObjectCacheData;
	bone_offset = 0u;
	vcMultiSub_attach_count(vc_multi_sub_4) = 0;
	if ((int32_t)attach_count > 0)
	{
		if ((int32_t)attach_count > 0x30)
			attach_count = 0x30u;
		vcMultiSub_attach_count(vc_multi_sub_4) = attach_count;
	}
	hit_node_count = vcMultiSub_hit_node_count(vc_multi_sub);
	if (vc_multi_sub_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_handle == bone_offset || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_3 = 0u;
		else
		{
			vc_class = vcClassByType(vc_multi_sub_handle >> 16);
			vcObjectCacheHandle = vc_multi_sub_handle;
			vc_multi_sub_3 = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_3;
		}
	}
	else
		vc_multi_sub_3 = vcObjectCacheData;
	vcMultiSub_hit_node_count(vc_multi_sub_3) = bone_offset;
	if ((int32_t)bone_offset < (int32_t)hit_node_count)
	{
		if ((int32_t)hit_node_count > 0x30)
			hit_node_count = 0x30u;
		vcMultiSub_hit_node_count(vc_multi_sub_3) = hit_node_count;
	}
	stack_1FFFF4 = bone_offset;
	if ((int32_t)bone_offset < vcMultiSub_raw_count(vc_multi_sub))
	{
		do
		{
			vcFileReadBytes(file_2, vcMultiSub_raw_entries(vc_multi_sub) + bone_offset, 0x3Cu);
			vcFileReadU32(file_2, vcMultiSub_raw_entries(vc_multi_sub) + bone_offset + 0x3Cu);
			FileReadU32Block(file_2, vcMultiSub_raw_entries(vc_multi_sub) + bone_offset + 0x40u);
			bone_offset += 0x80u;
			next_bone = stack_1FFFF4 + 1u;
			stack_1FFFF4 = next_bone;
		} while ((int32_t)next_bone < vcMultiSub_raw_count(vc_multi_sub));
	}
	list_count_ptr = vcMultiSub_object_entries(vc_multi_sub);
	stack_1FFFF4 = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) > 0)
	{
		list_count_ptr += 8u;
		for (;;)
		{
			object_handle = vcObjectLoad(file_2);
			local->at_0 = object_handle;
			vcFileReadU32(file_2, list_count_ptr - 4u);
			vcFileReadU32(file_2, frame + 4u);
			vcMultiSubSetObjectEntry(vc_multi_sub_handle, stack_1FFFF4, MEM32(list_count_ptr - 4u), local->at_4, local->at_0);
			vcObjectRelease(local->at_0);
			i = 0u;
			if ((int32_t)MEM32(list_count_ptr) > 0)
			{
				local->at_0 = list_count_ptr + 4u;
				do
				{
					object_handle = vcObjectLoad(file_2);
					list_slot = local->at_0;
					MEM32(list_slot) = object_handle;
					list_count = MEM32(list_count_ptr);
					local->at_0 = list_slot + 4u;
					i++;
				} while ((int32_t)i < (int32_t)list_count);
			}
			list_count_ptr += 0x2Cu;
			next_entry = stack_1FFFF4 + 1u;
			stack_1FFFF4 = next_entry;
			if (vcMultiSub_object_count(vc_multi_sub) <= (int32_t)next_entry)
				break;
			vc_multi_sub_handle = stack;
		}
	}
	i = 0u;
	if (vcMultiSub_attach_count(vc_multi_sub) > 0)
	{
		node_ptr = vc_multi_sub + 0x38u;
		do
		{
			vcFileReadBytes(file_2, node_ptr - 0x20u, 0x20u);
			vcFileReadU32(file_2, node_ptr);
			vcFileReadU32(file_2, node_ptr + 4u);
			FileReadBox(file_2, node_ptr + 8u);
			FileReadU32Block(file_2, node_ptr + 0x20u);
			node_ptr += 0x80u;
			i++;
		} while ((int32_t)i < vcMultiSub_attach_count(vc_multi_sub));
	}
	i = 0u;
	stack = vc_multi_sub + 0xCu;
	if (vcMultiSub_hit_node_count(vc_multi_sub) <= 0)
	{
		g_esp = g_esp + 8u;
		return 1u;
	}
	node_ptr = vc_multi_sub + 0x1838u;
	do
	{
		vcFileReadBytes(file_2, node_ptr - 0x20u, 0x20u);
		vcFileReadU32(file_2, node_ptr);
		vcFileReadU32(file_2, node_ptr + 4u);
		FileReadBox(file_2, node_ptr + 8u);
		FileReadU32Block(file_2, node_ptr + 0x20u);
		node_ptr += 0x80u;
		i++;
	} while ((int32_t)i < (int32_t)MEM32(stack));
	g_esp = g_esp + 8u;
	return 1u;
}

void vcMultiSub_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSub_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSub_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSub_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSub_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSub_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSub_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSub_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSub_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSub_Reload(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubSetRawArray_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcMultiSubSetRawArray(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubSetObjectArray_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMultiSubSetObjectArray(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubSetObjectEntry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMultiSubSetObjectEntry(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSub_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSub_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
