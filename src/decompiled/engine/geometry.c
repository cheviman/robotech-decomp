/**
 *    Name:        engine/geometry.c
 *    Description: the engine's geometry: boxes, spheres and planes, and where rays and sweeps meet them
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Transforms a ray's origin (difference of arg1 and arg3 through the 3x4 matrix arg2) and direction
   (arg1+0xC through Matrix3x3MultiplyVectorTransposed with matrix arg2) into arg0, copying arg1's +0x18
   field to arg0's. */
uint32_t RayTransformToLocalSpace(uint32_t local_ray, uint32_t ray, uint32_t transform, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, local_ray_2 = 0, local_ray_3 = 0, matrix = 0, out = 0, position_2 = 0, transform_2 = 0, transform_3 = 0, vector = 0;
	uint32_t stack = 0, stack_1FFFFC = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	stack_1FFFFC = ray;
	esi = stack_1FFFFC;
	local_ray_2 = local_ray;
	stack = g_esp;
	ebx = stack_1FFFFC;
	position_2 = position;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(position_2 + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(position_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(position_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_1FFFFC = g_esp;
	local_ray_3 = local_ray;
	transform_2 = transform;
	ecx = stack_1FFFFC;
	t2 = x87_round(FLOAT_AT(transform_2 + 0x18u) * FLOAT_AT(ecx + 8u));
	t3 = x87_round(FLOAT_AT(transform_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(transform_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(transform_2 + 4u) * FLOAT_AT(ecx))));
	t4 = x87_round(FLOAT_AT(transform_2 + 0x20u) * FLOAT_AT(ecx + 8u));
	t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(transform_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(transform_2 + 8u) * FLOAT_AT(ecx))));
	MEMF(local_ray_3) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(transform_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(transform_2) * FLOAT_AT(ecx))));
	MEMF(local_ray_3 + 4u) = (float)f1;
	MEMF(local_ray_3 + 8u) = (float)t5;
	transform_3 = transform;
	vector = esi + 0xCu;
	matrix = transform_3;
	out = local_ray_2 + 0xCu;
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored);
	MEM32(local_ray_2 + 0x18u) = MEM32(esi + 0x18u);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Transforms the difference of arg0 and arg1 by the matrix edx with Matrix3x3MultiplyVectorTransposed
   into esi, and copies edi's +0xC field into esi+0xC, or -1.0f when that field is negative. */
void CollisionTransformSegmentToLocalSpace(uint32_t edx, uint32_t esi, uint32_t segment, uint32_t position)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, matrix = 0, out = 0, position_2 = 0, segment_2 = 0, segment_3 = 0, vector = 0;
	uint32_t stack = 0;
	double f1 = 0, t1 = 0;

	segment_2 = segment;
	g_esp = g_esp - 0xCu;
	if (FLOAT_AT(segment_2 + 0xCu) < 0.0f)
	{
		MEM32(esi + 0xCu) = 0xBF800000u;
		g_esp = g_esp + 0xCu;
		return;
	}
	stack = g_esp;
	segment_3 = segment;
	position_2 = position;
	eax = stack;
	f1 = x87_round(FLOAT_AT(segment_3 + 4u) - FLOAT_AT(position_2 + 4u));
	t1 = x87_round(FLOAT_AT(segment_3 + 8u) - FLOAT_AT(position_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(segment_3) - FLOAT_AT(position_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = g_esp;
	matrix = edx;
	out = esi;
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	MEM32(esi + 0xCu) = MEM32(segment_2 + 0xCu);
	g_esp = g_esp + 0xCu;
}

/* Computes the ray/plane intersection parameter from the origin, direction and plane-point vectors
   against a plane normal, returning -1.0 when the direction is parallel to the plane. */
double RayPlaneIntersect(uint32_t origin, uint32_t direction, uint32_t plane_point, uint32_t normal)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	vector3 = normal;
	vector3_2 = plane_point;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack_8 = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	vector3 = normal;
	vector3_2 = origin;
	t2 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	vector3 = normal;
	vector3_2 = direction;
	t3 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack_C = float_to_bits((float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))));
	if (x87_float(stack_C) != 0.0f)
	{
		f0 = -x87_round(x87_round(-x87_float(stack_8) + x87_float(stack)) / x87_float(stack_C));
		return f0;
	}
	f0 = -1.0;
	return f0;
}

/* Hands back how far along a ray it first meets a sphere: the origin at arg0, the unit direction at arg1
   and the sphere at arg2 (centre at +0, radius at +0xC). It is the dot of the centre minus the origin
   with the direction, minus the square root of the radius squared minus how far the centre is from the
   ray; -1.0 when the ray misses it. SphereSweepAgainstBox and SphereSweepAgainstTriangles use it. */
double RaySphereIntersect(uint32_t origin, uint32_t direction, uint32_t sphere)
{
	uint32_t direction_2 = 0, eax = 0, ebx = 0, origin_2 = 0, sphere_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	stack_14 = g_esp;
	sphere_2 = sphere;
	origin_2 = origin;
	eax = stack_14;
	f1 = x87_round(FLOAT_AT(sphere_2 + 4u) - FLOAT_AT(origin_2 + 4u));
	t1 = x87_round(FLOAT_AT(sphere_2 + 8u) - FLOAT_AT(origin_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(sphere_2) - FLOAT_AT(origin_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_18 = g_esp;
	ebx = stack_18;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
	stack_14 = float_to_bits((float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
	stack = g_esp;
	ebx = stack;
	direction_2 = direction;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(direction_2 + 8u));
	stack_18 = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(direction_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(direction_2)))));
	f0 = FLOAT_AT(sphere + 0xCu);
	f0 = x87_round(x87_round(f0 * f0) - x87_round(x87_round(x87_float(stack_14) * x87_float(stack_14)) - x87_round(x87_float(stack_18) * x87_float(stack_18))));
	if (!(f0 < 0.0f))
	{
		f0 = x87_round(x87_float(stack_18) - x87_round(sqrt(f0)));
		g_esp = g_esp + 0xCu;
		return f0;
	}
	f0 = -1.0;
	g_esp = g_esp + 0xCu;
	return f0;
}

/* Traces a sphere along a direction against the collision triangle table at 0x1BA2D0, using
   CollisionTransformSegmentToLocalSpace to build the query and VectorClampToBounds, RaySphereIntersect
   and Vector3DotProduct to test each candidate, and writes the earliest hit distance, hit object,
   position and normal into the result at arg5. */
uint32_t SphereSweepAgainstBox(uint32_t box, uint32_t transform, uint32_t position, uint32_t arg3, uint32_t segment, uint32_t trace)
{
	bool L_11B3D8 = false;
	uint32_t a = 0, arg0 = 0, b = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, maximum = 0, origin = 0, position_2 = 0, segment_2 = 0, sphere = 0, transform_2 = 0;
	uint32_t saved_trace = 0, saved_arg3 = 0, saved_position = 0, saved_transform = 0, saved_box = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xA4u;
	saved_box = box;
	saved_transform = transform;
	saved_position = position;
	saved_arg3 = arg3;
	saved_trace = trace;
	transform_2 = transform;
	position_2 = position;
	segment_2 = segment;
	esi = g_esp + 0x50u;
	MEM32(g_esp + 0x78u) = 0u;
	CollisionTransformSegmentToLocalSpace(transform_2, esi, segment_2, position_2);
	ebp = saved_trace;
	MEM32(g_esp + 0x6Cu) = ebp + 0x30u;
	MEM32(g_esp + 0x4Cu) = g_esp + 0x34u;
	eax = MEM32(g_esp + 0x4Cu);
	ebx = saved_transform;
	ecx = MEM32(g_esp + 0x6Cu);
	t1 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
	t2 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
	t3 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
	t4 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	f0 = x87_round(FLOAT_AT(g_esp + 0x5Cu) + FLOAT_AT(ebp + 0x3Cu));
	ecx = 0u;
	edx = CollisionBoxFace_axis_b_VA(CollisionBoxFaces_VA);
	MEM32(g_esp + 0x6Cu) = 0u;
	MEM32(g_esp + 0x4Cu) = 0u;
	MEM32(g_esp + 0x70u) = CollisionBoxFace_axis_b_VA(CollisionBoxFaces_VA);
	MEMF(g_esp + 0x7Cu) = (float)x87_round(f0 + 0.001f);
	MEMF(g_esp + 0x60u) = (float)-FLOAT_AT(g_esp + 0x34u);
	MEMF(g_esp + 0x64u) = (float)-FLOAT_AT(g_esp + 0x38u);
	MEMF(g_esp + 0x68u) = (float)-FLOAT_AT(g_esp + 0x3Cu);
	do
	{
		esi = saved_box;
		ecx = (int32_t)ecx >> 1;
		eax = MEM32(edx - 8u);
		MEMF(g_esp) = (float)FLOAT_AT((MEM32(g_esp + 0x4Cu) + ecx) * 4u + CollisionBoxFaceNormals_VA);
		f0 = x87_round(FLOAT_AT(g_esp) * FLOAT_AT(esi + eax * 4u));
		f1 = x87_round(FLOAT_AT(g_esp) * f0);
		MEMF(g_esp + 4u) = (float)f1;
		MEMF(g_esp + 0x98u + ecx * 4u) = (float)f1;
		if (!(x87_round(FLOAT_AT(g_esp) * FLOAT_AT(g_esp + 0x50u + ecx * 4u)) < f0))
		{
			edi = g_esp + 0x34u + ecx * 4u;
			f0 = x87_round(FLOAT_AT(g_esp) * FLOAT_AT(edi));
			if (!(f0 < 0.001f) || !(f0 > -0.001f))
			{
				f0 = x87_round(FLOAT_AT(g_esp) * FLOAT_AT(g_esp + 0x5Cu));
				MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x50u);
				MEM32(g_esp + 0x2Cu) = MEM32(g_esp + 0x54u);
				MEM32(g_esp + 0x30u) = MEM32(g_esp + 0x58u);
				f0 = x87_round(FLOAT_AT(g_esp + 0x28u + ecx * 4u) - f0);
				MEMF(g_esp + 0x28u + ecx * 4u) = (float)f0;
				if (!(x87_round(x87_round(f0 - FLOAT_AT(g_esp + 4u)) * FLOAT_AT(g_esp)) < 0.0f))
				{
					if (FLOAT_AT(edi) != 0.0f)
					{
						f1 = x87_round(FLOAT_AT(g_esp + 4u) - f0);
						MEM32(g_esp + 0x14u) = g_esp + 0x34u;
						f1 = x87_round(f1 / FLOAT_AT(edi));
						MEM32(g_esp + 0x18u) = g_esp + 0x28u;
						MEM32(g_esp) = g_esp + 0x1Cu;
						MEMF(g_esp + 4u) = (float)f1;
						ebx = MEM32(g_esp + 0x14u);
						ecx = MEM32(g_esp + 0x18u);
						eax = MEM32(g_esp);
						t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 4u));
						t6 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 4u)) + FLOAT_AT(ecx));
						t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 4u)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t6;
						MEMF(eax + 4u) = (float)t7;
						f0 = FLOAT_AT(g_esp + 4u);
					}
					else
						f0 = -1.0;
				}
				else
				{
					f0 = x87_round(FLOAT_AT(g_esp + 4u) - f0);
					MEM32(g_esp + 0x1Cu) = MEM32(g_esp + 0x28u);
					f0 = x87_round(f0 * FLOAT_AT(g_esp));
					f1 = FLOAT_AT(g_esp);
					MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x2Cu);
					ecx = g_esp + 0x1Cu + ecx * 4u;
					MEM32(g_esp + 0x24u) = MEM32(g_esp + 0x30u);
					MEMF(ecx) = (float)x87_round(x87_round(f1 * f0) + FLOAT_AT(ecx));
				}
				if (!(fabs(f0) > FLOAT_AT(g_esp + 0x7Cu)))
				{
					ecx = MEM32(g_esp + 0x20u);
					MEMF(g_esp) = (float)f0;
					eax = MEM32(g_esp + 0x1Cu);
					edi = MEM32(edx);
					MEM32(g_esp + 0xCu) = ecx;
					MEM32(g_esp + 8u) = eax;
					maximum = esi + 0xCu;
					ecx = MEM32(edx - 4u);
					ebx = esi;
					esi = g_esp + 0x1Cu;
					edx = g_esp + 8u;
					MEM32(g_esp + 0x10u) = MEM32(g_esp + 0x24u);
					eax = VectorClampToBounds(ecx, edx, ebx, esi, edi, maximum);
					L_11B3D8 = eax != 0u;
					if (!L_11B3D8)
					{
						sphere = g_esp + 0x50u;
						direction = g_esp + 0x60u;
						origin = g_esp + 8u;
						f0_2 = RaySphereIntersect(origin, direction, sphere);
						MEMF(g_esp) = (float)f0_2;
						L_11B3D8 = f0_2 != -1.0;
						if (!L_11B3D8)
						{
							MEM32(g_esp) = 0x49742400u;
							esi = saved_arg3;
						}
					}
					if (L_11B3D8)
					{
						if (!(FLOAT_AT(g_esp) < 0.0f))
							esi = saved_arg3;
						else
						{
							esi = saved_arg3;
							arg0 = esi;
							eax = x86_icall(MEM32((esi >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011B3FDu, 0x0011B404u, 1, arg0);
							if ((MEM8(eax + 0x90u) & 0x20u) != 0u)
							{
								g_esp = g_esp + 0xA4u;
								return eax;
							}
							MEM32(g_esp + 0x18u) = g_esp + 0x50u;
							MEM32(g_esp + 4u) = g_esp + 8u;
							MEM32(g_esp + 0x14u) = g_esp + 0x80u;
							ebx = MEM32(g_esp + 4u);
							ecx = MEM32(g_esp + 0x18u);
							eax = MEM32(g_esp + 0x14u);
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
							t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t8;
							MEM32(g_esp + 0x14u) = g_esp + 0x34u;
							MEM32(g_esp + 0x18u) = g_esp + 0x80u;
							ebx = MEM32(g_esp + 0x18u);
							ecx = MEM32(g_esp + 0x14u);
							t9 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
							MEMF(g_esp + 0x74u) = (float)x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
							if (FLOAT_AT(g_esp + 0x74u) > -0.001f)
							{
								edx = MEM32(g_esp + 8u);
								ecx = MEM32(g_esp + 0x10u);
								MEMF(ebp + 0x54u) = (float)-FLOAT_AT(g_esp);
								MEM32(g_esp + 0x78u) = 1u;
								MEM32(ebp + 0x50u) = 1u;
								eax = MEM32(g_esp + 0xCu);
								MEM32(ebp + 0x2Cu) = esi;
								MEM32(ebp + 0x64u) = 0xFFFFFFFFu;
								MEM32(g_esp + 0x40u) = edx;
								MEM32(g_esp + 0x44u) = eax;
								MEM32(g_esp + 0x48u) = ecx;
							}
						}
					}
					if (MEM32(ebp + 0x50u) == 0u && FLOAT_AT(g_esp) >= 0.0f && FLOAT_AT(g_esp) < FLOAT_AT(ebp + 0x3Cu) && FLOAT_AT(g_esp) < FLOAT_AT(ebp + 0x40u))
					{
						MEM32(g_esp + 0x18u) = g_esp + 0x50u;
						MEM32(g_esp + 4u) = g_esp + 8u;
						MEM32(g_esp + 0x14u) = g_esp + 0x8Cu;
						ebx = MEM32(g_esp + 4u);
						ecx = MEM32(g_esp + 0x18u);
						eax = MEM32(g_esp + 0x14u);
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						t10 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t10;
						b = g_esp + 0x34u;
						a = g_esp + 0x8Cu;
						f0_2 = Vector3DotProduct(a, b);
						if (f0_2 > -0.001f)
						{
							edx = MEM32(g_esp + 8u);
							eax = MEM32(g_esp + 0xCu);
							MEM32(ebp + 0x40u) = MEM32(g_esp);
							ecx = MEM32(g_esp + 0x10u);
							MEM32(g_esp + 0x78u) = 1u;
							MEM32(ebp + 0x2Cu) = esi;
							MEM32(ebp + 0x64u) = 0xFFFFFFFFu;
							MEM32(g_esp + 0x40u) = edx;
							MEM32(g_esp + 0x44u) = eax;
							MEM32(g_esp + 0x48u) = ecx;
						}
					}
					edx = MEM32(g_esp + 0x70u);
				}
			}
		}
		ecx = MEM32(g_esp + 0x6Cu) + 1u;
		edi = MEM32(g_esp + 0x4Cu) + 3u;
		MEM32(g_esp + 0x6Cu) = ecx;
		MEM32(g_esp + 0x4Cu) = edi;
		edx += 0xCu;
		MEM32(g_esp + 0x70u) = edx;
	} while ((int32_t)edx < 0x1BA318);
	eax = MEM32(g_esp + 0x78u);
	if (eax != 0u)
	{
		MEM32(g_esp + 0x74u) = g_esp + 0x40u;
		MEM32(g_esp + 0x7Cu) = ebp + 0x44u;
		eax = MEM32(g_esp + 0x7Cu);
		ebx = saved_transform;
		ecx = MEM32(g_esp + 0x74u);
		edx = saved_position;
		f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
		t11 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
		MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t11;
	}
	g_esp = g_esp + 0xA4u;
	return eax;
}

