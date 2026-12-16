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
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0014005Cu, 2, 1u, 0xB0u);
	eax = g_eax;
	MEM32(eax + 0xA0u) = 0u;
	MEM32(eax + 0xA4u) = 1u;
	MEM32(eax + 0xA8u) = 2u;
	MEM32(eax + 0xACu) = 3u;
	return eax;
}

/* The vcMaterial class destroy: lets go of its four textures (+0x50) and frees it. */
uint32_t vcMaterial_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, edi = 0, esi = 0, object_2 = 0;
	uint32_t t1 = 0;

	object_2 = object;
	esi = object_2 + 0x50u;
	edi = 4u;
	do
	{
		vcObjectRelease(MEM32(esi));
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	g_edx = edx;
	x86_call(crt_free, 0x001400B7u, 1, object_2);
	eax = g_eax;
	return eax;
}

/* The vcMaterial class collect: collects its four textures and hands back the changed bits with theirs. */
uint32_t vcMaterial_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebx = 0, edi = 0, esi = 0, list_2 = 0;
	uint32_t t1 = 0;

	ebx = changed;
	list_2 = list;
	esi = object + 0x50u;
	edi = 4u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(esi), list_2);
		ebx |= changed_2;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	return ebx;
}

/* The vcMaterial size in bytes: 0xB0, plus the sizes of its four textures when asked with the children. */
uint32_t vcMaterial_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t ebx = 0, edi = 0, esi = 0, size = 0, with_children_2 = 0;
	uint32_t t1 = 0;

	with_children_2 = with_children;
	ebx = 0xB0u;
	if (with_children_2 == 0u)
		return 0xB0u;
	esi = object + 0x50u;
	edi = 4u;
	do
	{
		size = vcObjectGetSize(MEM32(esi), with_children_2);
		ebx += size;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	return ebx;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint8_t gap_10[4];
	uint32_t at_14[3];
	uint32_t at_20[4];
} vcMaterial_Load_Locals;

/* The vcMaterial class load: reads its four colours (quads before version 4, triples since), its flags
   (+0x34) and the settings each version adds, then loads its two textures (four from version 5) into its
   texture slots (+0x50). What older files lack is worked out from what they hold. Hands back 1. */
