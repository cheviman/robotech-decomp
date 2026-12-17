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
	uint32_t dword_count = 0, push_data = 0;

	dword_count = (int32_t)(vertex_count * vertex_size) >> 2;
	push_data = x86_call(D3DDevice_BeginPush_4, 0x0010CF46u, 1, dword_count + 5u);
	MEM32(push_data + 8u) = (dword_count << 18) + 0x40001818u;
	MEM32(push_data) = 0x417FCu;
	MEM32(push_data + 4u) = primitive_type;
	push_data += 0xCu;
	return push_data;
}

/* One sentence: ends the push buffer started by D3DBeginPushBlock by writing the 0x417FC command and a
   zero, then calls D3DDevice_EndPush. */
uint32_t D3DEndPushBlock(uint32_t push_pointer)
{
	uint32_t eax = 0, push_pointer_2 = 0;

	push_pointer_2 = push_pointer;
	MEM32(push_pointer_2) = 0x417FCu;
	MEM32(push_pointer_2 + 4u) = 0u;
	x86_call(D3DDevice_EndPush, 0x0010CF8Au, 1, push_pointer_2 + 8u);
	eax = g_eax;
	return eax;
}

/* Empties the two object lists of a screen's scene before a frame is rendered: zeroes their counts
   (+0x2D0 and +0x2D4) and notes vcGameTime at +0x2B8. GameFrameProcess, GameFrameRender,
   LoadingScreenRender and PlayerViewRender call it, then CameraSortDrawLists. */
void ObjectListsReset(uint32_t camera)
{
	uint32_t camera_2 = 0, first_list_count_ptr = 0;

	camera_2 = camera;
	first_list_count_ptr = camera_2 + 0x2D0u;
	MEM32(first_list_count_ptr) = 0u;
	MEM32(first_list_count_ptr + 4u) = 0u;
	Camera_time(camera_2) = vcGameTime;
}

/* grows the per-index array at arg0+arg1*4 (count at 0x2D0, capacity at 0x2D8, data at 0x2E0, pointer
   array at 0x2E8) with crt_calloc/crt_free and returns the new 0x5C-byte, zeroed element. */
uint32_t ArrayAppendSlot(uint32_t edx, uint32_t camera, uint32_t list_index)
{
	uint8_t size_low_byte = 0;
	uint32_t camera_2 = 0, capacity = 0, list_index_2 = 0, new_capacity = 0, new_records = 0, new_records_2 = 0, new_sorted = 0, old_records = 0, old_sorted = 0, records = 0, records_size = 0, slot = 0;
	uint32_t slot_2 = 0, new_sorted_2 = 0, stack = 0;

	camera_2 = camera;
	list_index_2 = list_index;
	slot = MEM32(camera_2 + list_index_2 * 4u + 0x2D0u);
	capacity = MEM32(camera_2 + list_index_2 * 4u + 0x2D8u);
	slot_2 = slot;
	if (slot != capacity)
	{
		records = MEM32(camera_2 + list_index_2 * 4u + 0x2E0u);
		MEM32(camera_2 + list_index_2 * 4u + 0x2D0u) = MEM32(camera_2 + list_index_2 * 4u + 0x2D0u) + 1u;
		slot = slot * 0x5Cu + records;
		return slot;
	}
	if (capacity == 0u)
	{
		stack = 0x400u;
		new_capacity = 0x400u;
	}
	else
	{
		new_capacity = capacity * 2u;
		stack = new_capacity;
	}
	g_edx = edx;
	x86_call(crt_calloc, 0x00112F5Au, 2, new_capacity, 0x5Cu);
	new_records = g_eax;
	edx = g_edx;
	new_records_2 = new_records;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112F68u, 2, new_capacity, 4u);
	new_sorted = g_eax;
	edx = g_edx;
	old_records = MEM32(camera_2 + list_index_2 * 4u + 0x2E0u);
	records_size = MEM32(camera_2 + list_index_2 * 4u + 0x2D8u) * 0x5Cu;
	new_sorted_2 = new_sorted;
	size_low_byte = (uint8_t)records_size;
	records_size = records_size >> 2;
	x86_rep_movs32(new_records_2, old_records, records_size);
	x86_rep_movs8(new_records_2 + records_size * 4u, old_records + records_size * 4u, size_low_byte & 3u);
	g_edx = edx;
	x86_call(crt_free, 0x00112F98u, 1, MEM32(camera_2 + list_index_2 * 4u + 0x2E0u));
	old_sorted = MEM32(camera_2 + list_index_2 * 4u + 0x2E8u);
	g_edx = old_sorted;
	x86_call(crt_free, 0x00112FA5u, 1, old_sorted);
	MEM32(camera_2 + list_index_2 * 4u + 0x2E0u) = new_records_2;
	slot = slot_2;
	MEM32(camera_2 + list_index_2 * 4u + 0x2E8u) = new_sorted_2;
	MEM32(camera_2 + list_index_2 * 4u + 0x2D8u) = stack;
	records = MEM32(camera_2 + list_index_2 * 4u + 0x2E0u);
	MEM32(camera_2 + list_index_2 * 4u + 0x2D0u) = MEM32(camera_2 + list_index_2 * 4u + 0x2D0u) + 1u;
	slot = slot * 0x5Cu + records;
	return slot;
}

/* Sets the screen time to vcGameTime, sets the viewport with vcScreenSetViewport, calls ViewTransformSet
   and WorldTransformSet, and returns the fields at +0x2AC and +0x2A4. */
void ScreenUpdate(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t camera_2 = 0;

	camera_2 = camera;
	Camera_time(camera_2) = vcGameTime;
	vcScreenSetViewport(camera_2 + 0x2C0u);
	ViewTransformSet(camera_2 + 0x1D0u);
	DoNothing();
	WorldTransformSet(camera_2 + 0x150u);
	*p_eax = Camera_near_plane_BITS(camera_2);
	*p_ecx = Camera_half_height_BITS(camera_2);
	DoNothing();
}

/* stores vcGameTime into arg0+0x2B8, calls ScreenUpdate, and returns RenderStatesApplyCached. */
uint32_t ScreenFrameUpdate(uint32_t camera)
{
	uint32_t camera_2 = 0, ignored = 0, ignored_2 = 0;

	camera_2 = camera;
	Camera_time(camera_2) = vcGameTime;
	ScreenUpdate(camera_2, &ignored, &ignored_2);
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
void LightingRenderStatesReset(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t camera_2 = 0, ignored = 0, ignored_2 = 0;

	camera_2 = camera;
	RenderMaterialBind(0u, camera_2, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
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
	uint32_t rotation_2 = 0, translation_2 = 0;
	uint32_t line_end_2 = 0, line_start_2 = 0;

	line_start_2 = line_start;
	line_end_2 = line_end;
	rotation_2 = rotation;
	if (rotation_2 != 0u)
	{
		translation_2 = translation;
		if (translation_2 == 0u)
			TransformSetOrDefault(0u);
		else
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_2, translation_2);
		*p_ecx = line_end_2;
		DrawLineVertices(line_start_2, *p_ecx, line_color, p_eax, p_ecx);
		return;
	}
	TransformSetOrDefault(0u);
	*p_ecx = line_end_2;
	DrawLineVertices(line_start_2, *p_ecx, line_color, p_eax, p_ecx);
}

/* Sets the transform from arg4/arg5 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws the line list with DrawLineList. */
void LineListDrawTransformed(uint32_t line_segment, uint32_t line_color, uint32_t end_color, uint32_t rotation, uint32_t translation)
{
	uint32_t line_color_2 = 0, rotation_2 = 0, translation_2 = 0;
	uint32_t line_color_3 = 0, line_segment_2 = 0;

	line_segment_2 = line_segment;
	line_color_3 = line_color;
	rotation_2 = rotation;
	if (rotation_2 != 0u)
	{
		translation_2 = translation;
		if (translation_2 == 0u)
			TransformSetOrDefault(0u);
		else
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_2, translation_2);
		line_color_2 = line_color_3;
		DrawLineList(line_color_2, line_segment_2, line_color_2, end_color);
		return;
	}
	TransformSetOrDefault(0u);
	line_color_2 = line_color_3;
	DrawLineList(line_color_2, line_segment_2, line_color_2, end_color);
}

/* Sets the transform from arg3/arg4 with RenderDeviceSetTransformFromRotationAndTranslation or
   TransformSetOrDefault, then draws the indexed line list with DrawIndexedLineList. */
void IndexedLineListDrawTransformed(uint32_t line_box, uint32_t line_color, uint32_t rotation, uint32_t translation, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t rotation_2 = 0, translation_3 = 0;
	uint32_t line_color_2 = 0, line_box_2 = 0;

	line_box_2 = line_box;
	line_color_2 = line_color;
	rotation_2 = rotation;
	if (rotation_2 != 0u)
	{
		translation_3 = translation;
		if (translation_3 != 0u)
		{
			RenderDeviceSetTransformFromRotationAndTranslation(rotation_2, translation_3);
			DrawIndexedLineList(line_box_2, line_color_2, p_eax, p_ecx);
			return;
		}
	}
	TransformSetOrDefault(0u);
	DrawIndexedLineList(line_box_2, line_color, p_eax, p_ecx);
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
	uint32_t d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, edx = 0, esi = 0;

	esi = 1u;
	if (vcRenderStates(143) != 1u)
	{
		vcRenderStates(143) = esi;
		x86_call(D3DDevice_SetRenderState_ZEnable, 0x00116F7Cu, 1, esi);
	}
	if (vcRenderStates(64) != esi)
	{
		vcRenderStates(64) = esi;
		g_ecx = 0x4035Cu;
		g_edx = esi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00116F96u, 0);
	}
	edx = 0x203u;
	if (vcRenderStates(57) != 0x203u)
	{
		vcRenderStates(57) = edx;
		g_ecx = 0x40354u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00116FB4u, 0);
	}
	ebx = 0u;
	if (vcRenderStates(59) != 0u)
	{
		vcRenderStates(59) = ebx;
		g_ecx = 0x40304u;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00116FD1u, 0);
	}
	if (vcRenderStates(60) != esi)
	{
		vcRenderStates(60) = esi;
		g_ecx = 0x40300u;
		g_edx = esi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00116FEBu, 0);
	}
	edx = 0x204u;
	if (vcRenderStates(58) != 0x204u)
	{
		vcRenderStates(58) = edx;
		g_ecx = 0x4033Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117009u, 0);
	}
	if (vcRenderStates(61) != 3u)
	{
		vcRenderStates(61) = 3u;
		g_ecx = 0x40340u;
		g_edx = 3u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0011702Bu, 0);
	}
	edx = 0x302u;
	if (vcRenderStates(62) != 0x302u)
	{
		vcRenderStates(62) = edx;
		g_ecx = 0x40344u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117049u, 0);
	}
	edx = 0x303u;
	if (vcRenderStates(63) != 0x303u)
	{
		vcRenderStates(63) = edx;
		g_ecx = 0x40348u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117067u, 0);
	}
	edx = 0x1D01u;
	if (vcRenderStates(66) != 0x1D01u)
	{
		vcRenderStates(66) = edx;
		g_ecx = 0x4037Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117085u, 0);
	}
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x0011709Fu, 1, eax);
	}
	if (vcRenderStates(65) != esi)
	{
		vcRenderStates(65) = esi;
		g_ecx = 0x40310u;
		g_edx = esi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x001170B9u, 0);
	}
	if (vcRenderStates(103) != ebx)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x3000u;
		vcRenderStates(103) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(103) = ebx;
	}
	if (vcRenderStates(102) != ebx)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(102) = ebx;
	}
	if (vcRenderStates(115) != ebx)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x1000u;
		vcRenderStates(115) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(115) = ebx;
	}
	if (vcRenderStates(144) != ebx)
	{
		vcRenderStates(144) = ebx;
		x86_call(D3DDevice_SetRenderState_StencilEnable, 0x00117136u, 1, ebx);
	}
	esi = 2u;
	eax = 0x800u;
	if (vcRenderTextureStageStates(14) != 2u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(14) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(14) = esi;
	}
	if (vcRenderTextureStageStates(15) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(15) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(15) = ebx;
	}
	if (vcRenderTextureStageStates(12) != 4u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(12) = 4u;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(12) = 4u;
	}
	if (vcRenderTextureStageStates(18) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(18) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(18) = esi;
	}
	vcRenderSetTextureStageState(ebx, 0x13u, ebx);
	vcRenderSetTextureStageState(ebx, 0x10u, 4u);
	vcRenderSetTextureStageState(ebx, 3u, esi);
	vcRenderSetTextureStageState(ebx, 4u, esi);
	vcRenderSetTextureStageState(ebx, 5u, esi);
	vcRenderSetTextureStageState(1u, 3u, esi);
	vcRenderSetTextureStageState(1u, 4u, esi);
	vcRenderSetTextureStageState(1u, 5u, esi);
	edx = g_edx;
	edx = D3DDeviceCreateShaders(edx);
	return ShadowFillMaterialCreate(edx);
}

/* Applies cached render states from vcRenderStates to the D3D device via D3DDevice_SetRenderState_*
   calls and TextureStageStateSet, then calls LightStateArrayClear. */
uint32_t RenderStatesApplyCached(void)
{
	uint32_t dirty_flags = 0, dirty_flags_2 = 0, edge_anti_alias = 0, fog_enable = 0, multi_sample_mask = 0, tex_coord_index = 0, z_bias = 0;
	uint32_t t1 = 0;

	t1 = LevelFogOn;
	fog_enable = vcRenderStates(92);
	if (t1 == 0u)
	{
		if (fog_enable != 0u)
		{
			vcRenderStates(92) = 0u;
			D3D__RenderState(92) = 0u;
			D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
		}
	}
	else if (fog_enable != 1u)
	{
		vcRenderStates(92) = 1u;
		D3D__RenderState(92) = 1u;
		D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
	}
	x86_call(D3DDevice_SetRenderState_FillMode, 0x00117296u, 1, vcRenderStates(139));
	x86_call(D3DDevice_SetRenderState_BackFillMode, 0x001172A1u, 1, vcRenderStates(140));
	x86_call(D3DDevice_SetRenderState_CullMode, 0x001172ACu, 1, vcRenderStates(147));
	g_ecx = 0x40310u;
	g_edx = vcRenderStates(65);
	x86_call(D3DDevice_SetRenderState_Simple, 0x001172BCu, 0);
	g_ecx = 0x40300u;
	g_edx = vcRenderStates(60);
	x86_call(D3DDevice_SetRenderState_Simple, 0x001172CCu, 0);
	g_ecx = 0x40304u;
	g_edx = vcRenderStates(59);
	x86_call(D3DDevice_SetRenderState_Simple, 0x001172DCu, 0);
	dirty_flags = D3D__DirtyFlags;
	D3D__RenderState(92) = vcRenderStates(92);
	edge_anti_alias = vcRenderStates(151);
	D3D__DirtyFlags = dirty_flags | 0x2000u;
	x86_call(D3DDevice_SetRenderState_EdgeAntiAlias, 0x00117303u, 1, edge_anti_alias);
	x86_call(D3DDevice_SetRenderState_StencilEnable, 0x0011730Eu, 1, vcRenderStates(144));
	dirty_flags_2 = D3D__DirtyFlags;
	D3D__RenderState(102) = vcRenderStates(102);
	multi_sample_mask = vcRenderStates(153);
	D3D__DirtyFlags = dirty_flags_2 | 0x1200u;
	x86_call(D3DDevice_SetRenderState_MultiSampleMask, 0x00117335u, 1, multi_sample_mask);
	x86_call(D3DDevice_SetRenderState_LogicOp, 0x00117340u, 1, vcRenderStates(150));
	g_ecx = 0x40358u;
	g_edx = vcRenderStates(67);
	x86_call(D3DDevice_SetRenderState_Simple, 0x00117350u, 0);
	x86_call(D3DDevice_SetRenderState_YuvEnable, 0x0011735Bu, 1, vcRenderStates(160));
	dirty_flags_2 = D3D__DirtyFlags;
	D3D__RenderState(103) = vcRenderStates(103);
	z_bias = vcRenderStates(149);
	D3D__DirtyFlags = dirty_flags_2 | 0x3000u;
	x86_call(D3DDevice_SetRenderState_ZBias, 0x00117382u, 1, z_bias);
	TextureStageStateSet(0u, 0xCu);
	dirty_flags = D3D__DirtyFlags;
	D3D__TextureState(14) = vcRenderTextureStageStates(14);
	D3D__TextureState(16) = vcRenderTextureStageStates(16);
	tex_coord_index = vcRenderTextureStageStates(28);
	D3D__DirtyFlags = dirty_flags | 0x800u | 0x800u;
	x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001173C7u, 2, 0u, tex_coord_index);
	TextureStageStateSet(0u, 0u);
	TextureStageStateSet(0u, 1u);
	TextureStageStateSet(0u, 9u);
	TextureStageStateSet(0u, 0xAu);
	TextureStageStateSet(0u, 0xBu);
	TextureStageStateSet(0u, 4u);
	TextureStageStateSet(0u, 3u);
	return LightStateArrayClear();
}

/* Sets default render states (vcRenderStates 59, 64, 57, 92, 102 and texture stage states 12, 28, 60)
   and calls VertexShaderSetCurrent and D3DDevice_SetIndices. */
void RenderStatesSetDefault(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t d3_d_dirty_flags = 0, dirty_flags = 0, eax = 0, edi = 0, edx = 0, esi = 0, ignored = 0;

	edi = 1u;
	if (vcRenderStates(59) != 1u)
	{
		vcRenderStates(59) = edi;
		g_ecx = 0x40304u;
		g_edx = edi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117432u, 0);
	}
	esi = 0u;
	if (vcRenderStates(64) != 0u)
	{
		vcRenderStates(64) = esi;
		g_ecx = 0x4035Cu;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0011744Fu, 0);
	}
	edx = 0x207u;
	if (vcRenderStates(57) != 0x207u)
	{
		vcRenderStates(57) = edx;
		g_ecx = 0x40354u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0011746Du, 0);
	}
	if (vcRenderStates(92) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(92) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(92) = esi;
	}
	if (vcRenderStates(102) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(102) = esi;
	}
	dirty_flags = vcRenderTextureStageStates(12);
	eax = 4u;
	if (dirty_flags != 4u)
	{
		dirty_flags = D3D__DirtyFlags | 0x800u;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = dirty_flags;
		D3D__TextureState(12) = eax;
	}
	if (vcRenderTextureStageStates(28) != esi)
	{
		vcRenderTextureStageStates(28) = esi;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001174F3u, 2, esi, esi);
		dirty_flags = g_ecx;
	}
	if (vcRenderTextureStageStates(60) != edi)
	{
		vcRenderTextureStageStates(60) = edi;
		x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00117508u, 2, edi, edi);
		dirty_flags = g_ecx;
	}
	VertexShaderSetCurrent(0x144u, &ignored, &dirty_flags);
	g_ecx = dirty_flags;
	x86_call(D3DDevice_SetIndices, 0x0011751Cu, 2, esi, esi);
	eax = g_eax;
	dirty_flags = g_ecx;
	*p_eax = eax;
	*p_ecx = dirty_flags;
}

/* Sets vcRenderStates 64 to 1, 59 to 0 and 57 to 0x203 via D3DDevice_SetRenderState_Simple and returns
   the previous value of render state 57. */
void RenderStatesSetAndGetPrevious(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = 0;

	edx = 1u;
	if (vcRenderStates(64) != 1u)
	{
		vcRenderStates(64) = edx;
		g_ecx = 0x4035Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0011753Eu, 0);
	}
	if (vcRenderStates(59) != 0u)
	{
		vcRenderStates(59) = 0u;
		g_ecx = 0x40304u;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0011755Du, 0);
	}
	*p_eax = vcRenderStates(57);
	edx = 0x203u;
	if (*p_eax == 0x203u)
	{
		*p_edx = edx;
		return;
	}
	vcRenderStates(57) = edx;
	g_ecx = 0x40354u;
	g_edx = edx;
	*p_eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00000000u, 0);
	*p_edx = edx;
}

/* Builds a matrix from the two arguments with Matrix4x4FromRotationAndTranslation and applies it with
   D3DDevice_SetTransform. */
void RenderDeviceSetTransformFromRotationAndTranslation(uint32_t rotation, uint32_t translation)
{
	uint32_t frame = 0, rotation_2 = 0, translation_2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	translation_2 = translation;
	rotation_2 = rotation;
	Matrix4x4FromRotationAndTranslation(frame, rotation_2, translation_2);
	x86_call(D3DDevice_SetTransform, 0x001175A6u, 2, 6u, frame);
	g_esp = g_esp + 0x40u;
}

/* Sets D3D transform state 6 to the given matrix, or to the global matrix at 0x1B9CB8 when the argument
   is null, via D3DDevice_SetTransform. */
void TransformSetOrDefault(uint32_t matrix)
{
	uint32_t matrix_2 = 0;

	matrix_2 = matrix;
	if (matrix_2 == 0u)
		matrix_2 = DefaultWorldMatrix_VA;
	x86_call(D3DDevice_SetTransform, 0x001175C5u, 2, 6u, matrix_2);
}

/* Sets the world transform (D3D transform state 0) to the given matrix, or to the global matrix at
   0x1B9CF8 when the argument is null, via D3DDevice_SetTransform. */
uint32_t WorldTransformSet(uint32_t matrix)
{
	uint32_t matrix_2 = 0;

	matrix_2 = matrix;
	if (matrix_2 == 0u)
		matrix_2 = DefaultViewMatrix_VA;
	return x86_call(D3DDevice_SetTransform, 0x001175E5u, 2, 0u, matrix_2);
}

/* Sets the view transform (D3D transform state 1) to the given matrix, or to the global matrix at
   0x1B9D38 when the argument is null, via D3DDevice_SetTransform. */
void ViewTransformSet(uint32_t matrix)
{
	uint32_t matrix_2 = 0;

	matrix_2 = matrix;
	if (matrix_2 == 0u)
		matrix_2 = DefaultProjectionMatrix_VA;
	x86_call(D3DDevice_SetTransform, 0x00117605u, 2, 1u, matrix_2);
}

/* Sets the view transform with D3DDevice_SetTransform, using the built-in default matrix when arg0 is
   null. */
