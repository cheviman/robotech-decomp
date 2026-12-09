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
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x21Cu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013A71Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x14u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x0013A72Cu, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The vcObject class destroy: lets go of its model (+0xBC) and of each child object (the count at
   +0x1E4, 0x24 bytes each from +0xC0), takes it out of the scene, lets go of the objects in its two
   lists of three (+0x1E8, +0x1F4) and frees it. */
uint32_t vcObject_Destroy(uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ptr = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	ebx = object;
	handle = vcObject_model(ebx);
	x86_call(vcObjectRelease_entry, 0x0013A753u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	esi = 0u;
	if (vcObject_child_count(ebx) > 0)
	{
		edi = ebx + 0xC0u;
		do
		{
			handle = MEM32(edi);
			x86_call(vcObjectRelease_entry, 0x0013A770u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			esi++;
			edi += 0x24u;
		} while ((int32_t)esi < vcObject_child_count(ebx));
	}
	edx = saved_handle;
	object = ebx;
	handle = edx;
	g_edx = edx;
	x86_call(vcSceneObjectRemove_entry, 0x0013A78Cu, 2, handle, object);
	edx = g_edx;
	esi = 0u;
	edi = ebx + 0x1E8u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		handle = eax;
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x0013A7A3u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < 3);
	esi = 0u;
	edi = ebx + 0x1F4u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		handle = eax;
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x0013A7C3u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < 3);
	ptr = ebx;
	g_edx = edx;
	x86_call(crt_free, 0x0013A7D5u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcObject class collect: collects its model and each child object, and hands back the changed bits
   with theirs. */
uint32_t vcObject_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, list_2 = 0;

	ebx = object;
	list_2 = list;
	handle = vcObject_model(ebx);
	eax = x86_call(vcObjectCollectChanged_entry, 0x0013A7F8u, 2, handle, list_2);
	ebp = changed | eax;
	esi = 0u;
	if (vcObject_child_count(ebx) <= 0)
	{
		eax = ebp;
		return eax;
	}
	edi = ebx + 0xC0u;
	do
	{
		list_2 = list;
		handle = MEM32(edi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x0013A821u, 2, handle, list_2);
		ebp |= eax;
		esi++;
		edi += 0x24u;
	} while ((int32_t)esi < vcObject_child_count(ebx));
	eax = ebp;
	return eax;
}

/* Filters the valid objects of the object's arrays at +0x1E8 and +0x1F4 with
   ObjectArrayFilterValidObjects and then spawns through SceneGraphCollectObjectsWithTransform, unless
   the object's +0x90 flag bit 1 is set. */
uint32_t EffectSpawnInstancesFromBoxFiltered(uint32_t esi, uint32_t query_box, uint32_t query_sphere)
{
	uint32_t box = 0, capacity = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, flagged_only = 0, frame = 0, handles = 0, handles_2 = 0, matrix = 0, position = 0, present_count = 0, present_handles = 0, second_capacity = 0, second_count = 0, second_handles = 0, second_present_count = 0, second_present_handles = 0, sphere = 0, sphere_2 = 0;
	uint32_t saved_query_sphere = 0, saved_query_box = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	saved_query_box = query_box;
	saved_query_sphere = query_sphere;
	eax = 0u;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0u;
	if ((MEM8(esi + 0x90u) & 2u) == 0u)
	{
		sphere = query_sphere;
		ebx = esi + 0x1F4u;
		handles = ebx;
		count = 3u;
		eax = ObjectArrayFilterValidObjects(count, handles, sphere);
		sphere = saved_query_sphere;
		ebp = esi + 0x1E8u;
		handles = ebp;
		count = 3u;
		edi = eax;
		eax = ObjectArrayFilterValidObjects(count, handles, sphere);
		second_count = frame;
		count_2 = frame + 4u;
		flagged_only = 1u;
		second_present_handles = ebp;
		second_present_count = eax;
		present_handles = ebx;
		present_count = edi;
		second_handles = esi + eax * 4u + 0x1E8u;
		second_capacity = 3u - eax;
		handles_2 = esi + edi * 4u + 0x1F4u;
		capacity = 3u - edi;
		sphere_2 = saved_query_sphere;
		box = saved_query_box;
		position = esi + 0x24u;
		matrix = esi;
		eax = SceneGraphCollectObjectsWithTransform(matrix, position, box, sphere_2, capacity, handles_2, second_capacity, second_handles, present_count, present_handles, second_present_count, second_present_handles, flagged_only, count_2, second_count);
	}
	g_esp = g_esp + 8u;
	return eax;
}

/* The vcObject size in bytes: 0x21C, plus the sizes of its model and each child object when asked with
   the children; 0 if it has no model. */
uint32_t vcObject_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, what = 0;

	ebp = object;
	eax = vcObject_model(ebp);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = 0u;
			return eax;
		}
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
	}
	else
		eax = vcObjectCacheData;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = with_children;
	if (eax == 0u)
	{
		eax = 0x21Cu;
		return eax;
	}
	what = eax;
	handle = vcObject_model(ebp);
	eax = x86_call(vcObjectGetSize_entry, 0x0013A93Au, 2, handle, what);
	edi = eax + 0x21Cu;
	esi = 0u;
	if (vcObject_child_count(ebp) <= 0)
	{
		eax = edi;
		return eax;
	}
	ebx = ebp + 0xC0u;
	do
	{
		what = with_children;
		handle = MEM32(ebx);
		eax = x86_call(vcObjectGetSize_entry, 0x0013A965u, 2, handle, what);
		edi += eax;
		esi++;
		ebx += 0x24u;
	} while ((int32_t)esi < vcObject_child_count(ebp));
	eax = edi;
	return eax;
}

