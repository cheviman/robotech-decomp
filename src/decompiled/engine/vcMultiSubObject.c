/**
 *    Name:        engine/vcMultiSubObject.c
 *    Description: the engine's vcMultiSubObject class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcMultiSubObject: allocates its 0x6C0 bytes, zeroed, and starts its scene
   object (vcSceneObjectInit, flags 0x14). */
uint32_t vcMultiSubObject_Create(uint32_t handle)
{
	uint32_t allocated = 0, result = 0, vc_multi_sub_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	x86_call(crt_calloc, 0x0011D25Du, 2, 1u, 0x6C0u);
	allocated = g_eax;
	vc_multi_sub_object = allocated;
	vcSceneObjectInit(handle_2, vc_multi_sub_object, 0x14u);
	result = vc_multi_sub_object;
	return result;
}

/* The destroy callback of vcMultiSubObject: lets go of the object and the elements of each of its groups
   (count at +0xC8, 0x138 bytes each at +0xCC) and frees their entries, then takes it out of the scene,
   lets go of its main object (+0xBC) and the objects it refers to, and frees the record. */
uint32_t vcMultiSubObject_Destroy(uint32_t handle, uint32_t multi_sub_object)
{
	uint32_t element_ptr = 0, freed = 0, group = 0, i = 0, i_2 = 0, j = 0, light_handle = 0, light_ptr = 0, mesh_handle = 0, vc_multi_sub_object = 0;
	uint32_t i_3 = 0, handle_2 = 0;

	handle_2 = handle;
	vc_multi_sub_object = multi_sub_object;
	group = vcMultiSubObject_groups(vc_multi_sub_object);
	i_2 = 0u;
	i_3 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) > 0)
	{
		do
		{
			mesh_handle = MEM32(group);
			if (mesh_handle != 0u)
			{
				vcObjectRelease(mesh_handle);
				j = 0u;
				if ((int32_t)MEM32(group + 8u) > 0)
				{
					element_ptr = group + 0x10u;
					do
					{
						vcObjectRelease(MEM32(element_ptr));
						element_ptr += 0x24u;
						j++;
					} while ((int32_t)j < (int32_t)MEM32(group + 8u));
					i_2 = i_3;
				}
				MultiSubObjectFreeEntry(vc_multi_sub_object, i_2);
			}
			group += 0x138u;
			i_2++;
			i_3 = i_2;
		} while ((int32_t)i_2 < vcMultiSubObject_group_count(vc_multi_sub_object));
	}
	x86_call(crt_free, 0x0011D305u, 1, vcMultiSubObject_bone_matrices(vc_multi_sub_object));
	x86_call(crt_free, 0x0011D311u, 1, vcMultiSubObject_hit_matrices(vc_multi_sub_object));
	x86_call(crt_free, 0x0011D31Du, 1, vcMultiSubObject_groups(vc_multi_sub_object));
	vcObjectRelease(vcMultiSubObject_main_object(vc_multi_sub_object));
	vcSceneObjectRemove(handle_2, vc_multi_sub_object);
	i = 0u;
	light_ptr = vc_multi_sub_object + 0xE4u;
	do
	{
		light_handle = MEM32(light_ptr);
		if (light_handle == 0u)
			break;
		vcObjectRelease(light_handle);
		light_ptr += 4u;
		i++;
	} while ((int32_t)i < 3);
	i = 0u;
	light_ptr = vc_multi_sub_object + 0xD8u;
	do
	{
		light_handle = MEM32(light_ptr);
		if (light_handle == 0u)
			break;
		vcObjectRelease(light_handle);
		light_ptr += 4u;
		i++;
	} while ((int32_t)i < 3);
	x86_call(crt_free, 0x0011D37Eu, 1, vc_multi_sub_object);
	freed = g_eax;
	return freed;
}

/* The collect callback of vcMultiSubObject: collects its main object (+0xBC) and the object and every
   element of each group (vcObjectCollectChanged) and hands back the changed bits it was given with
   theirs. */
uint32_t vcMultiSubObject_Collect(uint32_t multi_sub_object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, element_ptr = 0, group = 0, i = 0, next_group = 0, result = 0, vc_multi_sub_object = 0;
	uint32_t next_group_2 = 0, multi_sub_object_2 = 0;

	multi_sub_object_2 = multi_sub_object;
	vc_multi_sub_object = multi_sub_object;
	group = vcMultiSubObject_groups(vc_multi_sub_object);
	changed_2 = vcObjectCollectChanged(vcMultiSubObject_main_object(vc_multi_sub_object), list);
	changed_bits = changed | changed_2;
	next_group_2 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) <= 0)
	{
		result = changed_bits;
		return result;
	}
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(group), list);
		changed_bits |= changed_2;
		if ((int32_t)MEM32(group + 8u) > 0)
		{
			element_ptr = group + 0x10u;
			i = 0u;
			do
			{
				changed_2 = vcObjectCollectChanged(MEM32(element_ptr), list);
				changed_bits |= changed_2;
				element_ptr += 0x24u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(group + 8u));
			vc_multi_sub_object = multi_sub_object_2;
		}
		next_group = next_group_2 + 1u;
		group += 0x138u;
		next_group_2 = next_group;
	} while ((int32_t)next_group < vcMultiSubObject_group_count(vc_multi_sub_object));
	result = changed_bits;
	return result;
}

/* The reload callback of vcMultiSubObject: skips the placement the file holds (0x34 bytes, 0x18 more
   before version 8) and reloads its main object (+0xBC). Hands back 1. */
uint32_t vcMultiSubObject_Reload(uint32_t file, uint32_t version, uint32_t multi_sub_object)
{
	uint32_t file_2 = 0;

	file_2 = file;
	vcFileSkip(file_2, 0x34u);
	if (version < 8u)
		vcFileSkip(file_2, 0x18u);
	vcObjectReload(file_2, vcMultiSubObject_main_object(multi_sub_object));
	return 1u;
}

typedef volatile struct
{
	uint32_t second_count;
	uint32_t count;
} SceneGraphCollectValidObjects_Locals;

/* When bit 2 of the byte at esi+0x90 is clear, filters the valid objects of the arrays at esi+0xD8 and
   esi+0xE4 with ObjectArrayFilterValidObjects and collects them with
   SceneGraphCollectObjectsWithTransform, returning the number collected. */
uint32_t SceneGraphCollectValidObjects(uint32_t vc_scene_object, uint32_t query_box, uint32_t query_sphere)
{
	SceneGraphCollectValidObjects_Locals *local = NULL;
	uint32_t frame = 0, light_ptr = 0, light_ptr_2 = 0, result = 0, sphere = 0, surviving_count = 0, surviving_count_2 = 0;
	uint32_t query_sphere_2 = 0, query_box_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (SceneGraphCollectValidObjects_Locals *)XBOX_PTR(frame);
	query_box_2 = query_box;
	query_sphere_2 = query_sphere;
	result = 0u;
	local->second_count = 0u;
	local->count = 0u;
	if ((((uint8_t)vcSceneObject_flags(vc_scene_object)) & 2u) == 0u)
	{
		sphere = query_sphere;
		light_ptr = vc_scene_object + 0xD8u;
		surviving_count = ObjectArrayFilterValidObjects(3u, light_ptr, sphere);
		light_ptr_2 = vc_scene_object + 0xE4u;
		surviving_count_2 = surviving_count;
		surviving_count = ObjectArrayFilterValidObjects(3u, light_ptr_2, query_sphere_2);
		result = SceneGraphCollectObjectsWithTransform(vc_scene_object, vc_scene_object + 0x24u, query_box_2, query_sphere_2, 3u - surviving_count_2, vc_scene_object + surviving_count_2 * 4u + 0xD8u, 3u - surviving_count, vc_scene_object + surviving_count * 4u + 0xE4u, surviving_count_2, light_ptr, surviving_count, light_ptr_2, 1u, frame + 4u, frame);
	}
	g_esp = g_esp + 8u;
	return result;
}

/* Removes the entry at index ecx from the motion list whose count is at esi+0xF4 and whose 0x44-byte
   entries start at esi+0xF8, memmoving the following entries down and decrementing the count. */
void MotionListRemoveAt(uint32_t index, uint32_t object)
{
	uint32_t motion_count = 0;

	motion_count = vcMultiSubObject_motion_count(object);
	if ((int32_t)motion_count <= (int32_t)index)
		return;
	motion_count = motion_count - index - 1u;
	if ((int32_t)motion_count > 0)
	{
		index = index * 0x44u + object;
		x86_call(crt_memmove, 0x0011D53Du, 3, index + 0xF8u, index + 0x13Cu, motion_count * 0x44u);
	}
	vcMultiSubObject_motion_count(object)--;
}

/* Inserts a zeroed motion entry at index eax in the motion list at ebx+0xF8 (memmoving the following
   0x44-byte entries up and incrementing the count at ebx+0xF4, capped at 6). */
void MotionListInsertAt(uint32_t index, uint32_t object)
{
	uint32_t entry_ptr = 0, index_2 = 0, motion_count = 0;

	index_2 = index;
	motion_count = vcMultiSubObject_motion_count(object);
	if ((int32_t)motion_count >= 5)
		motion_count = 5u;
	motion_count -= index_2;
	if ((int32_t)motion_count > 0)
	{
		entry_ptr = index_2 * 0x44u + object;
		x86_call(crt_memmove, 0x0011D588u, 3, entry_ptr + 0x13Cu, entry_ptr + 0xF8u, motion_count * 0x44u);
	}
	x86_rep_stos32(index_2 * 0x44u + object + 0xF8u, 0u, 0x11u);
	motion_count = vcMultiSubObject_motion_count(object);
	if ((int32_t)motion_count < 6)
		vcMultiSubObject_motion_count(object) = motion_count + 1u;
}

/* Builds a 4x4 rotation matrix at eax from the quaternion at ecx and copies the translation at edx into
   eax+0x30. */
void QuaternionToMatrix(uint32_t matrix4x4, uint32_t quaternion, uint32_t vector3)
{
	float stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, z = 0, t1 = 0;

	f0 = (double)Quaternion_x(quaternion);
	f0 = x87_round(f0 + f0);
	f1 = (double)Quaternion_y(quaternion);
	f1 = x87_round(f1 + f1);
	z = (double)Quaternion_z(quaternion);
	stack_20 = (float)x87_round(z + z);
	stack = (float)x87_round(f0 * (double)Quaternion_x(quaternion));
	stack_8 = (float)x87_round(f1 * (double)Quaternion_y(quaternion));
	stack_18 = (float)x87_round(stack_20 * (double)Quaternion_z(quaternion));
	stack_1C = (float)x87_round(f1 * (double)Quaternion_x(quaternion));
	stack_14 = (float)x87_round(stack_20 * (double)Quaternion_x(quaternion));
	stack_C = (float)x87_round(stack_20 * (double)Quaternion_y(quaternion));
	t1 = f1;
	stack_10 = (float)x87_round(f0 * (double)Quaternion_w(quaternion));
	f0 = x87_round(t1 * (double)Quaternion_w(quaternion));
	f1 = x87_round(stack_20 * (double)Quaternion_w(quaternion));
	Matrix4x4_translation_x(matrix4x4) = Vector3_x(vector3);
	Matrix4x4_translation_y(matrix4x4) = Vector3_y(vector3);
	Matrix4x4_translation_z(matrix4x4) = Vector3_z(vector3);
	Matrix4x4_xx(matrix4x4) = (float)x87_round(1.0 - x87_round((double)stack_18 + stack_8));
	Matrix4x4_xw(matrix4x4) = 0.0f;
	Matrix4x4_yw(matrix4x4) = 0.0f;
	Matrix4x4_zw(matrix4x4) = 0.0f;
	Matrix4x4_translation_w(matrix4x4) = 1.0;
	Matrix4x4_yx(matrix4x4) = (float)x87_round(stack_1C - f1);
	Matrix4x4_zx(matrix4x4) = (float)x87_round(f0 + stack_14);
	Matrix4x4_xy(matrix4x4) = (float)x87_round(f1 + stack_1C);
	Matrix4x4_yy(matrix4x4) = (float)x87_round(1.0 - x87_round((double)stack_18 + stack));
	Matrix4x4_zy(matrix4x4) = (float)x87_round((double)stack_C - stack_10);
	Matrix4x4_xz(matrix4x4) = (float)x87_round(stack_14 - f0);
	Matrix4x4_yz(matrix4x4) = (float)x87_round((double)stack_10 + stack_C);
	Matrix4x4_zz(matrix4x4) = (float)x87_round(1.0 - x87_round((double)stack_8 + stack));
}

/* Hands back the size of a vcMultiSubObject: its main object's record, 0x138 bytes for each group, and
   with a what to count the size of the main object and of every group's object and elements. */
uint32_t vcMultiSubObject_GetSize(uint32_t multi_sub_object, uint32_t what)
{
	uint32_t entry_offset = 0, group_offset = 0, group_ptr = 0, groups = 0, i = 0, main_object = 0, next_group = 0, size = 0, total_size = 0, total_size_2 = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, what_2 = 0;
	uint32_t next_group_2 = 0, total_size_3 = 0;

	vc_multi_sub_object = multi_sub_object;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != vcObjectCacheHandle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
		{
			size = 0u;
			return size;
		}
		vcObjectCacheHandle = main_object;
		vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
		vcObjectCacheData = vc_multi_sub;
	}
	else
		vc_multi_sub = vcObjectCacheData;
	group_offset = 0u;
	if (vc_multi_sub == 0u)
	{
		size = 0u;
		return size;
	}
	what_2 = what;
	total_size = (((uint32_t)vcMultiSub_hit_node_count(vc_multi_sub) + vcMultiSub_raw_count(vc_multi_sub) + 0x1Bu) << 6) + vcMultiSubObject_group_count(vc_multi_sub_object) * 0x138u;
	if (what_2 == 0u)
	{
		size = total_size;
		return size;
	}
	size = vcObjectGetSize(vcMultiSubObject_main_object(vc_multi_sub_object), what_2);
	total_size += size;
	next_group_2 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) <= 0)
	{
		size = total_size;
		return size;
	}
	groups = vcMultiSubObject_groups(vc_multi_sub_object);
	for (;;)
	{
		size = vcObjectGetSize(MEM32(group_offset + groups), what_2);
		total_size += size;
		groups = vcMultiSubObject_groups(vc_multi_sub_object);
		group_ptr = group_offset + groups;
		i = 0u;
		total_size_3 = total_size;
		if ((int32_t)MEM32(group_offset + groups + 8u) > 0)
		{
			entry_offset = 0u;
			do
			{
				size = vcObjectGetSize(MEM32(entry_offset + group_ptr + 0x10u), what);
				total_size_2 = total_size_3 + size;
				groups = vcMultiSubObject_groups(vc_multi_sub_object);
				group_ptr = group_offset + groups;
				total_size_3 = total_size_2;
				i++;
				entry_offset += 0x24u;
			} while ((int32_t)i < (int32_t)MEM32(group_ptr + 8u));
			total_size = total_size_3;
		}
		next_group = next_group_2 + 1u;
		group_offset += 0x138u;
		next_group_2 = next_group;
		if (vcMultiSubObject_group_count(vc_multi_sub_object) <= (int32_t)next_group)
			break;
		what_2 = what;
	}
	size = total_size;
	return size;
}

/* Resolves the handle arg0 through vcClassByType into vcObjectCacheHandle and vcObjectCacheData, writing
   the cached object's +0xD8 pointer to arg1 and returning 3. */
uint32_t vcMultiSubObjectGetLights(uint32_t handle, uint32_t fields_out)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		MEM32(fields_out) = vcObjectCacheData + 0xD8u;
		return 3u;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(fields_out) = 0xD8u;
		return 3u;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	MEM32(fields_out) = vc_multi_sub_object + 0xD8u;
	return 3u;
}

/* Resolves the handles arg3 and arg0 through vcClassByType, and if the object for arg3 has bit 1 at
   +0x2C and the object for arg0 lacks bit 2 at +0x90, adds arg3 to arg0's three-slot reference array at
   +0xE4 via vcObjectAddRef. */
uint32_t vcMultiSubObjectTakeLight(uint32_t handle, uint32_t reference_handle)
{
	uint32_t cached_handle = 0, i = 0, light_slot_ptr = 0, object = 0, object_data = 0, reference_data = 0, reference_data_2 = 0, reference_handle_2 = 0, vc_class = 0;

	reference_handle_2 = reference_handle;
	cached_handle = vcObjectCacheHandle;
	if (reference_handle_2 != cached_handle)
	{
		if (reference_handle_2 == 0u || (reference_handle_2 & ~0xFFFFFFu) != 0u)
		{
			reference_data = vcObjectCacheData;
			reference_data_2 = 0u;
		}
		else
		{
			vc_class = vcClassByType(reference_handle_2 >> 16);
			cached_handle = reference_handle_2;
			vcObjectCacheHandle = cached_handle;
			reference_data = MEM32((reference_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = reference_data;
			reference_data_2 = reference_data;
		}
	}
	else
	{
		reference_data = vcObjectCacheData;
		reference_data_2 = reference_data;
	}
	object = handle;
	if (object != cached_handle)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = object;
			object = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = object;
			object_data = object;
		}
	}
	else
		object_data = reference_data;
	if (reference_data_2 == 0u || (MEM8(reference_data_2 + 0x2Cu) & 1u) == 0u || (MEM8(object_data + 0x90u) & 2u) != 0u)
		return object;
	i = 0u;
	light_slot_ptr = object_data + 0xE4u;
	for (;;)
	{
		object = MEM32(light_slot_ptr);
		if (object == reference_handle_2)
			return object;
		if (object == 0u)
			break;
		i++;
		light_slot_ptr += 4u;
		if ((int32_t)i >= 3)
			return object;
	}
	object = vcObjectAddRef(reference_handle_2);
	MEM32(object_data + i * 4u + 0xE4u) = object;
	return object;
}

typedef volatile struct
{
	uint32_t result;    /* vcMultiSub * */
	float matrix4x4_xx;
	float matrix4x4_xy;
	float matrix4x4_xz;
	uint32_t matrix4x4_xw;
	float matrix4x4_yx;
	float matrix4x4_yy;
	float matrix4x4_yz;
	uint32_t matrix4x4_yw;
	float matrix4x4_zx;
	float matrix4x4_zy;
	float matrix4x4_zz;
	uint32_t matrix4x4_zw;
	float matrix4x4_translation_x;
	float matrix4x4_translation_y;
	float matrix4x4_translation_z;
	uint32_t matrix4x4_translation_w;
} ObjectUpdateHitMatrices_Locals;

/* Resolves the object handle at esi+0xBC through vcObjectCacheHandle/vcClassByType and, when the dirty
   bit 4 of esi+0xC0 is set, recomputes the object's per-bone matrices with MatrixMultiply4x4 (using the
   cached transforms at esi+0xD0 and the matrix at esi), then clears that bit. */
uint32_t ObjectUpdateHitMatrices(uint32_t object)
{
	ObjectUpdateHitMatrices_Locals *local = NULL;
	uint32_t frame = 0, hit_matrix = 0, hit_node = 0, i = 0, node_bone = 0, result = 0;
	float rotation = 0, rotation_2 = 0, rotation_3 = 0, x = 0, y = 0, z = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (ObjectUpdateHitMatrices_Locals *)XBOX_PTR(frame);
	result = vcMultiSubObject_main_object(object);
	i = 0u;
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			local->result = 0u;
		else
		{
			vcObjectCacheHandle = result;
			result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(result >> 16)));
			vcObjectCacheData = result;
			local->result = result;
		}
	}
	else
	{
		result = vcObjectCacheData;
		local->result = result;
	}
	if ((((uint8_t)vcMultiSubObject_object_flags(object)) & 4u) == 0u)
	{
		g_esp = g_esp + 0x84u;
		return result;
	}
	rotation = vcSceneObject_rotation(object)[3];
	rotation_2 = vcSceneObject_rotation(object)[6];
	local->matrix4x4_xx = vcSceneObject_rotation(object)[0];
	rotation_3 = vcSceneObject_rotation(object)[1];
	local->matrix4x4_xy = rotation;
	rotation = vcSceneObject_rotation(object)[4];
	local->matrix4x4_xz = rotation_2;
	rotation_2 = vcSceneObject_rotation(object)[7];
	local->matrix4x4_yx = rotation_3;
	rotation_3 = vcSceneObject_rotation(object)[2];
	local->matrix4x4_yy = rotation;
	rotation = vcSceneObject_rotation(object)[5];
	local->matrix4x4_yz = rotation_2;
	rotation_2 = vcSceneObject_rotation(object)[8];
	hit_matrix = vcMultiSubObject_hit_matrices(object);
	local->matrix4x4_zx = rotation_3;
	x = Vector3_x(vcSceneObject_position_VA(object));
	local->matrix4x4_zy = rotation;
	y = Vector3_y(vcSceneObject_position_VA(object));
	local->matrix4x4_zz = rotation_2;
	z = Vector3_z(vcSceneObject_position_VA(object));
	hit_node = local->result;
	local->matrix4x4_xw = 0u;
	local->matrix4x4_yw = 0u;
	local->matrix4x4_zw = 0u;
	local->matrix4x4_translation_x = x;
	local->matrix4x4_translation_y = y;
	local->matrix4x4_translation_z = z;
	local->matrix4x4_translation_w = 0x3F800000u;
	if ((int32_t)MEM32(hit_node + 0xCu) <= 0)
	{
		result = vcMultiSubObject_object_flags(object) & ~4u;
		vcMultiSubObject_object_flags(object) = result;
		g_esp = g_esp + 0x84u;
		return result;
	}
	hit_node += 0x1858u;
	do
	{
		node_bone = MEM32(hit_node - 0x20u);
		if (node_bone != 0xFFFFFFFFu)
		{
			MatrixMultiply4x4(frame + 0x44u, (node_bone << 6) + vcMultiSubObject_bone_matrices(object), frame + 4u);
			MatrixMultiply4x4(hit_matrix, hit_node, frame + 0x44u);
		}
		else
			MatrixMultiply4x4(hit_matrix, hit_node, frame + 4u);
		hit_node += 0x80u;
		hit_matrix += 0x40u;
		i++;
	} while ((int32_t)i < (int32_t)MEM32(local->result + 0xCu));
	result = vcMultiSubObject_object_flags(object) & ~4u;
	vcMultiSubObject_object_flags(object) = result;
	g_esp = g_esp + 0x84u;
	return result;
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
	float rotation_xx;
	float rotation_xy;
	float rotation_xz;
	float rotation_yx;
	float rotation_yy;
	float rotation_yz;
	float rotation_zx;
	float rotation_zy;
	float rotation_zz;
} vcMultiSubObjectRayHit_Locals;

/* Resolves the object through vcObjectCacheHandle, gets its sub-object list with
   ObjectUpdateHitMatrices, and for each sub-object passes its transform matrices to
   RayIntersectTransformedBox, returning the first hit result. */
uint32_t vcMultiSubObjectRayHit(uint32_t handle, uint32_t ray, uint8_t arg2, uint32_t hit)
{
	vcMultiSubObjectRayHit_Locals *local = NULL;
	uint32_t cached_handle = 0, frame = 0, hit_node = 0, main_object = 0, matrix_offset = 0, object_data = 0, result = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;
	uint32_t result_2 = 0, hit_2 = 0, saved_arg2 = 0, ray_3 = 0, handle_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (vcMultiSubObjectRayHit_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	ray_3 = ray;
	saved_arg2 = arg2;
	hit_2 = hit;
	cached_handle = vcObjectCacheHandle;
	vc_multi_sub_object_handle = handle;
	matrix_offset = 0u;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			object_data = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			object_data = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = object_data;
			vc_multi_sub_object = object_data;
		}
	}
	else
	{
		object_data = vcObjectCacheData;
		vc_multi_sub_object = object_data;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			object_data = vc_multi_sub;
		}
	}
	result = ObjectUpdateHitMatrices(vc_multi_sub_object);
	result_2 = 0u;
	if ((int32_t)MEM32(object_data + 0xCu) <= 0)
	{
		g_esp = g_esp + 0x30u;
		return result;
	}
	hit_node = object_data + 0x1840u;
	do
	{
		local->rotation_xx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object));
		local->rotation_xy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x10u);
		local->rotation_xz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x20u);
		local->rotation_yx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 4u);
		local->rotation_yy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x14u);
		local->rotation_yz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x24u);
		local->rotation_zx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 8u);
		local->rotation_zy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x18u);
		local->rotation_zz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x28u);
		local->position_x = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x30u);
		local->position_y = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x34u);
		local->position_z = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x38u);
		result = RayIntersectTransformedBox(hit_node, frame + 0xCu, frame, handle_2, ray_3, hit_2);
		if (result != 0u && (saved_arg2 & 1u) != 0u)
			break;
		result = result_2 + 1u;
		hit_node += 0x80u;
		matrix_offset += 0x40u;
		result_2 = result;
	} while ((int32_t)result < (int32_t)MEM32(object_data + 0xCu));
	g_esp = g_esp + 0x30u;
	return result;
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
	float sphere_centre[3];
	float hit_radius;
	float transform_xx;
	float transform_xy;
	float transform_xz;
	float transform_yx;
	float transform_yy;
	float transform_yz;
	float transform_zx;
	float transform_zy;
	float transform_zz;
} vcMultiSubObjectSweepHit_Locals;

