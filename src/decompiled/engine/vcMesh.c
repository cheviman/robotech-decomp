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
	uint32_t ebp = 0, ebx = 0, esi = 0, file_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	ebp = count;
	if ((int32_t)ebp <= 0)
		return;
	ebx = meshes;
	file_2 = file;
	esi = ebx + 0x40u;
	do
	{
		FileReadTriples(file_2, ebx, 3u, &ignored, &ignored_2);
		FileReadTriples(file_2, esi - 0x1Cu, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, esi - 0x10u);
		FileReadTriples(file_2, esi - 0xCu, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, esi);
		FileReadTriples(file_2, esi + 4u, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, esi + 0x10u);
		FileReadTriples(file_2, esi + 0x14u, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, esi + 0x20u);
		FileReadTriples(file_2, esi + 0x24u, 3u, &ignored, &ignored_2);
		vcFileReadU32s(file_2, esi + 0x48u, 3u);
		ebx += 0x94u;
		esi += 0x94u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
}

/* Walks a mesh's triangle index list (MEM16 vertex indices), computes edge vectors and their dot/cross
   products against a ray, tests the intersection parameters against 0 and 1, and on a hit writes the
   distance, barycentric coordinates and a Vector3CrossProduct normal into the caller's output, using
   VectorScaleAdd. */
uint32_t MeshRayIntersect(uint32_t ray, uint32_t triangle_count, uint32_t vertices, uint32_t indices, uint32_t flags, uint32_t hit)
{
	uint32_t distance = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, hit_2 = 0, ignored = 0, ray_2 = 0, ray_3 = 0, vector = 0, vertices_2 = 0;
	uint32_t stack = 0;
	float stack_9C = 0;
	float distance_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	MEM32(frame + 0x94u) = ray;
	MEM32(frame + 0x98u) = triangle_count;
	MEM32(frame + 0x9Cu) = vertices;
	MEM32(frame + 0xA0u) = indices;
	MEM32(frame + 0xA4u) = flags;
	MEM32(frame + 0xA8u) = hit;
	esi = MEM32(frame + 0xA0u);
	eax = MEM32(frame + 0x98u) * 3u;
	MEM32(frame + 0x80u) = MEM32(frame + 0xA4u) & 4u;
	distance_2 = MEMF(MEM32(frame + 0x94u) + 0x18u);
	edx = esi + eax * 2u;
	hit_2 = MEM32(frame + 0xA8u);
	eax = 0u;
	MEM32(frame + 0x64u) = edx;
	MEM32(frame + 0x48u) = 0u;
	RayHit_distance(hit_2) = distance_2;
	if (esi == edx)
	{
		g_esp = g_esp + 0xACu;
		return eax;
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
		ecx = vertices_2 + MEM16(esi) * 3u * 4u;
		eax = vertices_2 + MEM16(esi + 2u) * 3u * 4u;
		esi += 4u;
		stack = ecx;
		edx = vertices_2 + MEM16(esi) * 3u * 4u;
		ebx = eax;
		ecx = stack;
		eax = MEM32(frame + 0x6Cu);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ebx = edx;
		ecx = stack;
		eax = MEM32(frame + 0x7Cu);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		edx = MEM32(frame + 0x94u) + 0xCu;
		ebx = edx;
		ecx = MEM32(frame + 0x5Cu);
		eax = MEM32(frame + 0x74u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		ebx = MEM32(frame + 0x8Cu);
		ecx = MEM32(frame + 0x84u);
		MEMF(frame + 0x3Cu) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		ray_3 = MEM32(frame + 0x94u);
		ecx = stack;
		eax = MEM32(frame + 0x78u);
		f1 = x87_round((double)Ray_origin(ray_3)[1] - FLOAT_AT(ecx + 4u));
		t3 = x87_round((double)Ray_origin(ray_3)[2] - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round((double)Ray_origin(ray_3)[0] - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		ebx = MEM32(frame + 0x70u);
		ecx = MEM32(frame + 0x88u);
		eax = MEM32(frame + 0x68u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		esi += 2u;
		if (!(FLOAT_AT(frame + 0x3Cu) > 0.0001f))
		{
			if (MEM32(frame + 0x80u) == 0u || !(FLOAT_AT(frame + 0x3Cu) < -0.0001f))
			{
				if (esi == MEM32(frame + 0x64u))
					break;
				continue;
			}
			ebx = frame + 0x24u;
			ecx = frame + 0x18u;
			MEMF(frame + 0x40u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(frame + 0x40u);
			MEM32(frame + 0x58u) = MEM32(frame + 0x40u);
			if (f0 > 0.0f || FLOAT_AT(frame + 0x40u) < FLOAT_AT(frame + 0x3Cu))
			{
				if (esi == MEM32(frame + 0x64u))
					break;
				continue;
			}
			ebx = edx;
			ecx = frame + 0x30u;
			MEMF(frame + 0x4Cu) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(frame + 0x4Cu);
			MEM32(frame + 0x54u) = MEM32(frame + 0x4Cu);
			if (f0 > 0.0f || x87_round(FLOAT_AT(frame + 0x4Cu) + FLOAT_AT(frame + 0x40u)) < FLOAT_AT(frame + 0x3Cu))
			{
				if (esi == MEM32(frame + 0x64u))
					break;
				continue;
			}
		}
		else
		{
			ebx = frame + 0x24u;
			ecx = frame + 0x18u;
			MEMF(frame + 0x44u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(frame + 0x44u);
			MEM32(frame + 0x58u) = MEM32(frame + 0x44u);
			if (f0 < 0.0f || FLOAT_AT(frame + 0x44u) > FLOAT_AT(frame + 0x3Cu))
			{
				if (esi == MEM32(frame + 0x64u))
					break;
				continue;
			}
			ebx = edx;
			ecx = frame + 0x30u;
			MEMF(frame + 0x50u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(frame + 0x50u);
			MEM32(frame + 0x54u) = MEM32(frame + 0x50u);
			if (f0 < 0.0f || x87_round(FLOAT_AT(frame + 0x50u) + FLOAT_AT(frame + 0x44u)) > FLOAT_AT(frame + 0x3Cu))
			{
				if (esi == MEM32(frame + 0x64u))
					break;
				continue;
			}
		}
		stack_9C = (float)x87_round(1.0 / FLOAT_AT(frame + 0x3Cu));
		ebx = frame + 0xCu;
		ecx = frame + 0x30u;
		MEMF(frame + 0x60u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		f0 = x87_round(FLOAT_AT(frame + 0x60u) * stack_9C);
		stack = float_to_bits((float)f0);
		if (f0 >= 0.0f && x87_float(stack) <= (double)RayHit_distance(hit_2))
		{
			distance = stack;
			vector = edx;
			ray_2 = MEM32(frame + 0x94u);
			RayHit_u(hit_2) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x58u));
			RayHit_distance_BITS(hit_2) = distance;
			RayHit_v(hit_2) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x54u));
			MEM32(frame + 0x48u) = 1u;
			VectorScaleAdd(hit_2 + 4u, ray_2, vector, distance);
			if ((MEM8(frame + 0xA4u) & 2u) != 0u)
				Vector3CrossProduct(hit_2 + 0x10u, frame, frame + 0xCu);
		}
		if (esi == MEM32(frame + 0x64u))
			break;
	}
	eax = MEM32(frame + 0x48u);
	if (eax != 0u && (MEM8(frame + 0xA4u) & 2u) != 0u)
	{
		VectorNormalize(hit_2 + 0x10u, &ignored, &ignored64);
		eax = MEM32(frame + 0x48u);
	}
	g_esp = g_esp + 0xACu;
	return eax;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vertex = 0, vertices = 0, vertices_3 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (MeshLockVertexBuffer_Locals *)XBOX_PTR(frame);
	local->at_0 = handle;
	eax = local->at_0;
	edx = vcObjectCacheHandle;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			edx = eax;
			vc_class = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	vc_object_cache_handle = MEM32(edi + 8u);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 4u;
			return;
		}
		vcObjectCacheHandle = vc_object_cache_handle;
		vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		esi = vc_object_cache_data;
	}
	else
		esi = eax;
	if (esi == 0u)
	{
		g_esp = g_esp + 4u;
		return;
	}
	eax = 4u;
	if ((4u & MEM8(esi + 0x68u)) != 0u)
	{
		MEM32(edi + 0x13Cu) = MEM32(esi + 0x60u);
		MEM32(edi + 0x140u) = MEM32(esi + 0x64u);
		g_esp = g_esp + 4u;
		return;
	}
	if (MEM32(esi + 0x60u) == eax && MEM32(edi + 0x13Cu) == 0xFFFFFFFFu)
	{
		ebx = MEM32(esi + 0x6Cu);
		vertices = VertexBufferLockSpace(3u, ebx, frame);
		vertices_3 = vertices;
		vertex = VertexBufferLockVertex(MEM32(esi + 0x60u), MEM32(esi + 0x64u));
		VertexArrayCopyToPositionColorUv(vertex, vertices_3, ebx);
		DoNothing();
		DoNothing();
		ecx = local->at_0;
		MEM32(edi + 0x13Cu) = 3u;
		MEM32(edi + 0x140u) = ecx;
	}
	g_esp = g_esp + 4u;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[2];
	uint8_t gap_14[12];
	uint32_t at_20[8];
	uint32_t at_40[3];
	uint8_t gap_4C[12];
	uint32_t at_58[3];
	uint32_t at_64[6];
} MeshWriteVertexColors_Locals;

/* Walks the objects of a mesh and for each vertex writes a packed RGBA color built from float channels
   scaled by 255, transforming the vertex data through MeshApplyColorScaleOffset and
   LightListComputeColor. */
void MeshWriteVertexColors(uint32_t handle, uint32_t light_list, uint32_t light_count)
{
	MeshWriteVertexColors_Locals *local = NULL;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, lights_end = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vertex = 0;
	uint32_t stack = 0, stack_84 = 0, stack_88 = 0, light_count_2 = 0, light_list_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	local = (MeshWriteVertexColors_Locals *)XBOX_PTR(frame);
	light_list_2 = light_list;
	light_count_2 = light_count;
	handle_2 = handle;
	edx = vcObjectCacheHandle;
	if (handle_2 != edx)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			edi = vcObjectCacheData;
			stack_84 = 0u;
		}
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = edi;
			stack_84 = edi;
		}
	}
	else
	{
		edi = vcObjectCacheData;
		stack_84 = edi;
	}
	esi = stack_84;
	vc_object_cache_handle = MEM32(esi + 8u);
	if (vc_object_cache_handle != edx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x7Cu;
			return;
		}
		vcObjectCacheHandle = vc_object_cache_handle;
		vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		stack = vc_object_cache_data;
		edi = vc_object_cache_data;
	}
	else
		stack = edi;
	if (edi == 0u || (MEM8(edi + 0x68u) & 4u) != 0u)
	{
		g_esp = g_esp + 0x7Cu;
		return;
	}
	eax = MEM32(esi + 0x13Cu);
	if (eax == 0xFFFFFFFFu)
	{
		MeshLockVertexBuffer(handle_2);
		eax = MEM32(esi + 0x13Cu);
		if (eax == 0xFFFFFFFFu)
		{
			g_esp = g_esp + 0x7Cu;
			return;
		}
	}
	vertex = VertexBufferLockVertex(eax, MEM32(esi + 0x140u));
	edx = MEM32(edi + 0x60u);
	local->at_20[4] = vertex;
	vertex = VertexBufferLockVertex(edx, MEM32(edi + 0x64u));
	local->at_20[2] = vertex;
	eax = MEM32(edi + 8u);
	local->at_20[3] = light_list_2 + light_count_2 * 4u;
	local->at_C[0] = 0u;
	if ((int32_t)eax <= 0)
	{
		DoNothing();
		DoNothing();
		g_esp = g_esp + 0x7Cu;
		return;
	}
	do
	{
		ecx = MEM32(edi + 4u);
		eax = 0u;
		local->at_20[1] = 0u;
		if ((int32_t)ecx > 0)
		{
			local->at_C[1] = esi + 0xCu;
			for (;;)
			{
				ebx = MEM32(esi + 4u) * local->at_C[0] + eax;
				vc_object_cache_handle = MEM32(local->at_C[1]);
				if (vc_object_cache_handle != vcObjectCacheHandle)
				{
					if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					{
						ecx = MEM32(edi + 4u);
						esi = stack_84;
						edx = local->at_C[1] + 0x24u;
						eax = local->at_20[1] + 1u;
						local->at_20[1] = eax;
						local->at_C[1] = edx;
						if ((int32_t)eax < (int32_t)ecx)
							continue;
						break;
					}
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					esi = vc_object_cache_data;
				}
				else
					esi = vcObjectCacheData;
				if (esi == 0u)
				{
					ecx = MEM32(edi + 4u);
					esi = stack_84;
					edx = local->at_C[1] + 0x24u;
					eax = local->at_20[1] + 1u;
					local->at_20[1] = eax;
					local->at_C[1] = edx;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					break;
				}
				eax_2 = (uint16_t)MEM32(esi + 0x34u);
				if ((eax_2 & 0x40u) != 0u && ((eax_2 >> 8) & 4u) != 0u)
				{
					ecx = MEM32(edi + 4u);
					esi = stack_84;
					edx = local->at_C[1] + 0x24u;
					eax = local->at_20[1] + 1u;
					local->at_20[1] = eax;
					local->at_C[1] = edx;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					break;
				}
				MeshApplyColorScaleOffset(esi, frame + 0x14u, frame);
				eax = MEM32(edi + 0x7Cu);
				edx = ebx * 3u;
				edi = MEM32(eax + edx * 8u + 0xCu);
				eax = MEM32(eax + edx * 8u);
				edx = local->at_20[4];
				local->at_20[0] = MEM32(esi + 0x30u);
				ebp = edx + eax * 3u * 8u;
				ebx = (eax << 5) + local->at_20[2];
				if ((MEM8(esi + 0x34u) & 0x40u) == 0u)
				{
					if ((int32_t)edi > 0)
					{
						stack_88 = edi;
						do
						{
							x86_rep_movs32(frame + 0x40u, ebx, 8u);
							edx = local->at_40[1];
							eax = local->at_40[2];
							local->at_64[0] = local->at_40[0];
							lights_end = local->at_20[3];
							local->at_64[1] = edx;
							local->at_64[2] = eax;
							eax = LightListComputeColor(frame + 0x40u, frame + 0x4Cu, frame + 0x14u, frame, local->at_20[0], light_list_2, lights_end);
							edx = local->at_58[0];
							local->at_64[3] = eax;
							local->at_64[5] = local->at_58[1];
							edi = ebp;
							t1 = stack_88;
							local->at_64[4] = edx;
							ebp += 0x18u;
							ebx += 0x20u;
							x86_rep_movs32(edi, frame + 0x64u, 6u);
							stack_88 = t1 - 1u;
						} while (t1 != 1u);
					}
				}
				else
				{
					Vector3Copy(frame, esi);
					local->at_20[6] = x87_fist((float)x87_round(x87_float(local->at_20[0]) * 255.0), 0x20u);
					local->at_20[7] = x87_fist((float)x87_round((double)local->at_0[0] * 255.0), 0x20u);
					local->at_20[5] = x87_fist((float)x87_round((double)local->at_0[1] * 255.0), 0x20u);
					local->at_58[2] = x87_fist((float)x87_round((double)local->at_0[2] * 255.0), 0x20u);
					eax = (((((local->at_20[6] << 8) + local->at_20[7]) << 8) + local->at_20[5]) << 8) + local->at_58[2];
					if ((int32_t)edi > 0)
					{
						edx = edi;
						do
						{
							x86_rep_movs32(frame + 0x64u, ebp, 6u);
							edi = ebp;
							t2 = edx;
							edx = t2 - 1u;
							local->at_64[3] = eax;
							ebp += 0x18u;
							x86_rep_movs32(edi, frame + 0x64u, 6u);
						} while (t2 != 1u);
					}
				}
				edi = stack;
				ecx = MEM32(edi + 4u);
				esi = stack_84;
				edx = local->at_C[1] + 0x24u;
				eax = local->at_20[1] + 1u;
				local->at_20[1] = eax;
				local->at_C[1] = edx;
				if ((int32_t)eax < (int32_t)ecx)
					continue;
				break;
			}
		}
		ecx = MEM32(edi + 8u);
		eax = local->at_C[0] + 1u;
		local->at_C[0] = eax;
	} while ((int32_t)eax < (int32_t)ecx);
	DoNothing();
	DoNothing();
	g_esp = g_esp + 0x7Cu;
}

