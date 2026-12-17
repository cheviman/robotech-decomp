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
	uint32_t allocated = 0, result_water = 0, vc_water = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00121EADu, 2, 1u, 0x12Cu);
	allocated = g_eax;
	vc_water = allocated;
	MEM32(vc_water + 0xBCu) = 0u;
	MEM32(vc_water + 0xF8u) = 0u;
	MEM32(vc_water + 0x120u) = 0u;
	MEM32(vc_water + 0x124u) = 0u;
	vcSceneObjectInit(handle_2, vc_water, 0x14u);
	result_water = vc_water;
	return result_water;
}

/* The destroy callback of vcWater: releases its vertex buffer (WaterReleaseVertexBuffer), takes it out
   of the scene, lets go of its four objects (+0xBC, +0xF8, +0x120, +0x124) and frees the record. */
uint32_t vcWater_Destroy(uint32_t edx, uint32_t handle, uint32_t water)
{
	uint32_t free_result = 0, primary_scene_object = 0, second_material_handle = 0, vc_water = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_water = water;
	WaterReleaseVertexBuffer(edx, vc_water);
	vcSceneObjectRemove(handle_2, vc_water);
	vcObjectRelease(vcWater_material(vc_water));
	second_material_handle = vcWater_second_material(vc_water);
	vcObjectRelease(second_material_handle);
	primary_scene_object = vcWater_primary_scene_object(vc_water);
	vcWater_second_material_on(vc_water) = 0u;
	vcObjectRelease(primary_scene_object);
	vcObjectRelease(vcWater_secondary_scene_object(vc_water));
	g_edx = second_material_handle;
	x86_call(crt_free, 0x00121F36u, 1, vc_water);
	free_result = g_eax;
	return free_result;
}

/* The reload callback of vcWater: reloads the object it refers to (+0xBC) and, from version 4, the one
   at +0xF8, skipping the words of the water's own in the file between them (by the version). Hands back
   1. */
uint32_t vcWater_Reload(uint32_t file, uint32_t version, uint32_t water)
{
	uint32_t file_2 = 0, vc_water = 0, version_2 = 0;

	file_2 = file;
	vc_water = water;
	vcObjectReload(file_2, vcWater_material(vc_water));
	vcFileSkip(file_2, 0x14u);
	version_2 = version;
	if (version_2 >= 3u)
		vcFileSkip(file_2, 4u);
	if (version_2 >= 4u)
	{
		vcObjectReload(file_2, vcWater_second_material(vc_water));
		vcFileSkip(file_2, 4u);
	}
	if (version_2 == 5u)
	{
		vcObjectReload(file_2, vcWater_primary_scene_object(vc_water));
		vcObjectReload(file_2, vcWater_secondary_scene_object(vc_water));
	}
	return 1u;
}

/* Hands back the size of a vcWater: a size worked out from its two counts (+0xE0 and +0xE4) and, with a
   what to count, the sizes of the objects at +0xF8 and +0xBC. */
uint32_t vcWater_GetSize(uint32_t water, uint32_t what)
{
	uint32_t base_size = 0, size = 0, size_2 = 0, total_size = 0, vc_water = 0, what_2 = 0;

	what_2 = what;
	vc_water = water;
	base_size = (((uint32_t)vcWater_rows(vc_water) + vcWater_columns(vc_water) + 0x11u) * 5u) << 2;
	if (what_2 == 0u)
	{
		total_size = base_size;
		return total_size;
	}
	size = vcObjectGetSize(vcWater_second_material(vc_water), what_2);
	size_2 = size;
	total_size = vcObjectGetSize(vcWater_material(vc_water), what_2);
	total_size += base_size + size_2;
	return total_size;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	float at_24;
} WaterQueueDraw_Locals;

/* The vcWater's draw callback: culls the water against the view and queues WaterDraw for it with its
   place and material. */
uint32_t WaterQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	WaterQueueDraw_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t camera_2 = 0, draw_record = 0, draw_record_2 = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, material_object = 0, vc_class = 0, vc_class_2 = 0, vc_water = 0, vc_water_handle = 0;
	uint32_t stack_7C = 0, list_index = 0;
	double dot_product = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
	local = (WaterQueueDraw_Locals *)XBOX_PTR(frame);
	vc_water_handle = handle;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
			vc_water = 0u;
		else
		{
			vc_class_2 = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = vc_water_handle;
			vc_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
			vcObjectCacheData = vc_water;
		}
	}
	else
		vc_water = vcObjectCacheData;
	camera_2 = camera;
	stack_7C = 0x7Fu;
	if (skip_cull == 0u)
	{
		PlaneSetTransformInverse(frame + 0x18u, camera_2 + 0x90u, vc_water, vc_water + 0x24u);
		BoxClassifyAgainstPlanes(frame + 0x18u, vc_water + 0x60u, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		zero = eax - 2u == 0u;
		stack_7C = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(vc_water + 0x60u, frame + 0x18u, frame, frame + 0xCu, &ignored, &vc_class);
	eax = vcWater_material(vc_water);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		vcObjectCacheHandle = eax;
		vc_class = vcClassByType(eax >> 16);
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
		vcObjectCacheData = eax;
		material_object = eax;
	}
	else
		material_object = vcObjectCacheData;
	if (material_object == 0u)
	{
		g_esp = g_esp + 0x78u;
		return eax;
	}
	if (vcMaterial_draw_list(material_object) != 1u)
		list_index = 0u;
	else
		list_index = 1u;
	draw_record_2 = ArrayAppendSlot(vc_class, camera_2, list_index);
	draw_record = draw_record_2;
	DrawRecord_object(draw_record) = vc_water_handle;
	DrawRecord_draw(draw_record) = WaterDraw_VA;
	DrawRecord_part(draw_record) = 0u;
	DrawRecord_sort_order(draw_record) = vcMaterial_sort_order(material_object);
	dot_product = Vector3Dot(frame + 0x18u, frame);
	DrawRecord_depth(draw_record) = (float)x87_round(dot_product - (double)local->at_24);
	Matrix4x4_xx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[0];
	Matrix4x4_xy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[3];
	Matrix4x4_xz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[6];
	Matrix4x4_xw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_yx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[1];
	Matrix4x4_yy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[4];
	Matrix4x4_yz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[7];
	Matrix4x4_yw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_zx(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[2];
	Matrix4x4_zy(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[5];
	Matrix4x4_zz(DrawRecord_transform_VA(draw_record)) = vcSceneObject_rotation(vc_water)[8];
	Matrix4x4_zw(DrawRecord_transform_VA(draw_record)) = 0.0f;
	Matrix4x4_translation_x(DrawRecord_transform_VA(draw_record)) = Vector3_x(vcSceneObject_position_VA(vc_water));
	Matrix4x4_translation_y(DrawRecord_transform_VA(draw_record)) = Vector3_y(vcSceneObject_position_VA(vc_water));
	eax = stack_7C;
	Matrix4x4_translation_z(DrawRecord_transform_VA(draw_record)) = Vector3_z(vcSceneObject_position_VA(vc_water));
	Matrix4x4_translation_w(DrawRecord_transform_VA(draw_record)) = 1.0;
	DrawRecord_sort_handle(draw_record) = vcWater_material(vc_water);
	MEM32(draw_record + 0x54u) = eax;
	g_esp = g_esp + 0x78u;
	return eax;
}

/* Sets the material a water draws with (vcWater.material), moving the references. */
void WaterSetMaterial(uint32_t handle, uint32_t object_handle)
{
	uint32_t material_2 = 0, vc_class = 0, vc_water = 0, vc_water_handle = 0;

	vc_water_handle = handle;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
			vc_water = 0u;
		else
		{
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = vc_water_handle;
			vc_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_water;
		}
	}
	else
		vc_water = vcObjectCacheData;
	vcObjectRelease(vcWater_material(vc_water));
	material_2 = vcObjectAddRef(object_handle);
	vcWater_material(vc_water) = material_2;
	vcObjectMarkChanged(vc_water_handle);
}

/* Gives a water its second_material and how that is blended over the first (second_material_on: 1 added,
   2 multiplied, 3 multiplied and doubled, 0 not drawn). */
void WaterSetSecondMaterial(uint32_t handle, uint32_t object_handle, uint32_t value)
{
	uint32_t second_material = 0, vc_water = 0, vc_water_2 = 0, vc_water_handle = 0;

	vc_water_handle = handle;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
			vc_water_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_water_handle;
			vc_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_water_handle >> 16)));
			vcObjectCacheData = vc_water;
			vc_water_2 = vc_water;
		}
	}
	else
		vc_water_2 = vcObjectCacheData;
	vcObjectRelease(vcWater_second_material(vc_water_2));
	second_material = vcObjectAddRef(object_handle);
	vcWater_second_material(vc_water_2) = second_material;
	vcWater_second_material_on(vc_water_2) = value;
}

