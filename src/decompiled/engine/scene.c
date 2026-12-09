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
	uint32_t arg1 = 0, eax = 0, ecx = 0, edi = 0, handle_2 = 0, matrix3x3 = 0, matrix3x3_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t saved_position = 0, saved_matrix = 0, saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	saved_matrix = matrix;
	saved_position = position;
	handle_2 = handle;
	edi = (handle_2 >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	handle = handle_2;
	eax = x86_icall(MEM32(edi + 0x20u), 0x00119246u, 0x00119249u, 1, handle);
	ecx = saved_parent_handle;
	if (ecx == 0xFFFFFFFFu)
	{
		matrix3x3 = saved_matrix;
		Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax);
		Matrix3x3_xy_BITS(matrix3x3) = MEM32(eax + 4u);
		Matrix3x3_xz_BITS(matrix3x3) = MEM32(eax + 8u);
		Matrix3x3_yx_BITS(matrix3x3) = MEM32(eax + 0xCu);
		Matrix3x3_yy_BITS(matrix3x3) = MEM32(eax + 0x10u);
		Matrix3x3_yz_BITS(matrix3x3) = MEM32(eax + 0x14u);
		Matrix3x3_zx_BITS(matrix3x3) = MEM32(eax + 0x18u);
		Matrix3x3_zy_BITS(matrix3x3) = MEM32(eax + 0x1Cu);
		Matrix3x3_zz_BITS(matrix3x3) = MEM32(eax + 0x20u);
		vector3 = saved_position;
		Vector3_x_BITS(vector3) = MEM32(eax + 0x24u);
		Vector3_y_BITS(vector3) = MEM32(eax + 0x28u);
		Vector3_z_BITS(vector3) = MEM32(eax + 0x2Cu);
		return;
	}
	edi = MEM32(edi + 0x24u);
	if (edi == 0u)
	{
		matrix3x3 = saved_matrix;
		Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax);
		Matrix3x3_xy_BITS(matrix3x3) = MEM32(eax + 4u);
		Matrix3x3_xz_BITS(matrix3x3) = MEM32(eax + 8u);
		Matrix3x3_yx_BITS(matrix3x3) = MEM32(eax + 0xCu);
		Matrix3x3_yy_BITS(matrix3x3) = MEM32(eax + 0x10u);
		Matrix3x3_yz_BITS(matrix3x3) = MEM32(eax + 0x14u);
		Matrix3x3_zx_BITS(matrix3x3) = MEM32(eax + 0x18u);
		Matrix3x3_zy_BITS(matrix3x3) = MEM32(eax + 0x1Cu);
		Matrix3x3_zz_BITS(matrix3x3) = MEM32(eax + 0x20u);
		vector3 = saved_position;
		Vector3_x_BITS(vector3) = MEM32(eax + 0x24u);
		Vector3_y_BITS(vector3) = MEM32(eax + 0x28u);
		Vector3_z_BITS(vector3) = MEM32(eax + 0x2Cu);
		return;
	}
	vector3_2 = saved_position;
	matrix3x3_2 = saved_matrix;
	arg1 = ecx;
	handle = handle_2;
	x86_icall(edi, 0x00119268u, 0x0011926Au, 4, handle, arg1, matrix3x3_2, vector3_2);
}

/* What else a scene object leaving vcSceneBoundsTree does: unless its flag 2, lets go of every object in
   the two lists two of its type's functions give. */
uint32_t vcSceneObjectLeaveBoundsTree(uint32_t ecx, uint32_t ebx)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebp = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	ebp = (ebx >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	arg0 = ebx;
	eax = x86_icall(MEM32(ebp + 0x20u), 0x001192F2u, 0x001192F5u, 1, arg0);
	if ((MEM8(eax + 0x90u) & 2u) != 0u)
	{
		g_esp = g_esp + 4u;
		return eax;
	}
	eax = MEM32(ebp + 0x14u);
	if (eax != 0u)
	{
		arg1 = g_esp;
		arg0 = ebx;
		eax = x86_icall(eax, 0x00119312u, 0x00119314u, 2, arg0, arg1);
		edi = eax;
		esi = 0u;
		if ((int32_t)edi > 0)
		{
			do
			{
				handle = MEM32(MEM32(g_esp) + esi * 4u);
				x86_call(vcObjectRelease_entry, 0x0011932Du, 1, handle);
				ignored = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				MEM32(MEM32(g_esp) + esi * 4u) = 0u;
				esi++;
			} while ((int32_t)esi < (int32_t)edi);
		}
	}
	eax = MEM32(ebp + 0x18u);
	if (eax != 0u)
	{
		arg1 = g_esp;
		arg0 = ebx;
		eax = x86_icall(eax, 0x0011934Du, 0x0011934Fu, 2, arg0, arg1);
		edi = eax;
		esi = 0u;
		if ((int32_t)edi > 0)
		{
			do
			{
				eax = MEM32(g_esp);
				handle = MEM32(eax + esi * 4u);
				g_eax = eax;
				x86_call(vcObjectRelease_entry, 0x0011936Du, 1, handle);
				eax = g_eax;
				ignored_2 = g_ecx;
				ignored_3 = g_edx;
				MEM32(MEM32(g_esp) + esi * 4u) = 0u;
				esi++;
			} while ((int32_t)esi < (int32_t)edi);
		}
	}
	g_esp = g_esp + 4u;
	return eax;
}

/* What else a scene object entering vcSceneBoundsTree does: unless its flag 2, hands the vcLight module
   its position, its bounds and the two lists two of its type's functions give. */
uint32_t vcSceneObjectEnterBoundsTree(uint32_t arg0)
{
	uint32_t arg0_2 = 0, arg1 = 0, box = 0, capacity = 0, count = 0, count_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, flagged_only = 0, handles = 0, handles_2 = 0, matrix = 0, position = 0, present_count = 0, present_handles = 0, second_capacity = 0, second_count = 0, second_handles = 0, second_present_count = 0, second_present_handles = 0, sphere = 0, sphere_2 = 0;
	uint32_t stack = 0;

	g_esp = g_esp - 0x10u;
	stack = arg0;
	ecx = stack;
	esi = 0u;
	ebp = (ecx >> 16) * 5u * 8u + vcSceneObjectTypes_VA;
	arg0_2 = ecx;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	edi = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	eax = x86_icall(MEM32(ebp + 0x20u), 0x001193BFu, 0x001193C2u, 1, arg0_2);
	ebx = eax;
	eax = (eax & ~0xFFu) | MEM8(ebx + 0x90u);
	if ((eax & 2u) != 0u)
	{
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = MEM32(ebp + 0x14u);
	if (eax != 0u)
	{
		arg1 = g_esp;
		arg0_2 = stack;
		eax = x86_icall(eax, 0x001193E6u, 0x001193E8u, 2, arg0_2, arg1);
		edi = eax;
	}
	ebp = MEM32(ebp + 0x18u);
	if (ebp != 0u)
	{
		arg1 = g_esp + 4u;
		arg0_2 = stack;
		eax = x86_icall(ebp, 0x001193FEu, 0x00119400u, 2, arg0_2, arg1);
		esi = eax;
	}
	if (edi != 0u || esi != 0u)
	{
		ebp = MEM32(ebx + 0xB4u);
		sphere = ebp;
		handles = MEM32(g_esp);
		count = edi;
		eax = ObjectArrayFilterValidObjects(count, handles, sphere);
		stack = eax;
		sphere = ebp;
		handles = MEM32(g_esp + 4u);
		count = esi;
		eax = ObjectArrayFilterValidObjects(count, handles, sphere);
		second_count = g_esp + 8u;
		count_2 = g_esp + 0xCu;
		edx = MEM32(g_esp + 4u);
		flagged_only = 1u;
		second_present_handles = edx;
		second_present_count = eax;
		present_handles = MEM32(g_esp);
		ecx = stack;
		present_count = ecx;
		second_handles = edx + eax * 4u;
		second_capacity = esi - eax;
		handles_2 = MEM32(g_esp) + ecx * 4u;
		capacity = edi - ecx;
		sphere_2 = ebp;
		box = ebx + 0x60u;
		position = ebx + 0x24u;
		matrix = ebx;
		eax = SceneGraphCollectObjectsWithTransform(matrix, position, box, sphere_2, capacity, handles_2, second_capacity, second_handles, present_count, present_handles, second_present_count, second_present_handles, flagged_only, count_2, second_count);
	}
	g_esp = g_esp + 0x10u;
	return eax;
}

/* indexes the type table at 0x23D4C8 by the type id in arg0's high 16 bits, calls that type's method
   with arg0, stores arg1 into the returned object's +0x94 field and returns it. */
uint32_t vcSceneObjectSetCollisionGroups(uint32_t handle, uint32_t groups)
{
	uint32_t eax = 0, handle_2 = 0;
	uint32_t saved_groups = 0;

	saved_groups = groups;
	handle_2 = handle;
	handle = handle_2;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011948Du, 0x00119494u, 1, handle);
	MEM32(eax + 0x94u) = saved_groups;
	return eax;
}

