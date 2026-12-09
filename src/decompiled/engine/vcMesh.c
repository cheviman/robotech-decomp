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
	uint32_t color_2 = 0, color_rgb = 0, material_2 = 0;

	material_2 = material;
	color_2 = color;
	MEMF(color_2) = (float)x87_round(x87_round((double)LevelAmbientColor(0) * FLOAT_AT(material_2)) + FLOAT_AT(material_2 + 0x24u));
	MEMF(color_2 + 4u) = (float)x87_round(x87_round((double)LevelAmbientColor(1) * FLOAT_AT(material_2 + 4u)) + FLOAT_AT(material_2 + 0x28u));
	MEMF(color_2 + 8u) = (float)x87_round(x87_round((double)LevelAmbientColor(2) * FLOAT_AT(material_2 + 8u)) + FLOAT_AT(material_2 + 0x2Cu));
	color_rgb = base_color;
	ColorRGB_red_BITS(color_rgb) = MEM32(material_2);
	ColorRGB_green_BITS(color_rgb) = MEM32(material_2 + 4u);
	ColorRGB_blue_BITS(color_rgb) = MEM32(material_2 + 8u);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, vector = 0;
	uint32_t stack = 0;
	float stack_9C = 0;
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
	ecx = MEM32(MEM32(frame + 0x94u) + 0x18u);
	edx = esi + eax * 2u;
	edi = MEM32(frame + 0xA8u);
	eax = 0u;
	MEM32(frame + 0x64u) = edx;
	MEM32(frame + 0x48u) = 0u;
	MEM32(edi) = ecx;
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
	ebp = MEM32(frame + 0x9Cu);
	MEM32(frame + 0x88u) = frame;
	MEM32(frame + 0x70u) = frame + 0x24u;
	MEM32(frame + 0x68u) = frame + 0x30u;
	for (;;)
	{
		ecx = ebp + MEM16(esi) * 3u * 4u;
		eax = ebp + MEM16(esi + 2u) * 3u * 4u;
		esi += 4u;
		stack = ecx;
		edx = ebp + MEM16(esi) * 3u * 4u;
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
		ebx = MEM32(frame + 0x94u);
		ecx = stack;
		eax = MEM32(frame + 0x78u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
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
		if (f0 >= 0.0f && x87_float(stack) <= FLOAT_AT(edi))
		{
			eax = stack;
			vector = edx;
			edx = MEM32(frame + 0x94u);
			MEMF(edi + 0x1Cu) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x58u));
			MEM32(edi) = eax;
			MEMF(edi + 0x20u) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x54u));
			MEM32(frame + 0x48u) = 1u;
			VectorScaleAdd(edi + 4u, edx, vector, eax);
			if ((MEM8(frame + 0xA4u) & 2u) != 0u)
				Vector3CrossProduct(edi + 0x10u, frame, frame + 0xCu);
		}
		if (esi == MEM32(frame + 0x64u))
			break;
	}
	eax = MEM32(frame + 0x48u);
	if (eax != 0u && (MEM8(frame + 0xA4u) & 2u) != 0u)
	{
		VectorNormalize(edi + 0x10u, &ignored, &ignored64);
		eax = MEM32(frame + 0x48u);
	}
	g_esp = g_esp + 0xACu;
	return eax;
}

/* Resolves the object through vcObjectCacheData and, when its vertex buffer is writable, locks it with
   VertexBufferLockSpace and VertexBufferLockVertex and records the lock in fields 0x13C and 0x140. */
void MeshLockVertexBuffer(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	MEM32(frame) = handle;
	eax = MEM32(frame);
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
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	ecx = MEM32(edi + 8u);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 4u;
			return;
		}
		vcObjectCacheHandle = ecx;
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
		vcObjectCacheData = ecx;
		esi = ecx;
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
		eax = VertexBufferLockSpace(3u, ebx, frame);
		ebp = eax;
		eax = VertexBufferLockVertex(MEM32(esi + 0x60u), MEM32(esi + 0x64u));
		VertexArrayCopyToPositionColorUv(eax, ebp, ebx);
		DoNothing();
		DoNothing();
		ecx = MEM32(frame);
		MEM32(edi + 0x13Cu) = 3u;
		MEM32(edi + 0x140u) = ecx;
	}
	g_esp = g_esp + 4u;
}

/* Walks the objects of a mesh and for each vertex writes a packed RGBA color built from float channels
   scaled by 255, transforming the vertex data through MeshApplyColorScaleOffset and
   LightListComputeColor. */