/* Resolves the object and sets texture stage states and the texture factor from arg0, using
   vcRenderTextureStageStates, vcRenderStates and D3DDevice_SetRenderState_TextureFactor. */
void MeshSetTextureFactor(uint32_t vc_object_cache_handle, uint32_t alpha)
{
	uint16_t eax = 0;
	uint32_t d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, d3_d_dirty_flags_3 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, render_state_stack_index = 0, texture_stage_state_stack_offset = 0, value = 0, value_2 = 0, value_3 = 0, value_4 = 0, vc_object_cache_data = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	ebx = 0u;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == ebx || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			edx = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			edx = vc_object_cache_data;
		}
	}
	else
		edx = vcObjectCacheData;
	eax = (uint16_t)MEM32(edx + 0x34u);
	f0 = x87_round(x87_float(alpha) * 255.0);
	if ((eax & 0x40u) == 0u || ((eax >> 8) & 4u) != 0u)
	{
		edi = vcRenderTextureStageStates(50);
		edx = vcRenderTextureStageStates(48);
		eax_2 = vcTextureStageStateStackTop + 1u;
		texture_stage_state_stack_offset = (eax_2 * 3u) << 2;
		esi = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x12u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edi;
		eax_2++;
		texture_stage_state_stack_offset = (eax_2 * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x13u;
		value = vcRenderStates(148);
		ebp = vcRenderTextureStageStates(51);
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ebp;
		eax_2++;
		texture_stage_state_stack_offset = (eax_2 * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x10u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edx;
		edx = vcRenderTextureStageStates(47);
		eax_2++;
		texture_stage_state_stack_offset = (eax_2 * 3u) << 2;
		eax_2++;
		vcTextureStageStateStackTop = eax_2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 1u;
		eax_2 = (eax_2 * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0xFu;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edx;
		ecx = vcRenderTextureStageStates(44);
		value_2 = vcRenderStates(59);
		MEM32(eax_2 + TextureStageStateStack_VA) = 1u;
		MEM32(eax_2 + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0xCu;
		MEM32(eax_2 + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ecx;
		render_state_stack_index = vcRenderStateStackTop + 1u;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x94u;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value;
		render_state_stack_index++;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x3Bu;
		vcRenderStateStackTop = render_state_stack_index;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_2;
		edx = 3u;
		eax_2 = (x87_ftol(f0) << 24) | (value & 0xFFFFFFu);
		t1 = edi;
		edi = 0x800u;
		if (t1 != 3u)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(50) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(50) = edx;
		}
		if (ebp != esi)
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
		if (eax_2 != value)
		{
			vcRenderStates(148) = eax_2;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00135982u, 1, eax_2);
		}
	}
	else
	{
		value_3 = vcRenderStates(148);
		value_4 = vcRenderStates(59);
		esi = vcRenderTextureStageStates(19);
		render_state_stack_index = vcRenderStateStackTop + 1u;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x94u;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_3;
		render_state_stack_index++;
		RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x3Bu;
		RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_4;
		vcRenderStateStackTop = render_state_stack_index;
		eax_2 = vcTextureStageStateStackTop + 1u;
		texture_stage_state_stack_offset = (eax_2 * 3u) << 2;
		MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = ebx;
		eax_2++;
		vcTextureStageStateStackTop = eax_2;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x13u;
		MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = esi;
		eax_2 = (eax_2 * 3u) << 2;
		MEM32(eax_2 + TextureStageStateStack_VA) = ebx;
		ebx = vcRenderTextureStageStates(16);
		MEM32(eax_2 + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x10u;
		MEM32(eax_2 + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ebx;
		eax_2 = (x87_ftol(x87_round(f0 * FLOAT_AT(edx + 0x30u))) << 24) | (value_3 & 0xFFFFFFu);
		edx = 3u;
		if (esi != 3u)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(19) = edx;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(19) = edx;
		}
		ecx = 4u;
		if (ebx != 4u)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(16) = ecx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(16) = ecx;
		}
		if (eax_2 != value_3)
		{
			vcRenderStates(148) = eax_2;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001357A8u, 1, eax_2);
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
	uint32_t eax = 0, edx_2 = 0, vc_mesh = 0;

	vc_mesh = object;
	edx = vcMeshFreeResources(edx, vc_mesh);
	g_edx = edx;
	x86_call(crt_free, 0x0013FDB9u, 1, vcMesh_sub_objects(vc_mesh));
	edx_2 = vcMesh_data_records(vc_mesh);
	g_edx = edx_2;
	x86_call(crt_free, 0x0013FDC2u, 1, edx_2);
	edx_2 = g_edx;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013FDC8u, 1, vc_mesh);
	eax = g_eax;
	return eax;
}

/* The vcMesh size in bytes: 0xB8, 0x80 for each sub-object (+0x10), 0x94 for each data record (+0x14)
   and the size of the mesh data (MeshGetDataSize). */
uint32_t vcMesh_GetSize(uint32_t object)
{
	uint32_t data_count = 0, eax = 0, esi = 0, sub_object_count = 0, vc_mesh = 0;

	vc_mesh = object;
	sub_object_count = vcMesh_sub_object_count(vc_mesh);
	esi = 0xB8u;
	if (sub_object_count != 0u)
		esi += sub_object_count << 7;
	data_count = vcMesh_data_count(vc_mesh);
	if (data_count != 0u)
		esi += data_count * 0x94u;
	eax = MeshGetDataSize(vc_mesh);
	eax += esi;
	return eax;
}

/* Reads arg2 records of 0x80 bytes from file arg0 into arg1, using vcFileReadBytes for the first 0x20
   bytes and vcFileReadU32 for two fields, then calls FileReadBox and FileReadU32Block on each record. */
uint32_t MeshReadSubObjectList(uint32_t edx, uint32_t file, uint32_t records, uint32_t count)
{
	uint32_t ebx = 0, esi = 0, file_2 = 0;
	uint32_t t1 = 0;

	ebx = count;
	if ((int32_t)ebx <= 0)
		return edx;
	file_2 = file;
	esi = records + 0x24u;
	do
	{
		vcFileReadBytes(file_2, esi - 0x24u, 0x20u);
		vcFileReadU32(file_2, esi - 4u);
		vcFileReadU32(file_2, esi);
		FileReadBox(file_2, esi + 4u);
		edx = FileReadU32Block(file_2, esi + 0x1Cu);
		esi += 0x80u;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	return edx;
}

/* The vcMesh class load: hands back 0 for a file older than version 0x12; otherwise reads its counts,
   its two boxes (FileReadBox), its sub-objects (MeshReadSubObjectList) and its data records
   (MeshReadData), then its chunk. Hands back 1. */
uint32_t vcMesh_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t count = 0, data_count_ptr = 0, data_records = 0, eax = 0, edx = 0, file_2 = 0, sub_object_count_ptr = 0, sub_objects = 0, vc_mesh = 0;
	uint32_t handle_3 = 0;

	handle_3 = handle;
	if (version < 0x12u)
		return 0u;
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
	eax = MEM32(sub_object_count_ptr);
	if ((int32_t)eax > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF06u, 2, eax, 0x80u);
		sub_objects = g_eax;
		edx = g_edx;
		count = MEM32(sub_object_count_ptr);
		vcMesh_sub_objects(vc_mesh) = sub_objects;
		edx = MeshReadSubObjectList(edx, file_2, sub_objects, count);
	}
	eax = MEM32(data_count_ptr);
	if ((int32_t)eax > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF28u, 2, eax, 0x94u);
		data_records = g_eax;
		count = MEM32(data_count_ptr);
		vcMesh_data_records(vc_mesh) = data_records;
		MeshReadData(file_2, data_records, count);
	}
	vcObjectLoadChunk(file_2, handle_3);
	return 1u;
}

