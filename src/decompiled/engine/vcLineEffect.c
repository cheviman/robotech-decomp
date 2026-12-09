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
void vcLineEffectDrawTile(uint32_t arg0, uint32_t offset_direction, uint32_t origin, uint32_t first_vertex)
{
	uint32_t esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_offset_direction = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	saved_offset_direction = offset_direction;
	esi = arg0;
	if (MEM32(esi) != 1u)
		Matrix3x3Identity(frame + 0x24u, &ignored, &ignored_3);
	else
	{
		Vector3Set(frame + 0xCu, 0x3F800000u, 0u, 0u);
		Vector3Cross(frame + 0x18u, esi + 0x18u, frame + 0xCu);
		OrthonormalBasisBuildFromDirection(frame + 0x24u, frame + 0x18u, &ignored, &ignored_2);
		Matrix3x3Identity(frame + 0x24u, &ignored, &ignored_3);
	}
	Vector3AddScaled(frame, origin, saved_offset_direction, MEM32(esi + 0x10u));
	Matrix4x4FromRotationAndTranslation(frame + 0x48u, frame + 0x24u, frame);
	TransformSetOrDefault(frame + 0x48u);
	if (MEM32(esi) != 2u)
	{
		x86_call(D3DDevice_DrawVertices, 0x0013410Eu, 3, 8u, first_vertex, MEM32(esi + 0x14u) << 3);
		g_esp = g_esp + 0x88u;
		return;
	}
	x86_call(D3DDevice_DrawVertices, 0x001340F0u, 3, 8u, first_vertex, MEM32(esi + 0x14u) << 2);
	g_esp = g_esp + 0x88u;
}

/* Draws the effect's points as streaks around the camera, along its fall direction (mode 1) or the
   camera's motion. */
