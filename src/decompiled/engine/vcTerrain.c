/**
 *    Name:        engine/vcTerrain.c
 *    Description: the engine's vcTerrain class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Counts the cell vertex indices in the terrain cell records (base 0x2A7A8) into the per-index counters
   at 0x2A728, then rebuilds each of the 64 lists at 0x2A628 with crt_calloc, releasing the old ones with
   crt_free. */
uint32_t TerrainBuildIndexLists(uint32_t vc_terrain, uint32_t release_old)
{
	uint32_t cell_ptr = 0, eax = 0, entries_left = 0, entry_ptr = 0, index_list_size_index = 0, index_list_sizes = 0, list_slot = 0, lists_left = 0, size_ptr = 0, tile_ptr = 0, tile_total = 0, tiles_left = 0;
	uint32_t release_old_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	release_old_2 = release_old;
	index_list_sizes = vc_terrain + 0x2A728u;
	x86_rep_stos32(index_list_sizes, 0u, 0x20u);
	tile_total = vcTerrain_tiles_across(vc_terrain);
	tile_total = tile_total * tile_total;
	if ((int32_t)tile_total > 0)
	{
		tile_ptr = vc_terrain + 0x2652Au;
		tiles_left = tile_total;
		do
		{
			entries_left = MEM16(tile_ptr - 2u);
			cell_ptr = ((uint32_t)MEM16(tile_ptr) << 4) + vcTerrain_cells(vc_terrain);
			if (entries_left != 0u)
			{
				entry_ptr = cell_ptr + 0xCu;
				do
				{
					index_list_size_index = MEM32(entry_ptr);
					vcTerrain_index_list_sizes(vc_terrain)[(int32_t)index_list_size_index]++;
					t1 = entries_left;
					entries_left = t1 - 1u;
					entry_ptr += 0x10u;
				} while (t1 != 1u);
			}
			t2 = tiles_left;
			tiles_left = t2 - 1u;
			tile_ptr += 4u;
		} while (t2 != 1u);
	}
	size_ptr = index_list_sizes;
	list_slot = vc_terrain + 0x2A628u;
	lists_left = 0x40u;
	do
	{
		eax = release_old_2;
		if (eax != 0u)
		{
			eax = MEM32(list_slot);
			if (eax != 0u)
			{
				g_edx = vc_terrain;
				x86_call(crt_free, 0x00122D04u, 1, eax);
				eax = g_eax;
				vc_terrain = g_edx;
			}
		}
		eax = (eax & ~0xFFFFu) | MEM16(size_ptr);
		if ((uint16_t)eax == 0u)
			MEM32(list_slot) = 0u;
		else
		{
			g_edx = vc_terrain;
			x86_call(crt_calloc, 0x00122D1Au, 2, (uint16_t)eax, 2u);
			eax = g_eax;
			vc_terrain = g_edx;
			MEM32(list_slot) = eax;
		}
		list_slot += 4u;
		t3 = lists_left;
		lists_left = t3 - 1u;
		size_ptr += 2u;
	} while (t3 != 1u);
	return eax;
}

/* The create callback of vcTerrain: allocates its 0x2A7B0 bytes, zeroed, starts its scene object
   (vcSceneObjectInit, flags 0x14) and gives it a decal manager (+0x2A7AC, a vcObject of class 0x1F) with
   three groups of scorch decals, whose textures are FxScorch03, FxScorch04 and FxScorch05
   (DecalGroupSet, DecalGroupSetTexture). */
uint32_t vcTerrain_Create(uint32_t edx, uint32_t handle)
{
	uint32_t allocated = 0, decal_manager = 0, object_handle = 0, object_handle_2 = 0, object_handle_3 = 0, object_handle_4 = 0, result_terrain = 0, vc_terrain = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00122D50u, 2, 1u, 0x2A7B0u);
	allocated = g_eax;
	vc_terrain = allocated;
	vcSceneObjectInit(handle_2, vc_terrain, 0x14u);
	object_handle = vcObjectGet(1u, FxScorch03TgaText_VA);
	object_handle_2 = object_handle;
	object_handle = vcObjectGet(1u, FxScorch04TgaText_VA);
	object_handle_3 = object_handle;
	object_handle = vcObjectGet(1u, FxScorch05TgaText_VA);
	object_handle_4 = object_handle;
	decal_manager = vcObjectCreate(0x1Fu);
	vcTerrain_decal_manager(vc_terrain) = decal_manager;
	DecalMgrSetTerrain(decal_manager, handle_2);
	DecalGroupSet(vcTerrain_decal_manager(vc_terrain), 0u, 0xFFFFFFu, 0xBB8u, 0x32u, 0x2710u, 0x40900000u);
	DecalGroupSet(vcTerrain_decal_manager(vc_terrain), 1u, 0xFFFFFFu, 0x1388u, 0x3E8u, 0x3A98u, 0x41A00000u);
	DecalGroupSet(vcTerrain_decal_manager(vc_terrain), 2u, 0xFFFFFFu, 0xBB8u, 0x32u, 0x2710u, 0x40C00000u);
	DecalGroupSetTexture(vcTerrain_decal_manager(vc_terrain), 0u, object_handle_2);
	DecalGroupSetTexture(vcTerrain_decal_manager(vc_terrain), 1u, object_handle_3);
	DecalGroupSetTexture(vcTerrain_decal_manager(vc_terrain), 2u, object_handle_4);
	vcObjectRelease(object_handle_2);
	vcObjectRelease(object_handle_3);
	vcObjectRelease(object_handle_4);
	result_terrain = vc_terrain;
	return result_terrain;
}

/* The destroy callback of vcTerrain: lets go of its decal manager (+0x2A7AC), the objects it holds
   (count at +0xE4, list at +0x263E8) and its other objects, takes it out of the scene and frees the
   record. */
uint32_t vcTerrain_Destroy(uint32_t handle, uint32_t terrain)
{
	uint32_t base_object = 0, free_result = 0, handle_value = 0, i = 0, index_list = 0, index_list_slot = 0, lists_left = 0, mesh_slot = 0, object_slot = 0, vc_terrain = 0;
	uint32_t handle_2 = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	vc_terrain = terrain;
	vcObjectRelease(vcTerrain_decal_manager(vc_terrain));
	i = 0u;
	if (vcTerrain_object_count(vc_terrain) > 0)
	{
		object_slot = vc_terrain + 0x263E8u;
		do
		{
			vcObjectRelease(MEM32(object_slot));
			i++;
			object_slot += 4u;
		} while ((int32_t)i < vcTerrain_object_count(vc_terrain));
	}
	base_object = vcTerrain_base_object(vc_terrain);
	vcObjectRelease(base_object);
	i = 0u;
	if (vcTerrain_mesh_count(vc_terrain) > 0)
	{
		mesh_slot = vc_terrain + 0x2A528u;
		do
		{
			vcObjectRelease(MEM32(mesh_slot));
			i++;
			mesh_slot += 4u;
		} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
	}
	g_edx = base_object;
	x86_call(crt_free, 0x00122EE7u, 1, vcTerrain_cells(vc_terrain));
	base_object = g_edx;
	index_list_slot = vc_terrain + 0x2A628u;
	lists_left = 0x40u;
	do
	{
		index_list = MEM32(index_list_slot);
		if (index_list != 0u)
		{
			g_edx = base_object;
			x86_call(crt_free, 0x00122F01u, 1, index_list);
			base_object = g_edx;
		}
		index_list_slot += 4u;
		t1 = lists_left;
		lists_left = t1 - 1u;
	} while (t1 != 1u);
	handle_value = handle_2;
	vcSceneObjectRemove(handle_value, vc_terrain);
	g_edx = handle_value;
	x86_call(crt_free, 0x00122F1Bu, 1, vc_terrain);
	free_result = g_eax;
	return free_result;
}

/* The collect callback of vcTerrain: collects each object in its list (+0x263E8), the one at +0x264E8
   and each of the rest (+0x2A528) and hands back the changed bits it was given with theirs. */
uint32_t vcTerrain_Collect(uint32_t terrain, uint32_t changed, uint32_t list)
{
	uint32_t all_changed_bits = 0, changed_2 = 0, i = 0, mesh_slot = 0, object_slot = 0, vc_terrain = 0;

	vc_terrain = terrain;
	i = 0u;
	all_changed_bits = changed;
	if (vcTerrain_object_count(vc_terrain) <= 0)
	{
		changed_2 = vcObjectCollectChanged(vcTerrain_base_object(vc_terrain), list);
		all_changed_bits |= changed_2;
		i = 0u;
		if (vcTerrain_mesh_count(vc_terrain) <= 0)
			return all_changed_bits;
		mesh_slot = vc_terrain + 0x2A528u;
		do
		{
			changed_2 = vcObjectCollectChanged(MEM32(mesh_slot), list);
			all_changed_bits |= changed_2;
			i++;
			mesh_slot += 4u;
		} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
		return all_changed_bits;
	}
	object_slot = vc_terrain + 0x263E8u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(object_slot), list);
		all_changed_bits |= changed_2;
		i++;
		object_slot += 4u;
	} while ((int32_t)i < vcTerrain_object_count(vc_terrain));
	changed_2 = vcObjectCollectChanged(vcTerrain_base_object(vc_terrain), list);
	all_changed_bits |= changed_2;
	i = 0u;
	if (vcTerrain_mesh_count(vc_terrain) <= 0)
		return all_changed_bits;
	mesh_slot = vc_terrain + 0x2A528u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(mesh_slot), list);
		all_changed_bits |= changed_2;
		i++;
		mesh_slot += 4u;
	} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
	return all_changed_bits;
}

/* Hands back the size of a vcTerrain: 16 bytes for each of its cells' records (count at +0x26524) and
   for 0x2A7B more, and with a what to count the sizes of the objects it holds. */
uint32_t vcTerrain_GetSize(uint32_t terrain, uint32_t what)
{
	uint32_t i = 0, mesh_slot = 0, size = 0, total_size = 0, vc_terrain = 0, what_2 = 0;
	uint32_t stack_1FFFFC = 0;

	what_2 = what;
	vc_terrain = terrain;
	total_size = (vcTerrain_cell_count(vc_terrain) + 0x2A7Bu) << 4;
	if (what_2 == 0u)
		return total_size;
	i = 0u;
	if (vcTerrain_object_count(vc_terrain) <= 0)
	{
		size = vcObjectGetSize(vcTerrain_base_object(vc_terrain), what_2);
		total_size += size;
		i = 0u;
		if (vcTerrain_mesh_count(vc_terrain) <= 0)
			return total_size;
		mesh_slot = vc_terrain + 0x2A528u;
		stack_1FFFFC = mesh_slot;
		do
		{
			size = vcObjectGetSize(MEM32(mesh_slot), what_2);
			total_size += size;
			i++;
			mesh_slot = stack_1FFFFC + 4u;
			stack_1FFFFC = mesh_slot;
		} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
		return total_size;
	}
	stack_1FFFFC = vc_terrain + 0x263E8u;
	do
	{
		size = vcObjectGetSize(MEM32(stack_1FFFFC), what_2);
		total_size += size;
		i++;
		stack_1FFFFC = stack_1FFFFC + 4u;
	} while ((int32_t)i < vcTerrain_object_count(vc_terrain));
	size = vcObjectGetSize(vcTerrain_base_object(vc_terrain), what_2);
	total_size += size;
	i = 0u;
	if (vcTerrain_mesh_count(vc_terrain) <= 0)
		return total_size;
	mesh_slot = vc_terrain + 0x2A528u;
	stack_1FFFFC = mesh_slot;
	do
	{
		size = vcObjectGetSize(MEM32(mesh_slot), what_2);
		total_size += size;
		i++;
		mesh_slot = stack_1FFFFC + 4u;
		stack_1FFFFC = mesh_slot;
	} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
	return total_size;
}

/* The reload callback of vcTerrain: skips the fixed part of the file (0x2C bytes) and reloads each
   object in its list (+0x263E8). Hands back 1. */
uint32_t vcTerrain_Reload(uint32_t file, uint32_t version, uint32_t terrain)
{
	uint32_t file_2 = 0, i = 0, mesh_slot = 0, object_slot = 0, tiles_across = 0, tree_nodes = 0, vc_terrain = 0;

	file_2 = file;
	vcFileSkip(file_2, 0x2Cu);
	vc_terrain = terrain;
	i = 0u;
	if (vcTerrain_object_count(vc_terrain) > 0)
	{
		object_slot = vc_terrain + 0x263E8u;
		do
		{
			vcObjectReload(file_2, MEM32(object_slot));
			object_slot += 4u;
			i++;
		} while ((int32_t)i < vcTerrain_object_count(vc_terrain));
	}
	vcObjectReload(file_2, vcTerrain_base_object(vc_terrain));
	tiles_across = vcTerrain_tiles_across(vc_terrain);
	tree_nodes = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)(shl32(1u, (int)(((uint32_t)vcTerrain_height_levels(vc_terrain) << 1) & 0x1Fu)) - 1u)) >> 32;
	vcFileSkip(file_2, (tree_nodes + (tree_nodes >> 31) + (uint32_t)vcTerrain_grid_height(vc_terrain) * vcTerrain_grid_width(vc_terrain) + tiles_across * tiles_across) * 2u + 0x400u);
	if (version > 8u)
	{
		vcFileSkip(file_2, 0xCu);
		i = 0u;
		if (vcTerrain_mesh_count(vc_terrain) > 0)
		{
			mesh_slot = vc_terrain + 0x2A528u;
			do
			{
				vcObjectReload(file_2, MEM32(mesh_slot));
				mesh_slot += 4u;
				i++;
			} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
		}
	}
	return 1u;
}

/* Returns the largest byte among the grid cell at (eax, esi) and its neighbours, indexing the grid edx
   by the shift at +0xD4 and the dimensions at +0xC0/+0xC4, as used by GridLineSweepTest. */
uint32_t TerrainCellMaxHeight(uint32_t row, uint32_t vc_terrain, uint32_t column)
{
	uint8_t width_log2 = 0;
	uint32_t cell_row = 0, height_ptr = 0, max_height = 0, next_row = 0, right_height = 0;

	width_log2 = (uint8_t)vcTerrain_width_log2(vc_terrain);
	cell_row = row;
	height_ptr = shl32(row, (int)(width_log2 & 0x1Fu)) + vc_terrain + column + cell_row;
	max_height = MEM8(height_ptr + 0xE8u);
	if ((int32_t)(vcTerrain_grid_width(vc_terrain) - 1u) <= (int32_t)column)
	{
		if ((int32_t)cell_row < (int32_t)(vcTerrain_grid_height(vc_terrain) - 1u))
		{
			next_row = cell_row + 1u;
			if ((int32_t)max_height <= (int32_t)MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u))
				max_height = MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u);
		}
		return max_height;
	}
	right_height = MEM8(height_ptr + 0xE9u);
	if ((int32_t)max_height <= (int32_t)right_height)
		max_height = right_height;
	if ((int32_t)(vcTerrain_grid_height(vc_terrain) - 1u) <= (int32_t)cell_row)
	{
		if ((int32_t)cell_row < (int32_t)(vcTerrain_grid_height(vc_terrain) - 1u))
		{
			next_row = cell_row + 1u;
			if ((int32_t)max_height <= (int32_t)MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u))
				max_height = MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u);
		}
		return max_height;
	}
	next_row = cell_row + 1u;
	if ((int32_t)MEM8(column + (shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain) + 0xE9u) < (int32_t)max_height)
	{
		if ((int32_t)cell_row < (int32_t)(vcTerrain_grid_height(vc_terrain) - 1u))
		{
			next_row = cell_row + 1u;
			if ((int32_t)max_height <= (int32_t)MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u))
				max_height = MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u);
		}
		return max_height;
	}
	max_height = MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE9u);
	if ((int32_t)cell_row < (int32_t)(vcTerrain_grid_height(vc_terrain) - 1u))
	{
		next_row = cell_row + 1u;
		if ((int32_t)max_height <= (int32_t)MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u))
			max_height = MEM8(shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + vc_terrain + column + 0xE8u);
	}
	return max_height;
}

/* Calls vcBoxCenter on arg0 and stores half the length of the difference between arg0+0xC and arg0 into
   esi+0xC. */
void TerrainMeshBoundingSphereSetFromBox(uint32_t sphere, uint32_t box)
{
	uint32_t level_box = 0, level_box_3 = 0, max_x_ptr = 0;
	uint32_t box_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	box_2 = box;
	level_box = box;
	vcBoxCenter(level_box, sphere);
	max_x_ptr = level_box + 0xCu;
	level_box_3 = box_2;
	f0 = x87_round((double)Vector3_x(max_x_ptr) - (double)LevelBox_min_x(level_box_3));
	f1 = x87_round((double)Vector3_y(max_x_ptr) - (double)LevelBox_min_y(level_box_3));
	f2 = x87_round((double)Vector3_z(max_x_ptr) - (double)LevelBox_min_z(level_box_3));
	Sphere_radius(sphere) = (float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
}

/* Builds the box at esi from the three corner points arg0/arg1/arg2, copying them to +0/+0xC/+0x18,
   storing the three edge vectors at +0x64/+0x70/+0x7C with the results of VectorNormalize at
   +0x88/+0x8C/+0x90, and the three cross-product axes at +0x24/+0x34/+0x44/+0x54 with their dot products
   at +0x30/+0x40/+0x50/+0x60. */
uint32_t BoxBuildFromThreePoints(uint32_t triangle, uint32_t vertex_a, uint32_t vertex_b, uint32_t vertex_c)
{
	uint32_t distance = 0, edge_planes = 0, edges = 0, ignored = 0, plane = 0, plane_2 = 0, plane_3 = 0, plane_4 = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, vector3_4 = 0, vector3_5 = 0;
	uint32_t vector3_7 = 0, plane_6 = 0, vertex_a_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, length = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	vertex_a_2 = vertex_a;
	vector3 = vertex_a;
	vector3_2 = vertex_b;
	vector3_3 = vertex_c;
	Vector3_x(CollisionTriangle_corners(triangle, 0)) = Vector3_x(vector3);
	Vector3_y(CollisionTriangle_corners(triangle, 0)) = Vector3_y(vector3);
	Vector3_z(CollisionTriangle_corners(triangle, 0)) = Vector3_z(vector3);
	Vector3_x(CollisionTriangle_corners(triangle, 1)) = Vector3_x(vector3_2);
	Vector3_y(CollisionTriangle_corners(triangle, 1)) = Vector3_y(vector3_2);
	Vector3_z(CollisionTriangle_corners(triangle, 1)) = Vector3_z(vector3_2);
	Vector3_x(CollisionTriangle_corners(triangle, 2)) = Vector3_x(vector3_3);
	Vector3_y(CollisionTriangle_corners(triangle, 2)) = Vector3_y(vector3_3);
	edges = triangle + 0x64u;
	Vector3_z(CollisionTriangle_corners(triangle, 2)) = Vector3_z(vector3_3);
	vector3_4 = vertex_b;
	vector3_2 = vertex_a;
	vector3_3 = edges;
	y = x87_round((double)Vector3_y(vector3_4) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3_4) - (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3_4) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)y;
	Vector3_z(vector3_3) = (float)t1;
	vector3_5 = triangle + 0x70u;
	vector3_4 = vertex_c;
	vector3_2 = vertex_b;
	vector3_3 = vector3_5;
	y = x87_round((double)Vector3_y(vector3_4) - (double)Vector3_y(vector3_2));
	t2 = x87_round((double)Vector3_z(vector3_4) - (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3_4) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)y;
	Vector3_z(vector3_3) = (float)t2;
	vector3_4 = vertex_a;
	vector3_2 = vertex_c;
	vector3_3 = triangle + 0x7Cu;
	y = x87_round((double)Vector3_y(vector3_4) - (double)Vector3_y(vector3_2));
	t3 = x87_round((double)Vector3_z(vector3_4) - (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3_4) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)y;
	Vector3_z(vector3_3) = (float)t3;
	VectorNormalize(edges, &ignored, &length);
	CollisionTriangle_edge_lengths(triangle)[0] = (float)length;
	VectorNormalize(vector3_5, &ignored, &length);
	CollisionTriangle_edge_lengths(triangle)[1] = (float)length;
	VectorNormalize(triangle + 0x7Cu, &ignored, &length);
	CollisionTriangle_edge_lengths(triangle)[2] = (float)length;
	vector3_7 = vector3_5;
	plane_4 = triangle + 0x24u;
	vector3_4 = edges;
	vector3_2 = vector3_7;
	plane = plane_4;
	f0 = x87_round(x87_round((double)Vector3_y(vector3_4) * (double)Vector3_z(vector3_2)) - x87_round((double)Vector3_z(vector3_4) * (double)Vector3_y(vector3_2)));
	f1 = x87_round(x87_round((double)Vector3_z(vector3_4) * (double)Vector3_x(vector3_2)) - x87_round((double)Vector3_x(vector3_4) * (double)Vector3_z(vector3_2)));
	Plane_normal(plane)[2] = (float)x87_round(x87_round((double)Vector3_x(vector3_4) * (double)Vector3_y(vector3_2)) - x87_round((double)Vector3_y(vector3_4) * (double)Vector3_x(vector3_2)));
	Plane_normal(plane)[1] = (float)f1;
	Plane_normal(plane)[0] = (float)f0;
	VectorNormalize(plane_4, &ignored, &ignored64);
	plane_3 = plane_4;
	vector3_2 = vertex_a_2;
	edge_planes = triangle + 0x34u;
	Plane_distance(CollisionTriangle_plane_VA(triangle)) = (float)x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_x(vector3_2))));
	plane_3 = plane_4;
	vector3_2 = edges;
	plane = edge_planes;
	f0 = x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_z(vector3_2)) - x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_y(vector3_2)));
	f1 = x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_x(vector3_2)) - x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_z(vector3_2)));
	Plane_normal(plane)[2] = (float)x87_round(x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_y(vector3_2)) - x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_x(vector3_2)));
	Plane_normal(plane)[1] = (float)f1;
	Plane_normal(plane)[0] = (float)f0;
	plane_2 = triangle + 0x44u;
	plane_3 = plane_4;
	vector3_2 = triangle + 0x70u;
	plane = plane_2;
	f0 = x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_z(vector3_2)) - x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_y(vector3_2)));
	f1 = x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_x(vector3_2)) - x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_z(vector3_2)));
	Plane_normal(plane)[2] = (float)x87_round(x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_y(vector3_2)) - x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_x(vector3_2)));
	Plane_normal(plane)[1] = (float)f1;
	Plane_normal(plane)[0] = (float)f0;
	plane_6 = plane_4;
	plane_4 = triangle + 0x54u;
	plane_3 = plane_6;
	vector3_2 = triangle + 0x7Cu;
	plane = plane_4;
	f0 = x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_z(vector3_2)) - x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_y(vector3_2)));
	f1 = x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_x(vector3_2)) - x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_z(vector3_2)));
	Plane_normal(plane)[2] = (float)x87_round(x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_y(vector3_2)) - x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_x(vector3_2)));
	Plane_normal(plane)[1] = (float)f1;
	Plane_normal(plane)[0] = (float)f0;
	plane_3 = edge_planes;
	vector3_2 = vertex_a_2;
	Plane_distance(CollisionTriangle_edge_planes(triangle, 0)) = (float)x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_x(vector3_2))));
	plane_3 = plane_2;
	vector3_2 = vertex_b;
	Plane_distance(CollisionTriangle_edge_planes(triangle, 1)) = (float)x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_x(vector3_2))));
	plane_3 = plane_4;
	vector3_2 = vertex_c;
	distance = float_to_bits((float)x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_x(vector3_2)))));
	Plane_distance_BITS(CollisionTriangle_edge_planes(triangle, 2)) = distance;
	return distance;
}

/* Converts the terrain cell coordinates arg1/arg2 to a world position: x and z come from arg1/arg2, y
   from the height byte at the cell (row stride MEM32(edx+0xD4)), then the point is scaled and offset by
   the constants at 0x1BA310 and the vector at edx+0x264F8. */
