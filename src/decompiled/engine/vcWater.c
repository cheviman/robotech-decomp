/**
 *    Name:        engine/vcWater.c
 *    Description: the engine's vcWater class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcWater: allocates its 0x12C bytes, zeroed (its objects 0), and starts its
   scene object (vcSceneObjectInit, flags 0x14). */
uint32_t vcWater_Create(uint32_t edx, uint32_t handle)
{
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x12Cu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00121EADu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x14u;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xF8u) = 0u;
	MEM32(esi + 0x120u) = 0u;
	MEM32(esi + 0x124u) = 0u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x00121ED6u, 3, handle, object, flags);
	eax = esi;
	return eax;
}

/* The destroy callback of vcWater: releases its vertex buffer (WaterReleaseVertexBuffer), takes it out
   of the scene, lets go of its four objects (+0xBC, +0xF8, +0x120, +0x124) and frees the record. */
uint32_t vcWater_Destroy(uint32_t edx, uint32_t handle, uint32_t water)
{
	uint32_t eax = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, material = 0, primary_scene_object = 0, secondary_scene_object = 0, vc_water = 0, vc_water_2 = 0, vc_water_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_water = water;
	vc_water_2 = vc_water;
	WaterReleaseVertexBuffer(edx, vc_water_2);
	vc_water_3 = vc_water;
	handle = saved_handle;
	x86_call(vcSceneObjectRemove_entry, 0x00121EF6u, 2, handle, vc_water_3);
	edx = g_edx;
	material = vcWater_material(vc_water);
	x86_call(vcObjectRelease_entry, 0x00121F02u, 1, material);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	edx_2 = vcWater_second_material(vc_water);
	handle = edx_2;
	g_edx = edx_2;
	x86_call(vcObjectRelease_entry, 0x00121F0Eu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	primary_scene_object = vcWater_primary_scene_object(vc_water);
	vcWater_second_material_on(vc_water) = 0u;
	g_edx = edx_2;
	x86_call(vcObjectRelease_entry, 0x00121F24u, 1, primary_scene_object);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	secondary_scene_object = vcWater_secondary_scene_object(vc_water);
	g_edx = edx_2;
	x86_call(vcObjectRelease_entry, 0x00121F30u, 1, secondary_scene_object);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	vc_water_2 = vc_water;
	g_edx = edx_2;
	x86_call(crt_free, 0x00121F36u, 1, vc_water_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The reload callback of vcWater: reloads the object it refers to (+0xBC) and, from version 4, the one
   at +0xF8, skipping the words of the water's own in the file between them (by the version). Hands back
   1. */
uint32_t vcWater_Reload(uint32_t file, uint32_t version, uint32_t water)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, file_2 = 0, file_3 = 0, material = 0, primary_scene_object = 0, second_material = 0, secondary_scene_object = 0, vc_water = 0;
	uint32_t saved_version = 0;

	saved_version = version;
	file_2 = file;
	vc_water = water;
	material = vcWater_material(vc_water);
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x00121F58u, 2, file_3, material);
	bytes = 0x14u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x00121F60u, 2, file_3, bytes);
	ebx = saved_version;
	if (ebx >= 3u)
	{
		bytes = 4u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00121F74u, 2, file_3, bytes);
	}
	if (ebx >= 4u)
	{
		second_material = vcWater_second_material(vc_water);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x00121F89u, 2, file_3, second_material);
		bytes = 4u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00121F91u, 2, file_3, bytes);
	}
	if (ebx == 5u)
	{
		primary_scene_object = vcWater_primary_scene_object(vc_water);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x00121FA6u, 2, file_3, primary_scene_object);
		secondary_scene_object = vcWater_secondary_scene_object(vc_water);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x00121FB3u, 2, file_3, secondary_scene_object);
	}
	eax = 1u;
	return eax;
}

/* Hands back the size of a vcWater: a size worked out from its two counts (+0xE0 and +0xE4) and, with a
   what to count, the sizes of the objects at +0xF8 and +0xBC. */
uint32_t vcWater_GetSize(uint32_t water, uint32_t what)
{
	uint32_t eax = 0, ebp = 0, esi = 0, material = 0, second_material = 0, vc_water = 0, what_2 = 0, what_3 = 0;

	what_2 = what;
	vc_water = water;
	esi = (((uint32_t)vcWater_rows(vc_water) + vcWater_columns(vc_water) + 0x11u) * 5u) << 2;
	if (what_2 == 0u)
	{
		eax = esi;
		return eax;
	}
	what_3 = what_2;
	second_material = vcWater_second_material(vc_water);
	eax = x86_call(vcObjectGetSize_entry, 0x00122013u, 2, second_material, what_3);
	ebp = eax;
	what_3 = what_2;
	material = vcWater_material(vc_water);
	eax = x86_call(vcObjectGetSize_entry, 0x00122022u, 2, material, what_3);
	eax += esi + ebp;
	return eax;
}

/* The vcWater's draw callback: culls the water against the view and queues WaterDraw for it with its
   place and material. */
uint32_t WaterQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t zero = 0;
	uint32_t a = 0, b = 0, box = 0, box_2 = 0, camera_2 = 0, camera_3 = 0, corner_a = 0, corner_b = 0, direction = 0, draw_record = 0, draw_record_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, list_index = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, rotation = 0;
	uint32_t stack_7C = 0, stack = 0;
	double f0 = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x78u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	camera_2 = camera;
	stack_7C = 0x7Fu;
	if (skip_cull == 0u)
	{
		position = edi + 0x24u;
		rotation = edi;
		planes = camera_2 + 0x90u;
		new_planes = g_esp + 0x18u;
		PlaneSetTransformInverse(new_planes, planes, rotation, position);
		box = edi + 0x60u;
		planes_2 = g_esp + 0x18u;
		BoxClassifyAgainstPlanes(planes_2, box, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		zero = eax - 2u == 0u;
		stack_7C = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	corner_b = g_esp + 0xCu;
	corner_a = g_esp;
	direction = g_esp + 0x18u;
	box_2 = edi + 0x60u;
	BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &edx);
	eax = MEM32(edi + 0xBCu);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		vcObjectCacheHandle = eax;
		edx = vcClassByType(eax >> 16);
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax;
		ebx = eax;
	}
	else
		ebx = vcObjectCacheData;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0x78u;
		return eax;
	}
	if (MEM32(ebx + 0x3Cu) != 1u)
		stack = 0u;
	else
		stack = 1u;
	camera_3 = camera_2;
	list_index = stack;
	draw_record_2 = ArrayAppendSlot(edx, camera_3, list_index);
	draw_record = draw_record_2;
	DrawRecord_object(draw_record) = handle_2;
	DrawRecord_draw(draw_record) = 0x142550u;
	MEM32(draw_record + 0x48u) = 0u;
	b = g_esp;
	a = g_esp + 0x18u;
	DrawRecord_sort_order(draw_record) = MEM32(ebx + 0x40u);
	f0 = Vector3Dot(a, b);
	DrawRecord_depth(draw_record) = (float)x87_round(f0 - FLOAT_AT(g_esp + 0x24u));
	Matrix4x4_xx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi);
	Matrix4x4_xy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0xCu);
	Matrix4x4_xz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x18u);
	Matrix4x4_xw_BITS(DrawRecord_transform_VA(draw_record)) = 0u;
	Matrix4x4_yx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 4u);
	Matrix4x4_yy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x10u);
	Matrix4x4_yz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x1Cu);
	Matrix4x4_yw_BITS(DrawRecord_transform_VA(draw_record)) = 0u;
	Matrix4x4_zx_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 8u);
	Matrix4x4_zy_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x14u);
	Matrix4x4_zz_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x20u);
	Matrix4x4_zw_BITS(DrawRecord_transform_VA(draw_record)) = 0u;
	Matrix4x4_translation_x_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x24u);
	Matrix4x4_translation_y_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x28u);
	eax = stack_7C;
	Matrix4x4_translation_z_BITS(DrawRecord_transform_VA(draw_record)) = MEM32(edi + 0x2Cu);
	Matrix4x4_translation_w_BITS(DrawRecord_transform_VA(draw_record)) = 0x3F800000u;
	DrawRecord_sort_handle(draw_record) = MEM32(edi + 0xBCu);
	MEM32(draw_record + 0x54u) = eax;
	g_esp = g_esp + 0x78u;
	return eax;
}

