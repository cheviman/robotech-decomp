/**
 *    Name:        engine/vcGeometryTrail.c
 *    Description: the engine's vcGeometryTrail class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcGeometryTrail class create: a scene object of 0x134 bytes with no points, its colour white
   (+0x118) and its width 2.0 (+0x11C). */
uint32_t vcGeometryTrail_Create(uint32_t edx, uint32_t handle)
{
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x134u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013BE8Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x12u;
	object = esi;
	handle = saved_handle;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0x11Cu) = 0x40000000u;
	MEM32(esi + 0x118u) = 0xFFFFFFu;
	x86_call(vcSceneObjectInit_entry, 0x0013BEBAu, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The vcGeometryTrail class destroy: lets go of the object it refers to (+0xBC), frees its points
   (+0x10C), takes it out of the scene and frees it. */
uint32_t vcGeometryTrail_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	esi = object;
	handle = vcGeometryTrail_material(esi);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0013BEE1u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = vcGeometryTrail_points(esi);
	g_edx = edx;
	x86_call(crt_free, 0x0013BEEDu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = saved_handle;
	object = esi;
	handle = edx_2;
	g_edx = edx_2;
	x86_call(vcSceneObjectRemove_entry, 0x0013BEF8u, 2, handle, object);
	edx_2 = g_edx;
	ptr = esi;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013BEFEu, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The vcGeometryTrail size in bytes: 0x14C and 24 for each of its points (+0x104), plus the size of the
   object it refers to when asked with the children. */
uint32_t vcGeometryTrail_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, what = 0;

	ecx = object;
	eax = with_children;
	esi = vcGeometryTrail_point_count(ecx) * 3u * 8u + 0x14Cu;
	if (eax == 0u)
	{
		eax = esi;
		return eax;
	}
	what = eax;
	handle = vcGeometryTrail_material(ecx);
	eax = x86_call(vcObjectGetSize_entry, 0x0013BF3Au, 2, handle, what);
	eax += esi;
	return eax;
}

/* The vcGeometryTrail class per-frame update (its in_use callback, given the time): when TrailConstants
   gap has passed it adds a point where the trail end has moved more than its minimum distance from the
   last, ages the others and drops those whose time is up, and widens its box to hold them. Hands back 1,
   or 0 at once if it is out of the scene (flag 4). */
uint32_t vcGeometryTrail_InUse(uint32_t handle, uint32_t time)
{
	uint32_t a = 0, b = 0, box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, position = 0, position_2 = 0, result = 0, rotation = 0, rotation_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_200000 = 0;
	uint8_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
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
	if ((MEM8(esi + 0x90u) & 4u) != 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	ebx = time;
	ebp = ebx - MEM32(esi + 0x114u);
	if (ebp < MEM32(esi + 0xECu))
	{
		eax = 1u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	MEM32(g_esp + 0xCu) = 0x7F7FFFFFu;
	MEM32(g_esp + 0x10u) = 0x7F7FFFFFu;
	MEM32(g_esp + 0x14u) = 0x7F7FFFFFu;
	MEM32(g_esp + 0x18u) = 0xFF7FFFFFu;
	MEM32(g_esp + 0x1Cu) = 0xFF7FFFFFu;
	MEM32(g_esp + 0x20u) = 0xFF7FFFFFu;
	t1 = MEM8(esi + 0xE0u) & 1u;
	MEM32(esi + 0x114u) = ebx;
	if (t1 == 0u)
	{
		b = MEM32(esi + 0x110u);
		ebx = esi + 0x24u;
		a = ebx;
		f0_2 = VectorDistance(a, b);
		if (f0_2 > FLOAT_AT(esi + 0xF4u))
		{
			edi = MEM32(MEM32(esi + 0x110u) + 0x10u);
			MEM32(edi) = MEM32(ebx);
			MEM32(edi + 4u) = MEM32(esi + 0x28u);
			ecx = edi;
			edx = g_esp + 0xCu;
			MEM32(edi + 8u) = MEM32(esi + 0x2Cu);
			BoxAddPoint(eax, ecx, edx);
			MEM32(edi + 0xCu) = MEM32(esi + 0xE4u);
			MEM32(esi + 0x110u) = edi;
		}
	}
	else
	{
		edx = ebx - MEM32(esi + 0x124u);
		stack_200000 = edx;
		f0 = (double)(int32_t)stack_200000;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		if (x87_round(1.0 / FLOAT_AT(esi + 0x120u)) < x87_round(f0 * 0.001f))
		{
			edi = MEM32(MEM32(esi + 0x110u) + 0x10u);
			MEM32(edi) = MEM32(esi + 0x24u);
			MEM32(edi + 4u) = MEM32(esi + 0x28u);
			ecx = edi;
			edx = g_esp + 0xCu;
			MEM32(edi + 8u) = MEM32(esi + 0x2Cu);
			BoxAddPoint(eax, ecx, edx);
			MEM32(edi + 0xCu) = MEM32(esi + 0xE4u);
			MEM32(esi + 0x124u) = ebx;
			MEM32(esi + 0x110u) = edi;
		}
	}
	if ((MEM8(esi + 0xE0u) & 1u) != 0u)
	{
		stack_200000 = ebp;
		f0 = (double)(int32_t)stack_200000;
		if ((int32_t)ebp < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		stack = esi + 0x128u;
		stack_200000 = float_to_bits((float)x87_round(f0 * 0.001f));
		stack_2C = g_esp;
		ebx = stack;
		eax = stack_2C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000));
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_200000));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		eax = MEM32(esi + 0x110u);
		edx = MEM32(eax + 0x14u);
		stack_200000 = edx;
		if (edx != eax)
		{
			stack = g_esp;
			do
			{
				ebx = stack_200000;
				ecx = stack;
				eax = stack_200000;
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t3;
				edx = MEM32(edx + 0x14u);
				stack_200000 = edx;
			} while (edx != MEM32(esi + 0x110u));
		}
	}
	edi = MEM32(MEM32(esi + 0x110u) + 0x14u);
	ebx = 0u;
	MEM32(esi + 0x108u) = 0u;
	if ((int32_t)MEM32(edi + 0xCu) > 0)
	{
		do
		{
			if (edi == MEM32(esi + 0x110u))
				break;
			ecx = MEM32(edi + 0xCu) - ebp;
			MEM32(edi + 0xCu) = ecx;
			if ((int32_t)ebx < (int32_t)ecx)
			{
				ecx = edi;
				edx = g_esp + 0xCu;
				MEM32(esi + 0x108u) = MEM32(esi + 0x108u) + 1u;
				BoxAddPoint(eax, ecx, edx);
			}
			else
				MEM32(edi + 0xCu) = ebx;
			edi = MEM32(edi + 0x14u);
		} while ((int32_t)ebx < (int32_t)MEM32(edi + 0xCu));
	}
	ecx = MEM32(esi + 0x110u);
	edx = g_esp + 0xCu;
	BoxAddPoint(eax, ecx, edx);
	edi = esi + 0x24u;
	position = edi;
	rotation_2 = esi;
	box = g_esp + 0xCu;
	result = esi + 0x60u;
	BoundingBoxTransformToLocal(result, box, rotation_2, position);
	position_2 = edi;
	rotation = esi;
	object = esi;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position_2, &ignored, &ignored_2);
	eax = 1u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Queues a vcGeometryTrail for drawing: when it has geometry (+0x108) and is not behind the view planes,
   appends a draw slot of 0x5C bytes with its handle and the trail's draw function (0x1465B0). */
