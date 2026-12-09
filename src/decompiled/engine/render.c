/**
 *    Name:        engine/render.c
 *    Description: the engine's renderer: its default states, vertex shaders and vertex buffers
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* One sentence: starts a D3DDevice_BeginPush_4 push buffer for (arg0*arg1)>>2 dwords, writes the 0x417FC
   command, arg2 and a packed count/size header, and returns the following write pointer. */
uint32_t D3DBeginPushBlock(uint32_t vertex_count, uint32_t vertex_size, uint32_t primitive_type)
{
	uint32_t dword_count = 0, eax = 0, esi = 0;

	esi = (int32_t)(vertex_count * vertex_size) >> 2;
	dword_count = esi + 5u;
	eax = x86_call(D3DDevice_BeginPush_4, 0x0010CF46u, 1, dword_count);
	MEM32(eax + 8u) = (esi << 18) + 0x40001818u;
	MEM32(eax) = 0x417FCu;
	MEM32(eax + 4u) = primitive_type;
	eax += 0xCu;
	return eax;
}

/* One sentence: ends the push buffer started by D3DBeginPushBlock by writing the 0x417FC command and a
   zero, then calls D3DDevice_EndPush. */
uint32_t D3DEndPushBlock(uint32_t push_pointer)
{
	uint32_t eax = 0, ignored = 0;

	eax = push_pointer;
	MEM32(eax) = 0x417FCu;
	MEM32(eax + 4u) = 0u;
	push_pointer = eax + 8u;
	x86_call(D3DDevice_EndPush, 0x0010CF8Au, 1, push_pointer);
	eax = g_eax;
	ignored = g_ecx;
	return eax;
}

/* Empties the two object lists of a screen's scene before a frame is rendered: zeroes their counts
   (+0x2D0 and +0x2D4) and notes vcGameTime at +0x2B8. GameFrameProcess, GameFrameRender,
   LoadingScreenRender and PlayerViewRender call it, then CameraSortDrawLists. */
void ObjectListsReset(uint32_t camera)
{
	uint32_t eax = 0, edx = 0;

	eax = camera;
	edx = eax + 0x2D0u;
	MEM32(edx) = 0u;
	MEM32(edx + 4u) = 0u;
	Camera_time(eax) = vcGameTime;
}

/* grows the per-index array at arg0+arg1*4 (count at 0x2D0, capacity at 0x2D8, data at 0x2E0, pointer
   array at 0x2E8) with crt_calloc/crt_free and returns the new 0x5C-byte, zeroed element. */
uint32_t ArrayAppendSlot(uint32_t edx, uint32_t arg0, uint32_t list_index)
{
	uint8_t eax_2 = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0, stack = 0;

	ebx = arg0;
	ebp = list_index;
	eax = MEM32(ebx + ebp * 4u + 0x2D0u);
	ecx = MEM32(ebx + ebp * 4u + 0x2D8u);
	saved_eax = eax;
	if (eax != ecx)
	{
		ecx = MEM32(ebx + ebp * 4u + 0x2E0u);
		MEM32(ebx + ebp * 4u + 0x2D0u) = MEM32(ebx + ebp * 4u + 0x2D0u) + 1u;
		eax = eax * 0x5Cu + ecx;
		return eax;
	}
	if (ecx == 0u)
	{
		stack = 0x400u;
		esi = 0x400u;
	}
	else
	{
		esi = ecx * 2u;
		stack = esi;
	}
	size = 0x5Cu;
	count = esi;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112F5Au, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edi = eax;
	size = 4u;
	count = esi;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112F68u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = MEM32(ebx + ebp * 4u + 0x2E0u);
	ecx = MEM32(ebx + ebp * 4u + 0x2D8u) * 0x5Cu;
	saved_eax_2 = eax;
	eax_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_movs32(edi, esi, ecx);
	x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, eax_2 & 3u);
	ptr = MEM32(ebx + ebp * 4u + 0x2E0u);
	g_edx = edx;
	x86_call(crt_free, 0x00112F98u, 1, ptr);
	ignored_2 = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edx_2 = MEM32(ebx + ebp * 4u + 0x2E8u);
	ptr = edx_2;
	g_edx = edx_2;
	x86_call(crt_free, 0x00112FA5u, 1, ptr);
	ignored_2 = g_eax;
	ignored = g_ecx;
	edx_2 = g_edx;
	MEM32(ebx + ebp * 4u + 0x2E0u) = edi;
	eax = saved_eax;
	MEM32(ebx + ebp * 4u + 0x2E8u) = saved_eax_2;
	MEM32(ebx + ebp * 4u + 0x2D8u) = stack;
	ecx = MEM32(ebx + ebp * 4u + 0x2E0u);
	MEM32(ebx + ebp * 4u + 0x2D0u) = MEM32(ebx + ebp * 4u + 0x2D0u) + 1u;
	eax = eax * 0x5Cu + ecx;
	return eax;
}

/* Sets the screen time to vcGameTime, sets the viewport with vcScreenSetViewport, calls ViewTransformSet
   and WorldTransformSet, and returns the fields at +0x2AC and +0x2A4. */
void ScreenUpdate(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t esi = 0, ignored = 0, matrix = 0, rect = 0;

	esi = camera;
	rect = esi + 0x2C0u;
	Camera_time(esi) = vcGameTime;
	x86_call(vcScreenSetViewport_entry, 0x0011303Cu, 1, rect);
	ignored = g_edx;
	matrix = esi + 0x1D0u;
	ViewTransformSet(matrix);
	DoNothing();
	matrix = esi + 0x150u;
	WorldTransformSet(matrix);
	*p_eax = Camera_near_plane_BITS(esi);
	*p_ecx = Camera_half_height_BITS(esi);
	DoNothing();
}

/* stores vcGameTime into arg0+0x2B8, calls ScreenUpdate, and returns RenderStatesApplyCached. */
uint32_t ScreenFrameUpdate(uint32_t camera)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = camera;
	camera = eax;
	Camera_time(eax) = vcGameTime;
	ScreenUpdate(camera, &ignored, &ignored_2);
	return RenderStatesApplyCached();
}

/* Only jumps to DoNothing: a second entry of it that eight places of the frame, the render, the loading
   screen and the shutdown call (PlayerViewRender, GameFrameProcess, GameFrameRender, ScreenRenderFrame,
   GameShutdownSubsystems, GameSystemsShutdown, LoadingScreenRender, PlayerViewRenderFrame), where the
   retail build left an empty call. */
void DoNothingStub(void)
{
	DoNothing();
}

/* Resets lighting with LightEnableFromObjectLists and render states with RenderStatesSetDefault after
   passing an object to RenderMaterialBind. */
void LightingRenderStatesReset(uint32_t arg0, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t camera = 0, count = 0, ignored = 0, ignored_2 = 0, lights = 0, material = 0, more_lights = 0;

	camera = arg0;
	material = 0u;
	RenderMaterialBind(material, camera, &ignored, &ignored_2);
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	RenderStatesSetDefault(p_eax, p_ecx);
}

/* Calls RenderStatesSetAndGetPrevious and returns the previous render state it reports. */
uint32_t RenderStatesGetPrevious(void)
{
	uint32_t eax = 0, ignored = 0;

	RenderStatesSetAndGetPrevious(&eax, &ignored);
	return eax;
}

/* Sets the transform from arg4/arg5 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws line vertices with DrawLineVertices. */
void LineVerticesDrawTransformed(uint32_t line_start, uint32_t line_end, uint32_t line_color, uint32_t rotation, uint32_t translation, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t color = 0, ecx = 0, end = 0, matrix = 0, rotation_2 = 0, start = 0, translation_2 = 0;
	uint32_t saved_line_end = 0, saved_line_start = 0;

	saved_line_start = line_start;
	saved_line_end = line_end;
	ecx = rotation;
	if (ecx != 0u)
	{
		*p_eax = translation;
		if (*p_eax == 0u)
		{
			matrix = 0u;
			TransformSetOrDefault(matrix);
		}
		else
		{
			translation_2 = *p_eax;
			rotation_2 = ecx;
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_2, translation_2);
		}
		ecx = saved_line_end;
		color = line_color;
		end = ecx;
		start = saved_line_start;
		*p_ecx = ecx;
		DrawLineVertices(start, end, color, p_eax, p_ecx);
		return;
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	ecx = saved_line_end;
	color = line_color;
	end = ecx;
	start = saved_line_start;
	*p_ecx = ecx;
	DrawLineVertices(start, end, color, p_eax, p_ecx);
}

/* Sets the transform from arg4/arg5 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws the line list with DrawLineList. */
void LineListDrawTransformed(uint32_t line_segment, uint32_t line_color, uint32_t end_color, uint32_t rotation, uint32_t translation)
{
	uint32_t color = 0, eax = 0, ecx = 0, end_color_2 = 0, matrix = 0, rotation_2 = 0, segment = 0, translation_2 = 0;
	uint32_t saved_line_color = 0, saved_line_segment = 0;

	saved_line_segment = line_segment;
	saved_line_color = line_color;
	ecx = rotation;
	if (ecx != 0u)
	{
		eax = translation;
		if (eax == 0u)
		{
			matrix = 0u;
			TransformSetOrDefault(matrix);
		}
		else
		{
			translation_2 = eax;
			rotation_2 = ecx;
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_2, translation_2);
		}
		ecx = saved_line_color;
		end_color_2 = end_color;
		color = ecx;
		segment = saved_line_segment;
		DrawLineList(ecx, segment, color, end_color_2);
		return;
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	ecx = saved_line_color;
	end_color_2 = end_color;
	color = ecx;
	segment = saved_line_segment;
	DrawLineList(ecx, segment, color, end_color_2);
}

/* Sets the transform from arg3/arg4 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws the indexed line list with DrawIndexedLineList. */
void IndexedLineListDrawTransformed(uint32_t line_box, uint32_t line_color, uint32_t rotation, uint32_t translation, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t box = 0, color = 0, matrix = 0, rotation_2 = 0, translation_2 = 0;
	uint32_t saved_line_color = 0, saved_line_box = 0;

	saved_line_box = line_box;
	saved_line_color = line_color;
	*p_ecx = rotation;
	if (*p_ecx != 0u)
	{
		*p_eax = translation;
		if (*p_eax != 0u)
		{
			translation_2 = *p_eax;
			rotation_2 = *p_ecx;
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_2, translation_2);
			color = saved_line_color;
			box = saved_line_box;
			DrawIndexedLineList(box, color, p_eax, p_ecx);
			return;
		}
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	color = line_color;
	box = saved_line_box;
	DrawIndexedLineList(box, color, p_eax, p_ecx);
}

/* Clears the render device state with RenderDeviceStateClear and then releases all vertex buffers with
   VertexBufferReleaseAll. */
uint32_t RenderDeviceStateClearAndReleaseVertexBuffers(uint32_t edx)
{
	edx = RenderDeviceStateClear(edx);
	return VertexBufferReleaseAll(edx);
}

/* Sets the render states and the first two texture stages' states to the engine's defaults, on the
   device and in the engine's record of them; then makes the engine's vertex shaders and the shadows'
   render texture and materials. */
uint32_t vcRenderInit(void)
{
	uint32_t cull_mode = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, stage = 0, state = 0, stencil_enable = 0, value = 0, z_enable = 0;

	esi = 1u;
	if (vcRenderStates(143) != 1u)
	{
		z_enable = esi;
		vcRenderStates(143) = esi;
		x86_call(D3DDevice_SetRenderState_ZEnable, 0x00116F7Cu, 1, z_enable);
	}
	if (vcRenderStates(64) != esi)
	{
		edx = esi;
		ecx = 0x4035Cu;
		vcRenderStates(64) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00116F96u, 0);
	}
	edx = 0x203u;
	if (vcRenderStates(57) != 0x203u)
	{
		ecx = 0x40354u;
		vcRenderStates(57) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00116FB4u, 0);
	}
	ebx = 0u;
	if (vcRenderStates(59) != 0u)
	{
		edx = 0u;
		ecx = 0x40304u;
		vcRenderStates(59) = ebx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00116FD1u, 0);
	}
	if (vcRenderStates(60) != esi)
	{
		edx = esi;
		ecx = 0x40300u;
		vcRenderStates(60) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00116FEBu, 0);
	}
	edx = 0x204u;
	if (vcRenderStates(58) != 0x204u)
	{
		ecx = 0x4033Cu;
		vcRenderStates(58) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117009u, 0);
	}
	if (vcRenderStates(61) != 3u)
	{
		edx = 3u;
		ecx = 0x40340u;
		vcRenderStates(61) = 3u;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0011702Bu, 0);
	}
	edx = 0x302u;
	if (vcRenderStates(62) != 0x302u)
	{
		ecx = 0x40344u;
		vcRenderStates(62) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117049u, 0);
	}
	edx = 0x303u;
	if (vcRenderStates(63) != 0x303u)
	{
		ecx = 0x40348u;
		vcRenderStates(63) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117067u, 0);
	}
	edx = 0x1D01u;
	if (vcRenderStates(66) != 0x1D01u)
	{
		ecx = 0x4037Cu;
		vcRenderStates(66) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117085u, 0);
	}
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		cull_mode = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x0011709Fu, 1, cull_mode);
		ignored = g_eax;
		ignored_2 = g_ecx;
	}
	if (vcRenderStates(65) != esi)
	{
		edx = esi;
		ecx = 0x40310u;
		vcRenderStates(65) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x001170B9u, 0);
	}
	if (vcRenderStates(103) != ebx)
	{
		eax = D3D__DirtyFlags | 0x3000u;
		vcRenderStates(103) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(103) = ebx;
	}
	if (vcRenderStates(102) != ebx)
	{
		eax = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(102) = ebx;
	}
	if (vcRenderStates(115) != ebx)
	{
		eax = D3D__DirtyFlags | 0x1000u;
		vcRenderStates(115) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(115) = ebx;
	}
	if (vcRenderStates(144) != ebx)
	{
		stencil_enable = ebx;
		vcRenderStates(144) = ebx;
		x86_call(D3DDevice_SetRenderState_StencilEnable, 0x00117136u, 1, stencil_enable);
	}
	esi = 2u;
	eax = 0x800u;
	if (vcRenderTextureStageStates(14) != 2u)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(14) = esi;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(14) = esi;
	}
	if (vcRenderTextureStageStates(15) != ebx)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(15) = ebx;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(15) = ebx;
	}
	if (vcRenderTextureStageStates(12) != 4u)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(12) = 4u;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(12) = 4u;
	}
	if (vcRenderTextureStageStates(18) != esi)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(18) = esi;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(18) = esi;
	}
	value = ebx;
	state = 0x13u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x001171DCu, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = 4u;
	state = 0x10u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x001171E6u, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = esi;
	state = 3u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x001171EFu, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = esi;
	state = 4u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x001171F8u, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = esi;
	state = 5u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117201u, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = esi;
	state = 3u;
	stage = 1u;
	x86_call(vcRenderSetTextureStageState_entry, 0x0011720Bu, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = esi;
	state = 4u;
	stage = 1u;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117218u, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	value = esi;
	state = 5u;
	stage = 1u;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117222u, 3, stage, state, value);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx = D3DDeviceCreateShaders(edx);
	return ShadowFillMaterialCreate(edx);
}

/* Applies cached render states from vcRenderStates to the D3D device via D3DDevice_SetRenderState_*
   calls and TextureStageStateSet, then calls LightStateArrayClear. */
uint32_t RenderStatesApplyCached(void)
{
	uint32_t back_fill_mode = 0, cull_mode = 0, eax = 0, ecx = 0, edge_anti_alias = 0, edx = 0, fill_mode = 0, ignored = 0, ignored_2 = 0, logic_op = 0, multi_sample_mask = 0, stage = 0, state = 0, stencil_enable = 0, tex_coord_index = 0, yuv_enable = 0, z_bias = 0;
	uint32_t t1 = 0;

	t1 = LevelFogOn;
	eax = vcRenderStates(92);
	if (t1 == 0u)
	{
		if (eax != 0u)
		{
			vcRenderStates(92) = 0u;
			D3D__RenderState(92) = 0u;
			D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
		}
	}
	else if (eax != 1u)
	{
		vcRenderStates(92) = 1u;
		D3D__RenderState(92) = 1u;
		D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
	}
	fill_mode = vcRenderStates(139);
	x86_call(D3DDevice_SetRenderState_FillMode, 0x00117296u, 1, fill_mode);
	back_fill_mode = vcRenderStates(140);
	x86_call(D3DDevice_SetRenderState_BackFillMode, 0x001172A1u, 1, back_fill_mode);
	cull_mode = vcRenderStates(147);
	x86_call(D3DDevice_SetRenderState_CullMode, 0x001172ACu, 1, cull_mode);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = vcRenderStates(65);
	ecx = 0x40310u;
	g_ecx = ecx;
	g_edx = edx;
	ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x001172BCu, 0);
	edx = vcRenderStates(60);
	ecx = 0x40300u;
	g_ecx = ecx;
	g_edx = edx;
	ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x001172CCu, 0);
	edx = vcRenderStates(59);
	ecx = 0x40304u;
	g_ecx = ecx;
	g_edx = edx;
	ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x001172DCu, 0);
	ecx = D3D__DirtyFlags;
	D3D__RenderState(92) = vcRenderStates(92);
	edge_anti_alias = vcRenderStates(151);
	D3D__DirtyFlags = ecx | 0x2000u;
	x86_call(D3DDevice_SetRenderState_EdgeAntiAlias, 0x00117303u, 1, edge_anti_alias);
	stencil_enable = vcRenderStates(144);
	x86_call(D3DDevice_SetRenderState_StencilEnable, 0x0011730Eu, 1, stencil_enable);
	edx = D3D__DirtyFlags;
	D3D__RenderState(102) = vcRenderStates(102);
	multi_sample_mask = vcRenderStates(153);
	D3D__DirtyFlags = edx | 0x1200u;
	x86_call(D3DDevice_SetRenderState_MultiSampleMask, 0x00117335u, 1, multi_sample_mask);
	logic_op = vcRenderStates(150);
	x86_call(D3DDevice_SetRenderState_LogicOp, 0x00117340u, 1, logic_op);
	edx = vcRenderStates(67);
	ecx = 0x40358u;
	g_ecx = ecx;
	g_edx = edx;
	ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117350u, 0);
	yuv_enable = vcRenderStates(160);
	x86_call(D3DDevice_SetRenderState_YuvEnable, 0x0011735Bu, 1, yuv_enable);
	edx = D3D__DirtyFlags;
	D3D__RenderState(103) = vcRenderStates(103);
	z_bias = vcRenderStates(149);
	D3D__DirtyFlags = edx | 0x3000u;
	x86_call(D3DDevice_SetRenderState_ZBias, 0x00117382u, 1, z_bias);
	ignored = g_eax;
	ignored_2 = g_ecx;
	state = 0xCu;
	stage = 0u;
	TextureStageStateSet(stage, state);
	ecx = D3D__DirtyFlags;
	D3D__TextureState(14) = vcRenderTextureStageStates(14);
	D3D__TextureState(16) = vcRenderTextureStageStates(16);
	tex_coord_index = vcRenderTextureStageStates(28);
	stage = 0u;
	D3D__DirtyFlags = ecx | 0x800u | 0x800u;
	x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001173C7u, 2, stage, tex_coord_index);
	ignored_2 = g_ecx;
	state = 0u;
	stage = 0u;
	TextureStageStateSet(stage, state);
	state = 1u;
	stage = 0u;
	TextureStageStateSet(stage, state);
	state = 9u;
	stage = 0u;
	TextureStageStateSet(stage, state);
	state = 0xAu;
	stage = 0u;
	TextureStageStateSet(stage, state);
	state = 0xBu;
	stage = 0u;
	TextureStageStateSet(stage, state);
	state = 4u;
	stage = 0u;
	TextureStageStateSet(stage, state);
	state = 3u;
	stage = 0u;
	TextureStageStateSet(stage, state);
	return LightStateArrayClear();
}

/* Sets default render states (vcRenderStates 59, 64, 57, 92, 102 and texture stage states 12, 28, 60)
   and calls VertexShaderSetCurrent and D3DDevice_SetIndices. */
void RenderStatesSetDefault(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t base_vertex_index = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, index_data = 0, shader = 0, stage = 0, tex_coord_index = 0;

	edi = 1u;
	if (vcRenderStates(59) != 1u)
	{
		edx = edi;
		ecx = 0x40304u;
		vcRenderStates(59) = edi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117432u, 0);
	}
	esi = 0u;
	if (vcRenderStates(64) != 0u)
	{
		edx = 0u;
		ecx = 0x4035Cu;
		vcRenderStates(64) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0011744Fu, 0);
	}
	edx = 0x207u;
	if (vcRenderStates(57) != 0x207u)
	{
		ecx = 0x40354u;
		vcRenderStates(57) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0011746Du, 0);
	}
	if (vcRenderStates(92) != esi)
	{
		eax = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(92) = esi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(92) = esi;
	}
	if (vcRenderStates(102) != esi)
	{
		eax = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = esi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(102) = esi;
	}
	ecx = vcRenderTextureStageStates(12);
	eax = 4u;
	if (ecx != 4u)
	{
		ecx = D3D__DirtyFlags | 0x800u;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(12) = eax;
	}
	if (vcRenderTextureStageStates(28) != esi)
	{
		tex_coord_index = esi;
		stage = esi;
		vcRenderTextureStageStates(28) = esi;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001174F3u, 2, stage, tex_coord_index);
		ecx = g_ecx;
	}
	if (vcRenderTextureStageStates(60) != edi)
	{
		tex_coord_index = edi;
		stage = edi;
		vcRenderTextureStageStates(60) = edi;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00117508u, 2, stage, tex_coord_index);
		ecx = g_ecx;
	}
	shader = 0x144u;
	VertexShaderSetCurrent(shader, &ignored, &ecx);
	base_vertex_index = esi;
	index_data = esi;
	g_ecx = ecx;
	x86_call(D3DDevice_SetIndices, 0x0011751Cu, 2, index_data, base_vertex_index);
	eax = g_eax;
	ecx = g_ecx;
	ignored_2 = g_edx;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Sets vcRenderStates 64 to 1, 59 to 0 and 57 to 0x203 via D3DDevice_SetRenderState_Simple and returns
   the previous value of render state 57. */
