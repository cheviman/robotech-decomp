/**
 *    Name:        engine/vcObject.c
 *    Description: the engine's vcObject class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcObject class create: a scene object of 0x21C bytes (vcSceneObjectInit) with no model and no
   children. */
uint32_t vcObject_Create(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, esi = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013A71Du, 2, 1u, 0x21Cu);
	eax = g_eax;
	esi = eax;
	vcSceneObjectInit(handle_2, esi, 0x14u);
	return esi;
}

/* The vcObject class destroy: lets go of its model (+0xBC) and of each child object (the count at
   +0x1E4, 0x24 bytes each from +0xC0), takes it out of the scene, lets go of the objects in its two
   lists of three (+0x1E8, +0x1F4) and frees it. */
uint32_t vcObject_Destroy(uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, vc_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_object = object;
	vcObjectRelease(vcObject_model(vc_object));
	esi = 0u;
	if (vcObject_child_count(vc_object) > 0)
	{
		edi = vc_object + 0xC0u;
		do
		{
			vcObjectRelease(MEM32(edi));
			esi++;
			edi += 0x24u;
		} while ((int32_t)esi < vcObject_child_count(vc_object));
	}
	edx = handle_2;
	vcSceneObjectRemove(edx, vc_object);
	esi = 0u;
	edi = vc_object + 0x1E8u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		esi++;
		edi += 4u;
	} while ((int32_t)esi < 3);
	esi = 0u;
	edi = vc_object + 0x1F4u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		esi++;
		edi += 4u;
	} while ((int32_t)esi < 3);
	g_edx = edx;
	x86_call(crt_free, 0x0013A7D5u, 1, vc_object);
	eax = g_eax;
	return eax;
}

/* The vcObject class collect: collects its model and each child object, and hands back the changed bits
   with theirs. */
uint32_t vcObject_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebp = 0, edi = 0, esi = 0, vc_object = 0;

	vc_object = object;
	changed_2 = vcObjectCollectChanged(vcObject_model(vc_object), list);
	ebp = changed | changed_2;
	esi = 0u;
	if (vcObject_child_count(vc_object) <= 0)
		return ebp;
	edi = vc_object + 0xC0u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(edi), list);
		ebp |= changed_2;
		esi++;
		edi += 0x24u;
	} while ((int32_t)esi < vcObject_child_count(vc_object));
	return ebp;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} EffectSpawnInstancesFromBoxFiltered_Locals;

/* Filters the valid objects of the object's arrays at +0x1E8 and +0x1F4 with
   ObjectArrayFilterValidObjects and then spawns through SceneGraphCollectObjectsWithTransform, unless
   the object's +0x90 flag bit 1 is set. */
uint32_t EffectSpawnInstancesFromBoxFiltered(uint32_t matrix, uint32_t query_box, uint32_t query_sphere)
{
	EffectSpawnInstancesFromBoxFiltered_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, frame = 0, sphere = 0, surviving_count = 0, surviving_count_2 = 0;
	uint32_t query_sphere_2 = 0, query_box_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (EffectSpawnInstancesFromBoxFiltered_Locals *)XBOX_PTR(frame);
	query_box_2 = query_box;
	query_sphere_2 = query_sphere;
	eax = 0u;
	local->at_0 = 0u;
	local->at_4 = 0u;
	if ((MEM8(matrix + 0x90u) & 2u) == 0u)
	{
		sphere = query_sphere;
		ebx = matrix + 0x1F4u;
		surviving_count = ObjectArrayFilterValidObjects(3u, ebx, sphere);
		ebp = matrix + 0x1E8u;
		surviving_count_2 = surviving_count;
		surviving_count = ObjectArrayFilterValidObjects(3u, ebp, query_sphere_2);
		eax = SceneGraphCollectObjectsWithTransform(matrix, matrix + 0x24u, query_box_2, query_sphere_2, 3u - surviving_count_2, matrix + surviving_count_2 * 4u + 0x1F4u, 3u - surviving_count, matrix + surviving_count * 4u + 0x1E8u, surviving_count_2, ebx, surviving_count, ebp, 1u, frame + 4u, frame);
	}
	g_esp = g_esp + 8u;
	return eax;
}

/* The vcObject size in bytes: 0x21C, plus the sizes of its model and each child object when asked with
   the children; 0 if it has no model. */
uint32_t vcObject_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, model = 0, size = 0, vc_object = 0, with_children_2 = 0;

	vc_object = object;
	model = vcObject_model(vc_object);
	if (model != vcObjectCacheHandle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			return 0u;
		vcObjectCacheHandle = model;
		eax = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
		vcObjectCacheData = eax;
	}
	else
		eax = vcObjectCacheData;
	if (eax == 0u)
		return 0u;
	with_children_2 = with_children;
	if (with_children_2 == 0u)
		return 0x21Cu;
	size = vcObjectGetSize(vcObject_model(vc_object), with_children_2);
	edi = size + 0x21Cu;
	esi = 0u;
	if (vcObject_child_count(vc_object) <= 0)
		return edi;
	ebx = vc_object + 0xC0u;
	do
	{
		size = vcObjectGetSize(MEM32(ebx), with_children);
		edi += size;
		esi++;
		ebx += 0x24u;
	} while ((int32_t)esi < vcObject_child_count(vc_object));
	return edi;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[4];
} vcObject_Reload_Locals;

/* The vcObject class reload: skips the 0x38 bytes of its place and settings, reloads its model (+0xBC,
   vcObjectReload), then reads the count of its children and reloads each child object (0x24 bytes apart
   from +0xC0). Hands back 1. */