/* Sets a water's width, depth, columns, rows, wave_height and vertex_alpha, gives it the flat box of
   that size, builds its mesh (WaterBuildMesh) and puts it in the scene. */
void WaterInit(uint32_t handle, uint32_t width, uint32_t depth, uint32_t columns, uint32_t rows, uint32_t height, uint32_t vertex_alpha)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, vc_class = 0, vc_water = 0, vc_water_handle = 0;
	double max_x = 0, max_z = 0, min_x = 0, min_z = 0;

	vc_water_handle = handle;
	ecx = 0u;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == ecx || (vc_water_handle & ~0xFFFFFFu) != 0u)
			vc_water = 0u;
		else
		{
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = vc_water_handle;
			vc_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_water;
		}
	}
	else
		vc_water = vcObjectCacheData;
	LevelBox_min_y(vcSceneObject_bounds_VA(vc_water)) = 0.0f;
	LevelBox_max_y(vcSceneObject_bounds_VA(vc_water)) = 0.0f;
	LevelBox_min_y(vcSceneObject_hit_bounds_VA(vc_water)) = 0.0f;
	LevelBox_max_y(vcSceneObject_hit_bounds_VA(vc_water)) = 0.0f;
	min_x = -x87_round(x87_float(width) * 0.5);
	min_z = -x87_round(x87_float(depth) * 0.5);
	LevelBox_min_x(vcSceneObject_bounds_VA(vc_water)) = (float)min_x;
	LevelBox_min_z(vcSceneObject_bounds_VA(vc_water)) = (float)min_z;
	max_x = -min_x;
	LevelBox_max_x(vcSceneObject_bounds_VA(vc_water)) = (float)max_x;
	LevelBox_max_x(vcSceneObject_hit_bounds_VA(vc_water)) = (float)max_x;
	max_z = -min_z;
	vcWater_columns(vc_water) = columns;
	LevelBox_max_z(vcSceneObject_bounds_VA(vc_water)) = (float)max_z;
	LevelBox_max_z(vcSceneObject_hit_bounds_VA(vc_water)) = (float)max_z;
	LevelBox_min_x(vcSceneObject_hit_bounds_VA(vc_water)) = (float)min_x;
	vcWater_rows(vc_water) = rows;
	LevelBox_min_z(vcSceneObject_hit_bounds_VA(vc_water)) = (float)min_z;
	vcWater_width_BITS(vc_water) = width;
	vcWater_depth_BITS(vc_water) = depth;
	vcWater_wave_height_BITS(vc_water) = height;
	vcWater_vertex_alpha(vc_water) = vertex_alpha;
	vcObjectMarkChanged(vc_water_handle);
	WaterBuildMesh(vc_water);
	SceneObjectInsertBoundsAndHitBounds(vc_water, vc_water, vc_water + 0x24u, &ignored, &ignored_2);
}

/* Gives a water the particle system of its ripples (vcWater.primary_scene_object): shown in the scene,
   emitting nothing by itself, 30 particles at most, lying flat; 0 takes it away. */
