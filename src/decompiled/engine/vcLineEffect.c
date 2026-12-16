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
void vcLineEffectDrawTile(uint32_t object, uint32_t offset_direction, uint32_t origin, uint32_t first_vertex)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vc_line_effect = 0;
	uint32_t offset_direction_2 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	offset_direction_2 = offset_direction;
	vc_line_effect = object;
	if ((uint32_t)vcLineEffect_mode(vc_line_effect) != 1u)
		Matrix3x3Identity(frame + 0x24u, &ignored, &ignored_3);
	else
	{
		Vector3Set(frame + 0xCu, 0x3F800000u, 0u, 0u);
		Vector3Cross(frame + 0x18u, vc_line_effect + 0x18u, frame + 0xCu);
		OrthonormalBasisBuildFromDirection(frame + 0x24u, frame + 0x18u, &ignored, &ignored_2);
		Matrix3x3Identity(frame + 0x24u, &ignored, &ignored_3);
	}
	Vector3AddScaled(frame, origin, offset_direction_2, vcLineEffect_spread_BITS(vc_line_effect));
	Matrix4x4FromRotationAndTranslation(frame + 0x48u, frame + 0x24u, frame);
	TransformSetOrDefault(frame + 0x48u);
	if ((uint32_t)vcLineEffect_mode(vc_line_effect) != 2u)
	{
		x86_call(D3DDevice_DrawVertices, 0x0013410Eu, 3, 8u, first_vertex, (uint32_t)vcLineEffect_point_count(vc_line_effect) << 3);
		g_esp = g_esp + 0x88u;
		return;
	}
	x86_call(D3DDevice_DrawVertices, 0x001340F0u, 3, 8u, first_vertex, (uint32_t)vcLineEffect_point_count(vc_line_effect) << 2);
	g_esp = g_esp + 0x88u;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[3];
	uint8_t gap_18[12];
	uint32_t at_24[3];
	uint8_t gap_30[12];
	uint32_t at_3C[3];
	uint8_t gap_48[12];
	uint32_t at_54[3];
	uint8_t gap_60[12];
	uint32_t at_6C[3];
	uint8_t gap_78[12];
	uint32_t at_84[3];
	uint8_t gap_90[12];
	uint32_t at_9C[3];
	uint8_t gap_A8[12];
	uint32_t at_B4[12];
	uint32_t at_E4[2];
	uint8_t gap_EC[28];
	union { uint32_t u; float f; } at_108;
	uint32_t at_10C;
	union { uint32_t u; float f; } at_110;
	uint32_t at_114[2];
	uint8_t gap_11C[12];
	uint32_t at_128[3];
	uint8_t gap_134[12];
	uint32_t at_140;
	union { uint32_t u; float f; } at_144;
	uint8_t gap_148[12];
	uint32_t at_154[3];
	uint8_t gap_160[48];
	uint32_t at_190;
	uint8_t gap_194[8];
	uint32_t at_19C[5];
} vcLineEffectDrawStreaks_Locals;

/* Draws the effect's points as streaks around the camera, along its fall direction (mode 1) or the
   camera's motion. */
