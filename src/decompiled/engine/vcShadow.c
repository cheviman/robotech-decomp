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
	uint32_t eax = 0, esi = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012F69Du, 2, 1u, 0x194u);
	eax = g_eax;
	esi = eax;
	vcSceneObjectInit(saved_handle, esi, 0x1014u);
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xD8u) = 0u;
	return esi;
}

/* The vcShadow class destroy: lets go of the object the shadow is cast from (+0xD8), takes the shadow
   out of the scene (vcSceneObjectRemove) and frees it. */
uint32_t vcShadow_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, vc_shadow = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_shadow = object;
	vcObjectRelease(vcShadow_terrain(vc_shadow));
	vcSceneObjectRemove(saved_handle, vc_shadow);
	g_edx = edx;
	x86_call(crt_free, 0x0012F6F2u, 1, vc_shadow);
	eax = g_eax;
	return eax;
}

/* The vcShadow size in bytes: 0x194, always. */
uint32_t vcShadow_GetSize(void)
{
	return 0x194u;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C;
	uint8_t gap_10[60];
	float at_4C;
} vcShadowQueueDraw_Locals;

/* Tests the box built from the object at arg0 against the collision grid with TerrainBoxCoversDrawnTile
   and, when that reports a block, transforms the box planes with PlaneSetTransformInverse, classifies
   them with BoxClassifyAgainstPlanes and appends a corner slot made by BoxGetCornersByDirection through
   ArrayAppendSlot. */
