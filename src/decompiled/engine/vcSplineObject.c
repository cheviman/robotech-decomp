/**
 *    Name:        engine/vcSplineObject.c
 *    Description: the engine's vcSplineObject class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcSplineObject: allocates its 0xD4 bytes, zeroed, sets a vector of 1.0
   (Vector4Set) and starts its scene object (vcSceneObjectInit). */
uint32_t vcSplineObject_Create(uint32_t edx, uint32_t handle)
{
	uint32_t spline_object = 0, spline_object_2 = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012E95Du, 2, 1u, 0xD4u);
	spline_object = g_eax;
	spline_object_2 = spline_object;
	Vector4Set(spline_object_2 + 0xC0u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u);
	vcSceneObjectInit(handle_2, spline_object_2, 0x16u);
	return spline_object_2;
}

/* The destroy callback of vcSplineObject: lets go of the spline it refers to (+0xBC), takes it out of
   the scene and frees it. */
uint32_t vcSplineObject_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t result = 0, vc_spline_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_spline_object = object;
	vcObjectRelease(vcSplineObject_spline(vc_spline_object));
	vcSceneObjectRemove(handle_2, vc_spline_object);
	g_edx = edx;
	x86_call(crt_free, 0x0012E9C2u, 1, vc_spline_object);
	result = g_eax;
	return result;
}

/* Hands back the size of a vcSplineObject: 0xD4 bytes, and with a what to count the size of the spline
   it refers to. */
uint32_t vcSplineObject_GetSize(uint32_t object, uint32_t what)
{
	uint32_t size = 0, what_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	what_2 = what;
	if (what_2 == 0u)
		return 0xD4u;
	size = vcObjectGetSize(vcSplineObject_spline(object_2), what_2);
	size += 0xD4u;
	return size;
}

/* The reload callback of vcSplineObject: skips the 0x44 bytes the file holds of its own and reloads the
   spline it refers to (+0xBC). Hands back 1. */
uint32_t vcSplineObject_Reload(uint32_t file, uint32_t object)
{
	uint32_t file_2 = 0;

	file_2 = file;
	vcFileSkip(file_2, 0x44u);
	vcObjectReload(file_2, vcSplineObject_spline(object));
	return 1u;
}

/* Hands back how many points MeshDrawBezierSurface adds between the spline surface's control points, 1
   (0x1BAC58, never written). */
uint32_t vcSplineObjectGetSubdivisions(void)
{
	return vcSplineSubdivisions;
}

/* The vcSplineObject class copy: fills the new object from the given one (0x35 words), takes a reference
   on the spline it holds (+0xBC) and copies its scene object part (vcSceneObjectCopy). Hands back the
   new object. */