/* Recursively walks a scene bounds tree node, classifying the sphere with PlaneSetClassifySphere and
   invoking the object's virtual callback (via the table at 0x23D4B0) for each node whose plane
   classification passes. */
uint32_t SceneBoundsTreeNodeQueueDraws(uint32_t node, uint32_t object, uint32_t bounds, uint32_t plane_mask)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, bounds_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, planes = 0, skip_mask = 0, sphere = 0;
	uint32_t stack_1FFFF4 = 0, saved_object = 0, stack = 0;

	stack = node;
	saved_object = object;
	stack_1FFFF4 = plane_mask;
	ebx = object;
	bounds_2 = bounds;
	edi = stack_1FFFF4;
	for (;;)
	{
		esi = stack;
		if (edi != 0x7Fu)
		{
			skip_mask = edi;
			sphere = esi + 0x1Cu;
			planes = bounds_2;
			eax = PlaneSetClassifySphere(planes, sphere, skip_mask);
			edi = eax;
			if (edi == 0u)
				break;
		}
		eax = MEM32(esi);
		stack_1FFFF4 = eax;
		if (eax != 0u)
		{
			esi = eax;
			do
			{
				eax = edi;
				if (edi != 0x7Fu)
				{
					skip_mask = edi;
					sphere = esi;
					planes = bounds_2;
					eax = PlaneSetClassifySphere(planes, sphere, skip_mask);
				}
				if (eax != 0u)
				{
					ecx = MEM32(esi + 0x10u);
					zero = eax - 0x7Fu == 0u;
					arg3 = esi;
					arg2 = zero;
					ebx = saved_object;
					arg1 = ebx;
					arg0 = MEM32(ecx + 0x9Cu);
					x86_icall(MEM32(MEM16(ecx + 0x9Eu) * 5u * 8u + vcSceneObjectType_draw_VA(vcSceneObjectTypes_VA)), 0x00119579u, 0x00119580u, 4, arg0, arg1, arg2, arg3);
				}
				esi = MEM32(esi + 0x14u);
			} while (esi != stack_1FFFF4);
			esi = stack;
		}
		eax = MEM32(esi + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
		{
			plane_mask = edi;
			bounds = bounds_2;
			object = ebx;
			node = eax;
			SceneBoundsTreeNodeQueueDraws(node, object, bounds, plane_mask);
		}
		eax = MEM32(esi + 0x10u);
		if (MEM32(eax + 4u) != 0u)
		{
			plane_mask = edi;
			bounds = bounds_2;
			object = ebx;
			node = eax;
			SceneBoundsTreeNodeQueueDraws(node, object, bounds, plane_mask);
		}
		eax = MEM32(esi + 0x14u);
		if (MEM32(eax + 4u) != 0u)
		{
			plane_mask = edi;
			bounds = bounds_2;
			object = ebx;
			node = eax;
			SceneBoundsTreeNodeQueueDraws(node, object, bounds, plane_mask);
		}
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
	uint32_t bounds = 0, eax = 0, node = 0, object_2 = 0, object_3 = 0, plane_mask = 0;

	object_2 = object;
	plane_mask = 0x40u;
	bounds = object_2 + 0x90u;
	object_3 = object_2;
	node = MEM32(vcSceneBoundsTree + 4u);
	eax = SceneBoundsTreeNodeQueueDraws(node, object_3, bounds, plane_mask);
	return eax;
}

/* Walks the scene's bounds tree from the node in arg0 for the sphere in arg1: classifies each node and
   object against it (SphereIntersectClassify, skipped once a node lies wholly inside) and calls the
   class's overlap callback of every object that is not marked off, with whether it lies wholly inside.
   SceneBoundsTreeGiveLight calls it for the object it inserts. */
void SceneBoundsTreeNodeGiveLight(uint32_t ecx, uint32_t node, uint32_t sphere, uint32_t arg2, uint32_t inside, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t zero = 0;
	uint32_t arg2_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, sphere_a = 0, sphere_b = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = node;
	MEM32(g_esp + 8u) = sphere;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = inside;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x1Cu);
	for (;;)
	{
		ebp_2 = MEM32(g_esp + 0x24u);
		esi_2 = MEM32(g_esp + 0x18u);
		if (ebp_2 == 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2 + 0x1Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			sphere_a = MEM32(g_esp);
			sphere_b = MEM32(g_esp + 4u);
			eax = SphereIntersectClassify(sphere_a, sphere_b);
			g_esp = g_esp + 8u;
			if (eax == 0u)
				break;
			if (eax == 2u)
			{
				MEM32(g_esp + 0x24u) = 1u;
				ebp_2 = MEM32(g_esp + 0x24u);
			}
		}
		eax = MEM32(esi_2);
		MEM32(g_esp + 0x10u) = eax;
		if (eax != 0u)
		{
			ebp_2 = eax;
			do
			{
				esi_2 = MEM32(ebp_2 + 0x10u);
				ebx_2 = MEM16(esi_2 + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
				if ((~(MEM32(esi_2 + 0x90u) >> 1) & 1u) != 0u)
				{
					if (MEM32(g_esp + 0x24u) != 0u)
					{
						eax = MEM32(ebx_2 + 0x10u);
						if (eax != 0u)
						{
							ecx_2 = MEM32(g_esp + 0x20u);
							edx = MEM32(esi_2 + 0x9Cu);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx_2;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edi_2;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 1u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx;
							x86_icall(eax, 0x001196F0u, 0x001196F2u, 0);
							g_esp = g_esp + 0x10u;
						}
					}
					else
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						sphere_a = MEM32(g_esp);
						sphere_b = MEM32(g_esp + 4u);
						eax = SphereIntersectClassify(sphere_a, sphere_b);
						g_esp = g_esp + 8u;
						if (eax != 0u)
						{
							ecx_2 = MEM32(ebx_2 + 0x10u);
							if (ecx_2 != 0u)
							{
								edx = MEM32(g_esp + 0x20u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edx;
								zero = eax - 2u == 0u;
								eax = MEM32(esi_2 + 0x9Cu);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = edi_2;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = zero;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = eax;
								x86_icall(ecx_2, 0x001196D6u, 0x001196D8u, 0);
								g_esp = g_esp + 0x10u;
							}
						}
					}
				}
				ebp_2 = MEM32(ebp_2 + 0x14u);
			} while (ebp_2 != MEM32(g_esp + 0x10u));
			ebp_2 = MEM32(g_esp + 0x24u);
			esi_2 = MEM32(g_esp + 0x18u);
		}
		eax = MEM32(esi_2 + 0xCu);
		if (eax == 0u)
			break;
		ecx_2 = MEM32(eax + 4u);
		ebx_2 = MEM32(g_esp + 0x20u);
		if (ecx_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			node = MEM32(g_esp);
			sphere = MEM32(g_esp + 4u);
			arg2_2 = MEM32(g_esp + 8u);
			inside = MEM32(g_esp + 0xCu);
			SceneBoundsTreeNodeGiveLight(ecx_2, node, sphere, arg2_2, inside, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
			g_esp = g_esp + 0x10u;
		}
		eax = MEM32(esi_2 + 0x10u);
		ecx_2 = MEM32(eax + 4u);
		if (ecx_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			node = MEM32(g_esp);
			sphere = MEM32(g_esp + 4u);
			arg2_2 = MEM32(g_esp + 8u);
			inside = MEM32(g_esp + 0xCu);
			SceneBoundsTreeNodeGiveLight(ecx_2, node, sphere, arg2_2, inside, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
			g_esp = g_esp + 0x10u;
		}
		eax = MEM32(esi_2 + 0x14u);
		ecx_2 = MEM32(eax + 4u);
		if (ecx_2 != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			node = MEM32(g_esp);
			sphere = MEM32(g_esp + 4u);
			arg2_2 = MEM32(g_esp + 8u);
			inside = MEM32(g_esp + 0xCu);
			SceneBoundsTreeNodeGiveLight(ecx_2, node, sphere, arg2_2, inside, &ignored, &ebx_2, &ebp_2, &esi_2, &edi_2);
			g_esp = g_esp + 0x10u;
		}
		esi_2 = MEM32(esi_2 + 0x18u);
		eax = MEM32(esi_2 + 4u);
		if (eax == 0u)
			break;
		MEM32(g_esp + 0x18u) = esi_2;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Descends one node of the scene hit tree: early-outs unless RayIntersectSphere hits the node sphere,
   then walks the node's object list filtering by object type against the caller's type pair and mask
   (indexing vcSceneObjectTypes_VA by MEM16(esi_2 + 0x9Eu) and testing MEM32(esi_2 + 0x90u)), invokes
   each matching object type's intersection callback via x86_icall, keeps the nearest hit by comparing
   FLOAT_AT(edi + 0x10u) with FLOAT_AT(ebx + 0x18u), and recurses into the node's child nodes at +0xC,
   +0x10, +0x14 and +0x18. */
uint32_t SceneHitTreeNodeFindNearestHit(uint32_t ecx, uint32_t node, uint32_t ray, uint32_t arg2, uint32_t filter, uint32_t hit_found)
{
	uint8_t flags = 0;
	uint32_t arg0 = 0, arg2_2 = 0, arg3 = 0, eax = 0, ebp = 0, edi = 0, esi = 0, hit = 0, inside = 0, node_2 = 0, ray_2 = 0, ray_3 = 0, sphere = 0;
	uint32_t stack = 0, saved_hit_found = 0, saved_filter = 0, saved_arg2 = 0, saved_node = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x2Cu;
	saved_node = node;
	saved_arg2 = arg2;
	saved_filter = filter;
	saved_hit_found = hit_found;
	ebp = hit_found;
	esi = arg2;
	t1 = esi & 1u;
	MEM32(g_esp) = 0u;
	stack = t1;
	if (t1 == 0u || MEM32(ebp) == 0u)
	{
		ray_2 = ray;
		node_2 = node;
		inside = g_esp;
		hit = g_esp + 0x10u;
		flags = 0u;
		sphere = node_2 + 0x1Cu;
		ray_3 = ray_2;
		RayIntersectSphere(ray_3, sphere, flags, hit, inside, &eax, &ecx);
		if (eax == 0u && MEM32(g_esp) == 0u)
		{
			g_esp = g_esp + 0x2Cu;
			return ecx;
		}
		eax = MEM32(node_2);
		edi = saved_filter;
		MEM32(g_esp + 8u) = eax;
		if (eax != 0u)
		{
			MEM32(g_esp + 4u) = eax;
			do
			{
				ecx = MEM32(g_esp + 4u);
				esi = MEM32(ecx + 0x10u);
				eax = MEM32(esi + 0x9Cu);
				if (eax != MEM32(edi) && eax != MEM32(edi + 4u))
				{
					t2 = ~(MEM32(esi + 0x90u) >> 4) & 1u;
					ebp = MEM16(esi + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
					MEM32(g_esp + 0xCu) = t2;
					if (t2 != 0u && (~MEM32(edi + 8u) & MEM32(esi + 0x94u)) != 0u)
					{
						inside = g_esp;
						hit = g_esp + 0x10u;
						flags = 0u;
						sphere = ecx;
						ray_3 = ray_2;
						RayIntersectSphere(ray_3, sphere, flags, hit, inside, &eax, &ecx);
						if (eax != 0u || MEM32(g_esp) != 0u)
						{
							eax = MEM32(ebp + 0x1Cu);
							if (eax != 0u)
							{
								arg3 = edi;
								arg2_2 = saved_arg2;
								ray = ray_2;
								arg0 = MEM32(esi + 0x9Cu);
								x86_icall(eax, 0x00119872u, 0x00119874u, 4, arg0, ray, arg2_2, arg3);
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
				eax = MEM32(MEM32(g_esp + 4u) + 0x14u);
				t3 = MEM32(g_esp + 8u);
				MEM32(g_esp + 4u) = eax;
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
			{
				hit_found = ebp;
				filter = edi;
				arg2_2 = esi;
				ray = ray_2;
				node = eax;
				ecx = SceneHitTreeNodeFindNearestHit(ecx, node, ray, arg2_2, filter, hit_found);
			}
			if (stack != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			eax = MEM32(saved_node + 0x10u);
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
			{
				hit_found = ebp;
				filter = edi;
				arg2_2 = esi;
				ray = ray_2;
				node = eax;
				ecx = SceneHitTreeNodeFindNearestHit(ecx, node, ray, arg2_2, filter, hit_found);
			}
			if (stack != 0u && MEM32(ebp) != 0u)
			{
				g_esp = g_esp + 0x2Cu;
				return ecx;
			}
			eax = MEM32(saved_node + 0x14u);
			ecx = MEM32(eax + 4u);
			if (ecx != 0u)
			{
				hit_found = ebp;
				filter = edi;
				arg2_2 = esi;
				ray = ray_2;
				node = eax;
				ecx = SceneHitTreeNodeFindNearestHit(ecx, node, ray, arg2_2, filter, hit_found);
			}
			if (stack == 0u || MEM32(ebp) == 0u)
			{
				eax = MEM32(saved_node + 0x18u);
				ecx = MEM32(eax + 4u);
				if (ecx != 0u)
				{
					hit_found = ebp;
					filter = edi;
					arg2_2 = esi;
					ray = ray_2;
					node = eax;
					ecx = SceneHitTreeNodeFindNearestHit(ecx, node, ray, arg2_2, filter, hit_found);
				}
			}
		}
	}
	g_esp = g_esp + 0x2Cu;
	return ecx;
}

/* Recursively walks the scene graph node's children (offsets 0xC, 0x10, 0x14, 0x18), tests each object
   against the sphere arg2 with SphereIntersectClassify, and for objects whose scene-object type entry in
   vcSceneObjectTypes_VA has a callback at +0xC calls it with the object's +0x9C id and the sphere. */
void SceneHitTreeNodeSweepSphere(uint32_t node, uint32_t query, uint32_t sphere, uint32_t inside, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, sphere_a = 0, sphere_b = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = node;
	MEM32(g_esp + 8u) = query;
	MEM32(g_esp + 0xCu) = sphere;
	MEM32(g_esp + 0x10u) = inside;
	g_esp = g_esp - 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	for (;;)
	{
		if (MEM32(g_esp + 0x28u) == 0u)
		{
			ecx = MEM32(g_esp + 0x24u);
			eax = MEM32(g_esp + 0x1Cu) + 0x1Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			sphere_a = MEM32(g_esp);
			sphere_b = MEM32(g_esp + 4u);
			eax = SphereIntersectClassify(sphere_a, sphere_b);
			g_esp = g_esp + 8u;
			if (eax == 0u)
				break;
			if (eax == 2u)
				MEM32(g_esp + 0x28u) = 1u;
		}
		ebp_2 = MEM32(g_esp + 0x1Cu);
		eax = MEM32(ebp_2);
		MEM32(g_esp + 0x14u) = eax;
		if (eax != 0u)
		{
			ebp_2 = eax;
			do
			{
				esi_2 = MEM32(ebp_2 + 0x10u);
				ecx = MEM32(esi_2 + 0x9Cu);
				if (ecx != MEM32(ebx_2 + 0x1Cu))
				{
					t1 = ~(MEM32(esi_2 + 0x90u) >> 4) & 1u;
					edi_2 = MEM16(esi_2 + 0x9Eu) * 5u * 8u + vcSceneObjectTypes_VA;
					MEM32(g_esp + 0x10u) = t1;
					if (t1 != 0u)
					{
						t2 = ~MEM32(ebx_2 + 0x20u) & MEM32(esi_2 + 0x94u);
						MEM32(g_esp + 0x10u) = t2;
						if (t2 != 0u)
						{
							if (MEM32(g_esp + 0x28u) != 0u)
							{
								eax = MEM32(edi_2 + 0xCu);
								if (eax != 0u)
								{
									edx = MEM32(g_esp + 0x24u);
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ebx_2;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									x86_icall(eax, 0x00119A5Du, 0x00119A5Fu, 0);
									g_esp = g_esp + 0xCu;
								}
							}
							else
							{
								ecx = MEM32(g_esp + 0x24u);
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ebp_2;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = ecx;
								sphere_a = MEM32(g_esp);
								sphere_b = MEM32(g_esp + 4u);
								eax = SphereIntersectClassify(sphere_a, sphere_b);
								g_esp = g_esp + 8u;
								if (eax != 0u)
								{
									eax = MEM32(edi_2 + 0xCu);
									if (eax != 0u)
									{
										ecx = MEM32(esi_2 + 0x9Cu);
										edx = MEM32(g_esp + 0x24u);
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edx;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ebx_2;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = ecx;
										x86_icall(eax, 0x00119A5Du, 0x00119A5Fu, 0);
										g_esp = g_esp + 0xCu;
									}
								}
							}
						}
					}
				}
				ebp_2 = MEM32(ebp_2 + 0x14u);
			} while (ebp_2 != MEM32(g_esp + 0x14u));
			ebp_2 = MEM32(g_esp + 0x1Cu);
		}
		eax = MEM32(ebp_2 + 0xCu);
		if (eax == 0u)
			break;
		edi_2 = MEM32(g_esp + 0x24u);
		esi_2 = MEM32(g_esp + 0x28u);
		if (MEM32(eax + 4u) != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			node = MEM32(g_esp);
			query = MEM32(g_esp + 4u);
			sphere = MEM32(g_esp + 8u);
			inside = MEM32(g_esp + 0xCu);
			SceneHitTreeNodeSweepSphere(node, query, sphere, inside, &ebx_2, &ebp_2, &esi_2, &edi_2);
			g_esp = g_esp + 0x10u;
		}
		eax = MEM32(ebp_2 + 0x10u);
		if (MEM32(eax + 4u) != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			node = MEM32(g_esp);
			query = MEM32(g_esp + 4u);
			sphere = MEM32(g_esp + 8u);
			inside = MEM32(g_esp + 0xCu);
			SceneHitTreeNodeSweepSphere(node, query, sphere, inside, &ebx_2, &ebp_2, &esi_2, &edi_2);
			g_esp = g_esp + 0x10u;
		}
		eax = MEM32(ebp_2 + 0x14u);
		if (MEM32(eax + 4u) != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			node = MEM32(g_esp);
			query = MEM32(g_esp + 4u);
			sphere = MEM32(g_esp + 8u);
			inside = MEM32(g_esp + 0xCu);
			SceneHitTreeNodeSweepSphere(node, query, sphere, inside, &ebx_2, &ebp_2, &esi_2, &edi_2);
			g_esp = g_esp + 0x10u;
		}
		eax = MEM32(ebp_2 + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		MEM32(g_esp + 0x1Cu) = eax;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0x14u;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Walks the scene object hierarchy and inserts each object into vcSceneBoundsTree with vcQuadtreeInsert
   using the object's position (object+0x24) and half the diagonal of its bounds box (object+0x60, or -1
   when the box is empty), storing the returned handle at object+0xB4. */
uint32_t SceneBoundsTreeInsertObjects(uint32_t edx, uint32_t node)
{
	uint32_t centre = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, object = 0, radius = 0, tree = 0, vc_quadtree_entry = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = node;
	for (;;)
	{
		ebx = stack_200000;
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
					stack_C = ecx;
					stack_8 = ecx + 0xCu;
					ebx = stack_8;
					ecx = stack_C;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
					ebx = stack_200000;
					stack_C = float_to_bits((float)x87_round(x87_float(stack) * 0.5));
				}
				else
					stack_C = 0xBF800000u;
				edx = vcSceneBoundsTree;
				object = esi;
				radius = stack_C;
				centre = esi + 0x24u;
				tree = edx;
				vcQuadtreeInsert(tree, centre, radius, object, &vc_quadtree_entry, &edx);
				MEM32(esi + 0xB4u) = vc_quadtree_entry;
				edi = MEM32(edi + 0x14u);
			} while (edi != ebp);
		}
		eax = MEM32(ebx + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
		{
			node = eax;
			edx = SceneBoundsTreeInsertObjects(edx, node);
		}
		eax = MEM32(ebx + 0x10u);
		if (MEM32(eax + 4u) != 0u)
		{
			node = eax;
			edx = SceneBoundsTreeInsertObjects(edx, node);
		}
		eax = MEM32(ebx + 0x14u);
		if (MEM32(eax + 4u) != 0u)
		{
			node = eax;
			edx = SceneBoundsTreeInsertObjects(edx, node);
		}
		eax = MEM32(ebx + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		stack_200000 = eax;
	}
	return edx;
}

/* Walks the scene object hierarchy and inserts each object into vcSceneHitTree with vcQuadtreeInsert
   using the object's position (object+0x24) and half the diagonal of its hit box (object+0x78, or -1
   when the box is empty), storing the returned handle at object+0xB8. */
uint32_t SceneHitTreeInsertObjects(uint32_t edx, uint32_t node)
{
	uint32_t centre = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, object = 0, radius = 0, tree = 0, vc_quadtree_entry = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = node;
	for (;;)
	{
		ebx = stack_200000;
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
					stack_C = ecx;
					stack_8 = ecx + 0xCu;
					ebx = stack_8;
					ecx = stack_C;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
					ebx = stack_200000;
					stack_C = float_to_bits((float)x87_round(x87_float(stack) * 0.5));
				}
				else
					stack_C = 0xBF800000u;
				edx = vcSceneHitTree;
				object = esi;
				radius = stack_C;
				centre = esi + 0x24u;
				tree = edx;
				vcQuadtreeInsert(tree, centre, radius, object, &vc_quadtree_entry, &edx);
				MEM32(esi + 0xB8u) = vc_quadtree_entry;
				edi = MEM32(edi + 0x14u);
			} while (edi != ebp);
		}
		eax = MEM32(ebx + 0xCu);
		if (eax == 0u)
			break;
		if (MEM32(eax + 4u) != 0u)
		{
			node = eax;
			edx = SceneHitTreeInsertObjects(edx, node);
		}
		eax = MEM32(ebx + 0x10u);
		if (MEM32(eax + 4u) != 0u)
		{
			node = eax;
			edx = SceneHitTreeInsertObjects(edx, node);
		}
		eax = MEM32(ebx + 0x14u);
		if (MEM32(eax + 4u) != 0u)
		{
			node = eax;
			edx = SceneHitTreeInsertObjects(edx, node);
		}
		eax = MEM32(ebx + 0x18u);
		if (MEM32(eax + 4u) == 0u)
			break;
		stack_200000 = eax;
	}
	return edx;
}

/* Creates vcSceneBoundsTree and vcSceneHitTree with vcQuadtreeCreate, fills them by calling
   SceneBoundsTreeInsertObjects and SceneHitTreeInsertObjects, then frees the previous two trees with
   vcQuadtreeDestroy. */
void SceneTreesRebuild(uint32_t world_size, uint32_t bounds_levels, uint32_t hit_levels)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, node = 0, tree = 0, world_size_2 = 0;
	uint32_t saved_hit_levels = 0, saved_world_size = 0;

	g_esp = g_esp - 0x10u;
	saved_world_size = world_size;
	saved_hit_levels = hit_levels;
	edx = bounds_levels;
	world_size_2 = world_size;
	esi = vcSceneBoundsTree;
	edi = vcSceneHitTree;
	arg2 = 0x800u;
	ecx = g_esp;
	arg1 = ecx;
	arg0 = edx;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = world_size_2;
	vcQuadtreeCreate(ecx, arg0, arg1, arg2, &eax, &edx);
	edx = saved_hit_levels;
	arg2 = 0x800u;
	ecx = g_esp;
	vcSceneBoundsTree = eax;
	arg1 = ecx;
	arg0 = edx;
	MEM32(g_esp + 0xCu) = saved_world_size;
	vcQuadtreeCreate(ecx, arg0, arg1, arg2, &eax, &edx);
	vcSceneHitTree = eax;
	node = MEM32(esi + 4u);
	edx = SceneBoundsTreeInsertObjects(edx, node);
	node = MEM32(edi + 4u);
	edx = SceneHitTreeInsertObjects(edx, node);
	tree = esi;
	vcQuadtreeDestroy(tree, &ignored, &edx);
	tree = edi;
	vcQuadtreeDestroy(tree, &ignored, &edx);
	g_esp = g_esp + 0x10u;
}

/* Works out a scene object's rotation and position in its parent's frame (at a slot of the parent, or at
   the parent's origin), unless its flags keep them. */
uint32_t vcSceneObjectPlaceInParent(uint32_t arg0, uint32_t arg1, uint32_t arg2)
{
	uint32_t a = 0, b = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, matrix = 0, matrix_2 = 0, out = 0, parent_handle = 0, position = 0, vector = 0;
	uint32_t stack = 0, stack_44 = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x3Cu;
	stack_200000 = arg0;
	esi = stack_200000;
	eax = MEM32(esi + 0xB0u);
	if (eax != 0xFFFFFFFFu)
	{
		position = g_esp + 0xCu;
		edx = arg2;
		matrix = g_esp + 0x18u;
		parent_handle = eax;
		handle = edx;
		SceneObjectGetWorldTransform(handle, parent_handle, matrix, position);
		if (((MEM32(esi + 0x90u) >> 8) & 0x40u) == 0u)
		{
			b = esi;
			a = g_esp + 0x18u;
			out = esi + 0x30u;
			Matrix3x3MultiplyTransposeLeft(out, a, b);
		}
		eax = MEM32(esi + 0x90u);
		if ((int8_t)(eax >> 8) >= 0)
		{
			stack = g_esp + 0xCu;
			stack_44 = esi + 0x24u;
			stack_200000 = g_esp;
			ebx = stack_44;
			ecx = stack;
			eax = stack_200000;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			vector = g_esp;
			matrix_2 = g_esp + 0x18u;
			out = esi + 0x54u;
			Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector, &eax, &ignored);
		}
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	edi = arg1;
	if (((MEM32(esi + 0x90u) >> 8) & 0x40u) == 0u)
	{
		b = esi;
		a = edi;
		out = esi + 0x30u;
		Matrix3x3MultiplyTransposeLeft(out, a, b);
	}
	eax = MEM32(esi + 0x90u);
	if ((int8_t)(eax >> 8) < 0)
	{
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	stack_44 = edi + 0x24u;
	stack = esi + 0x24u;
	stack_200000 = g_esp;
	ebx = stack;
	ecx = stack_44;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	vector = g_esp;
	matrix_2 = edi;
	out = esi + 0x54u;
	Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector, &eax, &ignored);
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Computes an object's world transform: if the parent handle at offset 0xB0 is set it fetches the parent
   matrix through SceneObjectGetWorldTransform and multiplies it into the object's own matrix at 0x30
   with Matrix3x3Multiply, then maps the local point at 0x24 into 0x54 with vcTransformPoint unless the
   flags at offset 0x90 disable it. */
void ObjectUpdateWorldTransform(uint32_t object, uint32_t parent_transform, uint32_t handle)
{
	uint32_t a = 0, b = 0, eax = 0, handle_2 = 0, ignored = 0, matrix = 0, object_2 = 0, out = 0, parent_handle = 0, parent_transform_2 = 0, point = 0, position = 0, rotation = 0;
	uint32_t saved_handle = 0;

	g_esp = g_esp - 0x30u;
	saved_handle = handle;
	object_2 = object;
	eax = MEM32(object_2 + 0xB0u);
	if (eax != 0xFFFFFFFFu)
	{
		position = g_esp;
		matrix = g_esp + 0xCu;
		parent_handle = eax;
		handle_2 = saved_handle;
		SceneObjectGetWorldTransform(handle_2, parent_handle, matrix, position);
		if (((MEM32(object_2 + 0x90u) >> 8) & 0x40u) == 0u)
		{
			b = object_2 + 0x30u;
			a = g_esp + 0xCu;
			out = object_2;
			Matrix3x3Multiply(out, a, b);
		}
		if ((int8_t)(MEM32(object_2 + 0x90u) >> 8) >= 0)
		{
			position = g_esp;
			point = object_2 + 0x54u;
			rotation = g_esp + 0xCu;
			out = object_2 + 0x24u;
			x86_call(vcTransformPoint_entry, 0x0011A1CCu, 4, out, rotation, point, position);
			ignored = g_edx;
		}
		g_esp = g_esp + 0x30u;
		return;
	}
	parent_transform_2 = parent_transform;
	if (((MEM32(object_2 + 0x90u) >> 8) & 0x40u) == 0u)
	{
		b = object_2 + 0x30u;
		a = parent_transform_2;
		out = object_2;
		Matrix3x3Multiply(out, a, b);
	}
	if ((int8_t)(MEM32(object_2 + 0x90u) >> 8) < 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	position = parent_transform_2 + 0x24u;
	point = object_2 + 0x54u;
	rotation = parent_transform_2;
	out = object_2 + 0x24u;
	x86_call(vcTransformPoint_entry, 0x0011A16Du, 4, out, rotation, point, position);
	ignored = g_edx;
	g_esp = g_esp + 0x30u;
}

/* The same for its hit bounds and vcSceneHitTree; with a radius under a ten-thousandth it moves an entry
   it has to a centre it did not work out (whatever its stack held) before letting go of it. */
void vcSceneObjectInsertHitBounds(uint32_t esi, uint32_t arg0, uint32_t arg1, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t box = 0, centre = 0, centre_2 = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, entry = 0, object = 0, out = 0, point = 0, position = 0, radius = 0, radius_2 = 0, rotation = 0, tree = 0, vc_quadtree_entry = 0;
	uint32_t stack_1C = 0, stack_20 = 0, stack_24 = 0, saved_arg1 = 0, saved_arg0 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_arg0 = arg0;
	saved_arg1 = arg1;
	edx = esi + 0x78u;
	if (!(FLOAT_AT(esi + 0x78u) > FLOAT_AT(edx + 0xCu)) || !(FLOAT_AT(edx + 4u) > FLOAT_AT(edx + 0x10u)) || !(FLOAT_AT(edx + 8u) > FLOAT_AT(edx + 0x14u)))
	{
		eax = edx;
		stack_24 = eax;
		stack_20 = eax + 0xCu;
		ebx = stack_20;
		ecx = stack_24;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_1C = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		f0 = x87_round(x87_float(stack_1C) * 0.5);
		stack_24 = float_to_bits((float)f0);
		if (f0 >= 0.0001f)
		{
			centre_2 = g_esp + 0xCu;
			box = edx;
			x86_call(vcBoxCenter_entry, 0x0011A61Au, 2, box, centre_2);
			position = saved_arg1;
			point = g_esp + 0xCu;
			rotation = saved_arg0;
			out = g_esp;
			x86_call(vcTransformPoint_entry, 0x0011A633u, 4, out, rotation, point, position);
			edx = g_edx;
		}
	}
	else
		stack_24 = 0xBF800000u;
	eax = MEM32(esi + 0xB8u);
	if (eax != 0u)
	{
		radius = stack_24;
		centre = g_esp;
		entry = eax;
		tree = vcSceneHitTree;
		vcQuadtreeMove(tree, entry, centre, radius, &eax, &edx);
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
	object = esi;
	radius_2 = edx;
	centre_2 = g_esp;
	tree = vcSceneHitTree;
	vcQuadtreeInsert(tree, centre_2, radius_2, object, &vc_quadtree_entry, &edx);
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
	uint32_t position_2 = 0, position_3 = 0, rotation_2 = 0, rotation_3 = 0, vc_scene_object = 0;

	rotation_2 = rotation;
	vc_scene_object = object;
	flags = (uint8_t)vcSceneObject_flags(vc_scene_object);
	position_2 = position;
	if ((flags & 4u) == 0u)
	{
		position_3 = position_2;
		rotation_3 = rotation_2;
		g_esi = vc_scene_object;
		x86_call(vcSceneObjectInsertBounds_entry, 0x0011A6D2u, 2, rotation_3, position_3);
		*p_eax = g_eax;
		*p_edx = g_edx;
	}
	if ((flags & 0x10u) == 0u)
	{
		position_3 = position_2;
		rotation_3 = rotation_2;
		vcSceneObjectInsertHitBounds(vc_scene_object, rotation_3, position_3, p_eax, p_edx);
	}
}

/* Resolves an object handle through vcObjectCacheHandle and vcClassByType and hands the object's bounds
   (fields at +0xC..+0x18) to SceneBoundsTreeNodeGiveLight with vcSceneBoundsTree, passing 0 when bit 4
   of the flags byte at +0x24 is set and 1 otherwise. */
void SceneBoundsTreeGiveLight(uint32_t handle, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint8_t edx_2 = 0;
	uint32_t ecx = 0, edx = 0, handle_2 = 0, handle_3 = 0, inside = 0, node = 0, sphere = 0;
	uint8_t t1 = 0;

	handle_2 = handle;
	g_esp = g_esp - 0x10u;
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
	MEM32(g_esp) = MEM32(ecx + 0xCu);
	MEM32(g_esp + 4u) = MEM32(ecx + 0x10u);
	MEM32(g_esp + 8u) = MEM32(ecx + 0x14u);
	MEM32(g_esp + 0xCu) = MEM32(ecx + 0x18u);
	edx_2 = MEM8(ecx + 0x24u);
	ecx = vcSceneBoundsTree;
	t1 = edx_2 & 4u;
	edx = MEM32(ecx + 4u);
	if (t1 == 0u)
	{
		inside = 1u;
		handle_3 = handle_2;
		sphere = g_esp;
		node = edx;
		SceneBoundsTreeNodeGiveLight(ecx, node, sphere, handle_3, inside, p_eax, p_ebx, p_ebp, p_esi, p_edi);
		g_esp = g_esp + 0x10u;
		return;
	}
	inside = 0u;
	handle_3 = handle_2;
	sphere = g_esp;
	node = edx;
	SceneBoundsTreeNodeGiveLight(ecx, node, sphere, handle_3, inside, p_eax, p_ebx, p_ebp, p_esi, p_edi);
	g_esp = g_esp + 0x10u;
}

/* Walks vcSceneHitTree through SceneHitTreeNodeFindNearestHit to find the nearest hit within a maximum
   distance, writes the hit point into the output, and returns 1 on a hit or 0 when the nearest distance
   is not less than the limit. */
void SceneHitTreeFindNearestHit(uint32_t ray, uint32_t filter, uint32_t hit, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, filter_2 = 0, filter_3 = 0, hit_found = 0, node = 0, ray_2 = 0, ray_3 = 0;
	uint32_t stack_1FFFF8 = 0, saved_ray = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	saved_ray = ray;
	stack_1FFFF8 = hit;
	esi = stack_1FFFF8;
	ray_2 = ray;
	ecx = MEM32(ray_2 + 0x18u);
	hit_found = g_esp;
	MEM32(g_esp) = 0u;
	MEM32(esi + 0xCu) = 0u;
	filter_2 = esi;
	MEM32(g_esp + 4u) = ecx;
	ecx = vcSceneHitTree;
	filter_3 = filter;
	MEM32(esi + 0x10u) = 0x7F7FFFFFu;
	ray_3 = ray_2;
	node = MEM32(ecx + 4u);
	ecx = SceneHitTreeNodeFindNearestHit(ecx, node, ray_3, filter_3, filter_2, hit_found);
	if (!(FLOAT_AT(esi + 0x10u) < FLOAT_AT(g_esp + 4u)))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	stack_1FFFF8 = MEM32(esi + 0x10u);
	MEM32(g_esp + 8u) = ray_2 + 0xCu;
	MEM32(g_esp + 4u) = esi + 0x20u;
	ebx = MEM32(g_esp + 8u);
	ecx = saved_ray;
	eax = MEM32(g_esp + 4u);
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

/* Tests a ray against vcSceneHitTree with BoundingSphereMerge, RayPlaneIntersect and Vector3DotProduct,
   recursing through the tree and returning 1 with the hit position and normal when it hits. */
uint32_t SceneHitTreeSweepSphere(uint32_t trace, uint32_t hit_position)
{
	bool L_11ADF9 = false;
	uint32_t a = 0, a_2 = 0, arg0 = 0, b = 0, b_2 = 0, base = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, inside = 0, node = 0, normal = 0, origin = 0, other_sphere = 0, out = 0, plane_point = 0, query = 0, result = 0, scale = 0, scale_2 = 0, sphere = 0, sphere_2 = 0, vector = 0, vector_2 = 0, vector_3 = 0;
	uint32_t stack_D4 = 0, stack_D8 = 0, stack_EC = 0, saved_hit_position = 0, saved_trace = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xD0u;
	saved_trace = trace;
	saved_hit_position = hit_position;
	ebp = trace;
	esi = ebp + 0x10u;
	edi = ebp + 0x30u;
	vector = esi;
	result = edi;
	Vector3NormalizeReturnLength(result, vector, &ignored, &f0);
	MEMF(ebp + 0x3Cu) = (float)f0;
	if (f0 <= 0.001f)
	{
		eax = 0u;
		g_esp = g_esp + 0xD0u;
		return eax;
	}
	stack_D8 = esi;
	stack_D4 = g_esp + 0x10u;
	ebx = saved_trace;
	ecx = stack_D8;
	eax = stack_D4;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = MEM32(ebp + 0xCu);
	eax = MEM32(g_esp + 0x14u);
	MEM32(g_esp) = MEM32(g_esp + 0x10u);
	MEM32(g_esp + 0xCu) = ecx;
	ecx = MEM32(g_esp + 0x18u);
	ebx = 0u;
	other_sphere = ebp;
	sphere = g_esp;
	MEM32(ebp + 0x40u) = 0x7F7FFFFFu;
	MEM32(ebp + 0x54u) = 0xBF800000u;
	MEM32(ebp + 0x2Cu) = 0u;
	MEM32(ebp + 0x50u) = 0u;
	MEM32(g_esp + 4u) = eax;
	MEM32(g_esp + 8u) = ecx;
	BoundingSphereMerge(sphere, other_sphere);
	ecx = vcSceneHitTree;
	inside = 0u;
	sphere_2 = g_esp;
	MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(g_esp + 0xCu) + 0.002f);
	query = ebp;
	node = MEM32(ecx + 4u);
	SceneHitTreeNodeSweepSphere(node, query, sphere_2, inside, &ebx, &ebp, &esi, &edi);
	eax = MEM32(ebp + 0x2Cu);
	ecx = MEM32(ebp + 0x64u);
	MEM32(ebp + 0x28u) = eax;
	MEM32(ebp + 0x24u) = ecx;
	if (eax == ebx)
	{
		f0_2 = x87_round(FLOAT_AT(ebp + 0x3Cu) - 0.001f);
		if (!(0.0f > f0_2))
			stack_D4 = float_to_bits((float)f0_2);
		else
			stack_D4 = ebx;
		stack_D8 = edi;
		ebx = stack_D8;
		ecx = saved_trace;
		eax = saved_trace;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_D4));
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_D4)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_D4)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		eax = 0u;
		g_esp = g_esp + 0xD0u;
		return eax;
	}
	arg0 = eax;
	eax = x86_icall(MEM32((eax >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011AC33u, 0x0011AC3Au, 1, arg0);
	if ((MEM8(eax + 0x90u) & 0x20u) == 0u)
	{
		ecx = MEM32(ebp + 0x50u);
		if (ecx == ebx)
		{
			if (!(FLOAT_AT(ebp + 0x40u) > 0.001f))
			{
				if (ecx == ebx)
				{
					MEM32(g_esp + 0x1Cu) = edi;
					stack_D4 = esi;
					ebx = MEM32(g_esp + 0x1Cu);
					eax = stack_D4;
					f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBB03126Fu));
					t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBB03126Fu));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBB03126Fu));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t5;
					eax = 1u;
					g_esp = g_esp + 0xD0u;
					return eax;
				}
				L_11ADF9 = true;
			}
			if (!L_11ADF9)
			{
				scale = float_to_bits((float)x87_round(FLOAT_AT(ebp + 0x40u) - 0.001f));
				vector_3 = edi;
				base = ebp;
				out = ebp;
				VectorScaleAdd(out, base, vector_3, scale, &ignored_2, &ignored);
				if (saved_hit_position == ebx)
				{
					MEM32(esi) = ebx;
					MEM32(ebp + 0x14u) = ebx;
					MEM32(ebp + 0x18u) = ebx;
					eax = 1u;
					g_esp = g_esp + 0xD0u;
					return eax;
				}
				ecx = MEM32(ebp + 0x44u);
				b_2 = ebp + 0x44u;
				MEM32(g_esp + 0x30u) = MEM32(ebp + 0x48u);
				MEM32(g_esp + 0x2Cu) = ecx;
				a = ebp;
				out = g_esp + 0x20u;
				MEM32(g_esp + 0x34u) = MEM32(ebp + 0x4Cu);
				ecx = VectorSubtract(out, a, b_2);
				vector_2 = g_esp + 0x20u;
				VectorNormalize(ecx, vector_2, &ignored_2, &ebx, &ebp, &ignored64);
				b = edi;
				a_2 = g_esp + 0x20u;
				f0 = Vector3DotProduct(a_2, b);
				if (!(f0 < -0.98f))
				{
					scale = float_to_bits((float)x87_round(FLOAT_AT(ebp + 0x3Cu) - FLOAT_AT(ebp + 0x40u)));
					vector_3 = edi;
					base = g_esp + 0x2Cu;
					out = g_esp + 0x50u;
					VectorScaleAdd(out, base, vector_3, scale, &ignored_2, &ignored);
					scale_2 = 0xBF800000u;
					vector = g_esp + 0x20u;
					out = g_esp + 0x5Cu;
					VectorScale(out, vector, scale_2);
					normal = g_esp + 0x5Cu;
					plane_point = g_esp + 0x2Cu;
					direction = g_esp + 0x20u;
					origin = g_esp + 0x50u;
					f0 = RayPlaneIntersect(origin, direction, plane_point, normal);
					if (f0 < 0.0f)
						f0 = 0.0f;
					scale = float_to_bits((float)x87_round(f0 + 0.002f));
					vector_3 = g_esp + 0x20u;
					base = g_esp + 0x50u;
					out = g_esp + 0x38u;
					VectorScaleAdd(out, base, vector_3, scale, &ignored_2, &ignored);
					b_2 = ebp + 0x44u;
					a = g_esp + 0x38u;
					out = g_esp + 0x44u;
					VectorSubtract(out, a, b_2);
					ecx = MEM32(g_esp + 0x48u);
					edx = MEM32(g_esp + 0x4Cu);
					MEM32(esi) = MEM32(g_esp + 0x44u);
					MEM32(ebp + 0x14u) = ecx;
					MEM32(ebp + 0x18u) = edx;
					eax = 1u;
					g_esp = g_esp + 0xD0u;
					return eax;
				}
				MEM32(esi) = ebx;
				MEM32(ebp + 0x14u) = ebx;
				MEM32(ebp + 0x18u) = ebx;
				eax = 1u;
				g_esp = g_esp + 0xD0u;
				return eax;
			}
		}
		if ((uint32_t)SceneHitTreeSweepRetrying != ebx)
		{
			MEM32(g_esp + 0x1Cu) = edi;
			stack_D4 = esi;
			ebx = MEM32(g_esp + 0x1Cu);
			eax = stack_D4;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBB03126Fu));
			t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBB03126Fu));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBB03126Fu));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			eax = 1u;
			g_esp = g_esp + 0xD0u;
			return eax;
		}
		stack_EC = ebp + 0x44u;
		stack_D8 = float_to_bits((float)x87_round(FLOAT_AT(ebp + 0x54u) + 0.002f));
		x86_rep_movs32(g_esp + 0x68u, ebp, 0x1Au);
		a = ebp;
		out = g_esp + 0x78u;
		MEM32(g_esp + 0x8Cu) = 0xFFFFFFFFu;
		MEM32(g_esp + 0x90u) = ebx;
		b_2 = stack_EC;
		ecx = VectorSubtract(out, a, b_2);
		vector_2 = g_esp + 0x78u;
		VectorNormalize(ecx, vector_2, &ignored_2, &ebx, &ebp, &ignored64);
		scale_2 = stack_D8;
		vector = g_esp + 0x78u;
		out = g_esp + 0x78u;
		VectorScale(out, vector, scale_2);
		hit_position = 1u;
		trace = g_esp + 0x68u;
		SceneHitTreeSweepRetrying = 1u;
		SceneHitTreeSweepSphere(trace, hit_position);
		b_2 = ebp;
		a = g_esp + 0x68u;
		out = g_esp + 0x38u;
		SceneHitTreeSweepRetrying = ebx;
		VectorSubtract(out, a, b_2);
		eax = ebp + 0x58u;
		b_2 = g_esp + 0x38u;
		a = eax;
		out = eax;
		VectorAdd(out, a, b_2);
		edx = MEM32(g_esp + 0x68u);
		ecx = MEM32(g_esp + 0x70u);
		MEM32(ebp + 4u) = MEM32(g_esp + 0x6Cu);
		MEM32(ebp) = edx;
		MEM32(ebp + 8u) = ecx;
		eax = 1u;
		g_esp = g_esp + 0xD0u;
		return eax;
	}
	scale = float_to_bits((float)-x87_round(FLOAT_AT(ebp + 0x40u) + 0.001f));
	vector_3 = edi;
	base = esi;
	out = esi;
	VectorScaleAdd(out, base, vector_3, scale, &ignored_2, &ignored);
	scale = float_to_bits((float)x87_round(FLOAT_AT(ebp + 0x40u) + 0.001f));
	vector_3 = edi;
	base = ebp;
	out = ebp;
	VectorScaleAdd(out, base, vector_3, scale, &ignored_2, &ignored);
	eax = 1u;
	g_esp = g_esp + 0xD0u;
	return eax;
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
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, object_2 = 0, parent_transform = 0, position_2 = 0, position_3 = 0, position_4 = 0, rotation_2 = 0, rotation_3 = 0, rotation_4 = 0;
	uint32_t saved_place_in_parent = 0, saved_object = 0, stack = 0;

	stack = handle;
	saved_object = object;
	saved_place_in_parent = place_in_parent;
	position_2 = position;
	ebp = stack;
	eax = MEM32((ebp >> 16) * 5u * 8u + vcSceneObjectType_moved_VA(vcSceneObjectTypes_VA));
	rotation_2 = rotation;
	if (eax != 0u)
	{
		position_3 = position_2;
		rotation_3 = rotation_2;
		arg0 = ebp;
		x86_icall(eax, 0x0011CA69u, 0x0011CA6Bu, 3, arg0, rotation_3, position_3);
	}
	esi = saved_object;
	eax_2 = (uint8_t)MEM32(esi + 0x90u);
	stack = eax_2;
	if ((eax_2 & 4u) == 0u)
	{
		position_4 = position_2;
		rotation_4 = rotation_2;
		g_esi = esi;
		x86_call(vcSceneObjectInsertBounds_entry, 0x0011CA87u, 2, rotation_4, position_4);
		ignored = g_eax;
		ignored_2 = g_edx;
		eax_2 = (uint8_t)stack;
	}
	if ((eax_2 & 0x10u) == 0u)
	{
		position_4 = position_2;
		rotation_4 = rotation_2;
		vcSceneObjectInsertHitBounds(esi, rotation_4, position_4, &ignored, &ignored_2);
	}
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
	eax = saved_place_in_parent;
	MEM32(esi + 0x28u) = MEM32(position_2 + 4u);
	MEM32(esi + 0x2Cu) = MEM32(position_2 + 8u);
	if (eax != 0u)
	{
		ecx = MEM32(esi + 0xA0u);
		if (ecx != 0u)
		{
			arg0 = ecx;
			eax = x86_icall(MEM32((ecx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CAFCu, 0x0011CB03u, 1, arg0);
			arg2 = MEM32(esi + 0xA0u);
			arg1 = eax;
			arg0 = esi;
			eax = vcSceneObjectPlaceInParent(arg0, arg1, arg2);
		}
	}
	ebx = MEM32(esi + 0xA4u);
	if (ebx != 0u)
	{
		do
		{
			arg0 = ebx;
			eax = x86_icall(MEM32((ebx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB29u, 0x0011CB30u, 1, arg0);
			handle_2 = ebp;
			edi = eax;
			parent_transform = esi;
			object_2 = edi;
			ObjectUpdateWorldTransform(object_2, parent_transform, handle_2);
			place_in_parent = 0u;
			position = edi + 0x24u;
			rotation = edi;
			object = edi;
			handle = ebx;
			eax = SceneObjectUpdateTransformAndChildren(handle, object, rotation, position, place_in_parent);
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
	uint32_t eax = 0, esi = 0, handle_2 = 0, object = 0, place_in_parent = 0, position = 0, rotation = 0;
	uint32_t saved_pass_flags = 0, saved_initialize = 0;

	saved_initialize = initialize;
	saved_pass_flags = pass_flags;
	handle_2 = handle;
	handle = handle_2;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CB6Fu, 0x0011CB76u, 1, handle);
	esi = eax;
	if (saved_initialize != 0u)
	{
		place_in_parent = 0u;
		position = esi + 0x24u;
		rotation = esi;
		object = esi;
		handle = handle_2;
		SceneObjectUpdateTransformAndChildren(handle, object, rotation, position, place_in_parent);
	}
	eax = saved_pass_flags;
	if (eax != 0u)
	{
		object = esi;
		handle = handle_2;
		g_eax = eax;
		eax = x86_call(vcSceneObjectPassFlags_entry, 0x0011CBA3u, 2, handle, object);
	}
	return eax;
}

/* Puts a scene object where the matrix and the position say: runs its class's hook, inserts its bounds
   and hit bounds, copies the nine and three words in, places it in its parent and repeats for its
   children. */
uint32_t SceneObjectSetTransform(uint32_t handle, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, handle_2 = 0, object = 0, place_in_parent = 0, position_2 = 0, rotation = 0;
	uint32_t saved_position = 0, saved_matrix = 0;

	saved_matrix = matrix;
	saved_position = position;
	handle_2 = handle;
	handle = handle_2;
	eax = x86_icall(MEM32((handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011CBBEu, 0x0011CBC5u, 1, handle);
	place_in_parent = 1u;
	position_2 = saved_position;
	rotation = saved_matrix;
	object = eax;
	handle = handle_2;
	eax = SceneObjectUpdateTransformAndChildren(handle, object, rotation, position_2, place_in_parent);
	return eax;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SceneBoundsTreeNodeGiveLight(g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SceneHitTreeNodeSweepSphere(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	SceneBoundsTreeGiveLight(ARG32(0), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
