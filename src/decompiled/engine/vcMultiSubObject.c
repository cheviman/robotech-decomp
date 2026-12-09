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
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x6C0u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0011D25Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x14u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x0011D26Cu, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The destroy callback of vcMultiSubObject: lets go of the object and the elements of each of its groups
   (count at +0xC8, 0x138 bytes each at +0xCC) and frees their entries, then takes it out of the scene,
   lets go of its main object (+0xBC) and the objects it refers to, and frees the record. */
uint32_t vcMultiSubObject_Destroy(uint32_t edx, uint32_t handle, uint32_t multi_sub_object)
{
	uint32_t bone_matrices = 0, eax = 0, ebx = 0, edi = 0, edx_2 = 0, esi = 0, groups = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, main_object = 0, ptr = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0, vc_multi_sub_object_3 = 0;
	uint32_t stack_1FFFFC = 0, saved_handle = 0;

	saved_handle = handle;
	stack_1FFFFC = multi_sub_object;
	vc_multi_sub_object = stack_1FFFFC;
	esi = vcMultiSubObject_groups(vc_multi_sub_object);
	ebx = 0u;
	stack_1FFFFC = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) > 0)
	{
		do
		{
			eax = MEM32(esi);
			if (eax != 0u)
			{
				handle = eax;
				x86_call(vcObjectRelease_entry, 0x0011D2ACu, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				edi = 0u;
				if ((int32_t)MEM32(esi + 8u) > 0)
				{
					ebx = esi + 0x10u;
					do
					{
						handle = MEM32(ebx);
						x86_call(vcObjectRelease_entry, 0x0011D2C8u, 1, handle);
						ignored = g_eax;
						ignored_2 = g_ecx;
						ignored_3 = g_edx;
						ebx += 0x24u;
						edi++;
					} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
					ebx = stack_1FFFFC;
				}
				index = ebx;
				vc_multi_sub_object_2 = vc_multi_sub_object;
				edx = MultiSubObjectFreeEntry(vc_multi_sub_object_2, index);
			}
			esi += 0x138u;
			ebx++;
			stack_1FFFFC = ebx;
		} while ((int32_t)ebx < vcMultiSubObject_group_count(vc_multi_sub_object));
	}
	bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	g_edx = edx;
	x86_call(crt_free, 0x0011D305u, 1, bone_matrices);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = vcMultiSubObject_hit_matrices(vc_multi_sub_object);
	ptr = edx_2;
	g_edx = edx_2;
	x86_call(crt_free, 0x0011D311u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	groups = vcMultiSubObject_groups(vc_multi_sub_object);
	g_edx = edx_2;
	x86_call(crt_free, 0x0011D31Du, 1, groups);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	x86_call(vcObjectRelease_entry, 0x0011D329u, 1, main_object);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	edx_2 = saved_handle;
	vc_multi_sub_object_3 = vc_multi_sub_object;
	handle = edx_2;
	g_edx = edx_2;
	x86_call(vcSceneObjectRemove_entry, 0x0011D334u, 2, handle, vc_multi_sub_object_3);
	edx_2 = g_edx;
	esi = 0u;
	edi = vc_multi_sub_object + 0xE4u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		handle = eax;
		g_edx = edx_2;
		x86_call(vcObjectRelease_entry, 0x0011D34Cu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		edi += 4u;
		esi++;
	} while ((int32_t)esi < 3);
	esi = 0u;
	edi = vc_multi_sub_object + 0xD8u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		handle = eax;
		g_edx = edx_2;
		x86_call(vcObjectRelease_entry, 0x0011D36Cu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		edi += 4u;
		esi++;
	} while ((int32_t)esi < 3);
	vc_multi_sub_object_2 = vc_multi_sub_object;
	g_edx = edx_2;
	x86_call(crt_free, 0x0011D37Eu, 1, vc_multi_sub_object_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The collect callback of vcMultiSubObject: collects its main object (+0xBC) and the object and every
   element of each group (vcObjectCollectChanged) and hands back the changed bits it was given with
   theirs. */
uint32_t vcMultiSubObject_Collect(uint32_t multi_sub_object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, main_object = 0, vc_collect_list = 0, vc_multi_sub_object = 0;
	uint32_t saved_list = 0, stack_1FFFF8 = 0, saved_multi_sub_object = 0;

	saved_multi_sub_object = multi_sub_object;
	stack_1FFFF8 = changed;
	saved_list = list;
	vc_multi_sub_object = multi_sub_object;
	esi = vcMultiSubObject_groups(vc_multi_sub_object);
	vc_collect_list = list;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	eax = x86_call(vcObjectCollectChanged_entry, 0x0011D3AEu, 2, main_object, vc_collect_list);
	ebp = stack_1FFFF8 | eax;
	stack_1FFFF8 = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) <= 0)
	{
		eax = ebp;
		return eax;
	}
	do
	{
		vc_collect_list = saved_list;
		handle = MEM32(esi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x0011D3DDu, 2, handle, vc_collect_list);
		ebp |= eax;
		edi = 0u;
		if ((int32_t)MEM32(esi + 8u) > 0)
		{
			ebx = esi + 0x10u;
			do
			{
				vc_collect_list = saved_list;
				handle = MEM32(ebx);
				eax = x86_call(vcObjectCollectChanged_entry, 0x0011D3FDu, 2, handle, vc_collect_list);
				ebp |= eax;
				edi++;
				ebx += 0x24u;
			} while ((int32_t)edi < (int32_t)MEM32(esi + 8u));
			vc_multi_sub_object = saved_multi_sub_object;
		}
		eax = stack_1FFFF8 + 1u;
		esi += 0x138u;
		stack_1FFFF8 = eax;
	} while ((int32_t)eax < vcMultiSubObject_group_count(vc_multi_sub_object));
	eax = ebp;
	return eax;
}

/* The reload callback of vcMultiSubObject: skips the placement the file holds (0x34 bytes, 0x18 more
   before version 8) and reloads its main object (+0xBC). Hands back 1. */
uint32_t vcMultiSubObject_Reload(uint32_t file, uint32_t version, uint32_t multi_sub_object)
{
	uint32_t bytes = 0, eax = 0, file_2 = 0, file_3 = 0, handle = 0;
	uint32_t saved_multi_sub_object = 0, saved_version = 0;

	saved_version = version;
	saved_multi_sub_object = multi_sub_object;
	file_2 = file;
	bytes = 0x34u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x0011D44Du, 2, file_3, bytes);
	if (saved_version < 8u)
	{
		bytes = 0x18u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x0011D461u, 2, file_3, bytes);
	}
	handle = MEM32(saved_multi_sub_object + 0xBCu);
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x0011D475u, 2, file_3, handle);
	eax = 1u;
	return eax;
}

/* When bit 2 of the byte at esi+0x90 is clear, filters the valid objects of the arrays at esi+0xD8 and
   esi+0xE4 with ObjectArrayFilterValidObjects and collects them with
   SceneGraphCollectObjectsWithTransform, returning the number collected. */
uint32_t SceneGraphCollectValidObjects(uint32_t esi, uint32_t query_box, uint32_t query_sphere)
{
	uint32_t capacity = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, flagged_only = 0, handles = 0, handles_2 = 0, level_box = 0, position = 0, present_count = 0, present_handles = 0, second_capacity = 0, second_count = 0, second_handles = 0, second_present_count = 0, second_present_handles = 0, sphere = 0, sphere_2 = 0, vc_scene_object = 0;
	uint32_t saved_query_sphere = 0, saved_query_box = 0;

	g_esp = g_esp - 8u;
	saved_query_box = query_box;
	saved_query_sphere = query_sphere;
	eax = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	if ((MEM8(vcSceneObject_flags_VA(esi)) & 2u) == 0u)
	{
		sphere = query_sphere;
		ebx = esi + 0xD8u;
		handles = ebx;
		count = 3u;
		eax = ObjectArrayFilterValidObjects(count, handles, sphere);
		sphere = saved_query_sphere;
		ebp = esi + 0xE4u;
		handles = ebp;
		count = 3u;
		edi = eax;
		eax = ObjectArrayFilterValidObjects(count, handles, sphere);
		second_count = g_esp;
		count_2 = g_esp + 4u;
		flagged_only = 1u;
		second_present_handles = ebp;
		second_present_count = eax;
		present_handles = ebx;
		present_count = edi;
		second_handles = esi + eax * 4u + 0xE4u;
		second_capacity = 3u - eax;
		handles_2 = esi + edi * 4u + 0xD8u;
		capacity = 3u - edi;
		sphere_2 = saved_query_sphere;
		level_box = saved_query_box;
		position = esi + 0x24u;
		vc_scene_object = esi;
		eax = SceneGraphCollectObjectsWithTransform(vc_scene_object, position, level_box, sphere_2, capacity, handles_2, second_capacity, second_handles, present_count, present_handles, second_present_count, second_present_handles, flagged_only, count_2, second_count);
	}
	g_esp = g_esp + 8u;
	return eax;
}

/* Removes the entry at index ecx from the motion list whose count is at esi+0xF4 and whose 0x44-byte
   entries start at esi+0xF8, memmoving the following entries down and decrementing the count. */
void MotionListRemoveAt(uint32_t ecx, uint32_t esi)
{
	uint32_t count = 0, destination = 0, eax = 0, source = 0;

	eax = MEM32(esi + 0xF4u);
	if ((int32_t)eax <= (int32_t)ecx)
		return;
	eax = eax - ecx - 1u;
	if ((int32_t)eax > 0)
	{
		ecx = ecx * 0x44u + esi;
		count = eax * 0x44u;
		source = ecx + 0x13Cu;
		destination = ecx + 0xF8u;
		x86_call(crt_memmove, 0x0011D53Du, 3, destination, source, count);
	}
	MEM32(esi + 0xF4u) = MEM32(esi + 0xF4u) - 1u;
}

/* Inserts a zeroed motion entry at index eax in the motion list at ebx+0xF8 (memmoving the following
   0x44-byte entries up and incrementing the count at ebx+0xF4, capped at 6). */
void MotionListInsertAt(uint32_t eax, uint32_t ebx)
{
	uint32_t count = 0, destination = 0, eax_2 = 0, ecx = 0, esi = 0, source = 0;

	esi = eax;
	eax_2 = MEM32(ebx + 0xF4u);
	if ((int32_t)eax_2 >= 5)
		eax_2 = 5u;
	eax_2 -= esi;
	if ((int32_t)eax_2 > 0)
	{
		ecx = esi * 0x44u + ebx;
		count = eax_2 * 0x44u;
		source = ecx + 0xF8u;
		destination = ecx + 0x13Cu;
		x86_call(crt_memmove, 0x0011D588u, 3, destination, source, count);
	}
	x86_rep_stos32(esi * 0x44u + ebx + 0xF8u, 0u, 0x11u);
	eax_2 = MEM32(ebx + 0xF4u);
	if ((int32_t)eax_2 < 6)
		MEM32(ebx + 0xF4u) = eax_2 + 1u;
}

/* Builds a 4x4 rotation matrix at eax from the quaternion at ecx and copies the translation at edx into
   eax+0x30. */
void QuaternionToMatrix(uint32_t eax, uint32_t ecx, uint32_t edx)
{
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f1 = 0, z = 0, t1 = 0;

	f0 = (double)Quaternion_x(ecx);
	f0 = x87_round(f0 + f0);
	f1 = (double)Quaternion_y(ecx);
	f1 = x87_round(f1 + f1);
	z = (double)Quaternion_z(ecx);
	stack_20 = float_to_bits((float)x87_round(z + z));
	stack = float_to_bits((float)x87_round(f0 * (double)Quaternion_x(ecx)));
	stack_8 = float_to_bits((float)x87_round(f1 * (double)Quaternion_y(ecx)));
	stack_18 = float_to_bits((float)x87_round(x87_float(stack_20) * (double)Quaternion_z(ecx)));
	stack_1C = float_to_bits((float)x87_round(f1 * (double)Quaternion_x(ecx)));
	stack_14 = float_to_bits((float)x87_round(x87_float(stack_20) * (double)Quaternion_x(ecx)));
	stack_C = float_to_bits((float)x87_round(x87_float(stack_20) * (double)Quaternion_y(ecx)));
	t1 = f1;
	stack_10 = float_to_bits((float)x87_round(f0 * (double)Quaternion_w(ecx)));
	f0 = x87_round(t1 * (double)Quaternion_w(ecx));
	f1 = x87_round(x87_float(stack_20) * (double)Quaternion_w(ecx));
	Matrix4x4_translation_x_BITS(eax) = Vector3_x_BITS(edx);
	Matrix4x4_translation_y_BITS(eax) = Vector3_y_BITS(edx);
	Matrix4x4_translation_z_BITS(eax) = Vector3_z_BITS(edx);
	Matrix4x4_xx(eax) = (float)x87_round(1.0 - x87_round(x87_float(stack_18) + x87_float(stack_8)));
	Matrix4x4_xw_BITS(eax) = 0u;
	Matrix4x4_yw_BITS(eax) = 0u;
	Matrix4x4_zw_BITS(eax) = 0u;
	Matrix4x4_translation_w_BITS(eax) = 0x3F800000u;
	Matrix4x4_yx(eax) = (float)x87_round(x87_float(stack_1C) - f1);
	Matrix4x4_zx(eax) = (float)x87_round(f0 + x87_float(stack_14));
	Matrix4x4_xy(eax) = (float)x87_round(f1 + x87_float(stack_1C));
	Matrix4x4_yy(eax) = (float)x87_round(1.0 - x87_round(x87_float(stack_18) + x87_float(stack)));
	Matrix4x4_zy(eax) = (float)x87_round(x87_float(stack_C) - x87_float(stack_10));
	Matrix4x4_xz(eax) = (float)x87_round(x87_float(stack_14) - f0);
	Matrix4x4_yz(eax) = (float)x87_round(x87_float(stack_10) + x87_float(stack_C));
	Matrix4x4_zz(eax) = (float)x87_round(1.0 - x87_round(x87_float(stack_8) + x87_float(stack)));
}

/* Hands back the size of a vcMultiSubObject: its main object's record, 0x138 bytes for each group, and
   with a what to count the size of the main object and of every group's object and elements. */
uint32_t vcMultiSubObject_GetSize(uint32_t multi_sub_object, uint32_t what)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, groups = 0, handle = 0, main_object = 0, main_object_2 = 0, vc_multi_sub_object = 0, what_2 = 0;
	uint32_t stack = 0, saved_what = 0, stack_1FFFFC = 0;

	stack_1FFFFC = multi_sub_object;
	saved_what = what;
	vc_multi_sub_object = stack_1FFFFC;
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	if (main_object != vcObjectCacheHandle)
	{
		if (main_object == 0u || (main_object & ~0xFFFFFFu) != 0u)
		{
			eax = 0u;
			return eax;
		}
		vcObjectCacheHandle = main_object;
		eax = MEM32((main_object & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(main_object >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
	}
	else
		eax = vcObjectCacheData;
	ebx = 0u;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	esi = what;
	edi = ((MEM32(eax + 0xCu) + MEM32(eax) + 0x1Bu) << 6) + vcMultiSubObject_group_count(vc_multi_sub_object) * 0x138u;
	if (esi == ebx)
	{
		eax = edi;
		return eax;
	}
	what_2 = esi;
	main_object_2 = vcMultiSubObject_main_object(vc_multi_sub_object);
	eax = x86_call(vcObjectGetSize_entry, 0x0011D844u, 2, main_object_2, what_2);
	edi += eax;
	stack = ebx;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) <= (int32_t)ebx)
	{
		eax = edi;
		return eax;
	}
	groups = vcMultiSubObject_groups(vc_multi_sub_object);
	for (;;)
	{
		what_2 = esi;
		handle = MEM32(ebx + groups);
		eax = x86_call(vcObjectGetSize_entry, 0x0011D871u, 2, handle, what_2);
		edi += eax;
		groups = vcMultiSubObject_groups(vc_multi_sub_object);
		ecx = ebx + groups;
		esi = 0u;
		stack_1FFFFC = edi;
		if ((int32_t)MEM32(ebx + groups + 8u) > 0)
		{
			edi = 0u;
			do
			{
				what_2 = saved_what;
				handle = MEM32(edi + ecx + 0x10u);
				eax = x86_call(vcObjectGetSize_entry, 0x0011D89Fu, 2, handle, what_2);
				edx = stack_1FFFFC + eax;
				groups = vcMultiSubObject_groups(vc_multi_sub_object);
				ecx = ebx + groups;
				stack_1FFFFC = edx;
				edi += 0x24u;
				esi++;
			} while ((int32_t)esi < (int32_t)MEM32(ecx + 8u));
			edi = stack_1FFFFC;
		}
		ebx += 0x138u;
		ecx = stack + 1u;
		stack = ecx;
		if (vcMultiSubObject_group_count(vc_multi_sub_object) <= (int32_t)ecx)
			break;
		esi = saved_what;
	}
	eax = edi;
	return eax;
}

/* Resolves the handle arg0 through vcClassByType into vcObjectCacheHandle and vcObjectCacheData, writing
   the cached object's +0xD8 pointer to arg1 and returning 3. */
uint32_t vcMultiSubObjectGetLights(uint32_t handle, uint32_t fields_out)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		MEM32(fields_out) = vcObjectCacheData + 0xD8u;
		eax = 3u;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(fields_out) = 0xD8u;
		eax = 3u;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(fields_out) = eax + 0xD8u;
	eax = 3u;
	return eax;
}

/* Resolves the handles arg3 and arg0 through vcClassByType, and if the object for arg3 has bit 1 at
   +0x2C and the object for arg0 lacks bit 2 at +0x90, adds arg3 to arg0's three-slot reference array at
   +0xE4 via vcObjectAddRef. */
