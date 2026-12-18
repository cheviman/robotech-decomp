/**
 *    Name:        engine/camera.c
 *    Description: the engine's cameras: their view, projection and frustum
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Allocates a zeroed Camera with an identity rotation and the time it was made. */
uint32_t CameraCreate(void)
{
	uint32_t camera = 0;

	if ((uint32_t)CameraNotYetCreated != 0u)
		CameraNotYetCreated = 0u;
	x86_call(crt_calloc, 0x00112DCEu, 2, 1u, 0x2F0u);
	camera = g_eax;
	Camera_position(camera)[0] = 0.0f;
	Camera_position(camera)[1] = 0.0f;
	Camera_position(camera)[2] = 0.0f;
	Matrix3x3_xy(Camera_rotation_VA(camera)) = 0.0f;
	Matrix3x3_xz(Camera_rotation_VA(camera)) = 0.0f;
	Matrix3x3_yx(Camera_rotation_VA(camera)) = 0.0f;
	Matrix3x3_yz(Camera_rotation_VA(camera)) = 0.0f;
	Matrix3x3_zx(Camera_rotation_VA(camera)) = 0.0f;
	Matrix3x3_zy(Camera_rotation_VA(camera)) = 0.0f;
	Camera_near_plane(camera) = 0.0f;
	Camera_far_plane(camera) = 0.0f;
	Matrix3x3_xx(Camera_rotation_VA(camera)) = 1.0;
	Matrix3x3_yy(Camera_rotation_VA(camera)) = 1.0;
	Matrix3x3_zz(Camera_rotation_VA(camera)) = 1.0;
	Camera_time(camera) = vcGameTime;
	return camera;
}

/* Frees a camera and the buffers of its two draw lists. */
uint32_t CameraFree(uint32_t eax, uint32_t camera)
{
	uint32_t camera_2 = 0;

	camera_2 = camera;
	if (camera_2 != 0u)
	{
		x86_call(crt_free, 0x00112E35u, 1, Camera_first_list_records(camera_2));
		x86_call(crt_free, 0x00112E41u, 1, Camera_second_list_records(camera_2));
		x86_call(crt_free, 0x00112E4Du, 1, Camera_first_list_sorted(camera_2));
		x86_call(crt_free, 0x00112E59u, 1, Camera_second_list_sorted(camera_2));
		x86_call(crt_free, 0x00112E5Fu, 1, camera_2);
		eax = g_eax;
	}
	return eax;
}

/* Copies a camera's position, rotation, projection matrix and frustum planes to another; GameFrameRender
   copies the first player's camera into the one it renders with. */
void CameraCopy(uint32_t camera, uint32_t source)
{
	uint32_t camera_2 = 0, camera_3 = 0;

	camera_2 = source;
	camera_3 = camera;
	Camera_position(camera_3)[0] = Camera_position(camera_2)[0];
	Camera_position(camera_3)[1] = Camera_position(camera_2)[1];
	Camera_position(camera_3)[2] = Camera_position(camera_2)[2];
	Matrix3x3_xx(Camera_rotation_VA(camera_3)) = Matrix3x3_xx(Camera_rotation_VA(camera_2));
	Matrix3x3_xy(Camera_rotation_VA(camera_3)) = Matrix3x3_xy(Camera_rotation_VA(camera_2));
	Matrix3x3_xz(Camera_rotation_VA(camera_3)) = Matrix3x3_xz(Camera_rotation_VA(camera_2));
	Matrix3x3_yx(Camera_rotation_VA(camera_3)) = Matrix3x3_yx(Camera_rotation_VA(camera_2));
	Matrix3x3_yy(Camera_rotation_VA(camera_3)) = Matrix3x3_yy(Camera_rotation_VA(camera_2));
	Matrix3x3_yz(Camera_rotation_VA(camera_3)) = Matrix3x3_yz(Camera_rotation_VA(camera_2));
	Matrix3x3_zx(Camera_rotation_VA(camera_3)) = Matrix3x3_zx(Camera_rotation_VA(camera_2));
	Matrix3x3_zy(Camera_rotation_VA(camera_3)) = Matrix3x3_zy(Camera_rotation_VA(camera_2));
	Matrix3x3_zz(Camera_rotation_VA(camera_3)) = Matrix3x3_zz(Camera_rotation_VA(camera_2));
	x86_rep_movs32(camera_3 + 0x1D0u, camera_2 + 0x1D0u, 0x10u);
	ProjectionFrustumCopy(camera_3 + 0x30u, camera_2 + 0x30u);
}

/* Quicksorts the camera's second draw list by DrawRecord.sort_order and then by depth, the greatest
   first. */
