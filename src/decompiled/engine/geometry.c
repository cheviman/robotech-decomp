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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, matrix = 0, out = 0, vector = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	esi = ray;
	edi = local_ray;
	ebx = ray;
	ecx = position;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = local_ray;
	ebx = transform;
	ecx = frame;
	t2 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
	t3 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
	t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
	t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	eax = transform;
	vector = esi + 0xCu;
	matrix = eax;
	out = edi + 0xCu;
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored);
	MEM32(edi + 0x18u) = MEM32(esi + 0x18u);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Transforms the difference of arg0 and arg1 by the matrix edx with Matrix3x3MultiplyVectorTransposed
   into esi, and copies edi's +0xC field into esi+0xC, or -1.0f when that field is negative. */
void CollisionTransformSegmentToLocalSpace(uint32_t edx, uint32_t esi, uint32_t segment, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, matrix = 0, out = 0, vector = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	edi = segment;
	if (FLOAT_AT(edi + 0xCu) < 0.0f)
	{
		MEM32(esi + 0xCu) = 0xBF800000u;
		g_esp = g_esp + 0xCu;
		return;
	}
	ebx = segment;
	ecx = position;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = frame;
	matrix = edx;
	out = esi;
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	MEM32(esi + 0xCu) = MEM32(edi + 0xCu);
	g_esp = g_esp + 0xCu;
}

/* Computes the ray/plane intersection parameter from the origin, direction and plane-point vectors
   against a plane normal, returning -1.0 when the direction is parallel to the plane. */