/* The vcObject class reload: skips the 0x38 bytes of its place and settings, reloads its model (+0xBC,
   vcObjectReload), then reads the count of its children and reloads each child object (0x24 bytes apart
   from +0xC0). Hands back 1. */
uint32_t vcObject_Reload(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file = 0, frame = 0, handle = 0, ignored = 0, to = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	MEM32(frame) = arg0;
	MEM32(frame + 4u) = arg1;
	MEM32(frame + 8u) = arg2;
	MEM32(frame + 0xCu) = arg3;
	MEM32(frame + 0x10u) = arg4;
	MEM32(frame + 0x14u) = arg5;
	MEM32(frame + 0x18u) = arg6;
	ebx = MEM32(frame + 0xCu);
	eax = MEM32(ebx + 0xBCu);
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
	esi = MEM32(frame + 4u);
	bytes = 0x38u;
	file = esi;
	MEM32(frame + 0xCu) = MEM32(eax + 4u);
	x86_call(vcFileSkip_entry, 0x0013A9F4u, 2, file, bytes);
	handle = MEM32(ebx + 0xBCu);
	file = esi;
	x86_call(vcObjectReload_entry, 0x0013AA01u, 2, file, handle);
	to = frame + 0xCu;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0013AA0Cu, 2, file, to);
	ignored = g_edx;
	edi = 0u;
	if ((int32_t)MEM32(frame + 0xCu) <= 0)
	{
		eax = 1u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	ebx += 0xC0u;
	do
	{
		handle = MEM32(ebx);
		file = esi;
		x86_call(vcObjectReload_entry, 0x0013AA29u, 2, file, handle);
		edi++;
		ebx += 0x24u;
	} while ((int32_t)edi < (int32_t)MEM32(frame + 0xCu));
	eax = 1u;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* Resolves an object handle through vcObjectCache, and either calls RayIntersectTriangleListNearest on
   its geometry or, when the sub-object at 0xBC has children, walks the child list transforming each via
   MatrixMultiply4x4 and calling RayIntersectTransformedBox to intersect the ray. */
uint32_t RayIntersectObjectHierarchy(uint32_t handle, uint32_t probe_ray, uint32_t flags, uint32_t query)
{
	uint8_t arg6 = 0;
	uint32_t arg0 = 0, box = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, hit = 0, hit_2 = 0, left = 0, position = 0, position_2 = 0, ray = 0, ray_2 = 0, result = 0, right = 0, rotation = 0, transform = 0, triangles = 0;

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
			ecx = vcClassByType(ebp >> 16);
			edx = ebp;
			vcObjectCacheHandle = edx;
			esi = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi;
			eax = esi;
		}
	}
	else
	{
		esi = vcObjectCacheData;
		eax = esi;
	}
	ecx = MEM32(eax + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			esi = ecx;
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
			right = frame + 0x30u;
			left = edi + 0x18u;
			result = frame + 0x70u;
			MatrixMultiply4x4(result, left, right);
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
			hit_2 = MEM32(frame + 0xC0u);
			MEM32(frame + 0x2Cu) = edx;
			edx = MEM32(frame + 0xA8u);
			MEM32(frame + 4u) = ecx;
			ray_2 = MEM32(frame + 0xB8u);
			MEM32(frame + 8u) = edx;
			handle_2 = ebp;
			position_2 = frame;
			rotation = frame + 0xCu;
			box = edi;
			eax = RayIntersectTransformedBox(box, rotation, position_2, handle_2, ray_2, hit_2);
			if (eax != 0u && (MEM8(frame + 0xBCu) & 1u) != 0u)
				break;
			eax = MEM32(esi + 0x10u);
			ebx++;
			edi += 0x80u;
		} while ((int32_t)ebx < (int32_t)eax);
		g_esp = g_esp + 0xC4u;
		return eax;
	}
	hit = MEM32(frame + 0xC0u);
	arg6 = (uint8_t)MEM32(frame + 0xBCu);
	ray = MEM32(frame + 0xB8u);
	count = ebp;
	position = eax + 0x24u;
	transform = eax;
	triangles = MEM32(esi + 0x5Cu);
	arg0 = ecx;
	eax = RayIntersectTriangleListNearest(arg0, triangles, transform, position, count, ray, arg6, hit);
	g_esp = g_esp + 0xC4u;
	return eax;
}

/* Resolves an object handle through vcObjectCache and walks the sub-object's child list, transforming
   each child via MatrixMultiply4x4 and calling SphereSweepAgainstBox and SphereSweepAgainstTriangles to
   find the closest collision hit. */