/* Tests a ray against a box with its own transform (the ray moved into the box's space with
   RayTransformToLocalSpace, then the slab test on each axis) and answers 1 on a hit within the ray's
   length; when the hit is nearer than the one in the hit record at arg5 it writes there the handle in
   arg3 (the object the box is of), the distance and the box face's normal turned back into the world.
   vcVolumeObjectRayIntersect, RayIntersectObjectHierarchy and vcMultiSubObjectRayHit use it. */
uint32_t RayIntersectTransformedBox(uint32_t box, uint32_t rotation, uint32_t position, uint32_t handle, uint32_t ray, uint32_t hit)
{
	uint16_t eax_2 = 0;
	uint32_t centre = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, local_ray = 0, position_2 = 0, ray_2 = 0, ray_3 = 0, transform = 0;
	uint32_t stack = 0, stack_54 = 0, stack_58 = 0, saved_hit = 0, saved_handle = 0, saved_rotation = 0, saved_box = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_box = box;
	saved_rotation = rotation;
	saved_handle = handle;
	saved_hit = hit;
	ray_2 = ray;
	position_2 = position;
	transform = rotation;
	ray_3 = ray_2;
	local_ray = g_esp + 0x30u;
	esi = 0xFFFFFFFFu;
	RayTransformToLocalSpace(local_ray, ray_3, transform, position_2);
	centre = g_esp + 0xCu;
	box = saved_box;
	x86_call(vcBoxCenter_entry, 0x0011B5E1u, 2, box, centre);
	stack_54 = g_esp + 0xCu;
	stack = g_esp;
	ebx = stack_54;
	ecx = saved_box;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_54 = g_esp + 0x30u;
	stack_58 = g_esp + 0xCu;
	stack = g_esp + 0x18u;
	ebx = stack_58;
	ecx = stack_54;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	stack_58 = 0xFF7FFFFFu;
	stack_54 = 0x7F7FFFFFu;
	ecx = 0u;
	do
	{
		f0 = FLOAT_AT(g_esp + 0x18u + ecx * 4u);
		f1 = FLOAT_AT(g_esp + 0x3Cu + ecx * 4u);
		if (!(fabs(f1) > 0.0001f))
		{
			if (x87_round(-f0 - FLOAT_AT(g_esp + ecx * 4u)) > 0.0f)
			{
				eax = 0u;
				g_esp = g_esp + 0x4Cu;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_round(FLOAT_AT(g_esp + ecx * 4u) - f0), 0.0f, 0u);
		}
		else
		{
			f1 = x87_round(1.0 / f1);
			stack = float_to_bits((float)x87_round(x87_round(f0 + FLOAT_AT(g_esp + ecx * 4u)) * f1));
			t3 = f1;
			f0 = x87_round(t3 * x87_round(f0 - FLOAT_AT(g_esp + ecx * 4u)));
			if (!(x87_float(stack) > f0))
			{
				if (x87_float(stack) > x87_float(stack_58))
				{
					stack_58 = stack;
					esi = ecx;
				}
				if (f0 < x87_float(stack_54))
				{
					stack_54 = float_to_bits((float)f0);
					esi = ecx;
				}
			}
			else
			{
				if (f0 > x87_float(stack_58))
				{
					stack_58 = float_to_bits((float)f0);
					esi = ecx;
				}
				if (x87_float(stack) < x87_float(stack_54))
					stack_54 = stack;
			}
			if (x87_float(stack_58) > x87_float(stack_54))
			{
				eax = 0u;
				g_esp = g_esp + 0x4Cu;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_float(stack_54), 0.0f, 0u);
		}
		if (x86_parity_even((eax_2 >> 8) & 5u) == 0u || x87_float(stack_58) > FLOAT_AT(ray_2 + 0x18u))
		{
			eax = 0u;
			g_esp = g_esp + 0x4Cu;
			return eax;
		}
		ecx++;
	} while ((int32_t)ecx < 3);
	if (!(x87_float(stack_58) > 0.0f))
	{
		eax = 0u;
		g_esp = g_esp + 0x4Cu;
		return eax;
	}
	ecx = saved_hit;
	if (!(x87_float(stack_58) < FLOAT_AT(ecx + 0x10u)))
	{
		eax = 1u;
		g_esp = g_esp + 0x4Cu;
		return eax;
	}
	f0 = FLOAT_AT(g_esp + 0x3Cu + esi * 4u);
	MEM32(ecx + 0xCu) = saved_handle;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(ecx + 0x10u) = stack_58;
	if (!(f0 > 0.0f))
		MEM32(g_esp + 0x24u + esi * 4u) = 0x3F800000u;
	else
		MEM32(g_esp + 0x24u + esi * 4u) = 0xBF800000u;
	stack = g_esp + 0x24u;
	stack_54 = ecx + 0x14u;
	eax = stack_54;
	ebx = saved_rotation;
	ecx = stack;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	t5 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
	t6 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
	t7 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t7;
	eax = 1u;
	g_esp = g_esp + 0x4Cu;
	return eax;
}

/* Dots the point at arg0 with the three plane normals at edx+0x34, edx+0x44 and edx+0x54 and returns 1
   only when it is behind all three planes (dot below edx+0x40, edx+0x50 and edx+0x60), otherwise 0. */
