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
	uint32_t eax = 0, size = 0;

	size = 0x40u;
	g_edx = edx;
	x86_call(crt_malloc, 0x00127FD7u, 1, size);
	eax = g_eax;
	edx = g_edx;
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, quadtree_entry = 0, tree = 0, vc_light = 0, vc_light_2 = 0;

	vc_light = object;
	quadtree_entry = vcLight_quadtree_entry(vc_light);
	tree = vcLightQuadtree;
	vcQuadtreeRemove(tree, quadtree_entry, &ignored, &edx);
	vc_light_2 = vc_light;
	g_edx = edx;
	x86_call(crt_free, 0x0012803Bu, 1, vc_light_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	return eax;
}

/* Hands back the size of a vcLight: 0x40 bytes. */
uint32_t vcLight_GetSize(void)
{
	uint32_t eax = 0;

	eax = 0x40u;
	return eax;
}

/* Destroys the world quadtree at 0x240C0C with vcQuadtreeDestroy and clears the global. */
uint32_t LightQuadtreeDestroy(uint32_t edx)
{
	uint32_t ignored = 0, tree = 0;

	tree = vcLightQuadtree;
	vcQuadtreeDestroy(tree, &ignored, &edx);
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	x86_rep_movs32(eax, source, 0x10u);
	MEM32(eax + 0x3Cu) = 0u;
	return eax;
}

/* Sets the object's position from the given vector and its radius at offset 0x18 to 500000.0, inserts it
   into the quadtree with vcQuadtreeInsert when it has no node, and calls SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectInsert(uint32_t ebx, uint32_t ebp, uint32_t handle, uint32_t position)
{
	uint32_t centre = 0, eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, object = 0, position_2 = 0, radius = 0, tree = 0, vc_quadtree_entry = 0;

	eax = vcObjectCacheHandle;
	edi = handle;
	g_esp = g_esp - 0xCu;
	if (edi != eax)
	{
		if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(edi >> 16);
			vcObjectCacheHandle = edi;
			eax = MEM32(ecx + 0x6Cu);
			esi = MEM32((edi & 0xFFFFu) * 0x4Cu + eax);
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if ((MEM8(esi + 0x2Cu) & 1u) != 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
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
		object = edi;
		radius = 0x48F42400u;
		centre = g_esp;
		tree = vcLightQuadtree;
		vcQuadtreeInsert(tree, centre, radius, object, &vc_quadtree_entry, &ignored);
		MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	}
	handle = edi;
	SceneBoundsTreeGiveLight(handle, &eax, &ebx, &ebp, &esi, &edi);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Moves the object in the quadtree with vcQuadtreeMove, or inserts it with vcQuadtreeInsert when it has
   no node, using the given position and radius, storing them on the object and calling
   SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectMove(uint32_t ebp, uint32_t handle, uint32_t position, uint32_t radius)
{
	uint32_t centre = 0, centre_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entry = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, radius_2 = 0, tree = 0, vc_quadtree_entry = 0;
	uint32_t stack_1FFFF8 = 0;

	stack_1FFFF8 = radius;
	ebx = handle;
	if (ebx != vcObjectCacheHandle)
	{
		if (ebx == 0u || (ebx & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(ebx >> 16);
			vcObjectCacheHandle = ebx;
			esi = MEM32((ebx & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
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
	if (x87_float(stack_1FFFF8) < 0.0f)
		stack_1FFFF8 = MEM32(esi + 0x18u);
	if (MEM32(esi + 0x3Cu) != 0u)
	{
		if ((MEM8(esi + 0x2Cu) & 1u) == 0u)
		{
			handle = ebx;
			SceneBoundsTreeGiveLight(handle, &ignored_2, &ebx, &ebp, &esi, &edi);
		}
		radius_2 = stack_1FFFF8;
		centre = edi;
		entry = MEM32(esi + 0x3Cu);
		tree = vcLightQuadtree;
		vcQuadtreeMove(tree, entry, centre, radius_2, &ignored_2, &ignored);
		MEM32(esi + 0xCu) = MEM32(edi);
		MEM32(esi + 0x10u) = MEM32(edi + 4u);
		handle = ebx;
		MEM32(esi + 0x14u) = MEM32(edi + 8u);
		MEM32(esi + 0x18u) = stack_1FFFF8;
		SceneBoundsTreeGiveLight(handle, &eax, &ebx, &ebp, &esi, &edi);
		return eax;
	}
	object = ebx;
	radius = stack_1FFFF8;
	centre_2 = edi;
	tree = vcLightQuadtree;
	vcQuadtreeInsert(tree, centre_2, radius, object, &vc_quadtree_entry, &ignored);
	MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	MEM32(esi + 0xCu) = MEM32(edi);
	MEM32(esi + 0x10u) = MEM32(edi + 4u);
	handle = ebx;
	MEM32(esi + 0x14u) = MEM32(edi + 8u);
	MEM32(esi + 0x18u) = stack_1FFFF8;
	SceneBoundsTreeGiveLight(handle, &eax, &ebx, &ebp, &esi, &edi);
	return eax;
}

/* Removes the object from the quadtree with vcQuadtreeRemove and clears its node when the flag argument
   is 0, otherwise inserts or moves it with vcQuadtreeInsert/vcQuadtreeMove, and stores the flag at
   offset 0x28. */
