/**
 *    Name:        engine/vcVolumeObject.c
 *    Description: the engine's vcVolumeObject class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The slot vcVolumeObject and vcWater register for a ray test: runs the ray against the object's box
   (+0x78) with its transform (+0x24) through the box test at 0x11B5B0. */
uint32_t vcVolumeObjectRayIntersect(uint32_t handle, uint32_t ray, uint32_t hit)
{
	uint32_t box = 0, eax = 0, ecx = 0, edx = 0, handle_2 = 0, handle_3 = 0, hit_2 = 0, position = 0, ray_2 = 0, rotation = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	hit_2 = hit;
	ray_2 = ray;
	handle_3 = handle_2;
	position = ecx + 0x24u;
	rotation = ecx;
	box = ecx + 0x78u;
	eax = RayIntersectTransformedBox(box, rotation, position, handle_3, ray_2, hit_2);
	return eax;
}

/* Resolves the object handle arg0 through vcClassByType and calls SphereSweepAgainstBox with the
   object's fields at +0x78 and +0x24, the handle and arg1. */
uint32_t vcVolumeObjectSweepHit(uint32_t handle, uint32_t trace)
{
	uint32_t box = 0, eax = 0, edx = 0, handle_2 = 0, handle_3 = 0, position = 0, segment = 0, trace_2 = 0, trace_3 = 0, transform = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	trace_2 = trace;
	trace_3 = trace_2;
	segment = trace_2;
	handle_3 = handle_2;
	position = eax + 0x24u;
	transform = eax;
	box = eax + 0x78u;
	eax = SphereSweepAgainstBox(box, transform, position, handle_3, segment, trace_3);
	return eax;
}

/* The create callback of vcVolumeObject: allocates its 0xBC bytes, zeroed, and starts its scene object
   (vcSceneObjectInit, flags 0x2016). */
uint32_t vcVolumeObject_Create(uint32_t edx, uint32_t handle)
{
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0xBCu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00127C7Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x2016u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x00127C8Fu, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The destroy callback of vcVolumeObject: takes it out of the scene and frees it. */
uint32_t vcVolumeObject_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, object_2 = 0, ptr = 0;

	object_2 = object;
	object = object_2;
	g_edx = edx;
	x86_call(vcSceneObjectRemove_entry, 0x00127CB0u, 2, handle, object);
	edx = g_edx;
	ptr = object_2;
	g_edx = edx;
	x86_call(crt_free, 0x00127CB6u, 1, ptr);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* Hands back the size of a vcVolumeObject: 0xBC bytes. */
uint32_t vcVolumeObject_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0xBCu;
	return eax;
}

/* The load callback of vcVolumeObject: reads its place (a triple at +0x24), its matrix and its box
   (FileReadBox into +0x78) and sets its transform (SceneObjectSetTransform). Hands back 1. */
uint32_t vcVolumeObject_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t box = 0, buffer = 0, count = 0, eax = 0, edi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, matrix = 0, object_2 = 0, position = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	object_2 = object;
	count = 1u;
	edi = object_2 + 0x24u;
	buffer = edi;
	file_3 = file_2;
	FileReadTriples(file_3, buffer, count, &ignored, &ignored_2);
	buffer = object_2;
	file_3 = file_2;
	FileReadMatrix(file_3, buffer);
	box = object_2 + 0x78u;
	file_3 = file_2;
	FileReadBox(file_3, box);
	position = edi;
	matrix = object_2;
	handle = saved_handle;
	SceneObjectSetTransform(handle, matrix, position);
	eax = 1u;
	return eax;
}

/* The copy callback of vcVolumeObject: fills the new one with the other's 0x2F words, then copies the
   scene object. Hands back the new record. */
uint32_t vcVolumeObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, edx = 0, handle_2 = 0, vc_scene_object = 0, vc_scene_object_2 = 0;
	uint32_t saved_vc_scene_object = 0, saved_handle = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_scene_object = source;
	saved_vc_scene_object = vc_scene_object;
	saved_handle = handle_2;
	x86_rep_movs32(ebx, vc_scene_object, 0x2Fu);
	handle = saved_handle;
	vc_scene_object_2 = saved_vc_scene_object;
	x86_call(vcSceneObjectCopy_entry, 0x00127D74u, 2, handle, vc_scene_object_2);
	eax = ebx;
	return eax;
}

/* Resolves a vcObjectCacheHandle to its cached object data pointer via vcClassByType, returning
   vcObjectCacheData. */
uint32_t ObjectCacheGetData(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	return eax;
}

