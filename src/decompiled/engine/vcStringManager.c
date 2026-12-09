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
void ObjectStringTableOpenGap(uint32_t esi, uint32_t index, uint32_t byte_count)
{
	uint8_t edx = 0;
	uint32_t count = 0, destination = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, source = 0;
	uint32_t saved_byte_count = 0;

	saved_byte_count = byte_count;
	ebp = index;
	edi = byte_count;
	ebx = (ebp * 5u) << 2;
	eax = MEM32(ebx + MEM32(esi + 0xCu) + 0x10u);
	ecx = MEM32(esi + 4u) + eax;
	count = MEM32(esi) - eax - edi;
	source = ecx;
	destination = ecx + edi;
	x86_call(crt_memmove, 0x001118BEu, 3, destination, source, count);
	ecx = edi;
	edi = MEM32(ebx + MEM32(esi + 0xCu) + 0x10u) + MEM32(esi + 4u);
	edx = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, edx & 3u);
	if (MEM32(esi + 0x10u) <= ebp)
	{
		MEM32(esi + 8u) = MEM32(esi + 8u) + saved_byte_count;
		return;
	}
	do
	{
		eax = MEM32(esi + 0xCu);
		ecx = MEM32(ebx + eax + 0x10u);
		eax = ebx + eax + 0x10u;
		if ((int32_t)ecx > -1)
			MEM32(eax) = ecx + saved_byte_count;
		ebx += 0x14u;
		ebp++;
	} while (ebp < MEM32(esi + 0x10u));
	MEM32(esi + 8u) = MEM32(esi + 8u) + saved_byte_count;
}

/* The create callback of vcStringManager: allocates its 0x18 bytes and clears them (no text, no
   entries). */
uint32_t vcStringManager_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x18u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00111939u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax) = 0u;
	MEM32(eax + 4u) = 0u;
	MEM32(eax + 8u) = 0u;
	MEM32(eax + 0x10u) = 0u;
	MEM32(eax + 0xCu) = 0u;
	MEM32(eax + 0x14u) = 0u;
	return eax;
}

/* Grows a string manager's data buffer by edx bytes and its 0x14-byte entry array by arg0 entries,
   reallocating and copying with crt_calloc/crt_free and initializing new entries from the empty-string
   globals 0x1A8AD8/0x1A8ADA. */
