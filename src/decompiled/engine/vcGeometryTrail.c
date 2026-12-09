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
	uint32_t eax = 0, esi = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013BE8Du, 2, 1u, 0x134u);
	eax = g_eax;
	esi = eax;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0x11Cu) = 0x40000000u;
	MEM32(esi + 0x118u) = 0xFFFFFFu;
	vcSceneObjectInit(saved_handle, esi, 0x12u);
	return esi;
}

/* The vcGeometryTrail class destroy: lets go of the object it refers to (+0xBC), frees its points
   (+0x10C), takes it out of the scene and frees it. */
uint32_t vcGeometryTrail_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, vc_geometry_trail = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_geometry_trail = object;
	vcObjectRelease(vcGeometryTrail_material(vc_geometry_trail));
	g_edx = edx;
	x86_call(crt_free, 0x0013BEEDu, 1, vcGeometryTrail_points(vc_geometry_trail));
	edx_2 = saved_handle;
	vcSceneObjectRemove(edx_2, vc_geometry_trail);
	g_edx = edx_2;
	x86_call(crt_free, 0x0013BEFEu, 1, vc_geometry_trail);
	eax = g_eax;
	return eax;
}

/* The vcGeometryTrail size in bytes: 0x14C and 24 for each of its points (+0x104), plus the size of the
   object it refers to when asked with the children. */
uint32_t vcGeometryTrail_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, esi = 0, vc_geometry_trail = 0, with_children_2 = 0;

	vc_geometry_trail = object;
	with_children_2 = with_children;
	esi = vcGeometryTrail_point_count(vc_geometry_trail) * 3u * 8u + 0x14Cu;
	if (with_children_2 == 0u)
		return esi;
	eax = vcObjectGetSize(vcGeometryTrail_material(vc_geometry_trail), with_children_2);
	eax += esi;
	return eax;
}

/* The vcGeometryTrail class per-frame update (its in_use callback, given the time): when TrailConstants
   gap has passed it adds a point where the trail end has moved more than its minimum distance from the
   last, ages the others and drops those whose time is up, and widens its box to hold them. Hands back 1,
   or 0 at once if it is out of the scene (flag 4). */