void MeshWriteVertexColors(uint32_t handle, uint32_t light_list, uint32_t light_count)
{
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, lights_end = 0;
	uint32_t stack = 0, stack_84 = 0, stack_88 = 0, saved_light_count = 0, saved_light_list = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	saved_light_list = light_list;
	saved_light_count = light_count;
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
			eax = vcClassByType(handle_2 >> 16);
			edx = handle_2;
			vcObjectCacheHandle = edx;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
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
	eax = MEM32(esi + 8u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x7Cu;
			return;
		}
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		stack = eax;
		edi = eax;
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
	eax = VertexBufferLockVertex(eax, MEM32(esi + 0x140u));
	edx = MEM32(edi + 0x60u);
	MEM32(frame + 0x30u) = eax;
	eax = VertexBufferLockVertex(edx, MEM32(edi + 0x64u));
	MEM32(frame + 0x28u) = eax;
	eax = MEM32(edi + 8u);
	MEM32(frame + 0x2Cu) = saved_light_list + saved_light_count * 4u;
	MEM32(frame + 0xCu) = 0u;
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
		MEM32(frame + 0x24u) = 0u;
		if ((int32_t)ecx > 0)
		{
			MEM32(frame + 0x10u) = esi + 0xCu;
			for (;;)
			{
				ebx = MEM32(esi + 4u) * MEM32(frame + 0xCu) + eax;
				eax = MEM32(MEM32(frame + 0x10u));
				if (eax != vcObjectCacheHandle)
				{
					if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					{
						ecx = MEM32(edi + 4u);
						esi = stack_84;
						edx = MEM32(frame + 0x10u) + 0x24u;
						eax = MEM32(frame + 0x24u) + 1u;
						MEM32(frame + 0x24u) = eax;
						MEM32(frame + 0x10u) = edx;
						if ((int32_t)eax < (int32_t)ecx)
							continue;
						break;
					}
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					esi = eax;
				}
				else
					esi = vcObjectCacheData;
				if (esi == 0u)
				{
					ecx = MEM32(edi + 4u);
					esi = stack_84;
					edx = MEM32(frame + 0x10u) + 0x24u;
					eax = MEM32(frame + 0x24u) + 1u;
					MEM32(frame + 0x24u) = eax;
					MEM32(frame + 0x10u) = edx;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					break;
				}
				eax_2 = (uint16_t)MEM32(esi + 0x34u);
				if ((eax_2 & 0x40u) != 0u && ((eax_2 >> 8) & 4u) != 0u)
				{
					ecx = MEM32(edi + 4u);
					esi = stack_84;
					edx = MEM32(frame + 0x10u) + 0x24u;
					eax = MEM32(frame + 0x24u) + 1u;
					MEM32(frame + 0x24u) = eax;
					MEM32(frame + 0x10u) = edx;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					break;
				}
				MeshApplyColorScaleOffset(esi, frame + 0x14u, frame);
				eax = MEM32(edi + 0x7Cu);
				edx = ebx * 3u;
				edi = MEM32(eax + edx * 8u + 0xCu);
				eax = MEM32(eax + edx * 8u);
				edx = MEM32(frame + 0x30u);
				MEM32(frame + 0x20u) = MEM32(esi + 0x30u);
				ebp = edx + eax * 3u * 8u;
				ebx = (eax << 5) + MEM32(frame + 0x28u);
				if ((MEM8(esi + 0x34u) & 0x40u) == 0u)
				{
					if ((int32_t)edi > 0)
					{
						stack_88 = edi;
						do
						{
							x86_rep_movs32(frame + 0x40u, ebx, 8u);
							edx = MEM32(frame + 0x44u);
							eax = MEM32(frame + 0x48u);
							MEM32(frame + 0x64u) = MEM32(frame + 0x40u);
							lights_end = MEM32(frame + 0x2Cu);
							MEM32(frame + 0x68u) = edx;
							MEM32(frame + 0x6Cu) = eax;
							eax = LightListComputeColor(frame + 0x40u, frame + 0x4Cu, frame + 0x14u, frame, MEM32(frame + 0x20u), saved_light_list, lights_end);
							edx = MEM32(frame + 0x58u);
							MEM32(frame + 0x70u) = eax;
							MEM32(frame + 0x78u) = MEM32(frame + 0x5Cu);
							edi = ebp;
							t1 = stack_88;
							MEM32(frame + 0x74u) = edx;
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
					MEM32(frame + 0x38u) = x87_fist((float)x87_round(FLOAT_AT(frame + 0x20u) * 255.0), 0x20u);
					MEM32(frame + 0x3Cu) = x87_fist((float)x87_round(FLOAT_AT(frame) * 255.0), 0x20u);
					MEM32(frame + 0x34u) = x87_fist((float)x87_round(FLOAT_AT(frame + 4u) * 255.0), 0x20u);
					MEM32(frame + 0x60u) = x87_fist((float)x87_round(FLOAT_AT(frame + 8u) * 255.0), 0x20u);
					eax = (((((MEM32(frame + 0x38u) << 8) + MEM32(frame + 0x3Cu)) << 8) + MEM32(frame + 0x34u)) << 8) + MEM32(frame + 0x60u);
					if ((int32_t)edi > 0)
					{
						edx = edi;
						do
						{
							x86_rep_movs32(frame + 0x64u, ebp, 6u);
							edi = ebp;
							t2 = edx;
							edx = t2 - 1u;
							MEM32(frame + 0x70u) = eax;
							ebp += 0x18u;
							x86_rep_movs32(edi, frame + 0x64u, 6u);
						} while (t2 != 1u);
					}
				}
				edi = stack;
				ecx = MEM32(edi + 4u);
				esi = stack_84;
				edx = MEM32(frame + 0x10u) + 0x24u;
				eax = MEM32(frame + 0x24u) + 1u;
				MEM32(frame + 0x24u) = eax;
				MEM32(frame + 0x10u) = edx;
				if ((int32_t)eax < (int32_t)ecx)
					continue;
				break;
			}
		}
		ecx = MEM32(edi + 8u);
		eax = MEM32(frame + 0xCu) + 1u;
		MEM32(frame + 0xCu) = eax;
	} while ((int32_t)eax < (int32_t)ecx);
	DoNothing();
	DoNothing();
	g_esp = g_esp + 0x7Cu;
}

/* Resolves the object and sets texture stage states and the texture factor from arg0, using
   vcRenderTextureStageStates, vcRenderStates and D3DDevice_SetRenderState_TextureFactor. */
void MeshSetTextureFactor(uint32_t eax, uint32_t alpha)
{
	uint16_t eax_3 = 0;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	ebx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
			edx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax_2 = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			edx = eax_2;
		}
	}
	else
		edx = vcObjectCacheData;
	eax_3 = (uint16_t)MEM32(edx + 0x34u);
	f0 = x87_round(x87_float(alpha) * 255.0);
	if ((eax_3 & 0x40u) == 0u || ((eax_3 >> 8) & 4u) != 0u)
	{
		edi = vcRenderTextureStageStates(50);
		edx = vcRenderTextureStageStates(48);
		eax_2 = vcTextureStageStateStackTop + 1u;
		ecx = (eax_2 * 3u) << 2;
		esi = 1u;
		MEM32(ecx + TextureStageStateStack_VA) = 1u;
		MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x12u;
		MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edi;
		eax_2++;
		ecx = (eax_2 * 3u) << 2;
		MEM32(ecx + TextureStageStateStack_VA) = 1u;
		MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x13u;
		ebx = vcRenderStates(148);
		ebp = vcRenderTextureStageStates(51);
		MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ebp;
		eax_2++;
		ecx = (eax_2 * 3u) << 2;
		MEM32(ecx + TextureStageStateStack_VA) = 1u;
		MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x10u;
		MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edx;
		edx = vcRenderTextureStageStates(47);
		eax_2++;
		ecx = (eax_2 * 3u) << 2;
		eax_2++;
		vcTextureStageStateStackTop = eax_2;
		MEM32(ecx + TextureStageStateStack_VA) = 1u;
		eax_2 = (eax_2 * 3u) << 2;
		MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0xFu;
		MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edx;
		ecx = vcRenderTextureStageStates(44);
		edx = vcRenderStates(59);
		MEM32(eax_2 + TextureStageStateStack_VA) = 1u;
		MEM32(eax_2 + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0xCu;
		MEM32(eax_2 + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ecx;
		eax_2 = vcRenderStateStackTop + 1u;
		RenderStateSave_state(RenderStateStack(eax_2)) = 0x94u;
		RenderStateSave_value(RenderStateStack(eax_2)) = ebx;
		eax_2++;
		RenderStateSave_state(RenderStateStack(eax_2)) = 0x3Bu;
		vcRenderStateStackTop = eax_2;
		RenderStateSave_value(RenderStateStack(eax_2)) = edx;
		edx = 3u;
		eax_2 = (x87_ftol(f0) << 24) | (ebx & 0xFFFFFFu);
		t1 = edi;
		edi = 0x800u;
		if (t1 != 3u)
		{
			ecx = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(50) = edx;
			D3D__DirtyFlags = ecx;
			D3D__TextureState(50) = edx;
		}
		if (ebp != esi)
		{
			ecx = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(51) = esi;
			D3D__DirtyFlags = ecx;
			D3D__TextureState(51) = esi;
		}
		ecx = 4u;
		if (vcRenderTextureStageStates(48) != 4u)
		{
			ebp = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(48) = ecx;
			D3D__DirtyFlags = ebp;
			D3D__TextureState(48) = ecx;
		}
		if (vcRenderTextureStageStates(47) != esi)
		{
			ecx = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(47) = esi;
			D3D__DirtyFlags = ecx;
			D3D__TextureState(47) = esi;
		}
		if (vcRenderTextureStageStates(44) != edx)
		{
			ecx = D3D__DirtyFlags | edi;
			vcRenderTextureStageStates(44) = edx;
			D3D__DirtyFlags = ecx;
			D3D__TextureState(44) = edx;
		}
		if (eax_2 != ebx)
		{
			vcRenderStates(148) = eax_2;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00135982u, 1, eax_2);
		}
	}
	else
	{
		edi = vcRenderStates(148);
		ecx = vcRenderStates(59);
		esi = vcRenderTextureStageStates(19);
		eax_2 = vcRenderStateStackTop + 1u;
		RenderStateSave_state(RenderStateStack(eax_2)) = 0x94u;
		RenderStateSave_value(RenderStateStack(eax_2)) = edi;
		eax_2++;
		RenderStateSave_state(RenderStateStack(eax_2)) = 0x3Bu;
		RenderStateSave_value(RenderStateStack(eax_2)) = ecx;
		vcRenderStateStackTop = eax_2;
		eax_2 = vcTextureStageStateStackTop + 1u;
		ecx = (eax_2 * 3u) << 2;
		MEM32(ecx + TextureStageStateStack_VA) = ebx;
		eax_2++;
		vcTextureStageStateStackTop = eax_2;
		MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x13u;
		MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = esi;
		eax_2 = (eax_2 * 3u) << 2;
		MEM32(eax_2 + TextureStageStateStack_VA) = ebx;
		ebx = vcRenderTextureStageStates(16);
		MEM32(eax_2 + TextureStageSave_state_VA(TextureStageStateStack_VA)) = 0x10u;
		MEM32(eax_2 + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ebx;
		eax_2 = (x87_ftol(x87_round(f0 * FLOAT_AT(edx + 0x30u))) << 24) | (edi & 0xFFFFFFu);
		edx = 3u;
		if (esi != 3u)
		{
			ecx = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(19) = edx;
			D3D__DirtyFlags = ecx;
			D3D__TextureState(19) = edx;
		}
		ecx = 4u;
		if (ebx != 4u)
		{
			edx = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(16) = ecx;
			D3D__DirtyFlags = edx;
			D3D__TextureState(16) = ecx;
		}
		if (eax_2 != edi)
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
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, edx = 0, file_2 = 0, vc_mesh = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	if (version < 0x12u)
		return 0u;
	file_2 = file;
	vc_mesh = object;
	vcFileReadU32(file_2, vc_mesh);
	vcFileReadU32(file_2, vc_mesh + 4u);
	vcFileReadU32(file_2, vc_mesh + 8u);
	vcFileReadU32(file_2, vc_mesh + 0xCu);
	ebx = vc_mesh + 0x10u;
	vcFileReadU32(file_2, ebx);
	ebp = vc_mesh + 0x14u;
	vcFileReadU32(file_2, ebp);
	vcFileReadU32s(file_2, vc_mesh + 0x18u, 4u);
	FileReadBox(file_2, vc_mesh + 0x28u);
	edx = FileReadBox(file_2, vc_mesh + 0x40u);
	eax = MEM32(ebx);
	if ((int32_t)eax > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF06u, 2, eax, 0x80u);
		eax = g_eax;
		edx = g_edx;
		count = MEM32(ebx);
		vcMesh_sub_objects(vc_mesh) = eax;
		edx = MeshReadSubObjectList(edx, file_2, eax, count);
	}
	eax = MEM32(ebp);
	if ((int32_t)eax > 0)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF28u, 2, eax, 0x94u);
		eax = g_eax;
		count = MEM32(ebp);
		vcMesh_data_records(vc_mesh) = eax;
		MeshReadData(file_2, eax, count);
	}
	vcObjectLoadChunk(file_2, saved_handle);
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

