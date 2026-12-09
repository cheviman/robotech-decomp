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
	uint32_t saved_primitive_type = 0;

	saved_primitive_type = primitive_type;
	esi = (int32_t)(vertex_count * vertex_size) >> 2;
	dword_count = esi + 5u;
	eax = x86_call(D3DDevice_BeginPush_4, 0x0010CF46u, 1, dword_count);
	MEM32(eax + 8u) = (esi << 18) + 0x40001818u;
	MEM32(eax) = 0x417FCu;
	MEM32(eax + 4u) = saved_primitive_type;
	eax += 0xCu;
	return eax;
}

/* One sentence: ends the push buffer started by D3DBeginPushBlock by writing the 0x417FC command and a
   zero, then calls D3DDevice_EndPush. */
uint32_t D3DEndPushBlock(uint32_t push_pointer)
{
	uint32_t eax = 0, ignored = 0, push_pointer_2 = 0;

	push_pointer_2 = push_pointer;
	MEM32(push_pointer_2) = 0x417FCu;
	MEM32(push_pointer_2 + 4u) = 0u;
	push_pointer = push_pointer_2 + 8u;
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
	uint32_t camera_2 = 0, edx = 0;

	camera_2 = camera;
	edx = camera_2 + 0x2D0u;
	MEM32(edx) = 0u;
	MEM32(edx + 4u) = 0u;
	Camera_time(camera_2) = vcGameTime;
}

/* grows the per-index array at arg0+arg1*4 (count at 0x2D0, capacity at 0x2D8, data at 0x2E0, pointer
   array at 0x2E8) with crt_calloc/crt_free and returns the new 0x5C-byte, zeroed element. */
uint32_t ArrayAppendSlot(uint32_t edx, uint32_t arg0, uint32_t list_index)
{
	uint8_t eax_2 = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0, stack_1FFFFC = 0, stack = 0;

	stack = arg0;
	stack_1FFFFC = list_index;
	ebx = stack;
	ebp = stack_1FFFFC;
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
	stack_1FFFFC = edi;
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
	MEM32(ebx + ebp * 4u + 0x2E0u) = stack_1FFFFC;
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
	uint32_t camera_2 = 0, ignored = 0, matrix = 0, rect = 0;

	camera_2 = camera;
	rect = camera_2 + 0x2C0u;
	Camera_time(camera_2) = vcGameTime;
	x86_call(vcScreenSetViewport_entry, 0x0011303Cu, 1, rect);
	ignored = g_edx;
	matrix = camera_2 + 0x1D0u;
	ViewTransformSet(matrix);
	DoNothing();
	matrix = camera_2 + 0x150u;
	WorldTransformSet(matrix);
	*p_eax = Camera_near_plane_BITS(camera_2);
	*p_ecx = Camera_half_height_BITS(camera_2);
	DoNothing();
}

