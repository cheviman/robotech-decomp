/**
 *    Name:        engine/vcLight.c
 *    Description: the engine's vcLight class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The create callback of vcLight: allocates its 0x40 bytes and fills them with its defaults (0.5 in the
   first three words, 1.0 at +0x1C, 4 in its flags at +0x24, 1 at +0x28, no entry in the lights'
   quadtree). */
uint32_t vcLight_Create(uint32_t edx)
{
	uint32_t eax = 0;

	g_edx = edx;
	x86_call(crt_malloc, 0x00127FD7u, 1, 0x40u);
	eax = g_eax;
	MEM32(eax) = 0x3F000000u;
	MEM32(eax + 4u) = 0x3F000000u;
	MEM32(eax + 8u) = 0x3F000000u;
	MEM32(eax + 0xCu) = 0u;
	MEM32(eax + 0x10u) = 0u;
	MEM32(eax + 0x14u) = 0u;
	MEM32(eax + 0x18u) = 0u;
	MEM32(eax + 0x1Cu) = 0x3F800000u;
	MEM32(eax + 0x20u) = 0u;
	MEM32(eax + 0x24u) = 4u;
	MEM32(eax + 0x28u) = 1u;
	MEM32(eax + 0x2Cu) = 0u;
	MEM32(eax + 0x30u) = 0u;
	MEM32(eax + 0x34u) = 0u;
	MEM32(eax + 0x38u) = 0u;
	MEM32(eax + 0x3Cu) = 0u;
	return eax;
}

/* The destroy callback of vcLight: takes its entry (+0x3C) out of the lights' quadtree and frees it. */
uint32_t vcLight_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t eax = 0, ignored = 0, vc_light = 0;

	vc_light = object;
	vcQuadtreeRemove(vcLightQuadtree, vcLight_quadtree_entry(vc_light), &ignored, &edx);
	g_edx = edx;
	x86_call(crt_free, 0x0012803Bu, 1, vc_light);
	eax = g_eax;
	return eax;
}

/* Hands back the size of a vcLight: 0x40 bytes. */
uint32_t vcLight_GetSize(void)
{
	return 0x40u;
}

/* Destroys the world quadtree at 0x240C0C with vcQuadtreeDestroy and clears the global. */
uint32_t LightQuadtreeDestroy(uint32_t edx)
{
	uint32_t ignored = 0;

	vcQuadtreeDestroy(vcLightQuadtree, &ignored, &edx);
	vcLightQuadtree = 0u;
	return edx;
}

/* The copy callback of vcLight: copies the other's 0x40 bytes and clears the entry in the lights'
   quadtree (+0x3C), which the copy has not got. Hands back the new record. */
uint32_t vcLight_Copy(uint32_t handle, uint32_t source)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	x86_rep_movs32(eax, source, 0x10u);
	MEM32(eax + 0x3Cu) = 0u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
} QuadtreeObjectInsert_Locals;

/* Sets the object's position from the given vector and its radius at offset 0x18 to 500000.0, inserts it
   into the quadtree with vcQuadtreeInsert when it has no node, and calls SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectInsert(uint32_t handle, uint32_t position)
{
	QuadtreeObjectInsert_Locals *local = NULL;
	uint32_t eax = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, position_2 = 0, vc_class = 0, vc_instance = 0, vc_quadtree_entry = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (QuadtreeObjectInsert_Locals *)XBOX_PTR(frame);
	vc_instance = vcObjectCacheHandle;
	handle_2 = handle;
	if (handle_2 != vc_instance)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			vc_instance = vcClass_instances(vc_class);
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if ((MEM8(esi + 0x2Cu) & 1u) != 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_instance;
	}
	position_2 = position;
	if (position_2 != 0u)
	{
		MEM32(esi + 0xCu) = MEM32(position_2);
		MEM32(esi + 0x10u) = MEM32(position_2 + 4u);
		MEM32(esi + 0x14u) = MEM32(position_2 + 8u);
	}
	eax = MEM32(esi + 0x3Cu);
	MEM32(esi + 0x18u) = 0x48F42400u;
	if (eax == 0u)
	{
		vcQuadtreeInsert(vcLightQuadtree, frame, 0x48F42400u, handle_2, &vc_quadtree_entry, &ignored);
		MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	}
	vc_instance = SceneBoundsTreeGiveLight(handle_2);
	g_esp = g_esp + 0xCu;
	return vc_instance;
}

/* Moves the object in the quadtree with vcQuadtreeMove, or inserts it with vcQuadtreeInsert when it has
   no node, using the given position and radius, storing them on the object and calling
   SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectMove(uint32_t handle, uint32_t position, uint32_t radius)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, vc_class = 0, vc_quadtree_entry = 0;
	uint32_t stack_1FFFF8 = 0;

	stack_1FFFF8 = radius;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0x28u);
	if (eax == 0u)
		return eax;
	edi = position;
	if (edi == 0u)
		edi = esi + 0xCu;
	if (x87_float(radius) < 0.0f)
		stack_1FFFF8 = MEM32(esi + 0x18u);
	if (MEM32(esi + 0x3Cu) != 0u)
	{
		if ((MEM8(esi + 0x2Cu) & 1u) == 0u)
			SceneBoundsTreeGiveLight(handle_2);
		vcQuadtreeMove(vcLightQuadtree, MEM32(esi + 0x3Cu), edi, stack_1FFFF8, &ignored_2, &ignored);
		MEM32(esi + 0xCu) = MEM32(edi);
		MEM32(esi + 0x10u) = MEM32(edi + 4u);
		MEM32(esi + 0x14u) = MEM32(edi + 8u);
		MEM32(esi + 0x18u) = stack_1FFFF8;
		eax = SceneBoundsTreeGiveLight(handle_2);
		return eax;
	}
	vcQuadtreeInsert(vcLightQuadtree, edi, stack_1FFFF8, handle_2, &vc_quadtree_entry, &ignored);
	MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	MEM32(esi + 0xCu) = MEM32(edi);
	MEM32(esi + 0x10u) = MEM32(edi + 4u);
	MEM32(esi + 0x14u) = MEM32(edi + 8u);
	MEM32(esi + 0x18u) = stack_1FFFF8;
	return SceneBoundsTreeGiveLight(handle_2);
}

typedef volatile struct
{
	uint32_t at_0[3];
} QuadtreeObjectSetEnabled_Locals;

/* Removes the object from the quadtree with vcQuadtreeRemove and clears its node when the flag argument
   is 0, otherwise inserts or moves it with vcQuadtreeInsert/vcQuadtreeMove, and stores the flag at
   offset 0x28. */