double RayPlaneIntersect(uint32_t origin, uint32_t direction, uint32_t plane_point, uint32_t normal)
{
	uint32_t ebx = 0, ecx = 0;
	float stack = 0, stack_8 = 0, stack_C = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	ebx = normal;
	ecx = plane_point;
	t1 = x87_round((double)Vector3_z(ebx) * (double)Vector3_z(ecx));
	stack_8 = (float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(ebx) * (double)Vector3_y(ecx)) + x87_round((double)Vector3_x(ebx) * (double)Vector3_x(ecx))));
	ebx = normal;
	ecx = origin;
	t2 = x87_round((double)Vector3_z(ebx) * (double)Vector3_z(ecx));
	stack = (float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(ebx) * (double)Vector3_y(ecx)) + x87_round((double)Vector3_x(ebx) * (double)Vector3_x(ecx))));
	ebx = normal;
	ecx = direction;
	t3 = x87_round((double)Vector3_z(ebx) * (double)Vector3_z(ecx));
	stack_C = (float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(ebx) * (double)Vector3_y(ecx)) + x87_round((double)Vector3_x(ebx) * (double)Vector3_x(ecx))));
	if (stack_C != 0.0f)
	{
		f0 = -x87_round(x87_round((double)-stack_8 + stack) / stack_C);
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
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0;
	float stack = 0, stack_18 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	ebx = sphere;
	ecx = origin;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
	stack = (float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
	ebx = frame;
	ecx = direction;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_18 = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0 = FLOAT_AT(sphere + 0xCu);
	f0 = x87_round(x87_round(f0 * f0) - x87_round(x87_round((double)stack * stack) - x87_round((double)stack_18 * stack_18)));
	if (!(f0 < 0.0f))
	{
		f0 = x87_round(stack_18 - x87_round(sqrt(f0)));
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
	uint32_t a = 0, arg0 = 0, b = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, maximum = 0, origin = 0, position_2 = 0, segment_2 = 0, sphere = 0;
	uint32_t saved_position = 0, saved_transform = 0, saved_box = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xA4u;
	frame = g_esp;
	saved_box = box;
	saved_transform = transform;
	saved_position = position;
	edx = transform;
	position_2 = position;
	segment_2 = segment;
	esi = frame + 0x50u;
	MEM32(frame + 0x78u) = 0u;
	CollisionTransformSegmentToLocalSpace(edx, esi, segment_2, position_2);
	ebp = trace;
	MEM32(frame + 0x6Cu) = ebp + 0x30u;
	MEM32(frame + 0x4Cu) = frame + 0x34u;
	eax = MEM32(frame + 0x4Cu);
	ebx = saved_transform;
	ecx = MEM32(frame + 0x6Cu);
	t1 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
	t2 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
	t3 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
	t4 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	f0 = x87_round(FLOAT_AT(frame + 0x5Cu) + FLOAT_AT(ebp + 0x3Cu));
	ecx = 0u;
	edx = CollisionBoxFace_axis_b_VA(CollisionBoxFaces_VA);
	MEM32(frame + 0x6Cu) = 0u;
	MEM32(frame + 0x4Cu) = 0u;
	MEM32(frame + 0x70u) = CollisionBoxFace_axis_b_VA(CollisionBoxFaces_VA);
	MEMF(frame + 0x7Cu) = (float)x87_round(f0 + 0.001f);
	MEMF(frame + 0x60u) = (float)-FLOAT_AT(frame + 0x34u);
	MEMF(frame + 0x64u) = (float)-FLOAT_AT(frame + 0x38u);
	MEMF(frame + 0x68u) = (float)-FLOAT_AT(frame + 0x3Cu);
	do
	{
		esi = saved_box;
		ecx = (int32_t)ecx >> 1;
		eax = MEM32(edx - 8u);
		MEMF(frame) = (float)FLOAT_AT((MEM32(frame + 0x4Cu) + ecx) * 4u + CollisionBoxFaceNormals_VA);
		f0 = x87_round(FLOAT_AT(frame) * FLOAT_AT(esi + eax * 4u));
		f1 = x87_round(FLOAT_AT(frame) * f0);
		MEMF(frame + 4u) = (float)f1;
		MEMF(frame + 0x98u + ecx * 4u) = (float)f1;
		if (!(x87_round(FLOAT_AT(frame) * FLOAT_AT(frame + 0x50u + ecx * 4u)) < f0))
		{
			edi = frame + 0x34u + ecx * 4u;
			f0 = x87_round(FLOAT_AT(frame) * FLOAT_AT(edi));
			if (!(f0 < 0.001f) || !(f0 > -0.001f))
			{
				f0 = x87_round(FLOAT_AT(frame) * FLOAT_AT(frame + 0x5Cu));
				MEM32(frame + 0x28u) = MEM32(frame + 0x50u);
				MEM32(frame + 0x2Cu) = MEM32(frame + 0x54u);
				MEM32(frame + 0x30u) = MEM32(frame + 0x58u);
				f0 = x87_round(FLOAT_AT(frame + 0x28u + ecx * 4u) - f0);
				MEMF(frame + 0x28u + ecx * 4u) = (float)f0;
				if (!(x87_round(x87_round(f0 - FLOAT_AT(frame + 4u)) * FLOAT_AT(frame)) < 0.0f))
				{
					if (FLOAT_AT(edi) != 0.0f)
					{
						f1 = x87_round(FLOAT_AT(frame + 4u) - f0);
						MEM32(frame + 0x14u) = frame + 0x34u;
						f1 = x87_round(f1 / FLOAT_AT(edi));
						MEM32(frame + 0x18u) = frame + 0x28u;
						MEM32(frame) = frame + 0x1Cu;
						MEMF(frame + 4u) = (float)f1;
						ebx = MEM32(frame + 0x14u);
						ecx = MEM32(frame + 0x18u);
						eax = MEM32(frame);
						t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 4u));
						t6 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 4u)) + FLOAT_AT(ecx));
						t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 4u)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t6;
						MEMF(eax + 4u) = (float)t7;
						f0 = FLOAT_AT(frame + 4u);
					}
					else
						f0 = -1.0;
				}
				else
				{
					f0 = x87_round(FLOAT_AT(frame + 4u) - f0);
					MEM32(frame + 0x1Cu) = MEM32(frame + 0x28u);
					f0 = x87_round(f0 * FLOAT_AT(frame));
					f1 = FLOAT_AT(frame);
					MEM32(frame + 0x20u) = MEM32(frame + 0x2Cu);
					ecx = frame + 0x1Cu + ecx * 4u;
					MEM32(frame + 0x24u) = MEM32(frame + 0x30u);
					MEMF(ecx) = (float)x87_round(x87_round(f1 * f0) + FLOAT_AT(ecx));
				}
				if (!(fabs(f0) > FLOAT_AT(frame + 0x7Cu)))
				{
					ecx = MEM32(frame + 0x20u);
					MEMF(frame) = (float)f0;
					eax = MEM32(frame + 0x1Cu);
					edi = MEM32(edx);
					MEM32(frame + 0xCu) = ecx;
					MEM32(frame + 8u) = eax;
					maximum = esi + 0xCu;
					ecx = MEM32(edx - 4u);
					ebx = esi;
					esi = frame + 0x1Cu;
					edx = frame + 8u;
					MEM32(frame + 0x10u) = MEM32(frame + 0x24u);
					eax = VectorClampToBounds(ecx, edx, ebx, esi, edi, maximum);
					L_11B3D8 = eax != 0u;
					if (!L_11B3D8)
					{
						sphere = frame + 0x50u;
						direction = frame + 0x60u;
						origin = frame + 8u;
						f0_2 = RaySphereIntersect(origin, direction, sphere);
						MEMF(frame) = (float)f0_2;
						L_11B3D8 = f0_2 != -1.0;
						if (!L_11B3D8)
						{
							MEM32(frame) = 0x49742400u;
							esi = arg3;
						}
					}
					if (L_11B3D8)
					{
						if (!(FLOAT_AT(frame) < 0.0f))
							esi = arg3;
						else
						{
							esi = arg3;
							arg0 = esi;
							eax = x86_icall(MEM32((esi >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011B3FDu, 0x0011B404u, 1, arg0);
							if ((MEM8(eax + 0x90u) & 0x20u) != 0u)
							{
								g_esp = g_esp + 0xA4u;
								return eax;
							}
							MEM32(frame + 0x18u) = frame + 0x50u;
							MEM32(frame + 4u) = frame + 8u;
							MEM32(frame + 0x14u) = frame + 0x80u;
							ebx = MEM32(frame + 4u);
							ecx = MEM32(frame + 0x18u);
							eax = MEM32(frame + 0x14u);
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
							t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t8;
							MEM32(frame + 0x14u) = frame + 0x34u;
							MEM32(frame + 0x18u) = frame + 0x80u;
							ebx = MEM32(frame + 0x18u);
							ecx = MEM32(frame + 0x14u);
							t9 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
							MEMF(frame + 0x74u) = (float)x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
							if (FLOAT_AT(frame + 0x74u) > -0.001f)
							{
								edx = MEM32(frame + 8u);
								ecx = MEM32(frame + 0x10u);
								MEMF(ebp + 0x54u) = (float)-FLOAT_AT(frame);
								MEM32(frame + 0x78u) = 1u;
								MEM32(ebp + 0x50u) = 1u;
								eax = MEM32(frame + 0xCu);
								MEM32(ebp + 0x2Cu) = esi;
								MEM32(ebp + 0x64u) = 0xFFFFFFFFu;
								MEM32(frame + 0x40u) = edx;
								MEM32(frame + 0x44u) = eax;
								MEM32(frame + 0x48u) = ecx;
							}
						}
					}
					if (MEM32(ebp + 0x50u) == 0u && FLOAT_AT(frame) >= 0.0f && FLOAT_AT(frame) < FLOAT_AT(ebp + 0x3Cu) && FLOAT_AT(frame) < FLOAT_AT(ebp + 0x40u))
					{
						MEM32(frame + 0x18u) = frame + 0x50u;
						MEM32(frame + 4u) = frame + 8u;
						MEM32(frame + 0x14u) = frame + 0x8Cu;
						ebx = MEM32(frame + 4u);
						ecx = MEM32(frame + 0x18u);
						eax = MEM32(frame + 0x14u);
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						t10 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t10;
						b = frame + 0x34u;
						a = frame + 0x8Cu;
						f0_2 = Vector3DotProduct(a, b);
						if (f0_2 > -0.001f)
						{
							edx = MEM32(frame + 8u);
							eax = MEM32(frame + 0xCu);
							MEM32(ebp + 0x40u) = MEM32(frame);
							ecx = MEM32(frame + 0x10u);
							MEM32(frame + 0x78u) = 1u;
							MEM32(ebp + 0x2Cu) = esi;
							MEM32(ebp + 0x64u) = 0xFFFFFFFFu;
							MEM32(frame + 0x40u) = edx;
							MEM32(frame + 0x44u) = eax;
							MEM32(frame + 0x48u) = ecx;
						}
					}
					edx = MEM32(frame + 0x70u);
				}
			}
		}
		ecx = MEM32(frame + 0x6Cu) + 1u;
		edi = MEM32(frame + 0x4Cu) + 3u;
		MEM32(frame + 0x6Cu) = ecx;
		MEM32(frame + 0x4Cu) = edi;
		edx += 0xCu;
		MEM32(frame + 0x70u) = edx;
	} while ((int32_t)edx < 0x1BA318);
	eax = MEM32(frame + 0x78u);
	if (eax != 0u)
	{
		MEM32(frame + 0x74u) = frame + 0x40u;
		MEM32(frame + 0x7Cu) = ebp + 0x44u;
		eax = MEM32(frame + 0x7Cu);
		ebx = saved_transform;
		ecx = MEM32(frame + 0x74u);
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
	uint32_t centre = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, local_ray = 0, position_2 = 0, ray_2 = 0, transform = 0;
	uint32_t stack_54 = 0, stack_58 = 0, saved_handle = 0, saved_rotation = 0, saved_box = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	saved_box = box;
	saved_rotation = rotation;
	saved_handle = handle;
	edi = ray;
	position_2 = position;
	transform = rotation;
	ray_2 = edi;
	local_ray = frame + 0x30u;
	esi = 0xFFFFFFFFu;
	RayTransformToLocalSpace(local_ray, ray_2, transform, position_2);
	centre = frame + 0xCu;
	box = saved_box;
	x86_call(vcBoxCenter_entry, 0x0011B5E1u, 2, box, centre);
	ignored = g_ecx;
	ebx = frame + 0xCu;
	ecx = saved_box;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame + 0xCu;
	ecx = frame + 0x30u;
	eax = frame + 0x18u;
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
		f0 = FLOAT_AT(frame + 0x18u + ecx * 4u);
		f1 = FLOAT_AT(frame + 0x3Cu + ecx * 4u);
		if (!(fabs(f1) > 0.0001f))
		{
			if (x87_round(-f0 - FLOAT_AT(frame + ecx * 4u)) > 0.0f)
			{
				eax = 0u;
				g_esp = g_esp + 0x4Cu;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_round(FLOAT_AT(frame + ecx * 4u) - f0), 0.0f, 0u);
		}
		else
		{
			f1 = x87_round(1.0 / f1);
			stack = (float)x87_round(x87_round(f0 + FLOAT_AT(frame + ecx * 4u)) * f1);
			t3 = f1;
			f0 = x87_round(t3 * x87_round(f0 - FLOAT_AT(frame + ecx * 4u)));
			if (!(stack > f0))
			{
				if (stack > x87_float(stack_58))
				{
					stack_58 = float_to_bits(stack);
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
				if (stack < x87_float(stack_54))
					stack_54 = float_to_bits(stack);
			}
			if (x87_float(stack_58) > x87_float(stack_54))
			{
				eax = 0u;
				g_esp = g_esp + 0x4Cu;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_float(stack_54), 0.0f, 0u);
		}
		if (x86_parity_even((eax_2 >> 8) & 5u) == 0u || x87_float(stack_58) > FLOAT_AT(edi + 0x18u))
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
	ecx = hit;
	if (!(x87_float(stack_58) < FLOAT_AT(ecx + 0x10u)))
	{
		eax = 1u;
		g_esp = g_esp + 0x4Cu;
		return eax;
	}
	f0 = FLOAT_AT(frame + 0x3Cu + esi * 4u);
	MEM32(ecx + 0xCu) = saved_handle;
	MEM32(frame + 0x24u) = 0u;
	MEM32(frame + 0x28u) = 0u;
	MEM32(frame + 0x2Cu) = 0u;
	MEM32(ecx + 0x10u) = stack_58;
	if (!(f0 > 0.0f))
		MEM32(frame + 0x24u + esi * 4u) = 0x3F800000u;
	else
		MEM32(frame + 0x24u + esi * 4u) = 0xBF800000u;
	eax = ecx + 0x14u;
	ebx = saved_rotation;
	ecx = frame + 0x24u;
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
	uint32_t eax = 0, ebx = 0, ecx = 0;

	ebx = point;
	ecx = edx + 0x34u;
	if (!((float)x87_round(x87_round((double)Vector3_z(ebx) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)Vector3_y(ebx) * FLOAT_AT(ecx + 4u)) + x87_round((double)Vector3_x(ebx) * FLOAT_AT(ecx)))) < FLOAT_AT(edx + 0x40u)))
	{
		ebx = point;
		ecx = edx + 0x44u;
		if (!((float)x87_round(x87_round((double)Vector3_z(ebx) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)Vector3_y(ebx) * FLOAT_AT(ecx + 4u)) + x87_round((double)Vector3_x(ebx) * FLOAT_AT(ecx)))) < FLOAT_AT(edx + 0x50u)))
		{
			ebx = point;
			ecx = edx + 0x54u;
			if (!((float)x87_round(x87_round((double)Vector3_z(ebx) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)Vector3_y(ebx) * FLOAT_AT(ecx + 4u)) + x87_round((double)Vector3_x(ebx) * FLOAT_AT(ecx)))) < FLOAT_AT(edx + 0x60u)))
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
	uint32_t closest_2 = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, end = 0, esi = 0, frame = 0, length = 0, start = 0;
	uint32_t saved_closest = 0, saved_point = 0;
	float stack_4C = 0, stack = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	saved_point = point;
	saved_closest = closest;
	ebx = point;
	esi = triangle;
	closest_2 = frame;
	length = MEM32(esi + 0x88u);
	direction = esi + 0x64u;
	edi = esi + 0xCu;
	end = edi;
	start = esi;
	point = ebx;
	VectorClosestPointOnSegment(point, start, end, direction, length, closest_2);
	closest_2 = frame + 0xCu;
	length = MEM32(esi + 0x8Cu);
	direction = esi + 0x70u;
	ebp = esi + 0x18u;
	end = ebp;
	start = edi;
	point = ebx;
	VectorClosestPointOnSegment(point, start, end, direction, length, closest_2);
	closest_2 = frame + 0x18u;
	length = MEM32(esi + 0x90u);
	direction = esi + 0x7Cu;
	end = esi;
	start = ebp;
	point = ebx;
	VectorClosestPointOnSegment(point, start, end, direction, length, closest_2);
	ebx = saved_point;
	ecx = frame;
	eax = frame + 0x30u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = saved_point;
	ecx = frame + 0xCu;
	eax = frame + 0x3Cu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx = saved_point;
	ecx = frame + 0x18u;
	eax = frame + 0x24u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	ebx = frame + 0x30u;
	ecx = frame + 0x30u;
	stack = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	ebx = frame + 0x3Cu;
	ecx = frame + 0x3Cu;
	stack_1FFFFC = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	ebx = frame + 0x24u;
	ecx = frame + 0x24u;
	stack_4C = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	f0 = stack;
	ecx = saved_closest;
	eax = MEM32(frame + 4u);
	MEMF(ecx) = (float)FLOAT_AT(frame);
	edx = MEM32(frame + 8u);
	MEM32(ecx + 4u) = eax;
	MEM32(ecx + 8u) = edx;
	if (stack_1FFFFC < f0)
	{
		edx = MEM32(frame + 0x10u);
		f0 = stack_1FFFFC;
		MEM32(ecx) = MEM32(frame + 0xCu);
		eax = MEM32(frame + 0x14u);
		MEM32(ecx + 4u) = edx;
		MEM32(ecx + 8u) = eax;
	}
	if (stack_4C < f0)
	{
		eax = MEM32(frame + 0x1Cu);
		MEM32(ecx) = MEM32(frame + 0x18u);
		edx = MEM32(frame + 0x20u);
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
	uint32_t a = 0, b = 0, closest = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, matrix = 0, normal = 0, origin = 0, out = 0, plane_point = 0, point = 0, position_2 = 0, segment_2 = 0, sphere = 0, triangle = 0, vector = 0;
	uint32_t saved_arg4 = 0, saved_position = 0, saved_transform = 0, stack_1FFFFC = 0, saved_count = 0;
	float stack_9C = 0, stack_A0 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	saved_count = count;
	stack_1FFFFC = entries;
	saved_transform = transform;
	saved_position = position;
	saved_arg4 = arg4;
	eax = position;
	MEM32(frame + 0x68u) = 0u;
	if (eax != 0u || transform != 0u)
	{
		edi = transform;
		position_2 = eax;
		segment_2 = segment;
		edx = edi;
		esi = frame + 0x44u;
		CollisionTransformSegmentToLocalSpace(edx, esi, segment_2, position_2);
		esi = trace;
		vector = esi + 0x30u;
		matrix = edi;
		out = frame + 0xCu;
		Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored);
	}
	else
	{
		eax = segment;
		edx = MEM32(eax + 4u);
		esi = trace;
		MEM32(frame + 0x44u) = MEM32(eax);
		ecx = MEM32(eax + 8u);
		MEM32(frame + 0x48u) = edx;
		edx = MEM32(eax + 0xCu);
		eax = MEM32(esi + 0x30u);
		MEM32(frame + 0x4Cu) = ecx;
		ecx = MEM32(esi + 0x34u);
		MEM32(frame + 0x50u) = edx;
		edx = MEM32(esi + 0x38u);
		MEM32(frame + 0xCu) = eax;
		MEM32(frame + 0x10u) = ecx;
		MEM32(frame + 0x14u) = edx;
	}
	edi = saved_count;
	MEMF(frame + 0x64u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0x50u) + FLOAT_AT(esi + 0x3Cu)) + 0.001f);
	MEMF(frame + 0x58u) = (float)-FLOAT_AT(frame + 0xCu);
	MEMF(frame + 0x5Cu) = (float)-FLOAT_AT(frame + 0x10u);
	MEMF(frame + 0x60u) = (float)-FLOAT_AT(frame + 0x14u);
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
			MEM32(frame + 0x54u) = frame + 0x44u;
			ebx = MEM32(frame + 0x54u);
			ecx = ebp;
			MEMF(frame + 0x74u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			if (!(FLOAT_AT(frame + 0x74u) < FLOAT_AT(ebp + 0xCu)))
			{
				MEM32(frame + 0x54u) = ebp;
				ebx = frame + 0xCu;
				ecx = MEM32(frame + 0x54u);
				MEMF(frame + 0x70u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				if (!(FLOAT_AT(frame + 0x70u) < 0.001f) || !(FLOAT_AT(frame + 0x70u) > -0.001f))
				{
					MEMF(frame + 0x54u) = (float)-FLOAT_AT(frame + 0x50u);
					ebx = ebp;
					ecx = frame + 0x44u;
					eax = frame + 0x38u;
					t1 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x54u)) + FLOAT_AT(ecx));
					t2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x54u)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x54u)) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t1;
					MEMF(eax + 4u) = (float)t2;
					ebx = frame + 0x38u;
					ecx = ebp;
					MEMF(frame + 0x78u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = x87_round(FLOAT_AT(frame + 0x78u) - FLOAT_AT(ebp + 0xCu));
					stack_9C = (float)f0;
					if (!(f0 < 0.0f))
					{
						normal = ebp;
						plane_point = edx;
						direction = frame + 0xCu;
						origin = frame + 0x38u;
						f0_2 = RayPlaneIntersect(origin, direction, plane_point, normal);
						stack_9C = (float)f0_2;
						MEM32(frame + 0x28u) = frame + 0x2Cu;
						ebx = frame + 0xCu;
						ecx = frame + 0x38u;
						eax = MEM32(frame + 0x28u);
						t3 = x87_round(x87_round(FLOAT_AT(ebx) * stack_9C) + FLOAT_AT(ecx));
						t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * stack_9C) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * stack_9C) + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t3;
						MEMF(eax + 4u) = (float)t4;
					}
					else
					{
						stack_A0 = -stack_9C;
						MEM32(frame + 0x28u) = ebp;
						MEM32(frame + 0x54u) = frame + 0x38u;
						ebx = MEM32(frame + 0x28u);
						ecx = MEM32(frame + 0x54u);
						eax = frame + 0x2Cu;
						t5 = x87_round(x87_round(FLOAT_AT(ebx) * stack_A0) + FLOAT_AT(ecx));
						t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * stack_A0) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * stack_A0) + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t5;
						MEMF(eax + 4u) = (float)t6;
					}
					if (!(fabs(stack_9C) > FLOAT_AT(frame + 0x64u)))
					{
						eax = MEM32(frame + 0x30u);
						MEM32(frame) = MEM32(frame + 0x2Cu);
						MEM32(frame + 8u) = MEM32(frame + 0x34u);
						MEM32(frame + 4u) = eax;
						point = frame + 0x2Cu;
						MEM32(frame + 0x18u) = float_to_bits(stack_9C);
						eax = CollisionTriangleContainsPoint(edx, point);
						if (eax != 0u)
						{
							if (FLOAT_AT(frame + 0x18u) < 0.0f)
							{
								MEM32(frame + 0x28u) = frame + 0x7Cu;
								ebx = frame;
								ecx = frame + 0x44u;
								eax = MEM32(frame + 0x28u);
								f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
								t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t7;
								MEM32(frame + 0x28u) = frame + 0xCu;
								ebx = frame + 0x7Cu;
								ecx = MEM32(frame + 0x28u);
								MEMF(frame + 0x6Cu) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
								if (FLOAT_AT(frame + 0x6Cu) > -0.001f)
								{
									edx = MEM32(frame);
									MEMF(esi + 0x54u) = (float)-FLOAT_AT(frame + 0x18u);
									MEM32(frame + 0x68u) = 1u;
									MEM32(esi + 0x50u) = 1u;
									eax = MEM32(frame + 4u);
									MEM32(esi + 0x2Cu) = saved_arg4;
									ecx = MEM32(frame + 8u);
									MEM32(esi + 0x64u) = 0xFFFFFFFFu;
									MEM32(frame + 0x1Cu) = edx;
									MEM32(frame + 0x20u) = eax;
									MEM32(frame + 0x24u) = ecx;
								}
							}
						}
						else
						{
							closest = frame;
							triangle = stack_1FFFFC;
							point = frame + 0x2Cu;
							CollisionTriangleClosestEdgePoint(point, triangle, closest);
							sphere = frame + 0x44u;
							direction = frame + 0x58u;
							origin = frame;
							f0_2 = RaySphereIntersect(origin, direction, sphere);
							MEMF(frame + 0x18u) = (float)f0_2;
							if (f0_2 != -1.0)
							{
								if (FLOAT_AT(frame + 0x18u) < 0.0f)
								{
									MEM32(frame + 0x28u) = frame + 0x7Cu;
									ebx = frame;
									ecx = frame + 0x44u;
									eax = MEM32(frame + 0x28u);
									f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
									t7 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
									MEMF(eax + 4u) = (float)f1;
									MEMF(eax + 8u) = (float)t7;
									MEM32(frame + 0x28u) = frame + 0xCu;
									ebx = frame + 0x7Cu;
									ecx = MEM32(frame + 0x28u);
									MEMF(frame + 0x6Cu) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
									if (FLOAT_AT(frame + 0x6Cu) > -0.001f)
									{
										edx = MEM32(frame);
										MEMF(esi + 0x54u) = (float)-FLOAT_AT(frame + 0x18u);
										MEM32(frame + 0x68u) = 1u;
										MEM32(esi + 0x50u) = 1u;
										eax = MEM32(frame + 4u);
										MEM32(esi + 0x2Cu) = saved_arg4;
										ecx = MEM32(frame + 8u);
										MEM32(esi + 0x64u) = 0xFFFFFFFFu;
										MEM32(frame + 0x1Cu) = edx;
										MEM32(frame + 0x20u) = eax;
										MEM32(frame + 0x24u) = ecx;
									}
								}
							}
							else
								MEM32(frame + 0x18u) = 0x49742400u;
						}
						if (MEM32(esi + 0x50u) == 0u && FLOAT_AT(frame + 0x18u) >= 0.0f && FLOAT_AT(frame + 0x18u) < FLOAT_AT(esi + 0x3Cu) && FLOAT_AT(frame + 0x18u) < FLOAT_AT(esi + 0x40u))
						{
							MEM32(frame + 0x28u) = frame + 0x88u;
							ebx = frame;
							ecx = frame + 0x44u;
							eax = MEM32(frame + 0x28u);
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
							t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t8;
							b = frame + 0xCu;
							a = frame + 0x88u;
							f0_2 = Vector3DotProduct(a, b);
							if (f0_2 > -0.001f)
							{
								edx = MEM32(frame + 0x18u);
								eax = MEM32(frame);
								MEM32(esi + 0x2Cu) = saved_arg4;
								ecx = MEM32(frame + 4u);
								MEM32(esi + 0x40u) = edx;
								edx = MEM32(frame + 8u);
								MEM32(frame + 0x68u) = 1u;
								MEM32(esi + 0x64u) = edi;
								MEM32(frame + 0x1Cu) = eax;
								MEM32(frame + 0x20u) = ecx;
								MEM32(frame + 0x24u) = edx;
							}
						}
					}
				}
			}
		}
		edx = stack_1FFFFC + 0x94u;
		edi--;
		ebp += 0x94u;
		stack_1FFFFC = edx;
	} while ((int32_t)edi > 0);
	eax = MEM32(frame + 0x68u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x94u;
		return eax;
	}
	if (saved_position != 0u || saved_transform != 0u)
	{
		MEM32(frame + 0x6Cu) = frame + 0x1Cu;
		MEM32(frame + 0x64u) = esi + 0x44u;
		eax = MEM32(frame + 0x64u);
		ebx = saved_transform;
		ecx = MEM32(frame + 0x6Cu);
		edx = saved_position;
		f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
		t9 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
		MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t9;
		g_esp = g_esp + 0x94u;
		return eax;
	}
	eax = MEM32(frame + 0x1Cu);
	ecx = MEM32(frame + 0x20u);
	edx = MEM32(frame + 0x24u);
	MEM32(esi + 0x44u) = eax;
	MEM32(esi + 0x48u) = ecx;
	MEM32(esi + 0x4Cu) = edx;
	g_esp = g_esp + 0x94u;
	return eax;
}

