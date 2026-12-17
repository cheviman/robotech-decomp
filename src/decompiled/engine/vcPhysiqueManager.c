/**
 *    Name:        engine/vcPhysiqueManager.c
 *    Description: the engine's vcPhysiqueManager class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcPhysiqueManager class create: a scene object of 0x4744 bytes (vcSceneObjectInit) with nothing in
   its slots. */
uint32_t vcPhysiqueManager_Create(uint32_t edx, uint32_t handle)
{
	uint32_t allocated = 0, result = 0, vc_physique_manager = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00139E4Du, 2, 1u, 0x4744u);
	allocated = g_eax;
	vc_physique_manager = allocated;
	vcSceneObjectInit(handle_2, vc_physique_manager, 0x16u);
	result = vc_physique_manager;
	return result;
}

/* The vcPhysiqueManager class destroy: lets go of its own object (+0xBC) and of the six objects of each
   of its four groups, then frees it. */
uint32_t vcPhysiqueManager_Destroy(uint32_t object)
{
	uint32_t freed = 0, motion_ptr = 0, swatch_handle = 0, swatch_ptr = 0, types_left = 0, vc_physique_manager = 0;
	uint32_t t1 = 0;

	vc_physique_manager = object;
	vcObjectRelease(vcPhysiqueManager_object(vc_physique_manager));
	swatch_ptr = vc_physique_manager + 0xF4u;
	motion_ptr = vc_physique_manager + 0x310u;
	types_left = 4u;
	do
	{
		vcObjectRelease(MEM32(motion_ptr - 0x250u));
		vcObjectRelease(MEM32(motion_ptr));
		vcObjectRelease(MEM32(swatch_ptr - 0x24u));
		vcObjectRelease(MaterialInstance_material(swatch_ptr));
		swatch_handle = MEM32(swatch_ptr + 0x24u);
		vcObjectRelease(swatch_handle);
		vcObjectRelease(MEM32(swatch_ptr + 0x48u));
		motion_ptr += 4u;
		swatch_ptr += 0x90u;
		t1 = types_left;
		types_left = t1 - 1u;
	} while (t1 != 1u);
	g_edx = swatch_handle;
	x86_call(crt_free, 0x00139EECu, 1, vc_physique_manager);
	freed = g_eax;
	return freed;
}

/* The vcPhysiqueManager class collect: collects its own object and the six of each of its four groups,
   and hands back the changed bits with theirs. */
uint32_t vcPhysiqueManager_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, list_2 = 0, physique_manager_ptr = 0, result = 0, swatch_ptr = 0;
	uint32_t stack_1FFFFC = 0;
	uint32_t t1 = 0;

	physique_manager_ptr = object;
	list_2 = list;
	changed_2 = vcObjectCollectChanged(vcPhysiqueManager_object(physique_manager_ptr), list_2);
	changed_bits = changed | changed_2;
	swatch_ptr = physique_manager_ptr + 0xF4u;
	physique_manager_ptr += 0x310u;
	stack_1FFFFC = 4u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(physique_manager_ptr - 0x250u), list_2);
		changed_bits |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(physique_manager_ptr), list_2);
		changed_bits |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(swatch_ptr - 0x24u), list_2);
		changed_bits |= changed_2;
		changed_2 = vcObjectCollectChanged(MaterialInstance_material(swatch_ptr), list_2);
		changed_bits |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(swatch_ptr + 0x24u), list_2);
		changed_bits |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(swatch_ptr + 0x48u), list_2);
		changed_bits |= changed_2;
		physique_manager_ptr += 4u;
		swatch_ptr += 0x90u;
		t1 = stack_1FFFFC;
		stack_1FFFFC = t1 - 1u;
	} while (t1 != 1u);
	result = changed_bits;
	return result;
}

/* The vcPhysiqueManager size in bytes: 0x4744, always. */
uint32_t vcPhysiqueManager_GetSize(void)
{
	return 0x4744u;
}

/* Resolves the object handle and appends a new instance slot (vtable 0x145630, owner and 0x32 duration
   fields) with ArrayAppendSlot, first checking BoxClassifyAgainstPlanes when arg2 is 0. */