void ObjectStringTableReserve(uint32_t edx, uint32_t ebx, uint32_t entry_count)
{
	uint8_t eax_2 = 0, esi = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_edx = 0, saved_entry_count = 0;

	saved_entry_count = entry_count;
	ebp = MEM32(ebx) + edx;
	size = 1u;
	count = ebp;
	g_edx = edx;
	x86_call(crt_calloc, 0x00111960u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edx_2 = eax;
	ecx = ebp;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	edi = edx_2;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, esi & 3u);
	esi_2 = MEM32(ebx + 4u);
	saved_edx = edx_2;
	if (esi_2 != 0u)
	{
		ecx = MEM32(ebx);
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		edi = edx_2;
		x86_rep_movs32(edi, esi_2, ecx);
		x86_rep_movs8(edi + ecx * 4u, esi_2 + ecx * 4u, eax_2 & 3u);
		ptr = MEM32(ebx + 4u);
		g_edx = edx_2;
		x86_call(crt_free, 0x0011199Fu, 1, ptr);
		ignored_2 = g_eax;
		ignored = g_ecx;
		edx_2 = g_edx;
		edx_2 = saved_edx;
	}
	MEM32(ebx) = ebp;
	ebp = saved_entry_count;
	MEM32(ebx + 4u) = edx_2;
	if (ebp != 0u)
	{
		edx_2 = MEM32(ebx + 0x10u) + ebp;
		size = 0x14u;
		count = edx_2;
		g_edx = edx_2;
		x86_call(crt_calloc, 0x001119C4u, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx_2 = g_edx;
		edx_2 = eax;
		ecx = ((MEM32(ebx + 0x10u) + ebp) * 5u) << 2;
		esi = (uint8_t)ecx;
		ecx = ecx >> 2;
		edi = edx_2;
		x86_rep_stos32(edi, 0u, ecx);
		x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
		esi_2 = MEM32(ebx + 0xCu);
		saved_edx = edx_2;
		if (esi_2 != 0u)
		{
			ecx = (MEM32(ebx + 0x10u) * 5u) << 2;
			eax_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			edi = edx_2;
			x86_rep_movs32(edi, esi_2, ecx);
			x86_rep_movs8(edi + ecx * 4u, esi_2 + ecx * 4u, 0u);
		}
		eax = MEM32(ebx + 0x10u);
		if (eax < eax + ebp)
		{
			esi_2 = edx_2 + eax * 5u * 4u;
			do
			{
				MEM32(esi_2 + 0x10u) = 0xFFFFFFFFu;
				ecx = esi_2;
				MEM16(ecx) = MEM16(StringTableEmptyEntryName_VA);
				MEM8(ecx + 2u) = MEM8(StringTableEmptyEntryName_VA + 0x2u);
				eax++;
				esi_2 += 0x14u;
			} while (eax < MEM32(ebx + 0x10u) + ebp);
		}
		eax = MEM32(ebx + 0xCu);
		if (eax != 0u)
		{
			ptr = eax;
			g_edx = edx_2;
			x86_call(crt_free, 0x00111A5Eu, 1, ptr);
			ignored_2 = g_eax;
			ignored = g_ecx;
			edx_2 = g_edx;
			edx_2 = saved_edx;
		}
		MEM32(ebx + 0x10u) = MEM32(ebx + 0x10u) + ebp;
		MEM32(ebx + 0xCu) = edx_2;
	}
	edx_2 = MEM32(ebx + 0x10u);
	eax = 0u;
	if (edx_2 == 0u)
	{
		MEM32(ebx + 0x14u) = edx_2;
		return;
	}
	ecx = MEM32(ebx + 0xCu) + 0x10u;
	while (MEM32(ecx) != 0xFFFFFFFFu)
	{
		eax++;
		ecx += 0x14u;
		if (MEM32(ebx + 0x10u) <= eax)
		{
			MEM32(ebx + 0x14u) = edx_2;
			return;
		}
	}
	MEM32(ebx + 0x14u) = eax;
}

/* Initializes a string manager with ebx entries, allocating its data buffer and entry array with
   crt_calloc, freeing any old buffers with crt_free, and setting the entry count and current index to
   zero. */
void StringManagerInit(uint32_t edx, uint32_t ebx, uint32_t esi, uint32_t text_size)
{
	uint32_t count = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_edi = 0;
	uint32_t t1 = 0;

	ebp = text_size;
	size = 1u;
	count = ebp;
	g_edx = edx;
	x86_call(crt_calloc, 0x00111AAEu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edi = eax;
	ecx = ebp;
	edx_2 = ecx;
	ecx = ecx >> 2;
	saved_edi = edi;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, edx_2 & 3u);
	eax = vcStringManager_text(esi);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx_2;
		x86_call(crt_free, 0x00111AD6u, 1, ptr);
		ignored_2 = g_eax;
		ignored = g_ecx;
		edx_2 = g_edx;
	}
	size = 0x14u;
	count = ebx;
	vcStringManager_text(esi) = saved_edi;
	vcStringManager_text_size(esi) = ebp;
	vcStringManager_text_used(esi) = 4;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x00111AF1u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx_2 = g_edx;
	ecx = (ebx * 5u) << 2;
	edx_2 = ecx;
	ebp = eax;
	ecx = ecx >> 2;
	edi = ebp;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
	if (ebx == 0u)
	{
		eax = vcStringManager_entries(esi);
		if (eax != 0u)
		{
			ptr = eax;
			g_edx = edx_2;
			x86_call(crt_free, 0x00111B4Fu, 1, ptr);
			ignored_2 = g_eax;
			ignored = g_ecx;
			edx_2 = g_edx;
		}
		vcStringManager_entries(esi) = ebp;
		vcStringManager_entry_count(esi) = ebx;
		vcStringManager_free_index(esi) = 0;
		return;
	}
	eax = ebp;
	edi = ebx;
	do
	{
		MEM32(eax + 0x10u) = 0xFFFFFFFFu;
		edx_2 = (edx_2 & ~0xFFFFu) | MEM16(StringTableEmptyEntryName_VA);
		ecx = eax;
		MEM16(ecx) = edx_2;
		edx_2 = (edx_2 & ~0xFFu) | MEM8(StringTableEmptyEntryName_VA + 0x2u);
		t1 = edi;
		edi = t1 - 1u;
		MEM8(ecx + 2u) = edx_2;
		eax += 0x14u;
	} while (t1 != 1u);
	eax = vcStringManager_entries(esi);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx_2;
		x86_call(crt_free, 0x00111B4Fu, 1, ptr);
		ignored_2 = g_eax;
		ignored = g_ecx;
		edx_2 = g_edx;
	}
	vcStringManager_entries(esi) = ebp;
	vcStringManager_entry_count(esi) = ebx;
	vcStringManager_free_index(esi) = 0;
}

