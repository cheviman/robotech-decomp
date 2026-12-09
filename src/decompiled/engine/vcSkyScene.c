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
uint32_t vcSkySceneBuildDomeVertex(uint32_t esi, uint32_t grid_x, uint32_t grid_y)
{
	uint32_t eax = 0, out = 0, x = 0, y = 0, z = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0;

	stack_200000 = grid_x;
	stack_1FFFFC = grid_y;
	f0 = (double)(int32_t)stack_1FFFFC;
	stack_C = float_to_bits((float)x87_round(x87_round(5e+01 * f0) - 225.0));
	stack = float_to_bits((float)x87_round(f0 * 0.11111111f));
	f0 = (double)(int32_t)stack_200000;
	stack_200000 = float_to_bits((float)x87_round(x87_round(5e+01 * f0) - 225.0));
	stack_8 = float_to_bits((float)x87_round(f0 * 0.11111111f));
	f0 = x87_round(sqrt(x87_round(x87_round(x87_float(stack_200000) * x87_float(stack_200000)) + x87_round(x87_float(stack_C) * x87_float(stack_C)))));
	stack_1FFFFC = float_to_bits((float)f0);
	if (!(f0 > 225.0))
	{
		if (!(x87_float(stack_1FFFFC) < 112.5))
			f0 = x87_round(1.0 - x87_round(x87_round(x87_float(stack_1FFFFC) - 112.5) * 0.008888889f));
		else
			f0 = 1.0;
	}
	else
		f0 = 0.0f;
	MEM32(esi + 0xCu) = (x87_ftol(x87_round(f0 * 255.0)) << 24) | 0xFFFFFFu;
	z = stack_C;
	y = 0xC14B3333u;
	x = stack_200000;
	out = esi;
	Vector3Set(out, x, y, z);
	eax = stack;
	MEM32(esi + 0x10u) = stack_8;
	MEM32(esi + 0x14u) = eax;
	return eax;
}

/* Fills the locked 0x1E6-vertex dome vertex buffer by calling vcSkySceneBuildDomeVertex for the six
   vertices of each of the 81 grid cells. */
uint32_t vcSkySceneFillDomeVertexBuffer(uint32_t eax)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, grid_x = 0, grid_y = 0;
	uint32_t stack = 0;

	esi = eax;
	ebp = 0u;
	do
	{
		edi = 0u;
		stack = ebp + 1u;
		do
		{
			grid_y = stack;
			grid_x = edi;
			vcSkySceneBuildDomeVertex(esi, grid_x, grid_y);
			ebx = edi + 1u;
			grid_y = ebp;
			esi += 0x18u;
			grid_x = ebx;
			vcSkySceneBuildDomeVertex(esi, grid_x, grid_y);
			grid_y = ebp;
			esi += 0x18u;
			grid_x = edi;
			vcSkySceneBuildDomeVertex(esi, grid_x, grid_y);
			grid_y = stack;
			esi += 0x18u;
			grid_x = edi;
			vcSkySceneBuildDomeVertex(esi, grid_x, grid_y);
			grid_y = stack;
			esi += 0x18u;
			grid_x = ebx;
			vcSkySceneBuildDomeVertex(esi, grid_x, grid_y);
			grid_y = ebp;
			esi += 0x18u;
			grid_x = ebx;
			eax_2 = vcSkySceneBuildDomeVertex(esi, grid_x, grid_y);
			edi = ebx;
			esi += 0x18u;
		} while ((int32_t)edi < 9);
		ebp = stack;
	} while ((int32_t)ebp < 9);
	return eax_2;
}

/* Reads the vertex buffer handle at offset 0x10 of the sky scene and releases it through
   D3DResourceReleaseIfSet. */
uint32_t vcSkySceneReleaseVertexBuffer(uint32_t edx, uint32_t scene)
{
	uint32_t ignored = 0, vertex_buffer = 0;

	vertex_buffer = vcSkyScene_vertex_buffer(scene);
	D3DResourceReleaseIfSet(vertex_buffer, &ignored, &edx);
	return edx;
}

/* Creates the 0x1E6-vertex dome vertex buffer with VertexBufferCreate, stores it at scene offset 0x10,
   locks it with D3DVertexBuffer_Lock2 and fills it with vcSkySceneFillDomeVertexBuffer. */
void vcSkySceneCreateDomeVertexBuffer(uint32_t edx, uint32_t scene)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, lock_flags = 0, stride = 0, vertex_buffer = 0, vertex_count = 0;
	uint32_t saved_scene = 0;

	saved_scene = scene;
	stride = 0x18u;
	vertex_count = 0x1E6u;
	VertexBufferCreate(vertex_count, stride, &eax, &ignored, &edx);
	lock_flags = 0u;
	vertex_buffer = eax;
	MEM32(saved_scene + 0x10u) = eax;
	x86_call(D3DVertexBuffer_Lock2, 0x00137075u, 2, vertex_buffer, lock_flags);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	vcSkySceneFillDomeVertexBuffer(eax);
}