uint32_t vcPhysiqueManagerQueueDraw(uint32_t edx, uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t camera_2 = 0, draw_record = 0, vc_class = 0, vc_physique_manager = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager = 0u;
		else
		{
			vc_class = vcClassByType(vc_physique_manager_handle >> 16);
			edx = (vc_physique_manager_handle & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32(edx + vcClass_instances(vc_class));
			vcObjectCacheData = vc_physique_manager;
		}
	}
	else
		vc_physique_manager = vcObjectCacheData;
	camera_2 = camera;
	if (skip_cull == 0u)
	{
		edx = camera_2 + 0x90u;
		BoxClassifyAgainstPlanes(edx, vc_physique_manager + 0x60u, &draw_record, &edx);
		if (draw_record != 0u)
		{
			draw_record = ArrayAppendSlot(edx, camera_2, 0u);
			DrawRecord_depth(draw_record) = 0.0f;
			DrawRecord_draw(draw_record) = MeshDrawSkinnedVisibleObjects_VA;
			DrawRecord_object(draw_record) = vc_physique_manager_handle;
			DrawRecord_part(draw_record) = 0u;
			DrawRecord_sort_order(draw_record) = 0x32;
			DrawRecord_sort_handle(draw_record) = MaterialInstance_material(vcPhysiqueManager_swatches(vc_physique_manager, 0));
		}
		return draw_record;
	}
	draw_record = ArrayAppendSlot(edx, camera_2, 0u);
	DrawRecord_depth(draw_record) = 0.0f;
	DrawRecord_draw(draw_record) = MeshDrawSkinnedVisibleObjects_VA;
	DrawRecord_object(draw_record) = vc_physique_manager_handle;
	DrawRecord_part(draw_record) = 0u;
	DrawRecord_sort_order(draw_record) = 0x32;
	DrawRecord_sort_handle(draw_record) = MaterialInstance_material(vcPhysiqueManager_swatches(vc_physique_manager, 0));
	return draw_record;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t name_first;
	uint32_t name_second;
	uint32_t name_third;
	uint32_t name_fourth;
	uint16_t name_end;
	uint8_t gap_16[18];
	uint32_t at_28;
	uint8_t gap_2C[4];
	uint32_t at_30[5];
	uint8_t gap_44[8];
	uint32_t at_4C;
	uint8_t gap_50[4];
	uint32_t at_54;
	uint8_t gap_58[12];
	uint32_t at_64;
	uint8_t gap_68[20];
	uint32_t at_7C;
} vcPhysiqueManager_Register_Locals;

/* Registers the vcPhysiqueManager class (type 0x30, room for 8) with its callbacks, and its object type
   for the scene. */
uint32_t vcPhysiqueManager_Register(void)
{
	vcPhysiqueManager_Register_Locals *local = NULL;
	uint16_t name_end = 0;
	uint32_t class_record = 0, frame = 0, name_first = 0, name_fourth = 0, name_second = 0, name_third = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcPhysiqueManager_Register_Locals *)XBOX_PTR(frame);
	name_third = MEM32(VcPhysiqueManagerText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_first = MEM32(VcPhysiqueManagerText_VA);
	name_second = MEM32(VcPhysiqueManagerText_VA + 0x4u);
	local->name_third = name_third;
	local->name_first = name_first;
	name_fourth = MEM32(VcPhysiqueManagerText_VA + 0xCu);
	local->name_second = name_second;
	name_end = MEM16(VcPhysiqueManagerText_VA + 0x10u);
	class_record = frame;
	local->at_30[0] = 4u;
	local->at_30[3] = vcPhysiqueManager_Collect_VA;
	local->at_54 = vcPhysiqueManager_GetSize_VA;
	local->at_30[1] = vcPhysiqueManager_Create_VA;
	local->at_4C = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcPhysiqueManager_Destroy_VA;
	local->at_30[4] = vcDefault_ReturnOne_VA;
	local->at_0 = 0x30u;
	local->name_fourth = name_fourth;
	local->name_end = name_end;
	local->at_28 = 1u;
	vcRegisterClass(class_record, 8u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_64 = vcPhysiqueManagerQueueDraw_VA;
	vcSceneObjectRegisterType(0x30u, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
	return class_record;
}

/* Calls vcObjectAddRef on arg1, vcObjectRelease on the object's existing 0xC0+arg2*4 slot, and stores
   arg1 there (a ref-counted indexed reference slot). */
void ObjectSetIndexedRef(uint32_t handle, uint32_t object_handle, uint32_t index)
{
	uint32_t index_2 = 0, object_handle_2 = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
			vc_physique_manager_2 = vc_physique_manager;
		}
	}
	else
		vc_physique_manager_2 = vcObjectCacheData;
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	index_2 = index;
	vcObjectRelease(vcPhysiqueManager_models(vc_physique_manager_2)[(int32_t)index_2]);
	vcPhysiqueManager_models(vc_physique_manager_2)[(int32_t)index_2] = object_handle_2;
}

