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

/* The vcMaterial class load: reads its four colours (quads before version 4, triples since), its flags
   (+0x34) and the settings each version adds, then loads its two textures (four from version 5) into its
   texture slots (+0x50). What older files lack is worked out from what they hold. Hands back 1. */
uint32_t vcMaterial_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t zero = 0;
	uint16_t eax_2 = 0;
	uint32_t buffer = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file = 0, frame = 0, ignored = 0, ignored_2 = 0, to = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	MEM32(frame + 0x14u) = arg0;
	MEM32(frame + 0x18u) = arg1;
	MEM32(frame + 0x1Cu) = arg2;
	MEM32(frame + 0x20u) = arg3;
	MEM32(frame + 0x24u) = arg4;
	MEM32(frame + 0x28u) = arg5;
	MEM32(frame + 0x2Cu) = arg6;
	ebx = MEM32(frame + 0x1Cu);
	edi = MEM32(frame + 0x18u);
	if (ebx >= 4u)
	{
		esi = MEM32(frame + 0x20u);
		buffer = esi;
		file = edi;
		count = 1u;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi + 0xCu;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi + 0x18u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		count = 1u;
		buffer = esi + 0x24u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		to = esi + 0x30u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00140238u, 2, file, to);
		ignored_2 = g_edx;
	}
	else
	{
		buffer = frame;
		file = edi;
		count = 1u;
		FileReadQuads(file, buffer, count);
		esi = MEM32(frame + 0x20u);
		ecx = MEM32(frame + 4u);
		MEMF(esi) = (float)FLOAT_AT(frame);
		edx = MEM32(frame + 8u);
		eax = MEM32(frame + 0xCu);
		MEM32(esi + 4u) = ecx;
		count = 1u;
		buffer = frame;
		file = edi;
		MEM32(esi + 8u) = edx;
		MEM32(esi + 0x30u) = eax;
		FileReadQuads(file, buffer, count);
		eax = MEM32(frame + 4u);
		ecx = MEM32(frame + 8u);
		MEM32(esi + 0xCu) = MEM32(frame);
		count = 1u;
		buffer = frame;
		file = edi;
		MEM32(esi + 0x10u) = eax;
		MEM32(esi + 0x14u) = ecx;
		FileReadQuads(file, buffer, count);
		ecx = MEM32(frame + 4u);
		edx = MEM32(frame + 8u);
		MEM32(esi + 0x18u) = MEM32(frame);
		count = 1u;
		buffer = frame;
		file = edi;
		MEM32(esi + 0x1Cu) = ecx;
		MEM32(esi + 0x20u) = edx;
		FileReadQuads(file, buffer, count);
		edx = MEM32(frame + 4u);
		eax = MEM32(frame + 8u);
		MEM32(esi + 0x24u) = MEM32(frame);
		MEM32(esi + 0x28u) = edx;
		MEM32(esi + 0x2Cu) = eax;
	}
	to = esi + 0x34u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00140245u, 2, file, to);
	ignored_2 = g_edx;
	if (ebx > 7u)
	{
		to = esi + 0x38u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00140257u, 2, file, to);
		ignored_2 = g_edx;
	}
	to = esi + 0x40u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00140264u, 2, file, to);
	ignored_2 = g_edx;
	if (ebx >= 3u)
	{
		to = esi + 0x44u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00140276u, 2, file, to);
		ignored_2 = g_edx;
	}
	to = esi + 0x48u;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x00140283u, 2, file, to);
	ignored_2 = g_edx;
	to = esi + 0x4Cu;
	file = edi;
	x86_call(vcFileReadU32_entry, 0x0014028Du, 2, file, to);
	ignored_2 = g_edx;
	if (ebx < 4u)
	{
		to = frame + 0x20u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001402A0u, 2, file, to);
		ignored_2 = g_edx;
	}
	if (ebx < 7u)
	{
		to = esi + 0x70u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001402B2u, 2, file, to);
		ignored_2 = g_edx;
		to = esi + 0x74u;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x001402BCu, 2, file, to);
		ignored_2 = g_edx;
	}
	t1 = ebx;
	ebx = esi + 0x50u;
	if (t1 >= 5u)
	{
		ebp = 4u;
		do
		{
			file = edi;
			eax = x86_call(vcObjectLoad_entry, 0x001402EEu, 1, file);
			MEM32(ebx) = eax;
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
			file = edi;
			eax = x86_call(vcObjectLoad_entry, 0x001402D6u, 1, file);
			MEM32(ebx) = eax;
			t3 = ebp;
			ebp = t3 - 1u;
			ebx += 4u;
		} while (t3 != 1u);
	}
	ebx = MEM32(frame + 0x1Cu);
	ebp = 1u;
	if (ebx > 1u)
	{
		to = esi + 0x3Cu;
		file = edi;
		x86_call(vcFileReadU32_entry, 0x00140310u, 2, file, to);
		ignored_2 = g_edx;
	}
	if (ebx > 5u)
	{
		count = 4u;
		to = esi + 0x60u;
		file = edi;
		x86_call(vcFileReadU32s_entry, 0x00140324u, 3, file, to, count);
		ignored = g_eax;
		ignored_2 = g_edx;
	}
	if (ebx > 6u)
	{
		count = 4u;
		buffer = esi + 0x70u;
		file = edi;
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	}
	if (ebx > 8u)
	{
		count = 4u;
		to = esi + 0xA0u;
		file = edi;
		x86_call(vcFileReadU32s_entry, 0x0014034Fu, 3, file, to, count);
		ignored = g_eax;
		ignored_2 = g_edx;
	}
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
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, handle = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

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
	edi = object;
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
	ebx = index;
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
