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
	uint32_t eax = 0, entry = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, tree = 0;

	esi = object;
	entry = vcLight_quadtree_entry(esi);
	tree = vcLightQuadtree;
	vcQuadtreeRemove(tree, entry, &ignored, &edx);
	ptr = esi;
	g_edx = edx;
	x86_call(crt_free, 0x0012803Bu, 1, ptr);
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
	x86_rep_movs32(eax, source, 0x10u);
	MEM32(eax + 0x3Cu) = 0u;
	return eax;
}

/* Sets the object's position from the given vector and its radius at offset 0x18 to 500000.0, inserts it
   into the quadtree with vcQuadtreeInsert when it has no node, and calls SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectInsert(uint32_t handle, uint32_t position)
{
	uint32_t centre = 0, eax = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, object = 0, radius = 0, tree = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	eax = vcObjectCacheHandle;
	edi = handle;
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
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0u;
	MEM32(frame + 8u) = 0u;
	if ((MEM8(esi + 0x2Cu) & 1u) != 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = position;
	if (eax != 0u)
	{
		MEM32(esi + 0xCu) = MEM32(eax);
		MEM32(esi + 0x10u) = MEM32(eax + 4u);
		MEM32(esi + 0x14u) = MEM32(eax + 8u);
	}
	eax = MEM32(esi + 0x3Cu);
	MEM32(esi + 0x18u) = 0x48F42400u;
	if (eax == 0u)
	{
		object = edi;
		radius = 0x48F42400u;
		centre = frame;
		tree = vcLightQuadtree;
		vcQuadtreeInsert(tree, centre, radius, object, &eax, &ignored);
		MEM32(esi + 0x3Cu) = eax;
	}
	handle = edi;
	eax = SceneBoundsTreeGiveLight(handle);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Moves the object in the quadtree with vcQuadtreeMove, or inserts it with vcQuadtreeInsert when it has
   no node, using the given position and radius, storing them on the object and calling
   SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectMove(uint32_t handle, uint32_t position, uint32_t radius)
{
	uint32_t centre = 0, centre_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entry = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, radius_2 = 0, tree = 0;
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
	if (x87_float(radius) < 0.0f)
		stack_1FFFF8 = MEM32(esi + 0x18u);
	if (MEM32(esi + 0x3Cu) != 0u)
	{
		if ((MEM8(esi + 0x2Cu) & 1u) == 0u)
		{
			handle = ebx;
			SceneBoundsTreeGiveLight(handle);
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
		eax = SceneBoundsTreeGiveLight(handle);
		return eax;
	}
	object = ebx;
	radius = stack_1FFFF8;
	centre_2 = edi;
	tree = vcLightQuadtree;
	vcQuadtreeInsert(tree, centre_2, radius, object, &eax, &ignored);
	MEM32(esi + 0x3Cu) = eax;
	MEM32(esi + 0xCu) = MEM32(edi);
	MEM32(esi + 0x10u) = MEM32(edi + 4u);
	handle = ebx;
	MEM32(esi + 0x14u) = MEM32(edi + 8u);
	MEM32(esi + 0x18u) = stack_1FFFF8;
	eax = SceneBoundsTreeGiveLight(handle);
	return eax;
}

/* Removes the object from the quadtree with vcQuadtreeRemove and clears its node when the flag argument
   is 0, otherwise inserts or moves it with vcQuadtreeInsert/vcQuadtreeMove, and stores the flag at
   offset 0x28. */