/* Draws a node's geometry: resolves the object from vcObjectCacheHandle, builds its world transform from
   rotation or identity via Matrix3x3Identity/MatrixSetEulerAngles and
   Matrix4x4FromRotationAndTranslation, sets vertex shader 0x142 and stream source, calls
   RenderMaterialBind, enables lights with LightEnableFromObjectLists, sets texture stage states, and
   draws 5 vertices with D3DDevice_DrawVertices. */
void vcSkySceneDraw(uint32_t handle, uint32_t camera)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, buffer = 0, camera_2 = 0, count = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, out = 0, pitch = 0, roll = 0, rotation = 0, scale = 0, shader = 0, stride = 0, transform_type = 0, translation = 0, vector = 0, x = 0, y = 0, z = 0;
	uint32_t stack = 0, stack_AC = 0, stack_B0 = 0, stack_B4 = 0, stack_B8 = 0;
	double f0 = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x94u;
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
	camera_2 = camera;
	eax = Camera_position_BITS(camera_2)[0];
	stack = float_to_bits((float)(double)(int32_t)MEM32(esi + 4u));
	ecx = Camera_position_BITS(camera_2)[1];
	ebx = 1u;
	edi = MEM32(esi + 0xCu) & 1u;
	MEM32(g_esp + 0x14u) = Camera_time(camera_2) - 0x3E8u;
	edx = Camera_position_BITS(camera_2)[2];
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp) = eax;
	MEM32(g_esp + 4u) = ecx;
	MEM32(g_esp + 8u) = edx;
	if (edi == 0u)
	{
		matrix = g_esp + 0x30u;
		Matrix3x3Identity(matrix, &ignored, &ignored_2);
	}
	else
	{
		roll = 0x43340000u;
		pitch = 0u;
		heading = 0u;
		out = g_esp + 0x30u;
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) + 6.4f);
		MatrixSetEulerAngles(out, heading, pitch, roll);
	}
	translation = g_esp;
	rotation = g_esp + 0x30u;
	out = g_esp + 0x54u;
	Matrix4x4FromRotationAndTranslation(out, rotation, translation);
	matrix = g_esp + 0x54u;
	TransformSetOrDefault(matrix);
	scale = float_to_bits((float)x87_round(FLOAT_AT(esi + 8u) * 1e-05f));
	vector = g_esp;
	out = g_esp;
	Vector3Scale(out, vector, scale);
	shader = 0x142u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_3);
	stride = 0x18u;
	buffer = MEM32(esi + 0x10u);
	VertexStreamSourceSetCached(buffer, stride);
	eax = MEM32(esi);
	if (eax != vcObjectCacheHandle)
	{
		if (eax != 0u && (eax & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
			if (ebx != 0u)
			{
				f0 = x87_round(FLOAT_AT(g_esp + 8u) * x87_float(stack));
				if (edi != 0u)
				{
					stack_AC = stack;
					stack_B0 = float_to_bits((float)f0);
					stack_B4 = float_to_bits((float)x87_round(1.0 - x87_round(FLOAT_AT(g_esp) * x87_float(stack))));
					stack_B8 = ebx + 0x70u;
				}
				else
				{
					stack_AC = stack;
					stack_B0 = float_to_bits((float)f0);
					stack_B4 = float_to_bits((float)x87_round(FLOAT_AT(g_esp) * x87_float(stack)));
					stack_B8 = ebx + 0x70u;
				}
				out = stack_B8;
				x = stack_B4;
				y = stack_B0;
				z = stack_AC;
				Vector3Set(out, x, y, z);
				edi = MEM32(ebx + 0x60u) | 0x6000000u;
				MEM32(ebx + 0x60u) = edi;
				camera = camera_2;
				material = g_esp + 0xCu;
				MEM32(g_esp + 0xCu) = MEM32(esi);
				RenderMaterialBind(material, camera, &ignored, &ignored_3, &ebx, &camera_2, &esi, &edi);
			}
			ebx = 1u;
		}
	}
	else
	{
		ebx = vcObjectCacheData;
		if (ebx != 0u)
		{
			f0 = x87_round(FLOAT_AT(g_esp + 8u) * x87_float(stack));
			if (edi != 0u)
			{
				stack_AC = stack;
				stack_B0 = float_to_bits((float)f0);
				stack_B4 = float_to_bits((float)x87_round(1.0 - x87_round(FLOAT_AT(g_esp) * x87_float(stack))));
				stack_B8 = ebx + 0x70u;
			}
			else
			{
				stack_AC = stack;
				stack_B0 = float_to_bits((float)f0);
				stack_B4 = float_to_bits((float)x87_round(FLOAT_AT(g_esp) * x87_float(stack)));
				stack_B8 = ebx + 0x70u;
			}
			out = stack_B8;
			x = stack_B4;
			y = stack_B0;
			z = stack_AC;
			Vector3Set(out, x, y, z);
			edi = MEM32(ebx + 0x60u) | 0x6000000u;
			MEM32(ebx + 0x60u) = edi;
			camera = camera_2;
			material = g_esp + 0xCu;
			MEM32(g_esp + 0xCu) = MEM32(esi);
			RenderMaterialBind(material, camera, &ignored, &ignored_3, &ebx, &camera_2, &esi, &edi);
		}
		ebx = 1u;
	}
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	eax = 3u;
	if (vcRenderTextureStageStates(3) != 3u)
	{
		ecx = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(4) != eax)
	{
		ecx = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(4) = eax;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(8) != 4u)
	{
		ecx = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(8) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(8) = eax;
	}
	arg2 = 0x1E6u;
	arg1 = 0u;
	arg0 = 5u;
	x86_call(D3DDevice_DrawVertices, 0x001372F7u, 3, arg0, arg1, arg2);
	ignored = g_eax;
	ignored_3 = g_ecx;
	transform_type = 0u;
	matrix = 0u;
	TransformSet(matrix, transform_type);
	eax = 2u;
	if (vcRenderTextureStageStates(4) != 2u)
	{
		ecx = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(4) = eax;
	}
	if (vcRenderTextureStageStates(3) != eax)
	{
		ecx = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(8) != ebx)
	{
		eax = D3D__DirtyFlags | ebx;
		vcRenderTextureStageStates(8) = ebx;
		D3D__DirtyFlags = eax;
		D3D__TextureState(8) = ebx;
	}
	g_esp = g_esp + 0x94u;
}

