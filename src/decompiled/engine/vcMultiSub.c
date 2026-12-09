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
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x3018u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013F4FCu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcMultiSub class destroy: lets go of each entry object and of the objects in its list, frees the
   two arrays (+0x10, +0x14) and the record. */
uint32_t vcMultiSub_Destroy(uint32_t object)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_entries = 0, ptr = 0, vc_multi_sub = 0, vc_multi_sub_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	vc_multi_sub = object;
	ebp = 0u;
	esi = vcMultiSub_object_entries(vc_multi_sub);
	if (vcMultiSub_object_count(vc_multi_sub) > 0)
	{
		do
		{
			handle = MEM32(esi);
			x86_call(vcObjectRelease_entry, 0x0013F51Cu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edi = 0u;
			if ((int32_t)MEM32(esi + 8u) > 0)
			{
				ebx = esi + 0xCu;
				do
				{
					handle = MEM32(ebx);
					x86_call(vcObjectRelease_entry, 0x0013F538u, 1, handle);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
					edi++;
					ebx += 4u;
				} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
				vc_multi_sub = saved_object;
			}
			ebp++;
			esi += 0x2Cu;
		} while ((int32_t)ebp < vcMultiSub_object_count(vc_multi_sub));
	}
	edx = vcMultiSub_raw_entries(vc_multi_sub);
	ptr = edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013F55Fu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	object_entries = vcMultiSub_object_entries(vc_multi_sub);
	g_edx = edx;
	x86_call(crt_free, 0x0013F568u, 1, object_entries);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_multi_sub_2 = vc_multi_sub;
	g_edx = edx;
	x86_call(crt_free, 0x0013F56Eu, 1, vc_multi_sub_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcMultiSub class collect: collects each entry object and the objects in its list, and hands back
   the changed bits with theirs. */
uint32_t vcMultiSub_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, list_2 = 0, vc_multi_sub = 0;
	uint32_t stack = 0, saved_list = 0, saved_object = 0;

	saved_object = object;
	saved_list = list;
	vc_multi_sub = object;
	esi = vcMultiSub_object_entries(vc_multi_sub);
	stack = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) <= 0)
	{
		changed_2 = changed;
		return changed_2;
	}
	ebp = changed;
	do
	{
		list_2 = saved_list;
		handle = MEM32(esi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x0013F5ADu, 2, handle, list_2);
		ebp |= eax;
		edi = 0u;
		if ((int32_t)MEM32(esi + 8u) > 0)
		{
			ebx = esi + 0xCu;
			do
			{
				list_2 = saved_list;
				handle = MEM32(ebx);
				eax = x86_call(vcObjectCollectChanged_entry, 0x0013F5CDu, 2, handle, list_2);
				ebp |= eax;
				edi++;
				ebx += 4u;
			} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
			vc_multi_sub = saved_object;
		}
		eax = stack + 1u;
		esi += 0x2Cu;
		stack = eax;
	} while ((int32_t)eax < vcMultiSub_object_count(vc_multi_sub));
	eax = ebp;
	return eax;
}

/* The vcMultiSub size in bytes: 0x3018 and what its two arrays take, plus the sizes of every entry
   objects when asked with the children. */
