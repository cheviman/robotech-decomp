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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_3 = 0, esi = 0;

	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF3Du, 2, 1u, 0x30u);
	eax = g_eax;
	edx = g_edx;
	esi = eax;
	ebx = 0u;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	MEM32(esi + 0x2Cu) = 0u;
	MEM32(esi) = 8u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF59u, 2, 8u, 0x34u);
	eax = g_eax;
	edx = g_edx;
	MEM32(esi + 4u) = eax;
	MEM32(esi + 8u) = 0x9C4u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF6Fu, 2, 0x9C4u, 0x3Cu);
	eax = g_eax;
	edx = g_edx;
	MEM32(esi + 0xCu) = eax;
	MEM32(esi + 0x1Cu) = 0u;
	MEM32(esi + 0x18u) = 0x10u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF85u, 2, 0x10u, 0x14u);
	eax = g_eax;
	edx = g_edx;
	MEM32(esi + 0x20u) = eax;
	MEM32(esi + 0x24u) = 0x30u;
	g_edx = edx;
	x86_call(crt_calloc, 0x0012FF98u, 2, 0x30u, 0x14u);
	eax = g_eax;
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
	if ((int32_t)MEM32(esi) > 0)
	{
		do
		{
			MEM32(MEM32(esi + 4u) + ebx + 0x28u) = 0x64u;
			g_edx = edx_3;
			x86_call(crt_calloc, 0x00130014u, 2, 0x64u, 2u);
			eax = g_eax;
			MEM32(MEM32(esi + 4u) + ebx + 0x30u) = eax;
			MEM32(MEM32(esi + 4u) + ebx + 0x18u) = 0u;
			MEM32(MEM32(esi + 4u) + ebx + 0x1Cu) = 0u;
			edx_3 = MEM32(esi + 4u);
			MEM32(edx_3 + ebx + 0x20u) = 0x64u;
			g_edx = edx_3;
			x86_call(crt_calloc, 0x0013003Au, 2, 0x64u, 0x10u);
			eax = g_eax;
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
	}
	return esi;
}

/* The vcDecalMgr class destroy: lets go of each group object, frees each group arrays and the shared
   pools, then the manager. */
uint32_t vcDecalMgr_Destroy(uint32_t object)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, vc_decal_mgr = 0;

	vc_decal_mgr = object;
	ebx = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) > 0)
	{
		edi = 0u;
		do
		{
			eax = MEM32(edi + vcDecalMgr_groups(vc_decal_mgr));
			if (eax != 0u)
				vcObjectRelease(eax);
			edx = MEM32(vcDecalMgr_groups(vc_decal_mgr) + edi + 0x30u);
			g_edx = edx;
			x86_call(crt_free, 0x001300F1u, 1, edx);
			edx = g_edx;
			g_edx = edx;
			x86_call(crt_free, 0x001300FEu, 1, MEM32(vcDecalMgr_groups(vc_decal_mgr) + edi + 0x24u));
			ebx++;
			edi += 0x34u;
		} while ((int32_t)ebx < vcDecalMgr_group_count(vc_decal_mgr));
	}
	edx = vcDecalMgr_triangles(vc_decal_mgr);
	g_edx = edx;
	x86_call(crt_free, 0x00130115u, 1, edx);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x0013011Eu, 1, vcDecalMgr_groups(vc_decal_mgr));
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00130127u, 1, vcDecalMgr_requests(vc_decal_mgr));
	edx = vcDecalMgr_recent(vc_decal_mgr);
	g_edx = edx;
	x86_call(crt_free, 0x00130130u, 1, edx);
	edx = g_edx;
	g_edx = edx;
	x86_call(crt_free, 0x00130136u, 1, vc_decal_mgr);
	eax = g_eax;
	return eax;
}

/* The vcDecalMgr class collect: collects the terrain the decals lie on (+0x2C) and each group's object
   (vcObjectCollectChanged), and hands back the changed bits with theirs. */
uint32_t vcDecalMgr_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_2 = 0, ebp = 0, ebx = 0, edi = 0, vc_decal_mgr = 0;

	vc_decal_mgr = object;
	changed_2 = vcObjectCollectChanged(vcDecalMgr_terrain(vc_decal_mgr), list);
	ebp = changed | changed_2;
	edi = 0u;
	if (vcDecalMgr_group_count(vc_decal_mgr) <= 0)
		return ebp;
	ebx = 0u;
	do
	{
		changed_2 = vcObjectCollectChanged(MEM32(vcDecalMgr_groups(vc_decal_mgr) + ebx), list);
		ebp |= changed_2;
		edi++;
		ebx += 0x34u;
	} while ((int32_t)edi < vcDecalMgr_group_count(vc_decal_mgr));
	return ebp;
}

/* The vcDecalMgr size in bytes: its groups, the shared pools and the groups arrays, plus the sizes of
   the group objects when asked with the children. */
uint32_t vcDecalMgr_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, group_count = 0, size = 0, vc_decal_mgr = 0;
	uint32_t t1 = 0;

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
				size = vcObjectGetSize(MEM32(vcDecalMgr_groups(vc_decal_mgr) + ebp), what);
				edi += size;
				ebx++;
				ebp += 0x34u;
			} while ((int32_t)ebx < vcDecalMgr_group_count(vc_decal_mgr));
		}
	}
	return edi;
}

/* Records a decal just asked for (its place, group and time) in a free place of the manager's recent
   list; says whether there was one. */
uint32_t DecalMgrRecentAdd(uint32_t object, uint32_t position, uint32_t size, uint32_t time)
{
	uint32_t eax = 0, edx = 0, recent = 0, recent_capacity = 0, vc_decal_mgr = 0, vector3 = 0;

	vc_decal_mgr = object;
	recent_capacity = vcDecalMgr_recent_capacity(vc_decal_mgr);
	eax = 0u;
	if ((int32_t)recent_capacity <= 0)
		return 0u;
	recent = vcDecalMgr_recent(vc_decal_mgr);
	edx = recent + 0x10u;
	while (MEM32(edx) != 0u)
	{
		eax++;
		edx += 0x14u;
		if ((int32_t)recent_capacity <= (int32_t)eax)
			return 0u;
	}
	eax = (eax * 5u) << 2;
	MEM32(recent + eax + 0x10u) = time;
	vector3 = position;
	MEMF(eax + vcDecalMgr_recent(vc_decal_mgr)) = Vector3_x(vector3);
	MEMF(eax + vcDecalMgr_recent(vc_decal_mgr) + 4u) = Vector3_y(vector3);
	MEMF(eax + vcDecalMgr_recent(vc_decal_mgr) + 8u) = Vector3_z(vector3);
	MEM32(eax + vcDecalMgr_recent(vc_decal_mgr) + 0xCu) = size;
	return 1u;
}

/* Empties a decal manager (its recent list, requests, triangles and every group's ring of 100 decals)
   and sets the terrain its decals lie on (TerrainDecalsReset). */
