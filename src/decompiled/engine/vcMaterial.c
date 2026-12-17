/**
 *    Name:        engine/vcMaterial.c
 *    Description: the engine's vcMaterial class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcMaterial class create: a zeroed material of 0xB0 bytes whose four texture slots (+0xA0 to +0xAC)
   read 0, 1, 2 and 3. */
uint32_t vcMaterial_Create(uint32_t edx)
{
	uint32_t allocated = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0014005Cu, 2, 1u, 0xB0u);
	allocated = g_eax;
	MEM32(allocated + 0xA0u) = 0u;
	MEM32(allocated + 0xA4u) = 1u;
	MEM32(allocated + 0xA8u) = 2u;
	MEM32(allocated + 0xACu) = 3u;
	return allocated;
}

/* The vcMaterial class destroy: lets go of its four textures (+0x50) and frees it. */
uint32_t vcMaterial_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t freed = 0, texture_ptr = 0, textures_left = 0, vc_material = 0;
	uint32_t t1 = 0;

	vc_material = object;
	texture_ptr = vc_material + 0x50u;
	textures_left = 4u;
	do
	{
		vcObjectRelease(MEM32(texture_ptr));
		texture_ptr += 4u;
		t1 = textures_left;
		textures_left = t1 - 1u;
	} while (t1 != 1u);
	g_edx = edx;
	x86_call(crt_free, 0x001400B7u, 1, vc_material);
	freed = g_eax;
	return freed;
}

/* The vcMaterial class collect: collects its four textures and hands back the changed bits with theirs. */
uint32_t vcMaterial_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, list_2 = 0, result = 0, texture_ptr = 0, textures_left = 0;
	uint32_t t1 = 0;

	changed_bits = changed;
	list_2 = list;
	texture_ptr = object + 0x50u;
	textures_left = 4u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(texture_ptr), list_2);
		changed_bits |= changed_2;
		texture_ptr += 4u;
		t1 = textures_left;
		textures_left = t1 - 1u;
	} while (t1 != 1u);
	result = changed_bits;
	return result;
}

/* The vcMaterial size in bytes: 0xB0, plus the sizes of its four textures when asked with the children. */
uint32_t vcMaterial_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t result = 0, size = 0, texture_ptr = 0, textures_left = 0, total_size = 0, with_children_2 = 0;
	uint32_t t1 = 0;

	with_children_2 = with_children;
	total_size = 0xB0u;
	if (with_children_2 == 0u)
	{
		result = 0xB0u;
		return result;
	}
	texture_ptr = object + 0x50u;
	textures_left = 4u;
	do
	{
		size = vcObjectGetSize(MEM32(texture_ptr), with_children_2);
		total_size += size;
		texture_ptr += 4u;
		t1 = textures_left;
		textures_left = t1 - 1u;
	} while (t1 != 1u);
	result = total_size;
	return result;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	float at_C;
	uint8_t gap_10[4];
	uint32_t handle;    /* the handle of a vcMaterial */
	uint32_t file;
	uint32_t version;
	uint32_t at_20[4];
} vcMaterial_Load_Locals;

/* The vcMaterial class load: reads its four colours (quads before version 4, triples since), its flags
   (+0x34) and the settings each version adds, then loads its two textures (four from version 5) into its
   texture slots (+0x50). What older files lack is worked out from what they hold. Hands back 1. */
