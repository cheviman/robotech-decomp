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
	uint32_t frame = 0, ignored = 0, matrix3x3 = 0, matrix3x3_2 = 0, offset_ptr = 0, offset_ptr_2 = 0, out_vector = 0, ray_2 = 0, ray_3 = 0, ray_4 = 0, ray_5 = 0, vector3 = 0;
	double f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	ray_2 = ray;
	ray_3 = local_ray;
	ray_4 = ray;
	vector3 = position;
	offset_ptr_2 = frame;
	y = x87_round((double)Ray_origin(ray_4)[1] - (double)Vector3_y(vector3));
	t1 = x87_round((double)Ray_origin(ray_4)[2] - (double)Vector3_z(vector3));
	Vector3_x(offset_ptr_2) = (float)x87_round((double)Ray_origin(ray_4)[0] - (double)Vector3_x(vector3));
	Vector3_y(offset_ptr_2) = (float)y;
	Vector3_z(offset_ptr_2) = (float)t1;
	ray_5 = local_ray;
	matrix3x3 = transform;
	offset_ptr = frame;
	t2 = x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Vector3_z(offset_ptr));
	t3 = x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Vector3_z(offset_ptr));
	f1 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Vector3_y(offset_ptr)) + x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Vector3_x(offset_ptr))));
	t4 = x87_round((double)Matrix3x3_zz(matrix3x3) * (double)Vector3_z(offset_ptr));
	t5 = x87_round(t4 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3) * (double)Vector3_y(offset_ptr)) + x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Vector3_x(offset_ptr))));
	Ray_origin(ray_5)[0] = (float)x87_round(t2 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Vector3_y(offset_ptr)) + x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Vector3_x(offset_ptr))));
	Ray_origin(ray_5)[1] = (float)f1;
	Ray_origin(ray_5)[2] = (float)t5;
	matrix3x3_2 = transform;
	Matrix3x3MultiplyVectorTransposed(ray_3 + 0xCu, matrix3x3_2, ray_2 + 0xCu, &out_vector, &ignored);
	Ray_length(ray_3) = Ray_length(ray_2);
	g_esp = g_esp + 0xCu;
	return out_vector;
}

/* Transforms the difference of arg0 and arg1 by the matrix edx with Matrix3x3MultiplyVectorTransposed
   into esi, and copies edi's +0xC field into esi+0xC, or -1.0f when that field is negative. */
void CollisionTransformSegmentToLocalSpace(uint32_t transform, uint32_t local_segment, uint32_t segment, uint32_t position)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, offset_ptr = 0, sphere = 0, sphere_2 = 0, vector3 = 0;
	double y = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	sphere = segment;
	if ((double)Sphere_radius(sphere) < 0.0f)
	{
		Sphere_radius(local_segment) = -1.0;
		g_esp = g_esp + 0xCu;
		return;
	}
	sphere_2 = segment;
	vector3 = position;
	offset_ptr = frame;
	y = x87_round((double)Sphere_centre(sphere_2)[1] - (double)Vector3_y(vector3));
	t1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)Vector3_z(vector3));
	Vector3_x(offset_ptr) = (float)x87_round((double)Sphere_centre(sphere_2)[0] - (double)Vector3_x(vector3));
	Vector3_y(offset_ptr) = (float)y;
	Vector3_z(offset_ptr) = (float)t1;
	Matrix3x3MultiplyVectorTransposed(local_segment, transform, frame, &ignored, &ignored_2);
	Sphere_radius(local_segment) = Sphere_radius(sphere);
	g_esp = g_esp + 0xCu;
}

/* Computes the ray/plane intersection parameter from the origin, direction and plane-point vectors
   against a plane normal, returning -1.0 when the direction is parallel to the plane. */
double RayPlaneIntersect(uint32_t origin, uint32_t direction, uint32_t plane_point, uint32_t normal)
{
	uint32_t vector3 = 0, vector3_2 = 0;
	float stack = 0, stack_8 = 0, stack_C = 0;
	double ray_distance = 0, t1 = 0, t2 = 0, t3 = 0;

	vector3 = normal;
	vector3_2 = plane_point;
	t1 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack_8 = (float)x87_round(t1 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2))));
	vector3 = normal;
	vector3_2 = origin;
	t2 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack = (float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2))));
	vector3 = normal;
	vector3_2 = direction;
	t3 = x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2));
	stack_C = (float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2))));
	if (stack_C != 0.0f)
	{
		ray_distance = -x87_round(x87_round((double)-stack_8 + stack) / stack_C);
		return ray_distance;
	}
	ray_distance = -1.0;
	return ray_distance;
}

/* Hands back how far along a ray it first meets a sphere: the origin at arg0, the unit direction at arg1
   and the sphere at arg2 (centre at +0, radius at +0xC). It is the dot of the centre minus the origin
   with the direction, minus the square root of the radius squared minus how far the centre is from the
   ray; -1.0 when the ray misses it. SphereSweepAgainstBox and SphereSweepAgainstTriangles use it. */
double RaySphereIntersect(uint32_t origin, uint32_t direction, uint32_t sphere)
{
	uint32_t frame = 0, offset_ptr = 0, offset_ptr_2 = 0, sphere_2 = 0, vector3 = 0;
	float stack = 0, stack_18 = 0;
	double ray_distance = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	sphere_2 = sphere;
	vector3 = origin;
	offset_ptr_2 = frame;
	y = x87_round((double)Sphere_centre(sphere_2)[1] - (double)Vector3_y(vector3));
	t1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)Vector3_z(vector3));
	Vector3_x(offset_ptr_2) = (float)x87_round((double)Sphere_centre(sphere_2)[0] - (double)Vector3_x(vector3));
	Vector3_y(offset_ptr_2) = (float)y;
	Vector3_z(offset_ptr_2) = (float)t1;
	offset_ptr = frame;
	t2 = x87_round((double)Vector3_z(offset_ptr) * (double)Vector3_z(offset_ptr));
	stack = (float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round((double)Vector3_y(offset_ptr) * (double)Vector3_y(offset_ptr)) + x87_round((double)Vector3_x(offset_ptr) * (double)Vector3_x(offset_ptr))))));
	offset_ptr = frame;
	vector3 = direction;
	t3 = x87_round((double)Vector3_z(offset_ptr) * (double)Vector3_z(vector3));
	stack_18 = (float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(offset_ptr) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(offset_ptr) * (double)Vector3_x(vector3))));
	ray_distance = (double)Sphere_radius(sphere);
	ray_distance = x87_round(x87_round(ray_distance * ray_distance) - x87_round(x87_round((double)stack * stack) - x87_round((double)stack_18 * stack_18)));
	if (!(ray_distance < 0.0f))
	{
		ray_distance = x87_round(stack_18 - x87_round(sqrt(ray_distance)));
		g_esp = g_esp + 0xCu;
		return ray_distance;
	}
	ray_distance = -1.0;
	g_esp = g_esp + 0xCu;
	return ray_distance;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[2];
	uint32_t origin_x;
	uint32_t point_y;
	uint32_t origin_z;
	uint32_t at_14[2];
	uint32_t vector3;
	uint32_t at_20[2];
	uint32_t at_28[3];
	float vector3_x;
	float vector3_y;
	float vector3_z;
	uint32_t at_40;
	uint32_t point_y_2;
	uint32_t point_z;
	uint32_t at_4C;
	uint32_t sphere_centre[3];
	float sphere_radius;
	float direction_x;
	float direction_y;
	float direction_z;
	uint32_t at_6C[2];
	union { uint32_t u; float f; } at_74;
	uint32_t at_78;
	union { uint32_t u; float f; } at_7C;
} SphereSweepAgainstBox_Locals;

/* Traces a sphere along a direction against the collision triangle table at 0x1BA2D0, using
   CollisionTransformSegmentToLocalSpace to build the query and VectorClampToBounds, RaySphereIntersect
   and Vector3DotProduct to test each candidate, and writes the earliest hit distance, hit object,
   position and normal into the result at arg5. */
uint32_t SphereSweepAgainstBox(uint32_t box, uint32_t transform, uint32_t position, uint32_t handle, uint32_t segment, uint32_t trace)
{
	SphereSweepAgainstBox_Locals *local = NULL;
	bool L_11B3D8 = false;
	uint32_t axis_a = 0, axis_b = 0, bound = 0, centre_ptr = 0, direction_axis_ptr = 0, direction_ptr = 0, direction_ptr_2 = 0, face_axis = 0, face_ptr = 0, frame = 0, hit_object = 0, inside_face = 0, level_box = 0, level_box_2 = 0, local_direction_ptr = 0, local_point_ptr = 0, matrix3x3 = 0, matrix3x3_2 = 0, maximum = 0, normal_index = 0, offset_ptr = 0, offset_ptr_2 = 0, point_ptr = 0, point_ptr_2 = 0, point_x = 0, point_x_2 = 0, point_y = 0, point_y_2 = 0, point_z = 0, result = 0, scene_sweep = 0, start_ptr = 0, sweep_direction_ptr = 0, vector3 = 0;
	uint32_t position_2 = 0, transform_2 = 0, box_2 = 0;
	double dot = 0, f0 = 0, f1 = 0, ray_distance = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xA4u;
	frame = g_esp;
	local = (SphereSweepAgainstBox_Locals *)XBOX_PTR(frame);
	box_2 = box;
	transform_2 = transform;
	position_2 = position;
	matrix3x3 = transform;
	local->at_78 = 0u;
	CollisionTransformSegmentToLocalSpace(matrix3x3, frame + 0x50u, segment, position);
	scene_sweep = trace;
	local->at_6C[0] = scene_sweep + 0x30u;
	local->at_4C = frame + 0x34u;
	local_direction_ptr = local->at_4C;
	matrix3x3_2 = transform_2;
	sweep_direction_ptr = local->at_6C[0];
	t1 = x87_round((double)Matrix3x3_zx(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr + 8u));
	t2 = x87_round((double)Matrix3x3_zy(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr + 8u));
	y = x87_round(t2 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr + 4u)) + x87_round((double)Matrix3x3_xy(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr))));
	t3 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr + 8u));
	t4 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr + 4u)) + x87_round((double)Matrix3x3_xz(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr))));
	Vector3_x(local_direction_ptr) = (float)x87_round(t1 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr + 4u)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * FLOAT_AT(sweep_direction_ptr))));
	Vector3_y(local_direction_ptr) = (float)y;
	Vector3_z(local_direction_ptr) = (float)t4;
	f0 = x87_round((double)local->sphere_radius + (double)SceneSweep_length(scene_sweep));
	face_axis = 0u;
	face_ptr = CollisionBoxFace_axis_b_VA(CollisionBoxFaces_VA);
	local->at_6C[0] = 0u;
	local->at_4C = 0u;
	local->at_6C[1] = CollisionBoxFace_axis_b_VA(CollisionBoxFaces_VA);
	local->at_7C.f = (float)x87_round(f0 + 0.001f);
	local->direction_x = (float)-(double)local->vector3_x;
	local->direction_y = (float)-(double)local->vector3_y;
	local->direction_z = (float)-(double)local->vector3_z;
	do
	{
		level_box = box_2;
		face_axis = (int32_t)face_axis >> 1;
		bound = MEM32(face_ptr - 8u);
		local->at_0[0].f = (float)FLOAT_AT((local->at_4C + face_axis) * 4u + CollisionBoxFaceNormals_VA);
		f0 = x87_round(x87_float(local->at_0[0].u) * FLOAT_AT(level_box + bound * 4u));
		f1 = x87_round(x87_float(local->at_0[0].u) * f0);
		local->at_0[1].f = (float)f1;
		MEMF(frame + 0x98u + face_axis * 4u) = (float)f1;
		if (!(x87_round(x87_float(local->at_0[0].u) * FLOAT_AT(frame + 0x50u + face_axis * 4u)) < f0))
		{
			direction_axis_ptr = frame + 0x34u + face_axis * 4u;
			f0 = x87_round(x87_float(local->at_0[0].u) * FLOAT_AT(direction_axis_ptr));
			if (!(f0 < 0.001f) || !(f0 > -0.001f))
			{
				f0 = x87_round(x87_float(local->at_0[0].u) * (double)local->sphere_radius);
				local->at_28[0] = local->sphere_centre[0];
				local->at_28[1] = local->sphere_centre[1];
				local->at_28[2] = local->sphere_centre[2];
				f0 = x87_round(FLOAT_AT(frame + 0x28u + face_axis * 4u) - f0);
				MEMF(frame + 0x28u + face_axis * 4u) = (float)f0;
				if (!(x87_round(x87_round(f0 - x87_float(local->at_0[1].u)) * x87_float(local->at_0[0].u)) < 0.0f))
				{
					if (FLOAT_AT(direction_axis_ptr) != 0.0f)
					{
						f1 = x87_round(x87_float(local->at_0[1].u) - f0);
						local->at_14[0] = frame + 0x34u;
						f1 = x87_round(f1 / FLOAT_AT(direction_axis_ptr));
						local->at_14[1] = frame + 0x28u;
						local->at_0[0].u = frame + 0x1Cu;
						local->at_0[1].f = (float)f1;
						direction_ptr = local->at_14[0];
						start_ptr = local->at_14[1];
						point_ptr = local->at_0[0].u;
						t5 = x87_round((double)Vector3_z(direction_ptr) * x87_float(local->at_0[1].u));
						t6 = x87_round(x87_round((double)Vector3_x(direction_ptr) * x87_float(local->at_0[1].u)) + (double)Vector3_x(start_ptr));
						t7 = x87_round(x87_round((double)Vector3_y(direction_ptr) * x87_float(local->at_0[1].u)) + (double)Vector3_y(start_ptr));
						Vector3_z(point_ptr) = (float)x87_round(t5 + (double)Vector3_z(start_ptr));
						Vector3_x(point_ptr) = (float)t6;
						Vector3_y(point_ptr) = (float)t7;
						f0 = x87_float(local->at_0[1].u);
					}
					else
						f0 = -1.0;
				}
				else
				{
					f0 = x87_round(x87_float(local->at_0[1].u) - f0);
					local->vector3 = local->at_28[0];
					f0 = x87_round(f0 * x87_float(local->at_0[0].u));
					f1 = x87_float(local->at_0[0].u);
					local->at_20[0] = local->at_28[1];
					face_axis = frame + 0x1Cu + face_axis * 4u;
					local->at_20[1] = local->at_28[2];
					MEMF(face_axis) = (float)x87_round(x87_round(f1 * f0) + FLOAT_AT(face_axis));
				}
				if (!(fabs(f0) > x87_float(local->at_7C.u)))
				{
					point_y_2 = local->at_20[0];
					local->at_0[0].f = (float)f0;
					point_x_2 = local->vector3;
					axis_b = MEM32(face_ptr);
					local->point_y = point_y_2;
					local->origin_x = point_x_2;
					maximum = level_box + 0xCu;
					axis_a = MEM32(face_ptr - 4u);
					level_box_2 = level_box;
					local->origin_z = local->at_20[1];
					inside_face = VectorClampToBounds(axis_a, frame + 8u, level_box_2, frame + 0x1Cu, axis_b, maximum);
					L_11B3D8 = inside_face != 0u;
					if (!L_11B3D8)
					{
						ray_distance = RaySphereIntersect(frame + 8u, frame + 0x60u, frame + 0x50u);
						local->at_0[0].f = (float)ray_distance;
						L_11B3D8 = ray_distance != -1.0;
						if (!L_11B3D8)
						{
							local->at_0[0].u = 0x49742400u;
							hit_object = handle;
						}
					}
					if (L_11B3D8)
					{
						if (!(x87_float(local->at_0[0].u) < 0.0f))
							hit_object = handle;
						else
						{
							hit_object = handle;
							result = x86_icall(MEM32((hit_object >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011B3FDu, 0x0011B404u, 1, hit_object);
							if ((MEM8(result + 0x90u) & 0x20u) != 0u)
							{
								g_esp = g_esp + 0xA4u;
								return result;
							}
							local->at_14[1] = frame + 0x50u;
							local->at_0[1].u = frame + 8u;
							local->at_14[0] = frame + 0x80u;
							point_ptr_2 = local->at_0[1].u;
							centre_ptr = local->at_14[1];
							offset_ptr = local->at_14[0];
							y = x87_round((double)Vector3_y(point_ptr_2) - (double)Vector3_y(centre_ptr));
							t8 = x87_round((double)Vector3_z(point_ptr_2) - (double)Vector3_z(centre_ptr));
							Vector3_x(offset_ptr) = (float)x87_round((double)Vector3_x(point_ptr_2) - (double)Vector3_x(centre_ptr));
							Vector3_y(offset_ptr) = (float)y;
							Vector3_z(offset_ptr) = (float)t8;
							local->at_14[0] = frame + 0x34u;
							local->at_14[1] = frame + 0x80u;
							offset_ptr_2 = local->at_14[1];
							direction_ptr_2 = local->at_14[0];
							t9 = x87_round((double)Vector3_z(offset_ptr_2) * (double)Vector3_z(direction_ptr_2));
							local->at_74.f = (float)x87_round(t9 + x87_round(x87_round((double)Vector3_y(offset_ptr_2) * (double)Vector3_y(direction_ptr_2)) + x87_round((double)Vector3_x(offset_ptr_2) * (double)Vector3_x(direction_ptr_2))));
							if (x87_float(local->at_74.u) > -0.001f)
							{
								point_x = local->origin_x;
								point_z = local->origin_z;
								SceneSweep_depth(scene_sweep) = (float)-x87_float(local->at_0[0].u);
								local->at_78 = 1u;
								SceneSweep_inside(scene_sweep) = 1u;
								point_y = local->point_y;
								SceneSweep_hit_object(scene_sweep) = hit_object;
								SceneSweep_hit_face(scene_sweep) = -1;
								local->at_40 = point_x;
								local->point_y_2 = point_y;
								local->point_z = point_z;
							}
						}
					}
					if (SceneSweep_inside(scene_sweep) == 0u && x87_float(local->at_0[0].u) >= 0.0f && x87_float(local->at_0[0].u) < (double)SceneSweep_length(scene_sweep) && x87_float(local->at_0[0].u) < (double)SceneSweep_hit_distance(scene_sweep))
					{
						local->at_14[1] = frame + 0x50u;
						local->at_0[1].u = frame + 8u;
						local->at_14[0] = frame + 0x8Cu;
						point_ptr_2 = local->at_0[1].u;
						centre_ptr = local->at_14[1];
						offset_ptr = local->at_14[0];
						y = x87_round((double)Vector3_y(point_ptr_2) - (double)Vector3_y(centre_ptr));
						t10 = x87_round((double)Vector3_z(point_ptr_2) - (double)Vector3_z(centre_ptr));
						Vector3_x(offset_ptr) = (float)x87_round((double)Vector3_x(point_ptr_2) - (double)Vector3_x(centre_ptr));
						Vector3_y(offset_ptr) = (float)y;
						Vector3_z(offset_ptr) = (float)t10;
						dot = Vector3DotProduct(frame + 0x8Cu, frame + 0x34u);
						if (dot > -0.001f)
						{
							point_x = local->origin_x;
							point_y = local->point_y;
							SceneSweep_hit_distance(scene_sweep) = local->at_0[0].f;
							point_z = local->origin_z;
							local->at_78 = 1u;
							SceneSweep_hit_object(scene_sweep) = hit_object;
							SceneSweep_hit_face(scene_sweep) = -1;
							local->at_40 = point_x;
							local->point_y_2 = point_y;
							local->point_z = point_z;
						}
					}
					face_ptr = local->at_6C[1];
				}
			}
		}
		face_axis = local->at_6C[0] + 1u;
		normal_index = local->at_4C + 3u;
		local->at_6C[0] = face_axis;
		local->at_4C = normal_index;
		face_ptr += 0xCu;
		local->at_6C[1] = face_ptr;
	} while ((int32_t)face_ptr < 0x1BA318);
	result = local->at_78;
	if (result != 0u)
	{
		local->at_74.u = frame + 0x40u;
		local->at_7C.u = scene_sweep + 0x44u;
		result = local->at_7C.u;
		matrix3x3_2 = transform_2;
		local_point_ptr = local->at_74.u;
		vector3 = position_2;
		f1 = x87_round(x87_round(x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Vector3_x(local_point_ptr)) + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Vector3_y(local_point_ptr)) + x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Vector3_z(local_point_ptr)))) + (double)Vector3_y(vector3));
		t11 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Vector3_x(local_point_ptr)) + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Vector3_y(local_point_ptr)) + x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Vector3_z(local_point_ptr)))) + (double)Vector3_z(vector3));
		MEMF(result) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Vector3_x(local_point_ptr)) + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Vector3_y(local_point_ptr)) + x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Vector3_z(local_point_ptr)))) + (double)Vector3_x(vector3));
		MEMF(result + 4u) = (float)f1;
		MEMF(result + 8u) = (float)t11;
	}
	g_esp = g_esp + 0xA4u;
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	uint32_t normal[3];
} RayIntersectTransformedBox_Locals;