uint32_t vcGeometryTrail_InUse(uint32_t handle, uint32_t time)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, time_2 = 0;
	uint32_t stack = 0;
	float stack_200000 = 0;
	uint8_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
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
	if ((MEM8(esi + 0x90u) & 4u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	time_2 = time;
	ebp = time_2 - MEM32(esi + 0x114u);
	if (ebp < MEM32(esi + 0xECu))
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	MEM32(frame + 0xCu) = 0x7F7FFFFFu;
	MEM32(frame + 0x10u) = 0x7F7FFFFFu;
	MEM32(frame + 0x14u) = 0x7F7FFFFFu;
	MEM32(frame + 0x18u) = 0xFF7FFFFFu;
	MEM32(frame + 0x1Cu) = 0xFF7FFFFFu;
	MEM32(frame + 0x20u) = 0xFF7FFFFFu;
	t1 = MEM8(esi + 0xE0u) & 1u;
	MEM32(esi + 0x114u) = time_2;
	if (t1 == 0u)
	{
		ebx = esi + 0x24u;
		f0_2 = VectorDistance(ebx, MEM32(esi + 0x110u));
		if (f0_2 > FLOAT_AT(esi + 0xF4u))
		{
			edi = MEM32(MEM32(esi + 0x110u) + 0x10u);
			MEM32(edi) = MEM32(ebx);
			MEM32(edi + 4u) = MEM32(esi + 0x28u);
			MEM32(edi + 8u) = MEM32(esi + 0x2Cu);
			BoxAddPoint(eax, edi, frame + 0xCu);
			MEM32(edi + 0xCu) = MEM32(esi + 0xE4u);
			MEM32(esi + 0x110u) = edi;
		}
	}
	else
	{
		edx = time_2 - MEM32(esi + 0x124u);
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		if (x87_round(1.0 / FLOAT_AT(esi + 0x120u)) < x87_round(f0 * 0.001f))
		{
			edi = MEM32(MEM32(esi + 0x110u) + 0x10u);
			MEM32(edi) = MEM32(esi + 0x24u);
			MEM32(edi + 4u) = MEM32(esi + 0x28u);
			MEM32(edi + 8u) = MEM32(esi + 0x2Cu);
			BoxAddPoint(eax, edi, frame + 0xCu);
			MEM32(edi + 0xCu) = MEM32(esi + 0xE4u);
			MEM32(esi + 0x124u) = time_2;
			MEM32(esi + 0x110u) = edi;
		}
	}
	if ((MEM8(esi + 0xE0u) & 1u) != 0u)
	{
		f0 = (double)(int32_t)ebp;
		if ((int32_t)ebp < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		stack_200000 = (float)x87_round(f0 * 0.001f);
		ebx = esi + 0x128u;
		eax = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * stack_200000);
		t2 = x87_round(FLOAT_AT(ebx + 8u) * stack_200000);
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack_200000);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		eax = MEM32(esi + 0x110u);
		edx = MEM32(eax + 0x14u);
		if (edx != eax)
		{
			stack = frame;
			do
			{
				ebx = edx;
				ecx = stack;
				eax = edx;
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t3;
				edx = MEM32(edx + 0x14u);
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
				MEM32(esi + 0x108u) = MEM32(esi + 0x108u) + 1u;
				BoxAddPoint(eax, edi, frame + 0xCu);
			}
			else
				MEM32(edi + 0xCu) = ebx;
			edi = MEM32(edi + 0x14u);
		} while ((int32_t)ebx < (int32_t)MEM32(edi + 0xCu));
	}
	BoxAddPoint(eax, MEM32(esi + 0x110u), frame + 0xCu);
	edi = esi + 0x24u;
	BoundingBoxTransformToLocal(esi + 0x60u, frame + 0xCu, esi, edi);
	SceneObjectInsertBoundsAndHitBounds(esi, esi, edi, &ignored, &ignored_2);
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Queues a vcGeometryTrail for drawing: when it has geometry (+0x108) and is not behind the view planes,
   appends a draw slot of 0x5C bytes with its handle and the trail's draw function (0x1465B0). */
uint32_t vcGeometryTrailQueueDraw(uint32_t edx, uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t zero = 0;
	uint32_t camera_2 = 0, draw_record = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, handle_2 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	handle_2 = handle;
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
		draw_record = ArrayAppendSlot(edx, camera_2, 1u);
		DrawRecord_draw(draw_record) = vcGeometryTrailDraw_VA;
		DrawRecord_object(draw_record) = handle_2;
		MEM32(draw_record + 0x48u) = 0u;
		DrawRecord_sort_order(draw_record) = 0x32;
		DrawRecord_sort_handle(draw_record) = MEM32(esi + 0xBCu);
		MEM32(draw_record + 0x54u) = ebx;
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	PlaneSetTransformInverse(frame, camera_2 + 0x90u, esi, esi + 0x24u);
	edx = frame;
	BoxClassifyAgainstPlanes(edx, esi + 0x60u, &draw_record, &edx);
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	zero = draw_record - 2u == 0u;
	ebx = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	draw_record = ArrayAppendSlot(edx, camera_2, 1u);
	DrawRecord_draw(draw_record) = vcGeometryTrailDraw_VA;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
	g_edx = edx;
	x86_call(crt_free, 0x0013C38Du, 1, edx);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013C395u, 2, edi, 0x18u);
	eax = g_eax;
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
	uint32_t count = 0, eax = 0, ecx = 0, esi = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		eax = vcGameTime;
		count = MEM32(esi + 0x104u);
		MEM32(esi + 0x114u) = eax;
		MEM32(esi + 0x124u) = eax;
		vcGeometryTrailSetPointCount(handle_2, count);
		MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
		MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
		MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
		MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
		vcObjectReleaseLater(handle_2, 0u);
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		eax = vcGameTime;
		count = MEM32(esi + 0x104u);
		MEM32(esi + 0x114u) = eax;
		MEM32(esi + 0x124u) = eax;
		vcGeometryTrailSetPointCount(handle_2, count);
		MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
		MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
		MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
		MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
		vcObjectReleaseLater(handle_2, 0u);
		return;
	}
	ecx = vcClassByType(handle_2 >> 16);
	vcObjectCacheHandle = handle_2;
	esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	vcObjectCacheData = esi;
	eax = vcGameTime;
	count = MEM32(esi + 0x104u);
	MEM32(esi + 0x114u) = eax;
	MEM32(esi + 0x124u) = eax;
	vcGeometryTrailSetPointCount(handle_2, count);
	MEM32(MEM32(esi + 0x110u)) = MEM32(esi + 0x24u);
	MEM32(MEM32(esi + 0x110u) + 4u) = MEM32(esi + 0x28u);
	MEM32(MEM32(esi + 0x110u) + 8u) = MEM32(esi + 0x2Cu);
	MEM32(MEM32(esi + 0x110u) + 0xCu) = MEM32(esi + 0xE4u);
	vcObjectReleaseLater(handle_2, 0u);
}