void TransformSet(uint32_t matrix, uint32_t transform_type)
{
	uint32_t matrix_2 = 0;
	uint32_t transform_type_2 = 0;

	transform_type_2 = transform_type;
	matrix_2 = matrix;
	if (matrix_2 == 0u)
		matrix_2 = DefaultTextureMatrix_VA;
	x86_call(D3DDevice_SetTransform, 0x0011762Bu, 2, transform_type_2 + 2u, matrix_2);
}

/* Sets the fog render states and color (D3DDevice_SetRenderState_FogColor) from the three float
   arguments and uploads the computed fog constants with Vector4Set and
   D3DDevice_SetVertexShaderConstant1. */
uint32_t FogParametersSet(uint32_t fog_start, uint32_t fog_end, uint32_t color)
{
	uint32_t clamped_start = 0, color_2 = 0, d3_d_dirty_flags = 0, eax = 0, ecx = 0, fog_end_2 = 0, frame = 0, result = 0, y = 0;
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
	color_2 = color;
	if (color_2 != vcRenderStates(138))
	{
		vcRenderStates(138) = color_2;
		x86_call(D3DDevice_SetRenderState_FogColor, 0x00117684u, 1, color_2);
	}
	clamped_start = stack;
	ecx = 0x2000u;
	if (clamped_start != vcRenderStates(94))
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderStates(94) = clamped_start;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(94) = clamped_start;
	}
	fog_end_2 = fog_end;
	if (fog_end_2 != vcRenderStates(95))
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderStates(95) = fog_end_2;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(95) = fog_end_2;
	}
	eax = 3u;
	if (vcRenderStates(93) != 3u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderStates(93) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(93) = eax;
	}
	eax = 0u;
	if (vcRenderStates(97) != 0u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderStates(97) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(97) = eax;
	}
	f0 = x87_round(1.0 / x87_round(x87_float(fog_end) - x87_float(stack)));
	y = float_to_bits((float)x87_round(x87_float(fog_end) * f0));
	Vector4Set(frame, float_to_bits((float)x87_round(f0 * -1.0)), y, eax, eax);
	g_ecx = 0x6Au;
	g_edx = frame;
	result = x86_call(D3DDevice_SetVertexShaderConstant1, 0x0011775Du, 0);
	g_esp = g_esp + 0x10u;
	return result;
}

/* Zeroes a vector with Vector4Set and writes it to vertex shader constant 0x6A with
   D3DDevice_SetVertexShaderConstant1, clearing global 0x23D35C. */
void RenderDeviceClearVertexShaderConstant(void)
{
	uint32_t frame = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	LevelFogOn = 0u;
	Vector4Set(frame, 0u, 0u, 0u, 0u);
	g_ecx = 0x6Au;
	g_edx = frame;
	x86_call(D3DDevice_SetVertexShaderConstant1, 0x001177A0u, 0);
	g_esp = g_esp + 0x10u;
}

/* Packs the three floats at arg0 into an ARGB value and stores it in render state 115 through
   D3D__RenderState. */
uint32_t ColorSetRenderState(uint32_t color)
{
	uint32_t color_2 = 0, d3_d_dirty_flags = 0, packed_color = 0;

	color_2 = color;
	packed_color = (((((x87_fist(x87_float(0x437F0000u), 0x20u) << 8) + x87_fist((float)x87_round(FLOAT_AT(color_2) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(color_2 + 4u) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(color_2 + 8u) * 255.0), 0x20u);
	if (packed_color != vcRenderStates(115))
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1000u;
		vcRenderStates(115) = packed_color;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(115) = packed_color;
	}
	return packed_color;
}

/* Clears the device state when vcDevice is set by calling D3DDevice_SetVertexShader,
   D3DDevice_SetStreamSource, D3DDevice_SetIndices, unbinding all eight texture stages through
   TextureStageBind and resetting with VertexShaderDeleteAll. */
uint32_t RenderDeviceStateClear(uint32_t edx)
{
	uint32_t edx_2 = 0, ignored = 0, texture_stage_bound_index = 0;

	edx = ShadowFillMaterialRelease(edx);
	if (vcDevice == 0u)
		return edx;
	x86_call(D3DDevice_SetVertexShader, 0x00117996u, 1, 0u);
	edx_2 = g_edx;
	g_edx = edx_2;
	x86_call(D3DDevice_SetStreamSource, 0x001179A1u, 3, 0u, 0u, 0u);
	edx_2 = g_edx;
	g_edx = edx_2;
	x86_call(D3DDevice_SetIndices, 0x001179AAu, 2, 0u, 0u);
	edx_2 = g_edx;
	texture_stage_bound_index = 0u;
	do
	{
		edx_2 = TextureStageBind(edx_2, 0u, texture_stage_bound_index);
		TextureStageBound(texture_stage_bound_index) = 0u;
		texture_stage_bound_index++;
	} while ((int32_t)texture_stage_bound_index < 8);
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
	uint32_t d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, texture_stage_bound_index = 0;

	RenderStateCacheReset();
	LightsDisableAll();
	vcPadRumbleStopAll(&ignored, &ignored_2);
	ebx = 0u;
	VertexShaderSetCurrent(0u, &ignored, &ignored_3);
	VertexStreamSourceSetCached(0u, 0u);
	x86_call(D3DDevice_SetIndices, 0x00117A0Bu, 2, 0u, 0u);
	texture_stage_bound_index = 0u;
	do
	{
		TextureStageBind(ignored_2, ebx, texture_stage_bound_index);
		TextureStageBound(texture_stage_bound_index) = ebx;
		texture_stage_bound_index++;
	} while ((int32_t)texture_stage_bound_index < 8);
	edi = 1u;
	if (vcRenderStates(143) != 1u)
	{
		vcRenderStates(143) = edi;
		x86_call(D3DDevice_SetRenderState_ZEnable, 0x00117A41u, 1, edi);
	}
	if (vcRenderStates(64) != edi)
	{
		vcRenderStates(64) = edi;
		g_ecx = 0x4035Cu;
		g_edx = edi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117A5Bu, 0);
	}
	esi = 0x203u;
	if (vcRenderStates(57) != 0x203u)
	{
		vcRenderStates(57) = esi;
		g_ecx = 0x40354u;
		g_edx = esi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117A7Bu, 0);
	}
	if (vcRenderStates(60) != edi)
	{
		vcRenderStates(60) = edi;
		g_ecx = 0x40300u;
		g_edx = edi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117A95u, 0);
	}
	edx = 0x204u;
	if (vcRenderStates(58) != 0x204u)
	{
		vcRenderStates(58) = edx;
		g_ecx = 0x4033Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117AB3u, 0);
	}
	if (vcRenderStates(61) != 3u)
	{
		vcRenderStates(61) = 3u;
		g_ecx = 0x40340u;
		g_edx = 3u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117AD5u, 0);
	}
	if (vcRenderStates(57) != esi)
	{
		vcRenderStates(57) = esi;
		g_ecx = 0x40354u;
		g_edx = esi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117AEFu, 0);
	}
	edx = 0x1D01u;
	if (vcRenderStates(66) != 0x1D01u)
	{
		vcRenderStates(66) = edx;
		g_ecx = 0x4037Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117B0Du, 0);
	}
	edx = 0x302u;
	if (vcRenderStates(62) != 0x302u)
	{
		vcRenderStates(62) = edx;
		g_ecx = 0x40344u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117B2Bu, 0);
	}
	edx = 0x303u;
	if (vcRenderStates(63) != 0x303u)
	{
		vcRenderStates(63) = edx;
		g_ecx = 0x40348u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117B49u, 0);
	}
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00117B63u, 1, eax);
	}
	if (vcRenderStates(65) != edi)
	{
		vcRenderStates(65) = edi;
		g_ecx = 0x40310u;
		g_edx = edi;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117B7Du, 0);
	}
	if (vcRenderStates(59) != ebx)
	{
		vcRenderStates(59) = ebx;
		g_ecx = 0x40304u;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00117B97u, 0);
	}
	if (vcRenderStates(103) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x3000u;
		vcRenderStates(103) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(103) = ebx;
	}
	if (vcRenderStates(102) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(102) = ebx;
	}
	if (vcRenderStates(144) != ebx)
	{
		vcRenderStates(144) = ebx;
		x86_call(D3DDevice_SetRenderState_StencilEnable, 0x00117BF1u, 1, ebx);
	}
	if (vcRenderStates(115) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1000u;
		vcRenderStates(115) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(115) = ebx;
	}
	edi = 2u;
	eax = 0x800u;
	if (vcRenderTextureStageStates(14) != 2u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(14) = edi;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(14) = edi;
	}
	if (vcRenderTextureStageStates(15) != ebx)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(15) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(15) = ebx;
	}
	esi = 4u;
	if (vcRenderTextureStageStates(12) != 4u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(12) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(12) = esi;
	}
	if (vcRenderTextureStageStates(18) != edi)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(18) = edi;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(18) = edi;
	}
	if (vcRenderTextureStageStates(19) != ebx)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(19) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(19) = ebx;
	}
	if (vcRenderTextureStageStates(16) != esi)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
		vcRenderTextureStageStates(16) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(16) = esi;
	}
	vcRenderSetTextureStageState(ebx, 3u, edi);
	vcRenderSetTextureStageState(ebx, esi, edi);
	vcRenderSetTextureStageState(ebx, 5u, edi);
	vcRenderSetTextureStageState(1u, 3u, edi);
	vcRenderSetTextureStageState(1u, esi, edi);
	x86_call(vcRenderSetTextureStageState_entry, 0x00117D2Au, 3, 1u, 5u, edi);
	eax = g_eax;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
} DrawLineVertices_Locals;

/* Writes two colored vertices into the buffer returned by VertexBufferLockSpace (setting each vertex's
   color and fields via Vector3Copy) and draws them as a two-vertex primitive with D3DDevice_DrawVertices
   after clearing the index buffer with D3DDevice_SetIndices. */
void DrawLineVertices(uint32_t start, uint32_t end, uint32_t color, uint32_t *p_eax, uint32_t *p_ecx)
{
	DrawLineVertices_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_3 = 0, opaque_color = 0, vertex = 0, vertices = 0;
	uint32_t color_2 = 0, end_2 = 0, start_2 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (DrawLineVertices_Locals *)XBOX_PTR(frame);
	start_2 = start;
	end_2 = end;
	color_2 = color;
	local->at_0 = *p_ecx;
	TextureStageBind(0u, 0u, 0u);
	x86_call(D3DDevice_SetIndices, 0x00117D57u, 2, 0u, 0u);
	vertices = VertexBufferLockSpace(2u, 2u, frame);
	vertex = vertices;
	Vector3Copy(vertex, start_2);
	opaque_color = color_2 | 0xFF000000u;
	MEM32(vertex + 0xCu) = opaque_color;
	MEM32(vertex + 0x10u) = 0u;
	MEM32(vertex + 0x14u) = 0u;
	vertex += 0x18u;
	Vector3Copy(vertex, end_2);
	MEM32(vertex + 0xCu) = opaque_color;
	MEM32(vertex + 0x10u) = 0u;
	MEM32(vertex + 0x14u) = 0u;
	DoNothing();
	VertexBufferSetStream(2u);
	RenderMaterialBind(0u, 0u, &ignored, &ignored_3);
	x86_call(D3DDevice_DrawVertices, 0x00117DC2u, 3, 2u, local->at_0, 2u);
	*p_eax = g_eax;
	*p_ecx = local->at_0;
	g_esp = g_esp + 4u;
}

typedef volatile struct
{
	uint32_t at_0;
} DrawLineList_Locals;

/* Draws a line list by setting indices with D3DDevice_SetIndices, building vertices with Vector3Copy and
   Vector3AddScaled, and calling D3DDevice_DrawVertices. */
void DrawLineList(uint32_t ecx, uint32_t segment, uint32_t color, uint32_t end_color)
{
	DrawLineList_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_3 = 0, line_segment = 0, vertex = 0, vertices = 0;
	uint32_t end_color_2 = 0, color_2 = 0, segment_2 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (DrawLineList_Locals *)XBOX_PTR(frame);
	segment_2 = segment;
	color_2 = color;
	end_color_2 = end_color;
	local->at_0 = ecx;
	TextureStageBind(0u, 0u, 0u);
	x86_call(D3DDevice_SetIndices, 0x00117DE7u, 2, 0u, 0u);
	vertices = VertexBufferLockSpace(2u, 2u, frame);
	line_segment = segment_2;
	vertex = vertices;
	Vector3Copy(vertex, line_segment);
	MEM32(vertex + 0xCu) = color_2 | 0xFF000000u;
	MEM32(vertex + 0x10u) = 0u;
	MEM32(vertex + 0x14u) = 0u;
	vertex += 0x18u;
	Vector3AddScaled(vertex, line_segment, line_segment + 0xCu, Ray_length_BITS(line_segment));
	MEM32(vertex + 0xCu) = end_color_2 | 0xFF000000u;
	MEM32(vertex + 0x10u) = 0u;
	MEM32(vertex + 0x14u) = 0u;
	DoNothing();
	VertexBufferSetStream(2u);
	RenderMaterialBind(0u, 0u, &ignored, &ignored_3);
	x86_call(D3DDevice_DrawVertices, 0x00117E60u, 3, 2u, local->at_0, 2u);
	g_esp = g_esp + 4u;
}

typedef volatile struct
{
	uint32_t at_0;
} DrawIndexedLineList_Locals;

/* Draws an indexed line list by reading indices from the static array at 0x1B9DB8, building vertices
   with Vector3Copy, and calling D3DDevice_DrawVertices. */
void DrawIndexedLineList(uint32_t box, uint32_t color, uint32_t *p_eax, uint32_t *p_ecx)
{
	DrawIndexedLineList_Locals *local = NULL;
	uint32_t box_edge_corner_entry = 0, frame = 0, ignored = 0, ignored_3 = 0, line_color = 0, v_cursor = 0, vertices = 0;
	uint32_t color_2 = 0;

	g_esp = g_esp - 0x64u;
	frame = g_esp;
	local = (DrawIndexedLineList_Locals *)XBOX_PTR(frame);
	color_2 = color;
	BoxGetCorners(frame + 4u, box);
	TextureStageBind(0u, 0u, 0u);
	x86_call(D3DDevice_SetIndices, 0x00117E98u, 2, 0u, 0u);
	vertices = VertexBufferLockSpace(2u, 0x18u, frame);
	line_color = color_2;
	box_edge_corner_entry = BoxEdgeCorners_VA;
	v_cursor = vertices + 0x14u;
	do
	{
		Vector3Copy(v_cursor - 0x14u, frame + 4u + (int16_t)MEM16(box_edge_corner_entry) * 3u * 4u);
		MEM32(v_cursor - 4u) = 0u;
		MEM32(v_cursor) = 0u;
		MEM32(v_cursor - 8u) = line_color;
		box_edge_corner_entry += 2u;
		v_cursor += 0x18u;
	} while ((int32_t)box_edge_corner_entry < 0x1B9DE8);
	DoNothing();
	VertexBufferSetStream(2u);
	RenderMaterialBind(0u, 0u, &ignored, &ignored_3);
	x86_call(D3DDevice_DrawVertices, 0x00117F1Du, 3, 2u, local->at_0, 0x18u);
	*p_eax = g_eax;
	*p_ecx = g_ecx;
	g_esp = g_esp + 0x64u;
}

/* Reads the alpha at ecx+0x20 and the material's floats/flags at eax, packs an ARGB texture factor, and
   applies it by setting the texture stage states through vcRenderTextureStageStates and the texture
   factor via vcRenderStates(148) and D3DDevice_SetRenderState_TextureFactor, tracking D3D__DirtyFlags. */
void RenderMaterialSetTextureFactor(uint32_t *p_material, uint32_t *p_material_instance)
{
	uint32_t material = *p_material;
	uint32_t material_instance = *p_material_instance;
	uint16_t flags = 0;
	uint32_t blue = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, green = 0, texture_factor = 0;
	uint32_t stack_8 = 0, stack_C = 0, stack_10 = 0, blue_2 = 0;
	float stack = 0;
	double alpha = 0;

	if (material_instance != 0u)
	{
		ebx = 1u;
		if ((1u & ((uint8_t)MaterialInstance_flags(material_instance))) == 0u)
		{
			*p_material = material;
			*p_material_instance = material_instance;
			return;
		}
		alpha = (double)MaterialInstance_alpha(material_instance);
		if (material == 0u)
		{
			stack_8 = x87_fist((float)x87_round(alpha * 255.0), 0x20u);
			stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
			stack_10 = x87_fist(x87_float(0x437F0000u), 0x20u);
			blue_2 = x87_fist(x87_float(0x437F0000u), 0x20u);
			texture_factor = stack_8;
			green = stack_10;
			blue = blue_2;
		}
		else
		{
			flags = (uint16_t)vcMaterial_flags(material);
			alpha = (double)MaterialInstance_alpha(material_instance);
			if ((flags & 0x40u) == 0u)
			{
				stack = (float)x87_round(alpha * 255.0);
				if ((ebx & ((uint8_t)vcMaterial_white(material))) == 0u)
				{
					stack_8 = x87_fist(stack, 0x20u);
					stack_C = x87_fist((float)x87_round((double)ColorRGB_red(vcMaterial_diffuse_VA(material)) * 255.0), 0x20u);
					stack_10 = x87_fist((float)x87_round((double)ColorRGB_green(vcMaterial_diffuse_VA(material)) * 255.0), 0x20u);
					blue_2 = x87_fist((float)x87_round((double)ColorRGB_blue(vcMaterial_diffuse_VA(material)) * 255.0), 0x20u);
					texture_factor = stack_8;
					green = stack_10;
					blue = blue_2;
				}
				else
				{
					stack_8 = x87_fist(stack, 0x20u);
					stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
					stack_10 = x87_fist(x87_float(0x437F0000u), 0x20u);
					blue_2 = x87_fist(x87_float(0x437F0000u), 0x20u);
					texture_factor = stack_8;
					green = stack_10;
					blue = blue_2;
				}
			}
			else
			{
				if (((flags >> 8) & 4u) == 0u)
				{
					stack_8 = x87_fist((float)x87_round(x87_round(alpha * (double)vcMaterial_alpha(material)) * 255.0), 0x20u);
					stack_10 = x87_fist((float)x87_round((double)ColorRGB_green(vcMaterial_diffuse_VA(material)) * 255.0), 0x20u);
					material_instance = x87_fist((float)x87_round((double)ColorRGB_red(vcMaterial_diffuse_VA(material)) * 255.0), 0x20u);
					material = x87_fist((float)x87_round((double)ColorRGB_blue(vcMaterial_diffuse_VA(material)) * 255.0), 0x20u);
					texture_factor = (((((stack_8 << 8) + material_instance) << 8) + stack_10) << 8) + material;
					if (vcRenderStates(59) != ebx)
					{
						material_instance = 0x40304u;
						vcRenderStates(59) = ebx;
						g_ecx = material_instance;
						g_edx = ebx;
						material = x86_call(D3DDevice_SetRenderState_Simple, 0x001271BCu, 0);
					}
					if (texture_factor != vcRenderStates(148))
					{
						vcRenderStates(148) = texture_factor;
						g_ecx = material_instance;
						x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001271D0u, 1, texture_factor);
						material = g_eax;
						material_instance = g_ecx;
					}
					MaterialTextureFactorSet = ebx;
					*p_material = material;
					*p_material_instance = material_instance;
					return;
				}
				stack_C = x87_fist(x87_float(0x437F0000u), 0x20u);
				texture_factor = x87_fist((float)x87_round(alpha * 255.0), 0x20u);
				green = x87_fist(x87_float(0x437F0000u), 0x20u);
				blue = x87_fist(x87_float(0x437F0000u), 0x20u);
			}
		}
		texture_factor = (((((texture_factor << 8) + stack_C) << 8) + green) << 8) + blue;
		eax = 3u;
		material_instance = 0x800u;
		if (vcRenderTextureStageStates(44) == ebx)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | material_instance;
			vcRenderTextureStageStates(44) = eax;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(44) = eax;
		}
		if (vcRenderTextureStageStates(50) != eax)
		{
			d3_d_dirty_flags_2 = D3D__DirtyFlags | material_instance;
			vcRenderTextureStageStates(50) = eax;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(50) = eax;
		}
		if (vcRenderTextureStageStates(51) != ebx)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | material_instance;
			vcRenderTextureStageStates(51) = ebx;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(51) = ebx;
		}
		material = 4u;
		if (vcRenderTextureStageStates(48) == 4u)
		{
			if (vcRenderStates(59) != ebx)
			{
				material_instance = 0x40304u;
				vcRenderStates(59) = ebx;
				g_ecx = material_instance;
				g_edx = ebx;
				material = x86_call(D3DDevice_SetRenderState_Simple, 0x001271BCu, 0);
			}
			if (texture_factor != vcRenderStates(148))
			{
				vcRenderStates(148) = texture_factor;
				g_ecx = material_instance;
				x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001271D0u, 1, texture_factor);
				material = g_eax;
				material_instance = g_ecx;
			}
			MaterialTextureFactorSet = ebx;
			*p_material = material;
			*p_material_instance = material_instance;
			return;
		}
		d3_d_dirty_flags_2 = D3D__DirtyFlags | material_instance;
		vcRenderTextureStageStates(48) = material;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(48) = material;
		if (vcRenderStates(59) != ebx)
		{
			material_instance = 0x40304u;
			vcRenderStates(59) = ebx;
			g_ecx = material_instance;
			g_edx = ebx;
			material = x86_call(D3DDevice_SetRenderState_Simple, 0x001271BCu, 0);
		}
		if (texture_factor != vcRenderStates(148))
		{
			vcRenderStates(148) = texture_factor;
			g_ecx = material_instance;
			x86_call(D3DDevice_SetRenderState_TextureFactor, 0x001271D0u, 1, texture_factor);
			material = g_eax;
			material_instance = g_ecx;
		}
		MaterialTextureFactorSet = ebx;
		*p_material = material;
		*p_material_instance = material_instance;
		return;
	}
	*p_material = material;
	*p_material_instance = material_instance;
}

/* Sets the D3D texture stage states from the given render texture stage structures, updating
   vcRenderTextureStageStates_VA and D3D__DirtyFlags, and calls D3DDevice_SetTextureState_TexCoordIndex
   when the texture coordinate index changes. */
