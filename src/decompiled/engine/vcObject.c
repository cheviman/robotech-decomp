/**
 *    Name:        engine/vcObject.c
 *    Description: the engine's vcObject class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcObject class create: a scene object of 0x21C bytes (vcSceneObjectInit) with no model and no
   children. */
uint32_t vcObject_Create(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, esi = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x0013A71Du, 2, 1u, 0x21Cu);
	eax = g_eax;
	esi = eax;
	vcSceneObjectInit(saved_handle, esi, 0x14u);
	return esi;
}

/* The vcObject class destroy: lets go of its model (+0xBC) and of each child object (the count at
   +0x1E4, 0x24 bytes each from +0xC0), takes it out of the scene, lets go of the objects in its two
   lists of three (+0x1E8, +0x1F4) and frees it. */
uint32_t vcObject_Destroy(uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, vc_object = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_object = object;
	vcObjectRelease(vcObject_model(vc_object));
	esi = 0u;
	if (vcObject_child_count(vc_object) > 0)
	{
		edi = vc_object + 0xC0u;
		do
		{
			vcObjectRelease(MEM32(edi));
			esi++;
			edi += 0x24u;
		} while ((int32_t)esi < vcObject_child_count(vc_object));
	}
	edx = saved_handle;
	vcSceneObjectRemove(edx, vc_object);
	esi = 0u;
	edi = vc_object + 0x1E8u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		esi++;
		edi += 4u;
	} while ((int32_t)esi < 3);
	esi = 0u;
	edi = vc_object + 0x1F4u;
	do
	{
		eax = MEM32(edi);
		if (eax == 0u)
			break;
		vcObjectRelease(eax);
		esi++;
		edi += 4u;
	} while ((int32_t)esi < 3);
	g_edx = edx;
	x86_call(crt_free, 0x0013A7D5u, 1, vc_object);
	eax = g_eax;
	return eax;
}

/* The vcObject class collect: collects its model and each child object, and hands back the changed bits
   with theirs. */
uint32_t vcObject_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, vc_object = 0;
	uint32_t saved_list = 0, saved_changed = 0;

	saved_changed = changed;
	saved_list = list;
	vc_object = object;
	eax = vcObjectCollectChanged(vcObject_model(vc_object), list);
	ebp = saved_changed | eax;
	esi = 0u;
	if (vcObject_child_count(vc_object) <= 0)
		return ebp;
	edi = vc_object + 0xC0u;
	do
	{
		eax = vcObjectCollectChanged(MEM32(edi), saved_list);
		ebp |= eax;
		esi++;
		edi += 0x24u;
	} while ((int32_t)esi < vcObject_child_count(vc_object));
	return ebp;
}

/* Filters the valid objects of the object's arrays at +0x1E8 and +0x1F4 with
   ObjectArrayFilterValidObjects and then spawns through SceneGraphCollectObjectsWithTransform, unless
   the object's +0x90 flag bit 1 is set. */
uint32_t EffectSpawnInstancesFromBoxFiltered(uint32_t esi, uint32_t query_box, uint32_t query_sphere)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, sphere = 0;
	uint32_t saved_query_sphere = 0, saved_query_box = 0;

	g_esp = g_esp - 8u;
	saved_query_box = query_box;
	saved_query_sphere = query_sphere;
	eax = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	if ((MEM8(esi + 0x90u) & 2u) == 0u)
	{
		sphere = query_sphere;
		ebx = esi + 0x1F4u;
		eax = ObjectArrayFilterValidObjects(3u, ebx, sphere);
		ebp = esi + 0x1E8u;
		edi = eax;
		eax = ObjectArrayFilterValidObjects(3u, ebp, saved_query_sphere);
		eax = SceneGraphCollectObjectsWithTransform(esi, esi + 0x24u, saved_query_box, saved_query_sphere, 3u - edi, esi + edi * 4u + 0x1F4u, 3u - eax, esi + eax * 4u + 0x1E8u, edi, ebx, eax, ebp, 1u, g_esp + 4u, g_esp);
	}
	g_esp = g_esp + 8u;
	return eax;
}

/* The vcObject size in bytes: 0x21C, plus the sizes of its model and each child object when asked with
   the children; 0 if it has no model. */