uint32_t DrawListSortByDepth(uint32_t array, uint32_t low, uint32_t high)
{
	uint32_t array_2 = 0, boundary_record = 0, high_2 = 0, low_2 = 0, lower = 0, moved_record = 0, moved_record_2 = 0, pivot = 0, pivot_order = 0, record = 0, scan_slot = 0, sort_order = 0, swap_slot = 0, top_record = 0, upper = 0;
	uint32_t pivot_2 = 0, low_4 = 0, high_3 = 0, low_3 = 0;

	low_3 = low;
	high_3 = high;
	low_2 = low;
	high_2 = high;
	if ((int32_t)high_2 <= (int32_t)low_2)
		return low_2;
	array_2 = array;
	do
	{
		upper = high_2 + 1u;
		pivot_2 = MEM32(array_2 + ((int32_t)(low_2 + high_2) >> 1) * 4u);
		low_4 = low_2;
		lower = low_2 - 1u;
		if ((int32_t)low_2 < (int32_t)upper)
		{
			scan_slot = array_2 + low_2 * 4u;
			do
			{
				record = MEM32(scan_slot);
				sort_order = MEM32(record + 0x4Cu);
				pivot_order = MEM32(pivot_2 + 0x4Cu);
				if (sort_order < pivot_order)
				{
					boundary_record = MEM32(array_2 + lower * 4u + 4u);
					swap_slot = scan_slot;
					scan_slot += 4u;
					lower++;
					low_4 = low_4 + 1u;
					moved_record_2 = MEM32(swap_slot);
					MEM32(swap_slot) = boundary_record;
					MEM32(array_2 + lower * 4u) = moved_record_2;
				}
				else if (pivot_order < sort_order)
				{
					top_record = MEM32(array_2 + upper * 4u - 4u);
					moved_record = MEM32(scan_slot);
					upper--;
					MEM32(scan_slot) = top_record;
					MEM32(array_2 + upper * 4u) = moved_record;
				}
				else
				{
					pivot = pivot_2;
					if (FLOAT_AT(record + 0x50u) < FLOAT_AT(pivot + 0x50u))
					{
						top_record = MEM32(array_2 + upper * 4u - 4u);
						moved_record = MEM32(scan_slot);
						upper--;
						MEM32(scan_slot) = top_record;
						MEM32(array_2 + upper * 4u) = moved_record;
					}
					else if (!(FLOAT_AT(record + 0x50u) > FLOAT_AT(pivot + 0x50u)))
					{
						low_4 = low_4 + 1u;
						scan_slot += 4u;
					}
					else
					{
						boundary_record = MEM32(array_2 + lower * 4u + 4u);
						swap_slot = scan_slot;
						scan_slot += 4u;
						lower++;
						low_4 = low_4 + 1u;
						moved_record_2 = MEM32(swap_slot);
						MEM32(swap_slot) = boundary_record;
						MEM32(array_2 + lower * 4u) = moved_record_2;
					}
				}
			} while ((int32_t)low_4 < (int32_t)upper);
			low_2 = low_3;
			high_2 = high_3;
		}
		DrawListSortByDepth(array_2, low_2, lower);
		low_2 = upper;
		low_3 = low_2;
	} while ((int32_t)upper < (int32_t)high_2);
	return low_2;
}

/* Gives the camera's projection its near and far planes and its field of view in degrees: builds the
   projection and view-projection matrices (Matrix4x4Invert, Matrix4x4Multiply) and its frustum
   (ProjectionFrustumBuild) from them and the camera's viewport rectangle. PlayerViewSetFieldOfView,
   PlayerCameraUpdate and PlayerViewResetFromSniper call it. */
uint32_t CameraSetProjection(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t fov_degrees)
{
	uint32_t camera_2 = 0, depth_scale = 0, frame = 0, projection_matrix = 0, result = 0, viewport_height = 0;
	uint32_t stack_1FFFF4 = 0, far_plane_2 = 0, near_plane_2 = 0;
	float half_width_2 = 0, half_height_2 = 0, stack = 0, depth_scale_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, field_of_view = 0, half_height = 0, half_width = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	near_plane_2 = near_plane;
	far_plane_2 = far_plane;
	camera_2 = camera;
	projection_matrix = camera_2 + 0x1D0u;
	f0 = x87_tan(x87_round(x87_round(x87_float(fov_degrees) * 0.017453292f) * 0.5));
	x86_rep_stos32(projection_matrix, 0u, 0x10u);
	stack_1FFFF4 = (uint32_t)Camera_viewport(camera_2)[2] - Camera_viewport(camera_2)[0];
	viewport_height = (uint32_t)Camera_viewport(camera_2)[3] - Camera_viewport(camera_2)[1];
	Camera_near_plane_BITS(camera_2) = near_plane;
	Camera_far_plane_BITS(camera_2) = far_plane;
	stack = (float)f0;
	f0 = atan2(x87_round(x87_round(x87_round(f0 * x87_float(near_plane)) / x87_round((double)(int32_t)stack_1FFFF4 / (double)(int32_t)viewport_height)) / x87_float(near_plane)), 1.0);
	f0 = x87_round(f0 + f0);
	f1 = x87_float(near_plane);
	f1 = x87_round(f1 + f1);
	f2 = x87_round(stack * f1);
	stack = (float)x87_round(x87_tan(x87_round(f0 * 0.5)) * f1);
	depth_scale_2 = (float)x87_round(x87_float(far_plane) / x87_round(x87_float(far_plane) - x87_float(near_plane)));
	t1 = f2;
	field_of_view = f0;
	f0 = t1;
	Camera_field_of_view(camera_2) = (float)field_of_view;
	depth_scale = float_to_bits(depth_scale_2);
	half_width = x87_round(0.5 * f0);
	Camera_projection_matrix_BITS(camera_2)[10] = depth_scale;
	half_width_2 = (float)half_width;
	Camera_half_width(camera_2) = (float)half_width;
	half_height = x87_round(stack * 0.5);
	half_height_2 = (float)half_height;
	Camera_half_height(camera_2) = (float)half_height;
	f0 = x87_round(1.0 / f0);
	Camera_aspect(camera_2) = (float)x87_round(stack * f0);
	t2 = f1;
	f1 = f0;
	f0 = t2;
	MEMF(projection_matrix) = (float)x87_round(f1 * f0);
	Camera_projection_matrix(camera_2)[5] = (float)x87_round(f0 / stack);
	f0 = -x87_round(depth_scale_2 * x87_float(near_plane));
	Camera_projection_matrix(camera_2)[14] = (float)f0;
	Camera_projection_matrix(camera_2)[11] = 1.0;
	Matrix4x4Invert(depth_scale, frame, projection_matrix);
	Matrix4x4Multiply(camera_2 + 0x210u, camera_2 + 0x150u, projection_matrix);
	Matrix4x4Multiply(camera_2 + 0x250u, frame, camera_2 + 0x190u);
	result = ProjectionFrustumBuild(camera_2 + 0x30u, near_plane_2, far_plane_2, float_to_bits(-half_width_2), float_to_bits(half_width_2), float_to_bits(half_height_2), float_to_bits(-half_height_2));
	g_esp = g_esp + 0x40u;
	return result;
}

