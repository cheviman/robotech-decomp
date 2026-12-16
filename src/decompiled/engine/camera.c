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
	uint32_t eax = 0, esi = 0;

	esi = 0u;
	if ((uint32_t)CameraNotYetCreated != 0u)
		CameraNotYetCreated = esi;
	g_edx = edx;
	x86_call(crt_calloc, 0x00112DCEu, 2, 1u, 0x2F0u);
	eax = g_eax;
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
	uint32_t camera_2 = 0;

	camera_2 = camera;
	if (camera_2 != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00112E35u, 1, Camera_first_list_records(camera_2));
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00112E41u, 1, Camera_second_list_records(camera_2));
		edx = Camera_first_list_sorted(camera_2);
		g_edx = edx;
		x86_call(crt_free, 0x00112E4Du, 1, edx);
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00112E59u, 1, Camera_second_list_sorted(camera_2));
		edx = g_edx;
		g_edx = edx;
		x86_call(crt_free, 0x00112E5Fu, 1, camera_2);
		*p_eax = g_eax;
		edx = g_edx;
	}
	*p_edx = edx;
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
	Camera_rotation(camera_3)[0] = Camera_rotation(camera_2)[0];
	Camera_rotation(camera_3)[1] = Camera_rotation(camera_2)[1];
	Camera_rotation(camera_3)[2] = Camera_rotation(camera_2)[2];
	Camera_rotation(camera_3)[3] = Camera_rotation(camera_2)[3];
	Camera_rotation(camera_3)[4] = Camera_rotation(camera_2)[4];
	Camera_rotation(camera_3)[5] = Camera_rotation(camera_2)[5];
	Camera_rotation(camera_3)[6] = Camera_rotation(camera_2)[6];
	Camera_rotation(camera_3)[7] = Camera_rotation(camera_2)[7];
	Camera_rotation(camera_3)[8] = Camera_rotation(camera_2)[8];
	x86_rep_movs32(camera_3 + 0x1D0u, camera_2 + 0x1D0u, 0x10u);
	ProjectionFrustumCopy(camera_3 + 0x30u, camera_2 + 0x30u);
}

/* Quicksorts the camera's second draw list by DrawRecord.sort_order and then by depth, the greatest
   first. */
uint32_t DrawListSortByDepth(uint32_t array, uint32_t low, uint32_t high)
{
	uint32_t array_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0;
	uint32_t stack = 0, stack_8 = 0, saved_high = 0, stack_1FFFFC = 0;

	stack_1FFFFC = low;
	saved_high = high;
	eax = low;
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
		DrawListSortByDepth(array_2, eax, edx);
		eax = edi;
		stack_1FFFFC = eax;
	} while ((int32_t)edi < (int32_t)ebx);
	return eax;
}

/* Gives the camera's projection its near and far planes and its field of view in degrees: builds the
   projection and view-projection matrices (Matrix4x4Invert, Matrix4x4Multiply) and its frustum
   (ProjectionFrustumBuild) from them and the camera's viewport rectangle. PlayerViewSetFieldOfView,
   PlayerCameraUpdate and PlayerViewResetFromSniper call it. */