uint32_t vcObject_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, model = 0, vc_object = 0;
	uint32_t saved_with_children = 0;

	saved_with_children = with_children;
	vc_object = object;
	model = vcObject_model(vc_object);
	if (model != vcObjectCacheHandle)
	{
		if (model == 0u || (model & ~0xFFFFFFu) != 0u)
			return 0u;
		vcObjectCacheHandle = model;
		eax = MEM32((model & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(model >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
	}
	else
		eax = vcObjectCacheData;
	if (eax == 0u)
		return 0u;
	eax = with_children;
	if (eax == 0u)
		return 0x21Cu;
	eax = vcObjectGetSize(vcObject_model(vc_object), eax);
	edi = eax + 0x21Cu;
	esi = 0u;
	if (vcObject_child_count(vc_object) <= 0)
		return edi;
	ebx = vc_object + 0xC0u;
	do
	{
		eax = vcObjectGetSize(MEM32(ebx), saved_with_children);
		edi += eax;
		esi++;
		ebx += 0x24u;
	} while ((int32_t)esi < vcObject_child_count(vc_object));
	return edi;
}

/* The vcObject class reload: skips the 0x38 bytes of its place and settings, reloads its model (+0xBC,
   vcObjectReload), then reads the count of its children and reloads each child object (0x24 bytes apart
   from +0xC0). Hands back 1. */
uint32_t vcObject_Reload(uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	ecx = vcObjectCacheHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x14u);
	eax = MEM32(ebx_2 + 0xBCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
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
	edx = MEM32(eax + 4u);
	esi_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x38u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	MEM32(g_esp + 0x24u) = edx;
	x86_call(vcFileSkip_entry, 0x0013A9F4u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(ebx_2 + 0xBCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcObjectReload_entry, 0x0013AA01u, 0);
	ecx = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013AA0Cu, 0);
	eax = MEM32(g_esp + 0x34u);
	g_esp = g_esp + 0x18u;
	edi_2 = 0u;
	if ((int32_t)eax > 0)
	{
		ebx_2 += 0xC0u;
		do
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(ebx_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcObjectReload_entry, 0x0013AA29u, 0);
			eax = MEM32(g_esp + 0x24u);
			g_esp = g_esp + 8u;
			edi_2++;
			ebx_2 += 0x24u;
		} while ((int32_t)edi_2 < (int32_t)eax);
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
	return 1u;
}

/* Resolves an object handle through vcObjectCache, and either calls RayIntersectTriangleListNearest on
   its geometry or, when the sub-object at 0xBC has children, walks the child list transforming each via
   MatrixMultiply4x4 and calling RayIntersectTransformedBox to intersect the ray. */
uint32_t RayIntersectObjectHierarchy(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t probe_ray, uint32_t flags, uint32_t query)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = probe_ray;
	MEM32(g_esp + 0xCu) = flags;
	MEM32(g_esp + 0x10u) = query;
	edx = vcObjectCacheHandle;
	g_esp = g_esp - 0xB0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0xB8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (ebp_2 != edx)
	{
		if (ebp_2 == 0u || (ebp_2 & ~0xFFFFFFu) != 0u)
		{
			esi_2 = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			ecx = vcClassByType(ebp_2 >> 16);
			edx = ebp_2;
			vcObjectCacheHandle = edx;
			esi_2 = MEM32((ebp_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi_2;
			eax = esi_2;
		}
	}
	else
	{
		esi_2 = vcObjectCacheData;
		eax = esi_2;
	}
	ecx = MEM32(eax + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			esi_2 = ecx;
		}
	}
	ecx = MEM32(esi_2 + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		edx = MEM32(eax + 0xCu);
		MEM32(g_esp + 0x38u) = MEM32(eax);
		MEM32(g_esp + 0x40u) = MEM32(eax + 0x18u);
		ecx = MEM32(eax + 0x10u);
		MEM32(g_esp + 0x3Cu) = edx;
		edx = MEM32(eax + 4u);
		MEM32(g_esp + 0x4Cu) = ecx;
		ecx = MEM32(eax + 8u);
		MEM32(g_esp + 0x48u) = edx;
		edx = MEM32(eax + 0x1Cu);
		MEM32(g_esp + 0x58u) = ecx;
		ecx = MEM32(eax + 0x20u);
		MEM32(g_esp + 0x50u) = edx;
		edx = MEM32(eax + 0x14u);
		MEM32(g_esp + 0x60u) = ecx;
		ecx = MEM32(eax + 0x28u);
		MEM32(g_esp + 0x5Cu) = edx;
		edx = MEM32(eax + 0x24u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx;
		MEM32(g_esp + 0x70u) = ecx;
		ecx = MEM32(esi_2 + 0x10u);
		MEM32(g_esp + 0x6Cu) = edx;
		edx = MEM32(eax + 0x2Cu);
		eax = MEM32(esi_2 + 0x58u);
		ebx_2 = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi;
		MEM32(g_esp + 0x4Cu) = 0u;
		MEM32(g_esp + 0x5Cu) = 0u;
		MEM32(g_esp + 0x6Cu) = 0u;
		MEM32(g_esp + 0x78u) = edx;
		MEM32(g_esp + 0x7Cu) = 0x3F800000u;
		if ((int32_t)ecx > 0)
		{
			edi_2 = eax + 0x28u;
			do
			{
				eax = g_esp + 0x40u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2 + 0x18u;
				edx = g_esp + 0x88u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				MatrixMultiply4x4(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
				ecx = MEM32(g_esp + 0x9Cu);
				edx = MEM32(g_esp + 0xACu);
				MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x8Cu);
				eax = MEM32(g_esp + 0x90u);
				MEM32(g_esp + 0x2Cu) = ecx;
				ecx = MEM32(g_esp + 0xA0u);
				MEM32(g_esp + 0x34u) = eax;
				eax = MEM32(g_esp + 0x94u);
				MEM32(g_esp + 0x30u) = edx;
				edx = MEM32(g_esp + 0xB0u);
				MEM32(g_esp + 0x38u) = ecx;
				ecx = MEM32(g_esp + 0xA4u);
				MEM32(g_esp + 0x40u) = eax;
				eax = MEM32(g_esp + 0xBCu);
				MEM32(g_esp + 0x3Cu) = edx;
				edx = MEM32(g_esp + 0xB4u);
				MEM32(g_esp + 0x44u) = ecx;
				ecx = MEM32(g_esp + 0xC0u);
				MEM32(g_esp + 0x1Cu) = eax;
				eax = MEM32(g_esp + 0xDCu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				MEM32(g_esp + 0x4Cu) = edx;
				edx = MEM32(g_esp + 0xC8u);
				MEM32(g_esp + 0x24u) = ecx;
				ecx = MEM32(g_esp + 0xD8u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				MEM32(g_esp + 0x2Cu) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2;
				edx = g_esp + 0x28u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				eax = g_esp + 0x38u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				eax = RayIntersectTransformedBox(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp + 0x24u;
				if (eax != 0u && (MEM8(g_esp + 0xCCu) & 1u) != 0u)
					break;
				eax = MEM32(esi_2 + 0x10u);
				ebx_2++;
				edi_2 += 0x80u;
			} while ((int32_t)ebx_2 < (int32_t)eax);
		}
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xB0u;
		g_esp = g_esp + 0x14u;
		return eax;
	}
	edx = MEM32(g_esp + 0xC8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	edx = MEM32(g_esp + 0xC8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	edx = MEM32(g_esp + 0xC8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(esi_2 + 0x5Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	eax = RayIntersectTriangleListNearest(ebx, ebp_2, esi_2, edi, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u), MEM32(g_esp + 0x1Cu));
	g_esp = g_esp + 0x20u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xB0u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Resolves an object handle through vcObjectCache and walks the sub-object's child list, transforming
   each child via MatrixMultiply4x4 and calling SphereSweepAgainstBox and SphereSweepAgainstTriangles to
   find the closest collision hit. */
uint32_t CollisionSweepObjectHierarchy(uint32_t handle, uint32_t sweep_trace)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_sweep_trace = 0;

	g_esp = g_esp - 0xB0u;
	saved_sweep_trace = sweep_trace;
	edx = vcObjectCacheHandle;
	ebp = handle;
	if (ebp != edx)
	{
		if (ebp == 0u || (ebp & ~0xFFFFFFu) != 0u)
		{
			edi = vcObjectCacheData;
			eax = 0u;
		}
		else
		{
			ecx = vcClassByType(ebp >> 16);
			edx = ebp;
			vcObjectCacheHandle = edx;
			edi = MEM32((ebp & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
			eax = edi;
		}
	}
	else
	{
		edi = vcObjectCacheData;
		eax = edi;
	}
	ecx = MEM32(eax + 0xBCu);
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			vcObjectCacheHandle = ecx;
			ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(ecx >> 16) + 0x6Cu));
			vcObjectCacheData = ecx;
			edi = ecx;
		}
	}
	ecx = MEM32(edi + 0x14u);
	if ((int32_t)ecx <= 0)
	{
		MEM32(g_esp + 0x30u) = MEM32(eax);
		MEM32(g_esp + 0x34u) = MEM32(eax + 0xCu);
		MEM32(g_esp + 0x38u) = MEM32(eax + 0x18u);
		ecx = MEM32(edi + 0x58u);
		MEM32(g_esp + 0x40u) = MEM32(eax + 4u);
		MEM32(g_esp + 0x44u) = MEM32(eax + 0x10u);
		MEM32(g_esp + 0x48u) = MEM32(eax + 0x1Cu);
		MEM32(g_esp + 0x50u) = MEM32(eax + 8u);
		MEM32(g_esp + 0x54u) = MEM32(eax + 0x14u);
		MEM32(g_esp + 0x58u) = MEM32(eax + 0x20u);
		MEM32(g_esp + 0x60u) = MEM32(eax + 0x24u);
		edx = MEM32(eax + 0x28u);
		MEM32(g_esp + 0x68u) = MEM32(eax + 0x2Cu);
		eax = MEM32(edi + 0x10u);
		ebx = 0u;
		MEM32(g_esp + 0x3Cu) = 0u;
		MEM32(g_esp + 0x4Cu) = 0u;
		MEM32(g_esp + 0x5Cu) = 0u;
		MEM32(g_esp + 0x64u) = edx;
		MEM32(g_esp + 0x6Cu) = 0x3F800000u;
		if ((int32_t)eax <= 0)
		{
			g_esp = g_esp + 0xB0u;
			return eax;
		}
		esi = ecx + 0x28u;
		do
		{
			MatrixMultiply4x4(g_esp + 0x70u, esi + 0x18u, g_esp + 0x30u);
			ecx = MEM32(g_esp + 0x70u);
			edx = MEM32(g_esp + 0x80u);
			MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x90u);
			MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x94u);
			eax = MEM32(g_esp + 0x98u);
			MEM32(g_esp + 0xCu) = ecx;
			ecx = MEM32(g_esp + 0x74u);
			MEM32(g_esp + 0x10u) = edx;
			edx = MEM32(g_esp + 0x84u);
			MEM32(g_esp + 0x2Cu) = eax;
			eax = MEM32(g_esp + 0xA8u);
			MEM32(g_esp + 0x18u) = ecx;
			ecx = MEM32(g_esp + 0x78u);
			MEM32(g_esp + 0x1Cu) = edx;
			edx = MEM32(g_esp + 0x88u);
			MEM32(g_esp + 8u) = eax;
			eax = saved_sweep_trace;
			MEM32(g_esp + 0x24u) = ecx;
			ecx = MEM32(g_esp + 0xA0u);
			MEM32(g_esp + 0x28u) = edx;
			edx = MEM32(g_esp + 0xA4u);
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 4u) = edx;
			SphereSweepAgainstBox(esi, g_esp + 0xCu, g_esp, ebp, eax, eax);
			eax = MEM32(edi + 0x10u);
			ebx++;
			esi += 0x80u;
		} while ((int32_t)ebx < (int32_t)eax);
		g_esp = g_esp + 0xB0u;
		return eax;
	}
	edx = sweep_trace;
	eax = SphereSweepAgainstTriangles(ecx, MEM32(edi + 0x5Cu), eax, eax + 0x24u, ebp, edx, edx);
	g_esp = g_esp + 0xB0u;
	return eax;
}

/* Resolves the handles arg0 and arg3 through vcClassByType, and when the arg3 object has byte 0x2C bit 1
   set while the arg0 object's byte 0x90 bit 2 is clear, scans the arg0 object's three-entry slot array
   at 0x1E8 for arg3 and, if absent, addrefs it with vcObjectAddRef and stores it there. */
uint32_t ObjectAddRefSlot(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	eax = handle;
	ecx = vcObjectCacheHandle;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			edi = 0u;
		}
		else
		{
			ecx = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			edi = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		edi = eax;
	}
	edx = object_handle;
	if (edx != ecx)
	{
		if (edx == 0u || (edx & ~0xFFFFFFu) != 0u)
			return eax;
		ecx = vcClassByType(edx >> 16);
		vcObjectCacheHandle = edx;
		eax = MEM32((edx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
		vcObjectCacheData = eax;
	}
	if (eax == 0u || (MEM8(eax + 0x2Cu) & 1u) == 0u || (MEM8(edi + 0x90u) & 2u) != 0u)
		return eax;
	esi = 0u;
	ecx = edi + 0x1E8u;
	for (;;)
	{
		eax = MEM32(ecx);
		if (eax == edx)
			return eax;
		if (eax == 0u)
			break;
		esi++;
		ecx += 4u;
		if ((int32_t)esi >= 3)
			return eax;
	}
	eax = vcObjectAddRef(edx);
	MEM32(edi + esi * 4u + 0x1E8u) = eax;
	return eax;
}

/* Resolves a vcObjectCacheHandle to the object it names, reusing vcObjectCacheData when the handle
   matches and otherwise indexing the table at vcClassByType(handle >> 16) + 0x6Cu by (handle & 0xFFFFu)
   * 0x4Cu, then writing the object pointer (data + 0x1F4) through arg1 and returning 3. */
uint32_t ObjectCacheResolve(uint32_t handle, uint32_t object_out)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(object_out) = vcObjectCacheData + 0x1F4u;
		return 3u;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(object_out) = 0x1F4u;
		return 3u;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(object_out) = eax + 0x1F4u;
	return 3u;
}

/* Resolves the object handle through vcClassByType and writes the address of its three-entry reference
   slot array at 0x1E8 (the one ObjectAddRefSlot fills) into arg1, returning 3. */
uint32_t ObjectGetRefSlotArray(uint32_t handle, uint32_t slots_out)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(slots_out) = vcObjectCacheData + 0x1E8u;
		return 3u;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(slots_out) = 0x1E8u;
		return 3u;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(slots_out) = eax + 0x1E8u;
	return 3u;
}

/* Sets the instance's 3x3 matrix (at the object's start, position at +0x24) to the orthonormal basis
   built from the direction between its position and arg0, zeroing the direction's y when flag bit 8 of
   +0x1E0 is set, using VectorNormalize and Matrix3x3Transpose. */
uint32_t EffectInstanceOrientFromPosition(uint32_t ebp, uint32_t esi, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, ignored = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0x3F800000u;
	MEM32(g_esp + 8u) = 0u;
	stack_38 = esi + 0x24u;
	stack_3C = g_esp + 0x24u;
	ebx = stack_38;
	ecx = position;
	eax = stack_3C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	if ((MEM8(esi + 0x1E0u) & 8u) != 0u)
		MEM32(g_esp + 0x28u) = 0u;
	VectorNormalize(ecx, g_esp + 0x24u, &ignored, &ebx, &ebp, &ignored64);
	stack_3C = g_esp + 0x24u;
	stack = g_esp;
	stack_38 = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_3C;
	eax = stack_38;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	VectorNormalize(ecx, g_esp + 0xCu, &ignored, &ebx, &ebp, &ignored64);
	stack_38 = g_esp + 0xCu;
	stack_3C = g_esp + 0x24u;
	stack = g_esp + 0x18u;
	ebx = stack_3C;
	ecx = stack_38;
	eax = stack;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	ecx = g_esp + 0x18u;
	VectorNormalize(ecx, ecx, &ignored, &ebx, &ebp, &ignored64);
	Matrix3x3Transpose(esi, g_esp + 0xCu);
	g_esp = g_esp + 0x30u;
	return ebp;
}

/* Copies the source scene object's bounds, hit bounds, child count and child object list into the object
   cached by vcObjectCacheHandle, releasing old children with vcObjectRelease and re-inserting bounds
   with SceneObjectInsertBoundsAndHitBounds. */
void SceneObjectCopyBoundsAndChildCount(uint32_t handle, uint32_t model_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_3 = 0;
	uint32_t stack = 0;

	stack = handle;
	eax = stack;
	ecx = vcObjectCacheHandle;
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = eax;
			edx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = ecx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	edi = model_handle;
	if (edi != ecx && edi != 0u && (edi & ~0xFFFFFFu) == 0u)
	{
		ecx = vcClassByType(edi >> 16);
		vcObjectCacheHandle = edi;
		vcObjectCacheData = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
	}
	vcObjectAddRef(edi);
	vcObjectRelease(MEM32(esi + 0xBCu));
	ebp = 0u;
	MEM32(esi + 0xBCu) = edi;
	if (edi != 0u)
	{
		if (edi != vcObjectCacheHandle)
		{
			if ((edi & ~0xFFFFFFu) != 0u)
				edi = 0u;
			else
			{
				vcObjectCacheHandle = edi;
				edi = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(edi >> 16) + 0x6Cu));
				vcObjectCacheData = edi;
			}
		}
		else
			edi = vcObjectCacheData;
		eax = MEM32(edi + 4u);
		stack = eax;
		if ((int32_t)eax > 8)
			stack = 8u;
		if ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u))
		{
			ebx = esi + 0xC0u;
			do
			{
				vcObjectRelease(MEM32(ebx));
				MEM32(ebx) = 0u;
				ebx += 0x24u;
				ebp++;
			} while ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u));
		}
		MEM32(esi + 0x1E4u) = stack;
		MEM32(esi + 0x60u) = MEM32(edi + 0x28u);
		MEM32(esi + 0x64u) = MEM32(edi + 0x2Cu);
		MEM32(esi + 0x68u) = MEM32(edi + 0x30u);
		MEM32(esi + 0x6Cu) = MEM32(edi + 0x34u);
		MEM32(esi + 0x70u) = MEM32(edi + 0x38u);
		MEM32(esi + 0x74u) = MEM32(edi + 0x3Cu);
		MEM32(esi + 0x78u) = MEM32(edi + 0x40u);
		MEM32(esi + 0x7Cu) = MEM32(edi + 0x44u);
		MEM32(esi + 0x80u) = MEM32(edi + 0x48u);
		MEM32(esi + 0x84u) = MEM32(edi + 0x4Cu);
		MEM32(esi + 0x88u) = MEM32(edi + 0x50u);
		MEM32(esi + 0x8Cu) = MEM32(edi + 0x54u);
		if ((MEM8(edi) & 2u) != 0u)
		{
			eax = SceneObjectGetChildCount(edi);
			MEM32(esi + 0x200u) = eax;
		}
		SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
		return;
	}
	edi = 0u;
	if ((int32_t)ebp < (int32_t)MEM32(esi + 0x1E4u))
	{
		ebx = esi + 0xC0u;
		do
		{
			vcObjectRelease(MEM32(ebx));
			ebx += 0x24u;
			edi++;
		} while ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u));
	}
	MEM32(esi + 0x1E4u) = ebp;
	MEM32(esi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x70u) = 0xFF7FFFFFu;
	MEM32(esi + 0x74u) = 0xFF7FFFFFu;
	MEM32(esi + 0x60u) = 0x7F7FFFFFu;
	MEM32(esi + 0x64u) = 0x7F7FFFFFu;
	MEM32(esi + 0x68u) = 0x7F7FFFFFu;
	MEM32(esi + 0x84u) = 0xFF7FFFFFu;
	MEM32(esi + 0x88u) = 0xFF7FFFFFu;
	MEM32(esi + 0x8Cu) = 0xFF7FFFFFu;
	MEM32(esi + 0x78u) = 0x7F7FFFFFu;
	MEM32(esi + 0x7Cu) = 0x7F7FFFFFu;
	MEM32(esi + 0x80u) = 0x7F7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &ignored, &ignored_3);
}

