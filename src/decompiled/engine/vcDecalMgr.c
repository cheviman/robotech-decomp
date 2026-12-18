/**
 *    Name:        engine/vcDecalMgr.c
 *    Description: the engine's vcDecalMgr class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcDecalMgr class create: 8 decal groups of 0x34 bytes each, every one with room for 100 vertices
   and 100 entries of 16 bytes and its limits set (2000, 10000, 250 and a scale of 5.0), and the shared
   pools: 2500 records of 0x3C bytes, then 16 and 48 of 0x14 bytes. Hands back the manager. */
uint32_t vcDecalMgr_Create(void)
{
	uint8_t decal_words_2 = 0, groups = 0, recent_words_2 = 0, triangle_words_2 = 0;
	uint32_t allocated_decals = 0, allocated_groups = 0, allocated_recent = 0, allocated_requests = 0, allocated_triangles = 0, allocated_visible = 0, allocation = 0, decal_words = 0, decals = 0, group_offset = 0, groups_2 = 0, i = 0, recent = 0, recent_words = 0, request_words = 0, requests = 0, triangle_words = 0, triangles = 0, vc_decal_mgr = 0;

	x86_call(crt_calloc, 0x0012FF3Du, 2, 1u, 0x30u);
	allocation = g_eax;
	vc_decal_mgr = allocation;
	group_offset = 0u;
	vcDecalMgr_triangle_head(vc_decal_mgr) = 0;
	vcDecalMgr_triangle_count(vc_decal_mgr) = 0;
	vcDecalMgr_terrain(vc_decal_mgr) = 0u;
	vcDecalMgr_group_count(vc_decal_mgr) = 8;
	x86_call(crt_calloc, 0x0012FF59u, 2, 8u, 0x34u);
	allocated_groups = g_eax;
	vcDecalMgr_groups(vc_decal_mgr) = allocated_groups;
	vcDecalMgr_triangle_capacity(vc_decal_mgr) = (int32_t)LIMIT_DECAL_TRIANGLES;
	x86_call(crt_calloc, 0x0012FF6Fu, 2, LIMIT_DECAL_TRIANGLES, 0x3Cu);
	allocated_triangles = g_eax;
	vcDecalMgr_triangles(vc_decal_mgr) = allocated_triangles;
	vcDecalMgr_request_count(vc_decal_mgr) = 0;
	vcDecalMgr_request_capacity(vc_decal_mgr) = (int32_t)LIMIT_DECAL_REQUESTS;
	x86_call(crt_calloc, 0x0012FF85u, 2, LIMIT_DECAL_REQUESTS, 0x14u);
	allocated_requests = g_eax;
	vcDecalMgr_requests(vc_decal_mgr) = allocated_requests;
	vcDecalMgr_recent_capacity(vc_decal_mgr) = (int32_t)LIMIT_DECAL_SPOTS;
	x86_call(crt_calloc, 0x0012FF98u, 2, LIMIT_DECAL_SPOTS, 0x14u);
	allocated_recent = g_eax;
	recent = allocated_recent;
	recent_words = (vcDecalMgr_recent_capacity(vc_decal_mgr) * 5u) << 2;
	recent_words_2 = (uint8_t)recent_words;
	recent_words = recent_words >> 2;
	vcDecalMgr_recent(vc_decal_mgr) = recent;
	x86_rep_stos32(recent, 0u, recent_words);
	x86_rep_stos8(recent + recent_words * 4u, 0u, 0u);
	triangles = vcDecalMgr_triangles(vc_decal_mgr);
	triangle_words = vcDecalMgr_triangle_capacity(vc_decal_mgr) * 0x3Cu;
	triangle_words_2 = (uint8_t)triangle_words;
	triangle_words = triangle_words >> 2;
	x86_rep_stos32(triangles, 0u, triangle_words);
	x86_rep_stos8(triangles + triangle_words * 4u, 0u, triangle_words_2 & 3u);
	requests = vcDecalMgr_requests(vc_decal_mgr);
	request_words = (vcDecalMgr_request_capacity(vc_decal_mgr) * 5u) << 2;
	groups = (uint8_t)request_words;
	request_words = request_words >> 2;
	x86_rep_stos32(requests, 0u, request_words);
	x86_rep_stos8(requests + request_words * 4u, 0u, 0u);
	i = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) > 0)
	{
		do
		{
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x28u) = LIMIT_DECALS;
			x86_call(crt_calloc, 0x00130014u, 2, LIMIT_DECALS, 2u);
			allocated_visible = g_eax;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x30u) = allocated_visible;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x18u) = 0u;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x1Cu) = 0u;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x20u) = LIMIT_DECALS;
			x86_call(crt_calloc, 0x0013003Au, 2, LIMIT_DECALS, 0x10u);
			allocated_decals = g_eax;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x24u) = allocated_decals;
			groups_2 = vcDecalMgr_groups(vc_decal_mgr);
			decals = MEM32(groups_2 + group_offset + 0x24u);
			decal_words = MEM32(groups_2 + group_offset + 0x20u) << 4;
			decal_words_2 = (uint8_t)decal_words;
			decal_words = decal_words >> 2;
			x86_rep_stos32(decals, 0u, decal_words);
			x86_rep_stos8(decals + decal_words * 4u, 0u, 0u);
			MEM32(group_offset + vcDecalMgr_groups(vc_decal_mgr)) = 0u;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x10u) = 0xFFFFFFu;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 8u) = 0x7D0u;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 4u) = 0x2710u;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0xCu) = 0xFAu;
			MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x14u) = 0x40A00000u;
			group_offset += 0x34u;
			i++;
		} while ((int32_t)i < vcDecalMgr_group_count(vc_decal_mgr));
	}
	return vc_decal_mgr;
}

/* The vcDecalMgr class destroy: lets go of each group object, frees each group arrays and the shared
   pools, then the manager. */
uint32_t vcDecalMgr_Destroy(uint32_t object)
{
	uint32_t group_offset = 0, i = 0, result = 0, texture = 0, vc_decal_mgr = 0;

	vc_decal_mgr = object;
	i = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) > 0)
	{
		group_offset = 0u;
		do
		{
			texture = MEM32(group_offset + vcDecalMgr_groups(vc_decal_mgr));
			if (texture != 0u)
				vcObjectRelease(texture);
			x86_call(crt_free, 0x001300F1u, 1, MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x30u));
			x86_call(crt_free, 0x001300FEu, 1, MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset + 0x24u));
			i++;
			group_offset += 0x34u;
		} while ((int32_t)i < vcDecalMgr_group_count(vc_decal_mgr));
	}
	x86_call(crt_free, 0x00130115u, 1, vcDecalMgr_triangles(vc_decal_mgr));
	x86_call(crt_free, 0x0013011Eu, 1, vcDecalMgr_groups(vc_decal_mgr));
	x86_call(crt_free, 0x00130127u, 1, vcDecalMgr_requests(vc_decal_mgr));
	x86_call(crt_free, 0x00130130u, 1, vcDecalMgr_recent(vc_decal_mgr));
	x86_call(crt_free, 0x00130136u, 1, vc_decal_mgr);
	result = g_eax;
	return result;
}

/* The vcDecalMgr class collect: collects the terrain the decals lie on (+0x2C) and each group's object
   (vcObjectCollectChanged), and hands back the changed bits with theirs. */
uint32_t vcDecalMgr_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, changed_bits = 0, group_offset = 0, i = 0, vc_decal_mgr = 0;

	vc_decal_mgr = object;
	changed_2 = vcObjectCollectChanged(vcDecalMgr_terrain(vc_decal_mgr), list);
	changed_bits = changed | changed_2;
	i = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) <= 0)
		return changed_bits;
	group_offset = 0u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset), list);
		changed_bits |= changed_2;
		i++;
		group_offset += 0x34u;
	} while ((int32_t)i < vcDecalMgr_group_count(vc_decal_mgr));
	return changed_bits;
}

/* The vcDecalMgr size in bytes: its groups, the shared pools and the groups arrays, plus the sizes of
   the group objects when asked with the children. */
uint32_t vcDecalMgr_GetSize(uint32_t object, uint32_t what)
{
	uint32_t group_capacity = 0, group_count = 0, group_offset = 0, groups_left = 0, half_bytes = 0, i = 0, size = 0, size_2 = 0, vc_decal_mgr = 0;
	uint32_t t1 = 0;

	vc_decal_mgr = object;
	group_count = vcDecalMgr_group_count(vc_decal_mgr);
	size = group_count * 0x34u + (vcDecalMgr_triangle_capacity(vc_decal_mgr) * 3u + vcDecalMgr_recent_capacity(vc_decal_mgr) + vcDecalMgr_request_capacity(vc_decal_mgr)) * 5u * 4u + 0x30u;
	if ((int32_t)group_count > 0)
	{
		group_capacity = vcDecalMgr_groups(vc_decal_mgr) + 0x20u;
		groups_left = group_count;
		do
		{
			half_bytes = MEM32(group_capacity) * 9u;
			group_capacity += 0x34u;
			t1 = groups_left;
			groups_left = t1 - 1u;
			size += half_bytes * 2u;
		} while (t1 != 1u);
	}
	if (what != 0u)
	{
		i = 0u;
		if ((int32_t)group_count > 0)
		{
			group_offset = 0u;
			do
			{
				size_2 = vcObjectGetSize(MEM32(vcDecalMgr_groups(vc_decal_mgr) + group_offset), what);
				size += size_2;
				i++;
				group_offset += 0x34u;
			} while ((int32_t)i < vcDecalMgr_group_count(vc_decal_mgr));
		}
	}
	return size;
}

/* Records a decal just asked for (its place, group and time) in a free place of the manager's recent
   list; says whether there was one. */
uint32_t DecalMgrRecentAdd(uint32_t object, uint32_t position, uint32_t size, uint32_t time)
{
	uint32_t index = 0, recent = 0, recent_capacity = 0, recent_time = 0, vc_decal_mgr = 0, vector3 = 0;

	vc_decal_mgr = object;
	recent_capacity = vcDecalMgr_recent_capacity(vc_decal_mgr);
	index = 0u;
	if ((int32_t)recent_capacity <= 0)
		return 0u;
	recent = vcDecalMgr_recent(vc_decal_mgr);
	recent_time = recent + 0x10u;
	while (MEM32(recent_time) != 0u)
	{
		index++;
		recent_time += 0x14u;
		if ((int32_t)recent_capacity <= (int32_t)index)
			return 0u;
	}
	index = (index * 5u) << 2;
	MEM32(recent + index + 0x10u) = time;
	vector3 = position;
	MEMF(index + vcDecalMgr_recent(vc_decal_mgr)) = Vector3_x(vector3);
	MEMF(index + vcDecalMgr_recent(vc_decal_mgr) + 4u) = Vector3_y(vector3);
	MEMF(index + vcDecalMgr_recent(vc_decal_mgr) + 8u) = Vector3_z(vector3);
	MEM32(index + vcDecalMgr_recent(vc_decal_mgr) + 0xCu) = size;
	return 1u;
}

/* Empties a decal manager (its recent list, requests, triangles and every group's ring of 100 decals)
   and sets the terrain its decals lie on (TerrainDecalsReset). */