uint32_t vcGeometryTrailQueueDraw(uint32_t edx, uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, list_index = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, rotation = 0;

	edi = handle;
	g_esp = g_esp - 0x60u;
	if (edi != vcObjectCacheHandle)
	{
		if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(edi >> 16);
			edx = (edi & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = edi;
			esi = MEM32(edx + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0x108u);
	ebx = 0x7Fu;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x60u;
		return eax;
	}
	ebp = camera;
	if (skip_cull != 0u)
	{
		list_index = 1u;
		arg0 = ebp;
		eax = ArrayAppendSlot(edx, arg0, list_index);
		DrawRecord_draw(eax) = 0x1465B0u;
		DrawRecord_object(eax) = edi;
		MEM32(eax + 0x48u) = 0u;
		DrawRecord_sort_order(eax) = 0x32;
		DrawRecord_sort_handle(eax) = MEM32(esi + 0xBCu);
		MEM32(eax + 0x54u) = ebx;
		g_esp = g_esp + 0x60u;
		return eax;
	}
	position = esi + 0x24u;
	rotation = esi;
	planes = ebp + 0x90u;
	new_planes = g_esp;
	PlaneSetTransformInverse(new_planes, planes, rotation, position);
	box = esi + 0x60u;
	edx = g_esp;
	planes_2 = edx;
	BoxClassifyAgainstPlanes(planes_2, box, &eax, &edx);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x60u;
		return eax;
	}
	zero = eax - 2u == 0u;
	ebx = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	list_index = 1u;
	arg0 = ebp;
	eax = ArrayAppendSlot(edx, arg0, list_index);
	DrawRecord_draw(eax) = 0x1465B0u;
	DrawRecord_object(eax) = edi;
	MEM32(eax + 0x48u) = 0u;
	DrawRecord_sort_order(eax) = 0x32;
	DrawRecord_sort_handle(eax) = MEM32(esi + 0xBCu);
	MEM32(eax + 0x54u) = ebx;
	g_esp = g_esp + 0x60u;
	return eax;
}

