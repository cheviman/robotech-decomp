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
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, out = 0, size = 0, w = 0, x = 0, y = 0, z = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0xD4u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012E95Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	w = 0x3F800000u;
	z = 0x3F800000u;
	esi = eax;
	y = 0x3F800000u;
	x = 0x3F800000u;
	out = esi + 0xC0u;
	Vector4Set(out, x, y, z, w);
	flags = 0x16u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x0012E98Cu, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The destroy callback of vcSplineObject: lets go of the spline it refers to (+0xBC), takes it out of
   the scene and frees it. */
uint32_t vcSplineObject_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, spline = 0, vc_spline_object = 0, vc_spline_object_2 = 0, vc_spline_object_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_spline_object = object;
	spline = vcSplineObject_spline(vc_spline_object);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0012E9B1u, 1, spline);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_spline_object_3 = vc_spline_object;
	handle = saved_handle;
	g_edx = edx;
	x86_call(vcSceneObjectRemove_entry, 0x0012E9BCu, 2, handle, vc_spline_object_3);
	edx = g_edx;
	vc_spline_object_2 = vc_spline_object;
	g_edx = edx;
	x86_call(crt_free, 0x0012E9C2u, 1, vc_spline_object_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* Hands back the size of a vcSplineObject: 0xD4 bytes, and with a what to count the size of the spline
   it refers to. */
uint32_t vcSplineObject_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, handle = 0, what_2 = 0, what_3 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	what_2 = what;
	if (what_2 == 0u)
	{
		eax = 0xD4u;
		return eax;
	}
	what_3 = what_2;
	handle = MEM32(saved_object + 0xBCu);
	eax = x86_call(vcObjectGetSize_entry, 0x0012E9E9u, 2, handle, what_3);
	eax += 0xD4u;
	return eax;
}

/* The reload callback of vcSplineObject: skips the 0x44 bytes the file holds of its own and reloads the
   spline it refers to (+0xBC). Hands back 1. */
uint32_t vcSplineObject_Reload(uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, file_2 = 0, file_3 = 0, handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	file_2 = file;
	bytes = 0x44u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x0012EA0Du, 2, file_3, bytes);
	handle = MEM32(saved_object + 0xBCu);
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x0012EA1Eu, 2, file_3, handle);
	eax = 1u;
	return eax;
}

/* Hands back how many points MeshDrawBezierSurface adds between the spline surface's control points, 1
   (0x1BAC58, never written). */
uint32_t vcSplineObjectGetSubdivisions(void)
{
	uint32_t eax = 0;

	eax = vcSplineSubdivisions;
	return eax;
}

/* The vcSplineObject class copy: fills the new object from the given one (0x35 words), takes a reference
   on the spline it holds (+0xBC) and copies its scene object part (vcSceneObjectCopy). Hands back the
   new object. */
uint32_t vcSplineObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, from = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_source = 0;

	saved_source = source;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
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
	x86_rep_movs32(ebx, source, 0x35u);
	handle = MEM32(ebx + 0xBCu);
	x86_call(vcObjectAddRef_entry, 0x0012EAABu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	from = saved_source;
	handle = handle_2;
	x86_call(vcSceneObjectCopy_entry, 0x0012EAB6u, 2, handle, from);
	eax = ebx;
	return eax;
}

/* Queues a vcSplineObject for drawing: unless the caller says it is in view, classifies its box against
   the view planes and, when it is not behind them, appends a draw slot of 0x5C bytes with its transform,
   its handle and MeshDrawBezierSurface as the draw function. */