void QuadtreeObjectSetEnabled(uint32_t handle, uint32_t enabled)
{
	uint32_t centre = 0, centre_2 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, entry = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, radius = 0, radius_2 = 0, tree = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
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
	if ((MEM8(esi + 0x24u) & 4u) == 0u)
	{
		stack = 0x48F42400u;
		MEM32(frame) = 0u;
		MEM32(frame + 4u) = 0u;
		MEM32(frame + 8u) = 0u;
	}
	else
	{
		ecx = MEM32(esi + 0x18u);
		MEM32(frame) = MEM32(esi + 0xCu);
		stack = ecx;
		MEM32(frame + 4u) = MEM32(esi + 0x10u);
		MEM32(frame + 8u) = MEM32(esi + 0x14u);
	}
	edi = enabled;
	if (edi == 0u)
	{
		eax = MEM32(esi + 0x3Cu);
		if (eax != 0u)
		{
			entry = eax;
			tree = vcLightQuadtree;
			vcQuadtreeRemove(tree, entry, &ignored_2, &ignored);
			MEM32(esi + 0x3Cu) = 0u;
		}
		MEM32(esi + 0x28u) = edi;
		g_esp = g_esp + 0xCu;
		return;
	}
	edx = vcLightQuadtree;
	t1 = MEM32(esi + 0x3Cu);
	ecx = frame;
	if (t1 == 0u)
	{
		radius = stack;
		centre = ecx;
		entry = 0u;
		tree = edx;
		vcQuadtreeMove(tree, entry, centre, radius, &ignored_2, &ignored);
		MEM32(esi + 0x28u) = edi;
		g_esp = g_esp + 0xCu;
		return;
	}
	object = eax;
	radius_2 = stack;
	centre_2 = ecx;
	tree = edx;
	vcQuadtreeInsert(tree, centre_2, radius_2, object, &eax, &ignored);
	MEM32(esi + 0x28u) = edi;
	MEM32(esi + 0x3Cu) = eax;
	g_esp = g_esp + 0xCu;
}

/* Resolves the object handle arg0 through vcClassByType's object cache and, if the object's flag byte
   allows, inserts it with vcQuadtreeInsert and then with SceneBoundsTreeGiveLight. */
void SceneObjectInsertIntoTrees(uint32_t handle)
{
	uint32_t centre = 0, eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, object = 0, radius = 0, tree = 0;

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
		return;
	if (MEM32(esi + 0x3Cu) == 0u)
	{
		object = edi;
		radius = MEM32(esi + 0x18u);
		centre = esi + 0xCu;
		tree = vcLightQuadtree;
		vcQuadtreeInsert(tree, centre, radius, object, &eax, &ignored);
		MEM32(esi + 0x3Cu) = eax;
	}
	handle = edi;
	SceneBoundsTreeGiveLight(handle);
}

/* Adds object edi to one of two lists on esi (chosen by the flags at object+0x2C), returning early if it
   is already present, otherwise computing a position from the object matrix at edx+0xC and the list
   matrix at esi+4 when the flag bits at edx+0x24 call for it (or calling
   Matrix3x3MultiplyVectorTransposed) and storing the vcObjectAddRef result in the list. */