uint32_t CollisionSweepObjectHierarchy(uint32_t handle, uint32_t sweep_trace)
{
	uint32_t arg3 = 0, arg4 = 0, box = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entries = 0, esi = 0, frame = 0, left = 0, position = 0, position_2 = 0, result = 0, right = 0, segment = 0, segment_2 = 0, trace = 0, trace_2 = 0, transform = 0, transform_2 = 0;
	uint32_t saved_sweep_trace = 0;

	g_esp = g_esp - 0xB0u;
	frame = g_esp;
	saved_sweep_trace = sweep_trace;
	edx = vcObjectCacheHandle;
	ebp = handle;
	if (ebp != edx)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
		{
			edi = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			ecx = vcClassByType(ebp >> 16);
			edx = ebp;
			vcObjectCacheHandle = edx;
			edi = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
			eax = edi;
		}
	}
	else
	{
		edi = vcObjectCacheData;
		eax = edi;
	}
	ecx = MEM32(eax + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			edi = ecx;
		}
	}
	ecx = MEM32(edi + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		MEM32(frame + 0x30u) = MEM32(eax);
		MEM32(frame + 0x34u) = MEM32(eax + 0xCu);
		MEM32(frame + 0x38u) = MEM32(eax + 0x18u);
		ecx = MEM32(edi + 0x58u);
		MEM32(frame + 0x40u) = MEM32(eax + 4u);
		MEM32(frame + 0x44u) = MEM32(eax + 0x10u);
		MEM32(frame + 0x48u) = MEM32(eax + 0x1Cu);
		MEM32(frame + 0x50u) = MEM32(eax + 8u);
		MEM32(frame + 0x54u) = MEM32(eax + 0x14u);
		MEM32(frame + 0x58u) = MEM32(eax + 0x20u);
		MEM32(frame + 0x60u) = MEM32(eax + 0x24u);
		edx = MEM32(eax + 0x28u);
		MEM32(frame + 0x68u) = MEM32(eax + 0x2Cu);
		eax = MEM32(edi + 0x10u);
		ebx = 0u;
		MEM32(frame + 0x3Cu) = 0u;
		MEM32(frame + 0x4Cu) = 0u;
		MEM32(frame + 0x5Cu) = 0u;
		MEM32(frame + 0x64u) = edx;
		MEM32(frame + 0x6Cu) = 0x3F800000u;
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0xB0u;
			return eax;
		}
		esi = ecx + 0x28u;
		do
		{
			right = frame + 0x30u;
			left = esi + 0x18u;
			result = frame + 0x70u;
			MatrixMultiply4x4(result, left, right);
			ecx = MEM32(frame + 0x70u);
			edx = MEM32(frame + 0x80u);
			MEM32(frame + 0x14u) = MEM32(frame + 0x90u);
			MEM32(frame + 0x20u) = MEM32(frame + 0x94u);
			eax = MEM32(frame + 0x98u);
			MEM32(frame + 0xCu) = ecx;
			ecx = MEM32(frame + 0x74u);
			MEM32(frame + 0x10u) = edx;
			edx = MEM32(frame + 0x84u);
			MEM32(frame + 0x2Cu) = eax;
			eax = MEM32(frame + 0xA8u);
			MEM32(frame + 0x18u) = ecx;
			ecx = MEM32(frame + 0x78u);
			MEM32(frame + 0x1Cu) = edx;
			edx = MEM32(frame + 0x88u);
			MEM32(frame + 8u) = eax;
			eax = saved_sweep_trace;
			trace_2 = eax;
			MEM32(frame + 0x24u) = ecx;
			ecx = MEM32(frame + 0xA0u);
			segment_2 = eax;
			MEM32(frame + 0x28u) = edx;
			edx = MEM32(frame + 0xA4u);
			MEM32(frame) = ecx;
			arg3 = ebp;
			MEM32(frame + 4u) = edx;
			position_2 = frame;
			transform_2 = frame + 0xCu;
			box = esi;
			SphereSweepAgainstBox(box, transform_2, position_2, arg3, segment_2, trace_2);
			eax = MEM32(edi + 0x10u);
			ebx++;
			esi += 0x80u;
		} while ((int32_t)ebx < (int32_t)eax);
		g_esp = g_esp + 0xB0u;
		return eax;
	}
	edx = sweep_trace;
	trace = edx;
	segment = edx;
	arg4 = ebp;
	position = eax + 0x24u;
	transform = eax;
	entries = MEM32(edi + 0x5Cu);
	count = ecx;
	eax = SphereSweepAgainstTriangles(count, entries, transform, position, arg4, segment, trace);
	g_esp = g_esp + 0xB0u;
	return eax;
}

/* Resolves the handles arg0 and arg3 through vcClassByType, and when the arg3 object has byte 0x2C bit 1
   set while the arg0 object's byte 0x90 bit 2 is clear, scans the arg0 object's three-entry slot array
   at 0x1E8 for arg3 and, if absent, addrefs it with vcObjectAddRef and stores it there. */
uint32_t ObjectAddRefSlot(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	eax = handle;
	ecx = vcObjectCacheHandle;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			ecx = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	edx = object_handle;
	if (edx != ecx)
	{
		if (edx == 0u || (edx & ~0xFFFFFFu) != 0u)
			return eax;
		ecx = vcClassByType(edx >> 16);
		vcObjectCacheHandle = edx;
		eax = MEM32((edx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
		vcObjectCacheData = eax;
	}
	if (eax == 0u || (MEM8(eax + 0x2Cu) & 1u) == 0u || (MEM8(edi + 0x90u) & 2u) != 0u)
		return eax;
	esi = 0u;
	ecx = edi + 0x1E8u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == edx)
			return eax;
		if (eax == 0u)
			break;
		esi++;
		ecx += 4u;
		if ((int32_t)esi >= 3)
			return eax;
	}
	handle = edx;
	x86_call(vcObjectAddRef_entry, 0x0013AFBCu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(edi + esi * 4u + 0x1E8u) = eax;
	return eax;
}

/* Resolves a vcObjectCacheHandle to the object it names, reusing vcObjectCacheData when the handle
   matches and otherwise indexing the table at vcClassByType(handle >> 16) + 0x6Cu by (handle & 0xFFFFu)
   * 0x4Cu, then writing the object pointer (data + 0x1F4) through arg1 and returning 3. */
uint32_t ObjectCacheResolve(uint32_t handle, uint32_t object_out)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(object_out) = vcObjectCacheData + 0x1F4u;
		eax = 3u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(object_out) = 0x1F4u;
		eax = 3u;
		return eax;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(object_out) = eax + 0x1F4u;
	eax = 3u;
	return eax;
}