uint32_t DecalMgrReset(uint32_t decal_mgr, uint32_t terrain)
{
	uint8_t triangle_words_2 = 0;
	uint32_t decal_words = 0, decals = 0, group_count = 0, group_offset = 0, groups = 0, i = 0, recent = 0, recent_words = 0, request_words = 0, requests = 0, triangle_words = 0, triangles = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0;

	vc_decal_mgr_handle = decal_mgr;
	if (vc_decal_mgr_handle != vcObjectCacheHandle)
	{
		if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
			vc_decal_mgr_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_decal_mgr_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
			vcObjectCacheData = vc_decal_mgr;
			vc_decal_mgr_2 = vc_decal_mgr;
		}
	}
	else
		vc_decal_mgr_2 = vcObjectCacheData;
	recent = vcDecalMgr_recent(vc_decal_mgr_2);
	vcDecalMgr_terrain(vc_decal_mgr_2) = terrain;
	recent_words = (vcDecalMgr_recent_capacity(vc_decal_mgr_2) * 5u) << 2;
	recent_words = recent_words >> 2;
	vcDecalMgr_request_capacity(vc_decal_mgr_2) = (int32_t)LIMIT_DECAL_REQUESTS;
	vcDecalMgr_triangle_head(vc_decal_mgr_2) = 0;
	vcDecalMgr_triangle_count(vc_decal_mgr_2) = 0;
	vcDecalMgr_request_count(vc_decal_mgr_2) = 0;
	x86_rep_stos32(recent, 0u, recent_words);
	x86_rep_stos8(recent + recent_words * 4u, 0u, 0u);
	triangles = vcDecalMgr_triangles(vc_decal_mgr_2);
	triangle_words = vcDecalMgr_triangle_capacity(vc_decal_mgr_2) * 0x3Cu;
	triangle_words_2 = (uint8_t)triangle_words;
	triangle_words = triangle_words >> 2;
	x86_rep_stos32(triangles, 0u, triangle_words);
	x86_rep_stos8(triangles + triangle_words * 4u, 0u, triangle_words_2 & 3u);
	requests = vcDecalMgr_requests(vc_decal_mgr_2);
	request_words = (vcDecalMgr_request_capacity(vc_decal_mgr_2) * 5u) << 2;
	request_words = request_words >> 2;
	x86_rep_stos32(requests, 0u, request_words);
	x86_rep_stos8(requests + request_words * 4u, 0u, 0u);
	group_count = vcDecalMgr_group_count(vc_decal_mgr_2);
	i = 0u;
	if ((int32_t)group_count <= 0)
		return group_count;
	group_offset = 0u;
	do
	{
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + group_offset + 0x28u) = LIMIT_DECALS;
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + group_offset + 0x18u) = 0u;
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + group_offset + 0x1Cu) = 0u;
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + group_offset + 0x20u) = LIMIT_DECALS;
		groups = vcDecalMgr_groups(vc_decal_mgr_2);
		decals = MEM32(groups + group_offset + 0x24u);
		decal_words = MEM32(groups + group_offset + 0x20u) << 4;
		decal_words = decal_words >> 2;
		x86_rep_stos32(decals, 0u, decal_words);
		x86_rep_stos8(decals + decal_words * 4u, 0u, 0u);
		group_count = vcDecalMgr_group_count(vc_decal_mgr_2);
		i++;
		group_offset += 0x34u;
	} while ((int32_t)i < (int32_t)group_count);
	return group_count;
}

/* Sets the terrain a decal manager puts its decals on (vcDecalMgr.terrain). */
void DecalMgrSetTerrain(uint32_t decal_mgr, uint32_t terrain)
{
	uint32_t vc_decal_mgr = 0, vc_decal_mgr_handle = 0;

	vc_decal_mgr_handle = decal_mgr;
	if (vc_decal_mgr_handle == vcObjectCacheHandle)
	{
		vcDecalMgr_terrain(vcObjectCacheData) = terrain;
		return;
	}
	if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x2Cu) = terrain;
		return;
	}
	vcObjectCacheHandle = vc_decal_mgr_handle;
	vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
	vcObjectCacheData = vc_decal_mgr;
	vcDecalMgr_terrain(vc_decal_mgr) = terrain;
}

/* Sets a decal group's color, how long its decals take to fade out and in (fade_out_ms, fade_in_ms), how
   long they last (life_ms) and their size: vcTerrain_Create sets its three scorch groups with it. */
void DecalGroupSet(uint32_t decal_mgr, uint32_t group, uint32_t color, uint32_t fade_out_ms, uint32_t fade_in_ms, uint32_t life_ms, uint32_t size)
{
	uint32_t decal_group = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0;

	vc_decal_mgr_handle = decal_mgr;
	if (vc_decal_mgr_handle != vcObjectCacheHandle)
	{
		if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
			vc_decal_mgr_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_decal_mgr_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
			vcObjectCacheData = vc_decal_mgr;
			vc_decal_mgr_2 = vc_decal_mgr;
		}
	}
	else
		vc_decal_mgr_2 = vcObjectCacheData;
	decal_group = group * 0x34u + vcDecalMgr_groups(vc_decal_mgr_2);
	vcDecalGroup_color(decal_group) = color & 0xFFFFFFu;
	vcDecalGroup_fade_out_ms(decal_group) = fade_out_ms;
	vcDecalGroup_life_ms(decal_group) = life_ms;
	vcDecalGroup_size_BITS(decal_group) = size;
	vcDecalGroup_fade_in_ms(decal_group) = fade_in_ms;
}

/* Gives a decal group its texture, taking a reference on it: vcTerrain_Create gives its three groups
   FxScorch03, FxScorch04 and FxScorch05. */
void DecalGroupSetTexture(uint32_t decal_mgr, uint32_t group, uint32_t texture)
{
	uint32_t decal_group = 0, texture_2 = 0, vc_decal_mgr = 0, vc_decal_mgr_handle = 0;

	vc_decal_mgr_handle = decal_mgr;
	if (vc_decal_mgr_handle != vcObjectCacheHandle)
	{
		if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
			vc_decal_mgr = 0u;
		else
		{
			vcObjectCacheHandle = vc_decal_mgr_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
			vcObjectCacheData = vc_decal_mgr;
		}
	}
	else
		vc_decal_mgr = vcObjectCacheData;
	decal_group = group * 0x34u + vcDecalMgr_groups(vc_decal_mgr);
	texture_2 = vcObjectAddRef(texture);
	vcDecalGroup_texture(decal_group) = texture_2;
}

/* Says whether no decal of the group was asked for within the squared distance of the point in the last
   250 ms, freeing the older entries of the group as it looks. */
uint32_t DecalMgrNoRecentDecalNear(uint32_t object, uint32_t position, uint32_t size, uint32_t time, uint32_t distance_squared)
{
	uint32_t frame = 0, i = 0, offset = 0, offset_2 = 0, offset_3 = 0, recent_spot = 0, spot_offset = 0, spot_position = 0, spot_time = 0, time_2 = 0, vc_decal_mgr = 0, vector3 = 0;
	double y = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	vc_decal_mgr = object;
	if (vcDecalMgr_recent_capacity(vc_decal_mgr) <= 0)
	{
		g_esp = g_esp + 0xCu;
		return 1u;
	}
	time_2 = time;
	spot_offset = 0u;
	i = 0u;
	for (;;)
	{
		recent_spot = vcDecalMgr_recent(vc_decal_mgr);
		spot_time = MEM32(recent_spot + spot_offset + 0x10u);
		recent_spot += spot_offset;
		if (spot_time != 0u && size == (uint32_t)DecalSpot_group(recent_spot))
		{
			if ((int32_t)(time_2 - spot_time) >= 0xFA)
				DecalSpot_time(recent_spot) = 0u;
			else
			{
				vector3 = position;
				spot_position = recent_spot;
				offset = frame;
				y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(spot_position));
				t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(spot_position));
				Vector3_x(offset) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(spot_position));
				Vector3_y(offset) = (float)y;
				Vector3_z(offset) = (float)t1;
				offset_3 = frame;
				offset_2 = frame;
				if ((float)x87_round(x87_round((double)Vector3_z(offset_3) * (double)Vector3_z(offset_2)) + x87_round(x87_round((double)Vector3_y(offset_3) * (double)Vector3_y(offset_2)) + x87_round((double)Vector3_x(offset_3) * (double)Vector3_x(offset_2)))) < x87_float(distance_squared))
					break;
			}
		}
		i++;
		spot_offset += 0x14u;
		if (vcDecalMgr_recent_capacity(vc_decal_mgr) <= (int32_t)i)
		{
			g_esp = g_esp + 0xCu;
			return 1u;
		}
	}
	g_esp = g_esp + 0xCu;
	return 0u;
}

/* Unless a decal of the group was asked for within half its size of the point in the last 250 ms
   (DecalMgrNoRecentDecalNear), records this one (DecalMgrRecentAdd); says whether it did. */
uint32_t DecalMgrNoteRecentDecal(uint32_t handle, uint32_t position, uint32_t size)
{
	uint32_t added = 0, none_near = 0, position_2 = 0, size_2 = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0;
	double f0 = 0;

	vc_decal_mgr_handle = handle;
	if (vc_decal_mgr_handle == vcObjectCacheHandle)
	{
		vc_decal_mgr_2 = vcObjectCacheData;
		size_2 = size;
		position_2 = position;
		f0 = x87_round(FLOAT_AT(size_2 * 0x34u + vcDecalMgr_groups(vc_decal_mgr_2) + 0x14u) * 0.5);
		none_near = DecalMgrNoRecentDecalNear(vc_decal_mgr_2, position_2, size_2, vcGameTime, float_to_bits((float)x87_round(f0 * f0)));
		if (none_near == 0u)
			return none_near;
		added = DecalMgrRecentAdd(vc_decal_mgr_2, position_2, size_2, vcGameTime);
		added = added != 0u;
		return added;
	}
	if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
	{
		vc_decal_mgr_2 = 0u;
		size_2 = size;
		position_2 = position;
		f0 = x87_round(FLOAT_AT(size_2 * 0x34u + vcDecalMgr_groups(vc_decal_mgr_2) + 0x14u) * 0.5);
		none_near = DecalMgrNoRecentDecalNear(vc_decal_mgr_2, position_2, size_2, vcGameTime, float_to_bits((float)x87_round(f0 * f0)));
		if (none_near == 0u)
			return none_near;
		added = DecalMgrRecentAdd(vc_decal_mgr_2, position_2, size_2, vcGameTime);
		added = added != 0u;
		return added;
	}
	vcObjectCacheHandle = vc_decal_mgr_handle;
	vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
	vcObjectCacheData = vc_decal_mgr;
	vc_decal_mgr_2 = vc_decal_mgr;
	size_2 = size;
	position_2 = position;
	f0 = x87_round(FLOAT_AT(size_2 * 0x34u + vcDecalMgr_groups(vc_decal_mgr_2) + 0x14u) * 0.5);
	none_near = DecalMgrNoRecentDecalNear(vc_decal_mgr_2, position_2, size_2, vcGameTime, float_to_bits((float)x87_round(f0 * f0)));
	if (none_near == 0u)
		return none_near;
	added = DecalMgrRecentAdd(vc_decal_mgr_2, position_2, size_2, vcGameTime);
	added = added != 0u;
	return added;
}

/* Queues a decal (position and group) in the terrain's decal manager, unless one was asked for nearby
   just now or the queue is full. */
uint32_t DecalMgrRequestDecal(uint32_t handle, uint32_t position, uint32_t size)
{
	uint32_t result = 0, size_2 = 0, vc_class = 0, vc_decal_mgr = 0, vector3 = 0;

	result = handle;
	if (result != vcObjectCacheHandle)
	{
		if (result == 0u || (result & ~0xFFFFFFu) != 0u)
			vc_decal_mgr = 0u;
		else
		{
			vc_class = vcClassByType(result >> 16);
			vcObjectCacheHandle = result;
			vc_decal_mgr = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_decal_mgr;
		}
	}
	else
		vc_decal_mgr = vcObjectCacheData;
	if ((uint32_t)vcDecalMgr_request_count(vc_decal_mgr) != (uint32_t)vcDecalMgr_request_capacity(vc_decal_mgr))
	{
		size_2 = size;
		vector3 = position;
		result = DecalMgrNoteRecentDecal(result, vector3, size_2);
		if (result != 0u)
		{
			MEMF(vcDecalMgr_requests(vc_decal_mgr) + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u) = Vector3_x(vector3);
			MEMF(vcDecalMgr_requests(vc_decal_mgr) + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u + 4u) = Vector3_y(vector3);
			MEMF(vcDecalMgr_requests(vc_decal_mgr) + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u + 8u) = Vector3_z(vector3);
			result = vcDecalMgr_requests(vc_decal_mgr);
			MEM32(result + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u + 0xCu) = size_2;
			vcDecalMgr_request_count(vc_decal_mgr)++;
		}
	}
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[72];
	uint32_t at_48;
} SurfaceComputeAverageNormal_Locals;