void SceneObjectListAdd(uint32_t edx, uint32_t esi, uint32_t edi)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, vector = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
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
				ecx += 4u;
				eax++;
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
		ebx = edx + 0xCu;
		ecx = esi + 0x28u;
		eax = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		eax = edx + 0x30u;
		ebx = esi + 4u;
		ecx = frame;
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
		t2 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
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
			ecx += 4u;
			eax++;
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
	uint32_t box = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, position = 0, segment = 0, sphere = 0, sphere_a = 0, sphere_b = 0;
	uint32_t saved_eax = 0, saved_inside = 0, saved_node = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	saved_node = node;
	saved_inside = inside;
	ebx = query;
	ebp = inside;
	edi = node;
	if (ebp == 0u)
	{
		sphere_b = edi + 0x1Cu;
		sphere_a = MEM32(ebx);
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
				if (flagged_only == 0u || (eax_2 & 2u) != 0u)
				{
					zero = MEM32(ebx + 0x38u) - MEM32(ebx + 0x3Cu) == 0u;
					if (zero == 0u)
					{
						if (saved_inside != 0u)
						{
							edx = edi;
							edi = MEM32(ebp + 0x10u);
							esi = ebx;
							SceneObjectListAdd(edx, esi, edi);
						}
						else
						{
							sphere_b = ebp;
							sphere_a = MEM32(ebx);
							eax = SphereOverlapTest(sphere_a, sphere_b);
							if (eax != 0u)
							{
								position = ebx + 0x28u;
								edx = ebx + 4u;
								segment = ebp;
								esi = frame;
								CollisionTransformSegmentToLocalSpace(edx, esi, segment, position);
								box = MEM32(ebx + 0x34u);
								sphere = frame;
								eax = SphereIntersectsBox(sphere, box);
								if (eax != 0u)
								{
									edx = edi;
									edi = MEM32(ebp + 0x10u);
									esi = ebx;
									SceneObjectListAdd(edx, esi, edi);
								}
							}
						}
					}
				}
			}
			else
			{
				zero = MEM32(ebx + 0x44u) - MEM32(ebx + 0x48u) == 0u;
				if (zero == 0u)
				{
					if (saved_inside != 0u)
					{
						edx = edi;
						edi = MEM32(ebp + 0x10u);
						esi = ebx;
						SceneObjectListAdd(edx, esi, edi);
					}
					else
					{
						sphere_b = ebp;
						sphere_a = MEM32(ebx);
						eax = SphereOverlapTest(sphere_a, sphere_b);
						if (eax != 0u)
						{
							position = ebx + 0x28u;
							edx = ebx + 4u;
							segment = ebp;
							esi = frame;
							CollisionTransformSegmentToLocalSpace(edx, esi, segment, position);
							box = MEM32(ebx + 0x34u);
							sphere = frame;
							eax = SphereIntersectsBox(sphere, box);
							if (eax != 0u)
							{
								edx = edi;
								edi = MEM32(ebp + 0x10u);
								esi = ebx;
								SceneObjectListAdd(edx, esi, edi);
							}
						}
					}
				}
			}
			if (MEM32(ebx + 0x44u) == MEM32(ebx + 0x48u) && MEM32(ebx + 0x38u) == MEM32(ebx + 0x3Cu))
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
	esi = flagged_only;
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = ebx;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	eax = MEM32(edi + 0x10u);
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = ebx;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	eax = MEM32(edi + 0x14u);
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = ebx;
		node = eax;
		SceneGraphCollectObjects(node, query, inside, flagged_only);
	}
	eax = MEM32(edi + 0x18u);
	if (MEM32(eax + 4u) != 0u)
	{
		flagged_only = esi;
		inside = ebp;
		query = ebx;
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
	uint32_t eax = 0, ecx = 0, edx = 0, flagged_only_2 = 0, frame = 0, inside = 0, node = 0, query = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	MEM32(frame + 0x40u) = handles;
	MEM32(frame + 0x3Cu) = capacity;
	MEM32(frame + 0x4Cu) = second_handles;
	MEM32(frame + 0x48u) = second_capacity;
	MEM32(frame + 0x50u) = present_count;
	MEM32(frame + 0x54u) = present_handles;
	MEM32(frame + 0x58u) = second_present_count;
	eax = matrix;
	edx = MEM32(eax);
	MEM32(frame + 0x5Cu) = second_present_handles;
	ecx = MEM32(eax + 4u);
	MEM32(frame + 4u) = edx;
	edx = MEM32(eax + 8u);
	MEM32(frame + 8u) = ecx;
	ecx = MEM32(eax + 0xCu);
	MEM32(frame + 0xCu) = edx;
	edx = MEM32(eax + 0x10u);
	MEM32(frame + 0x10u) = ecx;
	ecx = MEM32(eax + 0x14u);
	MEM32(frame + 0x14u) = edx;
	edx = MEM32(eax + 0x18u);
	MEM32(frame + 0x18u) = ecx;
	ecx = MEM32(eax + 0x1Cu);
	MEM32(frame + 0x1Cu) = edx;
	edx = MEM32(eax + 0x20u);
	eax = position;
	MEM32(frame + 0x20u) = ecx;
	ecx = MEM32(eax);
	MEM32(frame + 0x24u) = edx;
	edx = MEM32(eax + 4u);
	eax = MEM32(eax + 8u);
	MEM32(frame + 0x28u) = ecx;
	MEM32(frame + 0x2Cu) = edx;
	edx = sphere;
	MEM32(frame + 0x30u) = eax;
	flagged_only_2 = flagged_only;
	MEM32(frame + 0x34u) = box;
	MEM32(frame) = edx;
	edx = vcLightQuadtree;
	inside = 0u;
	MEM32(frame + 0x38u) = 0u;
	MEM32(frame + 0x44u) = 0u;
	query = frame;
	node = MEM32(edx + 4u);
	SceneGraphCollectObjects(node, query, inside, flagged_only_2);
	eax = count;
	if (eax != 0u)
		MEM32(eax) = MEM32(frame + 0x38u);
	eax = second_count;
	if (eax != 0u)
		MEM32(eax) = MEM32(frame + 0x44u);
	g_esp = g_esp + 0x60u;
	return eax;
}

/* Walks the light list (arg5..arg6), accumulating each light's contribution from its position (+0x30),
   radius (+0x18) and flag byte (+0x24) against the position (arg0) and normal (arg1), clamps the result,
   transforms it by the base color (arg2) and scale (arg3), and returns a packed RGBA color built with
   the alpha (arg4). */