/* Resolves the object handle through vcClassByType and writes the address of its three-entry reference
   slot array at 0x1E8 (the one ObjectAddRefSlot fills) into arg1, returning 3. */
uint32_t ObjectGetRefSlotArray(uint32_t handle, uint32_t slots_out)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(slots_out) = vcObjectCacheData + 0x1E8u;
		eax = 3u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(slots_out) = 0x1E8u;
		eax = 3u;
		return eax;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(slots_out) = eax + 0x1E8u;
	eax = 3u;
	return eax;
}

/* Sets the instance's 3x3 matrix (at the object's start, position at +0x24) to the orthonormal basis
   built from the direction between its position and arg0, zeroing the direction's y when flag bit 8 of
   +0x1E0 is set, using VectorNormalize and Matrix3x3Transpose. */
void EffectInstanceOrientFromPosition(uint32_t esi, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0, ignored = 0, matrix = 0, out = 0, vector = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0x3F800000u;
	MEM32(frame + 8u) = 0u;
	ebx = esi + 0x24u;
	ecx = position;
	eax = frame + 0x24u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	if ((MEM8(esi + 0x1E0u) & 8u) != 0u)
		MEM32(frame + 0x28u) = 0u;
	vector = frame + 0x24u;
	VectorNormalize(vector, &ignored, &ignored64);
	ebx = frame;
	ecx = frame + 0x24u;
	eax = frame + 0xCu;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = frame + 0xCu;
	VectorNormalize(vector, &ignored, &ignored64);
	ebx = frame + 0x24u;
	ecx = frame + 0xCu;
	eax = frame + 0x18u;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = frame + 0x18u;
	VectorNormalize(vector, &ignored, &ignored64);
	matrix = frame + 0xCu;
	out = esi;
	Matrix3x3Transpose(out, matrix);
	g_esp = g_esp + 0x30u;
}

/* Copies the source scene object's bounds, hit bounds, child count and child object list into the object
   cached by vcObjectCacheHandle, releasing old children with vcObjectRelease and re-inserting bounds
   with SceneObjectInsertBoundsAndHitBounds. */
void SceneObjectCopyBoundsAndChildCount(uint32_t handle, uint32_t model_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, position = 0, rotation = 0;
	uint32_t stack = 0;

	eax = handle;
	ecx = vcObjectCacheHandle;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	edi = model_handle;
	if (edi != ecx && edi != 0u && (edi & ~0xFFFFFFu) == 0u)
	{
		ecx = vcClassByType(edi >> 16);
		vcObjectCacheHandle = edi;
		vcObjectCacheData = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	}
	handle = edi;
	x86_call(vcObjectAddRef_entry, 0x0013B2B5u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = MEM32(esi + 0xBCu);
	x86_call(vcObjectRelease_entry, 0x0013B2C1u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	ebp = 0u;
	MEM32(esi + 0xBCu) = edi;
	if (edi != 0u)
	{
		if (edi != vcObjectCacheHandle)
		{
			if ((edi & ~0xFFFFFFu) != 0u)
				edi = 0u;
			else
			{
				vcObjectCacheHandle = edi;
				edi = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(edi >> 16) + 0x6Cu));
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
				handle = MEM32(ebx);
				x86_call(vcObjectRelease_entry, 0x0013B3BBu, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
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
			object = edi;
			eax = SceneObjectGetChildCount(object);
			MEM32(esi + 0x200u) = eax;
		}
		position = esi + 0x24u;
		rotation = esi;
		object = esi;
		SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_3);
		return;
	}
	edi = 0u;
	if ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u))
	{
		ebx = esi + 0xC0u;
		do
		{
			handle = MEM32(ebx);
			x86_call(vcObjectRelease_entry, 0x0013B2EAu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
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
	position = esi + 0x24u;
	rotation = esi;
	object = esi;
	MEM32(esi + 0x78u) = 0x7F7FFFFFu;
	MEM32(esi + 0x7Cu) = 0x7F7FFFFFu;
	MEM32(esi + 0x80u) = 0x7F7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_3);
}

/* Stores the given object as the child at index arg1 in the cached scene object's child array, adding a
   reference with vcObjectAddRef and releasing the previous child with vcObjectRelease. */
void SceneObjectSetChild(uint32_t handle, uint32_t index, uint32_t child_handle)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		edi = index;
		if ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u))
		{
			ebx = child_handle;
			handle = ebx;
			x86_call(vcObjectAddRef_entry, 0x0013B4C2u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edx = edi * 9u;
			eax = MEM32(esi + edx * 4u + 0xC0u);
			esi = esi + edx * 4u + 0xC0u;
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x0013B4D9u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = ebx;
		}
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		edi = index;
		if ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u))
		{
			ebx = child_handle;
			handle = ebx;
			x86_call(vcObjectAddRef_entry, 0x0013B4C2u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edx = edi * 9u;
			eax = MEM32(esi + edx * 4u + 0xC0u);
			esi = esi + edx * 4u + 0xC0u;
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x0013B4D9u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = ebx;
		}
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	esi = eax;
	edi = index;
	if ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u))
	{
		ebx = child_handle;
		handle = ebx;
		x86_call(vcObjectAddRef_entry, 0x0013B4C2u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edx = edi * 9u;
		eax = MEM32(esi + edx * 4u + 0xC0u);
		esi = esi + edx * 4u + 0xC0u;
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x0013B4D9u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = ebx;
	}
}

