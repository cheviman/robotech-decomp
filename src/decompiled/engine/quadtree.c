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
uint32_t vcQuadtreeDestroy(uint32_t eax, uint32_t tree)
{
	uint32_t vc_quadtree = 0, vc_quadtree_entry = 0;

	vc_quadtree = tree;
	if (vc_quadtree == 0u)
		return eax;
	vc_quadtree_entry = vcQuadtree_free_entries(vc_quadtree);
	if (vc_quadtree_entry != 0u)
	{
		do
		{
			vc_quadtree_entry = vcQuadtreeEntry_next(vc_quadtree_entry);
		} while (vc_quadtree_entry != 0u);
	}
	x86_call(crt_free, 0x0013C730u, 1, vcQuadtree_entries(vc_quadtree));
	x86_call(crt_free, 0x0013C739u, 1, vcQuadtree_nodes(vc_quadtree));
	x86_call(crt_free, 0x0013C73Fu, 1, vc_quadtree);
	eax = g_eax;
	return eax;
}

/* Takes an entry out of a quadtree and frees it. */
uint32_t vcQuadtreeRemove(uint32_t eax, uint32_t tree, uint32_t entry)
{
	uint32_t next = 0, node = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vc_quadtree_node = 0;

	vc_quadtree_entry = entry;
	if (vc_quadtree_entry == 0u)
		return eax;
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
	if (next == vc_quadtree_entry)
	{
		vcQuadtreeNode_first_entry(vcQuadtreeEntry_node(vc_quadtree_entry)) = 0u;
		vc_quadtree = tree;
		vcQuadtreeEntry_next(vc_quadtree_entry) = vcQuadtree_free_entries(vc_quadtree);
		vcQuadtree_free_entries(vc_quadtree) = vc_quadtree_entry;
		return vc_quadtree;
	}
	vcQuadtreeEntry_previous(next) = vcQuadtreeEntry_previous(vc_quadtree_entry);
	vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vc_quadtree_entry)) = next;
	node = vcQuadtreeEntry_node(vc_quadtree_entry);
	if (vcQuadtreeNode_first_entry(node) == vc_quadtree_entry)
		vcQuadtreeNode_first_entry(node) = next;
	eax = tree;
	vcQuadtreeEntry_next(vc_quadtree_entry) = vcQuadtree_free_entries(eax);
	vcQuadtree_free_entries(eax) = vc_quadtree_entry;
	return eax;
}

/* Recursively descends the spatial node tree, returning the first leaf whose sphere (center at +0x1C,
   radius at +0x28) contains arg1 with margin arg2, or 0. */
uint32_t SpatialNodeFindLeafAtPoint(uint32_t node, uint32_t point, uint32_t margin)
{
	uint32_t delta = 0, delta_2 = 0, eax = 0, frame = 0, margin_2 = 0, node_centre = 0, vc_quadtree_node = 0, vc_quadtree_node_2 = 0, vector3 = 0, vector3_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	if (x87_float(margin) < 0.0001f)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	vc_quadtree_node = node;
	node_centre = vc_quadtree_node + 0x1Cu;
	vector3 = point;
	eax = frame;
	f1 = x87_round((double)Vector3_y(node_centre) - (double)Vector3_y(vector3));
	t1 = x87_round((double)Vector3_z(node_centre) - (double)Vector3_z(vector3));
	MEMF(eax) = (float)x87_round((double)Vector3_x(node_centre) - (double)Vector3_x(vector3));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	delta = frame;
	delta_2 = frame;
	stack = (float)x87_round(x87_round((double)Vector3_z(delta) * (double)Vector3_z(delta_2)) + x87_round(x87_round((double)Vector3_y(delta) * (double)Vector3_y(delta_2)) + x87_round((double)Vector3_x(delta) * (double)Vector3_x(delta_2))));
	f0 = x87_round((double)vcQuadtreeNode_radius(vc_quadtree_node) - x87_float(margin));
	if (f0 < 0.0f || stack > x87_round(f0 * f0))
	{
		vc_quadtree_node_2 = 0u;
		g_esp = g_esp + 0xCu;
		return vc_quadtree_node_2;
	}
	eax = vcQuadtreeNode_children(vc_quadtree_node)[0];
	if (eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_quadtree_node;
	}
	margin_2 = margin;
	vector3_2 = point;
	vc_quadtree_node_2 = SpatialNodeFindLeafAtPoint(eax, vector3_2, margin_2);
	if (vc_quadtree_node_2 != 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_quadtree_node_2;
	}
	vc_quadtree_node_2 = SpatialNodeFindLeafAtPoint(vcQuadtreeNode_children(vc_quadtree_node)[1], vector3_2, margin_2);
	if (vc_quadtree_node_2 != 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_quadtree_node_2;
	}
	vc_quadtree_node_2 = SpatialNodeFindLeafAtPoint(vcQuadtreeNode_children(vc_quadtree_node)[2], vector3_2, margin_2);
	if (vc_quadtree_node_2 != 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_quadtree_node_2;
	}
	vc_quadtree_node_2 = SpatialNodeFindLeafAtPoint(vcQuadtreeNode_children(vc_quadtree_node)[3], vector3_2, margin_2);
	if (vc_quadtree_node_2 != 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_quadtree_node_2;
	}
	g_esp = g_esp + 0xCu;
	return vc_quadtree_node;
}