uint32_t LightListComputeColor(uint32_t position, uint32_t normal, uint32_t ambient, uint32_t scale, uint32_t alpha, uint32_t lights, uint32_t lights_end)
{
	uint8_t eax = 0;
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack_1FFFEC = 0, stack_1FFFF0 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	stack_1FFFEC = lights;
	edx = lights_end;
	edi = lights;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	MEM32(frame + 0x14u) = 0u;
	if (edi != edx)
	{
		do
		{
			esi = MEM32(edi);
			eax = (uint8_t)MEM32(esi + 0x24u);
			MEM32(frame + 0x18u) = esi;
			if ((eax & 4u) == 0u)
			{
				if ((eax & 8u) != 0u)
				{
					ebx = normal;
					ecx = esi + 0x30u;
					MEMF(frame + 0x1Cu) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = FLOAT_AT(frame + 0x1Cu);
					stack_1FFFEC = float_to_bits((float)-f0);
				}
				if (x87_float(stack_1FFFEC) > 0.0f)
				{
					MEM32(frame + 0x28u) = frame + 0xCu;
					ebx = MEM32(frame + 0x18u);
					ecx = MEM32(frame + 0x28u);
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
				MEM32(frame + 0x28u) = esi + 0x30u;
				ebx = position;
				ecx = MEM32(frame + 0x28u);
				eax_2 = frame;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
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
					MEMF(frame + 0x24u) = (float)f0;
				}
				else
					MEMF(frame + 0x24u) = (float)f0;
				if ((MEM8(esi + 0x24u) & 0x10u) != 0u || !(FLOAT_AT(frame + 0x24u) > FLOAT_AT(esi + 0x18u)))
				{
					ebx = normal;
					ecx = frame;
					MEMF(frame + 0x20u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = FLOAT_AT(frame + 0x20u);
					stack_1FFFEC = float_to_bits((float)-f0);
					if (x87_float(stack_1FFFEC) > 0.0f)
					{
						MEM32(frame + 0x28u) = frame + 0xCu;
						ebx = MEM32(frame + 0x18u);
						ecx = MEM32(frame + 0x28u);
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
		} while (edi != edx);
		if (!(FLOAT_AT(frame + 0xCu) < 0.0f))
		{
			if (FLOAT_AT(frame + 0xCu) > 1.0)
				MEM32(frame + 0xCu) = 0x3F800000u;
		}
		else
			MEM32(frame + 0xCu) = 0u;
		if (!(FLOAT_AT(frame + 0x10u) < 0.0f))
		{
			if (FLOAT_AT(frame + 0x10u) > 1.0)
				MEM32(frame + 0x10u) = 0x3F800000u;
		}
		else
			MEM32(frame + 0x10u) = 0u;
		if (!(FLOAT_AT(frame + 0x14u) < 0.0f))
		{
			if (FLOAT_AT(frame + 0x14u) > 1.0)
				MEM32(frame + 0x14u) = 0x3F800000u;
		}
		else
			MEM32(frame + 0x14u) = 0u;
	}
	ebx = frame + 0xCu;
	ecx = scale;
	edx = ambient;
	eax_2 = frame + 0xCu;
	t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + FLOAT_AT(edx + 4u));
	t7 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + FLOAT_AT(edx + 8u));
	MEMF(eax_2) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + FLOAT_AT(edx));
	MEMF(eax_2 + 8u) = (float)t7;
	MEMF(eax_2 + 4u) = (float)t6;
	if (!(FLOAT_AT(frame + 0xCu) < 0.0f))
	{
		if (FLOAT_AT(frame + 0xCu) > 1.0)
			MEM32(frame + 0xCu) = 0x3F800000u;
	}
	else
		MEM32(frame + 0xCu) = 0u;
	if (!(FLOAT_AT(frame + 0x10u) < 0.0f))
	{
		if (FLOAT_AT(frame + 0x10u) > 1.0)
			MEM32(frame + 0x10u) = 0x3F800000u;
	}
	else
		MEM32(frame + 0x10u) = 0u;
	if (!(FLOAT_AT(frame + 0x14u) < 0.0f))
	{
		if (FLOAT_AT(frame + 0x14u) > 1.0)
			MEM32(frame + 0x14u) = 0x3F800000u;
	}
	else
		MEM32(frame + 0x14u) = 0u;
	stack_1FFFF0 = x87_fist((float)x87_round(FLOAT_AT(frame + 0xCu) * 255.0), 0x20u);
	MEM32(frame + 0x18u) = x87_fist((float)x87_round(FLOAT_AT(frame + 0x10u) * 255.0), 0x20u);
	MEM32(frame + 0x1Cu) = x87_fist((float)x87_round(FLOAT_AT(frame + 0x14u) * 255.0), 0x20u);
	eax_2 = (((((x87_fist((float)x87_round(x87_float(alpha) * 255.0), 0x20u) << 8) + stack_1FFFF0) << 8) + MEM32(frame + 0x18u)) << 8) + MEM32(frame + 0x1Cu);
	g_esp = g_esp + 0x30u;
	return eax_2;
}

/* For each object handle in the array, resolves it through vcClassByType, drops the entry with
   vcObjectRelease when the object has no +0x28 field or SphereIntersectClassify returns zero, compacts
   the survivors and zero-fills the tail, returning the surviving count in eax. */
uint32_t ObjectArrayFilterValidObjects(uint32_t count, uint32_t handles, uint32_t sphere)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, sphere_a = 0, sphere_b = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	ebp = count;
	ebx = 0u;
	esi = 0u;
	edi = handles;
	if ((int32_t)ebp > 0)
	{
		do
		{
			eax = MEM32(edi + esi * 4u);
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
				MEM32(frame + 0xCu) = MEM32(eax + 0x18u);
				MEM32(frame) = MEM32(eax + 0xCu);
				MEM32(frame + 4u) = MEM32(eax + 0x10u);
				sphere_b = sphere;
				sphere_a = frame;
				MEM32(frame + 8u) = MEM32(eax + 0x14u);
				eax = SphereIntersectClassify(sphere_a, sphere_b);
				if (eax == 0u)
				{
					stack = MEM32(edi + esi * 4u);
					handle = stack;
					x86_call(vcObjectRelease_entry, 0x0012910Au, 1, handle);
					ignored = g_eax;
					ignored_2 = g_ecx;
					ignored_3 = g_edx;
				}
				else
				{
					MEM32(edi + ebx * 4u) = MEM32(edi + esi * 4u);
					ebx++;
				}
			}
			else
			{
				stack = MEM32(edi + esi * 4u);
				handle = stack;
				x86_call(vcObjectRelease_entry, 0x0012910Au, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
			}
			esi++;
		} while ((int32_t)esi < (int32_t)ebp);
	}
	if ((int32_t)ebx < (int32_t)ebp)
		x86_rep_stos32(edi + ebx * 4u, 0u, ebp - ebx);
	eax = ebx;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The load callback of vcLight: reads its record by the version (two triples, its words and its flags at
   +0x24), then, by its flag 8, puts it in the lights' quadtree or moves its entry there
   (QuadtreeObjectInsert, QuadtreeObjectMove). Hands back 1. */
uint32_t vcLight_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	uint32_t buffer = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, position = 0, radius = 0, to = 0;
	uint32_t saved_eax_2 = 0, saved_eax = 0, saved_handle = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	saved_handle = handle;
	ebp = version;
	edi = file;
	if (ebp >= 2u)
	{
		esi = object;
		buffer = esi;
		file_2 = edi;
		count = 1u;
		FileReadTriples(file_2, buffer, count, &ignored, &ignored_2);
	}
	else
	{
		buffer = frame + 4u;
		file_2 = edi;
		count = 1u;
		FileReadQuads(file_2, buffer, count);
		esi = object;
		ecx = MEM32(frame + 8u);
		MEMF(esi) = (float)FLOAT_AT(frame + 4u);
		edx = MEM32(frame + 0xCu);
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
	}
	eax = esi + 0xCu;
	count = 1u;
	buffer = eax;
	file_2 = edi;
	saved_eax = eax;
	FileReadTriples(file_2, buffer, count, &ignored, &ignored_2);
	eax = esi + 0x18u;
	to = eax;
	file_2 = edi;
	saved_eax_2 = eax;
	x86_call(vcFileReadU32_entry, 0x00129197u, 2, file_2, to);
	ignored_2 = g_edx;
	if (ebp < 3u)
	{
		to = frame;
		file_2 = edi;
		x86_call(vcFileReadU32_entry, 0x001291AAu, 2, file_2, to);
		ignored_2 = g_edx;
	}
	to = esi + 0x1Cu;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001291B7u, 2, file_2, to);
	ignored_2 = g_edx;
	to = esi + 0x20u;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001291C1u, 2, file_2, to);
	ignored_2 = g_edx;
	ebx = esi + 0x24u;
	to = ebx;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001291CBu, 2, file_2, to);
	ignored_2 = g_edx;
	to = esi + 0x28u;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001291D5u, 2, file_2, to);
	ignored_2 = g_edx;
	to = esi + 0x2Cu;
	file_2 = edi;
	x86_call(vcFileReadU32_entry, 0x001291DFu, 2, file_2, to);
	ignored_2 = g_edx;
	if (ebp < 2u)
	{
		to = frame;
		file_2 = edi;
		x86_call(vcFileReadU32_entry, 0x001291F2u, 2, file_2, to);
		ignored_2 = g_edx;
	}
	ebx = MEM32(ebx);
	if (ebx == 8u)
		MEM32(saved_eax_2) = 0x48F42400u;
	if ((ebx & 8u) == 0u)
	{
		radius = 0xBF800000u;
		position = saved_eax;
		handle = saved_handle;
		QuadtreeObjectMove(handle, position, radius);
		eax = 1u;
		g_esp = g_esp + 0x14u;
		return eax;
	}
	position = 0u;
	handle = saved_handle;
	QuadtreeObjectInsert(handle, position);
	eax = 1u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Registers the vcLight class (class 3, version 3) with its callbacks and makes the quadtree the lights
   go in (0x240C0C, over a square of 500000). */
