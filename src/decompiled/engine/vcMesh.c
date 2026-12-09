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
	uint32_t eax = 0, ecx = 0;

	eax = material;
	ecx = color;
	MEMF(ecx) = (float)x87_round(x87_round((double)LevelAmbientColor(0) * FLOAT_AT(eax)) + FLOAT_AT(eax + 0x24u));
	MEMF(ecx + 4u) = (float)x87_round(x87_round((double)LevelAmbientColor(1) * FLOAT_AT(eax + 4u)) + FLOAT_AT(eax + 0x28u));
	MEMF(ecx + 8u) = (float)x87_round(x87_round((double)LevelAmbientColor(2) * FLOAT_AT(eax + 8u)) + FLOAT_AT(eax + 0x2Cu));
	ecx = base_color;
	ColorRGB_red_BITS(ecx) = MEM32(eax);
	ColorRGB_green_BITS(ecx) = MEM32(eax + 4u);
	ColorRGB_blue_BITS(ecx) = MEM32(eax + 8u);
}

/* Reads arg2 mesh records of 0x94 bytes each from the file, filling each record's fields through
   vcFileReadU32, vcFileReadU32s and FileReadTriples. */
void MeshReadData(uint32_t file, uint32_t meshes, uint32_t count)
{
	uint32_t buffer = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, to = 0;
	uint32_t t1 = 0;

	ebp = count;
	if ((int32_t)ebp <= 0)
		return;
	ebx = meshes;
	edi = file;
	esi = ebx + 0x40u;
	do
	{
		count = 3u;
		buffer = ebx;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi - 0x1Cu;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi - 0x10u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0012A3EFu, 2, file, to);
		ignored_2 = g_edx;
		count = 1u;
		buffer = esi - 0xCu;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0012A402u, 2, file, to);
		ignored_2 = g_edx;
		count = 1u;
		buffer = esi + 4u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi + 0x10u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0012A41Bu, 2, file, to);
		ignored_2 = g_edx;
		count = 1u;
		buffer = esi + 0x14u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi + 0x20u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0012A431u, 2, file, to);
		ignored_2 = g_edx;
		count = 3u;
		buffer = esi + 0x24u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 3u;
		to = esi + 0x48u;
		file = edi;
		x86_call(vcFileReadU32s_entry, 0x0012A449u, 3, file, to, count);
		ignored = g_eax;
		ignored_2 = g_edx;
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
	uint32_t a = 0, b = 0, base = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, out = 0, scale = 0, vector = 0, vector_2 = 0;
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
			scale = eax;
			vector = edx;
			edx = MEM32(frame + 0x94u);
			MEMF(edi + 0x1Cu) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x58u));
			MEM32(edi) = eax;
			base = edx;
			out = edi + 4u;
			MEMF(edi + 0x20u) = (float)x87_round(stack_9C * FLOAT_AT(frame + 0x54u));
			MEM32(frame + 0x48u) = 1u;
			VectorScaleAdd(out, base, vector, scale);
			if ((MEM8(frame + 0xA4u) & 2u) != 0u)
			{
				b = frame + 0xCu;
				a = frame;
				out = edi + 0x10u;
				Vector3CrossProduct(out, a, b);
			}
		}
		if (esi == MEM32(frame + 0x64u))
			break;
	}
	eax = MEM32(frame + 0x48u);
	if (eax != 0u && (MEM8(frame + 0xA4u) & 2u) != 0u)
	{
		vector_2 = edi + 0x10u;
		VectorNormalize(vector_2, &ignored, &ignored64);
		eax = MEM32(frame + 0x48u);
	}
	g_esp = g_esp + 0xACu;
	return eax;
}

/* Resolves the object through vcObjectCacheData and, when its vertex buffer is writable, locks it with
   VertexBufferLockSpace and VertexBufferLockVertex and records the lock in fields 0x13C and 0x140. */
void MeshLockVertexBuffer(uint32_t handle)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, slot = 0, start_out = 0, vertex_count = 0, vertex_index = 0;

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
		start_out = frame;
		vertex_count = ebx;
		slot = 3u;
		eax = VertexBufferLockSpace(slot, vertex_count, start_out);
		ebp = eax;
		vertex_index = MEM32(esi + 0x64u);
		slot = MEM32(esi + 0x60u);
		eax = VertexBufferLockVertex(slot, vertex_index);
		arg2 = ebx;
		arg1 = ebp;
		arg0 = eax;
		VertexArrayCopyToPositionColorUv(arg0, arg1, arg2);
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
	uint32_t alpha = 0, ambient = 0, base_color = 0, color = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, lights = 0, lights_end = 0, material = 0, normal = 0, out = 0, position = 0, scale = 0, slot = 0, vector = 0, vertex_index = 0;
	uint32_t stack = 0, stack_84 = 0, stack_88 = 0, saved_light_count = 0, saved_light_list = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	saved_light_list = light_list;
	saved_light_count = light_count;
	ecx = handle;
	edx = vcObjectCacheHandle;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		{
			edi = vcObjectCacheData;
			stack_84 = 0u;
		}
		else
		{
			eax = vcClassByType(ecx >> 16);
			edx = ecx;
			vcObjectCacheHandle = edx;
			edi = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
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
		handle = ecx;
		MeshLockVertexBuffer(handle);
		eax = MEM32(esi + 0x13Cu);
		if (eax == 0xFFFFFFFFu)
		{
			g_esp = g_esp + 0x7Cu;
			return;
		}
	}
	vertex_index = MEM32(esi + 0x140u);
	slot = eax;
	eax = VertexBufferLockVertex(slot, vertex_index);
	edx = MEM32(edi + 0x60u);
	MEM32(frame + 0x30u) = eax;
	vertex_index = MEM32(edi + 0x64u);
	slot = edx;
	eax = VertexBufferLockVertex(slot, vertex_index);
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
				base_color = frame;
				color = frame + 0x14u;
				material = esi;
				MeshApplyColorScaleOffset(material, color, base_color);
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
							lights = saved_light_list;
							MEM32(frame + 0x6Cu) = eax;
							alpha = MEM32(frame + 0x20u);
							scale = frame;
							ambient = frame + 0x14u;
							normal = frame + 0x4Cu;
							position = frame + 0x40u;
							eax = LightListComputeColor(position, normal, ambient, scale, alpha, lights, lights_end);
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
					vector = esi;
					out = frame;
					Vector3Copy(out, vector);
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
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, texture_factor = 0;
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
			texture_factor = eax_2;
			vcRenderStates(148) = eax_2;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00135982u, 1, texture_factor);
			ignored = g_eax;
			ignored_2 = g_ecx;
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
			texture_factor = eax_2;
			vcRenderStates(148) = eax_2;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001357A8u, 1, texture_factor);
			ignored = g_eax;
			ignored_2 = g_ecx;
		}
		esi = 1u;
	}
	if (vcRenderStates(59) == esi)
		return;
	vcRenderStates(59) = esi;
	edx = esi;
	ecx = 0x40304u;
	g_ecx = ecx;
	g_edx = edx;
	ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00000000u, 0);
}