/* Resolves the object through vcObjectCacheHandle, gets its sub-object list with
   ObjectUpdateHitMatrices, and either calls SphereSweepAgainstBox per sub-object (when the object's
   value at +0xC4 is not greater than zero) or SphereSweepAgainstSphere on the object itself. */
uint32_t vcMultiSubObjectSweepHit(uint32_t handle, uint32_t trace)
{
	vcMultiSubObjectSweepHit_Locals *local = NULL;
	uint32_t cached_handle = 0, frame = 0, hit_node = 0, hit_result = 0, main_object = 0, matrix_offset = 0, result = 0, scene_sweep = 0, scene_sweep_4 = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t result_2 = 0, stack = 0, trace_2 = 0, handle_2 = 0;
	float x = 0, y = 0;
	double hit_radius = 0, t1 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (vcMultiSubObjectSweepHit_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	trace_2 = trace;
	cached_handle = vcObjectCacheHandle;
	vc_multi_sub_object_handle = handle;
	matrix_offset = 0u;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			cached_handle = vc_multi_sub_object_handle;
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			stack = vc_multi_sub;
		}
	}
	else
		stack = vc_multi_sub_object;
	result = ObjectUpdateHitMatrices(vc_multi_sub_object_2);
	hit_radius = (double)vcMultiSubObject_hit_radius(vc_multi_sub_object_2);
	t1 = 0.0f;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_radius, t1, 0u);
	if (!(hit_radius > t1))
	{
		hit_node = stack;
		result_2 = 0u;
		if ((int32_t)MEM32(hit_node + 0xCu) <= 0)
		{
			g_esp = g_esp + 0x40u;
			return result;
		}
		scene_sweep_4 = trace_2;
		hit_node += 0x1840u;
		do
		{
			local->transform_xx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2));
			local->transform_xy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x10u);
			local->transform_xz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x20u);
			local->transform_yx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 4u);
			local->transform_yy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x14u);
			local->transform_yz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x24u);
			local->transform_zx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 8u);
			local->transform_zy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x18u);
			local->transform_zz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x28u);
			local->position_x = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x30u);
			local->position_y = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x34u);
			local->position_z = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x38u);
			SphereSweepAgainstBox(hit_node, frame + 0x1Cu, frame, handle_2, scene_sweep_4, scene_sweep_4);
			result = result_2 + 1u;
			hit_node += 0x80u;
			matrix_offset += 0x40u;
			result_2 = result;
		} while ((int32_t)result < (int32_t)MEM32(stack + 0xCu));
		g_esp = g_esp + 0x40u;
		return result;
	}
	x = Vector3_x(vcSceneObject_position_VA(vc_multi_sub_object_2));
	y = Vector3_y(vcSceneObject_position_VA(vc_multi_sub_object_2));
	local->hit_radius = vcMultiSubObject_hit_radius(vc_multi_sub_object_2);
	local->sphere_centre[2] = Vector3_z(vcSceneObject_position_VA(vc_multi_sub_object_2));
	scene_sweep = trace_2;
	local->sphere_centre[0] = x;
	local->sphere_centre[1] = y;
	hit_result = SphereSweepAgainstSphere(frame + 0xCu, vc_multi_sub_object_handle, scene_sweep, scene_sweep);
	g_esp = g_esp + 0x40u;
	return hit_result;
}

/* Resolves the object through vcObjectCacheHandle and sets bit 4 of its flags field at +0xC0, returning
   the object. */
uint32_t ObjectSetFlags(uint32_t handle)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object = vcObjectCacheData;
		vcMultiSubObject_object_flags(vc_multi_sub_object) |= 4u;
		return vc_multi_sub_object;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xC0u) = MEM32(0xC0u) | 4u;
		return 0u;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	vcMultiSubObject_object_flags(vc_multi_sub_object) |= 4u;
	return vc_multi_sub_object;
}

/* Resolves the handle arg0 and rebuilds the object's list of unique element ids at 0x47C from every
   element object pointer in its sub-object array at 0xCC, storing the count at 0x6BC. */
void MultiSubObjectCollectElementIds(uint32_t handle)
{
	uint32_t cached_handle = 0, element_count_ptr = 0, element_ptr = 0, groups = 0, i = 0, j = 0, main_object = 0, material_count = 0, material_handle = 0, material_ptr = 0, next_group = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t element_count_ptr_2 = 0, next_group_2 = 0, stack = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object_2 = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object_2 = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object_2;
			vc_multi_sub_object = vc_multi_sub_object_2;
		}
	}
	else
	{
		vc_multi_sub_object_2 = vcObjectCacheData;
		vc_multi_sub_object = vc_multi_sub_object_2;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			stack = vc_multi_sub;
		}
	}
	else
		stack = vc_multi_sub_object_2;
	groups = vcMultiSubObject_groups(vc_multi_sub_object);
	vcMultiSubObject_material_count(vc_multi_sub_object) = 0;
	next_group_2 = 0u;
	if ((int32_t)MEM32(stack + 4u) <= 0)
		return;
	element_count_ptr = groups + 8u;
	element_count_ptr_2 = element_count_ptr;
	do
	{
		i = 0u;
		if ((int32_t)MEM32(element_count_ptr) > 0)
		{
			element_ptr = element_count_ptr + 8u;
			do
			{
				material_count = vcMultiSubObject_material_count(vc_multi_sub_object);
				j = 0u;
				if ((int32_t)material_count > 0)
				{
					material_handle = MEM32(element_ptr);
					material_ptr = vc_multi_sub_object + 0x47Cu;
					do
					{
						if (MaterialInstance_material(material_ptr) == material_handle)
							break;
						material_ptr += 0x24u;
						j++;
					} while ((int32_t)j < vcMultiSubObject_material_count(vc_multi_sub_object));
					element_count_ptr = element_count_ptr_2;
				}
				if (j == material_count)
				{
					MaterialInstance_material(vc_multi_sub_object + 0x47Cu + material_count * 9u * 4u) = MEM32(element_ptr);
					vcMultiSubObject_material_count(vc_multi_sub_object)++;
				}
				element_ptr += 0x24u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(element_count_ptr));
		}
		element_count_ptr += 0x138u;
		next_group = next_group_2 + 1u;
		next_group_2 = next_group;
		element_count_ptr_2 = element_count_ptr;
	} while ((int32_t)next_group < (int32_t)MEM32(stack + 4u));
}

/* Resolves the handle arg0 and reinitializes sub-object group arg1: it vcObjectRelease's the group's
   existing element objects, stores arg3 (vcObjectAddRef'd) as the group object and arg2 as its value,
   calls MultiSubObjectFreeEntry, and sizes the element count from arg3's class via vcClassByType. */
void MultiSubObjectSetGroup(uint32_t handle, uint32_t group, uint32_t value, uint32_t object_handle)
{
	uint32_t element_ptr = 0, group_index = 0, group_ptr = 0, i = 0, lod_range_count = 0, vc_mesh = 0, vc_mesh_2 = 0, vc_mesh_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;
	uint32_t group_2 = 0, stack = 0;

	group_2 = group;
	vc_multi_sub_object_handle = handle;
	i = 0u;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			stack = vc_multi_sub_object;
		}
	}
	else
		stack = vcObjectCacheData;
	group_index = group;
	group_ptr = group_index * 0x138u + MEM32(stack + 0xCCu);
	vc_mesh_handle = object_handle;
	vcObjectAddRef(vc_mesh_handle);
	vcObjectRelease(MEM32(group_ptr));
	MEM32(group_ptr) = vc_mesh_handle;
	MultiSubObjectFreeEntry(stack, group_index);
	if ((int32_t)MEM32(group_ptr + 8u) > 0)
	{
		element_ptr = group_ptr + 0x10u;
		do
		{
			vcObjectRelease(MEM32(element_ptr));
			element_ptr += 0x24u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(group_ptr + 8u));
		group_index = group_2;
	}
	MEM32(group_ptr + 8u) = 0u;
	if (vc_mesh_handle == 0u)
	{
		MEM32(group_ptr + 4u) = 0u;
		MEM32(group_ptr + 0xCu) = 0u;
		return;
	}
	if (vc_mesh_handle != vcObjectCacheHandle)
	{
		if ((vc_mesh_handle & ~0xFFFFFFu) != 0u)
			vc_mesh = 0u;
		else
		{
			vcObjectCacheHandle = vc_mesh_handle;
			vc_mesh_2 = MEM32((vc_mesh_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_mesh_handle >> 16)));
			vcObjectCacheData = vc_mesh_2;
			vc_mesh = vc_mesh_2;
		}
	}
	else
		vc_mesh = vcObjectCacheData;
	lod_range_count = vcMesh_lod_range_count(vc_mesh);
	if ((int32_t)lod_range_count > 8)
		lod_range_count = 8u;
	MEM32(group_ptr + 8u) = lod_range_count;
	MEM32(group_ptr + 4u) = value;
	MEM32(group_ptr + 0xCu) = 0u;
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
		vcObjectEntryAllocBuffers(stack, group_index);
}

/* Resolves the handle arg0 and sets element arg2 of sub-object group arg1 to arg3, vcObjectAddRef'ing
   the new object and vcObjectRelease'ing the old one. */
void MultiSubObjectSetElement(uint32_t handle, uint32_t group, uint32_t index, uint32_t object_handle)
{
	uint32_t element_count = 0, entry_offset = 0, group_cursor = 0, groups = 0, index_2 = 0, previous_object = 0, vc_material_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object = vcObjectCacheData;
		groups = vcMultiSubObject_groups(vc_multi_sub_object);
		group_cursor = group * 0x138u;
		element_count = MEM32(group_cursor + groups + 8u);
		group_cursor += groups;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)element_count)
		{
			vc_material_handle = object_handle;
			vcObjectAddRef(vc_material_handle);
			entry_offset = index_2 * 9u;
			previous_object = MEM32(group_cursor + entry_offset * 4u + 0x10u);
			group_cursor = group_cursor + entry_offset * 4u + 0x10u;
			vcObjectRelease(previous_object);
			MEM32(group_cursor) = vc_material_handle;
		}
		return;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		vc_multi_sub_object = 0u;
		groups = vcMultiSubObject_groups(vc_multi_sub_object);
		group_cursor = group * 0x138u;
		element_count = MEM32(group_cursor + groups + 8u);
		group_cursor += groups;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)element_count)
		{
			vc_material_handle = object_handle;
			vcObjectAddRef(vc_material_handle);
			entry_offset = index_2 * 9u;
			previous_object = MEM32(group_cursor + entry_offset * 4u + 0x10u);
			group_cursor = group_cursor + entry_offset * 4u + 0x10u;
			vcObjectRelease(previous_object);
			MEM32(group_cursor) = vc_material_handle;
		}
		return;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	groups = vcMultiSubObject_groups(vc_multi_sub_object);
	group_cursor = group * 0x138u;
	element_count = MEM32(group_cursor + groups + 8u);
	group_cursor += groups;
	index_2 = index;
	if ((int32_t)index_2 < (int32_t)element_count)
	{
		vc_material_handle = object_handle;
		vcObjectAddRef(vc_material_handle);
		entry_offset = index_2 * 9u;
		previous_object = MEM32(group_cursor + entry_offset * 4u + 0x10u);
		group_cursor = group_cursor + entry_offset * 4u + 0x10u;
		vcObjectRelease(previous_object);
		MEM32(group_cursor) = vc_material_handle;
	}
}

typedef volatile struct
{
	float position_x;
	float position_y;
	float position_z;
	uint8_t gap_C[24];
	float rotation_xx;
	float rotation_xy;
	float rotation_xz;
	float rotation_yx;
	float rotation_yy;
	float rotation_yz;
	float rotation_zx;
	float rotation_zy;
	float rotation_zz;
} MultiSubObjectUpdateBounds_Locals;

/* Recomputes the object's axis-aligned bounding box at offset 0x78 from each sub-object's transform
   matrix in the array at 0xD0 (expanding min/max through BoundingBoxUnion), then unions it with the
   radius box from 0xC4 and calls SceneObjectInsertBoundsAndHitBounds. */
uint32_t MultiSubObjectUpdateBounds(uint32_t handle)
{
	MultiSubObjectUpdateBounds_Locals *local = NULL;
	uint32_t bounds = 0, cached_handle = 0, frame = 0, group = 0, hit_bounds = 0, i = 0, i_2 = 0, main_object = 0, matrix_offset = 0, matrix_offset_2 = 0, mesh_data = 0, object = 0, result = 0, vc_class = 0, vc_mesh = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t stack = 0;
	double f1 = 0, hit_radius = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (MultiSubObjectUpdateBounds_Locals *)XBOX_PTR(frame);
	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			stack = vc_multi_sub;
		}
	}
	else
		stack = vc_multi_sub_object;
	bounds = vc_multi_sub_object_2 + 0x60u;
	LevelBox_min_x(bounds) = 3.4028235e+38f;
	LevelBox_min_y(bounds) = 3.4028235e+38f;
	LevelBox_min_z(bounds) = 3.4028235e+38f;
	LevelBox_max_x(bounds) = -3.4028235e+38f;
	LevelBox_max_y(bounds) = -3.4028235e+38f;
	LevelBox_max_z(bounds) = -3.4028235e+38f;
	result = vcMultiSubObject_bone_matrices(vc_multi_sub_object_2);
	group = vcMultiSubObject_groups(vc_multi_sub_object_2);
	if (result == 0u)
	{
		g_esp = g_esp + 0x48u;
		return result;
	}
	i_2 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object_2) > 0)
	{
		vc_mesh = vcObjectCacheData;
		do
		{
			object = vcMultiSubGroup_object(group);
			if (object != 0u && (((uint8_t)vcMultiSubGroup_flags(group)) & 4u) == 0u)
			{
				if (object != vcObjectCacheHandle)
				{
					if ((object & ~0xFFFFFFu) != 0u)
						mesh_data = 0u;
					else
					{
						vcObjectCacheHandle = object;
						vc_mesh = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
						vcObjectCacheData = vc_mesh;
						mesh_data = vc_mesh;
					}
				}
				else
					mesh_data = vc_mesh;
				if ((vcMesh_flags(mesh_data) & 1u) == 0u)
				{
					matrix_offset = (uint32_t)vcMultiSubGroup_bone(group) << 6;
					local->rotation_xx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2));
					local->rotation_xy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x10u);
					local->rotation_xz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x20u);
					local->rotation_yx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 4u);
					local->rotation_yy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x14u);
					local->rotation_yz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x24u);
					local->rotation_zx = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 8u);
					local->rotation_zy = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x18u);
					local->rotation_zz = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x28u);
					local->position_x = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x30u);
					local->position_y = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x34u);
					local->position_z = (float)FLOAT_AT(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x38u);
					BoundingBoxTransformByMatrix(frame + 0xCu, mesh_data + 0x28u, frame + 0x24u, frame);
					BoundingBoxUnion(matrix_offset, frame + 0xCu, bounds);
					vc_mesh = vcObjectCacheData;
				}
			}
			group += 0x138u;
			i_2++;
		} while ((int32_t)i_2 < vcMultiSubObject_group_count(vc_multi_sub_object_2));
	}
	result = MEM32(stack);
	i = 0u;
	if ((int32_t)result > 0)
	{
		matrix_offset_2 = 0u;
		do
		{
			local->rotation_xx = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2));
			local->rotation_xy = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x10u);
			local->rotation_xz = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x20u);
			local->rotation_yx = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 4u);
			local->rotation_yy = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x14u);
			local->rotation_yz = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x24u);
			local->rotation_zx = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 8u);
			local->rotation_zy = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x18u);
			local->rotation_zz = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x28u);
			local->position_x = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x30u);
			local->position_y = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x34u);
			local->position_z = (float)FLOAT_AT(matrix_offset_2 + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + 0x38u);
			if ((double)local->position_x < (double)LevelBox_min_x(bounds))
				LevelBox_min_x(bounds) = local->position_x;
			if ((double)local->position_y < (double)LevelBox_min_y(bounds))
				LevelBox_min_y(bounds) = local->position_y;
			if ((double)local->position_z < (double)LevelBox_min_z(bounds))
				LevelBox_min_z(bounds) = local->position_z;
			if ((double)local->position_x > (double)LevelBox_max_x(bounds))
				LevelBox_max_x(bounds) = local->position_x;
			if ((double)local->position_y > (double)LevelBox_max_y(bounds))
				LevelBox_max_y(bounds) = local->position_y;
			if ((double)local->position_z > (double)LevelBox_max_z(bounds))
				LevelBox_max_z(bounds) = local->position_z;
			result = stack;
			matrix_offset_2 += 0x40u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(result));
	}
	if (!((double)vcMultiSubObject_hit_radius(vc_multi_sub_object_2) > 0.0f))
	{
		LevelBox_min_x(vcSceneObject_hit_bounds_VA(vc_multi_sub_object_2)) = LevelBox_min_x(bounds);
		LevelBox_min_y(vcSceneObject_hit_bounds_VA(vc_multi_sub_object_2)) = LevelBox_min_y(bounds);
		LevelBox_min_z(vcSceneObject_hit_bounds_VA(vc_multi_sub_object_2)) = LevelBox_min_z(bounds);
		LevelBox_max_x(vcSceneObject_hit_bounds_VA(vc_multi_sub_object_2)) = LevelBox_max_x(bounds);
		LevelBox_max_y(vcSceneObject_hit_bounds_VA(vc_multi_sub_object_2)) = LevelBox_max_y(bounds);
		result = LevelBox_max_z_BITS(bounds);
		LevelBox_max_z_BITS(vcSceneObject_hit_bounds_VA(vc_multi_sub_object_2)) = result;
		result = SceneObjectInsertBoundsAndHitBounds(result, vc_multi_sub_object_2, vc_multi_sub_object_2, vc_multi_sub_object_2 + 0x24u);
		g_esp = g_esp + 0x48u;
		return result;
	}
	hit_radius = (double)vcMultiSubObject_hit_radius(vc_multi_sub_object_2);
	hit_bounds = vc_multi_sub_object_2 + 0x78u;
	if (!(hit_radius < 0.0f))
	{
		f1 = -hit_radius;
		LevelBox_min_x(hit_bounds) = (float)f1;
		LevelBox_min_y(hit_bounds) = (float)f1;
		LevelBox_min_z(hit_bounds) = (float)f1;
		LevelBox_max_x(hit_bounds) = (float)hit_radius;
		LevelBox_max_y(hit_bounds) = (float)hit_radius;
		LevelBox_max_z(hit_bounds) = (float)hit_radius;
		result = BoundingBoxUnion(result, bounds, hit_bounds);
		result = SceneObjectInsertBoundsAndHitBounds(result, vc_multi_sub_object_2, vc_multi_sub_object_2, vc_multi_sub_object_2 + 0x24u);
		g_esp = g_esp + 0x48u;
		return result;
	}
	LevelBox_min_x(hit_bounds) = 3.4028235e+38f;
	LevelBox_min_y(hit_bounds) = 3.4028235e+38f;
	LevelBox_min_z(hit_bounds) = 3.4028235e+38f;
	result = 0xFF7FFFFFu;
	LevelBox_max_x(hit_bounds) = -3.4028235e+38f;
	LevelBox_max_y(hit_bounds) = -3.4028235e+38f;
	LevelBox_max_z(hit_bounds) = -3.4028235e+38f;
	result = BoundingBoxUnion(result, bounds, hit_bounds);
	result = SceneObjectInsertBoundsAndHitBounds(result, vc_multi_sub_object_2, vc_multi_sub_object_2, vc_multi_sub_object_2 + 0x24u);
	g_esp = g_esp + 0x48u;
	return result;
}

/* Resolves the object through vcObjectCacheHandle, copies arg1 entries of 0x3Cu bytes from arg2 into the
   object's array at +0x294, and stores the count at +0x290. */
uint32_t ObjectSetNodeArray(uint32_t handle, uint32_t count, uint32_t nodes)
{
	uint8_t byte_count = 0;
	uint32_t aim_nodes = 0, copy_length = 0, count_2 = 0, nodes_2 = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object = vcObjectCacheData;
	count_2 = count;
	if ((int32_t)count_2 <= 0)
		return vc_multi_sub_object;
	nodes_2 = nodes;
	if (nodes_2 != 0u)
	{
		copy_length = count_2 * 0x3Cu;
		byte_count = (uint8_t)copy_length;
		copy_length = copy_length >> 2;
		aim_nodes = vc_multi_sub_object + 0x294u;
		x86_rep_movs32(aim_nodes, nodes_2, copy_length);
		x86_rep_movs8(aim_nodes + copy_length * 4u, nodes_2 + copy_length * 4u, byte_count & 3u);
	}
	vcMultiSubObject_aim_node_count(vc_multi_sub_object) = count_2;
	return vc_multi_sub_object;
}

/* Resolves the object through vcObjectCacheHandle and writes the three floats at arg2 into the
   0x3Cu-byte record arg1 at +0x294 (its vector at +0x29C), as done by the weapon-node callers such as
   ZenWarriorHeavy_UpdateWeaponNodes and UnitAimWeaponsAtTarget. */
uint32_t ObjectSetNodePosition(uint32_t handle, uint32_t node, uint32_t position)
{
	uint32_t object_data = 0, vc_multi_sub_object_handle = 0, vector3 = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			object_data = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = object_data;
		}
	}
	else
		object_data = vcObjectCacheData;
	vector3 = position;
	object_data += node * 0x3Cu;
	MEMF(object_data + 0x29Cu) = Vector3_x(vector3);
	MEMF(object_data + 0x2A0u) = Vector3_y(vector3);
	MEMF(object_data + 0x2A4u) = Vector3_z(vector3);
	return object_data;
}

typedef volatile struct
{
	uint32_t matrix_xx;
	uint32_t matrix_xy;
	uint32_t matrix_xz;
	uint32_t matrix_yx;
	uint32_t matrix_yy;
	uint32_t matrix_yz;
	uint32_t matrix_zx;
	uint32_t matrix_zy;
	uint32_t matrix_zz;
} ObjectSetNodeEnabled_Locals;

/* Enables or disables the part slot at index arg1 of the object resolved from arg0, setting the enabled
   flag, storing vcGameTime when disabling, and computing heading/pitch via MatrixGetHeadingPitch from
   the object's matrix when enabling. */
uint32_t ObjectSetNodeEnabled(uint32_t handle, uint32_t part, uint32_t enabled)
{
	ObjectSetNodeEnabled_Locals *local = NULL;
	uint32_t aim_node = 0, bone_matrices = 0, frame = 0, matrix_element = 0, result = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (ObjectSetNodeEnabled_Locals *)XBOX_PTR(frame);
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	result = enabled;
	aim_node = (part + 0xBu) * 0x3Cu + vc_multi_sub_object_2;
	if (result == 0u)
	{
		result = AimNode_flags(aim_node);
		if ((result & 1u) != 0u)
		{
			result = (result & ~1u) | 8u;
			AimNode_flags(aim_node) = result;
			AimNode_stop_time(aim_node) = vcGameTime;
		}
		g_esp = g_esp + 0x24u;
		return result;
	}
	if ((((uint8_t)AimNode_flags(aim_node)) & 1u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return result;
	}
	result = AimNode_bone(aim_node);
	if ((int32_t)result >= 0)
	{
		bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object_2);
		result = result << 6;
		matrix_element = MEM32(result + bone_matrices);
		result += bone_matrices;
		local->matrix_xx = matrix_element;
		local->matrix_xy = MEM32(result + 0x10u);
		local->matrix_xz = MEM32(result + 0x20u);
		local->matrix_yx = MEM32(result + 4u);
		local->matrix_yy = MEM32(result + 0x14u);
		local->matrix_yz = MEM32(result + 0x24u);
		local->matrix_zx = MEM32(result + 8u);
		local->matrix_zy = MEM32(result + 0x18u);
		local->matrix_zz = MEM32(result + 0x28u);
		result = MatrixGetHeadingPitch(frame, aim_node + 0x30u, aim_node + 0x34u);
	}
	AimNode_flags(aim_node) = (AimNode_flags(aim_node) & ~8u) | 1u;
	g_esp = g_esp + 0x24u;
	return result;
}