void vcLight_Register(void)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, capacity = 0, desc = 0, eax = 0, ecx = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	edx = MEM32(VcLightText_VA + 0x4u);
	x86_rep_stos32(frame + 0x10u, 0u, 0x17u);
	ecx = MEM32(VcLightText_VA);
	MEM32(frame + 0x40u) = 0u;
	MEM32(frame + 0x10u) = 3u;
	MEM32(frame + 0x38u) = 3u;
	capacity = 0x10u;
	desc = frame + 0x10u;
	MEM32(frame + 0x4Cu) = 0x13FDD0u;
	MEM32(frame + 0x64u) = 0x128040u;
	MEM32(frame + 0x44u) = 0x127FD0u;
	MEM32(frame + 0x5Cu) = 0x128500u;
	MEM32(frame + 0x48u) = 0x128020u;
	MEM32(frame + 0x50u) = 0x129130u;
	MEM32(frame + 0x14u) = ecx;
	MEM32(frame + 0x18u) = edx;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x001292C2u, 2, desc, capacity);
	edx = g_edx;
	arg2 = 0x10u;
	ecx = frame;
	arg1 = ecx;
	arg0 = 5u;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0x48F42400u;
	vcQuadtreeCreate(ecx, arg0, arg1, arg2, &eax, &edx);
	vcLightQuadtree = eax;
	g_esp = g_esp + 0x6Cu;
}

