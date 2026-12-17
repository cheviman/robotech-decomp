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
	uint32_t allocated = 0, scene = 0, scene_3 = 0;

	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_calloc, 0x00134ECAu, 2, 1u, 0xCu);
	allocated = g_eax;
	ecx = g_ecx;
	edx = g_edx;
	scene_3 = allocated;
	SpaceSceneCreateVertexBuffer(ecx, edx, scene_3);
	MEM32(scene_3) = 0u;
	scene = scene_3;
	return scene;
}

/* The vcSpaceScene class destroy: lets go of its material (+0), frees its vertex buffer and the record. */
uint32_t vcSpaceScene_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t result = 0, vc_space_scene = 0;

	vc_space_scene = object;
	vcObjectRelease(vcSpaceScene_material(vc_space_scene));
	edx = SpaceSceneReleaseVertexBuffer(edx, vc_space_scene);
	g_edx = edx;
	x86_call(crt_free, 0x00134EF9u, 1, vc_space_scene);
	result = g_eax;
	return result;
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
	uint32_t material = 0, object_handle = 0, scene = 0, vc_space_scene = 0, vc_space_scene_2 = 0, vc_space_scene_handle = 0;

	vc_space_scene_handle = handle;
	if (vc_space_scene_handle != vcObjectCacheHandle)
	{
		if (vc_space_scene_handle == 0u || (vc_space_scene_handle & ~0xFFFFFFu) != 0u)
		{
			object_handle = vcObjectGet(2u, name);
			MEM32(0u) = object_handle;
			return;
		}
		vcObjectCacheHandle = vc_space_scene_handle;
		vc_space_scene = MEM32((vc_space_scene_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_space_scene_handle >> 16)));
		vcObjectCacheData = vc_space_scene;
		vc_space_scene_2 = vc_space_scene;
		material = vcObjectGet(2u, name);
		vcSpaceScene_material(vc_space_scene_2) = material;
		return;
	}
	scene = vcObjectCacheData;
	material = vcObjectGet(2u, name);
	vcSpaceScene_material(scene) = material;
}

/* The vcSpaceScene class load: nothing for version 0; otherwise reads its setting (+4) and, from version
   2 on, loads its material (+0), while version 1 files get the star material (vcSpaceSceneSetMaterial
   with StarmaterialText). Hands back 1. */
uint32_t vcSpaceScene_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t file_2 = 0, material = 0, vc_space_scene = 0, version_2 = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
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
	vcSpaceSceneSetMaterial(handle_2, StarmaterialText_VA);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[3];
} SpaceSceneFillVertices_Locals;

/* Fills arg0/3 vertex records of 0x48 bytes with random positions from Vector3Set/Vector3Normalize and
   random colours drawn from vcRandomCosmetic, writing each record's position, colour and size fields. */
uint32_t SpaceSceneFillVertices(uint32_t vertices, uint32_t ecx, uint32_t vertex_count)
{
	SpaceSceneFillVertices_Locals *local = NULL;
	uint32_t colour = 0, corner_x_bits = 0, corner_y_bits = 0, corner_z_bits = 0, ebp = 0, frame = 0, grey_base = 0, ignored = 0, ignored_2 = 0, random_number = 0, triangle_count = 0, triangles_left = 0, vertex = 0;
	uint32_t stack = 0;
	float z = 0, y = 0;
	uint32_t t1 = 0;
	double random_spread = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (SpaceSceneFillVertices_Locals *)XBOX_PTR(frame);
	vertex = vertices;
	triangle_count = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)vertex_count) >> 32;
	triangles_left = triangle_count >> 31;
	triangle_count += triangles_left;
	if ((int32_t)triangle_count <= 0)
	{
		g_esp = g_esp + 0x54u;
		return triangles_left;
	}
	stack = triangle_count;
	ebp = 0x3F800000u;
	do
	{
		random_spread = vcRandomCosmeticSpread();
		z = (float)random_spread;
		random_spread = vcRandomCosmeticSpread();
		y = (float)random_spread;
		random_spread = vcRandomCosmeticSpread();
		Vector3Set(frame + 0xCu, float_to_bits((float)random_spread), float_to_bits(y), float_to_bits(z));
		Vector3Normalize(frame + 0xCu);
		OrthonormalBasisBuildFromDirection(frame + 0x30u, frame + 0xCu, &ignored, &ignored_2);
		MatrixGetColumnX(frame + 0x24u, frame + 0x30u);
		ignored_2 = MatrixGetColumnY(frame + 0x18u, frame + 0x30u);
		random_spread = vcRandomCosmeticSpread();
		Vector3Scale(frame, frame + 0xCu, float_to_bits((float)x87_round(x87_round(random_spread * 6e+02) + 2e+03)));
		Vector3Scale(frame + 0x24u, frame + 0x24u, 0x41400000u);
		Vector3Scale(frame + 0x18u, frame + 0x18u, 0x41400000u);
		random_number = vcRandomCosmetic();
		grey_base = x86_urem64(0u, random_number, 0xAAu);
		random_number = vcRandomCosmetic();
		colour = (x86_urem64(0u, random_number, 0x44u) + grey_base) << 8;
		random_number = vcRandomCosmetic();
		colour |= (x86_urem64(0u, random_number, 0x44u) + grey_base) << 16;
		random_number = vcRandomCosmetic();
		colour = colour | (x86_urem64(0u, random_number, 0x44u) + grey_base) | 0xFF000000u;
		MEM32(vertex + 0xCu) = colour;
		MEM32(vertex + 0x24u) = colour;
		corner_y_bits = local->at_0[1];
		corner_z_bits = local->at_0[2];
		MEM32(vertex) = local->at_0[0];
		MEM32(vertex + 4u) = corner_y_bits;
		MEM32(vertex + 8u) = corner_z_bits;
		MEM32(vertex + 0x3Cu) = colour;
		Vector3Add(frame, frame, frame + 0x18u);
		corner_y_bits = local->at_0[1];
		corner_z_bits = local->at_0[2];
		MEM32(vertex + 0x18u) = local->at_0[0];
		MEM32(vertex + 0x1Cu) = corner_y_bits;
		MEM32(vertex + 0x20u) = corner_z_bits;
		Vector3Add(frame, frame, frame + 0x24u);
		corner_x_bits = local->at_0[0];
		ecx = local->at_0[2];
		MEM32(vertex + 0x34u) = local->at_0[1];
		MEM32(vertex + 0x28u) = 0x3F000000u;
		MEM32(vertex + 0x2Cu) = 0x3F000000u;
		MEM32(vertex + 0x30u) = corner_x_bits;
		MEM32(vertex + 0x38u) = ecx;
		MEM32(vertex + 0x10u) = 0u;
		MEM32(vertex + 0x14u) = ebp;
		MEM32(vertex + 0x40u) = ebp;
		MEM32(vertex + 0x44u) = ebp;
		t1 = stack;
		triangles_left = t1 - 1u;
		vertex += 0x48u;
		stack = triangles_left;
	} while (t1 != 1u);
	g_esp = g_esp + 0x54u;
	return triangles_left;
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
	float translation_x;
	float translation_y;
	float translation_z;
	uint32_t material;
	uint32_t material_flags;
} SpaceSceneDraw_Locals;

