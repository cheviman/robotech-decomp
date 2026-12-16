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
uint32_t vcMultiSubObject_Create(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, esi = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0011D25Du, 2, 1u, 0x6C0u);
	eax = g_eax;
	esi = eax;
	vcSceneObjectInit(handle_2, esi, 0x14u);
	return esi;
}

/* The destroy callback of vcMultiSubObject: lets go of the object and the elements of each of its groups
   (count at +0xC8, 0x138 bytes each at +0xCC) and frees their entries, then takes it out of the scene,
   lets go of its main object (+0xBC) and the objects it refers to, and frees the record. */
uint32_t vcMultiSubObject_Destroy(uint32_t edx, uint32_t handle, uint32_t multi_sub_object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx_2 = 0, esi = 0, i = 0, i_2 = 0, j = 0, vc_multi_sub_object = 0;
	uint32_t i_3 = 0, handle_2 = 0;

	handle_2 = handle;
	vc_multi_sub_object = multi_sub_object;
	esi = vcMultiSubObject_groups(vc_multi_sub_object);
	i_2 = 0u;
	i_3 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) > 0)
	{
		do
		{
			eax = MEM32(esi);
			if (eax != 0u)
			{
				vcObjectRelease(eax);
				j = 0u;
				if ((int32_t)MEM32(esi + 8u) > 0)
				{
					ebx = esi + 0x10u;
					do
					{
						vcObjectRelease(MEM32(ebx));
						ebx += 0x24u;
						j++;
					} while ((int32_t)j < (int32_t)MEM32(esi + 8u));
					i_2 = i_3;
				}
				edx = MultiSubObjectFreeEntry(vc_multi_sub_object, i_2);
			}
			esi += 0x138u;
			i_2++;
			i_3 = i_2;
		} while ((int32_t)i_2 < vcMultiSubObject_group_count(vc_multi_sub_object));
	}
	g_edx = edx;
	x86_call(crt_free, 0x0011D305u, 1, vcMultiSubObject_bone_matrices(vc_multi_sub_object));
	edx_2 = vcMultiSubObject_hit_matrices(vc_multi_sub_object);
	g_edx = edx_2;
	x86_call(crt_free, 0x0011D311u, 1, edx_2);
	edx_2 = g_edx;
	g_edx = edx_2;
	x86_call(crt_free, 0x0011D31Du, 1, vcMultiSubObject_groups(vc_multi_sub_object));
	vcObjectRelease(vcMultiSubObject_main_object(vc_multi_sub_object));
	edx_2 = handle_2;
	vcSceneObjectRemove(edx_2, vc_multi_sub_object);
	i = 0u;
	edi = vc_multi_sub_object + 0xE4u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		edi += 4u;
		i++;
	} while ((int32_t)i < 3);
	i = 0u;
	edi = vc_multi_sub_object + 0xD8u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		edi += 4u;
		i++;
	} while ((int32_t)i < 3);
	g_edx = edx_2;
	x86_call(crt_free, 0x0011D37Eu, 1, vc_multi_sub_object);
	eax = g_eax;
	return eax;
}

/* The collect callback of vcMultiSubObject: collects its main object (+0xBC) and the object and every
   element of each group (vcObjectCollectChanged) and hands back the changed bits it was given with
   theirs. */
uint32_t vcMultiSubObject_Collect(uint32_t multi_sub_object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, eax = 0, ebp = 0, ebx = 0, esi = 0, i = 0, vc_multi_sub_object = 0;
	uint32_t stack_1FFFF8 = 0, multi_sub_object_2 = 0;

	multi_sub_object_2 = multi_sub_object;
	vc_multi_sub_object = multi_sub_object;
	esi = vcMultiSubObject_groups(vc_multi_sub_object);
	changed_2 = vcObjectCollectChanged(vcMultiSubObject_main_object(vc_multi_sub_object), list);
	ebp = changed | changed_2;
	stack_1FFFF8 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) <= 0)
		return ebp;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(esi), list);
		ebp |= changed_2;
		i = 0u;
		if ((int32_t)MEM32(esi + 8u) > 0)
		{
			ebx = esi + 0x10u;
			do
			{
				changed_2 = vcObjectCollectChanged(MEM32(ebx), list);
				ebp |= changed_2;
				i++;
				ebx += 0x24u;
			} while ((int32_t)i < (int32_t)MEM32(esi + 8u));
			vc_multi_sub_object = multi_sub_object_2;
		}
		eax = stack_1FFFF8 + 1u;
		esi += 0x138u;
		stack_1FFFF8 = eax;
	} while ((int32_t)eax < vcMultiSubObject_group_count(vc_multi_sub_object));
	return ebp;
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
	uint32_t at_0;
	uint32_t at_4;
} SceneGraphCollectValidObjects_Locals;

/* When bit 2 of the byte at esi+0x90 is clear, filters the valid objects of the arrays at esi+0xD8 and
   esi+0xE4 with ObjectArrayFilterValidObjects and collects them with
   SceneGraphCollectObjectsWithTransform, returning the number collected. */
uint32_t SceneGraphCollectValidObjects(uint32_t vc_scene_object, uint32_t query_box, uint32_t query_sphere)
{
	SceneGraphCollectValidObjects_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, frame = 0, sphere = 0, surviving_count = 0, surviving_count_2 = 0;
	uint32_t query_sphere_2 = 0, query_box_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (SceneGraphCollectValidObjects_Locals *)XBOX_PTR(frame);
	query_box_2 = query_box;
	query_sphere_2 = query_sphere;
	eax = 0u;
	local->at_0 = 0u;
	local->at_4 = 0u;
	if ((MEM8(vcSceneObject_flags_VA(vc_scene_object)) & 2u) == 0u)
	{
		sphere = query_sphere;
		ebx = vc_scene_object + 0xD8u;
		surviving_count = ObjectArrayFilterValidObjects(3u, ebx, sphere);
		ebp = vc_scene_object + 0xE4u;
		surviving_count_2 = surviving_count;
		surviving_count = ObjectArrayFilterValidObjects(3u, ebp, query_sphere_2);
		eax = SceneGraphCollectObjectsWithTransform(vc_scene_object, vc_scene_object + 0x24u, query_box_2, query_sphere_2, 3u - surviving_count_2, vc_scene_object + surviving_count_2 * 4u + 0xD8u, 3u - surviving_count, vc_scene_object + surviving_count * 4u + 0xE4u, surviving_count_2, ebx, surviving_count, ebp, 1u, frame + 4u, frame);
	}
	g_esp = g_esp + 8u;
	return eax;
}

/* Removes the entry at index ecx from the motion list whose count is at esi+0xF4 and whose 0x44-byte
   entries start at esi+0xF8, memmoving the following entries down and decrementing the count. */
void MotionListRemoveAt(uint32_t ecx, uint32_t esi)
{
	uint32_t eax = 0;

	eax = MEM32(esi + 0xF4u);
	if ((int32_t)eax <= (int32_t)ecx)
		return;
	eax = eax - ecx - 1u;
	if ((int32_t)eax > 0)
	{
		ecx = ecx * 0x44u + esi;
		x86_call(crt_memmove, 0x0011D53Du, 3, ecx + 0xF8u, ecx + 0x13Cu, eax * 0x44u);
	}
	MEM32(esi + 0xF4u) = MEM32(esi + 0xF4u) - 1u;
}

/* Inserts a zeroed motion entry at index eax in the motion list at ebx+0xF8 (memmoving the following
   0x44-byte entries up and incrementing the count at ebx+0xF4, capped at 6). */
void MotionListInsertAt(uint32_t eax, uint32_t ebx)
{
	uint32_t eax_2 = 0, ecx = 0, esi = 0;

	esi = eax;
	eax_2 = MEM32(ebx + 0xF4u);
	if ((int32_t)eax_2 >= 5)
		eax_2 = 5u;
	eax_2 -= esi;
	if ((int32_t)eax_2 > 0)
	{
		ecx = esi * 0x44u + ebx;
		x86_call(crt_memmove, 0x0011D588u, 3, ecx + 0x13Cu, ecx + 0xF8u, eax_2 * 0x44u);
	}
	x86_rep_stos32(esi * 0x44u + ebx + 0xF8u, 0u, 0x11u);
	eax_2 = MEM32(ebx + 0xF4u);
	if ((int32_t)eax_2 < 6)
		MEM32(ebx + 0xF4u) = eax_2 + 1u;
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
	uint32_t ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, groups = 0, i = 0, main_object = 0, size = 0, vc_multi_sub = 0, vc_multi_sub_object = 0;
	uint32_t stack = 0, stack_1FFFFC = 0;

	vc_multi_sub_object = multi_sub_object;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != vcObjectCacheHandle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
			return 0u;
		vcObjectCacheHandle = main_object;
		vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
		vcObjectCacheData = vc_multi_sub;
	}
	else
		vc_multi_sub = vcObjectCacheData;
	ebx = 0u;
	if (vc_multi_sub == 0u)
		return 0u;
	esi = what;
	edi = (((uint32_t)vcMultiSub_hit_node_count(vc_multi_sub) + vcMultiSub_raw_count(vc_multi_sub) + 0x1Bu) << 6) + vcMultiSubObject_group_count(vc_multi_sub_object) * 0x138u;
	if (esi == ebx)
		return edi;
	size = vcObjectGetSize(vcMultiSubObject_main_object(vc_multi_sub_object), esi);
	edi += size;
	stack = ebx;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) <= (int32_t)ebx)
		return edi;
	groups = vcMultiSubObject_groups(vc_multi_sub_object);
	for (;;)
	{
		size = vcObjectGetSize(MEM32(ebx + groups), esi);
		edi += size;
		groups = vcMultiSubObject_groups(vc_multi_sub_object);
		ecx = ebx + groups;
		i = 0u;
		stack_1FFFFC = edi;
		if ((int32_t)MEM32(ebx + groups + 8u) > 0)
		{
			edi = 0u;
			do
			{
				size = vcObjectGetSize(MEM32(edi + ecx + 0x10u), what);
				edx = stack_1FFFFC + size;
				groups = vcMultiSubObject_groups(vc_multi_sub_object);
				ecx = ebx + groups;
				stack_1FFFFC = edx;
				edi += 0x24u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(ecx + 8u));
			edi = stack_1FFFFC;
		}
		ebx += 0x138u;
		ecx = stack + 1u;
		stack = ecx;
		if (vcMultiSubObject_group_count(vc_multi_sub_object) <= (int32_t)ecx)
			break;
		esi = what;
	}
	return edi;
}

/* Resolves the handle arg0 through vcClassByType into vcObjectCacheHandle and vcObjectCacheData, writing
   the cached object's +0xD8 pointer to arg1 and returning 3. */
uint32_t vcMultiSubObjectGetLights(uint32_t handle, uint32_t fields_out)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		MEM32(fields_out) = vcObjectCacheData + 0xD8u;
		return 3u;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(fields_out) = 0xD8u;
		return 3u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(fields_out) = vc_object_cache_data + 0xD8u;
	return 3u;
}

/* Resolves the handles arg3 and arg0 through vcClassByType, and if the object for arg3 has bit 1 at
   +0x2C and the object for arg0 lacks bit 2 at +0x90, adds arg3 to arg0's three-slot reference array at
   +0xE4 via vcObjectAddRef. */
uint32_t vcMultiSubObjectTakeLight(uint32_t handle, uint32_t reference_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, i = 0, reference_handle_2 = 0, vc_class = 0;

	reference_handle_2 = reference_handle;
	esi = vcObjectCacheHandle;
	if (reference_handle_2 != esi)
	{
		if (reference_handle_2 == 0u || (reference_handle_2 & ~0xFFFFFFu) != 0u)
		{
			ecx = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			vc_class = vcClassByType(reference_handle_2 >> 16);
			esi = reference_handle_2;
			vcObjectCacheHandle = esi;
			ecx = MEM32((reference_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ecx;
			edi = ecx;
		}
	}
	else
	{
		ecx = vcObjectCacheData;
		edi = ecx;
	}
	eax = handle;
	if (eax != esi)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = ecx;
	if (edi == 0u || (MEM8(edi + 0x2Cu) & 1u) == 0u || (MEM8(ebx + 0x90u) & 2u) != 0u)
		return eax;
	i = 0u;
	ecx = ebx + 0xE4u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == reference_handle_2)
			return eax;
		if (eax == 0u)
			break;
		i++;
		ecx += 4u;
		if ((int32_t)i >= 3)
			return eax;
	}
	eax = vcObjectAddRef(reference_handle_2);
	MEM32(ebx + i * 4u + 0xE4u) = eax;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	float at_4[3];
	uint32_t at_10;
	float at_14[3];
	uint32_t at_20;
	float at_24[3];
	uint32_t at_30;
	float position[3];
	uint32_t at_40;
} ObjectUpdateHitMatrices_Locals;

/* Resolves the object handle at esi+0xBC through vcObjectCacheHandle/vcClassByType and, when the dirty
   bit 4 of esi+0xC0 is set, recomputes the object's per-bone matrices with MatrixMultiply4x4 (using the
   cached transforms at esi+0xD0 and the matrix at esi), then clears that bit. */
uint32_t ObjectUpdateHitMatrices(uint32_t object)
{
	ObjectUpdateHitMatrices_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edi = 0, frame = 0, i = 0;
	float position = 0, position_2 = 0, position_3 = 0, rotation = 0, rotation_2 = 0, rotation_3 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (ObjectUpdateHitMatrices_Locals *)XBOX_PTR(frame);
	eax = vcMultiSubObject_main_object(object);
	i = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == i || (eax & ~0xFFFFFFu) != 0u)
			local->at_0 = i;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			local->at_0 = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		local->at_0 = eax;
	}
	if ((MEM8(vcMultiSubObject_object_flags_VA(object)) & 4u) == 0u)
	{
		g_esp = g_esp + 0x84u;
		return eax;
	}
	rotation = vcSceneObject_rotation(object)[3];
	rotation_2 = vcSceneObject_rotation(object)[6];
	local->at_4[0] = vcSceneObject_rotation(object)[0];
	rotation_3 = vcSceneObject_rotation(object)[1];
	local->at_4[1] = rotation;
	rotation = vcSceneObject_rotation(object)[4];
	local->at_4[2] = rotation_2;
	rotation_2 = vcSceneObject_rotation(object)[7];
	local->at_14[0] = rotation_3;
	rotation_3 = vcSceneObject_rotation(object)[2];
	local->at_14[1] = rotation;
	rotation = vcSceneObject_rotation(object)[5];
	local->at_14[2] = rotation_2;
	rotation_2 = vcSceneObject_rotation(object)[8];
	ebx = vcMultiSubObject_hit_matrices(object);
	local->at_24[0] = rotation_3;
	position = vcSceneObject_position(object)[0];
	local->at_24[1] = rotation;
	position_2 = vcSceneObject_position(object)[1];
	local->at_24[2] = rotation_2;
	position_3 = vcSceneObject_position(object)[2];
	edi = local->at_0;
	local->at_10 = 0u;
	local->at_20 = 0u;
	local->at_30 = 0u;
	local->position[0] = position;
	local->position[1] = position_2;
	local->position[2] = position_3;
	local->at_40 = 0x3F800000u;
	if ((int32_t)MEM32(edi + 0xCu) <= (int32_t)i)
	{
		eax = vcMultiSubObject_object_flags(object) & ~4u;
		vcMultiSubObject_object_flags(object) = eax;
		g_esp = g_esp + 0x84u;
		return eax;
	}
	edi += 0x1858u;
	do
	{
		eax = MEM32(edi - 0x20u);
		if (eax != 0xFFFFFFFFu)
		{
			MatrixMultiply4x4(frame + 0x44u, (eax << 6) + vcMultiSubObject_bone_matrices(object), frame + 4u);
			MatrixMultiply4x4(ebx, edi, frame + 0x44u);
		}
		else
			MatrixMultiply4x4(ebx, edi, frame + 4u);
		i++;
		edi += 0x80u;
		ebx += 0x40u;
	} while ((int32_t)i < (int32_t)MEM32(local->at_0 + 0xCu));
	eax = vcMultiSubObject_object_flags(object) & ~4u;
	vcMultiSubObject_object_flags(object) = eax;
	g_esp = g_esp + 0x84u;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
	float at_C[9];
} vcMultiSubObjectRayHit_Locals;

/* Resolves the object through vcObjectCacheHandle, gets its sub-object list with
   ObjectUpdateHitMatrices, and for each sub-object passes its transform matrices to
   RayIntersectTransformedBox, returning the first hit result. */