/* The vcSkyScene class create: a record of 0x14 bytes with its object empty, its first setting 10 and
   its second 1.0, and the dome vertex buffer made (vcSkySceneCreateDomeVertexBuffer). */
uint32_t vcSkyScene_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, esi = 0, ignored = 0, scene = 0, size = 0;

	size = 0x14u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013EDAAu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	scene = esi;
	MEM32(esi) = 0u;
	MEM32(esi + 4u) = 0xAu;
	MEM32(esi + 8u) = 0x3F800000u;
	MEM32(esi + 0xCu) = 0u;
	vcSkySceneCreateDomeVertexBuffer(edx, scene);
	eax = esi;
	return eax;
}

/* The vcSkyScene class destroy: frees the dome vertex buffer, lets go of its object (+0) and frees the
   record. */
uint32_t vcSkyScene_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object_2 = 0, vc_sky_scene = 0, vc_sky_scene_2 = 0;

	vc_sky_scene = object;
	vc_sky_scene_2 = vc_sky_scene;
	edx = vcSkySceneReleaseVertexBuffer(edx, vc_sky_scene_2);
	object_2 = vcSkyScene_object(vc_sky_scene);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x0013EDF3u, 1, object_2);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_sky_scene_2 = vc_sky_scene;
	g_edx = edx;
	x86_call(crt_free, 0x0013EDF9u, 1, vc_sky_scene_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSkyScene size in bytes: 0x14, always. */
uint32_t vcSkyScene_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x14u;
	return eax;
}

/* The vcSkyScene class reload: reloads its object (+0). Hands back 1. */
uint32_t vcSkyScene_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t eax = 0, file_2 = 0, file_3 = 0, handle = 0, object_2 = 0;

	file_2 = file;
	if (version != 0u)
	{
		object_2 = vcSkyScene_object(object);
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x0013EE59u, 2, file_3, object_2);
		eax = 1u;
		return eax;
	}
	handle = 0u;
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x0013EE43u, 2, file_3, handle);
	eax = 1u;
	return eax;
}

/* Sets the object's reference field (offset 0) to arg1, releasing the old value with vcObjectRelease and
   addref'ing the new with vcObjectAddRef, then calls vcObjectMarkChanged. */