uint32_t vcObject_Reload(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcObject_Reload_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, frame = 0, vc_object_cache_handle = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (vcObject_Reload_Locals *)XBOX_PTR(frame);
	local->at_0[0] = arg0;
	local->at_0[1] = arg1;
	local->at_0[2] = arg2;
	local->at_C[0] = arg3;
	local->at_C[1] = arg4;
	local->at_C[2] = arg5;
	local->at_C[3] = arg6;
	ebx = local->at_C[0];
	vc_object_cache_handle = MEM32(ebx + 0xBCu);
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			eax = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	esi = local->at_0[1];
	local->at_C[0] = MEM32(eax + 4u);
	vcFileSkip(esi, 0x38u);
	vcObjectReload(esi, MEM32(ebx + 0xBCu));
	vcFileReadU32(esi, frame + 0xCu);
	edi = 0u;
	if ((int32_t)local->at_C[0] <= 0)
	{
		g_esp = g_esp + 0x1Cu;
		return 1u;
	}
	ebx += 0xC0u;
	do
	{
		vcObjectReload(esi, MEM32(ebx));
		edi++;
		ebx += 0x24u;
	} while ((int32_t)edi < (int32_t)local->at_C[0]);
	g_esp = g_esp + 0x1Cu;
	return 1u;
}

/* Resolves an object handle through vcObjectCache, and either calls RayIntersectTriangleListNearest on
   its geometry or, when the sub-object at 0xBC has children, walks the child list transforming each via
   MatrixMultiply4x4 and calling RayIntersectTransformedBox to intersect the ray. */
uint32_t RayIntersectObjectHierarchy(uint32_t handle, uint32_t probe_ray, uint32_t flags, uint32_t query)
{
	uint8_t arg6 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, hit = 0, ray_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	g_esp = g_esp - 0xC4u;
	frame = g_esp;
	MEM32(frame + 0xB4u) = handle;
	MEM32(frame + 0xB8u) = probe_ray;
	MEM32(frame + 0xBCu) = flags;
	MEM32(frame + 0xC0u) = query;
	edx = vcObjectCacheHandle;
	ebp = MEM32(frame + 0xB4u);
	if (ebp != edx)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
		{
			esi = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			vc_class = vcClassByType(ebp >> 16);
			edx = ebp;
			vcObjectCacheHandle = edx;
			esi = MEM32((ebp & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = esi;
			eax = esi;
		}
	}
	else
	{
		esi = vcObjectCacheData;
		eax = esi;
	}
	vc_object_cache_handle = MEM32(eax + 0xBCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	ecx = MEM32(esi + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		edx = MEM32(eax + 0xCu);
		MEM32(frame + 0x30u) = MEM32(eax);
		MEM32(frame + 0x38u) = MEM32(eax + 0x18u);
		ecx = MEM32(eax + 0x10u);
		MEM32(frame + 0x34u) = edx;
		edx = MEM32(eax + 4u);
		MEM32(frame + 0x44u) = ecx;
		ecx = MEM32(eax + 8u);
		MEM32(frame + 0x40u) = edx;
		edx = MEM32(eax + 0x1Cu);
		MEM32(frame + 0x50u) = ecx;
		ecx = MEM32(eax + 0x20u);
		MEM32(frame + 0x48u) = edx;
		edx = MEM32(eax + 0x14u);
		MEM32(frame + 0x58u) = ecx;
		ecx = MEM32(eax + 0x28u);
		MEM32(frame + 0x54u) = edx;
		edx = MEM32(eax + 0x24u);
		MEM32(frame + 0x64u) = ecx;
		ecx = MEM32(esi + 0x10u);
		MEM32(frame + 0x60u) = edx;
		edx = MEM32(eax + 0x2Cu);
		eax = MEM32(esi + 0x58u);
		ebx = 0u;
		MEM32(frame + 0x3Cu) = 0u;
		MEM32(frame + 0x4Cu) = 0u;
		MEM32(frame + 0x5Cu) = 0u;
		MEM32(frame + 0x68u) = edx;
		MEM32(frame + 0x6Cu) = 0x3F800000u;
		if ((int32_t)ecx <= 0)
		{
			g_esp = g_esp + 0xC4u;
			return eax;
		}
		edi = eax + 0x28u;
		do
		{
			MatrixMultiply4x4(frame + 0x70u, edi + 0x18u, frame + 0x30u);
			ecx = MEM32(frame + 0x80u);
			edx = MEM32(frame + 0x90u);
			MEM32(frame + 0xCu) = MEM32(frame + 0x70u);
			eax = MEM32(frame + 0x74u);
			MEM32(frame + 0x10u) = ecx;
			ecx = MEM32(frame + 0x84u);
			MEM32(frame + 0x18u) = eax;
			eax = MEM32(frame + 0x78u);
			MEM32(frame + 0x14u) = edx;
			edx = MEM32(frame + 0x94u);
			MEM32(frame + 0x1Cu) = ecx;
			ecx = MEM32(frame + 0x88u);
			MEM32(frame + 0x24u) = eax;
			eax = MEM32(frame + 0xA0u);
			MEM32(frame + 0x20u) = edx;
			edx = MEM32(frame + 0x98u);
			MEM32(frame + 0x28u) = ecx;
			ecx = MEM32(frame + 0xA4u);
			MEM32(frame) = eax;
			hit = MEM32(frame + 0xC0u);
			MEM32(frame + 0x2Cu) = edx;
			edx = MEM32(frame + 0xA8u);
			MEM32(frame + 4u) = ecx;
			ray_2 = MEM32(frame + 0xB8u);
			MEM32(frame + 8u) = edx;
			eax = RayIntersectTransformedBox(edi, frame + 0xCu, frame, ebp, ray_2, hit);
			if (eax != 0u && (MEM8(frame + 0xBCu) & 1u) != 0u)
				break;
			eax = MEM32(esi + 0x10u);
			ebx++;
			edi += 0x80u;
		} while ((int32_t)ebx < (int32_t)eax);
		g_esp = g_esp + 0xC4u;
		return eax;
	}
	arg6 = (uint8_t)MEM32(frame + 0xBCu);
	eax = RayIntersectTriangleListNearest(ecx, MEM32(esi + 0x5Cu), eax, eax + 0x24u, ebp, MEM32(frame + 0xB8u), arg6, MEM32(frame + 0xC0u));
	g_esp = g_esp + 0xC4u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[9];
	uint32_t at_30[16];
	uint32_t at_70[3];
	uint8_t gap_7C[4];
	uint32_t at_80[3];
	uint8_t gap_8C[4];
	uint32_t at_90[3];
	uint8_t gap_9C[4];
	uint32_t at_A0[3];
} CollisionSweepObjectHierarchy_Locals;

/* Resolves an object handle through vcObjectCache and walks the sub-object's child list, transforming
   each child via MatrixMultiply4x4 and calling SphereSweepAgainstBox and SphereSweepAgainstTriangles to
   find the closest collision hit. */
uint32_t CollisionSweepObjectHierarchy(uint32_t handle, uint32_t sweep_trace)
{
	CollisionSweepObjectHierarchy_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, sweep_trace_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t sweep_trace_3 = 0;

	g_esp = g_esp - 0xB0u;
	frame = g_esp;
	local = (CollisionSweepObjectHierarchy_Locals *)XBOX_PTR(frame);
	sweep_trace_3 = sweep_trace;
	edx = vcObjectCacheHandle;
	handle_2 = handle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			edi = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = edi;
			eax = edi;
		}
	}
	else
	{
		edi = vcObjectCacheData;
		eax = edi;
	}
	vc_object_cache_handle = MEM32(eax + 0xBCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			edi = vc_object_cache_data;
		}
	}
	ecx = MEM32(edi + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		local->at_30[0] = MEM32(eax);
		local->at_30[1] = MEM32(eax + 0xCu);
		local->at_30[2] = MEM32(eax + 0x18u);
		ecx = MEM32(edi + 0x58u);
		local->at_30[4] = MEM32(eax + 4u);
		local->at_30[5] = MEM32(eax + 0x10u);
		local->at_30[6] = MEM32(eax + 0x1Cu);
		local->at_30[8] = MEM32(eax + 8u);
		local->at_30[9] = MEM32(eax + 0x14u);
		local->at_30[10] = MEM32(eax + 0x20u);
		local->at_30[12] = MEM32(eax + 0x24u);
		edx = MEM32(eax + 0x28u);
		local->at_30[14] = MEM32(eax + 0x2Cu);
		eax = MEM32(edi + 0x10u);
		ebx = 0u;
		local->at_30[3] = 0u;
		local->at_30[7] = 0u;
		local->at_30[11] = 0u;
		local->at_30[13] = edx;
		local->at_30[15] = 0x3F800000u;
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0xB0u;
			return eax;
		}
		esi = ecx + 0x28u;
		do
		{
			MatrixMultiply4x4(frame + 0x70u, esi + 0x18u, frame + 0x30u);
			ecx = local->at_70[0];
			edx = local->at_80[0];
			local->at_C[2] = local->at_90[0];
			local->at_C[5] = local->at_90[1];
			eax = local->at_90[2];
			local->at_C[0] = ecx;
			ecx = local->at_70[1];
			local->at_C[1] = edx;
			edx = local->at_80[1];
			local->at_C[8] = eax;
			eax = local->at_A0[2];
			local->at_C[3] = ecx;
			ecx = local->at_70[2];
			local->at_C[4] = edx;
			edx = local->at_80[2];
			local->at_0[2] = eax;
			eax = sweep_trace_3;
			local->at_C[6] = ecx;
			ecx = local->at_A0[0];
			local->at_C[7] = edx;
			edx = local->at_A0[1];
			local->at_0[0] = ecx;
			local->at_0[1] = edx;
			SphereSweepAgainstBox(esi, frame + 0xCu, frame, handle_2, eax, eax);
			eax = MEM32(edi + 0x10u);
			ebx++;
			esi += 0x80u;
		} while ((int32_t)ebx < (int32_t)eax);
		g_esp = g_esp + 0xB0u;
		return eax;
	}
	sweep_trace_2 = sweep_trace;
	eax = SphereSweepAgainstTriangles(ecx, MEM32(edi + 0x5Cu), eax, eax + 0x24u, handle_2, sweep_trace_2, sweep_trace_2);
	g_esp = g_esp + 0xB0u;
	return eax;
}