void RenderStatesSetAndGetPrevious(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ecx = 0, edx = 0, ignored = 0;

	edx = 1u;
	if (vcRenderStates(64) != 1u)
	{
		ecx = 0x4035Cu;
		vcRenderStates(64) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0011753Eu, 0);
	}
	if (vcRenderStates(59) != 0u)
	{
		edx = 0u;
		ecx = 0x40304u;
		vcRenderStates(59) = 0u;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0011755Du, 0);
	}
	*p_eax = vcRenderStates(57);
	edx = 0x203u;
	if (*p_eax == 0x203u)
	{
		*p_edx = edx;
		return;
	}
	vcRenderStates(57) = edx;
	ecx = 0x40354u;
	g_ecx = ecx;
	g_edx = edx;
	*p_eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00000000u, 0);
	*p_edx = edx;
}

/* Builds a matrix from the two arguments with Matrix4x4FromRotationAndTranslation and applies it with
   D3DDevice_SetTransform. */
void RenderDeviceSetTransformFromRotationAndTranslation(uint32_t rotation, uint32_t translation)
{
	uint32_t frame = 0, ignored = 0, matrix = 0, out = 0, rotation_2 = 0, transform_state = 0, translation_2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	translation_2 = translation;
	rotation_2 = rotation;
	out = frame;
	Matrix4x4FromRotationAndTranslation(out, rotation_2, translation_2);
	matrix = frame;
	transform_state = 6u;
	ignored = x86_call(D3DDevice_SetTransform, 0x001175A6u, 2, transform_state, matrix);
	g_esp = g_esp + 0x40u;
}

/* Sets D3D transform state 6 to the given matrix, or to the global matrix at 0x1B9CB8 when the argument
   is null, via D3DDevice_SetTransform. */
void TransformSetOrDefault(uint32_t matrix)
{
	uint32_t eax = 0, ignored = 0, matrix_2 = 0, transform_state = 0;

	eax = matrix;
	if (eax == 0u)
		eax = DefaultWorldMatrix_VA;
	matrix_2 = eax;
	transform_state = 6u;
	ignored = x86_call(D3DDevice_SetTransform, 0x001175C5u, 2, transform_state, matrix_2);
}

/* Sets the world transform (D3D transform state 0) to the given matrix, or to the global matrix at
   0x1B9CF8 when the argument is null, via D3DDevice_SetTransform. */
uint32_t WorldTransformSet(uint32_t matrix)
{
	uint32_t eax = 0, matrix_2 = 0, transform_state = 0;

	eax = matrix;
	if (eax == 0u)
		eax = DefaultViewMatrix_VA;
	matrix_2 = eax;
	transform_state = 0u;
	eax = x86_call(D3DDevice_SetTransform, 0x001175E5u, 2, transform_state, matrix_2);
	return eax;
}

/* Sets the view transform (D3D transform state 1) to the given matrix, or to the global matrix at
   0x1B9D38 when the argument is null, via D3DDevice_SetTransform. */
void ViewTransformSet(uint32_t matrix)
{
	uint32_t eax = 0, ignored = 0, matrix_2 = 0, transform_state = 0;

	eax = matrix;
	if (eax == 0u)
		eax = DefaultProjectionMatrix_VA;
	matrix_2 = eax;
	transform_state = 1u;
	ignored = x86_call(D3DDevice_SetTransform, 0x00117605u, 2, transform_state, matrix_2);
}

/* Sets the view transform with D3DDevice_SetTransform, using the built-in default matrix when arg0 is
   null. */
void TransformSet(uint32_t matrix, uint32_t transform_type)
{
	uint32_t eax = 0, ignored = 0, matrix_2 = 0, transform_state = 0;
	uint32_t saved_transform_type = 0;

	saved_transform_type = transform_type;
	eax = matrix;
	if (eax == 0u)
		eax = DefaultTextureMatrix_VA;
	matrix_2 = eax;
	transform_state = saved_transform_type + 2u;
	ignored = x86_call(D3DDevice_SetTransform, 0x0011762Bu, 2, transform_state, matrix_2);
}

/* Sets the fog render states and color (D3DDevice_SetRenderState_FogColor) from the three float
   arguments and uploads the computed fog constants with Vector4Set and
   D3DDevice_SetVertexShaderConstant1. */
uint32_t FogParametersSet(uint32_t fog_start, uint32_t fog_end, uint32_t color)
{
	uint32_t arg0 = 0, eax = 0, ecx = 0, edx = 0, frame = 0, out = 0, w = 0, x = 0, y = 0, z = 0;
	uint32_t stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	stack = fog_start;
	LevelFogOn = 1u;
	if (x87_float(fog_start) < 1.0)
		stack = 0x3F800000u;
	if (x87_float(stack) > x87_float(fog_end))
		stack = fog_end;
	eax = color;
	if (eax != vcRenderStates(138))
	{
		arg0 = eax;
		vcRenderStates(138) = eax;
		x86_call(D3DDevice_SetRenderState_FogColor, 0x00117684u, 1, arg0);
	}
	eax = stack;
	ecx = 0x2000u;
	if (eax != vcRenderStates(94))
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderStates(94) = eax;
		D3D__DirtyFlags = edx;
		D3D__RenderState(94) = eax;
	}
	eax = fog_end;
	if (eax != vcRenderStates(95))
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderStates(95) = eax;
		D3D__DirtyFlags = edx;
		D3D__RenderState(95) = eax;
	}
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = edx;
		D3D__RenderState(93) = eax;
	}
	eax = 0u;
	if (vcRenderStates(97) != 0u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderStates(97) = eax;
		D3D__DirtyFlags = edx;
		D3D__RenderState(97) = eax;
	}
	w = eax;
	z = eax;
	f0 = x87_round(1.0 / x87_round(x87_float(fog_end) - x87_float(stack)));
	y = float_to_bits((float)x87_round(x87_float(fog_end) * f0));
	x = float_to_bits((float)x87_round(f0 * -1.0));
	out = frame;
	Vector4Set(out, x, y, z, w);
	edx = frame;
	ecx = 0x6Au;
	g_ecx = ecx;
	g_edx = edx;
	eax = x86_call(D3DDevice_SetVertexShaderConstant1, 0x0011775Du, 0);
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Zeroes a vector with Vector4Set and writes it to vertex shader constant 0x6A with
   D3DDevice_SetVertexShaderConstant1, clearing global 0x23D35C. */
void RenderDeviceClearVertexShaderConstant(void)
{
	uint32_t ecx = 0, edx = 0, frame = 0, ignored = 0, out = 0, w = 0, x = 0, y = 0, z = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	w = 0u;
	z = 0u;
	y = 0u;
	x = 0u;
	out = frame;
	LevelFogOn = 0u;
	Vector4Set(out, x, y, z, w);
	edx = frame;
	ecx = 0x6Au;
	g_ecx = ecx;
	g_edx = edx;
	ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x001177A0u, 0);
	g_esp = g_esp + 0x10u;
}

/* Packs the three floats at arg0 into an ARGB value and stores it in render state 115 through
   D3D__RenderState. */
uint32_t ColorSetRenderState(uint32_t color)
{
	uint32_t eax = 0, ecx = 0;

	eax = color;
	eax = (((((x87_fist(x87_float(0x437F0000u), 0x20u) << 8) + x87_fist((float)x87_round(FLOAT_AT(eax) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(eax + 4u) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(eax + 8u) * 255.0), 0x20u);
	if (eax != vcRenderStates(115))
	{
		ecx = D3D__DirtyFlags | 0x1000u;
		vcRenderStates(115) = eax;
		D3D__DirtyFlags = ecx;
		D3D__RenderState(115) = eax;
	}
	return eax;
}

/* Clears the device state when vcDevice is set by calling D3DDevice_SetVertexShader,
   D3DDevice_SetStreamSource, D3DDevice_SetIndices, unbinding all eight texture stages through
   TextureStageBind and resetting with VertexShaderDeleteAll. */
uint32_t RenderDeviceStateClear(uint32_t edx)
{
	uint32_t base_vertex_index = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, index_data = 0, shader_handle = 0, stage = 0, stream_data = 0, stream_number = 0, stride = 0, texture = 0;

	edx = ShadowFillMaterialRelease(edx);
	if (vcDevice == 0u)
		return edx;
	shader_handle = 0u;
	x86_call(D3DDevice_SetVertexShader, 0x00117996u, 1, shader_handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	stride = 0u;
	stream_data = 0u;
	stream_number = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_SetStreamSource, 0x001179A1u, 3, stream_number, stream_data, stride);
	edx_2 = g_edx;
	base_vertex_index = 0u;
	index_data = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_SetIndices, 0x001179AAu, 2, index_data, base_vertex_index);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	esi = 0u;
	do
	{
		stage = esi;
		texture = 0u;
		edx_2 = TextureStageBind(edx_2, texture, stage);
		TextureStageBound(esi) = 0u;
		esi++;
	} while ((int32_t)esi < 8);
	VertexShaderDeleteAll(&ignored, &edx_2);
	return edx_2;
}

/* Forces the game's cached D3D render states and texture stage states to a fixed flat/unlit set
   (ZEnable, CullMode, StencilEnable, alpha, color and alpha ops) via D3DDevice_SetRenderState_Simple,
   D3DDevice_SetRenderState_ZEnable, D3DDevice_SetRenderState_CullMode,
   D3DDevice_SetRenderState_StencilEnable and vcRenderSetTextureStageState, and fills eight entries of
   the index array at 0x23D370 through TextureStageBind. */
uint32_t RenderStatesSetForDrawing(void)
{
	uint32_t base_vertex_index = 0, buffer = 0, cull_mode = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, shader = 0, stage = 0, stage_2 = 0, state = 0, stencil_enable = 0, stride = 0, texture = 0, value = 0, z_enable = 0;

	RenderStateCacheReset();
	LightsDisableAll();
	vcPadRumbleStopAll(&ignored, &ignored_2);
	ebx = 0u;
	shader = 0u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_3);
	stride = 0u;
	buffer = 0u;
	VertexStreamSourceSetCached(buffer, stride);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117A0Bu, 2, index_data, base_vertex_index);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	esi = 0u;
	do
	{
		stage_2 = esi;
		texture = ebx;
		TextureStageBind(ignored_2, texture, stage_2);
		TextureStageBound(esi) = ebx;
		esi++;
	} while ((int32_t)esi < 8);
	edi = 1u;
	if (vcRenderStates(143) != 1u)
	{
		z_enable = edi;
		vcRenderStates(143) = edi;
		x86_call(D3DDevice_SetRenderState_ZEnable, 0x00117A41u, 1, z_enable);
	}
	if (vcRenderStates(64) != edi)
	{
		edx = edi;
		ecx = 0x4035Cu;
		vcRenderStates(64) = edi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117A5Bu, 0);
	}
	esi = 0x203u;
	if (vcRenderStates(57) != 0x203u)
	{
		edx = esi;
		ecx = 0x40354u;
		vcRenderStates(57) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117A7Bu, 0);
	}
	if (vcRenderStates(60) != edi)
	{
		edx = edi;
		ecx = 0x40300u;
		vcRenderStates(60) = edi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117A95u, 0);
	}
	edx = 0x204u;
	if (vcRenderStates(58) != 0x204u)
	{
		ecx = 0x4033Cu;
		vcRenderStates(58) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117AB3u, 0);
	}
	if (vcRenderStates(61) != 3u)
	{
		edx = 3u;
		ecx = 0x40340u;
		vcRenderStates(61) = 3u;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117AD5u, 0);
	}
	if (vcRenderStates(57) != esi)
	{
		edx = esi;
		ecx = 0x40354u;
		vcRenderStates(57) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117AEFu, 0);
	}
	edx = 0x1D01u;
	if (vcRenderStates(66) != 0x1D01u)
	{
		ecx = 0x4037Cu;
		vcRenderStates(66) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117B0Du, 0);
	}
	edx = 0x302u;
	if (vcRenderStates(62) != 0x302u)
	{
		ecx = 0x40344u;
		vcRenderStates(62) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117B2Bu, 0);
	}
	edx = 0x303u;
	if (vcRenderStates(63) != 0x303u)
	{
		ecx = 0x40348u;
		vcRenderStates(63) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117B49u, 0);
	}
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		cull_mode = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00117B63u, 1, cull_mode);
		ignored = g_eax;
		ignored_3 = g_ecx;
	}
	if (vcRenderStates(65) != edi)
	{
		edx = edi;
		ecx = 0x40310u;
		vcRenderStates(65) = edi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117B7Du, 0);
	}
	if (vcRenderStates(59) != ebx)
	{
		edx = 0u;
		ecx = 0x40304u;
		vcRenderStates(59) = ebx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00117B97u, 0);
	}
	if (vcRenderStates(103) != ebx)
	{
		eax = D3D__DirtyFlags | 0x3000u;
		vcRenderStates(103) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(103) = ebx;
	}
	if (vcRenderStates(102) != ebx)
	{
		eax = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(102) = ebx;
	}
	if (vcRenderStates(144) != ebx)
	{
		stencil_enable = ebx;
		vcRenderStates(144) = ebx;
		x86_call(D3DDevice_SetRenderState_StencilEnable, 0x00117BF1u, 1, stencil_enable);
	}
	if (vcRenderStates(115) != ebx)
	{
		eax = D3D__DirtyFlags | 0x1000u;
		vcRenderStates(115) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(115) = ebx;
	}
	edi = 2u;
	eax = 0x800u;
	if (vcRenderTextureStageStates(14) != 2u)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(14) = edi;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(14) = edi;
	}
	if (vcRenderTextureStageStates(15) != ebx)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(15) = ebx;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(15) = ebx;
	}
	esi = 4u;
	if (vcRenderTextureStageStates(12) != 4u)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(12) = esi;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(12) = esi;
	}
	if (vcRenderTextureStageStates(18) != edi)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(18) = edi;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(18) = edi;
	}
	if (vcRenderTextureStageStates(19) != ebx)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(19) = ebx;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(19) = ebx;
	}
	if (vcRenderTextureStageStates(16) != esi)
	{
		ecx = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(16) = esi;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(16) = esi;
	}
	value = edi;
	state = 3u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117CFCu, 3, stage, state, value);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	value = edi;
	state = esi;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117D04u, 3, stage, state, value);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	value = edi;
	state = 5u;
	stage = ebx;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117D0Du, 3, stage, state, value);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	value = edi;
	state = 3u;
	stage = 1u;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117D17u, 3, stage, state, value);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	value = edi;
	state = esi;
	stage = 1u;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117D20u, 3, stage, state, value);
	ignored = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	value = edi;
	state = 5u;
	stage = 1u;
	x86_call(vcRenderSetTextureStageState_entry, 0x00117D2Au, 3, stage, state, value);
	eax = g_eax;
	ignored_3 = g_ecx;
	ignored_2 = g_edx;
	return eax;
}

/* Writes two colored vertices into the buffer returned by VertexBufferLockSpace (setting each vertex's
   color and fields via Vector3Copy) and draws them as a two-vertex primitive with D3DDevice_DrawVertices
   after clearing the index buffer with D3DDevice_SetIndices. */
void DrawLineVertices(uint32_t start, uint32_t end, uint32_t color, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base_vertex_index = 0, camera = 0, eax = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, material = 0, out = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vector = 0, vertex_count = 0;
	uint32_t saved_color = 0, saved_end = 0, saved_start = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	saved_start = start;
	saved_end = end;
	saved_color = color;
	MEM32(frame) = *p_ecx;
	stage = 0u;
	texture = 0u;
	TextureStageBind(0u, texture, stage);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117D57u, 2, index_data, base_vertex_index);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	start_out = frame;
	vertex_count = 2u;
	slot = 2u;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	esi = eax;
	vector = saved_start;
	out = esi;
	Vector3Copy(out, vector);
	edi = saved_color | 0xFF000000u;
	MEM32(esi + 0xCu) = edi;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	vector = saved_end;
	esi += 0x18u;
	out = esi;
	Vector3Copy(out, vector);
	MEM32(esi + 0xCu) = edi;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	DoNothing();
	slot = 2u;
	VertexBufferSetStream(slot);
	camera = 0u;
	material = 0u;
	RenderMaterialBind(material, camera, &ignored_2, &ignored_3);
	arg2 = 2u;
	arg1 = MEM32(frame);
	arg0 = 2u;
	x86_call(D3DDevice_DrawVertices, 0x00117DC2u, 3, arg0, arg1, arg2);
	eax = g_eax;
	ignored_3 = g_ecx;
	*p_ecx = MEM32(frame);
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Draws a line list by setting indices with D3DDevice_SetIndices, building vertices with Vector3Copy and
   Vector3AddScaled, and calling D3DDevice_DrawVertices. */
void DrawLineList(uint32_t ecx, uint32_t segment, uint32_t color, uint32_t end_color)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base = 0, base_vertex_index = 0, camera = 0, eax = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, material = 0, out = 0, scale = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vector = 0, vector_2 = 0, vertex_count = 0;
	uint32_t saved_end_color = 0, saved_color = 0, saved_segment = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	saved_segment = segment;
	saved_color = color;
	saved_end_color = end_color;
	MEM32(frame) = ecx;
	stage = 0u;
	texture = 0u;
	TextureStageBind(0u, texture, stage);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117DE7u, 2, index_data, base_vertex_index);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	start_out = frame;
	vertex_count = 2u;
	slot = 2u;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	edi = saved_segment;
	esi = eax;
	vector = edi;
	out = esi;
	Vector3Copy(out, vector);
	MEM32(esi + 0xCu) = saved_color | 0xFF000000u;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	scale = MEM32(edi + 0x18u);
	vector_2 = edi + 0xCu;
	base = edi;
	esi += 0x18u;
	out = esi;
	Vector3AddScaled(out, base, vector_2, scale);
	MEM32(esi + 0xCu) = saved_end_color | 0xFF000000u;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	DoNothing();
	slot = 2u;
	VertexBufferSetStream(slot);
	camera = 0u;
	material = 0u;
	RenderMaterialBind(material, camera, &ignored_2, &ignored_3);
	arg2 = 2u;
	arg1 = MEM32(frame);
	arg0 = 2u;
	x86_call(D3DDevice_DrawVertices, 0x00117E60u, 3, arg0, arg1, arg2);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	g_esp = g_esp + 4u;
}

/* Draws an indexed line list by reading indices from the static array at 0x1B9DB8, building vertices
   with Vector3Copy, and calling D3DDevice_DrawVertices. */
void DrawIndexedLineList(uint32_t box, uint32_t color, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base_vertex_index = 0, camera = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, material = 0, out = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vector = 0, vertex_count = 0;
	uint32_t saved_color = 0;

	g_esp = g_esp - 0x64u;
	frame = g_esp;
	saved_color = color;
	ecx = box;
	eax = frame + 4u;
	BoxGetCorners(eax, ecx);
	stage = 0u;
	texture = 0u;
	TextureStageBind(0u, texture, stage);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117E98u, 2, index_data, base_vertex_index);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	start_out = frame;
	vertex_count = 0x18u;
	slot = 2u;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	ebx = saved_color;
	edi = BoxEdgeCorners_VA;
	esi = eax + 0x14u;
	do
	{
		vector = frame + 4u + (int16_t)MEM16(edi) * 3u * 4u;
		out = esi - 0x14u;
		Vector3Copy(out, vector);
		MEM32(esi - 4u) = 0u;
		MEM32(esi) = 0u;
		MEM32(esi - 8u) = ebx;
		edi += 2u;
		esi += 0x18u;
	} while ((int32_t)edi < 0x1B9DE8);
	DoNothing();
	slot = 2u;
	VertexBufferSetStream(slot);
	camera = 0u;
	material = 0u;
	RenderMaterialBind(material, camera, &ignored_2, &ignored_3);
	arg2 = 0x18u;
	arg1 = MEM32(frame);
	arg0 = 2u;
	x86_call(D3DDevice_DrawVertices, 0x00117F1Du, 3, arg0, arg1, arg2);
	eax = g_eax;
	ecx = g_ecx;
	g_esp = g_esp + 0x64u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Reads the alpha at ecx+0x20 and the material's floats/flags at eax, packs an ARGB texture factor, and
   applies it by setting the texture stage states through vcRenderTextureStageStates and the texture
   factor via vcRenderStates(148) and D3DDevice_SetRenderState_TextureFactor, tracking D3D__DirtyFlags. */