void ObjectSetReference(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	handle = MEM32(ebx);
	x86_call(vcObjectRelease_entry, 0x0013EEC9u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	esi = saved_object_handle;
	handle = esi;
	x86_call(vcObjectAddRef_entry, 0x0013EED3u, 1, handle);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(ebx) = eax;
	if (esi == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0x60u) = MEM32(eax + 0x60u) | 0x6000000u;
		handle = handle_2;
		x86_call(vcObjectMarkChanged_entry, 0x0013EF2Bu, 1, handle);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	if (esi == 0u || (esi & ~0xFFFFFFu) != 0u)
	{
		handle = handle_2;
		x86_call(vcObjectMarkChanged_entry, 0x0013EF2Bu, 1, handle);
		ignored = g_eax;
		ignored_3 = g_edx;
		return;
	}
	vcObjectCacheHandle = esi;
	eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(esi >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x60u) = MEM32(eax + 0x60u) | 0x6000000u;
	handle = handle_2;
	x86_call(vcObjectMarkChanged_entry, 0x0013EF2Bu, 1, handle);
	ignored = g_eax;
	ignored_3 = g_edx;
}

/* Sets +4 (scale) of the vcSkyScene a handle names and marks the object changed: the size vcSkySceneDraw
   gives the dome (10 at first). vcSkyScene_Load calls it with the word it reads after the sky's object. */
void vcSkySceneSetScale(uint32_t handle, uint32_t scale)
{
	uint32_t ecx = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_handle = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		saved_handle = handle_2;
		MEM32(vcObjectCacheData + 4u) = scale;
		handle = saved_handle;
		x86_call(vcObjectMarkChanged_entry, 0x0013EF5Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		saved_handle = handle_2;
		MEM32(4u) = scale;
		handle = saved_handle;
		x86_call(vcObjectMarkChanged_entry, 0x0013EFB2u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	edx = vcClassByType(handle_2 >> 16);
	vcObjectCacheHandle = handle_2;
	ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	saved_handle = handle_2;
	MEM32(ecx + 4u) = scale;
	handle = saved_handle;
	x86_call(vcObjectMarkChanged_entry, 0x0013EFA1u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_edx;
}

/* Sets +8 (follow) of the vcSkyScene a handle names and marks the object changed: how much of the
   camera's place vcSkySceneDraw puts the dome's centre at (1.0 at first). vcSkyScene_Load calls it with
   the second word of the file (from version 1). */
void vcSkySceneSetFollow(uint32_t handle, uint32_t follow)
{
	uint32_t ecx = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_handle = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		saved_handle = handle_2;
		MEM32(vcObjectCacheData + 8u) = follow;
		handle = saved_handle;
		x86_call(vcObjectMarkChanged_entry, 0x0013EFDFu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		saved_handle = handle_2;
		MEM32(8u) = follow;
		handle = saved_handle;
		x86_call(vcObjectMarkChanged_entry, 0x0013F032u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_edx;
		return;
	}
	edx = vcClassByType(handle_2 >> 16);
	vcObjectCacheHandle = handle_2;
	ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	saved_handle = handle_2;
	MEM32(ecx + 8u) = follow;
	handle = saved_handle;
	x86_call(vcObjectMarkChanged_entry, 0x0013F021u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_edx;
}

/* The vcSkyScene class load: loads the sky's object (none in a version 0 file), reads its scale, its
   follow (from version 1, 1.0 before) and its flags (from version 2), and sets them (ObjectSetReference,
   vcSkySceneSetScale, vcSkySceneSetFollow). Hands back 1. */
uint32_t vcSkyScene_Load(uint32_t ecx, uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, esi_2 = 0, follow = 0, handle = 0, object_handle = 0, scale = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	eax = x86_call(vcObjectLoad_entry, 0x0013F05Au, 0);
	if (ebx_2 != 0u)
	{
		g_esp = g_esp + 4u;
		edi_2 = eax;
	}
	else
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		x86_call(vcObjectRelease_entry, 0x0013F065u, 0);
		g_esp = g_esp + 8u;
		edi_2 = 0u;
	}
	eax = g_esp + 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013F07Cu, 0);
	g_esp = g_esp + 8u;
	if (ebx_2 != 0u)
	{
		ecx_2 = g_esp + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013F08Fu, 0);
		g_esp = g_esp + 8u;
	}
	eax = MEM32(g_esp + 0x20u) + 0xCu;
	MEM32(eax) = 0u;
	if (ebx_2 >= 2u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013F0ABu, 0);
		g_esp = g_esp + 8u;
	}
	esi_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	handle = MEM32(g_esp);
	object_handle = MEM32(g_esp + 4u);
	ObjectSetReference(handle, object_handle);
	edx = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	handle = MEM32(g_esp);
	scale = MEM32(g_esp + 4u);
	vcSkySceneSetScale(handle, scale);
	eax = MEM32(g_esp + 0x1Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	handle = MEM32(g_esp);
	follow = MEM32(g_esp + 4u);
	vcSkySceneSetFollow(handle, follow);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcObjectRelease_entry, 0x0013F0D5u, 0);
	g_esp = g_esp + 0x1Cu;
	g_esp = g_esp + 4u;
	eax = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
	return eax;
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
	g_eax = vcSkyScene_Load(g_ecx, g_ebx, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