/* Stores the given object as the child at index arg1 in the cached scene object's child array, adding a
   reference with vcObjectAddRef and releasing the previous child with vcObjectRelease. */
void SceneObjectSetChild(uint32_t handle, uint32_t index, uint32_t child_handle)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		esi = vcObjectCacheData;
		edi = index;
		if ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u))
		{
			ebx = child_handle;
			vcObjectAddRef(ebx);
			edx = edi * 9u;
			eax = MEM32(esi + edx * 4u + 0xC0u);
			esi = esi + edx * 4u + 0xC0u;
			vcObjectRelease(eax);
			MEM32(esi) = ebx;
		}
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		esi = 0u;
		edi = index;
		if ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u))
		{
			ebx = child_handle;
			vcObjectAddRef(ebx);
			edx = edi * 9u;
			eax = MEM32(esi + edx * 4u + 0xC0u);
			esi = esi + edx * 4u + 0xC0u;
			vcObjectRelease(eax);
			MEM32(esi) = ebx;
		}
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	esi = eax;
	edi = index;
	if ((int32_t)edi < (int32_t)MEM32(esi + 0x1E4u))
	{
		ebx = child_handle;
		vcObjectAddRef(ebx);
		edx = edi * 9u;
		eax = MEM32(esi + edx * 4u + 0xC0u);
		esi = esi + edx * 4u + 0xC0u;
		vcObjectRelease(eax);
		MEM32(esi) = ebx;
	}
}

