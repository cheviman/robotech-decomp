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
	uint32_t trail = 0, trail_2 = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013BE8Du, 2, 1u, 0x134u);
	trail = g_eax;
	trail_2 = trail;
	vcGeometryTrail_material(trail_2) = 0u;
	vcGeometryTrail_width_scale(trail_2) = 2.0;
	vcGeometryTrail_color(trail_2) = 0xFFFFFFu;
	vcSceneObjectInit(handle_2, trail_2, 0x12u);
	return trail_2;
}

/* The vcGeometryTrail class destroy: lets go of the object it refers to (+0xBC), frees its points
   (+0x10C), takes it out of the scene and frees it. */
uint32_t vcGeometryTrail_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t object_handle = 0, result = 0, vc_geometry_trail = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_geometry_trail = object;
	vcObjectRelease(vcGeometryTrail_material(vc_geometry_trail));
	g_edx = edx;
	x86_call(crt_free, 0x0013BEEDu, 1, vcGeometryTrail_points(vc_geometry_trail));
	object_handle = handle_2;
	vcSceneObjectRemove(object_handle, vc_geometry_trail);
	g_edx = object_handle;
	x86_call(crt_free, 0x0013BEFEu, 1, vc_geometry_trail);
	result = g_eax;
	return result;
}

/* The vcGeometryTrail size in bytes: 0x14C and 24 for each of its points (+0x104), plus the size of the
   object it refers to when asked with the children. */
uint32_t vcGeometryTrail_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t own_size = 0, size = 0, vc_geometry_trail = 0, with_children_2 = 0;

	vc_geometry_trail = object;
	with_children_2 = with_children;
	own_size = vcGeometryTrail_point_count(vc_geometry_trail) * 3u * 8u + 0x14Cu;
	if (with_children_2 == 0u)
		return own_size;
	size = vcObjectGetSize(vcGeometryTrail_material(vc_geometry_trail), with_children_2);
	size += own_size;
	return size;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[6];
} vcGeometryTrail_InUse_Locals;

/* The vcGeometryTrail class per-frame update (its in_use callback, given the time): when TrailConstants
   gap has passed it adds a point where the trail end has moved more than its minimum distance from the
   last, ages the others and drops those whose time is up, and widens its box to hold them. Hands back 1,
   or 0 at once if it is out of the scene (flag 4). */
