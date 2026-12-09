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
uint32_t TerrainBuildIndexLists(uint32_t edx, uint32_t release_old)
{
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ptr = 0, size = 0;
	uint32_t saved_release_old = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	saved_release_old = release_old;
	ebx = edx + 0x2A728u;
	x86_rep_stos32(ebx, 0u, 0x20u);
	eax = vcTerrain_tiles_across(edx);
	eax = eax * eax;
	if ((int32_t)eax > 0)
	{
		edi = edx + 0x2652Au;
		ebp = eax;
		do
		{
			esi = MEM16(edi - 2u);
			eax = ((uint32_t)MEM16(edi) << 4) + vcTerrain_cells(edx);
			if (esi != 0u)
			{
				ecx = eax + 0xCu;
				do
				{
					eax = MEM32(ecx);
					MEM16(edx + eax * 2u + 0x2A728u) = MEM16(edx + eax * 2u + 0x2A728u) + 1u;
					t1 = esi;
					esi = t1 - 1u;
					ecx += 0x10u;
				} while (t1 != 1u);
			}
			t2 = ebp;
			ebp = t2 - 1u;
			edi += 4u;
		} while (t2 != 1u);
	}
	edi = ebx;
	esi = edx + 0x2A628u;
	ebx = 0x40u;
	do
	{
		eax = saved_release_old;
		if (eax != 0u)
		{
			eax = MEM32(esi);
			if (eax != 0u)
			{
				ptr = eax;
				g_edx = edx;
				x86_call(crt_free, 0x00122D04u, 1, ptr);
				eax = g_eax;
				ignored = g_ecx;
				edx = g_edx;
			}
		}
		eax = (eax & ~0xFFFFu) | MEM16(edi);
		if ((uint16_t)eax == 0u)
			MEM32(esi) = 0u;
		else
		{
			size = 2u;
			count = (uint16_t)eax;
			g_edx = edx;
			x86_call(crt_calloc, 0x00122D1Au, 2, count, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
			MEM32(esi) = eax;
		}
		esi += 4u;
		t3 = ebx;
		ebx = t3 - 1u;
		edi += 2u;
	} while (t3 != 1u);
	return eax;
}

/* The create callback of vcTerrain: allocates its 0x2A7B0 bytes, zeroed, starts its scene object
   (vcSceneObjectInit, flags 0x14) and gives it a decal manager (+0x2A7AC, a vcObject of class 0x1F) with
   three groups of scorch decals, whose textures are FxScorch03, FxScorch04 and FxScorch05
   (DecalGroupSet, DecalGroupSetTexture). */
uint32_t vcTerrain_Create(uint32_t edx, uint32_t handle)
{
	uint32_t arg3 = 0, arg4 = 0, color = 0, count = 0, decal_mgr = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, flags = 0, group = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, life_ms = 0, name = 0, object = 0, size = 0, size_2 = 0, terrain = 0, texture = 0, type = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x2A7B0u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00122D50u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x14u;
	object = esi;
	handle = saved_handle;
	x86_call(vcSceneObjectInit_entry, 0x00122D5Fu, 3, handle, object, flags);
	name = FxScorch03TgaText_VA;
	type = 1u;
	eax = x86_call(vcObjectGet_entry, 0x00122D6Bu, 2, type, name);
	name = FxScorch04TgaText_VA;
	type = 1u;
	edi = eax;
	eax = x86_call(vcObjectGet_entry, 0x00122D79u, 2, type, name);
	name = FxScorch05TgaText_VA;
	type = 1u;
	ebx = eax;
	eax = x86_call(vcObjectGet_entry, 0x00122D87u, 2, type, name);
	type = 0x1Fu;
	ebp = eax;
	x86_call(vcObjectCreate_entry, 0x00122D90u, 1, type);
	eax = g_eax;
	ignored_2 = g_edx;
	terrain = saved_handle;
	decal_mgr = eax;
	MEM32(esi + 0x2A7ACu) = eax;
	DecalMgrSetTerrain(decal_mgr, terrain);
	size_2 = 0x40900000u;
	life_ms = 0x2710u;
	arg4 = 0x32u;
	arg3 = 0xBB8u;
	color = 0xFFFFFFu;
	group = 0u;
	decal_mgr = MEM32(esi + 0x2A7ACu);
	DecalGroupSet(decal_mgr, group, color, arg3, arg4, life_ms, size_2);
	size_2 = 0x41A00000u;
	life_ms = 0x3A98u;
	arg4 = 0x3E8u;
	arg3 = 0x1388u;
	color = 0xFFFFFFu;
	group = 1u;
	decal_mgr = MEM32(esi + 0x2A7ACu);
	DecalGroupSet(decal_mgr, group, color, arg3, arg4, life_ms, size_2);
	size_2 = 0x40C00000u;
	life_ms = 0x2710u;
	arg4 = 0x32u;
	arg3 = 0xBB8u;
	color = 0xFFFFFFu;
	group = 2u;
	decal_mgr = MEM32(esi + 0x2A7ACu);
	DecalGroupSet(decal_mgr, group, color, arg3, arg4, life_ms, size_2);
	texture = edi;
	group = 0u;
	decal_mgr = MEM32(esi + 0x2A7ACu);
	DecalGroupSetTexture(decal_mgr, group, texture);
	texture = ebx;
	group = 1u;
	decal_mgr = MEM32(esi + 0x2A7ACu);
	DecalGroupSetTexture(decal_mgr, group, texture);
	texture = ebp;
	group = 2u;
	decal_mgr = MEM32(esi + 0x2A7ACu);
	DecalGroupSetTexture(decal_mgr, group, texture);
	handle = edi;
	x86_call(vcObjectRelease_entry, 0x00122E49u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = ebx;
	x86_call(vcObjectRelease_entry, 0x00122E4Fu, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = ebp;
	x86_call(vcObjectRelease_entry, 0x00122E55u, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	eax = esi;
	return eax;
}

/* The destroy callback of vcTerrain: lets go of its decal manager (+0x2A7AC), the objects it holds
   (count at +0xE4, list at +0x263E8) and its other objects, takes it out of the scene and frees the
   record. */
uint32_t vcTerrain_Destroy(uint32_t handle, uint32_t terrain)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, ptr = 0;
	uint32_t saved_handle = 0;
	uint32_t t1 = 0;

	saved_handle = handle;
	esi = terrain;
	handle = vcTerrain_decal_manager(esi);
	x86_call(vcObjectRelease_entry, 0x00122E73u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	edi = 0u;
	if (vcTerrain_object_count(esi) > 0)
	{
		ebx = esi + 0x263E8u;
		do
		{
			handle = MEM32(ebx);
			x86_call(vcObjectRelease_entry, 0x00122E90u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			edi++;
			ebx += 4u;
		} while ((int32_t)edi < vcTerrain_object_count(esi));
	}
	edx = vcTerrain_base_object(esi);
	handle = edx;
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x00122EADu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edi = 0u;
	if (vcTerrain_mesh_count(esi) > 0)
	{
		ebx = esi + 0x2A528u;
		do
		{
			handle = MEM32(ebx);
			g_edx = edx;
			x86_call(vcObjectRelease_entry, 0x00122ECAu, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			edi++;
			ebx += 4u;
		} while ((int32_t)edi < vcTerrain_mesh_count(esi));
	}
	ptr = vcTerrain_cells(esi);
	g_edx = edx;
	x86_call(crt_free, 0x00122EE7u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edi = esi + 0x2A628u;
	ebx = 0x40u;
	do
	{
		eax = MEM32(edi);
		if (eax != 0u)
		{
			ptr = eax;
			g_edx = edx;
			x86_call(crt_free, 0x00122F01u, 1, ptr);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
		}
		edi += 4u;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	edx = saved_handle;
	object = esi;
	handle = edx;
	g_edx = edx;
	x86_call(vcSceneObjectRemove_entry, 0x00122F15u, 2, handle, object);
	edx = g_edx;
	ptr = esi;
	g_edx = edx;
	x86_call(crt_free, 0x00122F1Bu, 1, ptr);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The collect callback of vcTerrain: collects each object in its list (+0x263E8), the one at +0x264E8
   and each of the rest (+0x2A528) and hands back the changed bits it was given with theirs. */
uint32_t vcTerrain_Collect(uint32_t terrain, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, list_2 = 0;

	esi = terrain;
	ebx = 0u;
	edi = changed;
	if (vcTerrain_object_count(esi) <= 0)
	{
		list_2 = list;
		handle = vcTerrain_base_object(esi);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00122F82u, 2, handle, list_2);
		edi |= eax;
		ebx = 0u;
		if (vcTerrain_mesh_count(esi) <= 0)
		{
			eax = edi;
			return eax;
		}
		ebp = esi + 0x2A528u;
		do
		{
			list_2 = list;
			handle = MEM32(ebp);
			eax = x86_call(vcObjectCollectChanged_entry, 0x00122FAEu, 2, handle, list_2);
			edi |= eax;
			ebx++;
			ebp += 4u;
		} while ((int32_t)ebx < vcTerrain_mesh_count(esi));
		eax = edi;
		return eax;
	}
	ebp = esi + 0x263E8u;
	do
	{
		list_2 = list;
		handle = MEM32(ebp);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00122F5Eu, 2, handle, list_2);
		edi |= eax;
		ebx++;
		ebp += 4u;
	} while ((int32_t)ebx < vcTerrain_object_count(esi));
	list_2 = list;
	handle = vcTerrain_base_object(esi);
	eax = x86_call(vcObjectCollectChanged_entry, 0x00122F82u, 2, handle, list_2);
	edi |= eax;
	ebx = 0u;
	if (vcTerrain_mesh_count(esi) <= 0)
	{
		eax = edi;
		return eax;
	}
	ebp = esi + 0x2A528u;
	do
	{
		list_2 = list;
		handle = MEM32(ebp);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00122FAEu, 2, handle, list_2);
		edi |= eax;
		ebx++;
		ebp += 4u;
	} while ((int32_t)ebx < vcTerrain_mesh_count(esi));
	eax = edi;
	return eax;
}

/* Hands back the size of a vcTerrain: 16 bytes for each of its cells' records (count at +0x26524) and
   for 0x2A7B more, and with a what to count the sizes of the objects it holds. */
uint32_t vcTerrain_GetSize(uint32_t terrain, uint32_t what)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, what_2 = 0;
	uint32_t stack_1FFFFC = 0;

	ebx = what;
	esi = terrain;
	edi = (vcTerrain_cell_count(esi) + 0x2A7Bu) << 4;
	if (ebx == 0u)
	{
		eax = edi;
		return eax;
	}
	ebp = 0u;
	if (vcTerrain_object_count(esi) <= 0)
	{
		what_2 = ebx;
		handle = vcTerrain_base_object(esi);
		eax = x86_call(vcObjectGetSize_entry, 0x00123045u, 2, handle, what_2);
		edi += eax;
		ebp = 0u;
		if (vcTerrain_mesh_count(esi) <= 0)
		{
			eax = edi;
			return eax;
		}
		ecx = esi + 0x2A528u;
		stack_1FFFFC = ecx;
		do
		{
			what_2 = ebx;
			handle = MEM32(ecx);
			eax = x86_call(vcObjectGetSize_entry, 0x0012306Du, 2, handle, what_2);
			edi += eax;
			ebp++;
			ecx = stack_1FFFFC + 4u;
			stack_1FFFFC = ecx;
		} while ((int32_t)ebp < vcTerrain_mesh_count(esi));
		eax = edi;
		return eax;
	}
	stack_1FFFFC = esi + 0x263E8u;
	do
	{
		what_2 = ebx;
		handle = MEM32(stack_1FFFFC);
		eax = x86_call(vcObjectGetSize_entry, 0x0012301Du, 2, handle, what_2);
		edi += eax;
		ebp++;
		stack_1FFFFC = stack_1FFFFC + 4u;
	} while ((int32_t)ebp < vcTerrain_object_count(esi));
	what_2 = ebx;
	handle = vcTerrain_base_object(esi);
	eax = x86_call(vcObjectGetSize_entry, 0x00123045u, 2, handle, what_2);
	edi += eax;
	ebp = 0u;
	if (vcTerrain_mesh_count(esi) <= 0)
	{
		eax = edi;
		return eax;
	}
	ecx = esi + 0x2A528u;
	stack_1FFFFC = ecx;
	do
	{
		what_2 = ebx;
		handle = MEM32(ecx);
		eax = x86_call(vcObjectGetSize_entry, 0x0012306Du, 2, handle, what_2);
		edi += eax;
		ebp++;
		ecx = stack_1FFFFC + 4u;
		stack_1FFFFC = ecx;
	} while ((int32_t)ebp < vcTerrain_mesh_count(esi));
	eax = edi;
	return eax;
}

/* The reload callback of vcTerrain: skips the fixed part of the file (0x2C bytes) and reloads each
   object in its list (+0x263E8). Hands back 1. */
uint32_t vcTerrain_Reload(uint32_t file, uint32_t version, uint32_t terrain)
{
	uint32_t bytes = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, handle = 0;

	edi = file;
	bytes = 0x2Cu;
	file_2 = edi;
	x86_call(vcFileSkip_entry, 0x001230A0u, 2, file_2, bytes);
	esi = terrain;
	ebx = 0u;
	if (vcTerrain_object_count(esi) > 0)
	{
		ebp = esi + 0x263E8u;
		do
		{
			handle = MEM32(ebp);
			file_2 = edi;
			x86_call(vcObjectReload_entry, 0x001230CAu, 2, file_2, handle);
			ebp += 4u;
			ebx++;
		} while ((int32_t)ebx < vcTerrain_object_count(esi));
	}
	handle = vcTerrain_base_object(esi);
	file_2 = edi;
	x86_call(vcObjectReload_entry, 0x001230E8u, 2, file_2, handle);
	ebx = vcTerrain_tiles_across(esi);
	edx = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)(shl32(1u, (int)(((uint32_t)vcTerrain_height_levels(esi) << 1) & 0x1Fu)) - 1u)) >> 32;
	bytes = (edx + (edx >> 31) + (uint32_t)vcTerrain_grid_height(esi) * vcTerrain_grid_width(esi) + ebx * ebx) * 2u + 0x400u;
	file_2 = edi;
	x86_call(vcFileSkip_entry, 0x00123130u, 2, file_2, bytes);
	if (version > 8u)
	{
		bytes = 0xCu;
		file_2 = edi;
		x86_call(vcFileSkip_entry, 0x00123144u, 2, file_2, bytes);
		ebx = 0u;
		if (vcTerrain_mesh_count(esi) > 0)
		{
			ebp = esi + 0x2A528u;
			do
			{
				handle = MEM32(ebp);
				file_2 = edi;
				x86_call(vcObjectReload_entry, 0x0012316Au, 2, file_2, handle);
				ebp += 4u;
				ebx++;
			} while ((int32_t)ebx < vcTerrain_mesh_count(esi));
		}
	}
	eax = 1u;
	return eax;
}

/* Returns the largest byte among the grid cell at (eax, esi) and its neighbours, indexing the grid edx
   by the shift at +0xD4 and the dimensions at +0xC0/+0xC4, as used by GridLineSweepTest. */
uint32_t TerrainCellMaxHeight(uint32_t eax, uint32_t edx, uint32_t esi)
{
	uint8_t ecx = 0;
	uint32_t eax_2 = 0, ebx = 0, edi = 0;

	ecx = (uint8_t)vcTerrain_width_log2(edx);
	ebx = eax;
	edi = shl32(eax, (int)(ecx & 0x1Fu)) + edx + esi + ebx;
	eax_2 = MEM8(edi + 0xE8u);
	if ((int32_t)(vcTerrain_grid_width(edx) - 1u) <= (int32_t)esi)
	{
		if ((int32_t)ebx < (int32_t)(vcTerrain_grid_height(edx) - 1u))
		{
			edi = ebx + 1u;
			if ((int32_t)eax_2 <= (int32_t)MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u))
				eax_2 = MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u);
		}
		return eax_2;
	}
	edi = MEM8(edi + 0xE9u);
	if ((int32_t)eax_2 <= (int32_t)edi)
		eax_2 = edi;
	if ((int32_t)(vcTerrain_grid_height(edx) - 1u) <= (int32_t)ebx)
	{
		if ((int32_t)ebx < (int32_t)(vcTerrain_grid_height(edx) - 1u))
		{
			edi = ebx + 1u;
			if ((int32_t)eax_2 <= (int32_t)MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u))
				eax_2 = MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u);
		}
		return eax_2;
	}
	edi = ebx + 1u;
	if ((int32_t)MEM8(esi + (shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx) + 0xE9u) < (int32_t)eax_2)
	{
		if ((int32_t)ebx < (int32_t)(vcTerrain_grid_height(edx) - 1u))
		{
			edi = ebx + 1u;
			if ((int32_t)eax_2 <= (int32_t)MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u))
				eax_2 = MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u);
		}
		return eax_2;
	}
	eax_2 = MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE9u);
	if ((int32_t)ebx < (int32_t)(vcTerrain_grid_height(edx) - 1u))
	{
		edi = ebx + 1u;
		if ((int32_t)eax_2 <= (int32_t)MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u))
			eax_2 = MEM8(shl32(edi, (int)(ecx & 0x1Fu)) + edi + edx + esi + 0xE8u);
	}
	return eax_2;
}

/* Calls vcBoxCenter on arg0 and stores half the length of the difference between arg0+0xC and arg0 into
   esi+0xC. */
void TerrainMeshBoundingSphereSetFromBox(uint32_t esi, uint32_t box)
{
	uint32_t centre = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0;
	uint32_t saved_box = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_box = box;
	edx = box;
	centre = esi;
	box = edx;
	x86_call(vcBoxCenter_entry, 0x0012325Fu, 2, box, centre);
	ignored = g_ecx;
	ebx = edx + 0xCu;
	ecx = saved_box;
	f0 = x87_round(FLOAT_AT(ebx) - (double)LevelBox_min_x(ecx));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)LevelBox_min_y(ecx));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)LevelBox_min_z(ecx));
	Sphere_radius(esi) = (float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
}

/* Builds the box at esi from the three corner points arg0/arg1/arg2, copying them to +0/+0xC/+0x18,
   storing the three edge vectors at +0x64/+0x70/+0x7C with the results of VectorNormalize at
   +0x88/+0x8C/+0x90, and the three cross-product axes at +0x24/+0x34/+0x44/+0x54 with their dot products
   at +0x30/+0x40/+0x50/+0x60. */
