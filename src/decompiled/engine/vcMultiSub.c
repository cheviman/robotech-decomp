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
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013F4FCu, 2, 1u, 0x3018u);
	eax = g_eax;
	return eax;
}

/* The vcMultiSub class destroy: lets go of each entry object and of the objects in its list, frees the
   two arrays (+0x10, +0x14) and the record. */
uint32_t vcMultiSub_Destroy(uint32_t object)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, vc_multi_sub = 0;

	vc_multi_sub = object;
	ebp = 0u;
	esi = vcMultiSub_object_entries(vc_multi_sub);
	if (vcMultiSub_object_count(vc_multi_sub) > 0)
	{
		do
		{
			vcObjectRelease(MEM32(esi));
			edi = 0u;
			if ((int32_t)MEM32(esi + 8u) > 0)
			{
				ebx = esi + 0xCu;
				do
				{
					vcObjectRelease(MEM32(ebx));
					edi++;
					ebx += 4u;
				} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
				vc_multi_sub = object;
			}
			ebp++;
			esi += 0x2Cu;
		} while ((int32_t)ebp < vcMultiSub_object_count(vc_multi_sub));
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
	eax = g_eax;
	return eax;
}

/* The vcMultiSub class collect: collects each entry object and the objects in its list, and hands back
   the changed bits with theirs. */
uint32_t vcMultiSub_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, vc_multi_sub = 0;
	uint32_t stack = 0, object_2 = 0;

	object_2 = object;
	vc_multi_sub = object;
	esi = vcMultiSub_object_entries(vc_multi_sub);
	stack = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) <= 0)
		return changed;
	ebp = changed;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(esi), list);
		ebp |= changed_2;
		edi = 0u;
		if ((int32_t)MEM32(esi + 8u) > 0)
		{
			ebx = esi + 0xCu;
			do
			{
				changed_2 = vcObjectCollectChanged(MEM32(ebx), list);
				ebp |= changed_2;
				edi++;
				ebx += 4u;
			} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
			vc_multi_sub = object_2;
		}
		eax = stack + 1u;
		esi += 0x2Cu;
		stack = eax;
	} while ((int32_t)eax < vcMultiSub_object_count(vc_multi_sub));
	return ebp;
}

/* The vcMultiSub size in bytes: 0x3018 and what its two arrays take, plus the sizes of every entry
   objects when asked with the children. */
uint32_t vcMultiSub_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, object_count = 0, size = 0, vc_multi_sub = 0;
	uint32_t stack = 0, stack_8 = 0, object_2 = 0;

	object_2 = object;
	vc_multi_sub = object;
	object_count = vcMultiSub_object_count(vc_multi_sub);
	ecx = 0u;
	ebp = (((uint32_t)vcMultiSub_raw_count(vc_multi_sub) << 5) + object_count) * 4u + 0x3018u;
	if (with_children != 0u)
	{
		stack = ecx;
		if ((int32_t)object_count <= (int32_t)ecx)
			return ebp;
		stack_8 = ecx;
		do
		{
			esi = vcMultiSub_object_entries(vc_multi_sub);
			edx = stack_8;
			ecx = MEM32(esi + edx);
			esi += edx;
			size = vcObjectGetSize(ecx, with_children);
			ebp += size;
			edi = 0u;
			if ((int32_t)MEM32(esi + 8u) > 0)
			{
				ebx = esi + 0xCu;
				do
				{
					size = vcObjectGetSize(MEM32(ebx), with_children);
					ebp += size;
					ebx += 4u;
					edi++;
				} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
				vc_multi_sub = object_2;
			}
			eax = stack + 1u;
			stack = eax;
			stack_8 = stack_8 + 0x2Cu;
		} while ((int32_t)eax < vcMultiSub_object_count(vc_multi_sub));
	}
	return ebp;
}

/* The vcMultiSub class reload: skips its raw entries (0x80 bytes each, and 16 more), then reloads each
   entry object and the objects in its list, skipping 8 bytes after each entry. Hands back 1. */
