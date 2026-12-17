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
	uint32_t vc_light = 0;

	g_edx = edx;
	x86_call(crt_malloc, 0x00127FD7u, 1, 0x40u);
	vc_light = g_eax;
	vcLight_colour(vc_light)[0] = 0.5;
	vcLight_colour(vc_light)[1] = 0.5;
	vcLight_colour(vc_light)[2] = 0.5;
	Vector3_x(vcLight_position_VA(vc_light)) = 0.0f;
	Vector3_y(vcLight_position_VA(vc_light)) = 0.0f;
	Vector3_z(vcLight_position_VA(vc_light)) = 0.0f;
	vcLight_radius(vc_light) = 0.0f;
	MEM32(vc_light + 0x1Cu) = 0x3F800000u;
	MEM32(vc_light + 0x20u) = 0u;
	vcLight_flags(vc_light) = 4u;
	vcLight_enabled(vc_light) = 1u;
	vcLight_list_flags(vc_light) = 0u;
	Vector3_x(vcLight_local_vector_VA(vc_light)) = 0.0f;
	Vector3_y(vcLight_local_vector_VA(vc_light)) = 0.0f;
	Vector3_z(vcLight_local_vector_VA(vc_light)) = 0.0f;
	vcLight_quadtree_entry(vc_light) = 0u;
	return vc_light;
}

