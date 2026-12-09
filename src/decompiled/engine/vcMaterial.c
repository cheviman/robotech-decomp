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
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0xB0u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0014005Cu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax + 0xA0u) = 0u;
	MEM32(eax + 0xA4u) = 1u;
	MEM32(eax + 0xA8u) = 2u;
	MEM32(eax + 0xACu) = 3u;
	return eax;
}

/* The vcMaterial class destroy: lets go of its four textures (+0x50) and frees it. */
uint32_t vcMaterial_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ptr = 0;
	uint32_t t1 = 0;

	ebx = object;
	esi = ebx + 0x50u;
	edi = 4u;
	do
	{
		handle = MEM32(esi);
		g_edx = edx;
		x86_call(vcObjectRelease_entry, 0x001400A8u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	ptr = ebx;
	g_edx = edx;
	x86_call(crt_free, 0x001400B7u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcMaterial class collect: collects its four textures and hands back the changed bits with theirs. */
uint32_t vcMaterial_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, list_2 = 0;
	uint32_t t1 = 0;

	ebx = changed;
	ebp = list;
	esi = object + 0x50u;
	edi = 4u;
	do
	{
		list_2 = ebp;
		handle = MEM32(esi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x001400E1u, 2, handle, list_2);
		ebx |= eax;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	eax = ebx;
	return eax;
}

/* The vcMaterial size in bytes: 0xB0, plus the sizes of its four textures when asked with the children. */
uint32_t vcMaterial_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, what = 0;
	uint32_t t1 = 0;

	ebp = with_children;
	ebx = 0xB0u;
	if (ebp == 0u)
	{
		eax = 0xB0u;
		return eax;
	}
	esi = object + 0x50u;
	edi = 4u;
	do
	{
		what = ebp;
		handle = MEM32(esi);
		eax = x86_call(vcObjectGetSize_entry, 0x00140129u, 2, handle, what);
		ebx += eax;
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	eax = ebx;
	return eax;
}

/* The vcMaterial class reload: skips the settings its file holds (their size depends on the version)
   and, from version 5 on, reloads its four textures. Hands back 1. */
uint32_t vcMaterial_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, handle = 0;
	uint32_t stack = 0, saved_object = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	saved_object = object;
	esi = file;
	edi = version;
	if (edi >= 4u)
		stack = 0x34u;
	else
		stack = 0x40u;
	file_2 = esi;
	bytes = stack;
	x86_call(vcFileSkip_entry, 0x0014043Cu, 2, file_2, bytes);
	bytes = 0x10u;
	file_2 = esi;
	x86_call(vcFileSkip_entry, 0x00140447u, 2, file_2, bytes);
	if (edi > 7u)
	{
		bytes = 4u;
		file_2 = esi;
		x86_call(vcFileSkip_entry, 0x00140457u, 2, file_2, bytes);
	}
	if (edi >= 3u)
	{
		bytes = 4u;
		file_2 = esi;
		x86_call(vcFileSkip_entry, 0x00140467u, 2, file_2, bytes);
	}
	if (edi < 4u)
	{
		bytes = 4u;
		file_2 = esi;
		x86_call(vcFileSkip_entry, 0x00140477u, 2, file_2, bytes);
	}
	if (edi < 7u)
	{
		bytes = 8u;
		file_2 = esi;
		x86_call(vcFileSkip_entry, 0x00140487u, 2, file_2, bytes);
	}
	t1 = edi;
	edi = saved_object;
	if (t1 >= 5u)
	{
		edi += 0x50u;
		ebx = 4u;
		do
		{
			handle = MEM32(edi);
			file_2 = esi;
			x86_call(vcObjectReload_entry, 0x001404CCu, 2, file_2, handle);
			edi += 4u;
			t2 = ebx;
			ebx = t2 - 1u;
		} while (t2 != 1u);
		eax = 1u;
		return eax;
	}
	edi += 0x50u;
	ebx = 2u;
	do
	{
		handle = MEM32(edi);
		file_2 = esi;
		x86_call(vcObjectReload_entry, 0x001404A9u, 2, file_2, handle);
		edi += 4u;
		t3 = ebx;
		ebx = t3 - 1u;
	} while (t3 != 1u);
	eax = 1u;
	return eax;
}

/* The vcMaterial class copy: fills the new material from the given one (0x2C words) and takes a
   reference on each of its four textures. Hands back the new material. */
uint32_t vcMaterial_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		ebx = vcObjectCacheData;
		x86_rep_movs32(ebx, source, 0x2Cu);
		esi = ebx + 0x50u;
		edi = 4u;
		do
		{
			handle = MEM32(esi);
			x86_call(vcObjectAddRef_entry, 0x00140549u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			t1 = edi;
			edi = t1 - 1u;
			esi += 4u;
		} while (t1 != 1u);
		eax = ebx;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ebx = 0u;
		x86_rep_movs32(ebx, source, 0x2Cu);
		esi = ebx + 0x50u;
		edi = 4u;
		do
		{
			handle = MEM32(esi);
			x86_call(vcObjectAddRef_entry, 0x00140549u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			t1 = edi;
			edi = t1 - 1u;
			esi += 4u;
		} while (t1 != 1u);
		eax = ebx;
		return eax;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ebx = eax;
	x86_rep_movs32(ebx, source, 0x2Cu);
	esi = ebx + 0x50u;
	edi = 4u;
	do
	{
		handle = MEM32(esi);
		x86_call(vcObjectAddRef_entry, 0x00140549u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		t1 = edi;
		edi = t1 - 1u;
		esi += 4u;
	} while (t1 != 1u);
	eax = ebx;
	return eax;
}

/* Puts a texture in one of the material's slots (+0x50), taking a reference and releasing the one there. */
uint32_t vcMaterialSetTexture(uint32_t handle, uint32_t index, uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_index = 0;

	saved_index = index;
	eax = handle;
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
	edi = object_handle;
	handle = edi;
	x86_call(vcObjectAddRef_entry, 0x00140666u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	ebx = saved_index;
	handle = MEM32(esi + ebx * 4u + 0x50u);
	g_eax = eax;
	x86_call(vcObjectRelease_entry, 0x00140674u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(esi + ebx * 4u + 0x50u) = edi;
	return eax;
}

/* Sets the float at +0x30 of the vcMaterial a handle names, the word vcMaterial_Load reads after the
   four colours and tests against 1.0 (below it, with the flag at +0x34, the material is drawn
   translucent). vcShadowDraw gives the shadow's material (ShadowDrawMaterial) the shadow's strength
   before drawing it: (1 - distance / reach) * 192 / 255 times the fade of its time. */
void vcMaterialSetOpacity(uint32_t material, uint32_t opacity)
{
	uint32_t eax = 0;

	eax = material;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0x30u) = opacity;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		return;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x30u) = opacity;
}

/* The texture in one of the material's slots. */
uint32_t vcMaterialGetTexture(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + index * 4u + 0x50u);
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(index * 4u + 0x50u);
		return eax;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	eax = MEM32(eax + index * 4u + 0x50u);
	return eax;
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
