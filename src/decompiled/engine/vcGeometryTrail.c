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
	uint32_t eax = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, material = 0, points = 0, vc_geometry_trail = 0, vc_geometry_trail_2 = 0, vc_geometry_trail_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_geometry_trail = object;
	material = vcGeometryTrail_material(vc_geometry_trail);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0013BEE1u, 1, material);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	points = vcGeometryTrail_points(vc_geometry_trail);
	g_edx = edx;
	x86_call(crt_free, 0x0013BEEDu, 1, points);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = saved_handle;
	vc_geometry_trail_3 = vc_geometry_trail;
	handle = edx_2;
	g_edx = edx_2;
	x86_call(vcSceneObjectRemove_entry, 0x0013BEF8u, 2, handle, vc_geometry_trail_3);
	edx_2 = g_edx;
	vc_geometry_trail_2 = vc_geometry_trail;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013BEFEu, 1, vc_geometry_trail_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The vcGeometryTrail size in bytes: 0x14C and 24 for each of its points (+0x104), plus the size of the
   object it refers to when asked with the children. */
uint32_t vcGeometryTrail_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, esi = 0, material = 0, vc_geometry_trail = 0, what = 0, with_children_2 = 0;

	vc_geometry_trail = object;
	with_children_2 = with_children;
	esi = vcGeometryTrail_point_count(vc_geometry_trail) * 3u * 8u + 0x14Cu;
	if (with_children_2 == 0u)
	{
		eax = esi;
		return eax;
	}
	what = with_children_2;
	material = vcGeometryTrail_material(vc_geometry_trail);
	eax = x86_call(vcObjectGetSize_entry, 0x0013BF3Au, 2, material, what);
	eax += esi;
	return eax;
}

/* The vcGeometryTrail class per-frame update (its in_use callback, given the time): when TrailConstants
   gap has passed it adds a point where the trail end has moved more than its minimum distance from the
   last, ages the others and drops those whose time is up, and widens its box to hold them. Hands back 1,
   or 0 at once if it is out of the scene (flag 4). */