/* Resolves the handles arg0 and arg3 through vcClassByType, and when the arg3 object has byte 0x2C bit 1
   set while the arg0 object's byte 0x90 bit 2 is clear, scans the arg0 object's three-entry slot array
   at 0x1E8 for arg3 and, if absent, addrefs it with vcObjectAddRef and stores it there. */
uint32_t ObjectAddRefSlot(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, object_handle_2 = 0, vc_class = 0, vc_class_2 = 0;

	handle_2 = handle;
	ecx = vcObjectCacheHandle;
	if (handle_2 != ecx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			ecx = handle_2;
			vc_class_2 = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	object_handle_2 = object_handle;
	if (object_handle_2 != ecx)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			return eax;
		vc_class = vcClassByType(object_handle_2 >> 16);
		vcObjectCacheHandle = object_handle_2;
		eax = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = eax;
	}
	if (eax == 0u || (MEM8(eax + 0x2Cu) & 1u) == 0u || (MEM8(edi + 0x90u) & 2u) != 0u)
		return eax;
	esi = 0u;
	ecx = edi + 0x1E8u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == object_handle_2)
			return eax;
		if (eax == 0u)
			break;
		esi++;
		ecx += 4u;
		if ((int32_t)esi >= 3)
			return eax;
	}
	eax = vcObjectAddRef(object_handle_2);
	MEM32(edi + esi * 4u + 0x1E8u) = eax;
	return eax;
}

/* Resolves a vcObjectCacheHandle to the object it names, reusing vcObjectCacheData when the handle
   matches and otherwise indexing the table at vcClassByType(handle >> 16) + 0x6Cu by (handle & 0xFFFFu)
   * 0x4Cu, then writing the object pointer (data + 0x1F4) through arg1 and returning 3. */
uint32_t ObjectCacheResolve(uint32_t handle, uint32_t object_out)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		MEM32(object_out) = vcObjectCacheData + 0x1F4u;
		return 3u;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(object_out) = 0x1F4u;
		return 3u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(object_out) = vc_object_cache_data + 0x1F4u;
	return 3u;
}

/* Resolves the object handle through vcClassByType and writes the address of its three-entry reference
   slot array at 0x1E8 (the one ObjectAddRefSlot fills) into arg1, returning 3. */
