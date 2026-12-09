/**
 *    Name:        engine/objects.c
 *    Description: the engine's object system: classes, handles, and creating, releasing, cloning and loading objects through their classes' callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Looks up a game-object handle in the vcObjectCache (vcObjectCacheHandle/vcObjectCacheData, resolved
   through vcClassByType) and writes the cached object's fields at +0x114 and +0x118 to arg1 and arg2, or
   the defaults from 0x1E64B4 and 0x1E64B0 when the handle is not a valid object. */
void vcObjectCacheResolveFields(uint32_t handle, uint32_t bounds_inset_a, uint32_t bounds_inset_b)
{
	uint32_t bounds_inset_a_2 = 0, bounds_inset_a_3 = 0, bounds_inset_b_2 = 0, bounds_inset_b_3 = 0, eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			bounds_inset_a_2 = bounds_inset_a;
			if (bounds_inset_a_2 != 0u)
				MEM32(bounds_inset_a_2) = LevelBoundsInsetA_BITS;
			bounds_inset_b_2 = bounds_inset_b;
			if (bounds_inset_b_2 != 0u)
				MEM32(bounds_inset_b_2) = LevelBoundsInsetB_BITS;
			return;
		}
		vcObjectCacheHandle = handle_2;
		eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		if (eax == 0u)
		{
			bounds_inset_a_2 = bounds_inset_a;
			if (bounds_inset_a_2 != 0u)
				MEM32(bounds_inset_a_2) = LevelBoundsInsetA_BITS;
			bounds_inset_b_2 = bounds_inset_b;
			if (bounds_inset_b_2 != 0u)
				MEM32(bounds_inset_b_2) = LevelBoundsInsetB_BITS;
			return;
		}
		bounds_inset_a_3 = bounds_inset_a;
		if (bounds_inset_a_3 != 0u)
			MEM32(bounds_inset_a_3) = MEM32(eax + 0x114u);
		bounds_inset_b_3 = bounds_inset_b;
		if (bounds_inset_b_3 == 0u)
			return;
		MEM32(bounds_inset_b_3) = MEM32(eax + 0x118u);
		return;
	}
	eax = vcObjectCacheData;
	if (eax == 0u)
	{
		bounds_inset_a_2 = bounds_inset_a;
		if (bounds_inset_a_2 != 0u)
			MEM32(bounds_inset_a_2) = LevelBoundsInsetA_BITS;
		bounds_inset_b_2 = bounds_inset_b;
		if (bounds_inset_b_2 != 0u)
			MEM32(bounds_inset_b_2) = LevelBoundsInsetB_BITS;
		return;
	}
	bounds_inset_a_3 = bounds_inset_a;
	if (bounds_inset_a_3 != 0u)
		MEM32(bounds_inset_a_3) = MEM32(eax + 0x114u);
	bounds_inset_b_3 = bounds_inset_b;
	if (bounds_inset_b_3 == 0u)
		return;
	MEM32(bounds_inset_b_3) = MEM32(eax + 0x118u);
}

/* Resolves a vcObject reference to its data pointer using the one-entry cache
   (vcObjectCacheHandle/vcObjectCacheData) and vcClassByType, returning 0 for a null or invalid
   reference. */
void vcObjectCacheResolve(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = *p_eax;
	uint32_t eax_2 = 0;

	if (eax == vcObjectCacheHandle)
	{
		eax_2 = vcObjectCacheData;
		*p_eax = eax_2;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax_2 = 0u;
		*p_eax = eax_2;
		return;
	}
	vcObjectCacheHandle = eax;
	*p_edx = vcClassByType(eax >> 16);
	eax_2 = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(*p_edx + 0x6Cu));
	vcObjectCacheData = eax_2;
	*p_eax = eax_2;
}

/* Releases the global vcObject at 0x23A258, then gets or creates a vcObject of class 0x31 by name
   (truncated at the substring 0x18F590) using vcObjectGet, vcObjectCreate and vcObjectSetName, and
   stores it back in 0x23A258. */
void vcObjectGetOrCreateByName(uint32_t name)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name_2 = 0, string = 0, substring = 0, type = 0;
	uint32_t saved_name = 0;

	g_esp = g_esp - 0x80u;
	saved_name = name;
	eax = SoundNameTable;
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x0010E225u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		SoundNameTable = 0u;
	}
	esi = saved_name;
	eax = esi;
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	if (eax == edx)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	eax = esi;
	edx = g_esp - esi;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	substring = LevelFileSuffix_VA;
	string = g_esp;
	eax = x86_call(crt_strstr, 0x0010E270u, 2, string, substring);
	if (eax != 0u)
		MEM8(eax) = 0u;
	name_2 = g_esp;
	type = 0x31u;
	eax = x86_call(vcObjectGet_entry, 0x0010E286u, 2, type, name_2);
	SoundNameTable = eax;
	if (eax == 0u)
	{
		type = 0x31u;
		x86_call(vcObjectCreate_entry, 0x0010E299u, 1, type);
		eax = g_eax;
		ignored_3 = g_edx;
		SoundNameTable = eax;
		if (eax != 0u)
		{
			name_2 = esi;
			handle = eax;
			x86_call(vcObjectSetName_entry, 0x0010E2ACu, 2, handle, name_2);
		}
	}
	g_esp = g_esp + 0x80u;
}

