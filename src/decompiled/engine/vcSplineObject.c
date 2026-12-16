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
	uint32_t eax = 0, esi = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012E95Du, 2, 1u, 0xD4u);
	eax = g_eax;
	esi = eax;
	Vector4Set(esi + 0xC0u, 0x3F800000u, 0x3F800000u, 0x3F800000u, 0x3F800000u);
	vcSceneObjectInit(handle_2, esi, 0x16u);
	return esi;
}

/* The destroy callback of vcSplineObject: lets go of the spline it refers to (+0xBC), takes it out of
   the scene and frees it. */
uint32_t vcSplineObject_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, vc_spline_object = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_spline_object = object;
	vcObjectRelease(vcSplineObject_spline(vc_spline_object));
	vcSceneObjectRemove(handle_2, vc_spline_object);
	g_edx = edx;
	x86_call(crt_free, 0x0012E9C2u, 1, vc_spline_object);
	eax = g_eax;
	return eax;
}

/* Hands back the size of a vcSplineObject: 0xD4 bytes, and with a what to count the size of the spline
   it refers to. */
uint32_t vcSplineObject_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, what_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	what_2 = what;
	if (what_2 == 0u)
		return 0xD4u;
	eax = vcObjectGetSize(MEM32(object_2 + 0xBCu), what_2);
	eax += 0xD4u;
	return eax;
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
	uint32_t ebx = 0, handle_2 = 0, vc_class = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	x86_rep_movs32(ebx, source, 0x35u);
	vcObjectAddRef(MEM32(ebx + 0xBCu));
	vcSceneObjectCopy(handle_2, source);
	return ebx;
}

/* Queues a vcSplineObject for drawing: unless the caller says it is in view, classifies its box against
   the view planes and, when it is not behind them, appends a draw slot of 0x5C bytes with its transform,
   its handle and MeshDrawBezierSurface as the draw function. */