void RenderMaterialSetTextureFactor(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = *p_eax;
	uint32_t ecx = *p_ecx;
	uint16_t edx = 0;
	uint32_t eax_2 = 0, ebx = 0, edx_2 = 0, esi = 0, texture_factor = 0;
	uint32_t stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0;
	float stack = 0;
	double f0 = 0;

	if (ecx != 0u)
	{
		ebx = 1u;
		if ((1u & MEM8(ecx + 4u)) == 0u)
		{
			*p_eax = eax;
			*p_ecx = ecx;
			return;
		}
		f0 = FLOAT_AT(ecx + 0x20u);
		if (eax == 0u)
		{
			stack_8 = x87_fist((float)x87_round(f0 * 255.0), 0x20u);
			stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
			stack_10 = x87_fist(x87_float(0x437F0000u), 0x20u);
			stack_14 = x87_fist(x87_float(0x437F0000u), 0x20u);
			esi = stack_8;
			edx_2 = stack_10;
			eax_2 = stack_14;
		}
		else
		{
			edx = (uint16_t)MEM32(eax + 0x34u);
			f0 = FLOAT_AT(ecx + 0x20u);
			if ((edx & 0x40u) == 0u)
			{
				stack = (float)x87_round(f0 * 255.0);
				if ((ebx & MEM8(eax + 0x38u)) == 0u)
				{
					stack_8 = x87_fist(stack, 0x20u);
					stack_C = x87_fist((float)x87_round(FLOAT_AT(eax) * 255.0), 0x20u);
					stack_10 = x87_fist((float)x87_round(FLOAT_AT(eax + 4u) * 255.0), 0x20u);
					stack_14 = x87_fist((float)x87_round(FLOAT_AT(eax + 8u) * 255.0), 0x20u);
					esi = stack_8;
					edx_2 = stack_10;
					eax_2 = stack_14;
				}
				else
				{
					stack_8 = x87_fist(stack, 0x20u);
					stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
					stack_10 = x87_fist(x87_float(0x437F0000u), 0x20u);
					stack_14 = x87_fist(x87_float(0x437F0000u), 0x20u);
					esi = stack_8;
					edx_2 = stack_10;
					eax_2 = stack_14;
				}
			}
			else
			{
				if (((edx >> 8) & 4u) == 0u)
				{
					stack_8 = x87_fist((float)x87_round(x87_round(f0 * FLOAT_AT(eax + 0x30u)) * 255.0), 0x20u);
					stack_10 = x87_fist((float)x87_round(FLOAT_AT(eax + 4u) * 255.0), 0x20u);
					ecx = x87_fist((float)x87_round(FLOAT_AT(eax) * 255.0), 0x20u);
					eax = x87_fist((float)x87_round(FLOAT_AT(eax + 8u) * 255.0), 0x20u);
					esi = (((((stack_8 << 8) + ecx) << 8) + stack_10) << 8) + eax;
					if (vcRenderStates(59) != ebx)
					{
						edx_2 = ebx;
						ecx = 0x40304u;
						vcRenderStates(59) = ebx;
						g_ecx = ecx;
						g_edx = edx_2;
						eax = x86_call(D3DDevice_SetRenderState_Simple, 0x001271BCu, 0);
					}
					if (esi != vcRenderStates(148))
					{
						texture_factor = esi;
						vcRenderStates(148) = esi;
						g_ecx = ecx;
						x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001271D0u, 1, texture_factor);
						eax = g_eax;
						ecx = g_ecx;
					}
					MaterialTextureFactorSet = ebx;
					*p_eax = eax;
					*p_ecx = ecx;
					return;
				}
				stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
				esi = x87_fist((float)x87_round(f0 * 255.0), 0x20u);
				edx_2 = x87_fist(x87_float(0x437F0000u), 0x20u);
				eax_2 = x87_fist(x87_float(0x437F0000u), 0x20u);
			}
		}
		esi = (((((esi << 8) + stack_C) << 8) + edx_2) << 8) + eax_2;
		eax_2 = 3u;
		ecx = 0x800u;
		if (vcRenderTextureStageStates(44) == ebx)
		{
			edx_2 = D3D__DirtyFlags | ecx;
			vcRenderTextureStageStates(44) = eax_2;
			D3D__DirtyFlags = edx_2;
			D3D__TextureState(44) = eax_2;
		}
		if (vcRenderTextureStageStates(50) != eax_2)
		{
			edx_2 = D3D__DirtyFlags | ecx;
			vcRenderTextureStageStates(50) = eax_2;
			D3D__DirtyFlags = edx_2;
			D3D__TextureState(50) = eax_2;
		}
		if (vcRenderTextureStageStates(51) != ebx)
		{
			eax_2 = D3D__DirtyFlags | ecx;
			vcRenderTextureStageStates(51) = ebx;
			D3D__DirtyFlags = eax_2;
			D3D__TextureState(51) = ebx;
		}
		eax = 4u;
		if (vcRenderTextureStageStates(48) == 4u)
		{
			if (vcRenderStates(59) != ebx)
			{
				edx_2 = ebx;
				ecx = 0x40304u;
				vcRenderStates(59) = ebx;
				g_ecx = ecx;
				g_edx = edx_2;
				eax = x86_call(D3DDevice_SetRenderState_Simple, 0x001271BCu, 0);
			}
			if (esi != vcRenderStates(148))
			{
				texture_factor = esi;
				vcRenderStates(148) = esi;
				g_ecx = ecx;
				x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001271D0u, 1, texture_factor);
				eax = g_eax;
				ecx = g_ecx;
			}
			MaterialTextureFactorSet = ebx;
			*p_eax = eax;
			*p_ecx = ecx;
			return;
		}
		edx_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(48) = eax;
		D3D__DirtyFlags = edx_2;
		D3D__TextureState(48) = eax;
		if (vcRenderStates(59) != ebx)
		{
			edx_2 = ebx;
			ecx = 0x40304u;
			vcRenderStates(59) = ebx;
			g_ecx = ecx;
			g_edx = edx_2;
			eax = x86_call(D3DDevice_SetRenderState_Simple, 0x001271BCu, 0);
		}
		if (esi != vcRenderStates(148))
		{
			texture_factor = esi;
			vcRenderStates(148) = esi;
			g_ecx = ecx;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001271D0u, 1, texture_factor);
			eax = g_eax;
			ecx = g_ecx;
		}
		MaterialTextureFactorSet = ebx;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Sets the D3D texture stage states from the given render texture stage structures, updating
   vcRenderTextureStageStates_VA and D3D__DirtyFlags, and calls D3DDevice_SetTextureState_TexCoordIndex
   when the texture coordinate index changes. */
void RenderTextureStageStatesSet(uint32_t material_ref, uint32_t material, uint32_t camera, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t ebp = *p_ebp;
	uint32_t carry = 0;
	uint8_t flags = 0;
	uint16_t eax_2 = 0;
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle = 0, index = 0, integer_part = 0, matrix = 0, stage = 0, stage_2 = 0, tex_coord_index = 0, texture = 0, time_ms = 0, transform_type = 0;
	uint32_t saved_camera = 0, saved_material = 0, saved_material_ref = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xC8u;
	frame = g_esp;
	saved_material_ref = material_ref;
	saved_material = material;
	saved_camera = camera;
	ecx = 0u;
	MEM32(frame + 0x64u) = 1u;
	MEM32(frame + 0x20u) = 1u;
	MEM32(frame + 0x5Cu) = 1u;
	MEM32(frame + 0x30u) = 1u;
	MEM32(frame + 0x3Cu) = 1u;
	t1 = RenderTextureStagesSelectArg;
	edi = 2u;
	MEM32(frame + 0x4Cu) = 0u;
	MEM32(frame + 0x48u) = 0u;
	MEM32(frame + 0x50u) = 0u;
	MEM32(frame + 0x54u) = 0u;
	MEM32(frame + 0x70u) = 2u;
	MEM32(frame + 0x74u) = 2u;
	MEM32(frame + 0x60u) = 0u;
	MEM32(frame + 0x1Cu) = 4u;
	MEM32(frame + 0x68u) = 2u;
	MEM32(frame + 0x6Cu) = 2u;
	MEM32(frame + 0x58u) = 0u;
	MEM32(frame + 0x2Cu) = 4u;
	MEM32(frame + 0x40u) = 0u;
	MEM32(frame + 0x44u) = 0u;
	MEM32(frame + 0x38u) = 0u;
	if (t1 == 0u)
	{
		esi = material_ref;
		ebx = material;
		MEM32(frame + 0xCu) = ebp;
		if (esi != ecx)
		{
			MEM32(frame + 0x4Cu) = MEM32(esi);
			if (ebx != ecx)
			{
				edi = 0u;
				ebp_2 = ebx + 0x78u;
				MEM32(frame + 0x48u) = MEM32(ebx + 0x34u);
				ebx += 0x50u;
				MEM32(frame + 0x28u) = ebx;
				MEM32(frame + 0x34u) = esi + 0xCu;
				for (;;)
				{
					eax = MEM32(ebx);
					if (eax != ecx)
					{
						edx = MEM32(frame + 0x34u);
						MEM32(frame + 8u) = MEM32(esi + 4u);
						MEM32(frame + 4u) = MEM32(edx);
						MEM32(frame) = MEM32(saved_camera + 0x2B8u) - MEM32(esi + 0x1Cu);
						handle = eax;
						time_ms = MEM32(frame);
						index = MEM32(frame + 4u);
						flags = (uint8_t)MEM32(frame + 8u);
						eax = vcTextureGetFrameData(handle, time_ms, index, flags);
						MEM32(frame + 0x50u + edi * 4u) = eax;
					}
					ebx = MEM32(ebx + 0x10u);
					if ((ebx & 0x86000000u) != 0u)
					{
						MEM32(frame + 8u) = frame + 0x78u;
						matrix = MEM32(frame + 8u);
						Matrix4x4Identity(matrix);
						if ((int32_t)ebx < 0)
						{
							MEM32(frame + 8u) = saved_camera + 0xCu;
							esi = frame + 0x78u;
							MEM32(frame + 0x40u + edi * 4u) = 2u;
							matrix = MEM32(frame + 8u);
							TextureStageTransformSet(esi, matrix);
							esi = saved_material_ref;
						}
						if ((ebx & 0x4000000u) != 0u)
						{
							f0 = FLOAT_AT(frame + 0x78u);
							MEM32(frame + 0x40u + edi * 4u) = 2u;
							MEMF(frame + 0x78u) = (float)x87_round(f0 * FLOAT_AT(ebp_2));
							MEMF(frame + 0x8Cu) = (float)x87_round(FLOAT_AT(frame + 0x8Cu) * FLOAT_AT(ebp_2));
						}
						if ((ebx & 0x2000000u) != 0u)
						{
							ecx = saved_camera;
							edx = Camera_time(ecx) - MEM32(esi + 8u);
							MEM32(frame + 0x24u) = edx;
							f0 = (double)(int32_t)MEM32(frame + 0x24u);
							MEM32(frame + 0x40u + edi * 4u) = 2u;
							if ((int32_t)edx < 0)
								f0 = x87_round(f0 + 4.2949673e+09f);
							f0 = x87_round(f0 * 0.001f);
							MEM32(frame + 8u) = frame + 0xB8u;
							MEMF(frame + 0x24u) = (float)f0;
							MEMD(frame) = x87_round(f0 * FLOAT_AT(ebp_2 - 8u));
							arg0 = MEM32(frame);
							arg1 = MEM32(frame + 4u);
							integer_part = MEM32(frame + 8u);
							g_ecx = ecx;
							g_edx = edx;
							x86_call(crt_modf, 0x00127508u, 3, arg0, arg1, integer_part);
							ecx = g_ecx;
							edx = g_edx;
							f0_2 = x87_pop();
							f0_2 = x87_round(f0_2 + FLOAT_AT(frame + 0x98u));
							ecx = frame + 0xC0u;
							MEM32(frame + 8u) = ecx;
							MEMF(frame + 0x98u) = (float)f0_2;
							MEMD(frame) = x87_round(FLOAT_AT(frame + 0x24u) * FLOAT_AT(ebp_2 - 4u));
							arg0 = MEM32(frame);
							arg1 = MEM32(frame + 4u);
							integer_part = MEM32(frame + 8u);
							g_ecx = ecx;
							x86_call(crt_modf, 0x00127533u, 3, arg0, arg1, integer_part);
							ecx = g_ecx;
							edx = g_edx;
							f0_2 = x87_pop();
							MEMF(frame + 0x9Cu) = (float)x87_round(f0_2 + FLOAT_AT(frame + 0x9Cu));
						}
						MEM32(frame + 8u) = edi;
						MEM32(frame + 4u) = frame + 0x78u;
						matrix = MEM32(frame + 4u);
						transform_type = MEM32(frame + 8u);
						TransformSet(matrix, transform_type);
					}
					edx = MEM32(frame + 0x28u) + 4u;
					ebp_2 += 0xCu;
					ecx = 0u;
					MEM32(frame + 0x34u) = MEM32(frame + 0x34u) + 4u;
					MEM32(frame + 0x28u) = edx;
					edi++;
					if ((int32_t)edi >= 2)
						break;
					ebx = MEM32(frame + 0x28u);
				}
				ebx = saved_material;
				edi = 2u;
			}
		}
		esi = 0u;
		do
		{
			eax = MEM32(frame + 0x50u + esi * 4u);
			MEM32(frame + 8u) = esi;
			MEM32(frame + 4u) = eax;
			texture = MEM32(frame + 4u);
			stage_2 = MEM32(frame + 8u);
			TextureStageBind(edx, texture, stage_2);
			esi++;
		} while ((int32_t)esi < (int32_t)edi);
		ecx = MEM32(frame + 0x4Cu);
		if (ecx == MaterialCurrentHandle && MaterialTextureFactorSet == 0u)
		{
			ebp_2 = MEM32(frame + 0xCu);
			g_esp = g_esp + 0xC8u;
			*p_ecx = ecx;
			*p_ebp = ebp_2;
			return;
		}
		eax_2 = (uint16_t)MEM32(frame + 0x48u);
		esi = 3u;
		if ((eax_2 & 0x40u) != 0u && ((eax_2 >> 8) & 4u) == 0u)
		{
			MEM32(frame + 0x58u) = esi;
			MEM32(frame + 0x60u) = esi;
		}
		if (ebx != 0u)
		{
			eax = 0u;
			ebp_2 = 0x30000u;
			ebx += 0xA0u;
			do
			{
				edx = MEM32(ebx - 0x40u);
				ecx = (edx & 0xFFFFu) - 1u;
				if (ecx <= 5u)
				{
					switch (ecx)
					{
					case 1:
						MEM32(frame + 0x1Cu + eax) = edi;
						MEM32(frame + 0x2Cu + eax) = edi;
						break;
					case 0:
						MEM32(frame + 0x1Cu + eax) = esi;
						MEM32(frame + 0x2Cu + eax) = esi;
						break;
					case 2:
						MEM32(frame + 0x1Cu + eax) = 4u;
						break;
					case 3:
						MEM32(frame + 0x1Cu + eax) = 7u;
						break;
					case 4:
						MEM32(frame + 0x1Cu + eax) = 0xEu;
						MEM32(frame + 0x2Cu + eax) = esi;
						break;
					case 5:
						MEM32(frame + 0x1Cu + eax) = 0x16u;
						break;
					}
				}
				if ((edx & 0x10000000u) != 0u)
					MEM32(frame + 0x2Cu + eax) = esi;
				ecx = MEM32(ebx);
				if ((ecx & ~0xFFFFu) == 0u)
					MEM32(frame + 0x38u + eax) = ecx;
				else if (ecx == 0x10000u)
					MEM32(frame + 0x38u + eax) = 0x10000u;
				else if (ecx == 0x20000u)
					MEM32(frame + 0x38u + eax) = 0x20000u;
				else if (ecx == ebp_2)
					MEM32(frame + 0x38u + eax) = ebp_2;
				ebx += 4u;
				eax += 4u;
			} while ((int32_t)eax < 8);
		}
		edi = 0u;
		esi = 0u;
		ebx = 0x800u;
		do
		{
			edx = MEM32(frame + 0x50u + edi * 4u);
			MEM32(frame + 8u) = edi;
			MEM32(frame + 4u) = edx;
			texture = MEM32(frame + 4u);
			stage_2 = MEM32(frame + 8u);
			TextureStageBind(edx, texture, stage_2);
			eax = MEM32(frame + 0x70u + edi * 4u);
			ecx = MEM32(esi + (vcRenderTextureStageStates_VA + 0x38u));
			if (eax != ecx)
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x38u)) = eax;
				D3D__DirtyFlags = ecx;
				MEM32(esi + (D3D__TextureState_VA + 0x38u)) = eax;
			}
			eax = MEM32(frame + 0x60u + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x3Cu)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x3Cu)) = eax;
				D3D__DirtyFlags = ecx;
				MEM32(esi + (D3D__TextureState_VA + 0x3Cu)) = eax;
			}
			eax = MEM32(frame + 0x1Cu + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x30u)))
			{
				carry = eax < 0x19u;
				ecx = ((ecx - ecx - carry) & ~0x400Eu) + 0x480Fu;
				edx = D3D__DirtyFlags | ecx;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x30u)) = eax;
				D3D__DirtyFlags = edx;
				MEM32(esi + (D3D__TextureState_VA + 0x30u)) = eax;
			}
			eax = MEM32(frame + 0x68u + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x48u)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x48u)) = eax;
				D3D__DirtyFlags = ecx;
				MEM32(esi + (D3D__TextureState_VA + 0x48u)) = eax;
			}
			eax = MEM32(frame + 0x58u + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x4Cu)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x4Cu)) = eax;
				D3D__DirtyFlags = ecx;
				MEM32(esi + (D3D__TextureState_VA + 0x4Cu)) = eax;
			}
			eax = MEM32(frame + 0x2Cu + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x40u)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x40u)) = eax;
				D3D__DirtyFlags = ecx;
				MEM32(esi + (D3D__TextureState_VA + 0x40u)) = eax;
			}
			eax = MEM32(frame + 0x38u + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x70u)))
			{
				MEM32(frame + 8u) = eax;
				MEM32(frame + 4u) = edi;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x70u)) = eax;
				stage = MEM32(frame + 4u);
				tex_coord_index = MEM32(frame + 8u);
				x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001277BEu, 2, stage, tex_coord_index);
				ecx = g_ecx;
			}
			eax = MEM32(frame + 0x40u + edi * 4u);
			if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x54u)))
			{
				ecx = D3D__DirtyFlags | 0x400u;
				MEM32(esi + (vcRenderTextureStageStates_VA + 0x54u)) = eax;
				D3D__DirtyFlags = ecx;
				MEM32(esi + (D3D__TextureState_VA + 0x54u)) = eax;
			}
			edi++;
			esi += 0x80u;
		} while ((int32_t)esi < 0x100);
		ebp_2 = MEM32(frame + 0xCu);
		g_esp = g_esp + 0xC8u;
		*p_ecx = ecx;
		*p_ebp = ebp_2;
		return;
	}
	edi = 0u;
	MEM32(frame + 0x1Cu) = 3u;
	esi = 0u;
	ebx = 0x800u;
	do
	{
		eax = MEM32(frame + 0x50u + edi * 4u);
		MEM32(frame + 0xCu) = edi;
		MEM32(frame + 8u) = eax;
		texture = MEM32(frame + 8u);
		stage_2 = MEM32(frame + 0xCu);
		TextureStageBind(edx, texture, stage_2);
		eax = MEM32(frame + 0x70u + edi * 4u);
		ecx = MEM32(esi + (vcRenderTextureStageStates_VA + 0x38u));
		if (eax != ecx)
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x38u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi + (D3D__TextureState_VA + 0x38u)) = eax;
		}
		eax = MEM32(frame + 0x60u + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x3Cu)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x3Cu)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi + (D3D__TextureState_VA + 0x3Cu)) = eax;
		}
		eax = MEM32(frame + 0x1Cu + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x30u)))
		{
			carry = eax < 0x19u;
			ecx = ((ecx - ecx - carry) & ~0x400Eu) + 0x480Fu;
			edx = D3D__DirtyFlags | ecx;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x30u)) = eax;
			D3D__DirtyFlags = edx;
			MEM32(esi + (D3D__TextureState_VA + 0x30u)) = eax;
		}
		eax = MEM32(frame + 0x68u + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x48u)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x48u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi + (D3D__TextureState_VA + 0x48u)) = eax;
		}
		eax = MEM32(frame + 0x58u + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x4Cu)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x4Cu)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi + (D3D__TextureState_VA + 0x4Cu)) = eax;
		}
		eax = MEM32(frame + 0x2Cu + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x40u)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x40u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi + (D3D__TextureState_VA + 0x40u)) = eax;
		}
		eax = MEM32(frame + 0x38u + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x70u)))
		{
			MEM32(frame + 0xCu) = eax;
			MEM32(frame + 8u) = edi;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x70u)) = eax;
			stage = MEM32(frame + 8u);
			tex_coord_index = MEM32(frame + 0xCu);
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00127385u, 2, stage, tex_coord_index);
			ecx = g_ecx;
		}
		eax = MEM32(frame + 0x40u + edi * 4u);
		if (eax != MEM32(esi + (vcRenderTextureStageStates_VA + 0x54u)))
		{
			ecx = D3D__DirtyFlags | 0x400u;
			MEM32(esi + (vcRenderTextureStageStates_VA + 0x54u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi + (D3D__TextureState_VA + 0x54u)) = eax;
		}
		edi++;
		esi += 0x80u;
	} while ((int32_t)esi < 0x100);
	g_esp = g_esp + 0xC8u;
	*p_ecx = ecx;
}

/* Makes the material of the record in arg0 the one the device draws with: resolves its data through
   vcObjectCacheHandle, sets the texture stage states (RenderTextureStageStatesSet) and the texture
   factor (RenderMaterialSetTextureFactor), and remembers it in MaterialCurrentHandle so the same one
   again is not set twice; a record of 0 resets it. The drawing functions call it before each part. */
