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

typedef volatile struct
{
	float delta[3];
} SpatialNodeFindLeafAtPoint_Locals;

/* Recursively descends the spatial node tree, returning the first leaf whose sphere (center at +0x1C,
   radius at +0x28) contains arg1 with margin arg2, or 0. */
void SpatialNodeFindLeafAtPoint(uint32_t node, uint32_t point, uint32_t margin, uint32_t *p_leaf, uint32_t *p_edx)
{
	SpatialNodeFindLeafAtPoint_Locals *local = NULL;
	uint32_t delta = 0, delta_2 = 0, frame = 0, margin_2 = 0, node_centre = 0, vc_quadtree_node = 0, vector3 = 0, vector3_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (SpatialNodeFindLeafAtPoint_Locals *)XBOX_PTR(frame);
	if (x87_float(margin) < 0.0001f)
	{
		*p_leaf = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	vc_quadtree_node = node;
	node_centre = vc_quadtree_node + 0x1Cu;
	vector3 = point;
	*p_leaf = frame;
	f1 = x87_round(FLOAT_AT(node_centre + 4u) - (double)Vector3_y(vector3));
	t1 = x87_round(FLOAT_AT(node_centre + 8u) - (double)Vector3_z(vector3));
	MEMF(*p_leaf) = (float)x87_round(FLOAT_AT(node_centre) - (double)Vector3_x(vector3));
	MEMF(*p_leaf + 4u) = (float)f1;
	MEMF(*p_leaf + 8u) = (float)t1;
	*p_edx = frame;
	delta = frame;
	delta_2 = *p_edx;
	stack = (float)x87_round(x87_round((double)local->delta[2] * FLOAT_AT(delta_2 + 8u)) + x87_round(x87_round((double)local->delta[1] * FLOAT_AT(delta_2 + 4u)) + x87_round((double)local->delta[0] * FLOAT_AT(delta_2))));
	f0 = x87_round((double)vcQuadtreeNode_radius(vc_quadtree_node) - x87_float(margin));
	if (f0 < 0.0f || stack > x87_round(f0 * f0))
	{
		*p_leaf = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_leaf = vcQuadtreeNode_children(vc_quadtree_node)[0];
	if (*p_leaf == 0u)
	{
		*p_leaf = vc_quadtree_node;
		g_esp = g_esp + 0xCu;
		return;
	}
	margin_2 = margin;
	vector3_2 = point;
	SpatialNodeFindLeafAtPoint(*p_leaf, vector3_2, margin_2, p_leaf, p_edx);
	if (*p_leaf != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	SpatialNodeFindLeafAtPoint(vcQuadtreeNode_children(vc_quadtree_node)[1], vector3_2, margin_2, p_leaf, p_edx);
	if (*p_leaf != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_edx = vcQuadtreeNode_children(vc_quadtree_node)[2];
	SpatialNodeFindLeafAtPoint(*p_edx, vector3_2, margin_2, p_leaf, p_edx);
	if (*p_leaf != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	SpatialNodeFindLeafAtPoint(vcQuadtreeNode_children(vc_quadtree_node)[3], vector3_2, margin_2, p_leaf, p_edx);
	if (*p_leaf != 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	*p_leaf = vc_quadtree_node;
	g_esp = g_esp + 0xCu;
}

typedef volatile struct
{
	float sphere_centre[3];
	float sphere_radius;
} SpatialNodeSubdivide_Locals;

/* Copies the center and radius from ebx_2 into edi_2, allocates four child nodes from the pool at ebp_2,
   and recurses until the depth counter reaches the pool limit. */
uint32_t SpatialNodeSubdivide(uint32_t pool, uint32_t depth, uint32_t sphere, uint32_t parent, uint32_t node, uint32_t next_index)
{
	SpatialNodeSubdivide_Locals *local = NULL;
	uint32_t child_index = 0, child_level = 0, child_node = 0, frame = 0, last_level = 0, next_index_2 = 0, sphere_2 = 0, vc_quadtree = 0, vc_quadtree_node = 0;
	uint32_t child_level_2 = 0;
	float stack_1FFFF0 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (SpatialNodeSubdivide_Locals *)XBOX_PTR(frame);
	sphere_2 = sphere;
	vc_quadtree = pool;
	vc_quadtree_node = node;
	vcQuadtreeNode_parent(vc_quadtree_node) = parent;
	Vector3_x(vcQuadtreeNode_centre_VA(vc_quadtree_node)) = Sphere_centre(sphere_2)[0];
	Vector3_y(vcQuadtreeNode_centre_VA(vc_quadtree_node)) = Sphere_centre(sphere_2)[1];
	Vector3_z(vcQuadtreeNode_centre_VA(vc_quadtree_node)) = Sphere_centre(sphere_2)[2];
	vcQuadtreeNode_radius(vc_quadtree_node) = Sphere_radius(sphere_2);
	child_level = depth;
	last_level = vcQuadtree_levels(vc_quadtree) - 1u;
	if ((int32_t)child_level < (int32_t)last_level)
	{
		next_index_2 = next_index;
		vcQuadtreeNode_children(vc_quadtree_node)[0] = MEM32(next_index_2) * 0x2Cu + vcQuadtree_nodes(vc_quadtree);
		child_index = MEM32(next_index_2) + 1u;
		MEM32(next_index_2) = child_index;
		vcQuadtreeNode_children(vc_quadtree_node)[1] = child_index * 0x2Cu + vcQuadtree_nodes(vc_quadtree);
		child_index = MEM32(next_index_2) + 1u;
		MEM32(next_index_2) = child_index;
		vcQuadtreeNode_children(vc_quadtree_node)[2] = child_index * 0x2Cu + vcQuadtree_nodes(vc_quadtree);
		child_index = MEM32(next_index_2) + 1u;
		MEM32(next_index_2) = child_index;
		vcQuadtreeNode_children(vc_quadtree_node)[3] = child_index * 0x2Cu + vcQuadtree_nodes(vc_quadtree);
		MEM32(next_index_2) = MEM32(next_index_2) + 1u;
		f0 = x87_round((double)Sphere_radius(sphere_2) * 0.5);
		node = vcQuadtreeNode_children(vc_quadtree_node)[0];
		local->sphere_centre[1] = Sphere_centre(sphere_2)[1];
		local->sphere_radius = (float)f0;
		child_level++;
		stack_1FFFF0 = (float)x87_round(f0 * 0.70710677f);
		child_level_2 = child_level;
		local->sphere_centre[2] = (float)x87_round(stack_1FFFF0 + (double)Sphere_centre(sphere_2)[2]);
		local->sphere_centre[0] = (float)x87_round((double)Sphere_centre(sphere_2)[0] - stack_1FFFF0);
		SpatialNodeSubdivide(vc_quadtree, child_level, frame, vc_quadtree_node, node, next_index_2);
		node = vcQuadtreeNode_children(vc_quadtree_node)[1];
		local->sphere_centre[0] = (float)x87_round(stack_1FFFF0 + (double)Sphere_centre(sphere_2)[0]);
		SpatialNodeSubdivide(vc_quadtree, child_level_2, frame, vc_quadtree_node, node, next_index_2);
		child_node = vcQuadtreeNode_children(vc_quadtree_node)[2];
		local->sphere_centre[2] = (float)x87_round((double)Sphere_centre(sphere_2)[2] - stack_1FFFF0);
		local->sphere_centre[0] = (float)x87_round((double)Sphere_centre(sphere_2)[0] - stack_1FFFF0);
		SpatialNodeSubdivide(vc_quadtree, child_level_2, frame, vc_quadtree_node, child_node, next_index_2);
		child_node = vcQuadtreeNode_children(vc_quadtree_node)[3];
		local->sphere_centre[0] = (float)x87_round(stack_1FFFF0 + (double)Sphere_centre(sphere_2)[0]);
		last_level = SpatialNodeSubdivide(vc_quadtree, child_level_2, frame, vc_quadtree_node, child_node, next_index_2);
	}
	g_esp = g_esp + 0x10u;
	return last_level;
}

typedef volatile struct
{
	uint32_t next_index;
} vcQuadtreeCreate_Locals;

/* Makes a quadtree of the given levels over a square (three words of its centre and one of its size),
   with room for the given number of entries. */
void vcQuadtreeCreate(uint32_t unused_word, uint32_t levels, uint32_t sphere, uint32_t entry_count, uint32_t *p_quadtree, uint32_t *p_edx)
{
	vcQuadtreeCreate_Locals *local = NULL;
	uint32_t edx = *p_edx;
	uint32_t entries_end = 0, entries_left = 0, entries_size = 0, entry_total = 0, frame = 0, last_level = 0, level_count = 0, link_ptr = 0, new_entries = 0, new_nodes = 0, new_quadtree = 0, node_count = 0, quadtree_record = 0;
	uint32_t entry_count_2 = 0, sphere_3 = 0, levels_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (vcQuadtreeCreate_Locals *)XBOX_PTR(frame);
	levels_2 = levels;
	sphere_3 = sphere;
	entry_count_2 = entry_count;
	local->next_index = unused_word;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013CA2Cu, 2, 1u, 0x14u);
	new_quadtree = g_eax;
	level_count = levels_2;
	quadtree_record = new_quadtree;
	node_count = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)shl32(1u, (int)((level_count * 2u) & 0x1Fu))) >> 32;
	node_count += node_count >> 31;
	local->next_index = node_count;
	g_edx = node_count;
	x86_call(crt_calloc, 0x0013CA56u, 2, node_count, 0x2Cu);
	new_nodes = g_eax;
	MEM32(quadtree_record + 4u) = new_nodes;
	MEM32(quadtree_record) = level_count;
	local->next_index = 1u;
	last_level = SpatialNodeSubdivide(quadtree_record, 0u, sphere_3, 0u, MEM32(quadtree_record + 4u), frame);
	entry_total = entry_count_2;
	MEM32(quadtree_record + 0x10u) = entry_total;
	g_edx = last_level;
	x86_call(crt_calloc, 0x0013CA8Au, 2, entry_total, 0x20u);
	new_entries = g_eax;
	entries_left = entry_total - 1u;
	MEM32(quadtree_record + 0xCu) = new_entries;
	MEM32(quadtree_record + 8u) = new_entries;
	MEM32(new_entries + 0x14u) = new_entries + 0x20u;
	MEM32(new_entries + 0x18u) = 0u;
	if ((int32_t)entries_left > 1)
	{
		link_ptr = new_entries + 0x34u;
		entries_left--;
		do
		{
			MEM32(link_ptr) = link_ptr + 0xCu;
			MEM32(link_ptr + 4u) = link_ptr - 0x34u;
			t1 = entries_left;
			entries_left = t1 - 1u;
			link_ptr += 0x20u;
		} while (t1 != 1u);
	}
	entries_size = entry_total << 5;
	entries_end = entries_size + new_entries;
	MEM32(entries_end - 8u) = ((entry_total - 2u) << 5) + new_entries;
	*p_quadtree = quadtree_record;
	MEM32(entries_end - 0xCu) = 0u;
	g_esp = g_esp + 4u;
	*p_edx = entries_size;
}

/* Puts an object in a quadtree as a sphere (its centre and radius) and hands back its entry; 0 for a
   radius of a ten-thousandth or less. */
void vcQuadtreeInsert(uint32_t tree, uint32_t centre, uint32_t radius, uint32_t object, uint32_t *p_new_entry, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, first_entry = 0, ignored = 0, leaf = 0, node = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vector3 = 0;
	uint32_t radius_2 = 0;

	radius_2 = radius;
	if (x87_float(radius) < 0.0001f)
	{
		eax = 0u;
		*p_new_entry = eax;
		return;
	}
	vector3 = centre;
	vc_quadtree = tree;
	SpatialNodeFindLeafAtPoint(vcQuadtree_nodes(vc_quadtree), vector3, radius, &leaf, &ignored);
	node = leaf;
	if (node == 0u)
		node = vcQuadtree_nodes(vc_quadtree);
	vc_quadtree_entry = vcQuadtree_free_entries(vc_quadtree);
	if (vc_quadtree_entry == 0u)
		vc_quadtree_entry = 0u;
	else
		vcQuadtree_free_entries(vc_quadtree) = vcQuadtreeEntry_next(vc_quadtree_entry);
	MEM32(vc_quadtree_entry + 0x10u) = object;
	MEMF(vc_quadtree_entry) = Vector3_x(vector3);
	MEMF(vc_quadtree_entry + 4u) = Vector3_y(vector3);
	MEMF(vc_quadtree_entry + 8u) = Vector3_z(vector3);
	MEM32(vc_quadtree_entry + 0xCu) = radius_2;
	MEM32(vc_quadtree_entry + 0x1Cu) = node;
	first_entry = vcQuadtreeNode_first_entry(node);
	if (first_entry == 0u)
	{
		vcQuadtreeNode_first_entry(node) = vc_quadtree_entry;
		MEM32(vc_quadtree_entry + 0x14u) = vc_quadtree_entry;
		MEM32(vc_quadtree_entry + 0x18u) = vc_quadtree_entry;
	}
	else
	{
		MEM32(vc_quadtree_entry + 0x18u) = vcQuadtreeEntry_previous(first_entry);
		MEM32(vc_quadtree_entry + 0x14u) = vcQuadtreeNode_first_entry(node);
		vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vcQuadtreeNode_first_entry(node))) = vc_quadtree_entry;
		first_entry = vcQuadtreeNode_first_entry(node);
		vcQuadtreeEntry_previous(first_entry) = vc_quadtree_entry;
		vcQuadtreeNode_first_entry(node) = vc_quadtree_entry;
	}
	do
	{
		vcQuadtreeNode_entry_count(node)++;
		node = vcQuadtreeNode_parent(node);
	} while (node != 0u);
	*p_new_entry = vc_quadtree_entry;
	*p_edx = first_entry;
}

typedef volatile struct
{
	float delta[3];
} vcQuadtreeMove_Locals;

/* Moves a quadtree's entry to a new sphere. */
void vcQuadtreeMove(uint32_t tree, uint32_t entry, uint32_t centre, uint32_t radius, uint32_t *p_eax, uint32_t *p_edx)
{
	vcQuadtreeMove_Locals *local = NULL;
	bool L_13CC2C = false;
	uint32_t delta = 0, delta_2 = 0, ebx = 0, edx = 0, entry_node = 0, frame = 0, free_entries = 0, leaf = 0, next = 0, node = 0, radius_2 = 0, radius_3 = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vc_quadtree_entry_2 = 0, vc_quadtree_node = 0, vc_quadtree_node_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t tree_2 = 0;
	double f1 = 0, radius_4 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (vcQuadtreeMove_Locals *)XBOX_PTR(frame);
	tree_2 = tree;
	vc_quadtree_entry = entry;
	vector3 = centre;
	delta_2 = frame;
	f1 = x87_round((double)Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_y(vector3));
	t1 = x87_round((double)Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_z(vector3));
	local->delta[0] = (float)x87_round((double)Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_x(vector3));
	local->delta[1] = (float)f1;
	local->delta[2] = (float)t1;
	edx = frame;
	ebx = edx;
	delta = frame;
	vc_quadtree_entry_2 = entry;
	L_13CC2C = !((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)local->delta[2]) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)local->delta[1]) + x87_round(FLOAT_AT(ebx) * (double)local->delta[0]))) <= 0.0001f);
	if (!L_13CC2C)
	{
		radius_4 = (double)vcQuadtreeEntry_radius(vc_quadtree_entry_2);
		t2 = x87_float(radius);
		entry_node = (delta_2 & ~0xFFFFu) | (uint16_t)x87_status(radius_4, t2, 0u);
		L_13CC2C = radius_4 != t2;
	}
	if (L_13CC2C)
	{
		vector3_2 = centre;
		Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_x(vector3_2);
		radius_3 = radius;
		radius_2 = radius_3;
		Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_y(vector3_2);
		edx = Vector3_z_BITS(vector3_2);
		node = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		Vector3_z_BITS(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = edx;
		vcQuadtreeEntry_radius_BITS(vc_quadtree_entry_2) = radius_3;
		SpatialNodeFindLeafAtPoint(node, vector3_2, radius_2, &leaf, &edx);
		vc_quadtree_node = leaf;
		entry_node = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		if (vc_quadtree_node == entry_node)
		{
			g_esp = g_esp + 0xCu;
			*p_eax = entry_node;
			*p_edx = edx;
			return;
		}
		vc_quadtree = tree_2;
		if (vc_quadtree_node == 0u)
		{
			edx = vcQuadtree_nodes(vc_quadtree);
			SpatialNodeFindLeafAtPoint(edx, vector3_2, radius_2, &leaf, &edx);
			vc_quadtree_node = leaf;
			if (vc_quadtree_node == 0u)
				vc_quadtree_node = vcQuadtree_nodes(vc_quadtree);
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
			edx = vcQuadtreeEntry_node(vc_quadtree_entry_2);
			if (vcQuadtreeNode_first_entry(edx) == vc_quadtree_entry_2)
				vcQuadtreeNode_first_entry(edx) = next;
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
			*p_edx = edx;
			return;
		}
		Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_x(vector3_2);
		Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_y(vector3_2);
		Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_z(vector3_2);
		vcQuadtreeEntry_radius_BITS(vc_quadtree_entry_2) = radius;
		vcQuadtreeEntry_node(vc_quadtree_entry_2) = vc_quadtree_node;
		edx = vcQuadtreeNode_first_entry(vc_quadtree_node);
		entry_node = vc_quadtree_node;
		if (edx == 0u)
		{
			vcQuadtreeNode_first_entry(vc_quadtree_node) = vc_quadtree_entry_2;
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = vc_quadtree_entry_2;
			vcQuadtreeEntry_previous(vc_quadtree_entry_2) = vc_quadtree_entry_2;
		}
		else
		{
			vcQuadtreeEntry_previous(vc_quadtree_entry_2) = vcQuadtreeEntry_previous(edx);
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = vcQuadtreeNode_first_entry(vc_quadtree_node);
			vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vcQuadtreeNode_first_entry(vc_quadtree_node))) = vc_quadtree_entry_2;
			edx = vcQuadtreeNode_first_entry(vc_quadtree_node);
			vcQuadtreeEntry_previous(edx) = vc_quadtree_entry_2;
			vcQuadtreeNode_first_entry(vc_quadtree_node) = vc_quadtree_entry_2;
		}
		do
		{
			vcQuadtreeNode_entry_count(entry_node)++;
			entry_node = vcQuadtreeNode_parent(entry_node);
		} while (entry_node != 0u);
	}
	g_esp = g_esp + 0xCu;
	*p_eax = entry_node;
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