uint32_t vcMaterial_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcMaterial_Load_Locals *local = NULL;
	uint32_t zero = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (vcMaterial_Load_Locals *)XBOX_PTR(frame);
	local->at_14[0] = arg0;
	local->at_14[1] = arg1;
	local->at_14[2] = arg2;
	local->at_20[0] = arg3;
	local->at_20[1] = arg4;
	local->at_20[2] = arg5;
	local->at_20[3] = arg6;
	ebx = local->at_14[2];
	edi = local->at_14[1];
	if (ebx >= 4u)
	{
		esi = local->at_20[0];
		FileReadTriples(edi, esi, 1u, &ignored, &ignored_2);
		FileReadTriples(edi, esi + 0xCu, 1u, &ignored, &ignored_2);
		FileReadTriples(edi, esi + 0x18u, 1u, &ignored, &ignored_2);
		FileReadTriples(edi, esi + 0x24u, 1u, &ignored, &ignored_2);
		vcFileReadU32(edi, esi + 0x30u);
	}
	else
	{
		FileReadQuads(edi, frame, 1u);
		esi = local->at_20[0];
		ecx = local->at_0[1];
		MEMF(esi) = (float)x87_float(local->at_0[0]);
		edx = local->at_0[2];
		eax = local->at_0[3];
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
		MEM32(esi + 0x30u) = eax;
		FileReadQuads(edi, frame, 1u);
		eax = local->at_0[1];
		ecx = local->at_0[2];
		MEM32(esi + 0xCu) = local->at_0[0];
		MEM32(esi + 0x10u) = eax;
		MEM32(esi + 0x14u) = ecx;
		FileReadQuads(edi, frame, 1u);
		ecx = local->at_0[1];
		edx = local->at_0[2];
		MEM32(esi + 0x18u) = local->at_0[0];
		MEM32(esi + 0x1Cu) = ecx;
		MEM32(esi + 0x20u) = edx;
		FileReadQuads(edi, frame, 1u);
		edx = local->at_0[1];
		eax = local->at_0[2];
		MEM32(esi + 0x24u) = local->at_0[0];
		MEM32(esi + 0x28u) = edx;
		MEM32(esi + 0x2Cu) = eax;
	}
	vcFileReadU32(edi, esi + 0x34u);
	if (ebx > 7u)
		vcFileReadU32(edi, esi + 0x38u);
	vcFileReadU32(edi, esi + 0x40u);
	if (ebx >= 3u)
		vcFileReadU32(edi, esi + 0x44u);
	vcFileReadU32(edi, esi + 0x48u);
	vcFileReadU32(edi, esi + 0x4Cu);
	if (ebx < 4u)
		vcFileReadU32(edi, frame + 0x20u);
	if (ebx < 7u)
	{
		vcFileReadU32(edi, esi + 0x70u);
		vcFileReadU32(edi, esi + 0x74u);
	}
	t1 = ebx;
	ebx = esi + 0x50u;
	if (t1 >= 5u)
	{
		ebp = 4u;
		do
		{
			object_handle = vcObjectLoad(edi);
			MEM32(ebx) = object_handle;
			t2 = ebp;
			ebp = t2 - 1u;
			ebx += 4u;
		} while (t2 != 1u);
	}
	else
	{
		ebp = 2u;
		do
		{
			object_handle = vcObjectLoad(edi);
			MEM32(ebx) = object_handle;
			t3 = ebp;
			ebp = t3 - 1u;
			ebx += 4u;
		} while (t3 != 1u);
	}
	ebx = local->at_14[2];
	ebp = 1u;
	if (ebx > 1u)
		vcFileReadU32(edi, esi + 0x3Cu);
	if (ebx > 5u)
		vcFileReadU32s(edi, esi + 0x60u, 4u);
	if (ebx > 6u)
		FileReadTriples(edi, esi + 0x70u, 4u, &ignored, &ignored_2);
	if (ebx > 8u)
		vcFileReadU32s(edi, esi + 0xA0u, 4u);
	if (ebx < 6u)
	{
		zero = MEM32(esi + 0x50u) == 0u;
		MEM32(esi + 0x60u) = (zero == 0u) * 2u + 1u;
		eax_2 = (uint16_t)MEM32(esi + 0x34u);
		if (((eax_2 >> 8) & 2u) == 0u)
		{
			if (((eax_2 >> 8) & 4u) != 0u)
				MEM32(esi + 0x64u) = 0x80000005u;
		}
		else
			MEM32(esi + 0x64u) = 0x80000004u;
	}
	if (ebx < 9u)
	{
		eax = MEM32(esi + 8u);
		ecx = MEM32(esi);
		MEM32(esi + 0x10u) = MEM32(esi + 4u);
		MEM32(esi + 0x14u) = eax;
		MEM32(esi + 0xCu) = ecx;
		edx = 0u;
		eax = esi + 0xA0u;
		do
		{
			ecx = MEM32(eax - 0x40u);
			if ((ecx & 0x8000000u) != 0u)
				MEM32(eax) = edx;
			if ((int32_t)ecx < 0)
				MEM32(eax) = 0x10000u;
			if ((ecx & 0x4000000u) != 0u)
				MEM32(eax) = 0u;
			eax += 4u;
			edx++;
		} while ((int32_t)edx < 4);
	}
	MEM16(esi + 0xA0u) = 0u;
	MEM16(esi + 0xA4u) = ebp;
	MEM16(esi + 0xA8u) = 2u;
	MEM16(esi + 0xACu) = 3u;
	if ((MEM8(esi + 0x34u) & 1u) == 0u)
	{
		eax = ebp;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	eax = ebp;
	if (!(FLOAT_AT(esi + 0x30u) < 1.0))
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	MEM32(esi + 0x3Cu) = ebp;
	g_esp = g_esp + 0x30u;
	return eax;
}

/* The vcMaterial class reload: skips the settings its file holds (their size depends on the version)
   and, from version 5 on, reloads its four textures. Hands back 1. */