uint32_t CollisionTriangleContainsPoint(uint32_t edx, uint32_t point)
{
	uint32_t eax = 0, ecx = 0, vector3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	stack_8 = edx + 0x34u;
	vector3 = point;
	ecx = stack_8;
	t1 = x87_round((double)Vector3_z(vector3) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * FLOAT_AT(ecx + 4u)) + x87_round((double)Vector3_x(vector3) * FLOAT_AT(ecx)))));
	if (!(x87_float(stack) < FLOAT_AT(edx + 0x40u)))
	{
		stack = edx + 0x44u;
		vector3 = point;
		ecx = stack;
		t2 = x87_round((double)Vector3_z(vector3) * FLOAT_AT(ecx + 8u));
		stack_8 = float_to_bits((float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(vector3) * FLOAT_AT(ecx + 4u)) + x87_round((double)Vector3_x(vector3) * FLOAT_AT(ecx)))));
		if (!(x87_float(stack_8) < FLOAT_AT(edx + 0x50u)))
		{
			stack = edx + 0x54u;
			vector3 = point;
			ecx = stack;
			t3 = x87_round((double)Vector3_z(vector3) * FLOAT_AT(ecx + 8u));
			stack_8 = float_to_bits((float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(vector3) * FLOAT_AT(ecx + 4u)) + x87_round((double)Vector3_x(vector3) * FLOAT_AT(ecx)))));
			if (!(x87_float(stack_8) < FLOAT_AT(edx + 0x60u)))
			{
				eax = 1u;
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* Calls VectorClosestPointOnSegment for three segment pairs and writes the vector for the pair with the
   smallest squared distance. */
void CollisionTriangleClosestEdgePoint(uint32_t point, uint32_t triangle, uint32_t closest)
{
	uint32_t closest_2 = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, end = 0, esi = 0, length = 0, point_2 = 0, start = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, stack_58 = 0, saved_closest = 0, stack_1FFFFC = 0, saved_point = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x48u;
	saved_point = point;
	stack_1FFFFC = triangle;
	saved_closest = closest;
	point_2 = point;
	esi = stack_1FFFFC;
	closest_2 = g_esp;
	length = MEM32(esi + 0x88u);
	direction = esi + 0x64u;
	edi = esi + 0xCu;
	end = edi;
	start = esi;
	point = point_2;
	VectorClosestPointOnSegment(point, start, end, direction, length, closest_2);
	closest_2 = g_esp + 0xCu;
	length = MEM32(esi + 0x8Cu);
	direction = esi + 0x70u;
	ebp = esi + 0x18u;
	end = ebp;
	start = edi;
	point = point_2;
	VectorClosestPointOnSegment(point, start, end, direction, length, closest_2);
	closest_2 = g_esp + 0x18u;
	length = MEM32(esi + 0x90u);
	direction = esi + 0x7Cu;
	end = esi;
	start = ebp;
	point = point_2;
	VectorClosestPointOnSegment(point, start, end, direction, length, closest_2);
	stack_58 = g_esp;
	stack_1FFFFC = g_esp + 0x30u;
	ebx = saved_point;
	ecx = stack_58;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_58 = g_esp + 0xCu;
	stack_1FFFFC = g_esp + 0x3Cu;
	ebx = saved_point;
	ecx = stack_58;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	stack_58 = g_esp + 0x18u;
	stack_1FFFFC = g_esp + 0x24u;
	ebx = saved_point;
	ecx = stack_58;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	stack_1FFFFC = g_esp + 0x30u;
	stack_58 = g_esp + 0x30u;
	ebx = stack_58;
	ecx = stack_1FFFFC;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	stack_58 = g_esp + 0x3Cu;
	stack_54 = g_esp + 0x3Cu;
	ebx = stack_54;
	ecx = stack_58;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1FFFFC = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	stack_54 = g_esp + 0x24u;
	stack_58 = g_esp + 0x24u;
	ebx = stack_58;
	ecx = stack_54;
	t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_4C = float_to_bits((float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_float(stack);
	ecx = saved_closest;
	eax = MEM32(g_esp + 4u);
	MEMF(ecx) = (float)FLOAT_AT(g_esp);
	edx = MEM32(g_esp + 8u);
	MEM32(ecx + 4u) = eax;
	MEM32(ecx + 8u) = edx;
	if (x87_float(stack_1FFFFC) < f0)
	{
		edx = MEM32(g_esp + 0x10u);
		f0 = x87_float(stack_1FFFFC);
		MEM32(ecx) = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 0x14u);
		MEM32(ecx + 4u) = edx;
		MEM32(ecx + 8u) = eax;
	}
	if (x87_float(stack_4C) < f0)
	{
		eax = MEM32(g_esp + 0x1Cu);
		MEM32(ecx) = MEM32(g_esp + 0x18u);
		edx = MEM32(g_esp + 0x20u);
		MEM32(ecx + 4u) = eax;
		MEM32(ecx + 8u) = edx;
	}
	g_esp = g_esp + 0x48u;
}

/* Walks the list of 0x94-byte collision entries, tests each entry's plane/orientation against the swept
   segment (dot products at the entry's +0x2C/+0x3C fields), and for the nearest valid intersection
   records the hit object, distance and position (calling RayPlaneIntersect,
   CollisionTriangleClosestEdgePoint, RaySphereIntersect, CollisionTriangleContainsPoint,
   Vector3DotProduct, CollisionTransformSegmentToLocalSpace and Matrix3x3MultiplyVectorTransposed to set
   up the transform and intersection), then transforms the result point by the camera matrix. */
uint32_t SphereSweepAgainstTriangles(uint32_t count, uint32_t entries, uint32_t transform, uint32_t position, uint32_t arg4, uint32_t segment, uint32_t trace)
{
	uint32_t a = 0, b = 0, closest = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, matrix = 0, normal = 0, origin = 0, out = 0, plane_point = 0, point = 0, position_2 = 0, position_3 = 0, segment_2 = 0, segment_3 = 0, sphere = 0, transform_2 = 0, transform_3 = 0, triangle = 0, vector = 0;
	uint32_t stack = 0, stack_9C = 0, stack_A0 = 0, saved_trace = 0, saved_arg4 = 0, saved_position = 0, saved_transform = 0, stack_1FFFFC = 0, saved_count = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0;

	g_esp = g_esp - 0x94u;
	saved_count = count;
	stack_1FFFFC = entries;
	saved_transform = transform;
	saved_position = position;
	saved_arg4 = arg4;
	saved_trace = trace;
	position_2 = position;
	MEM32(g_esp + 0x68u) = 0u;
	if (position_2 != 0u || transform != 0u)
	{
		transform_2 = transform;
		position_3 = position_2;
		segment_3 = segment;
		transform_3 = transform_2;
		esi = g_esp + 0x44u;
		CollisionTransformSegmentToLocalSpace(transform_3, esi, segment_3, position_3);
		esi = saved_trace;
		vector = esi + 0x30u;
		matrix = transform_2;
		out = g_esp + 0xCu;
		Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored);
	}
	else
	{
		segment_2 = segment;
		edx = MEM32(segment_2 + 4u);
		esi = trace;
		MEM32(g_esp + 0x44u) = MEM32(segment_2);
		ecx = MEM32(segment_2 + 8u);
		MEM32(g_esp + 0x48u) = edx;
		edx = MEM32(segment_2 + 0xCu);
		eax = MEM32(esi + 0x30u);
		MEM32(g_esp + 0x4Cu) = ecx;
		ecx = MEM32(esi + 0x34u);
		MEM32(g_esp + 0x50u) = edx;
		edx = MEM32(esi + 0x38u);
		MEM32(g_esp + 0xCu) = eax;
		MEM32(g_esp + 0x10u) = ecx;
		MEM32(g_esp + 0x14u) = edx;
	}
	edi = saved_count;
	MEMF(g_esp + 0x64u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x50u) + FLOAT_AT(esi + 0x3Cu)) + 0.001f);
	MEMF(g_esp + 0x58u) = (float)-FLOAT_AT(g_esp + 0xCu);
	MEMF(g_esp + 0x5Cu) = (float)-FLOAT_AT(g_esp + 0x10u);
	MEMF(g_esp + 0x60u) = (float)-FLOAT_AT(g_esp + 0x14u);
	if ((int32_t)edi <= 0)
	{
		g_esp = g_esp + 0x94u;
		return eax;
	}
	edx = stack_1FFFFC;
	ebp = edx + 0x24u;
	do
	{
		if (MEM32(esi + 0x24u) != edi || MEM32(esi + 0x28u) != saved_arg4)
		{
			stack_9C = ebp;
			MEM32(g_esp + 0x54u) = g_esp + 0x44u;
			ebx = MEM32(g_esp + 0x54u);
			ecx = stack_9C;
			t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x74u) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			if (!(FLOAT_AT(g_esp + 0x74u) < FLOAT_AT(ebp + 0xCu)))
			{
				MEM32(g_esp + 0x54u) = ebp;
				stack_9C = g_esp + 0xCu;
				ebx = stack_9C;
				ecx = MEM32(g_esp + 0x54u);
				t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
				MEMF(g_esp + 0x70u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				if (!(FLOAT_AT(g_esp + 0x70u) < 0.001f) || !(FLOAT_AT(g_esp + 0x70u) > -0.001f))
				{
					MEMF(g_esp + 0x54u) = (float)-FLOAT_AT(g_esp + 0x50u);
					stack_A0 = ebp;
					stack = g_esp + 0x44u;
					stack_9C = g_esp + 0x38u;
					ebx = stack_A0;
					ecx = stack;
					eax = stack_9C;
					t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x54u));
					t4 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x54u)) + FLOAT_AT(ecx));
					t5 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x54u)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t3 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t4;
					MEMF(eax + 4u) = (float)t5;
					stack_A0 = ebp;
					stack = g_esp + 0x38u;
					ebx = stack;
					ecx = stack_A0;
					t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(g_esp + 0x78u) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = x87_round(FLOAT_AT(g_esp + 0x78u) - FLOAT_AT(ebp + 0xCu));
					stack_9C = float_to_bits((float)f0);
					if (!(f0 < 0.0f))
					{
						normal = ebp;
						plane_point = edx;
						direction = g_esp + 0xCu;
						origin = g_esp + 0x38u;
						f0_2 = RayPlaneIntersect(origin, direction, plane_point, normal);
						stack_9C = float_to_bits((float)f0_2);
						stack = g_esp + 0xCu;
						stack_A0 = g_esp + 0x38u;
						MEM32(g_esp + 0x28u) = g_esp + 0x2Cu;
						ebx = stack;
						ecx = stack_A0;
						eax = MEM32(g_esp + 0x28u);
						t7 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_9C));
						t8 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_9C)) + FLOAT_AT(ecx));
						t9 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_9C)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t7 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t8;
						MEMF(eax + 4u) = (float)t9;
					}
					else
					{
						stack_A0 = float_to_bits((float)-x87_float(stack_9C));
						MEM32(g_esp + 0x28u) = ebp;
						MEM32(g_esp + 0x54u) = g_esp + 0x38u;
						stack = g_esp + 0x2Cu;
						ebx = MEM32(g_esp + 0x28u);
						ecx = MEM32(g_esp + 0x54u);
						eax = stack;
						t10 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_A0));
						t11 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_A0)) + FLOAT_AT(ecx));
						t12 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_A0)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t10 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t11;
						MEMF(eax + 4u) = (float)t12;
					}
					if (!(fabs(x87_float(stack_9C)) > FLOAT_AT(g_esp + 0x64u)))
					{
						eax = MEM32(g_esp + 0x30u);
						MEM32(g_esp) = MEM32(g_esp + 0x2Cu);
						MEM32(g_esp + 8u) = MEM32(g_esp + 0x34u);
						MEM32(g_esp + 4u) = eax;
						point = g_esp + 0x2Cu;
						MEM32(g_esp + 0x18u) = stack_9C;
						eax = CollisionTriangleContainsPoint(edx, point);
						if (eax != 0u)
						{
							if (FLOAT_AT(g_esp + 0x18u) < 0.0f)
							{
								stack_A0 = g_esp + 0x44u;
								stack = g_esp;
								MEM32(g_esp + 0x28u) = g_esp + 0x7Cu;
								ebx = stack;
								ecx = stack_A0;
								eax = MEM32(g_esp + 0x28u);
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								t13 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t13;
								MEM32(g_esp + 0x28u) = g_esp + 0xCu;
								stack_A0 = g_esp + 0x7Cu;
								ebx = stack_A0;
								ecx = MEM32(g_esp + 0x28u);
								t14 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
								MEMF(g_esp + 0x6Cu) = (float)x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
								if (FLOAT_AT(g_esp + 0x6Cu) > -0.001f)
								{
									edx = MEM32(g_esp);
									MEMF(esi + 0x54u) = (float)-FLOAT_AT(g_esp + 0x18u);
									MEM32(g_esp + 0x68u) = 1u;
									MEM32(esi + 0x50u) = 1u;
									eax = MEM32(g_esp + 4u);
									MEM32(esi + 0x2Cu) = saved_arg4;
									ecx = MEM32(g_esp + 8u);
									MEM32(esi + 0x64u) = 0xFFFFFFFFu;
									MEM32(g_esp + 0x1Cu) = edx;
									MEM32(g_esp + 0x20u) = eax;
									MEM32(g_esp + 0x24u) = ecx;
								}
							}
						}
						else
						{
							closest = g_esp;
							triangle = stack_1FFFFC;
							point = g_esp + 0x2Cu;
							CollisionTriangleClosestEdgePoint(point, triangle, closest);
							sphere = g_esp + 0x44u;
							direction = g_esp + 0x58u;
							origin = g_esp;
							f0_2 = RaySphereIntersect(origin, direction, sphere);
							MEMF(g_esp + 0x18u) = (float)f0_2;
							if (f0_2 != -1.0)
							{
								if (FLOAT_AT(g_esp + 0x18u) < 0.0f)
								{
									stack_A0 = g_esp + 0x44u;
									stack = g_esp;
									MEM32(g_esp + 0x28u) = g_esp + 0x7Cu;
									ebx = stack;
									ecx = stack_A0;
									eax = MEM32(g_esp + 0x28u);
									f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
									t13 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
									MEMF(eax + 4u) = (float)f1;
									MEMF(eax + 8u) = (float)t13;
									MEM32(g_esp + 0x28u) = g_esp + 0xCu;
									stack_A0 = g_esp + 0x7Cu;
									ebx = stack_A0;
									ecx = MEM32(g_esp + 0x28u);
									t14 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
									MEMF(g_esp + 0x6Cu) = (float)x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
									if (FLOAT_AT(g_esp + 0x6Cu) > -0.001f)
									{
										edx = MEM32(g_esp);
										MEMF(esi + 0x54u) = (float)-FLOAT_AT(g_esp + 0x18u);
										MEM32(g_esp + 0x68u) = 1u;
										MEM32(esi + 0x50u) = 1u;
										eax = MEM32(g_esp + 4u);
										MEM32(esi + 0x2Cu) = saved_arg4;
										ecx = MEM32(g_esp + 8u);
										MEM32(esi + 0x64u) = 0xFFFFFFFFu;
										MEM32(g_esp + 0x1Cu) = edx;
										MEM32(g_esp + 0x20u) = eax;
										MEM32(g_esp + 0x24u) = ecx;
									}
								}
							}
							else
								MEM32(g_esp + 0x18u) = 0x49742400u;
						}
						if (MEM32(esi + 0x50u) == 0u && FLOAT_AT(g_esp + 0x18u) >= 0.0f && FLOAT_AT(g_esp + 0x18u) < FLOAT_AT(esi + 0x3Cu) && FLOAT_AT(g_esp + 0x18u) < FLOAT_AT(esi + 0x40u))
						{
							stack_A0 = g_esp + 0x44u;
							stack = g_esp;
							MEM32(g_esp + 0x28u) = g_esp + 0x88u;
							ebx = stack;
							ecx = stack_A0;
							eax = MEM32(g_esp + 0x28u);
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
							t15 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t15;
							b = g_esp + 0xCu;
							a = g_esp + 0x88u;
							f0_2 = Vector3DotProduct(a, b);
							if (f0_2 > -0.001f)
							{
								edx = MEM32(g_esp + 0x18u);
								eax = MEM32(g_esp);
								MEM32(esi + 0x2Cu) = saved_arg4;
								ecx = MEM32(g_esp + 4u);
								MEM32(esi + 0x40u) = edx;
								edx = MEM32(g_esp + 8u);
								MEM32(g_esp + 0x68u) = 1u;
								MEM32(esi + 0x64u) = edi;
								MEM32(g_esp + 0x1Cu) = eax;
								MEM32(g_esp + 0x20u) = ecx;
								MEM32(g_esp + 0x24u) = edx;
							}
						}
					}
				}
			}
		}
		edx = stack_1FFFFC + 0x94u;
		ebp += 0x94u;
		edi--;
		stack_1FFFFC = edx;
	} while ((int32_t)edi > 0);
	eax = MEM32(g_esp + 0x68u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x94u;
		return eax;
	}
	if (saved_position != 0u || saved_transform != 0u)
	{
		MEM32(g_esp + 0x6Cu) = g_esp + 0x1Cu;
		MEM32(g_esp + 0x64u) = esi + 0x44u;
		eax = MEM32(g_esp + 0x64u);
		ebx = saved_transform;
		ecx = MEM32(g_esp + 0x6Cu);
		edx = saved_position;
		f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
		t16 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
		MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t16;
		g_esp = g_esp + 0x94u;
		return eax;
	}
	eax = MEM32(g_esp + 0x1Cu);
	ecx = MEM32(g_esp + 0x20u);
	edx = MEM32(g_esp + 0x24u);
	MEM32(esi + 0x44u) = eax;
	MEM32(esi + 0x48u) = ecx;
	MEM32(esi + 0x4Cu) = edx;
	g_esp = g_esp + 0x94u;
	return eax;
}

/* Iterates a list of 0x94-byte triangle records, tests each with a barycentric ray-triangle intersection
   (using a 0.0001f determinant epsilon and barycentric bounds), and stores the nearest hit distance and
   point in the output, after calling RayTransformToLocalSpace. */
