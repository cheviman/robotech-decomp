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
uint32_t CameraCreate(uint32_t edx)
{
	uint32_t count = 0, eax = 0, esi = 0, ignored = 0, size = 0;

	esi = 0u;
	if ((uint32_t)CameraNotYetCreated != 0u)
		CameraNotYetCreated = esi;
	size = 0x2F0u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112DCEu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	MEM32(eax) = esi;
	MEM32(eax + 4u) = esi;
	MEM32(eax + 8u) = esi;
	MEM32(eax + 0x10u) = esi;
	MEM32(eax + 0x14u) = esi;
	MEM32(eax + 0x18u) = esi;
	MEM32(eax + 0x20u) = esi;
	MEM32(eax + 0x24u) = esi;
	MEM32(eax + 0x28u) = esi;
	MEM32(eax + 0x2ACu) = esi;
	MEM32(eax + 0x2B0u) = esi;
	MEM32(eax + 0xCu) = 0x3F800000u;
	MEM32(eax + 0x1Cu) = 0x3F800000u;
	MEM32(eax + 0x2Cu) = 0x3F800000u;
	MEM32(eax + 0x2B8u) = vcGameTime;
	return eax;
}

/* Frees a camera and the buffers of its two draw lists. */
void CameraFree(uint32_t camera, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t camera_2 = 0, first_list_records = 0, ignored = 0, ignored_2 = 0, ptr = 0, second_list_records = 0, second_list_sorted = 0;

	camera_2 = camera;
	if (camera_2 != 0u)
	{
		first_list_records = Camera_first_list_records(camera_2);
		g_edx = edx;
		x86_call(crt_free, 0x00112E35u, 1, first_list_records);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		second_list_records = Camera_second_list_records(camera_2);
		g_edx = edx;
		x86_call(crt_free, 0x00112E41u, 1, second_list_records);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		edx = Camera_first_list_sorted(camera_2);
		ptr = edx;
		g_edx = edx;
		x86_call(crt_free, 0x00112E4Du, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		second_list_sorted = Camera_second_list_sorted(camera_2);
		g_edx = edx;
		x86_call(crt_free, 0x00112E59u, 1, second_list_sorted);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		camera = camera_2;
		g_edx = edx;
		x86_call(crt_free, 0x00112E5Fu, 1, camera);
		*p_eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	*p_edx = edx;
}

/* Copies a camera's position, rotation, projection matrix and frustum planes to another; GameFrameRender
   copies the first player's camera into the one it renders with. */
void CameraCopy(uint32_t camera, uint32_t source)
{
	uint32_t camera_2 = 0, camera_3 = 0, destination = 0;

	camera_2 = source;
	camera_3 = camera;
	Camera_position_BITS(camera_3)[0] = Camera_position_BITS(camera_2)[0];
	Camera_position_BITS(camera_3)[1] = Camera_position_BITS(camera_2)[1];
	Camera_position_BITS(camera_3)[2] = Camera_position_BITS(camera_2)[2];
	Camera_rotation_BITS(camera_3)[0] = Camera_rotation_BITS(camera_2)[0];
	Camera_rotation_BITS(camera_3)[1] = Camera_rotation_BITS(camera_2)[1];
	Camera_rotation_BITS(camera_3)[2] = Camera_rotation_BITS(camera_2)[2];
	Camera_rotation_BITS(camera_3)[3] = Camera_rotation_BITS(camera_2)[3];
	Camera_rotation_BITS(camera_3)[4] = Camera_rotation_BITS(camera_2)[4];
	Camera_rotation_BITS(camera_3)[5] = Camera_rotation_BITS(camera_2)[5];
	Camera_rotation_BITS(camera_3)[6] = Camera_rotation_BITS(camera_2)[6];
	Camera_rotation_BITS(camera_3)[7] = Camera_rotation_BITS(camera_2)[7];
	Camera_rotation_BITS(camera_3)[8] = Camera_rotation_BITS(camera_2)[8];
	x86_rep_movs32(camera_3 + 0x1D0u, camera_2 + 0x1D0u, 0x10u);
	source = camera_2 + 0x30u;
	destination = camera_3 + 0x30u;
	ProjectionFrustumCopy(destination, source);
}

/* Quicksorts the camera's second draw list by DrawRecord.sort_order and then by depth, the greatest
   first. */
uint32_t DrawListSortByDepth(uint32_t array, uint32_t low, uint32_t high)
{
	uint32_t array_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0;
	uint32_t stack = 0, stack_8 = 0, saved_high = 0, stack_1FFFFC = 0;

	stack_1FFFFC = low;
	saved_high = high;
	eax = stack_1FFFFC;
	ebx = high;
	if ((int32_t)ebx <= (int32_t)eax)
		return eax;
	array_2 = array;
	do
	{
		edi = ebx + 1u;
		stack = MEM32(array_2 + ((int32_t)(eax + ebx) >> 1) * 4u);
		stack_8 = eax;
		edx = eax - 1u;
		if ((int32_t)eax < (int32_t)edi)
		{
			ecx = array_2 + eax * 4u;
			do
			{
				ebx = MEM32(ecx);
				eax = MEM32(ebx + 0x4Cu);
				ebp = MEM32(stack + 0x4Cu);
				if (eax < ebp)
				{
					ebp = MEM32(array_2 + edx * 4u + 4u);
					eax = ecx;
					ecx += 4u;
					edx++;
					stack_8 = stack_8 + 1u;
					ebx = MEM32(eax);
					MEM32(eax) = ebp;
					MEM32(array_2 + edx * 4u) = ebx;
				}
				else if (ebp < eax)
				{
					ebx = MEM32(array_2 + edi * 4u - 4u);
					eax = MEM32(ecx);
					edi--;
					MEM32(ecx) = ebx;
					MEM32(array_2 + edi * 4u) = eax;
				}
				else
				{
					ebp = stack;
					if (FLOAT_AT(ebx + 0x50u) < FLOAT_AT(ebp + 0x50u))
					{
						ebx = MEM32(array_2 + edi * 4u - 4u);
						eax = MEM32(ecx);
						edi--;
						MEM32(ecx) = ebx;
						MEM32(array_2 + edi * 4u) = eax;
					}
					else if (!(FLOAT_AT(ebx + 0x50u) > FLOAT_AT(ebp + 0x50u)))
					{
						stack_8 = stack_8 + 1u;
						ecx += 4u;
					}
					else
					{
						ebp = MEM32(array_2 + edx * 4u + 4u);
						eax = ecx;
						ecx += 4u;
						edx++;
						stack_8 = stack_8 + 1u;
						ebx = MEM32(eax);
						MEM32(eax) = ebp;
						MEM32(array_2 + edx * 4u) = ebx;
					}
				}
			} while ((int32_t)stack_8 < (int32_t)edi);
			eax = stack_1FFFFC;
			ebx = saved_high;
		}
		high = edx;
		low = eax;
		array = array_2;
		DrawListSortByDepth(array, low, high);
		eax = edi;
		stack_1FFFFC = eax;
	} while ((int32_t)edi < (int32_t)ebx);
	return eax;
}

/* Gives the camera's projection its near and far planes and its field of view in degrees: builds the
   projection and view-projection matrices (Matrix4x4Invert, Matrix4x4Multiply) and its frustum
   (ProjectionFrustumBuild) from them and the camera's viewport rectangle. PlayerViewSetFieldOfView,
   PlayerCameraUpdate and PlayerViewResetFromSniper call it. */
void CameraSetProjection(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t fov_degrees, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t bottom = 0, ebx = 0, ecx = 0, esi = 0, far_distance = 0, frustum = 0, left = 0, left_2 = 0, matrix = 0, near_distance = 0, out = 0, result = 0, right = 0, right_2 = 0, top = 0;
	uint32_t stack = 0, stack_48 = 0, stack_1FFFF4 = 0, saved_far_plane = 0, saved_near_plane = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x40u;
	stack_200000 = camera;
	saved_near_plane = near_plane;
	saved_far_plane = far_plane;
	stack_1FFFF4 = fov_degrees;
	esi = stack_200000;
	ebx = esi + 0x1D0u;
	f0 = x87_tan(x87_round(x87_round(x87_float(stack_1FFFF4) * 0.017453292f) * 0.5));
	x86_rep_stos32(ebx, 0u, 0x10u);
	stack_1FFFF4 = MEM32(esi + 0x2C8u) - MEM32(esi + 0x2C0u);
	ecx = MEM32(esi + 0x2CCu) - MEM32(esi + 0x2C4u);
	MEM32(esi + 0x2ACu) = saved_near_plane;
	MEM32(esi + 0x2B0u) = saved_far_plane;
	stack_200000 = float_to_bits((float)f0);
	f1 = (double)(int32_t)stack_1FFFF4;
	stack_1FFFF4 = ecx;
	f0 = atan2(x87_round(x87_round(x87_round(f0 * x87_float(saved_near_plane)) / x87_round(f1 / (double)(int32_t)stack_1FFFF4)) / x87_float(saved_near_plane)), 1.0);
	f0 = x87_round(f0 + f0);
	f1 = x87_float(saved_near_plane);
	f1 = x87_round(f1 + f1);
	f2 = x87_round(x87_float(stack_200000) * f1);
	stack_200000 = float_to_bits((float)x87_round(x87_tan(x87_round(f0 * 0.5)) * f1));
	stack_1FFFF4 = float_to_bits((float)x87_round(x87_float(saved_far_plane) / x87_round(x87_float(saved_far_plane) - x87_float(saved_near_plane))));
	t1 = f2;
	f2 = f0;
	f0 = t1;
	MEMF(esi + 0x2B4u) = (float)f2;
	ecx = stack_1FFFF4;
	f2 = x87_round(0.5 * f0);
	MEM32(esi + 0x1F8u) = ecx;
	stack = float_to_bits((float)f2);
	MEMF(esi + 0x2A0u) = (float)f2;
	f2 = x87_round(x87_float(stack_200000) * 0.5);
	stack_48 = float_to_bits((float)f2);
	MEMF(esi + 0x2A4u) = (float)f2;
	f0 = x87_round(1.0 / f0);
	MEMF(esi + 0x2A8u) = (float)x87_round(x87_float(stack_200000) * f0);
	t2 = f1;
	f1 = f0;
	f0 = t2;
	MEMF(ebx) = (float)x87_round(f1 * f0);
	MEMF(esi + 0x1E4u) = (float)x87_round(f0 / x87_float(stack_200000));
	matrix = ebx;
	MEMF(esi + 0x208u) = (float)-x87_round(x87_float(stack_1FFFF4) * x87_float(saved_near_plane));
	out = g_esp;
	MEM32(esi + 0x1FCu) = 0x3F800000u;
	Matrix4x4Invert(ecx, out, matrix);
	right = ebx;
	left = esi + 0x150u;
	result = esi + 0x210u;
	Matrix4x4Multiply(result, left, right);
	right = esi + 0x190u;
	left = g_esp;
	result = esi + 0x250u;
	Matrix4x4Multiply(result, left, right);
	bottom = float_to_bits((float)-x87_float(stack_48));
	top = stack_48;
	right_2 = stack;
	left_2 = float_to_bits((float)-x87_float(stack));
	far_distance = saved_far_plane;
	near_distance = saved_near_plane;
	frustum = esi + 0x30u;
	ProjectionFrustumBuild(frustum, near_distance, far_distance, left_2, right_2, top, bottom, p_eax, &ebx, p_ebp);
	g_esp = g_esp + 0x40u;
}

/* Puts a camera at a position with a rotation and rebuilds from them its view, world, view-projection
   and inverse matrices, its frustum planes in the world and its forward. */
uint32_t CameraBuildViewProjectionMatrices(uint32_t camera, uint32_t orientation, uint32_t position)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, left = 0, matrix = 0, new_planes = 0, orientation_2 = 0, out = 0, planes = 0, position_2 = 0, position_3 = 0, result = 0, right = 0, rotation = 0;
	uint32_t saved_esi = 0, stack_8C = 0, saved_camera = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x84u;
	saved_camera = camera;
	position_2 = position;
	esi = camera;
	MEM32(esi) = MEM32(position_2);
	MEM32(esi + 4u) = MEM32(position_2 + 4u);
	MEM32(esi + 8u) = MEM32(position_2 + 8u);
	orientation_2 = orientation;
	MEM32(esi + 0xCu) = MEM32(orientation_2);
	MEM32(esi + 0x10u) = MEM32(orientation_2 + 4u);
	MEM32(esi + 0x14u) = MEM32(orientation_2 + 8u);
	MEM32(esi + 0x18u) = MEM32(orientation_2 + 0xCu);
	MEM32(esi + 0x1Cu) = MEM32(orientation_2 + 0x10u);
	MEM32(esi + 0x20u) = MEM32(orientation_2 + 0x14u);
	MEM32(esi + 0x24u) = MEM32(orientation_2 + 0x18u);
	ebp = esi + 0xCu;
	MEM32(esi + 0x28u) = MEM32(orientation_2 + 0x1Cu);
	MEM32(esi + 0x2Cu) = MEM32(orientation_2 + 0x20u);
	MEM32(esi + 0x190u) = MEM32(orientation_2);
	MEM32(esi + 0x194u) = MEM32(orientation_2 + 0xCu);
	MEM32(esi + 0x198u) = MEM32(orientation_2 + 0x18u);
	MEM32(esi + 0x19Cu) = 0u;
	MEM32(esi + 0x1A0u) = MEM32(orientation_2 + 4u);
	MEM32(esi + 0x1A4u) = MEM32(orientation_2 + 0x10u);
	MEM32(esi + 0x1A8u) = MEM32(orientation_2 + 0x1Cu);
	MEM32(esi + 0x1ACu) = 0u;
	MEM32(esi + 0x1B0u) = MEM32(orientation_2 + 8u);
	MEM32(esi + 0x1B4u) = MEM32(orientation_2 + 0x14u);
	MEM32(esi + 0x1B8u) = MEM32(orientation_2 + 0x20u);
	MEM32(esi + 0x1BCu) = 0u;
	MEM32(esi + 0x1C0u) = MEM32(position_2);
	MEM32(esi + 0x1C4u) = MEM32(position_2 + 4u);
	MEM32(esi + 0x1C8u) = MEM32(position_2 + 8u);
	MEM32(esi + 0x1CCu) = 0x3F800000u;
	MEM32(esi + 0x150u) = MEM32(orientation_2);
	MEM32(esi + 0x154u) = MEM32(orientation_2 + 4u);
	MEM32(esi + 0x158u) = MEM32(orientation_2 + 8u);
	MEM32(esi + 0x15Cu) = 0u;
	MEM32(esi + 0x160u) = MEM32(orientation_2 + 0xCu);
	MEM32(esi + 0x164u) = MEM32(orientation_2 + 0x10u);
	MEM32(esi + 0x168u) = MEM32(orientation_2 + 0x14u);
	MEM32(esi + 0x16Cu) = 0u;
	MEM32(esi + 0x170u) = MEM32(orientation_2 + 0x18u);
	ecx = MEM32(orientation_2 + 0x1Cu);
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(esi + 0x174u) = ecx;
	edx = MEM32(orientation_2 + 0x20u);
	MEM32(esi + 0x17Cu) = 0u;
	MEM32(esi + 0x178u) = edx;
	matrix = esi + 0x1D0u;
	out = g_esp + 0x44u;
	MEMF(esi + 0x180u) = (float)-x87_round(x87_round(x87_round(FLOAT_AT(orientation_2 + 0x18u) * FLOAT_AT(position_2 + 8u)) + x87_round(FLOAT_AT(orientation_2) * FLOAT_AT(position_2))) + x87_round(FLOAT_AT(orientation_2 + 0xCu) * FLOAT_AT(position_2 + 4u)));
	MEMF(esi + 0x184u) = (float)-x87_round(x87_round(x87_round(FLOAT_AT(orientation_2 + 0x1Cu) * FLOAT_AT(position_2 + 8u)) + x87_round(FLOAT_AT(position_2 + 4u) * FLOAT_AT(orientation_2 + 0x10u))) + x87_round(FLOAT_AT(orientation_2 + 4u) * FLOAT_AT(position_2)));
	f0 = x87_round(x87_round(FLOAT_AT(orientation_2 + 8u) * FLOAT_AT(position_2)) + x87_round(FLOAT_AT(position_2 + 4u) * FLOAT_AT(orientation_2 + 0x14u)));
	f1 = x87_round(FLOAT_AT(orientation_2 + 0x20u) * FLOAT_AT(position_2 + 8u));
	MEM32(esi + 0x18Cu) = 0x3F800000u;
	MEMF(esi + 0x188u) = (float)-x87_round(f0 + f1);
	Matrix4x4Invert(ecx, out, matrix);
	right = esi + 0x1D0u;
	left = esi + 0x150u;
	result = esi + 0x210u;
	Matrix4x4Multiply(result, left, right);
	right = esi + 0x190u;
	left = g_esp + 0x44u;
	result = esi + 0x250u;
	Matrix4x4Multiply(result, left, right);
	position_3 = position_2;
	rotation = orientation_2;
	planes = esi + 0x30u;
	new_planes = esi + 0x90u;
	PlaneSetTransform(new_planes, planes, rotation, position_3);
	position_3 = g_esp;
	rotation = g_esp + 0x20u;
	planes = esi + 0x90u;
	MEM32(g_esp + 0x20u) = 0x3F800000u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = 0x3F800000u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x40u) = 0x3F800000u;
	new_planes = esi + 0xF0u;
	PlaneSetTransformInverse(new_planes, planes, rotation, position_3);
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0x3F800000u;
	MEM32(g_esp + 0x18u) = 0u;
	esi += 0x290u;
	stack_8C = ebp;
	saved_esi = esi;
	MEM32(g_esp + 0x1Cu) = g_esp + 0xCu;
	eax = saved_esi;
	ebx = stack_8C;
	ecx = MEM32(g_esp + 0x1Cu);
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	t2 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
	f1 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
	t3 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
	t4 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	ebx = saved_esi;
	ecx = saved_camera;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_8C = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	MEMF(esi + 0xCu) = (float)x87_round(x87_float(stack_8C) + FLOAT_AT(g_esp + 0x18u));
	g_esp = g_esp + 0x84u;
	return eax;
}