void QuadtreeObjectSetEnabled(uint32_t handle, uint32_t enabled)
{
	QuadtreeObjectSetEnabled_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, enabled_2 = 0, esi = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, vc_class = 0, vc_quadtree = 0, vc_quadtree_entry = 0;
	uint32_t radius = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (QuadtreeObjectSetEnabled_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	if ((MEM8(esi + 0x24u) & 4u) == 0u)
	{
		radius = 0x48F42400u;
		local->at_0[0] = 0u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0u;
	}
	else
	{
		ecx = MEM32(esi + 0x18u);
		local->at_0[0] = MEM32(esi + 0xCu);
		radius = ecx;
		local->at_0[1] = MEM32(esi + 0x10u);
		local->at_0[2] = MEM32(esi + 0x14u);
	}
	enabled_2 = enabled;
	if (enabled_2 == 0u)
	{
		eax = MEM32(esi + 0x3Cu);
		if (eax != 0u)
		{
			vcQuadtreeRemove(vcLightQuadtree, eax, &ignored_2, &ignored);
			MEM32(esi + 0x3Cu) = 0u;
		}
		MEM32(esi + 0x28u) = enabled_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	vc_quadtree = vcLightQuadtree;
	t1 = MEM32(esi + 0x3Cu);
	ecx = frame;
	if (t1 == 0u)
	{
		vcQuadtreeMove(vc_quadtree, 0u, ecx, radius, &ignored_2, &ignored);
		MEM32(esi + 0x28u) = enabled_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	vcQuadtreeInsert(vc_quadtree, ecx, radius, handle_2, &vc_quadtree_entry, &ignored);
	MEM32(esi + 0x28u) = enabled_2;
	MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	g_esp = g_esp + 0xCu;
}

/* Resolves the object handle arg0 through vcClassByType's object cache and, if the object's flag byte
   allows, inserts it with vcQuadtreeInsert and then with SceneBoundsTreeGiveLight. */
void SceneObjectInsertIntoTrees(uint32_t handle)
{
	uint32_t esi = 0, handle_2 = 0, ignored = 0, vc_class = 0, vc_quadtree_entry = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			esi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	if (MEM32(esi + 0x28u) == 0u || (MEM8(esi + 0x2Cu) & 1u) != 0u)
		return;
	if (MEM32(esi + 0x3Cu) == 0u)
	{
		vcQuadtreeInsert(vcLightQuadtree, esi + 0xCu, MEM32(esi + 0x18u), handle_2, &vc_quadtree_entry, &ignored);
		MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	}
	SceneBoundsTreeGiveLight(handle_2);
}

/* Adds object edi to one of two lists on esi (chosen by the flags at object+0x2C), returning early if it
   is already present, otherwise computing a position from the object matrix at edx+0xC and the list
   matrix at esi+4 when the flag bits at edx+0x24 call for it (or calling
   Matrix3x3MultiplyVectorTransposed) and storing the vcObjectAddRef result in the list. */
void SceneObjectListAdd(uint32_t edx, uint32_t query, uint32_t edi)
{
	uint8_t eax = 0;
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, frame = 0, i = 0, ignored = 0, ignored_3 = 0, object_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	if ((MEM8(edx + 0x2Cu) & 1u) == 0u)
	{
		i = 0u;
		if ((int32_t)MEM32(query + 0x50u) > 0)
		{
			ecx = MEM32(query + 0x54u);
			do
			{
				if (MEM32(ecx) == edi)
				{
					g_esp = g_esp + 0xCu;
					return;
				}
				ecx += 4u;
				i++;
			} while ((int32_t)i < (int32_t)MEM32(query + 0x50u));
		}
		eax = (uint8_t)MEM32(edx + 0x24u);
		if ((eax & 4u) == 0u)
		{
			if ((eax & 8u) != 0u)
				Matrix3x3MultiplyVectorTransposed(edx + 0x30u, query + 4u, edx + 0xCu, &ignored_3, &ignored);
			object_handle = vcObjectAddRef(edi);
			MEM32(MEM32(query + 0x40u) + MEM32(query + 0x38u) * 4u) = object_handle;
			MEM32(query + 0x38u) = MEM32(query + 0x38u) + 1u;
			g_esp = g_esp + 0xCu;
			return;
		}
		ebx = edx + 0xCu;
		ecx = query + 0x28u;
		eax_2 = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		eax_2 = edx + 0x30u;
		ebx = query + 4u;
		ecx = frame;
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
		t2 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
		MEMF(eax_2) = (float)x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t2;
		object_handle = vcObjectAddRef(edi);
		MEM32(MEM32(query + 0x40u) + MEM32(query + 0x38u) * 4u) = object_handle;
		MEM32(query + 0x38u) = MEM32(query + 0x38u) + 1u;
		g_esp = g_esp + 0xCu;
		return;
	}
	i = 0u;
	if ((int32_t)MEM32(query + 0x58u) > 0)
	{
		ecx = MEM32(query + 0x5Cu);
		do
		{
			if (MEM32(ecx) == edi)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			ecx += 4u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(query + 0x58u));
	}
	object_handle = vcObjectAddRef(edi);
	MEM32(MEM32(query + 0x4Cu) + MEM32(query + 0x44u) * 4u) = object_handle;
	MEM32(query + 0x44u) = MEM32(query + 0x44u) + 1u;
	g_esp = g_esp + 0xCu;
}

/* Recursively walks a node tree (child slots at +0xC, +0x10, +0x14, +0x18), resolving handles through
   vcObjectCacheHandle/vcObjectCacheData and calling SceneObjectListAdd to collect objects, stopping when
   the collected-list counts are equal, and using SphereOverlapTest,
   CollisionTransformSegmentToLocalSpace and SphereIntersectsBox to test nodes for inclusion. */
void SceneGraphCollectObjects(uint32_t node, uint32_t query, uint32_t inside, uint32_t flagged_only)
{
	uint32_t zero = 0;
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, edi = 0, edx = 0, flagged_only_2 = 0, frame = 0, intersects = 0, overlaps = 0, query_2 = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t saved_eax = 0, inside_2 = 0, node_2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	node_2 = node;
	inside_2 = inside;
	query_2 = query;
	ebp = inside;
	edi = node;
	if (ebp == 0u)
	{
		overlaps = SphereOverlapTest(MEM32(query_2), edi + 0x1Cu);
		if (overlaps == 0u)
		{
			g_esp = g_esp + 0x10u;
			return;
		}
	}
	eax = MEM32(edi);
	saved_eax = eax;
	if (eax != 0u)
	{
		ebp = eax;
		do
		{
			vc_object_cache_handle = MEM32(ebp + 0x10u);
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
					edi = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					edi = vc_object_cache_data;
				}
			}
			else
				edi = vcObjectCacheData;
			eax_2 = (uint8_t)MEM32(edi + 0x2Cu);
			if ((eax_2 & 1u) == 0u)
			{
				if (flagged_only == 0u || (eax_2 & 2u) != 0u)
				{
					zero = MEM32(query_2 + 0x38u) - MEM32(query_2 + 0x3Cu) == 0u;
					if (zero == 0u)
					{
						if (inside_2 != 0u)
						{
							edx = edi;
							SceneObjectListAdd(edx, query_2, MEM32(ebp + 0x10u));
						}
						else
						{
							overlaps = SphereOverlapTest(MEM32(query_2), ebp);
							if (overlaps != 0u)
							{
								CollisionTransformSegmentToLocalSpace(query_2 + 4u, frame, ebp, query_2 + 0x28u);
								intersects = SphereIntersectsBox(frame, MEM32(query_2 + 0x34u));
								if (intersects != 0u)
								{
									edx = edi;
									SceneObjectListAdd(edx, query_2, MEM32(ebp + 0x10u));
								}
							}
						}
					}
				}
			}
			else
			{
				zero = MEM32(query_2 + 0x44u) - MEM32(query_2 + 0x48u) == 0u;
				if (zero == 0u)
				{
					if (inside_2 != 0u)
					{
						edx = edi;
						SceneObjectListAdd(edx, query_2, MEM32(ebp + 0x10u));
					}
					else
					{
						overlaps = SphereOverlapTest(MEM32(query_2), ebp);
						if (overlaps != 0u)
						{
							CollisionTransformSegmentToLocalSpace(query_2 + 4u, frame, ebp, query_2 + 0x28u);
							intersects = SphereIntersectsBox(frame, MEM32(query_2 + 0x34u));
							if (intersects != 0u)
							{
								edx = edi;
								SceneObjectListAdd(edx, query_2, MEM32(ebp + 0x10u));
							}
						}
					}
				}
			}
			if (MEM32(query_2 + 0x44u) == MEM32(query_2 + 0x48u) && MEM32(query_2 + 0x38u) == MEM32(query_2 + 0x3Cu))
			{
				g_esp = g_esp + 0x10u;
				return;
			}
			ebp = MEM32(ebp + 0x14u);
		} while (ebp != saved_eax);
		ebp = inside_2;
		edi = node_2;
	}
	eax = MEM32(edi + 0xCu);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	flagged_only_2 = flagged_only;
	if (MEM32(eax + 4u) != 0u)
		SceneGraphCollectObjects(eax, query_2, ebp, flagged_only_2);
	eax = MEM32(edi + 0x10u);
	if (MEM32(eax + 4u) != 0u)
		SceneGraphCollectObjects(eax, query_2, ebp, flagged_only_2);
	eax = MEM32(edi + 0x14u);
	if (MEM32(eax + 4u) != 0u)
		SceneGraphCollectObjects(eax, query_2, ebp, flagged_only_2);
	eax = MEM32(edi + 0x18u);
	if (MEM32(eax + 4u) != 0u)
		SceneGraphCollectObjects(eax, query_2, ebp, flagged_only_2);
	g_esp = g_esp + 0x10u;
}

typedef volatile struct
{
	uint32_t at_0[13];
	uint32_t box;
	uint32_t at_38;
	uint32_t capacity;
	uint32_t handles;
	uint32_t at_44;
	uint32_t second_capacity;
	uint32_t second_handles;
	uint32_t present_count;
	uint32_t present_handles;
	uint32_t second_present_count;
	uint32_t second_present_handles;
} SceneGraphCollectObjectsWithTransform_Locals;

/* Assembles a 9-dword matrix from *arg0, three dwords from *arg1 and the remaining arguments into a
   local structure, calls SceneGraphCollectObjects with the global at 0x240C0C, and writes two results
   back through the out pointers. */
uint32_t SceneGraphCollectObjectsWithTransform(uint32_t matrix, uint32_t position, uint32_t box, uint32_t sphere, uint32_t capacity, uint32_t handles, uint32_t second_capacity, uint32_t second_handles, uint32_t present_count, uint32_t present_handles, uint32_t second_present_count, uint32_t second_present_handles, uint32_t flagged_only, uint32_t count, uint32_t second_count)
{
	SceneGraphCollectObjectsWithTransform_Locals *local = NULL;
	uint32_t count_2 = 0, eax = 0, ecx = 0, edx = 0, frame = 0, matrix_2 = 0, position_2 = 0, second_count_2 = 0, sphere_2 = 0, vc_quadtree = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	local = (SceneGraphCollectObjectsWithTransform_Locals *)XBOX_PTR(frame);
	local->handles = handles;
	local->capacity = capacity;
	local->second_handles = second_handles;
	local->second_capacity = second_capacity;
	local->present_count = present_count;
	local->present_handles = present_handles;
	local->second_present_count = second_present_count;
	matrix_2 = matrix;
	edx = MEM32(matrix_2);
	local->second_present_handles = second_present_handles;
	ecx = MEM32(matrix_2 + 4u);
	local->at_0[1] = edx;
	edx = MEM32(matrix_2 + 8u);
	local->at_0[2] = ecx;
	ecx = MEM32(matrix_2 + 0xCu);
	local->at_0[3] = edx;
	edx = MEM32(matrix_2 + 0x10u);
	local->at_0[4] = ecx;
	ecx = MEM32(matrix_2 + 0x14u);
	local->at_0[5] = edx;
	edx = MEM32(matrix_2 + 0x18u);
	local->at_0[6] = ecx;
	ecx = MEM32(matrix_2 + 0x1Cu);
	local->at_0[7] = edx;
	edx = MEM32(matrix_2 + 0x20u);
	position_2 = position;
	local->at_0[8] = ecx;
	ecx = MEM32(position_2);
	local->at_0[9] = edx;
	edx = MEM32(position_2 + 4u);
	eax = MEM32(position_2 + 8u);
	local->at_0[10] = ecx;
	local->at_0[11] = edx;
	sphere_2 = sphere;
	local->at_0[12] = eax;
	local->box = box;
	local->at_0[0] = sphere_2;
	vc_quadtree = vcLightQuadtree;
	local->at_38 = 0u;
	local->at_44 = 0u;
	SceneGraphCollectObjects(vcQuadtree_nodes(vc_quadtree), frame, 0u, flagged_only);
	count_2 = count;
	if (count_2 != 0u)
		MEM32(count_2) = local->at_38;
	second_count_2 = second_count;
	if (second_count_2 != 0u)
		MEM32(second_count_2) = local->at_44;
	g_esp = g_esp + 0x60u;
	return second_count_2;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[4];
	union { uint32_t u; float f; } at_1C;
	float at_20[2];
	uint32_t at_28;
} LightListComputeColor_Locals;

/* Walks the light list (arg5..arg6), accumulating each light's contribution from its position (+0x30),
   radius (+0x18) and flag byte (+0x24) against the position (arg0) and normal (arg1), clamps the result,
   transforms it by the base color (arg2) and scale (arg3), and returns a packed RGBA color built with
   the alpha (arg4). */
uint32_t LightListComputeColor(uint32_t position, uint32_t normal, uint32_t ambient, uint32_t scale, uint32_t alpha, uint32_t lights, uint32_t lights_end)
{
	LightListComputeColor_Locals *local = NULL;
	uint8_t eax = 0;
	uint32_t ambient_2 = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, lights_end_2 = 0, normal_2 = 0, position_2 = 0, scale_2 = 0;
	uint32_t stack_1FFFEC = 0, stack_1FFFF0 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (LightListComputeColor_Locals *)XBOX_PTR(frame);
	stack_1FFFEC = lights;
	lights_end_2 = lights_end;
	edi = lights;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	if (edi != lights_end_2)
	{
		do
		{
			esi = MEM32(edi);
			eax = (uint8_t)MEM32(esi + 0x24u);
			local->at_C[3] = esi;
			if ((eax & 4u) == 0u)
			{
				if ((eax & 8u) != 0u)
				{
					normal_2 = normal;
					ecx = esi + 0x30u;
					local->at_1C.f = (float)x87_round(x87_round(FLOAT_AT(normal_2 + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(normal_2) * FLOAT_AT(ecx))));
					f0 = x87_float(local->at_1C.u);
					stack_1FFFEC = float_to_bits((float)-f0);
				}
				if (x87_float(stack_1FFFEC) > 0.0f)
				{
					local->at_28 = frame + 0xCu;
					ebx = local->at_C[3];
					ecx = local->at_28;
					eax_2 = frame + 0xCu;
					t1 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFEC)) + FLOAT_AT(ecx));
					t2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFEC)) + FLOAT_AT(ecx + 4u));
					MEMF(eax_2 + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFEC)) + FLOAT_AT(ecx + 8u));
					MEMF(eax_2) = (float)t1;
					MEMF(eax_2 + 4u) = (float)t2;
				}
			}
			else
			{
				local->at_28 = esi + 0x30u;
				position_2 = position;
				ecx = local->at_28;
				eax_2 = frame;
				f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)x87_round(FLOAT_AT(position_2) - FLOAT_AT(ecx));
				MEMF(eax_2 + 4u) = (float)f1;
				MEMF(eax_2 + 8u) = (float)t3;
				ebx = frame;
				f0 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t4 = x87_round(FLOAT_AT(ebx + 4u) * f1);
					t5 = x87_round(f3 * FLOAT_AT(ebx));
					MEMF(ebx + 8u) = (float)x87_round(FLOAT_AT(ebx + 8u) * f3);
					MEMF(ebx + 4u) = (float)t4;
					MEMF(ebx) = (float)t5;
					local->at_20[1] = (float)f0;
				}
				else
					local->at_20[1] = (float)f0;
				if ((MEM8(esi + 0x24u) & 0x10u) != 0u || !((double)local->at_20[1] > FLOAT_AT(esi + 0x18u)))
				{
					normal_2 = normal;
					ecx = frame;
					local->at_20[0] = (float)x87_round(x87_round(FLOAT_AT(normal_2 + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(normal_2) * FLOAT_AT(ecx))));
					f0 = (double)local->at_20[0];
					stack_1FFFEC = float_to_bits((float)-f0);
					if (x87_float(stack_1FFFEC) > 0.0f)
					{
						local->at_28 = frame + 0xCu;
						ebx = local->at_C[3];
						ecx = local->at_28;
						eax_2 = frame + 0xCu;
						t1 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFEC)) + FLOAT_AT(ecx));
						t2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFEC)) + FLOAT_AT(ecx + 4u));
						MEMF(eax_2 + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFEC)) + FLOAT_AT(ecx + 8u));
						MEMF(eax_2) = (float)t1;
						MEMF(eax_2 + 4u) = (float)t2;
					}
				}
			}
			edi += 4u;
		} while (edi != lights_end_2);
		if (!(x87_float(local->at_C[0]) < 0.0f))
		{
			if (x87_float(local->at_C[0]) > 1.0)
				local->at_C[0] = 0x3F800000u;
		}
		else
			local->at_C[0] = 0u;
		if (!(x87_float(local->at_C[1]) < 0.0f))
		{
			if (x87_float(local->at_C[1]) > 1.0)
				local->at_C[1] = 0x3F800000u;
		}
		else
			local->at_C[1] = 0u;
		if (!(x87_float(local->at_C[2]) < 0.0f))
		{
			if (x87_float(local->at_C[2]) > 1.0)
				local->at_C[2] = 0x3F800000u;
		}
		else
			local->at_C[2] = 0u;
	}
	ebx = frame + 0xCu;
	scale_2 = scale;
	ambient_2 = ambient;
	eax_2 = frame + 0xCu;
	t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(scale_2 + 4u)) + FLOAT_AT(ambient_2 + 4u));
	t7 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(scale_2 + 8u)) + FLOAT_AT(ambient_2 + 8u));
	MEMF(eax_2) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(scale_2)) + FLOAT_AT(ambient_2));
	MEMF(eax_2 + 8u) = (float)t7;
	MEMF(eax_2 + 4u) = (float)t6;
	if (!(x87_float(local->at_C[0]) < 0.0f))
	{
		if (x87_float(local->at_C[0]) > 1.0)
			local->at_C[0] = 0x3F800000u;
	}
	else
		local->at_C[0] = 0u;
	if (!(x87_float(local->at_C[1]) < 0.0f))
	{
		if (x87_float(local->at_C[1]) > 1.0)
			local->at_C[1] = 0x3F800000u;
	}
	else
		local->at_C[1] = 0u;
	if (!(x87_float(local->at_C[2]) < 0.0f))
	{
		if (x87_float(local->at_C[2]) > 1.0)
			local->at_C[2] = 0x3F800000u;
	}
	else
		local->at_C[2] = 0u;
	stack_1FFFF0 = x87_fist((float)x87_round(x87_float(local->at_C[0]) * 255.0), 0x20u);
	local->at_C[3] = x87_fist((float)x87_round(x87_float(local->at_C[1]) * 255.0), 0x20u);
	local->at_1C.u = x87_fist((float)x87_round(x87_float(local->at_C[2]) * 255.0), 0x20u);
	g_esp = g_esp + 0x30u;
	return (((((x87_fist((float)x87_round(x87_float(alpha) * 255.0), 0x20u) << 8) + stack_1FFFF0) << 8) + local->at_C[3]) << 8) + local->at_1C.u;
}