void RenderMaterialBind(uint32_t material, uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint16_t ebx_2 = 0;
	uint32_t arg0 = 0, camera_2 = 0, cull_mode = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, material_2 = 0, material_ref = 0, texture_factor = 0, z_bias = 0;
	uint32_t stack = 0, stack_30 = 0, saved_material = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	saved_material = material;
	ebx = material;
	eax = 0u;
	edi = 0u;
	esi = 0u;
	ebp = 0xFFFFFFFFu;
	MEM32(frame) = 0u;
	stack = 0u;
	if (ebx != 0u)
	{
		edi = MEM32(ebx);
		stack = MEM32(ebx + 4u);
		if (edi != vcObjectCacheHandle)
		{
			if (edi == eax || (edi & ~0xFFFFFFu) != 0u)
				esi = 0u;
			else
			{
				ecx = vcClassByType(edi >> 16);
				vcObjectCacheHandle = edi;
				esi = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
				vcObjectCacheData = esi;
				if (esi != eax)
					MEM32(frame) = MEM32(esi + 0x34u);
			}
		}
		else
		{
			esi = vcObjectCacheData;
			if (esi != eax)
				MEM32(frame) = MEM32(esi + 0x34u);
		}
	}
	camera_2 = camera;
	material_2 = esi;
	material_ref = ebx;
	RenderTextureStageStatesSet(material_ref, material_2, camera_2, &ecx, &ebp);
	if (edi == MaterialCurrentHandle)
	{
		if (stack == 0u)
		{
			eax = MaterialTextureFactorSet;
			if (eax == 0u)
			{
				g_esp = g_esp + 4u;
				*p_eax = eax;
				*p_ecx = ecx;
				return;
			}
		}
		else
		{
			eax = esi;
			ecx = ebx;
			RenderMaterialSetTextureFactor(&eax, &ecx);
		}
	}
	ebx_2 = (uint16_t)MEM32(frame);
	MaterialCurrentHandle = edi;
	MaterialTextureFactorSet = 0u;
	if (esi != 0u)
	{
		f0 = FLOAT_AT(esi + 0x30u);
		if ((ebx_2 & 0x40u) == 0u)
		{
			if ((MEM8(esi + 0x38u) & 1u) == 0u)
			{
				x86_rep_stos32(MaterialCurrent_VA, 0u, 0x11u);
				MaterialCurrent(3) = (float)f0;
				MaterialCurrent_BITS(7) = 0x3F800000u;
				MaterialCurrent_BITS(4) = 0x3F800000u;
				MaterialCurrent_BITS(5) = 0x3F800000u;
				MaterialCurrent_BITS(6) = 0x3F800000u;
				MaterialCurrent_BITS(0) = MEM32(esi);
				MaterialCurrent_BITS(1) = MEM32(esi + 4u);
				MaterialCurrent_BITS(2) = MEM32(esi + 8u);
				MaterialCurrent_BITS(15) = 0x3F800000u;
				MaterialCurrent_BITS(12) = MEM32(esi + 0x24u);
				MaterialCurrent_BITS(13) = MEM32(esi + 0x28u);
				arg0 = MaterialCurrent_VA;
				MaterialCurrent_BITS(14) = MEM32(esi + 0x2Cu);
				MaterialCurrent_BITS(11) = 0x3F800000u;
				x86_call(D3DDevice_SetMaterial, 0x00127A0Du, 1, arg0);
				ecx = g_ecx;
			}
		}
		else if (((ebx_2 >> 8) & 4u) == 0u)
			ebp = (((((x87_fist((float)x87_round(f0 * 255.0), 0x20u) << 8) + x87_fist((float)x87_round(FLOAT_AT(esi) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(esi + 4u) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(esi + 8u) * 255.0), 0x20u);
	}
	if (ebp != vcRenderStates(148))
	{
		texture_factor = ebp;
		vcRenderStates(148) = ebp;
		g_ecx = ecx;
		x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00127A25u, 1, texture_factor);
		ignored = g_eax;
		ecx = g_ecx;
	}
	eax = vcRenderStates(59);
	if ((ebx_2 & 1u) == 0u)
	{
		if (eax != 0u)
		{
			edx = 0u;
			ecx = 0x40304u;
			vcRenderStates(59) = 0u;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127A66u, 0);
		}
		ebp = 1u;
	}
	else
	{
		ebp = 1u;
		if (eax != 1u)
		{
			edx = ebp;
			ecx = 0x40304u;
			vcRenderStates(59) = ebp;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127A4Au, 0);
		}
	}
	eax = vcRenderStates(64);
	if ((ebx_2 & 2u) == 0u)
	{
		if (eax != ebp)
		{
			vcRenderStates(64) = ebp;
			edx = ebp;
			ecx = 0x4035Cu;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127A9Du, 0);
		}
	}
	else if (eax != 0u)
	{
		vcRenderStates(64) = 0u;
		edx = 0u;
		ecx = 0x4035Cu;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127A9Du, 0);
	}
	ebx = 0x80u;
	eax = vcRenderStates(62);
	edx = 0x302u;
	if ((0x80u & MEM8(frame)) == 0u)
	{
		if (eax != edx)
		{
			ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127AEEu, 0);
		}
		edx = 0x303u;
		if (vcRenderStates(63) != 0x303u)
		{
			vcRenderStates(63) = edx;
			ecx = 0x40348u;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127B0Cu, 0);
		}
	}
	else
	{
		if (eax != edx)
		{
			ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127AC8u, 0);
		}
		if (vcRenderStates(63) != ebp)
		{
			vcRenderStates(63) = ebp;
			edx = ebp;
			ecx = 0x40348u;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127B0Cu, 0);
		}
	}
	eax = vcRenderStates(61);
	if ((MEM8(frame) & 8u) == 0u)
	{
		edx = 3u;
		if (eax != 3u)
		{
			vcRenderStates(61) = edx;
			ecx = 0x40340u;
			g_ecx = ecx;
			g_edx = edx;
			ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127B3Fu, 0);
		}
	}
	else if (eax != ebx)
	{
		vcRenderStates(61) = ebx;
		edx = ebx;
		ecx = 0x40340u;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00127B3Fu, 0);
	}
	if ((MEM8(frame) & 0x10u) == 0u)
	{
		ecx = vcRenderStates(147);
		eax = 0x901u;
		if (ecx != 0x901u)
		{
			cull_mode = eax;
			vcRenderStates(147) = eax;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00127B79u, 1, cull_mode);
			eax = g_eax;
			ecx = g_ecx;
		}
		edi = 0u;
	}
	else
	{
		eax = vcRenderStates(147);
		edi = 0u;
		if (eax != 0u)
		{
			cull_mode = edi;
			vcRenderStates(147) = edi;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00127B5Du, 1, cull_mode);
			eax = g_eax;
			ecx = g_ecx;
		}
	}
	if (esi == edi)
	{
		if (vcRenderStates(149) != edi)
		{
			vcRenderStates(149) = edi;
			stack_30 = edi;
			z_bias = stack_30;
			g_ecx = ecx;
			x86_call(D3DDevice_SetRenderState_ZBias, 0x00127BA6u, 1, z_bias);
			eax = g_eax;
			ecx = g_ecx;
		}
	}
	else
	{
		eax = MEM32(esi + 0x44u);
		if (eax != vcRenderStates(149))
		{
			vcRenderStates(149) = eax;
			stack_30 = eax;
			z_bias = stack_30;
			g_ecx = ecx;
			x86_call(D3DDevice_SetRenderState_ZBias, 0x00127BA6u, 1, z_bias);
			eax = g_eax;
			ecx = g_ecx;
		}
	}
	if (LevelFogOn == edi)
	{
		if (stack == edi)
		{
			g_esp = g_esp + 4u;
			*p_eax = eax;
			*p_ecx = ecx;
			return;
		}
		ecx = saved_material;
		eax = esi;
		g_esp = g_esp + 4u;
		*p_eax = eax;
		*p_ecx = ecx;
		RenderMaterialSetTextureFactor(p_eax, p_ecx);
		return;
	}
	eax = vcRenderStates(92);
	if ((MEM8(frame) & 0x20u) == 0u)
	{
		if (eax == ebp)
		{
			if (stack == edi)
			{
				g_esp = g_esp + 4u;
				*p_eax = eax;
				*p_ecx = ecx;
				return;
			}
			ecx = saved_material;
			eax = esi;
			g_esp = g_esp + 4u;
			*p_eax = eax;
			*p_ecx = ecx;
			RenderMaterialSetTextureFactor(p_eax, p_ecx);
			return;
		}
		vcRenderStates(92) = ebp;
		D3D__RenderState(92) = ebp;
	}
	else
	{
		if (eax == edi)
		{
			if (stack == edi)
			{
				g_esp = g_esp + 4u;
				*p_eax = eax;
				*p_ecx = ecx;
				return;
			}
			ecx = saved_material;
			eax = esi;
			g_esp = g_esp + 4u;
			*p_eax = eax;
			*p_ecx = ecx;
			RenderMaterialSetTextureFactor(p_eax, p_ecx);
			return;
		}
		vcRenderStates(92) = edi;
		D3D__RenderState(92) = edi;
	}
	D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
	if (stack == edi)
	{
		g_esp = g_esp + 4u;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	ecx = saved_material;
	eax = esi;
	g_esp = g_esp + 4u;
	*p_eax = eax;
	*p_ecx = ecx;
	RenderMaterialSetTextureFactor(p_eax, p_ecx);
}

/* Sets the cached render states 62 and 63 through vcRenderStates, calling
   D3DDevice_SetRenderState_Simple only when the cached value differs, with state 63 set to 0x303 when
   arg0 is 0 and to 1 otherwise. */
void RenderStateSetPair(uint32_t additive, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, ecx_2 = 0, edx = 0;
	uint32_t t1 = 0;

	t1 = additive;
	eax = vcRenderStates(62);
	edx = 0x302u;
	if (t1 == 0u)
	{
		if (eax != edx)
		{
			ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = ecx;
			g_edx = edx;
			eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00127C51u, 0);
		}
		edx = 0x303u;
	}
	else
	{
		if (eax != edx)
		{
			ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = ecx;
			g_edx = edx;
			eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00127C36u, 0);
		}
		edx = 1u;
	}
	if (vcRenderStates(63) == edx)
	{
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	vcRenderStates(63) = edx;
	ecx_2 = 0x40348u;
	g_ecx = ecx_2;
	g_edx = edx;
	eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00000000u, 0);
	*p_eax = eax;
	*p_ecx = ecx_2;
}

/* Copies the three floats at arg0 into the global color at 0x240C10, clamps each to 0..1, and applies it
   with ColorSetRenderState. */
void LevelAmbientColorSet(uint32_t color)
{
	uint32_t eax = 0;
	double f0 = 0;

	eax = color;
	LevelAmbientColor_BITS(0) = ColorRGB_red_BITS(eax);
	f0 = (double)LevelAmbientColor(0);
	LevelAmbientColor_BITS(1) = ColorRGB_green_BITS(eax);
	LevelAmbientColor_BITS(2) = ColorRGB_blue_BITS(eax);
	if (!(f0 < 0.0f))
	{
		if ((double)LevelAmbientColor(0) > 1.0)
			LevelAmbientColor_BITS(0) = 0x3F800000u;
	}
	else
		LevelAmbientColor_BITS(0) = 0u;
	if (!((double)LevelAmbientColor(1) < 0.0f))
	{
		if ((double)LevelAmbientColor(1) > 1.0)
			LevelAmbientColor_BITS(1) = 0x3F800000u;
	}
	else
		LevelAmbientColor_BITS(1) = 0u;
	if ((double)LevelAmbientColor(2) < 0.0f)
	{
		LevelAmbientColor_BITS(2) = 0u;
		color = LevelAmbientColor_VA;
		ColorSetRenderState(color);
		return;
	}
	if ((double)LevelAmbientColor(2) > 1.0)
		LevelAmbientColor_BITS(2) = 0x3F800000u;
	color = LevelAmbientColor_VA;
	ColorSetRenderState(color);
}

/* Copies the global color at 0x240C10 into the three floats at arg0. */
void LevelAmbientColorGet(uint32_t color, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0;

	eax = color;
	ColorRGB_red(eax) = (float)(double)LevelAmbientColor(0);
	*p_ecx = LevelAmbientColor_BITS(1);
	ColorRGB_green_BITS(eax) = *p_ecx;
	*p_edx = LevelAmbientColor_BITS(2);
	ColorRGB_blue_BITS(eax) = *p_edx;
}

/* Copies the three floats at arg0 into the global color at 0x1BA440, clamping each to 0..1. */
void ColorSetObjectColor(uint32_t color)
{
	uint32_t eax = 0;
	double f0 = 0;

	eax = color;
	ObjectColor_BITS(0) = ColorRGB_red_BITS(eax);
	f0 = (double)ObjectColor(0);
	ObjectColor_BITS(1) = ColorRGB_green_BITS(eax);
	ObjectColor_BITS(2) = ColorRGB_blue_BITS(eax);
	if (!(f0 < 0.0f))
	{
		if ((double)ObjectColor(0) > 1.0)
			ObjectColor_BITS(0) = 0x3F800000u;
	}
	else
		ObjectColor_BITS(0) = 0u;
	if (!((double)ObjectColor(1) < 0.0f))
	{
		if ((double)ObjectColor(1) > 1.0)
			ObjectColor_BITS(1) = 0x3F800000u;
	}
	else
		ObjectColor_BITS(1) = 0u;
	if ((double)ObjectColor(2) < 0.0f)
	{
		ObjectColor_BITS(2) = 0u;
		return;
	}
	if ((double)ObjectColor(2) > 1.0)
		ObjectColor_BITS(2) = 0x3F800000u;
}

/* Copies the global color at 0x1BA440 into the three floats at arg0. */
void ColorGetObjectColor(uint32_t color)
{
	uint32_t eax = 0;

	eax = color;
	ColorRGB_red(eax) = (float)(double)ObjectColor(0);
	ColorRGB_green_BITS(eax) = ObjectColor_BITS(1);
	ColorRGB_blue_BITS(eax) = ObjectColor_BITS(2);
}

/* Copies the three floats at arg0 into the global color at 0x1BA44C, clamping each to 0..1. */
void ColorSetVertexColor(uint32_t color)
{
	uint32_t eax = 0;
	double f0 = 0;

	eax = color;
	VertexColor_BITS(0) = ColorRGB_red_BITS(eax);
	f0 = (double)VertexColor(0);
	VertexColor_BITS(1) = ColorRGB_green_BITS(eax);
	VertexColor_BITS(2) = ColorRGB_blue_BITS(eax);
	if (!(f0 < 0.0f))
	{
		if ((double)VertexColor(0) > 1.0)
			VertexColor_BITS(0) = 0x3F800000u;
	}
	else
		VertexColor_BITS(0) = 0u;
	if (!((double)VertexColor(1) < 0.0f))
	{
		if ((double)VertexColor(1) > 1.0)
			VertexColor_BITS(1) = 0x3F800000u;
	}
	else
		VertexColor_BITS(1) = 0u;
	if ((double)VertexColor(2) < 0.0f)
	{
		VertexColor_BITS(2) = 0u;
		return;
	}
	if ((double)VertexColor(2) > 1.0)
		VertexColor_BITS(2) = 0x3F800000u;
}

/* Packs the global color at 0x1BA44C into a 0xRRGGBB value, scaling each component by 255. */
uint32_t ColorGetPackedVertexColor(void)
{
	uint32_t eax = 0;

	eax = x87_ftol(x87_round((double)VertexColor(2) * 255.0)) | (((x87_ftol(x87_round((double)VertexColor(0) * 255.0)) << 8) | x87_ftol(x87_round((double)VertexColor(1) * 255.0))) << 8);
	return eax;
}

/* Averages two 0xRRGGBB colors component-wise, masking each channel to 7 bits so no carry crosses
   channels, and returns the packed result. */
void ColorAveragePacked(uint32_t color_a, uint32_t color_b, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	ecx = color_b >> 1;
	edx = color_a >> 1;
	eax = ((ecx & 0x7F0000u) + (edx & 0x7F0000u)) | ((ecx & 0x7Fu) + (edx & 0x7Fu));
	esi = (ecx & 0x7F000000u) + (edx & 0x7F000000u);
	edx &= 0x7F00u;
	ecx = (ecx & 0x7F00u) + edx;
	eax = eax | esi | ecx;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_edx = edx;
}

/* creates a vertex buffer with VertexBufferCreate(0x19000u, 0x24u) and stores it in the global at
   0x248D38. */
uint32_t VertexBufferCreateGlobal(uint32_t edx)
{
	uint32_t eax = 0, ignored = 0, stride = 0, vertex_count = 0;

	stride = 0x24u;
	vertex_count = 0x19000u;
	VertexBufferCreate(vertex_count, stride, &eax, &ignored, &edx);
	VertexBufferGlobal = eax;
	return eax;
}

/* releases the vertex buffer held in the global at 0x248D38 with D3DResourceReleaseIfSet and clears that
   global. */
uint32_t VertexBufferReleaseGlobal(uint32_t edx)
{
	uint32_t eax = 0, resource = 0;

	resource = VertexBufferGlobal;
	D3DResourceReleaseIfSet(resource, &eax, &edx);
	VertexBufferGlobal = 0u;
	return eax;
}

/* Pops the render-state stack at 0x1B9CAC through vcRenderSetState and the texture-stage-state stack at
   0x1B9CB0 through vcRenderSetTextureStageState, decrementing each counter. */
void vcRenderRestoreStateStacks(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edi)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, stage = 0, state = 0, state_2 = 0, value = 0, value_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	eax = vcRenderStateStackTop;
	if ((int32_t)eax >= 0)
	{
		do
		{
			ecx = RenderStateSave_value(RenderStateStack(eax));
			value = ecx;
			state_2 = RenderStateSave_state(RenderStateStack(eax));
			g_ecx = ecx;
			x86_call(vcRenderSetState_entry, 0x00133FD5u, 2, state_2, value);
			ecx = g_ecx;
			t1 = vcRenderStateStackTop - 1u;
			eax = t1;
			vcRenderStateStackTop = eax;
		} while ((int32_t)t1 >= 0);
	}
	eax = vcTextureStageStateStackTop;
	if ((int32_t)eax < 0)
	{
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	do
	{
		eax = (eax * 3u) << 2;
		value_2 = MEM32(eax + TextureStageSave_value_VA(TextureStageStateStack_VA));
		state = MEM32(eax + TextureStageSave_state_VA(TextureStageStateStack_VA));
		stage = MEM32(eax + TextureStageStateStack_VA);
		x86_call(vcRenderSetTextureStageState_entry, 0x00134010u, 3, stage, state, value_2);
		ignored = g_eax;
		ecx = g_ecx;
		ignored_2 = g_edx;
		t2 = vcTextureStageStateStackTop - 1u;
		eax = t2;
		vcTextureStageStateStackTop = eax;
	} while ((int32_t)t2 >= 0);
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Marks every vertex shader slot recorded in the loaded list as unloaded, then resets
   vcVertexShaderLoadedCount and vcVertexShaderNextAddress to zero and returns the previous count. */
uint32_t VertexShaderResetLoadedList(void)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	ecx = vcVertexShaderLoadedCount;
	edx = 0u;
	eax = 0u;
	if (ecx > 0u)
	{
		do
		{
			VertexShaderSlot_loaded(VertexShaderSlots(VertexShaderLoadedSlots(eax))) = edx;
			eax++;
		} while (eax < ecx);
	}
	vcVertexShaderLoadedCount = edx;
	vcVertexShaderNextAddress = edx;
	return ecx;
}

/* Returns the D3D vertex shader handle at the base of the vertex shader slot array (0x2BF480) for the
   given slot index. */
uint32_t VertexShaderGetHandle(uint32_t slot)
{
	uint32_t eax = 0;

	eax = VertexShaderSlot_handle(VertexShaderSlots(slot));
	return eax;
}

/* Releases the vcObjects stored at 0x248D6C and 0x248D74 with vcObjectRelease and clears those globals
   together with 0x248D70. */
uint32_t IconTexoverObjectsRelease(uint32_t edx)
{
	uint32_t handle = 0, ignored = 0, ignored_2 = 0;

	handle = CreditsMeshObject;
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x001373DBu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	handle = CreditsOverlayTexture;
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x001373E7u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	CreditsMeshTexture = 0u;
	CreditsOverlayTexture = 0u;
	CreditsMeshObject = 0u;
	return edx;
}

/* Deletes each of the three vertex shaders at 0x2BF480, 0x2BF490 and 0x2BF4A0 with
   D3DDevice_DeleteVertexShader and zeroes their state blocks. */
void VertexShaderDeleteAll(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, shader_handle = 0;

	eax = VertexShaderSlot_handle(VertexShaderSlots(0));
	if (eax != 0u && VertexShaderSlot_size(VertexShaderSlots(0)) != 0u)
	{
		shader_handle = eax;
		g_edx = edx;
		x86_call(D3DDevice_DeleteVertexShader, 0x00137419u, 1, shader_handle);
		ignored = g_eax;
		edx = g_edx;
		VertexShaderSlot_handle(VertexShaderSlots(0)) = 0u;
		VertexShaderSlot_size(VertexShaderSlots(0)) = 0u;
		VertexShaderSlot_address(VertexShaderSlots(0)) = 0u;
		VertexShaderSlot_loaded(VertexShaderSlots(0)) = 0u;
	}
	eax = VertexShaderSlot_handle(VertexShaderSlots(1));
	if (eax != 0u && VertexShaderSlot_size(VertexShaderSlots(1)) != 0u)
	{
		shader_handle = eax;
		g_edx = edx;
		x86_call(D3DDevice_DeleteVertexShader, 0x00137448u, 1, shader_handle);
		ignored = g_eax;
		edx = g_edx;
		VertexShaderSlot_handle(VertexShaderSlots(1)) = 0u;
		VertexShaderSlot_size(VertexShaderSlots(1)) = 0u;
		VertexShaderSlot_address(VertexShaderSlots(1)) = 0u;
		VertexShaderSlot_loaded(VertexShaderSlots(1)) = 0u;
	}
	eax = VertexShaderSlot_handle(VertexShaderSlots(2));
	if (eax != 0u && VertexShaderSlot_size(VertexShaderSlots(2)) != 0u)
	{
		shader_handle = eax;
		x86_call(D3DDevice_DeleteVertexShader, 0x0013747Bu, 1, shader_handle);
		eax = g_eax;
		ignored_2 = g_edx;
		edx = 0u;
		VertexShaderSlot_handle(VertexShaderSlots(2)) = 0u;
		VertexShaderSlot_size(VertexShaderSlots(2)) = 0u;
		VertexShaderSlot_address(VertexShaderSlots(2)) = 0u;
		VertexShaderSlot_loaded(VertexShaderSlots(2)) = 0u;
	}
	*p_eax = eax;
	*p_edx = edx;
}

/* Loads the vertex shader of the given slot with D3DDevice_LoadVertexShader when the slot is not already
   loaded, flushing the loaded list via VertexShaderResetLoadedList if vcVertexShaderNextAddress would
   exceed the budget, and records the slot in the loaded list. */
uint32_t VertexShaderLoadSlot(uint32_t edx, uint32_t slot)
{
	uint32_t eax = 0, edi = 0, esi = 0, shader_address = 0, shader_handle = 0;

	edi = slot;
	esi = VertexShaderSlots(edi);
	if (MEM32(esi + 0xCu) != 0u)
		return edx;
	if (MEM32(esi + 4u) + vcVertexShaderNextAddress > 0x88u)
		VertexShaderResetLoadedList();
	shader_address = vcVertexShaderNextAddress;
	shader_handle = MEM32(esi);
	x86_call(D3DDevice_LoadVertexShader, 0x001374DCu, 2, shader_handle, shader_address);
	eax = vcVertexShaderNextAddress;
	edx = MEM32(esi + 4u);
	MEM32(esi + 8u) = eax;
	vcVertexShaderNextAddress = eax + edx;
	eax = vcVertexShaderLoadedCount;
	VertexShaderLoadedSlots(eax) = edi;
	MEM32(esi + 0xCu) = 1u;
	vcVertexShaderLoadedCount = eax + 1u;
	return edx;
}

/* Ensures the vertex shader slot is loaded via VertexShaderLoadSlot and, when its handle is not
   vcVertexShaderCurrent, selects it with D3DDevice_SelectVertexShader. */