void RenderTextureStageStatesSet(uint32_t material_ref, uint32_t material, uint32_t camera, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t carry = 0;
	uint8_t flags = 0;
	uint16_t material_flags = 0;
	uint32_t blend_index = 0, camera_2 = 0, d3_d_dirty_flags = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, frame_cursor = 0, frame_data = 0, i = 0, i_2 = 0, material_instance = 0, material_record = 0, motion_cursor = 0, stage = 0, stage_offset = 0, state_offset = 0, state_value = 0, texcoord_index = 0, texture = 0, texture_data = 0, texture_data_2 = 0, texture_flags = 0, texture_flags_2 = 0;
	uint32_t camera_3 = 0, material_2 = 0, material_ref_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xC8u;
	frame = g_esp;
	material_ref_2 = material_ref;
	material_2 = material;
	camera_3 = camera;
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
		material_instance = material_ref;
		material_record = material;
		MEM32(frame + 0xCu) = *p_ebp;
		if (material_instance != ecx)
		{
			MEM32(frame + 0x4Cu) = MaterialInstance_material(material_instance);
			if (material_record != ecx)
			{
				i = 0u;
				motion_cursor = material_record + 0x78u;
				MEM32(frame + 0x48u) = vcMaterial_flags(material_record);
				material_record += 0x50u;
				MEM32(frame + 0x28u) = material_record;
				MEM32(frame + 0x34u) = material_instance + 0xCu;
				for (;;)
				{
					texture = MEM32(material_record);
					if (texture != ecx)
					{
						frame_cursor = MEM32(frame + 0x34u);
						MEM32(frame + 8u) = MaterialInstance_flags(material_instance);
						MEM32(frame + 4u) = MEM32(frame_cursor);
						MEM32(frame) = Camera_time(camera_3) - MaterialInstance_start_time(material_instance);
						flags = (uint8_t)MEM32(frame + 8u);
						frame_data = vcTextureGetFrameData(texture, MEM32(frame), MEM32(frame + 4u), flags);
						MEM32(frame + 0x50u + i * 4u) = frame_data;
					}
					texture_flags = MEM32(material_record + 0x10u);
					if ((texture_flags & 0x86000000u) != 0u)
					{
						MEM32(frame + 8u) = frame + 0x78u;
						Matrix4x4Identity(MEM32(frame + 8u));
						if ((int32_t)texture_flags < 0)
						{
							MEM32(frame + 8u) = camera_3 + 0xCu;
							MEM32(frame + 0x40u + i * 4u) = 2u;
							TextureStageTransformSet(frame + 0x78u, MEM32(frame + 8u));
							material_instance = material_ref_2;
						}
						if ((texture_flags & 0x4000000u) != 0u)
						{
							f0 = FLOAT_AT(frame + 0x78u);
							MEM32(frame + 0x40u + i * 4u) = 2u;
							MEMF(frame + 0x78u) = (float)x87_round(f0 * FLOAT_AT(motion_cursor));
							MEMF(frame + 0x8Cu) = (float)x87_round(FLOAT_AT(frame + 0x8Cu) * FLOAT_AT(motion_cursor));
						}
						if ((texture_flags & 0x2000000u) != 0u)
						{
							camera_2 = camera_3;
							edx = Camera_time(camera_2) - MaterialInstance_scroll_start_time(material_instance);
							MEM32(frame + 0x24u) = edx;
							f0 = (double)(int32_t)MEM32(frame + 0x24u);
							MEM32(frame + 0x40u + i * 4u) = 2u;
							if ((int32_t)edx < 0)
								f0 = x87_round(f0 + 4.2949673e+09f);
							f0 = x87_round(f0 * 0.001f);
							MEM32(frame + 8u) = frame + 0xB8u;
							MEMF(frame + 0x24u) = (float)f0;
							MEMD(frame) = x87_round(f0 * FLOAT_AT(motion_cursor - 8u));
							g_ecx = camera_2;
							g_edx = edx;
							x86_call(crt_modf, 0x00127508u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
							edx = g_edx;
							f0_2 = x87_pop();
							f0_2 = x87_round(f0_2 + FLOAT_AT(frame + 0x98u));
							ecx = frame + 0xC0u;
							MEM32(frame + 8u) = ecx;
							MEMF(frame + 0x98u) = (float)f0_2;
							MEMD(frame) = x87_round(FLOAT_AT(frame + 0x24u) * FLOAT_AT(motion_cursor - 4u));
							g_ecx = ecx;
							x86_call(crt_modf, 0x00127533u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
							f0_2 = x87_pop();
							MEMF(frame + 0x9Cu) = (float)x87_round(f0_2 + FLOAT_AT(frame + 0x9Cu));
						}
						MEM32(frame + 8u) = i;
						MEM32(frame + 4u) = frame + 0x78u;
						TransformSet(MEM32(frame + 4u), MEM32(frame + 8u));
					}
					edx = MEM32(frame + 0x28u) + 4u;
					motion_cursor += 0xCu;
					ecx = 0u;
					MEM32(frame + 0x34u) = MEM32(frame + 0x34u) + 4u;
					MEM32(frame + 0x28u) = edx;
					i++;
					if ((int32_t)i >= 2)
						break;
					material_record = MEM32(frame + 0x28u);
				}
				material_record = material_2;
				edi = 2u;
			}
		}
		i_2 = 0u;
		do
		{
			texture_data = MEM32(frame + 0x50u + i_2 * 4u);
			MEM32(frame + 8u) = i_2;
			MEM32(frame + 4u) = texture_data;
			TextureStageBind(edx, MEM32(frame + 4u), MEM32(frame + 8u));
			i_2++;
		} while ((int32_t)i_2 < (int32_t)edi);
		ecx = MEM32(frame + 0x4Cu);
		if (ecx == MaterialCurrentHandle && MaterialTextureFactorSet == 0u)
		{
			*p_ebp = MEM32(frame + 0xCu);
			g_esp = g_esp + 0xC8u;
			*p_ecx = ecx;
			return;
		}
		material_flags = (uint16_t)MEM32(frame + 0x48u);
		esi = 3u;
		if ((material_flags & 0x40u) != 0u && ((material_flags >> 8) & 4u) == 0u)
		{
			MEM32(frame + 0x58u) = esi;
			MEM32(frame + 0x60u) = esi;
		}
		if (material_record != 0u)
		{
			stage_offset = 0u;
			ebp = 0x30000u;
			material_record += 0xA0u;
			do
			{
				texture_flags_2 = MEM32(material_record - 0x40u);
				blend_index = (texture_flags_2 & 0xFFFFu) - 1u;
				if (blend_index <= 5u)
				{
					switch (blend_index)
					{
					case 1:
						MEM32(frame + 0x1Cu + stage_offset) = edi;
						MEM32(frame + 0x2Cu + stage_offset) = edi;
						break;
					case 0:
						MEM32(frame + 0x1Cu + stage_offset) = esi;
						MEM32(frame + 0x2Cu + stage_offset) = esi;
						break;
					case 2:
						MEM32(frame + 0x1Cu + stage_offset) = 4u;
						break;
					case 3:
						MEM32(frame + 0x1Cu + stage_offset) = 7u;
						break;
					case 4:
						MEM32(frame + 0x1Cu + stage_offset) = 0xEu;
						MEM32(frame + 0x2Cu + stage_offset) = esi;
						break;
					case 5:
						MEM32(frame + 0x1Cu + stage_offset) = 0x16u;
						break;
					}
				}
				if ((texture_flags_2 & 0x10000000u) != 0u)
					MEM32(frame + 0x2Cu + stage_offset) = esi;
				texcoord_index = MEM32(material_record);
				if ((texcoord_index & ~0xFFFFu) == 0u)
					MEM32(frame + 0x38u + stage_offset) = texcoord_index;
				else if (texcoord_index == 0x10000u)
					MEM32(frame + 0x38u + stage_offset) = 0x10000u;
				else if (texcoord_index == 0x20000u)
					MEM32(frame + 0x38u + stage_offset) = 0x20000u;
				else if (texcoord_index == ebp)
					MEM32(frame + 0x38u + stage_offset) = ebp;
				material_record += 4u;
				stage_offset += 4u;
			} while ((int32_t)stage_offset < 8);
		}
		stage = 0u;
		state_offset = 0u;
		ebx = 0x800u;
		do
		{
			texture_data_2 = MEM32(frame + 0x50u + stage * 4u);
			MEM32(frame + 8u) = stage;
			MEM32(frame + 4u) = texture_data_2;
			TextureStageBind(texture_data_2, MEM32(frame + 4u), MEM32(frame + 8u));
			state_value = MEM32(frame + 0x70u + stage * 4u);
			ecx = MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x38u));
			if (state_value != ecx)
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x38u)) = state_value;
				D3D__DirtyFlags = ecx;
				MEM32(state_offset + (D3D__TextureState_VA + 0x38u)) = state_value;
			}
			state_value = MEM32(frame + 0x60u + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x3Cu)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x3Cu)) = state_value;
				D3D__DirtyFlags = ecx;
				MEM32(state_offset + (D3D__TextureState_VA + 0x3Cu)) = state_value;
			}
			state_value = MEM32(frame + 0x1Cu + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x30u)))
			{
				carry = state_value < 0x19u;
				ecx = ((ecx - ecx - carry) & ~0x400Eu) + 0x480Fu;
				d3_d_dirty_flags = D3D__DirtyFlags | ecx;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x30u)) = state_value;
				D3D__DirtyFlags = d3_d_dirty_flags;
				MEM32(state_offset + (D3D__TextureState_VA + 0x30u)) = state_value;
			}
			state_value = MEM32(frame + 0x68u + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x48u)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x48u)) = state_value;
				D3D__DirtyFlags = ecx;
				MEM32(state_offset + (D3D__TextureState_VA + 0x48u)) = state_value;
			}
			state_value = MEM32(frame + 0x58u + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x4Cu)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x4Cu)) = state_value;
				D3D__DirtyFlags = ecx;
				MEM32(state_offset + (D3D__TextureState_VA + 0x4Cu)) = state_value;
			}
			state_value = MEM32(frame + 0x2Cu + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x40u)))
			{
				ecx = D3D__DirtyFlags | ebx;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x40u)) = state_value;
				D3D__DirtyFlags = ecx;
				MEM32(state_offset + (D3D__TextureState_VA + 0x40u)) = state_value;
			}
			state_value = MEM32(frame + 0x38u + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x70u)))
			{
				MEM32(frame + 8u) = state_value;
				MEM32(frame + 4u) = stage;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x70u)) = state_value;
				x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x001277BEu, 2, MEM32(frame + 4u), MEM32(frame + 8u));
				ecx = g_ecx;
			}
			state_value = MEM32(frame + 0x40u + stage * 4u);
			if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x54u)))
			{
				ecx = D3D__DirtyFlags | 0x400u;
				MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x54u)) = state_value;
				D3D__DirtyFlags = ecx;
				MEM32(state_offset + (D3D__TextureState_VA + 0x54u)) = state_value;
			}
			stage++;
			state_offset += 0x80u;
		} while ((int32_t)state_offset < 0x100);
		*p_ebp = MEM32(frame + 0xCu);
		g_esp = g_esp + 0xC8u;
		*p_ecx = ecx;
		return;
	}
	stage = 0u;
	MEM32(frame + 0x1Cu) = 3u;
	state_offset = 0u;
	ebx = 0x800u;
	do
	{
		texture_data = MEM32(frame + 0x50u + stage * 4u);
		MEM32(frame + 0xCu) = stage;
		MEM32(frame + 8u) = texture_data;
		TextureStageBind(edx, MEM32(frame + 8u), MEM32(frame + 0xCu));
		state_value = MEM32(frame + 0x70u + stage * 4u);
		ecx = MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x38u));
		if (state_value != ecx)
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x38u)) = state_value;
			D3D__DirtyFlags = ecx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x38u)) = state_value;
		}
		state_value = MEM32(frame + 0x60u + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x3Cu)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x3Cu)) = state_value;
			D3D__DirtyFlags = ecx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x3Cu)) = state_value;
		}
		state_value = MEM32(frame + 0x1Cu + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x30u)))
		{
			carry = state_value < 0x19u;
			ecx = ((ecx - ecx - carry) & ~0x400Eu) + 0x480Fu;
			edx = D3D__DirtyFlags | ecx;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x30u)) = state_value;
			D3D__DirtyFlags = edx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x30u)) = state_value;
		}
		state_value = MEM32(frame + 0x68u + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x48u)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x48u)) = state_value;
			D3D__DirtyFlags = ecx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x48u)) = state_value;
		}
		state_value = MEM32(frame + 0x58u + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x4Cu)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x4Cu)) = state_value;
			D3D__DirtyFlags = ecx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x4Cu)) = state_value;
		}
		state_value = MEM32(frame + 0x2Cu + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x40u)))
		{
			ecx = D3D__DirtyFlags | ebx;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x40u)) = state_value;
			D3D__DirtyFlags = ecx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x40u)) = state_value;
		}
		state_value = MEM32(frame + 0x38u + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x70u)))
		{
			MEM32(frame + 0xCu) = state_value;
			MEM32(frame + 8u) = stage;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x70u)) = state_value;
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x00127385u, 2, MEM32(frame + 8u), MEM32(frame + 0xCu));
			ecx = g_ecx;
		}
		state_value = MEM32(frame + 0x40u + stage * 4u);
		if (state_value != MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x54u)))
		{
			ecx = D3D__DirtyFlags | 0x400u;
			MEM32(state_offset + (vcRenderTextureStageStates_VA + 0x54u)) = state_value;
			D3D__DirtyFlags = ecx;
			MEM32(state_offset + (D3D__TextureState_VA + 0x54u)) = state_value;
		}
		stage++;
		state_offset += 0x80u;
	} while ((int32_t)state_offset < 0x100);
	g_esp = g_esp + 0xC8u;
	*p_ecx = ecx;
}

/* Makes the material of the record in arg0 the one the device draws with: resolves its data through
   vcObjectCacheHandle, sets the texture stage states (RenderTextureStageStatesSet) and the texture
   factor (RenderMaterialSetTextureFactor), and remembers it in MaterialCurrentHandle so the same one
   again is not set twice; a record of 0 resets it. The drawing functions call it before each part. */
void RenderMaterialBind(uint32_t material, uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint16_t material_flags = 0;
	uint32_t alpha_ref = 0, blend_enable = 0, camera_2 = 0, depth_write = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, material_2 = 0, material_instance = 0, material_instance_3 = 0, material_record = 0, source_blend = 0, texture_factor = 0, vc_class = 0, vc_material = 0;
	uint32_t stack = 0, z_bias = 0, material_4 = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	material_4 = material;
	material_instance = material;
	eax = 0u;
	material_2 = 0u;
	vc_material = 0u;
	texture_factor = 0xFFFFFFFFu;
	MEM32(frame) = 0u;
	stack = 0u;
	if (material_instance != 0u)
	{
		material_2 = MaterialInstance_material(material_instance);
		stack = MaterialInstance_flags(material_instance);
		if (material_2 != vcObjectCacheHandle)
		{
			if (material_2 == eax || (material_2 & ~0xFFFFFFu) != 0u)
				vc_material = 0u;
			else
			{
				vc_class = vcClassByType(material_2 >> 16);
				vcObjectCacheHandle = material_2;
				vc_material = MEM32((material_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
				vcObjectCacheData = vc_material;
				if (vc_material != eax)
					MEM32(frame) = vcMaterial_flags(vc_material);
			}
		}
		else
		{
			vc_material = vcObjectCacheData;
			if (vc_material != eax)
				MEM32(frame) = vcMaterial_flags(vc_material);
		}
	}
	camera_2 = camera;
	RenderTextureStageStatesSet(material_instance, vc_material, camera_2, &ecx, &texture_factor);
	if (material_2 == MaterialCurrentHandle)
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
			material_record = vc_material;
			ecx = material_instance;
			RenderMaterialSetTextureFactor(&material_record, &ecx);
		}
	}
	material_flags = (uint16_t)MEM32(frame);
	MaterialCurrentHandle = material_2;
	MaterialTextureFactorSet = 0u;
	if (vc_material != 0u)
	{
		f0 = FLOAT_AT(vc_material + 0x30u);
		if ((material_flags & 0x40u) == 0u)
		{
			if ((MEM8(vc_material + 0x38u) & 1u) == 0u)
			{
				x86_rep_stos32(MaterialCurrent_VA, 0u, 0x11u);
				MaterialCurrent(3) = (float)f0;
				MaterialCurrent(7) = 1.0;
				MaterialCurrent(4) = 1.0;
				MaterialCurrent(5) = 1.0;
				MaterialCurrent(6) = 1.0;
				MaterialCurrent(0) = MEMF(vc_material);
				MaterialCurrent(1) = MEMF(vc_material + 4u);
				MaterialCurrent(2) = MEMF(vc_material + 8u);
				MaterialCurrent(15) = 1.0;
				MaterialCurrent(12) = MEMF(vc_material + 0x24u);
				MaterialCurrent(13) = MEMF(vc_material + 0x28u);
				MaterialCurrent(14) = MEMF(vc_material + 0x2Cu);
				MaterialCurrent(11) = 1.0;
				x86_call(D3DDevice_SetMaterial, 0x00127A0Du, 1, MaterialCurrent_VA);
				ecx = g_ecx;
			}
		}
		else if (((material_flags >> 8) & 4u) == 0u)
			texture_factor = (((((x87_fist((float)x87_round(f0 * 255.0), 0x20u) << 8) + x87_fist((float)x87_round(FLOAT_AT(vc_material) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(vc_material + 4u) * 255.0), 0x20u)) << 8) + x87_fist((float)x87_round(FLOAT_AT(vc_material + 8u) * 255.0), 0x20u);
	}
	if (texture_factor != vcRenderStates(148))
	{
		vcRenderStates(148) = texture_factor;
		g_ecx = ecx;
		x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00127A25u, 1, texture_factor);
		ecx = g_ecx;
	}
	blend_enable = vcRenderStates(59);
	if ((material_flags & 1u) == 0u)
	{
		if (blend_enable != 0u)
		{
			ecx = 0x40304u;
			vcRenderStates(59) = 0u;
			g_ecx = ecx;
			g_edx = 0u;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127A66u, 0);
		}
		ebp = 1u;
	}
	else
	{
		ebp = 1u;
		if (blend_enable != 1u)
		{
			ecx = 0x40304u;
			vcRenderStates(59) = ebp;
			g_ecx = ecx;
			g_edx = ebp;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127A4Au, 0);
		}
	}
	depth_write = vcRenderStates(64);
	if ((material_flags & 2u) == 0u)
	{
		if (depth_write != ebp)
		{
			vcRenderStates(64) = ebp;
			edx = ebp;
			ecx = 0x4035Cu;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127A9Du, 0);
		}
	}
	else if (depth_write != 0u)
	{
		vcRenderStates(64) = 0u;
		edx = 0u;
		ecx = 0x4035Cu;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00127A9Du, 0);
	}
	ebx = 0x80u;
	source_blend = vcRenderStates(62);
	edx = 0x302u;
	if ((0x80u & MEM8(frame)) == 0u)
	{
		if (source_blend != edx)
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
		if (source_blend != edx)
		{
			ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127AC8u, 0);
		}
		if (vcRenderStates(63) != ebp)
		{
			vcRenderStates(63) = ebp;
			edx = ebp;
			ecx = 0x40348u;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127B0Cu, 0);
		}
	}
	alpha_ref = vcRenderStates(61);
	if ((MEM8(frame) & 8u) == 0u)
	{
		edx = 3u;
		if (alpha_ref != 3u)
		{
			vcRenderStates(61) = edx;
			ecx = 0x40340u;
			g_ecx = ecx;
			g_edx = edx;
			x86_call(D3DDevice_SetRenderState_Simple, 0x00127B3Fu, 0);
		}
	}
	else if (alpha_ref != ebx)
	{
		vcRenderStates(61) = ebx;
		edx = ebx;
		ecx = 0x40340u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00127B3Fu, 0);
	}
	if ((MEM8(frame) & 0x10u) == 0u)
	{
		ecx = vcRenderStates(147);
		eax = 0x901u;
		if (ecx != 0x901u)
		{
			vcRenderStates(147) = eax;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00127B79u, 1, eax);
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
			vcRenderStates(147) = edi;
			x86_call(D3DDevice_SetRenderState_CullMode, 0x00127B5Du, 1, edi);
			eax = g_eax;
			ecx = g_ecx;
		}
	}
	if (vc_material == edi)
	{
		if (vcRenderStates(149) != edi)
		{
			vcRenderStates(149) = edi;
			z_bias = edi;
			g_ecx = ecx;
			x86_call(D3DDevice_SetRenderState_ZBias, 0x00127BA6u, 1, z_bias);
			eax = g_eax;
			ecx = g_ecx;
		}
	}
	else
	{
		eax = MEM32(vc_material + 0x44u);
		if (eax != vcRenderStates(149))
		{
			vcRenderStates(149) = eax;
			z_bias = eax;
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
		material_instance_3 = material_4;
		material_record = vc_material;
		g_esp = g_esp + 4u;
		*p_eax = material_record;
		*p_ecx = material_instance_3;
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
			material_instance_3 = material_4;
			material_record = vc_material;
			g_esp = g_esp + 4u;
			*p_eax = material_record;
			*p_ecx = material_instance_3;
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
			material_instance_3 = material_4;
			material_record = vc_material;
			g_esp = g_esp + 4u;
			*p_eax = material_record;
			*p_ecx = material_instance_3;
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
	material_instance_3 = material_4;
	material_record = vc_material;
	g_esp = g_esp + 4u;
	*p_eax = material_record;
	*p_ecx = material_instance_3;
	RenderMaterialSetTextureFactor(p_eax, p_ecx);
}

/* Sets the cached render states 62 and 63 through vcRenderStates, calling
   D3DDevice_SetRenderState_Simple only when the cached value differs, with state 63 set to 0x303 when
   arg0 is 0 and to 1 otherwise. */
void RenderStateSetPair(uint32_t additive, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t destination_blend = 0, eax = 0, edx = 0;
	uint32_t t1 = 0;

	t1 = additive;
	eax = vcRenderStates(62);
	edx = 0x302u;
	if (t1 == 0u)
	{
		if (eax != edx)
		{
			*p_ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = *p_ecx;
			g_edx = edx;
			eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00127C51u, 0);
		}
		destination_blend = 0x303u;
	}
	else
	{
		if (eax != edx)
		{
			*p_ecx = 0x40344u;
			vcRenderStates(62) = edx;
			g_ecx = *p_ecx;
			g_edx = edx;
			eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00127C36u, 0);
		}
		destination_blend = 1u;
	}
	if (vcRenderStates(63) == destination_blend)
	{
		*p_eax = eax;
		return;
	}
	vcRenderStates(63) = destination_blend;
	g_ecx = 0x40348u;
	g_edx = destination_blend;
	eax = x86_call(D3DDevice_SetRenderState_Simple, 0x00000000u, 0);
	*p_eax = eax;
}