/* Iterates a list of 0x94-byte triangle records, tests each with a barycentric ray-triangle intersection
   (using a 0.0001f determinant epsilon and barycentric bounds), and stores the nearest hit distance and
   point in the output, after calling RayTransformToLocalSpace. */
uint32_t RayIntersectTriangleListNearest(uint32_t arg0, uint32_t triangles, uint32_t transform, uint32_t position, uint32_t count, uint32_t ray, uint8_t arg6, uint32_t hit)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, local_ray = 0, ray_2 = 0;
	uint32_t saved_transform = 0, stack_1FFFFC = 0, saved_arg0 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0;

	g_esp = g_esp - 0xA4u;
	frame = g_esp;
	saved_arg0 = arg0;
	stack_1FFFFC = triangles;
	saved_transform = transform;
	ray_2 = ray;
	local_ray = frame + 0x58u;
	ebp = 0u;
	eax = RayTransformToLocalSpace(local_ray, ray_2, transform, position);
	edx = saved_arg0;
	if ((int32_t)edx <= 0)
	{
		g_esp = g_esp + 0xA4u;
		return eax;
	}
	MEM32(frame + 0x90u) = frame + 0x3Cu;
	MEM32(frame + 0x9Cu) = frame + 0x24u;
	MEM32(frame + 0x94u) = frame + 0x24u;
	MEM32(frame + 0x8Cu) = frame + 0x64u;
	MEM32(frame + 0x84u) = frame + 0x30u;
	MEM32(frame + 0x7Cu) = frame + 0x30u;
	MEM32(frame + 0x80u) = frame + 0x3Cu;
	MEM32(frame + 0x78u) = frame + 0x58u;
	esi = stack_1FFFFC;
	MEM32(frame + 0x88u) = frame + 0xCu;
	MEM32(frame + 0xA0u) = frame + 0x3Cu;
	edi = hit;
	MEM32(frame + 0x50u) = frame + 0xCu;
	MEM32(frame + 0x98u) = frame + 0x18u;
	for (;;)
	{
		ebx = esi + 0xCu;
		ecx = stack_1FFFFC;
		eax = MEM32(frame + 0x90u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ebx = esi + 0x18u;
		ecx = stack_1FFFFC;
		eax = MEM32(frame + 0x9Cu);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ebx = MEM32(frame + 0x8Cu);
		ecx = MEM32(frame + 0x94u);
		eax = MEM32(frame + 0x84u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		ebx = MEM32(frame + 0x80u);
		ecx = MEM32(frame + 0x7Cu);
		t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(frame + 0x4Cu) = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		ebx = MEM32(frame + 0x78u);
		ecx = stack_1FFFFC;
		eax = MEM32(frame + 0x88u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		ebx = MEM32(frame + 0x50u);
		ecx = MEM32(frame + 0xA0u);
		eax = MEM32(frame + 0x98u);
		f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		f0 = FLOAT_AT(frame + 0x4Cu);
		t5 = 0.0001f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			edx--;
			esi += 0x94u;
			stack_1FFFFC = esi;
			if ((int32_t)edx > 0)
				continue;
			if (ebp == 0u)
				break;
		}
		else
		{
			eax = frame + 0xCu;
			ebx = eax;
			ecx = frame + 0x30u;
			t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			MEMF(frame + 0x54u) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			f0 = FLOAT_AT(frame + 0x54u);
			t7 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
			if (f0 < t7)
			{
				edx--;
				esi += 0x94u;
				stack_1FFFFC = esi;
				if ((int32_t)edx > 0)
					continue;
				if (ebp == 0u)
					break;
			}
			else
			{
				f0 = FLOAT_AT(frame + 0x54u);
				t8 = FLOAT_AT(frame + 0x4Cu);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
				if (f0 > t8)
				{
					edx--;
					esi += 0x94u;
					stack_1FFFFC = esi;
					if ((int32_t)edx > 0)
						continue;
					if (ebp == 0u)
						break;
				}
				else
				{
					eax = frame + 0x64u;
					ebx = eax;
					ecx = frame + 0x18u;
					t9 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
					MEMF(frame + 0x74u) = (float)x87_round(t9 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
					f0 = FLOAT_AT(frame + 0x74u);
					t10 = 0.0f;
					eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t10, 0u);
					if (f0 < t10)
					{
						edx--;
						esi += 0x94u;
						stack_1FFFFC = esi;
						if ((int32_t)edx > 0)
							continue;
						if (ebp == 0u)
							break;
					}
					else
					{
						f0 = x87_round(FLOAT_AT(frame + 0x74u) + FLOAT_AT(frame + 0x54u));
						t11 = FLOAT_AT(frame + 0x4Cu);
						eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t11, 0u);
						if (f0 > t11)
						{
							edx--;
							esi += 0x94u;
							stack_1FFFFC = esi;
							if ((int32_t)edx > 0)
								continue;
							if (ebp == 0u)
								break;
						}
						else
						{
							eax = frame + 0x24u;
							ebx = eax;
							ecx = frame + 0x18u;
							t12 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
							MEMF(frame + 0x48u) = (float)x87_round(t12 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
							f0 = x87_round(x87_round(1.0 / FLOAT_AT(frame + 0x4Cu)) * FLOAT_AT(frame + 0x48u));
							t13 = 0.0f;
							eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t13, 1u);
							if (!(f0 >= t13))
							{
								edx--;
								esi += 0x94u;
								stack_1FFFFC = esi;
								if ((int32_t)edx > 0)
									continue;
								if (ebp == 0u)
									break;
							}
							else
							{
								t14 = FLOAT_AT(edi + 0x10u);
								eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t14, 1u);
								if (!(f0 <= t14))
								{
									edx--;
									esi += 0x94u;
									stack_1FFFFC = esi;
									if ((int32_t)edx > 0)
										continue;
									if (ebp == 0u)
										break;
								}
								else
								{
									MEMF(edi + 0x10u) = (float)f0;
									ecx = MEM32(esi + 0x24u);
									MEM32(frame + 4u) = MEM32(esi + 0x28u);
									eax = count;
									MEM32(frame) = ecx;
									ecx = MEM32(esi + 0x2Cu);
									MEM32(edi + 0xCu) = eax;
									ebp = 1u;
									MEM32(frame + 8u) = ecx;
									if ((arg6 & 1u) == 0u)
									{
										edx--;
										esi += 0x94u;
										stack_1FFFFC = esi;
										if ((int32_t)edx > 0)
											continue;
										if (ebp == 0u)
											break;
									}
								}
							}
						}
					}
				}
			}
		}
		MEM32(frame + 0x48u) = frame;
		eax = edi + 0x14u;
		ebx = saved_transform;
		ecx = MEM32(frame + 0x48u);
		t15 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		t16 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t17 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t18 = x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t18;
		MEM32(frame + 0x48u) = MEM32(edi + 0x10u);
		MEM32(frame + 0x50u) = ray + 0xCu;
		ebx = MEM32(frame + 0x50u);
		ecx = ray;
		eax = edi + 0x20u;
		t19 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x48u));
		t20 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x48u)) + FLOAT_AT(ecx));
		t21 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x48u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t19 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t20;
		MEMF(eax + 4u) = (float)t21;
		break;
	}
	g_esp = g_esp + 0xA4u;
	return eax;
}

