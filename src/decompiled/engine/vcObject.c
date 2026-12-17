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
	if (vcObject_material_count(vc_object) > 0)
	{
		handle_ptr = vc_object + 0xC0u;
		do
		{
			vcObjectRelease(MaterialInstance_material(handle_ptr));
			i++;
			handle_ptr += 0x24u;
		} while ((int32_t)i < vcObject_material_count(vc_object));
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
	if (vcObject_material_count(vc_object) <= 0)
		return changed_bits;
	child_ptr = vc_object + 0xC0u;
	do
	{
		changed_2 = vcObjectCollectChanged(MaterialInstance_material(child_ptr), list);
		changed_bits |= changed_2;
		i++;
		child_ptr += 0x24u;
	} while ((int32_t)i < vcObject_material_count(vc_object));
	return changed_bits;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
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
	local->at_0 = 0u;
	local->at_4 = 0u;
	if ((((uint8_t)vcSceneObject_flags(vc_object)) & 2u) == 0u)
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
	if (vcObject_material_count(vc_object) <= 0)
	{
		vc_model = total_size;
		return vc_model;
	}
	child_ptr = vc_object + 0xC0u;
	do
	{
		size = vcObjectGetSize(MaterialInstance_material(child_ptr), with_children);
		total_size += size;
		i++;
		child_ptr += 0x24u;
	} while ((int32_t)i < vcObject_material_count(vc_object));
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
	local->at_C = vcMesh_lod_range_count(model_record);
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
		vcObjectReload(file_2, MaterialInstance_material(object_ptr));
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
	uint32_t cached_record = 0, eax = 0, ecx = 0, edx = 0, frame = 0, handle_2 = 0, i = 0, model = 0, node_ptr = 0, probe_ray_3 = 0, query_3 = 0, vc_class = 0, vc_mesh = 0, vc_object = 0;
	float position = 0, position_4 = 0, rotation = 0, rotation_3 = 0;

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
			vc_object = 0u;
		}
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			cached_record = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_record;
			vc_object = cached_record;
		}
	}
	else
	{
		cached_record = vcObjectCacheData;
		vc_object = cached_record;
	}
	model = vcObject_model(vc_object);
	if (model != edx)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			cached_record = 0u;
		else
		{
			vcObjectCacheHandle = model;
			vc_mesh = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
			vcObjectCacheData = vc_mesh;
			cached_record = vc_mesh;
		}
	}
	ecx = MEM32(cached_record + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		rotation = vcSceneObject_rotation(vc_object)[3];
		MEMF(frame + 0x30u) = vcSceneObject_rotation(vc_object)[0];
		MEMF(frame + 0x38u) = vcSceneObject_rotation(vc_object)[6];
		rotation_3 = vcSceneObject_rotation(vc_object)[4];
		MEMF(frame + 0x34u) = rotation;
		rotation = vcSceneObject_rotation(vc_object)[1];
		MEMF(frame + 0x44u) = rotation_3;
		rotation_3 = vcSceneObject_rotation(vc_object)[2];
		MEMF(frame + 0x40u) = rotation;
		rotation = vcSceneObject_rotation(vc_object)[7];
		MEMF(frame + 0x50u) = rotation_3;
		rotation_3 = vcSceneObject_rotation(vc_object)[8];
		MEMF(frame + 0x48u) = rotation;
		rotation = vcSceneObject_rotation(vc_object)[5];
		MEMF(frame + 0x58u) = rotation_3;
		position = vcSceneObject_position(vc_object)[1];
		MEMF(frame + 0x54u) = rotation;
		position_4 = vcSceneObject_position(vc_object)[0];
		MEMF(frame + 0x64u) = position;
		ecx = MEM32(cached_record + 0x10u);
		MEMF(frame + 0x60u) = position_4;
		position_4 = vcSceneObject_position(vc_object)[2];
		eax = MEM32(cached_record + 0x58u);
		i = 0u;
		MEM32(frame + 0x3Cu) = 0u;
		MEM32(frame + 0x4Cu) = 0u;
		MEM32(frame + 0x5Cu) = 0u;
		MEMF(frame + 0x68u) = position_4;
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
	eax = RayIntersectTriangleListNearest(ecx, MEM32(cached_record + 0x5Cu), vc_object, vc_object + 0x24u, handle_2, MEM32(frame + 0xB8u), flags_2, MEM32(frame + 0xC0u));
	g_esp = g_esp + 0xC4u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[9];
	float at_30[3];
	uint32_t at_3C;
	float at_40[3];
	uint32_t at_4C;
	float at_50[3];
	uint32_t at_5C;
	float position[3];
	uint32_t at_6C;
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
	uint32_t cached_record = 0, eax = 0, ecx = 0, edx = 0, frame = 0, i = 0, model = 0, node_ptr = 0, sweep_trace_2 = 0, vc_class = 0, vc_mesh = 0, vc_object = 0, vc_object_handle = 0;
	uint32_t sweep_trace_3 = 0;
	float position = 0;

	g_esp = g_esp - 0xB0u;
	frame = g_esp;
	local = (CollisionSweepObjectHierarchy_Locals *)XBOX_PTR(frame);
	sweep_trace_3 = sweep_trace;
	edx = vcObjectCacheHandle;
	vc_object_handle = handle;
	if (vc_object_handle != edx)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
		{
			cached_record = vcObjectCacheData;
			vc_object = 0u;
		}
		else
		{
			vc_class = vcClassByType(vc_object_handle >> 16);
			edx = vc_object_handle;
			vcObjectCacheHandle = edx;
			cached_record = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_record;
			vc_object = cached_record;
		}
	}
	else
	{
		cached_record = vcObjectCacheData;
		vc_object = cached_record;
	}
	model = vcObject_model(vc_object);
	if (model != edx)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			cached_record = 0u;
		else
		{
			vcObjectCacheHandle = model;
			vc_mesh = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
			vcObjectCacheData = vc_mesh;
			cached_record = vc_mesh;
		}
	}
	ecx = MEM32(cached_record + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		local->at_30[0] = vcSceneObject_rotation(vc_object)[0];
		local->at_30[1] = vcSceneObject_rotation(vc_object)[3];
		local->at_30[2] = vcSceneObject_rotation(vc_object)[6];
		ecx = MEM32(cached_record + 0x58u);
		local->at_40[0] = vcSceneObject_rotation(vc_object)[1];
		local->at_40[1] = vcSceneObject_rotation(vc_object)[4];
		local->at_40[2] = vcSceneObject_rotation(vc_object)[7];
		local->at_50[0] = vcSceneObject_rotation(vc_object)[2];
		local->at_50[1] = vcSceneObject_rotation(vc_object)[5];
		local->at_50[2] = vcSceneObject_rotation(vc_object)[8];
		local->position[0] = vcSceneObject_position(vc_object)[0];
		position = vcSceneObject_position(vc_object)[1];
		local->position[2] = vcSceneObject_position(vc_object)[2];
		eax = MEM32(cached_record + 0x10u);
		i = 0u;
		local->at_3C = 0u;
		local->at_4C = 0u;
		local->at_5C = 0u;
		local->position[1] = position;
		local->at_6C = 0x3F800000u;
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0xB0u;
			return eax;
		}
		node_ptr = ecx + 0x28u;
		do
		{
			MatrixMultiply4x4(frame + 0x70u, node_ptr + 0x18u, frame + 0x30u);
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
			SphereSweepAgainstBox(node_ptr, frame + 0xCu, frame, vc_object_handle, eax, eax);
			eax = MEM32(cached_record + 0x10u);
			i++;
			node_ptr += 0x80u;
		} while ((int32_t)i < (int32_t)eax);
		g_esp = g_esp + 0xB0u;
		return eax;
	}
	sweep_trace_2 = sweep_trace;
	eax = SphereSweepAgainstTriangles(ecx, MEM32(cached_record + 0x5Cu), vc_object, vc_object + 0x24u, vc_object_handle, sweep_trace_2, sweep_trace_2);
	g_esp = g_esp + 0xB0u;
	return eax;
}

