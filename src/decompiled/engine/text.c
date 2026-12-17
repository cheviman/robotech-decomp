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
uint32_t vcFontDrawString(uint32_t x, uint32_t y, uint32_t color, uint32_t text, uint32_t font, uint32_t size, uint32_t spacing, uint32_t proportional)
{
	uint8_t character = 0, character_byte = 0;
	uint32_t chunk_end = 0, drawn = 0, ebp = 0, glyph = 0, glyph_vertices = 0, ignored = 0, index = 0, length = 0, push_cursor = 0, result = 0, text_next = 0, vertex = 0, vertex_colour = 0, vertex_words = 0;
	uint32_t stack_8 = 0, chunk_end_2 = 0, stack_14 = 0, stack_18 = 0, y_2 = 0, stack_200000 = 0;
	float stack = 0, stack_C = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0;

	stack_200000 = x;
	y_2 = y;
	result = text;
	if (result == 0u)
		return result;
	text_next = result + 1u;
	do
	{
		character = MEM8(result);
		result++;
	} while (character != 0u);
	length = result - text_next;
	result = font;
	stack_8 = length;
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			return result;
		vcObjectCacheHandle = result;
		result = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(result >> 16)));
		vcObjectCacheData = result;
	}
	else
		result = vcObjectCacheData;
	if (result == 0u)
		return result;
	TextureStageBind(text_next, result, 0u);
	VertexShaderSetCurrent(0x144u, &result, &ignored);
	drawn = 0u;
	if ((int32_t)length <= 0)
		return result;
	vertex_colour = color;
	ebp = 0x3F800000u;
	for (;;)
	{
		stack_14 = length;
		if ((int32_t)length >= 0x40)
			stack_14 = 0x40u;
		vertex_words = (int32_t)(stack_14 * 0x70u) >> 2;
		push_cursor = x86_call(D3DDevice_BeginPush_4, 0x0013E0ABu, 1, vertex_words + 5u);
		MEM32(push_cursor + 8u) = (vertex_words << 18) + 0x40001818u;
		MEM32(push_cursor) = 0x417FCu;
		MEM32(push_cursor + 4u) = 8u;
		glyph_vertices = push_cursor + 0xCu;
		chunk_end = stack_14;
		index = drawn;
		if (proportional == 0u)
		{
			chunk_end += drawn;
			chunk_end_2 = chunk_end;
			stack_C = (float)x87_round(x87_float(size) * x87_float(spacing));
			if ((int32_t)drawn < (int32_t)chunk_end)
			{
				vertex = glyph_vertices + 0x5Cu;
				f0 = x87_round(x87_float(y_2) + x87_float(size));
				f1 = x87_float(stack_200000);
				do
				{
					character = MEM8(index + text);
					MEM32(vertex - 0x58u) = y_2;
					MEM32(vertex - 0x50u) = ebp;
					stack = (float)x87_round((double)(int32_t)(int8_t)(character & 0xFu) * 0.0625);
					MEM32(vertex - 0x4Cu) = vertex_colour;
					MEM32(vertex - 0x54u) = 0u;
					index++;
					glyph_vertices += 0x70u;
					vertex += 0x70u;
					stack_18 = float_to_bits((float)x87_round((double)(int32_t)(int8_t)((int8_t)character >> 4) * 0.0625));
					MEM32(vertex - 0xB4u) = stack_18;
					MEMF(glyph_vertices - 0x70u) = (float)f1;
					f2 = x87_round(stack + 0.0078f);
					MEMF(vertex - 0xB8u) = (float)f2;
					MEM32(vertex - 0xACu) = y_2;
					f3 = x87_round(f1 + x87_float(size));
					MEM32(vertex - 0xA8u) = 0u;
					MEM32(vertex - 0xA4u) = ebp;
					MEM32(vertex - 0xA0u) = vertex_colour;
					MEMF(vertex - 0xB0u) = (float)f3;
					MEM32(vertex - 0x98u) = stack_18;
					f4 = x87_round(stack + 0.0625);
					MEMF(vertex - 0x9Cu) = (float)f4;
					MEM32(vertex - 0x8Cu) = 0u;
					MEM32(vertex - 0x88u) = ebp;
					MEMF(vertex - 0x94u) = (float)f3;
					MEM32(vertex - 0x84u) = vertex_colour;
					MEMF(vertex - 0x90u) = (float)f0;
					MEMF(vertex - 0x80u) = (float)f4;
					f3 = x87_round(x87_float(stack_18) + 0.0625);
					MEMF(vertex - 0x7Cu) = (float)f3;
					MEM32(vertex - 0x70u) = 0u;
					MEMF(vertex - 0x78u) = (float)f1;
					MEM32(vertex - 0x6Cu) = ebp;
					MEMF(vertex - 0x74u) = (float)f0;
					MEM32(vertex - 0x68u) = vertex_colour;
					MEMF(vertex - 0x64u) = (float)f2;
					MEMF(vertex - 0x60u) = (float)f3;
					f1 = x87_round(f1 + stack_C);
				} while ((int32_t)index < (int32_t)chunk_end_2);
				stack_200000 = float_to_bits((float)f1);
			}
		}
		else
		{
			chunk_end += drawn;
			chunk_end_2 = chunk_end;
			if ((int32_t)drawn < (int32_t)chunk_end)
			{
				vertex = glyph_vertices + 0x5Cu;
				f0 = x87_round(x87_float(y_2) + x87_float(size));
				do
				{
					character_byte = MEM8(index + text);
					glyph = character_byte;
					f1 = (double)(int32_t)vcDefaultFontWidths(glyph);
					stack = (float)f1;
					stack_18 = vcDefaultFontLefts(glyph) + ((glyph & 0xFu) << 4);
					MEM32(vertex - 0x4Cu) = vertex_colour;
					ebp = 0x3F800000u;
					MEM32(vertex - 0x50u) = 0x3F800000u;
					stack_C = (float)x87_round(x87_round(x87_round(f1 * x87_float(size)) * x87_float(spacing)) * 0.0625);
					f1 = (double)(int32_t)stack_18;
					glyph_vertices += 0x70u;
					MEM32(glyph_vertices - 0x70u) = stack_200000;
					f1 = x87_round(f1 * 0.0039f);
					MEM32(vertex - 0x58u) = y_2;
					MEM32(vertex - 0x54u) = 0u;
					f2 = x87_round((double)(int32_t)(character_byte >> 4) * 0.0625);
					vertex += 0x70u;
					index++;
					stack_18 = float_to_bits((float)f2);
					stack = (float)x87_round(stack * 0.0039f);
					MEMF(vertex - 0xB8u) = (float)f1;
					MEMF(vertex - 0xB4u) = (float)f2;
					MEM32(vertex - 0xACu) = y_2;
					f2 = x87_round(stack_C + x87_float(stack_200000));
					MEM32(vertex - 0xA8u) = 0u;
					MEM32(vertex - 0x98u) = stack_18;
					MEM32(vertex - 0xA4u) = 0x3F800000u;
					MEMF(vertex - 0xB0u) = (float)f2;
					MEM32(vertex - 0xA0u) = vertex_colour;
					f3 = x87_round(stack + f1);
					MEMF(vertex - 0x9Cu) = (float)f3;
					MEM32(vertex - 0x8Cu) = 0u;
					MEM32(vertex - 0x88u) = 0x3F800000u;
					MEMF(vertex - 0x94u) = (float)f2;
					MEM32(vertex - 0x84u) = vertex_colour;
					MEMF(vertex - 0x90u) = (float)f0;
					MEMF(vertex - 0x80u) = (float)f3;
					f3 = x87_round(x87_float(stack_18) + 0.0625);
					MEMF(vertex - 0x7Cu) = (float)f3;
					MEM32(vertex - 0x70u) = 0u;
					MEMF(vertex - 0x74u) = (float)f0;
					MEM32(vertex - 0x78u) = stack_200000;
					MEMF(vertex - 0x64u) = (float)f1;
					MEM32(vertex - 0x6Cu) = 0x3F800000u;
					MEM32(vertex - 0x68u) = vertex_colour;
					MEMF(vertex - 0x60u) = (float)f3;
					stack_200000 = float_to_bits((float)f2);
				} while ((int32_t)index < (int32_t)chunk_end_2);
			}
		}
		MEM32(glyph_vertices) = 0x417FCu;
		MEM32(glyph_vertices + 4u) = 0u;
		x86_call(D3DDevice_EndPush, 0x0013E390u, 1, glyph_vertices + 8u);
		drawn = chunk_end_2;
		result = stack_8 - stack_14;
		stack_8 = result;
		if ((int32_t)result <= 0)
			break;
		length = result;
	}
	return result;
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