void vcLineEffectDrawStreaks(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t *p_eax, uint32_t *p_ecx)
{
	vcLineEffectDrawStreaks_Locals *local = NULL;
	uint32_t d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, render_state_stack_index = 0, value = 0, value_2 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vector3 = 0, vertices = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	g_esp = g_esp - 0x1B0u;
	frame = g_esp;
	local = (vcLineEffectDrawStreaks_Locals *)XBOX_PTR(frame);
	local->at_19C[0] = arg0;
	local->at_19C[1] = arg1;
	local->at_19C[2] = arg2;
	local->at_19C[3] = arg3;
	local->at_19C[4] = arg4;
	vc_object_cache_handle = local->at_19C[0];
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			local->at_128[2] = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			local->at_128[2] = vc_object_cache_data;
		}
		esi = local->at_128[2];
	}
	else
	{
		esi = vcObjectCacheData;
		local->at_128[2] = esi;
	}
	if (MEM32(esi) != 1u)
	{
		edi = local->at_19C[1];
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
		edi = local->at_19C[1];
	}
	ebx = edi + 0xCu;
	MatrixGetColumnX(frame + 0x184u, ebx);
	MatrixGetColumnY(frame + 0x178u, ebx);
	MatrixGetColumnZ(frame + 0x134u, ebx);
	Vector3Scale(frame + 0x178u, frame + 0x178u, MEM32(esi + 8u));
	Vector3Scale(frame + 0x184u, frame + 0x184u, MEM32(esi + 8u));
	vertices = VertexBufferLockSpace(2u, MEM32(esi + 0x14u) << 3, frame + 0x19Cu);
	local->at_10C = vertices;
	eax = MEM32(esi + 0x14u);
	local->at_114[0] = 0u;
	if ((int32_t)eax > 0)
	{
		local->at_B4[5] = frame + 0x178u;
		local->at_B4[7] = frame + 0x178u;
		local->at_B4[3] = frame + 0x178u;
		local->at_B4[10] = frame + 0x148u;
		local->at_B4[8] = frame + 0x178u;
		local->at_B4[6] = frame + 0x148u;
		local->at_B4[4] = frame + 0x184u;
		local->at_B4[9] = frame + 0x184u;
		local->at_B4[11] = frame + 0x184u;
		local->at_108.u = frame + 0x148u;
		edi = 0u;
		local->at_110.u = frame + 0x184u;
		local->at_114[1] = frame + 0x148u;
		local->at_144.u = 0xC0u;
		local->at_140 = frame;
		local->at_128[1] = 0u;
		for (;;)
		{
			Vector3AddScaled(frame + 0x148u, MEM32(esi + 0x40u) + edi, frame + 0x160u, 0x40C00000u);
			ecx = MEM32(esi + 0x40u) + edi;
			local->at_190 = frame;
			local->at_128[0] = ecx;
			ebx = local->at_128[0];
			ecx = local->at_B4[5];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			local->at_C[0] = 0xFFFFFFFFu;
			local->at_C[1] = 0u;
			local->at_C[2] = 0u;
			ecx = MEM32(esi + 0x40u) + edi;
			local->at_190 = frame + 0x18u;
			local->at_128[0] = ecx;
			ebx = local->at_128[0];
			ecx = local->at_B4[7];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
			local->at_24[0] = 0xFFFFFFFFu;
			local->at_24[1] = 0u;
			local->at_24[2] = 0x3F800000u;
			local->at_190 = frame + 0x30u;
			ebx = local->at_B4[10];
			ecx = local->at_B4[3];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			local->at_3C[0] = 0xFFFFFFFFu;
			local->at_3C[1] = 0x3F800000u;
			local->at_3C[2] = 0x3F800000u;
			local->at_190 = frame + 0x48u;
			ebx = local->at_B4[6];
			ecx = local->at_B4[8];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			local->at_54[0] = 0xFFFFFFFFu;
			local->at_54[1] = 0x3F800000u;
			local->at_54[2] = 0u;
			ecx = MEM32(esi + 0x40u) + edi;
			local->at_190 = frame + 0x60u;
			local->at_128[0] = ecx;
			ebx = local->at_128[0];
			ecx = local->at_B4[4];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			local->at_6C[0] = 0xFFFFFFFFu;
			local->at_6C[1] = 0u;
			local->at_6C[2] = 0u;
			ecx = MEM32(esi + 0x40u) + edi;
			local->at_190 = frame + 0x78u;
			local->at_128[0] = ecx;
			ebx = local->at_128[0];
			ecx = local->at_B4[9];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t7;
			local->at_84[0] = 0xFFFFFFFFu;
			local->at_84[1] = 0u;
			local->at_84[2] = 0x3F800000u;
			local->at_190 = frame + 0x90u;
			ebx = local->at_108.u;
			ecx = local->at_B4[11];
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t8;
			local->at_9C[0] = 0xFFFFFFFFu;
			local->at_9C[1] = 0x3F800000u;
			local->at_9C[2] = 0x3F800000u;
			local->at_190 = frame + 0xA8u;
			ebx = local->at_114[1];
			ecx = local->at_110.u;
			eax = local->at_190;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t9 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t9;
			local->at_B4[0] = 0xFFFFFFFFu;
			local->at_B4[1] = 0x3F800000u;
			local->at_B4[2] = 0u;
			x86_rep_movs32(local->at_10C, local->at_140, local->at_144.u >> 2);
			eax = local->at_114[0] + 1u;
			edx = local->at_128[1] + 0xCu;
			local->at_10C = local->at_10C + 0xC0u;
			local->at_114[0] = eax;
			local->at_128[1] = edx;
			edx = local->at_128[2];
			esi = edx;
			if ((int32_t)MEM32(edx + 0x14u) <= (int32_t)eax)
				break;
			edi = local->at_128[1];
		}
		edi = local->at_19C[1];
	}
	DoNothing();
	Vector3Copy(frame + 0x11Cu, edi);
	ebx = edi - (frame + 0x16Cu);
	local->at_114[0] = 0u;
	local->at_128[1] = esi + 0x18u;
	local->at_140 = frame + 0x11Cu - edi;
	local->at_144.u = ebx;
	for (;;)
	{
		edi = x87_ftol(FLOAT_AT(esi + 0x10u));
		ecx = frame + 0x16Cu + (ebx + local->at_114[0] * 4u);
		f0_2 = FLOAT_AT(ecx + local->at_140);
		local->at_110.u = ecx;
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
		i = local->at_114[0];
		local->at_114[1] = ebx + ecx;
		ebx = 1u;
		MEMF(frame + 0x16Cu + i * 4u) = (float)(double)(int32_t)local->at_114[1];
		if (MEM32(esi) == 1u)
		{
			f0_2 = (double)(int32_t)vcGameTime;
			if ((int32_t)vcGameTime < 0)
				f0_2 = x87_round(f0_2 + 4.2949673e+09f);
			f0_2 = x87_CIfmod(0x13464Fu, x87_round(x87_round(x87_round(f0_2 * FLOAT_AT(esi + 0xCu)) * FLOAT_AT(local->at_128[1])) * 0.001f), 1.0);
			MEMF(frame + 0x16Cu + i * 4u) = (float)f0_2;
			MEMF(frame + 0x16Cu + i * 4u) = (float)x87_round(FLOAT_AT(local->at_110.u) - x87_round(f0_2 * FLOAT_AT(esi + 0x10u)));
		}
		ecx = local->at_128[1] + 4u;
		i++;
		local->at_114[0] = i;
		local->at_128[1] = ecx;
		if ((int32_t)i >= 3)
			break;
		ebx = local->at_144.u;
	}
	ecx = local->at_19C[1];
	edi = 0u;
	local->at_E4[1] = 0u;
	local->at_E4[0] = MEM32(esi + 0x3Cu);
	RenderMaterialBind(frame + 0xE4u, ecx, &ignored_2, &ignored);
	LightEnableFromObjectLists(0u, 0u, 0u);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = edi;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001346B4u, 1, edi);
	}
	value = vcRenderStates(138);
	f0_2 = x87_round(FLOAT_AT(esi + 0x10u) * 0.5);
	value_2 = vcRenderStates(94);
	local->at_140 = MEM32(esi + 0x10u);
	render_state_stack_index = vcRenderStateStackTop;
	local->at_144.f = (float)f0_2;
	RenderStateSave_state(RenderStateStack(render_state_stack_index + 1)) = 0x8Au;
	render_state_stack_index++;
	RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value;
	render_state_stack_index++;
	RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x5Eu;
	RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_2;
	value_2 = vcRenderStates(95);
	render_state_stack_index++;
	RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x5Fu;
	RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_2;
	value_2 = vcRenderStates(92);
	render_state_stack_index++;
	RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x5Cu;
	vcRenderStateStackTop = render_state_stack_index;
	RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_2;
	if (value != edi)
	{
		vcRenderStates(138) = edi;
		x86_call(D3DDevice_SetRenderState_FogColor, 0x00134744u, 1, edi);
	}
	eax = local->at_144.u;
	ecx = 0x2000u;
	if (eax != vcRenderStates(94))
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderStates(94) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(94) = eax;
	}
	eax = local->at_140;
	if (eax != vcRenderStates(95))
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderStates(95) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(95) = eax;
	}
	if (vcRenderStates(92) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderStates(92) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(92) = ebx;
	}
	local->at_144.u = frame + 0x154u;
	local->at_140 = frame + 0x134u;
	local->at_114[1] = frame + 0x154u;
	vector3 = RibbonTrailCubeDirections_VA;
	do
	{
		ecx = MEM32(vector3 + 4u);
		edx = MEM32(vector3 + 8u);
		local->at_154[0] = MEM32(vector3);
		local->at_154[1] = ecx;
		local->at_154[2] = edx;
		ebx = local->at_144.u;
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
			local->at_108.f = (float)f0_2;
		}
		else
			local->at_108.f = (float)f0_2;
		ebx = local->at_114[1];
		ecx = local->at_140;
		t14 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		local->at_110.f = (float)x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		if (x87_float(local->at_110.u) > -0.0001f)
			vcLineEffectDrawTile(esi, vector3, frame + 0x16Cu, local->at_19C[0]);
		vector3 += 0xCu;
	} while ((int32_t)vector3 < 0x1BADEC);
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

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint8_t gap_8[12];
	uint32_t at_14[2];
	union { uint32_t u; float f; } at_1C;
	uint8_t gap_20[36];
	uint32_t at_44[2];
	uint32_t at_4C[2];
	uint8_t gap_54[28];
	uint32_t at_70[13];
	float at_A4;
	uint32_t at_A8;
	float at_AC;
	uint32_t at_B0;
	uint8_t gap_B4[12];
	uint32_t at_C0[3];
	uint8_t gap_CC[12];
	uint32_t at_D8[3];
	uint8_t gap_E4[12];
	uint32_t at_F0[3];
	uint8_t gap_FC[12];
	uint32_t at_108[3];
} vcLineEffectDrawQuads_Locals;