/* Sets the material a water draws with (vcWater.material), moving the references. */
void WaterSetMaterial(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	handle = MEM32(edi + 0xBCu);
	x86_call(vcObjectRelease_entry, 0x0012235Cu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = saved_object_handle;
	x86_call(vcObjectAddRef_entry, 0x00122366u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = handle_2;
	MEM32(edi + 0xBCu) = eax;
	x86_call(vcObjectMarkChanged_entry, 0x00122372u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_edx;
}

/* Gives a water its second_material and how that is blended over the first (second_material_on: 1 added,
   2 multiplied, 3 multiplied and doubled, 0 not drawn). */
void WaterSetSecondMaterial(uint32_t handle, uint32_t object_handle, uint32_t value)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_value = 0, saved_object_handle = 0;

	saved_object_handle = object_handle;
	saved_value = value;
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
	handle = MEM32(esi + 0xF8u);
	x86_call(vcObjectRelease_entry, 0x001223D6u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = saved_object_handle;
	x86_call(vcObjectAddRef_entry, 0x001223E0u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(esi + 0xF8u) = eax;
	MEM32(esi + 0x11Cu) = saved_value;
}

/* Sets a water's width, depth, columns, rows, wave_height and vertex_alpha, gives it the flat box of
   that size, builds its mesh (WaterBuildMesh) and puts it in the scene. */
void WaterInit(uint32_t handle, uint32_t width, uint32_t depth, uint32_t columns, uint32_t rows, uint32_t height, uint32_t arg6)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, position = 0, rotation = 0, water = 0;
	uint32_t stack = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0;

	stack_200000 = handle;
	eax = stack_200000;
	ecx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ecx || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	MEM32(esi + 0x64u) = ecx;
	MEM32(esi + 0x70u) = ecx;
	MEM32(esi + 0x7Cu) = ecx;
	MEM32(esi + 0x88u) = ecx;
	f0 = -x87_round(x87_float(width) * 0.5);
	handle = eax;
	f1 = -x87_round(x87_float(depth) * 0.5);
	MEMF(esi + 0x60u) = (float)f0;
	MEMF(esi + 0x68u) = (float)f1;
	f2 = -f0;
	stack_200000 = float_to_bits((float)f2);
	MEMF(esi + 0x6Cu) = (float)f2;
	MEM32(esi + 0x84u) = stack_200000;
	f2 = -f1;
	MEM32(esi + 0xE0u) = columns;
	stack = float_to_bits((float)f2);
	MEMF(esi + 0x74u) = (float)f2;
	MEM32(esi + 0x8Cu) = stack;
	t1 = f1;
	MEMF(esi + 0x78u) = (float)f0;
	MEM32(esi + 0xE4u) = rows;
	MEMF(esi + 0x80u) = (float)t1;
	MEM32(esi + 0xE8u) = width;
	MEM32(esi + 0xECu) = depth;
	MEM32(esi + 0xF0u) = height;
	MEM32(esi + 0xF4u) = arg6;
	x86_call(vcObjectMarkChanged_entry, 0x001224F7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_edx;
	water = esi;
	WaterBuildMesh(water);
	position = esi + 0x24u;
	rotation = esi;
	object = esi;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_2);
}

/* Gives a water the particle system of its ripples (vcWater.primary_scene_object): shown in the scene,
   emitting nothing by itself, 30 particles at most, lying flat; 0 takes it away. */
void WaterSetRippleParticles(uint32_t handle, uint32_t object_handle, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t clear = 0, count = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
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
	handle = MEM32(esi + 0x120u);
	x86_call(vcObjectRelease_entry, 0x0012256Cu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = saved_object_handle;
	if (eax == 0u)
	{
		handle = handle_2;
		MEM32(esi + 0x120u) = 0u;
		x86_call(vcObjectMarkChanged_entry, 0x0012263Du, 1, handle);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	handle = eax;
	x86_call(vcObjectAddRef_entry, 0x00122581u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	clear = 0x14u;
	set = 0u;
	handle = eax;
	MEM32(esi + 0x120u) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x00122591u, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	eax = MEM32(esi + 0x120u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	ecx = MEM32(eax + 0xECu) | 0x100u;
	MEM32(eax + 0x104u) = 0u;
	MEM32(eax + 0x100u) = 0u;
	MEM32(eax + 0xECu) = ecx;
	count = 0x1Eu;
	handle = MEM32(esi + 0x120u);
	vcParticleSystemSetCount(edx, handle, count);
	handle = MEM32(esi + 0x120u);
	vcParticleSystemStartEmitting(handle, &ignored_3, p_ebx, p_ebp);
	handle = handle_2;
	x86_call(vcObjectMarkChanged_entry, 0x00122627u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_edx;
}

/* Makes a ripple on a water: puts the point's height just over the water's highest wave and emits one
   particle of its ripple system there (vcParticleSystemEmitParticle). */
uint32_t WaterEmitRipple(uint32_t handle, uint32_t position, uint32_t particle_velocity)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, position_2 = 0, position_3 = 0, size = 0, velocity = 0;

	handle_2 = handle;
	esi = vcObjectCacheHandle;
	if (handle_2 != esi)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edx = 0u;
		}
		else
		{
			esi = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			edx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edx = eax;
	}
	ecx = MEM32(edx + 0x120u);
	if (ecx == 0u)
		return eax;
	if (ecx == esi)
	{
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round(FLOAT_AT(edx + 0xF0u) + FLOAT_AT(edx + 0x28u)) + 0.01f);
		size = MEM32(eax + 0x108u);
		velocity = particle_velocity;
		position_3 = position_2;
		handle = MEM32(edx + 0x120u);
		eax = vcParticleSystemEmitParticle(handle, position_3, velocity, size);
		return eax;
	}
	if ((ecx & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round(FLOAT_AT(edx + 0xF0u) + FLOAT_AT(edx + 0x28u)) + 0.01f);
		size = MEM32(eax + 0x108u);
		velocity = particle_velocity;
		position_3 = position_2;
		handle = MEM32(edx + 0x120u);
		eax = vcParticleSystemEmitParticle(handle, position_3, velocity, size);
		return eax;
	}
	vcObjectCacheHandle = ecx;
	eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	position_2 = position;
	MEMF(position_2 + 4u) = (float)x87_round(x87_round(FLOAT_AT(edx + 0xF0u) + FLOAT_AT(edx + 0x28u)) + 0.01f);
	size = MEM32(eax + 0x108u);
	velocity = particle_velocity;
	position_3 = position_2;
	handle = MEM32(edx + 0x120u);
	eax = vcParticleSystemEmitParticle(handle, position_3, velocity, size);
	return eax;
}

/* Gives a water the particle system of its splashes (vcWater.secondary_scene_object): shown in the
   scene, emitting nothing by itself, 30 particles at most; 0 takes it away. */
void ObjectSetSecondarySceneObject(uint32_t handle, uint32_t object_handle, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t clear = 0, count = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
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
	handle = MEM32(esi + 0x124u);
	x86_call(vcObjectRelease_entry, 0x0012277Cu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	eax = saved_object_handle;
	if (eax == 0u)
	{
		handle = handle_2;
		MEM32(esi + 0x124u) = 0u;
		x86_call(vcObjectMarkChanged_entry, 0x0012283Bu, 1, handle);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	handle = eax;
	x86_call(vcObjectAddRef_entry, 0x00122791u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	clear = 0x14u;
	set = 0u;
	handle = eax;
	MEM32(esi + 0x124u) = eax;
	x86_call(vcSceneObjectChangeFlags_entry, 0x001227A1u, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	eax = MEM32(esi + 0x124u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	MEM32(eax + 0x104u) = 0u;
	MEM32(eax + 0x100u) = 0u;
	count = 0x1Eu;
	handle = MEM32(esi + 0x124u);
	vcParticleSystemSetCount(edx, handle, count);
	handle = MEM32(esi + 0x124u);
	vcParticleSystemStartEmitting(handle, &ignored_3, p_ebx, p_ebp);
	handle = handle_2;
	x86_call(vcObjectMarkChanged_entry, 0x00122825u, 1, handle);
	ignored = g_eax;
	ignored_3 = g_edx;
}

/* Makes a splash on a water: puts the point's height at the water's highest wave plus the particle's
   size and emits one particle of its splash system there (vcParticleSystemEmitParticle). */
uint32_t WaterEmitSplash(uint32_t handle, uint32_t position, uint32_t particle_velocity)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, position_2 = 0, position_3 = 0, size = 0, velocity = 0;

	handle_2 = handle;
	esi = vcObjectCacheHandle;
	if (handle_2 != esi)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edx = 0u;
		}
		else
		{
			esi = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			edx = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edx = eax;
	}
	ecx = MEM32(edx + 0x124u);
	if (ecx == 0u)
		return eax;
	if (ecx == esi)
	{
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x10Cu) + FLOAT_AT(eax + 0x108u)) + FLOAT_AT(edx + 0xF0u)) + FLOAT_AT(edx + 0x28u));
		size = MEM32(eax + 0x108u);
		velocity = particle_velocity;
		position_3 = position_2;
		handle = MEM32(edx + 0x124u);
		eax = vcParticleSystemEmitParticle(handle, position_3, velocity, size);
		return eax;
	}
	if ((ecx & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x10Cu) + FLOAT_AT(eax + 0x108u)) + FLOAT_AT(edx + 0xF0u)) + FLOAT_AT(edx + 0x28u));
		size = MEM32(eax + 0x108u);
		velocity = particle_velocity;
		position_3 = position_2;
		handle = MEM32(edx + 0x124u);
		eax = vcParticleSystemEmitParticle(handle, position_3, velocity, size);
		return eax;
	}
	vcObjectCacheHandle = ecx;
	eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	position_2 = position;
	MEMF(position_2 + 4u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x10Cu) + FLOAT_AT(eax + 0x108u)) + FLOAT_AT(edx + 0xF0u)) + FLOAT_AT(edx + 0x28u));
	size = MEM32(eax + 0x108u);
	velocity = particle_velocity;
	position_3 = position_2;
	handle = MEM32(edx + 0x124u);
	eax = vcParticleSystemEmitParticle(handle, position_3, velocity, size);
	return eax;
}