/* The vcMesh class create: a zeroed mesh of 0xB8 bytes with its two boxes (+0x28 and +0x40) empty
   (FLT_MAX for the minimum, -FLT_MAX for the maximum). */
uint32_t vcMesh_Create(uint32_t edx)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013FF6Cu, 2, 1u, 0xB8u);
	eax = g_eax;
	MEM32(eax + 0x28u) = 0x7F7FFFFFu;
	MEM32(eax + 0x2Cu) = 0x7F7FFFFFu;
	MEM32(eax + 0x30u) = 0x7F7FFFFFu;
	MEM32(eax + 0x34u) = 0xFF7FFFFFu;
	MEM32(eax + 0x38u) = 0xFF7FFFFFu;
	MEM32(eax + 0x3Cu) = 0xFF7FFFFFu;
	MEM32(eax + 0x40u) = 0x7F7FFFFFu;
	MEM32(eax + 0x44u) = 0x7F7FFFFFu;
	MEM32(eax + 0x48u) = 0x7F7FFFFFu;
	MEM32(eax + 0x4Cu) = 0xFF7FFFFFu;
	MEM32(eax + 0x50u) = 0xFF7FFFFFu;
	MEM32(eax + 0x54u) = 0xFF7FFFFFu;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint16_t at_8;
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
	uint16_t ecx = 0;
	uint32_t eax = 0, frame = 0, version = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (vcMesh_Register_Locals *)XBOX_PTR(frame);
	edx = (edx & ~0xFFu) | MEM8(VcMeshText_VA + 0x6u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcMeshText_VA);
	ecx = MEM16(VcMeshText_VA + 0x4u);
	local->at_30[0] = 1u;
	local->at_30[3] = vcDefault_ReturnArg3_VA;
	local->at_54 = vcMesh_GetSize_VA;
	local->at_30[1] = vcMesh_Create_VA;
	local->at_48[1] = vcDefault_ReturnZero_VA;
	local->at_30[2] = vcMesh_Destroy_VA;
	local->at_30[4] = vcMesh_Load_VA;
	local->at_0[0] = 6u;
	local->at_0[1] = eax;
	local->at_8 = ecx;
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
	uint32_t bone_matrices = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, lod_range_count = 0, vc_mesh = 0, vc_multi_sub_object = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, saved_esi = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, bone_matrices_2 = 0, saved_ecx = 0, stack_1FFFFC = 0, stack_200000 = 0;
	uint32_t t3 = 0, t8 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (SkinMeshVertices_Locals *)XBOX_PTR(frame);
	vc_multi_sub_object = multi_sub;
	bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	vc_mesh = mesh;
	esi = group_index * 0x138u + vcMultiSubObject_groups(vc_multi_sub_object) + 0x130u;
	lod_range_count = vcMesh_lod_range_count(vc_mesh);
	eax = lod_range_count * level;
	bone_matrices_2 = bone_matrices;
	ecx = (eax << 4) + vcMesh_skin_ranges(vc_mesh);
	saved_esi = esi;
	saved_ecx = ecx;
	stack_54 = vcMesh_index_ranges(vc_mesh) + eax * 3u * 8u;
	stack_48 = 0u;
	if ((int32_t)lod_range_count <= 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	for (;;)
	{
		eax = MEM32(stack_54);
		ebp = vcMesh_vertex_remap(vc_mesh) + eax * 4u;
		eax = (eax * 3u) << 2;
		edi = (MEM32(ecx + 4u) << 5) + vcMesh_skin_vertices(vc_mesh);
		edx = MEM32(esi) + eax;
		esi = MEM32(esi + 4u) + eax;
		eax = MEM32(ecx);
		stack_1FFFFC = edi;
		if ((int32_t)eax > 0)
		{
			stack_4C = frame;
			stack_40 = frame + 0xCu;
			stack_50 = eax;
			do
			{
				stack_200000 = (MEM32(edi + 0x18u) << 6) + bone_matrices_2;
				eax = stack_4C;
				ebx = stack_200000;
				ecx = stack_1FFFFC;
				f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
				t1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				eax = stack_40;
				ebx = stack_200000;
				ecx = edi + 0xCu;
				f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u))));
				t2 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t2;
				i = 0u;
				if ((int32_t)MEM32(edi + 0x1Cu) > 0)
				{
					do
					{
						eax = (MEM32(ebp) * 3u) << 2;
						MEMF(eax + edx) = (float)(double)local->at_0[0];
						ebp += 4u;
						MEMF(eax + edx + 4u) = (float)(double)local->at_0[1];
						MEMF(eax + edx + 8u) = (float)(double)local->at_0[2];
						MEMF(eax + esi) = (float)(double)local->at_C[0];
						MEMF(eax + esi + 4u) = (float)(double)local->at_C[1];
						MEMF(eax + esi + 8u) = (float)(double)local->at_C[2];
						i++;
					} while ((int32_t)i < (int32_t)MEM32(edi + 0x1Cu));
				}
				t3 = stack_50;
				edi += 0x20u;
				stack_1FFFFC = edi;
				stack_50 = t3 - 1u;
			} while (t3 != 1u);
			vc_mesh = mesh;
			ecx = saved_ecx;
		}
		eax = MEM32(ecx + 8u);
		edi = (MEM32(ecx + 0xCu) << 6) + vcMesh_blend_vertices(vc_mesh);
		if ((int32_t)eax > 0)
		{
			stack_40 = frame;
			stack_3C = frame + 0xCu;
			stack_38 = frame + 0x18u;
			stack = frame + 0x24u;
			stack_4C = eax;
			do
			{
				stack_1FFFFC = float_to_bits((float)x87_round(1.0 - FLOAT_AT(edi + 0x3Cu)));
				stack_200000 = (MEM32(edi + 0x30u) << 6) + bone_matrices_2;
				eax = stack_40;
				ebx = stack_200000;
				ecx = edi;
				f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
				t4 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t4;
				eax = stack_3C;
				ebx = stack_200000;
				ecx = edi + 0x18u;
				f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u))));
				t5 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				stack_200000 = (MEM32(edi + 0x34u) << 6) + bone_matrices_2;
				eax = stack_38;
				ebx = stack_200000;
				ecx = edi + 0xCu;
				f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
				t6 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				eax = stack;
				ebx = stack_200000;
				ecx = edi + 0x24u;
				f1 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u))));
				t7 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				i = 0u;
				local->at_0[0] = (float)x87_round(x87_round((double)local->at_18[0] * x87_float(stack_1FFFFC)) + x87_round((double)local->at_0[0] * FLOAT_AT(edi + 0x3Cu)));
				local->at_0[1] = (float)x87_round(x87_round((double)local->at_0[1] * FLOAT_AT(edi + 0x3Cu)) + x87_round((double)local->at_18[1] * x87_float(stack_1FFFFC)));
				local->at_0[2] = (float)x87_round(x87_round((double)local->at_0[2] * FLOAT_AT(edi + 0x3Cu)) + x87_round((double)local->at_18[2] * x87_float(stack_1FFFFC)));
				local->at_C[0] = (float)x87_round(x87_round((double)local->at_24[0] * x87_float(stack_1FFFFC)) + x87_round((double)local->at_C[0] * FLOAT_AT(edi + 0x3Cu)));
				local->at_C[1] = (float)x87_round(x87_round((double)local->at_C[1] * FLOAT_AT(edi + 0x3Cu)) + x87_round((double)local->at_24[1] * x87_float(stack_1FFFFC)));
				local->at_C[2] = (float)x87_round(x87_round((double)local->at_C[2] * FLOAT_AT(edi + 0x3Cu)) + x87_round((double)local->at_24[2] * x87_float(stack_1FFFFC)));
				if ((int32_t)MEM32(edi + 0x38u) > 0)
				{
					do
					{
						eax = (MEM32(ebp) * 3u) << 2;
						MEMF(eax + edx) = (float)(double)local->at_0[0];
						ebp += 4u;
						MEMF(eax + edx + 4u) = (float)(double)local->at_0[1];
						MEMF(eax + edx + 8u) = (float)(double)local->at_0[2];
						MEMF(eax + esi) = (float)(double)local->at_C[0];
						MEMF(eax + esi + 4u) = (float)(double)local->at_C[1];
						MEMF(eax + esi + 8u) = (float)(double)local->at_C[2];
						i++;
					} while ((int32_t)i < (int32_t)MEM32(edi + 0x38u));
				}
				t8 = stack_4C;
				edi += 0x40u;
				stack_4C = t8 - 1u;
			} while (t8 != 1u);
			vc_mesh = mesh;
			ecx = saved_ecx;
		}
		eax = stack_48 + 1u;
		ecx += 0x10u;
		stack_48 = eax;
		saved_ecx = ecx;
		stack_54 = stack_54 + 0x18u;
		if (vcMesh_lod_range_count(vc_mesh) <= (int32_t)eax)
			break;
		esi = saved_esi;
	}
	g_esp = g_esp + 0x30u;
}

typedef volatile struct
{
	uint32_t at_0[9];
	uint32_t sort_handle;
	uint32_t at_28;
	uint32_t at_2C[16];
} MeshDrawIndexed_Locals;