uint32_t vcSplineObjectQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	uint32_t zero = 0;
	uint32_t draw_record = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, vc_class = 0;
	uint32_t view_2 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	view_2 = view;
	handle_2 = handle;
	ebx = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == ebx || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	ebp = 0x7Fu;
	if (visible == ebx)
	{
		view += 0x90u;
		PlaneSetTransformInverse(frame, view, esi, esi + 0x24u);
		BoxClassifyAgainstPlanes(frame, esi + 0x60u, &draw_record, &ignored);
		if (draw_record == ebx)
		{
			g_esp = g_esp + 0x60u;
			return draw_record;
		}
		zero = draw_record - 2u == 0u;
		ebp = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	edx = view_2;
	draw_record = ArrayAppendSlot(edx, edx, ebx);
	DrawRecord_draw(draw_record) = MeshDrawBezierSurface_VA;
	DrawRecord_object(draw_record) = handle_2;
	DrawRecord_part(draw_record) = ebx;
	DrawRecord_sort_order(draw_record) = 0x64;
	DrawRecord_sort_handle(draw_record) = ebx;
	MEM32(draw_record + 0x54u) = ebp;
	Matrix4x4_xx(DrawRecord_transform_VA(draw_record)) = MEMF(esi);
	Matrix4x4_xy(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0xCu);
	Matrix4x4_xz(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x18u);
	Matrix4x4_xw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_yx(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 4u);
	Matrix4x4_yy(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x10u);
	Matrix4x4_yz(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x1Cu);
	Matrix4x4_yw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_zx(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 8u);
	Matrix4x4_zy(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x14u);
	Matrix4x4_zz(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x20u);
	Matrix4x4_zw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_translation_x(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x24u);
	Matrix4x4_translation_y(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x28u);
	Matrix4x4_translation_z(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x2Cu);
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
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_3 = 0, spline_2 = 0, vc_object_cache_data = 0;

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
	spline_2 = spline;
	if (spline_2 != 0u)
	{
		vcObjectAddRef(spline_2);
		vcObjectRelease(MEM32(esi + 0xBCu));
		MEM32(esi + 0xBCu) = spline_2;
		if (spline_2 != vcObjectCacheHandle)
		{
			if ((spline_2 & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				vcObjectCacheHandle = spline_2;
				eax = MEM32((spline_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(spline_2 >> 16)));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		MEM32(esi + 0x60u) = MEM32(eax + 0x10u);
		MEM32(esi + 0x64u) = MEM32(eax + 0x14u);
		MEM32(esi + 0x68u) = MEM32(eax + 0x18u);
		MEM32(esi + 0x6Cu) = MEM32(eax + 0x1Cu);
		MEM32(esi + 0x70u) = MEM32(eax + 0x20u);
		MEM32(esi + 0x74u) = MEM32(eax + 0x24u);
		SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
		return;
	}
	MEM32(esi + 0x60u) = 0x7F7FFFFFu;
	MEM32(esi + 0x64u) = 0x7F7FFFFFu;
	MEM32(esi + 0x68u) = 0x7F7FFFFFu;
	MEM32(esi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x70u) = 0xFF7FFFFFu;
	MEM32(esi + 0x74u) = 0xFF7FFFFFu;
	vcObjectRelease(MEM32(esi + 0xBCu));
	MEM32(esi + 0xBCu) = spline_2;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
}

/* Returns the spline object referenced by the object's 0xBC field, resolving the handle through
   vcClassByType and vcObjectCacheHandle/vcObjectCacheData. */
uint32_t SplineObjectGetSpline(uint32_t handle)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + 0xBCu);
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return MEM32(0xBCu);
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return MEM32(vc_object_cache_data + 0xBCu);
}

/* Evaluates the object's referenced spline (0xBC) at the given parameter, interpolating linearly between
   the spline's points (stride 0x2C, count-1 at +4, closed flag at +8, points array at +0x28), using the
   cubic branch when the point's 0x24 flag is 1, and transforms the result by the object's 0x24 transform
   via vcTransformPoint when requested; crt_floor is called for the parameter rounding. */
void SplineObjectEvaluatePoint(uint32_t handle, uint32_t position, uint32_t parameter, uint32_t to_world, uint32_t *p_ebx, uint32_t *p_esi)
{
	uint32_t ebx = *p_ebx;
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, frame = 0, handle_2 = 0, vc_class = 0, vc_instance = 0;
	uint32_t stack_1FFFF8 = 0, position_3 = 0;
	float stack = 0;
	uint32_t t1 = 0, t11 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	position_3 = position;
	handle_2 = handle;
	vc_instance = vcObjectCacheHandle;
	if (handle_2 != vc_instance)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			vc_instance = handle_2;
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = vc_instance;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	ecx = MEM32(edi + 0xBCu);
	MEM32(frame + 0xCu) = ebx;
	MEM32(frame + 8u) = esi;
	if (ecx != vc_instance)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			vc_instance = vcClass_instances(vcClassByType(ecx >> 16));
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = ecx;
			esi_2 = ecx;
		}
	}
	else
		esi_2 = eax;
	f0 = x87_round((double)(int32_t)MEM32(esi_2 + 4u) * x87_float(parameter));
	stack_1FFFF8 = float_to_bits((float)f0);
	MEMD(frame) = f0;
	g_ecx = ecx;
	g_edx = vc_instance;
	x86_call(crt_floor, 0x0012EE37u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	ecx = g_ecx;
	vc_instance = g_edx;
	f0_2 = x87_pop();
	stack = (float)x87_round(x87_float(stack_1FFFF8) - f0_2);
	MEMD(frame) = x87_float(stack_1FFFF8);
	g_ecx = ecx;
	g_edx = vc_instance;
	x86_call(crt_floor, 0x0012EE4Bu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0_2 = x87_pop();
	eax = x87_ftol(f0_2);
	edx = MEM32(esi_2 + 0x28u);
	ebx_2 = MEM32(esi_2 + 8u);
	ecx = eax * 0x2Cu + edx;
	MEM32(frame + 0x18u) = ecx;
	if (ebx_2 == 0u)
		eax = ecx + 0x2Cu;
	else
	{
		t1 = eax;
		eax = edx;
		if (t1 != MEM32(esi_2 + 4u) - 1u)
			eax = ecx + 0x2Cu;
	}
	stack_1FFFF8 = eax;
	if (MEM32(ecx + 0x24u) != 1u)
	{
		MEM32(frame + 0x14u) = frame + 0x1Cu;
		ebx_2 = MEM32(frame + 0x18u);
		ecx = stack_1FFFF8;
		eax = MEM32(frame + 0x14u);
		t2 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx_2 + 8u));
		t3 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx_2)) * stack);
		t4 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx_2 + 4u)) * stack);
		t5 = x87_round(t2 * stack);
		t6 = x87_round(t3 + FLOAT_AT(ebx_2));
		t7 = x87_round(t4 + FLOAT_AT(ebx_2 + 4u));
		t8 = x87_round(t5 + FLOAT_AT(ebx_2 + 8u));
		MEMF(eax) = (float)t6;
		MEMF(eax + 4u) = (float)t7;
		MEMF(eax + 8u) = (float)t8;
	}
	else
	{
		f0 = x87_round(1.0 - stack);
		f1 = x87_round(x87_round(f0 * f0) * f0);
		f2 = x87_round(x87_round(x87_round(stack * 3.0) * f0) * f0);
		f3 = x87_round((double)stack * stack);
		stack_1FFFF8 = float_to_bits((float)x87_round(x87_round(3.0 * f3) * f0));
		f3 = x87_round(f3 * stack);
		MEMF(frame + 0x1Cu) = (float)x87_round(x87_round(x87_round(x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax + 0xCu)) + x87_round(f2 * FLOAT_AT(ecx + 0x18u))) + x87_round(f3 * FLOAT_AT(eax))) + x87_round(f1 * FLOAT_AT(ecx)));
		MEMF(frame + 0x20u) = (float)x87_round(x87_round(x87_round(x87_round(f3 * FLOAT_AT(eax + 4u)) + x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax + 0x10u))) + x87_round(f2 * FLOAT_AT(ecx + 0x1Cu))) + x87_round(f1 * FLOAT_AT(ecx + 4u)));
		t9 = x87_round(x87_round(f3 * FLOAT_AT(eax + 8u)) + x87_round(x87_float(stack_1FFFF8) * FLOAT_AT(eax + 0x14u)));
		t10 = x87_round(t9 + x87_round(f2 * FLOAT_AT(ecx + 0x20u)));
		MEMF(frame + 0x24u) = (float)x87_round(t10 + x87_round(f1 * FLOAT_AT(ecx + 8u)));
	}
	esi_2 = MEM32(frame + 8u);
	t11 = to_world;
	eax = position_3;
	ebx_2 = MEM32(frame + 0xCu);
	if (t11 == 0u)
	{
		ecx = MEM32(frame + 0x20u);
		edx = MEM32(frame + 0x24u);
		MEMF(eax) = (float)FLOAT_AT(frame + 0x1Cu);
		MEM32(eax + 4u) = ecx;
		MEM32(eax + 8u) = edx;
		g_esp = g_esp + 0x28u;
		*p_ebx = ebx_2;
		*p_esi = esi_2;
		return;
	}
	MEM32(frame + 0xCu) = edi + 0x24u;
	MEM32(frame + 8u) = frame + 0x1Cu;
	MEM32(frame + 4u) = edi;
	MEM32(frame) = eax;
	vcTransformPoint(MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u), MEM32(frame + 0xCu));
	g_esp = g_esp + 0x28u;
	*p_ebx = ebx_2;
	*p_esi = esi_2;
}