uint32_t CameraSetProjection(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t fov_degrees)
{
	uint32_t camera_2 = 0, eax = 0, ebx = 0, ecx = 0, frame = 0;
	uint32_t stack_1FFFF4 = 0, saved_far_plane = 0, saved_near_plane = 0;
	float stack = 0, stack_48 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	saved_near_plane = near_plane;
	saved_far_plane = far_plane;
	camera_2 = camera;
	ebx = camera_2 + 0x1D0u;
	f0 = x87_tan(x87_round(x87_round(x87_float(fov_degrees) * 0.017453292f) * 0.5));
	x86_rep_stos32(ebx, 0u, 0x10u);
	stack_1FFFF4 = MEM32(camera_2 + 0x2C8u) - MEM32(camera_2 + 0x2C0u);
	ecx = MEM32(camera_2 + 0x2CCu) - MEM32(camera_2 + 0x2C4u);
	MEM32(camera_2 + 0x2ACu) = near_plane;
	MEM32(camera_2 + 0x2B0u) = far_plane;
	stack_200000 = (float)f0;
	f0 = atan2(x87_round(x87_round(x87_round(f0 * x87_float(near_plane)) / x87_round((double)(int32_t)stack_1FFFF4 / (double)(int32_t)ecx)) / x87_float(near_plane)), 1.0);
	f0 = x87_round(f0 + f0);
	f1 = x87_float(near_plane);
	f1 = x87_round(f1 + f1);
	f2 = x87_round(stack_200000 * f1);
	stack_200000 = (float)x87_round(x87_tan(x87_round(f0 * 0.5)) * f1);
	stack_1FFFF4 = float_to_bits((float)x87_round(x87_float(far_plane) / x87_round(x87_float(far_plane) - x87_float(near_plane))));
	t1 = f2;
	f2 = f0;
	f0 = t1;
	MEMF(camera_2 + 0x2B4u) = (float)f2;
	ecx = stack_1FFFF4;
	f2 = x87_round(0.5 * f0);
	MEM32(camera_2 + 0x1F8u) = ecx;
	stack = (float)f2;
	MEMF(camera_2 + 0x2A0u) = (float)f2;
	f2 = x87_round(stack_200000 * 0.5);
	stack_48 = (float)f2;
	MEMF(camera_2 + 0x2A4u) = (float)f2;
	f0 = x87_round(1.0 / f0);
	MEMF(camera_2 + 0x2A8u) = (float)x87_round(stack_200000 * f0);
	t2 = f1;
	f1 = f0;
	f0 = t2;
	MEMF(ebx) = (float)x87_round(f1 * f0);
	MEMF(camera_2 + 0x1E4u) = (float)x87_round(f0 / stack_200000);
	f0 = -x87_round(x87_float(stack_1FFFF4) * x87_float(near_plane));
	MEMF(camera_2 + 0x208u) = (float)f0;
	MEM32(camera_2 + 0x1FCu) = 0x3F800000u;
	Matrix4x4Invert(ecx, frame, ebx);
	Matrix4x4Multiply(camera_2 + 0x210u, camera_2 + 0x150u, ebx);
	Matrix4x4Multiply(camera_2 + 0x250u, frame, camera_2 + 0x190u);
	eax = ProjectionFrustumBuild(camera_2 + 0x30u, saved_near_plane, saved_far_plane, float_to_bits(-stack), float_to_bits(stack), float_to_bits(stack_48), float_to_bits(-stack_48));
	g_esp = g_esp + 0x40u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[5];
	uint32_t at_20[9];
} CameraBuildViewProjectionMatrices_Locals;

/* Puts a camera at a position with a rotation and rebuilds from them its view, world, view-projection
   and inverse matrices, its frustum planes in the world and its forward. */