uint32_t DecalMgrReset(uint32_t decal_mgr, uint32_t terrain)
{
	uint8_t ebp_2 = 0, esi = 0;
	uint32_t ebp = 0, ebx = 0, ecx = 0, edi = 0, esi_2 = 0, group_count = 0, groups = 0, recent = 0, requests = 0, triangles = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0;

	vc_decal_mgr_handle = decal_mgr;
	ebp = 0u;
	if (vc_decal_mgr_handle != vcObjectCacheHandle)
	{
		if (vc_decal_mgr_handle == ebp || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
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
	ecx = (vcDecalMgr_recent_capacity(vc_decal_mgr_2) * 5u) << 2;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	vcDecalMgr_request_capacity(vc_decal_mgr_2) = 0x10;
	vcDecalMgr_triangle_head(vc_decal_mgr_2) = ebp;
	vcDecalMgr_triangle_count(vc_decal_mgr_2) = ebp;
	vcDecalMgr_request_count(vc_decal_mgr_2) = ebp;
	x86_rep_stos32(recent, 0u, ecx);
	x86_rep_stos8(recent + ecx * 4u, 0u, 0u);
	triangles = vcDecalMgr_triangles(vc_decal_mgr_2);
	ecx = vcDecalMgr_triangle_capacity(vc_decal_mgr_2) * 0x3Cu;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(triangles, 0u, ecx);
	x86_rep_stos8(triangles + ecx * 4u, 0u, esi & 3u);
	requests = vcDecalMgr_requests(vc_decal_mgr_2);
	ecx = (vcDecalMgr_request_capacity(vc_decal_mgr_2) * 5u) << 2;
	esi = (uint8_t)ecx;
	ecx = ecx >> 2;
	x86_rep_stos32(requests, 0u, ecx);
	x86_rep_stos8(requests + ecx * 4u, 0u, 0u);
	group_count = vcDecalMgr_group_count(vc_decal_mgr_2);
	ebx = 0u;
	if ((int32_t)group_count <= (int32_t)ebp)
		return group_count;
	esi_2 = 0u;
	for (;;)
	{
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + esi_2 + 0x28u) = 0x64u;
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + esi_2 + 0x18u) = ebp;
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + esi_2 + 0x1Cu) = ebp;
		MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + esi_2 + 0x20u) = 0x64u;
		groups = vcDecalMgr_groups(vc_decal_mgr_2);
		edi = MEM32(groups + esi_2 + 0x24u);
		ecx = MEM32(groups + esi_2 + 0x20u) << 4;
		ebp_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_stos32(edi, 0u, ecx);
		x86_rep_stos8(edi + ecx * 4u, 0u, 0u);
		group_count = vcDecalMgr_group_count(vc_decal_mgr_2);
		esi_2 += 0x34u;
		ebx++;
		if ((int32_t)group_count <= (int32_t)ebx)
			break;
		ebp = 0u;
	}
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
void DecalGroupSet(uint32_t decal_mgr, uint32_t group, uint32_t color, uint32_t arg3, uint32_t arg4, uint32_t life_ms, uint32_t size)
{
	uint32_t eax = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0;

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
	eax = group * 0x34u + vcDecalMgr_groups(vc_decal_mgr_2);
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
	uint32_t esi = 0, object_handle = 0, vc_decal_mgr = 0, vc_decal_mgr_handle = 0;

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
	esi = group * 0x34u + vcDecalMgr_groups(vc_decal_mgr);
	object_handle = vcObjectAddRef(texture);
	MEM32(esi) = object_handle;
}

/* Says whether no decal of the group was asked for within the squared distance of the point in the last
   250 ms, freeing the older entries of the group as it looks. */
