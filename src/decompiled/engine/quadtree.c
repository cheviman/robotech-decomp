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
	uint32_t vc_quadtree = 0, vc_quadtree_entry = 0;

	vc_quadtree = tree;
	if (vc_quadtree == 0u)
	{
		*p_edx = edx;
		return;
	}
	vc_quadtree_entry = vcQuadtree_free_entries(vc_quadtree);
	if (vc_quadtree_entry != 0u)
	{
		do
		{
			vc_quadtree_entry = vcQuadtreeEntry_next(vc_quadtree_entry);
		} while (vc_quadtree_entry != 0u);
	}
	g_edx = edx;
	x86_call(crt_free, 0x0013C730u, 1, vcQuadtree_entries(vc_quadtree));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013C739u, 1, vcQuadtree_nodes(vc_quadtree));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013C73Fu, 1, vc_quadtree);
	*p_eax = g_eax;
	edx = g_edx;
	*p_edx = edx;
}

/* Takes an entry out of a quadtree and frees it. */
void vcQuadtreeRemove(uint32_t tree, uint32_t entry, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t next = 0, node = 0, vc_quadtree_entry = 0, vc_quadtree_node = 0;

	vc_quadtree_entry = entry;
	if (vc_quadtree_entry == 0u)
	{
		return;
	}
	vc_quadtree_node = vcQuadtreeEntry_node(vc_quadtree_entry);
	if (vc_quadtree_node != 0u)
	{
		do
		{
			vcQuadtreeNode_entry_count(vc_quadtree_node)--;
			vc_quadtree_node = vcQuadtreeNode_parent(vc_quadtree_node);
		} while (vc_quadtree_node != 0u);
	}
	next = vcQuadtreeEntry_next(vc_quadtree_entry);
	if (next != vc_quadtree_entry)
	{
		vcQuadtreeEntry_previous(next) = vcQuadtreeEntry_previous(vc_quadtree_entry);
		vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vc_quadtree_entry)) = next;
		node = vcQuadtreeEntry_node(vc_quadtree_entry);
		if (vcQuadtreeNode_first_entry(node) == vc_quadtree_entry)
			vcQuadtreeNode_first_entry(node) = next;
		*p_eax = tree;
		*p_edx = vcQuadtree_free_entries(*p_eax);
		vcQuadtreeEntry_next(vc_quadtree_entry) = *p_edx;
		vcQuadtree_free_entries(*p_eax) = vc_quadtree_entry;
		return;
	}
	vcQuadtreeNode_first_entry(vcQuadtreeEntry_node(vc_quadtree_entry)) = 0u;
	*p_eax = tree;
	*p_edx = vcQuadtree_free_entries(*p_eax);
	vcQuadtreeEntry_next(vc_quadtree_entry) = *p_edx;
	vcQuadtree_free_entries(*p_eax) = vc_quadtree_entry;
}

/* Recursively descends the spatial node tree, returning the first leaf whose sphere (center at +0x1C,
   radius at +0x28) contains arg1 with margin arg2, or 0. */
