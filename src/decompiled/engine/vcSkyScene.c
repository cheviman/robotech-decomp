/**
 *    Name:        engine/vcSkyScene.c
 *    Description: the engine's vcSkyScene class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Computes one dome vertex from the grid cell indices arg0 and arg1 by scaling each by 50 and offsetting
   by 225, sets the vertex color at +0xC to a fade alpha derived from the distance to the dome center,
   calls Vector3Set to set the position, and stores the texture coordinates at +0x10 and +0x14. */
uint32_t vcSkySceneBuildDomeVertex(uint32_t out, uint32_t grid_x, uint32_t grid_y)
{
	uint32_t eax = 0;
	float stack = 0, stack_8 = 0, stack_C = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0;

	f0 = (double)(int32_t)grid_y;
	stack_C = (float)x87_round(x87_round(5e+01 * f0) - 225.0);
	stack = (float)x87_round(f0 * 0.11111111f);
	f0 = (double)(int32_t)grid_x;
	stack_200000 = (float)x87_round(x87_round(5e+01 * f0) - 225.0);
	stack_8 = (float)x87_round(f0 * 0.11111111f);
	f0 = x87_round(sqrt(x87_round(x87_round((double)stack_200000 * stack_200000) + x87_round((double)stack_C * stack_C))));
	stack_1FFFFC = (float)f0;
	if (!(f0 > 225.0))
	{
		if (!(stack_1FFFFC < 112.5))
			f0 = x87_round(1.0 - x87_round(x87_round(stack_1FFFFC - 112.5) * 0.008888889f));
		else
			f0 = 1.0;
	}
	else
		f0 = 0.0f;
	MEM32(out + 0xCu) = (x87_ftol(x87_round(f0 * 255.0)) << 24) | 0xFFFFFFu;
	Vector3Set(out, float_to_bits(stack_200000), 0xC14B3333u, float_to_bits(stack_C));
	eax = float_to_bits(stack);
	MEMF(out + 0x10u) = stack_8;
	MEM32(out + 0x14u) = eax;
	return eax;
}

/* Fills the locked 0x1E6-vertex dome vertex buffer by calling vcSkySceneBuildDomeVertex for the six
   vertices of each of the 81 grid cells. */
uint32_t vcSkySceneFillDomeVertexBuffer(uint32_t vertices)
{
	uint32_t column = 0, eax = 0, next_column = 0, row = 0, vertex = 0;
	uint32_t stack = 0;

	vertex = vertices;
	row = 0u;
	do
	{
		column = 0u;
		stack = row + 1u;
		do
		{
			vcSkySceneBuildDomeVertex(vertex, column, stack);
			next_column = column + 1u;
			vertex += 0x18u;
			vcSkySceneBuildDomeVertex(vertex, next_column, row);
			vertex += 0x18u;
			vcSkySceneBuildDomeVertex(vertex, column, row);
			vertex += 0x18u;
			vcSkySceneBuildDomeVertex(vertex, column, stack);
			vertex += 0x18u;
			vcSkySceneBuildDomeVertex(vertex, next_column, stack);
			vertex += 0x18u;
			eax = vcSkySceneBuildDomeVertex(vertex, next_column, row);
			column = next_column;
			vertex += 0x18u;
		} while ((int32_t)column < 9);
		row = stack;
	} while ((int32_t)row < 9);
	return eax;
}

/* Reads the vertex buffer handle at offset 0x10 of the sky scene and releases it through
   D3DResourceReleaseIfSet. */
uint32_t vcSkySceneReleaseVertexBuffer(uint32_t edx, uint32_t scene)
{
	uint32_t ignored = 0;

	D3DResourceReleaseIfSet(vcSkyScene_vertex_buffer(scene), &ignored, &edx);
	return edx;
}

/* Creates the 0x1E6-vertex dome vertex buffer with VertexBufferCreate, stores it at scene offset 0x10,
   locks it with D3DVertexBuffer_Lock2 and fills it with vcSkySceneFillDomeVertexBuffer. */