/* Tests a ray against a box with its own transform (the ray moved into the box's space with
   RayTransformToLocalSpace, then the slab test on each axis) and answers 1 on a hit within the ray's
   length; when the hit is nearer than the one in the hit record at arg5 it writes there the handle in
   arg3 (the object the box is of), the distance and the box face's normal turned back into the world.
   vcVolumeObjectRayIntersect, RayIntersectObjectHierarchy and vcMultiSubObjectRayHit use it. */
uint32_t RayIntersectTransformedBox(uint32_t box, uint32_t rotation, uint32_t position, uint32_t handle, uint32_t ray, uint32_t hit)
{
	RayIntersectTransformedBox_Locals *local = NULL;
	uint16_t fpu_status = 0;
	uint32_t centre_offset_ptr = 0, centre_ptr = 0, frame = 0, hit_axis = 0, hit_normal = 0, i = 0, level_box = 0, local_ray_ptr = 0, matrix3x3 = 0, matrix3x3_2 = 0, normal_ptr = 0, offset_ptr = 0, ray_2 = 0, scene_hit_query = 0, vector3 = 0;
	uint32_t stack_54 = 0, handle_2 = 0, rotation_2 = 0, box_2 = 0;
	float stack = 0, hit_distance = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	local = (RayIntersectTransformedBox_Locals *)XBOX_PTR(frame);
	box_2 = box;
	rotation_2 = rotation;
	handle_2 = handle;
	ray_2 = ray;
	vector3 = position;
	matrix3x3 = rotation;
	hit_axis = 0xFFFFFFFFu;
	RayTransformToLocalSpace(frame + 0x30u, ray_2, matrix3x3, vector3);
	vcBoxCenter(box_2, frame + 0xCu);
	centre_ptr = frame + 0xCu;
	level_box = box_2;
	offset_ptr = frame;
	y = x87_round((double)Vector3_y(centre_ptr) - (double)LevelBox_min_y(level_box));
	t1 = x87_round((double)Vector3_z(centre_ptr) - (double)LevelBox_min_z(level_box));
	Vector3_x(offset_ptr) = (float)x87_round((double)Vector3_x(centre_ptr) - (double)LevelBox_min_x(level_box));
	Vector3_y(offset_ptr) = (float)y;
	Vector3_z(offset_ptr) = (float)t1;
	centre_ptr = frame + 0xCu;
	local_ray_ptr = frame + 0x30u;
	centre_offset_ptr = frame + 0x18u;
	y = x87_round((double)Vector3_y(centre_ptr) - (double)Vector3_y(local_ray_ptr));
	t2 = x87_round((double)Vector3_z(centre_ptr) - (double)Vector3_z(local_ray_ptr));
	Vector3_x(centre_offset_ptr) = (float)x87_round((double)Vector3_x(centre_ptr) - (double)Vector3_x(local_ray_ptr));
	Vector3_y(centre_offset_ptr) = (float)y;
	Vector3_z(centre_offset_ptr) = (float)t2;
	hit_distance = -3.4028235e+38f;
	stack_54 = 0x7F7FFFFFu;
	i = 0u;
	do
	{
		f0 = FLOAT_AT(frame + 0x18u + i * 4u);
		f1 = FLOAT_AT(frame + 0x3Cu + i * 4u);
		if (!(fabs(f1) > 0.0001f))
		{
			if (x87_round(-f0 - FLOAT_AT(frame + i * 4u)) > 0.0f)
			{
				g_esp = g_esp + 0x4Cu;
				return 0u;
			}
			fpu_status = (uint16_t)x87_status(x87_round(FLOAT_AT(frame + i * 4u) - f0), 0.0f, 0u);
		}
		else
		{
			f1 = x87_round(1.0 / f1);
			stack = (float)x87_round(x87_round(f0 + FLOAT_AT(frame + i * 4u)) * f1);
			t3 = f1;
			f0 = x87_round(t3 * x87_round(f0 - FLOAT_AT(frame + i * 4u)));
			if (!(stack > f0))
			{
				if (stack > hit_distance)
				{
					hit_distance = stack;
					hit_axis = i;
				}
				if (f0 < x87_float(stack_54))
				{
					stack_54 = float_to_bits((float)f0);
					hit_axis = i;
				}
			}
			else
			{
				if (f0 > hit_distance)
				{
					hit_distance = (float)f0;
					hit_axis = i;
				}
				if (stack < x87_float(stack_54))
					stack_54 = float_to_bits(stack);
			}
			if (hit_distance > x87_float(stack_54))
			{
				g_esp = g_esp + 0x4Cu;
				return 0u;
			}
			fpu_status = (uint16_t)x87_status(x87_float(stack_54), 0.0f, 0u);
		}
		if (x86_parity_even((fpu_status >> 8) & 5u) == 0u || hit_distance > (double)Ray_length(ray_2))
		{
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		i++;
	} while ((int32_t)i < 3);
	if (!(hit_distance > 0.0f))
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = hit;
	if (!(hit_distance < (double)SceneHitQuery_hit_distance(scene_hit_query)))
	{
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	f0 = FLOAT_AT(frame + 0x3Cu + hit_axis * 4u);
	SceneHitQuery_hit_object(scene_hit_query) = handle_2;
	local->normal[0] = 0u;
	local->normal[1] = 0u;
	local->normal[2] = 0u;
	SceneHitQuery_hit_distance(scene_hit_query) = hit_distance;
	if (!(f0 > 0.0f))
		MEM32(frame + 0x24u + hit_axis * 4u) = 0x3F800000u;
	else
		MEM32(frame + 0x24u + hit_axis * 4u) = 0xBF800000u;
	hit_normal = scene_hit_query + 0x14u;
	matrix3x3_2 = rotation_2;
	normal_ptr = frame + 0x24u;
	t4 = x87_round((double)Matrix3x3_xz(matrix3x3_2) * (double)Vector3_z(normal_ptr));
	t5 = x87_round((double)Matrix3x3_yz(matrix3x3_2) * (double)Vector3_z(normal_ptr));
	y = x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_2) * (double)Vector3_y(normal_ptr)) + x87_round((double)Matrix3x3_yx(matrix3x3_2) * (double)Vector3_x(normal_ptr))));
	t6 = x87_round((double)Matrix3x3_zz(matrix3x3_2) * (double)Vector3_z(normal_ptr));
	t7 = x87_round(t6 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_2) * (double)Vector3_y(normal_ptr)) + x87_round((double)Matrix3x3_zx(matrix3x3_2) * (double)Vector3_x(normal_ptr))));
	Vector3_x(hit_normal) = (float)x87_round(t4 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_2) * (double)Vector3_y(normal_ptr)) + x87_round((double)Matrix3x3_xx(matrix3x3_2) * (double)Vector3_x(normal_ptr))));
	Vector3_y(hit_normal) = (float)y;
	Vector3_z(hit_normal) = (float)t7;
	g_esp = g_esp + 0x4Cu;
	return 1u;
}

/* Dots the point at arg0 with the three plane normals at edx+0x34, edx+0x44 and edx+0x54 and returns 1
   only when it is behind all three planes (dot below edx+0x40, edx+0x50 and edx+0x60), otherwise 0. */
uint32_t CollisionTriangleContainsPoint(uint32_t triangle, uint32_t point)
{
	uint32_t edge_plane_ptr = 0, edge_planes = 0, vector3 = 0;

	vector3 = point;
	edge_planes = triangle + 0x34u;
	if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Plane_normal(edge_planes)[2]) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Plane_normal(edge_planes)[1]) + x87_round((double)Vector3_x(vector3) * (double)Plane_normal(edge_planes)[0]))) < (double)Plane_distance(CollisionTriangle_edge_planes(triangle, 0))))
	{
		vector3 = point;
		edge_plane_ptr = triangle + 0x44u;
		if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Plane_normal(edge_plane_ptr)[2]) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Plane_normal(edge_plane_ptr)[1]) + x87_round((double)Vector3_x(vector3) * (double)Plane_normal(edge_plane_ptr)[0]))) < (double)Plane_distance(CollisionTriangle_edge_planes(triangle, 1))))
		{
			vector3 = point;
			edge_plane_ptr = triangle + 0x54u;
			if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Plane_normal(edge_plane_ptr)[2]) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Plane_normal(edge_plane_ptr)[1]) + x87_round((double)Vector3_x(vector3) * (double)Plane_normal(edge_plane_ptr)[0]))) < (double)Plane_distance(CollisionTriangle_edge_planes(triangle, 2))))
				return 1u;
		}
	}
	return 0u;
}

typedef volatile struct
{
	float closest_x;
	float closest_y;
	float closest_z;
	float closest_x_2;
	float closest_y_2;
	float closest_z_2;
	float closest_x_3;
	float closest_y_3;
	float closest_z_3;
} CollisionTriangleClosestEdgePoint_Locals;

/* Calls VectorClosestPointOnSegment for three segment pairs and writes the vector for the pair with the
   smallest squared distance. */
void CollisionTriangleClosestEdgePoint(uint32_t point, uint32_t triangle, uint32_t closest)
{
	CollisionTriangleClosestEdgePoint_Locals *local = NULL;
	uint32_t collision_triangle = 0, difference_ptr = 0, difference_ptr_2 = 0, difference_ptr_3 = 0, edge_point_ptr = 0, frame = 0, vector3 = 0, vector3_6 = 0, vertex_b = 0, vertex_c = 0;
	uint32_t closest_3 = 0, point_2 = 0;
	float stack_4C = 0, stack = 0, stack_1FFFFC = 0;
	float y = 0, y_3 = 0, z = 0, z_2 = 0;
	double f0 = 0, y_2 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (CollisionTriangleClosestEdgePoint_Locals *)XBOX_PTR(frame);
	point_2 = point;
	closest_3 = closest;
	vector3 = point;
	collision_triangle = triangle;
	vertex_b = collision_triangle + 0xCu;
	VectorClosestPointOnSegment(vector3, collision_triangle, vertex_b, collision_triangle + 0x64u, CollisionTriangle_edge_lengths_BITS(collision_triangle)[0], frame);
	vertex_c = collision_triangle + 0x18u;
	VectorClosestPointOnSegment(vector3, vertex_b, vertex_c, collision_triangle + 0x70u, CollisionTriangle_edge_lengths_BITS(collision_triangle)[1], frame + 0xCu);
	VectorClosestPointOnSegment(vector3, vertex_c, collision_triangle, collision_triangle + 0x7Cu, CollisionTriangle_edge_lengths_BITS(collision_triangle)[2], frame + 0x18u);
	vector3 = point_2;
	edge_point_ptr = frame;
	difference_ptr_3 = frame + 0x30u;
	y_2 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(edge_point_ptr));
	t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(edge_point_ptr));
	Vector3_x(difference_ptr_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(edge_point_ptr));
	Vector3_y(difference_ptr_3) = (float)y_2;
	Vector3_z(difference_ptr_3) = (float)t1;
	vector3 = point_2;
	edge_point_ptr = frame + 0xCu;
	difference_ptr_3 = frame + 0x3Cu;
	y_2 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(edge_point_ptr));
	t2 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(edge_point_ptr));
	Vector3_x(difference_ptr_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(edge_point_ptr));
	Vector3_y(difference_ptr_3) = (float)y_2;
	Vector3_z(difference_ptr_3) = (float)t2;
	vector3 = point_2;
	edge_point_ptr = frame + 0x18u;
	difference_ptr_3 = frame + 0x24u;
	y_2 = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(edge_point_ptr));
	t3 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(edge_point_ptr));
	Vector3_x(difference_ptr_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(edge_point_ptr));
	Vector3_y(difference_ptr_3) = (float)y_2;
	Vector3_z(difference_ptr_3) = (float)t3;
	difference_ptr = frame + 0x30u;
	difference_ptr_2 = frame + 0x30u;
	stack = (float)x87_round(x87_round((double)Vector3_z(difference_ptr) * (double)Vector3_z(difference_ptr_2)) + x87_round(x87_round((double)Vector3_y(difference_ptr) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(difference_ptr) * (double)Vector3_x(difference_ptr_2))));
	difference_ptr = frame + 0x3Cu;
	difference_ptr_2 = frame + 0x3Cu;
	stack_1FFFFC = (float)x87_round(x87_round((double)Vector3_z(difference_ptr) * (double)Vector3_z(difference_ptr_2)) + x87_round(x87_round((double)Vector3_y(difference_ptr) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(difference_ptr) * (double)Vector3_x(difference_ptr_2))));
	difference_ptr = frame + 0x24u;
	difference_ptr_2 = frame + 0x24u;
	stack_4C = (float)x87_round(x87_round((double)Vector3_z(difference_ptr) * (double)Vector3_z(difference_ptr_2)) + x87_round(x87_round((double)Vector3_y(difference_ptr) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(difference_ptr) * (double)Vector3_x(difference_ptr_2))));
	f0 = stack;
	vector3_6 = closest_3;
	y = local->closest_y;
	Vector3_x(vector3_6) = (float)(double)local->closest_x;
	z_2 = local->closest_z;
	Vector3_y(vector3_6) = y;
	Vector3_z(vector3_6) = z_2;
	if (stack_1FFFFC < f0)
	{
		y_3 = local->closest_y_2;
		f0 = stack_1FFFFC;
		Vector3_x(vector3_6) = local->closest_x_2;
		z = local->closest_z_2;
		Vector3_y(vector3_6) = y_3;
		Vector3_z(vector3_6) = z;
	}
	if (stack_4C < f0)
	{
		y = local->closest_y_3;
		Vector3_x(vector3_6) = local->closest_x_3;
		z_2 = local->closest_z_3;
		Vector3_y(vector3_6) = y;
		Vector3_z(vector3_6) = z_2;
	}
	g_esp = g_esp + 0x48u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t point_y;
	uint32_t at_8;
	uint32_t direction_x;
	float direction_y;
	float direction_z;
	union { uint32_t u; float f; } at_18;
	uint32_t at_1C;
	union { uint32_t u; float f; } at_20[2];
	uint32_t at_28;
	uint32_t point_x;
	uint32_t point_y_2;
	uint32_t point_z;
	uint8_t gap_38[12];
	float sphere_centre[3];
	float sphere_radius;
	union { uint32_t u; float f; } at_54;
	float direction_x_2;
	float direction_y_2;
	float direction_z_2;
	union { uint32_t u; float f; } at_64;
	uint32_t at_68;
	union { uint32_t u; float f; } at_6C;
	float at_70[3];
} SphereSweepAgainstTriangles_Locals;