uint32_t vcShadowQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	vcShadowQueueDraw_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t draw_record = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_visible = 0, saved_view = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA0u;
	frame = g_esp;
	local = (vcShadowQueueDraw_Locals *)XBOX_PTR(frame);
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
	local->at_C = 0x7Fu;
	local->at_0[0] = (float)f0;
	local->at_0[1] = (float)f0;
	local->at_0[2] = (float)f0;
	ebx = edi;
	ecx = frame;
	eax = frame + 0x28u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = edi;
	ecx = frame;
	eax = frame + 0x34u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	draw_record = TerrainBoxCoversDrawnTile(MEM32(esi + 0xD8u), frame + 0x28u);
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0xA0u;
		return draw_record;
	}
	ebx = saved_view;
	PlaneSetTransformInverse(frame + 0x40u, ebx + 0x90u, esi, edi);
	if (saved_visible == 0u)
	{
		BoxClassifyAgainstPlanes(frame + 0x40u, esi + 0x60u, &draw_record, &ignored_2);
		if (draw_record == 0u)
		{
			g_esp = g_esp + 0xA0u;
			return draw_record;
		}
		zero = draw_record - 2u == 0u;
		local->at_C = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(esi + 0x60u, frame + 0x40u, frame + 0x10u, frame + 0x1Cu, &ignored, &edx);
	draw_record = ArrayAppendSlot(edx, ebx, 1u);
	DrawRecord_draw(draw_record) = vcShadowDraw_VA;
	DrawRecord_object(draw_record) = handle_2;
	MEM32(draw_record + 0x48u) = 0u;
	ebx = frame + 0x40u;
	ecx = frame + 0x10u;
	DrawRecord_depth(draw_record) = (float)x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) - (double)local->at_4C);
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
	Matrix4x4_translation_x(DrawRecord_transform_VA(draw_record)) = MEMF(edi);
	Matrix4x4_translation_y(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x28u);
	Matrix4x4_translation_z(DrawRecord_transform_VA(draw_record)) = MEMF(esi + 0x2Cu);
	edx = local->at_C;
	Matrix4x4_translation_w(DrawRecord_transform_VA(draw_record)) = 1.0;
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
uint32_t ShadowBoundsUpdate(uint32_t handle, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, vc_object_cache_data = 0;
	uint32_t saved_rotation = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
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
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	ebx = position;
	TerrainGetHeightAtPoint(MEM32(esi + 0xD8u), ebx, frame, &ignored, &ebx, &esi, &f0);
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
	MEM32(esi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x70u) = 0xFF7FFFFFu;
	MEM32(esi + 0x74u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0xCu;
	return 0xFF7FFFFFu;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t at_C;
	uint8_t gap_D[23];
	uint32_t at_24[2];
	uint8_t gap_2C[4];
	uint32_t at_30[5];
	uint8_t gap_44[8];
	uint32_t at_4C;
	uint8_t gap_50[4];
	uint32_t at_54;
	uint8_t gap_58[8];
	uint32_t at_60[2];
	uint8_t gap_68[4];
	uint32_t at_6C;
	uint8_t gap_70[12];
	uint32_t at_7C;
} vcShadow_Register_Locals;

/* Registers the vcShadow class (type 0x14, file tag ssh, room for 0x80 shadows) with its callbacks, and
   its object type for the scene with vcShadowQueueDraw as the function that queues it (the draw it
   queues is vcShadowDraw). */
void vcShadow_Register(uint32_t edx)
{
	vcShadow_Register_Locals *local = NULL;
	uint32_t ecx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcShadow_Register_Locals *)XBOX_PTR(frame);
	edx = (edx & ~0xFFu) | MEM8(VcShadowText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	ecx = MEM32(VcShadowText_VA + 0x4u);
	local->at_0[1] = MEM32(VcShadowText_VA);
	local->at_30[0] = 4u;
	local->at_30[3] = vcDefault_ReturnArg3_VA;
	local->at_54 = vcShadow_GetSize_VA;
	local->at_30[1] = vcShadow_Create_VA;
	local->at_4C = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcShadow_Destroy_VA;
	local->at_30[4] = vcDefault_ReturnOne_VA;
	local->at_0[0] = 0x14u;
	local->at_0[2] = ecx;
	local->at_C = edx;
	local->at_24[0] = 0x687373u;
	local->at_24[1] = 0u;
	vcRegisterClass(frame, 0x80u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_60[1] = vcShadowQueueDraw_VA;
	local->at_60[0] = ShadowBoundsUpdate_VA;
	local->at_6C = 0u;
	vcSceneObjectRegisterType(0x14u, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
}

/* Sets up the vcShadow of the handle arg0: lets go of the ground object it had (+0xD8) and takes arg1 as
   the new one (vcObjectAddRef), stores the radius arg2 (+0xBC) and the height limit arg3 (+0xCC), sizes
   its box (+0x60 to +0x74) to the radius and puts it in the scene (SceneObjectInsertBoundsAndHitBounds). */
void ShadowBoundsInitialize(uint32_t handle, uint32_t ground, uint32_t radius, uint32_t max_height)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ground_2 = 0, handle_2 = 0, ignored = 0, ignored_3 = 0, vc_object_cache_data = 0;
	double f0 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0xD8u);
	ground_2 = ground;
	MEM32(esi + 0xBCu) = radius;
	if (eax != 0u)
		vcObjectRelease(ground_2);
	MEM32(esi + 0xD8u) = ground_2;
	vcObjectAddRef(ground_2);
	f0 = -FLOAT_AT(esi + 0xBCu);
	ecx = MEM32(esi + 0xBCu);
	MEMF(esi + 0x60u) = (float)f0;
	MEM32(esi + 0xCCu) = max_height;
	MEMF(esi + 0x68u) = (float)f0;
	MEM32(esi + 0x64u) = 0u;
	MEM32(esi + 0x6Cu) = ecx;
	MEM32(esi + 0x70u) = 0u;
	MEM32(esi + 0x74u) = ecx;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint32_t at_14[9];
	uint32_t at_38[16];
	float at_78;
	uint8_t gap_7C[16];
	float at_8C;
	uint8_t gap_90[16];
	uint32_t at_A0[2];
	uint8_t gap_A8[8];
	uint32_t at_B0;
} ShadowCreateForObject_Locals;

/* Makes the shadow of an object: creates a vcShadow (class 0x14), gives it its ground object, radius and
   height limit (ShadowBoundsInitialize), sets its transform, attaches it to the scene object in arg1 and
   builds its projection from the field of view in arg5; answers its handle, 0 when there is no ground
   object. The models' Create functions (VF1SXFighterCreateModel, the turrets') call it. */
uint32_t ShadowCreateForObject(uint32_t ground_object, uint32_t scene_object, uint32_t radius, uint32_t height_limit, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	ShadowCreateForObject_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ground_object_2 = 0, ignored = 0, ignored_3 = 0, vc_object_cache_handle = 0;
	uint32_t saved_scene_object = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0xB8u;
	frame = g_esp;
	local = (ShadowCreateForObject_Locals *)XBOX_PTR(frame);
	saved_scene_object = scene_object;
	ground_object_2 = ground_object;
	if (ground_object_2 == 0u)
	{
		g_esp = g_esp + 0xB8u;
		return 0u;
	}
	eax = vcObjectCreate(0x14u);
	vc_object_cache_handle = eax;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(vc_object_cache_handle >> 16);
			vcObjectCacheHandle = vc_object_cache_handle;
			ebx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	ShadowBoundsInitialize(vc_object_cache_handle, ground_object_2, radius, height_limit);
	local->at_14[0] = 0x3F800000u;
	local->at_14[1] = 0u;
	local->at_14[2] = 0u;
	local->at_14[3] = 0u;
	local->at_14[4] = 0x3F800000u;
	local->at_14[5] = 0u;
	local->at_14[6] = 0u;
	local->at_14[7] = 0u;
	local->at_14[8] = 0x3F800000u;
	SceneObjectSetTransform(vc_object_cache_handle, frame + 0x14u, arg4);
	esi = saved_scene_object;
	vcSceneObjectAttach(vc_object_cache_handle, esi, 0xFFFFFFFFu);
	vcObjectRelease(vc_object_cache_handle);
	MEM32(ebx + 0xDCu) = esi;
	MEM32(ebx + 0x190u) = 1u;
	x86_rep_stos32(frame + 0x78u, 0u, 0x10u);
	local->at_A0[0] = 0x3F800347u;
	local->at_B0 = 0xBF800347u;
	local->at_A0[1] = 0x3F800000u;
	f0 = x87_round(1.0 / x87_tan(x87_round(x87_float(arg5) * 0.008726646f)));
	local->at_78 = (float)f0;
	local->at_8C = (float)f0;
	x86_rep_movs32(ebx + 0xE0u, frame + 0x78u, 0x10u);
	local->at_38[1] = 0u;
	local->at_38[2] = 0u;
	local->at_38[3] = 0u;
	local->at_38[4] = 0u;
	local->at_38[6] = 0u;
	local->at_38[7] = 0u;
	local->at_38[8] = 0u;
	local->at_38[9] = 0u;
	local->at_38[11] = 0u;
	local->at_38[14] = 0u;
	local->at_38[10] = 0x3F800000u;
	local->at_38[15] = 0x3F800000u;
	local->at_38[12] = 0x3F000000u;
	local->at_38[13] = 0x3F000000u;
	local->at_38[0] = 0x3F000000u;
	local->at_38[5] = 0xBF000000u;
	Matrix4x4MultiplyInto(ebx + 0x120u, frame + 0x78u, frame + 0x38u);
	MEM32(ebx + 0xD0u) = arg6;
	local->at_0[0] = 0u;
	local->at_0[1] = 0xBF800000u;
	local->at_0[2] = 0u;
	VectorNormalize(frame, &ignored, &ignored64);
	OrthonormalBasisBuildFromDirection(ebx + 0x160u, frame, &ignored, &ignored_3);
	local->at_0[3] = frame;
	local->at_0[4] = ebx + 0x184u;
	ebx = local->at_0[3];
	eax = local->at_0[4];
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(arg6));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(arg6));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(arg6));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	g_esp = g_esp + 0xB8u;
	return vc_object_cache_handle;
}