/* Resolves the object-cache entries at +0x40 and +0x44 of the object in esi_2, sets the transform matrix
   from the first and, unless bit 0 of the second's +0x38 byte is set (in which case it falls back to
   RenderCachedObjectGeometry), walks the 0x138-byte mesh entries at +0xC8/+0xCC and draws each one with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
uint32_t MeshDrawIndexed(uint32_t camera, uint32_t item)
{
	MeshDrawIndexed_Locals *local = NULL;
	uint32_t camera_2 = 0, draw_record = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, sort_handle = 0, vc_class = 0, vc_object_cache_data = 0;
	uint32_t count = 0, more_lights = 0, lights = 0, item_2 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	local = (MeshDrawIndexed_Locals *)XBOX_PTR(frame);
	item_2 = item;
	edx = vcObjectCacheHandle;
	draw_record = item;
	object = DrawRecord_object(draw_record);
	if (object != edx)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ebp = 0u;
		}
		else
		{
			edx = object;
			vc_class = vcClassByType(object >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ebp = eax;
	}
	sort_handle = DrawRecord_sort_handle(draw_record);
	local->at_0[0] = ebp;
	if (sort_handle != edx)
	{
		if (sort_handle == 0u || (sort_handle & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0xACu;
			return eax;
		}
		vcObjectCacheHandle = sort_handle;
		vc_object_cache_data = MEM32((sort_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(sort_handle >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		local->at_0[3] = vc_object_cache_data;
		eax = vc_object_cache_data;
	}
	else
		local->at_0[3] = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0xACu;
		return eax;
	}
	if ((MEM8(eax + 0x38u) & 1u) != 0u)
	{
		eax = RenderCachedObjectGeometry(camera, draw_record);
		g_esp = g_esp + 0xACu;
		return eax;
	}
	eax = DrawRecord_part(draw_record) * 9u;
	local->sort_handle = DrawRecord_sort_handle(draw_record);
	camera_2 = camera;
	RenderMaterialBind(ebp + eax * 4u + 0x47Cu, camera_2, &ignored, &ignored_2);
	local->at_2C[0] = MEM32(ebp);
	local->at_2C[1] = MEM32(ebp + 0xCu);
	local->at_2C[2] = MEM32(ebp + 0x18u);
	local->at_2C[3] = 0u;
	local->at_2C[4] = MEM32(ebp + 4u);
	local->at_2C[5] = MEM32(ebp + 0x10u);
	local->at_2C[6] = MEM32(ebp + 0x1Cu);
	local->at_2C[7] = 0u;
	local->at_2C[8] = MEM32(ebp + 8u);
	local->at_2C[9] = MEM32(ebp + 0x14u);
	local->at_2C[10] = MEM32(ebp + 0x20u);
	local->at_2C[11] = 0u;
	local->at_2C[12] = MEM32(ebp + 0x24u);
	local->at_2C[13] = MEM32(ebp + 0x28u);
	local->at_2C[14] = MEM32(ebp + 0x2Cu);
	local->at_2C[15] = 0x3F800000u;
	ecx = MEM32(ebp + 0xC8u);
	eax = MEM32(ebp + 0xCCu);
	local->at_0[8] = eax;
	local->at_0[6] = 0u;
	if ((int32_t)ecx <= 0)
	{
		g_esp = g_esp + 0xACu;
		return eax;
	}
	ebx = eax + 0x134u;
	local->at_0[4] = ebx;
	do
	{
		eax = MEM32(eax);
		if (eax != 0u && (MEM8(ebx - 0x128u) & 4u) == 0u)
		{
			vcObjectCacheResolve(&eax, &ignored_3);
			edi = eax;
			esi = 0u;
			i = 0u;
			if ((int32_t)MEM32(edi + 8u) > 0)
			{
				edx = edi + 0x18u;
				do
				{
					if (FLOAT_AT(edx) < 0.0f || FLOAT_AT(edx) > FLOAT_AT(item_2 + 0x50u))
						break;
					esi += MEM32(edi + 4u);
					i++;
					edx += 4u;
				} while ((int32_t)i < (int32_t)MEM32(edi + 8u));
			}
			if ((int32_t)esi < (int32_t)MEM32(edi + 0xCu))
			{
				edx = local->at_0[3];
				eax = MEM8(edi + 0x68u) >> 2;
				local->at_28 = MEM32(ebx - 0x130u);
				eax &= 1u;
				if ((MEM8(edx + 0x34u) & 0x40u) != 0u || eax != 0u)
				{
					count = 0u;
					more_lights = 0u;
					lights = 0u;
				}
				else
				{
					count = 3u;
					more_lights = ebp + 0xE4u;
					lights = ebp + 0xD8u;
				}
				LightEnableFromObjectLists(lights, more_lights, count);
				eax = MEM32(ebx - 0x12Cu);
				local->at_0[7] = 0u;
				if ((int32_t)eax > 0)
				{
					eax = (esi * 3u) << 3;
					local->at_0[5] = eax;
					local->at_0[2] = ebx - 0x124u;
					do
					{
						if (local->sort_handle == MEM32(local->at_0[2]))
						{
							esi = MEM32(edi + 0x7Cu) + eax;
							if ((MEM8(edi) & 1u) == 0u)
								VertexBufferSetStream(MEM32(edi + 0x60u));
							else
							{
								edx = MEM32(esi);
								ebp = MEM32(edi + 0xB0u);
								eax = (edx * 3u) << 2;
								ecx = MEM32(ebx - 4u) + eax;
								local->at_0[1] = 0u;
								if (ebp != 0u)
									local->at_0[1] = ebp + edx * 8u;
								ebp = MEM32(edi + 0xB4u);
								if (ebp == 0u)
								{
									VertexBufferFillPositionNormalUv(MEM32(esi + 0xCu), ecx, MEM32(ebx) + eax, local->at_0[1]);
									ebp = local->at_0[0];
								}
								else
								{
									VertexBufferFillPositionColorUv(MEM32(esi + 0xCu), ecx, local->at_0[1], ebp + edx * 4u);
									ebp = local->at_0[0];
								}
							}
							if ((MEM8(edi) & 1u) == 0u)
							{
								MatrixMultiply4x4(frame + 0x6Cu, (local->at_28 << 6) + MEM32(ebp + 0xD0u), frame + 0x2Cu);
								TransformSetOrDefault(frame + 0x6Cu);
							}
							else
								TransformSetOrDefault(frame + 0x2Cu);
							if ((MEM8(edi) & 1u) == 0u)
							{
								VertexBufferSetStream(MEM32(edi + 0x60u));
								eax = MEM32(edi + 0x64u) + MEM32(esi);
							}
							else
							{
								edx = MEM32(esi);
								ecx = MEM32(ebx - 4u);
								ebx = MEM32(edi + 0xB0u);
								eax = (edx * 3u) << 2;
								ebp = 0u;
								ecx += eax;
								if (ebx != 0u)
									ebp = ebx + edx * 8u;
								ebx = MEM32(edi + 0xB4u);
								if (ebx == 0u)
								{
									ebx = local->at_0[4];
									eax = VertexBufferFillPositionNormalUv(MEM32(esi + 0xCu), ecx, MEM32(ebx) + eax, ebp);
									ebp = local->at_0[0];
								}
								else
								{
									eax = VertexBufferFillPositionColorUv(MEM32(esi + 0xCu), ecx, ebp, ebx + edx * 4u);
									ebp = local->at_0[0];
									ebx = local->at_0[4];
								}
							}
							x86_call(D3DDevice_SetIndices, 0x00141E86u, 2, 0u, eax);
							x86_call(D3DDevice_DrawIndexedVertices, 0x00141E95u, 3, 5u, MEM32(esi + 0x10u), MEM32(esi + 0x14u));
							eax = local->at_0[5];
						}
						edx = MEM32(ebx - 0x12Cu);
						ecx = local->at_0[7] + 1u;
						eax += 0x18u;
						esi = local->at_0[2] + 0x24u;
						local->at_0[7] = ecx;
						local->at_0[5] = eax;
						local->at_0[2] = esi;
					} while ((int32_t)ecx < (int32_t)edx);
				}
			}
		}
		edx = MEM32(ebp + 0xC8u);
		ecx = local->at_0[6] + 1u;
		eax = local->at_0[8] + 0x138u;
		ebx += 0x138u;
		local->at_0[6] = ecx;
		local->at_0[8] = eax;
		local->at_0[4] = ebx;
	} while ((int32_t)ecx < (int32_t)edx);
	g_esp = g_esp + 0xACu;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8[5];
} MeshDrawBezierSurface_Locals;

/* Looks up the object and its linked object list, then calls LightEnableFromObjectLists,
   TextureStageBind, D3DDevice_SetIndices and TransformSetOrDefault, locks the vertex buffer with
   VertexBufferLockSpace, writes cubic-Bezier-interpolated vertices tinted with the object's color at
   0xC0..0xC8, and finishes with VertexBufferSetStream and D3DDevice_DrawVertices. */