/* Registers the vcMesh class (type 6, file tag msh, room for 0x200 meshes, version 0x12, the chunk
   version vcMesh_GetChunkVersion hands back) with its callbacks and its chunk reader (vcMesh_LoadChunk). */
uint32_t vcMesh_Register(uint32_t edx)
{
	uint16_t ecx = 0;
	uint32_t eax = 0, frame = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	edx = (edx & ~0xFFu) | MEM8(VcMeshText_VA + 0x6u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcMeshText_VA);
	ecx = MEM16(VcMeshText_VA + 0x4u);
	MEM32(frame + 0x30u) = 1u;
	MEM32(frame + 0x3Cu) = vcDefault_ReturnArg3_VA;
	MEM32(frame + 0x54u) = vcMesh_GetSize_VA;
	MEM32(frame + 0x34u) = vcMesh_Create_VA;
	MEM32(frame + 0x4Cu) = vcDefault_ReturnZero_VA;
	MEM32(frame + 0x38u) = vcMesh_Destroy_VA;
	MEM32(frame + 0x40u) = vcMesh_Load_VA;
	MEM32(frame) = 6u;
	MEM32(frame + 4u) = eax;
	MEM16(frame + 8u) = ecx;
	MEM8(frame + 0xAu) = edx;
	MEM32(frame + 0x24u) = 0x68736Du;
	MEM32(frame + 0x28u) = 0x12u;
	eax = vcMesh_GetChunkVersion();
	MEM32(frame + 0x2Cu) = eax;
	MEM32(frame + 0x48u) = vcMesh_LoadChunk_VA;
	vcRegisterClass(frame, 0x200u);
	g_esp = g_esp + 0x5Cu;
	return edx;
}

/* Transforms a mesh's vertices by its bone matrices into two vertex buffers, blending each vertex by the
   bone weight from 1.0 - FLOAT_AT(bone + 0x3Cu) and writing the results through the index list at
   ebx+0xAC. */
void SkinMeshVertices(uint32_t multi_sub, uint32_t group_index, uint32_t level, uint32_t mesh)
{
	uint32_t bone_matrices = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, vc_mesh = 0, vc_multi_sub_object = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, saved_esi = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, saved_bone_matrices = 0, saved_ecx = 0, stack_1FFFFC = 0, stack_200000 = 0;
	uint32_t t3 = 0, t8 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	vc_multi_sub_object = multi_sub;
	bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	vc_mesh = mesh;
	esi = group_index * 0x138u + vcMultiSubObject_groups(vc_multi_sub_object) + 0x130u;
	edx = MEM32(vc_mesh + 0x4u);
	eax = edx * level;
	saved_bone_matrices = bone_matrices;
	ecx = (eax << 4) + MEM32(vc_mesh + 0xA0u);
	saved_esi = esi;
	saved_ecx = ecx;
	stack_54 = MEM32(vc_mesh + 0x7Cu) + eax * 3u * 8u;
	stack_48 = 0u;
	if ((int32_t)edx <= 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	for (;;)
	{
		eax = MEM32(stack_54);
		ebp = MEM32(vc_mesh + 0xACu) + eax * 4u;
		eax = (eax * 3u) << 2;
		edi = (MEM32(ecx + 4u) << 5) + MEM32(vc_mesh + 0xA4u);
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
				stack_200000 = (MEM32(edi + 0x18u) << 6) + saved_bone_matrices;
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
				ecx = 0u;
				if ((int32_t)MEM32(edi + 0x1Cu) > 0)
				{
					do
					{
						eax = (MEM32(ebp) * 3u) << 2;
						MEMF(eax + edx) = (float)FLOAT_AT(frame);
						ebp += 4u;
						MEMF(eax + edx + 4u) = (float)FLOAT_AT(frame + 4u);
						MEMF(eax + edx + 8u) = (float)FLOAT_AT(frame + 8u);
						MEMF(eax + esi) = (float)FLOAT_AT(frame + 0xCu);
						MEMF(eax + esi + 4u) = (float)FLOAT_AT(frame + 0x10u);
						MEMF(eax + esi + 8u) = (float)FLOAT_AT(frame + 0x14u);
						ecx++;
					} while ((int32_t)ecx < (int32_t)MEM32(edi + 0x1Cu));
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
		edi = (MEM32(ecx + 0xCu) << 6) + MEM32(vc_mesh + 0xA8u);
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
				stack_200000 = (MEM32(edi + 0x30u) << 6) + saved_bone_matrices;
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
				stack_200000 = (MEM32(edi + 0x34u) << 6) + saved_bone_matrices;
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
				ecx = 0u;
				MEMF(frame) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x18u) * x87_float(stack_1FFFFC)) + x87_round(FLOAT_AT(frame) * FLOAT_AT(edi + 0x3Cu)));
				MEMF(frame + 4u) = (float)x87_round(x87_round(FLOAT_AT(frame + 4u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(frame + 0x1Cu) * x87_float(stack_1FFFFC)));
				MEMF(frame + 8u) = (float)x87_round(x87_round(FLOAT_AT(frame + 8u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(frame + 0x20u) * x87_float(stack_1FFFFC)));
				MEMF(frame + 0xCu) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x24u) * x87_float(stack_1FFFFC)) + x87_round(FLOAT_AT(frame + 0xCu) * FLOAT_AT(edi + 0x3Cu)));
				MEMF(frame + 0x10u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x10u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(frame + 0x28u) * x87_float(stack_1FFFFC)));
				MEMF(frame + 0x14u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x14u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(frame + 0x2Cu) * x87_float(stack_1FFFFC)));
				if ((int32_t)MEM32(edi + 0x38u) > 0)
				{
					do
					{
						eax = (MEM32(ebp) * 3u) << 2;
						MEMF(eax + edx) = (float)FLOAT_AT(frame);
						ebp += 4u;
						MEMF(eax + edx + 4u) = (float)FLOAT_AT(frame + 4u);
						MEMF(eax + edx + 8u) = (float)FLOAT_AT(frame + 8u);
						MEMF(eax + esi) = (float)FLOAT_AT(frame + 0xCu);
						MEMF(eax + esi + 4u) = (float)FLOAT_AT(frame + 0x10u);
						MEMF(eax + esi + 8u) = (float)FLOAT_AT(frame + 0x14u);
						ecx++;
					} while ((int32_t)ecx < (int32_t)MEM32(edi + 0x38u));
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
		if ((int32_t)MEM32(vc_mesh + 0x4u) <= (int32_t)eax)
			break;
		esi = saved_esi;
	}
	g_esp = g_esp + 0x30u;
}