/* Puts a camera at a point looking at another, with the up vector given
   (CameraBuildViewProjectionMatrices). */
uint32_t CameraBuildLookAt(uint32_t ebp, uint32_t camera_object, uint32_t eye, uint32_t target, uint32_t up)
{
	uint32_t camera = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, eye_2 = 0, ignored = 0, orientation = 0, position = 0, vector = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, saved_up = 0, saved_eye = 0, saved_camera_object = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	saved_camera_object = camera_object;
	saved_eye = eye;
	saved_up = up;
	stack_54 = g_esp + 0x18u;
	ebx = target;
	eye_2 = eye;
	eax = stack_54;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(eye_2 + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(eye_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(eye_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = g_esp + 0x18u;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	stack = g_esp + 0x18u;
	stack_54 = g_esp;
	ebx = saved_up;
	ecx = stack;
	eax = stack_54;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	ecx = g_esp;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	stack_54 = g_esp;
	stack_4C = g_esp + 0x18u;
	stack = g_esp + 0xCu;
	ebx = stack_4C;
	ecx = stack_54;
	eax = stack;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	vector = g_esp + 0xCu;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
	ecx = MEM32(g_esp + 0xCu);
	edx = MEM32(g_esp + 0x18u);
	MEM32(g_esp + 0x24u) = MEM32(g_esp);
	eax = MEM32(g_esp + 4u);
	MEM32(g_esp + 0x28u) = ecx;
	ecx = MEM32(g_esp + 0x10u);
	MEM32(g_esp + 0x2Cu) = edx;
	edx = MEM32(g_esp + 0x1Cu);
	MEM32(g_esp + 0x30u) = eax;
	eax = MEM32(g_esp + 8u);
	MEM32(g_esp + 0x34u) = ecx;
	ecx = MEM32(g_esp + 0x14u);
	MEM32(g_esp + 0x38u) = edx;
	edx = MEM32(g_esp + 0x20u);
	MEM32(g_esp + 0x3Cu) = eax;
	MEM32(g_esp + 0x40u) = ecx;
	position = saved_eye;
	MEM32(g_esp + 0x44u) = edx;
	orientation = g_esp + 0x24u;
	camera = saved_camera_object;
	CameraBuildViewProjectionMatrices(camera, orientation, position);
	g_esp = g_esp + 0x48u;
	return ebp;
}

/* Where a world point falls in the camera's viewport: x and y, or -1 and -1 when it is behind the
   camera. */
void CameraProjectToScreen(uint32_t camera, uint32_t world_point, uint32_t screen_x, uint32_t screen_y, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, matrix = 0, out = 0, point = 0, vector = 0;
	uint32_t stack_3C = 0, stack = 0, saved_screen_y = 0, saved_screen_x = 0, saved_world_point = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x38u;
	stack_200000 = camera;
	saved_world_point = world_point;
	saved_screen_x = screen_x;
	saved_screen_y = screen_y;
	esi = stack_200000;
	ecx = MEM32(esi + 0x1B4u);
	edx = MEM32(esi + 0x1B8u);
	MEM32(g_esp) = MEM32(esi + 0x1B0u);
	MEM32(g_esp + 4u) = ecx;
	MEM32(g_esp + 8u) = edx;
	stack = g_esp + 0xCu;
	ebx = world_point;
	ecx = stack_200000;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = g_esp + 0xCu;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, p_ebp, &ignored64);
	eax = g_esp;
	stack_200000 = g_esp + 0xCu;
	stack = eax;
	ebx = stack;
	ecx = stack_200000;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_3C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_float(stack_3C);
	t3 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
	if (f0 < t3)
	{
		MEM32(saved_screen_x) = 0xFFFFFFFFu;
		MEM32(saved_screen_y) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x38u;
		*p_eax = eax;
		return;
	}
	eax = saved_world_point;
	ecx = MEM32(eax);
	edx = MEM32(eax + 4u);
	eax = MEM32(eax + 8u);
	MEM32(g_esp + 0x18u) = ecx;
	MEM32(g_esp + 0x1Cu) = edx;
	matrix = esi + 0x210u;
	MEM32(g_esp + 0x20u) = eax;
	point = g_esp + 0x18u;
	out = g_esp + 0x28u;
	MEM32(g_esp + 0x24u) = 0x3F800000u;
	Matrix4x4TransformPointProjective(out, point, matrix);
	edi = MEM32(esi + 0x2C0u);
	stack_200000 = MEM32(esi + 0x2C8u) - edi;
	f0 = x87_round(x87_round(FLOAT_AT(g_esp + 0x28u) + 1.0) * 0.5);
	MEMF(g_esp + 0x2Cu) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0x2Cu) + 1.0) * 0.5);
	MEM32(saved_screen_x) = x87_ftol(x87_round((double)(int32_t)stack_200000 * f0)) + edi;
	edi = MEM32(esi + 0x2CCu);
	stack_200000 = edi - MEM32(esi + 0x2C4u);
	eax = x87_ftol(x87_round((double)(int32_t)stack_200000 * FLOAT_AT(g_esp + 0x2Cu)));
	MEM32(saved_screen_y) = edi - eax;
	g_esp = g_esp + 0x38u;
	*p_eax = eax;
}

