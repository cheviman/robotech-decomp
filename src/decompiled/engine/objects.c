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
	uint32_t bounds_inset_a_2 = 0, bounds_inset_a_3 = 0, bounds_inset_b_2 = 0, bounds_inset_b_3 = 0, handle_2 = 0, record = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			bounds_inset_a_2 = bounds_inset_a;
			if (bounds_inset_a_2 != 0u)
				MEMF(bounds_inset_a_2) = LevelBoundsInsetA;
			bounds_inset_b_2 = bounds_inset_b;
			if (bounds_inset_b_2 != 0u)
				MEMF(bounds_inset_b_2) = LevelBoundsInsetB;
			return;
		}
		vcObjectCacheHandle = handle_2;
		record = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
		vcObjectCacheData = record;
		if (record == 0u)
		{
			bounds_inset_a_2 = bounds_inset_a;
			if (bounds_inset_a_2 != 0u)
				MEMF(bounds_inset_a_2) = LevelBoundsInsetA;
			bounds_inset_b_2 = bounds_inset_b;
			if (bounds_inset_b_2 != 0u)
				MEMF(bounds_inset_b_2) = LevelBoundsInsetB;
			return;
		}
		bounds_inset_a_3 = bounds_inset_a;
		if (bounds_inset_a_3 != 0u)
			MEMF(bounds_inset_a_3) = gcLevel_bounds_inset_a(record);
		bounds_inset_b_3 = bounds_inset_b;
		if (bounds_inset_b_3 == 0u)
			return;
		MEMF(bounds_inset_b_3) = gcLevel_bounds_inset_b(record);
		return;
	}
	record = vcObjectCacheData;
	if (record == 0u)
	{
		bounds_inset_a_2 = bounds_inset_a;
		if (bounds_inset_a_2 != 0u)
			MEMF(bounds_inset_a_2) = LevelBoundsInsetA;
		bounds_inset_b_2 = bounds_inset_b;
		if (bounds_inset_b_2 != 0u)
			MEMF(bounds_inset_b_2) = LevelBoundsInsetB;
		return;
	}
	bounds_inset_a_3 = bounds_inset_a;
	if (bounds_inset_a_3 != 0u)
		MEMF(bounds_inset_a_3) = gcLevel_bounds_inset_a(record);
	bounds_inset_b_3 = bounds_inset_b;
	if (bounds_inset_b_3 == 0u)
		return;
	MEMF(bounds_inset_b_3) = gcLevel_bounds_inset_b(record);
}

/* Resolves a vcObject reference to its data pointer using the one-entry cache
   (vcObjectCacheHandle/vcObjectCacheData) and vcClassByType, returning 0 for a null or invalid
   reference. */
void vcObjectCacheResolve(uint32_t *p_object_handle, uint32_t *p_edx)
{
	uint32_t object_handle = *p_object_handle;
	uint32_t record = 0, vc_object_cache_data = 0;

	if (object_handle == vcObjectCacheHandle)
	{
		record = vcObjectCacheData;
		*p_object_handle = record;
		return;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		record = 0u;
		*p_object_handle = record;
		return;
	}
	vcObjectCacheHandle = object_handle;
	*p_edx = vcClassByType(object_handle >> 16);
	vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(*p_edx));
	vcObjectCacheData = vc_object_cache_data;
	*p_object_handle = vc_object_cache_data;
}

/* Releases the global vcObject at 0x23A258, then gets or creates a vcObject of class 0x31 by name
   (truncated at the substring 0x18F590) using vcObjectGet, vcObjectCreate and vcObjectSetName, and
   stores it back in 0x23A258. */
void vcObjectGetOrCreateByName(uint32_t name)
{
	uint8_t character = 0;
	uint32_t eax = 0, edx = 0, frame = 0, name_ptr = 0, sound_name_table = 0;
	uint32_t name_3 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	name_3 = name;
	eax = SoundNameTable;
	if (eax != 0u)
	{
		vcObjectRelease(eax);
		SoundNameTable = 0u;
	}
	name_ptr = name_3;
	eax = name_ptr;
	edx = eax + 1u;
	do
	{
		character = MEM8(eax);
		eax++;
	} while (character != 0u);
	if (eax == edx)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	eax = name_ptr;
	edx = frame - name_ptr;
	do
	{
		character = MEM8(eax);
		MEM8(edx + eax) = character;
		eax++;
	} while (character != 0u);
	eax = x86_call(crt_strstr, 0x0010E270u, 2, frame, LevelFileSuffix_VA);
	if (eax != 0u)
		MEM8(eax) = 0u;
	sound_name_table = vcObjectGet(0x31u, frame);
	SoundNameTable = sound_name_table;
	if (sound_name_table == 0u)
	{
		sound_name_table = vcObjectCreate(0x31u);
		SoundNameTable = sound_name_table;
		if (sound_name_table != 0u)
			vcObjectSetName(sound_name_table, name_ptr);
	}
	g_esp = g_esp + 0x80u;
}