/* Searches the object's child list at +0x14 (count at +0) for the entry whose name string equals arg1
   and returns its index, or 0xFFFFFFFF when no entry matches. */
uint32_t ObjectFindChildIndex(uint32_t handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t name_char = 0, name_char_2 = 0;
	uint32_t bone_count = 0, bone_name = 0, bone_name_ptr = 0, cached_handle = 0, compare_result = 0, i = 0, i_2 = 0, main_object = 0, name_ptr = 0, object_data = 0, vc_class = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint8_t t1 = 0, t2 = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			object_data = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = object_data;
		}
	}
	else
		object_data = vc_multi_sub_object;
	bone_count = MEM32(object_data);
	i = 0xFFFFFFFFu;
	i_2 = 0u;
	bone_name = MEM32(object_data + 0x14u);
	if ((int32_t)bone_count <= 0)
		return i;
	for (;;)
	{
		name_ptr = name;
		bone_name_ptr = bone_name;
		for (;;)
		{
			name_char = MEM8(name_ptr);
			name_char_2 = (uint8_t)name_char;
			t1 = MEM8(bone_name_ptr);
			carry = name_char < t1;
			if (name_char != t1)
			{
				compare_result = carry ? 0xFFFFFFFFu : 1u;
				break;
			}
			if (name_char_2 != 0u)
			{
				name_char = MEM8(name_ptr + 1u);
				name_char_2 = (uint8_t)name_char;
				t2 = MEM8(bone_name_ptr + 1u);
				carry = name_char < t2;
				if (name_char != t2)
				{
					compare_result = carry ? 0xFFFFFFFFu : 1u;
					break;
				}
				name_ptr += 2u;
				bone_name_ptr += 2u;
				if (name_char_2 != 0u)
					continue;
			}
			compare_result = 0u;
			break;
		}
		if (compare_result == 0u)
			break;
		i_2++;
		bone_name += 0x80u;
		if ((int32_t)bone_count <= (int32_t)i_2)
			return 0xFFFFFFFFu;
	}
	i = i_2;
	return i;
}

/* Searches the object's embedded child array at +0x18 (count at +8) for the entry whose name string
   equals arg1 and returns its index, or 0xFFFFFFFF when no entry matches. */
uint32_t ObjectFindEmbeddedChildIndex(uint32_t handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t name_char = 0, name_char_2 = 0;
	uint32_t bone_count = 0, bone_name = 0, bone_name_ptr = 0, cached_handle = 0, compare_result = 0, i = 0, i_2 = 0, main_object = 0, name_ptr = 0, object_data = 0, vc_class = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint8_t t1 = 0, t2 = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			object_data = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = object_data;
		}
	}
	else
		object_data = vc_multi_sub_object;
	bone_count = MEM32(object_data + 8u);
	i = 0xFFFFFFFFu;
	i_2 = 0u;
	bone_name = object_data + 0x18u;
	if ((int32_t)bone_count <= 0)
		return i;
	for (;;)
	{
		name_ptr = name;
		bone_name_ptr = bone_name;
		for (;;)
		{
			name_char = MEM8(name_ptr);
			name_char_2 = (uint8_t)name_char;
			t1 = MEM8(bone_name_ptr);
			carry = name_char < t1;
			if (name_char != t1)
			{
				compare_result = carry ? 0xFFFFFFFFu : 1u;
				break;
			}
			if (name_char_2 != 0u)
			{
				name_char = MEM8(name_ptr + 1u);
				name_char_2 = (uint8_t)name_char;
				t2 = MEM8(bone_name_ptr + 1u);
				carry = name_char < t2;
				if (name_char != t2)
				{
					compare_result = carry ? 0xFFFFFFFFu : 1u;
					break;
				}
				name_ptr += 2u;
				bone_name_ptr += 2u;
				if (name_char_2 != 0u)
					continue;
			}
			compare_result = 0u;
			break;
		}
		if (compare_result == 0u)
			break;
		i_2++;
		bone_name += 0x80u;
		if ((int32_t)bone_count <= (int32_t)i_2)
			return 0xFFFFFFFFu;
	}
	i = i_2;
	return i;
}

/* Resolves arg0 through vcClassByType and scans the node table at object+0xCC for the node whose name
   matches arg1, returning its index or -1. */
uint32_t ObjectFindGroupByBoneName(uint32_t handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t name_char = 0, name_char_2 = 0;
	uint32_t bone_name_ptr = 0, cached_handle = 0, compare_result = 0, group = 0, group_count = 0, i = 0, i_2 = 0, main_object = 0, name_ptr = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t2 = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			stack = vc_multi_sub;
		}
	}
	else
		stack = vc_multi_sub_object;
	group_count = vcMultiSubObject_group_count(vc_multi_sub_object_2);
	group = vcMultiSubObject_groups(vc_multi_sub_object_2);
	i = 0xFFFFFFFFu;
	i_2 = 0u;
	if ((int32_t)group_count <= 0)
		return i;
	for (;;)
	{
		if (MEM32(group) != 0u)
		{
			name_ptr = name;
			bone_name_ptr = (MEM32(group + 4u) << 7) + MEM32(stack + 0x14u);
			for (;;)
			{
				name_char = MEM8(name_ptr);
				name_char_2 = (uint8_t)name_char;
				t1 = MEM8(bone_name_ptr);
				carry = name_char < t1;
				if (name_char != t1)
				{
					compare_result = carry ? 0xFFFFFFFFu : 1u;
					break;
				}
				if (name_char_2 != 0u)
				{
					name_char = MEM8(name_ptr + 1u);
					name_char_2 = (uint8_t)name_char;
					t2 = MEM8(bone_name_ptr + 1u);
					carry = name_char < t2;
					if (name_char != t2)
					{
						compare_result = carry ? 0xFFFFFFFFu : 1u;
						break;
					}
					name_ptr += 2u;
					bone_name_ptr += 2u;
					if (name_char_2 != 0u)
						continue;
				}
				compare_result = 0u;
				break;
			}
			if (compare_result == 0u)
				break;
		}
		i_2++;
		group += 0x138u;
		if ((int32_t)group_count <= (int32_t)i_2)
			return 0xFFFFFFFFu;
	}
	i = i_2;
	return i;
}

typedef volatile struct
{
	float matrix4x4_xx;
	float matrix4x4_xy;
	float matrix4x4_xz;
	uint32_t matrix4x4_xw;
	float matrix4x4_yx;
	float matrix4x4_yy;
	float matrix4x4_yz;
	uint32_t matrix4x4_yw;
	float matrix4x4_zx;
	float matrix4x4_zy;
	float matrix4x4_zz;
	uint32_t matrix4x4_zw;
	float matrix4x4_translation_x;
	float matrix4x4_translation_y;
	float matrix4x4_translation_z;
	uint32_t matrix4x4_translation_w;
	float matrix4x4_xx_2;
	float matrix4x4_xy_2;
	float matrix4x4_xz_2;
	uint8_t gap_4C[4];
	float matrix4x4_yx_2;
	float matrix4x4_yy_2;
	float matrix4x4_yz_2;
	uint8_t gap_5C[4];
	float matrix4x4_zx_2;
	float matrix4x4_zy_2;
	float matrix4x4_zz_2;
	uint8_t gap_6C[4];
	float matrix4x4_translation_x_2;
	float matrix4x4_translation_y_2;
	float matrix4x4_translation_z_2;
} ObjectGetBoneWorldTransform_Locals;

/* Builds a 4x4 matrix from the object's fields, multiplies it by the node matrix at object+0xD0 via
   MatrixMultiply4x4, and copies the resulting rotation and translation into arg3. */
uint32_t ObjectGetBoneWorldTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	ObjectGetBoneWorldTransform_Locals *local = NULL;
	uint32_t frame = 0, matrix3x3 = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0, vector3 = 0;
	uint32_t matrix_2 = 0;
	float xy = 0, xz = 0, y = 0, yx = 0, yy = 0, yz = 0, z = 0, zx = 0, zy = 0, zz = 0;
	double x = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (ObjectGetBoneWorldTransform_Locals *)XBOX_PTR(frame);
	matrix_2 = matrix;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object = vcObjectCacheData;
	local->matrix4x4_xx = vcSceneObject_rotation(vc_multi_sub_object)[0];
	local->matrix4x4_xy = vcSceneObject_rotation(vc_multi_sub_object)[3];
	local->matrix4x4_xz = vcSceneObject_rotation(vc_multi_sub_object)[6];
	local->matrix4x4_xw = 0u;
	local->matrix4x4_yx = vcSceneObject_rotation(vc_multi_sub_object)[1];
	local->matrix4x4_yy = vcSceneObject_rotation(vc_multi_sub_object)[4];
	local->matrix4x4_yz = vcSceneObject_rotation(vc_multi_sub_object)[7];
	local->matrix4x4_yw = 0u;
	local->matrix4x4_zx = vcSceneObject_rotation(vc_multi_sub_object)[2];
	local->matrix4x4_zy = vcSceneObject_rotation(vc_multi_sub_object)[5];
	local->matrix4x4_zz = vcSceneObject_rotation(vc_multi_sub_object)[8];
	local->matrix4x4_zw = 0u;
	local->matrix4x4_translation_x = Vector3_x(vcSceneObject_position_VA(vc_multi_sub_object));
	local->matrix4x4_translation_y = Vector3_y(vcSceneObject_position_VA(vc_multi_sub_object));
	local->matrix4x4_translation_z = Vector3_z(vcSceneObject_position_VA(vc_multi_sub_object));
	local->matrix4x4_translation_w = 0x3F800000u;
	node = (node << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	MatrixMultiply4x4(frame + 0x40u, node, frame);
	matrix3x3 = matrix_2;
	xy = local->matrix4x4_yx_2;
	Matrix3x3_xx(matrix3x3) = (float)(double)local->matrix4x4_xx_2;
	xz = local->matrix4x4_zx_2;
	x = (double)local->matrix4x4_translation_x_2;
	Matrix3x3_xy(matrix3x3) = xy;
	yx = local->matrix4x4_xy_2;
	Matrix3x3_xz(matrix3x3) = xz;
	yy = local->matrix4x4_yy_2;
	Matrix3x3_yx(matrix3x3) = yx;
	yz = local->matrix4x4_zy_2;
	Matrix3x3_yy(matrix3x3) = yy;
	zx = local->matrix4x4_xz_2;
	Matrix3x3_yz(matrix3x3) = yz;
	zy = local->matrix4x4_yz_2;
	Matrix3x3_zx(matrix3x3) = zx;
	zz = local->matrix4x4_zz_2;
	Matrix3x3_zy(matrix3x3) = zy;
	y = local->matrix4x4_translation_y_2;
	Matrix3x3_zz(matrix3x3) = zz;
	vector3 = position;
	z = local->matrix4x4_translation_z_2;
	Vector3_x(vector3) = (float)x;
	Vector3_y(vector3) = y;
	Vector3_z(vector3) = z;
	g_esp = g_esp + 0x80u;
	return vector3;
}

/* Extracts the rotation matrix and translation from the node's 4x4 matrix at object+0xD0 into arg2 and
   arg3. */
uint32_t ObjectGetBoneTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	uint32_t matrix3x3 = 0, matrix_offset = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0, vector3 = 0, z = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object_2 = vcObjectCacheData;
		matrix_offset = node << 6;
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = MEMF(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2));
		Matrix3x3_xy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x10u);
		Matrix3x3_xz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x20u);
		Matrix3x3_yx(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 4u);
		Matrix3x3_yy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x14u);
		Matrix3x3_yz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x24u);
		Matrix3x3_zx(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 8u);
		Matrix3x3_zy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x18u);
		Matrix3x3_zz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x28u);
		vector3 = position;
		Vector3_x(vector3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x30u);
		Vector3_y(vector3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x34u);
		z = MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x38u);
		Vector3_z_BITS(vector3) = z;
		return z;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		vc_multi_sub_object_2 = 0u;
		matrix_offset = node << 6;
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = MEMF(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2));
		Matrix3x3_xy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x10u);
		Matrix3x3_xz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x20u);
		Matrix3x3_yx(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 4u);
		Matrix3x3_yy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x14u);
		Matrix3x3_yz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x24u);
		Matrix3x3_zx(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 8u);
		Matrix3x3_zy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x18u);
		Matrix3x3_zz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x28u);
		vector3 = position;
		Vector3_x(vector3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x30u);
		Vector3_y(vector3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x34u);
		z = MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x38u);
		Vector3_z_BITS(vector3) = z;
		return z;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	vc_multi_sub_object_2 = vc_multi_sub_object;
	matrix_offset = node << 6;
	matrix3x3 = matrix;
	Matrix3x3_xx(matrix3x3) = MEMF(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2));
	Matrix3x3_xy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x10u);
	Matrix3x3_xz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x20u);
	Matrix3x3_yx(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 4u);
	Matrix3x3_yy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x14u);
	Matrix3x3_yz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x24u);
	Matrix3x3_zx(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 8u);
	Matrix3x3_zy(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x18u);
	Matrix3x3_zz(matrix3x3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x28u);
	vector3 = position;
	Vector3_x(vector3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x30u);
	Vector3_y(vector3) = MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x34u);
	z = MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x38u);
	Vector3_z_BITS(vector3) = z;
	return z;
}

/* Sets the node's 4x4 matrix at object+0xD0 from the rotation in arg2 and translation in arg3, with the
   last row (0,0,0,1). */
uint32_t ObjectSetBoneTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	uint32_t matrix3x3 = 0, matrix_offset = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0, vector3 = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	matrix3x3 = matrix;
	matrix_offset = node << 6;
	MEMF(matrix_offset + vcMultiSubObject_bone_matrices(vc_multi_sub_object_2)) = Matrix3x3_xx(matrix3x3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 4u) = Matrix3x3_yx(matrix3x3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 8u) = Matrix3x3_zx(matrix3x3);
	MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0xCu) = 0u;
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x10u) = Matrix3x3_xy(matrix3x3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x14u) = Matrix3x3_yy(matrix3x3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x18u) = Matrix3x3_zy(matrix3x3);
	MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x1Cu) = 0u;
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x20u) = Matrix3x3_xz(matrix3x3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x24u) = Matrix3x3_yz(matrix3x3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x28u) = Matrix3x3_zz(matrix3x3);
	MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x2Cu) = 0u;
	vector3 = position;
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x30u) = Vector3_x(vector3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x34u) = Vector3_y(vector3);
	MEMF(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x38u) = Vector3_z(vector3);
	MEM32(vcMultiSubObject_bone_matrices(vc_multi_sub_object_2) + matrix_offset + 0x3Cu) = 0x3F800000u;
	return matrix_offset;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C;
	float at_10[3];
	uint32_t at_1C;
	float at_20[3];
	uint32_t at_2C;
	float at_30;
	union { uint32_t u; float f; } at_34;
	float at_38;
	uint32_t at_3C;
	float at_40[3];
	uint8_t gap_4C[4];
	float at_50[3];
	uint8_t gap_5C[4];
	float at_60[3];
	uint8_t gap_6C[4];
	float at_70[2];
	uint32_t at_78;
} SceneObjectGetAttachedTransform_Locals;

/* Resolves the object from arg0, indexes the 0x80-byte attachment slot at arg1 in the object's parent
   (via the +0xBC handle), and writes the attachment's world transform matrices to the output pointers,
   multiplying matrices with MatrixMultiply4x4 when the slot has a matrix index. */