typedef volatile struct
{
	float sphere_centre[3];
	float sphere_radius;
} SpatialNodeSubdivide_Locals;

/* Copies the center and radius from ebx_2 into edi_2, allocates four child nodes from the pool at ebp_2,
   and recurses until the depth counter reaches the pool limit. */
void SpatialNodeSubdivide(uint32_t pool, uint32_t depth, uint32_t sphere, uint32_t parent, uint32_t node, uint32_t next_index)
{
	SpatialNodeSubdivide_Locals *local = NULL;
	uint32_t child_index = 0, child_level = 0, child_node = 0, frame = 0, next_index_2 = 0, sphere_2 = 0, vc_quadtree = 0, vc_quadtree_node = 0;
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
	if ((int32_t)child_level < (int32_t)(vcQuadtree_levels(vc_quadtree) - 1u))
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
		SpatialNodeSubdivide(vc_quadtree, child_level_2, frame, vc_quadtree_node, child_node, next_index_2);
	}
	g_esp = g_esp + 0x10u;
}

typedef volatile struct
{
	uint32_t next_index;
} vcQuadtreeCreate_Locals;

/* Makes a quadtree of the given levels over a square (three words of its centre and one of its size),
   with room for the given number of entries. */
uint32_t vcQuadtreeCreate(uint32_t unused_word, uint32_t levels, uint32_t sphere, uint32_t entry_count)
{
	vcQuadtreeCreate_Locals *local = NULL;
	uint32_t entries_end = 0, entries_left = 0, entry_total = 0, frame = 0, level_count = 0, link_ptr = 0, new_entries = 0, new_nodes = 0, new_quadtree = 0, node_count = 0, quadtree_record = 0;
	uint32_t entry_count_2 = 0, sphere_3 = 0, levels_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (vcQuadtreeCreate_Locals *)XBOX_PTR(frame);
	levels_2 = levels;
	sphere_3 = sphere;
	entry_count_2 = entry_count;
	local->next_index = unused_word;
	x86_call(crt_calloc, 0x0013CA2Cu, 2, 1u, 0x14u);
	new_quadtree = g_eax;
	level_count = levels_2;
	quadtree_record = new_quadtree;
	node_count = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)shl32(1u, (int)((level_count * 2u) & 0x1Fu))) >> 32;
	node_count += node_count >> 31;
	local->next_index = node_count;
	x86_call(crt_calloc, 0x0013CA56u, 2, node_count, 0x2Cu);
	new_nodes = g_eax;
	vcQuadtree_nodes(quadtree_record) = new_nodes;
	vcQuadtree_levels(quadtree_record) = level_count;
	local->next_index = 1u;
	SpatialNodeSubdivide(quadtree_record, 0u, sphere_3, 0u, vcQuadtree_nodes(quadtree_record), frame);
	entry_total = entry_count_2;
	vcQuadtree_entry_count(quadtree_record) = entry_total;
	x86_call(crt_calloc, 0x0013CA8Au, 2, entry_total, 0x20u);
	new_entries = g_eax;
	entries_left = entry_total - 1u;
	vcQuadtree_entries(quadtree_record) = new_entries;
	vcQuadtree_free_entries(quadtree_record) = new_entries;
	vcQuadtreeEntry_next(new_entries) = new_entries + 0x20u;
	vcQuadtreeEntry_previous(new_entries) = 0u;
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
	entries_end = (entry_total << 5) + new_entries;
	MEM32(entries_end - 8u) = ((entry_total - 2u) << 5) + new_entries;
	MEM32(entries_end - 0xCu) = 0u;
	g_esp = g_esp + 4u;
	return quadtree_record;
}