/* The destroy callback of vcLight: takes its entry (+0x3C) out of the lights' quadtree and frees it. */
uint32_t vcLight_Destroy(uint32_t edx, uint32_t object)
{
	uint32_t ignored = 0, result = 0, vc_light = 0;

	vc_light = object;
	vcQuadtreeRemove(vcLightQuadtree, vcLight_quadtree_entry(vc_light), &ignored, &edx);
	g_edx = edx;
	x86_call(crt_free, 0x0012803Bu, 1, vc_light);
	result = g_eax;
	return result;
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
	uint32_t vc_light = 0, vc_light_handle = 0;

	vc_light_handle = handle;
	if (vc_light_handle != vcObjectCacheHandle)
	{
		if (vc_light_handle == 0u || (vc_light_handle & ~0xFFFFFFu) != 0u)
			vc_light = 0u;
		else
		{
			vcObjectCacheHandle = vc_light_handle;
			vc_light = MEM32((vc_light_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_light_handle >> 16)));
			vcObjectCacheData = vc_light;
		}
	}
	else
		vc_light = vcObjectCacheData;
	x86_rep_movs32(vc_light, source, 0x10u);
	vcLight_quadtree_entry(vc_light) = 0u;
	return vc_light;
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
	uint32_t frame = 0, ignored = 0, quadtree_entry = 0, vc_class = 0, vc_instance = 0, vc_light = 0, vc_light_handle = 0, vc_quadtree_entry = 0, vector3 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (QuadtreeObjectInsert_Locals *)XBOX_PTR(frame);
	vc_instance = vcObjectCacheHandle;
	vc_light_handle = handle;
	if (vc_light_handle != vc_instance)
	{
		if (vc_light_handle == 0u || (vc_light_handle & ~0xFFFFFFu) != 0u)
			vc_light = 0u;
		else
		{
			vc_class = vcClassByType(vc_light_handle >> 16);
			vcObjectCacheHandle = vc_light_handle;
			vc_instance = vcClass_instances(vc_class);
			vc_light = MEM32((vc_light_handle & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = vc_light;
		}
	}
	else
		vc_light = vcObjectCacheData;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if ((((uint8_t)vcLight_list_flags(vc_light)) & 1u) != 0u)
	{
		g_esp = g_esp + 0xCu;
		return vc_instance;
	}
	vector3 = position;
	if (vector3 != 0u)
	{
		Vector3_x(vcLight_position_VA(vc_light)) = Vector3_x(vector3);
		Vector3_y(vcLight_position_VA(vc_light)) = Vector3_y(vector3);
		Vector3_z(vcLight_position_VA(vc_light)) = Vector3_z(vector3);
	}
	quadtree_entry = vcLight_quadtree_entry(vc_light);
	vcLight_radius(vc_light) = 5e+05;
	if (quadtree_entry == 0u)
	{
		vcQuadtreeInsert(vcLightQuadtree, frame, 0x48F42400u, vc_light_handle, &vc_quadtree_entry, &ignored);
		vcLight_quadtree_entry(vc_light) = vc_quadtree_entry;
	}
	vc_instance = SceneBoundsTreeGiveLight(vc_light_handle);
	g_esp = g_esp + 0xCu;
	return vc_instance;
}

/* Moves the object in the quadtree with vcQuadtreeMove, or inserts it with vcQuadtreeInsert when it has
   no node, using the given position and radius, storing them on the object and calling
   SceneBoundsTreeGiveLight. */
uint32_t QuadtreeObjectMove(uint32_t handle, uint32_t position, uint32_t radius)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, light = 0, new_position = 0, vc_class = 0, vc_light_handle = 0, vc_quadtree_entry = 0;
	uint32_t radius_3 = 0;

	radius_3 = radius;
	vc_light_handle = handle;
	if (vc_light_handle != vcObjectCacheHandle)
	{
		if (vc_light_handle == 0u || (vc_light_handle & ~0xFFFFFFu) != 0u)
			light = 0u;
		else
		{
			vc_class = vcClassByType(vc_light_handle >> 16);
			vcObjectCacheHandle = vc_light_handle;
			light = MEM32((vc_light_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = light;
		}
	}
	else
		light = vcObjectCacheData;
	eax = vcLight_enabled(light);
	if (eax == 0u)
		return eax;
	new_position = position;
	if (new_position == 0u)
		new_position = light + 0xCu;
	if (x87_float(radius) < 0.0f)
		radius_3 = vcLight_radius_BITS(light);
	if (vcLight_quadtree_entry(light) != 0u)
	{
		if ((((uint8_t)vcLight_list_flags(light)) & 1u) == 0u)
			SceneBoundsTreeGiveLight(vc_light_handle);
		vcQuadtreeMove(vcLightQuadtree, vcLight_quadtree_entry(light), new_position, radius_3, &ignored_2, &ignored);
		Vector3_x(vcLight_position_VA(light)) = Vector3_x(new_position);
		Vector3_y(vcLight_position_VA(light)) = Vector3_y(new_position);
		Vector3_z(vcLight_position_VA(light)) = Vector3_z(new_position);
		vcLight_radius_BITS(light) = radius_3;
		eax = SceneBoundsTreeGiveLight(vc_light_handle);
		return eax;
	}
	vcQuadtreeInsert(vcLightQuadtree, new_position, radius_3, vc_light_handle, &vc_quadtree_entry, &ignored);
	vcLight_quadtree_entry(light) = vc_quadtree_entry;
	Vector3_x(vcLight_position_VA(light)) = Vector3_x(new_position);
	Vector3_y(vcLight_position_VA(light)) = Vector3_y(new_position);
	Vector3_z(vcLight_position_VA(light)) = Vector3_z(new_position);
	vcLight_radius_BITS(light) = radius_3;
	return SceneBoundsTreeGiveLight(vc_light_handle);
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
} QuadtreeObjectSetEnabled_Locals;

/* Removes the object from the quadtree with vcQuadtreeRemove and clears its node when the flag argument
   is 0, otherwise inserts or moves it with vcQuadtreeInsert/vcQuadtreeMove, and stores the flag at
   offset 0x28. */
void QuadtreeObjectSetEnabled(uint32_t handle, uint32_t enabled)
{
	QuadtreeObjectSetEnabled_Locals *local = NULL;
	uint32_t centre = 0, enabled_2 = 0, entry = 0, frame = 0, ignored = 0, ignored_2 = 0, light = 0, light_radius = 0, vc_class = 0, vc_light_handle = 0, vc_quadtree = 0, vc_quadtree_entry = 0;
	uint32_t radius = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (QuadtreeObjectSetEnabled_Locals *)XBOX_PTR(frame);
	vc_light_handle = handle;
	if (vc_light_handle != vcObjectCacheHandle)
	{
		if (vc_light_handle == 0u || (vc_light_handle & ~0xFFFFFFu) != 0u)
			light = 0u;
		else
		{
			vc_class = vcClassByType(vc_light_handle >> 16);
			vcObjectCacheHandle = vc_light_handle;
			light = MEM32((vc_light_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = light;
		}
	}
	else
		light = vcObjectCacheData;
	if ((((uint8_t)vcLight_flags(light)) & 4u) == 0u)
	{
		radius = 0x48F42400u;
		local->at_0[0].u = 0u;
		local->at_0[1].u = 0u;
		local->at_0[2].u = 0u;
	}
	else
	{
		light_radius = vcLight_radius_BITS(light);
		local->at_0[0].f = Vector3_x(vcLight_position_VA(light));
		radius = light_radius;
		local->at_0[1].f = Vector3_y(vcLight_position_VA(light));
		local->at_0[2].f = Vector3_z(vcLight_position_VA(light));
	}
	enabled_2 = enabled;
	if (enabled_2 == 0u)
	{
		entry = vcLight_quadtree_entry(light);
		if (entry != 0u)
		{
			vcQuadtreeRemove(vcLightQuadtree, entry, &ignored_2, &ignored);
			vcLight_quadtree_entry(light) = 0u;
		}
		vcLight_enabled(light) = enabled_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	vc_quadtree = vcLightQuadtree;
	t1 = vcLight_quadtree_entry(light);
	centre = frame;
	if (t1 == 0u)
	{
		vcQuadtreeMove(vc_quadtree, 0u, centre, radius, &ignored_2, &ignored);
		vcLight_enabled(light) = enabled_2;
		g_esp = g_esp + 0xCu;
		return;
	}
	vcQuadtreeInsert(vc_quadtree, centre, radius, vc_light_handle, &vc_quadtree_entry, &ignored);
	vcLight_enabled(light) = enabled_2;
	vcLight_quadtree_entry(light) = vc_quadtree_entry;
	g_esp = g_esp + 0xCu;
}

/* Resolves the object handle arg0 through vcClassByType's object cache and, if the object's flag byte
   allows, inserts it with vcQuadtreeInsert and then with SceneBoundsTreeGiveLight. */
void SceneObjectInsertIntoTrees(uint32_t handle)
{
	uint32_t ignored = 0, vc_class = 0, vc_light = 0, vc_light_handle = 0, vc_quadtree_entry = 0;

	vc_light_handle = handle;
	if (vc_light_handle != vcObjectCacheHandle)
	{
		if (vc_light_handle == 0u || (vc_light_handle & ~0xFFFFFFu) != 0u)
			vc_light = 0u;
		else
		{
			vc_class = vcClassByType(vc_light_handle >> 16);
			vcObjectCacheHandle = vc_light_handle;
			vc_light = MEM32((vc_light_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_light;
		}
	}
	else
		vc_light = vcObjectCacheData;
	if (vcLight_enabled(vc_light) == 0u || (((uint8_t)vcLight_list_flags(vc_light)) & 1u) != 0u)
		return;
	if (vcLight_quadtree_entry(vc_light) == 0u)
	{
		vcQuadtreeInsert(vcLightQuadtree, vc_light + 0xCu, vcLight_radius_BITS(vc_light), vc_light_handle, &vc_quadtree_entry, &ignored);
		vcLight_quadtree_entry(vc_light) = vc_quadtree_entry;
	}
	SceneBoundsTreeGiveLight(vc_light_handle);
}

/* Adds object edi to one of two lists on esi (chosen by the flags at object+0x2C), returning early if it
   is already present, otherwise computing a position from the object matrix at edx+0xC and the list
   matrix at esi+4 when the flag bits at edx+0x24 call for it (or calling
   Matrix3x3MultiplyVectorTransposed) and storing the vcObjectAddRef result in the list. */
void SceneObjectListAdd(uint32_t vc_light, uint32_t query, uint32_t light_handle)
{
	uint8_t light_flags = 0;
	uint32_t box_position = 0, box_rotation = 0, frame = 0, i = 0, ignored = 0, ignored_3 = 0, light_position = 0, listed_cursor = 0, local_vector = 0, object_handle = 0, offset = 0, offset_2 = 0;
	double y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	if ((((uint8_t)vcLight_list_flags(vc_light)) & 1u) == 0u)
	{
		i = 0u;
		if (LightQuery_present_count(query) > 0)
		{
			listed_cursor = LightQuery_present_handles(query);
			do
			{
				if (MEM32(listed_cursor) == light_handle)
				{
					g_esp = g_esp + 0xCu;
					return;
				}
				listed_cursor += 4u;
				i++;
			} while ((int32_t)i < LightQuery_present_count(query));
		}
		light_flags = (uint8_t)vcLight_flags(vc_light);
		if ((light_flags & 4u) == 0u)
		{
			if ((light_flags & 8u) != 0u)
				Matrix3x3MultiplyVectorTransposed(vc_light + 0x30u, query + 4u, vc_light + 0xCu, &ignored_3, &ignored);
			object_handle = vcObjectAddRef(light_handle);
			MEM32(LightQuery_handles(query) + LightQuery_count(query) * 4u) = object_handle;
			LightQuery_count(query)++;
			g_esp = g_esp + 0xCu;
			return;
		}
		light_position = vc_light + 0xCu;
		box_position = query + 0x28u;
		offset = frame;
		y = x87_round((double)Vector3_y(light_position) - (double)Vector3_y(box_position));
		t1 = x87_round((double)Vector3_z(light_position) - (double)Vector3_z(box_position));
		Vector3_x(offset) = (float)x87_round((double)Vector3_x(light_position) - (double)Vector3_x(box_position));
		Vector3_y(offset) = (float)y;
		Vector3_z(offset) = (float)t1;
		local_vector = vc_light + 0x30u;
		box_rotation = query + 4u;
		offset_2 = frame;
		y = x87_round(x87_round((double)Matrix3x3_zy(box_rotation) * (double)Vector3_z(offset_2)) + x87_round(x87_round((double)Matrix3x3_yy(box_rotation) * (double)Vector3_y(offset_2)) + x87_round((double)Matrix3x3_xy(box_rotation) * (double)Vector3_x(offset_2))));
		t2 = x87_round(x87_round((double)Matrix3x3_zz(box_rotation) * (double)Vector3_z(offset_2)) + x87_round(x87_round((double)Matrix3x3_yz(box_rotation) * (double)Vector3_y(offset_2)) + x87_round((double)Matrix3x3_xz(box_rotation) * (double)Vector3_x(offset_2))));
		Vector3_x(local_vector) = (float)x87_round(x87_round((double)Matrix3x3_zx(box_rotation) * (double)Vector3_z(offset_2)) + x87_round(x87_round((double)Matrix3x3_yx(box_rotation) * (double)Vector3_y(offset_2)) + x87_round((double)Matrix3x3_xx(box_rotation) * (double)Vector3_x(offset_2))));
		Vector3_y(local_vector) = (float)y;
		Vector3_z(local_vector) = (float)t2;
		object_handle = vcObjectAddRef(light_handle);
		MEM32(LightQuery_handles(query) + LightQuery_count(query) * 4u) = object_handle;
		LightQuery_count(query)++;
		g_esp = g_esp + 0xCu;
		return;
	}
	i = 0u;
	if (LightQuery_second_present_count(query) > 0)
	{
		listed_cursor = LightQuery_second_present_handles(query);
		do
		{
			if (MEM32(listed_cursor) == light_handle)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			listed_cursor += 4u;
			i++;
		} while ((int32_t)i < LightQuery_second_present_count(query));
	}
	object_handle = vcObjectAddRef(light_handle);
	MEM32(LightQuery_second_handles(query) + LightQuery_second_count(query) * 4u) = object_handle;
	LightQuery_second_count(query)++;
	g_esp = g_esp + 0xCu;
}

/* Recursively walks a node tree (child slots at +0xC, +0x10, +0x14, +0x18), resolving handles through
   vcObjectCacheHandle/vcObjectCacheData and calling SceneObjectListAdd to collect objects, stopping when
   the collected-list counts are equal, and using SphereOverlapTest,
   CollisionTransformSegmentToLocalSpace and SphereIntersectsBox to test nodes for inclusion. */
void SceneGraphCollectObjects(uint32_t node, uint32_t query, uint32_t inside, uint32_t flagged_only)
{
	uint32_t zero = 0;
	uint8_t list_flags = 0;
	uint32_t child = 0, current_node = 0, entry = 0, first_entry = 0, flagged_only_2 = 0, frame = 0, intersects = 0, light = 0, light_handle = 0, light_query = 0, node_inside = 0, object = 0, overlaps = 0, vc_light = 0, vc_object_cache_data = 0;
	uint32_t first_entry_2 = 0, inside_2 = 0, node_2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	node_2 = node;
	inside_2 = inside;
	light_query = query;
	node_inside = inside;
	current_node = node;
	if (node_inside == 0u)
	{
		overlaps = SphereOverlapTest(LightQuery_sphere(light_query), current_node + 0x1Cu);
		if (overlaps == 0u)
		{
			g_esp = g_esp + 0x10u;
			return;
		}
	}
	first_entry = vcQuadtreeNode_first_entry(current_node);
	first_entry_2 = first_entry;
	if (first_entry != 0u)
	{
		entry = first_entry;
		do
		{
			object = vcQuadtreeEntry_object(entry);
			if (object != vcObjectCacheHandle)
			{
				if (object == 0u || (object & ~0xFFFFFFu) != 0u)
					light = 0u;
				else
				{
					vcObjectCacheHandle = object;
					vc_object_cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
					vcObjectCacheData = vc_object_cache_data;
					light = vc_object_cache_data;
				}
			}
			else
				light = vcObjectCacheData;
			list_flags = (uint8_t)MEM32(light + 0x2Cu);
			if ((list_flags & 1u) == 0u)
			{
				if (flagged_only == 0u || (list_flags & 2u) != 0u)
				{
					zero = (uint32_t)LightQuery_count(light_query) - LightQuery_capacity(light_query) == 0u;
					if (zero == 0u)
					{
						if (inside_2 != 0u)
						{
							vc_light = light;
							light_handle = vcQuadtreeEntry_object(entry);
							SceneObjectListAdd(vc_light, light_query, light_handle);
						}
						else
						{
							overlaps = SphereOverlapTest(LightQuery_sphere(light_query), entry);
							if (overlaps != 0u)
							{
								CollisionTransformSegmentToLocalSpace(light_query + 4u, frame, entry, light_query + 0x28u);
								intersects = SphereIntersectsBox(frame, LightQuery_box(light_query));
								if (intersects != 0u)
								{
									vc_light = light;
									light_handle = vcQuadtreeEntry_object(entry);
									SceneObjectListAdd(vc_light, light_query, light_handle);
								}
							}
						}
					}
				}
			}
			else
			{
				zero = (uint32_t)LightQuery_second_count(light_query) - LightQuery_second_capacity(light_query) == 0u;
				if (zero == 0u)
				{
					if (inside_2 != 0u)
					{
						vc_light = light;
						light_handle = vcQuadtreeEntry_object(entry);
						SceneObjectListAdd(vc_light, light_query, light_handle);
					}
					else
					{
						overlaps = SphereOverlapTest(LightQuery_sphere(light_query), entry);
						if (overlaps != 0u)
						{
							CollisionTransformSegmentToLocalSpace(light_query + 4u, frame, entry, light_query + 0x28u);
							intersects = SphereIntersectsBox(frame, LightQuery_box(light_query));
							if (intersects != 0u)
							{
								vc_light = light;
								light_handle = vcQuadtreeEntry_object(entry);
								SceneObjectListAdd(vc_light, light_query, light_handle);
							}
						}
					}
				}
			}
			if ((uint32_t)LightQuery_second_count(light_query) == (uint32_t)LightQuery_second_capacity(light_query) && (uint32_t)LightQuery_count(light_query) == (uint32_t)LightQuery_capacity(light_query))
			{
				g_esp = g_esp + 0x10u;
				return;
			}
			entry = vcQuadtreeEntry_next(entry);
		} while (entry != first_entry_2);
		node_inside = inside_2;
		current_node = node_2;
	}
	child = vcQuadtreeNode_children(current_node)[0];
	if (child == 0u)
	{
		g_esp = g_esp + 0x10u;
		return;
	}
	flagged_only_2 = flagged_only;
	if (MEM32(child + 4u) != 0u)
		SceneGraphCollectObjects(child, light_query, node_inside, flagged_only_2);
	child = vcQuadtreeNode_children(current_node)[1];
	if (MEM32(child + 4u) != 0u)
		SceneGraphCollectObjects(child, light_query, node_inside, flagged_only_2);
	child = vcQuadtreeNode_children(current_node)[2];
	if (MEM32(child + 4u) != 0u)
		SceneGraphCollectObjects(child, light_query, node_inside, flagged_only_2);
	child = vcQuadtreeNode_children(current_node)[3];
	if (MEM32(child + 4u) != 0u)
		SceneGraphCollectObjects(child, light_query, node_inside, flagged_only_2);
	g_esp = g_esp + 0x10u;
}

typedef volatile struct
{
	uint32_t at_0;
	float element;
	float element_2;
	float element_3;
	float element_4;
	float element_5;
	float element_6;
	float element_7;
	float element_8;
	float element_9;
	float position_x;
	float position_y;
	float position_z;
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
	uint32_t count_2 = 0, frame = 0, matrix3x3 = 0, second_count_2 = 0, sphere_2 = 0, vc_quadtree = 0, vector3 = 0;
	float element = 0, element_2 = 0, position_x = 0, position_y = 0, position_z = 0;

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
	matrix3x3 = matrix;
	element = Matrix3x3_xx(matrix3x3);
	local->second_present_handles = second_present_handles;
	element_2 = Matrix3x3_xy(matrix3x3);
	local->element = element;
	element = Matrix3x3_xz(matrix3x3);
	local->element_2 = element_2;
	element_2 = Matrix3x3_yx(matrix3x3);
	local->element_3 = element;
	element = Matrix3x3_yy(matrix3x3);
	local->element_4 = element_2;
	element_2 = Matrix3x3_yz(matrix3x3);
	local->element_5 = element;
	element = Matrix3x3_zx(matrix3x3);
	local->element_6 = element_2;
	element_2 = Matrix3x3_zy(matrix3x3);
	local->element_7 = element;
	element = Matrix3x3_zz(matrix3x3);
	vector3 = position;
	local->element_8 = element_2;
	position_x = Vector3_x(vector3);
	local->element_9 = element;
	position_y = Vector3_y(vector3);
	position_z = Vector3_z(vector3);
	local->position_x = position_x;
	local->position_y = position_y;
	sphere_2 = sphere;
	local->position_z = position_z;
	local->box = box;
	local->at_0 = sphere_2;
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
	uint8_t light_flags = 0;
	uint32_t ambient_2 = 0, colour_sum = 0, colour_sum_2 = 0, colour_sum_3 = 0, frame = 0, light_colour = 0, light_cursor = 0, light_vector = 0, lights_end_2 = 0, normal_2 = 0, offset = 0, offset_2 = 0, offset_3 = 0, packed_colour = 0, position_2 = 0, scale_2 = 0, vc_light = 0;
	uint32_t stack_1FFFEC = 0, stack_1FFFF0 = 0;
	double f0 = 0, f1 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (LightListComputeColor_Locals *)XBOX_PTR(frame);
	stack_1FFFEC = lights;
	lights_end_2 = lights_end;
	light_cursor = lights;
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	if (light_cursor != lights_end_2)
	{
		do
		{
			vc_light = MEM32(light_cursor);
			light_flags = (uint8_t)vcLight_flags(vc_light);
			local->at_C[3] = vc_light;
			if ((light_flags & 4u) == 0u)
			{
				if ((light_flags & 8u) != 0u)
				{
					normal_2 = normal;
					light_vector = vc_light + 0x30u;
					local->at_1C.f = (float)x87_round(x87_round(FLOAT_AT(normal_2 + 8u) * (double)Vector3_z(light_vector)) + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * (double)Vector3_y(light_vector)) + x87_round(FLOAT_AT(normal_2) * (double)Vector3_x(light_vector))));
					f0 = x87_float(local->at_1C.u);
					stack_1FFFEC = float_to_bits((float)-f0);
				}
				if (x87_float(stack_1FFFEC) > 0.0f)
				{
					local->at_28 = frame + 0xCu;
					light_colour = local->at_C[3];
					colour_sum_2 = local->at_28;
					colour_sum_3 = frame + 0xCu;
					t1 = x87_round(x87_round((double)vcLight_colour(light_colour)[0] * x87_float(stack_1FFFEC)) + (double)ColorRGB_red(colour_sum_2));
					t2 = x87_round(x87_round((double)vcLight_colour(light_colour)[1] * x87_float(stack_1FFFEC)) + (double)ColorRGB_green(colour_sum_2));
					ColorRGB_blue(colour_sum_3) = (float)x87_round(x87_round((double)vcLight_colour(light_colour)[2] * x87_float(stack_1FFFEC)) + (double)ColorRGB_blue(colour_sum_2));
					ColorRGB_red(colour_sum_3) = (float)t1;
					ColorRGB_green(colour_sum_3) = (float)t2;
				}
			}
			else
			{
				local->at_28 = vc_light + 0x30u;
				position_2 = position;
				light_vector = local->at_28;
				offset_3 = frame;
				y = x87_round(FLOAT_AT(position_2 + 4u) - (double)Vector3_y(light_vector));
				t3 = x87_round(FLOAT_AT(position_2 + 8u) - (double)Vector3_z(light_vector));
				Vector3_x(offset_3) = (float)x87_round(FLOAT_AT(position_2) - (double)Vector3_x(light_vector));
				Vector3_y(offset_3) = (float)y;
				Vector3_z(offset_3) = (float)t3;
				offset = frame;
				f0 = x87_round(x87_round((double)Vector3_z(offset) * (double)Vector3_z(offset)) + x87_round(x87_round((double)Vector3_y(offset) * (double)Vector3_y(offset)) + x87_round((double)Vector3_x(offset) * (double)Vector3_x(offset))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t4 = x87_round((double)Vector3_y(offset) * f1);
					t5 = x87_round(f3 * (double)Vector3_x(offset));
					Vector3_z(offset) = (float)x87_round((double)Vector3_z(offset) * f3);
					Vector3_y(offset) = (float)t4;
					Vector3_x(offset) = (float)t5;
					local->at_20[1] = (float)f0;
				}
				else
					local->at_20[1] = (float)f0;
				if ((((uint8_t)vcLight_flags(vc_light)) & 0x10u) != 0u || !((double)local->at_20[1] > (double)vcLight_radius(vc_light)))
				{
					normal_2 = normal;
					offset_2 = frame;
					local->at_20[0] = (float)x87_round(x87_round(FLOAT_AT(normal_2 + 8u) * (double)Vector3_z(offset_2)) + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * (double)Vector3_y(offset_2)) + x87_round(FLOAT_AT(normal_2) * (double)Vector3_x(offset_2))));
					f0 = (double)local->at_20[0];
					stack_1FFFEC = float_to_bits((float)-f0);
					if (x87_float(stack_1FFFEC) > 0.0f)
					{
						local->at_28 = frame + 0xCu;
						light_colour = local->at_C[3];
						colour_sum_2 = local->at_28;
						colour_sum_3 = frame + 0xCu;
						t1 = x87_round(x87_round((double)vcLight_colour(light_colour)[0] * x87_float(stack_1FFFEC)) + (double)ColorRGB_red(colour_sum_2));
						t2 = x87_round(x87_round((double)vcLight_colour(light_colour)[1] * x87_float(stack_1FFFEC)) + (double)ColorRGB_green(colour_sum_2));
						ColorRGB_blue(colour_sum_3) = (float)x87_round(x87_round((double)vcLight_colour(light_colour)[2] * x87_float(stack_1FFFEC)) + (double)ColorRGB_blue(colour_sum_2));
						ColorRGB_red(colour_sum_3) = (float)t1;
						ColorRGB_green(colour_sum_3) = (float)t2;
					}
				}
			}
			light_cursor += 4u;
		} while (light_cursor != lights_end_2);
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
	colour_sum = frame + 0xCu;
	scale_2 = scale;
	ambient_2 = ambient;
	colour_sum_3 = frame + 0xCu;
	t6 = x87_round(x87_round((double)ColorRGB_green(colour_sum) * FLOAT_AT(scale_2 + 4u)) + FLOAT_AT(ambient_2 + 4u));
	t7 = x87_round(x87_round((double)ColorRGB_blue(colour_sum) * FLOAT_AT(scale_2 + 8u)) + FLOAT_AT(ambient_2 + 8u));
	ColorRGB_red(colour_sum_3) = (float)x87_round(x87_round((double)ColorRGB_red(colour_sum) * FLOAT_AT(scale_2)) + FLOAT_AT(ambient_2));
	ColorRGB_blue(colour_sum_3) = (float)t7;
	ColorRGB_green(colour_sum_3) = (float)t6;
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
	packed_colour = (((((x87_fist((float)x87_round(x87_float(alpha) * 255.0), 0x20u) << 8) + stack_1FFFF0) << 8) + local->at_C[3]) << 8) + local->at_1C.u;
	g_esp = g_esp + 0x30u;
	return packed_colour;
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
	uint32_t count_2 = 0, frame = 0, handles_2 = 0, i = 0, intersection = 0, kept_count = 0, light = 0, vc_object_cache_handle = 0;
	uint32_t handle_2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (ObjectArrayFilterValidObjects_Locals *)XBOX_PTR(frame);
	count_2 = count;
	kept_count = 0u;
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
					light = 0u;
				else
				{
					vcObjectCacheHandle = vc_object_cache_handle;
					light = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
					vcObjectCacheData = light;
				}
			}
			else
				light = vcObjectCacheData;
			if (MEM32(light + 0x28u) != 0u)
			{
				local->at_0[3] = MEM32(light + 0x18u);
				local->at_0[0] = MEM32(light + 0xCu);
				local->at_0[1] = MEM32(light + 0x10u);
				local->at_0[2] = MEM32(light + 0x14u);
				intersection = SphereIntersectClassify(frame, sphere);
				if (intersection == 0u)
				{
					handle_2 = MEM32(handles_2 + i * 4u);
					vcObjectRelease(handle_2);
				}
				else
				{
					MEM32(handles_2 + kept_count * 4u) = MEM32(handles_2 + i * 4u);
					kept_count++;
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
	if ((int32_t)kept_count < (int32_t)count_2)
		x86_rep_stos32(handles_2 + kept_count * 4u, 0u, count_2 - kept_count);
	g_esp = g_esp + 0x10u;
	return kept_count;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4[3];
} vcLight_Load_Locals;

/* The load callback of vcLight: reads its record by the version (two triples, its words and its flags at
   +0x24), then, by its flag 8, puts it in the lights' quadtree or moves its entry there
   (QuadtreeObjectInsert, QuadtreeObjectMove). Hands back 1. */
uint32_t vcLight_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object)
{
	vcLight_Load_Locals *local = NULL;
	uint32_t file_2 = 0, flags_field = 0, frame = 0, ignored = 0, ignored_2 = 0, light = 0, light_flags = 0, position_field = 0, radius_field = 0, version_2 = 0;
	uint32_t radius_field_2 = 0, position_field_2 = 0, handle_2 = 0;
	float colour_blue = 0, colour_green = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (vcLight_Load_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	version_2 = version;
	file_2 = file;
	if (version_2 >= 2u)
	{
		light = object;
		FileReadTriples(file_2, light, 1u, &ignored, &ignored_2);
	}
	else
	{
		FileReadQuads(file_2, frame + 4u, 1u);
		light = object;
		colour_green = local->at_4[1];
		vcLight_colour(light)[0] = (float)(double)local->at_4[0];
		colour_blue = local->at_4[2];
		vcLight_colour(light)[1] = colour_green;
		vcLight_colour(light)[2] = colour_blue;
	}
	position_field = light + 0xCu;
	position_field_2 = position_field;
	FileReadTriples(file_2, position_field, 1u, &ignored, &ignored_2);
	radius_field = light + 0x18u;
	radius_field_2 = radius_field;
	vcFileReadU32(file_2, radius_field);
	if (version_2 < 3u)
		vcFileReadU32(file_2, frame);
	vcFileReadU32(file_2, light + 0x1Cu);
	vcFileReadU32(file_2, light + 0x20u);
	flags_field = light + 0x24u;
	vcFileReadU32(file_2, flags_field);
	vcFileReadU32(file_2, light + 0x28u);
	vcFileReadU32(file_2, light + 0x2Cu);
	if (version_2 < 2u)
		vcFileReadU32(file_2, frame);
	light_flags = MEM32(flags_field);
	if (light_flags == 8u)
		MEM32(radius_field_2) = 0x48F42400u;
	if ((light_flags & 8u) == 0u)
	{
		QuadtreeObjectMove(handle_2, position_field_2, 0xBF800000u);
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
	uint32_t at_10;
	uint32_t name_head;
	uint32_t at_18;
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
	uint32_t bounds = 0, edx = 0, frame = 0, name_head = 0, vc_light_quadtree = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (vcLight_Register_Locals *)XBOX_PTR(frame);
	edx = MEM32(VcLightText_VA + 0x4u);
	x86_rep_stos32(frame + 0x10u, 0u, 0x17u);
	name_head = MEM32(VcLightText_VA);
	local->at_40[0] = 0u;
	local->at_10 = 3u;
	local->at_38 = 3u;
	local->at_40[3] = vcDefault_ReturnArg3_VA;
	local->at_64 = vcLight_GetSize_VA;
	local->at_40[1] = vcLight_Create_VA;
	local->at_5C = vcLight_Copy_VA;
	local->at_40[2] = vcLight_Destroy_VA;
	local->at_40[4] = vcLight_Load_VA;
	local->name_head = name_head;
	local->at_18 = edx;
	vcRegisterClass(frame + 0x10u, 0x10u);
	bounds = frame;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = 0x48F42400u;
	vcQuadtreeCreate(bounds, 5u, bounds, 0x10u, &vc_light_quadtree, &edx);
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
uint32_t LightListComputePackedColor(uint32_t base_color, uint32_t lights, uint32_t lights_end, uint32_t position, uint32_t normal)
{
	LightListComputePackedColor_Locals *local = NULL;
	uint8_t light_flags = 0;
	uint32_t base_blue = 0, base_green = 0, colour_sum = 0, colour_sum_2 = 0, frame = 0, light_colour = 0, light_cursor = 0, light_vector = 0, normal_2 = 0, offset = 0, offset_2 = 0, offset_3 = 0, position_2 = 0, vc_light = 0;
	double f0 = 0, f1 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (LightListComputePackedColor_Locals *)XBOX_PTR(frame);
	light_cursor = lights;
	local->at_C[0] = MEM32(base_color);
	base_green = MEM32(base_color + 4u);
	base_blue = MEM32(base_color + 8u);
	local->at_C[1] = base_green;
	local->at_C[2] = base_blue;
	if (light_cursor != lights_end)
	{
		do
		{
			vc_light = MEM32(light_cursor);
			light_flags = (uint8_t)vcLight_flags(vc_light);
			local->at_18[0].u = vc_light;
			if ((light_flags & 4u) == 0u)
			{
				if ((light_flags & 8u) != 0u)
				{
					local->at_28[0] = vc_light + 0x30u;
					normal_2 = normal;
					light_vector = local->at_28[0];
					t1 = x87_round(FLOAT_AT(normal_2 + 8u) * (double)Vector3_z(light_vector));
					local->at_18[1].f = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * (double)Vector3_y(light_vector)) + x87_round(FLOAT_AT(normal_2) * (double)Vector3_x(light_vector))));
					f0 = x87_float(local->at_18[1].u);
					local->at_30 = (float)-f0;
				}
				if ((double)local->at_30 > 0.0f)
				{
					local->at_28[1] = frame + 0xCu;
					local->at_28[0] = frame + 0xCu;
					light_colour = local->at_18[0].u;
					colour_sum = local->at_28[1];
					colour_sum_2 = local->at_28[0];
					t2 = x87_round((double)vcLight_colour(light_colour)[2] * (double)local->at_30);
					t3 = x87_round(x87_round((double)vcLight_colour(light_colour)[0] * (double)local->at_30) + (double)ColorRGB_red(colour_sum));
					t4 = x87_round(x87_round((double)vcLight_colour(light_colour)[1] * (double)local->at_30) + (double)ColorRGB_green(colour_sum));
					ColorRGB_blue(colour_sum_2) = (float)x87_round(t2 + (double)ColorRGB_blue(colour_sum));
					ColorRGB_red(colour_sum_2) = (float)t3;
					ColorRGB_green(colour_sum_2) = (float)t4;
				}
			}
			else
			{
				local->at_28[0] = vc_light + 0x30u;
				local->at_28[1] = frame;
				position_2 = position;
				light_vector = local->at_28[0];
				offset_2 = local->at_28[1];
				y = x87_round(FLOAT_AT(position_2 + 4u) - (double)Vector3_y(light_vector));
				t5 = x87_round(FLOAT_AT(position_2 + 8u) - (double)Vector3_z(light_vector));
				Vector3_x(offset_2) = (float)x87_round(FLOAT_AT(position_2) - (double)Vector3_x(light_vector));
				Vector3_y(offset_2) = (float)y;
				Vector3_z(offset_2) = (float)t5;
				local->at_28[0] = frame;
				offset_3 = local->at_28[0];
				t6 = x87_round((double)Vector3_z(offset_3) * (double)Vector3_z(offset_3));
				f0 = x87_round(t6 + x87_round(x87_round((double)Vector3_y(offset_3) * (double)Vector3_y(offset_3)) + x87_round((double)Vector3_x(offset_3) * (double)Vector3_x(offset_3))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t7 = x87_round((double)Vector3_z(offset_3) * f3);
					t8 = x87_round((double)Vector3_y(offset_3) * f1);
					t9 = x87_round(f3 * (double)Vector3_x(offset_3));
					Vector3_z(offset_3) = (float)t7;
					Vector3_y(offset_3) = (float)t8;
					Vector3_x(offset_3) = (float)t9;
					local->at_18[3].f = (float)f0;
				}
				else
					local->at_18[3].f = (float)f0;
				if ((((uint8_t)vcLight_flags(vc_light)) & 0x10u) != 0u || !(x87_float(local->at_18[3].u) > (double)vcLight_radius(vc_light)))
				{
					local->at_28[0] = frame;
					normal_2 = normal;
					offset = local->at_28[0];
					t10 = x87_round(FLOAT_AT(normal_2 + 8u) * (double)Vector3_z(offset));
					local->at_18[2].f = (float)x87_round(t10 + x87_round(x87_round(FLOAT_AT(normal_2 + 4u) * (double)Vector3_y(offset)) + x87_round(FLOAT_AT(normal_2) * (double)Vector3_x(offset))));
					f0 = x87_float(local->at_18[2].u);
					local->at_30 = (float)-f0;
					if ((double)local->at_30 > 0.0f)
					{
						local->at_28[1] = frame + 0xCu;
						local->at_28[0] = frame + 0xCu;
						light_colour = local->at_18[0].u;
						colour_sum = local->at_28[1];
						colour_sum_2 = local->at_28[0];
						t2 = x87_round((double)vcLight_colour(light_colour)[2] * (double)local->at_30);
						t3 = x87_round(x87_round((double)vcLight_colour(light_colour)[0] * (double)local->at_30) + (double)ColorRGB_red(colour_sum));
						t4 = x87_round(x87_round((double)vcLight_colour(light_colour)[1] * (double)local->at_30) + (double)ColorRGB_green(colour_sum));
						ColorRGB_blue(colour_sum_2) = (float)x87_round(t2 + (double)ColorRGB_blue(colour_sum));
						ColorRGB_red(colour_sum_2) = (float)t3;
						ColorRGB_green(colour_sum_2) = (float)t4;
					}
				}
			}
			light_cursor += 4u;
		} while (light_cursor != lights_end);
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
	uint32_t at_0;
	float at_4;
	float colour_green;
	float at_C;
	uint32_t at_10;
	uint8_t gap_14[12];
	uint32_t at_20;
	uint8_t gap_24[12];
	uint32_t at_30;
	float at_34;
	float vector_y;
	float vector_z;
	float vector_x;
	float vector_y_2;
	uint32_t vector_z_2;
	uint32_t light_range;
	uint8_t gap_50[4];
	uint32_t at_54[2];
} LightSetFromObject_Locals;

/* Builds a D3DLIGHT from the light object's position/direction fields and its type bit, then uploads it
   with D3DDevice_SetLight. */
void LightSetFromObject(uint32_t vc_light, uint32_t light_index)
{
	LightSetFromObject_Locals *local = NULL;
	uint32_t frame = 0, light_range = 0, vector_z_2 = 0;
	uint8_t t1 = 0;
	float colour_green = 0, vector_x = 0, vector_y = 0, vector_y_2 = 0, vector_z = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (LightSetFromObject_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x1Au);
	colour_green = vcLight_colour(vc_light)[1];
	local->at_4 = vcLight_colour(vc_light)[0];
	local->at_C = vcLight_colour(vc_light)[2];
	t1 = ((uint8_t)vcLight_flags(vc_light)) & 4u;
	local->colour_green = colour_green;
	local->at_10 = 0x3F800000u;
	local->at_30 = 0x3F800000u;
	local->at_20 = 0x3F800000u;
	local->at_54[0] = 0x3F800000u;
	local->at_54[1] = 0u;
	if (t1 == 0u)
	{
		vector_x = Vector3_x(vcLight_position_VA(vc_light));
		vector_y = Vector3_y(vcLight_position_VA(vc_light));
		vector_z_2 = Vector3_z_BITS(vcLight_position_VA(vc_light));
		local->vector_x = vector_x;
		local->vector_y_2 = vector_y;
		local->at_0 = 3u;
		local->vector_z_2 = vector_z_2;
		g_edx = vector_z_2;
		x86_call(D3DDevice_SetLight, 0x0013D317u, 2, light_index, frame);
		g_esp = g_esp + 0x68u;
		return;
	}
	vector_y_2 = Vector3_y(vcLight_position_VA(vc_light));
	local->at_34 = Vector3_x(vcLight_position_VA(vc_light));
	vector_z = Vector3_z(vcLight_position_VA(vc_light));
	light_range = vcLight_radius_BITS(vc_light);
	local->vector_y = vector_y_2;
	local->vector_z = vector_z;
	local->at_0 = 1u;
	local->light_range = light_range;
	g_edx = light_range;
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
	uint32_t count_2 = 0, d3_d_dirty_flags = 0, enabled_count = 0, first_cursor = 0, frame = 0, handle = 0, i = 0, i_2 = 0, i_3 = 0, light_enabled_index = 0, light_handle_index = 0, light_handle_index_2 = 0, light_handle_index_3 = 0, lighting = 0, mark_cursor = 0, marked_handle = 0, more_lights_2 = 0, second_cursor = 0, vc_light = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0, was_enabled = 0;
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
		lighting = 0u;
		if (vcRenderStates(102) != lighting)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
			vcRenderStates(102) = lighting;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__RenderState(102) = lighting;
		}
		g_esp = g_esp + 0x20u;
		return;
	}
	first_cursor = lights;
	if (first_cursor != i)
	{
		mark_cursor = first_cursor;
		if ((int32_t)i < (int32_t)count_2)
		{
			do
			{
				marked_handle = MEM32(mark_cursor);
				if (marked_handle == 0u)
					break;
				light_handle_index = 0u;
				do
				{
					if (LightHandles(light_handle_index) == marked_handle)
					{
						if (light_handle_index == 0xFFFFFFFFu)
							break;
						MEM32(frame + light_handle_index * 4u) = 1u;
						break;
					}
					light_handle_index++;
				} while ((int32_t)light_handle_index < 8);
				mark_cursor += 4u;
				i++;
			} while ((int32_t)i < (int32_t)count);
		}
	}
	more_lights_2 = more_lights;
	if (more_lights_2 != 0u)
	{
		i = 0u;
		mark_cursor = more_lights_2;
		if ((int32_t)count > 0)
		{
			do
			{
				marked_handle = MEM32(mark_cursor);
				if (marked_handle == 0u)
					break;
				light_handle_index = 0u;
				do
				{
					if (LightHandles(light_handle_index) == marked_handle)
					{
						if (light_handle_index == 0xFFFFFFFFu)
							break;
						MEM32(frame + light_handle_index * 4u) = 1u;
						break;
					}
					light_handle_index++;
				} while ((int32_t)light_handle_index < 8);
				mark_cursor += 4u;
				i++;
			} while ((int32_t)i < (int32_t)count);
		}
	}
	if (first_cursor != 0u)
	{
		i_3 = 0u;
		if ((int32_t)count > 0)
		{
			do
			{
				vc_object_cache_handle = MEM32(first_cursor);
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
						handle = MEM32(first_cursor);
						MEM32(frame + light_handle_index_2 * 4u) = 1u;
						LightHandles(light_handle_index_2) = handle;
						break;
					}
					break;
				}
				first_cursor += 4u;
				i_3++;
			} while ((int32_t)i_3 < (int32_t)count);
		}
	}
	if (more_lights_2 != 0u)
	{
		i_2 = 0u;
		second_cursor = more_lights_2;
		if ((int32_t)count > 0)
		{
			do
			{
				vc_object_cache_handle = MEM32(second_cursor);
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
						handle = MEM32(second_cursor);
						MEM32(frame + light_handle_index_2 * 4u) = 1u;
						LightHandles(light_handle_index_2) = handle;
						break;
					}
					break;
				}
				second_cursor += 4u;
				i_2++;
			} while ((int32_t)i_2 < (int32_t)count);
		}
	}
	light_enabled_index = 0u;
	enabled_count = 0u;
	do
	{
		if ((int32_t)count <= (int32_t)enabled_count)
		{
			was_enabled = LightEnabled(light_enabled_index);
			if (was_enabled != 0u)
			{
				LightEnabled(light_enabled_index) = 0u;
				x86_call(D3DDevice_LightEnable, 0x0013D5BDu, 2, light_enabled_index, 0u);
			}
		}
		else
		{
			t1 = MEM32(frame + light_enabled_index * 4u);
			was_enabled = LightEnabled(light_enabled_index);
			if (t1 == 0u)
			{
				if (was_enabled != 0u)
				{
					LightEnabled(light_enabled_index) = 0u;
					x86_call(D3DDevice_LightEnable, 0x0013D5BDu, 2, light_enabled_index, 0u);
				}
			}
			else
			{
				if (was_enabled == 0u)
				{
					LightEnabled(light_enabled_index) = 1u;
					x86_call(D3DDevice_LightEnable, 0x0013D593u, 2, light_enabled_index, 1u);
				}
				enabled_count++;
				stack = stack + 1u;
			}
		}
		light_enabled_index++;
	} while ((int32_t)light_enabled_index < 8);
	if ((int32_t)stack <= 0)
	{
		lighting = 0u;
		if (vcRenderStates(102) != lighting)
		{
			d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
			vcRenderStates(102) = lighting;
			D3D__DirtyFlags = d3_d_dirty_flags;
			D3D__RenderState(102) = lighting;
		}
		g_esp = g_esp + 0x20u;
		return;
	}
	lighting = 1u;
	if (vcRenderStates(102) != lighting)
	{
		d3_d_dirty_flags = D3D__DirtyFlags | 0x1200u;
		vcRenderStates(102) = lighting;
		D3D__DirtyFlags = d3_d_dirty_flags;
		D3D__RenderState(102) = lighting;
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