void SceneObjectGetAttachedTransform(uint32_t handle, uint32_t slot, uint32_t matrix, uint32_t position, uint32_t *p_eax, uint32_t *p_ecx)
{
	SceneObjectGetAttachedTransform_Locals *local = NULL;
	uint32_t attach_bone = 0, attach_node = 0, cached_handle = 0, frame = 0, main_object = 0, matrix3x3 = 0, matrix3x3_2 = 0, object_data = 0, slot_2 = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0, vector3 = 0, vector3_2 = 0, y_2 = 0, z = 0, z_3 = 0;
	uint32_t matrix_2 = 0;
	float xy = 0, xy_2 = 0, xz = 0, xz_2 = 0, y = 0, yx = 0, yx_2 = 0, yy = 0, yy_2 = 0, yz = 0, yz_2 = 0, z_2 = 0, zx = 0, zx_2 = 0, zy = 0, zy_2 = 0, zz = 0, zz_2 = 0;
	double x = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (SceneObjectGetAttachedTransform_Locals *)XBOX_PTR(frame);
	matrix_2 = matrix;
	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			object_data = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			object_data = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = object_data;
			vc_multi_sub_object = object_data;
		}
	}
	else
	{
		object_data = vcObjectCacheData;
		vc_multi_sub_object = object_data;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != cached_handle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			object_data = vc_multi_sub;
		}
	}
	slot_2 = slot;
	if (slot_2 != 0xFFFFFFFFu && (int32_t)slot_2 < (int32_t)MEM32(object_data + 8u))
	{
		attach_node = (slot_2 << 7) + object_data + 0x18u;
		attach_bone = MEM32(attach_node + 0x20u);
		local->at_0[0] = vcSceneObject_rotation(vc_multi_sub_object)[0];
		local->at_0[1] = vcSceneObject_rotation(vc_multi_sub_object)[3];
		local->at_0[2] = vcSceneObject_rotation(vc_multi_sub_object)[6];
		local->at_C = 0u;
		local->at_10[0] = vcSceneObject_rotation(vc_multi_sub_object)[1];
		local->at_10[1] = vcSceneObject_rotation(vc_multi_sub_object)[4];
		local->at_10[2] = vcSceneObject_rotation(vc_multi_sub_object)[7];
		local->at_1C = 0u;
		local->at_20[0] = vcSceneObject_rotation(vc_multi_sub_object)[2];
		local->at_20[1] = vcSceneObject_rotation(vc_multi_sub_object)[5];
		local->at_20[2] = vcSceneObject_rotation(vc_multi_sub_object)[8];
		local->at_2C = 0u;
		local->at_30 = Vector3_x(vcSceneObject_position_VA(vc_multi_sub_object));
		local->at_34.f = Vector3_y(vcSceneObject_position_VA(vc_multi_sub_object));
		local->at_38 = Vector3_z(vcSceneObject_position_VA(vc_multi_sub_object));
		local->at_3C = 0x3F800000u;
		if (attach_bone != 0xFFFFFFFFu)
		{
			MatrixMultiply4x4(frame + 0x40u, (attach_bone << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object), frame);
			MatrixMultiply4x4(frame, attach_node + 0x40u, frame + 0x40u);
			matrix3x3 = matrix_2;
			xy_2 = local->at_10[0];
			Matrix3x3_xx(matrix3x3) = (float)(double)local->at_0[0];
			xz = local->at_20[0];
			x = (double)local->at_30;
			Matrix3x3_xy(matrix3x3) = xy_2;
			yx_2 = local->at_0[1];
			Matrix3x3_xz(matrix3x3) = xz;
			yy = local->at_10[1];
			Matrix3x3_yx(matrix3x3) = yx_2;
			yz_2 = local->at_20[1];
			Matrix3x3_yy(matrix3x3) = yy;
			zx = local->at_0[2];
			Matrix3x3_yz(matrix3x3) = yz_2;
			zy_2 = local->at_10[2];
			Matrix3x3_zx(matrix3x3) = zx;
			zz = local->at_20[2];
			Matrix3x3_zy(matrix3x3) = zy_2;
			y_2 = local->at_34.u;
			Matrix3x3_zz(matrix3x3) = zz;
			vector3 = position;
			z_2 = local->at_38;
			Vector3_x(vector3) = (float)x;
			Vector3_y_BITS(vector3) = y_2;
			Vector3_z(vector3) = z_2;
			g_esp = g_esp + 0x80u;
			*p_eax = vector3;
			*p_ecx = y_2;
			return;
		}
		MatrixMultiply4x4(frame + 0x40u, attach_node + 0x40u, frame);
		matrix3x3 = matrix_2;
		xy = local->at_50[0];
		Matrix3x3_xx(matrix3x3) = (float)(double)local->at_40[0];
		xz_2 = local->at_60[0];
		x = (double)local->at_70[0];
		Matrix3x3_xy(matrix3x3) = xy;
		yx = local->at_40[1];
		Matrix3x3_xz(matrix3x3) = xz_2;
		yy_2 = local->at_50[1];
		Matrix3x3_yx(matrix3x3) = yx;
		yz = local->at_60[1];
		Matrix3x3_yy(matrix3x3) = yy_2;
		zx_2 = local->at_40[2];
		Matrix3x3_yz(matrix3x3) = yz;
		zy = local->at_50[2];
		Matrix3x3_zx(matrix3x3) = zx_2;
		zz_2 = local->at_60[2];
		Matrix3x3_zy(matrix3x3) = zy;
		y = local->at_70[1];
		Matrix3x3_zz(matrix3x3) = zz_2;
		vector3 = position;
		z_3 = local->at_78;
		Vector3_x(vector3) = (float)x;
		Vector3_y(vector3) = y;
		Vector3_z_BITS(vector3) = z_3;
		g_esp = g_esp + 0x80u;
		*p_eax = vector3;
		*p_ecx = z_3;
		return;
	}
	matrix3x3_2 = matrix;
	Matrix3x3_xx(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[0];
	Matrix3x3_xy(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[1];
	Matrix3x3_xz(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[2];
	Matrix3x3_yx(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[3];
	Matrix3x3_yy(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[4];
	Matrix3x3_yz(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[5];
	Matrix3x3_zx(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[6];
	Matrix3x3_zy(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[7];
	Matrix3x3_zz(matrix3x3_2) = vcSceneObject_rotation(vc_multi_sub_object)[8];
	vector3_2 = position;
	Vector3_x(vector3_2) = Vector3_x(vcSceneObject_position_VA(vc_multi_sub_object));
	Vector3_y(vector3_2) = Vector3_y(vcSceneObject_position_VA(vc_multi_sub_object));
	z = Vector3_z_BITS(vcSceneObject_position_VA(vc_multi_sub_object));
	Vector3_z_BITS(vector3_2) = z;
	g_esp = g_esp + 0x80u;
	*p_eax = z;
	*p_ecx = vector3_2;
}

/* Resolves the object from arg0 and returns a pointer to the 0x80-byte child slot at index arg1 in the
   object's parent (via the +0xBC handle), used by SceneObjectAttachChild and
   SceneObjectAttachToSceneObject to attach a child. */
uint32_t ObjectGetAttachPointBone(uint32_t handle, uint32_t slot)
{
	uint32_t attach_bone = 0, cached_handle = 0, main_object = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object == cached_handle)
	{
		attach_bone = MEM32((slot << 7) + vc_multi_sub_object + 0x38u);
		return attach_bone;
	}
	if (main_object != 0u && (main_object & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = main_object;
		vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
		vcObjectCacheData = vc_multi_sub;
		attach_bone = vcMultiSubNode_bone(vc_multi_sub + 0x18u + (slot << 7));
		return attach_bone;
	}
	vc_multi_sub_object = 0u;
	attach_bone = MEM32((slot << 7) + vc_multi_sub_object + 0x38u);
	return attach_bone;
}

/* Resolves arg0 through the vcObjectCacheHandle/vcObjectCacheData cache with vcClassByType, then copies
   the 24-byte entry at index arg1 from the array at offset 0x40 (stride 0x80, count at offset 8) of the
   object whose handle is the resolved object's +0xBC field into arg2 when arg1 is below that count. */
void ObjectGetAttachPointBox(uint32_t handle, uint32_t index, uint32_t entry)
{
	uint32_t attach_point = 0, cached_handle = 0, game_object_entry = 0, handle_2 = 0, main_object = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
	{
		vc_multi_sub_object = vcObjectCacheData;
		vc_multi_sub_object_2 = vc_multi_sub_object;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object_2);
	if (main_object == cached_handle)
	{
		vc_multi_sub = vc_multi_sub_object;
		attach_point = index;
		if ((int32_t)attach_point < (int32_t)MEM32(vc_multi_sub + 8u))
		{
			attach_point = attach_point << 7;
			handle_2 = MEM32(attach_point + vc_multi_sub + 0x40u);
			attach_point = attach_point + vc_multi_sub + 0x40u;
			game_object_entry = entry;
			GameObjectEntry_handle(game_object_entry) = handle_2;
			GameObjectEntry_state_machine(game_object_entry) = MEM32(attach_point + 4u);
			GameObjectEntry_update(game_object_entry) = MEM32(attach_point + 8u);
			MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(attach_point + 0xCu);
			GameObjectEntry_flags(game_object_entry) = MEM32(attach_point + 0x10u);
			MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(attach_point + 0x14u);
		}
		return;
	}
	if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
	{
		vc_multi_sub = 0u;
		attach_point = index;
		if ((int32_t)attach_point < (int32_t)MEM32(vc_multi_sub + 8u))
		{
			attach_point = attach_point << 7;
			handle_2 = MEM32(attach_point + vc_multi_sub + 0x40u);
			attach_point = attach_point + vc_multi_sub + 0x40u;
			game_object_entry = entry;
			GameObjectEntry_handle(game_object_entry) = handle_2;
			GameObjectEntry_state_machine(game_object_entry) = MEM32(attach_point + 4u);
			GameObjectEntry_update(game_object_entry) = MEM32(attach_point + 8u);
			MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(attach_point + 0xCu);
			GameObjectEntry_flags(game_object_entry) = MEM32(attach_point + 0x10u);
			MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(attach_point + 0x14u);
		}
		return;
	}
	vcObjectCacheHandle = main_object;
	vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
	vcObjectCacheData = vc_multi_sub;
	attach_point = index;
	if ((int32_t)attach_point < (int32_t)MEM32(vc_multi_sub + 8u))
	{
		attach_point = attach_point << 7;
		handle_2 = MEM32(attach_point + vc_multi_sub + 0x40u);
		attach_point = attach_point + vc_multi_sub + 0x40u;
		game_object_entry = entry;
		GameObjectEntry_handle(game_object_entry) = handle_2;
		GameObjectEntry_state_machine(game_object_entry) = MEM32(attach_point + 4u);
		GameObjectEntry_update(game_object_entry) = MEM32(attach_point + 8u);
		MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(attach_point + 0xCu);
		GameObjectEntry_flags(game_object_entry) = MEM32(attach_point + 0x10u);
		MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(attach_point + 0x14u);
	}
}

/* Resolves arg0 through vcClassByType and the vcObjectCacheHandle/vcObjectCacheData cache, then sets bit
   0x10 and clears bit 0x8 of the object's field 0xC0 and stores vcGameTime and arg1 in fields 0x474 and
   0x478. */
void ObjectFadeIn(uint32_t handle, uint32_t value)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object = vcObjectCacheData;
	vcMultiSubObject_object_flags(vc_multi_sub_object) = (vcMultiSubObject_object_flags(vc_multi_sub_object) & ~8u) | 0x10u;
	vcMultiSubObject_fade_start(vc_multi_sub_object) = vcGameTime;
	vcMultiSubObject_fade_time(vc_multi_sub_object) = value;
}

/* Resolves arg0 through vcClassByType and the vcObjectCacheHandle/vcObjectCacheData cache, clears bits
   0x8 and 0x10 of the object's field 0xC0, and returns the object. */
uint32_t ObjectStopFade(uint32_t handle)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object = vcObjectCacheData;
		vcMultiSubObject_object_flags(vc_multi_sub_object) &= ~0x18u;
		return vc_multi_sub_object;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xC0u) = MEM32(0xC0u) & ~0x18u;
		return 0u;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	vcMultiSubObject_object_flags(vc_multi_sub_object) &= ~0x18u;
	return vc_multi_sub_object;
}

/* Sets up a sampler of a transform track (a thiscall on the sampler record) for the track handle in eax
   and a time in frames: the whole-frame index and the part of a frame, and the addresses of the frame
   before and the frame after (wrapping to the first frame at the end); a track of 0 clears the record.
   MeshUpdateSkinning calls it. */
uint32_t TransformTrackSamplerInit(uint32_t vc_object_cache_handle, uint32_t sampler, uint32_t esi, uint32_t arg0)
{
	uint32_t esi_2 = 0, frame = 0, key_map = 0, next_frame = 0, track = 0, track_2 = 0, transform_track_sampler = 0, vc_object_cache_data = 0;
	uint32_t saved_esi = 0, saved_arg0 = 0;
	double f0 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	saved_arg0 = arg0;
	transform_track_sampler = sampler;
	if (vc_object_cache_handle == 0u)
	{
		x86_rep_stos32(transform_track_sampler, vc_object_cache_handle, 8u);
		g_esp = g_esp + 8u;
		return esi;
	}
	saved_esi = esi;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			track = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			track = vc_object_cache_data;
		}
	}
	else
		track = vcObjectCacheData;
	TransformTrackSampler_track(transform_track_sampler) = track;
	TransformTrackSampler_frame(transform_track_sampler) = x87_ftol(x87_float(arg0));
	TransformTrackSampler_key(transform_track_sampler) = MEM32(track + 0x1Cu);
	key_map = MEM32(track + 0x18u);
	MEMD(frame) = x87_float(arg0);
	TransformTrackSampler_key_map(transform_track_sampler) = key_map;
	x86_call(crt_floor, 0x0011F61Bu, 3, MEM32(frame), MEM32(frame + 4u), saved_esi);
	f0 = x87_pop();
	next_frame = TransformTrackSampler_frame(transform_track_sampler);
	TransformTrackSampler_fraction(transform_track_sampler) = (float)x87_round(x87_float(saved_arg0) - f0);
	if (next_frame != 0u)
	{
		track_2 = TransformTrackSampler_track(transform_track_sampler);
		TransformTrackSampler_key_before(transform_track_sampler) = (((next_frame - 1u) * vcMotion_keys_per_frame(track_2) + vcMotion_first_frame_key_count(track_2)) << 5) + vcMotion_keys(track_2);
	}
	else
		TransformTrackSampler_key_before(transform_track_sampler) = next_frame;
	track_2 = TransformTrackSampler_track(transform_track_sampler);
	esi_2 = saved_esi;
	next_frame++;
	if (vcMotion_frame_count(track_2) <= (int32_t)next_frame)
		next_frame = 0u;
	TransformTrackSampler_next_frame(transform_track_sampler) = next_frame;
	if (next_frame != 0u)
	{
		TransformTrackSampler_key_after(transform_track_sampler) = ((vcMotion_keys_per_frame(track_2) * (next_frame - 1u) + vcMotion_first_frame_key_count(track_2)) << 5) + vcMotion_keys(track_2);
		g_esp = g_esp + 8u;
		return esi_2;
	}
	TransformTrackSampler_key_after(transform_track_sampler) = next_frame;
	g_esp = g_esp + 8u;
	return esi_2;
}

/* Reads the two current 0x20-byte key entries of the track state at esi and, unless the fraction at
   esi+0x1C is ~0 or the key cursor is exhausted, interpolates them with QuaternionSlerp into the
   quaternion at edx and computes the position into arg0, otherwise copies the current key. */
void TransformTrackSample(uint32_t quaternion, uint32_t sampler, uint32_t position)
{
	uint32_t key_map = 0, next_key = 0, next_position = 0, no_blend = 0, position_2 = 0, transform_key = 0, vector3 = 0, vector3_2 = 0;
	uint32_t next_key_2 = 0, next_position_2 = 0, position_3 = 0;
	float fraction_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	position_3 = position;
	vector3 = position;
	no_blend = 0u;
	if ((double)TransformTrackSampler_fraction(sampler) <= 0.0001f)
		no_blend = 1u;
	key_map = TransformTrackSampler_key_map(sampler);
	if (MEM32(key_map) != 0xFFFFFFFFu)
	{
		if ((uint32_t)TransformTrackSampler_frame(sampler) == 0u)
			transform_key = TransformTrackSampler_key(sampler);
		else
		{
			transform_key = TransformTrackSampler_key_before(sampler);
			TransformTrackSampler_key_before(sampler) = transform_key + 0x20u;
		}
		if ((uint32_t)TransformTrackSampler_next_frame(sampler) == 0u)
			next_key = TransformTrackSampler_key(sampler);
		else
		{
			next_key = TransformTrackSampler_key_after(sampler);
			TransformTrackSampler_key_after(sampler) = next_key + 0x20u;
			vector3 = position;
		}
	}
	else
	{
		transform_key = TransformTrackSampler_key(sampler);
		next_key = next_key_2;
		no_blend = 1u;
	}
	TransformTrackSampler_key_map(sampler) = key_map + 4u;
	TransformTrackSampler_key(sampler) += 0x20u;
	if (no_blend == 0u)
	{
		QuaternionSlerp(quaternion, transform_key, next_key, TransformTrackSampler_fraction_BITS(sampler));
		fraction_2 = TransformTrackSampler_fraction(sampler);
		next_position_2 = next_key + 0x10u;
		position_2 = transform_key + 0x10u;
		next_position = next_position_2;
		vector3_2 = position_3;
		t1 = x87_round(FLOAT_AT(next_position + 8u) - (double)Vector3_z(position_2));
		t2 = x87_round(x87_round(FLOAT_AT(next_position) - (double)Vector3_x(position_2)) * fraction_2);
		t3 = x87_round(x87_round(FLOAT_AT(next_position + 4u) - (double)Vector3_y(position_2)) * fraction_2);
		t4 = x87_round(t1 * fraction_2);
		t5 = x87_round(t2 + (double)Vector3_x(position_2));
		t6 = x87_round(t3 + (double)Vector3_y(position_2));
		t7 = x87_round(t4 + (double)Vector3_z(position_2));
		Vector3_x(vector3_2) = (float)t5;
		Vector3_y(vector3_2) = (float)t6;
		Vector3_z(vector3_2) = (float)t7;
		return;
	}
	Quaternion_x(quaternion) = Quaternion_x(TransformKey_rotation_VA(transform_key));
	Quaternion_y(quaternion) = Quaternion_y(TransformKey_rotation_VA(transform_key));
	Quaternion_z(quaternion) = Quaternion_z(TransformKey_rotation_VA(transform_key));
	Quaternion_w(quaternion) = Quaternion_w(TransformKey_rotation_VA(transform_key));
	Vector3_x(vector3) = Vector3_x(TransformKey_position_VA(transform_key));
	Vector3_y(vector3) = Vector3_y(TransformKey_position_VA(transform_key));
	Vector3_z(vector3) = Vector3_z(TransformKey_position_VA(transform_key));
}

/* Samples the transform states eax and edx with TransformTrackSample and, when arg0 is non-zero and the
   weight is not 1.0, blends the two samples by the weight with QuaternionSlerp into edi, otherwise
   writes a single sample into edi. */
void TransformStateBlend(uint32_t sampler_b, uint32_t sampler_a, uint32_t rotation, uint32_t weight, uint32_t position)
{
	uint32_t frame = 0, from_position = 0, to_position = 0, transform_track_sampler = 0, transform_track_sampler_2 = 0, vector3 = 0, vector3_3 = 0;
	uint32_t position_3 = 0, weight_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	weight_2 = weight;
	position_3 = position;
	vector3 = position;
	transform_track_sampler = sampler_b;
	transform_track_sampler_2 = sampler_a;
	if (x87_float(weight) == 0.0f)
	{
		TransformTrackSample(rotation, transform_track_sampler_2, vector3);
		g_esp = g_esp + 0x38u;
		return;
	}
	if (x87_float(weight) != 1.0)
	{
		TransformTrackSample(frame + 0x28u, transform_track_sampler_2, frame);
		TransformTrackSample(frame + 0x18u, transform_track_sampler, frame + 0xCu);
		QuaternionSlerp(rotation, frame + 0x28u, frame + 0x18u, weight_2);
		from_position = frame;
		to_position = frame + 0xCu;
		vector3_3 = position_3;
		t1 = x87_round((double)Vector3_z(to_position) - (double)Vector3_z(from_position));
		t2 = x87_round(x87_round((double)Vector3_x(to_position) - (double)Vector3_x(from_position)) * x87_float(weight_2));
		t3 = x87_round(x87_round((double)Vector3_y(to_position) - (double)Vector3_y(from_position)) * x87_float(weight_2));
		t4 = x87_round(t1 * x87_float(weight_2));
		t5 = x87_round(t2 + (double)Vector3_x(from_position));
		t6 = x87_round(t3 + (double)Vector3_y(from_position));
		t7 = x87_round(t4 + (double)Vector3_z(from_position));
		Vector3_x(vector3_3) = (float)t5;
		Vector3_y(vector3_3) = (float)t6;
		Vector3_z(vector3_3) = (float)t7;
		g_esp = g_esp + 0x38u;
		return;
	}
	TransformTrackSample(rotation, transform_track_sampler, vector3);
	g_esp = g_esp + 0x38u;
}

/* Interpolates a quaternion with QuaternionSlerp and a translation with VectorLerp between two
   keyframes, or copies them when the blend factor is zero. */
uint32_t AnimationKeyframeInterpolate(uint32_t quaternion, uint32_t sampler, uint32_t position)
{
	uint32_t key_map = 0, no_blend = 0, sampled = 0, transform_key = 0, transform_key_2 = 0, vector3 = 0;
	uint32_t position_4 = 0;

	position_4 = position;
	key_map = TransformTrackSampler_key_map(sampler);
	no_blend = 0u;
	if (MEM32(key_map) == 0xFFFFFFFFu)
	{
		TransformTrackSampler_key(sampler) += 0x20u;
		TransformTrackSampler_key_map(sampler) = key_map + 4u;
		sampled = 0u;
		return sampled;
	}
	if ((double)TransformTrackSampler_fraction(sampler) < 0.0001f && (double)TransformTrackSampler_fraction(sampler) > -0.0001f)
		no_blend = 1u;
	if ((uint32_t)TransformTrackSampler_frame(sampler) == 0u)
		transform_key = TransformTrackSampler_key(sampler);
	else
	{
		transform_key = TransformTrackSampler_key_before(sampler);
		TransformTrackSampler_key_before(sampler) = transform_key + 0x20u;
	}
	if ((uint32_t)TransformTrackSampler_next_frame(sampler) == 0u)
		transform_key_2 = TransformTrackSampler_key(sampler);
	else
	{
		transform_key_2 = TransformTrackSampler_key_after(sampler);
		TransformTrackSampler_key_after(sampler) = transform_key_2 + 0x20u;
	}
	TransformTrackSampler_key_map(sampler) = key_map + 4u;
	TransformTrackSampler_key(sampler) += 0x20u;
	if (no_blend == 0u)
	{
		QuaternionSlerp(quaternion, transform_key, transform_key_2, TransformTrackSampler_fraction_BITS(sampler));
		VectorLerp(position_4, transform_key + 0x10u, transform_key_2 + 0x10u, TransformTrackSampler_fraction_BITS(sampler));
		sampled = 1u;
		return sampled;
	}
	Quaternion_x(quaternion) = Quaternion_x(TransformKey_rotation_VA(transform_key));
	Quaternion_y(quaternion) = Quaternion_y(TransformKey_rotation_VA(transform_key));
	Quaternion_z(quaternion) = Quaternion_z(TransformKey_rotation_VA(transform_key));
	Quaternion_w(quaternion) = Quaternion_w(TransformKey_rotation_VA(transform_key));
	vector3 = position;
	Vector3_x(vector3) = Vector3_x(TransformKey_position_VA(transform_key));
	Vector3_y(vector3) = Vector3_y(TransformKey_position_VA(transform_key));
	Vector3_z(vector3) = Vector3_z(TransformKey_position_VA(transform_key));
	sampled = 1u;
	return sampled;
}

typedef volatile struct
{
	uint8_t gap_0[552];
	uint32_t at_228;
	uint32_t motion_flags_ptr;    /* into MotionListEntry, at 0x38 */
	uint32_t at_230;
	uint32_t matrix_xx;
	uint32_t parent_element;
	uint32_t parent_element_2;
	uint32_t parent_element_3;
	uint32_t parent_element_4;
	uint32_t parent_element_5;
	uint32_t parent_element_6;
	uint32_t parent_element_7;
	uint32_t parent_element_8;
	union { uint32_t u; float f; } matrix_xx_2;
	uint32_t matrix_element;
	uint32_t matrix_element_2;
	uint32_t matrix_element_3;
	uint32_t matrix_element_4;
	uint32_t matrix_element_5;
	uint32_t matrix_element_6;
	uint32_t matrix_element_7;
	uint32_t matrix_element_8;
	uint32_t pitch;
	uint32_t bone_matrices;    /* Matrix4x4 * */
	uint32_t raw_count;
	uint32_t at_288;
	union { uint32_t u; float f; } matrix_xx_3;
	uint32_t matrix_xy;
	uint32_t matrix_xz;
	uint32_t matrix_yx;
	uint32_t matrix_yy;
	uint32_t matrix_yz;
	uint32_t matrix_zx;
	uint32_t matrix_zy;
	uint32_t matrix_zz;
	uint8_t gap_2B0[36];
	uint32_t parent_ptr;
	uint32_t matrix_cursor;
	uint32_t at_2DC;
	uint32_t matrix_element_9;
	uint32_t matrix_element_10;
	uint32_t quaternion_x;
	uint32_t quaternion_y;
	uint32_t quaternion_z;
	uint32_t quaternion_w;
	uint32_t heading;
	uint32_t at_2FC;
	uint32_t at_300;
	uint32_t quaternion_element;
	uint32_t quaternion_element_2;
	uint32_t quaternion_element_3;
	uint32_t position_x;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t position_x_2;
	uint32_t position_element;
	uint32_t position_element_2;
	uint32_t at_328[2];
	uint32_t motion_flags_ptr_2;    /* into MotionListEntry, at 0x38 */
	union { uint32_t u; float f; } at_334;
	uint32_t at_338[2];
	uint32_t sampler_offset;
	union { uint32_t u; float f; } pitch_2;
	union { uint32_t u; float f; } at_348;
	union { uint32_t u; float f; } heading_2;
	union { uint32_t u; float f; } at_350;
} MeshUpdateSkinning_Locals;

/* Iterates the object's bone array (0xF4 entries at offset 0x130) and per-vertex influence array (count
   at 0x290, pointer at 0x294), builds and blends bone transforms with TransformTrackSamplerInit,
   TransformTrackSample, TransformStateBlend, AnimationKeyframeInterpolate and QuaternionSlerp,
   interpolates the pose over time using vcGameTime against each entry's start/duration, transforms
   points with Matrix3x3Multiply, clamps them to the influence bounds, and writes the resulting skin
   matrices into the output buffer at 0xD0, setting flag 4 at offset 0xC0. */
void MeshUpdateSkinning(uint32_t model)
{
	MeshUpdateSkinning_Locals *local = NULL;
	bool L_11FD1D = false;
	uint8_t aim_flags = 0, motion_flags = 0;
	uint32_t aim_flags_2 = 0, aim_node = 0, aim_node_2 = 0, aim_node_count = 0, blend_count = 0, blend_position = 0, blended_position = 0, bone_matrix = 0, bone_position = 0, elapsed_ms = 0, first_weighted = 0, first_weighted_2 = 0, frame = 0, group_last = 0, heading = 0, i = 0, ignored = 0, ignored_2 = 0, last_motion = 0, local_direction = 0, main_object = 0, matrix_cursor = 0, matrix_element = 0, matrix_element_2 = 0, matrix_element_3 = 0, matrix_out = 0, motion_count = 0, motion_count_2 = 0, motion_flags_ptr = 0, motion_flags_ptr_2 = 0, motion_flags_ptr_3 = 0, motion_handle = 0, next_bone = 0, next_motion = 0, object_position = 0, parent = 0, parent_element = 0, parent_element_2 = 0, parent_ptr = 0, parent_ptr_2 = 0, parent_rotation = 0, pitch = 0, position = 0, position_element = 0, position_element_2 = 0, position_element_3 = 0, quaternion = 0, quaternion_element = 0, quaternion_element_2 = 0, quaternion_element_3 = 0, raw_count = 0, raw_count_2 = 0, raw_entries = 0, sampled = 0, sampler_offset = 0, sampler_offset_2 = 0, sampler_offset_3 = 0, target = 0, to_target = 0, to_target_2 = 0, to_target_3 = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, weight_ptr = 0, weight_ptr_2 = 0, world_position = 0, world_position_2 = 0;
	uint32_t position_4 = 0, model_2 = 0;
	uint32_t t8 = 0, t20 = 0;
	float xx = 0;
	double f0 = 0, f1 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0;

	g_esp = g_esp - 0x358u;
	frame = g_esp;
	local = (MeshUpdateSkinning_Locals *)XBOX_PTR(frame);
	model_2 = model;
	vc_multi_sub_object = model;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != vcObjectCacheHandle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			vc_multi_sub = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
		}
	}
	else
		vc_multi_sub = vcObjectCacheData;
	raw_entries = vcMultiSub_raw_entries(vc_multi_sub);
	local->raw_count = vcMultiSub_raw_count(vc_multi_sub);
	local->bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object);
	local->heading = raw_entries;
	aim_node_count = vcMultiSubObject_aim_node_count(vc_multi_sub_object);
	local->at_328[1] = vc_multi_sub_object + 0x294u;
	local->at_288 = aim_node_count;
	if ((int32_t)motion_count < 1)
	{
		g_esp = g_esp + 0x358u;
		return;
	}
	sampler_offset_2 = 0u;
	local->at_328[0] = 0u;
	if ((int32_t)motion_count > 0)
	{
		motion_flags_ptr_3 = vc_multi_sub_object + 0x130u;
		do
		{
			motion_handle = MEM32(motion_flags_ptr_3 - 0x38u);
			if (motion_handle != 0u)
			{
				motion_flags_ptr_3 = TransformTrackSamplerInit(motion_handle, frame + 0xC0u + sampler_offset_2, motion_flags_ptr_3, MEM32(motion_flags_ptr_3 - 0x30u));
				if ((MEM8(motion_flags_ptr_3) & 4u) != 0u)
					motion_flags_ptr_3 = TransformTrackSamplerInit(MEM32(motion_flags_ptr_3 - 0x34u), frame + sampler_offset_2, motion_flags_ptr_3, MEM32(motion_flags_ptr_3 - 0x2Cu));
			}
			motion_count_2 = vcMultiSubObject_motion_count(vc_multi_sub_object);
			motion_flags_ptr_3 += 0x44u;
			sampler_offset_2 += 0x20u;
			next_motion = local->at_328[0] + 1u;
			local->at_328[0] = next_motion;
		} while ((int32_t)next_motion < (int32_t)motion_count_2);
	}
	i = 0u;
	last_motion = vcMultiSubObject_motion_count(vc_multi_sub_object) - 1u;
	if ((int32_t)last_motion > 0)
	{
		weight_ptr_2 = vc_multi_sub_object + 0x134u;
		for (;;)
		{
			if (x87_round(FLOAT_AT(weight_ptr_2 + 4u) * FLOAT_AT(weight_ptr_2)) != 1.0 || (MEM8(weight_ptr_2 - 4u) & 1u) == 0u)
			{
				weight_ptr_2 += 0x44u;
				i++;
				if ((int32_t)(vcMultiSubObject_motion_count(vc_multi_sub_object) - 1u) <= (int32_t)i)
					break;
				continue;
			}
			last_motion = i;
			break;
		}
	}
	first_weighted_2 = 0u;
	first_weighted = 0u;
	if ((int32_t)last_motion < 4)
	{
		if ((int32_t)first_weighted < (int32_t)last_motion)
		{
			weight_ptr = first_weighted * 0x44u + vc_multi_sub_object + 0x134u;
			do
			{
				first_weighted_2 = first_weighted;
				if (x87_round(FLOAT_AT(weight_ptr + 4u) * FLOAT_AT(weight_ptr)) > 0.0f)
					break;
				weight_ptr += 0x44u;
				first_weighted++;
			} while ((int32_t)first_weighted < (int32_t)last_motion);
		}
	}
	else
	{
		group_last = 3u;
		weight_ptr = model_2 + 0x134u;
		for (;;)
		{
			first_weighted_2 = first_weighted;
			if (!(x87_round(FLOAT_AT(weight_ptr + 4u) * FLOAT_AT(weight_ptr)) > 0.0f))
			{
				first_weighted_2 = group_last - 2u;
				if (!(x87_round(FLOAT_AT(weight_ptr + 0x48u) * FLOAT_AT(weight_ptr + 0x44u)) > 0.0f))
				{
					first_weighted_2 = group_last - 1u;
					if (!(x87_round(FLOAT_AT(weight_ptr + 0x8Cu) * FLOAT_AT(weight_ptr + 0x88u)) > 0.0f))
					{
						first_weighted_2 = group_last;
						if (!(x87_round(FLOAT_AT(weight_ptr + 0xD0u) * FLOAT_AT(weight_ptr + 0xCCu)) > 0.0f))
						{
							first_weighted += 4u;
							weight_ptr += 0x110u;
							group_last += 4u;
							if ((int32_t)group_last < (int32_t)last_motion)
								continue;
							vc_multi_sub_object = model_2;
							if ((int32_t)last_motion <= (int32_t)first_weighted)
								break;
							weight_ptr = first_weighted * 0x44u + vc_multi_sub_object + 0x134u;
							do
							{
								first_weighted_2 = first_weighted;
								if (x87_round(FLOAT_AT(weight_ptr + 4u) * FLOAT_AT(weight_ptr)) > 0.0f)
									break;
								weight_ptr += 0x44u;
								first_weighted++;
							} while ((int32_t)first_weighted < (int32_t)last_motion);
							break;
						}
					}
				}
			}
			vc_multi_sub_object = model_2;
			break;
		}
	}
	i = last_motion;
	if ((int32_t)last_motion < (int32_t)first_weighted_2)
	{
		g_esp = g_esp + 0x358u;
		return;
	}
	motion_flags_ptr_2 = last_motion * 0x44u + vc_multi_sub_object + 0x130u;
	local->motion_flags_ptr = motion_flags_ptr_2;
	while ((MEM8(motion_flags_ptr_2) & 1u) == 0u)
	{
		motion_flags_ptr_2 -= 0x44u;
		i--;
		if ((int32_t)i < (int32_t)first_weighted_2)
		{
			g_esp = g_esp + 0x358u;
			return;
		}
	}
	raw_count = local->raw_count;
	local->at_328[0] = 0u;
	if ((int32_t)raw_count <= 0)
	{
		vcMultiSubObject_object_flags(model_2) |= 4u;
		g_esp = g_esp + 0x358u;
		return;
	}
	matrix_cursor = local->bone_matrices + 8u;
	parent_ptr = local->heading + 0x3Cu;
	local->at_230 = last_motion << 5;
	local->at_228 = last_motion - first_weighted_2 + 1u;
	local->matrix_cursor = matrix_cursor;
	local->parent_ptr = parent_ptr;
	do
	{
		motion_flags_ptr = local->motion_flags_ptr;
		sampler_offset = local->at_230;
		blend_count = local->at_228;
		local->at_334.u = 1u;
		local->motion_flags_ptr_2 = motion_flags_ptr;
		local->sampler_offset = sampler_offset;
		local->at_2FC = blend_count;
		do
		{
			if (local->at_334.u == 0u)
			{
				f0 = x87_round(FLOAT_AT(motion_flags_ptr + 8u) * FLOAT_AT(motion_flags_ptr + 4u));
				local->at_348.f = (float)f0;
				if (f0 != 0.0f)
				{
					motion_flags = (uint8_t)MEM32(motion_flags_ptr);
					if ((motion_flags & 2u) == 0u)
					{
						position_4 = frame + 0x310u;
						if ((motion_flags & 4u) == 0u)
							TransformTrackSample(frame + 0x2E8u, frame + 0xC0u + local->sampler_offset, position_4);
						else
						{
							sampler_offset_3 = local->sampler_offset;
							TransformStateBlend(frame + sampler_offset_3, frame + 0xC0u + sampler_offset_3, frame + 0x2E8u, MEM32(local->motion_flags_ptr_2 - 0x20u), position_4);
						}
						L_11FD1D = true;
					}
					else
					{
						sampled = AnimationKeyframeInterpolate(frame + 0x2E8u, frame + 0xC0u + local->sampler_offset, frame + 0x310u);
						L_11FD1D = sampled != 0u;
					}
					if (L_11FD1D)
					{
						if (x87_float(local->at_348.u) != 1.0)
						{
							QuaternionSlerp(frame + 0x300u, frame + 0x300u, frame + 0x2E8u, local->at_348.u);
							local->at_338[0] = frame + 0x310u;
							local->at_350.u = frame + 0x31Cu;
							local->at_338[1] = frame + 0x31Cu;
							position = local->at_350.u;
							blend_position = local->at_338[0];
							blended_position = local->at_338[1];
							t1 = x87_round((double)Vector3_z(blend_position) - (double)Vector3_z(position));
							t2 = x87_round(x87_round((double)Vector3_x(blend_position) - (double)Vector3_x(position)) * x87_float(local->at_348.u));
							t3 = x87_round(x87_round((double)Vector3_y(blend_position) - (double)Vector3_y(position)) * x87_float(local->at_348.u));
							t4 = x87_round(t1 * x87_float(local->at_348.u));
							t5 = x87_round(t2 + (double)Vector3_x(position));
							t6 = x87_round(t3 + (double)Vector3_y(position));
							t7 = x87_round(t4 + (double)Vector3_z(position));
							Vector3_x(blended_position) = (float)t5;
							Vector3_y(blended_position) = (float)t6;
							Vector3_z(blended_position) = (float)t7;
							matrix_cursor = local->matrix_cursor;
						}
						else
						{
							quaternion_element = local->quaternion_y;
							quaternion_element_3 = local->quaternion_z;
							local->at_300 = local->quaternion_x;
							quaternion_element_2 = local->quaternion_w;
							local->quaternion_element = quaternion_element;
							position_element = local->position_x;
							local->quaternion_element_2 = quaternion_element_3;
							position_element_3 = local->position_y;
							local->quaternion_element_3 = quaternion_element_2;
							position_element_2 = local->position_z;
							local->position_x_2 = position_element;
							local->position_element = position_element_3;
							local->position_element_2 = position_element_2;
						}
						motion_flags_ptr = local->motion_flags_ptr_2;
					}
				}
			}
			else
			{
				motion_flags = (uint8_t)MEM32(motion_flags_ptr);
				if ((motion_flags & 2u) == 0u)
				{
					position_4 = frame + 0x31Cu;
					if ((motion_flags & 4u) == 0u)
					{
						TransformTrackSample(frame + 0x300u, frame + 0xC0u + local->sampler_offset, position_4);
						local->at_334.u = 0u;
						motion_flags_ptr = local->motion_flags_ptr_2;
					}
					else
					{
						sampler_offset_3 = local->sampler_offset;
						TransformStateBlend(frame + sampler_offset_3, frame + 0xC0u + sampler_offset_3, frame + 0x300u, MEM32(local->motion_flags_ptr_2 - 0x20u), position_4);
						local->at_334.u = 0u;
						motion_flags_ptr = local->motion_flags_ptr_2;
					}
				}
				else
				{
					sampled = AnimationKeyframeInterpolate(frame + 0x300u, frame + 0xC0u + local->sampler_offset, frame + 0x31Cu);
					if (sampled != 0u)
						local->at_334.u = 0u;
				}
			}
			sampler_offset_3 = local->sampler_offset - 0x20u;
			t8 = local->at_2FC;
			motion_flags_ptr -= 0x44u;
			local->motion_flags_ptr_2 = motion_flags_ptr;
			local->sampler_offset = sampler_offset_3;
			local->at_2FC = t8 - 1u;
		} while (t8 != 1u);
		parent = MEM32(local->parent_ptr);
		quaternion = frame + 0x300u;
		if (parent != 0xFFFFFFFFu)
		{
			parent = (parent << 6) + local->bone_matrices;
			QuaternionToMatrix(frame + 0x1C4u, quaternion, frame + 0x31Cu);
			bone_matrix = matrix_cursor - 8u;
			MatrixMultiply4x4(bone_matrix, frame + 0x1C4u, parent);
		}
		else
		{
			bone_matrix = matrix_cursor - 8u;
			QuaternionToMatrix(bone_matrix, quaternion, frame + 0x31Cu);
			parent = 0u;
		}
		aim_node = local->at_328[1];
		if (aim_node != 0u && (uint32_t)AimNode_bone(aim_node) == local->at_328[0])
		{
			aim_flags = (uint8_t)AimNode_flags(aim_node);
			if ((aim_flags & 9u) != 0u)
			{
				xx = Matrix4x4_xx(bone_matrix);
				local->at_338[1] = model_2;
				matrix_element_3 = MEM32(matrix_cursor + 8u);
				local->matrix_xx_2.f = xx;
				matrix_element_2 = MEM32(matrix_cursor + 0x18u);
				local->matrix_element = matrix_element_3;
				matrix_element_3 = MEM32(matrix_cursor - 4u);
				local->matrix_element_2 = matrix_element_2;
				matrix_element_2 = MEM32(matrix_cursor + 0xCu);
				local->matrix_element_3 = matrix_element_3;
				matrix_element_3 = MEM32(matrix_cursor + 0x1Cu);
				local->matrix_element_4 = matrix_element_2;
				matrix_element_2 = MEM32(matrix_cursor);
				local->matrix_element_5 = matrix_element_3;
				matrix_element_3 = MEM32(matrix_cursor + 0x10u);
				local->matrix_element_6 = matrix_element_2;
				matrix_element_2 = MEM32(matrix_cursor + 0x20u);
				local->matrix_element_7 = matrix_element_3;
				matrix_element_3 = MEM32(matrix_cursor + 0x28u);
				local->matrix_element_8 = matrix_element_2;
				matrix_element_2 = MEM32(matrix_cursor + 0x2Cu);
				local->at_2DC = matrix_element_3;
				matrix_element_3 = MEM32(matrix_cursor + 0x30u);
				local->matrix_element_9 = matrix_element_2;
				parent_element = MEM32(parent);
				local->matrix_element_10 = matrix_element_3;
				parent_element_2 = MEM32(parent + 0x10u);
				local->matrix_xx = parent_element;
				parent_element = MEM32(parent + 0x20u);
				local->parent_element = parent_element_2;
				parent_element_2 = MEM32(parent + 4u);
				local->parent_element_2 = parent_element;
				parent_element = MEM32(parent + 0x14u);
				local->parent_element_3 = parent_element_2;
				parent_element_2 = MEM32(parent + 0x24u);
				local->parent_element_4 = parent_element;
				parent_element = MEM32(parent + 8u);
				local->parent_element_5 = parent_element_2;
				parent_element_2 = MEM32(parent + 0x18u);
				local->parent_element_6 = parent_element;
				parent_element = MEM32(parent + 0x28u);
				local->parent_element_7 = parent_element_2;
				local->parent_element_8 = parent_element;
				if ((aim_flags & 6u) != 0u)
				{
					MatrixGetHeadingPitch(frame + 0x234u, frame + 0x2F8u, frame + 0x27Cu);
					aim_flags = (uint8_t)MEM32(local->at_328[1] + 4u);
					if ((aim_flags & 2u) != 0u)
						local->heading = 0u;
					if ((aim_flags & 4u) != 0u)
						local->pitch = 0u;
					MatrixSetHeadingPitch(frame + 0x234u, local->heading, local->pitch, &ignored, &ignored_2);
				}
				Matrix3x3Multiply(frame + 0x204u, model_2, frame + 0x234u);
				local->at_350.u = model_2 + 0x24u;
				local->at_338[0] = frame + 0x2DCu;
				local->at_2FC = frame + 0x2B0u;
				world_position = local->at_2FC;
				vc_multi_sub_object_2 = local->at_338[1];
				bone_position = local->at_338[0];
				object_position = local->at_350.u;
				y = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[3] * (double)Vector3_x(bone_position)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[4] * (double)Vector3_y(bone_position)) + x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[5] * (double)Vector3_z(bone_position)))) + (double)Vector3_y(object_position));
				t9 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[6] * (double)Vector3_x(bone_position)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[7] * (double)Vector3_y(bone_position)) + x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[8] * (double)Vector3_z(bone_position)))) + (double)Vector3_z(object_position));
				Vector3_x(world_position) = (float)x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[0] * (double)Vector3_x(bone_position)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[1] * (double)Vector3_y(bone_position)) + x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[2] * (double)Vector3_z(bone_position)))) + (double)Vector3_x(object_position));
				Vector3_y(world_position) = (float)y;
				Vector3_z(world_position) = (float)t9;
				aim_node_2 = local->at_328[1];
				local->at_338[0] = frame + 0x2B0u;
				local->at_338[1] = aim_node_2 + 8u;
				local->at_350.u = frame + 0x2C8u;
				target = local->at_338[1];
				world_position_2 = local->at_338[0];
				to_target = local->at_350.u;
				y = x87_round(FLOAT_AT(target + 4u) - (double)Vector3_y(world_position_2));
				t10 = x87_round(FLOAT_AT(target + 8u) - (double)Vector3_z(world_position_2));
				Vector3_x(to_target) = (float)x87_round(FLOAT_AT(target) - (double)Vector3_x(world_position_2));
				Vector3_y(to_target) = (float)y;
				Vector3_z(to_target) = (float)t10;
				local->at_350.u = frame + 0x2C8u;
				to_target_2 = local->at_350.u;
				t11 = x87_round((double)Vector3_z(to_target_2) * (double)Vector3_z(to_target_2));
				f0 = x87_round(t11 + x87_round(x87_round((double)Vector3_y(to_target_2) * (double)Vector3_y(to_target_2)) + x87_round((double)Vector3_x(to_target_2) * (double)Vector3_x(to_target_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t12 = x87_round((double)Vector3_z(to_target_2) * f3);
					t13 = x87_round((double)Vector3_y(to_target_2) * f1);
					t14 = x87_round(f3 * (double)Vector3_x(to_target_2));
					Vector3_z(to_target_2) = (float)t12;
					Vector3_y(to_target_2) = (float)t13;
					Vector3_x(to_target_2) = (float)t14;
					local->at_348.f = (float)f0;
				}
				else
					local->at_348.f = (float)f0;
				local->at_350.u = frame + 0x2C8u;
				local->at_338[0] = frame + 0x204u;
				local->at_338[1] = frame + 0x2BCu;
				local_direction = local->at_338[1];
				parent_rotation = local->at_338[0];
				to_target_3 = local->at_350.u;
				t15 = x87_round((double)Matrix3x3_zx(parent_rotation) * (double)Vector3_z(to_target_3));
				t16 = x87_round((double)Matrix3x3_zy(parent_rotation) * (double)Vector3_z(to_target_3));
				y = x87_round(t16 + x87_round(x87_round((double)Matrix3x3_yy(parent_rotation) * (double)Vector3_y(to_target_3)) + x87_round((double)Matrix3x3_xy(parent_rotation) * (double)Vector3_x(to_target_3))));
				t17 = x87_round((double)Matrix3x3_zz(parent_rotation) * (double)Vector3_z(to_target_3));
				t18 = x87_round(t17 + x87_round(x87_round((double)Matrix3x3_yz(parent_rotation) * (double)Vector3_y(to_target_3)) + x87_round((double)Matrix3x3_xz(parent_rotation) * (double)Vector3_x(to_target_3))));
				Vector3_x(local_direction) = (float)x87_round(t15 + x87_round(x87_round((double)Matrix3x3_yx(parent_rotation) * (double)Vector3_y(to_target_3)) + x87_round((double)Matrix3x3_xx(parent_rotation) * (double)Vector3_x(to_target_3))));
				Vector3_y(local_direction) = (float)y;
				Vector3_z(local_direction) = (float)t18;
				MatrixGetPitchHeading(frame + 0x2BCu, frame + 0x34Cu, frame + 0x344u);
				local->at_348.f = (float)x87_round(x87_float(local->heading_2.u) - (double)AimNode_heading(aim_node_2));
				local->at_334.f = (float)x87_round(x87_float(local->pitch_2.u) - (double)AimNode_pitch(aim_node_2));
				f0 = x87_round((double)AimNode_heading_rate(aim_node_2) * -0.033f);
				if (!(x87_float(local->at_348.u) < f0))
				{
					f0 = x87_round((double)AimNode_heading_rate(aim_node_2) * 0.033f);
					if (!(x87_float(local->at_348.u) > f0))
						f0 = x87_float(local->at_348.u);
				}
				local->heading_2.f = (float)x87_round(f0 + (double)AimNode_heading(aim_node_2));
				f0 = x87_round((double)AimNode_pitch_rate(aim_node_2) * -0.033f);
				if (!(x87_float(local->at_334.u) < f0))
				{
					f0 = x87_round((double)AimNode_pitch_rate(aim_node_2) * 0.033f);
					if (!(x87_float(local->at_334.u) > f0))
						f0 = x87_float(local->at_334.u);
				}
				local->pitch_2.f = (float)x87_round(f0 + (double)AimNode_pitch(aim_node_2));
				if (!(x87_float(local->heading_2.u) < (double)AimNode_heading_min(aim_node_2)))
				{
					if (x87_float(local->heading_2.u) > (double)AimNode_heading_max(aim_node_2))
						local->heading_2.f = AimNode_heading_max(aim_node_2);
				}
				else
					local->heading_2.f = AimNode_heading_min(aim_node_2);
				f0 = x87_float(local->pitch_2.u);
				t19 = (double)AimNode_pitch_min(aim_node_2);
				AimNode_heading(aim_node_2) = local->heading_2.f;
				if (!(f0 < t19))
				{
					if (x87_float(local->pitch_2.u) > (double)AimNode_pitch_max(aim_node_2))
						local->pitch_2.f = AimNode_pitch_max(aim_node_2);
				}
				else
					local->pitch_2.f = AimNode_pitch_min(aim_node_2);
				pitch = local->pitch_2.u;
				heading = local->heading_2.u;
				AimNode_pitch_BITS(aim_node_2) = pitch;
				MatrixSetHeadingPitch(frame + 0x180u, heading, pitch, &ignored, &ignored_2);
				Matrix3x3Multiply(frame + 0x28Cu, frame + 0x234u, frame + 0x180u);
				aim_flags_2 = AimNode_flags(aim_node_2);
				if ((aim_flags_2 & 8u) != 0u)
				{
					elapsed_ms = vcGameTime - AimNode_stop_time(aim_node_2);
					local->at_350.u = elapsed_ms;
					f0 = (double)(int32_t)local->at_350.u;
					if ((int32_t)elapsed_ms < 0)
						f0 = x87_round(f0 + 4.2949673e+09f);
					f1 = (double)(int32_t)AimNode_blend_time(aim_node_2);
					if ((int32_t)AimNode_blend_time(aim_node_2) < 0)
						f1 = x87_round(f1 + 4.2949673e+09f);
					f0 = x87_round(f0 / f1);
					local->at_350.f = (float)f0;
					if (!(f0 < 1.0) || (aim_flags_2 & 0x10u) != 0u)
					{
						matrix_element = local->matrix_element;
						local->matrix_xx_3.u = local->matrix_xx_2.u;
						matrix_element_2 = local->matrix_element_2;
						local->matrix_xy = matrix_element;
						matrix_element = local->matrix_element_3;
						local->matrix_xz = matrix_element_2;
						matrix_element_2 = local->matrix_element_4;
						local->matrix_yx = matrix_element;
						matrix_element = local->matrix_element_5;
						local->matrix_yy = matrix_element_2;
						matrix_element_2 = local->matrix_element_6;
						local->matrix_yz = matrix_element;
						matrix_element = local->matrix_element_7;
						local->matrix_zx = matrix_element_2;
						matrix_element_2 = local->matrix_element_8;
						local->matrix_zy = matrix_element;
						local->matrix_zz = matrix_element_2;
						AimNode_flags(aim_node_2) = aim_flags_2 & ~0x18u;
					}
					else
					{
						MatrixToQuaternion(frame + 0x1A4u, frame + 0x28Cu);
						MatrixToQuaternion(frame + 0x1B4u, frame + 0x258u);
						QuaternionSlerp(frame + 0x2E8u, frame + 0x1A4u, frame + 0x1B4u, local->at_350.u);
						QuaternionToMatrix3x3(frame + 0x28Cu, frame + 0x2E8u);
					}
				}
				matrix_element_2 = local->matrix_zx;
				matrix_element_3 = local->matrix_yx;
				Matrix4x4_xx(bone_matrix) = local->matrix_xx_3.f;
				matrix_out = local->matrix_cursor;
				MEM32(matrix_out) = matrix_element_2;
				MEM32(matrix_out + 8u) = local->matrix_xy;
				MEM32(matrix_out + 0xCu) = local->matrix_yy;
				MEM32(matrix_out + 0x10u) = local->matrix_zy;
				matrix_element_2 = local->matrix_xz;
				MEM32(matrix_out - 4u) = matrix_element_3;
				MEM32(matrix_out + 0x18u) = matrix_element_2;
				matrix_element_2 = local->matrix_yz;
				MEM32(matrix_out + 4u) = 0u;
				MEM32(matrix_out + 0x14u) = 0u;
				MEM32(matrix_out + 0x24u) = 0u;
				position_element_3 = local->at_2DC;
				MEM32(matrix_out + 0x1Cu) = matrix_element_2;
				matrix_element_2 = local->matrix_zz;
				MEM32(matrix_out + 0x28u) = position_element_3;
				position_element_3 = local->matrix_element_10;
				MEM32(matrix_out + 0x20u) = matrix_element_2;
				position_element_2 = local->matrix_element_9;
				MEM32(matrix_out + 0x30u) = position_element_3;
				aim_node = local->at_328[1];
				MEM32(matrix_out + 0x2Cu) = position_element_2;
				MEM32(matrix_out + 0x34u) = 0x3F800000u;
				matrix_cursor = matrix_out;
			}
			t20 = local->at_288;
			local->at_288 = t20 - 1u;
			if (t20 == 1u)
				local->at_328[1] = 0u;
			else
				local->at_328[1] = aim_node + 0x3Cu;
		}
		raw_count_2 = local->raw_count;
		parent_ptr_2 = local->parent_ptr + 0x80u;
		matrix_cursor += 0x40u;
		next_bone = local->at_328[0] + 1u;
		local->at_328[0] = next_bone;
		local->parent_ptr = parent_ptr_2;
		local->matrix_cursor = matrix_cursor;
	} while ((int32_t)next_bone < (int32_t)raw_count_2);
	vcMultiSubObject_object_flags(model_2) |= 4u;
	g_esp = g_esp + 0x358u;
}