/* Resolves the handles arg0 and arg3 through vcClassByType, and when the arg3 object has byte 0x2C bit 1
   set while the arg0 object's byte 0x90 bit 2 is clear, scans the arg0 object's three-entry slot array
   at 0x1E8 for arg3 and, if absent, addrefs it with vcObjectAddRef and stores it there. */
uint32_t ObjectAddRefSlot(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, object_handle_2 = 0, second_light_index = 0, vc_class = 0, vc_class_2 = 0, vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	ecx = vcObjectCacheHandle;
	if (vc_object_handle != ecx)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			vc_object = 0u;
		}
		else
		{
			ecx = vc_object_handle;
			vc_class_2 = vcClassByType(vc_object_handle >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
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
	if (eax == 0u || (MEM8(eax + 0x2Cu) & 1u) == 0u || (((uint8_t)vcSceneObject_flags(vc_object)) & 2u) != 0u)
		return eax;
	second_light_index = 0u;
	ecx = vc_object + 0x1E8u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == object_handle_2)
			return eax;
		if (eax == 0u)
			break;
		second_light_index++;
		ecx += 4u;
		if ((int32_t)second_light_index >= 3)
			return eax;
	}
	eax = vcObjectAddRef(object_handle_2);
	vcObject_second_lights(vc_object)[(int32_t)second_light_index] = eax;
	return eax;
}