uint32_t vcMaterial_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t material, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcMaterial_Load_Locals *local = NULL;
	uint32_t zero = 0;
	uint16_t flags = 0;
	uint32_t ebp = 0, file_2 = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, material_data = 0, object_handle = 0, quad_y = 0, quad_y_3 = 0, quad_z_2 = 0, quad_z_3 = 0, result = 0, stage_mode_ptr = 0, stage_texcoord = 0, texture_ptr = 0, textures_left = 0, version_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	float blue = 0, diffuse_x = 0, diffuse_z = 0, green = 0, quad_w = 0, quad_y_2 = 0, quad_z = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (vcMaterial_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->version = version;
	local->at_20[0] = material;
	local->at_20[1] = arg4;
	local->at_20[2] = arg5;
	local->at_20[3] = arg6;
	version_2 = local->version;
	file_2 = local->file;
	if (version_2 >= 4u)
	{
		material_data = local->at_20[0];
		FileReadTriples(file_2, material_data, 1u, &ignored, &ignored_2);
		FileReadTriples(file_2, material_data + 0xCu, 1u, &ignored, &ignored_2);
		FileReadTriples(file_2, material_data + 0x18u, 1u, &ignored, &ignored_2);
		FileReadTriples(file_2, material_data + 0x24u, 1u, &ignored, &ignored_2);
		vcFileReadU32(file_2, material_data + 0x30u);
	}
	else
	{
		FileReadQuads(file_2, frame, 1u);
		material_data = local->at_20[0];
		green = local->at_0[1].f;
		ColorRGB_red(vcMaterial_diffuse_VA(material_data)) = (float)x87_float(local->at_0[0].u);
		blue = local->at_0[2].f;
		quad_w = local->at_C;
		ColorRGB_green(vcMaterial_diffuse_VA(material_data)) = green;
		ColorRGB_blue(vcMaterial_diffuse_VA(material_data)) = blue;
		vcMaterial_alpha(material_data) = quad_w;
		FileReadQuads(file_2, frame, 1u);
		quad_y = local->at_0[1].u;
		quad_z_3 = local->at_0[2].u;
		MEM32(material_data + 0xCu) = local->at_0[0].u;
		MEM32(material_data + 0x10u) = quad_y;
		MEM32(material_data + 0x14u) = quad_z_3;
		FileReadQuads(file_2, frame, 1u);
		quad_y_3 = local->at_0[1].u;
		quad_z_2 = local->at_0[2].u;
		MEM32(material_data + 0x18u) = local->at_0[0].u;
		MEM32(material_data + 0x1Cu) = quad_y_3;
		MEM32(material_data + 0x20u) = quad_z_2;
		FileReadQuads(file_2, frame, 1u);
		quad_y_2 = local->at_0[1].f;
		quad_z = local->at_0[2].f;
		ColorRGB_red(vcMaterial_emissive_VA(material_data)) = local->at_0[0].f;
		ColorRGB_green(vcMaterial_emissive_VA(material_data)) = quad_y_2;
		ColorRGB_blue(vcMaterial_emissive_VA(material_data)) = quad_z;
	}
	vcFileReadU32(file_2, material_data + 0x34u);
	if (version_2 > 7u)
		vcFileReadU32(file_2, material_data + 0x38u);
	vcFileReadU32(file_2, material_data + 0x40u);
	if (version_2 >= 3u)
		vcFileReadU32(file_2, material_data + 0x44u);
	vcFileReadU32(file_2, material_data + 0x48u);
	vcFileReadU32(file_2, material_data + 0x4Cu);
	if (version_2 < 4u)
		vcFileReadU32(file_2, frame + 0x20u);
	if (version_2 < 7u)
	{
		vcFileReadU32(file_2, material_data + 0x70u);
		vcFileReadU32(file_2, material_data + 0x74u);
	}
	t1 = version_2;
	texture_ptr = material_data + 0x50u;
	if (t1 >= 5u)
	{
		textures_left = 4u;
		do
		{
			object_handle = vcObjectLoad(file_2);
			MEM32(texture_ptr) = object_handle;
			t2 = textures_left;
			textures_left = t2 - 1u;
			texture_ptr += 4u;
		} while (t2 != 1u);
	}
	else
	{
		textures_left = 2u;
		do
		{
			object_handle = vcObjectLoad(file_2);
			MEM32(texture_ptr) = object_handle;
			t3 = textures_left;
			textures_left = t3 - 1u;
			texture_ptr += 4u;
		} while (t3 != 1u);
	}
	version_2 = local->version;
	ebp = 1u;
	if (version_2 > 1u)
		vcFileReadU32(file_2, material_data + 0x3Cu);
	if (version_2 > 5u)
		vcFileReadU32s(file_2, material_data + 0x60u, 4u);
	if (version_2 > 6u)
		FileReadTriples(file_2, material_data + 0x70u, 4u, &ignored, &ignored_2);
	if (version_2 > 8u)
		vcFileReadU32s(file_2, material_data + 0xA0u, 4u);
	if (version_2 < 6u)
	{
		zero = vcMaterial_textures(material_data)[0] == 0u;
		vcMaterial_texture_flags(material_data)[0] = (zero == 0u) * 2u + 1u;
		flags = (uint16_t)vcMaterial_flags(material_data);
		if (((flags >> 8) & 2u) == 0u)
		{
			if (((flags >> 8) & 4u) != 0u)
				vcMaterial_texture_flags(material_data)[1] = 0x80000005u;
		}
		else
			vcMaterial_texture_flags(material_data)[1] = 0x80000004u;
	}
	if (version_2 < 9u)
	{
		diffuse_z = ColorRGB_blue(vcMaterial_diffuse_VA(material_data));
		diffuse_x = ColorRGB_red(vcMaterial_diffuse_VA(material_data));
		MEMF(material_data + 0x10u) = ColorRGB_green(vcMaterial_diffuse_VA(material_data));
		MEMF(material_data + 0x14u) = diffuse_z;
		MEMF(material_data + 0xCu) = diffuse_x;
		i = 0u;
		stage_mode_ptr = material_data + 0xA0u;
		do
		{
			stage_texcoord = MEM32(stage_mode_ptr - 0x40u);
			if ((stage_texcoord & 0x8000000u) != 0u)
				MEM32(stage_mode_ptr) = i;
			if ((int32_t)stage_texcoord < 0)
				MEM32(stage_mode_ptr) = 0x10000u;
			if ((stage_texcoord & 0x4000000u) != 0u)
				MEM32(stage_mode_ptr) = 0u;
			stage_mode_ptr += 4u;
			i++;
		} while ((int32_t)i < 4);
	}
	MEM16(vcMaterial_texture_stages_VA(material_data)) = 0u;
	MEM16(vcMaterial_texture_stages_VA(material_data) + 0x4u) = ebp;
	MEM16(vcMaterial_texture_stages_VA(material_data) + 0x8u) = 2u;
	MEM16(vcMaterial_texture_stages_VA(material_data) + 0xCu) = 3u;
	if ((((uint8_t)vcMaterial_flags(material_data)) & 1u) == 0u)
	{
		result = ebp;
		g_esp = g_esp + 0x30u;
		return result;
	}
	result = ebp;
	if (!((double)vcMaterial_alpha(material_data) < 1.0))
	{
		g_esp = g_esp + 0x30u;
		return result;
	}
	vcMaterial_draw_list(material_data) = ebp;
	g_esp = g_esp + 0x30u;
	return result;
}