/* Resolves the object handle, addrefs the given object with vcObjectAddRef, releases the previous object
   at element (arg3 + arg2*4) of the array at +0xD0 with vcObjectRelease, and stores the new object
   there. */
void ObjectRefArraySetElement(uint32_t handle, uint32_t object_handle, uint32_t model_index, uint32_t swatch_index)
{
	uint32_t element_offset = 0, physique_manager_ptr = 0, previous_object = 0, vc_material_handle = 0, vc_physique_manager = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			physique_manager_ptr = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
			physique_manager_ptr = vc_physique_manager;
		}
	}
	else
		physique_manager_ptr = vcObjectCacheData;
	vc_material_handle = object_handle;
	vcObjectAddRef(vc_material_handle);
	element_offset = (swatch_index + model_index * 4u) * 9u;
	previous_object = MaterialInstance_material(physique_manager_ptr + 0xD0u + element_offset * 4u);
	physique_manager_ptr = physique_manager_ptr + element_offset * 4u + 0xD0u;
	vcObjectRelease(previous_object);
	MEM32(physique_manager_ptr) = vc_material_handle;
}

/* Stores the CiviliansNodeMotions object for the given index into the Civilians object's node-motion
   array at offset 0x310, releasing the previous object. */
void CiviliansSetMotion(uint32_t handle, uint32_t motion_handle, uint32_t index)
{
	uint32_t index_2 = 0, vc_motion_files_handle = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
			vc_physique_manager_2 = vc_physique_manager;
		}
	}
	else
		vc_physique_manager_2 = vcObjectCacheData;
	vc_motion_files_handle = motion_handle;
	vcObjectAddRef(vc_motion_files_handle);
	index_2 = index;
	vcObjectRelease(vcPhysiqueManager_motions(vc_physique_manager_2)[(int32_t)index_2]);
	vcPhysiqueManager_motions(vc_physique_manager_2)[(int32_t)index_2] = vc_motion_files_handle;
}

/* Initializes the Civilians object's 128-node free list at offset 0x320 and clears the active list head
   at 0x2720. */