uint32_t BoxBuildFromThreePoints(uint32_t esi, uint32_t vertex_a, uint32_t vertex_b, uint32_t vertex_c)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, vector = 0;
	uint32_t saved_edi = 0, saved_edi_2 = 0, saved_vertex_a = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	saved_vertex_a = vertex_a;
	edx = vertex_a;
	ecx = vertex_b;
	eax = vertex_c;
	MEM32(esi) = Vector3_x_BITS(edx);
	MEM32(esi + 4u) = Vector3_y_BITS(edx);
	MEM32(esi + 8u) = Vector3_z_BITS(edx);
	MEM32(esi + 0xCu) = Vector3_x_BITS(ecx);
	MEM32(esi + 0x10u) = Vector3_y_BITS(ecx);
	MEM32(esi + 0x14u) = Vector3_z_BITS(ecx);
	MEM32(esi + 0x18u) = Vector3_x_BITS(eax);
	MEM32(esi + 0x1Cu) = Vector3_y_BITS(eax);
	ebp = esi + 0x64u;
	MEM32(esi + 0x20u) = Vector3_z_BITS(eax);
	ebx = vertex_b;
	ecx = vertex_a;
	eax = ebp;
	f1 = x87_round((double)Vector3_y(ebx) - (double)Vector3_y(ecx));
	t1 = x87_round((double)Vector3_z(ebx) - (double)Vector3_z(ecx));
	MEMF(eax) = (float)x87_round((double)Vector3_x(ebx) - (double)Vector3_x(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	edi = esi + 0x70u;
	ebx = vertex_c;
	ecx = vertex_b;
	eax = edi;
	f1 = x87_round((double)Vector3_y(ebx) - (double)Vector3_y(ecx));
	t2 = x87_round((double)Vector3_z(ebx) - (double)Vector3_z(ecx));
	MEMF(eax) = (float)x87_round((double)Vector3_x(ebx) - (double)Vector3_x(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx = vertex_a;
	ecx = vertex_c;
	eax = esi + 0x7Cu;
	f1 = x87_round((double)Vector3_y(ebx) - (double)Vector3_y(ecx));
	t3 = x87_round((double)Vector3_z(ebx) - (double)Vector3_z(ecx));
	MEMF(eax) = (float)x87_round((double)Vector3_x(ebx) - (double)Vector3_x(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	vector = ebp;
	VectorNormalize(vector, &ignored, &f0);
	MEMF(esi + 0x88u) = (float)f0;
	vector = edi;
	VectorNormalize(vector, &ignored, &f0);
	MEMF(esi + 0x8Cu) = (float)f0;
	vector = esi + 0x7Cu;
	VectorNormalize(vector, &ignored, &f0);
	MEMF(esi + 0x90u) = (float)f0;
	saved_edi = edi;
	edi = esi + 0x24u;
	ebx = ebp;
	ecx = saved_edi;
	eax = edi;
	f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0_2;
	vector = edi;
	VectorNormalize(vector, &ignored, &ignored64);
	ebx = edi;
	ecx = saved_vertex_a;
	edx = esi + 0x34u;
	MEMF(esi + 0x30u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx))));
	ebx = edi;
	ecx = ebp;
	eax = edx;
	f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0_2;
	ebp = esi + 0x44u;
	ebx = edi;
	ecx = esi + 0x70u;
	eax = ebp;
	f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0_2;
	saved_edi_2 = edi;
	edi = esi + 0x54u;
	ebx = saved_edi_2;
	ecx = esi + 0x7Cu;
	eax = edi;
	f0_2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0_2;
	ebx = edx;
	ecx = saved_vertex_a;
	MEMF(esi + 0x40u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx))));
	ebx = ebp;
	ecx = vertex_b;
	MEMF(esi + 0x50u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx))));
	ebx = edi;
	ecx = vertex_c;
	eax = float_to_bits((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
	MEM32(esi + 0x60u) = eax;
	return eax;
}

/* Converts the terrain cell coordinates arg1/arg2 to a world position: x and z come from arg1/arg2, y
   from the height byte at the cell (row stride MEM32(edx+0xD4)), then the point is scaled and offset by
   the constants at 0x1BA310 and the vector at edx+0x264F8. */
void TerrainCellToWorld(uint32_t edx, uint32_t position, uint32_t cell_x, uint32_t cell_z)
{
	uint32_t eax = 0, ebx = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	eax = position;
	Vector3_x(eax) = (float)(double)(int32_t)cell_x;
	Vector3_y(eax) = (float)(double)(int32_t)MEM8(shl32(cell_z, (int)(MEM32(edx + 0xD4u) & 0x1Fu)) + edx + cell_x + cell_z + 0xE8u);
	Vector3_z(eax) = (float)(double)(int32_t)cell_z;
	ebx = position;
	edx += 0x264F8u;
	eax = position;
	t1 = x87_round((double)Vector3_z(ebx) * (double)TerrainGridCellSize(2));
	t2 = x87_round(x87_round((double)Vector3_x(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
	t3 = x87_round(x87_round((double)Vector3_y(ebx) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
	t4 = x87_round(t1 + FLOAT_AT(edx + 8u));
	Vector3_x(eax) = (float)t2;
	Vector3_z(eax) = (float)t4;
	Vector3_y(eax) = (float)t3;
}

/* Writes two corners of a terrain grid cell from grid coordinates and scales them by the cell-size
   constants around the terrain origin at ecx+0x264F8. */
uint32_t TerrainGridCellInitWorldCorners(uint32_t ecx, uint32_t corners, uint32_t min_x, uint32_t min_z, uint32_t max_x, uint32_t max_z)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	eax = corners;
	MEMF(eax) = (float)(double)(int32_t)min_x;
	esi = eax + 0xCu;
	MEMF(eax + 8u) = (float)(double)(int32_t)min_z;
	MEM32(eax + 4u) = 0u;
	MEM32(eax + 0x10u) = 0x437F0000u;
	MEMF(esi) = (float)(double)(int32_t)max_x;
	MEMF(eax + 0x14u) = (float)(double)(int32_t)max_z;
	ebx = corners;
	edi = ecx + 0x264F8u;
	edx = edi;
	eax = corners;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainGridCellSize(2));
	t2 = x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
	t4 = x87_round(t1 + FLOAT_AT(edx + 8u));
	MEMF(eax) = (float)t2;
	MEMF(eax + 8u) = (float)t4;
	MEMF(eax + 4u) = (float)t3;
	ebx = esi;
	edx = edi;
	eax = esi;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainGridCellSize(2));
	t6 = x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
	t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
	t8 = x87_round(t5 + FLOAT_AT(edx + 8u));
	MEMF(eax) = (float)t6;
	MEMF(eax + 8u) = (float)t8;
	MEMF(eax + 4u) = (float)t7;
	return eax;
}

/* Samples the grid height bytes at +0xE8 around a point, scales them by the constant at 0x1BA314 plus
   the base at edi+0x264FC, bilinearly interpolates the value and, when given an output vector, computes
   the surface normal through VectorNormalize. */
void TerrainGridSampleHeightAndNormal(uint32_t ecx, uint32_t edx, uint32_t esi, uint32_t edi, uint32_t normal, uint32_t *p_eax, uint32_t *p_ebx, double *p_f0)
{
	uint32_t ebx = *p_ebx;
	uint8_t ecx_2 = 0;
	uint32_t arg1 = 0, arg2 = 0, eax = 0, ebx_2 = 0, ecx_3 = 0, edx_2 = 0, frame = 0, vector = 0, x = 0;
	uint32_t saved_ebx = 0, stack = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	stack = normal;
	saved_ebx = ebx;
	MEMD(frame) = (double)Vector3_x(esi);
	x = MEM32(frame);
	arg1 = MEM32(frame + 4u);
	arg2 = saved_ebx;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x00123701u, 3, x, arg1, arg2);
	ecx = g_ecx;
	edx = g_edx;
	f0 = x87_pop();
	MEMF(frame + 0xCu) = (float)f0;
	MEMD(frame) = (double)Vector3_z(esi);
	x = MEM32(frame);
	arg1 = MEM32(frame + 4u);
	arg2 = saved_ebx;
	g_ecx = ecx;
	g_edx = edx;
	x86_call(crt_floor, 0x00123710u, 3, x, arg1, arg2);
	ecx = g_ecx;
	edx = g_edx;
	f0 = x87_pop();
	f0 = x87_round(f0 + 1.0);
	ebx_2 = x87_ftol((double)Vector3_x(esi));
	eax = x87_ftol((double)Vector3_z(esi)) + 1u;
	MEM32(frame + 0x30u) = MEM32(frame + 0xCu);
	ecx_2 = (uint8_t)vcTerrain_width_log2(edi);
	edx_2 = shl32(eax, (int)(ecx_2 & 0x1Fu)) + eax + ebx_2 + edi;
	MEM32(frame + 0x14u) = edx_2;
	MEM32(frame + 0x10u) = MEM8(edx_2 + 0xE8u);
	edx_2 = eax - 1u;
	MEMF(frame + 0x34u) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x10u) * (double)TerrainGridCellSize(1)) + (double)vcTerrain_origin(edi)[1]);
	MEMF(frame + 0x38u) = (float)f0;
	f1 = x87_round(FLOAT_AT(frame + 0xCu) + 1.0);
	MEMF(frame + 0x3Cu) = (float)f1;
	eax = MEM8(shl32(edx_2, (int)(ecx_2 & 0x1Fu)) + edx_2 + ebx_2 + edi + 0xE9u);
	MEM32(frame + 0x10u) = eax;
	MEMF(frame + 0x40u) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x10u) * (double)TerrainGridCellSize(1)) + (double)vcTerrain_origin(edi)[1]);
	f2 = x87_round(f0 - 1.0);
	MEMF(frame + 0x10u) = (float)f2;
	MEMF(frame + 0x44u) = (float)f2;
	f2 = x87_round((double)Vector3_x(esi) - FLOAT_AT(frame + 0xCu));
	f3 = x87_round(f0 - (double)Vector3_z(esi));
	eax = (uint16_t)x87_status(f3, f2, 2u);
	if (!(f3 <= f2))
	{
		MEM32(frame + 0x48u) = MEM32(frame + 0xCu);
		eax = shl32(edx_2, (int)(ecx_2 & 0x1Fu)) + edx_2;
		edx_2 = MEM32(frame + 0x10u);
		eax += ebx_2;
		MEM32(frame + 0x14u) = MEM8(eax + edi + 0xE8u);
		MEM32(frame + 0x50u) = edx_2;
		MEMF(frame + 0x4Cu) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x14u) * (double)TerrainGridCellSize(1)) + (double)vcTerrain_origin(edi)[1]);
	}
	else
	{
		ecx_3 = MEM32(frame + 0x14u);
		MEMF(frame + 0x48u) = (float)f1;
		MEM32(frame + 0x14u) = MEM8(ecx_3 + 0xE9u);
		MEMF(frame + 0x4Cu) = (float)x87_round(x87_round((double)(int32_t)MEM32(frame + 0x14u) * (double)TerrainGridCellSize(1)) + (double)vcTerrain_origin(edi)[1]);
		MEMF(frame + 0x50u) = (float)f0;
	}
	edx_2 = stack;
	if (edx_2 != 0u)
	{
		MEM32(frame + 0x10u) = frame + 0x3Cu;
		MEM32(frame + 0xCu) = frame + 0x30u;
		MEM32(frame + 0x14u) = frame + 0x18u;
		ebx_2 = MEM32(frame + 0xCu);
		ecx_3 = MEM32(frame + 0x10u);
		eax = MEM32(frame + 0x14u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx_3 + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx_3 + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx_3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		MEM32(frame + 0x10u) = frame + 0x30u;
		MEM32(frame + 0xCu) = frame + 0x48u;
		MEM32(frame + 0x14u) = frame + 0x24u;
		ebx_2 = MEM32(frame + 0xCu);
		ecx_3 = MEM32(frame + 0x10u);
		eax = MEM32(frame + 0x14u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx_3 + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx_3 + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx_3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		MEM32(frame + 0x14u) = frame + 0x24u;
		MEM32(frame + 0x10u) = frame + 0x18u;
		ebx_2 = MEM32(frame + 0x10u);
		ecx_3 = MEM32(frame + 0x14u);
		eax = stack;
		f0_2 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx_3 + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx_3 + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx_3)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx_3 + 8u)));
		Vector3_z(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx_3 + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx_3)));
		Vector3_y(eax) = (float)f1;
		Vector3_x(eax) = (float)f0_2;
		MEM32(frame + 4u) = edx_2;
		vector = MEM32(frame + 4u);
		VectorNormalize(vector, &eax, &ignored64);
	}
	ebx_2 = saved_ebx;
	f0_2 = x87_round(1.0 / x87_round(x87_round(x87_round(FLOAT_AT(frame + 0x50u) - FLOAT_AT(frame + 0x38u)) * x87_round(FLOAT_AT(frame + 0x3Cu) - FLOAT_AT(frame + 0x30u))) - x87_round(x87_round(FLOAT_AT(frame + 0x44u) - FLOAT_AT(frame + 0x38u)) * x87_round(FLOAT_AT(frame + 0x48u) - FLOAT_AT(frame + 0x30u)))));
	f1 = x87_round(FLOAT_AT(frame + 0x50u) - (double)Vector3_z(esi));
	f2 = x87_round(FLOAT_AT(frame + 0x3Cu) - (double)Vector3_x(esi));
	f3 = x87_round(FLOAT_AT(frame + 0x44u) - (double)Vector3_z(esi));
	f4 = x87_round(FLOAT_AT(frame + 0x48u) - (double)Vector3_x(esi));
	stack = float_to_bits((float)x87_round(FLOAT_AT(frame + 0x38u) - (double)Vector3_z(esi)));
	f5 = x87_round(FLOAT_AT(frame + 0x30u) - (double)Vector3_x(esi));
	MEMF(frame + 0xCu) = (float)f5;
	t3 = x87_round(x87_round(x87_round(x87_round(x87_round(f5 * f3) - x87_round(x87_float(stack) * f2)) * f0_2) * FLOAT_AT(frame + 0x4Cu)) + x87_round(x87_round(x87_round(x87_round(x87_float(stack) * f4) - x87_round(FLOAT_AT(frame + 0xCu) * f1)) * f0_2) * FLOAT_AT(frame + 0x40u)));
	t4 = x87_round(f2 * f1);
	f0_2 = x87_round(t3 + x87_round(x87_round(x87_round(t4 - x87_round(f4 * f3)) * f0_2) * FLOAT_AT(frame + 0x34u)));
	g_esp = g_esp + 0x54u;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_f0 = f0_2;
}

/* Fills the terrain's per-cell min/max height bytes at offset 0x23528 from the height bytes of the grid,
   pulling object heights through vcObjectCacheHandle/vcObjectCacheData/vcClassByType, then reduces the
   grid in a mipmap-like halving pass. */
uint32_t TerrainBuildMinMaxHeightGrid(uint32_t ecx, uint32_t esi, uint32_t first_column, uint32_t first_row, uint32_t columns)
{
	uint8_t eax_2 = 0, ebx = 0, ecx_3 = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ecx_2 = 0, edi = 0, edx = 0, frame = 0;
	uint8_t stack = 0, stack_3 = 0, stack_2D = 0;
	uint32_t stack_C = 0, stack_10 = 0, saved_ebp = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, saved_edi = 0, stack_28 = 0, stack_2C = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	edx = first_row;
	ecx += edx;
	edi = vcTerrain_tile_depth(esi);
	stack_20 = vcTerrain_tiles_across(esi);
	eax = edx;
	saved_edi = edi;
	stack_2C = eax;
	MEM32(frame) = ecx;
	if ((int32_t)edx < (int32_t)ecx)
	{
		stack_10 = first_column + columns;
		do
		{
			stack_28 = edx;
			if ((int32_t)edx < (int32_t)stack_10)
			{
				ebp = edx * 4u + 0xECu;
				saved_ebp = ebp;
				stack_1C = shl32(eax, (int)(edi & 0x1Fu));
				do
				{
					ebx = 0xFFu;
					stack_2D = 0u;
					edx = eax * 4u;
					stack_18 = 5u;
					do
					{
						eax = shl32(edx, (int)(vcTerrain_width_log2(esi) & 0x1Fu));
						stack_C = eax + ebp;
						edi = eax + ebp - 0xECu;
						eax_2 = MEM8(edx + ebp - 4u + esi + eax);
						if (eax_2 <= ebx)
							ebx = (uint8_t)eax_2;
						if (stack_2D <= eax_2)
							stack_2D = eax_2;
						edi = edx + edi + esi;
						eax_2 = MEM8(edi + 0xE9u);
						if (eax_2 <= ebx)
							ebx = (uint8_t)eax_2;
						if (stack_2D <= eax_2)
							stack_2D = eax_2;
						eax_2 = MEM8(edi + 0xEAu);
						if (eax_2 <= ebx)
							ebx = (uint8_t)eax_2;
						if (stack_2D <= eax_2)
							stack_2D = eax_2;
						eax_2 = MEM8(edi + 0xEBu);
						if (eax_2 <= ebx)
							ebx = (uint8_t)eax_2;
						if (stack_2D <= eax_2)
							stack_2D = eax_2;
						eax_2 = MEM8(edx + stack_C + esi);
						if (eax_2 <= ebx)
							ebx = (uint8_t)eax_2;
						if (stack_2D <= eax_2)
							stack_2D = eax_2;
						t1 = stack_18;
						edx++;
						stack_18 = t1 - 1u;
					} while (t1 != 1u);
					edx = stack_28;
					eax = shl32(stack_2C, (int)(vcTerrain_tile_depth(esi) & 0x1Fu)) + edx;
					ecx_2 = MEM16(esi + eax * 4u + 0x26528u);
					eax = ((uint32_t)MEM16(esi + eax * 4u + 0x2652Au) << 4) + vcTerrain_cells(esi);
					if (ecx_2 != 0u)
					{
						edi = vcObjectCacheData;
						ebp = eax + 4u;
						stack_18 = ecx_2;
						do
						{
							eax = MEM32(esi + MEM32(ebp + 8u) * 4u + 0x2A528u);
							if (eax != vcObjectCacheHandle)
							{
								if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
									eax = 0u;
								else
								{
									vcObjectCacheHandle = eax;
									edi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
									vcObjectCacheData = edi;
									eax = edi;
								}
							}
							else
								eax = edi;
							if (stack_2D <= (uint8_t)x87_ftol(x87_round(x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x138u) + FLOAT_AT(eax + 0x130u)) + FLOAT_AT(ebp)) - (double)vcTerrain_origin(esi)[1]) * (double)TerrainGridWorldToCell(1))))
							{
								eax = MEM32(esi + MEM32(ebp + 8u) * 4u + 0x2A528u);
								if (eax != vcObjectCacheHandle)
								{
									if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
										eax = 0u;
									else
									{
										vcObjectCacheHandle = eax;
										edi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
										vcObjectCacheData = edi;
										eax = edi;
									}
								}
								else
									eax = edi;
								stack_2D = x87_ftol(x87_round(x87_round(x87_round(x87_round(FLOAT_AT(eax + 0x138u) + FLOAT_AT(eax + 0x130u)) + FLOAT_AT(ebp)) - (double)vcTerrain_origin(esi)[1]) * (double)TerrainGridWorldToCell(1)));
							}
							t2 = stack_18;
							ebp += 0x10u;
							stack_18 = t2 - 1u;
						} while (t2 != 1u);
						ebp = saved_ebp;
						edx = stack_28;
					}
					eax = esi + (TerrainGridLevelStarts(saved_edi) + stack_1C + edx) * 2u + 0x23528u;
					MEM8(eax) = ebx;
					MEM8(eax + 1u) = stack_2D;
					ebp += 4u;
					t3 = stack_10;
					eax = stack_2C;
					edx++;
					stack_28 = edx;
					saved_ebp = ebp;
				} while ((int32_t)edx < (int32_t)t3);
				edi = saved_edi;
				edx = first_row;
				ecx = MEM32(frame);
			}
			eax++;
			stack_2C = eax;
		} while ((int32_t)eax < (int32_t)ecx);
	}
	if (edi == 0u)
	{
		g_esp = g_esp + 4u;
		return eax;
	}
	ebp = edi + 1u;
	stack_1FFFFC = edi * 4u + TerrainGridLevelStarts_VA;
	do
	{
		eax = (int32_t)stack_20 >> 1;
		edx = 0u;
		ebp--;
		edi--;
		saved_edi = edi;
		stack_1FFFFC = stack_1FFFFC - 4u;
		stack_20 = eax;
		stack_2C = 0u;
		if ((int32_t)eax > 0)
		{
			for (;;)
			{
				stack_28 = 0u;
				stack_10 = shl32(edx * 2u + 1u, (int)(ebp & 0x1Fu));
				stack_1C = shl32(edx, (int)(edi & 0x1Fu));
				for (;;)
				{
					edx = shl32(edx * 2u, (int)(ebp & 0x1Fu));
					eax = stack_28 * 2u;
					ecx_2 = TerrainGridLevelStarts(ebp) + edx + eax;
					ebx = MEM8(esi + ecx_2 * 2u + 0x23528u);
					edi = stack_10;
					MEM8(frame + 1u) = MEM8(esi + ecx_2 * 2u + 0x23529u);
					ecx_2 = TerrainGridLevelStarts(ebp) + edx + eax;
					MEM8(frame + 2u) = MEM8(esi + ecx_2 * 2u + 0x2352Au);
					edx = esi + (TerrainGridLevelStarts(ebp) + edi + eax) * 2u + 0x23528u;
					MEM8(frame + 3u) = MEM8(esi + ecx_2 * 2u + 0x2352Bu);
					ecx_3 = MEM8(edx);
					stack_3 = MEM8(edx + 1u);
					eax = esi + (MEM32(stack_1FFFFC + 4u) + edi + eax) * 2u + 0x2352Au;
					edx_2 = MEM8(eax);
					stack = MEM8(eax + 1u);
					eax_2 = MEM8(frame + 2u);
					edi = ebx;
					if (eax_2 <= ebx)
						edi = eax_2;
					eax = ecx_3;
					if (edx_2 <= ecx_3)
						eax = edx_2;
					if ((int32_t)eax <= (int32_t)edi)
					{
						ebx = (uint8_t)ecx_3;
						if (edx_2 <= ecx_3)
							ebx = (uint8_t)edx_2;
					}
					else
					{
						eax_2 = MEM8(frame + 2u);
						if (eax_2 <= ebx)
							ebx = (uint8_t)eax_2;
					}
					eax_2 = MEM8(frame + 1u);
					ecx_3 = MEM8(frame + 3u);
					edi = eax_2;
					if (eax_2 <= ecx_3)
						edi = ecx_3;
					edx_2 = stack_3;
					ecx_3 = stack;
					eax = edx_2;
					if (edx_2 <= ecx_3)
						eax = ecx_3;
					if ((int32_t)edi <= (int32_t)eax)
					{
						if (ecx_3 < edx_2)
							ecx_3 = (uint8_t)edx_2;
					}
					else
					{
						eax_2 = MEM8(frame + 1u);
						ecx_3 = MEM8(frame + 3u);
						if (ecx_3 < eax_2)
							ecx_3 = (uint8_t)eax_2;
					}
					edi = stack_28;
					edx = stack_1C + edi + MEM32(stack_1FFFFC);
					MEM8(esi + edx * 2u + 0x23528u) = ebx;
					MEM8(esi + edx * 2u + 0x23529u) = ecx_3;
					edi++;
					stack_28 = edi;
					if ((int32_t)stack_20 <= (int32_t)edi)
						break;
					edx = stack_2C;
				}
				edi = saved_edi;
				eax = stack_2C + 1u;
				stack_2C = eax;
				if ((int32_t)stack_20 <= (int32_t)eax)
					break;
				edx = eax;
			}
		}
	} while (edi != 0u);
	g_esp = g_esp + 4u;
	return eax;
}