/* Tests a swept sphere against another sphere (sums the two radii at +0xC, dot products, quadratic
   discriminant, sqrt) and on impact writes the contact normal and time into the object's fields at
   +0x2C/+0x40/+0x44/+0x50/+0x54, calling VectorAdd, VectorSubtract, VectorNormalize and VectorScaleAdd;
   the overlapping branch pushes the sphere apart using the vtable flag at +0x90. */
uint32_t SphereSweepAgainstSphere(uint32_t sphere, uint32_t object_handle, uint32_t mover, uint32_t trace)
{
	uint32_t a = 0, arg0 = 0, b = 0, base = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, out = 0, scale = 0, vector = 0, vector_2 = 0;
	uint32_t stack_1FFFF8 = 0, stack_200000 = 0;
	float stack = 0, stack_34 = 0, stack_1FFFF4 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	stack_200000 = sphere;
	ebp = mover;
	edi = sphere;
	stack_34 = (float)x87_round(FLOAT_AT(ebp + 0xCu) + FLOAT_AT(edi + 0xCu));
	ebx = mover;
	ecx = sphere;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	esi = trace;
	edx = esi + 0x10u;
	ebx = edx;
	ecx = frame;
	stack_1FFFF8 = float_to_bits((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_float(stack_1FFFF8);
	t2 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 >= t2)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	f0 = x87_float(stack_1FFFF8);
	stack_1FFFF8 = float_to_bits((float)x87_round(f0 + f0));
	ebx = edx;
	ecx = edx;
	stack_1FFFF4 = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	eax = frame;
	ebx = frame;
	ecx = eax;
	f0 = x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) - x87_round((double)stack_34 * stack_34));
	stack = (float)f0;
	if (!(f0 < 0.0f))
	{
		f0 = stack_1FFFF4;
		t3 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 != t3)
		{
			f0 = x87_round(x87_round(x87_float(stack_1FFFF8) * x87_float(stack_1FFFF8)) - x87_round(x87_round((double)stack_1FFFF4 * stack) * 4.0));
			stack_200000 = float_to_bits((float)f0);
			t4 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
			if (!(f0 >= t4))
			{
				g_esp = g_esp + 0x24u;
				return eax;
			}
			f0 = stack_1FFFF4;
			f0 = x87_round(1.0 / x87_round(f0 + f0));
			f1 = x87_round(sqrt(x87_float(stack_200000)));
			stack_200000 = float_to_bits((float)x87_round(x87_round(f1 - x87_float(stack_1FFFF8)) * f0));
			f0 = x87_round(f0 * x87_round(-x87_float(stack_1FFFF8) - f1));
			if (fabs(f0) > fabs(x87_float(stack_200000)))
				f0 = x87_float(stack_200000);
			stack_1FFFF8 = float_to_bits((float)f0);
			t5 = -1e+06;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
			if (f0 != t5)
			{
				ebx = edx;
				eax = frame + 0xCu;
				f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8));
				t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				eax = frame + 0xCu;
				ebx = eax;
				ecx = frame + 0xCu;
				stack_200000 = float_to_bits((float)x87_round(sqrt((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))))));
				f0 = x87_float(stack_1FFFF8);
				t7 = 0.0f;
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
				if (f0 > t7)
				{
					f0 = x87_float(stack_200000);
					t8 = FLOAT_AT(esi + 0x40u);
					eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
					if (f0 < t8)
					{
						f0 = x87_float(stack_200000);
						t9 = FLOAT_AT(esi + 0x3Cu);
						eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t9, 0u);
						if (!(f0 < t9))
						{
							g_esp = g_esp + 0x24u;
							return eax;
						}
						edx = object_handle;
						b = frame + 0xCu;
						MEM32(esi + 0x40u) = stack_200000;
						a = ebp;
						out = frame + 0x18u;
						MEM32(esi + 0x2Cu) = edx;
						VectorAdd(out, a, b);
						b = edi;
						a = frame + 0x18u;
						out = frame;
						VectorSubtract(out, a, b);
						vector = frame;
						VectorNormalize(vector, &ignored, &ignored64);
						scale = MEM32(edi + 0xCu);
						vector_2 = frame;
						base = edi;
						out = esi + 0x44u;
						eax = VectorScaleAdd(out, base, vector_2, scale);
						MEM32(esi + 0x28u) = 0u;
						MEM32(esi + 0x64u) = 0xFFFFFFFFu;
					}
				}
			}
		}
	}
	else
	{
		ebx = object_handle;
		arg0 = ebx;
		eax = x86_icall(MEM32((ebx >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011C815u, 0x0011C81Cu, 1, arg0);
		if ((MEM8(eax + 0x90u) & 0x20u) == 0u)
		{
			vector = frame;
			VectorNormalize(vector, &ignored, &f0_2);
			MEM32(esi + 0x50u) = 1u;
			MEM32(esi + 0x2Cu) = ebx;
			MEMF(esi + 0x54u) = (float)x87_round(stack_34 - f0_2);
			stack_1FFFF8 = MEM32(edi + 0xCu);
			ebx = frame;
			ecx = stack_200000;
			eax = esi + 0x44u;
			t10 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx));
			t11 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t10;
			MEMF(eax + 4u) = (float)t11;
			MEM32(esi + 0x28u) = 0u;
			MEM32(esi + 0x64u) = 0xFFFFFFFFu;
			g_esp = g_esp + 0x24u;
			return eax;
		}
	}
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Expands the axis-aligned box at edx to contain the box at ecx, comparing components with x87_status. */
uint32_t BoundingBoxUnion(uint32_t eax, uint32_t ecx, uint32_t edx)
{
	uint32_t eax_2 = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	if ((double)LevelBox_min_x(ecx) > (double)LevelBox_max_x(ecx) && (double)LevelBox_min_y(ecx) > (double)LevelBox_max_y(ecx))
	{
		f0 = (double)LevelBox_min_z(ecx);
		t1 = (double)LevelBox_max_z(ecx);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 > t1)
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
		f0 = (double)LevelBox_max_z(ecx);
		t2 = (double)LevelBox_max_z(edx);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 > t2)
			LevelBox_max_z_BITS(edx) = LevelBox_max_z_BITS(ecx);
		return eax;
	}
	LevelBox_min_x_BITS(edx) = LevelBox_min_x_BITS(ecx);
	LevelBox_min_y_BITS(edx) = LevelBox_min_y_BITS(ecx);
	LevelBox_min_z_BITS(edx) = LevelBox_min_z_BITS(ecx);
	LevelBox_max_x_BITS(edx) = LevelBox_max_x_BITS(ecx);
	eax_2 = LevelBox_max_y_BITS(ecx);
	LevelBox_max_y_BITS(edx) = eax_2;
	LevelBox_max_z_BITS(edx) = LevelBox_max_z_BITS(ecx);
	return eax_2;
}