void CiviliansInitUnitPool(uint32_t handle)
{
	uint32_t edi = 0, next_unit = 0, unit = 0, units_left = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0, vc_physique_manager_handle = 0;
	uint32_t t1 = 0;

	vc_physique_manager_handle = handle;
	edi = 0u;
	if (vc_physique_manager_handle == vcObjectCacheHandle)
	{
		vc_physique_manager_2 = vcObjectCacheData;
		unit = vc_physique_manager_2 + 0x320u;
		vcPhysiqueManager_free_unit(vc_physique_manager_2) = unit;
		CosmeticUnit_previous(unit) = edi;
		units_left = 0x7Fu;
		do
		{
			t1 = units_left;
			units_left = t1 - 1u;
			next_unit = unit + 0x48u;
			CosmeticUnit_next(unit) = next_unit;
			MEM32(unit + 0x88u) = unit;
			CosmeticUnit_state_time(unit) = edi;
			unit = next_unit;
		} while (t1 != 1u);
		CosmeticUnit_next(unit) = edi;
		CosmeticUnit_state_time(unit) = edi;
		vcPhysiqueManager_first_unit(vc_physique_manager_2) = edi;
		return;
	}
	if (vc_physique_manager_handle == edi || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
	{
		vc_physique_manager_2 = 0u;
		unit = vc_physique_manager_2 + 0x320u;
		vcPhysiqueManager_free_unit(vc_physique_manager_2) = unit;
		CosmeticUnit_previous(unit) = edi;
		units_left = 0x7Fu;
		do
		{
			t1 = units_left;
			units_left = t1 - 1u;
			next_unit = unit + 0x48u;
			CosmeticUnit_next(unit) = next_unit;
			MEM32(unit + 0x88u) = unit;
			CosmeticUnit_state_time(unit) = edi;
			unit = next_unit;
		} while (t1 != 1u);
		CosmeticUnit_next(unit) = edi;
		CosmeticUnit_state_time(unit) = edi;
		vcPhysiqueManager_first_unit(vc_physique_manager_2) = edi;
		return;
	}
	vcObjectCacheHandle = vc_physique_manager_handle;
	vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
	vcObjectCacheData = vc_physique_manager;
	vc_physique_manager_2 = vc_physique_manager;
	unit = vc_physique_manager_2 + 0x320u;
	vcPhysiqueManager_free_unit(vc_physique_manager_2) = unit;
	CosmeticUnit_previous(unit) = edi;
	units_left = 0x7Fu;
	do
	{
		t1 = units_left;
		units_left = t1 - 1u;
		next_unit = unit + 0x48u;
		CosmeticUnit_next(unit) = next_unit;
		MEM32(unit + 0x88u) = unit;
		CosmeticUnit_state_time(unit) = edi;
		unit = next_unit;
	} while (t1 != 1u);
	CosmeticUnit_next(unit) = edi;
	CosmeticUnit_state_time(unit) = edi;
	vcPhysiqueManager_first_unit(vc_physique_manager_2) = edi;
}

typedef volatile struct
{
	uint32_t at_0[3];
} CiviliansUpdateBoundingBox_Locals;

/* Computes the bounding box of the Civilians object's active node list at 0x2720, expands it by 5.0, and
   calls SceneObjectInsertBoundsAndHitBounds with the object and bounds. */
uint32_t CiviliansUpdateBoundingBox(uint32_t handle)
{
	CiviliansUpdateBoundingBox_Locals *local = NULL;
	uint32_t bounds = 0, bounds_max = 0, bounds_min = 0, bounds_ptr = 0, cosmetic_unit = 0, frame = 0, ignored = 0, level_box = 0, margin = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0, vc_physique_manager_handle = 0;
	double min_y = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (CiviliansUpdateBoundingBox_Locals *)XBOX_PTR(frame);
	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
			vc_physique_manager_2 = vc_physique_manager;
		}
	}
	else
		vc_physique_manager_2 = vcObjectCacheData;
	local->at_0[0] = 0x40A00000u;
	local->at_0[1] = 0x40A00000u;
	local->at_0[2] = 0x40A00000u;
	bounds = vc_physique_manager_2 + 0x60u;
	LevelBox_min_x(bounds) = 3.4028235e+38f;
	LevelBox_min_y(bounds) = 3.4028235e+38f;
	LevelBox_min_z(bounds) = 3.4028235e+38f;
	LevelBox_max_x(bounds) = -3.4028235e+38f;
	LevelBox_max_y(bounds) = -3.4028235e+38f;
	LevelBox_max_z(bounds) = -3.4028235e+38f;
	cosmetic_unit = vcPhysiqueManager_first_unit(vc_physique_manager_2);
	if (cosmetic_unit != 0u)
	{
		do
		{
			if ((double)CosmeticUnit_position(cosmetic_unit)[0] < (double)LevelBox_min_x(bounds))
				LevelBox_min_x(bounds) = CosmeticUnit_position(cosmetic_unit)[0];
			if ((double)CosmeticUnit_position(cosmetic_unit)[1] < (double)LevelBox_min_y(bounds))
				LevelBox_min_y(bounds) = CosmeticUnit_position(cosmetic_unit)[1];
			if ((double)CosmeticUnit_position(cosmetic_unit)[2] < (double)LevelBox_min_z(bounds))
				LevelBox_min_z(bounds) = CosmeticUnit_position(cosmetic_unit)[2];
			if ((double)CosmeticUnit_position(cosmetic_unit)[0] > (double)LevelBox_max_x(bounds))
				LevelBox_max_x(bounds) = CosmeticUnit_position(cosmetic_unit)[0];
			if ((double)CosmeticUnit_position(cosmetic_unit)[1] > (double)LevelBox_max_y(bounds))
				LevelBox_max_y(bounds) = CosmeticUnit_position(cosmetic_unit)[1];
			if ((double)CosmeticUnit_position(cosmetic_unit)[2] > (double)LevelBox_max_z(bounds))
				LevelBox_max_z(bounds) = CosmeticUnit_position(cosmetic_unit)[2];
			cosmetic_unit = CosmeticUnit_next(cosmetic_unit);
		} while (cosmetic_unit != 0u);
	}
	bounds_max = vc_physique_manager_2 + 0x6Cu;
	bounds_ptr = bounds_max;
	margin = frame;
	y = x87_round((double)Vector3_y(bounds_ptr) + (double)Vector3_y(margin));
	t1 = x87_round((double)Vector3_z(bounds_ptr) + (double)Vector3_z(margin));
	Vector3_x(bounds_max) = (float)x87_round((double)Vector3_x(bounds_ptr) + (double)Vector3_x(margin));
	Vector3_y(bounds_max) = (float)y;
	Vector3_z(bounds_max) = (float)t1;
	level_box = bounds;
	margin = frame;
	bounds_min = bounds;
	min_y = x87_round((double)LevelBox_min_y(level_box) - (double)Vector3_y(margin));
	t2 = x87_round((double)LevelBox_min_z(level_box) - (double)Vector3_z(margin));
	LevelBox_min_x(bounds_min) = (float)x87_round((double)LevelBox_min_x(level_box) - (double)Vector3_x(margin));
	LevelBox_min_y(bounds_min) = (float)min_y;
	LevelBox_min_z(bounds_min) = (float)t2;
	SceneObjectInsertBoundsAndHitBounds(vc_physique_manager_2, vc_physique_manager_2, vc_physique_manager_2 + 0x24u, &bounds_min, &ignored);
	g_esp = g_esp + 0xCu;
	return bounds_min;
}