uint32_t vcMultiSub_Reload(uint32_t file, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, vc_multi_sub = 0;
	uint32_t stack = 0, stack_8 = 0;

	vc_multi_sub = object;
	file_2 = file;
	vcFileSkip(file_2, ((uint32_t)vcMultiSub_raw_count(vc_multi_sub) << 7) + 0x10u);
	edi = vcMultiSub_object_entries(vc_multi_sub);
	eax = 0u;
	stack = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) <= 0)
		return 1u;
	edi += 8u;
	stack_8 = eax;
	do
	{
		vcObjectReload(file_2, MEM32(vcMultiSub_object_entries(vc_multi_sub) + stack_8));
		vcFileSkip(file_2, 8u);
		esi = 0u;
		if ((int32_t)MEM32(edi) > 0)
		{
			ebx = edi + 4u;
			do
			{
				vcObjectReload(file_2, MEM32(ebx));
				ebx += 4u;
				esi++;
			} while ((int32_t)esi < (int32_t)MEM32(edi));
			vc_multi_sub = object;
		}
		edi += 0x2Cu;
		eax = stack + 1u;
		stack = eax;
		stack_8 = stack_8 + 0x2Cu;
	} while ((int32_t)eax < vcMultiSub_object_count(vc_multi_sub));
	return 1u;
}

/* Frees the array at field 0x14 of the vcMultiSub and, when arg1 is positive, callocates arg1 0x80-byte
   entries, records arg1 in field 0 and copies arg2 into them. */
uint32_t vcMultiSubSetRawArray(uint32_t handle, uint32_t count, uint32_t entries)
{
	uint8_t eax_2 = 0;
	uint32_t count_3 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, entries_2 = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	edx = MEM32(esi + 0x14u);
	g_edx = edx;
	x86_call(crt_free, 0x0013F7C4u, 1, edx);
	edx = g_edx;
	count_3 = count;
	MEM32(esi + 0x14u) = 0u;
	MEM32(esi) = 0u;
	if ((int32_t)count_3 > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013F7E7u, 2, count_3, 0x80u);
		eax = g_eax;
		edx = g_edx;
		MEM32(esi + 0x14u) = eax;
		MEM32(esi) = count_3;
		entries_2 = entries;
		if (entries_2 != 0u)
		{
			ecx = count_3 << 7;
			edi = eax;
			eax_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			x86_rep_movs32(edi, entries_2, ecx);
			x86_rep_movs8(edi + ecx * 4u, entries_2 + ecx * 4u, 0u);
		}
	}
	return edx;
}

/* Releases via vcObjectRelease the objects held by each 0x2C-byte entry of the vcMultiSub's field 0x10
   array and either clears it or refills it with arg1 entries copied from arg2. */
