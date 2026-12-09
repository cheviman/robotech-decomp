/**
 *    Name:        engine/vcPak.c
 *    Description: the engine's vcPak class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcPak: allocates its 0xC bytes, zeroed. */
uint32_t vcPak_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 0xCu;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112B39u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The destroy callback of vcPak: lets go of every object it holds and frees their list and the record. */
uint32_t vcPak_Destroy(uint32_t pak)
{
	uint32_t eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ptr = 0, vc_pak = 0;

	vc_pak = pak;
	esi = 0u;
	if (vcPak_object_count(vc_pak) > 0)
	{
		do
		{
			handle = MEM32(vcPak_objects(vc_pak) + esi * 4u);
			x86_call(vcObjectRelease_entry, 0x00112B5Cu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			esi++;
		} while ((int32_t)esi < vcPak_object_count(vc_pak));
	}
	edx = vcPak_objects(vc_pak);
	ptr = edx;
	g_edx = edx;
	x86_call(crt_free, 0x00112B6Fu, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = vc_pak;
	g_edx = edx;
	x86_call(crt_free, 0x00112B75u, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The collect callback of vcPak: collects every object it holds (vcObjectCollectChanged) and hands back
   the changed bits it was given with theirs. */
uint32_t vcPak_Collect(uint32_t pak, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, handle = 0, list_2 = 0, vc_pak = 0;

	vc_pak = pak;
	esi = 0u;
	if (vcPak_object_count(vc_pak) <= 0)
	{
		eax = changed;
		return eax;
	}
	ebx = changed;
	ebp = list;
	do
	{
		list_2 = ebp;
		handle = MEM32(vcPak_objects(vc_pak) + esi * 4u);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00112BA5u, 2, handle, list_2);
		ebx |= eax;
		esi++;
	} while ((int32_t)esi < vcPak_object_count(vc_pak));
	eax = ebx;
	return eax;
}

/* Hands back the size of a vcPak: 0xC bytes and 4 for each object it holds, and with a what to count the
   size of each of them too. */
uint32_t vcPak_GetSize(uint32_t pak, uint32_t what)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, handle = 0, object_count = 0, vc_pak = 0, what_2 = 0;

	ebp = what;
	vc_pak = pak;
	object_count = vcPak_object_count(vc_pak);
	ebx = object_count * 4u + 0xCu;
	if (ebp != 0u)
	{
		esi = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				what_2 = ebp;
				handle = MEM32(vcPak_objects(vc_pak) + esi * 4u);
				eax = x86_call(vcObjectGetSize_entry, 0x00112BEDu, 2, handle, what_2);
				ebx += eax;
				esi++;
			} while ((int32_t)esi < vcPak_object_count(vc_pak));
		}
	}
	eax = ebx;
	return eax;
}

/* The load callback of vcPak: reads how many objects it holds and then each one (vcObjectLoad); after
   every eighth it calls the hook at 0x23D2D0, if one is set, with how far it has come and how many there
   are (the loading screen's progress). Hands back 1. */
uint32_t vcPak_Load(uint32_t file, uint32_t pak)
{
	uint32_t arg0 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, file_2 = 0, ignored = 0, object_count = 0, object_count_2 = 0, size = 0, to = 0, vc_pak = 0;
	uint32_t t1 = 0;

	ebp = file;
	vc_pak = pak;
	to = vc_pak;
	file_2 = ebp;
	ebx = 8u;
	x86_call(vcFileReadU32_entry, 0x00112C18u, 2, file_2, to);
	edx = g_edx;
	object_count_2 = vcPak_object_count(vc_pak);
	size = 4u;
	count = object_count_2;
	MEM32(vc_pak + 0x4u) = object_count_2;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112C25u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	vcPak_objects(vc_pak) = eax;
	edi = 0u;
	if (vcPak_object_count(vc_pak) <= 0)
	{
		eax = 1u;
		return eax;
	}
	do
	{
		file_2 = ebp;
		eax = x86_call(vcObjectLoad_entry, 0x00112C39u, 1, file_2);
		t1 = ebx;
		ebx = t1 - 1u;
		MEM32(vcPak_objects(vc_pak) + edi * 4u) = eax;
		if (t1 == 1u)
		{
			eax = vcPakProgressCallback;
			if (eax != 0u)
			{
				object_count = vcPak_object_count(vc_pak);
				arg0 = edi;
				x86_icall(eax, 0x00112C52u, 0x00112C54u, 2, arg0, object_count);
				ebx = 8u;
			}
		}
		edi++;
	} while ((int32_t)edi < vcPak_object_count(vc_pak));
	eax = 1u;
	return eax;
}

/* The reload callback of vcPak: skips the count and reloads each object it holds from the file
   (vcObjectReload), calling the progress hook after every eighth as vcPak_Load does. Hands back 1. */
uint32_t vcPak_Reload(uint32_t file, uint32_t pak)
{
	uint32_t arg0 = 0, bytes = 0, eax = 0, ebp = 0, ebx = 0, esi = 0, file_2 = 0, handle = 0, object_count = 0, vc_pak = 0;
	uint32_t saved_pak = 0;
	uint32_t t1 = 0;

	saved_pak = pak;
	ebp = file;
	bytes = 4u;
	file_2 = ebp;
	ebx = 8u;
	x86_call(vcFileSkip_entry, 0x00112C85u, 2, file_2, bytes);
	vc_pak = saved_pak;
	esi = 0u;
	if (vcPak_object_count(vc_pak) <= 0)
	{
		eax = 1u;
		return eax;
	}
	do
	{
		handle = MEM32(vcPak_objects(vc_pak) + esi * 4u);
		file_2 = ebp;
		x86_call(vcObjectReload_entry, 0x00112CA1u, 2, file_2, handle);
		t1 = ebx;
		ebx = t1 - 1u;
		if (t1 == 1u)
		{
			eax = vcPakProgressCallback;
			if (eax != 0u)
			{
				object_count = vcPak_object_count(vc_pak);
				arg0 = esi;
				x86_icall(eax, 0x00112CB4u, 0x00112CB6u, 2, arg0, object_count);
				ebx = 8u;
			}
		}
		esi++;
	} while ((int32_t)esi < vcPak_object_count(vc_pak));
	eax = 1u;
	return eax;
}

/* Sets the function vcPak_Load and vcPak_Reload call every eighth object they load, with the object's
   number and the count: the chapter loading screen's LoadingProgressUpdate. */
uint32_t vcPakSetProgressCallback(uint32_t callback)
{
	uint32_t eax = 0;

	eax = callback;
	vcPakProgressCallback = eax;
	return eax;
}

void vcPak_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPak_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPak_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPak_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPak_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPak_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPak_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPak_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPak_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPak_Load(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPak_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcPak_Reload(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcPakSetProgressCallback_entry(void)
{
	g_eax = vcPakSetProgressCallback(ARG32(0));
	g_esp += 4u;
}