void WaterSetRippleParticles(uint32_t handle, uint32_t object_handle)
{
	uint32_t object_handle_2 = 0, particle_flags = 0, primary_scene_object = 0, vc_class = 0, vc_instance = 0, vc_particle_system = 0, vc_water = 0, vc_water_handle = 0;

	vc_water_handle = handle;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
			vc_water = 0u;
		else
		{
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = vc_water_handle;
			vc_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_water;
		}
	}
	else
		vc_water = vcObjectCacheData;
	vcObjectRelease(vcWater_primary_scene_object(vc_water));
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		vcWater_primary_scene_object(vc_water) = 0u;
		vcObjectMarkChanged(vc_water_handle);
		return;
	}
	primary_scene_object = vcObjectAddRef(object_handle_2);
	vcWater_primary_scene_object(vc_water) = primary_scene_object;
	vcSceneObjectChangeFlags(primary_scene_object, 0u, 0x14u);
	vc_instance = g_edx;
	primary_scene_object = vcWater_primary_scene_object(vc_water);
	if (primary_scene_object != vcObjectCacheHandle)
	{
		if (primary_scene_object == 0u || (primary_scene_object & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = primary_scene_object;
			vc_instance = vcClass_instances(vcClassByType(primary_scene_object >> 16));
			vc_particle_system = MEM32((primary_scene_object & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	particle_flags = vcParticleSystem_flags(vc_particle_system) | 0x100u;
	vcParticleSystem_rate(vc_particle_system) = 0.0f;
	vcParticleSystem_emit_duration_ms(vc_particle_system) = 0u;
	vcParticleSystem_flags(vc_particle_system) = particle_flags;
	vcParticleSystemSetCount(vc_instance, vcWater_primary_scene_object(vc_water), 0x1Eu);
	vcParticleSystemStartEmitting(vcWater_primary_scene_object(vc_water));
	vcObjectMarkChanged(vc_water_handle);
}

/* Makes a ripple on a water: puts the point's height just over the water's highest wave and emits one
   particle of its ripple system there (vcParticleSystemEmitParticle). */
uint32_t WaterEmitRipple(uint32_t handle, uint32_t position, uint32_t particle_velocity)
{
	uint32_t cached_handle = 0, eax = 0, position_2 = 0, primary_scene_object = 0, vc_class = 0, vc_water = 0, vc_water_handle = 0, velocity = 0;

	vc_water_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_water_handle != cached_handle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			vc_water = 0u;
		}
		else
		{
			cached_handle = vc_water_handle;
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			eax = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			vc_water = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		vc_water = eax;
	}
	primary_scene_object = vcWater_primary_scene_object(vc_water);
	if (primary_scene_object == 0u)
		return eax;
	if (primary_scene_object == cached_handle)
	{
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round((double)vcWater_wave_height(vc_water) + (double)Vector3_y(vcSceneObject_position_VA(vc_water))) + 0.01f);
		velocity = particle_velocity;
		eax = vcParticleSystemEmitParticle(vcWater_primary_scene_object(vc_water), position_2, velocity, MEM32(eax + 0x108u));
		return eax;
	}
	if ((primary_scene_object & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round((double)vcWater_wave_height(vc_water) + (double)Vector3_y(vcSceneObject_position_VA(vc_water))) + 0.01f);
		velocity = particle_velocity;
		eax = vcParticleSystemEmitParticle(vcWater_primary_scene_object(vc_water), position_2, velocity, MEM32(eax + 0x108u));
		return eax;
	}
	vcObjectCacheHandle = primary_scene_object;
	eax = MEM32((primary_scene_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(primary_scene_object >> 16)));
	vcObjectCacheData = eax;
	position_2 = position;
	MEMF(position_2 + 4u) = (float)x87_round(x87_round((double)vcWater_wave_height(vc_water) + (double)Vector3_y(vcSceneObject_position_VA(vc_water))) + 0.01f);
	velocity = particle_velocity;
	eax = vcParticleSystemEmitParticle(vcWater_primary_scene_object(vc_water), position_2, velocity, MEM32(eax + 0x108u));
	return eax;
}

/* Gives a water the particle system of its splashes (vcWater.secondary_scene_object): shown in the
   scene, emitting nothing by itself, 30 particles at most; 0 takes it away. */
void ObjectSetSecondarySceneObject(uint32_t handle, uint32_t object_handle)
{
	uint32_t object_handle_2 = 0, secondary_scene_object = 0, vc_class = 0, vc_instance = 0, vc_particle_system = 0, vc_water = 0, vc_water_handle = 0;

	vc_water_handle = handle;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
			vc_water = 0u;
		else
		{
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = vc_water_handle;
			vc_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_water;
		}
	}
	else
		vc_water = vcObjectCacheData;
	vcObjectRelease(vcWater_secondary_scene_object(vc_water));
	object_handle_2 = object_handle;
	if (object_handle_2 == 0u)
	{
		vcWater_secondary_scene_object(vc_water) = 0u;
		vcObjectMarkChanged(vc_water_handle);
		return;
	}
	secondary_scene_object = vcObjectAddRef(object_handle_2);
	vcWater_secondary_scene_object(vc_water) = secondary_scene_object;
	vcSceneObjectChangeFlags(secondary_scene_object, 0u, 0x14u);
	vc_instance = g_edx;
	secondary_scene_object = vcWater_secondary_scene_object(vc_water);
	if (secondary_scene_object != vcObjectCacheHandle)
	{
		if (secondary_scene_object == 0u || (secondary_scene_object & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = secondary_scene_object;
			vc_instance = vcClass_instances(vcClassByType(secondary_scene_object >> 16));
			vc_particle_system = MEM32((secondary_scene_object & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	vcParticleSystem_rate(vc_particle_system) = 0.0f;
	vcParticleSystem_emit_duration_ms(vc_particle_system) = 0u;
	vcParticleSystemSetCount(vc_instance, vcWater_secondary_scene_object(vc_water), 0x1Eu);
	vcParticleSystemStartEmitting(vcWater_secondary_scene_object(vc_water));
	vcObjectMarkChanged(vc_water_handle);
}

/* Makes a splash on a water: puts the point's height at the water's highest wave plus the particle's
   size and emits one particle of its splash system there (vcParticleSystemEmitParticle). */
uint32_t WaterEmitSplash(uint32_t handle, uint32_t position, uint32_t particle_velocity)
{
	uint32_t cached_handle = 0, eax = 0, position_2 = 0, secondary_scene_object = 0, vc_class = 0, vc_water = 0, vc_water_handle = 0, velocity = 0;

	vc_water_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_water_handle != cached_handle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			vc_water = 0u;
		}
		else
		{
			cached_handle = vc_water_handle;
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			eax = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			vc_water = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		vc_water = eax;
	}
	secondary_scene_object = vcWater_secondary_scene_object(vc_water);
	if (secondary_scene_object == 0u)
		return eax;
	if (secondary_scene_object == cached_handle)
	{
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x10Cu) + FLOAT_AT(eax + 0x108u)) + (double)vcWater_wave_height(vc_water)) + (double)Vector3_y(vcSceneObject_position_VA(vc_water)));
		velocity = particle_velocity;
		eax = vcParticleSystemEmitParticle(vcWater_secondary_scene_object(vc_water), position_2, velocity, MEM32(eax + 0x108u));
		return eax;
	}
	if ((secondary_scene_object & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		position_2 = position;
		MEMF(position_2 + 4u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x10Cu) + FLOAT_AT(eax + 0x108u)) + (double)vcWater_wave_height(vc_water)) + (double)Vector3_y(vcSceneObject_position_VA(vc_water)));
		velocity = particle_velocity;
		eax = vcParticleSystemEmitParticle(vcWater_secondary_scene_object(vc_water), position_2, velocity, MEM32(eax + 0x108u));
		return eax;
	}
	vcObjectCacheHandle = secondary_scene_object;
	eax = MEM32((secondary_scene_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(secondary_scene_object >> 16)));
	vcObjectCacheData = eax;
	position_2 = position;
	MEMF(position_2 + 4u) = (float)x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x10Cu) + FLOAT_AT(eax + 0x108u)) + (double)vcWater_wave_height(vc_water)) + (double)Vector3_y(vcSceneObject_position_VA(vc_water)));
	velocity = particle_velocity;
	eax = vcParticleSystemEmitParticle(vcWater_secondary_scene_object(vc_water), position_2, velocity, MEM32(eax + 0x108u));
	return eax;
}

/* The load callback of vcWater (version 2 or later, else 0): reads the object it refers to (+0xBC), the
   five words that size its surface (+0xE0 to +0xF0) and from version 3 one more (+0xF4, 0xAA before),
   and from version 4 a second object with a value (+0x11C); then gives them to the water
   (WaterSetMaterial and WaterSetSecondMaterial, WaterInit) and marks it as read from its file. Hands
   back 1. */