/* The load callback of vcWater (version 2 or later, else 0): reads the object it refers to (+0xBC), the
   five words that size its surface (+0xE0 to +0xF0) and from version 3 one more (+0xF4, 0xAA before),
   and from version 4 a second object with a value (+0x11C); then gives them to the water
   (WaterSetMaterial and WaterSetSecondMaterial, WaterInit) and marks it as read from its file. Hands
   back 1. */
uint32_t vcWater_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t water)
{
	uint32_t arg6 = 0, columns = 0, depth = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, file_2 = 0, file_3 = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, rows = 0, second_material_on = 0, to = 0, vc_water = 0, version_2 = 0, width = 0;
	uint32_t saved_eax_3 = 0, saved_eax_4 = 0, saved_eax = 0, saved_eax_2 = 0, saved_eax_5 = 0, stack_1FFFF4 = 0, saved_version = 0, saved_handle = 0;

	saved_handle = handle;
	saved_version = version;
	stack_1FFFF4 = water;
	version_2 = version;
	if (version_2 <= 1u)
	{
		eax = 0u;
		return eax;
	}
	file_2 = file;
	file_3 = file_2;
	eax = x86_call(vcObjectLoad_entry, 0x00122951u, 1, file_3);
	vc_water = stack_1FFFF4;
	ebp = eax;
	eax = vc_water + 0xE0u;
	to = eax;
	file_3 = file_2;
	saved_eax = eax;
	x86_call(vcFileReadU32_entry, 0x00122968u, 2, file_3, to);
	ignored = g_edx;
	eax = vc_water + 0xE4u;
	to = eax;
	file_3 = file_2;
	saved_eax_2 = eax;
	x86_call(vcFileReadU32_entry, 0x00122979u, 2, file_3, to);
	ignored = g_edx;
	eax = vc_water + 0xE8u;
	to = eax;
	file_3 = file_2;
	saved_eax_3 = eax;
	x86_call(vcFileReadU32_entry, 0x0012298Au, 2, file_3, to);
	ignored = g_edx;
	eax = vc_water + 0xECu;
	to = eax;
	file_3 = file_2;
	saved_eax_4 = eax;
	x86_call(vcFileReadU32_entry, 0x0012299Bu, 2, file_3, to);
	ignored = g_edx;
	eax = vc_water + 0xF0u;
	to = eax;
	file_3 = file_2;
	saved_eax_5 = eax;
	x86_call(vcFileReadU32_entry, 0x001229ACu, 2, file_3, to);
	ignored = g_edx;
	eax = vc_water + 0xF4u;
	stack_1FFFF4 = eax;
	if (version_2 < 3u)
		MEM32(eax) = 0xAAu;
	else
	{
		to = eax;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x001229C5u, 2, file_3, to);
		ignored = g_edx;
	}
	if (version_2 < 4u)
	{
		eax = 0u;
		ebx = 0u;
	}
	else
	{
		file_3 = file_2;
		eax = x86_call(vcObjectLoad_entry, 0x001229DBu, 1, file_3);
		ebx = eax;
		to = vc_water + 0x11Cu;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x001229EAu, 2, file_3, to);
		ignored = g_edx;
		eax = 0u;
	}
	ecx = saved_version;
	if (ecx != 5u)
	{
		vcWater_primary_scene_object(vc_water) = eax;
		vcWater_secondary_scene_object(vc_water) = eax;
		if (ecx >= 6u)
		{
			vcWater_primary_scene_object(vc_water) = eax;
			vcWater_secondary_scene_object(vc_water) = eax;
		}
	}
	else
	{
		file_3 = file_2;
		eax = x86_call(vcObjectLoad_entry, 0x00122A04u, 1, file_3);
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x00122A0Au, 1, handle);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		file_3 = file_2;
		eax = x86_call(vcObjectLoad_entry, 0x00122A10u, 1, file_3);
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x00122A16u, 1, handle);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
	}
	edi = saved_handle;
	object_handle = ebp;
	handle = edi;
	WaterSetMaterial(handle, object_handle);
	second_material_on = vcWater_second_material_on(vc_water);
	object_handle = ebx;
	handle = edi;
	WaterSetSecondMaterial(handle, object_handle, second_material_on);
	handle = ebp;
	x86_call(vcObjectRelease_entry, 0x00122A57u, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	handle = ebx;
	x86_call(vcObjectRelease_entry, 0x00122A5Du, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	arg6 = MEM32(stack_1FFFF4);
	height = MEM32(saved_eax_5);
	rows = MEM32(saved_eax_2);
	columns = MEM32(saved_eax);
	depth = MEM32(saved_eax_4);
	width = MEM32(saved_eax_3);
	handle = edi;
	WaterInit(handle, width, depth, columns, rows, height, arg6);
	handle = edi;
	x86_call(vcObjectClearChanged_entry, 0x00122A93u, 1, handle);
	eax = 1u;
	return eax;
}

/* The copy callback of vcWater: shares the other's object (WaterSetMaterial), sets its surface up from
   the other's six words (WaterInit), takes its object at +0x120 as its primary scene object and copies
   the scene object. Hands back the new record. */
uint32_t vcWater_Copy(uint32_t ebp, uint32_t handle, uint32_t source)
{
	uint32_t columns = 0, depth = 0, eax = 0, ebx = 0, ecx = 0, handle_2 = 0, material = 0, primary_scene_object = 0, rows = 0, vc_particle_system_handle = 0, vc_water = 0, vc_water_2 = 0, vertex_alpha = 0, wave_height = 0, width = 0;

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
	vc_water = source;
	MEM32(ebx + 0xBCu) = 0u;
	material = vcWater_material(vc_water);
	handle = handle_2;
	WaterSetMaterial(handle, material);
	vertex_alpha = vcWater_vertex_alpha(vc_water);
	wave_height = vcWater_wave_height_BITS(vc_water);
	rows = vcWater_rows(vc_water);
	columns = vcWater_columns(vc_water);
	depth = vcWater_depth_BITS(vc_water);
	width = vcWater_width_BITS(vc_water);
	handle = handle_2;
	WaterInit(handle, width, depth, columns, rows, wave_height, vertex_alpha);
	primary_scene_object = vcWater_primary_scene_object(vc_water);
	if (primary_scene_object == 0u)
	{
		vc_water_2 = vc_water;
		handle = handle_2;
		MEM32(ebx + 0x120u) = 0u;
		x86_call(vcSceneObjectCopy_entry, 0x00122B84u, 2, handle, vc_water_2);
		eax = ebx;
		return eax;
	}
	vc_particle_system_handle = primary_scene_object;
	handle = handle_2;
	WaterSetRippleParticles(handle, vc_particle_system_handle, &ebx, &ebp);
	vc_water_2 = vc_water;
	handle = handle_2;
	x86_call(vcSceneObjectCopy_entry, 0x00122B6Au, 2, handle, vc_water_2);
	eax = ebx;
	return eax;
}

/* Registers the vcWater class (class 0x13) with its callbacks and the scene functions of its type (a box
   test, a sphere trace). */
uint32_t vcWater_Register(void)
{
	uint32_t capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, functions = 0, type = 0;

	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp + 0x28u, 0u, 0x17u);
	eax = MEM32(VcWaterText_VA);
	ecx = MEM32(VcWaterText_VA + 0x4u);
	edx = g_esp + 0x28u;
	capacity = 0x40u;
	desc = edx;
	MEM32(g_esp + 0x58u) = 4u;
	MEM32(g_esp + 0x64u) = 0x121FC0u;
	MEM32(g_esp + 0x7Cu) = 0x121FE0u;
	MEM32(g_esp + 0x5Cu) = 0x121EA0u;
	MEM32(g_esp + 0x74u) = 0x122AB0u;
	MEM32(g_esp + 0x60u) = 0x121EE0u;
	MEM32(g_esp + 0x68u) = 0x122930u;
	MEM32(g_esp + 0x6Cu) = 0x121F40u;
	MEM32(g_esp + 0x28u) = 0x13u;
	MEM32(g_esp + 0x2Cu) = eax;
	MEM32(g_esp + 0x30u) = ecx;
	MEM32(g_esp + 0x4Cu) = 0x746177u;
	MEM32(g_esp + 0x50u) = 6u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00122C21u, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp, 0u, 0xAu);
	MEM32(g_esp + 0x10u) = 0u;
	functions = g_esp;
	type = 0x13u;
	MEM32(g_esp + 0x20u) = 0x127D80u;
	MEM32(g_esp + 8u) = 0x122040u;
	MEM32(g_esp + 0xCu) = 0x122290u;
	MEM32(g_esp + 0x1Cu) = 0x122220u;
	x86_call(vcSceneObjectRegisterType_entry, 0x00122C5Eu, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* Hands back the number, from 1, of a vertex's slope shape (its four neighbours' heights) in
   GridSlopeKeys, adding it when new. */
