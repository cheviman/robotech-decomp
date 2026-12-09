/**
 *    Name:        engine/sprite.c
 *    Description: the engine's 2D quads and the screen's elements of a texture
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Builds the four vertices of the object's scaled textured quad from its size/scale fields and the UV
   fields at +0x1C..+0x38 (allocated with D3DBeginPushBlock after
   vcObjectCacheResolve/TextureStageBind/VertexShaderSetCurrent setup) but only when the scaled quad
   falls inside the viewport rectangle at vcViewportRect_VA and the bounds at 0x23D2F0/0x23D2F4/0x23D2EC. */
void QuadDrawClipped(uint32_t element, uint32_t x, uint32_t y, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = *p_eax;
	uint32_t eax_2 = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, primitive_type = 0, push_pointer = 0, shader = 0, stage = 0, texture = 0, vc_sprite = 0, vertex_count = 0, vertex_size = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	stack_200000 = element;
	stack_1FFFFC = x;
	stack_1FFFF8 = y;
	vc_sprite = stack_200000;
	stack_1FFFFC = float_to_bits((float)x87_round(x87_round((double)vcSprite_offset_x(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + x87_float(stack_1FFFFC)));
	stack_200000 = float_to_bits((float)x87_round(x87_round((double)vcSprite_offset_y(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + x87_float(stack_1FFFF8)));
	stack_1FFFF8 = float_to_bits((float)x87_round((double)vcSprite_width(vc_sprite) * (double)vcSprite_scale(vc_sprite)));
	stack = float_to_bits((float)x87_round((double)vcSprite_height(vc_sprite) * (double)vcSprite_scale(vc_sprite)));
	f0 = (double)(int32_t)vcRect_right(vcViewportRect_VA);
	t1 = x87_float(stack_1FFFFC);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		f0 = x87_round((double)(int32_t)vcRect_left(vcViewportRect_VA) - x87_float(stack_1FFFF8));
		t2 = x87_float(stack_1FFFFC);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (!(f0 > t2))
		{
			f0 = (double)(int32_t)vcRect_bottom(vcViewportRect_VA);
			t3 = x87_float(stack_200000);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (!(f0 < t3))
			{
				f0 = x87_round((double)(int32_t)vcRect_top(vcViewportRect_VA) - x87_float(stack));
				t4 = x87_float(stack_200000);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
				if (f0 > t4)
				{
					ecx = stack;
					*p_eax = eax;
					*p_ecx = ecx;
					return;
				}
				eax_2 = vcSprite_texture(vc_sprite);
				vcObjectCacheResolve(&eax_2, &ignored);
				edi = 0u;
				stack_14 = 0u;
				if (eax_2 != 0u)
					stack_18 = eax_2;
				else
					stack_18 = edi;
				texture = stack_18;
				stage = stack_14;
				TextureStageBind(ignored, texture, stage);
				shader = 0x144u;
				VertexShaderSetCurrent(shader, &ignored_2, &ignored_3);
				primitive_type = 8u;
				vertex_size = 0x1Cu;
				vertex_count = 4u;
				eax_2 = D3DBeginPushBlock(vertex_count, vertex_size, primitive_type);
				f0 = x87_round(x87_float(stack_1FFFF8) + x87_float(stack_1FFFFC));
				MEM32(eax_2 + 4u) = stack_200000;
				MEM32(eax_2) = stack_1FFFFC;
				MEM32(eax_2 + 8u) = edi;
				MEM32(eax_2 + 0xCu) = 0x3F800000u;
				MEM32(eax_2 + 0x10u) = vcSprite_colour_top_left(vc_sprite);
				MEM32(eax_2 + 0x14u) = vcSprite_u_left_BITS(vc_sprite);
				MEM32(eax_2 + 0x18u) = vcSprite_v_top_BITS(vc_sprite);
				MEMF(eax_2 + 0x1Cu) = (float)f0;
				MEM32(eax_2 + 0x20u) = stack_200000;
				MEM32(eax_2 + 0x24u) = edi;
				MEM32(eax_2 + 0x28u) = 0x3F800000u;
				MEM32(eax_2 + 0x2Cu) = vcSprite_colour_top_right(vc_sprite);
				MEM32(eax_2 + 0x30u) = vcSprite_u_right_BITS(vc_sprite);
				MEM32(eax_2 + 0x34u) = vcSprite_v_top_BITS(vc_sprite);
				ecx = eax_2 + 0x1Cu;
				MEMF(ecx + 0x1Cu) = (float)f0;
				ecx += 0x1Cu;
				MEM32(ecx + 8u) = edi;
				f0 = x87_round(x87_float(stack) + x87_float(stack_200000));
				MEM32(ecx + 0xCu) = 0x3F800000u;
				ecx += 0x1Cu;
				MEMF(ecx - 0x18u) = (float)f0;
				MEM32(ecx - 0xCu) = vcSprite_colour_bottom_right(vc_sprite);
				MEM32(ecx - 8u) = vcSprite_u_right_BITS(vc_sprite);
				MEM32(ecx - 4u) = vcSprite_v_bottom_BITS(vc_sprite);
				MEMF(ecx + 4u) = (float)f0;
				MEM32(ecx) = stack_1FFFFC;
				MEM32(ecx + 8u) = edi;
				MEM32(ecx + 0xCu) = 0x3F800000u;
				MEM32(ecx + 0x10u) = vcSprite_colour_bottom_left(vc_sprite);
				MEM32(ecx + 0x14u) = vcSprite_u_left_BITS(vc_sprite);
				*p_edx = vcSprite_v_bottom_BITS(vc_sprite);
				push_pointer = eax_2 + 0x70u;
				MEM32(ecx + 0x18u) = *p_edx;
				eax = D3DEndPushBlock(push_pointer);
			}
		}
	}
	ecx = stack;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Rotates the object's quad corners by arg3 degrees (x87_cos/x87_sin of arg3*0.017453292), offsets them
   by arg1/arg2, and pushes the four vertices through D3DDevice_BeginPush_4/D3DDevice_EndPush after
   TextureStageBind/VertexShaderSetCurrent and the vcObjectCacheHandle lookup. */
void QuadDrawRotated(uint32_t element, uint32_t x, uint32_t y, uint32_t degrees, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t dword_count = 0, eax = 0, ecx = 0, edi = 0, ignored = 0, ignored_3 = 0, push_pointer = 0, shader = 0, stage = 0, texture = 0, texture_2 = 0, vc_sprite = 0;
	uint32_t stack_C = 0, stack = 0, stack_1C = 0, stack_20 = 0, stack_2C = 0, stack_30 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, saved_edi = 0, stack_60 = 0, stack_1FFFF4 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, t1 = 0, t2 = 0;

	stack_200000 = element;
	stack_1FFFFC = x;
	stack_1FFFF4 = degrees;
	f0 = x87_round(x87_float(stack_1FFFF4) * 0.017453292f);
	vc_sprite = stack_200000;
	texture = vcSprite_texture(vc_sprite);
	edi = 0u;
	t1 = x87_cos(f0);
	f1 = f0;
	f0 = t1;
	f1 = x87_sin(f1);
	f2 = x87_round((double)vcSprite_offset_x(vc_sprite) * (double)vcSprite_scale(vc_sprite));
	f3 = x87_round((double)vcSprite_offset_y(vc_sprite) * (double)vcSprite_scale(vc_sprite));
	stack_200000 = float_to_bits((float)x87_round(x87_round((double)vcSprite_width(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + f2));
	stack_48 = float_to_bits((float)x87_round(x87_round((double)vcSprite_height(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + f3));
	stack_4C = float_to_bits((float)x87_round(x87_round(f2 * f0) + x87_float(stack_1FFFFC)));
	stack_1FFFF4 = float_to_bits((float)x87_round(f3 * f1));
	stack_40 = float_to_bits((float)x87_round(x87_float(stack_4C) - x87_float(stack_1FFFF4)));
	t2 = f3;
	stack_44 = float_to_bits((float)x87_round(f2 * f1));
	f2 = x87_round(t2 * f0);
	stack_3C = float_to_bits((float)x87_round(x87_round(x87_float(stack_44) + f2) + x87_float(y)));
	f3 = x87_round(x87_round(x87_float(stack_200000) * f0) + x87_float(stack_1FFFFC));
	stack_1FFFFC = float_to_bits((float)f3);
	stack_30 = float_to_bits((float)x87_round(f3 - x87_float(stack_1FFFF4)));
	f3 = x87_round(x87_float(stack_200000) * f1);
	stack_200000 = float_to_bits((float)f3);
	stack_2C = float_to_bits((float)x87_round(x87_round(f3 + f2) + x87_float(y)));
	stack_1FFFF4 = float_to_bits((float)x87_round(x87_float(stack_48) * f1));
	stack_20 = float_to_bits((float)x87_round(x87_float(stack_4C) - x87_float(stack_1FFFF4)));
	f0 = x87_round(f0 * x87_float(stack_48));
	stack_1C = float_to_bits((float)x87_round(x87_round(x87_float(stack_44) + f0) + x87_float(y)));
	stack = float_to_bits((float)x87_round(x87_float(stack_1FFFFC) - x87_float(stack_1FFFF4)));
	stack_C = float_to_bits((float)x87_round(x87_round(f0 + x87_float(stack_200000)) + x87_float(y)));
	if (texture != vcObjectCacheHandle)
	{
		if (texture == edi || (texture & ~0xFFFFFFu) != 0u)
		{
			saved_edi = edi;
			stack_60 = edi;
		}
		else
		{
			vcObjectCacheHandle = texture;
			eax = MEM32((texture & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(texture >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			if (eax != edi)
			{
				saved_edi = edi;
				stack_60 = eax;
			}
			else
			{
				saved_edi = edi;
				stack_60 = edi;
			}
		}
	}
	else
	{
		eax = vcObjectCacheData;
		if (eax != edi)
		{
			saved_edi = edi;
			stack_60 = eax;
		}
		else
		{
			saved_edi = edi;
			stack_60 = edi;
		}
	}
	texture_2 = stack_60;
	stage = saved_edi;
	TextureStageBind(0u, texture_2, stage);
	shader = 0x144u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_3);
	dword_count = 0x21u;
	eax = x86_call(D3DDevice_BeginPush_4, 0x00126B60u, 1, dword_count);
	MEM32(eax) = 0x417FCu;
	MEM32(eax + 4u) = 8u;
	MEM32(eax + 8u) = 0x40701818u;
	MEM32(eax + 0xCu) = stack_40;
	MEM32(eax + 0x14u) = edi;
	MEM32(eax + 0x10u) = stack_3C;
	MEM32(eax + 0x18u) = 0x3F800000u;
	MEM32(eax + 0x1Cu) = vcSprite_colour_top_left(vc_sprite);
	MEM32(eax + 0x20u) = vcSprite_u_left_BITS(vc_sprite);
	MEM32(eax + 0x24u) = vcSprite_v_top_BITS(vc_sprite);
	MEM32(eax + 0x28u) = stack_30;
	MEM32(eax + 0x2Cu) = stack_2C;
	MEM32(eax + 0x30u) = edi;
	MEM32(eax + 0x34u) = 0x3F800000u;
	MEM32(eax + 0x38u) = vcSprite_colour_top_right(vc_sprite);
	MEM32(eax + 0x3Cu) = vcSprite_u_right_BITS(vc_sprite);
	MEM32(eax + 0x40u) = vcSprite_v_top_BITS(vc_sprite);
	ecx = eax + 0x28u;
	MEM32(ecx + 0x1Cu) = stack;
	MEM32(ecx + 0x20u) = stack_C;
	MEM32(ecx + 0x24u) = edi;
	MEM32(ecx + 0x28u) = 0x3F800000u;
	MEM32(ecx + 0x2Cu) = vcSprite_colour_bottom_right(vc_sprite);
	ecx += 0x1Cu;
	MEM32(ecx + 0x14u) = vcSprite_u_right_BITS(vc_sprite);
	MEM32(ecx + 0x18u) = vcSprite_v_bottom_BITS(vc_sprite);
	ecx += 0x1Cu;
	MEM32(ecx) = stack_20;
	MEM32(ecx + 4u) = stack_1C;
	MEM32(ecx + 8u) = edi;
	MEM32(ecx + 0xCu) = 0x3F800000u;
	MEM32(ecx + 0x10u) = vcSprite_colour_bottom_left(vc_sprite);
	MEM32(ecx + 0x14u) = vcSprite_u_left_BITS(vc_sprite);
	MEM32(ecx + 0x18u) = vcSprite_v_bottom_BITS(vc_sprite);
	MEM32(eax + 0x7Cu) = 0x417FCu;
	MEM32(eax + 0x80u) = edi;
	push_pointer = eax + 0x84u;
	x86_call(D3DDevice_EndPush, 0x00126C31u, 1, push_pointer);
	eax = g_eax;
	ecx = g_ecx;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Stores a float at the object's +0x10 offset and arg2 at +0x14, the x/y offset fields the quad drawing
   uses. */
void QuadSetOffset(uint32_t element, uint32_t offset_x, uint32_t offset_y)
{
	uint32_t ui_element = 0;

	ui_element = element;
	UiElement_offset_x(ui_element) = (float)x87_float(offset_x);
	UiElement_offset_y_BITS(ui_element) = offset_y;
}

/* Sets the object's x and y offsets (+0x10/+0x14) to minus half of its width and height (fields
   +8/+0xC), centering the quad. */
uint32_t QuadCenterOrigin(uint32_t element)
{
	uint32_t ui_element = 0;

	ui_element = element;
	UiElement_offset_x(ui_element) = (float)x87_round((double)UiElement_width(ui_element) * -0.5);
	UiElement_offset_y(ui_element) = (float)x87_round((double)UiElement_height(ui_element) * -0.5);
	return ui_element;
}

/* Writes arg1 into the four consecutive fields at +0x2C..+0x38 of a UI element, the fields UiElementInit
   initializes to 0xFFFFFFFF. */
uint32_t UiElementSetColor(uint32_t element, uint32_t color)
{
	uint32_t color_2 = 0, ui_element = 0;

	color_2 = color;
	ui_element = element;
	UiElement_colors(ui_element)[0] = color_2;
	UiElement_colors(ui_element)[1] = color_2;
	UiElement_colors(ui_element)[2] = color_2;
	UiElement_colors(ui_element)[3] = color_2;
	return color_2;
}

/* Initializes a UI element from an object and an int/float argument, setting its field defaults and
   refcounting the object with vcObjectAddRef and vcObjectRelease. */
uint32_t UiElementInit(uint32_t element, uint32_t object, uint32_t width, uint32_t height)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_2 = 0, object_3 = 0, ui_element = 0;

	ui_element = element;
	UiElement_height_BITS(ui_element) = height;
	UiElement_width(ui_element) = (float)x87_float(width);
	object_2 = object;
	UiElement_scale_BITS(ui_element) = 0x3F800000u;
	UiElement_u1_BITS(ui_element) = 0x3F800000u;
	UiElement_v1_BITS(ui_element) = 0x3F800000u;
	handle = object_2;
	UiElement_offset_x_BITS(ui_element) = 0u;
	UiElement_offset_y_BITS(ui_element) = 0u;
	UiElement_u0_BITS(ui_element) = 0u;
	UiElement_v0_BITS(ui_element) = 0u;
	UiElement_colors(ui_element)[0] = 0xFFFFFFFFu;
	UiElement_colors(ui_element)[1] = 0xFFFFFFFFu;
	UiElement_colors(ui_element)[2] = 0xFFFFFFFFu;
	UiElement_colors(ui_element)[3] = 0xFFFFFFFFu;
	x86_call(vcObjectAddRef_entry, 0x00126D6Au, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	object_3 = UiElement_object(ui_element);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x00126D72u, 1, object_3);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	UiElement_object(ui_element) = object_2;
	if (object_2 != 0u)
	{
		handle = object_2;
		eax = vcObjectHandleGetData(handle);
	}
	return eax;
}

/* Computes normalized bounds for a UI element from its rect and vcTextureGetWidth/vcTextureGetHeight of
   its object, then applies them with UiElementInit and Vector2Copy. */
uint32_t UiElementSetBoundsFromObject(uint32_t eax, uint32_t element, uint32_t object, uint32_t rect, uint32_t flip_x, uint32_t flip_y)
{
	uint32_t eax_2 = 0, edi = 0, esi = 0, handle = 0, height = 0, out = 0, rect_2 = 0, vector = 0, width = 0;
	uint32_t stack = 0, stack_18 = 0, saved_eax = 0, saved_flip_y = 0, saved_flip_x = 0, stack_1FFFFC = 0, saved_element = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x10u;
	saved_element = element;
	stack_1FFFFC = object;
	saved_flip_x = flip_x;
	saved_flip_y = flip_y;
	edi = stack_1FFFFC;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x10u;
		return eax;
	}
	rect_2 = rect;
	stack_1FFFFC = MEM32(rect_2 + 8u) - MEM32(rect_2);
	f0 = (double)(int32_t)stack_1FFFFC;
	stack_1FFFFC = MEM32(rect_2 + 0xCu) - MEM32(rect_2 + 4u);
	stack = float_to_bits((float)f0);
	handle = edi;
	stack_18 = float_to_bits((float)(double)(int32_t)stack_1FFFFC);
	eax_2 = vcTextureGetWidth(handle);
	stack_1FFFFC = eax_2;
	handle = edi;
	stack_1FFFFC = float_to_bits((float)x87_round(1.0 / (double)(int32_t)stack_1FFFFC));
	eax_2 = vcTextureGetHeight(handle);
	saved_eax = eax_2;
	f0 = x87_round(1.0 / (double)(int32_t)saved_eax);
	f1 = x87_round((double)(int32_t)MEM32(rect_2) * x87_float(stack_1FFFFC));
	if (saved_flip_x == 0u)
	{
		MEMF(g_esp) = (float)f1;
		MEMF(g_esp + 8u) = (float)x87_round((double)(int32_t)MEM32(rect_2 + 8u) * x87_float(stack_1FFFFC));
	}
	else
	{
		MEMF(g_esp + 8u) = (float)f1;
		MEMF(g_esp) = (float)x87_round((double)(int32_t)MEM32(rect_2 + 8u) * x87_float(stack_1FFFFC));
	}
	f1 = x87_round((double)(int32_t)MEM32(rect_2 + 4u) * f0);
	if (saved_flip_y == 0u)
	{
		MEMF(g_esp + 4u) = (float)f1;
		MEMF(g_esp + 0xCu) = (float)x87_round((double)(int32_t)MEM32(rect_2 + 0xCu) * f0);
	}
	else
	{
		MEMF(g_esp + 0xCu) = (float)f1;
		MEMF(g_esp + 4u) = (float)x87_round((double)(int32_t)MEM32(rect_2 + 0xCu) * f0);
	}
	esi = saved_element;
	height = stack_18;
	width = stack;
	object = edi;
	element = esi;
	UiElementInit(element, object, width, height);
	vector = g_esp;
	out = esi + 0x1Cu;
	Vector2Copy(out, vector);
	vector = g_esp + 8u;
	out = esi + 0x24u;
	eax = Vector2Copy(out, vector);
	g_esp = g_esp + 0x10u;
	return eax;
}

void QuadDrawClipped_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	QuadDrawClipped(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void QuadDrawRotated_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	QuadDrawRotated(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void QuadSetOffset_entry(void)
{
	QuadSetOffset(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void QuadCenterOrigin_entry(void)
{
	g_eax = QuadCenterOrigin(ARG32(0));
	g_esp += 4u;
}

void UiElementSetColor_entry(void)
{
	g_eax = UiElementSetColor(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void UiElementInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = UiElementInit(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void UiElementSetBoundsFromObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = UiElementSetBoundsFromObject(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
