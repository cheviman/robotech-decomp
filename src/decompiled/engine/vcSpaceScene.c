/**
 *    Name:        engine/vcSpaceScene.c
 *    Description: the engine's vcSpaceScene class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcSpaceScene class create: a record of 0xC bytes with no material, and the vertex buffer the space
   background is drawn from (SpaceSceneCreateVertexBuffer). */
uint32_t vcSpaceScene_Create(uint32_t ecx, uint32_t edx)
{
	uint32_t eax = 0, esi = 0;

	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_calloc, 0x00134ECAu, 2, 1u, 0xCu);
	eax = g_eax;
	ecx = g_ecx;
	edx = g_edx;
	esi = eax;
	SpaceSceneCreateVertexBuffer(ecx, edx, esi);
	MEM32(esi) = 0u;
	return esi;
}

/* The vcSpaceScene class destroy: lets go of its material (+0), frees its vertex buffer and the record. */
uint32_t vcSpaceScene_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, vc_space_scene = 0;

	vc_space_scene = object;
	vcObjectRelease(vcSpaceScene_material(vc_space_scene));
	edx = SpaceSceneReleaseVertexBuffer(edx, vc_space_scene);
	g_edx = edx;
	x86_call(crt_free, 0x00134EF9u, 1, vc_space_scene);
	eax = g_eax;
	return eax;
}

/* The vcSpaceScene size in bytes: 0xC, always. */
uint32_t vcSpaceScene_GetSize(void)
{
	return 0xCu;
}

/* The vcSpaceScene class reload: skips the 4 bytes of its settings and, from version 2 on, reloads its
   material (+0). Hands back 1. */
uint32_t vcSpaceScene_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t file_2 = 0, version_2 = 0;

	version_2 = version;
	if (version_2 != 0u)
	{
		file_2 = file;
		vcFileSkip(file_2, 4u);
		if (version_2 >= 2u)
			vcObjectReload(file_2, vcSpaceScene_material(object));
	}
	return 1u;
}

/* Sets a vcSpaceScene's star material: the object of class 2 with the name in arg1 (vcObjectGet), kept
   in the scene's first field (+0). SkyNodeInitialize and vcSpaceScene_Load pass it StarmaterialText. */
void vcSpaceSceneSetMaterial(uint32_t handle, uint32_t name)
{
	uint32_t esi = 0, handle_2 = 0, object_handle = 0, vc_object_cache_data = 0, vc_object_cache_data_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			object_handle = vcObjectGet(2u, name);
			MEM32(0u) = object_handle;
			return;
		}
		vcObjectCacheHandle = handle_2;
		vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
		vcObjectCacheData = vc_object_cache_data;
		vc_object_cache_data_2 = vc_object_cache_data;
		object_handle = vcObjectGet(2u, name);
		MEM32(vc_object_cache_data_2) = object_handle;
		return;
	}
	esi = vcObjectCacheData;
	object_handle = vcObjectGet(2u, name);
	MEM32(esi) = object_handle;
}

/* The vcSpaceScene class load: nothing for version 0; otherwise reads its setting (+4) and, from version
   2 on, loads its material (+0), while version 1 files get the star material (vcSpaceSceneSetMaterial
   with StarmaterialText). Hands back 1. */
uint32_t vcSpaceScene_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t file_2 = 0, material = 0, vc_space_scene = 0, version_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	version_2 = version;
	if (version_2 == 0u)
		return 1u;
	vc_space_scene = object;
	file_2 = file;
	vcFileReadU32(file_2, vc_space_scene + 4u);
	if (version_2 >= 2u)
	{
		material = vcObjectLoad(file_2);
		vcSpaceScene_material(vc_space_scene) = material;
		return 1u;
	}
	vcSpaceSceneSetMaterial(saved_handle, StarmaterialText_VA);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[3];
} SpaceSceneFillVertices_Locals;

/* Fills arg0/3 vertex records of 0x48 bytes with random positions from Vector3Set/Vector3Normalize and
   random colours drawn from vcRandomCosmetic, writing each record's position, colour and size fields. */