/* stores vcGameTime into arg0+0x2B8, calls ScreenUpdate, and returns RenderStatesApplyCached. */
uint32_t ScreenFrameUpdate(uint32_t camera)
{
	uint32_t camera_2 = 0, ignored = 0, ignored_2 = 0;

	camera_2 = camera;
	camera = camera_2;
	Camera_time(camera_2) = vcGameTime;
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
void LightingRenderStatesReset(uint32_t arg0, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t camera = 0, count = 0, ignored = 0, ignored_2 = 0, lights = 0, material = 0, more_lights = 0;

	camera = arg0;
	material = 0u;
	RenderMaterialBind(material, camera, &ignored, &ignored_2, p_ebx, p_ebp, p_esi, p_edi);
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
void LineVerticesDrawTransformed(uint32_t line_start, uint32_t line_end, uint32_t line_color, uint32_t rotation, uint32_t translation, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t color = 0, end = 0, matrix = 0, rotation_2 = 0, rotation_3 = 0, start = 0, translation_2 = 0, translation_3 = 0;
	uint32_t saved_line_color = 0, saved_line_end = 0, saved_line_start = 0;

	saved_line_start = line_start;
	saved_line_end = line_end;
	saved_line_color = line_color;
	rotation_2 = rotation;
	if (rotation_2 != 0u)
	{
		translation_2 = translation;
		if (translation_2 == 0u)
		{
			matrix = 0u;
			TransformSetOrDefault(matrix);
		}
		else
		{
			translation_3 = translation_2;
			rotation_3 = rotation_2;
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_3, translation_3);
		}
		*p_ecx = saved_line_end;
		color = saved_line_color;
		end = *p_ecx;
		start = saved_line_start;
		DrawLineVertices(start, end, color, p_eax, p_ecx, p_ebp);
		return;
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	*p_ecx = saved_line_end;
	color = saved_line_color;
	end = *p_ecx;
	start = saved_line_start;
	DrawLineVertices(start, end, color, p_eax, p_ecx, p_ebp);
}

/* Sets the transform from arg4/arg5 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws the line list with DrawLineList. */
void LineListDrawTransformed(uint32_t ebp, uint32_t line_segment, uint32_t line_color, uint32_t end_color, uint32_t rotation, uint32_t translation)
{
	uint32_t color = 0, ecx = 0, end_color_2 = 0, matrix = 0, rotation_2 = 0, rotation_3 = 0, segment = 0, translation_2 = 0, translation_3 = 0;
	uint32_t saved_end_color = 0, saved_line_color = 0, saved_line_segment = 0;

	saved_line_segment = line_segment;
	saved_line_color = line_color;
	saved_end_color = end_color;
	rotation_2 = rotation;
	if (rotation_2 != 0u)
	{
		translation_2 = translation;
		if (translation_2 == 0u)
		{
			matrix = 0u;
			TransformSetOrDefault(matrix);
		}
		else
		{
			translation_3 = translation_2;
			rotation_3 = rotation_2;
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_3, translation_3);
		}
		ecx = saved_line_color;
		end_color_2 = saved_end_color;
		color = ecx;
		segment = saved_line_segment;
		DrawLineList(ecx, ebp, segment, color, end_color_2);
		return;
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	ecx = saved_line_color;
	end_color_2 = saved_end_color;
	color = ecx;
	segment = saved_line_segment;
	DrawLineList(ecx, ebp, segment, color, end_color_2);
}

/* Sets the transform from arg3/arg4 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws the indexed line list with DrawIndexedLineList. */
void IndexedLineListDrawTransformed(uint32_t line_box, uint32_t line_color, uint32_t rotation, uint32_t translation, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t box = 0, color = 0, matrix = 0, rotation_2 = 0, rotation_3 = 0, translation_2 = 0, translation_3 = 0;
	uint32_t saved_line_color = 0, saved_line_box = 0;

	saved_line_box = line_box;
	saved_line_color = line_color;
	rotation_2 = rotation;
	if (rotation_2 != 0u)
	{
		translation_3 = translation;
		if (translation_3 != 0u)
		{
			translation_2 = translation_3;
			rotation_3 = rotation_2;
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_3, translation_2);
			color = saved_line_color;
			box = saved_line_box;
			DrawIndexedLineList(box, color, p_eax, p_ecx, p_ebp);
			return;
		}
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	color = saved_line_color;
	box = saved_line_box;
	DrawIndexedLineList(box, color, p_eax, p_ecx, p_ebp);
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
	uint32_t ignored = 0, matrix = 0, out = 0, rotation_2 = 0, transform_state = 0, translation_2 = 0;

	translation_2 = translation;
	rotation_2 = rotation;
	g_esp = g_esp - 0x40u;
	out = g_esp;
	Matrix4x4FromRotationAndTranslation(out, rotation_2, translation_2);
	matrix = g_esp;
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
	uint32_t color_2 = 0, color_3 = 0, eax = 0, ecx = 0, edx = 0, out = 0, w = 0, x = 0, y = 0, z = 0;
	uint32_t saved_fog_end = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x10u;
	stack = fog_start;
	saved_fog_end = fog_end;
	LevelFogOn = 1u;
	if (x87_float(stack) < 1.0)
		stack = 0x3F800000u;
	if (x87_float(stack) > x87_float(fog_end))
		stack = fog_end;
	color_2 = color;
	if (color_2 != vcRenderStates(138))
	{
		color_3 = color_2;
		vcRenderStates(138) = color_2;
		x86_call(D3DDevice_SetRenderState_FogColor, 0x00117684u, 1, color_3);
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
	eax = saved_fog_end;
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
	f0 = x87_round(1.0 / x87_round(x87_float(saved_fog_end) - x87_float(stack)));
	y = float_to_bits((float)x87_round(x87_float(saved_fog_end) * f0));
	x = float_to_bits((float)x87_round(f0 * -1.0));
	out = g_esp;
	Vector4Set(out, x, y, z, w);
	edx = g_esp;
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
	uint32_t ecx = 0, edx = 0, ignored = 0, out = 0, w = 0, x = 0, y = 0, z = 0;

	w = 0u;
	z = 0u;
	y = 0u;
	g_esp = g_esp - 0x10u;
	x = 0u;
	out = g_esp;
	LevelFogOn = 0u;
	Vector4Set(out, x, y, z, w);
	edx = g_esp;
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
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_200000 = 0;

	stack_200000 = color;
	stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
	eax = stack_200000;
	stack_200000 = float_to_bits((float)x87_round(FLOAT_AT(eax) * 255.0));
	stack_10 = x87_fist(x87_float(stack_200000), 0x20u);
	stack_200000 = float_to_bits((float)x87_round(FLOAT_AT(eax + 4u) * 255.0));
	stack_8 = x87_fist(x87_float(stack_200000), 0x20u);
	stack_200000 = float_to_bits((float)x87_round(FLOAT_AT(eax + 8u) * 255.0));
	stack = x87_fist(x87_float(stack_200000), 0x20u);
	eax = (((((stack_C << 8) + stack_10) << 8) + stack_8) << 8) + stack;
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
void DrawLineVertices(uint32_t start, uint32_t end, uint32_t color, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base_vertex_index = 0, camera = 0, eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, material = 0, out = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vector = 0, vertex_count = 0;
	uint32_t saved_color = 0, saved_end = 0, saved_start = 0;

	g_esp = g_esp - 4u;
	saved_start = start;
	saved_end = end;
	saved_color = color;
	MEM32(g_esp) = *p_ecx;
	ebx = 0u;
	stage = 0u;
	texture = 0u;
	TextureStageBind(0u, texture, stage);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117D57u, 2, index_data, base_vertex_index);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	start_out = g_esp;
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
	RenderMaterialBind(material, camera, &ignored_2, &ignored_3, &ebx, p_ebp, &esi, &edi);
	arg2 = 2u;
	arg1 = MEM32(g_esp);
	arg0 = 2u;
	x86_call(D3DDevice_DrawVertices, 0x00117DC2u, 3, arg0, arg1, arg2);
	eax = g_eax;
	ignored_3 = g_ecx;
	*p_ecx = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Draws a line list by setting indices with D3DDevice_SetIndices, building vertices with Vector3Copy and
   Vector3AddScaled, and calling D3DDevice_DrawVertices. */
void DrawLineList(uint32_t ecx, uint32_t ebp, uint32_t segment, uint32_t color, uint32_t end_color)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base = 0, base_vertex_index = 0, camera = 0, eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, material = 0, out = 0, scale = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vector = 0, vector_2 = 0, vertex_count = 0;
	uint32_t saved_end_color = 0, saved_color = 0, saved_segment = 0;

	g_esp = g_esp - 4u;
	saved_segment = segment;
	saved_color = color;
	saved_end_color = end_color;
	MEM32(g_esp) = ecx;
	ebx = 0u;
	stage = 0u;
	texture = 0u;
	TextureStageBind(0u, texture, stage);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117DE7u, 2, index_data, base_vertex_index);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	start_out = g_esp;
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
	RenderMaterialBind(material, camera, &ignored_2, &ignored_3, &ebx, &ebp, &esi, &edi);
	arg2 = 2u;
	arg1 = MEM32(g_esp);
	arg0 = 2u;
	x86_call(D3DDevice_DrawVertices, 0x00117E60u, 3, arg0, arg1, arg2);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	g_esp = g_esp + 4u;
}

/* Draws an indexed line list by reading indices from the static array at 0x1B9DB8, building vertices
   with Vector3Copy, and calling D3DDevice_DrawVertices. */
void DrawIndexedLineList(uint32_t box, uint32_t color, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, base_vertex_index = 0, box_2 = 0, camera = 0, eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, material = 0, out = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vector = 0, vertex_count = 0;
	uint32_t saved_color = 0;

	g_esp = g_esp - 0x64u;
	saved_color = color;
	box_2 = box;
	eax = g_esp + 4u;
	BoxGetCorners(eax, box_2);
	stage = 0u;
	texture = 0u;
	TextureStageBind(0u, texture, stage);
	base_vertex_index = 0u;
	index_data = 0u;
	x86_call(D3DDevice_SetIndices, 0x00117E98u, 2, index_data, base_vertex_index);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	start_out = g_esp;
	vertex_count = 0x18u;
	slot = 2u;
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	ebx = saved_color;
	edi = BoxEdgeCorners_VA;
	esi = eax + 0x14u;
	do
	{
		vector = g_esp + 4u + (int16_t)MEM16(edi) * 3u * 4u;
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
	RenderMaterialBind(material, camera, &ignored_2, &ignored_3, &ebx, p_ebp, &esi, &edi);
	arg2 = 0x18u;
	arg1 = MEM32(g_esp);
	arg0 = 2u;
	x86_call(D3DDevice_DrawVertices, 0x00117F1Du, 3, arg0, arg1, arg2);
	eax = g_eax;
	*p_ecx = g_ecx;
	g_esp = g_esp + 0x64u;
	*p_eax = eax;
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
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0;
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
			stack = float_to_bits((float)x87_round(f0 * 255.0));
			stack_8 = x87_fist(x87_float(stack), 0x20u);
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
				stack = float_to_bits((float)x87_round(f0 * 255.0));
				if ((ebx & MEM8(eax + 0x38u)) == 0u)
				{
					stack_8 = x87_fist(x87_float(stack), 0x20u);
					stack = float_to_bits((float)x87_round(FLOAT_AT(eax) * 255.0));
					stack_C = x87_fist(x87_float(stack), 0x20u);
					stack = float_to_bits((float)x87_round(FLOAT_AT(eax + 4u) * 255.0));
					stack_10 = x87_fist(x87_float(stack), 0x20u);
					stack = float_to_bits((float)x87_round(FLOAT_AT(eax + 8u) * 255.0));
					stack_14 = x87_fist(x87_float(stack), 0x20u);
					esi = stack_8;
					edx_2 = stack_10;
					eax_2 = stack_14;
				}
				else
				{
					stack_8 = x87_fist(x87_float(stack), 0x20u);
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
					stack = float_to_bits((float)x87_round(x87_round(f0 * FLOAT_AT(eax + 0x30u)) * 255.0));
					stack_8 = x87_fist(x87_float(stack), 0x20u);
					stack = float_to_bits((float)x87_round(FLOAT_AT(eax) * 255.0));
					stack_C = x87_fist(x87_float(stack), 0x20u);
					stack = float_to_bits((float)x87_round(FLOAT_AT(eax + 4u) * 255.0));
					stack_10 = x87_fist(x87_float(stack), 0x20u);
					stack = float_to_bits((float)x87_round(FLOAT_AT(eax + 8u) * 255.0));
					stack_14 = x87_fist(x87_float(stack), 0x20u);
					ecx = stack_C;
					eax = stack_14;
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
				stack_14 = float_to_bits((float)x87_round(f0 * 255.0));
				stack_10 = x87_fist(x87_float(stack_14), 0x20u);
				stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
				stack_8 = x87_fist(x87_float(0x437F0000u), 0x20u);
				stack = x87_fist(x87_float(0x437F0000u), 0x20u);
				esi = stack_10;
				edx_2 = stack_8;
				eax_2 = stack;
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
void RenderTextureStageStatesSet(uint32_t material_ref, uint32_t material, uint32_t camera, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t carry = 0;
	uint8_t flags = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, index = 0, matrix = 0, stage = 0, texture = 0, time_ms = 0, transform_type = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = material_ref;
	MEM32(g_esp + 8u) = material;
	MEM32(g_esp + 0xCu) = camera;
	ecx = 0u;
	g_esp = g_esp - 0xACu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	MEM32(g_esp + 0x50u) = 1u;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp + 0x48u) = 1u;
	MEM32(g_esp + 0x1Cu) = 1u;
	MEM32(g_esp + 0x28u) = 1u;
	t1 = RenderTextureStagesSelectArg;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = 2u;
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	MEM32(g_esp + 0x60u) = 2u;
	MEM32(g_esp + 0x64u) = 2u;
	MEM32(g_esp + 0x50u) = 0u;
	MEM32(g_esp + 0xCu) = 4u;
	MEM32(g_esp + 0x58u) = 2u;
	MEM32(g_esp + 0x5Cu) = 2u;
	MEM32(g_esp + 0x48u) = 0u;
	MEM32(g_esp + 0x1Cu) = 4u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	if (t1 == 0u)
	{
		esi_2 = MEM32(g_esp + 0xBCu);
		ebx_2 = MEM32(g_esp + 0xC0u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp;
		if (esi_2 != ecx)
		{
			MEM32(g_esp + 0x40u) = MEM32(esi_2);
			if (ebx_2 != ecx)
			{
				edi_2 = 0u;
				ebp_2 = ebx_2 + 0x78u;
				MEM32(g_esp + 0x3Cu) = MEM32(ebx_2 + 0x34u);
				ebx_2 += 0x50u;
				MEM32(g_esp + 0x1Cu) = ebx_2;
				MEM32(g_esp + 0x28u) = esi_2 + 0xCu;
				for (;;)
				{
					eax = MEM32(ebx_2);
					if (eax != ecx)
					{
						edx = MEM32(g_esp + 0x28u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = MEM32(esi_2 + 4u);
						ecx = MEM32(edx);
						edx = MEM32(g_esp + 0xCCu);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = MEM32(edx + 0x2B8u) - MEM32(esi_2 + 0x1Cu);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						handle = MEM32(g_esp);
						time_ms = MEM32(g_esp + 4u);
						index = MEM32(g_esp + 8u);
						flags = (uint8_t)MEM32(g_esp + 0xCu);
						eax = vcTextureGetFrameData(handle, time_ms, index, flags);
						g_esp = g_esp + 0x10u;
						MEM32(g_esp + edi_2 * 4u + 0x44u) = eax;
					}
					ebx_2 = MEM32(ebx_2 + 0x10u);
					if ((ebx_2 & 0x86000000u) != 0u)
					{
						edx = g_esp + 0x6Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx;
						matrix = MEM32(g_esp);
						Matrix4x4Identity(matrix);
						g_esp = g_esp + 4u;
						if ((int32_t)ebx_2 < 0)
						{
							eax = MEM32(g_esp + 0xC8u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax + 0xCu;
							esi_2 = g_esp + 0x70u;
							MEM32(g_esp + edi_2 * 4u + 0x38u) = 2u;
							matrix = MEM32(g_esp);
							TextureStageTransformSet(esi_2, matrix);
							esi_2 = MEM32(g_esp + 0xC4u);
							g_esp = g_esp + 4u;
						}
						if ((ebx_2 & 0x4000000u) != 0u)
						{
							f0 = FLOAT_AT(g_esp + 0x6Cu);
							MEM32(g_esp + edi_2 * 4u + 0x34u) = 2u;
							MEMF(g_esp + 0x6Cu) = (float)x87_round(f0 * FLOAT_AT(ebp_2));
							MEMF(g_esp + 0x80u) = (float)x87_round(FLOAT_AT(g_esp + 0x80u) * FLOAT_AT(ebp_2));
						}
						if ((ebx_2 & 0x2000000u) != 0u)
						{
							ecx = MEM32(g_esp + 0xC8u);
							edx = MEM32(ecx + 0x2B8u) - MEM32(esi_2 + 8u);
							MEM32(g_esp + 0x18u) = edx;
							f0 = (double)(int32_t)MEM32(g_esp + 0x18u);
							MEM32(g_esp + edi_2 * 4u + 0x34u) = 2u;
							if ((int32_t)edx < 0)
								f0 = x87_round(f0 + 4.2949673e+09f);
							f0 = x87_round(f0 * 0.001f);
							eax = g_esp + 0xACu;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 8u;
							MEMF(g_esp + 0x24u) = (float)f0;
							MEMD(g_esp) = x87_round(f0 * FLOAT_AT(ebp_2 - 8u));
							g_ecx = ecx;
							g_edx = edx;
							x86_call(crt_modf, 0x00127508u, 0);
							edx = g_edx;
							f0_2 = x87_pop();
							f0_2 = x87_round(f0_2 + FLOAT_AT(g_esp + 0x98u));
							g_esp = g_esp + 0xCu;
							ecx = g_esp + 0xB4u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							MEMF(g_esp + 0x90u) = (float)f0_2;
							g_esp = g_esp - 8u;
							MEMD(g_esp) = x87_round(FLOAT_AT(g_esp + 0x24u) * FLOAT_AT(ebp_2 - 4u));
							g_ecx = ecx;
							x86_call(crt_modf, 0x00127533u, 0);
							f0_2 = x87_pop();
							f0_2 = x87_round(f0_2 + FLOAT_AT(g_esp + 0x9Cu));
							g_esp = g_esp + 0xCu;
							MEMF(g_esp + 0x90u) = (float)f0_2;
						}
						edx = g_esp + 0x6Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx;
						matrix = MEM32(g_esp);
						transform_type = MEM32(g_esp + 4u);
						TransformSet(matrix, transform_type);
						g_esp = g_esp + 8u;
					}
					edx = MEM32(g_esp + 0x1Cu) + 4u;
					ebp_2 += 0xCu;
					ecx = 0u;
					MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + 4u;
					MEM32(g_esp + 0x1Cu) = edx;
					edi_2++;
					if ((int32_t)edi_2 >= 2)
						break;
					ebx_2 = MEM32(g_esp + 0x1Cu);
				}
				ebx_2 = MEM32(g_esp + 0xC4u);
				edi_2 = 2u;
			}
		}
		esi_2 = 0u;
		do
		{
			eax = MEM32(g_esp + esi_2 * 4u + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			texture = MEM32(g_esp);
			stage = MEM32(g_esp + 4u);
			TextureStageBind(edx, texture, stage);
			esi_2++;
			g_esp = g_esp + 8u;
		} while ((int32_t)esi_2 < (int32_t)edi_2);
		ecx = MEM32(g_esp + 0x40u);
		if (ecx != MaterialCurrentHandle || MaterialTextureFactorSet != 0u)
		{
			eax_2 = (uint16_t)MEM32(g_esp + 0x3Cu);
			esi_2 = 3u;
			if ((eax_2 & 0x40u) != 0u && ((eax_2 >> 8) & 4u) == 0u)
			{
				MEM32(g_esp + 0x4Cu) = esi_2;
				MEM32(g_esp + 0x54u) = esi_2;
			}
			if (ebx_2 != 0u)
			{
				eax = 0u;
				ebp_2 = 0x30000u;
				ebx_2 += 0xA0u;
				do
				{
					edx = MEM32(ebx_2 - 0x40u);
					ecx = (edx & 0xFFFFu) - 1u;
					if (ecx <= 5u)
					{
						switch (ecx)
						{
						case 1:
							MEM32(g_esp + eax + 0x10u) = edi_2;
							MEM32(g_esp + eax + 0x20u) = edi_2;
							break;
						case 0:
							MEM32(g_esp + eax + 0x10u) = esi_2;
							MEM32(g_esp + eax + 0x20u) = esi_2;
							break;
						case 2:
							MEM32(g_esp + eax + 0x10u) = 4u;
							break;
						case 3:
							MEM32(g_esp + eax + 0x10u) = 7u;
							break;
						case 4:
							MEM32(g_esp + eax + 0x10u) = 0xEu;
							MEM32(g_esp + eax + 0x20u) = esi_2;
							break;
						case 5:
							MEM32(g_esp + eax + 0x10u) = 0x16u;
							break;
						}
					}
					if ((edx & 0x10000000u) != 0u)
						MEM32(g_esp + eax + 0x20u) = esi_2;
					ecx = MEM32(ebx_2);
					if ((ecx & ~0xFFFFu) == 0u)
						MEM32(g_esp + eax + 0x2Cu) = ecx;
					else if (ecx == 0x10000u)
						MEM32(g_esp + eax + 0x2Cu) = 0x10000u;
					else if (ecx == 0x20000u)
						MEM32(g_esp + eax + 0x2Cu) = 0x20000u;
					else if (ecx == ebp_2)
						MEM32(g_esp + eax + 0x2Cu) = ebp_2;
					ebx_2 += 4u;
					eax += 4u;
				} while ((int32_t)eax < 8);
			}
			edi_2 = 0u;
			esi_2 = 0u;
			ebx_2 = 0x800u;
			do
			{
				edx = MEM32(g_esp + edi_2 * 4u + 0x44u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				texture = MEM32(g_esp);
				stage = MEM32(g_esp + 4u);
				TextureStageBind(edx, texture, stage);
				eax = MEM32(g_esp + edi_2 * 4u + 0x6Cu);
				ecx = MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x38u));
				g_esp = g_esp + 8u;
				if (eax != ecx)
				{
					ecx = D3D__DirtyFlags | ebx_2;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x38u)) = eax;
					D3D__DirtyFlags = ecx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x38u)) = eax;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x54u);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x3Cu)))
				{
					ecx = D3D__DirtyFlags | ebx_2;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x3Cu)) = eax;
					D3D__DirtyFlags = ecx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x3Cu)) = eax;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x10u);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x30u)))
				{
					carry = eax < 0x19u;
					ecx = ((ecx - ecx - carry) & ~0x400Eu) + 0x480Fu;
					edx = D3D__DirtyFlags | ecx;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x30u)) = eax;
					D3D__DirtyFlags = edx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x30u)) = eax;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x5Cu);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x48u)))
				{
					ecx = D3D__DirtyFlags | ebx_2;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x48u)) = eax;
					D3D__DirtyFlags = ecx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x48u)) = eax;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x4Cu);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x4Cu)))
				{
					ecx = D3D__DirtyFlags | ebx_2;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x4Cu)) = eax;
					D3D__DirtyFlags = ecx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x4Cu)) = eax;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x20u);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x40u)))
				{
					ecx = D3D__DirtyFlags | ebx_2;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x40u)) = eax;
					D3D__DirtyFlags = ecx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x40u)) = eax;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x2Cu);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x70u)))
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x70u)) = eax;
					x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001277BEu, 0);
					ecx = g_ecx;
					g_esp = g_esp + 8u;
				}
				eax = MEM32(g_esp + edi_2 * 4u + 0x34u);
				if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x54u)))
				{
					ecx = D3D__DirtyFlags | 0x400u;
					MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x54u)) = eax;
					D3D__DirtyFlags = ecx;
					MEM32(esi_2 + (D3D__TextureState_VA + 0x54u)) = eax;
				}
				edi_2++;
				esi_2 += 0x80u;
			} while ((int32_t)esi_2 < 0x100);
		}
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xACu;
		g_esp = g_esp + 0x10u;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	edi_2 = 0u;
	MEM32(g_esp + 0xCu) = 3u;
	esi_2 = 0u;
	ebx_2 = 0x800u;
	do
	{
		eax = MEM32(g_esp + edi_2 * 4u + 0x40u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		texture = MEM32(g_esp);
		stage = MEM32(g_esp + 4u);
		TextureStageBind(edx, texture, stage);
		eax = MEM32(g_esp + edi_2 * 4u + 0x68u);
		ecx = MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x38u));
		g_esp = g_esp + 8u;
		if (eax != ecx)
		{
			ecx = D3D__DirtyFlags | ebx_2;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x38u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x38u)) = eax;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0x50u);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x3Cu)))
		{
			ecx = D3D__DirtyFlags | ebx_2;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x3Cu)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x3Cu)) = eax;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0xCu);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x30u)))
		{
			carry = eax < 0x19u;
			ecx = ((ecx - ecx - carry) & ~0x400Eu) + 0x480Fu;
			edx = D3D__DirtyFlags | ecx;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x30u)) = eax;
			D3D__DirtyFlags = edx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x30u)) = eax;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0x58u);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x48u)))
		{
			ecx = D3D__DirtyFlags | ebx_2;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x48u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x48u)) = eax;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0x48u);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x4Cu)))
		{
			ecx = D3D__DirtyFlags | ebx_2;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x4Cu)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x4Cu)) = eax;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0x1Cu);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x40u)))
		{
			ecx = D3D__DirtyFlags | ebx_2;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x40u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x40u)) = eax;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0x28u);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x70u)))
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x70u)) = eax;
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00127385u, 0);
			ecx = g_ecx;
			g_esp = g_esp + 8u;
		}
		eax = MEM32(g_esp + edi_2 * 4u + 0x30u);
		if (eax != MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x54u)))
		{
			ecx = D3D__DirtyFlags | 0x400u;
			MEM32(esi_2 + (vcRenderTextureStageStates_VA + 0x54u)) = eax;
			D3D__DirtyFlags = ecx;
			MEM32(esi_2 + (D3D__TextureState_VA + 0x54u)) = eax;
		}
		edi_2++;
		esi_2 += 0x80u;
	} while ((int32_t)esi_2 < 0x100);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xACu;
	g_esp = g_esp + 0x10u;
	*p_ecx = ecx;
	*p_ebx = ebx_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Makes the material of the record in arg0 the one the device draws with: resolves its data through
   vcObjectCacheHandle, sets the texture stage states (RenderTextureStageStatesSet) and the texture
   factor (RenderMaterialSetTextureFactor), and remembers it in MaterialCurrentHandle so the same one
   again is not set twice; a record of 0 resets it. The drawing functions call it before each part. */