uint32_t ObjectGetRefSlotArray(uint32_t handle, uint32_t slots_out)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		MEM32(slots_out) = vcObjectCacheData + 0x1E8u;
		return 3u;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(slots_out) = 0x1E8u;
		return 3u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(slots_out) = vc_object_cache_data + 0x1E8u;
	return 3u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[28];
	uint32_t at_28;
} EffectInstanceOrientFromPosition_Locals;

/* Sets the instance's 3x3 matrix (at the object's start, position at +0x24) to the orthonormal basis
   built from the direction between its position and arg0, zeroing the direction's y when flag bit 8 of
   +0x1E0 is set, using VectorNormalize and Matrix3x3Transpose. */
void EffectInstanceOrientFromPosition(uint32_t out, uint32_t position)
{
	EffectInstanceOrientFromPosition_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0, ignored = 0, position_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (EffectInstanceOrientFromPosition_Locals *)XBOX_PTR(frame);
	local->at_0[0] = 0u;
	local->at_0[1] = 0x3F800000u;
	local->at_0[2] = 0u;
	ebx = out + 0x24u;
	position_2 = position;
	eax = frame + 0x24u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(position_2 + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(position_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(position_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	if ((MEM8(out + 0x1E0u) & 8u) != 0u)
		local->at_28 = 0u;
	VectorNormalize(frame + 0x24u, &ignored, &ignored64);
	ebx = frame;
	ecx = frame + 0x24u;
	eax = frame + 0xCu;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	ebx = frame + 0x24u;
	ecx = frame + 0xCu;
	eax = frame + 0x18u;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	VectorNormalize(frame + 0x18u, &ignored, &ignored64);
	Matrix3x3Transpose(out, frame + 0xCu);
	g_esp = g_esp + 0x30u;
}

/* Copies the source scene object's bounds, hit bounds, child count and child object list into the object
   cached by vcObjectCacheHandle, releasing old children with vcObjectRelease and re-inserting bounds
   with SceneObjectInsertBoundsAndHitBounds. */
void SceneObjectCopyBoundsAndChildCount(uint32_t handle, uint32_t model_handle)
{
	uint32_t child_count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_3 = 0, model_handle_2 = 0, vc_class = 0, vc_class_2 = 0, vc_object_cache_data = 0;
	uint32_t stack = 0;

	handle_2 = handle;
	ecx = vcObjectCacheHandle;
	if (handle_2 != ecx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = handle_2;
			vc_class_2 = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = ecx;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	model_handle_2 = model_handle;
	if (model_handle_2 != ecx && model_handle_2 != 0u && (model_handle_2 & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(model_handle_2 >> 16);
		vcObjectCacheHandle = model_handle_2;
		vcObjectCacheData = MEM32((model_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	vcObjectAddRef(model_handle_2);
	vcObjectRelease(MEM32(esi + 0xBCu));
	ebp = 0u;
	MEM32(esi + 0xBCu) = model_handle_2;
	if (model_handle_2 != 0u)
	{
		if (model_handle_2 != vcObjectCacheHandle)
		{
			if ((model_handle_2 & ~0xFFFFFFu) != 0u)
				edi = 0u;
			else
			{
				vcObjectCacheHandle = model_handle_2;
				edi = MEM32((model_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model_handle_2 >> 16)));
				vcObjectCacheData = edi;
			}
		}
		else
			edi = vcObjectCacheData;
		eax = MEM32(edi + 4u);
		stack = eax;
		if ((int32_t)eax > 8)
			stack = 8u;
		if ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u))
		{
			ebx = esi + 0xC0u;
			do
			{
				vcObjectRelease(MEM32(ebx));
				MEM32(ebx) = 0u;
				ebx += 0x24u;
				ebp++;
			} while ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u));
		}
		MEM32(esi + 0x1E4u) = stack;
		MEM32(esi + 0x60u) = MEM32(edi + 0x28u);
		MEM32(esi + 0x64u) = MEM32(edi + 0x2Cu);
		MEM32(esi + 0x68u) = MEM32(edi + 0x30u);
		MEM32(esi + 0x6Cu) = MEM32(edi + 0x34u);
		MEM32(esi + 0x70u) = MEM32(edi + 0x38u);
		MEM32(esi + 0x74u) = MEM32(edi + 0x3Cu);
		MEM32(esi + 0x78u) = MEM32(edi + 0x40u);
		MEM32(esi + 0x7Cu) = MEM32(edi + 0x44u);
		MEM32(esi + 0x80u) = MEM32(edi + 0x48u);
		MEM32(esi + 0x84u) = MEM32(edi + 0x4Cu);
		MEM32(esi + 0x88u) = MEM32(edi + 0x50u);
		MEM32(esi + 0x8Cu) = MEM32(edi + 0x54u);
		if ((MEM8(edi) & 2u) != 0u)
		{
			child_count = SceneObjectGetChildCount(edi);
			MEM32(esi + 0x200u) = child_count;
		}
		SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
		return;
	}
	edi = 0u;
	if ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u))
	{
		ebx = esi + 0xC0u;
		do
		{
			vcObjectRelease(MEM32(ebx));
			ebx += 0x24u;
			edi++;
		} while ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u));
	}
	MEM32(esi + 0x1E4u) = ebp;
	MEM32(esi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x70u) = 0xFF7FFFFFu;
	MEM32(esi + 0x74u) = 0xFF7FFFFFu;
	MEM32(esi + 0x60u) = 0x7F7FFFFFu;
	MEM32(esi + 0x64u) = 0x7F7FFFFFu;
	MEM32(esi + 0x68u) = 0x7F7FFFFFu;
	MEM32(esi + 0x84u) = 0xFF7FFFFFu;
	MEM32(esi + 0x88u) = 0xFF7FFFFFu;
	MEM32(esi + 0x8Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x78u) = 0x7F7FFFFFu;
	MEM32(esi + 0x7Cu) = 0x7F7FFFFFu;
	MEM32(esi + 0x80u) = 0x7F7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
}

/* Stores the given object as the child at index arg1 in the cached scene object's child array, adding a
   reference with vcObjectAddRef and releasing the previous child with vcObjectRelease. */