typedef volatile struct
{
	uint32_t position_x;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t at_C[5];
	uint32_t rotation_xx;
	uint32_t rotation_xy;
	uint32_t rotation_xz;
	uint32_t rotation_yx;
	uint32_t rotation_yy;
	uint32_t rotation_yz;
	uint32_t rotation_zx;
	uint32_t rotation_zy;
	uint32_t rotation_zz;
} CameraBuildViewProjectionMatrices_Locals;

/* Puts a camera at a position with a rotation and rebuilds from them its view, world, view-projection
   and inverse matrices, its frustum planes in the world and its forward. */
uint32_t CameraBuildViewProjectionMatrices(uint32_t camera, uint32_t orientation, uint32_t position)
{
	CameraBuildViewProjectionMatrices_Locals *local = NULL;
	uint32_t camera_2 = 0, camera_3 = 0, forward_out = 0, frame = 0, matrix3x3 = 0, rotation = 0, rotation_2 = 0, vector3 = 0, z_axis = 0, zy = 0;
	uint32_t camera_4 = 0;
	float zz = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (CameraBuildViewProjectionMatrices_Locals *)XBOX_PTR(frame);
	camera_4 = camera;
	vector3 = position;
	camera_2 = camera;
	Camera_position(camera_2)[0] = Vector3_x(vector3);
	Camera_position(camera_2)[1] = Vector3_y(vector3);
	Camera_position(camera_2)[2] = Vector3_z(vector3);
	matrix3x3 = orientation;
	Matrix3x3_xx(Camera_rotation_VA(camera_2)) = Matrix3x3_xx(matrix3x3);
	Matrix3x3_xy(Camera_rotation_VA(camera_2)) = Matrix3x3_xy(matrix3x3);
	Matrix3x3_xz(Camera_rotation_VA(camera_2)) = Matrix3x3_xz(matrix3x3);
	Matrix3x3_yx(Camera_rotation_VA(camera_2)) = Matrix3x3_yx(matrix3x3);
	Matrix3x3_yy(Camera_rotation_VA(camera_2)) = Matrix3x3_yy(matrix3x3);
	Matrix3x3_yz(Camera_rotation_VA(camera_2)) = Matrix3x3_yz(matrix3x3);
	Matrix3x3_zx(Camera_rotation_VA(camera_2)) = Matrix3x3_zx(matrix3x3);
	rotation_2 = camera_2 + 0xCu;
	Matrix3x3_zy(Camera_rotation_VA(camera_2)) = Matrix3x3_zy(matrix3x3);
	Matrix3x3_zz(Camera_rotation_VA(camera_2)) = Matrix3x3_zz(matrix3x3);
	Camera_world_matrix(camera_2)[0] = Matrix3x3_xx(matrix3x3);
	Camera_world_matrix(camera_2)[1] = Matrix3x3_yx(matrix3x3);
	Camera_world_matrix(camera_2)[2] = Matrix3x3_zx(matrix3x3);
	Camera_world_matrix(camera_2)[3] = 0.0f;
	Camera_world_matrix(camera_2)[4] = Matrix3x3_xy(matrix3x3);
	Camera_world_matrix(camera_2)[5] = Matrix3x3_yy(matrix3x3);
	Camera_world_matrix(camera_2)[6] = Matrix3x3_zy(matrix3x3);
	Camera_world_matrix(camera_2)[7] = 0.0f;
	Camera_world_matrix(camera_2)[8] = Matrix3x3_xz(matrix3x3);
	Camera_world_matrix(camera_2)[9] = Matrix3x3_yz(matrix3x3);
	Camera_world_matrix(camera_2)[10] = Matrix3x3_zz(matrix3x3);
	Camera_world_matrix(camera_2)[11] = 0.0f;
	Camera_world_matrix(camera_2)[12] = Vector3_x(vector3);
	Camera_world_matrix(camera_2)[13] = Vector3_y(vector3);
	Camera_world_matrix(camera_2)[14] = Vector3_z(vector3);
	Camera_world_matrix(camera_2)[15] = 1.0;
	Camera_view_matrix(camera_2)[0] = Matrix3x3_xx(matrix3x3);
	Camera_view_matrix(camera_2)[1] = Matrix3x3_xy(matrix3x3);
	Camera_view_matrix(camera_2)[2] = Matrix3x3_xz(matrix3x3);
	Camera_view_matrix(camera_2)[3] = 0.0f;
	Camera_view_matrix(camera_2)[4] = Matrix3x3_yx(matrix3x3);
	Camera_view_matrix(camera_2)[5] = Matrix3x3_yy(matrix3x3);
	Camera_view_matrix(camera_2)[6] = Matrix3x3_yz(matrix3x3);
	Camera_view_matrix(camera_2)[7] = 0.0f;
	Camera_view_matrix(camera_2)[8] = Matrix3x3_zx(matrix3x3);
	zy = Matrix3x3_zy_BITS(matrix3x3);
	local->position_x = 0u;
	local->position_y = 0u;
	local->position_z = 0u;
	Camera_view_matrix_BITS(camera_2)[9] = zy;
	zz = Matrix3x3_zz(matrix3x3);
	Camera_view_matrix(camera_2)[11] = 0.0f;
	Camera_view_matrix(camera_2)[10] = zz;
	Camera_view_matrix(camera_2)[12] = (float)-x87_round(x87_round(x87_round((double)Matrix3x3_zx(matrix3x3) * (double)Vector3_z(vector3)) + x87_round((double)Matrix3x3_xx(matrix3x3) * (double)Vector3_x(vector3))) + x87_round((double)Matrix3x3_yx(matrix3x3) * (double)Vector3_y(vector3)));
	Camera_view_matrix(camera_2)[13] = (float)-x87_round(x87_round(x87_round((double)Matrix3x3_zy(matrix3x3) * (double)Vector3_z(vector3)) + x87_round((double)Vector3_y(vector3) * (double)Matrix3x3_yy(matrix3x3))) + x87_round((double)Matrix3x3_xy(matrix3x3) * (double)Vector3_x(vector3)));
	f0 = x87_round(x87_round((double)Matrix3x3_xz(matrix3x3) * (double)Vector3_x(vector3)) + x87_round((double)Vector3_y(vector3) * (double)Matrix3x3_yz(matrix3x3)));
	f1 = x87_round((double)Matrix3x3_zz(matrix3x3) * (double)Vector3_z(vector3));
	Camera_view_matrix(camera_2)[15] = 1.0;
	Camera_view_matrix(camera_2)[14] = (float)-x87_round(f0 + f1);
	Matrix4x4Invert(zy, frame + 0x44u, camera_2 + 0x1D0u);
	Matrix4x4Multiply(camera_2 + 0x210u, camera_2 + 0x150u, camera_2 + 0x1D0u);
	Matrix4x4Multiply(camera_2 + 0x250u, frame + 0x44u, camera_2 + 0x190u);
	PlaneSetTransform(camera_2 + 0x90u, camera_2 + 0x30u, matrix3x3, vector3);
	local->rotation_xx = 0x3F800000u;
	local->rotation_xy = 0u;
	local->rotation_xz = 0u;
	local->rotation_yx = 0u;
	local->rotation_yy = 0x3F800000u;
	local->rotation_yz = 0u;
	local->rotation_zx = 0u;
	local->rotation_zy = 0u;
	local->rotation_zz = 0x3F800000u;
	PlaneSetTransformInverse(camera_2 + 0xF0u, camera_2 + 0x90u, frame + 0x20u, frame);
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0x3F800000u;
	local->at_C[3] = 0u;
	local->at_C[4] = frame + 0xCu;
	camera_2 += 0x290u;
	forward_out = camera_2;
	rotation = rotation_2;
	z_axis = local->at_C[4];
	y = x87_round(x87_round((double)Matrix3x3_yz(rotation) * (double)Vector3_z(z_axis)) + x87_round(x87_round((double)Matrix3x3_yy(rotation) * (double)Vector3_y(z_axis)) + x87_round((double)Matrix3x3_yx(rotation) * (double)Vector3_x(z_axis))));
	t1 = x87_round(x87_round((double)Matrix3x3_zz(rotation) * (double)Vector3_z(z_axis)) + x87_round(x87_round((double)Matrix3x3_zy(rotation) * (double)Vector3_y(z_axis)) + x87_round((double)Matrix3x3_zx(rotation) * (double)Vector3_x(z_axis))));
	Vector3_x(forward_out) = (float)x87_round(x87_round((double)Matrix3x3_xz(rotation) * (double)Vector3_z(z_axis)) + x87_round(x87_round((double)Matrix3x3_xy(rotation) * (double)Vector3_y(z_axis)) + x87_round((double)Matrix3x3_xx(rotation) * (double)Vector3_x(z_axis))));
	Vector3_y(forward_out) = (float)y;
	Vector3_z(forward_out) = (float)t1;
	vector3 = camera_2;
	camera_3 = camera_4;
	MEMF(camera_2 + 0xCu) = (float)x87_round((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Camera_position(camera_3)[2]) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Camera_position(camera_3)[1]) + x87_round((double)Vector3_x(vector3) * (double)Camera_position(camera_3)[0]))) + x87_float(local->at_C[3]));
	g_esp = g_esp + 0x84u;
	return forward_out;
}