void vcSkySceneCreateDomeVertexBuffer(uint32_t edx, uint32_t scene)
{
	uint32_t ignored = 0, vertex_buffer = 0, vertices = 0;
	uint32_t scene_2 = 0;

	scene_2 = scene;
	VertexBufferCreate(0x1E6u, 0x18u, &vertex_buffer, &ignored, &edx);
	MEM32(scene_2 + 0x10u) = vertex_buffer;
	x86_call(D3DVertexBuffer_Lock2, 0x00137075u, 2, vertex_buffer, 0u);
	vertices = g_eax;
	vcSkySceneFillDomeVertexBuffer(vertices);
}

typedef volatile struct
{
	float translation_x;
	float translation_y;
	float translation_z;
	uint32_t material;
	uint32_t material_flags;
	uint32_t material_scroll_start_time;
} vcSkySceneDraw_Locals;

/* Draws a node's geometry: resolves the object from vcObjectCacheHandle, builds its world transform from
   rotation or identity via Matrix3x3Identity/MatrixSetEulerAngles and
   Matrix4x4FromRotationAndTranslation, sets vertex shader 0x142 and stream source, calls
   RenderMaterialBind, enables lights with LightEnableFromObjectLists, sets texture stage states, and
   draws 5 vertices with D3DDevice_DrawVertices. */
void vcSkySceneDraw(uint32_t handle, uint32_t camera)
{
	vcSkySceneDraw_Locals *local = NULL;
	uint32_t camera_2 = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, material_record = 0, object = 0, sky = 0, turned = 0, vc_object_cache_data = 0, vc_sky_scene = 0, vc_sky_scene_handle = 0;
	uint32_t z = 0, out = 0;
	float stack = 0, y = 0, stack_B4 = 0;
	float position = 0, position_2 = 0, position_3 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (vcSkySceneDraw_Locals *)XBOX_PTR(frame);
	vc_sky_scene_handle = handle;
	if (vc_sky_scene_handle != vcObjectCacheHandle)
	{
		if (vc_sky_scene_handle == 0u || (vc_sky_scene_handle & ~0xFFFFFFu) != 0u)
			sky = 0u;
		else
		{
			vcObjectCacheHandle = vc_sky_scene_handle;
			vc_sky_scene = MEM32((vc_sky_scene_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_sky_scene_handle >> 16)));
			vcObjectCacheData = vc_sky_scene;
			sky = vc_sky_scene;
		}
	}
	else
		sky = vcObjectCacheData;
	camera_2 = camera;
	position = Camera_position(camera_2)[0];
	stack = (float)(double)(int32_t)vcSkyScene_scale(sky);
	position_2 = Camera_position(camera_2)[1];
	ebx = 1u;
	turned = vcSkyScene_flags(sky) & 1u;
	local->material_scroll_start_time = Camera_time(camera_2) - 0x3E8u;
	position_3 = Camera_position(camera_2)[2];
	local->material_flags = 0u;
	local->translation_x = position;
	local->translation_y = position_2;
	local->translation_z = position_3;
	if (turned == 0u)
		Matrix3x3Identity(frame + 0x30u, &ignored, &ignored_2);
	else
	{
		local->translation_y = (float)x87_round((double)local->translation_y + 6.4f);
		MatrixSetEulerAngles(frame + 0x30u, 0u, 0u, 0x43340000u);
	}
	Matrix4x4FromRotationAndTranslation(frame + 0x54u, frame + 0x30u, frame);
	TransformSetOrDefault(frame + 0x54u);
	Vector3Scale(frame, frame, float_to_bits((float)x87_round((double)vcSkyScene_follow(sky) * 1e-05f)));
	VertexShaderSetCurrent(0x142u, &ignored, &ignored_3);
	VertexStreamSourceSetCached(vcSkyScene_vertex_buffer(sky), 0x18u);
	object = vcSkyScene_object(sky);
	if (object != vcObjectCacheHandle)
	{
		if (object != 0u && (object & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = object;
			vc_object_cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			material_record = vc_object_cache_data;
			if (material_record != 0u)
			{
				f0 = x87_round((double)local->translation_z * stack);
				if (turned != 0u)
				{
					z = float_to_bits(stack);
					y = (float)f0;
					stack_B4 = (float)x87_round(1.0 - x87_round((double)local->translation_x * stack));
					out = material_record + 0x70u;
				}
				else
				{
					z = float_to_bits(stack);
					y = (float)f0;
					stack_B4 = (float)x87_round((double)local->translation_x * stack);
					out = material_record + 0x70u;
				}
				Vector3Set(out, float_to_bits(stack_B4), float_to_bits(y), z);
				MEM32(material_record + 0x60u) = MEM32(material_record + 0x60u) | 0x6000000u;
				local->material = vcSkyScene_object(sky);
				RenderMaterialBind(frame + 0xCu, camera_2, &ignored, &ignored_3);
			}
			ebx = 1u;
		}
	}
	else
	{
		material_record = vcObjectCacheData;
		if (material_record != 0u)
		{
			f0 = x87_round((double)local->translation_z * stack);
			if (turned != 0u)
			{
				z = float_to_bits(stack);
				y = (float)f0;
				stack_B4 = (float)x87_round(1.0 - x87_round((double)local->translation_x * stack));
				out = material_record + 0x70u;
			}
			else
			{
				z = float_to_bits(stack);
				y = (float)f0;
				stack_B4 = (float)x87_round((double)local->translation_x * stack);
				out = material_record + 0x70u;
			}
			Vector3Set(out, float_to_bits(stack_B4), float_to_bits(y), z);
			MEM32(material_record + 0x60u) = MEM32(material_record + 0x60u) | 0x6000000u;
			local->material = vcSkyScene_object(sky);
			RenderMaterialBind(frame + 0xCu, camera_2, &ignored, &ignored_3);
		}
		ebx = 1u;
	}
	LightEnableFromObjectLists(0u, 0u, 0u);
	eax = 3u;
	if (vcRenderTextureStageStates(3) != 3u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(4) != eax)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(4) = eax;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(8) != 4u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(8) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(8) = eax;
	}
	x86_call(D3DDevice_DrawVertices, 0x001372F7u, 3, 5u, 0u, 0x1E6u);
	TransformSet(0u, 0u);
	eax = 2u;
	if (vcRenderTextureStageStates(4) != 2u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(4) = eax;
	}
	if (vcRenderTextureStageStates(3) != eax)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(8) != ebx)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(8) = ebx;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(8) = ebx;
	}
	g_esp = g_esp + 0x94u;
}