/* Resolves the object-cache entries at +0x40 and +0x44 of the object in esi_2, sets the transform matrix
   from the first and, unless bit 0 of the second's +0x38 byte is set (in which case it falls back to
   RenderCachedObjectGeometry), walks the 0x138-byte mesh entries at +0xC8/+0xCC and draws each one with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
uint32_t MeshDrawIndexed(uint32_t camera, uint32_t item)
{
	uint32_t camera_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item_2 = 0;
	uint32_t stack_C0 = 0, stack_C4 = 0, stack_C8 = 0, saved_item = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	saved_item = item;
	edx = vcObjectCacheHandle;
	item_2 = item;
	eax = MEM32(item_2 + 0x40u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ebp = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ebp = eax;
	}
	ecx = MEM32(item_2 + 0x44u);
	MEM32(frame) = ebp;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0xACu;
			return eax;
		}
		vcObjectCacheHandle = ecx;
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
		vcObjectCacheData = ecx;
		MEM32(frame + 0xCu) = ecx;
		eax = ecx;
	}
	else
		MEM32(frame + 0xCu) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0xACu;
		return eax;
	}
	if ((MEM8(eax + 0x38u) & 1u) != 0u)
	{
		eax = RenderCachedObjectGeometry(camera, item_2);
		g_esp = g_esp + 0xACu;
		return eax;
	}
	eax = MEM32(item_2 + 0x48u) * 9u;
	MEM32(frame + 0x24u) = MEM32(item_2 + 0x44u);
	camera_2 = camera;
	RenderMaterialBind(ebp + eax * 4u + 0x47Cu, camera_2, &ignored, &ignored_2);
	MEM32(frame + 0x2Cu) = MEM32(ebp);
	MEM32(frame + 0x30u) = MEM32(ebp + 0xCu);
	MEM32(frame + 0x34u) = MEM32(ebp + 0x18u);
	MEM32(frame + 0x38u) = 0u;
	MEM32(frame + 0x3Cu) = MEM32(ebp + 4u);
	MEM32(frame + 0x40u) = MEM32(ebp + 0x10u);
	MEM32(frame + 0x44u) = MEM32(ebp + 0x1Cu);
	MEM32(frame + 0x48u) = 0u;
	MEM32(frame + 0x4Cu) = MEM32(ebp + 8u);
	MEM32(frame + 0x50u) = MEM32(ebp + 0x14u);
	MEM32(frame + 0x54u) = MEM32(ebp + 0x20u);
	MEM32(frame + 0x58u) = 0u;
	MEM32(frame + 0x5Cu) = MEM32(ebp + 0x24u);
	MEM32(frame + 0x60u) = MEM32(ebp + 0x28u);
	MEM32(frame + 0x64u) = MEM32(ebp + 0x2Cu);
	MEM32(frame + 0x68u) = 0x3F800000u;
	ecx = MEM32(ebp + 0xC8u);
	eax = MEM32(ebp + 0xCCu);
	MEM32(frame + 0x20u) = eax;
	MEM32(frame + 0x18u) = 0u;
	if ((int32_t)ecx <= 0)
	{
		g_esp = g_esp + 0xACu;
		return eax;
	}
	ebx = eax + 0x134u;
	MEM32(frame + 0x10u) = ebx;
	do
	{
		eax = MEM32(eax);
		if (eax != 0u && (MEM8(ebx - 0x128u) & 4u) == 0u)
		{
			vcObjectCacheResolve(&eax, &ignored_3);
			edi = eax;
			esi = 0u;
			ecx = 0u;
			if ((int32_t)MEM32(edi + 8u) > 0)
			{
				edx = edi + 0x18u;
				do
				{
					if (FLOAT_AT(edx) < 0.0f || FLOAT_AT(edx) > FLOAT_AT(saved_item + 0x50u))
						break;
					esi += MEM32(edi + 4u);
					ecx++;
					edx += 4u;
				} while ((int32_t)ecx < (int32_t)MEM32(edi + 8u));
			}
			if ((int32_t)esi < (int32_t)MEM32(edi + 0xCu))
			{
				edx = MEM32(frame + 0xCu);
				eax = MEM8(edi + 0x68u) >> 2;
				MEM32(frame + 0x28u) = MEM32(ebx - 0x130u);
				eax &= 1u;
				if ((MEM8(edx + 0x34u) & 0x40u) != 0u || eax != 0u)
				{
					stack_C0 = 0u;
					stack_C4 = 0u;
					stack_C8 = 0u;
				}
				else
				{
					stack_C0 = 3u;
					stack_C4 = ebp + 0xE4u;
					stack_C8 = ebp + 0xD8u;
				}
				LightEnableFromObjectLists(stack_C8, stack_C4, stack_C0);
				eax = MEM32(ebx - 0x12Cu);
				MEM32(frame + 0x1Cu) = 0u;
				if ((int32_t)eax > 0)
				{
					eax = (esi * 3u) << 3;
					MEM32(frame + 0x14u) = eax;
					MEM32(frame + 8u) = ebx - 0x124u;
					do
					{
						if (MEM32(frame + 0x24u) == MEM32(MEM32(frame + 8u)))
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
								MEM32(frame + 4u) = 0u;
								if (ebp != 0u)
									MEM32(frame + 4u) = ebp + edx * 8u;
								ebp = MEM32(edi + 0xB4u);
								if (ebp == 0u)
								{
									VertexBufferFillPositionNormalUv(MEM32(esi + 0xCu), ecx, MEM32(ebx) + eax, MEM32(frame + 4u));
									ebp = MEM32(frame);
								}
								else
								{
									VertexBufferFillPositionColorUv(MEM32(esi + 0xCu), ecx, MEM32(frame + 4u), ebp + edx * 4u);
									ebp = MEM32(frame);
								}
							}
							if ((MEM8(edi) & 1u) == 0u)
							{
								MatrixMultiply4x4(frame + 0x6Cu, (MEM32(frame + 0x28u) << 6) + MEM32(ebp + 0xD0u), frame + 0x2Cu);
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
									ebx = MEM32(frame + 0x10u);
									eax = VertexBufferFillPositionNormalUv(MEM32(esi + 0xCu), ecx, MEM32(ebx) + eax, ebp);
									ebp = MEM32(frame);
								}
								else
								{
									eax = VertexBufferFillPositionColorUv(MEM32(esi + 0xCu), ecx, ebp, ebx + edx * 4u);
									ebp = MEM32(frame);
									ebx = MEM32(frame + 0x10u);
								}
							}
							x86_call(D3DDevice_SetIndices, 0x00141E86u, 2, 0u, eax);
							x86_call(D3DDevice_DrawIndexedVertices, 0x00141E95u, 3, 5u, MEM32(esi + 0x10u), MEM32(esi + 0x14u));
							eax = MEM32(frame + 0x14u);
						}
						edx = MEM32(ebx - 0x12Cu);
						ecx = MEM32(frame + 0x1Cu) + 1u;
						eax += 0x18u;
						esi = MEM32(frame + 8u) + 0x24u;
						MEM32(frame + 0x1Cu) = ecx;
						MEM32(frame + 0x14u) = eax;
						MEM32(frame + 8u) = esi;
					} while ((int32_t)ecx < (int32_t)edx);
				}
			}
		}
		edx = MEM32(ebp + 0xC8u);
		ecx = MEM32(frame + 0x18u) + 1u;
		eax = MEM32(frame + 0x20u) + 0x138u;
		ebx += 0x138u;
		MEM32(frame + 0x18u) = ecx;
		MEM32(frame + 0x20u) = eax;
		MEM32(frame + 0x10u) = ebx;
	} while ((int32_t)ecx < (int32_t)edx);
	g_esp = g_esp + 0xACu;
	return eax;
}

/* Looks up the object and its linked object list, then calls LightEnableFromObjectLists,
   TextureStageBind, D3DDevice_SetIndices and TransformSetOrDefault, locks the vertex buffer with
   VertexBufferLockSpace, writes cubic-Bezier-interpolated vertices tinted with the object's color at
   0xC0..0xC8, and finishes with VertexBufferSetStream and D3DDevice_DrawVertices. */