/* Resolves a vcObjectCacheHandle to the object it names, reusing vcObjectCacheData when the handle
   matches and otherwise indexing the table at vcClassByType(handle >> 16) + 0x6Cu by (handle & 0xFFFFu)
   * 0x4Cu, then writing the object pointer (data + 0x1F4) through arg1 and returning 3. */
uint32_t ObjectCacheResolve(uint32_t handle, uint32_t object_out)
{
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		MEM32(object_out) = vcObjectCacheData + 0x1F4u;
		return 3u;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(object_out) = 0x1F4u;
		return 3u;
	}
	vcObjectCacheHandle = vc_object_handle;
	vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = vc_object;
	MEM32(object_out) = vc_object + 0x1F4u;
	return 3u;
}

/* Resolves the object handle through vcClassByType and writes the address of its three-entry reference
   slot array at 0x1E8 (the one ObjectAddRefSlot fills) into arg1, returning 3. */
uint32_t ObjectGetRefSlotArray(uint32_t handle, uint32_t slots_out)
{
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		MEM32(slots_out) = vcObjectCacheData + 0x1E8u;
		return 3u;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(slots_out) = 0x1E8u;
		return 3u;
	}
	vcObjectCacheHandle = vc_object_handle;
	vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = vc_object;
	MEM32(slots_out) = vc_object + 0x1E8u;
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
	uint32_t cross_a_ptr = 0, cross_b_ptr = 0, cross_out_ptr = 0, frame = 0, ignored = 0, position_2 = 0;
	double ignored64 = 0, x = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (EffectInstanceOrientFromPosition_Locals *)XBOX_PTR(frame);
	local->at_0[0] = 0u;
	local->at_0[1] = 0x3F800000u;
	local->at_0[2] = 0u;
	cross_a_ptr = out + 0x24u;
	position_2 = position;
	cross_out_ptr = frame + 0x24u;
	y = x87_round((double)Vector3_y(cross_a_ptr) - FLOAT_AT(position_2 + 4u));
	t1 = x87_round((double)Vector3_z(cross_a_ptr) - FLOAT_AT(position_2 + 8u));
	Vector3_x(cross_out_ptr) = (float)x87_round((double)Vector3_x(cross_a_ptr) - FLOAT_AT(position_2));
	Vector3_y(cross_out_ptr) = (float)y;
	Vector3_z(cross_out_ptr) = (float)t1;
	if ((MEM8(out + 0x1E0u) & 8u) != 0u)
		local->at_28 = 0u;
	VectorNormalize(frame + 0x24u, &ignored, &ignored64);
	cross_a_ptr = frame;
	cross_b_ptr = frame + 0x24u;
	cross_out_ptr = frame + 0xCu;
	x = x87_round(x87_round((double)Vector3_y(cross_a_ptr) * (double)Vector3_z(cross_b_ptr)) - x87_round((double)Vector3_z(cross_a_ptr) * (double)Vector3_y(cross_b_ptr)));
	y = x87_round(x87_round((double)Vector3_z(cross_a_ptr) * (double)Vector3_x(cross_b_ptr)) - x87_round((double)Vector3_x(cross_a_ptr) * (double)Vector3_z(cross_b_ptr)));
	Vector3_z(cross_out_ptr) = (float)x87_round(x87_round((double)Vector3_x(cross_a_ptr) * (double)Vector3_y(cross_b_ptr)) - x87_round((double)Vector3_y(cross_a_ptr) * (double)Vector3_x(cross_b_ptr)));
	Vector3_y(cross_out_ptr) = (float)y;
	Vector3_x(cross_out_ptr) = (float)x;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	cross_a_ptr = frame + 0x24u;
	cross_b_ptr = frame + 0xCu;
	cross_out_ptr = frame + 0x18u;
	x = x87_round(x87_round((double)Vector3_y(cross_a_ptr) * (double)Vector3_z(cross_b_ptr)) - x87_round((double)Vector3_z(cross_a_ptr) * (double)Vector3_y(cross_b_ptr)));
	y = x87_round(x87_round((double)Vector3_z(cross_a_ptr) * (double)Vector3_x(cross_b_ptr)) - x87_round((double)Vector3_x(cross_a_ptr) * (double)Vector3_z(cross_b_ptr)));
	Vector3_z(cross_out_ptr) = (float)x87_round(x87_round((double)Vector3_x(cross_a_ptr) * (double)Vector3_y(cross_b_ptr)) - x87_round((double)Vector3_y(cross_a_ptr) * (double)Vector3_x(cross_b_ptr)));
	Vector3_y(cross_out_ptr) = (float)y;
	Vector3_x(cross_out_ptr) = (float)x;
	VectorNormalize(frame + 0x18u, &ignored, &ignored64);
	Matrix3x3Transpose(out, frame + 0xCu);
	g_esp = g_esp + 0x30u;
}