uint32_t vcMultiSubObjectTakeLight(uint32_t handle, uint32_t reference_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, reference_handle_2 = 0;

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
			ecx = vcClassByType(reference_handle_2 >> 16);
			esi = reference_handle_2;
			vcObjectCacheHandle = esi;
			ecx = MEM32((reference_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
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
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = ecx;
	if (edi == 0u || (MEM8(edi + 0x2Cu) & 1u) == 0u || (MEM8(ebx + 0x90u) & 2u) != 0u)
		return eax;
	esi = 0u;
	ecx = ebx + 0xE4u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == reference_handle_2)
			return eax;
		if (eax == 0u)
			break;
		esi++;
		ecx += 4u;
		if ((int32_t)esi >= 3)
			return eax;
	}
	handle = reference_handle_2;
	x86_call(vcObjectAddRef_entry, 0x0011DA4Du, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(ebx + esi * 4u + 0xE4u) = eax;
	return eax;
}

/* Resolves the object handle at esi+0xBC through vcObjectCacheHandle/vcClassByType and, when the dirty
   bit 4 of esi+0xC0 is set, recomputes the object's per-bone matrices with MatrixMultiply4x4 (using the
   cached transforms at esi+0xD0 and the matrix at esi), then clears that bit. */
uint32_t ObjectUpdateHitMatrices(uint32_t esi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, left = 0, result = 0, right = 0;

	eax = MEM32(esi + 0xBCu);
	ebp = 0u;
	g_esp = g_esp - 0x84u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebp || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp) = ebp;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp) = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		MEM32(g_esp) = eax;
	}
	if ((MEM8(esi + 0xC0u) & 4u) == 0u)
	{
		g_esp = g_esp + 0x84u;
		return eax;
	}
	eax = MEM32(esi + 0xCu);
	ecx = MEM32(esi + 0x18u);
	MEM32(g_esp + 4u) = MEM32(esi);
	edx = MEM32(esi + 4u);
	MEM32(g_esp + 8u) = eax;
	eax = MEM32(esi + 0x10u);
	MEM32(g_esp + 0xCu) = ecx;
	ecx = MEM32(esi + 0x1Cu);
	MEM32(g_esp + 0x14u) = edx;
	edx = MEM32(esi + 8u);
	MEM32(g_esp + 0x18u) = eax;
	eax = MEM32(esi + 0x14u);
	MEM32(g_esp + 0x1Cu) = ecx;
	ecx = MEM32(esi + 0x20u);
	ebx = MEM32(esi + 0xD4u);
	MEM32(g_esp + 0x24u) = edx;
	edx = MEM32(esi + 0x24u);
	MEM32(g_esp + 0x28u) = eax;
	eax = MEM32(esi + 0x28u);
	MEM32(g_esp + 0x2Cu) = ecx;
	ecx = MEM32(esi + 0x2Cu);
	edi = MEM32(g_esp);
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = edx;
	MEM32(g_esp + 0x38u) = eax;
	MEM32(g_esp + 0x3Cu) = ecx;
	MEM32(g_esp + 0x40u) = 0x3F800000u;
	if ((int32_t)MEM32(edi + 0xCu) <= (int32_t)ebp)
	{
		eax = MEM32(esi + 0xC0u) & ~4u;
		MEM32(esi + 0xC0u) = eax;
		g_esp = g_esp + 0x84u;
		return eax;
	}
	edi += 0x1858u;
	do
	{
		eax = MEM32(edi - 0x20u);
		if (eax != 0xFFFFFFFFu)
		{
			right = g_esp + 4u;
			left = (eax << 6) + MEM32(esi + 0xD0u);
			result = g_esp + 0x44u;
			MatrixMultiply4x4(result, left, right);
			right = g_esp + 0x44u;
			left = edi;
			result = ebx;
			MatrixMultiply4x4(result, left, right);
		}
		else
		{
			right = g_esp + 4u;
			left = edi;
			result = ebx;
			MatrixMultiply4x4(result, left, right);
		}
		ebp++;
		edi += 0x80u;
		ebx += 0x40u;
	} while ((int32_t)ebp < (int32_t)MEM32(MEM32(g_esp) + 0xCu));
	eax = MEM32(esi + 0xC0u) & ~4u;
	MEM32(esi + 0xC0u) = eax;
	g_esp = g_esp + 0x84u;
	return eax;
}

/* Resolves the object through vcObjectCacheHandle, gets its sub-object list with
   ObjectUpdateHitMatrices, and for each sub-object passes its transform matrices to
   RayIntersectTransformedBox, returning the first hit result. */
uint32_t vcMultiSubObjectRayHit(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t ray, uint32_t arg2, uint32_t hit)
{
	uint32_t box = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle_2 = 0, hit_2 = 0, position = 0, ray_2 = 0, rotation = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = ray;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = hit;
	ecx = vcObjectCacheHandle;
	eax = MEM32(g_esp + 4u);
	g_esp = g_esp - 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = 0u;
	if (eax != ecx)
	{
		if (eax == edi_2 || (eax & ~0xFFFFFFu) != 0u)
		{
			ebx_2 = vcObjectCacheData;
			esi_2 = 0u;
		}
		else
		{
			ecx = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = ecx;
			ebx_2 = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebx_2;
			esi_2 = ebx_2;
		}
	}
	else
	{
		ebx_2 = vcObjectCacheData;
		esi_2 = ebx_2;
	}
	eax = MEM32(esi_2 + 0xBCu);
	if (eax != ecx)
	{
		if (eax == edi_2 || (eax & ~0xFFFFFFu) != 0u)
			ebx_2 = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx_2 = eax;
		}
	}
	eax = ObjectUpdateHitMatrices(esi_2);
	t1 = MEM32(ebx_2 + 0xCu);
	MEM32(g_esp + 0xCu) = edi_2;
	if ((int32_t)edi_2 < (int32_t)t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp;
		ebp_2 = ebx_2 + 0x1840u;
		for (;;)
		{
			MEMF(g_esp + 0x20u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u));
			MEMF(g_esp + 0x24u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x10u);
			MEMF(g_esp + 0x28u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x20u);
			MEMF(g_esp + 0x2Cu) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 4u);
			MEMF(g_esp + 0x30u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x14u);
			MEMF(g_esp + 0x34u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x24u);
			MEMF(g_esp + 0x38u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 8u);
			MEMF(g_esp + 0x3Cu) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x18u);
			MEMF(g_esp + 0x40u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x28u);
			edx = MEM32(g_esp + 0x54u);
			MEMF(g_esp + 0x14u) = (float)FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x30u);
			f0 = FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x34u);
			eax = MEM32(g_esp + 0x4Cu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEMF(g_esp + 0x1Cu) = (float)f0;
			f0 = FLOAT_AT(edi_2 + MEM32(esi_2 + 0xD4u) + 0x38u);
			ecx = MEM32(g_esp + 0x4Cu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEMF(g_esp + 0x24u) = (float)f0;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			eax = g_esp + 0x30u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			box = MEM32(g_esp);
			rotation = MEM32(g_esp + 4u);
			position = MEM32(g_esp + 8u);
			handle_2 = MEM32(g_esp + 0xCu);
			ray_2 = MEM32(g_esp + 0x10u);
			hit_2 = MEM32(g_esp + 0x14u);
			eax = RayIntersectTransformedBox(box, rotation, position, handle_2, ray_2, hit_2);
			g_esp = g_esp + 0x18u;
			if (eax == 0u || (MEM8(g_esp + 0x50u) & 1u) == 0u)
			{
				ecx = MEM32(ebx_2 + 0xCu);
				eax = MEM32(g_esp + 0x10u) + 1u;
				edi_2 += 0x40u;
				ebp_2 += 0x80u;
				MEM32(g_esp + 0x10u) = eax;
				if ((int32_t)eax < (int32_t)ecx)
					continue;
				break;
			}
			break;
		}
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x34u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Resolves the object through vcObjectCacheHandle, gets its sub-object list with
   ObjectUpdateHitMatrices, and either calls SphereSweepAgainstBox per sub-object (when the object's
   value at +0xC4 is not greater than zero) or SphereSweepAgainstSphere on the object itself. */
uint32_t vcMultiSubObjectSweepHit(uint32_t handle, uint32_t trace)
{
	uint32_t arg3 = 0, box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, mover = 0, object_handle = 0, position = 0, segment = 0, sphere = 0, trace_2 = 0, trace_3 = 0, transform = 0;
	uint32_t stack = 0, stack_48 = 0, saved_trace = 0, saved_handle = 0;
	double f0 = 0, t1 = 0;

	g_esp = g_esp - 0x40u;
	saved_handle = handle;
	saved_trace = trace;
	edx = vcObjectCacheHandle;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != edx)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			ecx = vcObjectCacheData;
			esi = 0u;
		}
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ecx;
			esi = ecx;
		}
	}
	else
	{
		ecx = vcObjectCacheData;
		esi = ecx;
	}
	eax = MEM32(esi + 0xBCu);
	if (eax != edx)
	{
		if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
			stack_48 = edi;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack_48 = eax;
		}
	}
	else
		stack_48 = ecx;
	eax = ObjectUpdateHitMatrices(esi);
	f0 = FLOAT_AT(esi + 0xC4u);
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 > t1))
	{
		ebx = stack_48;
		stack = edi;
		if ((int32_t)MEM32(ebx + 0xCu) <= (int32_t)edi)
		{
			g_esp = g_esp + 0x40u;
			return eax;
		}
		ebp = saved_trace;
		ebx += 0x1840u;
		do
		{
			trace_3 = ebp;
			MEMF(g_esp + 0x1Cu) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u));
			segment = ebp;
			MEMF(g_esp + 0x20u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x10u);
			MEMF(g_esp + 0x24u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x20u);
			MEMF(g_esp + 0x28u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 4u);
			MEMF(g_esp + 0x2Cu) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x14u);
			MEMF(g_esp + 0x30u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x24u);
			MEMF(g_esp + 0x34u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 8u);
			MEMF(g_esp + 0x38u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x18u);
			MEMF(g_esp + 0x3Cu) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x28u);
			MEMF(g_esp) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x30u);
			arg3 = saved_handle;
			MEMF(g_esp + 4u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x34u);
			position = g_esp;
			MEMF(g_esp + 8u) = (float)FLOAT_AT(edi + MEM32(esi + 0xD4u) + 0x38u);
			transform = g_esp + 0x1Cu;
			box = ebx;
			SphereSweepAgainstBox(box, transform, position, arg3, segment, trace_3);
			eax = stack + 1u;
			edi += 0x40u;
			ebx += 0x80u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(stack_48 + 0xCu));
		g_esp = g_esp + 0x40u;
		return eax;
	}
	ecx = MEM32(esi + 0x24u);
	edx = MEM32(esi + 0x28u);
	MEM32(g_esp + 0x18u) = MEM32(esi + 0xC4u);
	MEM32(g_esp + 0x14u) = MEM32(esi + 0x2Cu);
	eax = saved_trace;
	trace_2 = eax;
	mover = eax;
	MEM32(g_esp + 0xCu) = ecx;
	object_handle = handle_2;
	sphere = g_esp + 0xCu;
	MEM32(g_esp + 0x10u) = edx;
	eax = SphereSweepAgainstSphere(sphere, object_handle, mover, trace_2);
	g_esp = g_esp + 0x40u;
	return eax;
}

/* Resolves the object through vcObjectCacheHandle and sets bit 4 of its flags field at +0xC0, returning
   the object. */
uint32_t ObjectSetFlags(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) | 4u;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		MEM32(0xC0u) = MEM32(0xC0u) | 4u;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) | 4u;
	return eax;
}

/* Resolves the handle arg0 and rebuilds the object's list of unique element ids at 0x47C from every
   element object pointer in its sub-object array at 0xCC, storing the count at 0x6BC. */
void MultiSubObjectCollectElementIds(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_edx = 0, stack = 0, stack_200000 = 0;

	stack_200000 = handle;
	eax = stack_200000;
	esi = vcObjectCacheHandle;
	if (eax != esi)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			edx = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			esi = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = esi;
			edx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = edx;
			eax = edx;
		}
	}
	else
	{
		edx = vcObjectCacheData;
		eax = edx;
	}
	ecx = MEM32(eax + 0xBCu);
	if (ecx != esi)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack_200000 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			stack_200000 = ecx;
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
		ebp = 0u;
		if ((int32_t)MEM32(edx) > 0)
		{
			ebx = edx + 8u;
			do
			{
				esi = MEM32(eax + 0x6BCu);
				ecx = 0u;
				if ((int32_t)esi > 0)
				{
					edi = MEM32(ebx);
					edx = eax + 0x47Cu;
					do
					{
						if (MEM32(edx) == edi)
							break;
						edx += 0x24u;
						ecx++;
					} while ((int32_t)ecx < (int32_t)MEM32(eax + 0x6BCu));
					edx = saved_edx;
				}
				if (ecx == esi)
				{
					MEM32(eax + esi * 9u * 4u + 0x47Cu) = MEM32(ebx);
					MEM32(eax + 0x6BCu) = MEM32(eax + 0x6BCu) + 1u;
				}
				ebx += 0x24u;
				ebp++;
			} while ((int32_t)ebp < (int32_t)MEM32(edx));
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, object = 0, object_handle_2 = 0;
	uint32_t saved_value = 0, saved_group = 0, stack = 0;

	stack = handle;
	saved_group = group;
	saved_value = value;
	eax = stack;
	ebx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
			stack = ebx;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack = eax;
		}
	}
	else
		stack = vcObjectCacheData;
	ebp = group;
	esi = ebp * 0x138u + MEM32(stack + 0xCCu);
	object_handle_2 = object_handle;
	handle = object_handle_2;
	x86_call(vcObjectAddRef_entry, 0x0011E1CAu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = MEM32(esi);
	x86_call(vcObjectRelease_entry, 0x0011E1D2u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	index = ebp;
	object = stack;
	MEM32(esi) = object_handle_2;
	MultiSubObjectFreeEntry(object, index);
	if ((int32_t)ebx < (int32_t)MEM32(esi + 8u))
	{
		ebp = esi + 0x10u;
		do
		{
			handle = MEM32(ebp);
			x86_call(vcObjectRelease_entry, 0x0011E1F9u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			ebx++;
			ebp += 0x24u;
		} while ((int32_t)ebx < (int32_t)MEM32(esi + 8u));
		ebp = saved_group;
		ebx = 0u;
	}
	MEM32(esi + 8u) = ebx;
	if (object_handle_2 == ebx)
	{
		MEM32(esi + 4u) = ebx;
		MEM32(esi + 0xCu) = ebx;
		return;
	}
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if ((object_handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			edi = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(object_handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = edi;
			eax = edi;
		}
	}
	else
		eax = vcObjectCacheData;
	ecx = MEM32(eax + 4u);
	if ((int32_t)ecx > 8)
		ecx = 8u;
	MEM32(esi + 8u) = ecx;
	MEM32(esi + 4u) = saved_value;
	MEM32(esi + 0xCu) = ebx;
	if ((MEM8(eax) & 1u) != 0u)
	{
		index = ebp;
		object = stack;
		vcObjectEntryAllocBuffers(object, index);
	}
}

/* Resolves the handle arg0 and sets element arg2 of sub-object group arg1 to arg3, vcObjectAddRef'ing
   the new object and vcObjectRelease'ing the old one. */
void MultiSubObjectSetElement(uint32_t handle, uint32_t group, uint32_t index, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_2 = 0, object_handle_2 = 0;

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
			handle = object_handle_2;
			x86_call(vcObjectAddRef_entry, 0x0011E311u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0x10u);
			esi = esi + edx * 4u + 0x10u;
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x0011E322u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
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
			handle = object_handle_2;
			x86_call(vcObjectAddRef_entry, 0x0011E311u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edx = index_2 * 9u;
			eax = MEM32(esi + edx * 4u + 0x10u);
			esi = esi + edx * 4u + 0x10u;
			handle = eax;
			x86_call(vcObjectRelease_entry, 0x0011E322u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			MEM32(esi) = object_handle_2;
		}
		return;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ecx = MEM32(eax + 0xCCu);
	esi = group * 0x138u;
	eax = MEM32(esi + ecx + 8u);
	esi += ecx;
	index_2 = index;
	if ((int32_t)index_2 < (int32_t)eax)
	{
		object_handle_2 = object_handle;
		handle = object_handle_2;
		x86_call(vcObjectAddRef_entry, 0x0011E311u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edx = index_2 * 9u;
		eax = MEM32(esi + edx * 4u + 0x10u);
		esi = esi + edx * 4u + 0x10u;
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x0011E322u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = object_handle_2;
	}
}

/* Recomputes the object's axis-aligned bounding box at offset 0x78 from each sub-object's transform
   matrix in the array at 0xD0 (expanding min/max through BoundingBoxUnion), then unions it with the
   radius box from 0xC4 and calls SceneObjectInsertBoundsAndHitBounds. */
uint32_t MultiSubObjectUpdateBounds(uint32_t handle)
{
	uint32_t box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, object = 0, position = 0, position_2 = 0, result = 0, rotation = 0, rotation_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x48u;
	stack = handle;
	eax = stack;
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			esi = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		esi = eax;
	}
	ecx = MEM32(esi + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			stack = ecx;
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
	ebx = 0u;
	if ((int32_t)MEM32(esi + 0xC8u) > 0)
	{
		edx = vcObjectCacheData;
		do
		{
			eax = MEM32(ebp);
			if (eax != 0u && (MEM8(ebp + 0xCu) & 4u) == 0u)
			{
				if (eax != vcObjectCacheHandle)
				{
					if ((eax & ~0xFFFFFFu) != 0u)
						ecx = 0u;
					else
					{
						vcObjectCacheHandle = eax;
						edx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
						vcObjectCacheData = edx;
						ecx = edx;
					}
				}
				else
					ecx = edx;
				if ((MEM8(ecx) & 1u) == 0u)
				{
					eax = MEM32(ebp + 4u) << 6;
					MEMF(g_esp + 0x24u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u));
					MEMF(g_esp + 0x28u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x10u);
					MEMF(g_esp + 0x2Cu) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x20u);
					MEMF(g_esp + 0x30u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 4u);
					MEMF(g_esp + 0x34u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x14u);
					MEMF(g_esp + 0x38u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x24u);
					MEMF(g_esp + 0x3Cu) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 8u);
					MEMF(g_esp + 0x40u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x18u);
					MEMF(g_esp + 0x44u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x28u);
					MEMF(g_esp) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x30u);
					MEMF(g_esp + 4u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x34u);
					position = g_esp;
					MEMF(g_esp + 8u) = (float)FLOAT_AT(eax + MEM32(esi + 0xD0u) + 0x38u);
					rotation = g_esp + 0x24u;
					box = ecx + 0x28u;
					result = g_esp + 0xCu;
					BoundingBoxTransformByMatrix(result, box, rotation, position);
					ecx = g_esp + 0xCu;
					edx = edi;
					BoundingBoxUnion(eax, ecx, edx);
					edx = vcObjectCacheData;
				}
			}
			ebp += 0x138u;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(esi + 0xC8u));
	}
	eax = MEM32(stack);
	edx = 0u;
	if ((int32_t)eax > 0)
	{
		ecx = 0u;
		do
		{
			MEMF(g_esp + 0x24u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u));
			MEMF(g_esp + 0x28u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x10u);
			MEMF(g_esp + 0x2Cu) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x20u);
			MEMF(g_esp + 0x30u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 4u);
			MEMF(g_esp + 0x34u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x14u);
			MEMF(g_esp + 0x38u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x24u);
			MEMF(g_esp + 0x3Cu) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 8u);
			MEMF(g_esp + 0x40u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x18u);
			MEMF(g_esp + 0x44u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x28u);
			MEMF(g_esp) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x30u);
			MEMF(g_esp + 4u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x34u);
			MEMF(g_esp + 8u) = (float)FLOAT_AT(ecx + MEM32(esi + 0xD0u) + 0x38u);
			if (FLOAT_AT(g_esp) < FLOAT_AT(edi))
				MEM32(edi) = MEM32(g_esp);
			if (FLOAT_AT(g_esp + 4u) < FLOAT_AT(edi + 4u))
				MEM32(edi + 4u) = MEM32(g_esp + 4u);
			if (FLOAT_AT(g_esp + 8u) < FLOAT_AT(edi + 8u))
				MEM32(edi + 8u) = MEM32(g_esp + 8u);
			if (FLOAT_AT(g_esp) > FLOAT_AT(edi + 0xCu))
				MEM32(edi + 0xCu) = MEM32(g_esp);
			if (FLOAT_AT(g_esp + 4u) > FLOAT_AT(edi + 0x10u))
				MEM32(edi + 0x10u) = MEM32(g_esp + 4u);
			if (FLOAT_AT(g_esp + 8u) > FLOAT_AT(edi + 0x14u))
				MEM32(edi + 0x14u) = MEM32(g_esp + 8u);
			eax = stack;
			ecx += 0x40u;
			edx++;
		} while ((int32_t)edx < (int32_t)MEM32(eax));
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
		position_2 = esi + 0x24u;
		rotation_2 = esi;
		object = esi;
		SceneObjectInsertBoundsAndHitBounds(object, rotation_2, position_2, &eax, &ignored);
		g_esp = g_esp + 0x48u;
		return eax;
	}
	f0 = FLOAT_AT(esi + 0xC4u);
	edx = esi + 0x78u;
	if (!(f0 < 0.0f))
	{
		ecx = edi;
		f1 = -f0;
		MEMF(edx) = (float)f1;
		MEMF(edx + 4u) = (float)f1;
		MEMF(edx + 8u) = (float)f1;
		MEMF(edx + 0xCu) = (float)f0;
		MEMF(edx + 0x10u) = (float)f0;
		MEMF(edx + 0x14u) = (float)f0;
		eax = BoundingBoxUnion(eax, ecx, edx);
		position_2 = esi + 0x24u;
		rotation_2 = esi;
		object = esi;
		SceneObjectInsertBoundsAndHitBounds(object, rotation_2, position_2, &eax, &ignored);
		g_esp = g_esp + 0x48u;
		return eax;
	}
	MEM32(edx) = 0x7F7FFFFFu;
	MEM32(edx + 4u) = 0x7F7FFFFFu;
	MEM32(edx + 8u) = 0x7F7FFFFFu;
	eax = 0xFF7FFFFFu;
	ecx = edi;
	MEM32(edx + 0xCu) = 0xFF7FFFFFu;
	MEM32(edx + 0x10u) = 0xFF7FFFFFu;
	MEM32(edx + 0x14u) = 0xFF7FFFFFu;
	eax = BoundingBoxUnion(eax, ecx, edx);
	position_2 = esi + 0x24u;
	rotation_2 = esi;
	object = esi;
	SceneObjectInsertBoundsAndHitBounds(object, rotation_2, position_2, &eax, &ignored);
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	vector3 = position;
	eax += node * 0x3Cu;
	MEM32(eax + 0x29Cu) = Vector3_x_BITS(vector3);
	MEM32(eax + 0x2A0u) = Vector3_y_BITS(vector3);
	MEM32(eax + 0x2A4u) = Vector3_z_BITS(vector3);
	return eax;
}