uint32_t vcGeometryTrail_InUse(uint32_t handle, uint32_t time)
{
	uint32_t a = 0, b = 0, box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, position = 0, position_2 = 0, result = 0, rotation = 0, rotation_2 = 0, time_2 = 0;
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
	time_2 = time;
	ebp = time_2 - MEM32(esi + 0x114u);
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
	MEM32(esi + 0x114u) = time_2;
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
		edx = time_2 - MEM32(esi + 0x124u);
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
			MEM32(esi + 0x124u) = time_2;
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
	uint32_t box = 0, camera_2 = 0, camera_3 = 0, draw_record = 0, ebx = 0, ecx = 0, esi = 0, handle_2 = 0, list_index = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, rotation = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x60u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			edx = (handle_2 & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = handle_2;
			esi = MEM32(edx + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	draw_record = MEM32(esi + 0x108u);
	ebx = 0x7Fu;
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	camera_2 = camera;
	if (skip_cull != 0u)
	{
		list_index = 1u;
		camera_3 = camera_2;
		draw_record = ArrayAppendSlot(edx, camera_3, list_index);
		DrawRecord_draw(draw_record) = 0x1465B0u;
		DrawRecord_object(draw_record) = handle_2;
		MEM32(draw_record + 0x48u) = 0u;
		DrawRecord_sort_order(draw_record) = 0x32;
		DrawRecord_sort_handle(draw_record) = MEM32(esi + 0xBCu);
		MEM32(draw_record + 0x54u) = ebx;
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	position = esi + 0x24u;
	rotation = esi;
	planes = camera_2 + 0x90u;
	new_planes = g_esp;
	PlaneSetTransformInverse(new_planes, planes, rotation, position);
	box = esi + 0x60u;
	edx = g_esp;
	planes_2 = edx;
	BoxClassifyAgainstPlanes(planes_2, box, &draw_record, &edx);
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	zero = draw_record - 2u == 0u;
	ebx = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	list_index = 1u;
	camera_3 = camera_2;
	draw_record = ArrayAppendSlot(edx, camera_3, list_index);
	DrawRecord_draw(draw_record) = 0x1465B0u;
	DrawRecord_object(draw_record) = handle_2;
	MEM32(draw_record + 0x48u) = 0u;
	DrawRecord_sort_order(draw_record) = 0x32;
	DrawRecord_sort_handle(draw_record) = MEM32(esi + 0xBCu);
	MEM32(draw_record + 0x54u) = ebx;
	g_esp = g_esp + 0x60u;
	return draw_record;
}

/* Gives a trail room for a number of points (point_count, at most 127), a ring of them in points; with
   the number it already has it only empties them. */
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

/* Starts a trail anew: empties it, lays its first point where the trail is, counts from now and puts it
   in the update queue. A trail effect's start and a heavy shot call it. */
void SceneObjectResetPointList(uint32_t handle)
{
	uint32_t check = 0, count = 0, eax = 0, ecx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		eax = vcGameTime;
		count = MEM32(esi + 0x104u);
		handle = handle_2;
		MEM32(esi + 0x114u) = eax;
		MEM32(esi + 0x124u) = eax;
		vcGeometryTrailSetPointCount(handle, count);
		MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
		MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
		MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
		check = 0u;
		handle = handle_2;
		MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
		x86_call(vcObjectReleaseLater_entry, 0x0013C4F8u, 2, handle, check);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		eax = vcGameTime;
		count = MEM32(esi + 0x104u);
		handle = handle_2;
		MEM32(esi + 0x114u) = eax;
		MEM32(esi + 0x124u) = eax;
		vcGeometryTrailSetPointCount(handle, count);
		MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
		MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
		MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
		check = 0u;
		handle = handle_2;
		MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
		x86_call(vcObjectReleaseLater_entry, 0x0013C4F8u, 2, handle, check);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	ecx = vcClassByType(handle_2 >> 16);
	vcObjectCacheHandle = handle_2;
	esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = esi;
	eax = vcGameTime;
	count = MEM32(esi + 0x104u);
	handle = handle_2;
	MEM32(esi + 0x114u) = eax;
	MEM32(esi + 0x124u) = eax;
	vcGeometryTrailSetPointCount(handle, count);
	MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
	MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
	MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
	check = 0u;
	handle = handle_2;
	MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
	x86_call(vcObjectReleaseLater_entry, 0x0013C4F8u, 2, handle, check);
	ignored = g_eax;
	ignored_2 = g_edx;
}

/* Sets the material a trail draws with (vcGeometryTrail.material), moving the references. */
uint32_t vcGeometryTrailSetMaterial(uint32_t ecx, uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			ecx = MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	object_handle_2 = object_handle;
	handle = object_handle_2;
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
	MEM32(esi + 0xBCu) = object_handle_2;
	return ecx;
}

/* The vcGeometryTrail class copy: fills the new trail from the given one (0x4D words) with no points,
   points it at the same object (vcGeometryTrailSetMaterial), gives it room for the same number of points
   (vcGeometryTrailSetPointCount) and copies the scene object part. */
uint32_t vcGeometryTrail_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, handle_2 = 0, material = 0, point_count = 0, vc_geometry_trail = 0, vc_geometry_trail_2 = 0, vc_geometry_trail_3 = 0;
	uint32_t saved_source = 0;

	saved_source = source;
	handle_2 = handle;
	edx = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edx || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_geometry_trail = source;
	x86_rep_movs32(ebx, vc_geometry_trail, 0x4Du);
	MEM32(ebx + 0x110u) = edx;
	MEM32(ebx + 0x10Cu) = edx;
	MEM32(ebx + 0xBCu) = edx;
	MEM32(ebx + 0x104u) = edx;
	MEM32(ebx + 0x108u) = edx;
	material = vcGeometryTrail_material(vc_geometry_trail);
	handle = handle_2;
	vcGeometryTrailSetMaterial(ecx, handle, material);
	vc_geometry_trail_3 = saved_source;
	point_count = vcGeometryTrail_point_count(vc_geometry_trail_3);
	handle = handle_2;
	vcGeometryTrailSetPointCount(handle, point_count);
	vc_geometry_trail_2 = vc_geometry_trail_3;
	handle = handle_2;
	x86_call(vcSceneObjectCopy_entry, 0x0013C615u, 2, handle, vc_geometry_trail_2);
	eax = ebx;
	return eax;
}

/* Registers the vcGeometryTrail class (type 0xD, file tag gt, room for 0x100 trails) with its callbacks,
   and its object type for the scene with vcGeometryTrailQueueDraw as its draw. */
uint32_t vcGeometryTrail_Register(void)
{
	uint16_t ecx_2 = 0;
	uint32_t capacity = 0, desc = 0, ecx = 0, edx = 0, functions = 0, type = 0;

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
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 0xDu;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x13C220u;
	MEM32(g_esp + 0x6Cu) = 0u;
	x86_call(vcSceneObjectRegisterType_entry, 0x0013C6FEu, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* The draw function vcGeometryTrailQueueDraw puts in a vcGeometryTrail's draw slot. */
uint32_t vcGeometryTrailDraw(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1)
{
	uint32_t camera = 0, color_a = 0, color_b = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lights = 0, material = 0, matrix = 0, matrix_2 = 0, more_lights = 0, out = 0, slot = 0, start_out = 0, vector = 0, vector_2 = 0, vertex_count = 0;
	uint32_t t1 = 0, t27 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	eax = MEM32(MEM32(ebp_2 + 0xCu) + 0x40u);
	t1 = vcObjectCacheHandle;
	g_esp = g_esp - 0x3134u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0xBCu) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0xBCu) = eax;
		}
		esi_2 = MEM32(g_esp + 0xBCu);
	}
	else
	{
		esi_2 = vcObjectCacheData;
		MEM32(g_esp + 0xBCu) = esi_2;
	}
	edi_2 = MEM32(esi_2 + 0x110u);
	edx = MEM32(esi_2 + 0x108u);
	MEM32(g_esp + 0xACu) = g_esp + 0x140u;
	eax = MEM32(esi_2 + 0xF8u);
	MEM32(g_esp + 0xB4u) = edi_2;
	MEM32(g_esp + 0xC0u) = edx;
	MEM32(g_esp + 0xB0u) = g_esp + 0x1940u;
	if (eax == 0u)
		MEM32(g_esp + 0xB8u) = 0x437F0000u;
	else
	{
		MEM32(g_esp + 0x74u) = g_esp + 0x64u;
		ebx_2 = MEM32(ebp_2 + 8u);
		ecx = MEM32(g_esp + 0xB4u);
		eax = MEM32(g_esp + 0x74u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		eax = g_esp + 0x64u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vector = MEM32(g_esp);
		f0 = Vector3Length(vector);
		MEMF(g_esp + 0x4Cu) = (float)f0;
		t3 = FLOAT_AT(esi_2 + 0xFCu);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		g_esp = g_esp + 4u;
		if (f0 < t3)
		{
			g_esp = ebp_2;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		if (FLOAT_AT(g_esp + 0x48u) > FLOAT_AT(esi_2 + 0x100u))
			MEM32(g_esp + 0xB8u) = 0x437F0000u;
		else
			MEMF(g_esp + 0xB8u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x48u) - FLOAT_AT(esi_2 + 0xFCu)) / x87_round(FLOAT_AT(esi_2 + 0x100u) - FLOAT_AT(esi_2 + 0xFCu))) * 255.0);
	}
	eax = x87_ftol(FLOAT_AT(g_esp + 0xB8u)) << 24;
	MEM32(g_esp + 0xD8u) = eax;
	if ((int32_t)MEM32(g_esp + 0xC0u) < 1)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(esi_2 + 0xE8u);
	MEM32(g_esp + 0x70u) = eax;
	f0_2 = (double)(int32_t)MEM32(g_esp + 0x70u);
	MEM32(g_esp + 0xE0u) = eax;
	if ((int32_t)eax < 0)
		f0_2 = x87_round(f0_2 + 4.2949673e+09f);
	f0_2 = x87_round(FLOAT_AT(g_esp + 0xB8u) / f0_2);
	edx = MEM32(esi_2 + 0xE4u);
	MEM32(g_esp + 0xCCu) = MEM32(esi_2 + 0xF0u);
	MEMF(g_esp + 0xE4u) = (float)f0_2;
	f0_2 = (double)(int32_t)MEM32(esi_2 + 0xE4u);
	if ((int32_t)edx < 0)
		f0_2 = x87_round(f0_2 + 4.2949673e+09f);
	MEM32(edi_2) = MEM32(esi_2 + 0x24u);
	MEM32(edi_2 + 4u) = MEM32(esi_2 + 0x28u);
	MEM32(edi_2 + 8u) = MEM32(esi_2 + 0x2Cu);
	MEM32(g_esp + 0x74u) = g_esp + 0x58u;
	MEMF(g_esp + 0xE8u) = (float)x87_round(1.0 / f0_2);
	ebx_2 = MEM32(g_esp + 0xB4u);
	ecx = MEM32(ebp_2 + 8u);
	eax = MEM32(g_esp + 0x74u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	eax = MEM32(ebp_2 + 8u);
	ecx = g_esp + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	eax += 0xCu;
	MEM32(g_esp) = eax;
	edx = g_esp + 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	MEM32(g_esp + 0xD4u) = eax;
	out = MEM32(g_esp);
	matrix_2 = MEM32(g_esp + 4u);
	vector_2 = MEM32(g_esp + 8u);
	Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector_2, &ignored, &ignored_2);
	edi_2 = MEM32(edi_2 + 0x14u);
	eax = g_esp + 0x64u;
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0xB4u) = edi_2;
	MEM32(g_esp + 0x74u) = eax;
	ebx_2 = MEM32(g_esp + 0xB4u);
	ecx = MEM32(ebp_2 + 8u);
	eax = MEM32(g_esp + 0x74u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t5 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	edx = MEM32(g_esp + 0xC8u);
	ecx = g_esp + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	eax = g_esp + 0x54u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	out = MEM32(g_esp);
	matrix_2 = MEM32(g_esp + 4u);
	vector_2 = MEM32(g_esp + 8u);
	Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector_2, &ignored, &ignored_2);
	f0_2 = x87_round(FLOAT_AT(g_esp + 0x4Cu) - FLOAT_AT(g_esp + 0x5Cu));
	ecx = g_esp + 0x84u;
	edx = g_esp + 0x84u;
	g_esp = g_esp + 0xCu;
	MEMF(g_esp + 0x78u) = (float)f0_2;
	f0_2 = FLOAT_AT(g_esp + 0x44u);
	MEM32(g_esp + 0x88u) = 0u;
	f0_2 = x87_round(f0_2 - FLOAT_AT(g_esp + 0x54u));
	MEM32(g_esp + 0x80u) = 0u;
	MEM32(g_esp + 0x74u) = ecx;
	MEM32(g_esp + 0x48u) = edx;
	MEMF(g_esp + 0x84u) = (float)f0_2;
	MEMF(g_esp + 0x7Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x54u) - FLOAT_AT(g_esp + 0x44u));
	MEMF(g_esp + 0x8Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x4Cu) - FLOAT_AT(g_esp + 0x3Cu));
	ebx_2 = MEM32(g_esp + 0x48u);
	ecx = MEM32(g_esp + 0x74u);
	t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(g_esp + 0x38u) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
	f0_2 = x87_round(sqrt(FLOAT_AT(g_esp + 0x38u)));
	if (f0_2 > 0.0001f)
	{
		f1 = x87_round(FLOAT_AT(g_esp + 0xCCu) / f0_2);
		MEM32(g_esp + 0x38u) = g_esp + 0x78u;
		MEM32(g_esp + 0x48u) = g_esp + 0x78u;
		MEMF(g_esp + 0x74u) = (float)f1;
		ebx_2 = MEM32(g_esp + 0x38u);
		eax = MEM32(g_esp + 0x48u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x74u));
		t7 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x74u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x74u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t7;
	}
	MEM32(g_esp + 0x74u) = g_esp + 0x84u;
	MEM32(g_esp + 0x48u) = g_esp + 0x84u;
	ebx_2 = MEM32(g_esp + 0x48u);
	ecx = MEM32(g_esp + 0x74u);
	t8 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(g_esp + 0x38u) = (float)x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
	f0_2 = x87_round(sqrt(FLOAT_AT(g_esp + 0x38u)));
	if (f0_2 > 0.0001f)
	{
		f1 = x87_round(FLOAT_AT(g_esp + 0xCCu) / f0_2);
		MEM32(g_esp + 0x38u) = g_esp + 0x84u;
		MEM32(g_esp + 0x48u) = g_esp + 0x84u;
		MEMF(g_esp + 0x74u) = (float)f1;
		ebx_2 = MEM32(g_esp + 0x38u);
		eax = MEM32(g_esp + 0x48u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x74u));
		t9 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x74u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x74u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t9;
	}
	eax = ColorGetPackedVertexColor();
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(esi_2 + 0x118u);
	color_a = MEM32(g_esp);
	color_b = MEM32(g_esp + 4u);
	ColorAveragePacked(color_a, color_b, &eax, &ignored_2, &ignored_3);
	ecx = MEM32(g_esp + 0xE8u);
	esi_2 = eax;
	eax = MEM32(edi_2 + 0xCu);
	g_esp = g_esp + 8u;
	MEM32(g_esp + 0x74u) = esi_2;
	if (ecx <= eax)
		edx = MEM32(g_esp + 0xD8u);
	else
	{
		ecx -= eax;
		MEM32(g_esp + 0x70u) = ecx;
		f0_2 = (double)(int32_t)MEM32(g_esp + 0x70u);
		if ((int32_t)ecx < 0)
			f0_2 = x87_round(f0_2 + 4.2949673e+09f);
		edx = x87_ftol(x87_round(FLOAT_AT(g_esp + 0xB8u) - x87_round(f0_2 * FLOAT_AT(g_esp + 0xE4u)))) << 24;
	}
	edx |= esi_2;
	MEM32(g_esp + 0x48u) = g_esp + 0x78u;
	MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x38u);
	ecx = MEM32(g_esp + 0x48u);
	eax = MEM32(g_esp + 0xACu);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t10 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t10;
	MEM32(g_esp + 0x48u) = g_esp + 0x84u;
	MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x38u);
	ecx = MEM32(g_esp + 0x48u);
	eax = MEM32(g_esp + 0xB0u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t11 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t11;
	esi_2 = g_esp + 0x158u;
	edi_2 = g_esp + 0x1958u;
	MEM32(g_esp + 0x14Cu) = edx;
	MEM32(g_esp + 0x194Cu) = edx;
	MEM32(g_esp + 0x150u) = 0u;
	MEM32(g_esp + 0x1950u) = 0u;
	MEM32(g_esp + 0x154u) = 0u;
	MEM32(g_esp + 0x1954u) = 0u;
	MEM32(g_esp + 0xACu) = esi_2;
	MEM32(g_esp + 0xB0u) = edi_2;
	MEM32(g_esp + 0x48u) = g_esp + 0x78u;
	MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x38u);
	ecx = MEM32(g_esp + 0x48u);
	eax = MEM32(g_esp + 0xACu);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
	t12 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t12;
	MEM32(g_esp + 0x48u) = g_esp + 0x84u;
	MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x38u);
	ecx = MEM32(g_esp + 0x48u);
	eax = MEM32(g_esp + 0xB0u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
	t13 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t13;
	ecx = MEM32(g_esp + 0x78u);
	MEM32(g_esp + 0x130u) = MEM32(g_esp + 0x84u);
	eax = MEM32(g_esp + 0x50u);
	MEM32(g_esp + 0x164u) = edx;
	MEM32(g_esp + 0x1964u) = edx;
	edx = MEM32(g_esp + 0x7Cu);
	MEM32(g_esp + 0x124u) = ecx;
	ecx = MEM32(g_esp + 0x8Cu);
	MEM32(g_esp + 0x40u) = eax;
	eax = MEM32(g_esp + 0xC0u);
	MEM32(g_esp + 0x128u) = edx;
	edx = MEM32(g_esp + 0x4Cu);
	MEM32(g_esp + 0x138u) = ecx;
	ecx = MEM32(g_esp + 0x54u);
	MEM32(g_esp + 0x168u) = 0u;
	MEM32(g_esp + 0x1968u) = 0u;
	MEM32(g_esp + 0x16Cu) = 0x3F800000u;
	MEM32(g_esp + 0x196Cu) = 0x3F800000u;
	MEM32(g_esp + 0x48u) = 2u;
	MEM32(g_esp + 0x3Cu) = edx;
	MEM32(g_esp + 0x44u) = ecx;
	MEM32(g_esp + 0x38u) = 0x3F800000u;
	if ((int32_t)eax > 1)
	{
		MEM32(g_esp + 0x13Cu) = g_esp + 0x58u;
		MEM32(g_esp + 0xF4u) = MEM32(g_esp + 0xC8u);
		MEM32(g_esp + 0xECu) = g_esp + 0x58u;
		MEM32(g_esp + 0xFCu) = g_esp + 0x4Cu;
		MEM32(g_esp + 0x104u) = g_esp + 0x94u;
		MEM32(g_esp + 0x10Cu) = g_esp + 0x94u;
		MEM32(g_esp + 0x118u) = g_esp + 0xA0u;
		MEM32(g_esp + 0x108u) = g_esp + 0xA0u;
		MEM32(g_esp + 0xF0u) = g_esp + 0x78u;
		MEM32(g_esp + 0x110u) = g_esp + 0x3Cu;
		MEM32(g_esp + 0xF8u) = g_esp + 0x84u;
		MEM32(g_esp + 0x120u) = g_esp + 0x3Cu;
		MEM32(g_esp + 0x100u) = g_esp + 0x78u;
		MEM32(g_esp + 0xC4u) = g_esp + 0x3Cu;
		MEM32(g_esp + 0x90u) = g_esp + 0x84u;
		eax--;
		MEM32(g_esp + 0x70u) = g_esp + 0x3Cu;
		MEM32(g_esp + 0xC0u) = eax;
		MEM32(g_esp + 0x48u) = eax * 2u + 2u;
		do
		{
			edx = MEM32(MEM32(g_esp + 0xB4u) + 0x14u);
			f0_2 = (double)(int32_t)MEM32(edx + 0xCu);
			ecx = MEM32(g_esp + 0xBCu);
			MEM32(g_esp + 0xB4u) = edx;
			MEMF(g_esp + 0xC8u) = (float)x87_round(x87_round(2.0 - x87_round(f0_2 * FLOAT_AT(g_esp + 0xE8u))) * FLOAT_AT(ecx + 0x11Cu));
			ebx_2 = MEM32(g_esp + 0xB4u);
			ecx = MEM32(ebp_2 + 8u);
			eax = MEM32(g_esp + 0x13Cu);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t14 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t14;
			eax = MEM32(g_esp + 0xFCu);
			ebx_2 = MEM32(g_esp + 0xF4u);
			ecx = MEM32(g_esp + 0xECu);
			t15 = x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx + 8u));
			t16 = x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx))));
			t17 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
			t18 = x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t18;
			f0_2 = x87_round(FLOAT_AT(g_esp + 0x40u) - FLOAT_AT(g_esp + 0x50u));
			MEM32(g_esp + 0xA4u) = 0u;
			MEM32(g_esp + 0x9Cu) = 0u;
			MEMF(g_esp + 0x94u) = (float)f0_2;
			MEMF(g_esp + 0xA0u) = (float)x87_round(FLOAT_AT(g_esp + 0x44u) - FLOAT_AT(g_esp + 0x54u));
			MEMF(g_esp + 0x98u) = (float)x87_round(FLOAT_AT(g_esp + 0x54u) - FLOAT_AT(g_esp + 0x44u));
			MEMF(g_esp + 0xA8u) = (float)x87_round(FLOAT_AT(g_esp + 0x4Cu) - FLOAT_AT(g_esp + 0x3Cu));
			ebx_2 = MEM32(g_esp + 0x10Cu);
			ecx = MEM32(g_esp + 0x104u);
			t19 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x114u) = (float)x87_round(t19 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0_2 = x87_round(sqrt(FLOAT_AT(g_esp + 0x114u)));
			if (f0_2 > 0.0001f)
			{
				f1 = x87_round(FLOAT_AT(g_esp + 0xC8u) / f0_2);
				MEM32(g_esp + 0xD0u) = g_esp + 0x94u;
				MEM32(g_esp + 0xDCu) = g_esp + 0x94u;
				MEMF(g_esp + 0xD4u) = (float)x87_round(f1 * FLOAT_AT(g_esp + 0xCCu));
				ebx_2 = MEM32(g_esp + 0xD0u);
				eax = MEM32(g_esp + 0xDCu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0xD4u));
				t20 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0xD4u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0xD4u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t20;
			}
			ebx_2 = MEM32(g_esp + 0x108u);
			ecx = MEM32(g_esp + 0x118u);
			t21 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x11Cu) = (float)x87_round(t21 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0_2 = x87_round(sqrt(FLOAT_AT(g_esp + 0x11Cu)));
			if (f0_2 > 0.0001f)
			{
				f1 = x87_round(FLOAT_AT(g_esp + 0xC8u) / f0_2);
				MEM32(g_esp + 0xD4u) = g_esp + 0xA0u;
				MEM32(g_esp + 0xDCu) = g_esp + 0xA0u;
				MEMF(g_esp + 0xD0u) = (float)x87_round(f1 * FLOAT_AT(g_esp + 0xCCu));
				ebx_2 = MEM32(g_esp + 0xD4u);
				eax = MEM32(g_esp + 0xDCu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0xD0u));
				t22 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0xD0u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0xD0u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t22;
			}
			ecx = MEM32(g_esp + 0xE0u);
			f0_2 = x87_round(FLOAT_AT(g_esp + 0x94u) + FLOAT_AT(g_esp + 0x124u));
			MEM32(g_esp + 0x80u) = 0u;
			MEM32(g_esp + 0x88u) = 0u;
			MEMF(g_esp + 0x78u) = (float)x87_round(f0_2 * 0.5);
			MEMF(g_esp + 0x7Cu) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x98u) + FLOAT_AT(g_esp + 0x128u)) * 0.5);
			MEMF(g_esp + 0x84u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0xA0u) + FLOAT_AT(g_esp + 0x130u)) * 0.5);
			MEMF(g_esp + 0x8Cu) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0xA8u) + FLOAT_AT(g_esp + 0x138u)) * 0.5);
			eax = MEM32(edx + 0xCu);
			if (ecx <= eax)
				edx = MEM32(g_esp + 0xD8u);
			else
			{
				ecx -= eax;
				MEM32(g_esp + 0xD0u) = ecx;
				f0_2 = (double)(int32_t)MEM32(g_esp + 0xD0u);
				if ((int32_t)ecx < 0)
					f0_2 = x87_round(f0_2 + 4.2949673e+09f);
				edx = x87_ftol(x87_round(FLOAT_AT(g_esp + 0xB8u) - x87_round(f0_2 * FLOAT_AT(g_esp + 0xE4u)))) << 24;
			}
			edi_2 += 0x18u;
			edx |= MEM32(g_esp + 0x74u);
			esi_2 += 0x18u;
			MEM32(g_esp + 0xACu) = esi_2;
			MEM32(g_esp + 0xB0u) = edi_2;
			ebx_2 = MEM32(g_esp + 0x110u);
			ecx = MEM32(g_esp + 0xF0u);
			eax = MEM32(g_esp + 0xACu);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t23 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t23;
			ebx_2 = MEM32(g_esp + 0x120u);
			ecx = MEM32(g_esp + 0xF8u);
			eax = MEM32(g_esp + 0xB0u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t24 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t24;
			eax = MEM32(g_esp + 0x38u);
			MEM32(esi_2 + 0xCu) = edx;
			MEM32(edi_2 + 0xCu) = edx;
			MEM32(esi_2 + 0x10u) = eax;
			MEM32(edi_2 + 0x10u) = eax;
			MEM32(esi_2 + 0x14u) = 0u;
			MEM32(edi_2 + 0x14u) = 0u;
			edi_2 += 0x18u;
			esi_2 += 0x18u;
			MEM32(g_esp + 0xACu) = esi_2;
			MEM32(g_esp + 0xB0u) = edi_2;
			ebx_2 = MEM32(g_esp + 0xC4u);
			ecx = MEM32(g_esp + 0x100u);
			eax = MEM32(g_esp + 0xACu);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t25 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t25;
			ebx_2 = MEM32(g_esp + 0x70u);
			ecx = MEM32(g_esp + 0x90u);
			eax = MEM32(g_esp + 0xB0u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t26 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t26;
			ecx = MEM32(g_esp + 0x94u);
			f0_2 = x87_round(FLOAT_AT(g_esp + 0x38u) + 1.0);
			MEM32(esi_2 + 0xCu) = edx;
			MEM32(edi_2 + 0xCu) = edx;
			edx = MEM32(g_esp + 0x38u);
			MEMF(g_esp + 0x38u) = (float)f0_2;
			eax = edx;
			MEM32(esi_2 + 0x10u) = edx;
			edx = MEM32(g_esp + 0x98u);
			MEM32(edi_2 + 0x10u) = eax;
			MEM32(esi_2 + 0x14u) = 0x3F800000u;
			MEM32(edi_2 + 0x14u) = 0x3F800000u;
			MEM32(g_esp + 0x130u) = MEM32(g_esp + 0xA0u);
			eax = MEM32(g_esp + 0x50u);
			MEM32(g_esp + 0x124u) = ecx;
			ecx = MEM32(g_esp + 0xA8u);
			MEM32(g_esp + 0x40u) = eax;
			eax = MEM32(g_esp + 0xC0u);
			MEM32(g_esp + 0x128u) = edx;
			edx = MEM32(g_esp + 0x4Cu);
			MEM32(g_esp + 0x138u) = ecx;
			ecx = MEM32(g_esp + 0x54u);
			t27 = eax;
			MEM32(g_esp + 0x3Cu) = edx;
			MEM32(g_esp + 0x44u) = ecx;
			MEM32(g_esp + 0xC0u) = t27 - 1u;
		} while (t27 != 1u);
	}
	ecx = MEM32(MEM32(g_esp + 0xB4u) + 0xCu);
	eax = MEM32(g_esp + 0xE0u);
	if (eax <= ecx)
		edx = MEM32(g_esp + 0xD8u);
	else
	{
		eax -= ecx;
		MEM32(g_esp + 0x70u) = eax;
		f0_2 = (double)(int32_t)MEM32(g_esp + 0x70u);
		if ((int32_t)eax < 0)
			f0_2 = x87_round(f0_2 + 4.2949673e+09f);
		edx = x87_ftol(x87_round(FLOAT_AT(g_esp + 0xB8u) - x87_round(f0_2 * FLOAT_AT(g_esp + 0xE4u)))) << 24;
	}
	edx |= MEM32(g_esp + 0x74u);
	edi_2 += 0x18u;
	esi_2 += 0x18u;
	MEM32(g_esp + 0xACu) = esi_2;
	MEM32(g_esp + 0xB0u) = edi_2;
	MEM32(g_esp + 0x70u) = g_esp + 0x78u;
	MEM32(g_esp + 0x90u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x90u);
	ecx = MEM32(g_esp + 0x70u);
	eax = MEM32(g_esp + 0xACu);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t28 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t28;
	MEM32(g_esp + 0x70u) = g_esp + 0x84u;
	MEM32(g_esp + 0x90u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x90u);
	ecx = MEM32(g_esp + 0x70u);
	eax = MEM32(g_esp + 0xB0u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t29 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t29;
	eax = MEM32(g_esp + 0x38u);
	MEM32(esi_2 + 0xCu) = edx;
	MEM32(edi_2 + 0xCu) = edx;
	MEM32(esi_2 + 0x10u) = eax;
	MEM32(edi_2 + 0x10u) = eax;
	MEM32(esi_2 + 0x14u) = 0u;
	MEM32(edi_2 + 0x14u) = 0u;
	edi_2 += 0x18u;
	esi_2 += 0x18u;
	MEM32(g_esp + 0xACu) = esi_2;
	MEM32(g_esp + 0xB0u) = edi_2;
	MEM32(g_esp + 0x70u) = g_esp + 0x78u;
	MEM32(g_esp + 0x90u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x90u);
	ecx = MEM32(g_esp + 0x70u);
	eax = MEM32(g_esp + 0xACu);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
	t30 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t30;
	MEM32(g_esp + 0x70u) = g_esp + 0x84u;
	MEM32(g_esp + 0x90u) = g_esp + 0x3Cu;
	ebx_2 = MEM32(g_esp + 0x90u);
	ecx = MEM32(g_esp + 0x70u);
	eax = MEM32(g_esp + 0xB0u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
	t31 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t31;
	MEM32(esi_2 + 0xCu) = edx;
	MEM32(edi_2 + 0xCu) = edx;
	edx = MEM32(g_esp + 0x38u);
	MEM32(esi_2 + 0x10u) = edx;
	MEM32(edi_2 + 0x10u) = edx;
	MEM32(esi_2 + 0x14u) = 0x3F800000u;
	esi_2 = MEM32(g_esp + 0x48u);
	ecx = g_esp + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	esi_2 += 2u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 * 2u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	MEM32(edi_2 + 0x14u) = 0x3F800000u;
	MEM32(g_esp + 0x54u) = esi_2;
	slot = MEM32(g_esp);
	vertex_count = MEM32(g_esp + 4u);
	start_out = MEM32(g_esp + 8u);
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	edx = (esi_2 * 3u) << 3;
	ecx = g_esp + 0x14Cu;
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0x70u) = eax;
	MEM32(g_esp + 0xC4u) = edx;
	MEM32(g_esp + 0x90u) = ecx;
	x86_rep_movs32(MEM32(g_esp + 0x70u), MEM32(g_esp + 0x90u), MEM32(g_esp + 0xC4u) >> 2);
	MEM32(g_esp + 0xC4u) = edx;
	MEM32(g_esp + 0x90u) = g_esp + 0x1940u;
	MEM32(g_esp + 0x70u) = eax + edx;
	edi_2 = MEM32(g_esp + 0x70u);
	ecx = MEM32(g_esp + 0xC4u) >> 2;
	x86_rep_movs32(edi_2, MEM32(g_esp + 0x90u), ecx);
	edi_2 += ecx * 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	DoNothing();
	esi_2 = MEM32(ebp_2 + 8u);
	edx = MEM32(g_esp + 0xC0u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx + 0xBCu;
	material = MEM32(g_esp);
	camera = MEM32(g_esp + 4u);
	RenderMaterialBind(material, camera, &ignored, &ignored_2, &ebx_2, &ebp_2, &esi_2, &edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	lights = MEM32(g_esp);
	more_lights = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	LightEnableFromObjectLists(lights, more_lights, count);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	matrix = MEM32(g_esp);
	TransformSetOrDefault(matrix);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	matrix = MEM32(g_esp);
	WorldTransformSet(matrix);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	slot = MEM32(g_esp);
	VertexBufferSetStream(slot);
	g_esp = g_esp + 0x24u;
	if (vcRenderStates(147) != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		vcRenderStates(147) = 0u;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00147429u, 0);
		g_esp = g_esp + 4u;
	}
	edi_2 = MEM32(g_esp + 0x48u);
	eax = MEM32(g_esp + 0x34u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 6u;
	x86_call(D3DDevice_DrawVertices, 0x0014743Au, 0);
	g_esp = g_esp + 0xCu;
	ecx = MEM32(g_esp + 0x34u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx + edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 6u;
	x86_call(D3DDevice_DrawVertices, 0x00147449u, 0);
	eax = 0x901u;
	g_esp = g_esp + 0xCu;
	if (vcRenderStates(147) != 0x901u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00147463u, 0);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x150u;
	matrix = MEM32(g_esp);
	eax = WorldTransformSet(matrix);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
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
	g_edx = vcGeometryTrail_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcGeometryTrailDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcGeometryTrailDraw(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