/* For each source entry of the object at +0xBC, copies or builds a 0x40 matrix into the object's matrix
   array using Matrix4x4Copy or MatrixMultiply4x4, then sets flag 4. */
void MultiSubObjectRebuildMatrices(uint32_t handle)
{
	uint32_t bone_count = 0, bone_matrices = 0, bone_records = 0, bones_left = 0, cached_handle = 0, matrix_out = 0, object_data = 0, object_data_2 = 0, parent_bone = 0, rest_matrix = 0, vc_class = 0, vc_multi_sub_object_handle = 0, vc_object_cache_handle = 0;
	uint32_t object_data_3 = 0;
	uint32_t t1 = 0;

	vc_multi_sub_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			object_data = vcObjectCacheData;
			object_data_3 = 0u;
		}
		else
		{
			cached_handle = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			object_data = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = object_data;
			object_data_3 = object_data;
		}
		object_data_2 = object_data_3;
	}
	else
	{
		object_data = vcObjectCacheData;
		object_data_2 = object_data;
		object_data_3 = object_data_2;
	}
	vc_object_cache_handle = MEM32(object_data_2 + 0xBCu);
	if (vc_object_cache_handle != cached_handle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			object_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = object_data;
		}
	}
	bone_records = MEM32(object_data + 0x14u);
	bone_count = MEM32(object_data);
	bone_matrices = MEM32(object_data_2 + 0xD0u);
	matrix_out = bone_matrices;
	if ((int32_t)bone_count <= 0)
	{
		MEM32(object_data_2 + 0xC0u) = MEM32(object_data_2 + 0xC0u) | 4u;
		return;
	}
	rest_matrix = bone_records + 0x40u;
	bones_left = bone_count;
	do
	{
		parent_bone = MEM32(rest_matrix - 4u);
		if (parent_bone != 0xFFFFFFFFu)
			MatrixMultiply4x4(matrix_out, rest_matrix, (parent_bone << 6) + bone_matrices);
		else
			Matrix4x4Copy(matrix_out, rest_matrix);
		rest_matrix += 0x80u;
		matrix_out += 0x40u;
		t1 = bones_left;
		bones_left = t1 - 1u;
	} while (t1 != 1u);
	MEM32(object_data_3 + 0xC0u) = MEM32(object_data_3 + 0xC0u) | 4u;
}

