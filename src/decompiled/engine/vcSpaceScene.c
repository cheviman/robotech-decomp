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
	uint32_t count = 0, eax = 0, esi = 0, scene = 0, size = 0;

	size = 0xCu;
	count = 1u;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_calloc, 0x00134ECAu, 2, count, size);
	eax = g_eax;
	ecx = g_ecx;
	edx = g_edx;
	esi = eax;
	scene = esi;
	SpaceSceneCreateVertexBuffer(ecx, edx, scene);
	MEM32(esi) = 0u;
	eax = esi;
	return eax;
}

/* The vcSpaceScene class destroy: lets go of its material (+0), frees its vertex buffer and the record. */
uint32_t vcSpaceScene_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, material = 0, vc_space_scene = 0, vc_space_scene_2 = 0;

	vc_space_scene = object;
	material = vcSpaceScene_material(vc_space_scene);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x00134EEDu, 1, material);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_space_scene_2 = vc_space_scene;
	edx = SpaceSceneReleaseVertexBuffer(edx, vc_space_scene_2);
	vc_space_scene_2 = vc_space_scene;
	g_edx = edx;
	x86_call(crt_free, 0x00134EF9u, 1, vc_space_scene_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcSpaceScene size in bytes: 0xC, always. */
uint32_t vcSpaceScene_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0xCu;
	return eax;
}

/* The vcSpaceScene class reload: skips the 4 bytes of its settings and, from version 2 on, reloads its
   material (+0). Hands back 1. */
uint32_t vcSpaceScene_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, file_2 = 0, file_3 = 0, material = 0, version_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	version_2 = version;
	if (version_2 != 0u)
	{
		file_2 = file;
		bytes = 4u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00134F27u, 2, file_3, bytes);
		if (version_2 >= 2u)
		{
			material = vcSpaceScene_material(saved_object);
			file_3 = file_2;
			x86_call(vcObjectReload_entry, 0x00134F3Cu, 2, file_3, material);
		}
	}
	eax = 1u;
	return eax;
}

/* Sets a vcSpaceScene's star material: the object of class 2 with the name in arg1 (vcObjectGet), kept
   in the scene's first field (+0). SkyNodeInitialize and vcSpaceScene_Load pass it StarmaterialText. */
void vcSpaceSceneSetMaterial(uint32_t handle, uint32_t name)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, type = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		{
			type = 2u;
			eax = x86_call(vcObjectGet_entry, 0x00134FC8u, 2, type, name);
			MEM32(0u) = eax;
			return;
		}
		vcObjectCacheHandle = handle_2;
		eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
		type = 2u;
		vcObjectCacheData = eax;
		esi = eax;
		eax = x86_call(vcObjectGet_entry, 0x00134FB3u, 2, type, name);
		MEM32(esi) = eax;
		return;
	}
	esi = vcObjectCacheData;
	type = 2u;
	eax = x86_call(vcObjectGet_entry, 0x00134F6Fu, 2, type, name);
	MEM32(esi) = eax;
}

/* The vcSpaceScene class load: nothing for version 0; otherwise reads its setting (+4) and, from version
   2 on, loads its material (+0), while version 1 files get the star material (vcSpaceSceneSetMaterial
   with StarmaterialText). Hands back 1. */
uint32_t vcSpaceScene_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t eax = 0, file_2 = 0, file_3 = 0, ignored = 0, name = 0, to = 0, vc_space_scene = 0, version_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	version_2 = version;
	if (version_2 == 0u)
	{
		eax = 1u;
		return eax;
	}
	vc_space_scene = object;
	file_2 = file;
	to = vc_space_scene + 4u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x00134FEEu, 2, file_3, to);
	ignored = g_edx;
	if (version_2 >= 2u)
	{
		file_3 = file_2;
		eax = x86_call(vcObjectLoad_entry, 0x00134FFCu, 1, file_3);
		vcSpaceScene_material(vc_space_scene) = eax;
		eax = 1u;
		return eax;
	}
	name = StarmaterialText_VA;
	handle = saved_handle;
	vcSpaceSceneSetMaterial(handle, name);
	eax = 1u;
	return eax;
}

/* Fills arg0/3 vertex records of 0x48 bytes with random positions from Vector3Set/Vector3Normalize and
   random colours drawn from vcRandomCosmetic, writing each record's position, colour and size fields. */