/* For piece arg1 of the piece array at +0xC4 (count at +0x1E4), sets the piece's time to vcGameTime,
   zeroes its value and clears flag bit 1. */
void EffectPieceReset(uint32_t handle, uint32_t index)
{
	uint32_t eax = 0, ecx = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		ecx = index;
		if ((int32_t)ecx <= (int32_t)MEM32(eax + 0x1E4u))
		{
			eax += ecx * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		ecx = index;
		if ((int32_t)ecx <= (int32_t)MEM32(eax + 0x1E4u))
		{
			eax += ecx * 9u * 4u;
			MEM32(eax + 0xDCu) = vcGameTime;
			ecx = MEM32(eax + 0xC4u) & ~2u;
			MEM32(eax + 0xCCu) = 0u;
			MEM32(eax + 0xC4u) = ecx;
		}
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	ecx = index;
	if ((int32_t)ecx <= (int32_t)MEM32(eax + 0x1E4u))
	{
		eax += ecx * 9u * 4u;
		MEM32(eax + 0xDCu) = vcGameTime;
		ecx = MEM32(eax + 0xC4u) & ~2u;
		MEM32(eax + 0xCCu) = 0u;
		MEM32(eax + 0xC4u) = ecx;
	}
}

/* Sets +0x210 (morph_start_time) of the vcObject a handle names: the time the vertex morph began, the
   one vcMeshSubmitGeometry takes from the game time to get how far along it is. EffectCreateSceneObjects
   and SceneAttachmentCreateFromTemplate give each scene object of an effect the time of the message that
   made it. */
void vcObjectSetMorphStartTime(uint32_t handle, uint32_t start_time)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x210u) = start_time;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x210u) = start_time;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x210u) = start_time;
}