/* Resolves the object handle, finds the first motion slot whose priority at +0x128 is at or below arg1,
   calls MotionListInsertAt, clears the 0x44-byte entry and sets its start time (+0x20) to vcGameTime,
   its priority (+0x30) to arg1 and 1.0f at +0x1C and +0x40, returning the entry. */
uint32_t MotionListCreateEntry(uint32_t handle, uint32_t priority)
{
	uint32_t entry_ptr = 0, i = 0, motion_count = 0, priority_2 = 0, priority_ptr = 0, result = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	priority_2 = priority;
	i = 0u;
	if ((int32_t)motion_count > 0)
	{
		priority_ptr = vc_multi_sub_object_2 + 0x128u;
		do
		{
			if (MEM32(priority_ptr) <= priority_2)
				break;
			priority_ptr += 0x44u;
			i++;
		} while ((int32_t)i < (int32_t)motion_count);
		if (i == 6u)
			i = 5u;
	}
	MotionListInsertAt(i, vc_multi_sub_object_2);
	entry_ptr = i * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	x86_rep_stos32(entry_ptr, 0u, 0x11u);
	MotionListEntry_start_time(entry_ptr) = vcGameTime;
	MotionListEntry_priority(entry_ptr) = priority_2;
	MotionListEntry_speed(entry_ptr) = 1.0;
	MotionListEntry_strength(entry_ptr) = 1.0;
	result = entry_ptr;
	return result;
}

/* Resolves the object handle and zeroes its motion count (+0xF4) and the priority of its first motion
   entry (+0x128), stamping vcGameTime into +0xF0. */
void MotionListResetState(uint32_t handle)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object = vcObjectCacheData;
	vcMultiSubObject_motion_count(vc_multi_sub_object) = 0;
	vcMultiSubObject_motion_time(vc_multi_sub_object) = vcGameTime;
	MotionListEntry_priority(vcMultiSubObject_motions(vc_multi_sub_object, 0)) = 0u;
}

/* Resolves arg0 as a game object through vcClassByType and the vcObjectCache, scans its motion list
   (count at +0xF4, entries at +0x128 stride 0x44) for the first entry whose priority field is not above
   arg5, calls MotionListInsertAt, then fills the new entry with the motion handle arg1, arg2, vcGameTime
   as start time, 1.0 speed, arg5 as priority and arg4|8 as flags. */
uint32_t ObjectMotionStart(uint32_t handle, uint32_t motion_handle, uint32_t arg2, uint32_t blend_ms, uint32_t flags, uint32_t priority)
{
	uint32_t entry_ptr = 0, i = 0, motion_count = 0, priority_2 = 0, priority_ptr = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t second_motion = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	second_motion = arg2;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	priority_2 = priority;
	i = 0u;
	if ((int32_t)motion_count > 0)
	{
		priority_ptr = vc_multi_sub_object_2 + 0x128u;
		do
		{
			if (MEM32(priority_ptr) <= priority_2)
				break;
			i++;
			priority_ptr += 0x44u;
		} while ((int32_t)i < (int32_t)motion_count);
		if (i == 6u)
			i = 5u;
	}
	MotionListInsertAt(i, vc_multi_sub_object_2);
	entry_ptr = i * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	MotionListEntry_second_motion(entry_ptr) = second_motion;
	MotionListEntry_motion(entry_ptr) = motion_handle_2;
	MotionListEntry_time(entry_ptr) = 0.0f;
	MotionListEntry_second_time(entry_ptr) = 0.0f;
	MotionListEntry_previous_time(entry_ptr) = 0.0f;
	MotionListEntry_second_previous_time(entry_ptr) = 0.0f;
	MotionListEntry_blend(entry_ptr) = 0.0f;
	MotionListEntry_speed(entry_ptr) = 1.0;
	MotionListEntry_start_time(entry_ptr) = vcGameTime;
	MotionListEntry_fade_out_time(entry_ptr) = 0u;
	MotionListEntry_end_time(entry_ptr) = 0u;
	MotionListEntry_weight(entry_ptr) = 0.0f;
	MotionListEntry_fade_in_time(entry_ptr) = blend_ms;
	MotionListEntry_priority(entry_ptr) = priority_2;
	MotionListEntry_flags(entry_ptr) = flags | 8u;
	MotionListEntry_strength(entry_ptr) = 1.0;
	return entry_ptr;
}

/* Creates a motion entry with arg1 at +0, arg2 at +0x24/+0x28, priority arg3 at +0x30 and flags 0x58 at
   +0x38, its end time (+0x2C) being vcGameTime plus ObjectCacheGetDurationMs(arg1). */
uint32_t MotionListCreateEntryPlayOnce(uint32_t handle, uint32_t motion_handle, uint32_t blend_ms, uint32_t priority)
{
	uint32_t blend_time = 0, end_time = 0, entry_cursor = 0, motion_count = 0, priority_2 = 0, priority_ptr = 0, start_time = 0, vc_motion_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t blend_ms_2 = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	blend_ms_2 = blend_ms;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	priority_2 = priority;
	entry_cursor = 0u;
	if ((int32_t)motion_count > 0)
	{
		priority_ptr = vc_multi_sub_object_2 + 0x128u;
		do
		{
			if (MEM32(priority_ptr) <= priority_2)
				break;
			entry_cursor++;
			priority_ptr += 0x44u;
		} while ((int32_t)entry_cursor < (int32_t)motion_count);
		if (entry_cursor == 6u)
			entry_cursor = 5u;
	}
	MotionListInsertAt(entry_cursor, vc_multi_sub_object_2);
	vc_motion_handle = motion_handle_2;
	blend_time = blend_ms_2;
	entry_cursor = entry_cursor * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	MotionListEntry_motion(entry_cursor) = vc_motion_handle;
	MotionListEntry_time(entry_cursor) = 0.0f;
	MotionListEntry_second_motion(entry_cursor) = 0u;
	MotionListEntry_second_time(entry_cursor) = 0.0f;
	MotionListEntry_blend(entry_cursor) = 0.0f;
	MotionListEntry_speed(entry_cursor) = 1.0;
	MotionListEntry_previous_time(entry_cursor) = 0.0f;
	MotionListEntry_second_previous_time(entry_cursor) = 0.0f;
	MotionListEntry_start_time(entry_cursor) = vcGameTime;
	MotionListEntry_fade_in_time(entry_cursor) = blend_time;
	MotionListEntry_fade_out_time(entry_cursor) = blend_time;
	end_time = ObjectCacheGetDurationMs(vc_motion_handle);
	start_time = MotionListEntry_start_time(entry_cursor);
	MotionListEntry_weight(entry_cursor) = 0.0f;
	end_time += start_time;
	MotionListEntry_priority(entry_cursor) = priority_2;
	MotionListEntry_strength(entry_cursor) = 1.0;
	MotionListEntry_end_time(entry_cursor) = end_time;
	MotionListEntry_flags(entry_cursor) = 0x58u;
	return end_time;
}

/* Does the same motion-list insert on the object in arg0, but the new entry's end time is vcGameTime +
   ObjectCacheGetDurationMs(arg1), arg4 in both time fields and 0x5C as flags. */
void ObjectMotionStartPlayOnce(uint32_t handle, uint32_t motion_handle, uint32_t arg2, uint32_t arg3, uint32_t blend_ms, uint32_t priority)
{
	uint32_t blend_ms_2 = 0, end_time = 0, entry_cursor = 0, motion_count = 0, priority_ptr = 0, vc_motion_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t second_motion = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	second_motion = arg2;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	entry_cursor = 0u;
	if ((int32_t)motion_count > 0)
	{
		priority_ptr = vc_multi_sub_object_2 + 0x128u;
		do
		{
			if (MEM32(priority_ptr) <= priority)
				break;
			priority_ptr += 0x44u;
			entry_cursor++;
		} while ((int32_t)entry_cursor < (int32_t)motion_count);
		if (entry_cursor == 6u)
			entry_cursor = 5u;
	}
	MotionListInsertAt(entry_cursor, vc_multi_sub_object_2);
	vc_motion_handle = motion_handle_2;
	entry_cursor = entry_cursor * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	MotionListEntry_second_motion(entry_cursor) = second_motion;
	MotionListEntry_motion(entry_cursor) = vc_motion_handle;
	MotionListEntry_time(entry_cursor) = 0.0f;
	MotionListEntry_second_time(entry_cursor) = 0.0f;
	MotionListEntry_blend_BITS(entry_cursor) = arg3;
	MotionListEntry_speed(entry_cursor) = 1.0;
	MotionListEntry_previous_time(entry_cursor) = 0.0f;
	MotionListEntry_second_previous_time(entry_cursor) = 0.0f;
	MotionListEntry_start_time(entry_cursor) = vcGameTime;
	blend_ms_2 = blend_ms;
	MotionListEntry_fade_in_time(entry_cursor) = blend_ms_2;
	MotionListEntry_fade_out_time(entry_cursor) = blend_ms_2;
	end_time = ObjectCacheGetDurationMs(vc_motion_handle);
	end_time += MotionListEntry_start_time(entry_cursor);
	MotionListEntry_weight(entry_cursor) = 0.0f;
	MotionListEntry_end_time(entry_cursor) = end_time;
	MotionListEntry_priority(entry_cursor) = priority;
	MotionListEntry_flags(entry_cursor) = 0x5Cu;
	MotionListEntry_strength(entry_cursor) = 1.0;
}

/* Inserts a motion (arg1) into the object's motion list at the slot chosen by descending priority
   (arg3), calling MotionListInsertAt and setting the entry's start time from vcGameTime and end time
   from ObjectCacheGetDurationMs plus vcGameTime. */
uint32_t MotionListAdd(uint32_t handle, uint32_t motion_handle, uint32_t blend_ms, uint32_t priority)
{
	uint32_t blend_time = 0, end_time = 0, entry_cursor = 0, motion_count = 0, priority_2 = 0, priority_ptr = 0, start_time = 0, vc_motion_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t blend_ms_2 = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	blend_ms_2 = blend_ms;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	priority_2 = priority;
	entry_cursor = 0u;
	if ((int32_t)motion_count > 0)
	{
		priority_ptr = vc_multi_sub_object_2 + 0x128u;
		do
		{
			if (MEM32(priority_ptr) <= priority_2)
				break;
			entry_cursor++;
			priority_ptr += 0x44u;
		} while ((int32_t)entry_cursor < (int32_t)motion_count);
		if (entry_cursor == 6u)
			entry_cursor = 5u;
	}
	MotionListInsertAt(entry_cursor, vc_multi_sub_object_2);
	vc_motion_handle = motion_handle_2;
	blend_time = blend_ms_2;
	entry_cursor = entry_cursor * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	MotionListEntry_motion(entry_cursor) = vc_motion_handle;
	MotionListEntry_time(entry_cursor) = 0.0f;
	MotionListEntry_second_motion(entry_cursor) = 0u;
	MotionListEntry_second_time(entry_cursor) = 0.0f;
	MotionListEntry_blend(entry_cursor) = 0.0f;
	MotionListEntry_speed(entry_cursor) = 1.0;
	MotionListEntry_previous_time(entry_cursor) = 0.0f;
	MotionListEntry_second_previous_time(entry_cursor) = 0.0f;
	MotionListEntry_start_time(entry_cursor) = vcGameTime;
	MotionListEntry_fade_in_time(entry_cursor) = blend_time;
	MotionListEntry_fade_out_time(entry_cursor) = blend_time;
	end_time = ObjectCacheGetDurationMs(vc_motion_handle);
	start_time = MotionListEntry_start_time(entry_cursor);
	MotionListEntry_weight(entry_cursor) = 0.0f;
	end_time += start_time;
	MotionListEntry_priority(entry_cursor) = priority_2;
	MotionListEntry_strength(entry_cursor) = 1.0;
	MotionListEntry_end_time(entry_cursor) = end_time;
	MotionListEntry_flags(entry_cursor) = 0x5Au;
	return end_time;
}

/* Returns a pointer to the first motion entry in the object's list whose flags byte at +0x38 has bit 0
   clear, or 0 if none. */
uint32_t MotionListFindFreeSlot(uint32_t handle)
{
	uint32_t entry = 0, i = 0, motion_count = 0, motion_flags_ptr = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	entry = 0u;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	i = 0u;
	if ((int32_t)motion_count <= 0)
		return entry;
	motion_flags_ptr = vc_multi_sub_object_2 + 0x130u;
	while ((MEM8(motion_flags_ptr) & 1u) == 0u)
	{
		i++;
		motion_flags_ptr += 0x44u;
		if ((int32_t)motion_count <= (int32_t)i)
			return entry;
	}
	entry = i * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	return entry;
}

/* Returns the index of the first motion entry whose flags byte at +0x38 has bit 0 set, or -1 if none. */
uint32_t MotionListFindActiveIndex(uint32_t handle)
{
	uint32_t i = 0, motion_count = 0, object_cursor = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			object_cursor = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			object_cursor = vc_multi_sub_object;
		}
	}
	else
		object_cursor = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(object_cursor);
	i = 0u;
	if ((int32_t)motion_count <= 0)
	{
		i = 0xFFFFFFFFu;
		return i;
	}
	object_cursor += 0x130u;
	do
	{
		if ((MEM8(object_cursor) & 1u) != 0u)
			return i;
		i++;
		object_cursor += 0x44u;
	} while ((int32_t)i < (int32_t)motion_count);
	i = 0xFFFFFFFFu;
	return i;
}

/* Returns a pointer to the motion entry whose motion pointer equals arg1, also checking the alternate
   motion pointer at +4 when the flags byte at +0x38 has bit 4 set, or 0 if none. */
uint32_t MotionListFindByMotion(uint32_t handle, uint32_t motion_handle)
{
	uint32_t entry = 0, entry_motion = 0, i = 0, motion_count = 0, vc_motion_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	motion_count = vcMultiSubObject_motion_count(vc_multi_sub_object_2);
	i = 0u;
	if ((int32_t)motion_count <= 0)
	{
		entry = 0u;
		return entry;
	}
	vc_motion_handle = motion_handle;
	entry = vc_multi_sub_object_2 + 0xF8u;
	for (;;)
	{
		entry_motion = MotionListEntry_motion(entry);
		if ((((uint8_t)MotionListEntry_flags(entry)) & 4u) != 0u)
		{
			if (entry_motion == vc_motion_handle)
				break;
			entry_motion = MotionListEntry_second_motion(entry);
		}
		if (entry_motion == vc_motion_handle)
			break;
		i++;
		entry += 0x44u;
		if ((int32_t)motion_count <= (int32_t)i)
		{
			entry = 0u;
			return entry;
		}
	}
	entry = i * 0x44u + vc_multi_sub_object_2 + 0xF8u;
	return entry;
}

/* Sets the object's motion list count at +0xF4 to 0. */
uint32_t MotionListClear(uint32_t handle)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object = vcObjectCacheData;
		vcMultiSubObject_motion_count(vc_multi_sub_object) = 0;
		return vc_multi_sub_object;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xF4u) = 0u;
		return 0u;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	vcMultiSubObject_motion_count(vc_multi_sub_object) = 0;
	return vc_multi_sub_object;
}

/* Sets the first motion entry's priority field at +0x128 to 0. */
uint32_t MotionListClearFirstPriority(uint32_t handle)
{
	uint32_t vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object = vcObjectCacheData;
		MotionListEntry_priority(vcMultiSubObject_motions(vc_multi_sub_object, 0)) = 0u;
		return vc_multi_sub_object;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x128u) = 0u;
		return 0u;
	}
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
	vcObjectCacheData = vc_multi_sub_object;
	MotionListEntry_priority(vcMultiSubObject_motions(vc_multi_sub_object, 0)) = 0u;
	return vc_multi_sub_object;
}

/* Gives a motion entry of an object's motion list a new motion: the one it had (+4) and its time (+0xC)
   go to +0 and +8, the new handle goes to +4, and the entry's time at +0xC and +0x14 is the new motion's
   length times how far the old one had got (+8 over its length), so the new motion goes on from the same
   fraction. The ground movement update (0x4E2C0 and 0x4FB50) calls it when its motion changes. */