uint32_t SpaceSceneFillVertices(uint32_t eax, uint32_t ecx, uint32_t vertex_count)
{
	uint32_t a = 0, b = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, matrix = 0, matrix_2 = 0, out = 0, scale = 0, vector = 0, vector_2 = 0, x = 0, y = 0, z = 0;
	uint32_t stack = 0, stack_6C = 0, stack_200000 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x54u;
	stack_200000 = vertex_count;
	esi = eax;
	edx = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)stack_200000) >> 32;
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
		g_ecx = ecx;
		x86_call(vcRandomCosmeticSpread_entry, 0x00136BB5u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		stack = float_to_bits((float)f0);
		g_ecx = ecx;
		x86_call(vcRandomCosmeticSpread_entry, 0x00136BBEu, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		stack_6C = float_to_bits((float)f0);
		x86_call(vcRandomCosmeticSpread_entry, 0x00136BC7u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		x = float_to_bits((float)f0);
		out = g_esp + 0xCu;
		y = stack_6C;
		z = stack;
		Vector3Set(out, x, y, z);
		vector_2 = g_esp + 0xCu;
		Vector3Normalize(vector_2);
		direction = g_esp + 0xCu;
		matrix_2 = g_esp + 0x30u;
		OrthonormalBasisBuildFromDirection(matrix_2, direction, &ignored, &ignored_2, &ebp);
		matrix = g_esp + 0x30u;
		vector_2 = g_esp + 0x24u;
		MatrixGetColumnX(vector_2, matrix);
		matrix = g_esp + 0x30u;
		vector_2 = g_esp + 0x18u;
		ignored_2 = MatrixGetColumnY(vector_2, matrix);
		x86_call(vcRandomCosmeticSpread_entry, 0x00136C13u, 0);
		ignored_2 = g_ecx;
		f0 = x87_pop();
		scale = float_to_bits((float)x87_round(x87_round(f0 * 6e+02) + 2e+03));
		vector = g_esp + 0xCu;
		out = g_esp;
		Vector3Scale(out, vector, scale);
		scale = 0x41400000u;
		vector = g_esp + 0x24u;
		out = g_esp + 0x24u;
		Vector3Scale(out, vector, scale);
		scale = 0x41400000u;
		vector = g_esp + 0x18u;
		out = g_esp + 0x18u;
		Vector3Scale(out, vector, scale);
		x86_call(vcRandomCosmetic_entry, 0x00136C61u, 0);
		eax_2 = g_eax;
		ignored_2 = g_ecx;
		ebx = x86_urem64(0u, eax_2, 0xAAu);
		x86_call(vcRandomCosmetic_entry, 0x00136C71u, 0);
		eax_2 = g_eax;
		ignored_2 = g_ecx;
		edi = (x86_urem64(0u, eax_2, 0x44u) + ebx) << 8;
		x86_call(vcRandomCosmetic_entry, 0x00136C86u, 0);
		eax_2 = g_eax;
		ignored_2 = g_ecx;
		edi |= (x86_urem64(0u, eax_2, 0x44u) + ebx) << 16;
		x86_call(vcRandomCosmetic_entry, 0x00136C9Bu, 0);
		eax_2 = g_eax;
		ignored_2 = g_ecx;
		edi = edi | (x86_urem64(0u, eax_2, 0x44u) + ebx) | 0xFF000000u;
		MEM32(esi + 0xCu) = edi;
		MEM32(esi + 0x24u) = edi;
		eax_2 = MEM32(g_esp + 4u);
		ecx_2 = MEM32(g_esp + 8u);
		MEM32(esi) = MEM32(g_esp);
		MEM32(esi + 4u) = eax_2;
		b = g_esp + 0x18u;
		MEM32(esi + 8u) = ecx_2;
		a = g_esp;
		out = g_esp;
		MEM32(esi + 0x3Cu) = edi;
		Vector3Add(out, a, b);
		eax_2 = MEM32(g_esp + 4u);
		ecx_2 = MEM32(g_esp + 8u);
		MEM32(esi + 0x18u) = MEM32(g_esp);
		MEM32(esi + 0x1Cu) = eax_2;
		b = g_esp + 0x24u;
		MEM32(esi + 0x20u) = ecx_2;
		a = g_esp;
		out = g_esp;
		Vector3Add(out, a, b);
		edx = MEM32(g_esp);
		ecx = MEM32(g_esp + 8u);
		MEM32(esi + 0x34u) = MEM32(g_esp + 4u);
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
	uint32_t ignored = 0, vertex_buffer = 0;

	vertex_buffer = vcSpaceScene_vertex_buffer(scene);
	D3DResourceReleaseIfSet(vertex_buffer, &ignored, &edx);
	return edx;
}

/* Resolves the scene object through vcObjectCacheHandle, clears with vcScreenClear, builds the vertex
   data with Matrix3x3Identity/Matrix4x4FromRotationAndTranslation/LightEnableFromObjectLists and draws
   it with D3DDevice_DrawVertices. */
uint32_t SpaceSceneDraw(uint32_t ebp, uint32_t handle, uint32_t camera)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, buffer = 0, camera_2 = 0, clear_color = 0, clear_depth = 0, color = 0, count = 0, depth = 0, eax = 0, ebx = 0, edi = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, out = 0, rect = 0, rotation = 0, shader = 0, stride = 0, translation = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x94u;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	camera_2 = camera;
	depth = 0u;
	clear_depth = 0u;
	color = MEM32(ebx + 4u);
	clear_color = 1u;
	rect = camera_2 + 0x2C0u;
	x86_call(vcScreenClear_entry, 0x00136DE1u, 5, rect, clear_color, color, clear_depth, depth);
	ignored = g_eax;
	ignored_2 = g_edx;
	edx = Camera_position_BITS(camera_2)[1];
	eax = Camera_position_BITS(camera_2)[2];
	MEM32(g_esp) = Camera_position_BITS(camera_2)[0];
	matrix = g_esp + 0x30u;
	MEM32(g_esp + 4u) = edx;
	MEM32(g_esp + 8u) = eax;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	translation = g_esp;
	rotation = g_esp + 0x30u;
	out = g_esp + 0x54u;
	Matrix4x4FromRotationAndTranslation(out, rotation, translation);
	matrix = g_esp + 0x54u;
	TransformSetOrDefault(matrix);
	edi = g_esp + 0xCu;
	x86_rep_stos32(edi, 0u, 9u);
	MEM32(g_esp + 0x10u) = 0u;
	camera = camera_2;
	material = g_esp + 0xCu;
	MEM32(g_esp + 0xCu) = MEM32(ebx);
	edi += 0x24u;
	RenderMaterialBind(material, camera, &ignored, &ignored_3, &ebx, &ebp, &camera_2, &edi);
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	shader = 0x142u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_3);
	stride = 0x18u;
	buffer = MEM32(ebx + 8u);
	VertexStreamSourceSetCached(buffer, stride);
	arg2 = 0x1800u;
	arg1 = 0u;
	arg0 = 5u;
	x86_call(D3DDevice_DrawVertices, 0x00136E79u, 3, arg0, arg1, arg2);
	ignored = g_eax;
	ignored_3 = g_ecx;
	g_esp = g_esp + 0x94u;
	return ebp;
}