/* The vcSkyScene class create: a record of 0x14 bytes with its object empty, its first setting 10 and
   its second 1.0, and the dome vertex buffer made (vcSkySceneCreateDomeVertexBuffer). */
uint32_t vcSkyScene_Create(uint32_t edx)
{
	uint32_t allocated = 0, sky = 0, sky_2 = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013EDAAu, 2, 1u, 0x14u);
	allocated = g_eax;
	edx = g_edx;
	sky_2 = allocated;
	MEM32(sky_2) = 0u;
	MEM32(sky_2 + 4u) = 0xAu;
	MEM32(sky_2 + 8u) = 0x3F800000u;
	MEM32(sky_2 + 0xCu) = 0u;
	vcSkySceneCreateDomeVertexBuffer(edx, sky_2);
	sky = sky_2;
	return sky;
}

/* The vcSkyScene class destroy: frees the dome vertex buffer, lets go of its object (+0) and frees the
   record. */
uint32_t vcSkyScene_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t result = 0, vc_sky_scene = 0;

	vc_sky_scene = object;
	edx = vcSkySceneReleaseVertexBuffer(edx, vc_sky_scene);
	vcObjectRelease(vcSkyScene_object(vc_sky_scene));
	g_edx = edx;
	x86_call(crt_free, 0x0013EDF9u, 1, vc_sky_scene);
	result = g_eax;
	return result;
}