void WaterSlopeKeyFindOrAdd(uint32_t grid, uint32_t positions, uint32_t left_column, uint32_t left_row, uint32_t right_column, uint32_t right_row, uint32_t below_column, uint32_t below_row, uint32_t above_column, uint32_t above_row, uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, positions_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	double f0 = 0, f1 = 0;

	eax = vcWater_columns(grid) + 1u;
	positions_2 = positions;
	f0 = FLOAT_AT(positions_2 + (eax * left_row + left_column) * 3u * 4u + 4u);
	stack_C = float_to_bits((float)FLOAT_AT(positions_2 + (eax * right_row + right_column) * 3u * 4u + 4u));
	stack_8 = float_to_bits((float)FLOAT_AT(positions_2 + (eax * below_row + below_column) * 3u * 4u + 4u));
	f1 = FLOAT_AT(positions_2 + (eax * above_row + above_column) * 3u * 4u + 4u);
	edx = GridSlopeKeyCount;
	ecx = 0u;
	stack = float_to_bits((float)f1);
	if ((int32_t)edx > 0)
	{
		esi = GridSlopeKey_right_height_VA(GridSlopeKeys_VA);
		do
		{
			if (f0 == FLOAT_AT(esi - 4u) && x87_float(stack_C) == FLOAT_AT(esi) && x87_float(stack_8) == FLOAT_AT(esi + 4u) && x87_float(stack) == FLOAT_AT(esi + 8u))
			{
				eax = ecx + 1u;
				*p_eax = eax;
				return;
			}
			ecx++;
			esi += 0x10u;
		} while ((int32_t)ecx < (int32_t)edx);
	}
	eax = edx << 4;
	MEMF(eax + GridSlopeKeys_VA) = (float)f0;
	MEM32(eax + GridSlopeKey_right_height_VA(GridSlopeKeys_VA)) = stack_C;
	MEM32(eax + GridSlopeKey_below_height_VA(GridSlopeKeys_VA)) = stack_8;
	edx++;
	MEM32(eax + GridSlopeKey_above_height_VA(GridSlopeKeys_VA)) = stack;
	GridSlopeKeyCount = edx;
	eax = edx;
	*p_eax = eax;
}