typedef volatile struct
{
	uint32_t at_0[4];
} ObjectArrayFilterValidObjects_Locals;

/* For each object handle in the array, resolves it through vcClassByType, drops the entry with
   vcObjectRelease when the object has no +0x28 field or SphereIntersectClassify returns zero, compacts
   the survivors and zero-fills the tail, returning the surviving count in eax. */
uint32_t ObjectArrayFilterValidObjects(uint32_t count, uint32_t handles, uint32_t sphere)
{
	ObjectArrayFilterValidObjects_Locals *local = NULL;
	uint32_t count_2 = 0, eax = 0, ebx = 0, frame = 0, handles_2 = 0, i = 0, intersection = 0, vc_object_cache_handle = 0;
	uint32_t handle_2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (ObjectArrayFilterValidObjects_Locals *)XBOX_PTR(frame);
	count_2 = count;
	ebx = 0u;
	i = 0u;
	handles_2 = handles;
	if ((int32_t)count_2 > 0)
	{
		do
		{
			vc_object_cache_handle = MEM32(handles_2 + i * 4u);
			if (vc_object_cache_handle == 0u)
				break;
			if (vc_object_cache_handle != vcObjectCacheHandle)
			{
				if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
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
			if (MEM32(eax + 0x28u) != 0u)
			{
				local->at_0[3] = MEM32(eax + 0x18u);
				local->at_0[0] = MEM32(eax + 0xCu);
				local->at_0[1] = MEM32(eax + 0x10u);
				local->at_0[2] = MEM32(eax + 0x14u);
				intersection = SphereIntersectClassify(frame, sphere);
				if (intersection == 0u)
				{
					handle_2 = MEM32(handles_2 + i * 4u);
					vcObjectRelease(handle_2);
				}
				else
				{
					MEM32(handles_2 + ebx * 4u) = MEM32(handles_2 + i * 4u);
					ebx++;
				}
			}
			else
			{
				handle_2 = MEM32(handles_2 + i * 4u);
				vcObjectRelease(handle_2);
			}
			i++;
		} while ((int32_t)i < (int32_t)count_2);
	}
	if ((int32_t)ebx < (int32_t)count_2)
		x86_rep_stos32(handles_2 + ebx * 4u, 0u, count_2 - ebx);
	g_esp = g_esp + 0x10u;
	return ebx;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
	uint32_t at_8[2];
} vcLight_Load_Locals;

/* The load callback of vcLight: reads its record by the version (two triples, its words and its flags at
   +0x24), then, by its flag 8, puts it in the lights' quadtree or moves its entry there
   (QuadtreeObjectInsert, QuadtreeObjectMove). Hands back 1. */
uint32_t vcLight_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	vcLight_Load_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, version_2 = 0;
	uint32_t saved_eax = 0, position = 0, handle_2 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (vcLight_Load_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	version_2 = version;
	file_2 = file;
	if (version_2 >= 2u)
	{
		esi = object;
		FileReadTriples(file_2, esi, 1u, &ignored, &ignored_2);
	}
	else
	{
		FileReadQuads(file_2, frame + 4u, 1u);
		esi = object;
		ecx = local->at_8[0];
		MEMF(esi) = (float)(double)local->at_4;
		edx = local->at_8[1];
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
	}
	eax = esi + 0xCu;
	position = eax;
	FileReadTriples(file_2, eax, 1u, &ignored, &ignored_2);
	eax = esi + 0x18u;
	saved_eax = eax;
	vcFileReadU32(file_2, eax);
	if (version_2 < 3u)
		vcFileReadU32(file_2, frame);
	vcFileReadU32(file_2, esi + 0x1Cu);
	vcFileReadU32(file_2, esi + 0x20u);
	ebx = esi + 0x24u;
	vcFileReadU32(file_2, ebx);
	vcFileReadU32(file_2, esi + 0x28u);
	vcFileReadU32(file_2, esi + 0x2Cu);
	if (version_2 < 2u)
		vcFileReadU32(file_2, frame);
	ebx = MEM32(ebx);
	if (ebx == 8u)
		MEM32(saved_eax) = 0x48F42400u;
	if ((ebx & 8u) == 0u)
	{
		QuadtreeObjectMove(handle_2, position, 0xBF800000u);
		g_esp = g_esp + 0x14u;
		return 1u;
	}
	QuadtreeObjectInsert(handle_2, 0u);
	g_esp = g_esp + 0x14u;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint32_t at_10[3];
	uint8_t gap_1C[28];
	uint32_t at_38;
	uint8_t gap_3C[4];
	uint32_t at_40[5];
	uint8_t gap_54[8];
	uint32_t at_5C;
	uint8_t gap_60[4];
	uint32_t at_64;
} vcLight_Register_Locals;

/* Registers the vcLight class (class 3, version 3) with its callbacks and makes the quadtree the lights
   go in (0x240C0C, over a square of 500000). */
void vcLight_Register(void)
{
	vcLight_Register_Locals *local = NULL;
	uint32_t ecx = 0, edx = 0, frame = 0, vc_light_quadtree = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (vcLight_Register_Locals *)XBOX_PTR(frame);
	edx = MEM32(VcLightText_VA + 0x4u);
	x86_rep_stos32(frame + 0x10u, 0u, 0x17u);
	ecx = MEM32(VcLightText_VA);
	local->at_40[0] = 0u;
	local->at_10[0] = 3u;
	local->at_38 = 3u;
	local->at_40[3] = vcDefault_ReturnArg3_VA;
	local->at_64 = vcLight_GetSize_VA;
	local->at_40[1] = vcLight_Create_VA;
	local->at_5C = vcLight_Copy_VA;
	local->at_40[2] = vcLight_Destroy_VA;
	local->at_40[4] = vcLight_Load_VA;
	local->at_10[1] = ecx;
	local->at_10[2] = edx;
	vcRegisterClass(frame + 0x10u, 0x10u);
	ecx = frame;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = 0x48F42400u;
	vcQuadtreeCreate(ecx, 5u, ecx, 0x10u, &vc_light_quadtree, &edx);
	vcLightQuadtree = vc_light_quadtree;
	g_esp = g_esp + 0x6Cu;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[3];
	union { uint32_t u; float f; } at_18[4];
	uint32_t at_28[2];
	float at_30;
} LightListComputePackedColor_Locals;

/* Accumulates the RGB contribution of every entry in the [ecx,edx) list whose flags at +0x24 mark it as
   a light (directional lights scaled by the entry's direction and distance-attenuated lights compared
   against the radius at +0x18), then clamps each channel to 0..1, scales by 255 and packs them into a
   0xRRGGBBAA color returned in eax. */
uint32_t LightListComputePackedColor(uint32_t base_color, uint32_t ecx, uint32_t edx, uint32_t position, uint32_t normal)
{
	LightListComputePackedColor_Locals *local = NULL;
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edi = 0, esi = 0, frame = 0, normal_2 = 0, position_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (LightListComputePackedColor_Locals *)XBOX_PTR(frame);
	edi = ecx;
	local->at_C[0] = MEM32(base_color);
	ecx_2 = MEM32(base_color + 4u);
	eax = MEM32(base_color + 8u);
	local->at_C[1] = ecx_2;
	local->at_C[2] = eax;
	if (edi != edx)
	{
		do
		{
			esi = MEM32(edi);
			eax_2 = (uint8_t)MEM32(esi + 0x24u);
			local->at_18[0].u = esi;
			if ((eax_2 & 4u) == 0u)
			{
				if ((eax_2 & 8u) != 0u)
				{
					local->at_28[0] = esi + 0x30u;
					normal_2 = normal;
					ecx_2 = local->at_28[0];
					t1 = x87_round(FLOAT_AT(normal_2 + 8u) * FLOAT_AT(ecx_2 + 8u));
					local->at_18[1].f = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(normal_2) * FLOAT_AT(ecx_2))));
					f0 = x87_float(local->at_18[1].u);
					local->at_30 = (float)-f0;
				}
				if ((double)local->at_30 > 0.0f)
				{
					local->at_28[1] = frame + 0xCu;
					local->at_28[0] = frame + 0xCu;
					ebx = local->at_18[0].u;
					ecx_2 = local->at_28[1];
					eax = local->at_28[0];
					t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)local->at_30);
					t3 = x87_round(x87_round(FLOAT_AT(ebx) * (double)local->at_30) + FLOAT_AT(ecx_2));
					t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)local->at_30) + FLOAT_AT(ecx_2 + 4u));
					MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx_2 + 8u));
					MEMF(eax) = (float)t3;
					MEMF(eax + 4u) = (float)t4;
				}
			}
			else
			{
				local->at_28[0] = esi + 0x30u;
				local->at_28[1] = frame;
				position_2 = position;
				ecx_2 = local->at_28[0];
				eax = local->at_28[1];
				f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(ecx_2 + 4u));
				t5 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(ecx_2 + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) - FLOAT_AT(ecx_2));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				local->at_28[0] = frame;
				ebx = local->at_28[0];
				t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
				f0 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t7 = x87_round(FLOAT_AT(ebx + 8u) * f3);
					t8 = x87_round(FLOAT_AT(ebx + 4u) * f1);
					t9 = x87_round(f3 * FLOAT_AT(ebx));
					MEMF(ebx + 8u) = (float)t7;
					MEMF(ebx + 4u) = (float)t8;
					MEMF(ebx) = (float)t9;
					local->at_18[3].f = (float)f0;
				}
				else
					local->at_18[3].f = (float)f0;
				if ((MEM8(esi + 0x24u) & 0x10u) != 0u || !(x87_float(local->at_18[3].u) > FLOAT_AT(esi + 0x18u)))
				{
					local->at_28[0] = frame;
					normal_2 = normal;
					ecx_2 = local->at_28[0];
					t10 = x87_round(FLOAT_AT(normal_2 + 8u) * FLOAT_AT(ecx_2 + 8u));
					local->at_18[2].f = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(normal_2) * FLOAT_AT(ecx_2))));
					f0 = x87_float(local->at_18[2].u);
					local->at_30 = (float)-f0;
					if ((double)local->at_30 > 0.0f)
					{
						local->at_28[1] = frame + 0xCu;
						local->at_28[0] = frame + 0xCu;
						ebx = local->at_18[0].u;
						ecx_2 = local->at_28[1];
						eax = local->at_28[0];
						t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)local->at_30);
						t3 = x87_round(x87_round(FLOAT_AT(ebx) * (double)local->at_30) + FLOAT_AT(ecx_2));
						t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)local->at_30) + FLOAT_AT(ecx_2 + 4u));
						MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx_2 + 8u));
						MEMF(eax) = (float)t3;
						MEMF(eax + 4u) = (float)t4;
					}
				}
			}
			edi += 4u;
		} while (edi != edx);
	}
	if (!(x87_float(local->at_C[0]) < 0.0f))
	{
		if (x87_float(local->at_C[0]) > 1.0)
			local->at_C[0] = 0x3F800000u;
	}
	else
		local->at_C[0] = 0u;
	if (!(x87_float(local->at_C[1]) < 0.0f))
	{
		if (x87_float(local->at_C[1]) > 1.0)
			local->at_C[1] = 0x3F800000u;
	}
	else
		local->at_C[1] = 0u;
	if (!(x87_float(local->at_C[2]) < 0.0f))
	{
		if (x87_float(local->at_C[2]) > 1.0)
			local->at_C[2] = 0x3F800000u;
	}
	else
		local->at_C[2] = 0u;
	local->at_18[0].u = 0x437F0000u;
	local->at_18[1].u = x87_fist(x87_float(local->at_18[0].u), 0x20u);
	local->at_18[0].f = (float)x87_round(x87_float(local->at_C[0]) * 255.0);
	local->at_18[2].u = x87_fist(x87_float(local->at_18[0].u), 0x20u);
	local->at_18[0].f = (float)x87_round(x87_float(local->at_C[1]) * 255.0);
	local->at_18[3].u = x87_fist(x87_float(local->at_18[0].u), 0x20u);
	local->at_18[0].f = (float)x87_round(x87_float(local->at_C[2]) * 255.0);
	local->at_28[0] = x87_fist(x87_float(local->at_18[0].u), 0x20u);
	g_esp = g_esp + 0x38u;
	return (((((local->at_18[1].u << 8) + local->at_18[2].u) << 8) + local->at_18[3].u) << 8) + local->at_28[0];
}

