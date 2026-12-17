/**
 *    Name:        engine/vcMesh.c
 *    Description: the engine's vcMesh class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Multiplies the three floats at arg0 by the global color at 0x240C10, adds the three floats at
   arg0+0x24, stores the sum at arg1, and copies arg0's first three words to arg2. */
void MeshApplyColorScaleOffset(uint32_t material, uint32_t color, uint32_t base_color)
{
	uint32_t color_2 = 0, color_rgb = 0, vc_material = 0;

	vc_material = material;
	color_2 = color;
	MEMF(color_2) = (float)x87_round(x87_round((double)LevelAmbientColor(0) * (double)ColorRGB_red(vcMaterial_diffuse_VA(vc_material))) + (double)ColorRGB_red(vcMaterial_emissive_VA(vc_material)));
	MEMF(color_2 + 4u) = (float)x87_round(x87_round((double)LevelAmbientColor(1) * (double)ColorRGB_green(vcMaterial_diffuse_VA(vc_material))) + (double)ColorRGB_green(vcMaterial_emissive_VA(vc_material)));
	MEMF(color_2 + 8u) = (float)x87_round(x87_round((double)LevelAmbientColor(2) * (double)ColorRGB_blue(vcMaterial_diffuse_VA(vc_material))) + (double)ColorRGB_blue(vcMaterial_emissive_VA(vc_material)));
	color_rgb = base_color;
	ColorRGB_red(color_rgb) = ColorRGB_red(vcMaterial_diffuse_VA(vc_material));
	ColorRGB_green(color_rgb) = ColorRGB_green(vcMaterial_diffuse_VA(vc_material));
	ColorRGB_blue(color_rgb) = ColorRGB_blue(vcMaterial_diffuse_VA(vc_material));
}

/* Reads arg2 mesh records of 0x94 bytes each from the file, filling each record's fields through
   vcFileReadU32, vcFileReadU32s and FileReadTriples. */
void MeshReadData(uint32_t file, uint32_t meshes, uint32_t count)
{
	uint32_t file_2 = 0, ignored = 0, ignored_2 = 0, record = 0, record_tail = 0, records_left = 0;
	uint32_t t1 = 0;

	records_left = count;
	if ((int32_t)records_left <= 0)
		return;
	record = meshes;
	file_2 = file;
	record_tail = record + 0x40u;
	do
	{
		FileReadTriples(file_2, record, 3u, &ignored, &ignored_2);
		FileReadTriples(file_2, record_tail - 0x1Cu, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, record_tail - 0x10u);
		FileReadTriples(file_2, record_tail - 0xCu, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, record_tail);
		FileReadTriples(file_2, record_tail + 4u, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, record_tail + 0x10u);
		FileReadTriples(file_2, record_tail + 0x14u, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, record_tail + 0x20u);
		FileReadTriples(file_2, record_tail + 0x24u, 3u, &ignored, &ignored_2);
		vcFileReadU32s(file_2, record_tail + 0x48u, 3u);
		record += 0x94u;
		record_tail += 0x94u;
		t1 = records_left;
		records_left = t1 - 1u;
	} while (t1 != 1u);
}

/* Walks a mesh's triangle index list (MEM16 vertex indices), computes edge vectors and their dot/cross
   products against a ray, tests the intersection parameters against 0 and 1, and on a hit writes the
   distance, barycentric coordinates and a Vector3CrossProduct normal into the caller's output, using
   VectorScaleAdd. */
uint32_t MeshRayIntersect(uint32_t ray, uint32_t triangle_count, uint32_t vertices, uint32_t indices, uint32_t flags, uint32_t hit)
{
	uint32_t distance = 0, first_vertex_ptr = 0, frame = 0, hit_2 = 0, hit_flag = 0, ignored = 0, index_count = 0, index_ptr = 0, indices_end = 0, left_vector = 0, ray_2 = 0, ray_3 = 0, ray_direction = 0, right_vector = 0, second_vertex = 0, third_vertex = 0, vector3 = 0, vector_out = 0, vertices_2 = 0;
	uint32_t stack = 0;
	float stack_9C = 0;
	float distance_2 = 0;
	double f0 = 0, ignored64 = 0, x = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	MEM32(frame + 0x94u) = ray;
	MEM32(frame + 0x98u) = triangle_count;
	MEM32(frame + 0x9Cu) = vertices;
	MEM32(frame + 0xA0u) = indices;
	MEM32(frame + 0xA4u) = flags;
	MEM32(frame + 0xA8u) = hit;
	index_ptr = MEM32(frame + 0xA0u);
	index_count = MEM32(frame + 0x98u) * 3u;
	MEM32(frame + 0x80u) = MEM32(frame + 0xA4u) & 4u;
	distance_2 = MEMF(MEM32(frame + 0x94u) + 0x18u);
	indices_end = index_ptr + index_count * 2u;
	hit_2 = MEM32(frame + 0xA8u);
	hit_flag = 0u;
	MEM32(frame + 0x64u) = indices_end;
	MEM32(frame + 0x48u) = 0u;
	RayHit_distance(hit_2) = distance_2;
	if (index_ptr == indices_end)
	{
		g_esp = g_esp + 0xACu;
		return hit_flag;
	}
	MEM32(frame + 0x6Cu) = frame;
	MEM32(frame + 0x7Cu) = frame + 0xCu;
	MEM32(frame + 0x5Cu) = frame + 0xCu;
	MEM32(frame + 0x74u) = frame + 0x18u;
	MEM32(frame + 0x84u) = frame + 0x18u;
	MEM32(frame + 0x8Cu) = frame;
	MEM32(frame + 0x78u) = frame + 0x24u;
	vertices_2 = MEM32(frame + 0x9Cu);
	MEM32(frame + 0x88u) = frame;
	MEM32(frame + 0x70u) = frame + 0x24u;
	MEM32(frame + 0x68u) = frame + 0x30u;
	for (;;)
	{
		first_vertex_ptr = vertices_2 + MEM16(index_ptr) * 3u * 4u;
		second_vertex = vertices_2 + MEM16(index_ptr + 2u) * 3u * 4u;
		index_ptr += 4u;
		stack = first_vertex_ptr;
		third_vertex = vertices_2 + MEM16(index_ptr) * 3u * 4u;
		left_vector = second_vertex;
		first_vertex_ptr = stack;
		vector_out = MEM32(frame + 0x6Cu);
		y = x87_round((double)Vector3_y(left_vector) - (double)Vector3_y(first_vertex_ptr));
		t1 = x87_round((double)Vector3_z(left_vector) - (double)Vector3_z(first_vertex_ptr));
		Vector3_x(vector_out) = (float)x87_round((double)Vector3_x(left_vector) - (double)Vector3_x(first_vertex_ptr));
		Vector3_y(vector_out) = (float)y;
		Vector3_z(vector_out) = (float)t1;
		left_vector = third_vertex;
		first_vertex_ptr = stack;
		vector_out = MEM32(frame + 0x7Cu);
		y = x87_round((double)Vector3_y(left_vector) - (double)Vector3_y(first_vertex_ptr));
		t2 = x87_round((double)Vector3_z(left_vector) - (double)Vector3_z(first_vertex_ptr));
		Vector3_x(vector_out) = (float)x87_round((double)Vector3_x(left_vector) - (double)Vector3_x(first_vertex_ptr));
		Vector3_y(vector_out) = (float)y;
		Vector3_z(vector_out) = (float)t2;
		ray_direction = MEM32(frame + 0x94u) + 0xCu;
		left_vector = ray_direction;
		right_vector = MEM32(frame + 0x5Cu);
		vector_out = MEM32(frame + 0x74u);
		x = x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_z(right_vector)) - x87_round((double)Vector3_z(left_vector) * (double)Vector3_y(right_vector)));
		y = x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_x(right_vector)) - x87_round((double)Vector3_x(left_vector) * (double)Vector3_z(right_vector)));
		Vector3_z(vector_out) = (float)x87_round(x87_round((double)Vector3_x(left_vector) * (double)Vector3_y(right_vector)) - x87_round((double)Vector3_y(left_vector) * (double)Vector3_x(right_vector)));
		Vector3_y(vector_out) = (float)y;
		Vector3_x(vector_out) = (float)x;
		left_vector = MEM32(frame + 0x8Cu);
		right_vector = MEM32(frame + 0x84u);
		MEMF(frame + 0x3Cu) = (float)x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_z(right_vector)) + x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_y(right_vector)) + x87_round((double)Vector3_x(left_vector) * (double)Vector3_x(right_vector))));
		ray_3 = MEM32(frame + 0x94u);
		first_vertex_ptr = stack;
		vector_out = MEM32(frame + 0x78u);
		y = x87_round((double)Ray_origin(ray_3)[1] - (double)Vector3_y(first_vertex_ptr));
		t3 = x87_round((double)Ray_origin(ray_3)[2] - (double)Vector3_z(first_vertex_ptr));
		Vector3_x(vector_out) = (float)x87_round((double)Ray_origin(ray_3)[0] - (double)Vector3_x(first_vertex_ptr));
		Vector3_y(vector_out) = (float)y;
		Vector3_z(vector_out) = (float)t3;
		left_vector = MEM32(frame + 0x70u);
		right_vector = MEM32(frame + 0x88u);
		vector_out = MEM32(frame + 0x68u);
		x = x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_z(right_vector)) - x87_round((double)Vector3_z(left_vector) * (double)Vector3_y(right_vector)));
		y = x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_x(right_vector)) - x87_round((double)Vector3_x(left_vector) * (double)Vector3_z(right_vector)));
		Vector3_z(vector_out) = (float)x87_round(x87_round((double)Vector3_x(left_vector) * (double)Vector3_y(right_vector)) - x87_round((double)Vector3_y(left_vector) * (double)Vector3_x(right_vector)));
		Vector3_y(vector_out) = (float)y;
		Vector3_x(vector_out) = (float)x;
		index_ptr += 2u;
		if (!(FLOAT_AT(frame + 0x3Cu) > 0.0001f))
		{
			if (MEM32(frame + 0x80u) == 0u || !(FLOAT_AT(frame + 0x3Cu) < -0.0001f))
			{
				if (index_ptr == MEM32(frame + 0x64u))
					break;
				continue;
			}
			left_vector = frame + 0x24u;
			right_vector = frame + 0x18u;
			MEMF(frame + 0x40u) = (float)x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_z(right_vector)) + x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_y(right_vector)) + x87_round((double)Vector3_x(left_vector) * (double)Vector3_x(right_vector))));
			f0 = FLOAT_AT(frame + 0x40u);
			MEM32(frame + 0x58u) = MEM32(frame + 0x40u);
			if (f0 > 0.0f || FLOAT_AT(frame + 0x40u) < FLOAT_AT(frame + 0x3Cu))
			{
				if (index_ptr == MEM32(frame + 0x64u))
					break;
				continue;
			}
			left_vector = ray_direction;
			right_vector = frame + 0x30u;
			MEMF(frame + 0x4Cu) = (float)x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_z(right_vector)) + x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_y(right_vector)) + x87_round((double)Vector3_x(left_vector) * (double)Vector3_x(right_vector))));
			f0 = FLOAT_AT(frame + 0x4Cu);
			MEM32(frame + 0x54u) = MEM32(frame + 0x4Cu);
			if (f0 > 0.0f || x87_round(FLOAT_AT(frame + 0x4Cu) + FLOAT_AT(frame + 0x40u)) < FLOAT_AT(frame + 0x3Cu))
			{
				if (index_ptr == MEM32(frame + 0x64u))
					break;
				continue;
			}
		}
		else
		{
			left_vector = frame + 0x24u;
			right_vector = frame + 0x18u;
			MEMF(frame + 0x44u) = (float)x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_z(right_vector)) + x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_y(right_vector)) + x87_round((double)Vector3_x(left_vector) * (double)Vector3_x(right_vector))));
			f0 = FLOAT_AT(frame + 0x44u);
			MEM32(frame + 0x58u) = MEM32(frame + 0x44u);
			if (f0 < 0.0f || FLOAT_AT(frame + 0x44u) > FLOAT_AT(frame + 0x3Cu))
			{
				if (index_ptr == MEM32(frame + 0x64u))
					break;
				continue;
			}
			left_vector = ray_direction;
			right_vector = frame + 0x30u;
			MEMF(frame + 0x50u) = (float)x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_z(right_vector)) + x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_y(right_vector)) + x87_round((double)Vector3_x(left_vector) * (double)Vector3_x(right_vector))));
			f0 = FLOAT_AT(frame + 0x50u);
			MEM32(frame + 0x54u) = MEM32(frame + 0x50u);
			if (f0 < 0.0f || x87_round(FLOAT_AT(frame + 0x50u) + FLOAT_AT(frame + 0x44u)) > FLOAT_AT(frame + 0x3Cu))
			{
				if (index_ptr == MEM32(frame + 0x64u))
					break;
				continue;
			}
		}
		stack_9C = (float)x87_round(1.0 / FLOAT_AT(frame + 0x3Cu));
		left_vector = frame + 0xCu;
		right_vector = frame + 0x30u;
		MEMF(frame + 0x60u) = (float)x87_round(x87_round((double)Vector3_z(left_vector) * (double)Vector3_z(right_vector)) + x87_round(x87_round((double)Vector3_y(left_vector) * (double)Vector3_y(right_vector)) + x87_round((double)Vector3_x(left_vector) * (double)Vector3_x(right_vector))));
		f0 = x87_round(FLOAT_AT(frame + 0x60u) * stack_9C);
		stack = float_to_bits((float)f0);
		if (f0 >= 0.0f && x87_float(stack) <= (double)RayHit_distance(hit_2))
		{
			distance = stack;
			vector3 = ray_direction;
			ray_2 = MEM32(frame + 0x94u);
			RayHit_u(hit_2) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x58u));
			RayHit_distance_BITS(hit_2) = distance;
			RayHit_v(hit_2) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x54u));
			MEM32(frame + 0x48u) = 1u;
			VectorScaleAdd(hit_2 + 4u, ray_2, vector3, distance);
			if ((MEM8(frame + 0xA4u) & 2u) != 0u)
				Vector3CrossProduct(hit_2 + 0x10u, frame, frame + 0xCu);
		}
		if (index_ptr == MEM32(frame + 0x64u))
			break;
	}
	hit_flag = MEM32(frame + 0x48u);
	if (hit_flag != 0u && (MEM8(frame + 0xA4u) & 2u) != 0u)
	{
		VectorNormalize(hit_2 + 0x10u, &ignored, &ignored64);
		hit_flag = MEM32(frame + 0x48u);
	}
	g_esp = g_esp + 0xACu;
	return hit_flag;
}

typedef volatile struct
{
	uint32_t at_0;
} MeshLockVertexBuffer_Locals;

/* Resolves the object through vcObjectCacheData and, when its vertex buffer is writable, locks it with
   VertexBufferLockSpace and VertexBufferLockVertex and records the lock in fields 0x13C and 0x140. */