uint32_t MeshDrawBezierSurface(uint32_t item)
{
	MeshDrawBezierSurface_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, item_2 = 0, subdivisions = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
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
			esi = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	subdivisions = vcSplineObjectGetSubdivisions();
	ecx = vcObjectCacheHandle;
	ebp = subdivisions;
	eax = MEM32(esi + 0xBCu);
	local->at_8[3] = ebp;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	t1 = MEM32(ebx);
	local->at_8[1] = ebx;
	if ((int32_t)t1 > 0)
	{
		eax = MEM32(ebx + 4u);
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		LightEnableFromObjectLists(0u, 0u, 0u);
		TextureStageBind(0u, 0u, 0u);
		x86_call(D3DDevice_SetIndices, 0x00142FF5u, 2, 0u, 0u);
		TransformSetOrDefault(item_2);
		local->at_8[4] = x87_fist(x87_float(0x437F0000u), 0x20u);
		local->at_8[2] = x87_fist((float)x87_round(FLOAT_AT(esi + 0xC0u) * 255.0), 0x20u);
		local->at_8[0] = x87_fist((float)x87_round(FLOAT_AT(esi + 0xC4u) * 255.0), 0x20u);
		local->at_4.u = x87_fist((float)x87_round(FLOAT_AT(esi + 0xC8u) * 255.0), 0x20u);
		edi = (((((local->at_8[4] << 8) + local->at_8[2]) << 8) + local->at_8[0]) << 8) + local->at_4.u;
		ecx = MEM32(ebx + 4u);
		esi = 1u;
		local->at_8[4] = 1u;
		if ((int32_t)ecx > 0)
		{
			eax = MEM32(ebx + 0x28u) + 0x24u;
			do
			{
				if ((MEM8(eax) & 1u) != 0u)
					esi += ebp;
				t2 = ecx;
				ecx = t2 - 1u;
				esi++;
				eax += 0x2Cu;
			} while (t2 != 1u);
			local->at_8[4] = esi;
		}
		eax = VertexBufferLockSpace(2u, esi, frame);
		MEM32(eax) = MEM32(MEM32(ebx + 0x28u));
		MEM32(eax + 4u) = MEM32(MEM32(ebx + 0x28u) + 4u);
		MEM32(eax + 8u) = MEM32(MEM32(ebx + 0x28u) + 8u);
		MEM32(eax + 0xCu) = edi;
		ecx = MEM32(ebx + 4u);
		edx = 0u;
		local->at_8[2] = 0u;
		local->at_4.f = (float)x87_round(1.0 / (double)(int32_t)(ebp + 1u));
		eax += 0x18u;
		if ((int32_t)ecx <= 0)
		{
			DoNothing();
			VertexBufferSetStream(2u);
			x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, 4u, local->at_0, esi);
			eax = g_eax;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		do
		{
			esi = MEM32(ebx + 0x28u);
			if (MEM32(ebx + 8u) == 0u)
				ecx = esi + edx + 0x2Cu;
			else
			{
				t3 = ecx - 1u;
				ecx = esi;
				if (local->at_8[2] != t3)
					ecx = esi + edx + 0x2Cu;
			}
			if ((MEM8(esi + edx + 0x24u) & 1u) != 0u)
			{
				f0 = x87_float(local->at_4.u);
				local->at_8[0] = 0u;
				if ((int32_t)ebp >= 4)
				{
					ebx = 3u;
					do
					{
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						eax += 0x18u;
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi + edx))) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x18u)));
						MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x1Cu)));
						f2 = x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x14u))) + x87_round(f2 * FLOAT_AT(esi + edx + 8u)));
						f3 = x87_round(f3 * FLOAT_AT(esi + edx + 0x20u));
						MEM32(eax - 0xCu) = edi;
						MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						eax += 0x18u;
						MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi + edx))) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x18u)));
						MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x1Cu)));
						f2 = x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x14u))) + x87_round(f2 * FLOAT_AT(esi + edx + 8u)));
						f3 = x87_round(f3 * FLOAT_AT(esi + edx + 0x20u));
						MEM32(eax - 0xCu) = edi;
						MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(eax) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi + edx))) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x18u)));
						MEMF(eax + 4u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x1Cu)));
						f2 = x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x14u))) + x87_round(f2 * FLOAT_AT(esi + edx + 8u))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x20u)));
						MEM32(eax + 0xCu) = edi;
						ebp = local->at_8[0];
						eax += 0x18u;
						MEMF(eax - 0x10u) = (float)f2;
						local->at_8[0] = ebp + 4u;
						ebp = local->at_8[3];
						f0 = x87_round(f0 + x87_float(local->at_4.u));
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						ebx += 4u;
						eax += 0x18u;
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi + edx))) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x18u)));
						MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x1Cu)));
						f2 = x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x14u))) + x87_round(f2 * FLOAT_AT(esi + edx + 8u)));
						f3 = x87_round(f3 * FLOAT_AT(esi + edx + 0x20u));
						MEM32(eax - 0xCu) = edi;
						MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
					} while ((int32_t)ebx < (int32_t)ebp);
				}
				if ((int32_t)local->at_8[0] < (int32_t)ebp)
				{
					ebx = ebp - local->at_8[0];
					do
					{
						t4 = ebx;
						ebx = t4 - 1u;
						f1 = x87_round(1.0 - f0);
						f2 = x87_round(x87_round(f1 * f1) * f1);
						f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
						f4 = x87_round(f0 * f0);
						eax += 0x18u;
						stack_1FFFFC = (float)x87_round(x87_round(3.0 * f4) * f1);
						f4 = x87_round(f4 * f0);
						MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi + edx))) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x18u)));
						MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi + edx + 0x1Cu)));
						f2 = x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(stack_1FFFFC * FLOAT_AT(ecx + 0x14u))) + x87_round(f2 * FLOAT_AT(esi + edx + 8u)));
						f3 = x87_round(f3 * FLOAT_AT(esi + edx + 0x20u));
						MEM32(eax - 0xCu) = edi;
						MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
						f0 = x87_round(f0 + x87_float(local->at_4.u));
					} while (t4 != 1u);
					ebp = local->at_8[3];
				}
				ebx = local->at_8[1];
			}
			MEM32(eax) = MEM32(ecx);
			MEM32(eax + 4u) = MEM32(ecx + 4u);
			i = local->at_8[2];
			MEM32(eax + 8u) = MEM32(ecx + 8u);
			MEM32(eax + 0xCu) = edi;
			ecx = MEM32(ebx + 4u);
			edx += 0x2Cu;
			i++;
			local->at_8[2] = i;
			eax += 0x18u;
		} while ((int32_t)i < (int32_t)ecx);
		esi = local->at_8[4];
		DoNothing();
		VertexBufferSetStream(2u);
		x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, 4u, local->at_0, esi);
		eax = g_eax;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	g_esp = g_esp + 0x1Cu;
	return eax;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	float at_C[3];
} MeshTransformSkinnedVertices_Locals;

/* Transforms vertex positions by the per-entry 3x4 matrices reached through arg0's tables at
   +0xA0/+0xA4/+0xAC, blending two transforms with the weight at +0x3C, and writes each 24-byte vertex
   (x, y, z and 0xFFFFFFFF) into the buffer at ebp_2, adding the count to the global vertex counter at
   0x23D39C. */
void MeshTransformSkinnedVertices(uint32_t ecx, uint32_t mesh, uint32_t bone_matrices, uint32_t vertices)
{
	MeshTransformSkinnedVertices_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, matrix4x4 = 0, mesh_vertex = 0, vc_mesh = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_ecx = 0;
	float stack_200000 = 0;
	uint32_t t2 = 0, t5 = 0;
	double f1 = 0, t1 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (MeshTransformSkinnedVertices_Locals *)XBOX_PTR(frame);
	vc_mesh = mesh;
	mesh_vertex = vertices;
	edi = (ecx << 4) + vcMesh_skin_ranges(vc_mesh);
	esi = vcMesh_vertex_remap(vc_mesh) + MEM32(vcMesh_index_ranges(vc_mesh) + ecx * 3u * 8u) * 4u;
	ecx_2 = MEM32(edi);
	edx = (MEM32(edi + 4u) << 5) + vcMesh_skin_vertices(vc_mesh);
	saved_ecx = ecx_2;
	if ((int32_t)ecx_2 > 0)
	{
		stack = frame;
		stack_24 = ecx_2;
		do
		{
			eax = stack;
			ebx = (MEM32(edx + 0x18u) << 6) + bone_matrices;
			ecx_2 = edx;
			f1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
			t1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
			MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			i = 0u;
			if ((int32_t)MEM32(edx + 0x1Cu) > 0)
			{
				do
				{
					eax = mesh_vertex + MEM32(esi) * 3u * 8u;
					MEM32(eax) = local->at_0[0].u;
					MEM32(eax + 4u) = local->at_0[1].u;
					MEM32(eax + 8u) = local->at_0[2].u;
					MEM32(eax + 0xCu) = 0xFFFFFFFFu;
					esi += 4u;
					i++;
				} while ((int32_t)i < (int32_t)MEM32(edx + 0x1Cu));
			}
			t2 = stack_24;
			edx += 0x20u;
			stack_24 = t2 - 1u;
		} while (t2 != 1u);
		vc_mesh = mesh;
		ecx_2 = saved_ecx;
	}
	SkinnedVertexCount = SkinnedVertexCount + ecx_2;
	ecx_2 = MEM32(edi + 8u);
	edx = (MEM32(edi + 0xCu) << 6) + vcMesh_blend_vertices(vc_mesh);
	saved_ecx = ecx_2;
	if ((int32_t)ecx_2 <= 0)
	{
		SkinnedVertexCount = SkinnedVertexCount + ecx_2;
		g_esp = g_esp + 0x18u;
		return;
	}
	stack = frame;
	stack_1C = frame + 0xCu;
	stack_28 = ecx_2;
	do
	{
		matrix4x4 = bone_matrices;
		stack_200000 = (float)x87_round(1.0 - FLOAT_AT(edx + 0x3Cu));
		eax = stack;
		ebx = (MEM32(edx + 0x30u) << 6) + matrix4x4;
		ecx_2 = edx;
		f1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t3 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		eax = stack_1C;
		ebx = (MEM32(edx + 0x34u) << 6) + matrix4x4;
		ecx_2 = edx + 0xCu;
		f1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t4 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		i = 0u;
		local->at_0[0].f = (float)x87_round(x87_round((double)local->at_C[0] * stack_200000) + x87_round(x87_float(local->at_0[0].u) * FLOAT_AT(edx + 0x3Cu)));
		local->at_0[1].f = (float)x87_round(x87_round(x87_float(local->at_0[1].u) * FLOAT_AT(edx + 0x3Cu)) + x87_round((double)local->at_C[1] * stack_200000));
		local->at_0[2].f = (float)x87_round(x87_round(x87_float(local->at_0[2].u) * FLOAT_AT(edx + 0x3Cu)) + x87_round((double)local->at_C[2] * stack_200000));
		if ((int32_t)MEM32(edx + 0x38u) > 0)
		{
			do
			{
				eax = mesh_vertex + MEM32(esi) * 3u * 8u;
				MEM32(eax) = local->at_0[0].u;
				MEM32(eax + 4u) = local->at_0[1].u;
				MEM32(eax + 8u) = local->at_0[2].u;
				MEM32(eax + 0xCu) = 0xFFFFFFFFu;
				esi += 4u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(edx + 0x38u));
		}
		t5 = stack_28;
		edx += 0x40u;
		stack_28 = t5 - 1u;
	} while (t5 != 1u);
	ecx_2 = saved_ecx;
	SkinnedVertexCount = SkinnedVertexCount + ecx_2;
	g_esp = g_esp + 0x18u;
}

/* Uses the vcGameTime delta since the stored time at 0x4738 to advance each of four motion slots at
   0x4728, wrapping each by its frame count and calling MotionFileBuildBoneMatrices with the slot's
   object handle. */
void MotionFileUpdateFrames(uint32_t vc_physique_manager)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, frames_update_time = 0, frames_update_time_2 = 0, vc_object_cache_handle = 0;
	float stack = 0, stack_8 = 0, stack_C = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0;

	frames_update_time = vcGameTime;
	frames_update_time_2 = vcPhysiqueManager_frames_update_time(vc_physique_manager);
	if (frames_update_time <= frames_update_time_2)
		return;
	edx = frames_update_time - frames_update_time_2;
	f0 = (double)(int32_t)edx;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	vcPhysiqueManager_frames_update_time(vc_physique_manager) = frames_update_time;
	ebx = vc_physique_manager + 0x2728u;
	esi = vc_physique_manager + 0x4728u;
	stack_C = (float)x87_round(f0 * 0.001f);
	ebp = 4u;
	do
	{
		vc_object_cache_handle = MEM32(esi - 0x4418u);
		if (vc_object_cache_handle != 0u)
		{
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					eax = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = eax;
				}
			}
			else
				eax = vcObjectCacheData;
			f0 = x87_round(x87_round(stack_C * FLOAT_AT(eax + 8u)) + FLOAT_AT(esi));
			stack_8 = (float)f0;
			MEMF(esi) = (float)f0;
			f1 = (double)(int32_t)MEM32(eax);
			stack = (float)f1;
			if (f1 <= f0)
				MEMF(esi) = (float)x87_CIfmod(0x1453B9u, stack_8, stack);
			MotionFileBuildBoneMatrices(MEM32(esi - 0x4418u), vcPhysiqueManager_object(vc_physique_manager), ebx, x87_ftol(FLOAT_AT(esi)));
		}
		esi += 4u;
		ebx += 0x800u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
}