/* Sets the scene object's point count, freeing the old node array and allocating a crt_calloc array of
   count+1 0x18-byte nodes linked through their +0x10/+0x14 fields, then stores the count and resets the
   current node. */
uint32_t vcGeometryTrailSetPointCount(uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	eax = handle;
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
	ebx = count;
	if (ebx == 0u)
		return eax;
	if ((int32_t)ebx > 0x7F)
		ebx = 0x7Fu;
	edi = ebx + 1u;
	if (MEM32(esi + 0x104u) == ebx)
	{
		if ((int32_t)edi > 0)
		{
			eax = 0u;
			do
			{
				MEM32(eax + MEM32(esi + 0x10Cu) + 0xCu) = 0u;
				eax += 0x18u;
				t1 = edi;
				edi = t1 - 1u;
			} while (t1 != 1u);
		}
		eax = MEM32(esi + 0x10Cu);
		MEM32(esi + 0x110u) = eax;
		return eax;
	}
	edx = MEM32(esi + 0x10Cu);
	ptr = edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013C38Du, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	size = 0x18u;
	count_2 = edi;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013C395u, 2, count_2, size);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	MEM32(esi + 0x10Cu) = eax;
	MEM32(esi + 0x104u) = ebx;
	if ((int32_t)edi <= 0)
	{
		eax = MEM32(esi + 0x10Cu);
		edx = (edi * 3u) << 3;
		MEM32(edx + eax - 8u) = eax;
		eax = edi - 1u;
		if ((int32_t)eax <= 0)
		{
			eax = MEM32(esi + 0x10Cu);
			MEM32(eax + 0x14u) = edx + eax - 0x18u;
			eax = MEM32(esi + 0x10Cu);
			MEM32(esi + 0x110u) = eax;
			return eax;
		}
		ecx = (eax * 3u) << 3;
		edi = eax;
		do
		{
			eax = MEM32(esi + 0x10Cu) + ecx;
			ecx -= 0x18u;
			t2 = edi;
			edi = t2 - 1u;
			MEM32(eax + 0x14u) = eax - 0x18u;
		} while (t2 != 1u);
		eax = MEM32(esi + 0x10Cu);
		MEM32(eax + 0x14u) = edx + eax - 0x18u;
		eax = MEM32(esi + 0x10Cu);
		MEM32(esi + 0x110u) = eax;
		return eax;
	}
	ecx = 0u;
	edx = edi;
	do
	{
		eax = MEM32(esi + 0x10Cu) + ecx;
		ecx += 0x18u;
		t3 = edx;
		edx = t3 - 1u;
		MEM32(eax + 0x10u) = eax + 0x18u;
	} while (t3 != 1u);
	eax = MEM32(esi + 0x10Cu);
	edx = (edi * 3u) << 3;
	MEM32(edx + eax - 8u) = eax;
	eax = edi - 1u;
	if ((int32_t)eax <= 0)
	{
		eax = MEM32(esi + 0x10Cu);
		MEM32(eax + 0x14u) = edx + eax - 0x18u;
		eax = MEM32(esi + 0x10Cu);
		MEM32(esi + 0x110u) = eax;
		return eax;
	}
	ecx = (eax * 3u) << 3;
	edi = eax;
	do
	{
		eax = MEM32(esi + 0x10Cu) + ecx;
		ecx -= 0x18u;
		t2 = edi;
		edi = t2 - 1u;
		MEM32(eax + 0x14u) = eax - 0x18u;
	} while (t2 != 1u);
	eax = MEM32(esi + 0x10Cu);
	MEM32(eax + 0x14u) = edx + eax - 0x18u;
	eax = MEM32(esi + 0x10Cu);
	MEM32(esi + 0x110u) = eax;
	return eax;
}