void MeshLockVertexBuffer(uint32_t handle)
{
	MeshLockVertexBuffer_Locals *local = NULL;
	uint32_t cached_handle = 0, eax = 0, first_vertex = 0, frame = 0, model = 0, vc_class = 0, vc_mesh = 0, vc_mesh_2 = 0, vc_ref_object = 0, vc_ref_object_2 = 0, vc_ref_object_handle = 0, vertex = 0, vertex_count = 0, vertices = 0, vertices_2 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (MeshLockVertexBuffer_Locals *)XBOX_PTR(frame);
	local->at_0 = handle;
	vc_ref_object_handle = local->at_0;
	cached_handle = vcObjectCacheHandle;
	if (vc_ref_object_handle != cached_handle)
	{
		if (vc_ref_object_handle == 0u || (vc_ref_object_handle & ~0xFFFFFFu) != 0u)
		{
			vc_ref_object = vcObjectCacheData;
			vc_ref_object_2 = 0u;
		}
		else
		{
			cached_handle = vc_ref_object_handle;
			vc_class = vcClassByType(vc_ref_object_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_ref_object = MEM32((vc_ref_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_ref_object;
			vc_ref_object_2 = vc_ref_object;
		}
	}
	else
	{
		vc_ref_object = vcObjectCacheData;
		vc_ref_object_2 = vc_ref_object;
	}
	model = vcRefObject_model(vc_ref_object_2);
	if (model != cached_handle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 4u;
			return;
		}
		vcObjectCacheHandle = model;
		vc_mesh = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
		vcObjectCacheData = vc_mesh;
		vc_mesh_2 = vc_mesh;
	}
	else
		vc_mesh_2 = vc_ref_object;
	if (vc_mesh_2 == 0u)
	{
		g_esp = g_esp + 4u;
		return;
	}
	eax = 4u;
	if ((4u & ((uint8_t)vcMesh_format_flags(vc_mesh_2))) != 0u)
	{
		vcRefObject_vertex_buffer_set(vc_ref_object_2) = vcMesh_vertex_buffer_set(vc_mesh_2);
		vcRefObject_first_vertex(vc_ref_object_2) = vcMesh_first_vertex(vc_mesh_2);
		g_esp = g_esp + 4u;
		return;
	}
	if ((uint32_t)vcMesh_vertex_buffer_set(vc_mesh_2) == eax && (uint32_t)vcRefObject_vertex_buffer_set(vc_ref_object_2) == 0xFFFFFFFFu)
	{
		vertex_count = vcMesh_vertex_count(vc_mesh_2);
		vertices = VertexBufferLockSpace(3u, vertex_count, frame);
		vertices_2 = vertices;
		vertex = VertexBufferLockVertex(vcMesh_vertex_buffer_set(vc_mesh_2), vcMesh_first_vertex(vc_mesh_2));
		VertexArrayCopyToPositionColorUv(vertex, vertices_2, vertex_count);
		DoNothing();
		DoNothing();
		first_vertex = local->at_0;
		vcRefObject_vertex_buffer_set(vc_ref_object_2) = 3;
		vcRefObject_first_vertex(vc_ref_object_2) = first_vertex;
	}
	g_esp = g_esp + 4u;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[2];
	uint8_t gap_14[12];
	union { uint32_t u; float f; } at_20;
	uint32_t at_24[7];
	uint32_t at_40[3];
	uint8_t gap_4C[12];
	uint32_t at_58[3];
	uint32_t at_64;
	uint32_t texture_element;
	uint32_t position_element;
	uint32_t color;
	uint32_t lights;
	uint32_t at_78;
} MeshWriteVertexColors_Locals;

/* Walks the objects of a mesh and for each vertex writes a packed RGBA color built from float channels
   scaled by 255, transforming the vertex data through MeshApplyColorScaleOffset and
   LightListComputeColor. */
void MeshWriteVertexColors(uint32_t handle, uint32_t light_list, uint32_t light_count)
{
	MeshWriteVertexColors_Locals *local = NULL;
	uint16_t material_flags = 0;
	uint32_t cached_handle = 0, color = 0, copy_out = 0, entry_ptr = 0, first_vertex = 0, frame = 0, index_ranges = 0, lights = 0, lights_end = 0, lod_count = 0, lod_count_2 = 0, lod_range_count = 0, material = 0, mesh_buffer_set = 0, model = 0, next_lod = 0, object_data = 0, position_element = 0, range = 0, range_index = 0, range_offset = 0, range_vertex_count = 0, ref_object = 0, texture_element = 0, vc_class = 0, vc_mesh = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vc_ref_object_handle = 0, vertex = 0, vertex_buffer_set = 0, vertex_in = 0, vertex_out = 0, vertex_out_base = 0, vertices_left = 0;
	uint32_t object_data_2 = 0, ref_object_2 = 0, stack = 0, light_count_2 = 0, light_list_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	local = (MeshWriteVertexColors_Locals *)XBOX_PTR(frame);
	light_list_2 = light_list;
	light_count_2 = light_count;
	vc_ref_object_handle = handle;
	cached_handle = vcObjectCacheHandle;
	if (vc_ref_object_handle != cached_handle)
	{
		if (vc_ref_object_handle == 0u || (vc_ref_object_handle & ~0xFFFFFFu) != 0u)
		{
			object_data = vcObjectCacheData;
			ref_object_2 = 0u;
		}
		else
		{
			vc_class = vcClassByType(vc_ref_object_handle >> 16);
			cached_handle = vc_ref_object_handle;
			vcObjectCacheHandle = cached_handle;
			object_data = MEM32((vc_ref_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = object_data;
			ref_object_2 = object_data;
		}
	}
	else
	{
		object_data = vcObjectCacheData;
		ref_object_2 = object_data;
	}
	ref_object = ref_object_2;
	model = vcRefObject_model(ref_object);
	if (model != cached_handle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x7Cu;
			return;
		}
		vcObjectCacheHandle = model;
		vc_mesh = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
		vcObjectCacheData = vc_mesh;
		object_data_2 = vc_mesh;
		object_data = vc_mesh;
	}
	else
		object_data_2 = object_data;
	if (object_data == 0u || (MEM8(object_data + 0x68u) & 4u) != 0u)
	{
		g_esp = g_esp + 0x7Cu;
		return;
	}
	vertex_buffer_set = vcRefObject_vertex_buffer_set(ref_object);
	if (vertex_buffer_set == 0xFFFFFFFFu)
	{
		MeshLockVertexBuffer(vc_ref_object_handle);
		vertex_buffer_set = vcRefObject_vertex_buffer_set(ref_object);
		if (vertex_buffer_set == 0xFFFFFFFFu)
		{
			g_esp = g_esp + 0x7Cu;
			return;
		}
	}
	vertex = VertexBufferLockVertex(vertex_buffer_set, vcRefObject_first_vertex(ref_object));
	mesh_buffer_set = MEM32(object_data + 0x60u);
	local->at_24[3] = vertex;
	vertex = VertexBufferLockVertex(mesh_buffer_set, MEM32(object_data + 0x64u));
	local->at_24[1] = vertex;
	lod_count_2 = MEM32(object_data + 8u);
	local->at_24[2] = light_list_2 + light_count_2 * 4u;
	local->at_C[0] = 0u;
	if ((int32_t)lod_count_2 <= 0)
	{
		DoNothing();
		DoNothing();
		g_esp = g_esp + 0x7Cu;
		return;
	}
	do
	{
		lod_range_count = MEM32(object_data + 4u);
		range = 0u;
		local->at_24[0] = 0u;
		if ((int32_t)lod_range_count > 0)
		{
			local->at_C[1] = ref_object + 0xCu;
			for (;;)
			{
				range_index = vcRefObject_entry_count(ref_object) * local->at_C[0] + range;
				vc_object_cache_handle = MEM32(local->at_C[1]);
				if (vc_object_cache_handle != vcObjectCacheHandle)
				{
					if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					{
						lod_range_count = MEM32(object_data + 4u);
						ref_object = ref_object_2;
						entry_ptr = local->at_C[1] + 0x24u;
						range = local->at_24[0] + 1u;
						local->at_24[0] = range;
						local->at_C[1] = entry_ptr;
						if ((int32_t)range < (int32_t)lod_range_count)
							continue;
						break;
					}
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					material = vc_object_cache_data;
				}
				else
					material = vcObjectCacheData;
				if (material == 0u)
				{
					lod_range_count = MEM32(object_data + 4u);
					ref_object = ref_object_2;
					entry_ptr = local->at_C[1] + 0x24u;
					range = local->at_24[0] + 1u;
					local->at_24[0] = range;
					local->at_C[1] = entry_ptr;
					if ((int32_t)range < (int32_t)lod_range_count)
						continue;
					break;
				}
				material_flags = (uint16_t)vcMaterial_flags(material);
				if ((material_flags & 0x40u) != 0u && ((material_flags >> 8) & 4u) != 0u)
				{
					lod_range_count = MEM32(object_data + 4u);
					ref_object = ref_object_2;
					entry_ptr = local->at_C[1] + 0x24u;
					range = local->at_24[0] + 1u;
					local->at_24[0] = range;
					local->at_C[1] = entry_ptr;
					if ((int32_t)range < (int32_t)lod_range_count)
						continue;
					break;
				}
				MeshApplyColorScaleOffset(material, frame + 0x14u, frame);
				index_ranges = MEM32(object_data + 0x7Cu);
				range_offset = range_index * 3u;
				range_vertex_count = MEM32(index_ranges + range_offset * 8u + 0xCu);
				first_vertex = MEM32(index_ranges + range_offset * 8u);
				vertex_out_base = local->at_24[3];
				local->at_20.f = vcMaterial_alpha(material);
				vertex_out = vertex_out_base + first_vertex * 3u * 8u;
				vertex_in = (first_vertex << 5) + local->at_24[1];
				if ((((uint8_t)vcMaterial_flags(material)) & 0x40u) == 0u)
				{
					if ((int32_t)range_vertex_count > 0)
					{
						stack = range_vertex_count;
						do
						{
							x86_rep_movs32(frame + 0x40u, vertex_in, 8u);
							texture_element = local->at_40[1];
							position_element = local->at_40[2];
							local->at_64 = local->at_40[0];
							lights_end = local->at_24[2];
							local->texture_element = texture_element;
							local->position_element = position_element;
							color = LightListComputeColor(frame + 0x40u, frame + 0x4Cu, frame + 0x14u, frame, local->at_20.u, light_list_2, lights_end);
							lights = local->at_58[0];
							local->color = color;
							local->at_78 = local->at_58[1];
							copy_out = vertex_out;
							t1 = stack;
							local->lights = lights;
							vertex_out += 0x18u;
							vertex_in += 0x20u;
							x86_rep_movs32(copy_out, frame + 0x64u, 6u);
							stack = t1 - 1u;
						} while (t1 != 1u);
					}
				}
				else
				{
					Vector3Copy(frame, material);
					local->at_24[5] = x87_fist((float)x87_round(x87_float(local->at_20.u) * 255.0), 0x20u);
					local->at_24[6] = x87_fist((float)x87_round((double)local->at_0[0] * 255.0), 0x20u);
					local->at_24[4] = x87_fist((float)x87_round((double)local->at_0[1] * 255.0), 0x20u);
					local->at_58[2] = x87_fist((float)x87_round((double)local->at_0[2] * 255.0), 0x20u);
					color = (((((local->at_24[5] << 8) + local->at_24[6]) << 8) + local->at_24[4]) << 8) + local->at_58[2];
					if ((int32_t)range_vertex_count > 0)
					{
						vertices_left = range_vertex_count;
						do
						{
							x86_rep_movs32(frame + 0x64u, vertex_out, 6u);
							copy_out = vertex_out;
							t2 = vertices_left;
							vertices_left = t2 - 1u;
							local->color = color;
							vertex_out += 0x18u;
							x86_rep_movs32(copy_out, frame + 0x64u, 6u);
						} while (t2 != 1u);
					}
				}
				object_data = object_data_2;
				lod_range_count = MEM32(object_data + 4u);
				ref_object = ref_object_2;
				entry_ptr = local->at_C[1] + 0x24u;
				range = local->at_24[0] + 1u;
				local->at_24[0] = range;
				local->at_C[1] = entry_ptr;
				if ((int32_t)range < (int32_t)lod_range_count)
					continue;
				break;
			}
		}
		lod_count = MEM32(object_data + 8u);
		next_lod = local->at_C[0] + 1u;
		local->at_C[0] = next_lod;
	} while ((int32_t)next_lod < (int32_t)lod_count);
	DoNothing();
	DoNothing();
	g_esp = g_esp + 0x7Cu;
}

/* Resolves the object and sets texture stage states and the texture factor from arg0, using
   vcRenderTextureStageStates, vcRenderStates and D3DDevice_SetRenderState_TextureFactor. */
void MeshSetTextureFactor(uint32_t vc_object_cache_handle, uint32_t alpha)
{
	uint16_t flags = 0;
	uint32_t d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, d3_d_dirty_flags_3 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, factor = 0, ignored = 0, render_state_stack_index = 0, saved_alpha_arg1 = 0, saved_alpha_arg2 = 0, saved_alpha_arg2_2 = 0, saved_alpha_op = 0, saved_alpha_op_2 = 0, saved_color_arg2 = 0, saved_color_op = 0, state_slot = 0, texture_stage_state_stack_offset = 0, value = 0, value_2 = 0, value_3 = 0, value_4 = 0, vc_material = 0, vc_material_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	ebx = 0u;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == ebx || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			vc_material = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_material_2 = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_material_2;
			vc_material = vc_material_2;
		}
	}
	else
		vc_material = vcObjectCacheData;
	flags = (uint16_t)vcMaterial_flags(vc_material);
	f0 = x87_round(x87_float(alpha) * 255.0);
	if ((flags & 0x40u) == 0u || ((flags >> 8) & 4u) != 0u)
	{
		saved_alpha_arg1 = vcRenderTextureStageStates(50);
		saved_alpha_op_2 = vcRenderTextureStageStates(48);
		state_slot = vcTextureStageStateStackTop + 1u;
		texture_stage_state_stack_offset = (state_slot * 3u) << 2;
		esi = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x12u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_alpha_arg1;
		state_slot++;
		texture_stage_state_stack_offset = (state_slot * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x13u;
		value = vcRenderStates(148);
		saved_alpha_arg2_2 = vcRenderTextureStageStates(51);
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_alpha_arg2_2;
		state_slot++;
		texture_stage_state_stack_offset = (state_slot * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x10u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_alpha_op_2;
		saved_color_arg2 = vcRenderTextureStageStates(47);
		state_slot++;
		texture_stage_state_stack_offset = (state_slot * 3u) << 2;
		state_slot++;
		vcTextureStageStateStackTop = state_slot;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		state_slot = (state_slot * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0xFu;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_color_arg2;
		saved_color_op = vcRenderTextureStageStates(44);
		value_2 = vcRenderStates(59);
		MEM32(state_slot + TextureStageStateStack_VA) = 1u;
		MEM32(state_slot + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0xCu;
		MEM32(state_slot + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_color_op;
		render_state_stack_index = vcRenderStateStackTop + 1u;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x94u;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value;
		render_state_stack_index++;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x3Bu;
		vcRenderStateStackTop = render_state_stack_index;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_2;
		edx = 3u;
		factor = (x87_ftol(f0) << 24) | (value & 0xFFFFFFu);
		t1 = saved_alpha_arg1;
		edi = 0x800u;
		if (t1 != 3u)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(50) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(50) = edx;
		}
		if (saved_alpha_arg2_2 != esi)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(51) = esi;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(51) = esi;
		}
		ecx = 4u;
		if (vcRenderTextureStageStates(48) != 4u)
		{
			d3_d_dirty_flags_3 = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(48) = ecx;
			D3D__DirtyFlags = d3_d_dirty_flags_3;
			D3D__TextureState(48) = ecx;
		}
		if (vcRenderTextureStageStates(47) != esi)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(47) = esi;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(47) = esi;
		}
		if (vcRenderTextureStageStates(44) != edx)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(44) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(44) = edx;
		}
		if (factor != value)
		{
			vcRenderStates(148) = factor;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00135982u, 1, factor);
		}
	}
	else
	{
		value_3 = vcRenderStates(148);
		value_4 = vcRenderStates(59);
		saved_alpha_arg2 = vcRenderTextureStageStates(19);
		render_state_stack_index = vcRenderStateStackTop + 1u;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x94u;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_3;
		render_state_stack_index++;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x3Bu;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_4;
		vcRenderStateStackTop = render_state_stack_index;
		state_slot = vcTextureStageStateStackTop + 1u;
		texture_stage_state_stack_offset = (state_slot * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = ebx;
		state_slot++;
		vcTextureStageStateStackTop = state_slot;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x13u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_alpha_arg2;
		state_slot = (state_slot * 3u) << 2;
		MEM32(state_slot + TextureStageStateStack_VA) = ebx;
		saved_alpha_op = vcRenderTextureStageStates(16);
		MEM32(state_slot + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x10u;
		MEM32(state_slot + TextureStageSave_value_VA(TextureStageStateStack_VA)) = saved_alpha_op;
		factor = (x87_ftol(x87_round(f0 * (double)vcMaterial_alpha(vc_material))) << 24) | (value_3 & 0xFFFFFFu);
		edx = 3u;
		if (saved_alpha_arg2 != 3u)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(19) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(19) = edx;
		}
		ecx = 4u;
		if (saved_alpha_op != 4u)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(16) = ecx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(16) = ecx;
		}
		if (factor != value_3)
		{
			vcRenderStates(148) = factor;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001357A8u, 1, factor);
		}
		esi = 1u;
	}
	if (vcRenderStates(59) == esi)
		return;
	vcRenderStates(59) = esi;
	g_ecx = 0x40304u;
	g_edx = esi;
	ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00000000u, 0);
}

