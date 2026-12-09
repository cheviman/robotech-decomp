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
	uint32_t buffer = 0, ebp = 0, ebx = 0, esi = 0, file_2 = 0, ignored = 0, ignored_2 = 0, to = 0;
	uint32_t t1 = 0;

	ebp = count;
	if ((int32_t)ebp <= 0)
		return;
	ebx = meshes;
	file_2 = file;
	esi = ebx + 0x40u;
	do
	{
		count = 3u;
		buffer = ebx;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi - 0x1Cu;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi - 0x10u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0012A3EFu, 2, file, to);
		ignored_2 = g_edx;
		count = 1u;
		buffer = esi - 0xCu;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0012A402u, 2, file, to);
		ignored_2 = g_edx;
		count = 1u;
		buffer = esi + 4u;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi + 0x10u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0012A41Bu, 2, file, to);
		ignored_2 = g_edx;
		count = 1u;
		buffer = esi + 0x14u;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi + 0x20u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0012A431u, 2, file, to);
		ignored_2 = g_edx;
		count = 3u;
		buffer = esi + 0x24u;
		file = file_2;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 3u;
		to = esi + 0x48u;
		file = file_2;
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
uint32_t MeshRayIntersect(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t ray, uint32_t triangle_count, uint32_t vertices, uint32_t indices, uint32_t flags, uint32_t hit)
{
	uint8_t eax_2 = 0;
	uint32_t a = 0, b = 0, base = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, out = 0, scale = 0, vector = 0, vector_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = ray;
	MEM32(g_esp + 8u) = triangle_count;
	MEM32(g_esp + 0xCu) = vertices;
	MEM32(g_esp + 0x10u) = indices;
	MEM32(g_esp + 0x14u) = flags;
	MEM32(g_esp + 0x18u) = hit;
	g_esp = g_esp - 0x9Cu;
	eax = MEM32(g_esp + 0xA4u);
	ecx = MEM32(g_esp + 0xB0u) & 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0xB0u);
	MEM32(g_esp + 0x90u) = ecx;
	ecx = MEM32(MEM32(g_esp + 0xA4u) + 0x18u);
	edx = esi_2 + eax * 3u * 2u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0xBCu);
	eax = 0u;
	MEM32(g_esp + 0x78u) = edx;
	MEM32(g_esp + 0x5Cu) = 0u;
	MEM32(edi_2) = ecx;
	if (esi_2 == edx)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x9Cu;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	MEM32(g_esp + 0x80u) = g_esp + 0x14u;
	MEM32(g_esp + 0x90u) = g_esp + 0x20u;
	MEM32(g_esp + 0x70u) = g_esp + 0x20u;
	MEM32(g_esp + 0x88u) = g_esp + 0x2Cu;
	eax = g_esp + 0x2Cu;
	ecx = g_esp + 0x14u;
	edx = g_esp + 0x38u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	MEM32(g_esp + 0x9Cu) = eax;
	MEM32(g_esp + 0xA4u) = ecx;
	MEM32(g_esp + 0x90u) = edx;
	eax = g_esp + 0x18u;
	ecx = g_esp + 0x3Cu;
	edx = g_esp + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0xB8u);
	MEM32(g_esp + 0xA4u) = eax;
	MEM32(g_esp + 0x8Cu) = ecx;
	MEM32(g_esp + 0x84u) = edx;
	for (;;)
	{
		ecx = ebp_2 + MEM16(esi_2) * 3u * 4u;
		MEM32(g_esp + 0x10u) = ebp_2 + MEM16(esi_2 + 2u) * 3u * 4u;
		esi_2 += 4u;
		eax = MEM16(esi_2);
		MEM32(g_esp + 0x18u) = ecx;
		MEM32(g_esp + 0x14u) = ebp_2 + eax * 3u * 4u;
		ebx_2 = MEM32(g_esp + 0x10u);
		ecx = MEM32(g_esp + 0x18u);
		eax = MEM32(g_esp + 0x88u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ebx_2 = MEM32(g_esp + 0x14u);
		ecx = MEM32(g_esp + 0x18u);
		eax = MEM32(g_esp + 0x98u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		edx = MEM32(g_esp + 0xB0u) + 0xCu;
		MEM32(g_esp + 0x14u) = edx;
		ebx_2 = MEM32(g_esp + 0x14u);
		ecx = MEM32(g_esp + 0x78u);
		eax = MEM32(g_esp + 0x90u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		ebx_2 = MEM32(g_esp + 0xA8u);
		ecx = MEM32(g_esp + 0xA0u);
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(g_esp + 0x58u) = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
		ebx_2 = MEM32(g_esp + 0xB0u);
		ecx = MEM32(g_esp + 0x18u);
		eax = MEM32(g_esp + 0x94u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		ebx_2 = MEM32(g_esp + 0x8Cu);
		ecx = MEM32(g_esp + 0xA4u);
		eax = MEM32(g_esp + 0x84u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		esi_2 += 2u;
		if (!(FLOAT_AT(g_esp + 0x58u) > 0.0001f))
		{
			if (MEM32(g_esp + 0x9Cu) == 0u || !(FLOAT_AT(g_esp + 0x58u) < -0.0001f))
			{
				if (esi_2 == MEM32(g_esp + 0x80u))
					break;
				continue;
			}
			MEM32(g_esp + 0x14u) = g_esp + 0x34u;
			MEM32(g_esp + 0x10u) = g_esp + 0x40u;
			ebx_2 = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x14u);
			t5 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x5Cu) = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(g_esp + 0x5Cu);
			ecx = MEM32(g_esp + 0x5Cu);
			MEM32(g_esp + 0x74u) = ecx;
			if (f0 > 0.0f || FLOAT_AT(g_esp + 0x5Cu) < FLOAT_AT(g_esp + 0x58u))
			{
				if (esi_2 == MEM32(g_esp + 0x80u))
					break;
				continue;
			}
			MEM32(g_esp + 0x14u) = g_esp + 0x4Cu;
			MEM32(g_esp + 0x10u) = edx;
			ebx_2 = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x14u);
			t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x68u) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(g_esp + 0x68u);
			ecx = MEM32(g_esp + 0x68u);
			MEM32(g_esp + 0x70u) = ecx;
			if (f0 > 0.0f || x87_round(FLOAT_AT(g_esp + 0x68u) + FLOAT_AT(g_esp + 0x5Cu)) < FLOAT_AT(g_esp + 0x58u))
			{
				if (esi_2 == MEM32(g_esp + 0x80u))
					break;
				continue;
			}
		}
		else
		{
			MEM32(g_esp + 0x14u) = g_esp + 0x34u;
			MEM32(g_esp + 0x10u) = g_esp + 0x40u;
			ebx_2 = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x14u);
			t7 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x60u) = (float)x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(g_esp + 0x60u);
			MEM32(g_esp + 0x74u) = MEM32(g_esp + 0x60u);
			if (f0 < 0.0f || FLOAT_AT(g_esp + 0x60u) > FLOAT_AT(g_esp + 0x58u))
			{
				if (esi_2 == MEM32(g_esp + 0x80u))
					break;
				continue;
			}
			MEM32(g_esp + 0x14u) = g_esp + 0x4Cu;
			MEM32(g_esp + 0x10u) = edx;
			ebx_2 = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x14u);
			t8 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x6Cu) = (float)x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(g_esp + 0x6Cu);
			MEM32(g_esp + 0x70u) = MEM32(g_esp + 0x6Cu);
			if (f0 < 0.0f || x87_round(FLOAT_AT(g_esp + 0x6Cu) + FLOAT_AT(g_esp + 0x60u)) > FLOAT_AT(g_esp + 0x58u))
			{
				if (esi_2 == MEM32(g_esp + 0x80u))
					break;
				continue;
			}
		}
		f0 = x87_round(1.0 / FLOAT_AT(g_esp + 0x58u));
		MEM32(g_esp + 0x14u) = g_esp + 0x4Cu;
		MEM32(g_esp + 0x18u) = g_esp + 0x28u;
		MEMF(g_esp + 0x10u) = (float)f0;
		ebx_2 = MEM32(g_esp + 0x18u);
		ecx = MEM32(g_esp + 0x14u);
		t9 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(g_esp + 0x7Cu) = (float)x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
		f0 = x87_round(FLOAT_AT(g_esp + 0x7Cu) * FLOAT_AT(g_esp + 0x10u));
		MEMF(g_esp + 0x18u) = (float)f0;
		if (f0 >= 0.0f && FLOAT_AT(g_esp + 0x18u) <= FLOAT_AT(edi_2))
		{
			eax = MEM32(g_esp + 0x18u);
			f0 = x87_round(FLOAT_AT(g_esp + 0x10u) * FLOAT_AT(g_esp + 0x74u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			edx = MEM32(g_esp + 0xB8u);
			MEMF(edi_2 + 0x1Cu) = (float)f0;
			f0 = FLOAT_AT(g_esp + 0x18u);
			MEM32(edi_2) = eax;
			f0 = x87_round(f0 * FLOAT_AT(g_esp + 0x78u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2 + 4u;
			MEMF(edi_2 + 0x20u) = (float)f0;
			MEM32(g_esp + 0x74u) = 1u;
			out = MEM32(g_esp);
			base = MEM32(g_esp + 4u);
			vector_2 = MEM32(g_esp + 8u);
			scale = MEM32(g_esp + 0xCu);
			VectorScaleAdd(out, base, vector_2, scale, &ignored, &ecx);
			eax_2 = MEM8(g_esp + 0xD0u);
			g_esp = g_esp + 0x10u;
			if ((eax_2 & 2u) != 0u)
			{
				ecx = g_esp + 0x28u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				edx = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2 + 0x10u;
				out = MEM32(g_esp);
				a = MEM32(g_esp + 4u);
				b = MEM32(g_esp + 8u);
				Vector3CrossProduct(out, a, b, &ignored, &ecx);
				g_esp = g_esp + 0xCu;
			}
		}
		if (esi_2 == MEM32(g_esp + 0x80u))
			break;
	}
	eax = MEM32(g_esp + 0x64u);
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	if (eax != 0u && (MEM8(g_esp + 0xB8u) & 2u) != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x10u;
		vector = MEM32(g_esp);
		VectorNormalize(ecx, vector, &ignored, &ebx_2, &ebp_2, &ignored64);
		eax = MEM32(g_esp + 0x60u);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x9Cu;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* Resolves the object through vcObjectCacheData and, when its vertex buffer is writable, locks it with
   VertexBufferLockSpace and VertexBufferLockVertex and records the lock in fields 0x13C and 0x140. */
void MeshLockVertexBuffer(uint32_t handle, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, slot = 0, start_out = 0, vertex_count = 0, vertex_index = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = handle;
	eax = MEM32(g_esp + 4u);
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi_2 = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			edi_2 = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi_2 = eax;
	}
	ecx = MEM32(edi_2 + 8u);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		{
			edi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			esi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 8u;
			*p_esi = esi_2;
			*p_edi = edi_2;
			return;
		}
		vcObjectCacheHandle = ecx;
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
		vcObjectCacheData = ecx;
		esi_2 = ecx;
	}
	else
		esi_2 = eax;
	if (esi_2 == 0u)
	{
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	eax = 4u;
	if ((4u & MEM8(esi_2 + 0x68u)) == 0u)
	{
		if (MEM32(esi_2 + 0x60u) != eax || MEM32(edi_2 + 0x13Cu) != 0xFFFFFFFFu)
		{
			edi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			esi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 8u;
			*p_esi = esi_2;
			*p_edi = edi_2;
			return;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_ebx;
		ebx = MEM32(esi_2 + 0x6Cu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_ebp;
		edx = g_esp + 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 3u;
		slot = MEM32(g_esp);
		vertex_count = MEM32(g_esp + 4u);
		start_out = MEM32(g_esp + 8u);
		eax = VertexBufferLockSpace(slot, vertex_count, start_out);
		ecx = MEM32(esi_2 + 0x6Cu);
		edx = MEM32(esi_2 + 0x60u);
		ebp = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2 + 0x64u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		slot = MEM32(g_esp);
		vertex_index = MEM32(g_esp + 8u);
		eax = VertexBufferLockVertex(slot, vertex_index);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		arg0 = MEM32(g_esp);
		arg1 = MEM32(g_esp + 4u);
		arg2 = MEM32(g_esp + 8u);
		VertexArrayCopyToPositionColorUv(ebx, ebp, arg0, arg1, arg2, &esi_2, &edi_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2 + 0x60u);
		DoNothing();
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 3u;
		DoNothing();
		ecx = MEM32(g_esp + 0x40u);
		g_esp = g_esp + 0x2Cu;
		*p_ebp = MEM32(g_esp);
		MEM32(edi_2 + 0x13Cu) = 3u;
		g_esp = g_esp + 4u;
		*p_ebx = MEM32(g_esp);
		MEM32(edi_2 + 0x140u) = ecx;
		g_esp = g_esp + 4u;
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	MEM32(edi_2 + 0x13Cu) = MEM32(esi_2 + 0x60u);
	MEM32(edi_2 + 0x140u) = MEM32(esi_2 + 0x64u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Walks the objects of a mesh and for each vertex writes a packed RGBA color built from float channels
   scaled by 255, transforming the vertex data through MeshApplyColorScaleOffset and
   LightListComputeColor. */
void MeshWriteVertexColors(uint32_t handle, uint32_t light_list, uint32_t light_count, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint16_t eax_2 = 0;
	uint32_t alpha = 0, ambient = 0, base_color = 0, color = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, lights = 0, lights_end = 0, material = 0, normal = 0, out = 0, position = 0, scale = 0, slot = 0, vector = 0, vertex_index = 0;
	uint32_t stack = 0, stack_84 = 0, stack_88 = 0, saved_ebx = 0, saved_ebp = 0, saved_light_count = 0, saved_light_list = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x7Cu;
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
		handle = handle_2;
		MeshLockVertexBuffer(handle, p_ebx, p_ebp, &esi, &edi);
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
	MEM32(g_esp + 0x30u) = eax;
	vertex_index = MEM32(edi + 0x64u);
	slot = edx;
	eax = VertexBufferLockVertex(slot, vertex_index);
	MEM32(g_esp + 0x28u) = eax;
	eax = MEM32(edi + 8u);
	MEM32(g_esp + 0x2Cu) = saved_light_list + saved_light_count * 4u;
	MEM32(g_esp + 0xCu) = 0u;
	if ((int32_t)eax <= 0)
	{
		DoNothing();
		DoNothing();
		g_esp = g_esp + 0x7Cu;
		return;
	}
	saved_ebx = *p_ebx;
	saved_ebp = *p_ebp;
	do
	{
		ecx = MEM32(edi + 4u);
		eax = 0u;
		MEM32(g_esp + 0x24u) = 0u;
		if ((int32_t)ecx > 0)
		{
			MEM32(g_esp + 0x10u) = esi + 0xCu;
			for (;;)
			{
				ebx = MEM32(esi + 4u) * MEM32(g_esp + 0xCu) + eax;
				eax = MEM32(MEM32(g_esp + 0x10u));
				if (eax != vcObjectCacheHandle)
				{
					if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					{
						ecx = MEM32(edi + 4u);
						esi = stack_84;
						edx = MEM32(g_esp + 0x10u) + 0x24u;
						eax = MEM32(g_esp + 0x24u) + 1u;
						MEM32(g_esp + 0x24u) = eax;
						MEM32(g_esp + 0x10u) = edx;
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
					edx = MEM32(g_esp + 0x10u) + 0x24u;
					eax = MEM32(g_esp + 0x24u) + 1u;
					MEM32(g_esp + 0x24u) = eax;
					MEM32(g_esp + 0x10u) = edx;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					break;
				}
				eax_2 = (uint16_t)MEM32(esi + 0x34u);
				if ((eax_2 & 0x40u) != 0u && ((eax_2 >> 8) & 4u) != 0u)
				{
					ecx = MEM32(edi + 4u);
					esi = stack_84;
					edx = MEM32(g_esp + 0x10u) + 0x24u;
					eax = MEM32(g_esp + 0x24u) + 1u;
					MEM32(g_esp + 0x24u) = eax;
					MEM32(g_esp + 0x10u) = edx;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					break;
				}
				base_color = g_esp;
				color = g_esp + 0x14u;
				material = esi;
				MeshApplyColorScaleOffset(material, color, base_color);
				eax = MEM32(edi + 0x7Cu);
				edx = ebx * 3u;
				edi = MEM32(eax + edx * 8u + 0xCu);
				eax = MEM32(eax + edx * 8u);
				edx = MEM32(g_esp + 0x30u);
				MEM32(g_esp + 0x20u) = MEM32(esi + 0x30u);
				ebp = edx + eax * 3u * 8u;
				ebx = (eax << 5) + MEM32(g_esp + 0x28u);
				if ((MEM8(esi + 0x34u) & 0x40u) == 0u)
				{
					if ((int32_t)edi > 0)
					{
						stack_88 = edi;
						do
						{
							esi = ebx;
							edi = g_esp + 0x40u;
							x86_rep_movs32(edi, esi, 8u);
							esi += 0x20u;
							edx = MEM32(g_esp + 0x44u);
							eax = MEM32(g_esp + 0x48u);
							MEM32(g_esp + 0x64u) = MEM32(g_esp + 0x40u);
							lights_end = MEM32(g_esp + 0x2Cu);
							MEM32(g_esp + 0x68u) = edx;
							lights = saved_light_list;
							MEM32(g_esp + 0x6Cu) = eax;
							alpha = MEM32(g_esp + 0x20u);
							scale = g_esp;
							ambient = g_esp + 0x14u;
							normal = g_esp + 0x4Cu;
							position = g_esp + 0x40u;
							edi += 0x20u;
							LightListComputeColor(esi, edi, position, normal, ambient, scale, alpha, lights, lights_end, &eax, &ebx, &ebp);
							edx = MEM32(g_esp + 0x58u);
							MEM32(g_esp + 0x70u) = eax;
							MEM32(g_esp + 0x78u) = MEM32(g_esp + 0x5Cu);
							edi = ebp;
							ebx += 0x20u;
							t1 = stack_88;
							MEM32(g_esp + 0x74u) = edx;
							ebp += 0x18u;
							x86_rep_movs32(edi, g_esp + 0x64u, 6u);
							stack_88 = t1 - 1u;
						} while (t1 != 1u);
					}
				}
				else
				{
					vector = esi;
					out = g_esp;
					Vector3Copy(out, vector);
					stack_88 = float_to_bits((float)x87_round(FLOAT_AT(g_esp + 0x20u) * 255.0));
					MEM32(g_esp + 0x38u) = x87_fist(x87_float(stack_88), 0x20u);
					stack_88 = float_to_bits((float)x87_round(FLOAT_AT(g_esp) * 255.0));
					MEM32(g_esp + 0x3Cu) = x87_fist(x87_float(stack_88), 0x20u);
					stack_88 = float_to_bits((float)x87_round(FLOAT_AT(g_esp + 4u) * 255.0));
					MEM32(g_esp + 0x34u) = x87_fist(x87_float(stack_88), 0x20u);
					stack_88 = float_to_bits((float)x87_round(FLOAT_AT(g_esp + 8u) * 255.0));
					MEM32(g_esp + 0x60u) = x87_fist(x87_float(stack_88), 0x20u);
					eax = (((((MEM32(g_esp + 0x38u) << 8) + MEM32(g_esp + 0x3Cu)) << 8) + MEM32(g_esp + 0x34u)) << 8) + MEM32(g_esp + 0x60u);
					if ((int32_t)edi > 0)
					{
						edx = edi;
						do
						{
							x86_rep_movs32(g_esp + 0x64u, ebp, 6u);
							edi = ebp;
							t2 = edx;
							edx = t2 - 1u;
							MEM32(g_esp + 0x70u) = eax;
							ebp += 0x18u;
							x86_rep_movs32(edi, g_esp + 0x64u, 6u);
						} while (t2 != 1u);
					}
				}
				edi = stack;
				ecx = MEM32(edi + 4u);
				esi = stack_84;
				edx = MEM32(g_esp + 0x10u) + 0x24u;
				eax = MEM32(g_esp + 0x24u) + 1u;
				MEM32(g_esp + 0x24u) = eax;
				MEM32(g_esp + 0x10u) = edx;
				if ((int32_t)eax < (int32_t)ecx)
					continue;
				break;
			}
		}
		ecx = MEM32(edi + 8u);
		eax = MEM32(g_esp + 0xCu) + 1u;
		MEM32(g_esp + 0xCu) = eax;
	} while ((int32_t)eax < (int32_t)ecx);
	*p_ebp = saved_ebp;
	*p_ebx = saved_ebx;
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
	uint32_t eax = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, ptr = 0, sub_objects = 0, vc_mesh = 0, vc_mesh_2 = 0, vc_mesh_3 = 0;

	vc_mesh = object;
	vc_mesh_2 = vc_mesh;
	edx = vcMeshFreeResources(edx, vc_mesh_2);
	sub_objects = vcMesh_sub_objects(vc_mesh);
	g_edx = edx;
	x86_call(crt_free, 0x0013FDB9u, 1, sub_objects);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = vcMesh_data_records(vc_mesh);
	ptr = edx_2;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013FDC2u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	vc_mesh_3 = vc_mesh;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013FDC8u, 1, vc_mesh_3);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The vcMesh size in bytes: 0xB8, 0x80 for each sub-object (+0x10), 0x94 for each data record (+0x14)
   and the size of the mesh data (MeshGetDataSize). */
uint32_t vcMesh_GetSize(uint32_t object)
{
	uint32_t data_count = 0, eax = 0, esi = 0, sub_object_count = 0, vc_mesh = 0, vc_mesh_2 = 0;

	vc_mesh = object;
	sub_object_count = vcMesh_sub_object_count(vc_mesh);
	esi = 0xB8u;
	if (sub_object_count != 0u)
		esi += sub_object_count << 7;
	data_count = vcMesh_data_count(vc_mesh);
	if (data_count != 0u)
		esi += data_count * 0x94u;
	vc_mesh_2 = vc_mesh;
	eax = MeshGetDataSize(vc_mesh_2);
	eax += esi;
	return eax;
}

/* Reads arg2 records of 0x80 bytes from file arg0 into arg1, using vcFileReadBytes for the first 0x20
   bytes and vcFileReadU32 for two fields, then calls FileReadBox and FileReadU32Block on each record. */
uint32_t MeshReadSubObjectList(uint32_t edx, uint32_t file, uint32_t records, uint32_t count)
{
	uint32_t box = 0, buffer = 0, bytes = 0, ebx = 0, esi = 0, file_2 = 0, ignored = 0, to = 0;
	uint32_t t1 = 0;

	ebx = count;
	if ((int32_t)ebx <= 0)
		return edx;
	file_2 = file;
	esi = records + 0x24u;
	do
	{
		bytes = 0x20u;
		to = esi - 0x24u;
		file = file_2;
		x86_call(vcFileReadBytes_entry, 0x0013FE42u, 3, file, to, bytes);
		to = esi - 4u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0013FE4Cu, 2, file, to);
		ignored = g_edx;
		to = esi;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0013FE53u, 2, file, to);
		ignored = g_edx;
		box = esi + 4u;
		file = file_2;
		FileReadBox(file, box);
		buffer = esi + 0x1Cu;
		file = file_2;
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
	uint32_t box = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, edx = 0, file_2 = 0, file_3 = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, meshes = 0, records = 0, size = 0, to = 0, vc_mesh = 0, vc_mesh_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	if (version < 0x12u)
	{
		eax = 0u;
		return eax;
	}
	file_2 = file;
	vc_mesh = object;
	vc_mesh_2 = vc_mesh;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FE9Du, 2, file_3, vc_mesh_2);
	ignored = g_edx;
	to = vc_mesh + 4u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FEA7u, 2, file_3, to);
	ignored = g_edx;
	to = vc_mesh + 8u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FEB1u, 2, file_3, to);
	ignored = g_edx;
	to = vc_mesh + 0xCu;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FEBBu, 2, file_3, to);
	ignored = g_edx;
	ebx = vc_mesh + 0x10u;
	to = ebx;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FEC5u, 2, file_3, to);
	ignored = g_edx;
	ebp = vc_mesh + 0x14u;
	to = ebp;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x0013FECFu, 2, file_3, to);
	ignored = g_edx;
	count_2 = 4u;
	to = vc_mesh + 0x18u;
	file_3 = file_2;
	x86_call(vcFileReadU32s_entry, 0x0013FEDBu, 3, file_3, to, count_2);
	ignored_2 = g_eax;
	ignored = g_edx;
	box = vc_mesh + 0x28u;
	file_3 = file_2;
	FileReadBox(file_3, box);
	box = vc_mesh + 0x40u;
	file_3 = file_2;
	edx = FileReadBox(file_3, box);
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
		file_3 = file_2;
		vcMesh_sub_objects(vc_mesh) = eax;
		edx = MeshReadSubObjectList(edx, file_3, records, count_2);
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
		file_3 = file_2;
		vcMesh_data_records(vc_mesh) = eax;
		MeshReadData(file_3, meshes, count_2);
	}
	handle_2 = saved_handle;
	file_3 = file_2;
	x86_call(vcObjectLoadChunk_entry, 0x0013FF44u, 2, file_3, handle_2);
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
	uint32_t capacity = 0, desc = 0, eax = 0;

	edx = (edx & ~0xFFu) | MEM8(VcMeshText_VA + 0x6u);
	g_esp = g_esp - 0x5Cu;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(VcMeshText_VA);
	ecx = MEM16(VcMeshText_VA + 0x4u);
	MEM32(g_esp + 0x30u) = 1u;
	MEM32(g_esp + 0x3Cu) = 0x13FDD0u;
	MEM32(g_esp + 0x54u) = 0x13FDE0u;
	MEM32(g_esp + 0x34u) = 0x13FF60u;
	MEM32(g_esp + 0x4Cu) = 0x147480u;
	MEM32(g_esp + 0x38u) = 0x13FDA0u;
	MEM32(g_esp + 0x40u) = 0x13FE80u;
	MEM32(g_esp) = 6u;
	MEM32(g_esp + 4u) = eax;
	MEM16(g_esp + 8u) = ecx;
	MEM8(g_esp + 0xAu) = edx;
	MEM32(g_esp + 0x24u) = 0x68736Du;
	MEM32(g_esp + 0x28u) = 0x12u;
	eax = vcMesh_GetChunkVersion();
	MEM32(g_esp + 0x2Cu) = eax;
	capacity = 0x200u;
	desc = g_esp;
	MEM32(g_esp + 0x48u) = 0x145B90u;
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
	uint32_t bone_matrices = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, vc_mesh = 0, vc_multi_sub_object = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, saved_esi = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, saved_bone_matrices = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	uint32_t t9 = 0, t26 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0;

	g_esp = g_esp - 0x30u;
	stack_200000 = multi_sub;
	stack_1FFFFC = group_index;
	stack_1FFFF8 = level;
	vc_multi_sub_object = stack_200000;
	bone_matrices = vcMultiSubObject_bone_matrices(vc_multi_sub_object);
	vc_mesh = mesh;
	esi = stack_1FFFFC * 0x138u + vcMultiSubObject_groups(vc_multi_sub_object) + 0x130u;
	edx = MEM32(vc_mesh + 0x4u);
	eax = edx * stack_1FFFF8;
	saved_bone_matrices = bone_matrices;
	ecx = (eax << 4) + MEM32(vc_mesh + 0xA0u);
	saved_esi = esi;
	stack_1FFFF8 = ecx;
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
			stack_4C = g_esp;
			stack_40 = g_esp + 0xCu;
			stack_50 = eax;
			do
			{
				stack_200000 = (MEM32(edi + 0x18u) << 6) + saved_bone_matrices;
				eax = stack_4C;
				ebx = stack_200000;
				ecx = stack_1FFFFC;
				t1 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
				t2 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
				f1 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
				t3 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
				t4 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
				MEMF(eax) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t4;
				stack_1FFFFC = edi + 0xCu;
				eax = stack_40;
				ebx = stack_200000;
				ecx = stack_1FFFFC;
				t5 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
				t6 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
				f1 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u))));
				t7 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
				t8 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u))));
				MEMF(eax) = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t8;
				ecx = 0u;
				if ((int32_t)MEM32(edi + 0x1Cu) > 0)
				{
					do
					{
						eax = (MEM32(ebp) * 3u) << 2;
						MEMF(eax + edx) = (float)FLOAT_AT(g_esp);
						ecx++;
						ebp += 4u;
						MEMF(eax + edx + 4u) = (float)FLOAT_AT(g_esp + 4u);
						MEMF(eax + edx + 8u) = (float)FLOAT_AT(g_esp + 8u);
						MEMF(eax + esi) = (float)FLOAT_AT(g_esp + 0xCu);
						MEMF(eax + esi + 4u) = (float)FLOAT_AT(g_esp + 0x10u);
						MEMF(eax + esi + 8u) = (float)FLOAT_AT(g_esp + 0x14u);
					} while ((int32_t)ecx < (int32_t)MEM32(edi + 0x1Cu));
				}
				edi += 0x20u;
				t9 = stack_50;
				stack_1FFFFC = edi;
				stack_50 = t9 - 1u;
			} while (t9 != 1u);
			vc_mesh = mesh;
			ecx = stack_1FFFF8;
		}
		eax = MEM32(ecx + 8u);
		edi = (MEM32(ecx + 0xCu) << 6) + MEM32(vc_mesh + 0xA8u);
		stack_50 = edi;
		if ((int32_t)eax > 0)
		{
			stack_40 = g_esp;
			stack_3C = g_esp + 0xCu;
			stack_38 = g_esp + 0x18u;
			stack = g_esp + 0x24u;
			stack_4C = eax;
			do
			{
				stack_1FFFFC = float_to_bits((float)x87_round(1.0 - FLOAT_AT(edi + 0x3Cu)));
				stack_200000 = (MEM32(edi + 0x30u) << 6) + saved_bone_matrices;
				eax = stack_40;
				ebx = stack_200000;
				ecx = stack_50;
				t10 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
				t11 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
				f1 = x87_round(t11 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
				t12 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
				t13 = x87_round(t12 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
				MEMF(eax) = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t13;
				stack_50 = edi + 0x18u;
				eax = stack_3C;
				ebx = stack_200000;
				ecx = stack_50;
				t14 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
				t15 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
				f1 = x87_round(t15 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u))));
				t16 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
				t17 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u))));
				MEMF(eax) = (float)x87_round(t14 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t17;
				stack_200000 = (MEM32(edi + 0x34u) << 6) + saved_bone_matrices;
				stack_50 = edi + 0xCu;
				eax = stack_38;
				ebx = stack_200000;
				ecx = stack_50;
				t18 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
				t19 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
				f1 = x87_round(t19 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
				t20 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
				t21 = x87_round(t20 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
				MEMF(eax) = (float)x87_round(t18 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t21;
				stack_50 = edi + 0x24u;
				eax = stack;
				ebx = stack_200000;
				ecx = stack_50;
				t22 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x20u));
				t23 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x24u));
				f1 = x87_round(t23 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 4u))));
				t24 = x87_round(FLOAT_AT(ecx + 8u) * FLOAT_AT(ebx + 0x28u));
				t25 = x87_round(t24 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx + 8u))));
				MEMF(eax) = (float)x87_round(t22 + x87_round(x87_round(FLOAT_AT(ecx + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(FLOAT_AT(ecx) * FLOAT_AT(ebx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t25;
				ecx = 0u;
				MEMF(g_esp) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x18u) * x87_float(stack_1FFFFC)) + x87_round(FLOAT_AT(g_esp) * FLOAT_AT(edi + 0x3Cu)));
				MEMF(g_esp + 4u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(g_esp + 0x1Cu) * x87_float(stack_1FFFFC)));
				MEMF(g_esp + 8u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 8u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(g_esp + 0x20u) * x87_float(stack_1FFFFC)));
				MEMF(g_esp + 0xCu) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x24u) * x87_float(stack_1FFFFC)) + x87_round(FLOAT_AT(g_esp + 0xCu) * FLOAT_AT(edi + 0x3Cu)));
				MEMF(g_esp + 0x10u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x10u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(g_esp + 0x28u) * x87_float(stack_1FFFFC)));
				MEMF(g_esp + 0x14u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x14u) * FLOAT_AT(edi + 0x3Cu)) + x87_round(FLOAT_AT(g_esp + 0x2Cu) * x87_float(stack_1FFFFC)));
				if ((int32_t)MEM32(edi + 0x38u) > 0)
				{
					do
					{
						eax = (MEM32(ebp) * 3u) << 2;
						MEMF(eax + edx) = (float)FLOAT_AT(g_esp);
						ecx++;
						ebp += 4u;
						MEMF(eax + edx + 4u) = (float)FLOAT_AT(g_esp + 4u);
						MEMF(eax + edx + 8u) = (float)FLOAT_AT(g_esp + 8u);
						MEMF(eax + esi) = (float)FLOAT_AT(g_esp + 0xCu);
						MEMF(eax + esi + 4u) = (float)FLOAT_AT(g_esp + 0x10u);
						MEMF(eax + esi + 8u) = (float)FLOAT_AT(g_esp + 0x14u);
					} while ((int32_t)ecx < (int32_t)MEM32(edi + 0x38u));
				}
				edi += 0x40u;
				t26 = stack_4C;
				stack_50 = edi;
				stack_4C = t26 - 1u;
			} while (t26 != 1u);
			vc_mesh = mesh;
			ecx = stack_1FFFF8;
		}
		eax = stack_48 + 1u;
		ecx += 0x10u;
		stack_48 = eax;
		stack_1FFFF8 = ecx;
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
uint32_t MeshDrawIndexed(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t camera, uint32_t item)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, camera_2 = 0, count = 0, count_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, normals = 0, positions = 0, result = 0, right = 0, slot = 0, uvs = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = camera;
	MEM32(g_esp + 8u) = item;
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 0xACu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0xBCu);
	eax = MEM32(esi_2 + 0x40u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			ebp_2 = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			ebp_2 = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		ebp_2 = eax;
	}
	ecx = MEM32(esi_2 + 0x44u);
	MEM32(g_esp + 8u) = ebp_2;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xACu;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		vcObjectCacheHandle = ecx;
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
		vcObjectCacheData = ecx;
		MEM32(g_esp + 0x14u) = ecx;
		eax = ecx;
	}
	else
		MEM32(g_esp + 0x14u) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xACu;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if ((MEM8(eax + 0x38u) & 1u) == 0u)
	{
		edx = MEM32(g_esp + 0xB8u);
		eax = MEM32(esi_2 + 0x48u) * 9u;
		MEM32(g_esp + 0x2Cu) = MEM32(esi_2 + 0x44u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + eax * 4u + 0x47Cu;
		material = MEM32(g_esp);
		camera_2 = MEM32(g_esp + 4u);
		RenderMaterialBind(material, camera_2, &ignored, &ignored_2, &ebx, &ebp_2, &esi_2, &edi);
		MEM32(g_esp + 0x3Cu) = MEM32(ebp_2);
		MEM32(g_esp + 0x40u) = MEM32(ebp_2 + 0xCu);
		MEM32(g_esp + 0x44u) = MEM32(ebp_2 + 0x18u);
		MEM32(g_esp + 0x48u) = 0u;
		MEM32(g_esp + 0x4Cu) = MEM32(ebp_2 + 4u);
		MEM32(g_esp + 0x50u) = MEM32(ebp_2 + 0x10u);
		MEM32(g_esp + 0x54u) = MEM32(ebp_2 + 0x1Cu);
		MEM32(g_esp + 0x58u) = 0u;
		MEM32(g_esp + 0x5Cu) = MEM32(ebp_2 + 8u);
		MEM32(g_esp + 0x60u) = MEM32(ebp_2 + 0x14u);
		MEM32(g_esp + 0x64u) = MEM32(ebp_2 + 0x20u);
		MEM32(g_esp + 0x68u) = 0u;
		MEM32(g_esp + 0x6Cu) = MEM32(ebp_2 + 0x24u);
		MEM32(g_esp + 0x70u) = MEM32(ebp_2 + 0x28u);
		MEM32(g_esp + 0x74u) = MEM32(ebp_2 + 0x2Cu);
		MEM32(g_esp + 0x78u) = 0x3F800000u;
		ecx = MEM32(ebp_2 + 0xC8u);
		eax = MEM32(ebp_2 + 0xCCu);
		g_esp = g_esp + 8u;
		MEM32(g_esp + 0x28u) = eax;
		MEM32(g_esp + 0x20u) = 0u;
		if ((int32_t)ecx <= 0)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xACu;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx;
		ebx_2 = eax + 0x134u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi;
		MEM32(g_esp + 0x20u) = ebx_2;
		do
		{
			eax = MEM32(eax);
			if (eax != 0u && (MEM8(ebx_2 - 0x128u) & 4u) == 0u)
			{
				vcObjectCacheResolve(&eax, &ignored_3);
				edi_2 = eax;
				esi_2 = 0u;
				ecx = 0u;
				if ((int32_t)MEM32(edi_2 + 8u) > 0)
				{
					edx = edi_2 + 0x18u;
					do
					{
						if (FLOAT_AT(edx) < 0.0f || FLOAT_AT(edx) > FLOAT_AT(MEM32(g_esp + 0xC4u) + 0x50u))
							break;
						esi_2 += MEM32(edi_2 + 4u);
						ecx++;
						edx += 4u;
					} while ((int32_t)ecx < (int32_t)MEM32(edi_2 + 8u));
				}
				if ((int32_t)esi_2 < (int32_t)MEM32(edi_2 + 0xCu))
				{
					edx = MEM32(g_esp + 0x1Cu);
					eax = MEM8(edi_2 + 0x68u) >> 2;
					MEM32(g_esp + 0x38u) = MEM32(ebx_2 - 0x130u);
					eax &= 1u;
					if ((MEM8(edx + 0x34u) & 0x40u) != 0u || eax != 0u)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 0u;
					}
					else
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = 3u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 + 0xE4u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 + 0xD8u;
					}
					lights = MEM32(g_esp);
					more_lights = MEM32(g_esp + 4u);
					count_2 = MEM32(g_esp + 8u);
					LightEnableFromObjectLists(lights, more_lights, count_2);
					eax = MEM32(ebx_2 - 0x12Cu);
					g_esp = g_esp + 0xCu;
					MEM32(g_esp + 0x2Cu) = 0u;
					if ((int32_t)eax > 0)
					{
						eax = (esi_2 * 3u) << 3;
						MEM32(g_esp + 0x24u) = eax;
						MEM32(g_esp + 0x18u) = ebx_2 - 0x124u;
						do
						{
							if (MEM32(g_esp + 0x34u) == MEM32(MEM32(g_esp + 0x18u)))
							{
								esi_2 = MEM32(edi_2 + 0x7Cu) + eax;
								if ((MEM8(edi_2) & 1u) == 0u)
								{
									g_esp = g_esp - 4u;
									MEM32(g_esp) = MEM32(edi_2 + 0x60u);
									slot = MEM32(g_esp);
									VertexBufferSetStream(slot);
									g_esp = g_esp + 4u;
								}
								else
								{
									edx = MEM32(esi_2);
									ebp_2 = MEM32(edi_2 + 0xB0u);
									eax = (edx * 3u) << 2;
									ecx = MEM32(ebx_2 - 4u) + eax;
									MEM32(g_esp + 0x14u) = 0u;
									if (ebp_2 != 0u)
										MEM32(g_esp + 0x14u) = ebp_2 + edx * 8u;
									ebp_2 = MEM32(edi_2 + 0xB4u);
									if (ebp_2 == 0u)
									{
										edx = MEM32(g_esp + 0x14u);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										edx = MEM32(ebx_2) + eax;
										eax = MEM32(esi_2 + 0xCu);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ecx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = eax;
										count = MEM32(g_esp);
										positions = MEM32(g_esp + 4u);
										normals = MEM32(g_esp + 8u);
										uvs = MEM32(g_esp + 0xCu);
										VertexBufferFillPositionNormalUv(count, positions, normals, uvs, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
										ebp_2 = MEM32(g_esp + 0x20u);
										g_esp = g_esp + 0x10u;
									}
									else
									{
										eax = ebp_2 + edx * 4u;
										edx = MEM32(g_esp + 0x14u);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = eax;
										eax = MEM32(esi_2 + 0xCu);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ecx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = eax;
										arg0 = MEM32(g_esp);
										arg1 = MEM32(g_esp + 4u);
										arg2 = MEM32(g_esp + 8u);
										arg3 = MEM32(g_esp + 0xCu);
										VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
										ebp_2 = MEM32(g_esp + 0x20u);
										g_esp = g_esp + 0x10u;
									}
								}
								if ((MEM8(edi_2) & 1u) == 0u)
								{
									ecx = MEM32(g_esp + 0x38u);
									eax = g_esp + 0x3Cu;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = (ecx << 6) + MEM32(ebp_2 + 0xD0u);
									edx = g_esp + 0x84u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									result = MEM32(g_esp);
									left = MEM32(g_esp + 4u);
									right = MEM32(g_esp + 8u);
									MatrixMultiply4x4(result, left, right);
									eax = g_esp + 0x88u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									matrix = MEM32(g_esp);
									TransformSetOrDefault(matrix);
									g_esp = g_esp + 0x10u;
								}
								else
								{
									edx = g_esp + 0x3Cu;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									matrix = MEM32(g_esp);
									TransformSetOrDefault(matrix);
									g_esp = g_esp + 4u;
								}
								if ((MEM8(edi_2) & 1u) == 0u)
								{
									g_esp = g_esp - 4u;
									MEM32(g_esp) = MEM32(edi_2 + 0x60u);
									slot = MEM32(g_esp);
									VertexBufferSetStream(slot);
									g_esp = g_esp + 4u;
									eax = MEM32(edi_2 + 0x64u) + MEM32(esi_2);
								}
								else
								{
									edx = MEM32(esi_2);
									ecx = MEM32(ebx_2 - 4u);
									ebx_2 = MEM32(edi_2 + 0xB0u);
									eax = (edx * 3u) << 2;
									ebp_2 = 0u;
									ecx += eax;
									if (ebx_2 != 0u)
										ebp_2 = ebx_2 + edx * 8u;
									ebx_2 = MEM32(edi_2 + 0xB4u);
									if (ebx_2 == 0u)
									{
										ebx_2 = MEM32(g_esp + 0x20u);
										edx = MEM32(ebx_2) + eax;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ebp_2;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										edx = MEM32(esi_2 + 0xCu);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ecx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										count = MEM32(g_esp);
										positions = MEM32(g_esp + 4u);
										normals = MEM32(g_esp + 8u);
										uvs = MEM32(g_esp + 0xCu);
										VertexBufferFillPositionNormalUv(count, positions, normals, uvs, &eax, &ebx_2, &ebp_2, &esi_2, &edi_2);
										ebp_2 = MEM32(g_esp + 0x20u);
										g_esp = g_esp + 0x10u;
									}
									else
									{
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ebx_2 + edx * 4u;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ebp_2;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ecx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = MEM32(esi_2 + 0xCu);
										arg0 = MEM32(g_esp);
										arg1 = MEM32(g_esp + 4u);
										arg2 = MEM32(g_esp + 8u);
										arg3 = MEM32(g_esp + 0xCu);
										VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3, &eax, &ebx_2, &ebp_2, &esi_2, &edi_2);
										ebp_2 = MEM32(g_esp + 0x20u);
										ebx_2 = MEM32(g_esp + 0x30u);
										g_esp = g_esp + 0x10u;
									}
								}
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = 0u;
								x86_call(D3DDevice_SetIndices, 0x00141E86u, 0);
								edx = MEM32(esi_2 + 0x10u);
								g_esp = g_esp + 8u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MEM32(esi_2 + 0x14u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edx;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = 5u;
								x86_call(D3DDevice_DrawIndexedVertices, 0x00141E95u, 0);
								g_esp = g_esp + 0xCu;
								eax = MEM32(g_esp + 0x24u);
							}
							edx = MEM32(ebx_2 - 0x12Cu);
							ecx = MEM32(g_esp + 0x2Cu) + 1u;
							eax += 0x18u;
							esi_2 = MEM32(g_esp + 0x18u) + 0x24u;
							MEM32(g_esp + 0x2Cu) = ecx;
							MEM32(g_esp + 0x24u) = eax;
							MEM32(g_esp + 0x18u) = esi_2;
						} while ((int32_t)ecx < (int32_t)edx);
					}
				}
			}
			edx = MEM32(ebp_2 + 0xC8u);
			ecx = MEM32(g_esp + 0x28u) + 1u;
			eax = MEM32(g_esp + 0x30u) + 0x138u;
			ebx_2 += 0x138u;
			MEM32(g_esp + 0x28u) = ecx;
			MEM32(g_esp + 0x30u) = eax;
			MEM32(g_esp + 0x20u) = ebx_2;
		} while ((int32_t)ecx < (int32_t)edx);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xACu;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(g_esp + 0xB8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	camera = MEM32(g_esp);
	item = MEM32(g_esp + 4u);
	eax = RenderCachedObjectGeometry(ebx, ebp_2, esi_2, edi, camera, item);
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xACu;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Looks up the object and its linked object list, then calls LightEnableFromObjectLists,
   TextureStageBind, D3DDevice_SetIndices and TransformSetOrDefault, locks the vertex buffer with
   VertexBufferLockSpace, writes cubic-Bezier-interpolated vertices tinted with the object's color at
   0xC0..0xC8, and finishes with VertexBufferSetStream and D3DDevice_DrawVertices. */
uint32_t MeshDrawBezierSurface(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t camera, uint32_t item)
{
	uint32_t count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, lights = 0, matrix = 0, more_lights = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vertex_count = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t8 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t9 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = camera;
	MEM32(g_esp + 8u) = item;
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x34u);
	eax = MEM32(edi_2 + 0x40u);
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi_2 = eax;
		}
	}
	else
		esi_2 = vcObjectCacheData;
	eax = vcSplineObjectGetSubdivisions();
	ecx = vcObjectCacheHandle;
	ebp_2 = eax;
	eax = MEM32(esi_2 + 0xBCu);
	MEM32(g_esp + 0x24u) = ebp_2;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx_2 = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx_2 = eax;
		}
	}
	else
		ebx_2 = vcObjectCacheData;
	t1 = MEM32(ebx_2);
	MEM32(g_esp + 0x1Cu) = ebx_2;
	if ((int32_t)t1 > 0)
	{
		eax = MEM32(ebx_2 + 4u);
		if ((int32_t)eax > 0)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			lights = MEM32(g_esp);
			more_lights = MEM32(g_esp + 4u);
			count = MEM32(g_esp + 8u);
			LightEnableFromObjectLists(lights, more_lights, count);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			texture = MEM32(g_esp);
			stage = MEM32(g_esp + 4u);
			TextureStageBind(0u, texture, stage);
			g_esp = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			x86_call(D3DDevice_SetIndices, 0x00142FF5u, 0);
			g_esp = g_esp + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			matrix = MEM32(g_esp);
			TransformSetOrDefault(matrix);
			g_esp = g_esp + 4u;
			MEM32(g_esp + 0x34u) = 0x437F0000u;
			MEM32(g_esp + 0x28u) = x87_fist(FLOAT_AT(g_esp + 0x34u), 0x20u);
			MEMF(g_esp + 0x34u) = (float)x87_round(FLOAT_AT(esi_2 + 0xC0u) * 255.0);
			MEM32(g_esp + 0x20u) = x87_fist(FLOAT_AT(g_esp + 0x34u), 0x20u);
			MEMF(g_esp + 0x34u) = (float)x87_round(FLOAT_AT(esi_2 + 0xC4u) * 255.0);
			MEM32(g_esp + 0x18u) = x87_fist(FLOAT_AT(g_esp + 0x34u), 0x20u);
			MEMF(g_esp + 0x34u) = (float)x87_round(FLOAT_AT(esi_2 + 0xC8u) * 255.0);
			MEM32(g_esp + 0x14u) = x87_fist(FLOAT_AT(g_esp + 0x34u), 0x20u);
			edi_2 = (((((MEM32(g_esp + 0x28u) << 8) + MEM32(g_esp + 0x20u)) << 8) + MEM32(g_esp + 0x18u)) << 8) + MEM32(g_esp + 0x14u);
			ecx = MEM32(ebx_2 + 4u);
			esi_2 = 1u;
			MEM32(g_esp + 0x28u) = 1u;
			if ((int32_t)ecx > 0)
			{
				eax = MEM32(ebx_2 + 0x28u) + 0x24u;
				do
				{
					if ((MEM8(eax) & 1u) != 0u)
						esi_2 += ebp_2;
					eax += 0x2Cu;
					t2 = ecx;
					ecx = t2 - 1u;
					esi_2++;
				} while (t2 != 1u);
				MEM32(g_esp + 0x28u) = esi_2;
			}
			eax = g_esp + 0x10u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 2u;
			slot = MEM32(g_esp);
			vertex_count = MEM32(g_esp + 4u);
			start_out = MEM32(g_esp + 8u);
			eax = VertexBufferLockSpace(slot, vertex_count, start_out);
			MEM32(eax) = MEM32(MEM32(ebx_2 + 0x28u));
			MEM32(eax + 4u) = MEM32(MEM32(ebx_2 + 0x28u) + 4u);
			edx = MEM32(MEM32(ebx_2 + 0x28u) + 8u);
			MEM32(g_esp + 0x40u) = ebp_2 + 1u;
			f0 = (double)(int32_t)MEM32(g_esp + 0x40u);
			MEM32(eax + 8u) = edx;
			MEM32(eax + 0xCu) = edi_2;
			ecx = MEM32(ebx_2 + 4u);
			edx = 0u;
			eax += 0x18u;
			g_esp = g_esp + 0xCu;
			MEM32(g_esp + 0x20u) = 0u;
			MEMF(g_esp + 0x14u) = (float)x87_round(1.0 / f0);
			if ((int32_t)ecx > 0)
			{
				do
				{
					esi_2 = MEM32(ebx_2 + 0x28u);
					if (MEM32(ebx_2 + 8u) == 0u)
						ecx = esi_2 + edx + 0x2Cu;
					else
					{
						t3 = ecx - 1u;
						ecx = esi_2;
						if (MEM32(g_esp + 0x20u) != t3)
							ecx = esi_2 + edx + 0x2Cu;
					}
					if ((MEM8(esi_2 + edx + 0x24u) & 1u) != 0u)
					{
						f0 = FLOAT_AT(g_esp + 0x14u);
						MEM32(g_esp + 0x18u) = 0u;
						if ((int32_t)ebp_2 >= 4)
						{
							ebx_2 = 3u;
							do
							{
								f1 = x87_round(1.0 - f0);
								f2 = x87_round(x87_round(f1 * f1) * f1);
								f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
								f4 = x87_round(f0 * f0);
								MEMF(g_esp + 0x34u) = (float)x87_round(x87_round(3.0 * f4) * f1);
								f4 = x87_round(f4 * f0);
								eax += 0x18u;
								MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi_2 + edx))) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x18u)));
								MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi_2 + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x1Cu)));
								t4 = x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x14u)));
								f2 = x87_round(t4 + x87_round(f2 * FLOAT_AT(esi_2 + edx + 8u)));
								f3 = x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x20u));
								MEM32(eax - 0xCu) = edi_2;
								MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
								f0 = x87_round(f0 + FLOAT_AT(g_esp + 0x14u));
								f1 = x87_round(1.0 - f0);
								f2 = x87_round(x87_round(f1 * f1) * f1);
								f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
								f4 = x87_round(f0 * f0);
								MEMF(g_esp + 0x34u) = (float)x87_round(x87_round(3.0 * f4) * f1);
								f4 = x87_round(f4 * f0);
								eax += 0x18u;
								MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi_2 + edx))) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x18u)));
								MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi_2 + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x1Cu)));
								t5 = x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x14u)));
								f2 = x87_round(t5 + x87_round(f2 * FLOAT_AT(esi_2 + edx + 8u)));
								f3 = x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x20u));
								MEM32(eax - 0xCu) = edi_2;
								MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
								f0 = x87_round(f0 + FLOAT_AT(g_esp + 0x14u));
								f1 = x87_round(1.0 - f0);
								f2 = x87_round(x87_round(f1 * f1) * f1);
								f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
								f4 = x87_round(f0 * f0);
								MEMF(g_esp + 0x34u) = (float)x87_round(x87_round(3.0 * f4) * f1);
								f4 = x87_round(f4 * f0);
								MEMF(eax) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi_2 + edx))) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x18u)));
								MEMF(eax + 4u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi_2 + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x1Cu)));
								t6 = x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x14u)));
								f2 = x87_round(x87_round(t6 + x87_round(f2 * FLOAT_AT(esi_2 + edx + 8u))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x20u)));
								MEM32(eax + 0xCu) = edi_2;
								ebp_2 = MEM32(g_esp + 0x18u);
								eax += 0x18u;
								MEMF(eax - 0x10u) = (float)f2;
								MEM32(g_esp + 0x18u) = ebp_2 + 4u;
								ebp_2 = MEM32(g_esp + 0x24u);
								f0 = x87_round(f0 + FLOAT_AT(g_esp + 0x14u));
								eax += 0x18u;
								f1 = x87_round(1.0 - f0);
								f2 = x87_round(x87_round(f1 * f1) * f1);
								f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
								f4 = x87_round(f0 * f0);
								MEMF(g_esp + 0x34u) = (float)x87_round(x87_round(3.0 * f4) * f1);
								f4 = x87_round(f4 * f0);
								MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi_2 + edx))) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x18u)));
								MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi_2 + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x1Cu)));
								t7 = x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x14u)));
								f2 = x87_round(t7 + x87_round(f2 * FLOAT_AT(esi_2 + edx + 8u)));
								f3 = x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x20u));
								MEM32(eax - 0xCu) = edi_2;
								MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
								f0 = x87_round(f0 + FLOAT_AT(g_esp + 0x14u));
								ebx_2 += 4u;
							} while ((int32_t)ebx_2 < (int32_t)ebp_2);
						}
						if ((int32_t)MEM32(g_esp + 0x18u) < (int32_t)ebp_2)
						{
							ebx_2 = ebp_2 - MEM32(g_esp + 0x18u);
							do
							{
								t8 = ebx_2;
								ebx_2 = t8 - 1u;
								f1 = x87_round(1.0 - f0);
								f2 = x87_round(x87_round(f1 * f1) * f1);
								f3 = x87_round(x87_round(x87_round(f0 * 3.0) * f1) * f1);
								f4 = x87_round(f0 * f0);
								MEMF(g_esp + 0x34u) = (float)x87_round(x87_round(3.0 * f4) * f1);
								f4 = x87_round(f4 * f0);
								eax += 0x18u;
								MEMF(eax - 0x18u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx)) + x87_round(f2 * FLOAT_AT(esi_2 + edx))) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0xCu))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x18u)));
								MEMF(eax - 0x14u) = (float)x87_round(x87_round(x87_round(x87_round(f4 * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x10u))) + x87_round(f2 * FLOAT_AT(esi_2 + edx + 4u))) + x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x1Cu)));
								t9 = x87_round(x87_round(f4 * FLOAT_AT(ecx + 8u)) + x87_round(FLOAT_AT(g_esp + 0x34u) * FLOAT_AT(ecx + 0x14u)));
								f2 = x87_round(t9 + x87_round(f2 * FLOAT_AT(esi_2 + edx + 8u)));
								f3 = x87_round(f3 * FLOAT_AT(esi_2 + edx + 0x20u));
								MEM32(eax - 0xCu) = edi_2;
								MEMF(eax - 0x10u) = (float)x87_round(f2 + f3);
								f0 = x87_round(f0 + FLOAT_AT(g_esp + 0x14u));
							} while (t8 != 1u);
							ebp_2 = MEM32(g_esp + 0x24u);
						}
						ebx_2 = MEM32(g_esp + 0x1Cu);
					}
					MEM32(eax) = MEM32(ecx);
					MEM32(eax + 4u) = MEM32(ecx + 4u);
					esi_2 = MEM32(g_esp + 0x20u);
					MEM32(eax + 8u) = MEM32(ecx + 8u);
					MEM32(eax + 0xCu) = edi_2;
					ecx = MEM32(ebx_2 + 4u);
					esi_2++;
					edx += 0x2Cu;
					MEM32(g_esp + 0x20u) = esi_2;
					eax += 0x18u;
				} while ((int32_t)esi_2 < (int32_t)ecx);
				esi_2 = MEM32(g_esp + 0x28u);
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 2u;
			DoNothing();
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 2u;
			slot = MEM32(g_esp);
			VertexBufferSetStream(slot);
			edx = MEM32(g_esp + 0x18u);
			g_esp = g_esp + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
			eax = x86_call(D3DDevice_DrawVertices, 0x001434B7u, 0);
			g_esp = g_esp + 0xCu;
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Transforms vertex positions by the per-entry 3x4 matrices reached through arg0's tables at
   +0xA0/+0xA4/+0xAC, blending two transforms with the weight at +0x3C, and writes each 24-byte vertex
   (x, y, z and 0xFFFFFFFF) into the buffer at ebp_2, adding the count to the global vertex counter at
   0x23D39C. */
