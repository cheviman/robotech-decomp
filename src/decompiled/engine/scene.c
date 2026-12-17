/**
 *    Name:        engine/scene.c
 *    Description: the engine's scene objects: where each object is, its bounds and flags, its parent and children
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Computes the transform of the scene object handle arg0 by looking up its type in vcSceneObjectTypes
   and calling the type's method at +0x20 (or, when a parent handle arg1 other than -1 is given, the
   method at +0x24), copying the resulting 3x3 matrix into arg2 and the 3-vector into arg3. */
void SceneObjectGetWorldTransform(uint32_t handle, uint32_t parent_handle, uint32_t matrix, uint32_t position)
{
	uint32_t handle_2 = 0, matrix3x3 = 0, node_transform = 0, parent_handle_2 = 0, scene_object = 0, vc_scene_object_type = 0, vector3 = 0;

	handle_2 = handle;
	vc_scene_object_type = (handle_2 >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	scene_object = x86_icall(vcSceneObjectType_get(vc_scene_object_type), 0x00119246u, 0x00119249u, 1, handle_2);
	parent_handle_2 = parent_handle;
	if (parent_handle_2 == 0xFFFFFFFFu)
	{
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = vcSceneObject_rotation(scene_object)[0];
		Matrix3x3_xy(matrix3x3) = vcSceneObject_rotation(scene_object)[1];
		Matrix3x3_xz(matrix3x3) = vcSceneObject_rotation(scene_object)[2];
		Matrix3x3_yx(matrix3x3) = vcSceneObject_rotation(scene_object)[3];
		Matrix3x3_yy(matrix3x3) = vcSceneObject_rotation(scene_object)[4];
		Matrix3x3_yz(matrix3x3) = vcSceneObject_rotation(scene_object)[5];
		Matrix3x3_zx(matrix3x3) = vcSceneObject_rotation(scene_object)[6];
		Matrix3x3_zy(matrix3x3) = vcSceneObject_rotation(scene_object)[7];
		Matrix3x3_zz(matrix3x3) = vcSceneObject_rotation(scene_object)[8];
		vector3 = position;
		Vector3_x(vector3) = Vector3_x(vcSceneObject_position_VA(scene_object));
		Vector3_y(vector3) = Vector3_y(vcSceneObject_position_VA(scene_object));
		Vector3_z(vector3) = Vector3_z(vcSceneObject_position_VA(scene_object));
		return;
	}
	node_transform = vcSceneObjectType_node_transform(vc_scene_object_type);
	if (node_transform == 0u)
	{
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = vcSceneObject_rotation(scene_object)[0];
		Matrix3x3_xy(matrix3x3) = vcSceneObject_rotation(scene_object)[1];
		Matrix3x3_xz(matrix3x3) = vcSceneObject_rotation(scene_object)[2];
		Matrix3x3_yx(matrix3x3) = vcSceneObject_rotation(scene_object)[3];
		Matrix3x3_yy(matrix3x3) = vcSceneObject_rotation(scene_object)[4];
		Matrix3x3_yz(matrix3x3) = vcSceneObject_rotation(scene_object)[5];
		Matrix3x3_zx(matrix3x3) = vcSceneObject_rotation(scene_object)[6];
		Matrix3x3_zy(matrix3x3) = vcSceneObject_rotation(scene_object)[7];
		Matrix3x3_zz(matrix3x3) = vcSceneObject_rotation(scene_object)[8];
		vector3 = position;
		Vector3_x(vector3) = Vector3_x(vcSceneObject_position_VA(scene_object));
		Vector3_y(vector3) = Vector3_y(vcSceneObject_position_VA(scene_object));
		Vector3_z(vector3) = Vector3_z(vcSceneObject_position_VA(scene_object));
		return;
	}
	x86_icall(node_transform, 0x00119268u, 0x0011926Au, 4, handle_2, parent_handle_2, matrix, position);
}

typedef volatile struct
{
	uint32_t at_0;
} vcSceneObjectLeaveBoundsTree_Locals;

/* What else a scene object leaving vcSceneBoundsTree does: unless its flag 2, lets go of every object in
   the two lists two of its type's functions give. */
uint32_t vcSceneObjectLeaveBoundsTree(uint32_t light_list, uint32_t object_handle)
{
	vcSceneObjectLeaveBoundsTree_Locals *local = NULL;
	uint32_t eax = 0, edi = 0, frame = 0, i = 0, lights = 0, vc_scene_object_type = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (vcSceneObjectLeaveBoundsTree_Locals *)XBOX_PTR(frame);
	local->at_0 = light_list;
	vc_scene_object_type = (object_handle >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	eax = x86_icall(vcSceneObjectType_get(vc_scene_object_type), 0x001192F2u, 0x001192F5u, 1, object_handle);
	if ((MEM8(eax + 0x90u) & 2u) != 0u)
	{
		g_esp = g_esp + 4u;
		return eax;
	}
	lights = vcSceneObjectType_lights(vc_scene_object_type);
	if (lights != 0u)
	{
		eax = x86_icall(lights, 0x00119312u, 0x00119314u, 2, object_handle, frame);
		edi = eax;
		i = 0u;
		if ((int32_t)edi > 0)
		{
			do
			{
				vcObjectRelease(MEM32(local->at_0 + i * 4u));
				MEM32(local->at_0 + i * 4u) = 0u;
				i++;
			} while ((int32_t)i < (int32_t)edi);
		}
	}
	eax = vcSceneObjectType_second_lights(vc_scene_object_type);
	if (eax != 0u)
	{
		eax = x86_icall(eax, 0x0011934Du, 0x0011934Fu, 2, object_handle, frame);
		edi = eax;
		i = 0u;
		if ((int32_t)edi > 0)
		{
			do
			{
				eax = local->at_0;
				g_eax = eax;
				eax = vcObjectRelease(MEM32(eax + i * 4u));
				MEM32(local->at_0 + i * 4u) = 0u;
				i++;
			} while ((int32_t)i < (int32_t)edi);
		}
	}
	g_esp = g_esp + 4u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8;
	uint32_t at_C;
} vcSceneObjectEnterBoundsTree_Locals;

/* What else a scene object entering vcSceneBoundsTree does: unless its flag 2, hands the vcLight module
   its position, its bounds and the two lists two of its type's functions give. */
uint32_t vcSceneObjectEnterBoundsTree(uint32_t arg0)
{
	vcSceneObjectEnterBoundsTree_Locals *local = NULL;
	uint32_t bounds_entry = 0, eax = 0, first_survivor_count = 0, frame = 0, light_count = 0, object_handle = 0, scene_object = 0, second_light_count = 0, second_lights = 0, second_list = 0, surviving_count = 0, vc_scene_object_type = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (vcSceneObjectEnterBoundsTree_Locals *)XBOX_PTR(frame);
	stack = arg0;
	object_handle = arg0;
	second_light_count = 0u;
	vc_scene_object_type = (object_handle >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	local->at_0 = 0u;
	local->at_4 = 0u;
	light_count = 0u;
	local->at_8 = 0u;
	local->at_C = 0u;
	eax = x86_icall(vcSceneObjectType_get(vc_scene_object_type), 0x001193BFu, 0x001193C2u, 1, object_handle);
	scene_object = eax;
	eax = (eax & ~0xFFu) | MEM8(scene_object + 0x90u);
	if ((eax & 2u) != 0u)
	{
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = vcSceneObjectType_lights(vc_scene_object_type);
	if (eax != 0u)
	{
		eax = x86_icall(eax, 0x001193E6u, 0x001193E8u, 2, stack, frame);
		light_count = eax;
	}
	second_lights = vcSceneObjectType_second_lights(vc_scene_object_type);
	if (second_lights != 0u)
	{
		eax = x86_icall(second_lights, 0x001193FEu, 0x00119400u, 2, stack, frame + 4u);
		second_light_count = eax;
	}
	if (light_count != 0u || second_light_count != 0u)
	{
		bounds_entry = MEM32(scene_object + 0xB4u);
		surviving_count = ObjectArrayFilterValidObjects(light_count, local->at_0, bounds_entry);
		stack = surviving_count;
		surviving_count = ObjectArrayFilterValidObjects(second_light_count, local->at_4, bounds_entry);
		second_list = local->at_4;
		first_survivor_count = stack;
		eax = SceneGraphCollectObjectsWithTransform(scene_object, scene_object + 0x24u, scene_object + 0x60u, bounds_entry, light_count - first_survivor_count, local->at_0 + first_survivor_count * 4u, second_light_count - surviving_count, second_list + surviving_count * 4u, first_survivor_count, local->at_0, surviving_count, second_list, 1u, frame + 0xCu, frame + 8u);
	}
	g_esp = g_esp + 0x10u;
	return eax;
}

/* indexes the type table at 0x23D4C8 by the type id in arg0's high 16 bits, calls that type's method
   with arg0, stores arg1 into the returned object's +0x94 field and returns it. */
uint32_t vcSceneObjectSetCollisionGroups(uint32_t handle, uint32_t groups)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011948Du, 0x00119494u, 1, handle_2);
	MEM32(eax + 0x94u) = groups;
	return eax;
}

/* Recursively walks a scene bounds tree node, classifying the sphere with PlaneSetClassifySphere and
   invoking the object's virtual callback (via the table at 0x23D4B0) for each node whose plane
   classification passes. */
uint32_t SceneBoundsTreeNodeQueueDraws(uint32_t node, uint32_t object, uint32_t bounds, uint32_t plane_mask)
{
	uint32_t zero = 0;
	uint32_t camera = 0, child = 0, current_node = 0, eax = 0, entry = 0, entry_mask = 0, first_entry = 0, plane = 0, planes_mask = 0, scene_object = 0;
	uint32_t first_entry_2 = 0, object_2 = 0, current_node_2 = 0;

	current_node_2 = node;
	object_2 = object;
	camera = object;
	plane = bounds;
	planes_mask = plane_mask;
	for (;;)
	{
		current_node = current_node_2;
		if (planes_mask != 0x7Fu)
		{
			eax = PlaneSetClassifySphere(plane, current_node + 0x1Cu, planes_mask);
			planes_mask = eax;
			if (planes_mask == 0u)
				break;
		}
		first_entry = MEM32(current_node);
		first_entry_2 = first_entry;
		if (first_entry != 0u)
		{
			entry = first_entry;
			do
			{
				entry_mask = planes_mask;
				if (planes_mask != 0x7Fu)
					entry_mask = PlaneSetClassifySphere(plane, entry, planes_mask);
				if (entry_mask != 0u)
				{
					scene_object = MEM32(entry + 0x10u);
					zero = entry_mask - 0x7Fu == 0u;
					camera = object_2;
					x86_icall(MEM32(MEM16(scene_object + 0x9Eu) * 5u * 8u + vcSceneObjectType_draw_VA(vcSceneObjectTypes_VA)), 0x00119579u, 0x00119580u, 4, MEM32(scene_object + 0x9Cu), camera, zero, entry);
				}
				entry = MEM32(entry + 0x14u);
			} while (entry != first_entry_2);
			current_node = current_node_2;
		}
		eax = MEM32(current_node + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, camera, plane, planes_mask);
		child = MEM32(current_node + 0x10u);
		if (MEM32(child + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(child, camera, plane, planes_mask);
		child = MEM32(current_node + 0x14u);
		if (MEM32(child + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(child, camera, plane, planes_mask);
		eax = MEM32(current_node + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		current_node_2 = eax;
	}
	return eax;
}

/* Updates scene object arg0 in vcSceneBoundsTree by calling SceneBoundsTreeTraverseNode on the tree root
   with the object, its bounds at +0x90 and the constant 0x40. */
uint32_t SceneBoundsTreeQueueDraws(uint32_t object)
{
	uint32_t camera = 0;

	camera = object;
	return SceneBoundsTreeNodeQueueDraws(vcQuadtree_nodes(vcSceneBoundsTree), camera, camera + 0x90u, 0x40u);
}

/* Walks the scene's bounds tree from the node in arg0 for the sphere in arg1: classifies each node and
   object against it (SphereIntersectClassify, skipped once a node lies wholly inside) and calls the
   class's overlap callback of every object that is not marked off, with whether it lies wholly inside.
   SceneBoundsTreeGiveLight calls it for the object it inserts. */
uint32_t SceneBoundsTreeNodeGiveLight(uint32_t node, uint32_t sphere, uint32_t handle, uint32_t inside)
{
	uint32_t zero = 0;
	uint32_t child = 0, current_node = 0, eax = 0, entry = 0, first_entry = 0, intersection = 0, light_handle = 0, node_inside = 0, object = 0, sphere_2 = 0, take_light = 0, take_light_2 = 0, vc_scene_object_type = 0;
	uint32_t first_entry_2 = 0, stack_1FFFF4 = 0, handle_2 = 0, current_node_2 = 0;

	current_node_2 = node;
	handle_2 = handle;
	stack_1FFFF4 = inside;
	sphere_2 = sphere;
	for (;;)
	{
		node_inside = stack_1FFFF4;
		current_node = current_node_2;
		if (node_inside == 0u)
		{
			eax = SphereIntersectClassify(sphere_2, current_node + 0x1Cu);
			if (eax == 0u)
				break;
			if (eax == 2u)
			{
				stack_1FFFF4 = 1u;
				node_inside = 1u;
			}
		}
		first_entry = MEM32(current_node);
		first_entry_2 = first_entry;
		if (first_entry != 0u)
		{
			entry = first_entry;
			do
			{
				object = MEM32(entry + 0x10u);
				vc_scene_object_type = MEM16(object + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
				if ((~(MEM32(object + 0x90u) >> 1) & 1u) != 0u)
				{
					if (stack_1FFFF4 != 0u)
					{
						take_light = vcSceneObjectType_take_light(vc_scene_object_type);
						if (take_light != 0u)
							x86_icall(take_light, 0x001196F0u, 0x001196F2u, 4, MEM32(object + 0x9Cu), 1u, sphere_2, handle_2);
					}
					else
					{
						intersection = SphereIntersectClassify(sphere_2, entry);
						if (intersection != 0u)
						{
							take_light_2 = vcSceneObjectType_take_light(vc_scene_object_type);
							if (take_light_2 != 0u)
							{
								zero = intersection - 2u == 0u;
								x86_icall(take_light_2, 0x001196D6u, 0x001196D8u, 4, MEM32(object + 0x9Cu), zero, sphere_2, handle_2);
							}
						}
					}
				}
				entry = MEM32(entry + 0x14u);
			} while (entry != first_entry_2);
			node_inside = stack_1FFFF4;
			current_node = current_node_2;
		}
		eax = MEM32(current_node + 0xCu);
		if (eax == 0u)
			break;
		light_handle = handle_2;
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeGiveLight(eax, sphere_2, light_handle, node_inside);
		child = MEM32(current_node + 0x10u);
		if (MEM32(child + 4u) != 0u)
			SceneBoundsTreeNodeGiveLight(child, sphere_2, light_handle, node_inside);
		child = MEM32(current_node + 0x14u);
		if (MEM32(child + 4u) != 0u)
			SceneBoundsTreeNodeGiveLight(child, sphere_2, light_handle, node_inside);
		current_node = MEM32(current_node + 0x18u);
		eax = MEM32(current_node + 4u);
		if (eax == 0u)
			break;
		current_node_2 = current_node;
	}
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t first_entry;    /* vcQuadtreeEntry * */
	uint32_t at_C;
} SceneHitTreeNodeFindNearestHit_Locals;

/* Descends one node of the scene hit tree: early-outs unless RayIntersectSphere hits the node sphere,
   then walks the node's object list filtering by object type against the caller's type pair and mask
   (indexing vcSceneObjectTypes_VA by MEM16(esi_2 + 0x9Eu) and testing MEM32(esi_2 + 0x90u)), invokes
   each matching object type's intersection callback via x86_icall, keeps the nearest hit by comparing
   FLOAT_AT(edi + 0x10u) with FLOAT_AT(ebx + 0x18u), and recurses into the node's child nodes at +0xC,
   +0x10, +0x14 and +0x18. */
uint32_t SceneHitTreeNodeFindNearestHit(uint32_t ecx, uint32_t node, uint32_t ray, uint32_t walk_flags, uint32_t filter, uint32_t hit_found)
{
	SceneHitTreeNodeFindNearestHit_Locals *local = NULL;
	uint8_t flags = 0;
	uint32_t child = 0, first_entry = 0, found_flag = 0, frame = 0, hit_flag = 0, hit_found_2 = 0, next_entry = 0, object = 0, object_handle = 0, ray_2 = 0, ray_hit = 0, scene_hit_query = 0, vc_quadtree_node = 0, vc_scene_object_type = 0, walk_bits = 0;
	uint32_t stack = 0, hit_found_3 = 0, filter_2 = 0, walk_flags_2 = 0, node_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (SceneHitTreeNodeFindNearestHit_Locals *)XBOX_PTR(frame);
	node_2 = node;
	walk_flags_2 = walk_flags;
	filter_2 = filter;
	hit_found_3 = hit_found;
	found_flag = hit_found;
	walk_bits = walk_flags;
	t1 = walk_bits & 1u;
	local->at_0[0] = 0u;
	stack = t1;
	if (t1 == 0u || MEM32(found_flag) == 0u)
	{
		ray_2 = ray;
		vc_quadtree_node = node;
		flags = 0u;
		RayIntersectSphere(ray_2, vc_quadtree_node + 0x1Cu, flags, frame + 0x10u, frame, &hit_found_2, &ecx);
		if (hit_found_2 == 0u && local->at_0[0] == 0u)
		{
			g_esp = g_esp + 0x2Cu;
			return ecx;
		}
		first_entry = vcQuadtreeNode_first_entry(vc_quadtree_node);
		scene_hit_query = filter_2;
		local->first_entry = first_entry;
		if (first_entry != 0u)
		{
			local->at_0[1] = first_entry;
			do
			{
				ecx = local->at_0[1];
				object = MEM32(ecx + 0x10u);
				object_handle = vcSceneObject_handle(object);
				if (object_handle != SceneHitQuery_ignore_a(scene_hit_query) && object_handle != SceneHitQuery_ignore_b(scene_hit_query))
				{
					t2 = ~(vcSceneObject_flags(object) >> 4) & 1u;
					vc_scene_object_type = ((uint16_t)(vcSceneObject_handle(object) >> 16)) * 5u * 8u + vcSceneObjectTypes_VA;
					local->at_C = t2;
					if (t2 != 0u && (~SceneHitQuery_layers(scene_hit_query) & vcSceneObject_collision_groups(object)) != 0u)
					{
						flags = 0u;
						RayIntersectSphere(ray_2, ecx, flags, frame + 0x10u, frame, &hit_found_2, &ecx);
						if (hit_found_2 != 0u || local->at_0[0] != 0u)
						{
							ray_hit = vcSceneObjectType_ray_hit(vc_scene_object_type);
							if (ray_hit != 0u)
							{
								x86_icall(ray_hit, 0x00119872u, 0x00119874u, 4, vcSceneObject_handle(object), ray_2, walk_flags_2, scene_hit_query);
								ecx = g_ecx;
								if ((double)SceneHitQuery_hit_distance(scene_hit_query) < (double)Ray_length(ray_2))
								{
									Ray_length(ray_2) = SceneHitQuery_hit_distance(scene_hit_query);
									hit_flag = hit_found_3;
									if (hit_flag != 0u)
									{
										ecx = hit_flag;
										MEM32(ecx) = 1u;
										if (stack != 0u)
										{
											g_esp = g_esp + 0x2Cu;
											return ecx;
										}
									}
								}
							}
						}
					}
					found_flag = hit_found_3;
				}
				next_entry = MEM32(local->at_0[1] + 0x14u);
				t3 = local->first_entry;
				local->at_0[1] = next_entry;
			} while (next_entry != t3);
			walk_bits = walk_flags_2;
		}
		child = vcQuadtreeNode_children(node_2)[0];
		if (child != 0u)
		{
			ecx = stack;
			if (ecx != 0u && MEM32(found_flag) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			ecx = MEM32(child + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, child, ray_2, walk_bits, scene_hit_query, found_flag);
			if (stack != 0u && MEM32(found_flag) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			child = vcQuadtreeNode_children(node_2)[1];
			ecx = MEM32(child + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, child, ray_2, walk_bits, scene_hit_query, found_flag);
			if (stack != 0u && MEM32(found_flag) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			child = vcQuadtreeNode_children(node_2)[2];
			ecx = MEM32(child + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, child, ray_2, walk_bits, scene_hit_query, found_flag);
			if (stack == 0u || MEM32(found_flag) == 0u)
			{
				child = vcQuadtreeNode_children(node_2)[3];
				ecx = MEM32(child + 4u);
				if (ecx != 0u)
					ecx = SceneHitTreeNodeFindNearestHit(ecx, child, ray_2, walk_bits, scene_hit_query, found_flag);
			}
		}
	}
	g_esp = g_esp + 0x2Cu;
	return ecx;
}

/* Recursively walks the scene graph node's children (offsets 0xC, 0x10, 0x14, 0x18), tests each object
   against the sphere arg2 with SphereIntersectClassify, and for objects whose scene-object type entry in
   vcSceneObjectTypes_VA has a callback at +0xC calls it with the object's +0x9C id and the sphere. */
void SceneHitTreeNodeSweepSphere(uint32_t node, uint32_t query, uint32_t sphere, uint32_t inside)
{
	uint32_t child = 0, child_inside = 0, current_node = 0, entry = 0, first_entry = 0, intersection = 0, object = 0, object_handle = 0, scene_sweep = 0, sphere_3 = 0, sweep_hit = 0, vc_scene_object_type = 0;
	uint32_t first_entry_2 = 0, stack_1FFFF4 = 0, sphere_4 = 0, stack = 0;

	stack = node;
	sphere_4 = sphere;
	stack_1FFFF4 = inside;
	scene_sweep = query;
	for (;;)
	{
		if (stack_1FFFF4 == 0u)
		{
			intersection = SphereIntersectClassify(sphere_4, stack + 0x1Cu);
			if (intersection == 0u)
				break;
			if (intersection == 2u)
				stack_1FFFF4 = 1u;
		}
		current_node = stack;
		first_entry = MEM32(current_node);
		first_entry_2 = first_entry;
		if (first_entry != 0u)
		{
			entry = first_entry;
			do
			{
				object = MEM32(entry + 0x10u);
				object_handle = vcSceneObject_handle(object);
				if (object_handle != SceneSweep_ignore(scene_sweep))
				{
					vc_scene_object_type = ((uint16_t)(vcSceneObject_handle(object) >> 16)) * 5u * 8u + vcSceneObjectTypes_VA;
					if ((~(vcSceneObject_flags(object) >> 4) & 1u) != 0u && (~SceneSweep_groups_mask(scene_sweep) & vcSceneObject_collision_groups(object)) != 0u)
					{
						if (stack_1FFFF4 != 0u)
						{
							sweep_hit = vcSceneObjectType_sweep_hit(vc_scene_object_type);
							if (sweep_hit != 0u)
								x86_icall(sweep_hit, 0x00119A5Du, 0x00119A5Fu, 3, object_handle, scene_sweep, sphere_4);
						}
						else
						{
							intersection = SphereIntersectClassify(sphere_4, entry);
							if (intersection != 0u)
							{
								sweep_hit = vcSceneObjectType_sweep_hit(vc_scene_object_type);
								if (sweep_hit != 0u)
								{
									object_handle = vcSceneObject_handle(object);
									x86_icall(sweep_hit, 0x00119A5Du, 0x00119A5Fu, 3, object_handle, scene_sweep, sphere_4);
								}
							}
						}
					}
				}
				entry = MEM32(entry + 0x14u);
			} while (entry != first_entry_2);
			current_node = stack;
		}
		child = MEM32(current_node + 0xCu);
		if (child == 0u)
			break;
		sphere_3 = sphere_4;
		child_inside = stack_1FFFF4;
		if (MEM32(child + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(child, scene_sweep, sphere_3, child_inside);
		child = MEM32(current_node + 0x10u);
		if (MEM32(child + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(child, scene_sweep, sphere_3, child_inside);
		child = MEM32(current_node + 0x14u);
		if (MEM32(child + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(child, scene_sweep, sphere_3, child_inside);
		child = MEM32(current_node + 0x18u);
		if (MEM32(child + 4u) == 0u)
			break;
		stack = child;
	}
}

/* Walks the scene object hierarchy and inserts each object into vcSceneBoundsTree with vcQuadtreeInsert
   using the object's position (object+0x24) and half the diagonal of its bounds box (object+0x60, or -1
   when the box is empty), storing the returned handle at object+0xB4. */
uint32_t SceneBoundsTreeInsertObjects(uint32_t edx, uint32_t node)
{
	uint32_t box_max = 0, box_min = 0, child = 0, current_node = 0, entry = 0, first_entry = 0, object = 0, vc_quadtree_entry = 0;
	uint32_t radius = 0, current_node_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	current_node_2 = node;
	for (;;)
	{
		current_node = current_node_2;
		first_entry = MEM32(current_node);
		if (first_entry != 0u)
		{
			entry = first_entry;
			do
			{
				object = MEM32(entry + 0x10u);
				box_min = object + 0x60u;
				if (!((double)LevelBox_min_x(vcSceneObject_bounds_VA(object)) > (double)LevelBox_max_x(box_min)) || !((double)LevelBox_min_y(box_min) > (double)LevelBox_max_y(box_min)) || !((double)LevelBox_min_z(box_min) > (double)LevelBox_max_z(box_min)))
				{
					box_max = box_min + 0xCu;
					f0 = x87_round((double)Vector3_x(box_max) - (double)LevelBox_min_x(box_min));
					f1 = x87_round((double)Vector3_y(box_max) - (double)LevelBox_min_y(box_min));
					f2 = x87_round((double)Vector3_z(box_max) - (double)LevelBox_min_z(box_min));
					current_node = current_node_2;
					radius = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5));
				}
				else
					radius = 0xBF800000u;
				edx = vcSceneBoundsTree;
				vcQuadtreeInsert(edx, object + 0x24u, radius, object, &vc_quadtree_entry, &edx);
				vcSceneObject_bounds_entry(object) = vc_quadtree_entry;
				entry = MEM32(entry + 0x14u);
			} while (entry != first_entry);
		}
		child = MEM32(current_node + 0xCu);
		if (child == 0u)
			break;
		if (MEM32(child + 4u) != 0u)
			edx = SceneBoundsTreeInsertObjects(edx, child);
		child = MEM32(current_node + 0x10u);
		if (MEM32(child + 4u) != 0u)
			edx = SceneBoundsTreeInsertObjects(edx, child);
		child = MEM32(current_node + 0x14u);
		if (MEM32(child + 4u) != 0u)
			edx = SceneBoundsTreeInsertObjects(edx, child);
		child = MEM32(current_node + 0x18u);
		if (MEM32(child + 4u) == 0u)
			break;
		current_node_2 = child;
	}
	return edx;
}

/* Walks the scene object hierarchy and inserts each object into vcSceneHitTree with vcQuadtreeInsert
   using the object's position (object+0x24) and half the diagonal of its hit box (object+0x78, or -1
   when the box is empty), storing the returned handle at object+0xB8. */
uint32_t SceneHitTreeInsertObjects(uint32_t edx, uint32_t node)
{
	uint32_t box_max = 0, box_min = 0, child = 0, current_node = 0, entry = 0, first_entry = 0, object = 0, vc_quadtree_entry = 0;
	uint32_t radius = 0, current_node_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	current_node_2 = node;
	for (;;)
	{
		current_node = current_node_2;
		first_entry = MEM32(current_node);
		if (first_entry != 0u)
		{
			entry = first_entry;
			do
			{
				object = MEM32(entry + 0x10u);
				box_min = object + 0x78u;
				if (!((double)LevelBox_min_x(vcSceneObject_hit_bounds_VA(object)) > (double)LevelBox_max_x(box_min)) || !((double)LevelBox_min_y(box_min) > (double)LevelBox_max_y(box_min)) || !((double)LevelBox_min_z(box_min) > (double)LevelBox_max_z(box_min)))
				{
					box_max = box_min + 0xCu;
					f0 = x87_round((double)Vector3_x(box_max) - (double)LevelBox_min_x(box_min));
					f1 = x87_round((double)Vector3_y(box_max) - (double)LevelBox_min_y(box_min));
					f2 = x87_round((double)Vector3_z(box_max) - (double)LevelBox_min_z(box_min));
					current_node = current_node_2;
					radius = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5));
				}
				else
					radius = 0xBF800000u;
				edx = vcSceneHitTree;
				vcQuadtreeInsert(edx, object + 0x24u, radius, object, &vc_quadtree_entry, &edx);
				vcSceneObject_hit_bounds_entry(object) = vc_quadtree_entry;
				entry = MEM32(entry + 0x14u);
			} while (entry != first_entry);
		}
		child = MEM32(current_node + 0xCu);
		if (child == 0u)
			break;
		if (MEM32(child + 4u) != 0u)
			edx = SceneHitTreeInsertObjects(edx, child);
		child = MEM32(current_node + 0x10u);
		if (MEM32(child + 4u) != 0u)
			edx = SceneHitTreeInsertObjects(edx, child);
		child = MEM32(current_node + 0x14u);
		if (MEM32(child + 4u) != 0u)
			edx = SceneHitTreeInsertObjects(edx, child);
		child = MEM32(current_node + 0x18u);
		if (MEM32(child + 4u) == 0u)
			break;
		current_node_2 = child;
	}
	return edx;
}

typedef volatile struct
{
	uint32_t at_0[4];
} SceneTreesRebuild_Locals;

/* Creates vcSceneBoundsTree and vcSceneHitTree with vcQuadtreeCreate, fills them by calling
   SceneBoundsTreeInsertObjects and SceneHitTreeInsertObjects, then frees the previous two trees with
   vcQuadtreeDestroy. */
void SceneTreesRebuild(uint32_t world_size, uint32_t bounds_levels, uint32_t hit_levels)
{
	SceneTreesRebuild_Locals *local = NULL;
	uint32_t edx = 0, frame = 0, ignored = 0, settings = 0, vc_quadtree = 0, vc_quadtree_2 = 0, vc_scene_bounds_tree = 0, vc_scene_hit_tree = 0, world_size_2 = 0;
	uint32_t hit_levels_2 = 0, world_size_3 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (SceneTreesRebuild_Locals *)XBOX_PTR(frame);
	world_size_3 = world_size;
	hit_levels_2 = hit_levels;
	edx = bounds_levels;
	world_size_2 = world_size;
	vc_quadtree = vcSceneBoundsTree;
	vc_quadtree_2 = vcSceneHitTree;
	settings = frame;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = world_size_2;
	vcQuadtreeCreate(settings, edx, settings, 0x800u, &vc_scene_bounds_tree, &edx);
	edx = hit_levels_2;
	settings = frame;
	vcSceneBoundsTree = vc_scene_bounds_tree;
	local->at_0[3] = world_size_3;
	vcQuadtreeCreate(settings, edx, settings, 0x800u, &vc_scene_hit_tree, &edx);
	vcSceneHitTree = vc_scene_hit_tree;
	edx = SceneBoundsTreeInsertObjects(edx, vcQuadtree_nodes(vc_quadtree));
	edx = SceneHitTreeInsertObjects(edx, vcQuadtree_nodes(vc_quadtree_2));
	vcQuadtreeDestroy(vc_quadtree, &ignored, &edx);
	vcQuadtreeDestroy(vc_quadtree_2, &ignored, &edx);
	g_esp = g_esp + 0x10u;
}

/* Works out a scene object's rotation and position in its parent's frame (at a slot of the parent, or at
   the parent's origin), unless its flags keep them. */
uint32_t vcSceneObjectPlaceInParent(uint32_t object, uint32_t parent, uint32_t parent_handle)
{
	uint32_t frame = 0, ignored = 0, object_flags = 0, offset = 0, out_vector = 0, parent_position = 0, parent_slot = 0, position_2 = 0, position_3 = 0, vc_scene_object = 0, vc_scene_object_4 = 0, vc_scene_object_handle = 0;
	double y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	vc_scene_object = object;
	parent_slot = vcSceneObject_parent_slot(vc_scene_object);
	if (parent_slot != 0xFFFFFFFFu)
	{
		vc_scene_object_handle = parent_handle;
		SceneObjectGetWorldTransform(vc_scene_object_handle, parent_slot, frame + 0x18u, frame + 0xCu);
		if (((vcSceneObject_flags(vc_scene_object) >> 8) & 0x40u) == 0u)
			Matrix3x3MultiplyTransposeLeft(vc_scene_object + 0x30u, frame + 0x18u, vc_scene_object);
		object_flags = vcSceneObject_flags(vc_scene_object);
		if ((int8_t)(object_flags >> 8) >= 0)
		{
			position_2 = vc_scene_object + 0x24u;
			parent_position = frame + 0xCu;
			offset = frame;
			y = x87_round((double)Vector3_y(position_2) - (double)Vector3_y(parent_position));
			t1 = x87_round((double)Vector3_z(position_2) - (double)Vector3_z(parent_position));
			Vector3_x(offset) = (float)x87_round((double)Vector3_x(position_2) - (double)Vector3_x(parent_position));
			Vector3_y(offset) = (float)y;
			Vector3_z(offset) = (float)t1;
			Matrix3x3MultiplyVectorTransposed(vc_scene_object + 0x54u, frame + 0x18u, frame, &object_flags, &ignored);
		}
		g_esp = g_esp + 0x3Cu;
		return object_flags;
	}
	vc_scene_object_4 = parent;
	if (((vcSceneObject_flags(vc_scene_object) >> 8) & 0x40u) == 0u)
		Matrix3x3MultiplyTransposeLeft(vc_scene_object + 0x30u, vc_scene_object_4, vc_scene_object);
	object_flags = vcSceneObject_flags(vc_scene_object);
	if ((int8_t)(object_flags >> 8) < 0)
	{
		g_esp = g_esp + 0x3Cu;
		return object_flags;
	}
	position_2 = vc_scene_object + 0x24u;
	position_3 = vc_scene_object_4 + 0x24u;
	offset = frame;
	y = x87_round((double)Vector3_y(position_2) - (double)Vector3_y(position_3));
	t2 = x87_round((double)Vector3_z(position_2) - (double)Vector3_z(position_3));
	Vector3_x(offset) = (float)x87_round((double)Vector3_x(position_2) - (double)Vector3_x(position_3));
	Vector3_y(offset) = (float)y;
	Vector3_z(offset) = (float)t2;
	Matrix3x3MultiplyVectorTransposed(vc_scene_object + 0x54u, vc_scene_object_4, frame, &out_vector, &ignored);
	g_esp = g_esp + 0x3Cu;
	return out_vector;
}

/* Computes an object's world transform: if the parent handle at offset 0xB0 is set it fetches the parent
   matrix through SceneObjectGetWorldTransform and multiplies it into the object's own matrix at 0x30
   with Matrix3x3Multiply, then maps the local point at 0x24 into 0x54 with vcTransformPoint unless the
   flags at offset 0x90 disable it. */
void ObjectUpdateWorldTransform(uint32_t object, uint32_t parent_transform, uint32_t handle)
{
	uint32_t frame = 0, parent_slot = 0, parent_transform_2 = 0, vc_scene_object = 0;
	uint32_t handle_3 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	handle_3 = handle;
	vc_scene_object = object;
	parent_slot = vcSceneObject_parent_slot(vc_scene_object);
	if (parent_slot != 0xFFFFFFFFu)
	{
		SceneObjectGetWorldTransform(handle_3, parent_slot, frame + 0xCu, frame);
		if (((vcSceneObject_flags(vc_scene_object) >> 8) & 0x40u) == 0u)
			Matrix3x3Multiply(vc_scene_object, frame + 0xCu, vc_scene_object + 0x30u);
		if ((int8_t)(vcSceneObject_flags(vc_scene_object) >> 8) >= 0)
			vcTransformPoint(vc_scene_object + 0x24u, frame + 0xCu, vc_scene_object + 0x54u, frame);
		g_esp = g_esp + 0x30u;
		return;
	}
	parent_transform_2 = parent_transform;
	if (((vcSceneObject_flags(vc_scene_object) >> 8) & 0x40u) == 0u)
		Matrix3x3Multiply(vc_scene_object, parent_transform_2, vc_scene_object + 0x30u);
	if ((int8_t)(vcSceneObject_flags(vc_scene_object) >> 8) < 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	vcTransformPoint(vc_scene_object + 0x24u, parent_transform_2, vc_scene_object + 0x54u, parent_transform_2 + 0x24u);
	g_esp = g_esp + 0x30u;
}

/* The same for its hit bounds and vcSceneHitTree; with a radius under a ten-thousandth it moves an entry
   it has to a centre it did not work out (whatever its stack held) before letting go of it. */
void vcSceneObjectInsertHitBounds(uint32_t object, uint32_t rotation, uint32_t position, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t box = 0, box_max = 0, box_min = 0, eax = 0, frame = 0, level_box = 0, radius_bits = 0, vc_quadtree_entry = 0;
	uint32_t stack_24 = 0, position_2 = 0, rotation_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	rotation_2 = rotation;
	position_2 = position;
	level_box = object + 0x78u;
	if (!((double)LevelBox_min_x(vcSceneObject_hit_bounds_VA(object)) > (double)LevelBox_max_x(level_box)) || !((double)LevelBox_min_y(level_box) > (double)LevelBox_max_y(level_box)) || !((double)LevelBox_min_z(level_box) > (double)LevelBox_max_z(level_box)))
	{
		box = level_box;
		box_max = box + 0xCu;
		box_min = box;
		f0 = x87_round(FLOAT_AT(box_max) - (double)LevelBox_min_x(box_min));
		f1 = x87_round(FLOAT_AT(box_max + 4u) - (double)LevelBox_min_y(box_min));
		f2 = x87_round(FLOAT_AT(box_max + 8u) - (double)LevelBox_min_z(box_min));
		f0 = x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
		stack_24 = float_to_bits((float)f0);
		if (f0 >= 0.0001f)
		{
			vcBoxCenter(level_box, frame + 0xCu);
			vcTransformPoint(frame, rotation_2, frame + 0xCu, position_2);
			level_box = g_edx;
		}
	}
	else
		stack_24 = 0xBF800000u;
	eax = vcSceneObject_hit_bounds_entry(object);
	if (eax != 0u)
	{
		vcQuadtreeMove(vcSceneHitTree, eax, frame, stack_24, &eax, &level_box);
		f0 = x87_float(stack_24);
		t1 = 0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 < t1)
			vcSceneObject_hit_bounds_entry(object) = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		*p_edx = level_box;
		return;
	}
	f0 = x87_float(stack_24);
	t2 = 0.0001f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (!(f0 >= t2))
	{
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		*p_edx = level_box;
		return;
	}
	radius_bits = stack_24;
	vcQuadtreeInsert(vcSceneHitTree, frame, radius_bits, object, &vc_quadtree_entry, &radius_bits);
	vcSceneObject_hit_bounds_entry(object) = vc_quadtree_entry;
	g_esp = g_esp + 0x18u;
	*p_eax = vc_quadtree_entry;
	*p_edx = radius_bits;
}

/* Inserts the object's bounds into the scene tree with vcSceneObjectInsertBounds and its hit bounds with
   vcSceneObjectInsertHitBounds, skipping each when the object's flags at +0x90 already have bit 2 or bit
   4 set. */
void SceneObjectInsertBoundsAndHitBounds(uint32_t object, uint32_t rotation, uint32_t position, uint32_t *p_eax, uint32_t *p_edx)
{
	uint8_t flags = 0;
	uint32_t position_2 = 0, rotation_2 = 0, vc_scene_object = 0;

	rotation_2 = rotation;
	vc_scene_object = object;
	flags = (uint8_t)vcSceneObject_flags(vc_scene_object);
	position_2 = position;
	if ((flags & 4u) == 0u)
	{
		g_esi = vc_scene_object;
		x86_call(vcSceneObjectInsertBounds_entry, 0x0011A6D2u, 2, rotation_2, position_2);
		*p_eax = g_eax;
		*p_edx = g_edx;
	}
	if ((flags & 0x10u) == 0u)
		vcSceneObjectInsertHitBounds(vc_scene_object, rotation_2, position_2, p_eax, p_edx);
}

typedef volatile struct
{
	float at_0[3];
	float radius;
} SceneBoundsTreeGiveLight_Locals;

/* Resolves an object handle through vcObjectCacheHandle and vcClassByType and hands the object's bounds
   (fields at +0xC..+0x18) to SceneBoundsTreeNodeGiveLight with vcSceneBoundsTree, passing 0 when bit 4
   of the flags byte at +0x24 is set and 1 otherwise. */
uint32_t SceneBoundsTreeGiveLight(uint32_t handle)
{
	SceneBoundsTreeGiveLight_Locals *local = NULL;
	uint32_t frame = 0, nodes = 0, result = 0, vc_class = 0, vc_light = 0, vc_light_handle = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (SceneBoundsTreeGiveLight_Locals *)XBOX_PTR(frame);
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
	local->at_0[0] = Vector3_x(vcLight_position_VA(vc_light));
	local->at_0[1] = Vector3_y(vcLight_position_VA(vc_light));
	local->at_0[2] = Vector3_z(vcLight_position_VA(vc_light));
	local->radius = vcLight_radius(vc_light);
	t1 = ((uint8_t)vcLight_flags(vc_light)) & 4u;
	nodes = vcQuadtree_nodes(vcSceneBoundsTree);
	if (t1 == 0u)
	{
		result = SceneBoundsTreeNodeGiveLight(nodes, frame, vc_light_handle, 1u);
		g_esp = g_esp + 0x10u;
		return result;
	}
	result = SceneBoundsTreeNodeGiveLight(nodes, frame, vc_light_handle, 0u);
	g_esp = g_esp + 0x10u;
	return result;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;    /* into Ray, at 0xC */
} SceneHitTreeFindNearestHit_Locals;

/* Walks vcSceneHitTree through SceneHitTreeNodeFindNearestHit to find the nearest hit within a maximum
   distance, writes the hit point into the output, and returns 1 on a hit or 0 when the nearest distance
   is not less than the limit. */
void SceneHitTreeFindNearestHit(uint32_t ray, uint32_t filter, uint32_t hit, uint32_t *p_eax, uint32_t *p_ecx)
{
	SceneHitTreeFindNearestHit_Locals *local = NULL;
	uint32_t frame = 0, hit_point = 0, ray_2 = 0, ray_3 = 0, ray_direction = 0, scene_hit_query = 0, scene_hit_query_3 = 0, vc_quadtree = 0;
	uint32_t ray_5 = 0;
	float hit_distance = 0;
	float length = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (SceneHitTreeFindNearestHit_Locals *)XBOX_PTR(frame);
	ray_5 = ray;
	scene_hit_query = hit;
	ray_2 = ray;
	length = Ray_length(ray_2);
	local->at_0 = 0u;
	SceneHitQuery_hit_object(scene_hit_query) = 0u;
	local->at_4.f = length;
	vc_quadtree = vcSceneHitTree;
	scene_hit_query_3 = filter;
	SceneHitQuery_hit_distance(scene_hit_query) = 3.4028235e+38f;
	vc_quadtree = SceneHitTreeNodeFindNearestHit(vc_quadtree, vcQuadtree_nodes(vc_quadtree), ray_2, scene_hit_query_3, scene_hit_query, frame);
	if (!((double)SceneHitQuery_hit_distance(scene_hit_query) < x87_float(local->at_4.u)))
	{
		*p_eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_ecx = vc_quadtree;
		return;
	}
	hit_distance = SceneHitQuery_hit_distance(scene_hit_query);
	local->at_8 = ray_2 + 0xCu;
	local->at_4.u = scene_hit_query + 0x20u;
	ray_direction = local->at_8;
	ray_3 = ray_5;
	hit_point = local->at_4.u;
	t1 = x87_round(FLOAT_AT(ray_direction + 8u) * hit_distance);
	t2 = x87_round(x87_round(FLOAT_AT(ray_direction) * hit_distance) + (double)Ray_origin(ray_3)[0]);
	t3 = x87_round(x87_round(FLOAT_AT(ray_direction + 4u) * hit_distance) + (double)Ray_origin(ray_3)[1]);
	MEMF(hit_point + 8u) = (float)x87_round(t1 + (double)Ray_origin(ray_3)[2]);
	MEMF(hit_point) = (float)t2;
	MEMF(hit_point + 4u) = (float)t3;
	*p_eax = 1u;
	g_esp = g_esp + 0xCu;
	*p_ecx = ray_3;
}

/* Forwards its arguments to SceneHitTreeFindNearestHit to perform a scene hit-tree raycast. */
void SceneHitTreeRaycast(uint32_t ray, uint32_t filter, uint32_t hit, uint32_t *p_eax, uint32_t *p_ecx)
{
	SceneHitTreeFindNearestHit(ray, filter, hit, p_eax, p_ecx);
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t centre_z;
	float at_C;
	uint32_t at_10[3];
	uint32_t direction;    /* into SceneSweep, at 0x30 */
	uint8_t gap_20[12];
	float at_2C[3];
	uint8_t gap_38[12];
	float at_44[3];
	uint8_t gap_50[24];
	float at_68[3];
	uint8_t gap_74[24];
	uint32_t at_8C[2];
} SceneHitTreeSweepSphere_Locals;

/* Tests a ray against vcSceneHitTree with BoundingSphereMerge, RayPlaneIntersect and Vector3DotProduct,
   recursing through the tree and returning 1 with the hit position and normal when it hits. */
uint32_t SceneHitTreeSweepSphere(uint32_t trace, uint32_t hit_position)
{
	SceneHitTreeSweepSphere_Locals *local = NULL;
	bool L_11ADF9 = false;
	uint32_t centre_y = 0, centre_z = 0, direction = 0, direction_3 = 0, eax = 0, ebx = 0, frame = 0, hit_face = 0, hit_object = 0, ignored = 0, inside = 0, movement = 0, object_record = 0, push = 0, scene_sweep = 0, scene_sweep_4 = 0, scene_sweep_5 = 0, scene_sweep_6 = 0, vc_quadtree = 0, vector3 = 0, vector3_4 = 0;
	uint32_t stack_D4 = 0, hit_position_2 = 0, trace_2 = 0;
	float scale = 0;
	float hit_point = 0, position = 0, position_2 = 0, radius = 0, y = 0, z = 0;
	double dot = 0, f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, length = 0, y_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xD0u;
	frame = g_esp;
	local = (SceneHitTreeSweepSphere_Locals *)XBOX_PTR(frame);
	trace_2 = trace;
	hit_position_2 = hit_position;
	scene_sweep = trace;
	movement = scene_sweep + 0x10u;
	direction = scene_sweep + 0x30u;
	length = Vector3NormalizeReturnLength(direction, movement);
	SceneSweep_length(scene_sweep) = (float)length;
	if (length <= 0.001f)
	{
		g_esp = g_esp + 0xD0u;
		return 0u;
	}
	scene_sweep_4 = trace_2;
	vector3 = movement;
	centre_y = frame + 0x10u;
	f1 = x87_round((double)SceneSweep_position(scene_sweep_4)[1] + (double)Vector3_y(vector3));
	t1 = x87_round((double)SceneSweep_position(scene_sweep_4)[2] + (double)Vector3_z(vector3));
	MEMF(centre_y) = (float)x87_round((double)SceneSweep_position(scene_sweep_4)[0] + (double)Vector3_x(vector3));
	MEMF(centre_y + 4u) = (float)f1;
	MEMF(centre_y + 8u) = (float)t1;
	radius = SceneSweep_radius(scene_sweep);
	eax = local->at_10[1];
	local->at_0[0] = local->at_10[0];
	local->at_C = radius;
	centre_z = local->at_10[2];
	ebx = 0u;
	SceneSweep_hit_distance(scene_sweep) = 3.4028235e+38f;
	SceneSweep_depth(scene_sweep) = -1.0;
	SceneSweep_hit_object(scene_sweep) = 0u;
	SceneSweep_inside(scene_sweep) = 0u;
	local->at_0[1] = eax;
	local->centre_z = centre_z;
	BoundingSphereMerge(frame, scene_sweep);
	vc_quadtree = vcSceneHitTree;
	local->at_C = (float)x87_round((double)local->at_C + 0.002f);
	SceneHitTreeNodeSweepSphere(vcQuadtree_nodes(vc_quadtree), scene_sweep, frame, 0u);
	hit_object = SceneSweep_hit_object(scene_sweep);
	hit_face = SceneSweep_hit_face(scene_sweep);
	SceneSweep_skip_object(scene_sweep) = hit_object;
	SceneSweep_skip_face(scene_sweep) = hit_face;
	if (hit_object == 0u)
	{
		f0 = x87_round((double)SceneSweep_length(scene_sweep) - 0.001f);
		if (!(0.0f > f0))
			stack_D4 = float_to_bits((float)f0);
		else
			stack_D4 = ebx;
		direction_3 = direction;
		scene_sweep_5 = trace_2;
		scene_sweep_6 = trace_2;
		t2 = x87_round(x87_round(FLOAT_AT(direction_3) * x87_float(stack_D4)) + (double)SceneSweep_position(scene_sweep_5)[0]);
		t3 = x87_round(x87_round(FLOAT_AT(direction_3 + 4u) * x87_float(stack_D4)) + (double)SceneSweep_position(scene_sweep_5)[1]);
		SceneSweep_position(scene_sweep_6)[2] = (float)x87_round(x87_round(FLOAT_AT(direction_3 + 8u) * x87_float(stack_D4)) + (double)SceneSweep_position(scene_sweep_5)[2]);
		SceneSweep_position(scene_sweep_6)[0] = (float)t2;
		SceneSweep_position(scene_sweep_6)[1] = (float)t3;
		g_esp = g_esp + 0xD0u;
		return 0u;
	}
	object_record = x86_icall(MEM32((hit_object >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011AC33u, 0x0011AC3Au, 1, hit_object);
	if ((MEM8(object_record + 0x90u) & 0x20u) == 0u)
	{
		inside = SceneSweep_inside(scene_sweep);
		if (inside == ebx)
		{
			if (!((double)SceneSweep_hit_distance(scene_sweep) > 0.001f))
			{
				if (inside == ebx)
				{
					local->direction = direction;
					direction_3 = local->direction;
					vector3_4 = movement;
					y_2 = x87_round(FLOAT_AT(direction_3 + 4u) * x87_float(0xBB03126Fu));
					t4 = x87_round(FLOAT_AT(direction_3 + 8u) * x87_float(0xBB03126Fu));
					Vector3_x(vector3_4) = (float)x87_round(FLOAT_AT(direction_3) * x87_float(0xBB03126Fu));
					Vector3_y(vector3_4) = (float)y_2;
					Vector3_z(vector3_4) = (float)t4;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				L_11ADF9 = true;
			}
			if (!L_11ADF9)
			{
				VectorScaleAdd(scene_sweep, scene_sweep, direction, float_to_bits((float)x87_round((double)SceneSweep_hit_distance(scene_sweep) - 0.001f)));
				if (hit_position_2 == ebx)
				{
					Vector3_x(movement) = 0.0f;
					Vector3_y(SceneSweep_movement_VA(scene_sweep)) = 0.0f;
					Vector3_z(SceneSweep_movement_VA(scene_sweep)) = 0.0f;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				hit_point = SceneSweep_hit_point(scene_sweep)[0];
				local->at_2C[1] = SceneSweep_hit_point(scene_sweep)[1];
				local->at_2C[0] = hit_point;
				local->at_2C[2] = SceneSweep_hit_point(scene_sweep)[2];
				VectorSubtract(frame + 0x20u, scene_sweep, scene_sweep + 0x44u);
				VectorNormalize(frame + 0x20u, &ignored, &ignored64);
				dot = Vector3DotProduct(frame + 0x20u, direction);
				if (!(dot < -0.98f))
				{
					VectorScaleAdd(frame + 0x50u, frame + 0x2Cu, direction, float_to_bits((float)x87_round((double)SceneSweep_length(scene_sweep) - (double)SceneSweep_hit_distance(scene_sweep))));
					VectorScale(frame + 0x5Cu, frame + 0x20u, 0xBF800000u);
					f0_2 = RayPlaneIntersect(frame + 0x50u, frame + 0x20u, frame + 0x2Cu, frame + 0x5Cu);
					if (f0_2 < 0.0f)
						f0_2 = 0.0f;
					VectorScaleAdd(frame + 0x38u, frame + 0x50u, frame + 0x20u, float_to_bits((float)x87_round(f0_2 + 0.002f)));
					VectorSubtract(frame + 0x44u, frame + 0x38u, scene_sweep + 0x44u);
					y = local->at_44[1];
					z = local->at_44[2];
					Vector3_x(movement) = local->at_44[0];
					Vector3_y(SceneSweep_movement_VA(scene_sweep)) = y;
					Vector3_z(SceneSweep_movement_VA(scene_sweep)) = z;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				Vector3_x(movement) = 0.0f;
				Vector3_y(SceneSweep_movement_VA(scene_sweep)) = 0.0f;
				Vector3_z(SceneSweep_movement_VA(scene_sweep)) = 0.0f;
				g_esp = g_esp + 0xD0u;
				return 1u;
			}
		}
		if ((uint32_t)SceneHitTreeSweepRetrying != ebx)
		{
			local->direction = direction;
			direction_3 = local->direction;
			vector3_4 = movement;
			y_2 = x87_round(FLOAT_AT(direction_3 + 4u) * x87_float(0xBB03126Fu));
			t4 = x87_round(FLOAT_AT(direction_3 + 8u) * x87_float(0xBB03126Fu));
			Vector3_x(vector3_4) = (float)x87_round(FLOAT_AT(direction_3) * x87_float(0xBB03126Fu));
			Vector3_y(vector3_4) = (float)y_2;
			Vector3_z(vector3_4) = (float)t4;
			g_esp = g_esp + 0xD0u;
			return 1u;
		}
		scale = (float)x87_round((double)SceneSweep_depth(scene_sweep) + 0.002f);
		x86_rep_movs32(frame + 0x68u, scene_sweep, 0x1Au);
		local->at_8C[0] = 0xFFFFFFFFu;
		local->at_8C[1] = ebx;
		VectorSubtract(frame + 0x78u, scene_sweep, scene_sweep + 0x44u);
		VectorNormalize(frame + 0x78u, &ignored, &ignored64);
		VectorScale(frame + 0x78u, frame + 0x78u, float_to_bits(scale));
		SceneHitTreeSweepRetrying = 1u;
		SceneHitTreeSweepSphere(frame + 0x68u, 1u);
		SceneHitTreeSweepRetrying = ebx;
		VectorSubtract(frame + 0x38u, frame + 0x68u, scene_sweep);
		push = scene_sweep + 0x58u;
		VectorAdd(push, push, frame + 0x38u);
		position = local->at_68[0];
		position_2 = local->at_68[2];
		SceneSweep_position(scene_sweep)[1] = local->at_68[1];
		SceneSweep_position(scene_sweep)[0] = position;
		SceneSweep_position(scene_sweep)[2] = position_2;
		g_esp = g_esp + 0xD0u;
		return 1u;
	}
	VectorScaleAdd(movement, movement, direction, float_to_bits((float)-x87_round((double)SceneSweep_hit_distance(scene_sweep) + 0.001f)));
	VectorScaleAdd(scene_sweep, scene_sweep, direction, float_to_bits((float)x87_round((double)SceneSweep_hit_distance(scene_sweep) + 0.001f)));
	g_esp = g_esp + 0xD0u;
	return 1u;
}

/* Casts a ray against the scene hit tree by forwarding its arguments and output registers to
   SceneHitTreeSweepSphere. */
uint32_t SceneSweepSphere(uint32_t trace, uint32_t hit_position)
{
	return SceneHitTreeSweepSphere(trace, hit_position);
}

/* Sets a scene object's transform and bounds from a new transform: runs its class's own callback,
   inserts its bounds and hit bounds unless it is marked off (vcSceneObjectInsertBounds,
   vcSceneObjectInsertHitBounds), copies the transform in, places it in its parent when asked
   (vcSceneObjectPlaceInParent) and does the same for each of its children (ObjectUpdateWorldTransform).
   vcSceneObjectRefresh and SceneObjectSetTransform call it. */
uint32_t SceneObjectUpdateTransformAndChildren(uint32_t handle, uint32_t object, uint32_t rotation, uint32_t position, uint32_t place_in_parent)
{
	uint8_t flag_bits = 0;
	uint32_t child_handle = 0, child_object = 0, child_record = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, matrix3x3 = 0, moved_callback = 0, parent_3 = 0, parent_object = 0, result = 0, vc_scene_object = 0, vector3 = 0;
	uint32_t object_3 = 0, flag_bits_2 = 0;

	object_3 = object;
	vector3 = position;
	handle_2 = handle;
	moved_callback = MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_moved_VA(vcSceneObjectTypes_VA));
	matrix3x3 = rotation;
	if (moved_callback != 0u)
		x86_icall(moved_callback, 0x0011CA69u, 0x0011CA6Bu, 3, handle_2, matrix3x3, vector3);
	vc_scene_object = object_3;
	flag_bits = (uint8_t)vcSceneObject_flags(vc_scene_object);
	flag_bits_2 = flag_bits;
	if ((flag_bits & 4u) == 0u)
	{
		g_esi = vc_scene_object;
		x86_call(vcSceneObjectInsertBounds_entry, 0x0011CA87u, 2, matrix3x3, vector3);
		flag_bits = (uint8_t)flag_bits_2;
	}
	if ((flag_bits & 0x10u) == 0u)
		vcSceneObjectInsertHitBounds(vc_scene_object, matrix3x3, vector3, &ignored, &ignored_2);
	vcSceneObject_rotation(vc_scene_object)[0] = Matrix3x3_xx(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[1] = Matrix3x3_xy(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[2] = Matrix3x3_xz(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[3] = Matrix3x3_yx(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[4] = Matrix3x3_yy(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[5] = Matrix3x3_yz(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[6] = Matrix3x3_zx(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[7] = Matrix3x3_zy(matrix3x3);
	vcSceneObject_rotation(vc_scene_object)[8] = Matrix3x3_zz(matrix3x3);
	Vector3_x(vcSceneObject_position_VA(vc_scene_object)) = Vector3_x(vector3);
	result = place_in_parent;
	Vector3_y(vcSceneObject_position_VA(vc_scene_object)) = Vector3_y(vector3);
	Vector3_z(vcSceneObject_position_VA(vc_scene_object)) = Vector3_z(vector3);
	if (result != 0u)
	{
		parent_3 = vcSceneObject_parent(vc_scene_object);
		if (parent_3 != 0u)
		{
			parent_object = x86_icall(MEM32((parent_3 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CAFCu, 0x0011CB03u, 1, parent_3);
			result = vcSceneObjectPlaceInParent(vc_scene_object, parent_object, vcSceneObject_parent(vc_scene_object));
		}
	}
	child_handle = vcSceneObject_first_child(vc_scene_object);
	if (child_handle != 0u)
	{
		do
		{
			child_record = x86_icall(MEM32((child_handle >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB29u, 0x0011CB30u, 1, child_handle);
			child_object = child_record;
			ObjectUpdateWorldTransform(child_object, vc_scene_object, handle_2);
			result = SceneObjectUpdateTransformAndChildren(child_handle, child_object, child_object, child_object + 0x24u, 0u);
			child_handle = MEM32(child_object + 0xA8u);
		} while (child_handle != 0u);
	}
	return result;
}

/* Creates a scene object of the type in arg0 through the class vtable slot, optionally initializes it
   with SceneObjectUpdateTransformAndChildren and, when arg2 is nonzero, passes it to
   vcSceneObjectPassFlags. */
uint32_t vcSceneObjectRefresh(uint32_t handle, uint32_t initialize, uint32_t pass_flags)
{
	uint32_t got_object = 0, handle_2 = 0, result = 0, scene_object = 0;
	uint32_t pass_flags_2 = 0;

	pass_flags_2 = pass_flags;
	handle_2 = handle;
	got_object = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB6Fu, 0x0011CB76u, 1, handle_2);
	scene_object = got_object;
	if (initialize != 0u)
		SceneObjectUpdateTransformAndChildren(handle_2, scene_object, scene_object, scene_object + 0x24u, 0u);
	result = pass_flags_2;
	if (result != 0u)
	{
		g_eax = result;
		vcSceneObjectPassFlags(handle_2, scene_object);
	}
	return result;
}

/* Puts a scene object where the matrix and the position say: runs its class's hook, inserts its bounds
   and hit bounds, copies the nine and three words in, places it in its parent and repeats for its
   children. */
uint32_t SceneObjectSetTransform(uint32_t handle, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, handle_2 = 0, position_2 = 0, rotation = 0;

	handle_2 = handle;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CBBEu, 0x0011CBC5u, 1, handle_2);
	position_2 = position;
	rotation = matrix;
	return SceneObjectUpdateTransformAndChildren(handle_2, eax, rotation, position_2, 1u);
}

void SceneObjectGetWorldTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectGetWorldTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneObjectLeaveBoundsTree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneObjectLeaveBoundsTree(g_ecx, g_ebx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneObjectEnterBoundsTree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneObjectEnterBoundsTree(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneObjectSetCollisionGroups_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneObjectSetCollisionGroups(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneBoundsTreeNodeQueueDraws_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneBoundsTreeNodeQueueDraws(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneBoundsTreeQueueDraws_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneBoundsTreeQueueDraws(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneBoundsTreeNodeGiveLight_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneBoundsTreeNodeGiveLight(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneHitTreeNodeFindNearestHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ecx = SceneHitTreeNodeFindNearestHit(g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneHitTreeNodeSweepSphere_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneHitTreeNodeSweepSphere(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneBoundsTreeInsertObjects_entry(void)
{
	g_edx = SceneBoundsTreeInsertObjects(g_edx, ARG32(0));
	g_esp += 4u;
}

void SceneHitTreeInsertObjects_entry(void)
{
	g_edx = SceneHitTreeInsertObjects(g_edx, ARG32(0));
	g_esp += 4u;
}

void SceneTreesRebuild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneTreesRebuild(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneObjectPlaceInParent_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneObjectPlaceInParent(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectUpdateWorldTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectUpdateWorldTransform(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneObjectInsertHitBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcSceneObjectInsertHitBounds(g_esi, ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SceneObjectInsertBoundsAndHitBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SceneObjectInsertBoundsAndHitBounds(ARG32(0), ARG32(1), ARG32(2), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void SceneBoundsTreeGiveLight_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneBoundsTreeGiveLight(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneHitTreeFindNearestHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SceneHitTreeFindNearestHit(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SceneHitTreeRaycast_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SceneHitTreeRaycast(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SceneHitTreeSweepSphere_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneHitTreeSweepSphere(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneSweepSphere_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneSweepSphere(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectUpdateTransformAndChildren_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectUpdateTransformAndChildren(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcSceneObjectRefresh_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcSceneObjectRefresh(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectSetTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneObjectSetTransform(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