/* The vcMesh class destroy: frees what it holds (vcMeshFreeResources), its sub-object list (+0x58) and
   its data records (+0x5C), then the mesh. */
uint32_t vcMesh_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t data_records = 0, freed = 0, vc_mesh = 0;

	vc_mesh = object;
	edx = vcMeshFreeResources(edx, vc_mesh);
	g_edx = edx;
	x86_call(crt_free, 0x0013FDB9u, 1, vcMesh_sub_objects(vc_mesh));
	data_records = vcMesh_data_records(vc_mesh);
	g_edx = data_records;
	x86_call(crt_free, 0x0013FDC2u, 1, data_records);
	data_records = g_edx;
	g_edx = data_records;
	x86_call(crt_free, 0x0013FDC8u, 1, vc_mesh);
	freed = g_eax;
	return freed;
}

/* The vcMesh size in bytes: 0xB8, 0x80 for each sub-object (+0x10), 0x94 for each data record (+0x14)
   and the size of the mesh data (MeshGetDataSize). */
uint32_t vcMesh_GetSize(uint32_t object)
{
	uint32_t data_count = 0, data_size = 0, record_size = 0, sub_object_count = 0, vc_mesh = 0;

	vc_mesh = object;
	sub_object_count = vcMesh_sub_object_count(vc_mesh);
	record_size = 0xB8u;
	if (sub_object_count != 0u)
		record_size += sub_object_count << 7;
	data_count = vcMesh_data_count(vc_mesh);
	if (data_count != 0u)
		record_size += data_count * 0x94u;
	data_size = MeshGetDataSize(vc_mesh);
	data_size += record_size;
	return data_size;
}

/* Reads arg2 records of 0x80 bytes from file arg0 into arg1, using vcFileReadBytes for the first 0x20
   bytes and vcFileReadU32 for two fields, then calls FileReadBox and FileReadU32Block on each record. */
uint32_t MeshReadSubObjectList(uint32_t edx, uint32_t file, uint32_t records, uint32_t count)
{
	uint32_t file_2 = 0, record_tail = 0, records_left = 0;
	uint32_t t1 = 0;

	records_left = count;
	if ((int32_t)records_left <= 0)
		return edx;
	file_2 = file;
	record_tail = records + 0x24u;
	do
	{
		vcFileReadBytes(file_2, record_tail - 0x24u, 0x20u);
		vcFileReadU32(file_2, record_tail - 4u);
		vcFileReadU32(file_2, record_tail);
		FileReadBox(file_2, record_tail + 4u);
		edx = FileReadU32Block(file_2, record_tail + 0x1Cu);
		record_tail += 0x80u;
		t1 = records_left;
		records_left = t1 - 1u;
	} while (t1 != 1u);
	return edx;
}

/* The vcMesh class load: hands back 0 for a file older than version 0x12; otherwise reads its counts,
   its two boxes (FileReadBox), its sub-objects (MeshReadSubObjectList) and its data records
   (MeshReadData), then its chunk. Hands back 1. */
uint32_t vcMesh_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t count = 0, data_count = 0, data_count_ptr = 0, data_records = 0, edx = 0, file_2 = 0, result = 0, sub_object_count = 0, sub_object_count_ptr = 0, sub_objects = 0, vc_mesh = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	if (version < 0x12u)
	{
		result = 0u;
		return result;
	}
	file_2 = file;
	vc_mesh = object;
	vcFileReadU32(file_2, vc_mesh);
	vcFileReadU32(file_2, vc_mesh + 4u);
	vcFileReadU32(file_2, vc_mesh + 8u);
	vcFileReadU32(file_2, vc_mesh + 0xCu);
	sub_object_count_ptr = vc_mesh + 0x10u;
	vcFileReadU32(file_2, sub_object_count_ptr);
	data_count_ptr = vc_mesh + 0x14u;
	vcFileReadU32(file_2, data_count_ptr);
	vcFileReadU32s(file_2, vc_mesh + 0x18u, 4u);
	FileReadBox(file_2, vc_mesh + 0x28u);
	edx = FileReadBox(file_2, vc_mesh + 0x40u);
	sub_object_count = MEM32(sub_object_count_ptr);
	if ((int32_t)sub_object_count > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF06u, 2, sub_object_count, 0x80u);
		sub_objects = g_eax;
		edx = g_edx;
		count = MEM32(sub_object_count_ptr);
		vcMesh_sub_objects(vc_mesh) = sub_objects;
		edx = MeshReadSubObjectList(edx, file_2, sub_objects, count);
	}
	data_count = MEM32(data_count_ptr);
	if ((int32_t)data_count > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF28u, 2, data_count, 0x94u);
		data_records = g_eax;
		count = MEM32(data_count_ptr);
		vcMesh_data_records(vc_mesh) = data_records;
		MeshReadData(file_2, data_records, count);
	}
	vcObjectLoadChunk(file_2, handle_2);
	result = 1u;
	return result;
}

/* The vcMesh class create: a zeroed mesh of 0xB8 bytes with its two boxes (+0x28 and +0x40) empty
   (FLT_MAX for the minimum, -FLT_MAX for the maximum). */
uint32_t vcMesh_Create(uint32_t edx)
{
	uint32_t vc_mesh = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013FF6Cu, 2, 1u, 0xB8u);
	vc_mesh = g_eax;
	LevelBox_min_x(vcMesh_bounds_VA(vc_mesh)) = 3.4028235e+38f;
	LevelBox_min_y(vcMesh_bounds_VA(vc_mesh)) = 3.4028235e+38f;
	LevelBox_min_z(vcMesh_bounds_VA(vc_mesh)) = 3.4028235e+38f;
	LevelBox_max_x(vcMesh_bounds_VA(vc_mesh)) = -3.4028235e+38f;
	LevelBox_max_y(vcMesh_bounds_VA(vc_mesh)) = -3.4028235e+38f;
	LevelBox_max_z(vcMesh_bounds_VA(vc_mesh)) = -3.4028235e+38f;
	LevelBox_min_x(vcMesh_hit_bounds_VA(vc_mesh)) = 3.4028235e+38f;
	LevelBox_min_y(vcMesh_hit_bounds_VA(vc_mesh)) = 3.4028235e+38f;
	LevelBox_min_z(vcMesh_hit_bounds_VA(vc_mesh)) = 3.4028235e+38f;
	LevelBox_max_x(vcMesh_hit_bounds_VA(vc_mesh)) = -3.4028235e+38f;
	LevelBox_max_y(vcMesh_hit_bounds_VA(vc_mesh)) = -3.4028235e+38f;
	LevelBox_max_z(vcMesh_hit_bounds_VA(vc_mesh)) = -3.4028235e+38f;
	return vc_mesh;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t name_head;
	uint16_t name_tail;
	uint8_t at_A;
	uint8_t gap_B[25];
	uint32_t at_24[2];
	uint32_t version;
	uint32_t at_30[5];
	uint8_t gap_44[4];
	uint32_t at_48[2];
	uint8_t gap_50[4];
	uint32_t at_54;
} vcMesh_Register_Locals;

/* Registers the vcMesh class (type 6, file tag msh, room for 0x200 meshes, version 0x12, the chunk
   version vcMesh_GetChunkVersion hands back) with its callbacks and its chunk reader (vcMesh_LoadChunk). */
uint32_t vcMesh_Register(uint32_t edx)
{
	vcMesh_Register_Locals *local = NULL;
	uint16_t name_tail = 0;
	uint32_t frame = 0, name_head = 0, version = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (vcMesh_Register_Locals *)XBOX_PTR(frame);
	edx = (edx & ~0xFFu) | MEM8(VcMeshText_VA + 0x6u);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_head = MEM32(VcMeshText_VA);
	name_tail = MEM16(VcMeshText_VA + 0x4u);
	local->at_30[0] = 1u;
	local->at_30[3] = vcDefault_ReturnArg3_VA;
	local->at_54 = vcMesh_GetSize_VA;
	local->at_30[1] = vcMesh_Create_VA;
	local->at_48[1] = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcMesh_Destroy_VA;
	local->at_30[4] = vcMesh_Load_VA;
	local->at_0 = 6u;
	local->name_head = name_head;
	local->name_tail = name_tail;
	local->at_A = edx;
	local->at_24[0] = 0x68736Du;
	local->at_24[1] = 0x12u;
	version = vcMesh_GetChunkVersion();
	local->version = version;
	local->at_48[0] = vcMesh_LoadChunk_VA;
	vcRegisterClass(frame, 0x200u);
	g_esp = g_esp + 0x5Cu;
	return edx;
}

typedef volatile struct
{
	float at_0[3];
	float at_C[3];
	float at_18[3];
	float at_24[3];
} SkinMeshVertices_Locals;

/* Transforms a mesh's vertices by its bone matrices into two vertex buffers, blending each vertex by the
   bone weight from 1.0 - FLOAT_AT(bone + 0x3Cu) and writing the results through the index list at
   ebx+0xAC. */
void SkinMeshVertices(uint32_t multi_sub, uint32_t group_index, uint32_t level, uint32_t mesh)
{
	SkinMeshVertices_Locals *local = NULL;
	uint32_t blend_count = 0, blend_vertex = 0, bone_matrices = 0, bone_matrix = 0, first_range = 0, frame = 0, group_buffers_ptr = 0, i = 0, lod_range_count = 0, next_range = 0, normal_out = 0, normals = 0, output_offset = 0, position_out = 0, positions = 0, range_first_vertex = 0, remap_ptr = 0, rigid_count = 0, rigid_vertex = 0, skin_range = 0, vc_mesh = 0, vc_multi_sub_object = 0, vertex_in = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, group_buffers_ptr_2 = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, bone_matrices_2 = 0, skin_range_2 = 0, stack_1FFFFC = 0, bone_matrix_2 = 0;
	uint32_t t3 = 0, t8 = 0;
	double y = 0, t1 = 0, t2 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (SkinMeshVertices_Locals *)XBOX_PTR(frame);
	vc_multi_sub_object = multi_sub;
	bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	vc_mesh = mesh;
	group_buffers_ptr = group_index * 0x138u + vcMultiSubObject_groups(vc_multi_sub_object) + 0x130u;
	lod_range_count = vcMesh_lod_range_count(vc_mesh);
	first_range = lod_range_count * level;
	bone_matrices_2 = bone_matrices;
	skin_range = (first_range << 4) + vcMesh_skin_ranges(vc_mesh);
	group_buffers_ptr_2 = group_buffers_ptr;
	skin_range_2 = skin_range;
	stack_54 = vcMesh_index_ranges(vc_mesh) + first_range * 3u * 8u;
	stack_48 = 0u;
	if ((int32_t)lod_range_count <= 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	for (;;)
	{
		range_first_vertex = MEM32(stack_54);
		remap_ptr = vcMesh_vertex_remap(vc_mesh) + range_first_vertex * 4u;
		range_first_vertex = (range_first_vertex * 3u) << 2;
		rigid_vertex = ((uint32_t)MeshSkinRange_first_rigid(skin_range) << 5) + vcMesh_skin_vertices(vc_mesh);
		positions = MEM32(group_buffers_ptr) + range_first_vertex;
		normals = MEM32(group_buffers_ptr + 4u) + range_first_vertex;
		rigid_count = MeshSkinRange_rigid_count(skin_range);
		stack_1FFFFC = rigid_vertex;
		if ((int32_t)rigid_count > 0)
		{
			stack_4C = frame;
			stack_40 = frame + 0xCu;
			stack_50 = rigid_count;
			do
			{
				bone_matrix_2 = ((uint32_t)MeshSkinVertex_bone(rigid_vertex) << 6) + bone_matrices_2;
				position_out = stack_4C;
				bone_matrix = bone_matrix_2;
				vertex_in = stack_1FFFFC;
				y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix)) + (double)Matrix4x4_translation_y(bone_matrix))));
				t1 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix)) + (double)Matrix4x4_translation_z(bone_matrix))));
				Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix)) + (double)Matrix4x4_translation_x(bone_matrix))));
				Vector3_y(position_out) = (float)y;
				Vector3_z(position_out) = (float)t1;
				normal_out = stack_40;
				bone_matrix = bone_matrix_2;
				vertex_in = rigid_vertex + 0xCu;
				y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix))));
				t2 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix))));
				Vector3_x(normal_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix))));
				Vector3_y(normal_out) = (float)y;
				Vector3_z(normal_out) = (float)t2;
				i = 0u;
				if (MeshSkinVertex_copy_count(rigid_vertex) > 0)
				{
					do
					{
						output_offset = (MEM32(remap_ptr) * 3u) << 2;
						MEMF(output_offset + positions) = (float)(double)local->at_0[0];
						remap_ptr += 4u;
						MEMF(output_offset + positions + 4u) = (float)(double)local->at_0[1];
						MEMF(output_offset + positions + 8u) = (float)(double)local->at_0[2];
						MEMF(output_offset + normals) = (float)(double)local->at_C[0];
						MEMF(output_offset + normals + 4u) = (float)(double)local->at_C[1];
						MEMF(output_offset + normals + 8u) = (float)(double)local->at_C[2];
						i++;
					} while ((int32_t)i < MeshSkinVertex_copy_count(rigid_vertex));
				}
				t3 = stack_50;
				rigid_vertex += 0x20u;
				stack_1FFFFC = rigid_vertex;
				stack_50 = t3 - 1u;
			} while (t3 != 1u);
			vc_mesh = mesh;
			skin_range = skin_range_2;
		}
		blend_count = MeshSkinRange_blend_count(skin_range);
		blend_vertex = ((uint32_t)MeshSkinRange_first_blend(skin_range) << 6) + vcMesh_blend_vertices(vc_mesh);
		if ((int32_t)blend_count > 0)
		{
			stack_40 = frame;
			stack_3C = frame + 0xCu;
			stack_38 = frame + 0x18u;
			stack = frame + 0x24u;
			stack_4C = blend_count;
			do
			{
				stack_1FFFFC = float_to_bits((float)x87_round(1.0 - (double)MeshBlendVertex_weight(blend_vertex)));
				bone_matrix_2 = ((uint32_t)MeshBlendVertex_bone(blend_vertex) << 6) + bone_matrices_2;
				position_out = stack_40;
				bone_matrix = bone_matrix_2;
				vertex_in = blend_vertex;
				y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix)) + (double)Matrix4x4_translation_y(bone_matrix))));
				t4 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix)) + (double)Matrix4x4_translation_z(bone_matrix))));
				Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix)) + (double)Matrix4x4_translation_x(bone_matrix))));
				Vector3_y(position_out) = (float)y;
				Vector3_z(position_out) = (float)t4;
				position_out = stack_3C;
				bone_matrix = bone_matrix_2;
				vertex_in = blend_vertex + 0x18u;
				y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix))));
				t5 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix))));
				Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix))));
				Vector3_y(position_out) = (float)y;
				Vector3_z(position_out) = (float)t5;
				bone_matrix_2 = ((uint32_t)MeshBlendVertex_second_bone(blend_vertex) << 6) + bone_matrices_2;
				position_out = stack_38;
				bone_matrix = bone_matrix_2;
				vertex_in = blend_vertex + 0xCu;
				y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix)) + (double)Matrix4x4_translation_y(bone_matrix))));
				t6 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix)) + (double)Matrix4x4_translation_z(bone_matrix))));
				Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix)) + (double)Matrix4x4_translation_x(bone_matrix))));
				Vector3_y(position_out) = (float)y;
				Vector3_z(position_out) = (float)t6;
				position_out = stack;
				bone_matrix = bone_matrix_2;
				vertex_in = blend_vertex + 0x24u;
				y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix))));
				t7 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix))));
				Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix))));
				Vector3_y(position_out) = (float)y;
				Vector3_z(position_out) = (float)t7;
				i = 0u;
				local->at_0[0] = (float)x87_round(x87_round((double)local->at_18[0] * x87_float(stack_1FFFFC)) + x87_round((double)local->at_0[0] * (double)MeshBlendVertex_weight(blend_vertex)));
				local->at_0[1] = (float)x87_round(x87_round((double)local->at_0[1] * (double)MeshBlendVertex_weight(blend_vertex)) + x87_round((double)local->at_18[1] * x87_float(stack_1FFFFC)));
				local->at_0[2] = (float)x87_round(x87_round((double)local->at_0[2] * (double)MeshBlendVertex_weight(blend_vertex)) + x87_round((double)local->at_18[2] * x87_float(stack_1FFFFC)));
				local->at_C[0] = (float)x87_round(x87_round((double)local->at_24[0] * x87_float(stack_1FFFFC)) + x87_round((double)local->at_C[0] * (double)MeshBlendVertex_weight(blend_vertex)));
				local->at_C[1] = (float)x87_round(x87_round((double)local->at_C[1] * (double)MeshBlendVertex_weight(blend_vertex)) + x87_round((double)local->at_24[1] * x87_float(stack_1FFFFC)));
				local->at_C[2] = (float)x87_round(x87_round((double)local->at_C[2] * (double)MeshBlendVertex_weight(blend_vertex)) + x87_round((double)local->at_24[2] * x87_float(stack_1FFFFC)));
				if (MeshBlendVertex_copy_count(blend_vertex) > 0)
				{
					do
					{
						output_offset = (MEM32(remap_ptr) * 3u) << 2;
						MEMF(output_offset + positions) = (float)(double)local->at_0[0];
						remap_ptr += 4u;
						MEMF(output_offset + positions + 4u) = (float)(double)local->at_0[1];
						MEMF(output_offset + positions + 8u) = (float)(double)local->at_0[2];
						MEMF(output_offset + normals) = (float)(double)local->at_C[0];
						MEMF(output_offset + normals + 4u) = (float)(double)local->at_C[1];
						MEMF(output_offset + normals + 8u) = (float)(double)local->at_C[2];
						i++;
					} while ((int32_t)i < MeshBlendVertex_copy_count(blend_vertex));
				}
				t8 = stack_4C;
				blend_vertex += 0x40u;
				stack_4C = t8 - 1u;
			} while (t8 != 1u);
			vc_mesh = mesh;
			skin_range = skin_range_2;
		}
		next_range = stack_48 + 1u;
		skin_range += 0x10u;
		stack_48 = next_range;
		skin_range_2 = skin_range;
		stack_54 = stack_54 + 0x18u;
		if (vcMesh_lod_range_count(vc_mesh) <= (int32_t)next_range)
			break;
		group_buffers_ptr = group_buffers_ptr_2;
	}
	g_esp = g_esp + 0x30u;
}