/* Copies the three floats at arg0 into the global color at 0x240C10, clamps each to 0..1, and applies it
   with ColorSetRenderState. */
void LevelAmbientColorSet(uint32_t color)
{
	uint32_t color_rgb = 0;
	double f0 = 0;

	color_rgb = color;
	LevelAmbientColor(0) = ColorRGB_red(color_rgb);
	f0 = (double)LevelAmbientColor(0);
	LevelAmbientColor(1) = ColorRGB_green(color_rgb);
	LevelAmbientColor(2) = ColorRGB_blue(color_rgb);
	if (!(f0 < 0.0f))
	{
		if ((double)LevelAmbientColor(0) > 1.0)
			LevelAmbientColor(0) = 1.0;
	}
	else
		LevelAmbientColor(0) = 0.0f;
	if (!((double)LevelAmbientColor(1) < 0.0f))
	{
		if ((double)LevelAmbientColor(1) > 1.0)
			LevelAmbientColor(1) = 1.0;
	}
	else
		LevelAmbientColor(1) = 0.0f;
	if ((double)LevelAmbientColor(2) < 0.0f)
	{
		LevelAmbientColor(2) = 0.0f;
		ColorSetRenderState(LevelAmbientColor_VA);
		return;
	}
	if ((double)LevelAmbientColor(2) > 1.0)
		LevelAmbientColor(2) = 1.0;
	ColorSetRenderState(LevelAmbientColor_VA);
}

/* Copies the global color at 0x240C10 into the three floats at arg0. */
void LevelAmbientColorGet(uint32_t color, uint32_t *p_green, uint32_t *p_blue)
{
	uint32_t color_rgb = 0;

	color_rgb = color;
	ColorRGB_red(color_rgb) = (float)(double)LevelAmbientColor(0);
	*p_green = LevelAmbientColor_BITS(1);
	ColorRGB_green_BITS(color_rgb) = *p_green;
	*p_blue = LevelAmbientColor_BITS(2);
	ColorRGB_blue_BITS(color_rgb) = *p_blue;
}

/* Copies the three floats at arg0 into the global color at 0x1BA440, clamping each to 0..1. */
void ColorSetObjectColor(uint32_t color)
{
	uint32_t color_rgb = 0;
	double f0 = 0;

	color_rgb = color;
	ObjectColor(0) = ColorRGB_red(color_rgb);
	f0 = (double)ObjectColor(0);
	ObjectColor(1) = ColorRGB_green(color_rgb);
	ObjectColor(2) = ColorRGB_blue(color_rgb);
	if (!(f0 < 0.0f))
	{
		if ((double)ObjectColor(0) > 1.0)
			ObjectColor(0) = 1.0;
	}
	else
		ObjectColor(0) = 0.0f;
	if (!((double)ObjectColor(1) < 0.0f))
	{
		if ((double)ObjectColor(1) > 1.0)
			ObjectColor(1) = 1.0;
	}
	else
		ObjectColor(1) = 0.0f;
	if ((double)ObjectColor(2) < 0.0f)
	{
		ObjectColor(2) = 0.0f;
		return;
	}
	if ((double)ObjectColor(2) > 1.0)
		ObjectColor(2) = 1.0;
}

/* Copies the global color at 0x1BA440 into the three floats at arg0. */
void ColorGetObjectColor(uint32_t color)
{
	uint32_t color_rgb = 0;

	color_rgb = color;
	ColorRGB_red(color_rgb) = (float)(double)ObjectColor(0);
	ColorRGB_green(color_rgb) = ObjectColor(1);
	ColorRGB_blue(color_rgb) = ObjectColor(2);
}

/* Copies the three floats at arg0 into the global color at 0x1BA44C, clamping each to 0..1. */
void ColorSetVertexColor(uint32_t color)
{
	uint32_t color_rgb = 0;
	double f0 = 0;

	color_rgb = color;
	VertexColor(0) = ColorRGB_red(color_rgb);
	f0 = (double)VertexColor(0);
	VertexColor(1) = ColorRGB_green(color_rgb);
	VertexColor(2) = ColorRGB_blue(color_rgb);
	if (!(f0 < 0.0f))
	{
		if ((double)VertexColor(0) > 1.0)
			VertexColor(0) = 1.0;
	}
	else
		VertexColor(0) = 0.0f;
	if (!((double)VertexColor(1) < 0.0f))
	{
		if ((double)VertexColor(1) > 1.0)
			VertexColor(1) = 1.0;
	}
	else
		VertexColor(1) = 0.0f;
	if ((double)VertexColor(2) < 0.0f)
	{
		VertexColor(2) = 0.0f;
		return;
	}
	if ((double)VertexColor(2) > 1.0)
		VertexColor(2) = 1.0;
}

/* Packs the global color at 0x1BA44C into a 0xRRGGBB value, scaling each component by 255. */
uint32_t ColorGetPackedVertexColor(void)
{
	return x87_ftol(x87_round((double)VertexColor(2) * 255.0)) | (((x87_ftol(x87_round((double)VertexColor(0) * 255.0)) << 8) | x87_ftol(x87_round((double)VertexColor(1) * 255.0))) << 8);
}

/* Averages two 0xRRGGBB colors component-wise, masking each channel to 7 bits so no carry crosses
   channels, and returns the packed result. */
void ColorAveragePacked(uint32_t color_a, uint32_t color_b, uint32_t *p_color, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t alpha_sum = 0, color = 0, half_a = 0, half_b = 0;

	half_b = color_b >> 1;
	half_a = color_a >> 1;
	color = ((half_b & 0x7F0000u) + (half_a & 0x7F0000u)) | ((half_b & 0x7Fu) + (half_a & 0x7Fu));
	alpha_sum = (half_b & 0x7F000000u) + (half_a & 0x7F000000u);
	half_a &= 0x7F00u;
	half_b = (half_b & 0x7F00u) + half_a;
	color = color | alpha_sum | half_b;
	*p_color = color;
	*p_ecx = half_b;
	*p_edx = half_a;
}

/* creates a vertex buffer with VertexBufferCreate(0x19000u, 0x24u) and stores it in the global at
   0x248D38. */
uint32_t VertexBufferCreateGlobal(uint32_t edx)
{
	uint32_t ignored = 0, vertex_buffer_global = 0;

	VertexBufferCreate(0x19000u, 0x24u, &vertex_buffer_global, &ignored, &edx);
	VertexBufferGlobal = vertex_buffer_global;
	return vertex_buffer_global;
}

/* releases the vertex buffer held in the global at 0x248D38 with D3DResourceReleaseIfSet and clears that
   global. */
uint32_t VertexBufferReleaseGlobal(uint32_t edx)
{
	uint32_t eax = 0;

	D3DResourceReleaseIfSet(VertexBufferGlobal, &eax, &edx);
	VertexBufferGlobal = 0u;
	return eax;
}

/* Pops the render-state stack at 0x1B9CAC through vcRenderSetState and the texture-stage-state stack at
   0x1B9CB0 through vcRenderSetTextureStageState, decrementing each counter. */
void vcRenderRestoreStateStacks(uint32_t *p_stack_top, uint32_t *p_ecx, uint32_t *p_edi)
{
	uint32_t render_state_stack_index = 0, stack_top = 0;
	uint32_t t1 = 0, t2 = 0;

	render_state_stack_index = vcRenderStateStackTop;
	if ((int32_t)render_state_stack_index >= 0)
	{
		do
		{
			*p_ecx = RenderStateSave_value(RenderStateStack(render_state_stack_index));
			vcRenderSetState(RenderStateSave_state(RenderStateStack(render_state_stack_index)), *p_ecx);
			t1 = vcRenderStateStackTop - 1u;
			render_state_stack_index = t1;
			vcRenderStateStackTop = render_state_stack_index;
		} while ((int32_t)t1 >= 0);
	}
	stack_top = vcTextureStageStateStackTop;
	if ((int32_t)stack_top < 0)
	{
		*p_stack_top = stack_top;
		return;
	}
	do
	{
		stack_top = (stack_top * 3u) << 2;
		vcRenderSetTextureStageState(MEM32(stack_top + TextureStageStateStack_VA), MEM32(stack_top + TextureStageSave_state_VA(TextureStageStateStack_VA)), MEM32(stack_top + TextureStageSave_value_VA(TextureStageStateStack_VA)));
		*p_ecx = g_ecx;
		t2 = vcTextureStageStateStackTop - 1u;
		stack_top = t2;
		vcTextureStageStateStackTop = stack_top;
	} while ((int32_t)t2 >= 0);
	*p_stack_top = stack_top;
}

/* Marks every vertex shader slot recorded in the loaded list as unloaded, then resets
   vcVertexShaderLoadedCount and vcVertexShaderNextAddress to zero and returns the previous count. */
uint32_t VertexShaderResetLoadedList(void)
{
	uint32_t edx = 0, loaded_count = 0, vertex_shader_loaded_slot_index = 0;

	loaded_count = vcVertexShaderLoadedCount;
	edx = 0u;
	vertex_shader_loaded_slot_index = 0u;
	if (loaded_count > 0u)
	{
		do
		{
			VertexShaderSlot_loaded(VertexShaderSlots(VertexShaderLoadedSlots(vertex_shader_loaded_slot_index))) = edx;
			vertex_shader_loaded_slot_index++;
		} while (vertex_shader_loaded_slot_index < loaded_count);
	}
	vcVertexShaderLoadedCount = edx;
	vcVertexShaderNextAddress = edx;
	return loaded_count;
}

/* Returns the D3D vertex shader handle at the base of the vertex shader slot array (0x2BF480) for the
   given slot index. */
uint32_t VertexShaderGetHandle(uint32_t slot)
{
	return VertexShaderSlot_handle(VertexShaderSlots(slot));
}

/* Releases the vcObjects stored at 0x248D6C and 0x248D74 with vcObjectRelease and clears those globals
   together with 0x248D70. */
uint32_t IconTexoverObjectsRelease(uint32_t edx)
{
	vcObjectRelease(CreditsMeshObject);
	vcObjectRelease(CreditsOverlayTexture);
	CreditsMeshTexture = 0u;
	CreditsOverlayTexture = 0u;
	CreditsMeshObject = 0u;
	return edx;
}

/* Deletes each of the three vertex shaders at 0x2BF480, 0x2BF490 and 0x2BF4A0 with
   D3DDevice_DeleteVertexShader and zeroes their state blocks. */
void VertexShaderDeleteAll(uint32_t *p_shader_handle, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t shader_handle = 0;

	shader_handle = VertexShaderSlot_handle(VertexShaderSlots(0));
	if (shader_handle != 0u && VertexShaderSlot_size(VertexShaderSlots(0)) != 0u)
	{
		g_edx = edx;
		x86_call(D3DDevice_DeleteVertexShader, 0x00137419u, 1, shader_handle);
		edx = g_edx;
		VertexShaderSlot_handle(VertexShaderSlots(0)) = 0u;
		VertexShaderSlot_size(VertexShaderSlots(0)) = 0u;
		VertexShaderSlot_address(VertexShaderSlots(0)) = 0u;
		VertexShaderSlot_loaded(VertexShaderSlots(0)) = 0u;
	}
	shader_handle = VertexShaderSlot_handle(VertexShaderSlots(1));
	if (shader_handle != 0u && VertexShaderSlot_size(VertexShaderSlots(1)) != 0u)
	{
		g_edx = edx;
		x86_call(D3DDevice_DeleteVertexShader, 0x00137448u, 1, shader_handle);
		edx = g_edx;
		VertexShaderSlot_handle(VertexShaderSlots(1)) = 0u;
		VertexShaderSlot_size(VertexShaderSlots(1)) = 0u;
		VertexShaderSlot_address(VertexShaderSlots(1)) = 0u;
		VertexShaderSlot_loaded(VertexShaderSlots(1)) = 0u;
	}
	shader_handle = VertexShaderSlot_handle(VertexShaderSlots(2));
	if (shader_handle != 0u && VertexShaderSlot_size(VertexShaderSlots(2)) != 0u)
	{
		x86_call(D3DDevice_DeleteVertexShader, 0x0013747Bu, 1, shader_handle);
		shader_handle = g_eax;
		edx = 0u;
		VertexShaderSlot_handle(VertexShaderSlots(2)) = 0u;
		VertexShaderSlot_size(VertexShaderSlots(2)) = 0u;
		VertexShaderSlot_address(VertexShaderSlots(2)) = 0u;
		VertexShaderSlot_loaded(VertexShaderSlots(2)) = 0u;
	}
	*p_shader_handle = shader_handle;
	*p_edx = edx;
}

/* Loads the vertex shader of the given slot with D3DDevice_LoadVertexShader when the slot is not already
   loaded, flushing the loaded list via VertexShaderResetLoadedList if vcVertexShaderNextAddress would
   exceed the budget, and records the slot in the loaded list. */
uint32_t VertexShaderLoadSlot(uint32_t edx, uint32_t slot)
{
	uint32_t load_address = 0, slot_2 = 0, vertex_shader_loaded_slot_index = 0, vertex_shader_slot = 0;

	slot_2 = slot;
	vertex_shader_slot = VertexShaderSlots(slot_2);
	if (VertexShaderSlot_loaded(vertex_shader_slot) != 0u)
		return edx;
	if (VertexShaderSlot_size(vertex_shader_slot) + vcVertexShaderNextAddress > 0x88u)
		VertexShaderResetLoadedList();
	x86_call(D3DDevice_LoadVertexShader, 0x001374DCu, 2, VertexShaderSlot_handle(vertex_shader_slot), vcVertexShaderNextAddress);
	load_address = vcVertexShaderNextAddress;
	edx = VertexShaderSlot_size(vertex_shader_slot);
	VertexShaderSlot_address(vertex_shader_slot) = load_address;
	vcVertexShaderNextAddress = load_address + edx;
	vertex_shader_loaded_slot_index = vcVertexShaderLoadedCount;
	VertexShaderLoadedSlots(vertex_shader_loaded_slot_index) = slot_2;
	VertexShaderSlot_loaded(vertex_shader_slot) = 1u;
	vcVertexShaderLoadedCount = vertex_shader_loaded_slot_index + 1u;
	return edx;
}

/* Ensures the vertex shader slot is loaded via VertexShaderLoadSlot and, when its handle is not
   vcVertexShaderCurrent, selects it with D3DDevice_SelectVertexShader. */
uint32_t VertexShaderSelectSlot(uint32_t edx, uint32_t slot)
{
	uint32_t shader_handle = 0, slot_2 = 0, vertex_shader_slot = 0;

	slot_2 = slot;
	vertex_shader_slot = VertexShaderSlots(slot_2);
	if (VertexShaderSlot_loaded(vertex_shader_slot) == 0u)
		edx = VertexShaderLoadSlot(edx, slot_2);
	shader_handle = VertexShaderSlot_handle(vertex_shader_slot);
	if (vcVertexShaderCurrent != shader_handle)
	{
		x86_call(D3DDevice_SelectVertexShader, 0x00137544u, 2, shader_handle, VertexShaderSlot_address(vertex_shader_slot));
		edx = VertexShaderSlot_handle(vertex_shader_slot);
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
	uint32_t current_shader = 0, shader_2 = 0;

	current_shader = vcVertexShaderCurrent;
	shader_2 = shader;
	if (current_shader != shader_2)
	{
		ecx = VertexShaderResetLoadedList();
		g_ecx = ecx;
		x86_call(D3DDevice_SetVertexShader, 0x00137569u, 1, shader_2);
		current_shader = g_eax;
		ecx = g_ecx;
		vcVertexShaderCurrent = shader_2;
	}
	*p_eax = current_shader;
	*p_ecx = ecx;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} D3DDeviceCreateShaders_Locals;

/* Creates vertex shaders and a pixel shader via D3DDevice_CreateVertexShader and
   D3DDevice_CreatePixelShader, storing their handles and sizes with D3DDevice_GetVertexShaderSize in
   globals. */
uint32_t D3DDeviceCreateShaders(uint32_t edx)
{
	D3DDeviceCreateShaders_Locals *local = NULL;
	uint32_t edx_2 = 0, esi = 0, frame = 0, handle = 0, hresult = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (D3DDeviceCreateShaders_Locals *)XBOX_PTR(frame);
	esi = 0u;
	VertexShaderSlot_handle(VertexShaderSlots(0)) = 0u;
	VertexShaderSlot_size(VertexShaderSlots(0)) = 0u;
	VertexShaderSlot_address(VertexShaderSlots(0)) = 0u;
	local->at_0 = 0u;
	local->at_4 = 0u;
	VertexShaderSlot_loaded(VertexShaderSlots(0)) = 0u;
	g_edx = edx;
	x86_call(D3DDevice_CreateVertexShader, 0x00137979u, 4, VertexShaderGeometryDeclaration_VA, 0x1BADF0u, frame, 0u);
	hresult = g_eax;
	if (hresult == 0u)
	{
		handle = local->at_0;
		VertexShaderSlot_handle(VertexShaderSlots(0)) = handle;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137991u, 2, handle, frame + 4u);
		VertexShaderSlot_size(VertexShaderSlots(0)) = local->at_4;
	}
	VertexShaderSlot_handle(VertexShaderSlots(1)) = 0u;
	edx_2 = frame + 4u;
	VertexShaderSlot_size(VertexShaderSlots(1)) = 0u;
	VertexShaderSlot_address(VertexShaderSlots(1)) = 0u;
	local->at_4 = esi;
	local->at_0 = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(1)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x001379D1u, 4, VertexShaderGeometryDeclaration_VA, CachedObjectPassVertexShader_VA, edx_2, esi);
	hresult = g_eax;
	edx_2 = g_edx;
	if (hresult == 0u)
	{
		handle = local->at_4;
		VertexShaderSlot_handle(VertexShaderSlots(1)) = handle;
		x86_call(D3DDevice_GetVertexShaderSize, 0x001379E9u, 2, handle, frame);
		edx_2 = local->at_0;
		VertexShaderSlot_size(VertexShaderSlots(1)) = edx_2;
	}
	VertexShaderSlot_handle(VertexShaderSlots(2)) = 0u;
	VertexShaderSlot_size(VertexShaderSlots(2)) = 0u;
	VertexShaderSlot_address(VertexShaderSlots(2)) = 0u;
	local->at_4 = esi;
	local->at_0 = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(2)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137A26u, 4, VertexShaderGeometryDeclaration_VA, TexturedGridVertexShader_VA, frame + 4u, esi);
	hresult = g_eax;
	if (hresult == 0u)
	{
		handle = local->at_4;
		VertexShaderSlot_handle(VertexShaderSlots(2)) = handle;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137A3Eu, 2, handle, frame);
		VertexShaderSlot_size(VertexShaderSlots(2)) = local->at_0;
	}
	VertexShaderSlot_handle(VertexShaderSlots(3)) = 0u;
	edx_2 = frame + 4u;
	VertexShaderSlot_size(VertexShaderSlots(3)) = 0u;
	VertexShaderSlot_address(VertexShaderSlots(3)) = 0u;
	local->at_4 = esi;
	local->at_0 = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(3)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137A7Eu, 4, VertexShaderMeshDeclaration_VA, MeshVertexShader_VA, edx_2, esi);
	hresult = g_eax;
	edx_2 = g_edx;
	if (hresult == 0u)
	{
		handle = local->at_4;
		VertexShaderSlot_handle(VertexShaderSlots(3)) = handle;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137A96u, 2, handle, frame);
		edx_2 = local->at_0;
		VertexShaderSlot_size(VertexShaderSlots(3)) = edx_2;
	}
	VertexShaderSlot_handle(VertexShaderSlots(4)) = 0u;
	VertexShaderSlot_size(VertexShaderSlots(4)) = 0u;
	VertexShaderSlot_address(VertexShaderSlots(4)) = 0u;
	local->at_4 = esi;
	local->at_0 = esi;
	VertexShaderSlot_loaded(VertexShaderSlots(4)) = 0u;
	g_edx = edx_2;
	x86_call(D3DDevice_CreateVertexShader, 0x00137AD3u, 4, VertexShaderMeshDeclaration_VA, MeshScaledVertexShader_VA, frame + 4u, esi);
	hresult = g_eax;
	edx_2 = g_edx;
	if (hresult == 0u)
	{
		handle = local->at_4;
		edx_2 = frame;
		VertexShaderSlot_handle(VertexShaderSlots(4)) = handle;
		g_edx = edx_2;
		x86_call(D3DDevice_GetVertexShaderSize, 0x00137AECu, 2, handle, edx_2);
		edx_2 = g_edx;
		VertexShaderSlot_size(VertexShaderSlots(4)) = local->at_0;
	}
	x86_rep_stos32(VertexShaderLoadedSlots_VA, 0u, 8u);
	g_edx = edx_2;
	x86_call(D3DDevice_CreatePixelShader, 0x00137B13u, 2, CreditsPixelShaderDefinition_VA, CreditsPixelShader_VA);
	edx_2 = g_edx;
	g_esp = g_esp + 8u;
	return edx_2;
}

/* Sets the render state global at 0x1BB3D8 to -1 and zeroes the matching field of every live entry in
   the table at 0x2BDEF8. */
void RenderStateCacheReset(void)
{
	uint32_t vertex_buffer_set_used_ptr = 0;

	RenderCacheResetMark = 0xFFFFFFFFu;
	vertex_buffer_set_used_ptr = VertexBufferSet_used_VA(VertexBufferSets_VA);
	do
	{
		if (MEM32(vertex_buffer_set_used_ptr - 4u) != 0u)
			MEM32(vertex_buffer_set_used_ptr) = 0u;
		vertex_buffer_set_used_ptr += 0x28u;
	} while ((int32_t)vertex_buffer_set_used_ptr < 0x2BE038);
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t batch_count;
	uint32_t at_10;
} VertexArrayCopyToPositionColorUv_Locals;

