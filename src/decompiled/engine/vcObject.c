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
	uint32_t new_object = 0, vc_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013A71Du, 2, 1u, 0x21Cu);
	vc_object = g_eax;
	new_object = vc_object;
	vcSceneObjectInit(handle_2, new_object, 0x14u);
	vc_object = new_object;
	return vc_object;
}

/* The vcObject class destroy: lets go of its model (+0xBC) and of each child object (the count at
   +0x1E4, 0x24 bytes each from +0xC0), takes it out of the scene, lets go of the objects in its two
   lists of three (+0x1E8, +0x1F4) and frees it. */
uint32_t vcObject_Destroy(uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx = 0, handle_ptr = 0, i = 0, vc_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_object = object;
	vcObjectRelease(vcObject_model(vc_object));
	i = 0u;
	if (vcObject_child_count(vc_object) > 0)
	{
		handle_ptr = vc_object + 0xC0u;
		do
		{
			vcObjectRelease(MEM32(handle_ptr));
			i++;
			handle_ptr += 0x24u;
		} while ((int32_t)i < vcObject_child_count(vc_object));
	}
	edx = handle_2;
	vcSceneObjectRemove(edx, vc_object);
	i = 0u;
	handle_ptr = vc_object + 0x1E8u;
	do
	{
		eax = MEM32(handle_ptr);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		i++;
		handle_ptr += 4u;
	} while ((int32_t)i < 3);
	i = 0u;
	handle_ptr = vc_object + 0x1F4u;
	do
	{
		eax = MEM32(handle_ptr);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		i++;
		handle_ptr += 4u;
	} while ((int32_t)i < 3);
	g_edx = edx;
	x86_call(crt_free, 0x0013A7D5u, 1, vc_object);
	eax = g_eax;
	return eax;
}

/* The vcObject class collect: collects its model and each child object, and hands back the changed bits
   with theirs. */
uint32_t vcObject_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, child_ptr = 0, i = 0, vc_object = 0;

	vc_object = object;
	changed_2 = vcObjectCollectChanged(vcObject_model(vc_object), list);
	changed_bits = changed | changed_2;
	i = 0u;
	if (vcObject_child_count(vc_object) <= 0)
		return changed_bits;
	child_ptr = vc_object + 0xC0u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(child_ptr), list);
		changed_bits |= changed_2;
		i++;
		child_ptr += 0x24u;
	} while ((int32_t)i < vcObject_child_count(vc_object));
	return changed_bits;
}

typedef volatile struct
{
	uint32_t second_count;
	uint32_t count;
} EffectSpawnInstancesFromBoxFiltered_Locals;

/* Filters the valid objects of the object's arrays at +0x1E8 and +0x1F4 with
   ObjectArrayFilterValidObjects and then spawns through SceneGraphCollectObjectsWithTransform, unless
   the object's +0x90 flag bit 1 is set. */
uint32_t EffectSpawnInstancesFromBoxFiltered(uint32_t vc_object, uint32_t query_box, uint32_t query_sphere)
{
	EffectSpawnInstancesFromBoxFiltered_Locals *local = NULL;
	uint32_t collected = 0, first_slots = 0, frame = 0, second_slots = 0, sphere = 0, surviving_count = 0, surviving_count_2 = 0;
	uint32_t query_sphere_2 = 0, query_box_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (EffectSpawnInstancesFromBoxFiltered_Locals *)XBOX_PTR(frame);
	query_box_2 = query_box;
	query_sphere_2 = query_sphere;
	collected = 0u;
	local->second_count = 0u;
	local->count = 0u;
	if ((MEM8(vcSceneObject_flags_VA(vc_object)) & 2u) == 0u)
	{
		sphere = query_sphere;
		second_slots = vc_object + 0x1F4u;
		surviving_count = ObjectArrayFilterValidObjects(3u, second_slots, sphere);
		first_slots = vc_object + 0x1E8u;
		surviving_count_2 = surviving_count;
		surviving_count = ObjectArrayFilterValidObjects(3u, first_slots, query_sphere_2);
		collected = SceneGraphCollectObjectsWithTransform(vc_object, vc_object + 0x24u, query_box_2, query_sphere_2, 3u - surviving_count_2, vc_object + surviving_count_2 * 4u + 0x1F4u, 3u - surviving_count, vc_object + surviving_count * 4u + 0x1E8u, surviving_count_2, second_slots, surviving_count, first_slots, 1u, frame + 4u, frame);
	}
	g_esp = g_esp + 8u;
	return collected;
}

/* The vcObject size in bytes: 0x21C, plus the sizes of its model and each child object when asked with
   the children; 0 if it has no model. */
uint32_t vcObject_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t child_ptr = 0, i = 0, model = 0, size = 0, total_size = 0, vc_model = 0, vc_object = 0, with_children_2 = 0;

	vc_object = object;
	model = vcObject_model(vc_object);
	if (model != vcObjectCacheHandle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
		{
			vc_model = 0u;
			return vc_model;
		}
		vcObjectCacheHandle = model;
		vc_model = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
		vcObjectCacheData = vc_model;
	}
	else
		vc_model = vcObjectCacheData;
	if (vc_model == 0u)
	{
		vc_model = 0u;
		return vc_model;
	}
	with_children_2 = with_children;
	if (with_children_2 == 0u)
	{
		vc_model = 0x21Cu;
		return vc_model;
	}
	size = vcObjectGetSize(vcObject_model(vc_object), with_children_2);
	total_size = size + 0x21Cu;
	i = 0u;
	if (vcObject_child_count(vc_object) <= 0)
	{
		vc_model = total_size;
		return vc_model;
	}
	child_ptr = vc_object + 0xC0u;
	do
	{
		size = vcObjectGetSize(MEM32(child_ptr), with_children);
		total_size += size;
		i++;
		child_ptr += 0x24u;
	} while ((int32_t)i < vcObject_child_count(vc_object));
	vc_model = total_size;
	return vc_model;
}