/* Draws the effect's points as quads that face the camera, tiled in a box around it. */
void vcLineEffectDrawQuads(uint32_t handle, uint32_t view, uint32_t *p_eax, uint32_t *p_ecx)
{
	vcLineEffectDrawQuads_Locals *local = NULL;
	uint32_t camera = 0, camera_3 = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, position_index = 0, rotation = 0, vc_line_effect = 0, vc_line_effect_handle = 0, vertices = 0;
	uint32_t view_2 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0x138u;
	frame = g_esp;
	local = (vcLineEffectDrawQuads_Locals *)XBOX_PTR(frame);
	view_2 = view;
	vc_line_effect_handle = handle;
	if (vc_line_effect_handle != vcObjectCacheHandle)
	{
		if (vc_line_effect_handle == 0u || (vc_line_effect_handle & ~0xFFFFFFu) != 0u)
			local->at_14[1] = 0u;
		else
		{
			vcObjectCacheHandle = vc_line_effect_handle;
			vc_line_effect = MEM32((vc_line_effect_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_line_effect_handle >> 16)));
			vcObjectCacheData = vc_line_effect;
			local->at_14[1] = vc_line_effect;
		}
		esi = local->at_14[1];
	}
	else
	{
		esi = vcObjectCacheData;
		local->at_14[1] = esi;
	}
	camera = view;
	rotation = camera + 0xCu;
	MatrixGetColumnX(frame + 0x2Cu, rotation);
	MatrixGetColumnY(frame + 0x20u, rotation);
	local->at_44[0] = MEM32(esi + 8u);
	local->at_1C.u = frame + 0x20u;
	local->at_14[0] = frame + 0x20u;
	ebx = local->at_1C.u;
	eax = local->at_14[0];
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_44[0]));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_44[0]));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_44[0]));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	local->at_44[0] = MEM32(esi + 8u);
	local->at_1C.u = frame + 0x2Cu;
	local->at_14[0] = frame + 0x2Cu;
	ebx = local->at_1C.u;
	eax = local->at_14[0];
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_44[0]));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_44[0]));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_44[0]));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx = 0u;
	local->at_4C[1] = 0u;
	local->at_4C[0] = MEM32(esi + 0x3Cu);
	RenderMaterialBind(frame + 0x4Cu, camera, &ignored_2, &ignored);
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
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(18) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(18) = eax;
	}
	if (vcRenderTextureStageStates(19) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(19) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(19) = ebx;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(16) != 4u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(16) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(16) = eax;
	}
	TransformSetOrDefault(ebx);
	edx = MEM32(esi + 0x14u);
	local->at_44[1] = MEM32(esi + 0x10u);
	local->at_1C.f = (float)x87_round(x87_float(local->at_44[1]) * 0.5);
	vertices = VertexBufferLockSpace(2u, edx << 2, frame);
	local->at_14[0] = vertices;
	eax = MEM32(esi + 0x14u);
	local->at_44[0] = ebx;
	if ((int32_t)eax <= (int32_t)ebx)
	{
		DoNothing();
		VertexBufferSetStream(2u);
		x86_call(D3DDevice_DrawVertices, 0x00134E2Du, 3, 8u, local->at_0, MEM32(esi + 0x14u) << 2);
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
	f0 = x87_round(x87_float(local->at_1C.u) * x87_float(local->at_1C.u));
	local->at_70[7] = frame + 8u;
	local->at_70[10] = frame + 0x38u;
	local->at_70[9] = frame + 0x38u;
	local->at_70[11] = frame + 0x38u;
	local->at_70[2] = frame + 0x20u;
	local->at_70[0] = frame + 8u;
	local->at_70[4] = frame + 0x2Cu;
	local->at_A8 = frame + 8u;
	local->at_70[6] = frame + 0x20u;
	local->at_70[12] = frame + 8u;
	local->at_70[8] = frame + 0x2Cu;
	local->at_B0 = frame + 8u;
	local->at_70[3] = 0x60u;
	local->at_70[1] = frame + 0xB4u;
	local->at_AC = (float)x87_round(1.0 / f0);
	for (;;)
	{
		position_index = 0u;
		do
		{
			f0 = x87_CIfmod(0x134B89u, x87_round(FLOAT_AT(ebx + MEM32(local->at_14[1] + 0x40u)) - (double)Camera_position(camera)[(int32_t)position_index]), x87_float(local->at_44[1]));
			local->at_4.f = (float)f0;
			MEMF(frame + 8u + position_index * 4u) = (float)f0;
			if (x87_float(local->at_4.u) < 0.0f)
				MEMF(frame + 8u + position_index * 4u) = (float)x87_round(x87_float(local->at_4.u) + x87_float(local->at_44[1]));
			f0 = x87_round((double)Camera_position(camera)[(int32_t)position_index] - x87_float(local->at_1C.u));
			ebx += 4u;
			position_index++;
			MEMF(frame + 4u + position_index * 4u) = (float)x87_round(f0 + FLOAT_AT(frame + 4u + position_index * 4u));
		} while ((int32_t)position_index < 3);
		local->at_70[5] = ebx;
		ebx = local->at_70[7];
		camera_3 = view_2;
		eax = local->at_70[10];
		f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(camera_3)[1]);
		t3 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(camera_3)[2]);
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(camera_3)[0]);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		ebx = local->at_70[11];
		ecx = local->at_70[9];
		t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		local->at_A4 = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		f0 = x87_round(1.0 - x87_round((double)local->at_A4 * (double)local->at_AC));
		if (!(f0 < 0.0f))
		{
			if (f0 > 1.0)
				f0 = 1.0;
		}
		else
			f0 = 0.0f;
		edx = (x87_ftol(x87_round(f0 * 255.0)) << 24) | 0xFFFFFFu;
		local->at_4.u = frame + 0xB4u;
		ebx = local->at_70[0];
		ecx = local->at_70[2];
		eax = local->at_4.u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		local->at_C0[0] = edx;
		local->at_C0[1] = 0u;
		local->at_C0[2] = 0u;
		local->at_4.u = frame + 0xCCu;
		ebx = local->at_A8;
		ecx = local->at_70[4];
		eax = local->at_4.u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t6;
		local->at_D8[0] = edx;
		local->at_D8[1] = 0u;
		local->at_D8[2] = 0x3F800000u;
		local->at_4.u = frame + 0xE4u;
		ebx = local->at_70[12];
		ecx = local->at_70[6];
		eax = local->at_4.u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t7;
		local->at_F0[0] = edx;
		local->at_F0[1] = 0x3F800000u;
		local->at_F0[2] = 0x3F800000u;
		local->at_4.u = frame + 0xFCu;
		ebx = local->at_B0;
		ecx = local->at_70[8];
		eax = local->at_4.u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t8;
		local->at_108[0] = edx;
		local->at_108[1] = 0x3F800000u;
		local->at_108[2] = 0u;
		x86_rep_movs32(local->at_14[0], local->at_70[1], local->at_70[3] >> 2);
		edx = local->at_14[1];
		ecx = MEM32(edx + 0x14u);
		ebx = local->at_70[5];
		eax = local->at_44[0] + 1u;
		local->at_14[0] = local->at_14[0] + 0x60u;
		local->at_44[0] = eax;
		if ((int32_t)ecx <= (int32_t)eax)
			break;
		camera = view_2;
	}
	esi = edx;
	DoNothing();
	VertexBufferSetStream(2u);
	x86_call(D3DDevice_DrawVertices, 0x00134E2Du, 3, 8u, local->at_0, MEM32(esi + 0x14u) << 2);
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
uint32_t vcLineEffectDraw(uint32_t arg0, uint32_t camera, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
	uint32_t ecx = 0, ignored = 0, vc_class = 0, vc_object_cache_handle = 0;

	vc_object_cache_handle = arg0;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vc_class = vcClassByType(vc_object_cache_handle >> 16);
			vcObjectCacheHandle = vc_object_cache_handle;
			ecx = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	if (vc_object_cache_handle == 0u)
		return ecx;
	if (MEM32(ecx) == 2u)
	{
		vcLineEffectDrawQuads(vc_object_cache_handle, camera, &ignored, &ecx);
		return ecx;
	}
	vcLineEffectDrawStreaks(vc_object_cache_handle, camera, arg2, arg3, arg4, &ignored, &ecx);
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
	uint32_t ebx = 0, edi = 0, edx_2 = 0, points = 0, vc_instance = 0, vc_line_effect = 0, vc_line_effect_2 = 0, vc_line_effect_handle = 0;
	uint32_t saved_edx = 0;
	uint32_t t1 = 0;
	double random_unit = 0;

	vc_line_effect_handle = handle;
	vc_instance = vcObjectCacheHandle;
	edi = 0u;
	if (vc_line_effect_handle != vc_instance)
	{
		if (vc_line_effect_handle == edi || (vc_line_effect_handle & ~0xFFFFFFu) != 0u)
			vc_line_effect_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_line_effect_handle;
			edx = vcClassByType(vc_line_effect_handle >> 16);
			vc_instance = vcClass_instances(edx);
			vc_line_effect = MEM32((vc_line_effect_handle & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = vc_line_effect;
			vc_line_effect_2 = vc_line_effect;
		}
	}
	else
		vc_line_effect_2 = vcObjectCacheData;
	points = vcLineEffect_points(vc_line_effect_2);
	if (points != edi)
	{
		g_edx = edx;
		x86_call(crt_free, 0x0013F29Du, 1, points);
		vc_instance = g_ecx;
		vcLineEffect_points(vc_line_effect_2) = edi;
		vcLineEffect_point_count(vc_line_effect_2) = edi;
	}
	ebx = count;
	if ((int32_t)ebx > 0x1F4)
		ebx = 0x1F4u;
	edx_2 = vcLineEffect_spread_BITS(vc_line_effect_2);
	saved_edx = edx_2;
	vcLineEffect_point_count(vc_line_effect_2) = ebx;
	g_ecx = vc_instance;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013F2C9u, 2, ebx, 0xCu);
	points = g_eax;
	vc_instance = g_ecx;
	vcLineEffect_points(vc_line_effect_2) = points;
	if ((int32_t)edi < (int32_t)ebx)
	{
		do
		{
			random_unit = vcRandomCosmeticUnit();
			MEMF(edi + vcLineEffect_points(vc_line_effect_2)) = (float)x87_round(random_unit * x87_float(saved_edx));
			random_unit = vcRandomCosmeticUnit();
			vc_instance = vcLineEffect_points(vc_line_effect_2);
			MEMF(vc_instance + edi + 4u) = (float)x87_round(random_unit * x87_float(saved_edx));
			random_unit = vcRandomCosmeticUnit();
			edi += 0xCu;
			t1 = ebx;
			ebx = t1 - 1u;
			MEMF(vcLineEffect_points(vc_line_effect_2) + edi - 4u) = (float)x87_round(random_unit * x87_float(saved_edx));
		} while (t1 != 1u);
	}
}