uint32_t RayIntersectTriangleListNearest(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t triangles, uint32_t transform, uint32_t position, uint32_t count, uint32_t ray, uint32_t arg6, uint32_t hit)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, local_ray = 0, ray_2 = 0;
	uint8_t t15 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0;

	g_esp = g_esp - 0x24u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = triangles;
	MEM32(g_esp + 0xCu) = transform;
	MEM32(g_esp + 0x10u) = position;
	MEM32(g_esp + 0x14u) = count;
	MEM32(g_esp + 0x18u) = ray;
	MEM32(g_esp + 0x1Cu) = arg6;
	MEM32(g_esp + 0x20u) = hit;
	eax = MEM32(g_esp + 0x10u);
	ecx = MEM32(g_esp + 0xCu);
	edx = MEM32(g_esp + 0x18u);
	g_esp = g_esp - 0xACu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	eax = g_esp + 0x70u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	ebp_2 = 0u;
	local_ray = MEM32(g_esp);
	ray_2 = MEM32(g_esp + 4u);
	transform = MEM32(g_esp + 8u);
	position = MEM32(g_esp + 0xCu);
	eax = RayTransformToLocalSpace(local_ray, ray_2, transform, position);
	edx = MEM32(g_esp + 0xC4u);
	g_esp = g_esp + 0x10u;
	if ((int32_t)edx <= 0)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xACu;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	MEM32(g_esp + 0x9Cu) = g_esp + 0x48u;
	MEM32(g_esp + 0xA8u) = g_esp + 0x30u;
	MEM32(g_esp + 0xA0u) = g_esp + 0x30u;
	MEM32(g_esp + 0x98u) = g_esp + 0x70u;
	MEM32(g_esp + 0x90u) = g_esp + 0x3Cu;
	MEM32(g_esp + 0x88u) = g_esp + 0x3Cu;
	MEM32(g_esp + 0x8Cu) = g_esp + 0x48u;
	MEM32(g_esp + 0x84u) = g_esp + 0x64u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ecx = g_esp + 0x1Cu;
	eax = g_esp + 0x4Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0xC0u);
	MEM32(g_esp + 0x9Cu) = ecx;
	MEM32(g_esp + 0xB4u) = eax;
	ecx = g_esp + 0x20u;
	eax = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0xDCu);
	MEM32(g_esp + 0x68u) = ecx;
	MEM32(g_esp + 0xB0u) = eax;
	for (;;)
	{
		MEM32(g_esp + 0x14u) = esi_2 + 0xCu;
		ebx_2 = MEM32(g_esp + 0x14u);
		ecx = MEM32(g_esp + 0xC4u);
		eax = MEM32(g_esp + 0xA8u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		MEM32(g_esp + 0x14u) = esi_2 + 0x18u;
		ebx_2 = MEM32(g_esp + 0x14u);
		ecx = MEM32(g_esp + 0xC4u);
		eax = MEM32(g_esp + 0xB4u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ebx_2 = MEM32(g_esp + 0xA4u);
		ecx = MEM32(g_esp + 0xACu);
		eax = MEM32(g_esp + 0x9Cu);
		f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		ebx_2 = MEM32(g_esp + 0x98u);
		ecx = MEM32(g_esp + 0x94u);
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(g_esp + 0x64u) = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
		ebx_2 = MEM32(g_esp + 0x90u);
		ecx = MEM32(g_esp + 0xC4u);
		eax = MEM32(g_esp + 0xA0u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		ebx_2 = MEM32(g_esp + 0x68u);
		ecx = MEM32(g_esp + 0xB8u);
		eax = MEM32(g_esp + 0xB0u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		f0 = FLOAT_AT(g_esp + 0x64u);
		t5 = 0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			edx--;
			esi_2 += 0x94u;
			MEM32(g_esp + 0xC4u) = esi_2;
			if ((int32_t)edx > 0)
				continue;
			if (ebp_2 == 0u)
				break;
		}
		else
		{
			eax = g_esp + 0x24u;
			MEM32(g_esp + 0x14u) = g_esp + 0x48u;
			MEM32(g_esp + 0x10u) = eax;
			ebx_2 = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x14u);
			t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(g_esp + 0x6Cu) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(g_esp + 0x6Cu);
			t7 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
			if (f0 < t7)
			{
				edx--;
				esi_2 += 0x94u;
				MEM32(g_esp + 0xC4u) = esi_2;
				if ((int32_t)edx > 0)
					continue;
				if (ebp_2 == 0u)
					break;
			}
			else
			{
				f0 = FLOAT_AT(g_esp + 0x6Cu);
				t8 = FLOAT_AT(g_esp + 0x64u);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
				if (f0 > t8)
				{
					edx--;
					esi_2 += 0x94u;
					MEM32(g_esp + 0xC4u) = esi_2;
					if ((int32_t)edx > 0)
						continue;
					if (ebp_2 == 0u)
						break;
				}
				else
				{
					eax = g_esp + 0x7Cu;
					MEM32(g_esp + 0x10u) = g_esp + 0x30u;
					MEM32(g_esp + 0x14u) = eax;
					ebx_2 = MEM32(g_esp + 0x14u);
					ecx = MEM32(g_esp + 0x10u);
					t9 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(g_esp + 0x8Cu) = (float)x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
					f0 = FLOAT_AT(g_esp + 0x8Cu);
					t10 = 0.0f;
					eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t10, 0u);
					if (f0 < t10)
					{
						edx--;
						esi_2 += 0x94u;
						MEM32(g_esp + 0xC4u) = esi_2;
						if ((int32_t)edx > 0)
							continue;
						if (ebp_2 == 0u)
							break;
					}
					else
					{
						f0 = x87_round(FLOAT_AT(g_esp + 0x8Cu) + FLOAT_AT(g_esp + 0x6Cu));
						t11 = FLOAT_AT(g_esp + 0x64u);
						eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t11, 0u);
						if (f0 > t11)
						{
							edx--;
							esi_2 += 0x94u;
							MEM32(g_esp + 0xC4u) = esi_2;
							if ((int32_t)edx > 0)
								continue;
							if (ebp_2 == 0u)
								break;
						}
						else
						{
							eax = g_esp + 0x3Cu;
							MEM32(g_esp + 0x10u) = g_esp + 0x30u;
							MEM32(g_esp + 0x14u) = eax;
							ebx_2 = MEM32(g_esp + 0x14u);
							ecx = MEM32(g_esp + 0x10u);
							t12 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
							MEMF(g_esp + 0x60u) = (float)x87_round(t12 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
							f0 = x87_round(x87_round(1.0 / FLOAT_AT(g_esp + 0x64u)) * FLOAT_AT(g_esp + 0x60u));
							t13 = 0.0f;
							eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t13, 1u);
							if (!(f0 >= t13))
							{
								edx--;
								esi_2 += 0x94u;
								MEM32(g_esp + 0xC4u) = esi_2;
								if ((int32_t)edx > 0)
									continue;
								if (ebp_2 == 0u)
									break;
							}
							else
							{
								t14 = FLOAT_AT(edi_2 + 0x10u);
								eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t14, 1u);
								if (!(f0 <= t14))
								{
									edx--;
									esi_2 += 0x94u;
									MEM32(g_esp + 0xC4u) = esi_2;
									if ((int32_t)edx > 0)
										continue;
									if (ebp_2 == 0u)
										break;
								}
								else
								{
									MEMF(edi_2 + 0x10u) = (float)f0;
									ecx = MEM32(esi_2 + 0x24u);
									MEM32(g_esp + 0x1Cu) = MEM32(esi_2 + 0x28u);
									eax = MEM32(g_esp + 0xD0u);
									MEM32(g_esp + 0x18u) = ecx;
									ecx = MEM32(esi_2 + 0x2Cu);
									MEM32(edi_2 + 0xCu) = eax;
									t15 = MEM8(g_esp + 0xD8u) & 1u;
									ebp_2 = 1u;
									MEM32(g_esp + 0x20u) = ecx;
									if (t15 == 0u)
									{
										edx--;
										esi_2 += 0x94u;
										MEM32(g_esp + 0xC4u) = esi_2;
										if ((int32_t)edx > 0)
											continue;
										if (ebp_2 == 0u)
											break;
									}
								}
							}
						}
					}
				}
			}
		}
		MEM32(g_esp + 0x60u) = g_esp + 0x18u;
		MEM32(g_esp + 0x10u) = edi_2 + 0x14u;
		eax = MEM32(g_esp + 0x10u);
		ebx_2 = MEM32(g_esp + 0xC8u);
		ecx = MEM32(g_esp + 0x60u);
		t16 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
		t17 = x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx))));
		t18 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
		t19 = x87_round(t18 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t19;
		ecx = MEM32(g_esp + 0xD4u) + 0xCu;
		MEM32(g_esp + 0x60u) = MEM32(edi_2 + 0x10u);
		MEM32(g_esp + 0x68u) = ecx;
		MEM32(g_esp + 0x10u) = edi_2 + 0x20u;
		ebx_2 = MEM32(g_esp + 0x68u);
		ecx = MEM32(g_esp + 0xD4u);
		eax = MEM32(g_esp + 0x10u);
		t20 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x60u));
		t21 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x60u)) + FLOAT_AT(ecx));
		t22 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x60u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t20 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t21;
		MEMF(eax + 4u) = (float)t22;
		break;
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xACu;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Tests a swept sphere against another sphere (sums the two radii at +0xC, dot products, quadratic
   discriminant, sqrt) and on impact writes the contact normal and time into the object's fields at
   +0x2C/+0x40/+0x44/+0x50/+0x54, calling VectorAdd, VectorSubtract, VectorNormalize and VectorScaleAdd;
   the overlapping branch pushes the sphere apart using the vtable flag at +0x90. */
uint32_t SphereSweepAgainstSphere(uint32_t sphere, uint32_t object_handle, uint32_t mover, uint32_t trace)
{
	uint32_t a = 0, arg0 = 0, b = 0, base = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0, out = 0, scale = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0, stack_200000 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = sphere;
	stack_1FFFF8 = mover;
	stack_1FFFF4 = trace;
	ebp = stack_1FFFF8;
	edi = stack_200000;
	stack_30 = g_esp;
	stack_34 = float_to_bits((float)x87_round(FLOAT_AT(ebp + 0xCu) + FLOAT_AT(edi + 0xCu)));
	ebx = stack_1FFFF8;
	ecx = stack_200000;
	eax = stack_30;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	esi = stack_1FFFF4;
	edx = esi + 0x10u;
	stack_30 = g_esp;
	stack_1FFFF4 = edx;
	ebx = stack_1FFFF4;
	ecx = stack_30;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1FFFF8 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_float(stack_1FFFF8);
	t3 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
	if (f0 >= t3)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	f0 = x87_float(stack_1FFFF8);
	stack_30 = edx;
	stack_2C = edx;
	stack_1FFFF8 = float_to_bits((float)x87_round(f0 + f0));
	ebx = stack_2C;
	ecx = stack_30;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1FFFF4 = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	eax = g_esp;
	stack_2C = eax;
	stack_30 = g_esp;
	ebx = stack_30;
	ecx = stack_2C;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_round(x87_float(stack) - x87_round(x87_float(stack_34) * x87_float(stack_34)));
	stack_30 = float_to_bits((float)f0);
	if (f0 < 0.0f)
	{
		ebx = object_handle;
		arg0 = ebx;
		x86_icall(MEM32((ebx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011C815u, 0x0011C81Cu, 1, arg0);
		eax = g_eax;
		ecx = g_ecx;
		ecx = (ecx & ~0xFFu) | MEM8(eax + 0x90u);
		if ((ecx & 0x20u) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		vector = g_esp;
		VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0_2);
		MEM32(esi + 0x50u) = 1u;
		MEM32(esi + 0x2Cu) = ebx;
		MEMF(esi + 0x54u) = (float)x87_round(x87_float(stack_34) - f0_2);
		stack_1FFFF8 = MEM32(edi + 0xCu);
		stack = g_esp;
		stack_1FFFF4 = esi + 0x44u;
		ebx = stack;
		ecx = stack_200000;
		eax = stack_1FFFF4;
		t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
		t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx));
		t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t7;
		MEMF(eax + 4u) = (float)t8;
		MEM32(esi + 0x28u) = 0u;
		MEM32(esi + 0x64u) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	f0 = x87_float(stack_1FFFF4);
	t9 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t9, 0u);
	if (f0 != t9)
	{
		f0 = x87_round(x87_round(x87_float(stack_1FFFF8) * x87_float(stack_1FFFF8)) - x87_round(x87_round(x87_float(stack_1FFFF4) * x87_float(stack_30)) * 4.0));
		stack_200000 = float_to_bits((float)f0);
		t10 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t10, 0u);
		if (!(f0 >= t10))
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		f0 = x87_float(stack_1FFFF4);
		f0 = x87_round(1.0 / x87_round(f0 + f0));
		f1 = x87_round(sqrt(x87_float(stack_200000)));
		stack_200000 = float_to_bits((float)x87_round(x87_round(f1 - x87_float(stack_1FFFF8)) * f0));
		f0 = x87_round(f0 * x87_round(-x87_float(stack_1FFFF8) - f1));
		t11 = fabs(f0);
		t12 = fabs(x87_float(stack_200000));
		if (t11 > t12)
			f0 = x87_float(stack_200000);
		stack_1FFFF8 = float_to_bits((float)f0);
		t13 = -1e+06;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t13, 0u);
		if (f0 != t13)
		{
			stack_1FFFF4 = edx;
			stack_200000 = g_esp + 0xCu;
			ebx = stack_1FFFF4;
			eax = stack_200000;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8));
			t14 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t14;
			eax = g_esp + 0xCu;
			stack_200000 = g_esp + 0xCu;
			stack_1FFFF4 = eax;
			ebx = stack_1FFFF4;
			ecx = stack_200000;
			t15 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			stack = float_to_bits((float)x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
			stack_200000 = float_to_bits((float)x87_round(sqrt(x87_float(stack))));
			f0 = x87_float(stack_1FFFF8);
			t16 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t16, 0u);
			if (f0 > t16)
			{
				f0 = x87_float(stack_200000);
				t17 = FLOAT_AT(esi + 0x40u);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t17, 0u);
				if (f0 < t17)
				{
					f0 = x87_float(stack_200000);
					t18 = FLOAT_AT(esi + 0x3Cu);
					eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t18, 0u);
					if (!(f0 < t18))
					{
						g_esp = g_esp + 0x24u;
						return eax;
					}
					object_handle_2 = object_handle;
					b = g_esp + 0xCu;
					MEM32(esi + 0x40u) = stack_200000;
					a = ebp;
					out = g_esp + 0x18u;
					MEM32(esi + 0x2Cu) = object_handle_2;
					VectorAdd(out, a, b);
					b = edi;
					a = g_esp + 0x18u;
					out = g_esp;
					VectorSubtract(out, a, b);
					ecx = g_esp;
					vector = ecx;
					VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
					scale = MEM32(edi + 0xCu);
					vector_2 = g_esp;
					base = edi;
					out = esi + 0x44u;
					VectorScaleAdd(out, base, vector_2, scale, &eax, &ignored_2);
					MEM32(esi + 0x28u) = 0u;
					MEM32(esi + 0x64u) = 0xFFFFFFFFu;
				}
			}
		}
	}
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Expands the axis-aligned box at edx to contain the box at ecx, comparing components with x87_status. */
uint32_t BoundingBoxUnion(uint32_t eax, uint32_t ecx, uint32_t edx)
{
	uint32_t max_y = 0;
	double max_z = 0, min_z = 0, t1 = 0, t2 = 0;

	if ((double)LevelBox_min_x(ecx) > (double)LevelBox_max_x(ecx) && (double)LevelBox_min_y(ecx) > (double)LevelBox_max_y(ecx))
	{
		min_z = (double)LevelBox_min_z(ecx);
		t1 = (double)LevelBox_max_z(ecx);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(min_z, t1, 0u);
		if (min_z > t1)
			return eax;
	}
	if (!((double)LevelBox_min_x(edx) > (double)LevelBox_max_x(edx)) || !((double)LevelBox_min_y(edx) > (double)LevelBox_max_y(edx)) || !((double)LevelBox_min_z(edx) > (double)LevelBox_max_z(edx)))
	{
		if ((double)LevelBox_min_x(ecx) < (double)LevelBox_min_x(edx))
		{
			eax = LevelBox_min_x_BITS(ecx);
			LevelBox_min_x_BITS(edx) = eax;
		}
		if ((double)LevelBox_min_y(ecx) < (double)LevelBox_min_y(edx))
		{
			eax = LevelBox_min_y_BITS(ecx);
			LevelBox_min_y_BITS(edx) = eax;
		}
		if ((double)LevelBox_min_z(ecx) < (double)LevelBox_min_z(edx))
		{
			eax = LevelBox_min_z_BITS(ecx);
			LevelBox_min_z_BITS(edx) = eax;
		}
		if ((double)LevelBox_max_x(ecx) > (double)LevelBox_max_x(edx))
		{
			eax = LevelBox_max_x_BITS(ecx);
			LevelBox_max_x_BITS(edx) = eax;
		}
		if ((double)LevelBox_max_y(ecx) > (double)LevelBox_max_y(edx))
		{
			eax = LevelBox_max_y_BITS(ecx);
			LevelBox_max_y_BITS(edx) = eax;
		}
		max_z = (double)LevelBox_max_z(ecx);
		t2 = (double)LevelBox_max_z(edx);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(max_z, t2, 0u);
		if (max_z > t2)
			LevelBox_max_z_BITS(edx) = LevelBox_max_z_BITS(ecx);
		return eax;
	}
	LevelBox_min_x_BITS(edx) = LevelBox_min_x_BITS(ecx);
	LevelBox_min_y_BITS(edx) = LevelBox_min_y_BITS(ecx);
	LevelBox_min_z_BITS(edx) = LevelBox_min_z_BITS(ecx);
	LevelBox_max_x_BITS(edx) = LevelBox_max_x_BITS(ecx);
	max_y = LevelBox_max_y_BITS(ecx);
	LevelBox_max_y_BITS(edx) = max_y;
	LevelBox_max_z_BITS(edx) = LevelBox_max_z_BITS(ecx);
	return max_y;
}