void vcLineEffectDrawStreaks(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	g_esp = g_esp - 0x1B0u;
	frame = g_esp;
	MEM32(frame + 0x19Cu) = arg0;
	MEM32(frame + 0x1A0u) = arg1;
	MEM32(frame + 0x1A4u) = arg2;
	MEM32(frame + 0x1A8u) = arg3;
	MEM32(frame + 0x1ACu) = arg4;
	eax = MEM32(frame + 0x19Cu);
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x130u) = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(frame + 0x130u) = eax;
		}
		esi = MEM32(frame + 0x130u);
	}
	else
	{
		esi = vcObjectCacheData;
		MEM32(frame + 0x130u) = esi;
	}
	if (MEM32(esi) != 1u)
	{
		edi = MEM32(frame + 0x1A0u);
		ebx = esi + 0x30u;
		Vector3Subtract(frame + 0x160u, edi, ebx);
		Vector3Scale(frame + 0x160u, frame + 0x160u, float_to_bits((float)x87_round(FLOAT_AT(esi + 4u) * 0.083333336f)));
		Vector3Copy(ebx, esi + 0x24u);
		Vector3Copy(esi + 0x24u, edi);
		Vector3Distance(ebx, esi + 0x24u, &eax, &ecx, &f0);
		t1 = 1e+02;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 > t1)
		{
			g_esp = g_esp + 0x1B0u;
			*p_eax = eax;
			*p_ecx = ecx;
			return;
		}
	}
	else
	{
		Vector3Set(frame + 0x160u, float_to_bits((float)x87_round(FLOAT_AT(esi + 0x18u) * FLOAT_AT(esi + 4u))), float_to_bits((float)x87_round(FLOAT_AT(esi + 0x1Cu) * FLOAT_AT(esi + 4u))), float_to_bits((float)x87_round(FLOAT_AT(esi + 0x20u) * FLOAT_AT(esi + 4u))));
		edi = MEM32(frame + 0x1A0u);
	}
	ebx = edi + 0xCu;
	MatrixGetColumnX(frame + 0x184u, ebx);
	MatrixGetColumnY(frame + 0x178u, ebx);
	MatrixGetColumnZ(frame + 0x134u, ebx);
	Vector3Scale(frame + 0x178u, frame + 0x178u, MEM32(esi + 8u));
	Vector3Scale(frame + 0x184u, frame + 0x184u, MEM32(esi + 8u));
	eax = VertexBufferLockSpace(2u, MEM32(esi + 0x14u) << 3, frame + 0x19Cu);
	MEM32(frame + 0x10Cu) = eax;
	eax = MEM32(esi + 0x14u);
	MEM32(frame + 0x114u) = 0u;
	if ((int32_t)eax > 0)
	{
		MEM32(frame + 0xC8u) = frame + 0x178u;
		MEM32(frame + 0xD0u) = frame + 0x178u;
		MEM32(frame + 0xC0u) = frame + 0x178u;
		MEM32(frame + 0xDCu) = frame + 0x148u;
		MEM32(frame + 0xD4u) = frame + 0x178u;
		MEM32(frame + 0xCCu) = frame + 0x148u;
		MEM32(frame + 0xC4u) = frame + 0x184u;
		MEM32(frame + 0xD8u) = frame + 0x184u;
		MEM32(frame + 0xE0u) = frame + 0x184u;
		MEM32(frame + 0x108u) = frame + 0x148u;
		edi = 0u;
		MEM32(frame + 0x110u) = frame + 0x184u;
		MEM32(frame + 0x118u) = frame + 0x148u;
		MEM32(frame + 0x144u) = 0xC0u;
		MEM32(frame + 0x140u) = frame;
		MEM32(frame + 0x12Cu) = 0u;
		for (;;)
		{
			Vector3AddScaled(frame + 0x148u, MEM32(esi + 0x40u) + edi, frame + 0x160u, 0x40C00000u);
			ecx = MEM32(esi + 0x40u) + edi;
			MEM32(frame + 0x190u) = frame;
			MEM32(frame + 0x128u) = ecx;
			ebx = MEM32(frame + 0x128u);
			ecx = MEM32(frame + 0xC8u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			MEM32(frame + 0xCu) = 0xFFFFFFFFu;
			MEM32(frame + 0x10u) = 0u;
			MEM32(frame + 0x14u) = 0u;
			ecx = MEM32(esi + 0x40u) + edi;
			MEM32(frame + 0x190u) = frame + 0x18u;
			MEM32(frame + 0x128u) = ecx;
			ebx = MEM32(frame + 0x128u);
			ecx = MEM32(frame + 0xD0u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
			MEM32(frame + 0x24u) = 0xFFFFFFFFu;
			MEM32(frame + 0x28u) = 0u;
			MEM32(frame + 0x2Cu) = 0x3F800000u;
			MEM32(frame + 0x190u) = frame + 0x30u;
			ebx = MEM32(frame + 0xDCu);
			ecx = MEM32(frame + 0xC0u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			MEM32(frame + 0x3Cu) = 0xFFFFFFFFu;
			MEM32(frame + 0x40u) = 0x3F800000u;
			MEM32(frame + 0x44u) = 0x3F800000u;
			MEM32(frame + 0x190u) = frame + 0x48u;
			ebx = MEM32(frame + 0xCCu);
			ecx = MEM32(frame + 0xD4u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			MEM32(frame + 0x54u) = 0xFFFFFFFFu;
			MEM32(frame + 0x58u) = 0x3F800000u;
			MEM32(frame + 0x5Cu) = 0u;
			ecx = MEM32(esi + 0x40u) + edi;
			MEM32(frame + 0x190u) = frame + 0x60u;
			MEM32(frame + 0x128u) = ecx;
			ebx = MEM32(frame + 0x128u);
			ecx = MEM32(frame + 0xC4u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			MEM32(frame + 0x6Cu) = 0xFFFFFFFFu;
			MEM32(frame + 0x70u) = 0u;
			MEM32(frame + 0x74u) = 0u;
			ecx = MEM32(esi + 0x40u) + edi;
			MEM32(frame + 0x190u) = frame + 0x78u;
			MEM32(frame + 0x128u) = ecx;
			ebx = MEM32(frame + 0x128u);
			ecx = MEM32(frame + 0xD8u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t7;
			MEM32(frame + 0x84u) = 0xFFFFFFFFu;
			MEM32(frame + 0x88u) = 0u;
			MEM32(frame + 0x8Cu) = 0x3F800000u;
			MEM32(frame + 0x190u) = frame + 0x90u;
			ebx = MEM32(frame + 0x108u);
			ecx = MEM32(frame + 0xE0u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t8;
			MEM32(frame + 0x9Cu) = 0xFFFFFFFFu;
			MEM32(frame + 0xA0u) = 0x3F800000u;
			MEM32(frame + 0xA4u) = 0x3F800000u;
			MEM32(frame + 0x190u) = frame + 0xA8u;
			ebx = MEM32(frame + 0x118u);
			ecx = MEM32(frame + 0x110u);
			eax = MEM32(frame + 0x190u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t9 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t9;
			MEM32(frame + 0xB4u) = 0xFFFFFFFFu;
			MEM32(frame + 0xB8u) = 0x3F800000u;
			MEM32(frame + 0xBCu) = 0u;
			x86_rep_movs32(MEM32(frame + 0x10Cu), MEM32(frame + 0x140u), MEM32(frame + 0x144u) >> 2);
			eax = MEM32(frame + 0x114u) + 1u;
			edx = MEM32(frame + 0x12Cu) + 0xCu;
			MEM32(frame + 0x10Cu) = MEM32(frame + 0x10Cu) + 0xC0u;
			MEM32(frame + 0x114u) = eax;
			MEM32(frame + 0x12Cu) = edx;
			edx = MEM32(frame + 0x130u);
			esi = edx;
			if ((int32_t)MEM32(edx + 0x14u) <= (int32_t)eax)
				break;
			edi = MEM32(frame + 0x12Cu);
		}
		edi = MEM32(frame + 0x1A0u);
	}
	DoNothing();
	Vector3Copy(frame + 0x11Cu, edi);
	ebx = edi - (frame + 0x16Cu);
	MEM32(frame + 0x114u) = 0u;
	MEM32(frame + 0x12Cu) = esi + 0x18u;
	MEM32(frame + 0x140u) = frame + 0x11Cu - edi;
	MEM32(frame + 0x144u) = ebx;
	for (;;)
	{
		edi = x87_ftol(FLOAT_AT(esi + 0x10u));
		ecx = frame + 0x16Cu + (ebx + MEM32(frame + 0x114u) * 4u);
		f0_2 = FLOAT_AT(ecx + MEM32(frame + 0x140u));
		MEM32(frame + 0x110u) = ecx;
		ebx = (int32_t)(edi - ((int32_t)edi >> 31)) >> 1;
		ecx = x87_ftol(f0_2) - ebx;
		eax = ecx;
		if ((int32_t)ecx <= 0)
		{
			eax = 0u - eax;
			ecx += x86_srem64((uint32_t)((int32_t)eax >> 31), eax, edi) - edi;
		}
		else
			ecx -= x86_srem64((uint32_t)((int32_t)eax >> 31), eax, edi);
		edi = MEM32(frame + 0x114u);
		MEM32(frame + 0x118u) = ebx + ecx;
		ebx = 1u;
		MEMF(frame + 0x16Cu + edi * 4u) = (float)(double)(int32_t)MEM32(frame + 0x118u);
		if (MEM32(esi) == 1u)
		{
			f0_2 = (double)(int32_t)vcGameTime;
			if ((int32_t)vcGameTime < 0)
				f0_2 = x87_round(f0_2 + 4.2949673e+09f);
			f0_2 = x87_CIfmod(0x13464Fu, x87_round(x87_round(x87_round(f0_2 * FLOAT_AT(esi + 0xCu)) * FLOAT_AT(MEM32(frame + 0x12Cu))) * 0.001f), 1.0);
			MEMF(frame + 0x16Cu + edi * 4u) = (float)f0_2;
			MEMF(frame + 0x16Cu + edi * 4u) = (float)x87_round(FLOAT_AT(MEM32(frame + 0x110u)) - x87_round(f0_2 * FLOAT_AT(esi + 0x10u)));
		}
		ecx = MEM32(frame + 0x12Cu) + 4u;
		edi++;
		MEM32(frame + 0x114u) = edi;
		MEM32(frame + 0x12Cu) = ecx;
		if ((int32_t)edi >= 3)
			break;
		ebx = MEM32(frame + 0x144u);
	}
	ecx = MEM32(frame + 0x1A0u);
	edi = 0u;
	MEM32(frame + 0xE8u) = 0u;
	MEM32(frame + 0xE4u) = MEM32(esi + 0x3Cu);
	RenderMaterialBind(frame + 0xE4u, ecx, &ignored_2, &ignored);
	LightEnableFromObjectLists(0u, 0u, 0u);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = edi;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001346B4u, 1, edi);
	}
	ecx = vcRenderStates(138);
	f0_2 = x87_round(FLOAT_AT(esi + 0x10u) * 0.5);
	edx = vcRenderStates(94);
	MEM32(frame + 0x140u) = MEM32(esi + 0x10u);
	eax = vcRenderStateStackTop;
	MEMF(frame + 0x144u) = (float)f0_2;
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
	if (ecx != edi)
	{
		vcRenderStates(138) = edi;
		x86_call(D3DDevice_SetRenderState_FogColor, 0x00134744u, 1, edi);
	}
	eax = MEM32(frame + 0x144u);
	ecx = 0x2000u;
	if (eax != vcRenderStates(94))
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderStates(94) = eax;
		D3D__DirtyFlags = edx;
		D3D__RenderState(94) = eax;
	}
	eax = MEM32(frame + 0x140u);
	if (eax != vcRenderStates(95))
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderStates(95) = eax;
		D3D__DirtyFlags = edx;
		D3D__RenderState(95) = eax;
	}
	if (vcRenderStates(92) != ebx)
	{
		eax = D3D__DirtyFlags | ecx;
		vcRenderStates(92) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(92) = ebx;
	}
	MEM32(frame + 0x144u) = frame + 0x154u;
	MEM32(frame + 0x140u) = frame + 0x134u;
	MEM32(frame + 0x118u) = frame + 0x154u;
	edi = RibbonTrailCubeDirections_VA;
	do
	{
		ecx = MEM32(edi + 4u);
		edx = MEM32(edi + 8u);
		MEM32(frame + 0x154u) = MEM32(edi);
		MEM32(frame + 0x158u) = ecx;
		MEM32(frame + 0x15Cu) = edx;
		ebx = MEM32(frame + 0x144u);
		t10 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		f0_2 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
		if (!(0.0f >= f0_2))
		{
			f0_2 = x87_round(sqrt(f0_2));
			f1 = x87_round(1.0 / f0_2);
			f3 = f1;
			t11 = x87_round(FLOAT_AT(ebx + 8u) * f3);
			t12 = x87_round(FLOAT_AT(ebx + 4u) * f1);
			t13 = x87_round(f3 * FLOAT_AT(ebx));
			MEMF(ebx + 8u) = (float)t11;
			MEMF(ebx + 4u) = (float)t12;
			MEMF(ebx) = (float)t13;
			MEMF(frame + 0x108u) = (float)f0_2;
		}
		else
			MEMF(frame + 0x108u) = (float)f0_2;
		ebx = MEM32(frame + 0x118u);
		ecx = MEM32(frame + 0x140u);
		t14 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(frame + 0x110u) = (float)x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		if (FLOAT_AT(frame + 0x110u) > -0.0001f)
			vcLineEffectDrawTile(esi, edi, frame + 0x16Cu, MEM32(frame + 0x19Cu));
		edi += 0xCu;
	} while ((int32_t)edi < 0x1BADEC);
	ecx = vcRenderStates(147);
	eax = 0x901u;
	if (ecx != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x0013489Du, 1, eax);
		ecx = g_ecx;
	}
	vcRenderRestoreStateStacks(&eax, &ecx, &ignored_3);
	g_esp = g_esp + 0x1B0u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Draws the effect's points as quads that face the camera, tiled in a box around it. */
void vcLineEffectDrawQuads(uint32_t handle, uint32_t view, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_view = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0x138u;
	frame = g_esp;
	saved_view = view;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x18u) = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(frame + 0x18u) = eax;
		}
		esi = MEM32(frame + 0x18u);
	}
	else
	{
		esi = vcObjectCacheData;
		MEM32(frame + 0x18u) = esi;
	}
	edi = view;
	ebx = edi + 0xCu;
	MatrixGetColumnX(frame + 0x2Cu, ebx);
	MatrixGetColumnY(frame + 0x20u, ebx);
	MEM32(frame + 0x44u) = MEM32(esi + 8u);
	MEM32(frame + 0x1Cu) = frame + 0x20u;
	MEM32(frame + 0x14u) = frame + 0x20u;
	ebx = MEM32(frame + 0x1Cu);
	eax = MEM32(frame + 0x14u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x44u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x44u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x44u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	MEM32(frame + 0x44u) = MEM32(esi + 8u);
	MEM32(frame + 0x1Cu) = frame + 0x2Cu;
	MEM32(frame + 0x14u) = frame + 0x2Cu;
	ebx = MEM32(frame + 0x1Cu);
	eax = MEM32(frame + 0x14u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x44u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x44u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x44u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx = 0u;
	MEM32(frame + 0x50u) = 0u;
	MEM32(frame + 0x4Cu) = MEM32(esi + 0x3Cu);
	RenderMaterialBind(frame + 0x4Cu, edi, &ignored_2, &ignored);
	LightEnableFromObjectLists(0u, 0u, 0u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = ebx;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001349E8u, 1, ebx);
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
	if (vcRenderTextureStageStates(19) != ebx)
	{
		eax = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(19) = ebx;
		D3D__DirtyFlags = eax;
		D3D__TextureState(19) = ebx;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(16) != 4u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(16) = eax;
		D3D__DirtyFlags = edx;
		D3D__TextureState(16) = eax;
	}
	TransformSetOrDefault(ebx);
	edx = MEM32(esi + 0x14u);
	MEM32(frame + 0x48u) = MEM32(esi + 0x10u);
	MEMF(frame + 0x1Cu) = (float)x87_round(FLOAT_AT(frame + 0x48u) * 0.5);
	eax = VertexBufferLockSpace(2u, edx << 2, frame);
	MEM32(frame + 0x14u) = eax;
	eax = MEM32(esi + 0x14u);
	MEM32(frame + 0x44u) = ebx;
	if ((int32_t)eax <= (int32_t)ebx)
	{
		DoNothing();
		VertexBufferSetStream(2u);
		x86_call(D3DDevice_DrawVertices, 0x00134E2Du, 3, 8u, MEM32(frame), MEM32(esi + 0x14u) << 2);
		ecx = vcRenderStates(147);
		eax = 0x901u;
		if (ecx != 0x901u)
		{
			vcRenderStates(147) = eax;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00134E47u, 1, eax);
			eax = g_eax;
			ecx = g_ecx;
		}
		g_esp = g_esp + 0x138u;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	f0 = x87_round(FLOAT_AT(frame + 0x1Cu) * FLOAT_AT(frame + 0x1Cu));
	MEM32(frame + 0x8Cu) = frame + 8u;
	MEM32(frame + 0x98u) = frame + 0x38u;
	MEM32(frame + 0x94u) = frame + 0x38u;
	MEM32(frame + 0x9Cu) = frame + 0x38u;
	MEM32(frame + 0x78u) = frame + 0x20u;
	MEM32(frame + 0x70u) = frame + 8u;
	MEM32(frame + 0x80u) = frame + 0x2Cu;
	MEM32(frame + 0xA8u) = frame + 8u;
	MEM32(frame + 0x88u) = frame + 0x20u;
	MEM32(frame + 0xA0u) = frame + 8u;
	MEM32(frame + 0x90u) = frame + 0x2Cu;
	MEM32(frame + 0xB0u) = frame + 8u;
	MEM32(frame + 0x7Cu) = 0x60u;
	MEM32(frame + 0x74u) = frame + 0xB4u;
	MEMF(frame + 0xACu) = (float)x87_round(1.0 / f0);
	for (;;)
	{
		esi = 0u;
		do
		{
			f0 = x87_CIfmod(0x134B89u, x87_round(FLOAT_AT(ebx + MEM32(MEM32(frame + 0x18u) + 0x40u)) - FLOAT_AT(edi + esi * 4u)), FLOAT_AT(frame + 0x48u));
			MEMF(frame + 4u) = (float)f0;
			MEMF(frame + 8u + esi * 4u) = (float)f0;
			if (FLOAT_AT(frame + 4u) < 0.0f)
				MEMF(frame + 8u + esi * 4u) = (float)x87_round(FLOAT_AT(frame + 4u) + FLOAT_AT(frame + 0x48u));
			f0 = x87_round(FLOAT_AT(edi + esi * 4u) - FLOAT_AT(frame + 0x1Cu));
			ebx += 4u;
			esi++;
			MEMF(frame + 4u + esi * 4u) = (float)x87_round(f0 + FLOAT_AT(frame + 4u + esi * 4u));
		} while ((int32_t)esi < 3);
		MEM32(frame + 0x84u) = ebx;
		ebx = MEM32(frame + 0x8Cu);
		ecx = saved_view;
		eax = MEM32(frame + 0x98u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		ebx = MEM32(frame + 0x9Cu);
		ecx = MEM32(frame + 0x94u);
		t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(frame + 0xA4u) = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		f0 = x87_round(1.0 - x87_round(FLOAT_AT(frame + 0xA4u) * FLOAT_AT(frame + 0xACu)));
		if (!(f0 < 0.0f))
		{
			if (f0 > 1.0)
				f0 = 1.0;
		}
		else
			f0 = 0.0f;
		edx = (x87_ftol(x87_round(f0 * 255.0)) << 24) | 0xFFFFFFu;
		MEM32(frame + 4u) = frame + 0xB4u;
		ebx = MEM32(frame + 0x70u);
		ecx = MEM32(frame + 0x78u);
		eax = MEM32(frame + 4u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		MEM32(frame + 0xC0u) = edx;
		MEM32(frame + 0xC4u) = 0u;
		MEM32(frame + 0xC8u) = 0u;
		MEM32(frame + 4u) = frame + 0xCCu;
		ebx = MEM32(frame + 0xA8u);
		ecx = MEM32(frame + 0x80u);
		eax = MEM32(frame + 4u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t6;
		MEM32(frame + 0xD8u) = edx;
		MEM32(frame + 0xDCu) = 0u;
		MEM32(frame + 0xE0u) = 0x3F800000u;
		MEM32(frame + 4u) = frame + 0xE4u;
		ebx = MEM32(frame + 0xA0u);
		ecx = MEM32(frame + 0x88u);
		eax = MEM32(frame + 4u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t7;
		MEM32(frame + 0xF0u) = edx;
		MEM32(frame + 0xF4u) = 0x3F800000u;
		MEM32(frame + 0xF8u) = 0x3F800000u;
		MEM32(frame + 4u) = frame + 0xFCu;
		ebx = MEM32(frame + 0xB0u);
		ecx = MEM32(frame + 0x90u);
		eax = MEM32(frame + 4u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t8;
		MEM32(frame + 0x108u) = edx;
		MEM32(frame + 0x10Cu) = 0x3F800000u;
		MEM32(frame + 0x110u) = 0u;
		x86_rep_movs32(MEM32(frame + 0x14u), MEM32(frame + 0x74u), MEM32(frame + 0x7Cu) >> 2);
		edx = MEM32(frame + 0x18u);
		ecx = MEM32(edx + 0x14u);
		ebx = MEM32(frame + 0x84u);
		eax = MEM32(frame + 0x44u) + 1u;
		MEM32(frame + 0x14u) = MEM32(frame + 0x14u) + 0x60u;
		MEM32(frame + 0x44u) = eax;
		if ((int32_t)ecx <= (int32_t)eax)
			break;
		edi = saved_view;
	}
	esi = edx;
	DoNothing();
	VertexBufferSetStream(2u);
	x86_call(D3DDevice_DrawVertices, 0x00134E2Du, 3, 8u, MEM32(frame), MEM32(esi + 0x14u) << 2);
	ecx = vcRenderStates(147);
	eax = 0x901u;
	if (ecx != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00134E47u, 1, eax);
		eax = g_eax;
		ecx = g_ecx;
	}
	g_esp = g_esp + 0x138u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Draws a line effect: quads when its mode is 2, else streaks. */
uint32_t vcLineEffectDraw(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0;

	eax = arg0;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	if (eax == 0u)
		return ecx;
	if (MEM32(ecx) == 2u)
	{
		vcLineEffectDrawQuads(eax, arg1, &ignored, &ecx);
		return ecx;
	}
	vcLineEffectDrawStreaks(eax, arg1, arg2, arg3, arg4, &ignored, &ecx);
	return ecx;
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

	linked_object = vcLineEffect_linked_object(object);
	eax = vcObjectCollectChanged(linked_object, list);
	eax |= changed;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, handle_2 = 0;
	uint32_t saved_edx = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	handle_2 = handle;
	ecx = vcObjectCacheHandle;
	edi = 0u;
	if (handle_2 != ecx)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			ecx = MEM32(edx + 0x6Cu);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + ecx);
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
	ebx = count;
	if ((int32_t)ebx > 0x1F4)
		ebx = 0x1F4u;
	edx_2 = MEM32(esi + 0x10u);
	saved_edx = edx_2;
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
			MEMF(edi + MEM32(esi + 0x40u)) = (float)x87_round(f0 * x87_float(saved_edx));
			f0 = vcRandomCosmeticUnit();
			ecx = MEM32(esi + 0x40u);
			MEMF(ecx + edi + 4u) = (float)x87_round(f0 * x87_float(saved_edx));
			f0 = vcRandomCosmeticUnit();
			edi += 0xCu;
			t1 = ebx;
			ebx = t1 - 1u;
			MEMF(MEM32(esi + 0x40u) + edi - 4u) = (float)x87_round(f0 * x87_float(saved_edx));
		} while (t1 != 1u);
	}
}

/* Sets the material a line effect draws with (vcLineEffect.linked_object), moving the references. */
uint32_t vcLineEffectSetMaterial(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, edx = 0, esi = 0, handle_2 = 0;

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
	edx = MEM32(esi + 0x3Cu);
	vcObjectRelease(edx);
	eax = vcObjectAddRef(object_handle);
	MEM32(esi + 0x3Cu) = eax;
	return edx;
}

/* The vcLineEffect class load: loads the object it links to (vcLineEffectSetMaterial), reads its six
   settings and the three after them, and makes its random points, as many as the sixth setting (+0x14)
   says (vcLineEffectInitRandomPoints). Hands back 1. */
uint32_t vcLineEffect_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, file_2 = 0, object_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	eax = vcObjectLoad(file_2);
	object_2 = object;
	ebx = eax;
	vcFileReadU32(file_2, object_2);
	vcFileReadU32(file_2, object_2 + 4u);
	vcFileReadU32(file_2, object_2 + 8u);
	vcFileReadU32(file_2, object_2 + 0xCu);
	vcFileReadU32(file_2, object_2 + 0x10u);
	ebp = object_2 + 0x14u;
	vcFileReadU32(file_2, ebp);
	vcFileReadU32s(file_2, object_2 + 0x18u, 3u);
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
	uint32_t file_2 = 0, point_count = 0, vc_line_effect = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	vc_line_effect = object;
	vcObjectReload(file_2, vcLineEffect_linked_object(vc_line_effect));
	point_count = vcLineEffect_point_count(vc_line_effect);
	vcLineEffectInitRandomPoints(point_count, saved_handle, point_count);
	return 1u;
}

void vcLineEffectDrawTile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcLineEffectDrawTile(ARG32(0), ARG32(2), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLineEffectDrawStreaks_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcLineEffectDrawStreaks(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void vcLineEffectDrawQuads_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcLineEffectDrawQuads(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void vcLineEffectDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ecx = vcLineEffectDraw(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