uint32_t vcMultiSubObjectRayHit(uint32_t handle, uint32_t ray, uint8_t arg2, uint32_t hit)
{
	vcMultiSubObjectRayHit_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, frame = 0, main_object = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0;
	uint32_t stack = 0, hit_2 = 0, saved_arg2 = 0, ray_3 = 0, handle_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (vcMultiSubObjectRayHit_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	ray_3 = ray;
	saved_arg2 = arg2;
	hit_2 = hit;
	ecx = vcObjectCacheHandle;
	vc_multi_sub_object_handle = handle;
	edi = 0u;
	if (vc_multi_sub_object_handle != ecx)
	{
		if (vc_multi_sub_object_handle == edi || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			ebx = vcObjectCacheData;
			vc_multi_sub_object = 0u;
		}
		else
		{
			ecx = vc_multi_sub_object_handle;
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			vcObjectCacheHandle = ecx;
			ebx = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ebx;
			vc_multi_sub_object = ebx;
		}
	}
	else
	{
		ebx = vcObjectCacheData;
		vc_multi_sub_object = ebx;
	}
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != ecx)
	{
		if (main_object == edi || (main_object & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			ebx = vc_multi_sub;
		}
	}
	eax = ObjectUpdateHitMatrices(vc_multi_sub_object);
	stack = edi;
	if ((int32_t)MEM32(ebx + 0xCu) <= (int32_t)edi)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	ebp = ebx + 0x1840u;
	do
	{
		local->at_C[0] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object));
		local->at_C[1] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x10u);
		local->at_C[2] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x20u);
		local->at_C[3] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 4u);
		local->at_C[4] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x14u);
		local->at_C[5] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x24u);
		local->at_C[6] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 8u);
		local->at_C[7] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x18u);
		local->at_C[8] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x28u);
		local->at_0[0] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x30u);
		local->at_0[1] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x34u);
		local->at_0[2] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object) + 0x38u);
		eax = RayIntersectTransformedBox(ebp, frame + 0xCu, frame, handle_2, ray_3, hit_2);
		if (eax != 0u && (saved_arg2 & 1u) != 0u)
			break;
		eax = stack + 1u;
		edi += 0x40u;
		ebp += 0x80u;
		stack = eax;
	} while ((int32_t)eax < (int32_t)MEM32(ebx + 0xCu));
	g_esp = g_esp + 0x30u;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
	float at_C[3];
	float hit_radius;
	float at_1C[9];
} vcMultiSubObjectSweepHit_Locals;

/* Resolves the object through vcObjectCacheHandle, gets its sub-object list with
   ObjectUpdateHitMatrices, and either calls SphereSweepAgainstBox per sub-object (when the object's
   value at +0xC4 is not greater than zero) or SphereSweepAgainstSphere on the object itself. */
uint32_t vcMultiSubObjectSweepHit(uint32_t handle, uint32_t trace)
{
	vcMultiSubObjectSweepHit_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, frame = 0, main_object = 0, scene_sweep = 0, scene_sweep_4 = 0, vc_class = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_handle = 0;
	uint32_t stack = 0, stack_48 = 0, trace_2 = 0, handle_2 = 0;
	float position = 0, position_3 = 0;
	double hit_radius = 0, t1 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (vcMultiSubObjectSweepHit_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	trace_2 = trace;
	edx = vcObjectCacheHandle;
	vc_multi_sub_object_handle = handle;
	edi = 0u;
	if (vc_multi_sub_object_handle != edx)
	{
		if (vc_multi_sub_object_handle == edi || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_multi_sub_object = vcObjectCacheData;
			vc_multi_sub_object_2 = 0u;
		}
		else
		{
			vc_class = vcClassByType(vc_multi_sub_object_handle >> 16);
			edx = vc_multi_sub_object_handle;
			vcObjectCacheHandle = edx;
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
	if (main_object != edx)
	{
		if (main_object == edi || (main_object & ~0xFFFFFFu) != 0u)
			stack_48 = edi;
		else
		{
			vcObjectCacheHandle = main_object;
			vc_multi_sub = MEM32((main_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(main_object >> 16)));
			vcObjectCacheData = vc_multi_sub;
			stack_48 = vc_multi_sub;
		}
	}
	else
		stack_48 = vc_multi_sub_object;
	eax = ObjectUpdateHitMatrices(vc_multi_sub_object_2);
	hit_radius = (double)vcMultiSubObject_hit_radius(vc_multi_sub_object_2);
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_radius, t1, 0u);
	if (!(hit_radius > t1))
	{
		ebx = stack_48;
		stack = edi;
		if ((int32_t)MEM32(ebx + 0xCu) <= (int32_t)edi)
		{
			g_esp = g_esp + 0x40u;
			return eax;
		}
		scene_sweep_4 = trace_2;
		ebx += 0x1840u;
		do
		{
			local->at_1C[0] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2));
			local->at_1C[1] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x10u);
			local->at_1C[2] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x20u);
			local->at_1C[3] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 4u);
			local->at_1C[4] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x14u);
			local->at_1C[5] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x24u);
			local->at_1C[6] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 8u);
			local->at_1C[7] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x18u);
			local->at_1C[8] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x28u);
			local->at_0[0] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x30u);
			local->at_0[1] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x34u);
			local->at_0[2] = (float)FLOAT_AT(edi + vcMultiSubObject_hit_matrices(vc_multi_sub_object_2) + 0x38u);
			SphereSweepAgainstBox(ebx, frame + 0x1Cu, frame, handle_2, scene_sweep_4, scene_sweep_4);
			eax = stack + 1u;
			edi += 0x40u;
			ebx += 0x80u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(stack_48 + 0xCu));
		g_esp = g_esp + 0x40u;
		return eax;
	}
	position = vcSceneObject_position(vc_multi_sub_object_2)[0];
	position_3 = vcSceneObject_position(vc_multi_sub_object_2)[1];
	local->hit_radius = vcMultiSubObject_hit_radius(vc_multi_sub_object_2);
	local->at_C[2] = vcSceneObject_position(vc_multi_sub_object_2)[2];
	scene_sweep = trace_2;
	local->at_C[0] = position;
	local->at_C[1] = position_3;
	eax = SphereSweepAgainstSphere(frame + 0xCu, vc_multi_sub_object_handle, scene_sweep, scene_sweep);
	g_esp = g_esp + 0x40u;
	return eax;
}

/* Resolves the object through vcObjectCacheHandle and sets bit 4 of its flags field at +0xC0, returning
   the object. */
uint32_t ObjectSetFlags(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) | 4u;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xC0u) = MEM32(0xC0u) | 4u;
		return 0u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0xC0u) = MEM32(vc_object_cache_data + 0xC0u) | 4u;
	return vc_object_cache_data;
}

/* Resolves the handle arg0 and rebuilds the object's list of unique element ids at 0x47C from every
   element object pointer in its sub-object array at 0xCC, storing the count at 0x6BC. */
void MultiSubObjectCollectElementIds(uint32_t handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, i = 0, j = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t saved_edx = 0, stack = 0, stack_200000 = 0;

	handle_2 = handle;
	esi = vcObjectCacheHandle;
	if (handle_2 != esi)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			edx = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			esi = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = esi;
			edx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = edx;
			eax = edx;
		}
	}
	else
	{
		edx = vcObjectCacheData;
		eax = edx;
	}
	vc_object_cache_handle = MEM32(eax + 0xBCu);
	if (vc_object_cache_handle != esi)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			stack_200000 = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack_200000 = vc_object_cache_data;
		}
	}
	else
		stack_200000 = edx;
	ecx = MEM32(eax + 0xCCu);
	MEM32(eax + 0x6BCu) = 0u;
	stack = 0u;
	if ((int32_t)MEM32(stack_200000 + 4u) <= 0)
		return;
	edx = ecx + 8u;
	saved_edx = edx;
	do
	{
		i = 0u;
		if ((int32_t)MEM32(edx) > 0)
		{
			ebx = edx + 8u;
			do
			{
				esi = MEM32(eax + 0x6BCu);
				j = 0u;
				if ((int32_t)esi > 0)
				{
					edi = MEM32(ebx);
					edx = eax + 0x47Cu;
					do
					{
						if (MEM32(edx) == edi)
							break;
						edx += 0x24u;
						j++;
					} while ((int32_t)j < (int32_t)MEM32(eax + 0x6BCu));
					edx = saved_edx;
				}
				if (j == esi)
				{
					MEM32(eax + esi * 9u * 4u + 0x47Cu) = MEM32(ebx);
					MEM32(eax + 0x6BCu) = MEM32(eax + 0x6BCu) + 1u;
				}
				ebx += 0x24u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(edx));
		}
		edx += 0x138u;
		ecx = stack + 1u;
		stack = ecx;
		saved_edx = edx;
	} while ((int32_t)ecx < (int32_t)MEM32(stack_200000 + 4u));
}

/* Resolves the handle arg0 and reinitializes sub-object group arg1: it vcObjectRelease's the group's
   existing element objects, stores arg3 (vcObjectAddRef'd) as the group object and arg2 as its value,
   calls MultiSubObjectFreeEntry, and sizes the element count from arg3's class via vcClassByType. */
void MultiSubObjectSetGroup(uint32_t handle, uint32_t group, uint32_t value, uint32_t object_handle)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, esi = 0, handle_2 = 0, i = 0, object_handle_2 = 0, vc_object_cache_data = 0, vc_object_cache_data_2 = 0;
	uint32_t group_2 = 0, stack = 0;

	group_2 = group;
	handle_2 = handle;
	i = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == i || (handle_2 & ~0xFFFFFFu) != 0u)
			stack = i;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack = vc_object_cache_data;
		}
	}
	else
		stack = vcObjectCacheData;
	ebp = group;
	esi = ebp * 0x138u + MEM32(stack + 0xCCu);
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	vcObjectRelease(MEM32(esi));
	MEM32(esi) = object_handle_2;
	MultiSubObjectFreeEntry(stack, ebp);
	if ((int32_t)i < (int32_t)MEM32(esi + 8u))
	{
		ebp = esi + 0x10u;
		do
		{
			vcObjectRelease(MEM32(ebp));
			i++;
			ebp += 0x24u;
		} while ((int32_t)i < (int32_t)MEM32(esi + 8u));
		ebp = group_2;
		i = 0u;
	}
	MEM32(esi + 8u) = i;
	if (object_handle_2 == i)
	{
		MEM32(esi + 4u) = i;
		MEM32(esi + 0xCu) = i;
		return;
	}
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if ((object_handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			vc_object_cache_data_2 = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data_2;
			eax = vc_object_cache_data_2;
		}
	}
	else
		eax = vcObjectCacheData;
	ecx = MEM32(eax + 4u);
	if ((int32_t)ecx > 8)
		ecx = 8u;
	MEM32(esi + 8u) = ecx;
	MEM32(esi + 4u) = value;
	MEM32(esi + 0xCu) = i;
	if ((MEM8(eax) & 1u) != 0u)
		vcObjectEntryAllocBuffers(stack, ebp);
}

/* Resolves the handle arg0 and sets element arg2 of sub-object group arg1 to arg3, vcObjectAddRef'ing
   the new object and vcObjectRelease'ing the old one. */
void MultiSubObjectSetElement(uint32_t handle, uint32_t group, uint32_t index, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, index_2 = 0, object_handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		ecx = MEM32(eax + 0xCCu);
		esi = group * 0x138u;
		eax = MEM32(esi + ecx + 8u);
		esi += ecx;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)eax)
		{
			object_handle_2 = object_handle;
			vcObjectAddRef(object_handle_2);
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0x10u);
			esi = esi + edx * 4u + 0x10u;
			vcObjectRelease(eax);
			MEM32(esi) = object_handle_2;
		}
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		ecx = MEM32(eax + 0xCCu);
		esi = group * 0x138u;
		eax = MEM32(esi + ecx + 8u);
		esi += ecx;
		index_2 = index;
		if ((int32_t)index_2 < (int32_t)eax)
		{
			object_handle_2 = object_handle;
			vcObjectAddRef(object_handle_2);
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0x10u);
			esi = esi + edx * 4u + 0x10u;
			vcObjectRelease(eax);
			MEM32(esi) = object_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = eax;
	ecx = MEM32(eax + 0xCCu);
	esi = group * 0x138u;
	eax = MEM32(esi + ecx + 8u);
	esi += ecx;
	index_2 = index;
	if ((int32_t)index_2 < (int32_t)eax)
	{
		object_handle_2 = object_handle;
		vcObjectAddRef(object_handle_2);
		edx = index_2 * 9u;
		eax = MEM32(esi + edx * 4u + 0x10u);
		esi = esi + edx * 4u + 0x10u;
		vcObjectRelease(eax);
		MEM32(esi) = object_handle_2;
	}
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	uint8_t gap_C[24];
	float at_24[9];
} MultiSubObjectUpdateBounds_Locals;

/* Recomputes the object's axis-aligned bounding box at offset 0x78 from each sub-object's transform
   matrix in the array at 0xD0 (expanding min/max through BoundingBoxUnion), then unions it with the
   radius box from 0xC4 and calls SceneObjectInsertBoundsAndHitBounds. */
uint32_t MultiSubObjectUpdateBounds(uint32_t handle)
{
	MultiSubObjectUpdateBounds_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, i = 0, i_2 = 0, ignored = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vc_object_cache_handle_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (MultiSubObjectUpdateBounds_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			esi = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		esi = eax;
	}
	vc_object_cache_handle_2 = MEM32(esi + 0xBCu);
	if (vc_object_cache_handle_2 != edx)
	{
		if (vc_object_cache_handle_2 == 0u || (vc_object_cache_handle_2 & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle_2;
			vc_object_cache_data = MEM32((vc_object_cache_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack = vc_object_cache_data;
		}
	}
	else
		stack = eax;
	edi = esi + 0x60u;
	MEM32(edi) = 0x7F7FFFFFu;
	MEM32(edi + 4u) = 0x7F7FFFFFu;
	MEM32(edi + 8u) = 0x7F7FFFFFu;
	MEM32(edi + 0xCu) = 0xFF7FFFFFu;
	MEM32(edi + 0x10u) = 0xFF7FFFFFu;
	MEM32(edi + 0x14u) = 0xFF7FFFFFu;
	eax = MEM32(esi + 0xD0u);
	ebp = MEM32(esi + 0xCCu);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x48u;
		return eax;
	}
	i_2 = 0u;
	if ((int32_t)MEM32(esi + 0xC8u) > 0)
	{
		edx = vcObjectCacheData;
		do
		{
			vc_object_cache_handle = MEM32(ebp);
			if (vc_object_cache_handle != 0u && (MEM8(ebp + 0xCu) & 4u) == 0u)
			{
				if (vc_object_cache_handle != vcObjectCacheHandle)
				{
					if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
						ecx = 0u;
					else
					{
						vcObjectCacheHandle = vc_object_cache_handle;
						edx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
						vcObjectCacheData = edx;
						ecx = edx;
					}
				}
				else
					ecx = edx;
				if ((MEM8(ecx) & 1u) == 0u)
				{
					eax = MEM32(ebp + 4u) << 6;
					local->at_24[0] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u));
					local->at_24[1] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x10u);
					local->at_24[2] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x20u);
					local->at_24[3] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 4u);
					local->at_24[4] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x14u);
					local->at_24[5] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x24u);
					local->at_24[6] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 8u);
					local->at_24[7] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x18u);
					local->at_24[8] = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x28u);
					local->at_0[0].f = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x30u);
					local->at_0[1].f = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x34u);
					local->at_0[2].f = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x38u);
					BoundingBoxTransformByMatrix(frame + 0xCu, ecx + 0x28u, frame + 0x24u, frame);
					BoundingBoxUnion(eax, frame + 0xCu, edi);
					edx = vcObjectCacheData;
				}
			}
			ebp += 0x138u;
			i_2++;
		} while ((int32_t)i_2 < (int32_t)MEM32(esi + 0xC8u));
	}
	eax = MEM32(stack);
	i = 0u;
	if ((int32_t)eax > 0)
	{
		ecx = 0u;
		do
		{
			local->at_24[0] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u));
			local->at_24[1] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x10u);
			local->at_24[2] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x20u);
			local->at_24[3] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 4u);
			local->at_24[4] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x14u);
			local->at_24[5] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x24u);
			local->at_24[6] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 8u);
			local->at_24[7] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x18u);
			local->at_24[8] = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x28u);
			local->at_0[0].f = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x30u);
			local->at_0[1].f = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x34u);
			local->at_0[2].f = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x38u);
			if (x87_float(local->at_0[0].u) < FLOAT_AT(edi))
				MEM32(edi) = local->at_0[0].u;
			if (x87_float(local->at_0[1].u) < FLOAT_AT(edi + 4u))
				MEM32(edi + 4u) = local->at_0[1].u;
			if (x87_float(local->at_0[2].u) < FLOAT_AT(edi + 8u))
				MEM32(edi + 8u) = local->at_0[2].u;
			if (x87_float(local->at_0[0].u) > FLOAT_AT(edi + 0xCu))
				MEM32(edi + 0xCu) = local->at_0[0].u;
			if (x87_float(local->at_0[1].u) > FLOAT_AT(edi + 0x10u))
				MEM32(edi + 0x10u) = local->at_0[1].u;
			if (x87_float(local->at_0[2].u) > FLOAT_AT(edi + 0x14u))
				MEM32(edi + 0x14u) = local->at_0[2].u;
			eax = stack;
			ecx += 0x40u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(eax));
	}
	if (!(FLOAT_AT(esi + 0xC4u) > 0.0f))
	{
		MEM32(esi + 0x78u) = MEM32(edi);
		MEM32(esi + 0x7Cu) = MEM32(edi + 4u);
		MEM32(esi + 0x80u) = MEM32(edi + 8u);
		MEM32(esi + 0x84u) = MEM32(edi + 0xCu);
		MEM32(esi + 0x88u) = MEM32(edi + 0x10u);
		eax = MEM32(edi + 0x14u);
		MEM32(esi + 0x8Cu) = eax;
		SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax, &ignored);
		g_esp = g_esp + 0x48u;
		return eax;
	}
	f0 = FLOAT_AT(esi + 0xC4u);
	edx = esi + 0x78u;
	if (!(f0 < 0.0f))
	{
		f1 = -f0;
		MEMF(edx) = (float)f1;
		MEMF(edx + 4u) = (float)f1;
		MEMF(edx + 8u) = (float)f1;
		MEMF(edx + 0xCu) = (float)f0;
		MEMF(edx + 0x10u) = (float)f0;
		MEMF(edx + 0x14u) = (float)f0;
		eax = BoundingBoxUnion(eax, edi, edx);
		SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax, &ignored);
		g_esp = g_esp + 0x48u;
		return eax;
	}
	MEM32(edx) = 0x7F7FFFFFu;
	MEM32(edx + 4u) = 0x7F7FFFFFu;
	MEM32(edx + 8u) = 0x7F7FFFFFu;
	eax = 0xFF7FFFFFu;
	MEM32(edx + 0xCu) = 0xFF7FFFFFu;
	MEM32(edx + 0x10u) = 0xFF7FFFFFu;
	MEM32(edx + 0x14u) = 0xFF7FFFFFu;
	eax = BoundingBoxUnion(eax, edi, edx);
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax, &ignored);
	g_esp = g_esp + 0x48u;
	return eax;
}