typedef volatile struct
{
	uint32_t handle;
	uint32_t file;
	uint32_t version;
	uint32_t at_C;
	uint32_t unused_4;
	uint32_t unused_5;
	uint32_t unused_6;
} vcObject_Reload_Locals;

/* The vcObject class reload: skips the 0x38 bytes of its place and settings, reloads its model (+0xBC,
   vcObjectReload), then reads the count of its children and reloads each child object (0x24 bytes apart
   from +0xC0). Hands back 1. */
uint32_t vcObject_Reload(uint32_t handle, uint32_t file, uint32_t version, uint32_t object, uint32_t unused_4, uint32_t unused_5, uint32_t unused_6)
{
	vcObject_Reload_Locals *local = NULL;
	uint32_t file_2 = 0, frame = 0, i = 0, model = 0, model_record = 0, object_ptr = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (vcObject_Reload_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->version = version;
	local->at_C = object;
	local->unused_4 = unused_4;
	local->unused_5 = unused_5;
	local->unused_6 = unused_6;
	object_ptr = local->at_C;
	model = vcObject_model(object_ptr);
	if (model != vcObjectCacheHandle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			model_record = 0u;
		else
		{
			vcObjectCacheHandle = model;
			model_record = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
			vcObjectCacheData = model_record;
		}
	}
	else
		model_record = vcObjectCacheData;
	file_2 = local->file;
	local->at_C = MEM32(model_record + 4u);
	vcFileSkip(file_2, 0x38u);
	vcObjectReload(file_2, vcObject_model(object_ptr));
	vcFileReadU32(file_2, frame + 0xCu);
	i = 0u;
	if ((int32_t)local->at_C <= 0)
	{
		model_record = 1u;
		g_esp = g_esp + 0x1Cu;
		return model_record;
	}
	object_ptr += 0xC0u;
	do
	{
		vcObjectReload(file_2, MEM32(object_ptr));
		i++;
		object_ptr += 0x24u;
	} while ((int32_t)i < (int32_t)local->at_C);
	model_record = 1u;
	g_esp = g_esp + 0x1Cu;
	return model_record;
}

/* Resolves an object handle through vcObjectCache, and either calls RayIntersectTriangleListNearest on
   its geometry or, when the sub-object at 0xBC has children, walks the child list transforming each via
   MatrixMultiply4x4 and calling RayIntersectTransformedBox to intersect the ray. */
uint32_t RayIntersectObjectHierarchy(uint32_t handle, uint32_t probe_ray, uint32_t flags, uint32_t query)
{
	uint8_t flags_2 = 0;
	uint32_t cached_record = 0, eax = 0, ecx = 0, edx = 0, frame = 0, handle_2 = 0, i = 0, node_ptr = 0, probe_ray_3 = 0, query_3 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	g_esp = g_esp - 0xC4u;
	frame = g_esp;
	MEM32(frame + 0xB4u) = handle;
	MEM32(frame + 0xB8u) = probe_ray;
	MEM32(frame + 0xBCu) = flags;
	MEM32(frame + 0xC0u) = query;
	edx = vcObjectCacheHandle;
	handle_2 = MEM32(frame + 0xB4u);
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			cached_record = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			cached_record = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_record;
			eax = cached_record;
		}
	}
	else
	{
		cached_record = vcObjectCacheData;
		eax = cached_record;
	}
	vc_object_cache_handle = MEM32(eax + 0xBCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			cached_record = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			cached_record = vc_object_cache_data;
		}
	}
	ecx = MEM32(cached_record + 0x14u);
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
		ecx = MEM32(cached_record + 0x10u);
		MEM32(frame + 0x60u) = edx;
		edx = MEM32(eax + 0x2Cu);
		eax = MEM32(cached_record + 0x58u);
		i = 0u;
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
		node_ptr = eax + 0x28u;
		do
		{
			MatrixMultiply4x4(frame + 0x70u, node_ptr + 0x18u, frame + 0x30u);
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
			query_3 = MEM32(frame + 0xC0u);
			MEM32(frame + 0x2Cu) = edx;
			edx = MEM32(frame + 0xA8u);
			MEM32(frame + 4u) = ecx;
			probe_ray_3 = MEM32(frame + 0xB8u);
			MEM32(frame + 8u) = edx;
			eax = RayIntersectTransformedBox(node_ptr, frame + 0xCu, frame, handle_2, probe_ray_3, query_3);
			if (eax != 0u && (MEM8(frame + 0xBCu) & 1u) != 0u)
				break;
			eax = MEM32(cached_record + 0x10u);
			i++;
			node_ptr += 0x80u;
		} while ((int32_t)i < (int32_t)eax);
		g_esp = g_esp + 0xC4u;
		return eax;
	}
	flags_2 = (uint8_t)MEM32(frame + 0xBCu);
	eax = RayIntersectTriangleListNearest(ecx, MEM32(cached_record + 0x5Cu), eax, eax + 0x24u, handle_2, MEM32(frame + 0xB8u), flags_2, MEM32(frame + 0xC0u));
	g_esp = g_esp + 0xC4u;
	return eax;
}