/* Allocates a 0x1800-byte vertex buffer with VertexBufferCreate, locks it with D3DVertexBuffer_Lock2,
   sets its colour to 0xFF000000 and fills it by calling SpaceSceneFillVertices. */
void SpaceSceneCreateVertexBuffer(uint32_t ecx, uint32_t edx, uint32_t scene)
{
	uint32_t eax = 0, ignored = 0, lock_flags = 0, stride = 0, vc_space_scene = 0, vertex_buffer = 0, vertex_count = 0;

	vc_space_scene = scene;
	stride = 0x18u;
	vertex_count = 0x1800u;
	VertexBufferCreate(vertex_count, stride, &eax, &ecx, &edx);
	lock_flags = 0u;
	vertex_buffer = eax;
	vcSpaceScene_vertex_buffer(vc_space_scene) = eax;
	g_ecx = ecx;
	x86_call(D3DVertexBuffer_Lock2, 0x00136EB6u, 2, vertex_buffer, lock_flags);
	eax = g_eax;
	ecx = g_ecx;
	ignored = g_edx;
	vcSpaceScene_clear_colour(vc_space_scene) = 0xFF000000u;
	vertex_count = 0x1800u;
	SpaceSceneFillVertices(eax, ecx, vertex_count);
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = SpaceSceneDraw(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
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