/* The destroy callback of vcStringManager: frees its text (+4), its table of entries (+0xC) and the
   record. */
uint32_t vcStringManager_Destroy(uint32_t edx, uint32_t manager)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;

	esi = manager;
	eax = vcStringManager_text(esi);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x00111B82u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	eax = vcStringManager_entries(esi);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x00111B92u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	ptr = esi;
	g_edx = edx;
	x86_call(crt_free, 0x00111B9Bu, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* Hands back the size of a vcStringManager: its text's bytes (the first word) plus 0x14 bytes for each
   of its entries (count at +0x10), plus 0x18. */
uint32_t vcStringManager_GetSize(uint32_t manager)
{
	uint32_t eax = 0;

	eax = vcStringManager_text_size(manager) + vcStringManager_entry_count(manager) * 5u * 4u + 0x18u;
	return eax;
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
	uint8_t eax_2 = 0, edx_3 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, text_size = 0;
	uint32_t stack = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = vcClassByType(eax >> 16);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			stack = eax;
		}
		edi = stack;
	}
	else
	{
		edi = vcObjectCacheData;
		stack = edi;
	}
	eax = MEM32(edi + 0xCu);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x00111C3Au, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	eax = MEM32(edi + 4u);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x00111C4Au, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	ebp = source;
	edx_2 = vcStringManager_text_size(ebp);
	ebx = vcStringManager_entry_count(ebp);
	text_size = edx_2;
	esi = edi;
	StringManagerInit(edx_2, ebx, esi, text_size);
	esi = vcStringManager_entries(ebp);
	edi = MEM32(edi + 0xCu);
	ebx = stack;
	ecx = (vcStringManager_entry_count(ebp) * 5u) << 2;
	eax_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_movs32(edi, esi, ecx);
	x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
	ecx = vcStringManager_text_size(ebp);
	esi = vcStringManager_text(ebp);
	edi = MEM32(ebx + 4u);
	edx_3 = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_movs32(edi, esi, ecx);
	x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, edx_3 & 3u);
	MEM32(ebx + 0x14u) = vcStringManager_free_index(ebp);
	MEM32(ebx + 8u) = vcStringManager_text_used(ebp);
	edi = 0u;
	if ((uint32_t)vcStringManager_entry_count(ebp) == 0u)
	{
		eax = 0u;
		return eax;
	}
	esi = 0u;
	do
	{
		eax = vcStringManager_entries(ebp) + esi;
		ecx = MEM32(ebx + 0xCu) + esi;
		do
		{
			edx_3 = MEM8(eax);
			eax++;
			MEM8(ecx) = edx_3;
			ecx++;
		} while (edx_3 != 0u);
		MEM32(MEM32(ebx + 0xCu) + esi + 0x10u) = MEM32(vcStringManager_entries(ebp) + esi + 0x10u);
		edi++;
		esi += 0x14u;
	} while (edi < (uint32_t)vcStringManager_entry_count(ebp));
	eax = 0u;
	return eax;
}