uint32_t MeshDrawBezierSurface(uint32_t item)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, item_2 = 0;
	float stack_1FFFFC = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	item_2 = item;
	eax = MEM32(item_2 + 0x40u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = vcSplineObjectGetSubdivisions();
	ecx = vcObjectCacheHandle;
	ebp = eax;
	eax = MEM32(esi + 0xBCu);
	MEM32(frame + 0x14u) = ebp;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	t1 = MEM32(ebx);
	MEM32(frame + 0xCu) = ebx;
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
		MEM32(frame + 0x18u) = x87_fist(x87_float(0x437F0000u), 0x20u);
		MEM32(frame + 0x10u) = x87_fist((float)x87_round(FLOAT_AT(esi + 0xC0u) * 255.0), 0x20u);
		MEM32(frame + 8u) = x87_fist((float)x87_round(FLOAT_AT(esi + 0xC4u) * 255.0), 0x20u);
		MEM32(frame + 4u) = x87_fist((float)x87_round(FLOAT_AT(esi + 0xC8u) * 255.0), 0x20u);
		edi = (((((MEM32(frame + 0x18u) << 8) + MEM32(frame + 0x10u)) << 8) + MEM32(frame + 8u)) << 8) + MEM32(frame + 4u);
		ecx = MEM32(ebx + 4u);
		esi = 1u;
		MEM32(frame + 0x18u) = 1u;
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
			MEM32(frame + 0x18u) = esi;
		}
		eax = VertexBufferLockSpace(2u, esi, frame);
		MEM32(eax) = MEM32(MEM32(ebx + 0x28u));
		MEM32(eax + 4u) = MEM32(MEM32(ebx + 0x28u) + 4u);
		MEM32(eax + 8u) = MEM32(MEM32(ebx + 0x28u) + 8u);
		MEM32(eax + 0xCu) = edi;
		ecx = MEM32(ebx + 4u);
		edx = 0u;
		MEM32(frame + 0x10u) = 0u;
		MEMF(frame + 4u) = (float)x87_round(1.0 / (double)(int32_t)(ebp + 1u));
		eax += 0x18u;
		if ((int32_t)ecx <= 0)
		{
			DoNothing();
			VertexBufferSetStream(2u);
			x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, 4u, MEM32(frame), esi);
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
				if (MEM32(frame + 0x10u) != t3)
					ecx = esi + edx + 0x2Cu;
			}
			if ((MEM8(esi + edx + 0x24u) & 1u) != 0u)
			{
				f0 = FLOAT_AT(frame + 4u);
				MEM32(frame + 8u) = 0u;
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
						f0 = x87_round(f0 + FLOAT_AT(frame + 4u));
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
						f0 = x87_round(f0 + FLOAT_AT(frame + 4u));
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
						ebp = MEM32(frame + 8u);
						eax += 0x18u;
						MEMF(eax - 0x10u) = (float)f2;
						MEM32(frame + 8u) = ebp + 4u;
						ebp = MEM32(frame + 0x14u);
						f0 = x87_round(f0 + FLOAT_AT(frame + 4u));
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
						f0 = x87_round(f0 + FLOAT_AT(frame + 4u));
					} while ((int32_t)ebx < (int32_t)ebp);
				}
				if ((int32_t)MEM32(frame + 8u) < (int32_t)ebp)
				{
					ebx = ebp - MEM32(frame + 8u);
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
						f0 = x87_round(f0 + FLOAT_AT(frame + 4u));
					} while (t4 != 1u);
					ebp = MEM32(frame + 0x14u);
				}
				ebx = MEM32(frame + 0xCu);
			}
			MEM32(eax) = MEM32(ecx);
			MEM32(eax + 4u) = MEM32(ecx + 4u);
			esi = MEM32(frame + 0x10u);
			MEM32(eax + 8u) = MEM32(ecx + 8u);
			MEM32(eax + 0xCu) = edi;
			ecx = MEM32(ebx + 4u);
			edx += 0x2Cu;
			esi++;
			MEM32(frame + 0x10u) = esi;
			eax += 0x18u;
		} while ((int32_t)esi < (int32_t)ecx);
		esi = MEM32(frame + 0x18u);
		DoNothing();
		VertexBufferSetStream(2u);
		x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, 4u, MEM32(frame), esi);
		eax = g_eax;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* Transforms vertex positions by the per-entry 3x4 matrices reached through arg0's tables at
   +0xA0/+0xA4/+0xAC, blending two transforms with the weight at +0x3C, and writes each 24-byte vertex
   (x, y, z and 0xFFFFFFFF) into the buffer at ebp_2, adding the count to the global vertex counter at
   0x23D39C. */