uint32_t DecalMgrNoRecentDecalNear(uint32_t object, uint32_t position, uint32_t size, uint32_t time, uint32_t distance_squared)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, time_2 = 0, vc_decal_mgr = 0, vector3 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	vc_decal_mgr = object;
	edi = 0u;
	if (vcDecalMgr_recent_capacity(vc_decal_mgr) <= 0)
	{
		g_esp = g_esp + 0xCu;
		return 1u;
	}
	time_2 = time;
	edx = 0u;
	for (;;)
	{
		eax = vcDecalMgr_recent(vc_decal_mgr);
		ecx = MEM32(eax + edx + 0x10u);
		eax += edx;
		if (ecx != 0u && size == MEM32(eax + 0xCu))
		{
			if ((int32_t)(time_2 - ecx) >= 0xFA)
				MEM32(eax + 0x10u) = 0u;
			else
			{
				vector3 = position;
				ecx = eax;
				eax = frame;
				f1 = x87_round((double)Vector3_y(vector3) - FLOAT_AT(ecx + 4u));
				t1 = x87_round((double)Vector3_z(vector3) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round((double)Vector3_x(vector3) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				ebx = frame;
				ecx = frame;
				if ((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) < x87_float(distance_squared))
					break;
			}
		}
		edx += 0x14u;
		edi++;
		if (vcDecalMgr_recent_capacity(vc_decal_mgr) <= (int32_t)edi)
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
	uint32_t carry = 0;
	uint32_t eax = 0, none_near = 0, position_2 = 0, size_2 = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0;
	double f0 = 0;

	vc_decal_mgr_handle = handle;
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
	size_2 = size;
	position_2 = position;
	f0 = x87_round(FLOAT_AT(size_2 * 0x34u + vcDecalMgr_groups(vc_decal_mgr_2) + 0x14u) * 0.5);
	none_near = DecalMgrNoRecentDecalNear(vc_decal_mgr_2, position_2, size_2, vcGameTime, float_to_bits((float)x87_round(f0 * f0)));
	if (none_near == 0u)
		return none_near;
	eax = DecalMgrRecentAdd(vc_decal_mgr_2, position_2, size_2, vcGameTime);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Queues a decal (position and group) in the terrain's decal manager, unless one was asked for nearby
   just now or the queue is full. */
uint32_t DecalMgrRequestDecal(uint32_t handle, uint32_t position, uint32_t size)
{
	uint32_t decal_spot = 0, size_2 = 0, vc_class = 0, vc_decal_mgr = 0, vector3 = 0;

	decal_spot = handle;
	if (decal_spot != vcObjectCacheHandle)
	{
		if (decal_spot == 0u || (decal_spot & ~0xFFFFFFu) != 0u)
			vc_decal_mgr = 0u;
		else
		{
			vc_class = vcClassByType(decal_spot >> 16);
			vcObjectCacheHandle = decal_spot;
			vc_decal_mgr = MEM32((decal_spot & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_decal_mgr;
		}
	}
	else
		vc_decal_mgr = vcObjectCacheData;
	if ((uint32_t)vcDecalMgr_request_count(vc_decal_mgr) != (uint32_t)vcDecalMgr_request_capacity(vc_decal_mgr))
	{
		size_2 = size;
		vector3 = position;
		decal_spot = DecalMgrNoteRecentDecal(decal_spot, vector3, size_2);
		if (decal_spot != 0u)
		{
			MEMF(vcDecalMgr_requests(vc_decal_mgr) + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u) = Vector3_x(vector3);
			MEMF(vcDecalMgr_requests(vc_decal_mgr) + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u + 4u) = Vector3_y(vector3);
			MEMF(vcDecalMgr_requests(vc_decal_mgr) + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u + 8u) = Vector3_z(vector3);
			decal_spot = vcDecalMgr_requests(vc_decal_mgr);
			MEM32(decal_spot + vcDecalMgr_request_count(vc_decal_mgr) * 5u * 4u + 0xCu) = size_2;
			vcDecalMgr_request_count(vc_decal_mgr)++;
		}
	}
	return decal_spot;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, first_row_2 = 0, frame = 0, last_column_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, stack_7C = 0, stack_80 = 0, stack_84 = 0, stack_88 = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, stack_98 = 0, stack_9C = 0, stack_A0 = 0, stack_A4 = 0, stack_A8 = 0, stack_AC = 0, stack_B0 = 0, stack_B4 = 0, stack_B8 = 0, stack_BC = 0, stack_C0 = 0, stack_C4 = 0, stack_C8 = 0, stack_CC = 0, stack_1FFFF4 = 0, first_column_2 = 0, handle_3 = 0, normal_2 = 0;
	float stack_1FFFEC = 0;
	double f0 = 0, f1 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0;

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
			esi = first_column_2;
			if ((int32_t)esi <= (int32_t)last_column_2)
			{
				stack_BC = frame + 0xCu;
				stack_B4 = frame;
				stack_B8 = frame + 0x4Cu;
				stack_A8 = frame + 0xCu;
				stack_CC = frame + 0x18u;
				stack_C4 = frame + 0x58u;
				stack_88 = frame + 0x4Cu;
				stack_C8 = frame + 0x58u;
				stack_80 = frame + 0x64u;
				stack_90 = frame + 0x64u;
				stack_B0 = frame + 0x64u;
				stack_98 = frame + 0x24u;
				stack_C0 = frame + 0x4Cu;
				stack = frame + 0x30u;
				stack_A4 = frame + 0x3Cu;
				stack_A0 = frame + 0x58u;
				stack_AC = frame + 0x30u;
				stack_84 = frame + 0x58u;
				stack_7C = frame + 0x64u;
				stack_8C = frame + 0x4Cu;
				stack_94 = frame + 0x64u;
				stack_9C = frame + 0x64u;
				local->at_48 = local->at_48 + (last_column_2 - esi) * 2u + 2u;
				do
				{
					TerrainCellComputeCornerPoints(handle_3, esi, stack_1FFFF4, frame, frame + 0x24u);
					ebx = stack_BC;
					ecx = stack_B4;
					eax = stack_B8;
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t1;
					ebx = stack_A8;
					ecx = stack_CC;
					eax = stack_C4;
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t2;
					ebx = stack_88;
					ecx = stack_C8;
					eax = stack_80;
					f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
					f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax) = (float)f0;
					ebx = stack_B0;
					t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
					f0 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
					if (!(0.0f >= f0))
					{
						f1 = x87_round(1.0 / x87_round(sqrt(f0)));
						f3 = f1;
						t4 = x87_round(FLOAT_AT(ebx + 8u) * f3);
						t5 = x87_round(FLOAT_AT(ebx + 4u) * f1);
						t6 = x87_round(f3 * FLOAT_AT(ebx));
						MEMF(ebx + 8u) = (float)t4;
						MEMF(ebx + 4u) = (float)t5;
						MEMF(ebx) = (float)t6;
					}
					vector3_2 = normal_2;
					ecx = stack_90;
					vector3 = normal_2;
					y = x87_round((double)Vector3_y(vector3_2) + FLOAT_AT(ecx + 4u));
					t7 = x87_round((double)Vector3_z(vector3_2) + FLOAT_AT(ecx + 8u));
					Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_2) + FLOAT_AT(ecx));
					Vector3_y(vector3) = (float)y;
					Vector3_z(vector3) = (float)t7;
					ebx = stack;
					ecx = stack_98;
					eax = stack_C0;
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t8;
					ebx = stack_AC;
					ecx = stack_A4;
					eax = stack_A0;
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					t9 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t9;
					ebx = stack_8C;
					ecx = stack_84;
					eax = stack_7C;
					f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
					f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax) = (float)f0;
					ebx = stack_94;
					t10 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
					f0 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
					if (!(0.0f >= f0))
					{
						f1 = x87_round(1.0 / x87_round(sqrt(f0)));
						f3 = f1;
						t11 = x87_round(FLOAT_AT(ebx + 8u) * f3);
						t12 = x87_round(FLOAT_AT(ebx + 4u) * f1);
						t13 = x87_round(f3 * FLOAT_AT(ebx));
						MEMF(ebx + 8u) = (float)t11;
						MEMF(ebx + 4u) = (float)t12;
						MEMF(ebx) = (float)t13;
					}
					vector3_2 = normal_2;
					ecx = stack_9C;
					vector3 = normal_2;
					y = x87_round((double)Vector3_y(vector3_2) + FLOAT_AT(ecx + 4u));
					t14 = x87_round((double)Vector3_z(vector3_2) + FLOAT_AT(ecx + 8u));
					Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_2) + FLOAT_AT(ecx));
					Vector3_y(vector3) = (float)y;
					Vector3_z(vector3) = (float)t14;
					esi++;
				} while ((int32_t)esi <= (int32_t)last_column_2);
			}
			eax = stack_1FFFF4 + 1u;
			stack_1FFFF4 = eax;
		} while ((int32_t)eax <= (int32_t)last_row);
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
	uint32_t at_1C[3];
	uint32_t at_28[6];
	uint32_t at_40[9];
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, plane = 0, vector3 = 0;
	uint32_t start_2 = 0, planes_2 = 0;
	uint32_t t7 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0xC4u;
	frame = g_esp;
	local = (DecalBuildClipPlanes_Locals *)XBOX_PTR(frame);
	planes_2 = planes;
	start_2 = start;
	OrthonormalBasisBuildFromDirection(frame + 0x40u, direction, &ignored, &ignored_2);
	eax = local->at_40[3];
	ecx = local->at_40[6];
	local->at_1C[0] = local->at_40[0];
	edx = local->at_40[1];
	local->at_1C[1] = eax;
	eax = local->at_40[4];
	local->at_1C[2] = ecx;
	ecx = local->at_40[7];
	local->at_28[0] = edx;
	edx = local->at_40[2];
	local->at_28[1] = eax;
	eax = local->at_40[5];
	local->at_28[2] = ecx;
	ecx = local->at_40[8];
	local->at_28[3] = edx;
	local->at_28[4] = eax;
	local->at_28[5] = ecx;
	local->at_18 = frame;
	ebx = frame + 0x1Cu;
	ecx = frame + 0x28u;
	eax = local->at_18;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	local->at_18 = frame + 0x1Cu;
	ebx = local->at_18;
	ecx = frame + 0x28u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx = frame;
	eax = frame + 0x64u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(size));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(size));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(size));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	ebx = frame + 0xCu;
	eax = frame + 0x70u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(size));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(size));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(size));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	edx = frame + 0x64u;
	local->at_7C[0] = (float)-(double)local->at_64[0];
	esi = 4u;
	local->at_7C[1] = (float)-(double)local->at_64[1];
	local->at_7C[2] = (float)-(double)local->at_64[2];
	local->at_88[0] = (float)-(double)local->at_70[0];
	local->at_88[1] = (float)-(double)local->at_70[1];
	local->at_88[2] = (float)-(double)local->at_70[2];
	do
	{
		ebx = edx;
		vector3 = start_2;
		eax = edx;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
		t5 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		ebx = edx;
		vector3 = direction;
		eax = edx + 0x30u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
		t6 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t6;
		t7 = esi;
		esi = t7 - 1u;
		edx += 0xCu;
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
	uint32_t at_24[3];
	float at_30;
	uint32_t at_34;
	float at_38;
	uint32_t at_3C[2];
} PolygonClipToPlanes_Locals;