uint32_t MotionEntrySwitchMotion(uint32_t result, uint32_t entry, uint32_t motion_handle)
{
	uint32_t cached_handle = 0, motion_entry = 0, previous_motion = 0, vc_class = 0, vc_motion = 0, vc_motion_handle = 0;
	double f0 = 0;

	vc_motion_handle = motion_handle;
	if (vc_motion_handle == 0u)
		return result;
	motion_entry = entry;
	MotionEntry_previous_motion(motion_entry) = MotionEntry_motion(motion_entry);
	MEM32(motion_entry + 0x10u) = MEM32(motion_entry + 0x14u);
	MotionEntry_previous_time(motion_entry) = MotionEntry_time(motion_entry);
	previous_motion = MotionEntry_previous_motion(motion_entry);
	MotionEntry_motion(motion_entry) = vc_motion_handle;
	cached_handle = vcObjectCacheHandle;
	if (previous_motion != cached_handle)
	{
		if (previous_motion == 0u || (previous_motion & ~0xFFFFFFu) != 0u)
		{
			result = vcObjectCacheData;
			vc_motion = 0u;
		}
		else
		{
			cached_handle = previous_motion;
			vc_class = vcClassByType(previous_motion >> 16);
			vcObjectCacheHandle = cached_handle;
			result = MEM32((previous_motion & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = result;
			vc_motion = result;
		}
	}
	else
	{
		result = vcObjectCacheData;
		vc_motion = result;
	}
	if (vc_motion_handle == cached_handle)
	{
		f0 = x87_round((double)MotionEntry_previous_time(motion_entry) / (double)(int32_t)vcMotion_frame_count(vc_motion));
		MotionEntry_time(motion_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(result) * f0);
		MEMF(motion_entry + 0x14u) = (float)x87_round((double)(int32_t)vcMotion_frame_count(result) * f0);
		return result;
	}
	if ((vc_motion_handle & ~0xFFFFFFu) != 0u)
	{
		result = 0u;
		f0 = x87_round((double)MotionEntry_previous_time(motion_entry) / (double)(int32_t)vcMotion_frame_count(vc_motion));
		MotionEntry_time(motion_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(result) * f0);
		MEMF(motion_entry + 0x14u) = (float)x87_round((double)(int32_t)vcMotion_frame_count(result) * f0);
		return result;
	}
	vcObjectCacheHandle = vc_motion_handle;
	result = MEM32((vc_motion_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_motion_handle >> 16)));
	vcObjectCacheData = result;
	f0 = x87_round((double)MotionEntry_previous_time(motion_entry) / (double)(int32_t)vcMotion_frame_count(vc_motion));
	MotionEntry_time(motion_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(result) * f0);
	MEMF(motion_entry + 0x14u) = (float)x87_round((double)(int32_t)vcMotion_frame_count(result) * f0);
	return result;
}

/* Stores arg1 as the handle in the structure at arg0, saving the previous handle and the previous value
   at +0x14, resolves the class with vcClassByType and the object's data into
   vcObjectCacheHandle/vcObjectCacheData, and recomputes the floats at +8 and +0x10 from the cached
   data's dimensions, returning that data pointer. */
uint32_t ObjectCacheSetHandle(uint32_t record, uint32_t handle)
{
	uint32_t cached_handle = 0, motion = 0, motion_list_entry = 0, second_motion = 0, vc_class = 0, vc_motion = 0;
	float time = 0;
	double f0 = 0;

	motion = handle;
	if (motion == 0u)
		return motion;
	motion_list_entry = record;
	MotionListEntry_second_motion(motion_list_entry) = MotionListEntry_motion(motion_list_entry);
	MotionListEntry_second_previous_time(motion_list_entry) = MotionListEntry_previous_time(motion_list_entry);
	time = MotionListEntry_time(motion_list_entry);
	MotionListEntry_motion(motion_list_entry) = motion;
	MotionListEntry_second_time(motion_list_entry) = time;
	cached_handle = vcObjectCacheHandle;
	if (motion != cached_handle)
	{
		if ((motion & ~0xFFFFFFu) != 0u)
		{
			motion = vcObjectCacheData;
			vc_motion = 0u;
		}
		else
		{
			cached_handle = motion;
			vc_class = vcClassByType(motion >> 16);
			vcObjectCacheHandle = cached_handle;
			motion = MEM32((motion & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = motion;
			vc_motion = motion;
		}
	}
	else
	{
		motion = vcObjectCacheData;
		vc_motion = motion;
	}
	second_motion = MotionListEntry_second_motion(motion_list_entry);
	if (second_motion == cached_handle)
	{
		f0 = x87_round((double)MotionListEntry_second_time(motion_list_entry) / (double)(int32_t)vcMotion_frame_count(motion));
		MotionListEntry_time(motion_list_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * f0);
		MotionListEntry_previous_time(motion_list_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * f0);
		return motion;
	}
	if (second_motion == 0u || (second_motion & ~0xFFFFFFu) != 0u)
	{
		motion = 0u;
		f0 = x87_round((double)MotionListEntry_second_time(motion_list_entry) / (double)(int32_t)vcMotion_frame_count(motion));
		MotionListEntry_time(motion_list_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * f0);
		MotionListEntry_previous_time(motion_list_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * f0);
		return motion;
	}
	vcObjectCacheHandle = second_motion;
	motion = MEM32((second_motion & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(second_motion >> 16)));
	vcObjectCacheData = motion;
	f0 = x87_round((double)MotionListEntry_second_time(motion_list_entry) / (double)(int32_t)vcMotion_frame_count(motion));
	MotionListEntry_time(motion_list_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * f0);
	MotionListEntry_previous_time(motion_list_entry) = (float)x87_round((double)(int32_t)vcMotion_frame_count(vc_motion) * f0);
	return motion;
}

/* Brings the motion list of the object handle in arg0 up to vcGameTime when it holds motions and was not
   brought up this time (+0xF0): clears bit 1 of its +0xC0, drops the motions that have faded to nothing
   (MotionListRemoveAt) and moves the others on by the time passed times their speed. EntityUpdate and
   ItemStartMotion call it. */
uint32_t MotionListUpdate(uint32_t handle)
{
	uint16_t fpu_status = 0;
	uint32_t eax = 0, elapsed_ms = 0, entry_time_ptr = 0, fade_elapsed = 0, fade_in_time = 0, fade_out_time = 0, main_object = 0, motion_count = 0, motion_flags = 0, motion_flags_2 = 0, motion_index = 0, motion_index_2 = 0, now = 0, object_flags = 0, object_ptr = 0, remove_index = 0, result = 0, slot = 0, start_time = 0, time_left = 0, vc_class = 0, vc_motion = 0, vc_motion_2 = 0, vc_motion_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;
	uint32_t now_2 = 0, stack_10 = 0, handle_2 = 0;
	float stack_8 = 0, stack_C = 0, stack = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	double f0 = 0, f1 = 0;

	handle_2 = handle;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			stack_10 = 0u;
		else
		{
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object;
			stack_10 = vc_multi_sub_object;
		}
	}
	else
		stack_10 = vcObjectCacheData;
	object_ptr = stack_10;
	result = vcMultiSubObject_motion_count(object_ptr);
	vcMultiSubObject_object_flags(object_ptr) &= ~1u;
	if ((int32_t)result >= 1)
	{
		result = vcMultiSubObject_motion_time(object_ptr);
		now = vcGameTime;
		now_2 = now;
		if (result == now)
			return result;
		motion_index = MotionListFindActiveIndex(vc_multi_sub_object_handle);
		motion_index_2 = motion_index;
		main_object = vcMultiSubObject_main_object(object_ptr);
		vcObjectCacheResolve(main_object);
		motion_count = vcMultiSubObject_motion_count(object_ptr);
		if ((int32_t)motion_count > 1 && motion_index_2 != 0xFFFFFFFFu)
		{
			remove_index = motion_count - 1u;
			if ((int32_t)motion_index_2 < (int32_t)remove_index)
			{
				object_ptr = remove_index * 0x44u + object_ptr + 0x134u;
				do
				{
					if ((MEM8(object_ptr - 4u) & 1u) != 0u && FLOAT_AT(object_ptr) == 0.0f)
					{
						MotionListRemoveAt(remove_index, stack_10);
						now = now_2;
					}
					remove_index--;
					object_ptr -= 0x44u;
				} while ((int32_t)motion_index_2 < (int32_t)remove_index);
			}
		}
		object_ptr = stack_10;
		t1 = vcMultiSubObject_motion_count(object_ptr) - 1u;
		slot = t1;
		if ((int32_t)t1 < 0)
		{
			object_flags = vcMultiSubObject_object_flags(object_ptr) | 1u;
			vcMultiSubObject_motion_time(object_ptr) = now;
			vcMultiSubObject_object_flags(object_ptr) = object_flags;
			if ((object_flags & 1u) != 0u)
				MeshUpdateSkinning(object_ptr);
			result = vcSceneObjectRefresh(handle_2, 1u, 0u);
			return result;
		}
		entry_time_ptr = slot * 0x44u + object_ptr + 0x100u;
		do
		{
			if ((MEM8(entry_time_ptr + 0x30u) & 0x40u) == 0u || now < MEM32(entry_time_ptr + 0x24u))
			{
				elapsed_ms = now - vcMultiSubObject_motion_time(object_ptr);
				f0 = (double)(int32_t)elapsed_ms;
				if ((int32_t)elapsed_ms < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				vc_motion_handle = MEM32(entry_time_ptr - 8u);
				stack = (float)x87_round(x87_round(f0 * FLOAT_AT(entry_time_ptr + 0x14u)) * 0.001f);
				if (vc_motion_handle != 0u)
				{
					if (vc_motion_handle != vcObjectCacheHandle)
					{
						if ((vc_motion_handle & ~0xFFFFFFu) != 0u)
							vc_motion = 0u;
						else
						{
							vcObjectCacheHandle = vc_motion_handle;
							vc_motion_2 = MEM32((vc_motion_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_motion_handle >> 16)));
							vcObjectCacheData = vc_motion_2;
							vc_motion = vc_motion_2;
						}
					}
					else
						vc_motion = vcObjectCacheData;
					MEM32(entry_time_ptr + 8u) = MEM32(entry_time_ptr);
					f0 = x87_round(x87_round(stack * (double)vcMotion_frame_rate(vc_motion)) + FLOAT_AT(entry_time_ptr));
					stack_C = (float)f0;
					MEMF(entry_time_ptr) = (float)f0;
					if (!((double)vcMotion_frame_rate(vc_motion) > 0.0f))
					{
						if ((double)vcMotion_frame_rate(vc_motion) < 0.0f)
						{
							motion_flags = MEM32(entry_time_ptr + 0x30u);
							fpu_status = (uint16_t)x87_status(stack_C, 0.0f, 0u);
							if ((motion_flags & 0x20u) == 0u)
							{
								if (x86_parity_even((fpu_status >> 8) & 5u) == 0u)
									MEM32(entry_time_ptr) = 0u;
							}
							else if (x86_parity_even((fpu_status >> 8) & 5u) == 0u)
							{
								f0 = stack_C;
								f1 = (double)(int32_t)vcMotion_frame_count(vc_motion);
								MEMF(entry_time_ptr) = (float)x87_CIfmod(0x121003u, f0, f1);
								if ((int8_t)motion_flags < 0)
								{
									t2 = MEM32(entry_time_ptr + 0x2Cu);
									MEM32(entry_time_ptr + 0x2Cu) = t2 - 1u;
									if (t2 == 1u)
										MEM32(entry_time_ptr + 0x30u) = motion_flags & ~0xA0u;
								}
							}
						}
					}
					else
					{
						motion_flags = MEM32(entry_time_ptr + 0x30u);
						if ((motion_flags & 0x20u) == 0u)
						{
							f0 = (double)(int32_t)(vcMotion_frame_count(vc_motion) - 1u);
							if (stack_C >= f0)
								MEMF(entry_time_ptr) = (float)f0;
						}
						else
						{
							stack_8 = (float)(double)(int32_t)vcMotion_frame_count(vc_motion);
							if (stack_C >= stack_8)
							{
								f0 = stack_C;
								f1 = stack_8;
								MEMF(entry_time_ptr) = (float)x87_CIfmod(0x121003u, f0, f1);
								if ((int8_t)motion_flags < 0)
								{
									t2 = MEM32(entry_time_ptr + 0x2Cu);
									MEM32(entry_time_ptr + 0x2Cu) = t2 - 1u;
									if (t2 == 1u)
										MEM32(entry_time_ptr + 0x30u) = motion_flags & ~0xA0u;
								}
							}
						}
					}
				}
				if ((MEM8(entry_time_ptr + 0x30u) & 4u) != 0u)
				{
					vc_motion_handle = MEM32(entry_time_ptr - 4u);
					if (vc_motion_handle != 0u)
					{
						if (vc_motion_handle != vcObjectCacheHandle)
						{
							if ((vc_motion_handle & ~0xFFFFFFu) != 0u)
								vc_motion = 0u;
							else
							{
								vcObjectCacheHandle = vc_motion_handle;
								vc_motion_2 = MEM32((vc_motion_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_motion_handle >> 16)));
								vcObjectCacheData = vc_motion_2;
								vc_motion = vc_motion_2;
							}
						}
						else
							vc_motion = vcObjectCacheData;
						MEM32(entry_time_ptr + 0xCu) = MEM32(entry_time_ptr + 4u);
						f0 = x87_round(x87_round(stack * (double)vcMotion_frame_rate(vc_motion)) + FLOAT_AT(entry_time_ptr + 4u));
						stack_C = (float)f0;
						MEMF(entry_time_ptr + 4u) = (float)f0;
						if (!((double)vcMotion_frame_rate(vc_motion) > 0.0f))
						{
							if ((double)vcMotion_frame_rate(vc_motion) < 0.0f)
							{
								motion_flags = MEM32(entry_time_ptr + 0x30u);
								fpu_status = (uint16_t)x87_status(stack_C, 0.0f, 0u);
								if ((motion_flags & 0x20u) == 0u)
								{
									if (x86_parity_even((fpu_status >> 8) & 5u) == 0u)
										MEM32(entry_time_ptr + 4u) = 0u;
								}
								else if (x86_parity_even((fpu_status >> 8) & 5u) == 0u)
								{
									MEMF(entry_time_ptr + 4u) = (float)x87_CIfmod(0x121143u, stack_C, (double)(int32_t)vcMotion_frame_count(vc_motion));
									if ((int8_t)motion_flags < 0)
									{
										t3 = MEM32(entry_time_ptr + 0x2Cu);
										MEM32(entry_time_ptr + 0x2Cu) = t3 - 1u;
										if (t3 == 1u)
											MEM32(entry_time_ptr + 0x30u) = motion_flags & ~0xA0u;
									}
								}
							}
						}
						else
						{
							motion_flags = MEM32(entry_time_ptr + 0x30u);
							if ((motion_flags & 0x20u) == 0u)
							{
								f0 = (double)(int32_t)(vcMotion_frame_count(vc_motion) - 1u);
								if (stack_C >= f0)
									MEMF(entry_time_ptr + 4u) = (float)f0;
							}
							else
							{
								stack_8 = (float)(double)(int32_t)vcMotion_frame_count(vc_motion);
								if (stack_C >= stack_8)
								{
									MEMF(entry_time_ptr + 4u) = (float)x87_CIfmod(0x1210D3u, stack_C, stack_8);
									if ((int8_t)motion_flags < 0)
									{
										t4 = MEM32(entry_time_ptr + 0x2Cu);
										MEM32(entry_time_ptr + 0x2Cu) = t4 - 1u;
										if (t4 == 1u)
											MEM32(entry_time_ptr + 0x30u) = motion_flags & ~0xA0u;
									}
								}
							}
						}
					}
				}
				motion_flags_2 = MEM32(entry_time_ptr + 0x30u);
				if ((motion_flags_2 & 8u) != 0u)
				{
					fade_in_time = MEM32(entry_time_ptr + 0x1Cu);
					start_time = MEM32(entry_time_ptr + 0x18u);
					if (fade_in_time + start_time <= now)
					{
						motion_flags_2 &= ~8u;
						MEM32(entry_time_ptr + 0x34u) = 0x3F800000u;
						MEM32(entry_time_ptr + 0x30u) = motion_flags_2;
						if ((motion_flags_2 & 0x20u) != 0u && (motion_flags_2 & 1u) != 0u)
							MEM32(stack_10 + 0xF4u) = slot + 1u;
					}
					else
					{
						fade_elapsed = now - start_time;
						f0 = (double)(int32_t)fade_elapsed;
						if ((int32_t)fade_elapsed < 0)
							f0 = x87_round(f0 + 4.2949673e+09f);
						f1 = (double)(int32_t)fade_in_time;
						if ((int32_t)fade_in_time < 0)
							f1 = x87_round(f1 + 4.2949673e+09f);
						MEMF(entry_time_ptr + 0x34u) = (float)x87_round(f0 / f1);
					}
				}
				if ((MEM8(entry_time_ptr + 0x30u) & 0x10u) != 0u)
				{
					time_left = MEM32(entry_time_ptr + 0x24u);
					fade_out_time = MEM32(entry_time_ptr + 0x20u);
					if (time_left - fade_out_time < now)
					{
						time_left -= now;
						f0 = (double)(int32_t)time_left;
						if ((int32_t)time_left < 0)
							f0 = x87_round(f0 + 4.2949673e+09f);
						f1 = (double)(int32_t)fade_out_time;
						if ((int32_t)fade_out_time < 0)
							f1 = x87_round(f1 + 4.2949673e+09f);
						MEMF(entry_time_ptr + 0x34u) = (float)x87_round(f0 / f1);
					}
				}
				object_ptr = stack_10;
			}
			else
			{
				eax = vcMultiSubObject_motion_count(object_ptr);
				if ((int32_t)slot < (int32_t)eax)
				{
					eax = eax - slot - 1u;
					if ((int32_t)eax > 0)
						x86_call(crt_memmove, 0x00120EE1u, 3, entry_time_ptr - 8u, entry_time_ptr + 0x3Cu, eax * 0x44u);
					vcMultiSubObject_motion_count(object_ptr)--;
				}
			}
			slot--;
			entry_time_ptr -= 0x44u;
		} while ((int32_t)slot >= 0);
		object_flags = vcMultiSubObject_object_flags(object_ptr) | 1u;
		vcMultiSubObject_motion_time(object_ptr) = now;
		vcMultiSubObject_object_flags(object_ptr) = object_flags;
		if ((object_flags & 1u) != 0u)
			MeshUpdateSkinning(object_ptr);
		result = vcSceneObjectRefresh(handle_2, 1u, 0u);
		return result;
	}
	return result;
}

/* Calls MotionListUpdate with 0 and 1 and the object handle it is given and returns its result;
   ItemStartMotion passes the object from field +0x54 and PlayerStandInMSONodeUpdate calls it when a
   linked object is unloaded. */
uint32_t LinkedObjectUnload(uint32_t handle)
{
	return MotionListUpdate(handle);
}

/* Forwards its four arguments straight to ObjectGetBoneWorldTransform. */
uint32_t ObjectGetBoneWorldTransformThunk(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	return ObjectGetBoneWorldTransform(handle, node, matrix, position);
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	uint32_t at_4;
	union { uint32_t u; float f; } at_8;
	uint32_t at_C;
	union { uint32_t u; float f; } at_10;
} ObjectDrawFade_Locals;

/* Draws a cached object's mesh with a fade factor derived from vcGameTime and the object's fade timers
   (fields 0x474/0x478) and visibility flags (0xC0), transforming the object box with
   PlaneSetTransformInverse and BoxGetCornersByDirection, appending slots with ArrayAppendSlot, and
   skinning vertices with SkinMeshVertices. */
uint32_t ObjectDrawFade(uint32_t handle, uint32_t camera, uint32_t skip_cull, uint32_t point)
{
	ObjectDrawFade_Locals *local = NULL;
	uint32_t camera_2 = 0, corner = 0, cull_code = 0, direction = 0, draw_record = 0, edx = 0, fade_end = 0, fade_time = 0, fade_time_2 = 0, fading = 0, first_range = 0, forward = 0, frame = 0, group = 0, group_count = 0, group_offset = 0, group_offset_2 = 0, groups = 0, i = 0, j = 0, lod_count = 0, lod_distance_ptr = 0, material_alpha_ptr = 0, now = 0, object_flags = 0, part = 0, result = 0, vc_material = 0, vc_material_2 = 0, vc_material_handle = 0, vc_mesh = 0, vc_mesh_3 = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vector3 = 0, view_direction = 0;
	uint32_t list_index = 0, camera_5 = 0, point_2 = 0, skip_cull_2 = 0, camera_4 = 0, handle_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x8Cu;
	frame = g_esp;
	local = (ObjectDrawFade_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	camera_4 = camera;
	skip_cull_2 = skip_cull;
	point_2 = point;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			vc_multi_sub_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			vc_multi_sub_object_2 = vc_multi_sub_object;
		}
	}
	else
		vc_multi_sub_object_2 = vcObjectCacheData;
	camera_2 = camera;
	part = 0u;
	local->at_C = 0x7Fu;
	local->at_4 = 0u;
	PlaneSetTransformInverse(frame + 0x2Cu, camera_2 + 0x90u, vc_multi_sub_object_2, vc_multi_sub_object_2 + 0x24u);
	if (skip_cull_2 == 0u)
	{
		result = BoxClassifyAgainstPlanes(frame + 0x2Cu, vc_multi_sub_object_2 + 0x60u);
		if (result == 0u)
		{
			g_esp = g_esp + 0x8Cu;
			return result;
		}
		local->at_C = (((result != 2u) - 1u) & 0x1Fu) + 0x60u;
	}
	local->at_0.u = frame + 0x2Cu;
	BoxGetCornersByDirection(vc_multi_sub_object_2 + 0x60u, frame + 0x2Cu, frame + 0x14u, frame + 0x20u);
	local->at_8.u = frame + 0x14u;
	direction = local->at_0.u;
	corner = local->at_8.u;
	local->at_10.f = (float)x87_round(x87_round((double)Vector3_z(direction) * (double)Vector3_z(corner)) + x87_round(x87_round((double)Vector3_y(direction) * (double)Vector3_y(corner)) + x87_round((double)Vector3_x(direction) * (double)Vector3_x(corner))));
	forward = camera_2 + 0x290u;
	local->at_8.u = forward;
	view_direction = local->at_8.u;
	vector3 = point_2;
	local->at_0.f = (float)x87_round(x87_round((double)Vector3_z(view_direction) * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Vector3_y(view_direction) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(view_direction) * (double)Vector3_x(vector3))));
	object_flags = vcMultiSubObject_object_flags(vc_multi_sub_object_2);
	local->at_8.f = (float)x87_round(x87_round(x87_float(local->at_0.u) - FLOAT_AT(forward + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((object_flags & 8u) == 0u)
	{
		if ((object_flags & 0x10u) == 0u)
		{
			if (!(x87_float(local->at_0.u) < 0.0f))
			{
				if (x87_float(local->at_0.u) > 1.0)
					local->at_0.u = 0x3F800000u;
			}
			else
				local->at_0.u = 0u;
		}
		else
		{
			fade_time_2 = vcMultiSubObject_fade_time(vc_multi_sub_object_2);
			now = vcGameTime;
			fade_end = vcMultiSubObject_fade_start(vc_multi_sub_object_2) + fade_time_2;
			local->at_4 = 1u;
			if (fade_end <= now)
			{
				vcMultiSubObject_object_flags(vc_multi_sub_object_2) = object_flags & ~0x10u;
				local->at_0.u = 0x3F800000u;
			}
			else
			{
				fade_end -= now;
				local->at_10.u = fade_end;
				f0 = (double)(int32_t)local->at_10.u;
				if ((int32_t)fade_end < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				local->at_10.u = fade_time_2;
				f1 = (double)(int32_t)local->at_10.u;
				if ((int32_t)fade_time_2 < 0)
					f1 = x87_round(f1 + 4.2949673e+09f);
				f0 = x87_round(1.0 - x87_round(f0 / f1));
				local->at_0.f = (float)f0;
				if (!(x87_float(local->at_0.u) < 0.0f))
				{
					if (x87_float(local->at_0.u) > 1.0)
						local->at_0.u = 0x3F800000u;
				}
				else
					local->at_0.u = 0u;
			}
		}
	}
	else
	{
		fade_time = vcMultiSubObject_fade_time(vc_multi_sub_object_2);
		edx = vcGameTime;
		result = vcMultiSubObject_fade_start(vc_multi_sub_object_2) + fade_time;
		local->at_4 = 1u;
		if (result <= edx)
		{
			g_esp = g_esp + 0x8Cu;
			return result;
		}
		result -= edx;
		local->at_10.u = result;
		f0 = (double)(int32_t)local->at_10.u;
		if ((int32_t)result < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_10.u = fade_time;
		f1 = (double)(int32_t)local->at_10.u;
		if ((int32_t)fade_time < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		f0 = x87_round(f0 / f1);
		local->at_0.f = (float)f0;
		if (!(x87_float(local->at_0.u) < 0.0f))
		{
			if (x87_float(local->at_0.u) > 1.0)
				local->at_0.u = 0x3F800000u;
		}
		else
			local->at_0.u = 0u;
	}
	if (vcMultiSubObject_material_count(vc_multi_sub_object_2) > 0)
	{
		material_alpha_ptr = vc_multi_sub_object_2 + 0x49Cu;
		do
		{
			vc_material_handle = MEM32(material_alpha_ptr - 0x20u);
			if (vc_material_handle != vcObjectCacheHandle)
			{
				if (vc_material_handle != 0u && (vc_material_handle & ~0xFFFFFFu) == 0u)
				{
					vcObjectCacheHandle = vc_material_handle;
					vc_material = MEM32((vc_material_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_material_handle >> 16)));
					vcObjectCacheData = vc_material;
					vc_material_2 = vc_material;
					if (vc_material_2 != 0u)
					{
						fading = local->at_4;
						MEM32(material_alpha_ptr - 0x1Cu) = fading;
						t1 = fading & 1u;
						fading = t1;
						if (t1 != 0u)
							MEM32(material_alpha_ptr) = local->at_0.u;
						if (fading == 0u)
						{
							if (vcMaterial_draw_list(vc_material_2) != 1u)
							{
								list_index = 0u;
								camera_5 = camera_4;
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
							MEM32(material_alpha_ptr) = local->at_0.u;
							camera_5 = camera_4;
						}
						draw_record = ArrayAppendSlot(camera_5, list_index);
						DrawRecord_depth(draw_record) = local->at_8.f;
						DrawRecord_draw(draw_record) = MeshDrawIndexed_VA;
						DrawRecord_object(draw_record) = handle_2;
						DrawRecord_part(draw_record) = part;
						DrawRecord_sort_order(draw_record) = vcMaterial_sort_order(vc_material_2);
						cull_code = local->at_C;
						DrawRecord_sort_handle(draw_record) = MEM32(material_alpha_ptr - 0x20u);
						DrawRecord_clip_flags(draw_record) = cull_code;
					}
				}
			}
			else
			{
				vc_material_2 = vcObjectCacheData;
				if (vc_material_2 != 0u)
				{
					fading = local->at_4;
					MEM32(material_alpha_ptr - 0x1Cu) = fading;
					t1 = fading & 1u;
					fading = t1;
					if (t1 != 0u)
						MEM32(material_alpha_ptr) = local->at_0.u;
					if (fading == 0u)
					{
						if (vcMaterial_draw_list(vc_material_2) != 1u)
						{
							list_index = 0u;
							camera_5 = camera_4;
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
						MEM32(material_alpha_ptr) = local->at_0.u;
						camera_5 = camera_4;
					}
					draw_record = ArrayAppendSlot(camera_5, list_index);
					DrawRecord_depth(draw_record) = local->at_8.f;
					DrawRecord_draw(draw_record) = MeshDrawIndexed_VA;
					DrawRecord_object(draw_record) = handle_2;
					DrawRecord_part(draw_record) = part;
					DrawRecord_sort_order(draw_record) = vcMaterial_sort_order(vc_material_2);
					cull_code = local->at_C;
					DrawRecord_sort_handle(draw_record) = MEM32(material_alpha_ptr - 0x20u);
					DrawRecord_clip_flags(draw_record) = cull_code;
				}
			}
			part++;
			material_alpha_ptr += 0x24u;
		} while ((int32_t)part < vcMultiSubObject_material_count(vc_multi_sub_object_2));
	}
	group_count = vcMultiSubObject_group_count(vc_multi_sub_object_2);
	groups = vcMultiSubObject_groups(vc_multi_sub_object_2);
	i = 0u;
	local->at_0.u = groups;
	local->at_C = 0u;
	if ((int32_t)group_count <= 0)
	{
		result = SceneGraphCollectValidObjects(vc_multi_sub_object_2, vc_multi_sub_object_2 + 0x60u, point_2);
		g_esp = g_esp + 0x8Cu;
		return result;
	}
	local->at_4 = 0u;
	do
	{
		vc_object_cache_handle = MEM32(groups);
		if (vc_object_cache_handle != 0u && (MEM8(groups + 0xCu) & 4u) == 0u)
		{
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					vc_mesh_3 = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					vc_mesh_3 = vc_object_cache_data;
				}
			}
			else
				vc_mesh_3 = vcObjectCacheData;
			lod_count = vcMesh_lod_count(vc_mesh_3);
			first_range = 0u;
			j = 0u;
			if ((int32_t)lod_count > 0)
			{
				lod_distance_ptr = vc_mesh_3 + 0x18u;
				do
				{
					if (FLOAT_AT(lod_distance_ptr) < 0.0f || FLOAT_AT(lod_distance_ptr) > x87_float(local->at_8.u))
						break;
					first_range += vcMesh_lod_range_count(vc_mesh_3);
					j++;
					lod_distance_ptr += 4u;
				} while ((int32_t)j < (int32_t)lod_count);
				i = local->at_C;
			}
			if ((int32_t)first_range < vcMesh_range_count(vc_mesh_3))
			{
				group = vcMultiSubObject_groups(vc_multi_sub_object_2);
				group_offset_2 = local->at_4;
				vc_object_cache_handle = MEM32(group + group_offset_2);
				group += group_offset_2;
				if (vc_object_cache_handle != 0u && (MEM8(group + 0xCu) & 4u) == 0u)
				{
					if (vc_object_cache_handle != vcObjectCacheHandle)
					{
						if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
							vc_mesh = 0u;
						else
						{
							vcObjectCacheHandle = vc_object_cache_handle;
							vc_mesh = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
							vcObjectCacheData = vc_mesh;
						}
					}
					else
						vc_mesh = vcObjectCacheData;
					if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
						SkinMeshVertices(vc_multi_sub_object_2, i, j, vc_mesh);
				}
			}
		}
		group_count = vcMultiSubObject_group_count(vc_multi_sub_object_2);
		group_offset = local->at_4 + 0x138u;
		groups = local->at_0.u + 0x138u;
		i++;
		local->at_C = i;
		local->at_4 = group_offset;
		local->at_0.u = groups;
	} while ((int32_t)i < (int32_t)group_count);
	result = SceneGraphCollectValidObjects(vc_multi_sub_object_2, vc_multi_sub_object_2 + 0x60u, point_2);
	g_esp = g_esp + 0x8Cu;
	return result;
}

/* Copies the sub-objects of the object in arg1 into arg0: releases the child at +0xBC, frees and
   reallocates the +0xCC/+0xD0 arrays from the cache data, then calls MultiSubObjectSetGroup and
   MultiSubObjectSetElement per entry and finishes with MultiSubObjectCollectElementIds and
   MultiSubObjectUpdateBounds. */
void MultiSubObjectAssign(uint32_t handle, uint32_t model_handle)
{
	uint32_t bone_count = 0, bone_matrices = 0, bone_matrices_2 = 0, cached_handle = 0, element_ptr = 0, group_count = 0, groups = 0, groups_2 = 0, hit_matrices = 0, hit_node_count = 0, i = 0, j = 0, object_data = 0, object_entry = 0, vc_class = 0, vc_class_2 = 0, vc_multi_sub = 0, vc_multi_sub_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0, vc_multi_sub_object_handle_2 = 0;
	uint32_t object_data_2 = 0, handle_2 = 0;

	handle_2 = handle;
	cached_handle = vcObjectCacheHandle;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != cached_handle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			object_data = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			vc_class_2 = vcClassByType(vc_multi_sub_object_handle >> 16);
			cached_handle = vc_multi_sub_object_handle;
			vcObjectCacheHandle = cached_handle;
			object_data = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = object_data;
			vc_multi_sub_object = object_data;
		}
	}
	else
	{
		object_data = vcObjectCacheData;
		vc_multi_sub_object = object_data;
	}
	vc_multi_sub_handle = model_handle;
	if (vc_multi_sub_handle != cached_handle)
	{
		if (vc_multi_sub_handle == 0u || (vc_multi_sub_handle & ~0xFFFFFFu) != 0u)
			object_data_2 = 0u;
		else
		{
			vc_class = vcClassByType(vc_multi_sub_handle >> 16);
			vcObjectCacheHandle = vc_multi_sub_handle;
			vc_multi_sub = MEM32((vc_multi_sub_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub;
			object_data_2 = vc_multi_sub;
		}
		object_data = object_data_2;
	}
	else
		object_data_2 = object_data;
	vcObjectAddRef(vc_multi_sub_handle);
	vcObjectRelease(vcMultiSubObject_main_object(vc_multi_sub_object));
	bone_matrices_2 = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	vcMultiSubObject_main_object(vc_multi_sub_object) = vc_multi_sub_handle;
	x86_call(crt_free, 0x001217F5u, 1, bone_matrices_2);
	groups_2 = vcMultiSubObject_groups(vc_multi_sub_object);
	vcMultiSubObject_bone_matrices(vc_multi_sub_object) = 0u;
	x86_call(crt_free, 0x00121809u, 1, groups_2);
	vcMultiSubObject_groups(vc_multi_sub_object) = 0u;
	bone_count = MEM32(object_data);
	if ((int32_t)bone_count > 0)
	{
		x86_call(crt_calloc, 0x00121821u, 2, bone_count, 0x40u);
		bone_matrices = g_eax;
		vcMultiSubObject_bone_matrices(vc_multi_sub_object) = bone_matrices;
	}
	hit_node_count = MEM32(object_data + 0xCu);
	if ((int32_t)hit_node_count > 0)
	{
		x86_call(crt_calloc, 0x00121839u, 2, hit_node_count, 0x40u);
		hit_matrices = g_eax;
		vcMultiSubObject_hit_matrices(vc_multi_sub_object) = hit_matrices;
	}
	group_count = MEM32(object_data + 4u);
	vcMultiSubObject_group_count(vc_multi_sub_object) = group_count;
	if ((int32_t)group_count > 0)
	{
		x86_call(crt_calloc, 0x0012185Au, 2, group_count, 0x138u);
		groups = g_eax;
		vcMultiSubObject_groups(vc_multi_sub_object) = groups;
	}
	object_entry = MEM32(object_data + 0x10u);
	MultiSubObjectRebuildMatrices(vc_multi_sub_object_handle);
	i = 0u;
	if ((int32_t)MEM32(object_data + 4u) > 0)
	{
		do
		{
			MultiSubObjectSetGroup(handle_2, i, MEM32(object_entry + 4u), MEM32(object_entry));
			j = 0u;
			if ((int32_t)MEM32(object_entry + 8u) > 0)
			{
				element_ptr = object_entry + 0xCu;
				do
				{
					MultiSubObjectSetElement(handle_2, i, j, MEM32(element_ptr));
					j++;
					element_ptr += 4u;
				} while ((int32_t)j < (int32_t)MEM32(object_entry + 8u));
				object_data = object_data_2;
			}
			i++;
			object_entry += 0x2Cu;
		} while ((int32_t)i < (int32_t)MEM32(object_data + 4u));
	}
	vc_multi_sub_object_handle_2 = handle_2;
	MultiSubObjectCollectElementIds(vc_multi_sub_object_handle_2);
	MultiSubObjectUpdateBounds(vc_multi_sub_object_handle_2);
}

/* Resolves the object's cache data and loops over the child count at +0x290 calling ObjectSetNodeEnabled
   with a zero argument for each index, removing the sub-object's children. */
void MultiSubObjectRemoveChildren(uint32_t handle)
{
	uint32_t i = 0, vc_class = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle == vcObjectCacheHandle)
	{
		vc_multi_sub_object = vcObjectCacheData;
		i = 0u;
		if (vcMultiSubObject_aim_node_count(vc_multi_sub_object) > 0)
		{
			do
			{
				ObjectSetNodeEnabled(vc_multi_sub_object_handle, i, 0u);
				i++;
			} while ((int32_t)i < vcMultiSubObject_aim_node_count(vc_multi_sub_object));
		}
		return;
	}
	if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
	{
		vc_multi_sub_object = 0u;
		i = 0u;
		if (vcMultiSubObject_aim_node_count(vc_multi_sub_object) > 0)
		{
			do
			{
				ObjectSetNodeEnabled(vc_multi_sub_object_handle, i, 0u);
				i++;
			} while ((int32_t)i < vcMultiSubObject_aim_node_count(vc_multi_sub_object));
		}
		return;
	}
	vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
	vcObjectCacheHandle = vc_multi_sub_object_handle;
	vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_multi_sub_object;
	i = 0u;
	if (vcMultiSubObject_aim_node_count(vc_multi_sub_object) > 0)
	{
		do
		{
			ObjectSetNodeEnabled(vc_multi_sub_object_handle, i, 0u);
			i++;
		} while ((int32_t)i < vcMultiSubObject_aim_node_count(vc_multi_sub_object));
	}
}

/* Finds a free slot for the object with MotionListFindFreeSlot and, when arg1 is greater than 1, sets
   the slot's 0xA0 flags and stores arg1-1 as its count at +0x34, otherwise clearing those flags. */
void MotionListAllocateSlot(uint32_t handle, uint32_t play_count)
{
	uint32_t motion_list_entry = 0, play_count_2 = 0, vc_class = 0, vc_multi_sub_object_handle = 0;

	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle && vc_multi_sub_object_handle != 0u && (vc_multi_sub_object_handle & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
		vcObjectCacheHandle = vc_multi_sub_object_handle;
		vcObjectCacheData = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	motion_list_entry = MotionListFindFreeSlot(vc_multi_sub_object_handle);
	play_count_2 = play_count;
	if (play_count_2 <= 1u)
	{
		MotionListEntry_flags(motion_list_entry) &= ~0xA0u;
		return;
	}
	MotionListEntry_flags(motion_list_entry) |= 0xA0u;
	MotionListEntry_loops(motion_list_entry) = play_count_2 - 1u;
}

/* The copy callback of vcMultiSubObject: gives the new one the other's main object
   (MultiSubObjectAssign), its nodes and each element that differs (MultiSubObjectSetElement), clears its
   references, rebuilds its matrices and copies the scene object. Hands back the new record. */
uint32_t vcMultiSubObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t element_handle = 0, element_offset = 0, group_offset = 0, groups = 0, i = 0, j = 0, object_data = 0, result = 0, vc_class = 0, vc_multi_sub_object = 0, vc_multi_sub_object_3 = 0, vc_multi_sub_object_handle = 0;
	uint32_t stack = 0, i_2 = 0, handle_2 = 0;

	handle_2 = handle;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object_3 = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_multi_sub_object_3;
			stack = vc_multi_sub_object_3;
		}
		object_data = stack;
	}
	else
	{
		object_data = vcObjectCacheData;
		stack = object_data;
	}
	vc_multi_sub_object = source;
	vcMultiSubObject_hit_radius(object_data) = vcMultiSubObject_hit_radius(vc_multi_sub_object);
	MultiSubObjectAssign(vc_multi_sub_object_handle, vcMultiSubObject_main_object(vc_multi_sub_object));
	ObjectSetNodeArray(vc_multi_sub_object_handle, vcMultiSubObject_aim_node_count(vc_multi_sub_object), vc_multi_sub_object + 0x294u);
	i = 0u;
	i_2 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) > 0)
	{
		group_offset = 0u;
		do
		{
			groups = vcMultiSubObject_groups(vc_multi_sub_object);
			j = 0u;
			if ((int32_t)MEM32(group_offset + groups + 8u) > 0)
			{
				element_offset = 0u;
				do
				{
					element_handle = MaterialInstance_material(groups + 0x10u + group_offset + element_offset);
					if (MEM32(MEM32(stack + 0xCCu) + group_offset + element_offset + 0x10u) != element_handle)
					{
						MultiSubObjectSetElement(handle_2, i, j, element_handle);
						i = i_2;
					}
					groups = vcMultiSubObject_groups(vc_multi_sub_object);
					element_offset += 0x24u;
					j++;
				} while ((int32_t)j < (int32_t)MEM32(group_offset + groups + 8u));
				vc_multi_sub_object_handle = handle_2;
			}
			group_offset += 0x138u;
			i++;
			i_2 = i;
		} while ((int32_t)i < vcMultiSubObject_group_count(vc_multi_sub_object));
		object_data = stack;
	}
	vcMultiSubObject_taken_lights(object_data)[0] = 0u;
	vcMultiSubObject_taken_lights(object_data)[1] = 0u;
	vcMultiSubObject_taken_lights(object_data)[2] = 0u;
	vcMultiSubObject_lights(object_data)[0] = 0u;
	vcMultiSubObject_lights(object_data)[1] = 0u;
	vcMultiSubObject_lights(object_data)[2] = 0u;
	MultiSubObjectRebuildMatrices(vc_multi_sub_object_handle);
	vcSceneObjectCopy(vc_multi_sub_object_handle, vc_multi_sub_object);
	result = object_data;
	return result;
}