/* Enables or disables the part slot at index arg1 of the object resolved from arg0, setting the enabled
   flag, storing vcGameTime when disabling, and computing heading/pitch via MatrixGetHeadingPitch from
   the object's matrix when enabling. */
uint32_t ObjectSetNodeEnabled(uint32_t handle, uint32_t part, uint32_t enabled)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, heading = 0, matrix = 0, pitch = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x24u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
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
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 4u) = MEM32(eax + 0x10u);
		MEM32(g_esp + 8u) = MEM32(eax + 0x20u);
		MEM32(g_esp + 0xCu) = MEM32(eax + 4u);
		MEM32(g_esp + 0x10u) = MEM32(eax + 0x14u);
		MEM32(g_esp + 0x14u) = MEM32(eax + 0x24u);
		MEM32(g_esp + 0x18u) = MEM32(eax + 8u);
		MEM32(g_esp + 0x1Cu) = MEM32(eax + 0x18u);
		pitch = esi + 0x34u;
		MEM32(g_esp + 0x20u) = MEM32(eax + 0x28u);
		heading = esi + 0x30u;
		matrix = g_esp;
		eax = MatrixGetHeadingPitch(matrix, heading, pitch);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0;
	uint32_t saved_name = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	saved_name = name;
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
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	ecx = MEM32(ecx + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = eax;
	ebx = MEM32(ecx);
	eax = 0xFFFFFFFFu;
	ebp = 0u;
	edi = MEM32(ecx + 0x14u);
	if ((int32_t)ebx <= 0)
		return eax;
	for (;;)
	{
		ecx = saved_name;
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
		ebp++;
		edi += 0x80u;
		if ((int32_t)ebx <= (int32_t)ebp)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = ebp;
	return eax;
}

/* Searches the object's embedded child array at +0x18 (count at +8) for the entry whose name string
   equals arg1 and returns its index, or 0xFFFFFFFF when no entry matches. */
uint32_t ObjectFindEmbeddedChildIndex(uint32_t handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0;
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
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	ecx = MEM32(ecx + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = eax;
	ebx = MEM32(ecx + 8u);
	eax = 0xFFFFFFFFu;
	ebp = 0u;
	edi = ecx + 0x18u;
	if ((int32_t)ebx <= 0)
		return eax;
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
		ebp++;
		edi += 0x80u;
		if ((int32_t)ebx <= (int32_t)ebp)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = ebp;
	return eax;
}

/* Resolves arg0 through vcClassByType and scans the node table at object+0xCC for the node whose name
   matches arg1, returning its index or -1. */
uint32_t ObjectFindGroupByBoneName(uint32_t handle, uint32_t name)
{
	uint32_t carry = 0;
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0;
	uint8_t t1 = 0, t3 = 0;
	uint32_t t2 = 0;

	stack = handle;
	eax = stack;
	esi = vcObjectCacheHandle;
	if (eax != esi)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edx = 0u;
		}
		else
		{
			esi = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			edx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edx = eax;
	}
	ecx = MEM32(edx + 0xBCu);
	if (ecx != esi)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			stack = ecx;
		}
	}
	else
		stack = eax;
	ebx = MEM32(edx + 0xC8u);
	edi = MEM32(edx + 0xCCu);
	eax = 0xFFFFFFFFu;
	ebp = 0u;
	if ((int32_t)ebx <= 0)
		return eax;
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
		ebp++;
		edi += 0x138u;
		if ((int32_t)ebx <= (int32_t)ebp)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = ebp;
	return eax;
}

/* Builds a 4x4 matrix from the object's fields, multiplies it by the node matrix at object+0xD0 via
   MatrixMultiply4x4, and copies the resulting rotation and translation into arg3. */
uint32_t ObjectGetBoneWorldTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0, result = 0, right = 0;
	uint32_t saved_position = 0, saved_matrix = 0;
	double f0 = 0;

	g_esp = g_esp - 0x80u;
	saved_matrix = matrix;
	saved_position = position;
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
	MEM32(g_esp) = MEM32(eax);
	MEM32(g_esp + 4u) = MEM32(eax + 0xCu);
	MEM32(g_esp + 8u) = MEM32(eax + 0x18u);
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = MEM32(eax + 4u);
	MEM32(g_esp + 0x14u) = MEM32(eax + 0x10u);
	MEM32(g_esp + 0x18u) = MEM32(eax + 0x1Cu);
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = MEM32(eax + 8u);
	MEM32(g_esp + 0x24u) = MEM32(eax + 0x14u);
	MEM32(g_esp + 0x28u) = MEM32(eax + 0x20u);
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = MEM32(eax + 0x24u);
	MEM32(g_esp + 0x34u) = MEM32(eax + 0x28u);
	MEM32(g_esp + 0x38u) = MEM32(eax + 0x2Cu);
	right = g_esp;
	MEM32(g_esp + 0x3Cu) = 0x3F800000u;
	node = (node << 6) + MEM32(eax + 0xD0u);
	result = g_esp + 0x40u;
	MatrixMultiply4x4(result, node, right);
	eax = saved_matrix;
	ecx = MEM32(g_esp + 0x50u);
	MEMF(eax) = (float)FLOAT_AT(g_esp + 0x40u);
	edx = MEM32(g_esp + 0x60u);
	f0 = FLOAT_AT(g_esp + 0x70u);
	MEM32(eax + 4u) = ecx;
	ecx = MEM32(g_esp + 0x44u);
	MEM32(eax + 8u) = edx;
	edx = MEM32(g_esp + 0x54u);
	MEM32(eax + 0xCu) = ecx;
	ecx = MEM32(g_esp + 0x64u);
	MEM32(eax + 0x10u) = edx;
	edx = MEM32(g_esp + 0x48u);
	MEM32(eax + 0x14u) = ecx;
	ecx = MEM32(g_esp + 0x58u);
	MEM32(eax + 0x18u) = edx;
	edx = MEM32(g_esp + 0x68u);
	MEM32(eax + 0x1Cu) = ecx;
	ecx = MEM32(g_esp + 0x74u);
	MEM32(eax + 0x20u) = edx;
	eax = saved_position;
	edx = MEM32(g_esp + 0x78u);
	MEMF(eax) = (float)f0;
	MEM32(eax + 4u) = ecx;
	MEM32(eax + 8u) = edx;
	g_esp = g_esp + 0x80u;
	return eax;
}

/* Extracts the rotation matrix and translation from the node's 4x4 matrix at object+0xD0 into arg2 and
   arg3. */
uint32_t ObjectGetBoneTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0, matrix3x3 = 0, vector3 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		eax = node << 6;
		matrix3x3 = matrix;
		Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax + MEM32(ecx + 0xD0u));
		Matrix3x3_xy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x10u);
		Matrix3x3_xz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x20u);
		Matrix3x3_yx_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 4u);
		Matrix3x3_yy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x14u);
		Matrix3x3_yz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x24u);
		Matrix3x3_zx_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 8u);
		Matrix3x3_zy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x18u);
		Matrix3x3_zz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x28u);
		vector3 = position;
		Vector3_x_BITS(vector3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x30u);
		Vector3_y_BITS(vector3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x34u);
		eax = MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u);
		Vector3_z_BITS(vector3) = eax;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		eax = node << 6;
		matrix3x3 = matrix;
		Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax + MEM32(ecx + 0xD0u));
		Matrix3x3_xy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x10u);
		Matrix3x3_xz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x20u);
		Matrix3x3_yx_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 4u);
		Matrix3x3_yy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x14u);
		Matrix3x3_yz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x24u);
		Matrix3x3_zx_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 8u);
		Matrix3x3_zy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x18u);
		Matrix3x3_zz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x28u);
		vector3 = position;
		Vector3_x_BITS(vector3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x30u);
		Vector3_y_BITS(vector3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x34u);
		eax = MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u);
		Vector3_z_BITS(vector3) = eax;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ecx = eax;
	eax = node << 6;
	matrix3x3 = matrix;
	Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax + MEM32(ecx + 0xD0u));
	Matrix3x3_xy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x10u);
	Matrix3x3_xz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x20u);
	Matrix3x3_yx_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 4u);
	Matrix3x3_yy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x14u);
	Matrix3x3_yz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x24u);
	Matrix3x3_zx_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 8u);
	Matrix3x3_zy_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x18u);
	Matrix3x3_zz_BITS(matrix3x3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x28u);
	vector3 = position;
	Vector3_x_BITS(vector3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x30u);
	Vector3_y_BITS(vector3) = MEM32(MEM32(ecx + 0xD0u) + eax + 0x34u);
	eax = MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u);
	Vector3_z_BITS(vector3) = eax;
	return eax;
}

/* Sets the node's 4x4 matrix at object+0xD0 from the rotation in arg2 and translation in arg3, with the
   last row (0,0,0,1). */
uint32_t ObjectSetBoneTransform(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle_2 = 0, matrix3x3 = 0, vector3 = 0;

	handle_2 = handle;
	esi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == esi || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
		ecx = vcObjectCacheData;
	matrix3x3 = matrix;
	eax = node << 6;
	MEM32(eax + MEM32(ecx + 0xD0u)) = Matrix3x3_xx_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 4u) = Matrix3x3_yx_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 8u) = Matrix3x3_zx_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0xCu) = esi;
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x10u) = Matrix3x3_xy_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x14u) = Matrix3x3_yy_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x18u) = Matrix3x3_zy_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x1Cu) = esi;
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x20u) = Matrix3x3_xz_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x24u) = Matrix3x3_yz_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x28u) = Matrix3x3_zz_BITS(matrix3x3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x2Cu) = esi;
	vector3 = position;
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x30u) = Vector3_x_BITS(vector3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x34u) = Vector3_y_BITS(vector3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x38u) = Vector3_z_BITS(vector3);
	MEM32(MEM32(ecx + 0xD0u) + eax + 0x3Cu) = 0x3F800000u;
	return eax;
}

/* Resolves the object from arg0, indexes the 0x80-byte attachment slot at arg1 in the object's parent
   (via the +0xBC handle), and writes the attachment's world transform matrices to the output pointers,
   multiplying matrices with MatrixMultiply4x4 when the slot has a matrix index. */
void SceneObjectGetAttachedTransform(uint32_t handle, uint32_t slot, uint32_t matrix, uint32_t position, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, left = 0, matrix_2 = 0, position_2 = 0, result = 0, right = 0, slot_2 = 0;
	uint32_t saved_position = 0, saved_matrix = 0;
	double f0 = 0;

	g_esp = g_esp - 0x80u;
	saved_matrix = matrix;
	saved_position = position;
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
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = esi;
			edx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = edx;
			eax = edx;
		}
	}
	else
	{
		edx = vcObjectCacheData;
		eax = edx;
	}
	ecx = MEM32(eax + 0xBCu);
	if (ecx != esi)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			edx = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			edx = ecx;
		}
	}
	slot_2 = slot;
	if (slot_2 != 0xFFFFFFFFu && (int32_t)slot_2 < (int32_t)MEM32(edx + 8u))
	{
		esi = (slot_2 << 7) + edx + 0x18u;
		ecx = MEM32(esi + 0x20u);
		MEM32(g_esp) = MEM32(eax);
		MEM32(g_esp + 4u) = MEM32(eax + 0xCu);
		MEM32(g_esp + 8u) = MEM32(eax + 0x18u);
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = MEM32(eax + 4u);
		MEM32(g_esp + 0x14u) = MEM32(eax + 0x10u);
		MEM32(g_esp + 0x18u) = MEM32(eax + 0x1Cu);
		MEM32(g_esp + 0x1Cu) = 0u;
		MEM32(g_esp + 0x20u) = MEM32(eax + 8u);
		MEM32(g_esp + 0x24u) = MEM32(eax + 0x14u);
		MEM32(g_esp + 0x28u) = MEM32(eax + 0x20u);
		MEM32(g_esp + 0x2Cu) = 0u;
		MEM32(g_esp + 0x30u) = MEM32(eax + 0x24u);
		MEM32(g_esp + 0x34u) = MEM32(eax + 0x28u);
		MEM32(g_esp + 0x38u) = MEM32(eax + 0x2Cu);
		MEM32(g_esp + 0x3Cu) = 0x3F800000u;
		if (ecx != 0xFFFFFFFFu)
		{
			right = g_esp;
			left = (ecx << 6) + MEM32(eax + 0xD0u);
			result = g_esp + 0x40u;
			MatrixMultiply4x4(result, left, right);
			right = g_esp + 0x40u;
			left = esi + 0x40u;
			result = g_esp;
			MatrixMultiply4x4(result, left, right);
			eax = saved_matrix;
			ecx = MEM32(g_esp + 0x10u);
			MEMF(eax) = (float)FLOAT_AT(g_esp);
			edx = MEM32(g_esp + 0x20u);
			f0 = FLOAT_AT(g_esp + 0x30u);
			MEM32(eax + 4u) = ecx;
			ecx = MEM32(g_esp + 4u);
			MEM32(eax + 8u) = edx;
			edx = MEM32(g_esp + 0x14u);
			MEM32(eax + 0xCu) = ecx;
			ecx = MEM32(g_esp + 0x24u);
			MEM32(eax + 0x10u) = edx;
			edx = MEM32(g_esp + 8u);
			MEM32(eax + 0x14u) = ecx;
			ecx = MEM32(g_esp + 0x18u);
			MEM32(eax + 0x18u) = edx;
			edx = MEM32(g_esp + 0x28u);
			MEM32(eax + 0x1Cu) = ecx;
			ecx = MEM32(g_esp + 0x34u);
			MEM32(eax + 0x20u) = edx;
			eax = saved_position;
			edx = MEM32(g_esp + 0x38u);
			MEMF(eax) = (float)f0;
			MEM32(eax + 4u) = ecx;
			MEM32(eax + 8u) = edx;
			g_esp = g_esp + 0x80u;
			*p_eax = eax;
			*p_ecx = ecx;
			return;
		}
		right = g_esp;
		left = esi + 0x40u;
		result = g_esp + 0x40u;
		MatrixMultiply4x4(result, left, right);
		eax = saved_matrix;
		edx = MEM32(g_esp + 0x50u);
		MEMF(eax) = (float)FLOAT_AT(g_esp + 0x40u);
		ecx = MEM32(g_esp + 0x60u);
		f0 = FLOAT_AT(g_esp + 0x70u);
		MEM32(eax + 4u) = edx;
		edx = MEM32(g_esp + 0x44u);
		MEM32(eax + 8u) = ecx;
		ecx = MEM32(g_esp + 0x54u);
		MEM32(eax + 0xCu) = edx;
		edx = MEM32(g_esp + 0x64u);
		MEM32(eax + 0x10u) = ecx;
		ecx = MEM32(g_esp + 0x48u);
		MEM32(eax + 0x14u) = edx;
		edx = MEM32(g_esp + 0x58u);
		MEM32(eax + 0x18u) = ecx;
		ecx = MEM32(g_esp + 0x68u);
		MEM32(eax + 0x1Cu) = edx;
		edx = MEM32(g_esp + 0x74u);
		MEM32(eax + 0x20u) = ecx;
		eax = saved_position;
		ecx = MEM32(g_esp + 0x78u);
		MEMF(eax) = (float)f0;
		MEM32(eax + 4u) = edx;
		MEM32(eax + 8u) = ecx;
		g_esp = g_esp + 0x80u;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	matrix_2 = matrix;
	MEM32(matrix_2) = MEM32(eax);
	MEM32(matrix_2 + 4u) = MEM32(eax + 4u);
	MEM32(matrix_2 + 8u) = MEM32(eax + 8u);
	MEM32(matrix_2 + 0xCu) = MEM32(eax + 0xCu);
	MEM32(matrix_2 + 0x10u) = MEM32(eax + 0x10u);
	MEM32(matrix_2 + 0x14u) = MEM32(eax + 0x14u);
	MEM32(matrix_2 + 0x18u) = MEM32(eax + 0x18u);
	MEM32(matrix_2 + 0x1Cu) = MEM32(eax + 0x1Cu);
	MEM32(matrix_2 + 0x20u) = MEM32(eax + 0x20u);
	position_2 = position;
	MEM32(position_2) = MEM32(eax + 0x24u);
	MEM32(position_2 + 4u) = MEM32(eax + 0x28u);
	eax = MEM32(eax + 0x2Cu);
	MEM32(position_2 + 8u) = eax;
	g_esp = g_esp + 0x80u;
	*p_eax = eax;
	*p_ecx = position_2;
}