/* Pops a node from the Civilians object's free list at 0x2724 and inserts it at the head of the active
   list at 0x2720, returning the node. */
uint32_t CiviliansAllocUnit(uint32_t handle)
{
	uint32_t first_unit = 0, free_unit = 0, next = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
			vc_physique_manager_2 = vc_physique_manager;
		}
	}
	else
		vc_physique_manager_2 = vcObjectCacheData;
	free_unit = vcPhysiqueManager_free_unit(vc_physique_manager_2);
	if (free_unit == 0u)
		return free_unit;
	next = CosmeticUnit_next(free_unit);
	vcPhysiqueManager_free_unit(vc_physique_manager_2) = next;
	if (next != 0u)
		CosmeticUnit_previous(next) = 0u;
	CosmeticUnit_previous(free_unit) = 0u;
	first_unit = vcPhysiqueManager_first_unit(vc_physique_manager_2);
	CosmeticUnit_next(free_unit) = first_unit;
	if (first_unit != 0u)
		CosmeticUnit_previous(first_unit) = free_unit;
	vcPhysiqueManager_first_unit(vc_physique_manager_2) = free_unit;
	return free_unit;
}

/* Clears the given node's fields, unlinks it from the Civilians object's active list at 0x2720, and
   pushes it onto the free list at 0x2724. */
uint32_t CiviliansFreeUnit(uint32_t handle, uint32_t node)
{
	uint32_t cosmetic_unit = 0, ebx = 0, free_unit = 0, next = 0, previous = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	ebx = 0u;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == ebx || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
			vc_physique_manager_2 = vc_physique_manager;
		}
	}
	else
		vc_physique_manager_2 = vcObjectCacheData;
	cosmetic_unit = node;
	if (cosmetic_unit == ebx || vc_physique_manager_2 == ebx)
		return vc_physique_manager_2;
	CosmeticUnit_model_index(cosmetic_unit) = ebx;
	CosmeticUnit_state(cosmetic_unit) = ebx;
	CosmeticUnit_swatch_index(cosmetic_unit) = ebx;
	CosmeticUnit_state_time(cosmetic_unit) = ebx;
	CosmeticUnit_lane_speed(cosmetic_unit) = ebx;
	if (vcPhysiqueManager_first_unit(vc_physique_manager_2) == cosmetic_unit)
		vcPhysiqueManager_first_unit(vc_physique_manager_2) = CosmeticUnit_next(cosmetic_unit);
	previous = CosmeticUnit_previous(cosmetic_unit);
	if (previous != ebx)
		CosmeticUnit_next(previous) = CosmeticUnit_next(cosmetic_unit);
	next = CosmeticUnit_next(cosmetic_unit);
	if (next != ebx)
		CosmeticUnit_previous(next) = CosmeticUnit_previous(cosmetic_unit);
	free_unit = vcPhysiqueManager_free_unit(vc_physique_manager_2);
	if (free_unit != ebx)
	{
		CosmeticUnit_previous(free_unit) = cosmetic_unit;
		CosmeticUnit_next(cosmetic_unit) = vcPhysiqueManager_free_unit(vc_physique_manager_2);
		vcPhysiqueManager_free_unit(vc_physique_manager_2) = cosmetic_unit;
		CosmeticUnit_previous(cosmetic_unit) = ebx;
		return vc_physique_manager_2;
	}
	vcPhysiqueManager_free_unit(vc_physique_manager_2) = cosmetic_unit;
	CosmeticUnit_next(cosmetic_unit) = ebx;
	CosmeticUnit_previous(cosmetic_unit) = ebx;
	return vc_physique_manager_2;
}