uint32_t CameraBuildViewProjectionMatrices(uint32_t camera, uint32_t orientation, uint32_t position)
{
	CameraBuildViewProjectionMatrices_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, orientation_2 = 0, position_2 = 0;
	uint32_t saved_camera = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (CameraBuildViewProjectionMatrices_Locals *)XBOX_PTR(frame);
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
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	MEM32(esi + 0x174u) = ecx;
	edx = MEM32(orientation_2 + 0x20u);
	MEM32(esi + 0x17Cu) = 0u;
	MEM32(esi + 0x178u) = edx;
	MEMF(esi + 0x180u) = (float)-x87_round(x87_round(x87_round(FLOAT_AT(orientation_2 + 0x18u) * FLOAT_AT(position_2 + 8u)) + x87_round(FLOAT_AT(orientation_2) * FLOAT_AT(position_2))) + x87_round(FLOAT_AT(orientation_2 + 0xCu) * FLOAT_AT(position_2 + 4u)));
	MEMF(esi + 0x184u) = (float)-x87_round(x87_round(x87_round(FLOAT_AT(orientation_2 + 0x1Cu) * FLOAT_AT(position_2 + 8u)) + x87_round(FLOAT_AT(position_2 + 4u) * FLOAT_AT(orientation_2 + 0x10u))) + x87_round(FLOAT_AT(orientation_2 + 4u) * FLOAT_AT(position_2)));
	f0 = x87_round(x87_round(FLOAT_AT(orientation_2 + 8u) * FLOAT_AT(position_2)) + x87_round(FLOAT_AT(position_2 + 4u) * FLOAT_AT(orientation_2 + 0x14u)));
	f1 = x87_round(FLOAT_AT(orientation_2 + 0x20u) * FLOAT_AT(position_2 + 8u));
	MEM32(esi + 0x18Cu) = 0x3F800000u;
	MEMF(esi + 0x188u) = (float)-x87_round(f0 + f1);
	Matrix4x4Invert(ecx, frame + 0x44u, esi + 0x1D0u);
	Matrix4x4Multiply(esi + 0x210u, esi + 0x150u, esi + 0x1D0u);
	Matrix4x4Multiply(esi + 0x250u, frame + 0x44u, esi + 0x190u);
	PlaneSetTransform(esi + 0x90u, esi + 0x30u, orientation_2, position_2);
	local->at_20[0] = 0x3F800000u;
	local->at_20[1] = 0u;
	local->at_20[2] = 0u;
	local->at_20[3] = 0u;
	local->at_20[4] = 0x3F800000u;
	local->at_20[5] = 0u;
	local->at_20[6] = 0u;
	local->at_20[7] = 0u;
	local->at_20[8] = 0x3F800000u;
	PlaneSetTransformInverse(esi + 0xF0u, esi + 0x90u, frame + 0x20u, frame);
	local->at_C[0] = 0u;
	local->at_C[1] = 0u;
	local->at_C[2] = 0x3F800000u;
	local->at_C[3] = 0u;
	local->at_C[4] = frame + 0xCu;
	esi += 0x290u;
	eax = esi;
	ebx = ebp;
	ecx = local->at_C[4];
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
	t1 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
	MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = esi;
	ecx = saved_camera;
	MEMF(esi + 0xCu) = (float)x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) + x87_float(local->at_C[3]));
	g_esp = g_esp + 0x84u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
	uint32_t at_18[3];
	uint32_t at_24[9];
} CameraBuildLookAt_Locals;

/* Puts a camera at a point looking at another, with the up vector given
   (CameraBuildViewProjectionMatrices). */