/* The vcMaterial class reload: skips the settings its file holds (their size depends on the version)
   and, from version 5 on, reloads its four textures. Hands back 1. */
uint32_t vcMaterial_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t file_2 = 0, texture_ptr = 0, textures_left = 0, version_2 = 0;
	uint32_t bytes = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	file_2 = file;
	version_2 = version;
	if (version_2 >= 4u)
		bytes = 0x34u;
	else
		bytes = 0x40u;
	vcFileSkip(file_2, bytes);
	vcFileSkip(file_2, 0x10u);
	if (version_2 > 7u)
		vcFileSkip(file_2, 4u);
	if (version_2 >= 3u)
		vcFileSkip(file_2, 4u);
	if (version_2 < 4u)
		vcFileSkip(file_2, 4u);
	if (version_2 < 7u)
		vcFileSkip(file_2, 8u);
	t1 = version_2;
	texture_ptr = object;
	if (t1 >= 5u)
	{
		texture_ptr += 0x50u;
		textures_left = 4u;
		do
		{
			vcObjectReload(file_2, MEM32(texture_ptr));
			texture_ptr += 4u;
			t2 = textures_left;
			textures_left = t2 - 1u;
		} while (t2 != 1u);
		return 1u;
	}
	texture_ptr += 0x50u;
	textures_left = 2u;
	do
	{
		vcObjectReload(file_2, MEM32(texture_ptr));
		texture_ptr += 4u;
		t3 = textures_left;
		textures_left = t3 - 1u;
	} while (t3 != 1u);
	return 1u;
}

/* The vcMaterial class copy: fills the new material from the given one (0x2C words) and takes a
   reference on each of its four textures. Hands back the new material. */
