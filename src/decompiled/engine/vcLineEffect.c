/**
 *    Name:        engine/vcLineEffect.c
 *    Description: the engine's vcLineEffect class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Builds the object's transform data through Matrix3x3Identity, Vector3Set, Vector3Cross,
   OrthonormalBasisBuildFromDirection, Vector3AddScaled, Matrix4x4FromRotationAndTranslation and
   TransformSetOrDefault, then calls D3DDevice_DrawVertices with a vertex count of MEM32(esi_2+0x14)
   shifted left 3, or left 2 when MEM32(esi_2) equals 2. */
uint32_t vcLineEffectDrawTile(uint32_t ebp, uint32_t arg0, uint32_t offset_direction, uint32_t origin, uint32_t first_vertex)
{
	uint32_t a = 0, arg0_2 = 0, arg1 = 0, arg2 = 0, b = 0, base = 0, direction = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, rotation = 0, scale = 0, translation = 0, vector = 0, x = 0, y = 0, z = 0;
	uint32_t saved_first_vertex = 0, saved_origin = 0, saved_offset_direction = 0;

	g_esp = g_esp - 0x88u;
	saved_offset_direction = offset_direction;
	saved_origin = origin;
	saved_first_vertex = first_vertex;
	esi = arg0;
	if (MEM32(esi) != 1u)
	{
		matrix = g_esp + 0x24u;
		Matrix3x3Identity(matrix, &ignored, &ignored_3);
	}
	else
	{
		z = 0u;
		y = 0u;
		x = 0x3F800000u;
		out = g_esp + 0xCu;
		Vector3Set(out, x, y, z);
		b = g_esp + 0xCu;
		a = esi + 0x18u;
		out = g_esp + 0x18u;
		Vector3Cross(out, a, b);
		direction = g_esp + 0x18u;
		matrix = g_esp + 0x24u;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored, &ignored_2, &ebp);
		matrix = g_esp + 0x24u;
		Matrix3x3Identity(matrix, &ignored, &ignored_3);
	}
	scale = MEM32(esi + 0x10u);
	vector = saved_offset_direction;
	base = saved_origin;
	out = g_esp;
	Vector3AddScaled(out, base, vector, scale);
	translation = g_esp;
	rotation = g_esp + 0x24u;
	out = g_esp + 0x48u;
	Matrix4x4FromRotationAndTranslation(out, rotation, translation);
	matrix = g_esp + 0x48u;
	TransformSetOrDefault(matrix);
	if (MEM32(esi) != 2u)
	{
		arg2 = MEM32(esi + 0x14u) << 3;
		arg1 = saved_first_vertex;
		arg0_2 = 8u;
		x86_call(D3DDevice_DrawVertices, 0x0013410Eu, 3, arg0_2, arg1, arg2);
		eax = g_eax;
		ignored_2 = g_ecx;
		g_esp = g_esp + 0x88u;
		return eax;
	}
	arg2 = MEM32(esi + 0x14u) << 2;
	arg1 = saved_first_vertex;
	arg0_2 = 8u;
	x86_call(D3DDevice_DrawVertices, 0x001340F0u, 3, arg0_2, arg1, arg2);
	eax = g_eax;
	ignored_2 = g_ecx;
	g_esp = g_esp + 0x88u;
	return eax;
}