void MeshTransformSkinnedVertices(uint32_t ecx, uint32_t mesh, uint32_t bone_matrices, uint32_t vertices)
{
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, vc_mesh = 0, vertices_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_ecx = 0, stack_30 = 0, saved_bone_matrices = 0, stack_200000 = 0;
	uint32_t t5 = 0, t14 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = mesh;
	saved_bone_matrices = bone_matrices;
	vc_mesh = stack_200000;
	vertices_2 = vertices;
	edi = (ecx << 4) + MEM32(vc_mesh + 0xA0u);
	esi = MEM32(vc_mesh + 0xACu) + MEM32(MEM32(vc_mesh + 0x7Cu) + ecx * 3u * 8u) * 4u;
	ecx_2 = MEM32(edi);
	edx = (MEM32(edi + 4u) << 5) + MEM32(vc_mesh + 0xA4u);
	saved_ecx = ecx_2;
	stack_28 = edx;
	if ((int32_t)ecx_2 > 0)
	{
		stack = g_esp;
		stack_24 = ecx_2;
		do
		{
			stack_30 = (MEM32(edx + 0x18u) << 6) + bone_matrices;
			eax = stack;
			ebx = stack_30;
			ecx_2 = stack_28;
			t1 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u));
			t2 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u));
			f1 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
			t3 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u));
			t4 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
			MEMF(eax) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			ecx_2 = 0u;
			if ((int32_t)MEM32(edx + 0x1Cu) > 0)
			{
				do
				{
					eax = vertices_2 + MEM32(esi) * 3u * 8u;
					MEM32(eax) = MEM32(g_esp);
					MEM32(eax + 4u) = MEM32(g_esp + 4u);
					MEM32(eax + 8u) = MEM32(g_esp + 8u);
					MEM32(eax + 0xCu) = 0xFFFFFFFFu;
					ecx_2++;
					esi += 4u;
				} while ((int32_t)ecx_2 < (int32_t)MEM32(edx + 0x1Cu));
			}
			edx += 0x20u;
			t5 = stack_24;
			stack_28 = edx;
			stack_24 = t5 - 1u;
		} while (t5 != 1u);
		vc_mesh = stack_200000;
		ecx_2 = saved_ecx;
	}
	SkinnedVertexCount = SkinnedVertexCount + ecx_2;
	ecx_2 = MEM32(edi + 8u);
	edx = (MEM32(edi + 0xCu) << 6) + MEM32(vc_mesh + 0xA8u);
	saved_ecx = ecx_2;
	stack_24 = edx;
	if ((int32_t)ecx_2 <= 0)
	{
		SkinnedVertexCount = SkinnedVertexCount + ecx_2;
		g_esp = g_esp + 0x18u;
		return;
	}
	stack = g_esp;
	stack_1C = g_esp + 0xCu;
	stack_28 = ecx_2;
	do
	{
		edi = saved_bone_matrices;
		stack_200000 = float_to_bits((float)x87_round(1.0 - FLOAT_AT(edx + 0x3Cu)));
		stack_30 = (MEM32(edx + 0x30u) << 6) + edi;
		eax = stack;
		ebx = stack_30;
		ecx_2 = stack_24;
		t6 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u));
		t7 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u));
		f1 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t8 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u));
		t9 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t9;
		stack_30 = (MEM32(edx + 0x34u) << 6) + edi;
		stack_24 = edx + 0xCu;
		eax = stack_1C;
		ebx = stack_30;
		ecx_2 = stack_24;
		t10 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x20u));
		t11 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x24u));
		f1 = x87_round(t11 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x14u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 4u)) + FLOAT_AT(ebx + 0x34u))));
		t12 = x87_round(FLOAT_AT(ecx_2 + 8u) * FLOAT_AT(ebx + 0x28u));
		t13 = x87_round(t12 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x18u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx + 8u)) + FLOAT_AT(ebx + 0x38u))));
		MEMF(eax) = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(ecx_2 + 4u) * FLOAT_AT(ebx + 0x10u)) + x87_round(x87_round(FLOAT_AT(ecx_2) * FLOAT_AT(ebx)) + FLOAT_AT(ebx + 0x30u))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t13;
		ecx_2 = 0u;
		MEMF(g_esp) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0xCu) * x87_float(stack_200000)) + x87_round(FLOAT_AT(g_esp) * FLOAT_AT(edx + 0x3Cu)));
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 4u) * FLOAT_AT(edx + 0x3Cu)) + x87_round(FLOAT_AT(g_esp + 0x10u) * x87_float(stack_200000)));
		MEMF(g_esp + 8u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 8u) * FLOAT_AT(edx + 0x3Cu)) + x87_round(FLOAT_AT(g_esp + 0x14u) * x87_float(stack_200000)));
		if ((int32_t)MEM32(edx + 0x38u) > 0)
		{
			do
			{
				eax = vertices_2 + MEM32(esi) * 3u * 8u;
				MEM32(eax) = MEM32(g_esp);
				MEM32(eax + 4u) = MEM32(g_esp + 4u);
				MEM32(eax + 8u) = MEM32(g_esp + 8u);
				MEM32(eax + 0xCu) = 0xFFFFFFFFu;
				ecx_2++;
				esi += 4u;
			} while ((int32_t)ecx_2 < (int32_t)MEM32(edx + 0x38u));
		}
		edx += 0x40u;
		t14 = stack_28;
		stack_24 = edx;
		stack_28 = t14 - 1u;
	} while (t14 != 1u);
	ecx_2 = saved_ecx;
	SkinnedVertexCount = SkinnedVertexCount + ecx_2;
	g_esp = g_esp + 0x18u;
}