/* Accumulates the RGB contribution of every entry in the [ecx,edx) list whose flags at +0x24 mark it as
   a light (directional lights scaled by the entry's direction and distance-attenuated lights compared
   against the radius at +0x18), then clamps each channel to 0..1, scales by 255 and packs them into a
   0xRRGGBBAA color returned in eax. */
uint32_t LightListComputePackedColor(uint32_t base_color, uint32_t ecx, uint32_t edx, uint32_t position, uint32_t normal)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edi = 0, esi = 0, frame = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	edi = ecx;
	MEM32(frame + 0xCu) = MEM32(base_color);
	ecx_2 = MEM32(base_color + 4u);
	eax = MEM32(base_color + 8u);
	MEM32(frame + 0x10u) = ecx_2;
	MEM32(frame + 0x14u) = eax;
	if (edi != edx)
	{
		do
		{
			esi = MEM32(edi);
			eax_2 = (uint8_t)MEM32(esi + 0x24u);
			MEM32(frame + 0x18u) = esi;
			if ((eax_2 & 4u) == 0u)
			{
				if ((eax_2 & 8u) != 0u)
				{
					MEM32(frame + 0x28u) = esi + 0x30u;
					ebx = normal;
					ecx_2 = MEM32(frame + 0x28u);
					t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
					MEMF(frame + 0x1Cu) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2))));
					f0 = FLOAT_AT(frame + 0x1Cu);
					MEMF(frame + 0x30u) = (float)-f0;
				}
				if (FLOAT_AT(frame + 0x30u) > 0.0f)
				{
					MEM32(frame + 0x2Cu) = frame + 0xCu;
					MEM32(frame + 0x28u) = frame + 0xCu;
					ebx = MEM32(frame + 0x18u);
					ecx_2 = MEM32(frame + 0x2Cu);
					eax = MEM32(frame + 0x28u);
					t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x30u));
					t3 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x30u)) + FLOAT_AT(ecx_2));
					t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x30u)) + FLOAT_AT(ecx_2 + 4u));
					MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx_2 + 8u));
					MEMF(eax) = (float)t3;
					MEMF(eax + 4u) = (float)t4;
				}
			}
			else
			{
				MEM32(frame + 0x28u) = esi + 0x30u;
				MEM32(frame + 0x2Cu) = frame;
				ebx = position;
				ecx_2 = MEM32(frame + 0x28u);
				eax = MEM32(frame + 0x2Cu);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx_2 + 4u));
				t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx_2 + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx_2));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				MEM32(frame + 0x28u) = frame;
				ebx = MEM32(frame + 0x28u);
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
					MEMF(frame + 0x24u) = (float)f0;
				}
				else
					MEMF(frame + 0x24u) = (float)f0;
				if ((MEM8(esi + 0x24u) & 0x10u) != 0u || !(FLOAT_AT(frame + 0x24u) > FLOAT_AT(esi + 0x18u)))
				{
					MEM32(frame + 0x28u) = frame;
					ebx = normal;
					ecx_2 = MEM32(frame + 0x28u);
					t10 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
					MEMF(frame + 0x20u) = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2))));
					f0 = FLOAT_AT(frame + 0x20u);
					MEMF(frame + 0x30u) = (float)-f0;
					if (FLOAT_AT(frame + 0x30u) > 0.0f)
					{
						MEM32(frame + 0x2Cu) = frame + 0xCu;
						MEM32(frame + 0x28u) = frame + 0xCu;
						ebx = MEM32(frame + 0x18u);
						ecx_2 = MEM32(frame + 0x2Cu);
						eax = MEM32(frame + 0x28u);
						t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x30u));
						t3 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x30u)) + FLOAT_AT(ecx_2));
						t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x30u)) + FLOAT_AT(ecx_2 + 4u));
						MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx_2 + 8u));
						MEMF(eax) = (float)t3;
						MEMF(eax + 4u) = (float)t4;
					}
				}
			}
			edi += 4u;
		} while (edi != edx);
	}
	if (!(FLOAT_AT(frame + 0xCu) < 0.0f))
	{
		if (FLOAT_AT(frame + 0xCu) > 1.0)
			MEM32(frame + 0xCu) = 0x3F800000u;
	}
	else
		MEM32(frame + 0xCu) = 0u;
	if (!(FLOAT_AT(frame + 0x10u) < 0.0f))
	{
		if (FLOAT_AT(frame + 0x10u) > 1.0)
			MEM32(frame + 0x10u) = 0x3F800000u;
	}
	else
		MEM32(frame + 0x10u) = 0u;
	if (!(FLOAT_AT(frame + 0x14u) < 0.0f))
	{
		if (FLOAT_AT(frame + 0x14u) > 1.0)
			MEM32(frame + 0x14u) = 0x3F800000u;
	}
	else
		MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x18u) = 0x437F0000u;
	MEM32(frame + 0x1Cu) = x87_fist(FLOAT_AT(frame + 0x18u), 0x20u);
	MEMF(frame + 0x18u) = (float)x87_round(FLOAT_AT(frame + 0xCu) * 255.0);
	MEM32(frame + 0x20u) = x87_fist(FLOAT_AT(frame + 0x18u), 0x20u);
	MEMF(frame + 0x18u) = (float)x87_round(FLOAT_AT(frame + 0x10u) * 255.0);
	MEM32(frame + 0x24u) = x87_fist(FLOAT_AT(frame + 0x18u), 0x20u);
	MEMF(frame + 0x18u) = (float)x87_round(FLOAT_AT(frame + 0x14u) * 255.0);
	MEM32(frame + 0x28u) = x87_fist(FLOAT_AT(frame + 0x18u), 0x20u);
	base_color = (((((MEM32(frame + 0x1Cu) << 8) + MEM32(frame + 0x20u)) << 8) + MEM32(frame + 0x24u)) << 8) + MEM32(frame + 0x28u);
	g_esp = g_esp + 0x38u;
	return base_color;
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
	uint32_t arg1 = 0, eax = 0, ecx = 0, edx_2 = 0, frame = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	x86_rep_stos32(frame, 0u, 0x1Au);
	ecx = MEM32(edx + 0x4u);
	MEM32(frame + 4u) = MEM32(edx);
	MEM32(frame + 0xCu) = MEM32(edx + 0x8u);
	t1 = MEM8(vcLight_flags_VA(edx)) & 4u;
	MEM32(frame + 8u) = ecx;
	MEM32(frame + 0x10u) = 0x3F800000u;
	MEM32(frame + 0x30u) = 0x3F800000u;
	MEM32(frame + 0x20u) = 0x3F800000u;
	MEM32(frame + 0x54u) = 0x3F800000u;
	MEM32(frame + 0x58u) = 0u;
	if (t1 == 0u)
	{
		eax = MEM32(edx + 0xCu);
		ecx = MEM32(edx + 0x10u);
		edx_2 = MEM32(edx + 0x14u);
		MEM32(frame + 0x40u) = eax;
		MEM32(frame + 0x44u) = ecx;
		arg1 = frame;
		MEM32(frame) = 3u;
		MEM32(frame + 0x48u) = edx_2;
		g_edx = edx_2;
		x86_call(D3DDevice_SetLight, 0x0013D317u, 2, light_index, arg1);
		g_esp = g_esp + 0x68u;
		return;
	}
	eax = MEM32(edx + 0x10u);
	MEM32(frame + 0x34u) = MEM32(edx + 0xCu);
	ecx = MEM32(edx + 0x14u);
	edx_2 = MEM32(edx + 0x18u);
	MEM32(frame + 0x38u) = eax;
	MEM32(frame + 0x3Cu) = ecx;
	arg1 = frame;
	MEM32(frame) = 1u;
	MEM32(frame + 0x4Cu) = edx_2;
	g_edx = edx_2;
	x86_call(D3DDevice_SetLight, 0x0013D2E7u, 2, light_index, arg1);
	g_esp = g_esp + 0x68u;
}