/* The vcMesh class destroy: frees what it holds (vcMeshFreeResources), its sub-object list (+0x58) and
   its data records (+0x5C), then the mesh. */
uint32_t vcMesh_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, mesh = 0, ptr = 0;

	esi = object;
	mesh = esi;
	edx = vcMeshFreeResources(edx, mesh);
	ptr = vcMesh_sub_objects(esi);
	g_edx = edx;
	x86_call(crt_free, 0x0013FDB9u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = vcMesh_data_records(esi);
	ptr = edx_2;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013FDC2u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	ptr = esi;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013FDC8u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The vcMesh size in bytes: 0xB8, 0x80 for each sub-object (+0x10), 0x94 for each data record (+0x14)
   and the size of the mesh data (MeshGetDataSize). */
uint32_t vcMesh_GetSize(uint32_t object)
{
	uint32_t eax = 0, ecx = 0, esi = 0, mesh = 0;

	ecx = object;
	eax = vcMesh_sub_object_count(ecx);
	esi = 0xB8u;
	if (eax != 0u)
		esi += eax << 7;
	eax = vcMesh_data_count(ecx);
	if (eax != 0u)
		esi += eax * 0x94u;
	mesh = ecx;
	eax = MeshGetDataSize(mesh);
	eax += esi;
	return eax;
}

/* Reads arg2 records of 0x80 bytes from file arg0 into arg1, using vcFileReadBytes for the first 0x20
   bytes and vcFileReadU32 for two fields, then calls FileReadBox and FileReadU32Block on each record. */
uint32_t MeshReadSubObjectList(uint32_t edx, uint32_t file, uint32_t records, uint32_t count)
{
	uint32_t box = 0, buffer = 0, bytes = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, to = 0;
	uint32_t t1 = 0;

	ebx = count;
	if ((int32_t)ebx <= 0)
		return edx;
	edi = file;
	esi = records + 0x24u;
	do
	{
		bytes = 0x20u;
		to = esi - 0x24u;
		file = edi;
		x86_call(vcFileReadBytes_entry, 0x0013FE42u, 3, file, to, bytes);
		to = esi - 4u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0013FE4Cu, 2, file, to);
		ignored = g_edx;
		to = esi;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x0013FE53u, 2, file, to);
		ignored = g_edx;
		box = esi + 4u;
		file = edi;
		FileReadBox(file, box);
		buffer = esi + 0x1Cu;
		file = edi;
		edx = FileReadU32Block(file, buffer);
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
	uint32_t box = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, meshes = 0, records = 0, size = 0, to = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	if (version < 0x12u)
	{
		eax = 0u;
		return eax;
	}
	esi = file;
	edi = object;
	to = edi;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013FE9Du, 2, file_2, to);
	ignored = g_edx;
	to = edi + 4u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013FEA7u, 2, file_2, to);
	ignored = g_edx;
	to = edi + 8u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013FEB1u, 2, file_2, to);
	ignored = g_edx;
	to = edi + 0xCu;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013FEBBu, 2, file_2, to);
	ignored = g_edx;
	ebx = edi + 0x10u;
	to = ebx;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013FEC5u, 2, file_2, to);
	ignored = g_edx;
	ebp = edi + 0x14u;
	to = ebp;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013FECFu, 2, file_2, to);
	ignored = g_edx;
	count_2 = 4u;
	to = edi + 0x18u;
	file_2 = esi;
	x86_call(vcFileReadU32s_entry, 0x0013FEDBu, 3, file_2, to, count_2);
	ignored_2 = g_eax;
	ignored = g_edx;
	box = edi + 0x28u;
	file_2 = esi;
	FileReadBox(file_2, box);
	box = edi + 0x40u;
	file_2 = esi;
	edx = FileReadBox(file_2, box);
	eax = MEM32(ebx);
	if ((int32_t)eax > 0)
	{
		size = 0x80u;
		count = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF06u, 2, count, size);
		eax = g_eax;
		ignored_3 = g_ecx;
		edx = g_edx;
		count_2 = MEM32(ebx);
		records = eax;
		file_2 = esi;
		vcMesh_sub_objects(edi) = eax;
		edx = MeshReadSubObjectList(edx, file_2, records, count_2);
	}
	eax = MEM32(ebp);
	if ((int32_t)eax > 0)
	{
		size = 0x94u;
		count = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x0013FF28u, 2, count, size);
		eax = g_eax;
		ignored_3 = g_ecx;
		edx = g_edx;
		count_2 = MEM32(ebp);
		meshes = eax;
		file_2 = esi;
		vcMesh_data_records(edi) = eax;
		MeshReadData(file_2, meshes, count_2);
	}
	handle_2 = saved_handle;
	file_2 = esi;
	x86_call(vcObjectLoadChunk_entry, 0x0013FF44u, 2, file_2, handle_2);
	eax = 1u;
	return eax;
}

/* The vcMesh class create: a zeroed mesh of 0xB8 bytes with its two boxes (+0x28 and +0x40) empty
   (FLT_MAX for the minimum, -FLT_MAX for the maximum). */