/* Computes the difference of the two objects' positions at offsets 0, 4 and 8, its squared length, and
   returns 1 when that is not greater than the square of the sum of the two objects' radius floats at
   offset 0xC. */
uint32_t SphereOverlapTest(uint32_t sphere_a, uint32_t sphere_b)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	ebx = sphere_a;
	ecx = sphere_b;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame;
	ecx = frame;
	f0 = x87_round(FLOAT_AT(sphere_a + 0xCu) + FLOAT_AT(sphere_b + 0xCu));
	if (!((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) <= x87_round(f0 * f0)))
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
	uint32_t eax = 0, ecx = 0, edx = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	ecx = box;
	f0 = 0.0f;
	if ((double)LevelBox_min_x(ecx) > (double)LevelBox_max_x(ecx) && (double)LevelBox_min_y(ecx) > (double)LevelBox_max_y(ecx) && (double)LevelBox_min_z(ecx) > (double)LevelBox_max_z(ecx))
	{
		eax = 0u;
		return eax;
	}
	edx = sphere;
	if (!((double)Sphere_centre(edx)[0] < (double)LevelBox_min_x(ecx)))
	{
		if ((double)Sphere_centre(edx)[0] > (double)LevelBox_max_x(ecx))
		{
			f0 = x87_round((double)Sphere_centre(edx)[0] - (double)LevelBox_max_x(ecx));
			f0 = x87_round(f0 * f0);
		}
	}
	else
	{
		f0 = x87_round((double)Sphere_centre(edx)[0] - (double)LevelBox_min_x(ecx));
		f0 = x87_round(f0 * f0);
	}
	t1 = (double)Sphere_centre(edx)[1];
	f1 = (double)Sphere_centre(edx)[1];
	if (t1 < (double)LevelBox_min_y(ecx))
	{
		f1 = x87_round(f1 - (double)LevelBox_min_y(ecx));
		f0 = x87_round(f0 + x87_round(f1 * f1));
		t2 = (double)Sphere_centre(edx)[2];
		f1 = (double)Sphere_centre(edx)[2];
		if (!(t2 < (double)LevelBox_min_z(ecx)))
		{
			if (!(f1 > (double)LevelBox_max_z(ecx)))
			{
				f1 = (double)Sphere_radius(edx);
				if (f0 > x87_round(f1 * f1))
				{
					eax = 0u;
					return eax;
				}
				eax = 1u;
				return eax;
			}
			f1 = x87_round((double)Sphere_centre(edx)[2] - (double)LevelBox_max_z(ecx));
		}
		else
			f1 = x87_round(f1 - (double)LevelBox_min_z(ecx));
		f0 = x87_round(f0 + x87_round(f1 * f1));
		f1 = (double)Sphere_radius(edx);
		if (f0 > x87_round(f1 * f1))
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	if (f1 > (double)LevelBox_max_y(ecx))
	{
		f1 = x87_round((double)Sphere_centre(edx)[1] - (double)LevelBox_max_y(ecx));
		f0 = x87_round(f0 + x87_round(f1 * f1));
	}
	t2 = (double)Sphere_centre(edx)[2];
	f1 = (double)Sphere_centre(edx)[2];
	if (!(t2 < (double)LevelBox_min_z(ecx)))
	{
		if (!(f1 > (double)LevelBox_max_z(ecx)))
		{
			f1 = (double)Sphere_radius(edx);
			if (f0 > x87_round(f1 * f1))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f1 = x87_round((double)Sphere_centre(edx)[2] - (double)LevelBox_max_z(ecx));
	}
	else
		f1 = x87_round(f1 - (double)LevelBox_min_z(ecx));
	f0 = x87_round(f0 + x87_round(f1 * f1));
	f1 = (double)Sphere_radius(edx);
	if (f0 > x87_round(f1 * f1))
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
	uint32_t ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	edx = box;
	ecx = vertices;
	ebp = stride;
	esi = count;
	ebx = 0u;
	if ((int32_t)esi >= 4)
	{
		edi = 3u;
		do
		{
			if (FLOAT_AT(ecx) < (double)LevelBox_min_x(edx))
				LevelBox_min_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(edx))
				LevelBox_min_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(edx))
				LevelBox_min_z_BITS(edx) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(edx))
				LevelBox_max_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(edx))
				LevelBox_max_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(edx))
				LevelBox_max_z_BITS(edx) = MEM32(ecx + 8u);
			f0 = FLOAT_AT(ecx + ebp);
			ecx += ebp;
			if (f0 < (double)LevelBox_min_x(edx))
				LevelBox_min_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(edx))
				LevelBox_min_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(edx))
				LevelBox_min_z_BITS(edx) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(edx))
				LevelBox_max_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(edx))
				LevelBox_max_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(edx))
				LevelBox_max_z_BITS(edx) = MEM32(ecx + 8u);
			f0 = FLOAT_AT(ecx + ebp);
			ecx += ebp;
			if (f0 < (double)LevelBox_min_x(edx))
				LevelBox_min_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(edx))
				LevelBox_min_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(edx))
				LevelBox_min_z_BITS(edx) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(edx))
				LevelBox_max_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(edx))
				LevelBox_max_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(edx))
				LevelBox_max_z_BITS(edx) = MEM32(ecx + 8u);
			f0 = FLOAT_AT(ecx + ebp);
			ecx += ebp;
			if (f0 < (double)LevelBox_min_x(edx))
				LevelBox_min_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(edx))
				LevelBox_min_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(edx))
				LevelBox_min_z_BITS(edx) = MEM32(ecx + 8u);
			if (FLOAT_AT(ecx) > (double)LevelBox_max_x(edx))
				LevelBox_max_x_BITS(edx) = MEM32(ecx);
			if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(edx))
				LevelBox_max_y_BITS(edx) = MEM32(ecx + 4u);
			if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(edx))
				LevelBox_max_z_BITS(edx) = MEM32(ecx + 8u);
			edi += 4u;
			ecx += ebp;
			ebx += 4u;
		} while ((int32_t)edi < (int32_t)esi);
	}
	if ((int32_t)esi <= (int32_t)ebx)
		return;
	esi -= ebx;
	do
	{
		if (FLOAT_AT(ecx) < (double)LevelBox_min_x(edx))
			LevelBox_min_x_BITS(edx) = MEM32(ecx);
		if (FLOAT_AT(ecx + 4u) < (double)LevelBox_min_y(edx))
			LevelBox_min_y_BITS(edx) = MEM32(ecx + 4u);
		if (FLOAT_AT(ecx + 8u) < (double)LevelBox_min_z(edx))
			LevelBox_min_z_BITS(edx) = MEM32(ecx + 8u);
		if (FLOAT_AT(ecx) > (double)LevelBox_max_x(edx))
			LevelBox_max_x_BITS(edx) = MEM32(ecx);
		if (FLOAT_AT(ecx + 4u) > (double)LevelBox_max_y(edx))
			LevelBox_max_y_BITS(edx) = MEM32(ecx + 4u);
		if (FLOAT_AT(ecx + 8u) > (double)LevelBox_max_z(edx))
			LevelBox_max_z_BITS(edx) = MEM32(ecx + 8u);
		ecx += ebp;
		t1 = esi;
		esi = t1 - 1u;
	} while (t1 != 1u);
}