void vcMultiSubSetObjectArray(uint32_t edx, uint32_t handle, uint32_t count, uint32_t entries)
{
	uint8_t edx_2 = 0;
	uint32_t count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entries_2 = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;
	uint32_t stack = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_object_cache_data;
			ebp = vc_object_cache_data;
		}
	}
	else
		ebp = vcObjectCacheData;
	esi = MEM32(ebp + 0x10u);
	edi = 0u;
	if (esi == 0u)
	{
		count_2 = count;
		if ((int32_t)edi < (int32_t)count_2)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x0013F8E4u, 2, count_2, 0x2Cu);
			eax = g_eax;
			entries_2 = entries;
			MEM32(ebp + 0x10u) = eax;
			MEM32(ebp + 4u) = count_2;
			if (entries_2 != edi)
			{
				ecx = count_2 * 0x2Cu;
				edx_2 = (uint8_t)ecx;
				ecx = ecx >> 2;
				edi = eax;
				x86_rep_movs32(edi, entries_2, ecx);
				x86_rep_movs8(edi + ecx * 4u, entries_2 + ecx * 4u, edx_2 & 3u);
			}
		}
		return;
	}
	stack = edi;
	if ((int32_t)edi < (int32_t)MEM32(ebp + 4u))
	{
		do
		{
			edx = MEM32(esi);
			vcObjectRelease(edx);
			edi = 0u;
			if ((int32_t)MEM32(esi + 8u) > 0)
			{
				ebx = esi + 0xCu;
				do
				{
					vcObjectRelease(MEM32(ebx));
					ebx += 4u;
					edi++;
				} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
			}
			esi += 0x2Cu;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(ebp + 4u));
	}
	g_edx = edx;
	x86_call(crt_free, 0x0013F8C9u, 1, MEM32(ebp + 0x10u));
	edx = g_edx;
	edi = 0u;
	MEM32(ebp + 0x10u) = 0u;
	MEM32(ebp + 4u) = 0u;
	count_2 = count;
	if ((int32_t)edi < (int32_t)count_2)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013F8E4u, 2, count_2, 0x2Cu);
		eax = g_eax;
		entries_2 = entries;
		MEM32(ebp + 0x10u) = eax;
		MEM32(ebp + 4u) = count_2;
		if (entries_2 != edi)
		{
			ecx = count_2 * 0x2Cu;
			edx_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			edi = eax;
			x86_rep_movs32(edi, entries_2, ecx);
			x86_rep_movs8(edi + ecx * 4u, entries_2 + ecx * 4u, edx_2 & 3u);
		}
	}
}

/* Replaces entry arg1 of the vcMultiSub's 0x2C-byte array with arg4 after vcObjectAddRef and
   vcObjectRelease, or when arg4 is null releases the entry's child objects and zeroes its count, storing
   arg2 and arg3 as the entry's fields. */