typedef volatile struct
{
	uint32_t forward;    /* into Camera, at 0x290 */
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
	uint8_t eax_2 = 0;
	uint32_t camera_2 = 0, cosmetic_unit = 0, eax = 0, ecx = 0, forward = 0, forward_2 = 0, frame = 0, model_index = 0, plane_mask = 0, position = 0, state = 0, vc_physique_manager = 0;
	uint32_t stack_1FFFFC = 0, skip_mask = 0;
	uint32_t t1 = 0;
	double f0 = 0, t2 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (SceneBuildVisibleObjectLists_Locals *)XBOX_PTR(frame);
	MEM32(SceneVisibleCountByMesh_VA) = 0u;
	MEM32(SceneVisibleCountByMesh_VA + 0x4u) = 0u;
	MEM32(SceneVisibleCountByMesh_VA + 0x8u) = 0u;
	eax = SceneVisibleCountByMaterial_VA + 0x1u;
	MEM32(SceneVisibleCountByMesh_VA + 0xCu) = 0u;
	MEM32(SceneVisibleCountByLayer_VA) = 0u;
	do
	{
		ecx = 4u;
		do
		{
			MEM8(eax - 1u) = 0u;
			MEM8(eax) = 0u;
			MEM8(eax + 1u) = 0u;
			MEM8(eax + 2u) = 0u;
			t1 = ecx;
			ecx = t1 - 1u;
			eax += 4u;
		} while (t1 != 1u);
	} while ((int32_t)eax < 0x2B5EC1);
	camera_2 = camera;
	vc_physique_manager = manager;
	eax = BoxTestPlanes(camera_2 + 0x90u, vc_physique_manager + 0x60u, 0x40u);
	cosmetic_unit = vcPhysiqueManager_first_unit(vc_physique_manager);
	f0 = x87_round(1.0 / x87_round((double)vcPhysiqueManager_fade_far(vc_physique_manager) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)));
	skip_mask = eax;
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
		if (vcPhysiqueManager_models(vc_physique_manager)[(int32_t)model_index] != 0u && MEM32(vc_physique_manager + (CosmeticUnit_swatch_index(cosmetic_unit) + model_index * 4u) * 9u * 4u + 0xD0u) != 0u && vcPhysiqueManager_motions(vc_physique_manager)[CosmeticUnit_state(cosmetic_unit)] != 0u)
		{
			position = cosmetic_unit + 0x24u;
			local->at_C[0] = CosmeticUnit_position(cosmetic_unit)[0];
			local->at_C[1] = CosmeticUnit_position(cosmetic_unit)[1];
			local->at_C[2] = CosmeticUnit_position(cosmetic_unit)[2];
			plane_mask = PlaneSetClassifySphere(camera_2 + 0x90u, frame + 0xCu, skip_mask);
			if (plane_mask != 0u)
			{
				CosmeticUnit_alpha_BITS(cosmetic_unit) = 0xFFFFFFFFu;
				if (!((double)vcPhysiqueManager_fade_far(vc_physique_manager) > 0.0f))
				{
					ecx = CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
					eax_2 = MEM8(ecx);
					MEM8(ecx) = eax_2 + 1u;
					SceneVisibleObjects(((CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u) << 7) + eax_2) = cosmetic_unit;
					eax = CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u + SceneVisibleCountByMesh_VA;
					MEM8(eax) = MEM8(eax) + 1u;
					state = CosmeticUnit_state(cosmetic_unit);
					SceneVisibleCountByLayer(state) = SceneVisibleCountByLayer(state) + 1u;
				}
				else
				{
					forward = camera_2 + 0x290u;
					stack_1FFFFC = position;
					local->forward = forward;
					forward_2 = local->forward;
					ecx = stack_1FFFFC;
					t2 = x87_round(FLOAT_AT(forward_2 + 8u) * FLOAT_AT(ecx + 8u));
					local->at_4[0] = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(forward_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(forward_2) * FLOAT_AT(ecx))));
					f0 = x87_round(x87_round((double)local->at_4[0] - FLOAT_AT(forward + 0xCu)) * (double)Camera_field_of_view(camera_2));
					stack_1FFFFC = float_to_bits((float)f0);
					if (!(f0 > (double)vcPhysiqueManager_fade_far(vc_physique_manager)))
					{
						if (!(x87_float(stack_1FFFFC) > (double)vcPhysiqueManager_fade_near(vc_physique_manager)))
						{
							ecx = CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
							eax_2 = MEM8(ecx);
							MEM8(ecx) = eax_2 + 1u;
							SceneVisibleObjects(((CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u) << 7) + eax_2) = cosmetic_unit;
							eax = CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u + SceneVisibleCountByMesh_VA;
							MEM8(eax) = MEM8(eax) + 1u;
							state = CosmeticUnit_state(cosmetic_unit);
							SceneVisibleCountByLayer(state) = SceneVisibleCountByLayer(state) + 1u;
						}
						else
						{
							CosmeticUnit_alpha_BITS(cosmetic_unit) = (x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(x87_float(stack_1FFFFC) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)) * (double)local->at_4[1])) * 255.0)) << 24) | 0xFFFFFFu;
							ecx = CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
							eax_2 = MEM8(ecx);
							MEM8(ecx) = eax_2 + 1u;
							SceneVisibleObjects(((CosmeticUnit_swatch_index(cosmetic_unit) + (CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u) * 4u) << 7) + eax_2) = cosmetic_unit;
							eax = CosmeticUnit_model_index(cosmetic_unit) + CosmeticUnit_state(cosmetic_unit) * 4u + SceneVisibleCountByMesh_VA;
							MEM8(eax) = MEM8(eax) + 1u;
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
	uint32_t at_0[12];
	uint32_t at_30;
	uint32_t at_34[16];
} MeshDrawSkinnedVisibleObjects_Locals;

/* Draws a mesh object's visible parts: builds the visible lists (SceneBuildVisibleObjectLists), updates
   its motion frames (MotionFileUpdateFrames), and for each layer and mesh in the lists skins its
   vertices (MeshTransformSkinnedVertices) into the vertex buffer set 2 and draws each material's part
   after RenderMaterialBind. */
uint32_t MeshDrawSkinnedVisibleObjects(uint32_t camera, uint32_t arg1)
{
	MeshDrawSkinnedVisibleObjects_Locals *local = NULL;
	uint8_t eax_2 = 0;
	uint32_t camera_2 = 0, d3_d_dirty_flags = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vertices = 0, vertices_2 = 0;
	uint32_t stack = 0, camera_3 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1874u;
	frame = g_esp;
	local = (MeshDrawSkinnedVisibleObjects_Locals *)XBOX_PTR(frame);
	camera_3 = camera;
	vc_object_cache_handle = MEM32(arg1 + 0x40u);
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack = vc_object_cache_data;
		}
	}
	else
		stack = vcObjectCacheData;
	edi = stack;
	camera_2 = camera;
	SceneBuildVisibleObjectLists(edi, camera_2);
	MotionFileUpdateFrames(edi);
	LightEnableFromObjectLists(0u, 0u, 0u);
	eax = SceneVisibleCountByMesh_VA;
	local->at_0[7] = 0u;
	local->at_0[1] = SceneVisibleObjects_VA;
	local->at_0[0] = SceneVisibleCountByMaterial_VA;
	local->at_0[11] = SceneVisibleCountByMesh_VA;
	local->at_0[2] = edi + 0x2728u;
	do
	{
		if (SceneVisibleCountByLayer(local->at_0[7]) != 0u)
		{
			ecx = local->at_0[1];
			local->at_0[6] = eax;
			eax = local->at_0[0];
			local->at_0[3] = 0u;
			local->at_0[5] = eax;
			local->at_0[4] = ecx;
			local->at_0[8] = edi + 0xC0u;
			do
			{
				if (MEM8(local->at_0[6]) != 0u)
				{
					vc_object_cache_handle = MEM32(local->at_0[8]);
					if (vc_object_cache_handle != vcObjectCacheHandle)
					{
						if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
							esi = 0u;
						else
						{
							vcObjectCacheHandle = vc_object_cache_handle;
							vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
							vcObjectCacheData = vc_object_cache_data;
							esi = vc_object_cache_data;
						}
					}
					else
						esi = vcObjectCacheData;
					ebx = MEM32(esi + 0x7Cu);
					MeshTransformSkinnedVertices(0u, esi, local->at_0[2], frame + 0x74u);
					eax = MEM32(esi + 0xB0u);
					if (eax != 0u)
					{
						edx = MEM32(ebx + 0xCu);
						if ((int32_t)edx > 0)
						{
							ecx = frame + 0x88u;
							do
							{
								MEM32(ecx - 4u) = MEM32(eax);
								MEM32(ecx) = MEM32(eax + 4u);
								eax += 8u;
								t1 = edx;
								edx = t1 - 1u;
								ecx += 0x18u;
							} while (t1 != 1u);
						}
					}
					vertices = VertexBufferLockSpace(2u, MEM32(ebx + 0xCu), frame + 0x30u);
					ecx = (MEM32(ebx + 0xCu) * 3u) << 3;
					vertices_2 = vertices;
					eax_2 = (uint8_t)ecx;
					ecx = ecx >> 2;
					esi = frame + 0x74u;
					x86_rep_movs32(vertices_2, esi, ecx);
					x86_rep_movs8(vertices_2 + ecx * 4u, esi + ecx * 4u, 0u);
					DoNothing();
					VertexBufferSetStream(2u);
					x86_call(D3DDevice_SetIndices, 0x00145820u, 2, 0u, local->at_30);
					edi = local->at_0[4];
					esi = 0u;
					local->at_0[9] = 0u;
					local->at_0[10] = edi;
					do
					{
						ebp = MEM8(local->at_0[5] + esi);
						if (ebp != 0u)
						{
							RenderMaterialBind(stack + (local->at_0[3] + esi) * 9u * 4u + 0xD0u, camera_3, &ignored, &ignored_2);
							eax = 3u;
							if (vcRenderTextureStageStates(19) != 3u)
							{
								d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(19) = eax;
								D3D__DirtyFlags = d3_d_dirty_flags;
								D3D__TextureState(19) = eax;
							}
							eax = 4u;
							if (vcRenderTextureStageStates(16) != 4u)
							{
								d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(16) = eax;
								D3D__DirtyFlags = d3_d_dirty_flags;
								D3D__TextureState(16) = eax;
							}
							edx = 1u;
							if (vcRenderStates(59) != 1u)
							{
								vcRenderStates(59) = edx;
								g_ecx = 0x40304u;
								g_edx = edx;
								x86_call(D3DDevice_SetRenderState_Simple, 0x001458DAu, 0);
							}
							if ((int32_t)ebp > 0)
							{
								do
								{
									esi = MEM32(edi);
									local->at_34[0] = MEM32(esi);
									local->at_34[1] = MEM32(esi + 0xCu);
									local->at_34[2] = MEM32(esi + 0x18u);
									local->at_34[3] = 0u;
									local->at_34[4] = MEM32(esi + 4u);
									local->at_34[5] = MEM32(esi + 0x10u);
									local->at_34[6] = MEM32(esi + 0x1Cu);
									local->at_34[7] = 0u;
									local->at_34[8] = MEM32(esi + 8u);
									local->at_34[9] = MEM32(esi + 0x14u);
									local->at_34[10] = MEM32(esi + 0x20u);
									local->at_34[11] = 0u;
									local->at_34[12] = MEM32(esi + 0x24u);
									local->at_34[13] = MEM32(esi + 0x28u);
									local->at_34[14] = MEM32(esi + 0x2Cu);
									local->at_34[15] = 0x3F800000u;
									x86_call(D3DDevice_SetTransform, 0x00145969u, 2, 6u, frame + 0x34u);
									esi = MEM32(esi + 0x3Cu);
									if (esi != vcRenderStates(148))
									{
										vcRenderStates(148) = esi;
										x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00145980u, 1, esi);
									}
									x86_call(D3DDevice_DrawIndexedVertices, 0x0014598Fu, 3, 5u, MEM32(ebx + 0x10u), MEM32(ebx + 0x14u));
									t2 = ebp;
									ebp = t2 - 1u;
									edi += 4u;
								} while (t2 != 1u);
								esi = local->at_0[9];
							}
						}
						edi = local->at_0[10] + 0x200u;
						esi++;
						local->at_0[9] = esi;
						local->at_0[10] = edi;
					} while ((int32_t)esi < 4);
				}
				eax = local->at_0[3] + 4u;
				ebx = local->at_0[6] + 1u;
				esi = local->at_0[8] + 4u;
				edx = local->at_0[5] + 4u;
				local->at_0[4] = local->at_0[4] + 0x800u;
				local->at_0[6] = ebx;
				local->at_0[3] = eax;
				local->at_0[8] = esi;
				local->at_0[5] = edx;
			} while ((int32_t)eax < 0x10);
			edi = stack;
			eax = local->at_0[11];
		}
		ebx = local->at_0[0] + 0x10u;
		esi = local->at_0[1] + 0x2000u;
		edx = local->at_0[2] + 0x800u;
		local->at_0[7] = local->at_0[7] + 1u;
		eax += 4u;
		local->at_0[11] = eax;
		local->at_0[0] = ebx;
		local->at_0[1] = esi;
		local->at_0[2] = edx;
	} while ((int32_t)eax < 0x2B5E80);
	g_esp = g_esp + 0x1874u;
	return eax;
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
	uint8_t edx = 0;
	uint32_t eax = 0, range_count = 0, vc_mesh = 0;

	vc_mesh = mesh;
	edx = (uint8_t)MEM32(vcMesh_flags_VA(vc_mesh));
	range_count = vcMesh_range_count(vc_mesh);
	eax = ((vcMesh_triangle_count(vc_mesh) + range_count * 4u) * 3u) << 1;
	if ((edx & 1u) != 0u)
		eax += (vcMesh_vertex_count(vc_mesh) + (range_count + (vcMesh_rigid_vertex_count(vc_mesh) + vcMesh_blend_vertex_count(vc_mesh) * 2u) * 2u) * 4u) * 4u;
	if ((edx & 2u) != 0u)
		eax += (MeshAnimation_frame_count(vcMesh_animation_VA(vc_mesh)) * 3u * 8u + 0xCu) * vcMesh_vertex_count(vc_mesh);
	return eax;
}