/* Resolves the object through vcObjectCacheHandle, copies arg1 entries of 0x3Cu bytes from arg2 into the
   object's array at +0x294, and stores the count at +0x290. */
uint32_t ObjectSetNodeArray(uint32_t handle, uint32_t count, uint32_t nodes)
{
	uint8_t ebx = 0;
	uint32_t count_2 = 0, eax = 0, ecx = 0, edi = 0, handle_2 = 0, nodes_2 = 0;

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
	count_2 = count;
	if ((int32_t)count_2 <= 0)
		return eax;
	nodes_2 = nodes;
	if (nodes_2 != 0u)
	{
		ecx = count_2 * 0x3Cu;
		ebx = (uint8_t)ecx;
		ecx = ecx >> 2;
		edi = eax + 0x294u;
		x86_rep_movs32(edi, nodes_2, ecx);
		x86_rep_movs8(edi + ecx * 4u, nodes_2 + ecx * 4u, ebx & 3u);
	}
	MEM32(eax + 0x290u) = count_2;
	return eax;
}

/* Resolves the object through vcObjectCacheHandle and writes the three floats at arg2 into the
   0x3Cu-byte record arg1 at +0x294 (its vector at +0x29C), as done by the weapon-node callers such as
   ZenWarriorHeavy_UpdateWeaponNodes and UnitAimWeaponsAtTarget. */
uint32_t ObjectSetNodePosition(uint32_t handle, uint32_t node, uint32_t position)
{
	uint32_t eax = 0, handle_2 = 0, vector3 = 0;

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
	vector3 = position;
	eax += node * 0x3Cu;
	MEMF(eax + 0x29Cu) = Vector3_x(vector3);
	MEMF(eax + 0x2A0u) = Vector3_y(vector3);
	MEMF(eax + 0x2A4u) = Vector3_z(vector3);
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[9];
} ObjectSetNodeEnabled_Locals;

/* Enables or disables the part slot at index arg1 of the object resolved from arg0, setting the enabled
   flag, storing vcGameTime when disabling, and computing heading/pitch via MatrixGetHeadingPitch from
   the object's matrix when enabling. */
uint32_t ObjectSetNodeEnabled(uint32_t handle, uint32_t part, uint32_t enabled)
{
	ObjectSetNodeEnabled_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, vc_object_cache_data = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (ObjectSetNodeEnabled_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ecx = vc_object_cache_data;
		}
	}
	else
		ecx = vcObjectCacheData;
	eax = enabled;
	esi = (part + 0xBu) * 0x3Cu + ecx;
	if (eax == 0u)
	{
		eax = MEM32(esi + 4u);
		if ((eax & 1u) != 0u)
		{
			eax = (eax & ~1u) | 8u;
			MEM32(esi + 4u) = eax;
			MEM32(esi + 0x38u) = vcGameTime;
		}
		g_esp = g_esp + 0x24u;
		return eax;
	}
	if ((MEM8(esi + 4u) & 1u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	eax = MEM32(esi);
	if ((int32_t)eax >= 0)
	{
		edx = MEM32(ecx + 0xD0u);
		eax = eax << 6;
		ecx = MEM32(eax + edx);
		eax += edx;
		local->at_0[0] = ecx;
		local->at_0[1] = MEM32(eax + 0x10u);
		local->at_0[2] = MEM32(eax + 0x20u);
		local->at_0[3] = MEM32(eax + 4u);
		local->at_0[4] = MEM32(eax + 0x14u);
		local->at_0[5] = MEM32(eax + 0x24u);
		local->at_0[6] = MEM32(eax + 8u);
		local->at_0[7] = MEM32(eax + 0x18u);
		local->at_0[8] = MEM32(eax + 0x28u);
		eax = MatrixGetHeadingPitch(frame, esi + 0x30u, esi + 0x34u);
	}
	MEM32(esi + 4u) = (MEM32(esi + 4u) & ~8u) | 1u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Searches the object's child list at +0x14 (count at +0) for the entry whose name string equals arg1
   and returns its index, or 0xFFFFFFFF when no entry matches. */
uint32_t ObjectFindChildIndex(uint32_t handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, i = 0, i_2 = 0, vc_class = 0, vc_object_cache_handle = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	vc_object_cache_handle = MEM32(ecx + 0xBCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			ecx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = eax;
	ebx = MEM32(ecx);
	i = 0xFFFFFFFFu;
	i_2 = 0u;
	edi = MEM32(ecx + 0x14u);
	if ((int32_t)ebx <= 0)
		return i;
	for (;;)
	{
		ecx = name;
		esi = edi;
		for (;;)
		{
			eax_2 = MEM8(ecx);
			edx_2 = (uint8_t)eax_2;
			t1 = MEM8(esi);
			carry = eax_2 < t1;
			if (eax_2 != t1)
			{
				t2 = ecx - ecx - carry;
				carry = x86_carry_sub32(ecx, ecx, carry);
				ecx = t2 + 1u - carry;
				break;
			}
			if (edx_2 != 0u)
			{
				eax_2 = MEM8(ecx + 1u);
				edx_2 = (uint8_t)eax_2;
				t3 = MEM8(esi + 1u);
				carry = eax_2 < t3;
				if (eax_2 != t3)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				ecx += 2u;
				esi += 2u;
				if (edx_2 != 0u)
					continue;
			}
			ecx = 0u;
			break;
		}
		if (ecx == 0u)
			break;
		i_2++;
		edi += 0x80u;
		if ((int32_t)ebx <= (int32_t)i_2)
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
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, i = 0, i_2 = 0, vc_class = 0, vc_object_cache_handle = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	vc_object_cache_handle = MEM32(ecx + 0xBCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			ecx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = eax;
	ebx = MEM32(ecx + 8u);
	i = 0xFFFFFFFFu;
	i_2 = 0u;
	edi = ecx + 0x18u;
	if ((int32_t)ebx <= 0)
		return i;
	for (;;)
	{
		ecx = name;
		esi = edi;
		for (;;)
		{
			eax_2 = MEM8(ecx);
			edx_2 = (uint8_t)eax_2;
			t1 = MEM8(esi);
			carry = eax_2 < t1;
			if (eax_2 != t1)
			{
				t2 = ecx - ecx - carry;
				carry = x86_carry_sub32(ecx, ecx, carry);
				ecx = t2 + 1u - carry;
				break;
			}
			if (edx_2 != 0u)
			{
				eax_2 = MEM8(ecx + 1u);
				edx_2 = (uint8_t)eax_2;
				t3 = MEM8(esi + 1u);
				carry = eax_2 < t3;
				if (eax_2 != t3)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				ecx += 2u;
				esi += 2u;
				if (edx_2 != 0u)
					continue;
			}
			ecx = 0u;
			break;
		}
		if (ecx == 0u)
			break;
		i_2++;
		edi += 0x80u;
		if ((int32_t)ebx <= (int32_t)i_2)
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
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, i = 0, i_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	handle_2 = handle;
	esi = vcObjectCacheHandle;
	if (handle_2 != esi)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edx = 0u;
		}
		else
		{
			esi = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			edx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edx = eax;
	}
	vc_object_cache_handle = MEM32(edx + 0xBCu);
	if (vc_object_cache_handle != esi)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack = vc_object_cache_data;
		}
	}
	else
		stack = eax;
	ebx = MEM32(edx + 0xC8u);
	edi = MEM32(edx + 0xCCu);
	i = 0xFFFFFFFFu;
	i_2 = 0u;
	if ((int32_t)ebx <= 0)
		return i;
	for (;;)
	{
		if (MEM32(edi) != 0u)
		{
			esi = name;
			ecx = (MEM32(edi + 4u) << 7) + MEM32(stack + 0x14u);
			for (;;)
			{
				eax_2 = MEM8(esi);
				edx_2 = (uint8_t)eax_2;
				t1 = MEM8(ecx);
				carry = eax_2 < t1;
				if (eax_2 != t1)
				{
					t2 = ecx - ecx - carry;
					carry = x86_carry_sub32(ecx, ecx, carry);
					ecx = t2 + 1u - carry;
					break;
				}
				if (edx_2 != 0u)
				{
					eax_2 = MEM8(esi + 1u);
					edx_2 = (uint8_t)eax_2;
					t3 = MEM8(ecx + 1u);
					carry = eax_2 < t3;
					if (eax_2 != t3)
					{
						t2 = ecx - ecx - carry;
						carry = x86_carry_sub32(ecx, ecx, carry);
						ecx = t2 + 1u - carry;
						break;
					}
					esi += 2u;
					ecx += 2u;
					if (edx_2 != 0u)
						continue;
				}
				ecx = 0u;
				break;
			}
			if (ecx == 0u)
				break;
		}
		i_2++;
		edi += 0x138u;
		if ((int32_t)ebx <= (int32_t)i_2)
			return 0xFFFFFFFFu;
	}
	i = i_2;
	return i;
}

typedef volatile struct
{
	uint32_t at_0[16];
	float at_40[3];
	uint8_t gap_4C[4];
	float at_50[3];
	uint8_t gap_5C[4];
	float at_60[3];
	uint8_t gap_6C[4];
	float at_70[3];
} ObjectGetBoneWorldTransform_Locals;

/* Builds a 4x4 matrix from the object's fields, multiplies it by the node matrix at object+0xD0 via
   MatrixMultiply4x4, and copies the resulting rotation and translation into arg3. */
uint32_t ObjectGetBoneWorldTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	ObjectGetBoneWorldTransform_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, handle_2 = 0, matrix3x3 = 0, vector3 = 0;
	uint32_t matrix_2 = 0;
	float xy = 0, xz = 0, y = 0, yx = 0, yy = 0, yz = 0, z = 0, zx = 0, zy = 0, zz = 0;
	double x = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (ObjectGetBoneWorldTransform_Locals *)XBOX_PTR(frame);
	matrix_2 = matrix;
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
	local->at_0[0] = MEM32(eax);
	local->at_0[1] = MEM32(eax + 0xCu);
	local->at_0[2] = MEM32(eax + 0x18u);
	local->at_0[3] = 0u;
	local->at_0[4] = MEM32(eax + 4u);
	local->at_0[5] = MEM32(eax + 0x10u);
	local->at_0[6] = MEM32(eax + 0x1Cu);
	local->at_0[7] = 0u;
	local->at_0[8] = MEM32(eax + 8u);
	local->at_0[9] = MEM32(eax + 0x14u);
	local->at_0[10] = MEM32(eax + 0x20u);
	local->at_0[11] = 0u;
	local->at_0[12] = MEM32(eax + 0x24u);
	local->at_0[13] = MEM32(eax + 0x28u);
	local->at_0[14] = MEM32(eax + 0x2Cu);
	local->at_0[15] = 0x3F800000u;
	node = (node << 6) + MEM32(eax + 0xD0u);
	MatrixMultiply4x4(frame + 0x40u, node, frame);
	matrix3x3 = matrix_2;
	xy = local->at_50[0];
	Matrix3x3_xx(matrix3x3) = (float)(double)local->at_40[0];
	xz = local->at_60[0];
	x = (double)local->at_70[0];
	Matrix3x3_xy(matrix3x3) = xy;
	yx = local->at_40[1];
	Matrix3x3_xz(matrix3x3) = xz;
	yy = local->at_50[1];
	Matrix3x3_yx(matrix3x3) = yx;
	yz = local->at_60[1];
	Matrix3x3_yy(matrix3x3) = yy;
	zx = local->at_40[2];
	Matrix3x3_yz(matrix3x3) = yz;
	zy = local->at_50[2];
	Matrix3x3_zx(matrix3x3) = zx;
	zz = local->at_60[2];
	Matrix3x3_zy(matrix3x3) = zy;
	y = local->at_70[1];
	Matrix3x3_zz(matrix3x3) = zz;
	vector3 = position;
	z = local->at_70[2];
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
	uint32_t eax = 0, ecx = 0, handle_2 = 0, matrix3x3 = 0, vc_object_cache_data = 0, vector3 = 0, z = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		eax = node << 6;
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = MEMF(eax + MEM32(ecx + 0xD0u));
		Matrix3x3_xy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x10u);
		Matrix3x3_xz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x20u);
		Matrix3x3_yx(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 4u);
		Matrix3x3_yy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x14u);
		Matrix3x3_yz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x24u);
		Matrix3x3_zx(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 8u);
		Matrix3x3_zy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x18u);
		Matrix3x3_zz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x28u);
		vector3 = position;
		Vector3_x(vector3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x30u);
		Vector3_y(vector3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x34u);
		z = MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u);
		Vector3_z_BITS(vector3) = z;
		return z;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		eax = node << 6;
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = MEMF(eax + MEM32(ecx + 0xD0u));
		Matrix3x3_xy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x10u);
		Matrix3x3_xz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x20u);
		Matrix3x3_yx(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 4u);
		Matrix3x3_yy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x14u);
		Matrix3x3_yz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x24u);
		Matrix3x3_zx(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 8u);
		Matrix3x3_zy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x18u);
		Matrix3x3_zz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x28u);
		vector3 = position;
		Vector3_x(vector3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x30u);
		Vector3_y(vector3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x34u);
		z = MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u);
		Vector3_z_BITS(vector3) = z;
		return z;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	ecx = vc_object_cache_data;
	eax = node << 6;
	matrix3x3 = matrix;
	Matrix3x3_xx(matrix3x3) = MEMF(eax + MEM32(ecx + 0xD0u));
	Matrix3x3_xy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x10u);
	Matrix3x3_xz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x20u);
	Matrix3x3_yx(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 4u);
	Matrix3x3_yy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x14u);
	Matrix3x3_yz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x24u);
	Matrix3x3_zx(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 8u);
	Matrix3x3_zy(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x18u);
	Matrix3x3_zz(matrix3x3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x28u);
	vector3 = position;
	Vector3_x(vector3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x30u);
	Vector3_y(vector3) = MEMF(MEM32(ecx + 0xD0u) + eax + 0x34u);
	z = MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u);
	Vector3_z_BITS(vector3) = z;
	return z;
}

/* Sets the node's 4x4 matrix at object+0xD0 from the rotation in arg2 and translation in arg3, with the
   last row (0,0,0,1). */