void QuadtreeObjectSetEnabled(uint32_t handle, uint32_t enabled)
{
	uint32_t centre = 0, centre_2 = 0, eax = 0, ecx = 0, edx = 0, enabled_2 = 0, entry = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, radius = 0, radius_2 = 0, tree = 0, vc_quadtree_entry = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	stack = handle;
	eax = stack;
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
	if ((MEM8(esi + 0x24u) & 4u) == 0u)
	{
		stack = 0x48F42400u;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
	}
	else
	{
		ecx = MEM32(esi + 0x18u);
		MEM32(g_esp) = MEM32(esi + 0xCu);
		stack = ecx;
		MEM32(g_esp + 4u) = MEM32(esi + 0x10u);
		MEM32(g_esp + 8u) = MEM32(esi + 0x14u);
	}
	enabled_2 = enabled;
	if (enabled_2 == 0u)
	{
		eax = MEM32(esi + 0x3Cu);
		if (eax != 0u)
		{
			entry = eax;
			tree = vcLightQuadtree;
			vcQuadtreeRemove(tree, entry, &ignored_2, &ignored);
			MEM32(esi + 0x3Cu) = 0u;
		}
		MEM32(esi + 0x28u) = enabled_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	edx = vcLightQuadtree;
	t1 = MEM32(esi + 0x3Cu);
	ecx = g_esp;
	if (t1 == 0u)
	{
		radius = stack;
		centre = ecx;
		entry = 0u;
		tree = edx;
		vcQuadtreeMove(tree, entry, centre, radius, &ignored_2, &ignored);
		MEM32(esi + 0x28u) = enabled_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	object = eax;
	radius_2 = stack;
	centre_2 = ecx;
	tree = edx;
	vcQuadtreeInsert(tree, centre_2, radius_2, object, &vc_quadtree_entry, &ignored);
	MEM32(esi + 0x28u) = enabled_2;
	MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	g_esp = g_esp + 0xCu;
}

/* Resolves the object handle arg0 through vcClassByType's object cache and, if the object's flag byte
   allows, inserts it with vcQuadtreeInsert and then with SceneBoundsTreeGiveLight. */
void SceneObjectInsertIntoTrees(uint32_t handle, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t centre = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, radius = 0, tree = 0, vc_quadtree_entry = 0;

	edi = handle;
	if (edi != vcObjectCacheHandle)
	{
		if (edi == 0u || (edi & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			ecx = vcClassByType(edi >> 16);
			vcObjectCacheHandle = edi;
			esi = MEM32((edi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	if (MEM32(esi + 0x28u) == 0u || (MEM8(esi + 0x2Cu) & 1u) != 0u)
	{
		return;
	}
	if (MEM32(esi + 0x3Cu) == 0u)
	{
		object = edi;
		radius = MEM32(esi + 0x18u);
		centre = esi + 0xCu;
		tree = vcLightQuadtree;
		vcQuadtreeInsert(tree, centre, radius, object, &vc_quadtree_entry, &ignored);
		MEM32(esi + 0x3Cu) = vc_quadtree_entry;
	}
	handle = edi;
	SceneBoundsTreeGiveLight(handle, &ignored_2, p_ebx, p_ebp, &esi, &edi);
}

/* Adds object edi to one of two lists on esi (chosen by the flags at object+0x2C), returning early if it
   is already present, otherwise computing a position from the object matrix at edx+0xC and the list
   matrix at esi+4 when the flag bits at edx+0x24 call for it (or calling
   Matrix3x3MultiplyVectorTransposed) and storing the vcObjectAddRef result in the list. */
void SceneObjectListAdd(uint32_t edx, uint32_t esi, uint32_t edi)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	if ((MEM8(edx + 0x2Cu) & 1u) == 0u)
	{
		eax = 0u;
		if ((int32_t)MEM32(esi + 0x50u) > 0)
		{
			ecx = MEM32(esi + 0x54u);
			do
			{
				if (MEM32(ecx) == edi)
				{
					g_esp = g_esp + 0xCu;
					return;
				}
				eax++;
				ecx += 4u;
			} while ((int32_t)eax < (int32_t)MEM32(esi + 0x50u));
		}
		eax_2 = (uint8_t)MEM32(edx + 0x24u);
		if ((eax_2 & 4u) == 0u)
		{
			if ((eax_2 & 8u) != 0u)
			{
				vector = edx + 0xCu;
				matrix = esi + 4u;
				out = edx + 0x30u;
				Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored_3, &ignored);
			}
			handle = edi;
			x86_call(vcObjectAddRef_entry, 0x00128A1Du, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			MEM32(MEM32(esi + 0x40u) + MEM32(esi + 0x38u) * 4u) = eax;
			MEM32(esi + 0x38u) = MEM32(esi + 0x38u) + 1u;
			g_esp = g_esp + 0xCu;
			return;
		}
		stack_14 = esi + 0x28u;
		stack = edx + 0xCu;
		stack_18 = g_esp;
		ebx = stack;
		ecx = stack_14;
		eax = stack_18;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		stack = g_esp;
		stack_14 = esi + 4u;
		stack_18 = edx + 0x30u;
		eax = stack_18;
		ebx = stack_14;
		ecx = stack;
		t2 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
		t3 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
		t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		handle = edi;
		x86_call(vcObjectAddRef_entry, 0x00128A1Du, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		MEM32(MEM32(esi + 0x40u) + MEM32(esi + 0x38u) * 4u) = eax;
		MEM32(esi + 0x38u) = MEM32(esi + 0x38u) + 1u;
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = 0u;
	if ((int32_t)MEM32(esi + 0x58u) > 0)
	{
		ecx = MEM32(esi + 0x5Cu);
		do
		{
			if (MEM32(ecx) == edi)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			eax++;
			ecx += 4u;
		} while ((int32_t)eax < (int32_t)MEM32(esi + 0x58u));
	}
	handle = edi;
	x86_call(vcObjectAddRef_entry, 0x0012890Fu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	MEM32(MEM32(esi + 0x4Cu) + MEM32(esi + 0x44u) * 4u) = eax;
	MEM32(esi + 0x44u) = MEM32(esi + 0x44u) + 1u;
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
	uint32_t box = 0, eax = 0, ebp = 0, edi = 0, edx = 0, esi = 0, position = 0, query_2 = 0, query_3 = 0, segment = 0, sphere = 0, sphere_a = 0, sphere_b = 0;
	uint32_t saved_eax = 0, saved_flagged_only = 0, saved_inside = 0, saved_node = 0;

	g_esp = g_esp - 0x10u;
	saved_node = node;
	saved_inside = inside;
	saved_flagged_only = flagged_only;
	query_2 = query;
	ebp = inside;
	edi = node;
	if (ebp == 0u)
	{
		sphere_b = edi + 0x1Cu;
		sphere_a = MEM32(query_2);
		eax = SphereOverlapTest(sphere_a, sphere_b);
		if (eax == 0u)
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
			eax = MEM32(ebp + 0x10u);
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
			eax_2 = (uint8_t)MEM32(edi + 0x2Cu);
			if ((eax_2 & 1u) == 0u)
			{
				if (saved_flagged_only == 0u || (eax_2 & 2u) != 0u)
				{
					zero = MEM32(query_2 + 0x38u) - MEM32(query_2 + 0x3Cu) == 0u;
					if (zero == 0u)
					{
						if (saved_inside != 0u)
						{
							edx = edi;
							edi = MEM32(ebp + 0x10u);
							query_3 = query_2;
							SceneObjectListAdd(edx, query_3, edi);
						}
						else
						{
							sphere_b = ebp;
							sphere_a = MEM32(query_2);
							eax = SphereOverlapTest(sphere_a, sphere_b);
							if (eax != 0u)
							{
								position = query_2 + 0x28u;
								edx = query_2 + 4u;
								segment = ebp;
								esi = g_esp;
								CollisionTransformSegmentToLocalSpace(edx, esi, segment, position);
								box = MEM32(query_2 + 0x34u);
								sphere = g_esp;
								eax = SphereIntersectsBox(sphere, box);
								if (eax != 0u)
								{
									edx = edi;
									edi = MEM32(ebp + 0x10u);
									query_3 = query_2;
									SceneObjectListAdd(edx, query_3, edi);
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
					if (saved_inside != 0u)
					{
						edx = edi;
						edi = MEM32(ebp + 0x10u);
						query_3 = query_2;
						SceneObjectListAdd(edx, query_3, edi);
					}
					else
					{
						sphere_b = ebp;
						sphere_a = MEM32(query_2);
						eax = SphereOverlapTest(sphere_a, sphere_b);
						if (eax != 0u)
						{
							position = query_2 + 0x28u;
							edx = query_2 + 4u;
							segment = ebp;
							esi = g_esp;
							CollisionTransformSegmentToLocalSpace(edx, esi, segment, position);
							box = MEM32(query_2 + 0x34u);
							sphere = g_esp;
							eax = SphereIntersectsBox(sphere, box);
							if (eax != 0u)
							{
								edx = edi;
								edi = MEM32(ebp + 0x10u);
								query_3 = query_2;
								SceneObjectListAdd(edx, query_3, edi);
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
		ebp = saved_inside;
		edi = saved_node;
	}
	eax = MEM32(edi + 0xCu);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	esi = saved_flagged_only;
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = query_2;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	eax = MEM32(edi + 0x10u);
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = query_2;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	eax = MEM32(edi + 0x14u);
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = query_2;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	eax = MEM32(edi + 0x18u);
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = query_2;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	g_esp = g_esp + 0x10u;
}

/* Assembles a 9-dword matrix from *arg0, three dwords from *arg1 and the remaining arguments into a
   local structure, calls SceneGraphCollectObjects with the global at 0x240C0C, and writes two results
   back through the out pointers. */
uint32_t SceneGraphCollectObjectsWithTransform(uint32_t matrix, uint32_t position, uint32_t box, uint32_t sphere, uint32_t capacity, uint32_t handles, uint32_t second_capacity, uint32_t second_handles, uint32_t present_count, uint32_t present_handles, uint32_t second_present_count, uint32_t second_present_handles, uint32_t flagged_only, uint32_t count, uint32_t second_count)
{
	uint32_t eax = 0, ecx = 0, edx = 0, flagged_only_2 = 0, inside = 0, matrix_2 = 0, node = 0, position_2 = 0, query = 0, sphere_2 = 0;
	uint32_t saved_second_count = 0, saved_count = 0;

	g_esp = g_esp - 0x60u;
	saved_count = count;
	saved_second_count = second_count;
	MEM32(g_esp + 0x40u) = handles;
	MEM32(g_esp + 0x3Cu) = capacity;
	MEM32(g_esp + 0x4Cu) = second_handles;
	MEM32(g_esp + 0x48u) = second_capacity;
	MEM32(g_esp + 0x50u) = present_count;
	MEM32(g_esp + 0x54u) = present_handles;
	MEM32(g_esp + 0x58u) = second_present_count;
	matrix_2 = matrix;
	edx = MEM32(matrix_2);
	MEM32(g_esp + 0x5Cu) = second_present_handles;
	ecx = MEM32(matrix_2 + 4u);
	MEM32(g_esp + 4u) = edx;
	edx = MEM32(matrix_2 + 8u);
	MEM32(g_esp + 8u) = ecx;
	ecx = MEM32(matrix_2 + 0xCu);
	MEM32(g_esp + 0xCu) = edx;
	edx = MEM32(matrix_2 + 0x10u);
	MEM32(g_esp + 0x10u) = ecx;
	ecx = MEM32(matrix_2 + 0x14u);
	MEM32(g_esp + 0x14u) = edx;
	edx = MEM32(matrix_2 + 0x18u);
	MEM32(g_esp + 0x18u) = ecx;
	ecx = MEM32(matrix_2 + 0x1Cu);
	MEM32(g_esp + 0x1Cu) = edx;
	edx = MEM32(matrix_2 + 0x20u);
	position_2 = position;
	MEM32(g_esp + 0x20u) = ecx;
	ecx = MEM32(position_2);
	MEM32(g_esp + 0x24u) = edx;
	edx = MEM32(position_2 + 4u);
	eax = MEM32(position_2 + 8u);
	MEM32(g_esp + 0x28u) = ecx;
	MEM32(g_esp + 0x2Cu) = edx;
	sphere_2 = sphere;
	MEM32(g_esp + 0x30u) = eax;
	flagged_only_2 = flagged_only;
	MEM32(g_esp + 0x34u) = box;
	MEM32(g_esp) = sphere_2;
	edx = vcLightQuadtree;
	inside = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	query = g_esp;
	node = MEM32(edx + 4u);
	SceneGraphCollectObjects(node, query, inside, flagged_only_2);
	eax = saved_count;
	if (eax != 0u)
		MEM32(eax) = MEM32(g_esp + 0x38u);
	eax = saved_second_count;
	if (eax != 0u)
		MEM32(eax) = MEM32(g_esp + 0x44u);
	g_esp = g_esp + 0x60u;
	return eax;
}

/* Walks the light list (arg5..arg6), accumulating each light's contribution from its position (+0x30),
   radius (+0x18) and flag byte (+0x24) against the position (arg0) and normal (arg1), clamps the result,
   transforms it by the base color (arg2) and scale (arg3), and returns a packed RGBA color built with
   the alpha (arg4). */
void LightListComputeColor(uint32_t esi, uint32_t edi, uint32_t position, uint32_t normal, uint32_t ambient, uint32_t scale, uint32_t alpha, uint32_t lights, uint32_t lights_end, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint8_t eax = 0;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = position;
	MEM32(g_esp + 8u) = normal;
	MEM32(g_esp + 0xCu) = ambient;
	MEM32(g_esp + 0x10u) = scale;
	MEM32(g_esp + 0x14u) = alpha;
	MEM32(g_esp + 0x18u) = lights;
	MEM32(g_esp + 0x1Cu) = lights_end;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x2Cu;
	edx = MEM32(ebp_2 + 0x20u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 0x1Cu);
	MEM32(ebp_2 - 0x20u) = 0u;
	MEM32(ebp_2 - 0x1Cu) = 0u;
	MEM32(ebp_2 - 0x18u) = 0u;
	if (edi_2 != edx)
	{
		do
		{
			esi_2 = MEM32(edi_2);
			eax = (uint8_t)MEM32(esi_2 + 0x24u);
			MEM32(ebp_2 - 0x14u) = esi_2;
			if ((eax & 4u) == 0u)
			{
				if ((eax & 8u) != 0u)
				{
					MEM32(ebp_2 + 0x1Cu) = esi_2 + 0x30u;
					ebx_2 = MEM32(ebp_2 + 0xCu);
					ecx = MEM32(ebp_2 + 0x1Cu);
					t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(ebp_2 - 0x10u) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
					f0 = FLOAT_AT(ebp_2 - 0x10u);
					MEMF(ebp_2 + 0x1Cu) = (float)-f0;
				}
				if (FLOAT_AT(ebp_2 + 0x1Cu) > 0.0f)
				{
					MEM32(ebp_2 - 4u) = ebp_2 - 0x20u;
					MEM32(ebp_2 + 0x20u) = ebp_2 - 0x20u;
					ebx_2 = MEM32(ebp_2 - 0x14u);
					ecx = MEM32(ebp_2 - 4u);
					eax_2 = MEM32(ebp_2 + 0x20u);
					t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x1Cu));
					t3 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x1Cu)) + FLOAT_AT(ecx));
					t4 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x1Cu)) + FLOAT_AT(ecx + 4u));
					MEMF(eax_2 + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
					MEMF(eax_2) = (float)t3;
					MEMF(eax_2 + 4u) = (float)t4;
				}
			}
			else
			{
				MEM32(ebp_2 - 4u) = esi_2 + 0x30u;
				MEM32(ebp_2 + 0x20u) = ebp_2 - 0x2Cu;
				ebx_2 = MEM32(ebp_2 + 8u);
				ecx = MEM32(ebp_2 - 4u);
				eax_2 = MEM32(ebp_2 + 0x20u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t5 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax_2 + 4u) = (float)f1;
				MEMF(eax_2 + 8u) = (float)t5;
				MEM32(ebp_2 + 0x20u) = ebp_2 - 0x2Cu;
				ebx_2 = MEM32(ebp_2 + 0x20u);
				t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t7 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t8 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t9 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t7;
					MEMF(ebx_2 + 4u) = (float)t8;
					MEMF(ebx_2) = (float)t9;
					MEMF(ebp_2 - 8u) = (float)f0;
				}
				else
					MEMF(ebp_2 - 8u) = (float)f0;
				if ((MEM8(esi_2 + 0x24u) & 0x10u) != 0u || !(FLOAT_AT(ebp_2 - 8u) > FLOAT_AT(esi_2 + 0x18u)))
				{
					MEM32(ebp_2 + 0x1Cu) = ebp_2 - 0x2Cu;
					ebx_2 = MEM32(ebp_2 + 0xCu);
					ecx = MEM32(ebp_2 + 0x1Cu);
					t10 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(ebp_2 - 0xCu) = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
					f0 = FLOAT_AT(ebp_2 - 0xCu);
					MEMF(ebp_2 + 0x1Cu) = (float)-f0;
					if (FLOAT_AT(ebp_2 + 0x1Cu) > 0.0f)
					{
						MEM32(ebp_2 - 4u) = ebp_2 - 0x20u;
						MEM32(ebp_2 + 0x20u) = ebp_2 - 0x20u;
						ebx_2 = MEM32(ebp_2 - 0x14u);
						ecx = MEM32(ebp_2 - 4u);
						eax_2 = MEM32(ebp_2 + 0x20u);
						t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x1Cu));
						t3 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x1Cu)) + FLOAT_AT(ecx));
						t4 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x1Cu)) + FLOAT_AT(ecx + 4u));
						MEMF(eax_2 + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
						MEMF(eax_2) = (float)t3;
						MEMF(eax_2 + 4u) = (float)t4;
					}
				}
			}
			edi_2 += 4u;
		} while (edi_2 != edx);
		if (!(FLOAT_AT(ebp_2 - 0x20u) < 0.0f))
		{
			if (FLOAT_AT(ebp_2 - 0x20u) > 1.0)
				MEM32(ebp_2 - 0x20u) = 0x3F800000u;
		}
		else
			MEM32(ebp_2 - 0x20u) = 0u;
		if (!(FLOAT_AT(ebp_2 - 0x1Cu) < 0.0f))
		{
			if (FLOAT_AT(ebp_2 - 0x1Cu) > 1.0)
				MEM32(ebp_2 - 0x1Cu) = 0x3F800000u;
		}
		else
			MEM32(ebp_2 - 0x1Cu) = 0u;
		if (!(FLOAT_AT(ebp_2 - 0x18u) < 0.0f))
		{
			if (FLOAT_AT(ebp_2 - 0x18u) > 1.0)
				MEM32(ebp_2 - 0x18u) = 0x3F800000u;
		}
		else
			MEM32(ebp_2 - 0x18u) = 0u;
	}
	MEM32(ebp_2 + 0x20u) = ebp_2 - 0x20u;
	MEM32(ebp_2 + 0x1Cu) = ebp_2 - 0x20u;
	ebx_2 = MEM32(ebp_2 + 0x20u);
	ecx = MEM32(ebp_2 + 0x14u);
	edx = MEM32(ebp_2 + 0x10u);
	eax_2 = MEM32(ebp_2 + 0x1Cu);
	t11 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
	t12 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx)) + FLOAT_AT(edx));
	t13 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + FLOAT_AT(edx + 4u));
	t14 = x87_round(t11 + FLOAT_AT(edx + 8u));
	MEMF(eax_2) = (float)t12;
	MEMF(eax_2 + 8u) = (float)t14;
	MEMF(eax_2 + 4u) = (float)t13;
	if (!(FLOAT_AT(ebp_2 - 0x20u) < 0.0f))
	{
		if (FLOAT_AT(ebp_2 - 0x20u) > 1.0)
			MEM32(ebp_2 - 0x20u) = 0x3F800000u;
	}
	else
		MEM32(ebp_2 - 0x20u) = 0u;
	if (!(FLOAT_AT(ebp_2 - 0x1Cu) < 0.0f))
	{
		if (FLOAT_AT(ebp_2 - 0x1Cu) > 1.0)
			MEM32(ebp_2 - 0x1Cu) = 0x3F800000u;
	}
	else
		MEM32(ebp_2 - 0x1Cu) = 0u;
	if (!(FLOAT_AT(ebp_2 - 0x18u) < 0.0f))
	{
		if (FLOAT_AT(ebp_2 - 0x18u) > 1.0)
			MEM32(ebp_2 - 0x18u) = 0x3F800000u;
	}
	else
		MEM32(ebp_2 - 0x18u) = 0u;
	MEMF(ebp_2 + 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 + 0x18u) * 255.0);
	MEM32(ebp_2 + 0x20u) = x87_fist(FLOAT_AT(ebp_2 + 0x1Cu), 0x20u);
	MEMF(ebp_2 + 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 - 0x20u) * 255.0);
	MEM32(ebp_2 + 0x18u) = x87_fist(FLOAT_AT(ebp_2 + 0x1Cu), 0x20u);
	MEMF(ebp_2 + 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 - 0x1Cu) * 255.0);
	MEM32(ebp_2 - 0x14u) = x87_fist(FLOAT_AT(ebp_2 + 0x1Cu), 0x20u);
	MEMF(ebp_2 + 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 - 0x18u) * 255.0);
	MEM32(ebp_2 - 0x10u) = x87_fist(FLOAT_AT(ebp_2 + 0x1Cu), 0x20u);
	g_esp = g_esp + 4u;
	eax_2 = (((((MEM32(ebp_2 + 0x20u) << 8) + MEM32(ebp_2 + 0x18u)) << 8) + MEM32(ebp_2 - 0x14u)) << 8) + MEM32(ebp_2 - 0x10u);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
	*p_eax = eax_2;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
}