/* Sets the material a trail draws with (vcGeometryTrail.material), moving the references. */
uint32_t vcGeometryTrailSetMaterial(uint32_t ecx, uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, object_handle_2 = 0;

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
	vcObjectAddRef(object_handle_2);
	vcObjectRelease(MEM32(esi + 0xBCu));
	MEM32(esi + 0xBCu) = object_handle_2;
	return ecx;
}

/* The vcGeometryTrail class copy: fills the new trail from the given one (0x4D words) with no points,
   points it at the same object (vcGeometryTrailSetMaterial), gives it room for the same number of points
   (vcGeometryTrailSetPointCount) and copies the scene object part. */
uint32_t vcGeometryTrail_Copy(uint32_t handle, uint32_t source)
{
	uint32_t ebx = 0, ecx = 0, edx = 0, handle_2 = 0, vc_geometry_trail = 0, vc_geometry_trail_3 = 0;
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
	vcGeometryTrailSetMaterial(ecx, handle_2, vcGeometryTrail_material(vc_geometry_trail));
	vc_geometry_trail_3 = saved_source;
	vcGeometryTrailSetPointCount(handle_2, vcGeometryTrail_point_count(vc_geometry_trail_3));
	vcSceneObjectCopy(handle_2, vc_geometry_trail_3);
	return ebx;
}

/* Registers the vcGeometryTrail class (type 0xD, file tag gt, room for 0x100 trails) with its callbacks,
   and its object type for the scene with vcGeometryTrailQueueDraw as its draw. */