/* Releases each vcObject in the list at arg0 (count at +0x40) with vcObjectRelease, then zeroes the
   first 16 dwords of the list. */
uint32_t vcObjectListRelease(uint32_t list)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vc_object_list = 0;

	vc_object_list = list;
	esi = 0u;
	if (vcObjectList_count(vc_object_list) > 0)
	{
		do
		{
			handle = MEM32(vc_object_list + esi * 4u);
			x86_call(vcObjectRelease_entry, 0x0010E359u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			esi++;
		} while ((int32_t)esi < vcObjectList_count(vc_object_list));
	}
	eax = 0u;
	x86_rep_stos32(vc_object_list, 0u, 0x10u);
	return eax;
}

/* Returns the next element from the circular vcObject list at arg0 (count at +0x40, index at +0x44) and
   advances the index with wrap-around. */
uint32_t vcObjectListGetNext(uint32_t list)
{
	uint32_t eax = 0, edx = 0, next = 0, vc_object_list = 0;

	vc_object_list = list;
	next = vcObjectList_next(vc_object_list);
	edx = x86_srem64((uint32_t)((int32_t)next >> 31), next, (uint32_t)vcObjectList_count(vc_object_list));
	vcObjectList_next(vc_object_list) = next + 1u;
	eax = MEM32(vc_object_list + edx * 4u);
	return eax;
}

/* Creates a vcObject, calls SoundSlotSetObject and SoundObjectSetRange on it, then clones it arg1 times
   into the array at arg0 via vcObjectClone. */