/* Zeroes the eight light state entries at 0x248D98. */
uint32_t LightStateArrayClear(void)
{
	x86_rep_stos32(LightHandles_VA, 0u, 8u);
	return 0u;
}

/* For each of the eight light slots sets both light state arrays at 0x248D78 and 0x248D98 to the slot
   index and calls D3DDevice_LightEnable for it. */
void LightsDisableAll(void)
{
	uint32_t edi = 0, i = 0;

	edi = 0u;
	i = 0u;
	do
	{
		x86_call(D3DDevice_LightEnable, 0x0013D23Du, 2, i, edi);
		LightEnabled(i) = edi;
		LightHandles(i) = edi;
		i++;
	} while ((int32_t)i < 8);
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint8_t gap_14[12];
	uint32_t at_20;
	uint8_t gap_24[12];
	uint32_t at_30[8];
	uint8_t gap_50[4];
	uint32_t at_54[2];
} LightSetFromObject_Locals;

/* Builds a D3DLIGHT from the light object's position/direction fields and its type bit, then uploads it
   with D3DDevice_SetLight. */
void LightSetFromObject(uint32_t vc_light, uint32_t light_index)
{
	LightSetFromObject_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (LightSetFromObject_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x1Au);
	ecx = MEM32(vc_light + 0x4u);
	local->at_0[1] = MEM32(vc_light);
	local->at_0[3] = MEM32(vc_light + 0x8u);
	t1 = MEM8(vcLight_flags_VA(vc_light)) & 4u;
	local->at_0[2] = ecx;
	local->at_0[4] = 0x3F800000u;
	local->at_30[0] = 0x3F800000u;
	local->at_20 = 0x3F800000u;
	local->at_54[0] = 0x3F800000u;
	local->at_54[1] = 0u;
	if (t1 == 0u)
	{
		eax = MEM32(vc_light + 0xCu);
		ecx = MEM32(vc_light + 0x10u);
		edx = MEM32(vc_light + 0x14u);
		local->at_30[4] = eax;
		local->at_30[5] = ecx;
		local->at_0[0] = 3u;
		local->at_30[6] = edx;
		g_edx = edx;
		x86_call(D3DDevice_SetLight, 0x0013D317u, 2, light_index, frame);
		g_esp = g_esp + 0x68u;
		return;
	}
	eax = MEM32(vc_light + 0x10u);
	local->at_30[1] = MEM32(vc_light + 0xCu);
	ecx = MEM32(vc_light + 0x14u);
	edx = MEM32(vc_light + 0x18u);
	local->at_30[2] = eax;
	local->at_30[3] = ecx;
	local->at_0[0] = 1u;
	local->at_30[7] = edx;
	g_edx = edx;
	x86_call(D3DDevice_SetLight, 0x0013D2E7u, 2, light_index, frame);
	g_esp = g_esp + 0x68u;
}

