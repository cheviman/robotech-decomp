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
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x10Cu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00133AFCu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSceneExport class destroy: lets go of each object in its list (+0x108, count at +0x104), frees
   the list and the record. */
uint32_t vcSceneExport_Destroy(uint32_t object)
{
	uint32_t eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vc_scene_export = 0, vc_scene_export_2 = 0, vc_scene_export_entry = 0;

	vc_scene_export = object;
	esi = 0u;
	if (vcSceneExport_object_count(vc_scene_export) > 0)
	{
		do
		{
			handle = MEM32(vcSceneExport_objects(vc_scene_export) + esi * 8u);
			x86_call(vcObjectRelease_entry, 0x00133B21u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			esi++;
		} while ((int32_t)esi < vcSceneExport_object_count(vc_scene_export));
	}
	edx = vcSceneExport_objects(vc_scene_export);
	vc_scene_export_entry = edx;
	g_edx = edx;
	x86_call(crt_free, 0x00133B3Bu, 1, vc_scene_export_entry);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_scene_export_2 = vc_scene_export;
	g_edx = edx;
	x86_call(crt_free, 0x00133B41u, 1, vc_scene_export_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSceneExport class collect: collects each object of its list and hands back the changed bits with
   theirs. */
uint32_t vcSceneExport_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, eax = 0, ebp = 0, edi = 0, esi = 0, handle = 0, list_2 = 0, vc_scene_export = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	vc_scene_export = object;
	esi = 0u;
	edi = vcSceneExport_objects(vc_scene_export);
	if (vcSceneExport_object_count(vc_scene_export) <= 0)
	{
		changed_2 = changed;
		return changed_2;
	}
	ebp = changed;
	do
	{
		list_2 = saved_list;
		handle = MEM32(edi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00133B7Du, 2, handle, list_2);
		ebp |= eax;
		esi++;
		edi += 8u;
	} while ((int32_t)esi < vcSceneExport_object_count(vc_scene_export));
	eax = ebp;
	return eax;
}

/* The vcSceneExport size in bytes: 0x10C and 8 for each object of its list, plus the objects sizes when
   asked with the children. */
uint32_t vcSceneExport_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, ebx = 0, esi = 0, handle = 0, object_count = 0, vc_scene_export = 0, what_2 = 0, what_3 = 0;

	what_2 = what;
	vc_scene_export = object;
	object_count = vcSceneExport_object_count(vc_scene_export);
	ebx = object_count * 8u + 0x10Cu;
	if (what_2 != 0u)
	{
		esi = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				what_3 = what_2;
				handle = MEM32(vcSceneExport_objects(vc_scene_export) + esi * 8u);
				eax = x86_call(vcObjectGetSize_entry, 0x00133BD3u, 2, handle, what_3);
				ebx += eax;
				esi++;
			} while ((int32_t)esi < vcSceneExport_object_count(vc_scene_export));
		}
	}
	eax = ebx;
	return eax;
}

/* The vcSceneExport class reload: skips its 0x108 bytes of header, then reloads each object of its list
   (vcObjectReload), skipping the 4 bytes that follow each. Hands back 1. */
uint32_t vcSceneExport_Reload(uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, handle = 0, vc_scene_export = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	file_2 = file;
	bytes = 0x108u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x00133C03u, 2, file_3, bytes);
	vc_scene_export = saved_object;
	edi = vcSceneExport_objects(vc_scene_export);
	esi = 0u;
	if (vcSceneExport_object_count(vc_scene_export) > 0)
	{
		do
		{
			handle = MEM32(edi);
			file_3 = file_2;
			x86_call(vcObjectReload_entry, 0x00133C29u, 2, file_3, handle);
			bytes = 4u;
			file_3 = file_2;
			x86_call(vcFileSkip_entry, 0x00133C31u, 2, file_3, bytes);
			esi++;
			edi += 8u;
		} while ((int32_t)esi < vcSceneExport_object_count(vc_scene_export));
	}
	eax = 1u;
	return eax;
}