/* Computes the difference of the two objects' positions at offsets 0, 4 and 8, its squared length, and
   returns 1 when that is not greater than the square of the sum of the two objects' radius floats at
   offset 0xC. */
uint32_t SphereOverlapTest(uint32_t sphere_a, uint32_t sphere_b)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, sphere_a_2 = 0, sphere_b_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_18 = g_esp;
	sphere_a_2 = sphere_a;
	sphere_b_2 = sphere_b;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(sphere_a_2 + 4u) - FLOAT_AT(sphere_b_2 + 4u));
	t1 = x87_round(FLOAT_AT(sphere_a_2 + 8u) - FLOAT_AT(sphere_b_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(sphere_a_2) - FLOAT_AT(sphere_b_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_18 = g_esp;
	stack_14 = g_esp;
	ebx = stack_14;
	ecx = stack_18;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_round(FLOAT_AT(sphere_a + 0xCu) + FLOAT_AT(sphere_b + 0xCu));
	if (!(x87_float(stack) <= x87_round(f0 * f0)))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Returns 1 when the sphere at arg0 (center at offsets 0/4/8, radius at 0xC) is within its radius of the
   axis-aligned box at arg1 (min at 0/4/8, max at 0xC/0x10/0x14), and 0 when the box is empty or the
   sphere is farther than the radius. */
uint32_t SphereIntersectsBox(uint32_t sphere, uint32_t box)
{
	uint32_t eax = 0, level_box = 0, sphere_2 = 0;
	double f0 = 0, f1 = 0, radius = 0, t1 = 0, t2 = 0;

	level_box = box;
	f0 = 0.0f;
	if ((double)LevelBox_min_x(level_box) > (double)LevelBox_max_x(level_box) && (double)LevelBox_min_y(level_box) > (double)LevelBox_max_y(level_box) && (double)LevelBox_min_z(level_box) > (double)LevelBox_max_z(level_box))
	{
		eax = 0u;
		return eax;
	}
	sphere_2 = sphere;
	if (!((double)Sphere_centre(sphere_2)[0] < (double)LevelBox_min_x(level_box)))
	{
		if ((double)Sphere_centre(sphere_2)[0] > (double)LevelBox_max_x(level_box))
		{
			f0 = x87_round((double)Sphere_centre(sphere_2)[0] - (double)LevelBox_max_x(level_box));
			f0 = x87_round(f0 * f0);
		}
	}
	else
	{
		f0 = x87_round((double)Sphere_centre(sphere_2)[0] - (double)LevelBox_min_x(level_box));
		f0 = x87_round(f0 * f0);
	}
	t1 = (double)Sphere_centre(sphere_2)[1];
	f1 = (double)Sphere_centre(sphere_2)[1];
	if (t1 < (double)LevelBox_min_y(level_box))
	{
		f1 = x87_round(f1 - (double)LevelBox_min_y(level_box));
		f0 = x87_round(f0 + x87_round(f1 * f1));
		t2 = (double)Sphere_centre(sphere_2)[2];
		f1 = (double)Sphere_centre(sphere_2)[2];
		if (!(t2 < (double)LevelBox_min_z(level_box)))
		{
			if (!(f1 > (double)LevelBox_max_z(level_box)))
			{
				radius = (double)Sphere_radius(sphere_2);
				if (f0 > x87_round(radius * radius))
				{
					eax = 0u;
					return eax;
				}
				eax = 1u;
				return eax;
			}
			f1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)LevelBox_max_z(level_box));
		}
		else
			f1 = x87_round(f1 - (double)LevelBox_min_z(level_box));
		f0 = x87_round(f0 + x87_round(f1 * f1));
		radius = (double)Sphere_radius(sphere_2);
		if (f0 > x87_round(radius * radius))
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	if (f1 > (double)LevelBox_max_y(level_box))
	{
		f1 = x87_round((double)Sphere_centre(sphere_2)[1] - (double)LevelBox_max_y(level_box));
		f0 = x87_round(f0 + x87_round(f1 * f1));
	}
	t2 = (double)Sphere_centre(sphere_2)[2];
	f1 = (double)Sphere_centre(sphere_2)[2];
	if (!(t2 < (double)LevelBox_min_z(level_box)))
	{
		if (!(f1 > (double)LevelBox_max_z(level_box)))
		{
			radius = (double)Sphere_radius(sphere_2);
			if (f0 > x87_round(radius * radius))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)LevelBox_max_z(level_box));
	}
	else
		f1 = x87_round(f1 - (double)LevelBox_min_z(level_box));
	f0 = x87_round(f0 + x87_round(f1 * f1));
	radius = (double)Sphere_radius(sphere_2);
	if (f0 > x87_round(radius * radius))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Grows the bounds at arg0 (min at 0/4/8, max at 0xC/0x10/0x14) to include each of the arg1 vertices
   starting at arg2 and spaced by the arg3 stride. */
void BoxAddVertices(uint32_t box, uint32_t count, uint32_t vertices, uint32_t stride)
{
	uint32_t ebx = 0, ecx = 0, edi = 0, esi = 0, level_box = 0, stride_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	level_box = box;
	ecx = vertices;
	stride_2 = stride;
	esi = count;
	ebx = 0u;
	if ((int32_t)esi >= 4)
	{
		edi = 3u;
		do
		{
			if (FLOAT_AT(ecx) < (double)LevelBox_min_x(level_box))
				LevelBox_min_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z_BITS(level_box) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z_BITS(level_box) = MEM32(ecx + 8u);
			f0 = FLOAT_AT(ecx + stride_2);
			ecx += stride_2;
			if (f0 < (double)LevelBox_min_x(level_box))
				LevelBox_min_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z_BITS(level_box) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z_BITS(level_box) = MEM32(ecx + 8u);
			f0 = FLOAT_AT(ecx + stride_2);
			ecx += stride_2;
			if (f0 < (double)LevelBox_min_x(level_box))
				LevelBox_min_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z_BITS(level_box) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z_BITS(level_box) = MEM32(ecx + 8u);
			f0 = FLOAT_AT(ecx + stride_2);
			ecx += stride_2;
			if (f0 < (double)LevelBox_min_x(level_box))
				LevelBox_min_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z_BITS(level_box) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x_BITS(level_box) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y_BITS(level_box) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z_BITS(level_box) = MEM32(ecx + 8u);
			edi += 4u;
			ecx += stride_2;
			ebx += 4u;
		} while ((int32_t)edi < (int32_t)esi);
	}
	if ((int32_t)esi <= (int32_t)ebx)
		return;
	esi -= ebx;
	do
	{
		if (FLOAT_AT(ecx) < (double)LevelBox_min_x(level_box))
			LevelBox_min_x_BITS(level_box) = MEM32(ecx);
		if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(level_box))
			LevelBox_min_y_BITS(level_box) = MEM32(ecx + 4u);
		if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(level_box))
			LevelBox_min_z_BITS(level_box) = MEM32(ecx + 8u);
		if (FLOAT_AT(ecx) > (double)LevelBox_max_x(level_box))
			LevelBox_max_x_BITS(level_box) = MEM32(ecx);
		if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(level_box))
			LevelBox_max_y_BITS(level_box) = MEM32(ecx + 4u);
		if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(level_box))
			LevelBox_max_z_BITS(level_box) = MEM32(ecx + 8u);
		ecx += stride_2;
		t1 = esi;
		esi = t1 - 1u;
	} while (t1 != 1u);
}

/* Writes into arg2/arg3 the two opposite corners of the box at arg0 chosen per axis by the sign of the
   direction vector at arg1, putting the box minimum first where the direction component is non-negative. */
void BoxGetCornersByDirection(uint32_t box, uint32_t direction, uint32_t corner_a, uint32_t corner_b, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, level_box = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;

	vector3 = corner_a;
	level_box = box;
	vector3_2 = corner_b;
	vector3_3 = direction;
	if (!((double)Vector3_x(vector3_3) >= 0.0f))
	{
		Vector3_x_BITS(vector3) = LevelBox_max_x_BITS(level_box);
		eax = LevelBox_min_x_BITS(level_box);
	}
	else
	{
		Vector3_x_BITS(vector3) = LevelBox_min_x_BITS(level_box);
		eax = LevelBox_max_x_BITS(level_box);
	}
	Vector3_x_BITS(vector3_2) = eax;
	if (!((double)Vector3_y(vector3_3) >= 0.0f))
	{
		Vector3_y_BITS(vector3) = LevelBox_max_y_BITS(level_box);
		eax = LevelBox_min_y_BITS(level_box);
	}
	else
	{
		Vector3_y_BITS(vector3) = LevelBox_min_y_BITS(level_box);
		eax = LevelBox_max_y_BITS(level_box);
	}
	Vector3_y_BITS(vector3_2) = eax;
	if (!((double)Vector3_z(vector3_3) >= 0.0f))
	{
		*p_eax = LevelBox_max_z_BITS(level_box);
		Vector3_z_BITS(vector3) = *p_eax;
		Vector3_z_BITS(vector3_2) = LevelBox_min_z_BITS(level_box);
		*p_edx = vector3;
		return;
	}
	*p_eax = LevelBox_min_z_BITS(level_box);
	Vector3_z_BITS(vector3) = *p_eax;
	Vector3_z_BITS(vector3_2) = LevelBox_max_z_BITS(level_box);
	*p_edx = vector3;
}

/* For each axis writes to arg3 the box-at-arg0 minimum expanded by the float arg2, clamped so it is no
   less than the value at arg1 and no greater than the box maximum shrunk by arg2. */
void BoxClampPointToInsetBox(uint32_t box, uint32_t point, uint32_t inset, uint32_t result)
{
	uint32_t level_box = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = box;
	level_box = stack;
	f0 = x87_round(x87_float(inset) + (double)LevelBox_min_x(level_box));
	vector3 = point;
	stack = float_to_bits((float)x87_round((double)LevelBox_max_x(level_box) - x87_float(inset)));
	if (!(f0 > (double)Vector3_x(vector3)))
	{
		if (!((double)Vector3_x(vector3) > x87_float(stack)))
			f0 = (double)Vector3_x(vector3);
		else
			f0 = x87_float(stack);
	}
	vector3_2 = result;
	Vector3_x(vector3_2) = (float)f0;
	f0 = x87_round(x87_float(inset) + (double)LevelBox_min_y(level_box));
	stack = float_to_bits((float)x87_round((double)LevelBox_max_y(level_box) - x87_float(inset)));
	if (!(f0 > (double)Vector3_y(vector3)))
	{
		if (!((double)Vector3_y(vector3) > x87_float(stack)))
			f0 = (double)Vector3_y(vector3);
		else
			f0 = x87_float(stack);
	}
	Vector3_y(vector3_2) = (float)f0;
	f0 = x87_round(x87_float(inset) + (double)LevelBox_min_z(level_box));
	stack = float_to_bits((float)x87_round((double)LevelBox_max_z(level_box) - x87_float(inset)));
	if (f0 > (double)Vector3_z(vector3))
	{
		Vector3_z(vector3_2) = (float)f0;
		return;
	}
	if (!((double)Vector3_z(vector3) > x87_float(stack)))
	{
		Vector3_z_BITS(vector3_2) = Vector3_z_BITS(vector3);
		return;
	}
	Vector3_z_BITS(vector3_2) = stack;
}