/* Puts an object in a quadtree as a sphere (its centre and radius) and hands back its entry; 0 for a
   radius of a ten-thousandth or less. */
uint32_t vcQuadtreeInsert(uint32_t tree, uint32_t centre, uint32_t radius, uint32_t object)
{
	uint32_t first_entry = 0, leaf = 0, node = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vector3 = 0;
	uint32_t radius_2 = 0;

	radius_2 = radius;
	if (x87_float(radius) < 0.0001f)
		return 0u;
	vector3 = centre;
	vc_quadtree = tree;
	leaf = SpatialNodeFindLeafAtPoint(vcQuadtree_nodes(vc_quadtree), vector3, radius);
	node = leaf;
	if (node == 0u)
		node = vcQuadtree_nodes(vc_quadtree);
	vc_quadtree_entry = vcQuadtree_free_entries(vc_quadtree);
	if (vc_quadtree_entry == 0u)
		vc_quadtree_entry = 0u;
	else
		vcQuadtree_free_entries(vc_quadtree) = vcQuadtreeEntry_next(vc_quadtree_entry);
	vcQuadtreeEntry_object(vc_quadtree_entry) = object;
	Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) = Vector3_x(vector3);
	Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) = Vector3_y(vector3);
	Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) = Vector3_z(vector3);
	vcQuadtreeEntry_radius_BITS(vc_quadtree_entry) = radius_2;
	vcQuadtreeEntry_node(vc_quadtree_entry) = node;
	first_entry = vcQuadtreeNode_first_entry(node);
	if (first_entry == 0u)
	{
		vcQuadtreeNode_first_entry(node) = vc_quadtree_entry;
		vcQuadtreeEntry_next(vc_quadtree_entry) = vc_quadtree_entry;
		vcQuadtreeEntry_previous(vc_quadtree_entry) = vc_quadtree_entry;
	}
	else
	{
		vcQuadtreeEntry_previous(vc_quadtree_entry) = vcQuadtreeEntry_previous(first_entry);
		vcQuadtreeEntry_next(vc_quadtree_entry) = vcQuadtreeNode_first_entry(node);
		vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vcQuadtreeNode_first_entry(node))) = vc_quadtree_entry;
		vcQuadtreeEntry_previous(vcQuadtreeNode_first_entry(node)) = vc_quadtree_entry;
		vcQuadtreeNode_first_entry(node) = vc_quadtree_entry;
	}
	do
	{
		vcQuadtreeNode_entry_count(node)++;
		node = vcQuadtreeNode_parent(node);
	} while (node != 0u);
	return vc_quadtree_entry;
}

typedef volatile struct
{
	float delta[3];
} vcQuadtreeMove_Locals;