typedef volatile struct
{
	uint32_t vector3_x;
	uint32_t vector3_y;
	uint32_t vector3_z;
	uint32_t up_axis_x;
	uint32_t up_axis_y;
	uint32_t up_axis_z;
	uint32_t forward_x;
	uint32_t forward_y;
	uint32_t forward_z;
	uint32_t orientation_xx;
	uint32_t orientation_xy;
	uint32_t orientation_xz;
	uint32_t orientation_yx;
	uint32_t orientation_yy;
	uint32_t orientation_yz;
	uint32_t orientation_zx;
	uint32_t orientation_zy;
	uint32_t orientation_zz;
} CameraBuildLookAt_Locals;

/* Puts a camera at a point looking at another, with the up vector given
   (CameraBuildViewProjectionMatrices). */
void CameraBuildLookAt(uint32_t camera_object, uint32_t eye, uint32_t target, uint32_t up)
{
	CameraBuildLookAt_Locals *local = NULL;
	uint32_t forward = 0, forward_2 = 0, forward_3 = 0, forward_element = 0, frame = 0, ignored = 0, right = 0, right_2 = 0, right_element = 0, up_axis = 0, up_element = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t camera_object_2 = 0;
	double ignored64 = 0, x = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (CameraBuildLookAt_Locals *)XBOX_PTR(frame);
	camera_object_2 = camera_object;
	vector3 = target;
	vector3_2 = eye;
	forward_3 = frame + 0x18u;
	y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(forward_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(forward_3) = (float)y;
	Vector3_z(forward_3) = (float)t1;
	VectorNormalize(frame + 0x18u, &ignored, &ignored64);
	vector3 = up;
	forward_2 = frame + 0x18u;
	right_2 = frame;
	x = x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_z(forward_2)) - x87_round((double)Vector3_z(vector3) * (double)Vector3_y(forward_2)));
	y = x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_x(forward_2)) - x87_round((double)Vector3_x(vector3) * (double)Vector3_z(forward_2)));
	Vector3_z(right_2) = (float)x87_round(x87_round((double)Vector3_x(vector3) * (double)Vector3_y(forward_2)) - x87_round((double)Vector3_y(vector3) * (double)Vector3_x(forward_2)));
	Vector3_y(right_2) = (float)y;
	Vector3_x(right_2) = (float)x;
	VectorNormalize(frame, &ignored, &ignored64);
	forward = frame + 0x18u;
	right = frame;
	up_axis = frame + 0xCu;
	x = x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_z(right)) - x87_round((double)Vector3_z(forward) * (double)Vector3_y(right)));
	y = x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_x(right)) - x87_round((double)Vector3_x(forward) * (double)Vector3_z(right)));
	Vector3_z(up_axis) = (float)x87_round(x87_round((double)Vector3_x(forward) * (double)Vector3_y(right)) - x87_round((double)Vector3_y(forward) * (double)Vector3_x(right)));
	Vector3_y(up_axis) = (float)y;
	Vector3_x(up_axis) = (float)x;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	up_element = local->up_axis_x;
	forward_element = local->forward_x;
	local->orientation_xx = local->vector3_x;
	right_element = local->vector3_y;
	local->orientation_xy = up_element;
	up_element = local->up_axis_y;
	local->orientation_xz = forward_element;
	forward_element = local->forward_y;
	local->orientation_yx = right_element;
	right_element = local->vector3_z;
	local->orientation_yy = up_element;
	up_element = local->up_axis_z;
	local->orientation_yz = forward_element;
	forward_element = local->forward_z;
	local->orientation_zx = right_element;
	local->orientation_zy = up_element;
	vector3_3 = eye;
	local->orientation_zz = forward_element;
	CameraBuildViewProjectionMatrices(camera_object_2, frame + 0x24u, vector3_3);
	g_esp = g_esp + 0x48u;
}