/* The copy callback of vcTerrain: copies the whole record (0x2A7B0 bytes), takes a reference to each
   object it holds and to the one at +0x264E8, and copies the scene object. Hands back the new record. */
uint32_t vcTerrain_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			ebx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	ebp = source;
	x86_rep_movs32(ebx, ebp, 0xA9ECu);
	edi = 0u;
	if ((int32_t)MEM32(ebx + 0xE4u) > 0)
	{
		esi = ebx + 0x263E8u;
		ebp -= ebx;
		do
		{
			handle = MEM32(esi + ebp);
			x86_call(vcObjectAddRef_entry, 0x00123EC9u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(esi) = eax;
			esi += 4u;
			edi++;
		} while ((int32_t)edi < (int32_t)MEM32(ebx + 0xE4u));
		ebp = source;
	}
	handle = vcTerrain_base_object(ebp);
	x86_call(vcObjectAddRef_entry, 0x00123EECu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = saved_handle;
	MEM32(ebx + 0x264E8u) = eax;
	x86_call(vcSceneObjectCopy_entry, 0x00123F01u, 2, handle, source);
	eax = ebx;
	return eax;
}

/* Resolves the handle of a vcTerrain (into vcObjectCacheHandle and vcObjectCacheData) and, when it has a
   decal manager (the object at +0x2A7AC), empties it and gives it the terrain (DecalMgrReset). The
   TerrainNode calls it when it has its terrain. */
uint32_t TerrainDecalsReset(uint32_t handle)
{
	uint32_t decal_mgr = 0, eax = 0, ecx = 0, edx = 0, terrain = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		ecx = MEM32(ecx + 0x2A7ACu);
		if (ecx != 0u)
		{
			terrain = eax;
			decal_mgr = ecx;
			eax = DecalMgrReset(decal_mgr, terrain);
		}
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		ecx = MEM32(ecx + 0x2A7ACu);
		if (ecx != 0u)
		{
			terrain = eax;
			decal_mgr = ecx;
			eax = DecalMgrReset(decal_mgr, terrain);
		}
		return eax;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	ecx = MEM32(ecx + 0x2A7ACu);
	if (ecx != 0u)
	{
		terrain = eax;
		decal_mgr = ecx;
		eax = DecalMgrReset(decal_mgr, terrain);
	}
	return eax;
}

/* Builds the four world-space corners of the terrain cell at (esi, ebx, edi) and its +1 neighbours with
   TerrainCellToWorld and returns through p_eax whether MeshRayIntersect reports a hit. */
uint32_t TerrainCellMeshRayTest(uint32_t terrain, uint32_t mesh_ray, uint32_t cell_column, uint32_t cell_row, uint32_t ray_flags, uint32_t ray_hit)
{
	uint32_t carry = 0;
	uint32_t cell_x = 0, cell_z = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, indices = 0, position = 0, ray = 0, triangle_count = 0, vertices = 0;
	uint32_t saved_mesh_ray = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	saved_mesh_ray = mesh_ray;
	ebx = cell_column;
	esi = terrain;
	edi = cell_row;
	cell_z = edi;
	MEM16(frame + 2u) = 2u;
	MEM16(frame + 8u) = 2u;
	cell_x = ebx;
	position = frame + 0xCu;
	edx = esi;
	MEM16(frame) = 0u;
	MEM16(frame + 4u) = 1u;
	MEM16(frame + 6u) = 1u;
	MEM16(frame + 0xAu) = 3u;
	TerrainCellToWorld(edx, position, cell_x, cell_z);
	cell_z = edi;
	ebp = ebx + 1u;
	cell_x = ebp;
	position = frame + 0x18u;
	edx = esi;
	TerrainCellToWorld(edx, position, cell_x, cell_z);
	edi++;
	cell_z = edi;
	cell_x = ebx;
	position = frame + 0x24u;
	edx = esi;
	TerrainCellToWorld(edx, position, cell_x, cell_z);
	cell_z = edi;
	cell_x = ebp;
	position = frame + 0x30u;
	edx = esi;
	TerrainCellToWorld(edx, position, cell_x, cell_z);
	ray_flags |= 2u;
	indices = frame;
	vertices = frame + 0xCu;
	triangle_count = 2u;
	ray = saved_mesh_ray;
	eax = MeshRayIntersect(ray, triangle_count, vertices, indices, ray_flags, ray_hit);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Steps a 2D line across grid cells (starting from the given point, stepping by the signs of the deltas
   and the per-cell increments) and returns 1 as soon as a cell point passes RayIntersectsBox against the
   object and TerrainCellMeshRayTest confirms the hit, otherwise 0. */
uint32_t GridLineSweepTest(uint32_t terrain, uint32_t mesh_ray, uint32_t grid_ray, uint32_t ray_flags, uint32_t ray_hit)
{
	uint32_t box = 0, cell_column = 0, cell_row = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ray = 0, ray_flags_2 = 0, ray_hit_2 = 0;
	uint32_t stack = 0, stack_48 = 0, stack_4C = 0, stack_60 = 0, stack_68 = 0, stack_70 = 0, saved_ray_hit = 0, saved_ray_flags = 0, saved_mesh_ray = 0, saved_terrain = 0;
	float stack_50 = 0, stack_54 = 0, stack_58 = 0, stack_64 = 0, stack_6C = 0, stack_74 = 0, stack_78 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	saved_terrain = terrain;
	saved_mesh_ray = mesh_ray;
	saved_ray_flags = ray_flags;
	saved_ray_hit = ray_hit;
	ebp = grid_ray;
	edx = MEM32(ebp + 8u);
	eax = MEM32(ebp);
	MEM32(frame + 0x28u) = MEM32(ebp + 4u);
	MEM32(frame + 0x34u) = MEM32(ebp + 0x10u);
	MEM32(frame + 0x2Cu) = edx;
	edx = MEM32(ebp + 0x14u);
	MEM32(frame + 0x24u) = eax;
	eax = MEM32(ebp + 0xCu);
	MEM32(frame + 0x38u) = edx;
	MEM32(frame + 0x30u) = eax;
	box = terrain + 0x26504u;
	ray = frame + 0x24u;
	MEM32(frame + 0x3Cu) = MEM32(ebp + 0x18u);
	RayClipToBox(ray, box);
	stack_4C = MEM32(frame + 0x24u);
	stack_48 = MEM32(frame + 0x28u);
	stack = MEM32(frame + 0x2Cu);
	stack_60 = MEM32(frame + 0x3Cu);
	ebx = frame + 0x30u;
	ecx = frame + 0x24u;
	eax = frame;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_60));
	t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_60)) + FLOAT_AT(ecx));
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_60)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t2;
	MEMF(eax + 4u) = (float)t3;
	stack_74 = (float)(double)(int32_t)x87_ftol(x87_float(stack_4C));
	stack_78 = (float)(double)(int32_t)x87_ftol(x87_float(stack));
	f0 = x87_round((double)(int32_t)x87_ftol(FLOAT_AT(frame)) - stack_74);
	stack_68 = 0xBF800000u;
	f1 = x87_round((double)(int32_t)x87_ftol(FLOAT_AT(frame + 8u)) - stack_78);
	stack_64 = (float)f1;
	if (!(f0 < 0.0f))
		stack_68 = 0x3F800000u;
	stack_70 = 0xBF800000u;
	if (!(f1 < 0.0f))
		stack_70 = 0x3F800000u;
	if (f0 < 0.0f)
		f0 = -f0;
	t4 = stack_64;
	esi = x87_ftol(f0);
	f0 = stack_64;
	if (t4 < 0.0f)
		f0 = -f0;
	esi = x87_ftol(f0) + esi + 1u;
	stack_60 = esi;
	stack_64 = (float)x87_round(sqrt(x87_round(x87_round(FLOAT_AT(frame + 0x38u) * FLOAT_AT(frame + 0x38u)) + x87_round(FLOAT_AT(frame + 0x30u) * FLOAT_AT(frame + 0x30u)))));
	if (!(fabs(FLOAT_AT(frame + 0x30u)) > 0.0001f))
		f0 = 3.4028235e+38f;
	else
		f0 = x87_round(stack_64 / FLOAT_AT(frame + 0x30u));
	if (!(fabs(FLOAT_AT(frame + 0x38u)) > 0.0001f))
		f1 = 3.4028235e+38f;
	else
		f1 = x87_round(stack_64 / FLOAT_AT(frame + 0x38u));
	if (!(FLOAT_AT(frame) < x87_float(stack_4C)))
		f2 = x87_round(x87_float(stack_68) + stack_74);
	else
		f2 = stack_74;
	stack_64 = (float)x87_round(x87_round(f2 - x87_float(stack_4C)) * f0);
	if (!(FLOAT_AT(frame + 8u) < x87_float(stack)))
		f2 = x87_round(x87_float(stack_70) + stack_78);
	else
		f2 = stack_78;
	stack_6C = (float)x87_round(x87_round(f2 - x87_float(stack)) * f1);
	t5 = f1;
	stack_50 = (float)x87_round(f0 * x87_float(stack_68));
	stack_54 = (float)x87_round(t5 * x87_float(stack_70));
	if (!(FLOAT_AT(frame + 4u) < x87_float(stack_48)))
		f0 = x87_float(stack_48);
	else
		f0 = FLOAT_AT(frame + 4u);
	MEM32(frame + 0x10u) = 0u;
	stack_58 = (float)x87_round(f0 - 0.0001f);
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x40u;
		return eax;
	}
	for (;;)
	{
		stack_60 = stack_60 - 1u;
		edi = x87_ftol(stack_78);
		ebx = saved_terrain;
		esi = x87_ftol(stack_74);
		eax = edi;
		edx = ebx;
		eax = TerrainCellMaxHeight(eax, edx, esi);
		f0 = (double)(int32_t)eax;
		if (stack_58 < f0)
		{
			box = frame + 0xCu;
			MEMF(frame + 0x18u) = (float)x87_round(stack_74 + 1.0);
			ray = ebp;
			MEM32(frame + 0xCu) = float_to_bits(stack_74);
			MEMF(frame + 0x1Cu) = (float)f0;
			MEM32(frame + 0x14u) = float_to_bits(stack_78);
			MEMF(frame + 0x20u) = (float)x87_round(stack_78 + 1.0);
			eax = RayIntersectsBox(ray, box);
			if (eax != 0u)
			{
				ray_hit_2 = saved_ray_hit;
				ray_flags_2 = saved_ray_flags;
				cell_row = edi;
				cell_column = esi;
				mesh_ray = saved_mesh_ray;
				terrain = ebx;
				eax = TerrainCellMeshRayTest(terrain, mesh_ray, cell_column, cell_row, ray_flags_2, ray_hit_2);
				if (eax != 0u)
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
			eax = 0u;
			g_esp = g_esp + 0x40u;
			return eax;
		}
	}
	eax = 1u;
	g_esp = g_esp + 0x40u;
	return eax;
}

/* Resolves the object from its handle through vcObjectCacheHandle/vcClassByType/vcObjectCacheData,
   builds the direction vectors between it and the other object using the constants at 0x1BA31C, then
   calls GridLineSweepTest and, on a hit, copies the resulting vector fields into the object at offsets
   +0x10 to +0x28. */
uint32_t CachedObjectLineSweepTest(uint32_t handle, uint32_t ray, uint32_t ray_flags, uint32_t ray_hit)
{
	uint32_t box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, grid_ray = 0, ignored = 0, mesh_ray = 0, ray_2 = 0, ray_flags_2 = 0, ray_hit_2 = 0, terrain = 0, vector = 0;
	uint32_t saved_ray_hit = 0, saved_ray = 0, stack = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	saved_ray = ray;
	saved_ray_hit = ray_hit;
	ebp = handle;
	if (ebp != vcObjectCacheHandle)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(ebp >> 16);
			vcObjectCacheHandle = ebp;
			esi = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	edi = ray;
	box = esi + 0x78u;
	ray_2 = edi;
	eax = RayIntersectsBox(ray_2, box);
	if (eax != 0u)
	{
		ebx = saved_ray;
		ecx = esi + 0x264F8u;
		eax = frame + 0x18u;
		t1 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
		t2 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainGridWorldToCell(2));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
		MEMF(eax + 8u) = (float)t2;
		MEMF(eax + 4u) = (float)t1;
		stack = MEM32(edi + 0x18u);
		ebx = edi + 0xCu;
		ecx = saved_ray;
		eax = frame;
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack)) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		ebx = frame;
		ecx = esi + 0x264F8u;
		eax = frame + 0xCu;
		t5 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
		t6 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainGridWorldToCell(2));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
		MEMF(eax + 8u) = (float)t6;
		MEMF(eax + 4u) = (float)t5;
		ebx = frame + 0xCu;
		ecx = frame + 0x18u;
		eax = frame + 0x24u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t7;
		vector = frame + 0x24u;
		VectorNormalize(vector, &ignored, &f0);
		MEMF(frame + 0x30u) = (float)f0;
		ray_hit_2 = frame + 0x34u;
		ray_flags_2 = ray_flags;
		grid_ray = frame + 0x18u;
		mesh_ray = edi;
		terrain = esi;
		eax = GridLineSweepTest(terrain, mesh_ray, grid_ray, ray_flags_2, ray_hit_2);
		if (eax != 0u)
		{
			eax = saved_ray_hit;
			edx = MEM32(frame + 0x38u);
			MEM32(eax + 0x10u) = MEM32(frame + 0x34u);
			ecx = MEM32(frame + 0x3Cu);
			MEM32(eax + 0x20u) = edx;
			edx = MEM32(frame + 0x40u);
			MEM32(eax + 0x24u) = ecx;
			ecx = MEM32(frame + 0x44u);
			MEM32(eax + 0x28u) = edx;
			edx = MEM32(frame + 0x48u);
			MEM32(eax + 0x14u) = ecx;
			ecx = MEM32(frame + 0x4Cu);
			MEM32(eax + 0xCu) = ebp;
			MEM32(eax + 0x18u) = edx;
			MEM32(eax + 0x1Cu) = ecx;
		}
	}
	g_esp = g_esp + 0x60u;
	return eax;
}

/* Resolves the object's heightmap, collects heightmap cells within the swept sphere's bounds, emits
   their triangles through BoxBuildFromThreePoints, and calls SphereSweepAgainstTriangles. */
uint32_t HeightmapSweepFindClosestHit(uint32_t handle, uint32_t trace)
{
	uint32_t arg4 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entries = 0, esi = 0, frame = 0, position = 0, segment = 0, trace_2 = 0, transform = 0, vertex_a = 0, vertex_b = 0, vertex_c = 0;
	uint32_t stack_C0 = 0, stack_C4 = 0, stack_D4 = 0, stack_D8 = 0, saved_trace = 0, saved_handle = 0;
	float stack_D0 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0;

	g_esp = g_esp - 0xBCu;
	frame = g_esp;
	saved_handle = handle;
	saved_trace = trace;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			edi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	eax = trace;
	stack_D4 = MEM32(eax + 0xCu);
	edx = MEM32(eax + 4u);
	MEM32(frame + 0x2Cu) = MEM32(eax);
	ecx = MEM32(eax + 8u);
	MEM32(frame + 0x30u) = edx;
	MEM32(frame + 0x58u) = HeightmapSweepTriangles_VA;
	MEM32(frame + 0x34u) = ecx;
	ebx = trace;
	ecx = eax + 0x10u;
	eax = frame + 0x20u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	if (!(FLOAT_AT(frame + 0x2Cu) < FLOAT_AT(frame + 0x20u)))
		f0 = FLOAT_AT(frame + 0x20u);
	else
		f0 = FLOAT_AT(frame + 0x2Cu);
	MEMF(frame + 0x40u) = (float)x87_round(f0 - x87_float(stack_D4));
	if (!(FLOAT_AT(frame + 0x30u) < FLOAT_AT(frame + 0x24u)))
		f0 = FLOAT_AT(frame + 0x24u);
	else
		f0 = FLOAT_AT(frame + 0x30u);
	MEMF(frame + 0x44u) = (float)x87_round(f0 - x87_float(stack_D4));
	if (!(FLOAT_AT(frame + 0x34u) < FLOAT_AT(frame + 0x28u)))
		f0 = FLOAT_AT(frame + 0x28u);
	else
		f0 = FLOAT_AT(frame + 0x34u);
	MEMF(frame + 0x48u) = (float)x87_round(f0 - x87_float(stack_D4));
	if (!(FLOAT_AT(frame + 0x2Cu) > FLOAT_AT(frame + 0x20u)))
		f0 = FLOAT_AT(frame + 0x20u);
	else
		f0 = FLOAT_AT(frame + 0x2Cu);
	MEMF(frame + 0x4Cu) = (float)x87_round(f0 + x87_float(stack_D4));
	if (!(FLOAT_AT(frame + 0x30u) > FLOAT_AT(frame + 0x24u)))
		f0 = FLOAT_AT(frame + 0x24u);
	else
		f0 = FLOAT_AT(frame + 0x30u);
	MEMF(frame + 0x50u) = (float)x87_round(f0 + x87_float(stack_D4));
	if (!(FLOAT_AT(frame + 0x34u) > FLOAT_AT(frame + 0x28u)))
		f0 = FLOAT_AT(frame + 0x28u);
	else
		f0 = FLOAT_AT(frame + 0x34u);
	ebp = edi + 0x264F8u;
	MEMF(frame + 0x54u) = (float)x87_round(f0 + x87_float(stack_D4));
	ebx = frame + 0x40u;
	ecx = ebp;
	eax = frame;
	t2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainGridWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
	MEMF(eax + 8u) = (float)t3;
	MEMF(eax + 4u) = (float)t2;
	ebx = frame + 0x4Cu;
	ecx = ebp;
	eax = frame + 0xCu;
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
	t5 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainGridWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
	MEMF(eax + 8u) = (float)t5;
	MEMF(eax + 4u) = (float)t4;
	ecx = x87_ftol(FLOAT_AT(frame));
	MEM32(frame + 0x18u) = ecx;
	if ((int32_t)ecx >= 0)
	{
		eax = MEM32(edi + 0xC0u) - 1u;
		if ((int32_t)eax < (int32_t)ecx)
			MEM32(frame + 0x18u) = eax;
	}
	else
		MEM32(frame + 0x18u) = 0u;
	ebx = x87_ftol(FLOAT_AT(frame + 8u));
	if ((int32_t)ebx >= 0)
	{
		eax = MEM32(edi + 0xC4u) - 1u;
		if ((int32_t)eax < (int32_t)ebx)
			ebx = eax;
	}
	else
		ebx = 0u;
	esi = x87_ftol(x87_round(FLOAT_AT(frame + 0xCu) + 1.0));
	ebp = 0u;
	stack_D4 = esi;
	if ((int32_t)esi >= 0)
	{
		eax = MEM32(edi + 0xC0u) - 1u;
		if ((int32_t)eax < (int32_t)esi)
		{
			stack_D4 = eax;
			esi = stack_D4;
		}
	}
	else
	{
		stack_D4 = ebp;
		esi = stack_D4;
	}
	ecx = x87_ftol(x87_round(FLOAT_AT(frame + 0x14u) + 1.0));
	stack_C0 = ecx;
	if ((int32_t)ebp <= (int32_t)ecx)
	{
		eax = MEM32(edi + 0xC4u) - 1u;
		if ((int32_t)eax < (int32_t)ecx)
		{
			stack_C0 = eax;
			ecx = stack_C0;
		}
	}
	else
	{
		stack_C0 = ebp;
		ecx = stack_C0;
	}
	f0 = x87_round(FLOAT_AT(frame + 4u) - 0.1f);
	edx = ebx;
	stack_C4 = ebp;
	MEM32(frame + 0x3Cu) = edx;
	MEMF(frame + 0x1Cu) = (float)f0;
	if ((int32_t)ecx <= (int32_t)ebx)
	{
		esi = saved_trace;
		edi = saved_handle;
		trace_2 = esi;
		segment = esi;
		arg4 = edi;
		position = ebp;
		transform = ebp;
		entries = HeightmapSweepTriangles_VA;
		count = stack_C4;
		SphereSweepAgainstTriangles(count, entries, transform, position, arg4, segment, trace_2);
		eax = MEM32(esi + 0x28u);
		if (eax == edi)
		{
			MEM32(esi + 0x24u) = 0xFFFFFFFFu;
			MEM32(esi + 0x28u) = ebp;
		}
		g_esp = g_esp + 0xBCu;
		return eax;
	}
	do
	{
		ebp = MEM32(frame + 0x18u);
		if ((int32_t)ebp < (int32_t)esi)
		{
			f0 = (double)(int32_t)MEM32(frame + 0x3Cu);
			MEMF(frame + 0x38u) = (float)f0;
			stack_D0 = (float)x87_round(f0 + 1.0);
			do
			{
				f0 = (double)(int32_t)ebp;
				MEMF(frame + 0x5Cu) = (float)f0;
				ecx = MEM8(shl32(edx, (int)(MEM32(edi + 0xD4u) & 0x1Fu)) + ebp + edx + edi + 0xE8u);
				MEM32(frame + 0x64u) = MEM32(frame + 0x38u);
				eax = edx + 1u;
				MEMF(frame + 0x60u) = (float)(double)(int32_t)ecx;
				MEMF(frame + 0x68u) = (float)f0;
				stack_D8 = MEM8(shl32(eax, (int)(MEM32(edi + 0xD4u) & 0x1Fu)) + eax + ebp + edi + 0xE8u);
				MEM32(frame + 0x70u) = float_to_bits(stack_D0);
				MEMF(frame + 0x6Cu) = (float)(double)(int32_t)stack_D8;
				f0 = x87_round(f0 + 1.0);
				MEMF(frame + 0x74u) = (float)f0;
				stack_D8 = MEM8(shl32(edx, (int)(MEM32(edi + 0xD4u) & 0x1Fu)) + ebp + edx + edi + 0xE9u);
				MEM32(frame + 0x7Cu) = MEM32(frame + 0x38u);
				MEMF(frame + 0x78u) = (float)(double)(int32_t)stack_D8;
				MEMF(frame + 0x80u) = (float)f0;
				eax = MEM8(shl32(eax, (int)(MEM32(edi + 0xD4u) & 0x1Fu)) + eax + ebp + edi + 0xE9u);
				MEM32(frame + 0x88u) = float_to_bits(stack_D0);
				MEMF(frame + 0x84u) = (float)(double)(int32_t)eax;
				if (FLOAT_AT(frame + 0x60u) >= FLOAT_AT(frame + 0x1Cu) || FLOAT_AT(frame + 0x6Cu) >= FLOAT_AT(frame + 0x1Cu) || FLOAT_AT(frame + 0x78u) >= FLOAT_AT(frame + 0x1Cu) || FLOAT_AT(frame + 0x84u) >= FLOAT_AT(frame + 0x1Cu))
				{
					esi = edi + 0x264F8u;
					ebx = frame + 0x5Cu;
					edx = esi;
					eax = frame + 0x8Cu;
					t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
					t7 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainGridCellSize(2)) + FLOAT_AT(edx + 8u));
					MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
					MEMF(eax + 8u) = (float)t7;
					MEMF(eax + 4u) = (float)t6;
					ebx = frame + 0x68u;
					edx = esi;
					eax = frame + 0x98u;
					t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
					t9 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainGridCellSize(2)) + FLOAT_AT(edx + 8u));
					MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
					MEMF(eax + 8u) = (float)t9;
					MEMF(eax + 4u) = (float)t8;
					ebx = frame + 0x74u;
					edx = esi;
					eax = frame + 0xA4u;
					t10 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
					t11 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainGridCellSize(2)) + FLOAT_AT(edx + 8u));
					MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
					MEMF(eax + 8u) = (float)t11;
					MEMF(eax + 4u) = (float)t10;
					ebx = frame + 0x80u;
					edx = esi;
					eax = frame + 0xB0u;
					t12 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainGridCellSize(1)) + FLOAT_AT(edx + 4u));
					t13 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainGridCellSize(2)) + FLOAT_AT(edx + 8u));
					MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainGridCellSize(0)) + FLOAT_AT(edx));
					MEMF(eax + 8u) = (float)t13;
					MEMF(eax + 4u) = (float)t12;
					esi = MEM32(frame + 0x58u);
					vertex_c = frame + 0xA4u;
					vertex_b = frame + 0x98u;
					vertex_a = frame + 0x8Cu;
					BoxBuildFromThreePoints(esi, vertex_a, vertex_b, vertex_c);
					vertex_c = frame + 0xA4u;
					vertex_b = frame + 0xB0u;
					vertex_a = frame + 0x98u;
					esi += 0x94u;
					BoxBuildFromThreePoints(esi, vertex_a, vertex_b, vertex_c);
					edx = MEM32(frame + 0x3Cu);
					MEM32(frame + 0x58u) = esi + 0x94u;
					esi = stack_D4;
					stack_C4 = stack_C4 + 2u;
				}
				ebp++;
			} while ((int32_t)ebp < (int32_t)esi);
			ecx = stack_C0;
		}
		edx++;
		MEM32(frame + 0x3Cu) = edx;
	} while ((int32_t)edx < (int32_t)ecx);
	ebp = 0u;
	esi = saved_trace;
	edi = saved_handle;
	trace_2 = esi;
	segment = esi;
	arg4 = edi;
	position = ebp;
	transform = ebp;
	entries = HeightmapSweepTriangles_VA;
	count = stack_C4;
	SphereSweepAgainstTriangles(count, entries, transform, position, arg4, segment, trace_2);
	eax = MEM32(esi + 0x28u);
	if (eax == edi)
	{
		MEM32(esi + 0x24u) = 0xFFFFFFFFu;
		MEM32(esi + 0x28u) = ebp;
	}
	g_esp = g_esp + 0xBCu;
	return eax;
}