/* Walks the list of 0x94-byte collision entries, tests each entry's plane/orientation against the swept
   segment (dot products at the entry's +0x2C/+0x3C fields), and for the nearest valid intersection
   records the hit object, distance and position (calling RayPlaneIntersect,
   CollisionTriangleClosestEdgePoint, RaySphereIntersect, CollisionTriangleContainsPoint,
   Vector3DotProduct, CollisionTransformSegmentToLocalSpace and Matrix3x3MultiplyVectorTransposed to set
   up the transform and intersection), then transforms the result point by the camera matrix. */
uint32_t SphereSweepAgainstTriangles(uint32_t count, uint32_t entries, uint32_t transform, uint32_t position, uint32_t handle, uint32_t segment, uint32_t trace)
{
	SphereSweepAgainstTriangles_Locals *local = NULL;
	uint32_t centre_ptr = 0, centre_ptr_2 = 0, closest_ptr = 0, contact_ptr = 0, contains = 0, difference_ptr = 0, difference_ptr_2 = 0, direction_ptr = 0, direction_ptr_2 = 0, frame = 0, hit_face = 0, ignored = 0, local_point_ptr = 0, matrix3x3 = 0, matrix3x3_4 = 0, normal_ptr = 0, normal_ptr_2 = 0, point_ptr = 0, point_ptr_2 = 0, point_ptr_3 = 0, point_x = 0, point_x_2 = 0, point_y = 0, point_y_2 = 0, point_z = 0, point_z_2 = 0, result = 0, scene_sweep = 0, sphere = 0, triangle_plane = 0, triangle_ptr = 0, vector3 = 0, vector3_3 = 0;
	uint32_t handle_2 = 0, position_2 = 0, transform_2 = 0, stack_1FFFFC = 0, count_2 = 0;
	float stack_9C = 0, stack_A0 = 0;
	float centre = 0, centre_2 = 0, direction = 0, direction_3 = 0, hit_distance = 0, hit_point = 0, hit_point_2 = 0, radius = 0;
	double dot = 0, f0 = 0, f1 = 0, ray_distance = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (SphereSweepAgainstTriangles_Locals *)XBOX_PTR(frame);
	count_2 = count;
	stack_1FFFFC = entries;
	transform_2 = transform;
	position_2 = position;
	handle_2 = handle;
	vector3 = position;
	local->at_68 = 0u;
	if (vector3 != 0u || transform != 0u)
	{
		matrix3x3 = transform;
		CollisionTransformSegmentToLocalSpace(matrix3x3, frame + 0x44u, segment, vector3);
		scene_sweep = trace;
		Matrix3x3MultiplyVectorTransposed(frame + 0xCu, matrix3x3, scene_sweep + 0x30u, &result, &ignored);
	}
	else
	{
		sphere = segment;
		centre = Sphere_centre(sphere)[1];
		scene_sweep = trace;
		local->sphere_centre[0] = Sphere_centre(sphere)[0];
		centre_2 = Sphere_centre(sphere)[2];
		local->sphere_centre[1] = centre;
		radius = Sphere_radius(sphere);
		result = SceneSweep_direction_BITS(scene_sweep)[0];
		local->sphere_centre[2] = centre_2;
		direction = SceneSweep_direction(scene_sweep)[1];
		local->sphere_radius = radius;
		direction_3 = SceneSweep_direction(scene_sweep)[2];
		local->direction_x = result;
		local->direction_y = direction;
		local->direction_z = direction_3;
	}
	hit_face = count_2;
	local->at_64.f = (float)x87_round(x87_round((double)local->sphere_radius + (double)SceneSweep_length(scene_sweep)) + 0.001f);
	local->direction_x_2 = (float)-x87_float(local->direction_x);
	local->direction_y_2 = (float)-(double)local->direction_y;
	local->direction_z_2 = (float)-(double)local->direction_z;
	if ((int32_t)hit_face <= 0)
	{
		g_esp = g_esp + 0x94u;
		return result;
	}
	triangle_ptr = stack_1FFFFC;
	triangle_plane = triangle_ptr + 0x24u;
	do
	{
		if ((uint32_t)SceneSweep_skip_face(scene_sweep) != hit_face || SceneSweep_skip_object(scene_sweep) != handle_2)
		{
			local->at_54.u = frame + 0x44u;
			centre_ptr_2 = local->at_54.u;
			normal_ptr = triangle_plane;
			local->at_70[1] = (float)x87_round(x87_round((double)Vector3_z(centre_ptr_2) * (double)Vector3_z(normal_ptr)) + x87_round(x87_round((double)Vector3_y(centre_ptr_2) * (double)Vector3_y(normal_ptr)) + x87_round((double)Vector3_x(centre_ptr_2) * (double)Vector3_x(normal_ptr))));
			if (!((double)local->at_70[1] < FLOAT_AT(triangle_plane + 0xCu)))
			{
				local->at_54.u = triangle_plane;
				direction_ptr_2 = frame + 0xCu;
				normal_ptr = local->at_54.u;
				local->at_70[0] = (float)x87_round(x87_round((double)Vector3_z(direction_ptr_2) * (double)Vector3_z(normal_ptr)) + x87_round(x87_round((double)Vector3_y(direction_ptr_2) * (double)Vector3_y(normal_ptr)) + x87_round((double)Vector3_x(direction_ptr_2) * (double)Vector3_x(normal_ptr))));
				if (!((double)local->at_70[0] < 0.001f) || !((double)local->at_70[0] > -0.001f))
				{
					local->at_54.f = (float)-(double)local->sphere_radius;
					normal_ptr_2 = triangle_plane;
					centre_ptr = frame + 0x44u;
					point_ptr = frame + 0x38u;
					t1 = x87_round(x87_round((double)Vector3_x(normal_ptr_2) * x87_float(local->at_54.u)) + (double)Vector3_x(centre_ptr));
					t2 = x87_round(x87_round((double)Vector3_y(normal_ptr_2) * x87_float(local->at_54.u)) + (double)Vector3_y(centre_ptr));
					Vector3_z(point_ptr) = (float)x87_round(x87_round((double)Vector3_z(normal_ptr_2) * x87_float(local->at_54.u)) + (double)Vector3_z(centre_ptr));
					Vector3_x(point_ptr) = (float)t1;
					Vector3_y(point_ptr) = (float)t2;
					point_ptr_3 = frame + 0x38u;
					normal_ptr = triangle_plane;
					local->at_70[2] = (float)x87_round(x87_round((double)Vector3_z(point_ptr_3) * (double)Vector3_z(normal_ptr)) + x87_round(x87_round((double)Vector3_y(point_ptr_3) * (double)Vector3_y(normal_ptr)) + x87_round((double)Vector3_x(point_ptr_3) * (double)Vector3_x(normal_ptr))));
					f0 = x87_round((double)local->at_70[2] - FLOAT_AT(triangle_plane + 0xCu));
					stack_9C = (float)f0;
					if (!(f0 < 0.0f))
					{
						ray_distance = RayPlaneIntersect(frame + 0x38u, frame + 0xCu, triangle_ptr, triangle_plane);
						stack_9C = (float)ray_distance;
						local->at_28 = frame + 0x2Cu;
						direction_ptr_2 = frame + 0xCu;
						point_ptr_2 = frame + 0x38u;
						contact_ptr = local->at_28;
						t3 = x87_round(x87_round((double)Vector3_x(direction_ptr_2) * stack_9C) + (double)Vector3_x(point_ptr_2));
						t4 = x87_round(x87_round((double)Vector3_y(direction_ptr_2) * stack_9C) + (double)Vector3_y(point_ptr_2));
						Vector3_z(contact_ptr) = (float)x87_round(x87_round((double)Vector3_z(direction_ptr_2) * stack_9C) + (double)Vector3_z(point_ptr_2));
						Vector3_x(contact_ptr) = (float)t3;
						Vector3_y(contact_ptr) = (float)t4;
					}
					else
					{
						stack_A0 = -stack_9C;
						local->at_28 = triangle_plane;
						local->at_54.u = frame + 0x38u;
						normal_ptr_2 = local->at_28;
						point_ptr_2 = local->at_54.u;
						contact_ptr = frame + 0x2Cu;
						t5 = x87_round(x87_round((double)Vector3_x(normal_ptr_2) * stack_A0) + (double)Vector3_x(point_ptr_2));
						t6 = x87_round(x87_round((double)Vector3_y(normal_ptr_2) * stack_A0) + (double)Vector3_y(point_ptr_2));
						Vector3_z(contact_ptr) = (float)x87_round(x87_round((double)Vector3_z(normal_ptr_2) * stack_A0) + (double)Vector3_z(point_ptr_2));
						Vector3_x(contact_ptr) = (float)t5;
						Vector3_y(contact_ptr) = (float)t6;
					}
					if (!(fabs(stack_9C) > x87_float(local->at_64.u)))
					{
						point_y = local->point_y_2;
						local->at_0 = local->point_x;
						local->at_8 = local->point_z;
						local->point_y = point_y;
						local->at_18.f = stack_9C;
						contains = CollisionTriangleContainsPoint(triangle_ptr, frame + 0x2Cu);
						if (contains != 0u)
						{
							if (x87_float(local->at_18.u) < 0.0f)
							{
								local->at_28 = frame + 0x7Cu;
								closest_ptr = frame;
								centre_ptr = frame + 0x44u;
								difference_ptr = local->at_28;
								y = x87_round((double)Vector3_y(closest_ptr) - (double)Vector3_y(centre_ptr));
								t7 = x87_round((double)Vector3_z(closest_ptr) - (double)Vector3_z(centre_ptr));
								Vector3_x(difference_ptr) = (float)x87_round((double)Vector3_x(closest_ptr) - (double)Vector3_x(centre_ptr));
								Vector3_y(difference_ptr) = (float)y;
								Vector3_z(difference_ptr) = (float)t7;
								local->at_28 = frame + 0xCu;
								difference_ptr_2 = frame + 0x7Cu;
								direction_ptr = local->at_28;
								local->at_6C.f = (float)x87_round(x87_round((double)Vector3_z(difference_ptr_2) * (double)Vector3_z(direction_ptr)) + x87_round(x87_round((double)Vector3_y(difference_ptr_2) * (double)Vector3_y(direction_ptr)) + x87_round((double)Vector3_x(difference_ptr_2) * (double)Vector3_x(direction_ptr))));
								if (x87_float(local->at_6C.u) > -0.001f)
								{
									point_x_2 = local->at_0;
									SceneSweep_depth(scene_sweep) = (float)-x87_float(local->at_18.u);
									local->at_68 = 1u;
									SceneSweep_inside(scene_sweep) = 1u;
									point_y = local->point_y;
									SceneSweep_hit_object(scene_sweep) = handle_2;
									point_z_2 = local->at_8;
									SceneSweep_hit_face(scene_sweep) = -1;
									local->at_1C = point_x_2;
									local->at_20[0].u = point_y;
									local->at_20[1].u = point_z_2;
								}
							}
						}
						else
						{
							CollisionTriangleClosestEdgePoint(frame + 0x2Cu, stack_1FFFFC, frame);
							ray_distance = RaySphereIntersect(frame, frame + 0x58u, frame + 0x44u);
							local->at_18.f = (float)ray_distance;
							if (ray_distance != -1.0)
							{
								if (x87_float(local->at_18.u) < 0.0f)
								{
									local->at_28 = frame + 0x7Cu;
									closest_ptr = frame;
									centre_ptr = frame + 0x44u;
									difference_ptr = local->at_28;
									y = x87_round((double)Vector3_y(closest_ptr) - (double)Vector3_y(centre_ptr));
									t7 = x87_round((double)Vector3_z(closest_ptr) - (double)Vector3_z(centre_ptr));
									Vector3_x(difference_ptr) = (float)x87_round((double)Vector3_x(closest_ptr) - (double)Vector3_x(centre_ptr));
									Vector3_y(difference_ptr) = (float)y;
									Vector3_z(difference_ptr) = (float)t7;
									local->at_28 = frame + 0xCu;
									difference_ptr_2 = frame + 0x7Cu;
									direction_ptr = local->at_28;
									local->at_6C.f = (float)x87_round(x87_round((double)Vector3_z(difference_ptr_2) * (double)Vector3_z(direction_ptr)) + x87_round(x87_round((double)Vector3_y(difference_ptr_2) * (double)Vector3_y(direction_ptr)) + x87_round((double)Vector3_x(difference_ptr_2) * (double)Vector3_x(direction_ptr))));
									if (x87_float(local->at_6C.u) > -0.001f)
									{
										point_x_2 = local->at_0;
										SceneSweep_depth(scene_sweep) = (float)-x87_float(local->at_18.u);
										local->at_68 = 1u;
										SceneSweep_inside(scene_sweep) = 1u;
										point_y = local->point_y;
										SceneSweep_hit_object(scene_sweep) = handle_2;
										point_z_2 = local->at_8;
										SceneSweep_hit_face(scene_sweep) = -1;
										local->at_1C = point_x_2;
										local->at_20[0].u = point_y;
										local->at_20[1].u = point_z_2;
									}
								}
							}
							else
								local->at_18.u = 0x49742400u;
						}
						if (SceneSweep_inside(scene_sweep) == 0u && x87_float(local->at_18.u) >= 0.0f && x87_float(local->at_18.u) < (double)SceneSweep_length(scene_sweep) && x87_float(local->at_18.u) < (double)SceneSweep_hit_distance(scene_sweep))
						{
							local->at_28 = frame + 0x88u;
							closest_ptr = frame;
							centre_ptr = frame + 0x44u;
							difference_ptr = local->at_28;
							y = x87_round((double)Vector3_y(closest_ptr) - (double)Vector3_y(centre_ptr));
							t8 = x87_round((double)Vector3_z(closest_ptr) - (double)Vector3_z(centre_ptr));
							Vector3_x(difference_ptr) = (float)x87_round((double)Vector3_x(closest_ptr) - (double)Vector3_x(centre_ptr));
							Vector3_y(difference_ptr) = (float)y;
							Vector3_z(difference_ptr) = (float)t8;
							dot = Vector3DotProduct(frame + 0x88u, frame + 0xCu);
							if (dot > -0.001f)
							{
								hit_distance = local->at_18.f;
								point_x = local->at_0;
								SceneSweep_hit_object(scene_sweep) = handle_2;
								point_y_2 = local->point_y;
								SceneSweep_hit_distance(scene_sweep) = hit_distance;
								point_z = local->at_8;
								local->at_68 = 1u;
								SceneSweep_hit_face(scene_sweep) = hit_face;
								local->at_1C = point_x;
								local->at_20[0].u = point_y_2;
								local->at_20[1].u = point_z;
							}
						}
					}
				}
			}
		}
		triangle_ptr = stack_1FFFFC + 0x94u;
		hit_face--;
		triangle_plane += 0x94u;
		stack_1FFFFC = triangle_ptr;
	} while ((int32_t)hit_face > 0);
	result = local->at_68;
	if (result == 0u)
	{
		g_esp = g_esp + 0x94u;
		return result;
	}
	if (position_2 != 0u || transform_2 != 0u)
	{
		local->at_6C.u = frame + 0x1Cu;
		local->at_64.u = scene_sweep + 0x44u;
		result = local->at_64.u;
		matrix3x3_4 = transform_2;
		local_point_ptr = local->at_6C.u;
		vector3_3 = position_2;
		f1 = x87_round(x87_round(x87_round((double)Matrix3x3_yx(matrix3x3_4) * (double)Vector3_x(local_point_ptr)) + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3_4) * (double)Vector3_y(local_point_ptr)) + x87_round((double)Matrix3x3_yz(matrix3x3_4) * (double)Vector3_z(local_point_ptr)))) + (double)Vector3_y(vector3_3));
		t9 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(matrix3x3_4) * (double)Vector3_x(local_point_ptr)) + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3_4) * (double)Vector3_y(local_point_ptr)) + x87_round((double)Matrix3x3_zz(matrix3x3_4) * (double)Vector3_z(local_point_ptr)))) + (double)Vector3_z(vector3_3));
		MEMF(result) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(matrix3x3_4) * (double)Vector3_x(local_point_ptr)) + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_4) * (double)Vector3_y(local_point_ptr)) + x87_round((double)Matrix3x3_xz(matrix3x3_4) * (double)Vector3_z(local_point_ptr)))) + (double)Vector3_x(vector3_3));
		MEMF(result + 4u) = (float)f1;
		MEMF(result + 8u) = (float)t9;
		g_esp = g_esp + 0x94u;
		return result;
	}
	result = local->at_1C;
	hit_point = local->at_20[0].f;
	hit_point_2 = local->at_20[1].f;
	SceneSweep_hit_point_BITS(scene_sweep)[0] = result;
	SceneSweep_hit_point(scene_sweep)[1] = hit_point;
	SceneSweep_hit_point(scene_sweep)[2] = hit_point_2;
	g_esp = g_esp + 0x94u;
	return result;
}

typedef volatile struct
{
	float at_0[2];
	float normal_z_bits;
	uint8_t gap_C[60];
	union { uint32_t u; float f; } at_48;
	float at_4C;
	uint32_t at_50;
	float at_54;
	uint8_t gap_58[28];
	float at_74;
	uint32_t at_78[11];
} RayIntersectTriangleListNearest_Locals;