/* For each object handle in the array, resolves it through vcClassByType, drops the entry with
   vcObjectRelease when the object has no +0x28 field or SphereIntersectClassify returns zero, compacts
   the survivors and zero-fills the tail, returning the surviving count in eax. */
uint32_t ObjectArrayFilterValidObjects(uint32_t count, uint32_t handles, uint32_t sphere)
{
	uint32_t count_2 = 0, eax = 0, ebx = 0, esi = 0, handle = 0, handles_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sphere_a = 0, sphere_b = 0;
	uint32_t stack = 0, saved_sphere = 0;

	g_esp = g_esp - 0x10u;
	saved_sphere = sphere;
	count_2 = count;
	ebx = 0u;
	esi = 0u;
	handles_2 = handles;
	if ((int32_t)count_2 > 0)
	{
		do
		{
			eax = MEM32(handles_2 + esi * 4u);
			if (eax == 0u)
				break;
			if (eax != vcObjectCacheHandle)
			{
				if ((eax & ~0xFFFFFFu) != 0u)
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
			if (MEM32(eax + 0x28u) != 0u)
			{
				MEM32(g_esp + 0xCu) = MEM32(eax + 0x18u);
				MEM32(g_esp) = MEM32(eax + 0xCu);
				MEM32(g_esp + 4u) = MEM32(eax + 0x10u);
				sphere_b = saved_sphere;
				sphere_a = g_esp;
				MEM32(g_esp + 8u) = MEM32(eax + 0x14u);
				eax = SphereIntersectClassify(sphere_a, sphere_b);
				if (eax == 0u)
				{
					stack = MEM32(handles_2 + esi * 4u);
					handle = stack;
					x86_call(vcObjectRelease_entry, 0x0012910Au, 1, handle);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
				}
				else
				{
					MEM32(handles_2 + ebx * 4u) = MEM32(handles_2 + esi * 4u);
					ebx++;
				}
			}
			else
			{
				stack = MEM32(handles_2 + esi * 4u);
				handle = stack;
				x86_call(vcObjectRelease_entry, 0x0012910Au, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
			}
			esi++;
		} while ((int32_t)esi < (int32_t)count_2);
	}
	if ((int32_t)ebx < (int32_t)count_2)
		x86_rep_stos32(handles_2 + ebx * 4u, 0u, count_2 - ebx);
	eax = ebx;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The load callback of vcLight: reads its record by the version (two triples, its words and its flags at
   +0x24), then, by its flag 8, puts it in the lights' quadtree or moves its entry there
   (QuadtreeObjectInsert, QuadtreeObjectMove). Hands back 1. */
uint32_t vcLight_Load(uint32_t ebx, uint32_t ebp, uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edx = 0, esi = 0, file_2 = 0, file_3 = 0, ignored = 0, ignored_2 = 0, position = 0, radius = 0, to = 0;
	uint32_t saved_ebx = 0, saved_ebp = 0, stack = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0, saved_handle = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x14u;
	saved_handle = handle;
	stack_1FFFF8 = version;
	stack_1FFFF4 = object;
	saved_ebx = ebx;
	saved_ebp = ebp;
	ebp_2 = stack_1FFFF8;
	file_2 = file;
	stack = 1u;
	if (ebp_2 >= 2u)
	{
		esi = stack_1FFFF4;
		buffer = esi;
		file_3 = file_2;
		count = stack;
		FileReadTriples(file_3, buffer, count, &ignored, &ignored_2);
	}
	else
	{
		buffer = g_esp + 4u;
		file_3 = file_2;
		count = stack;
		FileReadQuads(file_3, buffer, count);
		esi = stack_1FFFF4;
		ecx = MEM32(g_esp + 8u);
		MEMF(esi) = (float)FLOAT_AT(g_esp + 4u);
		edx = MEM32(g_esp + 0xCu);
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
	}
	eax = esi + 0xCu;
	count = 1u;
	buffer = eax;
	file_3 = file_2;
	stack_1FFFF8 = eax;
	FileReadTriples(file_3, buffer, count, &ignored, &ignored_2);
	eax = esi + 0x18u;
	to = eax;
	file_3 = file_2;
	stack_1FFFF4 = eax;
	x86_call(vcFileReadU32_entry, 0x00129197u, 2, file_3, to);
	ignored_2 = g_edx;
	if (ebp_2 < 3u)
	{
		to = g_esp;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x001291AAu, 2, file_3, to);
		ignored_2 = g_edx;
	}
	to = esi + 0x1Cu;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001291B7u, 2, file_3, to);
	ignored_2 = g_edx;
	to = esi + 0x20u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001291C1u, 2, file_3, to);
	ignored_2 = g_edx;
	ebx_2 = esi + 0x24u;
	to = ebx_2;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001291CBu, 2, file_3, to);
	ignored_2 = g_edx;
	to = esi + 0x28u;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001291D5u, 2, file_3, to);
	ignored_2 = g_edx;
	to = esi + 0x2Cu;
	file_3 = file_2;
	x86_call(vcFileReadU32_entry, 0x001291DFu, 2, file_3, to);
	ignored_2 = g_edx;
	if (ebp_2 < 2u)
	{
		to = g_esp;
		file_3 = file_2;
		x86_call(vcFileReadU32_entry, 0x001291F2u, 2, file_3, to);
		ignored_2 = g_edx;
	}
	ebx_2 = MEM32(ebx_2);
	if (ebx_2 == 8u)
		MEM32(stack_1FFFF4) = 0x48F42400u;
	ebp_2 = saved_ebp;
	t1 = ebx_2 & 8u;
	ebx_2 = saved_ebx;
	if (t1 == 0u)
	{
		radius = 0xBF800000u;
		position = stack_1FFFF8;
		handle = saved_handle;
		QuadtreeObjectMove(ebp_2, handle, position, radius);
		eax = 1u;
		g_esp = g_esp + 0x14u;
		return eax;
	}
	position = 0u;
	handle = saved_handle;
	QuadtreeObjectInsert(ebx_2, ebp_2, handle, position);
	eax = 1u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Registers the vcLight class (class 3, version 3) with its callbacks and makes the quadtree the lights
   go in (0x240C0C, over a square of 500000). */
