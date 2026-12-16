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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, vc_scene_object_type = 0;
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
		eax = ObjectArrayFilterValidObjects(edi, local->at_0, ebp);
		stack = eax;
		eax = ObjectArrayFilterValidObjects(esi, local->at_4, ebp);
		edx = local->at_4;
		ecx = stack;
		eax = SceneGraphCollectObjectsWithTransform(ebx, ebx + 0x24u, ebx + 0x60u, ebp, edi - ecx, local->at_0 + ecx * 4u, esi - eax, edx + eax * 4u, ecx, local->at_0, eax, edx, 1u, frame + 0xCu, frame + 8u);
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
	uint32_t bounds_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t saved_eax = 0, saved_object = 0, stack = 0;

	stack = node;
	saved_object = object;
	ebx = object;
	bounds_2 = bounds;
	edi = plane_mask;
	for (;;)
	{
		esi = stack;
		if (edi != 0x7Fu)
		{
			eax = PlaneSetClassifySphere(bounds_2, esi + 0x1Cu, edi);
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
					eax = PlaneSetClassifySphere(bounds_2, esi, edi);
				if (eax != 0u)
				{
					ecx = MEM32(esi + 0x10u);
					zero = eax - 0x7Fu == 0u;
					ebx = saved_object;
					x86_icall(MEM32(MEM16(ecx + 0x9Eu) * 5u * 8u + vcSceneObjectType_draw_VA(vcSceneObjectTypes_VA)), 0x00119579u, 0x00119580u, 4, MEM32(ecx + 0x9Cu), ebx, zero, esi);
				}
				esi = MEM32(esi + 0x14u);
			} while (esi != saved_eax);
			esi = stack;
		}
		eax = MEM32(esi + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, ebx, bounds_2, edi);
		eax = MEM32(esi + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, ebx, bounds_2, edi);
		eax = MEM32(esi + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			SceneBoundsTreeNodeQueueDraws(eax, ebx, bounds_2, edi);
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
	uint32_t object_2 = 0;

	object_2 = object;
	return SceneBoundsTreeNodeQueueDraws(MEM32(vcSceneBoundsTree + 4u), object_2, object_2 + 0x90u, 0x40u);
}

/* Walks the scene's bounds tree from the node in arg0 for the sphere in arg1: classifies each node and
   object against it (SphereIntersectClassify, skipped once a node lies wholly inside) and calls the
   class's overlap callback of every object that is not marked off, with whether it lies wholly inside.
   SceneBoundsTreeGiveLight calls it for the object it inserts. */