/* Transforms the box at arg1 by passing its minimum and maximum points (arg1 and arg1+0xC) through
   FileReadTriples, returning the last transformed result. */
uint32_t FileReadBox(uint32_t file, uint32_t box)
{
	uint32_t box_2 = 0, buffer = 0, count = 0, edx = 0, file_2 = 0, ignored = 0, ignored_2 = 0;

	box_2 = box;
	file_2 = file;
	count = 1u;
	buffer = box_2;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	count = 1u;
	buffer = box_2 + 0xCu;
	file = file_2;
	FileReadTriples(file, buffer, count, &ignored, &edx);
	return edx;
}

/* Expands the two 3-float vectors (min at ecx, max at ecx+0xC) into the 8 corner points of the box at
   eax. */
void BoxGetCorners(uint32_t eax, uint32_t ecx)
{
	MEM32(eax) = LevelBox_min_x_BITS(ecx);
	MEM32(eax + 4u) = LevelBox_min_y_BITS(ecx);
	MEM32(eax + 8u) = LevelBox_min_z_BITS(ecx);
	MEM32(eax + 0xCu) = LevelBox_min_x_BITS(ecx);
	MEM32(eax + 0x10u) = LevelBox_min_y_BITS(ecx);
	MEM32(eax + 0x14u) = LevelBox_max_z_BITS(ecx);
	MEM32(eax + 0x18u) = LevelBox_min_x_BITS(ecx);
	MEM32(eax + 0x1Cu) = LevelBox_max_y_BITS(ecx);
	MEM32(eax + 0x20u) = LevelBox_min_z_BITS(ecx);
	MEM32(eax + 0x24u) = LevelBox_min_x_BITS(ecx);
	MEM32(eax + 0x28u) = LevelBox_max_y_BITS(ecx);
	MEM32(eax + 0x2Cu) = LevelBox_max_z_BITS(ecx);
	MEM32(eax + 0x30u) = LevelBox_max_x_BITS(ecx);
	MEM32(eax + 0x34u) = LevelBox_min_y_BITS(ecx);
	MEM32(eax + 0x38u) = LevelBox_min_z_BITS(ecx);
	MEM32(eax + 0x3Cu) = LevelBox_max_x_BITS(ecx);
	MEM32(eax + 0x40u) = LevelBox_min_y_BITS(ecx);
	MEM32(eax + 0x44u) = LevelBox_max_z_BITS(ecx);
	MEM32(eax + 0x48u) = LevelBox_max_x_BITS(ecx);
	MEM32(eax + 0x4Cu) = LevelBox_max_y_BITS(ecx);
	MEM32(eax + 0x50u) = LevelBox_min_z_BITS(ecx);
	MEM32(eax + 0x54u) = LevelBox_max_x_BITS(ecx);
	MEM32(eax + 0x58u) = LevelBox_max_y_BITS(ecx);
	MEM32(eax + 0x5Cu) = LevelBox_max_z_BITS(ecx);
}

/* Slab test of a ray (origin, direction and length at +0x18) against the box in arg1: answers 1 when the
   ray enters the box within its length, 0 otherwise; the ray is not changed. GridLineSweepTest and
   CachedObjectLineSweepTest call it. */
uint32_t RayIntersectsBox(uint32_t ray, uint32_t box)
{
	uint16_t eax_2 = 0;
	uint32_t box_2 = 0, box_3 = 0, centre = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, saved_box = 0, saved_ray = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	saved_ray = ray;
	saved_box = box;
	box_2 = box;
	centre = g_esp + 0xCu;
	box_3 = box_2;
	x86_call(vcBoxCenter_entry, 0x0012A514u, 2, box_3, centre);
	stack_2C = g_esp + 0xCu;
	stack = g_esp;
	ebx = stack_2C;
	ecx = saved_box;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_2C = g_esp + 0xCu;
	stack = g_esp + 0x18u;
	ebx = stack_2C;
	ecx = saved_ray;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = -3.4028235e+38f;
	esi = saved_ray;
	stack = 0x7F7FFFFFu;
	edx = esi + 0xCu;
	ecx = 0u;
	do
	{
		f1 = FLOAT_AT(g_esp + 0x18u + ecx);
		f2 = FLOAT_AT(edx);
		if (!(fabs(f2) > 0.0001f))
		{
			if (x87_round(-f1 - FLOAT_AT(g_esp + ecx)) > 0.0f)
			{
				eax = 0u;
				g_esp = g_esp + 0x24u;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_round(FLOAT_AT(g_esp + ecx) - f1), 0.0f, 1u);
		}
		else
		{
			f2 = x87_round(1.0 / f2);
			stack_30 = float_to_bits((float)x87_round(x87_round(f1 + FLOAT_AT(g_esp + ecx)) * f2));
			t3 = f2;
			stack_2C = float_to_bits((float)x87_round(x87_round(f1 - FLOAT_AT(g_esp + ecx)) * t3));
			if (!(x87_float(stack_30) > x87_float(stack_2C)))
			{
				if (x87_float(stack_30) < x87_float(stack_2C))
				{
					if (x87_float(stack_30) > f0)
						f0 = x87_float(stack_30);
					if (x87_float(stack_2C) < x87_float(stack))
					{
						eax = stack_2C;
						stack = eax;
					}
				}
			}
			else
			{
				if (x87_float(stack_2C) > f0)
					f0 = x87_float(stack_2C);
				if (x87_float(stack_30) < x87_float(stack))
				{
					eax = stack_30;
					stack = eax;
				}
			}
			if (f0 > x87_float(stack))
			{
				eax = 0u;
				g_esp = g_esp + 0x24u;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_float(stack), 0.0f, 1u);
		}
		if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
		{
			eax = 0u;
			g_esp = g_esp + 0x24u;
			return eax;
		}
		ecx += 4u;
		edx += 4u;
	} while ((int32_t)ecx < 0xC);
	if (!(f0 > 0.0f) || !(f0 > FLOAT_AT(esi + 0x18u)))
	{
		eax = 1u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	eax = 0u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Probably tests a ray/sphere intersection: builds the difference of two positions, dot-products it with
   itself and the direction, compares the result against the squared radius at ecx+0xC, takes sqrt,
   writes the hit position, sets *p_ebp when the origin is inside and returns 1 on a hit (0 otherwise),
   calling VectorNormalize for the resulting position. */
void RayIntersectSphere(uint32_t ray, uint32_t sphere, uint8_t flags, uint32_t hit, uint32_t inside, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, sphere_2 = 0, sphere_3 = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1FFFF0 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = ray;
	stack_1FFFF0 = inside;
	ebp = stack_1FFFF0;
	MEM32(ebp) = 0u;
	stack_1FFFF0 = g_esp;
	sphere_2 = sphere;
	ecx = stack_200000;
	eax = stack_1FFFF0;
	f1 = x87_round(FLOAT_AT(sphere_2 + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(sphere_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(sphere_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	edi = stack_200000;
	esi = edi + 0xCu;
	stack_14 = esi;
	stack_18 = g_esp;
	ebx = stack_18;
	ecx = stack_14;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1FFFF0 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	stack_18 = g_esp;
	stack = g_esp;
	ebx = stack;
	ecx = stack_18;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_14 = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	sphere_3 = sphere;
	f0 = FLOAT_AT(sphere_3 + 0xCu);
	stack_18 = float_to_bits((float)x87_round(f0 * f0));
	if (x87_float(stack_1FFFF0) < 0.0f && x87_float(stack_14) > x87_float(stack_18))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = sphere_3;
		return;
	}
	f0 = x87_round(x87_float(stack_14) - x87_round(x87_float(stack_1FFFF0) * x87_float(stack_1FFFF0)));
	if (f0 > x87_float(stack_18))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = sphere_3;
		return;
	}
	edx = hit;
	f0 = x87_round(sqrt(x87_round(x87_float(stack_18) - f0)));
	t4 = x87_float(stack_14);
	f1 = x87_float(stack_1FFFF0);
	if (!(t4 > x87_float(stack_18)))
		f1 = x87_round(f1 + f0);
	else
		f1 = x87_round(f1 - f0);
	MEMF(edx) = (float)f1;
	if (FLOAT_AT(edx) > FLOAT_AT(edi + 0x18u))
	{
		if (x87_float(stack_14) < x87_float(stack_18))
			MEM32(ebp) = 1u;
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = sphere_3;
		return;
	}
	stack_14 = esi;
	esi = edx + 4u;
	stack_1FFFF0 = MEM32(edx);
	stack = esi;
	ebx = stack_14;
	ecx = stack_200000;
	eax = stack;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF0));
	t6 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF0)) + FLOAT_AT(ecx));
	t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF0)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t6;
	MEMF(eax + 4u) = (float)t7;
	if ((flags & 1u) != 0u)
	{
		edx += 0x10u;
		stack_1FFFF0 = esi;
		stack_200000 = edx;
		ebx = stack_1FFFF0;
		ecx = sphere;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t8;
		vector = edx;
		VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	}
	eax = 1u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Slab test of a ray against the box in arg1 that, on a hit, moves the ray's origin to where it enters
   the box and shortens its length (+0x18) by that much, or to where it leaves it; answers 1 on a hit and
   0 otherwise. GridLineSweepTest calls it. */
void RayClipToBox(uint32_t ray, uint32_t box)
{
	uint16_t eax_2 = 0;
	uint32_t box_2 = 0, box_3 = 0, centre = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, saved_box = 0, saved_ray = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x24u;
	saved_ray = ray;
	saved_box = box;
	box_2 = box;
	centre = g_esp + 0xCu;
	box_3 = box_2;
	x86_call(vcBoxCenter_entry, 0x0012ADE5u, 2, box_3, centre);
	stack_2C = g_esp + 0xCu;
	stack = g_esp;
	ebx = stack_2C;
	ecx = saved_box;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_2C = g_esp + 0xCu;
	stack = g_esp + 0x18u;
	ebx = stack_2C;
	ecx = saved_ray;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	esi = saved_ray;
	edi = esi + 0xCu;
	stack_30 = 0xFF7FFFFFu;
	stack_2C = 0x7F7FFFFFu;
	edx = edi;
	ecx = 0u;
	do
	{
		f0 = FLOAT_AT(g_esp + 0x18u + ecx);
		f1 = FLOAT_AT(edx);
		if (!(fabs(f1) > 0.0001f))
		{
			if (x87_round(-f0 - FLOAT_AT(g_esp + ecx)) > 0.0f)
			{
				g_esp = g_esp + 0x24u;
				return;
			}
			eax_2 = (uint16_t)x87_status(x87_round(FLOAT_AT(g_esp + ecx) - f0), 0.0f, 0u);
		}
		else
		{
			f1 = x87_round(1.0 / f1);
			stack = float_to_bits((float)x87_round(x87_round(f0 + FLOAT_AT(g_esp + ecx)) * f1));
			t3 = f1;
			f0 = x87_round(t3 * x87_round(f0 - FLOAT_AT(g_esp + ecx)));
			if (!(x87_float(stack) > f0))
			{
				if (x87_float(stack) > x87_float(stack_30))
					stack_30 = stack;
				if (f0 < x87_float(stack_2C))
					stack_2C = float_to_bits((float)f0);
			}
			else
			{
				if (f0 > x87_float(stack_30))
					stack_30 = float_to_bits((float)f0);
				if (x87_float(stack) < x87_float(stack_2C))
					stack_2C = stack;
			}
			if (x87_float(stack_30) > x87_float(stack_2C))
			{
				g_esp = g_esp + 0x24u;
				return;
			}
			eax_2 = (uint16_t)x87_status(x87_float(stack_2C), 0.0f, 0u);
		}
		if (x86_parity_even((eax_2 >> 8) & 5u) == 0u)
		{
			g_esp = g_esp + 0x24u;
			return;
		}
		ecx += 4u;
		edx += 4u;
	} while ((int32_t)ecx < 0xC);
	if (!(x87_float(stack_30) > 0.0f))
	{
		if (x87_float(stack_2C) < FLOAT_AT(esi + 0x18u))
			MEM32(esi + 0x18u) = stack_2C;
		g_esp = g_esp + 0x24u;
		return;
	}
	if (x87_float(stack_30) > FLOAT_AT(esi + 0x18u))
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if (x87_float(stack_2C) < FLOAT_AT(esi + 0x18u))
		MEM32(esi + 0x18u) = stack_2C;
	if (x87_float(stack_30) < FLOAT_AT(esi + 0x18u))
		MEMF(esi + 0x18u) = (float)x87_round(FLOAT_AT(esi + 0x18u) - x87_float(stack_30));
	stack = edi;
	ebx = stack;
	ecx = saved_ray;
	eax = saved_ray;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_30));
	t5 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_30)) + FLOAT_AT(ecx));
	t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_30)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t4 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t5;
	MEMF(eax + 4u) = (float)t6;
	g_esp = g_esp + 0x24u;
}

/* Takes two spheres (x,y,z,radius at offsets 0,4,8,0xC), rejects one with a negative radius, and either
   copies one into the output when it contains the other or, when the center distance (computed with
   sqrt) plus radii overlap, writes a merged center and radius into the output, calling VectorSubtract
   and VectorScaleAdd. */