void vcLight_Register(void)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0;

	edx = MEM32(VcLightText_VA + 0x4u);
	g_esp = g_esp - 0x6Cu;
	x86_rep_stos32(g_esp + 0x10u, 0u, 0x17u);
	ecx = MEM32(VcLightText_VA);
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x10u) = 3u;
	MEM32(g_esp + 0x38u) = 3u;
	capacity = 0x10u;
	desc = g_esp + 0x10u;
	MEM32(g_esp + 0x4Cu) = 0x13FDD0u;
	MEM32(g_esp + 0x64u) = 0x128040u;
	MEM32(g_esp + 0x44u) = 0x127FD0u;
	MEM32(g_esp + 0x5Cu) = 0x128500u;
	MEM32(g_esp + 0x48u) = 0x128020u;
	MEM32(g_esp + 0x50u) = 0x129130u;
	MEM32(g_esp + 0x14u) = ecx;
	MEM32(g_esp + 0x18u) = edx;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x001292C2u, 2, desc, capacity);
	edx = g_edx;
	arg2 = 0x10u;
	ecx = g_esp;
	arg1 = ecx;
	arg0 = 5u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0x48F42400u;
	vcQuadtreeCreate(ecx, arg0, arg1, arg2, &eax, &edx);
	vcLightQuadtree = eax;
	g_esp = g_esp + 0x6Cu;
}