/* Uses the vcGameTime delta since the stored time at 0x4738 to advance each of four motion slots at
   0x4728, wrapping each by its frame count and calling MotionFileBuildBoneMatrices with the slot's
   object handle. */
void MotionFileUpdateFrames(uint32_t edi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle = 0, matrices = 0, motion_number = 0, object = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0;

	eax = vcGameTime;
	ecx = MEM32(edi + 0x4738u);
	if (eax <= ecx)
		return;
	edx = eax - ecx;
	stack = edx;
	f0 = (double)(int32_t)stack;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEM32(edi + 0x4738u) = eax;
	ebx = edi + 0x2728u;
	esi = edi + 0x4728u;
	stack_C = float_to_bits((float)x87_round(f0 * 0.001f));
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
			f0 = x87_round(x87_round(x87_float(stack_C) * FLOAT_AT(eax + 8u)) + FLOAT_AT(esi));
			stack_8 = float_to_bits((float)f0);
			MEMF(esi) = (float)f0;
			f1 = (double)(int32_t)MEM32(eax);
			stack = float_to_bits((float)f1);
			if (f1 <= f0)
				MEMF(esi) = (float)x87_CIfmod(0x1453B9u, x87_float(stack_8), x87_float(stack));
			motion_number = x87_ftol(FLOAT_AT(esi));
			matrices = ebx;
			object = vcPhysiqueManager_object(edi);
			handle = MEM32(esi - 0x4418u);
			MotionFileBuildBoneMatrices(handle, object, matrices, motion_number);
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
	uint32_t box = 0, camera_2 = 0, cosmetic_unit = 0, eax = 0, ebx = 0, ecx = 0, model_index = 0, planes = 0, skip_mask = 0, sphere = 0, state = 0, vc_physique_manager = 0;
	uint32_t stack_1FFFFC = 0, stack = 0;
	uint32_t t1 = 0;
	double f0 = 0, t2 = 0;

	g_esp = g_esp - 0x1Cu;
	stack = manager;
	stack_1FFFFC = camera;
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
	camera_2 = stack_1FFFFC;
	vc_physique_manager = stack;
	skip_mask = 0x40u;
	box = vc_physique_manager + 0x60u;
	planes = camera_2 + 0x90u;
	eax = BoxTestPlanes(planes, box, skip_mask);
	cosmetic_unit = vcPhysiqueManager_first_unit(vc_physique_manager);
	f0 = x87_round(1.0 / x87_round((double)vcPhysiqueManager_fade_far(vc_physique_manager) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)));
	stack = eax;
	MEM32(g_esp + 0x18u) = 0x40400000u;
	MEMF(g_esp + 8u) = (float)f0;
	if (cosmetic_unit == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return;
	}
	do
	{
		model_index = CosmeticUnit_model_index(cosmetic_unit);
		if (MEM32(vc_physique_manager + model_index * 4u + 0xC0u) != 0u && MEM32(vc_physique_manager + (CosmeticUnit_swatch_index(cosmetic_unit) + model_index * 4u) * 9u * 4u + 0xD0u) != 0u && MEM32(vc_physique_manager + CosmeticUnit_state(cosmetic_unit) * 4u + 0x310u) != 0u)
		{
			ebx = cosmetic_unit + 0x24u;
			MEM32(g_esp + 0xCu) = CosmeticUnit_position_BITS(cosmetic_unit)[0];
			MEM32(g_esp + 0x10u) = CosmeticUnit_position_BITS(cosmetic_unit)[1];
			skip_mask = stack;
			MEM32(g_esp + 0x14u) = CosmeticUnit_position_BITS(cosmetic_unit)[2];
			sphere = g_esp + 0xCu;
			planes = camera_2 + 0x90u;
			eax = PlaneSetClassifySphere(planes, sphere, skip_mask);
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
					MEM32(g_esp) = eax;
					ebx = MEM32(g_esp);
					ecx = stack_1FFFFC;
					t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(g_esp + 4u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = x87_round(x87_round(FLOAT_AT(g_esp + 4u) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(camera_2));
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
							CosmeticUnit_alpha_BITS(cosmetic_unit) = (x87_ftol(x87_round(x87_round(1.0 - x87_round(x87_round(x87_float(stack_1FFFFC) - (double)vcPhysiqueManager_fade_near(vc_physique_manager)) * FLOAT_AT(g_esp + 8u))) * 255.0)) << 24) | 0xFFFFFFu;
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
	uint32_t base_vertex_index = 0, bone_matrices = 0, camera = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, lights = 0, manager = 0, material = 0, matrix = 0, mesh = 0, more_lights = 0, primitive_type = 0, slot = 0, start_out = 0, texture_factor = 0, transform_state = 0, vertex_count = 0, vertices = 0;
	uint32_t stack = 0, saved_arg0 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1874u;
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
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 4u) = SceneVisibleObjects_VA;
	MEM32(g_esp) = SceneVisibleCountByMaterial_VA;
	MEM32(g_esp + 0x2Cu) = SceneVisibleCountByMesh_VA;
	MEM32(g_esp + 8u) = edi + 0x2728u;
	do
	{
		if (SceneVisibleCountByLayer(MEM32(g_esp + 0x1Cu)) != 0u)
		{
			ecx = MEM32(g_esp + 4u);
			MEM32(g_esp + 0x18u) = eax;
			eax = MEM32(g_esp);
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x14u) = eax;
			MEM32(g_esp + 0x10u) = ecx;
			MEM32(g_esp + 0x20u) = edi + 0xC0u;
			do
			{
				if (MEM8(MEM32(g_esp + 0x18u)) != 0u)
				{
					eax = MEM32(MEM32(g_esp + 0x20u));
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
					vertices = g_esp + 0x74u;
					bone_matrices = MEM32(g_esp + 8u);
					mesh = esi;
					ecx = 0u;
					MeshTransformSkinnedVertices(ecx, mesh, bone_matrices, vertices);
					eax = MEM32(esi + 0xB0u);
					if (eax != 0u)
					{
						edx = MEM32(ebx + 0xCu);
						if ((int32_t)edx > 0)
						{
							ecx = g_esp + 0x88u;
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
					start_out = g_esp + 0x30u;
					vertex_count = MEM32(ebx + 0xCu);
					slot = 2u;
					eax = VertexBufferLockSpace(slot, vertex_count, start_out);
					ecx = (MEM32(ebx + 0xCu) * 3u) << 3;
					edi = eax;
					eax_2 = (uint8_t)ecx;
					ecx = ecx >> 2;
					esi = g_esp + 0x74u;
					x86_rep_movs32(edi, esi, ecx);
					x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
					DoNothing();
					slot = 2u;
					VertexBufferSetStream(slot);
					base_vertex_index = MEM32(g_esp + 0x30u);
					index_data = 0u;
					x86_call(D3DDevice_SetIndices, 0x00145820u, 2, index_data, base_vertex_index);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
					edi = MEM32(g_esp + 0x10u);
					esi = 0u;
					MEM32(g_esp + 0x24u) = 0u;
					MEM32(g_esp + 0x28u) = edi;
					do
					{
						ebp = MEM8(MEM32(g_esp + 0x14u) + esi);
						if (ebp != 0u)
						{
							camera = saved_arg0;
							material = stack + (MEM32(g_esp + 0xCu) + esi) * 9u * 4u + 0xD0u;
							RenderMaterialBind(material, camera, &ignored, &ignored_2, &ebx, &ebp, &esi, &edi);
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
									MEM32(g_esp + 0x34u) = MEM32(esi);
									MEM32(g_esp + 0x38u) = MEM32(esi + 0xCu);
									MEM32(g_esp + 0x3Cu) = MEM32(esi + 0x18u);
									MEM32(g_esp + 0x40u) = 0u;
									MEM32(g_esp + 0x44u) = MEM32(esi + 4u);
									MEM32(g_esp + 0x48u) = MEM32(esi + 0x10u);
									MEM32(g_esp + 0x4Cu) = MEM32(esi + 0x1Cu);
									MEM32(g_esp + 0x50u) = 0u;
									MEM32(g_esp + 0x54u) = MEM32(esi + 8u);
									MEM32(g_esp + 0x58u) = MEM32(esi + 0x14u);
									MEM32(g_esp + 0x5Cu) = MEM32(esi + 0x20u);
									MEM32(g_esp + 0x60u) = 0u;
									MEM32(g_esp + 0x64u) = MEM32(esi + 0x24u);
									MEM32(g_esp + 0x68u) = MEM32(esi + 0x28u);
									matrix = g_esp + 0x34u;
									transform_state = 6u;
									MEM32(g_esp + 0x6Cu) = MEM32(esi + 0x2Cu);
									MEM32(g_esp + 0x70u) = 0x3F800000u;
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
								esi = MEM32(g_esp + 0x24u);
							}
						}
						edi = MEM32(g_esp + 0x28u) + 0x200u;
						esi++;
						MEM32(g_esp + 0x24u) = esi;
						MEM32(g_esp + 0x28u) = edi;
					} while ((int32_t)esi < 4);
				}
				eax = MEM32(g_esp + 0xCu) + 4u;
				ebx = MEM32(g_esp + 0x18u) + 1u;
				esi = MEM32(g_esp + 0x20u) + 4u;
				edx = MEM32(g_esp + 0x14u) + 4u;
				MEM32(g_esp + 0x10u) = MEM32(g_esp + 0x10u) + 0x800u;
				MEM32(g_esp + 0x18u) = ebx;
				MEM32(g_esp + 0xCu) = eax;
				MEM32(g_esp + 0x20u) = esi;
				MEM32(g_esp + 0x14u) = edx;
			} while ((int32_t)eax < 0x10);
			edi = stack;
			eax = MEM32(g_esp + 0x2Cu);
		}
		ebx = MEM32(g_esp) + 0x10u;
		esi = MEM32(g_esp + 4u) + 0x2000u;
		edx = MEM32(g_esp + 8u) + 0x800u;
		MEM32(g_esp + 0x1Cu) = MEM32(g_esp + 0x1Cu) + 1u;
		eax += 4u;
		MEM32(g_esp + 0x2Cu) = eax;
		MEM32(g_esp) = ebx;
		MEM32(g_esp + 4u) = esi;
		MEM32(g_esp + 8u) = edx;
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
	uint32_t edx_2 = 0, ignored = 0, ignored_2 = 0, ptr = 0, resource = 0, vc_mesh = 0;

	vc_mesh = mesh;
	ptr = MEM32(vc_mesh + 0x78u);
	g_edx = edx;
	x86_call(crt_free, 0x00145ADEu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = MEM32(vc_mesh + 0x7Cu);
	g_edx = edx;
	x86_call(crt_free, 0x00145AE7u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	if ((vcMesh_flags(vc_mesh) & 1u) != 0u)
	{
		edx_2 = MEM32(vc_mesh + 0xA0u);
		ptr = edx_2;
		g_edx = edx_2;
		x86_call(crt_free, 0x00145AFCu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		ptr = MEM32(vc_mesh + 0xA4u);
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B08u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		ptr = MEM32(vc_mesh + 0xA8u);
		g_edx = edx_2;
		x86_call(crt_free, 0x00145B14u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		edx = MEM32(vc_mesh + 0xACu);
		ptr = edx;
		g_edx = edx;
		x86_call(crt_free, 0x00145B20u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		ptr = MEM32(vc_mesh + 0xB0u);
		g_edx = edx;
		x86_call(crt_free, 0x00145B2Cu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		ptr = MEM32(vc_mesh + 0xB4u);
		g_edx = edx;
		x86_call(crt_free, 0x00145B38u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	if ((vcMesh_flags(vc_mesh) & 2u) != 0u)
	{
		edx = MEM32(vc_mesh + 0x90u);
		resource = edx;
		D3DResourceReleaseIfSet(resource, &ignored, &edx);
		resource = MEM32(vc_mesh + 0x94u);
		D3DResourceReleaseIfSet(resource, &ignored, &edx);
		MEM32(vc_mesh + 0x90u) = 0u;
		MEM32(vc_mesh + 0x94u) = 0u;
	}
	return edx;
}

/* Returns the value at offset 0x80 of a scene object when bit 2 of its first byte is set, otherwise 0;
   SceneObjectCopyBoundsAndChildCount stores that result into the destination's 0x200 field. */
uint32_t SceneObjectGetChildCount(uint32_t object)
{
	uint32_t eax = 0, object_2 = 0;

	object_2 = object;
	if ((MEM8(object_2) & 2u) == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(object_2 + 0x80u);
	return eax;
}

/* The vcMesh class's chunk load (vcMesh_GetChunkVersion's chunk): reads the mesh's vertex count (+0x6C),
   its triangles' indices (+0x78) and one index range for each of its sub-objects (+0x7C), then by its
   flags the tables of bit 1, the two vertex buffers of bit 2 it makes and fills (VertexBufferCreate), or
   else its vertices into the shared vertex space (VertexBufferLockSpace). Hands back 1. */
uint32_t vcMesh_LoadChunk(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, file = 0, ignored = 0, slot = 0, start_out = 0, stride = 0, vertex_count = 0, vertex_count_2 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	g_esp = g_esp - 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x1Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x28u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x68u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00145BA9u, 0);
	ebp_2 = edi_2 + 0x6Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00145BB3u, 0);
	ebx_2 = edi_2 + 0x70u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00145BBDu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x74u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00145BC7u, 0);
	edx = g_edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = (MEM32(ebx_2) * 3u) << 1;
	g_edx = edx;
	eax = x86_call(crt_malloc, 0x00145BD4u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(ebx_2) * 3u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	MEM32(edi_2 + 0x78u) = eax;
	x86_call(vcFileReadU16s_entry, 0x00145BE4u, 0);
	edx = g_edx;
	eax = MEM32(edi_2 + 0xCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_edx = edx;
	eax = x86_call(crt_calloc, 0x00145BEFu, 0);
	MEM32(edi_2 + 0x7Cu) = eax;
	eax = MEM32(edi_2 + 0xCu);
	ebx_2 = 0u;
	g_esp = g_esp + 0x38u;
	MEM32(g_esp + 0x10u) = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(edi_2 + 0x7Cu) + ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00145C0Eu, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(edi_2 + 0x7Cu) + ebx_2 + 4u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00145C1Cu, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(edi_2 + 0x7Cu) + ebx_2 + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00145C2Au, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(edi_2 + 0x7Cu) + ebx_2 + 8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00145C38u, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(edi_2 + 0x7Cu) + ebx_2 + 0x10u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00145C46u, 0);
			edx = MEM32(edi_2 + 0x7Cu);
			MEM32(edx + ebx_2 + 0x14u) = MEM32(edi_2 + 0x78u) + MEM32(edx + ebx_2 + 4u) * 2u;
			ecx = MEM32(edi_2 + 0xCu);
			eax = MEM32(g_esp + 0x38u) + 1u;
			ebx_2 += 0x18u;
			g_esp = g_esp + 0x28u;
			MEM32(g_esp + 0x10u) = eax;
		} while ((int32_t)eax < (int32_t)ecx);
	}
	if ((MEM8(edi_2) & 1u) != 0u)
	{
		ebx_2 = edi_2 + 0x98u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00145C85u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00145C8Fu, 0);
		edx = MEM32(edi_2 + 0xCu);
		MEM32(g_esp + 0x24u) = MEM32(ebp_2);
		eax = MEM32(ebx_2);
		g_esp = g_esp + 0x10u;
		MEM32(g_esp + 0x10u) = edx;
		if (eax == 0u)
			MEM32(ebx_2 + 0xCu) = 0u;
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CAEu, 0);
			eax = g_eax;
			edx = g_edx;
			MEM32(ebx_2 + 0xCu) = eax;
			g_esp = g_esp + 8u;
		}
		eax = MEM32(ebx_2 + 4u);
		if (eax == 0u)
			MEM32(ebx_2 + 0x10u) = 0u;
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x40u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_edx = edx;
			x86_call(crt_calloc, 0x00145CCCu, 0);
			eax = g_eax;
			edx = g_edx;
			MEM32(ebx_2 + 0x10u) = eax;
			g_esp = g_esp + 8u;
		}
		ecx = MEM32(g_esp + 0x10u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_edx = edx;
		eax = x86_call(crt_calloc, 0x00145CE7u, 0);
		edx = MEM32(g_esp + 0x1Cu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		MEM32(ebx_2 + 8u) = eax;
		g_edx = edx;
		eax = x86_call(crt_calloc, 0x00145CF6u, 0);
		ecx = MEM32(ebx_2 + 8u);
		MEM32(ebx_2 + 0x14u) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(edi_2 + 0xCu) << 4;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadIfOpen_entry, 0x00145D0Au, 0);
		eax = MEM32(ebx_2 + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(ebp_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32s_entry, 0x00145D18u, 0);
		edx = MEM32(ebx_2 + 0xCu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(ebx_2) << 5;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadIfOpen_entry, 0x00145D28u, 0);
		ecx = MEM32(ebx_2 + 0x10u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(ebx_2 + 4u) << 6;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadIfOpen_entry, 0x00145D39u, 0);
		g_esp = g_esp + 0x40u;
		if ((MEM8(edi_2 + 0x68u) & 8u) != 0u)
		{
			edx = (MEM32(ebp_2) * MEM32(edi_2 + 0x74u)) << 3;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_edx = edx;
			eax = x86_call(crt_malloc, 0x00145D53u, 0);
			MEM32(ebx_2 + 0x18u) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(ebp_2) * MEM32(edi_2 + 0x74u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			file = MEM32(g_esp);
			buffer = MEM32(g_esp + 4u);
			count = MEM32(g_esp + 8u);
			FileReadPairs(file, buffer, count);
			g_esp = g_esp + 0x10u;
		}
		if ((MEM8(edi_2 + 0x68u) & 4u) != 0u)
		{
			edx = MEM32(ebp_2) << 2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_edx = edx;
			eax = x86_call(crt_malloc, 0x00145D7Au, 0);
			MEM32(ebx_2 + 0x1Cu) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(ebp_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32s_entry, 0x00145D88u, 0);
			g_esp = g_esp + 0x10u;
		}
	}
	if ((MEM8(edi_2) & 2u) != 0u)
	{
		ebx_2 = edi_2 + 0x80u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00145DA1u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00145DABu, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00145DB5u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00145DBFu, 0);
		edx = g_edx;
		eax = MEM32(ebx_2 + 4u) * MEM32(ebp_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x12u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		MEM32(g_esp + 0x44u) = eax;
		vertex_count = MEM32(g_esp);
		stride = MEM32(g_esp + 4u);
		VertexBufferCreate(vertex_count, stride, &eax, &ignored, &edx);
		g_esp = g_esp + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		MEM32(ebx_2 + 0x10u) = eax;
		g_edx = edx;
		x86_call(D3DVertexBuffer_Lock2, 0x00145DE4u, 0);
		eax = g_eax;
		edx = g_edx;
		g_esp = g_esp + 8u;
		ecx = (MEM32(g_esp + 0x14u) * 3u) << 3;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_edx = edx;
		x86_call(vcFileReadIfOpen_entry, 0x00145DF6u, 0);
		edx = g_edx;
		eax = MEM32(ebp_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x140u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		MEM32(g_esp + 0x30u) = eax;
		vertex_count = MEM32(g_esp);
		stride = MEM32(g_esp + 4u);
		VertexBufferCreate(vertex_count, stride, &eax, &ignored, &edx);
		g_esp = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		MEM32(ebx_2 + 0x14u) = eax;
		eax = x86_call(D3DVertexBuffer_Lock2, 0x00145E1Au, 0);
		g_esp = g_esp + 8u;
		edx = (MEM32(g_esp + 0x14u) * 3u) << 2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadIfOpen_entry, 0x00145E2Cu, 0);
		g_esp = g_esp + 0xCu;
	}
	if ((MEM8(edi_2) & 7u) == 0u)
	{
		if ((MEM8(edi_2 + 0x68u) & 4u) == 0u)
		{
			eax = MEM32(ebp_2);
			edx = g_esp + 0x28u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
			slot = MEM32(g_esp);
			vertex_count_2 = MEM32(g_esp + 4u);
			start_out = MEM32(g_esp + 8u);
			eax = VertexBufferLockSpace(slot, vertex_count_2, start_out);
			ecx = MEM32(g_esp + 0x34u);
			edx = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			ebx_2 = eax;
			MEM32(edi_2 + 0x60u) = 4u;
			MEM32(edi_2 + 0x64u) = ecx;
			x86_call(vcFileReadU32_entry, 0x00145EBEu, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(ebp_2) << 5;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadIfOpen_entry, 0x00145ECCu, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
		}
		else
		{
			ecx = MEM32(ebp_2);
			eax = g_esp + 0x28u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 3u;
			slot = MEM32(g_esp);
			vertex_count_2 = MEM32(g_esp + 4u);
			start_out = MEM32(g_esp + 8u);
			eax = VertexBufferLockSpace(slot, vertex_count_2, start_out);
			edx = MEM32(g_esp + 0x34u);
			ebx_2 = eax;
			eax = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			MEM32(edi_2 + 0x60u) = 3u;
			MEM32(edi_2 + 0x64u) = edx;
			x86_call(vcFileReadU32_entry, 0x00145E7Du, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = (MEM32(ebp_2) * 3u) << 3;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadIfOpen_entry, 0x00145E8Fu, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 3u;
		}
		DoNothing();
		g_esp = g_esp + 0x24u;
		g_esp = g_esp + 4u;
		eax = 1u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x20u;
		return eax;
	}
	MEM32(edi_2 + 0x64u) = 0xFFFFFFFFu;
	MEM32(edi_2 + 0x60u) = 0xFFFFFFFFu;
	g_esp = g_esp + 4u;
	eax = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0x20u;
	return eax;
}

/* Computes vertex and index offsets from the mesh's cycle position (via crt_modf) and the flag bits at
   offset 0 (wrap, fan, strip and mirror modes), then submits the geometry to
   D3DDevice_SetVertexShaderInput. */
void vcMeshSubmitGeometry(uint32_t eax, uint32_t ecx, uint32_t edx, uint32_t ebx, uint32_t edi, uint32_t first_vertex, uint32_t shader_handle, uint32_t *p_ebp, uint32_t *p_esi, double *p_f0)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint8_t eax_3 = 0;
	uint32_t eax_2 = 0, ebp_2 = 0, ecx_2 = 0, edi_2 = 0, esi_2 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = first_vertex;
	MEM32(g_esp + 8u) = shader_handle;
	g_esp = g_esp - 0x30u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x38u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = ecx;
	eax -= MEM32(esi_2 + 0x10u);
	MEM32(g_esp + 0x3Cu) = eax;
	f0 = (double)(int32_t)MEM32(g_esp + 0x3Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f0 = x87_round(f0 * FLOAT_AT(ebx + 0xCu));
	eax_2 = g_esp + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	g_esp = g_esp - 8u;
	MEMF(g_esp + 0x4Cu) = (float)x87_round(f0 * 0.033f);
	MEMD(g_esp) = FLOAT_AT(g_esp + 0x4Cu);
	g_ecx = ecx;
	x86_call(crt_modf, 0x00145F32u, 0);
	f0_2 = x87_pop();
	eax_3 = (uint8_t)MEM32(esi_2);
	MEMF(g_esp + 0x18u) = (float)f0_2;
	g_esp = g_esp + 0xCu;
	if ((eax_3 & 2u) == 0u)
	{
		if ((eax_3 & 4u) == 0u)
		{
			if ((eax_3 & 1u) == 0u)
			{
				if ((eax_3 & 0x10u) == 0u)
				{
					if ((eax_3 & 8u) == 0u)
					{
						edx = 0u;
						ecx_2 = 0u;
						MEM32(g_esp + 0xCu) = 0u;
					}
					else
					{
						edx = MEM32(esi_2 + 4u);
						ecx_2 = MEM32(esi_2 + 8u);
						MEM32(g_esp + 0xCu) = MEM32(esi_2 + 0xCu);
					}
				}
				else
				{
					edi_2 = MEM32(esi_2 + 8u);
					f0 = FLOAT_AT(g_esp + 0x40u);
					esi_2 = MEM32(esi_2 + 4u);
					MEM32(g_esp + 0x10u) = esi_2;
					MEM32(g_esp + 0x40u) = edi_2 - esi_2 + 1u;
					eax_2 = x87_ftol(f0);
					edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, MEM32(g_esp + 0x40u));
					ecx_2 = edx + 1u;
					if (ecx_2 == edi_2 + 1u)
						ecx_2 = esi_2;
				}
			}
			else
			{
				esi_2 = MEM32(ebx + 4u);
				eax_2 = x87_ftol(FLOAT_AT(g_esp + 0x40u));
				edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, esi_2);
				ecx_2 = edx + 1u;
				if (ecx_2 == esi_2)
					ecx_2 = 0u;
			}
		}
		else
		{
			esi_2 = MEM32(ebx + 4u);
			MEM32(g_esp + 0x10u) = esi_2;
			if (!((double)(int32_t)MEM32(g_esp + 0x10u) < FLOAT_AT(g_esp + 0x40u)))
			{
				eax_2 = x87_ftol(FLOAT_AT(g_esp + 0x40u));
				edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, esi_2);
				ecx_2 = edx + 1u;
				if (ecx_2 == esi_2)
				{
					ecx_2 = edx;
					MEM32(g_esp + 0xCu) = 0u;
				}
			}
			else
			{
				edx = esi_2 - 1u;
				ecx_2 = edx;
				MEM32(g_esp + 0xCu) = 0u;
			}
		}
	}
	else
	{
		esi_2 = MEM32(ebx + 4u) - 1u;
		eax_2 = x87_ftol(FLOAT_AT(g_esp + 0x40u));
		edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, esi_2 * 2u);
		if ((int32_t)edx <= (int32_t)esi_2)
		{
			ecx_2 = edx + 1u;
			if ((int32_t)esi_2 < (int32_t)ecx_2)
				ecx_2 = esi_2 * 2u - ecx_2;
		}
		else
		{
			edx = esi_2 * 2u - edx;
			ecx_2 = edx - 1u;
		}
	}
	esi_2 = MEM32(ebx + 8u);
	edi_2 = MEM32(ebx + 0x10u);
	eax_2 = esi_2;
	esi_2 = esi_2 * ecx_2;
	ecx_2 = MEM32(ebx + 0x14u);
	edx = ((eax_2 * edx + ebp_2) * 3u) << 3;
	MEM32(g_esp + 0x2Cu) = ((esi_2 + ebp_2) * 3u) << 3;
	eax_2 = g_esp + 0x18u;
	MEM32(g_esp + 0x20u) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	MEM32(g_esp + 0x34u) = ecx_2;
	ecx_2 = MEM32(g_esp + 0x48u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 3u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx_2;
	MEM32(g_esp + 0x24u) = edi_2;
	MEM32(g_esp + 0x28u) = 0x18u;
	MEM32(g_esp + 0x30u) = edi_2;
	MEM32(g_esp + 0x34u) = 0x18u;
	MEM32(g_esp + 0x40u) = 0xCu;
	MEM32(g_esp + 0x44u) = (ebp_2 * 3u) << 2;
	x86_call(D3DDevice_SetVertexShaderInput, 0x0014608Fu, 0);
	g_esp = g_esp + 0xCu;
	g_esp = g_esp + 4u;
	f0 = FLOAT_AT(g_esp + 8u);
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x30u;
	g_esp = g_esp + 0xCu;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_f0 = f0;
}

/* Builds a position and a scale vector from the mesh, resolves the object at offset 0x1F4 through
   vcObjectCacheHandle, vcObjectCacheData and vcClassByType, and uploads them as vertex shader constants
   0x73, 0x74 and 0x75 with D3DDevice_SetVertexShaderConstant1. */
uint32_t vcMeshSetShaderConstants(uint32_t object, uint32_t material)
{
	uint32_t color = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_34 = 0, stack_38 = 0, saved_material = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x2Cu;
	stack_200000 = object;
	saved_material = material;
	color = g_esp;
	LevelAmbientColorGet(color, &ignored, &ignored_2);
	edx = saved_material;
	stack_34 = edx + 0x24u;
	stack = g_esp;
	stack_38 = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_34;
	eax = stack_38;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	MEM32(g_esp + 0x18u) = MEM32(edx + 0x30u);
	edx = g_esp + 0xCu;
	ecx = 0x73u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00146107u, 0);
	eax = MEM32(stack_200000 + 0x1F4u);
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0x3F800000u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0x3F800000u;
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
		stack_200000 = eax;
		if ((MEM8(eax + 0x24u) & 8u) != 0u)
		{
			MEM32(g_esp + 0x1Cu) = MEM32(eax + 0xCu);
			MEM32(g_esp + 0x20u) = MEM32(eax + 0x10u);
			MEM32(g_esp + 0x24u) = MEM32(eax + 0x14u);
			stack = g_esp + 0xCu;
			ebx = stack_200000;
			ecx = saved_material;
			eax = stack;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
		}
	}
	edx = g_esp + 0x1Cu;
	ecx = 0x74u;
	g_ecx = ecx;
	g_edx = edx;
	ignored_3 = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001461F2u, 0);
	edx = g_esp + 0xCu;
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
	uint32_t a = 0, arg0 = 0, arg1_2 = 0, arg2 = 0, b = 0, base_vertex_index = 0, camera_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, first_vertex = 0, ignored = 0, ignored_2 = 0, index_data = 0, index_data_2 = 0, material_2 = 0, out = 0, primitive_type = 0, shader_handle = 0, slot = 0, time = 0, vc_object = 0, vc_object_2 = 0, vertex_count = 0;
	uint32_t stack = 0, saved_item = 0, saved_camera = 0, saved_batch = 0, saved_material = 0, saved_arg1 = 0, saved_object = 0;
	double f0 = 0;

	g_esp = g_esp - 0x90u;
	saved_object = object;
	saved_arg1 = arg1;
	saved_material = material;
	saved_batch = batch;
	saved_camera = camera;
	saved_item = item;
	base_vertex_index = 0u;
	index_data = 0u;
	g_edx = edx;
	x86_call(D3DDevice_SetIndices, 0x00146223u, 2, index_data, base_vertex_index);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ebp = saved_material;
	vc_object_2 = saved_object;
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
		vc_object = vc_object_2;
		esi = eax;
		edx = vcMeshSetShaderConstants(vc_object, material_2);
	}
	ebp = saved_batch;
	shader_handle = esi;
	camera_2 = saved_camera;
	first_vertex = MEM32(ebp);
	time = Camera_time(camera_2);
	ecx = vc_object_2 + 0x200u;
	ebx += 0x20u;
	vcMeshSubmitGeometry(time, ecx, edx, ebx, vc_object_2, first_vertex, shader_handle, &ebp, &camera_2, &f0);
	stack = float_to_bits((float)f0);
	edi = saved_item;
	b = camera_2 + 0x210u;
	a = edi;
	out = g_esp + 0x10u;
	Matrix4x4MultiplyTransposed(out, a, b);
	edx_2 = g_esp + 0x10u;
	ecx = 0x60u;
	g_ecx = ecx;
	g_edx = edx_2;
	x86_call(D3DDevice_SetVertexShaderConstant4, 0x001462C8u, 0);
	edx_2 = g_esp;
	ecx = 0x64u;
	MEMF(g_esp + 4u) = (float)x87_round(1.0 - x87_float(stack));
	MEM32(g_esp) = stack;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	g_ecx = ecx;
	g_edx = edx_2;
	ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001462FCu, 0);
	b = camera_2 + 0x150u;
	a = edi;
	out = g_esp + 0x50u;
	Matrix4x4MultiplyTransposed(out, a, b);
	arg0 = 0xCu;
	edx_2 = g_esp + 0x50u;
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
	g_eax = MeshRayIntersect(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void MeshLockVertexBuffer_entry(void)
{
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	MeshLockVertexBuffer(ARG32(0), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void MeshWriteVertexColors_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	MeshWriteVertexColors(ARG32(0), ARG32(1), ARG32(2), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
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
	g_eax = MeshDrawIndexed(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MeshDrawBezierSurface_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MeshDrawBezierSurface(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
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
	g_eax = vcMesh_LoadChunk(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMeshSubmitGeometry_entry(void)
{
	uint32_t ebx_kept = g_ebx, edi_kept = g_edi;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	double f0_out;
	vcMeshSubmitGeometry(g_eax, g_ecx, g_edx, g_ebx, g_edi, ARG32(0), ARG32(1), &ebp_out, &esi_out, &f0_out);
	g_ebx = ebx_kept;
	g_edi = edi_kept;
	g_ebp = ebp_out;
	g_esi = esi_out;
	x87_push(f0_out);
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