uint32_t ObjectSetBoneTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle_2 = 0, matrix3x3 = 0, vc_object_cache_data = 0, vector3 = 0;

	handle_2 = handle;
	esi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == esi || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ecx = vc_object_cache_data;
		}
	}
	else
		ecx = vcObjectCacheData;
	matrix3x3 = matrix;
	eax = node << 6;
	MEMF(eax + MEM32(ecx + 0xD0u)) = Matrix3x3_xx(matrix3x3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 4u) = Matrix3x3_yx(matrix3x3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 8u) = Matrix3x3_zx(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0xCu) = esi;
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x10u) = Matrix3x3_xy(matrix3x3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x14u) = Matrix3x3_yy(matrix3x3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x18u) = Matrix3x3_zy(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x1Cu) = esi;
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x20u) = Matrix3x3_xz(matrix3x3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x24u) = Matrix3x3_yz(matrix3x3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x28u) = Matrix3x3_zz(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x2Cu) = esi;
	vector3 = position;
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x30u) = Vector3_x(vector3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x34u) = Vector3_y(vector3);
	MEMF(MEM32(ecx + 0xD0u) + eax + 0x38u) = Vector3_z(vector3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x3Cu) = 0x3F800000u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4[2];
	uint32_t at_C;
	union { uint32_t u; float f; } at_10[3];
	uint32_t at_1C;
	union { uint32_t u; float f; } at_20[3];
	uint32_t at_2C[3];
	union { uint32_t u; float f; } at_38;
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, matrix3x3 = 0, matrix3x3_2 = 0, slot_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vector3 = 0, vector3_2 = 0, y_2 = 0, z = 0, z_3 = 0;
	uint32_t matrix_2 = 0;
	float xy = 0, xy_2 = 0, xz = 0, xz_2 = 0, y = 0, yx = 0, yx_2 = 0, yy = 0, yy_2 = 0, yz = 0, yz_2 = 0, z_2 = 0, zx = 0, zx_2 = 0, zy = 0, zy_2 = 0, zz = 0, zz_2 = 0;
	double x = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (SceneObjectGetAttachedTransform_Locals *)XBOX_PTR(frame);
	matrix_2 = matrix;
	handle_2 = handle;
	esi = vcObjectCacheHandle;
	if (handle_2 != esi)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			edx = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			esi = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = esi;
			edx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = edx;
			eax = edx;
		}
	}
	else
	{
		edx = vcObjectCacheData;
		eax = edx;
	}
	vc_object_cache_handle = MEM32(eax + 0xBCu);
	if (vc_object_cache_handle != esi)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			edx = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			edx = vc_object_cache_data;
		}
	}
	slot_2 = slot;
	if (slot_2 != 0xFFFFFFFFu && (int32_t)slot_2 < (int32_t)MEM32(edx + 8u))
	{
		esi = (slot_2 << 7) + edx + 0x18u;
		ecx = MEM32(esi + 0x20u);
		local->at_0 = MEM32(eax);
		local->at_4[0].u = MEM32(eax + 0xCu);
		local->at_4[1].u = MEM32(eax + 0x18u);
		local->at_C = 0u;
		local->at_10[0].u = MEM32(eax + 4u);
		local->at_10[1].u = MEM32(eax + 0x10u);
		local->at_10[2].u = MEM32(eax + 0x1Cu);
		local->at_1C = 0u;
		local->at_20[0].u = MEM32(eax + 8u);
		local->at_20[1].u = MEM32(eax + 0x14u);
		local->at_20[2].u = MEM32(eax + 0x20u);
		local->at_2C[0] = 0u;
		local->at_2C[1] = MEM32(eax + 0x24u);
		local->at_2C[2] = MEM32(eax + 0x28u);
		local->at_38.u = MEM32(eax + 0x2Cu);
		local->at_3C = 0x3F800000u;
		if (ecx != 0xFFFFFFFFu)
		{
			MatrixMultiply4x4(frame + 0x40u, (ecx << 6) + MEM32(eax + 0xD0u), frame);
			MatrixMultiply4x4(frame, esi + 0x40u, frame + 0x40u);
			matrix3x3 = matrix_2;
			xy_2 = local->at_10[0].f;
			Matrix3x3_xx(matrix3x3) = (float)x87_float(local->at_0);
			xz = local->at_20[0].f;
			x = x87_float(local->at_2C[1]);
			Matrix3x3_xy(matrix3x3) = xy_2;
			yx_2 = local->at_4[0].f;
			Matrix3x3_xz(matrix3x3) = xz;
			yy = local->at_10[1].f;
			Matrix3x3_yx(matrix3x3) = yx_2;
			yz_2 = local->at_20[1].f;
			Matrix3x3_yy(matrix3x3) = yy;
			zx = local->at_4[1].f;
			Matrix3x3_yz(matrix3x3) = yz_2;
			zy_2 = local->at_10[2].f;
			Matrix3x3_zx(matrix3x3) = zx;
			zz = local->at_20[2].f;
			Matrix3x3_zy(matrix3x3) = zy_2;
			y_2 = local->at_2C[2];
			Matrix3x3_zz(matrix3x3) = zz;
			vector3 = position;
			z_2 = local->at_38.f;
			Vector3_x(vector3) = (float)x;
			Vector3_y_BITS(vector3) = y_2;
			Vector3_z(vector3) = z_2;
			g_esp = g_esp + 0x80u;
			*p_eax = vector3;
			*p_ecx = y_2;
			return;
		}
		MatrixMultiply4x4(frame + 0x40u, esi + 0x40u, frame);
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
	Matrix3x3_xx(matrix3x3_2) = MEMF(eax);
	Matrix3x3_xy(matrix3x3_2) = MEMF(eax + 4u);
	Matrix3x3_xz(matrix3x3_2) = MEMF(eax + 8u);
	Matrix3x3_yx(matrix3x3_2) = MEMF(eax + 0xCu);
	Matrix3x3_yy(matrix3x3_2) = MEMF(eax + 0x10u);
	Matrix3x3_yz(matrix3x3_2) = MEMF(eax + 0x14u);
	Matrix3x3_zx(matrix3x3_2) = MEMF(eax + 0x18u);
	Matrix3x3_zy(matrix3x3_2) = MEMF(eax + 0x1Cu);
	Matrix3x3_zz(matrix3x3_2) = MEMF(eax + 0x20u);
	vector3_2 = position;
	Vector3_x(vector3_2) = MEMF(eax + 0x24u);
	Vector3_y(vector3_2) = MEMF(eax + 0x28u);
	z = MEM32(eax + 0x2Cu);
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
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;

	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	vc_object_cache_handle = MEM32(ecx + 0xBCu);
	if (vc_object_cache_handle == edx)
		return MEM32((slot << 7) + eax + 0x38u);
	if (vc_object_cache_handle != 0u && (vc_object_cache_handle & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = vc_object_cache_handle;
		vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		return MEM32((slot << 7) + vc_object_cache_data + 0x38u);
	}
	eax = 0u;
	return MEM32((slot << 7) + eax + 0x38u);
}

/* Resolves arg0 through the vcObjectCacheHandle/vcObjectCacheData cache with vcClassByType, then copies
   the 24-byte entry at index arg1 from the array at offset 0x40 (stride 0x80, count at offset 8) of the
   object whose handle is the resolved object's +0xBC field into arg2 when arg1 is below that count. */
void ObjectGetAttachPointBox(uint32_t handle, uint32_t index, uint32_t entry)
{
	uint32_t eax = 0, ecx = 0, edx = 0, game_object_entry = 0, handle_2 = 0, handle_3 = 0, vc_class = 0, vc_object_cache_handle = 0;

	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ecx = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	vc_object_cache_handle = MEM32(ecx + 0xBCu);
	if (vc_object_cache_handle == edx)
	{
		ecx = eax;
		eax = index;
		if ((int32_t)eax < (int32_t)MEM32(ecx + 8u))
		{
			eax = eax << 7;
			handle_3 = MEM32(eax + ecx + 0x40u);
			eax = eax + ecx + 0x40u;
			game_object_entry = entry;
			GameObjectEntry_handle(game_object_entry) = handle_3;
			GameObjectEntry_state_machine(game_object_entry) = MEM32(eax + 4u);
			GameObjectEntry_update(game_object_entry) = MEM32(eax + 8u);
			MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(eax + 0xCu);
			GameObjectEntry_flags(game_object_entry) = MEM32(eax + 0x10u);
			MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(eax + 0x14u);
		}
		return;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		eax = index;
		if ((int32_t)eax < (int32_t)MEM32(ecx + 8u))
		{
			eax = eax << 7;
			handle_3 = MEM32(eax + ecx + 0x40u);
			eax = eax + ecx + 0x40u;
			game_object_entry = entry;
			GameObjectEntry_handle(game_object_entry) = handle_3;
			GameObjectEntry_state_machine(game_object_entry) = MEM32(eax + 4u);
			GameObjectEntry_update(game_object_entry) = MEM32(eax + 8u);
			MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(eax + 0xCu);
			GameObjectEntry_flags(game_object_entry) = MEM32(eax + 0x10u);
			MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(eax + 0x14u);
		}
		return;
	}
	vcObjectCacheHandle = vc_object_cache_handle;
	ecx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
	vcObjectCacheData = ecx;
	eax = index;
	if ((int32_t)eax < (int32_t)MEM32(ecx + 8u))
	{
		eax = eax << 7;
		handle_3 = MEM32(eax + ecx + 0x40u);
		eax = eax + ecx + 0x40u;
		game_object_entry = entry;
		GameObjectEntry_handle(game_object_entry) = handle_3;
		GameObjectEntry_state_machine(game_object_entry) = MEM32(eax + 4u);
		GameObjectEntry_update(game_object_entry) = MEM32(eax + 8u);
		MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(eax + 0xCu);
		GameObjectEntry_flags(game_object_entry) = MEM32(eax + 0x10u);
		MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(eax + 0x14u);
	}
}

/* Resolves arg0 through vcClassByType and the vcObjectCacheHandle/vcObjectCacheData cache, then sets bit
   0x10 and clears bit 0x8 of the object's field 0xC0 and stores vcGameTime and arg1 in fields 0x474 and
   0x478. */
void ObjectFadeIn(uint32_t handle, uint32_t value)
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
	MEM32(eax + 0xC0u) = (MEM32(eax + 0xC0u) & ~8u) | 0x10u;
	MEM32(eax + 0x474u) = vcGameTime;
	MEM32(eax + 0x478u) = value;
}

/* Resolves arg0 through vcClassByType and the vcObjectCacheHandle/vcObjectCacheData cache, clears bits
   0x8 and 0x10 of the object's field 0xC0, and returns the object. */
uint32_t ObjectStopFade(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) & ~0x18u;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xC0u) = MEM32(0xC0u) & ~0x18u;
		return 0u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0xC0u) = MEM32(vc_object_cache_data + 0xC0u) & ~0x18u;
	return vc_object_cache_data;
}

/* Sets up a sampler of a transform track (a thiscall on the sampler record) for the track handle in eax
   and a time in frames: the whole-frame index and the part of a frame, and the addresses of the frame
   before and the frame after (wrapping to the first frame at the end); a track of 0 clears the record.
   MeshUpdateSkinning calls it. */
uint32_t TransformTrackSamplerInit(uint32_t vc_object_cache_handle, uint32_t sampler, uint32_t esi, uint32_t arg0)
{
	uint32_t eax = 0, edx = 0, esi_2 = 0, frame = 0, key_map = 0, track = 0, track_2 = 0, transform_track_sampler = 0, vc_object_cache_data = 0;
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
			sampler = vcClass_instances(vcClassByType(vc_object_cache_handle >> 16));
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + sampler);
			vcObjectCacheData = vc_object_cache_data;
			track = vc_object_cache_data;
		}
	}
	else
		track = vcObjectCacheData;
	TransformTrackSampler_track(transform_track_sampler) = track;
	TransformTrackSampler_frame(transform_track_sampler) = x87_ftol(x87_float(arg0));
	edx = MEM32(track + 0x1Cu);
	TransformTrackSampler_key(transform_track_sampler) = edx;
	key_map = MEM32(track + 0x18u);
	MEMD(frame) = x87_float(arg0);
	TransformTrackSampler_key_map(transform_track_sampler) = key_map;
	g_ecx = sampler;
	g_edx = edx;
	x86_call(crt_floor, 0x0011F61Bu, 3, MEM32(frame), MEM32(frame + 4u), saved_esi);
	f0 = x87_pop();
	eax = TransformTrackSampler_frame(transform_track_sampler);
	TransformTrackSampler_fraction(transform_track_sampler) = (float)x87_round(x87_float(saved_arg0) - f0);
	if (eax != 0u)
	{
		track_2 = TransformTrackSampler_track(transform_track_sampler);
		TransformTrackSampler_key_before(transform_track_sampler) = (((eax - 1u) * vcMotion_keys_per_frame(track_2) + vcMotion_first_frame_key_count(track_2)) << 5) + vcMotion_keys(track_2);
	}
	else
		TransformTrackSampler_key_before(transform_track_sampler) = eax;
	track_2 = TransformTrackSampler_track(transform_track_sampler);
	esi_2 = saved_esi;
	eax++;
	if (vcMotion_frame_count(track_2) <= (int32_t)eax)
		eax = 0u;
	TransformTrackSampler_next_frame(transform_track_sampler) = eax;
	if (eax != 0u)
	{
		TransformTrackSampler_key_after(transform_track_sampler) = ((vcMotion_keys_per_frame(track_2) * (eax - 1u) + vcMotion_first_frame_key_count(track_2)) << 5) + vcMotion_keys(track_2);
		g_esp = g_esp + 8u;
		return esi_2;
	}
	TransformTrackSampler_key_after(transform_track_sampler) = eax;
	g_esp = g_esp + 8u;
	return esi_2;
}

/* Reads the two current 0x20-byte key entries of the track state at esi and, unless the fraction at
   esi+0x1C is ~0 or the key cursor is exhausted, interpolates them with QuaternionSlerp into the
   quaternion at edx and computes the position into arg0, otherwise copies the current key. */
void TransformTrackSample(uint32_t quaternion, uint32_t sampler, uint32_t position)
{
	uint32_t ebx = 0, ecx = 0, key_map = 0, position_2 = 0, transform_key = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, stack_8 = 0, position_3 = 0;
	float fraction_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	position_3 = position;
	vector3 = position;
	ecx = 0u;
	if ((double)TransformTrackSampler_fraction(sampler) <= 0.0001f)
		ecx = 1u;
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
			ebx = TransformTrackSampler_key(sampler);
		else
		{
			ebx = TransformTrackSampler_key_after(sampler);
			TransformTrackSampler_key_after(sampler) = ebx + 0x20u;
			vector3 = position;
		}
	}
	else
	{
		transform_key = TransformTrackSampler_key(sampler);
		ebx = stack;
		ecx = 1u;
	}
	TransformTrackSampler_key_map(sampler) = key_map + 4u;
	TransformTrackSampler_key(sampler) += 0x20u;
	if (ecx == 0u)
	{
		QuaternionSlerp(quaternion, transform_key, ebx, TransformTrackSampler_fraction_BITS(sampler));
		fraction_2 = TransformTrackSampler_fraction(sampler);
		stack_8 = ebx + 0x10u;
		position_2 = transform_key + 0x10u;
		ecx = stack_8;
		vector3_2 = position_3;
		t1 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(position_2 + 8u));
		t2 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(position_2)) * fraction_2);
		t3 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(position_2 + 4u)) * fraction_2);
		t4 = x87_round(t1 * fraction_2);
		t5 = x87_round(t2 + FLOAT_AT(position_2));
		t6 = x87_round(t3 + FLOAT_AT(position_2 + 4u));
		t7 = x87_round(t4 + FLOAT_AT(position_2 + 8u));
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
	uint32_t ebx = 0, ecx = 0, frame = 0, transform_track_sampler = 0, transform_track_sampler_2 = 0, vector3 = 0, vector3_3 = 0;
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
		ebx = frame;
		ecx = frame + 0xCu;
		vector3_3 = position_3;
		t1 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u));
		t2 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(weight_2));
		t3 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(weight_2));
		t4 = x87_round(t1 * x87_float(weight_2));
		t5 = x87_round(t2 + FLOAT_AT(ebx));
		t6 = x87_round(t3 + FLOAT_AT(ebx + 4u));
		t7 = x87_round(t4 + FLOAT_AT(ebx + 8u));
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
	uint32_t ebp = 0, key_map = 0, transform_key = 0, transform_key_2 = 0, vector3 = 0;
	uint32_t position_2 = 0;

	position_2 = position;
	key_map = TransformTrackSampler_key_map(sampler);
	ebp = 0u;
	if (MEM32(key_map) == 0xFFFFFFFFu)
	{
		TransformTrackSampler_key(sampler) += 0x20u;
		TransformTrackSampler_key_map(sampler) = key_map + 4u;
		return 0u;
	}
	if ((double)TransformTrackSampler_fraction(sampler) < 0.0001f && (double)TransformTrackSampler_fraction(sampler) > -0.0001f)
		ebp = 1u;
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
	if (ebp == 0u)
	{
		QuaternionSlerp(quaternion, transform_key, transform_key_2, TransformTrackSampler_fraction_BITS(sampler));
		VectorLerp(position_2, transform_key + 0x10u, transform_key_2 + 0x10u, TransformTrackSampler_fraction_BITS(sampler));
		return 1u;
	}
	Quaternion_x(quaternion) = Quaternion_x(TransformKey_rotation_VA(transform_key));
	Quaternion_y(quaternion) = Quaternion_y(TransformKey_rotation_VA(transform_key));
	Quaternion_z(quaternion) = Quaternion_z(TransformKey_rotation_VA(transform_key));
	Quaternion_w(quaternion) = Quaternion_w(TransformKey_rotation_VA(transform_key));
	vector3 = position;
	Vector3_x(vector3) = Vector3_x(TransformKey_position_VA(transform_key));
	Vector3_y(vector3) = Vector3_y(TransformKey_position_VA(transform_key));
	Vector3_z(vector3) = Vector3_z(TransformKey_position_VA(transform_key));
	return 1u;
}