uint32_t VertexShaderSelectSlot(uint32_t edx, uint32_t slot)
{
	uint32_t eax = 0, esi = 0, shader_address = 0, shader_handle = 0;

	eax = slot;
	esi = VertexShaderSlots(eax);
	if (MEM32(esi + 0xCu) == 0u)
	{
		slot = eax;
		edx = VertexShaderLoadSlot(edx, slot);
	}
	eax = MEM32(esi);
	if (vcVertexShaderCurrent != eax)
	{
		shader_address = MEM32(esi + 8u);
		shader_handle = eax;
		x86_call(D3DDevice_SelectVertexShader, 0x00137544u, 2, shader_handle, shader_address);
		edx = MEM32(esi);
		vcVertexShaderCurrent = edx;
	}
	return edx;
}

/* Sets the current vertex shader to the given handle with D3DDevice_SetVertexShader, first resetting the
   loaded list via VertexShaderResetLoadedList when the handle differs from vcVertexShaderCurrent, and
   stores it in vcVertexShaderCurrent. */
void VertexShaderSetCurrent(uint32_t shader, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, esi = 0, ignored = 0, shader_handle = 0;

	eax = vcVertexShaderCurrent;
	esi = shader;
	if (eax != esi)
	{
		ecx = VertexShaderResetLoadedList();
		shader_handle = esi;
		g_ecx = ecx;
		x86_call(D3DDevice_SetVertexShader, 0x00137569u, 1, shader_handle);
		eax = g_eax;
		ecx = g_ecx;
		ignored = g_edx;
		vcVertexShaderCurrent = esi;
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Creates vertex shaders and a pixel shader via D3DDevice_CreateVertexShader and
   D3DDevice_CreatePixelShader, storing their handles and sizes with D3DDevice_GetVertexShaderSize in
   globals. */
uint32_t D3DDeviceCreateShaders(uint32_t edx)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, edx_2 = 0, esi = 0, frame = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	esi = 0u;
	arg3 = 0u;
	VertexShaderSlot_handle(VertexShaderSlots(0)) = 0u;
	arg2 = frame;
	VertexShaderSlot_size(VertexShaderSlots(0)) = 0u;
	arg1 = 0x1BADF0u;
	VertexShaderSlot_address(VertexShaderSlots(0)) = 0u;
	arg0 = VertexShaderGeometryDeclaration_VA;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0u;
	VertexShaderSlot_loaded(VertexShaderSlots(0)) = 0u;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexShader, 0x00137979u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(frame);
		arg1 = frame + 4u;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(0)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137991u, 2, arg0, arg1);
		edx = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(0)) = MEM32(frame + 4u);
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(1)) = 0u;
	edx_2 = frame + 4u;
	arg2 = edx_2;
	VertexShaderSlot_size(VertexShaderSlots(1)) = 0u;
	arg1 = CachedObjectPassVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(1)) = 0u;
	arg0 = VertexShaderGeometryDeclaration_VA;
	MEM32(frame + 4u) = esi;
	MEM32(frame) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(1)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x001379D1u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(frame + 4u);
		arg1 = frame;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(1)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x001379E9u, 2, arg0, arg1);
		edx_2 = g_edx;
		edx_2 = MEM32(frame);
		VertexShaderSlot_size(VertexShaderSlots(1)) = edx_2;
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(2)) = 0u;
	arg2 = frame + 4u;
	VertexShaderSlot_size(VertexShaderSlots(2)) = 0u;
	arg1 = TexturedGridVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(2)) = 0u;
	arg0 = VertexShaderGeometryDeclaration_VA;
	MEM32(frame + 4u) = esi;
	MEM32(frame) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(2)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137A26u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(frame + 4u);
		arg1 = frame;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(2)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137A3Eu, 2, arg0, arg1);
		edx_2 = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(2)) = MEM32(frame);
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(3)) = 0u;
	edx_2 = frame + 4u;
	arg2 = edx_2;
	VertexShaderSlot_size(VertexShaderSlots(3)) = 0u;
	arg1 = MeshVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(3)) = 0u;
	arg0 = VertexShaderMeshDeclaration_VA;
	MEM32(frame + 4u) = esi;
	MEM32(frame) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(3)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137A7Eu, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(frame + 4u);
		arg1 = frame;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(3)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137A96u, 2, arg0, arg1);
		edx_2 = g_edx;
		edx_2 = MEM32(frame);
		VertexShaderSlot_size(VertexShaderSlots(3)) = edx_2;
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(4)) = 0u;
	arg2 = frame + 4u;
	VertexShaderSlot_size(VertexShaderSlots(4)) = 0u;
	arg1 = MeshScaledVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(4)) = 0u;
	arg0 = VertexShaderMeshDeclaration_VA;
	MEM32(frame + 4u) = esi;
	MEM32(frame) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(4)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137AD3u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(frame + 4u);
		edx_2 = frame;
		arg1 = edx_2;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(4)) = eax;
		g_edx = edx_2;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137AECu, 2, arg0, arg1);
		edx_2 = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(4)) = MEM32(frame);
	}
	x86_rep_stos32(VertexShaderLoadedSlots_VA, 0u, 8u);
	arg0 = CreditsPixelShaderDefinition_VA;
	arg1 = CreditsPixelShader_VA;
	g_edx = edx_2;
	x86_call(D3DDevice_CreatePixelShader, 0x00137B13u, 2, arg0, arg1);
	edx_2 = g_edx;
	g_esp = g_esp + 8u;
	return edx_2;
}

/* Sets the render state global at 0x1BB3D8 to -1 and zeroes the matching field of every live entry in
   the table at 0x2BDEF8. */
void RenderStateCacheReset(void)
{
	uint32_t eax = 0;

	RenderCacheResetMark = 0xFFFFFFFFu;
	eax = VertexBufferSet_used_VA(VertexBufferSets_VA);
	do
	{
		if (MEM32(eax - 4u) != 0u)
			MEM32(eax) = 0u;
		eax += 0x28u;
	} while ((int32_t)eax < 0x2BE038);
}

/* Copies vertices of position, normal and texture coordinates (0x20 bytes) into vertices of position,
   color and texture coordinates (0x18 bytes), the normal dropped and the color white (0xFFFFFFFF), 256
   at a time through the stack: MeshLockVertexBuffer copies set 4's vertices into set 3's with it. */
void VertexArrayCopyToPositionColorUv(uint32_t arg0, uint32_t arg1, uint32_t arg2)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0;
	uint32_t stack_1FFFF8 = 0, stack_1FFFFC = 0, stack_200000 = 0;

	g_esp = g_esp - 0x3818u;
	frame = g_esp;
	stack_200000 = arg0;
	stack_1FFFFC = arg1;
	stack_1FFFF8 = arg2;
	eax = arg2;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x3818u;
		return;
	}
	MEM32(frame + 0x10u) = frame + 0x1814u;
	MEM32(frame + 8u) = frame + 0x14u;
	for (;;)
	{
		if ((int32_t)eax >= 0x100)
		{
			MEM32(frame + 4u) = 0x100u;
			eax = MEM32(frame + 4u);
		}
		else
			MEM32(frame + 4u) = eax;
		edx = eax * 3u;
		eax = eax << 5;
		edx = edx << 3;
		ebx = frame + 0x14u + edx;
		MEM32(frame) = eax;
		MEM32(frame + 0xCu) = eax;
		x86_rep_movs32(MEM32(frame + 0x10u), stack_200000, MEM32(frame + 0xCu) >> 2);
		if (frame + 0x14u != ebx)
		{
			eax = frame + 0x1Cu;
			ecx = frame + 0x181Cu;
			do
			{
				MEM32(eax - 8u) = MEM32(ecx - 8u);
				MEM32(eax - 4u) = MEM32(ecx - 4u);
				MEM32(eax) = MEM32(ecx);
				MEM32(eax + 8u) = MEM32(ecx + 0x10u);
				MEM32(eax + 0xCu) = MEM32(ecx + 0x14u);
				MEM32(eax + 4u) = 0xFFFFFFFFu;
				eax += 0x18u;
				ecx += 0x20u;
			} while (eax - 8u != ebx);
			eax = MEM32(frame);
		}
		MEM32(frame) = edx;
		x86_rep_movs32(stack_1FFFFC, MEM32(frame + 8u), MEM32(frame) >> 2);
		ecx = stack_1FFFF8 - MEM32(frame + 4u);
		stack_1FFFF8 = ecx;
		stack_200000 = stack_200000 + eax;
		stack_1FFFFC = stack_1FFFFC + edx;
		if (ecx == 0u)
			break;
		eax = ecx;
	}
	g_esp = g_esp + 0x3818u;
}

/* Creates a vertex buffer of arg0 * arg1 bytes with D3DDevice_CreateVertexBuffer2 and returns the handle
   through p_eax. */
void VertexBufferCreate(uint32_t vertex_count, uint32_t stride, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, length = 0;

	eax = vertex_count;
	if (eax == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	length = eax * stride;
	g_edx = *p_edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D743u, 1, length);
	eax = g_eax;
	*p_ecx = g_ecx;
	*p_edx = g_edx;
	*p_eax = eax;
}

/* Releases a D3D resource (D3DResource_Release) when its pointer is set (not null) and does nothing when
   it is 0. The vertex-buffer releases of the sky, the water and the space scene, and
   vcMeshFreeResources, use it. */
void D3DResourceReleaseIfSet(uint32_t resource, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0;

	eax = resource;
	if (eax != 0u)
	{
		resource = eax;
		g_edx = *p_edx;
		x86_call(D3DResource_Release, 0x0013D75Eu, 1, resource);
		eax = g_eax;
		*p_edx = g_edx;
	}
	*p_eax = eax;
}

/* Sets stream source 0 to arg0 with stride arg1 through D3DDevice_SetStreamSource when the cached value
   at 0x248DB8 differs, then stores arg0 in 0x248DB8. */
void VertexStreamSourceSetCached(uint32_t buffer, uint32_t stride)
{
	uint32_t esi = 0, ignored = 0, stream_data = 0, stream_number = 0, stride_2 = 0;

	esi = buffer;
	if (VertexStreamCurrent != esi)
	{
		stride_2 = stride;
		stream_data = esi;
		stream_number = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013D77Bu, 3, stream_number, stream_data, stride_2);
		ignored = g_edx;
		VertexStreamCurrent = esi;
	}
}

/* Selects the vertex buffer at the slot's +0x24 index and sets stream source 0 with the slot's +0x20
   stride through D3DDevice_SetStreamSource when it differs from the cached 0x248DB8. */
void VertexBufferSetStream(uint32_t slot)
{
	uint32_t edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, shader = 0, stream_data = 0, stream_number = 0, stride = 0;

	esi = slot * 5u * 8u + VertexBufferSets_VA;
	if ((uint32_t)vcVertexShaderInUse != 0u)
	{
		shader = MEM32(esi + 0x10u);
		VertexShaderSetCurrent(shader, &ignored, &ignored_2);
	}
	edi = MEM32(esi + MEM32(esi + 0x24u) * 4u);
	if (VertexStreamCurrent != edi)
	{
		stride = MEM32(esi + 0x20u);
		stream_data = edi;
		stream_number = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013D7CFu, 3, stream_number, stream_data, stride);
		ignored_3 = g_edx;
		VertexStreamCurrent = edi;
	}
}

/* Locks the slot's current D3D vertex buffer with D3DVertexBuffer_Lock2 and returns a pointer for arg1
   vertices at the current offset, storing the starting vertex index in arg2 and advancing or cycling the
   buffer. */
uint32_t VertexBufferLockSpace(uint32_t slot, uint32_t vertex_count, uint32_t start_out)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, lock_flags = 0, vertex_buffer = 0;

	ebx = vertex_count;
	esi = slot * 5u;
	eax = MEM32(esi * 8u + VertexBufferSet_is_static_VA(VertexBufferSets_VA));
	esi = esi * 8u + VertexBufferSets_VA;
	ecx = 0u;
	if (eax != 0u)
	{
		if ((int32_t)MEM32(esi + 0x1Cu) <= (int32_t)(MEM32(esi + 0x18u) + ebx))
		{
			eax = 0u;
			return eax;
		}
		edi = MEM32(esi + 0x20u) * MEM32(esi + 0x18u);
		lock_flags = ecx;
		vertex_buffer = MEM32(esi + MEM32(esi + 0x24u) * 4u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, vertex_buffer, lock_flags);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		MEM32(start_out) = MEM32(esi + 0x18u);
		eax += edi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + ebx;
		return eax;
	}
	if ((int32_t)(MEM32(esi + 0x18u) + ebx) < (int32_t)MEM32(esi + 0x1Cu))
	{
		ecx = 0x20u;
		edi = MEM32(esi + 0x20u) * MEM32(esi + 0x18u);
		lock_flags = ecx;
		vertex_buffer = MEM32(esi + MEM32(esi + 0x24u) * 4u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, vertex_buffer, lock_flags);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		MEM32(start_out) = MEM32(esi + 0x18u);
		eax += edi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + ebx;
		return eax;
	}
	edx = MEM32(esi + 0x24u) + 1u;
	MEM32(esi + 0x18u) = ecx;
	MEM32(esi + 0x24u) = edx;
	if ((int32_t)edx <= 3)
	{
		edi = MEM32(esi + 0x20u) * MEM32(esi + 0x18u);
		lock_flags = ecx;
		vertex_buffer = MEM32(esi + MEM32(esi + 0x24u) * 4u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, vertex_buffer, lock_flags);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		MEM32(start_out) = MEM32(esi + 0x18u);
		eax += edi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + ebx;
		return eax;
	}
	MEM32(esi + 0x24u) = ecx;
	edi = MEM32(esi + 0x20u) * MEM32(esi + 0x18u);
	lock_flags = ecx;
	vertex_buffer = MEM32(esi + MEM32(esi + 0x24u) * 4u);
	x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, vertex_buffer, lock_flags);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(start_out) = MEM32(esi + 0x18u);
	eax += edi;
	MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + ebx;
	return eax;
}

/* When the slot's +0x14 flag is set, locks its first D3D vertex buffer with D3DVertexBuffer_Lock2 and
   returns a pointer to vertex arg2 at the buffer's stride. */
uint32_t VertexBufferLockVertex(uint32_t slot, uint32_t vertex_index)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, lock_flags = 0, vertex_buffer = 0;

	eax = slot * 5u;
	ecx = MEM32(eax * 8u + VertexBufferSet_is_static_VA(VertexBufferSets_VA));
	eax = eax * 8u + VertexBufferSets_VA;
	if (ecx == 0u)
	{
		eax = 0u;
		return eax;
	}
	esi = MEM32(eax + 0x20u) * vertex_index;
	lock_flags = 0u;
	vertex_buffer = MEM32(eax);
	x86_call(D3DVertexBuffer_Lock2, 0x0013D89Fu, 2, vertex_buffer, lock_flags);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	eax += esi;
	return eax;
}

/* Makes the renderer's vertex buffers: four of 512 KB, four of 384 KB, one of 768 KB, one of 4 MB, and
   one more. */
uint32_t vcRenderBuffersInit(uint32_t edx)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, length = 0;

	x86_rep_stos32(VertexBufferSets_VA, 0u, 0x50u);
	edi = VertexBufferSets(1);
	esi = 0u;
	do
	{
		length = 0x80000u;
		MEM32(edi) = esi;
		g_edx = edx;
		x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D8DCu, 1, length);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		MEM32(edi) = eax;
		edi += 4u;
	} while ((int32_t)edi < 0x2BDF18);
	VertexBufferSet_capacity(VertexBufferSets(1)) = 0x4000u;
	VertexBufferSet_stride(VertexBufferSets(1)) = 0x20u;
	VertexBufferSet_used(VertexBufferSets(1)) = esi;
	VertexBufferSet_shader(VertexBufferSets(1)) = 0x112u;
	VertexBufferSet_is_static(VertexBufferSets(1)) = esi;
	VertexBufferSet_current(VertexBufferSets(1)) = esi;
	edi = VertexBufferSets(2);
	do
	{
		length = 0x60000u;
		MEM32(edi) = esi;
		g_edx = edx;
		x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D92Cu, 1, length);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		MEM32(edi) = eax;
		edi += 4u;
	} while ((int32_t)edi < 0x2BDF40);
	length = 0xC0000u;
	VertexBufferSet_capacity(VertexBufferSets(2)) = 0x4000u;
	VertexBufferSet_stride(VertexBufferSets(2)) = 0x18u;
	VertexBufferSet_used(VertexBufferSets(2)) = esi;
	VertexBufferSet_shader(VertexBufferSets(2)) = 0x142u;
	VertexBufferSet_is_static(VertexBufferSets(2)) = esi;
	VertexBufferSet_current(VertexBufferSets(2)) = esi;
	VertexBufferSet_buffers(VertexBufferSets(3))[0] = esi;
	VertexBufferSet_buffers(VertexBufferSets(3))[1] = esi;
	VertexBufferSet_buffers(VertexBufferSets(3))[2] = esi;
	VertexBufferSet_buffers(VertexBufferSets(3))[3] = esi;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D98Cu, 1, length);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	VertexBufferSet_shader(VertexBufferSets(3)) = 0x142u;
	length = 0x400000u;
	VertexBufferSet_buffers(VertexBufferSets(3))[0] = eax;
	VertexBufferSet_capacity(VertexBufferSets(3)) = 0x8000u;
	VertexBufferSet_stride(VertexBufferSets(3)) = 0x18u;
	VertexBufferSet_used(VertexBufferSets(3)) = esi;
	VertexBufferSet_is_static(VertexBufferSets(3)) = 1u;
	VertexBufferSet_current(VertexBufferSets(3)) = esi;
	VertexBufferSet_buffers(VertexBufferSets(4))[0] = esi;
	VertexBufferSet_buffers(VertexBufferSets(4))[1] = esi;
	VertexBufferSet_buffers(VertexBufferSets(4))[2] = esi;
	VertexBufferSet_buffers(VertexBufferSets(4))[3] = esi;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D9E4u, 1, length);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	VertexBufferSet_is_static(VertexBufferSets(4)) = 1u;
	VertexBufferSet_used(VertexBufferSets(4)) = esi;
	VertexBufferSet_current(VertexBufferSets(4)) = esi;
	VertexBufferSet_buffers(VertexBufferSets(4))[0] = eax;
	VertexBufferSet_capacity(VertexBufferSets(4)) = 0x20000u;
	VertexBufferSet_stride(VertexBufferSets(4)) = 0x20u;
	VertexBufferSet_shader(VertexBufferSets(4)) = 0x112u;
	return VertexBufferCreateGlobal(edx);
}

/* Releases every non-null D3D vertex buffer in the 0x2BDEE0 slot records with D3DResource_Release and
   clears each record's offset, stride, capacity and buffer index before returning
   VertexBufferReleaseGlobal(edx). */
uint32_t VertexBufferReleaseAll(uint32_t edx)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, resource = 0;

	esi = VertexBufferSets_VA;
	ebx = 0u;
	do
	{
		edi = 0u;
		do
		{
			eax = MEM32(esi + edi * 4u);
			if (eax != ebx)
			{
				resource = eax;
				g_edx = edx;
				x86_call(D3DResource_Release, 0x0013DA3Fu, 1, resource);
				ignored = g_eax;
				edx = g_edx;
			}
			edi++;
		} while ((int32_t)edi < 4);
		MEM32(esi + 0x1Cu) = ebx;
		MEM32(esi + 0x20u) = ebx;
		MEM32(esi + 0x18u) = ebx;
		MEM32(esi + 0x24u) = ebx;
		esi += 0x28u;
	} while ((int32_t)esi < 0x2BE020);
	return VertexBufferReleaseGlobal(edx);
}

/* Fills vertex buffer set 2 with vertices of 0x18 bytes from up to three arrays: the positions (arg1,
   three floats each), the texture coordinates (arg2, two floats each, when given) and the colors (arg3,
   one D3DCOLOR each, when given), in groups of up to 256 (VertexBufferLockSpace); then sets the vertex
   shader and stream for the set and answers the first vertex's index. SceneDrawIndexedGeometry,
   vcObjectDraw, MeshDrawIndexed and RenderCachedObjectGeometry use it, as
   VertexBufferFillPositionNormalUv for set 1. */