typedef volatile struct
{
	float at_0;
	float forward_y;
	float forward_z;
	float to_point_x;
	float to_point_y;
	float to_point_z;
	float point_x;
	float point_y;
	float point_z;
	uint32_t at_24;
	float vector3_x;
	float vector3_y;
} CameraProjectToScreen_Locals;

/* Where a world point falls in the camera's viewport: x and y, or -1 and -1 when it is behind the
   camera. */
uint32_t CameraProjectToScreen(uint32_t camera, uint32_t world_point, uint32_t screen_x, uint32_t screen_y)
{
	CameraProjectToScreen_Locals *local = NULL;
	uint32_t camera_2 = 0, camera_3 = 0, forward = 0, frame = 0, ignored = 0, offset_from_bottom = 0, result = 0, to_point = 0, to_point_2 = 0, vector3 = 0, vector3_2 = 0, viewport_bottom = 0, viewport_left = 0, viewport_width = 0;
	uint32_t screen_x_2 = 0;
	float forward_y = 0, forward_z = 0, point_x = 0, point_y = 0, point_z = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (CameraProjectToScreen_Locals *)XBOX_PTR(frame);
	screen_x_2 = screen_x;
	camera_2 = camera;
	forward_y = Camera_world_matrix(camera_2)[9];
	forward_z = Camera_world_matrix(camera_2)[10];
	local->at_0 = Camera_world_matrix(camera_2)[8];
	local->forward_y = forward_y;
	local->forward_z = forward_z;
	vector3 = world_point;
	camera_3 = camera;
	to_point_2 = frame + 0xCu;
	f1 = x87_round((double)Vector3_y(vector3) - (double)Camera_position(camera_3)[1]);
	t1 = x87_round((double)Vector3_z(vector3) - (double)Camera_position(camera_3)[2]);
	local->to_point_x = (float)x87_round((double)Vector3_x(vector3) - (double)Camera_position(camera_3)[0]);
	local->to_point_y = (float)f1;
	local->to_point_z = (float)t1;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	result = frame;
	forward = result;
	to_point = frame + 0xCu;
	f0 = (float)x87_round(x87_round(FLOAT_AT(forward + 8u) * (double)local->to_point_z) + x87_round(x87_round(FLOAT_AT(forward + 4u) * (double)local->to_point_y) + x87_round(FLOAT_AT(forward) * (double)local->to_point_x)));
	t2 = 0.0f;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 < t2)
	{
		MEM32(screen_x) = 0xFFFFFFFFu;
		MEM32(screen_y) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x38u;
		return result;
	}
	vector3_2 = world_point;
	point_x = Vector3_x(vector3_2);
	point_y = Vector3_y(vector3_2);
	point_z = Vector3_z(vector3_2);
	local->point_x = point_x;
	local->point_y = point_y;
	local->point_z = point_z;
	local->at_24 = 0x3F800000u;
	Matrix4x4TransformPointProjective(frame + 0x28u, frame + 0x18u, camera_2 + 0x210u);
	viewport_left = Camera_viewport(camera_2)[0];
	viewport_width = Camera_viewport(camera_2)[2] - viewport_left;
	f0 = x87_round(x87_round((double)local->vector3_x + 1.0) * 0.5);
	local->vector3_y = (float)x87_round(x87_round((double)local->vector3_y + 1.0) * 0.5);
	MEM32(screen_x_2) = x87_ftol(x87_round((double)(int32_t)viewport_width * f0)) + viewport_left;
	viewport_bottom = Camera_viewport(camera_2)[3];
	offset_from_bottom = x87_ftol(x87_round((double)(int32_t)(viewport_bottom - Camera_viewport(camera_2)[1]) * (double)local->vector3_y));
	MEM32(screen_y) = viewport_bottom - offset_from_bottom;
	g_esp = g_esp + 0x38u;
	return offset_from_bottom;
}

/* Quicksorts the camera's first draw list by DrawRecord.sort_order and then by the resource its
   sort_handle names, so that records alike are drawn together. */
