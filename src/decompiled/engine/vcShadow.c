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
uint32_t vcShadow_Create(uint32_t handle)
{
	uint32_t allocated = 0, vc_shadow = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	x86_call(crt_calloc, 0x0012F69Du, 2, 1u, 0x194u);
	allocated = g_eax;
	vc_shadow = allocated;
	vcSceneObjectInit(handle_2, vc_shadow, 0x1014u);
	MEM32(vc_shadow + 0xBCu) = 0u;
	MEM32(vc_shadow + 0xD8u) = 0u;
	return vc_shadow;
}

/* The vcShadow class destroy: lets go of the object the shadow is cast from (+0xD8), takes the shadow
   out of the scene (vcSceneObjectRemove) and frees it. */
uint32_t vcShadow_Destroy(uint32_t handle, uint32_t object)
{
	uint32_t result = 0, vc_shadow = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_shadow = object;
	vcObjectRelease(vcShadow_terrain(vc_shadow));
	vcSceneObjectRemove(handle_2, vc_shadow);
	x86_call(crt_free, 0x0012F6F2u, 1, vc_shadow);
	result = g_eax;
	return result;
}

/* The vcShadow size in bytes: 0x194, always. */
uint32_t vcShadow_GetSize(void)
{
	return 0x194u;
}

typedef volatile struct
{
	float extent[3];
	uint32_t at_C;
	float corner_a_x;
	float corner_a_y;
	float corner_a_z;
	uint8_t gap_1C[24];
	float box_max[3];
	float at_40[4];
} vcShadowQueueDraw_Locals;

/* Tests the box built from the object at arg0 against the collision grid with TerrainBoxCoversDrawnTile
   and, when that reports a block, transforms the box planes with PlaneSetTransformInverse, classifies
   them with BoxClassifyAgainstPlanes and appends a corner slot made by BoxGetCornersByDirection through
   ArrayAppendSlot. */
