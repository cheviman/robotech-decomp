/**
 *    Name:        engine/text.c
 *    Description: the engine's text: its fonts, and drawing strings aligned, shadowed or in lines
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Draws a string with a font's texture at a height and a scale, a quad per character, pushed to the GPU
   64 at a time; proportional with the default font's widths if told so. */
uint32_t vcFontDrawString(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6, uint32_t arg7)
{
	uint8_t ebx_2 = 0, ecx = 0;
	uint32_t dword_count = 0, eax = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, push_pointer = 0, shader = 0, stage = 0, texture = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_eax = 0, stack_14 = 0, stack_18 = 0, saved_arg7 = 0, saved_arg6 = 0, saved_arg5 = 0, saved_arg3 = 0, saved_arg2 = 0, saved_arg1 = 0, stack_200000 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	stack_200000 = arg0;
	saved_arg1 = arg1;
	saved_arg2 = arg2;
	saved_arg3 = arg3;
	saved_arg5 = arg5;
	saved_arg6 = arg6;
	saved_arg7 = arg7;
	eax = arg3;
	if (eax == 0u)
		return eax;
	edx = eax + 1u;
	do
	{
		ecx = MEM8(eax);
		eax++;
	} while (ecx != 0u);
	edi = eax - edx;
	eax = arg4;
	stack_8 = edi;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			return eax;
		vcObjectCacheHandle = eax;
		eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
	}
	else
		eax = vcObjectCacheData;
	if (eax == 0u)
		return eax;
	stage = 0u;
	texture = eax;
	TextureStageBind(edx, texture, stage);
	shader = 0x144u;
	VertexShaderSetCurrent(shader, &eax, &ignored);
	ebx = 0u;
	if ((int32_t)edi <= 0)
		return eax;
	esi = saved_arg2;
	ebp = 0x3F800000u;
	for (;;)
	{
		stack_14 = edi;
		if ((int32_t)edi >= 0x40)
			stack_14 = 0x40u;
		edi = (int32_t)(stack_14 * 0x70u) >> 2;
		dword_count = edi + 5u;
		eax = x86_call(D3DDevice_BeginPush_4, 0x0013E0ABu, 1, dword_count);
		MEM32(eax + 8u) = (edi << 18) + 0x40001818u;
		MEM32(eax) = 0x417FCu;
		MEM32(eax + 4u) = 8u;
		edx = eax + 0xCu;
		t1 = saved_arg7;
		eax = stack_14;
		edi = ebx;
		if (t1 == 0u)
		{
			eax += ebx;
			saved_eax = eax;
			stack_C = float_to_bits((float)x87_round(x87_float(saved_arg5) * x87_float(saved_arg6)));
			if ((int32_t)ebx < (int32_t)eax)
			{
				eax = edx + 0x5Cu;
				f0 = x87_round(x87_float(saved_arg1) + x87_float(saved_arg5));
				f1 = x87_float(stack_200000);
				do
				{
					ecx = MEM8(edi + saved_arg3);
					stack = (int8_t)(ecx & 0xFu);
					stack_18 = (int8_t)((int8_t)ecx >> 4);
					MEM32(eax - 0x58u) = saved_arg1;
					MEM32(eax - 0x50u) = ebp;
					stack = float_to_bits((float)x87_round((double)(int32_t)stack * 0.0625));
					MEM32(eax - 0x4Cu) = esi;
					MEM32(eax - 0x54u) = 0u;
					eax += 0x70u;
					edi++;
					edx += 0x70u;
					stack_18 = float_to_bits((float)x87_round((double)(int32_t)stack_18 * 0.0625));
					MEM32(eax - 0xB4u) = stack_18;
					MEMF(edx - 0x70u) = (float)f1;
					f2 = x87_round(x87_float(stack) + 0.0078f);
					MEMF(eax - 0xB8u) = (float)f2;
					MEM32(eax - 0xACu) = saved_arg1;
					f3 = x87_round(f1 + x87_float(saved_arg5));
					MEM32(eax - 0xA8u) = 0u;
					MEM32(eax - 0xA4u) = ebp;
					MEM32(eax - 0xA0u) = esi;
					MEMF(eax - 0xB0u) = (float)f3;
					MEM32(eax - 0x98u) = stack_18;
					f4 = x87_round(x87_float(stack) + 0.0625);
					MEMF(eax - 0x9Cu) = (float)f4;
					MEM32(eax - 0x8Cu) = 0u;
					t2 = f4;
					MEM32(eax - 0x88u) = ebp;
					MEMF(eax - 0x94u) = (float)f3;
					MEM32(eax - 0x84u) = esi;
					MEMF(eax - 0x90u) = (float)f0;
					MEMF(eax - 0x80u) = (float)t2;
					f3 = x87_round(x87_float(stack_18) + 0.0625);
					MEMF(eax - 0x7Cu) = (float)f3;
					MEM32(eax - 0x70u) = 0u;
					MEMF(eax - 0x78u) = (float)f1;
					MEM32(eax - 0x6Cu) = ebp;
					MEMF(eax - 0x74u) = (float)f0;
					MEM32(eax - 0x68u) = esi;
					t3 = f3;
					MEMF(eax - 0x64u) = (float)f2;
					MEMF(eax - 0x60u) = (float)t3;
					f1 = x87_round(f1 + x87_float(stack_C));
				} while ((int32_t)edi < (int32_t)saved_eax);
				stack_200000 = float_to_bits((float)f1);
			}
		}
		else
		{
			eax += ebx;
			saved_eax = eax;
			if ((int32_t)ebx < (int32_t)eax)
			{
				eax = edx + 0x5Cu;
				f0 = x87_round(x87_float(saved_arg1) + x87_float(saved_arg5));
				do
				{
					ebx_2 = MEM8(edi + saved_arg3);
					ecx_2 = ebx_2;
					stack = vcDefaultFontWidths(ecx_2);
					f1 = (double)(int32_t)stack;
					stack = float_to_bits((float)f1);
					stack_18 = vcDefaultFontLefts(ecx_2) + ((ecx_2 & 0xFu) << 4);
					MEM32(eax - 0x4Cu) = esi;
					ebp = 0x3F800000u;
					MEM32(eax - 0x50u) = 0x3F800000u;
					stack_C = float_to_bits((float)x87_round(x87_round(x87_round(f1 * x87_float(saved_arg5)) * x87_float(saved_arg6)) * 0.0625));
					f1 = (double)(int32_t)stack_18;
					edx += 0x70u;
					stack_18 = ebx_2 >> 4;
					MEM32(edx - 0x70u) = stack_200000;
					f1 = x87_round(f1 * 0.0039f);
					MEM32(eax - 0x58u) = saved_arg1;
					MEM32(eax - 0x54u) = 0u;
					f2 = x87_round((double)(int32_t)stack_18 * 0.0625);
					edi++;
					eax += 0x70u;
					stack_18 = float_to_bits((float)f2);
					stack = float_to_bits((float)x87_round(x87_float(stack) * 0.0039f));
					MEMF(eax - 0xB8u) = (float)f1;
					MEMF(eax - 0xB4u) = (float)f2;
					MEM32(eax - 0xACu) = saved_arg1;
					f2 = x87_round(x87_float(stack_C) + x87_float(stack_200000));
					MEM32(eax - 0xA8u) = 0u;
					MEM32(eax - 0x98u) = stack_18;
					MEM32(eax - 0xA4u) = 0x3F800000u;
					MEMF(eax - 0xB0u) = (float)f2;
					MEM32(eax - 0xA0u) = esi;
					f3 = x87_round(x87_float(stack) + f1);
					MEMF(eax - 0x9Cu) = (float)f3;
					MEM32(eax - 0x8Cu) = 0u;
					MEM32(eax - 0x88u) = 0x3F800000u;
					MEMF(eax - 0x94u) = (float)f2;
					MEM32(eax - 0x84u) = esi;
					MEMF(eax - 0x90u) = (float)f0;
					MEMF(eax - 0x80u) = (float)f3;
					f3 = x87_round(x87_float(stack_18) + 0.0625);
					MEMF(eax - 0x7Cu) = (float)f3;
					MEM32(eax - 0x70u) = 0u;
					MEMF(eax - 0x74u) = (float)f0;
					t4 = f3;
					MEM32(eax - 0x78u) = stack_200000;
					MEMF(eax - 0x64u) = (float)f1;
					MEM32(eax - 0x6Cu) = 0x3F800000u;
					t5 = f2;
					MEM32(eax - 0x68u) = esi;
					MEMF(eax - 0x60u) = (float)t4;
					stack_200000 = float_to_bits((float)t5);
				} while ((int32_t)edi < (int32_t)saved_eax);
			}
		}
		MEM32(edx) = 0x417FCu;
		MEM32(edx + 4u) = 0u;
		push_pointer = edx + 8u;
		x86_call(D3DDevice_EndPush, 0x0013E390u, 1, push_pointer);
		ignored_2 = g_eax;
		ignored = g_ecx;
		ebx = saved_eax;
		eax = stack_8 - stack_14;
		stack_8 = eax;
		if ((int32_t)eax <= 0)
			break;
		edi = stack_8;
	}
	return eax;
}

void vcFontDrawString_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcFontDrawString(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