/* Copies the source scene object's bounds, hit bounds, child count and child object list into the object
   cached by vcObjectCacheHandle, releasing old children with vcObjectRelease and re-inserting bounds
   with SceneObjectInsertBoundsAndHitBounds. */
void SceneObjectCopyBoundsAndChildCount(uint32_t handle, uint32_t model_handle)
{
	uint32_t cached_handle = 0, child_ptr = 0, i = 0, i_2 = 0, ignored = 0, ignored_3 = 0, model_child_count = 0, model_record = 0, morph_mode = 0, vc_class = 0, vc_class_2 = 0, vc_mesh_handle = 0, vc_object = 0, vc_object_2 = 0, vc_object_handle = 0;
	uint32_t stack = 0;

	vc_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_object_handle != cached_handle)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
			vc_object_2 = 0u;
		else
		{
			cached_handle = vc_object_handle;
			vc_class_2 = vcClassByType(vc_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = vc_object;
			vc_object_2 = vc_object;
		}
	}
	else
		vc_object_2 = vcObjectCacheData;
	vc_mesh_handle = model_handle;
	if (vc_mesh_handle != cached_handle && vc_mesh_handle != 0u && (vc_mesh_handle & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(vc_mesh_handle >> 16);
		vcObjectCacheHandle = vc_mesh_handle;
		vcObjectCacheData = MEM32((vc_mesh_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	vcObjectAddRef(vc_mesh_handle);
	vcObjectRelease(vcObject_model(vc_object_2));
	i_2 = 0u;
	vcObject_model(vc_object_2) = vc_mesh_handle;
	if (vc_mesh_handle != 0u)
	{
		if (vc_mesh_handle != vcObjectCacheHandle)
		{
			if ((vc_mesh_handle & ~0xFFFFFFu) != 0u)
				model_record = 0u;
			else
			{
				vcObjectCacheHandle = vc_mesh_handle;
				model_record = MEM32((vc_mesh_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_mesh_handle >> 16)));
				vcObjectCacheData = model_record;
			}
		}
		else
			model_record = vcObjectCacheData;
		model_child_count = vcMesh_lod_range_count(model_record);
		stack = model_child_count;
		if ((int32_t)model_child_count > 8)
			stack = 8u;
		if ((int32_t)i_2 < vcObject_material_count(vc_object_2))
		{
			child_ptr = vc_object_2 + 0xC0u;
			do
			{
				vcObjectRelease(MaterialInstance_material(child_ptr));
				MaterialInstance_material(child_ptr) = 0u;
				child_ptr += 0x24u;
				i_2++;
			} while ((int32_t)i_2 < vcObject_material_count(vc_object_2));
		}
		vcObject_material_count(vc_object_2) = stack;
		vcSceneObject_bounds_min(vc_object_2)[0] = LevelBox_min_x(vcMesh_bounds_VA(model_record));
		vcSceneObject_bounds_min(vc_object_2)[1] = LevelBox_min_y(vcMesh_bounds_VA(model_record));
		vcSceneObject_bounds_min(vc_object_2)[2] = LevelBox_min_z(vcMesh_bounds_VA(model_record));
		vcSceneObject_bounds_max(vc_object_2)[0] = LevelBox_max_x(vcMesh_bounds_VA(model_record));
		vcSceneObject_bounds_max(vc_object_2)[1] = LevelBox_max_y(vcMesh_bounds_VA(model_record));
		vcSceneObject_bounds_max(vc_object_2)[2] = LevelBox_max_z(vcMesh_bounds_VA(model_record));
		vcSceneObject_hit_bounds_min(vc_object_2)[0] = LevelBox_min_x(vcMesh_hit_bounds_VA(model_record));
		vcSceneObject_hit_bounds_min(vc_object_2)[1] = LevelBox_min_y(vcMesh_hit_bounds_VA(model_record));
		vcSceneObject_hit_bounds_min(vc_object_2)[2] = LevelBox_min_z(vcMesh_hit_bounds_VA(model_record));
		vcSceneObject_hit_bounds_max(vc_object_2)[0] = LevelBox_max_x(vcMesh_hit_bounds_VA(model_record));
		vcSceneObject_hit_bounds_max(vc_object_2)[1] = LevelBox_max_y(vcMesh_hit_bounds_VA(model_record));
		vcSceneObject_hit_bounds_max(vc_object_2)[2] = LevelBox_max_z(vcMesh_hit_bounds_VA(model_record));
		if ((vcMesh_flags(model_record) & 2u) != 0u)
		{
			morph_mode = SceneObjectGetChildCount(model_record);
			vcObject_morph_mode(vc_object_2) = morph_mode;
		}
		SceneObjectInsertBoundsAndHitBounds(vc_object_2, vc_object_2, vc_object_2 + 0x24u, &ignored, &ignored_3);
		return;
	}
	i = 0u;
	if ((int32_t)i_2 < vcObject_material_count(vc_object_2))
	{
		child_ptr = vc_object_2 + 0xC0u;
		do
		{
			vcObjectRelease(MaterialInstance_material(child_ptr));
			child_ptr += 0x24u;
			i++;
		} while ((int32_t)i < vcObject_material_count(vc_object_2));
	}
	vcObject_material_count(vc_object_2) = i_2;
	vcSceneObject_bounds_max(vc_object_2)[0] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_object_2)[1] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_object_2)[2] = -3.4028235e+38f;
	vcSceneObject_bounds_min(vc_object_2)[0] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_object_2)[1] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_object_2)[2] = 3.4028235e+38f;
	vcSceneObject_hit_bounds_max(vc_object_2)[0] = -3.4028235e+38f;
	vcSceneObject_hit_bounds_max(vc_object_2)[1] = -3.4028235e+38f;
	vcSceneObject_hit_bounds_max(vc_object_2)[2] = -3.4028235e+38f;
	vcSceneObject_hit_bounds_min(vc_object_2)[0] = 3.4028235e+38f;
	vcSceneObject_hit_bounds_min(vc_object_2)[1] = 3.4028235e+38f;
	vcSceneObject_hit_bounds_min(vc_object_2)[2] = 3.4028235e+38f;
	SceneObjectInsertBoundsAndHitBounds(vc_object_2, vc_object_2, vc_object_2 + 0x24u, &ignored, &ignored_3);
}