/* Frees the mesh's buffers at offsets 0x78 and 0x7C with crt_free, and when the mesh's flag byte has bit
   1 set frees the extra buffers 0xA0 through 0xB4, and when bit 2 is set releases the two objects at
   0x90 and 0x94 with D3DResourceReleaseIfSet and clears them. */
uint32_t vcMeshFreeResources(uint32_t edx, uint32_t mesh)
{
	uint32_t edx_2 = 0, ignored = 0, vc_mesh = 0;

	vc_mesh = mesh;
	g_edx = edx;
	x86_call(crt_free, 0x00145ADEu, 1, vcMesh_indices(vc_mesh));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00145AE7u, 1, vcMesh_index_ranges(vc_mesh));
	edx = g_edx;
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
	{
		edx_2 = vcMesh_skin_ranges(vc_mesh);
		g_edx = edx_2;
		x86_call(crt_free, 0x00145AFCu, 1, edx_2);
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B08u, 1, vcMesh_skin_vertices(vc_mesh));
		edx_2 = g_edx;
		g_edx = edx_2;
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
	uint32_t object_2 = 0;

	object_2 = object;
	if ((MEM8(object_2) & 2u) == 0u)
		return 0u;
	return MEM32(object_2 + 0x80u);
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[4];
	uint32_t at_8[3];
	uint32_t at_14[4];
} vcMesh_LoadChunk_Locals;

/* The vcMesh class's chunk load (vcMesh_GetChunkVersion's chunk): reads the mesh's vertex count (+0x6C),
   its triangles' indices (+0x78) and one index range for each of its sub-objects (+0x7C), then by its
   flags the tables of bit 1, the two vertex buffers of bit 2 it makes and fills (VertexBufferCreate), or
   else its vertices into the shared vertex space (VertexBufferLockSpace). Hands back 1. */
