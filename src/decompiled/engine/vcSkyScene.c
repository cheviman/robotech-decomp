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
	uint32_t eax = 0;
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
	Vector3Set(esi, stack_200000, 0xC14B3333u, stack_C);
	eax = stack;
	MEM32(esi + 0x10u) = stack_8;
	MEM32(esi + 0x14u) = eax;
	return eax;
}

/* Fills the locked 0x1E6-vertex dome vertex buffer by calling vcSkySceneBuildDomeVertex for the six
   vertices of each of the 81 grid cells. */
uint32_t vcSkySceneFillDomeVertexBuffer(uint32_t eax)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, edi = 0, esi = 0;
	uint32_t stack = 0;

	esi = eax;
	ebp = 0u;
	do
	{
		edi = 0u;
		stack = ebp + 1u;
		do
		{
			vcSkySceneBuildDomeVertex(esi, edi, stack);
			ebx = edi + 1u;
			esi += 0x18u;
			vcSkySceneBuildDomeVertex(esi, ebx, ebp);
			esi += 0x18u;
			vcSkySceneBuildDomeVertex(esi, edi, ebp);
			esi += 0x18u;
			vcSkySceneBuildDomeVertex(esi, edi, stack);
			esi += 0x18u;
			vcSkySceneBuildDomeVertex(esi, ebx, stack);
			esi += 0x18u;
			eax_2 = vcSkySceneBuildDomeVertex(esi, ebx, ebp);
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
	uint32_t ignored = 0;

	D3DResourceReleaseIfSet(vcSkyScene_vertex_buffer(scene), &ignored, &edx);
	return edx;
}

/* Creates the 0x1E6-vertex dome vertex buffer with VertexBufferCreate, stores it at scene offset 0x10,
   locks it with D3DVertexBuffer_Lock2 and fills it with vcSkySceneFillDomeVertexBuffer. */
void vcSkySceneCreateDomeVertexBuffer(uint32_t edx, uint32_t scene)
{
	uint32_t eax = 0, ignored = 0;
	uint32_t saved_scene = 0;

	saved_scene = scene;
	VertexBufferCreate(0x1E6u, 0x18u, &eax, &ignored, &edx);
	MEM32(saved_scene + 0x10u) = eax;
	x86_call(D3DVertexBuffer_Lock2, 0x00137075u, 2, eax, 0u);
	eax = g_eax;
	vcSkySceneFillDomeVertexBuffer(eax);
}

/* Draws a node's geometry: resolves the object from vcObjectCacheHandle, builds its world transform from
   rotation or identity via Matrix3x3Identity/MatrixSetEulerAngles and
   Matrix4x4FromRotationAndTranslation, sets vertex shader 0x142 and stream source, calls
   RenderMaterialBind, enables lights with LightEnableFromObjectLists, sets texture stage states, and
   draws 5 vertices with D3DDevice_DrawVertices. */
void vcSkySceneDraw(uint32_t handle, uint32_t camera)
{
	uint32_t camera_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_AC = 0, stack_B0 = 0, stack_B4 = 0, stack_B8 = 0;
	double f0 = 0;

	eax = handle;
	g_esp = g_esp - 0x94u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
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
		Matrix3x3Identity(g_esp + 0x30u, &ignored, &ignored_2);
	else
	{
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) + 6.4f);
		MatrixSetEulerAngles(g_esp + 0x30u, 0u, 0u, 0x43340000u);
	}
	Matrix4x4FromRotationAndTranslation(g_esp + 0x54u, g_esp + 0x30u, g_esp);
	TransformSetOrDefault(g_esp + 0x54u);
	Vector3Scale(g_esp, g_esp, float_to_bits((float)x87_round(FLOAT_AT(esi + 8u) * 1e-05f)));
	VertexShaderSetCurrent(0x142u, &ignored, &ignored_3);
	VertexStreamSourceSetCached(MEM32(esi + 0x10u), 0x18u);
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
				Vector3Set(stack_B8, stack_B4, stack_B0, stack_AC);
				edi = MEM32(ebx + 0x60u) | 0x6000000u;
				MEM32(ebx + 0x60u) = edi;
				MEM32(g_esp + 0xCu) = MEM32(esi);
				RenderMaterialBind(g_esp + 0xCu, camera_2, &ignored, &ignored_3, &ebx, &camera_2, &esi, &edi);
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
			Vector3Set(stack_B8, stack_B4, stack_B0, stack_AC);
			edi = MEM32(ebx + 0x60u) | 0x6000000u;
			MEM32(ebx + 0x60u) = edi;
			MEM32(g_esp + 0xCu) = MEM32(esi);
			RenderMaterialBind(g_esp + 0xCu, camera_2, &ignored, &ignored_3, &ebx, &camera_2, &esi, &edi);
		}
		ebx = 1u;
	}
	LightEnableFromObjectLists(0u, 0u, 0u);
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
	x86_call(D3DDevice_DrawVertices, 0x001372F7u, 3, 5u, 0u, 0x1E6u);
	TransformSet(0u, 0u);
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
	uint32_t eax = 0, esi = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0013EDAAu, 2, 1u, 0x14u);
	eax = g_eax;
	edx = g_edx;
	esi = eax;
	MEM32(esi) = 0u;
	MEM32(esi + 4u) = 0xAu;
	MEM32(esi + 8u) = 0x3F800000u;
	MEM32(esi + 0xCu) = 0u;
	vcSkySceneCreateDomeVertexBuffer(edx, esi);
	return esi;
}