/* Releases each vcObject in the list at arg0 (count at +0x40) with vcObjectRelease, then zeroes the
   first 16 dwords of the list. */
uint32_t vcObjectListRelease(uint32_t list)
{
	uint32_t handle_index = 0, vc_object_list = 0;

	vc_object_list = list;
	handle_index = 0u;
	if (vcObjectList_count(vc_object_list) > 0)
	{
		do
		{
			vcObjectRelease(vcObjectList_handles(vc_object_list)[(int32_t)handle_index]);
			handle_index++;
		} while ((int32_t)handle_index < vcObjectList_count(vc_object_list));
	}
	x86_rep_stos32(vc_object_list, 0u, 0x10u);
	return 0u;
}

/* Returns the next element from the circular vcObject list at arg0 (count at +0x40, index at +0x44) and
   advances the index with wrap-around. */
uint32_t vcObjectListGetNext(uint32_t list)
{
	uint32_t handle_index = 0, next = 0, vc_object_list = 0;

	vc_object_list = list;
	next = vcObjectList_next(vc_object_list);
	handle_index = x86_srem64((uint32_t)((int32_t)next >> 31), next, (uint32_t)vcObjectList_count(vc_object_list));
	vcObjectList_next(vc_object_list) = next + 1u;
	return vcObjectList_handles(vc_object_list)[(int32_t)handle_index];
}

/* Creates a vcObject, calls SoundSlotSetObject and SoundObjectSetRange on it, then clones it arg1 times
   into the array at arg0 via vcObjectClone. */
uint32_t vcObjectListCreate(uint32_t list, uint32_t count, uint32_t snd_name, uint32_t range_min, uint32_t range_max)
{
	uint32_t clone_handle = 0, count_2 = 0, eax = 0, handle_index = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, vc_object_list = 0;
	uint32_t count_3 = 0, list_2 = 0;

	list_2 = list;
	count_3 = count;
	object_handle = vcObjectCreate(0x1Du);
	object_handle_2 = object_handle;
	object_handle = vcObjectGet(0xFu, snd_name);
	object_handle_3 = object_handle;
	SoundSlotSetObject(object_handle_2, object_handle_3);
	SoundObjectSetRange(object_handle_2, range_min, range_max);
	vcObjectRelease(object_handle_3);
	vc_object_list = list_2;
	count_2 = count_3;
	eax = 0u;
	handle_index = 0u;
	vcObjectList_count(vc_object_list) = count_2;
	x86_rep_stos32(vc_object_list, 0u, 0x10u);
	if ((int32_t)count_2 > 0)
	{
		do
		{
			clone_handle = vcObjectClone(object_handle_2);
			vcObjectList_handles(vc_object_list)[(int32_t)handle_index] = clone_handle;
			eax = count_3;
			handle_index++;
		} while ((int32_t)handle_index < (int32_t)eax);
	}
	vcObjectList_next(vc_object_list) = 0;
	g_eax = eax;
	eax = vcObjectRelease(object_handle_2);
	return eax;
}

/* Resolves arg0 through the object cache and walks the cached object's 0x14-byte entries comparing each
   entry's inline name to arg1, returning the matching index or -1. */