void RenderMaterialBind(uint32_t material, uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	bool L_1278D5 = false;
	uint16_t ebx_3 = 0;
	uint32_t camera_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, material_2 = 0, material_ref = 0;
	uint8_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = material;
	MEM32(g_esp + 8u) = camera;
	g_esp = g_esp - 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	eax = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = 0u;
	esi_2 = 0u;
	ebp_2 = 0xFFFFFFFFu;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	if (ebx_2 != 0u)
	{
		edi_2 = MEM32(ebx_2);
		MEM32(g_esp + 0x14u) = MEM32(ebx_2 + 4u);
		if (edi_2 != vcObjectCacheHandle)
		{
			if (edi_2 == eax || (edi_2 & ~0xFFFFFFu) != 0u)
				esi_2 = 0u;
			else
			{
				ecx = vcClassByType(edi_2 >> 16);
				vcObjectCacheHandle = edi_2;
				esi_2 = MEM32((edi_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
				vcObjectCacheData = esi_2;
				if (esi_2 != eax)
					MEM32(g_esp + 0x10u) = MEM32(esi_2 + 0x34u);
			}
		}
		else
		{
			esi_2 = vcObjectCacheData;
			if (esi_2 != eax)
				MEM32(g_esp + 0x10u) = MEM32(esi_2 + 0x34u);
		}
	}
	eax = MEM32(g_esp + 0x34u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	material_ref = MEM32(g_esp);
	material_2 = MEM32(g_esp + 4u);
	camera_2 = MEM32(g_esp + 8u);
	RenderTextureStageStatesSet(material_ref, material_2, camera_2, &ecx, &ebx_2, &ebp_2, &esi_2, &edi_2);
	g_esp = g_esp + 0xCu;
	if (edi_2 == MaterialCurrentHandle)
	{
		if (MEM32(g_esp + 0x14u) == 0u)
		{
			eax = MaterialTextureFactorSet;
			if (eax == 0u)
			{
				edi_2 = MEM32(g_esp);
				g_esp = g_esp + 4u;
				esi_2 = MEM32(g_esp);
				g_esp = g_esp + 4u;
				ebp_2 = MEM32(g_esp);
				g_esp = g_esp + 4u;
				ebx_2 = MEM32(g_esp);
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				g_esp = g_esp + 0xCu;
				*p_eax = eax;
				*p_ecx = ecx;
				*p_ebx = ebx_2;
				*p_ebp = ebp_2;
				*p_esi = esi_2;
				*p_edi = edi_2;
				return;
			}
			L_1278D5 = true;
		}
		if (!L_1278D5)
		{
			eax = esi_2;
			ecx = ebx_2;
			RenderMaterialSetTextureFactor(&eax, &ecx);
		}
	}
	ebx_3 = (uint16_t)MEM32(g_esp + 0x10u);
	MaterialCurrentHandle = edi_2;
	MaterialTextureFactorSet = 0u;
	if (esi_2 != 0u)
	{
		f0 = FLOAT_AT(esi_2 + 0x30u);
		if ((ebx_3 & 0x40u) == 0u)
		{
			if ((MEM8(esi_2 + 0x38u) & 1u) == 0u)
			{
				x86_rep_stos32(MaterialCurrent_VA, 0u, 0x11u);
				MaterialCurrent(3) = (float)f0;
				MaterialCurrent_BITS(7) = 0x3F800000u;
				MaterialCurrent_BITS(4) = 0x3F800000u;
				MaterialCurrent_BITS(5) = 0x3F800000u;
				MaterialCurrent_BITS(6) = 0x3F800000u;
				MaterialCurrent_BITS(0) = MEM32(esi_2);
				MaterialCurrent_BITS(1) = MEM32(esi_2 + 4u);
				MaterialCurrent_BITS(2) = MEM32(esi_2 + 8u);
				MaterialCurrent_BITS(15) = 0x3F800000u;
				MaterialCurrent_BITS(12) = MEM32(esi_2 + 0x24u);
				MaterialCurrent_BITS(13) = MEM32(esi_2 + 0x28u);
				eax = MEM32(esi_2 + 0x2Cu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MaterialCurrent_VA;
				MaterialCurrent_BITS(14) = eax;
				MaterialCurrent_BITS(11) = 0x3F800000u;
				x86_call(D3DDevice_SetMaterial, 0x00127A0Du, 0);
				ecx = g_ecx;
				g_esp = g_esp + 4u;
			}
		}
		else if (((ebx_3 >> 8) & 4u) == 0u)
		{
			MEMF(g_esp + 0x18u) = (float)x87_round(f0 * 255.0);
			MEM32(g_esp + 0x1Cu) = x87_fist(FLOAT_AT(g_esp + 0x18u), 0x20u);
			MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(esi_2) * 255.0);
			MEM32(g_esp + 0x20u) = x87_fist(FLOAT_AT(g_esp + 0x18u), 0x20u);
			MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(esi_2 + 4u) * 255.0);
			MEM32(g_esp + 0x24u) = x87_fist(FLOAT_AT(g_esp + 0x18u), 0x20u);
			MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(esi_2 + 8u) * 255.0);
			MEM32(g_esp + 0x28u) = x87_fist(FLOAT_AT(g_esp + 0x18u), 0x20u);
			ebp_2 = (((((MEM32(g_esp + 0x1Cu) << 8) + MEM32(g_esp + 0x20u)) << 8) + MEM32(g_esp + 0x24u)) << 8) + MEM32(g_esp + 0x28u);
		}
	}
	if (ebp_2 != vcRenderStates(148))
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		vcRenderStates(148) = ebp_2;
		g_ecx = ecx;
		x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00127A25u, 0);
		ecx = g_ecx;
		g_esp = g_esp + 4u;
	}
	eax = vcRenderStates(59);
	if ((ebx_3 & 1u) == 0u)
	{
		if (eax != 0u)
		{
			edx = 0u;
			ecx = 0x40304u;
			vcRenderStates(59) = 0u;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127A66u, 0);
		}
		ebp_2 = 1u;
	}
	else
	{
		ebp_2 = 1u;
		if (eax != 1u)
		{
			edx = ebp_2;
			ecx = 0x40304u;
			vcRenderStates(59) = ebp_2;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127A4Au, 0);
		}
	}
	eax = vcRenderStates(64);
	if ((ebx_3 & 2u) == 0u)
	{
		if (eax != ebp_2)
		{
			vcRenderStates(64) = ebp_2;
			edx = ebp_2;
			ecx = 0x4035Cu;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127A9Du, 0);
		}
	}
	else if (eax != 0u)
	{
		vcRenderStates(64) = 0u;
		edx = 0u;
		ecx = 0x4035Cu;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00127A9Du, 0);
	}
	ebx_2 = 0x80u;
	t1 = 0x80u & MEM8(g_esp + 0x10u);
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
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127AEEu, 0);
		}
		edx = 0x303u;
		if (vcRenderStates(63) != 0x303u)
		{
			vcRenderStates(63) = edx;
			ecx = 0x40348u;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127B0Cu, 0);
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
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127AC8u, 0);
		}
		if (vcRenderStates(63) != ebp_2)
		{
			vcRenderStates(63) = ebp_2;
			edx = ebp_2;
			ecx = 0x40348u;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127B0Cu, 0);
		}
	}
	eax = vcRenderStates(61);
	if ((MEM8(g_esp + 0x10u) & 8u) == 0u)
	{
		edx = 3u;
		if (eax != 3u)
		{
			vcRenderStates(61) = edx;
			ecx = 0x40340u;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127B3Fu, 0);
		}
	}
	else if (eax != ebx_2)
	{
		vcRenderStates(61) = ebx_2;
		edx = ebx_2;
		ecx = 0x40340u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00127B3Fu, 0);
	}
	if ((MEM8(g_esp + 0x10u) & 0x10u) == 0u)
	{
		ecx = vcRenderStates(147);
		eax = 0x901u;
		if (ecx != 0x901u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			vcRenderStates(147) = eax;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00127B79u, 0);
			eax = g_eax;
			ecx = g_ecx;
			g_esp = g_esp + 4u;
		}
		edi_2 = 0u;
	}
	else
	{
		eax = vcRenderStates(147);
		edi_2 = 0u;
		if (eax != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			vcRenderStates(147) = edi_2;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00127B5Du, 0);
			eax = g_eax;
			ecx = g_ecx;
			g_esp = g_esp + 4u;
		}
	}
	if (esi_2 == edi_2)
	{
		if (vcRenderStates(149) != edi_2)
		{
			vcRenderStates(149) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_ecx = ecx;
			x86_call(D3DDevice_SetRenderState_ZBias, 0x00127BA6u, 0);
			eax = g_eax;
			ecx = g_ecx;
			g_esp = g_esp + 4u;
		}
	}
	else
	{
		eax = MEM32(esi_2 + 0x44u);
		if (eax != vcRenderStates(149))
		{
			vcRenderStates(149) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_ecx = ecx;
			x86_call(D3DDevice_SetRenderState_ZBias, 0x00127BA6u, 0);
			eax = g_eax;
			ecx = g_ecx;
			g_esp = g_esp + 4u;
		}
	}
	if (LevelFogOn != edi_2)
	{
		eax = vcRenderStates(92);
		if ((MEM8(g_esp + 0x10u) & 0x20u) == 0u)
		{
			if (eax != ebp_2)
			{
				vcRenderStates(92) = ebp_2;
				D3D__RenderState(92) = ebp_2;
				D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
			}
		}
		else if (eax != edi_2)
		{
			vcRenderStates(92) = edi_2;
			D3D__RenderState(92) = edi_2;
			D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
		}
	}
	if (MEM32(g_esp + 0x14u) == edi_2)
	{
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		*p_edi = edi_2;
		return;
	}
	ecx = MEM32(g_esp + 0x30u);
	edi_2 = MEM32(g_esp);
	eax = esi_2;
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ecx;
	RenderMaterialSetTextureFactor(p_eax, p_ecx);
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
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
	uint32_t color_rgb = 0;
	double f0 = 0;

	color_rgb = color;
	LevelAmbientColor_BITS(0) = ColorRGB_red_BITS(color_rgb);
	f0 = (double)LevelAmbientColor(0);
	LevelAmbientColor_BITS(1) = ColorRGB_green_BITS(color_rgb);
	LevelAmbientColor_BITS(2) = ColorRGB_blue_BITS(color_rgb);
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
	uint32_t color_rgb = 0;

	color_rgb = color;
	ColorRGB_red(color_rgb) = (float)(double)LevelAmbientColor(0);
	*p_ecx = LevelAmbientColor_BITS(1);
	ColorRGB_green_BITS(color_rgb) = *p_ecx;
	*p_edx = LevelAmbientColor_BITS(2);
	ColorRGB_blue_BITS(color_rgb) = *p_edx;
}

/* Copies the three floats at arg0 into the global color at 0x1BA440, clamping each to 0..1. */
void ColorSetObjectColor(uint32_t color)
{
	uint32_t color_rgb = 0;
	double f0 = 0;

	color_rgb = color;
	ObjectColor_BITS(0) = ColorRGB_red_BITS(color_rgb);
	f0 = (double)ObjectColor(0);
	ObjectColor_BITS(1) = ColorRGB_green_BITS(color_rgb);
	ObjectColor_BITS(2) = ColorRGB_blue_BITS(color_rgb);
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
	uint32_t color_rgb = 0;

	color_rgb = color;
	ColorRGB_red(color_rgb) = (float)(double)ObjectColor(0);
	ColorRGB_green_BITS(color_rgb) = ObjectColor_BITS(1);
	ColorRGB_blue_BITS(color_rgb) = ObjectColor_BITS(2);
}

/* Copies the three floats at arg0 into the global color at 0x1BA44C, clamping each to 0..1. */
void ColorSetVertexColor(uint32_t color)
{
	uint32_t color_rgb = 0;
	double f0 = 0;

	color_rgb = color;
	VertexColor_BITS(0) = ColorRGB_red_BITS(color_rgb);
	f0 = (double)VertexColor(0);
	VertexColor_BITS(1) = ColorRGB_green_BITS(color_rgb);
	VertexColor_BITS(2) = ColorRGB_blue_BITS(color_rgb);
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
	uint32_t eax = 0, esi = 0, shader_address = 0, shader_handle = 0, slot_2 = 0;

	slot_2 = slot;
	esi = VertexShaderSlots(slot_2);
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
	VertexShaderLoadedSlots(eax) = slot_2;
	MEM32(esi + 0xCu) = 1u;
	vcVertexShaderLoadedCount = eax + 1u;
	return edx;
}

/* Ensures the vertex shader slot is loaded via VertexShaderLoadSlot and, when its handle is not
   vcVertexShaderCurrent, selects it with D3DDevice_SelectVertexShader. */