uint32_t vcSplineObjectQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, box = 0, draw_record = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, list_index = 0, new_planes = 0, planes = 0, position = 0, rotation = 0;
	uint32_t saved_view = 0;

	g_esp = g_esp - 0x60u;
	saved_view = view;
	handle_2 = handle;
	ebx = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ebx || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	ebp = 0x7Fu;
	if (visible == ebx)
	{
		position = esi + 0x24u;
		rotation = esi;
		view += 0x90u;
		new_planes = g_esp;
		PlaneSetTransformInverse(new_planes, view, rotation, position);
		box = esi + 0x60u;
		planes = g_esp;
		BoxClassifyAgainstPlanes(planes, box, &draw_record, &ignored);
		if (draw_record == ebx)
		{
			g_esp = g_esp + 0x60u;
			return draw_record;
		}
		zero = draw_record - 2u == 0u;
		ebp = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	edx = saved_view;
	list_index = ebx;
	arg0 = edx;
	draw_record = ArrayAppendSlot(edx, arg0, list_index);
	DrawRecord_draw(draw_record) = 0x142F10u;
	DrawRecord_object(draw_record) = handle_2;
	MEM32(draw_record + 0x48u) = ebx;
	DrawRecord_sort_order(draw_record) = 0x64;
	DrawRecord_sort_handle(draw_record) = ebx;
	MEM32(draw_record + 0x54u) = ebp;
	Matrix4x4_xx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi);
	Matrix4x4_xy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0xCu);
	Matrix4x4_xz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x18u);
	Matrix4x4_xw_BITS(DrawRecord_transform_VA(draw_record)) = ebx;
	Matrix4x4_yx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 4u);
	Matrix4x4_yy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x10u);
	Matrix4x4_yz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x1Cu);
	Matrix4x4_yw_BITS(DrawRecord_transform_VA(draw_record)) = ebx;
	Matrix4x4_zx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 8u);
	Matrix4x4_zy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x14u);
	Matrix4x4_zz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x20u);
	Matrix4x4_zw_BITS(DrawRecord_transform_VA(draw_record)) = ebx;
	Matrix4x4_translation_x_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x24u);
	Matrix4x4_translation_y_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x28u);
	Matrix4x4_translation_z_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x2Cu);
	Matrix4x4_translation_w_BITS(DrawRecord_transform_VA(draw_record)) = 0x3F800000u;
	g_esp = g_esp + 0x60u;
	return draw_record;
}

/* Sets the object's referenced spline at 0xBC, using vcObjectAddRef and vcObjectRelease on the old and
   new handles, and copies the referenced spline's bounds (0x10..0x24) into the object's 0x60..0x74
   bounds (or FLT_MAX/FLT_MIN when the handle is null) before calling
   SceneObjectInsertBoundsAndHitBounds. */