uint32_t vcMesh_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0xB8u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013FF6Cu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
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
	uint32_t capacity = 0, desc = 0, eax = 0, frame = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	edx = (edx & ~0xFFu) | MEM8(VcMeshText_VA + 0x6u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcMeshText_VA);
	ecx = MEM16(VcMeshText_VA + 0x4u);
	MEM32(frame + 0x30u) = 1u;
	MEM32(frame + 0x3Cu) = 0x13FDD0u;
	MEM32(frame + 0x54u) = 0x13FDE0u;
	MEM32(frame + 0x34u) = 0x13FF60u;
	MEM32(frame + 0x4Cu) = 0x147480u;
	MEM32(frame + 0x38u) = 0x13FDA0u;
	MEM32(frame + 0x40u) = 0x13FE80u;
	MEM32(frame) = 6u;
	MEM32(frame + 4u) = eax;
	MEM16(frame + 8u) = ecx;
	MEM8(frame + 0xAu) = edx;
	MEM32(frame + 0x24u) = 0x68736Du;
	MEM32(frame + 0x28u) = 0x12u;
	eax = vcMesh_GetChunkVersion();
	MEM32(frame + 0x2Cu) = eax;
	capacity = 0x200u;
	desc = frame;
	MEM32(frame + 0x48u) = 0x145B90u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00140040u, 2, desc, capacity);
	edx = g_edx;
	g_esp = g_esp + 0x5Cu;
	return edx;
}

/* Transforms a mesh's vertices by its bone matrices into two vertex buffers, blending each vertex by the
   bone weight from 1.0 - FLOAT_AT(bone + 0x3Cu) and writing the results through the index list at
   ebx+0xAC. */