uint32_t vcShadowQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	vcShadowQueueDraw_Locals *local = NULL;
	uint32_t box_max = 0, box_min = 0, camera = 0, centre = 0, draw_record = 0, extent = 0, frame = 0, near_corner = 0, near_normal = 0, plane_mask = 0, shadow = 0, shadow_position = 0, vc_class = 0, vc_shadow_handle = 0, vector3 = 0;
	uint32_t visible_2 = 0, view_2 = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA0u;
	frame = g_esp;
	local = (vcShadowQueueDraw_Locals *)XBOX_PTR(frame);
	view_2 = view;
	visible_2 = visible;
	vc_shadow_handle = handle;
	if (vc_shadow_handle != vcObjectCacheHandle)
	{
		if (vc_shadow_handle == 0u || (vc_shadow_handle & ~0xFFFFFFu) != 0u)
			shadow = 0u;
		else
		{
			vc_class = vcClassByType(vc_shadow_handle >> 16);
			vcObjectCacheHandle = vc_shadow_handle;
			shadow = MEM32((vc_shadow_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = shadow;
		}
	}
	else
		shadow = vcObjectCacheData;
	f0 = x87_round((double)vcShadow_spread(shadow) + (double)vcShadow_radius(shadow));
	shadow_position = shadow + 0x24u;
	local->at_C = 0x7Fu;
	local->extent[0] = (float)f0;
	local->extent[1] = (float)f0;
	local->extent[2] = (float)f0;
	centre = shadow_position;
	extent = frame;
	box_min = frame + 0x28u;
	y = x87_round((double)Vector3_y(centre) - (double)Vector3_y(extent));
	t1 = x87_round((double)Vector3_z(centre) - (double)Vector3_z(extent));
	Vector3_x(box_min) = (float)x87_round((double)Vector3_x(centre) - (double)Vector3_x(extent));
	Vector3_y(box_min) = (float)y;
	Vector3_z(box_min) = (float)t1;
	vector3 = shadow_position;
	extent = frame;
	box_max = frame + 0x34u;
	f1 = x87_round((double)Vector3_y(vector3) + (double)Vector3_y(extent));
	t2 = x87_round((double)Vector3_z(vector3) + (double)Vector3_z(extent));
	local->box_max[0] = (float)x87_round((double)Vector3_x(vector3) + (double)Vector3_x(extent));
	local->box_max[1] = (float)f1;
	local->box_max[2] = (float)t2;
	draw_record = TerrainBoxCoversDrawnTile(vcShadow_terrain(shadow), frame + 0x28u);
	if (draw_record == 0u)
	{
		g_esp = g_esp + 0xA0u;
		return draw_record;
	}
	camera = view_2;
	PlaneSetTransformInverse(frame + 0x40u, camera + 0x90u, shadow, shadow_position);
	if (visible_2 == 0u)
	{
		draw_record = BoxClassifyAgainstPlanes(frame + 0x40u, shadow + 0x60u);
		if (draw_record == 0u)
		{
			g_esp = g_esp + 0xA0u;
			return draw_record;
		}
		local->at_C = (((draw_record != 2u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(shadow + 0x60u, frame + 0x40u, frame + 0x10u, frame + 0x1Cu);
	draw_record = ArrayAppendSlot(camera, 1u);
	DrawRecord_draw(draw_record) = vcShadowDraw_VA;
	DrawRecord_object(draw_record) = vc_shadow_handle;
	DrawRecord_part(draw_record) = 0u;
	near_normal = frame + 0x40u;
	near_corner = frame + 0x10u;
	DrawRecord_depth(draw_record) = (float)x87_round((float)x87_round(x87_round((double)local->at_40[2] * (double)local->corner_a_z) + x87_round(x87_round((double)local->at_40[1] * (double)local->corner_a_y) + x87_round((double)local->at_40[0] * (double)local->corner_a_x))) - (double)local->at_40[3]);
	Matrix4x4_xx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[0];
	Matrix4x4_xy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[3];
	Matrix4x4_xz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[6];
	Matrix4x4_xw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_yx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[1];
	Matrix4x4_yy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[4];
	Matrix4x4_yz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[7];
	Matrix4x4_yw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_zx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[2];
	Matrix4x4_zy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[5];
	Matrix4x4_zz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(shadow)[8];
	Matrix4x4_zw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_translation_x(DrawRecord_transform_VA(draw_record)) = Vector3_x(shadow_position);
	Matrix4x4_translation_y(DrawRecord_transform_VA(draw_record)) = Vector3_y(vcSceneObject_position_VA(shadow));
	Matrix4x4_translation_z(DrawRecord_transform_VA(draw_record)) = Vector3_z(vcSceneObject_position_VA(shadow));
	plane_mask = local->at_C;
	Matrix4x4_translation_w(DrawRecord_transform_VA(draw_record)) = 1.0;
	DrawRecord_sort_order(draw_record) = 0;
	DrawRecord_sort_handle(draw_record) = ShadowDrawMaterial;
	DrawRecord_clip_flags(draw_record) = plane_mask;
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
	uint32_t caster_position = 0, frame = 0, ignored = 0, rotation_matrix = 0, shadow = 0, vc_shadow = 0, vc_shadow_handle = 0;
	uint32_t rotation_2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	rotation_2 = rotation;
	vc_shadow_handle = handle;
	if (vc_shadow_handle != vcObjectCacheHandle)
	{
		if (vc_shadow_handle == 0u || (vc_shadow_handle & ~0xFFFFFFu) != 0u)
			shadow = 0u;
		else
		{
			vcObjectCacheHandle = vc_shadow_handle;
			vc_shadow = MEM32((vc_shadow_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_shadow_handle >> 16)));
			vcObjectCacheData = vc_shadow;
			shadow = vc_shadow;
		}
	}
	else
		shadow = vcObjectCacheData;
	caster_position = position;
	TerrainGetHeightAtPoint(vcShadow_terrain(shadow), caster_position, frame, &ignored, &caster_position, &shadow, &f0);
	MEMF(shadow + 0xC0u) = (float)f0;
	f0 = x87_round(FLOAT_AT(caster_position + 4u) - f0);
	MEMF(shadow + 0xC8u) = (float)f0;
	if (!(f0 > FLOAT_AT(shadow + 0xCCu)))
	{
		rotation_matrix = rotation_2;
		Matrix3x3_xy(rotation_matrix) = 0.0f;
		Matrix3x3_xz(rotation_matrix) = 0.0f;
		Matrix3x3_yx(rotation_matrix) = 0.0f;
		Matrix3x3_yz(rotation_matrix) = 0.0f;
		Matrix3x3_zx(rotation_matrix) = 0.0f;
		Matrix3x3_zy(rotation_matrix) = 0.0f;
		Matrix3x3_xx(rotation_matrix) = 1.0;
		Matrix3x3_yy(rotation_matrix) = 1.0;
		Matrix3x3_zz(rotation_matrix) = 1.0;
		f0_2 = x87_round(FLOAT_AT(shadow + 0xC8u) * 0.25);
		MEMF(shadow + 0xC4u) = (float)f0_2;
		f0_2 = x87_round(f0_2 + FLOAT_AT(shadow + 0xBCu));
		f1 = -f0_2;
		MEMF(shadow + 0x60u) = (float)f1;
		MEMF(shadow + 0x64u) = (float)f1;
		MEMF(shadow + 0x68u) = (float)f1;
		MEMF(shadow + 0x6Cu) = (float)f0_2;
		MEMF(shadow + 0x70u) = (float)f0_2;
		MEMF(shadow + 0x74u) = (float)f0_2;
		g_esp = g_esp + 0xCu;
		return rotation_matrix;
	}
	MEM32(shadow + 0x60u) = 0x7F7FFFFFu;
	MEM32(shadow + 0x64u) = 0x7F7FFFFFu;
	MEM32(shadow + 0x68u) = 0x7F7FFFFFu;
	MEM32(shadow + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(shadow + 0x70u) = 0xFF7FFFFFu;
	MEM32(shadow + 0x74u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0xCu;
	return 0xFF7FFFFFu;
}

typedef volatile struct
{
	uint32_t desc;
	uint8_t gap_4[32];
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
	uint32_t frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcShadow_Register_Locals *)XBOX_PTR(frame);
	edx = (edx & ~0xFFu) | ((uint8_t)VcShadowText(8));
	x86_rep_stos32(frame, 0u, 0x17u);
	x86_rep_movs8(frame + 4u, VcShadowText_VA, 9u);
	local->at_30[0] = 4u;
	local->at_30[3] = vcDefault_ReturnArg3_VA;
	local->at_54 = vcShadow_GetSize_VA;
	local->at_30[1] = vcShadow_Create_VA;
	local->at_4C = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcShadow_Destroy_VA;
	local->at_30[4] = vcDefault_ReturnOne_VA;
	local->desc = 0x14u;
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
	uint32_t ground_2 = 0, ignored = 0, old_terrain = 0, shadow = 0, vc_shadow = 0, vc_shadow_handle = 0;
	float radius_value = 0;
	double f0 = 0;

	vc_shadow_handle = handle;
	if (vc_shadow_handle != vcObjectCacheHandle)
	{
		if (vc_shadow_handle == 0u || (vc_shadow_handle & ~0xFFFFFFu) != 0u)
			shadow = 0u;
		else
		{
			vcObjectCacheHandle = vc_shadow_handle;
			vc_shadow = MEM32((vc_shadow_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_shadow_handle >> 16)));
			vcObjectCacheData = vc_shadow;
			shadow = vc_shadow;
		}
	}
	else
		shadow = vcObjectCacheData;
	old_terrain = vcShadow_terrain(shadow);
	ground_2 = ground;
	vcShadow_radius_BITS(shadow) = radius;
	if (old_terrain != 0u)
		vcObjectRelease(ground_2);
	vcShadow_terrain(shadow) = ground_2;
	vcObjectAddRef(ground_2);
	f0 = -(double)vcShadow_radius(shadow);
	radius_value = vcShadow_radius(shadow);
	LevelBox_min_x(vcSceneObject_bounds_VA(shadow)) = (float)f0;
	vcShadow_max_height_BITS(shadow) = max_height;
	LevelBox_min_z(vcSceneObject_bounds_VA(shadow)) = (float)f0;
	LevelBox_min_y(vcSceneObject_bounds_VA(shadow)) = 0.0f;
	LevelBox_max_x(vcSceneObject_bounds_VA(shadow)) = radius_value;
	LevelBox_max_y(vcSceneObject_bounds_VA(shadow)) = 0.0f;
	LevelBox_max_z(vcSceneObject_bounds_VA(shadow)) = radius_value;
	SceneObjectInsertBoundsAndHitBounds(ignored, shadow, shadow, shadow + 0x24u);
}

typedef volatile struct
{
	uint32_t direction_x;
	uint32_t direction_y;
	uint32_t direction_z;
	uint32_t at_C[2];
	uint32_t matrix[9];
	uint32_t matrix4x4_xx;
	uint32_t matrix4x4_xy;
	uint32_t matrix4x4_xz;
	uint32_t matrix4x4_xw;
	uint32_t matrix4x4_yx;
	uint32_t matrix4x4_yy;
	uint32_t matrix4x4_yz;
	uint32_t matrix4x4_yw;
	uint32_t matrix4x4_zx;
	uint32_t matrix4x4_zy;
	uint32_t matrix4x4_zz;
	uint32_t matrix4x4_zw;
	uint32_t matrix4x4_translation_x;
	uint32_t matrix4x4_translation_y;
	uint32_t matrix4x4_translation_z;
	uint32_t matrix4x4_translation_w;
	float matrix4x4_xx_2;
	uint8_t gap_7C[16];
	float matrix4x4_yy_2;
	uint8_t gap_90[16];
	uint32_t matrix4x4_zz_2;
	uint32_t matrix4x4_zw_2;
	uint8_t gap_A8[8];
	uint32_t matrix4x4_translation_z_2;
} ShadowCreateForObject_Locals;

/* Makes the shadow of an object: creates a vcShadow (class 0x14), gives it its ground object, radius and
   height limit (ShadowBoundsInitialize), sets its transform, attaches it to the scene object in arg1 and
   builds its projection from the field of view in arg5; answers its handle, 0 when there is no ground
   object. The models' Create functions (VF1SXFighterCreateModel, the turrets') call it. */
uint32_t ShadowCreateForObject(uint32_t ground_object, uint32_t scene_object, uint32_t radius, uint32_t height_limit, uint32_t position, uint32_t field_of_view, uint32_t light_distance)
{
	ShadowCreateForObject_Locals *local = NULL;
	uint32_t frame = 0, ground_object_2 = 0, ignored = 0, ignored_2 = 0, light_direction = 0, light_offset = 0, object_handle = 0, object_handle_2 = 0, owner_object = 0, shadow = 0, vc_class = 0;
	uint32_t scene_object_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0xB8u;
	frame = g_esp;
	local = (ShadowCreateForObject_Locals *)XBOX_PTR(frame);
	scene_object_2 = scene_object;
	ground_object_2 = ground_object;
	if (ground_object_2 == 0u)
	{
		g_esp = g_esp + 0xB8u;
		return 0u;
	}
	object_handle = vcObjectCreate(0x14u);
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			shadow = 0u;
		else
		{
			vc_class = vcClassByType(object_handle_2 >> 16);
			vcObjectCacheHandle = object_handle_2;
			shadow = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = shadow;
		}
	}
	else
		shadow = vcObjectCacheData;
	ShadowBoundsInitialize(object_handle_2, ground_object_2, radius, height_limit);
	local->matrix[0] = 0x3F800000u;
	local->matrix[1] = 0u;
	local->matrix[2] = 0u;
	local->matrix[3] = 0u;
	local->matrix[4] = 0x3F800000u;
	local->matrix[5] = 0u;
	local->matrix[6] = 0u;
	local->matrix[7] = 0u;
	local->matrix[8] = 0x3F800000u;
	SceneObjectSetTransform(object_handle_2, frame + 0x14u, position);
	owner_object = scene_object_2;
	vcSceneObjectAttach(object_handle_2, owner_object, 0xFFFFFFFFu);
	vcObjectRelease(object_handle_2);
	MEM32(shadow + 0xDCu) = owner_object;
	MEM32(shadow + 0x190u) = 1u;
	x86_rep_stos32(frame + 0x78u, 0u, 0x10u);
	local->matrix4x4_zz_2 = 0x3F800347u;
	local->matrix4x4_translation_z_2 = 0xBF800347u;
	local->matrix4x4_zw_2 = 0x3F800000u;
	f0 = x87_round(1.0 / x87_tan(x87_round(x87_float(field_of_view) * 0.008726646f)));
	local->matrix4x4_xx_2 = (float)f0;
	local->matrix4x4_yy_2 = (float)f0;
	x86_rep_movs32(shadow + 0xE0u, frame + 0x78u, 0x10u);
	local->matrix4x4_xy = 0u;
	local->matrix4x4_xz = 0u;
	local->matrix4x4_xw = 0u;
	local->matrix4x4_yx = 0u;
	local->matrix4x4_yz = 0u;
	local->matrix4x4_yw = 0u;
	local->matrix4x4_zx = 0u;
	local->matrix4x4_zy = 0u;
	local->matrix4x4_zw = 0u;
	local->matrix4x4_translation_z = 0u;
	local->matrix4x4_zz = 0x3F800000u;
	local->matrix4x4_translation_w = 0x3F800000u;
	local->matrix4x4_translation_x = 0x3F000000u;
	local->matrix4x4_translation_y = 0x3F000000u;
	local->matrix4x4_xx = 0x3F000000u;
	local->matrix4x4_yy = 0xBF000000u;
	Matrix4x4MultiplyInto(shadow + 0x120u, frame + 0x78u, frame + 0x38u);
	MEM32(shadow + 0xD0u) = light_distance;
	local->direction_x = 0u;
	local->direction_y = 0xBF800000u;
	local->direction_z = 0u;
	VectorNormalize(frame, &ignored, &ignored64);
	OrthonormalBasisBuildFromDirection(shadow + 0x160u, frame, &ignored, &ignored_2);
	local->at_C[0] = frame;
	local->at_C[1] = shadow + 0x184u;
	light_direction = local->at_C[0];
	light_offset = local->at_C[1];
	f1 = x87_round(FLOAT_AT(light_direction + 4u) * x87_float(light_distance));
	t1 = x87_round(FLOAT_AT(light_direction + 8u) * x87_float(light_distance));
	MEMF(light_offset) = (float)x87_round(FLOAT_AT(light_direction) * x87_float(light_distance));
	MEMF(light_offset + 4u) = (float)f1;
	MEMF(light_offset + 8u) = (float)t1;
	g_esp = g_esp + 0xB8u;
	return object_handle_2;
}

/* Sets +0x190 (visible) of the vcShadow a handle names (nothing for no handle): vcShadow's maker leaves
   it 1; VeritechInitialize sets it to 1 unless a player controls the veritech (flag 0x8000) and other
   places of the veritech and PlayerStandInMSONodeApplyState set 0; ZenShuttleCloneObject and
   ZenReEntryPodCreateSceneObject call it on the shadow ShadowCreateForObject makes. No reader of the
   word was found. */
uint32_t vcShadowSetVisible(uint32_t handle, uint32_t visible)
{
	uint32_t vc_shadow = 0, vc_shadow_handle = 0;

	vc_shadow_handle = handle;
	if (vc_shadow_handle == 0u)
		return vc_shadow_handle;
	if (vc_shadow_handle == vcObjectCacheHandle)
	{
		vc_shadow = vcObjectCacheData;
		vcShadow_visible(vc_shadow) = visible;
		return vc_shadow;
	}
	if ((vc_shadow_handle & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = vc_shadow_handle;
		vc_shadow = MEM32((vc_shadow_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_shadow_handle >> 16)));
		vcObjectCacheData = vc_shadow;
		vcShadow_visible(vc_shadow) = visible;
		return vc_shadow;
	}
	vc_shadow_handle = 0u;
	MEM32(0x190u) = visible;
	return vc_shadow_handle;
}

/* When 0x248DC4 is set, releases the three shadow fill objects at 0x248DC8, 0x248DCC and 0x248DD0
   through vcObjectRelease. */
void ShadowFillMaterialRelease(void)
{
	if (ShadowMaterialsMade != 0u)
	{
		vcObjectRelease(ShadowFillMaterial);
		vcObjectRelease(ShadowDrawMaterial);
		vcObjectRelease(ShadowTextureObject);
	}
}

/* Creates the 512x512 shadow fill texture with D3DDevice_CreateTexture2 and the
   ShadowFillMaterialText_VA vcObjects, sets their material fields and calls vcMaterialSetTexture before
   marking 0x248DC4 initialized. */
uint32_t ShadowFillMaterialCreate(void)
{
	uint32_t eax = 0, fill_record = 0, material_handle = 0, name_text = 0, object_data = 0, object_handle = 0, result = 0, shadow_texture_object = 0, texture_record = 0;

	ShadowMaterialsMade = 0u;
	result = x86_call(D3DDevice_CreateTexture2, 0x0013E412u, 7, 0x200u, 0x200u, 1u, 1u, 1u, 6u, 3u);
	ShadowRenderTexture = result;
	if (result != 0u)
	{
		result = vcObjectCreate(2u);
		material_handle = result;
		ShadowFillMaterial = material_handle;
		if (material_handle != 0u)
		{
			object_data = vcObjectCacheResolve(result);
			fill_record = object_data;
			vcObjectSetName(material_handle, ShadowFillMaterialText_VA);
			ColorRGB_red(vcMaterial_diffuse_VA(fill_record)) = 0.0f;
			ColorRGB_green(vcMaterial_diffuse_VA(fill_record)) = 0.0f;
			ColorRGB_blue(vcMaterial_diffuse_VA(fill_record)) = 0.0f;
			ColorRGB_red(vcMaterial_emissive_VA(fill_record)) = 0.0f;
			ColorRGB_green(vcMaterial_emissive_VA(fill_record)) = 0.0f;
			ColorRGB_blue(vcMaterial_emissive_VA(fill_record)) = 0.0f;
			vcMaterial_alpha(fill_record) = 1.0;
			vcMaterial_flags(fill_record) = 0x62u;
			vcMaterial_texture_flags(fill_record)[0] = 1u;
			vcMaterial_white(fill_record) = 0u;
			vcMaterial_draw_list(fill_record) = 0u;
			vcMaterial_sort_order(fill_record) = 0;
			MEM32(fill_record + 0x44u) = 0u;
			shadow_texture_object = vcObjectCreate(1u);
			ShadowTextureObject = shadow_texture_object;
			object_data = vcObjectCacheResolve(shadow_texture_object);
			texture_record = object_data;
			name_text = x86_call(vcFormat_entry, 0x0013E49Eu, 2, FormatShadowRenderTexture_VA, 0u);
			vcObjectSetName(ShadowTextureObject, name_text);
			MEM32(texture_record + 0x4u) = 0u;
			vcTexture_flags(texture_record) = 0x221u;
			vcTexture_object_count(texture_record) = 0;
			vcTexture_width(texture_record) = 0x200u;
			vcTexture_height(texture_record) = 0x200u;
			vcTexture_memory_size(texture_record) = 0x100000;
			vcTexture_mip_levels(texture_record) = 1u;
			vcTexture_resource(texture_record) = ShadowRenderTexture;
			vcTexture_objects(texture_record) = 0u;
			result = vcObjectCreate(2u);
			ShadowDrawMaterial = result;
			if (result != 0u)
			{
				vcObjectSetName(result, ShadowDrawMaterialText_VA);
				eax = ShadowDrawMaterial;
				object_data = vcObjectCacheResolve(eax);
				object_handle = ShadowTextureObject;
				MEM32(object_data) = 0x3F800000u;
				MEM32(object_data + 4u) = 0x3F800000u;
				MEM32(object_data + 8u) = 0x3F800000u;
				MEM32(object_data + 0x24u) = 0u;
				MEM32(object_data + 0x28u) = 0u;
				MEM32(object_data + 0x2Cu) = 0u;
				MEM32(object_data + 0x30u) = 0x3F800000u;
				MEM32(object_data + 0x34u) = 0x43u;
				MEM32(object_data + 0x60u) = 3u;
				MEM32(object_data + 0x38u) = 0u;
				MEM32(object_data + 0x3Cu) = 0u;
				MEM32(object_data + 0x40u) = 0u;
				MEM32(object_data + 0x44u) = 4u;
				result = vcMaterialSetTexture(ShadowDrawMaterial, 0u, object_handle);
				ShadowMaterialsMade = 1u;
			}
		}
	}
	return result;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[3];
	float at_18[3];
	uint32_t at_24;
	uint8_t gap_28[12];
	float at_34;
	uint8_t gap_38[24];
	float world_transform_xx;
	float world_transform_xy;
	float world_transform_xz;
	uint32_t world_transform_xw;
	float world_transform_yx;
	float world_transform_yy;
	float world_transform_yz;
	uint32_t world_transform_yw;
	float world_transform_zx;
	float world_transform_zy;
	float world_transform_zz;
	uint32_t world_transform_zw;
	float world_transform_translation_x;
	float world_transform_translation_y;
	float world_transform_translation_z;
	uint32_t world_transform_translation_w;
	uint32_t material;
	uint32_t material_flags;
} vcShadowDraw_Locals;

/* Renders a grid region by transforming the object's position and orientation, building a texture matrix
   with Matrix4x4Multiply and RenderToTexture, computing an alpha fade from vcGameTime against the
   object's timer fields, setting the D3D texture stage states, and drawing it with TerrainDrawTilesInBox
   after TransformSet and LightEnableFromObjectLists. */
uint32_t vcShadowDraw(uint32_t camera, uint32_t item)
{
	vcShadowDraw_Locals *local = NULL;
	uint32_t box_max = 0, box_min = 0, cached_handle = 0, camera_2 = 0, camera_3 = 0, caster = 0, casting_object = 0, centre = 0, d3_d_dirty_flags = 0, delta = 0, draw_material = 0, extent = 0, fade_duration = 0, fade_left = 0, frame = 0, ignored = 0, ignored_2 = 0, light_offset = 0, light_position = 0, point = 0, record = 0, result = 0, shadow = 0, shadow_handle = 0, shadow_position = 0, vc_class = 0, vc_object_cache_data = 0;
	uint32_t item_2 = 0, camera_5 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x134u;
	frame = g_esp;
	local = (vcShadowDraw_Locals *)XBOX_PTR(frame);
	camera_5 = camera;
	item_2 = item;
	shadow_handle = DrawRecord_object(item);
	cached_handle = vcObjectCacheHandle;
	if (shadow_handle != cached_handle)
	{
		if (shadow_handle == 0u || (shadow_handle & ~0xFFFFFFu) != 0u)
		{
			record = vcObjectCacheData;
			shadow = 0u;
		}
		else
		{
			cached_handle = shadow_handle;
			vc_class = vcClassByType(shadow_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			record = MEM32((shadow_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = record;
			shadow = record;
		}
	}
	else
	{
		record = vcObjectCacheData;
		shadow = record;
	}
	casting_object = vcShadow_casting_object(shadow);
	if (casting_object != cached_handle)
	{
		if (casting_object == 0u || (casting_object & ~0xFFFFFFu) != 0u)
			local->at_24 = 0u;
		else
		{
			vcObjectCacheHandle = casting_object;
			vc_object_cache_data = MEM32((casting_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(casting_object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			local->at_24 = vc_object_cache_data;
		}
	}
	else
		local->at_24 = record;
	shadow_position = shadow + 0x24u;
	local->at_0[0] = Vector3_x(vcSceneObject_position_VA(shadow));
	local->at_0[1] = Vector3_y(vcSceneObject_position_VA(shadow));
	f0 = (double)local->at_0[1];
	local->at_0[2] = Vector3_z(vcSceneObject_position_VA(shadow));
	local->at_0[1] = (float)x87_round(f0 - (double)vcShadow_height_above_ground(shadow));
	local->at_C[1] = frame;
	local->at_C[0] = frame + 0x28u;
	point = local->at_C[1];
	camera_2 = camera;
	delta = local->at_C[0];
	y = x87_round((double)Vector3_y(point) - (double)Camera_position(camera_2)[1]);
	t1 = x87_round((double)Vector3_z(point) - (double)Camera_position(camera_2)[2]);
	Vector3_x(delta) = (float)x87_round((double)Vector3_x(point) - (double)Camera_position(camera_2)[0]);
	Vector3_y(delta) = (float)y;
	Vector3_z(delta) = (float)t1;
	f0_2 = Vector3Length(frame + 0x28u);
	camera_3 = camera_5;
	f0_2 = x87_round(f0_2 * (double)Camera_field_of_view(camera_3));
	local->at_34 = (float)f0_2;
	t2 = (double)vcShadow_max_height(shadow);
	result = (delta & ~0xFFFFu) | (uint16_t)x87_status(f0_2, t2, 0u);
	if (f0_2 > t2)
	{
		g_esp = g_esp + 0x134u;
		return result;
	}
	f0 = x87_round((double)vcShadow_spread(shadow) + (double)vcShadow_radius(shadow));
	local->at_C[0] = frame + 0x18u;
	local->at_C[2] = shadow_position;
	local->at_18[0] = (float)f0;
	local->at_C[1] = frame + 0x38u;
	local->at_18[1] = (float)f0;
	local->at_18[2] = (float)f0;
	centre = local->at_C[2];
	extent = local->at_C[0];
	box_min = local->at_C[1];
	y = x87_round((double)Vector3_y(centre) - (double)Vector3_y(extent));
	t3 = x87_round((double)Vector3_z(centre) - (double)Vector3_z(extent));
	Vector3_x(box_min) = (float)x87_round((double)Vector3_x(centre) - (double)Vector3_x(extent));
	Vector3_y(box_min) = (float)y;
	Vector3_z(box_min) = (float)t3;
	local->at_C[1] = frame + 0x18u;
	local->at_C[0] = shadow_position;
	local->at_C[2] = frame + 0x44u;
	centre = local->at_C[0];
	extent = local->at_C[1];
	box_max = local->at_C[2];
	y = x87_round((double)Vector3_y(centre) + (double)Vector3_y(extent));
	t4 = x87_round((double)Vector3_z(centre) + (double)Vector3_z(extent));
	Vector3_x(box_max) = (float)x87_round((double)Vector3_x(centre) + (double)Vector3_x(extent));
	Vector3_y(box_max) = (float)y;
	Vector3_z(box_max) = (float)t4;
	local->at_0[0] = Vector3_x(shadow_position);
	local->at_0[1] = Vector3_y(vcSceneObject_position_VA(shadow));
	local->at_0[2] = Vector3_z(vcSceneObject_position_VA(shadow));
	local->at_C[1] = shadow + 0x184u;
	local->at_C[0] = frame;
	local->at_C[2] = frame;
	point = local->at_C[0];
	light_offset = local->at_C[1];
	light_position = local->at_C[2];
	y = x87_round((double)Vector3_y(point) - FLOAT_AT(light_offset + 4u));
	t5 = x87_round((double)Vector3_z(point) - FLOAT_AT(light_offset + 8u));
	Vector3_x(light_position) = (float)x87_round((double)Vector3_x(point) - FLOAT_AT(light_offset));
	Vector3_y(light_position) = (float)y;
	Vector3_z(light_position) = (float)t5;
	f0 = (double)local->at_0[2];
	local->world_transform_xx = vcShadow_light_rotation(shadow)[0];
	local->world_transform_xy = vcShadow_light_rotation(shadow)[1];
	local->world_transform_xz = vcShadow_light_rotation(shadow)[2];
	local->world_transform_xw = 0u;
	local->world_transform_yx = vcShadow_light_rotation(shadow)[3];
	local->world_transform_yy = vcShadow_light_rotation(shadow)[4];
	local->world_transform_yz = vcShadow_light_rotation(shadow)[5];
	local->world_transform_yw = 0u;
	local->world_transform_zx = vcShadow_light_rotation(shadow)[6];
	local->world_transform_zy = vcShadow_light_rotation(shadow)[7];
	local->world_transform_zz = vcShadow_light_rotation(shadow)[8];
	local->world_transform_zw = 0u;
	local->world_transform_translation_x = (float)-x87_round(x87_round(x87_round(f0 * (double)vcShadow_light_rotation(shadow)[6]) + x87_round((double)local->at_0[1] * (double)vcShadow_light_rotation(shadow)[3])) + x87_round((double)local->at_0[0] * (double)vcShadow_light_rotation(shadow)[0]));
	local->world_transform_translation_y = (float)-x87_round(x87_round(x87_round((double)local->at_0[0] * (double)vcShadow_light_rotation(shadow)[1]) + x87_round((double)local->at_0[2] * (double)vcShadow_light_rotation(shadow)[7])) + x87_round((double)local->at_0[1] * (double)vcShadow_light_rotation(shadow)[4]));
	local->world_transform_translation_z = (float)-x87_round(x87_round(x87_round((double)local->at_0[1] * (double)vcShadow_light_rotation(shadow)[5]) + x87_round((double)local->at_0[0] * (double)vcShadow_light_rotation(shadow)[2])) + x87_round((double)local->at_0[2] * (double)vcShadow_light_rotation(shadow)[8]));
	local->world_transform_translation_w = 0x3F800000u;
	Matrix4x4Multiply(frame + 0xB4u, camera_3 + 0x190u, frame + 0x50u);
	Matrix4x4Multiply(frame + 0xF4u, frame + 0xB4u, shadow + 0x120u);
	RenderToTexture(camera_3, DrawRecord_object(item_2), frame + 0x50u, shadow + 0xE0u);
	draw_material = ShadowDrawMaterial;
	caster = local->at_24;
	local->material_flags = 0u;
	local->material = draw_material;
	if ((((uint8_t)vcMultiSubObject_object_flags(caster)) & 0x10u) == 0u)
		f0 = 1.0;
	else
	{
		fade_duration = MEM32(caster + 0x478u);
		fade_left = MEM32(caster + 0x474u) - vcGameTime + fade_duration;
		local->at_C[2] = fade_left;
		f0 = (double)(int32_t)local->at_C[2];
		if ((int32_t)fade_left < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_C[2] = fade_duration;
		f1 = (double)(int32_t)local->at_C[2];
		if ((int32_t)fade_duration < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		f0 = x87_round(1.0 - x87_round(f0 / f1));
	}
	vcMaterialSetOpacity(draw_material, float_to_bits((float)x87_round(x87_round(x87_round(x87_round(1.0 - x87_round((double)local->at_34 / (double)vcShadow_max_height(shadow))) * 192.0) * f0) * 0.003921569f)));
	RenderMaterialBind(frame + 0x90u, camera_3, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSet(frame + 0xF4u, 0u);
	if (vcRenderTextureStageStates(21) != 0x103u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x400u;
		vcRenderTextureStageStates(21) = 0x103u;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(21) = 0x103u;
	}
	if (vcRenderTextureStageStates(28) != 0x20000u)
	{
		vcRenderTextureStageStates(28) = 0x20000u;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0013EB69u, 2, 0u, 0x20000u);
	}
	result = TerrainDrawTilesInBox(vcShadow_terrain(shadow), frame + 0x38u);
	g_esp = g_esp + 0x134u;
	return result;
}

void vcShadow_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcShadow_Create(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcShadow_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcShadow_Destroy(ARG32(0), ARG32(1));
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
	ShadowFillMaterialRelease();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ShadowFillMaterialCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ShadowFillMaterialCreate();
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