/* Sets +0x190 (visible) of the vcShadow a handle names (nothing for no handle): vcShadow's maker leaves
   it 1; VeritechInitialize sets it to 1 unless a player controls the veritech (flag 0x8000) and other
   places of the veritech and PlayerStandInMSONodeApplyState set 0; ZenShuttleCloneObject and
   ZenReEntryPodCreateSceneObject call it on the shadow ShadowCreateForObject makes. No reader of the
   word was found. */
uint32_t vcShadowSetVisible(uint32_t handle, uint32_t visible)
{
	uint32_t eax = 0, handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == 0u)
		return handle_2;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x190u) = visible;
		return eax;
	}
	if ((handle_2 & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = handle_2;
		vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
		vcObjectCacheData = vc_object_cache_data;
		MEM32(vc_object_cache_data + 0x190u) = visible;
		return vc_object_cache_data;
	}
	handle_2 = 0u;
	MEM32(0x190u) = visible;
	return handle_2;
}

/* When 0x248DC4 is set, releases the three shadow fill objects at 0x248DC8, 0x248DCC and 0x248DD0
   through vcObjectRelease. */
uint32_t ShadowFillMaterialRelease(uint32_t edx)
{
	if (ShadowMaterialsMade != 0u)
	{
		vcObjectRelease(ShadowFillMaterial);
		vcObjectRelease(ShadowDrawMaterial);
		edx = ShadowTextureObject;
		vcObjectRelease(edx);
	}
	return edx;
}

/* Creates the 512x512 shadow fill texture with D3DDevice_CreateTexture2 and the
   ShadowFillMaterialText_VA vcObjects, sets their material fields and calls vcMaterialSetTexture before
   marking 0x248DC4 initialized. */