uint32_t vcObjectCacheFindNamedEntryIndex(uint32_t object_handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t name_char = 0, name_char_2 = 0;
	uint32_t ecx = 0, entry_count = 0, entry_name_ptr = 0, entry_ptr = 0, i = 0, vc_string_manager = 0, vc_string_manager_2 = 0, vc_string_manager_handle = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	vc_string_manager_handle = object_handle;
	if (vc_string_manager_handle != vcObjectCacheHandle)
	{
		if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
			vc_string_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_string_manager_handle;
			vc_string_manager = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_string_manager_handle >> 16)));
			vcObjectCacheData = vc_string_manager;
			vc_string_manager_2 = vc_string_manager;
		}
	}
	else
		vc_string_manager_2 = vcObjectCacheData;
	entry_count = vcStringManager_entry_count(vc_string_manager_2);
	i = 0u;
	if (entry_count == 0u)
	{
		entry_count = 0xFFFFFFFFu;
		return entry_count;
	}
	entry_ptr = vcStringManager_entries(vc_string_manager_2);
	for (;;)
	{
		ecx = name;
		entry_name_ptr = entry_ptr;
		for (;;)
		{
			name_char = MEM8(ecx);
			name_char_2 = (uint8_t)name_char;
			t1 = MEM8(entry_name_ptr);
			carry = name_char < t1;
			if (name_char != t1)
			{
				t2 = ecx - ecx - carry;
				carry = x86_carry_sub32(ecx, ecx, carry);
				ecx = t2 + 1u - carry;
				break;
			}
			if (name_char_2 != 0u)
			{
				name_char = MEM8(ecx + 1u);
				name_char_2 = (uint8_t)name_char;
				t3 = MEM8(entry_name_ptr + 1u);
				carry = name_char < t3;
				if (name_char != t3)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				ecx += 2u;
				entry_name_ptr += 2u;
				if (name_char_2 != 0u)
					continue;
			}
			ecx = 0u;
			break;
		}
		if (ecx == 0u)
			break;
		i++;
		entry_ptr += 0x14u;
		if (entry_count <= i)
		{
			entry_count = 0xFFFFFFFFu;
			return entry_count;
		}
	}
	return i;
}

/* Resolves arg0 through the object cache and walks its 0x14-byte name entries (skipping 0xFFFFFFFF
   slots) comparing the string at the entry's offset in the pool at object+4 to arg1, returning the index
   or -1. */
uint32_t vcObjectCacheFindStringEntryIndex(uint32_t object_handle, uint32_t text)
{
	uint32_t carry = 0;
	uint8_t entry_char = 0, entry_char_copy = 0;
	uint32_t ecx = 0, entry_offset_ptr = 0, i = 0, text_offset = 0, text_ptr = 0, vc_string_manager = 0, vc_string_manager_2 = 0, vc_string_manager_handle = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	vc_string_manager_handle = object_handle;
	if (vc_string_manager_handle != vcObjectCacheHandle)
	{
		if (vc_string_manager_handle == 0u || (vc_string_manager_handle & ~0xFFFFFFu) != 0u)
			vc_string_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_string_manager_handle;
			vc_string_manager = MEM32((vc_string_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_string_manager_handle >> 16)));
			vcObjectCacheData = vc_string_manager;
			vc_string_manager_2 = vc_string_manager;
		}
	}
	else
		vc_string_manager_2 = vcObjectCacheData;
	i = 0u;
	if ((uint32_t)vcStringManager_entry_count(vc_string_manager_2) == 0u)
	{
		i = 0xFFFFFFFFu;
		return i;
	}
	entry_offset_ptr = vcStringManager_entries(vc_string_manager_2) + 0x10u;
	do
	{
		text_offset = MEM32(entry_offset_ptr);
		if (text_offset != 0xFFFFFFFFu)
		{
			text_ptr = text;
			ecx = vcStringManager_text(vc_string_manager_2) + text_offset;
			for (;;)
			{
				entry_char = MEM8(ecx);
				entry_char_copy = (uint8_t)entry_char;
				t1 = MEM8(text_ptr);
				carry = entry_char < t1;
				if (entry_char != t1)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				if (entry_char_copy != 0u)
				{
					entry_char = MEM8(ecx + 1u);
					entry_char_copy = (uint8_t)entry_char;
					t3 = MEM8(text_ptr + 1u);
					carry = entry_char < t3;
					if (entry_char != t3)
					{
						t2 = ecx - ecx - carry;
						carry = x86_carry_sub32(ecx, ecx, carry);
						ecx = t2 + 1u - carry;
						break;
					}
					ecx += 2u;
					text_ptr += 2u;
					if (entry_char_copy != 0u)
						continue;
				}
				ecx = 0u;
				break;
			}
			if (ecx == 0u)
				return i;
		}
		i++;
		entry_offset_ptr += 0x14u;
	} while (i < (uint32_t)vcStringManager_entry_count(vc_string_manager_2));
	i = 0xFFFFFFFFu;
	return i;
}

/* Resolves an object handle through the vcObjectCacheHandle cache and vcClassByType and returns the data
   pointer stored at the object's offset 0x14. */