/* The vcSplineObject class load: reads its position, its rotation matrix, one quad of numbers (+0xC0)
   and one word (+0xD0), loads the vcSpline it follows (SplineObjectSetSpline), reads its scene flags
   (+0x90) from version 2 on, and sets its transform. Hands back 1. */
uint32_t vcSplineObject_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t ebp = 0, file_2 = 0, ignored = 0, ignored_2 = 0, object_2 = 0, object_handle = 0, object_handle_2 = 0;
	uint32_t version_2 = 0, handle_2 = 0;

	handle_2 = handle;
	version_2 = version;
	file_2 = file;
	object_2 = object;
	ebp = object_2 + 0x24u;
	FileReadTriples(file_2, ebp, 1u, &ignored, &ignored_2);
	FileReadMatrix(file_2, object_2);
	FileReadQuads(file_2, object_2 + 0xC0u, 1u);
	vcFileReadU32(file_2, object_2 + 0xD0u);
	object_handle = vcObjectLoad(file_2);
	object_handle_2 = object_handle;
	SplineObjectSetSpline(handle_2, object_handle_2);
	vcObjectRelease(object_handle_2);
	if (version_2 >= 2u)
		vcFileReadU32(file_2, object_2 + 0x90u);
	SceneObjectSetTransform(handle_2, object_2, ebp);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint16_t at_10;
	uint8_t at_12;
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
	uint8_t ecx_2 = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcSplineObject_Register_Locals *)XBOX_PTR(frame);
	edx = MEM32(VcSplineObjectText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcSplineObjectText_VA);
	ecx = MEM32(VcSplineObjectText_VA + 0x4u);
	local->at_0[3] = edx;
	local->at_0[1] = eax;
	eax_2 = MEM16(VcSplineObjectText_VA + 0xCu);
	local->at_0[2] = ecx;
	ecx_2 = MEM8(VcSplineObjectText_VA + 0xEu);
	edx = frame;
	local->at_30[0] = 4u;
	local->at_30[3] = MultiSubObjectCollectChanged_VA;
	local->at_54 = vcSplineObject_GetSize_VA;
	local->at_30[1] = vcSplineObject_Create_VA;
	local->at_4C = vcSplineObject_Copy_VA;
	local->at_30[2] = vcSplineObject_Destroy_VA;
	local->at_30[4] = vcSplineObject_Load_VA;
	local->at_30[5] = vcSplineObject_Reload_VA;
	local->at_0[0] = 5u;
	local->at_10 = eax_2;
	local->at_12 = ecx_2;
	local->at_28 = 2u;
	vcRegisterClass(edx, 0x20u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_64 = vcSplineObjectQueueDraw_VA;
	vcSceneObjectRegisterType(5u, frame + 0x5Cu);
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
