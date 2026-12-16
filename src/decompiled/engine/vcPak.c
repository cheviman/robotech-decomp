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
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x00112B39u, 2, 1u, 0xCu);
	eax = g_eax;
	return eax;
}

/* The destroy callback of vcPak: lets go of every object it holds and frees their list and the record. */
uint32_t vcPak_Destroy(uint32_t pak)
{
	uint32_t eax = 0, edx = 0, esi = 0, vc_pak = 0;

	vc_pak = pak;
	esi = 0u;
	if (vcPak_object_count(vc_pak) > 0)
	{
		do
		{
			vcObjectRelease(MEM32(vcPak_objects(vc_pak) + esi * 4u));
			esi++;
		} while ((int32_t)esi < vcPak_object_count(vc_pak));
	}
	edx = vcPak_objects(vc_pak);
	g_edx = edx;
	x86_call(crt_free, 0x00112B6Fu, 1, edx);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00112B75u, 1, vc_pak);
	eax = g_eax;
	return eax;
}

/* The collect callback of vcPak: collects every object it holds (vcObjectCollectChanged) and hands back
   the changed bits it was given with theirs. */
uint32_t vcPak_Collect(uint32_t pak, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebx = 0, esi = 0, vc_collect_list = 0, vc_pak = 0;

	vc_pak = pak;
	esi = 0u;
	if (vcPak_object_count(vc_pak) <= 0)
		return changed;
	ebx = changed;
	vc_collect_list = list;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(vcPak_objects(vc_pak) + esi * 4u), vc_collect_list);
		ebx |= changed_2;
		esi++;
	} while ((int32_t)esi < vcPak_object_count(vc_pak));
	return ebx;
}

/* Hands back the size of a vcPak: 0xC bytes and 4 for each object it holds, and with a what to count the
   size of each of them too. */
uint32_t vcPak_GetSize(uint32_t pak, uint32_t what)
{
	uint32_t ebx = 0, esi = 0, object_count = 0, size = 0, vc_pak = 0, what_2 = 0;

	what_2 = what;
	vc_pak = pak;
	object_count = vcPak_object_count(vc_pak);
	ebx = object_count * 4u + 0xCu;
	if (what_2 != 0u)
	{
		esi = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				size = vcObjectGetSize(MEM32(vcPak_objects(vc_pak) + esi * 4u), what_2);
				ebx += size;
				esi++;
			} while ((int32_t)esi < vcPak_object_count(vc_pak));
		}
	}
	return ebx;
}

/* The load callback of vcPak: reads how many objects it holds and then each one (vcObjectLoad); after
   every eighth it calls the hook at 0x23D2D0, if one is set, with how far it has come and how many there
   are (the loading screen's progress). Hands back 1. */
uint32_t vcPak_Load(uint32_t file, uint32_t pak)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, file_2 = 0, object_count = 0, object_handle = 0, objects = 0, vc_pak = 0;
	uint32_t t1 = 0;

	file_2 = file;
	vc_pak = pak;
	ebx = 8u;
	vcFileReadU32(file_2, vc_pak);
	edx = g_edx;
	object_count = vcPak_object_count(vc_pak);
	MEM32(vc_pak + 0x4u) = object_count;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112C25u, 2, object_count, 4u);
	objects = g_eax;
	vcPak_objects(vc_pak) = objects;
	edi = 0u;
	if (vcPak_object_count(vc_pak) <= 0)
		return 1u;
	do
	{
		object_handle = vcObjectLoad(file_2);
		t1 = ebx;
		ebx = t1 - 1u;
		MEM32(vcPak_objects(vc_pak) + edi * 4u) = object_handle;
		if (t1 == 1u)
		{
			eax = vcPakProgressCallback;
			if (eax != 0u)
			{
				x86_icall(eax, 0x00112C52u, 0x00112C54u, 2, edi, vcPak_object_count(vc_pak));
				ebx = 8u;
			}
		}
		edi++;
	} while ((int32_t)edi < vcPak_object_count(vc_pak));
	return 1u;
}

/* The reload callback of vcPak: skips the count and reloads each object it holds from the file
   (vcObjectReload), calling the progress hook after every eighth as vcPak_Load does. Hands back 1. */
uint32_t vcPak_Reload(uint32_t file, uint32_t pak)
{
	uint32_t eax = 0, ebx = 0, esi = 0, file_2 = 0, vc_pak = 0;
	uint32_t t1 = 0;

	file_2 = file;
	ebx = 8u;
	vcFileSkip(file_2, 4u);
	vc_pak = pak;
	esi = 0u;
	if (vcPak_object_count(vc_pak) <= 0)
		return 1u;
	do
	{
		vcObjectReload(file_2, MEM32(vcPak_objects(vc_pak) + esi * 4u));
		t1 = ebx;
		ebx = t1 - 1u;
		if (t1 == 1u)
		{
			eax = vcPakProgressCallback;
			if (eax != 0u)
			{
				x86_icall(eax, 0x00112CB4u, 0x00112CB6u, 2, esi, vcPak_object_count(vc_pak));
				ebx = 8u;
			}
		}
		esi++;
	} while ((int32_t)esi < vcPak_object_count(vc_pak));
	return 1u;
}

/* Sets the function vcPak_Load and vcPak_Reload call every eighth object they load, with the object's
   number and the count: the chapter loading screen's LoadingProgressUpdate. */
uint32_t vcPakSetProgressCallback(uint32_t callback)
{
	uint32_t callback_2 = 0;

	callback_2 = callback;
	vcPakProgressCallback = callback_2;
	return callback_2;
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