/* Sets the material a line effect draws with (vcLineEffect.linked_object), moving the references. */
uint32_t vcLineEffectSetMaterial(uint32_t handle, uint32_t object_handle)
{
	uint32_t edx = 0, linked_object = 0, vc_line_effect = 0, vc_line_effect_2 = 0, vc_line_effect_handle = 0;

	vc_line_effect_handle = handle;
	if (vc_line_effect_handle != vcObjectCacheHandle)
	{
		if (vc_line_effect_handle == 0u || (vc_line_effect_handle & ~0xFFFFFFu) != 0u)
			vc_line_effect_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_line_effect_handle;
			vc_line_effect = MEM32((vc_line_effect_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_line_effect_handle >> 16)));
			vcObjectCacheData = vc_line_effect;
			vc_line_effect_2 = vc_line_effect;
		}
	}
	else
		vc_line_effect_2 = vcObjectCacheData;
	edx = vcLineEffect_linked_object(vc_line_effect_2);
	vcObjectRelease(edx);
	linked_object = vcObjectAddRef(object_handle);
	vcLineEffect_linked_object(vc_line_effect_2) = linked_object;
	return edx;
}

/* The vcLineEffect class load: loads the object it links to (vcLineEffectSetMaterial), reads its six
   settings and the three after them, and makes its random points, as many as the sixth setting (+0x14)
   says (vcLineEffectInitRandomPoints). Hands back 1. */
