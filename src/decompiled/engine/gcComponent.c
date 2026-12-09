/**
 *    Name:        engine/gcComponent.c
 *    Description: the engine's gcComponent class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Makes a gcComponent: 4 bytes, one word for the handle of its one object, 0 at first. gcAIData uses it
   too. */
uint32_t gcComponent_Create(uint32_t edx)
{
	uint32_t count = 0, eax = 0, ignored = 0, size = 0;

	size = 4u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x000D6F79u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax) = 0u;
	return eax;
}

/* Frees a gcComponent. gcAIData uses it too. */
uint32_t gcComponent_Destroy(uint32_t edx, uint32_t component)
{
	uint32_t eax = 0, ignored = 0, ptr = 0;
	uint32_t saved_component = 0;

	saved_component = component;
	ptr = saved_component;
	g_edx = edx;
	x86_call(crt_free, 0x000D6F9Au, 1, ptr);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	return eax;
}

/* The collect callback of gcComponent: collects the object its word holds (GameObjectCollect) and hands
   back the changed bits it was given with its. */
uint32_t gcComponent_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, list_2 = 0, object_group_component_handle = 0, object_handle = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	object_handle = gcComponent_object_handle(object);
	list_2 = list;
	object_group_component_handle = object_handle;
	eax = GameObjectCollect(object_group_component_handle, list_2);
	eax |= saved_changed;
	return eax;
}

/* Reads a gcComponent: makes the object it holds from the file (GameObjectLoad), keeps its handle and,
   when there is one, sends it message 0 down its tree (NodeSendMoved). Hands back 1. */
uint32_t gcComponent_Load(uint32_t file, uint32_t out)
{
	uint32_t eax = 0, file_2 = 0, ignored = 0, object_handle = 0;
	uint32_t saved_out = 0;

	saved_out = out;
	file_2 = file;
	GameObjectLoad(file_2, &eax, &ignored);
	MEM32(saved_out) = eax;
	if (eax != 0u)
	{
		object_handle = eax;
		NodeSendMoved(object_handle);
	}
	eax = 1u;
	return eax;
}

/* Hands back the size of a gcComponent: 4 bytes. gcAIData and vcMusic (for its chunk version) use it
   too. */
uint32_t gcComponent_GetSize(void)
{
	uint32_t eax = 0;

	eax = 4u;
	return eax;
}

void gcComponent_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcComponent_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcComponent_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcComponent_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcComponent_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcComponent_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcComponent_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcComponent_Load(ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcComponent_GetSize_entry(void)
{
	g_eax = gcComponent_GetSize();
	g_esp += 4u;
}
