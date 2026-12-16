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
	uint32_t ecx = 0, handle_2 = 0, hit_2 = 0, ray_2 = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	hit_2 = hit;
	ray_2 = ray;
	return RayIntersectTransformedBox(ecx + 0x78u, ecx, ecx + 0x24u, handle_2, ray_2, hit_2);
}

/* Resolves the object handle arg0 through vcClassByType and calls SphereSweepAgainstBox with the
   object's fields at +0x78 and +0x24, the handle and arg1. */
uint32_t vcVolumeObjectSweepHit(uint32_t handle, uint32_t trace)
{
	uint32_t eax = 0, handle_2 = 0, trace_2 = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	trace_2 = trace;
	return SphereSweepAgainstBox(eax + 0x78u, eax, eax + 0x24u, handle_2, trace_2, trace_2);
}

/* The create callback of vcVolumeObject: allocates its 0xBC bytes, zeroed, and starts its scene object
   (vcSceneObjectInit, flags 0x2016). */
uint32_t vcVolumeObject_Create(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, esi = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00127C7Du, 2, 1u, 0xBCu);
	eax = g_eax;
	esi = eax;
	vcSceneObjectInit(handle_2, esi, 0x2016u);
	return esi;
}

/* The destroy callback of vcVolumeObject: takes it out of the scene and frees it. */
uint32_t vcVolumeObject_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, object_2 = 0;

	object_2 = object;
	vcSceneObjectRemove(handle, object_2);
	g_edx = edx;
	x86_call(crt_free, 0x00127CB6u, 1, object_2);
	eax = g_eax;
	return eax;
}

/* Hands back the size of a vcVolumeObject: 0xBC bytes. */
uint32_t vcVolumeObject_GetSize(void)
{
	return 0xBCu;
}

/* The load callback of vcVolumeObject: reads its place (a triple at +0x24), its matrix and its box
   (FileReadBox into +0x78) and sets its transform (SceneObjectSetTransform). Hands back 1. */
uint32_t vcVolumeObject_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t edi = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object_2 = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	object_2 = object;
	edi = object_2 + 0x24u;
	FileReadTriples(file_2, edi, 1u, &ignored, &ignored_2);
	FileReadMatrix(file_2, object_2);
	FileReadBox(file_2, object_2 + 0x78u);
	SceneObjectSetTransform(handle_2, object_2, edi);
	return 1u;
}

/* The copy callback of vcVolumeObject: fills the new one with the other's 0x2F words, then copies the
   scene object. Hands back the new record. */
uint32_t vcVolumeObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t ebx = 0, handle_2 = 0, vc_class = 0, vc_scene_object = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_scene_object = source;
	x86_rep_movs32(ebx, vc_scene_object, 0x2Fu);
	vcSceneObjectCopy(handle_2, vc_scene_object);
	return ebx;
}

/* Resolves a vcObjectCacheHandle to its cached object data pointer via vcClassByType, returning
   vcObjectCacheData. */
uint32_t ObjectCacheGetData(uint32_t handle)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
		return vcObjectCacheData;
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return 0u;
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return vc_object_cache_data;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint16_t at_10;
	uint8_t at_12;
	uint8_t gap_13[21];
	uint32_t at_28;
	uint8_t gap_2C[4];
	uint32_t at_30[5];
	uint8_t gap_44[8];
	uint32_t at_4C;
	uint8_t gap_50[4];
	uint32_t at_54;
	uint8_t gap_58[12];
	uint32_t at_64[2];
	uint8_t gap_6C[12];
	uint32_t at_78[2];
} vcVolumeObject_Register_Locals;

/* Registers the vcVolumeObject class (class 0x1A) with its callbacks and the scene functions of its type
   (vcVolumeObjectRayIntersect for a ray, vcVolumeObjectSweepHit for a sphere). */
uint32_t vcVolumeObject_Register(void)
{
	vcVolumeObject_Register_Locals *local = NULL;
	uint8_t ecx_2 = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcVolumeObject_Register_Locals *)XBOX_PTR(frame);
	edx = MEM32(VcVolumeObjectText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcVolumeObjectText_VA);
	ecx = MEM32(VcVolumeObjectText_VA + 0x4u);
	local->at_0[3] = edx;
	local->at_0[1] = eax;
	eax_2 = MEM16(VcVolumeObjectText_VA + 0xCu);
	local->at_0[2] = ecx;
	ecx_2 = MEM8(VcVolumeObjectText_VA + 0xEu);
	edx = frame;
	local->at_30[0] = 4u;
	local->at_30[3] = vcDefault_ReturnArg3_VA;
	local->at_54 = vcVolumeObject_GetSize_VA;
	local->at_30[1] = vcVolumeObject_Create_VA;
	local->at_4C = vcVolumeObject_Copy_VA;
	local->at_30[2] = vcVolumeObject_Destroy_VA;
	local->at_30[4] = vcVolumeObject_Load_VA;
	local->at_0[0] = 0x1Au;
	local->at_10 = eax_2;
	local->at_12 = ecx_2;
	local->at_28 = 1u;
	vcRegisterClass(edx, 0x80u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_78[1] = ObjectCacheGetData_VA;
	local->at_64[0] = DoNothing_VA;
	local->at_64[1] = vcVolumeObjectSweepHit_VA;
	local->at_78[0] = vcVolumeObjectRayIntersect_VA;
	vcSceneObjectRegisterType(0x1Au, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* Looks up the scene object for a handle and copies the six bounds values from arg1 into its
   +0x78..+0x8C fields, then calls SceneObjectInsertBoundsAndHitBounds. */
uint32_t vcVolumeObjectSetHitBounds(uint32_t handle, uint32_t bounds)
{
	uint32_t eax = 0, handle_2 = 0, ignored = 0, level_box = 0;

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
	level_box = bounds;
	MEMF(eax + 0x78u) = LevelBox_min_x(level_box);
	MEMF(eax + 0x7Cu) = LevelBox_min_y(level_box);
	MEMF(eax + 0x80u) = LevelBox_min_z(level_box);
	MEMF(eax + 0x84u) = LevelBox_max_x(level_box);
	MEMF(eax + 0x88u) = LevelBox_max_y(level_box);
	MEMF(eax + 0x8Cu) = LevelBox_max_z(level_box);
	SceneObjectInsertBoundsAndHitBounds(eax, eax, eax + 0x24u, &eax, &ignored);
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	level_box = bounds;
	LevelBox_min_x(level_box) = MEMF(eax + 0x78u);
	LevelBox_min_y(level_box) = MEMF(eax + 0x7Cu);
	LevelBox_min_z(level_box) = MEMF(eax + 0x80u);
	LevelBox_max_x(level_box) = MEMF(eax + 0x84u);
	LevelBox_max_y(level_box) = MEMF(eax + 0x88u);
	LevelBox_max_z(level_box) = MEMF(eax + 0x8Cu);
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
