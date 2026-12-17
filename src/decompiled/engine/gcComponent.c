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
	uint32_t component = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x000D6F79u, 2, 1u, 4u);
	component = g_eax;
	gcComponent_object_handle(component) = 0u;
	return component;
}

/* Frees a gcComponent. gcAIData uses it too. */
uint32_t gcComponent_Destroy(uint32_t edx, uint32_t component)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_free, 0x000D6F9Au, 1, component);
	eax = g_eax;
	return eax;
}

/* The collect callback of gcComponent: collects the object its word holds (GameObjectCollect) and hands
   back the changed bits it was given with its. */
uint32_t gcComponent_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_bits = 0, object_handle = 0;

	object_handle = gcComponent_object_handle(object);
	changed_bits = GameObjectCollect(object_handle, list);
	changed_bits |= changed;
	return changed_bits;
}

/* Reads a gcComponent: makes the object it holds from the file (GameObjectLoad), keeps its handle and,
   when there is one, sends it message 0 down its tree (NodeSendMoved). Hands back 1. */
uint32_t gcComponent_Load(uint32_t file, uint32_t out)
{
	uint32_t ignored = 0, object_handle = 0;
	uint32_t out_2 = 0;

	out_2 = out;
	GameObjectLoad(file, &object_handle, &ignored);
	gcComponent_object_handle(out_2) = object_handle;
	if (object_handle != 0u)
		NodeSendMoved(object_handle);
	return 1u;
}

/* Hands back the size of a gcComponent: 4 bytes. gcAIData and vcMusic (for its chunk version) use it
   too. */
uint32_t gcComponent_GetSize(void)
{
	return 4u;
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