uint32_t VertexBufferFillPositionColorUv(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, shader = 0, slot = 0, start_out = 0, stream_data = 0, stream_number = 0, stride = 0, vertex_count = 0;
	uint32_t stack_1FFFF8 = 0, saved_arg1 = 0, stack = 0;

	g_esp = g_esp - 0x181Cu;
	frame = g_esp;
	stack = arg0;
	saved_arg1 = arg1;
	stack_1FFFF8 = arg2;
	edi = arg0;
	start_out = frame + 0x14u;
	vertex_count = edi;
	slot = 2u;
	MEM32(frame + 0x14u) = 0xFFFFFFFFu;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	ebx = arg3;
	MEM32(frame) = eax;
	if (ebx == 0u)
	{
		ebx = stack_1FFFF8;
		if (ebx == 0u)
		{
			if (edi != 0u)
			{
				MEM32(frame + 0x10u) = frame + 0x18u;
				edx = saved_arg1;
				for (;;)
				{
					eax = frame + 0x18u;
					ebx = edi;
					if ((int32_t)edi >= 0x100)
						ebx = 0x100u;
					MEM32(frame + 4u) = ebx;
					ebx = (ebx * 3u) << 3;
					ecx = frame + 0x18u + ebx;
					if (frame + 0x18u != ecx)
					{
						do
						{
							MEM32(eax) = MEM32(edx);
							MEM32(eax + 4u) = MEM32(edx + 4u);
							MEM32(eax + 8u) = MEM32(edx + 8u);
							eax += 0x18u;
							edx += 0xCu;
						} while (eax != ecx);
					}
					stack = edi - MEM32(frame + 4u);
					MEM32(frame + 8u) = ebx;
					x86_rep_movs32(MEM32(frame), MEM32(frame + 0x10u), MEM32(frame + 8u) >> 2);
					MEM32(frame) = MEM32(frame) + ebx;
					if (stack == 0u)
						break;
					edi = stack;
				}
			}
		}
		else if (edi != 0u)
		{
			edx = saved_arg1;
			MEM32(frame + 0x10u) = frame + 0x18u;
			for (;;)
			{
				esi = edi;
				if ((int32_t)edi >= 0x100)
					esi = 0x100u;
				MEM32(frame + 4u) = esi;
				esi = (esi * 3u) << 3;
				ecx = frame + 0x18u + esi;
				MEM32(frame + 0xCu) = esi;
				if (frame + 0x18u != ecx)
				{
					eax = frame + 0x20u;
					do
					{
						MEM32(eax - 8u) = MEM32(edx);
						MEM32(eax - 4u) = MEM32(edx + 4u);
						MEM32(eax) = MEM32(edx + 8u);
						MEM32(eax + 8u) = MEM32(ebx);
						MEM32(eax + 0xCu) = MEM32(ebx + 4u);
						eax += 0x18u;
						edx += 0xCu;
						ebx += 8u;
					} while (eax - 8u != ecx);
					edi = stack;
				}
				stack = edi - MEM32(frame + 4u);
				MEM32(frame + 8u) = esi;
				x86_rep_movs32(MEM32(frame), MEM32(frame + 0x10u), MEM32(frame + 8u) >> 2);
				MEM32(frame) = MEM32(frame) + MEM32(frame + 0xCu);
				if (stack == 0u)
					break;
				edi = stack;
			}
		}
	}
	else
	{
		ecx = stack_1FFFF8;
		if (ecx == 0u)
		{
			if (edi != 0u)
			{
				MEM32(frame + 0x10u) = frame + 0x18u;
				edx = saved_arg1;
				for (;;)
				{
					eax = edi;
					if ((int32_t)edi >= 0x100)
						eax = 0x100u;
					MEM32(frame + 4u) = eax;
					eax = (eax * 3u) << 3;
					ecx = frame + 0x18u + eax;
					MEM32(frame + 0xCu) = eax;
					if (frame + 0x18u != ecx)
					{
						eax = frame + 0x20u;
						do
						{
							MEM32(eax - 8u) = MEM32(edx);
							MEM32(eax - 4u) = MEM32(edx + 4u);
							MEM32(eax) = MEM32(edx + 8u);
							MEM32(eax + 4u) = MEM32(ebx);
							eax += 0x18u;
							edx += 0xCu;
							ebx += 4u;
						} while (eax - 8u != ecx);
						eax = MEM32(frame + 0xCu);
					}
					stack = edi - MEM32(frame + 4u);
					MEM32(frame + 8u) = eax;
					x86_rep_movs32(MEM32(frame), MEM32(frame + 0x10u), MEM32(frame + 8u) >> 2);
					MEM32(frame) = MEM32(frame) + MEM32(frame + 0xCu);
					if (stack == 0u)
						break;
					edi = stack;
				}
			}
		}
		else if (edi != 0u)
		{
			MEM32(frame + 0x10u) = frame + 0x18u;
			edx = saved_arg1;
			for (;;)
			{
				eax = edi;
				if ((int32_t)edi >= 0x100)
					eax = 0x100u;
				MEM32(frame + 4u) = eax;
				eax = (eax * 3u) << 3;
				MEM32(frame + 0xCu) = eax;
				eax += frame + 0x18u;
				MEM32(frame + 8u) = eax;
				if (frame + 0x18u != eax)
				{
					eax = frame + 0x20u;
					do
					{
						MEM32(eax - 8u) = MEM32(edx);
						MEM32(eax - 4u) = MEM32(edx + 4u);
						MEM32(eax) = MEM32(edx + 8u);
						MEM32(eax + 8u) = MEM32(ecx);
						MEM32(eax + 0xCu) = MEM32(ecx + 4u);
						MEM32(eax + 4u) = MEM32(ebx);
						eax += 0x18u;
						edx += 0xCu;
						ebx += 4u;
						ecx += 8u;
					} while (eax - 8u != MEM32(frame + 8u));
					stack_1FFFF8 = ecx;
				}
				eax = MEM32(frame + 0xCu);
				stack = edi - MEM32(frame + 4u);
				MEM32(frame + 8u) = eax;
				x86_rep_movs32(MEM32(frame), MEM32(frame + 0x10u), MEM32(frame + 8u) >> 2);
				MEM32(frame) = MEM32(frame) + eax;
				if (stack == 0u)
					break;
				ecx = stack_1FFFF8;
				edi = stack;
			}
		}
	}
	if ((uint32_t)vcVertexShaderInUse != 0u)
	{
		shader = VertexBufferSet_shader(VertexBufferSets(2));
		VertexShaderSetCurrent(shader, &ignored, &ignored_2);
	}
	esi = MEM32(VertexBufferSet_current(VertexBufferSets(2)) * 4u + VertexBufferSets(2));
	if (VertexStreamCurrent != esi)
	{
		stride = VertexBufferSet_stride(VertexBufferSets(2));
		stream_data = esi;
		stream_number = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013DDA2u, 3, stream_number, stream_data, stride);
		edx = g_edx;
		VertexStreamCurrent = esi;
	}
	eax = MEM32(frame + 0x14u);
	g_esp = g_esp + 0x181Cu;
	return eax;
}

/* Fills vertex buffer set 1 with the vertices of three arrays: the position, the normal and, when arg3
   is given, the texture coordinates of each, 0x20 bytes a vertex, in groups of up to 256
   (VertexBufferLockSpace); answers the first vertex's index. SceneDrawIndexedGeometry, vcObjectDraw,
   MeshDrawIndexed and RenderCachedObjectGeometry use it. */
uint32_t VertexBufferFillPositionNormalUv(uint32_t count, uint32_t positions, uint32_t normals, uint32_t uvs)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, shader = 0, slot = 0, start_out = 0, stream_data = 0, stream_number = 0, stride = 0, vertex_count = 0;
	uint32_t stack_1FFFF4 = 0, saved_normals = 0, saved_positions = 0, stack = 0;

	g_esp = g_esp - 0x201Cu;
	frame = g_esp;
	stack = count;
	saved_positions = positions;
	saved_normals = normals;
	stack_1FFFF4 = uvs;
	esi = count;
	start_out = frame + 0xCu;
	vertex_count = esi;
	slot = 1u;
	MEM32(frame + 0xCu) = 0xFFFFFFFFu;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	ecx = uvs;
	MEM32(frame) = eax;
	if (ecx == 0u)
	{
		if (esi != 0u)
		{
			ebx = saved_normals;
			MEM32(frame + 0x10u) = frame + 0x18u;
			edx = saved_positions;
			for (;;)
			{
				eax = esi;
				if ((int32_t)esi >= 0x100)
					eax = 0x100u;
				esi = eax << 5;
				ecx = frame + 0x18u + esi;
				MEM32(frame + 4u) = eax;
				MEM32(frame + 0x14u) = esi;
				if (frame + 0x18u != ecx)
				{
					eax = frame + 0x20u;
					do
					{
						MEM32(eax - 8u) = MEM32(edx);
						MEM32(eax - 4u) = MEM32(edx + 4u);
						MEM32(eax) = MEM32(edx + 8u);
						MEM32(eax + 4u) = MEM32(ebx);
						MEM32(eax + 8u) = MEM32(ebx + 4u);
						MEM32(eax + 0xCu) = MEM32(ebx + 8u);
						eax += 0x20u;
						edx += 0xCu;
						ebx += 0xCu;
					} while (eax - 8u != ecx);
					eax = MEM32(frame + 4u);
				}
				stack = stack - eax;
				MEM32(frame + 8u) = esi;
				x86_rep_movs32(MEM32(frame), MEM32(frame + 0x10u), MEM32(frame + 8u) >> 2);
				MEM32(frame) = MEM32(frame) + MEM32(frame + 0x14u);
				if (stack == 0u)
					break;
				esi = stack;
			}
		}
	}
	else if (esi != 0u)
	{
		ebx = saved_normals;
		MEM32(frame + 0x10u) = frame + 0x18u;
		edx = saved_positions;
		for (;;)
		{
			if ((int32_t)esi >= 0x100)
				esi = 0x100u;
			MEM32(frame + 4u) = esi;
			esi = esi << 5;
			eax = frame + 0x18u + esi;
			MEM32(frame + 0x14u) = esi;
			MEM32(frame + 8u) = eax;
			if (frame + 0x18u != eax)
			{
				eax = frame + 0x20u;
				do
				{
					MEM32(eax - 8u) = MEM32(edx);
					MEM32(eax - 4u) = MEM32(edx + 4u);
					MEM32(eax) = MEM32(edx + 8u);
					MEM32(eax + 4u) = MEM32(ebx);
					MEM32(eax + 8u) = MEM32(ebx + 4u);
					MEM32(eax + 0xCu) = MEM32(ebx + 8u);
					MEM32(eax + 0x10u) = MEM32(ecx);
					MEM32(eax + 0x14u) = MEM32(ecx + 4u);
					eax += 0x20u;
					edx += 0xCu;
					ebx += 0xCu;
					ecx += 8u;
				} while (eax - 8u != MEM32(frame + 8u));
				stack_1FFFF4 = ecx;
			}
			stack = stack - MEM32(frame + 4u);
			MEM32(frame + 8u) = esi;
			x86_rep_movs32(MEM32(frame), MEM32(frame + 0x10u), MEM32(frame + 8u) >> 2);
			MEM32(frame) = MEM32(frame) + MEM32(frame + 0x14u);
			if (stack == 0u)
				break;
			ecx = stack_1FFFF4;
			esi = stack;
		}
	}
	if ((uint32_t)vcVertexShaderInUse != 0u)
	{
		shader = VertexBufferSet_shader(VertexBufferSets(1));
		VertexShaderSetCurrent(shader, &ignored, &ignored_2);
	}
	esi = MEM32(VertexBufferSet_current(VertexBufferSets(1)) * 4u + VertexBufferSets(1));
	if (VertexStreamCurrent != esi)
	{
		stride = VertexBufferSet_stride(VertexBufferSets(1));
		stream_data = esi;
		stream_number = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013DFC1u, 3, stream_number, stream_data, stride);
		edx = g_edx;
		VertexStreamCurrent = esi;
	}
	eax = MEM32(frame + 0xCu);
	g_esp = g_esp + 0x201Cu;
	return eax;
}

/* Sets the render target to the surface of the texture at 0x248DBC, clears it, sets the viewport via
   vcRectSet and vcScreenSetViewport, calls RenderMaterialBind and LightEnableFromObjectLists, then
   restores the previous render target and viewport and releases the surfaces with D3DResource_Release. */
void RenderToTexture(uint32_t camera, uint32_t object_handle, uint32_t world_transform, uint32_t view_transform)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, bottom = 0, camera_2 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, rect = 0, resource = 0, right = 0, top = 0;
	uint32_t saved_view_transform = 0, saved_world_transform = 0, stack_1FFFFC = 0, saved_camera = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	saved_camera = camera;
	saved_world_transform = world_transform;
	saved_view_transform = view_transform;
	eax = object_handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			stack_1FFFFC = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack_1FFFFC = eax;
		}
	}
	else
		stack_1FFFFC = vcObjectCacheData;
	if (ShadowMaterialsMade == 0u)
	{
		g_esp = g_esp + 0x34u;
		return;
	}
	eax = x86_call(D3DDevice_GetRenderTarget2, 0x0013E5CFu, 0);
	ebx = eax;
	eax = x86_call(D3DDevice_GetDepthStencilSurface2, 0x0013E5D6u, 0);
	arg1 = 0u;
	arg0 = ShadowRenderTexture;
	ebp = eax;
	eax = x86_call(D3DTexture_GetSurfaceLevel2, 0x0013E5E6u, 2, arg0, arg1);
	esi = eax;
	arg1 = 0u;
	arg0 = esi;
	x86_call(D3DDevice_SetRenderTarget, 0x0013E5F0u, 2, arg0, arg1);
	ecx = g_ecx;
	arg5 = 0u;
	arg4 = 0u;
	arg3 = 0u;
	arg2 = 0xF0u;
	arg1 = 0u;
	arg0 = 0u;
	g_ecx = ecx;
	x86_call(D3DDevice_Clear, 0x0013E604u, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	bottom = 0x1FEu;
	right = 0x1FEu;
	top = 1u;
	left = 1u;
	rect = frame;
	ignored = x86_call(vcRectSet_entry, 0x0013E61Cu, 5, rect, left, top, right, bottom);
	rect = frame;
	x86_call(vcScreenSetViewport_entry, 0x0013E626u, 1, rect);
	ignored_2 = g_edx;
	edi = saved_camera;
	edx = ShadowFillMaterial;
	camera_2 = edi;
	material = frame + 0x10u;
	MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x10u) = edx;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_3);
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	matrix = saved_view_transform;
	ViewTransformSet(matrix);
	matrix = saved_world_transform;
	WorldTransformSet(matrix);
	eax = stack_1FFFFC;
	if (MEM16(eax + 0xDEu) == 0xCu)
	{
		handle = MEM32(eax + 0xDCu);
		vcObjectDraw(handle);
	}
	matrix = edi + 0x1D0u;
	ViewTransformSet(matrix);
	matrix = edi + 0x150u;
	WorldTransformSet(matrix);
	arg1 = ebp;
	arg0 = ebx;
	x86_call(D3DDevice_SetRenderTarget, 0x0013E6B1u, 2, arg0, arg1);
	ignored_3 = g_ecx;
	rect = edi + 0x2C0u;
	x86_call(vcScreenSetViewport_entry, 0x0013E6BDu, 1, rect);
	edx = g_edx;
	resource = ebx;
	g_edx = edx;
	x86_call(D3DResource_Release, 0x0013E6C6u, 1, resource);
	ignored = g_eax;
	edx = g_edx;
	resource = ebp;
	g_edx = edx;
	x86_call(D3DResource_Release, 0x0013E6CCu, 1, resource);
	ignored = g_eax;
	edx = g_edx;
	resource = esi;
	g_edx = edx;
	x86_call(D3DResource_Release, 0x0013E6D2u, 1, resource);
	ignored = g_eax;
	edx = g_edx;
	g_esp = g_esp + 0x34u;
}

/* Renders indexed-vertex geometry batches for cached objects, resolving
   vcObjectCacheHandle/vcObjectCacheData entries, setting vertex shader constants and render states, and
   calling D3DDevice_DrawIndexedVertices for each entry (with an extra scaled pass). */
uint32_t RenderCachedObjectGeometry(uint32_t camera, uint32_t item)
{
	uint32_t a = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, b = 0, base_vertex_index = 0, camera_2 = 0, color = 0, count = 0, count_2 = 0, cull_mode = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, normals = 0, out = 0, positions = 0, primitive_type = 0, result = 0, right = 0, slot = 0, uvs = 0, vector = 0, vector_2 = 0, vertex_count = 0;
	uint32_t stack_14C = 0, stack = 0, saved_ecx = 0, stack_158 = 0, stack_15C = 0, saved_ebp = 0, stack_164 = 0, stack_168 = 0, saved_item = 0, saved_camera = 0;

	g_esp = g_esp - 0x148u;
	frame = g_esp;
	saved_camera = camera;
	saved_item = item;
	edx = vcObjectCacheHandle;
	edi = item;
	eax = MEM32(edi + 0x40u);
	ebx = 0u;
	if (eax != edx)
	{
		if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			stack_168 = ebx;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			stack_168 = eax;
		}
		esi = stack_168;
	}
	else
	{
		eax = vcObjectCacheData;
		esi = eax;
		stack_168 = esi;
	}
	ecx = MEM32(edi + 0x44u);
	if (ecx != edx)
	{
		if (ecx == ebx || (ecx & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x148u;
			return eax;
		}
		vcObjectCacheHandle = ecx;
		eax = vcClassByType(ecx >> 16);
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
		vcObjectCacheData = ecx;
		stack_15C = ecx;
	}
	else
		stack_15C = eax;
	if (stack_15C == ebx)
	{
		g_esp = g_esp + 0x148u;
		return eax;
	}
	MEM32(frame + 0x10u) = MEM32(edi + 0x44u);
	camera_2 = camera;
	material = esi + MEM32(edi + 0x48u) * 9u * 4u + 0x47Cu;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2);
	count_2 = ebx;
	more_lights = ebx;
	lights = ebx;
	LightEnableFromObjectLists(lights, more_lights, count_2);
	eax = vcRenderStates(93);
	vcVertexShaderInUse = ebx;
	if (eax != ebx)
	{
		eax = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = ebx;
		D3D__DirtyFlags = eax;
		D3D__RenderState(93) = ebx;
	}
	MEM32(frame + 0x38u) = MEM32(esi);
	MEM32(frame + 0x3Cu) = MEM32(esi + 0xCu);
	MEM32(frame + 0x40u) = MEM32(esi + 0x18u);
	MEM32(frame + 0x44u) = 0u;
	MEM32(frame + 0x48u) = MEM32(esi + 4u);
	MEM32(frame + 0x4Cu) = MEM32(esi + 0x10u);
	MEM32(frame + 0x50u) = MEM32(esi + 0x1Cu);
	MEM32(frame + 0x54u) = 0u;
	MEM32(frame + 0x58u) = MEM32(esi + 8u);
	MEM32(frame + 0x5Cu) = MEM32(esi + 0x14u);
	MEM32(frame + 0x60u) = MEM32(esi + 0x20u);
	MEM32(frame + 0x64u) = 0u;
	MEM32(frame + 0x68u) = MEM32(esi + 0x24u);
	MEM32(frame + 0x6Cu) = MEM32(esi + 0x28u);
	MEM32(frame + 0x70u) = MEM32(esi + 0x2Cu);
	MEM32(frame + 0x74u) = 0x3F800000u;
	ebp = MEM32(esi + 0xCCu);
	saved_ebp = ebp;
	stack = ebx;
	if ((int32_t)MEM32(esi + 0xC8u) <= (int32_t)ebx)
	{
		ecx = vcRenderStates(93);
		eax = 3u;
		vcVertexShaderInUse = 1u;
		if (ecx != 3u)
		{
			ecx = D3D__DirtyFlags | 0x2000u;
			vcRenderStates(93) = eax;
			D3D__DirtyFlags = ecx;
			D3D__RenderState(93) = eax;
		}
		g_esp = g_esp + 0x148u;
		return eax;
	}
	do
	{
		eax = MEM32(ebp);
		if (eax != ebx && (MEM8(ebp + 0xCu) & 4u) == 0u)
		{
			if (eax != vcObjectCacheHandle)
			{
				if ((eax & ~0xFFFFFFu) != 0u)
					stack_164 = ebx;
				else
				{
					vcObjectCacheHandle = eax;
					eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
					vcObjectCacheData = eax;
					stack_164 = eax;
				}
				edi = stack_164;
			}
			else
			{
				edi = vcObjectCacheData;
				stack_164 = edi;
			}
			ebx = MEM32(edi + 8u);
			ecx = 0u;
			edx = 0u;
			if ((int32_t)ebx > 0)
			{
				esi = edi + 0x18u;
				do
				{
					if (FLOAT_AT(esi) < 0.0f || FLOAT_AT(esi) > FLOAT_AT(saved_item + 0x50u))
						break;
					ecx += MEM32(edi + 4u);
					esi += 4u;
					edx++;
				} while ((int32_t)edx < (int32_t)ebx);
				esi = stack_168;
			}
			if ((int32_t)ecx < (int32_t)MEM32(edi + 0xCu))
			{
				eax = MEM32(ebp + 8u);
				MEM32(frame + 0x24u) = MEM32(ebp + 4u);
				stack_14C = 0u;
				if ((int32_t)eax > 0)
				{
					ecx = (ecx * 3u) << 3;
					saved_ecx = ecx;
					stack_158 = ebp + 0x10u;
					do
					{
						if (MEM32(frame + 0x10u) == MEM32(stack_158))
						{
							ebp = MEM32(edi + 0x7Cu) + ecx;
							if ((MEM8(edi) & 1u) == 0u)
							{
								slot = MEM32(edi + 0x60u);
								VertexBufferSetStream(slot);
								ebx = MEM32(edi + 0x64u) + MEM32(ebp);
							}
							else
							{
								edx = MEM32(ebp);
								ebx = MEM32(edi + 0xB0u);
								eax = (edx * 3u) << 2;
								esi = 0u;
								ecx = MEM32(saved_ebp + 0x130u) + eax;
								if (ebx != 0u)
									esi = ebx + edx * 8u;
								ebx = MEM32(edi + 0xB4u);
								if (ebx == 0u)
								{
									uvs = esi;
									normals = MEM32(saved_ebp + 0x134u) + eax;
									positions = ecx;
									count = MEM32(ebp + 0xCu);
									eax = VertexBufferFillPositionNormalUv(count, positions, normals, uvs);
									ebx = eax;
								}
								else
								{
									arg3 = ebx + edx * 4u;
									arg2 = esi;
									arg1 = ecx;
									arg0 = MEM32(ebp + 0xCu);
									eax = VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3);
									ebx = eax;
								}
							}
							if ((MEM8(edi) & 1u) == 0u)
							{
								right = frame + 0x38u;
								left = (MEM32(frame + 0x24u) << 6) + MEM32(stack_168 + 0xD0u);
								result = frame + 0x88u;
								MatrixMultiply4x4(result, left, right);
							}
							else
							{
								x86_rep_movs32(frame + 0x88u, frame + 0x38u, 0x10u);
								edi = stack_164;
							}
							esi = saved_camera;
							b = esi + 0x210u;
							a = frame + 0x88u;
							out = frame + 0xC8u;
							Matrix4x4MultiplyTransposed(out, a, b);
							edx = frame + 0xC8u;
							ecx = 0x60u;
							g_ecx = ecx;
							g_edx = edx;
							x86_call(D3DDevice_SetVertexShaderConstant4, 0x00140B64u, 0);
							b = esi + 0x150u;
							a = frame + 0x88u;
							out = frame + 0x108u;
							Matrix4x4MultiplyTransposed(out, a, b);
							esi = 0xCu;
							arg0 = 0xCu;
							edx = frame + 0x108u;
							ecx = 0x6Cu;
							g_ecx = ecx;
							g_edx = edx;
							x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00140B9Au, 1, arg0);
							edx = frame + 0x28u;
							ecx = 0x66u;
							MEM32(frame + 0x28u) = 0u;
							MEM32(frame + 0x2Cu) = 0x3F800000u;
							MEM32(frame + 0x30u) = 0x40000000u;
							MEM32(frame + 0x34u) = 0x3F000000u;
							g_ecx = ecx;
							g_edx = edx;
							ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140BC8u, 0);
							vector_2 = frame;
							MEM32(frame) = 0xBF800000u;
							MEM32(frame + 4u) = 0xBF800000u;
							MEM32(frame + 8u) = 0x3F800000u;
							MEM32(frame + 0x84u) = 0u;
							Vector3Normalize(vector_2);
							matrix = frame + 0x88u;
							vector = frame;
							out = frame + 0x78u;
							Matrix4x4TransformVector(out, vector, matrix);
							color = frame + 0x14u;
							ColorGetObjectColor(color);
							ecx = vcRenderTextureStageStates(15);
							eax = 0u;
							MEM32(frame + 0x20u) = MEM32(stack_15C + 0x30u);
							if (ecx != 0u)
							{
								ecx = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(15) = eax;
								D3D__DirtyFlags = ecx;
								D3D__TextureState(15) = eax;
							}
							if (vcRenderTextureStageStates(19) != eax)
							{
								ecx = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(19) = eax;
								D3D__DirtyFlags = ecx;
								D3D__TextureState(19) = eax;
							}
							edx = frame + 0x14u;
							ecx = 0x64u;
							g_ecx = ecx;
							g_edx = edx;
							ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140C83u, 0);
							edx = frame + 0x78u;
							ecx = 0x65u;
							g_ecx = ecx;
							g_edx = edx;
							ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140C94u, 0);
							slot = 0u;
							VertexShaderSelectSlot(edx, slot);
							base_vertex_index = ebx;
							index_data = 0u;
							x86_call(D3DDevice_SetIndices, 0x00140CA6u, 2, index_data, base_vertex_index);
							ignored = g_eax;
							ignored_2 = g_ecx;
							ignored_3 = g_edx;
							index_data_2 = MEM32(ebp + 0x14u);
							vertex_count = MEM32(ebp + 0x10u);
							primitive_type = 5u;
							ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x00140CB5u, 3, primitive_type, vertex_count, index_data_2);
							if ((MEM8(stack_15C + 0x38u) & 2u) == 0u && x87_round(FLOAT_AT(saved_camera + 0x2B4u) * FLOAT_AT(saved_item + 0x50u)) < 3e+02)
							{
								edx = frame + 0x14u;
								ecx = 0x64u;
								MEM32(frame + 0x14u) = 0u;
								MEM32(frame + 0x18u) = 0u;
								MEM32(frame + 0x1Cu) = 0u;
								MEM32(frame + 0x20u) = 0x3F800000u;
								MEM32(frame) = 0x3D75C28Fu;
								MEM32(frame + 4u) = 0u;
								MEM32(frame + 8u) = 0u;
								MEM32(frame + 0xCu) = 0u;
								g_ecx = ecx;
								g_edx = edx;
								ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140D39u, 0);
								edx = frame;
								ecx = 0x65u;
								g_ecx = ecx;
								g_edx = edx;
								ignored = x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140D47u, 0);
								slot = 1u;
								VertexShaderSelectSlot(edx, slot);
								edx = vcRenderTextureStageStates(12);
								ebx = vcRenderStates(147);
								eax = vcTextureStageStateStackTop + 1u;
								ecx = (eax * 3u) << 2;
								eax++;
								vcTextureStageStateStackTop = eax;
								MEM32(ecx + TextureStageStateStack_VA) = 0u;
								eax = (eax * 3u) << 2;
								MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = esi;
								MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edx;
								ecx = vcRenderTextureStageStates(44);
								MEM32(eax + TextureStageStateStack_VA) = 1u;
								MEM32(eax + TextureStageSave_state_VA(TextureStageStateStack_VA)) = esi;
								esi = vcRenderStates(57);
								MEM32(eax + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ecx;
								eax = vcRenderStateStackTop + 1u;
								RenderStateSave_state(RenderStateStack(eax)) = 0x39u;
								RenderStateSave_value(RenderStateStack(eax)) = esi;
								eax++;
								RenderStateSave_state(RenderStateStack(eax)) = 0x93u;
								vcRenderStateStackTop = eax;
								RenderStateSave_value(RenderStateStack(eax)) = ebx;
								eax = 3u;
								if (edx != 3u)
								{
									edx = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(12) = eax;
									D3D__DirtyFlags = edx;
									D3D__TextureState(12) = eax;
								}
								if (ecx != eax)
								{
									ecx = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(44) = eax;
									D3D__DirtyFlags = ecx;
									D3D__TextureState(44) = eax;
								}
								edx = 0x201u;
								if (esi != 0x201u)
								{
									ecx = 0x40354u;
									vcRenderStates(57) = edx;
									g_ecx = ecx;
									g_edx = edx;
									ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00140E3Bu, 0);
								}
								eax = 0x900u;
								if (vcRenderStates(147) != 0x900u)
								{
									cull_mode = eax;
									vcRenderStates(147) = eax;
									x86_call(D3DDevice_SetRenderState_CullMode, 0x00140E55u, 1, cull_mode);
									ignored = g_eax;
									ignored_2 = g_ecx;
								}
								index_data_2 = MEM32(ebp + 0x14u);
								vertex_count = MEM32(ebp + 0x10u);
								primitive_type = 5u;
								ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x00140E64u, 3, primitive_type, vertex_count, index_data_2);
								vcRenderRestoreStateStacks(&ignored, &ignored_2, &edi);
							}
							ebp = saved_ebp;
							esi = stack_168;
						}
						ecx = saved_ecx + 0x18u;
						eax = stack_14C + 1u;
						stack_14C = eax;
						saved_ecx = ecx;
						stack_158 = stack_158 + 0x24u;
					} while ((int32_t)eax < (int32_t)MEM32(ebp + 8u));
				}
			}
			ebx = 0u;
		}
		ebp += 0x138u;
		eax = stack + 1u;
		stack = eax;
		saved_ebp = ebp;
	} while ((int32_t)eax < (int32_t)MEM32(esi + 0xC8u));
	ecx = vcRenderStates(93);
	eax = 3u;
	vcVertexShaderInUse = 1u;
	if (ecx != 3u)
	{
		ecx = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = ecx;
		D3D__RenderState(93) = eax;
	}
	g_esp = g_esp + 0x148u;
	return eax;
}