uint32_t SpaceSceneFillVertices(uint32_t eax, uint32_t ecx, uint32_t vertex_count)
{
	SpaceSceneFillVertices_Locals *local = NULL;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, random_number = 0;
	uint32_t stack_200000 = 0;
	float stack = 0, stack_6C = 0;
	uint32_t t1 = 0;
	double random_spread = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (SpaceSceneFillVertices_Locals *)XBOX_PTR(frame);
	esi = eax;
	edx = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)vertex_count) >> 32;
	eax_2 = edx >> 31;
	edx += eax_2;
	if ((int32_t)edx <= 0)
	{
		g_esp = g_esp + 0x54u;
		return eax_2;
	}
	stack_200000 = edx;
	ebp = 0x3F800000u;
	do
	{
		random_spread = vcRandomCosmeticSpread();
		stack = (float)random_spread;
		random_spread = vcRandomCosmeticSpread();
		stack_6C = (float)random_spread;
		random_spread = vcRandomCosmeticSpread();
		Vector3Set(frame + 0xCu, float_to_bits((float)random_spread), float_to_bits(stack_6C), float_to_bits(stack));
		Vector3Normalize(frame + 0xCu);
		OrthonormalBasisBuildFromDirection(frame + 0x30u, frame + 0xCu, &ignored, &ignored_2);
		MatrixGetColumnX(frame + 0x24u, frame + 0x30u);
		ignored_2 = MatrixGetColumnY(frame + 0x18u, frame + 0x30u);
		random_spread = vcRandomCosmeticSpread();
		Vector3Scale(frame, frame + 0xCu, float_to_bits((float)x87_round(x87_round(random_spread * 6e+02) + 2e+03)));
		Vector3Scale(frame + 0x24u, frame + 0x24u, 0x41400000u);
		Vector3Scale(frame + 0x18u, frame + 0x18u, 0x41400000u);
		random_number = vcRandomCosmetic();
		ebx = x86_urem64(0u, random_number, 0xAAu);
		random_number = vcRandomCosmetic();
		edi = (x86_urem64(0u, random_number, 0x44u) + ebx) << 8;
		random_number = vcRandomCosmetic();
		edi |= (x86_urem64(0u, random_number, 0x44u) + ebx) << 16;
		random_number = vcRandomCosmetic();
		edi = edi | (x86_urem64(0u, random_number, 0x44u) + ebx) | 0xFF000000u;
		MEM32(esi + 0xCu) = edi;
		MEM32(esi + 0x24u) = edi;
		eax_2 = local->at_0[1];
		ecx_2 = local->at_0[2];
		MEM32(esi) = local->at_0[0];
		MEM32(esi + 4u) = eax_2;
		MEM32(esi + 8u) = ecx_2;
		MEM32(esi + 0x3Cu) = edi;
		Vector3Add(frame, frame, frame + 0x18u);
		eax_2 = local->at_0[1];
		ecx_2 = local->at_0[2];
		MEM32(esi + 0x18u) = local->at_0[0];
		MEM32(esi + 0x1Cu) = eax_2;
		MEM32(esi + 0x20u) = ecx_2;
		Vector3Add(frame, frame, frame + 0x24u);
		edx = local->at_0[0];
		ecx = local->at_0[2];
		MEM32(esi + 0x34u) = local->at_0[1];
		MEM32(esi + 0x28u) = 0x3F000000u;
		MEM32(esi + 0x2Cu) = 0x3F000000u;
		MEM32(esi + 0x30u) = edx;
		MEM32(esi + 0x38u) = ecx;
		MEM32(esi + 0x10u) = 0u;
		MEM32(esi + 0x14u) = ebp;
		MEM32(esi + 0x40u) = ebp;
		MEM32(esi + 0x44u) = ebp;
		t1 = stack_200000;
		eax_2 = t1 - 1u;
		esi += 0x48u;
		stack_200000 = eax_2;
	} while (t1 != 1u);
	g_esp = g_esp + 0x54u;
	return eax_2;
}

/* Takes the vertex buffer stored at offset 8 of the space scene and passes it to
   D3DResourceReleaseIfSet, probably to release it. */