void CameraBuildLookAt(uint32_t camera_object, uint32_t eye, uint32_t target, uint32_t up)
{
	CameraBuildLookAt_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, eye_2 = 0, frame = 0, ignored = 0, position = 0, target_2 = 0, up_2 = 0;
	uint32_t saved_camera_object = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (CameraBuildLookAt_Locals *)XBOX_PTR(frame);
	saved_camera_object = camera_object;
	target_2 = target;
	eye_2 = eye;
	eax = frame + 0x18u;
	f1 = x87_round(FLOAT_AT(target_2 + 4u) - FLOAT_AT(eye_2 + 4u));
	t1 = x87_round(FLOAT_AT(target_2 + 8u) - FLOAT_AT(eye_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(target_2) - FLOAT_AT(eye_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	VectorNormalize(frame + 0x18u, &ignored, &ignored64);
	up_2 = up;
	ecx = frame + 0x18u;
	eax = frame;
	f0 = x87_round(x87_round(FLOAT_AT(up_2 + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(up_2 + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(up_2 + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(up_2) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(up_2) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(up_2 + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	VectorNormalize(frame, &ignored, &ignored64);
	ebx = frame + 0x18u;
	ecx = frame;
	eax = frame + 0xCu;
	f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
	f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax) = (float)f0;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	ecx = local->at_C[0];
	edx = local->at_18[0];
	local->at_24[0] = local->at_0[0];
	eax = local->at_0[1];
	local->at_24[1] = ecx;
	ecx = local->at_C[1];
	local->at_24[2] = edx;
	edx = local->at_18[1];
	local->at_24[3] = eax;
	eax = local->at_0[2];
	local->at_24[4] = ecx;
	ecx = local->at_C[2];
	local->at_24[5] = edx;
	edx = local->at_18[2];
	local->at_24[6] = eax;
	local->at_24[7] = ecx;
	position = eye;
	local->at_24[8] = edx;
	CameraBuildViewProjectionMatrices(saved_camera_object, frame + 0x24u, position);
	g_esp = g_esp + 0x48u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[12];
	uint32_t at_18[4];
	float at_28[2];
} CameraProjectToScreen_Locals;

/* Where a world point falls in the camera's viewport: x and y, or -1 and -1 when it is behind the
   camera. */
uint32_t CameraProjectToScreen(uint32_t camera, uint32_t world_point, uint32_t screen_x, uint32_t screen_y)
{
	CameraProjectToScreen_Locals *local = NULL;
	uint32_t camera_2 = 0, camera_3 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, ignored = 0, world_point_2 = 0, world_point_3 = 0;
	uint32_t saved_screen_x = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (CameraProjectToScreen_Locals *)XBOX_PTR(frame);
	saved_screen_x = screen_x;
	camera_2 = camera;
	ecx = MEM32(camera_2 + 0x1B4u);
	edx = MEM32(camera_2 + 0x1B8u);
	local->at_0[0] = MEM32(camera_2 + 0x1B0u);
	local->at_0[1] = ecx;
	local->at_0[2] = edx;
	world_point_2 = world_point;
	camera_3 = camera;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(world_point_2 + 4u) - FLOAT_AT(camera_3 + 4u));
	t1 = x87_round(FLOAT_AT(world_point_2 + 8u) - FLOAT_AT(camera_3 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(world_point_2) - FLOAT_AT(camera_3));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	eax = frame;
	ebx = eax;
	ecx = frame + 0xCu;
	f0 = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
	t2 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 < t2)
	{
		MEM32(screen_x) = 0xFFFFFFFFu;
		MEM32(screen_y) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x38u;
		return eax;
	}
	world_point_3 = world_point;
	ecx = MEM32(world_point_3);
	edx = MEM32(world_point_3 + 4u);
	eax = MEM32(world_point_3 + 8u);
	local->at_18[0] = ecx;
	local->at_18[1] = edx;
	local->at_18[2] = eax;
	local->at_18[3] = 0x3F800000u;
	Matrix4x4TransformPointProjective(frame + 0x28u, frame + 0x18u, camera_2 + 0x210u);
	edi = MEM32(camera_2 + 0x2C0u);
	ecx = MEM32(camera_2 + 0x2C8u) - edi;
	f0 = x87_round(x87_round((double)local->at_28[0] + 1.0) * 0.5);
	local->at_28[1] = (float)x87_round(x87_round((double)local->at_28[1] + 1.0) * 0.5);
	MEM32(saved_screen_x) = x87_ftol(x87_round((double)(int32_t)ecx * f0)) + edi;
	edi = MEM32(camera_2 + 0x2CCu);
	eax = x87_ftol(x87_round((double)(int32_t)(edi - MEM32(camera_2 + 0x2C4u)) * (double)local->at_28[1]));
	MEM32(screen_y) = edi - eax;
	g_esp = g_esp + 0x38u;
	return eax;
}

/* Quicksorts the camera's first draw list by DrawRecord.sort_order and then by the resource its
   sort_handle names, so that records alike are drawn together. */
void DrawListSortByState(uint32_t array, uint32_t low, uint32_t high)
{
	bool L_113BB7 = false;
	uint32_t array_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0, saved_ebx = 0, stack_C = 0, saved_high = 0, stack_1FFFFC = 0;

	stack_1FFFFC = low;
	saved_high = high;
	eax = low;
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
					vc_object_cache_handle = MEM32(eax + 0x44u);
					if (vc_object_cache_handle == MEM32(stack + 0x44u))
					{
						stack_C = stack_C + 1u;
						esi += 4u;
					}
					else
					{
						if (vc_object_cache_handle == vcObjectCacheHandle)
						{
							ebx = vcObjectCacheData;
							L_113BB7 = true;
						}
						if (!L_113BB7 && (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u))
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
								vcObjectCacheHandle = vc_object_cache_handle;
								vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(vc_object_cache_handle >> 16) + 0x6Cu));
								vcObjectCacheData = vc_object_cache_data;
								ebx = vc_object_cache_data;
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
		DrawListSortByState(array_2, eax, ebp);
		stack_1FFFFC = ebx;
		if ((int32_t)saved_high <= (int32_t)ebx)
			break;
		ecx = saved_high;
		eax = ebx;
	}
}

/* Gives a camera its perspective from the near and far planes and the near plane's width and height:
   projection matrix, field of view, frustum planes, the other matrices, and its viewport (the rectangle
   given, or the whole screen). */
uint32_t ProjectionSetup(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t width, uint32_t height, uint32_t rect)
{
	uint32_t eax = 0, edx = 0, esi = 0;
	uint32_t saved_rect = 0;
	float stack = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_rect = rect;
	esi = camera;
	f0 = x87_round(x87_float(far_plane) / x87_round(x87_float(far_plane) - x87_float(near_plane)));
	Camera_near_plane_BITS(esi) = near_plane;
	edx = esi + 0x1D0u;
	Camera_view_matrix(esi)[0] = 1.0;
	Camera_view_matrix(esi)[1] = 0.0f;
	Camera_view_matrix(esi)[2] = 0.0f;
	Camera_view_matrix(esi)[3] = 0.0f;
	Camera_view_matrix(esi)[4] = 0.0f;
	Camera_view_matrix(esi)[5] = 1.0;
	Camera_view_matrix(esi)[6] = 0.0f;
	Camera_view_matrix(esi)[7] = 0.0f;
	Camera_view_matrix(esi)[8] = 0.0f;
	Camera_view_matrix(esi)[9] = 0.0f;
	Camera_view_matrix(esi)[10] = 1.0;
	Camera_view_matrix(esi)[11] = 0.0f;
	Camera_view_matrix(esi)[12] = 0.0f;
	Camera_view_matrix(esi)[13] = 0.0f;
	Camera_view_matrix(esi)[14] = 0.0f;
	Camera_view_matrix(esi)[15] = 1.0;
	f1 = x87_float(near_plane);
	f1 = x87_round(f1 + f1);
	f2 = atan2(x87_round(x87_float(width) / f1), 1.0);
	Camera_field_of_view(esi) = (float)x87_round(f2 + f2);
	stack = (float)x87_round(x87_float(width) * 0.5);
	Camera_half_width(esi) = stack;
	Camera_far_plane_BITS(esi) = far_plane;
	stack_200000 = (float)x87_round(x87_float(height) * 0.5);
	f2 = x87_round(1.0 / x87_float(width));
	Camera_half_height(esi) = stack_200000;
	Camera_aspect(esi) = (float)x87_round(x87_float(height) * f2);
	x86_rep_stos32(edx, 0u, 0x10u);
	MEMF(edx) = (float)x87_round(f2 * f1);
	Camera_projection_matrix(esi)[11] = 1.0;
	Camera_projection_matrix(esi)[5] = (float)x87_round(f1 / x87_float(height));
	Camera_projection_matrix(esi)[10] = (float)f0;
	Camera_projection_matrix(esi)[14] = (float)-x87_round(f0 * x87_float(near_plane));
	ProjectionFrustumBuild(esi + 0x30u, near_plane, far_plane, float_to_bits(-stack), float_to_bits(stack), float_to_bits(stack_200000), float_to_bits(-stack_200000));
	CameraBuildViewProjectionMatrices(esi, esi + 0xCu, esi);
	MEM32(esi + 0x2BCu) = 0u;
	DoNothing();
	eax = saved_rect;
	esi += 0x2C0u;
	if (eax == 0u)
		return vcScreenGetRect(esi);
	eax = vcRectCopy(esi, eax);
	return eax;
}

/* Sets a camera's rectangle on the screen (the whole screen with none) and its projection from its near
   plane, its far plane and its field of view in degrees, the other angle from the rectangle's shape
   (ProjectionSetup). */
uint32_t CameraSetPerspective(uint32_t camera, uint32_t near_plane, uint32_t far_plane, uint32_t field_of_view, uint32_t screen_rect)
{
	uint32_t camera_2 = 0, esi = 0, screen_rect_2 = 0;
	uint32_t saved_near_plane = 0;
	float stack = 0;
	double f0 = 0, f1 = 0;

	saved_near_plane = near_plane;
	DoNothing();
	screen_rect_2 = screen_rect;
	camera_2 = camera;
	esi = camera_2 + 0x2C0u;
	if (screen_rect_2 == 0u)
		vcScreenGetRect(esi);
	else
		vcRectCopy(esi, screen_rect_2);
	f0 = x87_round(x87_float(field_of_view) * 0.017453292f);
	f1 = x87_tan(x87_round(0.5 * f0));
	stack = (float)f1;
	f1 = atan2(x87_round(x87_round(x87_round(f1 * x87_float(saved_near_plane)) / x87_round((double)(int32_t)(MEM32(esi + 8u) - MEM32(esi)) / (double)(int32_t)(MEM32(esi + 0xCu) - MEM32(esi + 4u)))) / x87_float(saved_near_plane)), 1.0);
	MEMF(camera_2 + 0x2B4u) = (float)f0;
	f0 = x87_float(saved_near_plane);
	f0 = x87_round(f0 + f0);
	return ProjectionSetup(camera_2, saved_near_plane, far_plane, float_to_bits((float)x87_round(f0 * stack)), float_to_bits((float)x87_round(x87_tan(x87_round((float)x87_round(f1 + f1) * 0.5)) * f0)), esi);
}

/* Points a camera's two sorted arrays at the records of its draw lists and sorts them
   (DrawListSortByState, DrawListSortByDepth). */
uint32_t CameraSortDrawLists(uint32_t camera)
{
	uint32_t camera_2 = 0, eax = 0, ecx = 0, edx = 0;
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
	union { uint32_t u; float f; } at_0[3];
} ProjectionFrustumBuild_Locals;

/* Builds the six planes of a view frustum from the near and far distances and the near plane's left,
   right, top and bottom. */
uint32_t ProjectionFrustumBuild(uint32_t frustum, uint32_t near_distance, uint32_t far_distance, uint32_t left, uint32_t right, uint32_t top, uint32_t bottom)
{
	ProjectionFrustumBuild_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, frame = 0, ignored = 0;
	uint32_t saved_frustum = 0;
	float stack_1FFFF4 = 0;
	double f0 = 0, ignored64 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (ProjectionFrustumBuild_Locals *)XBOX_PTR(frame);
	saved_frustum = frustum;
	local->at_0[2].f = (float)-x87_float(left);
	local->at_0[0].u = near_distance;
	local->at_0[1].u = 0u;
	VectorNormalize(frame, &ignored, &ignored64);
	esi = saved_frustum;
	edx = local->at_0[1].u;
	MEMF(esi + 0x20u) = (float)x87_float(local->at_0[0].u);
	eax = local->at_0[2].u;
	f0 = -x87_float(near_distance);
	MEM32(esi + 0x24u) = edx;
	stack_1FFFF4 = (float)f0;
	local->at_0[0].f = (float)f0;
	MEM32(esi + 0x28u) = eax;
	MEM32(esi + 0x2Cu) = 0u;
	local->at_0[1].u = 0u;
	local->at_0[2].u = right;
	VectorNormalize(frame, &ignored, &ignored64);
	eax = local->at_0[0].u;
	ecx = local->at_0[1].u;
	MEM32(esi + 0x38u) = local->at_0[2].u;
	MEM32(esi + 0x30u) = eax;
	MEM32(esi + 0x34u) = ecx;
	MEM32(esi + 0x3Cu) = 0u;
	local->at_0[0].u = 0u;
	local->at_0[1].f = stack_1FFFF4;
	local->at_0[2].u = top;
	VectorNormalize(frame, &ignored, &ignored64);
	ecx = local->at_0[1].u;
	eax = local->at_0[0].u;
	edx = local->at_0[2].u;
	local->at_0[2].f = (float)-x87_float(bottom);
	MEM32(esi + 0x44u) = ecx;
	MEM32(esi + 0x40u) = eax;
	MEM32(esi + 0x48u) = edx;
	MEM32(esi + 0x4Cu) = 0u;
	local->at_0[0].u = 0u;
	local->at_0[1].u = near_distance;
	VectorNormalize(frame, &ignored, &ignored64);
	eax = local->at_0[1].u;
	ecx = local->at_0[2].u;
	MEM32(esi + 0x50u) = local->at_0[0].u;
	MEM32(esi + 0x54u) = eax;
	MEM32(esi + 0x58u) = ecx;
	MEM32(esi + 0x5Cu) = 0u;
	MEM32(esi) = 0u;
	MEM32(esi + 4u) = 0u;
	MEM32(esi + 8u) = 0x3F800000u;
	MEM32(esi + 0xCu) = near_distance;
	MEM32(esi + 0x10u) = 0u;
	MEM32(esi + 0x14u) = 0u;
	MEM32(esi + 0x18u) = 0xBF800000u;
	MEMF(esi + 0x1Cu) = (float)-x87_float(far_distance);
	g_esp = g_esp + 0xCu;
	return eax;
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
