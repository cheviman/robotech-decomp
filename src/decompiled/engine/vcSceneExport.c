/**
 *    Name:        engine/vcSceneExport.c
 *    Description: the engine's vcSceneExport class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcSceneExport class create: a zeroed record of 0x10C bytes: a header block, a count (+0x104) and
   the array of its objects (+0x108). */
uint32_t vcSceneExport_Create(uint32_t edx)
{
	uint32_t vc_scene_export = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x00133AFCu, 2, 1u, 0x10Cu);
	vc_scene_export = g_eax;
	return vc_scene_export;
}

/* The vcSceneExport class destroy: lets go of each object in its list (+0x108, count at +0x104), frees
   the list and the record. */
uint32_t vcSceneExport_Destroy(uint32_t object)
{
	uint32_t export_entries = 0, free_result = 0, i = 0, vc_scene_export = 0;

	vc_scene_export = object;
	i = 0u;
	if (vcSceneExport_object_count(vc_scene_export) > 0)
	{
		do
		{
			vcObjectRelease(MEM32(vcSceneExport_objects(vc_scene_export) + i * 8u));
			i++;
		} while ((int32_t)i < vcSceneExport_object_count(vc_scene_export));
	}
	export_entries = vcSceneExport_objects(vc_scene_export);
	g_edx = export_entries;
	x86_call(crt_free, 0x00133B3Bu, 1, export_entries);
	export_entries = g_edx;
	g_edx = export_entries;
	x86_call(crt_free, 0x00133B41u, 1, vc_scene_export);
	free_result = g_eax;
	return free_result;
}

/* The vcSceneExport class collect: collects each object of its list and hands back the changed bits with
   theirs. */
uint32_t vcSceneExport_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, export_entry = 0, i = 0, vc_scene_export = 0;

	vc_scene_export = object;
	i = 0u;
	export_entry = vcSceneExport_objects(vc_scene_export);
	if (vcSceneExport_object_count(vc_scene_export) <= 0)
		return changed;
	changed_bits = changed;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(export_entry), list);
		changed_bits |= changed_2;
		i++;
		export_entry += 8u;
	} while ((int32_t)i < vcSceneExport_object_count(vc_scene_export));
	return changed_bits;
}

/* The vcSceneExport size in bytes: 0x10C and 8 for each object of its list, plus the objects sizes when
   asked with the children. */
uint32_t vcSceneExport_GetSize(uint32_t object, uint32_t what)
{
	uint32_t i = 0, object_count = 0, size = 0, total_size = 0, vc_scene_export = 0, what_2 = 0;

	what_2 = what;
	vc_scene_export = object;
	object_count = vcSceneExport_object_count(vc_scene_export);
	total_size = object_count * 8u + 0x10Cu;
	if (what_2 != 0u)
	{
		i = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				size = vcObjectGetSize(MEM32(vcSceneExport_objects(vc_scene_export) + i * 8u), what_2);
				total_size += size;
				i++;
			} while ((int32_t)i < vcSceneExport_object_count(vc_scene_export));
		}
	}
	return total_size;
}

/* The vcSceneExport class reload: skips its 0x108 bytes of header, then reloads each object of its list
   (vcObjectReload), skipping the 4 bytes that follow each. Hands back 1. */
uint32_t vcSceneExport_Reload(uint32_t file, uint32_t object)
{
	uint32_t export_entry = 0, file_2 = 0, i = 0, vc_scene_export = 0;

	file_2 = file;
	vcFileSkip(file_2, 0x108u);
	vc_scene_export = object;
	export_entry = vcSceneExport_objects(vc_scene_export);
	i = 0u;
	if (vcSceneExport_object_count(vc_scene_export) > 0)
	{
		do
		{
			vcObjectReload(file_2, MEM32(export_entry));
			vcFileSkip(file_2, 4u);
			i++;
			export_entry += 8u;
		} while ((int32_t)i < vcSceneExport_object_count(vc_scene_export));
	}
	return 1u;
}