/* Resets the scene object's point list to its count via vcGeometryTrailSetPointCount, stamps vcGameTime
   into +0x114/+0x124, copies the object's position at +0x24 into the first node plus the value at +0xE4,
   and releases the object through vcObjectReleaseLater. */
void SceneObjectResetPointList(uint32_t handle)
{
	uint32_t check = 0, count = 0, eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	edi = handle;
	if (edi == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		eax = vcGameTime;
		count = MEM32(esi + 0x104u);
		handle = edi;
		MEM32(esi + 0x114u) = eax;
		MEM32(esi + 0x124u) = eax;
		vcGeometryTrailSetPointCount(handle, count);
		MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
		MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
		MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
		check = 0u;
		handle = edi;
		MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
		x86_call(vcObjectReleaseLater_entry, 0x0013C4F8u, 2, handle, check);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		eax = vcGameTime;
		count = MEM32(esi + 0x104u);
		handle = edi;
		MEM32(esi + 0x114u) = eax;
		MEM32(esi + 0x124u) = eax;
		vcGeometryTrailSetPointCount(handle, count);
		MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
		MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
		MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
		check = 0u;
		handle = edi;
		MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
		x86_call(vcObjectReleaseLater_entry, 0x0013C4F8u, 2, handle, check);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	ecx = vcClassByType(edi >> 16);
	vcObjectCacheHandle = edi;
	esi = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = esi;
	eax = vcGameTime;
	count = MEM32(esi + 0x104u);
	handle = edi;
	MEM32(esi + 0x114u) = eax;
	MEM32(esi + 0x124u) = eax;
	vcGeometryTrailSetPointCount(handle, count);
	MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
	MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
	MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
	check = 0u;
	handle = edi;
	MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
	x86_call(vcObjectReleaseLater_entry, 0x0013C4F8u, 2, handle, check);
	ignored = g_eax;
	ignored_2 = g_edx;
}

/* Replaces the scene object's referenced object at +0xBC, calling vcObjectAddRef on the new object and
   vcObjectRelease on the old one. */
uint32_t vcGeometryTrailSetMaterial(uint32_t ecx, uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			ecx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	edi = object_handle;
	handle = edi;
	g_ecx = ecx;
	x86_call(vcObjectAddRef_entry, 0x0013C555u, 1, handle);
	ignored = g_eax;
	ecx = g_ecx;
	ignored_2 = g_edx;
	handle = MEM32(esi + 0xBCu);
	g_ecx = ecx;
	x86_call(vcObjectRelease_entry, 0x0013C561u, 1, handle);
	ignored = g_eax;
	ecx = g_ecx;
	ignored_2 = g_edx;
	MEM32(esi + 0xBCu) = edi;
	return ecx;
}

/* The vcGeometryTrail class copy: fills the new trail from the given one (0x4D words) with no points,
   points it at the same object (vcGeometryTrailSetMaterial), gives it room for the same number of points
   (vcGeometryTrailSetPointCount) and copies the scene object part. */
uint32_t vcGeometryTrail_Copy(uint32_t handle, uint32_t source)
{
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, from = 0, object_handle = 0;
	uint32_t saved_source = 0;

	saved_source = source;
	ebp = handle;
	edx = 0u;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == edx || (ebp & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			ebx = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	eax = source;
	x86_rep_movs32(ebx, eax, 0x4Du);
	MEM32(ebx + 0x110u) = edx;
	MEM32(ebx + 0x10Cu) = edx;
	MEM32(ebx + 0xBCu) = edx;
	MEM32(ebx + 0x104u) = edx;
	MEM32(ebx + 0x108u) = edx;
	object_handle = vcGeometryTrail_material(eax);
	handle = ebp;
	vcGeometryTrailSetMaterial(ecx, handle, object_handle);
	esi = saved_source;
	count = vcGeometryTrail_point_count(esi);
	handle = ebp;
	vcGeometryTrailSetPointCount(handle, count);
	from = esi;
	handle = ebp;
	x86_call(vcSceneObjectCopy_entry, 0x0013C615u, 2, handle, from);
	eax = ebx;
	return eax;
}

/* Registers the vcGeometryTrail class (type 0xD, file tag gt, room for 0x100 trails) with its callbacks,
   and its object type for the scene with vcGeometryTrailQueueDraw as its draw. */
uint32_t vcGeometryTrail_Register(void)
{
	uint16_t ecx_2 = 0;
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, functions = 0, ignored = 0, type = 0;

	edx = MEM32(VcGeometryTrailText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	ecx = MEM32(VcGeometryTrailText_VA + 0x4u);
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 4u) = MEM32(VcGeometryTrailText_VA);
	MEM32(g_esp + 0x10u) = MEM32(VcGeometryTrailText_VA + 0xCu);
	MEM32(g_esp + 8u) = ecx;
	ecx_2 = MEM16(vcGeometryTrailFileTag_VA);
	MEM32(g_esp + 0xCu) = edx;
	edx = (edx & ~0xFFu) | MEM8(vcGeometryTrailFileTag_VA + 0x2u);
	capacity = 0x100u;
	desc = g_esp;
	MEM32(g_esp + 0x3Cu) = 0x121FC0u;
	MEM32(g_esp + 0x54u) = 0x13BF10u;
	MEM32(g_esp + 0x34u) = 0x13BE80u;
	MEM32(g_esp + 0x4Cu) = 0x13C570u;
	MEM32(g_esp + 0x38u) = 0x13BED0u;
	MEM32(g_esp + 0x40u) = 0x147490u;
	MEM32(g_esp + 0x50u) = 0x13BF50u;
	MEM32(g_esp) = 0xDu;
	MEM16(g_esp + 0x24u) = ecx_2;
	MEM8(g_esp + 0x26u) = edx;
	MEM32(g_esp + 0x28u) = 1u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0013C6CBu, 2, desc, capacity);
	ignored = g_eax;
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 0xDu;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x13C220u;
	MEM32(g_esp + 0x6Cu) = 0u;
	eax = x86_call(vcSceneObjectRegisterType_entry, 0x0013C6FEu, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return eax;
}

void vcGeometryTrail_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrail_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrail_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrail_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrail_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrail_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrail_InUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrail_InUse(ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrailQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrailQueueDraw(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrailSetPointCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrailSetPointCount(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectResetPointList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectResetPointList(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrailSetMaterial_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ecx = vcGeometryTrailSetMaterial(g_ecx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrail_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrail_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrail_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrail_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