/* Stores the given object as the child at index arg1 in the cached scene object's child array, adding a
   reference with vcObjectAddRef and releasing the previous child with vcObjectRelease. */
void SceneObjectSetChild(uint32_t handle, uint32_t index, uint32_t child_handle)
{
	uint32_t child_handle_2 = 0, child_offset = 0, esi = 0, index_2 = 0, old_child = 0, vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 < vcObject_material_count(esi))
		{
			child_handle_2 = child_handle;
			vcObjectAddRef(child_handle_2);
			child_offset = index_2 * 9u;
			old_child = MaterialInstance_material(esi + 0xC0u + child_offset * 4u);
			esi = esi + child_offset * 4u + 0xC0u;
			vcObjectRelease(old_child);
			MEM32(esi) = child_handle_2;
		}
		return;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		index_2 = index;
		if ((int32_t)index_2 < vcObject_material_count(esi))
		{
			child_handle_2 = child_handle;
			vcObjectAddRef(child_handle_2);
			child_offset = index_2 * 9u;
			old_child = MaterialInstance_material(esi + 0xC0u + child_offset * 4u);
			esi = esi + child_offset * 4u + 0xC0u;
			vcObjectRelease(old_child);
			MEM32(esi) = child_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = vc_object_handle;
	vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = vc_object;
	esi = vc_object;
	index_2 = index;
	if ((int32_t)index_2 < vcObject_material_count(esi))
	{
		child_handle_2 = child_handle;
		vcObjectAddRef(child_handle_2);
		child_offset = index_2 * 9u;
		old_child = MaterialInstance_material(esi + 0xC0u + child_offset * 4u);
		esi = esi + child_offset * 4u + 0xC0u;
		vcObjectRelease(old_child);
		MEM32(esi) = child_handle_2;
	}
}