typedef volatile struct
{
	uint32_t position_x;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t transform_xx;
	uint32_t transform_xy;
	uint32_t transform_xz;
	uint32_t transform_yx;
	uint32_t transform_yy;
	uint32_t transform_yz;
	uint32_t transform_zx;
	uint32_t transform_zy;
	uint32_t transform_zz;
	uint32_t matrix4x4_xx;
	uint32_t matrix4x4_xy;
	uint32_t matrix4x4_xz;
	uint32_t matrix4x4_xw;
	uint32_t matrix4x4_yx;
	uint32_t matrix4x4_yy;
	uint32_t matrix4x4_yz;
	uint32_t matrix4x4_yw;
	uint32_t matrix4x4_zx;
	uint32_t matrix4x4_zy;
	uint32_t matrix4x4_zz;
	uint32_t matrix4x4_zw;
	uint32_t matrix4x4_translation_x;
	uint32_t matrix4x4_translation_y;
	uint32_t matrix4x4_translation_z;
	uint32_t matrix4x4_translation_w;
	uint32_t matrix4x4_xx_2;
	uint32_t matrix4x4_xy_2;
	uint32_t matrix4x4_xz_2;
	uint8_t gap_7C[4];
	uint32_t matrix4x4_yx_2;
	uint32_t matrix4x4_yy_2;
	uint32_t matrix4x4_yz_2;
	uint8_t gap_8C[4];
	uint32_t matrix4x4_zx_2;
	uint32_t matrix4x4_zy_2;
	uint32_t matrix4x4_zz_2;
	uint8_t gap_9C[4];
	uint32_t matrix4x4_translation_x_2;
	uint32_t matrix4x4_translation_y_2;
	uint32_t matrix4x4_translation_z_2;
} CollisionSweepObjectHierarchy_Locals;

/* Resolves an object handle through vcObjectCache and walks the sub-object's child list, transforming
   each child via MatrixMultiply4x4 and calling SphereSweepAgainstBox and SphereSweepAgainstTriangles to
   find the closest collision hit. */
uint32_t CollisionSweepObjectHierarchy(uint32_t handle, uint32_t sweep_trace)
{
	CollisionSweepObjectHierarchy_Locals *local = NULL;
	uint32_t cached_record = 0, eax = 0, ecx = 0, edx = 0, frame = 0, handle_2 = 0, i = 0, node_ptr = 0, sweep_trace_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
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
			cached_record = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			cached_record = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_record;
			eax = cached_record;
		}
	}
	else
	{
		cached_record = vcObjectCacheData;
		eax = cached_record;
	}
	vc_object_cache_handle = MEM32(eax + 0xBCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			cached_record = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			cached_record = vc_object_cache_data;
		}
	}
	ecx = MEM32(cached_record + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		local->matrix4x4_xx = MEM32(eax);
		local->matrix4x4_xy = MEM32(eax + 0xCu);
		local->matrix4x4_xz = MEM32(eax + 0x18u);
		ecx = MEM32(cached_record + 0x58u);
		local->matrix4x4_yx = MEM32(eax + 4u);
		local->matrix4x4_yy = MEM32(eax + 0x10u);
		local->matrix4x4_yz = MEM32(eax + 0x1Cu);
		local->matrix4x4_zx = MEM32(eax + 8u);
		local->matrix4x4_zy = MEM32(eax + 0x14u);
		local->matrix4x4_zz = MEM32(eax + 0x20u);
		local->matrix4x4_translation_x = MEM32(eax + 0x24u);
		edx = MEM32(eax + 0x28u);
		local->matrix4x4_translation_z = MEM32(eax + 0x2Cu);
		eax = MEM32(cached_record + 0x10u);
		i = 0u;
		local->matrix4x4_xw = 0u;
		local->matrix4x4_yw = 0u;
		local->matrix4x4_zw = 0u;
		local->matrix4x4_translation_y = edx;
		local->matrix4x4_translation_w = 0x3F800000u;
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0xB0u;
			return eax;
		}
		node_ptr = ecx + 0x28u;
		do
		{
			MatrixMultiply4x4(frame + 0x70u, node_ptr + 0x18u, frame + 0x30u);
			ecx = local->matrix4x4_xx_2;
			edx = local->matrix4x4_yx_2;
			local->transform_xz = local->matrix4x4_zx_2;
			local->transform_yz = local->matrix4x4_zy_2;
			eax = local->matrix4x4_zz_2;
			local->transform_xx = ecx;
			ecx = local->matrix4x4_xy_2;
			local->transform_xy = edx;
			edx = local->matrix4x4_yy_2;
			local->transform_zz = eax;
			eax = local->matrix4x4_translation_z_2;
			local->transform_yx = ecx;
			ecx = local->matrix4x4_xz_2;
			local->transform_yy = edx;
			edx = local->matrix4x4_yz_2;
			local->position_z = eax;
			eax = sweep_trace_3;
			local->transform_zx = ecx;
			ecx = local->matrix4x4_translation_x_2;
			local->transform_zy = edx;
			edx = local->matrix4x4_translation_y_2;
			local->position_x = ecx;
			local->position_y = edx;
			SphereSweepAgainstBox(node_ptr, frame + 0xCu, frame, handle_2, eax, eax);
			eax = MEM32(cached_record + 0x10u);
			i++;
			node_ptr += 0x80u;
		} while ((int32_t)i < (int32_t)eax);
		g_esp = g_esp + 0xB0u;
		return eax;
	}
	sweep_trace_2 = sweep_trace;
	eax = SphereSweepAgainstTriangles(ecx, MEM32(cached_record + 0x5Cu), eax, eax + 0x24u, handle_2, sweep_trace_2, sweep_trace_2);
	g_esp = g_esp + 0xB0u;
	return eax;
}

