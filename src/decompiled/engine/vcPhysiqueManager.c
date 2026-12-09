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
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x4744u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00139E4Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x16u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x00139E5Cu, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The vcPhysiqueManager class destroy: lets go of its own object (+0xBC) and of the six objects of each
   of its four groups, then frees it. */
uint32_t vcPhysiqueManager_Destroy(uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, vc_physique_manager = 0, vc_physique_manager_2 = 0;
	uint32_t t1 = 0;

	vc_physique_manager = object;
	object_2 = vcPhysiqueManager_object(vc_physique_manager);
	x86_call(vcObjectRelease_entry, 0x00139E84u, 1, object_2);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	esi = vc_physique_manager + 0xF4u;
	edi = vc_physique_manager + 0x310u;
	ebx = 4u;
	do
	{
		handle = MEM32(edi - 0x250u);
		x86_call(vcObjectRelease_entry, 0x00139EACu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = MEM32(edi);
		x86_call(vcObjectRelease_entry, 0x00139EB4u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = MEM32(esi - 0x24u);
		x86_call(vcObjectRelease_entry, 0x00139EBDu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = MEM32(esi);
		x86_call(vcObjectRelease_entry, 0x00139EC5u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edx = MEM32(esi + 0x24u);
		handle = edx;
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x00139ECEu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		handle = MEM32(esi + 0x48u);
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x00139ED7u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		edi += 4u;
		esi += 0x90u;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	vc_physique_manager_2 = vc_physique_manager;
	g_edx = edx;
	x86_call(crt_free, 0x00139EECu, 1, vc_physique_manager_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcPhysiqueManager class collect: collects its own object and the six of each of its four groups,
   and hands back the changed bits with theirs. */
uint32_t vcPhysiqueManager_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, handle = 0, list_2 = 0, list_3 = 0;
	uint32_t saved_changed = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0;

	stack_1FFFFC = object;
	saved_changed = changed;
	ebp = stack_1FFFFC;
	list_2 = list;
	list_3 = list_2;
	handle = MEM32(ebp + 0xBCu);
	eax = x86_call(vcObjectCollectChanged_entry, 0x00139F19u, 2, handle, list_3);
	esi = saved_changed | eax;
	ebx = ebp + 0xF4u;
	ebp += 0x310u;
	stack_1FFFFC = 4u;
	do
	{
		list_3 = list_2;
		handle = MEM32(ebp - 0x250u);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00139F43u, 2, handle, list_3);
		list_3 = list_2;
		handle = MEM32(ebp);
		esi |= eax;
		eax = x86_call(vcObjectCollectChanged_entry, 0x00139F4Fu, 2, handle, list_3);
		esi |= eax;
		list_3 = list_2;
		handle = MEM32(ebx - 0x24u);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00139F5Bu, 2, handle, list_3);
		list_3 = list_2;
		handle = MEM32(ebx);
		esi |= eax;
		eax = x86_call(vcObjectCollectChanged_entry, 0x00139F66u, 2, handle, list_3);
		list_3 = list_2;
		handle = MEM32(ebx + 0x24u);
		esi |= eax;
		eax = x86_call(vcObjectCollectChanged_entry, 0x00139F72u, 2, handle, list_3);
		esi |= eax;
		list_3 = list_2;
		handle = MEM32(ebx + 0x48u);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00139F7Eu, 2, handle, list_3);
		esi |= eax;
		ebp += 4u;
		ebx += 0x90u;
		t1 = stack_1FFFFC;
		stack_1FFFFC = t1 - 1u;
	} while (t1 != 1u);
	eax = esi;
	return eax;
}

/* The vcPhysiqueManager size in bytes: 0x4744, always. */
uint32_t vcPhysiqueManager_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x4744u;
	return eax;
}

/* Resolves the object handle and appends a new instance slot (vtable 0x145630, owner and 0x32 duration
   fields) with ArrayAppendSlot, first checking BoxClassifyAgainstPlanes when arg2 is 0. */
uint32_t vcPhysiqueManagerQueueDraw(uint32_t edx, uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t box = 0, camera_2 = 0, camera_3 = 0, draw_record = 0, ecx = 0, edi = 0, handle_2 = 0, list_index = 0, planes = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			edx = (handle_2 & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = handle_2;
			edi = MEM32(edx + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	camera_2 = camera;
	if (skip_cull == 0u)
	{
		box = edi + 0x60u;
		edx = camera_2 + 0x90u;
		planes = edx;
		BoxClassifyAgainstPlanes(planes, box, &draw_record, &edx);
		if (draw_record != 0u)
		{
			list_index = 0u;
			camera_3 = camera_2;
			draw_record = ArrayAppendSlot(edx, camera_3, list_index);
			DrawRecord_depth_BITS(draw_record) = 0u;
			DrawRecord_draw(draw_record) = 0x145630u;
			DrawRecord_object(draw_record) = handle_2;
			MEM32(draw_record + 0x48u) = 0u;
			DrawRecord_sort_order(draw_record) = 0x32;
			DrawRecord_sort_handle(draw_record) = MEM32(edi + 0xD0u);
		}
		return draw_record;
	}
	list_index = 0u;
	camera_3 = camera_2;
	draw_record = ArrayAppendSlot(edx, camera_3, list_index);
	DrawRecord_depth_BITS(draw_record) = 0u;
	DrawRecord_draw(draw_record) = 0x145630u;
	DrawRecord_object(draw_record) = handle_2;
	MEM32(draw_record + 0x48u) = 0u;
	DrawRecord_sort_order(draw_record) = 0x32;
	DrawRecord_sort_handle(draw_record) = MEM32(edi + 0xD0u);
	return draw_record;
}

/* Registers the vcPhysiqueManager class (type 0x30, room for 8) with its callbacks, and its object type
   for the scene. */
uint32_t vcPhysiqueManager_Register(void)
{
	uint16_t ecx_2 = 0;
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, functions = 0, type = 0;

	edx = MEM32(VcPhysiqueManagerText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(VcPhysiqueManagerText_VA);
	ecx = MEM32(VcPhysiqueManagerText_VA + 0x4u);
	MEM32(g_esp + 0xCu) = edx;
	MEM32(g_esp + 4u) = eax;
	eax = MEM32(VcPhysiqueManagerText_VA + 0xCu);
	MEM32(g_esp + 8u) = ecx;
	ecx_2 = MEM16(VcPhysiqueManagerText_VA + 0x10u);
	edx = g_esp;
	capacity = 8u;
	desc = edx;
	MEM32(g_esp + 0x30u) = 4u;
	MEM32(g_esp + 0x3Cu) = 0x139F00u;
	MEM32(g_esp + 0x54u) = 0x139FA0u;
	MEM32(g_esp + 0x34u) = 0x139E40u;
	MEM32(g_esp + 0x4Cu) = 0x147480u;
	MEM32(g_esp + 0x38u) = 0x139E70u;
	MEM32(g_esp + 0x40u) = 0x147490u;
	MEM32(g_esp) = 0x30u;
	MEM32(g_esp + 0x10u) = eax;
	MEM16(g_esp + 0x14u) = ecx_2;
	MEM32(g_esp + 0x28u) = 1u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0013A0FAu, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 0x30u;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x139FB0u;
	x86_call(vcSceneObjectRegisterType_entry, 0x0013A126u, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* Calls vcObjectAddRef on arg1, vcObjectRelease on the object's existing 0xC0+arg2*4 slot, and stores
   arg1 there (a ref-counted indexed reference slot). */
void ObjectSetIndexedRef(uint32_t handle, uint32_t object_handle, uint32_t index)
{
	uint32_t eax = 0, ebx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle_2 = 0;
	uint32_t saved_index = 0;

	saved_index = index;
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
	object_handle_2 = object_handle;
	handle = object_handle_2;
	x86_call(vcObjectAddRef_entry, 0x0013A196u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	ebx = saved_index;
	handle = MEM32(esi + ebx * 4u + 0xC0u);
	x86_call(vcObjectRelease_entry, 0x0013A1A7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(esi + ebx * 4u + 0xC0u) = object_handle_2;
}

/* Resolves the object handle, addrefs the given object with vcObjectAddRef, releases the previous object
   at element (arg3 + arg2*4) of the array at +0xD0 with vcObjectRelease, and stores the new object
   there. */
void ObjectRefArraySetElement(uint32_t handle, uint32_t object_handle, uint32_t model_index, uint32_t swatch_index)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle_2 = 0;
	uint32_t saved_swatch_index = 0, saved_model_index = 0;

	saved_model_index = model_index;
	saved_swatch_index = swatch_index;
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
	object_handle_2 = object_handle;
	handle = object_handle_2;
	x86_call(vcObjectAddRef_entry, 0x0013A215u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	ecx = (saved_swatch_index + saved_model_index * 4u) * 9u;
	edx = MEM32(esi + ecx * 4u + 0xD0u);
	esi = esi + ecx * 4u + 0xD0u;
	handle = edx;
	x86_call(vcObjectRelease_entry, 0x0013A237u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(esi) = object_handle_2;
}

/* Stores the CiviliansNodeMotions object for the given index into the Civilians object's node-motion
   array at offset 0x310, releasing the previous object. */
void CiviliansSetMotion(uint32_t handle, uint32_t motion_handle, uint32_t index)
{
	uint32_t eax = 0, ebx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, motion_handle_2 = 0;
	uint32_t saved_index = 0;

	saved_index = index;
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
	motion_handle_2 = motion_handle;
	handle = motion_handle_2;
	x86_call(vcObjectAddRef_entry, 0x0013A296u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	ebx = saved_index;
	handle = MEM32(esi + ebx * 4u + 0x310u);
	x86_call(vcObjectRelease_entry, 0x0013A2A7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(esi + ebx * 4u + 0x310u) = motion_handle_2;
}

/* Initializes the Civilians object's 128-node free list at offset 0x320 and clears the active list head
   at 0x2720. */
void CiviliansInitUnitPool(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0;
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
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	edx = eax;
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

/* Computes the bounding box of the Civilians object's active node list at 0x2720, expands it by 5.0, and
   calls SceneObjectInsertBoundsAndHitBounds with the object and bounds. */
uint32_t CiviliansUpdateBoundingBox(uint32_t handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, object = 0, position = 0, rotation = 0;
	uint32_t stack = 0, stack_14 = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = handle;
	eax = stack_200000;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	MEM32(g_esp) = 0x40A00000u;
	MEM32(g_esp + 4u) = 0x40A00000u;
	MEM32(g_esp + 8u) = 0x40A00000u;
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
	stack_14 = g_esp;
	stack = eax;
	stack_200000 = eax;
	ebx = stack;
	ecx = stack_14;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack = g_esp;
	stack_14 = edx;
	stack_200000 = edx;
	ebx = stack_14;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	position = esi + 0x24u;
	rotation = esi;
	object = esi;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &eax, &ignored);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Pops a node from the Civilians object's free list at 0x2724 and inserts it at the head of the active
   list at 0x2720, returning the node. */
uint32_t CiviliansAllocUnit(uint32_t handle)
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
	uint32_t cosmetic_unit = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, handle_2 = 0, next = 0, previous = 0;

	handle_2 = handle;
	ebx = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ebx || (handle_2 & ~0xFFFFFFu) != 0u)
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
	uint32_t handle_2 = 0;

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
	*p_ecx = MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu);
	*p_eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + *p_ecx);
	vcObjectCacheData = *p_eax;
	*p_eax = MEM32(*p_eax + 0x2720u);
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