/* Copies vertices of position, normal and texture coordinates (0x20 bytes) into vertices of position,
   color and texture coordinates (0x18 bytes), the normal dropped and the color white (0xFFFFFFFF), 256
   at a time through the stack: MeshLockVertexBuffer copies set 4's vertices into set 3's with it. */
void VertexArrayCopyToPositionColorUv(uint32_t source, uint32_t destination, uint32_t vertex_count)
{
	VertexArrayCopyToPositionColorUv_Locals *local = NULL;
	uint32_t batch_count = 0, batch_end = 0, destination_size = 0, frame = 0, remaining_count = 0, source_cursor = 0, vertex_cursor = 0;
	uint32_t stack_1FFFF8 = 0, stack_1FFFFC = 0, stack_200000 = 0;

	g_esp = g_esp - 0x3818u;
	frame = g_esp;
	local = (VertexArrayCopyToPositionColorUv_Locals *)XBOX_PTR(frame);
	stack_200000 = source;
	stack_1FFFFC = destination;
	stack_1FFFF8 = vertex_count;
	batch_count = vertex_count;
	if (batch_count == 0u)
	{
		g_esp = g_esp + 0x3818u;
		return;
	}
	local->at_10 = frame + 0x1814u;
	local->at_0[2] = frame + 0x14u;
	for (;;)
	{
		if ((int32_t)batch_count >= 0x100)
		{
			local->at_0[1] = 0x100u;
			batch_count = local->at_0[1];
		}
		else
			local->at_0[1] = batch_count;
		destination_size = batch_count * 3u;
		batch_count = batch_count << 5;
		destination_size = destination_size << 3;
		batch_end = frame + 0x14u + destination_size;
		local->at_0[0] = batch_count;
		local->batch_count = batch_count;
		x86_rep_movs32(local->at_10, stack_200000, local->batch_count >> 2);
		if (frame + 0x14u != batch_end)
		{
			vertex_cursor = frame + 0x1Cu;
			source_cursor = frame + 0x181Cu;
			do
			{
				MEM32(vertex_cursor - 8u) = MEM32(source_cursor - 8u);
				MEM32(vertex_cursor - 4u) = MEM32(source_cursor - 4u);
				MEM32(vertex_cursor) = MEM32(source_cursor);
				MEM32(vertex_cursor + 8u) = MEM32(source_cursor + 0x10u);
				MEM32(vertex_cursor + 0xCu) = MEM32(source_cursor + 0x14u);
				MEM32(vertex_cursor + 4u) = 0xFFFFFFFFu;
				vertex_cursor += 0x18u;
				source_cursor += 0x20u;
			} while (vertex_cursor - 8u != batch_end);
			batch_count = local->at_0[0];
		}
		local->at_0[0] = destination_size;
		x86_rep_movs32(stack_1FFFFC, local->at_0[2], local->at_0[0] >> 2);
		remaining_count = stack_1FFFF8 - local->at_0[1];
		stack_1FFFF8 = remaining_count;
		stack_200000 = stack_200000 + batch_count;
		stack_1FFFFC = stack_1FFFFC + destination_size;
		if (remaining_count == 0u)
			break;
		batch_count = remaining_count;
	}
	g_esp = g_esp + 0x3818u;
}

/* Creates a vertex buffer of arg0 * arg1 bytes with D3DDevice_CreateVertexBuffer2 and returns the handle
   through p_eax. */
void VertexBufferCreate(uint32_t vertex_count, uint32_t stride, uint32_t *p_vertex_buffer, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t vertex_count_2 = 0;

	vertex_count_2 = vertex_count;
	if (vertex_count_2 == 0u)
	{
		*p_vertex_buffer = 0u;
		return;
	}
	g_edx = *p_edx;
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D743u, 1, vertex_count_2 * stride);
	*p_vertex_buffer = g_eax;
	*p_ecx = g_ecx;
	*p_edx = g_edx;
}

/* Releases a D3D resource (D3DResource_Release) when its pointer is set (not null) and does nothing when
   it is 0. The vertex-buffer releases of the sky, the water and the space scene, and
   vcMeshFreeResources, use it. */
void D3DResourceReleaseIfSet(uint32_t resource, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t result = 0;

	result = resource;
	if (result != 0u)
	{
		g_edx = *p_edx;
		x86_call(D3DResource_Release, 0x0013D75Eu, 1, result);
		result = g_eax;
		*p_edx = g_edx;
	}
	*p_eax = result;
}

/* Sets stream source 0 to arg0 with stride arg1 through D3DDevice_SetStreamSource when the cached value
   at 0x248DB8 differs, then stores arg0 in 0x248DB8. */
void VertexStreamSourceSetCached(uint32_t buffer, uint32_t stride)
{
	uint32_t buffer_2 = 0, stride_2 = 0;

	buffer_2 = buffer;
	if (VertexStreamCurrent != buffer_2)
	{
		stride_2 = stride;
		x86_call(D3DDevice_SetStreamSource, 0x0013D77Bu, 3, 0u, buffer_2, stride_2);
		VertexStreamCurrent = buffer_2;
	}
}

/* Selects the vertex buffer at the slot's +0x24 index and sets stream source 0 with the slot's +0x20
   stride through D3DDevice_SetStreamSource when it differs from the cached 0x248DB8. */
void VertexBufferSetStream(uint32_t slot)
{
	uint32_t ignored = 0, ignored_2 = 0, vertex_buffer_set = 0, vertex_stream_current = 0;

	vertex_buffer_set = slot * 5u * 8u + VertexBufferSets_VA;
	if ((uint32_t)vcVertexShaderInUse != 0u)
		VertexShaderSetCurrent(VertexBufferSet_shader(vertex_buffer_set), &ignored, &ignored_2);
	vertex_stream_current = VertexBufferSet_buffers(vertex_buffer_set)[(int32_t)((uint32_t)VertexBufferSet_current(vertex_buffer_set))];
	if (VertexStreamCurrent != vertex_stream_current)
	{
		x86_call(D3DDevice_SetStreamSource, 0x0013D7CFu, 3, 0u, vertex_stream_current, VertexBufferSet_stride(vertex_buffer_set));
		VertexStreamCurrent = vertex_stream_current;
	}
}

/* Locks the slot's current D3D vertex buffer with D3DVertexBuffer_Lock2 and returns a pointer for arg1
   vertices at the current offset, storing the starting vertex index in arg2 and advancing or cycling the
   buffer. */
uint32_t VertexBufferLockSpace(uint32_t slot, uint32_t vertex_count, uint32_t start_out)
{
	uint32_t buffer_set = 0, byte_offset = 0, ecx = 0, is_static = 0, next_buffer = 0, vertex_count_2 = 0, vertex_pointer = 0;

	vertex_count_2 = vertex_count;
	buffer_set = slot * 5u;
	is_static = MEM32(buffer_set * 8u + VertexBufferSet_is_static_VA(VertexBufferSets_VA));
	buffer_set = buffer_set * 8u + VertexBufferSets_VA;
	ecx = 0u;
	if (is_static != 0u)
	{
		if ((int32_t)MEM32(buffer_set + 0x1Cu) <= (int32_t)(MEM32(buffer_set + 0x18u) + vertex_count_2))
			return 0u;
		byte_offset = MEM32(buffer_set + 0x20u) * MEM32(buffer_set + 0x18u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, MEM32(buffer_set + MEM32(buffer_set + 0x24u) * 4u), ecx);
		vertex_pointer = g_eax;
		MEM32(start_out) = MEM32(buffer_set + 0x18u);
		vertex_pointer += byte_offset;
		MEM32(buffer_set + 0x18u) = MEM32(buffer_set + 0x18u) + vertex_count_2;
		return vertex_pointer;
	}
	if ((int32_t)(MEM32(buffer_set + 0x18u) + vertex_count_2) < (int32_t)MEM32(buffer_set + 0x1Cu))
	{
		ecx = 0x20u;
		byte_offset = MEM32(buffer_set + 0x20u) * MEM32(buffer_set + 0x18u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, MEM32(buffer_set + MEM32(buffer_set + 0x24u) * 4u), ecx);
		vertex_pointer = g_eax;
		MEM32(start_out) = MEM32(buffer_set + 0x18u);
		vertex_pointer += byte_offset;
		MEM32(buffer_set + 0x18u) = MEM32(buffer_set + 0x18u) + vertex_count_2;
		return vertex_pointer;
	}
	next_buffer = MEM32(buffer_set + 0x24u) + 1u;
	MEM32(buffer_set + 0x18u) = ecx;
	MEM32(buffer_set + 0x24u) = next_buffer;
	if ((int32_t)next_buffer <= 3)
	{
		byte_offset = MEM32(buffer_set + 0x20u) * MEM32(buffer_set + 0x18u);
		x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, MEM32(buffer_set + MEM32(buffer_set + 0x24u) * 4u), ecx);
		vertex_pointer = g_eax;
		MEM32(start_out) = MEM32(buffer_set + 0x18u);
		vertex_pointer += byte_offset;
		MEM32(buffer_set + 0x18u) = MEM32(buffer_set + 0x18u) + vertex_count_2;
		return vertex_pointer;
	}
	MEM32(buffer_set + 0x24u) = ecx;
	byte_offset = MEM32(buffer_set + 0x20u) * MEM32(buffer_set + 0x18u);
	x86_call(D3DVertexBuffer_Lock2, 0x0013D84Eu, 2, MEM32(buffer_set + MEM32(buffer_set + 0x24u) * 4u), ecx);
	vertex_pointer = g_eax;
	MEM32(start_out) = MEM32(buffer_set + 0x18u);
	vertex_pointer += byte_offset;
	MEM32(buffer_set + 0x18u) = MEM32(buffer_set + 0x18u) + vertex_count_2;
	return vertex_pointer;
}

/* When the slot's +0x14 flag is set, locks its first D3D vertex buffer with D3DVertexBuffer_Lock2 and
   returns a pointer to vertex arg2 at the buffer's stride. */
uint32_t VertexBufferLockVertex(uint32_t slot, uint32_t vertex_index)
{
	uint32_t buffer_set = 0, is_static = 0, vertex = 0, vertex_offset = 0;

	buffer_set = slot * 5u;
	is_static = MEM32(buffer_set * 8u + VertexBufferSet_is_static_VA(VertexBufferSets_VA));
	buffer_set = buffer_set * 8u + VertexBufferSets_VA;
	if (is_static == 0u)
		return 0u;
	vertex_offset = MEM32(buffer_set + 0x20u) * vertex_index;
	x86_call(D3DVertexBuffer_Lock2, 0x0013D89Fu, 2, MEM32(buffer_set), 0u);
	vertex = g_eax;
	vertex += vertex_offset;
	return vertex;
}

/* Makes the renderer's vertex buffers: four of 512 KB, four of 384 KB, one of 768 KB, one of 4 MB, and
   one more. */
uint32_t vcRenderBuffersInit(uint32_t edx)
{
	uint32_t buffer = 0, buffer_cursor = 0, esi = 0;

	x86_rep_stos32(VertexBufferSets_VA, 0u, 0x50u);
	buffer_cursor = VertexBufferSets(1);
	esi = 0u;
	do
	{
		MEM32(buffer_cursor) = esi;
		g_edx = edx;
		x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D8DCu, 1, 0x80000u);
		buffer = g_eax;
		edx = g_edx;
		MEM32(buffer_cursor) = buffer;
		buffer_cursor += 4u;
	} while ((int32_t)buffer_cursor < 0x2BDF18);
	VertexBufferSet_capacity(VertexBufferSets(1)) = 0x4000u;
	VertexBufferSet_stride(VertexBufferSets(1)) = 0x20u;
	VertexBufferSet_used(VertexBufferSets(1)) = esi;
	VertexBufferSet_shader(VertexBufferSets(1)) = 0x112u;
	VertexBufferSet_is_static(VertexBufferSets(1)) = esi;
	VertexBufferSet_current(VertexBufferSets(1)) = esi;
	buffer_cursor = VertexBufferSets(2);
	do
	{
		MEM32(buffer_cursor) = esi;
		g_edx = edx;
		x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D92Cu, 1, 0x60000u);
		buffer = g_eax;
		edx = g_edx;
		MEM32(buffer_cursor) = buffer;
		buffer_cursor += 4u;
	} while ((int32_t)buffer_cursor < 0x2BDF40);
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
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D98Cu, 1, 0xC0000u);
	buffer = g_eax;
	edx = g_edx;
	VertexBufferSet_shader(VertexBufferSets(3)) = 0x142u;
	VertexBufferSet_buffers(VertexBufferSets(3))[0] = buffer;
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
	x86_call(D3DDevice_CreateVertexBuffer2, 0x0013D9E4u, 1, 0x400000u);
	buffer = g_eax;
	edx = g_edx;
	VertexBufferSet_is_static(VertexBufferSets(4)) = 1u;
	VertexBufferSet_used(VertexBufferSets(4)) = esi;
	VertexBufferSet_current(VertexBufferSets(4)) = esi;
	VertexBufferSet_buffers(VertexBufferSets(4))[0] = buffer;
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
	uint32_t buffer = 0, ebx = 0, i = 0, vertex_buffer_set = 0;

	vertex_buffer_set = VertexBufferSets_VA;
	ebx = 0u;
	do
	{
		i = 0u;
		do
		{
			buffer = MEM32(vertex_buffer_set + i * 4u);
			if (buffer != ebx)
			{
				g_edx = edx;
				x86_call(D3DResource_Release, 0x0013DA3Fu, 1, buffer);
				edx = g_edx;
			}
			i++;
		} while ((int32_t)i < 4);
		MEM32(vertex_buffer_set + 0x1Cu) = ebx;
		MEM32(vertex_buffer_set + 0x20u) = ebx;
		MEM32(vertex_buffer_set + 0x18u) = ebx;
		MEM32(vertex_buffer_set + 0x24u) = ebx;
		vertex_buffer_set += 0x28u;
	} while ((int32_t)vertex_buffer_set < 0x2BE020);
	return VertexBufferReleaseGlobal(edx);
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint32_t at_14;
} VertexBufferFillPositionColorUv_Locals;

/* Fills vertex buffer set 2 with vertices of 0x18 bytes from up to three arrays: the positions (arg1,
   three floats each), the texture coordinates (arg2, two floats each, when given) and the colors (arg3,
   one D3DCOLOR each, when given), in groups of up to 256 (VertexBufferLockSpace); then sets the vertex
   shader and stream for the set and answers the first vertex's index. SceneDrawIndexedGeometry,
   vcObjectDraw, MeshDrawIndexed and RenderCachedObjectGeometry use it, as
   VertexBufferFillPositionNormalUv for set 1. */
uint32_t VertexBufferFillPositionColorUv(uint32_t vertex_count, uint32_t positions, uint32_t uvs, uint32_t colours)
{
	VertexBufferFillPositionColorUv_Locals *local = NULL;
	uint32_t batch_count = 0, batch_count_2 = 0, batch_count_3 = 0, batch_end = 0, colour_cursor = 0, eax = 0, first_vertex = 0, frame = 0, ignored = 0, ignored_2 = 0, position_cursor = 0, remaining_count = 0, uv_cursor = 0, uv_cursor_2 = 0, vertex_cursor = 0, vertex_stream_current = 0, vertices = 0;
	uint32_t uv_cursor_3 = 0, positions_2 = 0, stack = 0;

	g_esp = g_esp - 0x181Cu;
	frame = g_esp;
	local = (VertexBufferFillPositionColorUv_Locals *)XBOX_PTR(frame);
	stack = vertex_count;
	positions_2 = positions;
	uv_cursor_3 = uvs;
	remaining_count = vertex_count;
	local->at_14 = 0xFFFFFFFFu;
	vertices = VertexBufferLockSpace(2u, remaining_count, frame + 0x14u);
	colour_cursor = colours;
	local->at_0[0] = vertices;
	if (colour_cursor == 0u)
	{
		uv_cursor = uv_cursor_3;
		if (uv_cursor == 0u)
		{
			if (remaining_count != 0u)
			{
				local->at_0[4] = frame + 0x18u;
				position_cursor = positions_2;
				for (;;)
				{
					vertex_cursor = frame + 0x18u;
					batch_count_2 = remaining_count;
					if ((int32_t)remaining_count >= 0x100)
						batch_count_2 = 0x100u;
					local->at_0[1] = batch_count_2;
					batch_count_2 = (batch_count_2 * 3u) << 3;
					batch_end = frame + 0x18u + batch_count_2;
					if (frame + 0x18u != batch_end)
					{
						do
						{
							MEMF(vertex_cursor) = Vector3_x(position_cursor);
							MEMF(vertex_cursor + 4u) = Vector3_y(position_cursor);
							MEMF(vertex_cursor + 8u) = Vector3_z(position_cursor);
							vertex_cursor += 0x18u;
							position_cursor += 0xCu;
						} while (vertex_cursor != batch_end);
					}
					stack = remaining_count - local->at_0[1];
					local->at_0[2] = batch_count_2;
					x86_rep_movs32(local->at_0[0], local->at_0[4], local->at_0[2] >> 2);
					local->at_0[0] = local->at_0[0] + batch_count_2;
					if (stack == 0u)
						break;
					remaining_count = stack;
				}
			}
		}
		else if (remaining_count != 0u)
		{
			position_cursor = positions_2;
			local->at_0[4] = frame + 0x18u;
			for (;;)
			{
				batch_count_3 = remaining_count;
				if ((int32_t)remaining_count >= 0x100)
					batch_count_3 = 0x100u;
				local->at_0[1] = batch_count_3;
				batch_count_3 = (batch_count_3 * 3u) << 3;
				batch_end = frame + 0x18u + batch_count_3;
				local->at_0[3] = batch_count_3;
				if (frame + 0x18u != batch_end)
				{
					vertex_cursor = frame + 0x20u;
					do
					{
						MEMF(vertex_cursor - 8u) = Vector3_x(position_cursor);
						MEMF(vertex_cursor - 4u) = Vector3_y(position_cursor);
						MEMF(vertex_cursor) = Vector3_z(position_cursor);
						MEM32(vertex_cursor + 8u) = MEM32(uv_cursor);
						MEM32(vertex_cursor + 0xCu) = MEM32(uv_cursor + 4u);
						vertex_cursor += 0x18u;
						position_cursor += 0xCu;
						uv_cursor += 8u;
					} while (vertex_cursor - 8u != batch_end);
					remaining_count = stack;
				}
				stack = remaining_count - local->at_0[1];
				local->at_0[2] = batch_count_3;
				x86_rep_movs32(local->at_0[0], local->at_0[4], local->at_0[2] >> 2);
				local->at_0[0] = local->at_0[0] + local->at_0[3];
				if (stack == 0u)
					break;
				remaining_count = stack;
			}
		}
	}
	else
	{
		uv_cursor_2 = uv_cursor_3;
		if (uv_cursor_2 == 0u)
		{
			if (remaining_count != 0u)
			{
				local->at_0[4] = frame + 0x18u;
				position_cursor = positions_2;
				for (;;)
				{
					batch_count = remaining_count;
					if ((int32_t)remaining_count >= 0x100)
						batch_count = 0x100u;
					local->at_0[1] = batch_count;
					batch_count = (batch_count * 3u) << 3;
					batch_end = frame + 0x18u + batch_count;
					local->at_0[3] = batch_count;
					if (frame + 0x18u != batch_end)
					{
						vertex_cursor = frame + 0x20u;
						do
						{
							MEMF(vertex_cursor - 8u) = Vector3_x(position_cursor);
							MEMF(vertex_cursor - 4u) = Vector3_y(position_cursor);
							MEMF(vertex_cursor) = Vector3_z(position_cursor);
							MEM32(vertex_cursor + 4u) = MEM32(colour_cursor);
							vertex_cursor += 0x18u;
							position_cursor += 0xCu;
							colour_cursor += 4u;
						} while (vertex_cursor - 8u != batch_end);
						batch_count = local->at_0[3];
					}
					stack = remaining_count - local->at_0[1];
					local->at_0[2] = batch_count;
					x86_rep_movs32(local->at_0[0], local->at_0[4], local->at_0[2] >> 2);
					local->at_0[0] = local->at_0[0] + local->at_0[3];
					if (stack == 0u)
						break;
					remaining_count = stack;
				}
			}
		}
		else if (remaining_count != 0u)
		{
			local->at_0[4] = frame + 0x18u;
			position_cursor = positions_2;
			for (;;)
			{
				batch_count = remaining_count;
				if ((int32_t)remaining_count >= 0x100)
					batch_count = 0x100u;
				local->at_0[1] = batch_count;
				batch_count = (batch_count * 3u) << 3;
				local->at_0[3] = batch_count;
				batch_count += frame + 0x18u;
				local->at_0[2] = batch_count;
				if (frame + 0x18u != batch_count)
				{
					vertex_cursor = frame + 0x20u;
					do
					{
						MEMF(vertex_cursor - 8u) = Vector3_x(position_cursor);
						MEMF(vertex_cursor - 4u) = Vector3_y(position_cursor);
						MEMF(vertex_cursor) = Vector3_z(position_cursor);
						MEM32(vertex_cursor + 8u) = MEM32(uv_cursor_2);
						MEM32(vertex_cursor + 0xCu) = MEM32(uv_cursor_2 + 4u);
						MEM32(vertex_cursor + 4u) = MEM32(colour_cursor);
						vertex_cursor += 0x18u;
						position_cursor += 0xCu;
						colour_cursor += 4u;
						uv_cursor_2 += 8u;
					} while (vertex_cursor - 8u != local->at_0[2]);
					uv_cursor_3 = uv_cursor_2;
				}
				eax = local->at_0[3];
				stack = remaining_count - local->at_0[1];
				local->at_0[2] = eax;
				x86_rep_movs32(local->at_0[0], local->at_0[4], local->at_0[2] >> 2);
				local->at_0[0] = local->at_0[0] + eax;
				if (stack == 0u)
					break;
				uv_cursor_2 = uv_cursor_3;
				remaining_count = stack;
			}
		}
	}
	if ((uint32_t)vcVertexShaderInUse != 0u)
		VertexShaderSetCurrent(VertexBufferSet_shader(VertexBufferSets(2)), &ignored, &ignored_2);
	vertex_stream_current = MEM32(VertexBufferSet_current(VertexBufferSets(2)) * 4u + VertexBufferSets(2));
	if (VertexStreamCurrent != vertex_stream_current)
	{
		x86_call(D3DDevice_SetStreamSource, 0x0013DDA2u, 3, 0u, vertex_stream_current, VertexBufferSet_stride(VertexBufferSets(2)));
		VertexStreamCurrent = vertex_stream_current;
	}
	first_vertex = local->at_14;
	g_esp = g_esp + 0x181Cu;
	return first_vertex;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
} VertexBufferFillPositionNormalUv_Locals;