void SplineObjectSetSpline(uint32_t handle, uint32_t spline)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, position = 0, rotation = 0, spline_2 = 0;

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
	spline_2 = spline;
	if (spline_2 != 0u)
	{
		handle = spline_2;
		x86_call(vcObjectAddRef_entry, 0x0012EC88u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = MEM32(esi + 0xBCu);
		x86_call(vcObjectRelease_entry, 0x0012EC94u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi + 0xBCu) = spline_2;
		if (spline_2 != vcObjectCacheHandle)
		{
			if ((spline_2 & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				vcObjectCacheHandle = spline_2;
				eax = MEM32((spline_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(spline_2 >> 16) + 0x6Cu));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		MEM32(esi + 0x60u) = MEM32(eax + 0x10u);
		MEM32(esi + 0x64u) = MEM32(eax + 0x14u);
		MEM32(esi + 0x68u) = MEM32(eax + 0x18u);
		MEM32(esi + 0x6Cu) = MEM32(eax + 0x1Cu);
		position = esi + 0x24u;
		MEM32(esi + 0x70u) = MEM32(eax + 0x20u);
		rotation = esi;
		object = esi;
		MEM32(esi + 0x74u) = MEM32(eax + 0x24u);
		SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_3);
		return;
	}
	MEM32(esi + 0x60u) = 0x7F7FFFFFu;
	MEM32(esi + 0x64u) = 0x7F7FFFFFu;
	MEM32(esi + 0x68u) = 0x7F7FFFFFu;
	MEM32(esi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x70u) = 0xFF7FFFFFu;
	MEM32(esi + 0x74u) = 0xFF7FFFFFu;
	handle = MEM32(esi + 0xBCu);
	x86_call(vcObjectRelease_entry, 0x0012EC6Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	position = esi + 0x24u;
	rotation = esi;
	object = esi;
	MEM32(esi + 0xBCu) = spline_2;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_3);
}

/* Returns the spline object referenced by the object's 0xBC field, resolving the handle through
   vcClassByType and vcObjectCacheHandle/vcObjectCacheData. */
uint32_t SplineObjectGetSpline(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + 0xBCu);
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(0xBCu);
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	eax = MEM32(eax + 0xBCu);
	return eax;
}

/* Evaluates the object's referenced spline (0xBC) at the given parameter, interpolating linearly between
   the spline's points (stride 0x2C, count-1 at +4, closed flag at +8, points array at +0x28), using the
   cubic branch when the point's 0x24 flag is 1, and transforms the result by the object's 0x24 transform
   via vcTransformPoint when requested; crt_floor is called for the parameter rounding. */
void SplineObjectEvaluatePoint(uint32_t handle, uint32_t position, uint32_t parameter, uint32_t to_world, uint32_t *p_ebx, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	uint32_t t1 = 0, t2 = 0, t12 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, f3 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = position;
	MEM32(g_esp + 0xCu) = parameter;
	MEM32(g_esp + 0x10u) = to_world;
	eax = MEM32(g_esp + 4u);
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi_2 = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			edi_2 = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi_2 = eax;
	}
	ecx = MEM32(edi_2 + 0xBCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			edx = MEM32(vcClassByType(ecx >> 16) + 0x6Cu);
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = ecx;
			esi_2 = ecx;
		}
	}
	else
		esi_2 = eax;
	g_esp = g_esp - 8u;
	f0 = x87_round((double)(int32_t)MEM32(esi_2 + 4u) * FLOAT_AT(g_esp + 0x34u));
	MEMF(g_esp + 0x34u) = (float)f0;
	MEMD(g_esp) = f0;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x0012EE37u, 0);
	ecx = g_ecx;
	edx = g_edx;
	f0_2 = x87_pop();
	MEMF(g_esp + 0x2Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) - f0_2);
	MEMD(g_esp) = FLOAT_AT(g_esp + 0x34u);
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x0012EE4Bu, 0);
	f0_2 = x87_pop();
	g_esp = g_esp + 8u;
	eax = x87_ftol(f0_2);
	edx = MEM32(esi_2 + 0x28u);
	ebx_2 = MEM32(esi_2 + 8u);
	ecx = eax * 0x2Cu + edx;
	MEM32(g_esp + 0x10u) = ecx;
	if (ebx_2 == 0u)
		eax = ecx + 0x2Cu;
	else
	{
		t1 = eax;
		eax = edx;
		if (t1 != MEM32(esi_2 + 4u) - 1u)
			eax = ecx + 0x2Cu;
	}
	t2 = MEM32(ecx + 0x24u);
	MEM32(g_esp + 0x2Cu) = eax;
	if (t2 != 1u)
	{
		MEM32(g_esp + 0xCu) = g_esp + 0x14u;
		ebx_2 = MEM32(g_esp + 0x10u);
		ecx = MEM32(g_esp + 0x2Cu);
		eax = MEM32(g_esp + 0xCu);
		t3 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx_2 + 8u));
		t4 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx_2)) * FLOAT_AT(g_esp + 0x24u));
		t5 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx_2 + 4u)) * FLOAT_AT(g_esp + 0x24u));
		t6 = x87_round(t3 * FLOAT_AT(g_esp + 0x24u));
		t7 = x87_round(t4 + FLOAT_AT(ebx_2));
		t8 = x87_round(t5 + FLOAT_AT(ebx_2 + 4u));
		t9 = x87_round(t6 + FLOAT_AT(ebx_2 + 8u));
		MEMF(eax) = (float)t7;
		MEMF(eax + 4u) = (float)t8;
		MEMF(eax + 8u) = (float)t9;
	}
	else
	{
		f0 = x87_round(1.0 - FLOAT_AT(g_esp + 0x24u));
		f1 = x87_round(x87_round(f0 * f0) * f0);
		f2 = x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x24u) * 3.0) * f0) * f0);
		f3 = x87_round(FLOAT_AT(g_esp + 0x24u) * FLOAT_AT(g_esp + 0x24u));
		MEMF(g_esp + 0x2Cu) = (float)x87_round(x87_round(3.0 * f3) * f0);
		f3 = x87_round(f3 * FLOAT_AT(g_esp + 0x24u));
		MEMF(g_esp + 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x2Cu) * FLOAT_AT(eax + 0xCu)) + x87_round(f2 * FLOAT_AT(ecx + 0x18u))) + x87_round(f3 * FLOAT_AT(eax))) + x87_round(f1 * FLOAT_AT(ecx)));
		MEMF(g_esp + 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f3 * FLOAT_AT(eax + 4u)) + x87_round(FLOAT_AT(g_esp + 0x2Cu) * FLOAT_AT(eax + 0x10u))) + x87_round(f2 * FLOAT_AT(ecx + 0x1Cu))) + x87_round(f1 * FLOAT_AT(ecx + 4u)));
		t10 = x87_round(x87_round(f3 * FLOAT_AT(eax + 8u)) + x87_round(FLOAT_AT(g_esp + 0x2Cu) * FLOAT_AT(eax + 0x14u)));
		t11 = x87_round(t10 + x87_round(f2 * FLOAT_AT(ecx + 0x20u)));
		MEMF(g_esp + 0x1Cu) = (float)x87_round(t11 + x87_round(f1 * FLOAT_AT(ecx + 8u)));
	}
	esi_2 = MEM32(g_esp);
	t12 = MEM32(g_esp + 0x30u);
	g_esp = g_esp + 4u;
	eax = MEM32(g_esp + 0x24u);
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	if (t12 == 0u)
	{
		ecx = MEM32(g_esp + 0x10u);
		edx = MEM32(g_esp + 0x14u);
		MEMF(eax) = (float)FLOAT_AT(g_esp + 0xCu);
		MEM32(eax + 4u) = ecx;
		MEM32(eax + 8u) = edx;
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 0x14u;
		*p_ebx = ebx_2;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x24u;
	edx = g_esp + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(vcTransformPoint_entry, 0x0012EF87u, 0);
	g_esp = g_esp + 0x10u;
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0x14u;
	*p_ebx = ebx_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* The vcSplineObject class load: reads its position, its rotation matrix, one quad of numbers (+0xC0)
   and one word (+0xD0), loads the vcSpline it follows (SplineObjectSetSpline), reads its scene flags
   (+0x90) from version 2 on, and sets its transform. Hands back 1. */
uint32_t vcSplineObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp = 0, ebx = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_2 = 0, position = 0, spline = 0, to = 0;
	uint32_t saved_version = 0, saved_handle = 0;

	saved_handle = handle;
	saved_version = version;
	file_2 = file;
	object_2 = object;
	count = 1u;
	ebp = object_2 + 0x24u;
	buffer = ebp;
	file_3 = file_2;
	FileReadTriples(file_3, buffer, count, &ignored, &ignored_2);
	buffer = object_2;
	file_3 = file_2;
	FileReadMatrix(file_3, buffer);
	count = 1u;
	buffer = object_2 + 0xC0u;
	file_3 = file_2;
	FileReadQuads(file_3, buffer, count);
	to = object_2 + 0xD0u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0012F24Bu, 2, file_3, to);
	ignored_2 = g_edx;
	file_3 = file_2;
	eax = x86_call(vcObjectLoad_entry, 0x0012F251u, 1, file_3);
	ebx = eax;
	spline = ebx;
	handle = saved_handle;
	SplineObjectSetSpline(handle, spline);
	handle = ebx;
	x86_call(vcObjectRelease_entry, 0x0012F264u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	if (saved_version >= 2u)
	{
		to = object_2 + 0x90u;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x0012F27Du, 2, file_3, to);
		ignored_2 = g_edx;
	}
	position = ebp;
	matrix = object_2;
	handle = saved_handle;
	SceneObjectSetTransform(handle, matrix, position);
	eax = 1u;
	return eax;
}