/* Moves a quadtree's entry to a new sphere. */
uint32_t vcQuadtreeMove(uint32_t tree, uint32_t entry, uint32_t centre, uint32_t radius)
{
	vcQuadtreeMove_Locals *local = NULL;
	bool L_13CC2C = false;
	uint32_t delta = 0, delta_2 = 0, ebx = 0, entry_node = 0, first_entry = 0, frame = 0, free_entries = 0, leaf = 0, next = 0, node = 0, node_2 = 0, radius_2 = 0, radius_3 = 0, vc_quadtree = 0, vc_quadtree_entry = 0, vc_quadtree_entry_2 = 0, vc_quadtree_node = 0, vc_quadtree_node_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t tree_2 = 0;
	double radius_4 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (vcQuadtreeMove_Locals *)XBOX_PTR(frame);
	tree_2 = tree;
	vc_quadtree_entry = entry;
	vector3 = centre;
	delta_2 = frame;
	y = x87_round((double)Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_y(vector3));
	t1 = x87_round((double)Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_z(vector3));
	Vector3_x(delta_2) = (float)x87_round((double)Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry)) - (double)Vector3_x(vector3));
	Vector3_y(delta_2) = (float)y;
	Vector3_z(delta_2) = (float)t1;
	ebx = frame;
	delta = frame;
	vc_quadtree_entry_2 = entry;
	L_13CC2C = !((float)x87_round(x87_round((double)local->delta[2] * (double)Vector3_z(delta)) + x87_round(x87_round((double)local->delta[1] * (double)Vector3_y(delta)) + x87_round((double)local->delta[0] * (double)Vector3_x(delta)))) <= 0.0001f);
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
		node = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_z(vector3_2);
		vcQuadtreeEntry_radius_BITS(vc_quadtree_entry_2) = radius_3;
		leaf = SpatialNodeFindLeafAtPoint(node, vector3_2, radius_2);
		vc_quadtree_node = leaf;
		entry_node = vcQuadtreeEntry_node(vc_quadtree_entry_2);
		if (vc_quadtree_node == entry_node)
		{
			g_esp = g_esp + 0xCu;
			return entry_node;
		}
		vc_quadtree = tree_2;
		if (vc_quadtree_node == 0u)
		{
			leaf = SpatialNodeFindLeafAtPoint(vcQuadtree_nodes(vc_quadtree), vector3_2, radius_2);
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
			node_2 = vcQuadtreeEntry_node(vc_quadtree_entry_2);
			if (vcQuadtreeNode_first_entry(node_2) == vc_quadtree_entry_2)
				vcQuadtreeNode_first_entry(node_2) = next;
		}
		else
			vcQuadtreeNode_first_entry(vcQuadtreeEntry_node(vc_quadtree_entry_2)) = 0u;
		if (x87_float(radius) < 0.0001f)
		{
			free_entries = vcQuadtree_free_entries(vc_quadtree);
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = free_entries;
			vcQuadtree_free_entries(vc_quadtree) = vc_quadtree_entry_2;
			g_esp = g_esp + 0xCu;
			return free_entries;
		}
		Vector3_x(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_x(vector3_2);
		Vector3_y(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_y(vector3_2);
		Vector3_z(vcQuadtreeEntry_centre_VA(vc_quadtree_entry_2)) = Vector3_z(vector3_2);
		vcQuadtreeEntry_radius_BITS(vc_quadtree_entry_2) = radius;
		vcQuadtreeEntry_node(vc_quadtree_entry_2) = vc_quadtree_node;
		first_entry = vcQuadtreeNode_first_entry(vc_quadtree_node);
		entry_node = vc_quadtree_node;
		if (first_entry == 0u)
		{
			vcQuadtreeNode_first_entry(vc_quadtree_node) = vc_quadtree_entry_2;
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = vc_quadtree_entry_2;
			vcQuadtreeEntry_previous(vc_quadtree_entry_2) = vc_quadtree_entry_2;
		}
		else
		{
			vcQuadtreeEntry_previous(vc_quadtree_entry_2) = vcQuadtreeEntry_previous(first_entry);
			vcQuadtreeEntry_next(vc_quadtree_entry_2) = vcQuadtreeNode_first_entry(vc_quadtree_node);
			vcQuadtreeEntry_next(vcQuadtreeEntry_previous(vcQuadtreeNode_first_entry(vc_quadtree_node))) = vc_quadtree_entry_2;
			vcQuadtreeEntry_previous(vcQuadtreeNode_first_entry(vc_quadtree_node)) = vc_quadtree_entry_2;
			vcQuadtreeNode_first_entry(vc_quadtree_node) = vc_quadtree_entry_2;
		}
		do
		{
			vcQuadtreeNode_entry_count(entry_node)++;
			entry_node = vcQuadtreeNode_parent(entry_node);
		} while (entry_node != 0u);
	}
	g_esp = g_esp + 0xCu;
	return entry_node;
}

void vcQuadtreeDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcQuadtreeDestroy(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcQuadtreeRemove_entry(void)
{
	g_eax = vcQuadtreeRemove(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SpatialNodeFindLeafAtPoint_entry(void)
{
	g_eax = SpatialNodeFindLeafAtPoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SpatialNodeSubdivide_entry(void)
{
	SpatialNodeSubdivide(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void vcQuadtreeCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcQuadtreeCreate(g_ecx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcQuadtreeInsert_entry(void)
{
	g_eax = vcQuadtreeInsert(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void vcQuadtreeMove_entry(void)
{
	g_eax = vcQuadtreeMove(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}