uint32_t vcMesh_LoadChunk(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t mesh, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcMesh_LoadChunk_Locals *local = NULL;
	uint32_t animation = 0, count_2 = 0, eax = 0, ebx = 0, edx = 0, esi = 0, first_vertex = 0, first_vertex_2 = 0, frame = 0, ignored = 0, index_ranges = 0, index_ranges_2 = 0, indices = 0, mesh_skin_range = 0, rigid_vertex_count_ptr = 0, triangle_count_ptr = 0, vc_mesh = 0, vertex_buffer = 0, vertex_count_ptr = 0, vertices = 0, vertices_2 = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (vcMesh_LoadChunk_Locals *)XBOX_PTR(frame);
	local->at_8[0] = arg0;
	local->at_8[1] = arg1;
	local->at_8[2] = arg2;
	local->at_14[0] = mesh;
	local->at_14[1] = arg4;
	local->at_14[2] = arg5;
	local->at_14[3] = arg6;
	esi = local->at_8[1];
	vc_mesh = local->at_14[0];
	vcFileReadU32(esi, vc_mesh + 0x68u);
	vertex_count_ptr = vc_mesh + 0x6Cu;
	vcFileReadU32(esi, vertex_count_ptr);
	triangle_count_ptr = vc_mesh + 0x70u;
	vcFileReadU32(esi, triangle_count_ptr);
	vcFileReadU32(esi, vc_mesh + 0x74u);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_malloc, 0x00145BD4u, 1, (MEM32(triangle_count_ptr) * 3u) << 1);
	indices = g_eax;
	count_2 = MEM32(triangle_count_ptr) * 3u;
	vcMesh_indices(vc_mesh) = indices;
	vcFileReadU16s(esi, indices, count_2);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_calloc, 0x00145BEFu, 2, vcMesh_range_count(vc_mesh), 0x18u);
	index_ranges_2 = g_eax;
	vcMesh_index_ranges(vc_mesh) = index_ranges_2;
	ebx = 0u;
	stack = 0u;
	if (vcMesh_range_count(vc_mesh) > 0)
	{
		do
		{
			vcFileReadU32(esi, vcMesh_index_ranges(vc_mesh) + ebx);
			vcFileReadU32(esi, vcMesh_index_ranges(vc_mesh) + ebx + 4u);
			vcFileReadU32(esi, vcMesh_index_ranges(vc_mesh) + ebx + 0xCu);
			vcFileReadU32(esi, vcMesh_index_ranges(vc_mesh) + ebx + 8u);
			vcFileReadU32(esi, vcMesh_index_ranges(vc_mesh) + ebx + 0x10u);
			index_ranges = vcMesh_index_ranges(vc_mesh);
			MEM32(index_ranges + ebx + 0x14u) = vcMesh_indices(vc_mesh) + MEM32(index_ranges + ebx + 4u) * 2u;
			ebx += 0x18u;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < vcMesh_range_count(vc_mesh));
	}
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
	{
		rigid_vertex_count_ptr = vc_mesh + 0x98u;
		vcFileReadU32(esi, rigid_vertex_count_ptr);
		vcFileReadU32(esi, rigid_vertex_count_ptr + 4u);
		edx = vcMesh_range_count(vc_mesh);
		local->at_0 = MEM32(vertex_count_ptr);
		eax = MEM32(rigid_vertex_count_ptr);
		stack = edx;
		if (eax == 0u)
			MEM32(rigid_vertex_count_ptr + 0xCu) = 0u;
		else
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CAEu, 2, eax, 0x20u);
			eax = g_eax;
			edx = g_edx;
			MEM32(rigid_vertex_count_ptr + 0xCu) = eax;
		}
		eax = MEM32(rigid_vertex_count_ptr + 4u);
		if (eax == 0u)
			MEM32(rigid_vertex_count_ptr + 0x10u) = 0u;
		else
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CCCu, 2, eax, 0x40u);
			eax = g_eax;
			edx = g_edx;
			MEM32(rigid_vertex_count_ptr + 0x10u) = eax;
		}
		g_edx = edx;
		x86_call(crt_calloc, 0x00145CE7u, 2, stack, 0x10u);
		eax = g_eax;
		edx = local->at_0;
		MEM32(rigid_vertex_count_ptr + 8u) = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x00145CF6u, 2, edx, 4u);
		eax = g_eax;
		mesh_skin_range = MEM32(rigid_vertex_count_ptr + 8u);
		MEM32(rigid_vertex_count_ptr + 0x14u) = eax;
		vcFileReadIfOpen(esi, mesh_skin_range, (uint32_t)vcMesh_range_count(vc_mesh) << 4);
		vcFileReadU32s(esi, MEM32(rigid_vertex_count_ptr + 0x14u), MEM32(vertex_count_ptr));
		vcFileReadIfOpen(esi, MEM32(rigid_vertex_count_ptr + 0xCu), MEM32(rigid_vertex_count_ptr) << 5);
		vcFileReadIfOpen(esi, MEM32(rigid_vertex_count_ptr + 0x10u), MEM32(rigid_vertex_count_ptr + 4u) << 6);
		if ((MEM8(vcMesh_format_flags_VA(vc_mesh)) & 8u) != 0u)
		{
			edx = (MEM32(vertex_count_ptr) * vcMesh_texture_set_count(vc_mesh)) << 3;
			g_edx = edx;
			x86_call(crt_malloc, 0x00145D53u, 1, edx);
			eax = g_eax;
			MEM32(rigid_vertex_count_ptr + 0x18u) = eax;
			FileReadPairs(esi, eax, MEM32(vertex_count_ptr) * vcMesh_texture_set_count(vc_mesh));
		}
		if ((MEM8(vcMesh_format_flags_VA(vc_mesh)) & 4u) != 0u)
		{
			edx = MEM32(vertex_count_ptr) << 2;
			g_edx = edx;
			x86_call(crt_malloc, 0x00145D7Au, 1, edx);
			eax = g_eax;
			MEM32(rigid_vertex_count_ptr + 0x1Cu) = eax;
			vcFileReadU32s(esi, eax, MEM32(vertex_count_ptr));
		}
	}
	if ((vcMesh_flags(vc_mesh) & 2u) != 0u)
	{
		animation = vc_mesh + 0x80u;
		vcFileReadU32(esi, animation);
		vcFileReadU32(esi, animation + 4u);
		vcFileReadU32(esi, animation + 8u);
		vcFileReadU32(esi, animation + 0xCu);
		edx = g_edx;
		eax = MEM32(animation + 4u) * MEM32(vertex_count_ptr);
		local->at_0 = eax;
		VertexBufferCreate(eax, 0x18u, &vertex_buffer, &ignored, &edx);
		MEM32(animation + 0x10u) = vertex_buffer;
		g_edx = edx;
		x86_call(D3DVertexBuffer_Lock2, 0x00145DE4u, 2, vertex_buffer, 0u);
		eax = g_eax;
		edx = g_edx;
		vcFileReadIfOpen(esi, eax, (local->at_0 * 3u) << 3);
		eax = MEM32(vertex_count_ptr);
		local->at_0 = eax;
		VertexBufferCreate(eax, 0xCu, &vertex_buffer, &ignored, &edx);
		MEM32(animation + 0x14u) = vertex_buffer;
		x86_call(D3DVertexBuffer_Lock2, 0x00145E1Au, 2, vertex_buffer, 0u);
		eax = g_eax;
		vcFileReadIfOpen(esi, eax, (local->at_0 * 3u) << 2);
	}
	if ((vcMesh_flags(vc_mesh) & 7u) != 0u)
	{
		vcMesh_first_vertex(vc_mesh) = 0xFFFFFFFFu;
		vcMesh_vertex_buffer_set(vc_mesh) = -1;
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	if ((MEM8(vcMesh_format_flags_VA(vc_mesh)) & 4u) == 0u)
	{
		vertices_2 = VertexBufferLockSpace(4u, MEM32(vertex_count_ptr), frame + 0x14u);
		first_vertex_2 = local->at_14[0];
		vertices = vertices_2;
		vcMesh_vertex_buffer_set(vc_mesh) = 4;
		vcMesh_first_vertex(vc_mesh) = first_vertex_2;
		vcFileReadU32(esi, frame);
		vcFileReadIfOpen(esi, vertices, MEM32(vertex_count_ptr) << 5);
	}
	else
	{
		vertices_2 = VertexBufferLockSpace(3u, MEM32(vertex_count_ptr), frame + 0x14u);
		first_vertex = local->at_14[0];
		vertices = vertices_2;
		vcMesh_vertex_buffer_set(vc_mesh) = 3;
		vcMesh_first_vertex(vc_mesh) = first_vertex;
		vcFileReadU32(esi, frame);
		vcFileReadIfOpen(esi, vertices, (MEM32(vertex_count_ptr) * 3u) << 3);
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
	uint32_t eax = 0, ecx = 0, edx_2 = 0, esi = 0, first_vertex_2 = 0, frame = 0, frame_a = 0, frame_b = 0, frame_buffer = 0, frame_count = 0, static_buffer = 0, vc_morph = 0;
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
						edx_2 = 0u;
						ecx = 0u;
						MEM32(frame + 0x18u) = 0u;
					}
					else
					{
						edx_2 = vcMorph_frame_a(vc_morph);
						ecx = vcMorph_frame_b(vc_morph);
						MEMF(frame + 0x18u) = vcMorph_blend(vc_morph);
					}
				}
				else
				{
					frame_b = vcMorph_frame_b(vc_morph);
					f0 = stack;
					frame_a = vcMorph_frame_a(vc_morph);
					MEM32(frame + 0x1Cu) = frame_a;
					eax = x87_ftol(f0);
					edx_2 = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, frame_b - frame_a + 1u);
					ecx = edx_2 + 1u;
					if (ecx == frame_b + 1u)
						ecx = frame_a;
				}
			}
			else
			{
				frame_count = MeshAnimation_frame_count(animation);
				eax = x87_ftol(stack);
				edx_2 = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, frame_count);
				ecx = edx_2 + 1u;
				if (ecx == frame_count)
					ecx = 0u;
			}
		}
		else
		{
			frame_count = MeshAnimation_frame_count(animation);
			MEM32(frame + 0x1Cu) = frame_count;
			if (!((double)(int32_t)MEM32(frame + 0x1Cu) < stack))
			{
				eax = x87_ftol(stack);
				edx_2 = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, frame_count);
				ecx = edx_2 + 1u;
				if (ecx == frame_count)
				{
					ecx = edx_2;
					MEM32(frame + 0x18u) = 0u;
				}
			}
			else
			{
				edx_2 = frame_count - 1u;
				ecx = edx_2;
				MEM32(frame + 0x18u) = 0u;
			}
		}
	}
	else
	{
		esi = MeshAnimation_frame_count(animation) - 1u;
		eax = x87_ftol(stack);
		edx_2 = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, esi * 2u);
		if ((int32_t)edx_2 <= (int32_t)esi)
		{
			ecx = edx_2 + 1u;
			if ((int32_t)esi < (int32_t)ecx)
				ecx = esi * 2u - ecx;
		}
		else
		{
			edx_2 = esi * 2u - edx_2;
			ecx = edx_2 - 1u;
		}
	}
	esi = MeshAnimation_vertex_count(animation);
	frame_buffer = MeshAnimation_frame_buffer(animation);
	eax = esi;
	esi = esi * ecx;
	static_buffer = MeshAnimation_static_buffer(animation);
	MEM32(frame + 0x38u) = ((esi + first_vertex_2) * 3u) << 3;
	MEM32(frame + 0x2Cu) = ((eax * edx_2 + first_vertex_2) * 3u) << 3;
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
	uint32_t at_1C[4];
} vcMeshSetShaderConstants_Locals;

/* Builds a position and a scale vector from the mesh, resolves the object at offset 0x1F4 through
   vcObjectCacheHandle, vcObjectCacheData and vcClassByType, and uploads them as vertex shader constants
   0x73, 0x74 and 0x75 with D3DDevice_SetVertexShaderConstant1. */
uint32_t vcMeshSetShaderConstants(uint32_t object, uint32_t material)
{
	vcMeshSetShaderConstants_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edx = 0, emissive = 0, frame = 0, ignored = 0, ignored_2 = 0, vc_material = 0, vc_material_2 = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (vcMeshSetShaderConstants_Locals *)XBOX_PTR(frame);
	stack = object;
	LevelAmbientColorGet(frame, &ignored, &ignored_2);
	vc_material_2 = material;
	ebx = frame;
	emissive = vc_material_2 + 0x24u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(emissive + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(emissive + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(emissive));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	local->at_18.f = vcMaterial_alpha(vc_material_2);
	g_ecx = 0x73u;
	g_edx = frame + 0xCu;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146107u, 0);
	vc_object_cache_handle = MEM32(stack + 0x1F4u);
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	local->at_18.u = 0x3F800000u;
	local->at_1C[0] = 0u;
	local->at_1C[1] = 0u;
	local->at_1C[2] = 0u;
	local->at_1C[3] = 0x3F800000u;
	if (vc_object_cache_handle != 0u)
	{
		if (vc_object_cache_handle != vcObjectCacheHandle)
		{
			if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				eax = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		stack = eax;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			local->at_1C[0] = MEM32(eax + 0xCu);
			local->at_1C[1] = MEM32(eax + 0x10u);
			local->at_1C[2] = MEM32(eax + 0x14u);
			ebx = stack;
			vc_material = material;
			eax = frame + 0xCu;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * (double)ColorRGB_green(vcMaterial_diffuse_VA(vc_material)));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)ColorRGB_blue(vcMaterial_diffuse_VA(vc_material)));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * (double)ColorRGB_red(vcMaterial_diffuse_VA(vc_material)));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
		}
	}
	g_ecx = 0x74u;
	g_edx = frame + 0x1Cu;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001461F2u, 0);
	edx = frame + 0xCu;
	g_ecx = 0x75u;
	g_edx = edx;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146200u, 0);
	g_esp = g_esp + 0x2Cu;
	return edx;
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
uint32_t MeshDrawIndexedGeometry(uint32_t edx, uint32_t object, uint32_t arg1, uint32_t material, uint32_t batch, uint32_t camera, uint32_t item)
{
	MeshDrawIndexedGeometry_Locals *local = NULL;
	uint32_t batch_2 = 0, camera_2 = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, edi = 0, esi = 0, frame = 0, item_2 = 0, material_3 = 0, shader_handle = 0, shader_handle_2 = 0, vc_object = 0;
	uint32_t saved_arg1 = 0, object_2 = 0;
	float stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	local = (MeshDrawIndexedGeometry_Locals *)XBOX_PTR(frame);
	object_2 = object;
	saved_arg1 = arg1;
	g_edx = edx;
	x86_call(D3DDevice_SetIndices, 0x00146223u, 2, 0u, 0u);
	edx = g_edx;
	material_3 = material;
	vc_object = object_2;
	ebx = saved_arg1;
	if ((MEM8(material_3 + 0x34u) & 0x40u) != 0u || (MEM8(ebx + 8u) & 4u) != 0u)
	{
		edx = VertexShaderSelectSlot(edx, 3u);
		shader_handle_2 = VertexShaderGetHandle(3u);
		esi = shader_handle_2;
	}
	else
	{
		VertexShaderSelectSlot(edx, 4u);
		shader_handle_2 = VertexShaderGetHandle(4u);
		esi = shader_handle_2;
		edx = vcMeshSetShaderConstants(vc_object, material_3);
	}
	batch_2 = batch;
	shader_handle = esi;
	camera_2 = camera;
	ebx += 0x20u;
	f0 = vcMeshSubmitGeometry(Camera_time(camera_2), vc_object + 0x200u, edx, ebx, MEM32(batch_2), shader_handle);
	stack = (float)f0;
	item_2 = item;
	Matrix4x4MultiplyTransposed(frame + 0x10u, item_2, camera_2 + 0x210u);
	g_ecx = 0x60u;
	g_edx = frame + 0x10u;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x001462C8u, 0);
	local->at_0[1] = (float)x87_round(1.0 - stack);
	local->at_0[0] = stack;
	local->at_8[0] = 0u;
	local->at_8[1] = 0x3F800000u;
	g_ecx = 0x64u;
	g_edx = frame;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001462FCu, 0);
	Matrix4x4MultiplyTransposed(frame + 0x50u, item_2, camera_2 + 0x150u);
	g_ecx = 0x6Cu;
	g_edx = frame + 0x50u;
	x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00146321u, 1, 0xCu);
	eax = vcRenderStates(93);
	esi = 0u;
	vcVertexShaderInUse = 0u;
	edi = 0x2000u;
	if (eax != 0u)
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
	eax = x86_call(D3DDevice_SetVertexShaderInput, 0x00146397u, 3, esi, esi, esi);
	g_esp = g_esp + 0x90u;
	return eax;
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