uint32_t vcObjectListCreate(uint32_t list, uint32_t count, uint32_t snd_name, uint32_t range_min, uint32_t range_max)
{
	uint32_t eax = 0, ebx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_range = 0, min_range = 0, name = 0, snd_handle = 0, sound = 0, sound_handle = 0, type = 0, vc_object_list = 0;
	uint32_t saved_range_max = 0, saved_range_min = 0, saved_snd_name = 0, saved_count = 0, saved_list = 0;

	saved_list = list;
	saved_count = count;
	saved_snd_name = snd_name;
	saved_range_min = range_min;
	saved_range_max = range_max;
	type = 0x1Du;
	x86_call(vcObjectCreate_entry, 0x0010F67Bu, 1, type);
	eax = g_eax;
	ignored = g_edx;
	ebx = eax;
	name = saved_snd_name;
	type = 0xFu;
	eax = x86_call(vcObjectGet_entry, 0x0010F689u, 2, type, name);
	esi = eax;
	snd_handle = esi;
	sound_handle = ebx;
	SoundSlotSetObject(sound_handle, snd_handle);
	max_range = saved_range_max;
	min_range = saved_range_min;
	sound = ebx;
	SoundObjectSetRange(sound, min_range, max_range);
	handle = esi;
	x86_call(vcObjectRelease_entry, 0x0010F6A8u, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	vc_object_list = saved_list;
	edx = saved_count;
	eax = 0u;
	esi = 0u;
	vcObjectList_count(vc_object_list) = edx;
	x86_rep_stos32(vc_object_list, 0u, 0x10u);
	if ((int32_t)edx > 0)
	{
		do
		{
			handle = ebx;
			eax = x86_call(vcObjectClone_entry, 0x0010F6CDu, 1, handle);
			MEM32(vc_object_list + esi * 4u) = eax;
			eax = saved_count;
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	handle = ebx;
	vcObjectList_next(vc_object_list) = 0;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x0010F6EAu, 1, handle);
	eax = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	return eax;
}

/* Resolves arg0 through the object cache and walks the cached object's 0x14-byte entries comparing each
   entry's inline name to arg1, returning the matching index or -1. */
uint32_t vcObjectCacheFindNamedEntryIndex(uint32_t object_handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t ebx = 0, edx = 0;
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, object_handle_2 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			eax = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(object_handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
		ecx = vcObjectCacheData;
	eax = MEM32(ecx + 0x10u);
	ebp = 0u;
	if (eax == 0u)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	edi = MEM32(ecx + 0xCu);
	for (;;)
	{
		ecx = name;
		esi = edi;
		for (;;)
		{
			ebx = MEM8(ecx);
			edx = (uint8_t)ebx;
			t1 = MEM8(esi);
			carry = ebx < t1;
			if (ebx != t1)
			{
				t2 = ecx - ecx - carry;
				carry = x86_carry_sub32(ecx, ecx, carry);
				ecx = t2 + 1u - carry;
				break;
			}
			if (edx != 0u)
			{
				ebx = MEM8(ecx + 1u);
				edx = (uint8_t)ebx;
				t3 = MEM8(esi + 1u);
				carry = ebx < t3;
				if (ebx != t3)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				ecx += 2u;
				esi += 2u;
				if (edx != 0u)
					continue;
			}
			ecx = 0u;
			break;
		}
		if (ecx == 0u)
			break;
		ebp++;
		edi += 0x14u;
		if (eax <= ebp)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = ebp;
	return eax;
}

/* Resolves arg0 through the object cache and walks its 0x14-byte name entries (skipping 0xFFFFFFFF
   slots) comparing the string at the entry's offset in the pool at object+4 to arg1, returning the index
   or -1. */
uint32_t vcObjectCacheFindStringEntryIndex(uint32_t object_handle, uint32_t text)
{
	uint32_t carry = 0;
	uint8_t ebx = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, object_handle_2 = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			eax = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(object_handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	eax = 0u;
	if (MEM32(edi + 0x10u) == 0u)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	ebp = MEM32(edi + 0xCu) + 0x10u;
	do
	{
		edx = MEM32(ebp);
		if (edx != 0xFFFFFFFFu)
		{
			esi = text;
			ecx = MEM32(edi + 4u) + edx;
			for (;;)
			{
				ebx = MEM8(ecx);
				edx_2 = (uint8_t)ebx;
				t1 = MEM8(esi);
				carry = ebx < t1;
				if (ebx != t1)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				if (edx_2 != 0u)
				{
					ebx = MEM8(ecx + 1u);
					edx_2 = (uint8_t)ebx;
					t3 = MEM8(esi + 1u);
					carry = ebx < t3;
					if (ebx != t3)
					{
						t2 = ecx - ecx - carry;
						carry = x86_carry_sub32(ecx, ecx, carry);
						ecx = t2 + 1u - carry;
						break;
					}
					ecx += 2u;
					esi += 2u;
					if (edx_2 != 0u)
						continue;
				}
				ecx = 0u;
				break;
			}
			if (ecx == 0u)
				return eax;
		}
		eax++;
		ebp += 0x14u;
	} while (eax < MEM32(edi + 0x10u));
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Resolves an object handle through the vcObjectCacheHandle cache and vcClassByType and returns the data
   pointer stored at the object's offset 0x14. */
uint32_t vcObjectHandleGetData(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0x14u);
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0x14u);
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	eax = MEM32(eax + 0x14u);
	return eax;
}

/* Writes into arg2 the point arg1 scaled by the floats at 0x1BA310/0x1BA314/0x1BA318 and added to the
   object's stored position at +0x264F8, resolving the object handle from vcObjectCache; the caller walks
   arg1/arg2 with a 0xC stride, so it transforms a series of points. */
void vcObjectTransformPoint(uint32_t handle, uint32_t local_point, uint32_t world_point)
{
	uint32_t eax = 0, edx = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	stack = handle;
	eax = stack;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	stack = eax + 0x264F8u;
	vector3_2 = local_point;
	edx = stack;
	vector3 = world_point;
	t1 = x87_round((double)Vector3_z(vector3_2) * (double)TerrainGridCellSize(2));
	t2 = x87_round(x87_round((double)Vector3_x(vector3_2) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
	t3 = x87_round(x87_round((double)Vector3_y(vector3_2) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
	t4 = x87_round(t1 + FLOAT_AT(edx + 8u));
	Vector3_x(vector3) = (float)t2;
	Vector3_z(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t3;
}

/* Sets the count at +0x2651C to arg1, releasing with vcObjectRelease every object handle in the array at
   +0x2A528 from that index up (all of them when arg1 is not positive), then calls vcObjectMarkChanged. */
uint32_t vcObjectSetObjectCount(uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	ecx = handle;
	if (ecx != vcObjectCacheHandle)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			edx = vcClassByType(ecx >> 16);
			vcObjectCacheHandle = ecx;
			esi = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	count_2 = count;
	if ((int32_t)count_2 <= 0)
	{
		ebx = 0u;
		if ((int32_t)MEM32(esi + 0x2651Cu) > 0)
		{
			edi = esi + 0x2A528u;
			do
			{
				handle = MEM32(edi);
				x86_call(vcObjectRelease_entry, 0x001256DCu, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				MEM32(edi) = 0u;
				ebx++;
				edi += 4u;
			} while ((int32_t)ebx < (int32_t)MEM32(esi + 0x2651Cu));
			ecx = saved_handle;
		}
	}
	else
	{
		eax = MEM32(esi + 0x2651Cu);
		ebx = eax;
		if ((int32_t)count_2 <= (int32_t)eax)
			ebx = count_2;
		if ((int32_t)ebx < (int32_t)eax)
		{
			edi = esi + ebx * 4u + 0x2A528u;
			do
			{
				handle = MEM32(edi);
				x86_call(vcObjectRelease_entry, 0x001256A9u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				MEM32(edi) = 0u;
				ebx++;
				edi += 4u;
			} while ((int32_t)ebx < (int32_t)MEM32(esi + 0x2651Cu));
			ecx = saved_handle;
			handle = ecx;
			MEM32(esi + 0x2651Cu) = count_2;
			x86_call(vcObjectMarkChanged_entry, 0x00125703u, 1, handle);
			eax = g_eax;
			ignored_3 = g_edx;
			return eax;
		}
	}
	handle = ecx;
	MEM32(esi + 0x2651Cu) = count_2;
	x86_call(vcObjectMarkChanged_entry, 0x00125703u, 1, handle);
	eax = g_eax;
	ignored_3 = g_edx;
	return eax;
}

/* Frees the array at +0x2A7A8 with crt_free and, when arg1 is positive, allocates crt_calloc(arg1, 0x10)
   into it and stores arg1 at +0x26524. */
uint32_t vcObjectSetEntryCount(uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ptr = 0, size = 0;
	uint32_t saved_count = 0;

	saved_count = count;
	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		edx = MEM32(esi + 0x2A7A8u);
		ptr = edx;
		g_edx = edx;
		x86_call(crt_free, 0x00125767u, 1, ptr);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		edi = saved_count;
		MEM32(esi + 0x2A7A8u) = 0u;
		if ((int32_t)edi > 0)
		{
			size = 0x10u;
			count_2 = edi;
			g_edx = edx;
			x86_call(crt_calloc, 0x00125784u, 2, count_2, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi + 0x2A7A8u) = eax;
			MEM32(esi + 0x26524u) = edi;
		}
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		edx = MEM32(esi + 0x2A7A8u);
		ptr = edx;
		g_edx = edx;
		x86_call(crt_free, 0x00125767u, 1, ptr);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		edi = saved_count;
		MEM32(esi + 0x2A7A8u) = 0u;
		if ((int32_t)edi > 0)
		{
			size = 0x10u;
			count_2 = edi;
			g_edx = edx;
			x86_call(crt_calloc, 0x00125784u, 2, count_2, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi + 0x2A7A8u) = eax;
			MEM32(esi + 0x26524u) = edi;
		}
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	esi = eax;
	edx = MEM32(esi + 0x2A7A8u);
	ptr = edx;
	g_edx = edx;
	x86_call(crt_free, 0x00125767u, 1, ptr);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edi = saved_count;
	MEM32(esi + 0x2A7A8u) = 0u;
	if ((int32_t)edi > 0)
	{
		size = 0x10u;
		count_2 = edi;
		g_edx = edx;
		x86_call(crt_calloc, 0x00125784u, 2, count_2, size);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x2A7A8u) = eax;
		MEM32(esi + 0x26524u) = edi;
	}
	return eax;
}

/* Copies 0xF dwords from arg1 into arg0 with x86_rep_movs32 and calls vcObjectAddRef on the object
   pointer held at offset 0. */
uint32_t vcObjectCopyConstruct(uint32_t destination, uint32_t source)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object = 0, ui_element = 0;

	ui_element = destination;
	x86_rep_movs32(ui_element, source, 0xFu);
	object = UiElement_object(ui_element);
	x86_call(vcObjectAddRef_entry, 0x00126C5Bu, 1, object);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* Calls vcObjectRelease on the object pointer stored at arg0 and writes zero back into that field. */
void vcObjectReleaseField(uint32_t field, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, field_2 = 0, handle = 0, ignored = 0;

	field_2 = field;
	eax = MEM32(field_2);
	handle = eax;
	g_eax = eax;
	g_edx = *p_edx;
	x86_call(vcObjectRelease_entry, 0x00126C7Du, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	*p_edx = g_edx;
	MEM32(field_2) = 0u;
	*p_eax = eax;
}

/* Addrefs the new object arg1 with vcObjectAddRef, releases the object currently at *arg0 with
   vcObjectRelease, stores arg1 into *arg0 and calls vcObjectHandleGetData when it is non-null. */
uint32_t vcObjectAssignRef(uint32_t field, uint32_t object)
{
	uint32_t eax = 0, edi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0;
	uint32_t saved_field = 0;

	saved_field = field;
	object_2 = object;
	handle = object_2;
	x86_call(vcObjectAddRef_entry, 0x00126C9Cu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	edi = saved_field;
	eax = MEM32(edi);
	handle = eax;
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x00126CA8u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(edi) = object_2;
	if (object_2 != 0u)
	{
		handle = object_2;
		eax = vcObjectHandleGetData(handle);
	}
	return eax;
}

/* Caches the object from its handle through vcObjectCacheHandle and vcClassByType, allocates ebx 8-byte
   slots with crt_calloc, stores the count at +0x104 and the pointer at +0x108, copies the source array
   with x86_rep_movs32 and calls vcObjectAddRef on each entry. */
void vcObjectSetReferenceArray(uint32_t edx, uint32_t handle, uint32_t count, uint32_t source)
{
	uint32_t count_2 = 0, count_3 = 0, eax = 0, ebp = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, size = 0;
	uint32_t saved_source = 0;

	saved_source = source;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	count_2 = count;
	size = 8u;
	count_3 = count_2;
	g_edx = edx;
	x86_call(crt_calloc, 0x00133CA8u, 2, count_3, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	ebp = saved_source;
	MEM32(esi + 0x108u) = eax;
	MEM32(esi + 0x104u) = count_2;
	if (ebp != 0u)
	{
		x86_rep_movs32(eax, ebp, count_2 * 2u);
		esi = 0u;
		if ((int32_t)count_2 > 0)
		{
			do
			{
				handle = MEM32(ebp + esi * 8u);
				x86_call(vcObjectAddRef_entry, 0x00133CDAu, 1, handle);
				ignored_2 = g_eax;
				ignored = g_ecx;
				ignored_3 = g_edx;
				esi++;
			} while ((int32_t)esi < (int32_t)count_2);
		}
	}
}

/* Resolves an object with vcObjectGet(8, arg0) and, when its count at +0x104 is positive, returns the
   first element at +0x108 after vcObjectAddRef and vcObjectRelease, otherwise releases it and returns 0. */
uint32_t vcObjectGetFirstReference(uint32_t name)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, name_2 = 0, type = 0;

	name_2 = name;
	type = 8u;
	eax = x86_call(vcObjectGet_entry, 0x00133CFDu, 2, type, name_2);
	esi = eax;
	if (esi == 0u)
		return eax;
	if (esi == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if ((int32_t)MEM32(eax + 0x104u) <= 0)
		{
			handle = esi;
			x86_call(vcObjectRelease_entry, 0x00133D7Eu, 1, handle);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			eax = 0u;
			return eax;
		}
		handle = MEM32(MEM32(eax + 0x108u));
		x86_call(vcObjectAddRef_entry, 0x00133D63u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		handle = esi;
		edi = eax;
		x86_call(vcObjectRelease_entry, 0x00133D6Eu, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		eax = edi;
		return eax;
	}
	if ((esi & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		if ((int32_t)MEM32(eax + 0x104u) <= 0)
		{
			handle = esi;
			x86_call(vcObjectRelease_entry, 0x00133D7Eu, 1, handle);
			ignored_3 = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			eax = 0u;
			return eax;
		}
		handle = MEM32(MEM32(eax + 0x108u));
		x86_call(vcObjectAddRef_entry, 0x00133D63u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		handle = esi;
		edi = eax;
		x86_call(vcObjectRelease_entry, 0x00133D6Eu, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		eax = edi;
		return eax;
	}
	edx = vcClassByType(esi >> 16);
	vcObjectCacheHandle = esi;
	eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = eax;
	if ((int32_t)MEM32(eax + 0x104u) <= 0)
	{
		handle = esi;
		x86_call(vcObjectRelease_entry, 0x00133D7Eu, 1, handle);
		ignored_3 = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		eax = 0u;
		return eax;
	}
	handle = MEM32(MEM32(eax + 0x108u));
	x86_call(vcObjectAddRef_entry, 0x00133D63u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = esi;
	edi = eax;
	x86_call(vcObjectRelease_entry, 0x00133D6Eu, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	eax = edi;
	return eax;
}

/* The collect callback of a class whose object's first word is the handle of its one child: collects
   that child (vcObjectCollectChanged) and hands back the changed bits it was given with the child's. */
uint32_t vcDefault_CollectFirstChild(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, edx = 0, handle = 0, list_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edx = MEM32(object);
	list_2 = list;
	handle = edx;
	eax = x86_call(vcObjectCollectChanged_entry, 0x0013EE11u, 2, handle, list_2);
	eax |= saved_changed;
	return eax;
}

/* Sets render and texture stage states then walks the vcObject cache's child list (count at +0xC8, array
   at +0xCC, stride 0x138), drawing each entry's indexed geometry with D3DDevice_SetIndices and
   D3DDevice_DrawIndexedVertices after Matrix4x4FromRotationAndTranslation, TextureStageBind,
   TransformSetOrDefault, vcMaterialGetTexture, vcTextureGetFrameData, VertexBufferSetStream,
   VertexBufferFillPositionNormalUv and VertexBufferFillPositionColorUv. */
void vcObjectDraw(uint32_t handle, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	bool L_1412E2 = false;
	uint8_t flags = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, count = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, index = 0, index_2 = 0, left = 0, matrix = 0, normals = 0, out = 0, positions = 0, result = 0, right = 0, rotation = 0, slot = 0, stage = 0, texture = 0, time_ms = 0, translation = 0, uvs = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = handle;
	eax = MEM32(g_esp + 4u);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0xA8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0xCu) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0xCu) = eax;
		}
		ebp_2 = MEM32(g_esp + 0xCu);
	}
	else
	{
		ebp_2 = vcObjectCacheData;
		MEM32(g_esp + 0xCu) = ebp_2;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2 + 0x24u;
	eax = g_esp + 0x38u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	esi_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MEM32(g_esp + 0x2Cu) = 0u;
	out = MEM32(g_esp);
	rotation = MEM32(g_esp + 4u);
	translation = MEM32(g_esp + 8u);
	Matrix4x4FromRotationAndTranslation(out, rotation, translation);
	ecx = 3u;
	edx = 0x800u;
	g_esp = g_esp + 0xCu;
	if (vcRenderTextureStageStates(12) != 3u)
	{
		eax = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(12) = ecx;
		D3D__DirtyFlags = eax;
		D3D__TextureState(12) = ecx;
	}
	eax = 2u;
	if (vcRenderTextureStageStates(18) != 2u)
	{
		edi_2 = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(18) = eax;
		D3D__DirtyFlags = edi_2;
		D3D__TextureState(18) = eax;
	}
	if (vcRenderTextureStageStates(19) != ecx)
	{
		eax = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(19) = ecx;
		D3D__DirtyFlags = eax;
		D3D__TextureState(19) = ecx;
	}
	edx = 1u;
	if (vcRenderStates(59) != 1u)
	{
		ecx = 0x40304u;
		vcRenderStates(59) = edx;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0014124Cu, 0);
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	texture = MEM32(g_esp);
	stage = MEM32(g_esp + 4u);
	TextureStageBind(edx, texture, stage);
	eax = MEM32(ebp_2 + 0xC8u);
	g_esp = g_esp + 8u;
	MEM32(g_esp + 0x28u) = esi_2;
	if ((int32_t)esi_2 < (int32_t)eax)
	{
		MEM32(g_esp + 0x14u) = esi_2;
		MEM32(g_esp + 0x18u) = 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_ebx;
		do
		{
			ebx = MEM32(ebp_2 + 0xCCu);
			edx = MEM32(g_esp + 0x18u);
			eax = MEM32(ebx + edx);
			ebx += edx;
			if (eax == vcObjectCacheHandle)
			{
				edi_2 = vcObjectCacheData;
				MEM32(g_esp + 0x14u) = edi_2;
				L_1412E2 = true;
			}
			if (L_1412E2 || (eax != 0u && (eax & ~0xFFFFFFu) == 0u))
			{
				if (!L_1412E2)
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					MEM32(g_esp + 0x14u) = eax;
					edi_2 = eax;
				}
				L_1412E2 = false;
				if (edi_2 != 0u)
				{
					t1 = MEM8(edi_2) & 1u;
					esi_2 = MEM32(edi_2 + 0x7Cu);
					eax = MEM32(ebx + 4u);
					edx = g_esp + 0x38u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					if (t1 == 0u)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = (eax << 6) + MEM32(ebp_2 + 0xD0u);
						eax = g_esp + 0x80u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						result = MEM32(g_esp);
						left = MEM32(g_esp + 4u);
						right = MEM32(g_esp + 8u);
						MatrixMultiply4x4(result, left, right);
						ecx = g_esp + 0x84u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						matrix = MEM32(g_esp);
						TransformSetOrDefault(matrix);
						g_esp = g_esp + 0x10u;
					}
					else
					{
						matrix = MEM32(g_esp);
						TransformSetOrDefault(matrix);
						g_esp = g_esp + 4u;
						MEM32(g_esp + 0x30u) = edi_2 + 0x98u;
						MEM32(g_esp + 0x28u) = ebx + 0x130u;
					}
					eax = MEM32(ebx + 8u);
					MEM32(g_esp + 0x34u) = 0u;
					if ((int32_t)eax > 0)
					{
						ebp_2 = ebx + 0x14u;
						MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x1Cu) + ebx;
						do
						{
							eax = MEM32(ebp_2 - 4u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							handle = MEM32(g_esp);
							index = MEM32(g_esp + 4u);
							eax = vcMaterialGetTexture(handle, index);
							g_esp = g_esp + 8u;
							if (eax == 0u)
							{
								if (vcRenderTextureStageStates(16) != 3u)
								{
									eax = 3u;
									ecx = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(16) = eax;
									D3D__DirtyFlags = ecx;
									D3D__TextureState(16) = eax;
								}
							}
							else
							{
								edx = MEM32(g_esp + 0x20u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MEM32(ebp_2);
								ecx = MEM32(edx);
								edx = vcGameTime;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edx - MEM32(ebp_2 + 0x18u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								handle = MEM32(g_esp);
								time_ms = MEM32(g_esp + 4u);
								index_2 = MEM32(g_esp + 8u);
								flags = (uint8_t)MEM32(g_esp + 0xCu);
								eax = vcTextureGetFrameData(handle, time_ms, index_2, flags);
								g_esp = g_esp + 0x10u;
								if ((MEM8(eax) & 1u) == 0u)
								{
									eax = 3u;
									if (vcRenderTextureStageStates(16) != 3u)
									{
										ecx = D3D__DirtyFlags | 0x800u;
										vcRenderTextureStageStates(16) = eax;
										D3D__DirtyFlags = ecx;
										D3D__TextureState(16) = eax;
									}
								}
								else
								{
									g_esp = g_esp - 4u;
									MEM32(g_esp) = 0u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									texture = MEM32(g_esp);
									stage = MEM32(g_esp + 4u);
									TextureStageBind(edx, texture, stage);
									eax = 4u;
									g_esp = g_esp + 8u;
									if (vcRenderTextureStageStates(16) != 4u)
									{
										ecx = D3D__DirtyFlags | 0x800u;
										vcRenderTextureStageStates(16) = eax;
										D3D__DirtyFlags = ecx;
										D3D__TextureState(16) = eax;
									}
								}
							}
							if ((MEM8(edi_2) & 1u) == 0u)
							{
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MEM32(edi_2 + 0x60u);
								slot = MEM32(g_esp);
								VertexBufferSetStream(slot);
								eax = MEM32(edi_2 + 0x64u) + MEM32(esi_2);
								g_esp = g_esp + 4u;
							}
							else
							{
								edx = MEM32(esi_2);
								edi_2 = MEM32(MEM32(g_esp + 0x30u) + 0x18u);
								eax = (edx * 3u) << 2;
								ecx = MEM32(MEM32(g_esp + 0x28u)) + eax;
								if (edi_2 != 0u)
									MEM32(g_esp + 0x24u) = edi_2 + edx * 8u;
								edi_2 = MEM32(MEM32(g_esp + 0x30u) + 0x1Cu);
								if (edi_2 == 0u)
								{
									edx = MEM32(MEM32(g_esp + 0x28u) + 4u) + eax;
									eax = MEM32(g_esp + 0x24u);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = MEM32(esi_2 + 0xCu);
									count = MEM32(g_esp);
									positions = MEM32(g_esp + 4u);
									normals = MEM32(g_esp + 8u);
									uvs = MEM32(g_esp + 0xCu);
									VertexBufferFillPositionNormalUv(count, positions, normals, uvs, &eax, &ebx, &ebp_2, &esi_2, &edi_2);
									edi_2 = MEM32(g_esp + 0x24u);
									g_esp = g_esp + 0x10u;
								}
								else
								{
									eax = edi_2 + edx * 4u;
									edx = MEM32(g_esp + 0x24u);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									eax = MEM32(esi_2 + 0xCu);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									arg0 = MEM32(g_esp);
									arg1 = MEM32(g_esp + 4u);
									arg2 = MEM32(g_esp + 8u);
									arg3 = MEM32(g_esp + 0xCu);
									VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3, &eax, &ebx, &ebp_2, &esi_2, &edi_2);
									edi_2 = MEM32(g_esp + 0x24u);
									g_esp = g_esp + 0x10u;
								}
							}
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0u;
							x86_call(D3DDevice_SetIndices, 0x0014147Au, 0);
							ecx = MEM32(esi_2 + 0x10u);
							g_esp = g_esp + 8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(esi_2 + 0x14u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 5u;
							x86_call(D3DDevice_DrawIndexedVertices, 0x00141489u, 0);
							g_esp = g_esp + 0xCu;
							ecx = MEM32(ebx + 8u);
							edx = MEM32(g_esp + 0x20u) + 0x24u;
							ebp_2 += 0x24u;
							esi_2 += 0x18u;
							eax = MEM32(g_esp + 0x34u) + 1u;
							MEM32(g_esp + 0x34u) = eax;
							MEM32(g_esp + 0x20u) = edx;
						} while ((int32_t)eax < (int32_t)ecx);
						ebp_2 = MEM32(g_esp + 0x10u);
					}
				}
			}
			ecx = MEM32(ebp_2 + 0xC8u);
			esi_2 = MEM32(g_esp + 0x1Cu) + 4u;
			edx = MEM32(g_esp + 0x18u) + 0x138u;
			eax = MEM32(g_esp + 0x2Cu) + 1u;
			MEM32(g_esp + 0x2Cu) = eax;
			MEM32(g_esp + 0x1Cu) = esi_2;
			MEM32(g_esp + 0x18u) = edx;
		} while ((int32_t)eax < (int32_t)ecx);
		*p_ebx = MEM32(g_esp);
		g_esp = g_esp + 4u;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xA8u;
	g_esp = g_esp + 8u;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* For the vcObject cache's child entry at index arg1 (offset arg1*0x138 into MEM32(arg0+0xCC)), clears
   the two buffer slots at +0x130/+0x134 and, when the cached object has bit 0 of its flags set,
   allocates each as a crt_calloc array of 0xC-byte elements sized by MEM32(object+0x6Cu). */
void vcObjectEntryAllocBuffers(uint32_t object, uint32_t index)
{
	uint32_t count = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, groups = 0, ignored = 0, size = 0;

	edx = vcObjectCacheHandle;
	esi = index * 0x138u;
	groups = vcMultiSubObject_groups(object);
	eax = MEM32(esi + groups);
	esi += groups;
	ecx = 0u;
	if (eax == edx)
	{
		edi = vcObjectCacheData;
		MEM32(esi + 0x130u) = ecx;
		MEM32(esi + 0x134u) = ecx;
		if ((MEM8(edi) & 1u) != 0u)
		{
			size = 0xCu;
			count = MEM32(edi + 0x6Cu);
			g_edx = edx;
			x86_call(crt_calloc, 0x00141570u, 2, count, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi + 0x130u) = eax;
			size = 0xCu;
			count = MEM32(edi + 0x6Cu);
			g_edx = edx;
			x86_call(crt_calloc, 0x00141581u, 2, count, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi + 0x134u) = eax;
		}
		return;
	}
	if (eax == ecx || (eax & ~0xFFFFFFu) != 0u)
	{
		edi = 0u;
		MEM32(esi + 0x130u) = ecx;
		MEM32(esi + 0x134u) = ecx;
		if ((MEM8(edi) & 1u) != 0u)
		{
			size = 0xCu;
			count = MEM32(edi + 0x6Cu);
			g_edx = edx;
			x86_call(crt_calloc, 0x00141570u, 2, count, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi + 0x130u) = eax;
			size = 0xCu;
			count = MEM32(edi + 0x6Cu);
			g_edx = edx;
			x86_call(crt_calloc, 0x00141581u, 2, count, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi + 0x134u) = eax;
		}
		return;
	}
	vcObjectCacheHandle = eax;
	edx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + edx);
	vcObjectCacheData = eax;
	edi = eax;
	MEM32(esi + 0x130u) = ecx;
	MEM32(esi + 0x134u) = ecx;
	if ((MEM8(edi) & 1u) != 0u)
	{
		size = 0xCu;
		count = MEM32(edi + 0x6Cu);
		g_edx = edx;
		x86_call(crt_calloc, 0x00141570u, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x130u) = eax;
		size = 0xCu;
		count = MEM32(edi + 0x6Cu);
		g_edx = edx;
		x86_call(crt_calloc, 0x00141581u, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x134u) = eax;
	}
}

void vcObjectCacheResolveFields_entry(void)
{
	vcObjectCacheResolveFields(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void vcObjectCacheResolve_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcObjectCacheResolve(&eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcObjectGetOrCreateByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcObjectGetOrCreateByName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectListRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectListRelease(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectListGetNext_entry(void)
{
	g_eax = vcObjectListGetNext(ARG32(0));
	g_esp += 4u;
}

void vcObjectListCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectListCreate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectCacheFindNamedEntryIndex_entry(void)
{
	g_eax = vcObjectCacheFindNamedEntryIndex(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectCacheFindStringEntryIndex_entry(void)
{
	g_eax = vcObjectCacheFindStringEntryIndex(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectHandleGetData_entry(void)
{
	g_eax = vcObjectHandleGetData(ARG32(0));
	g_esp += 4u;
}

void vcObjectTransformPoint_entry(void)
{
	vcObjectTransformPoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void vcObjectSetObjectCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectSetObjectCount(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectSetEntryCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectSetEntryCount(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectCopyConstruct_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectCopyConstruct(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectReleaseField_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcObjectReleaseField(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcObjectAssignRef_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectAssignRef(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectSetReferenceArray_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcObjectSetReferenceArray(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectGetFirstReference_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectGetFirstReference(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcDefault_CollectFirstChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcDefault_CollectFirstChild(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectDraw_entry(void)
{
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	vcObjectDraw(ARG32(0), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void vcObjectEntryAllocBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcObjectEntryAllocBuffers(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