uint32_t vcMaterial_Copy(uint32_t handle, uint32_t source)
{
	uint32_t texture_ptr = 0, textures_left = 0, vc_material = 0, vc_material_2 = 0, vc_material_handle = 0;
	uint32_t t1 = 0;

	vc_material_handle = handle;
	if (vc_material_handle == vcObjectCacheHandle)
	{
		vc_material_2 = vcObjectCacheData;
		x86_rep_movs32(vc_material_2, source, 0x2Cu);
		texture_ptr = vc_material_2 + 0x50u;
		textures_left = 4u;
		do
		{
			vcObjectAddRef(MEM32(texture_ptr));
			t1 = textures_left;
			textures_left = t1 - 1u;
			texture_ptr += 4u;
		} while (t1 != 1u);
		return vc_material_2;
	}
	if (vc_material_handle == 0u || (vc_material_handle & ~0xFFFFFFu) != 0u)
	{
		vc_material_2 = 0u;
		x86_rep_movs32(vc_material_2, source, 0x2Cu);
		texture_ptr = vc_material_2 + 0x50u;
		textures_left = 4u;
		do
		{
			vcObjectAddRef(MEM32(texture_ptr));
			t1 = textures_left;
			textures_left = t1 - 1u;
			texture_ptr += 4u;
		} while (t1 != 1u);
		return vc_material_2;
	}
	vcObjectCacheHandle = vc_material_handle;
	vc_material = MEM32((vc_material_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_material_handle >> 16)));
	vcObjectCacheData = vc_material;
	vc_material_2 = vc_material;
	x86_rep_movs32(vc_material_2, source, 0x2Cu);
	texture_ptr = vc_material_2 + 0x50u;
	textures_left = 4u;
	do
	{
		vcObjectAddRef(MEM32(texture_ptr));
		t1 = textures_left;
		textures_left = t1 - 1u;
		texture_ptr += 4u;
	} while (t1 != 1u);
	return vc_material_2;
}

/* Puts a texture in one of the material's slots (+0x50), taking a reference and releasing the one there. */
uint32_t vcMaterialSetTexture(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t index_2 = 0, object_handle_2 = 0, object_handle_3 = 0, vc_material = 0, vc_material_2 = 0, vc_material_handle = 0;

	vc_material_handle = handle;
	if (vc_material_handle != vcObjectCacheHandle)
	{
		if (vc_material_handle == 0u || (vc_material_handle & ~0xFFFFFFu) != 0u)
			vc_material_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_material_handle;
			vc_material = MEM32((vc_material_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_material_handle >> 16)));
			vcObjectCacheData = vc_material;
			vc_material_2 = vc_material;
		}
	}
	else
		vc_material_2 = vcObjectCacheData;
	object_handle_3 = object_handle;
	object_handle_2 = vcObjectAddRef(object_handle_3);
	index_2 = index;
	g_eax = object_handle_2;
	object_handle_2 = vcObjectRelease(vcMaterial_textures(vc_material_2)[(int32_t)index_2]);
	vcMaterial_textures(vc_material_2)[(int32_t)index_2] = object_handle_3;
	return object_handle_2;
}

/* Sets the float at +0x30 of the vcMaterial a handle names, the word vcMaterial_Load reads after the
   four colours and tests against 1.0 (below it, with the flag at +0x34, the material is drawn
   translucent). vcShadowDraw gives the shadow's material (ShadowDrawMaterial) the shadow's strength
   before drawing it: (1 - distance / reach) * 192 / 255 times the fade of its time. */
void vcMaterialSetOpacity(uint32_t material, uint32_t opacity)
{
	uint32_t vc_material = 0, vc_material_handle = 0;

	vc_material_handle = material;
	if (vc_material_handle == vcObjectCacheHandle)
	{
		vc_material = vcObjectCacheData;
		if (vc_material != 0u)
			vcMaterial_alpha_BITS(vc_material) = opacity;
		return;
	}
	if (vc_material_handle == 0u || (vc_material_handle & ~0xFFFFFFu) != 0u)
		return;
	vcObjectCacheHandle = vc_material_handle;
	vc_material = MEM32((vc_material_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_material_handle >> 16)));
	vcObjectCacheData = vc_material;
	if (vc_material != 0u)
		vcMaterial_alpha_BITS(vc_material) = opacity;
}

/* The texture in one of the material's slots. */
uint32_t vcMaterialGetTexture(uint32_t handle, uint32_t index)
{
	uint32_t vc_material = 0, vc_material_handle = 0;

	vc_material_handle = handle;
	if (vc_material_handle == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + index * 4u + 0x50u);
	if (vc_material_handle == 0u || (vc_material_handle & ~0xFFFFFFu) != 0u)
		return MEM32(index * 4u + 0x50u);
	vcObjectCacheHandle = vc_material_handle;
	vc_material = MEM32((vc_material_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_material_handle >> 16)));
	vcObjectCacheData = vc_material;
	return vcMaterial_textures(vc_material)[(int32_t)index];
}

void vcMaterial_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterial_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterial_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterial_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterial_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterial_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterial_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterial_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterialSetTexture_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcMaterialSetTexture(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcMaterialSetOpacity_entry(void)
{
	vcMaterialSetOpacity(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcMaterialGetTexture_entry(void)
{
	g_eax = vcMaterialGetTexture(ARG32(0), ARG32(1));
	g_esp += 4u;
}