/* Clips a vertex list against a set of planes, keeping vertices on the positive side and calling
   LinePlaneIntersect to compute edge intersections, and returns the new vertex count. */
uint32_t PolygonClipToPlanes(uint32_t count, uint32_t vertices, uint32_t clipped, uint32_t plane_count, uint32_t planes)
{
	PolygonClipToPlanes_Locals *local = NULL;
	uint8_t eax = 0, ebx = 0;
	uint32_t eax_2 = 0, ebx_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, plane_count_2 = 0, vertices_2 = 0;
	uint32_t clipped_2 = 0, stack = 0;
	uint32_t t3 = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x1C8u;
	frame = g_esp;
	local = (PolygonClipToPlanes_Locals *)XBOX_PTR(frame);
	stack = count;
	clipped_2 = clipped;
	edx = count;
	vertices_2 = vertices;
	ecx = (edx * 3u) << 2;
	eax = (uint8_t)ecx;
	ecx = ecx >> 2;
	edi = frame + 0x104u;
	x86_rep_movs32(edi, vertices_2, ecx);
	x86_rep_movs8(edi + ecx * 4u, vertices_2 + ecx * 4u, 0u);
	plane_count_2 = plane_count;
	if ((int32_t)plane_count_2 > 0)
	{
		local->at_3C[0] = frame + 0x44u;
		eax_2 = planes + 0xCu;
		local->at_10[3] = eax_2;
		local->at_10[4] = plane_count_2;
		do
		{
			ecx = (edx * 3u) << 2;
			ebx = (uint8_t)ecx;
			ecx = ecx >> 2;
			esi = frame + 0x104u;
			edi = frame + 0x44u;
			x86_rep_movs32(edi, esi, ecx);
			x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
			local->at_0 = 0u;
			local->at_10[2] = eax_2 - 0xCu;
			ebx_2 = local->at_10[2];
			ecx = local->at_3C[0];
			t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			local->at_38 = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			ecx = 0u;
			f0 = x87_round((double)local->at_38 - FLOAT_AT(eax_2));
			local->at_10[1] = 0u;
			local->at_C.f = (float)f0;
			if ((int32_t)edx > 0)
			{
				local->at_3C[1] = edx - 1u;
				local->at_10[0] = frame + 0x10Cu;
				local->at_8 = frame + 0x108u;
				edi = frame + 0x104u;
				esi = frame + 0x44u;
				for (;;)
				{
					if (x87_float(local->at_C.u) >= -0.0001f)
					{
						ebx_2 = local->at_8;
						MEM32(edi) = MEM32(esi);
						MEM32(ebx_2) = MEM32(esi + 4u);
						eax_2 = local->at_10[0];
						MEM32(eax_2) = MEM32(esi + 8u);
						local->at_0 = local->at_0 + 1u;
						edi += 0xCu;
						local->at_8 = local->at_8 + 0xCu;
						local->at_10[0] = eax_2 + 0xCu;
					}
					if (ecx != local->at_3C[1])
						eax_2 = ecx + 1u;
					else
						eax_2 = 0u;
					eax_2 = frame + 0x44u + eax_2 * 3u * 4u;
					local->at_34 = eax_2;
					local->at_4.u = eax_2;
					ebx_2 = local->at_10[2];
					ecx = local->at_4.u;
					t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
					local->at_30 = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
					local->at_4.f = (float)x87_round((double)local->at_30 - FLOAT_AT(local->at_10[3]));
					if ((x87_float(local->at_C.u) >= 0.0001f && x87_float(local->at_4.u) <= -0.0001f) || (x87_float(local->at_C.u) <= -0.0001f && x87_float(local->at_4.u) >= 0.0001f))
					{
						eax_2 = LinePlaneIntersect(frame + 0x24u, local->at_10[2], esi, local->at_34);
						if (eax_2 != 0u)
						{
							eax_2 = local->at_8;
							ecx = local->at_24[1];
							MEM32(edi) = local->at_24[0];
							edx = local->at_24[2];
							MEM32(eax_2) = ecx;
							ecx = local->at_10[0];
							MEM32(ecx) = edx;
							edi += 0xCu;
							local->at_0 = local->at_0 + 1u;
							local->at_8 = eax_2 + 0xCu;
							local->at_10[0] = ecx + 0xCu;
						}
						edx = stack;
					}
					local->at_C.u = local->at_4.u;
					esi += 0xCu;
					eax_2 = local->at_10[1] + 1u;
					local->at_10[1] = eax_2;
					if ((int32_t)edx <= (int32_t)eax_2)
						break;
					ecx = local->at_10[1];
				}
				eax_2 = local->at_10[3];
			}
			stack = local->at_0;
			edx = stack;
			t3 = local->at_10[4];
			eax_2 += 0x10u;
			local->at_10[3] = eax_2;
			local->at_10[4] = t3 - 1u;
		} while (t3 != 1u);
	}
	edi = clipped_2;
	ecx = (edx * 3u) << 2;
	eax = (uint8_t)ecx;
	ecx = ecx >> 2;
	esi = frame + 0x104u;
	x86_rep_movs32(edi, esi, ecx);
	x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
	g_esp = g_esp + 0x1C8u;
	return edx;
}

typedef volatile struct
{
	uint32_t at_0[9];
	uint32_t at_24[9];
	uint32_t at_48[9];
	uint32_t at_6C[12];
	float at_9C[3];
	uint32_t at_A8;
	uint32_t at_AC[16];
} DecalBuildTextureMatrix_Locals;

/* Makes the matrix that takes a point of the ground to a decal's texture: relative to the decal's place,
   in the frame of the surface's normal, scaled by one over its size. */
