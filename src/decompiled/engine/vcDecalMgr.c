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
uint32_t vcDecalMgr_Create(uint32_t edx)
{
	uint8_t edx_2 = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_3 = 0, esi = 0, ignored = 0, size = 0;

	size = 0x30u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF3Du, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	ebx = 0u;
	size = 0x34u;
	count = 8u;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	MEM32(esi + 0x2Cu) = 0u;
	MEM32(esi) = 8u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF59u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	size = 0x3Cu;
	count = 0x9C4u;
	MEM32(esi + 4u) = eax;
	MEM32(esi + 8u) = 0x9C4u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF6Fu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	size = 0x14u;
	count = 0x10u;
	MEM32(esi + 0xCu) = eax;
	MEM32(esi + 0x1Cu) = 0u;
	MEM32(esi + 0x18u) = 0x10u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF85u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	size = 0x14u;
	count = 0x30u;
	MEM32(esi + 0x20u) = eax;
	MEM32(esi + 0x24u) = 0x30u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF98u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	edi = eax;
	ecx = (MEM32(esi + 0x24u) * 5u) << 2;
	edx_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	MEM32(esi + 0x28u) = edi;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
	edi = MEM32(esi + 0xCu);
	ecx = MEM32(esi + 8u) * 0x3Cu;
	edx_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, edx_2 & 3u);
	edi = MEM32(esi + 0x20u);
	ecx = (MEM32(esi + 0x18u) * 5u) << 2;
	edx_3 = ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
	ebp = 0u;
	if ((int32_t)MEM32(esi) <= 0)
	{
		eax = esi;
		return eax;
	}
	do
	{
		size = 2u;
		count = 0x64u;
		MEM32(MEM32(esi + 4u) + ebx + 0x28u) = 0x64u;
		g_edx = edx_3;
		x86_call(crt_calloc, 0x00130014u, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx_3 = g_edx;
		MEM32(MEM32(esi + 4u) + ebx + 0x30u) = eax;
		MEM32(MEM32(esi + 4u) + ebx + 0x18u) = 0u;
		MEM32(MEM32(esi + 4u) + ebx + 0x1Cu) = 0u;
		edx_3 = MEM32(esi + 4u);
		size = 0x10u;
		count = 0x64u;
		MEM32(edx_3 + ebx + 0x20u) = 0x64u;
		g_edx = edx_3;
		x86_call(crt_calloc, 0x0013003Au, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx_3 = g_edx;
		MEM32(MEM32(esi + 4u) + ebx + 0x24u) = eax;
		edx_3 = MEM32(esi + 4u);
		edi = MEM32(edx_3 + ebx + 0x24u);
		ecx = MEM32(edx_3 + ebx + 0x20u) << 4;
		edx_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_stos32(edi, 0u, ecx);
		x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
		MEM32(ebx + MEM32(esi + 4u)) = 0u;
		MEM32(MEM32(esi + 4u) + ebx + 0x10u) = 0xFFFFFFu;
		MEM32(MEM32(esi + 4u) + ebx + 8u) = 0x7D0u;
		MEM32(MEM32(esi + 4u) + ebx + 4u) = 0x2710u;
		MEM32(MEM32(esi + 4u) + ebx + 0xCu) = 0xFAu;
		edx_3 = MEM32(esi + 4u);
		MEM32(edx_3 + ebx + 0x14u) = 0x40A00000u;
		ebx += 0x34u;
		ebp++;
	} while ((int32_t)ebp < (int32_t)MEM32(esi));
	eax = esi;
	return eax;
}

/* The vcDecalMgr class destroy: lets go of each group object, frees each group arrays and the shared
   pools, then the manager. */
uint32_t vcDecalMgr_Destroy(uint32_t object)
{
	uint32_t decal_spot = 0, eax = 0, ebx = 0, edi = 0, edx = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ptr = 0, requests = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_triangle = 0;

	vc_decal_mgr = object;
	ebx = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) > 0)
	{
		edi = 0u;
		do
		{
			eax = MEM32(edi + vcDecalMgr_groups(vc_decal_mgr));
			if (eax != 0u)
			{
				handle = eax;
				x86_call(vcObjectRelease_entry, 0x001300E1u, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
			}
			edx = MEM32(vcDecalMgr_groups(vc_decal_mgr) + edi + 0x30u);
			ptr = edx;
			g_edx = edx;
			x86_call(crt_free, 0x001300F1u, 1, ptr);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			ptr = MEM32(vcDecalMgr_groups(vc_decal_mgr) + edi + 0x24u);
			g_edx = edx;
			x86_call(crt_free, 0x001300FEu, 1, ptr);
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			ebx++;
			edi += 0x34u;
		} while ((int32_t)ebx < vcDecalMgr_group_count(vc_decal_mgr));
	}
	edx = vcDecalMgr_triangles(vc_decal_mgr);
	vc_decal_triangle = edx;
	g_edx = edx;
	x86_call(crt_free, 0x00130115u, 1, vc_decal_triangle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	groups = vcDecalMgr_groups(vc_decal_mgr);
	g_edx = edx;
	x86_call(crt_free, 0x0013011Eu, 1, groups);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	requests = vcDecalMgr_requests(vc_decal_mgr);
	g_edx = edx;
	x86_call(crt_free, 0x00130127u, 1, requests);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx = vcDecalMgr_recent(vc_decal_mgr);
	decal_spot = edx;
	g_edx = edx;
	x86_call(crt_free, 0x00130130u, 1, decal_spot);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	vc_decal_mgr_2 = vc_decal_mgr;
	g_edx = edx;
	x86_call(crt_free, 0x00130136u, 1, vc_decal_mgr_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* The vcDecalMgr class collect: collects the terrain the decals lie on (+0x2C) and each group's object
   (vcObjectCollectChanged), and hands back the changed bits with theirs. */
uint32_t vcDecalMgr_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, handle = 0, list_2 = 0, terrain = 0, vc_decal_mgr = 0;
	uint32_t saved_list = 0, saved_changed = 0;

	saved_changed = changed;
	saved_list = list;
	vc_decal_mgr = object;
	list_2 = list;
	terrain = vcDecalMgr_terrain(vc_decal_mgr);
	eax = x86_call(vcObjectCollectChanged_entry, 0x00130155u, 2, terrain, list_2);
	ebp = saved_changed | eax;
	edi = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) <= 0)
	{
		eax = ebp;
		return eax;
	}
	ebx = 0u;
	do
	{
		list_2 = saved_list;
		handle = MEM32(vcDecalMgr_groups(vc_decal_mgr) + ebx);
		eax = x86_call(vcObjectCollectChanged_entry, 0x00130181u, 2, handle, list_2);
		ebp |= eax;
		edi++;
		ebx += 0x34u;
	} while ((int32_t)edi < vcDecalMgr_group_count(vc_decal_mgr));
	eax = ebp;
	return eax;
}

/* The vcDecalMgr size in bytes: its groups, the shared pools and the groups arrays, plus the sizes of
   the group objects when asked with the children. */
uint32_t vcDecalMgr_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, group_count = 0, handle = 0, vc_decal_mgr = 0, what_2 = 0;
	uint32_t saved_what = 0;
	uint32_t t1 = 0;

	saved_what = what;
	vc_decal_mgr = object;
	group_count = vcDecalMgr_group_count(vc_decal_mgr);
	edi = group_count * 0x34u + (vcDecalMgr_triangle_capacity(vc_decal_mgr) * 3u + vcDecalMgr_recent_capacity(vc_decal_mgr) + vcDecalMgr_request_capacity(vc_decal_mgr)) * 5u * 4u + 0x30u;
	if ((int32_t)group_count > 0)
	{
		eax = vcDecalMgr_groups(vc_decal_mgr) + 0x20u;
		ebx = group_count;
		do
		{
			ecx = MEM32(eax) * 9u;
			eax += 0x34u;
			t1 = ebx;
			ebx = t1 - 1u;
			edi += ecx * 2u;
		} while (t1 != 1u);
	}
	if (what != 0u)
	{
		ebx = 0u;
		if ((int32_t)group_count > 0)
		{
			ebp = 0u;
			do
			{
				what_2 = saved_what;
				handle = MEM32(vcDecalMgr_groups(vc_decal_mgr) + ebp);
				eax = x86_call(vcObjectGetSize_entry, 0x00130201u, 2, handle, what_2);
				edi += eax;
				ebx++;
				ebp += 0x34u;
			} while ((int32_t)ebx < vcDecalMgr_group_count(vc_decal_mgr));
		}
	}
	eax = edi;
	return eax;
}

/* Records a decal just asked for (its place, group and time) in a free place of the manager's recent
   list; says whether there was one. */
uint32_t DecalMgrRecentAdd(uint32_t object, uint32_t position, uint32_t size, uint32_t time)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, object_2 = 0, vector3 = 0;

	object_2 = object;
	esi = MEM32(object_2 + 0x24u);
	eax = 0u;
	if ((int32_t)esi <= 0)
	{
		eax = 0u;
		return eax;
	}
	edi = MEM32(object_2 + 0x28u);
	edx = edi + 0x10u;
	while (MEM32(edx) != 0u)
	{
		eax++;
		edx += 0x14u;
		if ((int32_t)esi <= (int32_t)eax)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = (eax * 5u) << 2;
	MEM32(edi + eax + 0x10u) = time;
	vector3 = position;
	MEM32(eax + MEM32(object_2 + 0x28u)) = Vector3_x_BITS(vector3);
	MEM32(eax + MEM32(object_2 + 0x28u) + 4u) = Vector3_y_BITS(vector3);
	MEM32(eax + MEM32(object_2 + 0x28u) + 8u) = Vector3_z_BITS(vector3);
	MEM32(eax + MEM32(object_2 + 0x28u) + 0xCu) = size;
	eax = 1u;
	return eax;
}