uint32_t vcSplineObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t spline_object = 0, vc_class = 0, vc_spline_object_handle = 0;

	vc_spline_object_handle = handle;
	if (vc_spline_object_handle != vcObjectCacheHandle)
	{
		if (vc_spline_object_handle == 0u || (vc_spline_object_handle & ~0xFFFFFFu) != 0u)
			spline_object = 0u;
		else
		{
			vc_class = vcClassByType(vc_spline_object_handle >> 16);
			vcObjectCacheHandle = vc_spline_object_handle;
			spline_object = MEM32((vc_spline_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = spline_object;
		}
	}
	else
		spline_object = vcObjectCacheData;
	x86_rep_movs32(spline_object, source, 0x35u);
	vcObjectAddRef(vcSplineObject_spline(spline_object));
	vcSceneObjectCopy(vc_spline_object_handle, source);
	return spline_object;
}

/* Queues a vcSplineObject for drawing: unless the caller says it is in view, classifies its box against
   the view planes and, when it is not behind them, appends a draw slot of 0x5C bytes with its transform,
   its handle and MeshDrawBezierSurface as the draw function. */
uint32_t vcSplineObjectQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	uint32_t zero = 0;
	uint32_t camera = 0, clip_flags = 0, draw_record = 0, ebx = 0, frame = 0, ignored = 0, spline_object = 0, vc_class = 0, vc_spline_object_handle = 0;
	uint32_t view_2 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	view_2 = view;
	vc_spline_object_handle = handle;
	ebx = 0u;
	if (vc_spline_object_handle != vcObjectCacheHandle)
	{
		if (vc_spline_object_handle == ebx || (vc_spline_object_handle & ~0xFFFFFFu) != 0u)
			spline_object = 0u;
		else
		{
			vc_class = vcClassByType(vc_spline_object_handle >> 16);
			vcObjectCacheHandle = vc_spline_object_handle;
			spline_object = MEM32((vc_spline_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = spline_object;
		}
	}
	else
		spline_object = vcObjectCacheData;
	clip_flags = 0x7Fu;
	if (visible == ebx)
	{
		view += 0x90u;
		PlaneSetTransformInverse(frame, view, spline_object, spline_object + 0x24u);
		BoxClassifyAgainstPlanes(frame, spline_object + 0x60u, &draw_record, &ignored);
		if (draw_record == ebx)
		{
			g_esp = g_esp + 0x60u;
			return draw_record;
		}
		zero = draw_record - 2u == 0u;
		clip_flags = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	camera = view_2;
	draw_record = ArrayAppendSlot(camera, camera, ebx);
	DrawRecord_draw(draw_record) = MeshDrawBezierSurface_VA;
	DrawRecord_object(draw_record) = vc_spline_object_handle;
	DrawRecord_part(draw_record) = ebx;
	DrawRecord_sort_order(draw_record) = 0x64;
	DrawRecord_sort_handle(draw_record) = ebx;
	DrawRecord_clip_flags(draw_record) = clip_flags;
	Matrix4x4_xx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[0];
	Matrix4x4_xy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[3];
	Matrix4x4_xz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[6];
	Matrix4x4_xw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_yx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[1];
	Matrix4x4_yy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[4];
	Matrix4x4_yz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[7];
	Matrix4x4_yw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_zx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[2];
	Matrix4x4_zy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[5];
	Matrix4x4_zz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(spline_object)[8];
	Matrix4x4_zw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_translation_x(DrawRecord_transform_VA(draw_record)) = vcSceneObject_position(spline_object)[0];
	Matrix4x4_translation_y(DrawRecord_transform_VA(draw_record)) = vcSceneObject_position(spline_object)[1];
	Matrix4x4_translation_z(DrawRecord_transform_VA(draw_record)) = vcSceneObject_position(spline_object)[2];
	Matrix4x4_translation_w(DrawRecord_transform_VA(draw_record)) = 1.0;
	g_esp = g_esp + 0x60u;
	return draw_record;
}

/* Sets the object's referenced spline at 0xBC, using vcObjectAddRef and vcObjectRelease on the old and
   new handles, and copies the referenced spline's bounds (0x10..0x24) into the object's 0x60..0x74
   bounds (or FLT_MAX/FLT_MIN when the handle is null) before calling
   SceneObjectInsertBoundsAndHitBounds. */
void SplineObjectSetSpline(uint32_t handle, uint32_t spline)
{
	uint32_t ignored = 0, ignored_3 = 0, vc_spline = 0, vc_spline_handle = 0, vc_spline_object = 0, vc_spline_object_2 = 0, vc_spline_object_handle = 0;

	vc_spline_object_handle = handle;
	if (vc_spline_object_handle != vcObjectCacheHandle)
	{
		if (vc_spline_object_handle == 0u || (vc_spline_object_handle & ~0xFFFFFFu) != 0u)
			vc_spline_object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_spline_object_handle;
			vc_spline_object = MEM32((vc_spline_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_spline_object_handle >> 16)));
			vcObjectCacheData = vc_spline_object;
			vc_spline_object_2 = vc_spline_object;
		}
	}
	else
		vc_spline_object_2 = vcObjectCacheData;
	vc_spline_handle = spline;
	if (vc_spline_handle != 0u)
	{
		vcObjectAddRef(vc_spline_handle);
		vcObjectRelease(vcSplineObject_spline(vc_spline_object_2));
		vcSplineObject_spline(vc_spline_object_2) = vc_spline_handle;
		if (vc_spline_handle != vcObjectCacheHandle)
		{
			if ((vc_spline_handle & ~0xFFFFFFu) != 0u)
				vc_spline = 0u;
			else
			{
				vcObjectCacheHandle = vc_spline_handle;
				vc_spline = MEM32((vc_spline_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_spline_handle >> 16)));
				vcObjectCacheData = vc_spline;
			}
		}
		else
			vc_spline = vcObjectCacheData;
		vcSceneObject_bounds_min(vc_spline_object_2)[0] = LevelBox_min_x(vcSpline_bounds_VA(vc_spline));
		vcSceneObject_bounds_min(vc_spline_object_2)[1] = LevelBox_min_y(vcSpline_bounds_VA(vc_spline));
		vcSceneObject_bounds_min(vc_spline_object_2)[2] = LevelBox_min_z(vcSpline_bounds_VA(vc_spline));
		vcSceneObject_bounds_max(vc_spline_object_2)[0] = LevelBox_max_x(vcSpline_bounds_VA(vc_spline));
		vcSceneObject_bounds_max(vc_spline_object_2)[1] = LevelBox_max_y(vcSpline_bounds_VA(vc_spline));
		vcSceneObject_bounds_max(vc_spline_object_2)[2] = LevelBox_max_z(vcSpline_bounds_VA(vc_spline));
		SceneObjectInsertBoundsAndHitBounds(vc_spline_object_2, vc_spline_object_2, vc_spline_object_2 + 0x24u, &ignored, &ignored_3);
		return;
	}
	vcSceneObject_bounds_min(vc_spline_object_2)[0] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_spline_object_2)[1] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_spline_object_2)[2] = 3.4028235e+38f;
	vcSceneObject_bounds_max(vc_spline_object_2)[0] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_spline_object_2)[1] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_spline_object_2)[2] = -3.4028235e+38f;
	vcObjectRelease(vcSplineObject_spline(vc_spline_object_2));
	vcSplineObject_spline(vc_spline_object_2) = vc_spline_handle;
	SceneObjectInsertBoundsAndHitBounds(vc_spline_object_2, vc_spline_object_2, vc_spline_object_2 + 0x24u, &ignored, &ignored_3);
}