uint32_t vcObjectHandleGetData(uint32_t handle)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + 0x14u);
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return MEM32(0x14u);
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return MEM32(vc_object_cache_data + 0x14u);
}

/* Writes into arg2 the point arg1 scaled by the floats at 0x1BA310/0x1BA314/0x1BA318 and added to the
   object's stored position at +0x264F8, resolving the object handle from vcObjectCache; the caller walks
   arg1/arg2 with a 0xC stride, so it transforms a series of points. */
void vcObjectTransformPoint(uint32_t handle, uint32_t local_point, uint32_t world_point)
{
	uint32_t handle_2 = 0, position_ptr = 0, record = 0, vector3 = 0, vector3_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			record = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			record = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = record;
		}
	}
	else
		record = vcObjectCacheData;
	vector3_2 = local_point;
	position_ptr = record + 0x264F8u;
	vector3 = world_point;
	t1 = x87_round((double)Vector3_z(vector3_2) * (double)TerrainGridCellSize(2));
	t2 = x87_round(x87_round((double)Vector3_x(vector3_2) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(position_ptr));
	t3 = x87_round(x87_round((double)Vector3_y(vector3_2) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(position_ptr));
	t4 = x87_round(t1 + (double)Vector3_z(position_ptr));
	Vector3_x(vector3) = (float)t2;
	Vector3_z(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t3;
}

/* Sets the count at +0x2651C to arg1, releasing with vcObjectRelease every object handle in the array at
   +0x2A528 from that index up (all of them when arg1 is not positive), then calls vcObjectMarkChanged. */
uint32_t vcObjectSetObjectCount(uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, i = 0, mesh_count = 0, object_handle = 0, record = 0, slot_ptr = 0, vc_class = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	object_handle = handle;
	if (object_handle != vcObjectCacheHandle)
	{
		if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
			record = 0u;
		else
		{
			vc_class = vcClassByType(object_handle >> 16);
			vcObjectCacheHandle = object_handle;
			record = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = record;
		}
	}
	else
		record = vcObjectCacheData;
	count_2 = count;
	if ((int32_t)count_2 <= 0)
	{
		i = 0u;
		if (vcTerrain_mesh_count(record) > 0)
		{
			slot_ptr = record + 0x2A528u;
			do
			{
				vcObjectRelease(MEM32(slot_ptr));
				MEM32(slot_ptr) = 0u;
				i++;
				slot_ptr += 4u;
			} while ((int32_t)i < vcTerrain_mesh_count(record));
			object_handle = handle_2;
		}
	}
	else
	{
		mesh_count = vcTerrain_mesh_count(record);
		i = mesh_count;
		if ((int32_t)count_2 <= (int32_t)mesh_count)
			i = count_2;
		if ((int32_t)i < (int32_t)mesh_count)
		{
			slot_ptr = record + i * 4u + 0x2A528u;
			do
			{
				vcObjectRelease(MEM32(slot_ptr));
				MEM32(slot_ptr) = 0u;
				i++;
				slot_ptr += 4u;
			} while ((int32_t)i < vcTerrain_mesh_count(record));
			object_handle = handle_2;
			vcTerrain_mesh_count(record) = count_2;
			x86_call(vcObjectMarkChanged_entry, 0x00125703u, 1, object_handle);
			eax = g_eax;
			return eax;
		}
	}
	vcTerrain_mesh_count(record) = count_2;
	x86_call(vcObjectMarkChanged_entry, 0x00125703u, 1, object_handle);
	eax = g_eax;
	return eax;
}

/* Frees the array at +0x2A7A8 with crt_free and, when arg1 is positive, allocates crt_calloc(arg1, 0x10)
   into it and stores arg1 at +0x26524. */
uint32_t vcObjectSetEntryCount(uint32_t handle, uint32_t count)
{
	uint32_t count_3 = 0, eax = 0, edx = 0, handle_2 = 0, record = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		record = vcObjectCacheData;
		edx = vcTerrain_cells(record);
		g_edx = edx;
		x86_call(crt_free, 0x00125767u, 1, edx);
		eax = g_eax;
		edx = g_edx;
		count_3 = count;
		vcTerrain_cells(record) = 0u;
		if ((int32_t)count_3 > 0)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x00125784u, 2, count_3, 0x10u);
			eax = g_eax;
			vcTerrain_cells(record) = eax;
			vcTerrain_cell_count(record) = count_3;
		}
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		record = 0u;
		edx = vcTerrain_cells(record);
		g_edx = edx;
		x86_call(crt_free, 0x00125767u, 1, edx);
		eax = g_eax;
		edx = g_edx;
		count_3 = count;
		vcTerrain_cells(record) = 0u;
		if ((int32_t)count_3 > 0)
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x00125784u, 2, count_3, 0x10u);
			eax = g_eax;
			vcTerrain_cells(record) = eax;
			vcTerrain_cell_count(record) = count_3;
		}
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	record = vc_object_cache_data;
	edx = vcTerrain_cells(record);
	g_edx = edx;
	x86_call(crt_free, 0x00125767u, 1, edx);
	eax = g_eax;
	edx = g_edx;
	count_3 = count;
	vcTerrain_cells(record) = 0u;
	if ((int32_t)count_3 > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x00125784u, 2, count_3, 0x10u);
		eax = g_eax;
		vcTerrain_cells(record) = eax;
		vcTerrain_cell_count(record) = count_3;
	}
	return eax;
}