/* Resolves the object from arg0 and returns a pointer to the 0x80-byte child slot at index arg1 in the
   object's parent (via the +0xBC handle), used by SceneObjectAttachChild and
   SceneObjectAttachToSceneObject to attach a child. */
uint32_t ObjectGetAttachPointBone(uint32_t handle, uint32_t slot)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0;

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
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	ecx = MEM32(ecx + 0xBCu);
	if (ecx == edx)
	{
		eax = MEM32((slot << 7) + eax + 0x38u);
		return eax;
	}
	if (ecx != 0u && (ecx & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = ecx;
		eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		eax = MEM32((slot << 7) + eax + 0x38u);
		return eax;
	}
	eax = 0u;
	eax = MEM32((slot << 7) + eax + 0x38u);
	return eax;
}

/* Resolves arg0 through the vcObjectCacheHandle/vcObjectCacheData cache with vcClassByType, then copies
   the 24-byte entry at index arg1 from the array at offset 0x40 (stride 0x80, count at offset 8) of the
   object whose handle is the resolved object's +0xBC field into arg2 when arg1 is below that count. */
void ObjectGetAttachPointBox(uint32_t handle, uint32_t index, uint32_t entry)
{
	uint32_t eax = 0, ecx = 0, edx = 0, game_object_entry = 0, handle_2 = 0;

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
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ecx = eax;
	}
	ecx = MEM32(ecx + 0xBCu);
	if (ecx == edx)
	{
		ecx = eax;
		eax = index;
		if ((int32_t)eax < (int32_t)MEM32(ecx + 8u))
		{
			eax = eax << 7;
			edx = MEM32(eax + ecx + 0x40u);
			eax = eax + ecx + 0x40u;
			game_object_entry = entry;
			GameObjectEntry_handle(game_object_entry) = edx;
			GameObjectEntry_state_machine(game_object_entry) = MEM32(eax + 4u);
			GameObjectEntry_update(game_object_entry) = MEM32(eax + 8u);
			MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(eax + 0xCu);
			GameObjectEntry_flags(game_object_entry) = MEM32(eax + 0x10u);
			MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(eax + 0x14u);
		}
		return;
	}
	if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		eax = index;
		if ((int32_t)eax < (int32_t)MEM32(ecx + 8u))
		{
			eax = eax << 7;
			edx = MEM32(eax + ecx + 0x40u);
			eax = eax + ecx + 0x40u;
			game_object_entry = entry;
			GameObjectEntry_handle(game_object_entry) = edx;
			GameObjectEntry_state_machine(game_object_entry) = MEM32(eax + 4u);
			GameObjectEntry_update(game_object_entry) = MEM32(eax + 8u);
			MEM32(GameObjectEntry_state_VA(game_object_entry)) = MEM32(eax + 0xCu);
			GameObjectEntry_flags(game_object_entry) = MEM32(eax + 0x10u);
			MEM32(GameObjectEntry_next_VA(game_object_entry)) = MEM32(eax + 0x14u);
		}
		return;
	}
	vcObjectCacheHandle = ecx;
	ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = ecx;
	eax = index;
	if ((int32_t)eax < (int32_t)MEM32(ecx + 8u))
	{
		eax = eax << 7;
		edx = MEM32(eax + ecx + 0x40u);
		eax = eax + ecx + 0x40u;
		game_object_entry = entry;
		GameObjectEntry_handle(game_object_entry) = edx;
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) & ~0x18u;
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		MEM32(0xC0u) = MEM32(0xC0u) & ~0x18u;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) & ~0x18u;
	return eax;
}

/* Sets up a sampler of a transform track (a thiscall on the sampler record) for the track handle in eax
   and a time in frames: the whole-frame index and the part of a frame, and the addresses of the frame
   before and the frame after (wrapping to the first frame at the end); a track of 0 clears the record.
   MeshUpdateSkinning calls it. */
void TransformTrackSamplerInit(uint32_t eax, uint32_t ecx, uint32_t arg0, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = arg0;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = ecx;
	if (eax == 0u)
	{
		x86_rep_stos32(edi_2, eax, 8u);
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		*p_edi = edi_2;
		return;
	}
	t1 = vcObjectCacheHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (eax != t1)
	{
		if ((eax & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			ecx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax_2 = MEM32((eax & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = eax_2;
			esi_2 = eax_2;
		}
	}
	else
		esi_2 = vcObjectCacheData;
	f0 = FLOAT_AT(g_esp + 0xCu);
	MEM32(edi_2) = esi_2;
	eax_2 = x87_ftol(f0);
	f0 = FLOAT_AT(g_esp + 0xCu);
	MEM32(edi_2 + 0x14u) = eax_2;
	edx = MEM32(esi_2 + 0x1Cu);
	MEM32(edi_2 + 4u) = edx;
	eax_2 = MEM32(esi_2 + 0x18u);
	g_esp = g_esp - 8u;
	MEMD(g_esp) = f0;
	MEM32(edi_2 + 0x10u) = eax_2;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x0011F61Bu, 0);
	f0_2 = x87_pop();
	eax_2 = MEM32(edi_2 + 0x14u);
	MEMF(edi_2 + 0x1Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x14u) - f0_2);
	g_esp = g_esp + 8u;
	if (eax_2 != 0u)
	{
		ecx_2 = MEM32(edi_2);
		MEM32(edi_2 + 8u) = (((eax_2 - 1u) * MEM32(ecx_2 + 0x14u) + MEM32(ecx_2 + 0xCu)) << 5) + MEM32(ecx_2 + 0x1Cu);
	}
	else
		MEM32(edi_2 + 8u) = eax_2;
	ecx_2 = MEM32(edi_2);
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	eax_2++;
	if ((int32_t)MEM32(ecx_2) <= (int32_t)eax_2)
		eax_2 = 0u;
	MEM32(edi_2 + 0x18u) = eax_2;
	if (eax_2 != 0u)
	{
		MEM32(edi_2 + 0xCu) = ((MEM32(ecx_2 + 0x14u) * (eax_2 - 1u) + MEM32(ecx_2 + 0xCu)) << 5) + MEM32(ecx_2 + 0x1Cu);
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	MEM32(edi_2 + 0xCu) = eax_2;
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Reads the two current 0x20-byte key entries of the track state at esi and, unless the fraction at
   esi+0x1C is ~0 or the key cursor is exhausted, interpolates them with QuaternionSlerp into the
   quaternion at edx and computes the position into arg0, otherwise copies the current key. */
void TransformTrackSample(uint32_t edx, uint32_t esi, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, factor = 0, from = 0, quaternion = 0, to = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_position = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	saved_position = position;
	vector3 = position;
	ecx = 0u;
	if (FLOAT_AT(esi + 0x1Cu) <= 0.0001f)
		ecx = 1u;
	eax = MEM32(esi + 0x10u);
	if (MEM32(eax) != 0xFFFFFFFFu)
	{
		if (MEM32(esi + 0x14u) == 0u)
			edi = MEM32(esi + 4u);
		else
		{
			edi = MEM32(esi + 8u);
			MEM32(esi + 8u) = edi + 0x20u;
		}
		if (MEM32(esi + 0x18u) == 0u)
			ebx = MEM32(esi + 4u);
		else
		{
			ebx = MEM32(esi + 0xCu);
			MEM32(esi + 0xCu) = ebx + 0x20u;
			vector3 = position;
		}
	}
	else
	{
		edi = MEM32(esi + 4u);
		ebx = stack;
		ecx = 1u;
	}
	MEM32(esi + 0x10u) = eax + 4u;
	MEM32(esi + 4u) = MEM32(esi + 4u) + 0x20u;
	if (ecx == 0u)
	{
		factor = MEM32(esi + 0x1Cu);
		to = ebx;
		from = edi;
		quaternion = edx;
		QuaternionSlerp(quaternion, from, to, factor);
		stack_C = MEM32(esi + 0x1Cu);
		stack_8 = ebx + 0x10u;
		stack = edi + 0x10u;
		ebx = stack;
		ecx = stack_8;
		vector3_2 = saved_position;
		t1 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u));
		t2 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(stack_C));
		t3 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(stack_C));
		t4 = x87_round(t1 * x87_float(stack_C));
		t5 = x87_round(t2 + FLOAT_AT(ebx));
		t6 = x87_round(t3 + FLOAT_AT(ebx + 4u));
		t7 = x87_round(t4 + FLOAT_AT(ebx + 8u));
		Vector3_x(vector3_2) = (float)t5;
		Vector3_y(vector3_2) = (float)t6;
		Vector3_z(vector3_2) = (float)t7;
		return;
	}
	Quaternion_x_BITS(edx) = MEM32(edi);
	Quaternion_y_BITS(edx) = MEM32(edi + 4u);
	Quaternion_z_BITS(edx) = MEM32(edi + 8u);
	Quaternion_w_BITS(edx) = MEM32(edi + 0xCu);
	Vector3_x_BITS(vector3) = MEM32(edi + 0x10u);
	Vector3_y_BITS(vector3) = MEM32(edi + 0x14u);
	Vector3_z_BITS(vector3) = MEM32(edi + 0x18u);
}

/* Samples the transform states eax and edx with TransformTrackSample and, when arg0 is non-zero and the
   weight is not 1.0, blends the two samples by the weight with QuaternionSlerp into edi, otherwise
   writes a single sample into edi. */
void TransformStateBlend(uint32_t eax, uint32_t edx, uint32_t edi, uint32_t weight, uint32_t position)
{
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, edx_2 = 0, esi = 0, factor = 0, from = 0, position_2 = 0, position_3 = 0, result = 0, to = 0;
	uint32_t stack_3C = 0, stack = 0, saved_position = 0, saved_weight = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x38u;
	saved_weight = weight;
	saved_position = position;
	position_2 = position;
	ebx = eax;
	esi = edx;
	if (x87_float(weight) == 0.0f)
	{
		position_3 = position_2;
		edx_2 = edi;
		TransformTrackSample(edx_2, esi, position_3);
		g_esp = g_esp + 0x38u;
		return;
	}
	if (x87_float(weight) != 1.0)
	{
		position_3 = g_esp;
		edx_2 = g_esp + 0x28u;
		TransformTrackSample(edx_2, esi, position_3);
		position_3 = g_esp + 0xCu;
		edx_2 = g_esp + 0x18u;
		esi = ebx;
		TransformTrackSample(edx_2, esi, position_3);
		factor = saved_weight;
		to = g_esp + 0x18u;
		from = g_esp + 0x28u;
		result = edi;
		QuaternionSlerp(result, from, to, factor);
		stack = g_esp + 0xCu;
		stack_3C = g_esp;
		ebx = stack_3C;
		ecx = stack;
		eax_2 = saved_position;
		t1 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u));
		t2 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(saved_weight));
		t3 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(saved_weight));
		t4 = x87_round(t1 * x87_float(saved_weight));
		t5 = x87_round(t2 + FLOAT_AT(ebx));
		t6 = x87_round(t3 + FLOAT_AT(ebx + 4u));
		t7 = x87_round(t4 + FLOAT_AT(ebx + 8u));
		MEMF(eax_2) = (float)t5;
		MEMF(eax_2 + 4u) = (float)t6;
		MEMF(eax_2 + 8u) = (float)t7;
		g_esp = g_esp + 0x38u;
		return;
	}
	position_3 = position_2;
	edx_2 = edi;
	esi = ebx;
	TransformTrackSample(edx_2, esi, position_3);
	g_esp = g_esp + 0x38u;
}

/* Interpolates a quaternion with QuaternionSlerp and a translation with VectorLerp between two
   keyframes, or copies them when the blend factor is zero. */
uint32_t AnimationKeyframeInterpolate(uint32_t edx, uint32_t esi, uint32_t position)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, factor = 0, fraction = 0, from = 0, quaternion = 0, to = 0, vector3 = 0, vector3_2 = 0;
	uint32_t saved_position = 0;

	saved_position = position;
	ecx = MEM32(esi + 0x10u);
	ebp = 0u;
	if (MEM32(ecx) == 0xFFFFFFFFu)
	{
		MEM32(esi + 4u) = MEM32(esi + 4u) + 0x20u;
		MEM32(esi + 0x10u) = ecx + 4u;
		eax = 0u;
		return eax;
	}
	if (FLOAT_AT(esi + 0x1Cu) < 0.0001f && FLOAT_AT(esi + 0x1Cu) > -0.0001f)
		ebp = 1u;
	if (MEM32(esi + 0x14u) == 0u)
		edi = MEM32(esi + 4u);
	else
	{
		edi = MEM32(esi + 8u);
		MEM32(esi + 8u) = edi + 0x20u;
	}
	if (MEM32(esi + 0x18u) == 0u)
		ebx = MEM32(esi + 4u);
	else
	{
		ebx = MEM32(esi + 0xCu);
		MEM32(esi + 0xCu) = ebx + 0x20u;
	}
	MEM32(esi + 0x10u) = ecx + 4u;
	MEM32(esi + 4u) = MEM32(esi + 4u) + 0x20u;
	if (ebp == 0u)
	{
		factor = MEM32(esi + 0x1Cu);
		to = ebx;
		from = edi;
		quaternion = edx;
		QuaternionSlerp(quaternion, from, to, factor);
		fraction = MEM32(esi + 0x1Cu);
		to = ebx + 0x10u;
		from = edi + 0x10u;
		vector3_2 = saved_position;
		VectorLerp(vector3_2, from, to, fraction);
		eax = 1u;
		return eax;
	}
	Quaternion_x_BITS(edx) = MEM32(edi);
	Quaternion_y_BITS(edx) = MEM32(edi + 4u);
	Quaternion_z_BITS(edx) = MEM32(edi + 8u);
	Quaternion_w_BITS(edx) = MEM32(edi + 0xCu);
	vector3 = position;
	Vector3_x_BITS(vector3) = MEM32(edi + 0x10u);
	Vector3_y_BITS(vector3) = MEM32(edi + 0x14u);
	Vector3_z_BITS(vector3) = MEM32(edi + 0x18u);
	eax = 1u;
	return eax;
}

/* Iterates the object's bone array (0xF4 entries at offset 0x130) and per-vertex influence array (count
   at 0x290, pointer at 0x294), builds and blends bone transforms with TransformTrackSamplerInit,
   TransformTrackSample, TransformStateBlend, AnimationKeyframeInterpolate and QuaternionSlerp,
   interpolates the pose over time using vcGameTime against each entry's start/duration, transforms
   points with Matrix3x3Multiply, clamps them to the influence bounds, and writes the resulting skin
   matrices into the output buffer at 0xD0, setting flag 4 at offset 0xC0. */