void SkinMeshVertices(uint32_t multi_sub, uint32_t group_index, uint32_t level, uint32_t mesh)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, saved_esi = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, saved_ecx = 0, saved_ecx_2 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	uint32_t t3 = 0, t8 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	eax = multi_sub;
	ecx = vcMultiSubObject_bone_matrices(eax);
	ebx = mesh;
	esi = group_index * 0x138u + vcMultiSubObject_groups(eax) + 0x130u;
	edx = MEM32(ebx + 0x4u);
	eax = edx * level;
	saved_ecx = ecx;
	ecx = (eax << 4) + MEM32(ebx + 0xA0u);
	saved_esi = esi;
	saved_ecx_2 = ecx;
	stack_54 = MEM32(ebx + 0x7Cu) + eax * 3u * 8u;
	stack_48 = 0u;
	if ((int32_t)edx <= 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	for (;;)
	{
		eax = MEM32(stack_54);
		ebp = MEM32(ebx + 0xACu) + eax * 4u;
		eax = (eax * 3u) << 2;
		edi = (MEM32(ecx + 4u) << 5) + MEM32(ebx + 0xA4u);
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
				stack_200000 = (MEM32(edi + 0x18u) << 6) + saved_ecx;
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
			ebx = mesh;
			ecx = saved_ecx_2;
		}
		eax = MEM32(ecx + 8u);
		edi = (MEM32(ecx + 0xCu) << 6) + MEM32(ebx + 0xA8u);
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
				stack_200000 = (MEM32(edi + 0x30u) << 6) + saved_ecx;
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
				stack_200000 = (MEM32(edi + 0x34u) << 6) + saved_ecx;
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
			ebx = mesh;
			ecx = saved_ecx_2;
		}
		eax = stack_48 + 1u;
		ecx += 0x10u;
		stack_48 = eax;
		saved_ecx_2 = ecx;
		stack_54 = stack_54 + 0x18u;
		if ((int32_t)MEM32(ebx + 0x4u) <= (int32_t)eax)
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
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, base_vertex_index = 0, camera_2 = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, normals = 0, positions = 0, primitive_type = 0, result = 0, right = 0, slot = 0, uvs = 0, vertex_count = 0;
	uint32_t stack_C0 = 0, stack_C4 = 0, stack_C8 = 0, saved_item = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	saved_item = item;
	edx = vcObjectCacheHandle;
	esi = item;
	eax = MEM32(esi + 0x40u);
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
	ecx = MEM32(esi + 0x44u);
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
		item = esi;
		eax = RenderCachedObjectGeometry(camera, item);
		g_esp = g_esp + 0xACu;
		return eax;
	}
	eax = MEM32(esi + 0x48u) * 9u;
	MEM32(frame + 0x24u) = MEM32(esi + 0x44u);
	camera_2 = camera;
	material = ebp + eax * 4u + 0x47Cu;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2);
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
				lights = stack_C8;
				more_lights = stack_C4;
				count_2 = stack_C0;
				LightEnableFromObjectLists(lights, more_lights, count_2);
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
							{
								slot = MEM32(edi + 0x60u);
								VertexBufferSetStream(slot);
							}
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
									uvs = MEM32(frame + 4u);
									normals = MEM32(ebx) + eax;
									positions = ecx;
									count = MEM32(esi + 0xCu);
									VertexBufferFillPositionNormalUv(count, positions, normals, uvs);
									ebp = MEM32(frame);
								}
								else
								{
									arg3 = ebp + edx * 4u;
									arg2 = MEM32(frame + 4u);
									arg1 = ecx;
									arg0 = MEM32(esi + 0xCu);
									VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3);
									ebp = MEM32(frame);
								}
							}
							if ((MEM8(edi) & 1u) == 0u)
							{
								right = frame + 0x2Cu;
								left = (MEM32(frame + 0x28u) << 6) + MEM32(ebp + 0xD0u);
								result = frame + 0x6Cu;
								MatrixMultiply4x4(result, left, right);
								matrix = frame + 0x6Cu;
								TransformSetOrDefault(matrix);
							}
							else
							{
								matrix = frame + 0x2Cu;
								TransformSetOrDefault(matrix);
							}
							if ((MEM8(edi) & 1u) == 0u)
							{
								slot = MEM32(edi + 0x60u);
								VertexBufferSetStream(slot);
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
									uvs = ebp;
									normals = MEM32(ebx) + eax;
									positions = ecx;
									count = MEM32(esi + 0xCu);
									eax = VertexBufferFillPositionNormalUv(count, positions, normals, uvs);
									ebp = MEM32(frame);
								}
								else
								{
									arg3 = ebx + edx * 4u;
									arg2 = ebp;
									arg1 = ecx;
									arg0 = MEM32(esi + 0xCu);
									eax = VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3);
									ebp = MEM32(frame);
									ebx = MEM32(frame + 0x10u);
								}
							}
							base_vertex_index = eax;
							index_data = 0u;
							x86_call(D3DDevice_SetIndices, 0x00141E86u, 2, index_data, base_vertex_index);
							ignored = g_eax;
							ignored_2 = g_ecx;
							ignored_3 = g_edx;
							index_data_2 = MEM32(esi + 0x14u);
							vertex_count = MEM32(esi + 0x10u);
							primitive_type = 5u;
							ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x00141E95u, 3, primitive_type, vertex_count, index_data_2);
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
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base_vertex_index = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, lights = 0, matrix = 0, more_lights = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vertex_count = 0;
	float stack_1FFFFC = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	edi = item;
	eax = MEM32(edi + 0x40u);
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
		count = 0u;
		more_lights = 0u;
		lights = 0u;
		LightEnableFromObjectLists(lights, more_lights, count);
		stage = 0u;
		texture = 0u;
		TextureStageBind(0u, texture, stage);
		base_vertex_index = 0u;
		index_data = 0u;
		x86_call(D3DDevice_SetIndices, 0x00142FF5u, 2, index_data, base_vertex_index);
		ignored_2 = g_eax;
		ignored_3 = g_ecx;
		ignored = g_edx;
		matrix = edi;
		TransformSetOrDefault(matrix);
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
		start_out = frame;
		vertex_count = esi;
		slot = 2u;
		eax = VertexBufferLockSpace(slot, vertex_count, start_out);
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
			slot = 2u;
			VertexBufferSetStream(slot);
			arg2 = esi;
			arg1 = MEM32(frame);
			arg0 = 4u;
			x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, arg0, arg1, arg2);
			eax = g_eax;
			ignored_3 = g_ecx;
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
		slot = 2u;
		VertexBufferSetStream(slot);
		arg2 = esi;
		arg1 = MEM32(frame);
		arg0 = 4u;
		x86_call(D3DDevice_DrawVertices, 0x001434B7u, 3, arg0, arg1, arg2);
		eax = g_eax;
		ignored_3 = g_ecx;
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_ecx = 0;
	float stack_200000 = 0;
	uint32_t t2 = 0, t5 = 0;
	double f1 = 0, t1 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	eax = mesh;
	ebp = vertices;
	edi = (ecx << 4) + MEM32(eax + 0xA0u);
	esi = MEM32(eax + 0xACu) + MEM32(MEM32(eax + 0x7Cu) + ecx * 3u * 8u) * 4u;
	ecx_2 = MEM32(edi);
	edx = (MEM32(edi + 4u) << 5) + MEM32(eax + 0xA4u);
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
					eax = ebp + MEM32(esi) * 3u * 8u;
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
		eax = mesh;
		ecx_2 = saved_ecx;
	}
	SkinnedVertexCount = SkinnedVertexCount + ecx_2;
	ecx_2 = MEM32(edi + 8u);
	edx = (MEM32(edi + 0xCu) << 6) + MEM32(eax + 0xA8u);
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
		edi = bone_matrices;
		stack_200000 = (float)x87_round(1.0 - FLOAT_AT(edx + 0x3Cu));
		eax = stack;
		ebx = (MEM32(edx + 0x30u) << 6) + edi;
		ecx_2 = edx;
		f1 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t3 = x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u)) + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		eax = stack_1C;
		ebx = (MEM32(edx + 0x34u) << 6) + edi;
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
				eax = ebp + MEM32(esi) * 3u * 8u;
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle = 0, matrices = 0, model_handle = 0, motion_number = 0;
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
			motion_number = x87_ftol(FLOAT_AT(esi));
			matrices = ebx;
			model_handle = vcPhysiqueManager_object(edi);
			handle = MEM32(esi - 0x4418u);
			MotionFileBuildBoneMatrices(handle, model_handle, matrices, motion_number);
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
	uint32_t box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, planes = 0, skip_mask = 0, sphere = 0;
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
	ebp = camera;
	edi = manager;
	skip_mask = 0x40u;
	box = edi + 0x60u;
	planes = ebp + 0x90u;
	eax = BoxTestPlanes(planes, box, skip_mask);
	esi = vcPhysiqueManager_first_unit(edi);
	f0 = x87_round(1.0 / x87_round((double)vcPhysiqueManager_fade_far(edi) - (double)vcPhysiqueManager_fade_near(edi)));
	saved_eax = eax;
	MEM32(frame + 0x18u) = 0x40400000u;
	MEMF(frame + 8u) = (float)f0;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return;
	}
	do
	{
		eax = CosmeticUnit_model_index(esi);
		if (MEM32(edi + eax * 4u + 0xC0u) != 0u && MEM32(edi + (CosmeticUnit_swatch_index(esi) + eax * 4u) * 9u * 4u + 0xD0u) != 0u && MEM32(edi + CosmeticUnit_state(esi) * 4u + 0x310u) != 0u)
		{
			ebx = esi + 0x24u;
			MEM32(frame + 0xCu) = CosmeticUnit_position_BITS(esi)[0];
			MEM32(frame + 0x10u) = CosmeticUnit_position_BITS(esi)[1];
			skip_mask = saved_eax;
			MEM32(frame + 0x14u) = CosmeticUnit_position_BITS(esi)[2];
			sphere = frame + 0xCu;
			planes = ebp + 0x90u;
			eax = PlaneSetClassifySphere(planes, sphere, skip_mask);
			if (eax != 0u)
			{
				CosmeticUnit_alpha_BITS(esi) = 0xFFFFFFFFu;
				if (!((double)vcPhysiqueManager_fade_far(edi) > 0.0f))
				{
					ecx = CosmeticUnit_swatch_index(esi) + (CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
					eax_2 = MEM8(ecx);
					MEM8(ecx) = eax_2 + 1u;
					SceneVisibleObjects(((CosmeticUnit_swatch_index(esi) + (CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u) * 4u) << 7) + eax_2) = esi;
					eax = CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u + SceneVisibleCountByMesh_VA;
					MEM8(eax) = MEM8(eax) + 1u;
					eax = CosmeticUnit_state(esi);
					SceneVisibleCountByLayer(eax) = SceneVisibleCountByLayer(eax) + 1u;
				}
				else
				{
					eax = ebp + 0x290u;
					stack_1FFFFC = ebx;
					MEM32(frame) = eax;
					ebx = MEM32(frame);
					ecx = stack_1FFFFC;
					t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(frame + 4u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = x87_round(x87_round(FLOAT_AT(frame + 4u) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(ebp));
					stack_1FFFFC = float_to_bits((float)f0);
					if (!(f0 > (double)vcPhysiqueManager_fade_far(edi)))
					{
						if (!(x87_float(stack_1FFFFC) > (double)vcPhysiqueManager_fade_near(edi)))
						{
							ecx = CosmeticUnit_swatch_index(esi) + (CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
							eax_2 = MEM8(ecx);
							MEM8(ecx) = eax_2 + 1u;
							SceneVisibleObjects(((CosmeticUnit_swatch_index(esi) + (CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u) * 4u) << 7) + eax_2) = esi;
							eax = CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u + SceneVisibleCountByMesh_VA;
							MEM8(eax) = MEM8(eax) + 1u;
							eax = CosmeticUnit_state(esi);
							SceneVisibleCountByLayer(eax) = SceneVisibleCountByLayer(eax) + 1u;
						}
						else
						{
							CosmeticUnit_alpha_BITS(esi) = (x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(x87_float(stack_1FFFFC) - (double)vcPhysiqueManager_fade_near(edi)) * FLOAT_AT(frame + 8u))) * 255.0)) << 24) | 0xFFFFFFu;
							ecx = CosmeticUnit_swatch_index(esi) + (CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u) * 4u + SceneVisibleCountByMaterial_VA;
							eax_2 = MEM8(ecx);
							MEM8(ecx) = eax_2 + 1u;
							SceneVisibleObjects(((CosmeticUnit_swatch_index(esi) + (CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u) * 4u) << 7) + eax_2) = esi;
							eax = CosmeticUnit_model_index(esi) + CosmeticUnit_state(esi) * 4u + SceneVisibleCountByMesh_VA;
							MEM8(eax) = MEM8(eax) + 1u;
							eax = CosmeticUnit_state(esi);
							SceneVisibleCountByLayer(eax) = SceneVisibleCountByLayer(eax) + 1u;
						}
					}
				}
			}
			esi = CosmeticUnit_next(esi);
		}
	} while (esi != 0u);
	g_esp = g_esp + 0x1Cu;
}