/* For piece arg1 of the piece array at +0xC4 (count at +0x1E4), sets the piece's time to vcGameTime,
   zeroes its value and clears flag bit 1. */
void EffectPieceReset(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, ecx = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		ecx = index;
		if ((int32_t)ecx <= (int32_t)MEM32(eax + 0x1E4u))
		{
			eax += ecx * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		ecx = index;
		if ((int32_t)ecx <= (int32_t)MEM32(eax + 0x1E4u))
		{
			eax += ecx * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ecx = index;
	if ((int32_t)ecx <= (int32_t)MEM32(eax + 0x1E4u))
	{
		eax += ecx * 9u * 4u;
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
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x210u) = start_time;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x210u) = start_time;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x210u) = start_time;
}

/* Sets +0x200 (morph_mode) of the vcObject a handle names: the bits vcMeshSubmitGeometry reads to pick
   the two vertex frames of its meshes (1 loops through them, 2 ping-pong, 4 plays them once, 8 holds two
   frames blended, 0x10 loops a range). ThrustEffectSetBoost sets 8. */
void vcObjectSetMorphMode(uint32_t handle, uint32_t mode)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x200u) = mode;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x200u) = mode;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x200u) = mode;
}

/* Sets +0x204, +0x208 and +0x20C of the vcObject a handle names: the two vertex frames to hold
   (morph_frame_a, morph_frame_b: in mode 0x10 the ends of the range) and the fraction between them
   (morph_blend). ThrustEffectSetBoost passes frames 0 and 5 and the boost, so a thrust flame follows the
   speed. */
void vcObjectSetMorphBlend(uint32_t handle, uint32_t frame_a, uint32_t frame_b, uint32_t blend)
{
	uint32_t eax = 0;

	eax = handle;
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
	MEM32(eax + 0x204u) = frame_a;
	MEM32(eax + 0x208u) = frame_b;
	MEM32(eax + 0x20Cu) = blend;
}

/* Sets flag bit 0x10 of +0x1E0, records vcGameTime at +0x214 and arg1 at +0x218, i.e. marks the effect's
   pieces active with a start time and a value. */
void EffectPiecesActivate(uint32_t handle, uint32_t duration_ms)
{
	uint32_t eax = 0;

	eax = handle;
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
	MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) | 0x10u;
	MEM32(eax + 0x214u) = vcGameTime;
	MEM32(eax + 0x218u) = duration_ms;
}

/* Clears flag bit 0x10 of the object's +0x1E0, the counterpart of EffectPiecesActivate. */
void EffectPiecesDeactivate(uint32_t handle)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) & ~0x10u;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x1E0u) = MEM32(0x1E0u) & ~0x10u;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) & ~0x10u;
}

/* The vcObject class copy: fills the new object from the given one (0x87 words), then gives it the same
   model (SceneObjectCopyBoundsAndChildCount) and the same children (SceneObjectSetChild), copies its
   scene object part and clears its two lists of effects. Hands back the new object. */