typedef volatile struct
{
	uint8_t gap_0[552];
	uint32_t at_228[3];
	uint32_t at_234[9];
	uint32_t at_258[9];
	uint32_t at_27C;
	uint32_t bone_matrices;
	uint32_t raw_count;
	uint32_t at_288;
	uint32_t at_28C[9];
	uint8_t gap_2B0[36];
	uint32_t at_2D4[2];
	uint32_t at_2DC[3];
	uint32_t at_2E8[4];
	uint32_t at_2F8[2];
	uint32_t at_300[4];
	uint32_t at_310[3];
	uint32_t at_31C[6];
	union { uint32_t u; float f; } at_334;
	uint32_t at_338[3];
	union { uint32_t u; float f; } at_344[2];
	union { uint32_t u; float f; } at_34C[2];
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
	uint8_t eax_2 = 0;
	uint32_t aim_node_count = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, main_object = 0, motion_count = 0, motion_count_2 = 0, quaternion = 0, raw_count = 0, raw_count_2 = 0, raw_entries = 0, vc_multi_sub = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;
	uint32_t stack = 0, model_2 = 0;
	uint32_t t8 = 0, t20 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0;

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
	local->at_2F8[0] = raw_entries;
	aim_node_count = vcMultiSubObject_aim_node_count(vc_multi_sub_object);
	local->at_31C[4] = vc_multi_sub_object + 0x294u;
	local->at_288 = aim_node_count;
	if ((int32_t)motion_count < 1)
	{
		g_esp = g_esp + 0x358u;
		return;
	}
	ebx = 0u;
	local->at_31C[3] = 0u;
	if ((int32_t)motion_count > 0)
	{
		esi = vc_multi_sub_object + 0x130u;
		do
		{
			eax = MEM32(esi - 0x38u);
			if (eax != 0u)
			{
				esi = TransformTrackSamplerInit(eax, frame + 0xC0u + ebx, esi, MEM32(esi - 0x30u));
				if ((MEM8(esi) & 4u) != 0u)
					esi = TransformTrackSamplerInit(MEM32(esi - 0x34u), frame + ebx, esi, MEM32(esi - 0x2Cu));
			}
			motion_count_2 = vcMultiSubObject_motion_count(vc_multi_sub_object);
			esi += 0x44u;
			ebx += 0x20u;
			eax = local->at_31C[3] + 1u;
			local->at_31C[3] = eax;
		} while ((int32_t)eax < (int32_t)motion_count_2);
	}
	i = 0u;
	edx = vcMultiSubObject_motion_count(vc_multi_sub_object) - 1u;
	if ((int32_t)edx > 0)
	{
		esi = vc_multi_sub_object + 0x134u;
		for (;;)
		{
			if (x87_round(FLOAT_AT(esi + 4u) * FLOAT_AT(esi)) != 1.0 || (MEM8(esi - 4u) & 1u) == 0u)
			{
				esi += 0x44u;
				i++;
				if ((int32_t)(vcMultiSubObject_motion_count(vc_multi_sub_object) - 1u) <= (int32_t)i)
					break;
				continue;
			}
			edx = i;
			break;
		}
	}
	esi = 0u;
	ebx = 0u;
	if ((int32_t)edx < 4)
	{
		if ((int32_t)ebx < (int32_t)edx)
		{
			ecx = ebx * 0x44u + vc_multi_sub_object + 0x134u;
			do
			{
				esi = ebx;
				if (x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ecx)) > 0.0f)
					break;
				ecx += 0x44u;
				ebx++;
			} while ((int32_t)ebx < (int32_t)edx);
		}
	}
	else
	{
		edi = 3u;
		ecx = model_2 + 0x134u;
		for (;;)
		{
			esi = ebx;
			if (!(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ecx)) > 0.0f))
			{
				esi = edi - 2u;
				if (!(x87_round(FLOAT_AT(ecx + 0x48u) * FLOAT_AT(ecx + 0x44u)) > 0.0f))
				{
					esi = edi - 1u;
					if (!(x87_round(FLOAT_AT(ecx + 0x8Cu) * FLOAT_AT(ecx + 0x88u)) > 0.0f))
					{
						esi = edi;
						if (!(x87_round(FLOAT_AT(ecx + 0xD0u) * FLOAT_AT(ecx + 0xCCu)) > 0.0f))
						{
							ebx += 4u;
							ecx += 0x110u;
							edi += 4u;
							if ((int32_t)edi < (int32_t)edx)
								continue;
							vc_multi_sub_object = model_2;
							if ((int32_t)edx <= (int32_t)ebx)
								break;
							ecx = ebx * 0x44u + vc_multi_sub_object + 0x134u;
							do
							{
								esi = ebx;
								if (x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ecx)) > 0.0f)
									break;
								ecx += 0x44u;
								ebx++;
							} while ((int32_t)ebx < (int32_t)edx);
							break;
						}
					}
				}
			}
			vc_multi_sub_object = model_2;
			break;
		}
	}
	i = edx;
	if ((int32_t)edx < (int32_t)esi)
	{
		g_esp = g_esp + 0x358u;
		return;
	}
	eax = edx * 0x44u + vc_multi_sub_object + 0x130u;
	local->at_228[1] = eax;
	while ((MEM8(eax) & 1u) == 0u)
	{
		eax -= 0x44u;
		i--;
		if ((int32_t)i < (int32_t)esi)
		{
			g_esp = g_esp + 0x358u;
			return;
		}
	}
	raw_count = local->raw_count;
	local->at_31C[3] = 0u;
	if ((int32_t)raw_count <= 0)
	{
		MEM32(model_2 + 0xC0u) = MEM32(model_2 + 0xC0u) | 4u;
		g_esp = g_esp + 0x358u;
		return;
	}
	ebx = local->bone_matrices + 8u;
	ecx = local->at_2F8[0] + 0x3Cu;
	local->at_228[2] = edx << 5;
	local->at_228[0] = edx - esi + 1u;
	local->at_2D4[1] = ebx;
	local->at_2D4[0] = ecx;
	do
	{
		edi = local->at_228[1];
		edx = local->at_228[2];
		eax = local->at_228[0];
		local->at_334.u = 1u;
		local->at_31C[5] = edi;
		local->at_338[2] = edx;
		local->at_2F8[1] = eax;
		do
		{
			if (local->at_334.u == 0u)
			{
				f0 = x87_round(FLOAT_AT(edi + 8u) * FLOAT_AT(edi + 4u));
				local->at_344[1].f = (float)f0;
				if (f0 != 0.0f)
				{
					eax_2 = (uint8_t)MEM32(edi);
					if ((eax_2 & 2u) == 0u)
					{
						stack = frame + 0x310u;
						if ((eax_2 & 4u) == 0u)
							TransformTrackSample(frame + 0x2E8u, frame + 0xC0u + local->at_338[2], stack);
						else
						{
							ecx = local->at_338[2];
							TransformStateBlend(frame + ecx, frame + 0xC0u + ecx, frame + 0x2E8u, MEM32(local->at_31C[5] - 0x20u), stack);
						}
						L_11FD1D = true;
					}
					else
					{
						eax = AnimationKeyframeInterpolate(frame + 0x2E8u, frame + 0xC0u + local->at_338[2], frame + 0x310u);
						L_11FD1D = eax != 0u;
					}
					if (L_11FD1D)
					{
						if (x87_float(local->at_344[1].u) != 1.0)
						{
							QuaternionSlerp(frame + 0x300u, frame + 0x300u, frame + 0x2E8u, local->at_344[1].u);
							local->at_338[0] = frame + 0x310u;
							local->at_34C[1].u = frame + 0x31Cu;
							local->at_338[1] = frame + 0x31Cu;
							ebx = local->at_34C[1].u;
							ecx = local->at_338[0];
							eax = local->at_338[1];
							t1 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u));
							t2 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(local->at_344[1].u));
							t3 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(local->at_344[1].u));
							t4 = x87_round(t1 * x87_float(local->at_344[1].u));
							t5 = x87_round(t2 + FLOAT_AT(ebx));
							t6 = x87_round(t3 + FLOAT_AT(ebx + 4u));
							t7 = x87_round(t4 + FLOAT_AT(ebx + 8u));
							MEMF(eax) = (float)t5;
							MEMF(eax + 4u) = (float)t6;
							MEMF(eax + 8u) = (float)t7;
							ebx = local->at_2D4[1];
						}
						else
						{
							eax = local->at_2E8[1];
							ecx = local->at_2E8[2];
							local->at_300[0] = local->at_2E8[0];
							edx = local->at_2E8[3];
							local->at_300[1] = eax;
							eax = local->at_310[0];
							local->at_300[2] = ecx;
							ecx = local->at_310[1];
							local->at_300[3] = edx;
							edx = local->at_310[2];
							local->at_31C[0] = eax;
							local->at_31C[1] = ecx;
							local->at_31C[2] = edx;
						}
						edi = local->at_31C[5];
					}
				}
			}
			else
			{
				eax_2 = (uint8_t)MEM32(edi);
				if ((eax_2 & 2u) == 0u)
				{
					stack = frame + 0x31Cu;
					if ((eax_2 & 4u) == 0u)
					{
						TransformTrackSample(frame + 0x300u, frame + 0xC0u + local->at_338[2], stack);
						local->at_334.u = 0u;
						edi = local->at_31C[5];
					}
					else
					{
						ecx = local->at_338[2];
						TransformStateBlend(frame + ecx, frame + 0xC0u + ecx, frame + 0x300u, MEM32(local->at_31C[5] - 0x20u), stack);
						local->at_334.u = 0u;
						edi = local->at_31C[5];
					}
				}
				else
				{
					eax = AnimationKeyframeInterpolate(frame + 0x300u, frame + 0xC0u + local->at_338[2], frame + 0x31Cu);
					if (eax != 0u)
						local->at_334.u = 0u;
				}
			}
			ecx = local->at_338[2] - 0x20u;
			t8 = local->at_2F8[1];
			edi -= 0x44u;
			local->at_31C[5] = edi;
			local->at_338[2] = ecx;
			local->at_2F8[1] = t8 - 1u;
		} while (t8 != 1u);
		esi = MEM32(local->at_2D4[0]);
		quaternion = frame + 0x300u;
		if (esi != 0xFFFFFFFFu)
		{
			esi = (esi << 6) + local->bone_matrices;
			QuaternionToMatrix(frame + 0x1C4u, quaternion, frame + 0x31Cu);
			edi = ebx - 8u;
			MatrixMultiply4x4(edi, frame + 0x1C4u, esi);
		}
		else
		{
			edi = ebx - 8u;
			QuaternionToMatrix(edi, quaternion, frame + 0x31Cu);
			esi = 0u;
		}
		ecx = local->at_31C[4];
		if (ecx != 0u && MEM32(ecx) == local->at_31C[3])
		{
			eax_2 = (uint8_t)MEM32(ecx + 4u);
			if ((eax_2 & 9u) != 0u)
			{
				edx = MEM32(edi);
				local->at_338[1] = model_2;
				ecx = MEM32(ebx + 8u);
				local->at_258[0] = edx;
				edx = MEM32(ebx + 0x18u);
				local->at_258[1] = ecx;
				ecx = MEM32(ebx - 4u);
				local->at_258[2] = edx;
				edx = MEM32(ebx + 0xCu);
				local->at_258[3] = ecx;
				ecx = MEM32(ebx + 0x1Cu);
				local->at_258[4] = edx;
				edx = MEM32(ebx);
				local->at_258[5] = ecx;
				ecx = MEM32(ebx + 0x10u);
				local->at_258[6] = edx;
				edx = MEM32(ebx + 0x20u);
				local->at_258[7] = ecx;
				ecx = MEM32(ebx + 0x28u);
				local->at_258[8] = edx;
				edx = MEM32(ebx + 0x2Cu);
				local->at_2DC[0] = ecx;
				ecx = MEM32(ebx + 0x30u);
				local->at_2DC[1] = edx;
				edx = MEM32(esi);
				local->at_2DC[2] = ecx;
				ecx = MEM32(esi + 0x10u);
				local->at_234[0] = edx;
				edx = MEM32(esi + 0x20u);
				local->at_234[1] = ecx;
				ecx = MEM32(esi + 4u);
				local->at_234[2] = edx;
				edx = MEM32(esi + 0x14u);
				local->at_234[3] = ecx;
				ecx = MEM32(esi + 0x24u);
				local->at_234[4] = edx;
				edx = MEM32(esi + 8u);
				local->at_234[5] = ecx;
				ecx = MEM32(esi + 0x18u);
				local->at_234[6] = edx;
				edx = MEM32(esi + 0x28u);
				local->at_234[7] = ecx;
				local->at_234[8] = edx;
				if ((eax_2 & 6u) != 0u)
				{
					MatrixGetHeadingPitch(frame + 0x234u, frame + 0x2F8u, frame + 0x27Cu);
					eax_2 = (uint8_t)MEM32(local->at_31C[4] + 4u);
					if ((eax_2 & 2u) != 0u)
						local->at_2F8[0] = 0u;
					if ((eax_2 & 4u) != 0u)
						local->at_27C = 0u;
					MatrixSetHeadingPitch(frame + 0x234u, local->at_2F8[0], local->at_27C, &ignored, &ignored_2);
				}
				Matrix3x3Multiply(frame + 0x204u, model_2, frame + 0x234u);
				local->at_34C[1].u = model_2 + 0x24u;
				local->at_338[0] = frame + 0x2DCu;
				local->at_2F8[1] = frame + 0x2B0u;
				eax = local->at_2F8[1];
				vc_multi_sub_object_2 = local->at_338[1];
				ecx = local->at_338[0];
				edx = local->at_34C[1].u;
				f1 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[3] * FLOAT_AT(ecx)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[4] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[5] * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t9 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[6] * FLOAT_AT(ecx)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[7] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[8] * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[0] * FLOAT_AT(ecx)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[1] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_multi_sub_object_2)[2] * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t9;
				esi = local->at_31C[4];
				local->at_338[0] = frame + 0x2B0u;
				local->at_338[1] = esi + 8u;
				local->at_34C[1].u = frame + 0x2C8u;
				ebx = local->at_338[1];
				ecx = local->at_338[0];
				eax = local->at_34C[1].u;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t10 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t10;
				local->at_34C[1].u = frame + 0x2C8u;
				ebx = local->at_34C[1].u;
				t11 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
				f0 = x87_round(t11 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t12 = x87_round(FLOAT_AT(ebx + 8u) * f3);
					t13 = x87_round(FLOAT_AT(ebx + 4u) * f1);
					t14 = x87_round(f3 * FLOAT_AT(ebx));
					MEMF(ebx + 8u) = (float)t12;
					MEMF(ebx + 4u) = (float)t13;
					MEMF(ebx) = (float)t14;
					local->at_344[1].f = (float)f0;
				}
				else
					local->at_344[1].f = (float)f0;
				local->at_34C[1].u = frame + 0x2C8u;
				local->at_338[0] = frame + 0x204u;
				local->at_338[1] = frame + 0x2BCu;
				eax = local->at_338[1];
				ebx = local->at_338[0];
				ecx = local->at_34C[1].u;
				t15 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
				t16 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
				t17 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
				t18 = x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t18;
				MatrixGetPitchHeading(frame + 0x2BCu, frame + 0x34Cu, frame + 0x344u);
				local->at_344[1].f = (float)x87_round(x87_float(local->at_34C[0].u) - FLOAT_AT(esi + 0x30u));
				local->at_334.f = (float)x87_round(x87_float(local->at_344[0].u) - FLOAT_AT(esi + 0x34u));
				f0 = x87_round(FLOAT_AT(esi + 0x24u) * -0.033f);
				if (!(x87_float(local->at_344[1].u) < f0))
				{
					f0 = x87_round(FLOAT_AT(esi + 0x24u) * 0.033f);
					if (!(x87_float(local->at_344[1].u) > f0))
						f0 = x87_float(local->at_344[1].u);
				}
				local->at_34C[0].f = (float)x87_round(f0 + FLOAT_AT(esi + 0x30u));
				f0 = x87_round(FLOAT_AT(esi + 0x28u) * -0.033f);
				if (!(x87_float(local->at_334.u) < f0))
				{
					f0 = x87_round(FLOAT_AT(esi + 0x28u) * 0.033f);
					if (!(x87_float(local->at_334.u) > f0))
						f0 = x87_float(local->at_334.u);
				}
				local->at_344[0].f = (float)x87_round(f0 + FLOAT_AT(esi + 0x34u));
				if (!(x87_float(local->at_34C[0].u) < FLOAT_AT(esi + 0x14u)))
				{
					if (x87_float(local->at_34C[0].u) > FLOAT_AT(esi + 0x1Cu))
						local->at_34C[0].u = MEM32(esi + 0x1Cu);
				}
				else
					local->at_34C[0].u = MEM32(esi + 0x14u);
				f0 = x87_float(local->at_344[0].u);
				t19 = FLOAT_AT(esi + 0x18u);
				MEM32(esi + 0x30u) = local->at_34C[0].u;
				if (!(f0 < t19))
				{
					if (x87_float(local->at_344[0].u) > FLOAT_AT(esi + 0x20u))
						local->at_344[0].u = MEM32(esi + 0x20u);
				}
				else
					local->at_344[0].u = MEM32(esi + 0x18u);
				ecx = local->at_344[0].u;
				eax = local->at_34C[0].u;
				MEM32(esi + 0x34u) = ecx;
				MatrixSetHeadingPitch(frame + 0x180u, eax, ecx, &ignored, &ignored_2);
				Matrix3x3Multiply(frame + 0x28Cu, frame + 0x234u, frame + 0x180u);
				ecx = MEM32(esi + 4u);
				if ((ecx & 8u) != 0u)
				{
					edx = vcGameTime - MEM32(esi + 0x38u);
					local->at_34C[1].u = edx;
					f0 = (double)(int32_t)local->at_34C[1].u;
					if ((int32_t)edx < 0)
						f0 = x87_round(f0 + 4.2949673e+09f);
					f1 = (double)(int32_t)MEM32(esi + 0x2Cu);
					if ((int32_t)MEM32(esi + 0x2Cu) < 0)
						f1 = x87_round(f1 + 4.2949673e+09f);
					f0 = x87_round(f0 / f1);
					local->at_34C[1].f = (float)f0;
					if (!(f0 < 1.0) || (ecx & 0x10u) != 0u)
					{
						eax = local->at_258[1];
						local->at_28C[0] = local->at_258[0];
						edx = local->at_258[2];
						local->at_28C[1] = eax;
						eax = local->at_258[3];
						local->at_28C[2] = edx;
						edx = local->at_258[4];
						local->at_28C[3] = eax;
						eax = local->at_258[5];
						local->at_28C[4] = edx;
						edx = local->at_258[6];
						local->at_28C[5] = eax;
						eax = local->at_258[7];
						local->at_28C[6] = edx;
						edx = local->at_258[8];
						local->at_28C[7] = eax;
						local->at_28C[8] = edx;
						MEM32(esi + 4u) = ecx & ~0x18u;
					}
					else
					{
						MatrixToQuaternion(frame + 0x1A4u, frame + 0x28Cu);
						MatrixToQuaternion(frame + 0x1B4u, frame + 0x258u);
						QuaternionSlerp(frame + 0x2E8u, frame + 0x1A4u, frame + 0x1B4u, local->at_34C[1].u);
						QuaternionToMatrix3x3(frame + 0x28Cu, frame + 0x2E8u);
					}
				}
				edx = local->at_28C[6];
				ecx = local->at_28C[3];
				MEM32(edi) = local->at_28C[0];
				eax = local->at_2D4[1];
				MEM32(eax) = edx;
				MEM32(eax + 8u) = local->at_28C[1];
				MEM32(eax + 0xCu) = local->at_28C[4];
				MEM32(eax + 0x10u) = local->at_28C[7];
				edx = local->at_28C[2];
				MEM32(eax - 4u) = ecx;
				MEM32(eax + 0x18u) = edx;
				edx = local->at_28C[5];
				MEM32(eax + 4u) = 0u;
				MEM32(eax + 0x14u) = 0u;
				MEM32(eax + 0x24u) = 0u;
				ecx = local->at_2DC[0];
				MEM32(eax + 0x1Cu) = edx;
				edx = local->at_28C[8];
				MEM32(eax + 0x28u) = ecx;
				ecx = local->at_2DC[2];
				MEM32(eax + 0x20u) = edx;
				edx = local->at_2DC[1];
				MEM32(eax + 0x30u) = ecx;
				ecx = local->at_31C[4];
				MEM32(eax + 0x2Cu) = edx;
				MEM32(eax + 0x34u) = 0x3F800000u;
				ebx = eax;
			}
			t20 = local->at_288;
			local->at_288 = t20 - 1u;
			if (t20 == 1u)
				local->at_31C[4] = 0u;
			else
				local->at_31C[4] = ecx + 0x3Cu;
		}
		raw_count_2 = local->raw_count;
		esi = local->at_2D4[0] + 0x80u;
		ebx += 0x40u;
		eax = local->at_31C[3] + 1u;
		local->at_31C[3] = eax;
		local->at_2D4[0] = esi;
		local->at_2D4[1] = ebx;
	} while ((int32_t)eax < (int32_t)raw_count_2);
	MEM32(model_2 + 0xC0u) = MEM32(model_2 + 0xC0u) | 4u;
	g_esp = g_esp + 0x358u;
}