typedef volatile struct
{
	uint32_t multi_sub_object;    /* vcMultiSubObject * */
	uint32_t at_4[3];
	uint32_t group_field_ptr;
	uint32_t range_offset;
	uint32_t next_group;
	uint32_t next_entry;
	uint32_t data_ptr;
	uint32_t sort_handle;
	uint32_t at_28;
	float at_2C[3];
	uint32_t at_38;
	float at_3C[3];
	uint32_t at_48;
	float at_4C[3];
	uint32_t at_58;
	float at_5C[3];
	uint32_t at_68;
} MeshDrawIndexed_Locals;

/* Resolves the object-cache entries at +0x40 and +0x44 of the object in esi_2, sets the transform matrix
   from the first and, unless bit 0 of the second's +0x38 byte is set (in which case it falls back to
   RenderCachedObjectGeometry), walks the 0x138-byte mesh entries at +0xC8/+0xCC and draws each one with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
uint32_t MeshDrawIndexed(uint32_t camera, uint32_t item)
{
	MeshDrawIndexed_Locals *local = NULL;
	uint32_t base_vertex = 0, cached_handle = 0, camera_2 = 0, colors = 0, colors_2 = 0, data_ptr = 0, draw_record = 0, draw_result = 0, entry_count = 0, entry_count_2 = 0, entry_ptr = 0, first_range = 0, frame = 0, group_count = 0, group_count_2 = 0, group_field_ptr = 0, has_vertex_colors = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_offset = 0, index_range = 0, lod_distance_ptr = 0, material_data = 0, mesh = 0, multi_sub_object = 0, next_entry = 0, next_group = 0, object = 0, part_offset = 0, range_first_index = 0, range_offset = 0, sort_handle = 0, texture_coordinate_ptr = 0, texture_coordinates = 0, texture_coordinates_2 = 0, vc_class = 0, vc_mesh = 0, vc_object_cache_data = 0, vertex_ptr = 0;
	uint32_t count = 0, more_lights = 0, lights = 0, item_2 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	local = (MeshDrawIndexed_Locals *)XBOX_PTR(frame);
	item_2 = item;
	cached_handle = vcObjectCacheHandle;
	draw_record = item;
	object = DrawRecord_object(draw_record);
	if (object != cached_handle)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
		{
			data_ptr = vcObjectCacheData;
			multi_sub_object = 0u;
		}
		else
		{
			cached_handle = object;
			vc_class = vcClassByType(object >> 16);
			vcObjectCacheHandle = cached_handle;
			data_ptr = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = data_ptr;
			multi_sub_object = data_ptr;
		}
	}
	else
	{
		data_ptr = vcObjectCacheData;
		multi_sub_object = data_ptr;
	}
	sort_handle = DrawRecord_sort_handle(draw_record);
	local->multi_sub_object = multi_sub_object;
	if (sort_handle != cached_handle)
	{
		if (sort_handle == 0u || (sort_handle & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0xACu;
			return data_ptr;
		}
		vcObjectCacheHandle = sort_handle;
		vc_object_cache_data = MEM32((sort_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(sort_handle >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		local->at_4[2] = vc_object_cache_data;
		data_ptr = vc_object_cache_data;
	}
	else
		local->at_4[2] = data_ptr;
	if (data_ptr == 0u)
	{
		g_esp = g_esp + 0xACu;
		return data_ptr;
	}
	if ((MEM8(data_ptr + 0x38u) & 1u) != 0u)
	{
		draw_result = RenderCachedObjectGeometry(camera, draw_record);
		g_esp = g_esp + 0xACu;
		return draw_result;
	}
	part_offset = DrawRecord_part(draw_record) * 9u;
	local->sort_handle = DrawRecord_sort_handle(draw_record);
	camera_2 = camera;
	RenderMaterialBind(multi_sub_object + part_offset * 4u + 0x47Cu, camera_2, &ignored, &ignored_2);
	local->at_2C[0] = vcSceneObject_rotation(multi_sub_object)[0];
	local->at_2C[1] = vcSceneObject_rotation(multi_sub_object)[3];
	local->at_2C[2] = vcSceneObject_rotation(multi_sub_object)[6];
	local->at_38 = 0u;
	local->at_3C[0] = vcSceneObject_rotation(multi_sub_object)[1];
	local->at_3C[1] = vcSceneObject_rotation(multi_sub_object)[4];
	local->at_3C[2] = vcSceneObject_rotation(multi_sub_object)[7];
	local->at_48 = 0u;
	local->at_4C[0] = vcSceneObject_rotation(multi_sub_object)[2];
	local->at_4C[1] = vcSceneObject_rotation(multi_sub_object)[5];
	local->at_4C[2] = vcSceneObject_rotation(multi_sub_object)[8];
	local->at_58 = 0u;
	local->at_5C[0] = Vector3_x(vcSceneObject_position_VA(multi_sub_object));
	local->at_5C[1] = Vector3_y(vcSceneObject_position_VA(multi_sub_object));
	local->at_5C[2] = Vector3_z(vcSceneObject_position_VA(multi_sub_object));
	local->at_68 = 0x3F800000u;
	group_count_2 = vcMultiSubObject_group_count(multi_sub_object);
	data_ptr = vcMultiSubObject_groups(multi_sub_object);
	local->data_ptr = data_ptr;
	local->next_group = 0u;
	if ((int32_t)group_count_2 <= 0)
	{
		g_esp = g_esp + 0xACu;
		return data_ptr;
	}
	group_field_ptr = data_ptr + 0x134u;
	local->group_field_ptr = group_field_ptr;
	do
	{
		mesh = MEM32(data_ptr);
		if (mesh != 0u && (MEM8(group_field_ptr - 0x128u) & 4u) == 0u)
		{
			vcObjectCacheResolve(&mesh, &ignored_3);
			vc_mesh = mesh;
			first_range = 0u;
			i = 0u;
			if (vcMesh_lod_count(vc_mesh) > 0)
			{
				lod_distance_ptr = vc_mesh + 0x18u;
				do
				{
					if (FLOAT_AT(lod_distance_ptr) < 0.0f || FLOAT_AT(lod_distance_ptr) > (double)DrawRecord_depth(item_2))
						break;
					first_range += vcMesh_lod_range_count(vc_mesh);
					i++;
					lod_distance_ptr += 4u;
				} while ((int32_t)i < vcMesh_lod_count(vc_mesh));
			}
			if ((int32_t)first_range < vcMesh_range_count(vc_mesh))
			{
				material_data = local->at_4[2];
				has_vertex_colors = ((uint8_t)vcMesh_format_flags(vc_mesh)) >> 2;
				local->at_28 = MEM32(group_field_ptr - 0x130u);
				has_vertex_colors &= 1u;
				if ((MEM8(material_data + 0x34u) & 0x40u) != 0u || has_vertex_colors != 0u)
				{
					count = 0u;
					more_lights = 0u;
					lights = 0u;
				}
				else
				{
					count = 3u;
					more_lights = multi_sub_object + 0xE4u;
					lights = multi_sub_object + 0xD8u;
				}
				LightEnableFromObjectLists(lights, more_lights, count);
				entry_count_2 = MEM32(group_field_ptr - 0x12Cu);
				local->next_entry = 0u;
				if ((int32_t)entry_count_2 > 0)
				{
					range_offset = (first_range * 3u) << 3;
					local->range_offset = range_offset;
					local->at_4[1] = group_field_ptr - 0x124u;
					do
					{
						if (local->sort_handle == MEM32(local->at_4[1]))
						{
							index_range = vcMesh_index_ranges(vc_mesh) + range_offset;
							if ((vcMesh_flags(vc_mesh) & 1u) == 0u)
								VertexBufferSetStream(vcMesh_vertex_buffer_set(vc_mesh));
							else
							{
								range_first_index = MeshIndexRange_first_vertex(index_range);
								texture_coordinates = vcMesh_texture_coordinates(vc_mesh);
								index_offset = (range_first_index * 3u) << 2;
								vertex_ptr = MEM32(group_field_ptr - 4u) + index_offset;
								local->at_4[0] = 0u;
								if (texture_coordinates != 0u)
									local->at_4[0] = texture_coordinates + range_first_index * 8u;
								colors = vcMesh_colors(vc_mesh);
								if (colors == 0u)
								{
									VertexBufferFillPositionNormalUv(MeshIndexRange_vertex_count(index_range), vertex_ptr, MEM32(group_field_ptr) + index_offset, local->at_4[0]);
									multi_sub_object = local->multi_sub_object;
								}
								else
								{
									VertexBufferFillPositionColorUv(MeshIndexRange_vertex_count(index_range), vertex_ptr, local->at_4[0], colors + range_first_index * 4u);
									multi_sub_object = local->multi_sub_object;
								}
							}
							if ((vcMesh_flags(vc_mesh) & 1u) == 0u)
							{
								MatrixMultiply4x4(frame + 0x6Cu, (local->at_28 << 6) + vcMultiSubObject_bone_matrices(multi_sub_object), frame + 0x2Cu);
								TransformSetOrDefault(frame + 0x6Cu);
							}
							else
								TransformSetOrDefault(frame + 0x2Cu);
							if ((vcMesh_flags(vc_mesh) & 1u) == 0u)
							{
								VertexBufferSetStream(vcMesh_vertex_buffer_set(vc_mesh));
								base_vertex = vcMesh_first_vertex(vc_mesh) + MeshIndexRange_first_vertex(index_range);
							}
							else
							{
								range_first_index = MeshIndexRange_first_vertex(index_range);
								vertex_ptr = MEM32(group_field_ptr - 4u);
								texture_coordinates_2 = vcMesh_texture_coordinates(vc_mesh);
								index_offset = (range_first_index * 3u) << 2;
								texture_coordinate_ptr = 0u;
								vertex_ptr += index_offset;
								if (texture_coordinates_2 != 0u)
									texture_coordinate_ptr = texture_coordinates_2 + range_first_index * 8u;
								colors_2 = vcMesh_colors(vc_mesh);
								if (colors_2 == 0u)
								{
									group_field_ptr = local->group_field_ptr;
									base_vertex = VertexBufferFillPositionNormalUv(MeshIndexRange_vertex_count(index_range), vertex_ptr, MEM32(group_field_ptr) + index_offset, texture_coordinate_ptr);
									multi_sub_object = local->multi_sub_object;
								}
								else
								{
									base_vertex = VertexBufferFillPositionColorUv(MeshIndexRange_vertex_count(index_range), vertex_ptr, texture_coordinate_ptr, colors_2 + range_first_index * 4u);
									multi_sub_object = local->multi_sub_object;
									group_field_ptr = local->group_field_ptr;
								}
							}
							x86_call(D3DDevice_SetIndices, 0x00141E86u, 2, 0u, base_vertex);
							x86_call(D3DDevice_DrawIndexedVertices, 0x00141E95u, 3, 5u, MeshIndexRange_index_count(index_range), MeshIndexRange_indices(index_range));
							range_offset = local->range_offset;
						}
						entry_count = MEM32(group_field_ptr - 0x12Cu);
						next_entry = local->next_entry + 1u;
						range_offset += 0x18u;
						entry_ptr = local->at_4[1] + 0x24u;
						local->next_entry = next_entry;
						local->range_offset = range_offset;
						local->at_4[1] = entry_ptr;
					} while ((int32_t)next_entry < (int32_t)entry_count);
				}
			}
		}
		group_count = vcMultiSubObject_group_count(multi_sub_object);
		next_group = local->next_group + 1u;
		data_ptr = local->data_ptr + 0x138u;
		group_field_ptr += 0x138u;
		local->next_group = next_group;
		local->data_ptr = data_ptr;
		local->group_field_ptr = group_field_ptr;
	} while ((int32_t)next_group < (int32_t)group_count);
	g_esp = g_esp + 0xACu;
	return data_ptr;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
	uint32_t spline;    /* vcSpline * */
	uint32_t at_10;
	uint32_t subdivisions;
	uint32_t at_18;
} MeshDrawBezierSurface_Locals;

/* Looks up the object and its linked object list, then calls LightEnableFromObjectLists,
   TextureStageBind, D3DDevice_SetIndices and TransformSetOrDefault, locks the vertex buffer with
   VertexBufferLockSpace, writes cubic-Bezier-interpolated vertices tinted with the object's color at
   0xC0..0xC8, and finishes with VertexBufferSetStream and D3DDevice_DrawVertices. */