/* Bins the terrain cell entries at 0x26528 by type into the per-type pointer/count arrays at
   0x2A628/0x2A728, then for each of the 64 types walks the list at 0x2A528 and creates an object via
   ArrayAppendSlot (vtable 0x1359B0, cell coordinates in +0x48, type 0x31 in +0x4C), finishing with
   DecalMgrBuildVisibleList on the handle at 0x2A7AC. */
uint32_t TerrainBuildRenderObjects(uint32_t handle, uint32_t view)
{
	uint32_t arg0 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, list_index = 0, terrain = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, saved_view = 0, saved_handle = 0;
	uint32_t t1 = 0;

	saved_handle = handle;
	saved_view = view;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			ebp = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = ebp;
		}
	}
	else
		ebp = vcObjectCacheData;
	terrain = ebp;
	TerrainBuildRenderTree(terrain, view);
	ebx = MEM32(ebp + 0xC8u);
	ebx = ebx * ebx;
	x86_rep_stos32(ebp + 0x2A728u, 0u, 0x20u);
	edi = 0u;
	stack = ebx;
	stack_8 = 0u;
	if ((int32_t)ebx > 0)
	{
		edx = ebp + 0x26528u;
		stack_C = edx;
		do
		{
			if (MEM8(edi + ebp + 0x22528u) != 0u)
			{
				ecx = MEM16(edx + 2u);
				esi = MEM16(edx);
				eax = (ecx << 4) + MEM32(ebp + 0x2A7A8u);
				if (esi != 0u)
				{
					edx = eax + 0xCu;
					do
					{
						eax = MEM32(edx);
						MEM16(MEM32(ebp + eax * 4u + 0x2A628u) + MEM16(ebp + eax * 2u + 0x2A728u) * 2u) = ecx;
						MEM16(ebp + eax * 2u + 0x2A728u) = MEM16(ebp + eax * 2u + 0x2A728u) + 1u;
						ecx++;
						t1 = esi;
						esi = t1 - 1u;
						edx += 0x10u;
					} while (t1 != 1u);
					edi = stack_8;
					ebx = stack;
					edx = stack_C;
				}
			}
			edx += 4u;
			edi++;
			stack_8 = edi;
			stack_C = edx;
		} while ((int32_t)edi < (int32_t)ebx);
	}
	edx = vcObjectCacheHandle;
	ecx = vcObjectCacheData;
	stack_8 = ebp + 0x2A528u;
	eax = ebp + 0x2A728u;
	ebx = 0u;
	stack = eax;
	do
	{
		edi = 0u;
		if (MEM16(eax) != 0u)
		{
			eax = MEM32(stack_8);
			if (eax != edx)
			{
				if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
					stack_10 = edi;
				else
				{
					edx = eax;
					ecx = vcClassByType(eax >> 16);
					vcObjectCacheHandle = edx;
					ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
					vcObjectCacheData = ecx;
					stack_10 = ecx;
				}
			}
			else
				stack_10 = ecx;
			eax = stack_10;
			if ((int32_t)edi < (int32_t)MEM32(eax + 4u))
			{
				stack_C = eax + 0xCu;
				do
				{
					esi = MEM32(stack_C);
					if (esi == edx)
					{
						if (ecx != 0u)
						{
							list_index = 1u;
							arg0 = saved_view;
							eax = ArrayAppendSlot(edx, arg0, list_index);
							DrawRecord_object(eax) = saved_handle;
							DrawRecord_draw(eax) = 0x1359B0u;
							MEM32(eax + 0x48u) = ((uint32_t)(uint16_t)edi << 16) | (uint16_t)ebx;
							DrawRecord_sort_order(eax) = 0x31;
							DrawRecord_sort_handle(eax) = esi;
							DrawRecord_depth_BITS(eax) = 0u;
							edx = vcObjectCacheHandle;
							ecx = vcObjectCacheData;
						}
					}
					else if (esi != 0u && (esi & ~0xFFFFFFu) == 0u)
					{
						eax = vcClassByType(esi >> 16);
						edx = esi;
						vcObjectCacheHandle = edx;
						ecx = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
						vcObjectCacheData = ecx;
						if (ecx != 0u)
						{
							list_index = 1u;
							arg0 = saved_view;
							eax = ArrayAppendSlot(edx, arg0, list_index);
							DrawRecord_object(eax) = saved_handle;
							DrawRecord_draw(eax) = 0x1359B0u;
							MEM32(eax + 0x48u) = ((uint32_t)(uint16_t)edi << 16) | (uint16_t)ebx;
							DrawRecord_sort_order(eax) = 0x31;
							DrawRecord_sort_handle(eax) = esi;
							DrawRecord_depth_BITS(eax) = 0u;
							edx = vcObjectCacheHandle;
							ecx = vcObjectCacheData;
						}
					}
					stack_C = stack_C + 0x24u;
					edi++;
				} while ((int32_t)edi < (int32_t)MEM32(stack_10 + 4u));
			}
		}
		eax = stack + 2u;
		ebx++;
		stack = eax;
		stack_8 = stack_8 + 4u;
	} while ((int32_t)ebx < 0x40);
	handle = MEM32(ebp + 0x2A7ACu);
	eax = DecalMgrBuildVisibleList(handle);
	return eax;
}

/* Resolves the object handle and returns the byte of the grid array at 0xE8 for cell (arg1, arg2),
   addressed as arg2 * (2^(field 0xD4) + 1) + arg1. */
uint32_t TerrainGetCellValue(uint32_t handle, uint32_t column, uint32_t row)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	eax = (eax & ~0xFFu) | MEM8(shl32(row, (int)(MEM32(eax + 0xD4u) & 0x1Fu)) + eax + column + row + 0xE8u);
	return eax;
}

/* Sets the terrain object count at 0xE4 to arg1, releasing the handles in the array at 0x263E8 from
   index arg1 to the old count via vcObjectRelease and then calling vcObjectMarkChanged. */
uint32_t TerrainSetObjectCount(uint32_t handle, uint32_t count)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = eax;
			esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	ebp = count;
	if ((int32_t)MEM32(esi + 0xE4u) <= (int32_t)ebp)
	{
		handle = eax;
		MEM32(esi + 0xE4u) = ebp;
		x86_call(vcObjectMarkChanged_entry, 0x00124FEFu, 1, handle);
		eax = g_eax;
		ignored_3 = g_edx;
		return eax;
	}
	edi = ebp;
	ebx = esi + ebp * 4u + 0x263E8u;
	do
	{
		handle = MEM32(ebx);
		x86_call(vcObjectRelease_entry, 0x00124FCCu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		edi++;
		ebx += 4u;
	} while ((int32_t)edi < (int32_t)MEM32(esi + 0xE4u));
	eax = saved_handle;
	handle = eax;
	MEM32(esi + 0xE4u) = ebp;
	x86_call(vcObjectMarkChanged_entry, 0x00124FEFu, 1, handle);
	eax = g_eax;
	ignored_3 = g_edx;
	return eax;
}

/* Sets the terrain grid dimensions 0xC0/0xC4 (and the derived 0xC8/0xCC/0xD0/0xD4/0xD8/0xDC), calls
   TerrainGridCellInitWorldCorners twice for the two rects, clears the cell and object arrays, and calls
   SceneObjectInsertBoundsAndHitBounds. */
void TerrainInitGrid(uint32_t handle, uint32_t columns, uint32_t rows)
{
	uint32_t corners = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, max_x = 0, max_z = 0, min_x = 0, min_z = 0, object = 0, position = 0, rotation = 0, value = 0;
	uint32_t stack_1FFFFC = 0;

	eax = handle;
	edi = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = columns;
	ecx = rows;
	if (eax != ecx)
		return;
	if (((eax - 1u) & (eax - 2u)) != 0u || ((ecx - 1u) & (ecx - 2u)) != 0u || (int32_t)eax > 0x101 || (int32_t)ecx > 0x101)
		return;
	MEM32(esi + 0xC4u) = ecx;
	value = eax;
	MEM32(esi + 0xC0u) = eax;
	MEM32(esi + 0xC8u) = (int32_t)eax >> 2;
	eax = IntegerLog2(value);
	value = MEM32(esi + 0xC8u);
	MEM32(esi + 0xD4u) = eax;
	eax = IntegerLog2(value);
	ecx = MEM32(esi + 0xC0u);
	MEM32(esi + 0xD8u) = eax;
	MEM32(esi + 0xDCu) = eax + 1u;
	eax = MEM32(esi + 0xC8u);
	MEM32(esi + 0xCCu) = (int32_t)ecx >> 1;
	max_z = MEM32(esi + 0xC4u) - 1u;
	max_x = ecx - 1u;
	min_z = edi;
	MEM32(esi + 0xD0u) = (int32_t)eax >> 1;
	min_x = edi;
	corners = esi + 0x60u;
	ecx = esi;
	TerrainGridCellInitWorldCorners(ecx, corners, min_x, min_z, max_x, max_z);
	max_z = MEM32(esi + 0xC4u) - 1u;
	max_x = MEM32(esi + 0xC0u) - 1u;
	min_z = edi;
	min_x = edi;
	corners = esi + 0x78u;
	ecx = esi;
	TerrainGridCellInitWorldCorners(ecx, corners, min_x, min_z, max_x, max_z);
	edx = MEM32(esi + 0xC0u);
	stack_1FFFFC = MEM32(esi + 0xC4u) - 1u;
	MEM32(esi + 0x26504u) = edi;
	MEM32(esi + 0x26508u) = edi;
	MEM32(esi + 0x2650Cu) = edi;
	MEM32(esi + 0x26514u) = 0x437F0000u;
	MEMF(esi + 0x26510u) = (float)(double)(int32_t)(edx - 1u);
	MEMF(esi + 0x26518u) = (float)(double)(int32_t)stack_1FFFFC;
	x86_rep_stos32(esi + 0xE8u, 0u, 0x4088u);
	x86_rep_stos32(esi + 0x10308u, 0u, 0x4088u);
	x86_rep_stos32(esi + 0x25FE8u, 0u, 0x100u);
	x86_rep_stos32(esi + 0x20528u, 0u, 0x800u);
	x86_rep_stos32(esi + 0x22528u, 0u, 0x400u);
	MEM32(esi + 0x264ECu) = 0x41000000u;
	x86_rep_stos32(esi + 0x23528u, 0u, 0xAB0u);
	position = esi + 0x24u;
	rotation = esi;
	object = esi;
	SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &ignored, &ignored_2);
}

/* Converts the two world-space points of the box into the cached object's local grid coordinates (origin
   +0x264F8, scaled by the constants at 0x1BA31C/0x1BA320/0x1BA324) and returns 1 if any cell of the byte
   grid at +0x22528 (row stride 1<<[+0xD8]) between them is set, else 0 when the box is negative or
   outside the bounds at +0xC0/+0xC4. */