uint32_t vcMultiSub_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, object_count = 0, vc_multi_sub = 0, what = 0;
	uint32_t stack = 0, stack_8 = 0, saved_with_children = 0, saved_object = 0;

	saved_object = object;
	saved_with_children = with_children;
	vc_multi_sub = object;
	object_count = vcMultiSub_object_count(vc_multi_sub);
	ecx = 0u;
	ebp = (((uint32_t)vcMultiSub_raw_count(vc_multi_sub) << 5) + object_count) * 4u + 0x3018u;
	if (with_children != 0u)
	{
		stack = ecx;
		if ((int32_t)object_count <= (int32_t)ecx)
		{
			eax = ebp;
			return eax;
		}
		stack_8 = ecx;
		do
		{
			esi = vcMultiSub_object_entries(vc_multi_sub);
			edx = stack_8;
			ecx = MEM32(esi + edx);
			esi += edx;
			what = saved_with_children;
			handle = ecx;
			eax = x86_call(vcObjectGetSize_entry, 0x0013F659u, 2, handle, what);
			ebp += eax;
			edi = 0u;
			if ((int32_t)MEM32(esi + 8u) > 0)
			{
				ebx = esi + 0xCu;
				do
				{
					what = saved_with_children;
					handle = MEM32(ebx);
					eax = x86_call(vcObjectGetSize_entry, 0x0013F67Du, 2, handle, what);
					ebp += eax;
					ebx += 4u;
					edi++;
				} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
				vc_multi_sub = saved_object;
			}
			eax = stack + 1u;
			stack = eax;
			stack_8 = stack_8 + 0x2Cu;
		} while ((int32_t)eax < vcMultiSub_object_count(vc_multi_sub));
	}
	eax = ebp;
	return eax;
}

/* The vcMultiSub class reload: skips its raw entries (0x80 bytes each, and 16 more), then reloads each
   entry object and the objects in its list, skipping 8 bytes after each entry. Hands back 1. */
uint32_t vcMultiSub_Reload(uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, handle = 0, vc_multi_sub = 0;
	uint32_t stack = 0, stack_8 = 0, saved_object = 0;

	saved_object = object;
	vc_multi_sub = object;
	file_2 = file;
	bytes = ((uint32_t)vcMultiSub_raw_count(vc_multi_sub) << 7) + 0x10u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x0013F6DDu, 2, file_3, bytes);
	edi = vcMultiSub_object_entries(vc_multi_sub);
	eax = 0u;
	stack = 0u;
	if (vcMultiSub_object_count(vc_multi_sub) <= 0)
	{
		eax = 1u;
		return eax;
	}
	edi += 8u;
	stack_8 = eax;
	do
	{
		handle = MEM32(vcMultiSub_object_entries(vc_multi_sub) + stack_8);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x0013F711u, 2, file_3, handle);
		bytes = 8u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x0013F719u, 2, file_3, bytes);
		esi = 0u;
		if ((int32_t)MEM32(edi) > 0)
		{
			ebx = edi + 4u;
			do
			{
				handle = MEM32(ebx);
				file_3 = file_2;
				x86_call(vcObjectReload_entry, 0x0013F730u, 2, file_3, handle);
				ebx += 4u;
				esi++;
			} while ((int32_t)esi < (int32_t)MEM32(edi));
			vc_multi_sub = saved_object;
		}
		edi += 0x2Cu;
		eax = stack + 1u;
		stack = eax;
		stack_8 = stack_8 + 0x2Cu;
	} while ((int32_t)eax < vcMultiSub_object_count(vc_multi_sub));
	eax = 1u;
	return eax;
}

/* Frees the array at field 0x14 of the vcMultiSub and, when arg1 is positive, callocates arg1 0x80-byte
   entries, records arg1 in field 0 and copies arg2 into them. */
uint32_t vcMultiSubSetRawArray(uint32_t handle, uint32_t count, uint32_t entries)
{
	uint8_t eax_2 = 0;
	uint32_t count_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_entries = 0, saved_count = 0;

	saved_count = count;
	saved_entries = entries;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	edx = MEM32(esi + 0x14u);
	ptr = edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013F7C4u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ebx = saved_count;
	MEM32(esi + 0x14u) = 0u;
	MEM32(esi) = 0u;
	if ((int32_t)ebx > 0)
	{
		size = 0x80u;
		count_2 = ebx;
		g_edx = edx;
		x86_call(crt_calloc, 0x0013F7E7u, 2, count_2, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x14u) = eax;
		MEM32(esi) = ebx;
		esi = saved_entries;
		if (esi != 0u)
		{
			ecx = ebx << 7;
			edi = eax;
			eax_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			x86_rep_movs32(edi, esi, ecx);
			x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
		}
	}
	return edx;
}

