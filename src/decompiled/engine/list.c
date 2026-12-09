/**
 *    Name:        engine/list.c
 *    Description: the engine's linked lists
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Initializes a list at arg0 by zeroing its four fields (head, tail, current, count). */
void ListInit(uint32_t list)
{
	uint32_t eax = 0;

	eax = list;
	Container_first(eax) = 0u;
	Container_last(eax) = 0u;
	Container_current(eax) = 0u;
	Container_count(eax) = 0;
}

/* Sets the list's current node at offset 8 to its head and returns the head node's value, or 0 when the
   list is empty. */
void ListGetFirst(uint32_t list, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0;

	*p_ecx = list;
	eax = MEM32(*p_ecx);
	if (eax == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	MEM32(*p_ecx + 8u) = eax;
	eax = MEM32(eax);
	*p_eax = eax;
}

/* Advances the list's current node at offset 8 to the node's next pointer and returns its value, or 0 at
   the end of the list. */
void ListGetNext(uint32_t list, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0;

	*p_ecx = list;
	eax = MEM32(*p_ecx + 8u);
	if (eax != 0u)
	{
		eax = MEM32(eax + 4u);
		MEM32(*p_ecx + 8u) = eax;
		if (eax != 0u)
		{
			eax = MEM32(eax);
			*p_eax = eax;
			return;
		}
	}
	eax = 0u;
	*p_eax = eax;
}

/* Allocates a 12-byte node with crt_malloc holding arg1 and appends it to the list at arg0, updating
   head, tail, current and the count. */
void ListAppend(uint32_t edx, uint32_t list, uint32_t value)
{
	uint32_t eax = 0, ecx = 0, edx_2 = 0, size = 0;
	uint32_t saved_value = 0, saved_list = 0;

	saved_list = list;
	saved_value = value;
	size = 0xCu;
	g_edx = edx;
	x86_call(crt_malloc, 0x00118D08u, 1, size);
	eax = g_eax;
	edx = g_edx;
	ecx = saved_list;
	MEM32(eax) = 0u;
	MEM32(eax + 8u) = 0u;
	MEM32(eax + 4u) = 0u;
	edx_2 = saved_value;
	if (MEM32(ecx) != 0u)
	{
		MEM32(eax) = edx_2;
		MEM32(eax + 8u) = MEM32(ecx + 4u);
		MEM32(MEM32(ecx + 4u) + 4u) = eax;
		MEM32(ecx + 4u) = eax;
		MEM32(ecx + 8u) = eax;
		MEM32(ecx + 0xCu) = MEM32(ecx + 0xCu) + 1u;
		return;
	}
	MEM32(ecx) = eax;
	MEM32(ecx + 4u) = eax;
	MEM32(ecx + 8u) = eax;
	MEM32(eax) = edx_2;
	MEM32(ecx + 0xCu) = MEM32(ecx + 0xCu) + 1u;
}

/* Unlinks the entry at offset 8 of the container, relinks its neighbours, crt_free's it and decrements
   the entry count at offset 0xC. */
uint32_t ListRemoveCurrent(uint32_t edx, uint32_t container)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;

	esi = container;
	ecx = Container_current(esi);
	ebx = 0u;
	if (ecx == 0u || Container_first(esi) == ebx)
		return edx;
	eax = ContainerEntry_previous(ecx);
	edi = ContainerEntry_next(ecx);
	if (eax != ebx)
	{
		if (edi != ebx)
		{
			ContainerEntry_next(eax) = edi;
			ContainerEntry_previous(edi) = eax;
			ptr = Container_current(esi);
			g_edx = edx;
			x86_call(crt_free, 0x00118DEDu, 1, ptr);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			eax = Container_count(esi);
			Container_current(esi) = edi;
			Container_count(esi) = eax - 1u;
			return edx;
		}
		Container_last(esi) = eax;
		ContainerEntry_next(eax) = ebx;
		edx_2 = Container_current(esi);
		ptr = edx_2;
		g_edx = edx_2;
		x86_call(crt_free, 0x00118DCAu, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		Container_current(esi) = Container_last(esi);
		Container_count(esi)--;
		return edx_2;
	}
	if (edi != ebx)
	{
		Container_first(esi) = edi;
		ContainerEntry_previous(edi) = ebx;
		ptr = Container_current(esi);
		g_edx = edx;
		x86_call(crt_free, 0x00118DA4u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		eax = Container_count(esi);
		Container_current(esi) = Container_first(esi);
		Container_count(esi) = eax - 1u;
		return edx;
	}
	ptr = ecx;
	g_edx = edx;
	x86_call(crt_free, 0x00118D80u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	eax = Container_count(esi);
	Container_first(esi) = ebx;
	Container_last(esi) = ebx;
	Container_current(esi) = ebx;
	Container_count(esi) = eax - 1u;
	return edx;
}

/* Walks the container's entry list starting from the head at offset 0 and frees each entry with
   ListRemoveCurrent until the list is empty. */
void ListClear(uint32_t edx, uint32_t container)
{
	uint32_t eax = 0, esi = 0;

	esi = container;
	eax = Container_first(esi);
	if (eax != 0u)
		Container_current(esi) = eax;
	if (Container_current(esi) != 0u)
	{
		do
		{
			container = esi;
			edx = ListRemoveCurrent(edx, container);
		} while (Container_current(esi) != 0u);
	}
}

void ListInit_entry(void)
{
	ListInit(ARG32(0));
	g_esp += 4u;
}

void ListGetFirst_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	ListGetFirst(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ListGetNext_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	ListGetNext(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ListAppend_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ListAppend(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ListRemoveCurrent_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = ListRemoveCurrent(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ListClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ListClear(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