uint32_t ShadowFillMaterialCreate(uint32_t edx)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, object_handle = 0, shadow_fill_material = 0;

	edi = 0u;
	ShadowMaterialsMade = 0u;
	g_edx = edx;
	eax = x86_call(D3DDevice_CreateTexture2, 0x0013E412u, 7, 0x200u, 0x200u, 1u, 1u, 1u, 6u, 3u);
	ShadowRenderTexture = eax;
	if (eax != 0u)
	{
		eax = vcObjectCreate(2u);
		shadow_fill_material = eax;
		ShadowFillMaterial = shadow_fill_material;
		if (shadow_fill_material != edi)
		{
			vcObjectCacheResolve(&eax, &ignored);
			esi = eax;
			vcObjectSetName(shadow_fill_material, ShadowFillMaterialText_VA);
			ebx = 0x3F800000u;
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
			eax = vcObjectCreate(1u);
			ShadowTextureObject = eax;
			vcObjectCacheResolve(&eax, &ignored);
			esi = eax;
			eax = x86_call(vcFormat_entry, 0x0013E49Eu, 2, FormatShadowRenderTexture_VA, edi);
			vcObjectSetName(ShadowTextureObject, eax);
			MEM32(esi + 4u) = edi;
			MEM32(esi) = 0x221u;
			MEM32(esi + 8u) = edi;
			MEM32(esi + 0x18u) = 0x200u;
			MEM32(esi + 0x1Cu) = 0x200u;
			MEM32(esi + 0x20u) = 0x100000u;
			MEM32(esi + 0x14u) = 1u;
			MEM32(esi + 0x24u) = ShadowRenderTexture;
			MEM32(esi + 0x10u) = edi;
			eax = vcObjectCreate(2u);
			ShadowDrawMaterial = eax;
			if (eax != edi)
			{
				vcObjectSetName(eax, ShadowDrawMaterialText_VA);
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
				eax = vcMaterialSetTexture(ShadowDrawMaterial, edi, object_handle);
				ShadowMaterialsMade = 1u;
			}
		}
	}
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8[4];
	float at_18[3];
	uint32_t at_24;
	uint8_t gap_28[12];
	float at_34;
	uint8_t gap_38[24];
	uint32_t at_50[12];
	float at_80[3];
	uint32_t at_8C;
	uint32_t at_90[2];
} vcShadowDraw_Locals;

/* Renders a grid region by transforming the object's position and orientation, building a texture matrix
   with Matrix4x4Multiply and RenderToTexture, computing an alpha fade from vcGameTime against the
   object's timer fields, setting the D3D texture stage states, and drawing it with TerrainDrawTilesInBox
   after TransformSet and LightEnableFromObjectLists. */