/* Iterates a list of 0x94-byte triangle records, tests each with a barycentric ray-triangle intersection
   (using a 0.0001f determinant epsilon and barycentric bounds), and stores the nearest hit distance and
   point in the output, after calling RayTransformToLocalSpace. */
uint32_t RayIntersectTriangleListNearest(uint32_t count, uint32_t triangles, uint32_t transform, uint32_t position, uint32_t handle, uint32_t ray, uint8_t flags, uint32_t hit)
{
	RayIntersectTriangleListNearest_Locals *local = NULL;
	uint32_t cross_ptr = 0, cross_ptr_2 = 0, direction_ptr = 0, direction_ptr_2 = 0, edge1_ptr = 0, edge1_ptr_2 = 0, edge1_ptr_3 = 0, edge2_ptr = 0, edge2_ptr_2 = 0, edge2_ptr_3 = 0, frame = 0, hit_found = 0, hit_normal = 0, i = 0, matrix3x3 = 0, normal_ptr = 0, offset_cross_ptr = 0, offset_cross_ptr_2 = 0, offset_ptr = 0, offset_ptr_2 = 0, origin_ptr = 0, ray_3 = 0, ray_direction_ptr = 0, result = 0, scene_hit_query = 0, triangle_ptr = 0, v0_ptr = 0, v1_ptr = 0, v2_ptr = 0;
	uint32_t transform_2 = 0, stack_1FFFFC = 0, count_2 = 0;
	float normal_x_bits = 0, normal_z_bits = 0;
	double f0 = 0, hit_distance = 0, x = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0;

	g_esp = g_esp - 0xA4u;
	frame = g_esp;
	local = (RayIntersectTriangleListNearest_Locals *)XBOX_PTR(frame);
	count_2 = count;
	stack_1FFFFC = triangles;
	transform_2 = transform;
	hit_found = 0u;
	result = RayTransformToLocalSpace(frame + 0x58u, ray, transform, position);
	i = count_2;
	if ((int32_t)i <= 0)
	{
		g_esp = g_esp + 0xA4u;
		return result;
	}
	local->at_78[6] = frame + 0x3Cu;
	local->at_78[9] = frame + 0x24u;
	local->at_78[7] = frame + 0x24u;
	local->at_78[5] = frame + 0x64u;
	local->at_78[3] = frame + 0x30u;
	local->at_78[1] = frame + 0x30u;
	local->at_78[2] = frame + 0x3Cu;
	local->at_78[0] = frame + 0x58u;
	triangle_ptr = stack_1FFFFC;
	local->at_78[4] = frame + 0xCu;
	local->at_78[10] = frame + 0x3Cu;
	scene_hit_query = hit;
	local->at_50 = frame + 0xCu;
	local->at_78[8] = frame + 0x18u;
	for (;;)
	{
		v1_ptr = triangle_ptr + 0xCu;
		v0_ptr = stack_1FFFFC;
		edge1_ptr = local->at_78[6];
		y = x87_round((double)Vector3_y(v1_ptr) - (double)Vector3_y(CollisionTriangle_corners(v0_ptr, 0)));
		t1 = x87_round((double)Vector3_z(v1_ptr) - (double)Vector3_z(CollisionTriangle_corners(v0_ptr, 0)));
		Vector3_x(edge1_ptr) = (float)x87_round((double)Vector3_x(v1_ptr) - (double)Vector3_x(CollisionTriangle_corners(v0_ptr, 0)));
		Vector3_y(edge1_ptr) = (float)y;
		Vector3_z(edge1_ptr) = (float)t1;
		v2_ptr = triangle_ptr + 0x18u;
		v0_ptr = stack_1FFFFC;
		edge2_ptr = local->at_78[9];
		y = x87_round((double)Vector3_y(v2_ptr) - (double)Vector3_y(CollisionTriangle_corners(v0_ptr, 0)));
		t2 = x87_round((double)Vector3_z(v2_ptr) - (double)Vector3_z(CollisionTriangle_corners(v0_ptr, 0)));
		Vector3_x(edge2_ptr) = (float)x87_round((double)Vector3_x(v2_ptr) - (double)Vector3_x(CollisionTriangle_corners(v0_ptr, 0)));
		Vector3_y(edge2_ptr) = (float)y;
		Vector3_z(edge2_ptr) = (float)t2;
		direction_ptr_2 = local->at_78[5];
		edge2_ptr_3 = local->at_78[7];
		cross_ptr = local->at_78[3];
		x = x87_round(x87_round((double)Vector3_y(direction_ptr_2) * (double)Vector3_z(edge2_ptr_3)) - x87_round((double)Vector3_z(direction_ptr_2) * (double)Vector3_y(edge2_ptr_3)));
		y = x87_round(x87_round((double)Vector3_z(direction_ptr_2) * (double)Vector3_x(edge2_ptr_3)) - x87_round((double)Vector3_x(direction_ptr_2) * (double)Vector3_z(edge2_ptr_3)));
		Vector3_z(cross_ptr) = (float)x87_round(x87_round((double)Vector3_x(direction_ptr_2) * (double)Vector3_y(edge2_ptr_3)) - x87_round((double)Vector3_y(direction_ptr_2) * (double)Vector3_x(edge2_ptr_3)));
		Vector3_y(cross_ptr) = (float)y;
		Vector3_x(cross_ptr) = (float)x;
		edge1_ptr_2 = local->at_78[2];
		cross_ptr_2 = local->at_78[1];
		t3 = x87_round((double)Vector3_z(edge1_ptr_2) * (double)Vector3_z(cross_ptr_2));
		local->at_4C = (float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(edge1_ptr_2) * (double)Vector3_y(cross_ptr_2)) + x87_round((double)Vector3_x(edge1_ptr_2) * (double)Vector3_x(cross_ptr_2))));
		origin_ptr = local->at_78[0];
		v0_ptr = stack_1FFFFC;
		offset_ptr = local->at_78[4];
		y = x87_round((double)Vector3_y(origin_ptr) - (double)Vector3_y(CollisionTriangle_corners(v0_ptr, 0)));
		t4 = x87_round((double)Vector3_z(origin_ptr) - (double)Vector3_z(CollisionTriangle_corners(v0_ptr, 0)));
		Vector3_x(offset_ptr) = (float)x87_round((double)Vector3_x(origin_ptr) - (double)Vector3_x(CollisionTriangle_corners(v0_ptr, 0)));
		Vector3_y(offset_ptr) = (float)y;
		Vector3_z(offset_ptr) = (float)t4;
		offset_ptr_2 = local->at_50;
		edge1_ptr_3 = local->at_78[10];
		offset_cross_ptr = local->at_78[8];
		x = x87_round(x87_round((double)Vector3_y(offset_ptr_2) * (double)Vector3_z(edge1_ptr_3)) - x87_round((double)Vector3_z(offset_ptr_2) * (double)Vector3_y(edge1_ptr_3)));
		y = x87_round(x87_round((double)Vector3_z(offset_ptr_2) * (double)Vector3_x(edge1_ptr_3)) - x87_round((double)Vector3_x(offset_ptr_2) * (double)Vector3_z(edge1_ptr_3)));
		Vector3_z(offset_cross_ptr) = (float)x87_round(x87_round((double)Vector3_x(offset_ptr_2) * (double)Vector3_y(edge1_ptr_3)) - x87_round((double)Vector3_y(offset_ptr_2) * (double)Vector3_x(edge1_ptr_3)));
		Vector3_y(offset_cross_ptr) = (float)y;
		Vector3_x(offset_cross_ptr) = (float)x;
		f0 = (double)local->at_4C;
		t5 = 0.0001f;
		result = (offset_cross_ptr & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			i--;
			triangle_ptr += 0x94u;
			stack_1FFFFC = triangle_ptr;
			if ((int32_t)i > 0)
				continue;
			if (hit_found == 0u)
				break;
		}
		else
		{
			offset_ptr = frame + 0xCu;
			offset_ptr_2 = offset_ptr;
			cross_ptr_2 = frame + 0x30u;
			t6 = x87_round((double)Vector3_z(offset_ptr_2) * (double)Vector3_z(cross_ptr_2));
			local->at_54 = (float)x87_round(t6 + x87_round(x87_round((double)Vector3_y(offset_ptr_2) * (double)Vector3_y(cross_ptr_2)) + x87_round((double)Vector3_x(offset_ptr_2) * (double)Vector3_x(cross_ptr_2))));
			f0 = (double)local->at_54;
			t7 = 0.0f;
			result = (offset_ptr & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
			if (f0 < t7)
			{
				i--;
				triangle_ptr += 0x94u;
				stack_1FFFFC = triangle_ptr;
				if ((int32_t)i > 0)
					continue;
				if (hit_found == 0u)
					break;
			}
			else
			{
				f0 = (double)local->at_54;
				t8 = (double)local->at_4C;
				result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
				if (f0 > t8)
				{
					i--;
					triangle_ptr += 0x94u;
					stack_1FFFFC = triangle_ptr;
					if ((int32_t)i > 0)
						continue;
					if (hit_found == 0u)
						break;
				}
				else
				{
					direction_ptr = frame + 0x64u;
					direction_ptr_2 = direction_ptr;
					offset_cross_ptr_2 = frame + 0x18u;
					t9 = x87_round((double)Vector3_z(direction_ptr_2) * (double)Vector3_z(offset_cross_ptr_2));
					local->at_74 = (float)x87_round(t9 + x87_round(x87_round((double)Vector3_y(direction_ptr_2) * (double)Vector3_y(offset_cross_ptr_2)) + x87_round((double)Vector3_x(direction_ptr_2) * (double)Vector3_x(offset_cross_ptr_2))));
					f0 = (double)local->at_74;
					t10 = 0.0f;
					result = (direction_ptr & ~0xFFFFu) | (uint16_t)x87_status(f0, t10, 0u);
					if (f0 < t10)
					{
						i--;
						triangle_ptr += 0x94u;
						stack_1FFFFC = triangle_ptr;
						if ((int32_t)i > 0)
							continue;
						if (hit_found == 0u)
							break;
					}
					else
					{
						f0 = x87_round((double)local->at_74 + (double)local->at_54);
						t11 = (double)local->at_4C;
						result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t11, 0u);
						if (f0 > t11)
						{
							i--;
							triangle_ptr += 0x94u;
							stack_1FFFFC = triangle_ptr;
							if ((int32_t)i > 0)
								continue;
							if (hit_found == 0u)
								break;
						}
						else
						{
							edge2_ptr = frame + 0x24u;
							edge2_ptr_2 = edge2_ptr;
							offset_cross_ptr_2 = frame + 0x18u;
							t12 = x87_round((double)Vector3_z(edge2_ptr_2) * (double)Vector3_z(offset_cross_ptr_2));
							local->at_48.f = (float)x87_round(t12 + x87_round(x87_round((double)Vector3_y(edge2_ptr_2) * (double)Vector3_y(offset_cross_ptr_2)) + x87_round((double)Vector3_x(edge2_ptr_2) * (double)Vector3_x(offset_cross_ptr_2))));
							hit_distance = x87_round(x87_round(1.0 / (double)local->at_4C) * x87_float(local->at_48.u));
							t13 = 0.0f;
							result = (edge2_ptr & ~0xFFFFu) | (uint16_t)x87_status(hit_distance, t13, 1u);
							if (!(hit_distance >= t13))
							{
								i--;
								triangle_ptr += 0x94u;
								stack_1FFFFC = triangle_ptr;
								if ((int32_t)i > 0)
									continue;
								if (hit_found == 0u)
									break;
							}
							else
							{
								t14 = (double)SceneHitQuery_hit_distance(scene_hit_query);
								result = (result & ~0xFFFFu) | (uint16_t)x87_status(hit_distance, t14, 1u);
								if (!(hit_distance <= t14))
								{
									i--;
									triangle_ptr += 0x94u;
									stack_1FFFFC = triangle_ptr;
									if ((int32_t)i > 0)
										continue;
									if (hit_found == 0u)
										break;
								}
								else
								{
									SceneHitQuery_hit_distance(scene_hit_query) = (float)hit_distance;
									normal_x_bits = Plane_normal(CollisionTriangle_plane_VA(triangle_ptr))[0];
									local->at_0[1] = Plane_normal(CollisionTriangle_plane_VA(triangle_ptr))[1];
									result = handle;
									local->at_0[0] = normal_x_bits;
									normal_z_bits = Plane_normal(CollisionTriangle_plane_VA(triangle_ptr))[2];
									SceneHitQuery_hit_object(scene_hit_query) = result;
									hit_found = 1u;
									local->normal_z_bits = normal_z_bits;
									if ((flags & 1u) == 0u)
									{
										i--;
										triangle_ptr += 0x94u;
										stack_1FFFFC = triangle_ptr;
										if ((int32_t)i > 0)
											continue;
										if (hit_found == 0u)
											break;
									}
								}
							}
						}
					}
				}
			}
		}
		local->at_48.u = frame;
		hit_normal = scene_hit_query + 0x14u;
		matrix3x3 = transform_2;
		normal_ptr = local->at_48.u;
		t15 = x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Vector3_z(normal_ptr));
		t16 = x87_round((double)Matrix3x3_yz(matrix3x3) * (double)Vector3_z(normal_ptr));
		y = x87_round(t16 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Vector3_y(normal_ptr)) + x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Vector3_x(normal_ptr))));
		t17 = x87_round((double)Matrix3x3_zz(matrix3x3) * (double)Vector3_z(normal_ptr));
		t18 = x87_round(t17 + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Vector3_y(normal_ptr)) + x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Vector3_x(normal_ptr))));
		Vector3_x(hit_normal) = (float)x87_round(t15 + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Vector3_y(normal_ptr)) + x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Vector3_x(normal_ptr))));
		Vector3_y(hit_normal) = (float)y;
		Vector3_z(hit_normal) = (float)t18;
		local->at_48.f = SceneHitQuery_hit_distance(scene_hit_query);
		local->at_50 = ray + 0xCu;
		ray_direction_ptr = local->at_50;
		ray_3 = ray;
		result = scene_hit_query + 0x20u;
		t19 = x87_round(FLOAT_AT(ray_direction_ptr + 8u) * x87_float(local->at_48.u));
		t20 = x87_round(x87_round(FLOAT_AT(ray_direction_ptr) * x87_float(local->at_48.u)) + (double)Ray_origin(ray_3)[0]);
		t21 = x87_round(x87_round(FLOAT_AT(ray_direction_ptr + 4u) * x87_float(local->at_48.u)) + (double)Ray_origin(ray_3)[1]);
		MEMF(result + 8u) = (float)x87_round(t19 + (double)Ray_origin(ray_3)[2]);
		MEMF(result) = (float)t20;
		MEMF(result + 4u) = (float)t21;
		break;
	}
	g_esp = g_esp + 0xA4u;
	return result;
}

/* Tests a swept sphere against another sphere (sums the two radii at +0xC, dot products, quadratic
   discriminant, sqrt) and on impact writes the contact normal and time into the object's fields at
   +0x2C/+0x40/+0x44/+0x50/+0x54, calling VectorAdd, VectorSubtract, VectorNormalize and VectorScaleAdd;
   the overlapping branch pushes the sphere apart using the vtable flag at +0x90. */