/* Takes two lists of light handles (two of the arguments) and the count they both hold (the third):
   gathers the lights they name, gives each one not yet in the eight light slots (LightHandles) a free
   slot with LightSetFromObject (resolving its handle through vcClassByType and the object cache), and
   enables the slots the lists use and disables the others with D3DDevice_LightEnable. Sets render state
   102 to 1 when any light is on and to 0 when none is or the count is 0. */
void LightEnableFromObjectLists(uint32_t lights, uint32_t more_lights, uint32_t count)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, enable = 0, esi = 0, frame = 0, light_index = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	eax = count;
	esi = 0u;
	MEM32(frame) = 0u;
	MEM32(frame + 4u) = 0u;
	MEM32(frame + 8u) = 0u;
	MEM32(frame + 0xCu) = 0u;
	MEM32(frame + 0x10u) = 0u;
	MEM32(frame + 0x14u) = 0u;
	MEM32(frame + 0x18u) = 0u;
	MEM32(frame + 0x1Cu) = 0u;
	stack = 0u;
	if (eax == 0u)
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
		if ((int32_t)esi < (int32_t)eax)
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
						MEM32(frame + eax * 4u) = 1u;
						break;
					}
					eax++;
				} while ((int32_t)eax < 8);
				edx += 4u;
				esi++;
			} while ((int32_t)esi < (int32_t)count);
		}
	}
	ebp = more_lights;
	if (ebp != 0u)
	{
		esi = 0u;
		edx = ebp;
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
						MEM32(frame + eax * 4u) = 1u;
						break;
					}
					eax++;
				} while ((int32_t)eax < 8);
				edx += 4u;
				esi++;
			} while ((int32_t)esi < (int32_t)count);
		}
	}
	if (ebx != 0u)
	{
		edi = 0u;
		if ((int32_t)count > 0)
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
						if (MEM32(frame + esi * 4u) != 0u)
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
						MEM32(frame + esi * 4u) = 1u;
						LightHandles(esi) = edx;
						break;
					}
					break;
				}
				ebx += 4u;
				edi++;
			} while ((int32_t)edi < (int32_t)count);
		}
	}
	if (ebp != 0u)
	{
		ebx = 0u;
		edi = ebp;
		if ((int32_t)count > 0)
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
						if (MEM32(frame + esi * 4u) != 0u)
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
						MEM32(frame + esi * 4u) = 1u;
						LightHandles(esi) = edx;
						break;
					}
					break;
				}
				edi += 4u;
				ebx++;
			} while ((int32_t)ebx < (int32_t)count);
		}
	}
	esi = 0u;
	edi = 0u;
	do
	{
		if ((int32_t)count <= (int32_t)edi)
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
			t1 = MEM32(frame + esi * 4u);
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