/* Empties a decal manager (its recent list, requests, triangles and every group's ring of 100 decals)
   and sets the terrain its decals lie on (TerrainDecalsReset). */
uint32_t DecalMgrReset(uint32_t decal_mgr, uint32_t terrain)
{
	uint8_t ebp_2 = 0, esi = 0;
	uint32_t decal_mgr_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0;

	decal_mgr_2 = decal_mgr;
	ebp = 0u;
	if (decal_mgr_2 != vcObjectCacheHandle)
	{
		if (decal_mgr_2 == ebp || (decal_mgr_2 & ~0xFFFFFFu) != 0u)
			edx = 0u;
		else
		{
			vcObjectCacheHandle = decal_mgr_2;
			eax = MEM32((decal_mgr_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(decal_mgr_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			edx = eax;
		}
	}
	else
		edx = vcObjectCacheData;
	edi = MEM32(edx + 0x28u);
	MEM32(edx + 0x2Cu) = terrain;
	ecx = (MEM32(edx + 0x24u) * 5u) << 2;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	MEM32(edx + 0x18u) = 0x10u;
	MEM32(edx + 0x10u) = ebp;
	MEM32(edx + 0x14u) = ebp;
	MEM32(edx + 0x1Cu) = ebp;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
	edi = MEM32(edx + 0xCu);
	ecx = MEM32(edx + 8u) * 0x3Cu;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, esi & 3u);
	edi = MEM32(edx + 0x20u);
	ecx = (MEM32(edx + 0x18u) * 5u) << 2;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(edi, 0u, ecx);
	x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
	eax = MEM32(edx);
	ebx = 0u;
	if ((int32_t)eax <= (int32_t)ebp)
		return eax;
	esi_2 = 0u;
	for (;;)
	{
		MEM32(MEM32(edx + 4u) + esi_2 + 0x28u) = 0x64u;
		MEM32(MEM32(edx + 4u) + esi_2 + 0x18u) = ebp;
		MEM32(MEM32(edx + 4u) + esi_2 + 0x1Cu) = ebp;
		MEM32(MEM32(edx + 4u) + esi_2 + 0x20u) = 0x64u;
		eax = MEM32(edx + 4u);
		edi = MEM32(eax + esi_2 + 0x24u);
		ecx = MEM32(eax + esi_2 + 0x20u) << 4;
		ebp_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_stos32(edi, 0u, ecx);
		x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
		eax = MEM32(edx);
		esi_2 += 0x34u;
		ebx++;
		if ((int32_t)eax <= (int32_t)ebx)
			break;
		ebp = 0u;
	}
	return eax;
}

/* Sets the terrain a decal manager puts its decals on (vcDecalMgr.terrain). */
void DecalMgrSetTerrain(uint32_t decal_mgr, uint32_t terrain)
{
	uint32_t decal_mgr_2 = 0, eax = 0;

	decal_mgr_2 = decal_mgr;
	if (decal_mgr_2 == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x2Cu) = terrain;
		return;
	}
	if (decal_mgr_2 == 0u || (decal_mgr_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x2Cu) = terrain;
		return;
	}
	vcObjectCacheHandle = decal_mgr_2;
	eax = MEM32((decal_mgr_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(decal_mgr_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x2Cu) = terrain;
}

/* Sets a decal group's color, how long its decals take to fade out and in (fade_out_ms, fade_in_ms), how
   long they last (life_ms) and their size: vcTerrain_Create sets its three scorch groups with it. */
void DecalGroupSet(uint32_t decal_mgr, uint32_t group, uint32_t color, uint32_t arg3, uint32_t arg4, uint32_t life_ms, uint32_t size)
{
	uint32_t decal_mgr_2 = 0, eax = 0, ecx = 0;

	decal_mgr_2 = decal_mgr;
	if (decal_mgr_2 != vcObjectCacheHandle)
	{
		if (decal_mgr_2 == 0u || (decal_mgr_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vcObjectCacheHandle = decal_mgr_2;
			eax = MEM32((decal_mgr_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(decal_mgr_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ecx = eax;
		}
	}
	else
		ecx = vcObjectCacheData;
	eax = group * 0x34u + MEM32(ecx + 4u);
	MEM32(eax + 0x10u) = color & 0xFFFFFFu;
	MEM32(eax + 8u) = arg3;
	MEM32(eax + 4u) = life_ms;
	MEM32(eax + 0x14u) = size;
	MEM32(eax + 0xCu) = arg4;
}

/* Gives a decal group its texture, taking a reference on it: vcTerrain_Create gives its three groups
   FxScorch03, FxScorch04 and FxScorch05. */
void DecalGroupSetTexture(uint32_t decal_mgr, uint32_t group, uint32_t texture)
{
	uint32_t decal_mgr_2 = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	decal_mgr_2 = decal_mgr;
	if (decal_mgr_2 != vcObjectCacheHandle)
	{
		if (decal_mgr_2 == 0u || (decal_mgr_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = decal_mgr_2;
			eax = MEM32((decal_mgr_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(decal_mgr_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	handle = texture;
	esi = group * 0x34u + MEM32(eax + 4u);
	x86_call(vcObjectAddRef_entry, 0x0013082Du, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(esi) = eax;
}

/* Says whether no decal of the group was asked for within the squared distance of the point in the last
   250 ms, freeing the older entries of the group as it looks. */
uint32_t DecalMgrNoRecentDecalNear(uint32_t object, uint32_t position, uint32_t size, uint32_t time, uint32_t distance_squared)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, position_2 = 0, time_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = object;
	esi = stack_200000;
	edi = 0u;
	if ((int32_t)MEM32(esi + 0x24u) <= 0)
	{
		eax = 1u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	time_2 = time;
	edx = 0u;
	for (;;)
	{
		eax = MEM32(esi + 0x28u);
		ecx = MEM32(eax + edx + 0x10u);
		eax += edx;
		if (ecx != 0u && size == MEM32(eax + 0xCu))
		{
			if ((int32_t)(time_2 - ecx) >= 0xFA)
				MEM32(eax + 0x10u) = 0u;
			else
			{
				stack_14 = eax;
				stack_200000 = g_esp;
				position_2 = position;
				ecx = stack_14;
				eax = stack_200000;
				f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(ecx + 4u));
				t1 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				stack_200000 = g_esp;
				stack_14 = g_esp;
				ebx = stack_14;
				ecx = stack_200000;
				t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
				stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
				if (x87_float(stack) < x87_float(distance_squared))
					break;
			}
		}
		edi++;
		edx += 0x14u;
		if ((int32_t)MEM32(esi + 0x24u) <= (int32_t)edi)
		{
			eax = 1u;
			g_esp = g_esp + 0xCu;
			return eax;
		}
	}
	eax = 0u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Unless a decal of the group was asked for within half its size of the point in the last 250 ms
   (DecalMgrNoRecentDecalNear), records this one (DecalMgrRecentAdd); says whether it did. */
uint32_t DecalMgrNoteRecentDecal(uint32_t handle, uint32_t position, uint32_t size)
{
	uint32_t carry = 0;
	uint32_t distance_squared = 0, eax = 0, esi = 0, handle_2 = 0, object = 0, position_2 = 0, size_2 = 0, time = 0;
	double f0 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	size_2 = size;
	position_2 = position;
	f0 = x87_round(FLOAT_AT(size_2 * 0x34u + MEM32(esi + 4u) + 0x14u) * 0.5);
	distance_squared = float_to_bits((float)x87_round(f0 * f0));
	time = vcGameTime;
	size = size_2;
	position = position_2;
	object = esi;
	eax = DecalMgrNoRecentDecalNear(object, position, size, time, distance_squared);
	if (eax == 0u)
		return eax;
	time = vcGameTime;
	size = size_2;
	position = position_2;
	object = esi;
	eax = DecalMgrRecentAdd(object, position, size, time);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Queues a decal (position and group) in the terrain's decal manager, unless one was asked for nearby
   just now or the queue is full. */
uint32_t DecalMgrRequestDecal(uint32_t handle, uint32_t position, uint32_t size)
{
	uint32_t eax = 0, edx = 0, esi = 0, size_2 = 0, vector3 = 0, vector3_2 = 0;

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
	if (MEM32(esi + 0x1Cu) != MEM32(esi + 0x18u))
	{
		size_2 = size;
		vector3 = position;
		size = size_2;
		vector3_2 = vector3;
		handle = eax;
		eax = DecalMgrNoteRecentDecal(handle, vector3_2, size);
		if (eax != 0u)
		{
			MEM32(MEM32(esi + 0x20u) + MEM32(esi + 0x1Cu) * 5u * 4u) = Vector3_x_BITS(vector3);
			MEM32(MEM32(esi + 0x20u) + MEM32(esi + 0x1Cu) * 5u * 4u + 4u) = Vector3_y_BITS(vector3);
			MEM32(MEM32(esi + 0x20u) + MEM32(esi + 0x1Cu) * 5u * 4u + 8u) = Vector3_z_BITS(vector3);
			eax = MEM32(esi + 0x20u);
			MEM32(eax + MEM32(esi + 0x1Cu) * 5u * 4u + 0xCu) = size_2;
			MEM32(esi + 0x1Cu) = MEM32(esi + 0x1Cu) + 1u;
		}
	}
	return eax;
}

/* Averages the normals of the two triangles of every terrain cell in a block of columns and rows: the
   way a decal there faces. */
void SurfaceComputeAverageNormal(uint32_t ebp, uint32_t normal, uint32_t handle, uint32_t first_column, uint32_t first_row, uint32_t last_column, uint32_t last_row, uint32_t *p_ebx, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t column = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle_2 = 0, row = 0, triangle_a = 0, triangle_b = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = normal;
	MEM32(g_esp + 8u) = handle;
	MEM32(g_esp + 0xCu) = first_column;
	MEM32(g_esp + 0x10u) = first_row;
	MEM32(g_esp + 0x14u) = last_column;
	MEM32(g_esp + 0x18u) = last_row;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x60u;
	eax = MEM32(ebp_2 + 0x68u);
	MEM32(eax) = 0u;
	MEM32(eax + 4u) = 0u;
	MEM32(eax + 8u) = 0u;
	eax = MEM32(ebp_2 + 0x74u);
	MEM32(ebp_2 + 0x38u) = 0u;
	t1 = MEM32(ebp_2 + 0x7Cu);
	g_esp = g_esp - 0xD0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	MEM32(ebp_2 + 0x74u) = eax;
	if ((int32_t)eax <= (int32_t)t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_esi;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_edi;
		edi = MEM32(ebp_2 + 0x78u);
		do
		{
			esi = MEM32(ebp_2 + 0x70u);
			if ((int32_t)esi <= (int32_t)edi)
			{
				MEM32(ebp_2 - 0x58u) = ebp_2 - 4u;
				MEM32(ebp_2 - 0x50u) = ebp_2 - 0x10u;
				MEM32(ebp_2 - 0x54u) = ebp_2 + 0x3Cu;
				MEM32(ebp_2 - 0x44u) = ebp_2 - 4u;
				MEM32(ebp_2 - 0x68u) = ebp_2 + 8u;
				MEM32(ebp_2 - 0x60u) = ebp_2 + 0x48u;
				MEM32(ebp_2 - 0x24u) = ebp_2 + 0x3Cu;
				MEM32(ebp_2 - 0x64u) = ebp_2 + 0x48u;
				MEM32(ebp_2 - 0x1Cu) = ebp_2 + 0x54u;
				MEM32(ebp_2 - 0x2Cu) = ebp_2 + 0x54u;
				MEM32(ebp_2 - 0x4Cu) = ebp_2 + 0x54u;
				MEM32(ebp_2 - 0x34u) = ebp_2 + 0x14u;
				MEM32(ebp_2 - 0x5Cu) = ebp_2 + 0x3Cu;
				MEM32(ebp_2 - 0x14u) = ebp_2 + 0x20u;
				MEM32(ebp_2 - 0x40u) = ebp_2 + 0x2Cu;
				MEM32(ebp_2 - 0x3Cu) = ebp_2 + 0x48u;
				MEM32(ebp_2 - 0x48u) = ebp_2 + 0x20u;
				MEM32(ebp_2 - 0x20u) = ebp_2 + 0x48u;
				MEM32(ebp_2 - 0x18u) = ebp_2 + 0x54u;
				MEM32(ebp_2 - 0x28u) = ebp_2 + 0x3Cu;
				MEM32(ebp_2 - 0x30u) = ebp_2 + 0x54u;
				edx = MEM32(ebp_2 + 0x38u);
				MEM32(ebp_2 - 0x38u) = ebp_2 + 0x54u;
				MEM32(ebp_2 + 0x38u) = edx + (edi - esi) * 2u + 2u;
				do
				{
					eax = MEM32(ebp_2 + 0x74u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 + 0x14u;
					ecx = MEM32(ebp_2 + 0x6Cu);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 - 0x10u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					handle_2 = MEM32(g_esp);
					column = MEM32(g_esp + 4u);
					row = MEM32(g_esp + 8u);
					triangle_a = MEM32(g_esp + 0xCu);
					triangle_b = MEM32(g_esp + 0x10u);
					TerrainCellComputeCornerPoints(handle_2, column, row, triangle_a, triangle_b);
					ebx_2 = MEM32(ebp_2 - 0x58u);
					ecx = MEM32(ebp_2 - 0x50u);
					eax = MEM32(ebp_2 - 0x54u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t2;
					ebx_2 = MEM32(ebp_2 - 0x44u);
					ecx = MEM32(ebp_2 - 0x68u);
					eax = MEM32(ebp_2 - 0x60u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t3 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t3;
					ebx_2 = MEM32(ebp_2 - 0x24u);
					ecx = MEM32(ebp_2 - 0x64u);
					eax = MEM32(ebp_2 - 0x1Cu);
					f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
					f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax) = (float)f0;
					ebx_2 = MEM32(ebp_2 - 0x4Cu);
					t4 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
					f0 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
					g_esp = g_esp + 0x14u;
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t5 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
						t6 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
						t7 = x87_round(f3 * FLOAT_AT(ebx_2));
						MEMF(ebx_2 + 8u) = (float)t5;
						MEMF(ebx_2 + 4u) = (float)t6;
						MEMF(ebx_2) = (float)t7;
						MEMF(ebp_2 - 0x6Cu) = (float)f0;
					}
					else
						MEMF(ebp_2 - 0x6Cu) = (float)f0;
					ebx_2 = MEM32(ebp_2 + 0x68u);
					ecx = MEM32(ebp_2 - 0x2Cu);
					eax = MEM32(ebp_2 + 0x68u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
					t8 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t8;
					ebx_2 = MEM32(ebp_2 - 0x14u);
					ecx = MEM32(ebp_2 - 0x34u);
					eax = MEM32(ebp_2 - 0x5Cu);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t9 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t9;
					ebx_2 = MEM32(ebp_2 - 0x48u);
					ecx = MEM32(ebp_2 - 0x40u);
					eax = MEM32(ebp_2 - 0x3Cu);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t10 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t10;
					ebx_2 = MEM32(ebp_2 - 0x28u);
					ecx = MEM32(ebp_2 - 0x20u);
					eax = MEM32(ebp_2 - 0x18u);
					f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
					f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax) = (float)f0;
					ebx_2 = MEM32(ebp_2 - 0x30u);
					t11 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
					f0 = x87_round(t11 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t12 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
						t13 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
						t14 = x87_round(f3 * FLOAT_AT(ebx_2));
						MEMF(ebx_2 + 8u) = (float)t12;
						MEMF(ebx_2 + 4u) = (float)t13;
						MEMF(ebx_2) = (float)t14;
						MEMF(ebp_2 - 0x70u) = (float)f0;
					}
					else
						MEMF(ebp_2 - 0x70u) = (float)f0;
					ebx_2 = MEM32(ebp_2 + 0x68u);
					ecx = MEM32(ebp_2 - 0x38u);
					eax = MEM32(ebp_2 + 0x68u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
					t15 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t15;
					esi++;
				} while ((int32_t)esi <= (int32_t)edi);
			}
			ecx = MEM32(ebp_2 + 0x7Cu);
			eax = MEM32(ebp_2 + 0x74u) + 1u;
			MEM32(ebp_2 + 0x74u) = eax;
		} while ((int32_t)eax <= (int32_t)ecx);
		*p_edi = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_esi = MEM32(g_esp);
		g_esp = g_esp + 4u;
	}
	MEMF(ebp_2 + 0x7Cu) = (float)x87_round(1.0 / (double)(int32_t)MEM32(ebp_2 + 0x38u));
	ebx_2 = MEM32(ebp_2 + 0x68u);
	eax = MEM32(ebp_2 + 0x68u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x7Cu));
	t16 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x7Cu));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x7Cu));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t16;
	ebx_2 = MEM32(ebp_2 + 0x68u);
	t17 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
	f0 = x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
	if (!(0.0f >= f0))
	{
		f0 = x87_round(sqrt(f0));
		f1 = x87_round(1.0 / f0);
		f3 = f1;
		t18 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
		t19 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
		t20 = x87_round(f3 * FLOAT_AT(ebx_2));
		MEMF(ebx_2 + 8u) = (float)t18;
		MEMF(ebx_2 + 4u) = (float)t19;
		MEMF(ebx_2) = (float)t20;
		MEMF(ebp_2 + 0x7Cu) = (float)f0;
	}
	else
		MEMF(ebp_2 + 0x7Cu) = (float)f0;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2 + 0x60u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	*p_ebx = ebx_2;
}

/* Makes the four planes that cut the terrain's triangles to a decal: the sides of the square of its size
   around its place, turned to the surface's normal. */
void DecalBuildClipPlanes(uint32_t ebp, uint32_t planes, uint32_t start, uint32_t direction, uint32_t size)
{
	uint32_t direction_2 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, matrix = 0, plane = 0, point_a = 0, point_b = 0, point_c = 0;
	uint32_t stack_C8 = 0, stack_CC = 0, saved_size = 0, saved_direction = 0, saved_start = 0, saved_planes = 0;
	uint32_t t7 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0xC4u;
	saved_planes = planes;
	saved_start = start;
	saved_direction = direction;
	saved_size = size;
	direction_2 = direction;
	matrix = g_esp + 0x40u;
	OrthonormalBasisBuildFromDirection(matrix, direction_2, &ignored, &ignored_2, &ebp);
	eax = MEM32(g_esp + 0x4Cu);
	ecx = MEM32(g_esp + 0x58u);
	MEM32(g_esp + 0x1Cu) = MEM32(g_esp + 0x40u);
	edx = MEM32(g_esp + 0x44u);
	MEM32(g_esp + 0x20u) = eax;
	eax = MEM32(g_esp + 0x50u);
	MEM32(g_esp + 0x24u) = ecx;
	ecx = MEM32(g_esp + 0x5Cu);
	MEM32(g_esp + 0x28u) = edx;
	edx = MEM32(g_esp + 0x48u);
	MEM32(g_esp + 0x2Cu) = eax;
	eax = MEM32(g_esp + 0x54u);
	MEM32(g_esp + 0x30u) = ecx;
	ecx = MEM32(g_esp + 0x60u);
	MEM32(g_esp + 0x34u) = edx;
	MEM32(g_esp + 0x38u) = eax;
	MEM32(g_esp + 0x3Cu) = ecx;
	stack_C8 = g_esp + 0x28u;
	stack_CC = g_esp + 0x1Cu;
	MEM32(g_esp + 0x18u) = g_esp;
	ebx = stack_CC;
	ecx = stack_C8;
	eax = MEM32(g_esp + 0x18u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_C8 = g_esp + 0x28u;
	MEM32(g_esp + 0x18u) = g_esp + 0x1Cu;
	stack_CC = g_esp + 0xCu;
	ebx = MEM32(g_esp + 0x18u);
	ecx = stack_C8;
	eax = stack_CC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	stack_C8 = g_esp;
	stack_CC = g_esp + 0x64u;
	ebx = stack_C8;
	eax = stack_CC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(saved_size));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(saved_size));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(saved_size));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	stack_C8 = g_esp + 0xCu;
	stack_CC = g_esp + 0x70u;
	ebx = stack_C8;
	eax = stack_CC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(saved_size));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(saved_size));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(saved_size));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	edx = g_esp + 0x64u;
	MEMF(g_esp + 0x7Cu) = (float)-FLOAT_AT(g_esp + 0x64u);
	esi = 4u;
	MEMF(g_esp + 0x80u) = (float)-FLOAT_AT(g_esp + 0x68u);
	MEMF(g_esp + 0x84u) = (float)-FLOAT_AT(g_esp + 0x6Cu);
	MEMF(g_esp + 0x88u) = (float)-FLOAT_AT(g_esp + 0x70u);
	MEMF(g_esp + 0x8Cu) = (float)-FLOAT_AT(g_esp + 0x74u);
	MEMF(g_esp + 0x90u) = (float)-FLOAT_AT(g_esp + 0x78u);
	do
	{
		stack_C8 = edx;
		stack_CC = edx;
		ebx = stack_C8;
		ecx = saved_start;
		eax = stack_CC;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		stack_C8 = edx;
		stack_CC = edx + 0x30u;
		ebx = stack_C8;
		ecx = saved_direction;
		eax = stack_CC;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t6;
		edx += 0xCu;
		t7 = esi;
		esi = t7 - 1u;
	} while (t7 != 1u);
	esi = saved_planes;
	point_c = g_esp + 0x94u;
	point_b = g_esp + 0x70u;
	point_a = g_esp + 0x64u;
	plane = esi;
	ebp = VectorComputeCrossAndDot(ebp, plane, point_a, point_b, point_c);
	point_c = g_esp + 0xA0u;
	point_b = g_esp + 0x7Cu;
	point_a = g_esp + 0x70u;
	plane = esi + 0x10u;
	ebp = VectorComputeCrossAndDot(ebp, plane, point_a, point_b, point_c);
	point_c = g_esp + 0xACu;
	point_b = g_esp + 0x88u;
	point_a = g_esp + 0x7Cu;
	plane = esi + 0x20u;
	ebp = VectorComputeCrossAndDot(ebp, plane, point_a, point_b, point_c);
	point_c = g_esp + 0xB8u;
	point_b = g_esp + 0x64u;
	point_a = g_esp + 0x88u;
	plane = esi + 0x30u;
	VectorComputeCrossAndDot(ebp, plane, point_a, point_b, point_c);
	g_esp = g_esp + 0xC4u;
}

/* Clips a vertex list against a set of planes, keeping vertices on the positive side and calling
   LinePlaneIntersect to compute edge intersections, and returns the new vertex count. */
void PolygonClipToPlanes(uint32_t count, uint32_t vertices, uint32_t arg2, uint32_t clipped, uint32_t plane_count, uint32_t planes, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint8_t eax = 0, ebx_2 = 0;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_3 = 0, ecx = 0, edi_2 = 0, edx = 0, end = 0, esi_2 = 0, intersection = 0, plane = 0, start = 0;
	uint32_t t3 = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = count;
	MEM32(g_esp + 8u) = vertices;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = clipped;
	MEM32(g_esp + 0x14u) = plane_count;
	MEM32(g_esp + 0x18u) = planes;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	edx = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 0x1C4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 0xCu);
	ecx = (edx * 3u) << 2;
	eax = (uint8_t)ecx;
	ecx = ecx >> 2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = g_esp + 0x110u;
	x86_rep_movs32(edi_2, esi_2, ecx);
	x86_rep_movs8(edi_2 + ecx * 4u, esi_2 + ecx * 4u, 0u);
	ecx = MEM32(ebp_2 + 0x18u);
	if ((int32_t)ecx > 0)
	{
		MEM32(g_esp + 0x48u) = g_esp + 0x50u;
		eax_2 = MEM32(ebp_2 + 0x1Cu) + 0xCu;
		MEM32(g_esp + 0x28u) = eax_2;
		MEM32(g_esp + 0x2Cu) = ecx;
		do
		{
			ecx = (edx * 3u) << 2;
			ebx_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			esi_2 = g_esp + 0x110u;
			edi_2 = g_esp + 0x50u;
			x86_rep_movs32(edi_2, esi_2, ecx);
			x86_rep_movs8(edi_2 + ecx * 4u, esi_2 + ecx * 4u, 0u);
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x24u) = eax_2 - 0xCu;
			ebx_3 = MEM32(g_esp + 0x24u);
			ecx = MEM32(g_esp + 0x48u);
			t1 = x87_round(FLOAT_AT(ebx_3 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x44u) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_3 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_3) * FLOAT_AT(ecx))));
			ecx = 0u;
			f0 = x87_round(FLOAT_AT(g_esp + 0x44u) - FLOAT_AT(eax_2));
			MEM32(g_esp + 0x20u) = 0u;
			MEMF(g_esp + 0x18u) = (float)f0;
			if ((int32_t)edx > 0)
			{
				MEM32(g_esp + 0x4Cu) = edx - 1u;
				MEM32(g_esp + 0x1Cu) = g_esp + 0x118u;
				MEM32(g_esp + 0x14u) = g_esp + 0x114u;
				edi_2 = g_esp + 0x110u;
				esi_2 = g_esp + 0x50u;
				for (;;)
				{
					if (FLOAT_AT(g_esp + 0x18u) >= -0.0001f)
					{
						ebx_3 = MEM32(g_esp + 0x14u);
						MEM32(edi_2) = MEM32(esi_2);
						MEM32(ebx_3) = MEM32(esi_2 + 4u);
						eax_2 = MEM32(g_esp + 0x1Cu);
						MEM32(eax_2) = MEM32(esi_2 + 8u);
						MEM32(g_esp + 0xCu) = MEM32(g_esp + 0xCu) + 1u;
						edi_2 += 0xCu;
						MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x14u) + 0xCu;
						MEM32(g_esp + 0x1Cu) = eax_2 + 0xCu;
					}
					if (ecx != MEM32(g_esp + 0x4Cu))
						eax_2 = ecx + 1u;
					else
						eax_2 = 0u;
					eax_2 = g_esp + eax_2 * 3u * 4u + 0x50u;
					MEM32(g_esp + 0x40u) = eax_2;
					MEM32(g_esp + 0x10u) = eax_2;
					ebx_3 = MEM32(g_esp + 0x24u);
					ecx = MEM32(g_esp + 0x10u);
					t2 = x87_round(FLOAT_AT(ebx_3 + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(g_esp + 0x3Cu) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_3 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_3) * FLOAT_AT(ecx))));
					MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(g_esp + 0x3Cu) - FLOAT_AT(MEM32(g_esp + 0x28u)));
					if ((FLOAT_AT(g_esp + 0x18u) >= 0.0001f && FLOAT_AT(g_esp + 0x10u) <= -0.0001f) || (FLOAT_AT(g_esp + 0x18u) <= -0.0001f && FLOAT_AT(g_esp + 0x10u) >= 0.0001f))
					{
						edx = MEM32(g_esp + 0x40u);
						eax_2 = MEM32(g_esp + 0x24u);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = esi_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax_2;
						ecx = g_esp + 0x3Cu;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						intersection = MEM32(g_esp);
						plane = MEM32(g_esp + 4u);
						start = MEM32(g_esp + 8u);
						end = MEM32(g_esp + 0xCu);
						eax_2 = LinePlaneIntersect(intersection, plane, start, end);
						g_esp = g_esp + 0x10u;
						if (eax_2 != 0u)
						{
							eax_2 = MEM32(g_esp + 0x14u);
							ecx = MEM32(g_esp + 0x34u);
							MEM32(edi_2) = MEM32(g_esp + 0x30u);
							edx = MEM32(g_esp + 0x38u);
							MEM32(eax_2) = ecx;
							ecx = MEM32(g_esp + 0x1Cu);
							MEM32(ecx) = edx;
							edi_2 += 0xCu;
							MEM32(g_esp + 0xCu) = MEM32(g_esp + 0xCu) + 1u;
							MEM32(g_esp + 0x14u) = eax_2 + 0xCu;
							MEM32(g_esp + 0x1Cu) = ecx + 0xCu;
						}
						edx = MEM32(ebp_2 + 8u);
					}
					MEM32(g_esp + 0x18u) = MEM32(g_esp + 0x10u);
					esi_2 += 0xCu;
					eax_2 = MEM32(g_esp + 0x20u) + 1u;
					MEM32(g_esp + 0x20u) = eax_2;
					if ((int32_t)edx <= (int32_t)eax_2)
						break;
					ecx = MEM32(g_esp + 0x20u);
				}
				eax_2 = MEM32(g_esp + 0x28u);
			}
			MEM32(ebp_2 + 8u) = MEM32(g_esp + 0xCu);
			edx = MEM32(ebp_2 + 8u);
			t3 = MEM32(g_esp + 0x2Cu);
			eax_2 += 0x10u;
			MEM32(g_esp + 0x28u) = eax_2;
			MEM32(g_esp + 0x2Cu) = t3 - 1u;
		} while (t3 != 1u);
	}
	edi_2 = MEM32(ebp_2 + 0x14u);
	ecx = (edx * 3u) << 2;
	eax = (uint8_t)ecx;
	ecx = ecx >> 2;
	esi_2 = g_esp + 0x110u;
	x86_rep_movs32(edi_2, esi_2, ecx);
	x86_rep_movs8(edi_2 + ecx * 4u, esi_2 + ecx * 4u, 0u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	eax_2 = edx;
	g_esp = g_esp + 4u;
	ebx_3 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	*p_eax = eax_2;
	*p_ebx = ebx_3;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Makes the matrix that takes a point of the ground to a decal's texture: relative to the decal's place,
   in the frame of the surface's normal, scaled by one over its size. */
uint32_t DecalBuildTextureMatrix(uint32_t ebp, uint32_t result, uint32_t position, uint32_t direction, uint32_t size)
{
	uint32_t a = 0, angle = 0, b = 0, direction_2 = 0, eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, left = 0, matrix = 0, matrix_2 = 0, out = 0, position_2 = 0, right = 0;
	uint32_t stack_15C = 0, stack = 0, stack_164 = 0, stack_168 = 0, saved_result = 0;

	g_esp = g_esp - 0x158u;
	saved_result = result;
	position_2 = position;
	MEM32(g_esp) = 0x3F800000u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0x3F800000u;
	stack_168 = float_to_bits((float)x87_round(1.0 / x87_float(size)));
	stack_164 = float_to_bits((float)-FLOAT_AT(position_2));
	stack = float_to_bits((float)-FLOAT_AT(position_2 + 4u));
	stack_15C = float_to_bits((float)-FLOAT_AT(position_2 + 8u));
	direction_2 = direction;
	matrix_2 = g_esp + 0x110u;
	OrthonormalBasisBuildFromDirection(matrix_2, direction_2, &ignored, &ignored_2, &ebp);
	angle = 0xBFC90FDBu;
	matrix_2 = g_esp;
	MatrixRotateX(matrix_2, angle);
	b = g_esp;
	a = g_esp + 0x110u;
	out = g_esp + 0xECu;
	Matrix3x3Multiply(out, a, b);
	matrix = g_esp + 0xECu;
	out = g_esp + 0x134u;
	Matrix3x3Invert(out, matrix);
	edx = stack_168;
	MEM32(g_esp + 0x48u) = edx;
	MEM32(g_esp + 0x58u) = edx;
	b = g_esp + 0x48u;
	MEM32(g_esp + 0x68u) = edx;
	a = g_esp + 0x134u;
	out = g_esp + 0x24u;
	MEM32(g_esp + 0x4Cu) = 0u;
	MEM32(g_esp + 0x50u) = 0u;
	MEM32(g_esp + 0x54u) = 0u;
	MEM32(g_esp + 0x5Cu) = 0u;
	MEM32(g_esp + 0x60u) = 0u;
	MEM32(g_esp + 0x64u) = 0u;
	Matrix3x3Multiply(out, a, b);
	MEM32(g_esp + 0x6Cu) = 0x3F800000u;
	MEM32(g_esp + 0x70u) = 0u;
	MEM32(g_esp + 0x74u) = 0u;
	MEM32(g_esp + 0x78u) = 0u;
	MEM32(g_esp + 0x7Cu) = 0u;
	MEM32(g_esp + 0x80u) = 0x3F800000u;
	MEM32(g_esp + 0x84u) = 0u;
	MEM32(g_esp + 0x88u) = 0u;
	MEM32(g_esp + 0x8Cu) = 0u;
	MEM32(g_esp + 0x90u) = 0u;
	MEM32(g_esp + 0x94u) = 0x3F800000u;
	MEM32(g_esp + 0x98u) = 0u;
	MEM32(g_esp + 0x9Cu) = stack_164;
	MEM32(g_esp + 0xA0u) = stack;
	MEM32(g_esp + 0xA4u) = stack_15C;
	MEM32(g_esp + 0xA8u) = 0x3F800000u;
	eax = MEM32(g_esp + 0x30u);
	ecx = MEM32(g_esp + 0x3Cu);
	MEM32(g_esp + 0xACu) = MEM32(g_esp + 0x24u);
	edx = MEM32(g_esp + 0x28u);
	MEM32(g_esp + 0xB0u) = eax;
	eax = MEM32(g_esp + 0x34u);
	MEM32(g_esp + 0xB4u) = ecx;
	ecx = MEM32(g_esp + 0x40u);
	MEM32(g_esp + 0xBCu) = edx;
	edx = MEM32(g_esp + 0x2Cu);
	MEM32(g_esp + 0xC0u) = eax;
	eax = MEM32(g_esp + 0x38u);
	MEM32(g_esp + 0xC4u) = ecx;
	ecx = MEM32(g_esp + 0x44u);
	MEM32(g_esp + 0xCCu) = edx;
	MEM32(g_esp + 0xD0u) = eax;
	right = g_esp + 0xACu;
	MEM32(g_esp + 0xD4u) = ecx;
	left = g_esp + 0x6Cu;
	result = saved_result;
	MEM32(g_esp + 0xB8u) = 0u;
	MEM32(g_esp + 0xC8u) = 0u;
	MEM32(g_esp + 0xD8u) = 0u;
	MEM32(g_esp + 0xDCu) = 0u;
	MEM32(g_esp + 0xE0u) = 0u;
	MEM32(g_esp + 0xE4u) = 0u;
	MEM32(g_esp + 0xE8u) = 0x3F800000u;
	Matrix4x4Multiply(result, left, right);
	g_esp = g_esp + 0x158u;
	return ebp;
}

/* Adds a clipped polygon to the manager's ring of triangles as a fan, each corner raised 1 above the
   ground with its texture coordinates from the decal's matrix; hands back how many triangles. */
uint32_t DecalMgrAddTriangles(uint32_t ring, uint32_t count, uint32_t points, uint32_t matrix)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, matrix_2 = 0, out = 0, point = 0, ring_2 = 0;
	uint32_t saved_matrix = 0, saved_points = 0, stack_1FFFFC = 0;
	uint32_t t4 = 0, t5 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x34u;
	stack_1FFFFC = count;
	saved_points = points;
	saved_matrix = matrix;
	eax = stack_1FFFFC - 2u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0x3F800000u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x18u) = eax;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0x34u;
		return eax;
	}
	MEM32(g_esp + 0x10u) = g_esp + 0x1Cu;
	ring_2 = ring;
	MEM32(g_esp + 8u) = g_esp + 0x1Cu;
	MEM32(g_esp + 0x14u) = g_esp + 0x1Cu;
	stack_1FFFFC = points + 0x18u;
	MEM32(g_esp) = eax;
	do
	{
		ecx = MEM32(ring_2 + 0x10u);
		ebx = MEM32(ring_2 + 0x14u);
		ebp = MEM32(ring_2 + 8u);
		eax = ecx + ebx;
		edi = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, ebp);
		if (edi != ecx || ebx == 0u)
			MEM32(ring_2 + 0x14u) = ebx + 1u;
		else
			MEM32(ring_2 + 0x10u) = x86_srem64((uint32_t)((int32_t)(ecx + 1u) >> 31), ecx + 1u, ebp);
		edx = edi * 0x3Cu;
		MEM32(g_esp + 4u) = MEM32(ring_2 + 0xCu) + edx;
		ebx = MEM32(g_esp + 8u);
		ecx = saved_points;
		eax = MEM32(g_esp + 4u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		edi = stack_1FFFFC;
		eax = MEM32(ring_2 + 0xCu);
		MEM32(g_esp + 0xCu) = edi - 0xCu;
		MEM32(g_esp + 4u) = eax + edx + 0xCu;
		ebx = MEM32(g_esp + 0x10u);
		ecx = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 4u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ecx = MEM32(ring_2 + 0xCu) + edx + 0x18u;
		MEM32(g_esp + 4u) = edi;
		MEM32(g_esp + 0xCu) = ecx;
		ebx = MEM32(g_esp + 0x14u);
		ecx = MEM32(g_esp + 4u);
		eax = MEM32(g_esp + 0xCu);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		edi = edx;
		ebx = edx;
		ebp = 3u;
		do
		{
			matrix_2 = saved_matrix;
			point = MEM32(ring_2 + 0xCu) + ebx;
			out = g_esp + 0x28u;
			Matrix4x4TransformPoint(out, point, matrix_2);
			ebx += 0xCu;
			edi += 8u;
			t4 = ebp;
			ebp = t4 - 1u;
			MEMF(MEM32(ring_2 + 0xCu) + edi + 0x1Cu) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x28u) * 0.5) + 0.5);
			MEMF(MEM32(ring_2 + 0xCu) + edi + 0x20u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x30u) * 0.5) + 0.5);
		} while (t4 != 1u);
		t5 = MEM32(g_esp);
		stack_1FFFFC = stack_1FFFFC + 0xCu;
		MEM32(g_esp) = t5 - 1u;
	} while (t5 != 1u);
	eax = MEM32(g_esp + 0x18u);
	g_esp = g_esp + 0x34u;
	return eax;
}