/* Quicksorts the camera's first draw list by DrawRecord.sort_order and then by the resource its
   sort_handle names, so that records alike are drawn together. */
void DrawListSortByState(uint32_t array, uint32_t low, uint32_t high)
{
	bool L_113BB7 = false;
	uint32_t array_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0;
	uint32_t stack = 0, saved_ebx = 0, stack_C = 0, saved_high = 0, stack_1FFFFC = 0;

	stack_1FFFFC = low;
	saved_high = high;
	eax = stack_1FFFFC;
	ecx = high;
	if ((int32_t)ecx <= (int32_t)eax)
		return;
	array_2 = array;
	for (;;)
	{
		ebx = ecx + 1u;
		stack_C = eax;
		stack = MEM32(array_2 + ((int32_t)(eax + ecx) >> 1) * 4u);
		ebp = eax - 1u;
		saved_ebx = ebx;
		if ((int32_t)eax < (int32_t)ebx)
		{
			esi = array_2 + eax * 4u;
			do
			{
				eax = MEM32(esi);
				ecx = MEM32(eax + 0x4Cu);
				edx = MEM32(stack + 0x4Cu);
				if (ecx < edx)
				{
					edx = MEM32(array_2 + ebp * 4u + 4u);
					eax = esi;
					esi += 4u;
					ebp++;
					stack_C = stack_C + 1u;
					ecx = MEM32(eax);
					MEM32(eax) = edx;
					MEM32(array_2 + ebp * 4u) = ecx;
				}
				else if (ecx != edx)
				{
					ecx = MEM32(array_2 + ebx * 4u - 4u);
					eax = MEM32(esi);
					ebx--;
					MEM32(esi) = ecx;
					saved_ebx = ebx;
					MEM32(array_2 + ebx * 4u) = eax;
				}
				else
				{
					eax = MEM32(eax + 0x44u);
					if (eax == MEM32(stack + 0x44u))
					{
						stack_C = stack_C + 1u;
						esi += 4u;
					}
					else
					{
						if (eax == vcObjectCacheHandle)
						{
							ebx = vcObjectCacheData;
							L_113BB7 = true;
						}
						if (!L_113BB7 && (eax == 0u || (eax & ~0xFFFFFFu) != 0u))
						{
							edx = MEM32(array_2 + ebp * 4u + 4u);
							eax = esi;
							esi += 4u;
							ebp++;
							stack_C = stack_C + 1u;
							ecx = MEM32(eax);
							MEM32(eax) = edx;
							MEM32(array_2 + ebp * 4u) = ecx;
						}
						else
						{
							if (!L_113BB7)
							{
								vcObjectCacheHandle = eax;
								eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
								vcObjectCacheData = eax;
								ebx = eax;
							}
							L_113BB7 = false;
							if (ebx == 0u)
							{
								ebx = saved_ebx;
								edx = MEM32(array_2 + ebp * 4u + 4u);
								eax = esi;
								esi += 4u;
								ebp++;
								stack_C = stack_C + 1u;
								ecx = MEM32(eax);
								MEM32(eax) = edx;
								MEM32(array_2 + ebp * 4u) = ecx;
							}
							else
							{
								eax = MEM32(stack + 0x44u);
								vcObjectCacheResolve(&eax, &ignored);
								if (eax == 0u)
								{
									ebx = saved_ebx;
									ecx = MEM32(array_2 + ebx * 4u - 4u);
									eax = MEM32(esi);
									ebx--;
									MEM32(esi) = ecx;
									saved_ebx = ebx;
									MEM32(array_2 + ebx * 4u) = eax;
								}
								else
								{
									ecx = MEM32(ebx + 0x50u);
									eax = MEM32(eax + 0x50u);
									if (ecx < eax)
									{
										ebx = saved_ebx;
										edx = MEM32(array_2 + ebp * 4u + 4u);
										eax = esi;
										esi += 4u;
										ebp++;
										stack_C = stack_C + 1u;
										ecx = MEM32(eax);
										MEM32(eax) = edx;
										MEM32(array_2 + ebp * 4u) = ecx;
									}
									else if (eax < ecx)
									{
										ebx = saved_ebx;
										ecx = MEM32(array_2 + ebx * 4u - 4u);
										eax = MEM32(esi);
										ebx--;
										MEM32(esi) = ecx;
										saved_ebx = ebx;
										MEM32(array_2 + ebx * 4u) = eax;
									}
									else
									{
										ebx = saved_ebx;
										stack_C = stack_C + 1u;
										esi += 4u;
									}
								}
							}
						}
					}
				}
			} while ((int32_t)stack_C < (int32_t)ebx);
			eax = stack_1FFFFC;
		}
		high = ebp;
		low = eax;
		array = array_2;
		DrawListSortByState(array, low, high);
		stack_1FFFFC = ebx;
		if ((int32_t)saved_high <= (int32_t)ebx)
			break;
		ecx = saved_high;
		eax = stack_1FFFFC;
	}
}

