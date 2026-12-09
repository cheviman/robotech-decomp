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
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_2 = 0, ptr = 0;
	uint32_t t1 = 0;

	object_2 = object;
	esi = object_2 + 0x50u;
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
	ptr = object_2;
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
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, list_2 = 0, list_3 = 0;
	uint32_t t1 = 0;

	ebx = changed;
	list_2 = list;
	esi = object + 0x50u;
	edi = 4u;
	do
	{
		list_3 = list_2;
		handle = MEM32(esi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x001400E1u, 2, handle, list_3);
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
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, what = 0, with_children_2 = 0;
	uint32_t t1 = 0;

	with_children_2 = with_children;
	ebx = 0xB0u;
	if (with_children_2 == 0u)
	{
		eax = 0xB0u;
		return eax;
	}
	esi = object + 0x50u;
	edi = 4u;
	do
	{
		what = with_children_2;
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
uint32_t vcMaterial_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t zero = 0;
	uint16_t eax_2 = 0;
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, file = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	g_esp = g_esp - 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x20u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x28u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	if (ebx_2 >= 4u)
	{
		esi_2 = MEM32(g_esp + 0x34u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x00140238u, 0);
		g_esp = g_esp + 0x38u;
	}
	else
	{
		eax = g_esp + 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadQuads(file, buffer, count);
		esi_2 = MEM32(g_esp + 0x3Cu);
		ecx = MEM32(g_esp + 0x20u);
		MEMF(esi_2) = (float)FLOAT_AT(g_esp + 0x1Cu);
		edx = MEM32(g_esp + 0x24u);
		eax = MEM32(g_esp + 0x28u);
		MEM32(esi_2 + 4u) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		ecx = g_esp + 0x20u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		MEM32(esi_2 + 8u) = edx;
		MEM32(esi_2 + 0x30u) = eax;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadQuads(file, buffer, count);
		eax = MEM32(g_esp + 0x2Cu);
		ecx = MEM32(g_esp + 0x30u);
		MEM32(esi_2 + 0xCu) = MEM32(g_esp + 0x28u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		edx = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		MEM32(esi_2 + 0x10u) = eax;
		MEM32(esi_2 + 0x14u) = ecx;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadQuads(file, buffer, count);
		ecx = MEM32(g_esp + 0x38u);
		edx = MEM32(g_esp + 0x3Cu);
		MEM32(esi_2 + 0x18u) = MEM32(g_esp + 0x34u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		eax = g_esp + 0x38u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		MEM32(esi_2 + 0x1Cu) = ecx;
		MEM32(esi_2 + 0x20u) = edx;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadQuads(file, buffer, count);
		edx = MEM32(g_esp + 0x44u);
		eax = MEM32(g_esp + 0x48u);
		MEM32(esi_2 + 0x24u) = MEM32(g_esp + 0x40u);
		MEM32(esi_2 + 0x28u) = edx;
		MEM32(esi_2 + 0x2Cu) = eax;
		g_esp = g_esp + 0x30u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x00140245u, 0);
	g_esp = g_esp + 8u;
	if (ebx_2 > 7u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x38u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x00140257u, 0);
		g_esp = g_esp + 8u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x00140264u, 0);
	g_esp = g_esp + 8u;
	if (ebx_2 >= 3u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x00140276u, 0);
		g_esp = g_esp + 8u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x48u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x00140283u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x4Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	x86_call(vcFileReadU32_entry, 0x0014028Du, 0);
	g_esp = g_esp + 0x10u;
	if (ebx_2 < 4u)
	{
		edx = g_esp + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x001402A0u, 0);
		g_esp = g_esp + 8u;
	}
	if (ebx_2 < 7u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x70u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x001402B2u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x74u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x001402BCu, 0);
		g_esp = g_esp + 0x10u;
	}
	t1 = ebx_2;
	ebx_2 = esi_2 + 0x50u;
	if (t1 >= 5u)
	{
		ebp_2 = 4u;
		do
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			eax = x86_call(vcObjectLoad_entry, 0x001402EEu, 0);
			MEM32(ebx_2) = eax;
			ebx_2 += 4u;
			t2 = ebp_2;
			ebp_2 = t2 - 1u;
			g_esp = g_esp + 4u;
		} while (t2 != 1u);
	}
	else
	{
		ebp_2 = 2u;
		do
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			eax = x86_call(vcObjectLoad_entry, 0x001402D6u, 0);
			MEM32(ebx_2) = eax;
			ebx_2 += 4u;
			t3 = ebp_2;
			ebp_2 = t3 - 1u;
			g_esp = g_esp + 4u;
		} while (t3 != 1u);
	}
	ebx_2 = MEM32(g_esp + 0x2Cu);
	ebp_2 = 1u;
	if (ebx_2 > 1u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x3Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32_entry, 0x00140310u, 0);
		g_esp = g_esp + 8u;
	}
	if (ebx_2 > 5u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x60u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32s_entry, 0x00140324u, 0);
		g_esp = g_esp + 0xCu;
	}
	if (ebx_2 > 6u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x70u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count = MEM32(g_esp + 8u);
		FileReadTriples(file, buffer, count, &ignored, &ignored_2);
		g_esp = g_esp + 0xCu;
	}
	if (ebx_2 > 8u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0xA0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_call(vcFileReadU32s_entry, 0x0014034Fu, 0);
		g_esp = g_esp + 0xCu;
	}
	if (ebx_2 < 6u)
	{
		zero = MEM32(esi_2 + 0x50u) == 0u;
		MEM32(esi_2 + 0x60u) = (zero == 0u) * 2u + 1u;
		eax_2 = (uint16_t)MEM32(esi_2 + 0x34u);
		if (((eax_2 >> 8) & 2u) == 0u)
		{
			if (((eax_2 >> 8) & 4u) != 0u)
				MEM32(esi_2 + 0x64u) = 0x80000005u;
		}
		else
			MEM32(esi_2 + 0x64u) = 0x80000004u;
	}
	if (ebx_2 < 9u)
	{
		eax = MEM32(esi_2 + 8u);
		ecx = MEM32(esi_2);
		MEM32(esi_2 + 0x10u) = MEM32(esi_2 + 4u);
		MEM32(esi_2 + 0x14u) = eax;
		MEM32(esi_2 + 0xCu) = ecx;
		edx = 0u;
		eax = esi_2 + 0xA0u;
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
	MEM16(esi_2 + 0xA0u) = 0u;
	MEM16(esi_2 + 0xA4u) = ebp_2;
	MEM16(esi_2 + 0xA8u) = 2u;
	MEM16(esi_2 + 0xACu) = 3u;
	if ((MEM8(esi_2 + 0x34u) & 1u) == 0u)
	{
		eax = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		g_esp = g_esp + 0x20u;
		return eax;
	}
	eax = ebp_2;
	if (!(FLOAT_AT(esi_2 + 0x30u) < 1.0))
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		g_esp = g_esp + 0x20u;
		return eax;
	}
	MEM32(esi_2 + 0x3Cu) = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The vcMaterial class reload: skips the settings its file holds (their size depends on the version)
   and, from version 5 on, reloads its four textures. Hands back 1. */