/* The load callback of vcMultiSubObject (version 7 or later, else 0): reads a triple, a matrix and a
   word (and, before version 8, a box), loads its main object (vcObjectLoad, MultiSubObjectAssign),
   rebuilds its matrices and bounds (MultiSubObjectRebuildMatrices, MultiSubObjectUpdateBounds) and sets
   its transform. Hands back 1. */
uint32_t vcMultiSubObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t multi_sub_object)
{
	uint32_t box_in = 0, box_out = 0, file_2 = 0, frame = 0, object_handle = 0, object_handle_2 = 0, position = 0, result = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0, version_2 = 0;
	uint32_t handle_2 = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	handle_2 = handle;
	version_2 = version;
	if (version_2 < 7u)
	{
		result = 0u;
		g_esp = g_esp + 0x18u;
		return result;
	}
	vc_multi_sub_object = multi_sub_object;
	file_2 = file;
	position = vc_multi_sub_object + 0x24u;
	FileReadTriples(file_2, position, 1u);
	FileReadMatrix(file_2, vc_multi_sub_object);
	vcFileReadU32(file_2, vc_multi_sub_object + 0xC0u);
	if (version_2 < 8u)
		FileReadBox(file_2, frame);
	object_handle_2 = vcObjectLoad(file_2);
	object_handle = object_handle_2;
	if (object_handle == 0u)
	{
		g_esp = g_esp + 0x18u;
		return object_handle_2;
	}
	vc_multi_sub_object_handle = handle_2;
	MultiSubObjectAssign(vc_multi_sub_object_handle, object_handle);
	vcObjectRelease(object_handle);
	MultiSubObjectRebuildMatrices(vc_multi_sub_object_handle);
	MultiSubObjectUpdateBounds(vc_multi_sub_object_handle);
	box_out = vc_multi_sub_object + 0x60u;
	box_in = box_out;
	y = x87_round((double)Vector3_y(box_in) * x87_float(0x3FE00000u));
	t1 = x87_round((double)Vector3_z(box_in) * x87_float(0x3FE00000u));
	Vector3_x(box_out) = (float)x87_round((double)Vector3_x(box_in) * x87_float(0x3FE00000u));
	Vector3_y(box_out) = (float)y;
	Vector3_z(box_out) = (float)t1;
	box_out = vc_multi_sub_object + 0x6Cu;
	box_in = box_out;
	y = x87_round((double)Vector3_y(box_in) * x87_float(0x3FE00000u));
	t2 = x87_round((double)Vector3_z(box_in) * x87_float(0x3FE00000u));
	Vector3_x(box_out) = (float)x87_round((double)Vector3_x(box_in) * x87_float(0x3FE00000u));
	Vector3_y(box_out) = (float)y;
	Vector3_z(box_out) = (float)t2;
	box_out = vc_multi_sub_object + 0x78u;
	box_in = box_out;
	y = x87_round((double)Vector3_y(box_in) * x87_float(0x3FA00000u));
	t3 = x87_round((double)Vector3_z(box_in) * x87_float(0x3FA00000u));
	Vector3_x(box_out) = (float)x87_round((double)Vector3_x(box_in) * x87_float(0x3FA00000u));
	Vector3_y(box_out) = (float)y;
	Vector3_z(box_out) = (float)t3;
	box_out = vc_multi_sub_object + 0x84u;
	box_in = box_out;
	y = x87_round((double)Vector3_y(box_in) * x87_float(0x3FA00000u));
	t4 = x87_round((double)Vector3_z(box_in) * x87_float(0x3FA00000u));
	Vector3_x(box_out) = (float)x87_round((double)Vector3_x(box_in) * x87_float(0x3FA00000u));
	Vector3_y(box_out) = (float)y;
	Vector3_z(box_out) = (float)t4;
	SceneObjectSetTransform(vc_multi_sub_object_handle, vc_multi_sub_object, position);
	result = 1u;
	g_esp = g_esp + 0x18u;
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4[9];
	uint32_t at_28;
	uint8_t gap_2C[36];
	uint32_t at_50;
	uint8_t gap_54[4];
	uint32_t at_58[6];
	uint8_t gap_70[4];
	uint32_t at_74;
	uint8_t gap_78[4];
	uint32_t at_7C;
} vcMultiSubObject_Register_Locals;

/* Registers the vcMultiSubObject class (class 0xC, version 8) with its callbacks and the scene functions
   of its type (collision traces of sub-objects, the transform of a node). */
void vcMultiSubObject_Register(void)
{
	vcMultiSubObject_Register_Locals *local = NULL;
	uint32_t class_record = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcMultiSubObject_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame + 0x28u, 0u, 0x17u);
	x86_rep_movs8(frame + 0x2Cu, VcMultiSubObjectText_VA, 0x11u);
	class_record = frame + 0x28u;
	local->at_58[0] = 4u;
	local->at_58[3] = vcMultiSubObject_Collect_VA;
	local->at_7C = vcMultiSubObject_GetSize_VA;
	local->at_58[1] = vcMultiSubObject_Create_VA;
	local->at_74 = vcMultiSubObject_Copy_VA;
	local->at_58[2] = vcMultiSubObject_Destroy_VA;
	local->at_58[4] = vcMultiSubObject_Load_VA;
	local->at_58[5] = vcMultiSubObject_Reload_VA;
	local->at_28 = 0xCu;
	local->at_50 = 8u;
	vcRegisterClass(class_record, 0x100u);
	x86_rep_stos32(frame, 0u, 0xAu);
	local->at_4[7] = ObjectCacheGetData_VA;
	local->at_4[1] = ObjectDrawFade_VA;
	local->at_4[3] = vcMultiSubObjectTakeLight_VA;
	local->at_4[4] = vcMultiSubObjectGetLights_VA;
	local->at_4[5] = vcMultiSubObjectGetLights_VA;
	local->at_4[6] = vcMultiSubObjectRayHit_VA;
	local->at_4[2] = vcMultiSubObjectSweepHit_VA;
	local->at_4[8] = ObjectGetBoneWorldTransformThunk_VA;
	local->at_4[0] = ObjectSetFlags_VA;
	vcSceneObjectRegisterType(0xCu, frame);
	g_esp = g_esp + 0x84u;
}

/* Finds the object named by arg0 with vcObjectGet(0xA), creates a 0xC object with vcObjectCreate, copies
   its name with vcObjectGetName/vcObjectSetName, assigns its sub-objects through MultiSubObjectAssign,
   releases the source and returns the new object via p_eax after MultiSubObjectRebuildMatrices and
   SceneObjectSetTransform. */
uint32_t vcMultiSubObjectCreateByName(uint32_t name)
{
	uint32_t name_2 = 0, object_data = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, object_name = 0, vc_class = 0;

	name_2 = name;
	object_handle = vcObjectGet(0xAu, name_2);
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
		return object_handle;
	object_handle = vcObjectCreate(0xCu);
	object_handle_3 = object_handle;
	object_name = vcObjectGetName(object_handle_2);
	vcObjectSetName(object_handle_3, object_name);
	MultiSubObjectAssign(object_handle_3, object_handle_2);
	vcObjectRelease(object_handle_2);
	if (object_handle_3 != vcObjectCacheHandle)
	{
		if (object_handle_3 == 0u || (object_handle_3 & ~0xFFFFFFu) != 0u)
			object_data = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_3 >> 16);
			vcObjectCacheHandle = object_handle_3;
			object_data = MEM32((object_handle_3 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = object_data;
		}
	}
	else
		object_data = vcObjectCacheData;
	MultiSubObjectRebuildMatrices(object_handle_3);
	MultiSubObjectUpdateBounds(object_handle_3);
	SceneObjectSetTransform(object_handle_3, object_data, object_data + 0x24u);
	return object_handle_3;
}

/* ORs arg2 with the result of vcObjectCollectChanged on the child object held at arg1+0xBC, accumulating
   a changed flag. */
uint32_t MultiSubObjectCollectChanged(uint32_t multi_sub_object, uint32_t changed, uint32_t list)
{
	uint32_t changed_bits = 0, main_object = 0;

	main_object = vcMultiSubObject_main_object(multi_sub_object);
	changed_bits = vcObjectCollectChanged(main_object, list);
	changed_bits |= changed;
	return changed_bits;
}

/* Frees the two pointers of the sub-object record at index arg1 (stride 0x138 at arg0+0xCC+0x130) with
   crt_free and clears them. */
void MultiSubObjectFreeEntry(uint32_t object, uint32_t index)
{
	uint32_t group_buffers_ptr = 0;

	group_buffers_ptr = index * 0x138u + vcMultiSubObject_groups(object) + 0x130u;
	x86_call(crt_free, 0x00140794u, 1, MEM32(group_buffers_ptr));
	x86_call(crt_free, 0x0014079Du, 1, MEM32(group_buffers_ptr + 4u));
	MEM32(group_buffers_ptr) = 0u;
	MEM32(group_buffers_ptr + 4u) = 0u;
}

void vcMultiSubObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Create(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Destroy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObject_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObject_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneGraphCollectValidObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneGraphCollectValidObjects(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionListRemoveAt_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MotionListRemoveAt(g_ecx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionListInsertAt_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MotionListInsertAt(g_eax, g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void QuaternionToMatrix_entry(void)
{
	QuaternionToMatrix(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}

void vcMultiSubObject_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObjectGetLights_entry(void)
{
	g_eax = vcMultiSubObjectGetLights(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcMultiSubObjectTakeLight_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObjectTakeLight(ARG32(0), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectUpdateHitMatrices_entry(void)
{
	g_eax = ObjectUpdateHitMatrices(g_esi);
	g_esp += 4u;
}

void vcMultiSubObjectRayHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObjectRayHit(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObjectSweepHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObjectSweepHit(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSetFlags_entry(void)
{
	g_eax = ObjectSetFlags(ARG32(0));
	g_esp += 4u;
}

void MultiSubObjectCollectElementIds_entry(void)
{
	MultiSubObjectCollectElementIds(ARG32(0));
	g_esp += 4u;
}

void MultiSubObjectSetGroup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MultiSubObjectSetGroup(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectSetElement_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MultiSubObjectSetElement(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectUpdateBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MultiSubObjectUpdateBounds(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSetNodeArray_entry(void)
{
	g_eax = ObjectSetNodeArray(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectSetNodePosition_entry(void)
{
	g_eax = ObjectSetNodePosition(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectSetNodeEnabled_entry(void)
{
	g_eax = ObjectSetNodeEnabled(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectFindChildIndex_entry(void)
{
	g_eax = ObjectFindChildIndex(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectFindEmbeddedChildIndex_entry(void)
{
	g_eax = ObjectFindEmbeddedChildIndex(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectFindGroupByBoneName_entry(void)
{
	g_eax = ObjectFindGroupByBoneName(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectGetBoneWorldTransform_entry(void)
{
	g_eax = ObjectGetBoneWorldTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void ObjectGetBoneTransform_entry(void)
{
	g_eax = ObjectGetBoneTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void ObjectSetBoneTransform_entry(void)
{
	g_eax = ObjectSetBoneTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void SceneObjectGetAttachedTransform_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SceneObjectGetAttachedTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ObjectGetAttachPointBone_entry(void)
{
	g_eax = ObjectGetAttachPointBone(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectGetAttachPointBox_entry(void)
{
	ObjectGetAttachPointBox(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectFadeIn_entry(void)
{
	ObjectFadeIn(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectStopFade_entry(void)
{
	g_eax = ObjectStopFade(ARG32(0));
	g_esp += 4u;
}

void TransformTrackSamplerInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = TransformTrackSamplerInit(g_eax, g_ecx, g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TransformTrackSample_entry(void)
{
	TransformTrackSample(g_edx, g_esi, ARG32(0));
	g_esp += 4u;
}

void TransformStateBlend_entry(void)
{
	TransformStateBlend(g_eax, g_edx, g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AnimationKeyframeInterpolate_entry(void)
{
	g_eax = AnimationKeyframeInterpolate(g_edx, g_esi, ARG32(0));
	g_esp += 4u;
}

void MeshUpdateSkinning_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MeshUpdateSkinning(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectRebuildMatrices_entry(void)
{
	MultiSubObjectRebuildMatrices(ARG32(0));
	g_esp += 4u;
}

void MotionListCreateEntry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionListCreateEntry(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionListResetState_entry(void)
{
	MotionListResetState(ARG32(0));
	g_esp += 4u;
}

void ObjectMotionStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectMotionStart(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionListCreateEntryPlayOnce_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionListCreateEntryPlayOnce(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectMotionStartPlayOnce_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectMotionStartPlayOnce(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionListAdd_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionListAdd(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MotionListFindFreeSlot_entry(void)
{
	g_eax = MotionListFindFreeSlot(ARG32(0));
	g_esp += 4u;
}

void MotionListFindActiveIndex_entry(void)
{
	g_eax = MotionListFindActiveIndex(ARG32(0));
	g_esp += 4u;
}

void MotionListFindByMotion_entry(void)
{
	g_eax = MotionListFindByMotion(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MotionListClear_entry(void)
{
	g_eax = MotionListClear(ARG32(0));
	g_esp += 4u;
}

void MotionListClearFirstPriority_entry(void)
{
	g_eax = MotionListClearFirstPriority(ARG32(0));
	g_esp += 4u;
}

void MotionEntrySwitchMotion_entry(void)
{
	g_eax = MotionEntrySwitchMotion(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectCacheSetHandle_entry(void)
{
	g_eax = ObjectCacheSetHandle(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MotionListUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionListUpdate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LinkedObjectUnload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LinkedObjectUnload(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGetBoneWorldTransformThunk_entry(void)
{
	g_eax = ObjectGetBoneWorldTransformThunk(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void ObjectDrawFade_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectDrawFade(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectAssign_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MultiSubObjectAssign(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectRemoveChildren_entry(void)
{
	MultiSubObjectRemoveChildren(ARG32(0));
	g_esp += 4u;
}

void MotionListAllocateSlot_entry(void)
{
	MotionListAllocateSlot(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcMultiSubObject_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObject_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObject_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcMultiSubObject_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObjectCreateByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObjectCreateByName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectCollectChanged_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MultiSubObjectCollectChanged(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MultiSubObjectFreeEntry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MultiSubObjectFreeEntry(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