/* Copies 0xF dwords from arg1 into arg0 with x86_rep_movs32 and calls vcObjectAddRef on the object
   pointer held at offset 0. */
uint32_t vcObjectCopyConstruct(uint32_t destination, uint32_t source)
{
	uint32_t object_handle = 0, ui_element = 0;

	ui_element = destination;
	x86_rep_movs32(ui_element, source, 0xFu);
	object_handle = vcObjectAddRef(UiElement_object(ui_element));
	return object_handle;
}

/* Calls vcObjectRelease on the object pointer stored at arg0 and writes zero back into that field. */
void vcObjectReleaseField(uint32_t field, uint32_t *p_references, uint32_t *p_edx)
{
	uint32_t eax = 0, field_2 = 0;

	field_2 = field;
	eax = MEM32(field_2);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	MEM32(field_2) = 0u;
	*p_references = eax;
}

/* Addrefs the new object arg1 with vcObjectAddRef, releases the object currently at *arg0 with
   vcObjectRelease, stores arg1 into *arg0 and calls vcObjectHandleGetData when it is non-null. */
uint32_t vcObjectAssignRef(uint32_t field, uint32_t object)
{
	uint32_t eax = 0, field_ptr = 0, object_2 = 0;
	uint32_t field_2 = 0;

	field_2 = field;
	object_2 = object;
	vcObjectAddRef(object_2);
	field_ptr = field_2;
	eax = MEM32(field_ptr);
	g_eax = eax;
	eax = vcObjectRelease(eax);
	MEM32(field_ptr) = object_2;
	if (object_2 != 0u)
		eax = vcObjectHandleGetData(object_2);
	return eax;
}

/* Caches the object from its handle through vcObjectCacheHandle and vcClassByType, allocates ebx 8-byte
   slots with crt_calloc, stores the count at +0x104 and the pointer at +0x108, copies the source array
   with x86_rep_movs32 and calls vcObjectAddRef on each entry. */
void vcObjectSetReferenceArray(uint32_t edx, uint32_t handle, uint32_t count, uint32_t source)
{
	uint32_t count_2 = 0, handle_2 = 0, i = 0, record = 0, references = 0, source_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			record = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_object_cache_data;
			record = vc_object_cache_data;
		}
	}
	else
		record = vcObjectCacheData;
	count_2 = count;
	g_edx = edx;
	x86_call(crt_calloc, 0x00133CA8u, 2, count_2, 8u);
	references = g_eax;
	source_2 = source;
	vcSceneExport_objects(record) = references;
	vcSceneExport_object_count(record) = count_2;
	if (source_2 != 0u)
	{
		x86_rep_movs32(references, source_2, count_2 * 2u);
		i = 0u;
		if ((int32_t)count_2 > 0)
		{
			do
			{
				vcObjectAddRef(MEM32(source_2 + i * 8u));
				i++;
			} while ((int32_t)i < (int32_t)count_2);
		}
	}
}

/* Resolves an object with vcObjectGet(8, arg0) and, when its count at +0x104 is positive, returns the
   first element at +0x108 after vcObjectAddRef and vcObjectRelease, otherwise releases it and returns 0. */