/* Gives a camera its perspective from the near and far planes and the near plane's width and height:
   projection matrix, field of view, frustum planes, the other matrices, and its viewport (the rectangle
   given, or the whole screen). */
uint32_t ProjectionSetup(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t width, uint32_t height, uint32_t rect)
{
	uint32_t bottom = 0, camera_2 = 0, eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, far_distance = 0, from = 0, frustum = 0, ignored = 0, ignored_2 = 0, left = 0, near_distance = 0, orientation = 0, rect_2 = 0, right = 0, to = 0, top = 0;
	uint32_t stack = 0, saved_rect = 0, saved_height = 0, saved_far_plane = 0, saved_near_plane = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = camera;
	saved_near_plane = near_plane;
	saved_far_plane = far_plane;
	saved_height = height;
	saved_rect = rect;
	esi = stack_200000;
	f0 = x87_round(x87_float(far_plane) / x87_round(x87_float(far_plane) - x87_float(near_plane)));
	ebx = 0u;
	ebp = 0x3F800000u;
	Camera_near_plane_BITS(esi) = near_plane;
	edx = esi + 0x1D0u;
	Camera_view_matrix_BITS(esi)[0] = 0x3F800000u;
	Camera_view_matrix_BITS(esi)[1] = 0u;
	Camera_view_matrix_BITS(esi)[2] = 0u;
	Camera_view_matrix_BITS(esi)[3] = 0u;
	Camera_view_matrix_BITS(esi)[4] = 0u;
	Camera_view_matrix_BITS(esi)[5] = 0x3F800000u;
	Camera_view_matrix_BITS(esi)[6] = 0u;
	Camera_view_matrix_BITS(esi)[7] = 0u;
	Camera_view_matrix_BITS(esi)[8] = 0u;
	Camera_view_matrix_BITS(esi)[9] = 0u;
	Camera_view_matrix_BITS(esi)[10] = 0x3F800000u;
	Camera_view_matrix_BITS(esi)[11] = 0u;
	Camera_view_matrix_BITS(esi)[12] = 0u;
	Camera_view_matrix_BITS(esi)[13] = 0u;
	Camera_view_matrix_BITS(esi)[14] = 0u;
	Camera_view_matrix_BITS(esi)[15] = 0x3F800000u;
	f1 = x87_float(near_plane);
	f1 = x87_round(f1 + f1);
	f2 = atan2(x87_round(x87_float(width) / f1), 1.0);
	Camera_field_of_view(esi) = (float)x87_round(f2 + f2);
	stack = float_to_bits((float)x87_round(x87_float(width) * 0.5));
	Camera_half_width_BITS(esi) = stack;
	Camera_far_plane_BITS(esi) = far_plane;
	stack_200000 = float_to_bits((float)x87_round(x87_float(height) * 0.5));
	f2 = x87_round(1.0 / x87_float(width));
	Camera_half_height_BITS(esi) = stack_200000;
	Camera_aspect(esi) = (float)x87_round(x87_float(height) * f2);
	x86_rep_stos32(edx, 0u, 0x10u);
	MEMF(edx) = (float)x87_round(f2 * f1);
	Camera_projection_matrix_BITS(esi)[11] = 0x3F800000u;
	Camera_projection_matrix(esi)[5] = (float)x87_round(f1 / x87_float(saved_height));
	Camera_projection_matrix(esi)[10] = (float)f0;
	Camera_projection_matrix(esi)[14] = (float)-x87_round(f0 * x87_float(saved_near_plane));
	bottom = float_to_bits((float)-x87_float(stack_200000));
	top = stack_200000;
	right = stack;
	left = float_to_bits((float)-x87_float(stack));
	far_distance = saved_far_plane;
	near_distance = saved_near_plane;
	frustum = esi + 0x30u;
	ProjectionFrustumBuild(frustum, near_distance, far_distance, left, right, top, bottom, &ignored, &ebx, &ebp);
	camera_2 = esi;
	orientation = esi + 0xCu;
	camera = esi;
	CameraBuildViewProjectionMatrices(camera, orientation, camera_2);
	MEM32(esi + 0x2BCu) = ebx;
	DoNothing();
	eax = saved_rect;
	esi += 0x2C0u;
	if (eax == ebx)
	{
		rect_2 = esi;
		eax = x86_call(vcScreenGetRect_entry, 0x00113DE8u, 1, rect_2);
		return eax;
	}
	from = eax;
	to = esi;
	x86_call(vcRectCopy_entry, 0x00113DD9u, 2, to, from);
	eax = g_eax;
	ignored_2 = g_edx;
	return eax;
}