void vcMultiSubSetObjectEntry(uint32_t handle, uint32_t index, uint32_t arg2, uint32_t list_count, uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	edi = object_handle;
	esi = index * 0x2Cu + MEM32(eax + 0x10u);
	vcObjectAddRef(edi);
	vcObjectRelease(MEM32(esi));
	if (edi == 0u)
	{
		if ((int32_t)MEM32(esi + 8u) <= 0)
		{
			MEM32(esi + 8u) = 0u;
			return;
		}
		ebx = esi + 0xCu;
		do
		{
			vcObjectRelease(MEM32(ebx));
			edi++;
			ebx += 4u;
		} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
		MEM32(esi + 8u) = 0u;
		return;
	}
	if (edi != vcObjectCacheHandle && (edi & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(edi >> 16);
		vcObjectCacheHandle = edi;
		vcObjectCacheData = MEM32((edi & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	MEM32(esi + 4u) = arg2;
	eax = MEM32(esi + 8u);
	MEM32(esi) = edi;
	edi = 0u;
	if ((int32_t)eax <= 0)
	{
		MEM32(esi + 8u) = list_count;
		return;
	}
	ebx = esi + 0xCu;
	do
	{
		vcObjectRelease(MEM32(ebx));
		edi++;
		ebx += 4u;
	} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
	MEM32(esi + 8u) = list_count;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, file_2 = 0, frame = 0, object_2 = 0, object_handle = 0, vc_class = 0, vc_class_2 = 0;
	uint32_t stack_1FFFF4 = 0, stack = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (vcMultiSub_Load_Locals *)XBOX_PTR(frame);
	stack = handle;
	object_2 = object;
	file_2 = file;
	vcFileReadU32(file_2, object_2);
	edi = object_2 + 4u;
	vcFileReadU32(file_2, edi);
	vcFileReadU32(file_2, object_2 + 8u);
	vcFileReadU32(file_2, object_2 + 0xCu);
	ebx = stack;
	edx = vcMultiSubSetRawArray(ebx, MEM32(object_2), 0u);
	vcMultiSubSetObjectArray(edx, ebx, MEM32(edi), 0u);
	eax = MEM32(object_2 + 8u);
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == 0u || (ebx & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vc_class_2 = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			ecx = MEM32((ebx & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	edi = 0u;
	MEM32(ecx + 8u) = 0u;
	if ((int32_t)eax > 0)
	{
		if ((int32_t)eax > 0x30)
			eax = 0x30u;
		MEM32(ecx + 8u) = eax;
	}
	ecx = MEM32(object_2 + 0xCu);
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == edi || (ebx & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vc_class = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			eax = MEM32((ebx & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	MEM32(eax + 0xCu) = edi;
	if ((int32_t)edi < (int32_t)ecx)
	{
		if ((int32_t)ecx > 0x30)
			ecx = 0x30u;
		MEM32(eax + 0xCu) = ecx;
	}
	stack_1FFFF4 = edi;
	if ((int32_t)edi < (int32_t)MEM32(object_2))
	{
		do
		{
			vcFileReadBytes(file_2, MEM32(object_2 + 0x14u) + edi, 0x3Cu);
			vcFileReadU32(file_2, MEM32(object_2 + 0x14u) + edi + 0x3Cu);
			FileReadU32Block(file_2, MEM32(object_2 + 0x14u) + edi + 0x40u);
			edi += 0x80u;
			eax = stack_1FFFF4 + 1u;
			stack_1FFFF4 = eax;
		} while ((int32_t)eax < (int32_t)MEM32(object_2));
	}
	edi = MEM32(object_2 + 0x10u);
	stack_1FFFF4 = 0u;
	if ((int32_t)MEM32(object_2 + 4u) > 0)
	{
		edi += 8u;
		for (;;)
		{
			object_handle = vcObjectLoad(file_2);
			local->at_0 = object_handle;
			vcFileReadU32(file_2, edi - 4u);
			vcFileReadU32(file_2, frame + 4u);
			vcMultiSubSetObjectEntry(ebx, stack_1FFFF4, MEM32(edi - 4u), local->at_4, local->at_0);
			vcObjectRelease(local->at_0);
			ebx = 0u;
			if ((int32_t)MEM32(edi) > 0)
			{
				local->at_0 = edi + 4u;
				do
				{
					object_handle = vcObjectLoad(file_2);
					ecx = local->at_0;
					MEM32(ecx) = object_handle;
					eax = MEM32(edi);
					local->at_0 = ecx + 4u;
					ebx++;
				} while ((int32_t)ebx < (int32_t)eax);
			}
			edi += 0x2Cu;
			eax = stack_1FFFF4 + 1u;
			stack_1FFFF4 = eax;
			if ((int32_t)MEM32(object_2 + 4u) <= (int32_t)eax)
				break;
			ebx = stack;
		}
	}
	ebx = 0u;
	if ((int32_t)MEM32(object_2 + 8u) > 0)
	{
		edi = object_2 + 0x38u;
		do
		{
			vcFileReadBytes(file_2, edi - 0x20u, 0x20u);
			vcFileReadU32(file_2, edi);
			vcFileReadU32(file_2, edi + 4u);
			FileReadBox(file_2, edi + 8u);
			FileReadU32Block(file_2, edi + 0x20u);
			edi += 0x80u;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(object_2 + 8u));
	}
	ebx = 0u;
	stack = object_2 + 0xCu;
	if ((int32_t)MEM32(object_2 + 0xCu) <= 0)
	{
		g_esp = g_esp + 8u;
		return 1u;
	}
	edi = object_2 + 0x1838u;
	do
	{
		vcFileReadBytes(file_2, edi - 0x20u, 0x20u);
		vcFileReadU32(file_2, edi);
		vcFileReadU32(file_2, edi + 4u);
		FileReadBox(file_2, edi + 8u);
		FileReadU32Block(file_2, edi + 0x20u);
		edi += 0x80u;
		ebx++;
	} while ((int32_t)ebx < (int32_t)MEM32(stack));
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