/* Makes the decals asked for (vcDecalMgr.requests): for each, takes the ground's average normal around
   the place (SurfaceComputeAverageNormal), cuts the terrain's triangles there to the decal's square
   (PolygonClipToPlanes) and gives the group's next decal the time, the cell and the triangles
   (DecalMgrAddTriangles); empties the requests. */
void DecalMgrBuildPendingDecals(uint32_t handle, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t arg2 = 0, clipped = 0, column = 0, count = 0, count_2 = 0, direction = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, first_column = 0, first_row = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, last_column = 0, last_row = 0, local_point = 0, matrix = 0, normal = 0, plane_count = 0, planes = 0, planes_2 = 0, point = 0, points = 0, position = 0, result = 0, ring = 0, row = 0, size = 0, start = 0, triangle_a = 0, triangle_b = 0, vertices = 0;
	uint32_t t1 = 0, t9 = 0;
	uint64_t t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = handle;
	eax = MEM32(g_esp + 4u);
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 0x228u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (eax != edx)
	{
		if (eax == ebp_2 || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			esi_2 = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			esi_2 = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		esi_2 = eax;
	}
	ecx = MEM32(esi_2 + 0x2Cu);
	if (ecx != edx)
	{
		if (ecx == ebp_2 || (ecx & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0xCu) = ebp_2;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			MEM32(g_esp + 0xCu) = ecx;
		}
	}
	else
		MEM32(g_esp + 0xCu) = eax;
	t1 = MEM32(esi_2 + 0x1Cu);
	MEM32(g_esp + 0x3Cu) = ebp_2;
	if ((int32_t)t1 <= (int32_t)ebp_2)
	{
		MEM32(esi_2 + 0x1Cu) = ebp_2;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x228u;
		g_esp = g_esp + 8u;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		return;
	}
	MEM32(g_esp + 0xA4u) = g_esp + 0x30u;
	MEM32(g_esp + 0xA0u) = g_esp + 0x24u;
	MEM32(g_esp + 0x90u) = g_esp + 0x84u;
	eax = g_esp + 0x30u;
	ecx = g_esp + 0x24u;
	edx = g_esp + 0x78u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	MEM32(g_esp + 0xA0u) = eax;
	MEM32(g_esp + 0x78u) = ecx;
	MEM32(g_esp + 0x9Cu) = edx;
	MEM32(g_esp + 0x24u) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	do
	{
		eax = MEM32(esi_2 + 0x20u);
		edx = MEM32(esi_2 + 4u);
		ecx = MEM32(eax + ebp_2 + 0xCu) * 0x34u;
		f0 = FLOAT_AT(ecx + edx + 0x14u);
		MEMF(g_esp + 0x18u) = (float)f0;
		edi_2 = ecx + edx;
		MEM32(g_esp + 0x2Cu) = MEM32(eax + ebp_2);
		MEMF(g_esp + 0x30u) = (float)FLOAT_AT(MEM32(esi_2 + 0x20u) + ebp_2 + 4u);
		MEMF(g_esp + 0x34u) = (float)FLOAT_AT(MEM32(esi_2 + 0x20u) + ebp_2 + 8u);
		MEMF(g_esp + 0x38u) = (float)f0;
		MEMF(g_esp + 0x3Cu) = (float)f0;
		MEMF(g_esp + 0x40u) = (float)f0;
		ebx_2 = MEM32(g_esp + 0xA8u);
		ecx = MEM32(g_esp + 0xACu);
		eax = MEM32(g_esp + 0x98u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ebx_2 = MEM32(g_esp + 0x7Cu);
		ecx = MEM32(g_esp + 0xA4u);
		eax = MEM32(g_esp + 0xA0u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		edx = MEM32(esi_2 + 0x2Cu);
		eax = g_esp + 0x4Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x84u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		handle = MEM32(g_esp);
		point = MEM32(g_esp + 4u);
		local_point = MEM32(g_esp + 8u);
		TerrainWorldToGrid(handle, point, local_point, &ignored, &ignored_2);
		edx = MEM32(esi_2 + 0x2Cu);
		eax = g_esp + 0x7Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x9Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		handle = MEM32(g_esp);
		point = MEM32(g_esp + 4u);
		local_point = MEM32(g_esp + 8u);
		TerrainWorldToGrid(handle, point, local_point, &ignored, &ignored_2);
		edx = MEM32(esi_2 + 0x2Cu);
		eax = g_esp + 0x70u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x48u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		handle = MEM32(g_esp);
		point = MEM32(g_esp + 4u);
		local_point = MEM32(g_esp + 8u);
		TerrainWorldToGrid(handle, point, local_point, &ecx, &edx);
		f0 = FLOAT_AT(g_esp + 0x94u);
		g_esp = g_esp + 0x1Cu;
		MEMD(g_esp) = f0;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x001319BEu, 0);
		ecx = g_ecx;
		f0_2 = x87_pop();
		t4 = x87_ftol(f0_2);
		edx = t4 >> 32;
		MEMD(g_esp) = FLOAT_AT(g_esp + 0x80u);
		MEM32(g_esp + 0x50u) = t4;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x001319D6u, 0);
		ecx = g_ecx;
		f0_2 = x87_pop();
		t5 = x87_ftol(f0_2);
		edx = t5 >> 32;
		MEMD(g_esp) = FLOAT_AT(g_esp + 0x54u);
		MEM32(g_esp + 0x18u) = t5;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x001319EBu, 0);
		ecx = g_ecx;
		f0_2 = x87_pop();
		t6 = x87_ftol(f0_2);
		edx = t6 >> 32;
		MEMD(g_esp) = FLOAT_AT(g_esp + 0x5Cu);
		MEM32(g_esp + 0x24u) = t6;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x00131A00u, 0);
		ecx = g_ecx;
		f0_2 = x87_pop();
		t7 = x87_ftol(f0_2);
		edx = t7 >> 32;
		MEMD(g_esp) = FLOAT_AT(g_esp + 0x60u);
		MEM32(g_esp + 0x2Cu) = t7;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x00131A15u, 0);
		ecx = g_ecx;
		f0_2 = x87_pop();
		t8 = x87_ftol(f0_2);
		edx = t8 >> 32;
		MEMD(g_esp) = FLOAT_AT(g_esp + 0x68u);
		MEM32(g_esp + 0x28u) = t8;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x00131A2Au, 0);
		f0_2 = x87_pop();
		g_esp = g_esp + 8u;
		ebx_2 = x87_ftol(f0_2);
		eax = MEM32(g_esp + 0x48u);
		if ((int32_t)eax >= 1)
		{
			ecx = MEM32(MEM32(g_esp + 0x14u) + 0xC0u) - 2u;
			if ((int32_t)eax <= (int32_t)ecx)
			{
				edx = MEM32(g_esp + 0x1Cu);
				if ((int32_t)edx >= 1 && (int32_t)edx <= (int32_t)ecx)
				{
					ecx = MEM32(g_esp + 0x10u);
					if ((int32_t)ecx >= 1)
					{
						edx = MEM32(MEM32(g_esp + 0x14u) + 0xC4u) - 2u;
						if ((int32_t)ecx <= (int32_t)edx)
						{
							ecx = MEM32(g_esp + 0x24u);
							if ((int32_t)ecx >= 1 && (int32_t)ecx <= (int32_t)edx)
							{
								edx = MEM32(g_esp + 0x10u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								ecx = MEM32(g_esp + 0x20u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edx;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MEM32(esi_2 + 0x2Cu);
								ecx = g_esp + 0x78u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								normal = MEM32(g_esp);
								handle_2 = MEM32(g_esp + 4u);
								first_column = MEM32(g_esp + 8u);
								first_row = MEM32(g_esp + 0xCu);
								last_column = MEM32(g_esp + 0x10u);
								last_row = MEM32(g_esp + 0x14u);
								SurfaceComputeAverageNormal(ebp_2, normal, handle_2, first_column, first_row, last_column, last_row, &ebx_2, &esi_2, &edi_2);
								ebp_2 = MEM32(g_esp + 0x30u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ebp_2;
								edx = g_esp + 0x80u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edx;
								eax = g_esp + 0x4Cu;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								ecx = g_esp + 0xD4u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								result = MEM32(g_esp);
								position = MEM32(g_esp + 4u);
								direction = MEM32(g_esp + 8u);
								size = MEM32(g_esp + 0xCu);
								ebp_2 = DecalBuildTextureMatrix(ebp_2, result, position, direction, size);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ebp_2;
								edx = g_esp + 0x90u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edx;
								eax = g_esp + 0x5Cu;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								ecx = g_esp + 0x124u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								planes = MEM32(g_esp);
								start = MEM32(g_esp + 4u);
								direction = MEM32(g_esp + 8u);
								size = MEM32(g_esp + 0xCu);
								DecalBuildClipPlanes(ebp_2, planes, start, direction, size);
								ecx = MEM32(edi_2 + 0x18u);
								eax = MEM32(edi_2 + 0x1Cu) + ecx;
								g_esp = g_esp + 0x38u;
								ebp_2 = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(edi_2 + 0x20u));
								if (ebp_2 != ecx || MEM32(edi_2 + 0x1Cu) == 0u)
									MEM32(edi_2 + 0x1Cu) = MEM32(edi_2 + 0x1Cu) + 1u;
								else
									MEM32(edi_2 + 0x18u) = x86_srem64((uint32_t)((int32_t)(ecx + 1u) >> 31), ecx + 1u, MEM32(edi_2 + 0x20u));
								ebp_2 = ebp_2 << 4;
								ebx_2 = shl32((uint32_t)((int32_t)ebx_2 >> 2), (int)(MEM32(MEM32(g_esp + 0x14u) + 0xD8u) & 0x1Fu)) + ((int32_t)MEM32(g_esp + 0x20u) >> 2);
								MEM32(MEM32(edi_2 + 0x24u) + ebp_2 + 4u) = ebx_2;
								MEM32(MEM32(edi_2 + 0x24u) + ebp_2) = vcGameTime;
								MEM32(MEM32(edi_2 + 0x24u) + ebp_2 + 0xCu) = 0u;
								eax = MEM32(esi_2 + 0x14u) + MEM32(esi_2 + 0x10u);
								edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(esi_2 + 8u));
								ecx = MEM32(edi_2 + 0x24u);
								eax = MEM32(g_esp + 0x10u);
								MEM32(g_esp + 0x18u) = eax;
								MEM32(ecx + ebp_2 + 8u) = edx;
								if ((int32_t)eax <= (int32_t)MEM32(g_esp + 0x24u))
								{
									do
									{
										eax = MEM32(g_esp + 0x48u);
										t9 = MEM32(g_esp + 0x1Cu);
										MEM32(g_esp + 0x10u) = eax;
										if ((int32_t)eax <= (int32_t)t9)
										{
											do
											{
												ecx = MEM32(g_esp + 0x18u);
												edx = g_esp + 0x214u;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = edx;
												edx = MEM32(g_esp + 0x14u);
												eax = g_esp + 0x1F4u;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = eax;
												eax = MEM32(esi_2 + 0x2Cu);
												g_esp = g_esp - 4u;
												MEM32(g_esp) = ecx;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = edx;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = eax;
												handle = MEM32(g_esp);
												column = MEM32(g_esp + 4u);
												row = MEM32(g_esp + 8u);
												triangle_a = MEM32(g_esp + 0xCu);
												triangle_b = MEM32(g_esp + 0x10u);
												TerrainCellComputeCornerPoints(handle, column, row, triangle_a, triangle_b);
												ecx = g_esp + 0x104u;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = ecx;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = 4u;
												edx = g_esp + 0x1ACu;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = edx;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = 8u;
												eax = g_esp + 0x214u;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = eax;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = 3u;
												count = MEM32(g_esp);
												vertices = MEM32(g_esp + 4u);
												arg2 = MEM32(g_esp + 8u);
												clipped = MEM32(g_esp + 0xCu);
												plane_count = MEM32(g_esp + 0x10u);
												planes_2 = MEM32(g_esp + 0x14u);
												PolygonClipToPlanes(count, vertices, arg2, clipped, plane_count, planes_2, &eax, &ebx_2, &ebp_2, &esi_2, &edi_2);
												ecx = g_esp + 0x11Cu;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = ecx;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = 4u;
												edx = g_esp + 0x164u;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = edx;
												ebx_2 = eax;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = 8u;
												eax = g_esp + 0x250u;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = eax;
												g_esp = g_esp - 4u;
												MEM32(g_esp) = 3u;
												count = MEM32(g_esp);
												vertices = MEM32(g_esp + 4u);
												arg2 = MEM32(g_esp + 8u);
												clipped = MEM32(g_esp + 0xCu);
												plane_count = MEM32(g_esp + 0x10u);
												planes_2 = MEM32(g_esp + 0x14u);
												PolygonClipToPlanes(count, vertices, arg2, clipped, plane_count, planes_2, &eax, &ebx_2, &ebp_2, &esi_2, &edi_2);
												g_esp = g_esp + 0x44u;
												MEM32(g_esp + 0x9Cu) = eax;
												if ((int32_t)ebx_2 >= 3)
												{
													edx = MEM32(edi_2 + 0x24u) + ebp_2 + 0xCu;
													eax = g_esp + 0xB0u;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = eax;
													ecx = g_esp + 0x194u;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = ecx;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = ebx_2;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = esi_2;
													MEM32(g_esp + 0x30u) = edx;
													ring = MEM32(g_esp);
													count_2 = MEM32(g_esp + 4u);
													points = MEM32(g_esp + 8u);
													matrix = MEM32(g_esp + 0xCu);
													eax = DecalMgrAddTriangles(ring, count_2, points, matrix);
													ecx = MEM32(g_esp + 0x30u);
													g_esp = g_esp + 0x10u;
													edx = MEM32(ecx) + eax;
													eax = MEM32(g_esp + 0x9Cu);
													MEM32(ecx) = edx;
												}
												if ((int32_t)eax >= 3)
												{
													edx = MEM32(edi_2 + 0x24u);
													ecx = g_esp + 0xB0u;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = ecx;
													ebx_2 = edx + ebp_2 + 0xCu;
													edx = g_esp + 0x134u;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = edx;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = eax;
													g_esp = g_esp - 4u;
													MEM32(g_esp) = esi_2;
													ring = MEM32(g_esp);
													count_2 = MEM32(g_esp + 4u);
													points = MEM32(g_esp + 8u);
													matrix = MEM32(g_esp + 0xCu);
													eax = DecalMgrAddTriangles(ring, count_2, points, matrix);
													g_esp = g_esp + 0x10u;
													MEM32(ebx_2) = MEM32(ebx_2) + eax;
												}
												ecx = MEM32(g_esp + 0x1Cu);
												eax = MEM32(g_esp + 0x10u) + 1u;
												MEM32(g_esp + 0x10u) = eax;
											} while ((int32_t)eax <= (int32_t)ecx);
										}
										ecx = MEM32(g_esp + 0x24u);
										eax = MEM32(g_esp + 0x18u) + 1u;
										MEM32(g_esp + 0x18u) = eax;
									} while ((int32_t)eax <= (int32_t)ecx);
								}
								ebp_2 = MEM32(g_esp + 0x28u);
							}
						}
					}
				}
			}
		}
		ecx = MEM32(esi_2 + 0x1Cu);
		eax = MEM32(g_esp + 0x44u) + 1u;
		ebp_2 += 0x14u;
		MEM32(g_esp + 0x44u) = eax;
		MEM32(g_esp + 0x28u) = ebp_2;
	} while ((int32_t)eax < (int32_t)ecx);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	MEM32(esi_2 + 0x1Cu) = 0u;
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x228u;
	g_esp = g_esp + 8u;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Takes off the front of each decal group's ring the decals older than the group's life_ms. */