/* The vcSkyScene class destroy: frees the dome vertex buffer, lets go of its object (+0) and frees the
   record. */
uint32_t vcSkyScene_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, vc_sky_scene = 0;

	vc_sky_scene = object;
	edx = vcSkySceneReleaseVertexBuffer(edx, vc_sky_scene);
	vcObjectRelease(vcSkyScene_object(vc_sky_scene));
	g_edx = edx;
	x86_call(crt_free, 0x0013EDF9u, 1, vc_sky_scene);
	eax = g_eax;
	return eax;
}

/* The vcSkyScene size in bytes: 0x14, always. */
uint32_t vcSkyScene_GetSize(void)
{
	return 0x14u;
}

/* The vcSkyScene class reload: reloads its object (+0). Hands back 1. */
uint32_t vcSkyScene_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t eax = 0;

	eax = file;
	if (version != 0u)
	{
		vcObjectReload(eax, vcSkyScene_object(object));
		return 1u;
	}
	vcObjectReload(eax, 0u);
	return 1u;
}

/* Sets the object's reference field (offset 0) to arg1, releasing the old value with vcObjectRelease and
   addref'ing the new with vcObjectAddRef, then calls vcObjectMarkChanged. */
void ObjectSetReference(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	edi = handle;
	if (edi != vcObjectCacheHandle)
	{
		if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(edi >> 16);
			vcObjectCacheHandle = edi;
			ebx = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vcObjectRelease(MEM32(ebx));
	esi = saved_object_handle;
	eax = vcObjectAddRef(esi);
	MEM32(ebx) = eax;
	if (esi == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0x60u) = MEM32(eax + 0x60u) | 0x6000000u;
		vcObjectMarkChanged(edi);
		return;
	}
	if (esi == 0u || (esi & ~0xFFFFFFu) != 0u)
	{
		vcObjectMarkChanged(edi);
		return;
	}
	vcObjectCacheHandle = esi;
	eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(esi >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x60u) = MEM32(eax + 0x60u) | 0x6000000u;
	vcObjectMarkChanged(edi);
}

/* Sets +4 (scale) of the vcSkyScene a handle names and marks the object changed: the size vcSkySceneDraw
   gives the dome (10 at first). vcSkyScene_Load calls it with the word it reads after the sky's object. */
void vcSkySceneSetScale(uint32_t handle, uint32_t scale)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t saved_eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		saved_eax = eax;
		MEM32(vcObjectCacheData + 4u) = scale;
		vcObjectMarkChanged(saved_eax);
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		saved_eax = eax;
		MEM32(4u) = scale;
		vcObjectMarkChanged(saved_eax);
		return;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	saved_eax = eax;
	MEM32(ecx + 4u) = scale;
	vcObjectMarkChanged(saved_eax);
}

/* Sets +8 (follow) of the vcSkyScene a handle names and marks the object changed: how much of the
   camera's place vcSkySceneDraw puts the dome's centre at (1.0 at first). vcSkyScene_Load calls it with
   the second word of the file (from version 1). */
void vcSkySceneSetFollow(uint32_t handle, uint32_t follow)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t saved_eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		saved_eax = eax;
		MEM32(vcObjectCacheData + 8u) = follow;
		vcObjectMarkChanged(saved_eax);
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		saved_eax = eax;
		MEM32(8u) = follow;
		vcObjectMarkChanged(saved_eax);
		return;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	saved_eax = eax;
	MEM32(ecx + 8u) = follow;
	vcObjectMarkChanged(saved_eax);
}

/* The vcSkyScene class load: loads the sky's object (none in a version 0 file), reads its scale, its
   follow (from version 1, 1.0 before) and its flags (from version 2), and sets them (ObjectSetReference,
   vcSkySceneSetScale, vcSkySceneSetFollow). Hands back 1. */
uint32_t vcSkyScene_Load(uint32_t ecx, uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, esi_2 = 0;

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
	ObjectSetReference(MEM32(g_esp), MEM32(g_esp + 4u));
	edx = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	vcSkySceneSetScale(MEM32(g_esp), MEM32(g_esp + 4u));
	eax = MEM32(g_esp + 0x1Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	vcSkySceneSetFollow(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcObjectRelease_entry, 0x0013F0D5u, 0);
	g_esp = g_esp + 0x1Cu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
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
	g_eax = vcSkyScene_Load(g_ecx, g_ebx, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