void TerrainCellToWorld(uint32_t vc_terrain, uint32_t position, uint32_t cell_x, uint32_t cell_z)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vector3 = position;
	Vector3_x(vector3) = (float)(double)(int32_t)cell_x;
	Vector3_y(vector3) = (float)(double)(int32_t)MEM8(shl32(cell_z, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + vc_terrain + cell_x + cell_z + 0xE8u);
	Vector3_z(vector3) = (float)(double)(int32_t)cell_z;
	vector3_2 = position;
	vc_terrain += 0x264F8u;
	vector3 = position;
	t1 = x87_round((double)Vector3_z(vector3_2) * (double)TerrainGridCellSize(2));
	t2 = x87_round(x87_round((double)Vector3_x(vector3_2) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(vc_terrain));
	t3 = x87_round(x87_round((double)Vector3_y(vector3_2) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(vc_terrain));
	t4 = x87_round(t1 + (double)Vector3_z(vc_terrain));
	Vector3_x(vector3) = (float)t2;
	Vector3_z(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t3;
}

/* Writes two corners of a terrain grid cell from grid coordinates and scales them by the cell-size
   constants around the terrain origin at ecx+0x264F8. */
uint32_t TerrainGridCellInitWorldCorners(uint32_t terrain, uint32_t corners, uint32_t min_x, uint32_t min_z, uint32_t max_x, uint32_t max_z)
{
	uint32_t level_box = 0, level_box_2 = 0, max_x_ptr = 0, max_x_ptr_2 = 0, max_x_ptr_3 = 0, origin = 0, origin_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	level_box = corners;
	LevelBox_min_x(level_box) = (float)(double)(int32_t)min_x;
	max_x_ptr_2 = level_box + 0xCu;
	LevelBox_min_z(level_box) = (float)(double)(int32_t)min_z;
	LevelBox_min_y(level_box) = 0.0f;
	LevelBox_max_y(level_box) = 255.0;
	MEMF(max_x_ptr_2) = (float)(double)(int32_t)max_x;
	LevelBox_max_z(level_box) = (float)(double)(int32_t)max_z;
	level_box_2 = corners;
	origin = terrain + 0x264F8u;
	origin_2 = origin;
	level_box = corners;
	t1 = x87_round((double)LevelBox_min_z(level_box_2) * (double)TerrainGridCellSize(2));
	t2 = x87_round(x87_round((double)LevelBox_min_x(level_box_2) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(origin_2));
	t3 = x87_round(x87_round((double)LevelBox_min_y(level_box_2) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(origin_2));
	t4 = x87_round(t1 + (double)Vector3_z(origin_2));
	LevelBox_min_x(level_box) = (float)t2;
	LevelBox_min_z(level_box) = (float)t4;
	LevelBox_min_y(level_box) = (float)t3;
	max_x_ptr_3 = max_x_ptr_2;
	origin_2 = origin;
	max_x_ptr = max_x_ptr_2;
	t5 = x87_round((double)Vector3_z(max_x_ptr_3) * (double)TerrainGridCellSize(2));
	t6 = x87_round(x87_round((double)Vector3_x(max_x_ptr_3) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(origin_2));
	t7 = x87_round(x87_round((double)Vector3_y(max_x_ptr_3) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(origin_2));
	t8 = x87_round(t5 + (double)Vector3_z(origin_2));
	Vector3_x(max_x_ptr) = (float)t6;
	Vector3_z(max_x_ptr) = (float)t8;
	Vector3_y(max_x_ptr) = (float)t7;
	return max_x_ptr;
}

/* Samples the grid height bytes at +0xE8 around a point, scales them by the constant at 0x1BA314 plus
   the base at edi+0x264FC, bilinearly interpolates the value and, when given an output vector, computes
   the surface normal through VectorNormalize. */
void TerrainGridSampleHeightAndNormal(uint32_t ecx, uint32_t edx, uint32_t vector3, uint32_t vc_terrain, uint32_t normal, uint32_t *p_eax, uint32_t *p_ebx, double *p_f0)
{
	uint8_t width_log2 = 0;
	uint32_t cell_ptr = 0, cell_ptr_2 = 0, column = 0, difference_ptr = 0, first_ptr = 0, frame = 0, height_byte = 0, height_index = 0, next_row = 0, row = 0, row_z = 0, second_ptr = 0, vector3_3 = 0;
	uint32_t saved_ebx = 0, stack = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, ignored64 = 0, x = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	stack = normal;
	saved_ebx = *p_ebx;
	MEMD(frame) = (double)Vector3_x(vector3);
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x00123701u, 3, MEM32(frame), MEM32(frame + 4u), saved_ebx);
	ecx = g_ecx;
	edx = g_edx;
	f0 = x87_pop();
	MEMF(frame + 0xCu) = (float)f0;
	MEMD(frame) = (double)Vector3_z(vector3);
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x00123710u, 3, MEM32(frame), MEM32(frame + 4u), saved_ebx);
	f0 = x87_pop();
	f0 = x87_round(f0 + 1.0);
	column = x87_ftol((double)Vector3_x(vector3));
	next_row = x87_ftol((double)Vector3_z(vector3)) + 1u;
	MEM32(frame + 0x30u) = MEM32(frame + 0xCu);
	width_log2 = (uint8_t)vcTerrain_width_log2(vc_terrain);
	cell_ptr_2 = shl32(next_row, (int)(width_log2 & 0x1Fu)) + next_row + column + vc_terrain;
	MEM32(frame + 0x14u) = cell_ptr_2;
	MEM32(frame + 0x10u) = MEM8(cell_ptr_2 + 0xE8u);
	row = next_row - 1u;
	MEMF(frame + 0x34u) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x10u) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(vcTerrain_origin_VA(vc_terrain)));
	MEMF(frame + 0x38u) = (float)f0;
	f1 = x87_round(FLOAT_AT(frame + 0xCu) + 1.0);
	MEMF(frame + 0x3Cu) = (float)f1;
	height_byte = MEM8(shl32(row, (int)(width_log2 & 0x1Fu)) + row + column + vc_terrain + 0xE9u);
	MEM32(frame + 0x10u) = height_byte;
	MEMF(frame + 0x40u) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x10u) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(vcTerrain_origin_VA(vc_terrain)));
	f2 = x87_round(f0 - 1.0);
	MEMF(frame + 0x10u) = (float)f2;
	MEMF(frame + 0x44u) = (float)f2;
	f2 = x87_round((double)Vector3_x(vector3) - FLOAT_AT(frame + 0xCu));
	f3 = x87_round(f0 - (double)Vector3_z(vector3));
	height_index = (uint16_t)x87_status(f3, f2, 2u);
	if (!(f3 <= f2))
	{
		MEM32(frame + 0x48u) = MEM32(frame + 0xCu);
		height_index = shl32(row, (int)(width_log2 & 0x1Fu)) + row;
		row_z = MEM32(frame + 0x10u);
		height_index += column;
		MEM32(frame + 0x14u) = vcTerrain_heights(vc_terrain)[(int32_t)height_index];
		MEM32(frame + 0x50u) = row_z;
		MEMF(frame + 0x4Cu) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x14u) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(vcTerrain_origin_VA(vc_terrain)));
	}
	else
	{
		cell_ptr = MEM32(frame + 0x14u);
		MEMF(frame + 0x48u) = (float)f1;
		MEM32(frame + 0x14u) = MEM8(cell_ptr + 0xE9u);
		MEMF(frame + 0x4Cu) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x14u) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(vcTerrain_origin_VA(vc_terrain)));
		MEMF(frame + 0x50u) = (float)f0;
	}
	vector3_3 = stack;
	if (vector3_3 != 0u)
	{
		MEM32(frame + 0x10u) = frame + 0x3Cu;
		MEM32(frame + 0xCu) = frame + 0x30u;
		MEM32(frame + 0x14u) = frame + 0x18u;
		first_ptr = MEM32(frame + 0xCu);
		second_ptr = MEM32(frame + 0x10u);
		difference_ptr = MEM32(frame + 0x14u);
		y = x87_round((double)Vector3_y(first_ptr) - (double)Vector3_y(second_ptr));
		t1 = x87_round((double)Vector3_z(first_ptr) - (double)Vector3_z(second_ptr));
		Vector3_x(difference_ptr) = (float)x87_round((double)Vector3_x(first_ptr) - (double)Vector3_x(second_ptr));
		Vector3_y(difference_ptr) = (float)y;
		Vector3_z(difference_ptr) = (float)t1;
		MEM32(frame + 0x10u) = frame + 0x30u;
		MEM32(frame + 0xCu) = frame + 0x48u;
		MEM32(frame + 0x14u) = frame + 0x24u;
		first_ptr = MEM32(frame + 0xCu);
		second_ptr = MEM32(frame + 0x10u);
		difference_ptr = MEM32(frame + 0x14u);
		y = x87_round((double)Vector3_y(first_ptr) - (double)Vector3_y(second_ptr));
		t2 = x87_round((double)Vector3_z(first_ptr) - (double)Vector3_z(second_ptr));
		Vector3_x(difference_ptr) = (float)x87_round((double)Vector3_x(first_ptr) - (double)Vector3_x(second_ptr));
		Vector3_y(difference_ptr) = (float)y;
		Vector3_z(difference_ptr) = (float)t2;
		MEM32(frame + 0x14u) = frame + 0x24u;
		MEM32(frame + 0x10u) = frame + 0x18u;
		first_ptr = MEM32(frame + 0x10u);
		second_ptr = MEM32(frame + 0x14u);
		height_index = stack;
		x = x87_round(x87_round((double)Vector3_y(first_ptr) * (double)Vector3_z(second_ptr)) - x87_round((double)Vector3_z(first_ptr) * (double)Vector3_y(second_ptr)));
		y = x87_round(x87_round((double)Vector3_z(first_ptr) * (double)Vector3_x(second_ptr)) - x87_round((double)Vector3_x(first_ptr) * (double)Vector3_z(second_ptr)));
		Vector3_z(height_index) = (float)x87_round(x87_round((double)Vector3_x(first_ptr) * (double)Vector3_y(second_ptr)) - x87_round((double)Vector3_y(first_ptr) * (double)Vector3_x(second_ptr)));
		Vector3_y(height_index) = (float)y;
		Vector3_x(height_index) = (float)x;
		MEM32(frame + 4u) = vector3_3;
		VectorNormalize(MEM32(frame + 4u), &height_index, &ignored64);
	}
	*p_ebx = saved_ebx;
	f0_2 = x87_round(1.0 / x87_round(x87_round(x87_round(FLOAT_AT(frame + 0x50u) - FLOAT_AT(frame + 0x38u)) * x87_round(FLOAT_AT(frame + 0x3Cu) - FLOAT_AT(frame + 0x30u))) - x87_round(x87_round(FLOAT_AT(frame + 0x44u) - FLOAT_AT(frame + 0x38u)) * x87_round(FLOAT_AT(frame + 0x48u) - FLOAT_AT(frame + 0x30u)))));
	f1 = x87_round(FLOAT_AT(frame + 0x50u) - (double)Vector3_z(vector3));
	f2 = x87_round(FLOAT_AT(frame + 0x3Cu) - (double)Vector3_x(vector3));
	f3 = x87_round(FLOAT_AT(frame + 0x44u) - (double)Vector3_z(vector3));
	f4 = x87_round(FLOAT_AT(frame + 0x48u) - (double)Vector3_x(vector3));
	stack = float_to_bits((float)x87_round(FLOAT_AT(frame + 0x38u) - (double)Vector3_z(vector3)));
	f5 = x87_round(FLOAT_AT(frame + 0x30u) - (double)Vector3_x(vector3));
	MEMF(frame + 0xCu) = (float)f5;
	t3 = x87_round(x87_round(x87_round(x87_round(x87_round(f5 * f3) - x87_round(x87_float(stack) * f2)) * f0_2) * FLOAT_AT(frame + 0x4Cu)) + x87_round(x87_round(x87_round(x87_round(x87_float(stack) * f4) - x87_round(FLOAT_AT(frame + 0xCu) * f1)) * f0_2) * FLOAT_AT(frame + 0x40u)));
	t4 = x87_round(f2 * f1);
	f0_2 = x87_round(t3 + x87_round(x87_round(x87_round(t4 - x87_round(f4 * f3)) * f0_2) * FLOAT_AT(frame + 0x34u)));
	g_esp = g_esp + 0x54u;
	*p_eax = height_index;
	*p_f0 = f0_2;
}

/* Fills the terrain's per-cell min/max height bytes at offset 0x23528 from the height bytes of the grid,
   pulling object heights through vcObjectCacheHandle/vcObjectCacheData/vcClassByType, then reduces the
   grid in a mipmap-like halving pass. */
uint32_t TerrainBuildMinMaxHeightGrid(uint32_t tiles_across, uint32_t vc_terrain, uint32_t first_column, uint32_t first_row, uint32_t columns)
{
	uint8_t bottom_left_max = 0, bottom_left_min = 0, bottom_right_min = 0, height = 0, left_max = 0, max_height = 0, min_height = 0, right_min = 0, top_right_max = 0;
	uint32_t bottom_max = 0, bottom_min = 0, cell_offset = 0, cell_ptr = 0, child_column = 0, column_offset = 0, eax = 0, ecx = 0, edx = 0, frame = 0, i = 0, j = 0, level_row = 0, mesh_count = 0, mesh_ptr = 0, next_row_offset = 0, object_data = 0, object_data_2 = 0, range_ptr = 0, range_ptr_2 = 0, row = 0, row_offset = 0, start_row = 0, terrain_grid_level_start_index = 0, terrain_grid_level_start_index_2 = 0, top_max = 0, top_min = 0, vc_object_cache_handle = 0, vertex_row = 0;
	uint8_t max_height_3 = 0, max_height_2 = 0, stack_2D = 0;
	uint32_t stack_C = 0, stack = 0, column_offset_2 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, terrain_grid_level_start_index_3 = 0, stack_28 = 0, stack_2C = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	start_row = first_row;
	tiles_across += start_row;
	terrain_grid_level_start_index = vcTerrain_tile_depth(vc_terrain);
	stack_20 = vcTerrain_tiles_across(vc_terrain);
	row = start_row;
	terrain_grid_level_start_index_3 = terrain_grid_level_start_index;
	stack_2C = row;
	MEM32(frame) = tiles_across;
	if ((int32_t)start_row < (int32_t)tiles_across)
	{
		stack = first_column + columns;
		do
		{
			stack_28 = start_row;
			if ((int32_t)start_row < (int32_t)stack)
			{
				column_offset = start_row * 4u + 0xECu;
				column_offset_2 = column_offset;
				stack_1C = shl32(row, (int)(terrain_grid_level_start_index & 0x1Fu));
				do
				{
					min_height = 0xFFu;
					stack_2D = 0u;
					vertex_row = row * 4u;
					stack_18 = 5u;
					do
					{
						row_offset = shl32(vertex_row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu));
						stack_C = row_offset + column_offset;
						cell_offset = row_offset + column_offset - 0xECu;
						height = MEM8(vertex_row + column_offset - 4u + vc_terrain + row_offset);
						if (height <= min_height)
							min_height = (uint8_t)height;
						if (stack_2D <= height)
							stack_2D = height;
						cell_offset = vertex_row + cell_offset + vc_terrain;
						height = MEM8(cell_offset + 0xE9u);
						if (height <= min_height)
							min_height = (uint8_t)height;
						if (stack_2D <= height)
							stack_2D = height;
						height = MEM8(cell_offset + 0xEAu);
						if (height <= min_height)
							min_height = (uint8_t)height;
						if (stack_2D <= height)
							stack_2D = height;
						height = MEM8(cell_offset + 0xEBu);
						if (height <= min_height)
							min_height = (uint8_t)height;
						if (stack_2D <= height)
							stack_2D = height;
						height = MEM8(vertex_row + stack_C + vc_terrain);
						if (height <= min_height)
							min_height = (uint8_t)height;
						if (stack_2D <= height)
							stack_2D = height;
						t1 = stack_18;
						vertex_row++;
						stack_18 = t1 - 1u;
					} while (t1 != 1u);
					i = stack_28;
					eax = shl32(stack_2C, (int)(vcTerrain_tile_depth(vc_terrain) & 0x1Fu)) + i;
					mesh_count = vcTerrainTileCells_count(vc_terrain + 0x26528u + eax * 4u);
					cell_ptr = ((uint32_t)vcTerrainTileCells_first_cell(vc_terrain + 0x26528u + eax * 4u) << 4) + vcTerrain_cells(vc_terrain);
					if (mesh_count != 0u)
					{
						object_data = vcObjectCacheData;
						mesh_ptr = cell_ptr + 4u;
						stack_18 = mesh_count;
						do
						{
							vc_object_cache_handle = vcTerrain_meshes(vc_terrain)[(int32_t)(MEM32(mesh_ptr + 8u))];
							if (vc_object_cache_handle != vcObjectCacheHandle)
							{
								if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
									object_data_2 = 0u;
								else
								{
									vcObjectCacheHandle = vc_object_cache_handle;
									object_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
									vcObjectCacheData = object_data;
									object_data_2 = object_data;
								}
							}
							else
								object_data_2 = object_data;
							if (stack_2D <= (uint8_t)x87_ftol(x87_round(x87_round(x87_round(x87_round(FLOAT_AT(object_data_2 + 0x138u) + FLOAT_AT(object_data_2 + 0x130u)) + FLOAT_AT(mesh_ptr)) - (double)Vector3_y(vcTerrain_origin_VA(vc_terrain))) * (double)TerrainGridWorldToCell(1))))
							{
								vc_object_cache_handle = vcTerrain_meshes(vc_terrain)[(int32_t)(MEM32(mesh_ptr + 8u))];
								if (vc_object_cache_handle != vcObjectCacheHandle)
								{
									if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
										object_data_2 = 0u;
									else
									{
										vcObjectCacheHandle = vc_object_cache_handle;
										object_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
										vcObjectCacheData = object_data;
										object_data_2 = object_data;
									}
								}
								else
									object_data_2 = object_data;
								stack_2D = x87_ftol(x87_round(x87_round(x87_round(x87_round(FLOAT_AT(object_data_2 + 0x138u) + FLOAT_AT(object_data_2 + 0x130u)) + FLOAT_AT(mesh_ptr)) - (double)Vector3_y(vcTerrain_origin_VA(vc_terrain))) * (double)TerrainGridWorldToCell(1)));
							}
							t2 = stack_18;
							mesh_ptr += 0x10u;
							stack_18 = t2 - 1u;
						} while (t2 != 1u);
						column_offset = column_offset_2;
						i = stack_28;
					}
					range_ptr_2 = vc_terrain + (TerrainGridLevelStarts(terrain_grid_level_start_index_3) + stack_1C + i) * 2u + 0x23528u;
					vcTerrainHeightRange_min_height(range_ptr_2) = min_height;
					vcTerrainHeightRange_max_height(range_ptr_2) = stack_2D;
					column_offset += 4u;
					t3 = stack;
					row = stack_2C;
					i++;
					stack_28 = i;
					column_offset_2 = column_offset;
				} while ((int32_t)i < (int32_t)t3);
				terrain_grid_level_start_index = terrain_grid_level_start_index_3;
				start_row = first_row;
				tiles_across = MEM32(frame);
			}
			row++;
			stack_2C = row;
		} while ((int32_t)row < (int32_t)tiles_across);
	}
	if (terrain_grid_level_start_index == 0u)
	{
		g_esp = g_esp + 4u;
		return row;
	}
	terrain_grid_level_start_index_2 = terrain_grid_level_start_index + 1u;
	stack_1FFFFC = terrain_grid_level_start_index * 4u + TerrainGridLevelStarts_VA;
	do
	{
		row = (int32_t)stack_20 >> 1;
		level_row = 0u;
		terrain_grid_level_start_index_2--;
		terrain_grid_level_start_index--;
		terrain_grid_level_start_index_3 = terrain_grid_level_start_index;
		stack_1FFFFC = stack_1FFFFC - 4u;
		stack_20 = row;
		stack_2C = 0u;
		if ((int32_t)row > 0)
		{
			for (;;)
			{
				stack_28 = 0u;
				stack = shl32(level_row * 2u + 1u, (int)(terrain_grid_level_start_index_2 & 0x1Fu));
				stack_1C = shl32(level_row, (int)(terrain_grid_level_start_index & 0x1Fu));
				for (;;)
				{
					level_row = shl32(level_row * 2u, (int)(terrain_grid_level_start_index_2 & 0x1Fu));
					child_column = stack_28 * 2u;
					ecx = TerrainGridLevelStarts(terrain_grid_level_start_index_2) + level_row + child_column;
					min_height = vcTerrainHeightRange_min_height(vc_terrain + 0x23528u + ecx * 2u);
					next_row_offset = stack;
					MEM8(frame + 1u) = vcTerrainHeightRange_max_height(vc_terrain + 0x23528u + ecx * 2u);
					ecx = TerrainGridLevelStarts(terrain_grid_level_start_index_2) + level_row + child_column;
					MEM8(frame + 2u) = vcTerrainHeightRange_min_height(vc_terrain + 0x2352Au + ecx * 2u);
					range_ptr = vc_terrain + (TerrainGridLevelStarts(terrain_grid_level_start_index_2) + next_row_offset + child_column) * 2u + 0x23528u;
					MEM8(frame + 3u) = vcTerrainHeightRange_max_height(vc_terrain + 0x2352Au + ecx * 2u);
					bottom_left_min = vcTerrainHeightRange_min_height(range_ptr);
					max_height_2 = vcTerrainHeightRange_max_height(range_ptr);
					child_column = vc_terrain + (MEM32(stack_1FFFFC + 4u) + next_row_offset + child_column) * 2u + 0x2352Au;
					bottom_right_min = vcTerrainHeightRange_min_height(child_column);
					max_height_3 = vcTerrainHeightRange_max_height(child_column);
					right_min = MEM8(frame + 2u);
					top_min = min_height;
					if (right_min <= min_height)
						top_min = right_min;
					bottom_min = bottom_left_min;
					if (bottom_right_min <= bottom_left_min)
						bottom_min = bottom_right_min;
					if ((int32_t)bottom_min <= (int32_t)top_min)
					{
						min_height = (uint8_t)bottom_left_min;
						if (bottom_right_min <= bottom_left_min)
							min_height = (uint8_t)bottom_right_min;
					}
					else
					{
						right_min = MEM8(frame + 2u);
						if (right_min <= min_height)
							min_height = (uint8_t)right_min;
					}
					left_max = MEM8(frame + 1u);
					top_right_max = MEM8(frame + 3u);
					top_max = left_max;
					if (left_max <= top_right_max)
						top_max = top_right_max;
					bottom_left_max = max_height_2;
					max_height = max_height_3;
					bottom_max = bottom_left_max;
					if (bottom_left_max <= max_height)
						bottom_max = max_height;
					if ((int32_t)top_max <= (int32_t)bottom_max)
					{
						if (max_height < bottom_left_max)
							max_height = (uint8_t)bottom_left_max;
					}
					else
					{
						left_max = MEM8(frame + 1u);
						max_height = MEM8(frame + 3u);
						if (max_height < left_max)
							max_height = (uint8_t)left_max;
					}
					j = stack_28;
					edx = stack_1C + j + MEM32(stack_1FFFFC);
					vcTerrainHeightRange_min_height(vc_terrain + 0x23528u + edx * 2u) = min_height;
					vcTerrainHeightRange_max_height(vc_terrain + 0x23528u + edx * 2u) = max_height;
					j++;
					stack_28 = j;
					if ((int32_t)stack_20 <= (int32_t)j)
						break;
					level_row = stack_2C;
				}
				terrain_grid_level_start_index = terrain_grid_level_start_index_3;
				row = stack_2C + 1u;
				stack_2C = row;
				if ((int32_t)stack_20 <= (int32_t)row)
					break;
				level_row = row;
			}
		}
	} while (terrain_grid_level_start_index != 0u);
	g_esp = g_esp + 4u;
	return row;
}

/* The copy callback of vcTerrain: copies the whole record (0x2A7B0 bytes), takes a reference to each
   object it holds and to the one at +0x264E8, and copies the scene object. Hands back the new record. */
uint32_t vcTerrain_Copy(uint32_t handle, uint32_t source)
{
	uint32_t base_object = 0, i = 0, new_terrain = 0, object_handle = 0, object_slot = 0, source_record = 0, vc_terrain_handle = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			new_terrain = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			new_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = new_terrain;
		}
	}
	else
		new_terrain = vcObjectCacheData;
	source_record = source;
	x86_rep_movs32(new_terrain, source_record, 0xA9ECu);
	i = 0u;
	if (vcTerrain_object_count(new_terrain) > 0)
	{
		object_slot = new_terrain + 0x263E8u;
		source_record -= new_terrain;
		do
		{
			object_handle = vcObjectAddRef(MEM32(object_slot + source_record));
			MEM32(object_slot) = object_handle;
			object_slot += 4u;
			i++;
		} while ((int32_t)i < vcTerrain_object_count(new_terrain));
		source_record = source;
	}
	base_object = vcObjectAddRef(vcTerrain_base_object(source_record));
	vcTerrain_base_object(new_terrain) = base_object;
	vcSceneObjectCopy(handle_2, source);
	return new_terrain;
}

