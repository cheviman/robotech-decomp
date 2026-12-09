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
	uint32_t container = 0;

	container = list;
	Container_first(container) = 0u;
	Container_last(container) = 0u;
	Container_current(container) = 0u;
	Container_count(container) = 0;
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
	uint32_t container_2 = 0, container_entry = 0, count = 0, current = 0, current_2 = 0, ebx = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, next = 0, previous = 0;

	container_2 = container;
	current = Container_current(container_2);
	ebx = 0u;
	if (current == 0u || Container_first(container_2) == ebx)
		return edx;
	previous = ContainerEntry_previous(current);
	next = ContainerEntry_next(current);
	if (previous != ebx)
	{
		if (next != ebx)
		{
			ContainerEntry_next(previous) = next;
			ContainerEntry_previous(next) = previous;
			current_2 = Container_current(container_2);
			g_edx = edx;
			x86_call(crt_free, 0x00118DEDu, 1, current_2);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			count = Container_count(container_2);
			Container_current(container_2) = next;
			Container_count(container_2) = count - 1u;
			return edx;
		}
		Container_last(container_2) = previous;
		ContainerEntry_next(previous) = ebx;
		edx_2 = Container_current(container_2);
		container_entry = edx_2;
		g_edx = edx_2;
		x86_call(crt_free, 0x00118DCAu, 1, container_entry);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		Container_current(container_2) = Container_last(container_2);
		Container_count(container_2)--;
		return edx_2;
	}
	if (next != ebx)
	{
		Container_first(container_2) = next;
		ContainerEntry_previous(next) = ebx;
		current_2 = Container_current(container_2);
		g_edx = edx;
		x86_call(crt_free, 0x00118DA4u, 1, current_2);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		count = Container_count(container_2);
		Container_current(container_2) = Container_first(container_2);
		Container_count(container_2) = count - 1u;
		return edx;
	}
	container_entry = current;
	g_edx = edx;
	x86_call(crt_free, 0x00118D80u, 1, container_entry);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	count = Container_count(container_2);
	Container_first(container_2) = ebx;
	Container_last(container_2) = ebx;
	Container_current(container_2) = ebx;
	Container_count(container_2) = count - 1u;
	return edx;
}

/* Walks the container's entry list starting from the head at offset 0 and frees each entry with
   ListRemoveCurrent until the list is empty. */
void ListClear(uint32_t edx, uint32_t container)
{
	uint32_t container_2 = 0, first = 0;

	container_2 = container;
	first = Container_first(container_2);
	if (first != 0u)
		Container_current(container_2) = first;
	if (Container_current(container_2) != 0u)
	{
		do
		{
			container = container_2;
			edx = ListRemoveCurrent(edx, container);
		} while (Container_current(container_2) != 0u);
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