/* Averages the normals of the two triangles of every terrain cell in a block of columns and rows: the
   way a decal there faces. */
void SurfaceComputeAverageNormal(uint32_t normal, uint32_t handle, uint32_t first_column, uint32_t first_row, uint32_t last_column, uint32_t last_row)
{
	SurfaceComputeAverageNormal_Locals *local = NULL;
	uint32_t corner = 0, corner_2 = 0, edge = 0, edge_2 = 0, face_normal = 0, face_normal_2 = 0, face_normal_3 = 0, first_row_2 = 0, frame = 0, i = 0, last_column_2 = 0, next_row = 0, other_edge = 0, other_edge_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t corner_8 = 0, face_normal_7 = 0, face_normal_4 = 0, other_edge_6 = 0, edge_4 = 0, edge_6 = 0, face_normal_5 = 0, face_normal_8 = 0, corner_7 = 0, face_normal_9 = 0, other_edge_5 = 0, corner_9 = 0, corner_5 = 0, corner_10 = 0, face_normal_6 = 0, corner_4 = 0, edge_3 = 0, corner_3 = 0, edge_5 = 0, other_edge_3 = 0, other_edge_4 = 0, corner_6 = 0, stack_1FFFF4 = 0, first_column_2 = 0, handle_3 = 0, normal_2 = 0;
	float stack_1FFFEC = 0;
	double f0 = 0, f1 = 0, f3 = 0, x = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0;

	g_esp = g_esp - 0x74u;
	frame = g_esp;
	local = (SurfaceComputeAverageNormal_Locals *)XBOX_PTR(frame);
	normal_2 = normal;
	handle_3 = handle;
	first_column_2 = first_column;
	vector3 = normal;
	Vector3_x(vector3) = 0.0f;
	Vector3_y(vector3) = 0.0f;
	Vector3_z(vector3) = 0.0f;
	first_row_2 = first_row;
	local->at_48 = 0u;
	stack_1FFFF4 = first_row_2;
	if ((int32_t)first_row_2 <= (int32_t)last_row)
	{
		last_column_2 = last_column;
		do
		{
			i = first_column_2;
			if ((int32_t)i <= (int32_t)last_column_2)
			{
				corner_3 = frame + 0xCu;
				corner_4 = frame;
				edge_3 = frame + 0x4Cu;
				corner_5 = frame + 0xCu;
				corner_6 = frame + 0x18u;
				other_edge_3 = frame + 0x58u;
				edge_4 = frame + 0x4Cu;
				other_edge_4 = frame + 0x58u;
				face_normal_4 = frame + 0x64u;
				face_normal_5 = frame + 0x64u;
				face_normal_6 = frame + 0x64u;
				corner_7 = frame + 0x24u;
				edge_5 = frame + 0x4Cu;
				corner_8 = frame + 0x30u;
				corner_9 = frame + 0x3Cu;
				other_edge_5 = frame + 0x58u;
				corner_10 = frame + 0x30u;
				other_edge_6 = frame + 0x58u;
				face_normal_7 = frame + 0x64u;
				edge_6 = frame + 0x4Cu;
				face_normal_8 = frame + 0x64u;
				face_normal_9 = frame + 0x64u;
				local->at_48 = local->at_48 + (last_column_2 - i) * 2u + 2u;
				do
				{
					TerrainCellComputeCornerPoints(handle_3, i, stack_1FFFF4, frame, frame + 0x24u);
					corner = corner_3;
					corner_2 = corner_4;
					edge = edge_3;
					y = x87_round((double)Vector3_y(corner) - (double)Vector3_y(corner_2));
					t1 = x87_round((double)Vector3_z(corner) - (double)Vector3_z(corner_2));
					Vector3_x(edge) = (float)x87_round((double)Vector3_x(corner) - (double)Vector3_x(corner_2));
					Vector3_y(edge) = (float)y;
					Vector3_z(edge) = (float)t1;
					corner = corner_5;
					corner_2 = corner_6;
					other_edge = other_edge_3;
					y = x87_round((double)Vector3_y(corner) - (double)Vector3_y(corner_2));
					t2 = x87_round((double)Vector3_z(corner) - (double)Vector3_z(corner_2));
					Vector3_x(other_edge) = (float)x87_round((double)Vector3_x(corner) - (double)Vector3_x(corner_2));
					Vector3_y(other_edge) = (float)y;
					Vector3_z(other_edge) = (float)t2;
					edge_2 = edge_4;
					other_edge_2 = other_edge_4;
					face_normal = face_normal_4;
					x = x87_round(x87_round((double)Vector3_y(edge_2) * (double)Vector3_z(other_edge_2)) - x87_round((double)Vector3_z(edge_2) * (double)Vector3_y(other_edge_2)));
					y = x87_round(x87_round((double)Vector3_z(edge_2) * (double)Vector3_x(other_edge_2)) - x87_round((double)Vector3_x(edge_2) * (double)Vector3_z(other_edge_2)));
					Vector3_z(face_normal) = (float)x87_round(x87_round((double)Vector3_x(edge_2) * (double)Vector3_y(other_edge_2)) - x87_round((double)Vector3_y(edge_2) * (double)Vector3_x(other_edge_2)));
					Vector3_y(face_normal) = (float)y;
					Vector3_x(face_normal) = (float)x;
					face_normal_2 = face_normal_6;
					t3 = x87_round((double)Vector3_z(face_normal_2) * (double)Vector3_z(face_normal_2));
					f0 = x87_round(t3 + x87_round(x87_round((double)Vector3_y(face_normal_2) * (double)Vector3_y(face_normal_2)) + x87_round((double)Vector3_x(face_normal_2) * (double)Vector3_x(face_normal_2))));
					if (!(0.0f >= f0))
					{
						f1 = x87_round(1.0 / x87_round(sqrt(f0)));
						f3 = f1;
						t4 = x87_round((double)Vector3_z(face_normal_2) * f3);
						t5 = x87_round((double)Vector3_y(face_normal_2) * f1);
						t6 = x87_round(f3 * (double)Vector3_x(face_normal_2));
						Vector3_z(face_normal_2) = (float)t4;
						Vector3_y(face_normal_2) = (float)t5;
						Vector3_x(face_normal_2) = (float)t6;
					}
					vector3_2 = normal_2;
					face_normal_3 = face_normal_5;
					vector3 = normal_2;
					y = x87_round((double)Vector3_y(vector3_2) + (double)Vector3_y(face_normal_3));
					t7 = x87_round((double)Vector3_z(vector3_2) + (double)Vector3_z(face_normal_3));
					Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_2) + (double)Vector3_x(face_normal_3));
					Vector3_y(vector3) = (float)y;
					Vector3_z(vector3) = (float)t7;
					corner = corner_8;
					corner_2 = corner_7;
					edge = edge_5;
					y = x87_round((double)Vector3_y(corner) - (double)Vector3_y(corner_2));
					t8 = x87_round((double)Vector3_z(corner) - (double)Vector3_z(corner_2));
					Vector3_x(edge) = (float)x87_round((double)Vector3_x(corner) - (double)Vector3_x(corner_2));
					Vector3_y(edge) = (float)y;
					Vector3_z(edge) = (float)t8;
					corner = corner_10;
					corner_2 = corner_9;
					other_edge = other_edge_5;
					y = x87_round((double)Vector3_y(corner) - (double)Vector3_y(corner_2));
					t9 = x87_round((double)Vector3_z(corner) - (double)Vector3_z(corner_2));
					Vector3_x(other_edge) = (float)x87_round((double)Vector3_x(corner) - (double)Vector3_x(corner_2));
					Vector3_y(other_edge) = (float)y;
					Vector3_z(other_edge) = (float)t9;
					edge_2 = edge_6;
					other_edge_2 = other_edge_6;
					face_normal = face_normal_7;
					x = x87_round(x87_round((double)Vector3_y(edge_2) * (double)Vector3_z(other_edge_2)) - x87_round((double)Vector3_z(edge_2) * (double)Vector3_y(other_edge_2)));
					y = x87_round(x87_round((double)Vector3_z(edge_2) * (double)Vector3_x(other_edge_2)) - x87_round((double)Vector3_x(edge_2) * (double)Vector3_z(other_edge_2)));
					Vector3_z(face_normal) = (float)x87_round(x87_round((double)Vector3_x(edge_2) * (double)Vector3_y(other_edge_2)) - x87_round((double)Vector3_y(edge_2) * (double)Vector3_x(other_edge_2)));
					Vector3_y(face_normal) = (float)y;
					Vector3_x(face_normal) = (float)x;
					face_normal_2 = face_normal_8;
					t10 = x87_round((double)Vector3_z(face_normal_2) * (double)Vector3_z(face_normal_2));
					f0 = x87_round(t10 + x87_round(x87_round((double)Vector3_y(face_normal_2) * (double)Vector3_y(face_normal_2)) + x87_round((double)Vector3_x(face_normal_2) * (double)Vector3_x(face_normal_2))));
					if (!(0.0f >= f0))
					{
						f1 = x87_round(1.0 / x87_round(sqrt(f0)));
						f3 = f1;
						t11 = x87_round((double)Vector3_z(face_normal_2) * f3);
						t12 = x87_round((double)Vector3_y(face_normal_2) * f1);
						t13 = x87_round(f3 * (double)Vector3_x(face_normal_2));
						Vector3_z(face_normal_2) = (float)t11;
						Vector3_y(face_normal_2) = (float)t12;
						Vector3_x(face_normal_2) = (float)t13;
					}
					vector3_2 = normal_2;
					face_normal_3 = face_normal_9;
					vector3 = normal_2;
					y = x87_round((double)Vector3_y(vector3_2) + (double)Vector3_y(face_normal_3));
					t14 = x87_round((double)Vector3_z(vector3_2) + (double)Vector3_z(face_normal_3));
					Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_2) + (double)Vector3_x(face_normal_3));
					Vector3_y(vector3) = (float)y;
					Vector3_z(vector3) = (float)t14;
					i++;
				} while ((int32_t)i <= (int32_t)last_column_2);
			}
			next_row = stack_1FFFF4 + 1u;
			stack_1FFFF4 = next_row;
		} while ((int32_t)next_row <= (int32_t)last_row);
	}
	stack_1FFFEC = (float)x87_round(1.0 / (double)(int32_t)local->at_48);
	vector3_2 = normal_2;
	vector3 = normal_2;
	y = x87_round((double)Vector3_y(vector3_2) * stack_1FFFEC);
	t15 = x87_round((double)Vector3_z(vector3_2) * stack_1FFFEC);
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_2) * stack_1FFFEC);
	Vector3_y(vector3) = (float)y;
	Vector3_z(vector3) = (float)t15;
	vector3_2 = normal_2;
	t16 = x87_round((double)Vector3_z(vector3_2) * (double)Vector3_z(vector3_2));
	f0 = x87_round(t16 + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3_2) * (double)Vector3_x(vector3_2))));
	if (!(0.0f >= f0))
	{
		f1 = x87_round(1.0 / x87_round(sqrt(f0)));
		f3 = f1;
		t17 = x87_round((double)Vector3_z(vector3_2) * f3);
		t18 = x87_round((double)Vector3_y(vector3_2) * f1);
		t19 = x87_round(f3 * (double)Vector3_x(vector3_2));
		Vector3_z(vector3_2) = (float)t17;
		Vector3_y(vector3_2) = (float)t18;
		Vector3_x(vector3_2) = (float)t19;
	}
	g_esp = g_esp + 0x74u;
}