void SpatialNodeFindLeafAtPoint(uint32_t node, uint32_t point, uint32_t margin, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebx = 0, ecx = 0, frame = 0, margin_2 = 0, node_2 = 0, point_2 = 0, point_3 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	if (x87_float(margin) < 0.0001f)
	{
		*p_eax = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	node_2 = node;
	ebx = node_2 + 0x1Cu;
	point_2 = point;
	*p_eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(point_2 + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(point_2 + 8u));
	MEMF(*p_eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(point_2));
	MEMF(*p_eax + 4u) = (float)f1;
	MEMF(*p_eax + 8u) = (float)t1;
	*p_edx = frame;
	ebx = frame;
	ecx = *p_edx;
	stack = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0 = x87_round(FLOAT_AT(node_2 + 0x28u) - x87_float(margin));
	if (f0 < 0.0f || stack > x87_round(f0 * f0))
	{
		*p_eax = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_eax = MEM32(node_2 + 0xCu);
	if (*p_eax == 0u)
	{
		*p_eax = node_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	margin_2 = margin;
	point_3 = point;
	SpatialNodeFindLeafAtPoint(*p_eax, point_3, margin_2, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	SpatialNodeFindLeafAtPoint(MEM32(node_2 + 0x10u), point_3, margin_2, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_edx = MEM32(node_2 + 0x14u);
	SpatialNodeFindLeafAtPoint(*p_edx, point_3, margin_2, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	SpatialNodeFindLeafAtPoint(MEM32(node_2 + 0x18u), point_3, margin_2, p_eax, p_edx);
	if (*p_eax != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_eax = node_2;
	g_esp = g_esp + 0xCu;
}

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float at_8[2];
} SpatialNodeSubdivide_Locals;

/* Copies the center and radius from ebx_2 into edi_2, allocates four child nodes from the pool at ebp_2,
   and recurses until the depth counter reaches the pool limit. */
uint32_t SpatialNodeSubdivide(uint32_t pool, uint32_t depth, uint32_t sphere, uint32_t parent, uint32_t node, uint32_t next_index)
{
	SpatialNodeSubdivide_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, next_index_2 = 0, node_2 = 0, pool_2 = 0, sphere_2 = 0;
	uint32_t saved_ecx = 0;
	float stack_1FFFF0 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (SpatialNodeSubdivide_Locals *)XBOX_PTR(frame);
	sphere_2 = sphere;
	pool_2 = pool;
	node_2 = node;
	MEM32(node_2 + 8u) = parent;
	MEM32(node_2 + 0x1Cu) = MEM32(sphere_2);
	MEM32(node_2 + 0x20u) = MEM32(sphere_2 + 4u);
	MEM32(node_2 + 0x24u) = MEM32(sphere_2 + 8u);
	MEM32(node_2 + 0x28u) = MEM32(sphere_2 + 0xCu);
	ecx = depth;
	edx = MEM32(pool_2) - 1u;
	if ((int32_t)ecx < (int32_t)edx)
	{
		next_index_2 = next_index;
		MEM32(node_2 + 0xCu) = MEM32(next_index_2) * 0x2Cu + MEM32(pool_2 + 4u);
		eax = MEM32(next_index_2) + 1u;
		MEM32(next_index_2) = eax;
		MEM32(node_2 + 0x10u) = eax * 0x2Cu + MEM32(pool_2 + 4u);
		eax = MEM32(next_index_2) + 1u;
		MEM32(next_index_2) = eax;
		MEM32(node_2 + 0x14u) = eax * 0x2Cu + MEM32(pool_2 + 4u);
		eax = MEM32(next_index_2) + 1u;
		MEM32(next_index_2) = eax;
		MEM32(node_2 + 0x18u) = eax * 0x2Cu + MEM32(pool_2 + 4u);
		MEM32(next_index_2) = MEM32(next_index_2) + 1u;
		f0 = x87_round(FLOAT_AT(sphere_2 + 0xCu) * 0.5);
		node = MEM32(node_2 + 0xCu);
		local->at_4 = MEM32(sphere_2 + 4u);
		local->at_8[1] = (float)f0;
		ecx++;
		stack_1FFFF0 = (float)x87_round(f0 * 0.70710677f);
		saved_ecx = ecx;
		local->at_8[0] = (float)x87_round(stack_1FFFF0 + FLOAT_AT(sphere_2 + 8u));
		local->at_0 = (float)x87_round(FLOAT_AT(sphere_2) - stack_1FFFF0);
		SpatialNodeSubdivide(pool_2, ecx, frame, node_2, node, next_index_2);
		node = MEM32(node_2 + 0x10u);
		local->at_0 = (float)x87_round(stack_1FFFF0 + FLOAT_AT(sphere_2));
		SpatialNodeSubdivide(pool_2, saved_ecx, frame, node_2, node, next_index_2);
		eax = MEM32(node_2 + 0x14u);
		local->at_8[0] = (float)x87_round(FLOAT_AT(sphere_2 + 8u) - stack_1FFFF0);
		local->at_0 = (float)x87_round(FLOAT_AT(sphere_2) - stack_1FFFF0);
		SpatialNodeSubdivide(pool_2, saved_ecx, frame, node_2, eax, next_index_2);
		eax = MEM32(node_2 + 0x18u);
		local->at_0 = (float)x87_round(stack_1FFFF0 + FLOAT_AT(sphere_2));
		edx = SpatialNodeSubdivide(pool_2, saved_ecx, frame, node_2, eax, next_index_2);
	}
	g_esp = g_esp + 0x10u;
	return edx;
}

typedef volatile struct
{
	uint32_t at_0;
} vcQuadtreeCreate_Locals;

/* Makes a quadtree of the given levels over a square (three words of its centre and one of its size),
   with room for the given number of entries. */
void vcQuadtreeCreate(uint32_t ecx, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t *p_quadtree, uint32_t *p_edx)
{
	vcQuadtreeCreate_Locals *local = NULL;
	uint32_t edx = *p_edx;
	uint32_t eax = 0, ecx_2 = 0, edi = 0, edx_2 = 0, esi = 0, frame = 0;
	uint32_t saved_arg2 = 0, saved_arg1 = 0, saved_arg0 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (vcQuadtreeCreate_Locals *)XBOX_PTR(frame);
	saved_arg0 = arg0;
	saved_arg1 = arg1;
	saved_arg2 = arg2;
	local->at_0 = ecx;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CA2Cu, 2, 1u, 0x14u);
	eax = g_eax;
	edi = saved_arg0;
	esi = eax;
	edx_2 = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)shl32(1u, (int)((edi * 2u) & 0x1Fu))) >> 32;
	edx_2 += edx_2 >> 31;
	local->at_0 = edx_2;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013CA56u, 2, edx_2, 0x2Cu);
	eax = g_eax;
	MEM32(esi + 4u) = eax;
	MEM32(esi) = edi;
	local->at_0 = 1u;
	edx_2 = SpatialNodeSubdivide(esi, 0u, saved_arg1, 0u, MEM32(esi + 4u), frame);
	edi = saved_arg2;
	MEM32(esi + 0x10u) = edi;
	g_edx = edx_2;
	x86_call(crt_calloc, 0x0013CA8Au, 2, edi, 0x20u);
	eax = g_eax;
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
	*p_quadtree = eax;
	*p_edx = edx_2;
}

/* Puts an object in a quadtree as a sphere (its centre and radius) and hands back its entry; 0 for a
   radius of a ten-thousandth or less. */
void vcQuadtreeInsert(uint32_t tree, uint32_t centre, uint32_t radius, uint32_t object, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, ecx = 0, edx_2 = 0, ignored = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vector3 = 0;
	uint32_t saved_radius = 0;

	saved_radius = radius;
	if (x87_float(radius) < 0.0001f)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	vector3 = centre;
	vc_quadtree = tree;
	SpatialNodeFindLeafAtPoint(vcQuadtree_nodes(vc_quadtree), vector3, radius, &eax, &ignored);
	ecx = eax;
	if (ecx == 0u)
		ecx = vcQuadtree_nodes(vc_quadtree);
	vc_quadtree_entry = vcQuadtree_free_entries(vc_quadtree);
	if (vc_quadtree_entry == 0u)
		vc_quadtree_entry = 0u;
	else
		vcQuadtree_free_entries(vc_quadtree) = vcQuadtreeEntry_next(vc_quadtree_entry);
	MEM32(vc_quadtree_entry + 0x10u) = object;
	MEMF(vc_quadtree_entry) = Vector3_x(vector3);
	MEMF(vc_quadtree_entry + 4u) = Vector3_y(vector3);
	MEMF(vc_quadtree_entry + 8u) = Vector3_z(vector3);
	MEM32(vc_quadtree_entry + 0xCu) = saved_radius;
	MEM32(vc_quadtree_entry + 0x1Cu) = ecx;
	edx_2 = MEM32(ecx);
	if (edx_2 == 0u)
	{
		MEM32(ecx) = vc_quadtree_entry;
		MEM32(vc_quadtree_entry + 0x14u) = vc_quadtree_entry;
		MEM32(vc_quadtree_entry + 0x18u) = vc_quadtree_entry;
	}
	else
	{
		MEM32(vc_quadtree_entry + 0x18u) = MEM32(edx_2 + 0x18u);
		MEM32(vc_quadtree_entry + 0x14u) = MEM32(ecx);
		MEM32(MEM32(MEM32(ecx) + 0x18u) + 0x14u) = vc_quadtree_entry;
		edx_2 = MEM32(ecx);
		MEM32(edx_2 + 0x18u) = vc_quadtree_entry;
		MEM32(ecx) = vc_quadtree_entry;
	}
	do
	{
		MEM32(ecx + 4u) = MEM32(ecx + 4u) + 1u;
		ecx = MEM32(ecx + 8u);
	} while (ecx != 0u);
	*p_eax = vc_quadtree_entry;
	*p_edx = edx_2;
}

/* Moves a quadtree's entry to a new sphere. */
void vcQuadtreeMove(uint32_t tree, uint32_t entry, uint32_t centre, uint32_t radius, uint32_t *p_eax, uint32_t *p_edx)
{
	bool L_13CC2C = false;
	uint32_t eax = 0, ecx = 0, frame = 0, free_entries = 0, next = 0, node = 0, node_2 = 0, radius_2 = 0, radius_3 = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vc_quadtree_entry_2 = 0, vc_quadtree_node = 0, vc_quadtree_node_2 = 0, vc_quadtree_node_3 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t saved_tree = 0;
	double f1 = 0, radius_4 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	saved_tree = tree;
	vc_quadtree_entry = entry;
	vector3 = centre;
	eax = frame;
	f1 = x87_round((double)Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_y(vector3));
	t1 = x87_round((double)Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_z(vector3));
	MEMF(eax) = (float)x87_round((double)Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_x(vector3));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vc_quadtree_node_3 = frame;
	vc_quadtree_node = vc_quadtree_node_3;
	ecx = frame;
	vc_quadtree_entry_2 = entry;
	L_13CC2C = !((float)x87_round(x87_round(FLOAT_AT(vc_quadtree_node + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(vc_quadtree_node + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(vc_quadtree_node) * FLOAT_AT(ecx)))) <= 0.0001f);
	if (!L_13CC2C)
	{
		radius_4 = (double)vcQuadtreeEntry_radius(vc_quadtree_entry_2);
		t2 = x87_float(radius);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(radius_4, t2, 0u);
		L_13CC2C = radius_4 != t2;
	}
	if (L_13CC2C)
	{
		vector3_2 = centre;
		Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_x(vector3_2);
		radius_3 = radius;
		radius_2 = radius_3;
		Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_y(vector3_2);
		vc_quadtree_node_3 = Vector3_z_BITS(vector3_2);
		node_2 = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		Vector3_z_BITS(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = vc_quadtree_node_3;
		vcQuadtreeEntry_radius_BITS(vc_quadtree_entry_2) = radius_3;
		SpatialNodeFindLeafAtPoint(node_2, vector3_2, radius_2, &eax, &vc_quadtree_node_3);
		node = eax;
		eax = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		if (node == eax)
		{
			g_esp = g_esp + 0xCu;
			*p_eax = eax;
			*p_edx = vc_quadtree_node_3;
			return;
		}
		vc_quadtree = saved_tree;
		if (node == 0u)
		{
			vc_quadtree_node_3 = vcQuadtree_nodes(vc_quadtree);
			SpatialNodeFindLeafAtPoint(vc_quadtree_node_3, vector3_2, radius_2, &eax, &vc_quadtree_node_3);
			node = eax;
			if (node == 0u)
				node = vcQuadtree_nodes(vc_quadtree);
		}
		vc_quadtree_node_2 = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		if (vc_quadtree_node_2 != 0u)
		{
			do
			{
				vcQuadtreeNode_entry_count(vc_quadtree_node_2)--;
				vc_quadtree_node_2 = vcQuadtreeNode_parent(vc_quadtree_node_2);
			} while (vc_quadtree_node_2 != 0u);
		}
		next = vcQuadtreeEntry_next(vc_quadtree_entry_2);
		if (next != vc_quadtree_entry_2)
		{
			vcQuadtreeEntry_previous(next) = vcQuadtreeEntry_previous(vc_quadtree_entry_2);
			vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vc_quadtree_entry_2)) = next;
			vc_quadtree_node_3 = vcQuadtreeEntry_node(vc_quadtree_entry_2);
			if (vcQuadtreeNode_first_entry(vc_quadtree_node_3) == vc_quadtree_entry_2)
				vcQuadtreeNode_first_entry(vc_quadtree_node_3) = next;
		}
		else
			vcQuadtreeNode_first_entry(vcQuadtreeEntry_node(vc_quadtree_entry_2)) = 0u;
		if (x87_float(radius) < 0.0001f)
		{
			free_entries = vcQuadtree_free_entries(vc_quadtree);
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = free_entries;
			vcQuadtree_free_entries(vc_quadtree) = vc_quadtree_entry_2;
			g_esp = g_esp + 0xCu;
			*p_eax = free_entries;
			*p_edx = vc_quadtree_node_3;
			return;
		}
		Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_x(vector3_2);
		Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_y(vector3_2);
		Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_z(vector3_2);
		vcQuadtreeEntry_radius_BITS(vc_quadtree_entry_2) = radius;
		vcQuadtreeEntry_node(vc_quadtree_entry_2) = node;
		vc_quadtree_node_3 = MEM32(node);
		eax = node;
		if (vc_quadtree_node_3 == 0u)
		{
			MEM32(node) = vc_quadtree_entry_2;
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = vc_quadtree_entry_2;
			vcQuadtreeEntry_previous(vc_quadtree_entry_2) = vc_quadtree_entry_2;
		}
		else
		{
			vcQuadtreeEntry_previous(vc_quadtree_entry_2) = MEM32(vc_quadtree_node_3 + 0x18u);
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = MEM32(node);
			MEM32(MEM32(MEM32(node) + 0x18u) + 0x14u) = vc_quadtree_entry_2;
			vc_quadtree_node_3 = MEM32(node);
			MEM32(vc_quadtree_node_3 + 0x18u) = vc_quadtree_entry_2;
			MEM32(node) = vc_quadtree_entry_2;
		}
		do
		{
			MEM32(eax + 4u) = MEM32(eax + 4u) + 1u;
			eax = MEM32(eax + 8u);
		} while (eax != 0u);
	}
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_edx = vc_quadtree_node_3;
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