/* Resolves the scene object through vcObjectCacheHandle, clears with vcScreenClear, builds the vertex
   data with Matrix3x3Identity/Matrix4x4FromRotationAndTranslation/LightEnableFromObjectLists and draws
   it with D3DDevice_DrawVertices. */
void SpaceSceneDraw(uint32_t handle, uint32_t camera)
{
	SpaceSceneDraw_Locals *local = NULL;
	uint32_t camera_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scene = 0, vc_space_scene = 0, vc_space_scene_handle = 0;
	float position = 0, position_2 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (SpaceSceneDraw_Locals *)XBOX_PTR(frame);
	vc_space_scene_handle = handle;
	if (vc_space_scene_handle != vcObjectCacheHandle)
	{
		if (vc_space_scene_handle == 0u || (vc_space_scene_handle & ~0xFFFFFFu) != 0u)
			scene = 0u;
		else
		{
			vcObjectCacheHandle = vc_space_scene_handle;
			vc_space_scene = MEM32((vc_space_scene_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_space_scene_handle >> 16)));
			vcObjectCacheData = vc_space_scene;
			scene = vc_space_scene;
		}
	}
	else
		scene = vcObjectCacheData;
	camera_2 = camera;
	vcScreenClear(camera_2 + 0x2C0u, 1u, vcSpaceScene_clear_colour(scene), 0u, 0u);
	position = Camera_position(camera_2)[1];
	position_2 = Camera_position(camera_2)[2];
	local->translation_x = Camera_position(camera_2)[0];
	local->translation_y = position;
	local->translation_z = position_2;
	Matrix3x3Identity(frame + 0x30u, &ignored, &ignored_2);
	Matrix4x4FromRotationAndTranslation(frame + 0x54u, frame + 0x30u, frame);
	TransformSetOrDefault(frame + 0x54u);
	x86_rep_stos32(frame + 0xCu, 0u, 9u);
	local->material_flags = 0u;
	local->material = vcSpaceScene_material(scene);
	RenderMaterialBind(frame + 0xCu, camera_2, &ignored, &ignored_3);
	LightEnableFromObjectLists(0u, 0u, 0u);
	VertexShaderSetCurrent(0x142u, &ignored, &ignored_3);
	VertexStreamSourceSetCached(vcSpaceScene_vertex_buffer(scene), 0x18u);
	x86_call(D3DDevice_DrawVertices, 0x00136E79u, 3, 5u, 0u, 0x1800u);
	g_esp = g_esp + 0x94u;
}

/* Allocates a 0x1800-byte vertex buffer with VertexBufferCreate, locks it with D3DVertexBuffer_Lock2,
   sets its colour to 0xFF000000 and fills it by calling SpaceSceneFillVertices. */
void SpaceSceneCreateVertexBuffer(uint32_t ecx, uint32_t edx, uint32_t scene)
{
	uint32_t vc_space_scene = 0, vertex_buffer = 0, vertices = 0;

	vc_space_scene = scene;
	VertexBufferCreate(0x1800u, 0x18u, &vertex_buffer, &ecx, &edx);
	vcSpaceScene_vertex_buffer(vc_space_scene) = vertex_buffer;
	g_ecx = ecx;
	x86_call(D3DVertexBuffer_Lock2, 0x00136EB6u, 2, vertex_buffer, 0u);
	vertices = g_eax;
	ecx = g_ecx;
	vcSpaceScene_clear_colour(vc_space_scene) = 0xFF000000u;
	SpaceSceneFillVertices(vertices, ecx, 0x1800u);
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