void MeshTransformSkinnedVertices(uint32_t ecx, uint32_t mesh, uint32_t bone_matrices, uint32_t vertices)
{
	uint32_t bone_matrices_2 = 0, eax = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0, vc_mesh = 0, vertices_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_ecx = 0;
	float stack_200000 = 0;
	uint32_t t2 = 0, t5 = 0;
	double f1 = 0, t1 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	vc_mesh = mesh;
	vertices_2 = vertices;
	edi = (ecx << 4) + MEM32(vc_mesh + 0xA0u);
	esi = MEM32(vc_mesh + 0xACu) + MEM32(MEM32(vc_mesh + 0x7Cu) + ecx * 3u * 8u) * 4u;
	ecx_2 = MEM32(edi);
	edx = (MEM32(edi + 4u) << 5) + MEM32(vc_mesh + 0xA4u);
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
			ecx_2 = 0u;
			if ((int32_t)MEM32(edx + 0x1Cu) > 0)
			{
				do
				{
					eax = vertices_2 + MEM32(esi) * 3u * 8u;
					MEM32(eax) = MEM32(frame);
					MEM32(eax + 4u) = MEM32(frame + 4u);
					MEM32(eax + 8u) = MEM32(frame + 8u);
					MEM32(eax + 0xCu) = 0xFFFFFFFFu;
					esi += 4u;
					ecx_2++;
				} while ((int32_t)ecx_2 < (int32_t)MEM32(edx + 0x1Cu));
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
	edx = (MEM32(edi + 0xCu) << 6) + MEM32(vc_mesh + 0xA8u);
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
		bone_matrices_2 = bone_matrices;
		stack_200000 = (float)x87_round(1.0 - FLOAT_AT(edx + 0x3Cu));
		eax = stack;
		ebx = (MEM32(edx + 0x30u) << 6) + bone_matrices_2;
		ecx_2 = edx;
		f1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t3 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		eax = stack_1C;
		ebx = (MEM32(edx + 0x34u) << 6) + bone_matrices_2;
		ecx_2 = edx + 0xCu;
		f1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t4 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		ecx_2 = 0u;
		MEMF(frame) = (float)x87_round(x87_round(FLOAT_AT(frame + 0xCu) * stack_200000) + x87_round(FLOAT_AT(frame) * FLOAT_AT(edx + 0x3Cu)));
		MEMF(frame + 4u) = (float)x87_round(x87_round(FLOAT_AT(frame + 4u) * FLOAT_AT(edx + 0x3Cu)) + x87_round(FLOAT_AT(frame + 0x10u) * stack_200000));
		MEMF(frame + 8u) = (float)x87_round(x87_round(FLOAT_AT(frame + 8u) * FLOAT_AT(edx + 0x3Cu)) + x87_round(FLOAT_AT(frame + 0x14u) * stack_200000));
		if ((int32_t)MEM32(edx + 0x38u) > 0)
		{
			do
			{
				eax = vertices_2 + MEM32(esi) * 3u * 8u;
				MEM32(eax) = MEM32(frame);
				MEM32(eax + 4u) = MEM32(frame + 4u);
				MEM32(eax + 8u) = MEM32(frame + 8u);
				MEM32(eax + 0xCu) = 0xFFFFFFFFu;
				esi += 4u;
				ecx_2++;
			} while ((int32_t)ecx_2 < (int32_t)MEM32(edx + 0x38u));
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
void MotionFileUpdateFrames(uint32_t edi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0;
	float stack = 0, stack_8 = 0, stack_C = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0;

	eax = vcGameTime;
	ecx = MEM32(edi + 0x4738u);
	if (eax <= ecx)
		return;
	edx = eax - ecx;
	f0 = (double)(int32_t)edx;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEM32(edi + 0x4738u) = eax;
	ebx = edi + 0x2728u;
	esi = edi + 0x4728u;
	stack_C = (float)x87_round(f0 * 0.001f);
	ebp = 4u;
	do
	{
		eax = MEM32(esi - 0x4418u);
		if (eax != 0u)
		{
			if (eax != vcObjectCacheHandle)
			{
				if ((eax & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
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
			MotionFileBuildBoneMatrices(MEM32(esi - 0x4418u), vcPhysiqueManager_object(edi), ebx, x87_ftol(FLOAT_AT(esi)));
		}
		esi += 4u;
		ebx += 0x800u;
		t1 = ebp;
		ebp = t1 - 1u;
	} while (t1 != 1u);
}

/* Clears the per-layer buckets at 0x2B5E70, sets up the view with BoxTestPlanes, then walks the object
   list at +0x2720 and, for each node PlaneSetClassifySphere reports visible whose three lookup indices
   at +0x38/+0x39/+0x3A exist, appends it to the bucket at 0x2B5EE0 and sets its +0x3C alpha from the
   near/far distances at +0x473C/+0x4740. */
void SceneBuildVisibleObjectLists(uint32_t manager, uint32_t camera)
{
	uint8_t eax_2 = 0;
	uint32_t camera_2 = 0, cosmetic_unit = 0, eax = 0, ebx = 0, ecx = 0, frame = 0, model_index = 0, state = 0, vc_physique_manager = 0;
	uint32_t stack_1FFFFC = 0, saved_eax = 0;
	uint32_t t1 = 0;
	double f0 = 0, t2 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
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
	saved_eax = eax;
	MEM32(frame + 0x18u) = 0x40400000u;
	MEMF(frame + 8u) = (float)f0;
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
			ebx = cosmetic_unit + 0x24u;
			MEM32(frame + 0xCu) = CosmeticUnit_position_BITS(cosmetic_unit)[0];
			MEM32(frame + 0x10u) = CosmeticUnit_position_BITS(cosmetic_unit)[1];
			MEM32(frame + 0x14u) = CosmeticUnit_position_BITS(cosmetic_unit)[2];
			eax = PlaneSetClassifySphere(camera_2 + 0x90u, frame + 0xCu, saved_eax);
			if (eax != 0u)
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
					eax = camera_2 + 0x290u;
					stack_1FFFFC = ebx;
					MEM32(frame) = eax;
					ebx = MEM32(frame);
					ecx = stack_1FFFFC;
					t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(frame + 4u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = x87_round(x87_round(FLOAT_AT(frame + 4u) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(camera_2));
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
							CosmeticUnit_alpha_BITS(cosmetic_unit) = (x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(x87_float(stack_1FFFFC) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)) * FLOAT_AT(frame + 8u))) * 255.0)) << 24) | 0xFFFFFFu;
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

/* Draws a mesh object's visible parts: builds the visible lists (SceneBuildVisibleObjectLists), updates
   its motion frames (MotionFileUpdateFrames), and for each layer and mesh in the lists skins its
   vertices (MeshTransformSkinnedVertices) into the vertex buffer set 2 and draws each material's part
   after RenderMaterialBind. */
uint32_t MeshDrawSkinnedVisibleObjects(uint32_t arg0, uint32_t arg1)
{
	uint8_t eax_2 = 0;
	uint32_t camera = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_arg0 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1874u;
	frame = g_esp;
	saved_arg0 = arg0;
	eax = MEM32(arg1 + 0x40u);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			stack = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack = eax;
		}
	}
	else
		stack = vcObjectCacheData;
	edi = stack;
	camera = arg0;
	SceneBuildVisibleObjectLists(edi, camera);
	MotionFileUpdateFrames(edi);
	LightEnableFromObjectLists(0u, 0u, 0u);
	eax = SceneVisibleCountByMesh_VA;
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 4u) = SceneVisibleObjects_VA;
	MEM32(frame) = SceneVisibleCountByMaterial_VA;
	MEM32(frame + 0x2Cu) = SceneVisibleCountByMesh_VA;
	MEM32(frame + 8u) = edi + 0x2728u;
	do
	{
		if (SceneVisibleCountByLayer(MEM32(frame + 0x1Cu)) != 0u)
		{
			ecx = MEM32(frame + 4u);
			MEM32(frame + 0x18u) = eax;
			eax = MEM32(frame);
			MEM32(frame + 0xCu) = 0u;
			MEM32(frame + 0x14u) = eax;
			MEM32(frame + 0x10u) = ecx;
			MEM32(frame + 0x20u) = edi + 0xC0u;
			do
			{
				if (MEM8(MEM32(frame + 0x18u)) != 0u)
				{
					eax = MEM32(MEM32(frame + 0x20u));
					if (eax != vcObjectCacheHandle)
					{
						if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
							esi = 0u;
						else
						{
							vcObjectCacheHandle = eax;
							eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
							vcObjectCacheData = eax;
							esi = eax;
						}
					}
					else
						esi = vcObjectCacheData;
					ebx = MEM32(esi + 0x7Cu);
					MeshTransformSkinnedVertices(0u, esi, MEM32(frame + 8u), frame + 0x74u);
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
					eax = VertexBufferLockSpace(2u, MEM32(ebx + 0xCu), frame + 0x30u);
					ecx = (MEM32(ebx + 0xCu) * 3u) << 3;
					edi = eax;
					eax_2 = (uint8_t)ecx;
					ecx = ecx >> 2;
					esi = frame + 0x74u;
					x86_rep_movs32(edi, esi, ecx);
					x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
					DoNothing();
					VertexBufferSetStream(2u);
					x86_call(D3DDevice_SetIndices, 0x00145820u, 2, 0u, MEM32(frame + 0x30u));
					edi = MEM32(frame + 0x10u);
					esi = 0u;
					MEM32(frame + 0x24u) = 0u;
					MEM32(frame + 0x28u) = edi;
					do
					{
						ebp = MEM8(MEM32(frame + 0x14u) + esi);
						if (ebp != 0u)
						{
							RenderMaterialBind(stack + (MEM32(frame + 0xCu) + esi) * 9u * 4u + 0xD0u, saved_arg0, &ignored, &ignored_2);
							eax = 3u;
							if (vcRenderTextureStageStates(19) != 3u)
							{
								ecx = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(19) = eax;
								D3D__DirtyFlags = ecx;
								D3D__TextureState(19) = eax;
							}
							eax = 4u;
							if (vcRenderTextureStageStates(16) != 4u)
							{
								ecx = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(16) = eax;
								D3D__DirtyFlags = ecx;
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
									MEM32(frame + 0x34u) = MEM32(esi);
									MEM32(frame + 0x38u) = MEM32(esi + 0xCu);
									MEM32(frame + 0x3Cu) = MEM32(esi + 0x18u);
									MEM32(frame + 0x40u) = 0u;
									MEM32(frame + 0x44u) = MEM32(esi + 4u);
									MEM32(frame + 0x48u) = MEM32(esi + 0x10u);
									MEM32(frame + 0x4Cu) = MEM32(esi + 0x1Cu);
									MEM32(frame + 0x50u) = 0u;
									MEM32(frame + 0x54u) = MEM32(esi + 8u);
									MEM32(frame + 0x58u) = MEM32(esi + 0x14u);
									MEM32(frame + 0x5Cu) = MEM32(esi + 0x20u);
									MEM32(frame + 0x60u) = 0u;
									MEM32(frame + 0x64u) = MEM32(esi + 0x24u);
									MEM32(frame + 0x68u) = MEM32(esi + 0x28u);
									MEM32(frame + 0x6Cu) = MEM32(esi + 0x2Cu);
									MEM32(frame + 0x70u) = 0x3F800000u;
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
								esi = MEM32(frame + 0x24u);
							}
						}
						edi = MEM32(frame + 0x28u) + 0x200u;
						esi++;
						MEM32(frame + 0x24u) = esi;
						MEM32(frame + 0x28u) = edi;
					} while ((int32_t)esi < 4);
				}
				eax = MEM32(frame + 0xCu) + 4u;
				ebx = MEM32(frame + 0x18u) + 1u;
				esi = MEM32(frame + 0x20u) + 4u;
				edx = MEM32(frame + 0x14u) + 4u;
				MEM32(frame + 0x10u) = MEM32(frame + 0x10u) + 0x800u;
				MEM32(frame + 0x18u) = ebx;
				MEM32(frame + 0xCu) = eax;
				MEM32(frame + 0x20u) = esi;
				MEM32(frame + 0x14u) = edx;
			} while ((int32_t)eax < 0x10);
			edi = stack;
			eax = MEM32(frame + 0x2Cu);
		}
		ebx = MEM32(frame) + 0x10u;
		esi = MEM32(frame + 4u) + 0x2000u;
		edx = MEM32(frame + 8u) + 0x800u;
		MEM32(frame + 0x1Cu) = MEM32(frame + 0x1Cu) + 1u;
		eax += 4u;
		MEM32(frame + 0x2Cu) = eax;
		MEM32(frame) = ebx;
		MEM32(frame + 4u) = esi;
		MEM32(frame + 8u) = edx;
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
	uint32_t eax = 0, esi = 0, vc_mesh = 0;

	vc_mesh = mesh;
	edx = (uint8_t)MEM32(vcMesh_flags_VA(vc_mesh));
	esi = MEM32(vc_mesh + 0xCu);
	eax = ((MEM32(vc_mesh + 0x70u) + esi * 4u) * 3u) << 1;
	if ((edx & 1u) != 0u)
		eax += (MEM32(vc_mesh + 0x6Cu) + (esi + (MEM32(vc_mesh + 0x98u) + MEM32(vc_mesh + 0x9Cu) * 2u) * 2u) * 4u) * 4u;
	if ((edx & 2u) != 0u)
		eax += (MEM32(vc_mesh + 0x84u) * 3u * 8u + 0xCu) * MEM32(vc_mesh + 0x6Cu);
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
	x86_call(crt_free, 0x00145ADEu, 1, MEM32(vc_mesh + 0x78u));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00145AE7u, 1, MEM32(vc_mesh + 0x7Cu));
	edx = g_edx;
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
	{
		edx_2 = MEM32(vc_mesh + 0xA0u);
		g_edx = edx_2;
		x86_call(crt_free, 0x00145AFCu, 1, edx_2);
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B08u, 1, MEM32(vc_mesh + 0xA4u));
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B14u, 1, MEM32(vc_mesh + 0xA8u));
		edx = MEM32(vc_mesh + 0xACu);
		g_edx = edx;
		x86_call(crt_free, 0x00145B20u, 1, edx);
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00145B2Cu, 1, MEM32(vc_mesh + 0xB0u));
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00145B38u, 1, MEM32(vc_mesh + 0xB4u));
		edx = g_edx;
	}
	if ((vcMesh_flags(vc_mesh) & 2u) != 0u)
	{
		edx = MEM32(vc_mesh + 0x90u);
		D3DResourceReleaseIfSet(edx, &ignored, &edx);
		D3DResourceReleaseIfSet(MEM32(vc_mesh + 0x94u), &ignored, &edx);
		MEM32(vc_mesh + 0x90u) = 0u;
		MEM32(vc_mesh + 0x94u) = 0u;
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

/* The vcMesh class's chunk load (vcMesh_GetChunkVersion's chunk): reads the mesh's vertex count (+0x6C),
   its triangles' indices (+0x78) and one index range for each of its sub-objects (+0x7C), then by its
   flags the tables of bit 1, the two vertex buffers of bit 2 it makes and fills (VertexBufferCreate), or
   else its vertices into the shared vertex space (VertexBufferLockSpace). Hands back 1. */
uint32_t vcMesh_LoadChunk(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	MEM32(frame + 8u) = arg0;
	MEM32(frame + 0xCu) = arg1;
	MEM32(frame + 0x10u) = arg2;
	MEM32(frame + 0x14u) = arg3;
	MEM32(frame + 0x18u) = arg4;
	MEM32(frame + 0x1Cu) = arg5;
	MEM32(frame + 0x20u) = arg6;
	esi = MEM32(frame + 0xCu);
	edi = MEM32(frame + 0x14u);
	vcFileReadU32(esi, edi + 0x68u);
	ebp = edi + 0x6Cu;
	vcFileReadU32(esi, ebp);
	ebx = edi + 0x70u;
	vcFileReadU32(esi, ebx);
	vcFileReadU32(esi, edi + 0x74u);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_malloc, 0x00145BD4u, 1, (MEM32(ebx) * 3u) << 1);
	eax = g_eax;
	count_2 = MEM32(ebx) * 3u;
	MEM32(edi + 0x78u) = eax;
	vcFileReadU16s(esi, eax, count_2);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_calloc, 0x00145BEFu, 2, MEM32(edi + 0xCu), 0x18u);
	eax = g_eax;
	MEM32(edi + 0x7Cu) = eax;
	ebx = 0u;
	stack = 0u;
	if ((int32_t)MEM32(edi + 0xCu) > 0)
	{
		do
		{
			vcFileReadU32(esi, MEM32(edi + 0x7Cu) + ebx);
			vcFileReadU32(esi, MEM32(edi + 0x7Cu) + ebx + 4u);
			vcFileReadU32(esi, MEM32(edi + 0x7Cu) + ebx + 0xCu);
			vcFileReadU32(esi, MEM32(edi + 0x7Cu) + ebx + 8u);
			vcFileReadU32(esi, MEM32(edi + 0x7Cu) + ebx + 0x10u);
			edx = MEM32(edi + 0x7Cu);
			MEM32(edx + ebx + 0x14u) = MEM32(edi + 0x78u) + MEM32(edx + ebx + 4u) * 2u;
			ebx += 0x18u;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(edi + 0xCu));
	}
	if ((MEM8(edi) & 1u) != 0u)
	{
		ebx = edi + 0x98u;
		vcFileReadU32(esi, ebx);
		vcFileReadU32(esi, ebx + 4u);
		edx = MEM32(edi + 0xCu);
		MEM32(frame) = MEM32(ebp);
		eax = MEM32(ebx);
		stack = edx;
		if (eax == 0u)
			MEM32(ebx + 0xCu) = 0u;
		else
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CAEu, 2, eax, 0x20u);
			eax = g_eax;
			edx = g_edx;
			MEM32(ebx + 0xCu) = eax;
		}
		eax = MEM32(ebx + 4u);
		if (eax == 0u)
			MEM32(ebx + 0x10u) = 0u;
		else
		{
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CCCu, 2, eax, 0x40u);
			eax = g_eax;
			edx = g_edx;
			MEM32(ebx + 0x10u) = eax;
		}
		g_edx = edx;
		x86_call(crt_calloc, 0x00145CE7u, 2, stack, 0x10u);
		eax = g_eax;
		edx = MEM32(frame);
		MEM32(ebx + 8u) = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x00145CF6u, 2, edx, 4u);
		eax = g_eax;
		ecx = MEM32(ebx + 8u);
		MEM32(ebx + 0x14u) = eax;
		vcFileReadIfOpen(esi, ecx, MEM32(edi + 0xCu) << 4);
		vcFileReadU32s(esi, MEM32(ebx + 0x14u), MEM32(ebp));
		vcFileReadIfOpen(esi, MEM32(ebx + 0xCu), MEM32(ebx) << 5);
		vcFileReadIfOpen(esi, MEM32(ebx + 0x10u), MEM32(ebx + 4u) << 6);
		if ((MEM8(edi + 0x68u) & 8u) != 0u)
		{
			edx = (MEM32(ebp) * MEM32(edi + 0x74u)) << 3;
			g_edx = edx;
			x86_call(crt_malloc, 0x00145D53u, 1, edx);
			eax = g_eax;
			MEM32(ebx + 0x18u) = eax;
			FileReadPairs(esi, eax, MEM32(ebp) * MEM32(edi + 0x74u));
		}
		if ((MEM8(edi + 0x68u) & 4u) != 0u)
		{
			edx = MEM32(ebp) << 2;
			g_edx = edx;
			x86_call(crt_malloc, 0x00145D7Au, 1, edx);
			eax = g_eax;
			MEM32(ebx + 0x1Cu) = eax;
			vcFileReadU32s(esi, eax, MEM32(ebp));
		}
	}
	if ((MEM8(edi) & 2u) != 0u)
	{
		ebx = edi + 0x80u;
		vcFileReadU32(esi, ebx);
		vcFileReadU32(esi, ebx + 4u);
		vcFileReadU32(esi, ebx + 8u);
		vcFileReadU32(esi, ebx + 0xCu);
		edx = g_edx;
		eax = MEM32(ebx + 4u) * MEM32(ebp);
		MEM32(frame) = eax;
		VertexBufferCreate(eax, 0x18u, &eax, &ignored, &edx);
		MEM32(ebx + 0x10u) = eax;
		g_edx = edx;
		x86_call(D3DVertexBuffer_Lock2, 0x00145DE4u, 2, eax, 0u);
		eax = g_eax;
		edx = g_edx;
		vcFileReadIfOpen(esi, eax, (MEM32(frame) * 3u) << 3);
		eax = MEM32(ebp);
		MEM32(frame) = eax;
		VertexBufferCreate(eax, 0xCu, &eax, &ignored, &edx);
		MEM32(ebx + 0x14u) = eax;
		x86_call(D3DVertexBuffer_Lock2, 0x00145E1Au, 2, eax, 0u);
		eax = g_eax;
		vcFileReadIfOpen(esi, eax, (MEM32(frame) * 3u) << 2);
	}
	if ((MEM8(edi) & 7u) != 0u)
	{
		MEM32(edi + 0x64u) = 0xFFFFFFFFu;
		MEM32(edi + 0x60u) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	if ((MEM8(edi + 0x68u) & 4u) == 0u)
	{
		eax = VertexBufferLockSpace(4u, MEM32(ebp), frame + 0x14u);
		ecx = MEM32(frame + 0x14u);
		ebx = eax;
		MEM32(edi + 0x60u) = 4u;
		MEM32(edi + 0x64u) = ecx;
		vcFileReadU32(esi, frame);
		vcFileReadIfOpen(esi, ebx, MEM32(ebp) << 5);
	}
	else
	{
		eax = VertexBufferLockSpace(3u, MEM32(ebp), frame + 0x14u);
		edx = MEM32(frame + 0x14u);
		ebx = eax;
		MEM32(edi + 0x60u) = 3u;
		MEM32(edi + 0x64u) = edx;
		vcFileReadU32(esi, frame);
		vcFileReadIfOpen(esi, ebx, (MEM32(ebp) * 3u) << 3);
	}
	DoNothing();
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Computes vertex and index offsets from the mesh's cycle position (via crt_modf) and the flag bits at
   offset 0 (wrap, fan, strip and mirror modes), then submits the geometry to
   D3DDevice_SetVertexShaderInput. */
double vcMeshSubmitGeometry(uint32_t eax, uint32_t ecx, uint32_t edx, uint32_t ebx, uint32_t first_vertex, uint32_t shader_handle)
{
	uint8_t eax_2 = 0;
	uint32_t eax_3 = 0, ecx_2 = 0, edi = 0, edx_2 = 0, esi = 0, first_vertex_2 = 0, frame = 0;
	uint32_t saved_shader_handle = 0;
	float stack = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	saved_shader_handle = shader_handle;
	first_vertex_2 = first_vertex;
	esi = ecx;
	eax -= MEM32(esi + 0x10u);
	f0 = (double)(int32_t)eax;
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(f0 * FLOAT_AT(ebx + 0xCu));
	MEM32(frame + 8u) = frame + 0x1Cu;
	stack = (float)x87_round(f0 * 0.033f);
	MEMD(frame) = stack;
	g_ecx = ecx;
	x86_call(crt_modf, 0x00145F32u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0_2 = x87_pop();
	eax_2 = (uint8_t)MEM32(esi);
	MEMF(frame + 0x18u) = (float)f0_2;
	if ((eax_2 & 2u) == 0u)
	{
		if ((eax_2 & 4u) == 0u)
		{
			if ((eax_2 & 1u) == 0u)
			{
				if ((eax_2 & 0x10u) == 0u)
				{
					if ((eax_2 & 8u) == 0u)
					{
						edx_2 = 0u;
						ecx_2 = 0u;
						MEM32(frame + 0x18u) = 0u;
					}
					else
					{
						edx_2 = MEM32(esi + 4u);
						ecx_2 = MEM32(esi + 8u);
						MEM32(frame + 0x18u) = MEM32(esi + 0xCu);
					}
				}
				else
				{
					edi = MEM32(esi + 8u);
					f0 = stack;
					esi = MEM32(esi + 4u);
					MEM32(frame + 0x1Cu) = esi;
					eax_3 = x87_ftol(f0);
					edx_2 = x86_srem64((uint32_t)((int32_t)eax_3 >> 31), eax_3, edi - esi + 1u);
					ecx_2 = edx_2 + 1u;
					if (ecx_2 == edi + 1u)
						ecx_2 = esi;
				}
			}
			else
			{
				esi = MEM32(ebx + 4u);
				eax_3 = x87_ftol(stack);
				edx_2 = x86_srem64((uint32_t)((int32_t)eax_3 >> 31), eax_3, esi);
				ecx_2 = edx_2 + 1u;
				if (ecx_2 == esi)
					ecx_2 = 0u;
			}
		}
		else
		{
			esi = MEM32(ebx + 4u);
			MEM32(frame + 0x1Cu) = esi;
			if (!((double)(int32_t)MEM32(frame + 0x1Cu) < stack))
			{
				eax_3 = x87_ftol(stack);
				edx_2 = x86_srem64((uint32_t)((int32_t)eax_3 >> 31), eax_3, esi);
				ecx_2 = edx_2 + 1u;
				if (ecx_2 == esi)
				{
					ecx_2 = edx_2;
					MEM32(frame + 0x18u) = 0u;
				}
			}
			else
			{
				edx_2 = esi - 1u;
				ecx_2 = edx_2;
				MEM32(frame + 0x18u) = 0u;
			}
		}
	}
	else
	{
		esi = MEM32(ebx + 4u) - 1u;
		eax_3 = x87_ftol(stack);
		edx_2 = x86_srem64((uint32_t)((int32_t)eax_3 >> 31), eax_3, esi * 2u);
		if ((int32_t)edx_2 <= (int32_t)esi)
		{
			ecx_2 = edx_2 + 1u;
			if ((int32_t)esi < (int32_t)ecx_2)
				ecx_2 = esi * 2u - ecx_2;
		}
		else
		{
			edx_2 = esi * 2u - edx_2;
			ecx_2 = edx_2 - 1u;
		}
	}
	esi = MEM32(ebx + 8u);
	edi = MEM32(ebx + 0x10u);
	eax_3 = esi;
	esi = esi * ecx_2;
	ecx_2 = MEM32(ebx + 0x14u);
	MEM32(frame + 0x38u) = ((esi + first_vertex_2) * 3u) << 3;
	MEM32(frame + 0x2Cu) = ((eax_3 * edx_2 + first_vertex_2) * 3u) << 3;
	MEM32(frame + 8u) = frame + 0x24u;
	MEM32(frame + 0x3Cu) = ecx_2;
	MEM32(frame + 4u) = 3u;
	MEM32(frame) = saved_shader_handle;
	MEM32(frame + 0x24u) = edi;
	MEM32(frame + 0x28u) = 0x18u;
	MEM32(frame + 0x30u) = edi;
	MEM32(frame + 0x34u) = 0x18u;
	MEM32(frame + 0x40u) = 0xCu;
	MEM32(frame + 0x44u) = (first_vertex_2 * 3u) << 2;
	x86_call(D3DDevice_SetVertexShaderInput, 0x0014608Fu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0 = FLOAT_AT(frame + 0x18u);
	g_esp = g_esp + 0x48u;
	return f0;
}

/* Builds a position and a scale vector from the mesh, resolves the object at offset 0x1F4 through
   vcObjectCacheHandle, vcObjectCacheData and vcClassByType, and uploads them as vertex shader constants
   0x73, 0x74 and 0x75 with D3DDevice_SetVertexShaderConstant1. */
uint32_t vcMeshSetShaderConstants(uint32_t object, uint32_t material)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, material_2 = 0, material_3 = 0;
	uint32_t stack = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	stack = object;
	LevelAmbientColorGet(frame, &ignored, &ignored_2);
	material_3 = material;
	ebx = frame;
	ecx = material_3 + 0x24u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	MEM32(frame + 0x18u) = MEM32(material_3 + 0x30u);
	g_ecx = 0x73u;
	g_edx = frame + 0xCu;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146107u, 0);
	eax = MEM32(stack + 0x1F4u);
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x18u) = 0x3F800000u;
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x20u) = 0u;
	MEM32(frame + 0x24u) = 0u;
	MEM32(frame + 0x28u) = 0x3F800000u;
	if (eax != 0u)
	{
		if (eax != vcObjectCacheHandle)
		{
			if ((eax & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				vcObjectCacheHandle = eax;
				eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		stack = eax;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			MEM32(frame + 0x1Cu) = MEM32(eax + 0xCu);
			MEM32(frame + 0x20u) = MEM32(eax + 0x10u);
			MEM32(frame + 0x24u) = MEM32(eax + 0x14u);
			ebx = stack;
			material_2 = material;
			eax = frame + 0xCu;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(material_2 + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(material_2 + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(material_2));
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

/* Draws a mesh's indexed geometry: sets the index buffer with D3DDevice_SetIndices, picks vertex shader
   slot 3 or 4 by the object's flags and gets its handle with VertexShaderGetHandle, sets shader
   constants (vcMeshSetShaderConstants, D3DDevice_SetVertexShaderConstant4/1/NotInline) and submits
   geometry with vcMeshSubmitGeometry, then draws with D3DDevice_DrawIndexedVertices while toggling
   render state 93. */
uint32_t MeshDrawIndexedGeometry(uint32_t edx, uint32_t object, uint32_t arg1, uint32_t material, uint32_t batch, uint32_t camera, uint32_t item)
{
	uint32_t batch_2 = 0, camera_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, item_2 = 0, material_3 = 0, shader_handle = 0, vc_object = 0;
	uint32_t saved_arg1 = 0, saved_object = 0;
	float stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	saved_object = object;
	saved_arg1 = arg1;
	g_edx = edx;
	x86_call(D3DDevice_SetIndices, 0x00146223u, 2, 0u, 0u);
	edx = g_edx;
	material_3 = material;
	vc_object = saved_object;
	ebx = saved_arg1;
	if ((MEM8(material_3 + 0x34u) & 0x40u) != 0u || (MEM8(ebx + 8u) & 4u) != 0u)
	{
		edx = VertexShaderSelectSlot(edx, 3u);
		eax = VertexShaderGetHandle(3u);
		esi = eax;
	}
	else
	{
		VertexShaderSelectSlot(edx, 4u);
		eax = VertexShaderGetHandle(4u);
		esi = eax;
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
	MEMF(frame + 4u) = (float)x87_round(1.0 - stack);
	MEM32(frame) = float_to_bits(stack);
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0x3F800000u;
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
		eax = D3D__DirtyFlags | edi;
		vcRenderStates(93) = esi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(93) = esi;
	}
	x86_call(D3DDevice_DrawIndexedVertices, 0x0014635Eu, 3, 5u, MEM32(batch_2 + 0x10u), MEM32(batch_2 + 0x14u));
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		ecx = D3D__DirtyFlags | edi;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = ecx;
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