typedef volatile struct
{
	uint8_t gap_0[24];
	uint32_t at_18;
	uint32_t x_axis[3];
	uint32_t y_axis[6];
	uint32_t matrix_xx;
	uint32_t matrix_xy;
	uint32_t matrix_xz;
	uint32_t matrix_yx;
	uint32_t matrix_yy;
	uint32_t matrix_yz;
	uint32_t matrix_zx;
	uint32_t matrix_zy;
	uint32_t matrix_zz;
	float at_64[3];
	float at_70[3];
	float at_7C[3];
	float at_88[3];
} DecalBuildClipPlanes_Locals;

/* Makes the four planes that cut the terrain's triangles to a decal: the sides of the square of its size
   around its place, turned to the surface's normal. */
void DecalBuildClipPlanes(uint32_t planes, uint32_t start, uint32_t direction, uint32_t size)
{
	DecalBuildClipPlanes_Locals *local = NULL;
	uint32_t corner = 0, corner_2 = 0, corner_3 = 0, diagonal = 0, diagonal_2 = 0, eax = 0, ecx = 0, edx = 0, end_corner = 0, first_corner = 0, frame = 0, ignored = 0, ignored_2 = 0, other_diagonal = 0, other_diagonal_2 = 0, plane = 0, planes_left = 0, second_corner = 0, vector3 = 0, x_axis = 0, y_axis = 0;
	uint32_t start_2 = 0, planes_2 = 0;
	uint32_t t7 = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0xC4u;
	frame = g_esp;
	local = (DecalBuildClipPlanes_Locals *)XBOX_PTR(frame);
	planes_2 = planes;
	start_2 = start;
	OrthonormalBasisBuildFromDirection(frame + 0x40u, direction, &ignored, &ignored_2);
	eax = local->matrix_yx;
	ecx = local->matrix_zx;
	local->x_axis[0] = local->matrix_xx;
	edx = local->matrix_xy;
	local->x_axis[1] = eax;
	eax = local->matrix_yy;
	local->x_axis[2] = ecx;
	ecx = local->matrix_zy;
	local->y_axis[0] = edx;
	edx = local->matrix_xz;
	local->y_axis[1] = eax;
	eax = local->matrix_yz;
	local->y_axis[2] = ecx;
	ecx = local->matrix_zz;
	local->y_axis[3] = edx;
	local->y_axis[4] = eax;
	local->y_axis[5] = ecx;
	local->at_18 = frame;
	x_axis = frame + 0x1Cu;
	y_axis = frame + 0x28u;
	diagonal = local->at_18;
	y = x87_round((double)Vector3_y(x_axis) + (double)Vector3_y(y_axis));
	t1 = x87_round((double)Vector3_z(x_axis) + (double)Vector3_z(y_axis));
	Vector3_x(diagonal) = (float)x87_round((double)Vector3_x(x_axis) + (double)Vector3_x(y_axis));
	Vector3_y(diagonal) = (float)y;
	Vector3_z(diagonal) = (float)t1;
	local->at_18 = frame + 0x1Cu;
	x_axis = local->at_18;
	y_axis = frame + 0x28u;
	other_diagonal = frame + 0xCu;
	y = x87_round((double)Vector3_y(x_axis) - (double)Vector3_y(y_axis));
	t2 = x87_round((double)Vector3_z(x_axis) - (double)Vector3_z(y_axis));
	Vector3_x(other_diagonal) = (float)x87_round((double)Vector3_x(x_axis) - (double)Vector3_x(y_axis));
	Vector3_y(other_diagonal) = (float)y;
	Vector3_z(other_diagonal) = (float)t2;
	diagonal_2 = frame;
	first_corner = frame + 0x64u;
	y = x87_round((double)Vector3_y(diagonal_2) * x87_float(size));
	t3 = x87_round((double)Vector3_z(diagonal_2) * x87_float(size));
	Vector3_x(first_corner) = (float)x87_round((double)Vector3_x(diagonal_2) * x87_float(size));
	Vector3_y(first_corner) = (float)y;
	Vector3_z(first_corner) = (float)t3;
	other_diagonal_2 = frame + 0xCu;
	second_corner = frame + 0x70u;
	y = x87_round((double)Vector3_y(other_diagonal_2) * x87_float(size));
	t4 = x87_round((double)Vector3_z(other_diagonal_2) * x87_float(size));
	Vector3_x(second_corner) = (float)x87_round((double)Vector3_x(other_diagonal_2) * x87_float(size));
	Vector3_y(second_corner) = (float)y;
	Vector3_z(second_corner) = (float)t4;
	corner_2 = frame + 0x64u;
	local->at_7C[0] = (float)-(double)local->at_64[0];
	planes_left = 4u;
	local->at_7C[1] = (float)-(double)local->at_64[1];
	local->at_7C[2] = (float)-(double)local->at_64[2];
	local->at_88[0] = (float)-(double)local->at_70[0];
	local->at_88[1] = (float)-(double)local->at_70[1];
	local->at_88[2] = (float)-(double)local->at_70[2];
	do
	{
		corner_3 = corner_2;
		vector3 = start_2;
		corner = corner_2;
		y = x87_round((double)Vector3_y(corner_3) + (double)Vector3_y(vector3));
		t5 = x87_round((double)Vector3_z(corner_3) + (double)Vector3_z(vector3));
		Vector3_x(corner) = (float)x87_round((double)Vector3_x(corner_3) + (double)Vector3_x(vector3));
		Vector3_y(corner) = (float)y;
		Vector3_z(corner) = (float)t5;
		corner_3 = corner_2;
		vector3 = direction;
		end_corner = corner_2 + 0x30u;
		y = x87_round((double)Vector3_y(corner_3) + (double)Vector3_y(vector3));
		t6 = x87_round((double)Vector3_z(corner_3) + (double)Vector3_z(vector3));
		Vector3_x(end_corner) = (float)x87_round((double)Vector3_x(corner_3) + (double)Vector3_x(vector3));
		Vector3_y(end_corner) = (float)y;
		Vector3_z(end_corner) = (float)t6;
		t7 = planes_left;
		planes_left = t7 - 1u;
		corner_2 += 0xCu;
	} while (t7 != 1u);
	plane = planes_2;
	VectorComputeCrossAndDot(plane, frame + 0x64u, frame + 0x70u, frame + 0x94u);
	VectorComputeCrossAndDot(plane + 0x10u, frame + 0x70u, frame + 0x7Cu, frame + 0xA0u);
	VectorComputeCrossAndDot(plane + 0x20u, frame + 0x7Cu, frame + 0x88u, frame + 0xACu);
	VectorComputeCrossAndDot(plane + 0x30u, frame + 0x88u, frame + 0x64u, frame + 0xB8u);
	g_esp = g_esp + 0xC4u;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
	union { uint32_t u; float f; } at_C;
	uint32_t at_10[5];
	float intersection_x;
	uint32_t intersection_y;
	uint32_t intersection_z;
	float at_30;
	uint32_t end_vertex;
	float at_38;
	uint32_t at_3C[2];
} PolygonClipToPlanes_Locals;

/* Clips a vertex list against a set of planes, keeping vertices on the positive side and calling
   LinePlaneIntersect to compute edge intersections, and returns the new vertex count. */
uint32_t PolygonClipToPlanes(uint32_t count, uint32_t vertices, uint32_t clipped, uint32_t plane_count, uint32_t planes)
{
	PolygonClipToPlanes_Locals *local = NULL;
	uint8_t vertex_words_2 = 0, vertex_words_3 = 0;
	uint32_t clipped_polygon = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, end_vertex = 0, end_vertex_2 = 0, final_polygon = 0, first_vertex = 0, frame = 0, in_vertex = 0, intersects = 0, next_index = 0, out_vertex = 0, out_vertices = 0, plane = 0, plane_2 = 0, plane_count_2 = 0, polygon = 0, source_polygon = 0, vertex_count = 0, vertex_index = 0, vertex_words = 0, vertices_2 = 0;
	uint32_t clipped_2 = 0, stack = 0;
	uint32_t t3 = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1C8u;
	frame = g_esp;
	local = (PolygonClipToPlanes_Locals *)XBOX_PTR(frame);
	stack = count;
	clipped_2 = clipped;
	vertex_count = count;
	vertices_2 = vertices;
	vertex_words = (vertex_count * 3u) << 2;
	vertex_words_2 = (uint8_t)vertex_words;
	vertex_words = vertex_words >> 2;
	polygon = frame + 0x104u;
	x86_rep_movs32(polygon, vertices_2, vertex_words);
	x86_rep_movs8(polygon + vertex_words * 4u, vertices_2 + vertex_words * 4u, 0u);
	plane_count_2 = plane_count;
	if ((int32_t)plane_count_2 > 0)
	{
		local->at_3C[0] = frame + 0x44u;
		plane = planes + 0xCu;
		local->at_10[3] = plane;
		local->at_10[4] = plane_count_2;
		do
		{
			vertex_words = (vertex_count * 3u) << 2;
			vertex_words_3 = (uint8_t)vertex_words;
			vertex_words = vertex_words >> 2;
			source_polygon = frame + 0x104u;
			clipped_polygon = frame + 0x44u;
			x86_rep_movs32(clipped_polygon, source_polygon, vertex_words);
			x86_rep_movs8(clipped_polygon + vertex_words * 4u, source_polygon + vertex_words * 4u, 0u);
			local->at_0 = 0u;
			local->at_10[2] = plane - 0xCu;
			plane_2 = local->at_10[2];
			first_vertex = local->at_3C[0];
			t1 = x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(first_vertex));
			local->at_38 = (float)x87_round(t1 + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(first_vertex)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(first_vertex))));
			vertex_index = 0u;
			f0 = x87_round((double)local->at_38 - FLOAT_AT(plane));
			local->at_10[1] = 0u;
			local->at_C.f = (float)f0;
			if ((int32_t)vertex_count > 0)
			{
				local->at_3C[1] = vertex_count - 1u;
				local->at_10[0] = frame + 0x10Cu;
				local->at_8 = frame + 0x108u;
				out_vertex = frame + 0x104u;
				in_vertex = frame + 0x44u;
				for (;;)
				{
					if (x87_float(local->at_C.u) >= -0.0001f)
					{
						ebx = local->at_8;
						Vector3_x(out_vertex) = Vector3_x(in_vertex);
						MEMF(ebx) = Vector3_y(in_vertex);
						eax = local->at_10[0];
						MEMF(eax) = Vector3_z(in_vertex);
						local->at_0 = local->at_0 + 1u;
						out_vertex += 0xCu;
						local->at_8 = local->at_8 + 0xCu;
						local->at_10[0] = eax + 0xCu;
					}
					if (vertex_index != local->at_3C[1])
						end_vertex_2 = vertex_index + 1u;
					else
						end_vertex_2 = 0u;
					end_vertex_2 = frame + 0x44u + end_vertex_2 * 3u * 4u;
					local->end_vertex = end_vertex_2;
					local->at_4.u = end_vertex_2;
					plane_2 = local->at_10[2];
					end_vertex = local->at_4.u;
					t2 = x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(end_vertex));
					local->at_30 = (float)x87_round(t2 + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(end_vertex)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(end_vertex))));
					local->at_4.f = (float)x87_round((double)local->at_30 - FLOAT_AT(local->at_10[3]));
					if ((x87_float(local->at_C.u) >= 0.0001f && x87_float(local->at_4.u) <= -0.0001f) || (x87_float(local->at_C.u) <= -0.0001f && x87_float(local->at_4.u) >= 0.0001f))
					{
						intersects = LinePlaneIntersect(frame + 0x24u, local->at_10[2], in_vertex, local->end_vertex);
						if (intersects != 0u)
						{
							eax = local->at_8;
							ecx = local->intersection_y;
							Vector3_x(out_vertex) = local->intersection_x;
							edx = local->intersection_z;
							MEM32(eax) = ecx;
							ecx = local->at_10[0];
							MEM32(ecx) = edx;
							out_vertex += 0xCu;
							local->at_0 = local->at_0 + 1u;
							local->at_8 = eax + 0xCu;
							local->at_10[0] = ecx + 0xCu;
						}
						vertex_count = stack;
					}
					local->at_C.u = local->at_4.u;
					in_vertex += 0xCu;
					next_index = local->at_10[1] + 1u;
					local->at_10[1] = next_index;
					if ((int32_t)vertex_count <= (int32_t)next_index)
						break;
					vertex_index = local->at_10[1];
				}
				plane = local->at_10[3];
			}
			stack = local->at_0;
			vertex_count = stack;
			t3 = local->at_10[4];
			plane += 0x10u;
			local->at_10[3] = plane;
			local->at_10[4] = t3 - 1u;
		} while (t3 != 1u);
	}
	out_vertices = clipped_2;
	vertex_words = (vertex_count * 3u) << 2;
	vertex_words_2 = (uint8_t)vertex_words;
	vertex_words = vertex_words >> 2;
	final_polygon = frame + 0x104u;
	x86_rep_movs32(out_vertices, final_polygon, vertex_words);
	x86_rep_movs8(out_vertices + vertex_words * 4u, final_polygon + vertex_words * 4u, 0u);
	g_esp = g_esp + 0x1C8u;
	return vertex_count;
}