uint32_t MeshUpdateSkinning(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t model)
{
	bool L_11FD1D = false;
	uint8_t eax_2 = 0;
	uint32_t a = 0, arg0 = 0, b = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, factor = 0, from = 0, heading = 0, ignored = 0, ignored_2 = 0, left = 0, matrix = 0, matrix_2 = 0, out = 0, pitch = 0, position = 0, position_2 = 0, quaternion = 0, quaternion_2 = 0, result = 0, right = 0, to = 0, weight = 0;
	uint32_t t8 = 0, t20 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = model;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x74u;
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0x354u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 0x7Cu);
	eax = MEM32(edi_2 + 0xBCu);
	if (eax != ecx)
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
	edx = MEM32(eax + 0x14u);
	MEM32(ebp_2 - 0x5Cu) = MEM32(eax);
	MEM32(ebp_2 - 0x60u) = MEM32(edi_2 + 0xD0u);
	eax = MEM32(edi_2 + 0xF4u);
	MEM32(ebp_2 + 0x18u) = edx;
	edx = MEM32(edi_2 + 0x290u);
	MEM32(ebp_2 + 0x4Cu) = edi_2 + 0x294u;
	MEM32(ebp_2 - 0x58u) = edx;
	if ((int32_t)eax < 1)
	{
		g_esp = ebp_2 + 0x74u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return ebp_2;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	MEM32(ebp_2 + 0x48u) = 0u;
	if ((int32_t)eax > 0)
	{
		esi_2 = edi_2 + 0x130u;
		do
		{
			eax = MEM32(esi_2 - 0x38u);
			if (eax != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(esi_2 - 0x30u);
				ecx = ebp_2 + ebx_2 - 0x220u;
				arg0 = MEM32(g_esp);
				TransformTrackSamplerInit(eax, ecx, arg0, &esi_2, &edi_2);
				g_esp = g_esp + 4u;
				if ((MEM8(esi_2) & 4u) != 0u)
				{
					eax = MEM32(esi_2 - 0x34u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(esi_2 - 0x2Cu);
					ecx = ebp_2 + ebx_2 - 0x2E0u;
					arg0 = MEM32(g_esp);
					TransformTrackSamplerInit(eax, ecx, arg0, &esi_2, &edi_2);
					g_esp = g_esp + 4u;
				}
			}
			ecx = MEM32(edi_2 + 0xF4u);
			esi_2 += 0x44u;
			ebx_2 += 0x20u;
			eax = MEM32(ebp_2 + 0x48u) + 1u;
			MEM32(ebp_2 + 0x48u) = eax;
		} while ((int32_t)eax < (int32_t)ecx);
	}
	ecx = 0u;
	edx = MEM32(edi_2 + 0xF4u) - 1u;
	if ((int32_t)edx > 0)
	{
		esi_2 = edi_2 + 0x134u;
		for (;;)
		{
			if (x87_round(FLOAT_AT(esi_2 + 4u) * FLOAT_AT(esi_2)) != 1.0 || (MEM8(esi_2 - 4u) & 1u) == 0u)
			{
				esi_2 += 0x44u;
				ecx++;
				if ((int32_t)(MEM32(edi_2 + 0xF4u) - 1u) <= (int32_t)ecx)
					break;
				continue;
			}
			edx = ecx;
			break;
		}
	}
	esi_2 = 0u;
	ebx_2 = 0u;
	if ((int32_t)edx < 4)
	{
		if ((int32_t)ebx_2 < (int32_t)edx)
		{
			ecx = ebx_2 * 0x44u + edi_2 + 0x134u;
			do
			{
				esi_2 = ebx_2;
				if (x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ecx)) > 0.0f)
					break;
				ecx += 0x44u;
				ebx_2++;
			} while ((int32_t)ebx_2 < (int32_t)edx);
		}
	}
	else
	{
		edi_2 = 3u;
		ecx = MEM32(ebp_2 + 0x7Cu) + 0x134u;
		for (;;)
		{
			esi_2 = ebx_2;
			if (!(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ecx)) > 0.0f))
			{
				esi_2 = edi_2 - 2u;
				if (!(x87_round(FLOAT_AT(ecx + 0x48u) * FLOAT_AT(ecx + 0x44u)) > 0.0f))
				{
					esi_2 = edi_2 - 1u;
					if (!(x87_round(FLOAT_AT(ecx + 0x8Cu) * FLOAT_AT(ecx + 0x88u)) > 0.0f))
					{
						esi_2 = edi_2;
						if (!(x87_round(FLOAT_AT(ecx + 0xD0u) * FLOAT_AT(ecx + 0xCCu)) > 0.0f))
						{
							ebx_2 += 4u;
							ecx += 0x110u;
							edi_2 += 4u;
							if ((int32_t)edi_2 < (int32_t)edx)
								continue;
							edi_2 = MEM32(ebp_2 + 0x7Cu);
							if ((int32_t)edx <= (int32_t)ebx_2)
								break;
							ecx = ebx_2 * 0x44u + edi_2 + 0x134u;
							do
							{
								esi_2 = ebx_2;
								if (x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ecx)) > 0.0f)
									break;
								ecx += 0x44u;
								ebx_2++;
							} while ((int32_t)ebx_2 < (int32_t)edx);
							break;
						}
					}
				}
			}
			edi_2 = MEM32(ebp_2 + 0x7Cu);
			break;
		}
	}
	ecx = edx;
	if ((int32_t)edx < (int32_t)esi_2)
	{
		g_esp = ebp_2 + 0x74u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return ebp_2;
	}
	eax = edx * 0x44u + edi_2 + 0x130u;
	MEM32(ebp_2 - 0xB4u) = eax;
	while ((MEM8(eax) & 1u) == 0u)
	{
		eax -= 0x44u;
		ecx--;
		if ((int32_t)ecx < (int32_t)esi_2)
		{
			g_esp = ebp_2 + 0x74u;
			ebp_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 8u;
			return ebp_2;
		}
	}
	eax = MEM32(ebp_2 - 0x5Cu);
	MEM32(ebp_2 + 0x48u) = 0u;
	if ((int32_t)eax <= 0)
	{
		eax = MEM32(ebp_2 + 0x7Cu);
		MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) | 4u;
		g_esp = ebp_2 + 0x74u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return ebp_2;
	}
	ebx_2 = MEM32(ebp_2 - 0x60u) + 8u;
	ecx = MEM32(ebp_2 + 0x18u) + 0x3Cu;
	MEM32(ebp_2 - 0xB0u) = edx << 5;
	MEM32(ebp_2 - 0xB8u) = edx - esi_2 + 1u;
	MEM32(ebp_2 - 8u) = ebx_2;
	MEM32(ebp_2 - 0xCu) = ecx;
	do
	{
		edi_2 = MEM32(ebp_2 - 0xB4u);
		edx = MEM32(ebp_2 - 0xB0u);
		eax = MEM32(ebp_2 - 0xB8u);
		MEM32(ebp_2 + 0x54u) = 1u;
		MEM32(ebp_2 + 0x50u) = edi_2;
		MEM32(ebp_2 + 0x60u) = edx;
		MEM32(ebp_2 + 0x1Cu) = eax;
		do
		{
			if (MEM32(ebp_2 + 0x54u) == 0u)
			{
				f0 = x87_round(FLOAT_AT(edi_2 + 8u) * FLOAT_AT(edi_2 + 4u));
				MEMF(ebp_2 + 0x68u) = (float)f0;
				if (f0 != 0.0f)
				{
					eax_2 = (uint8_t)MEM32(edi_2);
					if ((eax_2 & 2u) == 0u)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 + 0x30u;
						if ((eax_2 & 4u) == 0u)
						{
							esi_2 = ebp_2 + MEM32(ebp_2 + 0x60u) - 0x220u;
							edx = ebp_2 + 8u;
							position = MEM32(g_esp);
							TransformTrackSample(edx, esi_2, position);
							g_esp = g_esp + 4u;
						}
						else
						{
							ecx = MEM32(ebp_2 + 0x60u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(MEM32(ebp_2 + 0x50u) - 0x20u);
							eax = ebp_2 + ecx - 0x2E0u;
							edx = ebp_2 + ecx - 0x220u;
							edi_2 = ebp_2 + 8u;
							weight = MEM32(g_esp);
							position_2 = MEM32(g_esp + 4u);
							TransformStateBlend(eax, edx, edi_2, weight, position_2);
							g_esp = g_esp + 8u;
						}
						L_11FD1D = true;
					}
					else
					{
						esi_2 = MEM32(ebp_2 + 0x60u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 + 0x30u;
						esi_2 = ebp_2 + esi_2 - 0x220u;
						edx = ebp_2 + 8u;
						position = MEM32(g_esp);
						eax = AnimationKeyframeInterpolate(edx, esi_2, position);
						g_esp = g_esp + 4u;
						L_11FD1D = eax != 0u;
					}
					if (L_11FD1D)
					{
						if (FLOAT_AT(ebp_2 + 0x68u) != 1.0)
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(ebp_2 + 0x68u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebp_2 + 8u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebp_2 + 0x20u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebp_2 + 0x20u;
							result = MEM32(g_esp);
							from = MEM32(g_esp + 4u);
							to = MEM32(g_esp + 8u);
							factor = MEM32(g_esp + 0xCu);
							QuaternionSlerp(result, from, to, factor);
							MEM32(ebp_2 + 0x58u) = ebp_2 + 0x30u;
							MEM32(ebp_2 + 0x70u) = ebp_2 + 0x3Cu;
							MEM32(ebp_2 + 0x5Cu) = ebp_2 + 0x3Cu;
							ebx_2 = MEM32(ebp_2 + 0x70u);
							ecx = MEM32(ebp_2 + 0x58u);
							eax = MEM32(ebp_2 + 0x5Cu);
							t1 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx_2 + 8u));
							t2 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx_2)) * FLOAT_AT(ebp_2 + 0x68u));
							t3 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx_2 + 4u)) * FLOAT_AT(ebp_2 + 0x68u));
							t4 = x87_round(t1 * FLOAT_AT(ebp_2 + 0x68u));
							t5 = x87_round(t2 + FLOAT_AT(ebx_2));
							t6 = x87_round(t3 + FLOAT_AT(ebx_2 + 4u));
							t7 = x87_round(t4 + FLOAT_AT(ebx_2 + 8u));
							MEMF(eax) = (float)t5;
							MEMF(eax + 4u) = (float)t6;
							MEMF(eax + 8u) = (float)t7;
							ebx_2 = MEM32(ebp_2 - 8u);
							g_esp = g_esp + 0x10u;
						}
						else
						{
							eax = MEM32(ebp_2 + 0xCu);
							ecx = MEM32(ebp_2 + 0x10u);
							MEM32(ebp_2 + 0x20u) = MEM32(ebp_2 + 8u);
							edx = MEM32(ebp_2 + 0x14u);
							MEM32(ebp_2 + 0x24u) = eax;
							eax = MEM32(ebp_2 + 0x30u);
							MEM32(ebp_2 + 0x28u) = ecx;
							ecx = MEM32(ebp_2 + 0x34u);
							MEM32(ebp_2 + 0x2Cu) = edx;
							edx = MEM32(ebp_2 + 0x38u);
							MEM32(ebp_2 + 0x3Cu) = eax;
							MEM32(ebp_2 + 0x40u) = ecx;
							MEM32(ebp_2 + 0x44u) = edx;
						}
						edi_2 = MEM32(ebp_2 + 0x50u);
					}
				}
			}
			else
			{
				eax_2 = (uint8_t)MEM32(edi_2);
				if ((eax_2 & 2u) == 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 + 0x3Cu;
					if ((eax_2 & 4u) == 0u)
					{
						esi_2 = ebp_2 + MEM32(ebp_2 + 0x60u) - 0x220u;
						edx = ebp_2 + 0x20u;
						position = MEM32(g_esp);
						TransformTrackSample(edx, esi_2, position);
						MEM32(ebp_2 + 0x54u) = 0u;
						g_esp = g_esp + 4u;
						edi_2 = MEM32(ebp_2 + 0x50u);
					}
					else
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = MEM32(MEM32(ebp_2 + 0x50u) - 0x20u);
						ecx = MEM32(ebp_2 + 0x60u);
						eax = ebp_2 + ecx - 0x2E0u;
						edx = ebp_2 + ecx - 0x220u;
						edi_2 = ebp_2 + 0x20u;
						weight = MEM32(g_esp);
						position_2 = MEM32(g_esp + 4u);
						TransformStateBlend(eax, edx, edi_2, weight, position_2);
						MEM32(ebp_2 + 0x54u) = 0u;
						g_esp = g_esp + 8u;
						edi_2 = MEM32(ebp_2 + 0x50u);
					}
				}
				else
				{
					esi_2 = MEM32(ebp_2 + 0x60u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 + 0x3Cu;
					esi_2 = ebp_2 + esi_2 - 0x220u;
					edx = ebp_2 + 0x20u;
					position = MEM32(g_esp);
					eax = AnimationKeyframeInterpolate(edx, esi_2, position);
					g_esp = g_esp + 4u;
					if (eax != 0u)
						MEM32(ebp_2 + 0x54u) = 0u;
				}
			}
			ecx = MEM32(ebp_2 + 0x60u) - 0x20u;
			t8 = MEM32(ebp_2 + 0x1Cu);
			edi_2 -= 0x44u;
			MEM32(ebp_2 + 0x50u) = edi_2;
			MEM32(ebp_2 + 0x60u) = ecx;
			MEM32(ebp_2 + 0x1Cu) = t8 - 1u;
		} while (t8 != 1u);
		esi_2 = MEM32(MEM32(ebp_2 - 0xCu));
		ecx = ebp_2 + 0x20u;
		if (esi_2 != 0xFFFFFFFFu)
		{
			esi_2 = (esi_2 << 6) + MEM32(ebp_2 - 0x60u);
			edx = ebp_2 + 0x3Cu;
			eax = ebp_2 - 0x11Cu;
			QuaternionToMatrix(eax, ecx, edx);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x11Cu;
			edi_2 = ebx_2 - 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			result = MEM32(g_esp);
			left = MEM32(g_esp + 4u);
			right = MEM32(g_esp + 8u);
			MatrixMultiply4x4(result, left, right);
			g_esp = g_esp + 0xCu;
		}
		else
		{
			edi_2 = ebx_2 - 8u;
			edx = ebp_2 + 0x3Cu;
			eax = edi_2;
			QuaternionToMatrix(eax, ecx, edx);
			esi_2 = 0u;
		}
		ecx = MEM32(ebp_2 + 0x4Cu);
		if (ecx != 0u && MEM32(ecx) == MEM32(ebp_2 + 0x48u))
		{
			eax_2 = (uint8_t)MEM32(ecx + 4u);
			if ((eax_2 & 9u) != 0u)
			{
				edx = MEM32(edi_2);
				MEM32(ebp_2 + 0x5Cu) = MEM32(ebp_2 + 0x7Cu);
				ecx = MEM32(ebx_2 + 8u);
				MEM32(ebp_2 - 0x88u) = edx;
				edx = MEM32(ebx_2 + 0x18u);
				MEM32(ebp_2 - 0x84u) = ecx;
				ecx = MEM32(ebx_2 - 4u);
				MEM32(ebp_2 - 0x80u) = edx;
				edx = MEM32(ebx_2 + 0xCu);
				MEM32(ebp_2 - 0x7Cu) = ecx;
				ecx = MEM32(ebx_2 + 0x1Cu);
				MEM32(ebp_2 - 0x78u) = edx;
				edx = MEM32(ebx_2);
				MEM32(ebp_2 - 0x74u) = ecx;
				ecx = MEM32(ebx_2 + 0x10u);
				MEM32(ebp_2 - 0x70u) = edx;
				edx = MEM32(ebx_2 + 0x20u);
				MEM32(ebp_2 - 0x6Cu) = ecx;
				ecx = MEM32(ebx_2 + 0x28u);
				MEM32(ebp_2 - 0x68u) = edx;
				edx = MEM32(ebx_2 + 0x2Cu);
				MEM32(ebp_2 - 4u) = ecx;
				ecx = MEM32(ebx_2 + 0x30u);
				MEM32(ebp_2) = edx;
				edx = MEM32(esi_2);
				MEM32(ebp_2 + 4u) = ecx;
				ecx = MEM32(esi_2 + 0x10u);
				MEM32(ebp_2 - 0xACu) = edx;
				edx = MEM32(esi_2 + 0x20u);
				MEM32(ebp_2 - 0xA8u) = ecx;
				ecx = MEM32(esi_2 + 4u);
				MEM32(ebp_2 - 0xA4u) = edx;
				edx = MEM32(esi_2 + 0x14u);
				MEM32(ebp_2 - 0xA0u) = ecx;
				ecx = MEM32(esi_2 + 0x24u);
				MEM32(ebp_2 - 0x9Cu) = edx;
				edx = MEM32(esi_2 + 8u);
				MEM32(ebp_2 - 0x98u) = ecx;
				ecx = MEM32(esi_2 + 0x18u);
				MEM32(ebp_2 - 0x94u) = edx;
				edx = MEM32(esi_2 + 0x28u);
				MEM32(ebp_2 - 0x90u) = ecx;
				MEM32(ebp_2 - 0x8Cu) = edx;
				if ((eax_2 & 6u) != 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 - 0x64u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 + 0x18u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 - 0xACu;
					matrix = MEM32(g_esp);
					heading = MEM32(g_esp + 4u);
					pitch = MEM32(g_esp + 8u);
					MatrixGetHeadingPitch(matrix, heading, pitch);
					eax_2 = (uint8_t)MEM32(MEM32(ebp_2 + 0x4Cu) + 4u);
					g_esp = g_esp + 0xCu;
					if ((eax_2 & 2u) != 0u)
						MEM32(ebp_2 + 0x18u) = 0u;
					if ((eax_2 & 4u) != 0u)
						MEM32(ebp_2 - 0x64u) = 0u;
					edx = MEM32(ebp_2 + 0x18u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MEM32(ebp_2 - 0x64u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 - 0xACu;
					out = MEM32(g_esp);
					heading = MEM32(g_esp + 4u);
					pitch = MEM32(g_esp + 8u);
					MatrixSetHeadingPitch(out, heading, pitch, &ignored, &ignored_2);
					g_esp = g_esp + 0xCu;
				}
				edx = MEM32(ebp_2 + 0x7Cu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0xACu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0xDCu;
				out = MEM32(g_esp);
				a = MEM32(g_esp + 4u);
				b = MEM32(g_esp + 8u);
				Matrix3x3Multiply(out, a, b);
				g_esp = g_esp + 0xCu;
				MEM32(ebp_2 + 0x70u) = MEM32(ebp_2 + 0x7Cu) + 0x24u;
				MEM32(ebp_2 + 0x58u) = ebp_2 - 4u;
				MEM32(ebp_2 + 0x1Cu) = ebp_2 - 0x30u;
				eax = MEM32(ebp_2 + 0x1Cu);
				ebx_2 = MEM32(ebp_2 + 0x5Cu);
				ecx = MEM32(ebp_2 + 0x58u);
				edx = MEM32(ebp_2 + 0x70u);
				f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t9 = x87_round(x87_round(x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t9;
				esi_2 = MEM32(ebp_2 + 0x4Cu);
				MEM32(ebp_2 + 0x58u) = ebp_2 - 0x30u;
				MEM32(ebp_2 + 0x5Cu) = esi_2 + 8u;
				MEM32(ebp_2 + 0x70u) = ebp_2 - 0x18u;
				ebx_2 = MEM32(ebp_2 + 0x5Cu);
				ecx = MEM32(ebp_2 + 0x58u);
				eax = MEM32(ebp_2 + 0x70u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t10 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t10;
				MEM32(ebp_2 + 0x70u) = ebp_2 - 0x18u;
				ebx_2 = MEM32(ebp_2 + 0x70u);
				t11 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t11 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t12 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t13 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t14 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t12;
					MEMF(ebx_2 + 4u) = (float)t13;
					MEMF(ebx_2) = (float)t14;
					MEMF(ebp_2 + 0x68u) = (float)f0;
				}
				else
					MEMF(ebp_2 + 0x68u) = (float)f0;
				MEM32(ebp_2 + 0x70u) = ebp_2 - 0x18u;
				MEM32(ebp_2 + 0x58u) = ebp_2 - 0xDCu;
				MEM32(ebp_2 + 0x5Cu) = ebp_2 - 0x24u;
				eax = MEM32(ebp_2 + 0x5Cu);
				ebx_2 = MEM32(ebp_2 + 0x58u);
				ecx = MEM32(ebp_2 + 0x70u);
				t15 = x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx + 8u));
				t16 = x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx))));
				t17 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
				t18 = x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t18;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x64u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x6Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x24u;
				matrix = MEM32(g_esp);
				heading = MEM32(g_esp + 4u);
				pitch = MEM32(g_esp + 8u);
				MatrixGetPitchHeading(matrix, heading, pitch);
				MEMF(ebp_2 + 0x68u) = (float)x87_round(FLOAT_AT(ebp_2 + 0x6Cu) - FLOAT_AT(esi_2 + 0x30u));
				MEMF(ebp_2 + 0x54u) = (float)x87_round(FLOAT_AT(ebp_2 + 0x64u) - FLOAT_AT(esi_2 + 0x34u));
				f0 = x87_round(FLOAT_AT(esi_2 + 0x24u) * -0.033f);
				g_esp = g_esp + 0xCu;
				if (!(FLOAT_AT(ebp_2 + 0x68u) < f0))
				{
					f0 = x87_round(FLOAT_AT(esi_2 + 0x24u) * 0.033f);
					if (!(FLOAT_AT(ebp_2 + 0x68u) > f0))
						f0 = FLOAT_AT(ebp_2 + 0x68u);
				}
				MEMF(ebp_2 + 0x6Cu) = (float)x87_round(f0 + FLOAT_AT(esi_2 + 0x30u));
				f0 = x87_round(FLOAT_AT(esi_2 + 0x28u) * -0.033f);
				if (!(FLOAT_AT(ebp_2 + 0x54u) < f0))
				{
					f0 = x87_round(FLOAT_AT(esi_2 + 0x28u) * 0.033f);
					if (!(FLOAT_AT(ebp_2 + 0x54u) > f0))
						f0 = FLOAT_AT(ebp_2 + 0x54u);
				}
				MEMF(ebp_2 + 0x64u) = (float)x87_round(f0 + FLOAT_AT(esi_2 + 0x34u));
				if (!(FLOAT_AT(ebp_2 + 0x6Cu) < FLOAT_AT(esi_2 + 0x14u)))
				{
					if (FLOAT_AT(ebp_2 + 0x6Cu) > FLOAT_AT(esi_2 + 0x1Cu))
						MEM32(ebp_2 + 0x6Cu) = MEM32(esi_2 + 0x1Cu);
				}
				else
					MEM32(ebp_2 + 0x6Cu) = MEM32(esi_2 + 0x14u);
				f0 = FLOAT_AT(ebp_2 + 0x64u);
				t19 = FLOAT_AT(esi_2 + 0x18u);
				MEM32(esi_2 + 0x30u) = MEM32(ebp_2 + 0x6Cu);
				if (!(f0 < t19))
				{
					if (FLOAT_AT(ebp_2 + 0x64u) > FLOAT_AT(esi_2 + 0x20u))
						MEM32(ebp_2 + 0x64u) = MEM32(esi_2 + 0x20u);
				}
				else
					MEM32(ebp_2 + 0x64u) = MEM32(esi_2 + 0x18u);
				ecx = MEM32(ebp_2 + 0x64u);
				eax = MEM32(ebp_2 + 0x6Cu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				MEM32(esi_2 + 0x34u) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x160u;
				out = MEM32(g_esp);
				heading = MEM32(g_esp + 4u);
				pitch = MEM32(g_esp + 8u);
				MatrixSetHeadingPitch(out, heading, pitch, &ignored, &ignored_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x160u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0xACu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x54u;
				out = MEM32(g_esp);
				a = MEM32(g_esp + 4u);
				b = MEM32(g_esp + 8u);
				Matrix3x3Multiply(out, a, b);
				ecx = MEM32(esi_2 + 4u);
				g_esp = g_esp + 0x18u;
				if ((ecx & 8u) != 0u)
				{
					edx = vcGameTime - MEM32(esi_2 + 0x38u);
					MEM32(ebp_2 + 0x70u) = edx;
					f0 = (double)(int32_t)MEM32(ebp_2 + 0x70u);
					if ((int32_t)edx < 0)
						f0 = x87_round(f0 + 4.2949673e+09f);
					f1 = (double)(int32_t)MEM32(esi_2 + 0x2Cu);
					if ((int32_t)MEM32(esi_2 + 0x2Cu) < 0)
						f1 = x87_round(f1 + 4.2949673e+09f);
					f0 = x87_round(f0 / f1);
					MEMF(ebp_2 + 0x70u) = (float)f0;
					if (!(f0 < 1.0) || (ecx & 0x10u) != 0u)
					{
						eax = MEM32(ebp_2 - 0x84u);
						MEM32(ebp_2 - 0x54u) = MEM32(ebp_2 - 0x88u);
						edx = MEM32(ebp_2 - 0x80u);
						MEM32(ebp_2 - 0x50u) = eax;
						eax = MEM32(ebp_2 - 0x7Cu);
						MEM32(ebp_2 - 0x4Cu) = edx;
						edx = MEM32(ebp_2 - 0x78u);
						MEM32(ebp_2 - 0x48u) = eax;
						eax = MEM32(ebp_2 - 0x74u);
						MEM32(ebp_2 - 0x44u) = edx;
						edx = MEM32(ebp_2 - 0x70u);
						MEM32(ebp_2 - 0x40u) = eax;
						eax = MEM32(ebp_2 - 0x6Cu);
						MEM32(ebp_2 - 0x3Cu) = edx;
						edx = MEM32(ebp_2 - 0x68u);
						MEM32(ebp_2 - 0x38u) = eax;
						MEM32(ebp_2 - 0x34u) = edx;
						MEM32(esi_2 + 4u) = ecx & ~0x18u;
					}
					else
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x54u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x13Cu;
						quaternion = MEM32(g_esp);
						matrix_2 = MEM32(g_esp + 4u);
						MatrixToQuaternion(quaternion, matrix_2);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x88u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x12Cu;
						quaternion = MEM32(g_esp);
						matrix_2 = MEM32(g_esp + 4u);
						MatrixToQuaternion(quaternion, matrix_2);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = MEM32(ebp_2 + 0x70u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x12Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x13Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 + 8u;
						result = MEM32(g_esp);
						from = MEM32(g_esp + 4u);
						to = MEM32(g_esp + 8u);
						factor = MEM32(g_esp + 0xCu);
						QuaternionSlerp(result, from, to, factor);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 + 8u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x54u;
						matrix = MEM32(g_esp);
						quaternion_2 = MEM32(g_esp + 4u);
						QuaternionToMatrix3x3(matrix, quaternion_2);
						g_esp = g_esp + 0x28u;
					}
				}
				edx = MEM32(ebp_2 - 0x3Cu);
				ecx = MEM32(ebp_2 - 0x48u);
				MEM32(edi_2) = MEM32(ebp_2 - 0x54u);
				eax = MEM32(ebp_2 - 8u);
				MEM32(eax) = edx;
				MEM32(eax + 8u) = MEM32(ebp_2 - 0x50u);
				MEM32(eax + 0xCu) = MEM32(ebp_2 - 0x44u);
				MEM32(eax + 0x10u) = MEM32(ebp_2 - 0x38u);
				edx = MEM32(ebp_2 - 0x4Cu);
				MEM32(eax - 4u) = ecx;
				MEM32(eax + 0x18u) = edx;
				edx = MEM32(ebp_2 - 0x40u);
				MEM32(eax + 4u) = 0u;
				MEM32(eax + 0x14u) = 0u;
				MEM32(eax + 0x24u) = 0u;
				ecx = MEM32(ebp_2 - 4u);
				MEM32(eax + 0x1Cu) = edx;
				edx = MEM32(ebp_2 - 0x34u);
				MEM32(eax + 0x28u) = ecx;
				ecx = MEM32(ebp_2 + 4u);
				MEM32(eax + 0x20u) = edx;
				edx = MEM32(ebp_2);
				MEM32(eax + 0x30u) = ecx;
				ecx = MEM32(ebp_2 + 0x4Cu);
				MEM32(eax + 0x2Cu) = edx;
				MEM32(eax + 0x34u) = 0x3F800000u;
				ebx_2 = eax;
			}
			t20 = MEM32(ebp_2 - 0x58u);
			MEM32(ebp_2 - 0x58u) = t20 - 1u;
			if (t20 == 1u)
				MEM32(ebp_2 + 0x4Cu) = 0u;
			else
				MEM32(ebp_2 + 0x4Cu) = ecx + 0x3Cu;
		}
		ecx = MEM32(ebp_2 - 0x5Cu);
		esi_2 = MEM32(ebp_2 - 0xCu) + 0x80u;
		ebx_2 += 0x40u;
		eax = MEM32(ebp_2 + 0x48u) + 1u;
		MEM32(ebp_2 + 0x48u) = eax;
		MEM32(ebp_2 - 0xCu) = esi_2;
		MEM32(ebp_2 - 8u) = ebx_2;
	} while ((int32_t)eax < (int32_t)ecx);
	eax = MEM32(ebp_2 + 0x7Cu);
	MEM32(eax + 0xC0u) = MEM32(eax + 0xC0u) | 4u;
	g_esp = ebp_2 + 0x74u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	return ebp_2;
}