/* Walks the scene objects cached through vcObjectCacheHandle/vcObjectCacheData and, for each object's
   sub-object entries (count at +0xC8, array at +0xCC), builds an index buffer via
   VertexBufferFillPositionNormalUv or VertexBufferFillPositionColorUv and draws each sub-mesh with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
void SceneDrawIndexedGeometry(uint32_t handle)
{
	bool L_140FEC = false;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, base_vertex_index = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, left = 0, matrix = 0, normals = 0, out = 0, positions = 0, primitive_type = 0, result = 0, right = 0, rotation = 0, slot = 0, translation = 0, uvs = 0, vertex_count = 0;
	uint32_t stack = 0, stack_88 = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, stack_98 = 0, stack_9C = 0, stack_B0 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			stack_9C = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack_9C = eax;
		}
	}
	else
		stack_9C = vcObjectCacheData;
	edi = stack_9C;
	translation = edi + 0x24u;
	rotation = edi;
	esi = 0u;
	out = frame;
	stack_98 = 0u;
	Matrix4x4FromRotationAndTranslation(out, rotation, translation);
	stack_8C = 0u;
	if ((int32_t)MEM32(edi + 0xC8u) <= 0)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	stack_94 = esi;
	do
	{
		ebx = MEM32(edi + 0xCCu);
		edx = stack_94;
		eax = MEM32(ebx + edx);
		ebx += edx;
		if (eax == vcObjectCacheHandle)
		{
			ebp = vcObjectCacheData;
			L_140FEC = true;
		}
		if (L_140FEC || (eax != 0u && (eax & ~0xFFFFFFu) == 0u))
		{
			if (!L_140FEC)
			{
				vcObjectCacheHandle = eax;
				eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
				vcObjectCacheData = eax;
				ebp = eax;
			}
			L_140FEC = false;
			if (ebp != 0u)
			{
				esi = MEM32(ebp + 0x7Cu);
				eax = MEM32(ebx + 4u);
				stack_B0 = frame;
				if ((MEM8(ebp) & 1u) == 0u)
				{
					left = (eax << 6) + MEM32(edi + 0xD0u);
					result = frame + 0x40u;
					right = stack_B0;
					MatrixMultiply4x4(result, left, right);
					matrix = frame + 0x40u;
					TransformSetOrDefault(matrix);
				}
				else
				{
					matrix = stack_B0;
					TransformSetOrDefault(matrix);
					stack_88 = ebp + 0x98u;
					stack_90 = ebx + 0x130u;
				}
				stack = 0u;
				if ((int32_t)MEM32(ebx + 8u) > 0)
				{
					do
					{
						if ((MEM8(ebp) & 1u) == 0u)
						{
							slot = MEM32(ebp + 0x60u);
							VertexBufferSetStream(slot);
							eax = MEM32(ebp + 0x64u) + MEM32(esi);
						}
						else
						{
							edx = MEM32(esi);
							edi = MEM32(stack_88 + 0x18u);
							eax = (edx * 3u) << 2;
							ecx = MEM32(stack_90) + eax;
							if (edi != 0u)
								stack_98 = edi + edx * 8u;
							edi = MEM32(stack_88 + 0x1Cu);
							if (edi == 0u)
							{
								uvs = stack_98;
								normals = MEM32(stack_90 + 4u) + eax;
								positions = ecx;
								count = MEM32(esi + 0xCu);
								eax = VertexBufferFillPositionNormalUv(count, positions, normals, uvs);
							}
							else
							{
								arg3 = edi + edx * 4u;
								arg2 = stack_98;
								arg1 = ecx;
								arg0 = MEM32(esi + 0xCu);
								eax = VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3);
							}
						}
						base_vertex_index = eax;
						index_data_2 = 0u;
						x86_call(D3DDevice_SetIndices, 0x001410E4u, 2, index_data_2, base_vertex_index);
						ignored = g_eax;
						ignored_2 = g_ecx;
						ignored_3 = g_edx;
						index_data = MEM32(esi + 0x14u);
						vertex_count = MEM32(esi + 0x10u);
						primitive_type = 5u;
						ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x001410F3u, 3, primitive_type, vertex_count, index_data);
						esi += 0x18u;
						eax = stack + 1u;
						stack = eax;
					} while ((int32_t)eax < (int32_t)MEM32(ebx + 8u));
					edi = stack_9C;
				}
			}
		}
		eax = stack_8C + 1u;
		stack_8C = eax;
		stack_94 = stack_94 + 0x138u;
	} while ((int32_t)eax < (int32_t)MEM32(edi + 0xC8u));
	g_esp = g_esp + 0x80u;
}

/* Draws a beam particle system's live beams as quads turned to the camera (stretched from tail to head
   where the system says so), each faded by its age and with its frame of the texture sheet. */