/* Accumulates the RGB contribution of every entry in the [ecx,edx) list whose flags at +0x24 mark it as
   a light (directional lights scaled by the entry's direction and distance-attenuated lights compared
   against the radius at +0x18), then clamps each channel to 0..1, scales by 255 and packs them into a
   0xRRGGBBAA color returned in eax. */
void LightListComputePackedColor(uint32_t ecx, uint32_t edx, uint32_t position, uint32_t normal, uint32_t *p_base_color, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t base_color = *p_base_color;
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, esi_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = position;
	MEM32(g_esp + 8u) = normal;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = ecx;
	MEM32(ebp_2 - 0x28u) = MEM32(base_color);
	ecx_2 = MEM32(base_color + 4u);
	eax = MEM32(base_color + 8u);
	MEM32(ebp_2 - 0x24u) = ecx_2;
	MEM32(ebp_2 - 0x20u) = eax;
	if (edi_2 != edx)
	{
		do
		{
			esi_2 = MEM32(edi_2);
			eax_2 = (uint8_t)MEM32(esi_2 + 0x24u);
			MEM32(ebp_2 - 0x1Cu) = esi_2;
			if ((eax_2 & 4u) == 0u)
			{
				if ((eax_2 & 8u) != 0u)
				{
					MEM32(ebp_2 - 0xCu) = esi_2 + 0x30u;
					ebx_2 = MEM32(ebp_2 + 0xCu);
					ecx_2 = MEM32(ebp_2 - 0xCu);
					t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx_2 + 8u));
					MEMF(ebp_2 - 0x18u) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx_2))));
					f0 = FLOAT_AT(ebp_2 - 0x18u);
					MEMF(ebp_2 - 4u) = (float)-f0;
				}
				if (FLOAT_AT(ebp_2 - 4u) > 0.0f)
				{
					MEM32(ebp_2 - 8u) = ebp_2 - 0x28u;
					MEM32(ebp_2 - 0xCu) = ebp_2 - 0x28u;
					ebx_2 = MEM32(ebp_2 - 0x1Cu);
					ecx_2 = MEM32(ebp_2 - 8u);
					eax = MEM32(ebp_2 - 0xCu);
					t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 4u));
					t3 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 4u)) + FLOAT_AT(ecx_2));
					t4 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 4u)) + FLOAT_AT(ecx_2 + 4u));
					MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx_2 + 8u));
					MEMF(eax) = (float)t3;
					MEMF(eax + 4u) = (float)t4;
				}
			}
			else
			{
				MEM32(ebp_2 - 0xCu) = esi_2 + 0x30u;
				MEM32(ebp_2 - 8u) = ebp_2 - 0x34u;
				ebx_2 = MEM32(ebp_2 + 8u);
				ecx_2 = MEM32(ebp_2 - 0xCu);
				eax = MEM32(ebp_2 - 8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx_2 + 4u));
				t5 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx_2 + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx_2));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				MEM32(ebp_2 - 0xCu) = ebp_2 - 0x34u;
				ebx_2 = MEM32(ebp_2 - 0xCu);
				t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t7 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t8 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t9 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t7;
					MEMF(ebx_2 + 4u) = (float)t8;
					MEMF(ebx_2) = (float)t9;
					MEMF(ebp_2 - 0x10u) = (float)f0;
				}
				else
					MEMF(ebp_2 - 0x10u) = (float)f0;
				if ((MEM8(esi_2 + 0x24u) & 0x10u) != 0u || !(FLOAT_AT(ebp_2 - 0x10u) > FLOAT_AT(esi_2 + 0x18u)))
				{
					MEM32(ebp_2 - 0xCu) = ebp_2 - 0x34u;
					ebx_2 = MEM32(ebp_2 + 0xCu);
					ecx_2 = MEM32(ebp_2 - 0xCu);
					t10 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx_2 + 8u));
					MEMF(ebp_2 - 0x14u) = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx_2))));
					f0 = FLOAT_AT(ebp_2 - 0x14u);
					MEMF(ebp_2 - 4u) = (float)-f0;
					if (FLOAT_AT(ebp_2 - 4u) > 0.0f)
					{
						MEM32(ebp_2 - 8u) = ebp_2 - 0x28u;
						MEM32(ebp_2 - 0xCu) = ebp_2 - 0x28u;
						ebx_2 = MEM32(ebp_2 - 0x1Cu);
						ecx_2 = MEM32(ebp_2 - 8u);
						eax = MEM32(ebp_2 - 0xCu);
						t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 4u));
						t3 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 4u)) + FLOAT_AT(ecx_2));
						t4 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 4u)) + FLOAT_AT(ecx_2 + 4u));
						MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx_2 + 8u));
						MEMF(eax) = (float)t3;
						MEMF(eax + 4u) = (float)t4;
					}
				}
			}
			edi_2 += 4u;
		} while (edi_2 != edx);
	}
	if (!(FLOAT_AT(ebp_2 - 0x28u) < 0.0f))
	{
		if (FLOAT_AT(ebp_2 - 0x28u) > 1.0)
			MEM32(ebp_2 - 0x28u) = 0x3F800000u;
	}
	else
		MEM32(ebp_2 - 0x28u) = 0u;
	if (!(FLOAT_AT(ebp_2 - 0x24u) < 0.0f))
	{
		if (FLOAT_AT(ebp_2 - 0x24u) > 1.0)
			MEM32(ebp_2 - 0x24u) = 0x3F800000u;
	}
	else
		MEM32(ebp_2 - 0x24u) = 0u;
	if (!(FLOAT_AT(ebp_2 - 0x20u) < 0.0f))
	{
		if (FLOAT_AT(ebp_2 - 0x20u) > 1.0)
			MEM32(ebp_2 - 0x20u) = 0x3F800000u;
	}
	else
		MEM32(ebp_2 - 0x20u) = 0u;
	MEM32(ebp_2 - 0x1Cu) = 0x437F0000u;
	MEM32(ebp_2 - 0x18u) = x87_fist(FLOAT_AT(ebp_2 - 0x1Cu), 0x20u);
	MEMF(ebp_2 - 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 - 0x28u) * 255.0);
	MEM32(ebp_2 - 0x14u) = x87_fist(FLOAT_AT(ebp_2 - 0x1Cu), 0x20u);
	MEMF(ebp_2 - 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 - 0x24u) * 255.0);
	MEM32(ebp_2 - 0x10u) = x87_fist(FLOAT_AT(ebp_2 - 0x1Cu), 0x20u);
	MEMF(ebp_2 - 0x1Cu) = (float)x87_round(FLOAT_AT(ebp_2 - 0x20u) * 255.0);
	MEM32(ebp_2 - 0xCu) = x87_fist(FLOAT_AT(ebp_2 - 0x1Cu), 0x20u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	base_color = (((((MEM32(ebp_2 - 0x18u) << 8) + MEM32(ebp_2 - 0x14u)) << 8) + MEM32(ebp_2 - 0x10u)) << 8) + MEM32(ebp_2 - 0xCu);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_base_color = base_color;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Zeroes the eight light state entries at 0x248D98. */
uint32_t LightStateArrayClear(void)
{
	uint32_t eax = 0;

	eax = 0u;
	x86_rep_stos32(LightHandles_VA, 0u, 8u);
	return eax;
}

/* For each of the eight light slots sets both light state arrays at 0x248D78 and 0x248D98 to the slot
   index and calls D3DDevice_LightEnable for it. */
void LightsDisableAll(void)
{
	uint32_t edi = 0, enable = 0, esi = 0, light_index = 0;

	edi = 0u;
	esi = 0u;
	do
	{
		enable = edi;
		light_index = esi;
		x86_call(D3DDevice_LightEnable, 0x0013D23Du, 2, light_index, enable);
		LightEnabled(esi) = edi;
		LightHandles(esi) = edi;
		esi++;
	} while ((int32_t)esi < 8);
}

/* Builds a D3DLIGHT from the light object's position/direction fields and its type bit, then uploads it
   with D3DDevice_SetLight. */
void LightSetFromObject(uint32_t edx, uint32_t light_index)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ecx = 0, edx_2 = 0;
	uint32_t saved_light_index = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x68u;
	saved_light_index = light_index;
	x86_rep_stos32(g_esp, 0u, 0x1Au);
	ecx = MEM32(edx + 0x4u);
	MEM32(g_esp + 4u) = MEM32(edx);
	MEM32(g_esp + 0xCu) = MEM32(edx + 0x8u);
	t1 = MEM8(vcLight_flags_VA(edx)) & 4u;
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	MEM32(g_esp + 0x30u) = 0x3F800000u;
	MEM32(g_esp + 0x20u) = 0x3F800000u;
	MEM32(g_esp + 0x54u) = 0x3F800000u;
	MEM32(g_esp + 0x58u) = 0u;
	if (t1 == 0u)
	{
		eax = MEM32(edx + 0xCu);
		ecx = MEM32(edx + 0x10u);
		edx_2 = MEM32(edx + 0x14u);
		MEM32(g_esp + 0x40u) = eax;
		MEM32(g_esp + 0x44u) = ecx;
		arg1 = g_esp;
		arg0 = saved_light_index;
		MEM32(g_esp) = 3u;
		MEM32(g_esp + 0x48u) = edx_2;
		g_edx = edx_2;
		x86_call(D3DDevice_SetLight, 0x0013D317u, 2, arg0, arg1);
		g_esp = g_esp + 0x68u;
		return;
	}
	eax = MEM32(edx + 0x10u);
	MEM32(g_esp + 0x34u) = MEM32(edx + 0xCu);
	ecx = MEM32(edx + 0x14u);
	edx_2 = MEM32(edx + 0x18u);
	MEM32(g_esp + 0x38u) = eax;
	MEM32(g_esp + 0x3Cu) = ecx;
	arg1 = g_esp;
	arg0 = saved_light_index;
	MEM32(g_esp) = 1u;
	MEM32(g_esp + 0x4Cu) = edx_2;
	g_edx = edx_2;
	x86_call(D3DDevice_SetLight, 0x0013D2E7u, 2, arg0, arg1);
	g_esp = g_esp + 0x68u;
}