void BoundingSphereMerge(uint32_t sphere, uint32_t other_sphere)
{
	uint32_t a = 0, b = 0, base = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, out = 0, scale = 0, sphere_2 = 0, sphere_3 = 0, vector = 0;
	uint32_t stack = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	stack_1FFFFC = other_sphere;
	edx = stack_1FFFFC;
	if (FLOAT_AT(edx + 0xCu) < 0.0f)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	sphere_2 = sphere;
	if (!(FLOAT_AT(sphere_2 + 0xCu) < 0.0f))
	{
		sphere_3 = sphere;
		ecx = stack_1FFFFC;
		f0 = x87_round(FLOAT_AT(sphere_3) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(sphere_3 + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(sphere_3 + 8u) - FLOAT_AT(ecx + 8u));
		stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		if (x87_round(x87_float(stack) + FLOAT_AT(edx + 0xCu)) <= FLOAT_AT(sphere_2 + 0xCu))
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		if (!(x87_round(x87_float(stack) + FLOAT_AT(sphere_2 + 0xCu)) <= FLOAT_AT(edx + 0xCu)))
		{
			stack_1FFFFC = float_to_bits((float)x87_round(x87_round(x87_round(x87_float(stack) + FLOAT_AT(sphere_2 + 0xCu)) + FLOAT_AT(edx + 0xCu)) * 0.5));
			if (!(x87_float(stack) < 0.0001f) || !(x87_float(stack) > -0.0001f))
			{
				b = sphere_2;
				a = edx;
				out = g_esp;
				stack = float_to_bits((float)x87_round(x87_round(x87_float(stack_1FFFFC) - FLOAT_AT(sphere_2 + 0xCu)) / x87_float(stack)));
				VectorSubtract(out, a, b);
				scale = stack;
				vector = g_esp;
				base = sphere_2;
				out = sphere_2;
				VectorScaleAdd(out, base, vector, scale, &ignored_2, &ignored);
			}
			MEM32(sphere_2 + 0xCu) = stack_1FFFFC;
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	MEM32(sphere_2) = MEM32(edx);
	MEM32(sphere_2 + 4u) = MEM32(edx + 4u);
	MEM32(sphere_2 + 8u) = MEM32(edx + 8u);
	MEM32(sphere_2 + 0xCu) = MEM32(edx + 0xCu);
	g_esp = g_esp + 0xCu;
}

/* Compares two spheres from their center floats at offsets 0/4/8 and radius at offset 0xC, returning 0
   when the squared center distance exceeds the squared sum of the radii, 2 when one sphere contains the
   other, and 1 when they overlap. */
uint32_t SphereIntersectClassify(uint32_t sphere_a, uint32_t sphere_b)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, sphere_a_2 = 0, sphere_a_3 = 0, sphere_b_2 = 0, sphere_b_3 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	stack_18 = g_esp;
	sphere_a_2 = sphere_a;
	sphere_b_2 = sphere_b;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(sphere_a_2 + 4u) - FLOAT_AT(sphere_b_2 + 4u));
	t1 = x87_round(FLOAT_AT(sphere_a_2 + 8u) - FLOAT_AT(sphere_b_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(sphere_a_2) - FLOAT_AT(sphere_b_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_14 = g_esp;
	stack = g_esp;
	ebx = stack;
	ecx = stack_14;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_18 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	sphere_b_3 = sphere_b;
	sphere_a_3 = sphere_a;
	f0 = x87_round(FLOAT_AT(sphere_b_3 + 0xCu) + FLOAT_AT(sphere_a_3 + 0xCu));
	if (x87_float(stack_18) > x87_round(f0 * f0))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	f0 = x87_round(FLOAT_AT(sphere_a_3 + 0xCu) - FLOAT_AT(sphere_b_3 + 0xCu));
	if (!(f0 >= 0.0f) || !(x87_float(stack_18) <= x87_round(f0 * f0)))
	{
		eax = 1u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 2u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* When the input box has min greater than max on every axis it fills the output with +/-FLT_MAX,
   otherwise it calls BoxGetCorners to get the box corners, transforms all eight corners by the matrix
   and translation and writes the min/max of the results to the output box. */
uint32_t BoundingBoxTransformByMatrix(uint32_t result, uint32_t box, uint32_t rotation, uint32_t position)
{
	uint32_t box_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, result_2 = 0;
	uint32_t stack = 0, saved_edi = 0, saved_position = 0, saved_rotation = 0, saved_result = 0;
	uint32_t t2 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x6Cu;
	saved_result = result;
	saved_rotation = rotation;
	saved_position = position;
	box_2 = box;
	if (!(FLOAT_AT(box_2) > FLOAT_AT(box_2 + 0xCu)) || !(FLOAT_AT(box_2 + 4u) > FLOAT_AT(box_2 + 0x10u)) || !(FLOAT_AT(box_2 + 8u) > FLOAT_AT(box_2 + 0x14u)))
	{
		eax = g_esp + 0xCu;
		BoxGetCorners(eax, box_2);
		esi = saved_result;
		MEM32(esi) = 0x7F7FFFFFu;
		MEM32(esi + 4u) = 0x7F7FFFFFu;
		MEM32(esi + 8u) = 0x7F7FFFFFu;
		MEM32(esi + 0xCu) = 0xFF7FFFFFu;
		MEM32(esi + 0x10u) = 0xFF7FFFFFu;
		MEM32(esi + 0x14u) = 0xFF7FFFFFu;
		stack = g_esp;
		edi = g_esp + 0xCu;
		ebp = 8u;
		do
		{
			saved_edi = edi;
			eax = stack;
			ebx = saved_rotation;
			ecx = saved_edi;
			edx = saved_position;
			f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
			t1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
			MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			if (FLOAT_AT(g_esp) < FLOAT_AT(esi))
			{
				ecx = MEM32(g_esp);
				MEM32(esi) = ecx;
			}
			if (FLOAT_AT(g_esp + 4u) < FLOAT_AT(esi + 4u))
				MEM32(esi + 4u) = MEM32(g_esp + 4u);
			if (FLOAT_AT(g_esp + 8u) < FLOAT_AT(esi + 8u))
				MEM32(esi + 8u) = MEM32(g_esp + 8u);
			if (FLOAT_AT(g_esp) > FLOAT_AT(esi + 0xCu))
			{
				ecx = MEM32(g_esp);
				MEM32(esi + 0xCu) = ecx;
			}
			if (FLOAT_AT(g_esp + 4u) > FLOAT_AT(esi + 0x10u))
				MEM32(esi + 0x10u) = MEM32(g_esp + 4u);
			if (FLOAT_AT(g_esp + 8u) > FLOAT_AT(esi + 0x14u))
				MEM32(esi + 0x14u) = MEM32(g_esp + 8u);
			t2 = ebp;
			ebp = t2 - 1u;
			edi += 0xCu;
		} while (t2 != 1u);
		g_esp = g_esp + 0x6Cu;
		return ecx;
	}
	result_2 = result;
	MEM32(result_2) = 0x7F7FFFFFu;
	MEM32(result_2 + 4u) = 0x7F7FFFFFu;
	MEM32(result_2 + 8u) = 0x7F7FFFFFu;
	ecx = 0xFF7FFFFFu;
	MEM32(result_2 + 0xCu) = 0xFF7FFFFFu;
	MEM32(result_2 + 0x10u) = 0xFF7FFFFFu;
	MEM32(result_2 + 0x14u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0x6Cu;
	return ecx;
}

/* When the input box has min greater than max on every axis it fills the output with +/-FLT_MAX,
   otherwise it calls BoxGetCorners to get the box corners, subtracts the point and multiplies each
   corner by the matrix to bring them into local space and writes the min/max of the results to the
   output box. */
uint32_t BoundingBoxTransformToLocal(uint32_t result, uint32_t box, uint32_t rotation, uint32_t position)
{
	uint32_t box_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, result_2 = 0;
	uint32_t saved_position = 0, saved_rotation = 0, saved_result = 0;
	uint32_t t7 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x88u;
	saved_result = result;
	saved_rotation = rotation;
	saved_position = position;
	box_2 = box;
	if (!(FLOAT_AT(box_2) > FLOAT_AT(box_2 + 0xCu)) || !(FLOAT_AT(box_2 + 4u) > FLOAT_AT(box_2 + 0x10u)) || !(FLOAT_AT(box_2 + 8u) > FLOAT_AT(box_2 + 0x14u)))
	{
		eax = g_esp + 0x28u;
		BoxGetCorners(eax, box_2);
		edx = saved_result;
		MEM32(edx) = 0x7F7FFFFFu;
		MEM32(edx + 4u) = 0x7F7FFFFFu;
		MEM32(edx + 8u) = 0x7F7FFFFFu;
		MEM32(edx + 0xCu) = 0xFF7FFFFFu;
		MEM32(edx + 0x10u) = 0xFF7FFFFFu;
		MEM32(edx + 0x14u) = 0xFF7FFFFFu;
		MEM32(g_esp + 0x24u) = g_esp + 0x18u;
		MEM32(g_esp + 0x14u) = g_esp + 0x18u;
		MEM32(g_esp + 0xCu) = g_esp;
		esi = g_esp + 0x28u;
		edi = 8u;
		do
		{
			MEM32(g_esp + 0x10u) = esi;
			ebx = MEM32(g_esp + 0x10u);
			ecx = saved_position;
			eax = MEM32(g_esp + 0x24u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			eax = MEM32(g_esp + 0xCu);
			ebx = saved_rotation;
			ecx = MEM32(g_esp + 0x14u);
			t2 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
			t3 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
			t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
			t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			if (FLOAT_AT(g_esp) < FLOAT_AT(edx))
				MEM32(edx) = MEM32(g_esp);
			if (FLOAT_AT(g_esp + 4u) < FLOAT_AT(edx + 4u))
			{
				eax = MEM32(g_esp + 4u);
				MEM32(edx + 4u) = eax;
			}
			if (FLOAT_AT(g_esp + 8u) < FLOAT_AT(edx + 8u))
				MEM32(edx + 8u) = MEM32(g_esp + 8u);
			if (FLOAT_AT(g_esp) > FLOAT_AT(edx + 0xCu))
			{
				eax = MEM32(g_esp);
				MEM32(edx + 0xCu) = eax;
			}
			if (FLOAT_AT(g_esp + 4u) > FLOAT_AT(edx + 0x10u))
				MEM32(edx + 0x10u) = MEM32(g_esp + 4u);
			f0 = FLOAT_AT(g_esp + 8u);
			t6 = FLOAT_AT(edx + 0x14u);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
			if (f0 > t6)
			{
				eax = MEM32(g_esp + 8u);
				MEM32(edx + 0x14u) = eax;
			}
			t7 = edi;
			edi = t7 - 1u;
			esi += 0xCu;
		} while (t7 != 1u);
		g_esp = g_esp + 0x88u;
		return eax;
	}
	result_2 = result;
	MEM32(result_2) = 0x7F7FFFFFu;
	MEM32(result_2 + 4u) = 0x7F7FFFFFu;
	MEM32(result_2 + 8u) = 0x7F7FFFFFu;
	MEM32(result_2 + 0xCu) = 0xFF7FFFFFu;
	MEM32(result_2 + 0x10u) = 0xFF7FFFFFu;
	MEM32(result_2 + 0x14u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0x88u;
	return result_2;
}

/* Intersects the line through arg2 and arg3 with the plane arg1 (normal in the first three floats,
   distance in the fourth), writing the intersection point into arg0 and returning 0 when the line is
   parallel to the plane and 1 otherwise. */
uint32_t LinePlaneIntersect(uint32_t intersection, uint32_t plane, uint32_t start, uint32_t end)
{
	uint32_t eax = 0, plane_2 = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t stack = 0, stack_8 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	plane_2 = plane;
	vector3_2 = start;
	t1 = x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(vector3_2));
	stack_8 = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(vector3_2)))));
	plane_2 = plane;
	vector3_2 = end;
	t2 = x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(vector3_2));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(vector3_2)))));
	f0 = x87_round(x87_float(stack) - x87_float(stack_8));
	if (f0 == 0.0f)
	{
		eax = 0u;
		return eax;
	}
	stack = float_to_bits((float)x87_round(x87_round((double)Plane_distance(plane) - x87_float(stack_8)) / f0));
	vector3 = end;
	vector3_2 = start;
	vector3_3 = intersection;
	f1 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t3 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_z(vector3_3) = (float)t3;
	vector3 = intersection;
	vector3_3 = intersection;
	f1 = x87_round((double)Vector3_y(vector3) * x87_float(stack));
	t4 = x87_round((double)Vector3_z(vector3) * x87_float(stack));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) * x87_float(stack));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_z(vector3_3) = (float)t4;
	vector3 = intersection;
	vector3_2 = start;
	vector3_3 = intersection;
	f1 = x87_round((double)Vector3_y(vector3) + (double)Vector3_y(vector3_2));
	t5 = x87_round((double)Vector3_z(vector3) + (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) + (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)f1;
	Vector3_z(vector3_3) = (float)t5;
	eax = 1u;
	return eax;
}

/* For each of six 16-byte plane equations it transforms the normal with Matrix3x3MultiplyVector and sets
   the new distance to the dot product of the transformed normal with arg3 plus the source plane's
   distance. */