uint32_t vcObjectGetFirstReference(uint32_t name)
{
	uint32_t name_2 = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, record = 0, vc_class = 0;

	name_2 = name;
	object_handle = vcObjectGet(8u, name_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	if (object_handle_2 == vcObjectCacheHandle)
	{
		record = vcObjectCacheData;
		if (vcSceneExport_object_count(record) <= 0)
		{
			vcObjectRelease(object_handle_2);
			record = 0u;
			return record;
		}
		object_handle = vcObjectAddRef(vcSceneExportEntry_object(vcSceneExport_objects(record)));
		object_handle_3 = object_handle;
		vcObjectRelease(object_handle_2);
		return object_handle_3;
	}
	if ((object_handle_2 & ~0xFFFFFFu) != 0u)
	{
		record = 0u;
		if (vcSceneExport_object_count(record) <= 0)
		{
			vcObjectRelease(object_handle_2);
			record = 0u;
			return record;
		}
		object_handle = vcObjectAddRef(vcSceneExportEntry_object(vcSceneExport_objects(record)));
		object_handle_3 = object_handle;
		vcObjectRelease(object_handle_2);
		return object_handle_3;
	}
	vc_class = vcClassByType(object_handle_2 >> 16);
	vcObjectCacheHandle = object_handle_2;
	record = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = record;
	if (vcSceneExport_object_count(record) <= 0)
	{
		vcObjectRelease(object_handle_2);
		record = 0u;
		return record;
	}
	object_handle = vcObjectAddRef(vcSceneExportEntry_object(vcSceneExport_objects(record)));
	object_handle_3 = object_handle;
	vcObjectRelease(object_handle_2);
	return object_handle_3;
}

/* The collect callback of a class whose object's first word is the handle of its one child: collects
   that child (vcObjectCollectChanged) and hands back the changed bits it was given with the child's. */
uint32_t vcDefault_CollectFirstChild(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t child_changed = 0, child_handle = 0;

	child_handle = MEM32(object);
	child_changed = vcObjectCollectChanged(child_handle, list);
	child_changed |= changed;
	return child_changed;
}

typedef volatile struct
{
	uint32_t at_0[10];
} vcObjectDraw_Locals;

/* Sets render and texture stage states then walks the vcObject cache's child list (count at +0xC8, array
   at +0xCC, stride 0x138), drawing each entry's indexed geometry with D3DDevice_SetIndices and
   D3DDevice_DrawIndexedVertices after Matrix4x4FromRotationAndTranslation, TextureStageBind,
   TransformSetOrDefault, vcMaterialGetTexture, vcTextureGetFrameData, VertexBufferSetStream,
   VertexBufferFillPositionNormalUv and VertexBufferFillPositionColorUv. */
void vcObjectDraw(uint32_t handle)
{
	vcObjectDraw_Locals *local = NULL;
	bool L_1412E2 = false;
	uint8_t flags = 0;
	uint32_t bone = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, d3_d_dirty_flags_3 = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, element_count = 0, element_count_2 = 0, esi = 0, frame = 0, frame_data = 0, handle_2 = 0, sub_object_ptr = 0, texture = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack_BC = 0;

	g_esp = g_esp - 0xA8u;
	frame = g_esp;
	local = (vcObjectDraw_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			local->at_0[0] = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			local->at_0[0] = vc_object_cache_data;
		}
		ebp = local->at_0[0];
	}
	else
	{
		ebp = vcObjectCacheData;
		local->at_0[0] = ebp;
	}
	esi = 0u;
	local->at_0[5] = 0u;
	Matrix4x4FromRotationAndTranslation(frame + 0x28u, ebp, ebp + 0x24u);
	ecx = 3u;
	edx = 0x800u;
	if (vcRenderTextureStageStates(12) != 3u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(12) = ecx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(12) = ecx;
	}
	eax = 2u;
	if (vcRenderTextureStageStates(18) != 2u)
	{
		d3_d_dirty_flags_3 = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(18) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_3;
		D3D__TextureState(18) = eax;
	}
	if (vcRenderTextureStageStates(19) != ecx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | edx;
		vcRenderTextureStageStates(19) = ecx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(19) = ecx;
	}
	edx = 1u;
	if (vcRenderStates(59) != 1u)
	{
		vcRenderStates(59) = edx;
		g_ecx = 0x40304u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0014124Cu, 0);
	}
	TextureStageBind(edx, esi, esi);
	eax = MEM32(ebp + 0xC8u);
	local->at_0[7] = esi;
	if ((int32_t)eax <= (int32_t)esi)
	{
		g_esp = g_esp + 0xA8u;
		return;
	}
	local->at_0[2] = esi;
	local->at_0[3] = 0x1Cu;
	do
	{
		sub_object_ptr = MEM32(ebp + 0xCCu);
		edx = local->at_0[2];
		vc_object_cache_handle = MEM32(sub_object_ptr + edx);
		sub_object_ptr += edx;
		if (vc_object_cache_handle == vcObjectCacheHandle)
		{
			edi = vcObjectCacheData;
			local->at_0[1] = edi;
			L_1412E2 = true;
		}
		if (L_1412E2 || (vc_object_cache_handle != 0u && (vc_object_cache_handle & ~0xFFFFFFu) == 0u))
		{
			if (!L_1412E2)
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = vc_object_cache_data;
				local->at_0[1] = vc_object_cache_data;
				edi = vc_object_cache_data;
			}
			L_1412E2 = false;
			if (edi != 0u)
			{
				esi = MEM32(edi + 0x7Cu);
				bone = vcMultiSubGroup_bone(sub_object_ptr);
				stack_BC = frame + 0x28u;
				if ((MEM8(edi) & 1u) == 0u)
				{
					MatrixMultiply4x4(frame + 0x68u, (bone << 6) + MEM32(ebp + 0xD0u), stack_BC);
					TransformSetOrDefault(frame + 0x68u);
				}
				else
				{
					TransformSetOrDefault(stack_BC);
					local->at_0[8] = edi + 0x98u;
					local->at_0[6] = sub_object_ptr + 0x130u;
				}
				element_count = vcMultiSubGroup_element_count(sub_object_ptr);
				local->at_0[9] = 0u;
				if ((int32_t)element_count > 0)
				{
					ebp = sub_object_ptr + 0x14u;
					local->at_0[4] = local->at_0[3] + sub_object_ptr;
					do
					{
						texture = vcMaterialGetTexture(MEM32(ebp - 4u), 0u);
						if (texture == 0u)
						{
							if (vcRenderTextureStageStates(16) != 3u)
							{
								eax = 3u;
								d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(16) = eax;
								D3D__DirtyFlags = d3_d_dirty_flags_2;
								D3D__TextureState(16) = eax;
							}
						}
						else
						{
							flags = (uint8_t)MEM32(ebp);
							frame_data = vcTextureGetFrameData(texture, vcGameTime - MEM32(ebp + 0x18u), MEM32(local->at_0[4]), flags);
							if ((MEM8(frame_data) & 1u) == 0u)
							{
								eax = 3u;
								if (vcRenderTextureStageStates(16) != 3u)
								{
									d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(16) = eax;
									D3D__DirtyFlags = d3_d_dirty_flags_2;
									D3D__TextureState(16) = eax;
								}
							}
							else
							{
								TextureStageBind(edx, frame_data, 0u);
								eax = 4u;
								if (vcRenderTextureStageStates(16) != 4u)
								{
									d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(16) = eax;
									D3D__DirtyFlags = d3_d_dirty_flags_2;
									D3D__TextureState(16) = eax;
								}
							}
						}
						if ((MEM8(edi) & 1u) == 0u)
						{
							VertexBufferSetStream(MEM32(edi + 0x60u));
							eax = MEM32(edi + 0x64u) + MEM32(esi);
						}
						else
						{
							edx = MEM32(esi);
							edi = MEM32(local->at_0[8] + 0x18u);
							eax = (edx * 3u) << 2;
							ecx = MEM32(local->at_0[6]) + eax;
							if (edi != 0u)
								local->at_0[5] = edi + edx * 8u;
							edi = MEM32(local->at_0[8] + 0x1Cu);
							if (edi == 0u)
							{
								eax = VertexBufferFillPositionNormalUv(MEM32(esi + 0xCu), ecx, MEM32(local->at_0[6] + 4u) + eax, local->at_0[5]);
								edi = local->at_0[1];
							}
							else
							{
								eax = VertexBufferFillPositionColorUv(MEM32(esi + 0xCu), ecx, local->at_0[5], edi + edx * 4u);
								edi = local->at_0[1];
							}
						}
						x86_call(D3DDevice_SetIndices, 0x0014147Au, 2, 0u, eax);
						x86_call(D3DDevice_DrawIndexedVertices, 0x00141489u, 3, 5u, MEM32(esi + 0x10u), MEM32(esi + 0x14u));
						element_count_2 = vcMultiSubGroup_element_count(sub_object_ptr);
						edx = local->at_0[4] + 0x24u;
						ebp += 0x24u;
						esi += 0x18u;
						eax = local->at_0[9] + 1u;
						local->at_0[9] = eax;
						local->at_0[4] = edx;
					} while ((int32_t)eax < (int32_t)element_count_2);
					ebp = local->at_0[0];
				}
			}
		}
		ecx = MEM32(ebp + 0xC8u);
		esi = local->at_0[3] + 4u;
		edx = local->at_0[2] + 0x138u;
		eax = local->at_0[7] + 1u;
		local->at_0[7] = eax;
		local->at_0[3] = esi;
		local->at_0[2] = edx;
	} while ((int32_t)eax < (int32_t)ecx);
	g_esp = g_esp + 0xA8u;
}