void DrawListSortByState(uint32_t array, uint32_t low, uint32_t high)
{
	bool L_113BB7 = false;
	uint32_t array_2 = 0, boundary_record = 0, eax = 0, high_2 = 0, low_2 = 0, lower = 0, moved_record = 0, moved_record_2 = 0, object_data = 0, object_key = 0, pivot_key = 0, pivot_order = 0, record = 0, record_object = 0, scan_slot = 0, sort_handle = 0, sort_order = 0, swap_slot = 0, top_record = 0, upper = 0, vc_object_cache_data = 0;
	uint32_t stack = 0, upper_2 = 0, low_4 = 0, high_3 = 0, low_3 = 0;

	low_3 = low;
	high_3 = high;
	low_2 = low;
	high_2 = high;
	if ((int32_t)high_2 <= (int32_t)low_2)
		return;
	array_2 = array;
	for (;;)
	{
		upper = high_2 + 1u;
		low_4 = low_2;
		stack = MEM32(array_2 + ((int32_t)(low_2 + high_2) >> 1) * 4u);
		lower = low_2 - 1u;
		upper_2 = upper;
		if ((int32_t)low_2 < (int32_t)upper)
		{
			scan_slot = array_2 + low_2 * 4u;
			do
			{
				record = MEM32(scan_slot);
				sort_order = DrawRecord_sort_order(record);
				pivot_order = MEM32(stack + 0x4Cu);
				if (sort_order < pivot_order)
				{
					boundary_record = MEM32(array_2 + lower * 4u + 4u);
					swap_slot = scan_slot;
					scan_slot += 4u;
					lower++;
					low_4 = low_4 + 1u;
					moved_record_2 = MEM32(swap_slot);
					MEM32(swap_slot) = boundary_record;
					MEM32(array_2 + lower * 4u) = moved_record_2;
				}
				else if (sort_order != pivot_order)
				{
					top_record = MEM32(array_2 + upper * 4u - 4u);
					moved_record = MEM32(scan_slot);
					upper--;
					MEM32(scan_slot) = top_record;
					upper_2 = upper;
					MEM32(array_2 + upper * 4u) = moved_record;
				}
				else
				{
					sort_handle = DrawRecord_sort_handle(record);
					if (sort_handle == MEM32(stack + 0x44u))
					{
						low_4 = low_4 + 1u;
						scan_slot += 4u;
					}
					else
					{
						if (sort_handle == vcObjectCacheHandle)
						{
							record_object = vcObjectCacheData;
							L_113BB7 = true;
						}
						if (!L_113BB7 && (sort_handle == 0u || (sort_handle & ~0xFFFFFFu) != 0u))
						{
							boundary_record = MEM32(array_2 + lower * 4u + 4u);
							swap_slot = scan_slot;
							scan_slot += 4u;
							lower++;
							low_4 = low_4 + 1u;
							moved_record_2 = MEM32(swap_slot);
							MEM32(swap_slot) = boundary_record;
							MEM32(array_2 + lower * 4u) = moved_record_2;
						}
						else
						{
							if (!L_113BB7)
							{
								vcObjectCacheHandle = sort_handle;
								vc_object_cache_data = MEM32((sort_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(sort_handle >> 16)));
								vcObjectCacheData = vc_object_cache_data;
								record_object = vc_object_cache_data;
							}
							L_113BB7 = false;
							if (record_object == 0u)
							{
								upper = upper_2;
								boundary_record = MEM32(array_2 + lower * 4u + 4u);
								swap_slot = scan_slot;
								scan_slot += 4u;
								lower++;
								low_4 = low_4 + 1u;
								moved_record_2 = MEM32(swap_slot);
								MEM32(swap_slot) = boundary_record;
								MEM32(array_2 + lower * 4u) = moved_record_2;
							}
							else
							{
								eax = MEM32(stack + 0x44u);
								object_data = vcObjectCacheResolve(eax);
								if (object_data == 0u)
								{
									upper = upper_2;
									top_record = MEM32(array_2 + upper * 4u - 4u);
									moved_record = MEM32(scan_slot);
									upper--;
									MEM32(scan_slot) = top_record;
									upper_2 = upper;
									MEM32(array_2 + upper * 4u) = moved_record;
								}
								else
								{
									object_key = MEM32(record_object + 0x50u);
									pivot_key = MEM32(object_data + 0x50u);
									if (object_key < pivot_key)
									{
										upper = upper_2;
										boundary_record = MEM32(array_2 + lower * 4u + 4u);
										swap_slot = scan_slot;
										scan_slot += 4u;
										lower++;
										low_4 = low_4 + 1u;
										moved_record_2 = MEM32(swap_slot);
										MEM32(swap_slot) = boundary_record;
										MEM32(array_2 + lower * 4u) = moved_record_2;
									}
									else if (pivot_key < object_key)
									{
										upper = upper_2;
										top_record = MEM32(array_2 + upper * 4u - 4u);
										moved_record = MEM32(scan_slot);
										upper--;
										MEM32(scan_slot) = top_record;
										upper_2 = upper;
										MEM32(array_2 + upper * 4u) = moved_record;
									}
									else
									{
										upper = upper_2;
										low_4 = low_4 + 1u;
										scan_slot += 4u;
									}
								}
							}
						}
					}
				}
			} while ((int32_t)low_4 < (int32_t)upper);
			low_2 = low_3;
		}
		DrawListSortByState(array_2, low_2, lower);
		low_3 = upper;
		if ((int32_t)high_3 <= (int32_t)upper)
			break;
		high_2 = high_3;
		low_2 = upper;
	}
}

/* Gives a camera its perspective from the near and far planes and the near plane's width and height:
   projection matrix, field of view, frustum planes, the other matrices, and its viewport (the rectangle
   given, or the whole screen). */