/* For piece arg1 of the piece array at +0xC4 (count at +0x1E4), sets the piece's time to vcGameTime,
   zeroes its value and clears flag bit 1. */
void EffectPieceReset(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, ecx = 0, index_2 = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		index_2 = index;
		if ((int32_t)index_2 <= vcObject_material_count(eax))
		{
			eax += index_2 * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		index_2 = index;
		if ((int32_t)index_2 <= vcObject_material_count(eax))
		{
			eax += index_2 * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	vcObjectCacheHandle = vc_object_handle;
	eax = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = eax;
	index_2 = index;
	if ((int32_t)index_2 <= vcObject_material_count(eax))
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
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		vcObject_morph_start_time(vcObjectCacheData) = start_time;
		return;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x210u) = start_time;
		return;
	}
	vcObjectCacheHandle = vc_object_handle;
	vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = vc_object;
	vcObject_morph_start_time(vc_object) = start_time;
}

/* Sets +0x200 (morph_mode) of the vcObject a handle names: the bits vcMeshSubmitGeometry reads to pick
   the two vertex frames of its meshes (1 loops through them, 2 ping-pong, 4 plays them once, 8 holds two
   frames blended, 0x10 loops a range). ThrustEffectSetBoost sets 8. */
void vcObjectSetMorphMode(uint32_t handle, uint32_t mode)
{
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		vcObject_morph_mode(vcObjectCacheData) = mode;
		return;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x200u) = mode;
		return;
	}
	vcObjectCacheHandle = vc_object_handle;
	vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = vc_object;
	vcObject_morph_mode(vc_object) = mode;
}

/* Sets +0x204, +0x208 and +0x20C of the vcObject a handle names: the two vertex frames to hold
   (morph_frame_a, morph_frame_b: in mode 0x10 the ends of the range) and the fraction between them
   (morph_blend). ThrustEffectSetBoost passes frames 0 and 5 and the boost, so a thrust flame follows the
   speed. */
void vcObjectSetMorphBlend(uint32_t handle, uint32_t frame_a, uint32_t frame_b, uint32_t blend)
{
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle != vcObjectCacheHandle)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
			vc_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_handle;
			vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
			vcObjectCacheData = vc_object;
		}
	}
	else
		vc_object = vcObjectCacheData;
	vcObject_morph_frame_a(vc_object) = frame_a;
	vcObject_morph_frame_b(vc_object) = frame_b;
	vcObject_morph_blend_BITS(vc_object) = blend;
}

/* Sets flag bit 0x10 of +0x1E0, records vcGameTime at +0x214 and arg1 at +0x218, i.e. marks the effect's
   pieces active with a start time and a value. */
void EffectPiecesActivate(uint32_t handle, uint32_t duration_ms)
{
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle != vcObjectCacheHandle)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
			vc_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_handle;
			vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
			vcObjectCacheData = vc_object;
		}
	}
	else
		vc_object = vcObjectCacheData;
	vcObject_object_flags(vc_object) |= 0x10u;
	vcObject_fade_start_time(vc_object) = vcGameTime;
	vcObject_fade_duration(vc_object) = duration_ms;
}