/* The vcSceneExport class copy: fills the new record from the given one, makes room for as many entries,
   and clones each object of the list (vcObjectClone) with the same name and the same second word. Hands
   back the new record. */
uint32_t vcSceneExport_Copy(uint32_t handle, uint32_t source)
{
	uint32_t entry_handle = 0, entry_offset = 0, i = 0, new_entry = 0, new_export = 0, object = 0, object_count = 0, object_name = 0, result_export = 0, source_entry = 0, vc_class = 0, vc_scene_export = 0, vc_scene_export_handle = 0;
	uint32_t i_2 = 0;

	vc_scene_export_handle = handle;
	if (vc_scene_export_handle != vcObjectCacheHandle)
	{
		if (vc_scene_export_handle == 0u || (vc_scene_export_handle & ~0xFFFFFFu) != 0u)
			new_export = 0u;
		else
		{
			vc_class = vcClassByType(vc_scene_export_handle >> 16);
			vcObjectCacheHandle = vc_scene_export_handle;
			new_export = MEM32((vc_scene_export_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = new_export;
		}
	}
	else
		new_export = vcObjectCacheData;
	vc_scene_export = source;
	x86_rep_movs32(new_export, vc_scene_export, 0x41u);
	vcSceneExport_object_count(new_export) = vcSceneExport_object_count(vc_scene_export);
	object_count = vcSceneExport_object_count(vc_scene_export);
	vcObjectSetReferenceArray(object_count, vc_scene_export_handle, object_count, 0u);
	i = 0u;
	i_2 = 0u;
	if (vcSceneExport_object_count(vc_scene_export) <= 0)
	{
		result_export = new_export;
		return result_export;
	}
	do
	{
		entry_offset = i * 8u;
		source_entry = vcSceneExport_objects(vc_scene_export) + entry_offset;
		new_entry = vcSceneExport_objects(new_export) + entry_offset;
		entry_handle = vcSceneExportEntry_object(source_entry);
		if (entry_handle != 0u)
		{
			object = vcObjectClone(entry_handle);
			vcSceneExportEntry_object(new_entry) = object;
			MEM32(new_entry + 0x4u) = MEM32(source_entry + 0x4u);
			object_name = vcObjectGetName(vcSceneExportEntry_object(source_entry));
			vcObjectSetName(vcSceneExportEntry_object(new_entry), object_name);
			i = i_2;
		}
		i++;
		i_2 = i;
	} while ((int32_t)i < vcSceneExport_object_count(vc_scene_export));
	result_export = new_export;
	return result_export;
}

/* The vcSceneExport class load: hands back 0 for a file older than version 2; otherwise reads the 0x104
   bytes of its header, the count and, for each entry, the object (vcObjectLoad) and one word. Hands back
   1. */
uint32_t vcSceneExport_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t edx = 0, export_entry = 0, file_2 = 0, i = 0, object_2 = 0, object_count_ptr = 0, vc_scene_export = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	if (version < 2u)
		return 0u;
	file_2 = file;
	vc_scene_export = object;
	vcFileReadBytes(file_2, vc_scene_export, 0x104u);
	object_count_ptr = vc_scene_export + 0x104u;
	vcFileReadU32(file_2, object_count_ptr);
	edx = g_edx;
	vcObjectSetReferenceArray(edx, handle_2, MEM32(object_count_ptr), 0u);
	export_entry = vcSceneExport_objects(vc_scene_export);
	i = 0u;
	if ((int32_t)MEM32(object_count_ptr) > 0)
	{
		do
		{
			object_2 = vcObjectLoad(file_2);
			vcSceneExportEntry_object(export_entry) = object_2;
			vcFileReadU32(file_2, export_entry + 4u);
			i++;
			export_entry += 8u;
		} while ((int32_t)i < (int32_t)MEM32(object_count_ptr));
	}
	return 1u;
}

void vcSceneExport_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneExport_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneExport_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneExport_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneExport_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_Reload(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneExport_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneExport_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneExport_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