uint32_t TerrainBoxCoversDrawnTile(uint32_t handle, uint32_t box)
{
	uint8_t ecx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack_1FFFFC = 0;
	float stack = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	edi = esi + 0x264F8u;
	ebx = box;
	ecx = edi;
	eax = frame + 0xCu;
	t1 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
	t2 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainGridWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
	MEMF(eax + 8u) = (float)t2;
	MEMF(eax + 4u) = (float)t1;
	ebx = box + 0xCu;
	ecx = edi;
	eax = frame;
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainGridWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
	MEMF(eax + 8u) = (float)t4;
	MEMF(eax + 4u) = (float)t3;
	if (!(FLOAT_AT(frame + 0xCu) < 0.0f) && !(FLOAT_AT(frame + 0x14u) < 0.0f))
	{
		stack_1FFFFC = float_to_bits((float)(double)(int32_t)MEM32(esi + 0xC0u));
		if (!(FLOAT_AT(frame + 0xCu) > x87_float(stack_1FFFFC)))
		{
			stack = (float)(double)(int32_t)MEM32(esi + 0xC4u);
			if (!(FLOAT_AT(frame + 0x14u) > stack) && !(FLOAT_AT(frame) < 0.0f) && !(FLOAT_AT(frame + 8u) < 0.0f) && !(FLOAT_AT(frame) > x87_float(stack_1FFFFC)) && !(FLOAT_AT(frame + 8u) > stack))
			{
				ebx = (int32_t)x87_ftol(FLOAT_AT(frame + 0x14u)) >> 2;
				ebp = (int32_t)x87_ftol(FLOAT_AT(frame)) >> 2;
				stack_1FFFFC = ebp;
				edi = (int32_t)x87_ftol(FLOAT_AT(frame + 8u)) >> 2;
				eax = (int32_t)x87_ftol(FLOAT_AT(frame + 0xCu)) >> 2;
				if ((int32_t)ebp < (int32_t)eax)
				{
					eax = 0u;
					g_esp = g_esp + 0x18u;
					return eax;
				}
				for (;;)
				{
					edx = ebx;
					if ((int32_t)ebx <= (int32_t)edi)
					{
						ecx_2 = (uint8_t)MEM32(esi + 0xD8u);
						do
						{
							if (MEM8(esi + (shl32(edx, (int)(ecx_2 & 0x1Fu)) + eax) + 0x22528u) != 0u)
							{
								eax = 1u;
								g_esp = g_esp + 0x18u;
								return eax;
							}
							edx++;
						} while ((int32_t)edx <= (int32_t)edi);
						ebp = stack_1FFFFC;
					}
					eax++;
					if ((int32_t)ebp < (int32_t)eax)
					{
						eax = 0u;
						g_esp = g_esp + 0x18u;
						return eax;
					}
				}
			}
		}
	}
	eax = 0u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Converts a world point into the cached object's local grid coordinates and returns -1.0 when it is
   negative or outside the bounds at +0xC0/+0xC4, otherwise calls TerrainGridSampleHeightAndNormal with
   it and passes its result back. */
void TerrainGetHeightAtPoint(uint32_t handle, uint32_t point, uint32_t normal, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_esi, double *p_f0)
{
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, frame = 0, normal_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, f0_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	stack = *p_ebx;
	*p_ebx = point;
	ecx = edi + 0x264F8u;
	edx = TerrainGridWorldToCell_VA;
	eax = frame;
	t1 = x87_round(FLOAT_AT(*p_ebx + 8u) - FLOAT_AT(ecx + 8u));
	t2 = x87_round(x87_round(FLOAT_AT(*p_ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
	t3 = x87_round(x87_round(FLOAT_AT(*p_ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
	t4 = x87_round(t1 * (double)TerrainGridWorldToCell(2));
	MEMF(eax) = (float)t2;
	MEMF(eax + 8u) = (float)t4;
	MEMF(eax + 4u) = (float)t3;
	f0 = FLOAT_AT(frame);
	t5 = 0.0f;
	*p_ebx = stack;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
	if (!(f0 < t5))
	{
		f0 = FLOAT_AT(frame + 8u);
		t6 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
		if (!(f0 < t6))
		{
			f0 = (double)(int32_t)MEM32(edi + 0xC0u);
			t7 = FLOAT_AT(frame);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
			if (!(f0 < t7))
			{
				f0 = (double)(int32_t)MEM32(edi + 0xC4u);
				t8 = FLOAT_AT(frame + 8u);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
				if (f0 < t8)
				{
					f0 = -1.0;
					g_esp = g_esp + 0xCu;
					*p_eax = eax;
					*p_f0 = f0;
					return;
				}
				ecx = normal;
				stack = esi;
				normal_2 = ecx;
				esi_2 = frame;
				TerrainGridSampleHeightAndNormal(ecx, edx, esi_2, edi, normal_2, &eax, p_ebx, &f0_2);
				esi_2 = stack;
				g_esp = g_esp + 0xCu;
				*p_eax = eax;
				*p_esi = esi_2;
				*p_f0 = f0_2;
				return;
			}
		}
	}
	f0 = -1.0;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_f0 = f0;
}

/* Converts a world point (arg1) into the cached object's local coordinates (origin +0x264F8, scaled by
   the constants at 0x1BA31C/0x1BA320/0x1BA324) and writes the three floats to arg2. */
void TerrainWorldToGrid(uint32_t handle, uint32_t point, uint32_t local_point, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	ebx = point;
	ecx = eax + 0x264F8u;
	*p_edx = TerrainGridWorldToCell_VA;
	eax = local_point;
	t1 = x87_round((double)Vector3_z(ebx) - FLOAT_AT(ecx + 8u));
	t2 = x87_round(x87_round((double)Vector3_x(ebx) - FLOAT_AT(ecx)) * (double)TerrainGridWorldToCell(0));
	t3 = x87_round(x87_round((double)Vector3_y(ebx) - FLOAT_AT(ecx + 4u)) * (double)TerrainGridWorldToCell(1));
	t4 = x87_round(t1 * (double)TerrainGridWorldToCell(2));
	Vector3_x(eax) = (float)t2;
	Vector3_z(eax) = (float)t4;
	Vector3_y(eax) = (float)t3;
	*p_ecx = ecx;
}

/* Resolves the object handles gathered by SceneGraphCollectObjectsWithTransform into pointers with
   vcClassByType, writes their vertex colors into the terrain mesh with MeshWriteVertexColors, then
   releases each with vcObjectRelease. */
uint32_t TerrainMeshWriteVertexColors(uint32_t ebx, uint32_t mesh_index)
{
	uint32_t box = 0, box_2 = 0, capacity = 0, count = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, flagged_only = 0, frame = 0, handle = 0, handles = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, light_count = 0, light_list = 0, matrix = 0, position = 0, present_count = 0, present_handles = 0, second_capacity = 0, second_count = 0, second_handles = 0, second_present_count = 0, second_present_handles = 0, sphere = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	ebp = mesh_index;
	eax = MEM32(ebx + ebp * 4u + 0x2A528u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x84u;
		return eax;
	}
	matrix = frame + 0x60u;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	edi = ebx + 0x60u;
	box = edi;
	esi = frame + 0x10u;
	MEM32(frame + 4u) = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	TerrainMeshBoundingSphereSetFromBox(esi, box);
	second_count = 0u;
	count = frame;
	flagged_only = 1u;
	second_present_handles = 0u;
	second_present_count = 0u;
	present_handles = 0u;
	present_count = 0u;
	second_handles = 0u;
	second_capacity = 0u;
	handles = frame + 0x20u;
	capacity = 8u;
	sphere = frame + 0x10u;
	box_2 = edi;
	position = frame + 4u;
	matrix = frame + 0x60u;
	SceneGraphCollectObjectsWithTransform(matrix, position, box_2, sphere, capacity, handles, second_capacity, second_handles, present_count, present_handles, second_present_count, second_present_handles, flagged_only, count, second_count);
	edi = MEM32(frame);
	ecx = 0u;
	if ((int32_t)edi <= 0)
	{
		light_count = edi;
		light_list = frame + 0x40u;
		handle = MEM32(ebx + ebp * 4u + 0x2A528u);
		MeshWriteVertexColors(handle, light_list, light_count);
		eax = MEM32(frame);
		esi = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				handle = MEM32(frame + 0x20u + esi * 4u);
				x86_call(vcObjectRelease_entry, 0x001258BAu, 1, handle);
				ignored = g_eax;
				ignored_3 = g_ecx;
				ignored_2 = g_edx;
				eax = MEM32(frame);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		g_esp = g_esp + 0x84u;
		return eax;
	}
	esi = vcObjectCacheHandle;
	edx = vcObjectCacheData;
	do
	{
		eax = MEM32(frame + 0x20u + ecx * 4u);
		if (eax != esi)
		{
			if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				esi = eax;
				edx = vcClassByType(eax >> 16);
				vcObjectCacheHandle = esi;
				edx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
				vcObjectCacheData = edx;
				eax = edx;
			}
		}
		else
			eax = edx;
		MEM32(frame + 0x40u + ecx * 4u) = eax;
		ecx++;
	} while ((int32_t)ecx < (int32_t)edi);
	light_count = edi;
	light_list = frame + 0x40u;
	handle = MEM32(ebx + ebp * 4u + 0x2A528u);
	MeshWriteVertexColors(handle, light_list, light_count);
	eax = MEM32(frame);
	esi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			handle = MEM32(frame + 0x20u + esi * 4u);
			x86_call(vcObjectRelease_entry, 0x001258BAu, 1, handle);
			ignored = g_eax;
			ignored_3 = g_ecx;
			ignored_2 = g_edx;
			eax = MEM32(frame);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	g_esp = g_esp + 0x84u;
	return eax;
}

/* The load callback of vcTerrain (version 8 or later, else 0): reads its grid (TerrainInitGrid, the
   cells' corners) and the objects it holds (TerrainSetObjectCount, vcObjectLoad), then builds the lists
   of the cells' vertex indices and the meshes' vertex buffers (TerrainBuildIndexLists,
   TerrainBuildMeshVertexBuffers) and sets its transform. Hands back 1. */
uint32_t vcTerrain_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t buffer = 0, bytes = 0, columns = 0, columns_2 = 0, corners = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, first_column = 0, first_row = 0, frame = 0, ignored = 0, ignored_2 = 0, matrix = 0, matrix_2 = 0, max_x = 0, max_z = 0, min_x = 0, min_z = 0, position = 0, release_old = 0, rows = 0, rows_2 = 0, terrain = 0, to = 0;
	uint32_t stack_3C = 0, stack_1FFFF4 = 0, saved_version = 0, saved_handle = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	saved_handle = handle;
	saved_version = version;
	if (version < 8u)
	{
		eax = 0u;
		g_esp = g_esp + 0x38u;
		return eax;
	}
	esi = object;
	edi = file;
	to = esi + 0xBCu;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001258FBu, 2, file_2, to);
	ignored = g_edx;
	ebx = esi + 0xC0u;
	to = ebx;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x00125908u, 2, file_2, to);
	ignored = g_edx;
	ebp = esi + 0xC4u;
	to = ebp;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x00125915u, 2, file_2, to);
	ignored = g_edx;
	rows = MEM32(ebp);
	columns = MEM32(ebx);
	handle = saved_handle;
	TerrainInitGrid(handle, columns, rows);
	to = esi + 0x264ECu;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x00125933u, 2, file_2, to);
	ignored = g_edx;
	to = esi + 0xE0u;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x00125940u, 2, file_2, to);
	ignored = g_edx;
	to = esi + 0x264F0u;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x0012594Du, 2, file_2, to);
	ignored = g_edx;
	to = esi + 0x264F4u;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x0012595Au, 2, file_2, to);
	ignored = g_edx;
	count_2 = 1u;
	buffer = esi + 0x264F8u;
	file_2 = edi;
	FileReadTriples(file_2, buffer, count_2, &ignored_2, &ignored);
	max_z = MEM32(ebp) - 1u;
	max_x = MEM32(ebx) - 1u;
	min_z = 0u;
	min_x = 0u;
	corners = esi + 0x60u;
	ecx = esi;
	TerrainGridCellInitWorldCorners(ecx, corners, min_x, min_z, max_x, max_z);
	max_z = MEM32(ebp) - 1u;
	max_x = MEM32(ebx) - 1u;
	min_z = 0u;
	min_x = 0u;
	corners = esi + 0x78u;
	ecx = esi;
	TerrainGridCellInitWorldCorners(ecx, corners, min_x, min_z, max_x, max_z);
	to = frame;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001259A7u, 2, file_2, to);
	ignored = g_edx;
	count = MEM32(frame);
	handle = saved_handle;
	TerrainSetObjectCount(handle, count);
	stack_1FFFF4 = 0u;
	if ((int32_t)MEM32(esi + 0xE4u) > 0)
	{
		stack_3C = esi + 0x263E8u;
		do
		{
			file_2 = edi;
			eax = x86_call(vcObjectLoad_entry, 0x001259DEu, 1, file_2);
			ecx = stack_3C;
			MEM32(ecx) = eax;
			eax = stack_1FFFF4 + 1u;
			stack_3C = ecx + 4u;
			stack_1FFFF4 = eax;
		} while ((int32_t)eax < (int32_t)MEM32(esi + 0xE4u));
	}
	file_2 = edi;
	eax = x86_call(vcObjectLoad_entry, 0x00125A05u, 1, file_2);
	bytes = MEM32(ebp) * MEM32(ebx);
	to = esi + 0xE8u;
	file_2 = edi;
	MEM32(esi + 0x264E8u) = eax;
	x86_call(vcFileReadIfOpen_entry, 0x00125A1Fu, 3, file_2, to, bytes);
	ignored_2 = g_eax;
	ignored = g_edx;
	bytes = MEM32(ebp) * MEM32(ebx);
	to = esi + 0x10308u;
	file_2 = edi;
	x86_call(vcFileReadIfOpen_entry, 0x00125A33u, 3, file_2, to, bytes);
	ignored_2 = g_eax;
	ignored = g_edx;
	count_2 = 0x100u;
	to = esi + 0x25FE8u;
	file_2 = edi;
	x86_call(vcFileReadU32s_entry, 0x00125A45u, 3, file_2, to, count_2);
	ignored_2 = g_eax;
	ignored = g_edx;
	eax = MEM32(esi + 0xC8u);
	count_2 = eax * eax;
	to = esi + 0x20528u;
	file_2 = edi;
	x86_call(vcFileReadU16s_entry, 0x00125A5Eu, 3, file_2, to, count_2);
	ignored = g_edx;
	edx = ((uint64_t)(int64_t)(int32_t)0x55555556u * (uint64_t)(int64_t)(int32_t)(shl32(1u, (int)((MEM32(esi + 0xDCu) << 1) & 0x1Fu)) - 1u)) >> 32;
	bytes = (edx + (edx >> 31)) << 1;
	to = esi + 0x23528u;
	file_2 = edi;
	x86_call(vcFileReadIfOpen_entry, 0x00125A8Cu, 3, file_2, to, bytes);
	ignored_2 = g_eax;
	ignored = g_edx;
	if (saved_version > 8u)
	{
		to = frame + 4u;
		file_2 = edi;
		x86_call(vcFileReadU32_entry, 0x00125AAAu, 2, file_2, to);
		ignored = g_edx;
		to = esi + 0x26520u;
		file_2 = edi;
		x86_call(vcFileReadU32_entry, 0x00125AB7u, 2, file_2, to);
		ignored = g_edx;
		ebx = esi + 0x26524u;
		to = ebx;
		file_2 = edi;
		x86_call(vcFileReadU32_entry, 0x00125AC4u, 2, file_2, to);
		ignored = g_edx;
		ebp = saved_handle;
		count = MEM32(frame + 4u);
		handle = ebp;
		vcObjectSetObjectCount(handle, count);
		count = MEM32(ebx);
		handle = ebp;
		vcObjectSetEntryCount(handle, count);
		ebx = 0u;
		if ((int32_t)MEM32(esi + 0x2651Cu) > 0)
		{
			ebp = esi + 0x2A528u;
			do
			{
				file_2 = edi;
				eax = x86_call(vcObjectLoad_entry, 0x00125AF7u, 1, file_2);
				MEM32(ebp) = eax;
				ebp += 4u;
				ebx++;
			} while ((int32_t)ebx < (int32_t)MEM32(esi + 0x2651Cu));
		}
		eax = MEM32(esi + 0xC8u);
		count_2 = eax * eax;
		to = esi + 0x26528u;
		file_2 = edi;
		x86_call(vcFileReadU32s_entry, 0x00125B24u, 3, file_2, to, count_2);
		ignored_2 = g_eax;
		ignored = g_edx;
		eax = MEM32(esi + 0x26524u);
		ebx = MEM32(esi + 0x2A7A8u);
		if ((int32_t)eax > 0)
		{
			ebp = eax;
			do
			{
				count_2 = 1u;
				buffer = ebx;
				file_2 = edi;
				FileReadTriples(file_2, buffer, count_2, &ignored_2, &ignored);
				to = ebx + 0xCu;
				file_2 = edi;
				x86_call(vcFileReadU32_entry, 0x00125B53u, 2, file_2, to);
				ignored = g_edx;
				t1 = ebp;
				ebp = t1 - 1u;
				ebx += 0x10u;
			} while (t1 != 1u);
		}
	}
	eax = MEM32(esi + 0xC8u);
	rows_2 = eax;
	columns_2 = eax;
	first_row = 0u;
	first_column = 0u;
	terrain = esi;
	TerrainBuildMeshVertexBuffers(terrain, first_column, first_row, columns_2, rows_2);
	matrix_2 = frame + 0x14u;
	Matrix3x3Identity(matrix_2, &ignored_2, &ignored);
	position = frame + 8u;
	matrix = frame + 0x14u;
	handle = saved_handle;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	SceneObjectSetTransform(handle, matrix, position);
	release_old = 0u;
	edx = esi;
	TerrainBuildIndexLists(edx, release_old);
	eax = 1u;
	g_esp = g_esp + 0x38u;
	return eax;
}

/* The in_use callback of vcTerrain, which does the work of a last touch: rebuilds the meshes' vertex
   buffers, the grid of least and greatest heights and the vertex colours of each of its meshes
   (TerrainBuildMeshVertexBuffers, TerrainBuildMinMaxHeightGrid, TerrainMeshWriteVertexColors), then says
   it is not in use (0). gcLevel_Load puts the level's terrains through vcObjectReleaseLater, which runs
   it. */
uint32_t vcTerrain_InUse(uint32_t object)
{
	uint32_t columns = 0, columns_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, first_column = 0, first_column_2 = 0, first_row = 0, first_row_2 = 0, mesh_index = 0, rows = 0, terrain = 0;

	esi = object;
	eax = vcTerrain_tiles_across(esi);
	rows = eax;
	columns = eax;
	first_row = 0u;
	first_column = 0u;
	terrain = esi;
	TerrainBuildMeshVertexBuffers(terrain, first_column, first_row, columns, rows);
	ecx = vcTerrain_tiles_across(esi);
	columns_2 = ecx;
	first_row_2 = 0u;
	first_column_2 = 0u;
	TerrainBuildMinMaxHeightGrid(ecx, esi, first_column_2, first_row_2, columns_2);
	edi = 0u;
	if (vcTerrain_mesh_count(esi) > 0)
	{
		do
		{
			mesh_index = edi;
			ebx = esi;
			TerrainMeshWriteVertexColors(ebx, mesh_index);
			edi++;
		} while ((int32_t)edi < vcTerrain_mesh_count(esi));
	}
	eax = 0u;
	return eax;
}

/* Registers the vcTerrain class (class 0xE) with its callbacks and the scene functions of its type (a
   line sweep, a heightmap sweep). */
void vcTerrain_Register(uint32_t edx)
{
	uint32_t capacity = 0, desc = 0, ecx = 0, frame = 0, functions = 0, type = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	edx = (edx & ~0xFFFFu) | MEM16(VcTerrainText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	ecx = MEM32(VcTerrainText_VA + 0x4u);
	MEM32(frame + 4u) = MEM32(VcTerrainText_VA);
	capacity = 2u;
	desc = frame;
	MEM32(frame + 0x30u) = 1u;
	MEM32(frame + 0x3Cu) = 0x122F30u;
	MEM32(frame + 0x54u) = 0x122FD0u;
	MEM32(frame + 0x34u) = 0x122D40u;
	MEM32(frame + 0x4Cu) = 0x123E50u;
	MEM32(frame + 0x38u) = 0x122E60u;
	MEM32(frame + 0x40u) = 0x1258D0u;
	MEM32(frame + 0x44u) = 0x123090u;
	MEM32(frame + 0x50u) = 0x125BC0u;
	MEM32(frame) = 0xEu;
	MEM32(frame + 8u) = ecx;
	MEM16(frame + 0xCu) = edx;
	MEM32(frame + 0x24u) = 0x6D6876u;
	MEM32(frame + 0x28u) = 9u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00125CBFu, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	functions = frame + 0x5Cu;
	type = 0xEu;
	MEM32(frame + 0x7Cu) = 0x127D80u;
	MEM32(frame + 0x64u) = 0x124C80u;
	MEM32(frame + 0x78u) = 0x1243F0u;
	MEM32(frame + 0x68u) = 0x124600u;
	MEM32(frame + 0x60u) = 0x123230u;
	x86_call(vcSceneObjectRegisterType_entry, 0x00125D06u, 2, type, functions);
	g_esp = g_esp + 0x84u;
}

/* Reads the 6-bit type of grid cell (eax, edi) from the 16-bit cell table at 0x20528, writes arg0 into
   the cell's byte table at 0x22528, and appends a node holding cellIndex*0x19 to the bucket list at
   0x240C28 indexed by that type, bumping the node pool pointer at 0x1BAC44. */
uint32_t TerrainQueueTile(uint32_t eax, uint32_t edi, uint8_t plane_mask)
{
	uint32_t ebp = 0, ecx = 0, edx = 0, esi = 0;

	edx = TerrainDrawing;
	esi = shl32(eax, (int)(MEM32(edx + 0xD8u) & 0x1Fu));
	ebp = MEM8(edx + (esi + edi) * 2u + 0x20528u) & 0x3Fu;
	MEM8(esi + edx + edi + 0x22528u) = plane_mask;
	ecx = TerrainCellNodeNext;
	eax = (shl32(eax, (int)(MEM32(edx + 0xD8u) & 0x1Fu)) + edi) * 0x19u;
	MEM32(ecx) = eax;
	MEM32(ecx + 4u) = TerrainCellLists(ebp);
	TerrainCellLists(ebp) = ecx;
	TerrainCellNodeNext = ecx + 8u;
	return eax;
}

/* Calls vcBoxCenter to get the box center, then computes the distance from the center to the box corner
   and stores half of it as the radius at esi+0xC. */
void TerrainBoundingSphereSetFromBox(uint32_t esi, uint32_t box)
{
	uint32_t centre = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0;
	uint32_t saved_box = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_box = box;
	edx = box;
	centre = esi;
	box = edx;
	x86_call(vcBoxCenter_entry, 0x0012BE0Fu, 2, box, centre);
	ignored = g_ecx;
	ebx = edx + 0xCu;
	ecx = saved_box;
	f0 = x87_round(FLOAT_AT(ebx) - (double)LevelBox_min_x(ecx));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)LevelBox_min_y(ecx));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)LevelBox_min_z(ecx));
	Sphere_radius(esi) = (float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
}

/* Reads a heightmap byte at edx+0xE8 using arg1 and arg2, then transforms the grid coordinates by the
   matrix at edx+0x264F8 and global scales at 0x1BA460/4/8, writing the world position to arg0. */
void TerrainGetWorldPosition(uint32_t edx, uint32_t position, uint32_t column, uint32_t row)
{
	uint32_t eax = 0, ebx = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	eax = position;
	Vector3_x(eax) = (float)(double)(int32_t)column;
	Vector3_y(eax) = (float)(double)(int32_t)MEM8(shl32(row, (int)(MEM32(edx + 0xD4u) & 0x1Fu)) + edx + column + row + 0xE8u);
	Vector3_z(eax) = (float)(double)(int32_t)row;
	ebx = position;
	edx += 0x264F8u;
	eax = position;
	t1 = x87_round((double)Vector3_z(ebx) * (double)TerrainMeshCellSize(2));
	t2 = x87_round(x87_round((double)Vector3_x(ebx) * (double)TerrainMeshCellSize(0)) + FLOAT_AT(edx));
	t3 = x87_round(x87_round((double)Vector3_y(ebx) * (double)TerrainMeshCellSize(1)) + FLOAT_AT(edx + 4u));
	t4 = x87_round(t1 + FLOAT_AT(edx + 8u));
	Vector3_x(eax) = (float)t2;
	Vector3_z(eax) = (float)t4;
	Vector3_y(eax) = (float)t3;
}

/* Computes the cross product of the edge vectors arg2-arg1 and arg3-arg2 from two 3D point pairs and
   writes the resulting normal at arg0, then hands it to VectorNormalize. */
void TriangleComputeNormal(uint32_t normal, uint32_t point_a, uint32_t point_b, uint32_t point_c)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0, ignored = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	ebx = point_b;
	ecx = point_a;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = point_c;
	ecx = point_b;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx = frame + 0xCu;
	ecx = frame;
	eax = normal;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	VectorNormalize(normal, &ignored, &ignored64);
	g_esp = g_esp + 0x18u;
}

/* computes the world positions of a terrain cell's corners with TerrainGetWorldPosition and its triangle
   normal with TriangleComputeNormal, picking the triangle diagonal by the low bit of arg4. */