uint32_t vcObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t child_handle = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, from = 0, index = 0, model_handle = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	edx = handle;
	if (edx != vcObjectCacheHandle)
	{
		if (edx == 0u || (edx & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(edx >> 16);
			vcObjectCacheHandle = edx;
			ebx = MEM32((edx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	ebp = source;
	eax = 0u;
	x86_rep_movs32(ebx, ebp, 0x87u);
	MEM32(ebx + 0xBCu) = 0u;
	MEM32(ebx + 0x1E4u) = 0u;
	if (vcObject_child_count(ebp) > 0)
	{
		ecx = ebx + 0xC0u;
		do
		{
			MEM32(ecx) = 0u;
			ecx += 0x24u;
			eax++;
		} while ((int32_t)eax < vcObject_child_count(ebp));
	}
	model_handle = vcObject_model(ebp);
	handle = edx;
	SceneObjectCopyBoundsAndChildCount(handle, model_handle);
	esi = 0u;
	if ((int32_t)MEM32(ebx + 0x1E4u) > 0)
	{
		edi = ebp + 0xC0u;
		do
		{
			child_handle = MEM32(edi);
			index = esi;
			handle = saved_handle;
			SceneObjectSetChild(handle, index, child_handle);
			edi += 0x24u;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(ebx + 0x1E4u));
	}
	from = ebp;
	handle = saved_handle;
	x86_call(vcSceneObjectCopy_entry, 0x0013B870u, 2, handle, from);
	MEM32(ebx + 0x1E8u) = 0u;
	MEM32(ebx + 0x1ECu) = 0u;
	MEM32(ebx + 0x1F0u) = 0u;
	MEM32(ebx + 0x1F4u) = 0u;
	MEM32(ebx + 0x1F8u) = 0u;
	MEM32(ebx + 0x1FCu) = 0u;
	eax = ebx;
	return eax;
}

/* The vcObject class load: hands back 0 for a file older than version 3; otherwise reads its position,
   rotation and flags (+0x90), loads its model and takes its bounds and children from it
   (SceneObjectCopyBoundsAndChildCount), loads each child object, skips the words older versions hold,
   puts it where it was read (SceneObjectSetTransform) and sets its flags 4 and 0x10, out of the scene's
   two trees (vcSceneObjectChangeFlags). Hands back 1. */
uint32_t vcObject_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t buffer = 0, clear = 0, count = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, file = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, model_handle = 0, position = 0, set = 0, to = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	MEM32(frame + 0x14u) = arg0;
	MEM32(frame + 0x18u) = arg1;
	MEM32(frame + 0x1Cu) = arg2;
	MEM32(frame + 0x20u) = arg3;
	MEM32(frame + 0x24u) = arg4;
	MEM32(frame + 0x28u) = arg5;
	MEM32(frame + 0x2Cu) = arg6;
	if (MEM32(frame + 0x1Cu) < 3u)
	{
		eax = 0u;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	esi = MEM32(frame + 0x18u);
	edi = MEM32(frame + 0x20u);
	count = 1u;
	buffer = edi + 0x24u;
	file = esi;
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	buffer = edi;
	file = esi;
	FileReadMatrix(file, buffer);
	to = edi + 0x1E0u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0013B8EEu, 2, file, to);
	ignored_2 = g_edx;
	to = edi + 0x90u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0013B8FBu, 2, file, to);
	ignored_2 = g_edx;
	file = esi;
	eax = x86_call(vcObjectLoad_entry, 0x0013B901u, 1, file);
	ebp = MEM32(frame + 0x14u);
	ebx = eax;
	model_handle = ebx;
	handle = ebp;
	SceneObjectCopyBoundsAndChildCount(handle, model_handle);
	handle = ebx;
	x86_call(vcObjectRelease_entry, 0x0013B914u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	to = frame + 0x20u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0013B91Fu, 2, file, to);
	ignored_2 = g_edx;
	ebx = 0u;
	if ((int32_t)MEM32(frame + 0x20u) > 0)
	{
		ebp = edi + 0xC0u;
		do
		{
			file = esi;
			eax = x86_call(vcObjectLoad_entry, 0x0013B938u, 1, file);
			MEM32(ebp) = eax;
			ebx++;
			ebp += 0x24u;
		} while ((int32_t)ebx < (int32_t)MEM32(frame + 0x20u));
		ebp = MEM32(frame + 0x14u);
	}
	if (MEM32(edi + 0x1E4u) == 0u)
		MEM32(edi + 0x90u) = MEM32(edi + 0x90u) | 2u;
	ebx = MEM32(frame + 0x1Cu);
	if (ebx < 7u)
	{
		to = frame + 0x1Cu;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x0013B973u, 2, file, to);
		ignored_2 = g_edx;
	}
	if (ebx < 5u)
	{
		count = 1u;
		buffer = frame;
		file = esi;
		FileReadQuads(file, buffer, count);
	}
	if (ebx < 6u)
	{
		to = frame + 0x1Cu;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x0013B99Bu, 2, file, to);
		ignored_2 = g_edx;
	}
	if (ebx > 7u && ebx < 9u)
	{
		to = frame + 0x1Cu;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x0013B9B3u, 2, file, to);
		ignored_2 = g_edx;
	}
	position = edi + 0x24u;
	matrix = edi;
	handle = ebp;
	SceneObjectSetTransform(handle, matrix, position);
	clear = 0u;
	set = 0x14u;
	handle = ebp;
	x86_call(vcSceneObjectChangeFlags_entry, 0x0013B9CBu, 3, handle, set, clear);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	eax = 1u;
	g_esp = g_esp + 0x30u;
	return eax;
}

/* Spawns one effect object per entry of the emitter's entry list via ArrayAppendSlot, positioning each
   with Matrix4x4FromRotationAndTranslation and gating emission on the object's flags, vcGameTime and the
   BoxGetCornersByDirection corner test. */