uint32_t vcLineEffect_Load(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t edx = 0, file_2 = 0, object_handle = 0, object_handle_3 = 0, point_count_ptr = 0, vc_line_effect = 0, vc_line_effect_handle = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	object_handle = vcObjectLoad(file_2);
	vc_line_effect = object;
	object_handle_3 = object_handle;
	vcFileReadU32(file_2, vc_line_effect);
	vcFileReadU32(file_2, vc_line_effect + 4u);
	vcFileReadU32(file_2, vc_line_effect + 8u);
	vcFileReadU32(file_2, vc_line_effect + 0xCu);
	vcFileReadU32(file_2, vc_line_effect + 0x10u);
	point_count_ptr = vc_line_effect + 0x14u;
	vcFileReadU32(file_2, point_count_ptr);
	vcFileReadU32s(file_2, vc_line_effect + 0x18u, 3u);
	vc_line_effect_handle = handle_2;
	edx = vcLineEffectSetMaterial(vc_line_effect_handle, object_handle_3);
	vcObjectRelease(object_handle_3);
	vcLineEffectInitRandomPoints(edx, vc_line_effect_handle, MEM32(point_count_ptr));
	return 1u;
}

/* The vcLineEffect class reload: reloads the object it is linked to and makes its random points again.
   Hands back 1. */
uint32_t vcLineEffect_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t file_2 = 0, point_count = 0, vc_line_effect = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	vc_line_effect = object;
	vcObjectReload(file_2, vcLineEffect_linked_object(vc_line_effect));
	point_count = vcLineEffect_point_count(vc_line_effect);
	vcLineEffectInitRandomPoints(point_count, handle_2, point_count);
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