/* Resolves the handles arg0 and arg3 through vcClassByType, and when the arg3 object has byte 0x2C bit 1
   set while the arg0 object's byte 0x90 bit 2 is clear, scans the arg0 object's three-entry slot array
   at 0x1E8 for arg3 and, if absent, addrefs it with vcObjectAddRef and stores it there. */
uint32_t ObjectAddRefSlot(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0, i = 0, object_handle_2 = 0, vc_class = 0, vc_class_2 = 0, vc_object = 0;

	handle_2 = handle;
	ecx = vcObjectCacheHandle;
	if (handle_2 != ecx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			vc_object = 0u;
		}
		else
		{
			ecx = handle_2;
			vc_class_2 = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = eax;
			vc_object = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		vc_object = eax;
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
	if (eax == 0u || (MEM8(eax + 0x2Cu) & 1u) == 0u || (MEM8(vc_object + 0x90u) & 2u) != 0u)
		return eax;
	i = 0u;
	ecx = vc_object + 0x1E8u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == object_handle_2)
			return eax;
		if (eax == 0u)
			break;
		i++;
		ecx += 4u;
		if ((int32_t)i >= 3)
			return eax;
	}
	eax = vcObjectAddRef(object_handle_2);
	MEM32(vc_object + i * 4u + 0x1E8u) = eax;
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
	uint32_t cross_a[3];
	uint8_t gap_C[28];
	uint32_t at_28;
} EffectInstanceOrientFromPosition_Locals;

/* Sets the instance's 3x3 matrix (at the object's start, position at +0x24) to the orthonormal basis
   built from the direction between its position and arg0, zeroing the direction's y when flag bit 8 of
   +0x1E0 is set, using VectorNormalize and Matrix3x3Transpose. */