void DecalMgrRetireExpired(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0, saved_ecx = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_200000 = 0;
	uint32_t t1 = 0;

	stack_200000 = handle;
	eax = stack_200000;
	ecx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ecx || (eax & ~0xFFFFFFu) != 0u)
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
	stack = vcGameTime;
	stack_200000 = eax;
	saved_ecx = ecx;
	if ((int32_t)MEM32(eax) <= (int32_t)ecx)
		return;
	stack_10 = ecx;
	do
	{
		ecx = MEM32(eax + 4u);
		ebx = stack_10;
		edx = MEM32(ecx + ebx + 0x1Cu);
		esi = MEM32(ecx + ebx + 0x18u);
		ecx += ebx;
		stack_14 = edx;
		if ((int32_t)edx > 0)
		{
			ebp = MEM32(ecx + 0x24u);
			edi = MEM32(ecx + 0x20u);
			ebx = esi;
			stack_C = edx;
			do
			{
				if ((int32_t)MEM32(ecx + 4u) < (int32_t)(stack - MEM32((x86_srem64((uint32_t)((int32_t)ebx >> 31), ebx, edi) << 4) + ebp)))
				{
					stack_14 = stack_14 - 1u;
					esi = x86_srem64((uint32_t)((int32_t)(esi + 1u) >> 31), esi + 1u, edi);
				}
				ebx++;
				t1 = stack_C;
				stack_C = t1 - 1u;
			} while (t1 != 1u);
			eax = stack_200000;
			edx = stack_14;
		}
		MEM32(ecx + 0x18u) = esi;
		MEM32(ecx + 0x1Cu) = edx;
		ecx = saved_ecx + 1u;
		saved_ecx = ecx;
		stack_10 = stack_10 + 0x34u;
	} while ((int32_t)ecx < (int32_t)MEM32(eax));
}