/* Draws the effect's points as quads that face the camera, tiled in a box around it. */
uint32_t vcLineEffectDrawQuads(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t view)
{
	uint32_t count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, lights = 0, matrix = 0, matrix_2 = 0, more_lights = 0, slot = 0, start_out = 0, vector = 0, vertex_count = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = view;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	eax = MEM32(ebp_2 + 8u);
	t1 = vcObjectCacheHandle;
	g_esp = g_esp - 0x134u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0x24u) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0x24u) = eax;
		}
		esi_2 = MEM32(g_esp + 0x24u);
	}
	else
	{
		esi_2 = vcObjectCacheData;
		MEM32(g_esp + 0x24u) = esi_2;
	}
	edi_2 = MEM32(ebp_2 + 0xCu);
	ebx_2 = edi_2 + 0xCu;
	edx = g_esp + 0x38u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	vector = MEM32(g_esp);
	matrix_2 = MEM32(g_esp + 4u);
	MatrixGetColumnX(vector, matrix_2);
	eax = g_esp + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	vector = MEM32(g_esp);
	matrix_2 = MEM32(g_esp + 4u);
	MatrixGetColumnY(vector, matrix_2, &ignored, &ignored_2);
	edx = g_esp + 0x3Cu;
	eax = g_esp + 0x3Cu;
	g_esp = g_esp + 0x10u;
	MEM32(g_esp + 0x50u) = MEM32(esi_2 + 8u);
	MEM32(g_esp + 0x28u) = edx;
	MEM32(g_esp + 0x20u) = eax;
	ebx_2 = MEM32(g_esp + 0x28u);
	eax = MEM32(g_esp + 0x20u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x50u));
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x50u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x50u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	MEM32(g_esp + 0x50u) = MEM32(esi_2 + 8u);
	MEM32(g_esp + 0x28u) = g_esp + 0x38u;
	MEM32(g_esp + 0x20u) = g_esp + 0x38u;
	ebx_2 = MEM32(g_esp + 0x28u);
	eax = MEM32(g_esp + 0x20u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x50u));
	t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x50u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x50u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	ebx_2 = 0u;
	MEM32(g_esp + 0x5Cu) = 0u;
	ecx = MEM32(esi_2 + 0x3Cu);
	edx = g_esp + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	MEM32(g_esp + 0x60u) = ecx;
	x86_call(RenderMaterialBind, 0x001349C8u, 0);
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
	g_esp = g_esp + 0x14u;
	if (vcRenderStates(147) != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		vcRenderStates(147) = ebx_2;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001349E8u, 0);
		g_esp = g_esp + 4u;
	}
	edx = 1u;
	if (vcRenderStates(59) != 1u)
	{
		ecx = 0x40304u;
		vcRenderStates(59) = edx;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00134A06u, 0);
	}
	eax = 2u;
	ecx = 0x800u;
	if (vcRenderTextureStageStates(18) != 2u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(18) = eax;
		D3D__DirtyFlags = edx;
		D3D__TextureState(18) = eax;
	}
	if (vcRenderTextureStageStates(19) != ebx_2)
	{
		eax = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(19) = ebx_2;
		D3D__DirtyFlags = eax;
		D3D__TextureState(19) = ebx_2;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(16) != 4u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(16) = eax;
		D3D__DirtyFlags = edx;
		D3D__TextureState(16) = eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	matrix = MEM32(g_esp);
	TransformSetOrDefault(matrix);
	edx = MEM32(esi_2 + 0x14u);
	MEM32(g_esp + 0x58u) = MEM32(esi_2 + 0x10u);
	ecx = g_esp + 0x10u;
	f0 = x87_round(FLOAT_AT(g_esp + 0x58u) * 0.5);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx << 2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	MEMF(g_esp + 0x38u) = (float)f0;
	slot = MEM32(g_esp);
	vertex_count = MEM32(g_esp + 4u);
	start_out = MEM32(g_esp + 8u);
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	MEM32(g_esp + 0x30u) = eax;
	eax = MEM32(esi_2 + 0x14u);
	g_esp = g_esp + 0x10u;
	MEM32(g_esp + 0x50u) = ebx_2;
	if ((int32_t)ebx_2 < (int32_t)eax)
	{
		f0 = x87_round(FLOAT_AT(g_esp + 0x28u) * FLOAT_AT(g_esp + 0x28u));
		MEM32(g_esp + 0x98u) = g_esp + 0x14u;
		MEM32(g_esp + 0xA4u) = g_esp + 0x44u;
		MEM32(g_esp + 0xA0u) = g_esp + 0x44u;
		MEM32(g_esp + 0xA8u) = g_esp + 0x44u;
		MEM32(g_esp + 0x84u) = g_esp + 0x2Cu;
		MEM32(g_esp + 0x7Cu) = g_esp + 0x14u;
		MEM32(g_esp + 0x8Cu) = g_esp + 0x38u;
		MEM32(g_esp + 0xB4u) = g_esp + 0x14u;
		MEM32(g_esp + 0x94u) = g_esp + 0x2Cu;
		MEM32(g_esp + 0xACu) = g_esp + 0x14u;
		MEM32(g_esp + 0x9Cu) = g_esp + 0x38u;
		MEM32(g_esp + 0xBCu) = g_esp + 0x14u;
		MEM32(g_esp + 0x88u) = 0x60u;
		MEM32(g_esp + 0x80u) = g_esp + 0xC0u;
		MEMF(g_esp + 0xB8u) = (float)x87_round(1.0 / f0);
		for (;;)
		{
			esi_2 = 0u;
			do
			{
				f0 = x87_CIfmod(0x134B89u, x87_round(FLOAT_AT(ebx_2 + MEM32(MEM32(g_esp + 0x24u) + 0x40u)) - FLOAT_AT(edi_2 + esi_2 * 4u)), FLOAT_AT(g_esp + 0x54u));
				MEMF(g_esp + 0x10u) = (float)f0;
				MEMF(g_esp + esi_2 * 4u + 0x14u) = (float)f0;
				if (FLOAT_AT(g_esp + 0x10u) < 0.0f)
					MEMF(g_esp + esi_2 * 4u + 0x14u) = (float)x87_round(FLOAT_AT(g_esp + 0x10u) + FLOAT_AT(g_esp + 0x54u));
				f0 = x87_round(FLOAT_AT(edi_2 + esi_2 * 4u) - FLOAT_AT(g_esp + 0x28u));
				ebx_2 += 4u;
				esi_2++;
				MEMF(g_esp + esi_2 * 4u + 0x10u) = (float)x87_round(f0 + FLOAT_AT(g_esp + esi_2 * 4u + 0x10u));
			} while ((int32_t)esi_2 < 3);
			MEM32(g_esp + 0x90u) = ebx_2;
			ebx_2 = MEM32(g_esp + 0x98u);
			ecx = MEM32(ebp_2 + 0xCu);
			eax = MEM32(g_esp + 0xA4u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			ebx_2 = MEM32(g_esp + 0xA8u);
			ecx = MEM32(g_esp + 0xA0u);
			t5 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0xB0u) = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0 = x87_round(1.0 - x87_round(FLOAT_AT(g_esp + 0xB0u) * FLOAT_AT(g_esp + 0xB8u)));
			if (!(f0 < 0.0f))
			{
				if (f0 > 1.0)
					f0 = 1.0;
			}
			else
				f0 = 0.0f;
			edx = (x87_ftol(x87_round(f0 * 255.0)) << 24) | 0xFFFFFFu;
			MEM32(g_esp + 0x10u) = g_esp + 0xC0u;
			ebx_2 = MEM32(g_esp + 0x7Cu);
			ecx = MEM32(g_esp + 0x84u);
			eax = MEM32(g_esp + 0x10u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t6 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			MEM32(g_esp + 0xCCu) = edx;
			MEM32(g_esp + 0xD0u) = 0u;
			MEM32(g_esp + 0xD4u) = 0u;
			MEM32(g_esp + 0x10u) = g_esp + 0xD8u;
			ebx_2 = MEM32(g_esp + 0xB4u);
			ecx = MEM32(g_esp + 0x8Cu);
			eax = MEM32(g_esp + 0x10u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t7 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t7;
			MEM32(g_esp + 0xE4u) = edx;
			MEM32(g_esp + 0xE8u) = 0u;
			MEM32(g_esp + 0xECu) = 0x3F800000u;
			MEM32(g_esp + 0x10u) = g_esp + 0xF0u;
			ebx_2 = MEM32(g_esp + 0xACu);
			ecx = MEM32(g_esp + 0x94u);
			eax = MEM32(g_esp + 0x10u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t8 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t8;
			MEM32(g_esp + 0xFCu) = edx;
			MEM32(g_esp + 0x100u) = 0x3F800000u;
			MEM32(g_esp + 0x104u) = 0x3F800000u;
			MEM32(g_esp + 0x10u) = g_esp + 0x108u;
			ebx_2 = MEM32(g_esp + 0xBCu);
			ecx = MEM32(g_esp + 0x9Cu);
			eax = MEM32(g_esp + 0x10u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t9 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t9;
			MEM32(g_esp + 0x114u) = edx;
			MEM32(g_esp + 0x118u) = 0x3F800000u;
			MEM32(g_esp + 0x11Cu) = 0u;
			x86_rep_movs32(MEM32(g_esp + 0x20u), MEM32(g_esp + 0x80u), MEM32(g_esp + 0x88u) >> 2);
			edx = MEM32(g_esp + 0x24u);
			ecx = MEM32(edx + 0x14u);
			ebx_2 = MEM32(g_esp + 0x90u);
			eax = MEM32(g_esp + 0x50u) + 1u;
			MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x20u) + 0x60u;
			MEM32(g_esp + 0x50u) = eax;
			if ((int32_t)ecx <= (int32_t)eax)
				break;
			edi_2 = MEM32(ebp_2 + 0xCu);
		}
		esi_2 = edx;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	DoNothing();
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	slot = MEM32(g_esp);
	VertexBufferSetStream(slot);
	ecx = MEM32(g_esp + 0x14u);
	g_esp = g_esp + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(esi_2 + 0x14u) << 2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	x86_call(D3DDevice_DrawVertices, 0x00134E2Du, 0);
	eax = 0x901u;
	g_esp = g_esp + 0xCu;
	if (vcRenderStates(147) != 0x901u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vcRenderStates(147) = eax;
		eax = x86_call(D3DDevice_SetRenderState_CullMode, 0x00134E47u, 0);
	}
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The vcLineEffect class create: a record of 0x44 bytes with its settings at their starts (+4 12.0, +8
   0.5, +0xC 1.0, +0x10 1000.0, +0x1C 1.0) and no object linked and no random points. */
uint32_t vcLineEffect_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0x44u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013F1A9u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax + 0x3Cu) = 0u;
	MEM32(eax + 0x10u) = 0x447A0000u;
	MEM32(eax + 8u) = 0x3F000000u;
	MEM32(eax + 4u) = 0x41400000u;
	MEM32(eax + 0xCu) = 0x3F800000u;
	MEM32(eax + 0x14u) = 0u;
	MEM32(eax + 0x18u) = 0u;
	MEM32(eax + 0x1Cu) = 0x3F800000u;
	MEM32(eax + 0x20u) = 0u;
	MEM32(eax) = 0u;
	MEM32(eax + 0x40u) = 0u;
	return eax;
}

/* The vcLineEffect class destroy: lets go of the object it is linked to (+0x3C), frees its random points
   (+0x40) and the record. */
uint32_t vcLineEffect_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ptr = 0;

	esi = object;
	handle = vcLineEffect_linked_object(esi);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0013F1EEu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	eax = vcLineEffect_points(esi);
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x0013F1FEu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	ptr = esi;
	g_edx = edx;
	x86_call(crt_free, 0x0013F207u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcLineEffect class collect: collects the object it is linked to and hands back the changed bits
   with its. */
uint32_t vcLineEffect_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, edx = 0, handle = 0, list_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	edx = vcLineEffect_linked_object(object);
	list_2 = list;
	handle = edx;
	eax = x86_call(vcObjectCollectChanged_entry, 0x0013F222u, 2, handle, list_2);
	eax |= saved_changed;
	return eax;
}

/* The vcLineEffect size in bytes: 0x44, always. */
uint32_t vcLineEffect_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x44u;
	return eax;
}

/* Frees the point array at field 0x40 of the vcLineEffect and allocates arg1 points of three floats,
   each coordinate produced by vcRandomCosmeticUnit and scaled by field 0x10, recording arg1 in field
   0x14. */
void vcLineEffectInitRandomPoints(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ptr = 0, size = 0;
	uint32_t saved_count = 0, stack = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	stack = handle;
	saved_count = count;
	eax = stack;
	ecx = vcObjectCacheHandle;
	edi = 0u;
	if (eax != ecx)
	{
		if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edx = vcClassByType(eax >> 16);
			ecx = MEM32(edx + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + ecx);
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0x40u);
	if (eax != edi)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x0013F29Du, 1, ptr);
		ignored = g_eax;
		ecx = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x40u) = edi;
		MEM32(esi + 0x14u) = edi;
	}
	ebx = saved_count;
	if ((int32_t)ebx > 0x1F4)
		ebx = 0x1F4u;
	edx_2 = MEM32(esi + 0x10u);
	size = 0xCu;
	count_2 = ebx;
	stack = edx_2;
	MEM32(esi + 0x14u) = ebx;
	g_ecx = ecx;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013F2C9u, 2, count_2, size);
	eax = g_eax;
	ecx = g_ecx;
	edx_2 = g_edx;
	MEM32(esi + 0x40u) = eax;
	if ((int32_t)edi < (int32_t)ebx)
	{
		do
		{
			g_ecx = ecx;
			x86_call(vcRandomCosmeticUnit_entry, 0x0013F2D8u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			MEMF(edi + MEM32(esi + 0x40u)) = (float)x87_round(f0 * x87_float(stack));
			x86_call(vcRandomCosmeticUnit_entry, 0x0013F2E7u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			ecx = MEM32(esi + 0x40u);
			MEMF(ecx + edi + 4u) = (float)x87_round(f0 * x87_float(stack));
			g_ecx = ecx;
			x86_call(vcRandomCosmeticUnit_entry, 0x0013F2F7u, 0);
			ecx = g_ecx;
			f0 = x87_pop();
			edi += 0xCu;
			t1 = ebx;
			ebx = t1 - 1u;
			MEMF(MEM32(esi + 0x40u) + edi - 4u) = (float)x87_round(f0 * x87_float(stack));
		} while (t1 != 1u);
	}
}

/* Releases the object at field 0x3C of the vcLineEffect with vcObjectRelease and stores arg1 there after
   vcObjectAddRef. */
uint32_t vcLineEffectSetLinkedObject(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	eax = handle;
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
	edx = MEM32(esi + 0x3Cu);
	handle = edx;
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0013F363u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	handle = saved_object_handle;
	g_edx = edx;
	x86_call(vcObjectAddRef_entry, 0x0013F36Du, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	MEM32(esi + 0x3Cu) = eax;
	return edx;
}

/* The vcLineEffect class load: loads the object it links to (vcLineEffectSetLinkedObject), reads its six
   settings and the three after them, and makes its random points, as many as the sixth setting (+0x14)
   says (vcLineEffectInitRandomPoints). Hands back 1. */
uint32_t vcLineEffect_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, to = 0;
	uint32_t saved_object = 0, saved_handle = 0;

	saved_handle = handle;
	saved_object = object;
	esi = file;
	file_2 = esi;
	eax = x86_call(vcObjectLoad_entry, 0x0013F38Eu, 1, file_2);
	edi = saved_object;
	to = edi;
	file_2 = esi;
	ebx = eax;
	x86_call(vcFileReadU32_entry, 0x0013F39Bu, 2, file_2, to);
	ignored = g_edx;
	to = edi + 4u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013F3A5u, 2, file_2, to);
	ignored = g_edx;
	to = edi + 8u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013F3AFu, 2, file_2, to);
	ignored = g_edx;
	to = edi + 0xCu;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013F3B9u, 2, file_2, to);
	ignored = g_edx;
	to = edi + 0x10u;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013F3C3u, 2, file_2, to);
	ignored = g_edx;
	ebp = edi + 0x14u;
	to = ebp;
	file_2 = esi;
	x86_call(vcFileReadU32_entry, 0x0013F3CDu, 2, file_2, to);
	ignored = g_edx;
	count_2 = 3u;
	to = edi + 0x18u;
	file_2 = esi;
	x86_call(vcFileReadU32s_entry, 0x0013F3D9u, 3, file_2, to, count_2);
	ignored_2 = g_eax;
	ignored = g_edx;
	esi = saved_handle;
	object_handle = ebx;
	handle = esi;
	edx = vcLineEffectSetLinkedObject(handle, object_handle);
	handle = ebx;
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0013F3EDu, 1, handle);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	edx = g_edx;
	count = MEM32(ebp);
	handle = esi;
	vcLineEffectInitRandomPoints(edx, handle, count);
	eax = 1u;
	return eax;
}

/* The vcLineEffect class reload: reloads the object it is linked to and makes its random points again.
   Hands back 1. */
uint32_t vcLineEffect_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t count = 0, eax = 0, ecx = 0, edx = 0, esi = 0, file_2 = 0, handle_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	ecx = file;
	esi = object;
	handle_2 = vcLineEffect_linked_object(esi);
	file_2 = ecx;
	x86_call(vcObjectReload_entry, 0x0013F423u, 2, file_2, handle_2);
	edx = vcLineEffect_point_count(esi);
	count = edx;
	handle = saved_handle;
	vcLineEffectInitRandomPoints(edx, handle, count);
	eax = 1u;
	return eax;
}

void vcLineEffectDrawTile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffectDrawTile(g_ebp, ARG32(0), ARG32(2), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffectDrawQuads_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffectDrawQuads(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffect_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffect_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffect_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffect_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffect_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffect_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffect_GetSize_entry(void)
{
	g_eax = vcLineEffect_GetSize();
	g_esp += 4u;
}

void vcLineEffectInitRandomPoints_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcLineEffectInitRandomPoints(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffectSetLinkedObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcLineEffectSetLinkedObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffect_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffect_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffect_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLineEffect_Reload(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