/* For the vcObject cache's child entry at index arg1 (offset arg1*0x138 into MEM32(arg0+0xCC)), clears
   the two buffer slots at +0x130/+0x134 and, when the cached object has bit 0 of its flags set,
   allocates each as a crt_calloc array of 0xC-byte elements sized by MEM32(object+0x6Cu). */
void vcObjectEntryAllocBuffers(uint32_t object, uint32_t index)
{
	uint32_t ecx = 0, groups = 0, skinned_normals = 0, skinned_positions = 0, sub_object_ptr = 0, vc_instance = 0, vc_model = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	vc_instance = vcObjectCacheHandle;
	sub_object_ptr = index * 0x138u;
	groups = vcMultiSubObject_groups(object);
	vc_object_cache_handle = MEM32(sub_object_ptr + groups);
	sub_object_ptr += groups;
	ecx = 0u;
	if (vc_object_cache_handle == vc_instance)
	{
		vc_model = vcObjectCacheData;
		vcMultiSubGroup_skinned_positions(sub_object_ptr) = ecx;
		vcMultiSubGroup_skinned_normals(sub_object_ptr) = ecx;
		if ((vcMesh_flags(vc_model) & 1u) != 0u)
		{
			g_edx = vc_instance;
			x86_call(crt_calloc, 0x00141570u, 2, vcMesh_vertex_count(vc_model), 0xCu);
			skinned_positions = g_eax;
			vc_instance = g_edx;
			vcMultiSubGroup_skinned_positions(sub_object_ptr) = skinned_positions;
			g_edx = vc_instance;
			x86_call(crt_calloc, 0x00141581u, 2, vcMesh_vertex_count(vc_model), 0xCu);
			skinned_normals = g_eax;
			vcMultiSubGroup_skinned_normals(sub_object_ptr) = skinned_normals;
		}
		return;
	}
	if (vc_object_cache_handle == ecx || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		vc_model = 0u;
		vcMultiSubGroup_skinned_positions(sub_object_ptr) = ecx;
		vcMultiSubGroup_skinned_normals(sub_object_ptr) = ecx;
		if ((vcMesh_flags(vc_model) & 1u) != 0u)
		{
			g_edx = vc_instance;
			x86_call(crt_calloc, 0x00141570u, 2, vcMesh_vertex_count(vc_model), 0xCu);
			skinned_positions = g_eax;
			vc_instance = g_edx;
			vcMultiSubGroup_skinned_positions(sub_object_ptr) = skinned_positions;
			g_edx = vc_instance;
			x86_call(crt_calloc, 0x00141581u, 2, vcMesh_vertex_count(vc_model), 0xCu);
			skinned_normals = g_eax;
			vcMultiSubGroup_skinned_normals(sub_object_ptr) = skinned_normals;
		}
		return;
	}
	vcObjectCacheHandle = vc_object_cache_handle;
	vc_instance = vcClass_instances(vcClassByType(vc_object_cache_handle >> 16));
	vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vc_instance);
	vcObjectCacheData = vc_object_cache_data;
	vc_model = vc_object_cache_data;
	vcMultiSubGroup_skinned_positions(sub_object_ptr) = ecx;
	vcMultiSubGroup_skinned_normals(sub_object_ptr) = ecx;
	if ((vcMesh_flags(vc_model) & 1u) != 0u)
	{
		g_edx = vc_instance;
		x86_call(crt_calloc, 0x00141570u, 2, vcMesh_vertex_count(vc_model), 0xCu);
		skinned_positions = g_eax;
		vc_instance = g_edx;
		vcMultiSubGroup_skinned_positions(sub_object_ptr) = skinned_positions;
		g_edx = vc_instance;
		x86_call(crt_calloc, 0x00141581u, 2, vcMesh_vertex_count(vc_model), 0xCu);
		skinned_normals = g_eax;
		vcMultiSubGroup_skinned_normals(sub_object_ptr) = skinned_normals;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcObjectDraw(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