/* Resolves the object handle arg0 and returns the value of its 0x2720 field, probably the cosmetic unit
   count read by SceneObjectUpdateCosmeticUnits. */
void vcPhysiqueManagerGetFirstUnit(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t vc_physique_manager = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle == vcObjectCacheHandle)
	{
		*p_eax = vcPhysiqueManager_first_unit(vcObjectCacheData);
		return;
	}
	if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
	{
		*p_eax = MEM32(0x2720u);
		return;
	}
	vcObjectCacheHandle = vc_physique_manager_handle;
	*p_ecx = vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16));
	vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + *p_ecx);
	vcObjectCacheData = vc_physique_manager;
	*p_eax = vcPhysiqueManager_first_unit(vc_physique_manager);
}

/* Resolves arg0 against vcObjectCacheHandle/vcObjectCacheData through vcClassByType and stores arg1 and
   arg2 at +0x473C and +0x4740 of the resolved object. */
void CiviliansSetFadeDistances(uint32_t handle, uint32_t near_distance, uint32_t far_distance)
{
	uint32_t vc_physique_manager = 0, vc_physique_manager_handle = 0;

	vc_physique_manager_handle = handle;
	if (vc_physique_manager_handle != vcObjectCacheHandle)
	{
		if (vc_physique_manager_handle == 0u || (vc_physique_manager_handle & ~0xFFFFFFu) != 0u)
			vc_physique_manager = 0u;
		else
		{
			vcObjectCacheHandle = vc_physique_manager_handle;
			vc_physique_manager = MEM32((vc_physique_manager_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_physique_manager_handle >> 16)));
			vcObjectCacheData = vc_physique_manager;
		}
	}
	else
		vc_physique_manager = vcObjectCacheData;
	vcPhysiqueManager_fade_near_BITS(vc_physique_manager) = near_distance;
	vcPhysiqueManager_fade_far_BITS(vc_physique_manager) = far_distance;
}

void vcPhysiqueManager_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPhysiqueManager_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPhysiqueManager_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPhysiqueManager_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPhysiqueManager_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPhysiqueManager_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPhysiqueManager_GetSize_entry(void)
{
	g_eax = vcPhysiqueManager_GetSize();
	g_esp += 4u;
}

void vcPhysiqueManagerQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPhysiqueManagerQueueDraw(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPhysiqueManager_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcPhysiqueManager_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSetIndexedRef_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSetIndexedRef(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectRefArraySetElement_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectRefArraySetElement(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansSetMotion_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CiviliansSetMotion(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansInitUnitPool_entry(void)
{
	CiviliansInitUnitPool(ARG32(0));
	g_esp += 4u;
}

void CiviliansUpdateBoundingBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CiviliansUpdateBoundingBox(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansAllocUnit_entry(void)
{
	g_eax = CiviliansAllocUnit(ARG32(0));
	g_esp += 4u;
}

void CiviliansFreeUnit_entry(void)
{
	g_ecx = CiviliansFreeUnit(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcPhysiqueManagerGetFirstUnit_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcPhysiqueManagerGetFirstUnit(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void CiviliansSetFadeDistances_entry(void)
{
	CiviliansSetFadeDistances(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}