uint32_t vcMaterial_Reload(uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, file_2 = 0, file_3 = 0, handle = 0, version_2 = 0;
	uint32_t stack = 0, saved_object = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	saved_object = object;
	file_2 = file;
	version_2 = version;
	if (version_2 >= 4u)
		stack = 0x34u;
	else
		stack = 0x40u;
	file_3 = file_2;
	bytes = stack;
	x86_call(vcFileSkip_entry, 0x0014043Cu, 2, file_3, bytes);
	bytes = 0x10u;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x00140447u, 2, file_3, bytes);
	if (version_2 > 7u)
	{
		bytes = 4u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00140457u, 2, file_3, bytes);
	}
	if (version_2 >= 3u)
	{
		bytes = 4u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00140467u, 2, file_3, bytes);
	}
	if (version_2 < 4u)
	{
		bytes = 4u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00140477u, 2, file_3, bytes);
	}
	if (version_2 < 7u)
	{
		bytes = 8u;
		file_3 = file_2;
		x86_call(vcFileSkip_entry, 0x00140487u, 2, file_3, bytes);
	}
	t1 = version_2;
	edi = saved_object;
	if (t1 >= 5u)
	{
		edi += 0x50u;
		ebx = 4u;
		do
		{
			handle = MEM32(edi);
			file_3 = file_2;
			x86_call(vcObjectReload_entry, 0x001404CCu, 2, file_3, handle);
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
		file_3 = file_2;
		x86_call(vcObjectReload_entry, 0x001404A9u, 2, file_3, handle);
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
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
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
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
	uint32_t eax = 0, ebx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;
	uint32_t saved_index = 0;

	saved_index = index;
	handle_2 = handle;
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
	object_handle_2 = object_handle;
	handle = object_handle_2;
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
	MEM32(esi + ebx * 4u + 0x50u) = object_handle_2;
	return eax;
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
	eax = MEM32((material_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(material_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0x30u) = opacity;
}

/* The texture in one of the material's slots. */
uint32_t vcMaterialGetTexture(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = MEM32(vcObjectCacheData + index * 4u + 0x50u);
		return eax;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		eax = MEM32(index * 4u + 0x50u);
		return eax;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
	g_eax = vcMaterial_Load(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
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