void TerrainCellComputeTriangleNormal(uint32_t terrain, uint32_t normal, uint32_t column, uint32_t row, uint8_t triangle)
{
	uint32_t column_2 = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, normal_2 = 0, point_a = 0, point_b = 0, point_c = 0, position = 0, row_2 = 0;
	uint32_t saved_normal = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	saved_normal = normal;
	if ((triangle & 1u) == 0u)
	{
		ebx = column;
		edi = terrain;
		ebp = row;
		esi = ebp + 1u;
		row_2 = esi;
		column_2 = ebx;
		position = frame;
		edx = edi;
		TerrainGetWorldPosition(edx, position, column_2, row_2);
		row_2 = esi;
		ebx++;
		column_2 = ebx;
		position = frame + 0xCu;
		edx = edi;
		TerrainGetWorldPosition(edx, position, column_2, row_2);
		row_2 = ebp;
		column_2 = ebx;
		position = frame + 0x18u;
		edx = edi;
		TerrainGetWorldPosition(edx, position, column_2, row_2);
		point_c = frame + 0x18u;
		point_b = frame + 0xCu;
		point_a = frame;
		normal_2 = saved_normal;
		TriangleComputeNormal(normal_2, point_a, point_b, point_c);
		g_esp = g_esp + 0x24u;
		return;
	}
	esi = row;
	edi = column;
	ebx = terrain;
	row_2 = esi;
	column_2 = edi;
	position = frame;
	edx = ebx;
	TerrainGetWorldPosition(edx, position, column_2, row_2);
	row_2 = esi + 1u;
	column_2 = edi;
	position = frame + 0xCu;
	edx = ebx;
	TerrainGetWorldPosition(edx, position, column_2, row_2);
	row_2 = esi;
	column_2 = edi + 1u;
	position = frame + 0x18u;
	edx = ebx;
	TerrainGetWorldPosition(edx, position, column_2, row_2);
	point_c = frame + 0x18u;
	point_b = frame + 0xCu;
	point_a = frame;
	normal_2 = saved_normal;
	TriangleComputeNormal(normal_2, point_a, point_b, point_c);
	g_esp = g_esp + 0x24u;
}

/* Averages the triangle normals that TerrainCellComputeTriangleNormal returns for the up to four
   triangles around the grid vertex and normalizes the sum with Vector3Normalize. */
void TerrainVertexComputeNormal(uint32_t terrain, uint32_t normal, uint32_t column, uint32_t row)
{
	uint8_t triangle = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, vector = 0;
	uint32_t saved_normal = 0;
	float stack_1FFFF8 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	saved_normal = normal;
	ebp = column;
	esi = row;
	edi = terrain;
	MEM32(frame) = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	if ((int32_t)ebp > 1)
	{
		triangle = 0u;
		row = esi;
		column = ebp - 1u;
		normal = frame + 0x14u;
		terrain = edi;
		TerrainCellComputeTriangleNormal(terrain, normal, column, row, triangle);
		MEM32(frame) = frame + 8u;
		ebx = MEM32(frame);
		ecx = frame + 0x14u;
		eax = frame + 8u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		triangle = 1u;
		row = esi;
		column = ebp - 1u;
		normal = frame + 0x14u;
		terrain = edi;
		TerrainCellComputeTriangleNormal(terrain, normal, column, row, triangle);
		MEM32(frame) = frame + 8u;
		ebx = MEM32(frame);
		ecx = frame + 0x14u;
		eax = frame + 8u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		MEM32(frame) = 2u;
		if ((int32_t)esi > 1)
		{
			triangle = 1u;
			row = esi - 1u;
			column = ebp - 1u;
			normal = frame + 0x14u;
			terrain = edi;
			TerrainCellComputeTriangleNormal(terrain, normal, column, row, triangle);
			MEM32(frame) = frame + 8u;
			ebx = MEM32(frame);
			ecx = frame + 0x14u;
			eax = frame + 8u;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
			MEM32(frame) = 3u;
		}
	}
	if ((int32_t)ebp < (int32_t)(MEM32(edi + 0xC0u) - 1u))
	{
		triangle = 0u;
		row = esi;
		column = ebp;
		normal = frame + 0x14u;
		terrain = edi;
		TerrainCellComputeTriangleNormal(terrain, normal, column, row, triangle);
		MEM32(frame + 4u) = frame + 8u;
		ebx = MEM32(frame + 4u);
		ecx = frame + 0x14u;
		eax = frame + 8u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		MEM32(frame) = MEM32(frame) + 1u;
		if ((int32_t)esi > 1)
		{
			triangle = 0u;
			esi--;
			row = esi;
			column = ebp;
			normal = frame + 0x14u;
			terrain = edi;
			TerrainCellComputeTriangleNormal(terrain, normal, column, row, triangle);
			MEM32(frame + 4u) = frame + 8u;
			ebx = MEM32(frame + 4u);
			ecx = frame + 0x14u;
			eax = frame + 8u;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			triangle = 1u;
			row = esi;
			column = ebp;
			normal = saved_normal;
			terrain = edi;
			TerrainCellComputeTriangleNormal(terrain, normal, column, row, triangle);
			MEM32(frame + 4u) = frame + 8u;
			ebx = MEM32(frame + 4u);
			ecx = frame + 0x14u;
			eax = frame + 8u;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			MEM32(frame) = MEM32(frame) + 2u;
		}
	}
	stack_1FFFF8 = (float)x87_round(1.0 / (double)(int32_t)MEM32(frame));
	ebx = frame + 8u;
	eax = saved_normal;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * stack_1FFFF8);
	t7 = x87_round(FLOAT_AT(ebx + 8u) * stack_1FFFF8);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack_1FFFF8);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t7;
	vector = saved_normal;
	Vector3Normalize(vector);
	g_esp = g_esp + 0x20u;
}

/* Locks the D3D vertex buffer with D3DVertexBuffer_Lock2 and fills each 9-float vertex of the grid from
   the byte array at esi_2+0xE8 and the texture-index array at esi_2+0x10308, calling
   TerrainVertexComputeNormal for the position and LightListComputePackedColor for the color, and setting
   the UVs and fog/alpha term from crt_modf and the heights at esi_2+0x264F8. */
void TerrainMeshBuildVertexBuffer(uint32_t terrain, uint32_t column, uint32_t row, uint32_t objects, uint32_t object_count)
{
	uint8_t ecx_2 = 0;
	uint32_t arg0 = 0, arg1 = 0, color = 0, column_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, integer_part = 0, lock_flags = 0, normal = 0, position = 0, row_2 = 0, vertex_buffer = 0;
	uint32_t saved_objects = 0, stack_1FFFF8 = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0, f0_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	stack_1FFFFC = column;
	stack_1FFFF8 = row;
	saved_objects = objects;
	eax = column;
	ebp = row;
	esi = terrain;
	edx = shl32(ebp, (int)(MEM32(esi + 0xD8u) & 0x1Fu));
	MEM32(frame + 0x20u) = ebp * 4u;
	edi = MEM16(esi + (edx + eax) * 2u + 0x20528u);
	MEM32(frame + 0x1Cu) = eax << 2;
	MEM32(frame + 0x2Cu) = edi;
	MEMF(frame + 0x58u) = (float)(double)(int32_t)MEM32(frame + 0x1Cu);
	f0 = (double)(int32_t)MEM32(frame + 0x20u);
	MEM32(frame + 0x5Cu) = 0u;
	MEM32(frame + 0x24u) = esi + 0x264F8u;
	MEM32(frame + 0x28u) = frame + 0x58u;
	MEMF(frame + 0x60u) = (float)f0;
	ebx = MEM32(frame + 0x28u);
	edx = MEM32(frame + 0x24u);
	eax = frame + 0x64u;
	t1 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainMeshCellSize(1)) + FLOAT_AT(edx + 4u));
	t2 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainMeshCellSize(2)) + FLOAT_AT(edx + 8u));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainMeshCellSize(0)) + FLOAT_AT(edx));
	MEMF(eax + 8u) = (float)t2;
	MEMF(eax + 4u) = (float)t1;
	MEM32(frame + 8u) = frame + 0x7Cu;
	color = MEM32(frame + 8u);
	LevelAmbientColorGet(color, &ecx, &ignored);
	MEM32(frame + 8u) = frame + 0x44u;
	MEMD(frame) = x87_round((double)(int32_t)column * FLOAT_AT(esi + 0x264ECu));
	arg0 = MEM32(frame);
	arg1 = MEM32(frame + 4u);
	integer_part = MEM32(frame + 8u);
	g_ecx = ecx;
	g_edx = ignored;
	x86_call(crt_modf, 0x0012C6A1u, 3, arg0, arg1, integer_part);
	ecx = g_ecx;
	ignored = g_edx;
	f0_2 = x87_pop();
	MEMF(frame + 0x44u) = (float)f0_2;
	ecx = frame + 0x3Cu;
	MEM32(frame + 8u) = ecx;
	MEMD(frame) = x87_round((double)(int32_t)stack_1FFFF8 * FLOAT_AT(esi + 0x264ECu));
	arg0 = MEM32(frame);
	arg1 = MEM32(frame + 4u);
	integer_part = MEM32(frame + 8u);
	g_ecx = ecx;
	x86_call(crt_modf, 0x0012C6C5u, 3, arg0, arg1, integer_part);
	ecx = g_ecx;
	ignored = g_edx;
	f0_2 = x87_pop();
	ecx_2 = (uint8_t)MEM32(esi + 0xD8u);
	MEMF(frame + 0x48u) = (float)f0_2;
	edx = VertexBufferGlobal;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 4u) = edx;
	ebp = (shl32(ebp, (int)(ecx_2 & 0x1Fu)) + stack_1FFFFC) * 0x19u;
	vertex_buffer = MEM32(frame + 4u);
	lock_flags = MEM32(frame + 8u);
	x86_call(D3DVertexBuffer_Lock2, 0x0012C6EEu, 2, vertex_buffer, lock_flags);
	eax = g_eax;
	ignored_2 = g_ecx;
	ignored = g_edx;
	ebp = eax + ebp * 9u * 4u;
	MEM32(frame + 0x28u) = frame + 0x64u;
	MEM32(frame + 0x30u) = frame + 0x4Cu;
	MEM32(frame + 0x38u) = objects + object_count * 4u;
	eax = MEM32(frame + 0x2Cu) & 0x100u;
	edx = TerrainPatchVertex_detail_u_VA(TerrainPatchVertices_VA);
	ecx = 0x1BA66Cu;
	MEM32(frame + 0x24u) = ebp;
	MEM32(frame + 0x3Cu) = eax;
	stack = TerrainPatchVertex_detail_u_VA(TerrainPatchVertices_VA);
	stack_1FFFF8 = 0x1BA66Cu;
	stack_1FFFFC = (((int32_t)edi >> 6) & 3u) * 0x64u + TerrainPatchUvRotations_VA;
	for (;;)
	{
		eax = MEM32(ecx - 4u) + MEM32(frame + 0x1Cu);
		edi = MEM32(ecx) + MEM32(frame + 0x20u);
		MEM32(frame + 0x4Cu) = MEM32(edx - 0x1Cu);
		ebx = shl32(edi, (int)(MEM32(esi + 0xD4u) & 0x1Fu));
		ecx = MEM32(edx - 0x14u);
		MEM32(frame + 0x34u) = eax;
		MEM32(frame + 0x2Cu) = MEM8(ebx + edi + eax + esi + 0xE8u);
		MEM32(frame + 0x54u) = ecx;
		MEMF(frame + 0x50u) = (float)(double)(int32_t)MEM32(frame + 0x2Cu);
		ebx = MEM32(frame + 0x30u);
		edx = MEM32(frame + 0x28u);
		eax = MEM32(frame + 0x24u);
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainMeshCellSize(1)) + FLOAT_AT(edx + 4u));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainMeshCellSize(2)) + FLOAT_AT(edx + 8u));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainMeshCellSize(0)) + FLOAT_AT(edx));
		MEMF(eax + 8u) = (float)t4;
		MEMF(eax + 4u) = (float)t3;
		ebx = MEM32(frame + 0x34u);
		MEM32(frame + 8u) = edi;
		MEM32(frame + 4u) = ebx;
		MEM32(frame) = frame + 0x70u;
		terrain = esi;
		normal = MEM32(frame);
		column_2 = MEM32(frame + 4u);
		row_2 = MEM32(frame + 8u);
		TerrainVertexComputeNormal(terrain, normal, column_2, row_2);
		edx = MEM32(frame + 0x38u);
		normal = frame + 0x70u;
		ecx = saved_objects;
		position = ebp;
		eax = frame + 0x7Cu;
		eax = LightListComputePackedColor(eax, ecx, edx, position, normal);
		MEM32(ebp + 0xCu) = eax;
		eax = MEM32(frame + 0x3Cu);
		MEM32(ebp + 0x10u) = MEM32(esi + MEM8(shl32(edi, (int)(MEM32(esi + 0xD4u) & 0x1Fu)) + edi + ebx + esi + 0x10308u) * 4u + 0x25FE8u);
		if (eax == 0u)
			MEM32(ebp + 0x14u) = MEM32(MEM32(stack_1FFFFC) * 9u * 4u + TerrainPatchVertex_u_VA(TerrainPatchVertices_VA));
		else
			MEMF(ebp + 0x14u) = (float)x87_round(1.0 - FLOAT_AT(MEM32(stack_1FFFFC) * 9u * 4u + TerrainPatchVertex_u_VA(TerrainPatchVertices_VA)));
		ecx = stack_1FFFFC;
		MEM32(ebp + 0x18u) = MEM32(MEM32(ecx) * 9u * 4u + TerrainPatchVertex_v_VA(TerrainPatchVertices_VA));
		eax = stack;
		stack_1FFFFC = ecx + 4u;
		ebp += 0x24u;
		MEMF(ebp - 8u) = (float)x87_round(x87_round(FLOAT_AT(esi + 0x264ECu) * FLOAT_AT(eax)) + FLOAT_AT(frame + 0x44u));
		eax += 0x24u;
		f0 = x87_round(FLOAT_AT(eax - 0x20u) * FLOAT_AT(esi + 0x264ECu));
		ecx = stack_1FFFF8 + 8u;
		stack_1FFFF8 = ecx;
		MEM32(frame + 0x24u) = ebp;
		stack = eax;
		MEMF(ebp - 4u) = (float)x87_round(f0 + FLOAT_AT(frame + 0x48u));
		if ((int32_t)ecx >= 0x1BA734)
			break;
		edx = eax;
	}
	g_esp = g_esp + 0x88u;
}

/* Builds the terrain's mesh by setting up an identity matrix with Matrix3x3Identity and a box with
   Vector3Set and TerrainBoundingSphereSetFromBox, collecting objects via
   SceneGraphCollectObjectsWithTransform, resolving their handles through vcObjectCacheHandle and
   vcClassByType, calling TerrainMeshBuildVertexBuffer for each grid cell, then releasing them with
   vcObjectRelease. */
uint32_t TerrainBuildMeshVertexBuffers(uint32_t terrain, uint32_t first_column, uint32_t first_row, uint32_t columns, uint32_t rows)
{
	uint32_t box = 0, box_2 = 0, capacity = 0, column = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, flagged_only = 0, frame = 0, handle = 0, handles = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_count = 0, objects = 0, out = 0, position = 0, present_count = 0, present_handles = 0, row = 0, second_capacity = 0, second_count = 0, second_handles = 0, second_present_count = 0, second_present_handles = 0, sphere = 0, x = 0, y = 0, z = 0;
	uint32_t saved_rows = 0, saved_columns = 0, saved_first_row = 0, saved_first_column = 0, saved_terrain = 0;

	g_esp = g_esp - 0x848u;
	frame = g_esp;
	saved_terrain = terrain;
	saved_first_column = first_column;
	saved_first_row = first_row;
	saved_columns = columns;
	saved_rows = rows;
	matrix = frame + 0x24u;
	Matrix3x3Identity(matrix, &ignored, &ignored_2);
	z = 0u;
	y = 0u;
	x = 0u;
	out = frame + 8u;
	Vector3Set(out, x, y, z);
	edi = saved_terrain + 0x60u;
	box = edi;
	esi = frame + 0x14u;
	TerrainBoundingSphereSetFromBox(esi, box);
	second_count = 0u;
	count = frame;
	flagged_only = 0u;
	second_present_handles = 0u;
	second_present_count = 0u;
	present_handles = 0u;
	present_count = 0u;
	second_handles = 0u;
	second_capacity = 0u;
	handles = frame + 0x48u;
	capacity = 0x100u;
	sphere = frame + 0x14u;
	box_2 = edi;
	position = frame + 8u;
	matrix = frame + 0x24u;
	SceneGraphCollectObjectsWithTransform(matrix, position, box_2, sphere, capacity, handles, second_capacity, second_handles, present_count, present_handles, second_present_count, second_present_handles, flagged_only, count, second_count);
	ebp = MEM32(frame);
	ecx = 0u;
	if ((int32_t)ebp > 0)
	{
		esi = vcObjectCacheHandle;
		edx = vcObjectCacheData;
		do
		{
			eax = MEM32(frame + 0x48u + ecx * 4u);
			if (eax != esi)
			{
				if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					esi = eax;
					edx = vcClassByType(eax >> 16);
					vcObjectCacheHandle = esi;
					edx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
					vcObjectCacheData = edx;
					eax = edx;
				}
			}
			else
				eax = edx;
			MEM32(frame + 0x448u + ecx * 4u) = eax;
			ecx++;
		} while ((int32_t)ecx < (int32_t)ebp);
	}
	edi = saved_first_row;
	eax = saved_rows + edi;
	MEM32(frame + 4u) = eax;
	if ((int32_t)eax <= (int32_t)edi)
	{
		esi = 0u;
		if ((int32_t)ebp > 0)
		{
			do
			{
				handle = MEM32(frame + 0x48u + esi * 4u);
				x86_call(vcObjectRelease_entry, 0x0012CA6Au, 1, handle);
				ignored = g_eax;
				ignored_3 = g_ecx;
				ignored_2 = g_edx;
				eax = MEM32(frame);
				esi++;
			} while ((int32_t)esi < (int32_t)eax);
		}
		g_esp = g_esp + 0x848u;
		return eax;
	}
	esi = saved_first_column;
	ebx = esi + saved_columns;
	do
	{
		if ((int32_t)esi < (int32_t)ebx)
		{
			do
			{
				object_count = ebp;
				objects = frame + 0x448u;
				row = edi;
				column = esi;
				terrain = saved_terrain;
				TerrainMeshBuildVertexBuffer(terrain, column, row, objects, object_count);
				ebp = MEM32(frame);
				esi++;
			} while ((int32_t)esi < (int32_t)ebx);
			eax = MEM32(frame + 4u);
			esi = saved_first_column;
		}
		edi++;
	} while ((int32_t)edi < (int32_t)eax);
	esi = 0u;
	if ((int32_t)ebp > 0)
	{
		do
		{
			handle = MEM32(frame + 0x48u + esi * 4u);
			x86_call(vcObjectRelease_entry, 0x0012CA6Au, 1, handle);
			ignored = g_eax;
			ignored_3 = g_ecx;
			ignored_2 = g_edx;
			eax = MEM32(frame);
			esi++;
		} while ((int32_t)esi < (int32_t)eax);
	}
	g_esp = g_esp + 0x848u;
	return eax;
}

/* For tile index ecx reads two bytes per tile from the tile map at 0x248D3C, writes the tile's integer
   coordinates as floats into the passed output and then scales/offsets two vertex positions by the
   constants at 0x1BA460-0x1BA468. */
void TerrainTileVertexSet(uint32_t ecx, uint32_t box, uint32_t x, uint32_t z, uint32_t x_end, uint32_t z_end)
{
	uint8_t eax_2 = 0, ebp = 0, ecx_3 = 0;
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, esi = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	ebx = TerrainDrawing;
	edx = box;
	edi = ecx;
	ebp = (uint8_t)(MEM32(ebx + 0xDCu) - edi + 1u);
	eax = shl32((uint32_t)sar32((int32_t)z, (int)(ebp & 0x1Fu)), (int)(edi & 0x1Fu));
	ecx_2 = TerrainMeshLevelStarts(edi);
	edi = ebx + 0x264F8u;
	eax = eax + ecx_2 + sar32((int32_t)x, (int)(ebp & 0x1Fu));
	ecx_3 = MEM8(ebx + eax * 2u + 0x23529u);
	eax_2 = MEM8(ebx + eax * 2u + 0x23528u);
	LevelBox_min_x(edx) = (float)(double)(int32_t)x;
	esi = edx + 0xCu;
	LevelBox_min_y(edx) = (float)(double)(int32_t)eax_2;
	LevelBox_min_z(edx) = (float)(double)(int32_t)z;
	MEMF(esi) = (float)(double)(int32_t)x_end;
	LevelBox_max_y(edx) = (float)(double)(int32_t)ecx_3;
	LevelBox_max_z(edx) = (float)(double)(int32_t)z_end;
	ebx = box;
	edx = edi;
	eax = box;
	t1 = x87_round((double)LevelBox_min_z(ebx) * (double)TerrainMeshCellSize(2));
	t2 = x87_round(x87_round((double)LevelBox_min_x(ebx) * (double)TerrainMeshCellSize(0)) + FLOAT_AT(edx));
	t3 = x87_round(x87_round((double)LevelBox_min_y(ebx) * (double)TerrainMeshCellSize(1)) + FLOAT_AT(edx + 4u));
	t4 = x87_round(t1 + FLOAT_AT(edx + 8u));
	LevelBox_min_x(eax) = (float)t2;
	LevelBox_min_z(eax) = (float)t4;
	LevelBox_min_y(eax) = (float)t3;
	ebx = esi;
	edx = edi;
	eax = esi;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * (double)TerrainMeshCellSize(2));
	t6 = x87_round(x87_round(FLOAT_AT(ebx) * (double)TerrainMeshCellSize(0)) + FLOAT_AT(edx));
	t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)TerrainMeshCellSize(1)) + FLOAT_AT(edx + 4u));
	t8 = x87_round(t5 + FLOAT_AT(edx + 8u));
	MEMF(eax) = (float)t6;
	MEMF(eax + 8u) = (float)t8;
	MEMF(eax + 4u) = (float)t7;
}