void EffectInstanceOrientFromPosition(uint32_t out, uint32_t position)
{
	EffectInstanceOrientFromPosition_Locals *local = NULL;
	uint32_t cross_a_ptr = 0, cross_b_ptr = 0, cross_out_ptr = 0, frame = 0, ignored = 0, position_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (EffectInstanceOrientFromPosition_Locals *)XBOX_PTR(frame);
	local->cross_a[0] = 0u;
	local->cross_a[1] = 0x3F800000u;
	local->cross_a[2] = 0u;
	cross_a_ptr = out + 0x24u;
	position_2 = position;
	cross_out_ptr = frame + 0x24u;
	f1 = x87_round(FLOAT_AT(cross_a_ptr + 4u) - FLOAT_AT(position_2 + 4u));
	t1 = x87_round(FLOAT_AT(cross_a_ptr + 8u) - FLOAT_AT(position_2 + 8u));
	MEMF(cross_out_ptr) = (float)x87_round(FLOAT_AT(cross_a_ptr) - FLOAT_AT(position_2));
	MEMF(cross_out_ptr + 4u) = (float)f1;
	MEMF(cross_out_ptr + 8u) = (float)t1;
	if ((MEM8(out + 0x1E0u) & 8u) != 0u)
		local->at_28 = 0u;
	VectorNormalize(frame + 0x24u, &ignored, &ignored64);
	cross_a_ptr = frame;
	cross_b_ptr = frame + 0x24u;
	cross_out_ptr = frame + 0xCu;
	f0 = x87_round(x87_round(FLOAT_AT(cross_a_ptr + 4u) * FLOAT_AT(cross_b_ptr + 8u)) - x87_round(FLOAT_AT(cross_a_ptr + 8u) * FLOAT_AT(cross_b_ptr + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(cross_a_ptr + 8u) * FLOAT_AT(cross_b_ptr)) - x87_round(FLOAT_AT(cross_a_ptr) * FLOAT_AT(cross_b_ptr + 8u)));
	MEMF(cross_out_ptr + 8u) = (float)x87_round(x87_round(FLOAT_AT(cross_a_ptr) * FLOAT_AT(cross_b_ptr + 4u)) - x87_round(FLOAT_AT(cross_a_ptr + 4u) * FLOAT_AT(cross_b_ptr)));
	MEMF(cross_out_ptr + 4u) = (float)f1;
	MEMF(cross_out_ptr) = (float)f0;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	cross_a_ptr = frame + 0x24u;
	cross_b_ptr = frame + 0xCu;
	cross_out_ptr = frame + 0x18u;
	f0 = x87_round(x87_round(FLOAT_AT(cross_a_ptr + 4u) * FLOAT_AT(cross_b_ptr + 8u)) - x87_round(FLOAT_AT(cross_a_ptr + 8u) * FLOAT_AT(cross_b_ptr + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(cross_a_ptr + 8u) * FLOAT_AT(cross_b_ptr)) - x87_round(FLOAT_AT(cross_a_ptr) * FLOAT_AT(cross_b_ptr + 8u)));
	MEMF(cross_out_ptr + 8u) = (float)x87_round(x87_round(FLOAT_AT(cross_a_ptr) * FLOAT_AT(cross_b_ptr + 4u)) - x87_round(FLOAT_AT(cross_a_ptr + 4u) * FLOAT_AT(cross_b_ptr)));
	MEMF(cross_out_ptr + 4u) = (float)f1;
	MEMF(cross_out_ptr) = (float)f0;
	VectorNormalize(frame + 0x18u, &ignored, &ignored64);
	Matrix3x3Transpose(out, frame + 0xCu);
	g_esp = g_esp + 0x30u;
}

/* Copies the source scene object's bounds, hit bounds, child count and child object list into the object
   cached by vcObjectCacheHandle, releasing old children with vcObjectRelease and re-inserting bounds
   with SceneObjectInsertBoundsAndHitBounds. */
void SceneObjectCopyBoundsAndChildCount(uint32_t handle, uint32_t model_handle)
{
	uint32_t cached_handle = 0, child_count = 0, child_ptr = 0, handle_2 = 0, i = 0, i_2 = 0, ignored = 0, ignored_3 = 0, model_child_count = 0, model_handle_2 = 0, model_record = 0, vc_class = 0, vc_class_2 = 0, vc_object = 0, vc_object_cache_data = 0;
	uint32_t stack = 0;

	handle_2 = handle;
	cached_handle = vcObjectCacheHandle;
	if (handle_2 != cached_handle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			vc_object = 0u;
		else
		{
			cached_handle = handle_2;
			vc_class_2 = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = vc_object_cache_data;
			vc_object = vc_object_cache_data;
		}
	}
	else
		vc_object = vcObjectCacheData;
	model_handle_2 = model_handle;
	if (model_handle_2 != cached_handle && model_handle_2 != 0u && (model_handle_2 & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(model_handle_2 >> 16);
		vcObjectCacheHandle = model_handle_2;
		vcObjectCacheData = MEM32((model_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	vcObjectAddRef(model_handle_2);
	vcObjectRelease(MEM32(vc_object + 0xBCu));
	i_2 = 0u;
	MEM32(vc_object + 0xBCu) = model_handle_2;
	if (model_handle_2 != 0u)
	{
		if (model_handle_2 != vcObjectCacheHandle)
		{
			if ((model_handle_2 & ~0xFFFFFFu) != 0u)
				model_record = 0u;
			else
			{
				vcObjectCacheHandle = model_handle_2;
				model_record = MEM32((model_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model_handle_2 >> 16)));
				vcObjectCacheData = model_record;
			}
		}
		else
			model_record = vcObjectCacheData;
		model_child_count = MEM32(model_record + 4u);
		stack = model_child_count;
		if ((int32_t)model_child_count > 8)
			stack = 8u;
		if ((int32_t)i_2 < (int32_t)MEM32(vc_object + 0x1E4u))
		{
			child_ptr = vc_object + 0xC0u;
			do
			{
				vcObjectRelease(MEM32(child_ptr));
				MEM32(child_ptr) = 0u;
				child_ptr += 0x24u;
				i_2++;
			} while ((int32_t)i_2 < (int32_t)MEM32(vc_object + 0x1E4u));
		}
		MEM32(vc_object + 0x1E4u) = stack;
		MEM32(vc_object + 0x60u) = MEM32(model_record + 0x28u);
		MEM32(vc_object + 0x64u) = MEM32(model_record + 0x2Cu);
		MEM32(vc_object + 0x68u) = MEM32(model_record + 0x30u);
		MEM32(vc_object + 0x6Cu) = MEM32(model_record + 0x34u);
		MEM32(vc_object + 0x70u) = MEM32(model_record + 0x38u);
		MEM32(vc_object + 0x74u) = MEM32(model_record + 0x3Cu);
		MEM32(vc_object + 0x78u) = MEM32(model_record + 0x40u);
		MEM32(vc_object + 0x7Cu) = MEM32(model_record + 0x44u);
		MEM32(vc_object + 0x80u) = MEM32(model_record + 0x48u);
		MEM32(vc_object + 0x84u) = MEM32(model_record + 0x4Cu);
		MEM32(vc_object + 0x88u) = MEM32(model_record + 0x50u);
		MEM32(vc_object + 0x8Cu) = MEM32(model_record + 0x54u);
		if ((MEM8(model_record) & 2u) != 0u)
		{
			child_count = SceneObjectGetChildCount(model_record);
			MEM32(vc_object + 0x200u) = child_count;
		}
		SceneObjectInsertBoundsAndHitBounds(vc_object, vc_object, vc_object + 0x24u, &ignored, &ignored_3);
		return;
	}
	i = 0u;
	if ((int32_t)i_2 < (int32_t)MEM32(vc_object + 0x1E4u))
	{
		child_ptr = vc_object + 0xC0u;
		do
		{
			vcObjectRelease(MEM32(child_ptr));
			child_ptr += 0x24u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(vc_object + 0x1E4u));
	}
	MEM32(vc_object + 0x1E4u) = i_2;
	MEM32(vc_object + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(vc_object + 0x70u) = 0xFF7FFFFFu;
	MEM32(vc_object + 0x74u) = 0xFF7FFFFFu;
	MEM32(vc_object + 0x60u) = 0x7F7FFFFFu;
	MEM32(vc_object + 0x64u) = 0x7F7FFFFFu;
	MEM32(vc_object + 0x68u) = 0x7F7FFFFFu;
	MEM32(vc_object + 0x84u) = 0xFF7FFFFFu;
	MEM32(vc_object + 0x88u) = 0xFF7FFFFFu;
	MEM32(vc_object + 0x8Cu) = 0xFF7FFFFFu;
	MEM32(vc_object + 0x78u) = 0x7F7FFFFFu;
	MEM32(vc_object + 0x7Cu) = 0x7F7FFFFFu;
	MEM32(vc_object + 0x80u) = 0x7F7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(vc_object, vc_object, vc_object + 0x24u, &ignored, &ignored_3);
}

/* Stores the given object as the child at index arg1 in the cached scene object's child array, adding a
   reference with vcObjectAddRef and releasing the previous child with vcObjectRelease. */
void SceneObjectSetChild(uint32_t handle, uint32_t index, uint32_t child_handle)
{
	uint32_t child_handle_2 = 0, child_offset = 0, esi = 0, handle_2 = 0, index_2 = 0, old_child = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)MEM32(esi + 0x1E4u))
		{
			child_handle_2 = child_handle;
			vcObjectAddRef(child_handle_2);
			child_offset = index_2 * 9u;
			old_child = MEM32(esi + child_offset * 4u + 0xC0u);
			esi = esi + child_offset * 4u + 0xC0u;
			vcObjectRelease(old_child);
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
			child_offset = index_2 * 9u;
			old_child = MEM32(esi + child_offset * 4u + 0xC0u);
			esi = esi + child_offset * 4u + 0xC0u;
			vcObjectRelease(old_child);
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
		child_offset = index_2 * 9u;
		old_child = MEM32(esi + child_offset * 4u + 0xC0u);
		esi = esi + child_offset * 4u + 0xC0u;
		vcObjectRelease(old_child);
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
	uint32_t handle_2 = 0, vc_object = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			vc_object = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object;
		}
	}
	else
		vc_object = vcObjectCacheData;
	MEM32(vc_object + 0x204u) = frame_a;
	MEM32(vc_object + 0x208u) = frame_b;
	MEM32(vc_object + 0x20Cu) = blend;
}

/* Sets flag bit 0x10 of +0x1E0, records vcGameTime at +0x214 and arg1 at +0x218, i.e. marks the effect's
   pieces active with a start time and a value. */
void EffectPiecesActivate(uint32_t handle, uint32_t duration_ms)
{
	uint32_t handle_2 = 0, vc_object = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			vc_object = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object;
		}
	}
	else
		vc_object = vcObjectCacheData;
	MEM32(vc_object + 0x1E0u) = MEM32(vc_object + 0x1E0u) | 0x10u;
	MEM32(vc_object + 0x214u) = vcGameTime;
	MEM32(vc_object + 0x218u) = duration_ms;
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
	uint32_t child_ptr = 0, copy_record = 0, handle_2 = 0, i = 0, i_2 = 0, source_child_ptr = 0, vc_class = 0, vc_object = 0;
	uint32_t handle_3 = 0;

	handle_3 = handle;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			copy_record = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			copy_record = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = copy_record;
		}
	}
	else
		copy_record = vcObjectCacheData;
	vc_object = source;
	i = 0u;
	x86_rep_movs32(copy_record, vc_object, 0x87u);
	MEM32(copy_record + 0xBCu) = 0u;
	MEM32(copy_record + 0x1E4u) = 0u;
	if (vcObject_child_count(vc_object) > 0)
	{
		child_ptr = copy_record + 0xC0u;
		do
		{
			MEM32(child_ptr) = 0u;
			child_ptr += 0x24u;
			i++;
		} while ((int32_t)i < vcObject_child_count(vc_object));
	}
	SceneObjectCopyBoundsAndChildCount(handle_2, vcObject_model(vc_object));
	i_2 = 0u;
	if ((int32_t)MEM32(copy_record + 0x1E4u) > 0)
	{
		source_child_ptr = vc_object + 0xC0u;
		do
		{
			SceneObjectSetChild(handle_3, i_2, MEM32(source_child_ptr));
			source_child_ptr += 0x24u;
			i_2++;
		} while ((int32_t)i_2 < (int32_t)MEM32(copy_record + 0x1E4u));
	}
	vcSceneObjectCopy(handle_3, vc_object);
	MEM32(copy_record + 0x1E8u) = 0u;
	MEM32(copy_record + 0x1ECu) = 0u;
	MEM32(copy_record + 0x1F0u) = 0u;
	MEM32(copy_record + 0x1F4u) = 0u;
	MEM32(copy_record + 0x1F8u) = 0u;
	MEM32(copy_record + 0x1FCu) = 0u;
	return copy_record;
}