uint32_t ProjectionSetup(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t width, uint32_t height, uint32_t rect)
{
	uint32_t camera_2 = 0, projection_matrix = 0, result = 0, screen_rect = 0;
	uint32_t rect_3 = 0;
	float stack = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	rect_3 = rect;
	camera_2 = camera;
	f0 = x87_round(x87_float(far_plane) / x87_round(x87_float(far_plane) - x87_float(near_plane)));
	Camera_near_plane_BITS(camera_2) = near_plane;
	projection_matrix = camera_2 + 0x1D0u;
	Camera_view_matrix(camera_2)[0] = 1.0;
	Camera_view_matrix(camera_2)[1] = 0.0f;
	Camera_view_matrix(camera_2)[2] = 0.0f;
	Camera_view_matrix(camera_2)[3] = 0.0f;
	Camera_view_matrix(camera_2)[4] = 0.0f;
	Camera_view_matrix(camera_2)[5] = 1.0;
	Camera_view_matrix(camera_2)[6] = 0.0f;
	Camera_view_matrix(camera_2)[7] = 0.0f;
	Camera_view_matrix(camera_2)[8] = 0.0f;
	Camera_view_matrix(camera_2)[9] = 0.0f;
	Camera_view_matrix(camera_2)[10] = 1.0;
	Camera_view_matrix(camera_2)[11] = 0.0f;
	Camera_view_matrix(camera_2)[12] = 0.0f;
	Camera_view_matrix(camera_2)[13] = 0.0f;
	Camera_view_matrix(camera_2)[14] = 0.0f;
	Camera_view_matrix(camera_2)[15] = 1.0;
	f1 = x87_float(near_plane);
	f1 = x87_round(f1 + f1);
	f2 = atan2(x87_round(x87_float(width) / f1), 1.0);
	Camera_field_of_view(camera_2) = (float)x87_round(f2 + f2);
	stack = (float)x87_round(x87_float(width) * 0.5);
	Camera_half_width(camera_2) = stack;
	Camera_far_plane_BITS(camera_2) = far_plane;
	stack_200000 = (float)x87_round(x87_float(height) * 0.5);
	f2 = x87_round(1.0 / x87_float(width));
	Camera_half_height(camera_2) = stack_200000;
	Camera_aspect(camera_2) = (float)x87_round(x87_float(height) * f2);
	x86_rep_stos32(projection_matrix, 0u, 0x10u);
	MEMF(projection_matrix) = (float)x87_round(f2 * f1);
	Camera_projection_matrix(camera_2)[11] = 1.0;
	Camera_projection_matrix(camera_2)[5] = (float)x87_round(f1 / x87_float(height));
	Camera_projection_matrix(camera_2)[10] = (float)f0;
	Camera_projection_matrix(camera_2)[14] = (float)-x87_round(f0 * x87_float(near_plane));
	ProjectionFrustumBuild(camera_2 + 0x30u, near_plane, far_plane, float_to_bits(-stack), float_to_bits(stack), float_to_bits(stack_200000), float_to_bits(-stack_200000));
	CameraBuildViewProjectionMatrices(camera_2, camera_2 + 0xCu, camera_2);
	MEM32(camera_2 + 0x2BCu) = 0u;
	DoNothing();
	screen_rect = rect_3;
	camera_2 += 0x2C0u;
	if (screen_rect == 0u)
	{
		result = vcScreenGetRect(camera_2);
		return result;
	}
	return vcRectCopy(camera_2, screen_rect);
}

/* Sets a camera's rectangle on the screen (the whole screen with none) and its projection from its near
   plane, its far plane and its field of view in degrees, the other angle from the rectangle's shape
   (ProjectionSetup). */
uint32_t CameraSetPerspective(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t field_of_view, uint32_t screen_rect)
{
	uint32_t camera_2 = 0, vc_rect = 0, viewport = 0;
	uint32_t near_plane_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, field_of_view_2 = 0;

	near_plane_2 = near_plane;
	DoNothing();
	vc_rect = screen_rect;
	camera_2 = camera;
	viewport = camera_2 + 0x2C0u;
	if (vc_rect == 0u)
		vcScreenGetRect(viewport);
	else
		vcRectCopy(viewport, vc_rect);
	field_of_view_2 = x87_round(x87_float(field_of_view) * 0.017453292f);
	f1 = x87_tan(x87_round(0.5 * field_of_view_2));
	stack = (float)f1;
	f1 = atan2(x87_round(x87_round(x87_round(f1 * x87_float(near_plane_2)) / x87_round((double)(int32_t)(MEM32(viewport + 8u) - MEM32(viewport)) / (double)(int32_t)(MEM32(viewport + 0xCu) - MEM32(viewport + 4u)))) / x87_float(near_plane_2)), 1.0);
	Camera_field_of_view(camera_2) = (float)field_of_view_2;
	f0 = x87_float(near_plane_2);
	f0 = x87_round(f0 + f0);
	return ProjectionSetup(camera_2, near_plane_2, far_plane, float_to_bits((float)x87_round(f0 * stack)), float_to_bits((float)x87_round(x87_tan(x87_round((float)x87_round(f1 + f1) * 0.5)) * f0)), viewport);
}

/* Points a camera's two sorted arrays at the records of its draw lists and sorts them
   (DrawListSortByState, DrawListSortByDepth). */
uint32_t CameraSortDrawLists(uint32_t camera)
{
	uint32_t camera_2 = 0, record = 0, records_left = 0, sorted_slot = 0;
	uint32_t t1 = 0, t2 = 0;

	camera_2 = camera;
	records_left = Camera_first_list_count(camera_2);
	sorted_slot = Camera_first_list_sorted(camera_2);
	record = Camera_first_list_records(camera_2);
	if ((int32_t)records_left > 0)
	{
		do
		{
			MEM32(sorted_slot) = record;
			record += 0x5Cu;
			sorted_slot += 4u;
			t1 = records_left;
			records_left = t1 - 1u;
		} while (t1 != 1u);
	}
	records_left = Camera_second_list_count(camera_2);
	sorted_slot = Camera_second_list_sorted(camera_2);
	record = Camera_second_list_records(camera_2);
	if ((int32_t)records_left > 0)
	{
		do
		{
			MEM32(sorted_slot) = record;
			record += 0x5Cu;
			sorted_slot += 4u;
			t2 = records_left;
			records_left = t2 - 1u;
		} while (t2 != 1u);
	}
	DrawListSortByState(Camera_first_list_sorted(camera_2), 0u, Camera_first_list_count(camera_2) - 1u);
	return DrawListSortByDepth(Camera_second_list_sorted(camera_2), 0u, Camera_second_list_count(camera_2) - 1u);
}