/* The vcSceneExport class copy: fills the new record from the given one, makes room for as many entries,
   and clones each object of the list (vcObjectClone) with the same name and the same second word. Hands
   back the new record. */
uint32_t vcSceneExport_Copy(uint32_t handle, uint32_t source)
{
	uint32_t count = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, name = 0, object_count = 0, source_2 = 0, vc_scene_export = 0;
	uint32_t stack = 0;

	stack = handle;
	eax = stack;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			ebp = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebp;
		}
	}
	else
		ebp = vcObjectCacheData;
	vc_scene_export = source;
	x86_rep_movs32(ebp, vc_scene_export, 0x41u);
	MEM32(ebp + 0x104u) = vcSceneExport_object_count(vc_scene_export);
	object_count = vcSceneExport_object_count(vc_scene_export);
	source_2 = 0u;
	count = object_count;
	handle = eax;
	vcObjectSetReferenceArray(object_count, handle, count, source_2);
	ecx = 0u;
	stack = 0u;
	if (vcSceneExport_object_count(vc_scene_export) <= 0)
	{
		eax = ebp;
		return eax;
	}
	do
	{
		eax = ecx * 8u;
		esi = vcSceneExport_objects(vc_scene_export) + eax;
		edi = MEM32(ebp + 0x108u) + eax;
		eax = MEM32(esi);
		if (eax != 0u)
		{
			handle = eax;
			eax = x86_call(vcObjectClone_entry, 0x00133E43u, 1, handle);
			MEM32(edi) = eax;
			MEM32(edi + 4u) = MEM32(esi + 4u);
			handle = MEM32(esi);
			eax = x86_call(vcObjectGetName_entry, 0x00133E53u, 1, handle);
			name = eax;
			handle = MEM32(edi);
			x86_call(vcObjectSetName_entry, 0x00133E5Cu, 2, handle, name);
			ecx = stack;
		}
		ecx++;
		stack = ecx;
	} while ((int32_t)ecx < vcSceneExport_object_count(vc_scene_export));
	eax = ebp;
	return eax;
}

/* The vcSceneExport class load: hands back 0 for a file older than version 2; otherwise reads the 0x104
   bytes of its header, the count and, for each entry, the object (vcObjectLoad) and one word. Hands back
   1. */
uint32_t vcSceneExport_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t bytes = 0, count = 0, eax = 0, ebp = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, source = 0, to = 0, vc_scene_export = 0, vc_scene_export_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	if (version < 2u)
	{
		eax = 0u;
		return eax;
	}
	file_2 = file;
	vc_scene_export = object;
	bytes = 0x104u;
	vc_scene_export_2 = vc_scene_export;
	file_3 = file_2;
	x86_call(vcFileReadBytes_entry, 0x00133EA2u, 3, file_3, vc_scene_export_2, bytes);
	edi = vc_scene_export + 0x104u;
	to = edi;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x00133EAFu, 2, file_3, to);
	edx = g_edx;
	source = 0u;
	count = MEM32(edi);
	handle = saved_handle;
	vcObjectSetReferenceArray(edx, handle, count, source);
	esi = vcSceneExport_objects(vc_scene_export);
	ebp = 0u;
	if ((int32_t)MEM32(edi) > 0)
	{
		do
		{
			file_3 = file_2;
			eax = x86_call(vcObjectLoad_entry, 0x00133ED6u, 1, file_3);
			to = esi + 4u;
			file_3 = file_2;
			MEM32(esi) = eax;
			x86_call(vcFileReadU32_entry, 0x00133EE2u, 2, file_3, to);
			ignored = g_edx;
			ebp++;
			esi += 8u;
		} while ((int32_t)ebp < (int32_t)MEM32(edi));
	}
	eax = 1u;
	return eax;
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
