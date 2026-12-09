/**
 *    Name:        engine/vcShadow.c
 *    Description: the engine's vcShadow class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcShadow class create: a zeroed scene object of 0x194 bytes (vcSceneObjectInit) with no texture
   (+0xBC) and no object it casts from (+0xD8). */
uint32_t vcShadow_Create(uint32_t edx, uint32_t handle)
{
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x194u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012F69Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x1014u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x0012F6AFu, 3, handle, object, flags);
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xD8u) = 0u;
	eax = esi;
	return eax;
}

/* The vcShadow class destroy: lets go of the object the shadow is cast from (+0xD8), takes the shadow
   out of the scene (vcSceneObjectRemove) and frees it. */
uint32_t vcShadow_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, terrain = 0, vc_shadow = 0, vc_shadow_2 = 0, vc_shadow_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_shadow = object;
	terrain = vcShadow_terrain(vc_shadow);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0012F6E1u, 1, terrain);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_shadow_3 = vc_shadow;
	handle = saved_handle;
	g_edx = edx;
	x86_call(vcSceneObjectRemove_entry, 0x0012F6ECu, 2, handle, vc_shadow_3);
	edx = g_edx;
	vc_shadow_2 = vc_shadow;
	g_edx = edx;
	x86_call(crt_free, 0x0012F6F2u, 1, vc_shadow_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcShadow size in bytes: 0x194, always. */
uint32_t vcShadow_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x194u;
	return eax;
}

/* Tests the box built from the object at arg0 against the collision grid with TerrainBoxCoversDrawnTile
   and, when that reports a block, transforms the box planes with PlaneSetTransformInverse, classifies
   them with BoxClassifyAgainstPlanes and appends a corner slot made by BoxGetCornersByDirection through
   ArrayAppendSlot. */
uint32_t vcShadowQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, box = 0, box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, draw_record = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, list_index = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, rotation = 0;
	uint32_t stack_A4 = 0, stack_A8 = 0, stack_AC = 0, saved_visible = 0, saved_view = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xA0u;
	saved_view = view;
	saved_visible = visible;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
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
	f0 = x87_round(FLOAT_AT(esi + 0xC4u) + FLOAT_AT(esi + 0xBCu));
	edi = esi + 0x24u;
	MEM32(g_esp + 0xCu) = 0x7Fu;
	MEMF(g_esp) = (float)f0;
	stack_A4 = g_esp;
	MEMF(g_esp + 4u) = (float)f0;
	stack_A8 = edi;
	MEMF(g_esp + 8u) = (float)f0;
	stack_AC = g_esp + 0x28u;
	ebx = stack_A8;
	ecx = stack_A4;
	eax = stack_AC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_A4 = g_esp;
	stack_AC = edi;
	stack_A8 = g_esp + 0x34u;
	ebx = stack_AC;
	ecx = stack_A4;
	eax = stack_A8;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	box = g_esp + 0x28u;
	handle = MEM32(esi + 0xD8u);
	draw_record = TerrainBoxCoversDrawnTile(handle, box);
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0xA0u;
		return draw_record;
	}
	ebx = saved_view;
	position = edi;
	rotation = esi;
	planes = ebx + 0x90u;
	new_planes = g_esp + 0x40u;
	PlaneSetTransformInverse(new_planes, planes, rotation, position);
	if (saved_visible == 0u)
	{
		box = esi + 0x60u;
		planes_2 = g_esp + 0x40u;
		BoxClassifyAgainstPlanes(planes_2, box, &draw_record, &ignored_2);
		if (draw_record == 0u)
		{
			g_esp = g_esp + 0xA0u;
			return draw_record;
		}
		zero = draw_record - 2u == 0u;
		MEM32(g_esp + 0xCu) = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	corner_b = g_esp + 0x1Cu;
	stack_A4 = g_esp + 0x40u;
	corner_a = g_esp + 0x10u;
	direction = g_esp + 0x40u;
	box_2 = esi + 0x60u;
	BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &edx);
	list_index = 1u;
	arg0 = ebx;
	draw_record = ArrayAppendSlot(edx, arg0, list_index);
	DrawRecord_draw(draw_record) = 0x13E6E0u;
	DrawRecord_object(draw_record) = handle_2;
	MEM32(draw_record + 0x48u) = 0u;
	stack_A8 = g_esp + 0x10u;
	ebx = stack_A4;
	ecx = stack_A8;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_AC = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	DrawRecord_depth(draw_record) = (float)x87_round(x87_float(stack_AC) - FLOAT_AT(g_esp + 0x4Cu));
	Matrix4x4_xx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi);
	Matrix4x4_xy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0xCu);
	Matrix4x4_xz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x18u);
	Matrix4x4_xw_BITS(DrawRecord_transform_VA(draw_record)) = 0u;
	Matrix4x4_yx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 4u);
	Matrix4x4_yy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x10u);
	Matrix4x4_yz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x1Cu);
	Matrix4x4_yw_BITS(DrawRecord_transform_VA(draw_record)) = 0u;
	Matrix4x4_zx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 8u);
	Matrix4x4_zy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x14u);
	Matrix4x4_zz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x20u);
	Matrix4x4_zw_BITS(DrawRecord_transform_VA(draw_record)) = 0u;
	Matrix4x4_translation_x_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi);
	Matrix4x4_translation_y_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x28u);
	Matrix4x4_translation_z_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(esi + 0x2Cu);
	edx = MEM32(g_esp + 0xCu);
	Matrix4x4_translation_w_BITS(DrawRecord_transform_VA(draw_record)) = 0x3F800000u;
	DrawRecord_sort_order(draw_record) = 0;
	DrawRecord_sort_handle(draw_record) = ShadowDrawMaterial;
	MEM32(draw_record + 0x54u) = edx;
	g_esp = g_esp + 0xA0u;
	return draw_record;
}