uint32_t VertexShaderSelectSlot(uint32_t edx, uint32_t slot)
{
	uint32_t eax = 0, esi = 0, shader_address = 0, shader_handle = 0, slot_2 = 0;

	slot_2 = slot;
	esi = VertexShaderSlots(slot_2);
	if (MEM32(esi + 0xCu) == 0u)
	{
		slot = slot_2;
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
	uint32_t eax = 0, ignored = 0, shader_2 = 0, shader_handle = 0;

	eax = vcVertexShaderCurrent;
	shader_2 = shader;
	if (eax != shader_2)
	{
		ecx = VertexShaderResetLoadedList();
		shader_handle = shader_2;
		g_ecx = ecx;
		x86_call(D3DDevice_SetVertexShader, 0x00137569u, 1, shader_handle);
		eax = g_eax;
		ecx = g_ecx;
		ignored = g_edx;
		vcVertexShaderCurrent = shader_2;
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Creates vertex shaders and a pixel shader via D3DDevice_CreateVertexShader and
   D3DDevice_CreatePixelShader, storing their handles and sizes with D3DDevice_GetVertexShaderSize in
   globals. */
uint32_t D3DDeviceCreateShaders(uint32_t edx)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, edx_2 = 0, esi = 0;

	esi = 0u;
	arg3 = 0u;
	VertexShaderSlot_handle(VertexShaderSlots(0)) = 0u;
	g_esp = g_esp - 8u;
	arg2 = g_esp;
	VertexShaderSlot_size(VertexShaderSlots(0)) = 0u;
	arg1 = 0x1BADF0u;
	VertexShaderSlot_address(VertexShaderSlots(0)) = 0u;
	arg0 = VertexShaderGeometryDeclaration_VA;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	VertexShaderSlot_loaded(VertexShaderSlots(0)) = 0u;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexShader, 0x00137979u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(g_esp);
		arg1 = g_esp + 4u;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(0)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137991u, 2, arg0, arg1);
		edx = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(0)) = MEM32(g_esp + 4u);
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(1)) = 0u;
	edx_2 = g_esp + 4u;
	arg2 = edx_2;
	VertexShaderSlot_size(VertexShaderSlots(1)) = 0u;
	arg1 = CachedObjectPassVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(1)) = 0u;
	arg0 = VertexShaderGeometryDeclaration_VA;
	MEM32(g_esp + 4u) = esi;
	MEM32(g_esp) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(1)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x001379D1u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(g_esp + 4u);
		arg1 = g_esp;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(1)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x001379E9u, 2, arg0, arg1);
		edx_2 = g_edx;
		edx_2 = MEM32(g_esp);
		VertexShaderSlot_size(VertexShaderSlots(1)) = edx_2;
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(2)) = 0u;
	arg2 = g_esp + 4u;
	VertexShaderSlot_size(VertexShaderSlots(2)) = 0u;
	arg1 = TexturedGridVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(2)) = 0u;
	arg0 = VertexShaderGeometryDeclaration_VA;
	MEM32(g_esp + 4u) = esi;
	MEM32(g_esp) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(2)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137A26u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(g_esp + 4u);
		arg1 = g_esp;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(2)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137A3Eu, 2, arg0, arg1);
		edx_2 = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(2)) = MEM32(g_esp);
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(3)) = 0u;
	edx_2 = g_esp + 4u;
	arg2 = edx_2;
	VertexShaderSlot_size(VertexShaderSlots(3)) = 0u;
	arg1 = MeshVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(3)) = 0u;
	arg0 = VertexShaderMeshDeclaration_VA;
	MEM32(g_esp + 4u) = esi;
	MEM32(g_esp) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(3)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137A7Eu, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(g_esp + 4u);
		arg1 = g_esp;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(3)) = eax;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137A96u, 2, arg0, arg1);
		edx_2 = g_edx;
		edx_2 = MEM32(g_esp);
		VertexShaderSlot_size(VertexShaderSlots(3)) = edx_2;
	}
	arg3 = esi;
	VertexShaderSlot_handle(VertexShaderSlots(4)) = 0u;
	arg2 = g_esp + 4u;
	VertexShaderSlot_size(VertexShaderSlots(4)) = 0u;
	arg1 = MeshScaledVertexShader_VA;
	VertexShaderSlot_address(VertexShaderSlots(4)) = 0u;
	arg0 = VertexShaderMeshDeclaration_VA;
	MEM32(g_esp + 4u) = esi;
	MEM32(g_esp) = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(4)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137AD3u, 4, arg0, arg1, arg2, arg3);
	eax = g_eax;
	edx_2 = g_edx;
	if (eax == 0u)
	{
		eax = MEM32(g_esp + 4u);
		edx_2 = g_esp;
		arg1 = edx_2;
		arg0 = eax;
		VertexShaderSlot_handle(VertexShaderSlots(4)) = eax;
		g_edx = edx_2;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137AECu, 2, arg0, arg1);
		edx_2 = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(4)) = MEM32(g_esp);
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
void VertexArrayCopyToPositionColorUv(uint32_t ebx, uint32_t ebp, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	eax = MEM32(ebp_2 + 0x10u);
	g_esp = g_esp - 0x3834u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != 0u)
	{
		MEM32(g_esp + 0x3Cu) = g_esp + 0x1840u;
		MEM32(g_esp + 0x34u) = g_esp + 0x40u;
		for (;;)
		{
			if ((int32_t)eax >= 0x100)
			{
				MEM32(g_esp + 0x30u) = 0x100u;
				eax = MEM32(g_esp + 0x30u);
			}
			else
				MEM32(g_esp + 0x30u) = eax;
			edx = eax * 3u;
			eax = eax << 5;
			edx = edx << 3;
			ebx_2 = g_esp + edx + 0x40u;
			MEM32(g_esp + 0x2Cu) = eax;
			MEM32(g_esp + 0x38u) = eax;
			x86_rep_movs32(MEM32(g_esp + 0x3Cu), MEM32(ebp_2 + 8u), MEM32(g_esp + 0x38u) >> 2);
			if (g_esp + 0x40u != ebx_2)
			{
				eax = g_esp + 0x48u;
				ecx = g_esp + 0x1848u;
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
				} while (eax - 8u != ebx_2);
				eax = MEM32(g_esp + 0x2Cu);
			}
			MEM32(g_esp + 0x2Cu) = edx;
			x86_rep_movs32(MEM32(ebp_2 + 0xCu), MEM32(g_esp + 0x34u), MEM32(g_esp + 0x2Cu) >> 2);
			ecx = MEM32(ebp_2 + 0x10u) - MEM32(g_esp + 0x30u);
			edi_2 = MEM32(ebp_2 + 8u) + eax;
			esi_2 = MEM32(ebp_2 + 0xCu) + edx;
			MEM32(ebp_2 + 0x10u) = ecx;
			MEM32(ebp_2 + 8u) = edi_2;
			MEM32(ebp_2 + 0xCu) = esi_2;
			if (ecx == 0u)
				break;
			eax = MEM32(ebp_2 + 0x10u);
		}
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Creates a vertex buffer of arg0 * arg1 bytes with D3DDevice_CreateVertexBuffer2 and returns the handle
   through p_eax. */
void VertexBufferCreate(uint32_t vertex_count, uint32_t stride, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t length = 0, vertex_count_2 = 0;

	vertex_count_2 = vertex_count;
	if (vertex_count_2 == 0u)
	{
		*p_eax = 0u;
		return;
	}
	length = vertex_count_2 * stride;
	g_edx = *p_edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D743u, 1, length);
	*p_eax = g_eax;
	*p_ecx = g_ecx;
	*p_edx = g_edx;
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
	uint32_t buffer_2 = 0, ignored = 0, stream_data = 0, stream_number = 0, stride_2 = 0;

	buffer_2 = buffer;
	if (VertexStreamCurrent != buffer_2)
	{
		stride_2 = stride;
		stream_data = buffer_2;
		stream_number = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013D77Bu, 3, stream_number, stream_data, stride_2);
		ignored = g_edx;
		VertexStreamCurrent = buffer_2;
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, lock_flags = 0, vertex_buffer = 0, vertex_count_2 = 0;
	uint32_t saved_start_out = 0;

	saved_start_out = start_out;
	vertex_count_2 = vertex_count;
	esi = slot * 5u;
	eax = MEM32(esi * 8u + VertexBufferSet_is_static_VA(VertexBufferSets_VA));
	esi = esi * 8u + VertexBufferSets_VA;
	ecx = 0u;
	if (eax != 0u)
	{
		if ((int32_t)MEM32(esi + 0x1Cu) <= (int32_t)(MEM32(esi + 0x18u) + vertex_count_2))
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
		MEM32(saved_start_out) = MEM32(esi + 0x18u);
		eax += edi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + vertex_count_2;
		return eax;
	}
	if ((int32_t)(MEM32(esi + 0x18u) + vertex_count_2) < (int32_t)MEM32(esi + 0x1Cu))
	{
		ecx = 0x20u;
		edi = MEM32(esi + 0x20u) * MEM32(esi + 0x18u);
		lock_flags = ecx;
		vertex_buffer = MEM32(esi + MEM32(esi + 0x24u) * 4u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, vertex_buffer, lock_flags);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		MEM32(saved_start_out) = MEM32(esi + 0x18u);
		eax += edi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + vertex_count_2;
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
		MEM32(saved_start_out) = MEM32(esi + 0x18u);
		eax += edi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + vertex_count_2;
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
	MEM32(saved_start_out) = MEM32(esi + 0x18u);
	eax += edi;
	MEM32(esi + 0x18u) = MEM32(esi + 0x18u) + vertex_count_2;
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
uint32_t vcRenderBuffersInit(uint32_t edx, uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, edi_2 = 0, esi_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	x86_rep_stos32(VertexBufferSets_VA, 0u, 0x50u);
	edi_2 = VertexBufferSets(1);
	esi_2 = 0u;
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80000u;
		MEM32(edi_2) = esi_2;
		g_edx = edx;
		x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D8DCu, 0);
		eax = g_eax;
		edx = g_edx;
		MEM32(edi_2) = eax;
		g_esp = g_esp + 4u;
		edi_2 += 4u;
	} while ((int32_t)edi_2 < 0x2BDF18);
	VertexBufferSet_capacity(VertexBufferSets(1)) = 0x4000u;
	VertexBufferSet_stride(VertexBufferSets(1)) = 0x20u;
	VertexBufferSet_used(VertexBufferSets(1)) = esi_2;
	VertexBufferSet_shader(VertexBufferSets(1)) = 0x112u;
	VertexBufferSet_is_static(VertexBufferSets(1)) = esi_2;
	VertexBufferSet_current(VertexBufferSets(1)) = esi_2;
	edi_2 = VertexBufferSets(2);
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x60000u;
		MEM32(edi_2) = esi_2;
		g_edx = edx;
		x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D92Cu, 0);
		eax = g_eax;
		edx = g_edx;
		MEM32(edi_2) = eax;
		g_esp = g_esp + 4u;
		edi_2 += 4u;
	} while ((int32_t)edi_2 < 0x2BDF40);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0xC0000u;
	VertexBufferSet_capacity(VertexBufferSets(2)) = 0x4000u;
	VertexBufferSet_stride(VertexBufferSets(2)) = 0x18u;
	VertexBufferSet_used(VertexBufferSets(2)) = esi_2;
	VertexBufferSet_shader(VertexBufferSets(2)) = 0x142u;
	VertexBufferSet_is_static(VertexBufferSets(2)) = esi_2;
	VertexBufferSet_current(VertexBufferSets(2)) = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(3))[0] = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(3))[1] = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(3))[2] = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(3))[3] = esi_2;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D98Cu, 0);
	eax = g_eax;
	edx = g_edx;
	VertexBufferSet_shader(VertexBufferSets(3)) = 0x142u;
	g_esp = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x400000u;
	VertexBufferSet_buffers(VertexBufferSets(3))[0] = eax;
	VertexBufferSet_capacity(VertexBufferSets(3)) = 0x8000u;
	VertexBufferSet_stride(VertexBufferSets(3)) = 0x18u;
	VertexBufferSet_used(VertexBufferSets(3)) = esi_2;
	VertexBufferSet_is_static(VertexBufferSets(3)) = 1u;
	VertexBufferSet_current(VertexBufferSets(3)) = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(4))[0] = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(4))[1] = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(4))[2] = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(4))[3] = esi_2;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D9E4u, 0);
	eax = g_eax;
	edx = g_edx;
	VertexBufferSet_is_static(VertexBufferSets(4)) = 1u;
	VertexBufferSet_used(VertexBufferSets(4)) = esi_2;
	VertexBufferSet_current(VertexBufferSets(4)) = esi_2;
	VertexBufferSet_buffers(VertexBufferSets(4))[0] = eax;
	VertexBufferSet_capacity(VertexBufferSets(4)) = 0x20000u;
	VertexBufferSet_stride(VertexBufferSets(4)) = 0x20u;
	VertexBufferSet_shader(VertexBufferSets(4)) = 0x112u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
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
void VertexBufferFillPositionColorUv(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, shader = 0, slot = 0, start_out = 0, vertex_count = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	g_esp = g_esp - 0x1834u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 8u);
	eax = g_esp + 0x3Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	MEM32(g_esp + 0x48u) = 0xFFFFFFFFu;
	slot = MEM32(g_esp);
	vertex_count = MEM32(g_esp + 4u);
	start_out = MEM32(g_esp + 8u);
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	ebx_2 = MEM32(ebp_2 + 0x14u);
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0x28u) = eax;
	if (ebx_2 == 0u)
	{
		ebx_2 = MEM32(ebp_2 + 0x10u);
		if (ebx_2 == 0u)
		{
			if (edi_2 != 0u)
			{
				MEM32(g_esp + 0x38u) = g_esp + 0x40u;
				edx = MEM32(ebp_2 + 0xCu);
				for (;;)
				{
					eax = g_esp + 0x40u;
					ebx_2 = edi_2;
					if ((int32_t)edi_2 >= 0x100)
						ebx_2 = 0x100u;
					MEM32(g_esp + 0x2Cu) = ebx_2;
					ebx_2 = (ebx_2 * 3u) << 3;
					ecx = g_esp + ebx_2 + 0x40u;
					if (g_esp + 0x40u != ecx)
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
					MEM32(ebp_2 + 8u) = edi_2 - MEM32(g_esp + 0x2Cu);
					MEM32(g_esp + 0x30u) = ebx_2;
					x86_rep_movs32(MEM32(g_esp + 0x28u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x30u) >> 2);
					eax = MEM32(ebp_2 + 8u);
					MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + ebx_2;
					if (eax == 0u)
						break;
					edi_2 = MEM32(ebp_2 + 8u);
				}
			}
		}
		else if (edi_2 != 0u)
		{
			edx = MEM32(ebp_2 + 0xCu);
			MEM32(g_esp + 0x38u) = g_esp + 0x40u;
			for (;;)
			{
				esi_2 = edi_2;
				if ((int32_t)edi_2 >= 0x100)
					esi_2 = 0x100u;
				MEM32(g_esp + 0x2Cu) = esi_2;
				esi_2 = (esi_2 * 3u) << 3;
				ecx = g_esp + esi_2 + 0x40u;
				MEM32(g_esp + 0x34u) = esi_2;
				if (g_esp + 0x40u != ecx)
				{
					eax = g_esp + 0x48u;
					do
					{
						MEM32(eax - 8u) = MEM32(edx);
						MEM32(eax - 4u) = MEM32(edx + 4u);
						MEM32(eax) = MEM32(edx + 8u);
						MEM32(eax + 8u) = MEM32(ebx_2);
						MEM32(eax + 0xCu) = MEM32(ebx_2 + 4u);
						eax += 0x18u;
						edx += 0xCu;
						ebx_2 += 8u;
					} while (eax - 8u != ecx);
					edi_2 = MEM32(ebp_2 + 8u);
				}
				MEM32(ebp_2 + 8u) = edi_2 - MEM32(g_esp + 0x2Cu);
				MEM32(g_esp + 0x30u) = esi_2;
				x86_rep_movs32(MEM32(g_esp + 0x28u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x30u) >> 2);
				eax = MEM32(ebp_2 + 8u);
				MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + MEM32(g_esp + 0x34u);
				if (eax == 0u)
					break;
				edi_2 = MEM32(ebp_2 + 8u);
			}
		}
	}
	else
	{
		ecx = MEM32(ebp_2 + 0x10u);
		if (ecx == 0u)
		{
			if (edi_2 != 0u)
			{
				MEM32(g_esp + 0x38u) = g_esp + 0x40u;
				edx = MEM32(ebp_2 + 0xCu);
				for (;;)
				{
					eax = edi_2;
					if ((int32_t)edi_2 >= 0x100)
						eax = 0x100u;
					MEM32(g_esp + 0x2Cu) = eax;
					eax = (eax * 3u) << 3;
					ecx = g_esp + eax + 0x40u;
					MEM32(g_esp + 0x34u) = eax;
					if (g_esp + 0x40u != ecx)
					{
						eax = g_esp + 0x48u;
						do
						{
							MEM32(eax - 8u) = MEM32(edx);
							MEM32(eax - 4u) = MEM32(edx + 4u);
							MEM32(eax) = MEM32(edx + 8u);
							MEM32(eax + 4u) = MEM32(ebx_2);
							eax += 0x18u;
							edx += 0xCu;
							ebx_2 += 4u;
						} while (eax - 8u != ecx);
						eax = MEM32(g_esp + 0x34u);
					}
					MEM32(ebp_2 + 8u) = edi_2 - MEM32(g_esp + 0x2Cu);
					MEM32(g_esp + 0x30u) = eax;
					x86_rep_movs32(MEM32(g_esp + 0x28u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x30u) >> 2);
					eax = MEM32(ebp_2 + 8u);
					MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + MEM32(g_esp + 0x34u);
					if (eax == 0u)
						break;
					edi_2 = MEM32(ebp_2 + 8u);
				}
			}
		}
		else if (edi_2 != 0u)
		{
			MEM32(g_esp + 0x38u) = g_esp + 0x40u;
			edx = MEM32(ebp_2 + 0xCu);
			for (;;)
			{
				eax = edi_2;
				if ((int32_t)edi_2 >= 0x100)
					eax = 0x100u;
				MEM32(g_esp + 0x2Cu) = eax;
				eax = (eax * 3u) << 3;
				MEM32(g_esp + 0x34u) = eax;
				eax = g_esp + eax + 0x40u;
				MEM32(g_esp + 0x30u) = eax;
				if (g_esp + 0x40u != eax)
				{
					eax = g_esp + 0x48u;
					do
					{
						MEM32(eax - 8u) = MEM32(edx);
						MEM32(eax - 4u) = MEM32(edx + 4u);
						MEM32(eax) = MEM32(edx + 8u);
						MEM32(eax + 8u) = MEM32(ecx);
						MEM32(eax + 0xCu) = MEM32(ecx + 4u);
						MEM32(eax + 4u) = MEM32(ebx_2);
						eax += 0x18u;
						edx += 0xCu;
						ebx_2 += 4u;
						ecx += 8u;
					} while (eax - 8u != MEM32(g_esp + 0x30u));
					MEM32(ebp_2 + 0x10u) = ecx;
				}
				eax = MEM32(g_esp + 0x34u);
				MEM32(ebp_2 + 8u) = edi_2 - MEM32(g_esp + 0x2Cu);
				MEM32(g_esp + 0x30u) = eax;
				x86_rep_movs32(MEM32(g_esp + 0x28u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x30u) >> 2);
				ecx = eax;
				eax = MEM32(ebp_2 + 8u);
				MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + ecx;
				if (eax == 0u)
					break;
				ecx = MEM32(ebp_2 + 0x10u);
				edi_2 = MEM32(ebp_2 + 8u);
			}
		}
	}
	if ((uint32_t)vcVertexShaderInUse != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = VertexBufferSet_shader(VertexBufferSets(2));
		shader = MEM32(g_esp);
		VertexShaderSetCurrent(shader, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	esi_2 = MEM32(VertexBufferSet_current(VertexBufferSets(2)) * 4u + VertexBufferSets(2));
	if (VertexStreamCurrent != esi_2)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = VertexBufferSet_stride(VertexBufferSets(2));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013DDA2u, 0);
		VertexStreamCurrent = esi_2;
		g_esp = g_esp + 0xCu;
	}
	eax = MEM32(g_esp + 0x3Cu);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Fills vertex buffer set 1 with the vertices of three arrays: the position, the normal and, when arg3
   is given, the texture coordinates of each, 0x20 bytes a vertex, in groups of up to 256
   (VertexBufferLockSpace); answers the first vertex's index. SceneDrawIndexedGeometry, vcObjectDraw,
   MeshDrawIndexed and RenderCachedObjectGeometry use it. */