/* Takes two lists of light handles (two of the arguments) and the count they both hold (the third):
   gathers the lights they name, gives each one not yet in the eight light slots (LightHandles) a free
   slot with LightSetFromObject (resolving its handle through vcClassByType and the object cache), and
   enables the slots the lists use and disables the others with D3DDevice_LightEnable. Sets render state
   102 to 1 when any light is on and to 0 when none is or the count is 0. */
void LightEnableFromObjectLists(uint32_t lights, uint32_t more_lights, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, enable = 0, esi = 0, light_index = 0, more_lights_2 = 0;
	uint32_t stack = 0, saved_count = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x20u;
	saved_count = count;
	count_2 = count;
	esi = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0u;
	stack = 0u;
	if (count_2 == 0u)
	{
		eax = 0u;
		if (vcRenderStates(102) != eax)
		{
			ecx = D3D__DirtyFlags | 0x1200u;
			vcRenderStates(102) = eax;
			D3D__DirtyFlags = ecx;
			D3D__RenderState(102) = eax;
		}
		g_esp = g_esp + 0x20u;
		return;
	}
	ebx = lights;
	if (ebx != esi)
	{
		edx = ebx;
		if ((int32_t)esi < (int32_t)count_2)
		{
			do
			{
				ecx = MEM32(edx);
				if (ecx == 0u)
					break;
				eax = 0u;
				do
				{
					if (LightHandles(eax) == ecx)
					{
						if (eax == 0xFFFFFFFFu)
							break;
						MEM32(g_esp + eax * 4u) = 1u;
						break;
					}
					eax++;
				} while ((int32_t)eax < 8);
				edx += 4u;
				esi++;
			} while ((int32_t)esi < (int32_t)count);
		}
	}
	more_lights_2 = more_lights;
	if (more_lights_2 != 0u)
	{
		esi = 0u;
		edx = more_lights_2;
		if ((int32_t)count > 0)
		{
			do
			{
				ecx = MEM32(edx);
				if (ecx == 0u)
					break;
				eax = 0u;
				do
				{
					if (LightHandles(eax) == ecx)
					{
						if (eax == 0xFFFFFFFFu)
							break;
						MEM32(g_esp + eax * 4u) = 1u;
						break;
					}
					eax++;
				} while ((int32_t)eax < 8);
				edx += 4u;
				esi++;
			} while ((int32_t)esi < (int32_t)saved_count);
		}
	}
	if (ebx != 0u)
	{
		edi = 0u;
		if ((int32_t)saved_count > 0)
		{
			do
			{
				eax = MEM32(ebx);
				if (eax == 0u)
					break;
				ecx = 0u;
				for (;;)
				{
					if (LightHandles(ecx) == eax)
					{
						if (ecx != 0xFFFFFFFFu)
							break;
					}
					else
					{
						ecx++;
						if ((int32_t)ecx < 8)
							continue;
					}
					esi = 0u;
					for (;;)
					{
						if (MEM32(g_esp + esi * 4u) != 0u)
						{
							esi++;
							if ((int32_t)esi >= 8)
								break;
							continue;
						}
						if (eax != vcObjectCacheHandle)
						{
							if ((eax & ~0xFFFFFFu) != 0u)
								edx = 0u;
							else
							{
								vcObjectCacheHandle = eax;
								eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
								vcObjectCacheData = eax;
								edx = eax;
							}
						}
						else
							edx = vcObjectCacheData;
						light_index = esi;
						LightSetFromObject(edx, light_index);
						edx = MEM32(ebx);
						MEM32(g_esp + esi * 4u) = 1u;
						LightHandles(esi) = edx;
						break;
					}
					break;
				}
				ebx += 4u;
				edi++;
			} while ((int32_t)edi < (int32_t)saved_count);
		}
	}
	if (more_lights_2 != 0u)
	{
		ebx = 0u;
		edi = more_lights_2;
		if ((int32_t)saved_count > 0)
		{
			do
			{
				eax = MEM32(edi);
				if (eax == 0u)
					break;
				ecx = 0u;
				for (;;)
				{
					if (LightHandles(ecx) == eax)
					{
						if (ecx != 0xFFFFFFFFu)
							break;
					}
					else
					{
						ecx++;
						if ((int32_t)ecx < 8)
							continue;
					}
					esi = 0u;
					for (;;)
					{
						if (MEM32(g_esp + esi * 4u) != 0u)
						{
							esi++;
							if ((int32_t)esi >= 8)
								break;
							continue;
						}
						if (eax != vcObjectCacheHandle)
						{
							if ((eax & ~0xFFFFFFu) != 0u)
								edx = 0u;
							else
							{
								vcObjectCacheHandle = eax;
								eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
								vcObjectCacheData = eax;
								edx = eax;
							}
						}
						else
							edx = vcObjectCacheData;
						light_index = esi;
						LightSetFromObject(edx, light_index);
						edx = MEM32(edi);
						MEM32(g_esp + esi * 4u) = 1u;
						LightHandles(esi) = edx;
						break;
					}
					break;
				}
				edi += 4u;
				ebx++;
			} while ((int32_t)ebx < (int32_t)saved_count);
		}
	}
	esi = 0u;
	edi = 0u;
	do
	{
		if ((int32_t)saved_count <= (int32_t)edi)
		{
			eax = LightEnabled(esi);
			if (eax != 0u)
			{
				enable = 0u;
				light_index = esi;
				LightEnabled(esi) = 0u;
				x86_call(D3DDevice_LightEnable, 0x0013D5BDu, 2, light_index, enable);
			}
		}
		else
		{
			t1 = MEM32(g_esp + esi * 4u);
			eax = LightEnabled(esi);
			if (t1 == 0u)
			{
				if (eax != 0u)
				{
					enable = 0u;
					light_index = esi;
					LightEnabled(esi) = 0u;
					x86_call(D3DDevice_LightEnable, 0x0013D5BDu, 2, light_index, enable);
				}
			}
			else
			{
				if (eax == 0u)
				{
					enable = 1u;
					light_index = esi;
					LightEnabled(esi) = 1u;
					x86_call(D3DDevice_LightEnable, 0x0013D593u, 2, light_index, enable);
				}
				edi++;
				stack = stack + 1u;
			}
		}
		esi++;
	} while ((int32_t)esi < 8);
	if ((int32_t)stack <= 0)
	{
		eax = 0u;
		if (vcRenderStates(102) != eax)
		{
			ecx = D3D__DirtyFlags | 0x1200u;
			vcRenderStates(102) = eax;
			D3D__DirtyFlags = ecx;
			D3D__RenderState(102) = eax;
		}
		g_esp = g_esp + 0x20u;
		return;
	}
	eax = 1u;
	if (vcRenderStates(102) != eax)
	{
		ecx = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = eax;
		D3D__DirtyFlags = ecx;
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
	g_eax = QuadtreeObjectInsert(g_ebx, g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void QuadtreeObjectMove_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = QuadtreeObjectMove(g_ebp, ARG32(0), ARG32(1), ARG32(2));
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
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	SceneObjectInsertIntoTrees(ARG32(0), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	LightListComputeColor(g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), &eax_out, &ebx_out, &ebp_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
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
	g_eax = vcLight_Load(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	LightListComputePackedColor(g_ecx, g_edx, ARG32(0), ARG32(1), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