void SceneObjectSetChild(uint32_t handle, uint32_t index, uint32_t child_handle)
{
	uint32_t child_handle_2 = 0, eax = 0, edx = 0, esi = 0, handle_2 = 0, index_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 0x1E4u))
		{
			child_handle_2 = child_handle;
			vcObjectAddRef(child_handle_2);
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0xC0u);
			esi = esi + edx * 4u + 0xC0u;
			vcObjectRelease(eax);
			MEM32(esi) = child_handle_2;
		}
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 0x1E4u))
		{
			child_handle_2 = child_handle;
			vcObjectAddRef(child_handle_2);
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0xC0u);
			esi = esi + edx * 4u + 0xC0u;
			vcObjectRelease(eax);
			MEM32(esi) = child_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	esi = vc_object_cache_data;
	index_2 = index;
	if ((int32_t)index_2 < (int32_t)MEM32(esi + 0x1E4u))
	{
		child_handle_2 = child_handle;
		vcObjectAddRef(child_handle_2);
		edx = index_2 * 9u;
		eax = MEM32(esi + edx * 4u + 0xC0u);
		esi = esi + edx * 4u + 0xC0u;
		vcObjectRelease(eax);
		MEM32(esi) = child_handle_2;
	}
}

/* For piece arg1 of the piece array at +0xC4 (count at +0x1E4), sets the piece's time to vcGameTime,
   zeroes its value and clears flag bit 1. */
void EffectPieceReset(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0, index_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 <= (int32_t)MEM32(eax + 0x1E4u))
		{
			eax += index_2 * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		index_2 = index;
		if ((int32_t)index_2 <= (int32_t)MEM32(eax + 0x1E4u))
		{
			eax += index_2 * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = eax;
	index_2 = index;
	if ((int32_t)index_2 <= (int32_t)MEM32(eax + 0x1E4u))
	{
		eax += index_2 * 9u * 4u;
		MEM32(eax + 0xDCu) = vcGameTime;
		ecx = MEM32(eax + 0xC4u) & ~2u;
		MEM32(eax + 0xCCu) = 0u;
		MEM32(eax + 0xC4u) = ecx;
	}
}

/* Sets +0x210 (morph_start_time) of the vcObject a handle names: the time the vertex morph began, the
   one vcMeshSubmitGeometry takes from the game time to get how far along it is. EffectCreateSceneObjects
   and SceneAttachmentCreateFromTemplate give each scene object of an effect the time of the message that
   made it. */
void vcObjectSetMorphStartTime(uint32_t handle, uint32_t start_time)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x210u) = start_time;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x210u) = start_time;
		return;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0x210u) = start_time;
}

/* Sets +0x200 (morph_mode) of the vcObject a handle names: the bits vcMeshSubmitGeometry reads to pick
   the two vertex frames of its meshes (1 loops through them, 2 ping-pong, 4 plays them once, 8 holds two
   frames blended, 0x10 loops a range). ThrustEffectSetBoost sets 8. */
void vcObjectSetMorphMode(uint32_t handle, uint32_t mode)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x200u) = mode;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x200u) = mode;
		return;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0x200u) = mode;
}

/* Sets +0x204, +0x208 and +0x20C of the vcObject a handle names: the two vertex frames to hold
   (morph_frame_a, morph_frame_b: in mode 0x10 the ends of the range) and the fraction between them
   (morph_blend). ThrustEffectSetBoost passes frames 0 and 5 and the boost, so a thrust flame follows the
   speed. */
void vcObjectSetMorphBlend(uint32_t handle, uint32_t frame_a, uint32_t frame_b, uint32_t blend)
{
	uint32_t eax = 0, handle_2 = 0;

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
	MEM32(eax + 0x204u) = frame_a;
	MEM32(eax + 0x208u) = frame_b;
	MEM32(eax + 0x20Cu) = blend;
}

/* Sets flag bit 0x10 of +0x1E0, records vcGameTime at +0x214 and arg1 at +0x218, i.e. marks the effect's
   pieces active with a start time and a value. */
void EffectPiecesActivate(uint32_t handle, uint32_t duration_ms)
{
	uint32_t eax = 0, handle_2 = 0;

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
	MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) | 0x10u;
	MEM32(eax + 0x214u) = vcGameTime;
	MEM32(eax + 0x218u) = duration_ms;
}

/* Clears flag bit 0x10 of the object's +0x1E0, the counterpart of EffectPiecesActivate. */
void EffectPiecesDeactivate(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) & ~0x10u;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x1E0u) = MEM32(0x1E0u) & ~0x10u;
		return;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0x1E0u) = MEM32(vc_object_cache_data + 0x1E0u) & ~0x10u;
}

/* The vcObject class copy: fills the new object from the given one (0x87 words), then gives it the same
   model (SceneObjectCopyBoundsAndChildCount) and the same children (SceneObjectSetChild), copies its
   scene object part and clears its two lists of effects. Hands back the new object. */
uint32_t vcObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, vc_class = 0, vc_object = 0;
	uint32_t handle_3 = 0;

	handle_3 = handle;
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
	vc_object = source;
	eax = 0u;
	x86_rep_movs32(ebx, vc_object, 0x87u);
	MEM32(ebx + 0xBCu) = 0u;
	MEM32(ebx + 0x1E4u) = 0u;
	if (vcObject_child_count(vc_object) > 0)
	{
		ecx = ebx + 0xC0u;
		do
		{
			MEM32(ecx) = 0u;
			ecx += 0x24u;
			eax++;
		} while ((int32_t)eax < vcObject_child_count(vc_object));
	}
	SceneObjectCopyBoundsAndChildCount(handle_2, vcObject_model(vc_object));
	esi = 0u;
	if ((int32_t)MEM32(ebx + 0x1E4u) > 0)
	{
		edi = vc_object + 0xC0u;
		do
		{
			SceneObjectSetChild(handle_3, esi, MEM32(edi));
			edi += 0x24u;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(ebx + 0x1E4u));
	}
	vcSceneObjectCopy(handle_3, vc_object);
	MEM32(ebx + 0x1E8u) = 0u;
	MEM32(ebx + 0x1ECu) = 0u;
	MEM32(ebx + 0x1F0u) = 0u;
	MEM32(ebx + 0x1F4u) = 0u;
	MEM32(ebx + 0x1F8u) = 0u;
	MEM32(ebx + 0x1FCu) = 0u;
	return ebx;
}