/* Registers the vcVolumeObject class (class 0x1A) with its callbacks and the scene functions of its type
   (vcVolumeObjectRayIntersect for a ray, vcVolumeObjectSweepHit for a sphere). */
uint32_t vcVolumeObject_Register(void)
{
	uint8_t ecx_2 = 0;
	uint16_t eax_2 = 0;
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, functions = 0, type = 0;

	edx = MEM32(VcVolumeObjectText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(VcVolumeObjectText_VA);
	ecx = MEM32(VcVolumeObjectText_VA + 0x4u);
	MEM32(g_esp + 0xCu) = edx;
	MEM32(g_esp + 4u) = eax;
	eax_2 = MEM16(VcVolumeObjectText_VA + 0xCu);
	MEM32(g_esp + 8u) = ecx;
	ecx_2 = MEM8(VcVolumeObjectText_VA + 0xEu);
	edx = g_esp;
	capacity = 0x80u;
	desc = edx;
	MEM32(g_esp + 0x30u) = 4u;
	MEM32(g_esp + 0x3Cu) = 0x13FDD0u;
	MEM32(g_esp + 0x54u) = 0x127CC0u;
	MEM32(g_esp + 0x34u) = 0x127C70u;
	MEM32(g_esp + 0x4Cu) = 0x127D10u;
	MEM32(g_esp + 0x38u) = 0x127CA0u;
	MEM32(g_esp + 0x40u) = 0x127CD0u;
	MEM32(g_esp) = 0x1Au;
	MEM16(g_esp + 0x10u) = eax_2;
	MEM8(g_esp + 0x12u) = ecx_2;
	MEM32(g_esp + 0x28u) = 1u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00127E6Du, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 0x1Au;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x59010u;
	MEM32(g_esp + 0x68u) = 0x122290u;
	MEM32(g_esp + 0x78u) = 0x122220u;
	x86_call(vcSceneObjectRegisterType_entry, 0x00127EACu, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* Looks up the scene object for a handle and copies the six bounds values from arg1 into its
   +0x78..+0x8C fields, then calls SceneObjectInsertBoundsAndHitBounds. */
uint32_t vcVolumeObjectSetHitBounds(uint32_t handle, uint32_t bounds)
{
	uint32_t eax = 0, handle_2 = 0, ignored = 0, level_box = 0, object = 0, position = 0, rotation = 0;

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
	level_box = bounds;
	MEM32(eax + 0x78u) = LevelBox_min_x_BITS(level_box);
	MEM32(eax + 0x7Cu) = LevelBox_min_y_BITS(level_box);
	MEM32(eax + 0x80u) = LevelBox_min_z_BITS(level_box);
	MEM32(eax + 0x84u) = LevelBox_max_x_BITS(level_box);
	MEM32(eax + 0x88u) = LevelBox_max_y_BITS(level_box);
	position = eax + 0x24u;
	rotation = eax;
	object = eax;
	MEM32(eax + 0x8Cu) = LevelBox_max_z_BITS(level_box);
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &eax, &ignored);
	return eax;
}

/* Looks up the scene object for a handle and copies its +0x78..+0x8C bounds fields out to arg1. */
void SceneObjectGetBounds(uint32_t handle, uint32_t bounds)
{
	uint32_t eax = 0, handle_2 = 0, level_box = 0;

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
	level_box = bounds;
	LevelBox_min_x_BITS(level_box) = MEM32(eax + 0x78u);
	LevelBox_min_y_BITS(level_box) = MEM32(eax + 0x7Cu);
	LevelBox_min_z_BITS(level_box) = MEM32(eax + 0x80u);
	LevelBox_max_x_BITS(level_box) = MEM32(eax + 0x84u);
	LevelBox_max_y_BITS(level_box) = MEM32(eax + 0x88u);
	LevelBox_max_z_BITS(level_box) = MEM32(eax + 0x8Cu);
}

void vcVolumeObjectRayIntersect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObjectRayIntersect(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcVolumeObjectSweepHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObjectSweepHit(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcVolumeObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObject_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcVolumeObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObject_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcVolumeObject_GetSize_entry(void)
{
	g_eax = vcVolumeObject_GetSize();
	g_esp += 4u;
}

void vcVolumeObject_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObject_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcVolumeObject_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObject_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectCacheGetData_entry(void)
{
	g_eax = ObjectCacheGetData(ARG32(0));
	g_esp += 4u;
}

void vcVolumeObject_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcVolumeObject_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcVolumeObjectSetHitBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcVolumeObjectSetHitBounds(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectGetBounds_entry(void)
{
	SceneObjectGetBounds(ARG32(0), ARG32(1));
	g_esp += 4u;
}