/* Lays out the water's grid of vertices flat over its width and depth with their texture coordinates,
   and gives every other inner vertex a height of 1 or -1 in turn: the ones the wave moves. */
void WaterBuildGridVertices(uint32_t eax, uint32_t esi, uint32_t positions)
{
	uint32_t zero = 0;
	uint32_t columns = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, rows = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, t1 = 0, t2 = 0;

	f0 = (double)(int32_t)vcWater_columns(esi);
	edi = eax;
	eax_2 = vcWater_columns(esi);
	if ((int32_t)eax_2 < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round((double)vcWater_width(esi) / f0);
	f1 = (double)(int32_t)vcWater_rows(esi);
	if (vcWater_rows(esi) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	f1 = x87_round((double)vcWater_depth(esi) / f1);
	ebx = 0u;
	f2 = -x87_round((double)vcWater_width(esi) * 0.5);
	f3 = -x87_round((double)vcWater_depth(esi) * 0.5);
	do
	{
		ecx = 0u;
		f4 = f2;
		stack = ebx;
		f5 = (double)(int32_t)stack;
		if ((int32_t)ebx < 0)
			f5 = x87_round(f5 + 4.2949673e+09f);
		f5 = x87_round(f5 * 0.5);
		do
		{
			eax_2 = (eax_2 + 1u) * ebx + ecx;
			edx = positions + eax_2 * 3u * 4u;
			stack = ecx;
			MEM32(edx + 4u) = 0u;
			MEMF(edx) = (float)f4;
			MEMF(edx + 8u) = (float)f3;
			f6 = (double)(int32_t)stack;
			if ((int32_t)ecx < 0)
				f6 = x87_round(f6 + 4.2949673e+09f);
			MEMF(edi + eax_2 * 8u) = (float)x87_round(f6 * 0.5);
			MEMF(edi + eax_2 * 8u + 4u) = (float)f5;
			eax_2 = vcWater_columns(esi);
			t1 = f5;
			t2 = x87_round(f4 + f0);
			f5 = t1;
			f4 = t2;
			ecx++;
		} while (ecx <= eax_2);
		rows = vcWater_rows(esi);
		f3 = x87_round(f3 + f1);
		ebx++;
	} while (ebx <= rows);
	ebp = 1u;
	stack = 0u;
	if (rows <= 1u)
		return;
	do
	{
		columns = vcWater_columns(esi);
		ebx = stack;
		edx = 1u;
		eax_2 = (columns + 1u) * ebp;
		if (columns > 1u)
		{
			edi = positions + eax_2 * 3u * 4u + 0x10u;
			do
			{
				if (((edx + ebp) & 1u) != 0u)
				{
					if (ebx == 0u)
						MEM32(edi) = 0xBF800000u;
					else
						MEM32(edi) = 0x3F800000u;
					zero = ebx == 0u;
					ebx = zero;
				}
				edi += 0xCu;
				edx++;
			} while (edx < (uint32_t)vcWater_columns(esi));
		}
		zero = stack == 0u;
		ebp++;
		stack = zero;
	} while (ebp < (uint32_t)vcWater_rows(esi));
}

/* Releases the water's vertex_buffer (vcWater_Destroy). */
void WaterReleaseVertexBuffer(uint32_t edx, uint32_t water)
{
	uint32_t ignored = 0, vertex_buffer = 0;

	vertex_buffer = vcWater_vertex_buffer(water);
	D3DResourceReleaseIfSet(vertex_buffer, &ignored, &edx);
}

/* Works out this frame's normal of each slope shape of the water's grid from its neighbours' heights
   times the wave's amplitude (GridSlopeNormals, after the flat one). */
void WaterComputeSlopeNormals(uint32_t arg0, uint32_t amplitude, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t edi = *p_edi;
	uint32_t eax = 0, edi_2 = 0, esi = 0, vector = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = amplitude;
	eax = GridSlopeKeyCount;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = 0u;
	Vector4_x_BITS(GridSlopeNormals(0)) = 0u;
	Vector4_y_BITS(GridSlopeNormals(0)) = 0x3F800000u;
	Vector4_z_BITS(GridSlopeNormals(0)) = 0u;
	Vector4_w_BITS(GridSlopeNormals(0)) = 0u;
	if ((int32_t)eax <= 0)
	{
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_edi = edi_2;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_esi;
	esi = 0u;
	do
	{
		eax = esi + GridSlopeNormals(1);
		f0 = x87_round(FLOAT_AT(g_esp + 0x10u) * FLOAT_AT(esi + GridSlopeKeys_VA));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		f1 = FLOAT_AT(g_esp + 0x14u);
		MEM32(esi + Vector4_y_VA(GridSlopeNormals(1))) = 0x41C00000u;
		f1 = x87_round(f1 * FLOAT_AT(esi + GridSlopeKey_right_height_VA(GridSlopeKeys_VA)));
		MEM32(esi + Vector4_w_VA(GridSlopeNormals(1))) = 0u;
		MEMF(eax) = (float)x87_round(f0 - f1);
		MEMF(esi + Vector4_z_VA(GridSlopeNormals(1))) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x14u) * FLOAT_AT(esi + GridSlopeKey_below_height_VA(GridSlopeKeys_VA))) - x87_round(FLOAT_AT(g_esp + 0x14u) * FLOAT_AT(esi + GridSlopeKey_above_height_VA(GridSlopeKeys_VA))));
		vector = MEM32(g_esp);
		Vector3Normalize(vector);
		g_esp = g_esp + 4u;
		edi_2++;
		esi += 0x10u;
	} while ((int32_t)edi_2 < GridSlopeKeyCount);
	*p_esi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_edi = edi_2;
}