typedef volatile struct
{
	uint32_t at_0[8];
} LightEnableFromObjectLists_Locals;

/* Takes two lists of light handles (two of the arguments) and the count they both hold (the third):
   gathers the lights they name, gives each one not yet in the eight light slots (LightHandles) a free
   slot with LightSetFromObject (resolving its handle through vcClassByType and the object cache), and
   enables the slots the lists use and disables the others with D3DDevice_LightEnable. Sets render state
   102 to 1 when any light is on and to 0 when none is or the count is 0. */
void LightEnableFromObjectLists(uint32_t lights, uint32_t more_lights, uint32_t count)
{
	LightEnableFromObjectLists_Locals *local = NULL;
	uint32_t count_2 = 0, d3_d_dirty_flags = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, i = 0, i_2 = 0, i_3 = 0, light_enabled_index = 0, light_handle_index = 0, light_handle_index_2 = 0, light_handle_index_3 = 0, more_lights_2 = 0, vc_light = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (LightEnableFromObjectLists_Locals *)XBOX_PTR(frame);
	count_2 = count;
	i = 0u;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = 0u;
	local->at_0[4] = 0u;
	local->at_0[5] = 0u;
	local->at_0[6] = 0u;
	local->at_0[7] = 0u;
	stack = 0u;
	if (count_2 == 0u)
	{
		eax = 0u;
		if (vcRenderStates(102) != eax)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
			vcRenderStates(102) = eax;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__RenderState(102) = eax;
		}
		g_esp = g_esp + 0x20u;
		return;
	}
	ebx = lights;
	if (ebx != i)
	{
		edx = ebx;
		if ((int32_t)i < (int32_t)count_2)
		{
			do
			{
				ecx = MEM32(edx);
				if (ecx == 0u)
					break;
				light_handle_index = 0u;
				do
				{
					if (LightHandles(light_handle_index) == ecx)
					{
						if (light_handle_index == 0xFFFFFFFFu)
							break;
						MEM32(frame + light_handle_index * 4u) = 1u;
						break;
					}
					light_handle_index++;
				} while ((int32_t)light_handle_index < 8);
				edx += 4u;
				i++;
			} while ((int32_t)i < (int32_t)count);
		}
	}
	more_lights_2 = more_lights;
	if (more_lights_2 != 0u)
	{
		i = 0u;
		edx = more_lights_2;
		if ((int32_t)count > 0)
		{
			do
			{
				ecx = MEM32(edx);
				if (ecx == 0u)
					break;
				light_handle_index = 0u;
				do
				{
					if (LightHandles(light_handle_index) == ecx)
					{
						if (light_handle_index == 0xFFFFFFFFu)
							break;
						MEM32(frame + light_handle_index * 4u) = 1u;
						break;
					}
					light_handle_index++;
				} while ((int32_t)light_handle_index < 8);
				edx += 4u;
				i++;
			} while ((int32_t)i < (int32_t)count);
		}
	}
	if (ebx != 0u)
	{
		i_3 = 0u;
		if ((int32_t)count > 0)
		{
			do
			{
				vc_object_cache_handle = MEM32(ebx);
				if (vc_object_cache_handle == 0u)
					break;
				light_handle_index_3 = 0u;
				for (;;)
				{
					if (LightHandles(light_handle_index_3) == vc_object_cache_handle)
					{
						if (light_handle_index_3 != 0xFFFFFFFFu)
							break;
					}
					else
					{
						light_handle_index_3++;
						if ((int32_t)light_handle_index_3 < 8)
							continue;
					}
					light_handle_index_2 = 0u;
					for (;;)
					{
						if (MEM32(frame + light_handle_index_2 * 4u) != 0u)
						{
							light_handle_index_2++;
							if ((int32_t)light_handle_index_2 >= 8)
								break;
							continue;
						}
						if (vc_object_cache_handle != vcObjectCacheHandle)
						{
							if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
								vc_light = 0u;
							else
							{
								vcObjectCacheHandle = vc_object_cache_handle;
								vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
								vcObjectCacheData = vc_object_cache_data;
								vc_light = vc_object_cache_data;
							}
						}
						else
							vc_light = vcObjectCacheData;
						LightSetFromObject(vc_light, light_handle_index_2);
						edx = MEM32(ebx);
						MEM32(frame + light_handle_index_2 * 4u) = 1u;
						LightHandles(light_handle_index_2) = edx;
						break;
					}
					break;
				}
				ebx += 4u;
				i_3++;
			} while ((int32_t)i_3 < (int32_t)count);
		}
	}
	if (more_lights_2 != 0u)
	{
		i_2 = 0u;
		edi = more_lights_2;
		if ((int32_t)count > 0)
		{
			do
			{
				vc_object_cache_handle = MEM32(edi);
				if (vc_object_cache_handle == 0u)
					break;
				light_handle_index_3 = 0u;
				for (;;)
				{
					if (LightHandles(light_handle_index_3) == vc_object_cache_handle)
					{
						if (light_handle_index_3 != 0xFFFFFFFFu)
							break;
					}
					else
					{
						light_handle_index_3++;
						if ((int32_t)light_handle_index_3 < 8)
							continue;
					}
					light_handle_index_2 = 0u;
					for (;;)
					{
						if (MEM32(frame + light_handle_index_2 * 4u) != 0u)
						{
							light_handle_index_2++;
							if ((int32_t)light_handle_index_2 >= 8)
								break;
							continue;
						}
						if (vc_object_cache_handle != vcObjectCacheHandle)
						{
							if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
								vc_light = 0u;
							else
							{
								vcObjectCacheHandle = vc_object_cache_handle;
								vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
								vcObjectCacheData = vc_object_cache_data;
								vc_light = vc_object_cache_data;
							}
						}
						else
							vc_light = vcObjectCacheData;
						LightSetFromObject(vc_light, light_handle_index_2);
						edx = MEM32(edi);
						MEM32(frame + light_handle_index_2 * 4u) = 1u;
						LightHandles(light_handle_index_2) = edx;
						break;
					}
					break;
				}
				edi += 4u;
				i_2++;
			} while ((int32_t)i_2 < (int32_t)count);
		}
	}
	light_enabled_index = 0u;
	edi = 0u;
	do
	{
		if ((int32_t)count <= (int32_t)edi)
		{
			eax = LightEnabled(light_enabled_index);
			if (eax != 0u)
			{
				LightEnabled(light_enabled_index) = 0u;
				x86_call(D3DDevice_LightEnable, 0x0013D5BDu, 2, light_enabled_index, 0u);
			}
		}
		else
		{
			t1 = MEM32(frame + light_enabled_index * 4u);
			eax = LightEnabled(light_enabled_index);
			if (t1 == 0u)
			{
				if (eax != 0u)
				{
					LightEnabled(light_enabled_index) = 0u;
					x86_call(D3DDevice_LightEnable, 0x0013D5BDu, 2, light_enabled_index, 0u);
				}
			}
			else
			{
				if (eax == 0u)
				{
					LightEnabled(light_enabled_index) = 1u;
					x86_call(D3DDevice_LightEnable, 0x0013D593u, 2, light_enabled_index, 1u);
				}
				edi++;
				stack = stack + 1u;
			}
		}
		light_enabled_index++;
	} while ((int32_t)light_enabled_index < 8);
	if ((int32_t)stack <= 0)
	{
		eax = 0u;
		if (vcRenderStates(102) != eax)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
			vcRenderStates(102) = eax;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__RenderState(102) = eax;
		}
		g_esp = g_esp + 0x20u;
		return;
	}
	eax = 1u;
	if (vcRenderStates(102) != eax)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = eax;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(102) = eax;
	}
	g_esp = g_esp + 0x20u;
}

