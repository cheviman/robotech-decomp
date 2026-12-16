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
	uint32_t eax = 0, edi = 0, handle_2 = 0, matrix3x3 = 0, parent_handle_2 = 0, vc_scene_object_type = 0, vector3 = 0;

	handle_2 = handle;
	vc_scene_object_type = (handle_2 >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	eax = x86_icall(MEM32(vc_scene_object_type + 0x20u), 0x00119246u, 0x00119249u, 1, handle_2);
	parent_handle_2 = parent_handle;
	if (parent_handle_2 == 0xFFFFFFFFu)
	{
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = MEMF(eax);
		Matrix3x3_xy(matrix3x3) = MEMF(eax + 4u);
		Matrix3x3_xz(matrix3x3) = MEMF(eax + 8u);
		Matrix3x3_yx(matrix3x3) = MEMF(eax + 0xCu);
		Matrix3x3_yy(matrix3x3) = MEMF(eax + 0x10u);
		Matrix3x3_yz(matrix3x3) = MEMF(eax + 0x14u);
		Matrix3x3_zx(matrix3x3) = MEMF(eax + 0x18u);
		Matrix3x3_zy(matrix3x3) = MEMF(eax + 0x1Cu);
		Matrix3x3_zz(matrix3x3) = MEMF(eax + 0x20u);
		vector3 = position;
		Vector3_x(vector3) = MEMF(eax + 0x24u);
		Vector3_y(vector3) = MEMF(eax + 0x28u);
		Vector3_z(vector3) = MEMF(eax + 0x2Cu);
		return;
	}
	edi = MEM32(vc_scene_object_type + 0x24u);
	if (edi == 0u)
	{
		matrix3x3 = matrix;
		Matrix3x3_xx(matrix3x3) = MEMF(eax);
		Matrix3x3_xy(matrix3x3) = MEMF(eax + 4u);
		Matrix3x3_xz(matrix3x3) = MEMF(eax + 8u);
		Matrix3x3_yx(matrix3x3) = MEMF(eax + 0xCu);
		Matrix3x3_yy(matrix3x3) = MEMF(eax + 0x10u);
		Matrix3x3_yz(matrix3x3) = MEMF(eax + 0x14u);
		Matrix3x3_zx(matrix3x3) = MEMF(eax + 0x18u);
		Matrix3x3_zy(matrix3x3) = MEMF(eax + 0x1Cu);
		Matrix3x3_zz(matrix3x3) = MEMF(eax + 0x20u);
		vector3 = position;
		Vector3_x(vector3) = MEMF(eax + 0x24u);
		Vector3_y(vector3) = MEMF(eax + 0x28u);
		Vector3_z(vector3) = MEMF(eax + 0x2Cu);
		return;
	}
	x86_icall(edi, 0x00119268u, 0x0011926Au, 4, handle_2, parent_handle_2, matrix, position);
}

typedef volatile struct
{
	uint32_t at_0;
} vcSceneObjectLeaveBoundsTree_Locals;

/* What else a scene object leaving vcSceneBoundsTree does: unless its flag 2, lets go of every object in
   the two lists two of its type's functions give. */