/* Fills vertex buffer set 1 with the vertices of three arrays: the position, the normal and, when arg3
   is given, the texture coordinates of each, 0x20 bytes a vertex, in groups of up to 256
   (VertexBufferLockSpace); answers the first vertex's index. SceneDrawIndexedGeometry, vcObjectDraw,
   MeshDrawIndexed and RenderCachedObjectGeometry use it. */
uint32_t VertexBufferFillPositionNormalUv(uint32_t count, uint32_t positions, uint32_t normals, uint32_t uvs)
{
	VertexBufferFillPositionNormalUv_Locals *local = NULL;
	uint32_t batch_count = 0, batch_end = 0, batch_size = 0, eax = 0, first_vertex = 0, frame = 0, ignored = 0, ignored_2 = 0, normal_cursor = 0, position_cursor = 0, uv_cursor = 0, vertex_count = 0, vertex_cursor = 0, vertex_stream_current = 0, vertices = 0;
	uint32_t uv_cursor_2 = 0, normals_2 = 0, positions_2 = 0, stack = 0;

	g_esp = g_esp - 0x201Cu;
	frame = g_esp;
	local = (VertexBufferFillPositionNormalUv_Locals *)XBOX_PTR(frame);
	stack = count;
	positions_2 = positions;
	normals_2 = normals;
	uv_cursor_2 = uvs;
	vertex_count = count;
	local->at_C[0] = 0xFFFFFFFFu;
	vertices = VertexBufferLockSpace(1u, vertex_count, frame + 0xCu);
	uv_cursor = uvs;
	local->at_0[0] = vertices;
	if (uv_cursor == 0u)
	{
		if (vertex_count != 0u)
		{
			normal_cursor = normals_2;
			local->at_C[1] = frame + 0x18u;
			position_cursor = positions_2;
			for (;;)
			{
				batch_count = vertex_count;
				if ((int32_t)vertex_count >= 0x100)
					batch_count = 0x100u;
				batch_size = batch_count << 5;
				batch_end = frame + 0x18u + batch_size;
				local->at_0[1] = batch_count;
				local->at_C[2] = batch_size;
				if (frame + 0x18u != batch_end)
				{
					vertex_cursor = frame + 0x20u;
					do
					{
						MEMF(vertex_cursor - 8u) = Vector3_x(position_cursor);
						MEMF(vertex_cursor - 4u) = Vector3_y(position_cursor);
						MEMF(vertex_cursor) = Vector3_z(position_cursor);
						MEMF(vertex_cursor + 4u) = Vector3_x(normal_cursor);
						MEMF(vertex_cursor + 8u) = Vector3_y(normal_cursor);
						MEMF(vertex_cursor + 0xCu) = Vector3_z(normal_cursor);
						vertex_cursor += 0x20u;
						position_cursor += 0xCu;
						normal_cursor += 0xCu;
					} while (vertex_cursor - 8u != batch_end);
					batch_count = local->at_0[1];
				}
				stack = stack - batch_count;
				local->at_0[2] = batch_size;
				x86_rep_movs32(local->at_0[0], local->at_C[1], local->at_0[2] >> 2);
				local->at_0[0] = local->at_0[0] + local->at_C[2];
				if (stack == 0u)
					break;
				vertex_count = stack;
			}
		}
	}
	else if (vertex_count != 0u)
	{
		normal_cursor = normals_2;
		local->at_C[1] = frame + 0x18u;
		position_cursor = positions_2;
		for (;;)
		{
			if ((int32_t)vertex_count >= 0x100)
				vertex_count = 0x100u;
			local->at_0[1] = vertex_count;
			vertex_count = vertex_count << 5;
			eax = frame + 0x18u + vertex_count;
			local->at_C[2] = vertex_count;
			local->at_0[2] = eax;
			if (frame + 0x18u != eax)
			{
				vertex_cursor = frame + 0x20u;
				do
				{
					MEMF(vertex_cursor - 8u) = Vector3_x(position_cursor);
					MEMF(vertex_cursor - 4u) = Vector3_y(position_cursor);
					MEMF(vertex_cursor) = Vector3_z(position_cursor);
					MEMF(vertex_cursor + 4u) = Vector3_x(normal_cursor);
					MEMF(vertex_cursor + 8u) = Vector3_y(normal_cursor);
					MEMF(vertex_cursor + 0xCu) = Vector3_z(normal_cursor);
					MEM32(vertex_cursor + 0x10u) = MEM32(uv_cursor);
					MEM32(vertex_cursor + 0x14u) = MEM32(uv_cursor + 4u);
					vertex_cursor += 0x20u;
					position_cursor += 0xCu;
					normal_cursor += 0xCu;
					uv_cursor += 8u;
				} while (vertex_cursor - 8u != local->at_0[2]);
				uv_cursor_2 = uv_cursor;
			}
			stack = stack - local->at_0[1];
			local->at_0[2] = vertex_count;
			x86_rep_movs32(local->at_0[0], local->at_C[1], local->at_0[2] >> 2);
			local->at_0[0] = local->at_0[0] + local->at_C[2];
			if (stack == 0u)
				break;
			uv_cursor = uv_cursor_2;
			vertex_count = stack;
		}
	}
	if ((uint32_t)vcVertexShaderInUse != 0u)
		VertexShaderSetCurrent(VertexBufferSet_shader(VertexBufferSets(1)), &ignored, &ignored_2);
	vertex_stream_current = MEM32(VertexBufferSet_current(VertexBufferSets(1)) * 4u + VertexBufferSets(1));
	if (VertexStreamCurrent != vertex_stream_current)
	{
		x86_call(D3DDevice_SetStreamSource, 0x0013DFC1u, 3, 0u, vertex_stream_current, VertexBufferSet_stride(VertexBufferSets(1)));
		VertexStreamCurrent = vertex_stream_current;
	}
	first_vertex = local->at_C[0];
	g_esp = g_esp + 0x201Cu;
	return first_vertex;
}

typedef volatile struct
{
	uint8_t gap_0[16];
	uint32_t at_10[2];
} RenderToTexture_Locals;

/* Sets the render target to the surface of the texture at 0x248DBC, clears it, sets the viewport via
   vcRectSet and vcScreenSetViewport, calls RenderMaterialBind and LightEnableFromObjectLists, then
   restores the previous render target and viewport and releases the surfaces with D3DResource_Release. */
void RenderToTexture(uint32_t camera, uint32_t object_handle, uint32_t world_transform, uint32_t view_transform)
{
	RenderToTexture_Locals *local = NULL;
	uint32_t camera_3 = 0, ecx = 0, edx = 0, fill_material = 0, frame = 0, ignored = 0, ignored_3 = 0, object_handle_2 = 0, object_record = 0, previous_depth = 0, previous_target = 0, shadow_surface = 0, surface = 0, vc_object_cache_data = 0;
	uint32_t view_transform_2 = 0, world_transform_2 = 0, object_record_2 = 0, camera_4 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (RenderToTexture_Locals *)XBOX_PTR(frame);
	camera_4 = camera;
	world_transform_2 = world_transform;
	view_transform_2 = view_transform;
	object_handle_2 = object_handle;
	if (object_handle_2 != vcObjectCacheHandle)
	{
		if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
			object_record_2 = 0u;
		else
		{
			vcObjectCacheHandle = object_handle_2;
			vc_object_cache_data = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			object_record_2 = vc_object_cache_data;
		}
	}
	else
		object_record_2 = vcObjectCacheData;
	if (ShadowMaterialsMade == 0u)
	{
		g_esp = g_esp + 0x34u;
		return;
	}
	surface = x86_call(D3DDevice_GetRenderTarget2, 0x0013E5CFu, 0);
	previous_target = surface;
	surface = x86_call(D3DDevice_GetDepthStencilSurface2, 0x0013E5D6u, 0);
	previous_depth = surface;
	surface = x86_call(D3DTexture_GetSurfaceLevel2, 0x0013E5E6u, 2, ShadowRenderTexture, 0u);
	shadow_surface = surface;
	x86_call(D3DDevice_SetRenderTarget, 0x0013E5F0u, 2, shadow_surface, 0u);
	ecx = g_ecx;
	g_ecx = ecx;
	x86_call(D3DDevice_Clear, 0x0013E604u, 6, 0u, 0u, 0xF0u, 0u, 0u, 0u);
	vcRectSet(frame, 1u, 1u, 0x1FEu, 0x1FEu);
	vcScreenSetViewport(frame);
	camera_3 = camera_4;
	fill_material = ShadowFillMaterial;
	local->at_10[1] = 0u;
	local->at_10[0] = fill_material;
	RenderMaterialBind(frame + 0x10u, camera_3, &ignored, &ignored_3);
	LightEnableFromObjectLists(0u, 0u, 0u);
	ViewTransformSet(view_transform_2);
	WorldTransformSet(world_transform_2);
	object_record = object_record_2;
	if (MEM16(object_record + 0xDEu) == 0xCu)
		vcObjectDraw(MEM32(object_record + 0xDCu));
	ViewTransformSet(camera_3 + 0x1D0u);
	WorldTransformSet(camera_3 + 0x150u);
	x86_call(D3DDevice_SetRenderTarget, 0x0013E6B1u, 2, previous_target, previous_depth);
	vcScreenSetViewport(camera_3 + 0x2C0u);
	edx = g_edx;
	g_edx = edx;
	x86_call(D3DResource_Release, 0x0013E6C6u, 1, previous_target);
	edx = g_edx;
	g_edx = edx;
	x86_call(D3DResource_Release, 0x0013E6CCu, 1, previous_depth);
	edx = g_edx;
	g_edx = edx;
	x86_call(D3DResource_Release, 0x0013E6D2u, 1, shadow_surface);
	g_esp = g_esp + 0x34u;
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint32_t at_14[5];
	uint32_t at_28[4];
	float at_38[3];
	uint32_t at_44;
	float at_48[3];
	uint32_t at_54;
	float at_58[3];
	uint32_t at_64;
	float at_68[3];
	uint32_t at_74;
	uint8_t gap_78[12];
	uint32_t at_84;
} RenderCachedObjectGeometry_Locals;

/* Renders indexed-vertex geometry batches for cached objects, resolving
   vcObjectCacheHandle/vcObjectCacheData entries, setting vertex shader constants and render states, and
   calling D3DDevice_DrawIndexedVertices for each entry (with an extra scaled pass). */
uint32_t RenderCachedObjectGeometry(uint32_t camera, uint32_t item)
{
	RenderCachedObjectGeometry_Locals *local = NULL;
	uint32_t base_index = 0, cached_handle = 0, camera_2 = 0, camera_3 = 0, colour_arg2 = 0, colour_base = 0, colour_op = 0, constant_vector = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, d3_d_dirty_flags_3 = 0, draw_record = 0, eax = 0, ebx = 0, edx = 0, element_count = 0, esi = 0, first_part_vertex = 0, first_vertex = 0, fog_mode = 0, fog_mode_2 = 0, frame = 0, group = 0, i = 0, ignored = 0, ignored_2 = 0, lod_count = 0, lod_distance = 0, lod_first_part = 0, mesh = 0, mesh_part = 0, model = 0, model_2 = 0, next_element = 0, next_group = 0, object = 0, positions = 0, render_state_stack_index = 0, sort_handle = 0, stage1_colour_op = 0, stage_stack_top = 0, texture_stage_state_stack_offset = 0, uv = 0, uv_base = 0, value = 0, value_2 = 0, vc_class = 0, vc_mesh = 0, vc_object_cache_data = 0, vertex_offset = 0;
	uint32_t stack_14C = 0, stack = 0, lod_first_part_2 = 0, stack_158 = 0, stack_15C = 0, group_2 = 0, mesh_2 = 0, stack_168 = 0, item_2 = 0, camera_4 = 0;

	g_esp = g_esp - 0x148u;
	frame = g_esp;
	local = (RenderCachedObjectGeometry_Locals *)XBOX_PTR(frame);
	camera_4 = camera;
	item_2 = item;
	cached_handle = vcObjectCacheHandle;
	draw_record = item;
	object = DrawRecord_object(draw_record);
	ebx = 0u;
	if (object != cached_handle)
	{
		if (object == ebx || (object & ~0xFFFFFFu) != 0u)
		{
			model = vcObjectCacheData;
			stack_168 = ebx;
		}
		else
		{
			cached_handle = object;
			vc_class = vcClassByType(object >> 16);
			vcObjectCacheHandle = cached_handle;
			model = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = model;
			stack_168 = model;
		}
		model_2 = stack_168;
	}
	else
	{
		model = vcObjectCacheData;
		model_2 = model;
		stack_168 = model_2;
	}
	sort_handle = DrawRecord_sort_handle(draw_record);
	if (sort_handle != cached_handle)
	{
		if (sort_handle == ebx || (sort_handle & ~0xFFFFFFu) != 0u)
		{
			g_esp = g_esp + 0x148u;
			return model;
		}
		vcObjectCacheHandle = sort_handle;
		model = vcClassByType(sort_handle >> 16);
		vc_object_cache_data = MEM32((sort_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(model));
		vcObjectCacheData = vc_object_cache_data;
		stack_15C = vc_object_cache_data;
	}
	else
		stack_15C = model;
	if (stack_15C == ebx)
	{
		g_esp = g_esp + 0x148u;
		return model;
	}
	local->at_0[4] = DrawRecord_sort_handle(draw_record);
	camera_3 = camera;
	RenderMaterialBind(model_2 + DrawRecord_part(draw_record) * 9u * 4u + 0x47Cu, camera_3, &ignored, &ignored_2);
	LightEnableFromObjectLists(ebx, ebx, ebx);
	fog_mode = vcRenderStates(93);
	vcVertexShaderInUse = ebx;
	if (fog_mode != ebx)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__RenderState(93) = ebx;
	}
	local->at_38[0] = vcSceneObject_rotation(model_2)[0];
	local->at_38[1] = vcSceneObject_rotation(model_2)[3];
	local->at_38[2] = vcSceneObject_rotation(model_2)[6];
	local->at_44 = 0u;
	local->at_48[0] = vcSceneObject_rotation(model_2)[1];
	local->at_48[1] = vcSceneObject_rotation(model_2)[4];
	local->at_48[2] = vcSceneObject_rotation(model_2)[7];
	local->at_54 = 0u;
	local->at_58[0] = vcSceneObject_rotation(model_2)[2];
	local->at_58[1] = vcSceneObject_rotation(model_2)[5];
	local->at_58[2] = vcSceneObject_rotation(model_2)[8];
	local->at_64 = 0u;
	local->at_68[0] = Vector3_x(vcSceneObject_position_VA(model_2));
	local->at_68[1] = Vector3_y(vcSceneObject_position_VA(model_2));
	local->at_68[2] = Vector3_z(vcSceneObject_position_VA(model_2));
	local->at_74 = 0x3F800000u;
	group = vcMultiSubObject_groups(model_2);
	group_2 = group;
	stack = ebx;
	if (vcMultiSubObject_group_count(model_2) <= (int32_t)ebx)
	{
		fog_mode_2 = vcRenderStates(93);
		model = 3u;
		vcVertexShaderInUse = 1u;
		if (fog_mode_2 != 3u)
		{
			d3_d_dirty_flags_3 = D3D__DirtyFlags | 0x2000u;
			vcRenderStates(93) = model;
			D3D__DirtyFlags = d3_d_dirty_flags_3;
			D3D__RenderState(93) = model;
		}
		g_esp = g_esp + 0x148u;
		return model;
	}
	do
	{
		object = vcMultiSubGroup_object(group);
		if (object != ebx && (((uint8_t)vcMultiSubGroup_flags(group)) & 4u) == 0u)
		{
			if (object != vcObjectCacheHandle)
			{
				if ((object & ~0xFFFFFFu) != 0u)
					mesh_2 = ebx;
				else
				{
					vcObjectCacheHandle = object;
					vc_mesh = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
					vcObjectCacheData = vc_mesh;
					mesh_2 = vc_mesh;
				}
				mesh = mesh_2;
			}
			else
			{
				mesh = vcObjectCacheData;
				mesh_2 = mesh;
			}
			lod_count = vcMesh_lod_count(mesh);
			lod_first_part = 0u;
			i = 0u;
			if ((int32_t)lod_count > 0)
			{
				lod_distance = mesh + 0x18u;
				do
				{
					if (FLOAT_AT(lod_distance) < 0.0f || FLOAT_AT(lod_distance) > (double)DrawRecord_depth(item_2))
						break;
					lod_first_part += vcMesh_lod_range_count(mesh);
					lod_distance += 4u;
					i++;
				} while ((int32_t)i < (int32_t)lod_count);
				model_2 = stack_168;
			}
			if ((int32_t)lod_first_part < vcMesh_range_count(mesh))
			{
				element_count = vcMultiSubGroup_element_count(group);
				local->at_14[4] = vcMultiSubGroup_bone(group);
				stack_14C = 0u;
				if ((int32_t)element_count > 0)
				{
					lod_first_part = (lod_first_part * 3u) << 3;
					lod_first_part_2 = lod_first_part;
					stack_158 = group + 0x10u;
					do
					{
						if (local->at_0[4] == MaterialInstance_material(stack_158))
						{
							mesh_part = vcMesh_index_ranges(mesh) + lod_first_part;
							if ((vcMesh_flags(mesh) & 1u) == 0u)
							{
								VertexBufferSetStream(vcMesh_vertex_buffer_set(mesh));
								base_index = vcMesh_first_vertex(mesh) + MeshIndexRange_first_vertex(mesh_part);
							}
							else
							{
								first_part_vertex = MeshIndexRange_first_vertex(mesh_part);
								uv_base = vcMesh_texture_coordinates(mesh);
								vertex_offset = (first_part_vertex * 3u) << 2;
								uv = 0u;
								positions = vcMultiSubGroup_skinned_positions(group_2) + vertex_offset;
								if (uv_base != 0u)
									uv = uv_base + first_part_vertex * 8u;
								colour_base = vcMesh_colors(mesh);
								if (colour_base == 0u)
								{
									first_vertex = VertexBufferFillPositionNormalUv(MeshIndexRange_vertex_count(mesh_part), positions, vcMultiSubGroup_skinned_normals(group_2) + vertex_offset, uv);
									base_index = first_vertex;
								}
								else
								{
									first_vertex = VertexBufferFillPositionColorUv(MeshIndexRange_vertex_count(mesh_part), positions, uv, colour_base + first_part_vertex * 4u);
									base_index = first_vertex;
								}
							}
							if ((vcMesh_flags(mesh) & 1u) == 0u)
								MatrixMultiply4x4(frame + 0x88u, (local->at_14[4] << 6) + MEM32(stack_168 + 0xD0u), frame + 0x38u);
							else
							{
								x86_rep_movs32(frame + 0x88u, frame + 0x38u, 0x10u);
								mesh = mesh_2;
							}
							camera_2 = camera_4;
							Matrix4x4MultiplyTransposed(frame + 0xC8u, frame + 0x88u, camera_2 + 0x210u);
							g_ecx = 0x60u;
							g_edx = frame + 0xC8u;
							x86_call(D3DDevice_SetVertexShaderConstant4, 0x00140B64u, 0);
							Matrix4x4MultiplyTransposed(frame + 0x108u, frame + 0x88u, camera_2 + 0x150u);
							esi = 0xCu;
							g_ecx = 0x6Cu;
							g_edx = frame + 0x108u;
							x86_call(D3DDevice_SetVertexShaderConstantNotInline, 0x00140B9Au, 1, 0xCu);
							local->at_28[0] = 0u;
							local->at_28[1] = 0x3F800000u;
							local->at_28[2] = 0x40000000u;
							local->at_28[3] = 0x3F000000u;
							g_ecx = 0x66u;
							g_edx = frame + 0x28u;
							x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140BC8u, 0);
							local->at_0[0] = 0xBF800000u;
							local->at_0[1] = 0xBF800000u;
							local->at_0[2] = 0x3F800000u;
							local->at_84 = 0u;
							Vector3Normalize(frame);
							Matrix4x4TransformVector(frame + 0x78u, frame, frame + 0x88u);
							ColorGetObjectColor(frame + 0x14u);
							colour_arg2 = vcRenderTextureStageStates(15);
							eax = 0u;
							local->at_14[3] = MEM32(stack_15C + 0x30u);
							if (colour_arg2 != 0u)
							{
								d3_d_dirty_flags_3 = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(15) = eax;
								D3D__DirtyFlags = d3_d_dirty_flags_3;
								D3D__TextureState(15) = eax;
							}
							if (vcRenderTextureStageStates(19) != eax)
							{
								d3_d_dirty_flags_3 = D3D__DirtyFlags | 0x800u;
								vcRenderTextureStageStates(19) = eax;
								D3D__DirtyFlags = d3_d_dirty_flags_3;
								D3D__TextureState(19) = eax;
							}
							g_ecx = 0x64u;
							g_edx = frame + 0x14u;
							x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140C83u, 0);
							constant_vector = frame + 0x78u;
							g_ecx = 0x65u;
							g_edx = constant_vector;
							x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140C94u, 0);
							VertexShaderSelectSlot(constant_vector, 0u);
							x86_call(D3DDevice_SetIndices, 0x00140CA6u, 2, 0u, base_index);
							x86_call(D3DDevice_DrawIndexedVertices, 0x00140CB5u, 3, 5u, MeshIndexRange_index_count(mesh_part), MeshIndexRange_indices(mesh_part));
							if ((MEM8(stack_15C + 0x38u) & 2u) == 0u && x87_round((double)Camera_field_of_view(camera_4) * (double)DrawRecord_depth(item_2)) < 3e+02)
							{
								local->at_14[0] = 0u;
								local->at_14[1] = 0u;
								local->at_14[2] = 0u;
								local->at_14[3] = 0x3F800000u;
								local->at_0[0] = 0x3D75C28Fu;
								local->at_0[1] = 0u;
								local->at_0[2] = 0u;
								local->at_0[3] = 0u;
								g_ecx = 0x64u;
								g_edx = frame + 0x14u;
								x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140D39u, 0);
								constant_vector = frame;
								g_ecx = 0x65u;
								g_edx = constant_vector;
								x86_call(D3DDevice_SetVertexShaderConstant1, 0x00140D47u, 0);
								VertexShaderSelectSlot(constant_vector, 1u);
								colour_op = vcRenderTextureStageStates(12);
								value = vcRenderStates(147);
								stage_stack_top = vcTextureStageStateStackTop + 1u;
								texture_stage_state_stack_offset = (stage_stack_top * 3u) << 2;
								stage_stack_top++;
								vcTextureStageStateStackTop = stage_stack_top;
								MEM32(texture_stage_state_stack_offset + TextureStageStateStack_VA) = 0u;
								stage_stack_top = (stage_stack_top * 3u) << 2;
								MEM32(texture_stage_state_stack_offset + TextureStageSave_state_VA(TextureStageStateStack_VA)) = esi;
								MEM32(texture_stage_state_stack_offset + TextureStageSave_value_VA(TextureStageStateStack_VA)) = colour_op;
								stage1_colour_op = vcRenderTextureStageStates(44);
								MEM32(stage_stack_top + TextureStageStateStack_VA) = 1u;
								MEM32(stage_stack_top + TextureStageSave_state_VA(TextureStageStateStack_VA)) = esi;
								value_2 = vcRenderStates(57);
								MEM32(stage_stack_top + TextureStageSave_value_VA(TextureStageStateStack_VA)) = stage1_colour_op;
								render_state_stack_index = vcRenderStateStackTop + 1u;
								RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x39u;
								RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value_2;
								render_state_stack_index++;
								RenderStateSave_state(RenderStateStack(render_state_stack_index)) = 0x93u;
								vcRenderStateStackTop = render_state_stack_index;
								RenderStateSave_value(RenderStateStack(render_state_stack_index)) = value;
								eax = 3u;
								if (colour_op != 3u)
								{
									d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(12) = eax;
									D3D__DirtyFlags = d3_d_dirty_flags;
									D3D__TextureState(12) = eax;
								}
								if (stage1_colour_op != eax)
								{
									d3_d_dirty_flags_3 = D3D__DirtyFlags | 0x800u;
									vcRenderTextureStageStates(44) = eax;
									D3D__DirtyFlags = d3_d_dirty_flags_3;
									D3D__TextureState(44) = eax;
								}
								edx = 0x201u;
								if (value_2 != 0x201u)
								{
									vcRenderStates(57) = edx;
									g_ecx = 0x40354u;
									g_edx = edx;
									x86_call(D3DDevice_SetRenderState_Simple, 0x00140E3Bu, 0);
								}
								eax = 0x900u;
								if (vcRenderStates(147) != 0x900u)
								{
									vcRenderStates(147) = eax;
									x86_call(D3DDevice_SetRenderState_CullMode, 0x00140E55u, 1, eax);
								}
								x86_call(D3DDevice_DrawIndexedVertices, 0x00140E64u, 3, 5u, MeshIndexRange_index_count(mesh_part), MeshIndexRange_indices(mesh_part));
								vcRenderRestoreStateStacks(&ignored, &ignored_2, &mesh);
							}
							group = group_2;
							model_2 = stack_168;
						}
						lod_first_part = lod_first_part_2 + 0x18u;
						next_element = stack_14C + 1u;
						stack_14C = next_element;
						lod_first_part_2 = lod_first_part;
						stack_158 = stack_158 + 0x24u;
					} while ((int32_t)next_element < vcMultiSubGroup_element_count(group));
				}
			}
			ebx = 0u;
		}
		group += 0x138u;
		next_group = stack + 1u;
		stack = next_group;
		group_2 = group;
	} while ((int32_t)next_group < vcMultiSubObject_group_count(model_2));
	fog_mode_2 = vcRenderStates(93);
	model = 3u;
	vcVertexShaderInUse = 1u;
	if (fog_mode_2 != 3u)
	{
		d3_d_dirty_flags_3 = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(93) = model;
		D3D__DirtyFlags = d3_d_dirty_flags_3;
		D3D__RenderState(93) = model;
	}
	g_esp = g_esp + 0x148u;
	return model;
}