uint32_t SpaceSceneReleaseVertexBuffer(uint32_t edx, uint32_t scene)
{
	uint32_t ignored = 0;

	D3DResourceReleaseIfSet(vcSpaceScene_vertex_buffer(scene), &ignored, &edx);
	return edx;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[2];
} SpaceSceneDraw_Locals;

/* Resolves the scene object through vcObjectCacheHandle, clears with vcScreenClear, builds the vertex
   data with Matrix3x3Identity/Matrix4x4FromRotationAndTranslation/LightEnableFromObjectLists and draws
   it with D3DDevice_DrawVertices. */
void SpaceSceneDraw(uint32_t handle, uint32_t camera)
{
	SpaceSceneDraw_Locals *local = NULL;
	uint32_t camera_2 = 0, ebx = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vc_object_cache_data = 0;
	float position = 0, position_2 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (SpaceSceneDraw_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = vc_object_cache_data;
			ebx = vc_object_cache_data;
		}
	}
	else
		ebx = vcObjectCacheData;
	camera_2 = camera;
	vcScreenClear(camera_2 + 0x2C0u, 1u, MEM32(ebx + 4u), 0u, 0u);
	position = Camera_position(camera_2)[1];
	position_2 = Camera_position(camera_2)[2];
	local->at_0[0] = Camera_position(camera_2)[0];
	local->at_0[1] = position;
	local->at_0[2] = position_2;
	Matrix3x3Identity(frame + 0x30u, &ignored, &ignored_2);
	Matrix4x4FromRotationAndTranslation(frame + 0x54u, frame + 0x30u, frame);
	TransformSetOrDefault(frame + 0x54u);
	x86_rep_stos32(frame + 0xCu, 0u, 9u);
	local->at_C[1] = 0u;
	local->at_C[0] = MEM32(ebx);
	RenderMaterialBind(frame + 0xCu, camera_2, &ignored, &ignored_3);
	LightEnableFromObjectLists(0u, 0u, 0u);
	VertexShaderSetCurrent(0x142u, &ignored, &ignored_3);
	VertexStreamSourceSetCached(MEM32(ebx + 8u), 0x18u);
	x86_call(D3DDevice_DrawVertices, 0x00136E79u, 3, 5u, 0u, 0x1800u);
	g_esp = g_esp + 0x94u;
}

/* Allocates a 0x1800-byte vertex buffer with VertexBufferCreate, locks it with D3DVertexBuffer_Lock2,
   sets its colour to 0xFF000000 and fills it by calling SpaceSceneFillVertices. */
void SpaceSceneCreateVertexBuffer(uint32_t ecx, uint32_t edx, uint32_t scene)
{
	uint32_t eax = 0, vc_space_scene = 0, vertex_buffer = 0;

	vc_space_scene = scene;
	VertexBufferCreate(0x1800u, 0x18u, &vertex_buffer, &ecx, &edx);
	vcSpaceScene_vertex_buffer(vc_space_scene) = vertex_buffer;
	g_ecx = ecx;
	x86_call(D3DVertexBuffer_Lock2, 0x00136EB6u, 2, vertex_buffer, 0u);
	eax = g_eax;
	ecx = g_ecx;
	vcSpaceScene_clear_colour(vc_space_scene) = 0xFF000000u;
	SpaceSceneFillVertices(eax, ecx, 0x1800u);
}

void vcSpaceScene_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpaceScene_Create(g_ecx, g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpaceScene_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpaceScene_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpaceScene_GetSize_entry(void)
{
	g_eax = vcSpaceScene_GetSize();
	g_esp += 4u;
}

void vcSpaceScene_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpaceScene_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpaceSceneSetMaterial_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcSpaceSceneSetMaterial(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSpaceScene_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSpaceScene_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpaceSceneFillVertices_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpaceSceneFillVertices(g_eax, g_ecx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpaceSceneReleaseVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = SpaceSceneReleaseVertexBuffer(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpaceSceneDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpaceSceneDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpaceSceneCreateVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpaceSceneCreateVertexBuffer(g_ecx, g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