/* Sets a camera's rectangle on the screen (the whole screen with none) and its projection from its near
   plane, its far plane and its field of view in degrees, the other angle from the rectangle's shape
   (ProjectionSetup). */
uint32_t CameraSetPerspective(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t field_of_view, uint32_t screen_rect)
{
	uint32_t eax = 0, edi = 0, esi = 0, from = 0, height = 0, ignored = 0, ignored_2 = 0, rect = 0, rect_2 = 0, to = 0, width = 0;
	uint32_t stack_1FFFEC = 0, saved_field_of_view = 0, saved_far_plane = 0, saved_near_plane = 0, stack = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack = camera;
	saved_near_plane = near_plane;
	saved_far_plane = far_plane;
	saved_field_of_view = field_of_view;
	stack_1FFFEC = screen_rect;
	DoNothing();
	eax = stack_1FFFEC;
	edi = stack;
	esi = edi + 0x2C0u;
	if (eax == 0u)
	{
		rect = esi;
		ignored = x86_call(vcScreenGetRect_entry, 0x00113E34u, 1, rect);
	}
	else
	{
		from = eax;
		to = esi;
		x86_call(vcRectCopy_entry, 0x00113E29u, 2, to, from);
		ignored = g_eax;
		ignored_2 = g_edx;
	}
	f0 = x87_round(x87_float(saved_field_of_view) * 0.017453292f);
	stack_1FFFEC = MEM32(esi + 8u) - MEM32(esi);
	f1 = x87_tan(x87_round(0.5 * f0));
	rect_2 = esi;
	stack = float_to_bits((float)f1);
	f2 = (double)(int32_t)stack_1FFFEC;
	stack_1FFFEC = MEM32(esi + 0xCu) - MEM32(esi + 4u);
	f1 = atan2(x87_round(x87_round(x87_round(f1 * x87_float(saved_near_plane)) / x87_round(f2 / (double)(int32_t)stack_1FFFEC)) / x87_float(saved_near_plane)), 1.0);
	stack_1FFFEC = float_to_bits((float)x87_round(f1 + f1));
	MEMF(edi + 0x2B4u) = (float)f0;
	f0 = x87_float(saved_near_plane);
	f0 = x87_round(f0 + f0);
	height = float_to_bits((float)x87_round(x87_tan(x87_round(x87_float(stack_1FFFEC) * 0.5)) * f0));
	width = float_to_bits((float)x87_round(f0 * x87_float(stack)));
	far_plane = saved_far_plane;
	near_plane = saved_near_plane;
	camera = edi;
	eax = ProjectionSetup(camera, near_plane, far_plane, width, height, rect_2);
	return eax;
}