/* Draws a mesh object's visible parts: builds the visible lists (SceneBuildVisibleObjectLists), updates
   its motion frames (MotionFileUpdateFrames), and for each layer and mesh in the lists skins its
   vertices (MeshTransformSkinnedVertices) into the vertex buffer set 2 and draws each material's part
   after RenderMaterialBind. */
uint32_t MeshDrawSkinnedVisibleObjects(uint32_t arg0, uint32_t arg1)
{
	uint8_t eax_2 = 0;
	uint32_t base_vertex_index = 0, bone_matrices = 0, camera = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, lights = 0, manager = 0, material = 0, matrix = 0, mesh = 0, more_lights = 0, primitive_type = 0, slot = 0, start_out = 0, texture_factor = 0, transform_state = 0, vertex_count = 0, vertices = 0;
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
	manager = edi;
	SceneBuildVisibleObjectLists(manager, camera);
	MotionFileUpdateFrames(edi);
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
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
					vertices = frame + 0x74u;
					bone_matrices = MEM32(frame + 8u);
					mesh = esi;
					ecx = 0u;
					MeshTransformSkinnedVertices(ecx, mesh, bone_matrices, vertices);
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
					start_out = frame + 0x30u;
					vertex_count = MEM32(ebx + 0xCu);
					slot = 2u;
					eax = VertexBufferLockSpace(slot, vertex_count, start_out);
					ecx = (MEM32(ebx + 0xCu) * 3u) << 3;
					edi = eax;
					eax_2 = (uint8_t)ecx;
					ecx = ecx >> 2;
					esi = frame + 0x74u;
					x86_rep_movs32(edi, esi, ecx);
					x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
					DoNothing();
					slot = 2u;
					VertexBufferSetStream(slot);
					base_vertex_index = MEM32(frame + 0x30u);
					index_data = 0u;
					x86_call(D3DDevice_SetIndices, 0x00145820u, 2, index_data, base_vertex_index);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
					edi = MEM32(frame + 0x10u);
					esi = 0u;
					MEM32(frame + 0x24u) = 0u;
					MEM32(frame + 0x28u) = edi;
					do
					{
						ebp = MEM8(MEM32(frame + 0x14u) + esi);
						if (ebp != 0u)
						{
							camera = saved_arg0;
							material = stack + (MEM32(frame + 0xCu) + esi) * 9u * 4u + 0xD0u;
							RenderMaterialBind(material, camera, &ignored, &ignored_2);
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
								ecx = 0x40304u;
								vcRenderStates(59) = edx;
								g_ecx = ecx;
								g_edx = edx;
								ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x001458DAu, 0);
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
									matrix = frame + 0x34u;
									transform_state = 6u;
									MEM32(frame + 0x6Cu) = MEM32(esi + 0x2Cu);
									MEM32(frame + 0x70u) = 0x3F800000u;
									ignored = x86_call(D3DDevice_SetTransform, 0x00145969u, 2, transform_state, matrix);
									esi = MEM32(esi + 0x3Cu);
									if (esi != vcRenderStates(148))
									{
										texture_factor = esi;
										vcRenderStates(148) = esi;
										x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00145980u, 1, texture_factor);
										ignored = g_eax;
										ignored_2 = g_ecx;
									}
									index_data_2 = MEM32(ebx + 0x14u);
									vertex_count = MEM32(ebx + 0x10u);
									primitive_type = 5u;
									ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x0014598Fu, 3, primitive_type, vertex_count, index_data_2);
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
	uint32_t eax = 0;

	eax = 3u;
	return eax;
}

/* Returns the byte size of a mesh from its header: (field at +0x70 plus count at +0xC times 4) times 6,
   plus the extra sections selected by the flag bits in the first byte (at +0x6C/+0x84/+0x98/+0x9C). */
uint32_t MeshGetDataSize(uint32_t mesh)
{
	uint8_t edx = 0;
	uint32_t eax = 0, ecx = 0, esi = 0;

	ecx = mesh;
	edx = (uint8_t)MEM32(vcMesh_flags_VA(ecx));
	esi = MEM32(ecx + 0xCu);
	eax = ((MEM32(ecx + 0x70u) + esi * 4u) * 3u) << 1;
	if ((edx & 1u) != 0u)
		eax += (MEM32(ecx + 0x6Cu) + (esi + (MEM32(ecx + 0x98u) + MEM32(ecx + 0x9Cu) * 2u) * 2u) * 4u) * 4u;
	if ((edx & 2u) != 0u)
		eax += (MEM32(ecx + 0x84u) * 3u * 8u + 0xCu) * MEM32(ecx + 0x6Cu);
	return eax;
}

/* Frees the mesh's buffers at offsets 0x78 and 0x7C with crt_free, and when the mesh's flag byte has bit
   1 set frees the extra buffers 0xA0 through 0xB4, and when bit 2 is set releases the two objects at
   0x90 and 0x94 with D3DResourceReleaseIfSet and clears them. */