uint32_t SphereSweepAgainstSphere(uint32_t sphere, uint32_t object_handle, uint32_t mover, uint32_t trace)
{
	uint32_t difference_ptr = 0, difference_ptr_2 = 0, difference_ptr_3 = 0, frame = 0, ignored = 0, movement = 0, movement_2 = 0, movement_3 = 0, normal_ptr = 0, object_handle_2 = 0, object_handle_3 = 0, result = 0, scene_sweep = 0, sphere_2 = 0, sphere_3 = 0, sphere_4 = 0, sphere_5 = 0, travel_ptr = 0, travel_ptr_2 = 0, travel_ptr_3 = 0;
	uint32_t sphere_8 = 0;
	float stack = 0, stack_34 = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0, stack_200000 = 0, radius = 0, hit_distance = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, length = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	sphere_8 = sphere;
	sphere_2 = mover;
	sphere_3 = sphere;
	stack_34 = (float)x87_round((double)Sphere_radius(sphere_2) + (double)Sphere_radius(sphere_3));
	sphere_4 = mover;
	sphere_5 = sphere;
	difference_ptr_3 = frame;
	y = x87_round((double)Sphere_centre(sphere_4)[1] - (double)Sphere_centre(sphere_5)[1]);
	t1 = x87_round((double)Sphere_centre(sphere_4)[2] - (double)Sphere_centre(sphere_5)[2]);
	Vector3_x(difference_ptr_3) = (float)x87_round((double)Sphere_centre(sphere_4)[0] - (double)Sphere_centre(sphere_5)[0]);
	Vector3_y(difference_ptr_3) = (float)y;
	Vector3_z(difference_ptr_3) = (float)t1;
	scene_sweep = trace;
	movement_3 = scene_sweep + 0x10u;
	movement = movement_3;
	difference_ptr_2 = frame;
	stack_1FFFF8 = (float)x87_round(x87_round((double)Vector3_z(movement) * (double)Vector3_z(difference_ptr_2)) + x87_round(x87_round((double)Vector3_y(movement) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(movement) * (double)Vector3_x(difference_ptr_2))));
	f0 = stack_1FFFF8;
	t2 = 0.0f;
	result = (difference_ptr_3 & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 >= t2)
	{
		g_esp = g_esp + 0x24u;
		return result;
	}
	f0 = stack_1FFFF8;
	stack_1FFFF8 = (float)x87_round(f0 + f0);
	movement = movement_3;
	movement_2 = movement_3;
	stack_1FFFF4 = (float)x87_round(x87_round((double)Vector3_z(movement) * (double)Vector3_z(movement_2)) + x87_round(x87_round((double)Vector3_y(movement) * (double)Vector3_y(movement_2)) + x87_round((double)Vector3_x(movement) * (double)Vector3_x(movement_2))));
	difference_ptr_3 = frame;
	difference_ptr = frame;
	difference_ptr_2 = difference_ptr_3;
	f0 = x87_round((float)x87_round(x87_round((double)Vector3_z(difference_ptr) * (double)Vector3_z(difference_ptr_2)) + x87_round(x87_round((double)Vector3_y(difference_ptr) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(difference_ptr) * (double)Vector3_x(difference_ptr_2)))) - x87_round((double)stack_34 * stack_34));
	stack = (float)f0;
	if (!(f0 < 0.0f))
	{
		f0 = stack_1FFFF4;
		t3 = 0.0f;
		result = (difference_ptr_3 & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 != t3)
		{
			f0 = x87_round(x87_round((double)stack_1FFFF8 * stack_1FFFF8) - x87_round(x87_round((double)stack_1FFFF4 * stack) * 4.0));
			stack_200000 = (float)f0;
			t4 = 0.0f;
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
			if (!(f0 >= t4))
			{
				g_esp = g_esp + 0x24u;
				return result;
			}
			f0 = stack_1FFFF4;
			f0 = x87_round(1.0 / x87_round(f0 + f0));
			f1 = x87_round(sqrt(stack_200000));
			stack_200000 = (float)x87_round(x87_round(f1 - stack_1FFFF8) * f0);
			f0 = x87_round(f0 * x87_round(-stack_1FFFF8 - f1));
			if (fabs(f0) > fabs(stack_200000))
				f0 = stack_200000;
			stack_1FFFF8 = (float)f0;
			t5 = -1e+06;
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
			if (f0 != t5)
			{
				movement = movement_3;
				travel_ptr_3 = frame + 0xCu;
				y = x87_round((double)Vector3_y(movement) * stack_1FFFF8);
				t6 = x87_round((double)Vector3_z(movement) * stack_1FFFF8);
				Vector3_x(travel_ptr_3) = (float)x87_round((double)Vector3_x(movement) * stack_1FFFF8);
				Vector3_y(travel_ptr_3) = (float)y;
				Vector3_z(travel_ptr_3) = (float)t6;
				travel_ptr_3 = frame + 0xCu;
				travel_ptr = travel_ptr_3;
				travel_ptr_2 = frame + 0xCu;
				hit_distance = (float)x87_round(sqrt((float)x87_round(x87_round((double)Vector3_z(travel_ptr) * (double)Vector3_z(travel_ptr_2)) + x87_round(x87_round((double)Vector3_y(travel_ptr) * (double)Vector3_y(travel_ptr_2)) + x87_round((double)Vector3_x(travel_ptr) * (double)Vector3_x(travel_ptr_2))))));
				f0 = stack_1FFFF8;
				t7 = 0.0f;
				result = (travel_ptr_3 & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
				if (f0 > t7)
				{
					f0 = hit_distance;
					t8 = (double)SceneSweep_hit_distance(scene_sweep);
					result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
					if (f0 < t8)
					{
						f0 = hit_distance;
						t9 = (double)SceneSweep_length(scene_sweep);
						result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t9, 0u);
						if (!(f0 < t9))
						{
							g_esp = g_esp + 0x24u;
							return result;
						}
						object_handle_3 = object_handle;
						SceneSweep_hit_distance(scene_sweep) = hit_distance;
						SceneSweep_hit_object(scene_sweep) = object_handle_3;
						VectorAdd(frame + 0x18u, sphere_2, frame + 0xCu);
						VectorSubtract(frame, frame + 0x18u, sphere_3);
						VectorNormalize(frame, &ignored, &ignored64);
						result = VectorScaleAdd(scene_sweep + 0x44u, sphere_3, frame, Sphere_radius_BITS(sphere_3));
						SceneSweep_skip_object(scene_sweep) = 0u;
						SceneSweep_hit_face(scene_sweep) = -1;
					}
				}
			}
		}
	}
	else
	{
		object_handle_2 = object_handle;
		result = x86_icall(MEM32((object_handle_2 >> 16) * 5u * 8u + vcSceneObjectType_get_VA(vcSceneObjectTypes_VA)), 0x0011C815u, 0x0011C81Cu, 1, object_handle_2);
		if ((MEM8(result + 0x90u) & 0x20u) == 0u)
		{
			VectorNormalize(frame, &ignored, &length);
			SceneSweep_inside(scene_sweep) = 1u;
			SceneSweep_hit_object(scene_sweep) = object_handle_2;
			SceneSweep_depth(scene_sweep) = (float)x87_round(stack_34 - length);
			radius = Sphere_radius(sphere_3);
			normal_ptr = frame;
			sphere_5 = sphere_8;
			result = scene_sweep + 0x44u;
			t10 = x87_round(x87_round((double)Vector3_x(normal_ptr) * radius) + (double)Sphere_centre(sphere_5)[0]);
			t11 = x87_round(x87_round((double)Vector3_y(normal_ptr) * radius) + (double)Sphere_centre(sphere_5)[1]);
			MEMF(result + 8u) = (float)x87_round(x87_round((double)Vector3_z(normal_ptr) * radius) + (double)Sphere_centre(sphere_5)[2]);
			MEMF(result) = (float)t10;
			MEMF(result + 4u) = (float)t11;
			SceneSweep_skip_object(scene_sweep) = 0u;
			SceneSweep_hit_face(scene_sweep) = -1;
			g_esp = g_esp + 0x24u;
			return result;
		}
	}
	g_esp = g_esp + 0x24u;
	return result;
}

/* Expands the axis-aligned box at edx to contain the box at ecx, comparing components with x87_status. */
uint32_t BoundingBoxUnion(uint32_t eax, uint32_t added_box, uint32_t level_box)
{
	uint32_t max_y = 0;
	double max_z = 0, min_z = 0, t1 = 0, t2 = 0;

	if ((double)LevelBox_min_x(added_box) > (double)LevelBox_max_x(added_box) && (double)LevelBox_min_y(added_box) > (double)LevelBox_max_y(added_box))
	{
		min_z = (double)LevelBox_min_z(added_box);
		t1 = (double)LevelBox_max_z(added_box);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(min_z, t1, 0u);
		if (min_z > t1)
			return eax;
	}
	if (!((double)LevelBox_min_x(level_box) > (double)LevelBox_max_x(level_box)) || !((double)LevelBox_min_y(level_box) > (double)LevelBox_max_y(level_box)) || !((double)LevelBox_min_z(level_box) > (double)LevelBox_max_z(level_box)))
	{
		if ((double)LevelBox_min_x(added_box) < (double)LevelBox_min_x(level_box))
		{
			eax = LevelBox_min_x_BITS(added_box);
			LevelBox_min_x_BITS(level_box) = eax;
		}
		if ((double)LevelBox_min_y(added_box) < (double)LevelBox_min_y(level_box))
		{
			eax = LevelBox_min_y_BITS(added_box);
			LevelBox_min_y_BITS(level_box) = eax;
		}
		if ((double)LevelBox_min_z(added_box) < (double)LevelBox_min_z(level_box))
		{
			eax = LevelBox_min_z_BITS(added_box);
			LevelBox_min_z_BITS(level_box) = eax;
		}
		if ((double)LevelBox_max_x(added_box) > (double)LevelBox_max_x(level_box))
		{
			eax = LevelBox_max_x_BITS(added_box);
			LevelBox_max_x_BITS(level_box) = eax;
		}
		if ((double)LevelBox_max_y(added_box) > (double)LevelBox_max_y(level_box))
		{
			eax = LevelBox_max_y_BITS(added_box);
			LevelBox_max_y_BITS(level_box) = eax;
		}
		max_z = (double)LevelBox_max_z(added_box);
		t2 = (double)LevelBox_max_z(level_box);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(max_z, t2, 0u);
		if (max_z > t2)
			LevelBox_max_z(level_box) = LevelBox_max_z(added_box);
		return eax;
	}
	LevelBox_min_x(level_box) = LevelBox_min_x(added_box);
	LevelBox_min_y(level_box) = LevelBox_min_y(added_box);
	LevelBox_min_z(level_box) = LevelBox_min_z(added_box);
	LevelBox_max_x(level_box) = LevelBox_max_x(added_box);
	max_y = LevelBox_max_y_BITS(added_box);
	LevelBox_max_y_BITS(level_box) = max_y;
	LevelBox_max_z(level_box) = LevelBox_max_z(added_box);
	return max_y;
}

/* Computes the difference of the two objects' positions at offsets 0, 4 and 8, its squared length, and
   returns 1 when that is not greater than the square of the sum of the two objects' radius floats at
   offset 0xC. */
uint32_t SphereOverlapTest(uint32_t sphere_a, uint32_t sphere_b)
{
	uint32_t difference_ptr = 0, difference_ptr_2 = 0, difference_ptr_3 = 0, frame = 0, sphere = 0, sphere_2 = 0;
	double f0 = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	sphere = sphere_a;
	sphere_2 = sphere_b;
	difference_ptr_3 = frame;
	y = x87_round((double)Sphere_centre(sphere)[1] - (double)Sphere_centre(sphere_2)[1]);
	t1 = x87_round((double)Sphere_centre(sphere)[2] - (double)Sphere_centre(sphere_2)[2]);
	Vector3_x(difference_ptr_3) = (float)x87_round((double)Sphere_centre(sphere)[0] - (double)Sphere_centre(sphere_2)[0]);
	Vector3_y(difference_ptr_3) = (float)y;
	Vector3_z(difference_ptr_3) = (float)t1;
	difference_ptr = frame;
	difference_ptr_2 = frame;
	f0 = x87_round((double)Sphere_radius(sphere_a) + (double)Sphere_radius(sphere_b));
	if (!((float)x87_round(x87_round((double)Vector3_z(difference_ptr) * (double)Vector3_z(difference_ptr_2)) + x87_round(x87_round((double)Vector3_y(difference_ptr) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(difference_ptr) * (double)Vector3_x(difference_ptr_2)))) <= x87_round(f0 * f0)))
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	g_esp = g_esp + 0xCu;
	return 1u;
}

/* Returns 1 when the sphere at arg0 (center at offsets 0/4/8, radius at 0xC) is within its radius of the
   axis-aligned box at arg1 (min at 0/4/8, max at 0xC/0x10/0x14), and 0 when the box is empty or the
   sphere is farther than the radius. */
uint32_t SphereIntersectsBox(uint32_t sphere, uint32_t box)
{
	uint32_t level_box = 0, sphere_2 = 0;
	double f0 = 0, f1 = 0, radius = 0, t1 = 0, t2 = 0;

	level_box = box;
	f0 = 0.0f;
	if ((double)LevelBox_min_x(level_box) > (double)LevelBox_max_x(level_box) && (double)LevelBox_min_y(level_box) > (double)LevelBox_max_y(level_box) && (double)LevelBox_min_z(level_box) > (double)LevelBox_max_z(level_box))
		return 0u;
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
					return 0u;
				return 1u;
			}
			f1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)LevelBox_max_z(level_box));
		}
		else
			f1 = x87_round(f1 - (double)LevelBox_min_z(level_box));
		f0 = x87_round(f0 + x87_round(f1 * f1));
		radius = (double)Sphere_radius(sphere_2);
		if (f0 > x87_round(radius * radius))
			return 0u;
		return 1u;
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
				return 0u;
			return 1u;
		}
		f1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)LevelBox_max_z(level_box));
	}
	else
		f1 = x87_round(f1 - (double)LevelBox_min_z(level_box));
	f0 = x87_round(f0 + x87_round(f1 * f1));
	radius = (double)Sphere_radius(sphere_2);
	if (f0 > x87_round(radius * radius))
		return 0u;
	return 1u;
}

/* Grows the bounds at arg0 (min at 0/4/8, max at 0xC/0x10/0x14) to include each of the arg1 vertices
   starting at arg2 and spaced by the arg3 stride. */
void BoxAddVertices(uint32_t box, uint32_t count, uint32_t vertices, uint32_t stride)
{
	uint32_t group_last = 0, level_box = 0, stride_2 = 0, vertex_count = 0, vertex_ptr = 0, vertices_done = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	level_box = box;
	vertex_ptr = vertices;
	stride_2 = stride;
	vertex_count = count;
	vertices_done = 0u;
	if ((int32_t)vertex_count >= 4)
	{
		group_last = 3u;
		do
		{
			if ((double)Vector3_x(vertex_ptr) < (double)LevelBox_min_x(level_box))
				LevelBox_min_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z(level_box) = Vector3_z(vertex_ptr);
			if ((double)Vector3_x(vertex_ptr) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z(level_box) = Vector3_z(vertex_ptr);
			f0 = FLOAT_AT(vertex_ptr + stride_2);
			vertex_ptr += stride_2;
			if (f0 < (double)LevelBox_min_x(level_box))
				LevelBox_min_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z(level_box) = Vector3_z(vertex_ptr);
			if ((double)Vector3_x(vertex_ptr) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z(level_box) = Vector3_z(vertex_ptr);
			f0 = FLOAT_AT(vertex_ptr + stride_2);
			vertex_ptr += stride_2;
			if (f0 < (double)LevelBox_min_x(level_box))
				LevelBox_min_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z(level_box) = Vector3_z(vertex_ptr);
			if ((double)Vector3_x(vertex_ptr) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z(level_box) = Vector3_z(vertex_ptr);
			f0 = FLOAT_AT(vertex_ptr + stride_2);
			vertex_ptr += stride_2;
			if (f0 < (double)LevelBox_min_x(level_box))
				LevelBox_min_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) < (double)LevelBox_min_y(level_box))
				LevelBox_min_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) < (double)LevelBox_min_z(level_box))
				LevelBox_min_z(level_box) = Vector3_z(vertex_ptr);
			if ((double)Vector3_x(vertex_ptr) > (double)LevelBox_max_x(level_box))
				LevelBox_max_x(level_box) = Vector3_x(vertex_ptr);
			if ((double)Vector3_y(vertex_ptr) > (double)LevelBox_max_y(level_box))
				LevelBox_max_y(level_box) = Vector3_y(vertex_ptr);
			if ((double)Vector3_z(vertex_ptr) > (double)LevelBox_max_z(level_box))
				LevelBox_max_z(level_box) = Vector3_z(vertex_ptr);
			group_last += 4u;
			vertex_ptr += stride_2;
			vertices_done += 4u;
		} while ((int32_t)group_last < (int32_t)vertex_count);
	}
	if ((int32_t)vertex_count <= (int32_t)vertices_done)
		return;
	vertex_count -= vertices_done;
	do
	{
		if ((double)Vector3_x(vertex_ptr) < (double)LevelBox_min_x(level_box))
			LevelBox_min_x(level_box) = Vector3_x(vertex_ptr);
		if ((double)Vector3_y(vertex_ptr) < (double)LevelBox_min_y(level_box))
			LevelBox_min_y(level_box) = Vector3_y(vertex_ptr);
		if ((double)Vector3_z(vertex_ptr) < (double)LevelBox_min_z(level_box))
			LevelBox_min_z(level_box) = Vector3_z(vertex_ptr);
		if ((double)Vector3_x(vertex_ptr) > (double)LevelBox_max_x(level_box))
			LevelBox_max_x(level_box) = Vector3_x(vertex_ptr);
		if ((double)Vector3_y(vertex_ptr) > (double)LevelBox_max_y(level_box))
			LevelBox_max_y(level_box) = Vector3_y(vertex_ptr);
		if ((double)Vector3_z(vertex_ptr) > (double)LevelBox_max_z(level_box))
			LevelBox_max_z(level_box) = Vector3_z(vertex_ptr);
		vertex_ptr += stride_2;
		t1 = vertex_count;
		vertex_count = t1 - 1u;
	} while (t1 != 1u);
}

/* Writes into arg2/arg3 the two opposite corners of the box at arg0 chosen per axis by the sign of the
   direction vector at arg1, putting the box minimum first where the direction component is non-negative. */
uint32_t BoxGetCornersByDirection(uint32_t box, uint32_t direction, uint32_t corner_a, uint32_t corner_b)
{
	uint32_t level_box = 0, max_z = 0, min_z = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	float x = 0, y = 0;

	vector3 = corner_a;
	level_box = box;
	vector3_2 = corner_b;
	vector3_3 = direction;
	if (!((double)Vector3_x(vector3_3) >= 0.0f))
	{
		Vector3_x(vector3) = LevelBox_max_x(level_box);
		x = LevelBox_min_x(level_box);
	}
	else
	{
		Vector3_x(vector3) = LevelBox_min_x(level_box);
		x = LevelBox_max_x(level_box);
	}
	Vector3_x(vector3_2) = x;
	if (!((double)Vector3_y(vector3_3) >= 0.0f))
	{
		Vector3_y(vector3) = LevelBox_max_y(level_box);
		y = LevelBox_min_y(level_box);
	}
	else
	{
		Vector3_y(vector3) = LevelBox_min_y(level_box);
		y = LevelBox_max_y(level_box);
	}
	Vector3_y(vector3_2) = y;
	if (!((double)Vector3_z(vector3_3) >= 0.0f))
	{
		max_z = LevelBox_max_z_BITS(level_box);
		Vector3_z_BITS(vector3) = max_z;
		Vector3_z(vector3_2) = LevelBox_min_z(level_box);
		return max_z;
	}
	min_z = LevelBox_min_z_BITS(level_box);
	Vector3_z_BITS(vector3) = min_z;
	Vector3_z(vector3_2) = LevelBox_max_z(level_box);
	return min_z;
}