/* Points a camera's two sorted arrays at the records of its draw lists and sorts them
   (DrawListSortByState, DrawListSortByDepth). */
uint32_t CameraSortDrawLists(uint32_t camera)
{
	uint32_t camera_2 = 0, eax = 0, ecx = 0, edx = 0, first_list_sorted = 0, high = 0, low = 0, second_list_sorted = 0;
	uint32_t t1 = 0, t2 = 0;

	camera_2 = camera;
	edx = Camera_first_list_count(camera_2);
	ecx = Camera_first_list_sorted(camera_2);
	eax = Camera_first_list_records(camera_2);
	if ((int32_t)edx > 0)
	{
		do
		{
			MEM32(ecx) = eax;
			eax += 0x5Cu;
			ecx += 4u;
			t1 = edx;
			edx = t1 - 1u;
		} while (t1 != 1u);
	}
	edx = Camera_second_list_count(camera_2);
	ecx = Camera_second_list_sorted(camera_2);
	eax = Camera_second_list_records(camera_2);
	if ((int32_t)edx > 0)
	{
		do
		{
			MEM32(ecx) = eax;
			eax += 0x5Cu;
			ecx += 4u;
			t2 = edx;
			edx = t2 - 1u;
		} while (t2 != 1u);
	}
	high = Camera_first_list_count(camera_2) - 1u;
	low = 0u;
	first_list_sorted = Camera_first_list_sorted(camera_2);
	DrawListSortByState(first_list_sorted, low, high);
	high = Camera_second_list_count(camera_2) - 1u;
	low = 0u;
	second_list_sorted = Camera_second_list_sorted(camera_2);
	eax = DrawListSortByDepth(second_list_sorted, low, high);
	return eax;
}