/* Walks the scene objects cached through vcObjectCacheHandle/vcObjectCacheData and, for each object's
   sub-object entries (count at +0xC8, array at +0xCC), builds an index buffer via
   VertexBufferFillPositionNormalUv or VertexBufferFillPositionColorUv and draws each sub-mesh with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
void SceneDrawIndexedGeometry(uint32_t handle)
{
	bool L_140FEC = false;
	uint32_t bone = 0, colour_base = 0, esi = 0, first_index = 0, first_vertex = 0, frame = 0, group = 0, group_offset = 0, mesh = 0, mesh_part = 0, next_group = 0, next_part = 0, object = 0, positions = 0, uv_base = 0, vc_multi_sub_object = 0, vc_multi_sub_object_handle = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vertex_offset = 0;
	uint32_t stack = 0, stack_88 = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, uvs = 0, object_2 = 0, stack_B0 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	vc_multi_sub_object_handle = handle;
	if (vc_multi_sub_object_handle != vcObjectCacheHandle)
	{
		if (vc_multi_sub_object_handle == 0u || (vc_multi_sub_object_handle & ~0xFFFFFFu) != 0u)
			object_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_multi_sub_object_handle;
			vc_multi_sub_object = MEM32((vc_multi_sub_object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_multi_sub_object_handle >> 16)));
			vcObjectCacheData = vc_multi_sub_object;
			object_2 = vc_multi_sub_object;
		}
	}
	else
		object_2 = vcObjectCacheData;
	object = object_2;
	esi = 0u;
	uvs = 0u;
	Matrix4x4FromRotationAndTranslation(frame, object, object + 0x24u);
	stack_8C = 0u;
	if (vcMultiSubObject_group_count(object) <= 0)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	stack_94 = esi;
	do
	{
		group = vcMultiSubObject_groups(object);
		group_offset = stack_94;
		vc_object_cache_handle = MEM32(group + group_offset);
		group += group_offset;
		if (vc_object_cache_handle == vcObjectCacheHandle)
		{
			mesh = vcObjectCacheData;
			L_140FEC = true;
		}
		if (L_140FEC || (vc_object_cache_handle != 0u && (vc_object_cache_handle & ~0xFFFFFFu) == 0u))
		{
			if (!L_140FEC)
			{
				vcObjectCacheHandle = vc_object_cache_handle;
				vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
				vcObjectCacheData = vc_object_cache_data;
				mesh = vc_object_cache_data;
			}
			L_140FEC = false;
			if (mesh != 0u)
			{
				mesh_part = vcMesh_index_ranges(mesh);
				bone = vcMultiSubGroup_bone(group);
				stack_B0 = frame;
				if ((vcMesh_flags(mesh) & 1u) == 0u)
				{
					MatrixMultiply4x4(frame + 0x40u, (bone << 6) + vcMultiSubObject_bone_matrices(object), stack_B0);
					TransformSetOrDefault(frame + 0x40u);
				}
				else
				{
					TransformSetOrDefault(stack_B0);
					stack_88 = mesh + 0x98u;
					stack_90 = group + 0x130u;
				}
				stack = 0u;
				if (vcMultiSubGroup_element_count(group) > 0)
				{
					do
					{
						if ((vcMesh_flags(mesh) & 1u) == 0u)
						{
							VertexBufferSetStream(vcMesh_vertex_buffer_set(mesh));
							first_index = vcMesh_first_vertex(mesh) + MeshIndexRange_first_vertex(mesh_part);
						}
						else
						{
							first_vertex = MeshIndexRange_first_vertex(mesh_part);
							uv_base = MEM32(stack_88 + 0x18u);
							vertex_offset = (first_vertex * 3u) << 2;
							positions = MEM32(stack_90) + vertex_offset;
							if (uv_base != 0u)
								uvs = uv_base + first_vertex * 8u;
							colour_base = MEM32(stack_88 + 0x1Cu);
							if (colour_base == 0u)
								first_index = VertexBufferFillPositionNormalUv(MeshIndexRange_vertex_count(mesh_part), positions, MEM32(stack_90 + 4u) + vertex_offset, uvs);
							else
								first_index = VertexBufferFillPositionColorUv(MeshIndexRange_vertex_count(mesh_part), positions, uvs, colour_base + first_vertex * 4u);
						}
						x86_call(D3DDevice_SetIndices, 0x001410E4u, 2, 0u, first_index);
						x86_call(D3DDevice_DrawIndexedVertices, 0x001410F3u, 3, 5u, MeshIndexRange_index_count(mesh_part), MeshIndexRange_indices(mesh_part));
						mesh_part += 0x18u;
						next_part = stack + 1u;
						stack = next_part;
					} while ((int32_t)next_part < vcMultiSubGroup_element_count(group));
					object = object_2;
				}
			}
		}
		next_group = stack_8C + 1u;
		stack_8C = next_group;
		stack_94 = stack_94 + 0x138u;
	} while ((int32_t)next_group < vcMultiSubObject_group_count(object));
	g_esp = g_esp + 0x80u;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8[4];
	union { uint32_t u; float f; } at_18[2];
	uint32_t at_20[3];
	uint32_t at_2C[2];
	union { uint32_t u; float f; } at_34[2];
	uint8_t gap_3C[12];
	union { uint32_t u; float f; } at_48[2];
	uint32_t at_50[2];
	union { uint32_t u; float f; } at_58[2];
	uint8_t gap_60[24];
	float at_78;
	uint8_t gap_7C[12];
	uint32_t at_88[3];
	union { uint32_t u; float f; } at_94;
	uint32_t at_98;
	union { uint32_t u; float f; } at_9C;
	uint32_t at_A0[3];
	union { uint32_t u; float f; } at_AC[3];
	uint32_t at_B8[3];
	float at_C4;
	uint32_t at_C8[3];
	uint8_t gap_D4[12];
	uint32_t at_E0;
	float at_E4[2];
	uint32_t view_z;
	uint32_t color;
	union { uint32_t u; float f; } at_F4;
	uint32_t at_F8;
	float at_FC[2];
	uint32_t view_z_2;
	uint32_t color_2;
	float at_10C;
	uint32_t at_110;
	float at_114[2];
	uint32_t view_z_3;
	uint32_t color_3;
	union { uint32_t u; float f; } at_124;
	float at_128;
	float at_12C[2];
	uint32_t view_z_4;
	uint32_t color_4;
	uint32_t at_13C;
	union { uint32_t u; float f; } at_140;
	float at_144[2];
	uint32_t at_14C;
	uint32_t color_5;
	uint32_t u0;
	uint32_t v0;
	float at_15C[2];
	uint32_t near_z;
	uint32_t color_6;
	uint32_t u1;
	uint32_t v0_2;
	float at_174[2];
	uint32_t near_z_2;
	uint32_t color_7;
	uint32_t u1_2;
	uint32_t v1;
	float at_18C[2];
	uint32_t near_z_3;
	uint32_t color_8;
	uint32_t u0_2;
	uint32_t v1_2;
	float at_1A4[2];
	uint32_t far_z;
	uint32_t color_9;
	uint32_t u0_3;
	uint32_t v0_3;
	float at_1BC[2];
	uint32_t far_z_2;
	uint32_t color_10;
	uint32_t u1_3;
	uint32_t v0_4;
	float at_1D4[2];
	uint32_t far_z_3;
	uint32_t color_11;
	uint32_t u1_4;
	uint32_t v1_3;
	float at_1EC[2];
	uint32_t far_z_4;
	uint32_t color_12;
	uint32_t u0_4;
	uint32_t v1_4;
} vcBeamParticleSystemDraw_Locals;

/* Draws a beam particle system's live beams as quads turned to the camera (stretched from tail to head
   where the system says so), each faded by its age and with its frame of the texture sheet. */