/* For each axis writes to arg3 the box-at-arg0 minimum expanded by the float arg2, clamped so it is no
   less than the value at arg1 and no greater than the box maximum shrunk by arg2. */
void BoxClampPointToInsetBox(uint32_t box, uint32_t point, uint32_t inset, uint32_t result)
{
	uint32_t level_box = 0, vector3 = 0, vector3_2 = 0;
	float stack = 0, z_2 = 0;
	double x = 0, y = 0, z = 0;

	level_box = box;
	x = x87_round(x87_float(inset) + (double)LevelBox_min_x(level_box));
	vector3 = point;
	stack = (float)x87_round((double)LevelBox_max_x(level_box) - x87_float(inset));
	if (!(x > (double)Vector3_x(vector3)))
	{
		if (!((double)Vector3_x(vector3) > stack))
			x = (double)Vector3_x(vector3);
		else
			x = stack;
	}
	vector3_2 = result;
	Vector3_x(vector3_2) = (float)x;
	y = x87_round(x87_float(inset) + (double)LevelBox_min_y(level_box));
	stack = (float)x87_round((double)LevelBox_max_y(level_box) - x87_float(inset));
	if (!(y > (double)Vector3_y(vector3)))
	{
		if (!((double)Vector3_y(vector3) > stack))
			y = (double)Vector3_y(vector3);
		else
			y = stack;
	}
	Vector3_y(vector3_2) = (float)y;
	z = x87_round(x87_float(inset) + (double)LevelBox_min_z(level_box));
	z_2 = (float)x87_round((double)LevelBox_max_z(level_box) - x87_float(inset));
	if (z > (double)Vector3_z(vector3))
	{
		Vector3_z(vector3_2) = (float)z;
		return;
	}
	if (!((double)Vector3_z(vector3) > z_2))
	{
		Vector3_z(vector3_2) = Vector3_z(vector3);
		return;
	}
	Vector3_z(vector3_2) = z_2;
}

/* Transforms the box at arg1 by passing its minimum and maximum points (arg1 and arg1+0xC) through
   FileReadTriples, returning the last transformed result. */
void FileReadBox(uint32_t file, uint32_t box)
{
	uint32_t file_2 = 0, level_box = 0;

	level_box = box;
	file_2 = file;
	FileReadTriples(file_2, level_box, 1u);
	FileReadTriples(file_2, level_box + 0xCu, 1u);
}

/* Expands the two 3-float vectors (min at ecx, max at ecx+0xC) into the 8 corner points of the box at
   eax. */
void BoxGetCorners(uint32_t corners, uint32_t box)
{
	Vector3_x(BoxCorners_corner(corners, 0)) = LevelBox_min_x(box);
	Vector3_y(BoxCorners_corner(corners, 0)) = LevelBox_min_y(box);
	Vector3_z(BoxCorners_corner(corners, 0)) = LevelBox_min_z(box);
	Vector3_x(BoxCorners_corner(corners, 1)) = LevelBox_min_x(box);
	Vector3_y(BoxCorners_corner(corners, 1)) = LevelBox_min_y(box);
	Vector3_z(BoxCorners_corner(corners, 1)) = LevelBox_max_z(box);
	Vector3_x(BoxCorners_corner(corners, 2)) = LevelBox_min_x(box);
	Vector3_y(BoxCorners_corner(corners, 2)) = LevelBox_max_y(box);
	Vector3_z(BoxCorners_corner(corners, 2)) = LevelBox_min_z(box);
	Vector3_x(BoxCorners_corner(corners, 3)) = LevelBox_min_x(box);
	Vector3_y(BoxCorners_corner(corners, 3)) = LevelBox_max_y(box);
	Vector3_z(BoxCorners_corner(corners, 3)) = LevelBox_max_z(box);
	Vector3_x(BoxCorners_corner(corners, 4)) = LevelBox_max_x(box);
	Vector3_y(BoxCorners_corner(corners, 4)) = LevelBox_min_y(box);
	Vector3_z(BoxCorners_corner(corners, 4)) = LevelBox_min_z(box);
	Vector3_x(BoxCorners_corner(corners, 5)) = LevelBox_max_x(box);
	Vector3_y(BoxCorners_corner(corners, 5)) = LevelBox_min_y(box);
	Vector3_z(BoxCorners_corner(corners, 5)) = LevelBox_max_z(box);
	Vector3_x(BoxCorners_corner(corners, 6)) = LevelBox_max_x(box);
	Vector3_y(BoxCorners_corner(corners, 6)) = LevelBox_max_y(box);
	Vector3_z(BoxCorners_corner(corners, 6)) = LevelBox_min_z(box);
	Vector3_x(BoxCorners_corner(corners, 7)) = LevelBox_max_x(box);
	Vector3_y(BoxCorners_corner(corners, 7)) = LevelBox_max_y(box);
	Vector3_z(BoxCorners_corner(corners, 7)) = LevelBox_max_z(box);
}

/* Slab test of a ray (origin, direction and length at +0x18) against the box in arg1: answers 1 when the
   ray enters the box within its length, 0 otherwise; the ray is not changed. GridLineSweepTest and
   CachedObjectLineSweepTest call it. */
uint32_t RayIntersectsBox(uint32_t ray, uint32_t box)
{
	uint16_t fpu_status = 0;
	uint32_t axis_offset = 0, centre_ptr = 0, direction_ptr = 0, far_bits = 0, frame = 0, half_extent_ptr = 0, level_box = 0, offset_ptr = 0, ray_2 = 0, ray_3 = 0;
	uint32_t far_bits_2 = 0, box_2 = 0, ray_4 = 0;
	float far_bits_4 = 0, far_bits_3 = 0;
	double f0 = 0, f1 = 0, f2 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	ray_4 = ray;
	box_2 = box;
	level_box = box;
	vcBoxCenter(level_box, frame + 0xCu);
	centre_ptr = frame + 0xCu;
	level_box = box_2;
	half_extent_ptr = frame;
	y = x87_round((double)Vector3_y(centre_ptr) - (double)LevelBox_min_y(level_box));
	t1 = x87_round((double)Vector3_z(centre_ptr) - (double)LevelBox_min_z(level_box));
	Vector3_x(half_extent_ptr) = (float)x87_round((double)Vector3_x(centre_ptr) - (double)LevelBox_min_x(level_box));
	Vector3_y(half_extent_ptr) = (float)y;
	Vector3_z(half_extent_ptr) = (float)t1;
	centre_ptr = frame + 0xCu;
	ray_2 = ray_4;
	offset_ptr = frame + 0x18u;
	y = x87_round((double)Vector3_y(centre_ptr) - (double)Ray_origin(ray_2)[1]);
	t2 = x87_round((double)Vector3_z(centre_ptr) - (double)Ray_origin(ray_2)[2]);
	Vector3_x(offset_ptr) = (float)x87_round((double)Vector3_x(centre_ptr) - (double)Ray_origin(ray_2)[0]);
	Vector3_y(offset_ptr) = (float)y;
	Vector3_z(offset_ptr) = (float)t2;
	f0 = -3.4028235e+38f;
	ray_3 = ray_4;
	far_bits_2 = 0x7F7FFFFFu;
	direction_ptr = ray_3 + 0xCu;
	axis_offset = 0u;
	do
	{
		f1 = FLOAT_AT(frame + 0x18u + axis_offset);
		f2 = FLOAT_AT(direction_ptr);
		if (!(fabs(f2) > 0.0001f))
		{
			if (x87_round(-f1 - FLOAT_AT(frame + axis_offset)) > 0.0f)
			{
				g_esp = g_esp + 0x24u;
				return 0u;
			}
			fpu_status = (uint16_t)x87_status(x87_round(FLOAT_AT(frame + axis_offset) - f1), 0.0f, 1u);
		}
		else
		{
			f2 = x87_round(1.0 / f2);
			far_bits_3 = (float)x87_round(x87_round(f1 + FLOAT_AT(frame + axis_offset)) * f2);
			t3 = f2;
			far_bits_4 = (float)x87_round(x87_round(f1 - FLOAT_AT(frame + axis_offset)) * t3);
			if (!(far_bits_3 > far_bits_4))
			{
				if (far_bits_3 < far_bits_4)
				{
					if (far_bits_3 > f0)
						f0 = far_bits_3;
					if (far_bits_4 < x87_float(far_bits_2))
					{
						far_bits = float_to_bits(far_bits_4);
						far_bits_2 = far_bits;
					}
				}
			}
			else
			{
				if (far_bits_4 > f0)
					f0 = far_bits_4;
				if (far_bits_3 < x87_float(far_bits_2))
				{
					far_bits = float_to_bits(far_bits_3);
					far_bits_2 = far_bits;
				}
			}
			if (f0 > x87_float(far_bits_2))
			{
				g_esp = g_esp + 0x24u;
				return 0u;
			}
			fpu_status = (uint16_t)x87_status(x87_float(far_bits_2), 0.0f, 1u);
		}
		if (x86_parity_even((fpu_status >> 8) & 5u) == 0u)
		{
			g_esp = g_esp + 0x24u;
			return 0u;
		}
		axis_offset += 4u;
		direction_ptr += 4u;
	} while ((int32_t)axis_offset < 0xC);
	if (!(f0 > 0.0f) || !(f0 > (double)Ray_length(ray_3)))
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	g_esp = g_esp + 0x24u;
	return 0u;
}

/* Probably tests a ray/sphere intersection: builds the difference of two positions, dot-products it with
   itself and the direction, compares the result against the squared radius at ecx+0xC, takes sqrt,
   writes the hit position, sets *p_ebp when the origin is inside and returns 1 on a hit (0 otherwise),
   calling VectorNormalize for the resulting position. */
void RayIntersectSphere(uint32_t ray, uint32_t sphere, uint8_t flags, uint32_t hit, uint32_t inside, uint32_t *p_hit_found, uint32_t *p_ecx)
{
	uint32_t direction = 0, direction_2 = 0, direction_ptr = 0, ecx = 0, frame = 0, hit_cursor = 0, ignored = 0, inside_2 = 0, normal_ptr = 0, offset_ptr = 0, offset_ptr_2 = 0, offset_ptr_3 = 0, point = 0, ray_2 = 0, ray_3 = 0, sphere_2 = 0, sphere_3 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t direction_3 = 0;
	float stack = 0, stack_18 = 0, stack_1FFFF0 = 0, distance = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, radius = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	inside_2 = inside;
	MEM32(inside_2) = 0u;
	sphere_2 = sphere;
	ray_2 = ray;
	offset_ptr_3 = frame;
	y = x87_round((double)Sphere_centre(sphere_2)[1] - (double)Ray_origin(ray_2)[1]);
	t1 = x87_round((double)Sphere_centre(sphere_2)[2] - (double)Ray_origin(ray_2)[2]);
	Vector3_x(offset_ptr_3) = (float)x87_round((double)Sphere_centre(sphere_2)[0] - (double)Ray_origin(ray_2)[0]);
	Vector3_y(offset_ptr_3) = (float)y;
	Vector3_z(offset_ptr_3) = (float)t1;
	ray_3 = ray;
	direction_2 = ray_3 + 0xCu;
	offset_ptr = frame;
	direction = direction_2;
	t2 = x87_round((double)Vector3_z(offset_ptr) * (double)Vector3_z(direction));
	stack_1FFFF0 = (float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(offset_ptr) * (double)Vector3_y(direction)) + x87_round((double)Vector3_x(offset_ptr) * (double)Vector3_x(direction))));
	offset_ptr = frame;
	offset_ptr_2 = frame;
	t3 = x87_round((double)Vector3_z(offset_ptr) * (double)Vector3_z(offset_ptr_2));
	stack = (float)x87_round(t3 + x87_round(x87_round((double)Vector3_y(offset_ptr) * (double)Vector3_y(offset_ptr_2)) + x87_round((double)Vector3_x(offset_ptr) * (double)Vector3_x(offset_ptr_2))));
	sphere_3 = sphere;
	radius = (double)Sphere_radius(sphere_3);
	stack_18 = (float)x87_round(radius * radius);
	if (stack_1FFFF0 < 0.0f && stack > stack_18)
	{
		*p_hit_found = 0u;
		g_esp = g_esp + 0xCu;
		*p_ecx = sphere_3;
		return;
	}
	f0 = x87_round(stack - x87_round((double)stack_1FFFF0 * stack_1FFFF0));
	if (f0 > stack_18)
	{
		*p_hit_found = 0u;
		g_esp = g_esp + 0xCu;
		*p_ecx = sphere_3;
		return;
	}
	hit_cursor = hit;
	f0 = x87_round(sqrt(x87_round(stack_18 - f0)));
	t4 = stack;
	f1 = stack_1FFFF0;
	if (!(t4 > stack_18))
		f1 = x87_round(f1 + f0);
	else
		f1 = x87_round(f1 - f0);
	RayHit_distance(hit_cursor) = (float)f1;
	if ((double)RayHit_distance(hit_cursor) > (double)Ray_length(ray_3))
	{
		if (stack < stack_18)
			MEM32(inside_2) = 1u;
		*p_hit_found = 0u;
		g_esp = g_esp + 0xCu;
		*p_ecx = sphere_3;
		return;
	}
	direction_3 = direction_2;
	point = hit_cursor + 4u;
	distance = RayHit_distance(hit_cursor);
	direction_ptr = direction_3;
	ecx = ray;
	vector3_2 = point;
	t5 = x87_round((double)Vector3_z(direction_ptr) * distance);
	t6 = x87_round(x87_round((double)Vector3_x(direction_ptr) * distance) + (double)Ray_origin(ecx)[0]);
	t7 = x87_round(x87_round((double)Vector3_y(direction_ptr) * distance) + (double)Ray_origin(ecx)[1]);
	Vector3_z(vector3_2) = (float)x87_round(t5 + (double)Ray_origin(ecx)[2]);
	Vector3_x(vector3_2) = (float)t6;
	Vector3_y(vector3_2) = (float)t7;
	if ((flags & 1u) != 0u)
	{
		hit_cursor += 0x10u;
		vector3 = point;
		ecx = sphere;
		normal_ptr = hit_cursor;
		y = x87_round((double)Vector3_y(vector3) - (double)Sphere_centre(ecx)[1]);
		t8 = x87_round((double)Vector3_z(vector3) - (double)Sphere_centre(ecx)[2]);
		Vector3_x(normal_ptr) = (float)x87_round((double)Vector3_x(vector3) - (double)Sphere_centre(ecx)[0]);
		Vector3_y(normal_ptr) = (float)y;
		Vector3_z(normal_ptr) = (float)t8;
		VectorNormalize(hit_cursor, &ignored, &ignored64);
	}
	*p_hit_found = 1u;
	g_esp = g_esp + 0xCu;
	*p_ecx = ecx;
}

/* Slab test of a ray against the box in arg1 that, on a hit, moves the ray's origin to where it enters
   the box and shortens its length (+0x18) by that much, or to where it leaves it; answers 1 on a hit and
   0 otherwise. GridLineSweepTest calls it. */