/* Recursively builds a terrain render-tree node: it offsets the tile corners by the quadrant constants
   at 0x248D28-0x248D34, sets the tile's vertices with TerrainTileVertexSet, culls it with BoxTestPlanes
   (returning if the box is rejected), and while the depth is under MEM32(0x248D3C)+0xD8 recurses into
   its four children, otherwise passing the tile to TerrainQueueTile. */
uint32_t TerrainBuildRenderTreeNode(uint32_t depth, uint32_t x, uint32_t z, uint32_t plane_mask)
{
	uint8_t plane_mask_2 = 0;
	uint32_t box = 0, box_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, planes = 0, skip_mask = 0, x_end = 0, z_end = 0;
	uint32_t saved_esi = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	ebx = depth;
	ebp = z;
	eax = sar32((int32_t)MEM32(TerrainDrawing + 0xCCu), (int)(ebx & 0x1Fu));
	esi = plane_mask;
	edi = x;
	ecx = eax + edi;
	edx = eax + ebp;
	MEM32(frame + 0x18u) = edi;
	MEM32(frame + 0x1Cu) = ebp;
	MEM32(frame + 0x20u) = ecx;
	MEM32(frame + 0x24u) = ebp;
	MEM32(frame + 0x28u) = edi;
	MEM32(frame + 0x2Cu) = edx;
	MEM32(frame + 0x30u) = ecx;
	MEM32(frame + 0x34u) = edx;
	if (esi != 0x7Fu)
	{
		z_end = edx + eax;
		x_end = ecx + eax;
		z = ebp;
		x = edi;
		box_2 = frame;
		ecx = ebx;
		TerrainTileVertexSet(ecx, box_2, x, z, x_end, z_end);
		skip_mask = esi;
		box = frame;
		planes = TerrainViewPlanes;
		eax = BoxTestPlanes(planes, box, skip_mask);
		esi = eax;
		if (esi == 0u)
		{
			g_esp = g_esp + 0x38u;
			return eax;
		}
	}
	ebx++;
	saved_esi = esi;
	if ((int32_t)MEM32(TerrainDrawing + 0xD8u) < (int32_t)ebx)
	{
		eax = (int32_t)ebp >> 2;
		edi = (int32_t)edi >> 2;
		plane_mask_2 = (uint8_t)saved_esi;
		eax = TerrainQueueTile(eax, edi, plane_mask_2);
		g_esp = g_esp + 0x38u;
		return eax;
	}
	eax = TerrainChildOrder(0);
	z = MEM32(frame + 0x1Cu + eax * 8u);
	x = MEM32(frame + 0x18u + eax * 8u);
	depth = ebx;
	plane_mask = saved_esi;
	TerrainBuildRenderTreeNode(depth, x, z, plane_mask);
	eax = TerrainChildOrder(1);
	plane_mask = esi;
	z = MEM32(frame + 0x1Cu + eax * 8u);
	x = MEM32(frame + 0x18u + eax * 8u);
	depth = ebx;
	TerrainBuildRenderTreeNode(depth, x, z, plane_mask);
	eax = TerrainChildOrder(2);
	plane_mask = esi;
	z = MEM32(frame + 0x1Cu + eax * 8u);
	x = MEM32(frame + 0x18u + eax * 8u);
	depth = ebx;
	TerrainBuildRenderTreeNode(depth, x, z, plane_mask);
	eax = TerrainChildOrder(3);
	plane_mask = esi;
	z = MEM32(frame + 0x1Cu + eax * 8u);
	x = MEM32(frame + 0x18u + eax * 8u);
	depth = ebx;
	eax = TerrainBuildRenderTreeNode(depth, x, z, plane_mask);
	g_esp = g_esp + 0x38u;
	return eax;
}

/* Sets up the root terrain quadtree node from the object passed by TerrainBuildRenderObjects: sorts the
   four child indices 0x248D28-0x248D34 by the distance from the point at arg+0x90 to four diagonal
   offsets, clears the arg+0xC8-squared buffer at arg+0x22528, stores g_248D3C/g_248D40, and calls
   TerrainBuildRenderNode. */
uint32_t TerrainBuildRenderTree(uint32_t terrain, uint32_t view)
{
	uint8_t ebx_2 = 0;
	uint32_t depth = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, plane_mask = 0, x = 0, z = 0;
	uint32_t stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	esi = view;
	edi = 0u;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 1u;
	MEM32(frame + 8u) = 2u;
	MEM32(frame + 0xCu) = 3u;
	MEM32(frame + 0x20u) = 0xBF3504F4u;
	MEM32(frame + 0x24u) = 0u;
	MEM32(frame + 0x28u) = 0x3F3504F4u;
	MEM32(frame + 0x2Cu) = 0x3F3504F4u;
	MEM32(frame + 0x30u) = 0u;
	MEM32(frame + 0x34u) = 0x3F3504F4u;
	MEM32(frame + 0x38u) = 0xBF3504F4u;
	MEM32(frame + 0x3Cu) = 0u;
	MEM32(frame + 0x40u) = 0xBF3504F4u;
	MEM32(frame + 0x44u) = 0x3F3504F4u;
	MEM32(frame + 0x48u) = 0u;
	MEM32(frame + 0x4Cu) = 0xBF3504F4u;
	eax = 0u;
	stack_1FFFFC = esi + 0x90u;
	edx = frame + 0x20u;
	do
	{
		ebx = edx;
		ecx = stack_1FFFFC;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(frame + 0x10u + eax * 4u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		eax++;
		edx += 0xCu;
	} while ((int32_t)eax < 4);
	ecx = 1u;
	for (;;)
	{
		if (ecx != 0u)
		{
			edx = MEM32(frame + ecx * 4u);
			if (FLOAT_AT(frame + 0x10u + edx * 4u) < FLOAT_AT(frame + 0x10u + edi * 4u))
			{
				MEM32(frame) = edx;
				MEM32(frame + ecx * 4u) = edi;
			}
		}
		if (ecx != 1u)
		{
			edx = MEM32(frame + ecx * 4u);
			edi = MEM32(frame + 4u);
			if (FLOAT_AT(frame + 0x10u + edx * 4u) < FLOAT_AT(frame + 0x10u + edi * 4u))
			{
				MEM32(frame + 4u) = edx;
				MEM32(frame + ecx * 4u) = edi;
			}
		}
		if (ecx != 2u)
		{
			edx = MEM32(frame + ecx * 4u);
			edi = MEM32(frame + 8u);
			if (FLOAT_AT(frame + 0x10u + edx * 4u) < FLOAT_AT(frame + 0x10u + edi * 4u))
			{
				MEM32(frame + 8u) = edx;
				MEM32(frame + ecx * 4u) = edi;
			}
		}
		if (ecx != 3u)
		{
			edx = MEM32(frame + ecx * 4u);
			edi = MEM32(frame + 0xCu);
			if (FLOAT_AT(frame + 0x10u + edx * 4u) < FLOAT_AT(frame + 0x10u + edi * 4u))
			{
				MEM32(frame + 0xCu) = edx;
				MEM32(frame + ecx * 4u) = edi;
			}
		}
		ecx++;
		if ((int32_t)ecx >= 4)
			break;
		edi = MEM32(frame);
	}
	eax = MEM32(frame + 4u);
	ecx = MEM32(frame + 8u);
	TerrainChildOrder(0) = MEM32(frame);
	TerrainChildOrder(3) = MEM32(frame + 0xCu);
	edx = terrain;
	TerrainChildOrder(1) = eax;
	TerrainChildOrder(2) = ecx;
	ecx = MEM32(edx + 0xE4u);
	eax = 0u;
	TerrainCellNodeNext = TerrainCellNodePool_VA;
	if ((int32_t)ecx > 0)
	{
		do
		{
			TerrainCellLists(eax) = 0u;
			eax++;
		} while ((int32_t)eax < (int32_t)MEM32(edx + 0xE4u));
	}
	ecx = MEM32(edx + 0xC8u);
	ecx = ecx * ecx;
	ebx_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	edi = edx + 0x22528u;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, ebx_2 & 3u);
	TerrainDrawing = edx;
	TerrainViewPlanes = esi + 0xF0u;
	depth = 0u;
	x = 0u;
	z = 0u;
	plane_mask = 0x40u;
	eax = TerrainBuildRenderTreeNode(depth, x, z, plane_mask);
	g_esp = g_esp + 0x50u;
	return eax;
}

/* Resolves a vcObject handle, enables lights with LightEnableFromObjectLists, sets render and texture
   states, binds textures with TextureStageBind, draws the object's indexed submeshes with
   D3DDevice_DrawIndexedVertices, and draws its trail with vcDecalMgrDraw. */
uint32_t vcObjectDrawWithTrail(uint32_t handle, uint32_t view, uint8_t flags)
{
	uint8_t ebx = 0;
	uint32_t base_vertex_index = 0, buffer = 0, camera = 0, count = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, primitive_type = 0, shader = 0, stage = 0, stage_2 = 0, stride = 0, tex_coord_index = 0, texture = 0, transform_type = 0, value = 0, vertex_count = 0;
	uint32_t stack = 0, stack_4C = 0, stack_50 = 0, saved_view = 0, saved_ebp = 0;
	uint32_t t1 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	saved_view = view;
	eax = handle;
	edi = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == edi || (eax & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
		ebp = vcObjectCacheData;
	saved_ebp = ebp;
	stack_50 = 1u;
	if (TerrainCellNodeNext == TerrainCellNodePool_VA)
	{
		g_esp = g_esp + 0x40u;
		return eax;
	}
	ebx = (uint8_t)flags;
	if ((ebx & 2u) != 0u)
		stack_50 = edi;
	else
	{
		eax = MEM32(ebp + 0x264E8u);
		vcObjectCacheResolve(&eax, &edx);
		stack_4C = eax;
		if (eax == edi)
			stack_50 = edi;
	}
	if ((ebx & 8u) != 0u)
	{
		g_esp = g_esp + 0x40u;
		return eax;
	}
	material = edi;
	RenderMaterialBind(material, view, &ignored, &ignored_2);
	count = edi;
	more_lights = edi;
	lights = edi;
	LightEnableFromObjectLists(lights, more_lights, count);
	if (vcRenderStates(59) != edi)
	{
		edx = 0u;
		ecx = 0x40304u;
		vcRenderStates(59) = edi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0012CF89u, 0);
	}
	if (vcRenderStates(60) != edi)
	{
		edx = 0u;
		ecx = 0x40300u;
		vcRenderStates(60) = edi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0012CFA3u, 0);
	}
	ecx = 0x2000u;
	esi = 4u;
	if ((MEM8(ebp + 0xBCu) & 4u) != 0u || LevelFogOn == edi)
	{
		if (vcRenderStates(92) != edi)
		{
			eax = D3D__DirtyFlags | ecx;
			vcRenderStates(92) = edi;
			D3D__DirtyFlags = eax;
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
	if ((ebx & 0x10u) == 0u)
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
		eax = D3D__DirtyFlags | ecx;
		vcRenderStates(103) = edi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(103) = edi;
	}
	t1 = ebx & 1u;
	stack = t1;
	ecx = 0x800u;
	edi = 3u;
	if (t1 == 0u)
	{
		eax = vcRenderTextureStageStates(12);
		if ((ebx & 4u) == 0u)
		{
			if (eax != esi)
			{
				vcRenderTextureStageStates(12) = esi;
				D3D__TextureState(12) = esi;
				D3D__DirtyFlags = D3D__DirtyFlags | ecx;
			}
		}
		else if (eax != edi)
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
		eax = D3D__DirtyFlags | 1u;
		vcRenderTextureStageStates(8) = esi;
		D3D__DirtyFlags = eax;
		D3D__TextureState(8) = esi;
	}
	if (stack_50 != 0u)
	{
		ebx_2 = 1u;
		stage = 1u;
		texture = stack_4C;
		TextureStageBind(edx, texture, stage);
		if (vcRenderTextureStageStates(44) != esi)
		{
			eax = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(44) = esi;
			D3D__DirtyFlags = eax;
			D3D__TextureState(44) = esi;
		}
		if (vcRenderTextureStageStates(48) != edi)
		{
			eax = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(48) = edi;
			D3D__DirtyFlags = eax;
			D3D__TextureState(48) = edi;
		}
		if (vcRenderTextureStageStates(60) != ebx_2)
		{
			tex_coord_index = ebx_2;
			stage_2 = ebx_2;
			vcRenderTextureStageStates(60) = ebx_2;
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0012D165u, 2, stage_2, tex_coord_index);
			ignored_2 = g_ecx;
		}
		if ((MEM8(ebp + 0xBCu) & 1u) != 0u)
		{
			matrix = frame;
			ecx = Matrix4x4Identity(matrix);
			esi = saved_view;
			edx = MEM32(esi + 0x2B8u);
			f0 = (double)(int32_t)MEM32(esi + 0x2B8u);
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			value = float_to_bits((float)x87_round(x87_round(f0 * FLOAT_AT(ebp + 0x264F0u)) * 1e-05f));
			FloatFractionalPart(value, &ecx, &edx, &f0_2);
			stack_4C = float_to_bits((float)f0_2);
			f0 = (double)(int32_t)MEM32(esi + 0x2B8u);
			if ((int32_t)MEM32(esi + 0x2B8u) < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			value = float_to_bits((float)x87_round(x87_round(f0 * FLOAT_AT(ebp + 0x264F4u)) * 1e-05f));
			FloatFractionalPart(value, &ecx, &edx, &f0_2);
			MEMF(frame + 0x24u) = (float)f0_2;
			MEM32(frame + 0x20u) = stack_4C;
			eax = 2u;
			if (vcRenderTextureStageStates(53) != 2u)
			{
				ecx = D3D__DirtyFlags | 0x400u;
				vcRenderTextureStageStates(53) = eax;
				D3D__DirtyFlags = ecx;
				D3D__TextureState(53) = eax;
			}
			transform_type = ebx_2;
			matrix = frame;
			TransformSet(matrix, transform_type);
		}
	}
	matrix = 0u;
	TransformSetOrDefault(matrix);
	shader = 0x2C2u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_2);
	stride = 0x24u;
	buffer = VertexBufferGlobal;
	VertexStreamSourceSetCached(buffer, stride);
	ebx_2 = 0u;
	if ((int32_t)MEM32(ebp + 0xE4u) > 0)
	{
		ebp += 0x263E8u;
		do
		{
			esi = TerrainCellLists(ebx_2);
			if (esi != 0u)
			{
				eax = MEM32(ebp);
				if (eax != 0u)
				{
					vcObjectCacheResolve(&eax, &ignored_3);
					stage = 0u;
					texture = eax;
					TextureStageBind(ignored_3, texture, stage);
					if (vcRenderTextureStageStates(0) != edi)
					{
						eax = D3D__DirtyFlags | 1u;
						vcRenderTextureStageStates(0) = edi;
						D3D__DirtyFlags = eax;
						D3D__TextureState(0) = edi;
					}
					eax = 1u;
					if (vcRenderTextureStageStates(1) != edi)
					{
						ecx = D3D__DirtyFlags | eax;
						vcRenderTextureStageStates(1) = edi;
						D3D__DirtyFlags = ecx;
						D3D__TextureState(1) = edi;
					}
					if (vcRenderTextureStageStates(3) != edi)
					{
						ecx = D3D__DirtyFlags | eax;
						vcRenderTextureStageStates(3) = edi;
						D3D__DirtyFlags = ecx;
						D3D__TextureState(3) = edi;
					}
					if (vcRenderTextureStageStates(4) != edi)
					{
						ecx = D3D__DirtyFlags | eax;
						vcRenderTextureStageStates(4) = edi;
						D3D__DirtyFlags = ecx;
						D3D__TextureState(4) = edi;
					}
					do
					{
						base_vertex_index = MEM32(esi);
						index_data = 0u;
						x86_call(D3DDevice_SetIndices, 0x0012D321u, 2, index_data, base_vertex_index);
						ignored = g_eax;
						ignored_2 = g_ecx;
						edx = g_edx;
						index_data_2 = TerrainPatchStripIndices_VA;
						vertex_count = 0x2Eu;
						primitive_type = 6u;
						ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x0012D32Fu, 3, primitive_type, vertex_count, index_data_2);
						esi = MEM32(esi + 4u);
					} while (esi != 0u);
				}
			}
			ebp += 4u;
			ebx_2++;
		} while ((int32_t)ebx_2 < (int32_t)MEM32(saved_ebp + 0xE4u));
	}
	edi = 0u;
	stage = 0u;
	texture = 0u;
	TextureStageBind(edx, texture, stage);
	esi = 1u;
	if (vcRenderStates(60) != 1u)
	{
		edx = esi;
		ecx = 0x40300u;
		vcRenderStates(60) = esi;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0012D378u, 0);
	}
	if (vcRenderStates(103) != edi)
	{
		eax = D3D__DirtyFlags | 0x3000u;
		vcRenderStates(103) = edi;
		D3D__DirtyFlags = eax;
		D3D__RenderState(103) = edi;
	}
	if (stack == edi)
		ebx_2 = 0x800u;
	else
	{
		eax = 4u;
		if (vcRenderTextureStageStates(12) == 4u)
			ebx_2 = 0x800u;
		else
		{
			ebx_2 = 0x800u;
			ecx = D3D__DirtyFlags | 0x800u;
			vcRenderTextureStageStates(12) = eax;
			D3D__DirtyFlags = ecx;
			D3D__TextureState(12) = eax;
		}
	}
	if (stack_50 != edi)
	{
		stage = esi;
		texture = edi;
		TextureStageBind(edx, texture, stage);
		if (vcRenderTextureStageStates(44) != esi)
		{
			eax = D3D__DirtyFlags | ebx_2;
			vcRenderTextureStageStates(44) = esi;
			D3D__DirtyFlags = eax;
			D3D__TextureState(44) = esi;
		}
		if (vcRenderTextureStageStates(48) != esi)
		{
			eax = D3D__DirtyFlags | ebx_2;
			vcRenderTextureStageStates(48) = esi;
			D3D__DirtyFlags = eax;
			D3D__TextureState(48) = esi;
		}
		if (vcRenderTextureStageStates(60) != edi)
		{
			tex_coord_index = edi;
			stage_2 = esi;
			vcRenderTextureStageStates(60) = edi;
			x86_call(D3DDevice_SetTextureState_TexCoordIndex, 0x0012D43Eu, 2, stage_2, tex_coord_index);
			ignored_2 = g_ecx;
		}
		if ((MEM8(saved_ebp + 0xBCu) & 1u) != 0u && vcRenderTextureStageStates(53) != edi)
		{
			eax = D3D__DirtyFlags | 0x400u;
			vcRenderTextureStageStates(53) = edi;
			D3D__DirtyFlags = eax;
			D3D__TextureState(53) = edi;
		}
	}
	eax = 2u;
	if (vcRenderTextureStageStates(4) != 2u)
	{
		ecx = D3D__DirtyFlags | esi;
		vcRenderTextureStageStates(4) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(4) = eax;
	}
	if (vcRenderTextureStageStates(3) != eax)
	{
		ecx = D3D__DirtyFlags | esi;
		vcRenderTextureStageStates(3) = eax;
		D3D__DirtyFlags = ecx;
		D3D__TextureState(3) = eax;
	}
	if (vcRenderTextureStageStates(8) != esi)
	{
		eax = D3D__DirtyFlags | esi;
		vcRenderTextureStageStates(8) = esi;
		D3D__DirtyFlags = eax;
		D3D__TextureState(8) = esi;
	}
	camera = saved_view;
	handle = MEM32(saved_ebp + 0x2A7ACu);
	vcDecalMgrDraw(handle, camera);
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
	uint32_t base_vertex_index = 0, buffer = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, fill_mode = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, primitive_type = 0, shader = 0, stage = 0, stride = 0, texture = 0, texture_factor_2 = 0, vertex_count = 0, z_bias = 0;
	uint32_t saved_texture_factor = 0;

	saved_texture_factor = texture_factor;
	eax = handle;
	ebp = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebp || (eax & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebx = eax;
		}
	}
	else
		ebx = vcObjectCacheData;
	if (TerrainCellNodeNext == TerrainCellNodePool_VA)
		return eax;
	material = ebp;
	RenderMaterialBind(material, view, &ignored, &ignored_2);
	count = ebp;
	more_lights = ebp;
	lights = ebp;
	LightEnableFromObjectLists(lights, more_lights, count);
	matrix = ebp;
	TransformSetOrDefault(matrix);
	stage = ebp;
	texture = ebp;
	TextureStageBind(0u, texture, stage);
	esi = 1u;
	stage = 1u;
	texture = ebp;
	TextureStageBind(ignored_3, texture, stage);
	ecx = 0x800u;
	if (vcRenderTextureStageStates(14) != 1u)
	{
		eax = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(14) = esi;
		D3D__DirtyFlags = eax;
		D3D__TextureState(14) = esi;
	}
	eax = 3u;
	if (vcRenderTextureStageStates(15) != 3u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(15) = eax;
		D3D__DirtyFlags = edx;
		D3D__TextureState(15) = eax;
	}
	if (vcRenderTextureStageStates(12) != eax)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = edx;
		D3D__TextureState(12) = eax;
	}
	eax = saved_texture_factor;
	if (eax != vcRenderStates(148))
	{
		texture_factor_2 = eax;
		vcRenderStates(148) = eax;
		x86_call(D3DDevice_SetRenderState_TextureFactor, 0x0012D633u, 1, texture_factor_2);
		ignored = g_eax;
		ignored_2 = g_ecx;
	}
	eax = 0x1B01u;
	if (vcRenderStates(139) != 0x1B01u)
	{
		fill_mode = eax;
		vcRenderStates(139) = eax;
		x86_call(D3DDevice_SetRenderState_FillMode, 0x0012D64Du, 1, fill_mode);
	}
	if (vcRenderStates(64) != ebp)
	{
		edx = 0u;
		ecx = 0x4035Cu;
		vcRenderStates(64) = ebp;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0012D667u, 0);
	}
	esi = 2u;
	if (vcRenderStates(149) != 2u)
	{
		z_bias = esi;
		vcRenderStates(149) = esi;
		x86_call(D3DDevice_SetRenderState_ZBias, 0x0012D681u, 1, z_bias);
		ignored = g_eax;
		ignored_2 = g_ecx;
	}
	shader = 0x2C2u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_2);
	stride = 0x24u;
	buffer = VertexBufferGlobal;
	VertexStreamSourceSetCached(buffer, stride);
	edi = 0u;
	if ((int32_t)ebp < (int32_t)MEM32(ebx + 0xE4u))
	{
		do
		{
			esi = TerrainCellLists(edi);
			if (esi != ebp)
			{
				do
				{
					base_vertex_index = MEM32(esi);
					index_data = ebp;
					x86_call(D3DDevice_SetIndices, 0x0012D6C9u, 2, index_data, base_vertex_index);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
					index_data_2 = TerrainPatchStripIndices_VA;
					vertex_count = 0x2Eu;
					primitive_type = 6u;
					ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x0012D6D7u, 3, primitive_type, vertex_count, index_data_2);
					esi = MEM32(esi + 4u);
				} while (esi != ebp);
			}
			edi++;
		} while ((int32_t)edi < (int32_t)MEM32(ebx + 0xE4u));
		esi = 2u;
	}
	if (vcRenderStates(149) != ebp)
	{
		z_bias = ebp;
		vcRenderStates(149) = ebp;
		x86_call(D3DDevice_SetRenderState_ZBias, 0x0012D703u, 1, z_bias);
		ignored = g_eax;
		ignored_2 = g_ecx;
	}
	edx = 1u;
	if (vcRenderStates(64) != 1u)
	{
		ecx = 0x4035Cu;
		vcRenderStates(64) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x0012D721u, 0);
	}
	eax = 0x1B02u;
	if (vcRenderStates(139) != 0x1B02u)
	{
		fill_mode = eax;
		vcRenderStates(139) = eax;
		x86_call(D3DDevice_SetRenderState_FillMode, 0x0012D73Bu, 1, fill_mode);
	}
	ecx = 0x800u;
	if (vcRenderTextureStageStates(14) != esi)
	{
		eax = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(14) = esi;
		D3D__DirtyFlags = eax;
		D3D__TextureState(14) = esi;
	}
	if (vcRenderTextureStageStates(15) != ebp)
	{
		eax = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(15) = ebp;
		D3D__DirtyFlags = eax;
		D3D__TextureState(15) = ebp;
	}
	eax = 4u;
	if (vcRenderTextureStageStates(12) != 4u)
	{
		edx = D3D__DirtyFlags | ecx;
		vcRenderTextureStageStates(12) = eax;
		D3D__DirtyFlags = edx;
		D3D__TextureState(12) = eax;
	}
	return eax;
}