uint32_t vcBeamParticleSystemDraw(uint32_t camera, uint32_t item)
{
	vcBeamParticleSystemDraw_Locals *local = NULL;
	bool L_14463D = false;
	uint8_t edx = 0, system_flags = 0;
	uint32_t age = 0, atlas_columns = 0, atlas_columns_2 = 0, atlas_rows = 0, axis = 0, axis_2 = 0, camera_2 = 0, camera_3 = 0, camera_5 = 0, clipped_point = 0, color = 0, color_2 = 0, column = 0, corner = 0, eax = 0, ebx = 0, fade_frames = 0, fade_in_frames = 0, fade_out_frames = 0, far_z = 0, far_z_2 = 0, frame = 0, frame_count = 0, frame_count_2 = 0, frame_index = 0, frames_left = 0, from_camera = 0, from_camera_2 = 0, ignored = 0, ignored_2 = 0, near_z = 0, near_z_2 = 0, object = 0, particle = 0, particle_system = 0, perpendicular = 0, perpendicular_2 = 0, perpendicular_3 = 0, point_y = 0, point_z = 0, position = 0, segment = 0, segment_2 = 0, side = 0, side_2 = 0, tail_position = 0, triangle_count = 0, triangle_count_2 = 0, u0 = 0, u0_2 = 0, u0_3 = 0, u1 = 0, u1_2 = 0, v0 = 0, v0_2 = 0, v1 = 0, v1_2 = 0, vertex_count = 0, vertex_count_2 = 0, vertex_cursor = 0, vertices = 0, view_end = 0, view_end_2 = 0, view_rotation = 0, view_rotation_2 = 0, view_start = 0, view_start_2 = 0, view_start_3 = 0, view_z = 0;
	uint32_t camera_6 = 0;
	uint8_t t9 = 0;
	uint32_t t1 = 0, t7 = 0, t8 = 0;
	double f0 = 0, f1 = 0, f2 = 0, ignored64 = 0, size = 0, x = 0, y = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0;

	g_esp = g_esp - 0x228u;
	frame = g_esp;
	local = (vcBeamParticleSystemDraw_Locals *)XBOX_PTR(frame);
	camera_6 = camera;
	object = DrawRecord_object(item);
	ebx = 0u;
	if (object != vcObjectCacheHandle)
	{
		if (object == ebx || (object & ~0xFFFFFFu) != 0u)
			local->at_50[0] = ebx;
		else
		{
			vcObjectCacheHandle = object;
			object = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = object;
			local->at_50[0] = object;
		}
		particle_system = local->at_50[0];
	}
	else
	{
		particle_system = vcObjectCacheData;
		local->at_50[0] = particle_system;
	}
	t1 = vcBeamParticle_next(vcBeamParticleSystem_particles(particle_system));
	local->at_88[0] = ebx;
	local->at_88[2] = ebx;
	if (t1 == ebx)
	{
		g_esp = g_esp + 0x228u;
		return object;
	}
	fade_out_frames = vcBeamParticleSystem_fade_out_ms(particle_system);
	local->at_C8[0] = fade_out_frames;
	if (fade_out_frames == ebx)
		local->at_AC[1].u = 0u;
	else
	{
		local->at_34[1].u = fade_out_frames;
		f0 = (double)(int32_t)local->at_34[1].u;
		if ((int32_t)fade_out_frames < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_AC[1].f = (float)x87_round(255.0 / f0);
	}
	fade_in_frames = vcBeamParticleSystem_fade_in_ms(particle_system);
	local->at_B8[2] = fade_in_frames;
	if (fade_in_frames == ebx)
		local->at_AC[2].u = 0u;
	else
	{
		local->at_34[1].u = fade_in_frames;
		f0 = (double)(int32_t)local->at_34[1].u;
		if ((int32_t)fade_in_frames < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_AC[2].f = (float)x87_round(255.0 / f0);
	}
	atlas_columns_2 = vcBeamParticleSystem_frames_across(particle_system);
	atlas_rows = vcBeamParticleSystem_frames_down(particle_system);
	frame_count = atlas_columns_2 * atlas_rows;
	local->at_B8[1] = frame_count;
	if ((int32_t)frame_count <= 1)
	{
		local->at_94.u = 0x3F800000u;
		local->at_9C.u = 0x3F800000u;
	}
	else
	{
		local->at_34[1].u = atlas_columns_2;
		f0 = (double)(int32_t)local->at_34[1].u;
		if ((int32_t)atlas_columns_2 < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_34[1].u = atlas_rows;
		local->at_94.f = (float)x87_round(1.0 / f0);
		f0 = (double)(int32_t)local->at_34[1].u;
		if ((int32_t)atlas_rows < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_9C.f = (float)x87_round(1.0 / f0);
	}
	vertices = VertexBufferLockSpace(2u, (vcBeamParticleSystem_live_count(particle_system) * 3u) << 2, frame);
	particle = vcBeamParticle_next(vcBeamParticleSystem_particles(particle_system));
	local->at_50[1] = vertices;
	local->at_98 = particle;
	if (particle != ebx)
	{
		local->at_C8[1] = frame + 8u;
		camera_2 = camera_6;
		local->at_E0 = frame + 0x3Cu;
		local->at_C8[2] = frame + 0x3Cu;
		local->at_B8[0] = camera_2 + 0xCu;
		for (;;)
		{
			size = (double)vcBeamParticle_size(particle);
			f1 = (double)(int32_t)vcBeamParticle_life_left_ms(particle);
			local->at_4.u = particle + 4u;
			f1 = x87_round(1.0 - x87_round(f1 / (double)(int32_t)vcBeamParticle_life_ms(particle)));
			f2 = x87_round(x87_round(x87_round(f1 * (double)vcBeamParticleSystem_end_size_scale(particle_system)) * size) + x87_round(x87_round(1.0 - f1) * size));
			local->at_78 = (float)f2;
			local->at_58[1].f = (float)f2;
			position = local->at_4.u;
			camera_3 = camera_6;
			from_camera = local->at_E0;
			y = x87_round((double)Vector3_y(position) - (double)Camera_position(camera_3)[1]);
			t2 = x87_round((double)Vector3_z(position) - (double)Camera_position(camera_3)[2]);
			Vector3_x(from_camera) = (float)x87_round((double)Vector3_x(position) - (double)Camera_position(camera_3)[0]);
			Vector3_y(from_camera) = (float)y;
			Vector3_z(from_camera) = (float)t2;
			local->at_4.u = local->at_B8[0];
			view_start = local->at_C8[1];
			view_rotation_2 = local->at_4.u;
			from_camera_2 = local->at_C8[2];
			t3 = x87_round((double)Matrix3x3_zx(view_rotation_2) * (double)Vector3_z(from_camera_2));
			t4 = x87_round((double)Matrix3x3_zy(view_rotation_2) * (double)Vector3_z(from_camera_2));
			y = x87_round(t4 + x87_round(x87_round((double)Matrix3x3_yy(view_rotation_2) * (double)Vector3_y(from_camera_2)) + x87_round((double)Matrix3x3_xy(view_rotation_2) * (double)Vector3_x(from_camera_2))));
			t5 = x87_round((double)Matrix3x3_zz(view_rotation_2) * (double)Vector3_z(from_camera_2));
			t6 = x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yz(view_rotation_2) * (double)Vector3_y(from_camera_2)) + x87_round((double)Matrix3x3_xz(view_rotation_2) * (double)Vector3_x(from_camera_2))));
			Vector3_x(view_start) = (float)x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yx(view_rotation_2) * (double)Vector3_y(from_camera_2)) + x87_round((double)Matrix3x3_xx(view_rotation_2) * (double)Vector3_x(from_camera_2))));
			Vector3_y(view_start) = (float)y;
			Vector3_z(view_start) = (float)t6;
			do
			{
				do
				{
					if (L_14463D || L_14463D || (((uint8_t)vcBeamParticleSystem_flags(particle_system)) & 2u) == 0u)
					{
						if (L_14463D || L_14463D || !(x87_float(local->at_8[2]) < (double)Camera_near_plane(camera_2)))
						{
							L_14463D = false;
							frame_count_2 = local->at_B8[1];
							if ((int32_t)frame_count_2 <= 1)
							{
								local->at_48[1].u = 0u;
								local->at_48[0].u = 0u;
							}
							else
							{
								frame_index = x87_ftol(x87_round(x87_round(1.0 - x87_round((double)(int32_t)vcBeamParticle_life_left_ms(particle) / (double)(int32_t)vcBeamParticle_life_ms(particle))) * (double)(int32_t)local->at_B8[1]));
								if (frame_index == frame_count_2)
									frame_index = frame_count_2 - 1u;
								atlas_columns = vcBeamParticleSystem_frames_across(particle_system);
								t7 = x86_urem64(0u, frame_index, atlas_columns);
								frame_index = x86_udiv64(0u, frame_index, atlas_columns);
								column = t7;
								local->at_34[1].u = column;
								f0 = (double)(int32_t)local->at_34[1].u;
								if ((int32_t)column < 0)
									f0 = x87_round(f0 + 4.2949673e+09f);
								f0 = x87_round(f0 * x87_float(local->at_94.u));
								local->at_34[1].u = frame_index;
								local->at_48[1].f = (float)f0;
								f0 = (double)(int32_t)local->at_34[1].u;
								if ((int32_t)frame_index < 0)
									f0 = x87_round(f0 + 4.2949673e+09f);
								local->at_48[0].f = (float)x87_round(f0 * x87_float(local->at_9C.u));
							}
							frames_left = vcBeamParticle_life_left_ms(particle);
							fade_frames = local->at_C8[0];
							if (fade_frames <= frames_left)
							{
								age = vcBeamParticle_life_ms(particle) - frames_left;
								t8 = local->at_B8[2];
								local->at_4.u = age;
								if (t8 <= age)
									color = vcBeamParticle_color(particle) | 0xFF000000u;
								else
									color = (x87_ftol(x87_round((double)(int32_t)local->at_4.u * x87_float(local->at_AC[2].u))) << 24) | vcBeamParticle_color(particle);
								local->at_58[0].u = color;
								color_2 = color;
							}
							else
							{
								fade_frames -= frames_left;
								local->at_34[1].u = fade_frames;
								f0 = (double)(int32_t)local->at_34[1].u;
								if ((int32_t)fade_frames < 0)
									f0 = x87_round(f0 + 4.2949673e+09f);
								color_2 = (x87_ftol(x87_round(255.0 - x87_round(f0 * x87_float(local->at_AC[1].u)))) << 24) | vcBeamParticle_color(particle);
								local->at_58[0].u = color_2;
							}
							t9 = MEM8(local->at_50[0] + 0xECu) & 2u;
							local->at_88[1] = frame + 0xE4u;
							if (t9 == 0u)
							{
								view_z = local->at_8[2];
								f0 = x87_round((double)local->at_78 * (double)vcBeamParticle_turn_cos(particle));
								v0 = local->at_48[0].u;
								f1 = x87_round((double)local->at_78 * (double)vcBeamParticle_turn_sin(particle));
								local->at_F4.u = local->at_48[1].u;
								local->at_F8 = v0;
								local->at_4.f = (float)f1;
								f1 = x87_float(local->at_8[0]);
								local->view_z = view_z;
								local->view_z_2 = view_z;
								local->at_110 = v0;
								u0_3 = local->at_48[1].u;
								local->at_E4[0] = (float)x87_round(f1 + f0);
								local->view_z_3 = view_z;
								f1 = x87_float(local->at_4.u);
								local->view_z_4 = view_z;
								f1 = x87_round(f1 + x87_float(local->at_8[1]));
								local->color = color_2;
								local->at_E4[1] = (float)f1;
								local->color_2 = color_2;
								f1 = x87_float(local->at_4.u);
								local->color_3 = color_2;
								f1 = x87_round(f1 + x87_float(local->at_8[0]));
								local->color_4 = color_2;
								local->at_13C = u0_3;
								local->at_8[3] = 0x60u;
								local->at_FC[0] = (float)f1;
								local->at_34[1].u = frame + 0xE4u;
								local->at_FC[1] = (float)x87_round(x87_float(local->at_8[1]) - f0);
								f1 = x87_round(x87_float(local->at_48[1].u) + x87_float(local->at_94.u));
								local->at_10C = (float)f1;
								local->at_114[0] = (float)x87_round(x87_float(local->at_8[0]) - f0);
								local->at_114[1] = (float)x87_round(x87_float(local->at_8[1]) - x87_float(local->at_4.u));
								local->at_124.f = (float)f1;
								f1 = x87_round(x87_float(local->at_48[0].u) + x87_float(local->at_9C.u));
								local->at_128 = (float)f1;
								local->at_12C[0] = (float)x87_round(x87_float(local->at_8[0]) - x87_float(local->at_4.u));
								t10 = f1;
								local->at_12C[1] = (float)x87_round(f0 + x87_float(local->at_8[1]));
								local->at_140.f = (float)t10;
								x86_rep_movs32(local->at_50[1], local->at_34[1].u, local->at_8[3] >> 2);
								triangle_count = local->at_88[0] + 2u;
								vertex_count = local->at_88[2] + 4u;
								vertex_cursor = local->at_50[1] + 0x60u;
								local->at_50[1] = vertex_cursor;
								local->at_88[0] = triangle_count;
								local->at_88[2] = vertex_count;
							}
							else
							{
								local->at_AC[0].u = 0u;
								local->at_18[0].u = frame + 8u;
								local->at_18[1].u = frame + 0x20u;
								local->at_4.u = frame + 0x60u;
								view_end_2 = local->at_18[1].u;
								view_start_3 = local->at_18[0].u;
								axis = local->at_4.u;
								y = x87_round((double)Vector3_y(view_end_2) - (double)Vector3_y(view_start_3));
								t11 = x87_round((double)Vector3_z(view_end_2) - (double)Vector3_z(view_start_3));
								Vector3_x(axis) = (float)x87_round((double)Vector3_x(view_end_2) - (double)Vector3_x(view_start_3));
								Vector3_y(axis) = (float)y;
								Vector3_z(axis) = (float)t11;
								VectorNormalize(frame + 0x60u, &ignored, &ignored64);
								local->at_18[1].u = frame + 8u;
								local->at_4.u = frame + 0x60u;
								axis_2 = local->at_4.u;
								view_start_3 = local->at_18[1].u;
								t12 = x87_round((double)Vector3_z(axis_2) * (double)Vector3_z(view_start_3));
								local->at_C4 = (float)x87_round(t12 + x87_round(x87_round((double)Vector3_y(axis_2) * (double)Vector3_y(view_start_3)) + x87_round((double)Vector3_x(axis_2) * (double)Vector3_x(view_start_3))));
								local->at_18[1].f = (float)-(double)local->at_C4;
								local->at_8[3] = frame + 0x60u;
								local->at_18[0].u = frame + 8u;
								local->at_4.u = frame + 0x6Cu;
								axis_2 = local->at_8[3];
								view_start_3 = local->at_18[0].u;
								perpendicular = local->at_4.u;
								t13 = x87_round((double)Vector3_z(axis_2) * x87_float(local->at_18[1].u));
								t14 = x87_round(x87_round((double)Vector3_x(axis_2) * x87_float(local->at_18[1].u)) + (double)Vector3_x(view_start_3));
								t15 = x87_round(x87_round((double)Vector3_y(axis_2) * x87_float(local->at_18[1].u)) + (double)Vector3_y(view_start_3));
								Vector3_z(perpendicular) = (float)x87_round(t13 + (double)Vector3_z(view_start_3));
								Vector3_x(perpendicular) = (float)t14;
								Vector3_y(perpendicular) = (float)t15;
								VectorNormalize(frame + 0x6Cu, &ignored, &ignored64);
								local->at_18[1].u = frame + 0x6Cu;
								local->at_8[3] = frame + 0x6Cu;
								perpendicular_2 = local->at_18[1].u;
								perpendicular = local->at_8[3];
								y = x87_round((double)Vector3_y(perpendicular_2) * (double)local->at_78);
								t16 = x87_round((double)Vector3_z(perpendicular_2) * (double)local->at_78);
								Vector3_x(perpendicular) = (float)x87_round((double)Vector3_x(perpendicular_2) * (double)local->at_78);
								Vector3_y(perpendicular) = (float)y;
								Vector3_z(perpendicular) = (float)t16;
								local->at_18[1].u = frame + 0x6Cu;
								local->at_4.u = frame + 0x60u;
								local->at_8[3] = frame + 0x7Cu;
								axis_2 = local->at_4.u;
								perpendicular_3 = local->at_18[1].u;
								side = local->at_8[3];
								x = x87_round(x87_round((double)Vector3_y(axis_2) * (double)Vector3_z(perpendicular_3)) - x87_round((double)Vector3_z(axis_2) * (double)Vector3_y(perpendicular_3)));
								y = x87_round(x87_round((double)Vector3_z(axis_2) * (double)Vector3_x(perpendicular_3)) - x87_round((double)Vector3_x(axis_2) * (double)Vector3_z(perpendicular_3)));
								Vector3_z(side) = (float)x87_round(x87_round((double)Vector3_x(axis_2) * (double)Vector3_y(perpendicular_3)) - x87_round((double)Vector3_y(axis_2) * (double)Vector3_x(perpendicular_3)));
								Vector3_y(side) = (float)y;
								Vector3_x(side) = (float)x;
								edx = 0x80u;
								if ((0x80u & MEM8(local->at_50[0] + 0xECu)) != 0u)
									local->at_AC[0].f = (float)x87_round(x87_float(local->at_94.u) * 0.5);
								local->at_8[3] = frame + 0x7Cu;
								local->at_18[1].u = frame + 8u;
								view_start_2 = local->at_18[1].u;
								side_2 = local->at_8[3];
								corner = local->at_88[1];
								y = x87_round((double)Vector3_y(view_start_2) + (double)Vector3_y(side_2));
								t17 = x87_round((double)Vector3_z(view_start_2) + (double)Vector3_z(side_2));
								Vector3_x(corner) = (float)x87_round((double)Vector3_x(view_start_2) + (double)Vector3_x(side_2));
								Vector3_y(corner) = (float)y;
								Vector3_z(corner) = (float)t17;
								f0 = x87_round(x87_float(local->at_AC[0].u) + x87_float(local->at_48[1].u));
								local->at_F8 = local->at_48[0].u;
								local->at_88[1] = frame + 0xFCu;
								local->at_34[1].f = (float)f0;
								local->at_F4.f = (float)f0;
								local->color = color_2;
								local->at_8[3] = frame + 0x7Cu;
								local->at_18[1].u = frame + 0x20u;
								view_end_2 = local->at_18[1].u;
								side_2 = local->at_8[3];
								corner = local->at_88[1];
								y = x87_round((double)Vector3_y(view_end_2) + (double)Vector3_y(side_2));
								t18 = x87_round((double)Vector3_z(view_end_2) + (double)Vector3_z(side_2));
								Vector3_x(corner) = (float)x87_round((double)Vector3_x(view_end_2) + (double)Vector3_x(side_2));
								Vector3_y(corner) = (float)y;
								Vector3_z(corner) = (float)t18;
								f0 = x87_round(x87_float(local->at_48[1].u) + x87_float(local->at_94.u));
								local->at_110 = local->at_48[0].u;
								local->at_18[0].f = (float)f0;
								local->at_88[1] = frame + 0x114u;
								f0 = x87_round(f0 - x87_float(local->at_AC[0].u));
								local->color_2 = color_2;
								local->at_4.f = (float)f0;
								local->at_8[3] = frame + 0x7Cu;
								local->at_10C = (float)f0;
								local->at_18[1].u = frame + 0x20u;
								view_end_2 = local->at_18[1].u;
								side_2 = local->at_8[3];
								corner = local->at_88[1];
								y = x87_round((double)Vector3_y(view_end_2) - (double)Vector3_y(side_2));
								t19 = x87_round((double)Vector3_z(view_end_2) - (double)Vector3_z(side_2));
								Vector3_x(corner) = (float)x87_round((double)Vector3_x(view_end_2) - (double)Vector3_x(side_2));
								Vector3_y(corner) = (float)y;
								Vector3_z(corner) = (float)t19;
								f0 = x87_round(x87_float(local->at_48[0].u) + x87_float(local->at_9C.u));
								local->at_124.u = local->at_4.u;
								local->at_88[1] = frame + 0x12Cu;
								local->at_4.f = (float)f0;
								local->at_128 = (float)f0;
								local->color_3 = color_2;
								local->at_8[3] = frame + 0x7Cu;
								local->at_18[1].u = frame + 8u;
								view_start_2 = local->at_18[1].u;
								side_2 = local->at_8[3];
								corner = local->at_88[1];
								y = x87_round((double)Vector3_y(view_start_2) - (double)Vector3_y(side_2));
								t20 = x87_round((double)Vector3_z(view_start_2) - (double)Vector3_z(side_2));
								Vector3_x(corner) = (float)x87_round((double)Vector3_x(view_start_2) - (double)Vector3_x(side_2));
								Vector3_y(corner) = (float)y;
								Vector3_z(corner) = (float)t20;
								v1_2 = local->at_4.u;
								local->at_13C = local->at_34[1].u;
								local->at_140.u = v1_2;
								local->color_4 = color_2;
								local->at_8[3] = 0x60u;
								local->at_34[1].u = frame + 0xE4u;
								x86_rep_movs32(local->at_50[1], local->at_34[1].u, local->at_8[3] >> 2);
								triangle_count_2 = local->at_88[0];
								vertex_count_2 = local->at_88[2];
								system_flags = MEM8(local->at_50[0] + 0xECu);
								local->at_50[1] = local->at_50[1] + 0x60u;
								ebx = 4u;
								local->at_88[0] = triangle_count_2 + 2u;
								local->at_88[2] = vertex_count_2 + 4u;
								if ((edx & system_flags) != 0u)
								{
									f0 = x87_round(x87_float(local->at_2C[0]) + x87_float(local->at_58[1].u));
									u0_2 = local->at_48[1].u;
									color = local->at_58[0].u;
									local->at_14C = local->at_34[0].u;
									local->at_144[0] = (float)f0;
									v0_2 = local->at_48[0].u;
									f1 = x87_float(local->at_2C[1]);
									local->u0 = u0_2;
									f1 = x87_round(f1 + x87_float(local->at_58[1].u));
									near_z = local->at_34[0].u;
									local->v0 = v0_2;
									u1_2 = local->at_18[0].u;
									local->at_144[1] = (float)f1;
									local->near_z = near_z;
									t21 = f1;
									v0 = local->at_48[0].u;
									local->at_15C[0] = (float)f0;
									local->u1 = u1_2;
									near_z_2 = local->at_34[0].u;
									f1 = x87_round(x87_float(local->at_2C[1]) - x87_float(local->at_58[1].u));
									local->v0_2 = v0;
									u1 = local->at_18[0].u;
									local->near_z_2 = near_z_2;
									local->at_15C[1] = (float)f1;
									v1_2 = local->at_4.u;
									f2 = x87_float(local->at_2C[0]);
									local->u1_2 = u1;
									f2 = x87_round(f2 - x87_float(local->at_58[1].u));
									near_z = local->at_34[0].u;
									local->v1 = v1_2;
									u0_3 = local->at_48[1].u;
									local->at_174[0] = (float)f2;
									local->near_z_3 = near_z;
									v1 = local->at_4.u;
									t22 = f2;
									local->at_174[1] = (float)f1;
									local->u0_2 = u0_3;
									far_z_2 = local->at_A0[2];
									local->at_18C[0] = (float)t22;
									local->v1_2 = v1;
									u0_2 = local->at_48[1].u;
									local->at_18C[1] = (float)t21;
									local->far_z = far_z_2;
									v0_2 = local->at_48[0].u;
									f0 = x87_round(x87_float(local->at_A0[0]) + (double)local->at_78);
									local->u0_3 = u0_2;
									far_z = local->at_A0[2];
									local->v0_3 = v0_2;
									u1_2 = local->at_18[0].u;
									local->at_1A4[0] = (float)f0;
									f1 = x87_float(local->at_A0[1]);
									local->far_z_2 = far_z;
									f1 = x87_round(f1 + (double)local->at_78);
									v0 = local->at_48[0].u;
									local->u1_3 = u1_2;
									far_z_2 = local->at_A0[2];
									local->at_1A4[1] = (float)f1;
									local->v0_4 = v0;
									u1 = local->at_18[0].u;
									t23 = f1;
									local->at_1BC[0] = (float)f0;
									local->color_5 = color;
									f1 = x87_float(local->at_A0[1]);
									local->color_6 = color;
									f1 = x87_round(f1 - (double)local->at_78);
									local->color_7 = color;
									local->color_8 = color;
									local->color_9 = color;
									local->at_1BC[1] = (float)f1;
									local->color_10 = color;
									f2 = x87_float(local->at_A0[0]);
									local->far_z_3 = far_z_2;
									f2 = x87_round(f2 - (double)local->at_78);
									local->color_11 = color;
									local->at_1D4[0] = (float)f2;
									t24 = f2;
									local->at_1D4[1] = (float)f1;
									v1_2 = local->at_4.u;
									local->at_1EC[0] = (float)t24;
									local->u1_4 = u1;
									far_z = local->at_A0[2];
									local->at_1EC[1] = (float)t23;
									local->color_12 = color;
									u0 = local->at_48[1].u;
									local->far_z_4 = far_z;
									local->u0_4 = u0;
									local->v1_3 = v1_2;
									local->v1_4 = v1_2;
									local->at_8[3] = 0xC0u;
									local->at_34[1].u = frame + 0x144u;
									x86_rep_movs32(local->at_50[1], local->at_34[1].u, local->at_8[3] >> 2);
									triangle_count = local->at_88[0] + ebx;
									vertex_count = local->at_88[2] + 8u;
									vertex_cursor = local->at_50[1] + 0xC0u;
									local->at_50[1] = vertex_cursor;
									local->at_88[0] = triangle_count;
									local->at_88[2] = vertex_count;
								}
							}
							particle = local->at_98;
							particle_system = local->at_50[0];
							camera_2 = camera_6;
						}
					}
					else
					{
						local->at_18[0].u = particle + 0x10u;
						local->at_4.u = frame + 0x3Cu;
						tail_position = local->at_18[0].u;
						camera_3 = camera_6;
						from_camera = local->at_4.u;
						y = x87_round(FLOAT_AT(tail_position + 4u) - (double)Camera_position(camera_3)[1]);
						t25 = x87_round(FLOAT_AT(tail_position + 8u) - (double)Camera_position(camera_3)[2]);
						Vector3_x(from_camera) = (float)x87_round(FLOAT_AT(tail_position) - (double)Camera_position(camera_3)[0]);
						Vector3_y(from_camera) = (float)y;
						Vector3_z(from_camera) = (float)t25;
						view_rotation = local->at_B8[0];
						local->at_4.u = frame + 0x3Cu;
						local->at_18[0].u = view_rotation;
						local->at_58[0].u = frame + 0x20u;
						view_end = local->at_58[0].u;
						view_rotation_2 = local->at_18[0].u;
						from_camera_2 = local->at_4.u;
						t26 = x87_round((double)Matrix3x3_zx(view_rotation_2) * (double)Vector3_z(from_camera_2));
						t27 = x87_round((double)Matrix3x3_zy(view_rotation_2) * (double)Vector3_z(from_camera_2));
						y = x87_round(t27 + x87_round(x87_round((double)Matrix3x3_yy(view_rotation_2) * (double)Vector3_y(from_camera_2)) + x87_round((double)Matrix3x3_xy(view_rotation_2) * (double)Vector3_x(from_camera_2))));
						t28 = x87_round((double)Matrix3x3_zz(view_rotation_2) * (double)Vector3_z(from_camera_2));
						t29 = x87_round(t28 + x87_round(x87_round((double)Matrix3x3_yz(view_rotation_2) * (double)Vector3_y(from_camera_2)) + x87_round((double)Matrix3x3_xz(view_rotation_2) * (double)Vector3_x(from_camera_2))));
						Vector3_x(view_end) = (float)x87_round(t26 + x87_round(x87_round((double)Matrix3x3_yx(view_rotation_2) * (double)Vector3_y(from_camera_2)) + x87_round((double)Matrix3x3_xx(view_rotation_2) * (double)Vector3_x(from_camera_2))));
						Vector3_y(view_end) = (float)y;
						Vector3_z(view_end) = (float)t29;
						if (!(x87_float(local->at_8[2]) < (double)Camera_near_plane(camera_2)) || !(x87_float(local->at_20[2]) < (double)Camera_near_plane(camera_2)))
						{
							if (x87_float(local->at_8[2]) < (double)Camera_near_plane(camera_2) || x87_float(local->at_20[2]) < (double)Camera_near_plane(camera_2))
							{
								f0 = x87_round((double)Camera_near_plane(camera_2) - x87_float(local->at_8[2]));
								local->at_18[0].u = frame + 8u;
								f1 = x87_round(x87_float(local->at_20[2]) - x87_float(local->at_8[2]));
								local->at_58[1].u = frame + 0x20u;
								local->at_4.u = frame + 0xD4u;
								local->at_58[0].f = (float)x87_round(f0 / f1);
								view_end_2 = local->at_58[1].u;
								view_start_3 = local->at_18[0].u;
								segment = local->at_4.u;
								y = x87_round((double)Vector3_y(view_end_2) - (double)Vector3_y(view_start_3));
								t30 = x87_round((double)Vector3_z(view_end_2) - (double)Vector3_z(view_start_3));
								Vector3_x(segment) = (float)x87_round((double)Vector3_x(view_end_2) - (double)Vector3_x(view_start_3));
								Vector3_y(segment) = (float)y;
								Vector3_z(segment) = (float)t30;
								local->at_58[1].u = frame + 0xD4u;
								local->at_18[0].u = frame + 8u;
								local->at_4.u = frame + 0x2Cu;
								segment_2 = local->at_58[1].u;
								view_start_3 = local->at_18[0].u;
								clipped_point = local->at_4.u;
								t31 = x87_round((double)Vector3_z(segment_2) * x87_float(local->at_58[0].u));
								t32 = x87_round(x87_round((double)Vector3_x(segment_2) * x87_float(local->at_58[0].u)) + (double)Vector3_x(view_start_3));
								t33 = x87_round(x87_round((double)Vector3_y(segment_2) * x87_float(local->at_58[0].u)) + (double)Vector3_y(view_start_3));
								Vector3_z(clipped_point) = (float)x87_round(t31 + (double)Vector3_z(view_start_3));
								Vector3_x(clipped_point) = (float)t32;
								Vector3_y(clipped_point) = (float)t33;
								local->at_34[0].f = (float)x87_round((double)Camera_near_plane(camera_2) + 0.01f);
								local->at_58[1].f = (float)x87_round((double)local->at_78 * 1.75);
							}
							else if (!(x87_float(local->at_8[2]) < x87_float(local->at_20[2])))
							{
								point_y = local->at_20[1];
								point_z = local->at_20[2];
								local->at_2C[0] = local->at_20[0];
								local->at_2C[1] = point_y;
								local->at_34[0].u = point_z;
							}
							else
							{
								point_y = local->at_8[1];
								point_z = local->at_8[2];
								local->at_2C[0] = local->at_8[0];
								local->at_2C[1] = point_y;
								local->at_34[0].u = point_z;
							}
							if (!(x87_float(local->at_8[2]) > x87_float(local->at_20[2])))
							{
								point_y = local->at_20[1];
								point_z = local->at_20[2];
								local->at_A0[0] = local->at_20[0];
								local->at_A0[1] = point_y;
								local->at_A0[2] = point_z;
								L_14463D = true;
							}
							if (!L_14463D)
							{
								point_y = local->at_8[1];
								point_z = local->at_8[2];
								local->at_A0[0] = local->at_8[0];
								local->at_A0[1] = point_y;
								local->at_A0[2] = point_z;
								L_14463D = true;
							}
						}
					}
				} while (L_14463D);
			} while (L_14463D);
			particle = vcBeamParticle_next(particle);
			local->at_98 = particle;
			if (particle == 0u)
				break;
			particle = local->at_98;
		}
		ebx = 0u;
	}
	DoNothing();
	object = local->at_88[0];
	if ((int32_t)object <= (int32_t)ebx)
	{
		g_esp = g_esp + 0x228u;
		return object;
	}
	camera_5 = camera_6;
	RenderMaterialBind(particle_system + 0xC8u, camera_5, &ignored, &ignored_2);
	LightEnableFromObjectLists(ebx, ebx, ebx);
	TransformSetOrDefault(ebx);
	WorldTransformSet(ebx);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != ebx)
	{
		vcRenderStates(147) = ebx;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00144F8Du, 1, ebx);
	}
	x86_call(D3DDevice_DrawVertices, 0x00144FA1u, 3, 8u, local->at_0, local->at_88[2]);
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x00144FBBu, 1, eax);
	}
	object = WorldTransformSet(camera_5 + 0x150u);
	g_esp = g_esp + 0x228u;
	return object;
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