uint32_t vcMeshFreeResources(uint32_t edx, uint32_t mesh)
{
	uint32_t edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, resource = 0;

	esi = mesh;
	ptr = MEM32(esi + 0x78u);
	g_edx = edx;
	x86_call(crt_free, 0x00145ADEu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = MEM32(esi + 0x7Cu);
	g_edx = edx;
	x86_call(crt_free, 0x00145AE7u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	if ((vcMesh_flags(esi) & 1u) != 0u)
	{
		edx_2 = MEM32(esi + 0xA0u);
		ptr = edx_2;
		g_edx = edx_2;
		x86_call(crt_free, 0x00145AFCu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		ptr = MEM32(esi + 0xA4u);
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B08u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		ptr = MEM32(esi + 0xA8u);
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B14u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		edx = MEM32(esi + 0xACu);
		ptr = edx;
		g_edx = edx;
		x86_call(crt_free, 0x00145B20u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		ptr = MEM32(esi + 0xB0u);
		g_edx = edx;
		x86_call(crt_free, 0x00145B2Cu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		ptr = MEM32(esi + 0xB4u);
		g_edx = edx;
		x86_call(crt_free, 0x00145B38u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	if ((vcMesh_flags(esi) & 2u) != 0u)
	{
		edx = MEM32(esi + 0x90u);
		resource = edx;
		D3DResourceReleaseIfSet(resource, &ignored, &edx);
		resource = MEM32(esi + 0x94u);
		D3DResourceReleaseIfSet(resource, &ignored, &edx);
		MEM32(esi + 0x90u) = 0u;
		MEM32(esi + 0x94u) = 0u;
	}
	return edx;
}

/* Returns the value at offset 0x80 of a scene object when bit 2 of its first byte is set, otherwise 0;
   SceneObjectCopyBoundsAndChildCount stores that result into the destination's 0x200 field. */
uint32_t SceneObjectGetChildCount(uint32_t object)
{
	uint32_t eax = 0;

	eax = object;
	if ((MEM8(eax) & 2u) == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(eax + 0x80u);
	return eax;
}

/* The vcMesh class's chunk load (vcMesh_GetChunkVersion's chunk): reads the mesh's vertex count (+0x6C),
   its triangles' indices (+0x78) and one index range for each of its sub-objects (+0x7C), then by its
   flags the tables of bit 1, the two vertex buffers of bit 2 it makes and fills (VertexBufferCreate), or
   else its vertices into the shared vertex space (VertexBufferLockSpace). Hands back 1. */
uint32_t vcMesh_LoadChunk(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t buffer = 0, bytes = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lock_flags = 0, size = 0, size_2 = 0, slot = 0, start_out = 0, stride = 0, to = 0, vertex_buffer = 0, vertex_count = 0, vertex_count_2 = 0;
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
	to = edi + 0x68u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x00145BA9u, 2, file, to);
	ignored = g_edx;
	ebp = edi + 0x6Cu;
	to = ebp;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x00145BB3u, 2, file, to);
	ignored = g_edx;
	ebx = edi + 0x70u;
	to = ebx;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x00145BBDu, 2, file, to);
	ignored = g_edx;
	to = edi + 0x74u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x00145BC7u, 2, file, to);
	edx = g_edx;
	size_2 = (MEM32(ebx) * 3u) << 1;
	g_edx = edx;
	x86_call(crt_malloc, 0x00145BD4u, 1, size_2);
	eax = g_eax;
	edx = g_edx;
	count_2 = MEM32(ebx) * 3u;
	to = eax;
	file = esi;
	MEM32(edi + 0x78u) = eax;
	x86_call(vcFileReadU16s_entry, 0x00145BE4u, 3, file, to, count_2);
	edx = g_edx;
	size = 0x18u;
	count = MEM32(edi + 0xCu);
	g_edx = edx;
	x86_call(crt_calloc, 0x00145BEFu, 2, count, size);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	MEM32(edi + 0x7Cu) = eax;
	ebx = 0u;
	stack = 0u;
	if ((int32_t)MEM32(edi + 0xCu) > 0)
	{
		do
		{
			to = MEM32(edi + 0x7Cu) + ebx;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x00145C0Eu, 2, file, to);
			ignored = g_edx;
			to = MEM32(edi + 0x7Cu) + ebx + 4u;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x00145C1Cu, 2, file, to);
			ignored = g_edx;
			to = MEM32(edi + 0x7Cu) + ebx + 0xCu;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x00145C2Au, 2, file, to);
			ignored = g_edx;
			to = MEM32(edi + 0x7Cu) + ebx + 8u;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x00145C38u, 2, file, to);
			ignored = g_edx;
			to = MEM32(edi + 0x7Cu) + ebx + 0x10u;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x00145C46u, 2, file, to);
			ignored = g_edx;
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
		to = ebx;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x00145C85u, 2, file, to);
		ignored = g_edx;
		to = ebx + 4u;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x00145C8Fu, 2, file, to);
		ignored = g_edx;
		edx = MEM32(edi + 0xCu);
		MEM32(frame) = MEM32(ebp);
		eax = MEM32(ebx);
		stack = edx;
		if (eax == 0u)
			MEM32(ebx + 0xCu) = 0u;
		else
		{
			size = 0x20u;
			count = eax;
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CAEu, 2, count, size);
			eax = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			MEM32(ebx + 0xCu) = eax;
		}
		eax = MEM32(ebx + 4u);
		if (eax == 0u)
			MEM32(ebx + 0x10u) = 0u;
		else
		{
			size = 0x40u;
			count = eax;
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CCCu, 2, count, size);
			eax = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			MEM32(ebx + 0x10u) = eax;
		}
		size = 0x10u;
		count = stack;
		g_edx = edx;
		x86_call(crt_calloc, 0x00145CE7u, 2, count, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		edx = MEM32(frame);
		size = 4u;
		count = edx;
		MEM32(ebx + 8u) = eax;
		g_edx = edx;
		x86_call(crt_calloc, 0x00145CF6u, 2, count, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		ecx = MEM32(ebx + 8u);
		MEM32(ebx + 0x14u) = eax;
		bytes = MEM32(edi + 0xCu) << 4;
		to = ecx;
		file = esi;
		x86_call(vcFileReadIfOpen_entry, 0x00145D0Au, 3, file, to, bytes);
		ignored_3 = g_eax;
		ignored = g_edx;
		count_2 = MEM32(ebp);
		to = MEM32(ebx + 0x14u);
		file = esi;
		x86_call(vcFileReadU32s_entry, 0x00145D18u, 3, file, to, count_2);
		ignored_3 = g_eax;
		ignored = g_edx;
		bytes = MEM32(ebx) << 5;
		to = MEM32(ebx + 0xCu);
		file = esi;
		x86_call(vcFileReadIfOpen_entry, 0x00145D28u, 3, file, to, bytes);
		ignored_3 = g_eax;
		ignored = g_edx;
		bytes = MEM32(ebx + 4u) << 6;
		to = MEM32(ebx + 0x10u);
		file = esi;
		x86_call(vcFileReadIfOpen_entry, 0x00145D39u, 3, file, to, bytes);
		ignored_3 = g_eax;
		ignored = g_edx;
		if ((MEM8(edi + 0x68u) & 8u) != 0u)
		{
			edx = (MEM32(ebp) * MEM32(edi + 0x74u)) << 3;
			size_2 = edx;
			g_edx = edx;
			x86_call(crt_malloc, 0x00145D53u, 1, size_2);
			eax = g_eax;
			edx = g_edx;
			MEM32(ebx + 0x18u) = eax;
			count_2 = MEM32(ebp) * MEM32(edi + 0x74u);
			buffer = eax;
			file = esi;
			FileReadPairs(file, buffer, count_2);
		}
		if ((MEM8(edi + 0x68u) & 4u) != 0u)
		{
			edx = MEM32(ebp) << 2;
			size_2 = edx;
			g_edx = edx;
			x86_call(crt_malloc, 0x00145D7Au, 1, size_2);
			eax = g_eax;
			edx = g_edx;
			MEM32(ebx + 0x1Cu) = eax;
			count_2 = MEM32(ebp);
			to = eax;
			file = esi;
			x86_call(vcFileReadU32s_entry, 0x00145D88u, 3, file, to, count_2);
			ignored_3 = g_eax;
			ignored = g_edx;
		}
	}
	if ((MEM8(edi) & 2u) != 0u)
	{
		ebx = edi + 0x80u;
		to = ebx;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x00145DA1u, 2, file, to);
		ignored = g_edx;
		to = ebx + 4u;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x00145DABu, 2, file, to);
		ignored = g_edx;
		to = ebx + 8u;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x00145DB5u, 2, file, to);
		ignored = g_edx;
		to = ebx + 0xCu;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x00145DBFu, 2, file, to);
		edx = g_edx;
		eax = MEM32(ebx + 4u) * MEM32(ebp);
		stride = 0x18u;
		vertex_count_2 = eax;
		MEM32(frame) = eax;
		VertexBufferCreate(vertex_count_2, stride, &eax, &ignored_2, &edx);
		lock_flags = 0u;
		vertex_buffer = eax;
		MEM32(ebx + 0x10u) = eax;
		g_edx = edx;
		x86_call(D3DVertexBuffer_Lock2, 0x00145DE4u, 2, vertex_buffer, lock_flags);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		bytes = (MEM32(frame) * 3u) << 3;
		to = eax;
		file = esi;
		g_edx = edx;
		x86_call(vcFileReadIfOpen_entry, 0x00145DF6u, 3, file, to, bytes);
		ignored_3 = g_eax;
		edx = g_edx;
		eax = MEM32(ebp);
		stride = 0xCu;
		vertex_count_2 = eax;
		MEM32(frame) = eax;
		VertexBufferCreate(vertex_count_2, stride, &eax, &ignored_2, &edx);
		lock_flags = 0u;
		vertex_buffer = eax;
		MEM32(ebx + 0x14u) = eax;
		x86_call(D3DVertexBuffer_Lock2, 0x00145E1Au, 2, vertex_buffer, lock_flags);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored = g_edx;
		bytes = (MEM32(frame) * 3u) << 2;
		to = eax;
		file = esi;
		x86_call(vcFileReadIfOpen_entry, 0x00145E2Cu, 3, file, to, bytes);
		ignored_3 = g_eax;
		ignored = g_edx;
	}
	if ((MEM8(edi) & 7u) != 0u)
	{
		MEM32(edi + 0x64u) = 0xFFFFFFFFu;
		MEM32(edi + 0x60u) = 0xFFFFFFFFu;
		eax = 1u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	if ((MEM8(edi + 0x68u) & 4u) == 0u)
	{
		start_out = frame + 0x14u;
		vertex_count = MEM32(ebp);
		slot = 4u;
		eax = VertexBufferLockSpace(slot, vertex_count, start_out);
		ecx = MEM32(frame + 0x14u);
		to = frame;
		file = esi;
		ebx = eax;
		MEM32(edi + 0x60u) = 4u;
		MEM32(edi + 0x64u) = ecx;
		x86_call(vcFileReadU32_entry, 0x00145EBEu, 2, file, to);
		ignored = g_edx;
		bytes = MEM32(ebp) << 5;
		to = ebx;
		file = esi;
		x86_call(vcFileReadIfOpen_entry, 0x00145ECCu, 3, file, to, bytes);
		ignored_3 = g_eax;
		ignored = g_edx;
	}
	else
	{
		start_out = frame + 0x14u;
		vertex_count = MEM32(ebp);
		slot = 3u;
		eax = VertexBufferLockSpace(slot, vertex_count, start_out);
		edx = MEM32(frame + 0x14u);
		ebx = eax;
		to = frame;
		file = esi;
		MEM32(edi + 0x60u) = 3u;
		MEM32(edi + 0x64u) = edx;
		x86_call(vcFileReadU32_entry, 0x00145E7Du, 2, file, to);
		ignored = g_edx;
		bytes = (MEM32(ebp) * 3u) << 3;
		to = ebx;
		file = esi;
		x86_call(vcFileReadIfOpen_entry, 0x00145E8Fu, 3, file, to, bytes);
		ignored_3 = g_eax;
		ignored = g_edx;
	}
	DoNothing();
	eax = 1u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Computes vertex and index offsets from the mesh's cycle position (via crt_modf) and the flag bits at
   offset 0 (wrap, fan, strip and mirror modes), then submits the geometry to
   D3DDevice_SetVertexShaderInput. */
double vcMeshSubmitGeometry(uint32_t eax, uint32_t ecx, uint32_t edx, uint32_t ebx, uint32_t first_vertex, uint32_t shader_handle)
{
	uint8_t eax_2 = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax_3 = 0, ebp = 0, ecx_2 = 0, edi = 0, edx_2 = 0, esi = 0, frame = 0, ignored = 0, integer_part = 0;
	uint32_t saved_shader_handle = 0;
	float stack = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	saved_shader_handle = shader_handle;
	ebp = first_vertex;
	esi = ecx;
	eax -= MEM32(esi + 0x10u);
	f0 = (double)(int32_t)eax;
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(f0 * FLOAT_AT(ebx + 0xCu));
	MEM32(frame + 8u) = frame + 0x1Cu;
	stack = (float)x87_round(f0 * 0.033f);
	MEMD(frame) = stack;
	arg0 = MEM32(frame);
	arg1 = MEM32(frame + 4u);
	integer_part = MEM32(frame + 8u);
	g_ecx = ecx;
	x86_call(crt_modf, 0x00145F32u, 3, arg0, arg1, integer_part);
	ecx = g_ecx;
	edx = g_edx;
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
	MEM32(frame + 0x38u) = ((esi + ebp) * 3u) << 3;
	MEM32(frame + 0x2Cu) = ((eax_3 * edx_2 + ebp) * 3u) << 3;
	MEM32(frame + 8u) = frame + 0x24u;
	MEM32(frame + 0x3Cu) = ecx_2;
	MEM32(frame + 4u) = 3u;
	MEM32(frame) = saved_shader_handle;
	MEM32(frame + 0x24u) = edi;
	MEM32(frame + 0x28u) = 0x18u;
	MEM32(frame + 0x30u) = edi;
	MEM32(frame + 0x34u) = 0x18u;
	MEM32(frame + 0x40u) = 0xCu;
	MEM32(frame + 0x44u) = (ebp * 3u) << 2;
	arg0 = MEM32(frame);
	arg1 = MEM32(frame + 4u);
	arg2 = MEM32(frame + 8u);
	ignored = x86_call(D3DDevice_SetVertexShaderInput, 0x0014608Fu, 3, arg0, arg1, arg2);
	f0 = FLOAT_AT(frame + 0x18u);
	g_esp = g_esp + 0x48u;
	return f0;
}

/* Builds a position and a scale vector from the mesh, resolves the object at offset 0x1F4 through
   vcObjectCacheHandle, vcObjectCacheData and vcClassByType, and uploads them as vertex shader constants
   0x73, 0x74 and 0x75 with D3DDevice_SetVertexShaderConstant1. */
uint32_t vcMeshSetShaderConstants(uint32_t object, uint32_t material)
{
	uint32_t color = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	stack = object;
	color = frame;
	LevelAmbientColorGet(color, &ignored, &ignored_2);
	edx = material;
	ebx = frame;
	ecx = edx + 0x24u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	MEM32(frame + 0x18u) = MEM32(edx + 0x30u);
	edx = frame + 0xCu;
	ecx = 0x73u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146107u, 0);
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
			ecx = material;
			eax = frame + 0xCu;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
		}
	}
	edx = frame + 0x1Cu;
	ecx = 0x74u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001461F2u, 0);
	edx = frame + 0xCu;
	ecx = 0x75u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146200u, 0);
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
	uint32_t a = 0, arg0 = 0, arg1_2 = 0, arg2 = 0, b = 0, base_vertex_index = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, first_vertex = 0, frame = 0, ignored = 0, ignored_2 = 0, index_data = 0, index_data_2 = 0, material_2 = 0, out = 0, primitive_type = 0, shader_handle = 0, slot = 0, vertex_count = 0;
	uint32_t saved_arg1 = 0, saved_object = 0;
	float stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	saved_object = object;
	saved_arg1 = arg1;
	base_vertex_index = 0u;
	index_data = 0u;
	g_edx = edx;
	x86_call(D3DDevice_SetIndices, 0x00146223u, 2, index_data, base_vertex_index);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ebp = material;
	edi = saved_object;
	ebx = saved_arg1;
	if ((MEM8(ebp + 0x34u) & 0x40u) != 0u || (MEM8(ebx + 8u) & 4u) != 0u)
	{
		slot = 3u;
		edx = VertexShaderSelectSlot(edx, slot);
		slot = 3u;
		eax = VertexShaderGetHandle(slot);
		esi = eax;
	}
	else
	{
		slot = 4u;
		VertexShaderSelectSlot(edx, slot);
		slot = 4u;
		eax = VertexShaderGetHandle(slot);
		material_2 = ebp;
		object = edi;
		esi = eax;
		edx = vcMeshSetShaderConstants(object, material_2);
	}
	ebp = batch;
	shader_handle = esi;
	esi = camera;
	first_vertex = MEM32(ebp);
	eax = Camera_time(esi);
	ecx = edi + 0x200u;
	ebx += 0x20u;
	f0 = vcMeshSubmitGeometry(eax, ecx, edx, ebx, first_vertex, shader_handle);
	stack = (float)f0;
	edi = item;
	b = esi + 0x210u;
	a = edi;
	out = frame + 0x10u;
	Matrix4x4MultiplyTransposed(out, a, b);
	edx_2 = frame + 0x10u;
	ecx = 0x60u;
	g_ecx = ecx;
	g_edx = edx_2;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x001462C8u, 0);
	edx_2 = frame;
	ecx = 0x64u;
	MEMF(frame + 4u) = (float)x87_round(1.0 - stack);
	MEM32(frame) = float_to_bits(stack);
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0x3F800000u;
	g_ecx = ecx;
	g_edx = edx_2;
	ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001462FCu, 0);
	b = esi + 0x150u;
	a = edi;
	out = frame + 0x50u;
	Matrix4x4MultiplyTransposed(out, a, b);
	arg0 = 0xCu;
	edx_2 = frame + 0x50u;
	ecx = 0x6Cu;
	g_ecx = ecx;
	g_edx = edx_2;
	x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00146321u, 1, arg0);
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
	index_data_2 = MEM32(ebp + 0x14u);
	vertex_count = MEM32(ebp + 0x10u);
	primitive_type = 5u;
	ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x0014635Eu, 3, primitive_type, vertex_count, index_data_2);
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		ecx = D3D__DirtyFlags | edi;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = ecx;
		D3D__RenderState(93) = eax;
	}
	arg2 = esi;
	arg1_2 = esi;
	arg0 = esi;
	vcVertexShaderInUse = 1u;
	eax = x86_call(D3DDevice_SetVertexShaderInput, 0x00146397u, 3, arg0, arg1_2, arg2);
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