/* The scene function of the vcShadow type (slot 1, from vcShadow_Register): finds the ground height
   under the position arg2 (TerrainGetHeightAtPoint on the ground object at +0xD8, kept at +0xC0), the
   height of the position above it (+0xC8) and, when that is within the limit at +0xCC, writes the
   identity matrix into arg1 and sizes the shadow's box (+0x60 to +0x74) as a cube of the radius (+0xBC)
   plus a quarter of that height (+0xC4); above the limit the box is empty (FLT_MAX minimum, -FLT_MAX
   maximum). */
uint32_t ShadowBoundsUpdate(uint32_t ebp, uint32_t handle, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, normal = 0, point = 0;
	uint32_t saved_rotation = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	g_esp = g_esp - 0xCu;
	saved_rotation = rotation;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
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
	ebx = position;
	normal = g_esp;
	point = ebx;
	handle = MEM32(esi + 0xD8u);
	TerrainGetHeightAtPoint(handle, point, normal, &ignored, &ebx, &ebp, &esi, &f0);
	MEMF(esi + 0xC0u) = (float)f0;
	f0 = x87_round(FLOAT_AT(ebx + 4u) - f0);
	MEMF(esi + 0xC8u) = (float)f0;
	if (!(f0 > FLOAT_AT(esi + 0xCCu)))
	{
		eax = saved_rotation;
		MEM32(eax + 4u) = edi;
		MEM32(eax + 8u) = edi;
		MEM32(eax + 0xCu) = edi;
		MEM32(eax + 0x14u) = edi;
		MEM32(eax + 0x18u) = edi;
		MEM32(eax + 0x1Cu) = edi;
		MEM32(eax) = 0x3F800000u;
		MEM32(eax + 0x10u) = 0x3F800000u;
		MEM32(eax + 0x20u) = 0x3F800000u;
		f0_2 = x87_round(FLOAT_AT(esi + 0xC8u) * 0.25);
		MEMF(esi + 0xC4u) = (float)f0_2;
		f0_2 = x87_round(f0_2 + FLOAT_AT(esi + 0xBCu));
		f1 = -f0_2;
		MEMF(esi + 0x60u) = (float)f1;
		MEMF(esi + 0x64u) = (float)f1;
		MEMF(esi + 0x68u) = (float)f1;
		MEMF(esi + 0x6Cu) = (float)f0_2;
		MEMF(esi + 0x70u) = (float)f0_2;
		MEMF(esi + 0x74u) = (float)f0_2;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	MEM32(esi + 0x60u) = 0x7F7FFFFFu;
	MEM32(esi + 0x64u) = 0x7F7FFFFFu;
	MEM32(esi + 0x68u) = 0x7F7FFFFFu;
	eax = 0xFF7FFFFFu;
	MEM32(esi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x70u) = 0xFF7FFFFFu;
	MEM32(esi + 0x74u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Registers the vcShadow class (type 0x14, file tag ssh, room for 0x80 shadows) with its callbacks, and
   its object type for the scene with vcShadowQueueDraw as the function that queues it (the draw it
   queues is vcShadowDraw). */
void vcShadow_Register(uint32_t edx)
{
	uint32_t capacity = 0, desc = 0, ecx = 0, functions = 0, type = 0;

	edx = (edx & ~0xFFu) | MEM8(VcShadowText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	ecx = MEM32(VcShadowText_VA + 0x4u);
	MEM32(g_esp + 4u) = MEM32(VcShadowText_VA);
	capacity = 0x80u;
	desc = g_esp;
	MEM32(g_esp + 0x30u) = 4u;
	MEM32(g_esp + 0x3Cu) = 0x13FDD0u;
	MEM32(g_esp + 0x54u) = 0x12F700u;
	MEM32(g_esp + 0x34u) = 0x12F690u;
	MEM32(g_esp + 0x4Cu) = 0x147480u;
	MEM32(g_esp + 0x38u) = 0x12F6D0u;
	MEM32(g_esp + 0x40u) = 0x147490u;
	MEM32(g_esp) = 0x14u;
	MEM32(g_esp + 8u) = ecx;
	MEM8(g_esp + 0xCu) = edx;
	MEM32(g_esp + 0x24u) = 0x687373u;
	MEM32(g_esp + 0x28u) = 0u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x0012FB00u, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 0x14u;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x12F710u;
	MEM32(g_esp + 0x60u) = 0x12F960u;
	MEM32(g_esp + 0x6Cu) = 0u;
	x86_call(vcSceneObjectRegisterType_entry, 0x0012FB3Bu, 2, type, functions);
	g_esp = g_esp + 0x84u;
}

/* Sets up the vcShadow of the handle arg0: lets go of the ground object it had (+0xD8) and takes arg1 as
   the new one (vcObjectAddRef), stores the radius arg2 (+0xBC) and the height limit arg3 (+0xCC), sizes
   its box (+0x60 to +0x74) to the radius and puts it in the scene (SceneObjectInsertBoundsAndHitBounds). */
void ShadowBoundsInitialize(uint32_t handle, uint32_t ground, uint32_t radius, uint32_t max_height)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ground_2 = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, position = 0, rotation = 0;
	uint32_t saved_max_height = 0;
	double f0 = 0;

	saved_max_height = max_height;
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
	eax = MEM32(esi + 0xD8u);
	ground_2 = ground;
	MEM32(esi + 0xBCu) = radius;
	if (eax != 0u)
	{
		handle = ground_2;
		x86_call(vcObjectRelease_entry, 0x0012FBB9u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
	}
	handle = ground_2;
	MEM32(esi + 0xD8u) = ground_2;
	x86_call(vcObjectAddRef_entry, 0x0012FBC8u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	f0 = -FLOAT_AT(esi + 0xBCu);
	ecx = MEM32(esi + 0xBCu);
	MEMF(esi + 0x60u) = (float)f0;
	MEM32(esi + 0xCCu) = saved_max_height;
	MEMF(esi + 0x68u) = (float)f0;
	position = esi + 0x24u;
	rotation = esi;
	object = esi;
	MEM32(esi + 0x64u) = 0u;
	MEM32(esi + 0x6Cu) = ecx;
	MEM32(esi + 0x70u) = 0u;
	MEM32(esi + 0x74u) = ecx;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_3);
}

/* Makes the shadow of an object: creates a vcShadow (class 0x14), gives it its ground object, radius and
   height limit (ShadowBoundsInitialize), sets its transform, attaches it to the scene object in arg1 and
   builds its projection from the field of view in arg5; answers its handle, 0 when there is no ground
   object. The models' Create functions (VF1SXFighterCreateModel, the turrets') call it. */
uint32_t ShadowCreateForObject(uint32_t ground_object, uint32_t scene_object, uint32_t radius, uint32_t height_limit, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t a = 0, b = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, ground = 0, ground_object_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, max_height = 0, out = 0, parent = 0, position = 0, slot = 0, type = 0, vector = 0;
	uint32_t stack_F8 = 0, saved_arg6 = 0, saved_arg5 = 0, saved_arg4 = 0, saved_height_limit = 0, saved_radius = 0, saved_scene_object = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0xB8u;
	saved_scene_object = scene_object;
	saved_radius = radius;
	saved_height_limit = height_limit;
	saved_arg4 = arg4;
	saved_arg5 = arg5;
	saved_arg6 = arg6;
	ground_object_2 = ground_object;
	if (ground_object_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xB8u;
		return eax;
	}
	type = 0x14u;
	x86_call(vcObjectCreate_entry, 0x0012FC36u, 1, type);
	eax = g_eax;
	ignored = g_edx;
	ebp = eax;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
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
	max_height = saved_height_limit;
	radius = saved_radius;
	ground = ground_object_2;
	handle = ebp;
	ShadowBoundsInitialize(handle, ground, radius, max_height);
	position = saved_arg4;
	matrix_2 = g_esp + 0x14u;
	handle = ebp;
	MEM32(g_esp + 0x14u) = 0x3F800000u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0x3F800000u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0x3F800000u;
	SceneObjectSetTransform(handle, matrix_2, position);
	esi = saved_scene_object;
	slot = 0xFFFFFFFFu;
	parent = esi;
	handle = ebp;
	x86_call(vcSceneObjectAttach_entry, 0x0012FD07u, 3, handle, parent, slot);
	handle = ebp;
	x86_call(vcObjectRelease_entry, 0x0012FD0Du, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	MEM32(ebx + 0xDCu) = esi;
	MEM32(ebx + 0x190u) = 1u;
	x86_rep_stos32(g_esp + 0x78u, 0u, 0x10u);
	MEM32(g_esp + 0xA0u) = 0x3F800347u;
	MEM32(g_esp + 0xB0u) = 0xBF800347u;
	MEM32(g_esp + 0xA4u) = 0x3F800000u;
	stack_F8 = g_esp + 0x38u;
	f0 = x87_round(1.0 / x87_tan(x87_round(x87_float(saved_arg5) * 0.008726646f)));
	MEMF(g_esp + 0x78u) = (float)f0;
	MEMF(g_esp + 0x8Cu) = (float)f0;
	x86_rep_movs32(ebx + 0xE0u, g_esp + 0x78u, 0x10u);
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	MEM32(g_esp + 0x48u) = 0u;
	MEM32(g_esp + 0x50u) = 0u;
	MEM32(g_esp + 0x54u) = 0u;
	MEM32(g_esp + 0x58u) = 0u;
	MEM32(g_esp + 0x5Cu) = 0u;
	MEM32(g_esp + 0x64u) = 0u;
	MEM32(g_esp + 0x70u) = 0u;
	a = g_esp + 0x78u;
	out = ebx + 0x120u;
	MEM32(g_esp + 0x60u) = 0x3F800000u;
	MEM32(g_esp + 0x74u) = 0x3F800000u;
	MEM32(g_esp + 0x68u) = 0x3F000000u;
	MEM32(g_esp + 0x6Cu) = 0x3F000000u;
	MEM32(g_esp + 0x38u) = 0x3F000000u;
	MEM32(g_esp + 0x4Cu) = 0xBF000000u;
	b = stack_F8;
	ecx = Matrix4x4MultiplyInto(out, a, b);
	MEM32(ebx + 0xD0u) = saved_arg6;
	vector = g_esp;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0xBF800000u;
	MEM32(g_esp + 8u) = 0u;
	VectorNormalize(ecx, vector, &ignored_2, &ebx, &ebp, &ignored64);
	direction = g_esp;
	matrix = ebx + 0x160u;
	OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_2, &ignored_3, &ebp);
	MEM32(g_esp + 0xCu) = g_esp;
	MEM32(g_esp + 0x10u) = ebx + 0x184u;
	ebx = MEM32(g_esp + 0xCu);
	eax = MEM32(g_esp + 0x10u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(saved_arg6));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(saved_arg6));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(saved_arg6));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = ebp;
	g_esp = g_esp + 0xB8u;
	return eax;
}

/* Sets +0x190 (visible) of the vcShadow a handle names (nothing for no handle): vcShadow's maker leaves
   it 1; VeritechInitialize sets it to 1 unless a player controls the veritech (flag 0x8000) and other
   places of the veritech and PlayerStandInMSONodeApplyState set 0; ZenShuttleCloneObject and
   ZenReEntryPodCreateSceneObject call it on the shadow ShadowCreateForObject makes. No reader of the
   word was found. */
uint32_t vcShadowSetVisible(uint32_t handle, uint32_t visible)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == 0u)
		return eax;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x190u) = visible;
		return eax;
	}
	if ((eax & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		MEM32(eax + 0x190u) = visible;
		return eax;
	}
	eax = 0u;
	MEM32(0x190u) = visible;
	return eax;
}