uint32_t MeshDrawBezierSurface(uint32_t item)
{
	MeshDrawBezierSurface_Locals *local = NULL;
	uint32_t cached_handle = 0, color = 0, eax = 0, frame = 0, i = 0, item_2 = 0, next_point = 0, point_count = 0, point_flags_ptr = 0, point_offset = 0, points = 0, points_left = 0, spline = 0, spline_object = 0, step = 0, steps_left = 0, subdivisions = 0, subdivisions_2 = 0, unrolled_step = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vertex_count = 0, vertex_out = 0;
	float stack_1FFFFC = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (MeshDrawBezierSurface_Locals *)XBOX_PTR(frame);
	item_2 = item;
	vc_object_cache_handle = MEM32(item_2 + 0x40u);
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			spline_object = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			spline_object = vc_object_cache_data;
		}
	}
	else
		spline_object = vcObjectCacheData;
	subdivisions = vcSplineObjectGetSubdivisions();
	cached_handle = vcObjectCacheHandle;
	subdivisions_2 = subdivisions;
	eax = vcSplineObject_spline(spline_object);
	local->subdivisions = subdivisions_2;
	if (eax != cached_handle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			spline = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			spline = eax;
		}
	}
	else
		spline = vcObjectCacheData;
	t1 = vcSpline_node_count(spline);
	local->spline = spline;
	if ((int32_t)t1 > 0)
	{
		eax = vcSpline_segment_count(spline);
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		LightEnableFromObjectLists(0u, 0u, 0u);
		TextureStageBind(0u, 0u, 0u);
		x86_call(D3DDevice_SetIndices, 0x00142FF5u, 2, 0u, 0u);
		TransformSetOrDefault(item_2);
		local->at_18 = x87_fist(x87_float(0x437F0000u), 0x20u);
		local->at_10 = x87_fist((float)x87_round(FLOAT_AT(spline_object + 0xC0u) * 255.0), 0x20u);
		local->at_8 = x87_fist((float)x87_round(FLOAT_AT(spline_object + 0xC4u) * 255.0), 0x20u);
		local->at_4.u = x87_fist((float)x87_round(FLOAT_AT(spline_object + 0xC8u) * 255.0), 0x20u);
		color = (((((local->at_18 << 8) + local->at_10) << 8) + local->at_8) << 8) + local->at_4.u;
		points_left = vcSpline_segment_count(spline);
		vertex_count = 1u;
		local->at_18 = 1u;
		if ((int32_t)points_left > 0)
		{
			point_flags_ptr = vcSpline_nodes(spline) + 0x24u;
			do
			{
				if ((MEM8(point_flags_ptr) & 1u) != 0u)
					vertex_count += subdivisions_2;
				t2 = points_left;
				points_left = t2 - 1u;
				vertex_count++;
				point_flags_ptr += 0x2Cu;
			} while (t2 != 1u);
			local->at_18 = vertex_count;
		}
		vertex_out = VertexBufferLockSpace(2u, vertex_count, frame);
		MEMF(vertex_out) = Vector3_x(vcSplineNode_position_VA(vcSpline_nodes(spline)));
		MEMF(vertex_out + 4u) = Vector3_y(vcSplineNode_position_VA(vcSpline_nodes(spline)));
		MEMF(vertex_out + 8u) = Vector3_z(vcSplineNode_position_VA(vcSpline_nodes(spline)));
		MEM32(vertex_out + 0xCu) = color;
		point_count = vcSpline_segment_count(spline);
		point_offset = 0u;
		local->at_10 = 0u;
		local->at_4.f = (float)x87_round(1.0 / (double)(int32_t)(subdivisions_2 + 1u));
		vertex_out += 0x18u;
		if ((int32_t)point_count <= 0)
		{
			DoNothing();
			VertexBufferSetStream(2u);
			x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, 4u, local->at_0, vertex_count);
			eax = g_eax;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		do
		{
			points = vcSpline_nodes(spline);
			if (vcSpline_closed(spline) == 0u)
				next_point = points + point_offset + 0x2Cu;
			else
			{
				t3 = point_count - 1u;
				next_point = points;
				if (local->at_10 != t3)
					next_point = points + point_offset + 0x2Cu;
			}
			if ((MEM8(points + point_offset + 0x24u) & 1u) != 0u)
			{
				f0 = x87_float(local->at_4.u);
				local->at_8 = 0u;
				if ((int32_t)subdivisions_2 >= 4)
				{
					unrolled_step = 3u;
					do
					{
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						vertex_out += 0x18u;
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(vertex_out - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_x(vcSplineNode_position_VA(next_point))) + x87_round(f2 * (double)Vector3_x(points + point_offset))) + x87_round(stack_1FFFFC * (double)Vector3_x(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f3 * (double)Vector3_x(points + 0x18u + point_offset)));
						MEMF(vertex_out - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_y(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_y(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_y(points + point_offset))) + x87_round(f3 * (double)Vector3_y(points + 0x18u + point_offset)));
						f2 = x87_round(x87_round(x87_round(f4 * (double)Vector3_z(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_z(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_z(points + point_offset)));
						f3 = x87_round(f3 * (double)Vector3_z(points + 0x18u + point_offset));
						MEM32(vertex_out - 0xCu) = color;
						MEMF(vertex_out - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						vertex_out += 0x18u;
						MEMF(vertex_out - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_x(vcSplineNode_position_VA(next_point))) + x87_round(f2 * (double)Vector3_x(points + point_offset))) + x87_round(stack_1FFFFC * (double)Vector3_x(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f3 * (double)Vector3_x(points + 0x18u + point_offset)));
						MEMF(vertex_out - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_y(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_y(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_y(points + point_offset))) + x87_round(f3 * (double)Vector3_y(points + 0x18u + point_offset)));
						f2 = x87_round(x87_round(x87_round(f4 * (double)Vector3_z(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_z(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_z(points + point_offset)));
						f3 = x87_round(f3 * (double)Vector3_z(points + 0x18u + point_offset));
						MEM32(vertex_out - 0xCu) = color;
						MEMF(vertex_out - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(vertex_out) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_x(vcSplineNode_position_VA(next_point))) + x87_round(f2 * (double)Vector3_x(points + point_offset))) + x87_round(stack_1FFFFC * (double)Vector3_x(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f3 * (double)Vector3_x(points + 0x18u + point_offset)));
						MEMF(vertex_out + 4u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_y(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_y(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_y(points + point_offset))) + x87_round(f3 * (double)Vector3_y(points + 0x18u + point_offset)));
						f2 = x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_z(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_z(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_z(points + point_offset))) + x87_round(f3 * (double)Vector3_z(points + 0x18u + point_offset)));
						MEM32(vertex_out + 0xCu) = color;
						step = local->at_8;
						vertex_out += 0x18u;
						MEMF(vertex_out - 0x10u) = (float)f2;
						local->at_8 = step + 4u;
						subdivisions_2 = local->subdivisions;
						f0 = x87_round(f0 + x87_float(local->at_4.u));
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						unrolled_step += 4u;
						vertex_out += 0x18u;
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(vertex_out - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_x(vcSplineNode_position_VA(next_point))) + x87_round(f2 * (double)Vector3_x(points + point_offset))) + x87_round(stack_1FFFFC * (double)Vector3_x(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f3 * (double)Vector3_x(points + 0x18u + point_offset)));
						MEMF(vertex_out - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_y(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_y(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_y(points + point_offset))) + x87_round(f3 * (double)Vector3_y(points + 0x18u + point_offset)));
						f2 = x87_round(x87_round(x87_round(f4 * (double)Vector3_z(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_z(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_z(points + point_offset)));
						f3 = x87_round(f3 * (double)Vector3_z(points + 0x18u + point_offset));
						MEM32(vertex_out - 0xCu) = color;
						MEMF(vertex_out - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
					} while ((int32_t)unrolled_step < (int32_t)subdivisions_2);
				}
				if ((int32_t)local->at_8 < (int32_t)subdivisions_2)
				{
					steps_left = subdivisions_2 - local->at_8;
					do
					{
						t4 = steps_left;
						steps_left = t4 - 1u;
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						vertex_out += 0x18u;
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(vertex_out - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_x(vcSplineNode_position_VA(next_point))) + x87_round(f2 * (double)Vector3_x(points + point_offset))) + x87_round(stack_1FFFFC * (double)Vector3_x(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f3 * (double)Vector3_x(points + 0x18u + point_offset)));
						MEMF(vertex_out - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * (double)Vector3_y(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_y(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_y(points + point_offset))) + x87_round(f3 * (double)Vector3_y(points + 0x18u + point_offset)));
						f2 = x87_round(x87_round(x87_round(f4 * (double)Vector3_z(vcSplineNode_position_VA(next_point))) + x87_round(stack_1FFFFC * (double)Vector3_z(vcSplineNode_handle_in_VA(next_point)))) + x87_round(f2 * (double)Vector3_z(points + point_offset)));
						f3 = x87_round(f3 * (double)Vector3_z(points + 0x18u + point_offset));
						MEM32(vertex_out - 0xCu) = color;
						MEMF(vertex_out - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
					} while (t4 != 1u);
					subdivisions_2 = local->subdivisions;
				}
				spline = local->spline;
			}
			MEMF(vertex_out) = Vector3_x(vcSplineNode_position_VA(next_point));
			MEMF(vertex_out + 4u) = Vector3_y(vcSplineNode_position_VA(next_point));
			i = local->at_10;
			MEMF(vertex_out + 8u) = Vector3_z(vcSplineNode_position_VA(next_point));
			MEM32(vertex_out + 0xCu) = color;
			point_count = vcSpline_segment_count(spline);
			point_offset += 0x2Cu;
			i++;
			local->at_10 = i;
			vertex_out += 0x18u;
		} while ((int32_t)i < (int32_t)point_count);
		vertex_count = local->at_18;
		DoNothing();
		VertexBufferSetStream(2u);
		x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, 4u, local->at_0, vertex_count);
		eax = g_eax;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	g_esp = g_esp + 0x1Cu;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
	float at_C[3];
} MeshTransformSkinnedVertices_Locals;

/* Transforms vertex positions by the per-entry 3x4 matrices reached through arg0's tables at
   +0xA0/+0xA4/+0xAC, blending two transforms with the weight at +0x3C, and writes each 24-byte vertex
   (x, y, z and 0xFFFFFFFF) into the buffer at ebp_2, adding the count to the global vertex counter at
   0x23D39C. */
void MeshTransformSkinnedVertices(uint32_t range_index, uint32_t mesh, uint32_t bone_matrices, uint32_t vertices)
{
	MeshTransformSkinnedVertices_Locals *local = NULL;
	uint32_t blend_count = 0, blend_vertex = 0, bone_matrix = 0, frame = 0, i = 0, matrix4x4 = 0, mesh_vertex = 0, normal_out = 0, position_out = 0, remap_ptr = 0, rigid_count = 0, rigid_vertex = 0, skin_range = 0, vc_mesh = 0, vertex_in = 0, vertex_out = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0;
	float stack_200000 = 0;
	uint32_t t2 = 0, t5 = 0;
	double y = 0, t1 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (MeshTransformSkinnedVertices_Locals *)XBOX_PTR(frame);
	vc_mesh = mesh;
	mesh_vertex = vertices;
	skin_range = (range_index << 4) + vcMesh_skin_ranges(vc_mesh);
	remap_ptr = vcMesh_vertex_remap(vc_mesh) + MEM32(vcMesh_index_ranges(vc_mesh) + range_index * 3u * 8u) * 4u;
	rigid_count = MeshSkinRange_rigid_count(skin_range);
	rigid_vertex = ((uint32_t)MeshSkinRange_first_rigid(skin_range) << 5) + vcMesh_skin_vertices(vc_mesh);
	stack_2C = rigid_count;
	if ((int32_t)rigid_count > 0)
	{
		stack = frame;
		stack_24 = rigid_count;
		do
		{
			position_out = stack;
			bone_matrix = ((uint32_t)MeshSkinVertex_bone(rigid_vertex) << 6) + bone_matrices;
			vertex_in = rigid_vertex;
			y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix)) + (double)Matrix4x4_translation_y(bone_matrix))));
			t1 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix)) + (double)Matrix4x4_translation_z(bone_matrix))));
			Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix)) + (double)Matrix4x4_translation_x(bone_matrix))));
			Vector3_y(position_out) = (float)y;
			Vector3_z(position_out) = (float)t1;
			i = 0u;
			if (MeshSkinVertex_copy_count(rigid_vertex) > 0)
			{
				do
				{
					vertex_out = mesh_vertex + MEM32(remap_ptr) * 3u * 8u;
					Vector3_x(MeshVertex_position_VA(vertex_out)) = local->at_0[0];
					Vector3_y(MeshVertex_position_VA(vertex_out)) = local->at_0[1];
					Vector3_z(MeshVertex_position_VA(vertex_out)) = local->at_0[2];
					Vector3_x_BITS(MeshVertex_normal_VA(vertex_out)) = 0xFFFFFFFFu;
					remap_ptr += 4u;
					i++;
				} while ((int32_t)i < MeshSkinVertex_copy_count(rigid_vertex));
			}
			t2 = stack_24;
			rigid_vertex += 0x20u;
			stack_24 = t2 - 1u;
		} while (t2 != 1u);
		vc_mesh = mesh;
		rigid_count = stack_2C;
	}
	SkinnedVertexCount = SkinnedVertexCount + rigid_count;
	blend_count = MeshSkinRange_blend_count(skin_range);
	blend_vertex = ((uint32_t)MeshSkinRange_first_blend(skin_range) << 6) + vcMesh_blend_vertices(vc_mesh);
	stack_2C = blend_count;
	if ((int32_t)blend_count <= 0)
	{
		SkinnedVertexCount = SkinnedVertexCount + blend_count;
		g_esp = g_esp + 0x18u;
		return;
	}
	stack = frame;
	stack_1C = frame + 0xCu;
	stack_28 = blend_count;
	do
	{
		matrix4x4 = bone_matrices;
		stack_200000 = (float)x87_round(1.0 - (double)MeshBlendVertex_weight(blend_vertex));
		position_out = stack;
		bone_matrix = ((uint32_t)MeshBlendVertex_bone(blend_vertex) << 6) + matrix4x4;
		vertex_in = blend_vertex;
		y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix)) + (double)Matrix4x4_translation_y(bone_matrix))));
		t3 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix)) + (double)Matrix4x4_translation_z(bone_matrix))));
		Vector3_x(position_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix)) + (double)Matrix4x4_translation_x(bone_matrix))));
		Vector3_y(position_out) = (float)y;
		Vector3_z(position_out) = (float)t3;
		normal_out = stack_1C;
		bone_matrix = ((uint32_t)MeshBlendVertex_second_bone(blend_vertex) << 6) + matrix4x4;
		vertex_in = blend_vertex + 0xCu;
		y = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zy(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yy(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xy(bone_matrix)) + (double)Matrix4x4_translation_y(bone_matrix))));
		t4 = x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zz(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yz(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xz(bone_matrix)) + (double)Matrix4x4_translation_z(bone_matrix))));
		Vector3_x(normal_out) = (float)x87_round(x87_round((double)Vector3_z(vertex_in) * (double)Matrix4x4_zx(bone_matrix)) + x87_round(x87_round((double)Vector3_y(vertex_in) * (double)Matrix4x4_yx(bone_matrix)) + x87_round(x87_round((double)Vector3_x(vertex_in) * (double)Matrix4x4_xx(bone_matrix)) + (double)Matrix4x4_translation_x(bone_matrix))));
		Vector3_y(normal_out) = (float)y;
		Vector3_z(normal_out) = (float)t4;
		i = 0u;
		local->at_0[0] = (float)x87_round(x87_round((double)local->at_C[0] * stack_200000) + x87_round((double)local->at_0[0] * (double)MeshBlendVertex_weight(blend_vertex)));
		local->at_0[1] = (float)x87_round(x87_round((double)local->at_0[1] * (double)MeshBlendVertex_weight(blend_vertex)) + x87_round((double)local->at_C[1] * stack_200000));
		local->at_0[2] = (float)x87_round(x87_round((double)local->at_0[2] * (double)MeshBlendVertex_weight(blend_vertex)) + x87_round((double)local->at_C[2] * stack_200000));
		if (MeshBlendVertex_copy_count(blend_vertex) > 0)
		{
			do
			{
				vertex_out = mesh_vertex + MEM32(remap_ptr) * 3u * 8u;
				Vector3_x(MeshVertex_position_VA(vertex_out)) = local->at_0[0];
				Vector3_y(MeshVertex_position_VA(vertex_out)) = local->at_0[1];
				Vector3_z(MeshVertex_position_VA(vertex_out)) = local->at_0[2];
				Vector3_x_BITS(MeshVertex_normal_VA(vertex_out)) = 0xFFFFFFFFu;
				remap_ptr += 4u;
				i++;
			} while ((int32_t)i < MeshBlendVertex_copy_count(blend_vertex));
		}
		t5 = stack_28;
		blend_vertex += 0x40u;
		stack_28 = t5 - 1u;
	} while (t5 != 1u);
	blend_count = stack_2C;
	SkinnedVertexCount = SkinnedVertexCount + blend_count;
	g_esp = g_esp + 0x18u;
}

/* Uses the vcGameTime delta since the stored time at 0x4738 to advance each of four motion slots at
   0x4728, wrapping each by its frame count and calling MotionFileBuildBoneMatrices with the slot's
   object handle. */
