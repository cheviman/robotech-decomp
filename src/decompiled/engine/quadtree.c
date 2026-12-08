/**
 *    Name:        engine/quadtree.c
 *    Description: the engine's quadtrees: objects kept by the square their sphere falls in
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Recursively descends the spatial node tree, returning the first leaf whose sphere (center at +0x1C,
   radius at +0x28) contains arg1 with margin arg2, or 0. */
uint32_t SpatialNodeFindLeafAtPoint(uint32_t node, uint32_t point, uint32_t margin)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	if (x87_float(margin) < 0.0001f)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	ebp = node;
	stack_14 = ebp + 0x1Cu;
	stack_18 = g_esp;
	ebx = stack_14;
	ecx = point;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_14 = g_esp;
	stack_18 = g_esp;
	ebx = stack_18;
	ecx = stack_14;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_round(FLOAT_AT(ebp + 0x28u) - x87_float(margin));
	if (f0 < 0.0f || x87_float(stack) > x87_round(f0 * f0))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(ebp + 0xCu);
	if (eax == 0u)
	{
		eax = ebp;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = margin;
	edi = point;
	margin = esi;
	point = edi;
	node = eax;
	eax = SpatialNodeFindLeafAtPoint(node, point, margin);
	if (eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	margin = esi;
	point = edi;
	node = MEM32(ebp + 0x10u);
	eax = SpatialNodeFindLeafAtPoint(node, point, margin);
	if (eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	margin = esi;
	point = edi;
	node = MEM32(ebp + 0x14u);
	eax = SpatialNodeFindLeafAtPoint(node, point, margin);
	if (eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	margin = esi;
	point = edi;
	node = MEM32(ebp + 0x18u);
	eax = SpatialNodeFindLeafAtPoint(node, point, margin);
	if (eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = ebp;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Copies the center and radius from ebx_2 into edi_2, allocates four child nodes from the pool at ebp_2,
   and recurses until the depth counter reaches the pool limit. */
uint32_t SpatialNodeSubdivide(uint32_t pool, uint32_t depth, uint32_t sphere, uint32_t parent, uint32_t node, uint32_t next_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t stack_1FFFF0 = 0, stack_1FFFFC = 0;
	double f0 = 0;

	g_esp = g_esp - 0x10u;
	stack_1FFFFC = depth;
	stack_1FFFF0 = node;
	ebx = sphere;
	ebp = pool;
	edi = stack_1FFFF0;
	MEM32(edi + 8u) = parent;
	MEM32(edi + 0x1Cu) = MEM32(ebx);
	MEM32(edi + 0x20u) = MEM32(ebx + 4u);
	eax = MEM32(ebx + 8u);
	MEM32(edi + 0x24u) = eax;
	MEM32(edi + 0x28u) = MEM32(ebx + 0xCu);
	ecx = stack_1FFFFC;
	if ((int32_t)ecx < (int32_t)(MEM32(ebp) - 1u))
	{
		esi = next_index;
		MEM32(edi + 0xCu) = MEM32(esi) * 0x2Cu + MEM32(ebp + 4u);
		eax = MEM32(esi) + 1u;
		MEM32(esi) = eax;
		MEM32(edi + 0x10u) = eax * 0x2Cu + MEM32(ebp + 4u);
		eax = MEM32(esi) + 1u;
		MEM32(esi) = eax;
		MEM32(edi + 0x14u) = eax * 0x2Cu + MEM32(ebp + 4u);
		eax = MEM32(esi) + 1u;
		MEM32(esi) = eax;
		MEM32(edi + 0x18u) = eax * 0x2Cu + MEM32(ebp + 4u);
		MEM32(esi) = MEM32(esi) + 1u;
		f0 = x87_round(FLOAT_AT(ebx + 0xCu) * 0.5);
		next_index = esi;
		node = MEM32(edi + 0xCu);
		MEM32(g_esp + 4u) = MEM32(ebx + 4u);
		MEMF(g_esp + 0xCu) = (float)f0;
		parent = edi;
		ecx++;
		sphere = g_esp;
		stack_1FFFF0 = float_to_bits((float)x87_round(f0 * 0.70710677f));
		depth = ecx;
		pool = ebp;
		stack_1FFFFC = ecx;
		MEMF(g_esp + 8u) = (float)x87_round(x87_float(stack_1FFFF0) + FLOAT_AT(ebx + 8u));
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(ebx) - x87_float(stack_1FFFF0));
		SpatialNodeSubdivide(pool, depth, sphere, parent, node, next_index);
		next_index = esi;
		node = MEM32(edi + 0x10u);
		parent = edi;
		MEMF(g_esp) = (float)x87_round(x87_float(stack_1FFFF0) + FLOAT_AT(ebx));
		sphere = g_esp;
		depth = stack_1FFFFC;
		pool = ebp;
		SpatialNodeSubdivide(pool, depth, sphere, parent, node, next_index);
		eax = MEM32(edi + 0x14u);
		next_index = esi;
		MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(ebx + 8u) - x87_float(stack_1FFFF0));
		node = eax;
		parent = edi;
		sphere = g_esp;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(ebx) - x87_float(stack_1FFFF0));
		depth = stack_1FFFFC;
		pool = ebp;
		SpatialNodeSubdivide(pool, depth, sphere, parent, node, next_index);
		eax = MEM32(edi + 0x18u);
		next_index = esi;
		MEMF(g_esp) = (float)x87_round(x87_float(stack_1FFFF0) + FLOAT_AT(ebx));
		node = eax;
		parent = edi;
		sphere = g_esp;
		depth = stack_1FFFFC;
		pool = ebp;
		eax = SpatialNodeSubdivide(pool, depth, sphere, parent, node, next_index);
	}
	g_esp = g_esp + 0x10u;
	return eax;
}

void SpatialNodeFindLeafAtPoint_entry(void)
{
	g_eax = SpatialNodeFindLeafAtPoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SpatialNodeSubdivide_entry(void)
{
	g_eax = SpatialNodeSubdivide(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}