/* The vcSkyScene size in bytes: 0x14, always. */
uint32_t vcSkyScene_GetSize(void)
{
	return 0x14u;
}

/* The vcSkyScene class reload: reloads its object (+0). Hands back 1. */
uint32_t vcSkyScene_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t file_2 = 0;

	file_2 = file;
	if (version != 0u)
	{
		vcObjectReload(file_2, vcSkyScene_object(object));
		return 1u;
	}
	vcObjectReload(file_2, 0u);
	return 1u;
}

/* Sets the object's reference field (offset 0) to arg1, releasing the old value with vcObjectRelease and
   addref'ing the new with vcObjectAddRef, then calls vcObjectMarkChanged. */
void ObjectSetReference(uint32_t handle, uint32_t object_handle)
{
	uint32_t material_record = 0, object_2 = 0, object_handle_2 = 0, sky = 0, vc_class = 0, vc_sky_scene_handle = 0;

	vc_sky_scene_handle = handle;
	if (vc_sky_scene_handle != vcObjectCacheHandle)
	{
		if (vc_sky_scene_handle == 0u || (vc_sky_scene_handle & ~0xFFFFFFu) != 0u)
			sky = 0u;
		else
		{
			vc_class = vcClassByType(vc_sky_scene_handle >> 16);
			vcObjectCacheHandle = vc_sky_scene_handle;
			sky = MEM32((vc_sky_scene_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = sky;
		}
	}
	else
		sky = vcObjectCacheData;
	vcObjectRelease(vcSkyScene_object(sky));
	object_handle_2 = object_handle;
	object_2 = vcObjectAddRef(object_handle_2);
	vcSkyScene_object(sky) = object_2;
	if (object_handle_2 == vcObjectCacheHandle)
	{
		material_record = vcObjectCacheData;
		if (material_record != 0u)
			MEM32(material_record + 0x60u) = MEM32(material_record + 0x60u) | 0x6000000u;
		vcObjectMarkChanged(vc_sky_scene_handle);
		return;
	}
	if (object_handle_2 == 0u || (object_handle_2 & ~0xFFFFFFu) != 0u)
	{
		vcObjectMarkChanged(vc_sky_scene_handle);
		return;
	}
	vcObjectCacheHandle = object_handle_2;
	material_record = MEM32((object_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle_2 >> 16)));
	vcObjectCacheData = material_record;
	if (material_record != 0u)
		MEM32(material_record + 0x60u) = MEM32(material_record + 0x60u) | 0x6000000u;
	vcObjectMarkChanged(vc_sky_scene_handle);
}

/* Sets +4 (scale) of the vcSkyScene a handle names and marks the object changed: the size vcSkySceneDraw
   gives the dome (10 at first). vcSkyScene_Load calls it with the word it reads after the sky's object. */
void vcSkySceneSetScale(uint32_t handle, uint32_t scale)
{
	uint32_t vc_class = 0, vc_sky_scene = 0, vc_sky_scene_handle = 0;

	vc_sky_scene_handle = handle;
	if (vc_sky_scene_handle == vcObjectCacheHandle)
	{
		vcSkyScene_scale(vcObjectCacheData) = scale;
		vcObjectMarkChanged(vc_sky_scene_handle);
		return;
	}
	if (vc_sky_scene_handle == 0u || (vc_sky_scene_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(4u) = scale;
		vcObjectMarkChanged(vc_sky_scene_handle);
		return;
	}
	vc_class = vcClassByType(vc_sky_scene_handle >> 16);
	vcObjectCacheHandle = vc_sky_scene_handle;
	vc_sky_scene = MEM32((vc_sky_scene_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_sky_scene;
	vcSkyScene_scale(vc_sky_scene) = scale;
	vcObjectMarkChanged(vc_sky_scene_handle);
}

/* Sets +8 (follow) of the vcSkyScene a handle names and marks the object changed: how much of the
   camera's place vcSkySceneDraw puts the dome's centre at (1.0 at first). vcSkyScene_Load calls it with
   the second word of the file (from version 1). */
void vcSkySceneSetFollow(uint32_t handle, uint32_t follow)
{
	uint32_t vc_class = 0, vc_sky_scene = 0, vc_sky_scene_handle = 0;

	vc_sky_scene_handle = handle;
	if (vc_sky_scene_handle == vcObjectCacheHandle)
	{
		vcSkyScene_follow_BITS(vcObjectCacheData) = follow;
		vcObjectMarkChanged(vc_sky_scene_handle);
		return;
	}
	if (vc_sky_scene_handle == 0u || (vc_sky_scene_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(8u) = follow;
		vcObjectMarkChanged(vc_sky_scene_handle);
		return;
	}
	vc_class = vcClassByType(vc_sky_scene_handle >> 16);
	vcObjectCacheHandle = vc_sky_scene_handle;
	vc_sky_scene = MEM32((vc_sky_scene_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_sky_scene;
	vcSkyScene_follow_BITS(vc_sky_scene) = follow;
	vcObjectMarkChanged(vc_sky_scene_handle);
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[4];
	uint32_t handle;    /* the handle of a vcSkyScene */
	uint32_t file;
	uint32_t at_10;
	uint32_t object;    /* vcSkyScene * */
	uint32_t at_18[3];
} vcSkyScene_Load_Locals;

/* The vcSkyScene class load: loads the sky's object (none in a version 0 file), reads its scale, its
   follow (from version 1, 1.0 before) and its flags (from version 2), and sets them (ObjectSetReference,
   vcSkySceneSetScale, vcSkySceneSetFollow). Hands back 1. */
uint32_t vcSkyScene_Load(uint32_t ecx, uint32_t handle, uint32_t file, uint32_t version, uint32_t object, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcSkyScene_Load_Locals *local = NULL;
	uint32_t file_version = 0, flags_field = 0, frame = 0, object_handle = 0, object_handle_2 = 0, sky_handle = 0, stream = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (vcSkyScene_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->at_10 = version;
	local->object = object;
	local->at_18[0] = arg4;
	local->at_18[1] = arg5;
	local->at_18[2] = arg6;
	local->at_0 = ecx;
	file_version = local->at_10;
	stream = local->file;
	local->at_0 = 0x3F800000u;
	object_handle = vcObjectLoad(stream);
	if (file_version != 0u)
		object_handle_2 = object_handle;
	else
	{
		vcObjectRelease(object_handle);
		object_handle_2 = 0u;
	}
	vcFileReadU32(stream, frame + 0x10u);
	if (file_version != 0u)
		vcFileReadU32(stream, frame);
	flags_field = local->object + 0xCu;
	MEM32(flags_field) = 0u;
	if (file_version >= 2u)
		vcFileReadU32(stream, flags_field);
	sky_handle = local->handle;
	ObjectSetReference(sky_handle, object_handle_2);
	vcSkySceneSetScale(sky_handle, local->at_10);
	vcSkySceneSetFollow(sky_handle, local->at_0);
	vcObjectRelease(object_handle_2);
	g_esp = g_esp + 0x24u;
	return 1u;
}

void vcSkySceneBuildDomeVertex_entry(void)
{
	g_eax = vcSkySceneBuildDomeVertex(g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcSkySceneFillDomeVertexBuffer_entry(void)
{
	g_eax = vcSkySceneFillDomeVertexBuffer(g_eax);
	g_esp += 4u;
}

void vcSkySceneReleaseVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcSkySceneReleaseVertexBuffer(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkySceneCreateDomeVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcSkySceneCreateDomeVertexBuffer(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkySceneDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcSkySceneDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkyScene_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkyScene_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkyScene_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkyScene_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkyScene_GetSize_entry(void)
{
	g_eax = vcSkyScene_GetSize();
	g_esp += 4u;
}

void vcSkyScene_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkyScene_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectSetReference_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectSetReference(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkySceneSetScale_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcSkySceneSetScale(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkySceneSetFollow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcSkySceneSetFollow(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSkyScene_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSkyScene_Load(g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