/* Clears flag bit 0x10 of the object's +0x1E0, the counterpart of EffectPiecesActivate. */
void EffectPiecesDeactivate(uint32_t handle)
{
	uint32_t vc_object = 0, vc_object_handle = 0;

	vc_object_handle = handle;
	if (vc_object_handle == vcObjectCacheHandle)
	{
		vc_object = vcObjectCacheData;
		vcObject_object_flags(vc_object) &= ~0x10u;
		return;
	}
	if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x1E0u) = MEM32(0x1E0u) & ~0x10u;
		return;
	}
	vcObjectCacheHandle = vc_object_handle;
	vc_object = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
	vcObjectCacheData = vc_object;
	vcObject_object_flags(vc_object) &= ~0x10u;
}

/* The vcObject class copy: fills the new object from the given one (0x87 words), then gives it the same
   model (SceneObjectCopyBoundsAndChildCount) and the same children (SceneObjectSetChild), copies its
   scene object part and clears its two lists of effects. Hands back the new object. */
uint32_t vcObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t child_ptr = 0, copy_record = 0, i = 0, i_2 = 0, source_child_ptr = 0, vc_class = 0, vc_object = 0, vc_object_handle = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_object_handle = handle;
	if (vc_object_handle != vcObjectCacheHandle)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
			copy_record = 0u;
		else
		{
			vc_class = vcClassByType(vc_object_handle >> 16);
			vcObjectCacheHandle = vc_object_handle;
			copy_record = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = copy_record;
		}
	}
	else
		copy_record = vcObjectCacheData;
	vc_object = source;
	i = 0u;
	x86_rep_movs32(copy_record, vc_object, 0x87u);
	vcObject_model(copy_record) = 0u;
	vcObject_material_count(copy_record) = 0;
	if (vcObject_material_count(vc_object) > 0)
	{
		child_ptr = copy_record + 0xC0u;
		do
		{
			MaterialInstance_material(child_ptr) = 0u;
			child_ptr += 0x24u;
			i++;
		} while ((int32_t)i < vcObject_material_count(vc_object));
	}
	SceneObjectCopyBoundsAndChildCount(vc_object_handle, vcObject_model(vc_object));
	i_2 = 0u;
	if (vcObject_material_count(copy_record) > 0)
	{
		source_child_ptr = vc_object + 0xC0u;
		do
		{
			SceneObjectSetChild(handle_2, i_2, MaterialInstance_material(source_child_ptr));
			source_child_ptr += 0x24u;
			i_2++;
		} while ((int32_t)i_2 < vcObject_material_count(copy_record));
	}
	vcSceneObjectCopy(handle_2, vc_object);
	vcObject_second_lights(copy_record)[0] = 0u;
	vcObject_second_lights(copy_record)[1] = 0u;
	vcObject_second_lights(copy_record)[2] = 0u;
	vcObject_lights(copy_record)[0] = 0u;
	vcObject_lights(copy_record)[1] = 0u;
	vcObject_lights(copy_record)[2] = 0u;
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
	uint32_t child_ptr = 0, file_2 = 0, frame = 0, handle_2 = 0, i = 0, ignored = 0, ignored_2 = 0, material = 0, object_handle = 0, object_handle_2 = 0, vc_object = 0, version_2 = 0;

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
			material = vcObjectLoad(file_2);
			MaterialInstance_material(child_ptr) = material;
			i++;
			child_ptr += 0x24u;
		} while ((int32_t)i < (int32_t)local->at_20);
		handle_2 = local->handle;
	}
	if ((uint32_t)vcObject_material_count(vc_object) == 0u)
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
	uint32_t camera_2 = 0, draw_record = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, fade_duration = 0, frame = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, lod_count = 0, model = 0, model_record = 0, record = 0, sphere_2 = 0, vc_material = 0, vc_material_2 = 0, vc_material_handle = 0, vc_material_handle_2 = 0, vc_mesh = 0, vc_object_handle = 0;
	uint32_t list_index = 0, camera_5 = 0, sphere_3 = 0, skip_cull_2 = 0, camera_4 = 0, handle_2 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	local = (vcObjectQueueDraw_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	camera_4 = camera;
	skip_cull_2 = skip_cull;
	sphere_3 = sphere;
	vc_object_handle = handle;
	if (vc_object_handle != vcObjectCacheHandle)
	{
		if (vc_object_handle == 0u || (vc_object_handle & ~0xFFFFFFu) != 0u)
			record = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_handle;
			record = MEM32((vc_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_handle >> 16)));
			vcObjectCacheData = record;
		}
	}
	else
		record = vcObjectCacheData;
	flags = ((uint8_t)vcObject_object_flags(record));
	camera_2 = camera;
	model_record = 0u;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0x7Fu;
	if ((flags & 4u) != 0u)
		EffectInstanceOrientFromPosition(record, camera_2);
	model = vcObject_model(record);
	if (model != vcObjectCacheHandle)
	{
		if (model != model_record && (model & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = model;
			vc_mesh = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
			vcObjectCacheData = vc_mesh;
			model_record = vc_mesh;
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
	lod_count = vcMesh_lod_count(model_record);
	i_2 = 0u;
	local->at_0[0].f = (float)x87_round(x87_round(x87_float(local->at_0[0].u) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((int32_t)lod_count > 0)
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
			eax = vcObject_material_count(record);
			edi += 4u;
			local->at_C[0] = local->at_C[0] + eax;
			i_2++;
		} while ((int32_t)i_2 < (int32_t)lod_count);
		camera_2 = camera_4;
	}
	if (vcMesh_range_count(model_record) <= (int32_t)local->at_C[0])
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
	flags = ((uint8_t)vcObject_object_flags(record));
	local->at_0[0].f = (float)x87_round(x87_float(local->at_0[2].u) - (double)local->at_3C);
	if ((flags & 0x10u) != 0u)
	{
		fade_duration = vcObject_fade_duration(record);
		edx = vcGameTime;
		eax = vcObject_fade_start_time(record) + fade_duration;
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
		local->at_0[2].u = fade_duration;
		f1 = (double)(int32_t)local->at_0[2].u;
		if ((int32_t)fade_duration < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		local->at_0[1].f = (float)x87_round(f0 / f1);
	}
	eax = vcObject_material_count(record);
	i = 0u;
	if ((int32_t)eax <= 0)
	{
		if ((((uint8_t)vcSceneObject_flags(record)) & 2u) == 0u)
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
		vc_material_handle = MEM32(ebx - 0x20u);
		if (vc_material_handle != vcObjectCacheHandle)
		{
			if (vc_material_handle == 0u || (vc_material_handle & ~0xFFFFFFu) != 0u)
			{
				eax = vcObject_material_count(record);
				ebx += 0x24u;
				i++;
				if ((int32_t)eax <= (int32_t)i)
					break;
				continue;
			}
			vcObjectCacheHandle = vc_material_handle;
			edx = vcClass_instances(vcClassByType(vc_material_handle >> 16));
			vc_material = MEM32((vc_material_handle & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = vc_material;
			vc_material_2 = vc_material;
		}
		else
			vc_material_2 = vcObjectCacheData;
		if (vc_material_2 == 0u)
		{
			eax = vcObject_material_count(record);
			ebx += 0x24u;
			i++;
			if ((int32_t)eax <= (int32_t)i)
				break;
			continue;
		}
		if (ecx == 0u)
		{
			if (vcMaterial_draw_list(vc_material_2) != 1u)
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
		DrawRecord_object(draw_record) = handle_2;
		DrawRecord_draw(draw_record) = ObjectDrawIndexed_VA;
		DrawRecord_part(draw_record) = ecx + i;
		DrawRecord_sort_order(draw_record) = vcMaterial_sort_order(vc_material_2);
		vc_material_handle_2 = MEM32(ebx - 0x20u);
		MEM32(draw_record + 0x54u) = local->at_C[2];
		DrawRecord_sort_handle(draw_record) = vc_material_handle_2;
		Matrix4x4FromRotationAndTranslation(draw_record, record, record + 0x24u);
		ecx = local->at_0[2].u;
		eax = vcObject_material_count(record);
		ebx += 0x24u;
		i++;
		if ((int32_t)eax <= (int32_t)i)
			break;
	}
	if ((((uint8_t)vcSceneObject_flags(record)) & 2u) == 0u)
		eax = EffectSpawnInstancesFromBoxFiltered(record, record + 0x60u, sphere_3);
	g_esp = g_esp + 0x90u;
	return eax;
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