void VertexBufferFillPositionNormalUv(uint32_t count, uint32_t positions, uint32_t normals, uint32_t uvs, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, shader = 0, slot = 0, start_out = 0, vertex_count = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = count;
	MEM32(g_esp + 8u) = positions;
	MEM32(g_esp + 0xCu) = normals;
	MEM32(g_esp + 0x10u) = uvs;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	g_esp = g_esp - 0x2034u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_edi;
	eax = g_esp + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	MEM32(g_esp + 0x40u) = 0xFFFFFFFFu;
	slot = MEM32(g_esp);
	vertex_count = MEM32(g_esp + 4u);
	start_out = MEM32(g_esp + 8u);
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	ecx = MEM32(ebp_2 + 0x14u);
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0x28u) = eax;
	if (ecx == 0u)
	{
		if (esi_2 != 0u)
		{
			ebx_2 = MEM32(ebp_2 + 0x10u);
			MEM32(g_esp + 0x38u) = g_esp + 0x40u;
			edx = MEM32(ebp_2 + 0xCu);
			for (;;)
			{
				eax = esi_2;
				if ((int32_t)esi_2 >= 0x100)
					eax = 0x100u;
				esi_2 = eax << 5;
				ecx = g_esp + esi_2 + 0x40u;
				MEM32(g_esp + 0x2Cu) = eax;
				MEM32(g_esp + 0x3Cu) = esi_2;
				if (g_esp + 0x40u != ecx)
				{
					eax = g_esp + 0x48u;
					do
					{
						MEM32(eax - 8u) = MEM32(edx);
						MEM32(eax - 4u) = MEM32(edx + 4u);
						MEM32(eax) = MEM32(edx + 8u);
						MEM32(eax + 4u) = MEM32(ebx_2);
						MEM32(eax + 8u) = MEM32(ebx_2 + 4u);
						MEM32(eax + 0xCu) = MEM32(ebx_2 + 8u);
						eax += 0x20u;
						edx += 0xCu;
						ebx_2 += 0xCu;
					} while (eax - 8u != ecx);
					eax = MEM32(g_esp + 0x2Cu);
				}
				MEM32(ebp_2 + 8u) = MEM32(ebp_2 + 8u) - eax;
				MEM32(g_esp + 0x30u) = esi_2;
				x86_rep_movs32(MEM32(g_esp + 0x28u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x30u) >> 2);
				eax = MEM32(ebp_2 + 8u);
				MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + MEM32(g_esp + 0x3Cu);
				if (eax == 0u)
					break;
				esi_2 = MEM32(ebp_2 + 8u);
			}
		}
	}
	else if (esi_2 != 0u)
	{
		ebx_2 = MEM32(ebp_2 + 0x10u);
		MEM32(g_esp + 0x38u) = g_esp + 0x40u;
		edx = MEM32(ebp_2 + 0xCu);
		for (;;)
		{
			if ((int32_t)esi_2 >= 0x100)
				esi_2 = 0x100u;
			MEM32(g_esp + 0x2Cu) = esi_2;
			esi_2 = esi_2 << 5;
			eax = g_esp + esi_2 + 0x40u;
			MEM32(g_esp + 0x3Cu) = esi_2;
			MEM32(g_esp + 0x30u) = eax;
			if (g_esp + 0x40u != eax)
			{
				eax = g_esp + 0x48u;
				do
				{
					MEM32(eax - 8u) = MEM32(edx);
					MEM32(eax - 4u) = MEM32(edx + 4u);
					MEM32(eax) = MEM32(edx + 8u);
					MEM32(eax + 4u) = MEM32(ebx_2);
					MEM32(eax + 8u) = MEM32(ebx_2 + 4u);
					MEM32(eax + 0xCu) = MEM32(ebx_2 + 8u);
					MEM32(eax + 0x10u) = MEM32(ecx);
					MEM32(eax + 0x14u) = MEM32(ecx + 4u);
					eax += 0x20u;
					edx += 0xCu;
					ebx_2 += 0xCu;
					ecx += 8u;
				} while (eax - 8u != MEM32(g_esp + 0x30u));
				MEM32(ebp_2 + 0x14u) = ecx;
			}
			MEM32(ebp_2 + 8u) = MEM32(ebp_2 + 8u) - MEM32(g_esp + 0x2Cu);
			MEM32(g_esp + 0x30u) = esi_2;
			x86_rep_movs32(MEM32(g_esp + 0x28u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x30u) >> 2);
			eax = MEM32(ebp_2 + 8u);
			MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x28u) + MEM32(g_esp + 0x3Cu);
			if (eax == 0u)
				break;
			ecx = MEM32(ebp_2 + 0x14u);
			esi_2 = MEM32(ebp_2 + 8u);
		}
	}
	if ((uint32_t)vcVertexShaderInUse != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = VertexBufferSet_shader(VertexBufferSets(1));
		shader = MEM32(g_esp);
		VertexShaderSetCurrent(shader, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	esi_2 = MEM32(VertexBufferSet_current(VertexBufferSets(1)) * 4u + VertexBufferSets(1));
	if (VertexStreamCurrent != esi_2)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = VertexBufferSet_stride(VertexBufferSets(1));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		x86_call(D3DDevice_SetStreamSource, 0x0013DFC1u, 0);
		VertexStreamCurrent = esi_2;
		g_esp = g_esp + 0xCu;
	}
	eax = MEM32(g_esp + 0x34u);
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Sets the render target to the surface of the texture at 0x248DBC, clears it, sets the viewport via
   vcRectSet and vcScreenSetViewport, calls RenderMaterialBind and LightEnableFromObjectLists, then
   restores the previous render target and viewport and releases the surfaces with D3DResource_Release. */
void RenderToTexture(uint32_t camera, uint32_t object_handle, uint32_t world_transform, uint32_t view_transform)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, bottom = 0, camera_2 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, rect = 0, resource = 0, right = 0, top = 0;
	uint32_t saved_view_transform = 0, saved_world_transform = 0, stack_1FFFFC = 0, saved_camera = 0;

	g_esp = g_esp - 0x34u;
	saved_camera = camera;
	stack_1FFFFC = object_handle;
	saved_world_transform = world_transform;
	saved_view_transform = view_transform;
	eax = stack_1FFFFC;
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
	rect = g_esp;
	ignored = x86_call(vcRectSet_entry, 0x0013E61Cu, 5, rect, left, top, right, bottom);
	rect = g_esp;
	x86_call(vcScreenSetViewport_entry, 0x0013E626u, 1, rect);
	ignored_2 = g_edx;
	edi = saved_camera;
	edx = ShadowFillMaterial;
	camera_2 = edi;
	material = g_esp + 0x10u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x10u) = edx;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_3, &ebx, &ebp, &esi, &edi);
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
		vcObjectDraw(handle, &ebx, &ebp, &esi, &edi);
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
uint32_t RenderCachedObjectGeometry(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t camera, uint32_t item)
{
	bool L_14086D = false;
	uint32_t a = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, b = 0, camera_2 = 0, color = 0, count = 0, count_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, left = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, normals = 0, out = 0, positions = 0, result = 0, right = 0, slot = 0, uvs = 0, vector = 0, vector_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = camera;
	MEM32(g_esp + 8u) = item;
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 0x168u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x17Cu);
	eax = MEM32(edi_2 + 0x40u);
	ebx_2 = 0u;
	if (eax != edx)
	{
		if (eax == ebx_2 || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			MEM32(g_esp + 0xCu) = ebx_2;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0xCu) = eax;
		}
		esi_2 = MEM32(g_esp + 0xCu);
	}
	else
	{
		eax = vcObjectCacheData;
		esi_2 = eax;
		MEM32(g_esp + 0xCu) = esi_2;
	}
	ecx = MEM32(edi_2 + 0x44u);
	if (ecx == edx)
	{
		MEM32(g_esp + 0x18u) = eax;
		L_14086D = true;
	}
	if (L_14086D || (ecx != ebx_2 && (ecx & ~0xFFFFFFu) == 0u))
	{
		if (!L_14086D)
		{
			vcObjectCacheHandle = ecx;
			eax = vcClassByType(ecx >> 16);
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
			vcObjectCacheData = ecx;
			MEM32(g_esp + 0x18u) = ecx;
		}
		if (MEM32(g_esp + 0x18u) != ebx_2)
		{
			ecx = MEM32(g_esp + 0x178u);
			MEM32(g_esp + 0x3Cu) = MEM32(edi_2 + 0x44u);
			edx = MEM32(edi_2 + 0x48u) * 9u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2 + edx * 4u + 0x47Cu;
			material = MEM32(g_esp);
			camera_2 = MEM32(g_esp + 4u);
			RenderMaterialBind(material, camera_2, &ignored, &ignored_2, &ebx_2, &ebp, &esi_2, &edi_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			lights = MEM32(g_esp);
			more_lights = MEM32(g_esp + 4u);
			count_2 = MEM32(g_esp + 8u);
			LightEnableFromObjectLists(lights, more_lights, count_2);
			eax = vcRenderStates(93);
			vcVertexShaderInUse = ebx_2;
			g_esp = g_esp + 0x14u;
			if (eax != ebx_2)
			{
				eax = D3D__DirtyFlags | 0x2000u;
				vcRenderStates(93) = ebx_2;
				D3D__DirtyFlags = eax;
				D3D__RenderState(93) = ebx_2;
			}
			MEM32(g_esp + 0x64u) = MEM32(esi_2);
			MEM32(g_esp + 0x68u) = MEM32(esi_2 + 0xCu);
			MEM32(g_esp + 0x6Cu) = MEM32(esi_2 + 0x18u);
			MEM32(g_esp + 0x70u) = 0u;
			MEM32(g_esp + 0x74u) = MEM32(esi_2 + 4u);
			MEM32(g_esp + 0x78u) = MEM32(esi_2 + 0x10u);
			MEM32(g_esp + 0x7Cu) = MEM32(esi_2 + 0x1Cu);
			MEM32(g_esp + 0x80u) = 0u;
			MEM32(g_esp + 0x84u) = MEM32(esi_2 + 8u);
			MEM32(g_esp + 0x88u) = MEM32(esi_2 + 0x14u);
			MEM32(g_esp + 0x8Cu) = MEM32(esi_2 + 0x20u);
			MEM32(g_esp + 0x90u) = 0u;
			MEM32(g_esp + 0x94u) = MEM32(esi_2 + 0x24u);
			MEM32(g_esp + 0x98u) = MEM32(esi_2 + 0x28u);
			MEM32(g_esp + 0x9Cu) = MEM32(esi_2 + 0x2Cu);
			MEM32(g_esp + 0xA0u) = 0x3F800000u;
			t1 = MEM32(esi_2 + 0xC8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp;
			ebp_2 = MEM32(esi_2 + 0xCCu);
			MEM32(g_esp + 0x18u) = ebp_2;
			MEM32(g_esp + 0x28u) = ebx_2;
			if ((int32_t)t1 <= (int32_t)ebx_2)
			{
				ecx = vcRenderStates(93);
				eax = 3u;
				vcVertexShaderInUse = 1u;
				g_esp = g_esp + 4u;
				if (ecx != 3u)
				{
					ecx = D3D__DirtyFlags | 0x2000u;
					vcRenderStates(93) = eax;
					D3D__DirtyFlags = ecx;
					D3D__RenderState(93) = eax;
				}
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x168u;
				g_esp = g_esp + 0xCu;
				return eax;
			}
			do
			{
				eax = MEM32(ebp_2);
				if (eax != ebx_2 && (MEM8(ebp_2 + 0xCu) & 4u) == 0u)
				{
					if (eax != vcObjectCacheHandle)
					{
						if ((eax & ~0xFFFFFFu) != 0u)
							MEM32(g_esp + 0x14u) = ebx_2;
						else
						{
							vcObjectCacheHandle = eax;
							eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
							vcObjectCacheData = eax;
							MEM32(g_esp + 0x14u) = eax;
						}
						edi_2 = MEM32(g_esp + 0x14u);
					}
					else
					{
						edi_2 = vcObjectCacheData;
						MEM32(g_esp + 0x14u) = edi_2;
					}
					ebx_2 = MEM32(edi_2 + 8u);
					ecx = 0u;
					edx = 0u;
					if ((int32_t)ebx_2 > 0)
					{
						esi_2 = edi_2 + 0x18u;
						do
						{
							if (FLOAT_AT(esi_2) < 0.0f || FLOAT_AT(esi_2) > FLOAT_AT(MEM32(g_esp + 0x180u) + 0x50u))
								break;
							ecx += MEM32(edi_2 + 4u);
							esi_2 += 4u;
							edx++;
						} while ((int32_t)edx < (int32_t)ebx_2);
						esi_2 = MEM32(g_esp + 0x10u);
					}
					if ((int32_t)ecx < (int32_t)MEM32(edi_2 + 0xCu))
					{
						eax = MEM32(ebp_2 + 8u);
						MEM32(g_esp + 0x54u) = MEM32(ebp_2 + 4u);
						MEM32(g_esp + 0x2Cu) = 0u;
						if ((int32_t)eax > 0)
						{
							ecx = (ecx * 3u) << 3;
							MEM32(g_esp + 0x24u) = ecx;
							MEM32(g_esp + 0x20u) = ebp_2 + 0x10u;
							do
							{
								if (MEM32(g_esp + 0x40u) == MEM32(MEM32(g_esp + 0x20u)))
								{
									ebp_2 = MEM32(edi_2 + 0x7Cu) + ecx;
									if ((MEM8(edi_2) & 1u) == 0u)
									{
										g_esp = g_esp - 4u;
										MEM32(g_esp) = MEM32(edi_2 + 0x60u);
										slot = MEM32(g_esp);
										VertexBufferSetStream(slot);
										ebx_2 = MEM32(edi_2 + 0x64u) + MEM32(ebp_2);
										g_esp = g_esp + 4u;
									}
									else
									{
										edx = MEM32(ebp_2);
										ebx_2 = MEM32(edi_2 + 0xB0u);
										eax = (edx * 3u) << 2;
										esi_2 = 0u;
										ecx = MEM32(MEM32(g_esp + 0x18u) + 0x130u) + eax;
										if (ebx_2 != 0u)
											esi_2 = ebx_2 + edx * 8u;
										ebx_2 = MEM32(edi_2 + 0xB4u);
										if (ebx_2 == 0u)
										{
											edx = MEM32(MEM32(g_esp + 0x18u) + 0x134u) + eax;
											eax = MEM32(ebp_2 + 0xCu);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = esi_2;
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
											VertexBufferFillPositionNormalUv(count, positions, normals, uvs, &eax, &ebx_2, &ebp_2, &esi_2, &edi_2);
											ebx_2 = eax;
											g_esp = g_esp + 0x10u;
										}
										else
										{
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ebx_2 + edx * 4u;
											edx = MEM32(ebp_2 + 0xCu);
											g_esp = g_esp - 4u;
											MEM32(g_esp) = esi_2;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = ecx;
											g_esp = g_esp - 4u;
											MEM32(g_esp) = edx;
											arg0 = MEM32(g_esp);
											arg1 = MEM32(g_esp + 4u);
											arg2 = MEM32(g_esp + 8u);
											arg3 = MEM32(g_esp + 0xCu);
											VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3, &eax, &ebx_2, &ebp_2, &esi_2, &edi_2);
											ebx_2 = eax;
											g_esp = g_esp + 0x10u;
										}
									}
									if ((MEM8(edi_2) & 1u) == 0u)
									{
										eax = MEM32(g_esp + 0x54u);
										esi_2 = MEM32(MEM32(g_esp + 0x10u) + 0xD0u);
										edx = g_esp + 0x68u;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = (eax << 6) + esi_2;
										edx = g_esp + 0xC0u;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										result = MEM32(g_esp);
										left = MEM32(g_esp + 4u);
										right = MEM32(g_esp + 8u);
										MatrixMultiply4x4(result, left, right);
										g_esp = g_esp + 0xCu;
									}
									else
									{
										x86_rep_movs32(g_esp + 0xB8u, g_esp + 0x68u, 0x10u);
										edi_2 = MEM32(g_esp + 0x14u);
									}
									esi_2 = MEM32(g_esp + 0x17Cu);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = esi_2 + 0x210u;
									ecx = g_esp + 0xBCu;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									edx = g_esp + 0x100u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									out = MEM32(g_esp);
									a = MEM32(g_esp + 4u);
									b = MEM32(g_esp + 8u);
									Matrix4x4MultiplyTransposed(out, a, b);
									g_esp = g_esp + 0xCu;
									edx = g_esp + 0xF8u;
									ecx = 0x60u;
									g_ecx = ecx;
									g_edx = edx;
									x86_call(D3DDevice_SetVertexShaderConstant4, 0x00140B64u, 0);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = esi_2 + 0x150u;
									eax = g_esp + 0xBCu;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									ecx = g_esp + 0x140u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									out = MEM32(g_esp);
									a = MEM32(g_esp + 4u);
									b = MEM32(g_esp + 8u);
									Matrix4x4MultiplyTransposed(out, a, b);
									esi_2 = 0xCu;
									g_esp = g_esp + 0xCu;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = 0xCu;
									edx = g_esp + 0x13Cu;
									ecx = 0x6Cu;
									g_ecx = ecx;
									g_edx = edx;
									x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00140B9Au, 0);
									g_esp = g_esp + 4u;
									edx = g_esp + 0x58u;
									ecx = 0x66u;
									MEM32(g_esp + 0x58u) = 0u;
									MEM32(g_esp + 0x5Cu) = 0x3F800000u;
									MEM32(g_esp + 0x60u) = 0x40000000u;
									MEM32(g_esp + 0x64u) = 0x3F000000u;
									g_ecx = ecx;
									g_edx = edx;
									x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140BC8u, 0);
									edx = g_esp + 0x30u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									MEM32(g_esp + 0x34u) = 0xBF800000u;
									MEM32(g_esp + 0x38u) = 0xBF800000u;
									MEM32(g_esp + 0x3Cu) = 0x3F800000u;
									MEM32(g_esp + 0xB8u) = 0u;
									vector = MEM32(g_esp);
									Vector3Normalize(vector);
									eax = g_esp + 0xBCu;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									ecx = g_esp + 0x38u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									edx = g_esp + 0xB4u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									out = MEM32(g_esp);
									vector_2 = MEM32(g_esp + 4u);
									matrix = MEM32(g_esp + 8u);
									Matrix4x4TransformVector(out, vector_2, matrix);
									eax = g_esp + 0x54u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									color = MEM32(g_esp);
									ColorGetObjectColor(color);
									edx = MEM32(MEM32(g_esp + 0x30u) + 0x30u);
									ecx = vcRenderTextureStageStates(15);
									eax = 0u;
									g_esp = g_esp + 0x14u;
									MEM32(g_esp + 0x50u) = edx;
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
									edx = g_esp + 0x44u;
									ecx = 0x64u;
									g_ecx = ecx;
									g_edx = edx;
									x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140C83u, 0);
									edx = g_esp + 0xA8u;
									ecx = 0x65u;
									g_ecx = ecx;
									g_edx = edx;
									x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140C94u, 0);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = 0u;
									slot = MEM32(g_esp);
									VertexShaderSelectSlot(edx, slot);
									g_esp = g_esp + 4u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ebx_2;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = 0u;
									x86_call(D3DDevice_SetIndices, 0x00140CA6u, 0);
									ecx = MEM32(ebp_2 + 0x10u);
									g_esp = g_esp + 8u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = MEM32(ebp_2 + 0x14u);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = 5u;
									x86_call(D3DDevice_DrawIndexedVertices, 0x00140CB5u, 0);
									g_esp = g_esp + 0xCu;
									if ((MEM8(MEM32(g_esp + 0x1Cu) + 0x38u) & 2u) == 0u && x87_round(FLOAT_AT(MEM32(g_esp + 0x17Cu) + 0x2B4u) * FLOAT_AT(MEM32(g_esp + 0x180u) + 0x50u)) < 3e+02)
									{
										edx = g_esp + 0x44u;
										ecx = 0x64u;
										MEM32(g_esp + 0x44u) = 0u;
										MEM32(g_esp + 0x48u) = 0u;
										MEM32(g_esp + 0x4Cu) = 0u;
										MEM32(g_esp + 0x50u) = 0x3F800000u;
										MEM32(g_esp + 0x30u) = 0x3D75C28Fu;
										MEM32(g_esp + 0x34u) = 0u;
										MEM32(g_esp + 0x38u) = 0u;
										MEM32(g_esp + 0x3Cu) = 0u;
										g_ecx = ecx;
										g_edx = edx;
										x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140D39u, 0);
										edx = g_esp + 0x30u;
										ecx = 0x65u;
										g_ecx = ecx;
										g_edx = edx;
										x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140D47u, 0);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = 1u;
										slot = MEM32(g_esp);
										VertexShaderSelectSlot(edx, slot);
										edx = vcRenderTextureStageStates(12);
										ebx_2 = vcRenderStates(147);
										eax = vcTextureStageStateStackTop + 1u;
										ecx = (eax * 3u) << 2;
										eax++;
										vcTextureStageStateStackTop = eax;
										MEM32(ecx + TextureStageStateStack_VA) = 0u;
										eax = (eax * 3u) << 2;
										MEM32(ecx + TextureStageSave_state_VA(TextureStageStateStack_VA)) = esi_2;
										MEM32(ecx + TextureStageSave_value_VA(TextureStageStateStack_VA)) = edx;
										ecx = vcRenderTextureStageStates(44);
										MEM32(eax + TextureStageStateStack_VA) = 1u;
										MEM32(eax + TextureStageSave_state_VA(TextureStageStateStack_VA)) = esi_2;
										esi_2 = vcRenderStates(57);
										MEM32(eax + TextureStageSave_value_VA(TextureStageStateStack_VA)) = ecx;
										eax = vcRenderStateStackTop + 1u;
										RenderStateSave_state(RenderStateStack(eax)) = 0x39u;
										RenderStateSave_value(RenderStateStack(eax)) = esi_2;
										eax++;
										RenderStateSave_state(RenderStateStack(eax)) = 0x93u;
										vcRenderStateStackTop = eax;
										RenderStateSave_value(RenderStateStack(eax)) = ebx_2;
										eax = 3u;
										g_esp = g_esp + 4u;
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
										if (esi_2 != 0x201u)
										{
											ecx = 0x40354u;
											vcRenderStates(57) = edx;
											g_ecx = ecx;
											g_edx = edx;
											x86_call(D3DDevice_SetRenderState_Simple, 0x00140E3Bu, 0);
										}
										eax = 0x900u;
										if (vcRenderStates(147) != 0x900u)
										{
											g_esp = g_esp - 4u;
											MEM32(g_esp) = eax;
											vcRenderStates(147) = eax;
											x86_call(D3DDevice_SetRenderState_CullMode, 0x00140E55u, 0);
											g_esp = g_esp + 4u;
										}
										eax = MEM32(ebp_2 + 0x10u);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = MEM32(ebp_2 + 0x14u);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = eax;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = 5u;
										x86_call(D3DDevice_DrawIndexedVertices, 0x00140E64u, 0);
										g_esp = g_esp + 0xCu;
										vcRenderRestoreStateStacks(&ignored, &ignored_2, &edi_2);
									}
									ebp_2 = MEM32(g_esp + 0x18u);
									esi_2 = MEM32(g_esp + 0x10u);
								}
								edx = MEM32(ebp_2 + 8u);
								ecx = MEM32(g_esp + 0x24u) + 0x18u;
								ebx_2 = MEM32(g_esp + 0x20u) + 0x24u;
								eax = MEM32(g_esp + 0x2Cu) + 1u;
								MEM32(g_esp + 0x2Cu) = eax;
								MEM32(g_esp + 0x24u) = ecx;
								MEM32(g_esp + 0x20u) = ebx_2;
							} while ((int32_t)eax < (int32_t)edx);
						}
					}
					ebx_2 = 0u;
				}
				ecx = MEM32(esi_2 + 0xC8u);
				ebp_2 += 0x138u;
				eax = MEM32(g_esp + 0x28u) + 1u;
				MEM32(g_esp + 0x28u) = eax;
				MEM32(g_esp + 0x18u) = ebp_2;
			} while ((int32_t)eax < (int32_t)ecx);
			ecx = vcRenderStates(93);
			eax = 3u;
			vcVertexShaderInUse = 1u;
			g_esp = g_esp + 4u;
			if (ecx != 3u)
			{
				ecx = D3D__DirtyFlags | 0x2000u;
				vcRenderStates(93) = eax;
				D3D__DirtyFlags = ecx;
				D3D__RenderState(93) = eax;
			}
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x168u;
			g_esp = g_esp + 0xCu;
			return eax;
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x168u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Walks the scene objects cached through vcObjectCacheHandle/vcObjectCacheData and, for each object's
   sub-object entries (count at +0xC8, array at +0xCC), builds an index buffer via
   VertexBufferFillPositionNormalUv or VertexBufferFillPositionColorUv and draws each sub-mesh with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