/* Copies the 0x60 bytes of a frustum, the block ProjectionFrustumBuild fills at a camera's +0x30.
   CameraCopy ends with a jump to it with the two cameras' +0x30, so nothing calls it by name. */
void ProjectionFrustumCopy(uint32_t destination, uint32_t source)
{
	x86_rep_movs32(destination, source, 0x18u);
}

/* Builds the six planes of a view frustum from the near and far distances and the near plane's left,
   right, top and bottom. */
void ProjectionFrustumBuild(uint32_t frustum, uint32_t near_distance, uint32_t far_distance, uint32_t left, uint32_t right, uint32_t top, uint32_t bottom, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, vector = 0;
	uint32_t saved_bottom = 0, saved_top = 0, saved_right = 0, stack_1FFFF4 = 0, saved_far_distance = 0, saved_near_distance = 0, saved_frustum = 0;
	double f0 = 0, ignored64 = 0;

	g_esp = g_esp - 0xCu;
	saved_frustum = frustum;
	saved_near_distance = near_distance;
	saved_far_distance = far_distance;
	stack_1FFFF4 = left;
	saved_right = right;
	saved_top = top;
	saved_bottom = bottom;
	ecx = g_esp;
	MEMF(g_esp + 8u) = (float)-x87_float(stack_1FFFF4);
	vector = ecx;
	MEM32(g_esp) = near_distance;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, p_ebx, p_ebp, &ignored64);
	esi = saved_frustum;
	edx = MEM32(g_esp + 4u);
	MEMF(esi + 0x20u) = (float)FLOAT_AT(g_esp);
	eax = MEM32(g_esp + 8u);
	ecx = saved_right;
	f0 = -x87_float(saved_near_distance);
	MEM32(esi + 0x24u) = edx;
	stack_1FFFF4 = float_to_bits((float)f0);
	MEMF(g_esp) = (float)f0;
	vector = g_esp;
	MEM32(esi + 0x28u) = eax;
	MEM32(esi + 0x2Cu) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = ecx;
	VectorNormalize(ecx, vector, &ignored, p_ebx, p_ebp, &ignored64);
	eax = MEM32(g_esp);
	ecx = MEM32(g_esp + 4u);
	MEM32(esi + 0x38u) = MEM32(g_esp + 8u);
	MEM32(esi + 0x30u) = eax;
	MEM32(esi + 0x34u) = ecx;
	ecx = saved_top;
	vector = g_esp;
	MEM32(esi + 0x3Cu) = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = stack_1FFFF4;
	MEM32(g_esp + 8u) = ecx;
	VectorNormalize(ecx, vector, &ignored, p_ebx, p_ebp, &ignored64);
	ecx = MEM32(g_esp + 4u);
	eax = MEM32(g_esp);
	edx = MEM32(g_esp + 8u);
	MEMF(g_esp + 8u) = (float)-x87_float(saved_bottom);
	MEM32(esi + 0x44u) = ecx;
	MEM32(esi + 0x40u) = eax;
	ecx = g_esp;
	vector = ecx;
	MEM32(esi + 0x48u) = edx;
	MEM32(esi + 0x4Cu) = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = saved_near_distance;
	VectorNormalize(ecx, vector, &ignored, p_ebx, p_ebp, &ignored64);
	eax = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp + 8u);
	MEM32(esi + 0x50u) = MEM32(g_esp);
	MEM32(esi + 0x54u) = eax;
	MEM32(esi + 0x58u) = ecx;
	MEM32(esi + 0x5Cu) = 0u;
	MEM32(esi) = 0u;
	MEM32(esi + 4u) = 0u;
	MEM32(esi + 8u) = 0x3F800000u;
	MEM32(esi + 0xCu) = saved_near_distance;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	MEM32(esi + 0x18u) = 0xBF800000u;
	MEMF(esi + 0x1Cu) = (float)-x87_float(saved_far_distance);
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
}

void CameraCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = CameraCreate(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraFree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	CameraFree(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	CameraSetProjection(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebp_out);
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void CameraBuildViewProjectionMatrices_entry(void)
{
	g_eax = CameraBuildViewProjectionMatrices(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void CameraBuildLookAt_entry(void)
{
	g_ebp = CameraBuildLookAt(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void CameraProjectToScreen_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	CameraProjectToScreen(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebp_out);
	g_eax = eax_out;
	g_ebp = ebp_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	ProjectionFrustumBuild(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), &eax_out, &ebx_out, &ebp_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}