uint32_t SceneBoundsTreeNodeGiveLight(uint32_t node, uint32_t sphere, uint32_t arg2, uint32_t inside)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, sphere_2 = 0, vc_scene_object_type = 0;
	uint32_t saved_eax = 0, stack_1FFFF4 = 0, saved_arg2 = 0, stack = 0;

	stack = node;
	saved_arg2 = arg2;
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
							x86_icall(eax, 0x001196F0u, 0x001196F2u, 4, MEM32(esi + 0x9Cu), 1u, sphere_2, saved_arg2);
					}
					else
					{
						eax = SphereIntersectClassify(sphere_2, ebp);
						if (eax != 0u)
						{
							ecx = MEM32(vc_scene_object_type + 0x10u);
							if (ecx != 0u)
							{
								zero = eax - 2u == 0u;
								x86_icall(ecx, 0x001196D6u, 0x001196D8u, 4, MEM32(esi + 0x9Cu), zero, sphere_2, saved_arg2);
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
		ebx = saved_arg2;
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
	uint32_t at_0[4];
} SceneHitTreeNodeFindNearestHit_Locals;

/* Descends one node of the scene hit tree: early-outs unless RayIntersectSphere hits the node sphere,
   then walks the node's object list filtering by object type against the caller's type pair and mask
   (indexing vcSceneObjectTypes_VA by MEM16(esi_2 + 0x9Eu) and testing MEM32(esi_2 + 0x90u)), invokes
   each matching object type's intersection callback via x86_icall, keeps the nearest hit by comparing
   FLOAT_AT(edi + 0x10u) with FLOAT_AT(ebx + 0x18u), and recurses into the node's child nodes at +0xC,
   +0x10, +0x14 and +0x18. */
uint32_t SceneHitTreeNodeFindNearestHit(uint32_t ecx, uint32_t node, uint32_t ray, uint32_t arg2, uint32_t filter, uint32_t hit_found)
{
	SceneHitTreeNodeFindNearestHit_Locals *local = NULL;
	uint8_t flags = 0;
	uint32_t eax = 0, ebp = 0, edi = 0, esi = 0, frame = 0, node_2 = 0, ray_2 = 0, vc_scene_object_type = 0;
	uint32_t stack = 0, saved_hit_found = 0, saved_filter = 0, saved_arg2 = 0, saved_node = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x2Cu;
	frame = g_esp;
	local = (SceneHitTreeNodeFindNearestHit_Locals *)XBOX_PTR(frame);
	saved_node = node;
	saved_arg2 = arg2;
	saved_filter = filter;
	saved_hit_found = hit_found;
	ebp = hit_found;
	esi = arg2;
	t1 = esi & 1u;
	local->at_0[0] = 0u;
	stack = t1;
	if (t1 == 0u || MEM32(ebp) == 0u)
	{
		ray_2 = ray;
		node_2 = node;
		flags = 0u;
		RayIntersectSphere(ray_2, node_2 + 0x1Cu, flags, frame + 0x10u, frame, &eax, &ecx);
		if (eax == 0u && local->at_0[0] == 0u)
		{
			g_esp = g_esp + 0x2Cu;
			return ecx;
		}
		eax = MEM32(node_2);
		edi = saved_filter;
		local->at_0[2] = eax;
		if (eax != 0u)
		{
			local->at_0[1] = eax;
			do
			{
				ecx = local->at_0[1];
				esi = MEM32(ecx + 0x10u);
				eax = MEM32(esi + 0x9Cu);
				if (eax != MEM32(edi) && eax != MEM32(edi + 4u))
				{
					t2 = ~(MEM32(esi + 0x90u) >> 4) & 1u;
					vc_scene_object_type = MEM16(esi + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
					local->at_0[3] = t2;
					if (t2 != 0u && (~MEM32(edi + 8u) & MEM32(esi + 0x94u)) != 0u)
					{
						flags = 0u;
						RayIntersectSphere(ray_2, ecx, flags, frame + 0x10u, frame, &eax, &ecx);
						if (eax != 0u || local->at_0[0] != 0u)
						{
							eax = MEM32(vc_scene_object_type + 0x1Cu);
							if (eax != 0u)
							{
								x86_icall(eax, 0x00119872u, 0x00119874u, 4, MEM32(esi + 0x9Cu), ray_2, saved_arg2, edi);
								ecx = g_ecx;
								if (FLOAT_AT(edi + 0x10u) < FLOAT_AT(ray_2 + 0x18u))
								{
									MEM32(ray_2 + 0x18u) = MEM32(edi + 0x10u);
									eax = saved_hit_found;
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
					ebp = saved_hit_found;
				}
				eax = MEM32(local->at_0[1] + 0x14u);
				t3 = local->at_0[2];
				local->at_0[1] = eax;
			} while (eax != t3);
			esi = saved_arg2;
		}
		eax = MEM32(saved_node + 0xCu);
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
				ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, edi, ebp);
			if (stack != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			eax = MEM32(saved_node + 0x10u);
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, edi, ebp);
			if (stack != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			eax = MEM32(saved_node + 0x14u);
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
				ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, edi, ebp);
			if (stack == 0u || MEM32(ebp) == 0u)
			{
				eax = MEM32(saved_node + 0x18u);
				ecx = MEM32(eax + 4u);
				if (ecx != 0u)
					ecx = SceneHitTreeNodeFindNearestHit(ecx, eax, ray_2, esi, edi, ebp);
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
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, query_2 = 0, vc_scene_object_type = 0;
	uint32_t saved_eax = 0, stack_1FFFF4 = 0, saved_sphere = 0, stack = 0;

	stack = node;
	saved_sphere = sphere;
	stack_1FFFF4 = inside;
	query_2 = query;
	for (;;)
	{
		if (stack_1FFFF4 == 0u)
		{
			eax = SphereIntersectClassify(saved_sphere, stack + 0x1Cu);
			if (eax == 0u)
				break;
			if (eax == 2u)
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
				if (ecx != MEM32(query_2 + 0x1Cu))
				{
					vc_scene_object_type = MEM16(esi + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
					if ((~(MEM32(esi + 0x90u) >> 4) & 1u) != 0u && (~MEM32(query_2 + 0x20u) & MEM32(esi + 0x94u)) != 0u)
					{
						if (stack_1FFFF4 != 0u)
						{
							eax = MEM32(vc_scene_object_type + 0xCu);
							if (eax != 0u)
								x86_icall(eax, 0x00119A5Du, 0x00119A5Fu, 3, ecx, query_2, saved_sphere);
						}
						else
						{
							eax = SphereIntersectClassify(saved_sphere, ebp);
							if (eax != 0u)
							{
								eax = MEM32(vc_scene_object_type + 0xCu);
								if (eax != 0u)
								{
									ecx = MEM32(esi + 0x9Cu);
									x86_icall(eax, 0x00119A5Du, 0x00119A5Fu, 3, ecx, query_2, saved_sphere);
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
		edi = saved_sphere;
		esi = stack_1FFFF4;
		if (MEM32(eax + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(eax, query_2, edi, esi);
		eax = MEM32(ebp + 0x10u);
		if (MEM32(eax + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(eax, query_2, edi, esi);
		eax = MEM32(ebp + 0x14u);
		if (MEM32(eax + 4u) != 0u)
			SceneHitTreeNodeSweepSphere(eax, query_2, edi, esi);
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
	uint32_t stack_C = 0, stack = 0;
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
					stack_C = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5));
				}
				else
					stack_C = 0xBF800000u;
				edx = vcSceneBoundsTree;
				vcQuadtreeInsert(edx, esi + 0x24u, stack_C, esi, &vc_quadtree_entry, &edx);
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
	uint32_t stack_C = 0, stack = 0;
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
					stack_C = float_to_bits((float)x87_round((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) * 0.5));
				}
				else
					stack_C = 0xBF800000u;
				edx = vcSceneHitTree;
				vcQuadtreeInsert(edx, esi + 0x24u, stack_C, esi, &vc_quadtree_entry, &edx);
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, world_size_2 = 0;
	uint32_t saved_hit_levels = 0, saved_world_size = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (SceneTreesRebuild_Locals *)XBOX_PTR(frame);
	saved_world_size = world_size;
	saved_hit_levels = hit_levels;
	edx = bounds_levels;
	world_size_2 = world_size;
	esi = vcSceneBoundsTree;
	edi = vcSceneHitTree;
	ecx = frame;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	local->at_0[3] = world_size_2;
	vcQuadtreeCreate(ecx, edx, ecx, 0x800u, &eax, &edx);
	edx = saved_hit_levels;
	ecx = frame;
	vcSceneBoundsTree = eax;
	local->at_0[3] = saved_world_size;
	vcQuadtreeCreate(ecx, edx, ecx, 0x800u, &eax, &edx);
	vcSceneHitTree = eax;
	edx = SceneBoundsTreeInsertObjects(edx, MEM32(esi + 4u));
	edx = SceneHitTreeInsertObjects(edx, MEM32(edi + 4u));
	vcQuadtreeDestroy(esi, &ignored, &edx);
	vcQuadtreeDestroy(edi, &ignored, &edx);
	g_esp = g_esp + 0x10u;
}

/* Works out a scene object's rotation and position in its parent's frame (at a slot of the parent, or at
   the parent's origin), unless its flags keep them. */
uint32_t vcSceneObjectPlaceInParent(uint32_t arg0, uint32_t arg1, uint32_t arg2)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	esi = arg0;
	eax = MEM32(esi + 0xB0u);
	if (eax != 0xFFFFFFFFu)
	{
		edx = arg2;
		SceneObjectGetWorldTransform(edx, eax, frame + 0x18u, frame + 0xCu);
		if (((MEM32(esi + 0x90u) >> 8) & 0x40u) == 0u)
			Matrix3x3MultiplyTransposeLeft(esi + 0x30u, frame + 0x18u, esi);
		eax = MEM32(esi + 0x90u);
		if ((int8_t)(eax >> 8) >= 0)
		{
			ebx = esi + 0x24u;
			ecx = frame + 0xCu;
			eax = frame;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			Matrix3x3MultiplyVectorTransposed(esi + 0x54u, frame + 0x18u, frame, &eax, &ignored);
		}
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	edi = arg1;
	if (((MEM32(esi + 0x90u) >> 8) & 0x40u) == 0u)
		Matrix3x3MultiplyTransposeLeft(esi + 0x30u, edi, esi);
	eax = MEM32(esi + 0x90u);
	if ((int8_t)(eax >> 8) < 0)
	{
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	ebx = esi + 0x24u;
	ecx = edi + 0x24u;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	Matrix3x3MultiplyVectorTransposed(esi + 0x54u, edi, frame, &eax, &ignored);
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Computes an object's world transform: if the parent handle at offset 0xB0 is set it fetches the parent
   matrix through SceneObjectGetWorldTransform and multiplies it into the object's own matrix at 0x30
   with Matrix3x3Multiply, then maps the local point at 0x24 into 0x54 with vcTransformPoint unless the
   flags at offset 0x90 disable it. */
void ObjectUpdateWorldTransform(uint32_t object, uint32_t parent_transform, uint32_t handle)
{
	uint32_t eax = 0, frame = 0, object_2 = 0, parent_transform_2 = 0;
	uint32_t saved_handle = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	saved_handle = handle;
	object_2 = object;
	eax = MEM32(object_2 + 0xB0u);
	if (eax != 0xFFFFFFFFu)
	{
		SceneObjectGetWorldTransform(saved_handle, eax, frame + 0xCu, frame);
		if (((MEM32(object_2 + 0x90u) >> 8) & 0x40u) == 0u)
			Matrix3x3Multiply(object_2, frame + 0xCu, object_2 + 0x30u);
		if ((int8_t)(MEM32(object_2 + 0x90u) >> 8) >= 0)
			vcTransformPoint(object_2 + 0x24u, frame + 0xCu, object_2 + 0x54u, frame);
		g_esp = g_esp + 0x30u;
		return;
	}
	parent_transform_2 = parent_transform;
	if (((MEM32(object_2 + 0x90u) >> 8) & 0x40u) == 0u)
		Matrix3x3Multiply(object_2, parent_transform_2, object_2 + 0x30u);
	if ((int8_t)(MEM32(object_2 + 0x90u) >> 8) < 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	vcTransformPoint(object_2 + 0x24u, parent_transform_2, object_2 + 0x54u, parent_transform_2 + 0x24u);
	g_esp = g_esp + 0x30u;
}

/* The same for its hit bounds and vcSceneHitTree; with a radius under a ten-thousandth it moves an entry
   it has to a centre it did not work out (whatever its stack held) before letting go of it. */
void vcSceneObjectInsertHitBounds(uint32_t esi, uint32_t arg0, uint32_t arg1, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0, vc_quadtree_entry = 0;
	uint32_t stack_24 = 0, saved_arg1 = 0, saved_arg0 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	saved_arg0 = arg0;
	saved_arg1 = arg1;
	edx = esi + 0x78u;
	if (!(FLOAT_AT(esi + 0x78u) > FLOAT_AT(edx + 0xCu)) || !(FLOAT_AT(edx + 4u) > FLOAT_AT(edx + 0x10u)) || !(FLOAT_AT(edx + 8u) > FLOAT_AT(edx + 0x14u)))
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
			vcTransformPoint(frame, saved_arg0, frame + 0xCu, saved_arg1);
			edx = g_edx;
		}
	}
	else
		stack_24 = 0xBF800000u;
	eax = MEM32(esi + 0xB8u);
	if (eax != 0u)
	{
		vcQuadtreeMove(vcSceneHitTree, eax, frame, stack_24, &eax, &edx);
		f0 = x87_float(stack_24);
		t1 = 0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 < t1)
			MEM32(esi + 0xB8u) = 0u;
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
	vcQuadtreeInsert(vcSceneHitTree, frame, edx, esi, &vc_quadtree_entry, &edx);
	MEM32(esi + 0xB8u) = vc_quadtree_entry;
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
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, handle_2 = 0;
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
			edx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ecx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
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
	edx = MEM32(vcSceneBoundsTree + 4u);
	if (t1 == 0u)
	{
		eax = SceneBoundsTreeNodeGiveLight(edx, frame, handle_2, 1u);
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = SceneBoundsTreeNodeGiveLight(edx, frame, handle_2, 0u);
	g_esp = g_esp + 0x10u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
} SceneHitTreeFindNearestHit_Locals;

/* Walks vcSceneHitTree through SceneHitTreeNodeFindNearestHit to find the nearest hit within a maximum
   distance, writes the hit point into the output, and returns 1 on a hit or 0 when the nearest distance
   is not less than the limit. */
void SceneHitTreeFindNearestHit(uint32_t ray, uint32_t filter, uint32_t hit, uint32_t *p_eax, uint32_t *p_ecx)
{
	SceneHitTreeFindNearestHit_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, filter_3 = 0, frame = 0, hit_2 = 0, ray_2 = 0;
	uint32_t stack_1FFFF8 = 0, saved_ray = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (SceneHitTreeFindNearestHit_Locals *)XBOX_PTR(frame);
	saved_ray = ray;
	hit_2 = hit;
	ray_2 = ray;
	ecx = MEM32(ray_2 + 0x18u);
	local->at_0[0] = 0u;
	MEM32(hit_2 + 0xCu) = 0u;
	local->at_0[1] = ecx;
	ecx = vcSceneHitTree;
	filter_3 = filter;
	MEM32(hit_2 + 0x10u) = 0x7F7FFFFFu;
	ecx = SceneHitTreeNodeFindNearestHit(ecx, MEM32(ecx + 4u), ray_2, filter_3, hit_2, frame);
	if (!(FLOAT_AT(hit_2 + 0x10u) < x87_float(local->at_0[1])))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	stack_1FFFF8 = MEM32(hit_2 + 0x10u);
	local->at_0[2] = ray_2 + 0xCu;
	local->at_0[1] = hit_2 + 0x20u;
	ebx = local->at_0[2];
	ecx = saved_ray;
	eax = local->at_0[1];
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
	t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx));
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t2;
	MEMF(eax + 4u) = (float)t3;
	eax = 1u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Forwards its arguments to SceneHitTreeFindNearestHit to perform a scene hit-tree raycast. */
void SceneHitTreeRaycast(uint32_t ray, uint32_t filter, uint32_t hit, uint32_t *p_eax, uint32_t *p_ecx)
{
	SceneHitTreeFindNearestHit(ray, filter, hit, p_eax, p_ecx);
}

typedef volatile struct
{
	uint32_t at_0[3];
	union { uint32_t u; float f; } at_C;
	uint32_t at_10[4];
	uint8_t gap_20[12];
	uint32_t at_2C[3];
	uint8_t gap_38[12];
	uint32_t at_44[3];
	uint8_t gap_50[24];
	uint32_t at_68[3];
	uint8_t gap_74[24];
	uint32_t at_8C[2];
} SceneHitTreeSweepSphere_Locals;

/* Tests a ray against vcSceneHitTree with BoundingSphereMerge, RayPlaneIntersect and Vector3DotProduct,
   recursing through the tree and returning 1 with the hit position and normal when it hits. */
uint32_t SceneHitTreeSweepSphere(uint32_t trace, uint32_t hit_position)
{
	SceneHitTreeSweepSphere_Locals *local = NULL;
	bool L_11ADF9 = false;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, trace_2 = 0;
	uint32_t stack_D4 = 0, saved_hit_position = 0, saved_trace = 0;
	float stack_D8 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xD0u;
	frame = g_esp;
	local = (SceneHitTreeSweepSphere_Locals *)XBOX_PTR(frame);
	saved_trace = trace;
	saved_hit_position = hit_position;
	trace_2 = trace;
	esi = trace_2 + 0x10u;
	edi = trace_2 + 0x30u;
	f0 = Vector3NormalizeReturnLength(edi, esi);
	MEMF(trace_2 + 0x3Cu) = (float)f0;
	if (f0 <= 0.001f)
	{
		g_esp = g_esp + 0xD0u;
		return 0u;
	}
	ebx = saved_trace;
	ecx = esi;
	eax = frame + 0x10u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = MEM32(trace_2 + 0xCu);
	eax = local->at_10[1];
	local->at_0[0] = local->at_10[0];
	local->at_C.u = ecx;
	ecx = local->at_10[2];
	ebx = 0u;
	MEM32(trace_2 + 0x40u) = 0x7F7FFFFFu;
	MEM32(trace_2 + 0x54u) = 0xBF800000u;
	MEM32(trace_2 + 0x2Cu) = 0u;
	MEM32(trace_2 + 0x50u) = 0u;
	local->at_0[1] = eax;
	local->at_0[2] = ecx;
	BoundingSphereMerge(frame, trace_2);
	ecx = vcSceneHitTree;
	local->at_C.f = (float)x87_round(x87_float(local->at_C.u) + 0.002f);
	SceneHitTreeNodeSweepSphere(MEM32(ecx + 4u), trace_2, frame, 0u);
	eax = MEM32(trace_2 + 0x2Cu);
	ecx = MEM32(trace_2 + 0x64u);
	MEM32(trace_2 + 0x28u) = eax;
	MEM32(trace_2 + 0x24u) = ecx;
	if (eax == 0u)
	{
		f0_2 = x87_round(FLOAT_AT(trace_2 + 0x3Cu) - 0.001f);
		if (!(0.0f > f0_2))
			stack_D4 = float_to_bits((float)f0_2);
		else
			stack_D4 = ebx;
		ebx = edi;
		ecx = saved_trace;
		eax = saved_trace;
		t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_D4)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_D4)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_D4)) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
		g_esp = g_esp + 0xD0u;
		return 0u;
	}
	eax = x86_icall(MEM32((eax >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011AC33u, 0x0011AC3Au, 1, eax);
	if ((MEM8(eax + 0x90u) & 0x20u) == 0u)
	{
		ecx = MEM32(trace_2 + 0x50u);
		if (ecx == ebx)
		{
			if (!(FLOAT_AT(trace_2 + 0x40u) > 0.001f))
			{
				if (ecx == ebx)
				{
					local->at_10[3] = edi;
					ebx = local->at_10[3];
					eax = esi;
					f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBB03126Fu));
					t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBB03126Fu));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBB03126Fu));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t4;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				L_11ADF9 = true;
			}
			if (!L_11ADF9)
			{
				VectorScaleAdd(trace_2, trace_2, edi, float_to_bits((float)x87_round(FLOAT_AT(trace_2 + 0x40u) - 0.001f)));
				if (saved_hit_position == ebx)
				{
					MEM32(esi) = ebx;
					MEM32(trace_2 + 0x14u) = ebx;
					MEM32(trace_2 + 0x18u) = ebx;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				ecx = MEM32(trace_2 + 0x44u);
				local->at_2C[1] = MEM32(trace_2 + 0x48u);
				local->at_2C[0] = ecx;
				local->at_2C[2] = MEM32(trace_2 + 0x4Cu);
				VectorSubtract(frame + 0x20u, trace_2, trace_2 + 0x44u);
				VectorNormalize(frame + 0x20u, &ignored, &ignored64);
				f0 = Vector3DotProduct(frame + 0x20u, edi);
				if (!(f0 < -0.98f))
				{
					VectorScaleAdd(frame + 0x50u, frame + 0x2Cu, edi, float_to_bits((float)x87_round(FLOAT_AT(trace_2 + 0x3Cu) - FLOAT_AT(trace_2 + 0x40u))));
					VectorScale(frame + 0x5Cu, frame + 0x20u, 0xBF800000u);
					f0 = RayPlaneIntersect(frame + 0x50u, frame + 0x20u, frame + 0x2Cu, frame + 0x5Cu);
					if (f0 < 0.0f)
						f0 = 0.0f;
					VectorScaleAdd(frame + 0x38u, frame + 0x50u, frame + 0x20u, float_to_bits((float)x87_round(f0 + 0.002f)));
					VectorSubtract(frame + 0x44u, frame + 0x38u, trace_2 + 0x44u);
					ecx = local->at_44[1];
					edx = local->at_44[2];
					MEM32(esi) = local->at_44[0];
					MEM32(trace_2 + 0x14u) = ecx;
					MEM32(trace_2 + 0x18u) = edx;
					g_esp = g_esp + 0xD0u;
					return 1u;
				}
				MEM32(esi) = ebx;
				MEM32(trace_2 + 0x14u) = ebx;
				MEM32(trace_2 + 0x18u) = ebx;
				g_esp = g_esp + 0xD0u;
				return 1u;
			}
		}
		if ((uint32_t)SceneHitTreeSweepRetrying != ebx)
		{
			local->at_10[3] = edi;
			ebx = local->at_10[3];
			eax = esi;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBB03126Fu));
			t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBB03126Fu));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBB03126Fu));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
			g_esp = g_esp + 0xD0u;
			return 1u;
		}
		stack_D8 = (float)x87_round(FLOAT_AT(trace_2 + 0x54u) + 0.002f);
		x86_rep_movs32(frame + 0x68u, trace_2, 0x1Au);
		local->at_8C[0] = 0xFFFFFFFFu;
		local->at_8C[1] = ebx;
		VectorSubtract(frame + 0x78u, trace_2, trace_2 + 0x44u);
		VectorNormalize(frame + 0x78u, &ignored, &ignored64);
		VectorScale(frame + 0x78u, frame + 0x78u, float_to_bits(stack_D8));
		SceneHitTreeSweepRetrying = 1u;
		SceneHitTreeSweepSphere(frame + 0x68u, 1u);
		SceneHitTreeSweepRetrying = ebx;
		VectorSubtract(frame + 0x38u, frame + 0x68u, trace_2);
		eax = trace_2 + 0x58u;
		VectorAdd(eax, eax, frame + 0x38u);
		edx = local->at_68[0];
		ecx = local->at_68[2];
		MEM32(trace_2 + 4u) = local->at_68[1];
		MEM32(trace_2) = edx;
		MEM32(trace_2 + 8u) = ecx;
		g_esp = g_esp + 0xD0u;
		return 1u;
	}
	VectorScaleAdd(esi, esi, edi, float_to_bits((float)-x87_round(FLOAT_AT(trace_2 + 0x40u) + 0.001f)));
	VectorScaleAdd(trace_2, trace_2, edi, float_to_bits((float)x87_round(FLOAT_AT(trace_2 + 0x40u) + 0.001f)));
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, position_2 = 0, rotation_2 = 0;
	uint32_t saved_object = 0, saved_eax = 0;

	saved_object = object;
	position_2 = position;
	handle_2 = handle;
	eax = MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_moved_VA(vcSceneObjectTypes_VA));
	rotation_2 = rotation;
	if (eax != 0u)
		x86_icall(eax, 0x0011CA69u, 0x0011CA6Bu, 3, handle_2, rotation_2, position_2);
	esi = saved_object;
	eax_2 = (uint8_t)MEM32(esi + 0x90u);
	saved_eax = eax_2;
	if ((eax_2 & 4u) == 0u)
	{
		g_esi = esi;
		x86_call(vcSceneObjectInsertBounds_entry, 0x0011CA87u, 2, rotation_2, position_2);
		eax_2 = (uint8_t)saved_eax;
	}
	if ((eax_2 & 0x10u) == 0u)
		vcSceneObjectInsertHitBounds(esi, rotation_2, position_2, &ignored, &ignored_2);
	MEM32(esi) = MEM32(rotation_2);
	MEM32(esi + 4u) = MEM32(rotation_2 + 4u);
	MEM32(esi + 8u) = MEM32(rotation_2 + 8u);
	MEM32(esi + 0xCu) = MEM32(rotation_2 + 0xCu);
	MEM32(esi + 0x10u) = MEM32(rotation_2 + 0x10u);
	MEM32(esi + 0x14u) = MEM32(rotation_2 + 0x14u);
	MEM32(esi + 0x18u) = MEM32(rotation_2 + 0x18u);
	MEM32(esi + 0x1Cu) = MEM32(rotation_2 + 0x1Cu);
	MEM32(esi + 0x20u) = MEM32(rotation_2 + 0x20u);
	MEM32(esi + 0x24u) = MEM32(position_2);
	eax = place_in_parent;
	MEM32(esi + 0x28u) = MEM32(position_2 + 4u);
	MEM32(esi + 0x2Cu) = MEM32(position_2 + 8u);
	if (eax != 0u)
	{
		ecx = MEM32(esi + 0xA0u);
		if (ecx != 0u)
		{
			eax = x86_icall(MEM32((ecx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CAFCu, 0x0011CB03u, 1, ecx);
			eax = vcSceneObjectPlaceInParent(esi, eax, MEM32(esi + 0xA0u));
		}
	}
	ebx = MEM32(esi + 0xA4u);
	if (ebx != 0u)
	{
		do
		{
			eax = x86_icall(MEM32((ebx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB29u, 0x0011CB30u, 1, ebx);
			edi = eax;
			ObjectUpdateWorldTransform(edi, esi, handle_2);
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
	uint32_t saved_pass_flags = 0;

	saved_pass_flags = pass_flags;
	handle_2 = handle;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB6Fu, 0x0011CB76u, 1, handle_2);
	esi = eax;
	if (initialize != 0u)
		SceneObjectUpdateTransformAndChildren(handle_2, esi, esi, esi + 0x24u, 0u);
	eax = saved_pass_flags;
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