void DecalBuildTextureMatrix(uint32_t result, uint32_t position, uint32_t direction, uint32_t size)
{
	DecalBuildTextureMatrix_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, vector3 = 0;
	uint32_t saved_result = 0;
	float stack_15C = 0, stack = 0, stack_164 = 0;

	g_esp = g_esp - 0x158u;
	frame = g_esp;
	local = (DecalBuildTextureMatrix_Locals *)XBOX_PTR(frame);
	saved_result = result;
	vector3 = position;
	local->at_0[0] = 0x3F800000u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = 0u;
	local->at_0[4] = 0x3F800000u;
	local->at_0[5] = 0u;
	local->at_0[6] = 0u;
	local->at_0[7] = 0u;
	local->at_0[8] = 0x3F800000u;
	stack_164 = (float)-(double)Vector3_x(vector3);
	stack = (float)-(double)Vector3_y(vector3);
	stack_15C = (float)-(double)Vector3_z(vector3);
	OrthonormalBasisBuildFromDirection(frame + 0x110u, direction, &ignored, &ignored_2);
	MatrixRotateX(frame, 0xBFC90FDBu);
	Matrix3x3Multiply(frame + 0xECu, frame + 0x110u, frame);
	Matrix3x3Invert(frame + 0x134u, frame + 0xECu);
	edx = float_to_bits((float)x87_round(1.0 / x87_float(size)));
	local->at_48[0] = edx;
	local->at_48[4] = edx;
	local->at_48[8] = edx;
	local->at_48[1] = 0u;
	local->at_48[2] = 0u;
	local->at_48[3] = 0u;
	local->at_48[5] = 0u;
	local->at_48[6] = 0u;
	local->at_48[7] = 0u;
	Matrix3x3Multiply(frame + 0x24u, frame + 0x134u, frame + 0x48u);
	local->at_6C[0] = 0x3F800000u;
	local->at_6C[1] = 0u;
	local->at_6C[2] = 0u;
	local->at_6C[3] = 0u;
	local->at_6C[4] = 0u;
	local->at_6C[5] = 0x3F800000u;
	local->at_6C[6] = 0u;
	local->at_6C[7] = 0u;
	local->at_6C[8] = 0u;
	local->at_6C[9] = 0u;
	local->at_6C[10] = 0x3F800000u;
	local->at_6C[11] = 0u;
	local->at_9C[0] = stack_164;
	local->at_9C[1] = stack;
	local->at_9C[2] = stack_15C;
	local->at_A8 = 0x3F800000u;
	eax = local->at_24[3];
	ecx = local->at_24[6];
	local->at_AC[0] = local->at_24[0];
	edx = local->at_24[1];
	local->at_AC[1] = eax;
	eax = local->at_24[4];
	local->at_AC[2] = ecx;
	ecx = local->at_24[7];
	local->at_AC[4] = edx;
	edx = local->at_24[2];
	local->at_AC[5] = eax;
	eax = local->at_24[5];
	local->at_AC[6] = ecx;
	ecx = local->at_24[8];
	local->at_AC[8] = edx;
	local->at_AC[9] = eax;
	local->at_AC[10] = ecx;
	local->at_AC[3] = 0u;
	local->at_AC[7] = 0u;
	local->at_AC[11] = 0u;
	local->at_AC[12] = 0u;
	local->at_AC[13] = 0u;
	local->at_AC[14] = 0u;
	local->at_AC[15] = 0x3F800000u;
	Matrix4x4Multiply(saved_result, frame + 0x6Cu, frame + 0xACu);
	g_esp = g_esp + 0x158u;
}

typedef volatile struct
{
	uint32_t at_0[7];
	uint32_t at_1C[3];
	float at_28;
	uint8_t gap_2C[4];
	float at_30;
} DecalMgrAddTriangles_Locals;

/* Adds a clipped polygon to the manager's ring of triangles as a fan, each corner raised 1 above the
   ground with its texture coordinates from the decal's matrix; hands back how many triangles. */
uint32_t DecalMgrAddTriangles(uint32_t ring, uint32_t count, uint32_t points, uint32_t matrix)
{
	DecalMgrAddTriangles_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, triangle_capacity = 0, triangle_count = 0, triangle_head = 0, triangles = 0, vc_decal_mgr = 0, vector3 = 0;
	uint32_t points_2 = 0, stack_1FFFFC = 0;
	uint32_t t4 = 0, t5 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (DecalMgrAddTriangles_Locals *)XBOX_PTR(frame);
	points_2 = points;
	eax = count - 2u;
	local->at_1C[0] = 0u;
	local->at_1C[1] = 0x3F800000u;
	local->at_1C[2] = 0u;
	local->at_0[6] = eax;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0x34u;
		return eax;
	}
	local->at_0[4] = frame + 0x1Cu;
	vc_decal_mgr = ring;
	local->at_0[2] = frame + 0x1Cu;
	local->at_0[5] = frame + 0x1Cu;
	stack_1FFFFC = points + 0x18u;
	local->at_0[0] = eax;
	do
	{
		triangle_head = vcDecalMgr_triangle_head(vc_decal_mgr);
		triangle_count = vcDecalMgr_triangle_count(vc_decal_mgr);
		triangle_capacity = vcDecalMgr_triangle_capacity(vc_decal_mgr);
		eax = triangle_head + triangle_count;
		edi = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, triangle_capacity);
		if (edi != triangle_head || triangle_count == 0u)
			vcDecalMgr_triangle_count(vc_decal_mgr) = triangle_count + 1u;
		else
			vcDecalMgr_triangle_head(vc_decal_mgr) = x86_srem64((uint32_t)((int32_t)(triangle_head + 1u) >> 31), triangle_head + 1u, triangle_capacity);
		edx = edi * 0x3Cu;
		local->at_0[1] = vcDecalMgr_triangles(vc_decal_mgr) + edx;
		ebx = local->at_0[2];
		vector3 = points_2;
		eax = local->at_0[1];
		f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		edi = stack_1FFFFC;
		triangles = vcDecalMgr_triangles(vc_decal_mgr);
		local->at_0[3] = edi - 0xCu;
		local->at_0[1] = triangles + edx + 0xCu;
		ebx = local->at_0[4];
		ecx = local->at_0[3];
		eax = local->at_0[1];
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ecx = vcDecalMgr_triangles(vc_decal_mgr) + edx + 0x18u;
		local->at_0[1] = edi;
		local->at_0[3] = ecx;
		ebx = local->at_0[5];
		ecx = local->at_0[1];
		eax = local->at_0[3];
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
			Matrix4x4TransformPoint(frame + 0x28u, vcDecalMgr_triangles(vc_decal_mgr) + ebx, matrix);
			ebx += 0xCu;
			edi += 8u;
			t4 = ebp;
			ebp = t4 - 1u;
			MEMF(vcDecalMgr_triangles(vc_decal_mgr) + edi + 0x1Cu) = (float)x87_round(x87_round((double)local->at_28 * 0.5) + 0.5);
			MEMF(vcDecalMgr_triangles(vc_decal_mgr) + edi + 0x20u) = (float)x87_round(x87_round((double)local->at_30 * 0.5) + 0.5);
		} while (t4 != 1u);
		t5 = local->at_0[0];
		stack_1FFFFC = stack_1FFFFC + 0xCu;
		local->at_0[0] = t5 - 1u;
	} while (t5 != 1u);
	eax = local->at_0[6];
	g_esp = g_esp + 0x34u;
	return eax;
}

/* Makes the decals asked for (vcDecalMgr.requests): for each, takes the ground's average normal around
   the place (SurfaceComputeAverageNormal), cuts the terrain's triangles there to the decal's square
   (PolygonClipToPlanes) and gives the group's next decal the time, the cell and the triangles
   (DecalMgrAddTriangles); empties the requests. */