/* For each source entry of the object at +0xBC, copies or builds a 0x40 matrix into the object's matrix
   array using Matrix4x4Copy or MatrixMultiply4x4, then sets flag 4. */
void MultiSubObjectRebuildMatrices(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, vc_class = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			stack = 0u;
		}
		else
		{
			edx = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			stack = eax;
		}
		esi = stack;
	}
	else
	{
		eax = vcObjectCacheData;
		esi = eax;
		stack = esi;
	}
	vc_object_cache_handle = MEM32(esi + 0xBCu);
	if (vc_object_cache_handle != edx)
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
	ecx = MEM32(eax + 0x14u);
	eax = MEM32(eax);
	ebx = MEM32(esi + 0xD0u);
	edi = ebx;
	if ((int32_t)eax <= 0)
	{
		MEM32(esi + 0xC0u) = MEM32(esi + 0xC0u) | 4u;
		return;
	}
	esi = ecx + 0x40u;
	ebp = eax;
	do
	{
		eax = MEM32(esi - 4u);
		if (eax != 0xFFFFFFFFu)
			MatrixMultiply4x4(edi, esi, (eax << 6) + ebx);
		else
			Matrix4x4Copy(edi, esi);
		esi += 0x80u;
		edi += 0x40u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
	MEM32(stack + 0xC0u) = MEM32(stack + 0xC0u) | 4u;
}

/* Resolves the object handle, finds the first motion slot whose priority at +0x128 is at or below arg1,
   calls MotionListInsertAt, clears the 0x44-byte entry and sets its start time (+0x20) to vcGameTime,
   its priority (+0x30) to arg1 and 1.0f at +0x1C and +0x40, returning the entry. */
uint32_t MotionListCreateEntry(uint32_t handle, uint32_t priority)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, handle_2 = 0, i = 0, priority_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ebx = vc_object_cache_data;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0xF4u);
	priority_2 = priority;
	i = 0u;
	if ((int32_t)eax > 0)
	{
		ecx = ebx + 0x128u;
		do
		{
			if (MEM32(ecx) <= priority_2)
				break;
			ecx += 0x44u;
			i++;
		} while ((int32_t)i < (int32_t)eax);
		if (i == 6u)
			i = 5u;
	}
	MotionListInsertAt(i, ebx);
	edx = i * 0x44u + ebx + 0xF8u;
	x86_rep_stos32(edx, 0u, 0x11u);
	MEM32(edx + 0x20u) = vcGameTime;
	MEM32(edx + 0x30u) = priority_2;
	MEM32(edx + 0x1Cu) = 0x3F800000u;
	MEM32(edx + 0x40u) = 0x3F800000u;
	return edx;
}

/* Resolves the object handle and zeroes its motion count (+0xF4) and the priority of its first motion
   entry (+0x128), stamping vcGameTime into +0xF0. */
void MotionListResetState(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0;

	handle_2 = handle;
	ecx = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ecx || (handle_2 & ~0xFFFFFFu) != 0u)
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
	MEM32(eax + 0xF4u) = ecx;
	MEM32(eax + 0xF0u) = vcGameTime;
	MEM32(eax + 0x128u) = ecx;
}

/* Resolves arg0 as a game object through vcClassByType and the vcObjectCache, scans its motion list
   (count at +0xF4, entries at +0x128 stride 0x44) for the first entry whose priority field is not above
   arg5, calls MotionListInsertAt, then fills the new entry with the motion handle arg1, arg2, vcGameTime
   as start time, 1.0 speed, arg5 as priority and arg4|8 as flags. */
uint32_t ObjectMotionStart(uint32_t handle, uint32_t motion_handle, uint32_t arg2, uint32_t blend_ms, uint32_t flags, uint32_t priority)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, handle_2 = 0, i = 0, priority_2 = 0, vc_object_cache_data = 0;
	uint32_t saved_arg2 = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	saved_arg2 = arg2;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ebx = vc_object_cache_data;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0xF4u);
	priority_2 = priority;
	i = 0u;
	if ((int32_t)edi < (int32_t)eax)
	{
		ecx = ebx + 0x128u;
		do
		{
			if (MEM32(ecx) <= priority_2)
				break;
			ecx += 0x44u;
			i++;
		} while ((int32_t)i < (int32_t)eax);
		if (i == 6u)
			i = 5u;
	}
	MotionListInsertAt(i, ebx);
	eax = i * 0x44u + ebx + 0xF8u;
	MEM32(eax + 4u) = saved_arg2;
	MEM32(eax) = motion_handle_2;
	MEM32(eax + 8u) = edi;
	MEM32(eax + 0xCu) = edi;
	MEM32(eax + 0x10u) = edi;
	MEM32(eax + 0x14u) = edi;
	MEM32(eax + 0x18u) = edi;
	MEM32(eax + 0x1Cu) = 0x3F800000u;
	MEM32(eax + 0x20u) = vcGameTime;
	MEM32(eax + 0x28u) = edi;
	MEM32(eax + 0x2Cu) = edi;
	MEM32(eax + 0x3Cu) = edi;
	MEM32(eax + 0x24u) = blend_ms;
	MEM32(eax + 0x30u) = priority_2;
	MEM32(eax + 0x38u) = flags | 8u;
	MEM32(eax + 0x40u) = 0x3F800000u;
	return eax;
}

/* Creates a motion entry with arg1 at +0, arg2 at +0x24/+0x28, priority arg3 at +0x30 and flags 0x58 at
   +0x38, its end time (+0x2C) being vcGameTime plus ObjectCacheGetDurationMs(arg1). */
uint32_t MotionListCreateEntryPlayOnce(uint32_t handle, uint32_t motion_handle, uint32_t blend_ms, uint32_t priority)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, priority_2 = 0, vc_object_cache_data = 0;
	uint32_t blend_ms_2 = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	blend_ms_2 = blend_ms;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ebx = vc_object_cache_data;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0xF4u);
	priority_2 = priority;
	esi = 0u;
	if ((int32_t)edi < (int32_t)eax)
	{
		ecx = ebx + 0x128u;
		do
		{
			if (MEM32(ecx) <= priority_2)
				break;
			ecx += 0x44u;
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
		if (esi == 6u)
			esi = 5u;
	}
	MotionListInsertAt(esi, ebx);
	eax = motion_handle_2;
	ecx = blend_ms_2;
	esi = esi * 0x44u + ebx + 0xF8u;
	MEM32(esi) = eax;
	MEM32(esi + 8u) = edi;
	MEM32(esi + 4u) = edi;
	MEM32(esi + 0xCu) = edi;
	MEM32(esi + 0x18u) = edi;
	MEM32(esi + 0x1Cu) = 0x3F800000u;
	MEM32(esi + 0x10u) = edi;
	MEM32(esi + 0x14u) = edi;
	MEM32(esi + 0x20u) = vcGameTime;
	MEM32(esi + 0x24u) = ecx;
	MEM32(esi + 0x28u) = ecx;
	eax = ObjectCacheGetDurationMs(eax);
	ecx = MEM32(esi + 0x20u);
	MEM32(esi + 0x3Cu) = edi;
	eax += ecx;
	MEM32(esi + 0x30u) = priority_2;
	MEM32(esi + 0x40u) = 0x3F800000u;
	MEM32(esi + 0x2Cu) = eax;
	MEM32(esi + 0x38u) = 0x58u;
	return eax;
}

/* Does the same motion-list insert on the object in arg0, but the new entry's end time is vcGameTime +
   ObjectCacheGetDurationMs(arg1), arg4 in both time fields and 0x5C as flags. */
void ObjectMotionStartPlayOnce(uint32_t handle, uint32_t motion_handle, uint32_t arg2, uint32_t arg3, uint32_t blend_ms, uint32_t priority)
{
	uint32_t blend_ms_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;
	uint32_t saved_arg2 = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	saved_arg2 = arg2;
	handle_2 = handle;
	ebp = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ebp || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ebx = vc_object_cache_data;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0xF4u);
	esi = 0u;
	if ((int32_t)ebp < (int32_t)eax)
	{
		ecx = ebx + 0x128u;
		do
		{
			if (MEM32(ecx) <= priority)
				break;
			esi++;
			ecx += 0x44u;
		} while ((int32_t)esi < (int32_t)eax);
		if (esi == 6u)
			esi = 5u;
	}
	MotionListInsertAt(esi, ebx);
	eax = motion_handle_2;
	esi = esi * 0x44u + ebx + 0xF8u;
	MEM32(esi + 4u) = saved_arg2;
	MEM32(esi) = eax;
	MEM32(esi + 8u) = ebp;
	MEM32(esi + 0xCu) = ebp;
	MEM32(esi + 0x18u) = arg3;
	MEM32(esi + 0x1Cu) = 0x3F800000u;
	MEM32(esi + 0x10u) = ebp;
	MEM32(esi + 0x14u) = ebp;
	MEM32(esi + 0x20u) = vcGameTime;
	blend_ms_2 = blend_ms;
	MEM32(esi + 0x24u) = blend_ms_2;
	MEM32(esi + 0x28u) = blend_ms_2;
	eax = ObjectCacheGetDurationMs(eax);
	eax += MEM32(esi + 0x20u);
	MEM32(esi + 0x3Cu) = ebp;
	MEM32(esi + 0x2Cu) = eax;
	MEM32(esi + 0x30u) = priority;
	MEM32(esi + 0x38u) = 0x5Cu;
	MEM32(esi + 0x40u) = 0x3F800000u;
}

/* Inserts a motion (arg1) into the object's motion list at the slot chosen by descending priority
   (arg3), calling MotionListInsertAt and setting the entry's start time from vcGameTime and end time
   from ObjectCacheGetDurationMs plus vcGameTime. */
uint32_t MotionListAdd(uint32_t handle, uint32_t motion_handle, uint32_t blend_ms, uint32_t priority)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, priority_2 = 0, vc_object_cache_data = 0;
	uint32_t blend_ms_2 = 0, motion_handle_2 = 0;

	motion_handle_2 = motion_handle;
	blend_ms_2 = blend_ms;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ebx = vc_object_cache_data;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0xF4u);
	priority_2 = priority;
	esi = 0u;
	if ((int32_t)edi < (int32_t)eax)
	{
		ecx = ebx + 0x128u;
		do
		{
			if (MEM32(ecx) <= priority_2)
				break;
			ecx += 0x44u;
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
		if (esi == 6u)
			esi = 5u;
	}
	MotionListInsertAt(esi, ebx);
	eax = motion_handle_2;
	ecx = blend_ms_2;
	esi = esi * 0x44u + ebx + 0xF8u;
	MEM32(esi) = eax;
	MEM32(esi + 8u) = edi;
	MEM32(esi + 4u) = edi;
	MEM32(esi + 0xCu) = edi;
	MEM32(esi + 0x18u) = edi;
	MEM32(esi + 0x1Cu) = 0x3F800000u;
	MEM32(esi + 0x10u) = edi;
	MEM32(esi + 0x14u) = edi;
	MEM32(esi + 0x20u) = vcGameTime;
	MEM32(esi + 0x24u) = ecx;
	MEM32(esi + 0x28u) = ecx;
	eax = ObjectCacheGetDurationMs(eax);
	ecx = MEM32(esi + 0x20u);
	MEM32(esi + 0x3Cu) = edi;
	eax += ecx;
	MEM32(esi + 0x30u) = priority_2;
	MEM32(esi + 0x40u) = 0x3F800000u;
	MEM32(esi + 0x2Cu) = eax;
	MEM32(esi + 0x38u) = 0x5Au;
	return eax;
}

/* Returns a pointer to the first motion entry in the object's list whose flags byte at +0x38 has bit 0
   clear, or 0 if none. */
uint32_t MotionListFindFreeSlot(uint32_t handle)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, i = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	eax = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			edi = vc_object_cache_data;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = MEM32(edi + 0xF4u);
	i = 0u;
	if ((int32_t)esi <= 0)
		return eax;
	edx = edi + 0x130u;
	while ((MEM8(edx) & 1u) == 0u)
	{
		i++;
		edx += 0x44u;
		if ((int32_t)esi <= (int32_t)i)
			return eax;
	}
	eax = i * 0x44u + edi + 0xF8u;
	return eax;
}

/* Returns the index of the first motion entry whose flags byte at +0x38 has bit 0 set, or -1 if none. */
uint32_t MotionListFindActiveIndex(uint32_t handle)
{
	uint32_t ecx = 0, edx = 0, handle_2 = 0, i = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			ecx = vc_object_cache_data;
		}
	}
	else
		ecx = vcObjectCacheData;
	edx = MEM32(ecx + 0xF4u);
	i = 0u;
	if ((int32_t)edx <= 0)
	{
		i = 0xFFFFFFFFu;
		return i;
	}
	ecx += 0x130u;
	do
	{
		if ((MEM8(ecx) & 1u) != 0u)
			return i;
		i++;
		ecx += 0x44u;
	} while ((int32_t)i < (int32_t)edx);
	i = 0xFFFFFFFFu;
	return i;
}

/* Returns a pointer to the motion entry whose motion pointer equals arg1, also checking the alternate
   motion pointer at +4 when the flags byte at +0x38 has bit 4 set, or 0 if none. */
uint32_t MotionListFindByMotion(uint32_t handle, uint32_t motion_handle)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, handle_2 = 0, i = 0, motion_handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			edi = vc_object_cache_data;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = MEM32(edi + 0xF4u);
	i = 0u;
	if ((int32_t)esi <= 0)
		return 0u;
	motion_handle_2 = motion_handle;
	eax = edi + 0xF8u;
	for (;;)
	{
		ebp = MEM32(eax);
		if ((MEM8(eax + 0x38u) & 4u) != 0u)
		{
			if (ebp == motion_handle_2)
				break;
			ebp = MEM32(eax + 4u);
		}
		if (ebp == motion_handle_2)
			break;
		i++;
		eax += 0x44u;
		if ((int32_t)esi <= (int32_t)i)
			return 0u;
	}
	return i * 0x44u + edi + 0xF8u;
}

/* Sets the object's motion list count at +0xF4 to 0. */
uint32_t MotionListClear(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xF4u) = 0u;
		return eax;
	}
	ecx = 0u;
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xF4u) = ecx;
		return 0u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0xF4u) = ecx;
	return vc_object_cache_data;
}

/* Sets the first motion entry's priority field at +0x128 to 0. */
uint32_t MotionListClearFirstPriority(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x128u) = 0u;
		return eax;
	}
	ecx = 0u;
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x128u) = ecx;
		return 0u;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	MEM32(vc_object_cache_data + 0x128u) = ecx;
	return vc_object_cache_data;
}

/* Gives a motion entry of an object's motion list a new motion: the one it had (+4) and its time (+0xC)
   go to +0 and +8, the new handle goes to +4, and the entry's time at +0xC and +0x14 is the new motion's
   length times how far the old one had got (+8 over its length), so the new motion goes on from the same
   fraction. The ground movement update (0x4E2C0 and 0x4FB50) calls it when its motion changes. */