/* The per-frame step of a terrain's decal manager (TerrainBuildRenderObjects): makes the decals asked
   for (DecalMgrBuildPendingDecals), retires the old (DecalMgrRetireExpired) and lists in each group's
   visible the decals whose terrain cell is in view, with their vertex count. */
uint32_t DecalMgrBuildVisibleList(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0, stack_8 = 0, stack_200000 = 0;

	stack_200000 = handle;
	edx = vcObjectCacheHandle;
	ebx = stack_200000;
	edi = 0u;
	if (ebx != edx)
	{
		if (ebx == edi || (ebx & ~0xFFFFFFu) != 0u)
		{
			ecx = vcObjectCacheData;
			esi = 0u;
		}
		else
		{
			ecx = vcClassByType(ebx >> 16);
			edx = ebx;
			vcObjectCacheHandle = edx;
			ecx = MEM32((ebx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ecx;
			esi = ecx;
		}
	}
	else
	{
		ecx = vcObjectCacheData;
		esi = ecx;
	}
	eax = MEM32(esi + 0x2Cu);
	stack_200000 = esi;
	if (eax != edx)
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
		ebp = ecx;
	handle = ebx;
	DecalMgrBuildPendingDecals(handle, &ebx, &ebp, &esi, &edi);
	handle = ebx;
	DecalMgrRetireExpired(handle);
	eax = MEM32(esi);
	ecx = 0u;
	if ((int32_t)edi < (int32_t)eax)
	{
		eax = 0u;
		do
		{
			MEM32(MEM32(esi + 4u) + eax + 0x28u) = edi;
			MEM32(MEM32(esi + 4u) + eax + 0x2Cu) = edi;
			ecx++;
			eax += 0x34u;
		} while ((int32_t)ecx < (int32_t)MEM32(esi));
	}
	stack = edi;
	if ((int32_t)MEM32(esi) <= (int32_t)edi)
		return eax;
	stack_8 = edi;
	do
	{
		ecx = MEM32(esi + 4u);
		edx = stack_8;
		eax = MEM32(ecx + edx + 0x1Cu);
		ecx += edx;
		if ((int32_t)edi < (int32_t)eax)
		{
			esi = MEM32(ecx + 0x24u);
			do
			{
				eax = MEM32(ecx + 0x18u) + edi;
				edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(ecx + 0x20u));
				eax = edx << 4;
				if (MEM8(MEM32(esi + eax + 4u) + ebp + 0x22528u) != 0u)
				{
					MEM16(MEM32(ecx + 0x30u) + MEM32(ecx + 0x28u) * 2u) = edx;
					edx = MEM32(ecx + 0x2Cu);
					MEM32(ecx + 0x28u) = MEM32(ecx + 0x28u) + 1u;
					esi = MEM32(ecx + 0x24u);
					MEM32(ecx + 0x2Cu) = edx + MEM32(esi + eax + 0xCu) * 3u;
				}
				edi++;
			} while ((int32_t)edi < (int32_t)MEM32(ecx + 0x1Cu));
			esi = stack_200000;
			edi = 0u;
		}
		eax = stack + 1u;
		stack = eax;
		stack_8 = stack_8 + 0x34u;
	} while ((int32_t)eax < (int32_t)MEM32(esi));
	return eax;
}

/* Draws each group's visible decals with its texture and color, a new one fading in over fade_in_ms and
   an old one out over the last fade_out_ms of its life. */
void vcDecalMgrDraw(uint32_t ebx, uint32_t esi, uint32_t handle, uint32_t camera)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, material = 0, slot = 0, stage = 0, start_out = 0, texture = 0, vertex_count = 0;
	uint32_t stack = 0, stack_64 = 0, saved_ecx = 0, stack_6C = 0, stack_70 = 0, stack_74 = 0;
	uint32_t t1 = 0, t2 = 0;

	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 0x5Cu;
	MEM32(g_esp + 8u) = vcGameTime;
	handle_2 = handle;
	ebp = 0u;
	if (handle_2 != ecx)
	{
		if (handle_2 == ebp || (handle_2 & ~0xFFFFFFu) != 0u)
			stack_74 = ebp;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			stack_74 = eax;
		}
		edi = stack_74;
	}
	else
	{
		edi = vcObjectCacheData;
		stack_74 = edi;
	}
	material = ebp;
	RenderMaterialBind(material, camera, &ignored, &ignored_2, &ebx, &ebp, &esi, &edi);
	t1 = LevelFogOn;
	eax = vcRenderStates(92);
	edx = 1u;
	if (t1 != ebp)
	{
		if (eax != edx)
		{
			vcRenderStates(92) = edx;
			D3D__RenderState(92) = edx;
			D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
		}
	}
	else if (eax != ebp)
	{
		vcRenderStates(92) = ebp;
		D3D__RenderState(92) = ebp;
		D3D__DirtyFlags = D3D__DirtyFlags | 0x2000u;
	}
	if (vcRenderStates(59) != edx)
	{
		ecx = 0x40304u;
		vcRenderStates(59) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00142C73u, 0);
	}
	edx = 0x302u;
	if (vcRenderStates(62) != 0x302u)
	{
		ecx = 0x40344u;
		vcRenderStates(62) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00142C91u, 0);
	}
	edx = 0x303u;
	if (vcRenderStates(63) != 0x303u)
	{
		ecx = 0x40348u;
		vcRenderStates(63) = edx;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00142CAFu, 0);
	}
	if (vcRenderStates(64) != ebp)
	{
		edx = 0u;
		ecx = 0x4035Cu;
		vcRenderStates(64) = ebp;
		g_ecx = ecx;
		g_edx = edx;
		ignored = x86_call(D3DDevice_SetRenderState_Simple, 0x00142CC9u, 0);
	}
	t2 = MEM32(edi);
	ebx_2 = MEM32(edi + 4u);
	MEM32(g_esp + 4u) = ebp;
	if ((int32_t)t2 <= (int32_t)ebp)
	{
		g_esp = g_esp + 0x5Cu;
		return;
	}
	do
	{
		if (MEM32(ebx_2 + 0x28u) != ebp)
		{
			start_out = g_esp;
			vertex_count = MEM32(ebx_2 + 0x2Cu);
			slot = 2u;
			eax = VertexBufferLockSpace(slot, vertex_count, start_out);
			stack_70 = eax;
			esi_2 = 0u;
			stack = 0u;
			stack_64 = ebp;
			if ((int32_t)ebp < (int32_t)MEM32(ebx_2 + 0x28u))
			{
				do
				{
					edx = MEM32(ebx_2 + 0x24u);
					esi_2 = MEM32(ebx_2 + 8u);
					ecx = (uint32_t)MEM16(MEM32(ebx_2 + 0x30u) + stack_64 * 2u) << 4;
					eax = MEM32(ecx + edx);
					ecx += edx;
					edx = MEM32(g_esp + 8u) - eax;
					eax = MEM32(ebx_2 + 4u);
					saved_ecx = ecx;
					if ((int32_t)(eax - esi_2) <= (int32_t)edx)
					{
						eax -= edx;
						eax = eax * 0xFFu;
						ebp = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, esi_2) << 24;
					}
					else
					{
						esi_2 = MEM32(ebx_2 + 0xCu);
						if ((int32_t)esi_2 <= (int32_t)edx)
							ebp = 0xFF000000u;
						else
						{
							eax = edx;
							eax = eax * 0xFFu;
							ebp = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, esi_2) << 24;
						}
					}
					stack_6C = 0u;
					if ((int32_t)MEM32(ecx + 0xCu) > 0)
					{
						MEM32(g_esp + 0x10u) = 0x48u;
						MEM32(g_esp + 0xCu) = g_esp + 0x14u;
						do
						{
							eax = MEM32(ecx + 8u) + stack_6C;
							edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(edi + 8u)) * 0x3Cu + MEM32(edi + 0xCu);
							eax = edx;
							MEM32(g_esp + 0x14u) = MEM32(eax);
							MEM32(g_esp + 0x18u) = MEM32(eax + 4u);
							MEM32(g_esp + 0x1Cu) = MEM32(eax + 8u);
							MEM32(g_esp + 0x24u) = MEM32(edx + 0x24u);
							MEM32(g_esp + 0x28u) = MEM32(edx + 0x28u);
							MEM32(g_esp + 0x20u) = MEM32(ebx_2 + 0x10u) | ebp;
							eax = edx + 0xCu;
							MEM32(g_esp + 0x2Cu) = MEM32(eax);
							MEM32(g_esp + 0x30u) = MEM32(eax + 4u);
							MEM32(g_esp + 0x34u) = MEM32(eax + 8u);
							MEM32(g_esp + 0x3Cu) = MEM32(edx + 0x2Cu);
							MEM32(g_esp + 0x40u) = MEM32(edx + 0x30u);
							MEM32(g_esp + 0x38u) = MEM32(ebx_2 + 0x10u) | ebp;
							eax = edx + 0x18u;
							MEM32(g_esp + 0x44u) = MEM32(eax);
							MEM32(g_esp + 0x48u) = MEM32(eax + 4u);
							MEM32(g_esp + 0x4Cu) = MEM32(eax + 8u);
							MEM32(g_esp + 0x54u) = MEM32(edx + 0x34u);
							MEM32(g_esp + 0x58u) = MEM32(edx + 0x38u);
							MEM32(g_esp + 0x50u) = MEM32(ebx_2 + 0x10u) | ebp;
							x86_rep_movs32(stack_70, MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u) >> 2);
							ecx = saved_ecx;
							eax = stack_6C + 1u;
							stack_70 = stack_70 + 0x48u;
							edi = stack_74;
							stack_6C = eax;
						} while ((int32_t)eax < (int32_t)MEM32(ecx + 0xCu));
					}
					esi_2 = stack + MEM32(ecx + 0xCu);
					eax = stack_64 + 1u;
					stack = esi_2;
					stack_64 = eax;
				} while ((int32_t)eax < (int32_t)MEM32(ebx_2 + 0x28u));
				ebp = 0u;
			}
			eax = MEM32(ebx_2);
			if (eax != vcObjectCacheHandle)
			{
				if (eax == ebp || (eax & ~0xFFFFFFu) != 0u)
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
			stage = ebp;
			texture = eax;
			TextureStageBind(edx, texture, stage);
			DoNothing();
			slot = 2u;
			VertexBufferSetStream(slot);
			arg2 = esi_2 * 3u;
			arg1 = MEM32(g_esp);
			arg0 = 5u;
			x86_call(D3DDevice_DrawVertices, 0x00142EEEu, 3, arg0, arg1, arg2);
			ignored = g_eax;
			ignored_2 = g_ecx;
		}
		ecx = MEM32(edi);
		ebx_2 += 0x34u;
		eax = MEM32(g_esp + 4u) + 1u;
		MEM32(g_esp + 4u) = eax;
	} while ((int32_t)eax < (int32_t)ecx);
	g_esp = g_esp + 0x5Cu;
}

void vcDecalMgr_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcDecalMgr_Create(g_edx);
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
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SurfaceComputeAverageNormal(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &ebx_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void DecalBuildClipPlanes_entry(void)
{
	DecalBuildClipPlanes(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void PolygonClipToPlanes_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PolygonClipToPlanes(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void DecalBuildTextureMatrix_entry(void)
{
	g_ebp = DecalBuildTextureMatrix(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DecalMgrAddTriangles_entry(void)
{
	g_eax = DecalMgrAddTriangles(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DecalMgrBuildPendingDecals_entry(void)
{
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	DecalMgrBuildPendingDecals(ARG32(0), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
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
	vcDecalMgrDraw(g_ebx, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