typedef volatile struct
{
	uint8_t gap_0[20];
	uint32_t handle;
	uint32_t file;
	uint32_t at_1C;
	uint32_t at_20;
	uint32_t unused_4;
	uint32_t unused_5;
	uint32_t unused_6;
} vcObject_Load_Locals;

/* The vcObject class load: hands back 0 for a file older than version 3; otherwise reads its position,
   rotation and flags (+0x90), loads its model and takes its bounds and children from it
   (SceneObjectCopyBoundsAndChildCount), loads each child object, skips the words older versions hold,
   puts it where it was read (SceneObjectSetTransform) and sets its flags 4 and 0x10, out of the scene's
   two trees (vcSceneObjectChangeFlags). Hands back 1. */
uint32_t vcObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object, uint32_t unused_4, uint32_t unused_5, uint32_t unused_6)
{
	vcObject_Load_Locals *local = NULL;
	uint32_t child_ptr = 0, file_2 = 0, frame = 0, handle_2 = 0, i = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0, vc_object = 0, version_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (vcObject_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->at_1C = version;
	local->at_20 = object;
	local->unused_4 = unused_4;
	local->unused_5 = unused_5;
	local->unused_6 = unused_6;
	if (local->at_1C < 3u)
	{
		g_esp = g_esp + 0x30u;
		return 0u;
	}
	file_2 = local->file;
	vc_object = local->at_20;
	FileReadTriples(file_2, vc_object + 0x24u, 1u, &ignored, &ignored_2);
	FileReadMatrix(file_2, vc_object);
	vcFileReadU32(file_2, vc_object + 0x1E0u);
	vcFileReadU32(file_2, vc_object + 0x90u);
	object_handle = vcObjectLoad(file_2);
	handle_2 = local->handle;
	object_handle_2 = object_handle;
	SceneObjectCopyBoundsAndChildCount(handle_2, object_handle_2);
	vcObjectRelease(object_handle_2);
	vcFileReadU32(file_2, frame + 0x20u);
	i = 0u;
	if ((int32_t)local->at_20 > 0)
	{
		child_ptr = vc_object + 0xC0u;
		do
		{
			object_handle = vcObjectLoad(file_2);
			MEM32(child_ptr) = object_handle;
			i++;
			child_ptr += 0x24u;
		} while ((int32_t)i < (int32_t)local->at_20);
		handle_2 = local->handle;
	}
	if ((uint32_t)vcObject_child_count(vc_object) == 0u)
		vcSceneObject_flags(vc_object) |= 2u;
	version_2 = local->at_1C;
	if (version_2 < 7u)
		vcFileReadU32(file_2, frame + 0x1Cu);
	if (version_2 < 5u)
		FileReadQuads(file_2, frame, 1u);
	if (version_2 < 6u)
		vcFileReadU32(file_2, frame + 0x1Cu);
	if (version_2 > 7u && version_2 < 9u)
		vcFileReadU32(file_2, frame + 0x1Cu);
	SceneObjectSetTransform(handle_2, vc_object, vc_object + 0x24u);
	vcSceneObjectChangeFlags(handle_2, 0x14u, 0u);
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
	uint8_t flags = 0;
	uint32_t camera_2 = 0, draw_record = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, handle_2 = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, model_record = 0, record = 0, sort_handle = 0, sphere_2 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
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
	flags = MEM8(record + 0x1E0u);
	camera_2 = camera;
	model_record = 0u;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0x7Fu;
	if ((flags & 4u) != 0u)
		EffectInstanceOrientFromPosition(record, camera_2);
	vc_object_cache_handle = MEM32(record + 0xBCu);
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle != model_record && (vc_object_cache_handle & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			model_record = vc_object_cache_data;
		}
	}
	else
		model_record = vcObjectCacheData;
	eax = camera_2 + 0x290u;
	local->at_0[1].u = eax;
	ebx = local->at_0[1].u;
	sphere_2 = sphere;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(sphere_2 + 8u));
	local->at_0[0].f = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(sphere_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(sphere_2))));
	edx = MEM32(model_record + 8u);
	i_2 = 0u;
	local->at_0[0].f = (float)x87_round(x87_round(x87_float(local->at_0[0].u) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((int32_t)edx > 0)
	{
		edi = model_record + 0x18u;
		do
		{
			f0 = FLOAT_AT(edi);
			t2 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (f0 < t2)
				break;
			f0 = FLOAT_AT(edi);
			t3 = x87_float(local->at_0[0].u);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (f0 > t3)
				break;
			eax = MEM32(record + 0x1E4u);
			edi += 4u;
			local->at_C[0] = local->at_C[0] + eax;
			i_2++;
		} while ((int32_t)i_2 < (int32_t)edx);
		camera_2 = camera_4;
	}
	if ((int32_t)MEM32(model_record + 0xCu) <= (int32_t)local->at_C[0])
	{
		g_esp = g_esp + 0x90u;
		return eax;
	}
	PlaneSetTransformInverse(frame + 0x30u, camera_2 + 0x90u, record, record + 0x24u);
	if (skip_cull_2 == 0u)
	{
		BoxClassifyAgainstPlanes(frame + 0x30u, record + 0x60u, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x90u;
			return eax;
		}
		zero = eax - 2u == 0u;
		local->at_C[2] = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	local->at_0[0].u = frame + 0x30u;
	BoxGetCornersByDirection(record + 0x60u, frame + 0x30u, frame + 0x18u, frame + 0x24u, &ignored, &ignored_2);
	local->at_0[1].u = frame + 0x18u;
	ebx = local->at_0[0].u;
	ecx = local->at_0[1].u;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	local->at_0[2].f = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	flags = MEM8(record + 0x1E0u);
	local->at_0[0].f = (float)x87_round(x87_float(local->at_0[2].u) - (double)local->at_3C);
	if ((flags & 0x10u) != 0u)
	{
		ecx = MEM32(record + 0x218u);
		edx = vcGameTime;
		eax = MEM32(record + 0x214u) + ecx;
		local->at_C[1] = 1u;
		if (eax <= edx)
		{
			g_esp = g_esp + 0x90u;
			return eax;
		}
		eax -= edx;
		local->at_0[2].u = eax;
		f0 = (double)(int32_t)local->at_0[2].u;
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_0[2].u = ecx;
		f1 = (double)(int32_t)local->at_0[2].u;
		if ((int32_t)ecx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		local->at_0[1].f = (float)x87_round(f0 / f1);
	}
	eax = MEM32(record + 0x1E4u);
	i = 0u;
	if ((int32_t)eax <= 0)
	{
		if ((MEM8(record + 0x90u) & 2u) == 0u)
			eax = EffectSpawnInstancesFromBoxFiltered(record, record + 0x60u, sphere_3);
		g_esp = g_esp + 0x90u;
		return eax;
	}
	ecx = local->at_C[1] & 1u;
	local->at_0[2].u = ecx;
	ebx = record + 0xE0u;
	for (;;)
	{
		edx = local->at_C[1];
		MEM32(ebx - 0x1Cu) = edx;
		if (ecx != 0u)
			MEM32(ebx) = local->at_0[1].u;
		vc_object_cache_handle = MEM32(ebx - 0x20u);
		if (vc_object_cache_handle != vcObjectCacheHandle)
		{
			if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			{
				eax = MEM32(record + 0x1E4u);
				ebx += 0x24u;
				i++;
				if ((int32_t)eax <= (int32_t)i)
					break;
				continue;
			}
			vcObjectCacheHandle = vc_object_cache_handle;
			edx = vcClass_instances(vcClassByType(vc_object_cache_handle >> 16));
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = vc_object_cache_data;
			edi = vc_object_cache_data;
		}
		else
			edi = vcObjectCacheData;
		if (edi == 0u)
		{
			eax = MEM32(record + 0x1E4u);
			ebx += 0x24u;
			i++;
			if ((int32_t)eax <= (int32_t)i)
				break;
			continue;
		}
		if (ecx == 0u)
		{
			if (MEM32(edi + 0x3Cu) != 1u)
			{
				edx = camera_4;
				list_index = 0u;
				camera_5 = edx;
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
		draw_record = ArrayAppendSlot(edx, camera_5, list_index);
		DrawRecord_depth(draw_record) = local->at_0[0].f;
		ecx = local->at_C[0];
		DrawRecord_object(draw_record) = handle_3;
		DrawRecord_draw(draw_record) = ObjectDrawIndexed_VA;
		DrawRecord_part(draw_record) = ecx + i;
		DrawRecord_sort_order(draw_record) = MEM32(edi + 0x40u);
		sort_handle = MEM32(ebx - 0x20u);
		MEM32(draw_record + 0x54u) = local->at_C[2];
		DrawRecord_sort_handle(draw_record) = sort_handle;
		Matrix4x4FromRotationAndTranslation(draw_record, record, record + 0x24u);
		ecx = local->at_0[2].u;
		eax = MEM32(record + 0x1E4u);
		ebx += 0x24u;
		i++;
		if ((int32_t)eax <= (int32_t)i)
			break;
	}
	if ((MEM8(record + 0x90u) & 2u) == 0u)
		eax = EffectSpawnInstancesFromBoxFiltered(record, record + 0x60u, sphere_3);
	g_esp = g_esp + 0x90u;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[8];
	uint32_t at_8[7];
	uint8_t gap_24[4];
	uint32_t desc;
	uint32_t at_2C[2];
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
	local->at_2C[0] = MEM32(VcObjectText_VA);
	local->at_58[0] = 4u;
	local->at_58[3] = vcObject_Collect_VA;
	local->at_7C = vcObject_GetSize_VA;
	local->at_58[1] = vcObject_Create_VA;
	local->at_74 = vcObject_Copy_VA;
	local->at_58[2] = vcObject_Destroy_VA;
	local->at_58[4] = vcObject_Load_VA;
	local->at_58[5] = vcObject_Reload_VA;
	local->desc = 7u;
	local->at_2C[1] = ecx;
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
	uint32_t camera_2 = 0, camera_3 = 0, eax = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, item_2 = 0, model = 0, model_record = 0, result = 0, result_2 = 0, vc_class = 0, vc_class_2 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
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
			result = vcObjectCacheData;
			stack_C = 0u;
		}
		else
		{
			edx = eax;
			vc_class_2 = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			result = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = result;
			stack_C = result;
		}
	}
	else
	{
		result = vcObjectCacheData;
		stack_C = result;
	}
	model = MEM32(stack_C + 0xBCu);
	esi = MEM32(item_2 + 0x48u);
	saved_esi = esi;
	stack = 0u;
	if (model != edx)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			return result;
		edx = model;
		vc_class = vcClassByType(model >> 16);
		vcObjectCacheHandle = edx;
		result = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = result;
	}
	result_2 = result;
	if (result_2 == 0u)
		return result;
	vc_object_cache_handle = MEM32(item_2 + 0x44u);
	edi = result_2 + 0x60u;
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			return result;
		vcObjectCacheHandle = vc_object_cache_handle;
		result = vcClassByType(vc_object_cache_handle >> 16);
		vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(result));
		vcObjectCacheData = vc_object_cache_data;
		model_record = vc_object_cache_data;
	}
	else
		model_record = result;
	if (model_record == 0u)
		return result;
	esi = MEM32(edi + 0x1Cu) + esi * 3u * 8u;
	edx = x86_urem64(0u, saved_esi, MEM32(result_2 + 4u));
	result = MEM32(esi + 0xCu);
	if (result == 0u)
		return result;
	if ((MEM8(edi + 8u) & 4u) != 0u)
		stack = 1u;
	camera_3 = camera;
	RenderMaterialBind(stack_C + edx * 9u * 4u + 0xC0u, camera_3, &ignored, &ignored_2);
	if ((MEM8(result_2) & 2u) == 0u)
	{
		VertexBufferSetStream(MEM32(edi));
		edi = MEM32(edi + 4u) + MEM32(esi);
		if ((MEM8(model_record + 0x34u) & 0x40u) != 0u || stack != 0u)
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
		result = x86_call(D3DDevice_DrawIndexedVertices, 0x001465A5u, 3, 5u, MEM32(esi + 0x10u), MEM32(esi + 0x14u));
		return result;
	}
	camera_2 = camera_5;
	return MeshDrawIndexedGeometry(camera_2, stack_C, edi, model_record, esi, camera_2, item_4);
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