/* Converts two points to a clamped grid cell range and draws a triangle fan for each flagged cell with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices. */
uint32_t TerrainDrawTilesInBox(uint32_t handle, uint32_t box)
{
	uint32_t base_vertex_index = 0, buffer = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_data = 0, index_data_2 = 0, matrix = 0, primitive_type = 0, shader = 0, stride = 0, vertex_count = 0;
	uint32_t stack_1FFFFC = 0, stack = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
		edi = vcObjectCacheData;
	esi = edi + 0x264F8u;
	ebx = box;
	ecx = esi;
	eax = frame;
	t1 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainMeshWorldToCell(1));
	t2 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainMeshWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainMeshWorldToCell(0));
	MEMF(eax + 8u) = (float)t2;
	MEMF(eax + 4u) = (float)t1;
	ebx = box + 0xCu;
	ecx = esi;
	eax = frame + 0xCu;
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u)) * (double)TerrainMeshWorldToCell(1));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u)) * (double)TerrainMeshWorldToCell(2));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx)) * (double)TerrainMeshWorldToCell(0));
	MEMF(eax + 8u) = (float)t4;
	MEMF(eax + 4u) = (float)t3;
	f0 = FLOAT_AT(frame);
	t5 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
	if (f0 < t5)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = FLOAT_AT(frame + 8u);
	t6 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
	if (f0 < t6)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack_1FFFFC = float_to_bits((float)(double)(int32_t)MEM32(edi + 0xC0u));
	f0 = FLOAT_AT(frame);
	t7 = x87_float(stack_1FFFFC);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
	if (f0 > t7)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack = float_to_bits((float)(double)(int32_t)MEM32(edi + 0xC4u));
	f0 = FLOAT_AT(frame + 8u);
	t8 = x87_float(stack);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
	if (f0 > t8)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = FLOAT_AT(frame + 0xCu);
	t9 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t9, 0u);
	if (f0 < t9)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = FLOAT_AT(frame + 0x14u);
	t10 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t10, 0u);
	if (f0 < t10)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = FLOAT_AT(frame + 0xCu);
	t11 = x87_float(stack_1FFFFC);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t11, 0u);
	if (f0 > t11)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	f0 = FLOAT_AT(frame + 0x14u);
	t12 = x87_float(stack);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t12, 0u);
	if (f0 > t12)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	ebx = (int32_t)x87_ftol(FLOAT_AT(frame)) >> 2;
	esi = (int32_t)x87_ftol(FLOAT_AT(frame + 8u)) >> 2;
	stack_1FFFFC = esi;
	stack = (int32_t)x87_ftol(FLOAT_AT(frame + 0xCu)) >> 2;
	matrix = 0u;
	ebp = (int32_t)x87_ftol(FLOAT_AT(frame + 0x14u)) >> 2;
	TransformSetOrDefault(matrix);
	shader = 0x2C2u;
	VertexShaderSetCurrent(shader, &ignored, &ignored_2);
	stride = 0x24u;
	buffer = VertexBufferGlobal;
	VertexStreamSourceSetCached(buffer, stride);
	eax = stack;
	if ((int32_t)eax < (int32_t)ebx)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	edx = TerrainDrawing;
	for (;;)
	{
		if ((int32_t)stack_1FFFFC <= (int32_t)ebp)
		{
			do
			{
				if (MEM32(edi + (MEM8(edx + (shl32(esi, (int)(MEM32(edx + 0xD8u) & 0x1Fu)) + ebx) * 2u + 0x20528u) & 0x3Fu) * 4u + 0x263E8u) != 0u)
				{
					eax = shl32(esi, (int)(MEM32(edi + 0xD8u) & 0x1Fu)) + ebx;
					if (MEM8(eax + edi + 0x22528u) != 0u)
					{
						base_vertex_index = eax * 0x19u;
						index_data = 0u;
						x86_call(D3DDevice_SetIndices, 0x0012DA15u, 2, index_data, base_vertex_index);
						ignored = g_eax;
						ignored_2 = g_ecx;
						ignored_3 = g_edx;
						index_data_2 = TerrainPatchStripIndices_VA;
						vertex_count = 0x2Eu;
						primitive_type = 6u;
						ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x0012DA23u, 3, primitive_type, vertex_count, index_data_2);
						edx = TerrainDrawing;
					}
				}
				esi++;
			} while ((int32_t)esi <= (int32_t)ebp);
		}
		eax = stack;
		ebx++;
		if ((int32_t)eax < (int32_t)ebx)
			break;
		esi = stack_1FFFFC;
	}
	g_esp = g_esp + 0x18u;
	return eax;
}

/* reads TerrainGetCellValue at the four corners of a terrain cell, rounds the corner heights and
   transforms the four corner points with vcObjectTransformPoint into the two output structures. */
void TerrainCellComputeCornerPoints(uint32_t handle, uint32_t column, uint32_t row, uint32_t triangle_a, uint32_t triangle_b)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, local_point = 0, world_point = 0;
	uint32_t saved_eax = 0;
	float stack = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, stack_48 = 0;
	uint32_t t2 = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	ebx = column;
	stack_44 = (float)(double)(int32_t)column;
	f0 = (double)(int32_t)row;
	esi = handle;
	edi = row;
	row = edi;
	stack_48 = (float)f0;
	column = ebx;
	handle = esi;
	eax = TerrainGetCellValue(handle, column, row);
	row = edi;
	ebp = ebx + 1u;
	column = ebp;
	handle = esi;
	stack_40 = (float)(double)(int32_t)(uint8_t)eax;
	eax = TerrainGetCellValue(handle, column, row);
	edi++;
	row = edi;
	column = ebp;
	handle = esi;
	stack_3C = (float)(double)(int32_t)(uint8_t)eax;
	eax = TerrainGetCellValue(handle, column, row);
	row = edi;
	column = ebx;
	handle = esi;
	stack = (float)(double)(int32_t)(uint8_t)eax;
	eax = TerrainGetCellValue(handle, column, row);
	saved_eax = (uint8_t)eax;
	eax = float_to_bits(stack_48);
	MEM32(frame) = float_to_bits(stack_44);
	MEM32(frame + 4u) = float_to_bits(stack_40);
	f1 = x87_round(stack_44 + 1.0);
	MEM32(frame + 8u) = eax;
	MEMF(frame + 0xCu) = (float)f1;
	MEM32(frame + 0x10u) = float_to_bits(stack_3C);
	MEMF(frame + 0x18u) = (float)f1;
	f1 = x87_round(stack_48 + 1.0);
	MEM32(frame + 0x14u) = eax;
	MEM32(frame + 0x1Cu) = float_to_bits(stack);
	MEM32(frame + 0x24u) = float_to_bits(stack_44);
	MEMF(frame + 0x20u) = (float)f1;
	edi = frame;
	t1 = f1;
	ebx = 4u;
	MEMF(frame + 0x28u) = (float)(double)(int32_t)saved_eax;
	MEMF(frame + 0x2Cu) = (float)t1;
	do
	{
		world_point = edi;
		local_point = edi;
		handle = esi;
		vcObjectTransformPoint(handle, local_point, world_point);
		edi += 0xCu;
		t2 = ebx;
		ebx = t2 - 1u;
	} while (t2 != 1u);
	eax = triangle_a;
	edx = MEM32(frame + 4u);
	MEMF(eax + 0x18u) = (float)FLOAT_AT(frame);
	ecx = MEM32(frame + 8u);
	f0 = FLOAT_AT(frame + 0xCu);
	MEM32(eax + 0x1Cu) = edx;
	edx = MEM32(frame + 0xCu);
	MEM32(eax + 0x20u) = ecx;
	ecx = MEM32(frame + 0x10u);
	MEM32(eax + 0xCu) = edx;
	edx = MEM32(frame + 0x14u);
	MEM32(eax + 0x10u) = ecx;
	ecx = MEM32(frame + 0x24u);
	MEM32(eax + 0x14u) = edx;
	edx = MEM32(frame + 0x28u);
	MEM32(eax) = ecx;
	ecx = MEM32(frame + 0x2Cu);
	MEM32(eax + 4u) = edx;
	edx = MEM32(frame + 0x10u);
	MEM32(eax + 8u) = ecx;
	eax = triangle_b;
	ecx = MEM32(frame + 0x14u);
	MEMF(eax + 0x18u) = (float)f0;
	MEM32(eax + 0x1Cu) = edx;
	edx = MEM32(frame + 0x18u);
	MEM32(eax + 0x20u) = ecx;
	ecx = MEM32(frame + 0x1Cu);
	MEM32(eax + 0xCu) = edx;
	edx = MEM32(frame + 0x20u);
	MEM32(eax + 0x10u) = ecx;
	ecx = MEM32(frame + 0x24u);
	MEM32(eax + 0x14u) = edx;
	edx = MEM32(frame + 0x28u);
	MEM32(eax) = ecx;
	ecx = MEM32(frame + 0x2Cu);
	MEM32(eax + 4u) = edx;
	MEM32(eax + 8u) = ecx;
	g_esp = g_esp + 0x30u;
}

/* Draws a node's indexed geometry with a distance-based fade: enables lights via
   LightEnableFromObjectLists, computes the alpha, sets render state 148 through vcRenderStates, binds
   the vertex buffer with VertexBufferSetStream and the transform with TransformSetOrDefault, then
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices per entry, ending with
   vcRenderRestoreStateStacks. */
uint32_t TerrainDrawCellObjects(uint32_t camera, uint32_t item)
{
	uint32_t zero = 0;
	uint32_t alpha = 0, base_vertex_index = 0, camera_2 = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, index_data = 0, index_data_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, primitive_type = 0, slot = 0, texture_factor = 0, vertex_count = 0;
	uint32_t stack = 0, saved_eax_2 = 0, stack_60 = 0, stack_64 = 0, saved_eax = 0, stack_6C = 0, stack_70 = 0, stack_74 = 0, stack_80 = 0, stack_84 = 0, stack_88 = 0, saved_item = 0, saved_camera = 0;
	float stack_5C = 0, stack_78 = 0, stack_7C = 0;
	uint32_t t3 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	saved_camera = camera;
	saved_item = item;
	edx = vcObjectCacheHandle;
	esi = item;
	eax = MEM32(esi + 0x40u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			ecx = vcObjectCacheData;
			stack_80 = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ecx;
			stack_80 = ecx;
		}
		ebx = stack_80;
	}
	else
	{
		ecx = vcObjectCacheData;
		ebx = ecx;
		stack_80 = ebx;
	}
	eax = MEM16(esi + 0x4Au);
	esi = MEM16(esi + 0x48u);
	saved_eax = eax;
	eax = MEM32(ebx + esi * 4u + 0x2A528u);
	stack_74 = esi;
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ecx;
			ebp = ecx;
		}
	}
	else
		ebp = ecx;
	eax = MEM32(ebx + esi * 4u + 0x2A628u);
	stack_70 = eax;
	if (MEM32(ebp + 0x13Cu) == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x50u;
		return eax;
	}
	eax = MEM32(ebp + 8u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			stack_88 = 0u;
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ecx;
			stack_88 = ecx;
		}
		esi = stack_88;
	}
	else
	{
		esi = ecx;
		stack_88 = esi;
	}
	edi = MEM32(esi + 8u);
	f0 = FLOAT_AT(esi + edi * 4u + 0x14u);
	stack_78 = (float)f0;
	if (!(f0 > -1.0))
		stack_84 = 0u;
	else if ((int32_t)edi <= 1)
		stack_84 = float_to_bits((float)x87_round(stack_78 * 0.5));
	else
		stack_84 = float_to_bits((float)x87_round(stack_78 - x87_round(FLOAT_AT(esi + edi * 4u + 0x10u) * 0.5)));
	esi = ebp + saved_eax * 9u * 4u + 0xCu;
	eax = MEM32(esi);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			stack_6C = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack_6C = eax;
		}
	}
	else
		stack_6C = ecx;
	edi = camera;
	camera_2 = edi;
	material = esi;
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2);
	count = 0u;
	more_lights = 0u;
	lights = 0u;
	LightEnableFromObjectLists(lights, more_lights, count);
	eax = MEM32(saved_item + 0x44u);
	alpha = 0x3F800000u;
	MEM32(frame + 0x10u) = 0x3F800000u;
	MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x18u) = 0u;
	MEM32(frame + 0x1Cu) = 0u;
	MEM32(frame + 0x20u) = 0u;
	MEM32(frame + 0x24u) = 0x3F800000u;
	MEM32(frame + 0x28u) = 0u;
	MEM32(frame + 0x2Cu) = 0u;
	MEM32(frame + 0x30u) = 0u;
	MEM32(frame + 0x34u) = 0u;
	MEM32(frame + 0x38u) = 0x3F800000u;
	MEM32(frame + 0x3Cu) = 0u;
	MEM32(frame + 0x40u) = 0u;
	MEM32(frame + 0x44u) = 0u;
	MEM32(frame + 0x48u) = 0u;
	MEM32(frame + 0x4Cu) = 0x3F800000u;
	MeshSetTextureFactor(eax, alpha);
	eax = MEM16(ebx + stack_74 * 2u + 0x2A728u);
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0x50u;
		vcRenderRestoreStateStacks(&eax, &ignored_2, &ignored_4);
		return eax;
	}
	MEM32(frame + 0xCu) = ebp + 0x12Cu;
	stack = frame;
	stack_64 = edi + 0x290u;
	stack_60 = frame;
	stack_74 = eax;
	for (;;)
	{
		esi = ((uint32_t)MEM16(stack_70) << 4) + MEM32(ebx + 0x2A7A8u);
		ebx = MEM32(frame + 0xCu);
		ecx = esi;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ebx = stack_64;
		ecx = stack_60;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_5C = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		eax = stack_88;
		ecx = 0u;
		edx = 0u;
		f0 = x87_round(x87_round(stack_5C - FLOAT_AT(stack_64 + 0xCu)) * (double)Camera_field_of_view(edi));
		edi = MEM32(eax + 8u);
		stack_7C = (float)f0;
		if ((int32_t)edi > 0)
		{
			ebx = eax + 0x18u;
			do
			{
				if (FLOAT_AT(ebx) < 0.0f || FLOAT_AT(ebx) > stack_7C)
					break;
				ecx += MEM32(ebp + 4u);
				ebx += 4u;
				edx++;
			} while ((int32_t)edx < (int32_t)edi);
		}
		edx = stack_88;
		if ((int32_t)ecx < (int32_t)MEM32(edx + 0xCu))
		{
			edx = MEM32(edx + 0x7Cu);
			ecx = (saved_eax + ecx) * 3u;
			edi = edx + ecx * 8u;
			if (MEM32(edx + ecx * 8u + 0xCu) != 0u)
			{
				if (!(x87_float(stack_84) > 0.0f) || !(stack_7C > x87_float(stack_84)))
				{
					eax = 0xFFFFFFFFu;
					zero = vcRenderStates(148) + 1u == 0u;
				}
				else
				{
					eax = (x87_ftol(x87_round(x87_round(x87_round(1.0 - x87_round(x87_round(stack_7C - x87_float(stack_84)) / x87_round(stack_78 - x87_float(stack_84)))) * FLOAT_AT(stack_6C + 0x30u)) * 255.0)) << 24) | (saved_eax_2 & 0xFFFFFFu);
					saved_eax_2 = eax;
					zero = eax - vcRenderStates(148) == 0u;
				}
				if (zero == 0u)
				{
					texture_factor = eax;
					vcRenderStates(148) = eax;
					x86_call(D3DDevice_SetRenderState_TextureFactor, 0x00135E0Eu, 1, texture_factor);
					ignored = g_eax;
					ignored_2 = g_ecx;
				}
				slot = MEM32(ebp + 0x13Cu);
				VertexBufferSetStream(slot);
				MEM32(frame + 0x40u) = MEM32(esi);
				MEM32(frame + 0x44u) = MEM32(esi + 4u);
				matrix = frame + 0x10u;
				MEM32(frame + 0x48u) = MEM32(esi + 8u);
				TransformSetOrDefault(matrix);
				base_vertex_index = MEM32(ebp + 0x140u) + MEM32(edi);
				index_data = 0u;
				x86_call(D3DDevice_SetIndices, 0x00135E56u, 2, index_data, base_vertex_index);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				index_data_2 = MEM32(edi + 0x14u);
				vertex_count = MEM32(edi + 0x10u);
				primitive_type = 5u;
				ignored = x86_call(D3DDevice_DrawIndexedVertices, 0x00135E65u, 3, primitive_type, vertex_count, index_data_2);
			}
		}
		t3 = stack_74;
		stack_70 = stack_70 + 2u;
		stack_74 = t3 - 1u;
		if (t3 == 1u)
			break;
		ebx = stack_80;
		edi = saved_camera;
	}
	g_esp = g_esp + 0x50u;
	vcRenderRestoreStateStacks(&eax, &ignored_2, &ignored_4);
	return eax;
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