/* A text of a vcStringManager by its number: its record's offset (each record 0x14 bytes, the name in 16
   and the offset) from where its texts start. 0 for a number past its count or a record without a text. */
void vcStringManagerGetText(uint32_t manager, uint32_t number, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	eax = manager;
	ecx = vcObjectCacheData;
	esi = vcObjectCacheHandle;
	if (eax != esi)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			ebx = 0u;
			if (eax != esi)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					edx = 0u;
				else
				{
					edx = vcClassByType(eax >> 16);
					esi = eax;
					vcObjectCacheHandle = esi;
					ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
					vcObjectCacheData = ecx;
					edx = ecx;
				}
			}
			else
				edx = ecx;
		}
		else
		{
			edx = vcClassByType(eax >> 16);
			esi = eax;
			vcObjectCacheHandle = esi;
			ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ecx;
			ebx = ecx;
			edx = ecx;
		}
	}
	else
	{
		ebx = ecx;
		if (eax != esi)
		{
			if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
				edx = 0u;
			else
			{
				edx = vcClassByType(eax >> 16);
				esi = eax;
				vcObjectCacheHandle = esi;
				ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
				vcObjectCacheData = ecx;
				edx = ecx;
			}
		}
		else
			edx = ecx;
	}
	edi = number;
	if (MEM32(edx + 0x10u) <= edi)
	{
		eax = 0u;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	if (eax == esi)
	{
		edx = MEM32(ecx + 0xCu);
		eax = (edi * 5u) << 2;
		if ((int32_t)MEM32(edx + eax + 0x10u) <= -1)
		{
			eax = 0u;
			*p_eax = eax;
			*p_ecx = ecx;
			*p_edx = edx;
			return;
		}
		ecx = MEM32(ebx + 4u);
		eax = MEM32(MEM32(ebx + 0xCu) + eax + 0x10u) + ecx;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		edx = MEM32(ecx + 0xCu);
		eax = (edi * 5u) << 2;
		if ((int32_t)MEM32(edx + eax + 0x10u) <= -1)
		{
			eax = 0u;
			*p_eax = eax;
			*p_ecx = ecx;
			*p_edx = edx;
			return;
		}
		ecx = MEM32(ebx + 4u);
		eax = MEM32(MEM32(ebx + 0xCu) + eax + 0x10u) + ecx;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ecx = eax;
	edx = MEM32(ecx + 0xCu);
	eax = (edi * 5u) << 2;
	if ((int32_t)MEM32(edx + eax + 0x10u) <= -1)
	{
		eax = 0u;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	ecx = MEM32(ebx + 4u);
	eax = MEM32(MEM32(ebx + 0xCu) + eax + 0x10u) + ecx;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_edx = edx;
}

/* Resolves an object handle with vcClassByType, adds a named string (arg1) and its text (arg2) to the
   object's embedded string table, growing it with ObjectStringTableReserve when needed, and calls
   vcObjectMarkChanged. */
void ObjectAddString(uint32_t object_handle, uint32_t name, uint32_t text, uint32_t *p_eax, uint32_t *p_edx)
{
	uint8_t eax_2 = 0, ecx_2 = 0;
	uint32_t byte_count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entry_count = 0, esi = 0, handle = 0, ignored = 0, index = 0;
	uint32_t saved_eax = 0, saved_name = 0, saved_object_handle = 0;

	saved_object_handle = object_handle;
	saved_name = name;
	edi = object_handle;
	if (edi != vcObjectCacheHandle)
	{
		if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(edi >> 16);
			vcObjectCacheHandle = edi;
			ebx = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	ebp = text;
	eax = ebp;
	edx = eax + 1u;
	do
	{
		ecx_2 = MEM8(eax);
		eax++;
	} while (ecx_2 != 0u);
	esi = eax - edx + 4u;
	eax = MEM32(ebx + 0x14u);
	saved_eax = eax;
	if (MEM32(ebx + 0x10u) <= eax)
	{
		entry_count = 0xAu;
		edx = 0x324u;
		ObjectStringTableReserve(edx, ebx, entry_count);
	}
	if (MEM32(ebx) <= MEM32(ebx + 8u) + esi)
	{
		ecx = MEM32(ebx + 0x10u);
		eax = ecx - 1u;
		edx = MEM32(ebx + 0xCu) + eax * 5u * 4u + 0x10u;
		while ((int32_t)MEM32(edx) <= -1)
		{
			eax--;
			edx -= 0x14u;
		}
		edx = (((ecx - eax) * 5u) << 4) + esi + 4u;
		entry_count = 0u;
		ObjectStringTableReserve(edx, ebx, entry_count);
		edi = saved_object_handle;
	}
	edx = MEM32(ebx + 0x14u);
	eax = edx + 1u;
	if (MEM32(ebx + 0x10u) <= eax)
		eax = edx;
	else
	{
		ecx = MEM32(ebx + 0xCu) + eax * 5u * 4u + 0x10u;
		for (;;)
		{
			if ((int32_t)MEM32(ecx) > -1)
			{
				edi = saved_object_handle;
				break;
			}
			eax++;
			ecx += 0x14u;
			if (MEM32(ebx + 0x10u) <= eax)
			{
				edi = saved_object_handle;
				eax = edx;
				break;
			}
		}
	}
	if (eax <= edx)
	{
		MEM32(MEM32(ebx + 0xCu) + edx * 5u * 4u + 0x10u) = MEM32(ebx + 8u);
		MEM32(ebx + 8u) = MEM32(ebx + 8u) + esi;
	}
	else
	{
		byte_count = esi;
		edi = MEM32(MEM32(ebx + 0xCu) + eax * 5u * 4u + 0x10u);
		index = eax;
		esi = ebx;
		ObjectStringTableOpenGap(esi, index, byte_count);
		MEM32(MEM32(ebx + 0xCu) + MEM32(ebx + 0x14u) * 5u * 4u + 0x10u) = edi;
		edi = saved_object_handle;
	}
	edx = ebp;
	eax = MEM32(MEM32(ebx + 0xCu) + MEM32(ebx + 0x14u) * 5u * 4u + 0x10u) + MEM32(ebx + 4u);
	do
	{
		ecx_2 = MEM8(edx);
		edx++;
		MEM8(eax) = ecx_2;
		eax++;
	} while (ecx_2 != 0u);
	ecx = saved_name;
	edx = MEM32(ebx + 0xCu) + MEM32(ebx + 0x14u) * 5u * 4u;
	do
	{
		eax_2 = MEM8(ecx);
		ecx++;
		MEM8(edx) = eax_2;
		edx++;
	} while (eax_2 != 0u);
	edx = MEM32(ebx + 0x10u);
	eax = 0u;
	if (edx == 0u)
	{
		eax = edx;
		handle = edi;
		MEM32(ebx + 0x14u) = eax;
		x86_call(vcObjectMarkChanged_entry, 0x00111FABu, 1, handle);
		ignored = g_eax;
		edx = g_edx;
		eax = saved_eax;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	ecx = MEM32(ebx + 0xCu) + 0x10u;
	do
	{
		if (MEM32(ecx) == 0xFFFFFFFFu)
		{
			handle = edi;
			MEM32(ebx + 0x14u) = eax;
			x86_call(vcObjectMarkChanged_entry, 0x00111FABu, 1, handle);
			ignored = g_eax;
			edx = g_edx;
			eax = saved_eax;
			*p_eax = eax;
			*p_edx = edx;
			return;
		}
		eax++;
		ecx += 0x14u;
	} while (eax < MEM32(ebx + 0x10u));
	eax = edx;
	handle = edi;
	MEM32(ebx + 0x14u) = eax;
	x86_call(vcObjectMarkChanged_entry, 0x00111FABu, 1, handle);
	ignored = g_eax;
	edx = g_edx;
	eax = saved_eax;
	*p_eax = eax;
	*p_edx = edx;
}

/* Passes the string number in arg0 and the string manager at 0x23D284 to vcStringManagerGetText and
   returns the text through the out-pointers. */
void vcStringManagerGetTextById(uint32_t text_number, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t manager = 0, number = 0;

	number = text_number;
	manager = CurrentStringManager;
	vcStringManagerGetText(manager, number, p_eax, p_ecx, p_edx);
}

/* Fills the global buffer 0x23D274 with a random number string via crt_sprintf of vcRandomCosmetic
   modulo 100000, retrying with vcObjectCacheFindNamedEntryIndex until the name is unused, and returns
   the buffer. */
uint32_t vcGenerateUniqueRandomName(uint32_t search_handle)
{
	uint32_t arg2 = 0, buffer = 0, eax = 0, edx = 0, esi = 0, format = 0, ignored = 0, name = 0, object_handle = 0;
	uint32_t saved_search_handle = 0;

	saved_search_handle = search_handle;
	x86_call(vcRandomCosmetic_entry, 0x00112156u, 0);
	eax = g_eax;
	ignored = g_ecx;
	edx = x86_urem64(0u, eax, 0x186A0u);
	arg2 = edx;
	format = FormatUniqueRandomName_VA;
	buffer = RandomNameBuffer_VA;
	g_edx = edx;
	x86_call(crt_sprintf, 0x0011216Fu, 3, buffer, format, arg2);
	esi = saved_search_handle;
	name = RandomNameBuffer_VA;
	object_handle = esi;
	eax = vcObjectCacheFindNamedEntryIndex(object_handle, name);
	if (eax != 0xFFFFFFFFu)
	{
		do
		{
			x86_call(vcRandomCosmetic_entry, 0x0011218Bu, 0);
			eax = g_eax;
			ignored = g_ecx;
			edx = x86_urem64(0u, eax, 0x186A0u);
			arg2 = edx;
			format = FormatUniqueRandomName_VA;
			buffer = RandomNameBuffer_VA;
			g_edx = edx;
			x86_call(crt_sprintf, 0x001121A4u, 3, buffer, format, arg2);
			name = RandomNameBuffer_VA;
			object_handle = esi;
			eax = vcObjectCacheFindNamedEntryIndex(object_handle, name);
		} while (eax != 0xFFFFFFFFu);
	}
	eax = RandomNameBuffer_VA;
	return eax;
}

/* The vcStringManager class load: a version 0 file holds the entries one by one, each with its 16-byte
   name and, when it has one, its text (ObjectAddString); a newer one holds the counts, the table of
   entries and the whole text in one block. Sizes the table first (StringManagerInit). Hands back 1. */
uint32_t vcStringManager_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t bytes = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name = 0, object_handle = 0, ptr = 0, size = 0, text = 0, text_size = 0, to = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	MEM32(frame + 0xCu) = arg0;
	MEM32(frame + 0x10u) = arg1;
	MEM32(frame + 0x14u) = arg2;
	MEM32(frame + 0x18u) = arg3;
	MEM32(frame + 0x1Cu) = arg4;
	MEM32(frame + 0x20u) = arg5;
	MEM32(frame + 0x24u) = arg6;
	if (MEM32(frame + 0x14u) != 0u)
	{
		esi = MEM32(frame + 0x18u);
		edi = MEM32(frame + 0x10u);
		ebp = esi + 0x10u;
		to = ebp;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001122A3u, 2, file, to);
		ignored = g_edx;
		to = esi;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001122AAu, 2, file, to);
		edx = g_edx;
		ebx = MEM32(ebp);
		text_size = MEM32(esi);
		StringManagerInit(edx, ebx, esi, text_size);
		to = esi + 0x14u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001122BFu, 2, file, to);
		ignored = g_edx;
		to = esi + 8u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001122C9u, 2, file, to);
		ignored = g_edx;
		eax = MEM32(ebp);
		ebx = 0u;
		MEM32(frame + 0x18u) = 0u;
		if (eax > 0u)
		{
			do
			{
				bytes = 0x10u;
				to = MEM32(esi + 0xCu) + ebx;
				file = edi;
				x86_call(vcFileReadIfOpen_entry, 0x001122EEu, 3, file, to, bytes);
				ignored_2 = g_eax;
				ignored = g_edx;
				to = ebx + MEM32(esi + 0xCu) + 0x10u;
				file = edi;
				x86_call(vcFileReadU32_entry, 0x001122FCu, 2, file, to);
				ignored = g_edx;
				ecx = MEM32(ebp);
				ebx += 0x14u;
				eax = MEM32(frame + 0x18u) + 1u;
				MEM32(frame + 0x18u) = eax;
			} while (eax < ecx);
		}
		bytes = MEM32(esi);
		to = MEM32(esi + 4u);
		file = edi;
		x86_call(vcFileReadIfOpen_entry, 0x0011231Fu, 3, file, to, bytes);
		ignored_2 = g_eax;
		ignored = g_edx;
		eax = 1u;
		g_esp = g_esp + 0x28u;
		return eax;
	}
	ebp = MEM32(frame + 0x10u);
	to = frame;
	file = ebp;
	x86_call(vcFileReadU32_entry, 0x001121E3u, 2, file, to);
	edx = g_edx;
	ebx = MEM32(frame);
	esi = MEM32(frame + 0x18u);
	text_size = ((ebx * 5u) << 4) + 8u;
	StringManagerInit(edx, ebx, esi, text_size);
	eax = MEM32(esi + 0x10u);
	ebx = 0u;
	MEM32(frame + 0x18u) = 0u;
	if (eax <= 0u)
	{
		eax = 1u;
		g_esp = g_esp + 0x28u;
		return eax;
	}
	do
	{
		to = frame + 4u;
		file = ebp;
		x86_call(vcFileReadU32_entry, 0x0011221Bu, 2, file, to);
		ignored = g_edx;
		bytes = 0x10u;
		to = MEM32(esi + 0xCu) + ebx;
		file = ebp;
		x86_call(vcFileReadIfOpen_entry, 0x00112229u, 3, file, to, bytes);
		ignored_2 = g_eax;
		ignored = g_edx;
		if (MEM32(frame + 4u) != 0u)
		{
			to = frame + 0x14u;
			file = ebp;
			x86_call(vcFileReadU32_entry, 0x0011223Fu, 2, file, to);
			ignored = g_edx;
			edx = MEM32(frame + 0x14u);
			size = edx;
			g_edx = edx;
			x86_call(crt_malloc, 0x00112249u, 1, size);
			eax = g_eax;
			edx = g_edx;
			edi = eax;
			bytes = MEM32(frame + 0x14u);
			to = edi;
			file = ebp;
			x86_call(vcFileReadIfOpen_entry, 0x00112257u, 3, file, to, bytes);
			ignored_2 = g_eax;
			ignored = g_edx;
			text = edi;
			name = MEM32(esi + 0xCu) + ebx;
			object_handle = MEM32(frame + 0xCu);
			ObjectAddString(object_handle, name, text, &ignored_2, &edx);
			ptr = edi;
			g_edx = edx;
			x86_call(crt_free, 0x0011226Eu, 1, ptr);
			ignored_2 = g_eax;
			ignored_3 = g_ecx;
			edx = g_edx;
		}
		ecx = MEM32(esi + 0x10u);
		ebx += 0x14u;
		eax = MEM32(frame + 0x18u) + 1u;
		MEM32(frame + 0x18u) = eax;
	} while (eax < ecx);
	eax = 1u;
	g_esp = g_esp + 0x28u;
	return eax;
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
