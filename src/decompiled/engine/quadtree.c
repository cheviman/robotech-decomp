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

/* Frees a quadtree. */
void vcQuadtreeDestroy(uint32_t tree, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;

	esi = tree;
	if (esi == 0u)
	{
		*p_edx = edx;
		return;
	}
	eax = MEM32(esi + 8u);
	if (eax != 0u)
	{
		do
		{
			eax = MEM32(eax + 0x14u);
		} while (eax != 0u);
	}
	ptr = MEM32(esi + 0xCu);
	g_edx = edx;
	x86_call(crt_free, 0x0013C730u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = MEM32(esi + 4u);
	g_edx = edx;
	x86_call(crt_free, 0x0013C739u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	ptr = esi;
	g_edx = edx;
	x86_call(crt_free, 0x0013C73Fu, 1, ptr);
	*p_eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	*p_edx = edx;
}

/* Takes an entry out of a quadtree and frees it. */
void vcQuadtreeRemove(uint32_t tree, uint32_t entry, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = *p_eax;
	uint32_t edx = *p_edx;
	uint32_t eax_2 = 0, ecx = 0, edx_2 = 0;

	ecx = entry;
	if (ecx == 0u)
	{
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	eax_2 = MEM32(ecx + 0x1Cu);
	if (eax_2 != 0u)
	{
		do
		{
			MEM32(eax_2 + 4u) = MEM32(eax_2 + 4u) - 1u;
			eax_2 = MEM32(eax_2 + 8u);
		} while (eax_2 != 0u);
	}
	eax_2 = MEM32(ecx + 0x14u);
	if (eax_2 != ecx)
	{
		MEM32(eax_2 + 0x18u) = MEM32(ecx + 0x18u);
		MEM32(MEM32(ecx + 0x18u) + 0x14u) = eax_2;
		edx_2 = MEM32(ecx + 0x1Cu);
		if (MEM32(edx_2) == ecx)
			MEM32(edx_2) = eax_2;
		eax = tree;
		edx = MEM32(eax + 8u);
		MEM32(ecx + 0x14u) = edx;
		MEM32(eax + 8u) = ecx;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	MEM32(MEM32(ecx + 0x1Cu)) = 0u;
	eax_2 = tree;
	edx_2 = MEM32(eax_2 + 8u);
	MEM32(ecx + 0x14u) = edx_2;
	MEM32(eax_2 + 8u) = ecx;
	*p_eax = eax_2;
	*p_edx = edx_2;
}

/* Recursively descends the spatial node tree, returning the first leaf whose sphere (center at +0x1C,
   radius at +0x28) contains arg1 with margin arg2, or 0. */
void SpatialNodeFindLeafAtPoint(uint32_t node, uint32_t point, uint32_t margin, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	if (x87_float(margin) < 0.0001f)
	{
		*p_eax = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	ebp = node;
	stack_14 = ebp + 0x1Cu;
	stack_18 = g_esp;
	ebx = stack_14;
	ecx = point;
	*p_eax = stack_18;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(*p_eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(*p_eax + 4u) = (float)f1;
	MEMF(*p_eax + 8u) = (float)t1;
	*p_edx = g_esp;
	stack_14 = *p_edx;
	stack_18 = g_esp;
	ebx = stack_18;
	ecx = stack_14;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_round(FLOAT_AT(ebp + 0x28u) - x87_float(margin));
	if (f0 < 0.0f || x87_float(stack) > x87_round(f0 * f0))
	{
		*p_eax = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_eax = MEM32(ebp + 0xCu);
	if (*p_eax == 0u)
	{
		*p_eax = ebp;
		g_esp = g_esp + 0xCu;
		return;
	}
	esi = margin;
	edi = point;
	margin = esi;
	point = edi;
	node = *p_eax;
	SpatialNodeFindLeafAtPoint(node, point, margin, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	margin = esi;
	point = edi;
	node = MEM32(ebp + 0x10u);
	SpatialNodeFindLeafAtPoint(node, point, margin, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_edx = MEM32(ebp + 0x14u);
	margin = esi;
	point = edi;
	node = *p_edx;
	SpatialNodeFindLeafAtPoint(node, point, margin, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	margin = esi;
	point = edi;
	node = MEM32(ebp + 0x18u);
	SpatialNodeFindLeafAtPoint(node, point, margin, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_eax = ebp;
	g_esp = g_esp + 0xCu;
}

/* Copies the center and radius from ebx_2 into edi_2, allocates four child nodes from the pool at ebp_2,
   and recurses until the depth counter reaches the pool limit. */
uint32_t SpatialNodeSubdivide(uint32_t pool, uint32_t depth, uint32_t sphere, uint32_t parent, uint32_t node, uint32_t next_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
	MEM32(edi + 0x24u) = MEM32(ebx + 8u);
	MEM32(edi + 0x28u) = MEM32(ebx + 0xCu);
	ecx = stack_1FFFFC;
	edx = MEM32(ebp) - 1u;
	if ((int32_t)ecx < (int32_t)edx)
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
		edx = SpatialNodeSubdivide(pool, depth, sphere, parent, node, next_index);
	}
	g_esp = g_esp + 0x10u;
	return edx;
}

/* Makes a quadtree of the given levels over a square (three words of its centre and one of its size),
   with room for the given number of entries. */
void vcQuadtreeCreate(uint32_t ecx, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t count = 0, depth = 0, eax = 0, ecx_2 = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, next_index = 0, node = 0, parent = 0, pool = 0, size = 0, sphere = 0;
	uint32_t saved_arg2 = 0, saved_arg1 = 0, saved_arg0 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	saved_arg0 = arg0;
	saved_arg1 = arg1;
	saved_arg2 = arg2;
	MEM32(g_esp) = ecx;
	size = 0x14u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CA2Cu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edi = saved_arg0;
	esi = eax;
	size = 0x2Cu;
	edx_2 = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)shl32(1u, (int)((edi * 2u) & 0x1Fu))) >> 32;
	edx_2 += edx_2 >> 31;
	count = edx_2;
	MEM32(g_esp) = edx_2;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013CA56u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx_2 = g_edx;
	MEM32(esi + 4u) = eax;
	MEM32(esi) = edi;
	next_index = g_esp;
	MEM32(g_esp) = 1u;
	node = MEM32(esi + 4u);
	parent = 0u;
	sphere = saved_arg1;
	depth = 0u;
	pool = esi;
	edx_2 = SpatialNodeSubdivide(pool, depth, sphere, parent, node, next_index);
	edi = saved_arg2;
	size = 0x20u;
	count = edi;
	MEM32(esi + 0x10u) = edi;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013CA8Au, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx_2 = g_edx;
	edx_2 = edi - 1u;
	MEM32(esi + 0xCu) = eax;
	MEM32(esi + 8u) = eax;
	MEM32(eax + 0x14u) = eax + 0x20u;
	MEM32(eax + 0x18u) = 0u;
	if ((int32_t)edx_2 > 1)
	{
		ecx_2 = eax + 0x34u;
		edx_2--;
		do
		{
			MEM32(ecx_2) = ecx_2 + 0xCu;
			MEM32(ecx_2 + 4u) = ecx_2 - 0x34u;
			t1 = edx_2;
			edx_2 = t1 - 1u;
			ecx_2 += 0x20u;
		} while (t1 != 1u);
	}
	edx_2 = edi << 5;
	ecx_2 = edx_2 + eax;
	MEM32(ecx_2 - 8u) = ((edi - 2u) << 5) + eax;
	eax = esi;
	MEM32(ecx_2 - 0xCu) = 0u;
	g_esp = g_esp + 4u;
	*p_eax = eax;
	*p_edx = edx_2;
}

/* Puts an object in a quadtree as a sphere (its centre and radius) and hands back its entry; 0 for a
   radius of a ten-thousandth or less. */
void vcQuadtreeInsert(uint32_t tree, uint32_t centre, uint32_t radius, uint32_t object, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, node = 0, point = 0;
	uint32_t saved_object = 0, saved_radius = 0;

	saved_radius = radius;
	saved_object = object;
	if (x87_float(radius) < 0.0001f)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	esi = centre;
	edi = tree;
	point = esi;
	node = MEM32(edi + 4u);
	SpatialNodeFindLeafAtPoint(node, point, radius, &eax, &ignored);
	ecx = eax;
	if (ecx == 0u)
		ecx = MEM32(edi + 4u);
	eax = MEM32(edi + 8u);
	if (eax == 0u)
		eax = 0u;
	else
		MEM32(edi + 8u) = MEM32(eax + 0x14u);
	MEM32(eax + 0x10u) = saved_object;
	MEM32(eax) = MEM32(esi);
	MEM32(eax + 4u) = MEM32(esi + 4u);
	MEM32(eax + 8u) = MEM32(esi + 8u);
	MEM32(eax + 0xCu) = saved_radius;
	MEM32(eax + 0x1Cu) = ecx;
	edx_2 = MEM32(ecx);
	if (edx_2 == 0u)
	{
		MEM32(ecx) = eax;
		MEM32(eax + 0x14u) = eax;
		MEM32(eax + 0x18u) = eax;
	}
	else
	{
		MEM32(eax + 0x18u) = MEM32(edx_2 + 0x18u);
		MEM32(eax + 0x14u) = MEM32(ecx);
		MEM32(MEM32(MEM32(ecx) + 0x18u) + 0x14u) = eax;
		edx_2 = MEM32(ecx);
		MEM32(edx_2 + 0x18u) = eax;
		MEM32(ecx) = eax;
	}
	do
	{
		MEM32(ecx + 4u) = MEM32(ecx + 4u) + 1u;
		ecx = MEM32(ecx + 8u);
	} while (ecx != 0u);
	*p_eax = eax;
	*p_edx = edx_2;
}

/* Moves a quadtree's entry to a new sphere. */
void vcQuadtreeMove(uint32_t tree, uint32_t entry, uint32_t centre, uint32_t radius, uint32_t *p_eax, uint32_t *p_edx)
{
	bool L_13CC2C = false;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, margin = 0, node = 0, point = 0;
	uint32_t stack = 0, saved_edx = 0, stack_18 = 0, saved_radius = 0, saved_tree = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	saved_tree = tree;
	saved_radius = radius;
	stack_18 = g_esp;
	ebx = entry;
	ecx = centre;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	edx = g_esp;
	stack_18 = g_esp;
	saved_edx = edx;
	ebx = saved_edx;
	ecx = stack_18;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	esi = entry;
	L_13CC2C = !(x87_float(stack) <= 0.0001f);
	if (!L_13CC2C)
	{
		f0 = FLOAT_AT(esi + 0xCu);
		t3 = x87_float(radius);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		L_13CC2C = f0 != t3;
	}
	if (L_13CC2C)
	{
		edi = centre;
		MEM32(esi) = MEM32(edi);
		eax = radius;
		ebx = eax;
		MEM32(esi + 4u) = MEM32(edi + 4u);
		edx = MEM32(edi + 8u);
		margin = ebx;
		point = edi;
		node = MEM32(esi + 0x1Cu);
		MEM32(esi + 8u) = edx;
		MEM32(esi + 0xCu) = eax;
		SpatialNodeFindLeafAtPoint(node, point, margin, &eax, &edx);
		ecx = eax;
		eax = MEM32(esi + 0x1Cu);
		if (ecx == eax)
		{
			g_esp = g_esp + 0xCu;
			*p_eax = eax;
			*p_edx = edx;
			return;
		}
		ebp = saved_tree;
		if (ecx == 0u)
		{
			edx = MEM32(ebp + 4u);
			margin = ebx;
			point = edi;
			node = edx;
			SpatialNodeFindLeafAtPoint(node, point, margin, &eax, &edx);
			ecx = eax;
			if (ecx == 0u)
				ecx = MEM32(ebp + 4u);
		}
		eax = MEM32(esi + 0x1Cu);
		if (eax != 0u)
		{
			do
			{
				MEM32(eax + 4u) = MEM32(eax + 4u) - 1u;
				eax = MEM32(eax + 8u);
			} while (eax != 0u);
		}
		eax = MEM32(esi + 0x14u);
		if (eax != esi)
		{
			MEM32(eax + 0x18u) = MEM32(esi + 0x18u);
			MEM32(MEM32(esi + 0x18u) + 0x14u) = eax;
			edx = MEM32(esi + 0x1Cu);
			if (MEM32(edx) == esi)
				MEM32(edx) = eax;
		}
		else
			MEM32(MEM32(esi + 0x1Cu)) = 0u;
		if (x87_float(saved_radius) < 0.0001f)
		{
			eax = MEM32(ebp + 8u);
			MEM32(esi + 0x14u) = eax;
			MEM32(ebp + 8u) = esi;
			g_esp = g_esp + 0xCu;
			*p_eax = eax;
			*p_edx = edx;
			return;
		}
		MEM32(esi) = MEM32(edi);
		MEM32(esi + 4u) = MEM32(edi + 4u);
		MEM32(esi + 8u) = MEM32(edi + 8u);
		MEM32(esi + 0xCu) = saved_radius;
		MEM32(esi + 0x1Cu) = ecx;
		edx = MEM32(ecx);
		eax = ecx;
		if (edx == 0u)
		{
			MEM32(ecx) = esi;
			MEM32(esi + 0x14u) = esi;
			MEM32(esi + 0x18u) = esi;
		}
		else
		{
			MEM32(esi + 0x18u) = MEM32(edx + 0x18u);
			MEM32(esi + 0x14u) = MEM32(ecx);
			MEM32(MEM32(MEM32(ecx) + 0x18u) + 0x14u) = esi;
			edx = MEM32(ecx);
			MEM32(edx + 0x18u) = esi;
			MEM32(ecx) = esi;
		}
		do
		{
			MEM32(eax + 4u) = MEM32(eax + 4u) + 1u;
			eax = MEM32(eax + 8u);
		} while (eax != 0u);
	}
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_edx = edx;
}

void vcQuadtreeDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcQuadtreeDestroy(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcQuadtreeRemove_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcQuadtreeRemove(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SpatialNodeFindLeafAtPoint_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SpatialNodeFindLeafAtPoint(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SpatialNodeSubdivide_entry(void)
{
	g_edx = SpatialNodeSubdivide(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void vcQuadtreeCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcQuadtreeCreate(g_ecx, ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcQuadtreeInsert_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcQuadtreeInsert(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcQuadtreeMove_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcQuadtreeMove(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}