/* When 0x248DC4 is set, releases the three shadow fill objects at 0x248DC8, 0x248DCC and 0x248DD0
   through vcObjectRelease. */
uint32_t ShadowFillMaterialRelease(uint32_t edx)
{
	uint32_t handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	if (ShadowMaterialsMade != 0u)
	{
		handle = ShadowFillMaterial;
		x86_call(vcObjectRelease_entry, 0x0013E3D4u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		handle = ShadowDrawMaterial;
		x86_call(vcObjectRelease_entry, 0x0013E3E0u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edx = ShadowTextureObject;
		handle = edx;
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x0013E3ECu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	return edx;
}

/* Creates the 512x512 shadow fill texture with D3DDevice_CreateTexture2 and the
   ShadowFillMaterialText_VA vcObjects, sets their material fields and calls vcMaterialSetTexture before
   marking 0x248DC4 initialized. */
uint32_t ShadowFillMaterialCreate(uint32_t edx)
{
	uint32_t arg1 = 0, depth = 0, eax = 0, ebx = 0, edi = 0, esi = 0, format = 0, format_2 = 0, handle = 0, height = 0, ignored = 0, index = 0, levels = 0, name = 0, object_handle = 0, texture = 0, type = 0, usage = 0, width = 0;

	texture = 3u;
	format = 6u;
	usage = 1u;
	levels = 1u;
	depth = 1u;
	height = 0x200u;
	edi = 0u;
	width = 0x200u;
	ShadowMaterialsMade = 0u;
	g_edx = edx;
	eax = x86_call(D3DDevice_CreateTexture2, 0x0013E412u, 7, width, height, depth, levels, usage, format, texture);
	ShadowRenderTexture = eax;
	if (eax != 0u)
	{
		type = 2u;
		x86_call(vcObjectCreate_entry, 0x0013E427u, 1, type);
		eax = g_eax;
		ignored = g_edx;
		ebx = eax;
		ShadowFillMaterial = ebx;
		if (ebx != edi)
		{
			vcObjectCacheResolve(&eax, &ignored);
			name = ShadowFillMaterialText_VA;
			handle = ebx;
			esi = eax;
			x86_call(vcObjectSetName_entry, 0x0013E44Du, 2, handle, name);
			ebx = 0x3F800000u;
			type = 1u;
			MEM32(esi) = edi;
			MEM32(esi + 4u) = edi;
			MEM32(esi + 8u) = edi;
			MEM32(esi + 0x24u) = edi;
			MEM32(esi + 0x28u) = edi;
			MEM32(esi + 0x2Cu) = edi;
			MEM32(esi + 0x30u) = 0x3F800000u;
			MEM32(esi + 0x34u) = 0x62u;
			MEM32(esi + 0x60u) = 1u;
			MEM32(esi + 0x38u) = edi;
			MEM32(esi + 0x3Cu) = edi;
			MEM32(esi + 0x40u) = edi;
			MEM32(esi + 0x44u) = edi;
			x86_call(vcObjectCreate_entry, 0x0013E487u, 1, type);
			eax = g_eax;
			ignored = g_edx;
			ShadowTextureObject = eax;
			vcObjectCacheResolve(&eax, &ignored);
			arg1 = edi;
			format_2 = FormatShadowRenderTexture_VA;
			esi = eax;
			eax = x86_call(vcFormat_entry, 0x0013E49Eu, 2, format_2, arg1);
			name = eax;
			handle = ShadowTextureObject;
			x86_call(vcObjectSetName_entry, 0x0013E4AAu, 2, handle, name);
			MEM32(esi + 4u) = edi;
			MEM32(esi) = 0x221u;
			MEM32(esi + 8u) = edi;
			MEM32(esi + 0x18u) = 0x200u;
			MEM32(esi + 0x1Cu) = 0x200u;
			MEM32(esi + 0x20u) = 0x100000u;
			MEM32(esi + 0x14u) = 1u;
			type = 2u;
			MEM32(esi + 0x24u) = ShadowRenderTexture;
			MEM32(esi + 0x10u) = edi;
			x86_call(vcObjectCreate_entry, 0x0013E4E2u, 1, type);
			eax = g_eax;
			ignored = g_edx;
			ShadowDrawMaterial = eax;
			if (eax != edi)
			{
				name = ShadowDrawMaterialText_VA;
				handle = eax;
				x86_call(vcObjectSetName_entry, 0x0013E4FAu, 2, handle, name);
				eax = ShadowDrawMaterial;
				vcObjectCacheResolve(&eax, &ignored);
				object_handle = ShadowTextureObject;
				MEM32(eax) = ebx;
				MEM32(eax + 4u) = ebx;
				MEM32(eax + 8u) = ebx;
				MEM32(eax + 0x24u) = edi;
				MEM32(eax + 0x28u) = edi;
				MEM32(eax + 0x2Cu) = edi;
				MEM32(eax + 0x30u) = ebx;
				MEM32(eax + 0x34u) = 0x43u;
				MEM32(eax + 0x60u) = 3u;
				MEM32(eax + 0x38u) = edi;
				MEM32(eax + 0x3Cu) = edi;
				MEM32(eax + 0x40u) = edi;
				MEM32(eax + 0x44u) = 4u;
				index = edi;
				handle = ShadowDrawMaterial;
				eax = vcMaterialSetTexture(handle, index, object_handle);
				ShadowMaterialsMade = 1u;
			}
		}
	}
	return eax;
}

/* Renders a grid region by transforming the object's position and orientation, building a texture matrix
   with Matrix4x4Multiply and RenderToTexture, computing an alpha fade from vcGameTime against the
   object's timer fields, setting the D3D texture stage states, and drawing it with TerrainDrawTilesInBox
   after TransformSet and LightEnableFromObjectLists. */
uint32_t vcShadowDraw(uint32_t camera, uint32_t item)
{
	uint32_t box = 0, camera_2 = 0, camera_3 = 0, camera_4 = 0, count = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, object_handle = 0, opacity = 0, result = 0, right = 0, stage = 0, tex_coord_index = 0, transform_type = 0, vector = 0, view_transform = 0, world_transform = 0;
	uint32_t saved_item = 0, saved_camera = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x134u;
	saved_camera = camera;
	saved_item = item;
	eax = MEM32(item + 0x40u);
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			esi = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		esi = eax;
	}
	ecx = MEM32(esi + 0xDCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0x24u) = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			MEM32(g_esp + 0x24u) = ecx;
		}
	}
	else
		MEM32(g_esp + 0x24u) = eax;
	edi = esi + 0x24u;
	MEM32(g_esp) = MEM32(esi + 0x24u);
	MEM32(g_esp + 4u) = MEM32(esi + 0x28u);
	f0 = FLOAT_AT(g_esp + 4u);
	MEM32(g_esp + 8u) = MEM32(esi + 0x2Cu);
	MEMF(g_esp + 4u) = (float)x87_round(f0 - FLOAT_AT(esi + 0xC8u));
	MEM32(g_esp + 0x10u) = g_esp;
	MEM32(g_esp + 0xCu) = g_esp + 0x28u;
	ebx = MEM32(g_esp + 0x10u);
	camera_2 = camera;
	eax = MEM32(g_esp + 0xCu);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(camera_2)[1]);
	t1 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(camera_2)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(camera_2)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = g_esp + 0x28u;
	f0_2 = Vector3Length(vector);
	camera_3 = saved_camera;
	f0_2 = x87_round(f0_2 * (double)Camera_field_of_view(camera_3));
	MEMF(g_esp + 0x34u) = (float)f0_2;
	t2 = FLOAT_AT(esi + 0xCCu);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0_2, t2, 0u);
	if (f0_2 > t2)
	{
		g_esp = g_esp + 0x134u;
		return eax;
	}
	f0 = x87_round(FLOAT_AT(esi + 0xC4u) + FLOAT_AT(esi + 0xBCu));
	MEM32(g_esp + 0xCu) = g_esp + 0x18u;
	MEM32(g_esp + 0x14u) = edi;
	MEMF(g_esp + 0x18u) = (float)f0;
	MEM32(g_esp + 0x10u) = g_esp + 0x38u;
	MEMF(g_esp + 0x1Cu) = (float)f0;
	MEMF(g_esp + 0x20u) = (float)f0;
	ebx = MEM32(g_esp + 0x14u);
	ecx = MEM32(g_esp + 0xCu);
	eax = MEM32(g_esp + 0x10u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	MEM32(g_esp + 0x10u) = g_esp + 0x18u;
	MEM32(g_esp + 0xCu) = edi;
	MEM32(g_esp + 0x14u) = g_esp + 0x44u;
	ebx = MEM32(g_esp + 0xCu);
	ecx = MEM32(g_esp + 0x10u);
	eax = MEM32(g_esp + 0x14u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	MEM32(g_esp) = MEM32(edi);
	MEM32(g_esp + 4u) = MEM32(esi + 0x28u);
	MEM32(g_esp + 8u) = MEM32(esi + 0x2Cu);
	MEM32(g_esp + 0x10u) = esi + 0x184u;
	MEM32(g_esp + 0xCu) = g_esp;
	MEM32(g_esp + 0x14u) = g_esp;
	ebx = MEM32(g_esp + 0xCu);
	ecx = MEM32(g_esp + 0x10u);
	eax = MEM32(g_esp + 0x14u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	f0 = FLOAT_AT(g_esp + 8u);
	MEM32(g_esp + 0x50u) = MEM32(esi + 0x160u);
	MEM32(g_esp + 0x54u) = MEM32(esi + 0x164u);
	MEM32(g_esp + 0x58u) = MEM32(esi + 0x168u);
	MEM32(g_esp + 0x5Cu) = 0u;
	MEM32(g_esp + 0x60u) = MEM32(esi + 0x16Cu);
	MEM32(g_esp + 0x64u) = MEM32(esi + 0x170u);
	MEM32(g_esp + 0x68u) = MEM32(esi + 0x174u);
	MEM32(g_esp + 0x6Cu) = 0u;
	MEM32(g_esp + 0x70u) = MEM32(esi + 0x178u);
	MEM32(g_esp + 0x74u) = MEM32(esi + 0x17Cu);
	MEM32(g_esp + 0x78u) = MEM32(esi + 0x180u);
	MEM32(g_esp + 0x7Cu) = 0u;
	MEMF(g_esp + 0x80u) = (float)-x87_round(x87_round(x87_round(f0 * FLOAT_AT(esi + 0x178u)) + x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(esi + 0x16Cu))) + x87_round(FLOAT_AT(g_esp) * FLOAT_AT(esi + 0x160u)));
	MEMF(g_esp + 0x84u) = (float)-x87_round(x87_round(x87_round(FLOAT_AT(g_esp) * FLOAT_AT(esi + 0x164u)) + x87_round(FLOAT_AT(g_esp + 8u) * FLOAT_AT(esi + 0x17Cu))) + x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(esi + 0x170u)));
	right = g_esp + 0x50u;
	left = camera_3 + 0x190u;
	result = g_esp + 0xB4u;
	MEMF(g_esp + 0x88u) = (float)-x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(esi + 0x174u)) + x87_round(FLOAT_AT(g_esp) * FLOAT_AT(esi + 0x168u))) + x87_round(FLOAT_AT(g_esp + 8u) * FLOAT_AT(esi + 0x180u)));
	MEM32(g_esp + 0x8Cu) = 0x3F800000u;
	Matrix4x4Multiply(result, left, right);
	right = esi + 0x120u;
	left = g_esp + 0xB4u;
	result = g_esp + 0xF4u;
	Matrix4x4Multiply(result, left, right);
	view_transform = esi + 0xE0u;
	world_transform = g_esp + 0x50u;
	object_handle = MEM32(saved_item + 0x40u);
	camera = camera_3;
	RenderToTexture(camera, object_handle, world_transform, view_transform);
	eax = ShadowDrawMaterial;
	ecx = MEM32(g_esp + 0x24u);
	MEM32(g_esp + 0x94u) = 0u;
	MEM32(g_esp + 0x90u) = eax;
	if ((MEM8(ecx + 0xC0u) & 0x10u) == 0u)
		f0 = 1.0;
	else
	{
		edx = MEM32(ecx + 0x478u);
		ecx = MEM32(ecx + 0x474u) - vcGameTime + edx;
		MEM32(g_esp + 0x14u) = ecx;
		f0 = (double)(int32_t)MEM32(g_esp + 0x14u);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(g_esp + 0x14u) = edx;
		f1 = (double)(int32_t)MEM32(g_esp + 0x14u);
		if ((int32_t)edx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		f0 = x87_round(1.0 - x87_round(f0 / f1));
	}
	opacity = float_to_bits((float)x87_round(x87_round(x87_round(x87_round(1.0 - x87_round(FLOAT_AT(g_esp + 0x34u) / FLOAT_AT(esi + 0xCCu))) * 192.0) * f0) * 0.003921569f));
	material = eax;
	vcMaterialSetOpacity(material, opacity);
	camera_4 = camera_3;
	material = g_esp + 0x90u;
	RenderMaterialBind(material, camera_4, &ignored, &ignored_2, &ebx, &camera_3, &esi, &edi);
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	transform_type = 0u;
	matrix = g_esp + 0xF4u;
	TransformSet(matrix, transform_type);
	eax = 0x103u;
	if (vcRenderTextureStageStates(21) != 0x103u)
	{
		ecx = D3D__DirtyFlags | 0x400u;
		vcRenderTextureStageStates(21) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(21) = eax;
	}
	eax = 0x20000u;
	if (vcRenderTextureStageStates(28) != 0x20000u)
	{
		tex_coord_index = eax;
		stage = 0u;
		vcRenderTextureStageStates(28) = eax;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0013EB69u, 2, stage, tex_coord_index);
		ignored_2 = g_ecx;
	}
	box = g_esp + 0x38u;
	handle = MEM32(esi + 0xD8u);
	eax = TerrainDrawTilesInBox(handle, box);
	g_esp = g_esp + 0x134u;
	return eax;
}

void vcShadow_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcShadow_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcShadow_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcShadow_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcShadow_GetSize_entry(void)
{
	g_eax = vcShadow_GetSize();
	g_esp += 4u;
}

void vcShadowQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcShadowQueueDraw(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ShadowBoundsUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ShadowBoundsUpdate(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcShadow_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcShadow_Register(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ShadowBoundsInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ShadowBoundsInitialize(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ShadowCreateForObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ShadowCreateForObject(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcShadowSetVisible_entry(void)
{
	g_eax = vcShadowSetVisible(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ShadowFillMaterialRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = ShadowFillMaterialRelease(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ShadowFillMaterialCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ShadowFillMaterialCreate(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcShadowDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcShadowDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