/* Registers the vcSplineObject class (type 5, room for 0x20 objects) with its callbacks, and its object
   type for the scene (vcSceneObjectRegisterType) with vcSplineObjectQueueDraw as its draw. */
uint32_t vcSplineObject_Register(void)
{
	uint8_t ecx_2 = 0;
	uint16_t eax_2 = 0;
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, functions = 0, type = 0;

	edx = MEM32(VcSplineObjectText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(VcSplineObjectText_VA);
	ecx = MEM32(VcSplineObjectText_VA + 0x4u);
	MEM32(g_esp + 0xCu) = edx;
	MEM32(g_esp + 4u) = eax;
	eax_2 = MEM16(VcSplineObjectText_VA + 0xCu);
	MEM32(g_esp + 8u) = ecx;
	ecx_2 = MEM8(VcSplineObjectText_VA + 0xEu);
	edx = g_esp;
	capacity = 0x20u;
	desc = edx;
	MEM32(g_esp + 0x30u) = 4u;
	MEM32(g_esp + 0x3Cu) = 0x121FC0u;
	MEM32(g_esp + 0x54u) = 0x12E9D0u;
	MEM32(g_esp + 0x34u) = 0x12E950u;
	MEM32(g_esp + 0x4Cu) = 0x12EA40u;
	MEM32(g_esp + 0x38u) = 0x12E9A0u;
	MEM32(g_esp + 0x40u) = 0x12F210u;
	MEM32(g_esp + 0x44u) = 0x12EA00u;
	MEM32(g_esp) = 5u;
	MEM16(g_esp + 0x10u) = eax_2;
	MEM8(g_esp + 0x12u) = ecx_2;
	MEM32(g_esp + 0x28u) = 2u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0012F342u, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 5u;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x12EAC0u;
	x86_call(vcSceneObjectRegisterType_entry, 0x0012F36Eu, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return edx;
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
	uint32_t ebp_kept = g_ebp;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SplineObjectEvaluatePoint(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &ebx_out, &esi_out, &edi_out);
	g_ebp = ebp_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