/* Releases via vcObjectRelease the objects held by each 0x2C-byte entry of the vcMultiSub's field 0x10
   array and either clears it or refills it with arg1 entries copied from arg2. */
void vcMultiSubSetObjectArray(uint32_t edx, uint32_t handle, uint32_t count, uint32_t entries)
{
	uint8_t edx_2 = 0;
	uint32_t count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_entries = 0, saved_count = 0, stack = 0;

	stack = handle;
	saved_count = count;
	saved_entries = entries;
	eax = stack;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = vcClassByType(eax >> 16);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
		ebp = vcObjectCacheData;
	esi = MEM32(ebp + 0x10u);
	edi = 0u;
	if (esi == 0u)
	{
		ebx = saved_count;
		if ((int32_t)edi < (int32_t)ebx)
		{
			size = 0x2Cu;
			count_2 = ebx;
			g_edx = edx;
			x86_call(crt_calloc, 0x0013F8E4u, 2, count_2, size);
			eax = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			esi = saved_entries;
			MEM32(ebp + 0x10u) = eax;
			MEM32(ebp + 4u) = ebx;
			if (esi != edi)
			{
				ecx = ebx * 0x2Cu;
				edx_2 = (uint8_t)ecx;
				ecx = ecx >> 2;
				edi = eax;
				x86_rep_movs32(edi, esi, ecx);
				x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, edx_2 & 3u);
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
			handle = edx;
			g_edx = edx;
			x86_call(vcObjectRelease_entry, 0x0013F888u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			edi = 0u;
			if ((int32_t)MEM32(esi + 8u) > 0)
			{
				ebx = esi + 0xCu;
				do
				{
					handle = MEM32(ebx);
					g_edx = edx;
					x86_call(vcObjectRelease_entry, 0x0013F89Fu, 1, handle);
					ignored = g_eax;
					ignored_2 = g_ecx;
					edx = g_edx;
					ebx += 4u;
					edi++;
				} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
			}
			esi += 0x2Cu;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(ebp + 4u));
	}
	ptr = MEM32(ebp + 0x10u);
	g_edx = edx;
	x86_call(crt_free, 0x0013F8C9u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edi = 0u;
	MEM32(ebp + 0x10u) = 0u;
	MEM32(ebp + 4u) = 0u;
	ebx = saved_count;
	if ((int32_t)edi < (int32_t)ebx)
	{
		size = 0x2Cu;
		count_2 = ebx;
		g_edx = edx;
		x86_call(crt_calloc, 0x0013F8E4u, 2, count_2, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		esi = saved_entries;
		MEM32(ebp + 0x10u) = eax;
		MEM32(ebp + 4u) = ebx;
		if (esi != edi)
		{
			ecx = ebx * 0x2Cu;
			edx_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			edi = eax;
			x86_rep_movs32(edi, esi, ecx);
			x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, edx_2 & 3u);
		}
	}
}

/* Replaces entry arg1 of the vcMultiSub's 0x2C-byte array with arg4 after vcObjectAddRef and
   vcObjectRelease, or when arg4 is null releases the entry's child objects and zeroes its count, storing
   arg2 and arg3 as the entry's fields. */
void vcMultiSubSetObjectEntry(uint32_t handle, uint32_t index, uint32_t arg2, uint32_t list_count, uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_list_count = 0, saved_arg2 = 0;

	saved_arg2 = arg2;
	saved_list_count = list_count;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	edi = object_handle;
	handle = edi;
	esi = index * 0x2Cu + MEM32(eax + 0x10u);
	x86_call(vcObjectAddRef_entry, 0x0013F96Fu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = MEM32(esi);
	x86_call(vcObjectRelease_entry, 0x0013F977u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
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
			handle = MEM32(ebx);
			x86_call(vcObjectRelease_entry, 0x0013F990u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edi++;
			ebx += 4u;
		} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
		MEM32(esi + 8u) = 0u;
		return;
	}
	if (edi != vcObjectCacheHandle && (edi & ~0xFFFFFFu) == 0u)
	{
		edx = vcClassByType(edi >> 16);
		vcObjectCacheHandle = edi;
		vcObjectCacheData = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	}
	MEM32(esi + 4u) = saved_arg2;
	eax = MEM32(esi + 8u);
	MEM32(esi) = edi;
	edi = 0u;
	if ((int32_t)eax <= 0)
	{
		MEM32(esi + 8u) = saved_list_count;
		return;
	}
	ebx = esi + 0xCu;
	do
	{
		handle = MEM32(ebx);
		x86_call(vcObjectRelease_entry, 0x0013F9FEu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edi++;
		ebx += 4u;
	} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
	MEM32(esi + 8u) = saved_list_count;
}

/* The vcMultiSub class load: reads its four counts (raw entries, object entries, and two limits), makes
   the raw array and the object array, clamps the two limits (+8, +0xC) to 0x30, then reads each raw
   entry (0x3C bytes, a word and a 16-word block: 0x80 each), loads each object entry's object with its
   list of objects (vcMultiSubSetObjectEntry), and last the entries of the two limit tables (0x20 bytes,
   two words, a box with FileReadBox and a 16-word block each). Hands back 1. */
uint32_t vcMultiSub_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t arg2 = 0, box = 0, buffer = 0, bytes = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entries = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, list_count = 0, object_handle = 0, to = 0;
	uint32_t stack_1FFFF4 = 0, stack = 0;

	g_esp = g_esp - 8u;
	stack = handle;
	stack_1FFFF4 = object;
	ebp = stack_1FFFF4;
	file_2 = file;
	to = ebp;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FA36u, 2, file_3, to);
	ignored = g_edx;
	edi = ebp + 4u;
	to = edi;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FA40u, 2, file_3, to);
	ignored = g_edx;
	to = ebp + 8u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FA4Au, 2, file_3, to);
	ignored = g_edx;
	to = ebp + 0xCu;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FA54u, 2, file_3, to);
	ignored = g_edx;
	ebx = stack;
	entries = 0u;
	count = MEM32(ebp);
	handle = ebx;
	edx = vcMultiSubSetRawArray(handle, count, entries);
	entries = 0u;
	count = MEM32(edi);
	handle = ebx;
	vcMultiSubSetObjectArray(edx, handle, count, entries);
	eax = MEM32(ebp + 8u);
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == 0u || (ebx & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			ecx = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			ecx = MEM32((ebx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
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
	ecx = MEM32(ebp + 0xCu);
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == edi || (ebx & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			eax = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			eax = MEM32((ebx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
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
	if ((int32_t)edi < (int32_t)MEM32(ebp))
	{
		do
		{
			bytes = 0x3Cu;
			to = MEM32(ebp + 0x14u) + edi;
			file_3 = file_2;
			x86_call(vcFileReadBytes_entry, 0x0013FB4Eu, 3, file_3, to, bytes);
			to = MEM32(ebp + 0x14u) + edi + 0x3Cu;
			file_3 = file_2;
			x86_call(vcFileReadU32_entry, 0x0013FB5Cu, 2, file_3, to);
			ignored = g_edx;
			buffer = MEM32(ebp + 0x14u) + edi + 0x40u;
			file_3 = file_2;
			FileReadU32Block(file_3, buffer);
			edi += 0x80u;
			eax = stack_1FFFF4 + 1u;
			stack_1FFFF4 = eax;
		} while ((int32_t)eax < (int32_t)MEM32(ebp));
	}
	edi = MEM32(ebp + 0x10u);
	stack_1FFFF4 = 0u;
	if ((int32_t)MEM32(ebp + 4u) > 0)
	{
		edi += 8u;
		for (;;)
		{
			file_3 = file_2;
			eax = x86_call(vcObjectLoad_entry, 0x0013FBA8u, 1, file_3);
			MEM32(g_esp) = eax;
			to = edi - 4u;
			file_3 = file_2;
			x86_call(vcFileReadU32_entry, 0x0013FBB6u, 2, file_3, to);
			ignored = g_edx;
			to = g_esp + 4u;
			file_3 = file_2;
			x86_call(vcFileReadU32_entry, 0x0013FBC1u, 2, file_3, to);
			ignored = g_edx;
			object_handle = MEM32(g_esp);
			list_count = MEM32(g_esp + 4u);
			arg2 = MEM32(edi - 4u);
			index = stack_1FFFF4;
			handle = ebx;
			vcMultiSubSetObjectEntry(handle, index, arg2, list_count, object_handle);
			handle = MEM32(g_esp);
			x86_call(vcObjectRelease_entry, 0x0013FBE4u, 1, handle);
			ignored_2 = g_eax;
			ignored_3 = g_ecx;
			ignored = g_edx;
			ebx = 0u;
			if ((int32_t)MEM32(edi) > 0)
			{
				MEM32(g_esp) = edi + 4u;
				do
				{
					file_3 = file_2;
					eax = x86_call(vcObjectLoad_entry, 0x0013FBFCu, 1, file_3);
					ecx = MEM32(g_esp);
					MEM32(ecx) = eax;
					eax = MEM32(edi);
					MEM32(g_esp) = ecx + 4u;
					ebx++;
				} while ((int32_t)ebx < (int32_t)eax);
			}
			edi += 0x2Cu;
			eax = stack_1FFFF4 + 1u;
			stack_1FFFF4 = eax;
			if ((int32_t)MEM32(ebp + 4u) <= (int32_t)eax)
				break;
			ebx = stack;
		}
	}
	ebx = 0u;
	if ((int32_t)MEM32(ebp + 8u) > 0)
	{
		edi = ebp + 0x38u;
		do
		{
			bytes = 0x20u;
			to = edi - 0x20u;
			file_3 = file_2;
			x86_call(vcFileReadBytes_entry, 0x0013FC42u, 3, file_3, to, bytes);
			to = edi;
			file_3 = file_2;
			x86_call(vcFileReadU32_entry, 0x0013FC49u, 2, file_3, to);
			ignored = g_edx;
			to = edi + 4u;
			file_3 = file_2;
			x86_call(vcFileReadU32_entry, 0x0013FC53u, 2, file_3, to);
			ignored = g_edx;
			box = edi + 8u;
			file_3 = file_2;
			FileReadBox(file_3, box);
			buffer = edi + 0x20u;
			file_3 = file_2;
			FileReadU32Block(file_3, buffer);
			edi += 0x80u;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(ebp + 8u));
	}
	ebx = 0u;
	stack = ebp + 0xCu;
	if ((int32_t)MEM32(ebp + 0xCu) <= 0)
	{
		eax = 1u;
		g_esp = g_esp + 8u;
		return eax;
	}
	edi = ebp + 0x1838u;
	do
	{
		bytes = 0x20u;
		to = edi - 0x20u;
		file_3 = file_2;
		x86_call(vcFileReadBytes_entry, 0x0013FC9Cu, 3, file_3, to, bytes);
		to = edi;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x0013FCA3u, 2, file_3, to);
		ignored = g_edx;
		to = edi + 4u;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x0013FCADu, 2, file_3, to);
		ignored = g_edx;
		box = edi + 8u;
		file_3 = file_2;
		FileReadBox(file_3, box);
		buffer = edi + 0x20u;
		file_3 = file_2;
		FileReadU32Block(file_3, buffer);
		edi += 0x80u;
		ebx++;
	} while ((int32_t)ebx < (int32_t)MEM32(stack));
	eax = 1u;
	g_esp = g_esp + 8u;
	return eax;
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