void SceneDrawIndexedGeometry(uint32_t handle)
{
	bool L_140FEC = false;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, base_vertex_index = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, left = 0, matrix = 0, normals = 0, out = 0, positions = 0, primitive_type = 0, result = 0, right = 0, rotation = 0, slot = 0, translation = 0, uvs = 0, vertex_count = 0;
	uint32_t stack = 0, stack_88 = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, stack_98 = 0, stack_9C = 0, stack_B0 = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x80u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			stack_9C = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
	out = g_esp;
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
				stack_B0 = g_esp;
				if ((MEM8(ebp) & 1u) == 0u)
				{
					left = (eax << 6) + MEM32(edi + 0xD0u);
					result = g_esp + 0x40u;
					right = stack_B0;
					MatrixMultiply4x4(result, left, right);
					matrix = g_esp + 0x40u;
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
								VertexBufferFillPositionNormalUv(count, positions, normals, uvs, &eax, &ebx, &ebp, &esi, &edi);
							}
							else
							{
								arg3 = edi + edx * 4u;
								arg2 = stack_98;
								arg1 = ecx;
								arg0 = MEM32(esi + 0xCu);
								VertexBufferFillPositionColorUv(arg0, arg1, arg2, arg3, &eax, &ebx, &ebp, &esi, &edi);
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
uint32_t vcBeamParticleSystemDraw(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t camera, uint32_t item)
{
	uint8_t ecx_2 = 0, edx_2 = 0;
	uint32_t camera_2 = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, slot = 0, start_out = 0, vector = 0, vertex_count = 0;
	uint8_t t18 = 0;
	uint32_t t1 = 0, t16 = 0, t17 = 0;
	double f0 = 0, f1 = 0, f2 = 0, ignored64 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = camera;
	MEM32(g_esp + 8u) = item;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	eax = MEM32(MEM32(ebp_2 + 0xCu) + 0x40u);
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0x234u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	ebx_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
	{
		if (eax == ebx_2 || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0x6Cu) = ebx_2;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0x6Cu) = eax;
		}
		esi_2 = MEM32(g_esp + 0x6Cu);
	}
	else
	{
		esi_2 = vcObjectCacheData;
		MEM32(g_esp + 0x6Cu) = esi_2;
	}
	t1 = MEM32(MEM32(esi_2 + 0x178u) + 0x48u);
	MEM32(g_esp + 0xA4u) = ebx_2;
	MEM32(g_esp + 0xACu) = ebx_2;
	if (t1 == ebx_2)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(esi_2 + 0x118u);
	MEM32(g_esp + 0xE4u) = eax;
	if (eax == ebx_2)
		MEM32(g_esp + 0xCCu) = 0u;
	else
	{
		MEM32(g_esp + 0x54u) = eax;
		f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0xCCu) = (float)x87_round(255.0 / f0);
	}
	eax = MEM32(esi_2 + 0x11Cu);
	MEM32(g_esp + 0xDCu) = eax;
	if (eax == ebx_2)
		MEM32(g_esp + 0xD0u) = 0u;
	else
	{
		MEM32(g_esp + 0x54u) = eax;
		f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0xD0u) = (float)x87_round(255.0 / f0);
	}
	edx = MEM32(esi_2 + 0x158u);
	ecx = MEM32(esi_2 + 0x15Cu);
	eax = edx * ecx;
	MEM32(g_esp + 0xD8u) = eax;
	if ((int32_t)eax <= 1)
	{
		MEM32(g_esp + 0xB0u) = 0x3F800000u;
		MEM32(g_esp + 0xB8u) = 0x3F800000u;
	}
	else
	{
		MEM32(g_esp + 0x54u) = edx;
		f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(g_esp + 0x54u) = ecx;
		MEMF(g_esp + 0xB0u) = (float)x87_round(1.0 / f0);
		f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0xB8u) = (float)x87_round(1.0 / f0);
	}
	eax = g_esp + 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = (MEM32(esi_2 + 0x174u) * 3u) << 2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	slot = MEM32(g_esp);
	vertex_count = MEM32(g_esp + 4u);
	start_out = MEM32(g_esp + 8u);
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	edi_2 = MEM32(MEM32(esi_2 + 0x178u) + 0x48u);
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0x70u) = eax;
	MEM32(g_esp + 0xB4u) = edi_2;
	if (edi_2 != ebx_2)
	{
		MEM32(g_esp + 0xE8u) = g_esp + 0x24u;
		edx = MEM32(ebp_2 + 8u);
		MEM32(g_esp + 0xFCu) = g_esp + 0x58u;
		MEM32(g_esp + 0xECu) = g_esp + 0x58u;
		MEM32(g_esp + 0xD4u) = edx + 0xCu;
		for (;;)
		{
			f0 = FLOAT_AT(edi_2 + 0x28u);
			f1 = (double)(int32_t)MEM32(edi_2 + 0x30u);
			MEM32(g_esp + 0x20u) = edi_2 + 4u;
			f1 = x87_round(1.0 - x87_round(f1 / (double)(int32_t)MEM32(edi_2 + 0x2Cu)));
			f2 = x87_round(x87_round(x87_round(f1 * FLOAT_AT(esi_2 + 0x164u)) * f0) + x87_round(x87_round(1.0 - f1) * f0));
			MEMF(g_esp + 0x94u) = (float)f2;
			MEMF(g_esp + 0x78u) = (float)f2;
			ebx_2 = MEM32(g_esp + 0x20u);
			ecx = MEM32(ebp_2 + 8u);
			eax = MEM32(g_esp + 0xFCu);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			MEM32(g_esp + 0x20u) = MEM32(g_esp + 0xD4u);
			eax = MEM32(g_esp + 0xE8u);
			ebx_2 = MEM32(g_esp + 0x20u);
			ecx = MEM32(g_esp + 0xECu);
			t3 = x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx + 8u));
			t4 = x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx))));
			t5 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
			t6 = x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			if ((MEM8(esi_2 + 0xECu) & 2u) == 0u)
			{
				if (FLOAT_AT(g_esp + 0x2Cu) < FLOAT_AT(edx + 0x2ACu))
				{
					edi_2 = MEM32(edi_2 + 0x48u);
					MEM32(g_esp + 0xB4u) = edi_2;
					if (edi_2 == 0u)
						break;
					edi_2 = MEM32(g_esp + 0xB4u);
					continue;
				}
			}
			else
			{
				MEM32(g_esp + 0x34u) = edi_2 + 0x10u;
				MEM32(g_esp + 0x20u) = g_esp + 0x58u;
				ebx_2 = MEM32(g_esp + 0x34u);
				ecx = MEM32(ebp_2 + 8u);
				eax = MEM32(g_esp + 0x20u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t7 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				eax = MEM32(g_esp + 0xD4u);
				MEM32(g_esp + 0x20u) = g_esp + 0x58u;
				MEM32(g_esp + 0x34u) = eax;
				MEM32(g_esp + 0x74u) = g_esp + 0x3Cu;
				eax = MEM32(g_esp + 0x74u);
				ebx_2 = MEM32(g_esp + 0x34u);
				ecx = MEM32(g_esp + 0x20u);
				t8 = x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx + 8u));
				t9 = x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx))));
				t10 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
				t11 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t11;
				if (FLOAT_AT(g_esp + 0x2Cu) < FLOAT_AT(edx + 0x2ACu) && FLOAT_AT(g_esp + 0x44u) < FLOAT_AT(edx + 0x2ACu))
				{
					edi_2 = MEM32(edi_2 + 0x48u);
					MEM32(g_esp + 0xB4u) = edi_2;
					if (edi_2 == 0u)
						break;
					edi_2 = MEM32(g_esp + 0xB4u);
					continue;
				}
				if (FLOAT_AT(g_esp + 0x2Cu) < FLOAT_AT(edx + 0x2ACu) || FLOAT_AT(g_esp + 0x44u) < FLOAT_AT(edx + 0x2ACu))
				{
					f0 = x87_round(FLOAT_AT(edx + 0x2ACu) - FLOAT_AT(g_esp + 0x2Cu));
					MEM32(g_esp + 0x34u) = g_esp + 0x24u;
					f1 = x87_round(FLOAT_AT(g_esp + 0x44u) - FLOAT_AT(g_esp + 0x2Cu));
					MEM32(g_esp + 0x78u) = g_esp + 0x3Cu;
					MEM32(g_esp + 0x20u) = g_esp + 0xF0u;
					MEMF(g_esp + 0x74u) = (float)x87_round(f0 / f1);
					ebx_2 = MEM32(g_esp + 0x78u);
					ecx = MEM32(g_esp + 0x34u);
					eax = MEM32(g_esp + 0x20u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t12 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t12;
					MEM32(g_esp + 0x78u) = g_esp + 0xF0u;
					MEM32(g_esp + 0x34u) = g_esp + 0x24u;
					MEM32(g_esp + 0x20u) = g_esp + 0x48u;
					ebx_2 = MEM32(g_esp + 0x78u);
					ecx = MEM32(g_esp + 0x34u);
					eax = MEM32(g_esp + 0x20u);
					t13 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x74u));
					t14 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x74u)) + FLOAT_AT(ecx));
					t15 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x74u)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t13 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t14;
					MEMF(eax + 4u) = (float)t15;
					MEMF(g_esp + 0x50u) = (float)x87_round(FLOAT_AT(edx + 0x2ACu) + 0.01f);
					MEMF(g_esp + 0x78u) = (float)x87_round(FLOAT_AT(g_esp + 0x94u) * 1.75);
				}
				else if (!(FLOAT_AT(g_esp + 0x2Cu) < FLOAT_AT(g_esp + 0x44u)))
				{
					eax = MEM32(g_esp + 0x40u);
					ecx = MEM32(g_esp + 0x44u);
					MEM32(g_esp + 0x48u) = MEM32(g_esp + 0x3Cu);
					MEM32(g_esp + 0x4Cu) = eax;
					MEM32(g_esp + 0x50u) = ecx;
				}
				else
				{
					eax = MEM32(g_esp + 0x28u);
					ecx = MEM32(g_esp + 0x2Cu);
					MEM32(g_esp + 0x48u) = MEM32(g_esp + 0x24u);
					MEM32(g_esp + 0x4Cu) = eax;
					MEM32(g_esp + 0x50u) = ecx;
				}
				if (!(FLOAT_AT(g_esp + 0x2Cu) > FLOAT_AT(g_esp + 0x44u)))
				{
					eax = MEM32(g_esp + 0x40u);
					ecx = MEM32(g_esp + 0x44u);
					MEM32(g_esp + 0xBCu) = MEM32(g_esp + 0x3Cu);
					MEM32(g_esp + 0xC0u) = eax;
					MEM32(g_esp + 0xC4u) = ecx;
				}
				else
				{
					eax = MEM32(g_esp + 0x28u);
					ecx = MEM32(g_esp + 0x2Cu);
					MEM32(g_esp + 0xBCu) = MEM32(g_esp + 0x24u);
					MEM32(g_esp + 0xC0u) = eax;
					MEM32(g_esp + 0xC4u) = ecx;
				}
			}
			ebx_2 = MEM32(g_esp + 0xD8u);
			if ((int32_t)ebx_2 <= 1)
			{
				MEM32(g_esp + 0x68u) = 0u;
				MEM32(g_esp + 0x64u) = 0u;
			}
			else
			{
				eax = x87_ftol(x87_round(x87_round(1.0 - x87_round((double)(int32_t)MEM32(edi_2 + 0x30u) / (double)(int32_t)MEM32(edi_2 + 0x2Cu))) * (double)(int32_t)MEM32(g_esp + 0xD8u)));
				if (eax == ebx_2)
					eax = ebx_2 - 1u;
				esi_2 = MEM32(esi_2 + 0x158u);
				t16 = x86_urem64(0u, eax, esi_2);
				eax = x86_udiv64(0u, eax, esi_2);
				edx = t16;
				MEM32(g_esp + 0x54u) = edx;
				f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
				if ((int32_t)edx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				f0 = x87_round(f0 * FLOAT_AT(g_esp + 0xB0u));
				MEM32(g_esp + 0x54u) = eax;
				MEMF(g_esp + 0x68u) = (float)f0;
				f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
				if ((int32_t)eax < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				MEMF(g_esp + 0x64u) = (float)x87_round(f0 * FLOAT_AT(g_esp + 0xB8u));
			}
			eax = MEM32(edi_2 + 0x30u);
			ecx = MEM32(g_esp + 0xE4u);
			if (ecx <= eax)
			{
				ecx = MEM32(edi_2 + 0x2Cu) - eax;
				t17 = MEM32(g_esp + 0xDCu);
				MEM32(g_esp + 0x20u) = ecx;
				if (t17 <= ecx)
					eax = MEM32(edi_2 + 0x34u) | 0xFF000000u;
				else
					eax = (x87_ftol(x87_round((double)(int32_t)MEM32(g_esp + 0x20u) * FLOAT_AT(g_esp + 0xD0u))) << 24) | MEM32(edi_2 + 0x34u);
				MEM32(g_esp + 0x74u) = eax;
				esi_2 = eax;
			}
			else
			{
				ecx -= eax;
				MEM32(g_esp + 0x54u) = ecx;
				f0 = (double)(int32_t)MEM32(g_esp + 0x54u);
				if ((int32_t)ecx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				esi_2 = (x87_ftol(x87_round(255.0 - x87_round(f0 * FLOAT_AT(g_esp + 0xCCu)))) << 24) | MEM32(edi_2 + 0x34u);
				MEM32(g_esp + 0x74u) = esi_2;
			}
			t18 = MEM8(MEM32(g_esp + 0x6Cu) + 0xECu) & 2u;
			MEM32(g_esp + 0xA8u) = g_esp + 0x100u;
			if (t18 == 0u)
			{
				eax = MEM32(g_esp + 0x2Cu);
				f0 = x87_round(FLOAT_AT(g_esp + 0x94u) * FLOAT_AT(edi_2 + 0x38u));
				edx = MEM32(g_esp + 0x64u);
				f1 = x87_round(FLOAT_AT(g_esp + 0x94u) * FLOAT_AT(edi_2 + 0x3Cu));
				MEM32(g_esp + 0x110u) = MEM32(g_esp + 0x68u);
				MEM32(g_esp + 0x114u) = edx;
				MEMF(g_esp + 0x20u) = (float)f1;
				f1 = FLOAT_AT(g_esp + 0x24u);
				MEM32(g_esp + 0x108u) = eax;
				MEM32(g_esp + 0x120u) = eax;
				MEM32(g_esp + 0x12Cu) = edx;
				ecx = MEM32(g_esp + 0x68u);
				MEMF(g_esp + 0x100u) = (float)x87_round(f1 + f0);
				MEM32(g_esp + 0x138u) = eax;
				f1 = FLOAT_AT(g_esp + 0x20u);
				MEM32(g_esp + 0x150u) = eax;
				f1 = x87_round(f1 + FLOAT_AT(g_esp + 0x28u));
				MEM32(g_esp + 0x10Cu) = esi_2;
				MEMF(g_esp + 0x104u) = (float)f1;
				MEM32(g_esp + 0x124u) = esi_2;
				f1 = FLOAT_AT(g_esp + 0x20u);
				MEM32(g_esp + 0x13Cu) = esi_2;
				f1 = x87_round(f1 + FLOAT_AT(g_esp + 0x24u));
				MEM32(g_esp + 0x154u) = esi_2;
				MEM32(g_esp + 0x158u) = ecx;
				MEM32(g_esp + 0x30u) = 0x60u;
				MEMF(g_esp + 0x118u) = (float)f1;
				MEM32(g_esp + 0x54u) = g_esp + 0x100u;
				MEMF(g_esp + 0x11Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) - f0);
				f1 = x87_round(FLOAT_AT(g_esp + 0x68u) + FLOAT_AT(g_esp + 0xB0u));
				MEMF(g_esp + 0x128u) = (float)f1;
				MEMF(g_esp + 0x130u) = (float)x87_round(FLOAT_AT(g_esp + 0x24u) - f0);
				MEMF(g_esp + 0x134u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) - FLOAT_AT(g_esp + 0x20u));
				MEMF(g_esp + 0x140u) = (float)f1;
				f1 = x87_round(FLOAT_AT(g_esp + 0x64u) + FLOAT_AT(g_esp + 0xB8u));
				MEMF(g_esp + 0x144u) = (float)f1;
				MEMF(g_esp + 0x148u) = (float)x87_round(FLOAT_AT(g_esp + 0x24u) - FLOAT_AT(g_esp + 0x20u));
				t19 = f1;
				MEMF(g_esp + 0x14Cu) = (float)x87_round(f0 + FLOAT_AT(g_esp + 0x28u));
				MEMF(g_esp + 0x15Cu) = (float)t19;
				x86_rep_movs32(MEM32(g_esp + 0x70u), MEM32(g_esp + 0x54u), MEM32(g_esp + 0x30u) >> 2);
				ecx = MEM32(g_esp + 0xA4u) + 2u;
				eax = MEM32(g_esp + 0xACu) + 4u;
				edx = MEM32(g_esp + 0x70u) + 0x60u;
				MEM32(g_esp + 0x70u) = edx;
				MEM32(g_esp + 0xA4u) = ecx;
				MEM32(g_esp + 0xACu) = eax;
			}
			else
			{
				MEM32(g_esp + 0xC8u) = 0u;
				MEM32(g_esp + 0x34u) = g_esp + 0x24u;
				MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
				MEM32(g_esp + 0x20u) = g_esp + 0x7Cu;
				ebx_2 = MEM32(g_esp + 0x38u);
				ecx = MEM32(g_esp + 0x34u);
				eax = MEM32(g_esp + 0x20u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t20 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t20;
				ecx = g_esp + 0x7Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				vector = MEM32(g_esp);
				VectorNormalize(ecx, vector, &ignored, &ebx_2, &ebp_2, &ignored64);
				edx = g_esp + 0x28u;
				eax = g_esp + 0x80u;
				g_esp = g_esp + 4u;
				MEM32(g_esp + 0x38u) = edx;
				MEM32(g_esp + 0x20u) = eax;
				ebx_2 = MEM32(g_esp + 0x20u);
				ecx = MEM32(g_esp + 0x38u);
				t21 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
				MEMF(g_esp + 0xE0u) = (float)x87_round(t21 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				MEMF(g_esp + 0x38u) = (float)-FLOAT_AT(g_esp + 0xE0u);
				MEM32(g_esp + 0x30u) = g_esp + 0x7Cu;
				MEM32(g_esp + 0x34u) = g_esp + 0x24u;
				MEM32(g_esp + 0x20u) = g_esp + 0x88u;
				ebx_2 = MEM32(g_esp + 0x30u);
				ecx = MEM32(g_esp + 0x34u);
				eax = MEM32(g_esp + 0x20u);
				t22 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x38u));
				t23 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x38u)) + FLOAT_AT(ecx));
				t24 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x38u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(t22 + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t23;
				MEMF(eax + 4u) = (float)t24;
				ecx = g_esp + 0x88u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				vector = MEM32(g_esp);
				VectorNormalize(ecx, vector, &ignored, &ebx_2, &ebp_2, &ignored64);
				edx = g_esp + 0x8Cu;
				eax = g_esp + 0x8Cu;
				g_esp = g_esp + 4u;
				MEM32(g_esp + 0x38u) = edx;
				MEM32(g_esp + 0x30u) = eax;
				ebx_2 = MEM32(g_esp + 0x38u);
				eax = MEM32(g_esp + 0x30u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x94u));
				t25 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x94u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x94u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t25;
				MEM32(g_esp + 0x38u) = g_esp + 0x88u;
				MEM32(g_esp + 0x20u) = g_esp + 0x7Cu;
				MEM32(g_esp + 0x30u) = g_esp + 0x98u;
				ebx_2 = MEM32(g_esp + 0x20u);
				ecx = MEM32(g_esp + 0x38u);
				eax = MEM32(g_esp + 0x30u);
				f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
				f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
				MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax) = (float)f0;
				edx_2 = 0x80u;
				if ((0x80u & MEM8(MEM32(g_esp + 0x6Cu) + 0xECu)) != 0u)
					MEMF(g_esp + 0xC8u) = (float)x87_round(FLOAT_AT(g_esp + 0xB0u) * 0.5);
				MEM32(g_esp + 0x30u) = g_esp + 0x98u;
				MEM32(g_esp + 0x38u) = g_esp + 0x24u;
				ebx_2 = MEM32(g_esp + 0x38u);
				ecx = MEM32(g_esp + 0x30u);
				eax = MEM32(g_esp + 0xA8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t26 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t26;
				f0 = x87_round(FLOAT_AT(g_esp + 0xC8u) + FLOAT_AT(g_esp + 0x68u));
				MEM32(g_esp + 0x114u) = MEM32(g_esp + 0x64u);
				MEM32(g_esp + 0xA8u) = g_esp + 0x118u;
				MEMF(g_esp + 0x54u) = (float)f0;
				MEMF(g_esp + 0x110u) = (float)f0;
				MEM32(g_esp + 0x10Cu) = esi_2;
				MEM32(g_esp + 0x30u) = g_esp + 0x98u;
				MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
				ebx_2 = MEM32(g_esp + 0x38u);
				ecx = MEM32(g_esp + 0x30u);
				eax = MEM32(g_esp + 0xA8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t27 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t27;
				f0 = x87_round(FLOAT_AT(g_esp + 0x68u) + FLOAT_AT(g_esp + 0xB0u));
				MEM32(g_esp + 0x12Cu) = MEM32(g_esp + 0x64u);
				MEMF(g_esp + 0x34u) = (float)f0;
				MEM32(g_esp + 0xA8u) = g_esp + 0x130u;
				f0 = x87_round(f0 - FLOAT_AT(g_esp + 0xC8u));
				MEM32(g_esp + 0x124u) = esi_2;
				MEMF(g_esp + 0x20u) = (float)f0;
				MEM32(g_esp + 0x30u) = g_esp + 0x98u;
				MEMF(g_esp + 0x128u) = (float)f0;
				MEM32(g_esp + 0x38u) = g_esp + 0x3Cu;
				ebx_2 = MEM32(g_esp + 0x38u);
				ecx = MEM32(g_esp + 0x30u);
				eax = MEM32(g_esp + 0xA8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t28 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t28;
				f0 = x87_round(FLOAT_AT(g_esp + 0x64u) + FLOAT_AT(g_esp + 0xB8u));
				MEM32(g_esp + 0x140u) = MEM32(g_esp + 0x20u);
				MEM32(g_esp + 0xA8u) = g_esp + 0x148u;
				MEMF(g_esp + 0x20u) = (float)f0;
				MEMF(g_esp + 0x144u) = (float)f0;
				MEM32(g_esp + 0x13Cu) = esi_2;
				MEM32(g_esp + 0x30u) = g_esp + 0x98u;
				MEM32(g_esp + 0x38u) = g_esp + 0x24u;
				ebx_2 = MEM32(g_esp + 0x38u);
				ecx = MEM32(g_esp + 0x30u);
				eax = MEM32(g_esp + 0xA8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t29 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t29;
				ecx = MEM32(g_esp + 0x20u);
				MEM32(g_esp + 0x158u) = MEM32(g_esp + 0x54u);
				MEM32(g_esp + 0x15Cu) = ecx;
				MEM32(g_esp + 0x154u) = esi_2;
				MEM32(g_esp + 0x30u) = 0x60u;
				MEM32(g_esp + 0x54u) = g_esp + 0x100u;
				x86_rep_movs32(MEM32(g_esp + 0x70u), MEM32(g_esp + 0x54u), MEM32(g_esp + 0x30u) >> 2);
				edi_2 = MEM32(g_esp + 0xA4u);
				esi_2 = MEM32(g_esp + 0xACu);
				ecx_2 = MEM8(MEM32(g_esp + 0x6Cu) + 0xECu);
				MEM32(g_esp + 0x70u) = MEM32(g_esp + 0x70u) + 0x60u;
				ebx_2 = 4u;
				MEM32(g_esp + 0xA4u) = edi_2 + 2u;
				MEM32(g_esp + 0xACu) = esi_2 + 4u;
				if ((edx_2 & ecx_2) != 0u)
				{
					f0 = x87_round(FLOAT_AT(g_esp + 0x48u) + FLOAT_AT(g_esp + 0x78u));
					edx = MEM32(g_esp + 0x68u);
					eax = MEM32(g_esp + 0x74u);
					MEM32(g_esp + 0x168u) = MEM32(g_esp + 0x50u);
					MEMF(g_esp + 0x160u) = (float)f0;
					ecx = MEM32(g_esp + 0x64u);
					f1 = FLOAT_AT(g_esp + 0x4Cu);
					MEM32(g_esp + 0x170u) = edx;
					f1 = x87_round(f1 + FLOAT_AT(g_esp + 0x78u));
					edx = MEM32(g_esp + 0x50u);
					MEM32(g_esp + 0x174u) = ecx;
					ecx = MEM32(g_esp + 0x34u);
					MEMF(g_esp + 0x164u) = (float)f1;
					MEM32(g_esp + 0x180u) = edx;
					t30 = f1;
					edx = MEM32(g_esp + 0x64u);
					MEMF(g_esp + 0x178u) = (float)f0;
					MEM32(g_esp + 0x188u) = ecx;
					ecx = MEM32(g_esp + 0x50u);
					f1 = x87_round(FLOAT_AT(g_esp + 0x4Cu) - FLOAT_AT(g_esp + 0x78u));
					MEM32(g_esp + 0x18Cu) = edx;
					edx = MEM32(g_esp + 0x34u);
					MEM32(g_esp + 0x198u) = ecx;
					MEMF(g_esp + 0x17Cu) = (float)f1;
					ecx = MEM32(g_esp + 0x20u);
					f2 = FLOAT_AT(g_esp + 0x48u);
					MEM32(g_esp + 0x1A0u) = edx;
					f2 = x87_round(f2 - FLOAT_AT(g_esp + 0x78u));
					edx = MEM32(g_esp + 0x50u);
					MEM32(g_esp + 0x1A4u) = ecx;
					ecx = MEM32(g_esp + 0x68u);
					MEMF(g_esp + 0x190u) = (float)f2;
					MEM32(g_esp + 0x1B0u) = edx;
					edx = MEM32(g_esp + 0x20u);
					t31 = f2;
					MEMF(g_esp + 0x194u) = (float)f1;
					MEM32(g_esp + 0x1B8u) = ecx;
					ecx = MEM32(g_esp + 0xC4u);
					MEMF(g_esp + 0x1A8u) = (float)t31;
					MEM32(g_esp + 0x1BCu) = edx;
					edx = MEM32(g_esp + 0x68u);
					MEMF(g_esp + 0x1ACu) = (float)t30;
					MEM32(g_esp + 0x1C8u) = ecx;
					ecx = MEM32(g_esp + 0x64u);
					f0 = x87_round(FLOAT_AT(g_esp + 0xBCu) + FLOAT_AT(g_esp + 0x94u));
					MEM32(g_esp + 0x1D0u) = edx;
					edx = MEM32(g_esp + 0xC4u);
					MEM32(g_esp + 0x1D4u) = ecx;
					ecx = MEM32(g_esp + 0x34u);
					MEMF(g_esp + 0x1C0u) = (float)f0;
					f1 = FLOAT_AT(g_esp + 0xC0u);
					MEM32(g_esp + 0x1E0u) = edx;
					f1 = x87_round(f1 + FLOAT_AT(g_esp + 0x94u));
					edx = MEM32(g_esp + 0x64u);
					MEM32(g_esp + 0x1E8u) = ecx;
					ecx = MEM32(g_esp + 0xC4u);
					MEMF(g_esp + 0x1C4u) = (float)f1;
					MEM32(g_esp + 0x1ECu) = edx;
					edx = MEM32(g_esp + 0x34u);
					t32 = f1;
					MEMF(g_esp + 0x1D8u) = (float)f0;
					MEM32(g_esp + 0x16Cu) = eax;
					f1 = FLOAT_AT(g_esp + 0xC0u);
					MEM32(g_esp + 0x184u) = eax;
					f1 = x87_round(f1 - FLOAT_AT(g_esp + 0x94u));
					MEM32(g_esp + 0x19Cu) = eax;
					MEM32(g_esp + 0x1B4u) = eax;
					MEM32(g_esp + 0x1CCu) = eax;
					MEMF(g_esp + 0x1DCu) = (float)f1;
					MEM32(g_esp + 0x1E4u) = eax;
					f2 = FLOAT_AT(g_esp + 0xBCu);
					MEM32(g_esp + 0x1F8u) = ecx;
					f2 = x87_round(f2 - FLOAT_AT(g_esp + 0x94u));
					MEM32(g_esp + 0x1FCu) = eax;
					MEMF(g_esp + 0x1F0u) = (float)f2;
					t33 = f2;
					MEMF(g_esp + 0x1F4u) = (float)f1;
					ecx = MEM32(g_esp + 0x20u);
					MEMF(g_esp + 0x208u) = (float)t33;
					MEM32(g_esp + 0x200u) = edx;
					edx = MEM32(g_esp + 0xC4u);
					MEMF(g_esp + 0x20Cu) = (float)t32;
					MEM32(g_esp + 0x214u) = eax;
					eax = MEM32(g_esp + 0x68u);
					MEM32(g_esp + 0x210u) = edx;
					MEM32(g_esp + 0x218u) = eax;
					MEM32(g_esp + 0x204u) = ecx;
					MEM32(g_esp + 0x21Cu) = ecx;
					MEM32(g_esp + 0x30u) = 0xC0u;
					MEM32(g_esp + 0x54u) = g_esp + 0x160u;
					x86_rep_movs32(MEM32(g_esp + 0x70u), MEM32(g_esp + 0x54u), MEM32(g_esp + 0x30u) >> 2);
					ecx = MEM32(g_esp + 0xA4u) + ebx_2;
					eax = MEM32(g_esp + 0xACu) + 8u;
					edx = MEM32(g_esp + 0x70u) + 0xC0u;
					MEM32(g_esp + 0x70u) = edx;
					MEM32(g_esp + 0xA4u) = ecx;
					MEM32(g_esp + 0xACu) = eax;
				}
			}
			edi_2 = MEM32(g_esp + 0xB4u);
			esi_2 = MEM32(g_esp + 0x6Cu);
			edx = MEM32(ebp_2 + 8u);
			edi_2 = MEM32(edi_2 + 0x48u);
			MEM32(g_esp + 0xB4u) = edi_2;
			if (edi_2 == 0u)
				break;
			edi_2 = MEM32(g_esp + 0xB4u);
		}
		ebx_2 = 0u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	DoNothing();
	eax = MEM32(g_esp + 0xA8u);
	g_esp = g_esp + 4u;
	if ((int32_t)eax <= (int32_t)ebx_2)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	edi_2 = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	esi_2 += 0xC8u;
	MEM32(g_esp) = esi_2;
	material = MEM32(g_esp);
	camera_2 = MEM32(g_esp + 4u);
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2, &ebx_2, &ebp_2, &esi_2, &edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	lights = MEM32(g_esp);
	more_lights = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	LightEnableFromObjectLists(lights, more_lights, count);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	matrix = MEM32(g_esp);
	TransformSetOrDefault(matrix);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	matrix = MEM32(g_esp);
	WorldTransformSet(matrix);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	slot = MEM32(g_esp);
	VertexBufferSetStream(slot);
	g_esp = g_esp + 0x20u;
	if (vcRenderStates(147) != ebx_2)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		vcRenderStates(147) = ebx_2;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00144F8Du, 0);
		g_esp = g_esp + 4u;
	}
	eax = MEM32(g_esp + 0xACu);
	ecx = MEM32(g_esp + 0x1Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	x86_call(D3DDevice_DrawVertices, 0x00144FA1u, 0);
	eax = 0x901u;
	g_esp = g_esp + 0xCu;
	if (vcRenderStates(147) != 0x901u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00144FBBu, 0);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x150u;
	matrix = MEM32(g_esp);
	eax = WorldTransformSet(matrix);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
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
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	LightingRenderStatesReset(ARG32(0), &eax_out, &ecx_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	LineVerticesDrawTransformed(ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ecx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void LineListDrawTransformed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LineListDrawTransformed(g_ebp, ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void IndexedLineListDrawTransformed_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	IndexedLineListDrawTransformed(ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ecx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	DrawLineVertices(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void DrawLineList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DrawLineList(g_ecx, g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DrawIndexedLineList_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	DrawIndexedLineList(ARG32(0), ARG32(1), &eax_out, &ecx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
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
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	RenderTextureStageStatesSet(ARG32(0), ARG32(1), ARG32(2), &ecx_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void RenderMaterialBind_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	RenderMaterialBind(ARG32(0), ARG32(1), &eax_out, &ecx_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	VertexArrayCopyToPositionColorUv(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), &esi_out, &edi_out);
	g_esi = esi_out;
	g_edi = edi_out;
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
	g_eax = vcRenderBuffersInit(g_edx, g_esi, g_edi);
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	VertexBufferFillPositionColorUv(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void VertexBufferFillPositionNormalUv_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	VertexBufferFillPositionNormalUv(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	g_eax = RenderCachedObjectGeometry(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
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
	g_eax = vcBeamParticleSystemDraw(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