/* Copies the 0x60 bytes of a frustum, the block ProjectionFrustumBuild fills at a camera's +0x30.
   CameraCopy ends with a jump to it with the two cameras' +0x30, so nothing calls it by name. */
void ProjectionFrustumCopy(uint32_t destination, uint32_t source)
{
	x86_rep_movs32(destination, source, 0x18u);
}

typedef volatile struct
{
	union { uint32_t u; float f; } vector3_x;
	union { uint32_t u; float f; } vector3_y;
	union { uint32_t u; float f; } vector3_z;
} ProjectionFrustumBuild_Locals;

/* Builds the six planes of a view frustum from the near and far distances and the near plane's left,
   right, top and bottom. */
uint32_t ProjectionFrustumBuild(uint32_t frustum, uint32_t near_distance, uint32_t far_distance, uint32_t left, uint32_t right, uint32_t top, uint32_t bottom)
{
	ProjectionFrustumBuild_Locals *local = NULL;
	uint32_t frame = 0, frustum_2 = 0, ignored = 0, normal_y = 0;
	uint32_t frustum_3 = 0;
	float stack_1FFFF4 = 0;
	float normal_x = 0, normal_y_2 = 0, normal_y_3 = 0, normal_z = 0, normal_z_2 = 0, normal_z_3 = 0;
	double f0 = 0, ignored64 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (ProjectionFrustumBuild_Locals *)XBOX_PTR(frame);
	frustum_3 = frustum;
	local->vector3_z.f = (float)-x87_float(left);
	local->vector3_x.u = near_distance;
	local->vector3_y.u = 0u;
	VectorNormalize(frame, &ignored, &ignored64);
	frustum_2 = frustum_3;
	normal_y_2 = local->vector3_y.f;
	Frustum_planes(frustum_2)[8] = (float)x87_float(local->vector3_x.u);
	normal_z = local->vector3_z.f;
	f0 = -x87_float(near_distance);
	Frustum_planes(frustum_2)[9] = normal_y_2;
	stack_1FFFF4 = (float)f0;
	local->vector3_x.f = (float)f0;
	Frustum_planes(frustum_2)[10] = normal_z;
	Frustum_planes(frustum_2)[11] = 0.0f;
	local->vector3_y.u = 0u;
	local->vector3_z.u = right;
	VectorNormalize(frame, &ignored, &ignored64);
	normal_x = local->vector3_x.f;
	normal_y_3 = local->vector3_y.f;
	Frustum_planes(frustum_2)[14] = local->vector3_z.f;
	Frustum_planes(frustum_2)[12] = normal_x;
	Frustum_planes(frustum_2)[13] = normal_y_3;
	Frustum_planes(frustum_2)[15] = 0.0f;
	local->vector3_x.u = 0u;
	local->vector3_y.f = stack_1FFFF4;
	local->vector3_z.u = top;
	VectorNormalize(frame, &ignored, &ignored64);
	normal_y_3 = local->vector3_y.f;
	normal_x = local->vector3_x.f;
	normal_z_2 = local->vector3_z.f;
	local->vector3_z.f = (float)-x87_float(bottom);
	Frustum_planes(frustum_2)[17] = normal_y_3;
	Frustum_planes(frustum_2)[16] = normal_x;
	Frustum_planes(frustum_2)[18] = normal_z_2;
	Frustum_planes(frustum_2)[19] = 0.0f;
	local->vector3_x.u = 0u;
	local->vector3_y.u = near_distance;
	VectorNormalize(frame, &ignored, &ignored64);
	normal_y = local->vector3_y.u;
	normal_z_3 = local->vector3_z.f;
	Frustum_planes(frustum_2)[20] = local->vector3_x.f;
	Frustum_planes_BITS(frustum_2)[21] = normal_y;
	Frustum_planes(frustum_2)[22] = normal_z_3;
	Frustum_planes(frustum_2)[23] = 0.0f;
	Frustum_planes(frustum_2)[0] = 0.0f;
	Frustum_planes(frustum_2)[1] = 0.0f;
	Frustum_planes(frustum_2)[2] = 1.0;
	Frustum_planes_BITS(frustum_2)[3] = near_distance;
	Frustum_planes(frustum_2)[4] = 0.0f;
	Frustum_planes(frustum_2)[5] = 0.0f;
	Frustum_planes(frustum_2)[6] = -1.0;
	Frustum_planes(frustum_2)[7] = (float)-x87_float(far_distance);
	g_esp = g_esp + 0xCu;
	return normal_y;
}

void CameraCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraCreate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraFree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraFree(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraCopy_entry(void)
{
	CameraCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void DrawListSortByDepth_entry(void)
{
	g_eax = DrawListSortByDepth(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void CameraSetProjection_entry(void)
{
	g_eax = CameraSetProjection(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void CameraBuildViewProjectionMatrices_entry(void)
{
	g_eax = CameraBuildViewProjectionMatrices(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void CameraBuildLookAt_entry(void)
{
	CameraBuildLookAt(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void CameraProjectToScreen_entry(void)
{
	g_eax = CameraProjectToScreen(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void DrawListSortByState_entry(void)
{
	DrawListSortByState(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ProjectionSetup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ProjectionSetup(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraSetPerspective_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraSetPerspective(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraSortDrawLists_entry(void)
{
	g_eax = CameraSortDrawLists(ARG32(0));
	g_esp += 4u;
}

void ProjectionFrustumCopy_entry(void)
{
	ProjectionFrustumCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ProjectionFrustumBuild_entry(void)
{
	g_eax = ProjectionFrustumBuild(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_esp += 4u;
}