typedef volatile struct
{
	uint8_t gap_0[20];
	uint32_t at_14[2];
	uint32_t at_1C;
	uint32_t at_20[4];
} vcObject_Load_Locals;

/* The vcObject class load: hands back 0 for a file older than version 3; otherwise reads its position,
   rotation and flags (+0x90), loads its model and takes its bounds and children from it
   (SceneObjectCopyBoundsAndChildCount), loads each child object, skips the words older versions hold,
   puts it where it was read (SceneObjectSetTransform) and sets its flags 4 and 0x10, out of the scene's
   two trees (vcSceneObjectChangeFlags). Hands back 1. */
uint32_t vcObject_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcObject_Load_Locals *local = NULL;
	uint32_t ebp = 0, ebx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (vcObject_Load_Locals *)XBOX_PTR(frame);
	local->at_14[0] = arg0;
	local->at_14[1] = arg1;
	local->at_1C = arg2;
	local->at_20[0] = arg3;
	local->at_20[1] = arg4;
	local->at_20[2] = arg5;
	local->at_20[3] = arg6;
	if (local->at_1C < 3u)
	{
		g_esp = g_esp + 0x30u;
		return 0u;
	}
	esi = local->at_14[1];
	edi = local->at_20[0];
	FileReadTriples(esi, edi + 0x24u, 1u, &ignored, &ignored_2);
	FileReadMatrix(esi, edi);
	vcFileReadU32(esi, edi + 0x1E0u);
	vcFileReadU32(esi, edi + 0x90u);
	object_handle = vcObjectLoad(esi);
	ebp = local->at_14[0];
	object_handle_2 = object_handle;
	SceneObjectCopyBoundsAndChildCount(ebp, object_handle_2);
	vcObjectRelease(object_handle_2);
	vcFileReadU32(esi, frame + 0x20u);
	ebx = 0u;
	if ((int32_t)local->at_20[0] > 0)
	{
		ebp = edi + 0xC0u;
		do
		{
			object_handle = vcObjectLoad(esi);
			MEM32(ebp) = object_handle;
			ebx++;
			ebp += 0x24u;
		} while ((int32_t)ebx < (int32_t)local->at_20[0]);
		ebp = local->at_14[0];
	}
	if (MEM32(edi + 0x1E4u) == 0u)
		MEM32(edi + 0x90u) = MEM32(edi + 0x90u) | 2u;
	ebx = local->at_1C;
	if (ebx < 7u)
		vcFileReadU32(esi, frame + 0x1Cu);
	if (ebx < 5u)
		FileReadQuads(esi, frame, 1u);
	if (ebx < 6u)
		vcFileReadU32(esi, frame + 0x1Cu);
	if (ebx > 7u && ebx < 9u)
		vcFileReadU32(esi, frame + 0x1Cu);
	SceneObjectSetTransform(ebp, edi, edi + 0x24u);
	vcSceneObjectChangeFlags(ebp, 0x14u, 0u);
	g_esp = g_esp + 0x30u;
	return 1u;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	uint32_t at_C[3];
	uint8_t gap_18[36];
	float at_3C;
} vcObjectQueueDraw_Locals;

/* Spawns one effect object per entry of the emitter's entry list via ArrayAppendSlot, positioning each
   with Matrix4x4FromRotationAndTranslation and gating emission on the object's flags, vcGameTime and the
   BoxGetCornersByDirection corner test. */
