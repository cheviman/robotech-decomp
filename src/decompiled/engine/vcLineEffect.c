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

/* Draws the streaks' vertices once more, shifted by one box width (spread) along the offset handed to
   it: one of the copies that tile the space around the camera. */
uint32_t vcLineEffectDrawTile(uint32_t ebp, uint32_t arg0, uint32_t offset_direction, uint32_t origin, uint32_t first_vertex)
{
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_first_vertex = 0, saved_origin = 0, saved_offset_direction = 0;

	g_esp = g_esp - 0x88u;
	saved_offset_direction = offset_direction;
	saved_origin = origin;
	saved_first_vertex = first_vertex;
	esi = arg0;
	if (MEM32(esi) != 1u)
		Matrix3x3Identity(g_esp + 0x24u, &ignored, &ignored_3);
	else
	{
		Vector3Set(g_esp + 0xCu, 0x3F800000u, 0u, 0u);
		Vector3Cross(g_esp + 0x18u, esi + 0x18u, g_esp + 0xCu);
		OrthonormalBasisBuildFromDirection(g_esp + 0x24u, g_esp + 0x18u, &ignored, &ignored_2, &ebp);
		Matrix3x3Identity(g_esp + 0x24u, &ignored, &ignored_3);
	}
	Vector3AddScaled(g_esp, saved_origin, saved_offset_direction, MEM32(esi + 0x10u));
	Matrix4x4FromRotationAndTranslation(g_esp + 0x48u, g_esp + 0x24u, g_esp);
	TransformSetOrDefault(g_esp + 0x48u);
	if (MEM32(esi) != 2u)
	{
		x86_call(D3DDevice_DrawVertices, 0x0013410Eu, 3, 8u, saved_first_vertex, MEM32(esi + 0x14u) << 3);
		g_esp = g_esp + 0x88u;
		return ebp;
	}
	x86_call(D3DDevice_DrawVertices, 0x001340F0u, 3, 8u, saved_first_vertex, MEM32(esi + 0x14u) << 2);
	g_esp = g_esp + 0x88u;
	return ebp;
}

/* Draws the effect's points as streaks around the camera, along its fall direction (mode 1) or the
   camera's motion. */