/* For each source entry of the object at +0xBC, copies or builds a 0x40 matrix into the object's matrix
   array using Matrix4x4Copy or MatrixMultiply4x4, then sets flag 4. */
void MultiSubObjectRebuildMatrices(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, left = 0, matrix = 0, out = 0, result = 0, right = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	stack = handle;
	eax = stack;
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			stack = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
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
	ecx = MEM32(esi + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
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
		{
			right = (eax << 6) + ebx;
			left = esi;
			result = edi;
			MatrixMultiply4x4(result, left, right);
		}
		else
		{
			matrix = esi;
			out = edi;
			Matrix4x4Copy(out, matrix);
		}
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, priority_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = MEM32(ebx + 0xF4u);
	priority_2 = priority;
	esi = 0u;
	if ((int32_t)eax > 0)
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
	eax = esi;
	MotionListInsertAt(eax, ebx);
	edx = esi * 0x44u + ebx + 0xF8u;
	x86_rep_stos32(edx, 0u, 0x11u);
	MEM32(edx + 0x20u) = vcGameTime;
	MEM32(edx + 0x30u) = priority_2;
	MEM32(edx + 0x1Cu) = 0x3F800000u;
	MEM32(edx + 0x40u) = 0x3F800000u;
	eax = edx;
	return eax;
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, priority_2 = 0;
	uint32_t saved_flags = 0, saved_blend_ms = 0, saved_arg2 = 0, saved_motion_handle = 0;

	saved_motion_handle = motion_handle;
	saved_arg2 = arg2;
	saved_blend_ms = blend_ms;
	saved_flags = flags;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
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
	eax = esi;
	MotionListInsertAt(eax, ebx);
	eax = esi * 0x44u + ebx + 0xF8u;
	MEM32(eax + 4u) = saved_arg2;
	MEM32(eax) = saved_motion_handle;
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
	MEM32(eax + 0x24u) = saved_blend_ms;
	MEM32(eax + 0x30u) = priority_2;
	MEM32(eax + 0x38u) = saved_flags | 8u;
	MEM32(eax + 0x40u) = 0x3F800000u;
	return eax;
}

/* Creates a motion entry with arg1 at +0, arg2 at +0x24/+0x28, priority arg3 at +0x30 and flags 0x58 at
   +0x38, its end time (+0x2C) being vcGameTime plus ObjectCacheGetDurationMs(arg1). */
uint32_t MotionListCreateEntryPlayOnce(uint32_t handle, uint32_t motion_handle, uint32_t blend_ms, uint32_t priority)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, priority_2 = 0;
	uint32_t saved_blend_ms = 0, saved_motion_handle = 0;

	saved_motion_handle = motion_handle;
	saved_blend_ms = blend_ms;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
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
	eax = esi;
	MotionListInsertAt(eax, ebx);
	eax = saved_motion_handle;
	ecx = saved_blend_ms;
	esi = esi * 0x44u + ebx + 0xF8u;
	MEM32(esi) = eax;
	MEM32(esi + 8u) = edi;
	MEM32(esi + 4u) = edi;
	MEM32(esi + 0xCu) = edi;
	MEM32(esi + 0x18u) = edi;
	MEM32(esi + 0x1Cu) = 0x3F800000u;
	MEM32(esi + 0x10u) = edi;
	MEM32(esi + 0x14u) = edi;
	handle = eax;
	MEM32(esi + 0x20u) = vcGameTime;
	MEM32(esi + 0x24u) = ecx;
	MEM32(esi + 0x28u) = ecx;
	eax = ObjectCacheGetDurationMs(handle);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, handle_2 = 0;
	uint32_t saved_priority = 0, saved_blend_ms = 0, saved_arg3 = 0, saved_arg2 = 0, saved_motion_handle = 0;

	saved_motion_handle = motion_handle;
	saved_arg2 = arg2;
	saved_arg3 = arg3;
	saved_blend_ms = blend_ms;
	saved_priority = priority;
	handle_2 = handle;
	ebp = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ebp || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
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
	eax = esi;
	MotionListInsertAt(eax, ebx);
	eax = saved_motion_handle;
	esi = esi * 0x44u + ebx + 0xF8u;
	MEM32(esi + 4u) = saved_arg2;
	MEM32(esi) = eax;
	MEM32(esi + 8u) = ebp;
	MEM32(esi + 0xCu) = ebp;
	MEM32(esi + 0x18u) = saved_arg3;
	MEM32(esi + 0x1Cu) = 0x3F800000u;
	MEM32(esi + 0x10u) = ebp;
	MEM32(esi + 0x14u) = ebp;
	MEM32(esi + 0x20u) = vcGameTime;
	ecx = saved_blend_ms;
	handle = eax;
	MEM32(esi + 0x24u) = ecx;
	MEM32(esi + 0x28u) = ecx;
	eax = ObjectCacheGetDurationMs(handle);
	eax += MEM32(esi + 0x20u);
	MEM32(esi + 0x3Cu) = ebp;
	MEM32(esi + 0x2Cu) = eax;
	MEM32(esi + 0x30u) = saved_priority;
	MEM32(esi + 0x38u) = 0x5Cu;
	MEM32(esi + 0x40u) = 0x3F800000u;
}

/* Inserts a motion (arg1) into the object's motion list at the slot chosen by descending priority
   (arg3), calling MotionListInsertAt and setting the entry's start time from vcGameTime and end time
   from ObjectCacheGetDurationMs plus vcGameTime. */
uint32_t MotionListAdd(uint32_t handle, uint32_t motion_handle, uint32_t blend_ms, uint32_t priority)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, priority_2 = 0;
	uint32_t saved_blend_ms = 0, saved_motion_handle = 0;

	saved_motion_handle = motion_handle;
	saved_blend_ms = blend_ms;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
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
	eax = esi;
	MotionListInsertAt(eax, ebx);
	eax = saved_motion_handle;
	ecx = saved_blend_ms;
	esi = esi * 0x44u + ebx + 0xF8u;
	MEM32(esi) = eax;
	MEM32(esi + 8u) = edi;
	MEM32(esi + 4u) = edi;
	MEM32(esi + 0xCu) = edi;
	MEM32(esi + 0x18u) = edi;
	MEM32(esi + 0x1Cu) = 0x3F800000u;
	MEM32(esi + 0x10u) = edi;
	MEM32(esi + 0x14u) = edi;
	handle = eax;
	MEM32(esi + 0x20u) = vcGameTime;
	MEM32(esi + 0x24u) = ecx;
	MEM32(esi + 0x28u) = ecx;
	eax = ObjectCacheGetDurationMs(handle);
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0;

	handle_2 = handle;
	eax = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			edi = ecx;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = MEM32(edi + 0xF4u);
	ecx = 0u;
	if ((int32_t)esi <= 0)
		return eax;
	edx = edi + 0x130u;
	while ((MEM8(edx) & 1u) == 0u)
	{
		ecx++;
		edx += 0x44u;
		if ((int32_t)esi <= (int32_t)ecx)
			return eax;
	}
	eax = ecx * 0x44u + edi + 0xF8u;
	return eax;
}

/* Returns the index of the first motion entry whose flags byte at +0x38 has bit 0 set, or -1 if none. */
uint32_t MotionListFindActiveIndex(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
		ecx = vcObjectCacheData;
	edx = MEM32(ecx + 0xF4u);
	eax = 0u;
	if ((int32_t)edx <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	ecx += 0x130u;
	do
	{
		if ((MEM8(ecx) & 1u) != 0u)
			return eax;
		eax++;
		ecx += 0x44u;
	} while ((int32_t)eax < (int32_t)edx);
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Returns a pointer to the motion entry whose motion pointer equals arg1, also checking the alternate
   motion pointer at +4 when the flags byte at +0x38 has bit 4 set, or 0 if none. */
uint32_t MotionListFindByMotion(uint32_t handle, uint32_t motion_handle)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, motion_handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = MEM32(edi + 0xF4u);
	ecx = 0u;
	if ((int32_t)esi <= 0)
	{
		eax = 0u;
		return eax;
	}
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
		ecx++;
		eax += 0x44u;
		if ((int32_t)esi <= (int32_t)ecx)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = ecx * 0x44u + edi + 0xF8u;
	return eax;
}

/* Sets the object's motion list count at +0xF4 to 0. */
uint32_t MotionListClear(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0;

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
		eax = 0u;
		MEM32(0xF4u) = ecx;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0xF4u) = ecx;
	return eax;
}

/* Sets the first motion entry's priority field at +0x128 to 0. */
uint32_t MotionListClearFirstPriority(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0;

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
		eax = 0u;
		MEM32(0x128u) = ecx;
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x128u) = ecx;
	return eax;
}

/* Gives a motion entry of an object's motion list a new motion: the one it had (+4) and its time (+0xC)
   go to +0 and +8, the new handle goes to +4, and the entry's time at +0xC and +0x14 is the new motion's
   length times how far the old one had got (+8 over its length), so the new motion goes on from the same
   fraction. The ground movement update (0x4E2C0 and 0x4FB50) calls it when its motion changes. */