void PlaneSetTransform(uint32_t new_planes, uint32_t planes, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, matrix = 0, out = 0, plane = 0, plane_2 = 0, rotation_2 = 0, vector = 0, vector3 = 0;
	uint32_t saved_position = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	stack = new_planes;
	stack_1FFFFC = planes;
	saved_position = position;
	rotation_2 = rotation;
	esi = stack_1FFFFC;
	edi = stack;
	vector = esi;
	matrix = rotation_2;
	plane = edi;
	Matrix3x3MultiplyVector(plane, matrix, vector);
	plane_2 = stack;
	vector3 = saved_position;
	t1 = x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(vector3));
	stack_1FFFFC = float_to_bits((float)x87_round(t1 + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(vector3)))));
	vector = esi + 0x10u;
	ecx = edi + 0x10u;
	matrix = rotation_2;
	Plane_distance(edi) = (float)x87_round(x87_float(stack_1FFFFC) + FLOAT_AT(esi + 0xCu));
	out = ecx;
	stack = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	vector3 = saved_position;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_1FFFFC = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	eax = stack;
	ecx = edi + 0x20u;
	stack = ecx;
	MEMF(eax + 0xCu) = (float)x87_round(x87_float(stack_1FFFFC) + FLOAT_AT(esi + 0x1Cu));
	vector = esi + 0x20u;
	matrix = rotation_2;
	out = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	vector3 = saved_position;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_1FFFFC = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = esi + 0x30u;
	MEMF(stack + 0xCu) = (float)x87_round(x87_float(stack_1FFFFC) + FLOAT_AT(esi + 0x2Cu));
	ecx = edi + 0x30u;
	matrix = rotation_2;
	out = ecx;
	stack = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	vector3 = saved_position;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_1FFFFC = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = esi + 0x40u;
	ecx = edi + 0x40u;
	MEMF(stack + 0xCu) = (float)x87_round(x87_float(stack_1FFFFC) + FLOAT_AT(esi + 0x3Cu));
	matrix = rotation_2;
	out = ecx;
	stack = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	vector3 = saved_position;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_1FFFFC = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	f0 = x87_round(x87_float(stack_1FFFFC) + FLOAT_AT(esi + 0x4Cu));
	esi += 0x50u;
	vector = esi;
	edi += 0x50u;
	MEMF(stack + 0xCu) = (float)f0;
	matrix = rotation_2;
	out = edi;
	stack = edi;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	vector3 = saved_position;
	t6 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_1FFFFC = float_to_bits((float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	MEMF(edi + 0xCu) = (float)x87_round(x87_float(stack_1FFFFC) + FLOAT_AT(esi + 0xCu));
}

/* For each of six plane equations it subtracts the dot product of the source normal with arg3 from the
   source distance and transforms the normal with Matrix3x3MultiplyVectorTransposed, returning the last
   multiply's first output. */
uint32_t PlaneSetTransformInverse(uint32_t new_planes, uint32_t planes, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, matrix = 0, out = 0, rotation_2 = 0, vector = 0, vector3 = 0;
	uint32_t stack = 0, saved_position = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	stack_200000 = new_planes;
	stack_1FFFFC = planes;
	saved_position = position;
	ebx = stack_1FFFFC;
	vector3 = position;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	esi = stack_1FFFFC;
	rotation_2 = rotation;
	edi = stack_200000;
	vector = esi;
	matrix = rotation_2;
	out = edi;
	MEMF(edi + 0xCu) = (float)x87_round(FLOAT_AT(esi + 0xCu) - x87_float(stack));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x10u;
	stack_1FFFFC = eax;
	edx = edi + 0x10u;
	ebx = stack_1FFFFC;
	vector3 = saved_position;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_200000 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = eax;
	matrix = rotation_2;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - x87_float(stack_200000));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x20u;
	stack_1FFFFC = eax;
	edx = edi + 0x20u;
	ebx = stack_1FFFFC;
	vector3 = saved_position;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_200000 = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = eax;
	matrix = rotation_2;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - x87_float(stack_200000));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x30u;
	stack_1FFFFC = eax;
	edx = edi + 0x30u;
	ebx = stack_1FFFFC;
	vector3 = saved_position;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_200000 = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = eax;
	matrix = rotation_2;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - x87_float(stack_200000));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x40u;
	stack_1FFFFC = eax;
	edx = edi + 0x40u;
	ebx = stack_1FFFFC;
	vector3 = saved_position;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_200000 = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = eax;
	matrix = rotation_2;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - x87_float(stack_200000));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x50u;
	stack_1FFFFC = eax;
	edx = edi + 0x50u;
	ebx = stack_1FFFFC;
	vector3 = saved_position;
	t6 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3));
	stack_200000 = float_to_bits((float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3)))));
	vector = eax;
	matrix = rotation_2;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - x87_float(stack_200000));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored_2);
	return eax;
}

/* Tests a point (arg1, with radius in its fourth float) against the six 16-byte rows at arg0, skipping
   rows whose bit is set in arg2, returning 0 if the point lies beyond any row's fourth float and
   otherwise the mask of rows the point is fully on the positive side of; the six rows are read as plane
   normal plus distance, which is an inference from the dot products and the 0x7F mask check, not stated
   by the code. */
uint32_t PlaneSetClassifySphere(uint32_t planes, uint32_t sphere, uint32_t skip_mask)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, sphere_2 = 0;
	uint32_t saved_edi = 0, stack_1FFFF8 = 0;
	double f0 = 0, t1 = 0;

	stack_1FFFF8 = skip_mask;
	ebp = stack_1FFFF8;
	edx = 1u;
	if (ebp == 0x7Fu)
	{
		eax = ebp;
		return eax;
	}
	esi = 0u;
	edi = planes;
	for (;;)
	{
		if ((ebp & edx) == 0u)
		{
			saved_edi = edi;
			ebx = saved_edi;
			sphere_2 = sphere;
			t1 = x87_round(FLOAT_AT(ebx + 8u) * (double)Sphere_centre(sphere_2)[2]);
			stack_1FFFF8 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Sphere_centre(sphere_2)[1]) + x87_round(FLOAT_AT(ebx) * (double)Sphere_centre(sphere_2)[0]))));
			f0 = FLOAT_AT(edi + 0xCu);
			sphere_2 = sphere;
			if (x87_round(x87_float(stack_1FFFF8) + (double)Sphere_radius(sphere_2)) < f0)
				break;
			if (x87_round(x87_float(stack_1FFFF8) - (double)Sphere_radius(sphere_2)) >= f0)
				ebp |= edx;
		}
		esi++;
		edi += 0x10u;
		edx = edx << 1;
		if ((int32_t)esi >= 6)
		{
			eax = ebp;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Walks the six 16-byte plane equations, calling BoxGetCornersByDirection for each and comparing a
   corner's dot product against the plane's distance to accumulate a bitmask returned in eax (0 when the
   box lies outside a plane). */
uint32_t BoxTestPlanes(uint32_t planes, uint32_t box, uint32_t skip_mask)
{
	uint32_t box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_1FFFF8 = 0, saved_box = 0, stack_200000 = 0;
	double t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = planes;
	saved_box = box;
	stack_1FFFF8 = skip_mask;
	esi = stack_200000;
	ebp = esi + 0x60u;
	edi = 1u;
	stack_200000 = esi;
	if (esi == ebp)
	{
		eax = stack_1FFFF8;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	for (;;)
	{
		if ((stack_1FFFF8 & edi) == 0u)
		{
			corner_b = g_esp + 0xCu;
			corner_a = g_esp;
			direction = esi;
			box_2 = saved_box;
			BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &ignored_2);
			stack_24 = g_esp;
			ebx = stack_200000;
			ecx = stack_24;
			t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
			if (!(x87_float(stack) >= FLOAT_AT(esi + 0xCu)))
			{
				stack_24 = g_esp + 0xCu;
				ebx = stack_200000;
				ecx = stack_24;
				t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
				stack_1C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
				if (x87_float(stack_1C) < FLOAT_AT(esi + 0xCu))
					break;
			}
			else
				stack_1FFFF8 = stack_1FFFF8 | edi;
		}
		esi += 0x10u;
		edi = edi << 1;
		stack_200000 = esi;
		if (esi == ebp)
		{
			eax = stack_1FFFF8;
			g_esp = g_esp + 0x18u;
			return eax;
		}
	}
	eax = 0u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Classifies a box against six 16-byte planes: for each plane it takes the box corners from
   BoxGetCornersByDirection and compares the corner dot products with the plane's distance, returning 0
   if the box lies behind a plane, 1 if it straddles one, and 2 if it is in front of every plane. */
void BoxClassifyAgainstPlanes(uint32_t planes, uint32_t box, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t zero = 0;
	uint32_t box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_box = 0, stack_200000 = 0;
	double t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = planes;
	saved_box = box;
	esi = stack_200000;
	edi = esi + 0x60u;
	ebp = 0u;
	stack_200000 = esi;
	if (esi == edi)
	{
		zero = ebp == 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = zero + 1u;
		return;
	}
	stack_28 = g_esp;
	for (;;)
	{
		corner_b = g_esp + 0xCu;
		corner_a = g_esp;
		direction = esi;
		box_2 = saved_box;
		BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, p_edx);
		ebx = stack_200000;
		ecx = stack_28;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_24 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (x87_float(stack_24) < FLOAT_AT(esi + 0xCu))
		{
			stack = g_esp + 0xCu;
			ebx = stack_200000;
			ecx = stack;
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			stack_1C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
			if (x87_float(stack_1C) < FLOAT_AT(esi + 0xCu))
				break;
			ebp = 1u;
		}
		esi += 0x10u;
		stack_200000 = esi;
		if (esi == edi)
		{
			zero = ebp == 0u;
			g_esp = g_esp + 0x18u;
			*p_eax = zero + 1u;
			return;
		}
	}
	*p_eax = 0u;
	g_esp = g_esp + 0x18u;
}

/* Expands the bounding box at edx to include the box at ecx by comparing each float component and
   copying the smaller minimums and larger maximums. */
uint32_t BoxAddPoint(uint32_t eax, uint32_t ecx, uint32_t edx)
{
	double z = 0, t1 = 0;

	if ((double)Vector3_x(ecx) < (double)LevelBox_min_x(edx))
	{
		eax = Vector3_x_BITS(ecx);
		LevelBox_min_x_BITS(edx) = eax;
	}
	if ((double)Vector3_y(ecx) < (double)LevelBox_min_y(edx))
	{
		eax = Vector3_y_BITS(ecx);
		LevelBox_min_y_BITS(edx) = eax;
	}
	if ((double)Vector3_z(ecx) < (double)LevelBox_min_z(edx))
	{
		eax = Vector3_z_BITS(ecx);
		LevelBox_min_z_BITS(edx) = eax;
	}
	if ((double)Vector3_x(ecx) > (double)LevelBox_max_x(edx))
	{
		eax = Vector3_x_BITS(ecx);
		LevelBox_max_x_BITS(edx) = eax;
	}
	if ((double)Vector3_y(ecx) > (double)LevelBox_max_y(edx))
	{
		eax = Vector3_y_BITS(ecx);
		LevelBox_max_y_BITS(edx) = eax;
	}
	z = (double)Vector3_z(ecx);
	t1 = (double)LevelBox_max_z(edx);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(z, t1, 0u);
	if (z > t1)
		LevelBox_max_z_BITS(edx) = Vector3_z_BITS(ecx);
	return eax;
}

void RayTransformToLocalSpace_entry(void)
{
	g_eax = RayTransformToLocalSpace(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void CollisionTransformSegmentToLocalSpace_entry(void)
{
	CollisionTransformSegmentToLocalSpace(g_edx, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void RayPlaneIntersect_entry(void)
{
	x87_push(RayPlaneIntersect(ARG32(0), ARG32(1), ARG32(2), ARG32(3)));
	g_esp += 4u;
}

void RaySphereIntersect_entry(void)
{
	x87_push(RaySphereIntersect(ARG32(0), ARG32(1), ARG32(2)));
	g_esp += 4u;
}

void SphereSweepAgainstBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SphereSweepAgainstBox(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RayIntersectTransformedBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RayIntersectTransformedBox(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CollisionTriangleContainsPoint_entry(void)
{
	g_eax = CollisionTriangleContainsPoint(g_edx, ARG32(0));
	g_esp += 4u;
}

void CollisionTriangleClosestEdgePoint_entry(void)
{
	CollisionTriangleClosestEdgePoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SphereSweepAgainstTriangles_entry(void)
{
	g_eax = SphereSweepAgainstTriangles(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_esp += 4u;
}

void RayIntersectTriangleListNearest_entry(void)
{
	g_eax = RayIntersectTriangleListNearest(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7));
	g_esp += 4u;
}

void SphereSweepAgainstSphere_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SphereSweepAgainstSphere(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoundingBoxUnion_entry(void)
{
	g_eax = BoundingBoxUnion(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}

void SphereOverlapTest_entry(void)
{
	g_eax = SphereOverlapTest(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SphereIntersectsBox_entry(void)
{
	g_eax = SphereIntersectsBox(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void BoxAddVertices_entry(void)
{
	BoxAddVertices(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void BoxGetCornersByDirection_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	BoxGetCornersByDirection(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void BoxClampPointToInsetBox_entry(void)
{
	BoxClampPointToInsetBox(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void FileReadBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = FileReadBox(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoxGetCorners_entry(void)
{
	BoxGetCorners(g_eax, g_ecx);
	g_esp += 4u;
}

void RayIntersectsBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RayIntersectsBox(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RayIntersectSphere_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	RayIntersectSphere(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void RayClipToBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RayClipToBox(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BoundingSphereMerge_entry(void)
{
	BoundingSphereMerge(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SphereIntersectClassify_entry(void)
{
	g_eax = SphereIntersectClassify(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void BoundingBoxTransformByMatrix_entry(void)
{
	g_ecx = BoundingBoxTransformByMatrix(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void BoundingBoxTransformToLocal_entry(void)
{
	g_eax = BoundingBoxTransformToLocal(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void LinePlaneIntersect_entry(void)
{
	g_eax = LinePlaneIntersect(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void PlaneSetTransform_entry(void)
{
	PlaneSetTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void PlaneSetTransformInverse_entry(void)
{
	g_eax = PlaneSetTransformInverse(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void PlaneSetClassifySphere_entry(void)
{
	g_eax = PlaneSetClassifySphere(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void BoxTestPlanes_entry(void)
{
	g_eax = BoxTestPlanes(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void BoxClassifyAgainstPlanes_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	BoxClassifyAgainstPlanes(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void BoxAddPoint_entry(void)
{
	g_eax = BoxAddPoint(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}