/* Writes into arg2/arg3 the two opposite corners of the box at arg0 chosen per axis by the sign of the
   direction vector at arg1, putting the box minimum first where the direction component is non-negative. */
void BoxGetCornersByDirection(uint32_t box, uint32_t direction, uint32_t corner_a, uint32_t corner_b, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	edx = corner_a;
	ecx = box;
	esi = corner_b;
	edi = direction;
	if (!((double)Vector3_x(edi) >= 0.0f))
	{
		Vector3_x_BITS(edx) = LevelBox_max_x_BITS(ecx);
		eax = LevelBox_min_x_BITS(ecx);
	}
	else
	{
		Vector3_x_BITS(edx) = LevelBox_min_x_BITS(ecx);
		eax = LevelBox_max_x_BITS(ecx);
	}
	Vector3_x_BITS(esi) = eax;
	if (!((double)Vector3_y(edi) >= 0.0f))
	{
		Vector3_y_BITS(edx) = LevelBox_max_y_BITS(ecx);
		eax = LevelBox_min_y_BITS(ecx);
	}
	else
	{
		Vector3_y_BITS(edx) = LevelBox_min_y_BITS(ecx);
		eax = LevelBox_max_y_BITS(ecx);
	}
	Vector3_y_BITS(esi) = eax;
	if (!((double)Vector3_z(edi) >= 0.0f))
	{
		eax = LevelBox_max_z_BITS(ecx);
		Vector3_z_BITS(edx) = eax;
		Vector3_z_BITS(esi) = LevelBox_min_z_BITS(ecx);
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	eax = LevelBox_min_z_BITS(ecx);
	Vector3_z_BITS(edx) = eax;
	Vector3_z_BITS(esi) = LevelBox_max_z_BITS(ecx);
	*p_eax = eax;
	*p_edx = edx;
}

/* For each axis writes to arg3 the box-at-arg0 minimum expanded by the float arg2, clamped so it is no
   less than the value at arg1 and no greater than the box maximum shrunk by arg2. */
void BoxClampPointToInsetBox(uint32_t box, uint32_t point, uint32_t inset, uint32_t result)
{
	uint32_t ecx = 0, edx = 0, esi = 0;
	float stack = 0;
	double f0 = 0;

	edx = box;
	f0 = x87_round(x87_float(inset) + (double)LevelBox_min_x(edx));
	ecx = point;
	stack = (float)x87_round((double)LevelBox_max_x(edx) - x87_float(inset));
	if (!(f0 > (double)Vector3_x(ecx)))
	{
		if (!((double)Vector3_x(ecx) > stack))
			f0 = (double)Vector3_x(ecx);
		else
			f0 = stack;
	}
	esi = result;
	Vector3_x(esi) = (float)f0;
	f0 = x87_round(x87_float(inset) + (double)LevelBox_min_y(edx));
	stack = (float)x87_round((double)LevelBox_max_y(edx) - x87_float(inset));
	if (!(f0 > (double)Vector3_y(ecx)))
	{
		if (!((double)Vector3_y(ecx) > stack))
			f0 = (double)Vector3_y(ecx);
		else
			f0 = stack;
	}
	Vector3_y(esi) = (float)f0;
	f0 = x87_round(x87_float(inset) + (double)LevelBox_min_z(edx));
	stack = (float)x87_round((double)LevelBox_max_z(edx) - x87_float(inset));
	if (f0 > (double)Vector3_z(ecx))
	{
		Vector3_z(esi) = (float)f0;
		return;
	}
	if (!((double)Vector3_z(ecx) > stack))
	{
		Vector3_z_BITS(esi) = Vector3_z_BITS(ecx);
		return;
	}
	Vector3_z_BITS(esi) = float_to_bits(stack);
}

/* Transforms the box at arg1 by passing its minimum and maximum points (arg1 and arg1+0xC) through
   FileReadTriples, returning the last transformed result. */
uint32_t FileReadBox(uint32_t file, uint32_t box)
{
	uint32_t buffer = 0, count = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = box;
	edi = file;
	count = 1u;
	buffer = esi;
	file = edi;
	FileReadTriples(file, buffer, count, &ignored, &ignored_2);
	count = 1u;
	buffer = esi + 0xCu;
	file = edi;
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
	uint32_t box_2 = 0, centre = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack = 0, saved_box = 0, saved_ray = 0;
	float stack_2C = 0, stack_30 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	saved_ray = ray;
	saved_box = box;
	ecx = box;
	centre = frame + 0xCu;
	box_2 = ecx;
	x86_call(vcBoxCenter_entry, 0x0012A514u, 2, box_2, centre);
	ecx = g_ecx;
	ebx = frame + 0xCu;
	ecx = saved_box;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame + 0xCu;
	ecx = saved_ray;
	eax = frame + 0x18u;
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
		f1 = FLOAT_AT(frame + 0x18u + ecx);
		f2 = FLOAT_AT(edx);
		if (!(fabs(f2) > 0.0001f))
		{
			if (x87_round(-f1 - FLOAT_AT(frame + ecx)) > 0.0f)
			{
				eax = 0u;
				g_esp = g_esp + 0x24u;
				return eax;
			}
			eax_2 = (uint16_t)x87_status(x87_round(FLOAT_AT(frame + ecx) - f1), 0.0f, 1u);
		}
		else
		{
			f2 = x87_round(1.0 / f2);
			stack_30 = (float)x87_round(x87_round(f1 + FLOAT_AT(frame + ecx)) * f2);
			t3 = f2;
			stack_2C = (float)x87_round(x87_round(f1 - FLOAT_AT(frame + ecx)) * t3);
			if (!(stack_30 > stack_2C))
			{
				if (stack_30 < stack_2C)
				{
					if (stack_30 > f0)
						f0 = stack_30;
					if (stack_2C < x87_float(stack))
					{
						eax = float_to_bits(stack_2C);
						stack = eax;
					}
				}
			}
			else
			{
				if (stack_2C > f0)
					f0 = stack_2C;
				if (stack_30 < x87_float(stack))
				{
					eax = float_to_bits(stack_30);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, vector = 0;
	uint32_t stack = 0, stack_1FFFF0 = 0;
	float stack_18 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	ebp = inside;
	MEM32(ebp) = 0u;
	ebx = sphere;
	ecx = ray;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	edi = ray;
	esi = edi + 0xCu;
	ebx = frame;
	ecx = esi;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_1FFFF0 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	ebx = frame;
	ecx = frame;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	ecx = sphere;
	f0 = FLOAT_AT(ecx + 0xCu);
	stack_18 = (float)x87_round(f0 * f0);
	if (x87_float(stack_1FFFF0) < 0.0f && x87_float(stack) > stack_18)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	f0 = x87_round(x87_float(stack) - x87_round(x87_float(stack_1FFFF0) * x87_float(stack_1FFFF0)));
	if (f0 > stack_18)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	edx = hit;
	f0 = x87_round(sqrt(x87_round(stack_18 - f0)));
	t4 = x87_float(stack);
	f1 = x87_float(stack_1FFFF0);
	if (!(t4 > stack_18))
		f1 = x87_round(f1 + f0);
	else
		f1 = x87_round(f1 - f0);
	MEMF(edx) = (float)f1;
	if (FLOAT_AT(edx) > FLOAT_AT(edi + 0x18u))
	{
		if (x87_float(stack) < stack_18)
			MEM32(ebp) = 1u;
		eax = 0u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	stack = esi;
	esi = edx + 4u;
	stack_1FFFF0 = MEM32(edx);
	ebx = stack;
	ecx = ray;
	eax = esi;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF0));
	t6 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF0)) + FLOAT_AT(ecx));
	t7 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF0)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t5 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t6;
	MEMF(eax + 4u) = (float)t7;
	if ((flags & 1u) != 0u)
	{
		edx += 0x10u;
		ebx = esi;
		ecx = sphere;
		eax = edx;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t8 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t8;
		vector = edx;
		VectorNormalize(vector, &ignored, &ignored64);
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
	uint32_t box_2 = 0, centre = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack_2C = 0, stack_30 = 0, saved_box = 0, saved_ray = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	saved_ray = ray;
	saved_box = box;
	ecx = box;
	centre = frame + 0xCu;
	box_2 = ecx;
	x86_call(vcBoxCenter_entry, 0x0012ADE5u, 2, box_2, centre);
	ecx = g_ecx;
	ebx = frame + 0xCu;
	ecx = saved_box;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame + 0xCu;
	ecx = saved_ray;
	eax = frame + 0x18u;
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
		f0 = FLOAT_AT(frame + 0x18u + ecx);
		f1 = FLOAT_AT(edx);
		if (!(fabs(f1) > 0.0001f))
		{
			if (x87_round(-f0 - FLOAT_AT(frame + ecx)) > 0.0f)
			{
				g_esp = g_esp + 0x24u;
				return;
			}
			eax_2 = (uint16_t)x87_status(x87_round(FLOAT_AT(frame + ecx) - f0), 0.0f, 0u);
		}
		else
		{
			f1 = x87_round(1.0 / f1);
			stack = (float)x87_round(x87_round(f0 + FLOAT_AT(frame + ecx)) * f1);
			t3 = f1;
			f0 = x87_round(t3 * x87_round(f0 - FLOAT_AT(frame + ecx)));
			if (!(stack > f0))
			{
				if (stack > x87_float(stack_30))
					stack_30 = float_to_bits(stack);
				if (f0 < x87_float(stack_2C))
					stack_2C = float_to_bits((float)f0);
			}
			else
			{
				if (f0 > x87_float(stack_30))
					stack_30 = float_to_bits((float)f0);
				if (stack < x87_float(stack_2C))
					stack_2C = float_to_bits(stack);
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
	ebx = edi;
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
	uint32_t a = 0, b = 0, base = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, out = 0, scale = 0, vector = 0;
	float stack = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	edx = other_sphere;
	if (FLOAT_AT(edx + 0xCu) < 0.0f)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	esi = sphere;
	if (!(FLOAT_AT(esi + 0xCu) < 0.0f))
	{
		ebx = sphere;
		ecx = other_sphere;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		if (x87_round(stack + FLOAT_AT(edx + 0xCu)) <= FLOAT_AT(esi + 0xCu))
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		if (!(x87_round(stack + FLOAT_AT(esi + 0xCu)) <= FLOAT_AT(edx + 0xCu)))
		{
			stack_1FFFFC = (float)x87_round(x87_round(x87_round(stack + FLOAT_AT(esi + 0xCu)) + FLOAT_AT(edx + 0xCu)) * 0.5);
			if (!(stack < 0.0001f) || !(stack > -0.0001f))
			{
				b = esi;
				a = edx;
				out = frame;
				stack = (float)x87_round(x87_round(stack_1FFFFC - FLOAT_AT(esi + 0xCu)) / stack);
				VectorSubtract(out, a, b);
				scale = float_to_bits(stack);
				vector = frame;
				base = esi;
				out = esi;
				VectorScaleAdd(out, base, vector, scale);
			}
			MEM32(esi + 0xCu) = float_to_bits(stack_1FFFFC);
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	MEM32(esi) = MEM32(edx);
	MEM32(esi + 4u) = MEM32(edx + 4u);
	MEM32(esi + 8u) = MEM32(edx + 8u);
	MEM32(esi + 0xCu) = MEM32(edx + 0xCu);
	g_esp = g_esp + 0xCu;
}

/* Compares two spheres from their center floats at offsets 0/4/8 and radius at offset 0xC, returning 0
   when the squared center distance exceeds the squared sum of the radii, 2 when one sphere contains the
   other, and 1 when they overlap. */
uint32_t SphereIntersectClassify(uint32_t sphere_a, uint32_t sphere_b)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	ebx = sphere_a;
	ecx = sphere_b;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame;
	ecx = frame;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	edx = sphere_b;
	ecx = sphere_a;
	f0 = x87_round(FLOAT_AT(edx + 0xCu) + FLOAT_AT(ecx + 0xCu));
	if (stack > x87_round(f0 * f0))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	f0 = x87_round(FLOAT_AT(ecx + 0xCu) - FLOAT_AT(edx + 0xCu));
	if (!(f0 >= 0.0f) || !(stack <= x87_round(f0 * f0)))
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t stack = 0;
	uint32_t t2 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	ecx = box;
	if (!(FLOAT_AT(ecx) > FLOAT_AT(ecx + 0xCu)) || !(FLOAT_AT(ecx + 4u) > FLOAT_AT(ecx + 0x10u)) || !(FLOAT_AT(ecx + 8u) > FLOAT_AT(ecx + 0x14u)))
	{
		eax = frame + 0xCu;
		BoxGetCorners(eax, ecx);
		esi = result;
		MEM32(esi) = 0x7F7FFFFFu;
		MEM32(esi + 4u) = 0x7F7FFFFFu;
		MEM32(esi + 8u) = 0x7F7FFFFFu;
		MEM32(esi + 0xCu) = 0xFF7FFFFFu;
		MEM32(esi + 0x10u) = 0xFF7FFFFFu;
		MEM32(esi + 0x14u) = 0xFF7FFFFFu;
		stack = frame;
		edi = frame + 0xCu;
		ebp = 8u;
		do
		{
			eax = stack;
			ebx = rotation;
			ecx = edi;
			edx = position;
			f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
			t1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
			MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			if (FLOAT_AT(frame) < FLOAT_AT(esi))
			{
				ecx = MEM32(frame);
				MEM32(esi) = ecx;
			}
			if (FLOAT_AT(frame + 4u) < FLOAT_AT(esi + 4u))
				MEM32(esi + 4u) = MEM32(frame + 4u);
			if (FLOAT_AT(frame + 8u) < FLOAT_AT(esi + 8u))
				MEM32(esi + 8u) = MEM32(frame + 8u);
			if (FLOAT_AT(frame) > FLOAT_AT(esi + 0xCu))
			{
				ecx = MEM32(frame);
				MEM32(esi + 0xCu) = ecx;
			}
			if (FLOAT_AT(frame + 4u) > FLOAT_AT(esi + 0x10u))
				MEM32(esi + 0x10u) = MEM32(frame + 4u);
			if (FLOAT_AT(frame + 8u) > FLOAT_AT(esi + 0x14u))
				MEM32(esi + 0x14u) = MEM32(frame + 8u);
			t2 = ebp;
			ebp = t2 - 1u;
			edi += 0xCu;
		} while (t2 != 1u);
		g_esp = g_esp + 0x6Cu;
		return ecx;
	}
	eax = result;
	MEM32(eax) = 0x7F7FFFFFu;
	MEM32(eax + 4u) = 0x7F7FFFFFu;
	MEM32(eax + 8u) = 0x7F7FFFFFu;
	ecx = 0xFF7FFFFFu;
	MEM32(eax + 0xCu) = 0xFF7FFFFFu;
	MEM32(eax + 0x10u) = 0xFF7FFFFFu;
	MEM32(eax + 0x14u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0x6Cu;
	return ecx;
}

/* When the input box has min greater than max on every axis it fills the output with +/-FLT_MAX,
   otherwise it calls BoxGetCorners to get the box corners, subtracts the point and multiplies each
   corner by the matrix to bring them into local space and writes the min/max of the results to the
   output box. */
uint32_t BoundingBoxTransformToLocal(uint32_t result, uint32_t box, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0;
	uint32_t t7 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	ecx = box;
	if (!(FLOAT_AT(ecx) > FLOAT_AT(ecx + 0xCu)) || !(FLOAT_AT(ecx + 4u) > FLOAT_AT(ecx + 0x10u)) || !(FLOAT_AT(ecx + 8u) > FLOAT_AT(ecx + 0x14u)))
	{
		eax = frame + 0x28u;
		BoxGetCorners(eax, ecx);
		edx = result;
		MEM32(edx) = 0x7F7FFFFFu;
		MEM32(edx + 4u) = 0x7F7FFFFFu;
		MEM32(edx + 8u) = 0x7F7FFFFFu;
		MEM32(edx + 0xCu) = 0xFF7FFFFFu;
		MEM32(edx + 0x10u) = 0xFF7FFFFFu;
		MEM32(edx + 0x14u) = 0xFF7FFFFFu;
		MEM32(frame + 0x24u) = frame + 0x18u;
		MEM32(frame + 0x14u) = frame + 0x18u;
		MEM32(frame + 0xCu) = frame;
		esi = frame + 0x28u;
		edi = 8u;
		do
		{
			MEM32(frame + 0x10u) = esi;
			ebx = MEM32(frame + 0x10u);
			ecx = position;
			eax = MEM32(frame + 0x24u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			eax = MEM32(frame + 0xCu);
			ebx = rotation;
			ecx = MEM32(frame + 0x14u);
			t2 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
			t3 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
			f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
			t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
			t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			if (FLOAT_AT(frame) < FLOAT_AT(edx))
				MEM32(edx) = MEM32(frame);
			if (FLOAT_AT(frame + 4u) < FLOAT_AT(edx + 4u))
			{
				eax = MEM32(frame + 4u);
				MEM32(edx + 4u) = eax;
			}
			if (FLOAT_AT(frame + 8u) < FLOAT_AT(edx + 8u))
				MEM32(edx + 8u) = MEM32(frame + 8u);
			if (FLOAT_AT(frame) > FLOAT_AT(edx + 0xCu))
			{
				eax = MEM32(frame);
				MEM32(edx + 0xCu) = eax;
			}
			if (FLOAT_AT(frame + 4u) > FLOAT_AT(edx + 0x10u))
				MEM32(edx + 0x10u) = MEM32(frame + 4u);
			f0 = FLOAT_AT(frame + 8u);
			t6 = FLOAT_AT(edx + 0x14u);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
			if (f0 > t6)
			{
				eax = MEM32(frame + 8u);
				MEM32(edx + 0x14u) = eax;
			}
			t7 = edi;
			edi = t7 - 1u;
			esi += 0xCu;
		} while (t7 != 1u);
		g_esp = g_esp + 0x88u;
		return eax;
	}
	eax = result;
	MEM32(eax) = 0x7F7FFFFFu;
	MEM32(eax + 4u) = 0x7F7FFFFFu;
	MEM32(eax + 8u) = 0x7F7FFFFFu;
	MEM32(eax + 0xCu) = 0xFF7FFFFFu;
	MEM32(eax + 0x10u) = 0xFF7FFFFFu;
	MEM32(eax + 0x14u) = 0xFF7FFFFFu;
	g_esp = g_esp + 0x88u;
	return eax;
}

/* Intersects the line through arg2 and arg3 with the plane arg1 (normal in the first three floats,
   distance in the fourth), writing the intersection point into arg0 and returning 0 when the line is
   parallel to the plane and 1 otherwise. */
uint32_t LinePlaneIntersect(uint32_t intersection, uint32_t plane, uint32_t start, uint32_t end)
{
	uint32_t eax = 0, ebx = 0, ecx = 0;
	float stack = 0, stack_8 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	ebx = plane;
	ecx = start;
	stack_8 = (float)x87_round(x87_round((double)Plane_normal(ebx)[2] * (double)Vector3_z(ecx)) + x87_round(x87_round((double)Plane_normal(ebx)[1] * (double)Vector3_y(ecx)) + x87_round((double)Plane_normal(ebx)[0] * (double)Vector3_x(ecx))));
	ebx = plane;
	ecx = end;
	f0 = x87_round((double)(float)x87_round(x87_round((double)Plane_normal(ebx)[2] * (double)Vector3_z(ecx)) + x87_round(x87_round((double)Plane_normal(ebx)[1] * (double)Vector3_y(ecx)) + x87_round((double)Plane_normal(ebx)[0] * (double)Vector3_x(ecx)))) - stack_8);
	if (f0 == 0.0f)
	{
		eax = 0u;
		return eax;
	}
	stack = (float)x87_round(x87_round((double)Plane_distance(plane) - stack_8) / f0);
	ebx = end;
	ecx = start;
	eax = intersection;
	f1 = x87_round((double)Vector3_y(ebx) - (double)Vector3_y(ecx));
	t1 = x87_round((double)Vector3_z(ebx) - (double)Vector3_z(ecx));
	Vector3_x(eax) = (float)x87_round((double)Vector3_x(ebx) - (double)Vector3_x(ecx));
	Vector3_y(eax) = (float)f1;
	Vector3_z(eax) = (float)t1;
	ebx = intersection;
	eax = intersection;
	f1 = x87_round((double)Vector3_y(ebx) * stack);
	t2 = x87_round((double)Vector3_z(ebx) * stack);
	Vector3_x(eax) = (float)x87_round((double)Vector3_x(ebx) * stack);
	Vector3_y(eax) = (float)f1;
	Vector3_z(eax) = (float)t2;
	ebx = intersection;
	ecx = start;
	eax = intersection;
	f1 = x87_round((double)Vector3_y(ebx) + (double)Vector3_y(ecx));
	t3 = x87_round((double)Vector3_z(ebx) + (double)Vector3_z(ecx));
	Vector3_x(eax) = (float)x87_round((double)Vector3_x(ebx) + (double)Vector3_x(ecx));
	Vector3_y(eax) = (float)f1;
	Vector3_z(eax) = (float)t3;
	eax = 1u;
	return eax;
}

/* For each of six 16-byte plane equations it transforms the normal with Matrix3x3MultiplyVector and sets
   the new distance to the dot product of the transformed normal with arg3 plus the source plane's
   distance. */
void PlaneSetTransform(uint32_t new_planes, uint32_t planes, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, matrix = 0, out = 0, vector = 0;
	uint32_t stack = 0;
	float stack_1FFFFC = 0;
	double f0 = 0;

	stack = new_planes;
	ebp = rotation;
	esi = planes;
	edi = new_planes;
	vector = esi;
	matrix = ebp;
	out = edi;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	ecx = position;
	stack_1FFFFC = (float)x87_round(x87_round((double)Plane_normal(ebx)[2] * (double)Vector3_z(ecx)) + x87_round(x87_round((double)Plane_normal(ebx)[1] * (double)Vector3_y(ecx)) + x87_round((double)Plane_normal(ebx)[0] * (double)Vector3_x(ecx))));
	vector = esi + 0x10u;
	ecx = edi + 0x10u;
	matrix = ebp;
	Plane_distance(edi) = (float)x87_round(stack_1FFFFC + FLOAT_AT(esi + 0xCu));
	out = ecx;
	stack = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	ecx = position;
	stack_1FFFFC = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx))));
	eax = stack;
	ecx = edi + 0x20u;
	stack = ecx;
	MEMF(eax + 0xCu) = (float)x87_round(stack_1FFFFC + FLOAT_AT(esi + 0x1Cu));
	vector = esi + 0x20u;
	matrix = ebp;
	out = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	ecx = position;
	vector = esi + 0x30u;
	MEMF(stack + 0xCu) = (float)x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))) + FLOAT_AT(esi + 0x2Cu));
	ecx = edi + 0x30u;
	matrix = ebp;
	out = ecx;
	stack = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	ecx = position;
	stack_1FFFFC = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx))));
	vector = esi + 0x40u;
	ecx = edi + 0x40u;
	MEMF(stack + 0xCu) = (float)x87_round(stack_1FFFFC + FLOAT_AT(esi + 0x3Cu));
	matrix = ebp;
	out = ecx;
	stack = ecx;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = stack;
	ecx = position;
	f0 = x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))) + FLOAT_AT(esi + 0x4Cu));
	esi += 0x50u;
	vector = esi;
	MEMF(stack + 0xCu) = (float)f0;
	matrix = ebp;
	edi += 0x50u;
	out = edi;
	Matrix3x3MultiplyVector(out, matrix, vector);
	ebx = edi;
	ecx = position;
	MEMF(edi + 0xCu) = (float)x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))) + FLOAT_AT(esi + 0xCu));
}