/* Sets +0x200 (morph_mode) of the vcObject a handle names: the bits vcMeshSubmitGeometry reads to pick
   the two vertex frames of its meshes (1 loops through them, 2 ping-pong, 4 plays them once, 8 holds two
   frames blended, 0x10 loops a range). ThrustEffectSetBoost sets 8. */
void vcObjectSetMorphMode(uint32_t handle, uint32_t mode)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		MEM32(vcObjectCacheData + 0x200u) = mode;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x200u) = mode;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x200u) = mode;
}

/* Sets +0x204, +0x208 and +0x20C of the vcObject a handle names: the two vertex frames to hold
   (morph_frame_a, morph_frame_b: in mode 0x10 the ends of the range) and the fraction between them
   (morph_blend). ThrustEffectSetBoost passes frames 0 and 5 and the boost, so a thrust flame follows the
   speed. */
void vcObjectSetMorphBlend(uint32_t handle, uint32_t frame_a, uint32_t frame_b, uint32_t blend)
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
	MEM32(eax + 0x204u) = frame_a;
	MEM32(eax + 0x208u) = frame_b;
	MEM32(eax + 0x20Cu) = blend;
}

/* Sets flag bit 0x10 of +0x1E0, records vcGameTime at +0x214 and arg1 at +0x218, i.e. marks the effect's
   pieces active with a start time and a value. */
void EffectPiecesActivate(uint32_t handle, uint32_t duration_ms)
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
	MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) | 0x10u;
	MEM32(eax + 0x214u) = vcGameTime;
	MEM32(eax + 0x218u) = duration_ms;
}

/* Clears flag bit 0x10 of the object's +0x1E0, the counterpart of EffectPiecesActivate. */
void EffectPiecesDeactivate(uint32_t handle)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) & ~0x10u;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		MEM32(0x1E0u) = MEM32(0x1E0u) & ~0x10u;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0x1E0u) = MEM32(eax + 0x1E0u) & ~0x10u;
}

/* The vcObject class copy: fills the new object from the given one (0x87 words), then gives it the same
   model (SceneObjectCopyBoundsAndChildCount) and the same children (SceneObjectSetChild), copies its
   scene object part and clears its two lists of effects. Hands back the new object. */