uint32_t vcWater_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t water)
{
	uint32_t columns_ptr = 0, depth_ptr = 0, eax = 0, file_2 = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, rows_ptr = 0, vc_water = 0, version_2 = 0, version_3 = 0, vertex_alpha_ptr = 0, water_handle = 0, wave_height_ptr = 0, width_ptr = 0;
	uint32_t width_ptr_2 = 0, depth_ptr_2 = 0, columns_ptr_2 = 0, rows_ptr_2 = 0, wave_height_ptr_2 = 0, vertex_alpha_ptr_2 = 0, handle_2 = 0;

	handle_2 = handle;
	version_2 = version;
	if (version_2 <= 1u)
		return 0u;
	file_2 = file;
	object_handle_2 = vcObjectLoad(file_2);
	vc_water = water;
	object_handle_3 = object_handle_2;
	columns_ptr = vc_water + 0xE0u;
	columns_ptr_2 = columns_ptr;
	vcFileReadU32(file_2, columns_ptr);
	rows_ptr = vc_water + 0xE4u;
	rows_ptr_2 = rows_ptr;
	vcFileReadU32(file_2, rows_ptr);
	width_ptr = vc_water + 0xE8u;
	width_ptr_2 = width_ptr;
	vcFileReadU32(file_2, width_ptr);
	depth_ptr = vc_water + 0xECu;
	depth_ptr_2 = depth_ptr;
	vcFileReadU32(file_2, depth_ptr);
	wave_height_ptr = vc_water + 0xF0u;
	wave_height_ptr_2 = wave_height_ptr;
	vcFileReadU32(file_2, wave_height_ptr);
	vertex_alpha_ptr = vc_water + 0xF4u;
	vertex_alpha_ptr_2 = vertex_alpha_ptr;
	if (version_2 < 3u)
		MEM32(vertex_alpha_ptr) = 0xAAu;
	else
		vcFileReadU32(file_2, vertex_alpha_ptr);
	if (version_2 < 4u)
	{
		eax = 0u;
		object_handle = 0u;
	}
	else
	{
		object_handle_2 = vcObjectLoad(file_2);
		object_handle = object_handle_2;
		vcFileReadU32(file_2, vc_water + 0x11Cu);
		eax = 0u;
	}
	version_3 = version;
	if (version_3 != 5u)
	{
		vcWater_primary_scene_object(vc_water) = eax;
		vcWater_secondary_scene_object(vc_water) = eax;
		if (version_3 >= 6u)
		{
			vcWater_primary_scene_object(vc_water) = eax;
			vcWater_secondary_scene_object(vc_water) = eax;
		}
	}
	else
	{
		object_handle_2 = vcObjectLoad(file_2);
		vcObjectRelease(object_handle_2);
		object_handle_2 = vcObjectLoad(file_2);
		vcObjectRelease(object_handle_2);
	}
	water_handle = handle_2;
	WaterSetMaterial(water_handle, object_handle_3);
	WaterSetSecondMaterial(water_handle, object_handle, vcWater_second_material_on(vc_water));
	vcObjectRelease(object_handle_3);
	vcObjectRelease(object_handle);
	WaterInit(water_handle, MEM32(width_ptr_2), MEM32(depth_ptr_2), MEM32(columns_ptr_2), MEM32(rows_ptr_2), MEM32(wave_height_ptr_2), MEM32(vertex_alpha_ptr_2));
	vcObjectClearChanged(water_handle);
	return 1u;
}

/* The copy callback of vcWater: shares the other's object (WaterSetMaterial), sets its surface up from
   the other's six words (WaterInit), takes its object at +0x120 as its primary scene object and copies
   the scene object. Hands back the new record. */