/* Returns the spline object referenced by the object's 0xBC field, resolving the handle through
   vcClassByType and vcObjectCacheHandle/vcObjectCacheData. */
uint32_t SplineObjectGetSpline(uint32_t handle)
{
	uint32_t vc_spline_object = 0, vc_spline_object_handle = 0;

	vc_spline_object_handle = handle;
	if (vc_spline_object_handle == vcObjectCacheHandle)
		return vcSplineObject_spline(vcObjectCacheData);
	if (vc_spline_object_handle == 0u || (vc_spline_object_handle & ~0xFFFFFFu) != 0u)
		return MEM32(0xBCu);
	vcObjectCacheHandle = vc_spline_object_handle;
	vc_spline_object = MEM32((vc_spline_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_spline_object_handle >> 16)));
	vcObjectCacheData = vc_spline_object;
	return vcSplineObject_spline(vc_spline_object);
}

/* Evaluates the object's referenced spline (0xBC) at the given parameter, interpolating linearly between
   the spline's points (stride 0x2C, count-1 at +4, closed flag at +8, points array at +0x28), using the
   cubic branch when the point's 0x24 flag is 1, and transforms the result by the object's 0x24 transform
   via vcTransformPoint when requested; crt_floor is called for the parameter rounding. */
void SplineObjectEvaluatePoint(uint32_t handle, uint32_t position, uint32_t parameter, uint32_t to_world, uint32_t *p_ebx, uint32_t *p_esi)
{
	uint32_t closed = 0, edx = 0, frame = 0, next_node = 0, next_node_2 = 0, node = 0, node_2 = 0, nodes = 0, out_position = 0, point = 0, segment = 0, spline = 0, spline_object = 0, spline_object_2 = 0, spline_ref = 0, vc_class = 0, vc_spline_object_handle = 0;
	uint32_t stack_1FFFF8 = 0, position_3 = 0;
	float stack = 0;
	uint32_t t1 = 0, t11 = 0;
	float point_y = 0, point_z = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	position_3 = position;
	vc_spline_object_handle = handle;
	edx = vcObjectCacheHandle;
	if (vc_spline_object_handle != edx)
	{
		if (vc_spline_object_handle == 0u || (vc_spline_object_handle & ~0xFFFFFFu) != 0u)
		{
			spline_object = vcObjectCacheData;
			spline_object_2 = 0u;
		}
		else
		{
			edx = vc_spline_object_handle;
			vc_class = vcClassByType(vc_spline_object_handle >> 16);
			vcObjectCacheHandle = edx;
			spline_object = MEM32((vc_spline_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = spline_object;
			spline_object_2 = spline_object;
		}
	}
	else
	{
		spline_object = vcObjectCacheData;
		spline_object_2 = spline_object;
	}
	spline_ref = vcSplineObject_spline(spline_object_2);
	MEM32(frame + 0xCu) = *p_ebx;
	MEM32(frame + 8u) = *p_esi;
	if (spline_ref != edx)
	{
		if (spline_ref == 0u || (spline_ref & ~0xFFFFFFu) != 0u)
			spline = 0u;
		else
		{
			vcObjectCacheHandle = spline_ref;
			edx = vcClass_instances(vcClassByType(spline_ref >> 16));
			spline_ref = MEM32((spline_ref & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = spline_ref;
			spline = spline_ref;
		}
	}
	else
		spline = spline_object;
	f0 = x87_round((double)(int32_t)vcSpline_segment_count(spline) * x87_float(parameter));
	stack_1FFFF8 = float_to_bits((float)f0);
	MEMD(frame) = f0;
	g_ecx = spline_ref;
	g_edx = edx;
	x86_call(crt_floor, 0x0012EE37u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	spline_ref = g_ecx;
	edx = g_edx;
	f0_2 = x87_pop();
	stack = (float)x87_round(x87_float(stack_1FFFF8) - f0_2);
	MEMD(frame) = x87_float(stack_1FFFF8);
	g_ecx = spline_ref;
	g_edx = edx;
	x86_call(crt_floor, 0x0012EE4Bu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0_2 = x87_pop();
	segment = x87_ftol(f0_2);
	nodes = vcSpline_nodes(spline);
	closed = vcSpline_closed(spline);
	node = segment * 0x2Cu + nodes;
	MEM32(frame + 0x18u) = node;
	if (closed == 0u)
		next_node = node + 0x2Cu;
	else
	{
		t1 = segment;
		next_node = nodes;
		if (t1 != vcSpline_segment_count(spline) - 1u)
			next_node = node + 0x2Cu;
	}
	stack_1FFFF8 = next_node;
	if (vcSplineNode_curve(node) != 1u)
	{
		MEM32(frame + 0x14u) = frame + 0x1Cu;
		node_2 = MEM32(frame + 0x18u);
		next_node_2 = stack_1FFFF8;
		point = MEM32(frame + 0x14u);
		t2 = x87_round((double)Vector3_z(vcSplineNode_position_VA(next_node_2)) - (double)Vector3_z(vcSplineNode_position_VA(node_2)));
		t3 = x87_round(x87_round((double)Vector3_x(vcSplineNode_position_VA(next_node_2)) - (double)Vector3_x(vcSplineNode_position_VA(node_2))) * stack);
		t4 = x87_round(x87_round((double)Vector3_y(vcSplineNode_position_VA(next_node_2)) - (double)Vector3_y(vcSplineNode_position_VA(node_2))) * stack);
		t5 = x87_round(t2 * stack);
		t6 = x87_round(t3 + (double)Vector3_x(vcSplineNode_position_VA(node_2)));
		t7 = x87_round(t4 + (double)Vector3_y(vcSplineNode_position_VA(node_2)));
		t8 = x87_round(t5 + (double)Vector3_z(vcSplineNode_position_VA(node_2)));
		Vector3_x(point) = (float)t6;
		Vector3_y(point) = (float)t7;
		Vector3_z(point) = (float)t8;
	}
	else
	{
		f0 = x87_round(1.0 - stack);
		f1 = x87_round(x87_round(f0 * f0) * f0);
		f2 = x87_round(x87_round(x87_round(stack * 3.0) * f0) * f0);
		f3 = x87_round((double)stack * stack);
		stack_1FFFF8 = float_to_bits((float)x87_round(x87_round(3.0 * f3) * f0));
		f3 = x87_round(f3 * stack);
		MEMF(frame + 0x1Cu) = (float)x87_round(x87_round(x87_round(x87_round(x87_float(stack_1FFFF8) * (double)Vector3_x(vcSplineNode_handle_in_VA(next_node))) + x87_round(f2 * (double)Vector3_x(vcSplineNode_handle_out_VA(node)))) + x87_round(f3 * (double)Vector3_x(vcSplineNode_position_VA(next_node)))) + x87_round(f1 * (double)Vector3_x(vcSplineNode_position_VA(node))));
		MEMF(frame + 0x20u) = (float)x87_round(x87_round(x87_round(x87_round(f3 * (double)Vector3_y(vcSplineNode_position_VA(next_node))) + x87_round(x87_float(stack_1FFFF8) * (double)Vector3_y(vcSplineNode_handle_in_VA(next_node)))) + x87_round(f2 * (double)Vector3_y(vcSplineNode_handle_out_VA(node)))) + x87_round(f1 * (double)Vector3_y(vcSplineNode_position_VA(node))));
		t9 = x87_round(x87_round(f3 * (double)Vector3_z(vcSplineNode_position_VA(next_node))) + x87_round(x87_float(stack_1FFFF8) * (double)Vector3_z(vcSplineNode_handle_in_VA(next_node))));
		t10 = x87_round(t9 + x87_round(f2 * (double)Vector3_z(vcSplineNode_handle_out_VA(node))));
		MEMF(frame + 0x24u) = (float)x87_round(t10 + x87_round(f1 * (double)Vector3_z(vcSplineNode_position_VA(node))));
	}
	*p_esi = MEM32(frame + 8u);
	t11 = to_world;
	out_position = position_3;
	*p_ebx = MEM32(frame + 0xCu);
	if (t11 == 0u)
	{
		point_y = MEMF(frame + 0x20u);
		point_z = MEMF(frame + 0x24u);
		Vector3_x(out_position) = (float)FLOAT_AT(frame + 0x1Cu);
		Vector3_y(out_position) = point_y;
		Vector3_z(out_position) = point_z;
		g_esp = g_esp + 0x28u;
		return;
	}
	MEM32(frame + 0xCu) = spline_object_2 + 0x24u;
	MEM32(frame + 8u) = frame + 0x1Cu;
	MEM32(frame + 4u) = spline_object_2;
	MEM32(frame) = out_position;
	vcTransformPoint(MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u), MEM32(frame + 0xCu));
	g_esp = g_esp + 0x28u;
}

/* The vcSplineObject class load: reads its position, its rotation matrix, one quad of numbers (+0xC0)
   and one word (+0xD0), loads the vcSpline it follows (SplineObjectSetSpline), reads its scene flags
   (+0x90) from version 2 on, and sets its transform. Hands back 1. */
uint32_t vcSplineObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, object_2 = 0, object_handle = 0, object_handle_2 = 0, position = 0;
	uint32_t version_2 = 0, handle_2 = 0;

	handle_2 = handle;
	version_2 = version;
	file_2 = file;
	object_2 = object;
	position = object_2 + 0x24u;
	FileReadTriples(file_2, position, 1u, &ignored, &ignored_2);
	FileReadMatrix(file_2, object_2);
	FileReadQuads(file_2, object_2 + 0xC0u, 1u);
	vcFileReadU32(file_2, object_2 + 0xD0u);
	object_handle = vcObjectLoad(file_2);
	object_handle_2 = object_handle;
	SplineObjectSetSpline(handle_2, object_handle_2);
	vcObjectRelease(object_handle_2);
	if (version_2 >= 2u)
		vcFileReadU32(file_2, object_2 + 0x90u);
	SceneObjectSetTransform(handle_2, object_2, position);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t name_word;
	uint32_t name_word_2;
	uint32_t name_word_3;
	uint16_t name_halfword;
	uint8_t name_byte;
	uint8_t gap_13[21];
	uint32_t at_28;
	uint8_t gap_2C[4];
	uint32_t at_30[6];
	uint8_t gap_48[4];
	uint32_t at_4C;
	uint8_t gap_50[4];
	uint32_t at_54;
	uint8_t gap_58[12];
	uint32_t at_64;
	uint8_t gap_68[20];
	uint32_t at_7C;
} vcSplineObject_Register_Locals;

/* Registers the vcSplineObject class (type 5, room for 0x20 objects) with its callbacks, and its object
   type for the scene (vcSceneObjectRegisterType) with vcSplineObjectQueueDraw as its draw. */
uint32_t vcSplineObject_Register(void)
{
	vcSplineObject_Register_Locals *local = NULL;
	uint8_t name_byte = 0;
	uint16_t name_halfword = 0;
	uint32_t class_info = 0, frame = 0, name_word = 0, name_word_2 = 0, name_word_3 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcSplineObject_Register_Locals *)XBOX_PTR(frame);
	name_word = MEM32(VcSplineObjectText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_word_2 = MEM32(VcSplineObjectText_VA);
	name_word_3 = MEM32(VcSplineObjectText_VA + 0x4u);
	local->name_word_3 = name_word;
	local->name_word = name_word_2;
	name_halfword = MEM16(VcSplineObjectText_VA + 0xCu);
	local->name_word_2 = name_word_3;
	name_byte = MEM8(VcSplineObjectText_VA + 0xEu);
	class_info = frame;
	local->at_30[0] = 4u;
	local->at_30[3] = MultiSubObjectCollectChanged_VA;
	local->at_54 = vcSplineObject_GetSize_VA;
	local->at_30[1] = vcSplineObject_Create_VA;
	local->at_4C = vcSplineObject_Copy_VA;
	local->at_30[2] = vcSplineObject_Destroy_VA;
	local->at_30[4] = vcSplineObject_Load_VA;
	local->at_30[5] = vcSplineObject_Reload_VA;
	local->at_0 = 5u;
	local->name_halfword = name_halfword;
	local->name_byte = name_byte;
	local->at_28 = 2u;
	vcRegisterClass(class_info, 0x20u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_64 = vcSplineObjectQueueDraw_VA;
	vcSceneObjectRegisterType(5u, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
	return class_info;
}

void vcSplineObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObject_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSplineObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObject_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSplineObject_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObject_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSplineObject_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObject_Reload(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSplineObjectGetSubdivisions_entry(void)
{
	g_eax = vcSplineObjectGetSubdivisions();
	g_esp += 4u;
}

void vcSplineObject_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObject_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSplineObjectQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObjectQueueDraw(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineObjectSetSpline_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineObjectSetSpline(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SplineObjectGetSpline_entry(void)
{
	g_eax = SplineObjectGetSpline(ARG32(0));
	g_esp += 4u;
}

void SplineObjectEvaluatePoint_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	SplineObjectEvaluatePoint(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &ebx_out, &esi_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void vcSplineObject_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSplineObject_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSplineObject_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcSplineObject_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