void RayClipToBox(uint32_t ray, uint32_t box)
{
	uint16_t fpu_status = 0;
	uint32_t axis_offset = 0, centre_ptr = 0, direction = 0, direction_2 = 0, direction_ptr = 0, frame = 0, half_extent_ptr = 0, level_box = 0, offset_ptr = 0, ray_2 = 0, ray_3 = 0, ray_4 = 0;
	uint32_t stack_30 = 0, box_2 = 0, ray_5 = 0;
	float stack = 0, length = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	ray_5 = ray;
	box_2 = box;
	level_box = box;
	vcBoxCenter(level_box, frame + 0xCu);
	centre_ptr = frame + 0xCu;
	level_box = box_2;
	half_extent_ptr = frame;
	y = x87_round((double)Vector3_y(centre_ptr) - (double)LevelBox_min_y(level_box));
	t1 = x87_round((double)Vector3_z(centre_ptr) - (double)LevelBox_min_z(level_box));
	Vector3_x(half_extent_ptr) = (float)x87_round((double)Vector3_x(centre_ptr) - (double)LevelBox_min_x(level_box));
	Vector3_y(half_extent_ptr) = (float)y;
	Vector3_z(half_extent_ptr) = (float)t1;
	centre_ptr = frame + 0xCu;
	ray_2 = ray_5;
	offset_ptr = frame + 0x18u;
	y = x87_round((double)Vector3_y(centre_ptr) - (double)Ray_origin(ray_2)[1]);
	t2 = x87_round((double)Vector3_z(centre_ptr) - (double)Ray_origin(ray_2)[2]);
	Vector3_x(offset_ptr) = (float)x87_round((double)Vector3_x(centre_ptr) - (double)Ray_origin(ray_2)[0]);
	Vector3_y(offset_ptr) = (float)y;
	Vector3_z(offset_ptr) = (float)t2;
	ray_4 = ray_5;
	direction_2 = ray_4 + 0xCu;
	stack_30 = 0xFF7FFFFFu;
	length = 3.4028235e+38f;
	direction_ptr = direction_2;
	axis_offset = 0u;
	do
	{
		f0 = FLOAT_AT(frame + 0x18u + axis_offset);
		f1 = FLOAT_AT(direction_ptr);
		if (!(fabs(f1) > 0.0001f))
		{
			if (x87_round(-f0 - FLOAT_AT(frame + axis_offset)) > 0.0f)
			{
				g_esp = g_esp + 0x24u;
				return;
			}
			fpu_status = (uint16_t)x87_status(x87_round(FLOAT_AT(frame + axis_offset) - f0), 0.0f, 0u);
		}
		else
		{
			f1 = x87_round(1.0 / f1);
			stack = (float)x87_round(x87_round(f0 + FLOAT_AT(frame + axis_offset)) * f1);
			t3 = f1;
			f0 = x87_round(t3 * x87_round(f0 - FLOAT_AT(frame + axis_offset)));
			if (!(stack > f0))
			{
				if (stack > x87_float(stack_30))
					stack_30 = float_to_bits(stack);
				if (f0 < length)
					length = (float)f0;
			}
			else
			{
				if (f0 > x87_float(stack_30))
					stack_30 = float_to_bits((float)f0);
				if (stack < length)
					length = stack;
			}
			if (x87_float(stack_30) > length)
			{
				g_esp = g_esp + 0x24u;
				return;
			}
			fpu_status = (uint16_t)x87_status(length, 0.0f, 0u);
		}
		if (x86_parity_even((fpu_status >> 8) & 5u) == 0u)
		{
			g_esp = g_esp + 0x24u;
			return;
		}
		axis_offset += 4u;
		direction_ptr += 4u;
	} while ((int32_t)axis_offset < 0xC);
	if (!(x87_float(stack_30) > 0.0f))
	{
		if (length < (double)Ray_length(ray_4))
			Ray_length(ray_4) = length;
		g_esp = g_esp + 0x24u;
		return;
	}
	if (x87_float(stack_30) > (double)Ray_length(ray_4))
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if (length < (double)Ray_length(ray_4))
		Ray_length(ray_4) = length;
	if (x87_float(stack_30) < (double)Ray_length(ray_4))
		Ray_length(ray_4) = (float)x87_round((double)Ray_length(ray_4) - x87_float(stack_30));
	direction = direction_2;
	ray_2 = ray_5;
	ray_3 = ray_5;
	t4 = x87_round((double)Vector3_z(direction) * x87_float(stack_30));
	t5 = x87_round(x87_round((double)Vector3_x(direction) * x87_float(stack_30)) + (double)Ray_origin(ray_2)[0]);
	t6 = x87_round(x87_round((double)Vector3_y(direction) * x87_float(stack_30)) + (double)Ray_origin(ray_2)[1]);
	Ray_origin(ray_3)[2] = (float)x87_round(t4 + (double)Ray_origin(ray_2)[2]);
	Ray_origin(ray_3)[0] = (float)t5;
	Ray_origin(ray_3)[1] = (float)t6;
	g_esp = g_esp + 0x24u;
}

/* Takes two spheres (x,y,z,radius at offsets 0,4,8,0xC), rejects one with a negative radius, and either
   copies one into the output when it contains the other or, when the center distance (computed with
   sqrt) plus radii overlap, writes a merged center and radius into the output, calling VectorSubtract
   and VectorScaleAdd. */
void BoundingSphereMerge(uint32_t sphere, uint32_t other_sphere)
{
	uint32_t frame = 0, sphere_2 = 0, sphere_3 = 0, sphere_4 = 0, sphere_5 = 0;
	float stack = 0, radius = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	sphere_2 = other_sphere;
	if ((double)Sphere_radius(sphere_2) < 0.0f)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	sphere_3 = sphere;
	if (!((double)Sphere_radius(sphere_3) < 0.0f))
	{
		sphere_4 = sphere;
		sphere_5 = other_sphere;
		f0 = x87_round((double)Sphere_centre(sphere_4)[0] - (double)Sphere_centre(sphere_5)[0]);
		f1 = x87_round((double)Sphere_centre(sphere_4)[1] - (double)Sphere_centre(sphere_5)[1]);
		f2 = x87_round((double)Sphere_centre(sphere_4)[2] - (double)Sphere_centre(sphere_5)[2]);
		stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		if (x87_round(stack + (double)Sphere_radius(sphere_2)) <= (double)Sphere_radius(sphere_3))
		{
			g_esp = g_esp + 0xCu;
			return;
		}
		if (!(x87_round(stack + (double)Sphere_radius(sphere_3)) <= (double)Sphere_radius(sphere_2)))
		{
			radius = (float)x87_round(x87_round(x87_round(stack + (double)Sphere_radius(sphere_3)) + (double)Sphere_radius(sphere_2)) * 0.5);
			if (!(stack < 0.0001f) || !(stack > -0.0001f))
			{
				stack = (float)x87_round(x87_round(radius - (double)Sphere_radius(sphere_3)) / stack);
				VectorSubtract(frame, sphere_2, sphere_3);
				VectorScaleAdd(sphere_3, sphere_3, frame, float_to_bits(stack));
			}
			Sphere_radius(sphere_3) = radius;
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	Sphere_centre(sphere_3)[0] = Sphere_centre(sphere_2)[0];
	Sphere_centre(sphere_3)[1] = Sphere_centre(sphere_2)[1];
	Sphere_centre(sphere_3)[2] = Sphere_centre(sphere_2)[2];
	Sphere_radius(sphere_3) = Sphere_radius(sphere_2);
	g_esp = g_esp + 0xCu;
}

/* Compares two spheres from their center floats at offsets 0/4/8 and radius at offset 0xC, returning 0
   when the squared center distance exceeds the squared sum of the radii, 2 when one sphere contains the
   other, and 1 when they overlap. */
uint32_t SphereIntersectClassify(uint32_t sphere_a, uint32_t sphere_b)
{
	uint32_t difference_ptr = 0, difference_ptr_2 = 0, difference_ptr_3 = 0, frame = 0, sphere = 0, sphere_2 = 0, sphere_3 = 0;
	float stack = 0;
	double f0 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	sphere = sphere_a;
	sphere_2 = sphere_b;
	difference_ptr_3 = frame;
	y = x87_round((double)Sphere_centre(sphere)[1] - (double)Sphere_centre(sphere_2)[1]);
	t1 = x87_round((double)Sphere_centre(sphere)[2] - (double)Sphere_centre(sphere_2)[2]);
	Vector3_x(difference_ptr_3) = (float)x87_round((double)Sphere_centre(sphere)[0] - (double)Sphere_centre(sphere_2)[0]);
	Vector3_y(difference_ptr_3) = (float)y;
	Vector3_z(difference_ptr_3) = (float)t1;
	difference_ptr = frame;
	difference_ptr_2 = frame;
	t2 = x87_round((double)Vector3_z(difference_ptr) * (double)Vector3_z(difference_ptr_2));
	stack = (float)x87_round(t2 + x87_round(x87_round((double)Vector3_y(difference_ptr) * (double)Vector3_y(difference_ptr_2)) + x87_round((double)Vector3_x(difference_ptr) * (double)Vector3_x(difference_ptr_2))));
	sphere_3 = sphere_b;
	sphere_2 = sphere_a;
	f0 = x87_round((double)Sphere_radius(sphere_3) + (double)Sphere_radius(sphere_2));
	if (stack > x87_round(f0 * f0))
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	f0 = x87_round((double)Sphere_radius(sphere_2) - (double)Sphere_radius(sphere_3));
	if (!(f0 >= 0.0f) || !(stack <= x87_round(f0 * f0)))
	{
		g_esp = g_esp + 0xCu;
		return 1u;
	}
	g_esp = g_esp + 0xCu;
	return 2u;
}

typedef volatile struct
{
	uint32_t at_0;
	float at_4[2];
} BoundingBoxTransformByMatrix_Locals;

/* When the input box has min greater than max on every axis it fills the output with +/-FLT_MAX,
   otherwise it calls BoxGetCorners to get the box corners, transforms all eight corners by the matrix
   and translation and writes the min/max of the results to the output box. */
uint32_t BoundingBoxTransformByMatrix(uint32_t result, uint32_t box, uint32_t rotation, uint32_t position)
{
	BoundingBoxTransformByMatrix_Locals *local = NULL;
	uint32_t corner_ptr = 0, corners_left = 0, frame = 0, level_box = 0, level_box_2 = 0, level_box_3 = 0, matrix3x3 = 0, result_2 = 0, transformed_ptr = 0, vector3 = 0;
	uint32_t transformed_ptr_2 = 0;
	uint32_t t2 = 0;
	double y = 0, t1 = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (BoundingBoxTransformByMatrix_Locals *)XBOX_PTR(frame);
	level_box = box;
	if (!((double)LevelBox_min_x(level_box) > (double)LevelBox_max_x(level_box)) || !((double)LevelBox_min_y(level_box) > (double)LevelBox_max_y(level_box)) || !((double)LevelBox_min_z(level_box) > (double)LevelBox_max_z(level_box)))
	{
		BoxGetCorners(frame + 0xCu, level_box);
		level_box_3 = result;
		LevelBox_min_x(level_box_3) = 3.4028235e+38f;
		LevelBox_min_y(level_box_3) = 3.4028235e+38f;
		LevelBox_min_z(level_box_3) = 3.4028235e+38f;
		LevelBox_max_x(level_box_3) = -3.4028235e+38f;
		LevelBox_max_y(level_box_3) = -3.4028235e+38f;
		LevelBox_max_z(level_box_3) = -3.4028235e+38f;
		transformed_ptr_2 = frame;
		corner_ptr = frame + 0xCu;
		corners_left = 8u;
		do
		{
			transformed_ptr = transformed_ptr_2;
			matrix3x3 = rotation;
			result_2 = corner_ptr;
			vector3 = position;
			y = x87_round(x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) * FLOAT_AT(result_2)) + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * FLOAT_AT(result_2 + 4u)) + x87_round((double)Matrix3x3_yz(matrix3x3) * FLOAT_AT(result_2 + 8u)))) + (double)Vector3_y(vector3));
			t1 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(matrix3x3) * FLOAT_AT(result_2)) + x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * FLOAT_AT(result_2 + 4u)) + x87_round((double)Matrix3x3_zz(matrix3x3) * FLOAT_AT(result_2 + 8u)))) + (double)Vector3_z(vector3));
			Vector3_x(transformed_ptr) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(matrix3x3) * FLOAT_AT(result_2)) + x87_round(x87_round((double)Matrix3x3_xy(matrix3x3) * FLOAT_AT(result_2 + 4u)) + x87_round((double)Matrix3x3_xz(matrix3x3) * FLOAT_AT(result_2 + 8u)))) + (double)Vector3_x(vector3));
			Vector3_y(transformed_ptr) = (float)y;
			Vector3_z(transformed_ptr) = (float)t1;
			if (x87_float(local->at_0) < (double)LevelBox_min_x(level_box_3))
			{
				result_2 = local->at_0;
				LevelBox_min_x_BITS(level_box_3) = result_2;
			}
			if ((double)local->at_4[0] < (double)LevelBox_min_y(level_box_3))
				LevelBox_min_y(level_box_3) = local->at_4[0];
			if ((double)local->at_4[1] < (double)LevelBox_min_z(level_box_3))
				LevelBox_min_z(level_box_3) = local->at_4[1];
			if (x87_float(local->at_0) > (double)LevelBox_max_x(level_box_3))
			{
				result_2 = local->at_0;
				LevelBox_max_x_BITS(level_box_3) = result_2;
			}
			if ((double)local->at_4[0] > (double)LevelBox_max_y(level_box_3))
				LevelBox_max_y(level_box_3) = local->at_4[0];
			if ((double)local->at_4[1] > (double)LevelBox_max_z(level_box_3))
				LevelBox_max_z(level_box_3) = local->at_4[1];
			t2 = corners_left;
			corners_left = t2 - 1u;
			corner_ptr += 0xCu;
		} while (t2 != 1u);
		g_esp = g_esp + 0x6Cu;
		return result_2;
	}
	level_box_2 = result;
	LevelBox_min_x(level_box_2) = 3.4028235e+38f;
	LevelBox_min_y(level_box_2) = 3.4028235e+38f;
	LevelBox_min_z(level_box_2) = 3.4028235e+38f;
	LevelBox_max_x(level_box_2) = -3.4028235e+38f;
	LevelBox_max_y(level_box_2) = -3.4028235e+38f;
	LevelBox_max_z(level_box_2) = -3.4028235e+38f;
	g_esp = g_esp + 0x6Cu;
	return 0xFF7FFFFFu;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	uint32_t at_C;
	uint32_t corner_ptr;
	uint32_t at_14;
	uint8_t gap_18[12];
	uint32_t at_24;
} BoundingBoxTransformToLocal_Locals;

/* When the input box has min greater than max on every axis it fills the output with +/-FLT_MAX,
   otherwise it calls BoxGetCorners to get the box corners, subtracts the point and multiplies each
   corner by the matrix to bring them into local space and writes the min/max of the results to the
   output box. */
uint32_t BoundingBoxTransformToLocal(uint32_t result, uint32_t box, uint32_t rotation, uint32_t position)
{
	BoundingBoxTransformToLocal_Locals *local = NULL;
	uint32_t corner_ptr = 0, corner_ptr_2 = 0, corners_left = 0, eax = 0, frame = 0, level_box = 0, level_box_2 = 0, level_box_3 = 0, matrix3x3 = 0, relative_ptr = 0, relative_ptr_2 = 0, result_2 = 0, vector3 = 0;
	uint32_t t7 = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x88u;
	frame = g_esp;
	local = (BoundingBoxTransformToLocal_Locals *)XBOX_PTR(frame);
	level_box = box;
	if (!((double)LevelBox_min_x(level_box) > (double)LevelBox_max_x(level_box)) || !((double)LevelBox_min_y(level_box) > (double)LevelBox_max_y(level_box)) || !((double)LevelBox_min_z(level_box) > (double)LevelBox_max_z(level_box)))
	{
		BoxGetCorners(frame + 0x28u, level_box);
		level_box_3 = result;
		LevelBox_min_x(level_box_3) = 3.4028235e+38f;
		LevelBox_min_y(level_box_3) = 3.4028235e+38f;
		LevelBox_min_z(level_box_3) = 3.4028235e+38f;
		LevelBox_max_x(level_box_3) = -3.4028235e+38f;
		LevelBox_max_y(level_box_3) = -3.4028235e+38f;
		LevelBox_max_z(level_box_3) = -3.4028235e+38f;
		local->at_24 = frame + 0x18u;
		local->at_14 = frame + 0x18u;
		local->at_C = frame;
		corner_ptr = frame + 0x28u;
		corners_left = 8u;
		do
		{
			local->corner_ptr = corner_ptr;
			corner_ptr_2 = local->corner_ptr;
			vector3 = position;
			relative_ptr_2 = local->at_24;
			y = x87_round((double)Vector3_y(corner_ptr_2) - (double)Vector3_y(vector3));
			t1 = x87_round((double)Vector3_z(corner_ptr_2) - (double)Vector3_z(vector3));
			Vector3_x(relative_ptr_2) = (float)x87_round((double)Vector3_x(corner_ptr_2) - (double)Vector3_x(vector3));
			Vector3_y(relative_ptr_2) = (float)y;
			Vector3_z(relative_ptr_2) = (float)t1;
			eax = local->at_C;
			matrix3x3 = rotation;
			relative_ptr = local->at_14;
			t2 = x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Vector3_z(relative_ptr));
			t3 = x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Vector3_z(relative_ptr));
			f1 = x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yy(matrix3x3) * (double)Vector3_y(relative_ptr)) + x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Vector3_x(relative_ptr))));
			t4 = x87_round((double)Matrix3x3_zz(matrix3x3) * (double)Vector3_z(relative_ptr));
			t5 = x87_round(t4 + x87_round(x87_round((double)Matrix3x3_yz(matrix3x3) * (double)Vector3_y(relative_ptr)) + x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Vector3_x(relative_ptr))));
			MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Vector3_y(relative_ptr)) + x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Vector3_x(relative_ptr))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			if (x87_float(local->at_0[0].u) < (double)LevelBox_min_x(level_box_3))
				LevelBox_min_x(level_box_3) = local->at_0[0].f;
			if (x87_float(local->at_0[1].u) < (double)LevelBox_min_y(level_box_3))
			{
				eax = local->at_0[1].u;
				LevelBox_min_y_BITS(level_box_3) = eax;
			}
			if (x87_float(local->at_0[2].u) < (double)LevelBox_min_z(level_box_3))
				LevelBox_min_z(level_box_3) = local->at_0[2].f;
			if (x87_float(local->at_0[0].u) > (double)LevelBox_max_x(level_box_3))
			{
				eax = local->at_0[0].u;
				LevelBox_max_x_BITS(level_box_3) = eax;
			}
			if (x87_float(local->at_0[1].u) > (double)LevelBox_max_y(level_box_3))
				LevelBox_max_y(level_box_3) = local->at_0[1].f;
			f0 = x87_float(local->at_0[2].u);
			t6 = (double)LevelBox_max_z(level_box_3);
			result_2 = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
			if (f0 > t6)
			{
				result_2 = local->at_0[2].u;
				LevelBox_max_z_BITS(level_box_3) = result_2;
			}
			t7 = corners_left;
			corners_left = t7 - 1u;
			corner_ptr += 0xCu;
		} while (t7 != 1u);
		g_esp = g_esp + 0x88u;
		return result_2;
	}
	level_box_2 = result;
	LevelBox_min_x(level_box_2) = 3.4028235e+38f;
	LevelBox_min_y(level_box_2) = 3.4028235e+38f;
	LevelBox_min_z(level_box_2) = 3.4028235e+38f;
	LevelBox_max_x(level_box_2) = -3.4028235e+38f;
	LevelBox_max_y(level_box_2) = -3.4028235e+38f;
	LevelBox_max_z(level_box_2) = -3.4028235e+38f;
	g_esp = g_esp + 0x88u;
	return level_box_2;
}