uint32_t vcShadowDraw(uint32_t camera, uint32_t item)
{
	vcShadowDraw_Locals *local = NULL;
	uint32_t camera_2 = 0, camera_3 = 0, d3_d_dirty_flags = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t saved_item = 0, saved_camera = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x134u;
	frame = g_esp;
	local = (vcShadowDraw_Locals *)XBOX_PTR(frame);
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
	vc_object_cache_handle = MEM32(esi + 0xDCu);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			local->at_24 = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(vc_object_cache_handle >> 16) + 0x6Cu));
			vcObjectCacheData = vc_object_cache_data;
			local->at_24 = vc_object_cache_data;
		}
	}
	else
		local->at_24 = eax;
	edi = esi + 0x24u;
	local->at_0 = MEM32(esi + 0x24u);
	local->at_4.u = MEM32(esi + 0x28u);
	f0 = x87_float(local->at_4.u);
	local->at_8[0] = MEM32(esi + 0x2Cu);
	local->at_4.f = (float)x87_round(f0 - FLOAT_AT(esi + 0xC8u));
	local->at_8[2] = frame;
	local->at_8[1] = frame + 0x28u;
	ebx = local->at_8[2];
	camera_2 = camera;
	eax = local->at_8[1];
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(camera_2)[1]);
	t1 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(camera_2)[2]);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(camera_2)[0]);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	f0_2 = Vector3Length(frame + 0x28u);
	camera_3 = saved_camera;
	f0_2 = x87_round(f0_2 * (double)Camera_field_of_view(camera_3));
	local->at_34 = (float)f0_2;
	t2 = FLOAT_AT(esi + 0xCCu);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0_2, t2, 0u);
	if (f0_2 > t2)
	{
		g_esp = g_esp + 0x134u;
		return eax;
	}
	f0 = x87_round(FLOAT_AT(esi + 0xC4u) + FLOAT_AT(esi + 0xBCu));
	local->at_8[1] = frame + 0x18u;
	local->at_8[3] = edi;
	local->at_18[0] = (float)f0;
	local->at_8[2] = frame + 0x38u;
	local->at_18[1] = (float)f0;
	local->at_18[2] = (float)f0;
	ebx = local->at_8[3];
	ecx = local->at_8[1];
	eax = local->at_8[2];
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	local->at_8[2] = frame + 0x18u;
	local->at_8[1] = edi;
	local->at_8[3] = frame + 0x44u;
	ebx = local->at_8[1];
	ecx = local->at_8[2];
	eax = local->at_8[3];
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	local->at_0 = MEM32(edi);
	local->at_4.u = MEM32(esi + 0x28u);
	local->at_8[0] = MEM32(esi + 0x2Cu);
	local->at_8[2] = esi + 0x184u;
	local->at_8[1] = frame;
	local->at_8[3] = frame;
	ebx = local->at_8[1];
	ecx = local->at_8[2];
	eax = local->at_8[3];
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	f0 = x87_float(local->at_8[0]);
	local->at_50[0] = MEM32(esi + 0x160u);
	local->at_50[1] = MEM32(esi + 0x164u);
	local->at_50[2] = MEM32(esi + 0x168u);
	local->at_50[3] = 0u;
	local->at_50[4] = MEM32(esi + 0x16Cu);
	local->at_50[5] = MEM32(esi + 0x170u);
	local->at_50[6] = MEM32(esi + 0x174u);
	local->at_50[7] = 0u;
	local->at_50[8] = MEM32(esi + 0x178u);
	local->at_50[9] = MEM32(esi + 0x17Cu);
	local->at_50[10] = MEM32(esi + 0x180u);
	local->at_50[11] = 0u;
	local->at_80[0] = (float)-x87_round(x87_round(x87_round(f0 * FLOAT_AT(esi + 0x178u)) + x87_round(x87_float(local->at_4.u) * FLOAT_AT(esi + 0x16Cu))) + x87_round(x87_float(local->at_0) * FLOAT_AT(esi + 0x160u)));
	local->at_80[1] = (float)-x87_round(x87_round(x87_round(x87_float(local->at_0) * FLOAT_AT(esi + 0x164u)) + x87_round(x87_float(local->at_8[0]) * FLOAT_AT(esi + 0x17Cu))) + x87_round(x87_float(local->at_4.u) * FLOAT_AT(esi + 0x170u)));
	local->at_80[2] = (float)-x87_round(x87_round(x87_round(x87_float(local->at_4.u) * FLOAT_AT(esi + 0x174u)) + x87_round(x87_float(local->at_0) * FLOAT_AT(esi + 0x168u))) + x87_round(x87_float(local->at_8[0]) * FLOAT_AT(esi + 0x180u)));
	local->at_8C = 0x3F800000u;
	Matrix4x4Multiply(frame + 0xB4u, camera_3 + 0x190u, frame + 0x50u);
	Matrix4x4Multiply(frame + 0xF4u, frame + 0xB4u, esi + 0x120u);
	RenderToTexture(camera_3, MEM32(saved_item + 0x40u), frame + 0x50u, esi + 0xE0u);
	eax = ShadowDrawMaterial;
	ecx = local->at_24;
	local->at_90[1] = 0u;
	local->at_90[0] = eax;
	if ((MEM8(ecx + 0xC0u) & 0x10u) == 0u)
		f0 = 1.0;
	else
	{
		edx = MEM32(ecx + 0x478u);
		ecx = MEM32(ecx + 0x474u) - vcGameTime + edx;
		local->at_8[3] = ecx;
		f0 = (double)(int32_t)local->at_8[3];
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_8[3] = edx;
		f1 = (double)(int32_t)local->at_8[3];
		if ((int32_t)edx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		f0 = x87_round(1.0 - x87_round(f0 / f1));
	}
	vcMaterialSetOpacity(eax, float_to_bits((float)x87_round(x87_round(x87_round(x87_round(1.0 - x87_round((double)local->at_34 / FLOAT_AT(esi + 0xCCu))) * 192.0) * f0) * 0.003921569f)));
	RenderMaterialBind(frame + 0x90u, camera_3, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSet(frame + 0xF4u, 0u);
	eax = 0x103u;
	if (vcRenderTextureStageStates(21) != 0x103u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x400u;
		vcRenderTextureStageStates(21) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(21) = eax;
	}
	eax = 0x20000u;
	if (vcRenderTextureStageStates(28) != 0x20000u)
	{
		vcRenderTextureStageStates(28) = eax;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0013EB69u, 2, 0u, eax);
	}
	eax = TerrainDrawTilesInBox(MEM32(esi + 0xD8u), frame + 0x38u);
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
	g_eax = ShadowBoundsUpdate(ARG32(0), ARG32(1), ARG32(2));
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