typedef volatile struct
{
	uint32_t matrix_xx;
	uint32_t matrix_xy;
	uint32_t matrix_xz;
	uint32_t matrix_yx;
	uint32_t matrix_yy;
	uint32_t matrix_yz;
	uint32_t matrix_zx;
	uint32_t matrix_zy;
	uint32_t matrix_zz;
	uint32_t matrix3x3_xx;
	uint32_t matrix3x3_xy;
	uint32_t matrix3x3_xz;
	uint32_t matrix3x3_yx;
	uint32_t matrix3x3_yy;
	uint32_t matrix3x3_yz;
	uint32_t matrix3x3_zx;
	uint32_t matrix3x3_zy;
	uint32_t matrix3x3_zz;
	uint32_t matrix3x3_xx_2;
	uint32_t matrix3x3_xy_2;
	uint32_t matrix3x3_xz_2;
	uint32_t matrix3x3_yx_2;
	uint32_t inverse_size;
	uint32_t matrix3x3_yz_2;
	uint32_t matrix3x3_zx_2;
	uint32_t matrix3x3_zy_2;
	uint32_t inverse_size_2;
	uint32_t matrix4x4_xx;
	uint32_t matrix4x4_xy;
	uint32_t matrix4x4_xz;
	uint32_t matrix4x4_xw;
	uint32_t matrix4x4_yx;
	uint32_t matrix4x4_yy;
	uint32_t matrix4x4_yz;
	uint32_t matrix4x4_yw;
	uint32_t matrix4x4_zx;
	uint32_t matrix4x4_zy;
	uint32_t matrix4x4_zz;
	uint32_t matrix4x4_zw;
	float matrix4x4_translation_x;
	float matrix4x4_translation_y;
	float matrix4x4_translation_z;
	uint32_t matrix4x4_translation_w;
	uint32_t matrix4x4_xx_2;
	uint32_t matrix4x4_xy_2;
	uint32_t matrix4x4_xz_2;
	uint32_t matrix4x4_xw_2;
	uint32_t matrix4x4_yx_2;
	uint32_t matrix4x4_yy_2;
	uint32_t matrix4x4_yz_2;
	uint32_t matrix4x4_yw_2;
	uint32_t matrix4x4_zx_2;
	uint32_t matrix4x4_zy_2;
	uint32_t matrix4x4_zz_2;
	uint32_t matrix4x4_zw_2;
	uint32_t matrix4x4_translation_x_2;
	uint32_t matrix4x4_translation_y_2;
	uint32_t matrix4x4_translation_z_2;
	uint32_t matrix4x4_translation_w_2;
} DecalBuildTextureMatrix_Locals;

/* Makes the matrix that takes a point of the ground to a decal's texture: relative to the decal's place,
   in the frame of the surface's normal, scaled by one over its size. */
void DecalBuildTextureMatrix(uint32_t result, uint32_t position, uint32_t direction, uint32_t size)
{
	DecalBuildTextureMatrix_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, inverse_size = 0, vector3 = 0;
	uint32_t result_2 = 0;
	float stack_15C = 0, stack = 0, stack_164 = 0;

	g_esp = g_esp - 0x158u;
	frame = g_esp;
	local = (DecalBuildTextureMatrix_Locals *)XBOX_PTR(frame);
	result_2 = result;
	vector3 = position;
	local->matrix_xx = 0x3F800000u;
	local->matrix_xy = 0u;
	local->matrix_xz = 0u;
	local->matrix_yx = 0u;
	local->matrix_yy = 0x3F800000u;
	local->matrix_yz = 0u;
	local->matrix_zx = 0u;
	local->matrix_zy = 0u;
	local->matrix_zz = 0x3F800000u;
	stack_164 = (float)-(double)Vector3_x(vector3);
	stack = (float)-(double)Vector3_y(vector3);
	stack_15C = (float)-(double)Vector3_z(vector3);
	OrthonormalBasisBuildFromDirection(frame + 0x110u, direction, &ignored, &ignored_2);
	MatrixRotateX(frame, 0xBFC90FDBu);
	Matrix3x3Multiply(frame + 0xECu, frame + 0x110u, frame);
	Matrix3x3Invert(frame + 0x134u, frame + 0xECu);
	inverse_size = float_to_bits((float)x87_round(1.0 / x87_float(size)));
	local->matrix3x3_xx_2 = inverse_size;
	local->inverse_size = inverse_size;
	local->inverse_size_2 = inverse_size;
	local->matrix3x3_xy_2 = 0u;
	local->matrix3x3_xz_2 = 0u;
	local->matrix3x3_yx_2 = 0u;
	local->matrix3x3_yz_2 = 0u;
	local->matrix3x3_zx_2 = 0u;
	local->matrix3x3_zy_2 = 0u;
	Matrix3x3Multiply(frame + 0x24u, frame + 0x134u, frame + 0x48u);
	local->matrix4x4_xx = 0x3F800000u;
	local->matrix4x4_xy = 0u;
	local->matrix4x4_xz = 0u;
	local->matrix4x4_xw = 0u;
	local->matrix4x4_yx = 0u;
	local->matrix4x4_yy = 0x3F800000u;
	local->matrix4x4_yz = 0u;
	local->matrix4x4_yw = 0u;
	local->matrix4x4_zx = 0u;
	local->matrix4x4_zy = 0u;
	local->matrix4x4_zz = 0x3F800000u;
	local->matrix4x4_zw = 0u;
	local->matrix4x4_translation_x = stack_164;
	local->matrix4x4_translation_y = stack;
	local->matrix4x4_translation_z = stack_15C;
	local->matrix4x4_translation_w = 0x3F800000u;
	eax = local->matrix3x3_yx;
	ecx = local->matrix3x3_zx;
	local->matrix4x4_xx_2 = local->matrix3x3_xx;
	edx = local->matrix3x3_xy;
	local->matrix4x4_xy_2 = eax;
	eax = local->matrix3x3_yy;
	local->matrix4x4_xz_2 = ecx;
	ecx = local->matrix3x3_zy;
	local->matrix4x4_yx_2 = edx;
	edx = local->matrix3x3_xz;
	local->matrix4x4_yy_2 = eax;
	eax = local->matrix3x3_yz;
	local->matrix4x4_yz_2 = ecx;
	ecx = local->matrix3x3_zz;
	local->matrix4x4_zx_2 = edx;
	local->matrix4x4_zy_2 = eax;
	local->matrix4x4_zz_2 = ecx;
	local->matrix4x4_xw_2 = 0u;
	local->matrix4x4_yw_2 = 0u;
	local->matrix4x4_zw_2 = 0u;
	local->matrix4x4_translation_x_2 = 0u;
	local->matrix4x4_translation_y_2 = 0u;
	local->matrix4x4_translation_z_2 = 0u;
	local->matrix4x4_translation_w_2 = 0x3F800000u;
	Matrix4x4Multiply(result_2, frame + 0x6Cu, frame + 0xACu);
	g_esp = g_esp + 0x158u;
}

typedef volatile struct
{
	uint32_t at_0[6];
	uint32_t triangles_left;
	uint32_t at_1C[3];
	float vector3_x;
	uint8_t gap_2C[4];
	float vector3_z;
} DecalMgrAddTriangles_Locals;

/* Adds a clipped polygon to the manager's ring of triangles as a fan, each corner raised 1 above the
   ground with its texture coordinates from the decal's matrix; hands back how many triangles. */
uint32_t DecalMgrAddTriangles(uint32_t ring, uint32_t count, uint32_t points, uint32_t matrix)
{
	DecalMgrAddTriangles_Locals *local = NULL;
	uint32_t first_position = 0, frame = 0, point_offset = 0, points_left = 0, ring_end = 0, ring_slot = 0, second_point = 0, second_position = 0, source_point = 0, surface_offset = 0, third_position = 0, third_position_2 = 0, triangle_capacity = 0, triangle_count = 0, triangle_head = 0, triangle_offset = 0, triangles = 0, triangles_left = 0, uv_offset = 0, vc_decal_mgr = 0, vector3 = 0;
	uint32_t points_2 = 0, source_point_2 = 0;
	uint32_t t4 = 0, t5 = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (DecalMgrAddTriangles_Locals *)XBOX_PTR(frame);
	points_2 = points;
	triangles_left = count - 2u;
	local->at_1C[0] = 0u;
	local->at_1C[1] = 0x3F800000u;
	local->at_1C[2] = 0u;
	local->triangles_left = triangles_left;
	if ((int32_t)triangles_left <= 0)
	{
		g_esp = g_esp + 0x34u;
		return triangles_left;
	}
	local->at_0[4] = frame + 0x1Cu;
	vc_decal_mgr = ring;
	local->at_0[2] = frame + 0x1Cu;
	local->at_0[5] = frame + 0x1Cu;
	source_point_2 = points + 0x18u;
	local->at_0[0] = triangles_left;
	do
	{
		triangle_head = vcDecalMgr_triangle_head(vc_decal_mgr);
		triangle_count = vcDecalMgr_triangle_count(vc_decal_mgr);
		triangle_capacity = vcDecalMgr_triangle_capacity(vc_decal_mgr);
		ring_end = triangle_head + triangle_count;
		ring_slot = x86_srem64((uint32_t)((int32_t)ring_end >> 31), ring_end, triangle_capacity);
		if (ring_slot != triangle_head || triangle_count == 0u)
			vcDecalMgr_triangle_count(vc_decal_mgr) = triangle_count + 1u;
		else
			vcDecalMgr_triangle_head(vc_decal_mgr) = x86_srem64((uint32_t)((int32_t)(triangle_head + 1u) >> 31), triangle_head + 1u, triangle_capacity);
		triangle_offset = ring_slot * 0x3Cu;
		local->at_0[1] = vcDecalMgr_triangles(vc_decal_mgr) + triangle_offset;
		surface_offset = local->at_0[2];
		vector3 = points_2;
		first_position = local->at_0[1];
		y = x87_round((double)Vector3_y(surface_offset) + (double)Vector3_y(vector3));
		t1 = x87_round((double)Vector3_z(surface_offset) + (double)Vector3_z(vector3));
		Vector3_x(first_position) = (float)x87_round((double)Vector3_x(surface_offset) + (double)Vector3_x(vector3));
		Vector3_y(first_position) = (float)y;
		Vector3_z(first_position) = (float)t1;
		source_point = source_point_2;
		triangles = vcDecalMgr_triangles(vc_decal_mgr);
		local->at_0[3] = source_point - 0xCu;
		local->at_0[1] = triangles + triangle_offset + 0xCu;
		surface_offset = local->at_0[4];
		second_point = local->at_0[3];
		second_position = local->at_0[1];
		y = x87_round((double)Vector3_y(surface_offset) + (double)Vector3_y(second_point));
		t2 = x87_round((double)Vector3_z(surface_offset) + (double)Vector3_z(second_point));
		Vector3_x(second_position) = (float)x87_round((double)Vector3_x(surface_offset) + (double)Vector3_x(second_point));
		Vector3_y(second_position) = (float)y;
		Vector3_z(second_position) = (float)t2;
		third_position_2 = vcDecalMgr_triangles(vc_decal_mgr) + triangle_offset + 0x18u;
		local->at_0[1] = source_point;
		local->at_0[3] = third_position_2;
		surface_offset = local->at_0[5];
		vector3 = local->at_0[1];
		third_position = local->at_0[3];
		y = x87_round((double)Vector3_y(surface_offset) + (double)Vector3_y(vector3));
		t3 = x87_round((double)Vector3_z(surface_offset) + (double)Vector3_z(vector3));
		Vector3_x(third_position) = (float)x87_round((double)Vector3_x(surface_offset) + (double)Vector3_x(vector3));
		Vector3_y(third_position) = (float)y;
		Vector3_z(third_position) = (float)t3;
		uv_offset = triangle_offset;
		point_offset = triangle_offset;
		points_left = 3u;
		do
		{
			Matrix4x4TransformPoint(frame + 0x28u, vcDecalMgr_triangles(vc_decal_mgr) + point_offset, matrix);
			point_offset += 0xCu;
			uv_offset += 8u;
			t4 = points_left;
			points_left = t4 - 1u;
			Vector3_y(vcDecalMgr_triangles(vc_decal_mgr) + 0x18u + uv_offset) = (float)x87_round(x87_round((double)local->vector3_x * 0.5) + 0.5);
			Vector3_z(vcDecalMgr_triangles(vc_decal_mgr) + 0x18u + uv_offset) = (float)x87_round(x87_round((double)local->vector3_z * 0.5) + 0.5);
		} while (t4 != 1u);
		t5 = local->at_0[0];
		source_point_2 = source_point_2 + 0xCu;
		local->at_0[0] = t5 - 1u;
	} while (t5 != 1u);
	triangles_left = local->triangles_left;
	g_esp = g_esp + 0x34u;
	return triangles_left;
}