/* Intersects the line through arg2 and arg3 with the plane arg1 (normal in the first three floats,
   distance in the fourth), writing the intersection point into arg0 and returning 0 when the line is
   parallel to the plane and 1 otherwise. */
uint32_t LinePlaneIntersect(uint32_t intersection, uint32_t plane, uint32_t start, uint32_t end)
{
	uint32_t plane_2 = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	float stack = 0, stack_8 = 0;
	double f0 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	plane_2 = plane;
	vector3_2 = start;
	stack_8 = (float)x87_round(x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(vector3_2))));
	plane_2 = plane;
	vector3_2 = end;
	f0 = x87_round((double)(float)x87_round(x87_round((double)Plane_normal(plane_2)[2] * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Plane_normal(plane_2)[1] * (double)Vector3_y(vector3_2)) + x87_round((double)Plane_normal(plane_2)[0] * (double)Vector3_x(vector3_2)))) - stack_8);
	if (f0 == 0.0f)
		return 0u;
	stack = (float)x87_round(x87_round((double)Plane_distance(plane) - stack_8) / f0);
	vector3 = end;
	vector3_2 = start;
	vector3_3 = intersection;
	y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)y;
	Vector3_z(vector3_3) = (float)t1;
	vector3 = intersection;
	vector3_3 = intersection;
	y = x87_round((double)Vector3_y(vector3) * stack);
	t2 = x87_round((double)Vector3_z(vector3) * stack);
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) * stack);
	Vector3_y(vector3_3) = (float)y;
	Vector3_z(vector3_3) = (float)t2;
	vector3 = intersection;
	vector3_2 = start;
	vector3_3 = intersection;
	y = x87_round((double)Vector3_y(vector3) + (double)Vector3_y(vector3_2));
	t3 = x87_round((double)Vector3_z(vector3) + (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)x87_round((double)Vector3_x(vector3) + (double)Vector3_x(vector3_2));
	Vector3_y(vector3_3) = (float)y;
	Vector3_z(vector3_3) = (float)t3;
	return 1u;
}

/* For each of six 16-byte plane equations it transforms the normal with Matrix3x3MultiplyVector and sets
   the new distance to the dot product of the transformed normal with arg3 plus the source plane's
   distance. */
void PlaneSetTransform(uint32_t new_planes, uint32_t planes, uint32_t rotation, uint32_t position)
{
	uint32_t matrix3x3 = 0, new_plane_ptr = 0, new_plane_ptr_2 = 0, new_plane_ptr_3 = 0, normal_ptr = 0, plane_3 = 0, plane_ptr = 0, vector3 = 0;
	uint32_t new_planes_2 = 0, new_plane_ptr_4 = 0;
	float stack_1FFFFC = 0;
	double distance = 0;

	new_planes_2 = new_planes;
	matrix3x3 = rotation;
	plane_ptr = planes;
	new_plane_ptr = new_planes;
	Matrix3x3MultiplyVector(new_plane_ptr, matrix3x3, plane_ptr);
	plane_3 = new_planes_2;
	vector3 = position;
	stack_1FFFFC = (float)x87_round(x87_round((double)Plane_normal(plane_3)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(plane_3)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(plane_3)[0] * (double)Vector3_x(vector3))));
	new_plane_ptr_3 = new_plane_ptr + 0x10u;
	Plane_distance(new_plane_ptr) = (float)x87_round(stack_1FFFFC + (double)Plane_distance(plane_ptr));
	new_plane_ptr_4 = new_plane_ptr_3;
	Matrix3x3MultiplyVector(new_plane_ptr_3, matrix3x3, plane_ptr + 0x10u);
	normal_ptr = new_plane_ptr_4;
	vector3 = position;
	stack_1FFFFC = (float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(vector3))));
	new_plane_ptr_2 = new_plane_ptr_4;
	new_plane_ptr_3 = new_plane_ptr + 0x20u;
	new_plane_ptr_4 = new_plane_ptr_3;
	Plane_distance(new_plane_ptr_2) = (float)x87_round(stack_1FFFFC + FLOAT_AT(plane_ptr + 0x1Cu));
	Matrix3x3MultiplyVector(new_plane_ptr_3, matrix3x3, plane_ptr + 0x20u);
	normal_ptr = new_plane_ptr_4;
	vector3 = position;
	Plane_distance(new_plane_ptr_4) = (float)x87_round((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(vector3)))) + FLOAT_AT(plane_ptr + 0x2Cu));
	new_plane_ptr_3 = new_plane_ptr + 0x30u;
	new_plane_ptr_4 = new_plane_ptr_3;
	Matrix3x3MultiplyVector(new_plane_ptr_3, matrix3x3, plane_ptr + 0x30u);
	normal_ptr = new_plane_ptr_4;
	vector3 = position;
	stack_1FFFFC = (float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(vector3))));
	new_plane_ptr_3 = new_plane_ptr + 0x40u;
	Plane_distance(new_plane_ptr_4) = (float)x87_round(stack_1FFFFC + FLOAT_AT(plane_ptr + 0x3Cu));
	new_plane_ptr_4 = new_plane_ptr_3;
	Matrix3x3MultiplyVector(new_plane_ptr_3, matrix3x3, plane_ptr + 0x40u);
	normal_ptr = new_plane_ptr_4;
	vector3 = position;
	distance = x87_round((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(vector3)))) + FLOAT_AT(plane_ptr + 0x4Cu));
	plane_ptr += 0x50u;
	Plane_distance(new_plane_ptr_4) = (float)distance;
	new_plane_ptr += 0x50u;
	Matrix3x3MultiplyVector(new_plane_ptr, matrix3x3, plane_ptr);
	normal_ptr = new_plane_ptr;
	vector3 = position;
	Plane_distance(new_plane_ptr) = (float)x87_round((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(vector3)))) + (double)Plane_distance(plane_ptr));
}

/* For each of six plane equations it subtracts the dot product of the source normal with arg3 from the
   source distance and transforms the normal with Matrix3x3MultiplyVectorTransposed, returning the last
   multiply's first output. */
uint32_t PlaneSetTransformInverse(uint32_t new_planes, uint32_t planes, uint32_t rotation, uint32_t position)
{
	uint32_t ignored = 0, ignored_2 = 0, matrix3x3 = 0, new_plane_ptr = 0, out_vector = 0, plane = 0, plane_2 = 0, plane_3 = 0, source_normal_ptr = 0, source_plane_ptr = 0, vector3 = 0;

	plane = planes;
	vector3 = position;
	plane_2 = planes;
	matrix3x3 = rotation;
	plane_3 = new_planes;
	Plane_distance(plane_3) = (float)x87_round((double)Plane_distance(plane_2) - (float)x87_round(x87_round((double)Plane_normal(plane)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(plane)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(plane)[0] * (double)Vector3_x(vector3)))));
	Matrix3x3MultiplyVectorTransposed(plane_3, matrix3x3, plane_2, &ignored, &ignored_2);
	source_plane_ptr = plane_2 + 0x10u;
	new_plane_ptr = plane_3 + 0x10u;
	source_normal_ptr = source_plane_ptr;
	vector3 = position;
	Plane_distance(new_plane_ptr) = (float)x87_round((double)Plane_distance(source_plane_ptr) - (float)x87_round(x87_round((double)Plane_normal(source_normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(source_normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(source_normal_ptr)[0] * (double)Vector3_x(vector3)))));
	Matrix3x3MultiplyVectorTransposed(new_plane_ptr, matrix3x3, source_plane_ptr, &ignored, &ignored_2);
	source_plane_ptr = plane_2 + 0x20u;
	new_plane_ptr = plane_3 + 0x20u;
	source_normal_ptr = source_plane_ptr;
	vector3 = position;
	Plane_distance(new_plane_ptr) = (float)x87_round((double)Plane_distance(source_plane_ptr) - (float)x87_round(x87_round((double)Plane_normal(source_normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(source_normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(source_normal_ptr)[0] * (double)Vector3_x(vector3)))));
	Matrix3x3MultiplyVectorTransposed(new_plane_ptr, matrix3x3, source_plane_ptr, &ignored, &ignored_2);
	source_plane_ptr = plane_2 + 0x30u;
	new_plane_ptr = plane_3 + 0x30u;
	source_normal_ptr = source_plane_ptr;
	vector3 = position;
	Plane_distance(new_plane_ptr) = (float)x87_round((double)Plane_distance(source_plane_ptr) - (float)x87_round(x87_round((double)Plane_normal(source_normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(source_normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(source_normal_ptr)[0] * (double)Vector3_x(vector3)))));
	Matrix3x3MultiplyVectorTransposed(new_plane_ptr, matrix3x3, source_plane_ptr, &ignored, &ignored_2);
	source_plane_ptr = plane_2 + 0x40u;
	new_plane_ptr = plane_3 + 0x40u;
	source_normal_ptr = source_plane_ptr;
	vector3 = position;
	Plane_distance(new_plane_ptr) = (float)x87_round((double)Plane_distance(source_plane_ptr) - (float)x87_round(x87_round((double)Plane_normal(source_normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(source_normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(source_normal_ptr)[0] * (double)Vector3_x(vector3)))));
	Matrix3x3MultiplyVectorTransposed(new_plane_ptr, matrix3x3, source_plane_ptr, &ignored, &ignored_2);
	source_plane_ptr = plane_2 + 0x50u;
	new_plane_ptr = plane_3 + 0x50u;
	source_normal_ptr = source_plane_ptr;
	vector3 = position;
	Plane_distance(new_plane_ptr) = (float)x87_round((double)Plane_distance(source_plane_ptr) - (float)x87_round(x87_round((double)Plane_normal(source_normal_ptr)[2] * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Plane_normal(source_normal_ptr)[1] * (double)Vector3_y(vector3)) + x87_round((double)Plane_normal(source_normal_ptr)[0] * (double)Vector3_x(vector3)))));
	Matrix3x3MultiplyVectorTransposed(new_plane_ptr, matrix3x3, source_plane_ptr, &out_vector, &ignored_2);
	return out_vector;
}

/* Tests a point (arg1, with radius in its fourth float) against the six 16-byte rows at arg0, skipping
   rows whose bit is set in arg2, returning 0 if the point lies beyond any row's fourth float and
   otherwise the mask of rows the point is fully on the positive side of; the six rows are read as plane
   normal plus distance, which is an inference from the dot products and the 0x7F mask check, not stated
   by the code. */
uint32_t PlaneSetClassifySphere(uint32_t planes, uint32_t sphere, uint32_t skip_mask)
{
	uint32_t i = 0, inside_mask = 0, normal_ptr = 0, plane_bit = 0, plane_ptr = 0, sphere_2 = 0;
	float stack_1FFFF8 = 0;
	double distance = 0, t1 = 0;

	inside_mask = skip_mask;
	plane_bit = 1u;
	if (inside_mask == 0x7Fu)
		return inside_mask;
	i = 0u;
	plane_ptr = planes;
	for (;;)
	{
		if ((inside_mask & plane_bit) == 0u)
		{
			normal_ptr = plane_ptr;
			sphere_2 = sphere;
			t1 = x87_round((double)Plane_normal(normal_ptr)[2] * (double)Sphere_centre(sphere_2)[2]);
			stack_1FFFF8 = (float)x87_round(t1 + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Sphere_centre(sphere_2)[1]) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Sphere_centre(sphere_2)[0])));
			distance = (double)Plane_distance(plane_ptr);
			sphere_2 = sphere;
			if (x87_round(stack_1FFFF8 + (double)Sphere_radius(sphere_2)) < distance)
				break;
			if (x87_round(stack_1FFFF8 - (double)Sphere_radius(sphere_2)) >= distance)
				inside_mask |= plane_bit;
		}
		i++;
		plane_ptr += 0x10u;
		plane_bit = plane_bit << 1;
		if ((int32_t)i >= 6)
			return inside_mask;
	}
	return 0u;
}

/* Walks the six 16-byte plane equations, calling BoxGetCornersByDirection for each and comparing a
   corner's dot product against the plane's distance to accumulate a bitmask returned in eax (0 when the
   box lies outside a plane). */
uint32_t BoxTestPlanes(uint32_t planes, uint32_t box, uint32_t skip_mask)
{
	uint32_t corner_ptr = 0, frame = 0, normal_ptr = 0, plane_bit = 0, plane_ptr = 0, planes_end = 0;
	uint32_t skip_mask_2 = 0, box_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	box_2 = box;
	skip_mask_2 = skip_mask;
	plane_ptr = planes;
	planes_end = plane_ptr + 0x60u;
	plane_bit = 1u;
	if (plane_ptr == planes_end)
	{
		g_esp = g_esp + 0x18u;
		return skip_mask_2;
	}
	for (;;)
	{
		if ((skip_mask_2 & plane_bit) == 0u)
		{
			BoxGetCornersByDirection(box_2, plane_ptr, frame, frame + 0xCu);
			normal_ptr = plane_ptr;
			corner_ptr = frame;
			if (!((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(corner_ptr)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(corner_ptr)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(corner_ptr)))) >= (double)Plane_distance(plane_ptr)))
			{
				normal_ptr = plane_ptr;
				corner_ptr = frame + 0xCu;
				if ((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(corner_ptr)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(corner_ptr)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(corner_ptr)))) < (double)Plane_distance(plane_ptr))
					break;
			}
			else
				skip_mask_2 = skip_mask_2 | plane_bit;
		}
		plane_bit = plane_bit << 1;
		plane_ptr += 0x10u;
		if (plane_ptr == planes_end)
		{
			g_esp = g_esp + 0x18u;
			return skip_mask_2;
		}
	}
	g_esp = g_esp + 0x18u;
	return 0u;
}

/* Classifies a box against six 16-byte planes: for each plane it takes the box corners from
   BoxGetCornersByDirection and compares the corner dot products with the plane's distance, returning 0
   if the box lies behind a plane, 1 if it straddles one, and 2 if it is in front of every plane. */
uint32_t BoxClassifyAgainstPlanes(uint32_t planes, uint32_t box)
{
	uint32_t corner_ptr = 0, frame = 0, normal_ptr = 0, plane_ptr = 0, planes_end = 0, straddles_plane = 0;
	uint32_t corner_ptr_2 = 0, box_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	box_2 = box;
	plane_ptr = planes;
	planes_end = plane_ptr + 0x60u;
	straddles_plane = 0u;
	if (plane_ptr == planes_end)
	{
		g_esp = g_esp + 0x18u;
		return (straddles_plane == 0u) + 1u;
	}
	corner_ptr_2 = frame;
	for (;;)
	{
		BoxGetCornersByDirection(box_2, plane_ptr, frame, frame + 0xCu);
		normal_ptr = plane_ptr;
		corner_ptr = corner_ptr_2;
		if ((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(corner_ptr)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(corner_ptr)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(corner_ptr)))) < (double)Plane_distance(plane_ptr))
		{
			normal_ptr = plane_ptr;
			corner_ptr = frame + 0xCu;
			if ((float)x87_round(x87_round((double)Plane_normal(normal_ptr)[2] * (double)Vector3_z(corner_ptr)) + x87_round(x87_round((double)Plane_normal(normal_ptr)[1] * (double)Vector3_y(corner_ptr)) + x87_round((double)Plane_normal(normal_ptr)[0] * (double)Vector3_x(corner_ptr)))) < (double)Plane_distance(plane_ptr))
				break;
			straddles_plane = 1u;
		}
		plane_ptr += 0x10u;
		if (plane_ptr == planes_end)
		{
			g_esp = g_esp + 0x18u;
			return (straddles_plane == 0u) + 1u;
		}
	}
	g_esp = g_esp + 0x18u;
	return 0u;
}

/* Expands the bounding box at edx to include the box at ecx by comparing each float component and
   copying the smaller minimums and larger maximums. */
uint32_t BoxAddPoint(uint32_t eax, uint32_t vector3, uint32_t level_box)
{
	double z = 0, t1 = 0;

	if ((double)Vector3_x(vector3) < (double)LevelBox_min_x(level_box))
	{
		eax = Vector3_x_BITS(vector3);
		LevelBox_min_x_BITS(level_box) = eax;
	}
	if ((double)Vector3_y(vector3) < (double)LevelBox_min_y(level_box))
	{
		eax = Vector3_y_BITS(vector3);
		LevelBox_min_y_BITS(level_box) = eax;
	}
	if ((double)Vector3_z(vector3) < (double)LevelBox_min_z(level_box))
	{
		eax = Vector3_z_BITS(vector3);
		LevelBox_min_z_BITS(level_box) = eax;
	}
	if ((double)Vector3_x(vector3) > (double)LevelBox_max_x(level_box))
	{
		eax = Vector3_x_BITS(vector3);
		LevelBox_max_x_BITS(level_box) = eax;
	}
	if ((double)Vector3_y(vector3) > (double)LevelBox_max_y(level_box))
	{
		eax = Vector3_y_BITS(vector3);
		LevelBox_max_y_BITS(level_box) = eax;
	}
	z = (double)Vector3_z(vector3);
	t1 = (double)LevelBox_max_z(level_box);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(z, t1, 0u);
	if (z > t1)
		LevelBox_max_z(level_box) = Vector3_z(vector3);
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
	g_eax = BoxGetCornersByDirection(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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
	FileReadBox(ARG32(0), ARG32(1));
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
	g_eax = BoxClassifyAgainstPlanes(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void BoxAddPoint_entry(void)
{
	g_eax = BoxAddPoint(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}