/* Resolves the handle of a vcTerrain (into vcObjectCacheHandle and vcObjectCacheData) and, when it has a
   decal manager (the object at +0x2A7AC), empties it and gives it the terrain (DecalMgrReset). The
   TerrainNode calls it when it has its terrain. */
uint32_t TerrainDecalsReset(uint32_t handle)
{
	uint32_t decal_manager = 0, terrain_handle = 0, vc_class = 0, vc_terrain = 0;

	terrain_handle = handle;
	if (terrain_handle == vcObjectCacheHandle)
	{
		vc_terrain = vcObjectCacheData;
		decal_manager = vcTerrain_decal_manager(vc_terrain);
		if (decal_manager != 0u)
			terrain_handle = DecalMgrReset(decal_manager, terrain_handle);
		return terrain_handle;
	}
	if (terrain_handle == 0u || (terrain_handle & ~0xFFFFFFu) != 0u)
	{
		vc_terrain = 0u;
		decal_manager = vcTerrain_decal_manager(vc_terrain);
		if (decal_manager != 0u)
			terrain_handle = DecalMgrReset(decal_manager, terrain_handle);
		return terrain_handle;
	}
	vc_class = vcClassByType(terrain_handle >> 16);
	vcObjectCacheHandle = terrain_handle;
	vc_terrain = MEM32((terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_terrain;
	decal_manager = vcTerrain_decal_manager(vc_terrain);
	if (decal_manager != 0u)
		terrain_handle = DecalMgrReset(decal_manager, terrain_handle);
	return terrain_handle;
}

typedef volatile struct
{
	uint16_t at_0[6];
} TerrainCellMeshRayTest_Locals;

/* Builds the four world-space corners of the terrain cell at (esi, ebx, edi) and its +1 neighbours with
   TerrainCellToWorld and returns through p_eax whether MeshRayIntersect reports a hit. */
uint32_t TerrainCellMeshRayTest(uint32_t terrain, uint32_t mesh_ray, uint32_t cell_column, uint32_t cell_row, uint32_t ray_flags, uint32_t ray_hit)
{
	TerrainCellMeshRayTest_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t cell_column_2 = 0, frame = 0, hit = 0, next_column = 0, row = 0, vc_terrain = 0;
	uint32_t mesh_ray_2 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (TerrainCellMeshRayTest_Locals *)XBOX_PTR(frame);
	mesh_ray_2 = mesh_ray;
	cell_column_2 = cell_column;
	vc_terrain = terrain;
	row = cell_row;
	local->at_0[1] = 2u;
	local->at_0[4] = 2u;
	local->at_0[0] = 0u;
	local->at_0[2] = 1u;
	local->at_0[3] = 1u;
	local->at_0[5] = 3u;
	TerrainCellToWorld(vc_terrain, frame + 0xCu, cell_column_2, row);
	next_column = cell_column_2 + 1u;
	TerrainCellToWorld(vc_terrain, frame + 0x18u, next_column, row);
	row++;
	TerrainCellToWorld(vc_terrain, frame + 0x24u, cell_column_2, row);
	TerrainCellToWorld(vc_terrain, frame + 0x30u, next_column, row);
	ray_flags |= 2u;
	hit = MeshRayIntersect(mesh_ray_2, 2u, frame + 0xCu, frame, ray_flags, ray_hit);
	carry = hit != 0u;
	hit = 0u - hit;
	hit = 0u - (hit - hit - carry);
	g_esp = g_esp + 0x3Cu;
	return hit;
}

typedef volatile struct
{
	float at_0[3];
	float at_C;
	uint32_t at_10;
	float at_14[4];
	union { uint32_t u; float f; } at_24[3];
	float at_30[3];
	union { uint32_t u; float f; } length;
} GridLineSweepTest_Locals;

/* Steps a 2D line across grid cells (starting from the given point, stepping by the signs of the deltas
   and the per-cell increments) and returns 1 as soon as a cell point passes RayIntersectsBox against the
   object and TerrainCellMeshRayTest confirms the hit, otherwise 0. */
uint32_t GridLineSweepTest(uint32_t terrain, uint32_t mesh_ray, uint32_t grid_ray, uint32_t ray_flags, uint32_t ray_hit)
{
	GridLineSweepTest_Locals *local = NULL;
	uint32_t box = 0, cell_column = 0, cell_row = 0, direction_ptr = 0, eax = 0, end_ptr = 0, frame = 0, hit = 0, mesh_hit = 0, origin_ptr = 0, ray = 0, step_count = 0, vc_terrain = 0;
	uint32_t stack = 0, stack_48 = 0, stack_4C = 0, stack_60 = 0, stack_68 = 0, stack_70 = 0, ray_hit_3 = 0, ray_flags_3 = 0, mesh_ray_2 = 0, terrain_2 = 0;
	float stack_50 = 0, stack_54 = 0, stack_58 = 0, stack_64 = 0, stack_6C = 0, stack_74 = 0, stack_78 = 0;
	float direction = 0, direction_2 = 0, origin = 0, origin_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (GridLineSweepTest_Locals *)XBOX_PTR(frame);
	terrain_2 = terrain;
	mesh_ray_2 = mesh_ray;
	ray_flags_3 = ray_flags;
	ray_hit_3 = ray_hit;
	ray = grid_ray;
	origin = Ray_origin(ray)[2];
	origin_2 = Ray_origin(ray)[0];
	local->at_24[1].f = Ray_origin(ray)[1];
	local->at_30[1] = Ray_direction(ray)[1];
	local->at_24[2].f = origin;
	direction = Ray_direction(ray)[2];
	local->at_24[0].f = origin_2;
	direction_2 = Ray_direction(ray)[0];
	local->at_30[2] = direction;
	local->at_30[0] = direction_2;
	box = terrain + 0x26504u;
	local->length.f = Ray_length(ray);
	RayClipToBox(frame + 0x24u, box);
	stack_4C = local->at_24[0].u;
	stack_48 = local->at_24[1].u;
	stack = local->at_24[2].u;
	stack_60 = local->length.u;
	direction_ptr = frame + 0x30u;
	origin_ptr = frame + 0x24u;
	end_ptr = frame;
	t1 = x87_round((double)Vector3_z(direction_ptr) * x87_float(stack_60));
	t2 = x87_round(x87_round((double)Vector3_x(direction_ptr) * x87_float(stack_60)) + (double)Vector3_x(origin_ptr));
	t3 = x87_round(x87_round((double)Vector3_y(direction_ptr) * x87_float(stack_60)) + (double)Vector3_y(origin_ptr));
	Vector3_z(end_ptr) = (float)x87_round(t1 + (double)Vector3_z(origin_ptr));
	Vector3_x(end_ptr) = (float)t2;
	Vector3_y(end_ptr) = (float)t3;
	stack_74 = (float)(double)(int32_t)x87_ftol(x87_float(stack_4C));
	stack_78 = (float)(double)(int32_t)x87_ftol(x87_float(stack));
	f0 = x87_round((double)(int32_t)x87_ftol((double)local->at_0[0]) - stack_74);
	stack_68 = 0xBF800000u;
	f1 = x87_round((double)(int32_t)x87_ftol((double)local->at_0[2]) - stack_78);
	stack_64 = (float)f1;
	if (!(f0 < 0.0f))
		stack_68 = 0x3F800000u;
	stack_70 = 0xBF800000u;
	if (!(f1 < 0.0f))
		stack_70 = 0x3F800000u;
	if (f0 < 0.0f)
		f0 = -f0;
	t4 = stack_64;
	step_count = x87_ftol(f0);
	f0 = stack_64;
	if (t4 < 0.0f)
		f0 = -f0;
	step_count = x87_ftol(f0) + step_count + 1u;
	stack_60 = step_count;
	stack_64 = (float)x87_round(sqrt(x87_round(x87_round((double)local->at_30[2] * (double)local->at_30[2]) + x87_round((double)local->at_30[0] * (double)local->at_30[0]))));
	if (!(fabs((double)local->at_30[0]) > 0.0001f))
		f0 = 3.4028235e+38f;
	else
		f0 = x87_round(stack_64 / (double)local->at_30[0]);
	if (!(fabs((double)local->at_30[2]) > 0.0001f))
		f1 = 3.4028235e+38f;
	else
		f1 = x87_round(stack_64 / (double)local->at_30[2]);
	if (!((double)local->at_0[0] < x87_float(stack_4C)))
		f2 = x87_round(x87_float(stack_68) + stack_74);
	else
		f2 = stack_74;
	stack_64 = (float)x87_round(x87_round(f2 - x87_float(stack_4C)) * f0);
	if (!((double)local->at_0[2] < x87_float(stack)))
		f2 = x87_round(x87_float(stack_70) + stack_78);
	else
		f2 = stack_78;
	stack_6C = (float)x87_round(x87_round(f2 - x87_float(stack)) * f1);
	t5 = f1;
	stack_50 = (float)x87_round(f0 * x87_float(stack_68));
	stack_54 = (float)x87_round(t5 * x87_float(stack_70));
	if (!((double)local->at_0[1] < x87_float(stack_48)))
		f0 = x87_float(stack_48);
	else
		f0 = (double)local->at_0[1];
	local->at_10 = 0u;
	stack_58 = (float)x87_round(f0 - 0.0001f);
	if (step_count == 0u)
	{
		g_esp = g_esp + 0x40u;
		return 0u;
	}
	for (;;)
	{
		stack_60 = stack_60 - 1u;
		cell_row = x87_ftol(stack_78);
		vc_terrain = terrain_2;
		cell_column = x87_ftol(stack_74);
		eax = cell_row;
		eax = TerrainCellMaxHeight(eax, vc_terrain, cell_column);
		f0 = (double)(int32_t)eax;
		if (stack_58 < f0)
		{
			local->at_14[1] = (float)x87_round(stack_74 + 1.0);
			local->at_C = stack_74;
			local->at_14[2] = (float)f0;
			local->at_14[0] = stack_78;
			local->at_14[3] = (float)x87_round(stack_78 + 1.0);
			hit = RayIntersectsBox(ray, frame + 0xCu);
			if (hit != 0u)
			{
				mesh_hit = TerrainCellMeshRayTest(vc_terrain, mesh_ray_2, cell_column, cell_row, ray_flags_3, ray_hit_3);
				if (mesh_hit != 0u)
					break;
			}
		}
		if (!(stack_6C < stack_64))
		{
			stack_74 = (float)x87_round(x87_float(stack_68) + stack_74);
			stack_64 = (float)x87_round((double)stack_64 + stack_50);
		}
		else
		{
			stack_78 = (float)x87_round(x87_float(stack_70) + stack_78);
			stack_6C = (float)x87_round((double)stack_6C + stack_54);
		}
		if (stack_60 == 0u)
		{
			g_esp = g_esp + 0x40u;
			return 0u;
		}
	}
	g_esp = g_esp + 0x40u;
	return 1u;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	float length;
	float at_34[7];
} CachedObjectLineSweepTest_Locals;

/* Resolves the object from its handle through vcObjectCacheHandle/vcClassByType/vcObjectCacheData,
   builds the direction vectors between it and the other object using the constants at 0x1BA31C, then
   calls GridLineSweepTest and, on a hit, copies the resulting vector fields into the object at offsets
   +0x10 to +0x28. */
uint32_t CachedObjectLineSweepTest(uint32_t handle, uint32_t ray, uint32_t ray_flags, uint32_t ray_hit)
{
	CachedObjectLineSweepTest_Locals *local = NULL;
	uint32_t direction = 0, end_ptr = 0, frame = 0, ignored = 0, local_origin_ptr = 0, ray_2 = 0, ray_4 = 0, ray_5 = 0, ray_flags_2 = 0, scene_hit_query = 0, terrain_origin_ptr = 0, vc_class = 0, vc_terrain = 0, vc_terrain_handle = 0, vector_out = 0;
	uint32_t ray_hit_3 = 0, ray_6 = 0;
	float length_2 = 0;
	float hit_normal = 0, hit_normal_2 = 0, hit_point = 0, hit_point_2 = 0;
	double length = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	local = (CachedObjectLineSweepTest_Locals *)XBOX_PTR(frame);
	ray_6 = ray;
	ray_hit_3 = ray_hit;
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vc_class = vcClassByType(vc_terrain_handle >> 16);
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_terrain;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	ray_2 = ray;
	scene_hit_query = RayIntersectsBox(ray_2, vc_terrain + 0x78u);
	if (scene_hit_query != 0u)
	{
		ray_4 = ray_6;
		terrain_origin_ptr = vc_terrain + 0x264F8u;
		vector_out = frame + 0x18u;
		t1 = x87_round(x87_round((double)Ray_origin(ray_4)[1] - (double)Vector3_y(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(1));
		t2 = x87_round(x87_round((double)Ray_origin(ray_4)[2] - (double)Vector3_z(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(2));
		Vector3_x(vector_out) = (float)x87_round(x87_round((double)Ray_origin(ray_4)[0] - (double)Vector3_x(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(0));
		Vector3_z(vector_out) = (float)t2;
		Vector3_y(vector_out) = (float)t1;
		length_2 = Ray_length(ray_2);
		direction = ray_2 + 0xCu;
		ray_5 = ray_6;
		vector_out = frame;
		t3 = x87_round(x87_round((double)Vector3_x(direction) * length_2) + (double)Ray_origin(ray_5)[0]);
		t4 = x87_round(x87_round((double)Vector3_y(direction) * length_2) + (double)Ray_origin(ray_5)[1]);
		Vector3_z(vector_out) = (float)x87_round(x87_round((double)Vector3_z(direction) * length_2) + (double)Ray_origin(ray_5)[2]);
		Vector3_x(vector_out) = (float)t3;
		Vector3_y(vector_out) = (float)t4;
		end_ptr = frame;
		terrain_origin_ptr = vc_terrain + 0x264F8u;
		vector_out = frame + 0xCu;
		t5 = x87_round(x87_round((double)Vector3_y(end_ptr) - (double)Vector3_y(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(1));
		t6 = x87_round(x87_round((double)Vector3_z(end_ptr) - (double)Vector3_z(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(2));
		Vector3_x(vector_out) = (float)x87_round(x87_round((double)Vector3_x(end_ptr) - (double)Vector3_x(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(0));
		Vector3_z(vector_out) = (float)t6;
		Vector3_y(vector_out) = (float)t5;
		end_ptr = frame + 0xCu;
		local_origin_ptr = frame + 0x18u;
		vector_out = frame + 0x24u;
		y = x87_round((double)Vector3_y(end_ptr) - (double)Vector3_y(local_origin_ptr));
		t7 = x87_round((double)Vector3_z(end_ptr) - (double)Vector3_z(local_origin_ptr));
		Vector3_x(vector_out) = (float)x87_round((double)Vector3_x(end_ptr) - (double)Vector3_x(local_origin_ptr));
		Vector3_y(vector_out) = (float)y;
		Vector3_z(vector_out) = (float)t7;
		VectorNormalize(frame + 0x24u, &ignored, &length);
		local->length = (float)length;
		ray_flags_2 = ray_flags;
		scene_hit_query = GridLineSweepTest(vc_terrain, ray_2, frame + 0x18u, ray_flags_2, frame + 0x34u);
		if (scene_hit_query != 0u)
		{
			scene_hit_query = ray_hit_3;
			hit_point = local->at_34[1];
			SceneHitQuery_hit_distance(scene_hit_query) = local->at_34[0];
			hit_point_2 = local->at_34[2];
			SceneHitQuery_hit_point(scene_hit_query)[0] = hit_point;
			hit_point = local->at_34[3];
			SceneHitQuery_hit_point(scene_hit_query)[1] = hit_point_2;
			hit_normal = local->at_34[4];
			SceneHitQuery_hit_point(scene_hit_query)[2] = hit_point;
			hit_normal_2 = local->at_34[5];
			SceneHitQuery_hit_normal(scene_hit_query)[0] = hit_normal;
			hit_normal = local->at_34[6];
			SceneHitQuery_hit_object(scene_hit_query) = vc_terrain_handle;
			SceneHitQuery_hit_normal(scene_hit_query)[1] = hit_normal_2;
			SceneHitQuery_hit_normal(scene_hit_query)[2] = hit_normal;
		}
	}
	g_esp = g_esp + 0x60u;
	return scene_hit_query;
}

typedef volatile struct
{
	float at_0[3];
	float at_C;
	uint8_t gap_10[4];
	float at_14;
	uint32_t at_18;
	float at_1C;
	float at_20[6];
	union { uint32_t u; float f; } at_38;
	uint32_t at_3C;
	float at_40[3];
	float at_4C[3];
	uint32_t at_58;
	float at_5C[2];
	uint32_t at_64;
	float at_68[3];
	float at_74[2];
	uint32_t at_7C;
	float at_80[3];
} HeightmapSweepFindClosestHit_Locals;

/* Resolves the object's heightmap, collects heightmap cells within the swept sphere's bounds, emits
   their triangles through BoxBuildFromThreePoints, and calls SphereSweepAgainstTriangles. */
uint32_t HeightmapSweepFindClosestHit(uint32_t handle, uint32_t trace)
{
	HeightmapSweepFindClosestHit_Locals *local = NULL;
	uint32_t column = 0, corner_ptr = 0, ebp = 0, end_ptr = 0, first_column = 0, first_row = 0, frame = 0, grid_origin_ptr = 0, grid_ptr = 0, height_byte = 0, height_byte_2 = 0, last_column = 0, last_row = 0, max_column = 0, max_row = 0, movement = 0, next_row = 0, object_handle = 0, origin_ptr = 0, origin_ptr_2 = 0, origin_ptr_3 = 0, point_ptr = 0, row = 0, scene_sweep = 0, scene_sweep_2 = 0, scene_sweep_3 = 0, skip_object = 0, triangle_ptr = 0, vc_terrain = 0, vc_terrain_handle = 0, world_ptr = 0;
	uint32_t last_row_2 = 0, stack_C4 = 0, stack_D4 = 0, stack_D8 = 0, trace_2 = 0, handle_2 = 0;
	float stack_D0 = 0;
	float position = 0, position_3 = 0;
	double f0 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0;

	g_esp = g_esp - 0xBCu;
	frame = g_esp;
	local = (HeightmapSweepFindClosestHit_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	trace_2 = trace;
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	scene_sweep = trace;
	stack_D4 = SceneSweep_radius_BITS(scene_sweep);
	position = SceneSweep_position(scene_sweep)[1];
	local->at_20[3] = SceneSweep_position(scene_sweep)[0];
	position_3 = SceneSweep_position(scene_sweep)[2];
	local->at_20[4] = position;
	local->at_58 = HeightmapSweepTriangles_VA;
	local->at_20[5] = position_3;
	scene_sweep_2 = trace;
	movement = scene_sweep + 0x10u;
	end_ptr = frame + 0x20u;
	y = x87_round((double)SceneSweep_position(scene_sweep_2)[1] + (double)Vector3_y(movement));
	t1 = x87_round((double)SceneSweep_position(scene_sweep_2)[2] + (double)Vector3_z(movement));
	Vector3_x(end_ptr) = (float)x87_round((double)SceneSweep_position(scene_sweep_2)[0] + (double)Vector3_x(movement));
	Vector3_y(end_ptr) = (float)y;
	Vector3_z(end_ptr) = (float)t1;
	if (!((double)local->at_20[3] < (double)local->at_20[0]))
		f0 = (double)local->at_20[0];
	else
		f0 = (double)local->at_20[3];
	local->at_40[0] = (float)x87_round(f0 - x87_float(stack_D4));
	if (!((double)local->at_20[4] < (double)local->at_20[1]))
		f0 = (double)local->at_20[1];
	else
		f0 = (double)local->at_20[4];
	local->at_40[1] = (float)x87_round(f0 - x87_float(stack_D4));
	if (!((double)local->at_20[5] < (double)local->at_20[2]))
		f0 = (double)local->at_20[2];
	else
		f0 = (double)local->at_20[5];
	local->at_40[2] = (float)x87_round(f0 - x87_float(stack_D4));
	if (!((double)local->at_20[3] > (double)local->at_20[0]))
		f0 = (double)local->at_20[0];
	else
		f0 = (double)local->at_20[3];
	local->at_4C[0] = (float)x87_round(f0 + x87_float(stack_D4));
	if (!((double)local->at_20[4] > (double)local->at_20[1]))
		f0 = (double)local->at_20[1];
	else
		f0 = (double)local->at_20[4];
	local->at_4C[1] = (float)x87_round(f0 + x87_float(stack_D4));
	if (!((double)local->at_20[5] > (double)local->at_20[2]))
		f0 = (double)local->at_20[2];
	else
		f0 = (double)local->at_20[5];
	origin_ptr_2 = vc_terrain + 0x264F8u;
	local->at_4C[2] = (float)x87_round(f0 + x87_float(stack_D4));
	corner_ptr = frame + 0x40u;
	origin_ptr = origin_ptr_2;
	grid_ptr = frame;
	t2 = x87_round(x87_round((double)Vector3_y(corner_ptr) - (double)Vector3_y(origin_ptr)) * (double)TerrainGridWorldToCell(1));
	t3 = x87_round(x87_round((double)Vector3_z(corner_ptr) - (double)Vector3_z(origin_ptr)) * (double)TerrainGridWorldToCell(2));
	Vector3_x(grid_ptr) = (float)x87_round(x87_round((double)Vector3_x(corner_ptr) - (double)Vector3_x(origin_ptr)) * (double)TerrainGridWorldToCell(0));
	Vector3_z(grid_ptr) = (float)t3;
	Vector3_y(grid_ptr) = (float)t2;
	corner_ptr = frame + 0x4Cu;
	origin_ptr = origin_ptr_2;
	grid_ptr = frame + 0xCu;
	t4 = x87_round(x87_round((double)Vector3_y(corner_ptr) - (double)Vector3_y(origin_ptr)) * (double)TerrainGridWorldToCell(1));
	t5 = x87_round(x87_round((double)Vector3_z(corner_ptr) - (double)Vector3_z(origin_ptr)) * (double)TerrainGridWorldToCell(2));
	Vector3_x(grid_ptr) = (float)x87_round(x87_round((double)Vector3_x(corner_ptr) - (double)Vector3_x(origin_ptr)) * (double)TerrainGridWorldToCell(0));
	Vector3_z(grid_ptr) = (float)t5;
	Vector3_y(grid_ptr) = (float)t4;
	first_column = x87_ftol((double)local->at_0[0]);
	local->at_18 = first_column;
	if ((int32_t)first_column >= 0)
	{
		max_column = vcTerrain_grid_width(vc_terrain) - 1u;
		if ((int32_t)max_column < (int32_t)first_column)
			local->at_18 = max_column;
	}
	else
		local->at_18 = 0u;
	first_row = x87_ftol((double)local->at_0[2]);
	if ((int32_t)first_row >= 0)
	{
		max_row = vcTerrain_grid_height(vc_terrain) - 1u;
		if ((int32_t)max_row < (int32_t)first_row)
			first_row = max_row;
	}
	else
		first_row = 0u;
	last_column = x87_ftol(x87_round((double)local->at_C + 1.0));
	ebp = 0u;
	stack_D4 = last_column;
	if ((int32_t)last_column >= 0)
	{
		max_column = vcTerrain_grid_width(vc_terrain) - 1u;
		if ((int32_t)max_column < (int32_t)last_column)
		{
			stack_D4 = max_column;
			last_column = stack_D4;
		}
	}
	else
	{
		stack_D4 = ebp;
		last_column = stack_D4;
	}
	last_row = x87_ftol(x87_round((double)local->at_14 + 1.0));
	last_row_2 = last_row;
	if ((int32_t)ebp <= (int32_t)last_row)
	{
		max_row = vcTerrain_grid_height(vc_terrain) - 1u;
		if ((int32_t)max_row < (int32_t)last_row)
		{
			last_row_2 = max_row;
			last_row = last_row_2;
		}
	}
	else
	{
		last_row_2 = ebp;
		last_row = last_row_2;
	}
	f0 = x87_round((double)local->at_0[1] - 0.1f);
	row = first_row;
	stack_C4 = ebp;
	local->at_3C = row;
	local->at_1C = (float)f0;
	if ((int32_t)last_row <= (int32_t)first_row)
	{
		scene_sweep_3 = trace_2;
		object_handle = handle_2;
		SphereSweepAgainstTriangles(stack_C4, HeightmapSweepTriangles_VA, ebp, ebp, object_handle, scene_sweep_3, scene_sweep_3);
		skip_object = SceneSweep_skip_object(scene_sweep_3);
		if (skip_object == object_handle)
		{
			SceneSweep_skip_face(scene_sweep_3) = -1;
			SceneSweep_skip_object(scene_sweep_3) = ebp;
		}
		g_esp = g_esp + 0xBCu;
		return skip_object;
	}
	do
	{
		column = local->at_18;
		if ((int32_t)column < (int32_t)last_column)
		{
			f0 = (double)(int32_t)local->at_3C;
			local->at_38.f = (float)f0;
			stack_D0 = (float)x87_round(f0 + 1.0);
			do
			{
				f0 = (double)(int32_t)column;
				local->at_5C[0] = (float)f0;
				height_byte_2 = MEM8(shl32(row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + column + row + vc_terrain + 0xE8u);
				local->at_64 = local->at_38.u;
				next_row = row + 1u;
				local->at_5C[1] = (float)(double)(int32_t)height_byte_2;
				local->at_68[0] = (float)f0;
				stack_D8 = MEM8(shl32(next_row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + next_row + column + vc_terrain + 0xE8u);
				local->at_68[2] = stack_D0;
				local->at_68[1] = (float)(double)(int32_t)stack_D8;
				f0 = x87_round(f0 + 1.0);
				local->at_74[0] = (float)f0;
				stack_D8 = MEM8(shl32(row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + column + row + vc_terrain + 0xE9u);
				local->at_7C = local->at_38.u;
				local->at_74[1] = (float)(double)(int32_t)stack_D8;
				local->at_80[0] = (float)f0;
				height_byte = MEM8(shl32(next_row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + next_row + column + vc_terrain + 0xE9u);
				local->at_80[2] = stack_D0;
				local->at_80[1] = (float)(double)(int32_t)height_byte;
				if ((double)local->at_5C[1] >= (double)local->at_1C || (double)local->at_68[1] >= (double)local->at_1C || (double)local->at_74[1] >= (double)local->at_1C || (double)local->at_80[1] >= (double)local->at_1C)
				{
					origin_ptr_3 = vc_terrain + 0x264F8u;
					point_ptr = frame + 0x5Cu;
					grid_origin_ptr = origin_ptr_3;
					world_ptr = frame + 0x8Cu;
					t6 = x87_round(x87_round((double)Vector3_y(point_ptr) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(grid_origin_ptr));
					t7 = x87_round(x87_round((double)Vector3_z(point_ptr) * (double)TerrainGridCellSize(2)) + (double)Vector3_z(grid_origin_ptr));
					Vector3_x(world_ptr) = (float)x87_round(x87_round((double)Vector3_x(point_ptr) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(grid_origin_ptr));
					Vector3_z(world_ptr) = (float)t7;
					Vector3_y(world_ptr) = (float)t6;
					point_ptr = frame + 0x68u;
					grid_origin_ptr = origin_ptr_3;
					world_ptr = frame + 0x98u;
					t8 = x87_round(x87_round((double)Vector3_y(point_ptr) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(grid_origin_ptr));
					t9 = x87_round(x87_round((double)Vector3_z(point_ptr) * (double)TerrainGridCellSize(2)) + (double)Vector3_z(grid_origin_ptr));
					Vector3_x(world_ptr) = (float)x87_round(x87_round((double)Vector3_x(point_ptr) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(grid_origin_ptr));
					Vector3_z(world_ptr) = (float)t9;
					Vector3_y(world_ptr) = (float)t8;
					point_ptr = frame + 0x74u;
					grid_origin_ptr = origin_ptr_3;
					world_ptr = frame + 0xA4u;
					t10 = x87_round(x87_round((double)Vector3_y(point_ptr) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(grid_origin_ptr));
					t11 = x87_round(x87_round((double)Vector3_z(point_ptr) * (double)TerrainGridCellSize(2)) + (double)Vector3_z(grid_origin_ptr));
					Vector3_x(world_ptr) = (float)x87_round(x87_round((double)Vector3_x(point_ptr) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(grid_origin_ptr));
					Vector3_z(world_ptr) = (float)t11;
					Vector3_y(world_ptr) = (float)t10;
					point_ptr = frame + 0x80u;
					grid_origin_ptr = origin_ptr_3;
					world_ptr = frame + 0xB0u;
					t12 = x87_round(x87_round((double)Vector3_y(point_ptr) * (double)TerrainGridCellSize(1)) + (double)Vector3_y(grid_origin_ptr));
					t13 = x87_round(x87_round((double)Vector3_z(point_ptr) * (double)TerrainGridCellSize(2)) + (double)Vector3_z(grid_origin_ptr));
					Vector3_x(world_ptr) = (float)x87_round(x87_round((double)Vector3_x(point_ptr) * (double)TerrainGridCellSize(0)) + (double)Vector3_x(grid_origin_ptr));
					Vector3_z(world_ptr) = (float)t13;
					Vector3_y(world_ptr) = (float)t12;
					triangle_ptr = local->at_58;
					BoxBuildFromThreePoints(triangle_ptr, frame + 0x8Cu, frame + 0x98u, frame + 0xA4u);
					triangle_ptr += 0x94u;
					BoxBuildFromThreePoints(triangle_ptr, frame + 0x98u, frame + 0xB0u, frame + 0xA4u);
					row = local->at_3C;
					local->at_58 = triangle_ptr + 0x94u;
					last_column = stack_D4;
					stack_C4 = stack_C4 + 2u;
				}
				column++;
			} while ((int32_t)column < (int32_t)last_column);
			last_row = last_row_2;
		}
		row++;
		local->at_3C = row;
	} while ((int32_t)row < (int32_t)last_row);
	ebp = 0u;
	scene_sweep_3 = trace_2;
	object_handle = handle_2;
	SphereSweepAgainstTriangles(stack_C4, HeightmapSweepTriangles_VA, ebp, ebp, object_handle, scene_sweep_3, scene_sweep_3);
	skip_object = SceneSweep_skip_object(scene_sweep_3);
	if (skip_object == object_handle)
	{
		SceneSweep_skip_face(scene_sweep_3) = -1;
		SceneSweep_skip_object(scene_sweep_3) = ebp;
	}
	g_esp = g_esp + 0xBCu;
	return skip_object;
}

/* Bins the terrain cell entries at 0x26528 by type into the per-type pointer/count arrays at
   0x2A628/0x2A728, then for each of the 64 types walks the list at 0x2A528 and creates an object via
   ArrayAppendSlot (vtable 0x1359B0, cell coordinates in +0x48, type 0x31 in +0x4C), finishing with
   DecalMgrBuildVisibleList on the handle at 0x2A7AC. */
uint32_t TerrainBuildRenderObjects(uint32_t handle, uint32_t view)
{
	uint32_t cached_data = 0, cached_handle = 0, cell = 0, cell_ptr = 0, count_ptr = 0, decal_result = 0, draw_record = 0, entries_left = 0, i = 0, j = 0, list_index = 0, mesh_data = 0, mesh_entry_ptr = 0, mesh_handle = 0, sort_handle = 0, tile = 0, tile_count = 0, tile_ptr = 0, vc_class = 0, vc_class_2 = 0, vc_terrain = 0, vc_terrain_handle = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, view_2 = 0, handle_2 = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	view_2 = view;
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	TerrainBuildRenderTree(vc_terrain, view);
	tile_count = vcTerrain_tiles_across(vc_terrain);
	tile_count = tile_count * tile_count;
	x86_rep_stos32(vc_terrain + 0x2A728u, 0u, 0x20u);
	tile = 0u;
	stack = tile_count;
	stack_8 = 0u;
	if ((int32_t)tile_count > 0)
	{
		tile_ptr = vc_terrain + 0x26528u;
		stack_C = tile_ptr;
		do
		{
			if (vcTerrain_tile_planes(vc_terrain)[(int32_t)tile] != 0u)
			{
				cell = vcTerrainTileCells_first_cell(tile_ptr);
				entries_left = vcTerrainTileCells_count(tile_ptr);
				cell_ptr = (cell << 4) + vcTerrain_cells(vc_terrain);
				if (entries_left != 0u)
				{
					mesh_entry_ptr = cell_ptr + 0xCu;
					do
					{
						list_index = MEM32(mesh_entry_ptr);
						MEM16(vcTerrain_index_lists(vc_terrain)[(int32_t)list_index] + vcTerrain_index_list_sizes(vc_terrain)[(int32_t)list_index] * 2u) = cell;
						vcTerrain_index_list_sizes(vc_terrain)[(int32_t)list_index]++;
						cell++;
						t1 = entries_left;
						entries_left = t1 - 1u;
						mesh_entry_ptr += 0x10u;
					} while (t1 != 1u);
					tile = stack_8;
					tile_count = stack;
					tile_ptr = stack_C;
				}
			}
			tile_ptr += 4u;
			tile++;
			stack_8 = tile;
			stack_C = tile_ptr;
		} while ((int32_t)tile < (int32_t)tile_count);
	}
	cached_handle = vcObjectCacheHandle;
	cached_data = vcObjectCacheData;
	stack_8 = vc_terrain + 0x2A528u;
	count_ptr = vc_terrain + 0x2A728u;
	i = 0u;
	stack = count_ptr;
	do
	{
		j = 0u;
		if (MEM16(count_ptr) != 0u)
		{
			mesh_handle = MEM32(stack_8);
			if (mesh_handle != cached_handle)
			{
				if (mesh_handle == j || (mesh_handle & ~0xFFFFFFu) != 0u)
					stack_10 = j;
				else
				{
					cached_handle = mesh_handle;
					vc_class_2 = vcClassByType(mesh_handle >> 16);
					vcObjectCacheHandle = cached_handle;
					cached_data = MEM32((mesh_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class_2));
					vcObjectCacheData = cached_data;
					stack_10 = cached_data;
				}
			}
			else
				stack_10 = cached_data;
			mesh_data = stack_10;
			if ((int32_t)j < (int32_t)MEM32(mesh_data + 4u))
			{
				stack_C = mesh_data + 0xCu;
				do
				{
					sort_handle = MEM32(stack_C);
					if (sort_handle == cached_handle)
					{
						if (cached_data != 0u)
						{
							draw_record = ArrayAppendSlot(cached_handle, view_2, 1u);
							DrawRecord_object(draw_record) = handle_2;
							DrawRecord_draw(draw_record) = TerrainDrawCellObjects_VA;
							DrawRecord_part(draw_record) = ((uint32_t)(uint16_t)j << 16) | (uint16_t)i;
							DrawRecord_sort_order(draw_record) = 0x31;
							DrawRecord_sort_handle(draw_record) = sort_handle;
							DrawRecord_depth(draw_record) = 0.0f;
							cached_handle = vcObjectCacheHandle;
							cached_data = vcObjectCacheData;
						}
					}
					else if (sort_handle != 0u && (sort_handle & ~0xFFFFFFu) == 0u)
					{
						vc_class = vcClassByType(sort_handle >> 16);
						cached_handle = sort_handle;
						vcObjectCacheHandle = cached_handle;
						cached_data = MEM32((sort_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
						vcObjectCacheData = cached_data;
						if (cached_data != 0u)
						{
							draw_record = ArrayAppendSlot(cached_handle, view_2, 1u);
							DrawRecord_object(draw_record) = handle_2;
							DrawRecord_draw(draw_record) = TerrainDrawCellObjects_VA;
							DrawRecord_part(draw_record) = ((uint32_t)(uint16_t)j << 16) | (uint16_t)i;
							DrawRecord_sort_order(draw_record) = 0x31;
							DrawRecord_sort_handle(draw_record) = sort_handle;
							DrawRecord_depth(draw_record) = 0.0f;
							cached_handle = vcObjectCacheHandle;
							cached_data = vcObjectCacheData;
						}
					}
					stack_C = stack_C + 0x24u;
					j++;
				} while ((int32_t)j < (int32_t)MEM32(stack_10 + 4u));
			}
		}
		count_ptr = stack + 2u;
		i++;
		stack = count_ptr;
		stack_8 = stack_8 + 4u;
	} while ((int32_t)i < 0x40);
	decal_result = DecalMgrBuildVisibleList(vcTerrain_decal_manager(vc_terrain));
	return decal_result;
}

/* Resolves the object handle and returns the byte of the grid array at 0xE8 for cell (arg1, arg2),
   addressed as arg2 * (2^(field 0xD4) + 1) + arg1. */
uint32_t TerrainGetCellValue(uint32_t handle, uint32_t column, uint32_t row)
{
	uint32_t cell_height = 0, vc_terrain = 0, vc_terrain_handle = 0;

	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	cell_height = (vc_terrain & ~0xFFu) | MEM8(shl32(row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + vc_terrain + column + row + 0xE8u);
	return cell_height;
}

/* Sets the terrain object count at 0xE4 to arg1, releasing the handles in the array at 0x263E8 from
   index arg1 to the old count via vcObjectRelease and then calling vcObjectMarkChanged. */
uint32_t TerrainSetObjectCount(uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, i = 0, mark_result = 0, object_slot = 0, terrain_handle = 0, vc_class = 0, vc_terrain = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	terrain_handle = handle;
	if (terrain_handle != vcObjectCacheHandle)
	{
		if (terrain_handle == 0u || (terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vc_class = vcClassByType(terrain_handle >> 16);
			vcObjectCacheHandle = terrain_handle;
			vc_terrain = MEM32((terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_terrain;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	count_2 = count;
	if (vcTerrain_object_count(vc_terrain) <= (int32_t)count_2)
	{
		vcTerrain_object_count(vc_terrain) = count_2;
		x86_call(vcObjectMarkChanged_entry, 0x00124FEFu, 1, terrain_handle);
		mark_result = g_eax;
		return mark_result;
	}
	i = count_2;
	object_slot = vc_terrain + count_2 * 4u + 0x263E8u;
	do
	{
		vcObjectRelease(MEM32(object_slot));
		i++;
		object_slot += 4u;
	} while ((int32_t)i < vcTerrain_object_count(vc_terrain));
	terrain_handle = handle_2;
	vcTerrain_object_count(vc_terrain) = count_2;
	x86_call(vcObjectMarkChanged_entry, 0x00124FEFu, 1, terrain_handle);
	mark_result = g_eax;
	return mark_result;
}

/* Sets the terrain grid dimensions 0xC0/0xC4 (and the derived 0xC8/0xCC/0xD0/0xD4/0xD8/0xDC), calls
   TerrainGridCellInitWorldCorners twice for the two rects, clears the cell and object arrays, and calls
   SceneObjectInsertBoundsAndHitBounds. */
void TerrainInitGrid(uint32_t handle, uint32_t columns, uint32_t rows)
{
	uint32_t columns_2 = 0, columns_read = 0, edi = 0, grid_width = 0, ignored = 0, ignored_2 = 0, max_x = 0, max_z = 0, rows_2 = 0, tile_depth = 0, tiles_across = 0, tiles_across_2 = 0, vc_terrain = 0, vc_terrain_2 = 0, vc_terrain_handle = 0, width_log2 = 0;
	uint32_t stack_1FFFFC = 0;

	vc_terrain_handle = handle;
	edi = 0u;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == edi || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
			vc_terrain_2 = vc_terrain;
		}
	}
	else
		vc_terrain_2 = vcObjectCacheData;
	columns_2 = columns;
	rows_2 = rows;
	if (columns_2 != rows_2)
		return;
	if (((columns_2 - 1u) & (columns_2 - 2u)) != 0u || ((rows_2 - 1u) & (rows_2 - 2u)) != 0u || (int32_t)columns_2 > 0x101 || (int32_t)rows_2 > 0x101)
		return;
	vcTerrain_grid_height(vc_terrain_2) = rows_2;
	vcTerrain_grid_width(vc_terrain_2) = columns_2;
	vcTerrain_tiles_across(vc_terrain_2) = (int32_t)columns_2 >> 2;
	width_log2 = IntegerLog2(columns_2);
	tiles_across_2 = vcTerrain_tiles_across(vc_terrain_2);
	vcTerrain_width_log2(vc_terrain_2) = width_log2;
	tile_depth = IntegerLog2(tiles_across_2);
	grid_width = vcTerrain_grid_width(vc_terrain_2);
	vcTerrain_tile_depth(vc_terrain_2) = tile_depth;
	vcTerrain_height_levels(vc_terrain_2) = tile_depth + 1u;
	tiles_across = vcTerrain_tiles_across(vc_terrain_2);
	vcTerrain_half_width(vc_terrain_2) = (int32_t)grid_width >> 1;
	max_z = vcTerrain_grid_height(vc_terrain_2) - 1u;
	max_x = grid_width - 1u;
	MEM32(vc_terrain_2 + 0xD0u) = (int32_t)tiles_across >> 1;
	TerrainGridCellInitWorldCorners(vc_terrain_2, vc_terrain_2 + 0x60u, edi, edi, max_x, max_z);
	TerrainGridCellInitWorldCorners(vc_terrain_2, vc_terrain_2 + 0x78u, edi, edi, vcTerrain_grid_width(vc_terrain_2) - 1u, vcTerrain_grid_height(vc_terrain_2) - 1u);
	columns_read = vcTerrain_grid_width(vc_terrain_2);
	stack_1FFFFC = vcTerrain_grid_height(vc_terrain_2) - 1u;
	MEM32(vc_terrain_2 + 0x26504u) = edi;
	MEM32(vc_terrain_2 + 0x26508u) = edi;
	MEM32(vc_terrain_2 + 0x2650Cu) = edi;
	MEM32(vc_terrain_2 + 0x26514u) = 0x437F0000u;
	MEMF(vc_terrain_2 + 0x26510u) = (float)(double)(int32_t)(columns_read - 1u);
	MEMF(vc_terrain_2 + 0x26518u) = (float)(double)(int32_t)stack_1FFFFC;
	x86_rep_stos32(vc_terrain_2 + 0xE8u, 0u, 0x4088u);
	x86_rep_stos32(vc_terrain_2 + 0x10308u, 0u, 0x4088u);
	x86_rep_stos32(vc_terrain_2 + 0x25FE8u, 0u, 0x100u);
	x86_rep_stos32(vc_terrain_2 + 0x20528u, 0u, 0x800u);
	x86_rep_stos32(vc_terrain_2 + 0x22528u, 0u, 0x400u);
	vcTerrain_cell_size(vc_terrain_2) = 8.0;
	x86_rep_stos32(vc_terrain_2 + 0x23528u, 0u, 0xAB0u);
	SceneObjectInsertBoundsAndHitBounds(vc_terrain_2, vc_terrain_2, vc_terrain_2 + 0x24u, &ignored, &ignored_2);
}

typedef volatile struct
{
	float at_0;
	uint8_t gap_4[4];
	float at_8;
	float at_C;
	uint8_t gap_10[4];
	float at_14;
} TerrainBoxCoversDrawnTile_Locals;

/* Converts the two world-space points of the box into the cached object's local grid coordinates (origin
   +0x264F8, scaled by the constants at 0x1BA31C/0x1BA320/0x1BA324) and returns 1 if any cell of the byte
   grid at +0x22528 (row stride 1<<[+0xD8]) between them is set, else 0 when the box is negative or
   outside the bounds at +0xC0/+0xC4. */
uint32_t TerrainBoxCoversDrawnTile(uint32_t handle, uint32_t box)
{
	TerrainBoxCoversDrawnTile_Locals *local = NULL;
	uint8_t tile_row_shift = 0;
	uint32_t box_max_ptr = 0, frame = 0, i = 0, level_box = 0, max_tile_column = 0, max_tile_row = 0, min_tile_row = 0, origin = 0, origin_ptr = 0, tile_column = 0, vc_terrain = 0, vc_terrain_2 = 0, vc_terrain_handle = 0, vector_out = 0;
	uint32_t stack_1FFFFC = 0;
	float stack = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (TerrainBoxCoversDrawnTile_Locals *)XBOX_PTR(frame);
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
			vc_terrain_2 = vc_terrain;
		}
	}
	else
		vc_terrain_2 = vcObjectCacheData;
	origin = vc_terrain_2 + 0x264F8u;
	level_box = box;
	origin_ptr = origin;
	vector_out = frame + 0xCu;
	t1 = x87_round(x87_round((double)LevelBox_min_y(level_box) - (double)Vector3_y(origin_ptr)) * (double)TerrainGridWorldToCell(1));
	t2 = x87_round(x87_round((double)LevelBox_min_z(level_box) - (double)Vector3_z(origin_ptr)) * (double)TerrainGridWorldToCell(2));
	Vector3_x(vector_out) = (float)x87_round(x87_round((double)LevelBox_min_x(level_box) - (double)Vector3_x(origin_ptr)) * (double)TerrainGridWorldToCell(0));
	Vector3_z(vector_out) = (float)t2;
	Vector3_y(vector_out) = (float)t1;
	box_max_ptr = box + 0xCu;
	origin_ptr = origin;
	vector_out = frame;
	t3 = x87_round(x87_round((double)Vector3_y(box_max_ptr) - (double)Vector3_y(origin_ptr)) * (double)TerrainGridWorldToCell(1));
	t4 = x87_round(x87_round((double)Vector3_z(box_max_ptr) - (double)Vector3_z(origin_ptr)) * (double)TerrainGridWorldToCell(2));
	Vector3_x(vector_out) = (float)x87_round(x87_round((double)Vector3_x(box_max_ptr) - (double)Vector3_x(origin_ptr)) * (double)TerrainGridWorldToCell(0));
	Vector3_z(vector_out) = (float)t4;
	Vector3_y(vector_out) = (float)t3;
	if (!((double)local->at_C < 0.0f) && !((double)local->at_14 < 0.0f))
	{
		stack_1FFFFC = float_to_bits((float)(double)(int32_t)vcTerrain_grid_width(vc_terrain_2));
		if (!((double)local->at_C > x87_float(stack_1FFFFC)))
		{
			stack = (float)(double)(int32_t)vcTerrain_grid_height(vc_terrain_2);
			if (!((double)local->at_14 > stack) && !((double)local->at_0 < 0.0f) && !((double)local->at_8 < 0.0f) && !((double)local->at_0 > x87_float(stack_1FFFFC)) && !((double)local->at_8 > stack))
			{
				min_tile_row = (int32_t)x87_ftol((double)local->at_14) >> 2;
				max_tile_column = (int32_t)x87_ftol((double)local->at_0) >> 2;
				stack_1FFFFC = max_tile_column;
				max_tile_row = (int32_t)x87_ftol((double)local->at_8) >> 2;
				tile_column = (int32_t)x87_ftol((double)local->at_C) >> 2;
				if ((int32_t)max_tile_column < (int32_t)tile_column)
				{
					g_esp = g_esp + 0x18u;
					return 0u;
				}
				for (;;)
				{
					i = min_tile_row;
					if ((int32_t)min_tile_row <= (int32_t)max_tile_row)
					{
						tile_row_shift = (uint8_t)vcTerrain_tile_depth(vc_terrain_2);
						do
						{
							if (MEM8(vc_terrain_2 + (shl32(i, (int)(tile_row_shift & 0x1Fu)) + tile_column) + 0x22528u) != 0u)
							{
								g_esp = g_esp + 0x18u;
								return 1u;
							}
							i++;
						} while ((int32_t)i <= (int32_t)max_tile_row);
						max_tile_column = stack_1FFFFC;
					}
					tile_column++;
					if ((int32_t)max_tile_column < (int32_t)tile_column)
					{
						g_esp = g_esp + 0x18u;
						return 0u;
					}
				}
			}
		}
	}
	g_esp = g_esp + 0x18u;
	return 0u;
}

typedef volatile struct
{
	float at_0;
	uint8_t gap_4[4];
	float at_8;
} TerrainGetHeightAtPoint_Locals;

/* Converts a world point into the cached object's local grid coordinates and returns -1.0 when it is
   negative or outside the bounds at +0xC0/+0xC4, otherwise calls TerrainGridSampleHeightAndNormal with
   it and passes its result back. */
void TerrainGetHeightAtPoint(uint32_t handle, uint32_t point, uint32_t normal, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_esi, double *p_height)
{
	TerrainGetHeightAtPoint_Locals *local = NULL;
	uint32_t eax = 0, fpu_status = 0, frame = 0, normal_2 = 0, point_2 = 0, scale_ptr = 0, terrain_origin_ptr = 0, vc_terrain = 0, vc_terrain_2 = 0, vc_terrain_handle = 0, vector_out = 0;
	uint32_t stack = 0;
	double f0 = 0, f0_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (TerrainGetHeightAtPoint_Locals *)XBOX_PTR(frame);
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
			vc_terrain_2 = vc_terrain;
		}
	}
	else
		vc_terrain_2 = vcObjectCacheData;
	stack = *p_ebx;
	point_2 = point;
	terrain_origin_ptr = vc_terrain_2 + 0x264F8u;
	scale_ptr = TerrainGridWorldToCell_VA;
	vector_out = frame;
	t1 = x87_round((double)Vector3_z(point_2) - (double)Vector3_z(terrain_origin_ptr));
	t2 = x87_round(x87_round((double)Vector3_x(point_2) - (double)Vector3_x(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(0));
	t3 = x87_round(x87_round((double)Vector3_y(point_2) - (double)Vector3_y(terrain_origin_ptr)) * (double)TerrainGridWorldToCell(1));
	t4 = x87_round(t1 * (double)TerrainGridWorldToCell(2));
	Vector3_x(vector_out) = (float)t2;
	Vector3_z(vector_out) = (float)t4;
	Vector3_y(vector_out) = (float)t3;
	f0 = (double)local->at_0;
	t5 = 0.0f;
	*p_ebx = stack;
	fpu_status = (vector_out & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
	if (!(f0 < t5))
	{
		f0 = (double)local->at_8;
		t6 = 0.0f;
		fpu_status = (fpu_status & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
		if (!(f0 < t6))
		{
			f0 = (double)(int32_t)vcTerrain_grid_width(vc_terrain_2);
			t7 = (double)local->at_0;
			fpu_status = (fpu_status & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
			if (!(f0 < t7))
			{
				f0 = (double)(int32_t)vcTerrain_grid_height(vc_terrain_2);
				t8 = (double)local->at_8;
				fpu_status = (fpu_status & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
				if (f0 < t8)
				{
					f0 = -1.0;
					g_esp = g_esp + 0xCu;
					*p_eax = fpu_status;
					*p_height = f0;
					return;
				}
				normal_2 = normal;
				stack = *p_esi;
				TerrainGridSampleHeightAndNormal(normal_2, scale_ptr, frame, vc_terrain_2, normal_2, &eax, p_ebx, &f0_2);
				*p_esi = stack;
				g_esp = g_esp + 0xCu;
				*p_eax = eax;
				*p_height = f0_2;
				return;
			}
		}
	}
	f0 = -1.0;
	g_esp = g_esp + 0xCu;
	*p_eax = fpu_status;
	*p_height = f0;
}

/* Converts a world point (arg1) into the cached object's local coordinates (origin +0x264F8, scaled by
   the constants at 0x1BA31C/0x1BA320/0x1BA324) and writes the three floats to arg2. */
void TerrainWorldToGrid(uint32_t handle, uint32_t point, uint32_t local_point, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t origin_ptr = 0, vc_terrain = 0, vc_terrain_handle = 0, vector3 = 0, vector3_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	vector3_2 = point;
	origin_ptr = vc_terrain + 0x264F8u;
	*p_edx = TerrainGridWorldToCell_VA;
	vector3 = local_point;
	t1 = x87_round((double)Vector3_z(vector3_2) - (double)Vector3_z(origin_ptr));
	t2 = x87_round(x87_round((double)Vector3_x(vector3_2) - (double)Vector3_x(origin_ptr)) * (double)TerrainGridWorldToCell(0));
	t3 = x87_round(x87_round((double)Vector3_y(vector3_2) - (double)Vector3_y(origin_ptr)) * (double)TerrainGridWorldToCell(1));
	t4 = x87_round(t1 * (double)TerrainGridWorldToCell(2));
	Vector3_x(vector3) = (float)t2;
	Vector3_z(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t3;
	*p_ecx = origin_ptr;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4[3];
} TerrainMeshWriteVertexColors_Locals;

/* Resolves the object handles gathered by SceneGraphCollectObjectsWithTransform into pointers with
   vcClassByType, writes their vertex colors into the terrain mesh with MeshWriteVertexColors, then
   releases each with vcObjectRelease. */
uint32_t TerrainMeshWriteVertexColors(uint32_t vc_terrain, uint32_t mesh_index)
{
	TerrainMeshWriteVertexColors_Locals *local = NULL;
	uint32_t box_ptr = 0, cached_data = 0, cached_handle = 0, found_count = 0, frame = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, mesh_handle = 0, mesh_index_2 = 0, object_handle = 0, object_ptr = 0, vc_class = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (TerrainMeshWriteVertexColors_Locals *)XBOX_PTR(frame);
	mesh_index_2 = mesh_index;
	mesh_handle = MEM32(vc_terrain + mesh_index_2 * 4u + 0x2A528u);
	if (mesh_handle == 0u)
	{
		g_esp = g_esp + 0x84u;
		return mesh_handle;
	}
	Matrix3x3Identity(frame + 0x60u, &ignored, &ignored_2);
	box_ptr = vc_terrain + 0x60u;
	local->at_4[0] = 0u;
	local->at_4[1] = 0u;
	local->at_4[2] = 0u;
	TerrainMeshBoundingSphereSetFromBox(frame + 0x10u, box_ptr);
	SceneGraphCollectObjectsWithTransform(frame + 0x60u, frame + 4u, box_ptr, frame + 0x10u, 8u, frame + 0x20u, 0u, 0u, 0u, 0u, 0u, 0u, 1u, frame, 0u);
	found_count = local->at_0;
	i_2 = 0u;
	if ((int32_t)found_count <= 0)
	{
		MeshWriteVertexColors(MEM32(vc_terrain + mesh_index_2 * 4u + 0x2A528u), frame + 0x40u, found_count);
		mesh_handle = local->at_0;
		i = 0u;
		if ((int32_t)mesh_handle > 0)
		{
			do
			{
				vcObjectRelease(MEM32(frame + 0x20u + i * 4u));
				mesh_handle = local->at_0;
				i++;
			} while ((int32_t)i < (int32_t)mesh_handle);
		}
		g_esp = g_esp + 0x84u;
		return mesh_handle;
	}
	cached_handle = vcObjectCacheHandle;
	cached_data = vcObjectCacheData;
	do
	{
		object_handle = MEM32(frame + 0x20u + i_2 * 4u);
		if (object_handle != cached_handle)
		{
			if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
				object_ptr = 0u;
			else
			{
				cached_handle = object_handle;
				vc_class = vcClassByType(object_handle >> 16);
				vcObjectCacheHandle = cached_handle;
				cached_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
				vcObjectCacheData = cached_data;
				object_ptr = cached_data;
			}
		}
		else
			object_ptr = cached_data;
		MEM32(frame + 0x40u + i_2 * 4u) = object_ptr;
		i_2++;
	} while ((int32_t)i_2 < (int32_t)found_count);
	MeshWriteVertexColors(MEM32(vc_terrain + mesh_index_2 * 4u + 0x2A528u), frame + 0x40u, found_count);
	mesh_handle = local->at_0;
	i = 0u;
	if ((int32_t)mesh_handle > 0)
	{
		do
		{
			vcObjectRelease(MEM32(frame + 0x20u + i * 4u));
			mesh_handle = local->at_0;
			i++;
		} while ((int32_t)i < (int32_t)mesh_handle);
	}
	g_esp = g_esp + 0x84u;
	return mesh_handle;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8[3];
} vcTerrain_Load_Locals;

/* The load callback of vcTerrain (version 8 or later, else 0): reads its grid (TerrainInitGrid, the
   cells' corners) and the objects it holds (TerrainSetObjectCount, vcObjectLoad), then builds the lists
   of the cells' vertex indices and the meshes' vertex buffers (TerrainBuildIndexLists,
   TerrainBuildMeshVertexBuffers) and sets its transform. Hands back 1. */
uint32_t vcTerrain_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	vcTerrain_Load_Locals *local = NULL;
	uint32_t base_object = 0, bytes = 0, cell_count = 0, cell_count_ptr = 0, cell_ptr = 0, cells_left = 0, file_2 = 0, frame = 0, grid_height_ptr = 0, grid_width_ptr = 0, i = 0, ignored = 0, ignored_2 = 0, mesh_slot = 0, object_handle = 0, object_index = 0, object_slot = 0, terrain_handle = 0, tiles_across = 0, tree_nodes = 0, vc_terrain = 0;
	uint32_t object_slot_2 = 0, stack_1FFFF4 = 0, version_2 = 0, handle_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (vcTerrain_Load_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	version_2 = version;
	if (version < 8u)
	{
		g_esp = g_esp + 0x38u;
		return 0u;
	}
	vc_terrain = object;
	file_2 = file;
	vcFileReadU32(file_2, vc_terrain + 0xBCu);
	grid_width_ptr = vc_terrain + 0xC0u;
	vcFileReadU32(file_2, grid_width_ptr);
	grid_height_ptr = vc_terrain + 0xC4u;
	vcFileReadU32(file_2, grid_height_ptr);
	TerrainInitGrid(handle_2, MEM32(grid_width_ptr), MEM32(grid_height_ptr));
	vcFileReadU32(file_2, vc_terrain + 0x264ECu);
	vcFileReadU32(file_2, vc_terrain + 0xE0u);
	vcFileReadU32(file_2, vc_terrain + 0x264F0u);
	vcFileReadU32(file_2, vc_terrain + 0x264F4u);
	FileReadTriples(file_2, vc_terrain + 0x264F8u, 1u, &ignored_2, &ignored);
	TerrainGridCellInitWorldCorners(vc_terrain, vc_terrain + 0x60u, 0u, 0u, MEM32(grid_width_ptr) - 1u, MEM32(grid_height_ptr) - 1u);
	TerrainGridCellInitWorldCorners(vc_terrain, vc_terrain + 0x78u, 0u, 0u, MEM32(grid_width_ptr) - 1u, MEM32(grid_height_ptr) - 1u);
	vcFileReadU32(file_2, frame);
	TerrainSetObjectCount(handle_2, local->at_0);
	stack_1FFFF4 = 0u;
	if (vcTerrain_object_count(vc_terrain) > 0)
	{
		object_slot_2 = vc_terrain + 0x263E8u;
		do
		{
			object_handle = vcObjectLoad(file_2);
			object_slot = object_slot_2;
			MEM32(object_slot) = object_handle;
			object_index = stack_1FFFF4 + 1u;
			object_slot_2 = object_slot + 4u;
			stack_1FFFF4 = object_index;
		} while ((int32_t)object_index < vcTerrain_object_count(vc_terrain));
	}
	base_object = vcObjectLoad(file_2);
	bytes = MEM32(grid_height_ptr) * MEM32(grid_width_ptr);
	vcTerrain_base_object(vc_terrain) = base_object;
	vcFileReadIfOpen(file_2, vc_terrain + 0xE8u, bytes);
	vcFileReadIfOpen(file_2, vc_terrain + 0x10308u, MEM32(grid_height_ptr) * MEM32(grid_width_ptr));
	vcFileReadU32s(file_2, vc_terrain + 0x25FE8u, 0x100u);
	tiles_across = vcTerrain_tiles_across(vc_terrain);
	vcFileReadU16s(file_2, vc_terrain + 0x20528u, tiles_across * tiles_across);
	tree_nodes = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)(shl32(1u, (int)(((uint32_t)vcTerrain_height_levels(vc_terrain) << 1) & 0x1Fu)) - 1u)) >> 32;
	vcFileReadIfOpen(file_2, vc_terrain + 0x23528u, (tree_nodes + (tree_nodes >> 31)) << 1);
	if (version_2 > 8u)
	{
		vcFileReadU32(file_2, frame + 4u);
		vcFileReadU32(file_2, vc_terrain + 0x26520u);
		cell_count_ptr = vc_terrain + 0x26524u;
		vcFileReadU32(file_2, cell_count_ptr);
		terrain_handle = handle_2;
		vcObjectSetObjectCount(terrain_handle, local->at_4);
		vcObjectSetEntryCount(terrain_handle, MEM32(cell_count_ptr));
		i = 0u;
		if (vcTerrain_mesh_count(vc_terrain) > 0)
		{
			mesh_slot = vc_terrain + 0x2A528u;
			do
			{
				object_handle = vcObjectLoad(file_2);
				MEM32(mesh_slot) = object_handle;
				mesh_slot += 4u;
				i++;
			} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
		}
		tiles_across = vcTerrain_tiles_across(vc_terrain);
		vcFileReadU32s(file_2, vc_terrain + 0x26528u, tiles_across * tiles_across);
		cell_count = vcTerrain_cell_count(vc_terrain);
		cell_ptr = vcTerrain_cells(vc_terrain);
		if ((int32_t)cell_count > 0)
		{
			cells_left = cell_count;
			do
			{
				FileReadTriples(file_2, cell_ptr, 1u, &ignored_2, &ignored);
				vcFileReadU32(file_2, cell_ptr + 0xCu);
				t1 = cells_left;
				cells_left = t1 - 1u;
				cell_ptr += 0x10u;
			} while (t1 != 1u);
		}
	}
	tiles_across = vcTerrain_tiles_across(vc_terrain);
	TerrainBuildMeshVertexBuffers(vc_terrain, 0u, 0u, tiles_across, tiles_across);
	Matrix3x3Identity(frame + 0x14u, &ignored_2, &ignored);
	local->at_8[0] = 0u;
	local->at_8[1] = 0u;
	local->at_8[2] = 0u;
	SceneObjectSetTransform(handle_2, frame + 0x14u, frame + 8u);
	TerrainBuildIndexLists(vc_terrain, 0u);
	g_esp = g_esp + 0x38u;
	return 1u;
}

/* The in_use callback of vcTerrain, which does the work of a last touch: rebuilds the meshes' vertex
   buffers, the grid of least and greatest heights and the vertex colours of each of its meshes
   (TerrainBuildMeshVertexBuffers, TerrainBuildMinMaxHeightGrid, TerrainMeshWriteVertexColors), then says
   it is not in use (0). gcLevel_Load puts the level's terrains through vcObjectReleaseLater, which runs
   it. */
uint32_t vcTerrain_InUse(uint32_t object)
{
	uint32_t i = 0, tiles_across = 0, tiles_across_2 = 0, vc_terrain = 0;

	vc_terrain = object;
	tiles_across = vcTerrain_tiles_across(vc_terrain);
	TerrainBuildMeshVertexBuffers(vc_terrain, 0u, 0u, tiles_across, tiles_across);
	tiles_across_2 = vcTerrain_tiles_across(vc_terrain);
	TerrainBuildMinMaxHeightGrid(tiles_across_2, vc_terrain, 0u, 0u, tiles_across_2);
	i = 0u;
	if (vcTerrain_mesh_count(vc_terrain) > 0)
	{
		do
		{
			TerrainMeshWriteVertexColors(vc_terrain, i);
			i++;
		} while ((int32_t)i < vcTerrain_mesh_count(vc_terrain));
	}
	return 0u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint16_t at_C;
	uint8_t gap_E[22];
	uint32_t at_24[2];
	uint8_t gap_2C[4];
	uint32_t at_30[6];
	uint8_t gap_48[4];
	uint32_t at_4C[3];
	uint8_t gap_58[8];
	uint32_t at_60[3];
	uint8_t gap_6C[12];
	uint32_t at_78[2];
} vcTerrain_Register_Locals;

/* Registers the vcTerrain class (class 0xE) with its callbacks and the scene functions of its type (a
   line sweep, a heightmap sweep). */
void vcTerrain_Register(uint32_t edx)
{
	vcTerrain_Register_Locals *local = NULL;
	uint32_t ecx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcTerrain_Register_Locals *)XBOX_PTR(frame);
	edx = (edx & ~0xFFFFu) | MEM16(VcTerrainText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	ecx = MEM32(VcTerrainText_VA + 0x4u);
	local->at_0[1] = MEM32(VcTerrainText_VA);
	local->at_30[0] = 1u;
	local->at_30[3] = vcTerrain_Collect_VA;
	local->at_4C[2] = vcTerrain_GetSize_VA;
	local->at_30[1] = vcTerrain_Create_VA;
	local->at_4C[0] = vcTerrain_Copy_VA;
	local->at_30[2] = vcTerrain_Destroy_VA;
	local->at_30[4] = vcTerrain_Load_VA;
	local->at_30[5] = vcTerrain_Reload_VA;
	local->at_4C[1] = vcTerrain_InUse_VA;
	local->at_0[0] = 0xEu;
	local->at_0[2] = ecx;
	local->at_C = edx;
	local->at_24[0] = 0x6D6876u;
	local->at_24[1] = 9u;
	vcRegisterClass(frame, 2u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_78[1] = ObjectCacheGetData_VA;
	local->at_60[1] = TerrainBuildRenderObjects_VA;
	local->at_78[0] = CachedObjectLineSweepTest_VA;
	local->at_60[2] = HeightmapSweepFindClosestHit_VA;
	local->at_60[0] = Matrix3x3IdentityAndZeroVector_VA;
	vcSceneObjectRegisterType(0xEu, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
}

/* Reads the 6-bit type of grid cell (eax, edi) from the 16-bit cell table at 0x20528, writes arg0 into
   the cell's byte table at 0x22528, and appends a node holding cellIndex*0x19 to the bucket list at
   0x240C28 indexed by that type, bumping the node pool pointer at 0x1BAC44. */
uint32_t TerrainQueueTile(uint32_t tile_row, uint32_t tile_column, uint8_t plane_mask)
{
	uint32_t row_offset = 0, terrain_cell_list_index = 0, terrain_cell_node = 0, vc_terrain = 0;

	vc_terrain = TerrainDrawing;
	row_offset = shl32(tile_row, (int)(vcTerrain_tile_depth(vc_terrain) & 0x1Fu));
	terrain_cell_list_index = MEM8(vc_terrain + (row_offset + tile_column) * 2u + 0x20528u) & 0x3Fu;
	MEM8(row_offset + vc_terrain + tile_column + 0x22528u) = plane_mask;
	terrain_cell_node = TerrainCellNodeNext;
	tile_row = (shl32(tile_row, (int)(vcTerrain_tile_depth(vc_terrain) & 0x1Fu)) + tile_column) * 0x19u;
	TerrainCellNode_first_vertex(terrain_cell_node) = tile_row;
	TerrainCellNode_next(terrain_cell_node) = TerrainCellLists(terrain_cell_list_index);
	TerrainCellLists(terrain_cell_list_index) = terrain_cell_node;
	TerrainCellNodeNext = terrain_cell_node + 8u;
	return tile_row;
}

/* Calls vcBoxCenter to get the box center, then computes the distance from the center to the box corner
   and stores half of it as the radius at esi+0xC. */
void TerrainBoundingSphereSetFromBox(uint32_t sphere, uint32_t box)
{
	uint32_t level_box = 0, level_box_3 = 0, max_x_ptr = 0;
	uint32_t box_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	box_2 = box;
	level_box = box;
	vcBoxCenter(level_box, sphere);
	max_x_ptr = level_box + 0xCu;
	level_box_3 = box_2;
	f0 = x87_round((double)Vector3_x(max_x_ptr) - (double)LevelBox_min_x(level_box_3));
	f1 = x87_round((double)Vector3_y(max_x_ptr) - (double)LevelBox_min_y(level_box_3));
	f2 = x87_round((double)Vector3_z(max_x_ptr) - (double)LevelBox_min_z(level_box_3));
	Sphere_radius(sphere) = (float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
}

/* Reads a heightmap byte at edx+0xE8 using arg1 and arg2, then transforms the grid coordinates by the
   matrix at edx+0x264F8 and global scales at 0x1BA460/4/8, writing the world position to arg0. */
void TerrainGetWorldPosition(uint32_t terrain, uint32_t position, uint32_t column, uint32_t row)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	vector3 = position;
	Vector3_x(vector3) = (float)(double)(int32_t)column;
	Vector3_y(vector3) = (float)(double)(int32_t)MEM8(shl32(row, (int)(vcTerrain_width_log2(terrain) & 0x1Fu)) + terrain + column + row + 0xE8u);
	Vector3_z(vector3) = (float)(double)(int32_t)row;
	vector3_2 = position;
	terrain += 0x264F8u;
	vector3 = position;
	t1 = x87_round((double)Vector3_z(vector3_2) * (double)TerrainMeshCellSize(2));
	t2 = x87_round(x87_round((double)Vector3_x(vector3_2) * (double)TerrainMeshCellSize(0)) + (double)Vector3_x(terrain));
	t3 = x87_round(x87_round((double)Vector3_y(vector3_2) * (double)TerrainMeshCellSize(1)) + (double)Vector3_y(terrain));
	t4 = x87_round(t1 + (double)Vector3_z(terrain));
	Vector3_x(vector3) = (float)t2;
	Vector3_z(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t3;
}

/* Computes the cross product of the edge vectors arg2-arg1 and arg3-arg2 from two 3D point pairs and
   writes the resulting normal at arg0, then hands it to VectorNormalize. */
void TriangleComputeNormal(uint32_t normal, uint32_t point_a, uint32_t point_b, uint32_t point_c)
{
	uint32_t edge_ptr = 0, first_edge_ptr = 0, frame = 0, ignored = 0, second_edge_ptr = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	double ignored64 = 0, x = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	vector3 = point_b;
	vector3_2 = point_a;
	edge_ptr = frame + 0xCu;
	y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(edge_ptr) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(edge_ptr) = (float)y;
	Vector3_z(edge_ptr) = (float)t1;
	vector3 = point_c;
	vector3_2 = point_b;
	edge_ptr = frame;
	y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t2 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(edge_ptr) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(edge_ptr) = (float)y;
	Vector3_z(edge_ptr) = (float)t2;
	first_edge_ptr = frame + 0xCu;
	second_edge_ptr = frame;
	vector3_3 = normal;
	x = x87_round(x87_round((double)Vector3_y(first_edge_ptr) * (double)Vector3_z(second_edge_ptr)) - x87_round((double)Vector3_z(first_edge_ptr) * (double)Vector3_y(second_edge_ptr)));
	y = x87_round(x87_round((double)Vector3_z(first_edge_ptr) * (double)Vector3_x(second_edge_ptr)) - x87_round((double)Vector3_x(first_edge_ptr) * (double)Vector3_z(second_edge_ptr)));
	Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_x(first_edge_ptr) * (double)Vector3_y(second_edge_ptr)) - x87_round((double)Vector3_y(first_edge_ptr) * (double)Vector3_x(second_edge_ptr)));
	Vector3_y(vector3_3) = (float)y;
	Vector3_x(vector3_3) = (float)x;
	VectorNormalize(normal, &ignored, &ignored64);
	g_esp = g_esp + 0x18u;
}

/* computes the world positions of a terrain cell's corners with TerrainGetWorldPosition and its triangle
   normal with TriangleComputeNormal, picking the triangle diagonal by the low bit of arg4. */
void TerrainCellComputeTriangleNormal(uint32_t terrain, uint32_t normal, uint32_t column, uint32_t row, uint8_t triangle)
{
	uint32_t column_2 = 0, frame = 0, next_row = 0, row_2 = 0, row_3 = 0, vc_terrain = 0, vc_terrain_2 = 0, vertex_column = 0;
	uint32_t normal_3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	normal_3 = normal;
	if ((triangle & 1u) == 0u)
	{
		vertex_column = column;
		vc_terrain_2 = terrain;
		row_2 = row;
		next_row = row_2 + 1u;
		TerrainGetWorldPosition(vc_terrain_2, frame, vertex_column, next_row);
		vertex_column++;
		TerrainGetWorldPosition(vc_terrain_2, frame + 0xCu, vertex_column, next_row);
		TerrainGetWorldPosition(vc_terrain_2, frame + 0x18u, vertex_column, row_2);
		TriangleComputeNormal(normal_3, frame, frame + 0xCu, frame + 0x18u);
		g_esp = g_esp + 0x24u;
		return;
	}
	row_3 = row;
	column_2 = column;
	vc_terrain = terrain;
	TerrainGetWorldPosition(vc_terrain, frame, column_2, row_3);
	TerrainGetWorldPosition(vc_terrain, frame + 0xCu, column_2, row_3 + 1u);
	TerrainGetWorldPosition(vc_terrain, frame + 0x18u, column_2 + 1u, row_3);
	TriangleComputeNormal(normal_3, frame, frame + 0xCu, frame + 0x18u);
	g_esp = g_esp + 0x24u;
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t at_8[3];
} TerrainVertexComputeNormal_Locals;

/* Averages the triangle normals that TerrainCellComputeTriangleNormal returns for the up to four
   triangles around the grid vertex and normalizes the sum with Vector3Normalize. */
void TerrainVertexComputeNormal(uint32_t terrain, uint32_t normal, uint32_t column, uint32_t row)
{
	TerrainVertexComputeNormal_Locals *local = NULL;
	uint8_t triangle = 0;
	uint32_t column_2 = 0, frame = 0, sum_out_ptr = 0, sum_ptr = 0, triangle_normal_ptr = 0, vc_terrain = 0, vector3 = 0, vertex_row = 0;
	uint32_t normal_2 = 0;
	float stack_1FFFF8 = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (TerrainVertexComputeNormal_Locals *)XBOX_PTR(frame);
	normal_2 = normal;
	column_2 = column;
	vertex_row = row;
	vc_terrain = terrain;
	local->at_0[0] = 0u;
	local->at_8[0] = 0u;
	local->at_8[1] = 0u;
	local->at_8[2] = 0u;
	if ((int32_t)column_2 > 1)
	{
		triangle = 0u;
		TerrainCellComputeTriangleNormal(vc_terrain, frame + 0x14u, column_2 - 1u, vertex_row, triangle);
		local->at_0[0] = frame + 8u;
		sum_ptr = local->at_0[0];
		triangle_normal_ptr = frame + 0x14u;
		sum_out_ptr = frame + 8u;
		y = x87_round((double)Vector3_y(sum_ptr) + (double)Vector3_y(triangle_normal_ptr));
		t1 = x87_round((double)Vector3_z(sum_ptr) + (double)Vector3_z(triangle_normal_ptr));
		Vector3_x(sum_out_ptr) = (float)x87_round((double)Vector3_x(sum_ptr) + (double)Vector3_x(triangle_normal_ptr));
		Vector3_y(sum_out_ptr) = (float)y;
		Vector3_z(sum_out_ptr) = (float)t1;
		triangle = 1u;
		TerrainCellComputeTriangleNormal(vc_terrain, frame + 0x14u, column_2 - 1u, vertex_row, triangle);
		local->at_0[0] = frame + 8u;
		sum_ptr = local->at_0[0];
		triangle_normal_ptr = frame + 0x14u;
		sum_out_ptr = frame + 8u;
		y = x87_round((double)Vector3_y(sum_ptr) + (double)Vector3_y(triangle_normal_ptr));
		t2 = x87_round((double)Vector3_z(sum_ptr) + (double)Vector3_z(triangle_normal_ptr));
		Vector3_x(sum_out_ptr) = (float)x87_round((double)Vector3_x(sum_ptr) + (double)Vector3_x(triangle_normal_ptr));
		Vector3_y(sum_out_ptr) = (float)y;
		Vector3_z(sum_out_ptr) = (float)t2;
		local->at_0[0] = 2u;
		if ((int32_t)vertex_row > 1)
		{
			triangle = 1u;
			TerrainCellComputeTriangleNormal(vc_terrain, frame + 0x14u, column_2 - 1u, vertex_row - 1u, triangle);
			local->at_0[0] = frame + 8u;
			sum_ptr = local->at_0[0];
			triangle_normal_ptr = frame + 0x14u;
			sum_out_ptr = frame + 8u;
			y = x87_round((double)Vector3_y(sum_ptr) + (double)Vector3_y(triangle_normal_ptr));
			t3 = x87_round((double)Vector3_z(sum_ptr) + (double)Vector3_z(triangle_normal_ptr));
			Vector3_x(sum_out_ptr) = (float)x87_round((double)Vector3_x(sum_ptr) + (double)Vector3_x(triangle_normal_ptr));
			Vector3_y(sum_out_ptr) = (float)y;
			Vector3_z(sum_out_ptr) = (float)t3;
			local->at_0[0] = 3u;
		}
	}
	if ((int32_t)column_2 < (int32_t)(vcTerrain_grid_width(vc_terrain) - 1u))
	{
		triangle = 0u;
		TerrainCellComputeTriangleNormal(vc_terrain, frame + 0x14u, column_2, vertex_row, triangle);
		local->at_0[1] = frame + 8u;
		sum_ptr = local->at_0[1];
		triangle_normal_ptr = frame + 0x14u;
		sum_out_ptr = frame + 8u;
		y = x87_round((double)Vector3_y(sum_ptr) + (double)Vector3_y(triangle_normal_ptr));
		t4 = x87_round((double)Vector3_z(sum_ptr) + (double)Vector3_z(triangle_normal_ptr));
		Vector3_x(sum_out_ptr) = (float)x87_round((double)Vector3_x(sum_ptr) + (double)Vector3_x(triangle_normal_ptr));
		Vector3_y(sum_out_ptr) = (float)y;
		Vector3_z(sum_out_ptr) = (float)t4;
		local->at_0[0] = local->at_0[0] + 1u;
		if ((int32_t)vertex_row > 1)
		{
			triangle = 0u;
			vertex_row--;
			TerrainCellComputeTriangleNormal(vc_terrain, frame + 0x14u, column_2, vertex_row, triangle);
			local->at_0[1] = frame + 8u;
			sum_ptr = local->at_0[1];
			triangle_normal_ptr = frame + 0x14u;
			sum_out_ptr = frame + 8u;
			y = x87_round((double)Vector3_y(sum_ptr) + (double)Vector3_y(triangle_normal_ptr));
			t5 = x87_round((double)Vector3_z(sum_ptr) + (double)Vector3_z(triangle_normal_ptr));
			Vector3_x(sum_out_ptr) = (float)x87_round((double)Vector3_x(sum_ptr) + (double)Vector3_x(triangle_normal_ptr));
			Vector3_y(sum_out_ptr) = (float)y;
			Vector3_z(sum_out_ptr) = (float)t5;
			triangle = 1u;
			TerrainCellComputeTriangleNormal(vc_terrain, normal_2, column_2, vertex_row, triangle);
			local->at_0[1] = frame + 8u;
			sum_ptr = local->at_0[1];
			triangle_normal_ptr = frame + 0x14u;
			sum_out_ptr = frame + 8u;
			y = x87_round((double)Vector3_y(sum_ptr) + (double)Vector3_y(triangle_normal_ptr));
			t6 = x87_round((double)Vector3_z(sum_ptr) + (double)Vector3_z(triangle_normal_ptr));
			Vector3_x(sum_out_ptr) = (float)x87_round((double)Vector3_x(sum_ptr) + (double)Vector3_x(triangle_normal_ptr));
			Vector3_y(sum_out_ptr) = (float)y;
			Vector3_z(sum_out_ptr) = (float)t6;
			local->at_0[0] = local->at_0[0] + 2u;
		}
	}
	stack_1FFFF8 = (float)x87_round(1.0 / (double)(int32_t)local->at_0[0]);
	sum_ptr = frame + 8u;
	vector3 = normal_2;
	y = x87_round((double)Vector3_y(sum_ptr) * stack_1FFFF8);
	t7 = x87_round((double)Vector3_z(sum_ptr) * stack_1FFFF8);
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(sum_ptr) * stack_1FFFF8);
	Vector3_y(vector3) = (float)y;
	Vector3_z(vector3) = (float)t7;
	Vector3Normalize(normal_2);
	g_esp = g_esp + 0x20u;
}

/* Locks the D3D vertex buffer with D3DVertexBuffer_Lock2 and fills each 9-float vertex of the grid from
   the byte array at esi_2+0xE8 and the texture-index array at esi_2+0x10308, calling
   TerrainVertexComputeNormal for the position and LightListComputePackedColor for the color, and setting
   the UVs and fog/alpha term from crt_modf and the heights at esi_2+0x264F8. */
void TerrainMeshBuildVertexBuffer(uint32_t terrain, uint32_t column, uint32_t row, uint32_t objects, uint32_t object_count)
{
	uint8_t tile_depth = 0;
	uint32_t column_2 = 0, eax = 0, ebp = 0, ecx = 0, fraction_ptr = 0, frame = 0, grid_ptr = 0, ignored = 0, lights_end = 0, offset_ptr = 0, origin_ptr = 0, patch_ptr = 0, patch_ptr_2 = 0, patch_ptr_3 = 0, patch_z = 0, rotation_ptr = 0, row_offset = 0, tile_kind = 0, tile_row_offset = 0, uv_flag = 0, vc_terrain = 0, vector_out = 0, vertex_buffer = 0, vertex_column = 0, vertex_column_2 = 0, vertex_data = 0, vertex_grid_row = 0;
	uint32_t objects_2 = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0, patch_ptr_4 = 0;
	double f0 = 0, f0_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	stack_1FFFFC = column;
	stack_1FFFF8 = row;
	objects_2 = objects;
	column_2 = column;
	ebp = row;
	vc_terrain = terrain;
	tile_row_offset = shl32(ebp, (int)(vcTerrain_tile_depth(vc_terrain) & 0x1Fu));
	MEM32(frame + 0x20u) = ebp * 4u;
	tile_kind = vcTerrain_tile_kinds(vc_terrain)[(int32_t)(tile_row_offset + column_2)];
	MEM32(frame + 0x1Cu) = column_2 << 2;
	MEM32(frame + 0x2Cu) = tile_kind;
	MEMF(frame + 0x58u) = (float)(double)(int32_t)MEM32(frame + 0x1Cu);
	f0 = (double)(int32_t)MEM32(frame + 0x20u);
	MEM32(frame + 0x5Cu) = 0u;
	MEM32(frame + 0x24u) = vc_terrain + 0x264F8u;
	MEM32(frame + 0x28u) = frame + 0x58u;
	MEMF(frame + 0x60u) = (float)f0;
	grid_ptr = MEM32(frame + 0x28u);
	origin_ptr = MEM32(frame + 0x24u);
	vector_out = frame + 0x64u;
	t1 = x87_round(x87_round((double)Vector3_y(grid_ptr) * (double)TerrainMeshCellSize(1)) + (double)Vector3_y(origin_ptr));
	t2 = x87_round(x87_round((double)Vector3_z(grid_ptr) * (double)TerrainMeshCellSize(2)) + (double)Vector3_z(origin_ptr));
	Vector3_x(vector_out) = (float)x87_round(x87_round((double)Vector3_x(grid_ptr) * (double)TerrainMeshCellSize(0)) + (double)Vector3_x(origin_ptr));
	Vector3_z(vector_out) = (float)t2;
	Vector3_y(vector_out) = (float)t1;
	MEM32(frame + 8u) = frame + 0x7Cu;
	LevelAmbientColorGet(MEM32(frame + 8u), &ecx, &ignored);
	MEM32(frame + 8u) = frame + 0x44u;
	MEMD(frame) = x87_round((double)(int32_t)column * (double)vcTerrain_cell_size(vc_terrain));
	g_ecx = ecx;
	g_edx = ignored;
	x86_call(crt_modf, 0x0012C6A1u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	ignored = g_edx;
	f0_2 = x87_pop();
	MEMF(frame + 0x44u) = (float)f0_2;
	fraction_ptr = frame + 0x3Cu;
	MEM32(frame + 8u) = fraction_ptr;
	MEMD(frame) = x87_round((double)(int32_t)stack_1FFFF8 * (double)vcTerrain_cell_size(vc_terrain));
	g_ecx = fraction_ptr;
	x86_call(crt_modf, 0x0012C6C5u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
	f0_2 = x87_pop();
	tile_depth = (uint8_t)vcTerrain_tile_depth(vc_terrain);
	MEMF(frame + 0x48u) = (float)f0_2;
	vertex_buffer = VertexBufferGlobal;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 4u) = vertex_buffer;
	ebp = (shl32(ebp, (int)(tile_depth & 0x1Fu)) + stack_1FFFFC) * 0x19u;
	x86_call(D3DVertexBuffer_Lock2, 0x0012C6EEu, 2, MEM32(frame + 4u), MEM32(frame + 8u));
	vertex_data = g_eax;
	ebp = vertex_data + ebp * 9u * 4u;
	MEM32(frame + 0x28u) = frame + 0x64u;
	MEM32(frame + 0x30u) = frame + 0x4Cu;
	MEM32(frame + 0x38u) = objects + object_count * 4u;
	uv_flag = MEM32(frame + 0x2Cu) & 0x100u;
	patch_ptr_2 = TerrainPatchVertex_detail_u_VA(TerrainPatchVertices_VA);
	offset_ptr = 0x1BA66Cu;
	MEM32(frame + 0x24u) = ebp;
	MEM32(frame + 0x3Cu) = uv_flag;
	patch_ptr_4 = TerrainPatchVertex_detail_u_VA(TerrainPatchVertices_VA);
	stack_1FFFF8 = 0x1BA66Cu;
	stack_1FFFFC = (((int32_t)tile_kind >> 6) & 3u) * 0x64u + TerrainPatchUvRotations_VA;
	for (;;)
	{
		vertex_column = MEM32(offset_ptr - 4u) + MEM32(frame + 0x1Cu);
		vertex_grid_row = MEM32(offset_ptr) + MEM32(frame + 0x20u);
		MEM32(frame + 0x4Cu) = MEM32(patch_ptr_2 - 0x1Cu);
		row_offset = shl32(vertex_grid_row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu));
		patch_z = MEM32(patch_ptr_2 - 0x14u);
		MEM32(frame + 0x34u) = vertex_column;
		MEM32(frame + 0x2Cu) = MEM8(row_offset + vertex_grid_row + vertex_column + vc_terrain + 0xE8u);
		MEM32(frame + 0x54u) = patch_z;
		MEMF(frame + 0x50u) = (float)(double)(int32_t)MEM32(frame + 0x2Cu);
		patch_ptr_3 = MEM32(frame + 0x30u);
		origin_ptr = MEM32(frame + 0x28u);
		vector_out = MEM32(frame + 0x24u);
		t3 = x87_round(x87_round(FLOAT_AT(patch_ptr_3 + 4u) * (double)TerrainMeshCellSize(1)) + (double)Vector3_y(origin_ptr));
		t4 = x87_round(x87_round(FLOAT_AT(patch_ptr_3 + 8u) * (double)TerrainMeshCellSize(2)) + (double)Vector3_z(origin_ptr));
		Vector3_x(vector_out) = (float)x87_round(x87_round(FLOAT_AT(patch_ptr_3) * (double)TerrainMeshCellSize(0)) + (double)Vector3_x(origin_ptr));
		Vector3_z(vector_out) = (float)t4;
		Vector3_y(vector_out) = (float)t3;
		vertex_column_2 = MEM32(frame + 0x34u);
		MEM32(frame + 8u) = vertex_grid_row;
		MEM32(frame + 4u) = vertex_column_2;
		MEM32(frame) = frame + 0x70u;
		TerrainVertexComputeNormal(vc_terrain, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		lights_end = MEM32(frame + 0x38u);
		eax = frame + 0x7Cu;
		eax = LightListComputePackedColor(eax, objects_2, lights_end, ebp, frame + 0x70u);
		MEM32(ebp + 0xCu) = eax;
		uv_flag = MEM32(frame + 0x3Cu);
		MEM32(ebp + 0x10u) = MEM32(vc_terrain + MEM8(shl32(vertex_grid_row, (int)(vcTerrain_width_log2(vc_terrain) & 0x1Fu)) + vertex_grid_row + vertex_column_2 + vc_terrain + 0x10308u) * 4u + 0x25FE8u);
		if (uv_flag == 0u)
			MEM32(ebp + 0x14u) = MEM32(MEM32(stack_1FFFFC) * 9u * 4u + TerrainPatchVertex_u_VA(TerrainPatchVertices_VA));
		else
			MEMF(ebp + 0x14u) = (float)x87_round(1.0 - FLOAT_AT(MEM32(stack_1FFFFC) * 9u * 4u + TerrainPatchVertex_u_VA(TerrainPatchVertices_VA)));
		rotation_ptr = stack_1FFFFC;
		MEM32(ebp + 0x18u) = MEM32(MEM32(rotation_ptr) * 9u * 4u + TerrainPatchVertex_v_VA(TerrainPatchVertices_VA));
		patch_ptr = patch_ptr_4;
		stack_1FFFFC = rotation_ptr + 4u;
		ebp += 0x24u;
		MEMF(ebp - 8u) = (float)x87_round(x87_round((double)vcTerrain_cell_size(vc_terrain) * FLOAT_AT(patch_ptr)) + FLOAT_AT(frame + 0x44u));
		patch_ptr += 0x24u;
		f0 = x87_round(FLOAT_AT(patch_ptr - 0x20u) * (double)vcTerrain_cell_size(vc_terrain));
		offset_ptr = stack_1FFFF8 + 8u;
		stack_1FFFF8 = offset_ptr;
		MEM32(frame + 0x24u) = ebp;
		patch_ptr_4 = patch_ptr;
		MEMF(ebp - 4u) = (float)x87_round(f0 + FLOAT_AT(frame + 0x48u));
		if ((int32_t)offset_ptr >= 0x1BA734)
			break;
		patch_ptr_2 = patch_ptr;
	}
	g_esp = g_esp + 0x88u;
}

typedef volatile struct
{
	uint32_t at_0[2];
} TerrainBuildMeshVertexBuffers_Locals;

/* Builds the terrain's mesh by setting up an identity matrix with Matrix3x3Identity and a box with
   Vector3Set and TerrainBoundingSphereSetFromBox, collecting objects via
   SceneGraphCollectObjectsWithTransform, resolving their handles through vcObjectCacheHandle and
   vcClassByType, calling TerrainMeshBuildVertexBuffer for each grid cell, then releasing them with
   vcObjectRelease. */
uint32_t TerrainBuildMeshVertexBuffers(uint32_t terrain, uint32_t first_column, uint32_t first_row, uint32_t columns, uint32_t rows)
{
	TerrainBuildMeshVertexBuffers_Locals *local = NULL;
	uint32_t box_ptr = 0, cached_data = 0, cached_handle = 0, columns_end = 0, eax = 0, frame = 0, i = 0, i_2 = 0, i_3 = 0, ignored = 0, ignored_2 = 0, j = 0, object_count = 0, object_data = 0, object_handle = 0, vc_class = 0;
	uint32_t rows_2 = 0, columns_2 = 0, first_row_2 = 0, first_column_2 = 0, terrain_2 = 0;

	g_esp = g_esp - 0x848u;
	frame = g_esp;
	local = (TerrainBuildMeshVertexBuffers_Locals *)XBOX_PTR(frame);
	terrain_2 = terrain;
	first_column_2 = first_column;
	first_row_2 = first_row;
	columns_2 = columns;
	rows_2 = rows;
	Matrix3x3Identity(frame + 0x24u, &ignored, &ignored_2);
	Vector3Set(frame + 8u, 0u, 0u, 0u);
	box_ptr = terrain_2 + 0x60u;
	TerrainBoundingSphereSetFromBox(frame + 0x14u, box_ptr);
	SceneGraphCollectObjectsWithTransform(frame + 0x24u, frame + 8u, box_ptr, frame + 0x14u, 0x100u, frame + 0x48u, 0u, 0u, 0u, 0u, 0u, 0u, 0u, frame, 0u);
	object_count = local->at_0[0];
	i_3 = 0u;
	if ((int32_t)object_count > 0)
	{
		cached_handle = vcObjectCacheHandle;
		cached_data = vcObjectCacheData;
		do
		{
			object_handle = MEM32(frame + 0x48u + i_3 * 4u);
			if (object_handle != cached_handle)
			{
				if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
					object_data = 0u;
				else
				{
					cached_handle = object_handle;
					vc_class = vcClassByType(object_handle >> 16);
					vcObjectCacheHandle = cached_handle;
					cached_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
					vcObjectCacheData = cached_data;
					object_data = cached_data;
				}
			}
			else
				object_data = cached_data;
			MEM32(frame + 0x448u + i_3 * 4u) = object_data;
			i_3++;
		} while ((int32_t)i_3 < (int32_t)object_count);
	}
	i = first_row_2;
	eax = rows_2 + i;
	local->at_0[1] = eax;
	if ((int32_t)eax <= (int32_t)i)
	{
		i_2 = 0u;
		if ((int32_t)object_count > 0)
		{
			do
			{
				vcObjectRelease(MEM32(frame + 0x48u + i_2 * 4u));
				eax = local->at_0[0];
				i_2++;
			} while ((int32_t)i_2 < (int32_t)eax);
		}
		g_esp = g_esp + 0x848u;
		return eax;
	}
	j = first_column_2;
	columns_end = j + columns_2;
	do
	{
		if ((int32_t)j < (int32_t)columns_end)
		{
			do
			{
				TerrainMeshBuildVertexBuffer(terrain_2, j, i, frame + 0x448u, object_count);
				object_count = local->at_0[0];
				j++;
			} while ((int32_t)j < (int32_t)columns_end);
			eax = local->at_0[1];
			j = first_column_2;
		}
		i++;
	} while ((int32_t)i < (int32_t)eax);
	i_2 = 0u;
	if ((int32_t)object_count > 0)
	{
		do
		{
			vcObjectRelease(MEM32(frame + 0x48u + i_2 * 4u));
			eax = local->at_0[0];
			i_2++;
		} while ((int32_t)i_2 < (int32_t)eax);
	}
	g_esp = g_esp + 0x848u;
	return eax;
}

/* For tile index ecx reads two bytes per tile from the tile map at 0x248D3C, writes the tile's integer
   coordinates as floats into the passed output and then scales/offsets two vertex positions by the
   constants at 0x1BA460-0x1BA468. */
void TerrainTileVertexSet(uint32_t level, uint32_t box, uint32_t x, uint32_t z, uint32_t x_end, uint32_t z_end)
{
	uint8_t max_height = 0, min_height = 0, node_shift = 0;
	uint32_t eax = 0, level_2 = 0, level_box = 0, level_box_2 = 0, level_box_3 = 0, level_start = 0, max_x_ptr = 0, max_x_ptr_2 = 0, max_x_ptr_3 = 0, origin = 0, origin_2 = 0, vc_terrain = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	vc_terrain = TerrainDrawing;
	level_box_2 = box;
	level_2 = level;
	node_shift = (uint8_t)(vcTerrain_height_levels(vc_terrain) - level_2 + 1u);
	eax = shl32((uint32_t)sar32((int32_t)z, (int)(node_shift & 0x1Fu)), (int)(level_2 & 0x1Fu));
	level_start = TerrainMeshLevelStarts(level_2);
	origin_2 = vc_terrain + 0x264F8u;
	eax = eax + level_start + sar32((int32_t)x, (int)(node_shift & 0x1Fu));
	max_height = vcTerrainHeightRange_max_height(vc_terrain + 0x23528u + eax * 2u);
	min_height = vcTerrainHeightRange_min_height(vc_terrain + 0x23528u + eax * 2u);
	LevelBox_min_x(level_box_2) = (float)(double)(int32_t)x;
	max_x_ptr_3 = level_box_2 + 0xCu;
	LevelBox_min_y(level_box_2) = (float)(double)(int32_t)min_height;
	LevelBox_min_z(level_box_2) = (float)(double)(int32_t)z;
	MEMF(max_x_ptr_3) = (float)(double)(int32_t)x_end;
	LevelBox_max_y(level_box_2) = (float)(double)(int32_t)max_height;
	LevelBox_max_z(level_box_2) = (float)(double)(int32_t)z_end;
	level_box = box;
	origin = origin_2;
	level_box_3 = box;
	t1 = x87_round((double)LevelBox_min_z(level_box) * (double)TerrainMeshCellSize(2));
	t2 = x87_round(x87_round((double)LevelBox_min_x(level_box) * (double)TerrainMeshCellSize(0)) + (double)Vector3_x(origin));
	t3 = x87_round(x87_round((double)LevelBox_min_y(level_box) * (double)TerrainMeshCellSize(1)) + (double)Vector3_y(origin));
	t4 = x87_round(t1 + (double)Vector3_z(origin));
	LevelBox_min_x(level_box_3) = (float)t2;
	LevelBox_min_z(level_box_3) = (float)t4;
	LevelBox_min_y(level_box_3) = (float)t3;
	max_x_ptr = max_x_ptr_3;
	origin = origin_2;
	max_x_ptr_2 = max_x_ptr_3;
	t5 = x87_round((double)Vector3_z(max_x_ptr) * (double)TerrainMeshCellSize(2));
	t6 = x87_round(x87_round((double)Vector3_x(max_x_ptr) * (double)TerrainMeshCellSize(0)) + (double)Vector3_x(origin));
	t7 = x87_round(x87_round((double)Vector3_y(max_x_ptr) * (double)TerrainMeshCellSize(1)) + (double)Vector3_y(origin));
	t8 = x87_round(t5 + (double)Vector3_z(origin));
	Vector3_x(max_x_ptr_2) = (float)t6;
	Vector3_z(max_x_ptr_2) = (float)t8;
	Vector3_y(max_x_ptr_2) = (float)t7;
}

typedef volatile struct
{
	uint8_t gap_0[24];
	uint32_t at_18;
	uint32_t at_1C;
	uint32_t mid_x;
	uint32_t z;
	uint32_t node_x;
	uint32_t mid_z;
	uint32_t mid_x_2;
	uint32_t mid_z_2;
} TerrainBuildRenderTreeNode_Locals;

/* Recursively builds a terrain render-tree node: it offsets the tile corners by the quadrant constants
   at 0x248D28-0x248D34, sets the tile's vertices with TerrainTileVertexSet, culls it with BoxTestPlanes
   (returning if the box is rejected), and while the depth is under MEM32(0x248D3C)+0xD8 recurses into
   its four children, otherwise passing the tile to TerrainQueueTile. */
uint32_t TerrainBuildRenderTreeNode(uint32_t depth, uint32_t x, uint32_t z, uint32_t plane_mask)
{
	TerrainBuildRenderTreeNode_Locals *local = NULL;
	uint8_t plane_mask_2 = 0;
	uint32_t child = 0, eax = 0, frame = 0, half_size = 0, mid_x = 0, mid_z = 0, node_depth = 0, node_plane_mask = 0, node_x = 0, x_end = 0, z_2 = 0;
	uint32_t node_plane_mask_2 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (TerrainBuildRenderTreeNode_Locals *)XBOX_PTR(frame);
	node_depth = depth;
	z_2 = z;
	half_size = sar32((int32_t)vcTerrain_half_width(TerrainDrawing), (int)(node_depth & 0x1Fu));
	node_plane_mask = plane_mask;
	node_x = x;
	mid_x = half_size + node_x;
	mid_z = half_size + z_2;
	local->at_18 = node_x;
	local->at_1C = z_2;
	local->mid_x = mid_x;
	local->z = z_2;
	local->node_x = node_x;
	local->mid_z = mid_z;
	local->mid_x_2 = mid_x;
	local->mid_z_2 = mid_z;
	if (node_plane_mask != 0x7Fu)
	{
		x_end = mid_x + half_size;
		TerrainTileVertexSet(node_depth, frame, node_x, z_2, x_end, mid_z + half_size);
		eax = BoxTestPlanes(TerrainViewPlanes, frame, node_plane_mask);
		node_plane_mask = eax;
		if (node_plane_mask == 0u)
		{
			g_esp = g_esp + 0x38u;
			return eax;
		}
	}
	node_depth++;
	node_plane_mask_2 = node_plane_mask;
	if (vcTerrain_tile_depth(TerrainDrawing) < (int32_t)node_depth)
	{
		eax = (int32_t)z_2 >> 2;
		node_x = (int32_t)node_x >> 2;
		plane_mask_2 = (uint8_t)node_plane_mask_2;
		eax = TerrainQueueTile(eax, node_x, plane_mask_2);
		g_esp = g_esp + 0x38u;
		return eax;
	}
	child = TerrainChildOrder(0);
	TerrainBuildRenderTreeNode(node_depth, MEM32(frame + 0x18u + child * 8u), MEM32(frame + 0x1Cu + child * 8u), node_plane_mask_2);
	child = TerrainChildOrder(1);
	TerrainBuildRenderTreeNode(node_depth, MEM32(frame + 0x18u + child * 8u), MEM32(frame + 0x1Cu + child * 8u), node_plane_mask);
	child = TerrainChildOrder(2);
	TerrainBuildRenderTreeNode(node_depth, MEM32(frame + 0x18u + child * 8u), MEM32(frame + 0x1Cu + child * 8u), node_plane_mask);
	child = TerrainChildOrder(3);
	eax = TerrainBuildRenderTreeNode(node_depth, MEM32(frame + 0x18u + child * 8u), MEM32(frame + 0x1Cu + child * 8u), node_plane_mask);
	g_esp = g_esp + 0x38u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint8_t gap_10[16];
	uint32_t at_20[12];
} TerrainBuildRenderTree_Locals;

/* Sets up the root terrain quadtree node from the object passed by TerrainBuildRenderObjects: sorts the
   four child indices 0x248D28-0x248D34 by the distance from the point at arg+0x90 to four diagonal
   offsets, clears the arg+0xC8-squared buffer at arg+0x22528, stores g_248D3C/g_248D40, and calls
   TerrainBuildRenderNode. */
uint32_t TerrainBuildRenderTree(uint32_t terrain, uint32_t view)
{
	TerrainBuildRenderTree_Locals *local = NULL;
	uint8_t mask_bytes = 0;
	uint32_t camera = 0, camera_ptr = 0, clear_size = 0, corner_offset_ptr = 0, corner_ptr = 0, eax = 0, frame = 0, i = 0, i_2 = 0, list_count = 0, moved_child = 0, second_child = 0, slot_child = 0, terrain_cell_list_index = 0, third_child = 0, tile_mask_ptr = 0, vc_terrain = 0;
	uint32_t camera_ptr_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	local = (TerrainBuildRenderTree_Locals *)XBOX_PTR(frame);
	camera = view;
	slot_child = 0u;
	local->at_0[0] = 0u;
	local->at_0[1] = 1u;
	local->at_0[2] = 2u;
	local->at_0[3] = 3u;
	local->at_20[0] = 0xBF3504F4u;
	local->at_20[1] = 0u;
	local->at_20[2] = 0x3F3504F4u;
	local->at_20[3] = 0x3F3504F4u;
	local->at_20[4] = 0u;
	local->at_20[5] = 0x3F3504F4u;
	local->at_20[6] = 0xBF3504F4u;
	local->at_20[7] = 0u;
	local->at_20[8] = 0xBF3504F4u;
	local->at_20[9] = 0x3F3504F4u;
	local->at_20[10] = 0u;
	local->at_20[11] = 0xBF3504F4u;
	i = 0u;
	camera_ptr_2 = camera + 0x90u;
	corner_offset_ptr = frame + 0x20u;
	do
	{
		corner_ptr = corner_offset_ptr;
		camera_ptr = camera_ptr_2;
		f0 = x87_round((double)Vector3_x(corner_ptr) - (double)Vector3_x(camera_ptr));
		f1 = x87_round((double)Vector3_y(corner_ptr) - (double)Vector3_y(camera_ptr));
		f2 = x87_round((double)Vector3_z(corner_ptr) - (double)Vector3_z(camera_ptr));
		MEMF(frame + 0x10u + i * 4u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		i++;
		corner_offset_ptr += 0xCu;
	} while ((int32_t)i < 4);
	i_2 = 1u;
	for (;;)
	{
		if (i_2 != 0u)
		{
			moved_child = MEM32(frame + i_2 * 4u);
			if (FLOAT_AT(frame + 0x10u + moved_child * 4u) < FLOAT_AT(frame + 0x10u + slot_child * 4u))
			{
				local->at_0[0] = moved_child;
				MEM32(frame + i_2 * 4u) = slot_child;
			}
		}
		if (i_2 != 1u)
		{
			moved_child = MEM32(frame + i_2 * 4u);
			slot_child = local->at_0[1];
			if (FLOAT_AT(frame + 0x10u + moved_child * 4u) < FLOAT_AT(frame + 0x10u + slot_child * 4u))
			{
				local->at_0[1] = moved_child;
				MEM32(frame + i_2 * 4u) = slot_child;
			}
		}
		if (i_2 != 2u)
		{
			moved_child = MEM32(frame + i_2 * 4u);
			slot_child = local->at_0[2];
			if (FLOAT_AT(frame + 0x10u + moved_child * 4u) < FLOAT_AT(frame + 0x10u + slot_child * 4u))
			{
				local->at_0[2] = moved_child;
				MEM32(frame + i_2 * 4u) = slot_child;
			}
		}
		if (i_2 != 3u)
		{
			moved_child = MEM32(frame + i_2 * 4u);
			slot_child = local->at_0[3];
			if (FLOAT_AT(frame + 0x10u + moved_child * 4u) < FLOAT_AT(frame + 0x10u + slot_child * 4u))
			{
				local->at_0[3] = moved_child;
				MEM32(frame + i_2 * 4u) = slot_child;
			}
		}
		i_2++;
		if ((int32_t)i_2 >= 4)
			break;
		slot_child = local->at_0[0];
	}
	second_child = local->at_0[1];
	third_child = local->at_0[2];
	TerrainChildOrder(0) = local->at_0[0];
	TerrainChildOrder(3) = local->at_0[3];
	vc_terrain = terrain;
	TerrainChildOrder(1) = second_child;
	TerrainChildOrder(2) = third_child;
	list_count = vcTerrain_object_count(vc_terrain);
	terrain_cell_list_index = 0u;
	TerrainCellNodeNext = TerrainCellNodePool_VA;
	if ((int32_t)list_count > 0)
	{
		do
		{
			TerrainCellLists(terrain_cell_list_index) = 0u;
			terrain_cell_list_index++;
		} while ((int32_t)terrain_cell_list_index < vcTerrain_object_count(vc_terrain));
	}
	clear_size = vcTerrain_tiles_across(vc_terrain);
	clear_size = clear_size * clear_size;
	mask_bytes = (uint8_t)clear_size;
	clear_size = clear_size >> 2;
	tile_mask_ptr = vc_terrain + 0x22528u;
	x86_rep_stos32(tile_mask_ptr, 0u, clear_size);
	x86_rep_stos8(tile_mask_ptr + clear_size * 4u, 0u, mask_bytes & 3u);
	TerrainDrawing = vc_terrain;
	TerrainViewPlanes = camera + 0xF0u;
	eax = TerrainBuildRenderTreeNode(0u, 0u, 0u, 0x40u);
	g_esp = g_esp + 0x50u;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[32];
	uint32_t at_20;
	float fraction;
} vcObjectDrawWithTrail_Locals;

/* Resolves a vcObject handle, enables lights with LightEnableFromObjectLists, sets render and texture
   states, binds textures with TextureStageBind, draws the object's indexed submeshes with
   D3DDevice_DrawIndexedVertices, and draws its trail with vcDecalMgrDraw. */
uint32_t vcObjectDrawWithTrail(uint32_t handle, uint32_t view, uint8_t flags)
{
	vcObjectDrawWithTrail_Locals *local = NULL;
	uint8_t flags_2 = 0;
	uint32_t camera = 0, cell_node = 0, current_value = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, terrain_cell_list_index = 0, texture_handle = 0, vc_terrain = 0;
	uint32_t stack = 0, stack_4C = 0, stack_50 = 0, view_2 = 0, vc_terrain_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, fraction = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (vcObjectDrawWithTrail_Locals *)XBOX_PTR(frame);
	view_2 = view;
	eax = handle;
	edi = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			vc_terrain = eax;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	vc_terrain_2 = vc_terrain;
	stack_50 = 1u;
	if (TerrainCellNodeNext == TerrainCellNodePool_VA)
	{
		g_esp = g_esp + 0x40u;
		return eax;
	}
	flags_2 = (uint8_t)flags;
	if ((flags_2 & 2u) != 0u)
		stack_50 = edi;
	else
	{
		eax = vcTerrain_base_object(vc_terrain);
		vcObjectCacheResolve(&eax, &edx);
		stack_4C = eax;
		if (eax == edi)
			stack_50 = edi;
	}
	if ((flags_2 & 8u) != 0u)
	{
		g_esp = g_esp + 0x40u;
		return eax;
	}
	RenderMaterialBind(edi, view, &ignored, &ignored_2);
	LightEnableFromObjectLists(edi, edi, edi);
	if (vcRenderStates(59) != edi)
	{
		edx = 0u;
		vcRenderStates(59) = edi;
		g_ecx = 0x40304u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0012CF89u, 0);
	}
	if (vcRenderStates(60) != edi)
	{
		edx = 0u;
		vcRenderStates(60) = edi;
		g_ecx = 0x40300u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0012CFA3u, 0);
	}
	ecx = 0x2000u;
	esi = 4u;
	if ((MEM8(vc_terrain + 0xBCu) & 4u) != 0u || LevelFogOn == edi)
	{
		if (vcRenderStates(92) != edi)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | ecx;
			vcRenderStates(92) = edi;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__RenderState(92) = edi;
		}
		eax = 1u;
	}
	else
	{
		eax = 1u;
		if (vcRenderStates(92) != 1u)
		{
			edx = D3D__DirtyFlags | ecx;
			vcRenderStates(92) = eax;
			D3D__DirtyFlags = edx;
			D3D__RenderState(92) = eax;
		}
	}
	ecx = 0x3000u;
	if ((flags_2 & 0x10u) == 0u)
	{
		if (vcRenderStates(103) != eax)
		{
			edx = D3D__DirtyFlags | ecx;
			vcRenderStates(103) = eax;
			D3D__DirtyFlags = edx;
			D3D__RenderState(103) = eax;
		}
	}
	else if (vcRenderStates(103) != edi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderStates(103) = edi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(103) = edi;
	}
	t1 = flags_2 & 1u;
	stack = t1;
	ecx = 0x800u;
	edi = 3u;
	if (t1 == 0u)
	{
		current_value = vcRenderTextureStageStates(12);
		if ((flags_2 & 4u) == 0u)
		{
			if (current_value != esi)
			{
				vcRenderTextureStageStates(12) = esi;
				D3D__TextureState(12) = esi;
				D3D__DirtyFlags = D3D__DirtyFlags | ecx;
			}
		}
		else if (current_value != edi)
		{
			vcRenderTextureStageStates(12) = edi;
			D3D__TextureState(12) = edi;
			D3D__DirtyFlags = D3D__DirtyFlags | ecx;
		}
	}
	else
	{
		eax = 2u;
		if (vcRenderTextureStageStates(12) != 2u)
		{
			edx = D3D__DirtyFlags | ecx;
			vcRenderTextureStageStates(12) = eax;
			D3D__DirtyFlags = edx;
			D3D__TextureState(12) = eax;
		}
	}
	if (vcRenderTextureStageStates(8) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 1u;
		vcRenderTextureStageStates(8) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(8) = esi;
	}
	if (stack_50 != 0u)
	{
		ebx = 1u;
		TextureStageBind(edx, stack_4C, 1u);
		if (vcRenderTextureStageStates(44) != esi)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(44) = esi;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(44) = esi;
		}
		if (vcRenderTextureStageStates(48) != edi)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(48) = edi;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(48) = edi;
		}
		if (vcRenderTextureStageStates(60) != ebx)
		{
			vcRenderTextureStageStates(60) = ebx;
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0012D165u, 2, ebx, ebx);
		}
		if ((MEM8(vc_terrain + 0xBCu) & 1u) != 0u)
		{
			ecx = Matrix4x4Identity(frame);
			camera = view_2;
			edx = Camera_time(camera);
			f0 = (double)(int32_t)Camera_time(camera);
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			FloatFractionalPart(float_to_bits((float)x87_round(x87_round(f0 * (double)vcTerrain_texture_scroll_u_speed(vc_terrain)) * 1e-05f)), &ecx, &edx, &fraction);
			stack_4C = float_to_bits((float)fraction);
			f0 = (double)(int32_t)Camera_time(camera);
			if ((int32_t)Camera_time(camera) < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			FloatFractionalPart(float_to_bits((float)x87_round(x87_round(f0 * (double)vcTerrain_texture_scroll_v_speed(vc_terrain)) * 1e-05f)), &ecx, &edx, &fraction);
			local->fraction = (float)fraction;
			local->at_20 = stack_4C;
			eax = 2u;
			if (vcRenderTextureStageStates(53) != 2u)
			{
				d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x400u;
				vcRenderTextureStageStates(53) = eax;
				D3D__DirtyFlags = d3_d_dirty_flags_2;
				D3D__TextureState(53) = eax;
			}
			TransformSet(frame, ebx);
		}
	}
	TransformSetOrDefault(0u);
	VertexShaderSetCurrent(0x2C2u, &ignored, &ignored_2);
	VertexStreamSourceSetCached(VertexBufferGlobal, 0x24u);
	terrain_cell_list_index = 0u;
	if (vcTerrain_object_count(vc_terrain) > 0)
	{
		vc_terrain += 0x263E8u;
		do
		{
			cell_node = TerrainCellLists(terrain_cell_list_index);
			if (cell_node != 0u)
			{
				texture_handle = MEM32(vc_terrain);
				if (texture_handle != 0u)
				{
					vcObjectCacheResolve(&texture_handle, &ignored_3);
					TextureStageBind(ignored_3, texture_handle, 0u);
					if (vcRenderTextureStageStates(0) != edi)
					{
						d3_d_dirty_flags = D3D__DirtyFlags | 1u;
						vcRenderTextureStageStates(0) = edi;
						D3D__DirtyFlags = d3_d_dirty_flags;
						D3D__TextureState(0) = edi;
					}
					eax = 1u;
					if (vcRenderTextureStageStates(1) != edi)
					{
						d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
						vcRenderTextureStageStates(1) = edi;
						D3D__DirtyFlags = d3_d_dirty_flags_2;
						D3D__TextureState(1) = edi;
					}
					if (vcRenderTextureStageStates(3) != edi)
					{
						d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
						vcRenderTextureStageStates(3) = edi;
						D3D__DirtyFlags = d3_d_dirty_flags_2;
						D3D__TextureState(3) = edi;
					}
					if (vcRenderTextureStageStates(4) != edi)
					{
						d3_d_dirty_flags_2 = D3D__DirtyFlags | eax;
						vcRenderTextureStageStates(4) = edi;
						D3D__DirtyFlags = d3_d_dirty_flags_2;
						D3D__TextureState(4) = edi;
					}
					do
					{
						x86_call(D3DDevice_SetIndices, 0x0012D321u, 2, 0u, MEM32(cell_node));
						x86_call(D3DDevice_DrawIndexedVertices, 0x0012D32Fu, 3, 6u, 0x2Eu, TerrainPatchStripIndices_VA);
						cell_node = MEM32(cell_node + 4u);
					} while (cell_node != 0u);
				}
			}
			vc_terrain += 4u;
			terrain_cell_list_index++;
		} while ((int32_t)terrain_cell_list_index < vcTerrain_object_count(vc_terrain_2));
	}
	edi = 0u;
	TextureStageBind(edx, 0u, 0u);
	esi = 1u;
	if (vcRenderStates(60) != 1u)
	{
		edx = esi;
		vcRenderStates(60) = esi;
		g_ecx = 0x40300u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0012D378u, 0);
	}
	if (vcRenderStates(103) != edi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x3000u;
		vcRenderStates(103) = edi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(103) = edi;
	}
	if (stack == edi)
		ebx = 0x800u;
	else
	{
		eax = 4u;
		if (vcRenderTextureStageStates(12) == 4u)
			ebx = 0x800u;
		else
		{
			ebx = 0x800u;
			d3_d_dirty_flags_2 = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(12) = eax;
			D3D__DirtyFlags = d3_d_dirty_flags_2;
			D3D__TextureState(12) = eax;
		}
	}
	if (stack_50 != edi)
	{
		TextureStageBind(edx, edi, esi);
		if (vcRenderTextureStageStates(44) != esi)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | ebx;
			vcRenderTextureStageStates(44) = esi;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(44) = esi;
		}
		if (vcRenderTextureStageStates(48) != esi)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | ebx;
			vcRenderTextureStageStates(48) = esi;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(48) = esi;
		}
		if (vcRenderTextureStageStates(60) != edi)
		{
			vcRenderTextureStageStates(60) = edi;
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0012D43Eu, 2, esi, edi);
		}
		if ((MEM8(vc_terrain_2 + 0xBCu) & 1u) != 0u && vcRenderTextureStageStates(53) != edi)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x400u;
			vcRenderTextureStageStates(53) = edi;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__TextureState(53) = edi;
		}
	}
	eax = 2u;
	if (vcRenderTextureStageStates(4) != 2u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | esi;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(4) = eax;
	}
	if (vcRenderTextureStageStates(3) != eax)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | esi;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(8) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | esi;
		vcRenderTextureStageStates(8) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(8) = esi;
	}
	vcDecalMgrDraw(vcTerrain_decal_manager(vc_terrain_2), view_2);
	eax = vcRenderStates(92);
	if (eax != edi)
	{
		eax = D3D__DirtyFlags | 0x2000u;
		vcRenderStates(92) = edi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(92) = edi;
	}
	g_esp = g_esp + 0x40u;
	return eax;
}

/* Resolves an object handle to vcObjectCacheData, sets texture and render states with
   vcRenderTextureStageStates and vcRenderStates, binds the vertex shader and stream with
   VertexShaderSetCurrent and VertexStreamSourceSetCached, and draws each index buffer using
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices before restoring the render states. */
uint32_t TerrainDrawWireframe(uint32_t handle, uint32_t view, uint32_t texture_factor)
{
	uint32_t cell_node = 0, d3_d_dirty_flags = 0, d3_d_dirty_flags_2 = 0, eax = 0, ebp = 0, ecx = 0, edx = 0, esi = 0, factor = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, terrain_cell_list_index = 0, vc_terrain = 0;
	uint32_t texture_factor_3 = 0;

	texture_factor_3 = texture_factor;
	eax = handle;
	ebp = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebp || (eax & ~0xFFFFFFu) != 0u)
			vc_terrain = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(eax >> 16)));
			vcObjectCacheData = eax;
			vc_terrain = eax;
		}
	}
	else
		vc_terrain = vcObjectCacheData;
	if (TerrainCellNodeNext == TerrainCellNodePool_VA)
		return eax;
	RenderMaterialBind(ebp, view, &ignored, &ignored_2);
	LightEnableFromObjectLists(ebp, ebp, ebp);
	TransformSetOrDefault(ebp);
	TextureStageBind(0u, ebp, ebp);
	esi = 1u;
	TextureStageBind(ignored_3, ebp, 1u);
	ecx = 0x800u;
	if (vcRenderTextureStageStates(14) != 1u)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(14) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(14) = esi;
	}
	eax = 3u;
	if (vcRenderTextureStageStates(15) != 3u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(15) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(15) = eax;
	}
	if (vcRenderTextureStageStates(12) != eax)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(12) = eax;
	}
	factor = texture_factor_3;
	if (factor != vcRenderStates(148))
	{
		vcRenderStates(148) = factor;
		x86_call(D3DDevice_SetRenderState_TextureFactor, 0x0012D633u, 1, factor);
	}
	eax = 0x1B01u;
	if (vcRenderStates(139) != 0x1B01u)
	{
		vcRenderStates(139) = eax;
		x86_call(D3DDevice_SetRenderState_FillMode, 0x0012D64Du, 1, eax);
	}
	if (vcRenderStates(64) != ebp)
	{
		vcRenderStates(64) = ebp;
		g_ecx = 0x4035Cu;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0012D667u, 0);
	}
	esi = 2u;
	if (vcRenderStates(149) != 2u)
	{
		vcRenderStates(149) = esi;
		x86_call(D3DDevice_SetRenderState_ZBias, 0x0012D681u, 1, esi);
	}
	VertexShaderSetCurrent(0x2C2u, &ignored, &ignored_2);
	VertexStreamSourceSetCached(VertexBufferGlobal, 0x24u);
	terrain_cell_list_index = 0u;
	if ((int32_t)ebp < vcTerrain_object_count(vc_terrain))
	{
		do
		{
			cell_node = TerrainCellLists(terrain_cell_list_index);
			if (cell_node != ebp)
			{
				do
				{
					x86_call(D3DDevice_SetIndices, 0x0012D6C9u, 2, ebp, MEM32(cell_node));
					x86_call(D3DDevice_DrawIndexedVertices, 0x0012D6D7u, 3, 6u, 0x2Eu, TerrainPatchStripIndices_VA);
					cell_node = MEM32(cell_node + 4u);
				} while (cell_node != ebp);
			}
			terrain_cell_list_index++;
		} while ((int32_t)terrain_cell_list_index < vcTerrain_object_count(vc_terrain));
		esi = 2u;
	}
	if (vcRenderStates(149) != ebp)
	{
		vcRenderStates(149) = ebp;
		x86_call(D3DDevice_SetRenderState_ZBias, 0x0012D703u, 1, ebp);
	}
	edx = 1u;
	if (vcRenderStates(64) != 1u)
	{
		vcRenderStates(64) = edx;
		g_ecx = 0x4035Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x0012D721u, 0);
	}
	eax = 0x1B02u;
	if (vcRenderStates(139) != 0x1B02u)
	{
		vcRenderStates(139) = eax;
		x86_call(D3DDevice_SetRenderState_FillMode, 0x0012D73Bu, 1, eax);
	}
	ecx = 0x800u;
	if (vcRenderTextureStageStates(14) != esi)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(14) = esi;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(14) = esi;
	}
	if (vcRenderTextureStageStates(15) != ebp)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(15) = ebp;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__TextureState(15) = ebp;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(12) != 4u)
	{
		d3_d_dirty_flags_2 = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags_2;
		D3D__TextureState(12) = eax;
	}
	return eax;
}

typedef volatile struct
{
	float at_0;
	uint8_t gap_4[4];
	float at_8;
	float at_C;
	uint8_t gap_10[4];
	float at_14;
} TerrainDrawTilesInBox_Locals;

/* Converts two points to a clamped grid cell range and draws a triangle fan for each flagged cell with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
uint32_t TerrainDrawTilesInBox(uint32_t handle, uint32_t box)
{
	TerrainDrawTilesInBox_Locals *local = NULL;
	uint32_t box_max_ptr = 0, cell_min_ptr = 0, column = 0, eax = 0, frame = 0, handle_terrain = 0, ignored = 0, ignored_2 = 0, last_row = 0, level_box = 0, origin_ptr = 0, row = 0, terrain_origin = 0, tile_index = 0, vc_terrain = 0, vc_terrain_2 = 0, vc_terrain_handle = 0;
	uint32_t stack_1FFFFC = 0, stack = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (TerrainDrawTilesInBox_Locals *)XBOX_PTR(frame);
	vc_terrain_handle = handle;
	if (vc_terrain_handle != vcObjectCacheHandle)
	{
		if (vc_terrain_handle == 0u || (vc_terrain_handle & ~0xFFFFFFu) != 0u)
			handle_terrain = 0u;
		else
		{
			vcObjectCacheHandle = vc_terrain_handle;
			vc_terrain = MEM32((vc_terrain_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_terrain_handle >> 16)));
			vcObjectCacheData = vc_terrain;
			handle_terrain = vc_terrain;
		}
	}
	else
		handle_terrain = vcObjectCacheData;
	terrain_origin = handle_terrain + 0x264F8u;
	level_box = box;
	origin_ptr = terrain_origin;
	cell_min_ptr = frame;
	t1 = x87_round(x87_round((double)LevelBox_min_y(level_box) - (double)Vector3_y(origin_ptr)) * (double)TerrainMeshWorldToCell(1));
	t2 = x87_round(x87_round((double)LevelBox_min_z(level_box) - (double)Vector3_z(origin_ptr)) * (double)TerrainMeshWorldToCell(2));
	Vector3_x(cell_min_ptr) = (float)x87_round(x87_round((double)LevelBox_min_x(level_box) - (double)Vector3_x(origin_ptr)) * (double)TerrainMeshWorldToCell(0));
	Vector3_z(cell_min_ptr) = (float)t2;
	Vector3_y(cell_min_ptr) = (float)t1;
	box_max_ptr = box + 0xCu;
	origin_ptr = terrain_origin;
	eax = frame + 0xCu;
	t3 = x87_round(x87_round((double)Vector3_y(box_max_ptr) - (double)Vector3_y(origin_ptr)) * (double)TerrainMeshWorldToCell(1));
	t4 = x87_round(x87_round((double)Vector3_z(box_max_ptr) - (double)Vector3_z(origin_ptr)) * (double)TerrainMeshWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round((double)Vector3_x(box_max_ptr) - (double)Vector3_x(origin_ptr)) * (double)TerrainMeshWorldToCell(0));
	MEMF(eax + 8u) = (float)t4;
	MEMF(eax + 4u) = (float)t3;
	f0 = (double)local->at_0;
	t5 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
	if (f0 < t5)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = (double)local->at_8;
	t6 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
	if (f0 < t6)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack_1FFFFC = float_to_bits((float)(double)(int32_t)vcTerrain_grid_width(handle_terrain));
	f0 = (double)local->at_0;
	t7 = x87_float(stack_1FFFFC);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
	if (f0 > t7)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack = float_to_bits((float)(double)(int32_t)vcTerrain_grid_height(handle_terrain));
	f0 = (double)local->at_8;
	t8 = x87_float(stack);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
	if (f0 > t8)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = (double)local->at_C;
	t9 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t9, 0u);
	if (f0 < t9)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = (double)local->at_14;
	t10 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t10, 0u);
	if (f0 < t10)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = (double)local->at_C;
	t11 = x87_float(stack_1FFFFC);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t11, 0u);
	if (f0 > t11)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = (double)local->at_14;
	t12 = x87_float(stack);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t12, 0u);
	if (f0 > t12)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	column = (int32_t)x87_ftol((double)local->at_0) >> 2;
	row = (int32_t)x87_ftol((double)local->at_8) >> 2;
	stack_1FFFFC = row;
	stack = (int32_t)x87_ftol((double)local->at_C) >> 2;
	last_row = (int32_t)x87_ftol((double)local->at_14) >> 2;
	TransformSetOrDefault(0u);
	VertexShaderSetCurrent(0x2C2u, &ignored, &ignored_2);
	VertexStreamSourceSetCached(VertexBufferGlobal, 0x24u);
	eax = stack;
	if ((int32_t)eax < (int32_t)column)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	vc_terrain_2 = TerrainDrawing;
	for (;;)
	{
		if ((int32_t)stack_1FFFFC <= (int32_t)last_row)
		{
			do
			{
				if (vcTerrain_objects(handle_terrain)[MEM8(vc_terrain_2 + (shl32(row, (int)(vcTerrain_tile_depth(vc_terrain_2) & 0x1Fu)) + column) * 2u + 0x20528u) & 0x3Fu] != 0u)
				{
					tile_index = shl32(row, (int)(vcTerrain_tile_depth(handle_terrain) & 0x1Fu)) + column;
					if (vcTerrain_tile_planes(handle_terrain)[(int32_t)tile_index] != 0u)
					{
						x86_call(D3DDevice_SetIndices, 0x0012DA15u, 2, 0u, tile_index * 0x19u);
						x86_call(D3DDevice_DrawIndexedVertices, 0x0012DA23u, 3, 6u, 0x2Eu, TerrainPatchStripIndices_VA);
						vc_terrain_2 = TerrainDrawing;
					}
				}
				row++;
			} while ((int32_t)row <= (int32_t)last_row);
		}
		eax = stack;
		column++;
		if ((int32_t)eax < (int32_t)column)
			break;
		row = stack_1FFFFC;
	}
	g_esp = g_esp + 0x18u;
	return eax;
}

typedef volatile struct
{
	float at_0[2];
	union { uint32_t u; float f; } z_bits;
	float at_C[2];
	union { uint32_t u; float f; } z_bits_2;
	float at_18[6];
} TerrainCellComputeCornerPoints_Locals;

/* reads TerrainGetCellValue at the four corners of a terrain cell, rounds the corner heights and
   transforms the four corner points with vcObjectTransformPoint into the two output structures. */
void TerrainCellComputeCornerPoints(uint32_t handle, uint32_t column, uint32_t row, uint32_t triangle_a, uint32_t triangle_b)
{
	TerrainCellComputeCornerPoints_Locals *local = NULL;
	uint32_t cell_row = 0, cell_value = 0, column_2 = 0, frame = 0, next_column = 0, point_ptr = 0, points_left = 0, triangle_corners = 0, vc_terrain_handle = 0, z_bits = 0;
	uint32_t cell_value_2 = 0;
	float stack = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, stack_48 = 0;
	uint32_t t2 = 0;
	float x_2 = 0, x_3 = 0, y = 0, y_2 = 0, z = 0, z_2 = 0, z_bits_2 = 0, z_bits_3 = 0;
	double f0 = 0, f1 = 0, x = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (TerrainCellComputeCornerPoints_Locals *)XBOX_PTR(frame);
	column_2 = column;
	stack_44 = (float)(double)(int32_t)column;
	f0 = (double)(int32_t)row;
	vc_terrain_handle = handle;
	cell_row = row;
	stack_48 = (float)f0;
	cell_value = TerrainGetCellValue(vc_terrain_handle, column_2, cell_row);
	next_column = column_2 + 1u;
	stack_40 = (float)(double)(int32_t)(uint8_t)cell_value;
	cell_value = TerrainGetCellValue(vc_terrain_handle, next_column, cell_row);
	cell_row++;
	stack_3C = (float)(double)(int32_t)(uint8_t)cell_value;
	cell_value = TerrainGetCellValue(vc_terrain_handle, next_column, cell_row);
	stack = (float)(double)(int32_t)(uint8_t)cell_value;
	cell_value = TerrainGetCellValue(vc_terrain_handle, column_2, cell_row);
	cell_value_2 = (uint8_t)cell_value;
	z_bits = float_to_bits(stack_48);
	local->at_0[0] = stack_44;
	local->at_0[1] = stack_40;
	f1 = x87_round(stack_44 + 1.0);
	local->z_bits.u = z_bits;
	local->at_C[0] = (float)f1;
	local->at_C[1] = stack_3C;
	local->at_18[0] = (float)f1;
	f1 = x87_round(stack_48 + 1.0);
	local->z_bits_2.u = z_bits;
	local->at_18[1] = stack;
	local->at_18[3] = stack_44;
	local->at_18[2] = (float)f1;
	point_ptr = frame;
	t1 = f1;
	points_left = 4u;
	local->at_18[4] = (float)(double)(int32_t)cell_value_2;
	local->at_18[5] = (float)t1;
	do
	{
		vcObjectTransformPoint(vc_terrain_handle, point_ptr, point_ptr);
		point_ptr += 0xCu;
		t2 = points_left;
		points_left = t2 - 1u;
	} while (t2 != 1u);
	triangle_corners = triangle_a;
	y = local->at_0[1];
	Vector3_x(TriangleCorners_c_VA(triangle_corners)) = (float)(double)local->at_0[0];
	z_bits_3 = local->z_bits.f;
	x = (double)local->at_C[0];
	Vector3_y(TriangleCorners_c_VA(triangle_corners)) = y;
	x_2 = local->at_C[0];
	Vector3_z(TriangleCorners_c_VA(triangle_corners)) = z_bits_3;
	y_2 = local->at_C[1];
	Vector3_x(TriangleCorners_b_VA(triangle_corners)) = x_2;
	z_bits_2 = local->z_bits_2.f;
	Vector3_y(TriangleCorners_b_VA(triangle_corners)) = y_2;
	x_3 = local->at_18[3];
	Vector3_z(TriangleCorners_b_VA(triangle_corners)) = z_bits_2;
	y = local->at_18[4];
	Vector3_x(TriangleCorners_a_VA(triangle_corners)) = x_3;
	z_2 = local->at_18[5];
	Vector3_y(TriangleCorners_a_VA(triangle_corners)) = y;
	y = local->at_C[1];
	Vector3_z(TriangleCorners_a_VA(triangle_corners)) = z_2;
	triangle_corners = triangle_b;
	z_bits_3 = local->z_bits_2.f;
	Vector3_x(TriangleCorners_c_VA(triangle_corners)) = (float)x;
	Vector3_y(TriangleCorners_c_VA(triangle_corners)) = y;
	x_2 = local->at_18[0];
	Vector3_z(TriangleCorners_c_VA(triangle_corners)) = z_bits_3;
	y_2 = local->at_18[1];
	Vector3_x(TriangleCorners_b_VA(triangle_corners)) = x_2;
	z = local->at_18[2];
	Vector3_y(TriangleCorners_b_VA(triangle_corners)) = y_2;
	x_3 = local->at_18[3];
	Vector3_z(TriangleCorners_b_VA(triangle_corners)) = z;
	y = local->at_18[4];
	Vector3_x(TriangleCorners_a_VA(triangle_corners)) = x_3;
	z_2 = local->at_18[5];
	Vector3_y(TriangleCorners_a_VA(triangle_corners)) = y;
	Vector3_z(TriangleCorners_a_VA(triangle_corners)) = z_2;
	g_esp = g_esp + 0x30u;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C;
	uint32_t at_10[16];
} TerrainDrawCellObjects_Locals;

/* Draws a node's indexed geometry with a distance-based fade: enables lights via
   LightEnableFromObjectLists, computes the alpha, sets render state 148 through vcRenderStates, binds
   the vertex buffer with VertexBufferSetStream and the transform with TransformSetOrDefault, then
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices per entry, ending with
   vcRenderRestoreStateStacks. */
uint32_t TerrainDrawCellObjects(uint32_t camera, uint32_t item)
{
	TerrainDrawCellObjects_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t cached_data = 0, cached_handle = 0, camera_2 = 0, distance_ptr = 0, draw_record = 0, eax = 0, entries = 0, entry_ptr = 0, forward_ptr = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_4 = 0, level_count = 0, lod_data = 0, lod_data_2 = 0, lod_data_3 = 0, lod_entry = 0, lod_handle = 0, material_ptr = 0, mesh_data = 0, mesh_handle = 0, object = 0, object_type = 0, offset_ptr = 0, part_index = 0, placement_count = 0, placement_ptr = 0, placement_ptr_2 = 0, point_ptr = 0, position_ptr = 0, sort_handle = 0, stack_top = 0, texture_factor = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, vc_terrain = 0;
	uint32_t stack = 0, texture_factor_3 = 0, stack_60 = 0, stack_64 = 0, part_index_2 = 0, stack_6C = 0, stack_70 = 0, stack_74 = 0, vc_terrain_2 = 0, stack_84 = 0, lod_data_4 = 0, item_2 = 0, camera_4 = 0;
	float stack_5C = 0, stack_78 = 0, stack_7C = 0;
	uint32_t t3 = 0;
	double f0 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	local = (TerrainDrawCellObjects_Locals *)XBOX_PTR(frame);
	camera_4 = camera;
	item_2 = item;
	cached_handle = vcObjectCacheHandle;
	draw_record = item;
	object = DrawRecord_object(draw_record);
	if (object != cached_handle)
	{
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
		{
			cached_data = vcObjectCacheData;
			vc_terrain_2 = 0u;
		}
		else
		{
			cached_handle = object;
			vc_class = vcClassByType(object >> 16);
			vcObjectCacheHandle = cached_handle;
			cached_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_data;
			vc_terrain_2 = cached_data;
		}
		vc_terrain = vc_terrain_2;
	}
	else
	{
		cached_data = vcObjectCacheData;
		vc_terrain = cached_data;
		vc_terrain_2 = vc_terrain;
	}
	part_index = ((uint16_t)(DrawRecord_part(draw_record) >> 16));
	object_type = ((uint16_t)DrawRecord_part(draw_record));
	part_index_2 = part_index;
	mesh_handle = MEM32(vc_terrain + object_type * 4u + 0x2A528u);
	stack_74 = object_type;
	if (mesh_handle != cached_handle)
	{
		if (mesh_handle == 0u || (mesh_handle & ~0xFFFFFFu) != 0u)
			mesh_data = 0u;
		else
		{
			cached_handle = mesh_handle;
			vc_class = vcClassByType(mesh_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			cached_data = MEM32((mesh_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_data;
			mesh_data = cached_data;
		}
	}
	else
		mesh_data = cached_data;
	eax = MEM32(vc_terrain + object_type * 4u + 0x2A628u);
	stack_70 = eax;
	if (MEM32(mesh_data + 0x13Cu) == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x50u;
		return eax;
	}
	lod_handle = MEM32(mesh_data + 8u);
	if (lod_handle != cached_handle)
	{
		if (lod_handle == 0u || (lod_handle & ~0xFFFFFFu) != 0u)
			lod_data_4 = 0u;
		else
		{
			cached_handle = lod_handle;
			vc_class = vcClassByType(lod_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			cached_data = MEM32((lod_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = cached_data;
			lod_data_4 = cached_data;
		}
		lod_data_2 = lod_data_4;
	}
	else
	{
		lod_data_2 = cached_data;
		lod_data_4 = lod_data_2;
	}
	level_count = MEM32(lod_data_2 + 8u);
	f0 = FLOAT_AT(lod_data_2 + level_count * 4u + 0x14u);
	stack_78 = (float)f0;
	if (!(f0 > -1.0))
		stack_84 = 0u;
	else if ((int32_t)level_count <= 1)
		stack_84 = float_to_bits((float)x87_round(stack_78 * 0.5));
	else
		stack_84 = float_to_bits((float)x87_round(stack_78 - x87_round(FLOAT_AT(lod_data_2 + level_count * 4u + 0x10u) * 0.5)));
	material_ptr = mesh_data + part_index_2 * 9u * 4u + 0xCu;
	vc_object_cache_handle = MEM32(material_ptr);
	if (vc_object_cache_handle != cached_handle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			stack_6C = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			stack_6C = vc_object_cache_data;
		}
	}
	else
		stack_6C = cached_data;
	camera_2 = camera;
	RenderMaterialBind(material_ptr, camera_2, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	sort_handle = DrawRecord_sort_handle(item_2);
	local->at_10[0] = 0x3F800000u;
	local->at_10[1] = 0u;
	local->at_10[2] = 0u;
	local->at_10[3] = 0u;
	local->at_10[4] = 0u;
	local->at_10[5] = 0x3F800000u;
	local->at_10[6] = 0u;
	local->at_10[7] = 0u;
	local->at_10[8] = 0u;
	local->at_10[9] = 0u;
	local->at_10[10] = 0x3F800000u;
	local->at_10[11] = 0u;
	local->at_10[12] = 0u;
	local->at_10[13] = 0u;
	local->at_10[14] = 0u;
	local->at_10[15] = 0x3F800000u;
	MeshSetTextureFactor(sort_handle, 0x3F800000u);
	placement_count = MEM16(vc_terrain + stack_74 * 2u + 0x2A728u);
	if ((int32_t)placement_count <= 0)
	{
		g_esp = g_esp + 0x50u;
		vcRenderRestoreStateStacks(&stack_top, &ignored_2, &ignored_4);
		return stack_top;
	}
	local->at_C = mesh_data + 0x12Cu;
	stack = frame;
	stack_64 = camera_2 + 0x290u;
	stack_60 = frame;
	stack_74 = placement_count;
	for (;;)
	{
		placement_ptr = ((uint32_t)MEM16(stack_70) << 4) + MEM32(vc_terrain + 0x2A7A8u);
		offset_ptr = local->at_C;
		placement_ptr_2 = placement_ptr;
		position_ptr = stack;
		y = x87_round((double)Vector3_y(offset_ptr) + (double)Vector3_y(placement_ptr_2));
		t1 = x87_round((double)Vector3_z(offset_ptr) + (double)Vector3_z(placement_ptr_2));
		Vector3_x(position_ptr) = (float)x87_round((double)Vector3_x(offset_ptr) + (double)Vector3_x(placement_ptr_2));
		Vector3_y(position_ptr) = (float)y;
		Vector3_z(position_ptr) = (float)t1;
		forward_ptr = stack_64;
		point_ptr = stack_60;
		t2 = x87_round((double)Vector3_z(forward_ptr) * (double)Vector3_z(point_ptr));
		stack_5C = (float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(forward_ptr) * (double)Vector3_y(point_ptr)) + x87_round((double)Vector3_x(forward_ptr) * (double)Vector3_x(point_ptr))));
		lod_data_3 = lod_data_4;
		lod_entry = 0u;
		i = 0u;
		f0 = x87_round(x87_round(stack_5C - FLOAT_AT(stack_64 + 0xCu)) * (double)Camera_field_of_view(camera_2));
		level_count = MEM32(lod_data_3 + 8u);
		stack_7C = (float)f0;
		if ((int32_t)level_count > 0)
		{
			distance_ptr = lod_data_3 + 0x18u;
			do
			{
				if (FLOAT_AT(distance_ptr) < 0.0f || FLOAT_AT(distance_ptr) > stack_7C)
					break;
				lod_entry += MEM32(mesh_data + 4u);
				distance_ptr += 4u;
				i++;
			} while ((int32_t)i < (int32_t)level_count);
		}
		lod_data = lod_data_4;
		if ((int32_t)lod_entry < (int32_t)MEM32(lod_data + 0xCu))
		{
			entries = MEM32(lod_data + 0x7Cu);
			lod_entry = (part_index_2 + lod_entry) * 3u;
			entry_ptr = entries + lod_entry * 8u;
			if (MEM32(entries + lod_entry * 8u + 0xCu) != 0u)
			{
				if (!(x87_float(stack_84) > 0.0f) || !(stack_7C > x87_float(stack_84)))
				{
					texture_factor = 0xFFFFFFFFu;
					zero = vcRenderStates(148) + 1u == 0u;
				}
				else
				{
					texture_factor = (x87_ftol(x87_round(x87_round(x87_round(1.0 - x87_round(x87_round(stack_7C - x87_float(stack_84)) / x87_round(stack_78 - x87_float(stack_84)))) * FLOAT_AT(stack_6C + 0x30u)) * 255.0)) << 24) | (texture_factor_3 & 0xFFFFFFu);
					texture_factor_3 = texture_factor;
					zero = texture_factor - vcRenderStates(148) == 0u;
				}
				if (zero == 0u)
				{
					vcRenderStates(148) = texture_factor;
					x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00135E0Eu, 1, texture_factor);
				}
				VertexBufferSetStream(MEM32(mesh_data + 0x13Cu));
				local->at_10[12] = MEM32(placement_ptr);
				local->at_10[13] = MEM32(placement_ptr + 4u);
				local->at_10[14] = MEM32(placement_ptr + 8u);
				TransformSetOrDefault(frame + 0x10u);
				x86_call(D3DDevice_SetIndices, 0x00135E56u, 2, 0u, MEM32(mesh_data + 0x140u) + MEM32(entry_ptr));
				x86_call(D3DDevice_DrawIndexedVertices, 0x00135E65u, 3, 5u, MEM32(entry_ptr + 0x10u), MEM32(entry_ptr + 0x14u));
			}
		}
		t3 = stack_74;
		stack_70 = stack_70 + 2u;
		stack_74 = t3 - 1u;
		if (t3 == 1u)
			break;
		vc_terrain = vc_terrain_2;
		camera_2 = camera_4;
	}
	g_esp = g_esp + 0x50u;
	vcRenderRestoreStateStacks(&stack_top, &ignored_2, &ignored_4);
	return stack_top;
}

void TerrainBuildIndexLists_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainBuildIndexLists(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_Destroy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_Reload(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainCellMaxHeight_entry(void)
{
	g_eax = TerrainCellMaxHeight(g_eax, g_edx, g_esi);
	g_esp += 4u;
}

void TerrainMeshBoundingSphereSetFromBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TerrainMeshBoundingSphereSetFromBox(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoxBuildFromThreePoints_entry(void)
{
	g_eax = BoxBuildFromThreePoints(g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TerrainCellToWorld_entry(void)
{
	TerrainCellToWorld(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TerrainGridCellInitWorldCorners_entry(void)
{
	g_eax = TerrainGridCellInitWorldCorners(g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TerrainGridSampleHeightAndNormal_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	double f0_out;
	TerrainGridSampleHeightAndNormal(g_ecx, g_edx, g_esi, g_edi, ARG32(0), &eax_out, &ebx_out, &f0_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void TerrainBuildMinMaxHeightGrid_entry(void)
{
	g_eax = TerrainBuildMinMaxHeightGrid(g_ecx, g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void vcTerrain_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainDecalsReset_entry(void)
{
	g_eax = TerrainDecalsReset(ARG32(0));
	g_esp += 4u;
}

void TerrainCellMeshRayTest_entry(void)
{
	g_eax = TerrainCellMeshRayTest(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void GridLineSweepTest_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GridLineSweepTest(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CachedObjectLineSweepTest_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CachedObjectLineSweepTest(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeightmapSweepFindClosestHit_entry(void)
{
	g_eax = HeightmapSweepFindClosestHit(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TerrainBuildRenderObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainBuildRenderObjects(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainGetCellValue_entry(void)
{
	g_eax = TerrainGetCellValue(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TerrainSetObjectCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainSetObjectCount(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainInitGrid_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TerrainInitGrid(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainBoxCoversDrawnTile_entry(void)
{
	g_eax = TerrainBoxCoversDrawnTile(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TerrainGetHeightAtPoint_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	double f0_out;
	TerrainGetHeightAtPoint(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ebx_out, &esi_out, &f0_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esi = esi_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void TerrainWorldToGrid_entry(void)
{
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	TerrainWorldToGrid(ARG32(0), ARG32(1), ARG32(2), &ecx_out, &edx_out);
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void TerrainMeshWriteVertexColors_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainMeshWriteVertexColors(g_ebx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_InUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcTerrain_InUse(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcTerrain_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcTerrain_Register(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainQueueTile_entry(void)
{
	g_eax = TerrainQueueTile(g_eax, g_edi, ARG32(0));
	g_esp += 4u;
}

void TerrainBoundingSphereSetFromBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TerrainBoundingSphereSetFromBox(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainGetWorldPosition_entry(void)
{
	TerrainGetWorldPosition(g_edx, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TriangleComputeNormal_entry(void)
{
	TriangleComputeNormal(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TerrainCellComputeTriangleNormal_entry(void)
{
	TerrainCellComputeTriangleNormal(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TerrainVertexComputeNormal_entry(void)
{
	TerrainVertexComputeNormal(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TerrainMeshBuildVertexBuffer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TerrainMeshBuildVertexBuffer(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainBuildMeshVertexBuffers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainBuildMeshVertexBuffers(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainTileVertexSet_entry(void)
{
	TerrainTileVertexSet(g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TerrainBuildRenderTreeNode_entry(void)
{
	g_eax = TerrainBuildRenderTreeNode(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TerrainBuildRenderTree_entry(void)
{
	g_eax = TerrainBuildRenderTree(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectDrawWithTrail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectDrawWithTrail(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainDrawWireframe_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainDrawWireframe(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainDrawTilesInBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainDrawTilesInBox(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TerrainCellComputeCornerPoints_entry(void)
{
	TerrainCellComputeCornerPoints(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TerrainDrawCellObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TerrainDrawCellObjects(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