void MotionFileUpdateFrames(uint32_t vc_physique_manager)
{
	uint32_t bone_matrices = 0, elapsed_ms = 0, files_left = 0, frame_ptr = 0, frames_update_time = 0, frames_update_time_2 = 0, vc_motion_files = 0, vc_object_cache_handle = 0;
	float stack = 0, stack_8 = 0, stack_C = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0;

	frames_update_time = vcGameTime;
	frames_update_time_2 = vcPhysiqueManager_frames_update_time(vc_physique_manager);
	if (frames_update_time <= frames_update_time_2)
		return;
	elapsed_ms = frames_update_time - frames_update_time_2;
	f0 = (double)(int32_t)elapsed_ms;
	if ((int32_t)elapsed_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	vcPhysiqueManager_frames_update_time(vc_physique_manager) = frames_update_time;
	bone_matrices = vc_physique_manager + 0x2728u;
	frame_ptr = vc_physique_manager + 0x4728u;
	stack_C = (float)x87_round(f0 * 0.001f);
	files_left = 4u;
	do
	{
		vc_object_cache_handle = MEM32(frame_ptr - 0x4418u);
		if (vc_object_cache_handle != 0u)
		{
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					vc_motion_files = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_motion_files = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_motion_files;
				}
			}
			else
				vc_motion_files = vcObjectCacheData;
			f0 = x87_round(x87_round(stack_C * FLOAT_AT(vc_motion_files + 8u)) + FLOAT_AT(frame_ptr));
			stack_8 = (float)f0;
			MEMF(frame_ptr) = (float)f0;
			f1 = (double)(int32_t)MEM32(vc_motion_files);
			stack = (float)f1;
			if (f1 <= f0)
				MEMF(frame_ptr) = (float)x87_CIfmod(0x1453B9u, stack_8, stack);
			MotionFileBuildBoneMatrices(MEM32(frame_ptr - 0x4418u), vcPhysiqueManager_object(vc_physique_manager), bone_matrices, x87_ftol(FLOAT_AT(frame_ptr)));
		}
		frame_ptr += 4u;
		bone_matrices += 0x800u;
		t1 = files_left;
		files_left = t1 - 1u;
	} while (t1 != 1u);
}

typedef volatile struct
{
	uint32_t forward;    /* Vector3 * */
	float at_4[2];
	float at_C[3];
	uint32_t at_18;
} SceneBuildVisibleObjectLists_Locals;

/* Clears the per-layer buckets at 0x2B5E70, sets up the view with BoxTestPlanes, then walks the object
   list at +0x2720 and, for each node PlaneSetClassifySphere reports visible whose three lookup indices
   at +0x38/+0x39/+0x3A exist, appends it to the bucket at 0x2B5EE0 and sets its +0x3C alpha from the
   near/far distances at +0x473C/+0x4740. */
void SceneBuildVisibleObjectLists(uint32_t manager, uint32_t camera)
{
	SceneBuildVisibleObjectLists_Locals *local = NULL;
	uint8_t visible_count = 0;
	uint32_t camera_2 = 0, clears_left = 0, cosmetic_unit = 0, forward = 0, forward_2 = 0, frame = 0, material_count_ptr = 0, material_count_ptr_2 = 0, mesh_count_ptr = 0, model_index = 0, plane_bits = 0, plane_mask = 0, position = 0, position_ptr = 0, state = 0, vc_physique_manager = 0;
	uint32_t stack_1FFFFC = 0, plane_bits_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, t2 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (SceneBuildVisibleObjectLists_Locals *)XBOX_PTR(frame);
	MEM32(SceneVisibleCountByMesh_VA) = 0u;
	MEM32(SceneVisibleCountByMesh_VA + 0x4u) = 0u;
	MEM32(SceneVisibleCountByMesh_VA + 0x8u) = 0u;
	material_count_ptr = SceneVisibleCountByMaterial_VA + 0x1u;
	MEM32(SceneVisibleCountByMesh_VA + 0xCu) = 0u;
	MEM32(SceneVisibleCountByLayer_VA) = 0u;
	do
	{
		clears_left = 4u;
		do
		{
			MEM8(material_count_ptr - 1u) = 0u;
			MEM8(material_count_ptr) = 0u;
			MEM8(material_count_ptr + 1u) = 0u;
			MEM8(material_count_ptr + 2u) = 0u;
			t1 = clears_left;
			clears_left = t1 - 1u;
			material_count_ptr += 4u;
		} while (t1 != 1u);
	} while ((int32_t)material_count_ptr < 0x2B5EC1);
	camera_2 = camera;
	vc_physique_manager = manager;
	plane_bits = BoxTestPlanes(camera_2 + 0x90u, vc_physique_manager + 0x60u, 0x40u);
	cosmetic_unit = vcPhysiqueManager_first_unit(vc_physique_manager);
	f0 = x87_round(1.0 / x87_round((double)vcPhysiqueManager_fade_far(vc_physique_manager) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)));
	plane_bits_2 = plane_bits;
	local->at_18 = 0x40400000u;
	local->at_4[1] = (float)f0;
	if (cosmetic_unit == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return;
	}
	do
	{
		model_index = CosmeticUnit_model_index(cosmetic_unit);
		if (vcPhysiqueManager_models(vc_physique_manager)[(int32_t)model_index] != 0u && MaterialInstance_material(vc_physique_manager + 0xD0u + (CosmeticUnit_swatch_index(cosmetic_unit) + model_index * 4u) * 9u * 4u) != 0u && vcPhysiqueManager_motions(vc_physique_manager)[CosmeticUnit_state(cosmetic_unit)] != 0u)
		{
			position = cosmetic_unit + 0x24u;
			local->at_C[0] = CosmeticUnit_position(cosmetic_unit)[0];
			local->at_C[1] = CosmeticUnit_position(cosmetic_unit)[1];
			local->at_C[2] = CosmeticUnit_position(cosmetic_unit)[2];
			plane_mask = PlaneSetClassifySphere(camera_2 + 0x90u, frame + 0xCu, plane_bits_2);
			if (plane_mask != 0u)
			{
				CosmeticUnit_alpha_BITS(cosmetic_unit) = 0xFFFFFFFFu;
				if (!((double)vcPhysiqueManager_fade_far(vc_physique_manager) > 0.0f))
				{
					material_count_ptr_2 = CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
					visible_count = MEM8(material_count_ptr_2);
					MEM8(material_count_ptr_2) = visible_count + 1u;
					SceneVisibleObjects(((CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u) << 7) + visible_count) = cosmetic_unit;
					mesh_count_ptr = CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u + SceneVisibleCountByMesh_VA;
					MEM8(mesh_count_ptr) = MEM8(mesh_count_ptr) + 1u;
					state = CosmeticUnit_state(cosmetic_unit);
					SceneVisibleCountByLayer(state) = SceneVisibleCountByLayer(state) + 1u;
				}
				else
				{
					forward = camera_2 + 0x290u;
					stack_1FFFFC = position;
					local->forward = forward;
					forward_2 = local->forward;
					position_ptr = stack_1FFFFC;
					t2 = x87_round((double)Vector3_z(forward_2) * (double)Vector3_z(position_ptr));
					local->at_4[0] = (float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(forward_2) * (double)Vector3_y(position_ptr)) + x87_round((double)Vector3_x(forward_2) * (double)Vector3_x(position_ptr))));
					f0 = x87_round(x87_round((double)local->at_4[0] - FLOAT_AT(forward + 0xCu)) * (double)Camera_field_of_view(camera_2));
					stack_1FFFFC = float_to_bits((float)f0);
					if (!(f0 > (double)vcPhysiqueManager_fade_far(vc_physique_manager)))
					{
						if (!(x87_float(stack_1FFFFC) > (double)vcPhysiqueManager_fade_near(vc_physique_manager)))
						{
							material_count_ptr_2 = CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
							visible_count = MEM8(material_count_ptr_2);
							MEM8(material_count_ptr_2) = visible_count + 1u;
							SceneVisibleObjects(((CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u) << 7) + visible_count) = cosmetic_unit;
							mesh_count_ptr = CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u + SceneVisibleCountByMesh_VA;
							MEM8(mesh_count_ptr) = MEM8(mesh_count_ptr) + 1u;
							state = CosmeticUnit_state(cosmetic_unit);
							SceneVisibleCountByLayer(state) = SceneVisibleCountByLayer(state) + 1u;
						}
						else
						{
							CosmeticUnit_alpha_BITS(cosmetic_unit) = (x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(x87_float(stack_1FFFFC) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)) * (double)local->at_4[1])) * 255.0)) << 24) | 0xFFFFFFu;
							material_count_ptr_2 = CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
							visible_count = MEM8(material_count_ptr_2);
							MEM8(material_count_ptr_2) = visible_count + 1u;
							SceneVisibleObjects(((CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u) << 7) + visible_count) = cosmetic_unit;
							mesh_count_ptr = CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u + SceneVisibleCountByMesh_VA;
							MEM8(mesh_count_ptr) = MEM8(mesh_count_ptr) + 1u;
							state = CosmeticUnit_state(cosmetic_unit);
							SceneVisibleCountByLayer(state) = SceneVisibleCountByLayer(state) + 1u;
						}
					}
				}
			}
			cosmetic_unit = CosmeticUnit_next(cosmetic_unit);
		}
	} while (cosmetic_unit != 0u);
	g_esp = g_esp + 0x1Cu;
}

typedef volatile struct
{
	uint32_t at_0[9];
	uint32_t layer;
	uint32_t visible_ptr;
	uint32_t at_2C;
	uint32_t at_30;
	uint32_t at_34[16];
} MeshDrawSkinnedVisibleObjects_Locals;

/* Draws a mesh object's visible parts: builds the visible lists (SceneBuildVisibleObjectLists), updates
   its motion frames (MotionFileUpdateFrames), and for each layer and mesh in the lists skins its
   vertices (MeshTransformSkinnedVertices) into the vertex buffer set 2 and draws each material's part
   after RenderMaterialBind. */
uint32_t MeshDrawSkinnedVisibleObjects(uint32_t camera, uint32_t item)
{
	MeshDrawSkinnedVisibleObjects_Locals *local = NULL;
	uint8_t vertex_bytes = 0;
	uint32_t bone_matrices = 0, camera_2 = 0, copy_length = 0, d3_d_dirty_flags = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, index_ranges = 0, layer = 0, material_count_ptr = 0, material_count_ptr_2 = 0, material_counts = 0, mesh_count_ptr = 0, mesh_count_ptr_2 = 0, mesh_handle_ptr = 0, new_value = 0, next_material = 0, object = 0, object_data = 0, object_list_ptr = 0, texture_coordinates = 0, texture_factor = 0, vc_mesh = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vertex_count = 0, vertex_data = 0, vertex_uv_ptr = 0, vertices = 0, vertices_2 = 0, visible_count = 0, visible_object = 0, visible_objects = 0, visible_ptr = 0;
	uint32_t stack = 0, camera_3 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1874u;
	frame = g_esp;
	local = (MeshDrawSkinnedVisibleObjects_Locals *)XBOX_PTR(frame);
	camera_3 = camera;
	object = DrawRecord_object(item);
	if (object != vcObjectCacheHandle)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = object;
			vc_object_cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack = vc_object_cache_data;
		}
	}
	else
		stack = vcObjectCacheData;
	object_data = stack;
	camera_2 = camera;
	SceneBuildVisibleObjectLists(object_data, camera_2);
	MotionFileUpdateFrames(object_data);
	LightEnableFromObjectLists(0u, 0u, 0u);
	mesh_count_ptr = SceneVisibleCountByMesh_VA;
	local->at_0[7] = 0u;
	local->at_0[1] = SceneVisibleObjects_VA;
	local->at_0[0] = SceneVisibleCountByMaterial_VA;
	local->at_2C = SceneVisibleCountByMesh_VA;
	local->at_0[2] = object_data + 0x2728u;
	do
	{
		if (SceneVisibleCountByLayer(local->at_0[7]) != 0u)
		{
			object_list_ptr = local->at_0[1];
			local->at_0[6] = mesh_count_ptr;
			material_count_ptr = local->at_0[0];
			local->at_0[3] = 0u;
			local->at_0[5] = material_count_ptr;
			local->at_0[4] = object_list_ptr;
			local->at_0[8] = object_data + 0xC0u;
			do
			{
				if (MEM8(local->at_0[6]) != 0u)
				{
					vc_object_cache_handle = MEM32(local->at_0[8]);
					if (vc_object_cache_handle != vcObjectCacheHandle)
					{
						if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
							vc_mesh = 0u;
						else
						{
							vcObjectCacheHandle = vc_object_cache_handle;
							vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
							vcObjectCacheData = vc_object_cache_data;
							vc_mesh = vc_object_cache_data;
						}
					}
					else
						vc_mesh = vcObjectCacheData;
					index_ranges = vcMesh_index_ranges(vc_mesh);
					MeshTransformSkinnedVertices(0u, vc_mesh, local->at_0[2], frame + 0x74u);
					texture_coordinates = vcMesh_texture_coordinates(vc_mesh);
					if (texture_coordinates != 0u)
					{
						vertex_count = MeshIndexRange_vertex_count(index_ranges);
						if ((int32_t)vertex_count > 0)
						{
							vertex_uv_ptr = frame + 0x88u;
							do
							{
								MEM32(vertex_uv_ptr - 4u) = MEM32(texture_coordinates);
								MEM32(vertex_uv_ptr) = MEM32(texture_coordinates + 4u);
								texture_coordinates += 8u;
								t1 = vertex_count;
								vertex_count = t1 - 1u;
								vertex_uv_ptr += 0x18u;
							} while (t1 != 1u);
						}
					}
					vertices = VertexBufferLockSpace(2u, MeshIndexRange_vertex_count(index_ranges), frame + 0x30u);
					copy_length = (MeshIndexRange_vertex_count(index_ranges) * 3u) << 3;
					vertices_2 = vertices;
					vertex_bytes = (uint8_t)copy_length;
					copy_length = copy_length >> 2;
					vertex_data = frame + 0x74u;
					x86_rep_movs32(vertices_2, vertex_data, copy_length);
					x86_rep_movs8(vertices_2 + copy_length * 4u, vertex_data + copy_length * 4u, 0u);
					DoNothing();
					VertexBufferSetStream(2u);
					x86_call(D3DDevice_SetIndices, 0x00145820u, 2, 0u, local->at_30);
					visible_ptr = local->at_0[4];
					layer = 0u;
					local->layer = 0u;
					local->visible_ptr = visible_ptr;
					do
					{
						visible_count = MEM8(local->at_0[5] + layer);
						if (visible_count != 0u)
						{
							RenderMaterialBind(stack + (local->at_0[3] + layer) * 9u * 4u + 0xD0u, camera_3, &ignored, &ignored_2);
							new_value = 3u;
							if (vcRenderTextureStageStates(19) != 3u)
							{
								d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(19) = new_value;
								D3D__DirtyFlags = d3_d_dirty_flags;
								D3D__TextureState(19) = new_value;
							}
							new_value = 4u;
							if (vcRenderTextureStageStates(16) != 4u)
							{
								d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(16) = new_value;
								D3D__DirtyFlags = d3_d_dirty_flags;
								D3D__TextureState(16) = new_value;
							}
							edx = 1u;
							if (vcRenderStates(59) != 1u)
							{
								vcRenderStates(59) = edx;
								g_ecx = 0x40304u;
								g_edx = edx;
								x86_call(D3DDevice_SetRenderState_Simple, 0x001458DAu, 0);
							}
							if ((int32_t)visible_count > 0)
							{
								do
								{
									visible_object = MEM32(visible_ptr);
									local->at_34[0] = MEM32(visible_object);
									local->at_34[1] = MEM32(visible_object + 0xCu);
									local->at_34[2] = MEM32(visible_object + 0x18u);
									local->at_34[3] = 0u;
									local->at_34[4] = MEM32(visible_object + 4u);
									local->at_34[5] = MEM32(visible_object + 0x10u);
									local->at_34[6] = MEM32(visible_object + 0x1Cu);
									local->at_34[7] = 0u;
									local->at_34[8] = MEM32(visible_object + 8u);
									local->at_34[9] = MEM32(visible_object + 0x14u);
									local->at_34[10] = MEM32(visible_object + 0x20u);
									local->at_34[11] = 0u;
									local->at_34[12] = MEM32(visible_object + 0x24u);
									local->at_34[13] = MEM32(visible_object + 0x28u);
									local->at_34[14] = MEM32(visible_object + 0x2Cu);
									local->at_34[15] = 0x3F800000u;
									x86_call(D3DDevice_SetTransform, 0x00145969u, 2, 6u, frame + 0x34u);
									texture_factor = MEM32(visible_object + 0x3Cu);
									if (texture_factor != vcRenderStates(148))
									{
										vcRenderStates(148) = texture_factor;
										x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00145980u, 1, texture_factor);
									}
									x86_call(D3DDevice_DrawIndexedVertices, 0x0014598Fu, 3, 5u, MeshIndexRange_index_count(index_ranges), MeshIndexRange_indices(index_ranges));
									t2 = visible_count;
									visible_count = t2 - 1u;
									visible_ptr += 4u;
								} while (t2 != 1u);
								layer = local->layer;
							}
						}
						visible_ptr = local->visible_ptr + 0x200u;
						layer++;
						local->layer = layer;
						local->visible_ptr = visible_ptr;
					} while ((int32_t)layer < 4);
				}
				next_material = local->at_0[3] + 4u;
				mesh_count_ptr_2 = local->at_0[6] + 1u;
				mesh_handle_ptr = local->at_0[8] + 4u;
				material_count_ptr_2 = local->at_0[5] + 4u;
				local->at_0[4] = local->at_0[4] + 0x800u;
				local->at_0[6] = mesh_count_ptr_2;
				local->at_0[3] = next_material;
				local->at_0[8] = mesh_handle_ptr;
				local->at_0[5] = material_count_ptr_2;
			} while ((int32_t)next_material < 0x10);
			object_data = stack;
			mesh_count_ptr = local->at_2C;
		}
		material_counts = local->at_0[0] + 0x10u;
		visible_objects = local->at_0[1] + 0x2000u;
		bone_matrices = local->at_0[2] + 0x800u;
		local->at_0[7] = local->at_0[7] + 1u;
		mesh_count_ptr += 4u;
		local->at_2C = mesh_count_ptr;
		local->at_0[0] = material_counts;
		local->at_0[1] = visible_objects;
		local->at_0[2] = bone_matrices;
	} while ((int32_t)mesh_count_ptr < 0x2B5E80);
	g_esp = g_esp + 0x1874u;
	return mesh_count_ptr;
}