uint32_t vcGeometryTrail_Register(void)
{
	uint16_t ecx_2 = 0;
	uint32_t ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	edx = MEM32(VcGeometryTrailText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	ecx = MEM32(VcGeometryTrailText_VA + 0x4u);
	MEM32(frame + 0x30u) = 0u;
	MEM32(frame + 4u) = MEM32(VcGeometryTrailText_VA);
	MEM32(frame + 0x10u) = MEM32(VcGeometryTrailText_VA + 0xCu);
	MEM32(frame + 8u) = ecx;
	ecx_2 = MEM16(vcGeometryTrailFileTag_VA);
	MEM32(frame + 0xCu) = edx;
	edx = (edx & ~0xFFu) | MEM8(vcGeometryTrailFileTag_VA + 0x2u);
	MEM32(frame + 0x3Cu) = MultiSubObjectCollectChanged_VA;
	MEM32(frame + 0x54u) = vcGeometryTrail_GetSize_VA;
	MEM32(frame + 0x34u) = vcGeometryTrail_Create_VA;
	MEM32(frame + 0x4Cu) = vcGeometryTrail_Copy_VA;
	MEM32(frame + 0x38u) = vcGeometryTrail_Destroy_VA;
	MEM32(frame + 0x40u) = vcDefault_ReturnOne_VA;
	MEM32(frame + 0x50u) = vcGeometryTrail_InUse_VA;
	MEM32(frame) = 0xDu;
	MEM16(frame + 0x24u) = ecx_2;
	MEM8(frame + 0x26u) = edx;
	MEM32(frame + 0x28u) = 1u;
	vcRegisterClass(frame, 0x100u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	MEM32(frame + 0x7Cu) = ObjectCacheGetData_VA;
	MEM32(frame + 0x64u) = vcGeometryTrailQueueDraw_VA;
	MEM32(frame + 0x6Cu) = 0u;
	vcSceneObjectRegisterType(0xDu, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* The draw function vcGeometryTrailQueueDraw puts in a vcGeometryTrail's draw slot. */
uint32_t vcGeometryTrailDraw(uint32_t arg0, uint32_t arg1)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_arg0 = 0;
	uint32_t t26 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0;

	g_esp = g_esp - 0x3110u;
	frame = g_esp;
	saved_arg0 = arg0;
	eax = MEM32(arg1 + 0x40u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x88u) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(frame + 0x88u) = eax;
		}
		esi = MEM32(frame + 0x88u);
	}
	else
	{
		esi = vcObjectCacheData;
		MEM32(frame + 0x88u) = esi;
	}
	edi = MEM32(esi + 0x110u);
	edx = MEM32(esi + 0x108u);
	MEM32(frame + 0x78u) = frame + 0x10Cu;
	eax = MEM32(esi + 0xF8u);
	MEM32(frame + 0x80u) = edi;
	MEM32(frame + 0x8Cu) = edx;
	MEM32(frame + 0x7Cu) = frame + 0x190Cu;
	if (eax == 0u)
		MEM32(frame + 0x84u) = 0x437F0000u;
	else
	{
		MEM32(frame + 0x40u) = frame + 0x30u;
		ebx = arg0;
		ecx = MEM32(frame + 0x80u);
		eax = MEM32(frame + 0x40u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		eax = frame + 0x30u;
		f0 = Vector3Length(eax);
		MEMF(frame + 0x14u) = (float)f0;
		t2 = FLOAT_AT(esi + 0xFCu);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 < t2)
		{
			g_esp = g_esp + 0x3110u;
			return eax;
		}
		if (FLOAT_AT(frame + 0x14u) > FLOAT_AT(esi + 0x100u))
			MEM32(frame + 0x84u) = 0x437F0000u;
		else
			MEMF(frame + 0x84u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(frame + 0x14u) - FLOAT_AT(esi + 0xFCu)) / x87_round(FLOAT_AT(esi + 0x100u) - FLOAT_AT(esi + 0xFCu))) * 255.0);
	}
	eax = x87_ftol(FLOAT_AT(frame + 0x84u)) << 24;
	MEM32(frame + 0xA4u) = eax;
	if ((int32_t)MEM32(frame + 0x8Cu) < 1)
	{
		g_esp = g_esp + 0x3110u;
		return eax;
	}
	eax = MEM32(esi + 0xE8u);
	MEM32(frame + 0x3Cu) = eax;
	f0_2 = (double)(int32_t)MEM32(frame + 0x3Cu);
	MEM32(frame + 0xACu) = eax;
	if ((int32_t)eax < 0)
		f0_2 = x87_round(f0_2 + 4.2949673e+09f);
	f0_2 = x87_round(FLOAT_AT(frame + 0x84u) / f0_2);
	edx = MEM32(esi + 0xE4u);
	MEM32(frame + 0x98u) = MEM32(esi + 0xF0u);
	MEMF(frame + 0xB0u) = (float)f0_2;
	f0_2 = (double)(int32_t)MEM32(esi + 0xE4u);
	if ((int32_t)edx < 0)
		f0_2 = x87_round(f0_2 + 4.2949673e+09f);
	MEM32(edi) = MEM32(esi + 0x24u);
	MEM32(edi + 4u) = MEM32(esi + 0x28u);
	MEM32(edi + 8u) = MEM32(esi + 0x2Cu);
	MEM32(frame + 0x40u) = frame + 0x24u;
	MEMF(frame + 0xB4u) = (float)x87_round(1.0 / f0_2);
	ebx = MEM32(frame + 0x80u);
	ecx = saved_arg0;
	eax = MEM32(frame + 0x40u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	eax = saved_arg0 + 0xCu;
	MEM32(frame + 0x94u) = eax;
	Matrix3x3MultiplyVectorTransposed(frame + 8u, eax, frame + 0x24u, &ignored, &ignored_2);
	edi = MEM32(edi + 0x14u);
	MEM32(frame + 0x80u) = edi;
	MEM32(frame + 0x40u) = frame + 0x24u;
	ebx = MEM32(frame + 0x80u);
	ecx = saved_arg0;
	eax = MEM32(frame + 0x40u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	Matrix3x3MultiplyVectorTransposed(frame + 0x18u, MEM32(frame + 0x94u), frame + 0x24u, &ignored, &ignored_2);
	MEMF(frame + 0x44u) = (float)x87_round(FLOAT_AT(frame + 0xCu) - FLOAT_AT(frame + 0x1Cu));
	f0_2 = FLOAT_AT(frame + 0x10u);
	MEM32(frame + 0x54u) = 0u;
	f0_2 = x87_round(f0_2 - FLOAT_AT(frame + 0x20u));
	MEM32(frame + 0x4Cu) = 0u;
	MEM32(frame + 0x40u) = frame + 0x44u;
	MEM32(frame + 0x14u) = frame + 0x44u;
	MEMF(frame + 0x50u) = (float)f0_2;
	MEMF(frame + 0x48u) = (float)x87_round(FLOAT_AT(frame + 0x20u) - FLOAT_AT(frame + 0x10u));
	MEMF(frame + 0x58u) = (float)x87_round(FLOAT_AT(frame + 0x18u) - FLOAT_AT(frame + 8u));
	ebx = MEM32(frame + 0x14u);
	ecx = MEM32(frame + 0x40u);
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(frame + 4u) = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0_2 = x87_round(sqrt(FLOAT_AT(frame + 4u)));
	if (f0_2 > 0.0001f)
	{
		f1 = x87_round(FLOAT_AT(frame + 0x98u) / f0_2);
		MEM32(frame + 4u) = frame + 0x44u;
		MEM32(frame + 0x14u) = frame + 0x44u;
		MEMF(frame + 0x40u) = (float)f1;
		ebx = MEM32(frame + 4u);
		eax = MEM32(frame + 0x14u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x40u));
		t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x40u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x40u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t6;
	}
	MEM32(frame + 0x40u) = frame + 0x50u;
	MEM32(frame + 0x14u) = frame + 0x50u;
	ebx = MEM32(frame + 0x14u);
	ecx = MEM32(frame + 0x40u);
	t7 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(frame + 4u) = (float)x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0_2 = x87_round(sqrt(FLOAT_AT(frame + 4u)));
	if (f0_2 > 0.0001f)
	{
		f1 = x87_round(FLOAT_AT(frame + 0x98u) / f0_2);
		MEM32(frame + 4u) = frame + 0x50u;
		MEM32(frame + 0x14u) = frame + 0x50u;
		MEMF(frame + 0x40u) = (float)f1;
		ebx = MEM32(frame + 4u);
		eax = MEM32(frame + 0x14u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x40u));
		t8 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x40u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x40u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t8;
	}
	eax = ColorGetPackedVertexColor();
	ColorAveragePacked(MEM32(esi + 0x118u), eax, &eax, &ignored_2, &ignored_3);
	ecx = MEM32(frame + 0xACu);
	esi = eax;
	eax = MEM32(edi + 0xCu);
	MEM32(frame + 0x40u) = esi;
	if (ecx <= eax)
		edx = MEM32(frame + 0xA4u);
	else
	{
		ecx -= eax;
		MEM32(frame + 0x3Cu) = ecx;
		f0_2 = (double)(int32_t)MEM32(frame + 0x3Cu);
		if ((int32_t)ecx < 0)
			f0_2 = x87_round(f0_2 + 4.2949673e+09f);
		edx = x87_ftol(x87_round(FLOAT_AT(frame + 0x84u) - x87_round(f0_2 * FLOAT_AT(frame + 0xB0u)))) << 24;
	}
	edx |= esi;
	MEM32(frame + 0x14u) = frame + 0x44u;
	MEM32(frame + 4u) = frame + 8u;
	ebx = MEM32(frame + 4u);
	ecx = MEM32(frame + 0x14u);
	eax = MEM32(frame + 0x78u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t9 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t9;
	MEM32(frame + 0x14u) = frame + 0x50u;
	MEM32(frame + 4u) = frame + 8u;
	ebx = MEM32(frame + 4u);
	ecx = MEM32(frame + 0x14u);
	eax = MEM32(frame + 0x7Cu);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t10 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t10;
	esi = frame + 0x124u;
	edi = frame + 0x1924u;
	MEM32(frame + 0x118u) = edx;
	MEM32(frame + 0x1918u) = edx;
	MEM32(frame + 0x11Cu) = 0u;
	MEM32(frame + 0x191Cu) = 0u;
	MEM32(frame + 0x120u) = 0u;
	MEM32(frame + 0x1920u) = 0u;
	MEM32(frame + 0x78u) = esi;
	MEM32(frame + 0x7Cu) = edi;
	MEM32(frame + 0x14u) = frame + 0x44u;
	MEM32(frame + 4u) = frame + 8u;
	ebx = MEM32(frame + 4u);
	ecx = MEM32(frame + 0x14u);
	eax = MEM32(frame + 0x78u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t11 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t11;
	MEM32(frame + 0x14u) = frame + 0x50u;
	MEM32(frame + 4u) = frame + 8u;
	ebx = MEM32(frame + 4u);
	ecx = MEM32(frame + 0x14u);
	eax = MEM32(frame + 0x7Cu);
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t12 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t12;
	ecx = MEM32(frame + 0x44u);
	MEM32(frame + 0xFCu) = MEM32(frame + 0x50u);
	eax = MEM32(frame + 0x1Cu);
	MEM32(frame + 0x130u) = edx;
	MEM32(frame + 0x1930u) = edx;
	edx = MEM32(frame + 0x48u);
	MEM32(frame + 0xF0u) = ecx;
	ecx = MEM32(frame + 0x58u);
	MEM32(frame + 0xCu) = eax;
	eax = MEM32(frame + 0x8Cu);
	MEM32(frame + 0xF4u) = edx;
	edx = MEM32(frame + 0x18u);
	MEM32(frame + 0x104u) = ecx;
	ecx = MEM32(frame + 0x20u);
	MEM32(frame + 0x134u) = 0u;
	MEM32(frame + 0x1934u) = 0u;
	MEM32(frame + 0x138u) = 0x3F800000u;
	MEM32(frame + 0x1938u) = 0x3F800000u;
	MEM32(frame + 0x14u) = 2u;
	MEM32(frame + 8u) = edx;
	MEM32(frame + 0x10u) = ecx;
	MEM32(frame + 4u) = 0x3F800000u;
	if ((int32_t)eax > 1)
	{
		MEM32(frame + 0x108u) = frame + 0x24u;
		MEM32(frame + 0xC0u) = MEM32(frame + 0x94u);
		MEM32(frame + 0xB8u) = frame + 0x24u;
		MEM32(frame + 0xC8u) = frame + 0x18u;
		MEM32(frame + 0xD0u) = frame + 0x60u;
		MEM32(frame + 0xD8u) = frame + 0x60u;
		MEM32(frame + 0xE4u) = frame + 0x6Cu;
		MEM32(frame + 0xD4u) = frame + 0x6Cu;
		MEM32(frame + 0xBCu) = frame + 0x44u;
		MEM32(frame + 0xDCu) = frame + 8u;
		MEM32(frame + 0xC4u) = frame + 0x50u;
		MEM32(frame + 0xECu) = frame + 8u;
		MEM32(frame + 0xCCu) = frame + 0x44u;
		MEM32(frame + 0x90u) = frame + 8u;
		MEM32(frame + 0x5Cu) = frame + 0x50u;
		eax--;
		MEM32(frame + 0x3Cu) = frame + 8u;
		MEM32(frame + 0x8Cu) = eax;
		MEM32(frame + 0x14u) = eax * 2u + 2u;
		do
		{
			edx = MEM32(MEM32(frame + 0x80u) + 0x14u);
			f0_2 = (double)(int32_t)MEM32(edx + 0xCu);
			ecx = MEM32(frame + 0x88u);
			MEM32(frame + 0x80u) = edx;
			MEMF(frame + 0x94u) = (float)x87_round(x87_round(2.0 - x87_round(f0_2 * FLOAT_AT(frame + 0xB4u))) * FLOAT_AT(ecx + 0x11Cu));
			ebx = MEM32(frame + 0x80u);
			ecx = saved_arg0;
			eax = MEM32(frame + 0x108u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t13 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t13;
			eax = MEM32(frame + 0xC8u);
			ebx = MEM32(frame + 0xC0u);
			ecx = MEM32(frame + 0xB8u);
			t14 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
			t15 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
			t16 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
			t17 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t17;
			f0_2 = x87_round(FLOAT_AT(frame + 0xCu) - FLOAT_AT(frame + 0x1Cu));
			MEM32(frame + 0x70u) = 0u;
			MEM32(frame + 0x68u) = 0u;
			MEMF(frame + 0x60u) = (float)f0_2;
			MEMF(frame + 0x6Cu) = (float)x87_round(FLOAT_AT(frame + 0x10u) - FLOAT_AT(frame + 0x20u));
			MEMF(frame + 0x64u) = (float)x87_round(FLOAT_AT(frame + 0x20u) - FLOAT_AT(frame + 0x10u));
			MEMF(frame + 0x74u) = (float)x87_round(FLOAT_AT(frame + 0x18u) - FLOAT_AT(frame + 8u));
			ebx = MEM32(frame + 0xD8u);
			ecx = MEM32(frame + 0xD0u);
			t18 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(frame + 0xE0u) = (float)x87_round(t18 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0_2 = x87_round(sqrt(FLOAT_AT(frame + 0xE0u)));
			if (f0_2 > 0.0001f)
			{
				f1 = x87_round(FLOAT_AT(frame + 0x94u) / f0_2);
				MEM32(frame + 0x9Cu) = frame + 0x60u;
				MEM32(frame + 0xA8u) = frame + 0x60u;
				MEMF(frame + 0xA0u) = (float)x87_round(f1 * FLOAT_AT(frame + 0x98u));
				ebx = MEM32(frame + 0x9Cu);
				eax = MEM32(frame + 0xA8u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0xA0u));
				t19 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0xA0u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0xA0u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t19;
			}
			ebx = MEM32(frame + 0xD4u);
			ecx = MEM32(frame + 0xE4u);
			t20 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(frame + 0xE8u) = (float)x87_round(t20 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0_2 = x87_round(sqrt(FLOAT_AT(frame + 0xE8u)));
			if (f0_2 > 0.0001f)
			{
				f1 = x87_round(FLOAT_AT(frame + 0x94u) / f0_2);
				MEM32(frame + 0xA0u) = frame + 0x6Cu;
				MEM32(frame + 0xA8u) = frame + 0x6Cu;
				MEMF(frame + 0x9Cu) = (float)x87_round(f1 * FLOAT_AT(frame + 0x98u));
				ebx = MEM32(frame + 0xA0u);
				eax = MEM32(frame + 0xA8u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x9Cu));
				t21 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x9Cu));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x9Cu));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t21;
			}
			ecx = MEM32(frame + 0xACu);
			f0_2 = x87_round(FLOAT_AT(frame + 0x60u) + FLOAT_AT(frame + 0xF0u));
			MEM32(frame + 0x4Cu) = 0u;
			MEM32(frame + 0x54u) = 0u;
			MEMF(frame + 0x44u) = (float)x87_round(f0_2 * 0.5);
			MEMF(frame + 0x48u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x64u) + FLOAT_AT(frame + 0xF4u)) * 0.5);
			MEMF(frame + 0x50u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x6Cu) + FLOAT_AT(frame + 0xFCu)) * 0.5);
			MEMF(frame + 0x58u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x74u) + FLOAT_AT(frame + 0x104u)) * 0.5);
			eax = MEM32(edx + 0xCu);
			if (ecx <= eax)
				edx = MEM32(frame + 0xA4u);
			else
			{
				ecx -= eax;
				MEM32(frame + 0x9Cu) = ecx;
				f0_2 = (double)(int32_t)MEM32(frame + 0x9Cu);
				if ((int32_t)ecx < 0)
					f0_2 = x87_round(f0_2 + 4.2949673e+09f);
				edx = x87_ftol(x87_round(FLOAT_AT(frame + 0x84u) - x87_round(f0_2 * FLOAT_AT(frame + 0xB0u)))) << 24;
			}
			edi += 0x18u;
			edx |= MEM32(frame + 0x40u);
			esi += 0x18u;
			MEM32(frame + 0x78u) = esi;
			MEM32(frame + 0x7Cu) = edi;
			ebx = MEM32(frame + 0xDCu);
			ecx = MEM32(frame + 0xBCu);
			eax = MEM32(frame + 0x78u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t22 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t22;
			ebx = MEM32(frame + 0xECu);
			ecx = MEM32(frame + 0xC4u);
			eax = MEM32(frame + 0x7Cu);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t23 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t23;
			eax = MEM32(frame + 4u);
			MEM32(esi + 0xCu) = edx;
			MEM32(edi + 0xCu) = edx;
			MEM32(esi + 0x10u) = eax;
			MEM32(edi + 0x10u) = eax;
			MEM32(esi + 0x14u) = 0u;
			MEM32(edi + 0x14u) = 0u;
			edi += 0x18u;
			esi += 0x18u;
			MEM32(frame + 0x78u) = esi;
			MEM32(frame + 0x7Cu) = edi;
			ebx = MEM32(frame + 0x90u);
			ecx = MEM32(frame + 0xCCu);
			eax = MEM32(frame + 0x78u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t24 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t24;
			ebx = MEM32(frame + 0x3Cu);
			ecx = MEM32(frame + 0x5Cu);
			eax = MEM32(frame + 0x7Cu);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t25 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t25;
			ecx = MEM32(frame + 0x60u);
			f0_2 = x87_round(FLOAT_AT(frame + 4u) + 1.0);
			MEM32(esi + 0xCu) = edx;
			MEM32(edi + 0xCu) = edx;
			edx = MEM32(frame + 4u);
			MEMF(frame + 4u) = (float)f0_2;
			eax = edx;
			MEM32(esi + 0x10u) = edx;
			edx = MEM32(frame + 0x64u);
			MEM32(edi + 0x10u) = eax;
			MEM32(esi + 0x14u) = 0x3F800000u;
			MEM32(edi + 0x14u) = 0x3F800000u;
			MEM32(frame + 0xFCu) = MEM32(frame + 0x6Cu);
			eax = MEM32(frame + 0x1Cu);
			MEM32(frame + 0xF0u) = ecx;
			ecx = MEM32(frame + 0x74u);
			MEM32(frame + 0xCu) = eax;
			eax = MEM32(frame + 0x8Cu);
			MEM32(frame + 0xF4u) = edx;
			edx = MEM32(frame + 0x18u);
			MEM32(frame + 0x104u) = ecx;
			ecx = MEM32(frame + 0x20u);
			t26 = eax;
			MEM32(frame + 8u) = edx;
			MEM32(frame + 0x10u) = ecx;
			MEM32(frame + 0x8Cu) = t26 - 1u;
		} while (t26 != 1u);
	}
	ecx = MEM32(MEM32(frame + 0x80u) + 0xCu);
	eax = MEM32(frame + 0xACu);
	if (eax <= ecx)
		edx = MEM32(frame + 0xA4u);
	else
	{
		eax -= ecx;
		MEM32(frame + 0x3Cu) = eax;
		f0_2 = (double)(int32_t)MEM32(frame + 0x3Cu);
		if ((int32_t)eax < 0)
			f0_2 = x87_round(f0_2 + 4.2949673e+09f);
		edx = x87_ftol(x87_round(FLOAT_AT(frame + 0x84u) - x87_round(f0_2 * FLOAT_AT(frame + 0xB0u)))) << 24;
	}
	edx |= MEM32(frame + 0x40u);
	edi += 0x18u;
	esi += 0x18u;
	MEM32(frame + 0x78u) = esi;
	MEM32(frame + 0x7Cu) = edi;
	MEM32(frame + 0x3Cu) = frame + 0x44u;
	MEM32(frame + 0x5Cu) = frame + 8u;
	ebx = MEM32(frame + 0x5Cu);
	ecx = MEM32(frame + 0x3Cu);
	eax = MEM32(frame + 0x78u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t27 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t27;
	MEM32(frame + 0x3Cu) = frame + 0x50u;
	MEM32(frame + 0x5Cu) = frame + 8u;
	ebx = MEM32(frame + 0x5Cu);
	ecx = MEM32(frame + 0x3Cu);
	eax = MEM32(frame + 0x7Cu);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t28 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t28;
	eax = MEM32(frame + 4u);
	MEM32(esi + 0xCu) = edx;
	MEM32(edi + 0xCu) = edx;
	MEM32(esi + 0x10u) = eax;
	MEM32(edi + 0x10u) = eax;
	MEM32(esi + 0x14u) = 0u;
	MEM32(edi + 0x14u) = 0u;
	edi += 0x18u;
	esi += 0x18u;
	MEM32(frame + 0x78u) = esi;
	MEM32(frame + 0x7Cu) = edi;
	MEM32(frame + 0x3Cu) = frame + 0x44u;
	MEM32(frame + 0x5Cu) = frame + 8u;
	ebx = MEM32(frame + 0x5Cu);
	ecx = MEM32(frame + 0x3Cu);
	eax = MEM32(frame + 0x78u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t29 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t29;
	MEM32(frame + 0x3Cu) = frame + 0x50u;
	MEM32(frame + 0x5Cu) = frame + 8u;
	ebx = MEM32(frame + 0x5Cu);
	ecx = MEM32(frame + 0x3Cu);
	eax = MEM32(frame + 0x7Cu);
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t30 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t30;
	MEM32(esi + 0xCu) = edx;
	MEM32(edi + 0xCu) = edx;
	edx = MEM32(frame + 4u);
	MEM32(esi + 0x10u) = edx;
	MEM32(edi + 0x10u) = edx;
	MEM32(esi + 0x14u) = 0x3F800000u;
	esi = MEM32(frame + 0x14u) + 2u;
	MEM32(edi + 0x14u) = 0x3F800000u;
	MEM32(frame + 0x14u) = esi;
	eax = VertexBufferLockSpace(2u, esi * 2u, frame);
	edx = (esi * 3u) << 3;
	MEM32(frame + 0x3Cu) = eax;
	MEM32(frame + 0x90u) = edx;
	MEM32(frame + 0x5Cu) = frame + 0x10Cu;
	x86_rep_movs32(MEM32(frame + 0x3Cu), MEM32(frame + 0x5Cu), MEM32(frame + 0x90u) >> 2);
	MEM32(frame + 0x90u) = edx;
	MEM32(frame + 0x5Cu) = frame + 0x190Cu;
	MEM32(frame + 0x3Cu) = eax + edx;
	x86_rep_movs32(MEM32(frame + 0x3Cu), MEM32(frame + 0x5Cu), MEM32(frame + 0x90u) >> 2);
	DoNothing();
	esi = saved_arg0;
	RenderMaterialBind(MEM32(frame + 0x88u) + 0xBCu, esi, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSetOrDefault(0u);
	WorldTransformSet(0u);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = 0u;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00147429u, 1, 0u);
	}
	edi = MEM32(frame + 0x14u);
	x86_call(D3DDevice_DrawVertices, 0x0014743Au, 3, 6u, MEM32(frame), edi);
	x86_call(D3DDevice_DrawVertices, 0x00147449u, 3, 6u, MEM32(frame) + edi, edi);
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00147463u, 1, eax);
	}
	eax = WorldTransformSet(esi + 0x150u);
	g_esp = g_esp + 0x3110u;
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
	g_eax = vcGeometryTrailDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