uint32_t MotionEntrySwitchMotion(uint32_t eax, uint32_t entry, uint32_t motion_handle)
{
	uint32_t edi = 0, esi = 0, motion_entry = 0, motion_handle_2 = 0, previous_motion = 0;
	double f0 = 0;

	motion_handle_2 = motion_handle;
	if (motion_handle_2 == 0u)
		return eax;
	motion_entry = entry;
	MotionEntry_previous_motion(motion_entry) = MotionEntry_motion(motion_entry);
	MEM32(motion_entry + 0x10u) = MEM32(motion_entry + 0x14u);
	MotionEntry_previous_time_BITS(motion_entry) = MotionEntry_time_BITS(motion_entry);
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
			edi = vcClassByType(previous_motion >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((previous_motion & 0xFFFFu) * 0x4Cu + MEM32(edi + 0x6Cu));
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
	eax = MEM32((motion_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(motion_handle_2 >> 16) + 0x6Cu));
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
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, record_2 = 0;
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
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	ecx = MEM32(record_2 + 4u);
	if (ecx == esi)
	{
		f0 = x87_round(FLOAT_AT(record_2 + 0xCu) / (double)(int32_t)MEM32(eax));
		MEMF(record_2 + 8u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		MEMF(record_2 + 0x10u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		return eax;
	}
	if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		f0 = x87_round(FLOAT_AT(record_2 + 0xCu) / (double)(int32_t)MEM32(eax));
		MEMF(record_2 + 8u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		MEMF(record_2 + 0x10u) = (float)x87_round((double)(int32_t)MEM32(edi) * f0);
		return eax;
	}
	vcObjectCacheHandle = ecx;
	eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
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
void MotionListUpdate(uint32_t edi, uint32_t arg0, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint16_t eax_2 = 0;
	uint32_t count = 0, destination = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, handle = 0, ignored = 0, initialize = 0, model = 0, pass_flags = 0, source = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, saved_ebp = 0, saved_edi = 0, saved_arg0 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	double f0 = 0, f1 = 0;

	saved_arg0 = arg0;
	ecx = arg0;
	if (ecx != vcObjectCacheHandle)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			stack_10 = 0u;
		else
		{
			eax = vcClassByType(ecx >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
			vcObjectCacheData = eax;
			stack_10 = eax;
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
		{
			*p_eax = eax;
			return;
		}
		saved_ebp = *p_ebp;
		saved_edi = edi;
		handle = ecx;
		eax = MotionListFindActiveIndex(handle);
		ebp = eax;
		eax = MEM32(ebx + 0xBCu);
		vcObjectCacheResolve(&eax, &ignored);
		eax = MEM32(ebx + 0xF4u);
		if ((int32_t)eax > 1 && ebp != 0xFFFFFFFFu)
		{
			edi_2 = eax - 1u;
			if ((int32_t)ebp < (int32_t)edi_2)
			{
				ebx = edi_2 * 0x44u + ebx + 0x134u;
				do
				{
					if ((MEM8(ebx - 4u) & 1u) != 0u && FLOAT_AT(ebx) == 0.0f)
					{
						esi = stack_10;
						ecx = edi_2;
						MotionListRemoveAt(ecx, esi);
						esi = stack;
					}
					edi_2--;
					ebx -= 0x44u;
				} while ((int32_t)ebp < (int32_t)edi_2);
			}
		}
		ebx = stack_10;
		t1 = MEM32(ebx + 0xF4u) - 1u;
		ebp = t1;
		if ((int32_t)t1 < 0)
		{
			ecx = MEM32(ebx + 0xC0u) | 1u;
			edi_2 = saved_edi;
			MEM32(ebx + 0xF0u) = esi;
			MEM32(ebx + 0xC0u) = ecx;
			*p_ebp = saved_ebp;
			if ((ecx & 1u) != 0u)
			{
				model = ebx;
				*p_ebp = MeshUpdateSkinning(ebx, *p_ebp, esi, edi_2, model);
			}
			pass_flags = 0u;
			initialize = 1u;
			handle = saved_arg0;
			eax = vcSceneObjectRefresh(handle, initialize, pass_flags);
			*p_eax = eax;
			return;
		}
		edi_2 = ebp * 0x44u + ebx + 0x100u;
		do
		{
			if ((MEM8(edi_2 + 0x30u) & 0x40u) == 0u || esi < MEM32(edi_2 + 0x24u))
			{
				edx = esi - MEM32(ebx + 0xF0u);
				stack = edx;
				f0 = (double)(int32_t)stack;
				if ((int32_t)edx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				eax = MEM32(edi_2 - 8u);
				stack = float_to_bits((float)x87_round(x87_round(f0 * FLOAT_AT(edi_2 + 0x14u)) * 0.001f));
				if (eax != 0u)
				{
					if (eax != vcObjectCacheHandle)
					{
						if ((eax & ~0xFFFFFFu) != 0u)
							ecx = 0u;
						else
						{
							vcObjectCacheHandle = eax;
							eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
							vcObjectCacheData = eax;
							ecx = eax;
						}
					}
					else
						ecx = vcObjectCacheData;
					MEM32(edi_2 + 8u) = MEM32(edi_2);
					f0 = x87_round(x87_round(x87_float(stack) * FLOAT_AT(ecx + 8u)) + FLOAT_AT(edi_2));
					stack_C = float_to_bits((float)f0);
					MEMF(edi_2) = (float)f0;
					if (!(FLOAT_AT(ecx + 8u) > 0.0f))
					{
						if (FLOAT_AT(ecx + 8u) < 0.0f)
						{
							ebx = MEM32(edi_2 + 0x30u);
							eax_2 = (uint16_t)x87_status(x87_float(stack_C), 0.0f, 0u);
							if ((ebx & 0x20u) == 0u)
							{
								if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
									MEM32(edi_2) = 0u;
							}
							else if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
							{
								f0 = x87_float(stack_C);
								f1 = (double)(int32_t)MEM32(ecx);
								MEMF(edi_2) = (float)x87_CIfmod(0x121003u, f0, f1);
								if ((int8_t)ebx < 0)
								{
									t2 = MEM32(edi_2 + 0x2Cu);
									MEM32(edi_2 + 0x2Cu) = t2 - 1u;
									if (t2 == 1u)
										MEM32(edi_2 + 0x30u) = ebx & ~0xA0u;
								}
							}
						}
					}
					else
					{
						ebx = MEM32(edi_2 + 0x30u);
						if ((ebx & 0x20u) == 0u)
						{
							stack_8 = MEM32(ecx) - 1u;
							f0 = (double)(int32_t)stack_8;
							if (x87_float(stack_C) >= f0)
								MEMF(edi_2) = (float)f0;
						}
						else
						{
							stack_8 = float_to_bits((float)(double)(int32_t)MEM32(ecx));
							if (x87_float(stack_C) >= x87_float(stack_8))
							{
								f0 = x87_float(stack_C);
								f1 = x87_float(stack_8);
								MEMF(edi_2) = (float)x87_CIfmod(0x121003u, f0, f1);
								if ((int8_t)ebx < 0)
								{
									t2 = MEM32(edi_2 + 0x2Cu);
									MEM32(edi_2 + 0x2Cu) = t2 - 1u;
									if (t2 == 1u)
										MEM32(edi_2 + 0x30u) = ebx & ~0xA0u;
								}
							}
						}
					}
				}
				if ((MEM8(edi_2 + 0x30u) & 4u) != 0u)
				{
					eax = MEM32(edi_2 - 4u);
					if (eax != 0u)
					{
						if (eax != vcObjectCacheHandle)
						{
							if ((eax & ~0xFFFFFFu) != 0u)
								ecx = 0u;
							else
							{
								vcObjectCacheHandle = eax;
								eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
								vcObjectCacheData = eax;
								ecx = eax;
							}
						}
						else
							ecx = vcObjectCacheData;
						MEM32(edi_2 + 0xCu) = MEM32(edi_2 + 4u);
						f0 = x87_round(x87_round(x87_float(stack) * FLOAT_AT(ecx + 8u)) + FLOAT_AT(edi_2 + 4u));
						stack_C = float_to_bits((float)f0);
						MEMF(edi_2 + 4u) = (float)f0;
						if (!(FLOAT_AT(ecx + 8u) > 0.0f))
						{
							if (FLOAT_AT(ecx + 8u) < 0.0f)
							{
								ebx = MEM32(edi_2 + 0x30u);
								eax_2 = (uint16_t)x87_status(x87_float(stack_C), 0.0f, 0u);
								if ((ebx & 0x20u) == 0u)
								{
									if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
										MEM32(edi_2 + 4u) = 0u;
								}
								else if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
								{
									MEMF(edi_2 + 4u) = (float)x87_CIfmod(0x121143u, x87_float(stack_C), (double)(int32_t)MEM32(ecx));
									if ((int8_t)ebx < 0)
									{
										t3 = MEM32(edi_2 + 0x2Cu);
										MEM32(edi_2 + 0x2Cu) = t3 - 1u;
										if (t3 == 1u)
											MEM32(edi_2 + 0x30u) = ebx & ~0xA0u;
									}
								}
							}
						}
						else
						{
							ebx = MEM32(edi_2 + 0x30u);
							if ((ebx & 0x20u) == 0u)
							{
								stack = MEM32(ecx) - 1u;
								f0 = (double)(int32_t)stack;
								if (x87_float(stack_C) >= f0)
									MEMF(edi_2 + 4u) = (float)f0;
							}
							else
							{
								stack_8 = float_to_bits((float)(double)(int32_t)MEM32(ecx));
								if (x87_float(stack_C) >= x87_float(stack_8))
								{
									MEMF(edi_2 + 4u) = (float)x87_CIfmod(0x1210D3u, x87_float(stack_C), x87_float(stack_8));
									if ((int8_t)ebx < 0)
									{
										t4 = MEM32(edi_2 + 0x2Cu);
										MEM32(edi_2 + 0x2Cu) = t4 - 1u;
										if (t4 == 1u)
											MEM32(edi_2 + 0x30u) = ebx & ~0xA0u;
									}
								}
							}
						}
					}
				}
				eax = MEM32(edi_2 + 0x30u);
				if ((eax & 8u) != 0u)
				{
					ecx = MEM32(edi_2 + 0x1Cu);
					edx = MEM32(edi_2 + 0x18u);
					if (ecx + edx <= esi)
					{
						eax &= ~8u;
						MEM32(edi_2 + 0x34u) = 0x3F800000u;
						MEM32(edi_2 + 0x30u) = eax;
						if ((eax & 0x20u) != 0u && (eax & 1u) != 0u)
							MEM32(stack_10 + 0xF4u) = ebp + 1u;
					}
					else
					{
						eax = esi - edx;
						stack = eax;
						f0 = (double)(int32_t)stack;
						if ((int32_t)eax < 0)
							f0 = x87_round(f0 + 4.2949673e+09f);
						stack = ecx;
						f1 = (double)(int32_t)stack;
						if ((int32_t)ecx < 0)
							f1 = x87_round(f1 + 4.2949673e+09f);
						MEMF(edi_2 + 0x34u) = (float)x87_round(f0 / f1);
					}
				}
				if ((MEM8(edi_2 + 0x30u) & 0x10u) != 0u)
				{
					eax = MEM32(edi_2 + 0x24u);
					ecx = MEM32(edi_2 + 0x20u);
					if (eax - ecx < esi)
					{
						eax -= esi;
						stack = eax;
						f0 = (double)(int32_t)stack;
						if ((int32_t)eax < 0)
							f0 = x87_round(f0 + 4.2949673e+09f);
						stack = ecx;
						f1 = (double)(int32_t)stack;
						if ((int32_t)ecx < 0)
							f1 = x87_round(f1 + 4.2949673e+09f);
						MEMF(edi_2 + 0x34u) = (float)x87_round(f0 / f1);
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
					{
						count = eax * 0x44u;
						source = edi_2 + 0x3Cu;
						destination = edi_2 - 8u;
						x86_call(crt_memmove, 0x00120EE1u, 3, destination, source, count);
					}
					MEM32(ebx + 0xF4u) = MEM32(ebx + 0xF4u) - 1u;
				}
			}
			ebp--;
			edi_2 -= 0x44u;
		} while ((int32_t)ebp >= 0);
		ecx = MEM32(ebx + 0xC0u) | 1u;
		edi_2 = saved_edi;
		MEM32(ebx + 0xF0u) = esi;
		MEM32(ebx + 0xC0u) = ecx;
		*p_ebp = saved_ebp;
		if ((ecx & 1u) != 0u)
		{
			model = ebx;
			*p_ebp = MeshUpdateSkinning(ebx, *p_ebp, esi, edi_2, model);
		}
		pass_flags = 0u;
		initialize = 1u;
		handle = saved_arg0;
		eax = vcSceneObjectRefresh(handle, initialize, pass_flags);
		*p_eax = eax;
		return;
	}
	*p_eax = eax;
}

/* Calls MotionListUpdate with 0 and 1 and the object handle it is given and returns its result;
   ItemStartMotion passes the object from field +0x54 and PlayerStandInMSONodeUpdate calls it when a
   linked object is unloaded. */
void LinkedObjectUnload(uint32_t edi, uint32_t handle, uint32_t *p_eax, uint32_t *p_ebp)
{
	MotionListUpdate(edi, handle, p_eax, p_ebp);
}

/* Forwards its four arguments straight to ObjectGetBoneWorldTransform. */
uint32_t ObjectGetBoneWorldTransformThunk(uint32_t handle, uint32_t node, uint32_t matrix, uint32_t position)
{
	return ObjectGetBoneWorldTransform(handle, node, matrix, position);
}

/* Draws a cached object's mesh with a fade factor derived from vcGameTime and the object's fade timers
   (fields 0x474/0x478) and visibility flags (0xC0), transforming the object box with
   PlaneSetTransformInverse and BoxGetCornersByDirection, appending slots with ArrayAppendSlot, and
   skinning vertices with SkinMeshVertices. */
uint32_t ObjectDrawFade(uint32_t handle, uint32_t camera, uint32_t skip_cull, uint32_t point)
{
	bool L_12151C = false;
	uint32_t zero = 0;
	uint32_t box = 0, box_2 = 0, camera_2 = 0, camera_3 = 0, corner_a = 0, corner_b = 0, direction = 0, draw_record = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, group_index = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, level = 0, list_index = 0, mesh = 0, multi_sub = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, query_box = 0, rotation = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack_A0 = 0, stack_A4 = 0, saved_point = 0, saved_skip_cull = 0, saved_camera = 0, saved_handle = 0;
	uint32_t t3 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x8Cu;
	saved_handle = handle;
	saved_camera = camera;
	saved_skip_cull = skip_cull;
	saved_point = point;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	camera_2 = camera;
	position = esi + 0x24u;
	rotation = esi;
	planes = camera_2 + 0x90u;
	ebp = 0u;
	new_planes = g_esp + 0x2Cu;
	MEM32(g_esp + 0xCu) = 0x7Fu;
	MEM32(g_esp + 4u) = 0u;
	PlaneSetTransformInverse(new_planes, planes, rotation, position);
	if (saved_skip_cull == 0u)
	{
		box = esi + 0x60u;
		planes_2 = g_esp + 0x2Cu;
		BoxClassifyAgainstPlanes(planes_2, box, &eax, &ignored_2);
		if (eax == ebp)
		{
			g_esp = g_esp + 0x8Cu;
			return eax;
		}
		zero = eax - 2u == 0u;
		MEM32(g_esp + 0xCu) = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	corner_b = g_esp + 0x20u;
	MEM32(g_esp) = g_esp + 0x2Cu;
	corner_a = g_esp + 0x14u;
	direction = g_esp + 0x2Cu;
	box_2 = esi + 0x60u;
	BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &ignored_2);
	edx = g_esp + 0x14u;
	MEM32(g_esp + 8u) = edx;
	ebx = MEM32(g_esp);
	ecx = MEM32(g_esp + 8u);
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(g_esp + 0x10u) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	eax = camera_2 + 0x290u;
	MEM32(g_esp + 8u) = eax;
	ebx = MEM32(g_esp + 8u);
	vector3_2 = saved_point;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3_2));
	MEMF(g_esp) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3_2)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3_2))));
	ecx = MEM32(esi + 0xC0u);
	MEMF(g_esp + 8u) = (float)x87_round(x87_round(FLOAT_AT(g_esp) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((ecx & 8u) == 0u)
	{
		if ((ecx & 0x10u) == 0u)
		{
			if (!(FLOAT_AT(g_esp) < 0.0f))
			{
				if (FLOAT_AT(g_esp) > 1.0)
					MEM32(g_esp) = 0x3F800000u;
			}
			else
				MEM32(g_esp) = 0u;
		}
		else
		{
			edx = MEM32(esi + 0x478u);
			edi = vcGameTime;
			eax = MEM32(esi + 0x474u) + edx;
			MEM32(g_esp + 4u) = 1u;
			if (eax <= edi)
			{
				MEM32(esi + 0xC0u) = ecx & ~0x10u;
				MEM32(g_esp) = 0x3F800000u;
			}
			else
			{
				eax -= edi;
				MEM32(g_esp + 0x10u) = eax;
				f0 = (double)(int32_t)MEM32(g_esp + 0x10u);
				if ((int32_t)eax < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				MEM32(g_esp + 0x10u) = edx;
				f1 = (double)(int32_t)MEM32(g_esp + 0x10u);
				if ((int32_t)edx < 0)
					f1 = x87_round(f1 + 4.2949673e+09f);
				f0 = x87_round(1.0 - x87_round(f0 / f1));
				MEMF(g_esp) = (float)f0;
				if (!(FLOAT_AT(g_esp) < 0.0f))
				{
					if (FLOAT_AT(g_esp) > 1.0)
						MEM32(g_esp) = 0x3F800000u;
				}
				else
					MEM32(g_esp) = 0u;
			}
		}
	}
	else
	{
		ecx = MEM32(esi + 0x478u);
		edx = vcGameTime;
		eax = MEM32(esi + 0x474u) + ecx;
		MEM32(g_esp + 4u) = 1u;
		if (eax <= edx)
		{
			g_esp = g_esp + 0x8Cu;
			return eax;
		}
		eax -= edx;
		MEM32(g_esp + 0x10u) = eax;
		f0 = (double)(int32_t)MEM32(g_esp + 0x10u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(g_esp + 0x10u) = ecx;
		f1 = (double)(int32_t)MEM32(g_esp + 0x10u);
		if ((int32_t)ecx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		f0 = x87_round(f0 / f1);
		MEMF(g_esp) = (float)f0;
		if (!(FLOAT_AT(g_esp) < 0.0f))
		{
			if (FLOAT_AT(g_esp) > 1.0)
				MEM32(g_esp) = 0x3F800000u;
		}
		else
			MEM32(g_esp) = 0u;
	}
	if ((int32_t)MEM32(esi + 0x6BCu) > 0)
	{
		ebx = esi + 0x49Cu;
		do
		{
			eax = MEM32(ebx - 0x20u);
			if (eax == vcObjectCacheHandle)
			{
				edi = vcObjectCacheData;
				L_12151C = true;
			}
			if (L_12151C || (eax != 0u && (eax & ~0xFFFFFFu) == 0u))
			{
				if (!L_12151C)
				{
					vcObjectCacheHandle = eax;
					edx = vcClassByType(eax >> 16);
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
					vcObjectCacheData = eax;
					edi = eax;
				}
				L_12151C = false;
				if (edi != 0u)
				{
					eax = MEM32(g_esp + 4u);
					MEM32(ebx - 0x1Cu) = eax;
					t3 = eax & 1u;
					eax = t3;
					if (t3 != 0u)
					{
						edx = MEM32(g_esp);
						MEM32(ebx) = edx;
					}
					if (eax == 0u)
					{
						if (MEM32(edi + 0x3Cu) != 1u)
						{
							edx = saved_camera;
							stack_A0 = 0u;
							stack_A4 = edx;
						}
						else
						{
							stack_A0 = 1u;
							stack_A4 = saved_camera;
						}
					}
					else
					{
						stack_A0 = 1u;
						MEM32(ebx) = MEM32(g_esp);
						stack_A4 = saved_camera;
					}
					camera_3 = stack_A4;
					list_index = stack_A0;
					draw_record = ArrayAppendSlot(edx, camera_3, list_index);
					DrawRecord_depth_BITS(draw_record) = MEM32(g_esp + 8u);
					DrawRecord_draw(draw_record) = 0x141AB0u;
					DrawRecord_object(draw_record) = saved_handle;
					MEM32(draw_record + 0x48u) = ebp;
					DrawRecord_sort_order(draw_record) = MEM32(edi + 0x40u);
					edx = MEM32(ebx - 0x20u);
					ecx = MEM32(g_esp + 0xCu);
					DrawRecord_sort_handle(draw_record) = edx;
					MEM32(draw_record + 0x54u) = ecx;
				}
			}
			ebx += 0x24u;
			ebp++;
		} while ((int32_t)ebp < (int32_t)MEM32(esi + 0x6BCu));
	}
	eax = MEM32(esi + 0xC8u);
	ecx = MEM32(esi + 0xCCu);
	ebx = 0u;
	MEM32(g_esp) = ecx;
	MEM32(g_esp + 0xCu) = 0u;
	if ((int32_t)eax <= 0)
	{
		vector3 = saved_point;
		query_box = esi + 0x60u;
		eax = SceneGraphCollectValidObjects(esi, query_box, vector3);
		g_esp = g_esp + 0x8Cu;
		return eax;
	}
	MEM32(g_esp + 4u) = ebx;
	do
	{
		eax = MEM32(ecx);
		if (eax != 0u && (MEM8(ecx + 0xCu) & 4u) == 0u)
		{
			if (eax != vcObjectCacheHandle)
			{
				if ((eax & ~0xFFFFFFu) != 0u)
					edx = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					edx = eax;
				}
			}
			else
				edx = vcObjectCacheData;
			ebp = MEM32(edx + 8u);
			ecx = 0u;
			edi = 0u;
			if ((int32_t)ebp > 0)
			{
				ebx = edx + 0x18u;
				do
				{
					if (FLOAT_AT(ebx) < 0.0f || FLOAT_AT(ebx) > FLOAT_AT(g_esp + 8u))
						break;
					ecx += MEM32(edx + 4u);
					ebx += 4u;
					edi++;
				} while ((int32_t)edi < (int32_t)ebp);
				ebx = MEM32(g_esp + 0xCu);
			}
			if ((int32_t)ecx < (int32_t)MEM32(edx + 0xCu))
			{
				ecx = MEM32(esi + 0xCCu);
				ebp = MEM32(g_esp + 4u);
				eax = MEM32(ecx + ebp);
				ecx += ebp;
				if (eax != 0u && (MEM8(ecx + 0xCu) & 4u) == 0u)
				{
					if (eax != vcObjectCacheHandle)
					{
						if ((eax & ~0xFFFFFFu) != 0u)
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
					if ((MEM8(eax) & 1u) != 0u)
					{
						mesh = eax;
						level = edi;
						group_index = ebx;
						multi_sub = esi;
						SkinMeshVertices(multi_sub, group_index, level, mesh);
					}
				}
			}
		}
		eax = MEM32(esi + 0xC8u);
		edi = MEM32(g_esp + 4u) + 0x138u;
		ecx = MEM32(g_esp) + 0x138u;
		ebx++;
		MEM32(g_esp + 0xCu) = ebx;
		MEM32(g_esp + 4u) = edi;
		MEM32(g_esp) = ecx;
	} while ((int32_t)ebx < (int32_t)eax);
	vector3 = saved_point;
	query_box = esi + 0x60u;
	eax = SceneGraphCollectValidObjects(esi, query_box, vector3);
	g_esp = g_esp + 0x8Cu;
	return eax;
}

/* Copies the sub-objects of the object in arg1 into arg0: releases the child at +0xBC, frees and
   reallocates the +0xCC/+0xD0 arrays from the cache data, then calls MultiSubObjectSetGroup and
   MultiSubObjectSetElement per entry and finishes with MultiSubObjectCollectElementIds and
   MultiSubObjectUpdateBounds. */
void MultiSubObjectAssign(uint32_t handle, uint32_t model_handle)
{
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, group = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, object_handle = 0, ptr = 0, size = 0, value = 0;
	uint32_t stack_1FFFFC = 0, saved_handle = 0;

	saved_handle = handle;
	stack_1FFFFC = model_handle;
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
			edx = vcClassByType(handle_2 >> 16);
			eax = handle_2;
			vcObjectCacheHandle = eax;
			ebp = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ebp;
			esi = ebp;
		}
	}
	else
	{
		ebp = vcObjectCacheData;
		esi = ebp;
	}
	edi = stack_1FFFFC;
	if (edi != eax)
	{
		if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
			stack_1FFFFC = 0u;
		else
		{
			ecx = vcClassByType(edi >> 16);
			vcObjectCacheHandle = edi;
			eax = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			stack_1FFFFC = eax;
		}
		ebp = stack_1FFFFC;
	}
	else
		stack_1FFFFC = ebp;
	handle = edi;
	x86_call(vcObjectAddRef_entry, 0x001217D7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = MEM32(esi + 0xBCu);
	x86_call(vcObjectRelease_entry, 0x001217E3u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	edx = MEM32(esi + 0xD0u);
	ptr = edx;
	MEM32(esi + 0xBCu) = edi;
	g_edx = edx;
	x86_call(crt_free, 0x001217F5u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edi = 0u;
	ptr = MEM32(esi + 0xCCu);
	MEM32(esi + 0xD0u) = 0u;
	g_edx = edx;
	x86_call(crt_free, 0x00121809u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	MEM32(esi + 0xCCu) = 0u;
	eax = MEM32(ebp);
	if ((int32_t)eax > 0)
	{
		size = 0x40u;
		count = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x00121821u, 2, count, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		MEM32(esi + 0xD0u) = eax;
	}
	eax = MEM32(ebp + 0xCu);
	if ((int32_t)edi < (int32_t)eax)
	{
		size = 0x40u;
		count = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x00121839u, 2, count, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		MEM32(esi + 0xD4u) = eax;
	}
	eax = MEM32(ebp + 4u);
	MEM32(esi + 0xC8u) = eax;
	if ((int32_t)edi < (int32_t)eax)
	{
		size = 0x138u;
		count = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x0012185Au, 2, count, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		MEM32(esi + 0xCCu) = eax;
	}
	edi = MEM32(ebp + 0x10u);
	handle = handle_2;
	MultiSubObjectRebuildMatrices(handle);
	ebx = 0u;
	if ((int32_t)MEM32(ebp + 4u) > 0)
	{
		do
		{
			object_handle = MEM32(edi);
			value = MEM32(edi + 4u);
			group = ebx;
			handle = saved_handle;
			MultiSubObjectSetGroup(handle, group, value, object_handle);
			esi = 0u;
			if ((int32_t)MEM32(edi + 8u) > 0)
			{
				ebp = edi + 0xCu;
				do
				{
					object_handle = MEM32(ebp);
					index = esi;
					group = ebx;
					handle = saved_handle;
					MultiSubObjectSetElement(handle, group, index, object_handle);
					ebp += 4u;
					esi++;
				} while ((int32_t)esi < (int32_t)MEM32(edi + 8u));
				ebp = stack_1FFFFC;
			}
			edi += 0x2Cu;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(ebp + 4u));
	}
	esi = saved_handle;
	handle = esi;
	MultiSubObjectCollectElementIds(handle);
	handle = esi;
	MultiSubObjectUpdateBounds(handle);
}

/* Resolves the object's cache data and loops over the child count at +0x290 calling ObjectSetNodeEnabled
   with a zero argument for each index, removing the sub-object's children. */
void MultiSubObjectRemoveChildren(uint32_t handle)
{
	uint32_t ebx = 0, ecx = 0, enabled = 0, esi = 0, handle_2 = 0, part = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		esi = 0u;
		if ((int32_t)MEM32(ebx + 0x290u) > 0)
		{
			do
			{
				enabled = 0u;
				part = esi;
				handle = handle_2;
				ObjectSetNodeEnabled(handle, part, enabled);
				esi++;
			} while ((int32_t)esi < (int32_t)MEM32(ebx + 0x290u));
		}
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		esi = 0u;
		if ((int32_t)MEM32(ebx + 0x290u) > 0)
		{
			do
			{
				enabled = 0u;
				part = esi;
				handle = handle_2;
				ObjectSetNodeEnabled(handle, part, enabled);
				esi++;
			} while ((int32_t)esi < (int32_t)MEM32(ebx + 0x290u));
		}
		return;
	}
	ecx = vcClassByType(handle_2 >> 16);
	vcObjectCacheHandle = handle_2;
	ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = ebx;
	esi = 0u;
	if ((int32_t)MEM32(ebx + 0x290u) > 0)
	{
		do
		{
			enabled = 0u;
			part = esi;
			handle = handle_2;
			ObjectSetNodeEnabled(handle, part, enabled);
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(ebx + 0x290u));
	}
}

/* Finds a free slot for the object with MotionListFindFreeSlot and, when arg1 is greater than 1, sets
   the slot's 0xA0 flags and stores arg1-1 as its count at +0x34, otherwise clearing those flags. */
void MotionListAllocateSlot(uint32_t handle, uint32_t play_count)
{
	uint32_t ecx = 0, edx = 0, handle_2 = 0, motion_list_entry = 0;
	uint32_t saved_play_count = 0;

	saved_play_count = play_count;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle && handle_2 != 0u && (handle_2 & ~0xFFFFFFu) == 0u)
	{
		edx = vcClassByType(handle_2 >> 16);
		vcObjectCacheHandle = handle_2;
		vcObjectCacheData = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	}
	handle = handle_2;
	motion_list_entry = MotionListFindFreeSlot(handle);
	ecx = saved_play_count;
	if (ecx <= 1u)
	{
		MotionListEntry_flags(motion_list_entry) &= ~0xA0u;
		return;
	}
	MotionListEntry_flags(motion_list_entry) |= 0xA0u;
	MotionListEntry_loops(motion_list_entry) = ecx - 1u;
}

/* The copy callback of vcMultiSubObject: gives the new one the other's main object
   (MultiSubObjectAssign), its nodes and each element that differs (MultiSubObjectSetElement), clears its
   references, rebuilds its matrices and copies the scene object. Hands back the new record. */
uint32_t vcMultiSubObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t aim_node_count = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, group = 0, groups = 0, index = 0, main_object = 0, nodes = 0, object_handle = 0, vc_multi_sub_object = 0, vc_multi_sub_object_2 = 0;
	uint32_t stack = 0, stack_1FFFFC = 0, saved_handle = 0;

	saved_handle = handle;
	stack_1FFFFC = source;
	ebx = handle;
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == 0u || (ebx & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			ecx = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			eax = MEM32((ebx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			stack = eax;
		}
		esi = stack;
	}
	else
	{
		esi = vcObjectCacheData;
		stack = esi;
	}
	vc_multi_sub_object = stack_1FFFFC;
	MEM32(esi + 0xC4u) = vcMultiSubObject_hit_radius_BITS(vc_multi_sub_object);
	main_object = vcMultiSubObject_main_object(vc_multi_sub_object);
	handle = ebx;
	MultiSubObjectAssign(handle, main_object);
	nodes = vc_multi_sub_object + 0x294u;
	aim_node_count = vcMultiSubObject_aim_node_count(vc_multi_sub_object);
	handle = ebx;
	ObjectSetNodeArray(handle, aim_node_count, nodes);
	ecx = 0u;
	stack_1FFFFC = 0u;
	if (vcMultiSubObject_group_count(vc_multi_sub_object) > 0)
	{
		esi = 0u;
		do
		{
			groups = vcMultiSubObject_groups(vc_multi_sub_object);
			edi = 0u;
			if ((int32_t)MEM32(esi + groups + 8u) > 0)
			{
				ebx = 0u;
				do
				{
					eax = MEM32(esi + ebx + groups + 0x10u);
					if (MEM32(MEM32(stack + 0xCCu) + esi + ebx + 0x10u) != eax)
					{
						object_handle = eax;
						index = edi;
						group = ecx;
						handle = saved_handle;
						MultiSubObjectSetElement(handle, group, index, object_handle);
						ecx = stack_1FFFFC;
					}
					groups = vcMultiSubObject_groups(vc_multi_sub_object);
					ebx += 0x24u;
					edi++;
				} while ((int32_t)edi < (int32_t)MEM32(esi + groups + 8u));
				ebx = saved_handle;
			}
			esi += 0x138u;
			ecx++;
			stack_1FFFFC = ecx;
		} while ((int32_t)ecx < vcMultiSubObject_group_count(vc_multi_sub_object));
		esi = stack;
	}
	MEM32(esi + 0xE4u) = 0u;
	MEM32(esi + 0xE8u) = 0u;
	MEM32(esi + 0xECu) = 0u;
	MEM32(esi + 0xD8u) = 0u;
	MEM32(esi + 0xDCu) = 0u;
	handle = ebx;
	MEM32(esi + 0xE0u) = 0u;
	MultiSubObjectRebuildMatrices(handle);
	vc_multi_sub_object_2 = vc_multi_sub_object;
	handle = ebx;
	x86_call(vcSceneObjectCopy_entry, 0x00121B34u, 2, handle, vc_multi_sub_object_2);
	eax = esi;
	return eax;
}

/* The load callback of vcMultiSubObject (version 7 or later, else 0): reads a triple, a matrix and a
   word (and, before version 8, a box), loads its main object (vcObjectLoad, MultiSubObjectAssign),
   rebuilds its matrices and bounds (MultiSubObjectRebuildMatrices, MultiSubObjectUpdateBounds) and sets
   its transform. Hands back 1. */
uint32_t vcMultiSubObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t multi_sub_object)
{
	uint32_t box = 0, buffer = 0, count = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, model_handle = 0, position = 0, to = 0;
	uint32_t saved_eax = 0, stack_1FFFF4 = 0, saved_version = 0, saved_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	saved_handle = handle;
	saved_version = version;
	stack_1FFFF4 = multi_sub_object;
	ebx = saved_version;
	if (ebx < 7u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	esi = stack_1FFFF4;
	file_2 = file;
	count = 1u;
	ebp = esi + 0x24u;
	buffer = ebp;
	file_3 = file_2;
	FileReadTriples(file_3, buffer, count, &ignored, &ignored_2);
	buffer = esi;
	file_3 = file_2;
	FileReadMatrix(file_3, buffer);
	to = esi + 0xC0u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x00121B7Fu, 2, file_3, to);
	ignored_2 = g_edx;
	if (ebx < 8u)
	{
		box = g_esp;
		file_3 = file_2;
		FileReadBox(file_3, box);
	}
	file_3 = file_2;
	eax = x86_call(vcObjectLoad_entry, 0x00121B9Bu, 1, file_3);
	ebx = eax;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	edi = saved_handle;
	model_handle = ebx;
	handle = edi;
	MultiSubObjectAssign(handle, model_handle);
	handle = ebx;
	x86_call(vcObjectRelease_entry, 0x00121BBDu, 1, handle);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	handle = edi;
	MultiSubObjectRebuildMatrices(handle);
	handle = edi;
	MultiSubObjectUpdateBounds(handle);
	eax = esi + 0x60u;
	saved_eax = eax;
	stack_1FFFF4 = eax;
	ebx = saved_eax;
	eax = stack_1FFFF4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FE00000u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FE00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FE00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = esi + 0x6Cu;
	saved_eax = eax;
	stack_1FFFF4 = eax;
	ebx = saved_eax;
	eax = stack_1FFFF4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FE00000u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FE00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FE00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	eax = esi + 0x78u;
	saved_eax = eax;
	stack_1FFFF4 = eax;
	ebx = saved_eax;
	eax = stack_1FFFF4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FA00000u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FA00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FA00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	eax = esi + 0x84u;
	saved_eax = eax;
	stack_1FFFF4 = eax;
	ebx = saved_eax;
	eax = stack_1FFFF4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3FA00000u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3FA00000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3FA00000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	position = ebp;
	matrix = esi;
	handle = edi;
	SceneObjectSetTransform(handle, matrix, position);
	eax = 1u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Registers the vcMultiSubObject class (class 0xC, version 8) with its callbacks and the scene functions
   of its type (collision traces of sub-objects, the transform of a node). */
void vcMultiSubObject_Register(void)
{
	uint8_t ecx_2 = 0;
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, functions = 0, type = 0;

	edx = MEM32(VcMultiSubObjectText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp + 0x28u, 0u, 0x17u);
	eax = MEM32(VcMultiSubObjectText_VA);
	ecx = MEM32(VcMultiSubObjectText_VA + 0x4u);
	MEM32(g_esp + 0x34u) = edx;
	MEM32(g_esp + 0x2Cu) = eax;
	eax = MEM32(VcMultiSubObjectText_VA + 0xCu);
	MEM32(g_esp + 0x30u) = ecx;
	ecx_2 = MEM8(VcMultiSubObjectText_VA + 0x10u);
	edx = g_esp + 0x28u;
	capacity = 0x100u;
	desc = edx;
	MEM32(g_esp + 0x58u) = 4u;
	MEM32(g_esp + 0x64u) = 0x11D390u;
	MEM32(g_esp + 0x7Cu) = 0x11D7B0u;
	MEM32(g_esp + 0x5Cu) = 0x11D250u;
	MEM32(g_esp + 0x74u) = 0x1219E0u;
	MEM32(g_esp + 0x60u) = 0x11D280u;
	MEM32(g_esp + 0x68u) = 0x121B40u;
	MEM32(g_esp + 0x6Cu) = 0x11D440u;
	MEM32(g_esp + 0x28u) = 0xCu;
	MEM32(g_esp + 0x38u) = eax;
	MEM8(g_esp + 0x3Cu) = ecx_2;
	MEM32(g_esp + 0x50u) = 8u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00121D79u, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp, 0u, 0xAu);
	functions = g_esp;
	type = 0xCu;
	MEM32(g_esp + 0x20u) = 0x127D80u;
	MEM32(g_esp + 8u) = 0x121280u;
	MEM32(g_esp + 0x10u) = 0x11D970u;
	MEM32(g_esp + 0x14u) = 0x11D8F0u;
	MEM32(g_esp + 0x18u) = 0x11D8F0u;
	MEM32(g_esp + 0x1Cu) = 0x11DBD0u;
	MEM32(g_esp + 0xCu) = 0x11DD90u;
	MEM32(g_esp + 0x24u) = 0x121270u;
	MEM32(g_esp + 4u) = 0x11DFA0u;
	x86_call(vcSceneObjectRegisterType_entry, 0x00121DDAu, 2, type, functions);
	g_esp = g_esp + 0x84u;
}

/* Finds the object named by arg0 with vcObjectGet(0xA), creates a 0xC object with vcObjectCreate, copies
   its name with vcObjectGetName/vcObjectSetName, assigns its sub-objects through MultiSubObjectAssign,
   releases the source and returns the new object via p_eax after MultiSubObjectRebuildMatrices and
   SceneObjectSetTransform. */
uint32_t vcMultiSubObjectCreateByName(uint32_t name)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, model_handle = 0, name_2 = 0, position = 0, type = 0;

	name_2 = name;
	type = 0xAu;
	eax = x86_call(vcObjectGet_entry, 0x00121DFDu, 2, type, name_2);
	edi = eax;
	if (edi == 0u)
		return eax;
	type = 0xCu;
	x86_call(vcObjectCreate_entry, 0x00121E10u, 1, type);
	eax = g_eax;
	ignored = g_edx;
	handle = edi;
	esi = eax;
	eax = x86_call(vcObjectGetName_entry, 0x00121E18u, 1, handle);
	name_2 = eax;
	handle = esi;
	x86_call(vcObjectSetName_entry, 0x00121E1Fu, 2, handle, name_2);
	model_handle = edi;
	handle = esi;
	MultiSubObjectAssign(handle, model_handle);
	handle = edi;
	x86_call(vcObjectRelease_entry, 0x00121E2Cu, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	if (esi != vcObjectCacheHandle)
	{
		if (esi == 0u || (esi & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			edx = vcClassByType(esi >> 16);
			vcObjectCacheHandle = esi;
			edi = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	handle = esi;
	MultiSubObjectRebuildMatrices(handle);
	handle = esi;
	MultiSubObjectUpdateBounds(handle);
	position = edi + 0x24u;
	matrix = edi;
	handle = esi;
	SceneObjectSetTransform(handle, matrix, position);
	eax = esi;
	return eax;
}

/* ORs arg2 with the result of vcObjectCollectChanged on the child object held at arg1+0xBC, accumulating
   a changed flag. */
uint32_t MultiSubObjectCollectChanged(uint32_t multi_sub_object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, main_object = 0, vc_collect_list = 0, vc_multi_sub_handle = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	main_object = vcMultiSubObject_main_object(multi_sub_object);
	vc_collect_list = list;
	vc_multi_sub_handle = main_object;
	eax = x86_call(vcObjectCollectChanged_entry, 0x00121FD5u, 2, vc_multi_sub_handle, vc_collect_list);
	eax |= saved_changed;
	return eax;
}

/* Frees the two pointers of the sub-object record at index arg1 (stride 0x138 at arg0+0xCC+0x130) with
   crt_free and clears them. */
uint32_t MultiSubObjectFreeEntry(uint32_t object, uint32_t index)
{
	uint32_t edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;

	edx = vcMultiSubObject_groups(object);
	esi = index * 0x138u + edx + 0x130u;
	ptr = MEM32(esi);
	g_edx = edx;
	x86_call(crt_free, 0x00140794u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = MEM32(esi + 4u);
	g_edx = edx;
	x86_call(crt_free, 0x0014079Du, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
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
	g_eax = vcMultiSubObjectRayHit(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	TransformTrackSamplerInit(g_eax, g_ecx, ARG32(0), &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = MeshUpdateSkinning(g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	MotionListUpdate(g_edi, ARG32(0), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void LinkedObjectUnload_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	LinkedObjectUnload(g_edi, ARG32(0), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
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