/* For each of six plane equations it subtracts the dot product of the source normal with arg3 from the
   source distance and transforms the normal with Matrix3x3MultiplyVectorTransposed, returning the last
   multiply's first output. */
uint32_t PlaneSetTransformInverse(uint32_t new_planes, uint32_t planes, uint32_t rotation, uint32_t position)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, matrix = 0, out = 0, vector = 0;

	ebx = planes;
	ecx = position;
	esi = planes;
	ebp = rotation;
	edi = new_planes;
	vector = esi;
	matrix = ebp;
	out = edi;
	MEMF(edi + 0xCu) = (float)x87_round(FLOAT_AT(esi + 0xCu) - (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x10u;
	edx = edi + 0x10u;
	ebx = eax;
	ecx = position;
	vector = eax;
	matrix = ebp;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x20u;
	edx = edi + 0x20u;
	ebx = eax;
	ecx = position;
	vector = eax;
	matrix = ebp;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x30u;
	edx = edi + 0x30u;
	ebx = eax;
	ecx = position;
	vector = eax;
	matrix = ebp;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x40u;
	edx = edi + 0x40u;
	ebx = eax;
	ecx = position;
	vector = eax;
	matrix = ebp;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
	Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
	eax = esi + 0x50u;
	edx = edi + 0x50u;
	ebx = eax;
	ecx = position;
	vector = eax;
	matrix = ebp;
	out = edx;
	MEMF(edx + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xCu) - (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(ecx)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(ecx)))));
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	float stack_1FFFF8 = 0;
	double f0 = 0, t1 = 0;

	ebp = skip_mask;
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
			ebx = edi;
			ecx = sphere;
			t1 = x87_round(FLOAT_AT(ebx + 8u) * (double)Sphere_centre(ecx)[2]);
			stack_1FFFF8 = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Sphere_centre(ecx)[1]) + x87_round(FLOAT_AT(ebx) * (double)Sphere_centre(ecx)[0])));
			f0 = FLOAT_AT(edi + 0xCu);
			ecx = sphere;
			if (x87_round(stack_1FFFF8 + (double)Sphere_radius(ecx)) < f0)
				break;
			if (x87_round(stack_1FFFF8 - (double)Sphere_radius(ecx)) >= f0)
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
	uint32_t box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack_1FFFF8 = 0, saved_box = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	saved_box = box;
	stack_1FFFF8 = skip_mask;
	esi = planes;
	ebp = esi + 0x60u;
	edi = 1u;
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
			corner_b = frame + 0xCu;
			corner_a = frame;
			direction = esi;
			box_2 = saved_box;
			BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &ignored_2);
			ebx = esi;
			ecx = frame;
			if (!((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) >= FLOAT_AT(esi + 0xCu)))
			{
				ebx = esi;
				ecx = frame + 0xCu;
				if ((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) < FLOAT_AT(esi + 0xCu))
					break;
			}
			else
				stack_1FFFF8 = stack_1FFFF8 | edi;
		}
		edi = edi << 1;
		esi += 0x10u;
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
	uint32_t box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0;
	uint32_t stack = 0, saved_box = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	saved_box = box;
	esi = planes;
	edi = esi + 0x60u;
	ebp = 0u;
	if (esi == edi)
	{
		zero = ebp == 0u;
		*p_eax = zero + 1u;
		g_esp = g_esp + 0x18u;
		return;
	}
	stack = frame;
	for (;;)
	{
		corner_b = frame + 0xCu;
		corner_a = frame;
		direction = esi;
		box_2 = saved_box;
		BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, p_edx);
		ebx = esi;
		ecx = stack;
		if ((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) < FLOAT_AT(esi + 0xCu))
		{
			ebx = esi;
			ecx = frame + 0xCu;
			if ((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) < FLOAT_AT(esi + 0xCu))
				break;
			ebp = 1u;
		}
		esi += 0x10u;
		if (esi == edi)
		{
			zero = ebp == 0u;
			*p_eax = zero + 1u;
			g_esp = g_esp + 0x18u;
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
	double f0 = 0, t1 = 0;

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
	f0 = (double)Vector3_z(ecx);
	t1 = (double)LevelBox_max_z(edx);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 > t1)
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
	g_eax = RayIntersectTriangleListNearest(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7));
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
