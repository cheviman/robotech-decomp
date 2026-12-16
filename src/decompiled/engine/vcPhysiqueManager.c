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
	uint32_t eax = 0, esi = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00139E4Du, 2, 1u, 0x4744u);
	eax = g_eax;
	esi = eax;
	vcSceneObjectInit(handle_2, esi, 0x16u);
	return esi;
}

/* The vcPhysiqueManager class destroy: lets go of its own object (+0xBC) and of the six objects of each
   of its four groups, then frees it. */
uint32_t vcPhysiqueManager_Destroy(uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, vc_physique_manager = 0;
	uint32_t t1 = 0;

	vc_physique_manager = object;
	vcObjectRelease(vcPhysiqueManager_object(vc_physique_manager));
	esi = vc_physique_manager + 0xF4u;
	edi = vc_physique_manager + 0x310u;
	ebx = 4u;
	do
	{
		vcObjectRelease(MEM32(edi - 0x250u));
		vcObjectRelease(MEM32(edi));
		vcObjectRelease(MEM32(esi - 0x24u));
		vcObjectRelease(MEM32(esi));
		edx = MEM32(esi + 0x24u);
		vcObjectRelease(edx);
		vcObjectRelease(MEM32(esi + 0x48u));
		edi += 4u;
		esi += 0x90u;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	g_edx = edx;
	x86_call(crt_free, 0x00139EECu, 1, vc_physique_manager);
	eax = g_eax;
	return eax;
}

/* The vcPhysiqueManager class collect: collects its own object and the six of each of its four groups,
   and hands back the changed bits with theirs. */
uint32_t vcPhysiqueManager_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebp = 0, ebx = 0, esi = 0, list_2 = 0;
	uint32_t stack_1FFFFC = 0;
	uint32_t t1 = 0;

	ebp = object;
	list_2 = list;
	changed_2 = vcObjectCollectChanged(MEM32(ebp + 0xBCu), list_2);
	esi = changed | changed_2;
	ebx = ebp + 0xF4u;
	ebp += 0x310u;
	stack_1FFFFC = 4u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(ebp - 0x250u), list_2);
		esi |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(ebp), list_2);
		esi |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(ebx - 0x24u), list_2);
		esi |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(ebx), list_2);
		esi |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(ebx + 0x24u), list_2);
		esi |= changed_2;
		changed_2 = vcObjectCollectChanged(MEM32(ebx + 0x48u), list_2);
		esi |= changed_2;
		ebp += 4u;
		ebx += 0x90u;
		t1 = stack_1FFFFC;
		stack_1FFFFC = t1 - 1u;
	} while (t1 != 1u);
	return esi;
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
	uint32_t camera_2 = 0, draw_record = 0, edi = 0, handle_2 = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			edx = (handle_2 & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = handle_2;
			edi = MEM32(edx + vcClass_instances(vc_class));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	camera_2 = camera;
	if (skip_cull == 0u)
	{
		edx = camera_2 + 0x90u;
		BoxClassifyAgainstPlanes(edx, edi + 0x60u, &draw_record, &edx);
		if (draw_record != 0u)
		{
			draw_record = ArrayAppendSlot(edx, camera_2, 0u);
			DrawRecord_depth(draw_record) = 0.0f;
			DrawRecord_draw(draw_record) = MeshDrawSkinnedVisibleObjects_VA;
			DrawRecord_object(draw_record) = handle_2;
			DrawRecord_part(draw_record) = 0u;
			DrawRecord_sort_order(draw_record) = 0x32;
			DrawRecord_sort_handle(draw_record) = MEM32(edi + 0xD0u);
		}
		return draw_record;
	}
	draw_record = ArrayAppendSlot(edx, camera_2, 0u);
	DrawRecord_depth(draw_record) = 0.0f;
	DrawRecord_draw(draw_record) = MeshDrawSkinnedVisibleObjects_VA;
	DrawRecord_object(draw_record) = handle_2;
	DrawRecord_part(draw_record) = 0u;
	DrawRecord_sort_order(draw_record) = 0x32;
	DrawRecord_sort_handle(draw_record) = MEM32(edi + 0xD0u);
	return draw_record;
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint16_t at_14;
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
	uint16_t ecx_2 = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcPhysiqueManager_Register_Locals *)XBOX_PTR(frame);
	edx = MEM32(VcPhysiqueManagerText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcPhysiqueManagerText_VA);
	ecx = MEM32(VcPhysiqueManagerText_VA + 0x4u);
	local->at_0[3] = edx;
	local->at_0[1] = eax;
	eax = MEM32(VcPhysiqueManagerText_VA + 0xCu);
	local->at_0[2] = ecx;
	ecx_2 = MEM16(VcPhysiqueManagerText_VA + 0x10u);
	edx = frame;
	local->at_30[0] = 4u;
	local->at_30[3] = vcPhysiqueManager_Collect_VA;
	local->at_54 = vcPhysiqueManager_GetSize_VA;
	local->at_30[1] = vcPhysiqueManager_Create_VA;
	local->at_4C = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcPhysiqueManager_Destroy_VA;
	local->at_30[4] = vcDefault_ReturnOne_VA;
	local->at_0[0] = 0x30u;
	local->at_0[4] = eax;
	local->at_14 = ecx_2;
	local->at_28 = 1u;
	vcRegisterClass(edx, 8u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_64 = vcPhysiqueManagerQueueDraw_VA;
	vcSceneObjectRegisterType(0x30u, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* Calls vcObjectAddRef on arg1, vcObjectRelease on the object's existing 0xC0+arg2*4 slot, and stores
   arg1 there (a ref-counted indexed reference slot). */
void ObjectSetIndexedRef(uint32_t handle, uint32_t object_handle, uint32_t index)
{
	uint32_t esi = 0, handle_2 = 0, index_2 = 0, object_handle_2 = 0, vc_object_cache_data = 0;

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
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	index_2 = index;
	vcObjectRelease(MEM32(esi + index_2 * 4u + 0xC0u));
	MEM32(esi + index_2 * 4u + 0xC0u) = object_handle_2;
}

/* Resolves the object handle, addrefs the given object with vcObjectAddRef, releases the previous object
   at element (arg3 + arg2*4) of the array at +0xD0 with vcObjectRelease, and stores the new object
   there. */
void ObjectRefArraySetElement(uint32_t handle, uint32_t object_handle, uint32_t model_index, uint32_t swatch_index)
{
	uint32_t ecx = 0, edx = 0, esi = 0, handle_2 = 0, object_handle_2 = 0, vc_object_cache_data = 0;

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
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	ecx = (swatch_index + model_index * 4u) * 9u;
	edx = MEM32(esi + ecx * 4u + 0xD0u);
	esi = esi + ecx * 4u + 0xD0u;
	vcObjectRelease(edx);
	MEM32(esi) = object_handle_2;
}

/* Stores the CiviliansNodeMotions object for the given index into the Civilians object's node-motion
   array at offset 0x310, releasing the previous object. */
void CiviliansSetMotion(uint32_t handle, uint32_t motion_handle, uint32_t index)
{
	uint32_t esi = 0, handle_2 = 0, index_2 = 0, motion_handle_2 = 0, vc_object_cache_data = 0;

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
	motion_handle_2 = motion_handle;
	vcObjectAddRef(motion_handle_2);
	index_2 = index;
	vcObjectRelease(MEM32(esi + index_2 * 4u + 0x310u));
	MEM32(esi + index_2 * 4u + 0x310u) = motion_handle_2;
}

/* Initializes the Civilians object's 128-node free list at offset 0x320 and clears the active list head
   at 0x2720. */
void CiviliansInitUnitPool(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	edi = 0u;
	if (handle_2 == vcObjectCacheHandle)
	{
		edx = vcObjectCacheData;
		eax = edx + 0x320u;
		MEM32(edx + 0x2724u) = eax;
		MEM32(eax + 0x40u) = edi;
		esi = 0x7Fu;
		do
		{
			t1 = esi;
			esi = t1 - 1u;
			ecx = eax + 0x48u;
			MEM32(eax + 0x44u) = ecx;
			MEM32(eax + 0x88u) = eax;
			MEM32(eax + 0x30u) = edi;
			eax = ecx;
		} while (t1 != 1u);
		MEM32(eax + 0x44u) = edi;
		MEM32(eax + 0x30u) = edi;
		MEM32(edx + 0x2720u) = edi;
		return;
	}
	if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		edx = 0u;
		eax = edx + 0x320u;
		MEM32(edx + 0x2724u) = eax;
		MEM32(eax + 0x40u) = edi;
		esi = 0x7Fu;
		do
		{
			t1 = esi;
			esi = t1 - 1u;
			ecx = eax + 0x48u;
			MEM32(eax + 0x44u) = ecx;
			MEM32(eax + 0x88u) = eax;
			MEM32(eax + 0x30u) = edi;
			eax = ecx;
		} while (t1 != 1u);
		MEM32(eax + 0x44u) = edi;
		MEM32(eax + 0x30u) = edi;
		MEM32(edx + 0x2720u) = edi;
		return;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	edx = vc_object_cache_data;
	eax = edx + 0x320u;
	MEM32(edx + 0x2724u) = eax;
	MEM32(eax + 0x40u) = edi;
	esi = 0x7Fu;
	do
	{
		t1 = esi;
		esi = t1 - 1u;
		ecx = eax + 0x48u;
		MEM32(eax + 0x44u) = ecx;
		MEM32(eax + 0x88u) = eax;
		MEM32(eax + 0x30u) = edi;
		eax = ecx;
	} while (t1 != 1u);
	MEM32(eax + 0x44u) = edi;
	MEM32(eax + 0x30u) = edi;
	MEM32(edx + 0x2720u) = edi;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, vc_object_cache_data = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (CiviliansUpdateBoundingBox_Locals *)XBOX_PTR(frame);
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
	local->at_0[0] = 0x40A00000u;
	local->at_0[1] = 0x40A00000u;
	local->at_0[2] = 0x40A00000u;
	edx = esi + 0x60u;
	MEM32(edx) = 0x7F7FFFFFu;
	MEM32(edx + 4u) = 0x7F7FFFFFu;
	MEM32(edx + 8u) = 0x7F7FFFFFu;
	MEM32(edx + 0xCu) = 0xFF7FFFFFu;
	MEM32(edx + 0x10u) = 0xFF7FFFFFu;
	MEM32(edx + 0x14u) = 0xFF7FFFFFu;
	ecx = MEM32(esi + 0x2720u);
	if (ecx != 0u)
	{
		do
		{
			if (FLOAT_AT(ecx + 0x24u) < FLOAT_AT(edx))
				MEM32(edx) = MEM32(ecx + 0x24u);
			if (FLOAT_AT(ecx + 0x28u) < FLOAT_AT(edx + 4u))
				MEM32(edx + 4u) = MEM32(ecx + 0x28u);
			if (FLOAT_AT(ecx + 0x2Cu) < FLOAT_AT(edx + 8u))
				MEM32(edx + 8u) = MEM32(ecx + 0x2Cu);
			if (FLOAT_AT(ecx + 0x24u) > FLOAT_AT(edx + 0xCu))
				MEM32(edx + 0xCu) = MEM32(ecx + 0x24u);
			if (FLOAT_AT(ecx + 0x28u) > FLOAT_AT(edx + 0x10u))
				MEM32(edx + 0x10u) = MEM32(ecx + 0x28u);
			if (FLOAT_AT(ecx + 0x2Cu) > FLOAT_AT(edx + 0x14u))
				MEM32(edx + 0x14u) = MEM32(ecx + 0x2Cu);
			ecx = MEM32(ecx + 0x44u);
		} while (ecx != 0u);
	}
	eax = esi + 0x6Cu;
	ebx = eax;
	ecx = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = edx;
	ecx = frame;
	eax = edx;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax, &ignored);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Pops a node from the Civilians object's free list at 0x2724 and inserts it at the head of the active
   list at 0x2720, returning the node. */
uint32_t CiviliansAllocUnit(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0, vc_object_cache_data = 0;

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
	eax = MEM32(ecx + 0x2724u);
	if (eax == 0u)
		return eax;
	edx = MEM32(eax + 0x44u);
	MEM32(ecx + 0x2724u) = edx;
	if (edx != 0u)
		MEM32(edx + 0x40u) = 0u;
	MEM32(eax + 0x40u) = 0u;
	edx = MEM32(ecx + 0x2720u);
	MEM32(eax + 0x44u) = edx;
	if (edx != 0u)
		MEM32(edx + 0x40u) = eax;
	MEM32(ecx + 0x2720u) = eax;
	return eax;
}

/* Clears the given node's fields, unlinks it from the Civilians object's active list at 0x2720, and
   pushes it onto the free list at 0x2724. */
uint32_t CiviliansFreeUnit(uint32_t handle, uint32_t node)
{
	uint32_t cosmetic_unit = 0, ebx = 0, ecx = 0, edx = 0, handle_2 = 0, next = 0, previous = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	ebx = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ebx || (handle_2 & ~0xFFFFFFu) != 0u)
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
	cosmetic_unit = node;
	if (cosmetic_unit == ebx || ecx == ebx)
		return ecx;
	CosmeticUnit_model_index(cosmetic_unit) = ebx;
	CosmeticUnit_state(cosmetic_unit) = ebx;
	CosmeticUnit_swatch_index(cosmetic_unit) = ebx;
	CosmeticUnit_state_time(cosmetic_unit) = ebx;
	CosmeticUnit_lane_speed(cosmetic_unit) = ebx;
	if (MEM32(ecx + 0x2720u) == cosmetic_unit)
		MEM32(ecx + 0x2720u) = CosmeticUnit_next(cosmetic_unit);
	previous = CosmeticUnit_previous(cosmetic_unit);
	if (previous != ebx)
		CosmeticUnit_next(previous) = CosmeticUnit_next(cosmetic_unit);
	next = CosmeticUnit_next(cosmetic_unit);
	if (next != ebx)
		CosmeticUnit_previous(next) = CosmeticUnit_previous(cosmetic_unit);
	edx = MEM32(ecx + 0x2724u);
	if (edx != ebx)
	{
		MEM32(edx + 0x40u) = cosmetic_unit;
		CosmeticUnit_next(cosmetic_unit) = MEM32(ecx + 0x2724u);
		MEM32(ecx + 0x2724u) = cosmetic_unit;
		CosmeticUnit_previous(cosmetic_unit) = ebx;
		return ecx;
	}
	MEM32(ecx + 0x2724u) = cosmetic_unit;
	CosmeticUnit_next(cosmetic_unit) = ebx;
	CosmeticUnit_previous(cosmetic_unit) = ebx;
	return ecx;
}

/* Resolves the object handle arg0 and returns the value of its 0x2720 field, probably the cosmetic unit
   count read by SceneObjectUpdateCosmeticUnits. */
void vcPhysiqueManagerGetFirstUnit(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		*p_eax = MEM32(vcObjectCacheData + 0x2720u);
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		*p_eax = MEM32(0x2720u);
		return;
	}
	vcObjectCacheHandle = handle_2;
	*p_ecx = vcClass_instances(vcClassByType(handle_2 >> 16));
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + *p_ecx);
	vcObjectCacheData = vc_object_cache_data;
	*p_eax = MEM32(vc_object_cache_data + 0x2720u);
}

/* Resolves arg0 against vcObjectCacheHandle/vcObjectCacheData through vcClassByType and stores arg1 and
   arg2 at +0x473C and +0x4740 of the resolved object. */
void CiviliansSetFadeDistances(uint32_t handle, uint32_t near_distance, uint32_t far_distance)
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
	MEM32(eax + 0x473Cu) = near_distance;
	MEM32(eax + 0x4740u) = far_distance;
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