uint32_t vcMaterial_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t ebx = 0, edi = 0, file_2 = 0, version_2 = 0;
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
	edi = object;
	if (t1 >= 5u)
	{
		edi += 0x50u;
		ebx = 4u;
		do
		{
			vcObjectReload(file_2, MEM32(edi));
			edi += 4u;
			t2 = ebx;
			ebx = t2 - 1u;
		} while (t2 != 1u);
		return 1u;
	}
	edi += 0x50u;
	ebx = 2u;
	do
	{
		vcObjectReload(file_2, MEM32(edi));
		edi += 4u;
		t3 = ebx;
		ebx = t3 - 1u;
	} while (t3 != 1u);
	return 1u;
}

/* The vcMaterial class copy: fills the new material from the given one (0x2C words) and takes a
   reference on each of its four textures. Hands back the new material. */
uint32_t vcMaterial_Copy(uint32_t handle, uint32_t source)
{
	uint32_t ebx = 0, edi = 0, esi = 0, handle_2 = 0, vc_object_cache_data = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		x86_rep_movs32(ebx, source, 0x2Cu);
		esi = ebx + 0x50u;
		edi = 4u;
		do
		{
			vcObjectAddRef(MEM32(esi));
			t1 = edi;
			edi = t1 - 1u;
			esi += 4u;
		} while (t1 != 1u);
		return ebx;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		x86_rep_movs32(ebx, source, 0x2Cu);
		esi = ebx + 0x50u;
		edi = 4u;
		do
		{
			vcObjectAddRef(MEM32(esi));
			t1 = edi;
			edi = t1 - 1u;
			esi += 4u;
		} while (t1 != 1u);
		return ebx;
	}
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	ebx = vc_object_cache_data;
	x86_rep_movs32(ebx, source, 0x2Cu);
	esi = ebx + 0x50u;
	edi = 4u;
	do
	{
		vcObjectAddRef(MEM32(esi));
		t1 = edi;
		edi = t1 - 1u;
		esi += 4u;
	} while (t1 != 1u);
	return ebx;
}

/* Puts a texture in one of the material's slots (+0x50), taking a reference and releasing the one there. */
uint32_t vcMaterialSetTexture(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t esi = 0, handle_2 = 0, index_2 = 0, object_handle_2 = 0, object_handle_3 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	object_handle_3 = object_handle;
	object_handle_2 = vcObjectAddRef(object_handle_3);
	index_2 = index;
	g_eax = object_handle_2;
	object_handle_2 = vcObjectRelease(MEM32(esi + index_2 * 4u + 0x50u));
	MEM32(esi + index_2 * 4u + 0x50u) = object_handle_3;
	return object_handle_2;
}

/* Sets the float at +0x30 of the vcMaterial a handle names, the word vcMaterial_Load reads after the
   four colours and tests against 1.0 (below it, with the flag at +0x34, the material is drawn
   translucent). vcShadowDraw gives the shadow's material (ShadowDrawMaterial) the shadow's strength
   before drawing it: (1 - distance / reach) * 192 / 255 times the fade of its time. */
void vcMaterialSetOpacity(uint32_t material, uint32_t opacity)
{
	uint32_t eax = 0, material_2 = 0;

	material_2 = material;
	if (material_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0x30u) = opacity;
		return;
	}
	if (material_2 == 0u || (material_2 & ~0xFFFFFFu) != 0u)
		return;
	vcObjectCacheHandle = material_2;
	eax = MEM32((material_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(material_2 >> 16)));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x30u) = opacity;
}

/* The texture in one of the material's slots. */
uint32_t vcMaterialGetTexture(uint32_t handle, uint32_t index)
{
	uint32_t handle_2 = 0, vc_object_cache_data = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
		return MEM32(vcObjectCacheData + index * 4u + 0x50u);
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		return MEM32(index * 4u + 0x50u);
	vcObjectCacheHandle = handle_2;
	vc_object_cache_data = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	return MEM32(vc_object_cache_data + index * 4u + 0x50u);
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