uint32_t vcBeamParticleSystemDraw(uint32_t camera, uint32_t item)
{
	bool L_14463D = false;
	uint8_t ecx_2 = 0, edx_2 = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, camera_2 = 0, count = 0, cull_mode = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, slot = 0, start_out = 0, vector = 0, vertex_count = 0;
	uint32_t saved_camera = 0;
	uint8_t t9 = 0;
	uint32_t t1 = 0, t7 = 0, t8 = 0;
	double f0 = 0, f1 = 0, f2 = 0, ignored64 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0;

	g_esp = g_esp - 0x228u;
	frame = g_esp;
	saved_camera = camera;
	eax = MEM32(item + 0x40u);
	ebx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x50u) = ebx;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(frame + 0x50u) = eax;
		}
		esi = MEM32(frame + 0x50u);
	}
	else
	{
		esi = vcObjectCacheData;
		MEM32(frame + 0x50u) = esi;
	}
	t1 = MEM32(MEM32(esi + 0x178u) + 0x48u);
	MEM32(frame + 0x88u) = ebx;
	MEM32(frame + 0x90u) = ebx;
	if (t1 == ebx)
	{
		g_esp = g_esp + 0x228u;
		return eax;
	}
	eax = MEM32(esi + 0x118u);
	MEM32(frame + 0xC8u) = eax;
	if (eax == ebx)
		MEM32(frame + 0xB0u) = 0u;
	else
	{
		MEM32(frame + 0x38u) = eax;
		f0 = (double)(int32_t)MEM32(frame + 0x38u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(frame + 0xB0u) = (float)x87_round(255.0 / f0);
	}
	eax = MEM32(esi + 0x11Cu);
	MEM32(frame + 0xC0u) = eax;
	if (eax == ebx)
		MEM32(frame + 0xB4u) = 0u;
	else
	{
		MEM32(frame + 0x38u) = eax;
		f0 = (double)(int32_t)MEM32(frame + 0x38u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(frame + 0xB4u) = (float)x87_round(255.0 / f0);
	}
	edx = MEM32(esi + 0x158u);
	ecx = MEM32(esi + 0x15Cu);
	eax = edx * ecx;
	MEM32(frame + 0xBCu) = eax;
	if ((int32_t)eax <= 1)
	{
		MEM32(frame + 0x94u) = 0x3F800000u;
		MEM32(frame + 0x9Cu) = 0x3F800000u;
	}
	else
	{
		MEM32(frame + 0x38u) = edx;
		f0 = (double)(int32_t)MEM32(frame + 0x38u);
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(frame + 0x38u) = ecx;
		MEMF(frame + 0x94u) = (float)x87_round(1.0 / f0);
		f0 = (double)(int32_t)MEM32(frame + 0x38u);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(frame + 0x9Cu) = (float)x87_round(1.0 / f0);
	}
	start_out = frame;
	vertex_count = (MEM32(esi + 0x174u) * 3u) << 2;
	slot = 2u;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	edi = MEM32(MEM32(esi + 0x178u) + 0x48u);
	MEM32(frame + 0x54u) = eax;
	MEM32(frame + 0x98u) = edi;
	if (edi != ebx)
	{
		MEM32(frame + 0xCCu) = frame + 8u;
		edx = saved_camera;
		MEM32(frame + 0xE0u) = frame + 0x3Cu;
		MEM32(frame + 0xD0u) = frame + 0x3Cu;
		MEM32(frame + 0xB8u) = edx + 0xCu;
		for (;;)
		{
			f0 = FLOAT_AT(edi + 0x28u);
			f1 = (double)(int32_t)MEM32(edi + 0x30u);
			MEM32(frame + 4u) = edi + 4u;
			f1 = x87_round(1.0 - x87_round(f1 / (double)(int32_t)MEM32(edi + 0x2Cu)));
			f2 = x87_round(x87_round(x87_round(f1 * FLOAT_AT(esi + 0x164u)) * f0) + x87_round(x87_round(1.0 - f1) * f0));
			MEMF(frame + 0x78u) = (float)f2;
			MEMF(frame + 0x5Cu) = (float)f2;
			ebx = MEM32(frame + 4u);
			ecx = saved_camera;
			eax = MEM32(frame + 0xE0u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(ecx)[1]);
			t2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(ecx)[2]);
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(ecx)[0]);
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			MEM32(frame + 4u) = MEM32(frame + 0xB8u);
			eax = MEM32(frame + 0xCCu);
			ebx = MEM32(frame + 4u);
			ecx = MEM32(frame + 0xD0u);
			t3 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
			t4 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
			t5 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
			t6 = x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			do
			{
				do
				{
					if (L_14463D || L_14463D || (MEM8(esi + 0xECu) & 2u) == 0u)
					{
						if (L_14463D || L_14463D || !(FLOAT_AT(frame + 0x10u) < (double)Camera_near_plane(edx)))
						{
							L_14463D = false;
							ebx = MEM32(frame + 0xBCu);
							if ((int32_t)ebx <= 1)
							{
								MEM32(frame + 0x4Cu) = 0u;
								MEM32(frame + 0x48u) = 0u;
							}
							else
							{
								eax = x87_ftol(x87_round(x87_round(1.0 - x87_round((double)(int32_t)MEM32(edi + 0x30u) / (double)(int32_t)MEM32(edi + 0x2Cu))) * (double)(int32_t)MEM32(frame + 0xBCu)));
								if (eax == ebx)
									eax = ebx - 1u;
								esi = MEM32(esi + 0x158u);
								t7 = x86_urem64(0u, eax, esi);
								eax = x86_udiv64(0u, eax, esi);
								edx = t7;
								MEM32(frame + 0x38u) = edx;
								f0 = (double)(int32_t)MEM32(frame + 0x38u);
								if ((int32_t)edx < 0)
									f0 = x87_round(f0 + 4.2949673e+09f);
								f0 = x87_round(f0 * FLOAT_AT(frame + 0x94u));
								MEM32(frame + 0x38u) = eax;
								MEMF(frame + 0x4Cu) = (float)f0;
								f0 = (double)(int32_t)MEM32(frame + 0x38u);
								if ((int32_t)eax < 0)
									f0 = x87_round(f0 + 4.2949673e+09f);
								MEMF(frame + 0x48u) = (float)x87_round(f0 * FLOAT_AT(frame + 0x9Cu));
							}
							eax = MEM32(edi + 0x30u);
							ecx = MEM32(frame + 0xC8u);
							if (ecx <= eax)
							{
								ecx = MEM32(edi + 0x2Cu) - eax;
								t8 = MEM32(frame + 0xC0u);
								MEM32(frame + 4u) = ecx;
								if (t8 <= ecx)
									eax = MEM32(edi + 0x34u) | 0xFF000000u;
								else
									eax = (x87_ftol(x87_round((double)(int32_t)MEM32(frame + 4u) * FLOAT_AT(frame + 0xB4u))) << 24) | MEM32(edi + 0x34u);
								MEM32(frame + 0x58u) = eax;
								esi = eax;
							}
							else
							{
								ecx -= eax;
								MEM32(frame + 0x38u) = ecx;
								f0 = (double)(int32_t)MEM32(frame + 0x38u);
								if ((int32_t)ecx < 0)
									f0 = x87_round(f0 + 4.2949673e+09f);
								esi = (x87_ftol(x87_round(255.0 - x87_round(f0 * FLOAT_AT(frame + 0xB0u)))) << 24) | MEM32(edi + 0x34u);
								MEM32(frame + 0x58u) = esi;
							}
							t9 = MEM8(MEM32(frame + 0x50u) + 0xECu) & 2u;
							MEM32(frame + 0x8Cu) = frame + 0xE4u;
							if (t9 == 0u)
							{
								eax = MEM32(frame + 0x10u);
								f0 = x87_round(FLOAT_AT(frame + 0x78u) * FLOAT_AT(edi + 0x38u));
								edx = MEM32(frame + 0x48u);
								f1 = x87_round(FLOAT_AT(frame + 0x78u) * FLOAT_AT(edi + 0x3Cu));
								MEM32(frame + 0xF4u) = MEM32(frame + 0x4Cu);
								MEM32(frame + 0xF8u) = edx;
								MEMF(frame + 4u) = (float)f1;
								f1 = FLOAT_AT(frame + 8u);
								MEM32(frame + 0xECu) = eax;
								MEM32(frame + 0x104u) = eax;
								MEM32(frame + 0x110u) = edx;
								ecx = MEM32(frame + 0x4Cu);
								MEMF(frame + 0xE4u) = (float)x87_round(f1 + f0);
								MEM32(frame + 0x11Cu) = eax;
								f1 = FLOAT_AT(frame + 4u);
								MEM32(frame + 0x134u) = eax;
								f1 = x87_round(f1 + FLOAT_AT(frame + 0xCu));
								MEM32(frame + 0xF0u) = esi;
								MEMF(frame + 0xE8u) = (float)f1;
								MEM32(frame + 0x108u) = esi;
								f1 = FLOAT_AT(frame + 4u);
								MEM32(frame + 0x120u) = esi;
								f1 = x87_round(f1 + FLOAT_AT(frame + 8u));
								MEM32(frame + 0x138u) = esi;
								MEM32(frame + 0x13Cu) = ecx;
								MEM32(frame + 0x14u) = 0x60u;
								MEMF(frame + 0xFCu) = (float)f1;
								MEM32(frame + 0x38u) = frame + 0xE4u;
								MEMF(frame + 0x100u) = (float)x87_round(FLOAT_AT(frame + 0xCu) - f0);
								f1 = x87_round(FLOAT_AT(frame + 0x4Cu) + FLOAT_AT(frame + 0x94u));
								MEMF(frame + 0x10Cu) = (float)f1;
								MEMF(frame + 0x114u) = (float)x87_round(FLOAT_AT(frame + 8u) - f0);
								MEMF(frame + 0x118u) = (float)x87_round(FLOAT_AT(frame + 0xCu) - FLOAT_AT(frame + 4u));
								MEMF(frame + 0x124u) = (float)f1;
								f1 = x87_round(FLOAT_AT(frame + 0x48u) + FLOAT_AT(frame + 0x9Cu));
								MEMF(frame + 0x128u) = (float)f1;
								MEMF(frame + 0x12Cu) = (float)x87_round(FLOAT_AT(frame + 8u) - FLOAT_AT(frame + 4u));
								t10 = f1;
								MEMF(frame + 0x130u) = (float)x87_round(f0 + FLOAT_AT(frame + 0xCu));
								MEMF(frame + 0x140u) = (float)t10;
								x86_rep_movs32(MEM32(frame + 0x54u), MEM32(frame + 0x38u), MEM32(frame + 0x14u) >> 2);
								ecx = MEM32(frame + 0x88u) + 2u;
								eax = MEM32(frame + 0x90u) + 4u;
								edx = MEM32(frame + 0x54u) + 0x60u;
								MEM32(frame + 0x54u) = edx;
								MEM32(frame + 0x88u) = ecx;
								MEM32(frame + 0x90u) = eax;
							}
							else
							{
								MEM32(frame + 0xACu) = 0u;
								MEM32(frame + 0x18u) = frame + 8u;
								MEM32(frame + 0x1Cu) = frame + 0x20u;
								MEM32(frame + 4u) = frame + 0x60u;
								ebx = MEM32(frame + 0x1Cu);
								ecx = MEM32(frame + 0x18u);
								eax = MEM32(frame + 4u);
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								t11 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t11;
								vector = frame + 0x60u;
								VectorNormalize(vector, &ignored, &ignored64);
								MEM32(frame + 0x1Cu) = frame + 8u;
								MEM32(frame + 4u) = frame + 0x60u;
								ebx = MEM32(frame + 4u);
								ecx = MEM32(frame + 0x1Cu);
								t12 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
								MEMF(frame + 0xC4u) = (float)x87_round(t12 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
								MEMF(frame + 0x1Cu) = (float)-FLOAT_AT(frame + 0xC4u);
								MEM32(frame + 0x14u) = frame + 0x60u;
								MEM32(frame + 0x18u) = frame + 8u;
								MEM32(frame + 4u) = frame + 0x6Cu;
								ebx = MEM32(frame + 0x14u);
								ecx = MEM32(frame + 0x18u);
								eax = MEM32(frame + 4u);
								t13 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x1Cu));
								t14 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x1Cu)) + FLOAT_AT(ecx));
								t15 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x1Cu)) + FLOAT_AT(ecx + 4u));
								MEMF(eax + 8u) = (float)x87_round(t13 + FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)t14;
								MEMF(eax + 4u) = (float)t15;
								vector = frame + 0x6Cu;
								VectorNormalize(vector, &ignored, &ignored64);
								MEM32(frame + 0x1Cu) = frame + 0x6Cu;
								MEM32(frame + 0x14u) = frame + 0x6Cu;
								ebx = MEM32(frame + 0x1Cu);
								eax = MEM32(frame + 0x14u);
								f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x78u));
								t16 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x78u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x78u));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t16;
								MEM32(frame + 0x1Cu) = frame + 0x6Cu;
								MEM32(frame + 4u) = frame + 0x60u;
								MEM32(frame + 0x14u) = frame + 0x7Cu;
								ebx = MEM32(frame + 4u);
								ecx = MEM32(frame + 0x1Cu);
								eax = MEM32(frame + 0x14u);
								f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
								f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
								MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax) = (float)f0;
								edx_2 = 0x80u;
								if ((0x80u & MEM8(MEM32(frame + 0x50u) + 0xECu)) != 0u)
									MEMF(frame + 0xACu) = (float)x87_round(FLOAT_AT(frame + 0x94u) * 0.5);
								MEM32(frame + 0x14u) = frame + 0x7Cu;
								MEM32(frame + 0x1Cu) = frame + 8u;
								ebx = MEM32(frame + 0x1Cu);
								ecx = MEM32(frame + 0x14u);
								eax = MEM32(frame + 0x8Cu);
								f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
								t17 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t17;
								f0 = x87_round(FLOAT_AT(frame + 0xACu) + FLOAT_AT(frame + 0x4Cu));
								MEM32(frame + 0xF8u) = MEM32(frame + 0x48u);
								MEM32(frame + 0x8Cu) = frame + 0xFCu;
								MEMF(frame + 0x38u) = (float)f0;
								MEMF(frame + 0xF4u) = (float)f0;
								MEM32(frame + 0xF0u) = esi;
								MEM32(frame + 0x14u) = frame + 0x7Cu;
								MEM32(frame + 0x1Cu) = frame + 0x20u;
								ebx = MEM32(frame + 0x1Cu);
								ecx = MEM32(frame + 0x14u);
								eax = MEM32(frame + 0x8Cu);
								f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
								t18 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t18;
								f0 = x87_round(FLOAT_AT(frame + 0x4Cu) + FLOAT_AT(frame + 0x94u));
								MEM32(frame + 0x110u) = MEM32(frame + 0x48u);
								MEMF(frame + 0x18u) = (float)f0;
								MEM32(frame + 0x8Cu) = frame + 0x114u;
								f0 = x87_round(f0 - FLOAT_AT(frame + 0xACu));
								MEM32(frame + 0x108u) = esi;
								MEMF(frame + 4u) = (float)f0;
								MEM32(frame + 0x14u) = frame + 0x7Cu;
								MEMF(frame + 0x10Cu) = (float)f0;
								MEM32(frame + 0x1Cu) = frame + 0x20u;
								ebx = MEM32(frame + 0x1Cu);
								ecx = MEM32(frame + 0x14u);
								eax = MEM32(frame + 0x8Cu);
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								t19 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t19;
								f0 = x87_round(FLOAT_AT(frame + 0x48u) + FLOAT_AT(frame + 0x9Cu));
								MEM32(frame + 0x124u) = MEM32(frame + 4u);
								MEM32(frame + 0x8Cu) = frame + 0x12Cu;
								MEMF(frame + 4u) = (float)f0;
								MEMF(frame + 0x128u) = (float)f0;
								MEM32(frame + 0x120u) = esi;
								MEM32(frame + 0x14u) = frame + 0x7Cu;
								MEM32(frame + 0x1Cu) = frame + 8u;
								ebx = MEM32(frame + 0x1Cu);
								ecx = MEM32(frame + 0x14u);
								eax = MEM32(frame + 0x8Cu);
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								t20 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t20;
								ecx = MEM32(frame + 4u);
								MEM32(frame + 0x13Cu) = MEM32(frame + 0x38u);
								MEM32(frame + 0x140u) = ecx;
								MEM32(frame + 0x138u) = esi;
								MEM32(frame + 0x14u) = 0x60u;
								MEM32(frame + 0x38u) = frame + 0xE4u;
								x86_rep_movs32(MEM32(frame + 0x54u), MEM32(frame + 0x38u), MEM32(frame + 0x14u) >> 2);
								edi = MEM32(frame + 0x88u);
								esi = MEM32(frame + 0x90u);
								ecx_2 = MEM8(MEM32(frame + 0x50u) + 0xECu);
								MEM32(frame + 0x54u) = MEM32(frame + 0x54u) + 0x60u;
								ebx = 4u;
								MEM32(frame + 0x88u) = edi + 2u;
								MEM32(frame + 0x90u) = esi + 4u;
								if ((edx_2 & ecx_2) != 0u)
								{
									f0 = x87_round(FLOAT_AT(frame + 0x2Cu) + FLOAT_AT(frame + 0x5Cu));
									edx = MEM32(frame + 0x4Cu);
									eax = MEM32(frame + 0x58u);
									MEM32(frame + 0x14Cu) = MEM32(frame + 0x34u);
									MEMF(frame + 0x144u) = (float)f0;
									ecx = MEM32(frame + 0x48u);
									f1 = FLOAT_AT(frame + 0x30u);
									MEM32(frame + 0x154u) = edx;
									f1 = x87_round(f1 + FLOAT_AT(frame + 0x5Cu));
									edx = MEM32(frame + 0x34u);
									MEM32(frame + 0x158u) = ecx;
									ecx = MEM32(frame + 0x18u);
									MEMF(frame + 0x148u) = (float)f1;
									MEM32(frame + 0x164u) = edx;
									t21 = f1;
									edx = MEM32(frame + 0x48u);
									MEMF(frame + 0x15Cu) = (float)f0;
									MEM32(frame + 0x16Cu) = ecx;
									ecx = MEM32(frame + 0x34u);
									f1 = x87_round(FLOAT_AT(frame + 0x30u) - FLOAT_AT(frame + 0x5Cu));
									MEM32(frame + 0x170u) = edx;
									edx = MEM32(frame + 0x18u);
									MEM32(frame + 0x17Cu) = ecx;
									MEMF(frame + 0x160u) = (float)f1;
									ecx = MEM32(frame + 4u);
									f2 = FLOAT_AT(frame + 0x2Cu);
									MEM32(frame + 0x184u) = edx;
									f2 = x87_round(f2 - FLOAT_AT(frame + 0x5Cu));
									edx = MEM32(frame + 0x34u);
									MEM32(frame + 0x188u) = ecx;
									ecx = MEM32(frame + 0x4Cu);
									MEMF(frame + 0x174u) = (float)f2;
									MEM32(frame + 0x194u) = edx;
									edx = MEM32(frame + 4u);
									t22 = f2;
									MEMF(frame + 0x178u) = (float)f1;
									MEM32(frame + 0x19Cu) = ecx;
									ecx = MEM32(frame + 0xA8u);
									MEMF(frame + 0x18Cu) = (float)t22;
									MEM32(frame + 0x1A0u) = edx;
									edx = MEM32(frame + 0x4Cu);
									MEMF(frame + 0x190u) = (float)t21;
									MEM32(frame + 0x1ACu) = ecx;
									ecx = MEM32(frame + 0x48u);
									f0 = x87_round(FLOAT_AT(frame + 0xA0u) + FLOAT_AT(frame + 0x78u));
									MEM32(frame + 0x1B4u) = edx;
									edx = MEM32(frame + 0xA8u);
									MEM32(frame + 0x1B8u) = ecx;
									ecx = MEM32(frame + 0x18u);
									MEMF(frame + 0x1A4u) = (float)f0;
									f1 = FLOAT_AT(frame + 0xA4u);
									MEM32(frame + 0x1C4u) = edx;
									f1 = x87_round(f1 + FLOAT_AT(frame + 0x78u));
									edx = MEM32(frame + 0x48u);
									MEM32(frame + 0x1CCu) = ecx;
									ecx = MEM32(frame + 0xA8u);
									MEMF(frame + 0x1A8u) = (float)f1;
									MEM32(frame + 0x1D0u) = edx;
									edx = MEM32(frame + 0x18u);
									t23 = f1;
									MEMF(frame + 0x1BCu) = (float)f0;
									MEM32(frame + 0x150u) = eax;
									f1 = FLOAT_AT(frame + 0xA4u);
									MEM32(frame + 0x168u) = eax;
									f1 = x87_round(f1 - FLOAT_AT(frame + 0x78u));
									MEM32(frame + 0x180u) = eax;
									MEM32(frame + 0x198u) = eax;
									MEM32(frame + 0x1B0u) = eax;
									MEMF(frame + 0x1C0u) = (float)f1;
									MEM32(frame + 0x1C8u) = eax;
									f2 = FLOAT_AT(frame + 0xA0u);
									MEM32(frame + 0x1DCu) = ecx;
									f2 = x87_round(f2 - FLOAT_AT(frame + 0x78u));
									MEM32(frame + 0x1E0u) = eax;
									MEMF(frame + 0x1D4u) = (float)f2;
									t24 = f2;
									MEMF(frame + 0x1D8u) = (float)f1;
									ecx = MEM32(frame + 4u);
									MEMF(frame + 0x1ECu) = (float)t24;
									MEM32(frame + 0x1E4u) = edx;
									edx = MEM32(frame + 0xA8u);
									MEMF(frame + 0x1F0u) = (float)t23;
									MEM32(frame + 0x1F8u) = eax;
									eax = MEM32(frame + 0x4Cu);
									MEM32(frame + 0x1F4u) = edx;
									MEM32(frame + 0x1FCu) = eax;
									MEM32(frame + 0x1E8u) = ecx;
									MEM32(frame + 0x200u) = ecx;
									MEM32(frame + 0x14u) = 0xC0u;
									MEM32(frame + 0x38u) = frame + 0x144u;
									x86_rep_movs32(MEM32(frame + 0x54u), MEM32(frame + 0x38u), MEM32(frame + 0x14u) >> 2);
									ecx = MEM32(frame + 0x88u) + ebx;
									eax = MEM32(frame + 0x90u) + 8u;
									edx = MEM32(frame + 0x54u) + 0xC0u;
									MEM32(frame + 0x54u) = edx;
									MEM32(frame + 0x88u) = ecx;
									MEM32(frame + 0x90u) = eax;
								}
							}
							edi = MEM32(frame + 0x98u);
							esi = MEM32(frame + 0x50u);
							edx = saved_camera;
						}
					}
					else
					{
						MEM32(frame + 0x18u) = edi + 0x10u;
						MEM32(frame + 4u) = frame + 0x3Cu;
						ebx = MEM32(frame + 0x18u);
						ecx = saved_camera;
						eax = MEM32(frame + 4u);
						f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(ecx)[1]);
						t25 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(ecx)[2]);
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(ecx)[0]);
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t25;
						eax = MEM32(frame + 0xB8u);
						MEM32(frame + 4u) = frame + 0x3Cu;
						MEM32(frame + 0x18u) = eax;
						MEM32(frame + 0x58u) = frame + 0x20u;
						eax = MEM32(frame + 0x58u);
						ebx = MEM32(frame + 0x18u);
						ecx = MEM32(frame + 4u);
						t26 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
						t27 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
						f1 = x87_round(t27 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
						t28 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
						t29 = x87_round(t28 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
						MEMF(eax) = (float)x87_round(t26 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t29;
						if (!(FLOAT_AT(frame + 0x10u) < (double)Camera_near_plane(edx)) || !(FLOAT_AT(frame + 0x28u) < (double)Camera_near_plane(edx)))
						{
							if (FLOAT_AT(frame + 0x10u) < (double)Camera_near_plane(edx) || FLOAT_AT(frame + 0x28u) < (double)Camera_near_plane(edx))
							{
								f0 = x87_round((double)Camera_near_plane(edx) - FLOAT_AT(frame + 0x10u));
								MEM32(frame + 0x18u) = frame + 8u;
								f1 = x87_round(FLOAT_AT(frame + 0x28u) - FLOAT_AT(frame + 0x10u));
								MEM32(frame + 0x5Cu) = frame + 0x20u;
								MEM32(frame + 4u) = frame + 0xD4u;
								MEMF(frame + 0x58u) = (float)x87_round(f0 / f1);
								ebx = MEM32(frame + 0x5Cu);
								ecx = MEM32(frame + 0x18u);
								eax = MEM32(frame + 4u);
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								t30 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t30;
								MEM32(frame + 0x5Cu) = frame + 0xD4u;
								MEM32(frame + 0x18u) = frame + 8u;
								MEM32(frame + 4u) = frame + 0x2Cu;
								ebx = MEM32(frame + 0x5Cu);
								ecx = MEM32(frame + 0x18u);
								eax = MEM32(frame + 4u);
								t31 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x58u));
								t32 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x58u)) + FLOAT_AT(ecx));
								t33 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x58u)) + FLOAT_AT(ecx + 4u));
								MEMF(eax + 8u) = (float)x87_round(t31 + FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)t32;
								MEMF(eax + 4u) = (float)t33;
								MEMF(frame + 0x34u) = (float)x87_round((double)Camera_near_plane(edx) + 0.01f);
								MEMF(frame + 0x5Cu) = (float)x87_round(FLOAT_AT(frame + 0x78u) * 1.75);
							}
							else if (!(FLOAT_AT(frame + 0x10u) < FLOAT_AT(frame + 0x28u)))
							{
								eax = MEM32(frame + 0x24u);
								ecx = MEM32(frame + 0x28u);
								MEM32(frame + 0x2Cu) = MEM32(frame + 0x20u);
								MEM32(frame + 0x30u) = eax;
								MEM32(frame + 0x34u) = ecx;
							}
							else
							{
								eax = MEM32(frame + 0xCu);
								ecx = MEM32(frame + 0x10u);
								MEM32(frame + 0x2Cu) = MEM32(frame + 8u);
								MEM32(frame + 0x30u) = eax;
								MEM32(frame + 0x34u) = ecx;
							}
							if (!(FLOAT_AT(frame + 0x10u) > FLOAT_AT(frame + 0x28u)))
							{
								eax = MEM32(frame + 0x24u);
								ecx = MEM32(frame + 0x28u);
								MEM32(frame + 0xA0u) = MEM32(frame + 0x20u);
								MEM32(frame + 0xA4u) = eax;
								MEM32(frame + 0xA8u) = ecx;
								L_14463D = true;
							}
							if (!L_14463D)
							{
								eax = MEM32(frame + 0xCu);
								ecx = MEM32(frame + 0x10u);
								MEM32(frame + 0xA0u) = MEM32(frame + 8u);
								MEM32(frame + 0xA4u) = eax;
								MEM32(frame + 0xA8u) = ecx;
								L_14463D = true;
							}
						}
					}
				} while (L_14463D);
			} while (L_14463D);
			edi = MEM32(edi + 0x48u);
			MEM32(frame + 0x98u) = edi;
			if (edi == 0u)
				break;
			edi = MEM32(frame + 0x98u);
		}
		ebx = 0u;
	}
	DoNothing();
	eax = MEM32(frame + 0x88u);
	if ((int32_t)eax <= (int32_t)ebx)
	{
		g_esp = g_esp + 0x228u;
		return eax;
	}
	edi = saved_camera;
	camera_2 = edi;
	material = esi + 0xC8u;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2);
	count = ebx;
	more_lights = ebx;
	lights = ebx;
	LightEnableFromObjectLists(lights, more_lights, count);
	matrix = ebx;
	TransformSetOrDefault(matrix);
	matrix = ebx;
	WorldTransformSet(matrix);
	slot = 2u;
	VertexBufferSetStream(slot);
	if (vcRenderStates(147) != ebx)
	{
		cull_mode = ebx;
		vcRenderStates(147) = ebx;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00144F8Du, 1, cull_mode);
		ignored = g_eax;
		ignored_2 = g_ecx;
	}
	arg2 = MEM32(frame + 0x90u);
	arg1 = MEM32(frame);
	arg0 = 8u;
	x86_call(D3DDevice_DrawVertices, 0x00144FA1u, 3, arg0, arg1, arg2);
	ignored = g_eax;
	ignored_2 = g_ecx;
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		cull_mode = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00144FBBu, 1, cull_mode);
		ignored = g_eax;
		ignored_2 = g_ecx;
	}
	matrix = edi + 0x150u;
	eax = WorldTransformSet(matrix);
	g_esp = g_esp + 0x228u;
	return eax;
}

void D3DBeginPushBlock_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = D3DBeginPushBlock(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void D3DEndPushBlock_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = D3DEndPushBlock(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectListsReset_entry(void)
{
	ObjectListsReset(ARG32(0));
	g_esp += 4u;
}

void ArrayAppendSlot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArrayAppendSlot(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	ScreenUpdate(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ScreenFrameUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenFrameUpdate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DoNothingStub_entry(void)
{
	DoNothingStub();
	g_esp += 4u;
}

void LightingRenderStatesReset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	LightingRenderStatesReset(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RenderStatesGetPrevious_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RenderStatesGetPrevious();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LineVerticesDrawTransformed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	LineVerticesDrawTransformed(ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void LineListDrawTransformed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LineListDrawTransformed(ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void IndexedLineListDrawTransformed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	IndexedLineListDrawTransformed(ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RenderDeviceStateClearAndReleaseVertexBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RenderDeviceStateClearAndReleaseVertexBuffers(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRenderInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRenderInit();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderStatesApplyCached_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RenderStatesApplyCached();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderStatesSetDefault_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	RenderStatesSetDefault(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RenderStatesSetAndGetPrevious_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	RenderStatesSetAndGetPrevious(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void RenderDeviceSetTransformFromRotationAndTranslation_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RenderDeviceSetTransformFromRotationAndTranslation(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TransformSetOrDefault_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TransformSetOrDefault(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WorldTransformSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WorldTransformSet(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ViewTransformSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ViewTransformSet(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TransformSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TransformSet(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FogParametersSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FogParametersSet(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderDeviceClearVertexShaderConstant_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RenderDeviceClearVertexShaderConstant();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ColorSetRenderState_entry(void)
{
	g_eax = ColorSetRenderState(ARG32(0));
	g_esp += 4u;
}

void RenderDeviceStateClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = RenderDeviceStateClear(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderStatesSetForDrawing_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RenderStatesSetForDrawing();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DrawLineVertices_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	DrawLineVertices(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void DrawLineList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DrawLineList(g_ecx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DrawIndexedLineList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	DrawIndexedLineList(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RenderMaterialSetTextureFactor_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	RenderMaterialSetTextureFactor(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RenderTextureStageStatesSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	RenderTextureStageStatesSet(ARG32(0), ARG32(1), ARG32(2), &ecx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void RenderMaterialBind_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	RenderMaterialBind(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RenderStateSetPair_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	RenderStateSetPair(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void LevelAmbientColorSet_entry(void)
{
	LevelAmbientColorSet(ARG32(0));
	g_esp += 4u;
}

void LevelAmbientColorGet_entry(void)
{
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	LevelAmbientColorGet(ARG32(0), &ecx_out, &edx_out);
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void ColorSetObjectColor_entry(void)
{
	ColorSetObjectColor(ARG32(0));
	g_esp += 4u;
}

void ColorGetObjectColor_entry(void)
{
	ColorGetObjectColor(ARG32(0));
	g_esp += 4u;
}

void ColorSetVertexColor_entry(void)
{
	ColorSetVertexColor(ARG32(0));
	g_esp += 4u;
}

void ColorGetPackedVertexColor_entry(void)
{
	g_eax = ColorGetPackedVertexColor();
	g_esp += 4u;
}

void ColorAveragePacked_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	ColorAveragePacked(ARG32(0), ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void VertexBufferCreateGlobal_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferCreateGlobal(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferReleaseGlobal_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferReleaseGlobal(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRenderRestoreStateStacks_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edi_out = g_edi;
	vcRenderRestoreStateStacks(&eax_out, &ecx_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void VertexShaderResetLoadedList_entry(void)
{
	g_ecx = VertexShaderResetLoadedList();
	g_esp += 4u;
}

void VertexShaderGetHandle_entry(void)
{
	g_eax = VertexShaderGetHandle(ARG32(0));
	g_esp += 4u;
}

void IconTexoverObjectsRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = IconTexoverObjectsRelease(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexShaderDeleteAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	VertexShaderDeleteAll(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void VertexShaderLoadSlot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = VertexShaderLoadSlot(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexShaderSelectSlot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = VertexShaderSelectSlot(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexShaderSetCurrent_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	VertexShaderSetCurrent(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void D3DDeviceCreateShaders_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = D3DDeviceCreateShaders(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderStateCacheReset_entry(void)
{
	RenderStateCacheReset();
	g_esp += 4u;
}

void VertexArrayCopyToPositionColorUv_entry(void)
{
	VertexArrayCopyToPositionColorUv(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void VertexBufferCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	VertexBufferCreate(ARG32(0), ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void D3DResourceReleaseIfSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	D3DResourceReleaseIfSet(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void VertexStreamSourceSetCached_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	VertexStreamSourceSetCached(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferSetStream_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	VertexBufferSetStream(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferLockSpace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferLockSpace(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferLockVertex_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferLockVertex(ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcRenderBuffersInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcRenderBuffersInit(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferReleaseAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferReleaseAll(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferFillPositionColorUv_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferFillPositionColorUv(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void VertexBufferFillPositionNormalUv_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VertexBufferFillPositionNormalUv(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderToTexture_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RenderToTexture(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RenderCachedObjectGeometry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RenderCachedObjectGeometry(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneDrawIndexedGeometry_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneDrawIndexedGeometry(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystemDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