void vcLight_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLight_Create(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLight_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLight_Destroy(g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLight_GetSize_entry(void)
{
	g_eax = vcLight_GetSize();
	g_esp += 4u;
}

void LightQuadtreeDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = LightQuadtreeDestroy(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLight_Copy_entry(void)
{
	g_eax = vcLight_Copy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void QuadtreeObjectInsert_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = QuadtreeObjectInsert(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void QuadtreeObjectMove_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = QuadtreeObjectMove(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void QuadtreeObjectSetEnabled_entry(void)
{
	QuadtreeObjectSetEnabled(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SceneObjectInsertIntoTrees_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectInsertIntoTrees(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectListAdd_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectListAdd(g_edx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneGraphCollectObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneGraphCollectObjects(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneGraphCollectObjectsWithTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneGraphCollectObjectsWithTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9), ARG32(10), ARG32(11), ARG32(12), ARG32(13), ARG32(14));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightListComputeColor_entry(void)
{
	g_eax = LightListComputeColor(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_esp += 4u;
}

void ObjectArrayFilterValidObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectArrayFilterValidObjects(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLight_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcLight_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcLight_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcLight_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightListComputePackedColor_entry(void)
{
	g_eax = LightListComputePackedColor(g_eax, g_ecx, g_edx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void LightStateArrayClear_entry(void)
{
	g_eax = LightStateArrayClear();
	g_esp += 4u;
}

void LightsDisableAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LightsDisableAll();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightSetFromObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LightSetFromObject(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightEnableFromObjectLists_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LightEnableFromObjectLists(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
