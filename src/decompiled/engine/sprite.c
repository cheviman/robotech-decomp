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
	uint32_t edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, texture_record = 0, vc_sprite = 0, vertex = 0, vertices = 0;
	uint32_t stage = 0, texture = 0;
	float stack = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vc_sprite = element;
	stack_1FFFFC = (float)x87_round(x87_round((double)vcSprite_offset_x(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + x87_float(x));
	stack_200000 = (float)x87_round(x87_round((double)vcSprite_offset_y(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + x87_float(y));
	stack_1FFFF8 = (float)x87_round((double)vcSprite_width(vc_sprite) * (double)vcSprite_scale(vc_sprite));
	stack = (float)x87_round((double)vcSprite_height(vc_sprite) * (double)vcSprite_scale(vc_sprite));
	f0 = (double)(int32_t)vcRect_right(vcViewportRect_VA);
	t1 = stack_1FFFFC;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		f0 = x87_round((double)(int32_t)vcRect_left(vcViewportRect_VA) - stack_1FFFF8);
		t2 = stack_1FFFFC;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (!(f0 > t2))
		{
			f0 = (double)(int32_t)vcRect_bottom(vcViewportRect_VA);
			t3 = stack_200000;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (!(f0 < t3))
			{
				f0 = x87_round((double)(int32_t)vcRect_top(vcViewportRect_VA) - stack);
				t4 = stack_200000;
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
				if (f0 > t4)
				{
					*p_ecx = float_to_bits(stack);
					*p_eax = eax;
					return;
				}
				texture_record = vcSprite_texture(vc_sprite);
				vcObjectCacheResolve(&texture_record, &ignored);
				edi = 0u;
				stage = 0u;
				if (texture_record != 0u)
					texture = texture_record;
				else
					texture = edi;
				TextureStageBind(ignored, texture, stage);
				VertexShaderSetCurrent(0x144u, &ignored_2, &ignored_3);
				vertices = D3DBeginPushBlock(4u, 0x1Cu, 8u);
				f0 = x87_round((double)stack_1FFFF8 + stack_1FFFFC);
				ScreenVertex_y(vertices) = stack_200000;
				ScreenVertex_x(vertices) = stack_1FFFFC;
				ScreenVertex_z(vertices) = 0.0f;
				ScreenVertex_rhw(vertices) = 1.0;
				ScreenVertex_colour(vertices) = vcSprite_colour_top_left(vc_sprite);
				ScreenVertex_u(vertices) = vcSprite_u_left(vc_sprite);
				ScreenVertex_v(vertices) = vcSprite_v_top(vc_sprite);
				MEMF(vertices + 0x1Cu) = (float)f0;
				MEMF(vertices + 0x20u) = stack_200000;
				MEM32(vertices + 0x24u) = edi;
				MEM32(vertices + 0x28u) = 0x3F800000u;
				MEM32(vertices + 0x2Cu) = vcSprite_colour_top_right(vc_sprite);
				MEMF(vertices + 0x30u) = vcSprite_u_right(vc_sprite);
				MEMF(vertices + 0x34u) = vcSprite_v_top(vc_sprite);
				vertex = vertices + 0x1Cu;
				MEMF(vertex + 0x1Cu) = (float)f0;
				vertex += 0x1Cu;
				MEM32(vertex + 8u) = edi;
				f0 = x87_round((double)stack + stack_200000);
				MEM32(vertex + 0xCu) = 0x3F800000u;
				vertex += 0x1Cu;
				MEMF(vertex - 0x18u) = (float)f0;
				MEM32(vertex - 0xCu) = vcSprite_colour_bottom_right(vc_sprite);
				MEMF(vertex - 8u) = vcSprite_u_right(vc_sprite);
				MEMF(vertex - 4u) = vcSprite_v_bottom(vc_sprite);
				MEMF(vertex + 4u) = (float)f0;
				MEMF(vertex) = stack_1FFFFC;
				MEM32(vertex + 8u) = edi;
				MEM32(vertex + 0xCu) = 0x3F800000u;
				MEM32(vertex + 0x10u) = vcSprite_colour_bottom_left(vc_sprite);
				MEMF(vertex + 0x14u) = vcSprite_u_left(vc_sprite);
				*p_edx = vcSprite_v_bottom_BITS(vc_sprite);
				MEM32(vertex + 0x18u) = *p_edx;
				eax = D3DEndPushBlock(vertices + 0x70u);
			}
		}
	}
	*p_ecx = float_to_bits(stack);
	*p_eax = eax;
}

/* Rotates the object's quad corners by arg3 degrees (x87_cos/x87_sin of arg3*0.017453292), offsets them
   by arg1/arg2, and pushes the four vertices through D3DDevice_BeginPush_4/D3DDevice_EndPush after
   TextureStageBind/VertexShaderSetCurrent and the vcObjectCacheHandle lookup. */
void QuadDrawRotated(uint32_t element, uint32_t x, uint32_t y, uint32_t degrees, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t edi = 0, ignored = 0, ignored_3 = 0, texture = 0, texture_record = 0, vc_sprite = 0, vertex = 0, vertices = 0;
	uint32_t stage = 0, texture_3 = 0;
	float stack_C = 0, stack = 0, stack_1C = 0, stack_20 = 0, stack_2C = 0, stack_30 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, stack_1FFFF4 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0;

	f0 = x87_round(x87_float(degrees) * 0.017453292f);
	vc_sprite = element;
	texture = vcSprite_texture(vc_sprite);
	edi = 0u;
	f1 = f0;
	f0 = x87_cos(f0);
	f1 = x87_sin(f1);
	f2 = x87_round((double)vcSprite_offset_x(vc_sprite) * (double)vcSprite_scale(vc_sprite));
	f3 = x87_round((double)vcSprite_offset_y(vc_sprite) * (double)vcSprite_scale(vc_sprite));
	stack_200000 = (float)x87_round(x87_round((double)vcSprite_width(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + f2);
	stack_48 = (float)x87_round(x87_round((double)vcSprite_height(vc_sprite) * (double)vcSprite_scale(vc_sprite)) + f3);
	stack_4C = (float)x87_round(x87_round(f2 * f0) + x87_float(x));
	stack_1FFFF4 = (float)x87_round(f3 * f1);
	stack_40 = (float)x87_round((double)stack_4C - stack_1FFFF4);
	stack_44 = (float)x87_round(f2 * f1);
	f2 = x87_round(f3 * f0);
	stack_3C = (float)x87_round(x87_round(stack_44 + f2) + x87_float(y));
	f3 = x87_round(x87_round(stack_200000 * f0) + x87_float(x));
	stack_1FFFFC = (float)f3;
	stack_30 = (float)x87_round(f3 - stack_1FFFF4);
	f3 = x87_round(stack_200000 * f1);
	stack_2C = (float)x87_round(x87_round(f3 + f2) + x87_float(y));
	stack_1FFFF4 = (float)x87_round(stack_48 * f1);
	stack_20 = (float)x87_round((double)stack_4C - stack_1FFFF4);
	f0 = x87_round(f0 * stack_48);
	stack_1C = (float)x87_round(x87_round(stack_44 + f0) + x87_float(y));
	stack = (float)x87_round((double)stack_1FFFFC - stack_1FFFF4);
	stack_C = (float)x87_round(x87_round(f0 + (float)f3) + x87_float(y));
	if (texture != vcObjectCacheHandle)
	{
		if (texture == edi || (texture & ~0xFFFFFFu) != 0u)
		{
			stage = edi;
			texture_3 = edi;
		}
		else
		{
			vcObjectCacheHandle = texture;
			texture_record = MEM32((texture & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(texture >> 16)));
			vcObjectCacheData = texture_record;
			if (texture_record != edi)
			{
				stage = edi;
				texture_3 = texture_record;
			}
			else
			{
				stage = edi;
				texture_3 = edi;
			}
		}
	}
	else
	{
		texture_record = vcObjectCacheData;
		if (texture_record != edi)
		{
			stage = edi;
			texture_3 = texture_record;
		}
		else
		{
			stage = edi;
			texture_3 = edi;
		}
	}
	TextureStageBind(0u, texture_3, stage);
	VertexShaderSetCurrent(0x144u, &ignored, &ignored_3);
	vertices = x86_call(D3DDevice_BeginPush_4, 0x00126B60u, 1, 0x21u);
	MEM32(vertices) = 0x417FCu;
	MEM32(vertices + 4u) = 8u;
	MEM32(vertices + 8u) = 0x40701818u;
	MEMF(vertices + 0xCu) = stack_40;
	MEM32(vertices + 0x14u) = edi;
	MEMF(vertices + 0x10u) = stack_3C;
	MEM32(vertices + 0x18u) = 0x3F800000u;
	MEM32(vertices + 0x1Cu) = vcSprite_colour_top_left(vc_sprite);
	MEMF(vertices + 0x20u) = vcSprite_u_left(vc_sprite);
	MEMF(vertices + 0x24u) = vcSprite_v_top(vc_sprite);
	MEMF(vertices + 0x28u) = stack_30;
	MEMF(vertices + 0x2Cu) = stack_2C;
	MEM32(vertices + 0x30u) = edi;
	MEM32(vertices + 0x34u) = 0x3F800000u;
	MEM32(vertices + 0x38u) = vcSprite_colour_top_right(vc_sprite);
	MEMF(vertices + 0x3Cu) = vcSprite_u_right(vc_sprite);
	MEMF(vertices + 0x40u) = vcSprite_v_top(vc_sprite);
	vertex = vertices + 0x28u;
	MEMF(vertex + 0x1Cu) = stack;
	MEMF(vertex + 0x20u) = stack_C;
	MEM32(vertex + 0x24u) = edi;
	MEM32(vertex + 0x28u) = 0x3F800000u;
	MEM32(vertex + 0x2Cu) = vcSprite_colour_bottom_right(vc_sprite);
	vertex += 0x1Cu;
	MEMF(vertex + 0x14u) = vcSprite_u_right(vc_sprite);
	MEMF(vertex + 0x18u) = vcSprite_v_bottom(vc_sprite);
	vertex += 0x1Cu;
	MEMF(vertex) = stack_20;
	MEMF(vertex + 4u) = stack_1C;
	MEM32(vertex + 8u) = edi;
	MEM32(vertex + 0xCu) = 0x3F800000u;
	MEM32(vertex + 0x10u) = vcSprite_colour_bottom_left(vc_sprite);
	MEMF(vertex + 0x14u) = vcSprite_u_left(vc_sprite);
	MEMF(vertex + 0x18u) = vcSprite_v_bottom(vc_sprite);
	MEM32(vertices + 0x7Cu) = 0x417FCu;
	MEM32(vertices + 0x80u) = edi;
	x86_call(D3DDevice_EndPush, 0x00126C31u, 1, vertices + 0x84u);
	*p_eax = g_eax;
	*p_ecx = g_ecx;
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
	uint32_t object_2 = 0, result = 0, ui_element = 0;

	ui_element = element;
	UiElement_height_BITS(ui_element) = height;
	UiElement_width(ui_element) = (float)x87_float(width);
	object_2 = object;
	UiElement_scale(ui_element) = 1.0;
	UiElement_u1(ui_element) = 1.0;
	UiElement_v1(ui_element) = 1.0;
	UiElement_offset_x(ui_element) = 0.0f;
	UiElement_offset_y(ui_element) = 0.0f;
	UiElement_u0(ui_element) = 0.0f;
	UiElement_v0(ui_element) = 0.0f;
	UiElement_colors(ui_element)[0] = 0xFFFFFFFFu;
	UiElement_colors(ui_element)[1] = 0xFFFFFFFFu;
	UiElement_colors(ui_element)[2] = 0xFFFFFFFFu;
	UiElement_colors(ui_element)[3] = 0xFFFFFFFFu;
	result = vcObjectAddRef(object_2);
	g_eax = result;
	result = vcObjectRelease(UiElement_object(ui_element));
	UiElement_object(ui_element) = object_2;
	if (object_2 != 0u)
		result = vcObjectHandleGetData(object_2);
	return result;
}

typedef volatile struct
{
	float vector2_x;
	float vector2_y;
	float vector2_x_2;
	float vector2_y_2;
} UiElementSetBoundsFromObject_Locals;

/* Computes normalized bounds for a UI element from its rect and vcTextureGetWidth/vcTextureGetHeight of
   its object, then applies them with UiElementInit and Vector2Copy. */
uint32_t UiElementSetBoundsFromObject(uint32_t eax, uint32_t element, uint32_t object, uint32_t rect, uint32_t flip_x, uint32_t flip_y)
{
	UiElementSetBoundsFromObject_Locals *local = NULL;
	uint32_t frame = 0, height = 0, object_2 = 0, quad = 0, vc_rect = 0, width = 0;
	uint32_t element_2 = 0;
	float width_3 = 0, height_3 = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (UiElementSetBoundsFromObject_Locals *)XBOX_PTR(frame);
	element_2 = element;
	object_2 = object;
	if (object_2 == 0u)
	{
		g_esp = g_esp + 0x10u;
		return eax;
	}
	vc_rect = rect;
	width_3 = (float)(double)(int32_t)((uint32_t)vcRect_right(vc_rect) - vcRect_left(vc_rect));
	height_3 = (float)(double)(int32_t)((uint32_t)vcRect_bottom(vc_rect) - vcRect_top(vc_rect));
	width = vcTextureGetWidth(object_2);
	stack_1FFFFC = (float)x87_round(1.0 / (double)(int32_t)width);
	height = vcTextureGetHeight(object_2);
	f0 = x87_round(1.0 / (double)(int32_t)height);
	f1 = x87_round((double)(int32_t)vcRect_left(vc_rect) * stack_1FFFFC);
	if (flip_x == 0u)
	{
		local->vector2_x = (float)f1;
		local->vector2_x_2 = (float)x87_round((double)(int32_t)vcRect_right(vc_rect) * stack_1FFFFC);
	}
	else
	{
		local->vector2_x_2 = (float)f1;
		local->vector2_x = (float)x87_round((double)(int32_t)vcRect_right(vc_rect) * stack_1FFFFC);
	}
	f1 = x87_round((double)(int32_t)vcRect_top(vc_rect) * f0);
	if (flip_y == 0u)
	{
		local->vector2_y = (float)f1;
		local->vector2_y_2 = (float)x87_round((double)(int32_t)vcRect_bottom(vc_rect) * f0);
	}
	else
	{
		local->vector2_y_2 = (float)f1;
		local->vector2_y = (float)x87_round((double)(int32_t)vcRect_bottom(vc_rect) * f0);
	}
	quad = element_2;
	UiElementInit(quad, object_2, float_to_bits(width_3), float_to_bits(height_3));
	Vector2Copy(quad + 0x1Cu, frame);
	eax = Vector2Copy(quad + 0x24u, frame + 8u);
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