void DecalMgrBuildPendingDecals(uint32_t handle, uint32_t *p_ebx, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, frame = 0, groups = 0, ignored = 0, ignored_2 = 0, request_count = 0, requests = 0, terrain = 0, terrain_2 = 0, vc_class = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_decal_mgr_handle = 0, vc_terrain = 0, vertex_count = 0, vertex_count_2 = 0;
	uint32_t t1 = 0, t9 = 0;
	uint64_t t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x240u;
	frame = g_esp;
	vc_decal_mgr_handle = handle;
	edx = vcObjectCacheHandle;
	ebp = 0u;
	if (vc_decal_mgr_handle != edx)
	{
		if (vc_decal_mgr_handle == ebp || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
		{
			vc_decal_mgr = vcObjectCacheData;
			vc_decal_mgr_2 = 0u;
		}
		else
		{
			edx = vc_decal_mgr_handle;
			vc_class = vcClassByType(vc_decal_mgr_handle >> 16);
			vcObjectCacheHandle = edx;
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
	if (terrain_2 != edx)
	{
		if (terrain_2 == ebp || (terrain_2 & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x1Cu) = ebp;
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
	MEM32(frame + 0x4Cu) = ebp;
	if ((int32_t)t1 <= (int32_t)ebp)
	{
		vcDecalMgr_request_count(vc_decal_mgr_2) = ebp;
		g_esp = g_esp + 0x240u;
		return;
	}
	MEM32(frame + 0xB4u) = frame + 0x40u;
	MEM32(frame + 0xB0u) = frame + 0x34u;
	MEM32(frame + 0xA0u) = frame + 0x94u;
	MEM32(frame + 0xCu) = ebx;
	MEM32(frame + 0xACu) = frame + 0x40u;
	MEM32(frame + 0x84u) = frame + 0x34u;
	MEM32(frame + 0xA8u) = frame + 0x88u;
	MEM32(frame + 0x30u) = ebp;
	MEM32(frame + 8u) = edi;
	do
	{
		requests = vcDecalMgr_requests(vc_decal_mgr_2);
		groups = vcDecalMgr_groups(vc_decal_mgr_2);
		ecx = MEM32(requests + ebp + 0xCu) * 0x34u;
		f0 = FLOAT_AT(ecx + groups + 0x14u);
		MEMF(frame + 0x20u) = (float)f0;
		edi_2 = ecx + groups;
		MEM32(frame + 0x34u) = MEM32(requests + ebp);
		MEMF(frame + 0x38u) = (float)FLOAT_AT(vcDecalMgr_requests(vc_decal_mgr_2) + ebp + 4u);
		MEMF(frame + 0x3Cu) = (float)FLOAT_AT(vcDecalMgr_requests(vc_decal_mgr_2) + ebp + 8u);
		MEMF(frame + 0x40u) = (float)f0;
		MEMF(frame + 0x44u) = (float)f0;
		MEMF(frame + 0x48u) = (float)f0;
		ebx_2 = MEM32(frame + 0xB0u);
		ecx = MEM32(frame + 0xB4u);
		eax = MEM32(frame + 0xA0u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ebx_2 = MEM32(frame + 0x84u);
		ecx = MEM32(frame + 0xACu);
		eax = MEM32(frame + 0xA8u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		terrain = vcDecalMgr_terrain(vc_decal_mgr_2);
		MEM32(frame + 4u) = frame + 0x54u;
		MEM32(frame) = frame + 0x88u;
		TerrainWorldToGrid(terrain, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2);
		TerrainWorldToGrid(vcDecalMgr_terrain(vc_decal_mgr_2), frame + 0x94u, frame + 0x78u, &ignored, &ignored_2);
		TerrainWorldToGrid(vcDecalMgr_terrain(vc_decal_mgr_2), frame + 0x34u, frame + 0x60u, &ecx, &edx);
		MEMD(frame) = FLOAT_AT(frame + 0x78u);
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x001319BEu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		ecx = g_ecx;
		f0_2 = x87_pop();
		t4 = x87_ftol(f0_2);
		edx = t4 >> 32;
		MEMD(frame) = FLOAT_AT(frame + 0x80u);
		MEM32(frame + 0x50u) = t4;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x001319D6u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		ecx = g_ecx;
		f0_2 = x87_pop();
		t5 = x87_ftol(f0_2);
		edx = t5 >> 32;
		MEMD(frame) = FLOAT_AT(frame + 0x54u);
		MEM32(frame + 0x18u) = t5;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x001319EBu, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		ecx = g_ecx;
		f0_2 = x87_pop();
		t6 = x87_ftol(f0_2);
		edx = t6 >> 32;
		MEMD(frame) = FLOAT_AT(frame + 0x5Cu);
		MEM32(frame + 0x24u) = t6;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x00131A00u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		ecx = g_ecx;
		f0_2 = x87_pop();
		t7 = x87_ftol(f0_2);
		edx = t7 >> 32;
		MEMD(frame) = FLOAT_AT(frame + 0x60u);
		MEM32(frame + 0x2Cu) = t7;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x00131A15u, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		ecx = g_ecx;
		f0_2 = x87_pop();
		t8 = x87_ftol(f0_2);
		edx = t8 >> 32;
		MEMD(frame) = FLOAT_AT(frame + 0x68u);
		MEM32(frame + 0x28u) = t8;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(crt_floor, 0x00131A2Au, 3, MEM32(frame), MEM32(frame + 4u), MEM32(frame + 8u));
		f0_2 = x87_pop();
		ebx_2 = x87_ftol(f0_2);
		eax = MEM32(frame + 0x50u);
		if ((int32_t)eax >= 1)
		{
			ecx = MEM32(MEM32(frame + 0x1Cu) + 0xC0u) - 2u;
			if ((int32_t)eax <= (int32_t)ecx)
			{
				edx = MEM32(frame + 0x24u);
				if ((int32_t)edx >= 1 && (int32_t)edx <= (int32_t)ecx)
				{
					ecx = MEM32(frame + 0x18u);
					if ((int32_t)ecx >= 1)
					{
						edx = MEM32(MEM32(frame + 0x1Cu) + 0xC4u) - 2u;
						if ((int32_t)ecx <= (int32_t)edx)
						{
							ecx = MEM32(frame + 0x2Cu);
							if ((int32_t)ecx >= 1 && (int32_t)ecx <= (int32_t)edx)
							{
								edx = MEM32(frame + 0x18u);
								MEM32(frame + 4u) = ecx;
								MEM32(frame) = MEM32(frame + 0x24u);
								SurfaceComputeAverageNormal(frame + 0x6Cu, vcDecalMgr_terrain(vc_decal_mgr_2), eax, edx, MEM32(frame), MEM32(frame + 4u));
								ebp = MEM32(frame + 0x20u);
								DecalBuildTextureMatrix(frame + 0xB8u, frame + 0x34u, frame + 0x6Cu, ebp);
								DecalBuildClipPlanes(frame + 0xF8u, frame + 0x34u, frame + 0x6Cu, ebp);
								ecx = MEM32(edi_2 + 0x18u);
								eax = MEM32(edi_2 + 0x1Cu) + ecx;
								ebp = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(edi_2 + 0x20u));
								if (ebp != ecx || MEM32(edi_2 + 0x1Cu) == 0u)
									MEM32(edi_2 + 0x1Cu) = MEM32(edi_2 + 0x1Cu) + 1u;
								else
									MEM32(edi_2 + 0x18u) = x86_srem64((uint32_t)((int32_t)(ecx + 1u) >> 31), ecx + 1u, MEM32(edi_2 + 0x20u));
								ebp = ebp << 4;
								MEM32(MEM32(edi_2 + 0x24u) + ebp + 4u) = shl32((uint32_t)((int32_t)ebx_2 >> 2), (int)(MEM32(MEM32(frame + 0x1Cu) + 0xD8u) & 0x1Fu)) + ((int32_t)MEM32(frame + 0x28u) >> 2);
								MEM32(MEM32(edi_2 + 0x24u) + ebp) = vcGameTime;
								MEM32(MEM32(edi_2 + 0x24u) + ebp + 0xCu) = 0u;
								eax = (uint32_t)vcDecalMgr_triangle_count(vc_decal_mgr_2) + vcDecalMgr_triangle_head(vc_decal_mgr_2);
								edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, (uint32_t)vcDecalMgr_triangle_capacity(vc_decal_mgr_2));
								ecx = MEM32(edi_2 + 0x24u);
								eax = MEM32(frame + 0x18u);
								MEM32(frame + 0x20u) = eax;
								MEM32(ecx + ebp + 8u) = edx;
								if ((int32_t)eax <= (int32_t)MEM32(frame + 0x2Cu))
								{
									do
									{
										eax = MEM32(frame + 0x50u);
										t9 = MEM32(frame + 0x24u);
										MEM32(frame + 0x18u) = eax;
										if ((int32_t)eax <= (int32_t)t9)
										{
											do
											{
												ecx = MEM32(frame + 0x20u);
												MEM32(frame + 4u) = frame + 0x21Cu;
												edx = MEM32(frame + 0x18u);
												MEM32(frame) = frame + 0x1F8u;
												TerrainCellComputeCornerPoints(vcDecalMgr_terrain(vc_decal_mgr_2), edx, ecx, MEM32(frame), MEM32(frame + 4u));
												vertex_count = PolygonClipToPlanes(3u, frame + 0x1F8u, frame + 0x198u, 4u, frame + 0xF8u);
												vertex_count_2 = vertex_count;
												eax = PolygonClipToPlanes(3u, frame + 0x21Cu, frame + 0x138u, 4u, frame + 0xF8u);
												MEM32(frame + 0xA4u) = eax;
												if ((int32_t)vertex_count_2 >= 3)
												{
													edx = MEM32(edi_2 + 0x24u) + ebp + 0xCu;
													MEM32(frame + 4u) = frame + 0xB8u;
													MEM32(frame) = frame + 0x198u;
													MEM32(frame + 0x28u) = edx;
													eax = DecalMgrAddTriangles(vc_decal_mgr_2, vertex_count_2, MEM32(frame), MEM32(frame + 4u));
													ecx = MEM32(frame + 0x28u);
													edx = MEM32(ecx) + eax;
													eax = MEM32(frame + 0xA4u);
													MEM32(ecx) = edx;
												}
												if ((int32_t)eax >= 3)
												{
													edx = MEM32(edi_2 + 0x24u);
													MEM32(frame + 4u) = frame + 0xB8u;
													ebx_2 = edx + ebp + 0xCu;
													MEM32(frame) = frame + 0x138u;
													eax = DecalMgrAddTriangles(vc_decal_mgr_2, eax, MEM32(frame), MEM32(frame + 4u));
													MEM32(ebx_2) = MEM32(ebx_2) + eax;
												}
												ecx = MEM32(frame + 0x24u);
												eax = MEM32(frame + 0x18u) + 1u;
												MEM32(frame + 0x18u) = eax;
											} while ((int32_t)eax <= (int32_t)ecx);
										}
										ecx = MEM32(frame + 0x2Cu);
										eax = MEM32(frame + 0x20u) + 1u;
										MEM32(frame + 0x20u) = eax;
									} while ((int32_t)eax <= (int32_t)ecx);
								}
								ebp = MEM32(frame + 0x30u);
							}
						}
					}
				}
			}
		}
		request_count = vcDecalMgr_request_count(vc_decal_mgr_2);
		eax = MEM32(frame + 0x4Cu) + 1u;
		ebp += 0x14u;
		MEM32(frame + 0x4Cu) = eax;
		MEM32(frame + 0x30u) = ebp;
	} while ((int32_t)eax < (int32_t)request_count);
	edi_2 = MEM32(frame + 8u);
	ebx_2 = MEM32(frame + 0xCu);
	vcDecalMgr_request_count(vc_decal_mgr_2) = 0;
	g_esp = g_esp + 0x240u;
	*p_ebx = ebx_2;
	*p_edi = edi_2;
}

/* Takes off the front of each decal group's ring the decals older than the group's life_ms. */
void DecalMgrRetireExpired(uint32_t handle)
{
	uint32_t ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, vc_decal_mgr = 0, vc_decal_mgr_handle = 0;
	uint32_t stack = 0, saved_ecx = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, vc_decal_mgr_2 = 0;
	uint32_t t1 = 0;

	vc_decal_mgr_handle = handle;
	ecx = 0u;
	if (vc_decal_mgr_handle != vcObjectCacheHandle)
	{
		if (vc_decal_mgr_handle == ecx || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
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
	saved_ecx = ecx;
	if (vcDecalMgr_group_count(vc_decal_mgr) <= (int32_t)ecx)
		return;
	stack_10 = ecx;
	do
	{
		ecx = vcDecalMgr_groups(vc_decal_mgr);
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
			vc_decal_mgr = vc_decal_mgr_2;
			edx = stack_14;
		}
		MEM32(ecx + 0x18u) = esi;
		MEM32(ecx + 0x1Cu) = edx;
		ecx = saved_ecx + 1u;
		saved_ecx = ecx;
		stack_10 = stack_10 + 0x34u;
	} while ((int32_t)ecx < vcDecalMgr_group_count(vc_decal_mgr));
}

/* The per-frame step of a terrain's decal manager (TerrainBuildRenderObjects): makes the decals asked
   for (DecalMgrBuildPendingDecals), retires the old (DecalMgrRetireExpired) and lists in each group's
   visible the decals whose terrain cell is in view, with their vertex count. */
uint32_t DecalMgrBuildVisibleList(uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, terrain = 0, vc_class = 0, vc_decal_mgr = 0, vc_decal_mgr_2 = 0, vc_terrain = 0;
	uint32_t stack = 0, stack_8 = 0, vc_decal_mgr_3 = 0;

	edx = vcObjectCacheHandle;
	ebx = handle;
	edi = 0u;
	if (ebx != edx)
	{
		if (ebx == edi || (ebx & ~0xFFFFFFu) != 0u)
		{
			vc_decal_mgr = vcObjectCacheData;
			vc_decal_mgr_2 = 0u;
		}
		else
		{
			vc_class = vcClassByType(ebx >> 16);
			edx = ebx;
			vcObjectCacheHandle = edx;
			vc_decal_mgr = MEM32((ebx & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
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
	if (terrain != edx)
	{
		if (terrain == edi || (terrain & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = terrain;
			vc_terrain = MEM32((terrain & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(terrain >> 16)));
			vcObjectCacheData = vc_terrain;
			ebp = vc_terrain;
		}
	}
	else
		ebp = vc_decal_mgr;
	DecalMgrBuildPendingDecals(ebx, &ebx, &edi);
	DecalMgrRetireExpired(ebx);
	eax = vcDecalMgr_group_count(vc_decal_mgr_2);
	ecx = 0u;
	if ((int32_t)edi < (int32_t)eax)
	{
		eax = 0u;
		do
		{
			MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + eax + 0x28u) = edi;
			MEM32(vcDecalMgr_groups(vc_decal_mgr_2) + eax + 0x2Cu) = edi;
			ecx++;
			eax += 0x34u;
		} while ((int32_t)ecx < vcDecalMgr_group_count(vc_decal_mgr_2));
	}
	stack = edi;
	if (vcDecalMgr_group_count(vc_decal_mgr_2) <= (int32_t)edi)
		return eax;
	stack_8 = edi;
	do
	{
		ecx = vcDecalMgr_groups(vc_decal_mgr_2);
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
			vc_decal_mgr_2 = vc_decal_mgr_3;
			edi = 0u;
		}
		eax = stack + 1u;
		stack = eax;
		stack_8 = stack_8 + 0x34u;
	} while ((int32_t)eax < vcDecalMgr_group_count(vc_decal_mgr_2));
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint32_t at_14[18];
} vcDecalMgrDraw_Locals;

/* Draws each group's visible decals with its texture and color, a new one fading in over fade_in_ms and
   an old one out over the last fade_out_ms of its life. */
void vcDecalMgrDraw(uint32_t handle, uint32_t camera)
{
	vcDecalMgrDraw_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, vc_decal_mgr = 0, vc_decal_mgr_handle = 0, vc_object_cache_handle = 0, vertices = 0;
	uint32_t stack = 0, stack_64 = 0, saved_ecx = 0, stack_6C = 0, stack_70 = 0, stack_74 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (vcDecalMgrDraw_Locals *)XBOX_PTR(frame);
	ecx = vcObjectCacheHandle;
	local->at_0[2] = vcGameTime;
	vc_decal_mgr_handle = handle;
	ebp = 0u;
	if (vc_decal_mgr_handle != ecx)
	{
		if (vc_decal_mgr_handle == ebp || (vc_decal_mgr_handle & ~0xFFFFFFu) != 0u)
			stack_74 = ebp;
		else
		{
			vcObjectCacheHandle = vc_decal_mgr_handle;
			vc_decal_mgr = MEM32((vc_decal_mgr_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_decal_mgr_handle >> 16)));
			vcObjectCacheData = vc_decal_mgr;
			stack_74 = vc_decal_mgr;
		}
		edi = stack_74;
	}
	else
	{
		edi = vcObjectCacheData;
		stack_74 = edi;
	}
	RenderMaterialBind(ebp, camera, &ignored, &ignored_2);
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
		vcRenderStates(59) = edx;
		g_ecx = 0x40304u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142C73u, 0);
	}
	edx = 0x302u;
	if (vcRenderStates(62) != 0x302u)
	{
		vcRenderStates(62) = edx;
		g_ecx = 0x40344u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142C91u, 0);
	}
	edx = 0x303u;
	if (vcRenderStates(63) != 0x303u)
	{
		vcRenderStates(63) = edx;
		g_ecx = 0x40348u;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142CAFu, 0);
	}
	if (vcRenderStates(64) != ebp)
	{
		edx = 0u;
		vcRenderStates(64) = ebp;
		g_ecx = 0x4035Cu;
		g_edx = edx;
		x86_call(D3DDevice_SetRenderState_Simple, 0x00142CC9u, 0);
	}
	t2 = MEM32(edi);
	ebx = MEM32(edi + 4u);
	local->at_0[1] = ebp;
	if ((int32_t)t2 <= (int32_t)ebp)
	{
		g_esp = g_esp + 0x5Cu;
		return;
	}
	do
	{
		if (MEM32(ebx + 0x28u) != ebp)
		{
			vertices = VertexBufferLockSpace(2u, MEM32(ebx + 0x2Cu), frame);
			stack_70 = vertices;
			esi = 0u;
			stack = 0u;
			stack_64 = ebp;
			if ((int32_t)ebp < (int32_t)MEM32(ebx + 0x28u))
			{
				do
				{
					edx = MEM32(ebx + 0x24u);
					esi = MEM32(ebx + 8u);
					ecx = (uint32_t)MEM16(MEM32(ebx + 0x30u) + stack_64 * 2u) << 4;
					eax = MEM32(ecx + edx);
					ecx += edx;
					edx = local->at_0[2] - eax;
					eax = MEM32(ebx + 4u);
					saved_ecx = ecx;
					if ((int32_t)(eax - esi) <= (int32_t)edx)
					{
						eax -= edx;
						eax = eax * 0xFFu;
						ebp = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, esi) << 24;
					}
					else
					{
						esi = MEM32(ebx + 0xCu);
						if ((int32_t)esi <= (int32_t)edx)
							ebp = 0xFF000000u;
						else
						{
							eax = edx;
							eax = eax * 0xFFu;
							ebp = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, esi) << 24;
						}
					}
					stack_6C = 0u;
					if ((int32_t)MEM32(ecx + 0xCu) > 0)
					{
						local->at_0[4] = 0x48u;
						local->at_0[3] = frame + 0x14u;
						do
						{
							eax = MEM32(ecx + 8u) + stack_6C;
							edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(edi + 8u)) * 0x3Cu + MEM32(edi + 0xCu);
							eax = edx;
							local->at_14[0] = MEM32(eax);
							local->at_14[1] = MEM32(eax + 4u);
							local->at_14[2] = MEM32(eax + 8u);
							local->at_14[4] = MEM32(edx + 0x24u);
							local->at_14[5] = MEM32(edx + 0x28u);
							local->at_14[3] = MEM32(ebx + 0x10u) | ebp;
							eax = edx + 0xCu;
							local->at_14[6] = MEM32(eax);
							local->at_14[7] = MEM32(eax + 4u);
							local->at_14[8] = MEM32(eax + 8u);
							local->at_14[10] = MEM32(edx + 0x2Cu);
							local->at_14[11] = MEM32(edx + 0x30u);
							local->at_14[9] = MEM32(ebx + 0x10u) | ebp;
							eax = edx + 0x18u;
							local->at_14[12] = MEM32(eax);
							local->at_14[13] = MEM32(eax + 4u);
							local->at_14[14] = MEM32(eax + 8u);
							local->at_14[16] = MEM32(edx + 0x34u);
							local->at_14[17] = MEM32(edx + 0x38u);
							local->at_14[15] = MEM32(ebx + 0x10u) | ebp;
							x86_rep_movs32(stack_70, local->at_0[3], local->at_0[4] >> 2);
							ecx = saved_ecx;
							eax = stack_6C + 1u;
							stack_70 = stack_70 + 0x48u;
							edi = stack_74;
							stack_6C = eax;
						} while ((int32_t)eax < (int32_t)MEM32(ecx + 0xCu));
					}
					esi = stack + MEM32(ecx + 0xCu);
					eax = stack_64 + 1u;
					stack = esi;
					stack_64 = eax;
				} while ((int32_t)eax < (int32_t)MEM32(ebx + 0x28u));
				ebp = 0u;
			}
			vc_object_cache_handle = MEM32(ebx);
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if (vc_object_cache_handle == ebp || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					eax = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					eax = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = eax;
				}
			}
			else
				eax = vcObjectCacheData;
			TextureStageBind(edx, eax, ebp);
			DoNothing();
			VertexBufferSetStream(2u);
			x86_call(D3DDevice_DrawVertices, 0x00142EEEu, 3, 5u, local->at_0[0], esi * 3u);
		}
		ecx = MEM32(edi);
		ebx += 0x34u;
		eax = local->at_0[1] + 1u;
		local->at_0[1] = eax;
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