uint32_t vcObjectQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull, uint32_t sphere)
{
	vcObjectQueueDraw_Locals *local = NULL;
	uint32_t zero = 0;
	uint8_t eax = 0;
	uint32_t camera_2 = 0, draw_record = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, sort_handle = 0, sphere_2 = 0, vc_instance = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t list_index = 0, camera_5 = 0, sphere_3 = 0, skip_cull_2 = 0, camera_4 = 0, handle_3 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	local = (vcObjectQueueDraw_Locals *)XBOX_PTR(frame);
	handle_3 = handle;
	camera_4 = camera;
	skip_cull_2 = skip_cull;
	sphere_3 = sphere;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM8(esi + 0x1E0u);
	camera_2 = camera;
	ebp = 0u;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0x7Fu;
	if ((eax & 4u) != 0u)
		EffectInstanceOrientFromPosition(esi, camera_2);
	vc_object_cache_handle = MEM32(esi + 0xBCu);
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle != ebp && (vc_object_cache_handle & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ebp = vc_object_cache_data;
		}
	}
	else
		ebp = vcObjectCacheData;
	eax_2 = camera_2 + 0x290u;
	local->at_0[1].u = eax_2;
	ebx = local->at_0[1].u;
	sphere_2 = sphere;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(sphere_2 + 8u));
	local->at_0[0].f = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(sphere_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(sphere_2))));
	edx = MEM32(ebp + 8u);
	ecx = 0u;
	local->at_0[0].f = (float)x87_round(x87_round(x87_float(local->at_0[0].u) - FLOAT_AT(eax_2 + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((int32_t)edx > 0)
	{
		edi = ebp + 0x18u;
		do
		{
			f0 = FLOAT_AT(edi);
			t2 = 0.0f;
			eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (f0 < t2)
				break;
			f0 = FLOAT_AT(edi);
			t3 = x87_float(local->at_0[0].u);
			eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (f0 > t3)
				break;
			eax_2 = MEM32(esi + 0x1E4u);
			edi += 4u;
			local->at_C[0] = local->at_C[0] + eax_2;
			ecx++;
		} while ((int32_t)ecx < (int32_t)edx);
		camera_2 = camera_4;
	}
	if ((int32_t)MEM32(ebp + 0xCu) <= (int32_t)local->at_C[0])
	{
		g_esp = g_esp + 0x90u;
		return eax_2;
	}
	PlaneSetTransformInverse(frame + 0x30u, camera_2 + 0x90u, esi, esi + 0x24u);
	if (skip_cull_2 == 0u)
	{
		BoxClassifyAgainstPlanes(frame + 0x30u, esi + 0x60u, &eax_2, &ignored_2);
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x90u;
			return eax_2;
		}
		zero = eax_2 - 2u == 0u;
		local->at_C[2] = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	local->at_0[0].u = frame + 0x30u;
	BoxGetCornersByDirection(esi + 0x60u, frame + 0x30u, frame + 0x18u, frame + 0x24u, &ignored, &ignored_2);
	local->at_0[1].u = frame + 0x18u;
	ebx = local->at_0[0].u;
	ecx = local->at_0[1].u;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	local->at_0[2].f = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	eax = MEM8(esi + 0x1E0u);
	local->at_0[0].f = (float)x87_round(x87_float(local->at_0[2].u) - (double)local->at_3C);
	if ((eax & 0x10u) != 0u)
	{
		ecx = MEM32(esi + 0x218u);
		edx = vcGameTime;
		eax_2 = MEM32(esi + 0x214u) + ecx;
		local->at_C[1] = 1u;
		if (eax_2 <= edx)
		{
			g_esp = g_esp + 0x90u;
			return eax_2;
		}
		eax_2 -= edx;
		local->at_0[2].u = eax_2;
		f0 = (double)(int32_t)local->at_0[2].u;
		if ((int32_t)eax_2 < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_0[2].u = ecx;
		f1 = (double)(int32_t)local->at_0[2].u;
		if ((int32_t)ecx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		local->at_0[1].f = (float)x87_round(f0 / f1);
	}
	eax_2 = MEM32(esi + 0x1E4u);
	ebp = 0u;
	if ((int32_t)eax_2 <= 0)
	{
		if ((MEM8(esi + 0x90u) & 2u) == 0u)
			eax_2 = EffectSpawnInstancesFromBoxFiltered(esi, esi + 0x60u, sphere_3);
		g_esp = g_esp + 0x90u;
		return eax_2;
	}
	ecx = local->at_C[1] & 1u;
	local->at_0[2].u = ecx;
	ebx = esi + 0xE0u;
	for (;;)
	{
		vc_instance = local->at_C[1];
		MEM32(ebx - 0x1Cu) = vc_instance;
		if (ecx != 0u)
			MEM32(ebx) = local->at_0[1].u;
		vc_object_cache_handle = MEM32(ebx - 0x20u);
		if (vc_object_cache_handle != vcObjectCacheHandle)
		{
			if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			{
				eax_2 = MEM32(esi + 0x1E4u);
				ebx += 0x24u;
				ebp++;
				if ((int32_t)eax_2 <= (int32_t)ebp)
					break;
				continue;
			}
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_instance = vcClass_instances(vcClassByType(vc_object_cache_handle >> 16));
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = vc_object_cache_data;
			edi = vc_object_cache_data;
		}
		else
			edi = vcObjectCacheData;
		if (edi == 0u)
		{
			eax_2 = MEM32(esi + 0x1E4u);
			ebx += 0x24u;
			ebp++;
			if ((int32_t)eax_2 <= (int32_t)ebp)
				break;
			continue;
		}
		if (ecx == 0u)
		{
			if (MEM32(edi + 0x3Cu) != 1u)
			{
				vc_instance = camera_4;
				list_index = 0u;
				camera_5 = vc_instance;
			}
			else
			{
				list_index = 1u;
				camera_5 = camera_4;
			}
		}
		else
		{
			list_index = 1u;
			MEM32(ebx) = local->at_0[1].u;
			camera_5 = camera_4;
		}
		draw_record = ArrayAppendSlot(vc_instance, camera_5, list_index);
		DrawRecord_depth(draw_record) = local->at_0[0].f;
		ecx = local->at_C[0];
		DrawRecord_object(draw_record) = handle_3;
		DrawRecord_draw(draw_record) = ObjectDrawIndexed_VA;
		DrawRecord_part(draw_record) = ecx + ebp;
		DrawRecord_sort_order(draw_record) = MEM32(edi + 0x40u);
		sort_handle = MEM32(ebx - 0x20u);
		MEM32(draw_record + 0x54u) = local->at_C[2];
		DrawRecord_sort_handle(draw_record) = sort_handle;
		Matrix4x4FromRotationAndTranslation(draw_record, esi, esi + 0x24u);
		ecx = local->at_0[2].u;
		eax_2 = MEM32(esi + 0x1E4u);
		ebx += 0x24u;
		ebp++;
		if ((int32_t)eax_2 <= (int32_t)ebp)
			break;
	}
	if ((MEM8(esi + 0x90u) & 2u) == 0u)
		eax_2 = EffectSpawnInstancesFromBoxFiltered(esi, esi + 0x60u, sphere_3);
	g_esp = g_esp + 0x90u;
	return eax_2;
}

typedef volatile struct
{
	uint8_t gap_0[8];
	uint32_t at_8[7];
	uint8_t gap_24[4];
	uint32_t at_28[3];
	uint8_t at_34;
	uint8_t gap_35[27];
	uint32_t at_50;
	uint8_t gap_54[4];
	uint32_t at_58[6];
	uint8_t gap_70[4];
	uint32_t at_74;
	uint8_t gap_78[4];
	uint32_t at_7C;
} vcObject_Register_Locals;

/* Registers the vcObject class (type 7, room for 0x400 objects) with its callbacks, and its object type
   for the scene with the functions that sweep, ray-test and make effect instances of its hierarchy. */
void vcObject_Register(uint32_t edx)
{
	vcObject_Register_Locals *local = NULL;
	uint32_t ecx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcObject_Register_Locals *)XBOX_PTR(frame);
	edx = (edx & ~0xFFu) | MEM8(VcObjectText_VA + 0x8u);
	x86_rep_stos32(frame + 0x28u, 0u, 0x17u);
	ecx = MEM32(VcObjectText_VA + 0x4u);
	local->at_28[1] = MEM32(VcObjectText_VA);
	local->at_58[0] = 4u;
	local->at_58[3] = vcObject_Collect_VA;
	local->at_7C = vcObject_GetSize_VA;
	local->at_58[1] = vcObject_Create_VA;
	local->at_74 = vcObject_Copy_VA;
	local->at_58[2] = vcObject_Destroy_VA;
	local->at_58[4] = vcObject_Load_VA;
	local->at_58[5] = vcObject_Reload_VA;
	local->at_28[0] = 7u;
	local->at_28[2] = ecx;
	local->at_34 = edx;
	local->at_50 = 9u;
	vcRegisterClass(frame + 0x28u, 0x400u);
	x86_rep_stos32(frame, 0u, 0xAu);
	local->at_8[6] = ObjectCacheGetData_VA;
	local->at_8[0] = vcObjectQueueDraw_VA;
	local->at_8[1] = CollisionSweepObjectHierarchy_VA;
	local->at_8[5] = RayIntersectObjectHierarchy_VA;
	local->at_8[2] = ObjectAddRefSlot_VA;
	local->at_8[3] = ObjectCacheResolve_VA;
	local->at_8[4] = ObjectGetRefSlotArray_VA;
	vcSceneObjectRegisterType(7u, frame);
	g_esp = g_esp + 0x84u;
}

/* Resolves the object's vcObjectCacheHandle through vcClassByType and draws its indexed geometry with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices, branching to MeshDrawIndexedGeometry when the
   object's flag bit 2 is set. */
uint32_t ObjectDrawIndexed(uint32_t camera, uint32_t item)
{
	uint32_t camera_2 = 0, camera_3 = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, item_2 = 0, vc_class = 0, vc_class_2 = 0, vc_class_3 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t saved_esi = 0, stack = 0, stack_C = 0, count = 0, more_lights = 0, lights = 0, item_4 = 0, camera_5 = 0;

	camera_5 = camera;
	item_4 = item;
	edx = vcObjectCacheHandle;
	item_2 = item;
	eax = MEM32(item_2 + 0x40u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			vc_class = vcObjectCacheData;
			stack_C = 0u;
		}
		else
		{
			edx = eax;
			vc_class_2 = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			vc_class = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = vc_class;
			stack_C = vc_class;
		}
	}
	else
	{
		vc_class = vcObjectCacheData;
		stack_C = vc_class;
	}
	ecx = MEM32(stack_C + 0xBCu);
	esi = MEM32(item_2 + 0x48u);
	saved_esi = esi;
	stack = 0u;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			return vc_class;
		edx = ecx;
		vc_class = vcClassByType(ecx >> 16);
		vcObjectCacheHandle = edx;
		vc_class = MEM32((ecx & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = vc_class;
	}
	vc_class_3 = vc_class;
	if (vc_class_3 == 0u)
		return vc_class;
	vc_object_cache_handle = MEM32(item_2 + 0x44u);
	edi = vc_class_3 + 0x60u;
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			return vc_class;
		vcObjectCacheHandle = vc_object_cache_handle;
		vc_class = vcClassByType(vc_object_cache_handle >> 16);
		vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = vc_object_cache_data;
		ebp = vc_object_cache_data;
	}
	else
		ebp = vc_class;
	if (ebp == 0u)
		return vc_class;
	esi = MEM32(edi + 0x1Cu) + esi * 3u * 8u;
	edx = x86_urem64(0u, saved_esi, MEM32(vc_class_3 + 4u));
	vc_class = MEM32(esi + 0xCu);
	if (vc_class == 0u)
		return vc_class;
	if ((MEM8(edi + 8u) & 4u) != 0u)
		stack = 1u;
	camera_3 = camera;
	RenderMaterialBind(stack_C + edx * 9u * 4u + 0xC0u, camera_3, &ignored, &ignored_2);
	if ((MEM8(vc_class_3) & 2u) == 0u)
	{
		VertexBufferSetStream(MEM32(edi));
		edi = MEM32(edi + 4u) + MEM32(esi);
		if ((MEM8(ebp + 0x34u) & 0x40u) != 0u || stack != 0u)
		{
			count = 0u;
			more_lights = 0u;
			lights = 0u;
		}
		else
		{
			eax = stack_C;
			count = 3u;
			more_lights = eax + 0x1E8u;
			lights = eax + 0x1F4u;
		}
		LightEnableFromObjectLists(lights, more_lights, count);
		TransformSetOrDefault(item_4);
		x86_call(D3DDevice_SetIndices, 0x00146596u, 2, 0u, edi);
		vc_class = x86_call(D3DDevice_DrawIndexedVertices, 0x001465A5u, 3, 5u, MEM32(esi + 0x10u), MEM32(esi + 0x14u));
		return vc_class;
	}
	camera_2 = camera_5;
	return MeshDrawIndexedGeometry(camera_2, stack_C, edi, ebp, esi, camera_2, item_4);
}

void vcObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Destroy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectSpawnInstancesFromBoxFiltered_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EffectSpawnInstancesFromBoxFiltered(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Reload(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RayIntersectObjectHierarchy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RayIntersectObjectHierarchy(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CollisionSweepObjectHierarchy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CollisionSweepObjectHierarchy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectAddRefSlot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectAddRefSlot(ARG32(0), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectCacheResolve_entry(void)
{
	g_eax = ObjectCacheResolve(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectGetRefSlotArray_entry(void)
{
	g_eax = ObjectGetRefSlotArray(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EffectInstanceOrientFromPosition_entry(void)
{
	EffectInstanceOrientFromPosition(g_esi, ARG32(0));
	g_esp += 4u;
}

void SceneObjectCopyBoundsAndChildCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectCopyBoundsAndChildCount(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectSetChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectSetChild(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectPieceReset_entry(void)
{
	EffectPieceReset(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectSetMorphStartTime_entry(void)
{
	vcObjectSetMorphStartTime(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectSetMorphMode_entry(void)
{
	vcObjectSetMorphMode(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectSetMorphBlend_entry(void)
{
	vcObjectSetMorphBlend(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void EffectPiecesActivate_entry(void)
{
	EffectPiecesActivate(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EffectPiecesDeactivate_entry(void)
{
	EffectPiecesDeactivate(ARG32(0));
	g_esp += 4u;
}

void vcObject_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectQueueDraw(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcObject_Register(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectDrawIndexed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectDrawIndexed(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