/* Hands back 3, the newest version of a chunk vcMesh_LoadChunk reads: vcMesh_Register calls it for its
   descriptor's chunk_version. */
uint32_t vcMesh_GetChunkVersion(void)
{
	return 3u;
}

/* Returns the byte size of a mesh from its header: (field at +0x70 plus count at +0xC times 4) times 6,
   plus the extra sections selected by the flag bits in the first byte (at +0x6C/+0x84/+0x98/+0x9C). */
uint32_t MeshGetDataSize(uint32_t mesh)
{
	uint8_t flags = 0;
	uint32_t range_count = 0, size = 0, vc_mesh = 0;

	vc_mesh = mesh;
	flags = (uint8_t)MEM32(vcMesh_flags_VA(vc_mesh));
	range_count = vcMesh_range_count(vc_mesh);
	size = ((vcMesh_triangle_count(vc_mesh) + range_count * 4u) * 3u) << 1;
	if ((flags & 1u) != 0u)
		size += (vcMesh_vertex_count(vc_mesh) + (range_count + (vcMesh_rigid_vertex_count(vc_mesh) + vcMesh_blend_vertex_count(vc_mesh) * 2u) * 2u) * 4u) * 4u;
	if ((flags & 2u) != 0u)
		size += (MeshAnimation_frame_count(vcMesh_animation_VA(vc_mesh)) * 3u * 8u + 0xCu) * vcMesh_vertex_count(vc_mesh);
	return size;
}

/* Frees the mesh's buffers at offsets 0x78 and 0x7C with crt_free, and when the mesh's flag byte has bit
   1 set frees the extra buffers 0xA0 through 0xB4, and when bit 2 is set releases the two objects at
   0x90 and 0x94 with D3DResourceReleaseIfSet and clears them. */
uint32_t vcMeshFreeResources(uint32_t edx, uint32_t mesh)
{
	uint32_t ignored = 0, skin_ranges = 0, vc_mesh = 0;

	vc_mesh = mesh;
	g_edx = edx;
	x86_call(crt_free, 0x00145ADEu, 1, vcMesh_indices(vc_mesh));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00145AE7u, 1, vcMesh_index_ranges(vc_mesh));
	edx = g_edx;
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
	{
		skin_ranges = vcMesh_skin_ranges(vc_mesh);
		g_edx = skin_ranges;
		x86_call(crt_free, 0x00145AFCu, 1, skin_ranges);
		skin_ranges = g_edx;
		g_edx = skin_ranges;
		x86_call(crt_free, 0x00145B08u, 1, vcMesh_skin_vertices(vc_mesh));
		skin_ranges = g_edx;
		g_edx = skin_ranges;
		x86_call(crt_free, 0x00145B14u, 1, vcMesh_blend_vertices(vc_mesh));
		edx = vcMesh_vertex_remap(vc_mesh);
		g_edx = edx;
		x86_call(crt_free, 0x00145B20u, 1, edx);
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00145B2Cu, 1, vcMesh_texture_coordinates(vc_mesh));
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00145B38u, 1, vcMesh_colors(vc_mesh));
		edx = g_edx;
	}
	if ((vcMesh_flags(vc_mesh) & 2u) != 0u)
	{
		edx = MeshAnimation_frame_buffer(vcMesh_animation_VA(vc_mesh));
		D3DResourceReleaseIfSet(edx, &ignored, &edx);
		D3DResourceReleaseIfSet(MeshAnimation_static_buffer(vcMesh_animation_VA(vc_mesh)), &ignored, &edx);
		MeshAnimation_frame_buffer(vcMesh_animation_VA(vc_mesh)) = 0u;
		MeshAnimation_static_buffer(vcMesh_animation_VA(vc_mesh)) = 0u;
	}
	return edx;
}

/* Returns the value at offset 0x80 of a scene object when bit 2 of its first byte is set, otherwise 0;
   SceneObjectCopyBoundsAndChildCount stores that result into the destination's 0x200 field. */
uint32_t SceneObjectGetChildCount(uint32_t object)
{
	uint32_t child_count = 0, vc_mesh = 0;

	vc_mesh = object;
	if ((vcMesh_flags(vc_mesh) & 2u) == 0u)
	{
		child_count = 0u;
		return child_count;
	}
	child_count = MeshAnimation_mode(vcMesh_animation_VA(vc_mesh));
	return child_count;
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[4];
	uint32_t handle;
	uint32_t file;
	uint32_t version;
	uint32_t at_14[4];
} vcMesh_LoadChunk_Locals;

/* The vcMesh class's chunk load (vcMesh_GetChunkVersion's chunk): reads the mesh's vertex count (+0x6C),
   its triangles' indices (+0x78) and one index range for each of its sub-objects (+0x7C), then by its
   flags the tables of bit 1, the two vertex buffers of bit 2 it makes and fills (VertexBufferCreate), or
   else its vertices into the shared vertex space (VertexBufferLockSpace). Hands back 1. */