uint32_t MotionEntrySwitchMotion(uint32_t eax, uint32_t entry, uint32_t motion_handle)
{
	uint32_t edi = 0, esi = 0, motion_entry = 0, motion_handle_2 = 0, previous_motion = 0, vc_class = 0;
	double f0 = 0;

	motion_handle_2 = motion_handle;
	if (motion_handle_2 == 0u)
		return eax;
	motion_entry = entry;
	MotionEntry_previous_motion(motion_entry) = MotionEntry_motion(motion_entry);
	MEM32(motion_entry + 0x10u) = MEM32(motion_entry + 0x14u);
	MotionEntry_previous_time(motion_entry) = MotionEntry_time(motion_entry);
	previous_motion = MotionEntry_previous_motion(motion_entry);
	MotionEntry_motion(motion_entry) = motion_handle_2;
	esi = vcObjectCacheHandle;
	if (previous_motion != esi)
	{
		if (previous_motion == 0u || (previous_motion & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			esi = previous_motion;
			vc_class = vcClassByType(previous_motion >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((previous_motion & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	if (motion_handle_2 == esi)
	{
		f0 = x87_round((double)MotionEntry_previous_time(motion_entry) / (double)(int32_t)MEM32(edi));
		MotionEntry_time(motion_entry) = (float)x87_round((double)(int32_t)MEM32(eax) * f0);
		MEMF(motion_entry + 0x14u) = (float)x87_round((double)(int32_t)MEM32(eax) * f0);
		return eax;
	}
	if ((motion_handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		f0 = x87_round((double)MotionEntry_previous_time(motion_entry) / (double)(int32_t)MEM32(edi));
		MotionEntry_time(motion_entry) = (float)x87_round((double)(int32_t)MEM32(eax) * f0);
		MEMF(motion_entry + 0x14u) = (float)x87_round((double)(int32_t)MEM32(eax) * f0);
		return eax;
	}
	vcObjectCacheHandle = motion_handle_2;
	eax = MEM32((motion_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(motion_handle_2 >> 16)));
	vcObjectCacheData = eax;
	f0 = x87_round((double)MotionEntry_previous_time(motion_entry) / (double)(int32_t)MEM32(edi));
	MotionEntry_time(motion_entry) = (float)x87_round((double)(int32_t)MEM32(eax) * f0);
	MEMF(motion_entry + 0x14u) = (float)x87_round((double)(int32_t)MEM32(eax) * f0);
	return eax;
}

/* Stores arg1 as the handle in the structure at arg0, saving the previous handle and the previous value
   at +0x14, resolves the class with vcClassByType and the object's data into
   vcObjectCacheHandle/vcObjectCacheData, and recomputes the floats at +8 and +0x10 from the cached
   data's dimensions, returning that data pointer. */
uint32_t ObjectCacheSetHandle(uint32_t record, uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, record_2 = 0, vc_class = 0, vc_object_cache_handle = 0;
	double f0 = 0;

	eax = handle;
	if (eax == 0u)
		return eax;
	record_2 = record;
	MEM32(record_2 + 4u) = MEM32(record_2);
	MEM32(record_2 + 0x14u) = MEM32(record_2 + 0x10u);
	ecx = MEM32(record_2 + 8u);
	MEM32(record_2) = eax;
	MEM32(record_2 + 0xCu) = ecx;
	esi = vcObjectCacheHandle;
	if (eax != esi)
	{
		if ((eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			esi = eax;
			vc_class = vcClassByType(eax >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	vc_object_cache_handle = MEM32(record_2 + 4u);
	if (vc_object_cache_handle == esi)
	{
		f0 = x87_round(FLOAT_AT(record_2 + 0xCu) / (double)(int32_t)MEM32(eax));
		MEMF(record_2 + 8u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		MEMF(record_2 + 0x10u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		return eax;
	}
	if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		f0 = x87_round(FLOAT_AT(record_2 + 0xCu) / (double)(int32_t)MEM32(eax));
		MEMF(record_2 + 8u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		MEMF(record_2 + 0x10u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		return eax;
	}
	vcObjectCacheHandle = vc_object_cache_handle;
	eax = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
	vcObjectCacheData = eax;
	f0 = x87_round(FLOAT_AT(record_2 + 0xCu) / (double)(int32_t)MEM32(eax));
	MEMF(record_2 + 8u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
	MEMF(record_2 + 0x10u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
	return eax;
}

/* Brings the motion list of the object handle in arg0 up to vcGameTime when it holds motions and was not
   brought up this time (+0xF0): clears bit 1 of its +0xC0, drops the motions that have faded to nothing
   (MotionListRemoveAt) and moves the others on by the time passed times their speed. EntityUpdate and
   ItemStartMotion call it. */
uint32_t MotionListUpdate(uint32_t handle)
{
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, motion_index = 0, motion_index_2 = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0, stack_10 = 0, handle_3 = 0;
	float stack_8 = 0, stack_C = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	double f0 = 0, f1 = 0;

	handle_3 = handle;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			stack_10 = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_object_cache_data;
			stack_10 = vc_object_cache_data;
		}
	}
	else
		stack_10 = vcObjectCacheData;
	ebx = stack_10;
	eax = MEM32(ebx + 0xF4u);
	MEM32(ebx + 0xC0u) = MEM32(ebx + 0xC0u) & ~1u;
	if ((int32_t)eax >= 1)
	{
		eax = MEM32(ebx + 0xF0u);
		esi = vcGameTime;
		stack = esi;
		if (eax == esi)
			return eax;
		motion_index = MotionListFindActiveIndex(handle_2);
		motion_index_2 = motion_index;
		eax = MEM32(ebx + 0xBCu);
		vcObjectCacheResolve(&eax, &ignored);
		eax = MEM32(ebx + 0xF4u);
		if ((int32_t)eax > 1 && motion_index_2 != 0xFFFFFFFFu)
		{
			edi = eax - 1u;
			if ((int32_t)motion_index_2 < (int32_t)edi)
			{
				ebx = edi * 0x44u + ebx + 0x134u;
				do
				{
					if ((MEM8(ebx - 4u) & 1u) != 0u && FLOAT_AT(ebx) == 0.0f)
					{
						MotionListRemoveAt(edi, stack_10);
						esi = stack;
					}
					edi--;
					ebx -= 0x44u;
				} while ((int32_t)motion_index_2 < (int32_t)edi);
			}
		}
		ebx = stack_10;
		t1 = MEM32(ebx + 0xF4u) - 1u;
		ebp = t1;
		if ((int32_t)t1 < 0)
		{
			ecx = MEM32(ebx + 0xC0u) | 1u;
			MEM32(ebx + 0xF0u) = esi;
			MEM32(ebx + 0xC0u) = ecx;
			if ((ecx & 1u) != 0u)
				MeshUpdateSkinning(ebx);
			eax = vcSceneObjectRefresh(handle_3, 1u, 0u);
			return eax;
		}
		edi = ebp * 0x44u + ebx + 0x100u;
		do
		{
			if ((MEM8(edi + 0x30u) & 0x40u) == 0u || esi < MEM32(edi + 0x24u))
			{
				edx = esi - MEM32(ebx + 0xF0u);
				f0 = (double)(int32_t)edx;
				if ((int32_t)edx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				vc_object_cache_handle = MEM32(edi - 8u);
				stack = float_to_bits((float)x87_round(x87_round(f0 * FLOAT_AT(edi + 0x14u)) * 0.001f));
				if (vc_object_cache_handle != 0u)
				{
					if (vc_object_cache_handle != vcObjectCacheHandle)
					{
						if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
							ecx = 0u;
						else
						{
							vcObjectCacheHandle = vc_object_cache_handle;
							vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
							vcObjectCacheData = vc_object_cache_data;
							ecx = vc_object_cache_data;
						}
					}
					else
						ecx = vcObjectCacheData;
					MEM32(edi + 8u) = MEM32(edi);
					f0 = x87_round(x87_round(x87_float(stack) * FLOAT_AT(ecx + 8u)) + FLOAT_AT(edi));
					stack_C = (float)f0;
					MEMF(edi) = (float)f0;
					if (!(FLOAT_AT(ecx + 8u) > 0.0f))
					{
						if (FLOAT_AT(ecx + 8u) < 0.0f)
						{
							ebx = MEM32(edi + 0x30u);
							eax_2 = (uint16_t)x87_status(stack_C, 0.0f, 0u);
							if ((ebx & 0x20u) == 0u)
							{
								if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
									MEM32(edi) = 0u;
							}
							else if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
							{
								f0 = stack_C;
								f1 = (double)(int32_t)MEM32(ecx);
								MEMF(edi) = (float)x87_CIfmod(0x121003u, f0, f1);
								if ((int8_t)ebx < 0)
								{
									t2 = MEM32(edi + 0x2Cu);
									MEM32(edi + 0x2Cu) = t2 - 1u;
									if (t2 == 1u)
										MEM32(edi + 0x30u) = ebx & ~0xA0u;
								}
							}
						}
					}
					else
					{
						ebx = MEM32(edi + 0x30u);
						if ((ebx & 0x20u) == 0u)
						{
							f0 = (double)(int32_t)(MEM32(ecx) - 1u);
							if (stack_C >= f0)
								MEMF(edi) = (float)f0;
						}
						else
						{
							stack_8 = (float)(double)(int32_t)MEM32(ecx);
							if (stack_C >= stack_8)
							{
								f0 = stack_C;
								f1 = stack_8;
								MEMF(edi) = (float)x87_CIfmod(0x121003u, f0, f1);
								if ((int8_t)ebx < 0)
								{
									t2 = MEM32(edi + 0x2Cu);
									MEM32(edi + 0x2Cu) = t2 - 1u;
									if (t2 == 1u)
										MEM32(edi + 0x30u) = ebx & ~0xA0u;
								}
							}
						}
					}
				}
				if ((MEM8(edi + 0x30u) & 4u) != 0u)
				{
					vc_object_cache_handle = MEM32(edi - 4u);
					if (vc_object_cache_handle != 0u)
					{
						if (vc_object_cache_handle != vcObjectCacheHandle)
						{
							if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
								ecx = 0u;
							else
							{
								vcObjectCacheHandle = vc_object_cache_handle;
								vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
								vcObjectCacheData = vc_object_cache_data;
								ecx = vc_object_cache_data;
							}
						}
						else
							ecx = vcObjectCacheData;
						MEM32(edi + 0xCu) = MEM32(edi + 4u);
						f0 = x87_round(x87_round(x87_float(stack) * FLOAT_AT(ecx + 8u)) + FLOAT_AT(edi + 4u));
						stack_C = (float)f0;
						MEMF(edi + 4u) = (float)f0;
						if (!(FLOAT_AT(ecx + 8u) > 0.0f))
						{
							if (FLOAT_AT(ecx + 8u) < 0.0f)
							{
								ebx = MEM32(edi + 0x30u);
								eax_2 = (uint16_t)x87_status(stack_C, 0.0f, 0u);
								if ((ebx & 0x20u) == 0u)
								{
									if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
										MEM32(edi + 4u) = 0u;
								}
								else if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
								{
									MEMF(edi + 4u) = (float)x87_CIfmod(0x121143u, stack_C, (double)(int32_t)MEM32(ecx));
									if ((int8_t)ebx < 0)
									{
										t3 = MEM32(edi + 0x2Cu);
										MEM32(edi + 0x2Cu) = t3 - 1u;
										if (t3 == 1u)
											MEM32(edi + 0x30u) = ebx & ~0xA0u;
									}
								}
							}
						}
						else
						{
							ebx = MEM32(edi + 0x30u);
							if ((ebx & 0x20u) == 0u)
							{
								f0 = (double)(int32_t)(MEM32(ecx) - 1u);
								if (stack_C >= f0)
									MEMF(edi + 4u) = (float)f0;
							}
							else
							{
								stack_8 = (float)(double)(int32_t)MEM32(ecx);
								if (stack_C >= stack_8)
								{
									MEMF(edi + 4u) = (float)x87_CIfmod(0x1210D3u, stack_C, stack_8);
									if ((int8_t)ebx < 0)
									{
										t4 = MEM32(edi + 0x2Cu);
										MEM32(edi + 0x2Cu) = t4 - 1u;
										if (t4 == 1u)
											MEM32(edi + 0x30u) = ebx & ~0xA0u;
									}
								}
							}
						}
					}
				}
				eax = MEM32(edi + 0x30u);
				if ((eax & 8u) != 0u)
				{
					ecx = MEM32(edi + 0x1Cu);
					edx = MEM32(edi + 0x18u);
					if (ecx + edx <= esi)
					{
						eax &= ~8u;
						MEM32(edi + 0x34u) = 0x3F800000u;
						MEM32(edi + 0x30u) = eax;
						if ((eax & 0x20u) != 0u && (eax & 1u) != 0u)
							MEM32(stack_10 + 0xF4u) = ebp + 1u;
					}
					else
					{
						eax = esi - edx;
						f0 = (double)(int32_t)eax;
						if ((int32_t)eax < 0)
							f0 = x87_round(f0 + 4.2949673e+09f);
						f1 = (double)(int32_t)ecx;
						if ((int32_t)ecx < 0)
							f1 = x87_round(f1 + 4.2949673e+09f);
						MEMF(edi + 0x34u) = (float)x87_round(f0 / f1);
					}
				}
				if ((MEM8(edi + 0x30u) & 0x10u) != 0u)
				{
					eax = MEM32(edi + 0x24u);
					ecx = MEM32(edi + 0x20u);
					if (eax - ecx < esi)
					{
						eax -= esi;
						f0 = (double)(int32_t)eax;
						if ((int32_t)eax < 0)
							f0 = x87_round(f0 + 4.2949673e+09f);
						f1 = (double)(int32_t)ecx;
						if ((int32_t)ecx < 0)
							f1 = x87_round(f1 + 4.2949673e+09f);
						MEMF(edi + 0x34u) = (float)x87_round(f0 / f1);
					}
				}
				ebx = stack_10;
			}
			else
			{
				eax = MEM32(ebx + 0xF4u);
				if ((int32_t)ebp < (int32_t)eax)
				{
					eax = eax - ebp - 1u;
					if ((int32_t)eax > 0)
						x86_call(crt_memmove, 0x00120EE1u, 3, edi - 8u, edi + 0x3Cu, eax * 0x44u);
					MEM32(ebx + 0xF4u) = MEM32(ebx + 0xF4u) - 1u;
				}
			}
			ebp--;
			edi -= 0x44u;
		} while ((int32_t)ebp >= 0);
		ecx = MEM32(ebx + 0xC0u) | 1u;
		MEM32(ebx + 0xF0u) = esi;
		MEM32(ebx + 0xC0u) = ecx;
		if ((ecx & 1u) != 0u)
			MeshUpdateSkinning(ebx);
		eax = vcSceneObjectRefresh(handle_3, 1u, 0u);
		return eax;
	}
	return eax;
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
	bool L_12151C = false;
	uint32_t zero = 0;
	uint32_t camera_2 = 0, draw_record = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, forward = 0, frame = 0, handle_2 = 0, i = 0, ignored = 0, ignored_2 = 0, j = 0, part = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vector3 = 0;
	uint32_t list_index = 0, camera_5 = 0, point_2 = 0, skip_cull_2 = 0, camera_4 = 0, handle_3 = 0;
	uint32_t t3 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x8Cu;
	frame = g_esp;
	local = (ObjectDrawFade_Locals *)XBOX_PTR(frame);
	handle_3 = handle;
	camera_4 = camera;
	skip_cull_2 = skip_cull;
	point_2 = point;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	camera_2 = camera;
	part = 0u;
	local->at_C = 0x7Fu;
	local->at_4 = 0u;
	PlaneSetTransformInverse(frame + 0x2Cu, camera_2 + 0x90u, esi, esi + 0x24u);
	if (skip_cull_2 == 0u)
	{
		BoxClassifyAgainstPlanes(frame + 0x2Cu, esi + 0x60u, &eax, &ignored_2);
		if (eax == part)
		{
			g_esp = g_esp + 0x8Cu;
			return eax;
		}
		zero = eax - 2u == 0u;
		local->at_C = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	local->at_0.u = frame + 0x2Cu;
	BoxGetCornersByDirection(esi + 0x60u, frame + 0x2Cu, frame + 0x14u, frame + 0x20u, &ignored, &ignored_2);
	edx = frame + 0x14u;
	local->at_8.u = edx;
	ebx = local->at_0.u;
	ecx = local->at_8.u;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	local->at_10.f = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	forward = camera_2 + 0x290u;
	local->at_8.u = forward;
	ebx = local->at_8.u;
	vector3 = point_2;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	local->at_0.f = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3))));
	ecx = MEM32(esi + 0xC0u);
	local->at_8.f = (float)x87_round(x87_round(x87_float(local->at_0.u) - FLOAT_AT(forward + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((ecx & 8u) == 0u)
	{
		if ((ecx & 0x10u) == 0u)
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
			edx = MEM32(esi + 0x478u);
			edi = vcGameTime;
			eax = MEM32(esi + 0x474u) + edx;
			local->at_4 = 1u;
			if (eax <= edi)
			{
				MEM32(esi + 0xC0u) = ecx & ~0x10u;
				local->at_0.u = 0x3F800000u;
			}
			else
			{
				eax -= edi;
				local->at_10.u = eax;
				f0 = (double)(int32_t)local->at_10.u;
				if ((int32_t)eax < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				local->at_10.u = edx;
				f1 = (double)(int32_t)local->at_10.u;
				if ((int32_t)edx < 0)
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
		ecx = MEM32(esi + 0x478u);
		edx = vcGameTime;
		eax = MEM32(esi + 0x474u) + ecx;
		local->at_4 = 1u;
		if (eax <= edx)
		{
			g_esp = g_esp + 0x8Cu;
			return eax;
		}
		eax -= edx;
		local->at_10.u = eax;
		f0 = (double)(int32_t)local->at_10.u;
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_10.u = ecx;
		f1 = (double)(int32_t)local->at_10.u;
		if ((int32_t)ecx < 0)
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
	if ((int32_t)MEM32(esi + 0x6BCu) > 0)
	{
		ebx = esi + 0x49Cu;
		do
		{
			vc_object_cache_handle = MEM32(ebx - 0x20u);
			if (vc_object_cache_handle == vcObjectCacheHandle)
			{
				edi = vcObjectCacheData;
				L_12151C = true;
			}
			if (L_12151C || (vc_object_cache_handle != 0u && (vc_object_cache_handle & ~0xFFFFFFu) == 0u))
			{
				if (!L_12151C)
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					edx = vcClassByType(vc_object_cache_handle >> 16);
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
					vcObjectCacheData = vc_object_cache_data;
					edi = vc_object_cache_data;
				}
				L_12151C = false;
				if (edi != 0u)
				{
					eax = local->at_4;
					MEM32(ebx - 0x1Cu) = eax;
					t3 = eax & 1u;
					eax = t3;
					if (t3 != 0u)
					{
						edx = local->at_0.u;
						MEM32(ebx) = edx;
					}
					if (eax == 0u)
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
						MEM32(ebx) = local->at_0.u;
						camera_5 = camera_4;
					}
					draw_record = ArrayAppendSlot(edx, camera_5, list_index);
					DrawRecord_depth(draw_record) = local->at_8.f;
					DrawRecord_draw(draw_record) = MeshDrawIndexed_VA;
					DrawRecord_object(draw_record) = handle_3;
					DrawRecord_part(draw_record) = part;
					DrawRecord_sort_order(draw_record) = MEM32(edi + 0x40u);
					edx = MEM32(ebx - 0x20u);
					ecx = local->at_C;
					DrawRecord_sort_handle(draw_record) = edx;
					MEM32(draw_record + 0x54u) = ecx;
				}
			}
			ebx += 0x24u;
			part++;
		} while ((int32_t)part < (int32_t)MEM32(esi + 0x6BCu));
	}
	eax = MEM32(esi + 0xC8u);
	ecx = MEM32(esi + 0xCCu);
	i = 0u;
	local->at_0.u = ecx;
	local->at_C = 0u;
	if ((int32_t)eax <= 0)
	{
		eax = SceneGraphCollectValidObjects(esi, esi + 0x60u, point_2);
		g_esp = g_esp + 0x8Cu;
		return eax;
	}
	local->at_4 = i;
	do
	{
		vc_object_cache_handle = MEM32(ecx);
		if (vc_object_cache_handle != 0u && (MEM8(ecx + 0xCu) & 4u) == 0u)
		{
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					edx = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					edx = vc_object_cache_data;
				}
			}
			else
				edx = vcObjectCacheData;
			ebp = MEM32(edx + 8u);
			ecx = 0u;
			j = 0u;
			if ((int32_t)ebp > 0)
			{
				ebx = edx + 0x18u;
				do
				{
					if (FLOAT_AT(ebx) < 0.0f || FLOAT_AT(ebx) > x87_float(local->at_8.u))
						break;
					ecx += MEM32(edx + 4u);
					ebx += 4u;
					j++;
				} while ((int32_t)j < (int32_t)ebp);
				i = local->at_C;
			}
			if ((int32_t)ecx < (int32_t)MEM32(edx + 0xCu))
			{
				ecx = MEM32(esi + 0xCCu);
				ebp = local->at_4;
				vc_object_cache_handle = MEM32(ecx + ebp);
				ecx += ebp;
				if (vc_object_cache_handle != 0u && (MEM8(ecx + 0xCu) & 4u) == 0u)
				{
					if (vc_object_cache_handle != vcObjectCacheHandle)
					{
						if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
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
					if ((MEM8(eax) & 1u) != 0u)
						SkinMeshVertices(esi, i, j, eax);
				}
			}
		}
		eax = MEM32(esi + 0xC8u);
		edi = local->at_4 + 0x138u;
		ecx = local->at_0.u + 0x138u;
		i++;
		local->at_C = i;
		local->at_4 = edi;
		local->at_0.u = ecx;
	} while ((int32_t)i < (int32_t)eax);
	eax = SceneGraphCollectValidObjects(esi, esi + 0x60u, point_2);
	g_esp = g_esp + 0x8Cu;
	return eax;
}

/* Copies the sub-objects of the object in arg1 into arg0: releases the child at +0xBC, frees and
   reallocates the +0xCC/+0xD0 arrays from the cache data, then calls MultiSubObjectSetGroup and
   MultiSubObjectSetElement per entry and finishes with MultiSubObjectCollectElementIds and
   MultiSubObjectUpdateBounds. */
void MultiSubObjectAssign(uint32_t handle, uint32_t model_handle)
{
	uint32_t eax = 0, ebp = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, i = 0, j = 0, model_handle_2 = 0, ptr = 0, vc_class = 0, vc_class_2 = 0, vc_object_cache_data = 0;
	uint32_t stack_1FFFFC = 0, handle_3 = 0;

	handle_3 = handle;
	eax = vcObjectCacheHandle;
	handle_2 = handle;
	if (handle_2 != eax)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			ebp = vcObjectCacheData;
			esi = 0u;
		}
		else
		{
			vc_class_2 = vcClassByType(handle_2 >> 16);
			eax = handle_2;
			vcObjectCacheHandle = eax;
			ebp = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = ebp;
			esi = ebp;
		}
	}
	else
	{
		ebp = vcObjectCacheData;
		esi = ebp;
	}
	model_handle_2 = model_handle;
	if (model_handle_2 != eax)
	{
		if (model_handle_2 == 0u || (model_handle_2 & ~0xFFFFFFu) != 0u)
			stack_1FFFFC = 0u;
		else
		{
			vc_class = vcClassByType(model_handle_2 >> 16);
			vcObjectCacheHandle = model_handle_2;
			vc_object_cache_data = MEM32((model_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_object_cache_data;
			stack_1FFFFC = vc_object_cache_data;
		}
		ebp = stack_1FFFFC;
	}
	else
		stack_1FFFFC = ebp;
	vcObjectAddRef(model_handle_2);
	vcObjectRelease(MEM32(esi + 0xBCu));
	edx = MEM32(esi + 0xD0u);
	MEM32(esi + 0xBCu) = model_handle_2;
	g_edx = edx;
	x86_call(crt_free, 0x001217F5u, 1, edx);
	edx = g_edx;
	edi = 0u;
	ptr = MEM32(esi + 0xCCu);
	MEM32(esi + 0xD0u) = 0u;
	g_edx = edx;
	x86_call(crt_free, 0x00121809u, 1, ptr);
	edx = g_edx;
	MEM32(esi + 0xCCu) = 0u;
	eax = MEM32(ebp);
	if ((int32_t)eax > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x00121821u, 2, eax, 0x40u);
		eax = g_eax;
		edx = g_edx;
		MEM32(esi + 0xD0u) = eax;
	}
	eax = MEM32(ebp + 0xCu);
	if ((int32_t)edi < (int32_t)eax)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x00121839u, 2, eax, 0x40u);
		eax = g_eax;
		edx = g_edx;
		MEM32(esi + 0xD4u) = eax;
	}
	eax = MEM32(ebp + 4u);
	MEM32(esi + 0xC8u) = eax;
	if ((int32_t)edi < (int32_t)eax)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0012185Au, 2, eax, 0x138u);
		eax = g_eax;
		MEM32(esi + 0xCCu) = eax;
	}
	edi = MEM32(ebp + 0x10u);
	MultiSubObjectRebuildMatrices(handle_2);
	i = 0u;
	if ((int32_t)MEM32(ebp + 4u) > 0)
	{
		do
		{
			MultiSubObjectSetGroup(handle_3, i, MEM32(edi + 4u), MEM32(edi));
			j = 0u;
			if ((int32_t)MEM32(edi + 8u) > 0)
			{
				ebp = edi + 0xCu;
				do
				{
					MultiSubObjectSetElement(handle_3, i, j, MEM32(ebp));
					ebp += 4u;
					j++;
				} while ((int32_t)j < (int32_t)MEM32(edi + 8u));
				ebp = stack_1FFFFC;
			}
			edi += 0x2Cu;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(ebp + 4u));
	}
	esi = handle_3;
	MultiSubObjectCollectElementIds(esi);
	MultiSubObjectUpdateBounds(esi);
}

/* Resolves the object's cache data and loops over the child count at +0x290 calling ObjectSetNodeEnabled
   with a zero argument for each index, removing the sub-object's children. */
void MultiSubObjectRemoveChildren(uint32_t handle)
{
	uint32_t ebx = 0, handle_2 = 0, i = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		i = 0u;
		if ((int32_t)MEM32(ebx + 0x290u) > 0)
		{
			do
			{
				ObjectSetNodeEnabled(handle_2, i, 0u);
				i++;
			} while ((int32_t)i < (int32_t)MEM32(ebx + 0x290u));
		}
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		i = 0u;
		if ((int32_t)MEM32(ebx + 0x290u) > 0)
		{
			do
			{
				ObjectSetNodeEnabled(handle_2, i, 0u);
				i++;
			} while ((int32_t)i < (int32_t)MEM32(ebx + 0x290u));
		}
		return;
	}
	vc_class = vcClassByType(handle_2 >> 16);
	vcObjectCacheHandle = handle_2;
	ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = ebx;
	i = 0u;
	if ((int32_t)MEM32(ebx + 0x290u) > 0)
	{
		do
		{
			ObjectSetNodeEnabled(handle_2, i, 0u);
			i++;
		} while ((int32_t)i < (int32_t)MEM32(ebx + 0x290u));
	}
}

/* Finds a free slot for the object with MotionListFindFreeSlot and, when arg1 is greater than 1, sets
   the slot's 0xA0 flags and stores arg1-1 as its count at +0x34, otherwise clearing those flags. */
void MotionListAllocateSlot(uint32_t handle, uint32_t play_count)
{
	uint32_t handle_2 = 0, motion_list_entry = 0, play_count_2 = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle && handle_2 != 0u && (handle_2 & ~0xFFFFFFu) == 0u)
	{
		vc_class = vcClassByType(handle_2 >> 16);
		vcObjectCacheHandle = handle_2;
		vcObjectCacheData = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	motion_list_entry = MotionListFindFreeSlot(handle_2);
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
	uint32_t eax = 0, ebx = 0, esi = 0, groups = 0, i = 0, j = 0, vc_class = 0, vc_multi_sub_object = 0, vc_object_cache_data = 0;
	uint32_t stack = 0, i_2 = 0, handle_2 = 0;

	handle_2 = handle;
	ebx = handle;
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == 0u || (ebx & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vc_class = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			vc_object_cache_data = MEM32((ebx & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_object_cache_data;
			stack = vc_object_cache_data;
		}
		esi = stack;
	}
	else
	{
		esi = vcObjectCacheData;
		stack = esi;
	}
	vc_multi_sub_object = source;
	MEMF(esi + 0xC4u) = vcMultiSubObject_hit_radius(vc_multi_sub_object);
	MultiSubObjectAssign(ebx, vcMultiSubObject_main_object(vc_multi_sub_object));
	ObjectSetNodeArray(ebx, vcMultiSubObject_aim_node_count(vc_multi_sub_object), vc_multi_sub_object + 0x294u);
	i = 0u;
	i_2 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) > 0)
	{
		esi = 0u;
		do
		{
			groups = vcMultiSubObject_groups(vc_multi_sub_object);
			j = 0u;
			if ((int32_t)MEM32(esi + groups + 8u) > 0)
			{
				ebx = 0u;
				do
				{
					eax = MEM32(esi + ebx + groups + 0x10u);
					if (MEM32(MEM32(stack + 0xCCu) + esi + ebx + 0x10u) != eax)
					{
						MultiSubObjectSetElement(handle_2, i, j, eax);
						i = i_2;
					}
					groups = vcMultiSubObject_groups(vc_multi_sub_object);
					ebx += 0x24u;
					j++;
				} while ((int32_t)j < (int32_t)MEM32(esi + groups + 8u));
				ebx = handle_2;
			}
			esi += 0x138u;
			i++;
			i_2 = i;
		} while ((int32_t)i < vcMultiSubObject_group_count(vc_multi_sub_object));
		esi = stack;
	}
	MEM32(esi + 0xE4u) = 0u;
	MEM32(esi + 0xE8u) = 0u;
	MEM32(esi + 0xECu) = 0u;
	MEM32(esi + 0xD8u) = 0u;
	MEM32(esi + 0xDCu) = 0u;
	MEM32(esi + 0xE0u) = 0u;
	MultiSubObjectRebuildMatrices(ebx);
	vcSceneObjectCopy(ebx, vc_multi_sub_object);
	return esi;
}

/* The load callback of vcMultiSubObject (version 7 or later, else 0): reads a triple, a matrix and a
   word (and, before version 8, a box), loads its main object (vcObjectLoad, MultiSubObjectAssign),
   rebuilds its matrices and bounds (MultiSubObjectRebuildMatrices, MultiSubObjectUpdateBounds) and sets
   its transform. Hands back 1. */
uint32_t vcMultiSubObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t multi_sub_object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0, object_handle_2 = 0, position = 0, vc_multi_sub_object = 0, version_2 = 0;
	uint32_t handle_2 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	handle_2 = handle;
	version_2 = version;
	if (version_2 < 7u)
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	vc_multi_sub_object = multi_sub_object;
	file_2 = file;
	position = vc_multi_sub_object + 0x24u;
	FileReadTriples(file_2, position, 1u, &ignored, &ignored_2);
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
	edi = handle_2;
	MultiSubObjectAssign(edi, object_handle);
	vcObjectRelease(object_handle);
	MultiSubObjectRebuildMatrices(edi);
	MultiSubObjectUpdateBounds(edi);
	eax = vc_multi_sub_object + 0x60u;
	ebx = eax;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FE00000u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FE00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FE00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = vc_multi_sub_object + 0x6Cu;
	ebx = eax;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FE00000u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FE00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FE00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	eax = vc_multi_sub_object + 0x78u;
	ebx = eax;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FA00000u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FA00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FA00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	eax = vc_multi_sub_object + 0x84u;
	ebx = eax;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FA00000u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FA00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FA00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	SceneObjectSetTransform(edi, vc_multi_sub_object, position);
	g_esp = g_esp + 0x18u;
	return 1u;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4[9];
	uint32_t at_28[5];
	uint8_t at_3C;
	uint8_t gap_3D[19];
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
	uint8_t ecx_2 = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcMultiSubObject_Register_Locals *)XBOX_PTR(frame);
	edx = MEM32(VcMultiSubObjectText_VA + 0x8u);
	x86_rep_stos32(frame + 0x28u, 0u, 0x17u);
	eax = MEM32(VcMultiSubObjectText_VA);
	ecx = MEM32(VcMultiSubObjectText_VA + 0x4u);
	local->at_28[3] = edx;
	local->at_28[1] = eax;
	eax = MEM32(VcMultiSubObjectText_VA + 0xCu);
	local->at_28[2] = ecx;
	ecx_2 = MEM8(VcMultiSubObjectText_VA + 0x10u);
	edx = frame + 0x28u;
	local->at_58[0] = 4u;
	local->at_58[3] = vcMultiSubObject_Collect_VA;
	local->at_7C = vcMultiSubObject_GetSize_VA;
	local->at_58[1] = vcMultiSubObject_Create_VA;
	local->at_74 = vcMultiSubObject_Copy_VA;
	local->at_58[2] = vcMultiSubObject_Destroy_VA;
	local->at_58[4] = vcMultiSubObject_Load_VA;
	local->at_58[5] = vcMultiSubObject_Reload_VA;
	local->at_28[0] = 0xCu;
	local->at_28[4] = eax;
	local->at_3C = ecx_2;
	local->at_50 = 8u;
	vcRegisterClass(edx, 0x100u);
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
	uint32_t edi = 0, name_2 = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, object_name = 0, vc_class = 0;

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
			edi = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_3 >> 16);
			vcObjectCacheHandle = object_handle_3;
			edi = MEM32((object_handle_3 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	MultiSubObjectRebuildMatrices(object_handle_3);
	MultiSubObjectUpdateBounds(object_handle_3);
	SceneObjectSetTransform(object_handle_3, edi, edi + 0x24u);
	return object_handle_3;
}

/* ORs arg2 with the result of vcObjectCollectChanged on the child object held at arg1+0xBC, accumulating
   a changed flag. */
uint32_t MultiSubObjectCollectChanged(uint32_t multi_sub_object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, main_object = 0;

	main_object = vcMultiSubObject_main_object(multi_sub_object);
	eax = vcObjectCollectChanged(main_object, list);
	eax |= changed;
	return eax;
}

/* Frees the two pointers of the sub-object record at index arg1 (stride 0x138 at arg0+0xCC+0x130) with
   crt_free and clears them. */
uint32_t MultiSubObjectFreeEntry(uint32_t object, uint32_t index)
{
	uint32_t edx = 0, esi = 0;

	edx = vcMultiSubObject_groups(object);
	esi = index * 0x138u + edx + 0x130u;
	g_edx = edx;
	x86_call(crt_free, 0x00140794u, 1, MEM32(esi));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0014079Du, 1, MEM32(esi + 4u));
	edx = g_edx;
	MEM32(esi) = 0u;
	MEM32(esi + 4u) = 0u;
	return edx;
}

void vcMultiSubObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMultiSubObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMultiSubObject_Destroy(g_edx, ARG32(0), ARG32(1));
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
	g_edx = MultiSubObjectFreeEntry(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