/* Makes the decals asked for (vcDecalMgr.requests): for each, takes the ground's average normal around
   the place (SurfaceComputeAverageNormal), cuts the terrain's triangles there to the decal's square
   (PolygonClipToPlanes) and gives the group's next decal the time, the cell and the triangles
   (DecalMgrAddTriangles); empties the requests. */
void DecalMgrBuildPendingDecals(uint32_t handle, uint32_t *p_ebx, uint32_t *p_edi)
{
	uint32_t added = 0, box_max = 0, box_min = 0, cached_handle = 0, center = 0, center_row = 0, column = 0, column_2 = 0, column_limit = 0, decal_group = 0, decal_offset = 0, decals = 0, decals_2 = 0, extent = 0, first_column = 0, first_row = 0, first_row_2 = 0, first_triangle = 0, frame = 0, group_offset = 0, groups = 0, last_column = 0, last_column_2 = 0, last_row = 0, request_count = 0, request_index = 0, request_offset = 0, requests = 0, ring_end = 0, ring_head = 0, row = 0, row_2 = 0, row_limit = 0, second_vertex_count = 0, size = 0, terrain = 0, terrain_2 = 0, triangle_count_ptr = 0, triangle_count_ptr_2 = 0, triangle_count_ptr_3 = 0, triangle_end = 0, triangle_total = 0, vc_class = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0, vc_terrain = 0, vertex_count = 0, vertex_count_2 = 0;
	uint32_t t1 = 0, t4 = 0;
	double f0 = 0, f0_2 = 0, y = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x240u;
	frame = g_esp;
	vc_decal_mgr_handle = handle;
	cached_handle = vcObjectCacheHandle;
	request_offset = 0u;
	if (vc_decal_mgr_handle != cached_handle)
	{
		if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
		{
			vc_decal_mgr = vcObjectCacheData;
			vc_decal_mgr_2 = 0u;
		}
		else
		{
			cached_handle = vc_decal_mgr_handle;
			vc_class = vcClassByType(vc_decal_mgr_handle >> 16);
			vcObjectCacheHandle = cached_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_decal_mgr;
			vc_decal_mgr_2 = vc_decal_mgr;
		}
	}
	else
	{
		vc_decal_mgr = vcObjectCacheData;
		vc_decal_mgr_2 = vc_decal_mgr;
	}
	terrain_2 = vcDecalMgr_terrain(vc_decal_mgr_2);
	if (terrain_2 != cached_handle)
	{
		if (terrain_2 == 0u || (terrain_2 & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x1Cu) = 0u;
		else
		{
			vcObjectCacheHandle = terrain_2;
			vc_terrain = MEM32((terrain_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(terrain_2 >> 16)));
			vcObjectCacheData = vc_terrain;
			MEM32(frame + 0x1Cu) = vc_terrain;
		}
	}
	else
		MEM32(frame + 0x1Cu) = vc_decal_mgr;
	t1 = vcDecalMgr_request_count(vc_decal_mgr_2);
	MEM32(frame + 0x4Cu) = 0u;
	if ((int32_t)t1 <= 0)
	{
		vcDecalMgr_request_count(vc_decal_mgr_2) = 0;
		g_esp = g_esp + 0x240u;
		return;
	}
	MEM32(frame + 0xB4u) = frame + 0x40u;
	MEM32(frame + 0xB0u) = frame + 0x34u;
	MEM32(frame + 0xA0u) = frame + 0x94u;
	MEM32(frame + 0xCu) = *p_ebx;
	MEM32(frame + 0xACu) = frame + 0x40u;
	MEM32(frame + 0x84u) = frame + 0x34u;
	MEM32(frame + 0xA8u) = frame + 0x88u;
	MEM32(frame + 0x30u) = 0u;
	MEM32(frame + 8u) = *p_edi;
	do
	{
		requests = vcDecalMgr_requests(vc_decal_mgr_2);
		groups = vcDecalMgr_groups(vc_decal_mgr_2);
		group_offset = MEM32(requests + request_offset + 0xCu) * 0x34u;
		f0 = FLOAT_AT(group_offset + groups + 0x14u);
		MEMF(frame + 0x20u) = (float)f0;
		decal_group = group_offset + groups;
		MEM32(frame + 0x34u) = MEM32(requests + request_offset);
		MEMF(frame + 0x38u) = (float)FLOAT_AT(vcDecalMgr_requests(vc_decal_mgr_2) + request_offset + 4u);
		MEMF(frame + 0x3Cu) = (float)FLOAT_AT(vcDecalMgr_requests(vc_decal_mgr_2) + request_offset + 8u);
		MEMF(frame + 0x40u) = (float)f0;
		MEMF(frame + 0x44u) = (float)f0;
		MEMF(frame + 0x48u) = (float)f0;
		center = MEM32(frame + 0xB0u);
		extent = MEM32(frame + 0xB4u);
		box_min = MEM32(frame + 0xA0u);
		y = x87_round((double)Vector3_y(center) - (double)Vector3_y(extent));
		t2 = x87_round((double)Vector3_z(center) - (double)Vector3_z(extent));
		Vector3_x(box_min) = (float)x87_round((double)Vector3_x(center) - (double)Vector3_x(extent));
		Vector3_y(box_min) = (float)y;
		Vector3_z(box_min) = (float)t2;
		center = MEM32(frame + 0x84u);
		extent = MEM32(frame + 0xACu);
		box_max = MEM32(frame + 0xA8u);
		y = x87_round((double)Vector3_y(center) + (double)Vector3_y(extent));
		t3 = x87_round((double)Vector3_z(center) + (double)Vector3_z(extent));
		Vector3_x(box_max) = (float)x87_round((double)Vector3_x(center) + (double)Vector3_x(extent));
		Vector3_y(box_max) = (float)y;
		Vector3_z(box_max) = (float)t3;
		terrain = vcDecalMgr_terrain(vc_decal_mgr_2);
		MEM32(frame + 4u) = frame + 0x54u;
		MEM32(frame) = frame + 0x88u;
		TerrainWorldToGrid(terrain, MEM32(frame), MEM32(frame + 4u));
		TerrainWorldToGrid(vcDecalMgr_terrain(vc_decal_mgr_2), frame + 0x94u, frame + 0x78u);
		TerrainWorldToGrid(vcDecalMgr_terrain(vc_decal_mgr_2), frame + 0x34u, frame + 0x60u);
		MEMD(frame) = FLOAT_AT(frame + 0x78u);
		x86_call(crt_floor, 0x001319BEu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		MEMD(frame) = FLOAT_AT(frame + 0x80u);
		MEM32(frame + 0x50u) = x87_ftol(f0_2);
		x86_call(crt_floor, 0x001319D6u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		MEMD(frame) = FLOAT_AT(frame + 0x54u);
		MEM32(frame + 0x18u) = x87_ftol(f0_2);
		x86_call(crt_floor, 0x001319EBu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		MEMD(frame) = FLOAT_AT(frame + 0x5Cu);
		MEM32(frame + 0x24u) = x87_ftol(f0_2);
		x86_call(crt_floor, 0x00131A00u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		MEMD(frame) = FLOAT_AT(frame + 0x60u);
		MEM32(frame + 0x2Cu) = x87_ftol(f0_2);
		x86_call(crt_floor, 0x00131A15u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		MEMD(frame) = FLOAT_AT(frame + 0x68u);
		MEM32(frame + 0x28u) = x87_ftol(f0_2);
		x86_call(crt_floor, 0x00131A2Au, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		center_row = x87_ftol(f0_2);
		first_column = MEM32(frame + 0x50u);
		if ((int32_t)first_column >= 1)
		{
			column_limit = MEM32(MEM32(frame + 0x1Cu) + 0xC0u) - 2u;
			if ((int32_t)first_column <= (int32_t)column_limit)
			{
				last_column = MEM32(frame + 0x24u);
				if ((int32_t)last_column >= 1 && (int32_t)last_column <= (int32_t)column_limit)
				{
					first_row_2 = MEM32(frame + 0x18u);
					if ((int32_t)first_row_2 >= 1)
					{
						row_limit = MEM32(MEM32(frame + 0x1Cu) + 0xC4u) - 2u;
						if ((int32_t)first_row_2 <= (int32_t)row_limit)
						{
							last_row = MEM32(frame + 0x2Cu);
							if ((int32_t)last_row >= 1 && (int32_t)last_row <= (int32_t)row_limit)
							{
								first_row = MEM32(frame + 0x18u);
								MEM32(frame + 4u) = last_row;
								MEM32(frame) = MEM32(frame + 0x24u);
								SurfaceComputeAverageNormal(frame + 0x6Cu, vcDecalMgr_terrain(vc_decal_mgr_2), first_column, first_row, MEM32(frame), MEM32(frame + 4u));
								size = MEM32(frame + 0x20u);
								DecalBuildTextureMatrix(frame + 0xB8u, frame + 0x34u, frame + 0x6Cu, size);
								DecalBuildClipPlanes(frame + 0xF8u, frame + 0x34u, frame + 0x6Cu, size);
								ring_head = vcDecalGroup_head(decal_group);
								ring_end = vcDecalGroup_count(decal_group) + ring_head;
								decal_offset = x86_srem64((uint32_t)((int32_t)ring_end >> 31), ring_end, (uint32_t)vcDecalGroup_capacity(decal_group));
								if (decal_offset != ring_head || (uint32_t)vcDecalGroup_count(decal_group) == 0u)
									vcDecalGroup_count(decal_group)++;
								else
									vcDecalGroup_head(decal_group) = x86_srem64((uint32_t)((int32_t)(ring_head + 1u) >> 31), ring_head + 1u, (uint32_t)vcDecalGroup_capacity(decal_group));
								decal_offset = decal_offset << 4;
								MEM32(vcDecalGroup_decals(decal_group) + decal_offset + 4u) = shl32((uint32_t)((int32_t)center_row >> 2), (int)(MEM32(MEM32(frame + 0x1Cu) + 0xD8u) & 0x1Fu)) + ((int32_t)MEM32(frame + 0x28u) >> 2);
								MEM32(vcDecalGroup_decals(decal_group) + decal_offset) = vcGameTime;
								MEM32(vcDecalGroup_decals(decal_group) + decal_offset + 0xCu) = 0u;
								triangle_end = (uint32_t)vcDecalMgr_triangle_count(vc_decal_mgr_2) + vcDecalMgr_triangle_head(vc_decal_mgr_2);
								first_triangle = x86_srem64((uint32_t)((int32_t)triangle_end >> 31), triangle_end, (uint32_t)vcDecalMgr_triangle_capacity(vc_decal_mgr_2));
								decals_2 = vcDecalGroup_decals(decal_group);
								row = MEM32(frame + 0x18u);
								MEM32(frame + 0x20u) = row;
								MEM32(decals_2 + decal_offset + 8u) = first_triangle;
								if ((int32_t)row <= (int32_t)MEM32(frame + 0x2Cu))
								{
									do
									{
										column = MEM32(frame + 0x50u);
										t4 = MEM32(frame + 0x24u);
										MEM32(frame + 0x18u) = column;
										if ((int32_t)column <= (int32_t)t4)
										{
											do
											{
												row_2 = MEM32(frame + 0x20u);
												MEM32(frame + 4u) = frame + 0x21Cu;
												column_2 = MEM32(frame + 0x18u);
												MEM32(frame) = frame + 0x1F8u;
												TerrainCellComputeCornerPoints(vcDecalMgr_terrain(vc_decal_mgr_2), column_2, row_2, MEM32(frame), MEM32(frame + 4u));
												vertex_count = PolygonClipToPlanes(3u, frame + 0x1F8u, frame + 0x198u, 4u, frame + 0xF8u);
												vertex_count_2 = vertex_count;
												second_vertex_count = PolygonClipToPlanes(3u, frame + 0x21Cu, frame + 0x138u, 4u, frame + 0xF8u);
												MEM32(frame + 0xA4u) = second_vertex_count;
												if ((int32_t)vertex_count_2 >= 3)
												{
													triangle_count_ptr = vcDecalGroup_decals(decal_group) + decal_offset + 0xCu;
													MEM32(frame + 4u) = frame + 0xB8u;
													MEM32(frame) = frame + 0x198u;
													MEM32(frame + 0x28u) = triangle_count_ptr;
													added = DecalMgrAddTriangles(vc_decal_mgr_2, vertex_count_2, MEM32(frame), MEM32(frame + 4u));
													triangle_count_ptr_2 = MEM32(frame + 0x28u);
													triangle_total = MEM32(triangle_count_ptr_2) + added;
													second_vertex_count = MEM32(frame + 0xA4u);
													MEM32(triangle_count_ptr_2) = triangle_total;
												}
												if ((int32_t)second_vertex_count >= 3)
												{
													decals = vcDecalGroup_decals(decal_group);
													MEM32(frame + 4u) = frame + 0xB8u;
													triangle_count_ptr_3 = decals + decal_offset + 0xCu;
													MEM32(frame) = frame + 0x138u;
													added = DecalMgrAddTriangles(vc_decal_mgr_2, second_vertex_count, MEM32(frame), MEM32(frame + 4u));
													MEM32(triangle_count_ptr_3) = MEM32(triangle_count_ptr_3) + added;
												}
												last_column_2 = MEM32(frame + 0x24u);
												column = MEM32(frame + 0x18u) + 1u;
												MEM32(frame + 0x18u) = column;
											} while ((int32_t)column <= (int32_t)last_column_2);
										}
										last_row = MEM32(frame + 0x2Cu);
										row = MEM32(frame + 0x20u) + 1u;
										MEM32(frame + 0x20u) = row;
									} while ((int32_t)row <= (int32_t)last_row);
								}
								request_offset = MEM32(frame + 0x30u);
							}
						}
					}
				}
			}
		}
		request_count = vcDecalMgr_request_count(vc_decal_mgr_2);
		request_index = MEM32(frame + 0x4Cu) + 1u;
		MEM32(frame + 0x4Cu) = request_index;
		request_offset += 0x14u;
		MEM32(frame + 0x30u) = request_offset;
	} while ((int32_t)request_index < (int32_t)request_count);
	*p_edi = MEM32(frame + 8u);
	*p_ebx = MEM32(frame + 0xCu);
	vcDecalMgr_request_count(vc_decal_mgr_2) = 0;
	g_esp = g_esp + 0x240u;
}

/* Takes off the front of each decal group's ring the decals older than the group's life_ms. */
void DecalMgrRetireExpired(uint32_t handle)
{
	uint32_t capacity = 0, decal_group = 0, decals = 0, group_offset = 0, head = 0, next_group = 0, next_head = 0, remaining = 0, vc_decal_mgr = 0, vc_decal_mgr_handle = 0;
	uint32_t stack = 0, next_group_2 = 0, stack_C = 0, group_offset_2 = 0, remaining_2 = 0, vc_decal_mgr_2 = 0;
	uint32_t t1 = 0;

	vc_decal_mgr_handle = handle;
	if (vc_decal_mgr_handle != vcObjectCacheHandle)
	{
		if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
			vc_decal_mgr = 0u;
		else
		{
			vcObjectCacheHandle = vc_decal_mgr_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
			vcObjectCacheData = vc_decal_mgr;
		}
	}
	else
		vc_decal_mgr = vcObjectCacheData;
	stack = vcGameTime;
	vc_decal_mgr_2 = vc_decal_mgr;
	next_group_2 = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) <= 0)
		return;
	group_offset_2 = 0u;
	do
	{
		decal_group = vcDecalMgr_groups(vc_decal_mgr);
		group_offset = group_offset_2;
		remaining = MEM32(decal_group + group_offset + 0x1Cu);
		head = MEM32(decal_group + group_offset + 0x18u);
		decal_group += group_offset;
		remaining_2 = remaining;
		if ((int32_t)remaining > 0)
		{
			decals = vcDecalGroup_decals(decal_group);
			capacity = vcDecalGroup_capacity(decal_group);
			next_head = head;
			stack_C = remaining;
			do
			{
				if (vcDecalGroup_life_ms(decal_group) < (int32_t)(stack - MEM32((x86_srem64((uint32_t)((int32_t)next_head >> 31), next_head, capacity) << 4) + decals)))
				{
					remaining_2 = remaining_2 - 1u;
					head = x86_srem64((uint32_t)((int32_t)(head + 1u) >> 31), head + 1u, capacity);
				}
				t1 = stack_C;
				next_head++;
				stack_C = t1 - 1u;
			} while (t1 != 1u);
			vc_decal_mgr = vc_decal_mgr_2;
			remaining = remaining_2;
		}
		vcDecalGroup_head(decal_group) = head;
		vcDecalGroup_count(decal_group) = remaining;
		next_group = next_group_2 + 1u;
		next_group_2 = next_group;
		group_offset_2 = group_offset_2 + 0x34u;
	} while ((int32_t)next_group < vcDecalMgr_group_count(vc_decal_mgr));
}

/* The per-frame step of a terrain's decal manager (TerrainBuildRenderObjects): makes the decals asked
   for (DecalMgrBuildPendingDecals), retires the old (DecalMgrRetireExpired) and lists in each group's
   visible the decals whose terrain cell is in view, with their vertex count. */
uint32_t DecalMgrBuildVisibleList(uint32_t handle)
{
	uint32_t cached_handle = 0, decal_count = 0, decal_group = 0, decal_index = 0, decal_mgr_handle = 0, decal_offset = 0, decals = 0, group_offset = 0, group_offset_2 = 0, i = 0, ring_position = 0, ring_slot = 0, terrain = 0, terrain_record = 0, vc_class = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_terrain = 0, visible_vertices = 0;
	uint32_t stack = 0, decal_index_2 = 0, vc_decal_mgr_3 = 0;

	cached_handle = vcObjectCacheHandle;
	decal_mgr_handle = handle;
	decal_index = 0u;
	if (decal_mgr_handle != cached_handle)
	{
		if (decal_mgr_handle == 0u || (decal_mgr_handle & ~0xFFFFFFu) != 0u)
		{
			vc_decal_mgr = vcObjectCacheData;
			vc_decal_mgr_2 = 0u;
		}
		else
		{
			vc_class = vcClassByType(decal_mgr_handle >> 16);
			cached_handle = decal_mgr_handle;
			vcObjectCacheHandle = cached_handle;
			vc_decal_mgr = MEM32((decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_decal_mgr;
			vc_decal_mgr_2 = vc_decal_mgr;
		}
	}
	else
	{
		vc_decal_mgr = vcObjectCacheData;
		vc_decal_mgr_2 = vc_decal_mgr;
	}
	terrain = vcDecalMgr_terrain(vc_decal_mgr_2);
	vc_decal_mgr_3 = vc_decal_mgr_2;
	if (terrain != cached_handle)
	{
		if (terrain == 0u || (terrain & ~0xFFFFFFu) != 0u)
			terrain_record = 0u;
		else
		{
			vcObjectCacheHandle = terrain;
			vc_terrain = MEM32((terrain & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(terrain >> 16)));
			vcObjectCacheData = vc_terrain;
			terrain_record = vc_terrain;
		}
	}
	else
		terrain_record = vc_decal_mgr;
	DecalMgrBuildPendingDecals(decal_mgr_handle, &decal_mgr_handle, &decal_index);
	DecalMgrRetireExpired(decal_mgr_handle);
	group_offset_2 = vcDecalMgr_group_count(vc_decal_mgr_2);
	i = 0u;
	if ((int32_t)decal_index < (int32_t)group_offset_2)
	{
		group_offset_2 = 0u;
		do
		{
			MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + group_offset_2 + 0x28u) = decal_index;
			MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + group_offset_2 + 0x2Cu) = decal_index;
			group_offset_2 += 0x34u;
			i++;
		} while ((int32_t)i < vcDecalMgr_group_count(vc_decal_mgr_2));
	}
	stack = decal_index;
	if (vcDecalMgr_group_count(vc_decal_mgr_2) <= (int32_t)decal_index)
		return group_offset_2;
	decal_index_2 = decal_index;
	do
	{
		decal_group = vcDecalMgr_groups(vc_decal_mgr_2);
		group_offset = decal_index_2;
		decal_count = MEM32(decal_group + group_offset + 0x1Cu);
		decal_group += group_offset;
		if ((int32_t)decal_index < (int32_t)decal_count)
		{
			decals = vcDecalGroup_decals(decal_group);
			do
			{
				ring_position = vcDecalGroup_head(decal_group) + decal_index;
				ring_slot = x86_srem64((uint32_t)((int32_t)ring_position >> 31), ring_position, (uint32_t)vcDecalGroup_capacity(decal_group));
				decal_offset = ring_slot << 4;
				if (MEM8(MEM32(decals + decal_offset + 4u) + terrain_record + 0x22528u) != 0u)
				{
					MEM16(vcDecalGroup_visible(decal_group) + vcDecalGroup_visible_count(decal_group) * 2u) = ring_slot;
					visible_vertices = vcDecalGroup_visible_vertices(decal_group);
					vcDecalGroup_visible_count(decal_group)++;
					decals = vcDecalGroup_decals(decal_group);
					vcDecalGroup_visible_vertices(decal_group) = visible_vertices + MEM32(decals + decal_offset + 0xCu) * 3u;
				}
				decal_index++;
			} while ((int32_t)decal_index < vcDecalGroup_count(decal_group));
			vc_decal_mgr_2 = vc_decal_mgr_3;
			decal_index = 0u;
		}
		group_offset_2 = stack + 1u;
		stack = group_offset_2;
		decal_index_2 = decal_index_2 + 0x34u;
	} while ((int32_t)group_offset_2 < vcDecalMgr_group_count(vc_decal_mgr_2));
	return group_offset_2;
}

typedef volatile struct
{
	uint32_t start_out;
	uint32_t at_4[4];
	float at_14;
	float y;
	float z;
	uint32_t at_20;
	float uvs[2];
	float x;
	float y_2;
	float z_2;
	uint32_t at_38;
	float at_3C[2];
	float x_2;
	float y_3;
	float z_3;
	uint32_t at_50;
	float at_54[2];
} vcDecalMgrDraw_Locals;

/* Draws each group's visible decals with its texture and color, a new one fading in over fade_in_ms and
   an old one out over the last fade_out_ms of its life. */
void vcDecalMgrDraw(uint32_t handle, uint32_t camera)
{
	vcDecalMgrDraw_Locals *local = NULL;
	uint32_t alpha = 0, cached_handle = 0, decal = 0, decal_group = 0, decals = 0, edx = 0, fade = 0, fade_ms = 0, first_position = 0, fog_enable = 0, frame = 0, group_count = 0, made_at = 0, next_decal = 0, next_group = 0, next_triangle = 0, record = 0, ring_position = 0, second_position = 0, texture = 0, third_position = 0, triangles_drawn = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0, vc_decal_triangle = 0, vertices = 0;
	uint32_t triangles_drawn_2 = 0, next_decal_2 = 0, decal_2 = 0, next_triangle_2 = 0, vertices_2 = 0, vc_decal_mgr_3 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (vcDecalMgrDraw_Locals *)XBOX_PTR(frame);
	cached_handle = vcObjectCacheHandle;
	local->at_4[1] = vcGameTime;
	vc_decal_mgr_handle = handle;
	if (vc_decal_mgr_handle != cached_handle)
	{
		if (vc_decal_mgr_handle == 0u || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
			vc_decal_mgr_3 = 0u;
		else
		{
			vcObjectCacheHandle = vc_decal_mgr_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
			vcObjectCacheData = vc_decal_mgr;
			vc_decal_mgr_3 = vc_decal_mgr;
		}
		vc_decal_mgr_2 = vc_decal_mgr_3;
	}
	else
	{
		vc_decal_mgr_2 = vcObjectCacheData;
		vc_decal_mgr_3 = vc_decal_mgr_2;
	}
	RenderMaterialBind(0u, camera);
	fog_enable = vcRenderStates(92);
	if (LevelFogOn != 0u)
	{
		if (fog_enable != 1u)
		{
			vcRenderStates(92) = 1u;
			D3D__RenderState(92) = 1u;
			D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
		}
	}
	else if (fog_enable != 0u)
	{
		vcRenderStates(92) = 0u;
		D3D__RenderState(92) = 0u;
		D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
	}
	if (vcRenderStates(59) != 1u)
	{
		vcRenderStates(59) = 1u;
		g_ecx = 0x40304u;
		g_edx = 1u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142C73u, 0);
	}
	if (vcRenderStates(62) != 0x302u)
	{
		vcRenderStates(62) = 0x302u;
		g_ecx = 0x40344u;
		g_edx = 0x302u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142C91u, 0);
	}
	if (vcRenderStates(63) != 0x303u)
	{
		vcRenderStates(63) = 0x303u;
		g_ecx = 0x40348u;
		g_edx = 0x303u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142CAFu, 0);
	}
	if (vcRenderStates(64) != 0u)
	{
		vcRenderStates(64) = 0u;
		g_ecx = 0x4035Cu;
		g_edx = 0u;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142CC9u, 0);
	}
	t1 = vcDecalMgr_group_count(vc_decal_mgr_2);
	decal_group = vcDecalMgr_groups(vc_decal_mgr_2);
	local->at_4[0] = 0u;
	if ((int32_t)t1 <= 0)
	{
		g_esp = g_esp + 0x5Cu;
		return;
	}
	do
	{
		if ((uint32_t)vcDecalGroup_visible_count(decal_group) != 0u)
		{
			vertices = VertexBufferLockSpace(2u, vcDecalGroup_visible_vertices(decal_group), frame);
			vertices_2 = vertices;
			triangles_drawn = 0u;
			triangles_drawn_2 = 0u;
			next_decal_2 = 0u;
			if (vcDecalGroup_visible_count(decal_group) > 0)
			{
				do
				{
					decals = vcDecalGroup_decals(decal_group);
					fade_ms = vcDecalGroup_fade_out_ms(decal_group);
					decal = (uint32_t)MEM16(vcDecalGroup_visible(decal_group) + next_decal_2 * 2u) << 4;
					made_at = MEM32(decal + decals);
					decal += decals;
					edx = local->at_4[1] - made_at;
					fade = vcDecalGroup_life_ms(decal_group);
					decal_2 = decal;
					if ((int32_t)(fade - fade_ms) <= (int32_t)edx)
					{
						fade -= edx;
						fade = fade * 0xFFu;
						alpha = x86_sdiv64((uint32_t)((int32_t)fade >> 31), fade, fade_ms) << 24;
					}
					else
					{
						fade_ms = vcDecalGroup_fade_in_ms(decal_group);
						if ((int32_t)fade_ms <= (int32_t)edx)
							alpha = 0xFF000000u;
						else
						{
							fade = edx;
							fade = fade * 0xFFu;
							alpha = x86_sdiv64((uint32_t)((int32_t)fade >> 31), fade, fade_ms) << 24;
						}
					}
					next_triangle_2 = 0u;
					if ((int32_t)MEM32(decal + 0xCu) > 0)
					{
						local->at_4[3] = 0x48u;
						local->at_4[2] = frame + 0x14u;
						do
						{
							ring_position = MEM32(decal + 8u) + next_triangle_2;
							vc_decal_triangle = x86_srem64((uint32_t)((int32_t)ring_position >> 31), ring_position, (uint32_t)vcDecalMgr_triangle_capacity(vc_decal_mgr_2)) * 0x3Cu + vcDecalMgr_triangles(vc_decal_mgr_2);
							first_position = vc_decal_triangle;
							local->at_14 = Vector3_x(first_position);
							local->y = Vector3_y(first_position);
							local->z = Vector3_z(first_position);
							local->uvs[0] = vcDecalTriangle_uvs(vc_decal_triangle)[0];
							local->uvs[1] = vcDecalTriangle_uvs(vc_decal_triangle)[1];
							local->at_20 = vcDecalGroup_color(decal_group) | alpha;
							second_position = vc_decal_triangle + 0xCu;
							local->x = Vector3_x(second_position);
							local->y_2 = Vector3_y(second_position);
							local->z_2 = Vector3_z(second_position);
							local->at_3C[0] = vcDecalTriangle_uvs(vc_decal_triangle)[2];
							local->at_3C[1] = vcDecalTriangle_uvs(vc_decal_triangle)[3];
							local->at_38 = vcDecalGroup_color(decal_group) | alpha;
							third_position = vc_decal_triangle + 0x18u;
							local->x_2 = Vector3_x(third_position);
							local->y_3 = Vector3_y(third_position);
							local->z_3 = Vector3_z(third_position);
							local->at_54[0] = vcDecalTriangle_uvs(vc_decal_triangle)[4];
							local->at_54[1] = vcDecalTriangle_uvs(vc_decal_triangle)[5];
							local->at_50 = vcDecalGroup_color(decal_group) | alpha;
							x86_rep_movs32(vertices_2, local->at_4[2], local->at_4[3] >> 2);
							decal = decal_2;
							next_triangle = next_triangle_2 + 1u;
							vertices_2 = vertices_2 + 0x48u;
							vc_decal_mgr_2 = vc_decal_mgr_3;
							next_triangle_2 = next_triangle;
						} while ((int32_t)next_triangle < (int32_t)MEM32(decal + 0xCu));
					}
					triangles_drawn = triangles_drawn_2 + MEM32(decal + 0xCu);
					next_decal = next_decal_2 + 1u;
					triangles_drawn_2 = triangles_drawn;
					next_decal_2 = next_decal;
				} while ((int32_t)next_decal < vcDecalGroup_visible_count(decal_group));
			}
			texture = vcDecalGroup_texture(decal_group);
			if (texture != vcObjectCacheHandle)
			{
				if (texture == 0u || (texture & ~0xFFFFFFu) != 0u)
					record = 0u;
				else
				{
					vcObjectCacheHandle = texture;
					record = MEM32((texture & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(texture >> 16)));
					vcObjectCacheData = record;
				}
			}
			else
				record = vcObjectCacheData;
			TextureStageBind(record, 0u);
			DoNothing();
			VertexBufferSetStream(2u);
			x86_call(D3DDevice_DrawVertices, 0x00142EEEu, 3, 5u, local->start_out, triangles_drawn * 3u);
		}
		group_count = vcDecalMgr_group_count(vc_decal_mgr_2);
		next_group = local->at_4[0] + 1u;
		local->at_4[0] = next_group;
		decal_group += 0x34u;
	} while ((int32_t)next_group < (int32_t)group_count);
	g_esp = g_esp + 0x5Cu;
}

void vcDecalMgr_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcDecalMgr_Create();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcDecalMgr_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcDecalMgr_Destroy(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcDecalMgr_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcDecalMgr_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcDecalMgr_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcDecalMgr_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DecalMgrRecentAdd_entry(void)
{
	g_eax = DecalMgrRecentAdd(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DecalMgrReset_entry(void)
{
	g_eax = DecalMgrReset(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void DecalMgrSetTerrain_entry(void)
{
	DecalMgrSetTerrain(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void DecalGroupSet_entry(void)
{
	DecalGroupSet(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_esp += 4u;
}

void DecalGroupSetTexture_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DecalGroupSetTexture(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DecalMgrNoRecentDecalNear_entry(void)
{
	g_eax = DecalMgrNoRecentDecalNear(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void DecalMgrNoteRecentDecal_entry(void)
{
	g_eax = DecalMgrNoteRecentDecal(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void DecalMgrRequestDecal_entry(void)
{
	g_eax = DecalMgrRequestDecal(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SurfaceComputeAverageNormal_entry(void)
{
	SurfaceComputeAverageNormal(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void DecalBuildClipPlanes_entry(void)
{
	DecalBuildClipPlanes(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void PolygonClipToPlanes_entry(void)
{
	g_eax = PolygonClipToPlanes(ARG32(0), ARG32(1), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void DecalBuildTextureMatrix_entry(void)
{
	DecalBuildTextureMatrix(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DecalMgrAddTriangles_entry(void)
{
	g_eax = DecalMgrAddTriangles(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DecalMgrBuildPendingDecals_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t ebx_out = g_ebx;
	uint32_t edi_out = g_edi;
	DecalMgrBuildPendingDecals(ARG32(0), &ebx_out, &edi_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_ebx = ebx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void DecalMgrRetireExpired_entry(void)
{
	DecalMgrRetireExpired(ARG32(0));
	g_esp += 4u;
}

void DecalMgrBuildVisibleList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DecalMgrBuildVisibleList(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcDecalMgrDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcDecalMgrDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