uint32_t vcWater_Copy(uint32_t handle, uint32_t source)
{
	uint32_t new_water = 0, primary_scene_object = 0, vc_class = 0, vc_water = 0, vc_water_handle = 0;

	vc_water_handle = handle;
	if (vc_water_handle != vcObjectCacheHandle)
	{
		if (vc_water_handle == 0u || (vc_water_handle & ~0xFFFFFFu) != 0u)
			new_water = 0u;
		else
		{
			vc_class = vcClassByType(vc_water_handle >> 16);
			vcObjectCacheHandle = vc_water_handle;
			new_water = MEM32((vc_water_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = new_water;
		}
	}
	else
		new_water = vcObjectCacheData;
	vc_water = source;
	vcWater_material(new_water) = 0u;
	WaterSetMaterial(vc_water_handle, vcWater_material(vc_water));
	WaterInit(vc_water_handle, vcWater_width_BITS(vc_water), vcWater_depth_BITS(vc_water), vcWater_columns(vc_water), vcWater_rows(vc_water), vcWater_wave_height_BITS(vc_water), vcWater_vertex_alpha(vc_water));
	primary_scene_object = vcWater_primary_scene_object(vc_water);
	if (primary_scene_object == 0u)
	{
		vcWater_primary_scene_object(new_water) = 0u;
		vcSceneObjectCopy(vc_water_handle, vc_water);
		return new_water;
	}
	WaterSetRippleParticles(vc_water_handle, primary_scene_object);
	vcSceneObjectCopy(vc_water_handle, vc_water);
	return new_water;
}

typedef volatile struct
{
	uint8_t gap_0[8];
	uint32_t at_8[3];
	uint8_t gap_14[8];
	uint32_t at_1C[2];
	uint8_t gap_24[4];
	uint32_t at_28;
	uint32_t name_chars;
	uint32_t name_chars_4;
	uint8_t gap_34[24];
	uint32_t at_4C[2];
	uint8_t gap_54[4];
	uint32_t at_58[6];
	uint8_t gap_70[4];
	uint32_t at_74;
	uint8_t gap_78[4];
	uint32_t at_7C;
} vcWater_Register_Locals;

/* Registers the vcWater class (class 0x13) with its callbacks and the scene functions of its type (a box
   test, a sphere trace). */
uint32_t vcWater_Register(void)
{
	vcWater_Register_Locals *local = NULL;
	uint32_t class_desc = 0, frame = 0, name_chars = 0, name_chars_4 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcWater_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame + 0x28u, 0u, 0x17u);
	name_chars = MEM32(VcWaterText_VA);
	name_chars_4 = MEM32(VcWaterText_VA + 0x4u);
	class_desc = frame + 0x28u;
	local->at_58[0] = 4u;
	local->at_58[3] = MultiSubObjectCollectChanged_VA;
	local->at_7C = vcWater_GetSize_VA;
	local->at_58[1] = vcWater_Create_VA;
	local->at_74 = vcWater_Copy_VA;
	local->at_58[2] = vcWater_Destroy_VA;
	local->at_58[4] = vcWater_Load_VA;
	local->at_58[5] = vcWater_Reload_VA;
	local->at_28 = 0x13u;
	local->name_chars = name_chars;
	local->name_chars_4 = name_chars_4;
	local->at_4C[0] = 0x746177u;
	local->at_4C[1] = 6u;
	vcRegisterClass(class_desc, 0x40u);
	x86_rep_stos32(frame, 0u, 0xAu);
	local->at_8[2] = 0u;
	local->at_1C[1] = ObjectCacheGetData_VA;
	local->at_8[0] = WaterQueueDraw_VA;
	local->at_8[1] = vcVolumeObjectSweepHit_VA;
	local->at_1C[0] = vcVolumeObjectRayIntersect_VA;
	vcSceneObjectRegisterType(0x13u, frame);
	g_esp = g_esp + 0x84u;
	return class_desc;
}

/* Hands back the number, from 1, of a vertex's slope shape (its four neighbours' heights) in
   GridSlopeKeys, adding it when new. */
void WaterSlopeKeyFindOrAdd(uint32_t grid, uint32_t positions, uint32_t left_column, uint32_t left_row, uint32_t right_column, uint32_t right_row, uint32_t below_column, uint32_t below_row, uint32_t above_column, uint32_t above_row, uint32_t *p_slope_number, uint32_t *p_edi)
{
	uint32_t grid_slope_key_offset = 0, grid_slope_key_right_height_ptr = 0, i = 0, key_count = 0, positions_2 = 0, row_size = 0;
	float stack = 0, stack_8 = 0, stack_C = 0;
	double f0 = 0, f1 = 0;

	row_size = vcWater_columns(grid) + 1u;
	positions_2 = positions;
	f0 = FLOAT_AT(positions_2 + (row_size * left_row + left_column) * 3u * 4u + 4u);
	stack_C = (float)FLOAT_AT(positions_2 + (row_size * right_row + right_column) * 3u * 4u + 4u);
	stack_8 = (float)FLOAT_AT(positions_2 + (row_size * below_row + below_column) * 3u * 4u + 4u);
	f1 = FLOAT_AT(positions_2 + (row_size * above_row + above_column) * 3u * 4u + 4u);
	key_count = GridSlopeKeyCount;
	i = 0u;
	stack = (float)f1;
	if ((int32_t)key_count > 0)
	{
		grid_slope_key_right_height_ptr = GridSlopeKey_right_height_VA(GridSlopeKeys_VA);
		do
		{
			if (f0 == FLOAT_AT(grid_slope_key_right_height_ptr - 4u) && stack_C == FLOAT_AT(grid_slope_key_right_height_ptr) && stack_8 == FLOAT_AT(grid_slope_key_right_height_ptr + 4u) && stack == FLOAT_AT(grid_slope_key_right_height_ptr + 8u))
			{
				*p_slope_number = i + 1u;
				return;
			}
			i++;
			grid_slope_key_right_height_ptr += 0x10u;
		} while ((int32_t)i < (int32_t)key_count);
	}
	grid_slope_key_offset = key_count << 4;
	MEMF(grid_slope_key_offset + GridSlopeKeys_VA) = (float)f0;
	MEMF(grid_slope_key_offset + GridSlopeKey_right_height_VA(GridSlopeKeys_VA)) = stack_C;
	MEMF(grid_slope_key_offset + GridSlopeKey_below_height_VA(GridSlopeKeys_VA)) = stack_8;
	key_count++;
	MEMF(grid_slope_key_offset + GridSlopeKey_above_height_VA(GridSlopeKeys_VA)) = stack;
	GridSlopeKeyCount = key_count;
	*p_slope_number = key_count;
}

/* Lays out the water's grid of vertices flat over its width and depth with their texture coordinates,
   and gives every other inner vertex a height of 1 or -1 in turn: the ones the wave moves. */
void WaterBuildGridVertices(uint32_t texture_coords, uint32_t vc_water, uint32_t positions)
{
	uint32_t zero = 0;
	uint32_t column_count = 0, columns = 0, coords_ptr = 0, height_ptr = 0, i = 0, i_2 = 0, j = 0, j_2 = 0, position_ptr = 0, raised = 0, row_start = 0, rows = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, t1 = 0, t2 = 0;

	f0 = (double)(int32_t)vcWater_columns(vc_water);
	coords_ptr = texture_coords;
	column_count = vcWater_columns(vc_water);
	if ((int32_t)column_count < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round((double)vcWater_width(vc_water) / f0);
	f1 = (double)(int32_t)vcWater_rows(vc_water);
	if (vcWater_rows(vc_water) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	f1 = x87_round((double)vcWater_depth(vc_water) / f1);
	i = 0u;
	f2 = -x87_round((double)vcWater_width(vc_water) * 0.5);
	f3 = -x87_round((double)vcWater_depth(vc_water) * 0.5);
	do
	{
		j = 0u;
		f4 = f2;
		f5 = (double)(int32_t)i;
		if ((int32_t)i < 0)
			f5 = x87_round(f5 + 4.2949673e+09f);
		f5 = x87_round(f5 * 0.5);
		do
		{
			column_count = (column_count + 1u) * i + j;
			position_ptr = positions + column_count * 3u * 4u;
			MEM32(position_ptr + 4u) = 0u;
			MEMF(position_ptr) = (float)f4;
			MEMF(position_ptr + 8u) = (float)f3;
			f6 = (double)(int32_t)j;
			if ((int32_t)j < 0)
				f6 = x87_round(f6 + 4.2949673e+09f);
			MEMF(coords_ptr + column_count * 8u) = (float)x87_round(f6 * 0.5);
			MEMF(coords_ptr + column_count * 8u + 4u) = (float)f5;
			column_count = vcWater_columns(vc_water);
			t1 = f5;
			t2 = x87_round(f4 + f0);
			f5 = t1;
			f4 = t2;
			j++;
		} while (j <= column_count);
		rows = vcWater_rows(vc_water);
		f3 = x87_round(f3 + f1);
		i++;
	} while (i <= rows);
	i_2 = 1u;
	stack = 0u;
	if (rows <= 1u)
		return;
	do
	{
		columns = vcWater_columns(vc_water);
		raised = stack;
		j_2 = 1u;
		row_start = (columns + 1u) * i_2;
		if (columns > 1u)
		{
			height_ptr = positions + row_start * 3u * 4u + 0x10u;
			do
			{
				if (((j_2 + i_2) & 1u) != 0u)
				{
					if (raised == 0u)
						MEM32(height_ptr) = 0xBF800000u;
					else
						MEM32(height_ptr) = 0x3F800000u;
					zero = raised == 0u;
					raised = zero;
				}
				height_ptr += 0xCu;
				j_2++;
			} while (j_2 < (uint32_t)vcWater_columns(vc_water));
		}
		zero = stack == 0u;
		i_2++;
		stack = zero;
	} while (i_2 < (uint32_t)vcWater_rows(vc_water));
}

/* Releases the water's vertex_buffer (vcWater_Destroy). */
void WaterReleaseVertexBuffer(uint32_t edx, uint32_t water)
{
	uint32_t ignored = 0;

	D3DResourceReleaseIfSet(vcWater_vertex_buffer(water), &ignored, &edx);
}

/* Works out this frame's normal of each slope shape of the water's grid from its neighbours' heights
   times the wave's amplitude (GridSlopeNormals, after the flat one). */
void WaterComputeSlopeNormals(uint32_t amplitude)
{
	uint32_t i = 0, key_count = 0, key_offset = 0, normal_ptr = 0;
	double f0 = 0, f1 = 0;

	key_count = GridSlopeKeyCount;
	i = 0u;
	Vector4_x(GridSlopeNormals(0)) = 0.0f;
	Vector4_y(GridSlopeNormals(0)) = 1.0;
	Vector4_z(GridSlopeNormals(0)) = 0.0f;
	Vector4_w(GridSlopeNormals(0)) = 0.0f;
	if ((int32_t)key_count <= 0)
		return;
	key_offset = 0u;
	do
	{
		normal_ptr = key_offset + GridSlopeNormals(1);
		f0 = x87_round(x87_float(amplitude) * FLOAT_AT(key_offset + GridSlopeKeys_VA));
		MEM32(key_offset + Vector4_y_VA(GridSlopeNormals(1))) = 0x41C00000u;
		f1 = x87_round(x87_float(amplitude) * FLOAT_AT(key_offset + GridSlopeKey_right_height_VA(GridSlopeKeys_VA)));
		MEM32(key_offset + Vector4_w_VA(GridSlopeNormals(1))) = 0u;
		MEMF(normal_ptr) = (float)x87_round(f0 - f1);
		MEMF(key_offset + Vector4_z_VA(GridSlopeNormals(1))) = (float)x87_round(x87_round(x87_float(amplitude) * FLOAT_AT(key_offset + GridSlopeKey_below_height_VA(GridSlopeKeys_VA))) - x87_round(x87_float(amplitude) * FLOAT_AT(key_offset + GridSlopeKey_above_height_VA(GridSlopeKeys_VA))));
		Vector3Normalize(normal_ptr);
		i++;
		key_offset += 0x10u;
	} while ((int32_t)i < GridSlopeKeyCount);
}

typedef volatile struct
{
	uint32_t positions_copy;
	uint32_t vc_water;
	uint32_t at_8[3];
	uint32_t texture_coords;
	uint32_t at_18[3];
	uint32_t next_row;
	uint32_t at_28[3];
	float at_34;
	uint32_t at_38[7];
	float at_54;
	uint32_t at_58[4];
} WaterBuildMesh_Locals;

/* Builds the water's vertex_buffer, a strip for each row of the grid (WaterBuildGridVertices), each
   vertex told which slope shape it has (WaterSlopeKeyFindOrAdd) so that the draw can give it its normal. */
void WaterBuildMesh(uint32_t water)
{
	WaterBuildMesh_Locals *local = NULL;
	uint32_t color = 0, column = 0, column_count = 0, column_left = 0, columns = 0, columns_2 = 0, coords_buffer = 0, edx = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, j = 0, next_coord_ptr = 0, next_row = 0, next_row_start = 0, next_slope_ptr = 0, positions_buffer = 0, positions_copy = 0, positions_ptr = 0, row = 0, row_start = 0, row_vertices = 0, slope_bytes = 0, slope_count = 0, slope_number = 0, slope_numbers_buffer = 0, slope_ptr = 0, texture_coords = 0, vc_water = 0, vc_water_3 = 0, vertex_buffer = 0, vertex_count = 0, vertex_ptr = 0, vertices = 0;
	uint32_t water_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (WaterBuildMesh_Locals *)XBOX_PTR(frame);
	water_2 = water;
	color = ColorGetPackedVertexColor();
	ColorAveragePacked(0xFFFFFFu, color, &ignored, &ignored_2, &edx);
	vc_water_3 = water_2;
	vertex_count = (vcWater_rows(vc_water_3) + 1u) * (vcWater_columns(vc_water_3) + 1u);
	g_edx = edx;
	x86_call(crt_calloc, 0x00142287u, 2, vertex_count, 0xCu);
	positions_buffer = g_eax;
	edx = g_edx;
	positions_copy = positions_buffer;
	local->positions_copy = positions_copy;
	g_edx = edx;
	x86_call(crt_calloc, 0x00142295u, 2, vertex_count, 8u);
	coords_buffer = g_eax;
	texture_coords = coords_buffer;
	local->texture_coords = texture_coords;
	WaterBuildGridVertices(coords_buffer, vc_water_3, positions_copy);
	slope_count = ((vcWater_columns(vc_water_3) + 1u) * (vcWater_rows(vc_water_3) + 1u)) << 1;
	slope_bytes = slope_count * 4u;
	local->at_18[0] = slope_count;
	g_edx = slope_bytes;
	x86_call(crt_malloc, 0x001422C7u, 1, slope_bytes);
	slope_numbers_buffer = g_eax;
	vc_water = slope_numbers_buffer;
	local->vc_water = vc_water;
	Vector4_x(GridSlopeNormals(0)) = 0.0f;
	Vector4_y(GridSlopeNormals(0)) = 1.0;
	Vector4_z(GridSlopeNormals(0)) = 0.0f;
	if (slope_count != 0u)
		x86_rep_stos32(vc_water, 0u, slope_count);
	i = 1u;
	if ((uint32_t)vcWater_rows(vc_water_3) > 1u)
	{
		do
		{
			columns_2 = vcWater_columns(vc_water_3);
			j = 1u;
			row_start = (columns_2 + 1u) * i;
			if (columns_2 > 1u)
			{
				slope_ptr = vc_water + row_start * 4u + 4u;
				local->at_8[0] = local->positions_copy + row_start * 3u * 4u + 0x10u;
				do
				{
					if (FLOAT_AT(local->at_8[0]) == 0.0f)
					{
						column_left = j - 1u;
						WaterSlopeKeyFindOrAdd(vc_water_3, local->positions_copy, column_left, i, column_left + 2u, i, j, i - 1u, j, i + 1u, &slope_number, &j);
						MEM32(slope_ptr) = slope_number;
					}
					columns = vcWater_columns(vc_water_3);
					slope_ptr += 4u;
					local->at_8[0] = local->at_8[0] + 0xCu;
					j++;
				} while (j < columns);
				texture_coords = local->texture_coords;
				vc_water = local->vc_water;
			}
			i++;
		} while (i < (uint32_t)vcWater_rows(vc_water_3));
	}
	VertexBufferCreate(local->at_18[0], 0x20u, &vertex_buffer, &ignored_2, &vc_water);
	vcWater_vertex_buffer(vc_water_3) = vertex_buffer;
	g_edx = vc_water;
	x86_call(D3DVertexBuffer_Lock2, 0x001423CBu, 2, vertex_buffer, 0u);
	vertices = g_eax;
	vc_water = g_edx;
	local->at_8[0] = vertices;
	row = 0u;
	if ((uint32_t)vcWater_rows(vc_water_3) != 0u)
	{
		column_count = vcWater_columns(vc_water_3);
		local->at_18[2] = 0x40u;
		local->at_18[1] = frame + 0x28u;
		do
		{
			row_vertices = column_count + 1u;
			row_start = row_vertices * row;
			next_row = row + 1u;
			local->next_row = next_row;
			next_row = next_row * row_vertices;
			local->at_8[2] = local->vc_water + next_row * 4u;
			next_coord_ptr = texture_coords + next_row * 8u;
			local->at_8[1] = local->vc_water + row_start * 4u;
			texture_coords += row_start * 8u;
			next_row_start = next_row * 3u;
			positions_ptr = local->positions_copy;
			local->at_18[0] = 0u;
			next_row_start = positions_ptr + next_row_start * 4u + 8u;
			row_start = positions_ptr + row_start * 3u * 4u + 8u;
			do
			{
				local->at_28[0] = MEM32(row_start - 8u);
				local->at_28[1] = MEM32(row_start - 4u);
				local->at_28[2] = MEM32(row_start);
				f0 = (double)(int32_t)MEM32(local->at_8[1]);
				local->at_38[0] = 0u;
				local->at_38[1] = 0u;
				local->at_34 = (float)f0;
				local->at_38[2] = MEM32(texture_coords);
				local->at_38[3] = MEM32(texture_coords + 4u);
				local->at_38[4] = MEM32(next_row_start - 8u);
				local->at_38[5] = MEM32(next_row_start - 4u);
				local->at_38[6] = MEM32(next_row_start);
				f0 = (double)(int32_t)MEM32(local->at_8[2]);
				local->at_58[0] = 0u;
				local->at_58[1] = 0u;
				local->at_54 = (float)f0;
				local->at_58[2] = MEM32(next_coord_ptr);
				local->at_58[3] = MEM32(next_coord_ptr + 4u);
				x86_rep_movs32(local->at_8[0], local->at_18[1], local->at_18[2] >> 2);
				vertex_ptr = local->at_8[0] + 0x40u;
				local->at_8[1] = local->at_8[1] + 4u;
				next_slope_ptr = local->at_8[2];
				column_count = vcWater_columns(water_2);
				local->at_8[0] = vertex_ptr;
				column = local->at_18[0] + 1u;
				row_start += 0xCu;
				next_row_start += 0xCu;
				texture_coords += 8u;
				next_coord_ptr += 8u;
				local->at_18[0] = column;
				local->at_8[2] = next_slope_ptr + 4u;
			} while (column <= column_count);
			vc_water = water_2;
			row = local->next_row;
			texture_coords = local->texture_coords;
		} while (row < (uint32_t)vcWater_rows(vc_water));
	}
	g_edx = vc_water;
	x86_call(crt_free, 0x00142535u, 1, local->positions_copy);
	vc_water = g_edx;
	g_edx = vc_water;
	x86_call(crt_free, 0x0014253Bu, 1, texture_coords);
	vc_water = g_edx;
	g_edx = vc_water;
	x86_call(crt_free, 0x00142545u, 1, local->vc_water);
	g_esp = g_esp + 0x68u;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[4];
	float at_10[2];
} WaterDraw_Locals;

/* Draws a water: loads this frame's wave (a sine of the time with a 4 second period, wave_height high)
   and its slope normals (WaterComputeSlopeNormals) into the vertex shader, binds its material and the
   second_material over it when on, and draws a strip per row. */
uint32_t WaterDraw(uint32_t camera, uint32_t item)
{
	WaterDraw_Locals *local = NULL;
	uint32_t blue = 0, camera_3 = 0, color = 0, constant_count = 0, constants_ptr = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, d3_d_dirty_flags_3 = 0, draw_record = 0, eax = 0, ebp = 0, ecx = 0, edx = 0, esi = 0, frame = 0, green = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, packed_color = 0, red = 0, row_count = 0, row_vertices = 0, second_material = 0, second_mode_left = 0, start_vertex = 0, texture_handle = 0, texture_object = 0, vc_object_cache_data = 0, vc_water = 0;
	uint32_t item_2 = 0, camera_4 = 0;
	float stack_9C = 0;
	uint32_t t2 = 0, t3 = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x98u;
	frame = g_esp;
	local = (WaterDraw_Locals *)XBOX_PTR(frame);
	camera_4 = camera;
	item_2 = item;
	draw_record = item;
	object = DrawRecord_object(draw_record);
	if (object != vcObjectCacheHandle)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
			vc_water = 0u;
		else
		{
			vcObjectCacheHandle = object;
			vc_object_cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			vc_water = vc_object_cache_data;
		}
	}
	else
		vc_water = vcObjectCacheData;
	f0 = (double)(int32_t)vcGameTime;
	if ((int32_t)vcGameTime < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	stack_9C = (float)x87_round(f0 * 0.001f);
	color = ColorGetPackedVertexColor();
	ColorAveragePacked(0xFFFFFFu, color, &color, &ignored, &ignored_2);
	f0 = (double)(int32_t)MEM32(vc_water + 0xE0u);
	packed_color = (MEM32(vc_water + 0xF4u) << 24) | color;
	if ((int32_t)MEM32(vc_water + 0xE0u) < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(FLOAT_AT(vc_water + 0xE8u) / f0);
	row_count = MEM32(vc_water + 0xE4u);
	local->at_10[1] = (float)x87_round(f0 + f0);
	f0 = (double)(int32_t)MEM32(vc_water + 0xE4u);
	if ((int32_t)row_count < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(FLOAT_AT(vc_water + 0xECu) / f0);
	local->at_10[0] = (float)x87_round(f0 + f0);
	stack_9C = (float)x87_round(x87_sin(x87_round(stack_9C * 1.5707964f)) * FLOAT_AT(vc_water + 0xF0u));
	WaterComputeSlopeNormals(float_to_bits(stack_9C));
	VertexShaderSelectSlot(ignored_2, 2u);
	camera_3 = camera_4;
	Matrix4x4MultiplyTransposed(frame + 0x18u, draw_record, camera_3 + 0x210u);
	constants_ptr = frame + 0x18u;
	g_ecx = 0x60u;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x0014267Cu, 0);
	Matrix4x4MultiplyTransposed(frame + 0x58u, draw_record, camera_3 + 0x150u);
	constants_ptr = frame + 0x58u;
	g_ecx = 0x6Cu;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x0014269Fu, 0);
	local->at_0[1].f = stack_9C;
	constants_ptr = frame;
	local->at_0[0].u = 0x3F800000u;
	local->at_0[2].u = 0x3F800000u;
	local->at_0[3].u = 0u;
	g_ecx = 0x64u;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001426CDu, 0);
	red = (packed_color >> 16) & 0xFFu;
	f0 = (double)(int32_t)red;
	if ((int32_t)red < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	green = (packed_color >> 8) & 0xFFu;
	local->at_0[0].f = (float)x87_round(f0 * 0.003921569f);
	f0 = (double)(int32_t)green;
	if ((int32_t)green < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	blue = packed_color & 0xFFu;
	local->at_0[1].f = (float)x87_round(f0 * 0.003921569f);
	f0 = (double)(int32_t)blue;
	if ((int32_t)blue < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	packed_color = packed_color >> 24;
	local->at_0[2].f = (float)x87_round(f0 * 0.003921569f);
	f0 = (double)(int32_t)packed_color;
	if ((int32_t)packed_color < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	constants_ptr = frame;
	local->at_0[3].f = (float)x87_round(f0 * 0.003921569f);
	g_ecx = 0x65u;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x0014276Bu, 0);
	constants_ptr = frame;
	local->at_0[0].u = 0x41800000u;
	local->at_0[1].u = 0x3DCCCCCDu;
	local->at_0[2].u = 0x3F800000u;
	local->at_0[3].u = 0x3F800000u;
	g_ecx = 0x71u;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x00142799u, 0);
	t1 = (double)Camera_position(camera_3)[2];
	f1 = (double)Camera_position(camera_3)[0];
	local->at_0[1].f = Camera_position(camera_3)[1];
	f1 = x87_round(f1 / (double)local->at_10[1]);
	constants_ptr = frame;
	local->at_0[3].u = 0x3F800000u;
	local->at_0[0].f = (float)-f1;
	local->at_0[2].f = (float)-x87_round(t1 / (double)local->at_10[0]);
	g_ecx = 0x72u;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001427D1u, 0);
	constants_ptr = frame;
	local->at_0[0].u = 0u;
	local->at_0[1].u = 0xBF800000u;
	local->at_0[2].u = 0u;
	local->at_0[3].u = 0u;
	g_ecx = 0x73u;
	g_edx = constants_ptr;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001427FFu, 0);
	ebp = 1u;
	ecx = 0x74u;
	constants_ptr = GridSlopeNormals_VA;
	constant_count = GridSlopeKeyCount + 1u;
	if (constant_count != 1u)
	{
		if (constant_count != 4u)
		{
			g_ecx = ecx;
			g_edx = constants_ptr;
			x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00142834u, 1, constant_count << 2);
		}
		else
		{
			g_ecx = ecx;
			g_edx = constants_ptr;
			x86_call(D3DDevice_SetVertexShaderConstant4, 0x00142829u, 0);
		}
	}
	else
	{
		g_ecx = ecx;
		g_edx = constants_ptr;
		x86_call(D3DDevice_SetVertexShaderConstant1, 0x0014281Du, 0);
	}
	second_material = MEM32(vc_water + 0xF8u);
	if (second_material == 0u || MEM32(vc_water + 0x11Cu) == 0u)
		RenderMaterialBind(vc_water + 0xBCu, camera_3, &ignored_3, &ignored);
	else
	{
		vcObjectCacheResolve(&second_material, &ignored_2);
		texture_handle = MEM32(second_material + 0x50u);
		vcObjectCacheResolve(&texture_handle, &ignored_2);
		texture_object = texture_handle;
		RenderMaterialBind(vc_water + 0xBCu, camera_3, &ignored_3, &ignored);
		TextureStageBind(ignored_2, texture_object, ebp);
		esi = 0x800u;
		if (vcRenderTextureStageStates(14) != ebp)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(14) = ebp;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(14) = ebp;
		}
		edx = 2u;
		if (vcRenderTextureStageStates(15) != 2u)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(15) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(15) = edx;
		}
		ecx = 4u;
		if (vcRenderTextureStageStates(12) != 4u)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(12) = ecx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(12) = ecx;
		}
		if (vcRenderTextureStageStates(18) != ebp)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(18) = ebp;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(18) = ebp;
		}
		if (vcRenderTextureStageStates(19) != edx)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(19) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(19) = edx;
		}
		if (vcRenderTextureStageStates(16) != ecx)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(16) = ecx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(16) = ecx;
		}
		if (vcRenderTextureStageStates(46) != ebp)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(46) = ebp;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(46) = ebp;
		}
		if (vcRenderTextureStageStates(47) != edx)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(47) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(47) = edx;
		}
		t2 = MEM32(vc_water + 0x11Cu);
		second_mode_left = t2 - 1u;
		if (t2 == 1u)
		{
			eax = 7u;
			if (vcRenderTextureStageStates(44) != eax)
			{
				d3_d_dirty_flags_3 = D3D__DirtyFlags | esi;
				vcRenderTextureStageStates(44) = eax;
				D3D__DirtyFlags = d3_d_dirty_flags_3;
				D3D__TextureState(44) = eax;
			}
		}
		else
		{
			t3 = second_mode_left;
			second_mode_left = t3 - 1u;
			if (t3 == 1u)
			{
				if (vcRenderTextureStageStates(44) != ecx)
				{
					d3_d_dirty_flags = D3D__DirtyFlags | esi;
					vcRenderTextureStageStates(44) = ecx;
					D3D__DirtyFlags = d3_d_dirty_flags;
					D3D__TextureState(44) = ecx;
				}
			}
			else if (second_mode_left == 1u)
			{
				eax = 5u;
				if (vcRenderTextureStageStates(44) != eax)
				{
					d3_d_dirty_flags_3 = D3D__DirtyFlags | esi;
					vcRenderTextureStageStates(44) = eax;
					D3D__DirtyFlags = d3_d_dirty_flags_3;
					D3D__TextureState(44) = eax;
				}
			}
		}
		if (vcRenderTextureStageStates(50) != ebp)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(50) = ebp;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(50) = ebp;
		}
		if (vcRenderTextureStageStates(51) != edx)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(51) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(51) = edx;
		}
		if (vcRenderTextureStageStates(48) != ecx)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | esi;
			vcRenderTextureStageStates(48) = ecx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(48) = ecx;
		}
		if (vcRenderStates(59) != ebp)
		{
			vcRenderStates(59) = ebp;
			g_ecx = 0x40304u;
			g_edx = ebp;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00142A5Fu, 0);
		}
		edx = 0x302u;
		if (vcRenderStates(62) != 0x302u)
		{
			vcRenderStates(62) = edx;
			g_ecx = 0x40344u;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00142A7Du, 0);
		}
		edx = 0x303u;
		if (vcRenderStates(63) != 0x303u)
		{
			vcRenderStates(63) = edx;
			g_ecx = 0x40348u;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00142A9Bu, 0);
		}
	}
	esi = 0u;
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSetOrDefault(item_2);
	VertexStreamSourceSetCached(MEM32(vc_water + 0x128u), 0x20u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = esi;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00142AEAu, 1, esi);
	}
	if (vcRenderStates(93) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(93) = esi;
	}
	i = 0u;
	start_vertex = 0u;
	row_vertices = MEM32(vc_water + 0xE0u) * 2u + 2u;
	if (MEM32(vc_water + 0xE4u) != 0u)
	{
		do
		{
			x86_call(D3DDevice_DrawVertices, 0x00142B2Eu, 3, 6u, start_vertex, row_vertices);
			start_vertex = start_vertex + MEM32(vc_water + 0xE0u) * 2u + 2u;
			i++;
		} while (i < MEM32(vc_water + 0xE4u));
	}
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00142B61u, 1, eax);
	}
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterSetRippleParticles(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSetSecondarySceneObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = vcWater_Copy(ARG32(0), ARG32(1));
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
	WaterComputeSlopeNormals(ARG32(1));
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