uint32_t vcMesh_LoadChunk(uint32_t handle, uint32_t file, uint32_t version, uint32_t mesh, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcMesh_LoadChunk_Locals *local = NULL;
	uint32_t allocated = 0, animated_vertex_count = 0, animation = 0, animation_vertex_count = 0, blend_vertex_count = 0, color_bytes = 0, coordinate_bytes = 0, count_2 = 0, edx = 0, file_2 = 0, first_vertex = 0, first_vertex_2 = 0, frame = 0, frame_buffer = 0, ignored = 0, index_ranges = 0, index_ranges_2 = 0, indices = 0, locked_vertices = 0, mesh_skin_range = 0, next_range = 0, range_count = 0, range_offset = 0, rigid_vertex_count = 0, rigid_vertex_count_ptr = 0, static_buffer = 0, triangle_count_ptr = 0, vc_mesh = 0, vertex_count = 0, vertex_count_ptr = 0, vertices = 0, vertices_2 = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (vcMesh_LoadChunk_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->version = version;
	local->at_14[0] = mesh;
	local->at_14[1] = arg4;
	local->at_14[2] = arg5;
	local->at_14[3] = arg6;
	file_2 = local->file;
	vc_mesh = local->at_14[0];
	vcFileReadU32(file_2, vc_mesh + 0x68u);
	vertex_count_ptr = vc_mesh + 0x6Cu;
	vcFileReadU32(file_2, vertex_count_ptr);
	triangle_count_ptr = vc_mesh + 0x70u;
	vcFileReadU32(file_2, triangle_count_ptr);
	vcFileReadU32(file_2, vc_mesh + 0x74u);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_malloc, 0x00145BD4u, 1, (MEM32(triangle_count_ptr) * 3u) << 1);
	indices = g_eax;
	count_2 = MEM32(triangle_count_ptr) * 3u;
	vcMesh_indices(vc_mesh) = indices;
	vcFileReadU16s(file_2, indices, count_2);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_calloc, 0x00145BEFu, 2, vcMesh_range_count(vc_mesh), 0x18u);
	index_ranges_2 = g_eax;
	vcMesh_index_ranges(vc_mesh) = index_ranges_2;
	range_offset = 0u;
	stack = 0u;
	if (vcMesh_range_count(vc_mesh) > 0)
	{
		do
		{
			vcFileReadU32(file_2, vcMesh_index_ranges(vc_mesh) + range_offset);
			vcFileReadU32(file_2, vcMesh_index_ranges(vc_mesh) + range_offset + 4u);
			vcFileReadU32(file_2, vcMesh_index_ranges(vc_mesh) + range_offset + 0xCu);
			vcFileReadU32(file_2, vcMesh_index_ranges(vc_mesh) + range_offset + 8u);
			vcFileReadU32(file_2, vcMesh_index_ranges(vc_mesh) + range_offset + 0x10u);
			index_ranges = vcMesh_index_ranges(vc_mesh);
			MEM32(index_ranges + range_offset + 0x14u) = vcMesh_indices(vc_mesh) + MEM32(index_ranges + range_offset + 4u) * 2u;
			range_offset += 0x18u;
			next_range = stack + 1u;
			stack = next_range;
		} while ((int32_t)next_range < vcMesh_range_count(vc_mesh));
	}
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
	{
		rigid_vertex_count_ptr = vc_mesh + 0x98u;
		vcFileReadU32(file_2, rigid_vertex_count_ptr);
		vcFileReadU32(file_2, rigid_vertex_count_ptr + 4u);
		range_count = vcMesh_range_count(vc_mesh);
		local->at_0 = MEM32(vertex_count_ptr);
		rigid_vertex_count = MEM32(rigid_vertex_count_ptr);
		stack = range_count;
		if (rigid_vertex_count == 0u)
			MEM32(rigid_vertex_count_ptr + 0xCu) = 0u;
		else
		{
			g_edx = range_count;
			x86_call(crt_calloc, 0x00145CAEu, 2, rigid_vertex_count, 0x20u);
			allocated = g_eax;
			range_count = g_edx;
			MEM32(rigid_vertex_count_ptr + 0xCu) = allocated;
		}
		blend_vertex_count = MEM32(rigid_vertex_count_ptr + 4u);
		if (blend_vertex_count == 0u)
			MEM32(rigid_vertex_count_ptr + 0x10u) = 0u;
		else
		{
			g_edx = range_count;
			x86_call(crt_calloc, 0x00145CCCu, 2, blend_vertex_count, 0x40u);
			allocated = g_eax;
			range_count = g_edx;
			MEM32(rigid_vertex_count_ptr + 0x10u) = allocated;
		}
		g_edx = range_count;
		x86_call(crt_calloc, 0x00145CE7u, 2, stack, 0x10u);
		allocated = g_eax;
		vertex_count = local->at_0;
		MEM32(rigid_vertex_count_ptr + 8u) = allocated;
		g_edx = vertex_count;
		x86_call(crt_calloc, 0x00145CF6u, 2, vertex_count, 4u);
		allocated = g_eax;
		mesh_skin_range = MEM32(rigid_vertex_count_ptr + 8u);
		MEM32(rigid_vertex_count_ptr + 0x14u) = allocated;
		vcFileReadIfOpen(file_2, mesh_skin_range, (uint32_t)vcMesh_range_count(vc_mesh) << 4);
		vcFileReadU32s(file_2, MEM32(rigid_vertex_count_ptr + 0x14u), MEM32(vertex_count_ptr));
		vcFileReadIfOpen(file_2, MEM32(rigid_vertex_count_ptr + 0xCu), MEM32(rigid_vertex_count_ptr) << 5);
		vcFileReadIfOpen(file_2, MEM32(rigid_vertex_count_ptr + 0x10u), MEM32(rigid_vertex_count_ptr + 4u) << 6);
		if ((((uint8_t)vcMesh_format_flags(vc_mesh)) & 8u) != 0u)
		{
			coordinate_bytes = (MEM32(vertex_count_ptr) * vcMesh_texture_set_count(vc_mesh)) << 3;
			g_edx = coordinate_bytes;
			x86_call(crt_malloc, 0x00145D53u, 1, coordinate_bytes);
			allocated = g_eax;
			MEM32(rigid_vertex_count_ptr + 0x18u) = allocated;
			FileReadPairs(file_2, allocated, MEM32(vertex_count_ptr) * vcMesh_texture_set_count(vc_mesh));
		}
		if ((((uint8_t)vcMesh_format_flags(vc_mesh)) & 4u) != 0u)
		{
			color_bytes = MEM32(vertex_count_ptr) << 2;
			g_edx = color_bytes;
			x86_call(crt_malloc, 0x00145D7Au, 1, color_bytes);
			allocated = g_eax;
			MEM32(rigid_vertex_count_ptr + 0x1Cu) = allocated;
			vcFileReadU32s(file_2, allocated, MEM32(vertex_count_ptr));
		}
	}
	if ((vcMesh_flags(vc_mesh) & 2u) != 0u)
	{
		animation = vc_mesh + 0x80u;
		vcFileReadU32(file_2, animation);
		vcFileReadU32(file_2, animation + 4u);
		vcFileReadU32(file_2, animation + 8u);
		vcFileReadU32(file_2, animation + 0xCu);
		edx = g_edx;
		animation_vertex_count = MeshAnimation_frame_count(animation) * MEM32(vertex_count_ptr);
		local->at_0 = animation_vertex_count;
		VertexBufferCreate(animation_vertex_count, 0x18u, &frame_buffer, &ignored, &edx);
		MeshAnimation_frame_buffer(animation) = frame_buffer;
		g_edx = edx;
		x86_call(D3DVertexBuffer_Lock2, 0x00145DE4u, 2, frame_buffer, 0u);
		locked_vertices = g_eax;
		edx = g_edx;
		vcFileReadIfOpen(file_2, locked_vertices, (local->at_0 * 3u) << 3);
		animated_vertex_count = MEM32(vertex_count_ptr);
		local->at_0 = animated_vertex_count;
		VertexBufferCreate(animated_vertex_count, 0xCu, &static_buffer, &ignored, &edx);
		MeshAnimation_static_buffer(animation) = static_buffer;
		x86_call(D3DVertexBuffer_Lock2, 0x00145E1Au, 2, static_buffer, 0u);
		locked_vertices = g_eax;
		vcFileReadIfOpen(file_2, locked_vertices, (local->at_0 * 3u) << 2);
	}
	if ((vcMesh_flags(vc_mesh) & 7u) != 0u)
	{
		vcMesh_first_vertex(vc_mesh) = 0xFFFFFFFFu;
		vcMesh_vertex_buffer_set(vc_mesh) = -1;
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	if ((((uint8_t)vcMesh_format_flags(vc_mesh)) & 4u) == 0u)
	{
		vertices_2 = VertexBufferLockSpace(4u, MEM32(vertex_count_ptr), frame + 0x14u);
		first_vertex_2 = local->at_14[0];
		vertices = vertices_2;
		vcMesh_vertex_buffer_set(vc_mesh) = 4;
		vcMesh_first_vertex(vc_mesh) = first_vertex_2;
		vcFileReadU32(file_2, frame);
		vcFileReadIfOpen(file_2, vertices, MEM32(vertex_count_ptr) << 5);
	}
	else
	{
		vertices_2 = VertexBufferLockSpace(3u, MEM32(vertex_count_ptr), frame + 0x14u);
		first_vertex = local->at_14[0];
		vertices = vertices_2;
		vcMesh_vertex_buffer_set(vc_mesh) = 3;
		vcMesh_first_vertex(vc_mesh) = first_vertex;
		vcFileReadU32(file_2, frame);
		vcFileReadIfOpen(file_2, vertices, (MEM32(vertex_count_ptr) * 3u) << 3);
	}
	DoNothing();
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Computes vertex and index offsets from the mesh's cycle position (via crt_modf) and the flag bits at
   offset 0 (wrap, fan, strip and mirror modes), then submits the geometry to
   D3DDevice_SetVertexShaderInput. */
double vcMeshSubmitGeometry(uint32_t time, uint32_t morph, uint32_t edx, uint32_t animation, uint32_t first_vertex, uint32_t shader_handle)
{
	uint8_t mode = 0;
	uint32_t current_frame = 0, first_vertex_2 = 0, frame = 0, frame_a = 0, frame_b = 0, frame_buffer = 0, frame_count = 0, frame_number = 0, last_frame = 0, next_frame = 0, next_vertex = 0, static_buffer = 0, vc_morph = 0, vertex_count = 0;
	uint32_t shader_handle_2 = 0;
	float stack = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	shader_handle_2 = shader_handle;
	first_vertex_2 = first_vertex;
	vc_morph = morph;
	time -= vcMorph_start_time(vc_morph);
	f0 = (double)(int32_t)time;
	if ((int32_t)time < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(f0 * (double)MeshAnimation_frame_rate(animation));
	MEM32(frame + 8u) = frame + 0x1Cu;
	stack = (float)x87_round(f0 * 0.033f);
	MEMD(frame) = stack;
	g_ecx = morph;
	x86_call(crt_modf, 0x00145F32u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0_2 = x87_pop();
	mode = (uint8_t)vcMorph_mode(vc_morph);
	MEMF(frame + 0x18u) = (float)f0_2;
	if ((mode & 2u) == 0u)
	{
		if ((mode & 4u) == 0u)
		{
			if ((mode & 1u) == 0u)
			{
				if ((mode & 0x10u) == 0u)
				{
					if ((mode & 8u) == 0u)
					{
						current_frame = 0u;
						next_frame = 0u;
						MEM32(frame + 0x18u) = 0u;
					}
					else
					{
						current_frame = vcMorph_frame_a(vc_morph);
						next_frame = vcMorph_frame_b(vc_morph);
						MEMF(frame + 0x18u) = vcMorph_blend(vc_morph);
					}
				}
				else
				{
					frame_b = vcMorph_frame_b(vc_morph);
					f0 = stack;
					frame_a = vcMorph_frame_a(vc_morph);
					MEM32(frame + 0x1Cu) = frame_a;
					frame_number = x87_ftol(f0);
					current_frame = x86_srem64((uint32_t)((int32_t)frame_number >> 31), frame_number, frame_b - frame_a + 1u);
					next_frame = current_frame + 1u;
					if (next_frame == frame_b + 1u)
						next_frame = frame_a;
				}
			}
			else
			{
				frame_count = MeshAnimation_frame_count(animation);
				frame_number = x87_ftol(stack);
				current_frame = x86_srem64((uint32_t)((int32_t)frame_number >> 31), frame_number, frame_count);
				next_frame = current_frame + 1u;
				if (next_frame == frame_count)
					next_frame = 0u;
			}
		}
		else
		{
			frame_count = MeshAnimation_frame_count(animation);
			MEM32(frame + 0x1Cu) = frame_count;
			if (!((double)(int32_t)MEM32(frame + 0x1Cu) < stack))
			{
				frame_number = x87_ftol(stack);
				current_frame = x86_srem64((uint32_t)((int32_t)frame_number >> 31), frame_number, frame_count);
				next_frame = current_frame + 1u;
				if (next_frame == frame_count)
				{
					next_frame = current_frame;
					MEM32(frame + 0x18u) = 0u;
				}
			}
			else
			{
				current_frame = frame_count - 1u;
				next_frame = current_frame;
				MEM32(frame + 0x18u) = 0u;
			}
		}
	}
	else
	{
		last_frame = MeshAnimation_frame_count(animation) - 1u;
		frame_number = x87_ftol(stack);
		current_frame = x86_srem64((uint32_t)((int32_t)frame_number >> 31), frame_number, last_frame * 2u);
		if ((int32_t)current_frame <= (int32_t)last_frame)
		{
			next_frame = current_frame + 1u;
			if ((int32_t)last_frame < (int32_t)next_frame)
				next_frame = last_frame * 2u - next_frame;
		}
		else
		{
			current_frame = last_frame * 2u - current_frame;
			next_frame = current_frame - 1u;
		}
	}
	next_vertex = MeshAnimation_vertex_count(animation);
	frame_buffer = MeshAnimation_frame_buffer(animation);
	vertex_count = next_vertex;
	next_vertex = next_vertex * next_frame;
	static_buffer = MeshAnimation_static_buffer(animation);
	MEM32(frame + 0x38u) = ((next_vertex + first_vertex_2) * 3u) << 3;
	MEM32(frame + 0x2Cu) = ((vertex_count * current_frame + first_vertex_2) * 3u) << 3;
	MEM32(frame + 8u) = frame + 0x24u;
	MEM32(frame + 0x3Cu) = static_buffer;
	MEM32(frame + 4u) = 3u;
	MEM32(frame) = shader_handle_2;
	MEM32(frame + 0x24u) = frame_buffer;
	MEM32(frame + 0x28u) = 0x18u;
	MEM32(frame + 0x30u) = frame_buffer;
	MEM32(frame + 0x34u) = 0x18u;
	MEM32(frame + 0x40u) = 0xCu;
	MEM32(frame + 0x44u) = (first_vertex_2 * 3u) << 2;
	x86_call(D3DDevice_SetVertexShaderInput, 0x0014608Fu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0 = FLOAT_AT(frame + 0x18u);
	g_esp = g_esp + 0x48u;
	return f0;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[3];
	union { uint32_t u; float f; } at_18;
	union { uint32_t u; float f; } at_1C[3];
	uint32_t at_28;
} vcMeshSetShaderConstants_Locals;

/* Builds a position and a scale vector from the mesh, resolves the object at offset 0x1F4 through
   vcObjectCacheHandle, vcObjectCacheData and vcClassByType, and uploads them as vertex shader constants
   0x73, 0x74 and 0x75 with D3DDevice_SetVertexShaderConstant1. */
uint32_t vcMeshSetShaderConstants(uint32_t object, uint32_t material)
{
	vcMeshSetShaderConstants_Locals *local = NULL;
	uint32_t ambient = 0, color_out = 0, constant_data = 0, constant_register = 0, emissive = 0, frame = 0, ignored = 0, ignored_2 = 0, vc_light = 0, vc_light_2 = 0, vc_material = 0, vc_material_2 = 0, vc_object_cache_handle = 0;
	uint32_t vc_object = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (vcMeshSetShaderConstants_Locals *)XBOX_PTR(frame);
	vc_object = object;
	LevelAmbientColorGet(frame, &ignored, &ignored_2);
	vc_material_2 = material;
	ambient = frame;
	emissive = vc_material_2 + 0x24u;
	color_out = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ambient + 4u) + (double)ColorRGB_green(emissive));
	t1 = x87_round(FLOAT_AT(ambient + 8u) + (double)ColorRGB_blue(emissive));
	MEMF(color_out) = (float)x87_round(FLOAT_AT(ambient) + (double)ColorRGB_red(emissive));
	MEMF(color_out + 4u) = (float)f1;
	MEMF(color_out + 8u) = (float)t1;
	local->at_18.f = vcMaterial_alpha(vc_material_2);
	constant_data = frame + 0xCu;
	constant_register = 0x73u;
	g_ecx = constant_register;
	g_edx = constant_data;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146107u, 0);
	vc_object_cache_handle = MEM32(vc_object + 0x1F4u);
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	local->at_18.u = 0x3F800000u;
	local->at_1C[0].u = 0u;
	local->at_1C[1].u = 0u;
	local->at_1C[2].u = 0u;
	local->at_28 = 0x3F800000u;
	if (vc_object_cache_handle != 0u)
	{
		if (vc_object_cache_handle != vcObjectCacheHandle)
		{
			if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
				vc_light_2 = 0u;
			else
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				vc_light_2 = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = vc_light_2;
			}
		}
		else
			vc_light_2 = vcObjectCacheData;
		vc_object = vc_light_2;
		if ((((uint8_t)vcLight_flags(vc_light_2)) & 8u) != 0u)
		{
			local->at_1C[0].f = Vector3_x(vcLight_position_VA(vc_light_2));
			local->at_1C[1].f = Vector3_y(vcLight_position_VA(vc_light_2));
			local->at_1C[2].f = Vector3_z(vcLight_position_VA(vc_light_2));
			vc_light = vc_object;
			vc_material = material;
			color_out = frame + 0xCu;
			f1 = x87_round((double)vcLight_colour(vc_light)[1] * (double)ColorRGB_green(vcMaterial_diffuse_VA(vc_material)));
			t2 = x87_round((double)vcLight_colour(vc_light)[2] * (double)ColorRGB_blue(vcMaterial_diffuse_VA(vc_material)));
			MEMF(color_out) = (float)x87_round((double)vcLight_colour(vc_light)[0] * (double)ColorRGB_red(vcMaterial_diffuse_VA(vc_material)));
			MEMF(color_out + 4u) = (float)f1;
			MEMF(color_out + 8u) = (float)t2;
		}
	}
	constant_data = frame + 0x1Cu;
	constant_register = 0x74u;
	g_ecx = constant_register;
	g_edx = constant_data;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001461F2u, 0);
	constant_data = frame + 0xCu;
	constant_register = 0x75u;
	g_ecx = constant_register;
	g_edx = constant_data;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146200u, 0);
	g_esp = g_esp + 0x2Cu;
	return constant_data;
}

typedef volatile struct
{
	float at_0[2];
	uint32_t at_8[2];
} MeshDrawIndexedGeometry_Locals;

/* Draws a mesh's indexed geometry: sets the index buffer with D3DDevice_SetIndices, picks vertex shader
   slot 3 or 4 by the object's flags and gets its handle with VertexShaderGetHandle, sets shader
   constants (vcMeshSetShaderConstants, D3DDevice_SetVertexShaderConstant4/1/NotInline) and submits
   geometry with vcMeshSubmitGeometry, then draws with D3DDevice_DrawIndexedVertices while toggling
   render state 93. */
uint32_t MeshDrawIndexedGeometry(uint32_t carried_camera, uint32_t object, uint32_t mesh_stream, uint32_t material, uint32_t batch, uint32_t camera, uint32_t item)
{
	MeshDrawIndexedGeometry_Locals *local = NULL;
	uint32_t batch_2 = 0, camera_2 = 0, constant_data = 0, constant_register = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, edi = 0, esi = 0, frame = 0, item_2 = 0, material_3 = 0, result = 0, saved_render_state = 0, shader_handle = 0, shader_handle_2 = 0, shader_handle_3 = 0, stream_fields = 0, vc_object = 0;
	uint32_t mesh_stream_2 = 0, object_2 = 0;
	float stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	local = (MeshDrawIndexedGeometry_Locals *)XBOX_PTR(frame);
	object_2 = object;
	mesh_stream_2 = mesh_stream;
	g_edx = carried_camera;
	x86_call(D3DDevice_SetIndices, 0x00146223u, 2, 0u, 0u);
	carried_camera = g_edx;
	material_3 = material;
	vc_object = object_2;
	stream_fields = mesh_stream_2;
	if ((MEM8(material_3 + 0x34u) & 0x40u) != 0u || (MEM8(stream_fields + 8u) & 4u) != 0u)
	{
		carried_camera = VertexShaderSelectSlot(carried_camera, 3u);
		shader_handle_2 = VertexShaderGetHandle(3u);
		shader_handle_3 = shader_handle_2;
	}
	else
	{
		VertexShaderSelectSlot(carried_camera, 4u);
		shader_handle_2 = VertexShaderGetHandle(4u);
		shader_handle_3 = shader_handle_2;
		carried_camera = vcMeshSetShaderConstants(vc_object, material_3);
	}
	batch_2 = batch;
	shader_handle = shader_handle_3;
	camera_2 = camera;
	stream_fields += 0x20u;
	f0 = vcMeshSubmitGeometry(Camera_time(camera_2), vc_object + 0x200u, carried_camera, stream_fields, MEM32(batch_2), shader_handle);
	stack = (float)f0;
	item_2 = item;
	Matrix4x4MultiplyTransposed(frame + 0x10u, item_2, camera_2 + 0x210u);
	constant_data = frame + 0x10u;
	constant_register = 0x60u;
	g_ecx = constant_register;
	g_edx = constant_data;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x001462C8u, 0);
	constant_data = frame;
	constant_register = 0x64u;
	local->at_0[1] = (float)x87_round(1.0 - stack);
	local->at_0[0] = stack;
	local->at_8[0] = 0u;
	local->at_8[1] = 0x3F800000u;
	g_ecx = constant_register;
	g_edx = constant_data;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001462FCu, 0);
	Matrix4x4MultiplyTransposed(frame + 0x50u, item_2, camera_2 + 0x150u);
	constant_data = frame + 0x50u;
	constant_register = 0x6Cu;
	g_ecx = constant_register;
	g_edx = constant_data;
	x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00146321u, 1, 0xCu);
	saved_render_state = vcRenderStates(93);
	esi = 0u;
	vcVertexShaderInUse = 0u;
	edi = 0x2000u;
	if (saved_render_state != 0u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | edi;
		vcRenderStates(93) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(93) = esi;
	}
	x86_call(D3DDevice_DrawIndexedVertices, 0x0014635Eu, 3, 5u, MEM32(batch_2 + 0x10u), MEM32(batch_2 + 0x14u));
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | edi;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(93) = eax;
	}
	vcVertexShaderInUse = 1u;
	result = x86_call(D3DDevice_SetVertexShaderInput, 0x00146397u, 3, esi, esi, esi);
	g_esp = g_esp + 0x90u;
	return result;
}

void MeshApplyColorScaleOffset_entry(void)
{
	MeshApplyColorScaleOffset(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MeshReadData_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MeshReadData(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshRayIntersect_entry(void)
{
	g_eax = MeshRayIntersect(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void MeshLockVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MeshLockVertexBuffer(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshWriteVertexColors_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MeshWriteVertexColors(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshSetTextureFactor_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MeshSetTextureFactor(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMesh_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMesh_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMesh_GetSize_entry(void)
{
	g_eax = vcMesh_GetSize(ARG32(1));
	g_esp += 4u;
}

void MeshReadSubObjectList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = MeshReadSubObjectList(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMesh_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMesh_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMesh_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMesh_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMesh_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcMesh_Register(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SkinMeshVertices_entry(void)
{
	SkinMeshVertices(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void MeshDrawIndexed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MeshDrawIndexed(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshDrawBezierSurface_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MeshDrawBezierSurface(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshTransformSkinnedVertices_entry(void)
{
	MeshTransformSkinnedVertices(g_ecx, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MotionFileUpdateFrames_entry(void)
{
	MotionFileUpdateFrames(g_edi);
	g_esp += 4u;
}

void SceneBuildVisibleObjectLists_entry(void)
{
	SceneBuildVisibleObjectLists(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MeshDrawSkinnedVisibleObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MeshDrawSkinnedVisibleObjects(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMesh_GetChunkVersion_entry(void)
{
	g_eax = vcMesh_GetChunkVersion();
	g_esp += 4u;
}

void MeshGetDataSize_entry(void)
{
	g_eax = MeshGetDataSize(ARG32(1));
	g_esp += 4u;
}

void vcMeshFreeResources_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcMeshFreeResources(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectGetChildCount_entry(void)
{
	g_eax = SceneObjectGetChildCount(ARG32(0));
	g_esp += 4u;
}

void vcMesh_LoadChunk_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMesh_LoadChunk(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMeshSubmitGeometry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(vcMeshSubmitGeometry(g_eax, g_ecx, g_edx, g_ebx, ARG32(0), ARG32(1)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMeshSetShaderConstants_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcMeshSetShaderConstants(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshDrawIndexedGeometry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MeshDrawIndexedGeometry(g_edx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