void vcLineEffectDrawStreaks(uint32_t esi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t edi = *p_edi;
	bool L_134217 = false;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x70u;
	eax = MEM32(ebp_2 + 0x78u);
	t1 = vcObjectCacheHandle;
	g_esp = g_esp - 0x194u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(ebp_2 + 0xCu) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(ebp_2 + 0xCu) = eax;
		}
		esi_2 = MEM32(ebp_2 + 0xCu);
	}
	else
	{
		esi_2 = vcObjectCacheData;
		MEM32(ebp_2 + 0xCu) = esi_2;
	}
	if (MEM32(esi_2) == 1u)
	{
		g_esp = g_esp - 0xCu;
		MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(esi_2 + 0x20u) * FLOAT_AT(esi_2 + 4u));
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(esi_2 + 0x1Cu) * FLOAT_AT(esi_2 + 4u));
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(esi_2 + 0x18u) * FLOAT_AT(esi_2 + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x3Cu;
		Vector3Set(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
		edi_2 = MEM32(ebp_2 + 0x7Cu);
		g_esp = g_esp + 0x10u;
		L_134217 = true;
	}
	if (!L_134217)
	{
		edi_2 = MEM32(ebp_2 + 0x7Cu);
		ebx_2 = esi_2 + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x3Cu;
		Vector3Subtract(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		g_esp = g_esp + 8u;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(esi_2 + 4u) * 0.083333336f);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x3Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x3Cu;
		Vector3Scale(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		Vector3Copy(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x24u;
		Vector3Copy(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		Vector3Distance(MEM32(g_esp), MEM32(g_esp + 4u), &eax, &ecx, &f0);
		t2 = 1e+02;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		g_esp = g_esp + 0x24u;
	}
	if (L_134217 || !(f0 > t2))
	{
		ebx_2 = edi_2 + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x60u;
		MatrixGetColumnX(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x54u;
		MatrixGetColumnY(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x10u;
		MatrixGetColumnZ(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2 + 8u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x54u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x54u;
		Vector3Scale(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(esi_2 + 8u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x60u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x60u;
		Vector3Scale(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		ecx = MEM32(esi_2 + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x78u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx << 3;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 2u;
		eax = VertexBufferLockSpace(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		MEM32(ebp_2 - 0x18u) = eax;
		eax = MEM32(esi_2 + 0x14u);
		MEM32(ebp_2 - 0x10u) = 0u;
		g_esp = g_esp + 0x3Cu;
		if ((int32_t)eax > 0)
		{
			MEM32(ebp_2 - 0x5Cu) = ebp_2 + 0x54u;
			MEM32(ebp_2 - 0x54u) = ebp_2 + 0x54u;
			MEM32(ebp_2 - 0x64u) = ebp_2 + 0x54u;
			MEM32(ebp_2 - 0x48u) = ebp_2 + 0x24u;
			MEM32(ebp_2 - 0x50u) = ebp_2 + 0x54u;
			MEM32(ebp_2 - 0x58u) = ebp_2 + 0x24u;
			MEM32(ebp_2 - 0x60u) = ebp_2 + 0x60u;
			MEM32(ebp_2 - 0x4Cu) = ebp_2 + 0x60u;
			MEM32(ebp_2 - 0x44u) = ebp_2 + 0x60u;
			MEM32(ebp_2 - 0x1Cu) = ebp_2 + 0x24u;
			edi_2 = 0u;
			MEM32(ebp_2 - 0x14u) = ebp_2 + 0x60u;
			MEM32(ebp_2 - 0xCu) = ebp_2 + 0x24u;
			MEM32(ebp_2 + 0x20u) = 0xC0u;
			MEM32(ebp_2 + 0x1Cu) = ebp_2 - 0x124u;
			MEM32(ebp_2 + 8u) = 0u;
			for (;;)
			{
				ecx = MEM32(esi_2 + 0x40u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x40C00000u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x3Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx + edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x24u;
				Vector3AddScaled(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
				ecx = MEM32(esi_2 + 0x40u) + edi_2;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0x124u;
				MEM32(ebp_2 + 4u) = ecx;
				ebx_2 = MEM32(ebp_2 + 4u);
				ecx = MEM32(ebp_2 - 0x5Cu);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t3;
				MEM32(ebp_2 - 0x118u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0x114u) = 0u;
				MEM32(ebp_2 - 0x110u) = 0u;
				ecx = MEM32(esi_2 + 0x40u) + edi_2;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0x10Cu;
				MEM32(ebp_2 + 4u) = ecx;
				ebx_2 = MEM32(ebp_2 + 4u);
				ecx = MEM32(ebp_2 - 0x54u);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t4;
				MEM32(ebp_2 - 0x100u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0xFCu) = 0u;
				MEM32(ebp_2 - 0xF8u) = 0x3F800000u;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0xF4u;
				ebx_2 = MEM32(ebp_2 - 0x48u);
				ecx = MEM32(ebp_2 - 0x64u);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t5 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				MEM32(ebp_2 - 0xE8u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0xE4u) = 0x3F800000u;
				MEM32(ebp_2 - 0xE0u) = 0x3F800000u;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0xDCu;
				ebx_2 = MEM32(ebp_2 - 0x58u);
				ecx = MEM32(ebp_2 - 0x50u);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t6 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				MEM32(ebp_2 - 0xD0u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0xCCu) = 0x3F800000u;
				MEM32(ebp_2 - 0xC8u) = 0u;
				ecx = MEM32(esi_2 + 0x40u) + edi_2;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0xC4u;
				MEM32(ebp_2 + 4u) = ecx;
				ebx_2 = MEM32(ebp_2 + 4u);
				ecx = MEM32(ebp_2 - 0x60u);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t7 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				MEM32(ebp_2 - 0xB8u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0xB4u) = 0u;
				MEM32(ebp_2 - 0xB0u) = 0u;
				ecx = MEM32(esi_2 + 0x40u) + edi_2;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0xACu;
				MEM32(ebp_2 + 4u) = ecx;
				ebx_2 = MEM32(ebp_2 + 4u);
				ecx = MEM32(ebp_2 - 0x4Cu);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t8 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t8;
				MEM32(ebp_2 - 0xA0u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0x9Cu) = 0u;
				MEM32(ebp_2 - 0x98u) = 0x3F800000u;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0x94u;
				ebx_2 = MEM32(ebp_2 - 0x1Cu);
				ecx = MEM32(ebp_2 - 0x44u);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t9 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t9;
				MEM32(ebp_2 - 0x88u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0x84u) = 0x3F800000u;
				MEM32(ebp_2 - 0x80u) = 0x3F800000u;
				MEM32(ebp_2 + 0x6Cu) = ebp_2 - 0x7Cu;
				ebx_2 = MEM32(ebp_2 - 0xCu);
				ecx = MEM32(ebp_2 - 0x14u);
				eax = MEM32(ebp_2 + 0x6Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t10 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t10;
				MEM32(ebp_2 - 0x70u) = 0xFFFFFFFFu;
				MEM32(ebp_2 - 0x6Cu) = 0x3F800000u;
				MEM32(ebp_2 - 0x68u) = 0u;
				g_esp = g_esp + 0x10u;
				x86_rep_movs32(MEM32(ebp_2 - 0x18u), MEM32(ebp_2 + 0x1Cu), MEM32(ebp_2 + 0x20u) >> 2);
				eax = MEM32(ebp_2 - 0x10u) + 1u;
				edx = MEM32(ebp_2 + 8u) + 0xCu;
				MEM32(ebp_2 - 0x18u) = MEM32(ebp_2 - 0x18u) + 0xC0u;
				MEM32(ebp_2 - 0x10u) = eax;
				MEM32(ebp_2 + 8u) = edx;
				edx = MEM32(ebp_2 + 0xCu);
				esi_2 = edx;
				if ((int32_t)MEM32(edx + 0x14u) <= (int32_t)eax)
					break;
				edi_2 = MEM32(ebp_2 + 8u);
			}
			edi_2 = MEM32(ebp_2 + 0x7Cu);
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 2u;
		DoNothing();
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 8u;
		Vector3Copy(MEM32(g_esp), MEM32(g_esp + 4u));
		ebx_2 = edi_2 - (ebp_2 + 0x48u);
		MEM32(ebp_2 - 0x10u) = 0u;
		MEM32(ebp_2 + 8u) = esi_2 + 0x18u;
		MEM32(ebp_2 + 0x1Cu) = ebp_2 - 8u - edi_2;
		MEM32(ebp_2 + 0x20u) = ebx_2;
		g_esp = g_esp + 0xCu;
		for (;;)
		{
			edi_2 = x87_ftol(FLOAT_AT(esi_2 + 0x10u));
			ecx = ebp_2 + (ebx_2 + MEM32(ebp_2 - 0x10u) * 4u) + 0x48u;
			f0_2 = FLOAT_AT(ecx + MEM32(ebp_2 + 0x1Cu));
			MEM32(ebp_2 - 0x14u) = ecx;
			ebx_2 = (int32_t)(edi_2 - ((int32_t)edi_2 >> 31)) >> 1;
			ecx = x87_ftol(f0_2) - ebx_2;
			eax = ecx;
			if ((int32_t)ecx <= 0)
			{
				eax = 0u - eax;
				ecx += x86_srem64((uint32_t)((int32_t)eax >> 31), eax, edi_2) - edi_2;
			}
			else
				ecx -= x86_srem64((uint32_t)((int32_t)eax >> 31), eax, edi_2);
			edi_2 = MEM32(ebp_2 - 0x10u);
			MEM32(ebp_2 - 0xCu) = ebx_2 + ecx;
			ebx_2 = 1u;
			MEMF(ebp_2 + edi_2 * 4u + 0x48u) = (float)(double)(int32_t)MEM32(ebp_2 - 0xCu);
			if (MEM32(esi_2) == 1u)
			{
				f0_2 = (double)(int32_t)vcGameTime;
				if ((int32_t)vcGameTime < 0)
					f0_2 = x87_round(f0_2 + 4.2949673e+09f);
				f0_2 = x87_CIfmod(0x13464Fu, x87_round(x87_round(x87_round(f0_2 * FLOAT_AT(esi_2 + 0xCu)) * FLOAT_AT(MEM32(ebp_2 + 8u))) * 0.001f), 1.0);
				MEMF(ebp_2 + edi_2 * 4u + 0x48u) = (float)f0_2;
				MEMF(ebp_2 + edi_2 * 4u + 0x48u) = (float)x87_round(FLOAT_AT(MEM32(ebp_2 - 0x14u)) - x87_round(f0_2 * FLOAT_AT(esi_2 + 0x10u)));
			}
			ecx = MEM32(ebp_2 + 8u) + 4u;
			edi_2++;
			MEM32(ebp_2 - 0x10u) = edi_2;
			MEM32(ebp_2 + 8u) = ecx;
			if ((int32_t)edi_2 >= 3)
				break;
			ebx_2 = MEM32(ebp_2 + 0x20u);
		}
		ecx = MEM32(ebp_2 + 0x7Cu);
		edi_2 = 0u;
		MEM32(ebp_2 - 0x3Cu) = 0u;
		eax = MEM32(esi_2 + 0x3Cu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x40u;
		MEM32(ebp_2 - 0x40u) = eax;
		RenderMaterialBind(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_2, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		LightEnableFromObjectLists(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 2u;
		VertexBufferSetStream(MEM32(g_esp));
		g_esp = g_esp + 0x18u;
		if (vcRenderStates(147) != edi_2)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			vcRenderStates(147) = edi_2;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x001346B4u, 0);
			g_esp = g_esp + 4u;
		}
		ecx = vcRenderStates(138);
		f0_2 = x87_round(FLOAT_AT(esi_2 + 0x10u) * 0.5);
		edx = vcRenderStates(94);
		MEM32(ebp_2 + 0x1Cu) = MEM32(esi_2 + 0x10u);
		eax = vcRenderStateStackTop;
		MEMF(ebp_2 + 0x20u) = (float)f0_2;
		RenderStateSave_state(RenderStateStack(eax + 1)) = 0x8Au;
		eax++;
		RenderStateSave_value(RenderStateStack(eax)) = ecx;
		eax++;
		RenderStateSave_state(RenderStateStack(eax)) = 0x5Eu;
		RenderStateSave_value(RenderStateStack(eax)) = edx;
		edx = vcRenderStates(95);
		eax++;
		RenderStateSave_state(RenderStateStack(eax)) = 0x5Fu;
		RenderStateSave_value(RenderStateStack(eax)) = edx;
		edx = vcRenderStates(92);
		eax++;
		RenderStateSave_state(RenderStateStack(eax)) = 0x5Cu;
		vcRenderStateStackTop = eax;
		RenderStateSave_value(RenderStateStack(eax)) = edx;
		if (ecx != edi_2)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			vcRenderStates(138) = edi_2;
			x86_call(D3DDevice_SetRenderState_FogColor, 0x00134744u, 0);
			g_esp = g_esp + 4u;
		}
		eax = MEM32(ebp_2 + 0x20u);
		ecx = 0x2000u;
		if (eax != vcRenderStates(94))
		{
			edx = D3D__DirtyFlags | ecx;
			vcRenderStates(94) = eax;
			D3D__DirtyFlags = edx;
			D3D__RenderState(94) = eax;
		}
		eax = MEM32(ebp_2 + 0x1Cu);
		if (eax != vcRenderStates(95))
		{
			edx = D3D__DirtyFlags | ecx;
			vcRenderStates(95) = eax;
			D3D__DirtyFlags = edx;
			D3D__RenderState(95) = eax;
		}
		if (vcRenderStates(92) != ebx_2)
		{
			eax = D3D__DirtyFlags | ecx;
			vcRenderStates(92) = ebx_2;
			D3D__DirtyFlags = eax;
			D3D__RenderState(92) = ebx_2;
		}
		MEM32(ebp_2 + 0x20u) = ebp_2 + 0x30u;
		MEM32(ebp_2 + 0x1Cu) = ebp_2 + 0x10u;
		MEM32(ebp_2 - 0xCu) = ebp_2 + 0x30u;
		edi_2 = RibbonTrailCubeDirections_VA;
		do
		{
			ecx = MEM32(edi_2 + 4u);
			edx = MEM32(edi_2 + 8u);
			MEM32(ebp_2 + 0x30u) = MEM32(edi_2);
			MEM32(ebp_2 + 0x34u) = ecx;
			MEM32(ebp_2 + 0x38u) = edx;
			ebx_2 = MEM32(ebp_2 + 0x20u);
			t11 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
			f0_2 = x87_round(t11 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
			if (!(0.0f >= f0_2))
			{
				f0_2 = x87_round(sqrt(f0_2));
				f1 = x87_round(1.0 / f0_2);
				f3 = f1;
				t12 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
				t13 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
				t14 = x87_round(f3 * FLOAT_AT(ebx_2));
				MEMF(ebx_2 + 8u) = (float)t12;
				MEMF(ebx_2 + 4u) = (float)t13;
				MEMF(ebx_2) = (float)t14;
				MEMF(ebp_2 - 0x1Cu) = (float)f0_2;
			}
			else
				MEMF(ebp_2 - 0x1Cu) = (float)f0_2;
			ebx_2 = MEM32(ebp_2 - 0xCu);
			ecx = MEM32(ebp_2 + 0x1Cu);
			t15 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(ebp_2 - 0x14u) = (float)x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			if (FLOAT_AT(ebp_2 - 0x14u) > -0.0001f)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(ebp_2 + 0x78u);
				eax = MEM32(ebp_2 + 0x7Cu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x48u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x3Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				ebp_2 = vcLineEffectDrawTile(ebp_2, MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp + 0x18u;
			}
			edi_2 += 0xCu;
		} while ((int32_t)edi_2 < 0x1BADEC);
		ecx = vcRenderStates(147);
		eax = 0x901u;
		if (ecx != 0x901u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			vcRenderStates(147) = eax;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x0013489Du, 0);
			ecx = g_ecx;
			g_esp = g_esp + 4u;
		}
		vcRenderRestoreStateStacks(&eax, &ecx, &ignored_3);
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2 + 0x70u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_edi = edi_2;
}

/* Draws the effect's points as quads that face the camera, tiled in a box around it. */
void vcLineEffectDrawQuads(uint32_t esi, uint32_t handle, uint32_t view, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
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
	MatrixGetColumnX(MEM32(g_esp), MEM32(g_esp + 4u));
	eax = g_esp + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MatrixGetColumnY(MEM32(g_esp), MEM32(g_esp + 4u));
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
	RenderMaterialBind(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_2, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	LightEnableFromObjectLists(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
	g_esp = g_esp + 0x14u;
	if (vcRenderStates(147) != ebx_2)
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
		vcRenderStates(59) = edx;
		g_ecx = 0x40304u;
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
	TransformSetOrDefault(MEM32(g_esp));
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
	eax = VertexBufferLockSpace(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
	VertexBufferSetStream(MEM32(g_esp));
	ecx = MEM32(g_esp + 0x14u);
	g_esp = g_esp + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(esi_2 + 0x14u) << 2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	x86_call(D3DDevice_DrawVertices, 0x00134E2Du, 0);
	ecx = vcRenderStates(147);
	eax = 0x901u;
	g_esp = g_esp + 0xCu;
	if (ecx != 0x901u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00134E47u, 0);
		eax = g_eax;
		ecx = g_ecx;
		g_esp = g_esp + 4u;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_edi = edi_2;
}

/* Draws a line effect: quads when its mode is 2, else streaks. */
void vcLineEffectDraw(uint32_t esi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t eax = 0, edx = 0, ignored = 0;
	uint32_t stack = 0;

	stack = arg0;
	eax = stack;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			*p_ecx = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			*p_ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = *p_ecx;
		}
	}
	else
		*p_ecx = vcObjectCacheData;
	if (eax == 0u)
	{
		return;
	}
	stack = eax;
	if (MEM32(*p_ecx) == 2u)
	{
		vcLineEffectDrawQuads(esi, stack, arg1, &ignored, p_ecx, p_ebx, p_ebp, p_edi);
		return;
	}
	vcLineEffectDrawStreaks(esi, stack, arg1, arg2, arg3, arg4, &ignored, p_ecx, p_ebx, p_ebp, p_edi);
}

/* The vcLineEffect class create: a record of 0x44 bytes with its settings at their starts (+4 12.0, +8
   0.5, +0xC 1.0, +0x10 1000.0, +0x1C 1.0) and no object linked and no random points. */
uint32_t vcLineEffect_Create(uint32_t edx)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013F1A9u, 2, 1u, 0x44u);
	eax = g_eax;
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
	uint32_t eax = 0, points = 0, vc_line_effect = 0;

	vc_line_effect = object;
	vcObjectRelease(vcLineEffect_linked_object(vc_line_effect));
	points = vcLineEffect_points(vc_line_effect);
	if (points != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0013F1FEu, 1, points);
		edx = g_edx;
	}
	g_edx = edx;
	x86_call(crt_free, 0x0013F207u, 1, vc_line_effect);
	eax = g_eax;
	return eax;
}

/* The vcLineEffect class collect: collects the object it is linked to and hands back the changed bits
   with its. */
uint32_t vcLineEffect_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, linked_object = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	linked_object = vcLineEffect_linked_object(object);
	eax = vcObjectCollectChanged(linked_object, list);
	eax |= saved_changed;
	return eax;
}

/* The vcLineEffect size in bytes: 0x44, always. */
uint32_t vcLineEffect_GetSize(void)
{
	return 0x44u;
}

/* Makes a line effect's random points anew (point_count, at most 500), each coordinate from 0 to its
   spread. */
void vcLineEffectInitRandomPoints(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0;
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
		g_edx = edx;
		x86_call(crt_free, 0x0013F29Du, 1, eax);
		ecx = g_ecx;
		MEM32(esi + 0x40u) = edi;
		MEM32(esi + 0x14u) = edi;
	}
	ebx = saved_count;
	if ((int32_t)ebx > 0x1F4)
		ebx = 0x1F4u;
	edx_2 = MEM32(esi + 0x10u);
	stack = edx_2;
	MEM32(esi + 0x14u) = ebx;
	g_ecx = ecx;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013F2C9u, 2, ebx, 0xCu);
	eax = g_eax;
	ecx = g_ecx;
	MEM32(esi + 0x40u) = eax;
	if ((int32_t)edi < (int32_t)ebx)
	{
		do
		{
			f0 = vcRandomCosmeticUnit();
			MEMF(edi + MEM32(esi + 0x40u)) = (float)x87_round(f0 * x87_float(stack));
			f0 = vcRandomCosmeticUnit();
			ecx = MEM32(esi + 0x40u);
			MEMF(ecx + edi + 4u) = (float)x87_round(f0 * x87_float(stack));
			f0 = vcRandomCosmeticUnit();
			edi += 0xCu;
			t1 = ebx;
			ebx = t1 - 1u;
			MEMF(MEM32(esi + 0x40u) + edi - 4u) = (float)x87_round(f0 * x87_float(stack));
		} while (t1 != 1u);
	}
}

/* Sets the material a line effect draws with (vcLineEffect.linked_object), moving the references. */
uint32_t vcLineEffectSetMaterial(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, edx = 0, esi = 0;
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
	vcObjectRelease(edx);
	eax = vcObjectAddRef(saved_object_handle);
	MEM32(esi + 0x3Cu) = eax;
	return edx;
}

/* The vcLineEffect class load: loads the object it links to (vcLineEffectSetMaterial), reads its six
   settings and the three after them, and makes its random points, as many as the sixth setting (+0x14)
   says (vcLineEffectInitRandomPoints). Hands back 1. */
uint32_t vcLineEffect_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_object = 0, saved_handle = 0;

	saved_handle = handle;
	saved_object = object;
	esi = file;
	eax = vcObjectLoad(esi);
	edi = saved_object;
	ebx = eax;
	vcFileReadU32(esi, edi);
	vcFileReadU32(esi, edi + 4u);
	vcFileReadU32(esi, edi + 8u);
	vcFileReadU32(esi, edi + 0xCu);
	vcFileReadU32(esi, edi + 0x10u);
	ebp = edi + 0x14u;
	vcFileReadU32(esi, ebp);
	vcFileReadU32s(esi, edi + 0x18u, 3u);
	esi = saved_handle;
	edx = vcLineEffectSetMaterial(esi, ebx);
	vcObjectRelease(ebx);
	vcLineEffectInitRandomPoints(edx, esi, MEM32(ebp));
	return 1u;
}

/* The vcLineEffect class reload: reloads the object it is linked to and makes its random points again.
   Hands back 1. */
uint32_t vcLineEffect_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t ecx = 0, point_count = 0, vc_line_effect = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	ecx = file;
	vc_line_effect = object;
	vcObjectReload(ecx, vcLineEffect_linked_object(vc_line_effect));
	point_count = vcLineEffect_point_count(vc_line_effect);
	vcLineEffectInitRandomPoints(point_count, saved_handle, point_count);
	return 1u;
}

void vcLineEffectDrawTile_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = vcLineEffectDrawTile(g_ebp, ARG32(0), ARG32(2), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffectDrawStreaks_entry(void)
{
	uint32_t esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	vcLineEffectDrawStreaks(g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ecx_out, &ebx_out, &ebp_out, &edi_out);
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void vcLineEffectDrawQuads_entry(void)
{
	uint32_t esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	vcLineEffectDrawQuads(g_esi, ARG32(0), ARG32(1), &eax_out, &ecx_out, &ebx_out, &ebp_out, &edi_out);
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void vcLineEffectDraw_entry(void)
{
	uint32_t esi_kept = g_esi;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	vcLineEffectDraw(g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &ecx_out, &ebx_out, &ebp_out, &edi_out);
	g_esi = esi_kept;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_edi = edi_out;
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

void vcLineEffectSetMaterial_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcLineEffectSetMaterial(ARG32(0), ARG32(1));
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