uint32_t vcObjectQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull, uint32_t sphere)
{
	uint32_t zero = 0;
	uint8_t eax_2 = 0;
	uint32_t arg0 = 0, box = 0, box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, list_index = 0, new_planes = 0, out = 0, planes = 0, planes_2 = 0, position = 0, position_2 = 0, query_box = 0, query_sphere = 0, rotation = 0, rotation_2 = 0, translation = 0;
	uint32_t stack_A4 = 0, stack_A8 = 0, saved_sphere = 0, saved_skip_cull = 0, saved_camera = 0, saved_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	saved_handle = handle;
	saved_camera = camera;
	saved_skip_cull = skip_cull;
	saved_sphere = sphere;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	eax_2 = MEM8(esi + 0x1E0u);
	edi = camera;
	ebp = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	MEM32(frame + 0x14u) = 0x7Fu;
	if ((eax_2 & 4u) != 0u)
	{
		position = edi;
		EffectInstanceOrientFromPosition(esi, position);
	}
	eax = MEM32(esi + 0xBCu);
	if (eax != vcObjectCacheHandle)
	{
		if (eax != ebp && (eax & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
		ebp = vcObjectCacheData;
	eax = edi + 0x290u;
	MEM32(frame + 4u) = eax;
	ebx = MEM32(frame + 4u);
	ecx = sphere;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(frame) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	edx = MEM32(ebp + 8u);
	ecx = 0u;
	MEMF(frame) = (float)x87_round(x87_round(FLOAT_AT(frame) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(edi));
	if ((int32_t)edx > 0)
	{
		edi = ebp + 0x18u;
		do
		{
			f0 = FLOAT_AT(edi);
			t2 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (f0 < t2)
				break;
			f0 = FLOAT_AT(edi);
			t3 = FLOAT_AT(frame);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (f0 > t3)
				break;
			eax = MEM32(esi + 0x1E4u);
			edi += 4u;
			MEM32(frame + 0xCu) = MEM32(frame + 0xCu) + eax;
			ecx++;
		} while ((int32_t)ecx < (int32_t)edx);
		edi = saved_camera;
	}
	if ((int32_t)MEM32(ebp + 0xCu) <= (int32_t)MEM32(frame + 0xCu))
	{
		g_esp = g_esp + 0x90u;
		return eax;
	}
	position_2 = esi + 0x24u;
	rotation = esi;
	planes_2 = edi + 0x90u;
	new_planes = frame + 0x30u;
	PlaneSetTransformInverse(new_planes, planes_2, rotation, position_2);
	if (saved_skip_cull == 0u)
	{
		box_2 = esi + 0x60u;
		planes = frame + 0x30u;
		BoxClassifyAgainstPlanes(planes, box_2, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x90u;
			return eax;
		}
		zero = eax - 2u == 0u;
		MEM32(frame + 0x14u) = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	corner_b = frame + 0x24u;
	corner_a = frame + 0x18u;
	MEM32(frame) = frame + 0x30u;
	direction = frame + 0x30u;
	box = esi + 0x60u;
	BoxGetCornersByDirection(box, direction, corner_a, corner_b, &ignored, &ignored_2);
	MEM32(frame + 4u) = frame + 0x18u;
	ebx = MEM32(frame);
	ecx = MEM32(frame + 4u);
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(frame + 8u) = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	eax_2 = MEM8(esi + 0x1E0u);
	MEMF(frame) = (float)x87_round(FLOAT_AT(frame + 8u) - FLOAT_AT(frame + 0x3Cu));
	if ((eax_2 & 0x10u) != 0u)
	{
		ecx = MEM32(esi + 0x218u);
		edx = vcGameTime;
		eax = MEM32(esi + 0x214u) + ecx;
		MEM32(frame + 0x10u) = 1u;
		if (eax <= edx)
		{
			g_esp = g_esp + 0x90u;
			return eax;
		}
		eax -= edx;
		MEM32(frame + 8u) = eax;
		f0 = (double)(int32_t)MEM32(frame + 8u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(frame + 8u) = ecx;
		f1 = (double)(int32_t)MEM32(frame + 8u);
		if ((int32_t)ecx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		MEMF(frame + 4u) = (float)x87_round(f0 / f1);
	}
	eax = MEM32(esi + 0x1E4u);
	ebp = 0u;
	if ((int32_t)eax <= 0)
	{
		if ((MEM8(esi + 0x90u) & 2u) == 0u)
		{
			query_sphere = saved_sphere;
			query_box = esi + 0x60u;
			eax = EffectSpawnInstancesFromBoxFiltered(esi, query_box, query_sphere);
		}
		g_esp = g_esp + 0x90u;
		return eax;
	}
	ecx = MEM32(frame + 0x10u) & 1u;
	MEM32(frame + 8u) = ecx;
	ebx = esi + 0xE0u;
	for (;;)
	{
		edx = MEM32(frame + 0x10u);
		MEM32(ebx - 0x1Cu) = edx;
		if (ecx != 0u)
			MEM32(ebx) = MEM32(frame + 4u);
		eax = MEM32(ebx - 0x20u);
		if (eax != vcObjectCacheHandle)
		{
			if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			{
				eax = MEM32(esi + 0x1E4u);
				ebx += 0x24u;
				ebp++;
				if ((int32_t)eax <= (int32_t)ebp)
					break;
				continue;
			}
			vcObjectCacheHandle = eax;
			edx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = eax;
			edi = eax;
		}
		else
			edi = vcObjectCacheData;
		if (edi == 0u)
		{
			eax = MEM32(esi + 0x1E4u);
			ebx += 0x24u;
			ebp++;
			if ((int32_t)eax <= (int32_t)ebp)
				break;
			continue;
		}
		if (ecx == 0u)
		{
			if (MEM32(edi + 0x3Cu) != 1u)
			{
				edx = saved_camera;
				stack_A4 = 0u;
				stack_A8 = edx;
			}
			else
			{
				stack_A4 = 1u;
				stack_A8 = saved_camera;
			}
		}
		else
		{
			stack_A4 = 1u;
			MEM32(ebx) = MEM32(frame + 4u);
			stack_A8 = saved_camera;
		}
		arg0 = stack_A8;
		list_index = stack_A4;
		eax = ArrayAppendSlot(edx, arg0, list_index);
		DrawRecord_depth_BITS(eax) = MEM32(frame);
		ecx = MEM32(frame + 0xCu);
		DrawRecord_object(eax) = saved_handle;
		DrawRecord_draw(eax) = 0x1463B0u;
		MEM32(eax + 0x48u) = ecx + ebp;
		DrawRecord_sort_order(eax) = MEM32(edi + 0x40u);
		edx = MEM32(ebx - 0x20u);
		MEM32(eax + 0x54u) = MEM32(frame + 0x14u);
		translation = esi + 0x24u;
		rotation_2 = esi;
		out = eax;
		DrawRecord_sort_handle(eax) = edx;
		Matrix4x4FromRotationAndTranslation(out, rotation_2, translation);
		ecx = MEM32(frame + 8u);
		eax = MEM32(esi + 0x1E4u);
		ebx += 0x24u;
		ebp++;
		if ((int32_t)eax <= (int32_t)ebp)
			break;
	}
	if ((MEM8(esi + 0x90u) & 2u) == 0u)
	{
		query_sphere = saved_sphere;
		query_box = esi + 0x60u;
		eax = EffectSpawnInstancesFromBoxFiltered(esi, query_box, query_sphere);
	}
	g_esp = g_esp + 0x90u;
	return eax;
}

/* Registers the vcObject class (type 7, room for 0x400 objects) with its callbacks, and its object type
   for the scene with the functions that sweep, ray-test and make effect instances of its hierarchy. */
void vcObject_Register(uint32_t edx)
{
	uint32_t capacity = 0, desc = 0, ecx = 0, frame = 0, functions = 0, type = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	edx = (edx & ~0xFFu) | MEM8(VcObjectText_VA + 0x8u);
	x86_rep_stos32(frame + 0x28u, 0u, 0x17u);
	ecx = MEM32(VcObjectText_VA + 0x4u);
	MEM32(frame + 0x2Cu) = MEM32(VcObjectText_VA);
	capacity = 0x400u;
	desc = frame + 0x28u;
	MEM32(frame + 0x58u) = 4u;
	MEM32(frame + 0x64u) = 0x13A7E0u;
	MEM32(frame + 0x7Cu) = 0x13A8D0u;
	MEM32(frame + 0x5Cu) = 0x13A710u;
	MEM32(frame + 0x74u) = 0x13B790u;
	MEM32(frame + 0x60u) = 0x13A740u;
	MEM32(frame + 0x68u) = 0x13B8B0u;
	MEM32(frame + 0x6Cu) = 0x13A990u;
	MEM32(frame + 0x28u) = 7u;
	MEM32(frame + 0x30u) = ecx;
	MEM8(frame + 0x34u) = edx;
	MEM32(frame + 0x50u) = 9u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0013BE16u, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(frame, 0u, 0xAu);
	functions = frame;
	type = 7u;
	MEM32(frame + 0x20u) = 0x127D80u;
	MEM32(frame + 8u) = 0x13B9E0u;
	MEM32(frame + 0xCu) = 0x13ACB0u;
	MEM32(frame + 0x1Cu) = 0x13AA50u;
	MEM32(frame + 0x10u) = 0x13AEF0u;
	MEM32(frame + 0x14u) = 0x13AFD0u;
	MEM32(frame + 0x18u) = 0x13B050u;
	x86_call(vcSceneObjectRegisterType_entry, 0x0013BE67u, 2, type, functions);
	g_esp = g_esp + 0x84u;
}

/* Resolves the object's vcObjectCacheHandle through vcClassByType and draws its indexed geometry with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices, branching to MeshDrawIndexedGeometry when the
   object's flag bit 2 is set. */
uint32_t ObjectDrawIndexed(uint32_t camera, uint32_t item)
{
	uint32_t arg1 = 0, base_vertex_index = 0, batch = 0, camera_2 = 0, camera_3 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, item_2 = 0, lights = 0, material = 0, material_2 = 0, matrix = 0, more_lights = 0, object = 0, primitive_type = 0, slot = 0, vertex_count = 0;
	uint32_t saved_esi = 0, stack = 0, stack_C = 0, stack_20 = 0, stack_24 = 0, stack_28 = 0, saved_item = 0, saved_camera = 0;

	saved_camera = camera;
	saved_item = item;
	edx = vcObjectCacheHandle;
	ebp = item;
	eax = MEM32(ebp + 0x40u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			stack_C = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			stack_C = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		stack_C = eax;
	}
	ecx = MEM32(stack_C + 0xBCu);
	esi = MEM32(ebp + 0x48u);
	saved_esi = esi;
	stack = 0u;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			return eax;
		edx = ecx;
		eax = vcClassByType(ecx >> 16);
		vcObjectCacheHandle = edx;
		eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
		vcObjectCacheData = eax;
	}
	ebx = eax;
	if (ebx == 0u)
		return eax;
	ecx = MEM32(ebp + 0x44u);
	edi = ebx + 0x60u;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			return eax;
		vcObjectCacheHandle = ecx;
		eax = vcClassByType(ecx >> 16);
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
		vcObjectCacheData = ecx;
		ebp = ecx;
	}
	else
		ebp = eax;
	if (ebp == 0u)
		return eax;
	esi = MEM32(edi + 0x1Cu) + esi * 3u * 8u;
	edx = x86_urem64(0u, saved_esi, MEM32(ebx + 4u));
	eax = MEM32(esi + 0xCu);
	if (eax == 0u)
		return eax;
	if ((MEM8(edi + 8u) & 4u) != 0u)
		stack = 1u;
	camera_2 = camera;
	material = stack_C + edx * 9u * 4u + 0xC0u;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2);
	if ((MEM8(ebx) & 2u) == 0u)
	{
		slot = MEM32(edi);
		VertexBufferSetStream(slot);
		edi = MEM32(edi + 4u) + MEM32(esi);
		if ((MEM8(ebp + 0x34u) & 0x40u) != 0u || stack != 0u)
		{
			stack_20 = 0u;
			stack_24 = 0u;
			stack_28 = 0u;
		}
		else
		{
			eax = stack_C;
			stack_20 = 3u;
			stack_24 = eax + 0x1E8u;
			stack_28 = eax + 0x1F4u;
		}
		lights = stack_28;
		more_lights = stack_24;
		count = stack_20;
		LightEnableFromObjectLists(lights, more_lights, count);
		matrix = saved_item;
		TransformSetOrDefault(matrix);
		base_vertex_index = edi;
		index_data = 0u;
		x86_call(D3DDevice_SetIndices, 0x00146596u, 2, index_data, base_vertex_index);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		index_data_2 = MEM32(esi + 0x14u);
		vertex_count = MEM32(esi + 0x10u);
		primitive_type = 5u;
		eax = x86_call(D3DDevice_DrawIndexedVertices, 0x001465A5u, 3, primitive_type, vertex_count, index_data_2);
		return eax;
	}
	edx = saved_camera;
	item_2 = saved_item;
	camera_3 = edx;
	batch = esi;
	material_2 = ebp;
	arg1 = edi;
	object = stack_C;
	eax = MeshDrawIndexedGeometry(edx, object, arg1, material_2, batch, camera_3, item_2);
	return eax;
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