/* Builds the water's vertex_buffer, a strip for each row of the grid (WaterBuildGridVertices), each
   vertex told which slope shape it has (WaterSlopeKeyFindOrAdd) so that the draw can give it its normal. */
void WaterBuildMesh(uint32_t water)
{
	uint32_t above_column = 0, above_row = 0, below_column = 0, below_row = 0, color_a = 0, color_b = 0, columns = 0, columns_2 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, left_column = 0, left_row = 0, lock_flags = 0, positions = 0, positions_2 = 0, ptr = 0, right_column = 0, right_row = 0, size = 0, size_2 = 0, stride = 0, vc_water = 0, vc_water_2 = 0, vc_water_3 = 0, vc_water_4 = 0, vertex_buffer = 0, vertex_count = 0;
	uint32_t saved_water = 0;
	double f0 = 0;

	g_esp = g_esp - 0x68u;
	saved_water = water;
	eax = ColorGetPackedVertexColor();
	color_b = eax;
	color_a = 0xFFFFFFu;
	ColorAveragePacked(color_a, color_b, &ignored, &ignored_2, &edx);
	vc_water_3 = saved_water;
	esi = (vcWater_rows(vc_water_3) + 1u) * (vcWater_columns(vc_water_3) + 1u);
	size = 0xCu;
	count = esi;
	g_edx = edx;
	x86_call(crt_calloc, 0x00142287u, 2, count, size);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edi = eax;
	size = 8u;
	count = esi;
	MEM32(g_esp) = edi;
	g_edx = edx;
	x86_call(crt_calloc, 0x00142295u, 2, count, size);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ebx = eax;
	positions_2 = edi;
	vc_water_4 = vc_water_3;
	MEM32(g_esp + 0x14u) = ebx;
	WaterBuildGridVertices(eax, vc_water_4, positions_2);
	esi = ((vcWater_columns(vc_water_3) + 1u) * (vcWater_rows(vc_water_3) + 1u)) << 1;
	edx = esi * 4u;
	size_2 = edx;
	MEM32(g_esp + 0x18u) = esi;
	g_edx = edx;
	x86_call(crt_malloc, 0x001422C7u, 1, size_2);
	eax = g_eax;
	edx = g_edx;
	vc_water_2 = eax;
	MEM32(g_esp + 4u) = vc_water_2;
	Vector4_x_BITS(GridSlopeNormals(0)) = 0u;
	Vector4_y_BITS(GridSlopeNormals(0)) = 0x3F800000u;
	Vector4_z_BITS(GridSlopeNormals(0)) = 0u;
	if (esi != 0u)
		x86_rep_stos32(vc_water_2, 0u, esi);
	esi = 1u;
	if ((uint32_t)vcWater_rows(vc_water_3) > 1u)
	{
		do
		{
			columns_2 = vcWater_columns(vc_water_3);
			edi = 1u;
			eax = (columns_2 + 1u) * esi;
			if (columns_2 > 1u)
			{
				ebx = vc_water_2 + eax * 4u + 4u;
				MEM32(g_esp + 8u) = MEM32(g_esp) + eax * 3u * 4u + 0x10u;
				do
				{
					if (FLOAT_AT(MEM32(g_esp + 8u)) == 0.0f)
					{
						above_row = esi + 1u;
						above_column = edi;
						below_row = esi - 1u;
						below_column = edi;
						eax = edi - 1u;
						right_row = esi;
						right_column = eax + 2u;
						left_row = esi;
						left_column = eax;
						positions = MEM32(g_esp);
						vc_water = vc_water_3;
						WaterSlopeKeyFindOrAdd(vc_water, positions, left_column, left_row, right_column, right_row, below_column, below_row, above_column, above_row, &eax, &edi);
						MEM32(ebx) = eax;
					}
					columns = vcWater_columns(vc_water_3);
					ebx += 4u;
					MEM32(g_esp + 8u) = MEM32(g_esp + 8u) + 0xCu;
					edi++;
				} while (edi < columns);
				ebx = MEM32(g_esp + 0x14u);
				vc_water_2 = MEM32(g_esp + 4u);
			}
			esi++;
		} while (esi < (uint32_t)vcWater_rows(vc_water_3));
	}
	stride = 0x20u;
	vertex_count = MEM32(g_esp + 0x18u);
	VertexBufferCreate(vertex_count, stride, &eax, &ignored_2, &vc_water_2);
	lock_flags = 0u;
	vertex_buffer = eax;
	vcWater_vertex_buffer(vc_water_3) = eax;
	g_edx = vc_water_2;
	x86_call(D3DVertexBuffer_Lock2, 0x001423CBu, 2, vertex_buffer, lock_flags);
	eax = g_eax;
	ignored_2 = g_ecx;
	vc_water_2 = g_edx;
	MEM32(g_esp + 8u) = eax;
	esi = 0u;
	if ((uint32_t)vcWater_rows(vc_water_3) != 0u)
	{
		ecx = vcWater_columns(vc_water_3);
		MEM32(g_esp + 0x20u) = 0x40u;
		MEM32(g_esp + 0x1Cu) = g_esp + 0x28u;
		do
		{
			edx = ecx + 1u;
			eax = edx * esi;
			ecx = esi + 1u;
			MEM32(g_esp + 0x24u) = ecx;
			ecx = ecx * edx;
			MEM32(g_esp + 0x10u) = MEM32(g_esp + 4u) + ecx * 4u;
			ebp = ebx + ecx * 8u;
			MEM32(g_esp + 0xCu) = MEM32(g_esp + 4u) + eax * 4u;
			ebx += eax * 8u;
			edx = ecx * 3u;
			ecx = MEM32(g_esp);
			MEM32(g_esp + 0x18u) = 0u;
			edx = ecx + edx * 4u + 8u;
			eax = ecx + eax * 3u * 4u + 8u;
			do
			{
				MEM32(g_esp + 0x28u) = MEM32(eax - 8u);
				MEM32(g_esp + 0x2Cu) = MEM32(eax - 4u);
				MEM32(g_esp + 0x30u) = MEM32(eax);
				f0 = (double)(int32_t)MEM32(MEM32(g_esp + 0xCu));
				MEM32(g_esp + 0x38u) = 0u;
				MEM32(g_esp + 0x3Cu) = 0u;
				MEMF(g_esp + 0x34u) = (float)f0;
				MEM32(g_esp + 0x40u) = MEM32(ebx);
				MEM32(g_esp + 0x44u) = MEM32(ebx + 4u);
				MEM32(g_esp + 0x48u) = MEM32(edx - 8u);
				MEM32(g_esp + 0x4Cu) = MEM32(edx - 4u);
				MEM32(g_esp + 0x50u) = MEM32(edx);
				f0 = (double)(int32_t)MEM32(MEM32(g_esp + 0x10u));
				MEM32(g_esp + 0x58u) = 0u;
				MEM32(g_esp + 0x5Cu) = 0u;
				MEMF(g_esp + 0x54u) = (float)f0;
				MEM32(g_esp + 0x60u) = MEM32(ebp);
				MEM32(g_esp + 0x64u) = MEM32(ebp + 4u);
				x86_rep_movs32(MEM32(g_esp + 8u), MEM32(g_esp + 0x1Cu), MEM32(g_esp + 0x20u) >> 2);
				esi = MEM32(g_esp + 8u) + 0x40u;
				MEM32(g_esp + 0xCu) = MEM32(g_esp + 0xCu) + 4u;
				edi = MEM32(g_esp + 0x10u);
				ecx = MEM32(saved_water + 0xE0u);
				MEM32(g_esp + 8u) = esi;
				esi = MEM32(g_esp + 0x18u) + 1u;
				eax += 0xCu;
				edx += 0xCu;
				ebx += 8u;
				ebp += 8u;
				MEM32(g_esp + 0x18u) = esi;
				MEM32(g_esp + 0x10u) = edi + 4u;
			} while (esi <= ecx);
			vc_water_2 = saved_water;
			esi = MEM32(g_esp + 0x24u);
			ebx = MEM32(g_esp + 0x14u);
		} while (esi < (uint32_t)vcWater_rows(vc_water_2));
	}
	ptr = MEM32(g_esp);
	g_edx = vc_water_2;
	x86_call(crt_free, 0x00142535u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	vc_water_2 = g_edx;
	ptr = ebx;
	g_edx = vc_water_2;
	x86_call(crt_free, 0x0014253Bu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	vc_water_2 = g_edx;
	ptr = MEM32(g_esp + 4u);
	g_edx = vc_water_2;
	x86_call(crt_free, 0x00142545u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	vc_water_2 = g_edx;
	g_esp = g_esp + 0x68u;
}

/* Draws a water: loads this frame's wave (a sine of the time with a 4 second period, wave_height high)
   and its slope normals (WaterComputeSlopeNormals) into the vertex shader, binds its material and the
   second_material over it when on, and draws a strip per row. */
uint32_t WaterDraw(uint32_t camera, uint32_t item)
{
	uint32_t a = 0, amplitude = 0, arg0 = 0, arg1 = 0, arg2 = 0, b = 0, buffer = 0, camera_2 = 0, camera_3 = 0, color_a = 0, color_b = 0, count = 0, cull_mode = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, out = 0, slot = 0, stage = 0, stride = 0, texture = 0;
	uint32_t stack_9C = 0, saved_item = 0, saved_camera = 0;
	uint32_t t2 = 0, t3 = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x98u;
	saved_camera = camera;
	saved_item = item;
	item_2 = item;
	eax = MEM32(item_2 + 0x40u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	f0 = (double)(int32_t)vcGameTime;
	if ((int32_t)vcGameTime < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	stack_9C = float_to_bits((float)x87_round(f0 * 0.001f));
	eax = ColorGetPackedVertexColor();
	color_b = eax;
	color_a = 0xFFFFFFu;
	ColorAveragePacked(color_a, color_b, &eax, &ignored, &ignored_2);
	f0 = (double)(int32_t)MEM32(edi + 0xE0u);
	esi = (MEM32(edi + 0xF4u) << 24) | eax;
	if ((int32_t)MEM32(edi + 0xE0u) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(FLOAT_AT(edi + 0xE8u) / f0);
	ecx = MEM32(edi + 0xE4u);
	MEMF(g_esp + 0x14u) = (float)x87_round(f0 + f0);
	f0 = (double)(int32_t)MEM32(edi + 0xE4u);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(FLOAT_AT(edi + 0xECu) / f0);
	MEMF(g_esp + 0x10u) = (float)x87_round(f0 + f0);
	stack_9C = float_to_bits((float)x87_round(x87_sin(x87_round(x87_float(stack_9C) * 1.5707964f)) * FLOAT_AT(edi + 0xF0u)));
	amplitude = stack_9C;
	arg0 = edi;
	WaterComputeSlopeNormals(arg0, amplitude, &esi, &edi);
	slot = 2u;
	VertexShaderSelectSlot(ignored_2, slot);
	camera_3 = saved_camera;
	b = camera_3 + 0x210u;
	a = item_2;
	out = g_esp + 0x18u;
	Matrix4x4MultiplyTransposed(out, a, b);
	edx = g_esp + 0x18u;
	ecx = 0x60u;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x0014267Cu, 0);
	b = camera_3 + 0x150u;
	a = item_2;
	out = g_esp + 0x58u;
	Matrix4x4MultiplyTransposed(out, a, b);
	edx = g_esp + 0x58u;
	ecx = 0x6Cu;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x0014269Fu, 0);
	MEM32(g_esp + 4u) = stack_9C;
	edx = g_esp;
	ecx = 0x64u;
	MEM32(g_esp) = 0x3F800000u;
	MEM32(g_esp + 8u) = 0x3F800000u;
	MEM32(g_esp + 0xCu) = 0u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001426CDu, 0);
	edx = (esi >> 16) & 0xFFu;
	stack_9C = edx;
	f0 = (double)(int32_t)stack_9C;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	eax = (esi >> 8) & 0xFFu;
	MEMF(g_esp) = (float)x87_round(f0 * 0.003921569f);
	stack_9C = eax;
	f0 = (double)(int32_t)stack_9C;
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	ecx = esi & 0xFFu;
	stack_9C = ecx;
	MEMF(g_esp + 4u) = (float)x87_round(f0 * 0.003921569f);
	f0 = (double)(int32_t)stack_9C;
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	esi = esi >> 24;
	stack_9C = esi;
	MEMF(g_esp + 8u) = (float)x87_round(f0 * 0.003921569f);
	f0 = (double)(int32_t)stack_9C;
	if ((int32_t)esi < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	edx = g_esp;
	ecx = 0x65u;
	MEMF(g_esp + 0xCu) = (float)x87_round(f0 * 0.003921569f);
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x0014276Bu, 0);
	edx = g_esp;
	ecx = 0x71u;
	MEM32(g_esp) = 0x41800000u;
	MEM32(g_esp + 4u) = 0x3DCCCCCDu;
	MEM32(g_esp + 8u) = 0x3F800000u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00142799u, 0);
	t1 = (double)Camera_position(camera_3)[2];
	f1 = (double)Camera_position(camera_3)[0];
	MEM32(g_esp + 4u) = Camera_position_BITS(camera_3)[1];
	f1 = x87_round(f1 / FLOAT_AT(g_esp + 0x14u));
	edx = g_esp;
	ecx = 0x72u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEMF(g_esp) = (float)-f1;
	MEMF(g_esp + 8u) = (float)-x87_round(t1 / FLOAT_AT(g_esp + 0x10u));
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001427D1u, 0);
	edx = g_esp;
	ecx = 0x73u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0xBF800000u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001427FFu, 0);
	ebp = 1u;
	ecx = 0x74u;
	edx = GridSlopeNormals_VA;
	eax = GridSlopeKeyCount + 1u;
	if (eax != 1u)
	{
		if (eax != 4u)
		{
			arg0 = eax << 2;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00142834u, 1, arg0);
		}
		else
		{
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetVertexShaderConstant4, 0x00142829u, 0);
		}
	}
	else
	{
		g_ecx = ecx;
		g_edx = edx;
		ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x0014281Du, 0);
	}
	eax = MEM32(edi + 0xF8u);
	if (eax == 0u || MEM32(edi + 0x11Cu) == 0u)
	{
		camera_2 = camera_3;
		material = edi + 0xBCu;
		RenderMaterialBind(material, camera_2, &ignored_3, &ignored, &camera_3, &ebp, &esi, &edi);
	}
	else
	{
		vcObjectCacheResolve(&eax, &ignored_2);
		eax = MEM32(eax + 0x50u);
		vcObjectCacheResolve(&eax, &ignored_2);
		camera_2 = camera_3;
		material = edi + 0xBCu;
		esi = eax;
		RenderMaterialBind(material, camera_2, &ignored_3, &ignored, &camera_3, &ebp, &esi, &edi);
		stage = ebp;
		texture = esi;
		TextureStageBind(ignored_2, texture, stage);
		esi = 0x800u;
		if (vcRenderTextureStageStates(14) != ebp)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(14) = ebp;
			D3D__DirtyFlags = eax;
			D3D__TextureState(14) = ebp;
		}
		edx = 2u;
		if (vcRenderTextureStageStates(15) != 2u)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(15) = edx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(15) = edx;
		}
		ecx = 4u;
		if (vcRenderTextureStageStates(12) != 4u)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(12) = ecx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(12) = ecx;
		}
		if (vcRenderTextureStageStates(18) != ebp)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(18) = ebp;
			D3D__DirtyFlags = eax;
			D3D__TextureState(18) = ebp;
		}
		if (vcRenderTextureStageStates(19) != edx)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(19) = edx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(19) = edx;
		}
		if (vcRenderTextureStageStates(16) != ecx)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(16) = ecx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(16) = ecx;
		}
		if (vcRenderTextureStageStates(46) != ebp)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(46) = ebp;
			D3D__DirtyFlags = eax;
			D3D__TextureState(46) = ebp;
		}
		if (vcRenderTextureStageStates(47) != edx)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(47) = edx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(47) = edx;
		}
		t2 = MEM32(edi + 0x11Cu);
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			eax = 7u;
			if (vcRenderTextureStageStates(44) != eax)
			{
				ebx = D3D__DirtyFlags | esi;
				vcRenderTextureStageStates(44) = eax;
				D3D__DirtyFlags = ebx;
				D3D__TextureState(44) = eax;
			}
		}
		else
		{
			t3 = eax;
			eax = t3 - 1u;
			if (t3 == 1u)
			{
				if (vcRenderTextureStageStates(44) != ecx)
				{
					eax = D3D__DirtyFlags | esi;
					vcRenderTextureStageStates(44) = ecx;
					D3D__DirtyFlags = eax;
					D3D__TextureState(44) = ecx;
				}
			}
			else if (eax == 1u)
			{
				eax = 5u;
				if (vcRenderTextureStageStates(44) != eax)
				{
					ebx = D3D__DirtyFlags | esi;
					vcRenderTextureStageStates(44) = eax;
					D3D__DirtyFlags = ebx;
					D3D__TextureState(44) = eax;
				}
			}
		}
		if (vcRenderTextureStageStates(50) != ebp)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(50) = ebp;
			D3D__DirtyFlags = eax;
			D3D__TextureState(50) = ebp;
		}
		if (vcRenderTextureStageStates(51) != edx)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(51) = edx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(51) = edx;
		}
		if (vcRenderTextureStageStates(48) != ecx)
		{
			eax = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(48) = ecx;
			D3D__DirtyFlags = eax;
			D3D__TextureState(48) = ecx;
		}
		if (vcRenderStates(59) != ebp)
		{
			edx = ebp;
			ecx = 0x40304u;
			vcRenderStates(59) = ebp;
			g_ecx = ecx;
			g_edx = edx;
			ignored_3 = x86_call(D3DDevice_SetRenderState_Simple, 0x00142A5Fu, 0);
		}
		edx = 0x302u;
		if (vcRenderStates(62) != 0x302u)
		{
			ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = ecx;
			g_edx = edx;
			ignored_3 = x86_call(D3DDevice_SetRenderState_Simple, 0x00142A7Du, 0);
		}
		edx = 0x303u;
		if (vcRenderStates(63) != 0x303u)
		{
			ecx = 0x40348u;
			vcRenderStates(63) = edx;
			g_ecx = ecx;
			g_edx = edx;
			ignored_3 = x86_call(D3DDevice_SetRenderState_Simple, 0x00142A9Bu, 0);
		}
	}
	esi = 0u;
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	matrix = saved_item;
	TransformSetOrDefault(matrix);
	stride = 0x20u;
	buffer = MEM32(edi + 0x128u);
	VertexStreamSourceSetCached(buffer, stride);
	if (vcRenderStates(147) != 0u)
	{
		cull_mode = esi;
		vcRenderStates(147) = esi;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00142AEAu, 1, cull_mode);
	}
	if (vcRenderStates(93) != esi)
	{
		eax = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = esi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(93) = esi;
	}
	ebx = 0u;
	esi = 0u;
	ebp = MEM32(edi + 0xE0u) * 2u + 2u;
	if (MEM32(edi + 0xE4u) != 0u)
	{
		do
		{
			arg2 = ebp;
			arg1 = esi;
			arg0 = 6u;
			x86_call(D3DDevice_DrawVertices, 0x00142B2Eu, 3, arg0, arg1, arg2);
			ignored_3 = g_eax;
			ignored = g_ecx;
			esi = esi + MEM32(edi + 0xE0u) * 2u + 2u;
			ebx++;
		} while (ebx < MEM32(edi + 0xE4u));
	}
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		cull_mode = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00142B61u, 1, cull_mode);
	}
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		ecx = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = ecx;
		D3D__RenderState(93) = eax;
	}
	g_esp = g_esp + 0x98u;
	return eax;
}

void vcWater_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcWater_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcWater_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcWater_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcWater_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcWater_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcWater_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcWater_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterQueueDraw(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterSetMaterial_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterSetMaterial(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterSetSecondMaterial_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterSetSecondMaterial(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterInit(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterSetRippleParticles_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	WaterSetRippleParticles(ARG32(0), ARG32(1), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void WaterEmitRipple_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterEmitRipple(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSetSecondarySceneObject_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	ObjectSetSecondarySceneObject(ARG32(0), ARG32(1), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void WaterEmitSplash_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterEmitSplash(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcWater_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcWater_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcWater_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcWater_Copy(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcWater_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcWater_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterSlopeKeyFindOrAdd_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	WaterSlopeKeyFindOrAdd(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9), &eax_out, &edi_out);
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void WaterBuildGridVertices_entry(void)
{
	WaterBuildGridVertices(g_eax, g_esi, ARG32(0));
	g_esp += 4u;
}

void WaterReleaseVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterReleaseVertexBuffer(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterComputeSlopeNormals_entry(void)
{
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	WaterComputeSlopeNormals(ARG32(0), ARG32(1), &esi_out, &edi_out);
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void WaterBuildMesh_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterBuildMesh(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