uint32_t vcSceneObjectLeaveBoundsTree(uint32_t ecx, uint32_t ebx)
{
	vcSceneObjectLeaveBoundsTree_Locals *local = NULL;
	uint32_t eax = 0, edi = 0, frame = 0, i = 0, vc_scene_object_type = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (vcSceneObjectLeaveBoundsTree_Locals *)XBOX_PTR(frame);
	local->at_0 = ecx;
	vc_scene_object_type = (ebx >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	eax = x86_icall(MEM32(vc_scene_object_type + 0x20u), 0x001192F2u, 0x001192F5u, 1, ebx);
	if ((MEM8(eax + 0x90u) & 2u) != 0u)
	{
		g_esp = g_esp + 4u;
		return eax;
	}
	eax = MEM32(vc_scene_object_type + 0x14u);
	if (eax != 0u)
	{
		eax = x86_icall(eax, 0x00119312u, 0x00119314u, 2, ebx, frame);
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
	eax = MEM32(vc_scene_object_type + 0x18u);
	if (eax != 0u)
	{
		eax = x86_icall(eax, 0x0011934Du, 0x0011934Fu, 2, ebx, frame);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, surviving_count = 0, vc_scene_object_type = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (vcSceneObjectEnterBoundsTree_Locals *)XBOX_PTR(frame);
	stack = arg0;
	ecx = arg0;
	esi = 0u;
	vc_scene_object_type = (ecx >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	local->at_0 = 0u;
	local->at_4 = 0u;
	edi = 0u;
	local->at_8 = 0u;
	local->at_C = 0u;
	eax = x86_icall(MEM32(vc_scene_object_type + 0x20u), 0x001193BFu, 0x001193C2u, 1, ecx);
	ebx = eax;
	eax = (eax & ~0xFFu) | MEM8(ebx + 0x90u);
	if ((eax & 2u) != 0u)
	{
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = MEM32(vc_scene_object_type + 0x14u);
	if (eax != 0u)
	{
		eax = x86_icall(eax, 0x001193E6u, 0x001193E8u, 2, stack, frame);
		edi = eax;
	}
	ebp = MEM32(vc_scene_object_type + 0x18u);
	if (ebp != 0u)
	{
		eax = x86_icall(ebp, 0x001193FEu, 0x00119400u, 2, stack, frame + 4u);
		esi = eax;
	}
	if (edi != 0u || esi != 0u)
	{
		ebp = MEM32(ebx + 0xB4u);
		surviving_count = ObjectArrayFilterValidObjects(edi, local->at_0, ebp);
		stack = surviving_count;
		surviving_count = ObjectArrayFilterValidObjects(esi, local->at_4, ebp);
		edx = local->at_4;
		ecx = stack;
		eax = SceneGraphCollectObjectsWithTransform(ebx, ebx + 0x24u, ebx + 0x60u, ebp, edi - ecx, local->at_0 + ecx * 4u, esi - surviving_count, edx + surviving_count * 4u, ecx, local->at_0, surviving_count, edx, 1u, frame + 0xCu, frame + 8u);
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
	uint32_t camera = 0, eax = 0, ecx = 0, edi = 0, esi = 0, plane = 0;
	uint32_t saved_eax = 0, object_2 = 0, stack = 0;

	stack = node;
	object_2 = object;
	camera = object;
	plane = bounds;
	edi = plane_mask;
	for (;;)
	{
		esi = stack;
		if (edi != 0x7Fu)
		{
			eax = PlaneSetClassifySphere(plane, esi + 0x1Cu, edi);
			edi = eax;
			if (edi == 0u)
				break;
		}
		eax = MEM32(esi);
		saved_eax = eax;
		if (eax != 0u)
		{
			esi = eax;
			do
			{
				eax = edi;
				if (edi != 0x7Fu)
					eax = PlaneSetClassifySphere(plane, esi, edi);
				if (eax != 0u)
				{
					ecx = MEM32(esi + 0x10u);
					zero = eax - 0x7Fu == 0u;
					camera = object_2;
					x86_icall(MEM32(MEM16(ecx + 0x9Eu) * 5u * 8u + vcSceneObjectType_draw_VA(vcSceneObjectTypes_VA)), 0x00119579u, 0x00119580u, 4, MEM32(ecx + 0x9Cu), camera, zero, esi);
				}
				esi = MEM32(esi + 0x14u);
			} while (esi != saved_eax);
			esi = stack;
		}
		eax = MEM32(esi + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, camera, plane, edi);
		eax = MEM32(esi + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, camera, plane, edi);
		eax = MEM32(esi + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, camera, plane, edi);
		eax = MEM32(esi + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		stack = eax;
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, intersection = 0, sphere_2 = 0, vc_scene_object_type = 0;
	uint32_t saved_eax = 0, stack_1FFFF4 = 0, handle_2 = 0, stack = 0;

	stack = node;
	handle_2 = handle;
	stack_1FFFF4 = inside;
	sphere_2 = sphere;
	for (;;)
	{
		ebp = stack_1FFFF4;
		esi = stack;
		if (ebp == 0u)
		{
			eax = SphereIntersectClassify(sphere_2, esi + 0x1Cu);
			if (eax == 0u)
				break;
			if (eax == 2u)
			{
				stack_1FFFF4 = 1u;
				ebp = 1u;
			}
		}
		eax = MEM32(esi);
		saved_eax = eax;
		if (eax != 0u)
		{
			ebp = eax;
			do
			{
				esi = MEM32(ebp + 0x10u);
				vc_scene_object_type = MEM16(esi + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
				if ((~(MEM32(esi + 0x90u) >> 1) & 1u) != 0u)
				{
					if (stack_1FFFF4 != 0u)
					{
						eax = MEM32(vc_scene_object_type + 0x10u);
						if (eax != 0u)
							x86_icall(eax, 0x001196F0u, 0x001196F2u, 4, MEM32(esi + 0x9Cu), 1u, sphere_2, handle_2);
					}
					else
					{
						intersection = SphereIntersectClassify(sphere_2, ebp);
						if (intersection != 0u)
						{
							ecx = MEM32(vc_scene_object_type + 0x10u);
							if (ecx != 0u)
							{
								zero = intersection - 2u == 0u;
								x86_icall(ecx, 0x001196D6u, 0x001196D8u, 4, MEM32(esi + 0x9Cu), zero, sphere_2, handle_2);
							}
						}
					}
				}
				ebp = MEM32(ebp + 0x14u);
			} while (ebp != saved_eax);
			ebp = stack_1FFFF4;
			esi = stack;
		}
		eax = MEM32(esi + 0xCu);
		if (eax == 0u)
			break;
		ebx = handle_2;
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeGiveLight(eax, sphere_2, ebx, ebp);
		eax = MEM32(esi + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeGiveLight(eax, sphere_2, ebx, ebp);
		eax = MEM32(esi + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeGiveLight(eax, sphere_2, ebx, ebp);
		esi = MEM32(esi + 0x18u);
		eax = MEM32(esi + 4u);
		if (eax == 0u)
			break;
		stack = esi;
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
	uint32_t eax = 0, ebp = 0, esi = 0, first_entry = 0, frame = 0, hit_found_2 = 0, ray_2 = 0, scene_hit_query = 0, vc_quadtree_node = 0, vc_scene_object_type = 0;
	uint32_t stack = 0, hit_found_3 = 0, filter_2 = 0, walk_flags_2 = 0, node_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (SceneHitTreeNodeFindNearestHit_Locals *)XBOX_PTR(frame);
	node_2 = node;
	walk_flags_2 = walk_flags;
	filter_2 = filter;
	hit_found_3 = hit_found;
	ebp = hit_found;
	esi = walk_flags;
	t1 = esi & 1u;
	local->at_0[0] = 0u;
	stack = t1;
	if (t1 == 0u || MEM32(ebp) == 0u)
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
				esi = MEM32(ecx + 0x10u);
				eax = MEM32(esi + 0x9Cu);
				if (eax != SceneHitQuery_ignore_a(scene_hit_query) && eax != SceneHitQuery_ignore_b(scene_hit_query))
				{
					t2 = ~(MEM32(esi + 0x90u) >> 4) & 1u;
					vc_scene_object_type = MEM16(esi + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
					local->at_C = t2;
					if (t2 != 0u && (~SceneHitQuery_layers(scene_hit_query) & MEM32(esi + 0x94u)) != 0u)
					{
						flags = 0u;
						RayIntersectSphere(ray_2, ecx, flags, frame + 0x10u, frame, &hit_found_2, &ecx);
						if (hit_found_2 != 0u || local->at_0[0] != 0u)
						{
							eax = MEM32(vc_scene_object_type + 0x1Cu);
							if (eax != 0u)
							{
								x86_icall(eax, 0x00119872u, 0x00119874u, 4, MEM32(esi + 0x9Cu), ray_2, walk_flags_2, scene_hit_query);
								ecx = g_ecx;
								if ((double)SceneHitQuery_hit_distance(scene_hit_query) < (double)Ray_length(ray_2))
								{
									Ray_length(ray_2) = SceneHitQuery_hit_distance(scene_hit_query);
									eax = hit_found_3;
									if (eax != 0u)
									{
										ecx = eax;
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
					ebp = hit_found_3;
				}
				eax = MEM32(local->at_0[1] + 0x14u);
				t3 = local->first_entry;
				local->at_0[1] = eax;
			} while (eax != t3);
			esi = walk_flags_2;
		}
		eax = MEM32(node_2 + 0xCu);
		if (eax != 0u)
		{
			ecx = stack;
			if (ecx != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, scene_hit_query, ebp);
			if (stack != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			eax = MEM32(node_2 + 0x10u);
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, scene_hit_query, ebp);
			if (stack != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			eax = MEM32(node_2 + 0x14u);
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, scene_hit_query, ebp);
			if (stack == 0u || MEM32(ebp) == 0u)
			{
				eax = MEM32(node_2 + 0x18u);
				ecx = MEM32(eax + 4u);
				if (ecx != 0u)
					ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, scene_hit_query, ebp);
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
	uint32_t eax = 0, ebp = 0, ecx = 0, esi = 0, intersection = 0, scene_sweep = 0, sphere_3 = 0, vc_scene_object_type = 0;
	uint32_t saved_eax = 0, stack_1FFFF4 = 0, sphere_4 = 0, stack = 0;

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
		ebp = stack;
		eax = MEM32(ebp);
		saved_eax = eax;
		if (eax != 0u)
		{
			ebp = eax;
			do
			{
				esi = MEM32(ebp + 0x10u);
				ecx = MEM32(esi + 0x9Cu);
				if (ecx != SceneSweep_ignore(scene_sweep))
				{
					vc_scene_object_type = MEM16(esi + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
					if ((~(MEM32(esi + 0x90u) >> 4) & 1u) != 0u && (~SceneSweep_groups_mask(scene_sweep) & MEM32(esi + 0x94u)) != 0u)
					{
						if (stack_1FFFF4 != 0u)
						{
							eax = MEM32(vc_scene_object_type + 0xCu);
							if (eax != 0u)
								x86_icall(eax, 0x00119A5Du, 0x00119A5Fu, 3, ecx, scene_sweep, sphere_4);
						}
						else
						{
							intersection = SphereIntersectClassify(sphere_4, ebp);
							if (intersection != 0u)
							{
								eax = MEM32(vc_scene_object_type + 0xCu);
								if (eax != 0u)
								{
									ecx = MEM32(esi + 0x9Cu);
									x86_icall(eax, 0x00119A5Du, 0x00119A5Fu, 3, ecx, scene_sweep, sphere_4);
								}
							}
						}
					}
				}
				ebp = MEM32(ebp + 0x14u);
			} while (ebp != saved_eax);
			ebp = stack;
		}
		eax = MEM32(ebp + 0xCu);
		if (eax == 0u)
			break;
		sphere_3 = sphere_4;
		esi = stack_1FFFF4;
		if (MEM32(eax + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(eax, scene_sweep, sphere_3, esi);
		eax = MEM32(ebp + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(eax, scene_sweep, sphere_3, esi);
		eax = MEM32(ebp + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(eax, scene_sweep, sphere_3, esi);
		eax = MEM32(ebp + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		stack = eax;
	}
}

/* Walks the scene object hierarchy and inserts each object into vcSceneBoundsTree with vcQuadtreeInsert
   using the object's position (object+0x24) and half the diagonal of its bounds box (object+0x60, or -1
   when the box is empty), storing the returned handle at object+0xB4. */
uint32_t SceneBoundsTreeInsertObjects(uint32_t edx, uint32_t node)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, vc_quadtree_entry = 0;
	uint32_t radius = 0, stack = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack = node;
	for (;;)
	{
		ebx = stack;
		ebp = MEM32(ebx);
		if (ebp != 0u)
		{
			edi = ebp;
			do
			{
				esi = MEM32(edi + 0x10u);
				ecx = esi + 0x60u;
				if (!(FLOAT_AT(esi + 0x60u) > FLOAT_AT(ecx + 0xCu)) || !(FLOAT_AT(ecx + 4u) > FLOAT_AT(ecx + 0x10u)) || !(FLOAT_AT(ecx + 8u) > FLOAT_AT(ecx + 0x14u)))
				{
					ebx = ecx + 0xCu;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					ebx = stack;
					radius = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5));
				}
				else
					radius = 0xBF800000u;
				edx = vcSceneBoundsTree;
				vcQuadtreeInsert(edx, esi + 0x24u, radius, esi, &vc_quadtree_entry, &edx);
				MEM32(esi + 0xB4u) = vc_quadtree_entry;
				edi = MEM32(edi + 0x14u);
			} while (edi != ebp);
		}
		eax = MEM32(ebx + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
			edx = SceneBoundsTreeInsertObjects(edx, eax);
		eax = MEM32(ebx + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			edx = SceneBoundsTreeInsertObjects(edx, eax);
		eax = MEM32(ebx + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			edx = SceneBoundsTreeInsertObjects(edx, eax);
		eax = MEM32(ebx + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		stack = eax;
	}
	return edx;
}

/* Walks the scene object hierarchy and inserts each object into vcSceneHitTree with vcQuadtreeInsert
   using the object's position (object+0x24) and half the diagonal of its hit box (object+0x78, or -1
   when the box is empty), storing the returned handle at object+0xB8. */
uint32_t SceneHitTreeInsertObjects(uint32_t edx, uint32_t node)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, vc_quadtree_entry = 0;
	uint32_t radius = 0, stack = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack = node;
	for (;;)
	{
		ebx = stack;
		ebp = MEM32(ebx);
		if (ebp != 0u)
		{
			edi = ebp;
			do
			{
				esi = MEM32(edi + 0x10u);
				ecx = esi + 0x78u;
				if (!(FLOAT_AT(esi + 0x78u) > FLOAT_AT(ecx + 0xCu)) || !(FLOAT_AT(ecx + 4u) > FLOAT_AT(ecx + 0x10u)) || !(FLOAT_AT(ecx + 8u) > FLOAT_AT(ecx + 0x14u)))
				{
					ebx = ecx + 0xCu;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					ebx = stack;
					radius = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5));
				}
				else
					radius = 0xBF800000u;
				edx = vcSceneHitTree;
				vcQuadtreeInsert(edx, esi + 0x24u, radius, esi, &vc_quadtree_entry, &edx);
				MEM32(esi + 0xB8u) = vc_quadtree_entry;
				edi = MEM32(edi + 0x14u);
			} while (edi != ebp);
		}
		eax = MEM32(ebx + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
			edx = SceneHitTreeInsertObjects(edx, eax);
		eax = MEM32(ebx + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			edx = SceneHitTreeInsertObjects(edx, eax);
		eax = MEM32(ebx + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			edx = SceneHitTreeInsertObjects(edx, eax);
		eax = MEM32(ebx + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		stack = eax;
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
	uint32_t ecx = 0, edx = 0, frame = 0, ignored = 0, vc_quadtree = 0, vc_quadtree_2 = 0, vc_scene_bounds_tree = 0, vc_scene_hit_tree = 0, world_size_2 = 0;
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
	ecx = frame;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = world_size_2;
	vcQuadtreeCreate(ecx, edx, ecx, 0x800u, &vc_scene_bounds_tree, &edx);
	edx = hit_levels_2;
	ecx = frame;
	vcSceneBoundsTree = vc_scene_bounds_tree;
	local->at_0[3] = world_size_3;
	vcQuadtreeCreate(ecx, edx, ecx, 0x800u, &vc_scene_hit_tree, &edx);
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
	uint32_t eax = 0, ecx = 0, frame = 0, ignored = 0, out_vector = 0, parent_slot = 0, position_2 = 0, position_3 = 0, vc_scene_object = 0, vc_scene_object_4 = 0, vc_scene_object_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0;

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
		eax = vcSceneObject_flags(vc_scene_object);
		if ((int8_t)(eax >> 8) >= 0)
		{
			position_2 = vc_scene_object + 0x24u;
			ecx = frame + 0xCu;
			eax = frame;
			f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			Matrix3x3MultiplyVectorTransposed(vc_scene_object + 0x54u, frame + 0x18u, frame, &eax, &ignored);
		}
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	vc_scene_object_4 = parent;
	if (((vcSceneObject_flags(vc_scene_object) >> 8) & 0x40u) == 0u)
		Matrix3x3MultiplyTransposeLeft(vc_scene_object + 0x30u, vc_scene_object_4, vc_scene_object);
	eax = vcSceneObject_flags(vc_scene_object);
	if ((int8_t)(eax >> 8) < 0)
	{
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	position_2 = vc_scene_object + 0x24u;
	position_3 = vc_scene_object_4 + 0x24u;
	eax = frame;
	f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(position_3 + 4u));
	t2 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(position_3 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) - FLOAT_AT(position_3));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0, vc_quadtree_entry = 0;
	uint32_t stack_24 = 0, position_2 = 0, rotation_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	rotation_2 = rotation;
	position_2 = position;
	edx = object + 0x78u;
	if (!((double)vcSceneObject_hit_bounds_min(object)[0] > FLOAT_AT(edx + 0xCu)) || !(FLOAT_AT(edx + 4u) > FLOAT_AT(edx + 0x10u)) || !(FLOAT_AT(edx + 8u) > FLOAT_AT(edx + 0x14u)))
	{
		eax = edx;
		ebx = eax + 0xCu;
		ecx = eax;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		f0 = x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5);
		stack_24 = float_to_bits((float)f0);
		if (f0 >= 0.0001f)
		{
			vcBoxCenter(edx, frame + 0xCu);
			vcTransformPoint(frame, rotation_2, frame + 0xCu, position_2);
			edx = g_edx;
		}
	}
	else
		stack_24 = 0xBF800000u;
	eax = vcSceneObject_hit_bounds_entry(object);
	if (eax != 0u)
	{
		vcQuadtreeMove(vcSceneHitTree, eax, frame, stack_24, &eax, &edx);
		f0 = x87_float(stack_24);
		t1 = 0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 < t1)
			vcSceneObject_hit_bounds_entry(object) = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	f0 = x87_float(stack_24);
	t2 = 0.0001f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (!(f0 >= t2))
	{
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	edx = stack_24;
	vcQuadtreeInsert(vcSceneHitTree, frame, edx, object, &vc_quadtree_entry, &edx);
	vcSceneObject_hit_bounds_entry(object) = vc_quadtree_entry;
	g_esp = g_esp + 0x18u;
	*p_eax = vc_quadtree_entry;
	*p_edx = edx;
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
	uint32_t at_0[4];
} SceneBoundsTreeGiveLight_Locals;

/* Resolves an object handle through vcObjectCacheHandle and vcClassByType and hands the object's bounds
   (fields at +0xC..+0x18) to SceneBoundsTreeNodeGiveLight with vcSceneBoundsTree, passing 0 when bit 4
   of the flags byte at +0x24 is set and 1 otherwise. */
uint32_t SceneBoundsTreeGiveLight(uint32_t handle)
{
	SceneBoundsTreeGiveLight_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, frame = 0, handle_2 = 0, nodes = 0, vc_class = 0;
	uint8_t t1 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (SceneBoundsTreeGiveLight_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ecx = 0u;
		else
		{
			vc_class = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = ecx;
		}
	}
	else
		ecx = vcObjectCacheData;
	local->at_0[0] = MEM32(ecx + 0xCu);
	local->at_0[1] = MEM32(ecx + 0x10u);
	local->at_0[2] = MEM32(ecx + 0x14u);
	local->at_0[3] = MEM32(ecx + 0x18u);
	t1 = MEM8(ecx + 0x24u) & 4u;
	nodes = vcQuadtree_nodes(vcSceneBoundsTree);
	if (t1 == 0u)
	{
		eax = SceneBoundsTreeNodeGiveLight(nodes, frame, handle_2, 1u);
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = SceneBoundsTreeNodeGiveLight(nodes, frame, handle_2, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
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
	uint32_t eax = 0, ebx = 0, frame = 0, ray_2 = 0, ray_3 = 0, scene_hit_query = 0, scene_hit_query_3 = 0, vc_quadtree = 0;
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
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = vc_quadtree;
		return;
	}
	hit_distance = SceneHitQuery_hit_distance(scene_hit_query);
	local->at_8 = ray_2 + 0xCu;
	local->at_4.u = scene_hit_query + 0x20u;
	ebx = local->at_8;
	ray_3 = ray_5;
	eax = local->at_4.u;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * hit_distance);
	t2 = x87_round(x87_round(FLOAT_AT(ebx) * hit_distance) + (double)Ray_origin(ray_3)[0]);
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * hit_distance) + (double)Ray_origin(ray_3)[1]);
	MEMF(eax + 8u) = (float)x87_round(t1 + (double)Ray_origin(ray_3)[2]);
	MEMF(eax) = (float)t2;
	MEMF(eax + 4u) = (float)t3;
	eax = 1u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ray_3;
}

/* Forwards its arguments to SceneHitTreeFindNearestHit to perform a scene hit-tree raycast. */
void SceneHitTreeRaycast(uint32_t ray, uint32_t filter, uint32_t hit, uint32_t *p_eax, uint32_t *p_ecx)
{
	SceneHitTreeFindNearestHit(ray, filter, hit, p_eax, p_ecx);
}

typedef volatile struct
{
	uint32_t at_0[3];
	float at_C;
	uint32_t at_10[3];
	uint32_t direction;    /* into SceneSweep, at 0x30 */
	uint8_t gap_20[12];
	float at_2C[3];
	uint8_t gap_38[12];
	uint32_t at_44;
	float at_48[2];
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
	uint32_t direction = 0, direction_3 = 0, eax = 0, ebx = 0, ecx = 0, frame = 0, hit_face = 0, hit_object = 0, ignored = 0, inside = 0, movement = 0, movement_2 = 0, movement_3 = 0, push = 0, scene_sweep = 0, scene_sweep_4 = 0, scene_sweep_5 = 0, scene_sweep_6 = 0, vc_quadtree = 0;
	uint32_t stack_D4 = 0, hit_position_2 = 0, trace_2 = 0;
	float scale = 0;
	float hit_point = 0, movement_4 = 0, movement_5 = 0, position = 0, position_2 = 0, radius = 0;
	double dot = 0, f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, length = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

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
	movement_2 = movement;
	eax = frame + 0x10u;
	f1 = x87_round((double)SceneSweep_position(scene_sweep_4)[1] + FLOAT_AT(movement_2 + 4u));
	t1 = x87_round((double)SceneSweep_position(scene_sweep_4)[2] + FLOAT_AT(movement_2 + 8u));
	MEMF(eax) = (float)x87_round((double)SceneSweep_position(scene_sweep_4)[0] + FLOAT_AT(movement_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	radius = SceneSweep_radius(scene_sweep);
	eax = local->at_10[1];
	local->at_0[0] = local->at_10[0];
	local->at_C = radius;
	ecx = local->at_10[2];
	ebx = 0u;
	SceneSweep_hit_distance(scene_sweep) = 3.4028235e+38f;
	SceneSweep_depth(scene_sweep) = -1.0;
	SceneSweep_hit_object(scene_sweep) = 0u;
	SceneSweep_inside(scene_sweep) = 0u;
	local->at_0[1] = eax;
	local->at_0[2] = ecx;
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
	eax = x86_icall(MEM32((hit_object >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011AC33u, 0x0011AC3Au, 1, hit_object);
	if ((MEM8(eax + 0x90u) & 0x20u) == 0u)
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
					movement_3 = movement;
					f1 = x87_round(FLOAT_AT(direction_3 + 4u) * x87_float(0xBB03126Fu));
					t4 = x87_round(FLOAT_AT(direction_3 + 8u) * x87_float(0xBB03126Fu));
					MEMF(movement_3) = (float)x87_round(FLOAT_AT(direction_3) * x87_float(0xBB03126Fu));
					MEMF(movement_3 + 4u) = (float)f1;
					MEMF(movement_3 + 8u) = (float)t4;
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
					MEM32(movement) = ebx;
					SceneSweep_movement(scene_sweep)[1] = 0.0f;
					SceneSweep_movement(scene_sweep)[2] = 0.0f;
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
					movement_4 = local->at_48[0];
					movement_5 = local->at_48[1];
					MEM32(movement) = local->at_44;
					SceneSweep_movement(scene_sweep)[1] = movement_4;
					SceneSweep_movement(scene_sweep)[2] = movement_5;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				MEM32(movement) = ebx;
				SceneSweep_movement(scene_sweep)[1] = 0.0f;
				SceneSweep_movement(scene_sweep)[2] = 0.0f;
				g_esp = g_esp + 0xD0u;
				return 1u;
			}
		}
		if ((uint32_t)SceneHitTreeSweepRetrying != ebx)
		{
			local->direction = direction;
			direction_3 = local->direction;
			movement_3 = movement;
			f1 = x87_round(FLOAT_AT(direction_3 + 4u) * x87_float(0xBB03126Fu));
			t4 = x87_round(FLOAT_AT(direction_3 + 8u) * x87_float(0xBB03126Fu));
			MEMF(movement_3) = (float)x87_round(FLOAT_AT(direction_3) * x87_float(0xBB03126Fu));
			MEMF(movement_3 + 4u) = (float)f1;
			MEMF(movement_3 + 8u) = (float)t4;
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
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, edi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, matrix3x3 = 0, parent_3 = 0, vc_scene_object = 0, vector3 = 0;
	uint32_t object_3 = 0, saved_eax = 0;

	object_3 = object;
	vector3 = position;
	handle_2 = handle;
	eax = MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_moved_VA(vcSceneObjectTypes_VA));
	matrix3x3 = rotation;
	if (eax != 0u)
		x86_icall(eax, 0x0011CA69u, 0x0011CA6Bu, 3, handle_2, matrix3x3, vector3);
	vc_scene_object = object_3;
	eax_2 = (uint8_t)vcSceneObject_flags(vc_scene_object);
	saved_eax = eax_2;
	if ((eax_2 & 4u) == 0u)
	{
		g_esi = vc_scene_object;
		x86_call(vcSceneObjectInsertBounds_entry, 0x0011CA87u, 2, matrix3x3, vector3);
		eax_2 = (uint8_t)saved_eax;
	}
	if ((eax_2 & 0x10u) == 0u)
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
	vcSceneObject_position(vc_scene_object)[0] = Vector3_x(vector3);
	eax = place_in_parent;
	vcSceneObject_position(vc_scene_object)[1] = Vector3_y(vector3);
	vcSceneObject_position(vc_scene_object)[2] = Vector3_z(vector3);
	if (eax != 0u)
	{
		parent_3 = vcSceneObject_parent(vc_scene_object);
		if (parent_3 != 0u)
		{
			eax = x86_icall(MEM32((parent_3 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CAFCu, 0x0011CB03u, 1, parent_3);
			eax = vcSceneObjectPlaceInParent(vc_scene_object, eax, vcSceneObject_parent(vc_scene_object));
		}
	}
	ebx = vcSceneObject_first_child(vc_scene_object);
	if (ebx != 0u)
	{
		do
		{
			eax = x86_icall(MEM32((ebx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB29u, 0x0011CB30u, 1, ebx);
			edi = eax;
			ObjectUpdateWorldTransform(edi, vc_scene_object, handle_2);
			eax = SceneObjectUpdateTransformAndChildren(ebx, edi, edi, edi + 0x24u, 0u);
			ebx = MEM32(edi + 0xA8u);
		} while (ebx != 0u);
	}
	return eax;
}

/* Creates a scene object of the type in arg0 through the class vtable slot, optionally initializes it
   with SceneObjectUpdateTransformAndChildren and, when arg2 is nonzero, passes it to
   vcSceneObjectPassFlags. */
uint32_t vcSceneObjectRefresh(uint32_t handle, uint32_t initialize, uint32_t pass_flags)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0;
	uint32_t pass_flags_2 = 0;

	pass_flags_2 = pass_flags;
	handle_2 = handle;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB6Fu, 0x0011CB76u, 1, handle_2);
	esi = eax;
	if (initialize != 0u)
		SceneObjectUpdateTransformAndChildren(handle_2, esi, esi, esi + 0x24u, 0u);
	eax = pass_flags_2;
	if (eax != 0u)
	{
		g_eax = eax;
		vcSceneObjectPassFlags(handle_2, esi);
	}
	return eax;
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