uint32_t vcObject_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, vc_object = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	edx = handle;
	if (edx != vcObjectCacheHandle)
	{
		if (edx == 0u || (edx & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(edx >> 16);
			vcObjectCacheHandle = edx;
			ebx = MEM32((edx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	vc_object = source;
	eax = 0u;
	x86_rep_movs32(ebx, vc_object, 0x87u);
	MEM32(ebx + 0xBCu) = 0u;
	MEM32(ebx + 0x1E4u) = 0u;
	if (vcObject_child_count(vc_object) > 0)
	{
		ecx = ebx + 0xC0u;
		do
		{
			MEM32(ecx) = 0u;
			ecx += 0x24u;
			eax++;
		} while ((int32_t)eax < vcObject_child_count(vc_object));
	}
	SceneObjectCopyBoundsAndChildCount(edx, vcObject_model(vc_object));
	esi = 0u;
	if ((int32_t)MEM32(ebx + 0x1E4u) > 0)
	{
		edi = vc_object + 0xC0u;
		do
		{
			SceneObjectSetChild(saved_handle, esi, MEM32(edi));
			edi += 0x24u;
			esi++;
		} while ((int32_t)esi < (int32_t)MEM32(ebx + 0x1E4u));
	}
	vcSceneObjectCopy(saved_handle, vc_object);
	MEM32(ebx + 0x1E8u) = 0u;
	MEM32(ebx + 0x1ECu) = 0u;
	MEM32(ebx + 0x1F0u) = 0u;
	MEM32(ebx + 0x1F4u) = 0u;
	MEM32(ebx + 0x1F8u) = 0u;
	MEM32(ebx + 0x1FCu) = 0u;
	return ebx;
}

/* The vcObject class load: hands back 0 for a file older than version 3; otherwise reads its position,
   rotation and flags (+0x90), loads its model and takes its bounds and children from it
   (SceneObjectCopyBoundsAndChildCount), loads each child object, skips the words older versions hold,
   puts it where it was read (SceneObjectSetTransform) and sets its flags 4 and 0x10, out of the scene's
   two trees (vcSceneObjectChangeFlags). Hands back 1. */
uint32_t vcObject_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	eax = MEM32(g_esp + 0xCu);
	g_esp = g_esp - 0x10u;
	if (eax < 3u)
	{
		g_esp = g_esp + 0x10u;
		g_esp = g_esp + 0x20u;
		return 0u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x30u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadTriples(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	FileReadMatrix(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x1E0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013B8EEu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x90u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013B8FBu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	eax = x86_call(vcObjectLoad_entry, 0x0013B901u, 0);
	ebp_2 = MEM32(g_esp + 0x4Cu);
	ebx_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	SceneObjectCopyBoundsAndChildCount(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2;
	x86_call(vcObjectRelease_entry, 0x0013B914u, 0);
	ecx = g_esp + 0x64u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x0013B91Fu, 0);
	eax = MEM32(g_esp + 0x6Cu);
	g_esp = g_esp + 0x3Cu;
	ebx_2 = 0u;
	if ((int32_t)eax > 0)
	{
		ebp_2 = edi_2 + 0xC0u;
		do
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			eax = x86_call(vcObjectLoad_entry, 0x0013B938u, 0);
			g_esp = g_esp + 4u;
			MEM32(ebp_2) = eax;
			ebx_2++;
			ebp_2 += 0x24u;
		} while ((int32_t)ebx_2 < (int32_t)MEM32(g_esp + 0x30u));
		ebp_2 = MEM32(g_esp + 0x24u);
	}
	if (MEM32(edi_2 + 0x1E4u) == 0u)
		MEM32(edi_2 + 0x90u) = MEM32(edi_2 + 0x90u) | 2u;
	ebx_2 = MEM32(g_esp + 0x2Cu);
	if (ebx_2 < 7u)
	{
		edx = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013B973u, 0);
		g_esp = g_esp + 8u;
	}
	if (ebx_2 < 5u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		eax = g_esp + 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		FileReadQuads(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		g_esp = g_esp + 0xCu;
	}
	if (ebx_2 < 6u)
	{
		ecx = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013B99Bu, 0);
		g_esp = g_esp + 8u;
	}
	if (ebx_2 > 7u && ebx_2 < 9u)
	{
		edx = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013B9B3u, 0);
		g_esp = g_esp + 8u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	SceneObjectSetTransform(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	x86_call(vcSceneObjectChangeFlags_entry, 0x0013B9CBu, 0);
	g_esp = g_esp + 0x18u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	g_esp = g_esp + 0x20u;
	return 1u;
}

/* Spawns one effect object per entry of the emitter's entry list via ArrayAppendSlot, positioning each
   with Matrix4x4FromRotationAndTranslation and gating emission on the object's flags, vcGameTime and the
   BoxGetCornersByDirection corner test. */
uint32_t vcObjectQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull, uint32_t sphere)
{
	uint32_t zero = 0;
	uint8_t eax_2 = 0;
	uint32_t camera_2 = 0, draw_record = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack_A4 = 0, stack_A8 = 0, saved_sphere = 0, saved_skip_cull = 0, saved_camera = 0, saved_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x90u;
	saved_handle = handle;
	saved_camera = camera;
	saved_skip_cull = skip_cull;
	saved_sphere = sphere;
	eax = handle;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	eax_2 = MEM8(esi + 0x1E0u);
	camera_2 = camera;
	ebp = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0x7Fu;
	if ((eax_2 & 4u) != 0u)
		ebp = EffectInstanceOrientFromPosition(ebp, esi, camera_2);
	eax = MEM32(esi + 0xBCu);
	if (eax != vcObjectCacheHandle)
	{
		if (eax != ebp && (eax & ~0xFFFFFFu) == 0u)
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			ebp = eax;
		}
	}
	else
		ebp = vcObjectCacheData;
	eax = camera_2 + 0x290u;
	MEM32(g_esp + 4u) = eax;
	ebx = MEM32(g_esp + 4u);
	ecx = saved_sphere;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(g_esp) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	edx = MEM32(ebp + 8u);
	ecx = 0u;
	MEMF(g_esp) = (float)x87_round(x87_round(FLOAT_AT(g_esp) - FLOAT_AT(eax + 0xCu)) * (double)Camera_field_of_view(camera_2));
	if ((int32_t)edx > 0)
	{
		edi = ebp + 0x18u;
		do
		{
			f0 = FLOAT_AT(edi);
			t2 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (f0 < t2)
				break;
			f0 = FLOAT_AT(edi);
			t3 = FLOAT_AT(g_esp);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (f0 > t3)
				break;
			eax = MEM32(esi + 0x1E4u);
			edi += 4u;
			MEM32(g_esp + 0xCu) = MEM32(g_esp + 0xCu) + eax;
			ecx++;
		} while ((int32_t)ecx < (int32_t)edx);
		camera_2 = saved_camera;
	}
	if ((int32_t)MEM32(ebp + 0xCu) <= (int32_t)MEM32(g_esp + 0xCu))
	{
		g_esp = g_esp + 0x90u;
		return eax;
	}
	PlaneSetTransformInverse(g_esp + 0x30u, camera_2 + 0x90u, esi, esi + 0x24u);
	if (saved_skip_cull == 0u)
	{
		BoxClassifyAgainstPlanes(g_esp + 0x30u, esi + 0x60u, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x90u;
			return eax;
		}
		zero = eax - 2u == 0u;
		MEM32(g_esp + 0x14u) = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	MEM32(g_esp) = g_esp + 0x30u;
	BoxGetCornersByDirection(esi + 0x60u, g_esp + 0x30u, g_esp + 0x18u, g_esp + 0x24u, &ignored, &ignored_2);
	MEM32(g_esp + 4u) = g_esp + 0x18u;
	ebx = MEM32(g_esp);
	ecx = MEM32(g_esp + 4u);
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	MEMF(g_esp + 8u) = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	eax_2 = MEM8(esi + 0x1E0u);
	MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 8u) - FLOAT_AT(g_esp + 0x3Cu));
	if ((eax_2 & 0x10u) != 0u)
	{
		ecx = MEM32(esi + 0x218u);
		edx = vcGameTime;
		eax = MEM32(esi + 0x214u) + ecx;
		MEM32(g_esp + 0x10u) = 1u;
		if (eax <= edx)
		{
			g_esp = g_esp + 0x90u;
			return eax;
		}
		eax -= edx;
		MEM32(g_esp + 8u) = eax;
		f0 = (double)(int32_t)MEM32(g_esp + 8u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(g_esp + 8u) = ecx;
		f1 = (double)(int32_t)MEM32(g_esp + 8u);
		if ((int32_t)ecx < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		MEMF(g_esp + 4u) = (float)x87_round(f0 / f1);
	}
	eax = MEM32(esi + 0x1E4u);
	ebp = 0u;
	if ((int32_t)eax <= 0)
	{
		if ((MEM8(esi + 0x90u) & 2u) == 0u)
			eax = EffectSpawnInstancesFromBoxFiltered(esi, esi + 0x60u, saved_sphere);
		g_esp = g_esp + 0x90u;
		return eax;
	}
	ecx = MEM32(g_esp + 0x10u) & 1u;
	MEM32(g_esp + 8u) = ecx;
	ebx = esi + 0xE0u;
	for (;;)
	{
		edx = MEM32(g_esp + 0x10u);
		MEM32(ebx - 0x1Cu) = edx;
		if (ecx != 0u)
			MEM32(ebx) = MEM32(g_esp + 4u);
		eax = MEM32(ebx - 0x20u);
		if (eax != vcObjectCacheHandle)
		{
			if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			{
				eax = MEM32(esi + 0x1E4u);
				ebx += 0x24u;
				ebp++;
				if ((int32_t)eax <= (int32_t)ebp)
					break;
				continue;
			}
			vcObjectCacheHandle = eax;
			edx = MEM32(vcClassByType(eax >> 16) + 0x6Cu);
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + edx);
			vcObjectCacheData = eax;
			edi = eax;
		}
		else
			edi = vcObjectCacheData;
		if (edi == 0u)
		{
			eax = MEM32(esi + 0x1E4u);
			ebx += 0x24u;
			ebp++;
			if ((int32_t)eax <= (int32_t)ebp)
				break;
			continue;
		}
		if (ecx == 0u)
		{
			if (MEM32(edi + 0x3Cu) != 1u)
			{
				edx = saved_camera;
				stack_A4 = 0u;
				stack_A8 = edx;
			}
			else
			{
				stack_A4 = 1u;
				stack_A8 = saved_camera;
			}
		}
		else
		{
			stack_A4 = 1u;
			MEM32(ebx) = MEM32(g_esp + 4u);
			stack_A8 = saved_camera;
		}
		draw_record = ArrayAppendSlot(edx, stack_A8, stack_A4);
		DrawRecord_depth_BITS(draw_record) = MEM32(g_esp);
		ecx = MEM32(g_esp + 0xCu);
		DrawRecord_object(draw_record) = saved_handle;
		DrawRecord_draw(draw_record) = ObjectDrawIndexed_VA;
		MEM32(draw_record + 0x48u) = ecx + ebp;
		DrawRecord_sort_order(draw_record) = MEM32(edi + 0x40u);
		edx = MEM32(ebx - 0x20u);
		MEM32(draw_record + 0x54u) = MEM32(g_esp + 0x14u);
		DrawRecord_sort_handle(draw_record) = edx;
		Matrix4x4FromRotationAndTranslation(draw_record, esi, esi + 0x24u);
		ecx = MEM32(g_esp + 8u);
		eax = MEM32(esi + 0x1E4u);
		ebx += 0x24u;
		ebp++;
		if ((int32_t)eax <= (int32_t)ebp)
			break;
	}
	if ((MEM8(esi + 0x90u) & 2u) == 0u)
		eax = EffectSpawnInstancesFromBoxFiltered(esi, esi + 0x60u, saved_sphere);
	g_esp = g_esp + 0x90u;
	return eax;
}

/* Registers the vcObject class (type 7, room for 0x400 objects) with its callbacks, and its object type
   for the scene with the functions that sweep, ray-test and make effect instances of its hierarchy. */
void vcObject_Register(uint32_t edx)
{
	uint32_t ecx = 0;

	edx = (edx & ~0xFFu) | MEM8(VcObjectText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp + 0x28u, 0u, 0x17u);
	ecx = MEM32(VcObjectText_VA + 0x4u);
	MEM32(g_esp + 0x2Cu) = MEM32(VcObjectText_VA);
	MEM32(g_esp + 0x58u) = 4u;
	MEM32(g_esp + 0x64u) = vcObject_Collect_VA;
	MEM32(g_esp + 0x7Cu) = vcObject_GetSize_VA;
	MEM32(g_esp + 0x5Cu) = vcObject_Create_VA;
	MEM32(g_esp + 0x74u) = vcObject_Copy_VA;
	MEM32(g_esp + 0x60u) = vcObject_Destroy_VA;
	MEM32(g_esp + 0x68u) = vcObject_Load_VA;
	MEM32(g_esp + 0x6Cu) = vcObject_Reload_VA;
	MEM32(g_esp + 0x28u) = 7u;
	MEM32(g_esp + 0x30u) = ecx;
	MEM8(g_esp + 0x34u) = edx;
	MEM32(g_esp + 0x50u) = 9u;
	vcRegisterClass(g_esp + 0x28u, 0x400u);
	x86_rep_stos32(g_esp, 0u, 0xAu);
	MEM32(g_esp + 0x20u) = ObjectCacheGetData_VA;
	MEM32(g_esp + 8u) = vcObjectQueueDraw_VA;
	MEM32(g_esp + 0xCu) = CollisionSweepObjectHierarchy_VA;
	MEM32(g_esp + 0x1Cu) = RayIntersectObjectHierarchy_VA;
	MEM32(g_esp + 0x10u) = ObjectAddRefSlot_VA;
	MEM32(g_esp + 0x14u) = ObjectCacheResolve_VA;
	MEM32(g_esp + 0x18u) = ObjectGetRefSlotArray_VA;
	vcSceneObjectRegisterType(7u, g_esp);
	g_esp = g_esp + 0x84u;
}

/* Resolves the object's vcObjectCacheHandle through vcClassByType and draws its indexed geometry with
   D3DDevice_SetIndices and D3DDevice_DrawIndexedVertices, branching to MeshDrawIndexedGeometry when the
   object's flag bit 2 is set. */
uint32_t ObjectDrawIndexed(uint32_t camera, uint32_t item)
{
	uint32_t camera_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_esi = 0, stack = 0, stack_C = 0, stack_20 = 0, stack_24 = 0, stack_28 = 0, saved_item = 0, saved_camera = 0;

	saved_camera = camera;
	saved_item = item;
	edx = vcObjectCacheHandle;
	ebp = item;
	eax = MEM32(ebp + 0x40u);
	if (eax != edx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		{
			eax = vcObjectCacheData;
			stack_C = 0u;
		}
		else
		{
			edx = eax;
			ecx = vcClassByType(eax >> 16);
			vcObjectCacheHandle = edx;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
			stack_C = eax;
		}
	}
	else
	{
		eax = vcObjectCacheData;
		stack_C = eax;
	}
	ecx = MEM32(stack_C + 0xBCu);
	esi = MEM32(ebp + 0x48u);
	saved_esi = esi;
	stack = 0u;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			return eax;
		edx = ecx;
		eax = vcClassByType(ecx >> 16);
		vcObjectCacheHandle = edx;
		eax = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
		vcObjectCacheData = eax;
	}
	ebx = eax;
	if (ebx == 0u)
		return eax;
	ecx = MEM32(ebp + 0x44u);
	edi = ebx + 0x60u;
	if (ecx != edx)
	{
		if (ecx == 0u || (ecx & ~0xFFFFFFu) != 0u)
			return eax;
		vcObjectCacheHandle = ecx;
		eax = vcClassByType(ecx >> 16);
		ecx = MEM32((ecx & 0xFFFFu) * 0x4Cu + MEM32(eax + 0x6Cu));
		vcObjectCacheData = ecx;
		ebp = ecx;
	}
	else
		ebp = eax;
	if (ebp == 0u)
		return eax;
	esi = MEM32(edi + 0x1Cu) + esi * 3u * 8u;
	edx = x86_urem64(0u, saved_esi, MEM32(ebx + 4u));
	eax = MEM32(esi + 0xCu);
	if (eax == 0u)
		return eax;
	if ((MEM8(edi + 8u) & 4u) != 0u)
		stack = 1u;
	camera_2 = camera;
	RenderMaterialBind(stack_C + edx * 9u * 4u + 0xC0u, camera_2, &ignored, &ignored_2, &ebx, &ebp, &esi, &edi);
	if ((MEM8(ebx) & 2u) == 0u)
	{
		VertexBufferSetStream(MEM32(edi));
		edi = MEM32(edi + 4u) + MEM32(esi);
		if ((MEM8(ebp + 0x34u) & 0x40u) != 0u || stack != 0u)
		{
			stack_20 = 0u;
			stack_24 = 0u;
			stack_28 = 0u;
		}
		else
		{
			eax = stack_C;
			stack_20 = 3u;
			stack_24 = eax + 0x1E8u;
			stack_28 = eax + 0x1F4u;
		}
		LightEnableFromObjectLists(stack_28, stack_24, stack_20);
		TransformSetOrDefault(saved_item);
		x86_call(D3DDevice_SetIndices, 0x00146596u, 2, 0u, edi);
		eax = x86_call(D3DDevice_DrawIndexedVertices, 0x001465A5u, 3, 5u, MEM32(esi + 0x10u), MEM32(esi + 0x14u));
		return eax;
	}
	edx = saved_camera;
	return MeshDrawIndexedGeometry(edx, stack_C, edi, ebp, esi, edx, saved_item);
}

void vcObject_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Destroy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectSpawnInstancesFromBoxFiltered_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EffectSpawnInstancesFromBoxFiltered(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Reload(g_ebx, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RayIntersectObjectHierarchy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RayIntersectObjectHierarchy(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CollisionSweepObjectHierarchy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CollisionSweepObjectHierarchy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectAddRefSlot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectAddRefSlot(ARG32(0), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectCacheResolve_entry(void)
{
	g_eax = ObjectCacheResolve(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectGetRefSlotArray_entry(void)
{
	g_eax = ObjectGetRefSlotArray(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EffectInstanceOrientFromPosition_entry(void)
{
	g_ebp = EffectInstanceOrientFromPosition(g_ebp, g_esi, ARG32(0));
	g_esp += 4u;
}

void SceneObjectCopyBoundsAndChildCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectCopyBoundsAndChildCount(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectSetChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectSetChild(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectPieceReset_entry(void)
{
	EffectPieceReset(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectSetMorphStartTime_entry(void)
{
	vcObjectSetMorphStartTime(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectSetMorphMode_entry(void)
{
	vcObjectSetMorphMode(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void vcObjectSetMorphBlend_entry(void)
{
	vcObjectSetMorphBlend(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void EffectPiecesActivate_entry(void)
{
	EffectPiecesActivate(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EffectPiecesDeactivate_entry(void)
{
	EffectPiecesDeactivate(ARG32(0));
	g_esp += 4u;
}

void vcObject_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObject_Load(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObjectQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcObjectQueueDraw(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcObject_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcObject_Register(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectDrawIndexed_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectDrawIndexed(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