uint32_t vcGeometryTrail_InUse(uint32_t handle, uint32_t time)
{
	vcGeometryTrail_InUse_Locals *local = NULL;
	uint32_t drift = 0, drift_2 = 0, eax = 0, ebx = 0, elapsed_ms = 0, frame = 0, ignored = 0, ignored_2 = 0, newer = 0, older = 0, older_2 = 0, position = 0, position_2 = 0, since_point_ms = 0, time_2 = 0, time_left_ms = 0, vc_geometry_trail = 0, vc_trail_point = 0, velocity = 0;
	uint32_t stack = 0;
	float stack_200000 = 0;
	uint8_t t1 = 0;
	double distance = 0, f0 = 0, y = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (vcGeometryTrail_InUse_Locals *)XBOX_PTR(frame);
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			vc_geometry_trail = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			vc_geometry_trail = eax;
		}
	}
	else
		vc_geometry_trail = vcObjectCacheData;
	if ((((uint8_t)vcSceneObject_flags(vc_geometry_trail)) & 4u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	time_2 = time;
	elapsed_ms = time_2 - vcGeometryTrail_last_update(vc_geometry_trail);
	if (elapsed_ms < vcGeometryTrail_gap_ms(vc_geometry_trail))
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	local->at_C[0] = 0x7F7FFFFFu;
	local->at_C[1] = 0x7F7FFFFFu;
	local->at_C[2] = 0x7F7FFFFFu;
	local->at_C[3] = 0xFF7FFFFFu;
	local->at_C[4] = 0xFF7FFFFFu;
	local->at_C[5] = 0xFF7FFFFFu;
	t1 = ((uint8_t)vcGeometryTrail_flags(vc_geometry_trail)) & 1u;
	vcGeometryTrail_last_update(vc_geometry_trail) = time_2;
	if (t1 == 0u)
	{
		position = vc_geometry_trail + 0x24u;
		distance = VectorDistance(position, vcGeometryTrail_newest_point(vc_geometry_trail));
		if (distance > (double)vcGeometryTrail_min_distance(vc_geometry_trail))
		{
			newer = vcTrailPoint_newer(vcGeometryTrail_newest_point(vc_geometry_trail));
			Vector3_x(vcTrailPoint_position_VA(newer)) = Vector3_x(position);
			Vector3_y(vcTrailPoint_position_VA(newer)) = vcSceneObject_position(vc_geometry_trail)[1];
			Vector3_z(vcTrailPoint_position_VA(newer)) = vcSceneObject_position(vc_geometry_trail)[2];
			BoxAddPoint(eax, newer, frame + 0xCu);
			vcTrailPoint_time_left_ms(newer) = vcGeometryTrail_life_ms(vc_geometry_trail);
			vcGeometryTrail_newest_point(vc_geometry_trail) = newer;
		}
	}
	else
	{
		since_point_ms = time_2 - vcGeometryTrail_last_point_time(vc_geometry_trail);
		f0 = (double)(int32_t)since_point_ms;
		if ((int32_t)since_point_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		if (x87_round(1.0 / (double)vcGeometryTrail_points_per_second(vc_geometry_trail)) < x87_round(f0 * 0.001f))
		{
			newer = vcTrailPoint_newer(vcGeometryTrail_newest_point(vc_geometry_trail));
			Vector3_x(vcTrailPoint_position_VA(newer)) = vcSceneObject_position(vc_geometry_trail)[0];
			Vector3_y(vcTrailPoint_position_VA(newer)) = vcSceneObject_position(vc_geometry_trail)[1];
			Vector3_z(vcTrailPoint_position_VA(newer)) = vcSceneObject_position(vc_geometry_trail)[2];
			BoxAddPoint(eax, newer, frame + 0xCu);
			vcTrailPoint_time_left_ms(newer) = vcGeometryTrail_life_ms(vc_geometry_trail);
			vcGeometryTrail_last_point_time(vc_geometry_trail) = time_2;
			vcGeometryTrail_newest_point(vc_geometry_trail) = newer;
		}
	}
	if ((((uint8_t)vcGeometryTrail_flags(vc_geometry_trail)) & 1u) != 0u)
	{
		f0 = (double)(int32_t)elapsed_ms;
		if ((int32_t)elapsed_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		stack_200000 = (float)x87_round(f0 * 0.001f);
		velocity = vc_geometry_trail + 0x128u;
		drift = frame;
		y = x87_round((double)Vector3_y(velocity) * stack_200000);
		t2 = x87_round((double)Vector3_z(velocity) * stack_200000);
		Vector3_x(drift) = (float)x87_round((double)Vector3_x(velocity) * stack_200000);
		Vector3_y(drift) = (float)y;
		Vector3_z(drift) = (float)t2;
		eax = vcGeometryTrail_newest_point(vc_geometry_trail);
		older = vcTrailPoint_older(eax);
		if (older != eax)
		{
			stack = frame;
			do
			{
				vc_trail_point = older;
				drift_2 = stack;
				eax = older;
				y = x87_round((double)Vector3_y(vcTrailPoint_position_VA(vc_trail_point)) + (double)Vector3_y(drift_2));
				t3 = x87_round((double)Vector3_z(vcTrailPoint_position_VA(vc_trail_point)) + (double)Vector3_z(drift_2));
				Vector3_x(vcTrailPoint_position_VA(eax)) = (float)x87_round((double)Vector3_x(vcTrailPoint_position_VA(vc_trail_point)) + (double)Vector3_x(drift_2));
				Vector3_y(vcTrailPoint_position_VA(eax)) = (float)y;
				Vector3_z(vcTrailPoint_position_VA(eax)) = (float)t3;
				older = vcTrailPoint_older(older);
			} while (older != vcGeometryTrail_newest_point(vc_geometry_trail));
		}
	}
	older_2 = vcTrailPoint_older(vcGeometryTrail_newest_point(vc_geometry_trail));
	ebx = 0u;
	vcGeometryTrail_live_points(vc_geometry_trail) = 0;
	if (vcTrailPoint_time_left_ms(older_2) > 0)
	{
		do
		{
			if (older_2 == vcGeometryTrail_newest_point(vc_geometry_trail))
				break;
			time_left_ms = vcTrailPoint_time_left_ms(older_2) - elapsed_ms;
			vcTrailPoint_time_left_ms(older_2) = time_left_ms;
			if ((int32_t)ebx < (int32_t)time_left_ms)
			{
				vcGeometryTrail_live_points(vc_geometry_trail)++;
				BoxAddPoint(eax, older_2, frame + 0xCu);
			}
			else
				vcTrailPoint_time_left_ms(older_2) = ebx;
			older_2 = vcTrailPoint_older(older_2);
		} while ((int32_t)ebx < vcTrailPoint_time_left_ms(older_2));
	}
	BoxAddPoint(eax, vcGeometryTrail_newest_point(vc_geometry_trail), frame + 0xCu);
	position_2 = vc_geometry_trail + 0x24u;
	BoundingBoxTransformToLocal(vc_geometry_trail + 0x60u, frame + 0xCu, vc_geometry_trail, position_2);
	SceneObjectInsertBoundsAndHitBounds(vc_geometry_trail, vc_geometry_trail, position_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Queues a vcGeometryTrail for drawing: when it has geometry (+0x108) and is not behind the view planes,
   appends a draw slot of 0x5C bytes with its handle and the trail's draw function (0x1465B0). */
uint32_t vcGeometryTrailQueueDraw(uint32_t edx, uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t zero = 0;
	uint32_t camera_2 = 0, clip_flags = 0, draw_record = 0, frame = 0, vc_class = 0, vc_geometry_trail = 0, vc_geometry_trail_handle = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	vc_geometry_trail_handle = handle;
	if (vc_geometry_trail_handle != vcObjectCacheHandle)
	{
		if (vc_geometry_trail_handle == 0u || (vc_geometry_trail_handle & ~0xFFFFFFu) != 0u)
			vc_geometry_trail = 0u;
		else
		{
			vc_class = vcClassByType(vc_geometry_trail_handle >> 16);
			edx = (vc_geometry_trail_handle & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = vc_geometry_trail_handle;
			vc_geometry_trail = MEM32(edx + vcClass_instances(vc_class));
			vcObjectCacheData = vc_geometry_trail;
		}
	}
	else
		vc_geometry_trail = vcObjectCacheData;
	draw_record = vcGeometryTrail_live_points(vc_geometry_trail);
	clip_flags = 0x7Fu;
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
		DrawRecord_object(draw_record) = vc_geometry_trail_handle;
		DrawRecord_part(draw_record) = 0u;
		DrawRecord_sort_order(draw_record) = 0x32;
		DrawRecord_sort_handle(draw_record) = vcGeometryTrail_material(vc_geometry_trail);
		DrawRecord_clip_flags(draw_record) = clip_flags;
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	PlaneSetTransformInverse(frame, camera_2 + 0x90u, vc_geometry_trail, vc_geometry_trail + 0x24u);
	edx = frame;
	BoxClassifyAgainstPlanes(edx, vc_geometry_trail + 0x60u, &draw_record, &edx);
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0x60u;
		return draw_record;
	}
	zero = draw_record - 2u == 0u;
	clip_flags = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	draw_record = ArrayAppendSlot(edx, camera_2, 1u);
	DrawRecord_draw(draw_record) = vcGeometryTrailDraw_VA;
	DrawRecord_object(draw_record) = vc_geometry_trail_handle;
	DrawRecord_part(draw_record) = 0u;
	DrawRecord_sort_order(draw_record) = 0x32;
	DrawRecord_sort_handle(draw_record) = vcGeometryTrail_material(vc_geometry_trail);
	DrawRecord_clip_flags(draw_record) = clip_flags;
	g_esp = g_esp + 0x60u;
	return draw_record;
}

/* Gives a trail room for a number of points (point_count, at most 127), a ring of them in points; with
   the number it already has it only empties them. */
uint32_t vcGeometryTrailSetPointCount(uint32_t handle, uint32_t count)
{
	uint32_t offset = 0, offset_2 = 0, old_points = 0, point = 0, point_count = 0, points = 0, points_left = 0, points_left_2 = 0, points_left_3 = 0, result = 0, ring_bytes = 0, ring_size = 0, vc_geometry_trail = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	result = handle;
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			vc_geometry_trail = 0u;
		else
		{
			vcObjectCacheHandle = result;
			result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(result >> 16)));
			vcObjectCacheData = result;
			vc_geometry_trail = result;
		}
	}
	else
		vc_geometry_trail = vcObjectCacheData;
	point_count = count;
	if (point_count == 0u)
		return result;
	if ((int32_t)point_count > 0x7F)
		point_count = 0x7Fu;
	ring_size = point_count + 1u;
	if ((uint32_t)vcGeometryTrail_point_count(vc_geometry_trail) == point_count)
	{
		if ((int32_t)ring_size > 0)
		{
			offset = 0u;
			do
			{
				MEM32(offset + vcGeometryTrail_points(vc_geometry_trail) + 0xCu) = 0u;
				offset += 0x18u;
				t1 = ring_size;
				ring_size = t1 - 1u;
			} while (t1 != 1u);
		}
		result = vcGeometryTrail_points(vc_geometry_trail);
		vcGeometryTrail_newest_point(vc_geometry_trail) = result;
		return result;
	}
	old_points = vcGeometryTrail_points(vc_geometry_trail);
	g_edx = old_points;
	x86_call(crt_free, 0x0013C38Du, 1, old_points);
	old_points = g_edx;
	g_edx = old_points;
	x86_call(crt_calloc, 0x0013C395u, 2, ring_size, 0x18u);
	points = g_eax;
	vcGeometryTrail_points(vc_geometry_trail) = points;
	vcGeometryTrail_point_count(vc_geometry_trail) = point_count;
	if ((int32_t)ring_size <= 0)
	{
		points = vcGeometryTrail_points(vc_geometry_trail);
		ring_bytes = (ring_size * 3u) << 3;
		MEM32(ring_bytes + points - 8u) = points;
		points_left = ring_size - 1u;
		if ((int32_t)points_left <= 0)
		{
			points = vcGeometryTrail_points(vc_geometry_trail);
			vcTrailPoint_older(points) = ring_bytes + points - 0x18u;
			points = vcGeometryTrail_points(vc_geometry_trail);
			vcGeometryTrail_newest_point(vc_geometry_trail) = points;
			return points;
		}
		offset_2 = (points_left * 3u) << 3;
		points_left_2 = points_left;
		do
		{
			point = vcGeometryTrail_points(vc_geometry_trail) + offset_2;
			offset_2 -= 0x18u;
			t2 = points_left_2;
			points_left_2 = t2 - 1u;
			vcTrailPoint_older(point) = point - 0x18u;
		} while (t2 != 1u);
		points = vcGeometryTrail_points(vc_geometry_trail);
		vcTrailPoint_older(points) = ring_bytes + points - 0x18u;
		points = vcGeometryTrail_points(vc_geometry_trail);
		vcGeometryTrail_newest_point(vc_geometry_trail) = points;
		return points;
	}
	offset_2 = 0u;
	points_left_3 = ring_size;
	do
	{
		point = vcGeometryTrail_points(vc_geometry_trail) + offset_2;
		offset_2 += 0x18u;
		t3 = points_left_3;
		points_left_3 = t3 - 1u;
		vcTrailPoint_newer(point) = point + 0x18u;
	} while (t3 != 1u);
	points = vcGeometryTrail_points(vc_geometry_trail);
	ring_bytes = (ring_size * 3u) << 3;
	MEM32(ring_bytes + points - 8u) = points;
	points_left = ring_size - 1u;
	if ((int32_t)points_left <= 0)
	{
		points = vcGeometryTrail_points(vc_geometry_trail);
		vcTrailPoint_older(points) = ring_bytes + points - 0x18u;
		points = vcGeometryTrail_points(vc_geometry_trail);
		vcGeometryTrail_newest_point(vc_geometry_trail) = points;
		return points;
	}
	offset_2 = (points_left * 3u) << 3;
	points_left_2 = points_left;
	do
	{
		point = vcGeometryTrail_points(vc_geometry_trail) + offset_2;
		offset_2 -= 0x18u;
		t2 = points_left_2;
		points_left_2 = t2 - 1u;
		vcTrailPoint_older(point) = point - 0x18u;
	} while (t2 != 1u);
	points = vcGeometryTrail_points(vc_geometry_trail);
	vcTrailPoint_older(points) = ring_bytes + points - 0x18u;
	points = vcGeometryTrail_points(vc_geometry_trail);
	vcGeometryTrail_newest_point(vc_geometry_trail) = points;
	return points;
}

/* Starts a trail anew: empties it, lays its first point where the trail is, counts from now and puts it
   in the update queue. A trail effect's start and a heavy shot call it. */
void SceneObjectResetPointList(uint32_t handle)
{
	uint32_t now = 0, point_count = 0, vc_class = 0, vc_geometry_trail = 0, vc_geometry_trail_handle = 0;

	vc_geometry_trail_handle = handle;
	if (vc_geometry_trail_handle == vcObjectCacheHandle)
	{
		vc_geometry_trail = vcObjectCacheData;
		now = vcGameTime;
		point_count = vcGeometryTrail_point_count(vc_geometry_trail);
		vcGeometryTrail_last_update(vc_geometry_trail) = now;
		vcGeometryTrail_last_point_time(vc_geometry_trail) = now;
		vcGeometryTrailSetPointCount(vc_geometry_trail_handle, point_count);
		Vector3_x(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[0];
		Vector3_y(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[1];
		Vector3_z(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[2];
		vcTrailPoint_time_left_ms(vcGeometryTrail_newest_point(vc_geometry_trail)) = vcGeometryTrail_life_ms(vc_geometry_trail);
		vcObjectReleaseLater(vc_geometry_trail_handle, 0u);
		return;
	}
	if (vc_geometry_trail_handle == 0u || (vc_geometry_trail_handle & ~0xFFFFFFu) != 0u)
	{
		vc_geometry_trail = 0u;
		now = vcGameTime;
		point_count = vcGeometryTrail_point_count(vc_geometry_trail);
		vcGeometryTrail_last_update(vc_geometry_trail) = now;
		vcGeometryTrail_last_point_time(vc_geometry_trail) = now;
		vcGeometryTrailSetPointCount(vc_geometry_trail_handle, point_count);
		Vector3_x(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[0];
		Vector3_y(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[1];
		Vector3_z(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[2];
		vcTrailPoint_time_left_ms(vcGeometryTrail_newest_point(vc_geometry_trail)) = vcGeometryTrail_life_ms(vc_geometry_trail);
		vcObjectReleaseLater(vc_geometry_trail_handle, 0u);
		return;
	}
	vc_class = vcClassByType(vc_geometry_trail_handle >> 16);
	vcObjectCacheHandle = vc_geometry_trail_handle;
	vc_geometry_trail = MEM32((vc_geometry_trail_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_geometry_trail;
	now = vcGameTime;
	point_count = vcGeometryTrail_point_count(vc_geometry_trail);
	vcGeometryTrail_last_update(vc_geometry_trail) = now;
	vcGeometryTrail_last_point_time(vc_geometry_trail) = now;
	vcGeometryTrailSetPointCount(vc_geometry_trail_handle, point_count);
	Vector3_x(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[0];
	Vector3_y(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[1];
	Vector3_z(vcTrailPoint_position_VA(vcGeometryTrail_newest_point(vc_geometry_trail))) = vcSceneObject_position(vc_geometry_trail)[2];
	vcTrailPoint_time_left_ms(vcGeometryTrail_newest_point(vc_geometry_trail)) = vcGeometryTrail_life_ms(vc_geometry_trail);
	vcObjectReleaseLater(vc_geometry_trail_handle, 0u);
}

/* Sets the material a trail draws with (vcGeometryTrail.material), moving the references. */
uint32_t vcGeometryTrailSetMaterial(uint32_t ecx, uint32_t handle, uint32_t object_handle)
{
	uint32_t object_handle_2 = 0, vc_geometry_trail = 0, vc_geometry_trail_2 = 0, vc_geometry_trail_handle = 0;

	vc_geometry_trail_handle = handle;
	if (vc_geometry_trail_handle != vcObjectCacheHandle)
	{
		if (vc_geometry_trail_handle == 0u || (vc_geometry_trail_handle & ~0xFFFFFFu) != 0u)
			vc_geometry_trail_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_geometry_trail_handle;
			ecx = vcClass_instances(vcClassByType(vc_geometry_trail_handle >> 16));
			vc_geometry_trail = MEM32((vc_geometry_trail_handle & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = vc_geometry_trail;
			vc_geometry_trail_2 = vc_geometry_trail;
		}
	}
	else
		vc_geometry_trail_2 = vcObjectCacheData;
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	vcObjectRelease(vcGeometryTrail_material(vc_geometry_trail_2));
	vcGeometryTrail_material(vc_geometry_trail_2) = object_handle_2;
	return ecx;
}

/* The vcGeometryTrail class copy: fills the new trail from the given one (0x4D words) with no points,
   points it at the same object (vcGeometryTrailSetMaterial), gives it room for the same number of points
   (vcGeometryTrailSetPointCount) and copies the scene object part. */
uint32_t vcGeometryTrail_Copy(uint32_t handle, uint32_t source)
{
	uint32_t edx = 0, vc_class = 0, vc_geometry_trail = 0, vc_geometry_trail_2 = 0, vc_geometry_trail_4 = 0, vc_geometry_trail_handle = 0;
	uint32_t source_2 = 0;

	source_2 = source;
	vc_geometry_trail_handle = handle;
	edx = 0u;
	if (vc_geometry_trail_handle != vcObjectCacheHandle)
	{
		if (vc_geometry_trail_handle == edx || (vc_geometry_trail_handle & ~0xFFFFFFu) != 0u)
			vc_geometry_trail = 0u;
		else
		{
			vc_class = vcClassByType(vc_geometry_trail_handle >> 16);
			vcObjectCacheHandle = vc_geometry_trail_handle;
			vc_geometry_trail = MEM32((vc_geometry_trail_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_geometry_trail;
		}
	}
	else
		vc_geometry_trail = vcObjectCacheData;
	vc_geometry_trail_2 = source;
	x86_rep_movs32(vc_geometry_trail, vc_geometry_trail_2, 0x4Du);
	vcGeometryTrail_newest_point(vc_geometry_trail) = edx;
	vcGeometryTrail_points(vc_geometry_trail) = edx;
	vcGeometryTrail_material(vc_geometry_trail) = edx;
	vcGeometryTrail_point_count(vc_geometry_trail) = edx;
	vcGeometryTrail_live_points(vc_geometry_trail) = edx;
	vcGeometryTrailSetMaterial(vc_class, vc_geometry_trail_handle, vcGeometryTrail_material(vc_geometry_trail_2));
	vc_geometry_trail_4 = source_2;
	vcGeometryTrailSetPointCount(vc_geometry_trail_handle, vcGeometryTrail_point_count(vc_geometry_trail_4));
	vcSceneObjectCopy(vc_geometry_trail_handle, vc_geometry_trail_4);
	return vc_geometry_trail;
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t name_word;
	uint32_t descriptor_word;
	uint32_t at_10;
	uint8_t gap_14[16];
	uint16_t file_tag;
	uint8_t descriptor_word_2;
	uint8_t gap_27[1];
	uint32_t at_28;
	uint8_t gap_2C[4];
	uint32_t at_30[5];
	uint8_t gap_44[8];
	uint32_t at_4C[3];
	uint8_t gap_58[12];
	uint32_t at_64;
	uint8_t gap_68[4];
	uint32_t at_6C;
	uint8_t gap_70[12];
	uint32_t at_7C;
} vcGeometryTrail_Register_Locals;

/* Registers the vcGeometryTrail class (type 0xD, file tag gt, room for 0x100 trails) with its callbacks,
   and its object type for the scene with vcGeometryTrailQueueDraw as its draw. */
uint32_t vcGeometryTrail_Register(void)
{
	vcGeometryTrail_Register_Locals *local = NULL;
	uint16_t file_tag = 0;
	uint32_t descriptor_word = 0, frame = 0, name_word = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcGeometryTrail_Register_Locals *)XBOX_PTR(frame);
	descriptor_word = MEM32(VcGeometryTrailText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_word = MEM32(VcGeometryTrailText_VA + 0x4u);
	local->at_30[0] = 0u;
	local->at_0[1] = MEM32(VcGeometryTrailText_VA);
	local->at_10 = MEM32(VcGeometryTrailText_VA + 0xCu);
	local->name_word = name_word;
	file_tag = MEM16(vcGeometryTrailFileTag_VA);
	local->descriptor_word = descriptor_word;
	descriptor_word = (descriptor_word & ~0xFFu) | MEM8(vcGeometryTrailFileTag_VA + 0x2u);
	local->at_30[3] = MultiSubObjectCollectChanged_VA;
	local->at_4C[2] = vcGeometryTrail_GetSize_VA;
	local->at_30[1] = vcGeometryTrail_Create_VA;
	local->at_4C[0] = vcGeometryTrail_Copy_VA;
	local->at_30[2] = vcGeometryTrail_Destroy_VA;
	local->at_30[4] = vcDefault_ReturnOne_VA;
	local->at_4C[1] = vcGeometryTrail_InUse_VA;
	local->at_0[0] = 0xDu;
	local->file_tag = file_tag;
	local->descriptor_word_2 = descriptor_word;
	local->at_28 = 1u;
	vcRegisterClass(frame, 0x100u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_64 = vcGeometryTrailQueueDraw_VA;
	local->at_6C = 0u;
	vcSceneObjectRegisterType(0xDu, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
	return descriptor_word;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8[3];
	union { uint32_t u; float f; } at_14;
	uint32_t at_18[3];
	uint8_t gap_24[24];
	uint32_t at_3C;
	union { uint32_t u; float f; } at_40;
	union { uint32_t u; float f; } at_44[2];
	uint32_t at_4C;
	union { uint32_t u; float f; } at_50;
	uint32_t at_54;
	union { uint32_t u; float f; } at_58;
	uint32_t at_5C;
	union { uint32_t u; float f; } at_60[2];
	uint32_t at_68;
	union { uint32_t u; float f; } at_6C;
	uint32_t at_70;
	union { uint32_t u; float f; } at_74;
	uint32_t at_78[3];
	union { uint32_t u; float f; } at_84;
	uint32_t at_88[3];
	union { uint32_t u; float f; } at_94;
	float at_98;
	union { uint32_t u; float f; } at_9C[2];
	uint32_t at_A4[3];
	float at_B0[2];
	uint32_t at_B8[10];
	float at_E0;
	uint32_t at_E4;
	float at_E8;
	uint32_t at_EC[3];
	uint8_t gap_F8[4];
	uint32_t at_FC;
	uint8_t gap_100[4];
	uint32_t at_104[2];
	uint8_t gap_10C[12];
	uint32_t color;
	uint32_t at_11C[2];
	uint8_t gap_124[12];
	uint32_t color_2;
	uint32_t at_134[2];
	uint8_t gap_13C[6108];
	uint32_t color_3;
	uint32_t at_191C[2];
	uint8_t gap_1924[12];
	uint32_t color_4;
	uint32_t at_1934[2];
} vcGeometryTrailDraw_Locals;

/* The draw function vcGeometryTrailQueueDraw puts in a vcGeometryTrail's draw slot. */
uint32_t vcGeometryTrailDraw(uint32_t camera, uint32_t item)
{
	vcGeometryTrailDraw_Locals *local = NULL;
	uint32_t camera_2 = 0, camera_3 = 0, camera_4 = 0, camera_offset = 0, camera_offset_2 = 0, camera_rotation = 0, camera_rotation_2 = 0, color = 0, color_2 = 0, color_3 = 0, cross_side = 0, cross_side_2 = 0, cross_side_3 = 0, distance_fade = 0, eax = 0, ecx = 0, edi = 0, edx = 0, fade_elapsed = 0, fade_elapsed_2 = 0, fade_ms = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, life_ms = 0, live_points = 0, next_cross_side = 0, next_cross_side_2 = 0, next_cross_side_3 = 0, next_side = 0, next_side_2 = 0, next_side_3 = 0, next_view_point = 0, object = 0, point = 0, point_2 = 0, point_3 = 0, point_4 = 0, points_left = 0, result = 0, side = 0, side_2 = 0, side_3 = 0, time_left_ms = 0, time_left_ms_2 = 0, to_camera = 0, trail = 0, trail_2 = 0, vc_object_cache_data = 0, vertex = 0, vertex_2 = 0, vertex_3 = 0, vertex_bytes = 0, vertex_count = 0, vertices = 0, view_point = 0;
	uint32_t camera_6 = 0;
	uint32_t t26 = 0;
	float texture_coord = 0, texture_coord_2 = 0, u = 0, u_2 = 0;
	double f0 = 0, f1 = 0, length = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0;

	g_esp = g_esp - 0x3110u;
	frame = g_esp;
	local = (vcGeometryTrailDraw_Locals *)XBOX_PTR(frame);
	camera_6 = camera;
	object = DrawRecord_object(item);
	if (object != vcObjectCacheHandle)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
			local->at_88[0] = 0u;
		else
		{
			vcObjectCacheHandle = object;
			vc_object_cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			local->at_88[0] = vc_object_cache_data;
		}
		trail = local->at_88[0];
	}
	else
	{
		trail = vcObjectCacheData;
		local->at_88[0] = trail;
	}
	point = vcGeometryTrail_newest_point(trail);
	live_points = vcGeometryTrail_live_points(trail);
	local->at_78[0] = frame + 0x10Cu;
	distance_fade = vcGeometryTrail_distance_fade(trail);
	local->at_78[2] = point;
	local->at_88[1] = live_points;
	local->at_78[1] = frame + 0x190Cu;
	if (distance_fade == 0u)
		local->at_84.u = 0x437F0000u;
	else
	{
		local->at_40.u = frame + 0x30u;
		camera_3 = camera;
		point_4 = local->at_78[2];
		to_camera = local->at_40.u;
		y = x87_round((double)Camera_position(camera_3)[1] - (double)Vector3_y(vcTrailPoint_position_VA(point_4)));
		t1 = x87_round((double)Camera_position(camera_3)[2] - (double)Vector3_z(vcTrailPoint_position_VA(point_4)));
		Vector3_x(to_camera) = (float)x87_round((double)Camera_position(camera_3)[0] - (double)Vector3_x(vcTrailPoint_position_VA(point_4)));
		Vector3_y(to_camera) = (float)y;
		Vector3_z(to_camera) = (float)t1;
		result = frame + 0x30u;
		length = Vector3Length(result);
		local->at_14.f = (float)length;
		t2 = (double)vcGeometryTrail_fade_start_distance(trail);
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(length, t2, 0u);
		if (length < t2)
		{
			g_esp = g_esp + 0x3110u;
			return result;
		}
		if (x87_float(local->at_14.u) > (double)vcGeometryTrail_fade_end_distance(trail))
			local->at_84.u = 0x437F0000u;
		else
			local->at_84.f = (float)x87_round(x87_round(x87_round(x87_float(local->at_14.u) - (double)vcGeometryTrail_fade_start_distance(trail)) / x87_round((double)vcGeometryTrail_fade_end_distance(trail) - (double)vcGeometryTrail_fade_start_distance(trail))) * 255.0);
	}
	result = x87_ftol(x87_float(local->at_84.u)) << 24;
	local->at_A4[0] = result;
	if ((int32_t)local->at_88[1] < 1)
	{
		g_esp = g_esp + 0x3110u;
		return result;
	}
	fade_ms = vcGeometryTrail_fade_ms(trail);
	local->at_3C = fade_ms;
	f0 = (double)(int32_t)local->at_3C;
	local->at_A4[2] = fade_ms;
	if ((int32_t)fade_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(x87_float(local->at_84.u) / f0);
	life_ms = vcGeometryTrail_life_ms(trail);
	local->at_98 = vcGeometryTrail_width(trail);
	local->at_B0[0] = (float)f0;
	f0 = (double)(int32_t)vcGeometryTrail_life_ms(trail);
	if ((int32_t)life_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	Vector3_x(vcTrailPoint_position_VA(point)) = vcSceneObject_position(trail)[0];
	Vector3_y(vcTrailPoint_position_VA(point)) = vcSceneObject_position(trail)[1];
	Vector3_z(vcTrailPoint_position_VA(point)) = vcSceneObject_position(trail)[2];
	local->at_40.u = frame + 0x24u;
	local->at_B0[1] = (float)x87_round(1.0 / f0);
	point_3 = local->at_78[2];
	camera_4 = camera_6;
	camera_offset = local->at_40.u;
	y = x87_round((double)Vector3_y(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[1]);
	t3 = x87_round((double)Vector3_z(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[2]);
	Vector3_x(camera_offset) = (float)x87_round((double)Vector3_x(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[0]);
	Vector3_y(camera_offset) = (float)y;
	Vector3_z(camera_offset) = (float)t3;
	camera_rotation = camera_6 + 0xCu;
	local->at_94.u = camera_rotation;
	Matrix3x3MultiplyVectorTransposed(frame + 8u, camera_rotation, frame + 0x24u, &ignored, &ignored_2);
	point = vcTrailPoint_older(point);
	local->at_78[2] = point;
	local->at_40.u = frame + 0x24u;
	point_3 = local->at_78[2];
	camera_4 = camera_6;
	camera_offset = local->at_40.u;
	y = x87_round((double)Vector3_y(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[1]);
	t4 = x87_round((double)Vector3_z(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[2]);
	Vector3_x(camera_offset) = (float)x87_round((double)Vector3_x(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[0]);
	Vector3_y(camera_offset) = (float)y;
	Vector3_z(camera_offset) = (float)t4;
	Matrix3x3MultiplyVectorTransposed(frame + 0x18u, local->at_94.u, frame + 0x24u, &ignored, &ignored_2);
	local->at_44[0].f = (float)x87_round(x87_float(local->at_8[1]) - x87_float(local->at_18[1]));
	f0 = x87_float(local->at_8[2]);
	local->at_54 = 0u;
	f0 = x87_round(f0 - x87_float(local->at_18[2]));
	local->at_4C = 0u;
	local->at_40.u = frame + 0x44u;
	local->at_14.u = frame + 0x44u;
	local->at_50.f = (float)f0;
	local->at_44[1].f = (float)x87_round(x87_float(local->at_18[2]) - x87_float(local->at_8[2]));
	local->at_58.f = (float)x87_round(x87_float(local->at_18[0]) - x87_float(local->at_8[0]));
	side_2 = local->at_14.u;
	side_3 = local->at_40.u;
	t5 = x87_round((double)Vector3_z(side_2) * (double)Vector3_z(side_3));
	local->at_4.f = (float)x87_round(t5 + x87_round(x87_round((double)Vector3_y(side_2) * (double)Vector3_y(side_3)) + x87_round((double)Vector3_x(side_2) * (double)Vector3_x(side_3))));
	f0 = x87_round(sqrt(x87_float(local->at_4.u)));
	if (f0 > 0.0001f)
	{
		f1 = x87_round((double)local->at_98 / f0);
		local->at_4.u = frame + 0x44u;
		local->at_14.u = frame + 0x44u;
		local->at_40.f = (float)f1;
		side_2 = local->at_4.u;
		side = local->at_14.u;
		y = x87_round((double)Vector3_y(side_2) * x87_float(local->at_40.u));
		t6 = x87_round((double)Vector3_z(side_2) * x87_float(local->at_40.u));
		Vector3_x(side) = (float)x87_round((double)Vector3_x(side_2) * x87_float(local->at_40.u));
		Vector3_y(side) = (float)y;
		Vector3_z(side) = (float)t6;
	}
	local->at_40.u = frame + 0x50u;
	local->at_14.u = frame + 0x50u;
	cross_side_2 = local->at_14.u;
	cross_side_3 = local->at_40.u;
	t7 = x87_round((double)Vector3_z(cross_side_2) * (double)Vector3_z(cross_side_3));
	local->at_4.f = (float)x87_round(t7 + x87_round(x87_round((double)Vector3_y(cross_side_2) * (double)Vector3_y(cross_side_3)) + x87_round((double)Vector3_x(cross_side_2) * (double)Vector3_x(cross_side_3))));
	f0 = x87_round(sqrt(x87_float(local->at_4.u)));
	if (f0 > 0.0001f)
	{
		f1 = x87_round((double)local->at_98 / f0);
		local->at_4.u = frame + 0x50u;
		local->at_14.u = frame + 0x50u;
		local->at_40.f = (float)f1;
		cross_side_2 = local->at_4.u;
		cross_side = local->at_14.u;
		y = x87_round((double)Vector3_y(cross_side_2) * x87_float(local->at_40.u));
		t8 = x87_round((double)Vector3_z(cross_side_2) * x87_float(local->at_40.u));
		Vector3_x(cross_side) = (float)x87_round((double)Vector3_x(cross_side_2) * x87_float(local->at_40.u));
		Vector3_y(cross_side) = (float)y;
		Vector3_z(cross_side) = (float)t8;
	}
	color = ColorGetPackedVertexColor();
	ColorAveragePacked(vcGeometryTrail_color(trail), color, &color, &ignored_2, &ignored_3);
	fade_elapsed_2 = local->at_A4[2];
	color_2 = color;
	time_left_ms = vcTrailPoint_time_left_ms(point);
	local->at_40.u = color_2;
	if (fade_elapsed_2 <= time_left_ms)
		color_3 = local->at_A4[0];
	else
	{
		fade_elapsed_2 -= time_left_ms;
		local->at_3C = fade_elapsed_2;
		f0 = (double)(int32_t)local->at_3C;
		if ((int32_t)fade_elapsed_2 < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		color_3 = x87_ftol(x87_round(x87_float(local->at_84.u) - x87_round(f0 * (double)local->at_B0[0]))) << 24;
	}
	color_3 |= color_2;
	local->at_14.u = frame + 0x44u;
	local->at_4.u = frame + 8u;
	view_point = local->at_4.u;
	side_3 = local->at_14.u;
	vertex = local->at_78[0];
	y = x87_round((double)Vector3_y(view_point) - (double)Vector3_y(side_3));
	t9 = x87_round((double)Vector3_z(view_point) - (double)Vector3_z(side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) - (double)Vector3_x(side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t9;
	local->at_14.u = frame + 0x50u;
	local->at_4.u = frame + 8u;
	view_point = local->at_4.u;
	cross_side_3 = local->at_14.u;
	vertex = local->at_78[1];
	y = x87_round((double)Vector3_y(view_point) - (double)Vector3_y(cross_side_3));
	t10 = x87_round((double)Vector3_z(view_point) - (double)Vector3_z(cross_side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) - (double)Vector3_x(cross_side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t10;
	vertex_2 = frame + 0x124u;
	vertex_3 = frame + 0x1924u;
	local->color = color_3;
	local->color_3 = color_3;
	local->at_11C[0] = 0u;
	local->at_191C[0] = 0u;
	local->at_11C[1] = 0u;
	local->at_191C[1] = 0u;
	local->at_78[0] = vertex_2;
	local->at_78[1] = vertex_3;
	local->at_14.u = frame + 0x44u;
	local->at_4.u = frame + 8u;
	view_point = local->at_4.u;
	side_3 = local->at_14.u;
	vertex = local->at_78[0];
	y = x87_round((double)Vector3_y(view_point) + (double)Vector3_y(side_3));
	t11 = x87_round((double)Vector3_z(view_point) + (double)Vector3_z(side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) + (double)Vector3_x(side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t11;
	local->at_14.u = frame + 0x50u;
	local->at_4.u = frame + 8u;
	view_point = local->at_4.u;
	cross_side_3 = local->at_14.u;
	vertex = local->at_78[1];
	y = x87_round((double)Vector3_y(view_point) + (double)Vector3_y(cross_side_3));
	t12 = x87_round((double)Vector3_z(view_point) + (double)Vector3_z(cross_side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) + (double)Vector3_x(cross_side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t12;
	ecx = local->at_44[0].u;
	local->at_FC = local->at_50.u;
	eax = local->at_18[1];
	local->color_2 = color_3;
	local->color_4 = color_3;
	edx = local->at_44[1].u;
	local->at_EC[1] = ecx;
	ecx = local->at_58.u;
	local->at_8[1] = eax;
	points_left = local->at_88[1];
	local->at_EC[2] = edx;
	edx = local->at_18[0];
	local->at_104[0] = ecx;
	ecx = local->at_18[2];
	local->at_134[0] = 0u;
	local->at_1934[0] = 0u;
	local->at_134[1] = 0x3F800000u;
	local->at_1934[1] = 0x3F800000u;
	local->at_14.u = 2u;
	local->at_8[0] = edx;
	local->at_8[2] = ecx;
	local->at_4.u = 0x3F800000u;
	if ((int32_t)points_left > 1)
	{
		local->at_104[1] = frame + 0x24u;
		local->at_B8[2] = local->at_94.u;
		local->at_B8[0] = frame + 0x24u;
		local->at_B8[4] = frame + 0x18u;
		local->at_B8[6] = frame + 0x60u;
		local->at_B8[8] = frame + 0x60u;
		local->at_E4 = frame + 0x6Cu;
		local->at_B8[7] = frame + 0x6Cu;
		local->at_B8[1] = frame + 0x44u;
		local->at_B8[9] = frame + 8u;
		local->at_B8[3] = frame + 0x50u;
		local->at_EC[0] = frame + 8u;
		local->at_B8[5] = frame + 0x44u;
		local->at_88[2] = frame + 8u;
		local->at_5C = frame + 0x50u;
		points_left--;
		local->at_3C = frame + 8u;
		local->at_88[1] = points_left;
		local->at_14.u = points_left * 2u + 2u;
		do
		{
			point_2 = MEM32(local->at_78[2] + 0x14u);
			f0 = (double)(int32_t)vcTrailPoint_time_left_ms(point_2);
			trail_2 = local->at_88[0];
			local->at_78[2] = point_2;
			local->at_94.f = (float)x87_round(x87_round(2.0 - x87_round(f0 * (double)local->at_B0[1])) * (double)vcGeometryTrail_width_scale(trail_2));
			point_3 = local->at_78[2];
			camera_4 = camera_6;
			camera_offset = local->at_104[1];
			y = x87_round((double)Vector3_y(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[1]);
			t13 = x87_round((double)Vector3_z(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[2]);
			Vector3_x(camera_offset) = (float)x87_round((double)Vector3_x(vcTrailPoint_position_VA(point_3)) - (double)Camera_position(camera_4)[0]);
			Vector3_y(camera_offset) = (float)y;
			Vector3_z(camera_offset) = (float)t13;
			next_view_point = local->at_B8[4];
			camera_rotation_2 = local->at_B8[2];
			camera_offset_2 = local->at_B8[0];
			t14 = x87_round((double)Matrix3x3_zx(camera_rotation_2) * (double)Vector3_z(camera_offset_2));
			t15 = x87_round((double)Matrix3x3_zy(camera_rotation_2) * (double)Vector3_z(camera_offset_2));
			y = x87_round(t15 + x87_round(x87_round((double)Matrix3x3_yy(camera_rotation_2) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xy(camera_rotation_2) * (double)Vector3_x(camera_offset_2))));
			t16 = x87_round((double)Matrix3x3_zz(camera_rotation_2) * (double)Vector3_z(camera_offset_2));
			t17 = x87_round(t16 + x87_round(x87_round((double)Matrix3x3_yz(camera_rotation_2) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xz(camera_rotation_2) * (double)Vector3_x(camera_offset_2))));
			Vector3_x(next_view_point) = (float)x87_round(t14 + x87_round(x87_round((double)Matrix3x3_yx(camera_rotation_2) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xx(camera_rotation_2) * (double)Vector3_x(camera_offset_2))));
			Vector3_y(next_view_point) = (float)y;
			Vector3_z(next_view_point) = (float)t17;
			f0 = x87_round(x87_float(local->at_8[1]) - x87_float(local->at_18[1]));
			local->at_70 = 0u;
			local->at_68 = 0u;
			local->at_60[0].f = (float)f0;
			local->at_6C.f = (float)x87_round(x87_float(local->at_8[2]) - x87_float(local->at_18[2]));
			local->at_60[1].f = (float)x87_round(x87_float(local->at_18[2]) - x87_float(local->at_8[2]));
			local->at_74.f = (float)x87_round(x87_float(local->at_18[0]) - x87_float(local->at_8[0]));
			next_side_2 = local->at_B8[8];
			next_side_3 = local->at_B8[6];
			t18 = x87_round((double)Vector3_z(next_side_2) * (double)Vector3_z(next_side_3));
			local->at_E0 = (float)x87_round(t18 + x87_round(x87_round((double)Vector3_y(next_side_2) * (double)Vector3_y(next_side_3)) + x87_round((double)Vector3_x(next_side_2) * (double)Vector3_x(next_side_3))));
			f0 = x87_round(sqrt((double)local->at_E0));
			if (f0 > 0.0001f)
			{
				f1 = x87_round(x87_float(local->at_94.u) / f0);
				local->at_9C[0].u = frame + 0x60u;
				local->at_A4[1] = frame + 0x60u;
				local->at_9C[1].f = (float)x87_round(f1 * (double)local->at_98);
				next_side_2 = local->at_9C[0].u;
				next_side = local->at_A4[1];
				y = x87_round((double)Vector3_y(next_side_2) * x87_float(local->at_9C[1].u));
				t19 = x87_round((double)Vector3_z(next_side_2) * x87_float(local->at_9C[1].u));
				Vector3_x(next_side) = (float)x87_round((double)Vector3_x(next_side_2) * x87_float(local->at_9C[1].u));
				Vector3_y(next_side) = (float)y;
				Vector3_z(next_side) = (float)t19;
			}
			next_cross_side_2 = local->at_B8[7];
			next_cross_side_3 = local->at_E4;
			t20 = x87_round((double)Vector3_z(next_cross_side_2) * (double)Vector3_z(next_cross_side_3));
			local->at_E8 = (float)x87_round(t20 + x87_round(x87_round((double)Vector3_y(next_cross_side_2) * (double)Vector3_y(next_cross_side_3)) + x87_round((double)Vector3_x(next_cross_side_2) * (double)Vector3_x(next_cross_side_3))));
			f0 = x87_round(sqrt((double)local->at_E8));
			if (f0 > 0.0001f)
			{
				f1 = x87_round(x87_float(local->at_94.u) / f0);
				local->at_9C[1].u = frame + 0x6Cu;
				local->at_A4[1] = frame + 0x6Cu;
				local->at_9C[0].f = (float)x87_round(f1 * (double)local->at_98);
				next_cross_side_2 = local->at_9C[1].u;
				next_cross_side = local->at_A4[1];
				y = x87_round((double)Vector3_y(next_cross_side_2) * x87_float(local->at_9C[0].u));
				t21 = x87_round((double)Vector3_z(next_cross_side_2) * x87_float(local->at_9C[0].u));
				Vector3_x(next_cross_side) = (float)x87_round((double)Vector3_x(next_cross_side_2) * x87_float(local->at_9C[0].u));
				Vector3_y(next_cross_side) = (float)y;
				Vector3_z(next_cross_side) = (float)t21;
			}
			fade_elapsed_2 = local->at_A4[2];
			f0 = x87_round(x87_float(local->at_60[0].u) + x87_float(local->at_EC[1]));
			local->at_4C = 0u;
			local->at_54 = 0u;
			local->at_44[0].f = (float)x87_round(f0 * 0.5);
			local->at_44[1].f = (float)x87_round(x87_round(x87_float(local->at_60[1].u) + x87_float(local->at_EC[2])) * 0.5);
			local->at_50.f = (float)x87_round(x87_round(x87_float(local->at_6C.u) + x87_float(local->at_FC)) * 0.5);
			local->at_58.f = (float)x87_round(x87_round(x87_float(local->at_74.u) + x87_float(local->at_104[0])) * 0.5);
			time_left_ms = vcTrailPoint_time_left_ms(point_2);
			if (fade_elapsed_2 <= time_left_ms)
				color_3 = local->at_A4[0];
			else
			{
				fade_elapsed_2 -= time_left_ms;
				local->at_9C[0].u = fade_elapsed_2;
				f0 = (double)(int32_t)local->at_9C[0].u;
				if ((int32_t)fade_elapsed_2 < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				color_3 = x87_ftol(x87_round(x87_float(local->at_84.u) - x87_round(f0 * (double)local->at_B0[0]))) << 24;
			}
			vertex_3 += 0x18u;
			color_3 |= local->at_40.u;
			vertex_2 += 0x18u;
			local->at_78[0] = vertex_2;
			local->at_78[1] = vertex_3;
			view_point = local->at_B8[9];
			side_3 = local->at_B8[1];
			vertex = local->at_78[0];
			y = x87_round((double)Vector3_y(view_point) - (double)Vector3_y(side_3));
			t22 = x87_round((double)Vector3_z(view_point) - (double)Vector3_z(side_3));
			Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) - (double)Vector3_x(side_3));
			Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
			Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t22;
			view_point = local->at_EC[0];
			cross_side_3 = local->at_B8[3];
			vertex = local->at_78[1];
			y = x87_round((double)Vector3_y(view_point) - (double)Vector3_y(cross_side_3));
			t23 = x87_round((double)Vector3_z(view_point) - (double)Vector3_z(cross_side_3));
			Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) - (double)Vector3_x(cross_side_3));
			Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
			Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t23;
			u = local->at_4.f;
			ColorUvVertex_color(vertex_2) = color_3;
			ColorUvVertex_color(vertex_3) = color_3;
			ColorUvVertex_u(vertex_2) = u;
			ColorUvVertex_u(vertex_3) = u;
			ColorUvVertex_v(vertex_2) = 0.0f;
			ColorUvVertex_v(vertex_3) = 0.0f;
			vertex_3 += 0x18u;
			vertex_2 += 0x18u;
			local->at_78[0] = vertex_2;
			local->at_78[1] = vertex_3;
			view_point = local->at_88[2];
			side_3 = local->at_B8[5];
			vertex = local->at_78[0];
			y = x87_round((double)Vector3_y(view_point) + (double)Vector3_y(side_3));
			t24 = x87_round((double)Vector3_z(view_point) + (double)Vector3_z(side_3));
			Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) + (double)Vector3_x(side_3));
			Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
			Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t24;
			view_point = local->at_3C;
			cross_side_3 = local->at_5C;
			vertex = local->at_78[1];
			y = x87_round((double)Vector3_y(view_point) + (double)Vector3_y(cross_side_3));
			t25 = x87_round((double)Vector3_z(view_point) + (double)Vector3_z(cross_side_3));
			Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) + (double)Vector3_x(cross_side_3));
			Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
			Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t25;
			ecx = local->at_60[0].u;
			f0 = x87_round(x87_float(local->at_4.u) + 1.0);
			ColorUvVertex_color(vertex_2) = color_3;
			ColorUvVertex_color(vertex_3) = color_3;
			texture_coord_2 = local->at_4.f;
			local->at_4.f = (float)f0;
			texture_coord = texture_coord_2;
			ColorUvVertex_u(vertex_2) = texture_coord_2;
			edx = local->at_60[1].u;
			ColorUvVertex_u(vertex_3) = texture_coord;
			ColorUvVertex_v(vertex_2) = 1.0;
			ColorUvVertex_v(vertex_3) = 1.0;
			local->at_FC = local->at_6C.u;
			eax = local->at_18[1];
			local->at_EC[1] = ecx;
			ecx = local->at_74.u;
			local->at_8[1] = eax;
			points_left = local->at_88[1];
			local->at_EC[2] = edx;
			edx = local->at_18[0];
			local->at_104[0] = ecx;
			ecx = local->at_18[2];
			t26 = points_left;
			local->at_8[0] = edx;
			local->at_8[2] = ecx;
			local->at_88[1] = t26 - 1u;
		} while (t26 != 1u);
	}
	time_left_ms_2 = MEM32(local->at_78[2] + 0xCu);
	fade_elapsed = local->at_A4[2];
	if (fade_elapsed <= time_left_ms_2)
		color_3 = local->at_A4[0];
	else
	{
		fade_elapsed -= time_left_ms_2;
		local->at_3C = fade_elapsed;
		f0 = (double)(int32_t)local->at_3C;
		if ((int32_t)fade_elapsed < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		color_3 = x87_ftol(x87_round(x87_float(local->at_84.u) - x87_round(f0 * (double)local->at_B0[0]))) << 24;
	}
	color_3 |= local->at_40.u;
	vertex_3 += 0x18u;
	vertex_2 += 0x18u;
	local->at_78[0] = vertex_2;
	local->at_78[1] = vertex_3;
	local->at_3C = frame + 0x44u;
	local->at_5C = frame + 8u;
	view_point = local->at_5C;
	side_3 = local->at_3C;
	vertex = local->at_78[0];
	y = x87_round((double)Vector3_y(view_point) - (double)Vector3_y(side_3));
	t27 = x87_round((double)Vector3_z(view_point) - (double)Vector3_z(side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) - (double)Vector3_x(side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t27;
	local->at_3C = frame + 0x50u;
	local->at_5C = frame + 8u;
	view_point = local->at_5C;
	cross_side_3 = local->at_3C;
	vertex = local->at_78[1];
	y = x87_round((double)Vector3_y(view_point) - (double)Vector3_y(cross_side_3));
	t28 = x87_round((double)Vector3_z(view_point) - (double)Vector3_z(cross_side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) - (double)Vector3_x(cross_side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t28;
	u = local->at_4.f;
	ColorUvVertex_color(vertex_2) = color_3;
	ColorUvVertex_color(vertex_3) = color_3;
	ColorUvVertex_u(vertex_2) = u;
	ColorUvVertex_u(vertex_3) = u;
	ColorUvVertex_v(vertex_2) = 0.0f;
	ColorUvVertex_v(vertex_3) = 0.0f;
	vertex_3 += 0x18u;
	vertex_2 += 0x18u;
	local->at_78[0] = vertex_2;
	local->at_78[1] = vertex_3;
	local->at_3C = frame + 0x44u;
	local->at_5C = frame + 8u;
	view_point = local->at_5C;
	side_3 = local->at_3C;
	vertex = local->at_78[0];
	y = x87_round((double)Vector3_y(view_point) + (double)Vector3_y(side_3));
	t29 = x87_round((double)Vector3_z(view_point) + (double)Vector3_z(side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) + (double)Vector3_x(side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t29;
	local->at_3C = frame + 0x50u;
	local->at_5C = frame + 8u;
	view_point = local->at_5C;
	cross_side_3 = local->at_3C;
	vertex = local->at_78[1];
	y = x87_round((double)Vector3_y(view_point) + (double)Vector3_y(cross_side_3));
	t30 = x87_round((double)Vector3_z(view_point) + (double)Vector3_z(cross_side_3));
	Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_point) + (double)Vector3_x(cross_side_3));
	Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
	Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t30;
	ColorUvVertex_color(vertex_2) = color_3;
	ColorUvVertex_color(vertex_3) = color_3;
	u_2 = local->at_4.f;
	ColorUvVertex_u(vertex_2) = u_2;
	ColorUvVertex_u(vertex_3) = u_2;
	ColorUvVertex_v(vertex_2) = 1.0;
	vertex_count = local->at_14.u + 2u;
	ColorUvVertex_v(vertex_3) = 1.0;
	local->at_14.u = vertex_count;
	vertices = VertexBufferLockSpace(2u, vertex_count * 2u, frame);
	vertex_bytes = (vertex_count * 3u) << 3;
	local->at_3C = vertices;
	local->at_88[2] = vertex_bytes;
	local->at_5C = frame + 0x10Cu;
	x86_rep_movs32(local->at_3C, local->at_5C, local->at_88[2] >> 2);
	local->at_88[2] = vertex_bytes;
	local->at_5C = frame + 0x190Cu;
	local->at_3C = vertices + vertex_bytes;
	x86_rep_movs32(local->at_3C, local->at_5C, local->at_88[2] >> 2);
	DoNothing();
	camera_2 = camera_6;
	RenderMaterialBind(local->at_88[0] + 0xBCu, camera_2, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSetOrDefault(0u);
	WorldTransformSet(0u);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = 0u;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00147429u, 1, 0u);
	}
	edi = local->at_14.u;
	x86_call(D3DDevice_DrawVertices, 0x0014743Au, 3, 6u, local->at_0, edi);
	x86_call(D3DDevice_DrawVertices, 0x00147449u, 3, 6u, local->at_0 + edi, edi);
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00147463u, 1, eax);
	}
	result = WorldTransformSet(camera_2 + 0x150u);
	g_esp = g_esp + 0x3110u;
	return result;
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
