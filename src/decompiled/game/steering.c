/**
 *    Name:        game/steering.c
 *    Description: the game's steering, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Registers the steerings, GameObject family 10, and its 17 types. */
uint32_t SteeringFamilyRegister(void)
{
	uint32_t ignored = 0, result = 0;

	x86_rep_stos32(SteeringFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(SteeringFamily_VA) = SteeringFamilyName_VA;
	GameObjectFamily_startup(SteeringFamily_VA) = 0u;
	GameObjectFamily_shutdown(SteeringFamily_VA) = 0u;
	GameObjectFamily_version(SteeringFamily_VA) = 0u;
	GameObjectFamily_type_count(SteeringFamily_VA) = 0x11u;
	LevelBoundsSteering_Register(SteeringFamily_VA);
	TurnToPointSteering_Register(SteeringFamily_VA);
	TurnToHeadingSteering_Register(SteeringFamily_VA);
	FaceObjectSteering_Register(SteeringFamily_VA);
	StayAtOffsetSteering_Register(SteeringFamily_VA);
	StrafeAttackSteering_Register(SteeringFamily_VA);
	LookAroundSteering_Register(SteeringFamily_VA);
	HoldInputSteering_Register(SteeringFamily_VA);
	MaintainDistSteering_Register(SteeringFamily_VA);
	FollowWithinRangeSteering_Register(SteeringFamily_VA);
	MoveToPointSteering_Register(SteeringFamily_VA);
	TurnToTargetSteering_Register(SteeringFamily_VA);
	FollowAtOffsetSteering_Register(SteeringFamily_VA);
	FollowPathSteering_Register(SteeringFamily_VA);
	AttachToObjectSteering_Register(SteeringFamily_VA);
	LandingSteering_Register(SteeringFamily_VA);
	GameObjectRegisterFamily(0xAu, SteeringFamily_VA, &result, &ignored);
	return result;
}

/* Stops an entity: destroys its turn_steering when destroy_turn is set and its move_steering when
   destroy_move is, and zeroes its controls. */
uint32_t SteeringDestroy(uint32_t entity_handle, uint32_t destroy_turn, uint32_t destroy_move)
{
	uint32_t edi = 0, entity = 0, entity_2 = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, result = 0;
	uint32_t destroy_move_2 = 0;

	destroy_move_2 = destroy_move;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	result = destroy_turn;
	edi = 0u;
	if (result != 0u)
	{
		result = Entity_turn_steering(entity_2);
		if (result != edi)
		{
			GameObjectDestroy(result, &result, &ignored, &ignored_2);
			Entity_turn_steering(entity_2) = edi;
		}
	}
	if (destroy_move_2 != edi)
	{
		result = Entity_move_steering(entity_2);
		if (result != edi)
		{
			GameObjectDestroy(result, &result, &ignored, &ignored_2);
			Entity_move_steering(entity_2) = edi;
		}
	}
	Entity_control_boost(entity_2) = 0.0f;
	Entity_control_forward(entity_2) = 0.0f;
	Entity_control_sideways(entity_2) = 0.0f;
	Entity_control_jetpack(entity_2) = 0.0f;
	Entity_turn(entity_2) = 0.0f;
	Entity_control_pitch(entity_2) = 0.0f;
	Entity_control_roll(entity_2) = 0.0f;
	return result;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t reached;
} SteeringFinish_Locals;

/* Reports that a steering is done: sends message 0xF005 (kind: 0 a move, 1 a turn; and 1 when it got
   there, 0 when it gave up) to its redirect, or without one to its entity, destroying the steering first
   when asked. */
uint32_t SteeringFinish(uint32_t steering_handle, uint32_t object, uint32_t kind, uint32_t reached, uint32_t destroy)
{
	SteeringFinish_Locals *local = NULL;
	uint32_t answered = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, receiver = 0, redirect = 0, steering = 0, steering_handle_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (SteeringFinish_Locals *)XBOX_PTR(frame);
	steering = object;
	redirect = Steering_redirect(steering);
	receiver = redirect;
	if (redirect == 0u)
		receiver = Steering_entity_handle(steering);
	steering_handle_2 = steering_handle;
	local->reached = reached;
	local->at_0 = kind;
	if (destroy != 0u)
		GameObjectDestroy(steering_handle_2, &ignored, &ignored_2, &ignored_3);
	GameObjectSendMessage(0xF005u, steering_handle_2, receiver, frame, 8u, 0u, &answered, &ignored_2, &ignored_3);
	g_esp = g_esp + 8u;
	return answered;
}

/* As a steering ends: clears its entity's move_steering (turn 0) or turn_steering (turn 1); a redirected
   steering only drops its redirect and leaves the entity's handle alone. */
void SteeringClearEntitySlot(uint32_t object, uint32_t slot)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, steering = 0;

	steering = object;
	if (Steering_redirect(steering) != 0u)
	{
		Steering_redirect(steering) = 0u;
		return;
	}
	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
		MEM32(entity + slot * 4u + 0xA0u) = 0u;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	union { uint32_t u; float f; } at_C[3];
	float at_18;
	float position_y;
	float position_z;
	uint8_t gap_24[40];
	uint32_t at_4C;
	uint32_t at_50;
	uint32_t at_54[3];
} ObjectPointAtOffset_Locals;

/* The point at an offset from an object: in its own axes when the first argument is set
   (vcTransformPoint), else in the world's; when the second is set the object's position is first pulled
   inside the level's box (LevelGetBounds) less a margin. FollowAtOffsetSteering and the path moves
   (FollowPathSteeringMoveToPoint, FollowPathSteeringRetargetPoint) use it. */
void ObjectPointAtOffset(uint32_t own_frame, uint32_t keep_in_level, uint32_t entity, uint32_t offset, uint32_t point_out)
{
	ObjectPointAtOffset_Locals *local = NULL;
	uint32_t base_point = 0, base_point_2 = 0, bounds_centre = 0, bounds_centre_2 = 0, bounds_centre_3 = 0, bounds_max = 0, bounds_min = 0, bounds_min_2 = 0, clamped = 0, entity_2 = 0, frame = 0, from_centre = 0, from_centre_2 = 0, half_size = 0, half_size_2 = 0, in_level = 0, position_2 = 0, size = 0, size_2 = 0, vector3 = 0, vector3_2 = 0;
	float position_y = 0, position_z = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	local = (ObjectPointAtOffset_Locals *)XBOX_PTR(frame);
	local->at_4C = own_frame;
	local->at_50 = keep_in_level;
	local->at_54[0] = entity;
	local->at_54[1] = offset;
	local->at_54[2] = point_out;
	entity_2 = local->at_54[0];
	position_y = Vector3_y(Entity_position_VA(entity_2));
	position_z = Vector3_z(Entity_position_VA(entity_2));
	local->at_18 = Vector3_x(Entity_position_VA(entity_2));
	in_level = local->at_50;
	local->position_y = position_y;
	local->position_z = position_z;
	if (in_level == 0u)
	{
		base_point = frame + 0x18u;
		if (local->at_4C == 0u)
		{
			local->at_4C = base_point;
			base_point_2 = local->at_4C;
			vector3 = local->at_54[1];
			vector3_2 = local->at_54[2];
			y = x87_round((double)Vector3_y(base_point_2) + (double)Vector3_y(vector3));
			t1 = x87_round((double)Vector3_z(base_point_2) + (double)Vector3_z(vector3));
			Vector3_x(vector3_2) = (float)x87_round((double)Vector3_x(base_point_2) + (double)Vector3_x(vector3));
			Vector3_y(vector3_2) = (float)y;
			Vector3_z(vector3_2) = (float)t1;
			g_esp = g_esp + 0x60u;
			return;
		}
		vcTransformPoint(local->at_54[2], entity_2 + 0x30u, local->at_54[1], base_point);
		g_esp = g_esp + 0x60u;
		return;
	}
	LevelGetBounds(LevelInPlay, frame + 0x30u);
	vcObjectCacheResolveFields(LevelInPlay, frame + 0x50u, frame + 0x54u);
	bounds_max = frame + 0x3Cu;
	bounds_min = frame + 0x30u;
	size = frame;
	f1 = x87_round(FLOAT_AT(bounds_max + 4u) - FLOAT_AT(bounds_min + 4u));
	t2 = x87_round(FLOAT_AT(bounds_max + 8u) - FLOAT_AT(bounds_min + 8u));
	MEMF(size) = (float)x87_round(FLOAT_AT(bounds_max) - FLOAT_AT(bounds_min));
	MEMF(size + 4u) = (float)f1;
	MEMF(size + 8u) = (float)t2;
	size_2 = frame;
	half_size = frame;
	f1 = x87_round(FLOAT_AT(size_2 + 4u) * x87_float(0x3F000000u));
	t3 = x87_round(FLOAT_AT(size_2 + 8u) * x87_float(0x3F000000u));
	MEMF(half_size) = (float)x87_round(FLOAT_AT(size_2) * x87_float(0x3F000000u));
	MEMF(half_size + 4u) = (float)f1;
	MEMF(half_size + 8u) = (float)t3;
	bounds_min_2 = frame + 0x30u;
	half_size_2 = frame;
	bounds_centre = frame + 0x24u;
	y = x87_round(FLOAT_AT(bounds_min_2 + 4u) + FLOAT_AT(half_size_2 + 4u));
	t4 = x87_round(FLOAT_AT(bounds_min_2 + 8u) + FLOAT_AT(half_size_2 + 8u));
	Vector3_x(bounds_centre) = (float)x87_round(FLOAT_AT(bounds_min_2) + FLOAT_AT(half_size_2));
	Vector3_y(bounds_centre) = (float)y;
	Vector3_z(bounds_centre) = (float)t4;
	f0 = x87_round(x87_float(local->at_50) + x87_float(local->at_54[0]));
	local->at_0[0].f = (float)x87_round(x87_float(local->at_0[0].u) - f0);
	local->at_0[1].f = (float)x87_round(x87_float(local->at_0[1].u) - f0);
	local->at_0[2].f = (float)x87_round(x87_float(local->at_0[2].u) - f0);
	position_2 = frame + 0x18u;
	bounds_centre_2 = frame + 0x24u;
	from_centre = frame + 0xCu;
	y = x87_round((double)Vector3_y(position_2) - (double)Vector3_y(bounds_centre_2));
	t5 = x87_round((double)Vector3_z(position_2) - (double)Vector3_z(bounds_centre_2));
	Vector3_x(from_centre) = (float)x87_round((double)Vector3_x(position_2) - (double)Vector3_x(bounds_centre_2));
	Vector3_y(from_centre) = (float)y;
	Vector3_z(from_centre) = (float)t5;
	f0 = -x87_float(local->at_0[0].u);
	if (!(x87_float(local->at_C[0].u) < f0))
	{
		if (x87_float(local->at_C[0].u) > x87_float(local->at_0[0].u))
			local->at_C[0].u = local->at_0[0].u;
	}
	else
		local->at_C[0].f = (float)f0;
	f0 = -x87_float(local->at_0[1].u);
	if (!(x87_float(local->at_C[1].u) < f0))
	{
		if (x87_float(local->at_C[1].u) > x87_float(local->at_0[1].u))
			local->at_C[1].u = local->at_0[1].u;
	}
	else
		local->at_C[1].f = (float)f0;
	f0 = -x87_float(local->at_0[2].u);
	if (!(x87_float(local->at_C[2].u) < f0))
	{
		if (x87_float(local->at_C[2].u) > x87_float(local->at_0[2].u))
			local->at_C[2].u = local->at_0[2].u;
	}
	else
		local->at_C[2].f = (float)f0;
	bounds_centre_3 = frame + 0x24u;
	from_centre_2 = frame + 0xCu;
	clamped = frame + 0x18u;
	f1 = x87_round((double)Vector3_y(bounds_centre_3) + (double)Vector3_y(from_centre_2));
	t6 = x87_round((double)Vector3_z(bounds_centre_3) + (double)Vector3_z(from_centre_2));
	MEMF(clamped) = (float)x87_round((double)Vector3_x(bounds_centre_3) + (double)Vector3_x(from_centre_2));
	MEMF(clamped + 4u) = (float)f1;
	MEMF(clamped + 8u) = (float)t6;
	base_point = frame + 0x18u;
	if (local->at_4C == 0u)
	{
		local->at_4C = base_point;
		base_point_2 = local->at_4C;
		vector3 = local->at_54[1];
		vector3_2 = local->at_54[2];
		y = x87_round((double)Vector3_y(base_point_2) + (double)Vector3_y(vector3));
		t1 = x87_round((double)Vector3_z(base_point_2) + (double)Vector3_z(vector3));
		Vector3_x(vector3_2) = (float)x87_round((double)Vector3_x(base_point_2) + (double)Vector3_x(vector3));
		Vector3_y(vector3_2) = (float)y;
		Vector3_z(vector3_2) = (float)t1;
		g_esp = g_esp + 0x60u;
		return;
	}
	vcTransformPoint(local->at_54[2], entity_2 + 0x30u, local->at_54[1], base_point);
	g_esp = g_esp + 0x60u;
}

/* Clears a MoveToPointSteering's four force records (each: in use, weight, force, the function that
   works it out and its argument). */
void MoveToPointSteeringClearForces(uint32_t steering_handle)
{
	uint32_t ecx = 0, force_ptr = 0, forces_left = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	if (steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(steering_handle, &force_ptr, &ignored, &ignored_2);
	else
		force_ptr = GameObjectLastObject;
	ecx = 0u;
	if (force_ptr == 0u)
		return;
	forces_left = 4u;
	force_ptr += 0xCu;
	do
	{
		MEM32(force_ptr - 4u) = ecx;
		MEM32(force_ptr) = ecx;
		MEM32(force_ptr + 4u) = ecx;
		MEM32(force_ptr + 8u) = ecx;
		MEM32(force_ptr + 0xCu) = ecx;
		MEM32(force_ptr + 0x10u) = ecx;
		MEM32(force_ptr + 0x14u) = ecx;
		t1 = forces_left;
		forces_left = t1 - 1u;
		force_ptr += 0x1Cu;
	} while (t1 != 1u);
}

/* Whether a point is outside the level's box (LevelBoundsMin, LevelBoundsMax) drawn in by margin. */
uint32_t PointIsOutsideLevelBounds(uint32_t position, uint32_t margin)
{
	if (x87_round((double)LevelBoundsMin(0) + x87_float(margin)) > (double)Vector3_x(position) || x87_round((double)LevelBoundsMax(0) - x87_float(margin)) < (double)Vector3_x(position) || x87_round((double)LevelBoundsMin(1) + x87_float(margin)) > (double)Vector3_y(position) || x87_round((double)LevelBoundsMax(1) - x87_float(margin)) < (double)Vector3_y(position) || x87_round((double)LevelBoundsMin(2) + x87_float(margin)) > (double)Vector3_z(position) || x87_round((double)LevelBoundsMax(2) - x87_float(margin)) < (double)Vector3_z(position))
		return 1u;
	return 0u;
}

/* Destroys the steering of the first handle and makes a new MoveToPointSteering from the data of the
   second argument, when the entity that data names still exists; hands back the new handle. */
uint32_t MoveToPointSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move_to_point_steering_start = 0, object_handle = 0;
	uint32_t steering_handle_2 = 0;

	steering_handle_2 = steering_handle;
	move_to_point_steering_start = data;
	entity_handle = Steering_entity_handle(move_to_point_steering_start);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	GameObjectDestroy(steering_handle_2, &ignored_3, &ignored, &ignored_2);
	GameObjectCreate(0xAu, 0xAu, move_to_point_steering_start, 0x44u, &object_handle, &ignored, &ignored_2);
	return object_handle;
}

/* The arrival radius of the MoveToPointSteering of a handle, 0 when it is gone. */
double MoveToPointSteeringGetArrivalRadius(uint32_t steering_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, move_to_point_steering = 0, move_to_point_steering_handle = 0;
	double f0 = 0, speed = 0;

	move_to_point_steering_handle = steering_handle;
	if (move_to_point_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(move_to_point_steering_handle, &move_to_point_steering, &ignored, &ignored_2);
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	speed = (double)MoveToPointSteering_speed(move_to_point_steering);
	return speed;
}

/* Sets the flags (+0x78) of the MoveToPointSteering a handle names: FollowPathSteeringRetargetPoint
   gives the one FollowPathSteering made for its next node the flag word of the path steering, after
   setting its destination (MoveToPointSteeringSetDestination, +0x7C) and its vector
   (MoveToPointSteeringSetPassDirection, +0x9C). */
void MoveToPointSteeringSetFlags(uint32_t steering_handle, uint32_t flags)
{
	uint32_t ignored = 0, ignored_2 = 0, move_to_point_steering = 0, move_to_point_steering_handle = 0;

	move_to_point_steering_handle = steering_handle;
	if (move_to_point_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(move_to_point_steering_handle, &move_to_point_steering, &ignored, &ignored_2);
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering != 0u)
		MoveToPointSteering_flags(move_to_point_steering) = flags;
}

typedef volatile struct
{
	float at_0;
	float up_y;
	float up_z;
	float at_C;
	float right_y;
	float right_z;
	float at_18;
	float forward_y;
	float forward_z;
} MoveToPointSteeringSetControls_Locals;

/* Sets an entity's controls (+0x20 forward, +0x24 sideways, +0x28 jetpack) from where the move-to-point
   steering wants to go, each clamped to -1..1. */
void MoveToPointSteeringSetControls(uint32_t handle, uint32_t orientation, uint32_t force)
{
	MoveToPointSteeringSetControls_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, force_3 = 0, force_4 = 0, force_5 = 0, forward = 0, forward_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, matrix3x3 = 0, move_to_point_steering = 0, right = 0, right_2 = 0, spec = 0, speed_limit = 0, speed_sideways = 0, speed_vertical = 0, up = 0, up_2 = 0, vector3 = 0, velocity = 0;
	uint32_t stack_34 = 0, stack_38 = 0, force_2 = 0;
	float stack = 0, stack_2C = 0, stack_30 = 0;
	float forward_y = 0, forward_z = 0, right_x = 0, right_y = 0, right_z = 0, up_x = 0, up_y = 0, up_z = 0;
	double control_forward = 0, control_sideways = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (MoveToPointSteeringSetControls_Locals *)XBOX_PTR(frame);
	force_2 = force;
	matrix3x3 = orientation;
	if (handle != GameObjectLastHandle)
		GameObjectFromHandle(handle, &move_to_point_steering, &ignored, &ignored_2);
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	entity_handle = Steering_entity_handle(move_to_point_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	forward_y = Matrix3x3_yz(matrix3x3);
	local->at_18 = Matrix3x3_xz(matrix3x3);
	forward_z = Matrix3x3_zz(matrix3x3);
	local->forward_y = forward_y;
	right_x = Matrix3x3_xx(matrix3x3);
	local->forward_z = forward_z;
	right_y = Matrix3x3_yx(matrix3x3);
	local->at_C = right_x;
	right_z = Matrix3x3_zx(matrix3x3);
	local->right_y = right_y;
	up_x = Matrix3x3_xy(matrix3x3);
	local->right_z = right_z;
	up_y = Matrix3x3_yy(matrix3x3);
	local->at_0 = up_x;
	up_z = Matrix3x3_zy(matrix3x3);
	local->up_y = up_y;
	local->up_z = up_z;
	velocity = entity_2 + 0x14u;
	forward = frame + 0x18u;
	vector3 = velocity;
	stack_38 = float_to_bits((float)x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(vector3)))));
	right = frame + 0xCu;
	vector3 = velocity;
	stack_2C = (float)x87_round(x87_round(FLOAT_AT(right + 8u) * (double)Vector3_z(vector3)) + x87_round(x87_round(FLOAT_AT(right + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(right) * (double)Vector3_x(vector3))));
	up = frame;
	vector3 = velocity;
	stack = (float)x87_round(x87_round(FLOAT_AT(up + 8u) * (double)Vector3_z(vector3)) + x87_round(x87_round(FLOAT_AT(up + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(up) * (double)Vector3_x(vector3))));
	forward_2 = frame + 0x18u;
	force_3 = force_2;
	stack_30 = (float)x87_round((float)x87_round(x87_round((double)Vector3_z(forward_2) * FLOAT_AT(force_3 + 8u)) + x87_round(x87_round((double)Vector3_y(forward_2) * FLOAT_AT(force_3 + 4u)) + x87_round((double)Vector3_x(forward_2) * FLOAT_AT(force_3)))) + x87_float(stack_38));
	right_2 = frame + 0xCu;
	force_4 = force_2;
	stack_38 = float_to_bits((float)x87_round((double)(float)x87_round(x87_round(FLOAT_AT(right_2 + 8u) * FLOAT_AT(force_4 + 8u)) + x87_round(x87_round(FLOAT_AT(right_2 + 4u) * FLOAT_AT(force_4 + 4u)) + x87_round(FLOAT_AT(right_2) * FLOAT_AT(force_4)))) + stack_2C));
	up_2 = frame;
	force_5 = force_2;
	stack_34 = float_to_bits((float)x87_round(x87_round(FLOAT_AT(up_2 + 8u) * FLOAT_AT(force_5 + 8u)) + x87_round(x87_round(FLOAT_AT(up_2 + 4u) * FLOAT_AT(force_5 + 4u)) + x87_round(FLOAT_AT(up_2) * FLOAT_AT(force_5)))));
	spec = Entity_spec(entity_2);
	stack_34 = float_to_bits((float)x87_round(x87_float(stack_34) + stack));
	if (!(stack_30 >= 0.0f))
		speed_limit = EntitySpec_speed_backward(spec);
	else
		speed_limit = EntitySpec_speed_forward(spec);
	if (!(FLOAT_AT(speed_limit) > 0.0f))
		control_forward = 0.0f;
	else
		control_forward = x87_round(stack_30 / FLOAT_AT(speed_limit));
	speed_sideways = EntitySpec_speed_sideways(spec);
	if (!(FLOAT_AT(speed_sideways) > 0.0f))
		stack_38 = 0u;
	else
		stack_38 = float_to_bits((float)x87_round(x87_float(stack_38) / FLOAT_AT(speed_sideways)));
	speed_vertical = EntitySpec_speed_vertical(spec);
	if (!(FLOAT_AT(speed_vertical) > 0.0f))
		stack_34 = 0u;
	else
		stack_34 = float_to_bits((float)x87_round(x87_float(stack_34) / FLOAT_AT(speed_vertical)));
	if (!(control_forward < -1.0))
	{
		if (control_forward > 1.0)
			control_forward = 1.0;
	}
	else
		control_forward = -1.0;
	Entity_control_forward(entity_2) = (float)control_forward;
	if (!(x87_float(stack_38) < -1.0))
	{
		if (!(x87_float(stack_38) > 1.0))
			control_sideways = x87_float(stack_38);
		else
			control_sideways = 1.0;
	}
	else
		control_sideways = -1.0;
	Entity_control_sideways(entity_2) = (float)control_sideways;
	if (x87_float(stack_34) < -1.0)
	{
		Entity_control_jetpack(entity_2) = (float)-1.0;
		g_esp = g_esp + 0x24u;
		return;
	}
	if (x87_float(stack_34) > 1.0)
	{
		Entity_control_jetpack(entity_2) = (float)1.0;
		g_esp = g_esp + 0x24u;
		return;
	}
	Entity_control_jetpack(entity_2) = (float)x87_float(stack_34);
	g_esp = g_esp + 0x24u;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} MoveToPointSteeringCheckArrived_Locals;

/* Whether a MoveToPointSteering has arrived, reporting it once (SteeringFinish): within its arrival
   radius of the destination (height ignored for walkers) or, with flag 0x10, past it; with flag 2 only
   once the entity has all but stopped; with flag 1 once it is farther than the radius. */
uint32_t MoveToPointSteeringCheckArrived(uint32_t steering, uint32_t entity, uint32_t own_handle)
{
	MoveToPointSteeringCheckArrived_Locals *local = NULL;
	uint8_t flags = 0, flags_2 = 0;
	uint32_t destination = 0, destination_2 = 0, destroy = 0, ebx = 0, frame = 0, from_destination = 0, from_destination_2 = 0, ignored = 0, passed = 0, position = 0, to_destination = 0, vector3 = 0, vector3_2 = 0, velocity = 0, velocity_2 = 0;
	uint32_t own_handle_2 = 0;
	float stack = 0;
	double length = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (MoveToPointSteeringCheckArrived_Locals *)XBOX_PTR(frame);
	own_handle_2 = own_handle;
	position = entity + 8u;
	destination = steering + 0x7Cu;
	vector3_2 = position;
	to_destination = frame;
	y = x87_round((double)Vector3_y(destination) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(destination) - (double)Vector3_z(vector3_2));
	Vector3_x(to_destination) = (float)x87_round((double)Vector3_x(destination) - (double)Vector3_x(vector3_2));
	Vector3_y(to_destination) = (float)y;
	Vector3_z(to_destination) = (float)t1;
	if (MEM32(EntitySpec_walks(Entity_spec(entity))) != 0u)
		local->at_4 = 0u;
	VectorNormalize(frame, &ignored, &length);
	stack = (float)length;
	flags = (uint8_t)MoveToPointSteering_flags(steering);
	if ((flags & 1u) == 0u)
	{
		passed = 0u;
		if ((flags & 0x10u) != 0u)
		{
			vector3 = position;
			destination_2 = steering + 0x7Cu;
			from_destination = frame + 0xCu;
			y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(destination_2));
			t2 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(destination_2));
			Vector3_x(from_destination) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(destination_2));
			Vector3_y(from_destination) = (float)y;
			Vector3_z(from_destination) = (float)t2;
			velocity = steering + 0x9Cu;
			from_destination_2 = frame + 0xCu;
			vector3_2 = velocity;
			if ((float)x87_round(x87_round((double)Vector3_z(from_destination_2) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(from_destination_2) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(from_destination_2) * (double)Vector3_x(vector3_2)))) > 0.0f)
			{
				vector3 = velocity;
				if (stack <= (float)x87_round(sqrt(x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3)))))))
					passed = 1u;
			}
		}
		if (!(stack < (double)MoveToPointSteering_speed(steering)) && MoveToPointSteering_braking(steering) == 0u && passed == 0u)
		{
			MoveToPointSteering_arrival_sent(steering) = 0u;
			g_esp = g_esp + 0x18u;
			return 0u;
		}
		flags_2 = (uint8_t)MoveToPointSteering_flags(steering);
		if ((flags_2 & 2u) == 0u)
		{
			if (MoveToPointSteering_arrival_sent(steering) == 0u)
			{
				MoveToPointSteering_arrival_sent(steering) = 1u;
				SteeringFinish(own_handle_2, steering, 0u, 1u, ~(uint32_t)(flags_2 >> 3) & 1u);
			}
			g_esp = g_esp + 0x18u;
			return 1u;
		}
		velocity_2 = entity + 0x14u;
		vector3 = velocity_2;
		vector3_2 = velocity_2;
		if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))) < 4.0))
		{
			MoveToPointSteering_arrival_sent(steering) = 0u;
			g_esp = g_esp + 0x18u;
			return 0u;
		}
		ebx = 0u;
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		if (MoveToPointSteering_arrival_sent(steering) == 0u)
		{
			destroy = ~(MoveToPointSteering_flags(steering) >> 3) & 1u;
			MoveToPointSteering_arrival_sent(steering) = 1u;
			SteeringFinish(own_handle_2, steering, ebx, 1u, destroy);
		}
		MoveToPointSteering_braking(steering) = ebx;
		g_esp = g_esp + 0x18u;
		return 1u;
	}
	if (!(stack > (double)MoveToPointSteering_speed(steering)))
	{
		MoveToPointSteering_arrival_sent(steering) = 0u;
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	if (MoveToPointSteering_arrival_sent(steering) == 0u)
		SteeringFinish(own_handle_2, steering, 0u, 1u, ~(uint32_t)(flags >> 3) & 1u);
	MoveToPointSteering_arrival_sent(steering) = 1u;
	g_esp = g_esp + 0x18u;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[12];
	float at_18[3];
} MoveToPointSteeringUpdate_Locals;

/* The MoveToPointSteering's update: until it has arrived, sets the entity's controls from its forces,
   forward limited to the steering's speed; gives up when the destination leaves the level's box or stays
   out of sight (flag 0x800); boosts (flag 0x40) while the destination runs ahead faster than 0.9 of top
   speed. */
uint32_t MoveToPointSteeringUpdate(uint32_t entry, uint32_t object, uint32_t time)
{
	MoveToPointSteeringUpdate_Locals *local = NULL;
	bool L_0D47E1 = false;
	uint8_t flags = 0;
	uint32_t answered = 0, arrived = 0, blocked = 0, destination_2 = 0, entity = 0, forward = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move_to_point_steering = 0, now = 0, outside = 0, position = 0, result = 0, steering_handle = 0, to_destination = 0, to_destination_2 = 0, vector3 = 0;
	uint32_t time_2 = 0, stack_200000 = 0;
	float stack = 0;
	float destination_y = 0, destination_z = 0;
	double control_forward = 0, dot = 0, length = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (MoveToPointSteeringUpdate_Locals *)XBOX_PTR(frame);
	time_2 = time;
	steering_handle = GameObjectEntry_handle(entry);
	move_to_point_steering = object;
	result = Steering_entity_handle(move_to_point_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x30u;
		return result;
	}
	if (((MoveToPointSteering_flags(move_to_point_steering) >> 8) & 1u) != 0u)
	{
		MoveToPointSteeringBlendForces(steering_handle, frame);
		MoveToPointSteeringSetControls(steering_handle, entity + 0x30u, frame);
		control_forward = -(double)MoveToPointSteering_forward_limit(move_to_point_steering);
		if (!(control_forward > (double)Entity_control_forward(entity)))
		{
			if (!((double)Entity_control_forward(entity) > (double)MoveToPointSteering_forward_limit(move_to_point_steering)))
				control_forward = (double)Entity_control_forward(entity);
			else
				control_forward = (double)MoveToPointSteering_forward_limit(move_to_point_steering);
		}
		Entity_control_forward(entity) = (float)control_forward;
	}
	else
	{
		arrived = MoveToPointSteeringCheckArrived(move_to_point_steering, entity, steering_handle);
		if (arrived == 0u)
		{
			MoveToPointSteeringBlendForces(steering_handle, frame);
			MoveToPointSteeringSetControls(steering_handle, entity + 0x30u, frame);
			control_forward = -(double)MoveToPointSteering_forward_limit(move_to_point_steering);
			if (!(control_forward > (double)Entity_control_forward(entity)))
			{
				if (!((double)Entity_control_forward(entity) > (double)MoveToPointSteering_forward_limit(move_to_point_steering)))
					control_forward = (double)Entity_control_forward(entity);
				else
					control_forward = (double)MoveToPointSteering_forward_limit(move_to_point_steering);
			}
			Entity_control_forward(entity) = (float)control_forward;
		}
	}
	if ((((uint8_t)MoveToPointSteering_flags(move_to_point_steering)) & 0x20u) != 0u)
	{
		destination_2 = move_to_point_steering + 0x7Cu;
		WeightedAveragePush(move_to_point_steering + 0xB0u, destination_2);
		WeightedAverageGet(move_to_point_steering + 0xB0u, destination_2);
	}
	flags = (uint8_t)MoveToPointSteering_flags(move_to_point_steering);
	stack_200000 = 0x43C80000u;
	if ((int8_t)flags >= 0)
		stack_200000 = 0u;
	outside = PointIsOutsideLevelBounds(move_to_point_steering + 0x7Cu, stack_200000);
	if (outside != 0u)
	{
		if ((flags & 8u) == 0u)
		{
			answered = SteeringFinish(steering_handle, move_to_point_steering, 0u, 0u, 1u);
			g_esp = g_esp + 0x30u;
			return answered;
		}
		SteeringFinish(steering_handle, move_to_point_steering, 0u, 0u, 0u);
	}
	L_0D47E1 = ((MoveToPointSteering_flags(move_to_point_steering) >> 8) & 8u) == 0u;
	if (!L_0D47E1)
	{
		now = time_2;
		blocked = EntityLineOfSightCheck(move_to_point_steering, entity, now);
		L_0D47E1 = blocked == 0u;
		if (!L_0D47E1)
		{
			if ((((uint8_t)MoveToPointSteering_flags(move_to_point_steering)) & 8u) == 0u)
			{
				answered = SteeringFinish(steering_handle, move_to_point_steering, 0u, 0u, 1u);
				g_esp = g_esp + 0x30u;
				return answered;
			}
			MoveToPointSteering_los_next_time(move_to_point_steering) = MoveToPointSteering_los_interval(move_to_point_steering) + now;
			SteeringFinish(steering_handle, move_to_point_steering, 0u, 0u, 0u);
		}
	}
	Entity_control_boost(entity) = 0.0f;
	if ((((uint8_t)MoveToPointSteering_flags(move_to_point_steering)) & 0x40u) != 0u && (double)Entity_control_forward(entity) > 0.0f)
	{
		local->at_18[0] = Entity_orientation(entity)[2];
		local->at_18[1] = Entity_orientation(entity)[5];
		destination_2 = move_to_point_steering + 0x7Cu;
		local->at_18[2] = Entity_orientation(entity)[8];
		vector3 = destination_2;
		position = entity + 8u;
		to_destination = frame + 0x24u;
		y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(position));
		Vector3_x(to_destination) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(position));
		Vector3_y(to_destination) = (float)y;
		Vector3_z(to_destination) = (float)t1;
		length = Vector3NormalizeReturnLength(frame + 0xCu, frame + 0x24u);
		stack = (float)length;
		forward = frame + 0x18u;
		to_destination_2 = frame + 0xCu;
		if ((float)x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_z(to_destination_2)) + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(to_destination_2)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(to_destination_2)))) > 0.5)
		{
			VectorSubtract(frame + 0xCu, destination_2, move_to_point_steering + 0x88u);
			VectorNormalize(frame + 0xCu, &ignored_3, &length);
			stack_200000 = float_to_bits((float)x87_round(length * 33.0));
			dot = Vector3DotProduct(frame + 0x18u, frame + 0xCu);
			if (dot > 0.707f && x87_round(FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity))) * 0.9f) < x87_float(stack_200000) && stack > (double)MoveToPointSteering_speed(move_to_point_steering))
				Entity_control_boost(entity) = 1.0;
		}
	}
	result = Vector3_x_BITS(MoveToPointSteering_destination_VA(move_to_point_steering));
	destination_y = Vector3_y(MoveToPointSteering_destination_VA(move_to_point_steering));
	destination_z = Vector3_z(MoveToPointSteering_destination_VA(move_to_point_steering));
	Vector3_x_BITS(MoveToPointSteering_start_position_VA(move_to_point_steering)) = result;
	Vector3_y(MoveToPointSteering_start_position_VA(move_to_point_steering)) = destination_y;
	Vector3_z(MoveToPointSteering_start_position_VA(move_to_point_steering)) = destination_z;
	g_esp = g_esp + 0x30u;
	return result;
}

/* Sets up a MoveToPointSteering from its start: entity, flags, destination, arrival radius and speed,
   the seek force (MoveToPointSteeringSeekForce) and, when weighted, the obstacle avoidance
   (EntityUpdateAvoidanceSteering), a line-of-sight check every 250 ms, and installs
   MoveToPointSteeringUpdate. */
void MoveToPointSteeringInit(uint32_t steering_handle, uint32_t object, uint32_t data, uint32_t entry, uint32_t time)
{
	uint32_t entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, length = 0, time_2 = 0;
	uint32_t entry_2 = 0;
	float velocity_z = 0;
	double weight = 0;

	entry_2 = entry;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &ignored, &ignored_2, &ignored_3);
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	MoveToPointSteering_flags(object) = MoveToPointSteeringStart_flags(data);
	MoveToPointSteering_forward_limit(object) = MoveToPointSteeringStart_forward_limit(data);
	MoveToPointSteering_speed(object) = MoveToPointSteeringStart_speed(data);
	Vector3_x(MoveToPointSteering_destination_VA(object)) = MoveToPointSteeringStart_destination(data)[0];
	Vector3_y(MoveToPointSteering_destination_VA(object)) = MoveToPointSteeringStart_destination(data)[1];
	Vector3_z(MoveToPointSteering_destination_VA(object)) = MoveToPointSteeringStart_destination(data)[2];
	Vector3_x(MoveToPointSteering_start_position_VA(object)) = MoveToPointSteeringStart_destination(data)[0];
	Vector3_y(MoveToPointSteering_start_position_VA(object)) = MoveToPointSteeringStart_destination(data)[1];
	Vector3_z(MoveToPointSteering_start_position_VA(object)) = MoveToPointSteeringStart_destination(data)[2];
	Vector3_x(MoveToPointSteering_velocity_VA(object)) = MoveToPointSteeringStart_velocity(data)[0];
	Vector3_y(MoveToPointSteering_velocity_VA(object)) = MoveToPointSteeringStart_velocity(data)[1];
	velocity_z = MoveToPointSteeringStart_velocity(data)[2];
	MoveToPointSteering_braking(object) = 0u;
	MoveToPointSteering_arrival_sent(object) = 0u;
	Vector3_z(MoveToPointSteering_velocity_VA(object)) = velocity_z;
	MoveToPointSteeringClearForces(steering_handle);
	SteeringForce_active(MoveToPointSteering_forces(object, 0)) = 1u;
	if (!((double)MoveToPointSteeringStart_seek_weight(data) > 0.0001f))
		weight = 0.0001f;
	else
		weight = (double)MoveToPointSteeringStart_seek_weight(data);
	SteeringForce_weight(MoveToPointSteering_forces(object, 0)) = (float)weight;
	SteeringForce_function(MoveToPointSteering_forces(object, 0)) = MoveToPointSteeringSeekForce_VA;
	SteeringForce_argument(MoveToPointSteering_forces(object, 0)) = steering_handle;
	if ((double)MoveToPointSteeringStart_avoidance_weight(data) > 0.0f)
	{
		SteeringForce_active(MoveToPointSteering_forces(object, 1)) = 1u;
		SteeringForce_weight(MoveToPointSteering_forces(object, 1)) = MoveToPointSteeringStart_avoidance_weight(data);
		SteeringForce_function(MoveToPointSteering_forces(object, 1)) = EntityUpdateAvoidanceSteering_VA;
		SteeringForce_argument(MoveToPointSteering_forces(object, 1)) = steering_handle;
	}
	WeightedAverage_decay(MoveToPointSteering_destination_average_VA(object)) = MoveToPointSteeringStart_average_decay(data);
	WeightedAverage_duration(MoveToPointSteering_destination_average_VA(object)) = MoveToPointSteeringStart_average_seconds_BITS(data);
	length = x87_ftol(x87_round((double)MoveToPointSteeringStart_average_seconds(data) * 33.0));
	if (length != 0u)
	{
		if (length > 0x5Au)
			length = 0x5Au;
	}
	else
		length = 1u;
	WeightedAverage_length(MoveToPointSteering_destination_average_VA(object)) = length;
	time_2 = time;
	MoveToPointSteering_los_clear_time(object) = time_2;
	MoveToPointSteering_los_interval(object) = 0xFAu;
	MoveToPointSteering_los_next_time(object) = time_2 + 0xFAu;
	MoveToPointSteering_los_hold_time(object) = 0x2EEu;
	MoveToPointSteering_los_blocked(object) = 0u;
	GameObjectEntry_update(entry_2) = MoveToPointSteeringUpdate_VA;
}

/* The MoveToPointSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MoveToPointSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t average = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, move_to_point_steering = 0, sender = 0;

	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id != 0xFFF9u)
		{
			if (id == 0xFFFEu)
			{
				WeightedAverageFree(sender, object + 0xB0u);
				return 1u;
			}
			if (id != 0xFFFAu)
				return 0u;
			GameObjectEntry_update(game_object_entry) = 0u;
			SteeringClearEntitySlot(object, 0u);
			return 1u;
		}
		move_to_point_steering = object;
		MoveToPointSteeringInit(handle, move_to_point_steering, data, game_object_entry, time);
		return 1u;
	}
	average = object + 0xB0u;
	WeightedAverageInit(average, 1u, 0u, 0u, 0x5Au);
	return 1u;
}

/* Registers the MoveToPointSteering type (Steering 10), made by MoveToPointSteeringReplace (0xD3570,
   0x44 bytes of data): FollowPathSteering makes one for each node it heads to
   (FollowPathSteeringMoveToPoint, from FollowPathSteeringInit) and the AI's moves to a target make one
   (EntityStartMoveToPoint, from AIMoveTowardTarget's EntityMoveAndTurnToPoint): fills its GameObjectType
   and stores it in its family. */
void MoveToPointSteering_Register(uint32_t family)
{
	GameObjectType_startup(MoveToPointSteeringType_VA) = 0u;
	GameObjectType_shutdown(MoveToPointSteeringType_VA) = 0u;
	GameObjectType_load(MoveToPointSteeringType_VA) = 0u;
	GameObjectType_collect(MoveToPointSteeringType_VA) = 0u;
	GameObjectType_version(MoveToPointSteeringType_VA) = 0u;
	GameObjectType_flags(MoveToPointSteeringType_VA) = 0u;
	GameObjectType_size(MoveToPointSteeringType_VA) = 0x530u;
	GameObjectType_state_machine(MoveToPointSteeringType_VA) = MoveToPointSteering_StateMachine_VA;
	GameObjectFamily_types(family)[10] = MoveToPointSteeringType_VA;
}

/* Gives a StrafeAttackSteering a new pattern at random (1 to 8 for kind 0, 1 to 4 for kind 1), starts it
   at step 0 and goes to its hold state. */
void StrafeAttackSteeringRandomizePattern(uint32_t entry, uint32_t object)
{
	uint32_t flags = 0, game_object_entry = 0, kind = 0, random_number = 0, strafe_attack_steering = 0;
	uint32_t t1 = 0;

	game_object_entry = entry;
	if (game_object_entry != 0u)
	{
		strafe_attack_steering = object;
		if (strafe_attack_steering == 0u)
			return;
		t1 = StrafeAttackSteering_kind(strafe_attack_steering);
		kind = t1;
		if (t1 == 0u)
		{
			random_number = vcRandom();
			random_number &= 7u;
			StrafeAttackSteering_pattern(strafe_attack_steering) = random_number + 1u;
			StrafeAttackSteering_step(strafe_attack_steering) = 0;
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) = flags;
		}
		else if (kind == 1u)
		{
			random_number = vcRandom();
			random_number &= 3u;
			StrafeAttackSteering_pattern(strafe_attack_steering) = random_number + 1u;
			StrafeAttackSteering_step(strafe_attack_steering) = 0;
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) = flags;
			return;
		}
	}
}

/* Moves a StrafeAttackSteering one step on in its pattern: sets the next state (0 or 4 strafe left, 1 or
   3 strafe right, 2 hold) and picks a new pattern when this one has run out. */
void StrafeAttackSteeringAdvanceStep(uint32_t steering_entry)
{
	uint32_t edi = 0, flags = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_2 = 0, pattern_index = 0, step = 0, strafe_attack_steering = 0;

	game_object_entry = steering_entry;
	edi = 0u;
	if (game_object_entry == 0u)
		return;
	handle = GameObjectEntry_handle(game_object_entry);
	if (handle != GameObjectLastHandle)
		GameObjectFromHandle(handle, &strafe_attack_steering, &ignored, &ignored_2);
	else
		strafe_attack_steering = GameObjectLastObject;
	if (strafe_attack_steering == edi)
		return;
	pattern_index = StrafeAttackSteering_pattern(strafe_attack_steering) - 1u;
	if (pattern_index > 7u)
	{
		StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
		return;
	}
	switch (pattern_index)
	{
	case 0:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 7u)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 2:
		case 5:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
		case 7:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 1:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 7u)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 1:
		case 4:
		case 6:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 7:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 2:
		case 3:
		case 5:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 2:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 7u)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 2:
		case 5:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
		case 7:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 3:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 7u)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 3:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 1:
		case 2:
		case 4:
		case 5:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 6:
		case 7:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 4:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 0xBu)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 4:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 1:
		case 3:
		case 8:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 6:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 2:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 5:
		case 7:
		case 10:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 5:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 0xBu)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 4:
		case 8:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 5:
		case 7:
		case 10:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 2:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 6:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 1:
		case 3:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 6:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 0xCu)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 5:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 2:
		case 4:
		case 10:
		case 12:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 7:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 1:
		case 3:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 6:
		case 8:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	case 7:
		step = StrafeAttackSteering_step(strafe_attack_steering);
		if (step > 0xCu)
		{
			StrafeAttackSteeringRandomizePattern(game_object_entry, strafe_attack_steering);
			return;
		}
		switch (step)
		{
		case 5:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 6:
		case 8:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 1:
		case 3:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 7:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		case 0:
		case 2:
		case 4:
		case 10:
		case 12:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			StrafeAttackSteering_step(strafe_attack_steering)++;
			return;
		}
		break;
	}
}

/* The StrafeAttackSteering's update in states 0 (1 s) and 4 (3 s): strafes left while it keeps facing
   the target (SteeringFaceTarget); ends when the target is dead. */
uint32_t StrafeAttackSteeringUpdateStrafeLeft(uint32_t entry, uint32_t object)
{
	uint32_t alive = 0, entity = 0, handle = 0, ignored = 0, ignored_2 = 0, result = 0, strafe_attack_steering = 0;
	double turn_input = 0;

	handle = GameObjectEntry_handle(entry);
	strafe_attack_steering = object;
	result = Steering_entity_handle(strafe_attack_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return result;
	ObjectHandleIsAlive(StrafeAttackSteering_target(strafe_attack_steering), &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		turn_input = (double)StrafeAttackSteering_turn_input(strafe_attack_steering);
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = (float)x87_round(turn_input * -1.0);
		result = SteeringFaceTarget(Steering_entity_handle(strafe_attack_steering), StrafeAttackSteering_target(strafe_attack_steering));
		return result;
	}
	return SteeringFinish(handle, strafe_attack_steering, alive, 1u, 1u);
}

/* The StrafeAttackSteering's update in states 1 (1 s) and 3 (3 s): strafes right while it keeps facing
   the target (SteeringFaceTarget); ends when the target is dead. */
uint32_t StrafeAttackSteeringUpdateTurnPositive(uint32_t entry, uint32_t object)
{
	uint32_t alive = 0, entity = 0, handle = 0, ignored = 0, ignored_2 = 0, result = 0, strafe_attack_steering = 0;

	handle = GameObjectEntry_handle(entry);
	strafe_attack_steering = object;
	result = Steering_entity_handle(strafe_attack_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return result;
	ObjectHandleIsAlive(StrafeAttackSteering_target(strafe_attack_steering), &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		Entity_control_sideways(entity) = StrafeAttackSteering_turn_input(strafe_attack_steering);
		Entity_control_forward(entity) = 0.0f;
		result = SteeringFaceTarget(Steering_entity_handle(strafe_attack_steering), StrafeAttackSteering_target(strafe_attack_steering));
		return result;
	}
	return SteeringFinish(handle, strafe_attack_steering, alive, 1u, 1u);
}

/* The StrafeAttackSteering's update in state 2: stands still (forward, sideways, jetpack and boost 0)
   facing the target; ends when the target is dead. */
uint32_t StrafeAttackSteeringUpdateHold(uint32_t entry, uint32_t object)
{
	uint32_t alive = 0, ebx = 0, entity = 0, handle = 0, ignored = 0, ignored_2 = 0, result = 0, strafe_attack_steering = 0;

	handle = GameObjectEntry_handle(entry);
	strafe_attack_steering = object;
	result = Steering_entity_handle(strafe_attack_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	ebx = 0u;
	if (entity == 0u)
		return result;
	ObjectHandleIsAlive(StrafeAttackSteering_target(strafe_attack_steering), &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Entity_control_forward(entity) = 0.0f;
		Entity_control_boost(entity) = 0.0f;
		result = SteeringFaceTarget(Steering_entity_handle(strafe_attack_steering), StrafeAttackSteering_target(strafe_attack_steering));
		return result;
	}
	return SteeringFinish(handle, strafe_attack_steering, ebx, 1u, 1u);
}

/* Sets up a StrafeAttackSteering from its StrafeAttackSteeringStart, zeroes the entity's sideways,
   jetpack and boost controls and picks its first pattern. */
void StrafeAttackSteeringInit(uint32_t data, uint32_t entry, uint32_t object)
{
	uint32_t edi = 0, entity = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0, kind = 0, kind_left = 0, random_number = 0, strafe_attack_steering_start = 0;
	uint32_t t1 = 0;

	strafe_attack_steering_start = data;
	entity_handle = Steering_entity_handle(strafe_attack_steering_start);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(strafe_attack_steering_start);
	Steering_redirect(object) = Steering_redirect(strafe_attack_steering_start);
	StrafeAttackSteering_turn_input(object) = StrafeAttackSteeringStart_turn_input(strafe_attack_steering_start);
	StrafeAttackSteering_target(object) = StrafeAttackSteeringStart_target(strafe_attack_steering_start);
	kind = StrafeAttackSteeringStart_kind(strafe_attack_steering_start);
	edi = 0u;
	StrafeAttackSteering_kind(object) = kind;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	if (entry == 0u)
		return;
	t1 = StrafeAttackSteering_kind(object);
	kind_left = t1 - edi;
	if (t1 == edi)
	{
		random_number = vcRandom();
		random_number &= 7u;
		StrafeAttackSteering_pattern(object) = random_number + 1u;
		StrafeAttackSteering_step(object) = edi;
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 2;
		GameObjectEntry_flags(entry) = flags;
	}
	else if (kind_left == 1u)
	{
		random_number = vcRandom();
		random_number &= 3u;
		StrafeAttackSteering_pattern(object) = random_number + 1u;
		StrafeAttackSteering_step(object) = edi;
		flags = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 2;
		GameObjectEntry_flags(entry) = flags;
		return;
	}
}

/* The StrafeAttackSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t StrafeAttackSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t entity = 0, entity_ai = 0, entity_handle = 0, game_object_entry = 0, id = 0, ignored = 0, ignored_2 = 0, state_2 = 0, steering = 0;
	double delay_ms = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				if (state_2 != 2u)
				{
					if (state_2 != 3u)
					{
						if (state_2 != 4u)
							return 0u;
						id = GameObjectMessage_id(message);
						if (id == 0xFFFDu)
						{
							GameObjectEntry_update(game_object_entry) = StrafeAttackSteeringUpdateStrafeLeft_VA;
							GameObjectEntry_timer(game_object_entry) = 0xBB8;
							return 1u;
						}
						if (id != 0xFFFBu)
							return 0u;
						StrafeAttackSteeringState = 4u;
						StrafeAttackSteeringAdvanceStep(game_object_entry);
						return 1u;
					}
					id = GameObjectMessage_id(message);
					if (id == 0xFFFDu)
					{
						GameObjectEntry_update(game_object_entry) = StrafeAttackSteeringUpdateTurnPositive_VA;
						GameObjectEntry_timer(game_object_entry) = 0xBB8;
						return 1u;
					}
					if (id != 0xFFFBu)
						return 0u;
					StrafeAttackSteeringState = 3u;
					StrafeAttackSteeringAdvanceStep(game_object_entry);
					return 1u;
				}
				id = GameObjectMessage_id(message);
				if (id != 0xFFFDu)
				{
					if (id != 0xFFFBu)
						return 0u;
					StrafeAttackSteeringState = 2u;
					StrafeAttackSteeringAdvanceStep(game_object_entry);
					return 1u;
				}
				steering = object;
				GameObjectEntry_update(game_object_entry) = StrafeAttackSteeringUpdateHold_VA;
				entity_handle = Steering_entity_handle(steering);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				entity_ai = EntityGetAI(entity);
				if (entity_ai == 0u)
				{
					GameObjectEntry_timer(game_object_entry) = 0x960;
					return 1u;
				}
				entity_handle = Steering_entity_handle(steering);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				entity_ai = EntityGetAI(entity);
				delay_ms = AIRandomDelayBySkill(entity_ai);
				GameObjectEntry_timer(game_object_entry) = x87_ftol(delay_ms);
				return 1u;
			}
			id = GameObjectMessage_id(message);
			if (id == 0xFFFDu)
			{
				GameObjectEntry_update(game_object_entry) = StrafeAttackSteeringUpdateTurnPositive_VA;
				GameObjectEntry_timer(game_object_entry) = 0x3E8;
				return 1u;
			}
			if (id != 0xFFFBu)
				return 0u;
			StrafeAttackSteeringState = 1u;
			StrafeAttackSteeringAdvanceStep(game_object_entry);
			return 1u;
		}
		id = GameObjectMessage_id(message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_update(game_object_entry) = StrafeAttackSteeringUpdateStrafeLeft_VA;
			GameObjectEntry_timer(game_object_entry) = 0x3E8;
			return 1u;
		}
		if (id != 0xFFFBu)
			return 0u;
		StrafeAttackSteeringState = 0u;
		StrafeAttackSteeringAdvanceStep(game_object_entry);
		return 1u;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		StrafeAttackSteeringInit(data, game_object_entry, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 0u);
	return 1u;
}

/* Registers the StrafeAttackSteering type (Steering 5), the one the AI script's StrafeAttack makes
   (AIActionStrafeAttack): fills its GameObjectType and stores it in its family. */
void StrafeAttackSteering_Register(uint32_t family)
{
	GameObjectType_startup(StrafeAttackSteeringType_VA) = 0u;
	GameObjectType_shutdown(StrafeAttackSteeringType_VA) = 0u;
	GameObjectType_load(StrafeAttackSteeringType_VA) = 0u;
	GameObjectType_collect(StrafeAttackSteeringType_VA) = 0u;
	GameObjectType_version(StrafeAttackSteeringType_VA) = 0u;
	GameObjectType_flags(StrafeAttackSteeringType_VA) = 0u;
	GameObjectType_size(StrafeAttackSteeringType_VA) = 0x1Cu;
	GameObjectType_state_machine(StrafeAttackSteeringType_VA) = StrafeAttackSteering_StateMachine_VA;
	GameObjectFamily_types(family)[5] = StrafeAttackSteeringType_VA;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t redirect;
	uint32_t target_handle;    /* the handle of an Entity */
	uint32_t turn_input;
	uint32_t kind;
} StrafeAttackSteeringCreateOrUpdate_Locals;

/* Starts or restarts a StrafeAttackSteering on an entity (target, turn_input, kind): restarts the move
   steering it has when that is one, else destroys it and makes one. Hands back its handle. */
uint32_t StrafeAttackSteeringCreateOrUpdate(uint32_t steering_handle, uint32_t entity_handle, uint32_t redirect, uint32_t target_handle, uint32_t turn_input, uint32_t kind)
{
	StrafeAttackSteeringCreateOrUpdate_Locals *local = NULL;
	uint32_t entity = 0, entity_handle_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, strafe_attack_steering = 0, strafe_attack_steering_handle = 0;
	uint32_t steering_handle_2 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (StrafeAttackSteeringCreateOrUpdate_Locals *)XBOX_PTR(frame);
	steering_handle_2 = steering_handle;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x14u;
		return entity;
	}
	local->at_0 = 0u;
	local->redirect = 0u;
	local->target_handle = 0u;
	local->turn_input = 0u;
	local->at_0 = entity_handle_2;
	strafe_attack_steering_handle = steering_handle_2;
	local->turn_input = turn_input;
	local->kind = 0u;
	local->redirect = redirect;
	local->target_handle = target_handle;
	local->kind = kind;
	if ((strafe_attack_steering_handle & 0x3F800u) != 0x2800u)
	{
		GameObjectDestroy(strafe_attack_steering_handle, &ignored_3, &ignored, &ignored_2);
		GameObjectCreate(0xAu, 5u, frame, 0x14u, &object_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x14u;
		return object_handle;
	}
	if (strafe_attack_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(strafe_attack_steering_handle, &strafe_attack_steering, &ignored, &ignored_2);
	else
		strafe_attack_steering = GameObjectLastObject;
	if (strafe_attack_steering == 0u)
	{
		GameObjectDestroy(strafe_attack_steering_handle, &ignored_3, &ignored, &ignored_2);
		GameObjectCreate(0xAu, 5u, frame, 0x14u, &object_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x14u;
		return object_handle;
	}
	GameObjectSendMessage(0xFFF9u, 0u, strafe_attack_steering_handle, frame, 0x14u, 0u, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x14u;
	return strafe_attack_steering_handle;
}

/* Gives a LookAroundSteering a new pattern at random (1 to 6), starts it at step 0 and goes to its hold
   state. */
uint32_t LookAroundSteeringRandomizePattern(uint32_t result, uint32_t entry, uint32_t object)
{
	uint32_t game_object_entry = 0, look_around_steering = 0, random_number = 0;

	game_object_entry = entry;
	if (game_object_entry != 0u)
	{
		look_around_steering = object;
		if (look_around_steering != 0u)
		{
			random_number = vcRandom();
			LookAroundSteering_step(look_around_steering) = 0;
			LookAroundSteering_pattern(look_around_steering) = x86_urem64(0u, random_number, 6u) + 1u;
			result = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) = result;
		}
	}
	return result;
}

/* Moves a LookAroundSteering on one step of its pattern: sets the next state (0 turn negative, 1 turn
   positive, 2 hold) from pattern and step, and picks a new pattern (LookAroundSteeringRandomizePattern)
   when the pattern has run out. */
uint32_t LookAroundSteeringAdvanceStep(uint32_t result, uint32_t entry)
{
	uint32_t edi = 0, flags = 0, flags_2 = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_2 = 0, pattern_index = 0, step = 0;
	uint32_t t1 = 0, t2 = 0;

	game_object_entry = entry;
	edi = 0u;
	if (game_object_entry == 0u)
		return result;
	handle = GameObjectEntry_handle(game_object_entry);
	if (handle != GameObjectLastHandle)
		GameObjectFromHandle(handle, &result, &ignored, &ignored_2);
	else
		result = GameObjectLastObject;
	if (result == edi)
		return result;
	pattern_index = LookAroundSteering_pattern(result) - 1u;
	if (pattern_index > 5u)
	{
		result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
		return result;
	}
	switch (pattern_index)
	{
	case 0:
		step = LookAroundSteering_step(result);
		if (step > 7u)
		{
			result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
			return result;
		}
		switch (step)
		{
		case 2:
		case 5:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			LookAroundSteering_step(result)++;
			return result;
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
		case 7:
			flags_2 = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags_2;
			LookAroundSteering_step(result)++;
			return result;
		}
		break;
	case 1:
		step = LookAroundSteering_step(result);
		if (step > 7u)
		{
			result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
			return result;
		}
		switch (step)
		{
		case 2:
		case 3:
		case 5:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = flags;
			LookAroundSteering_step(result)++;
			return result;
		case 1:
		case 4:
		case 6:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			LookAroundSteering_step(result)++;
			return result;
		case 0:
		case 7:
			flags_2 = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags_2;
			LookAroundSteering_step(result)++;
			return result;
		}
		break;
	case 2:
		step = LookAroundSteering_step(result);
		if (step > 7u)
		{
			result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
			return result;
		}
		switch (step)
		{
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = flags;
			LookAroundSteering_step(result)++;
			return result;
		case 7:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = flags;
			LookAroundSteering_step(result)++;
			return result;
		case 2:
		case 5:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			LookAroundSteering_step(result)++;
			return result;
		}
		break;
	case 3:
		step = LookAroundSteering_step(result);
		if (step > 7u)
		{
			result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
			return result;
		}
		switch (step)
		{
		case 6:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = flags;
			LookAroundSteering_step(result)++;
			return result;
		case 0:
		case 7:
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = flags;
			LookAroundSteering_step(result)++;
			return result;
		case 3:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			LookAroundSteering_step(result)++;
			return result;
		case 1:
		case 2:
		case 4:
		case 5:
			flags_2 = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags_2;
			LookAroundSteering_step(result)++;
			return result;
		}
		break;
	case 4:
		t1 = LookAroundSteering_step(result);
		step = t1 - edi;
		if (t1 == edi)
		{
			flags = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = flags;
			LookAroundSteering_step(result)++;
			return result;
		}
		if (step == 1u)
		{
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			LookAroundSteering_step(result)++;
			return result;
		}
		result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
		return result;
	case 5:
		t2 = LookAroundSteering_step(result);
		step = t2 - edi;
		if (t2 == edi)
		{
			flags_2 = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = flags_2;
			LookAroundSteering_step(result)++;
			return result;
		}
		if (step == 1u)
		{
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			LookAroundSteering_step(result)++;
			return result;
		}
		result = LookAroundSteeringRandomizePattern(result, game_object_entry, result);
		return result;
	}
	unreachable();
}

/* The LookAroundSteering's update in its state 0: sets the turn direction (+0x60) of the object it moves
   to -1 and keeps it in 0x220FC0. */
uint32_t LookAroundSteeringUpdateTurnNegative(uint32_t steering)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		Entity_turn(entity) = -1.0;
		LookAroundSteeringTurnedObject = entity;
	}
	return entity;
}

/* The LookAroundSteering's update in its state 1: sets the turn direction (+0x60) of the object it moves
   to +1 and keeps it in 0x220FC0. */
uint32_t LookAroundSteeringUpdateTurnPositive(uint32_t steering)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		Entity_turn(entity) = 1.0;
		LookAroundSteeringTurnedObject = entity;
	}
	return entity;
}

/* The LookAroundSteering's update in its state 2: sets the turn direction (+0x60) of the object it moves
   to 0, so it holds its heading. */
uint32_t LookAroundSteeringUpdateHold(uint32_t steering)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
		Entity_turn(entity) = 0.0f;
	return entity;
}

/* Sets up a LookAroundSteering from its start: the entity and the redirect, step 0, a pattern at random
   (1 to 6); zeroes the entity's sideways, jetpack and boost controls and starts it in its hold state. */
void LookAroundSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0, random_number = 0, steering = 0;

	steering = data;
	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(steering);
	Steering_redirect(object) = Steering_redirect(steering);
	LookAroundSteering_step(object) = 0;
	random_number = vcRandom();
	LookAroundSteering_pattern(object) = x86_urem64(0u, random_number, 6u) + 1u;
	Entity_control_sideways(entity_2) = 0.0f;
	Entity_control_jetpack(entity_2) = 0.0f;
	Entity_control_boost(entity_2) = 0.0f;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 2;
	GameObjectEntry_flags(entry) = flags;
}

typedef volatile struct
{
	float at_0;
	float position_y;
	float position_z;
	float at_C;
	float right_y;
	float right_z;
	uint32_t at_18;
	uint32_t at_1C[4];
	uint32_t blocked_sides;
	uint32_t blocked_sides_2;
	uint32_t blocked_sides_3;
	uint32_t blocked_sides_4;
	uint32_t blocked_sides_5;
	uint32_t blocked_sides_6;
	uint32_t blocked_sides_7;
} LookAroundSteeringCheckSides_Locals;

/* Casts a ray 150 units to each side of the entity: 0 when both are clear, 2 when only the first side
   (its orientation's x axis) is blocked, 1 when only the other is, one of the two at random when both
   are; LookAroundSteering_StateMachine takes pattern 5 or 6 from it. */
uint32_t LookAroundSteeringCheckSides(uint32_t entity, uint32_t distance)
{
	LookAroundSteeringCheckSides_Locals *local = NULL;
	uint32_t blocked_sides = 0, direction_in = 0, direction_out = 0, ebx = 0, edi = 0, entity_2 = 0, frame = 0, hit = 0, ignored = 0, model = 0, random_number = 0;
	uint32_t distance_2 = 0;
	float position_x = 0, position_y = 0, position_z = 0, right_y = 0, right_z = 0;
	double y = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (LookAroundSteeringCheckSides_Locals *)XBOX_PTR(frame);
	distance_2 = distance;
	entity_2 = entity;
	edi = 0u;
	blocked_sides = 0u;
	if (entity_2 == 0u || Entity_ai(entity_2) < (int32_t)edi)
	{
		g_esp = g_esp + 0x48u;
		return 0u;
	}
	right_z = Entity_orientation(entity_2)[6];
	right_y = Entity_orientation(entity_2)[3];
	local->at_C = Entity_orientation(entity_2)[0];
	position_x = Vector3_x(Entity_position_VA(entity_2));
	local->right_z = right_z;
	position_z = Vector3_z(Entity_position_VA(entity_2));
	local->at_0 = position_x;
	local->position_z = position_z;
	local->right_y = right_y;
	position_y = Vector3_y(Entity_position_VA(entity_2));
	local->at_18 = distance;
	local->position_y = position_y;
	model = Entity_model(entity_2);
	ebx = 0x9BF0u;
	local->at_1C[1] = edi;
	local->at_1C[3] = edi;
	local->blocked_sides = blocked_sides;
	local->blocked_sides_2 = blocked_sides;
	local->blocked_sides_3 = blocked_sides;
	local->blocked_sides_4 = blocked_sides;
	local->blocked_sides_5 = blocked_sides;
	local->blocked_sides_6 = blocked_sides;
	local->blocked_sides_7 = blocked_sides;
	local->at_1C[0] = model;
	local->at_1C[2] = 0x9BF0u;
	SceneHitTreeRaycast(frame, 1u, frame + 0x1Cu, &hit, &ignored);
	if (hit != 0u)
		blocked_sides = 2u;
	model = Entity_model(entity_2);
	local->at_1C[1] = edi;
	local->at_1C[3] = edi;
	local->blocked_sides = 0u;
	local->blocked_sides_2 = 0u;
	local->blocked_sides_3 = 0u;
	local->blocked_sides_4 = 0u;
	local->blocked_sides_5 = 0u;
	local->blocked_sides_6 = 0u;
	local->blocked_sides_7 = 0u;
	local->at_1C[0] = model;
	local->at_1C[2] = ebx;
	direction_in = frame + 0xCu;
	direction_out = frame + 0xCu;
	y = x87_round(FLOAT_AT(direction_in + 4u) * x87_float(0xBF800000u));
	t1 = x87_round(FLOAT_AT(direction_in + 8u) * x87_float(0xBF800000u));
	Vector3_x(direction_out) = (float)x87_round(FLOAT_AT(direction_in) * x87_float(0xBF800000u));
	Vector3_y(direction_out) = (float)y;
	Vector3_z(direction_out) = (float)t1;
	local->at_18 = distance_2;
	SceneHitTreeRaycast(frame, 1u, frame + 0x1Cu, &hit, &ignored);
	if (hit == 0u)
	{
		g_esp = g_esp + 0x48u;
		return blocked_sides;
	}
	if (blocked_sides != edi)
	{
		random_number = vcRandom();
		if ((random_number & 1u) == 0u)
			blocked_sides = 1u;
		g_esp = g_esp + 0x48u;
		return blocked_sides;
	}
	blocked_sides = 1u;
	g_esp = g_esp + 0x48u;
	return blocked_sides;
}

/* The LookAroundSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LookAroundSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t blocked_sides = 0, entity = 0, entity_4 = 0, entity_ai = 0, entity_handle = 0, game_object_entry = 0, id = 0, ignored = 0, ignored_2 = 0, look_around_steering = 0, message_id = 0, random_number = 0, random_wait = 0, state_2 = 0;
	double pause_ms = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				if (state_2 != 2u)
					return 0u;
				message_id = GameObjectMessage_id(message);
				if (message_id != 0xFFFDu)
				{
					if (message_id != 0xFFFBu)
						return 0u;
					LookAroundSteeringState = 2u;
					LookAroundSteeringAdvanceStep(message_id, game_object_entry);
					return 1u;
				}
				look_around_steering = object;
				GameObjectEntry_update(game_object_entry) = LookAroundSteeringUpdateHold_VA;
				entity_handle = Steering_entity_handle(look_around_steering);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				if (entity == 0u)
				{
					random_number = vcRandom();
					random_wait = x86_urem64(0u, random_number, 0x320u);
					GameObjectEntry_timer(game_object_entry) = random_wait + 0x960u;
					return 1u;
				}
				entity_handle = Steering_entity_handle(look_around_steering);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				else
					entity = GameObjectLastObject;
				entity_ai = EntityGetAI(entity);
				if (entity_ai == 0u)
				{
					random_number = vcRandom();
					random_wait = x86_urem64(0u, random_number, 0x320u);
					GameObjectEntry_timer(game_object_entry) = random_wait + 0x960u;
					return 1u;
				}
				entity_handle = Steering_entity_handle(look_around_steering);
				if (entity_handle != GameObjectLastHandle)
				{
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
					entity_4 = entity;
				}
				else
					entity_4 = GameObjectLastObject;
				entity_ai = EntityGetAI(entity_4);
				pause_ms = AIRandomLookPauseBySkill(entity_ai);
				GameObjectEntry_timer(game_object_entry) = x87_ftol(pause_ms);
				blocked_sides = LookAroundSteeringCheckSides(entity_4, 0x43160000u);
				if (blocked_sides == 1u)
				{
					LookAroundSteering_pattern(look_around_steering) = 6;
					LookAroundSteering_step(look_around_steering) = 0;
					return blocked_sides;
				}
				if (blocked_sides != 2u)
					return 1u;
				LookAroundSteering_pattern(look_around_steering) = 5;
				LookAroundSteering_step(look_around_steering) = 0;
				return 1u;
			}
			message_id = GameObjectMessage_id(message);
			if (message_id != 0xFFFDu)
			{
				if (message_id != 0xFFFBu)
					return 0u;
				LookAroundSteeringState = 1u;
				LookAroundSteeringAdvanceStep(message_id, game_object_entry);
				return 1u;
			}
			GameObjectEntry_update(game_object_entry) = LookAroundSteeringUpdateTurnPositive_VA;
			random_number = vcRandom();
			random_wait = x86_urem64(0u, random_number, 0xC8u);
			GameObjectEntry_timer(game_object_entry) = random_wait + 0x3E8u;
			return 1u;
		}
		message_id = GameObjectMessage_id(message);
		if (message_id != 0xFFFDu)
		{
			if (message_id != 0xFFFBu)
				return 0u;
			LookAroundSteeringState = 0u;
			LookAroundSteeringAdvanceStep(message_id, game_object_entry);
			return 1u;
		}
		GameObjectEntry_update(game_object_entry) = LookAroundSteeringUpdateTurnNegative_VA;
		random_number = vcRandom();
		random_wait = x86_urem64(0u, random_number, 0xC8u);
		GameObjectEntry_timer(game_object_entry) = random_wait + 0x3E8u;
		return 1u;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		look_around_steering = object;
		LookAroundSteeringInit(game_object_entry, look_around_steering, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 1u);
	return 1u;
}

/* Registers the LookAroundSteering type (Steering 6), the one the AI script's LookAround makes
   (AIActionLookAround): fills its GameObjectType and stores it in its family. */
void LookAroundSteering_Register(uint32_t family)
{
	GameObjectType_startup(LookAroundSteeringType_VA) = 0u;
	GameObjectType_shutdown(LookAroundSteeringType_VA) = 0u;
	GameObjectType_load(LookAroundSteeringType_VA) = 0u;
	GameObjectType_collect(LookAroundSteeringType_VA) = 0u;
	GameObjectType_version(LookAroundSteeringType_VA) = 0u;
	GameObjectType_flags(LookAroundSteeringType_VA) = 0u;
	GameObjectType_size(LookAroundSteeringType_VA) = 0x10u;
	GameObjectType_state_machine(LookAroundSteeringType_VA) = LookAroundSteering_StateMachine_VA;
	GameObjectFamily_types(family)[6] = LookAroundSteeringType_VA;
}

/* The HoldInputSteering's update: holds the entity's controls as its buttons say (1 forward, 2 backward,
   4 strafe right, 8 strafe left; with none, from its direction vector), jetpack and boost held full. */
uint32_t HoldInputSteeringUpdate(uint32_t esi, uint32_t edi, uint32_t entry, uint32_t object)
{
	uint32_t basis_forward = 0, basis_right = 0, basis_up = 0, buttons = 0, entity_2 = 0, hold_input = 0, ignored = 0, ignored_2 = 0, last_handle = 0, result = 0;
	double f0 = 0, heading = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = object;
	last_handle = GameObjectLastHandle;
	g_esp = g_esp - 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	hold_input = MEM32(g_esp + 0x28u);
	result = MEM32(hold_input);
	if (result != last_handle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = result;
		GameObjectFromHandle(MEM32(g_esp), &result, &ignored, &ignored_2);
		entity_2 = result;
		g_esp = g_esp + 4u;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		g_esp = g_esp + 0xCu;
		return result;
	}
	buttons = MEM32(hold_input + 0x14u);
	f0 = 0.0f;
	MEM32(g_esp + 0x28u) = 0u;
	if (buttons != 0u)
	{
		if ((buttons & 1u) == 0u)
		{
			if ((buttons & 2u) != 0u)
				MEM32(g_esp + 0x28u) = 0xBF800000u;
		}
		else
			MEM32(g_esp + 0x28u) = 0x3F800000u;
		if ((buttons & 4u) == 0u)
		{
			if ((buttons & 8u) != 0u)
				f0 = -1.0;
		}
		else
			f0 = 1.0;
	}
	else
	{
		g_esp = g_esp - 4u;
		hold_input += 8u;
		MEM32(g_esp) = hold_input;
		heading = MatrixGetBasisHeading(MEM32(g_esp));
		MEMF(g_esp + 0x2Cu) = (float)heading;
		basis_right = g_esp + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = basis_right;
		basis_up = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = basis_up;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = hold_input;
		Vector3BuildBasis(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		basis_forward = g_esp + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = basis_forward;
		f0 = MatrixGetBasisHeading(MEM32(g_esp));
		g_esp = g_esp + 0x14u;
	}
	MEMF(entity_2 + 0x24u) = (float)f0;
	MEM32(entity_2 + 0x28u) = 0x3F800000u;
	MEM32(entity_2 + 0x2Cu) = 0x3F800000u;
	result = MEM32(g_esp + 0x28u);
	MEM32(entity_2 + 0x20u) = result;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
	g_esp = g_esp + 0xCu;
	return result;
}

/* Copies a HoldInputSteering's start, zeroes the entity's forward, sideways, jetpack and boost controls
   and starts it. */
uint32_t HoldInputSteeringInit(uint32_t entry, uint32_t data, uint32_t object)
{
	uint32_t entity = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	HoldInputSteering_direction(object)[0] = HoldInputSteeringStart_direction(data)[0];
	HoldInputSteering_direction(object)[1] = HoldInputSteeringStart_direction(data)[1];
	HoldInputSteering_direction(object)[2] = HoldInputSteeringStart_direction(data)[2];
	HoldInputSteering_buttons(object) = HoldInputSteeringStart_buttons(data);
	Entity_control_forward(entity) = 0.0f;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
	return flags;
}

/* The HoldInputSteering type's state machine: 0xFFF9 copies its data (HoldInputSteeringInit), 0xFFFD
   holds the controls (HoldInputSteeringUpdate) for 100 ms, 0xFFFB, the time up, finishes it
   (SteeringFinish), 0xFFFA clears the entity's slot. */
uint32_t HoldInputSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, handle = 0, id = 0, state_2 = 0;

	state_2 = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
			return 0u;
		id = GameObjectMessage_id(message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_update(game_object_entry) = HoldInputSteeringUpdate_VA;
			GameObjectEntry_timer(game_object_entry) = 0x64;
			return 1u;
		}
		if (id != 0xFFFBu)
			return 0u;
		SteeringFinish(handle, object, 0u, 1u, 1u);
		return 1u;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		HoldInputSteeringInit(game_object_entry, data, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 0u);
	return 1u;
}

/* Registers the HoldInputSteering type (Steering 7): fills its GameObjectType and stores it in its
   family. */
void HoldInputSteering_Register(uint32_t family)
{
	GameObjectType_startup(HoldInputSteeringType_VA) = 0u;
	GameObjectType_shutdown(HoldInputSteeringType_VA) = 0u;
	GameObjectType_load(HoldInputSteeringType_VA) = 0u;
	GameObjectType_collect(HoldInputSteeringType_VA) = 0u;
	GameObjectType_version(HoldInputSteeringType_VA) = 0u;
	GameObjectType_flags(HoldInputSteeringType_VA) = 0u;
	GameObjectType_size(HoldInputSteeringType_VA) = 0x18u;
	GameObjectType_state_machine(HoldInputSteeringType_VA) = HoldInputSteering_StateMachine_VA;
	GameObjectFamily_types(family)[7] = HoldInputSteeringType_VA;
}

/* Destroys the steering of the first handle and makes a new TurnToTargetSteering from the data of the
   second argument, when the entity it names still exists. */
uint32_t TurnToTargetSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, turn_to_target_steering_start = 0;
	uint32_t steering_handle_2 = 0;

	steering_handle_2 = steering_handle;
	turn_to_target_steering_start = data;
	entity_handle = Steering_entity_handle(turn_to_target_steering_start);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	GameObjectDestroy(steering_handle_2, &ignored_3, &ignored, &ignored_2);
	GameObjectCreate(0xAu, 0xBu, turn_to_target_steering_start, 0x2Cu, &object_handle, &ignored, &ignored_2);
	return object_handle;
}

/* Of the TurnToTargetSteering of a handle: with a target and the switch set, makes the target the one it
   faces and keeps its flags (saved_flags) while it does; otherwise gives the flags back.
   MalePowerArmorUpdate and FemalePowerArmorUpdate call it for the entity's +0xA4. */
uint32_t TurnToTargetSteeringSetAimTarget(uint32_t steering_handle, uint32_t target_handle, uint32_t enabled)
{
	uint32_t entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0, turn_to_target_steering = 0, turn_to_target_steering_handle = 0;

	turn_to_target_steering_handle = steering_handle;
	if (turn_to_target_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(turn_to_target_steering_handle, &turn_to_target_steering, &ignored, &ignored_2);
	else
		turn_to_target_steering = GameObjectLastObject;
	if (turn_to_target_steering == 0u)
		return turn_to_target_steering;
	entity_handle = target_handle;
	if (entity_handle == 0u || enabled == 0u)
	{
		TurnToTargetSteering_flags(turn_to_target_steering) = TurnToTargetSteering_saved_flags(turn_to_target_steering);
		return turn_to_target_steering;
	}
	TurnToTargetSteering_target(turn_to_target_steering) = entity_handle;
	flags = TurnToTargetSteering_flags(turn_to_target_steering);
	if (flags == 0u)
		return turn_to_target_steering;
	TurnToTargetSteering_saved_flags(turn_to_target_steering) = flags;
	TurnToTargetSteering_flags(turn_to_target_steering) = 0u;
	return turn_to_target_steering;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4[4];
	union { uint32_t u; float f; } at_14[3];
	float at_20[3];
	uint8_t gap_2C[4];
	uint32_t at_30;
	uint32_t at_34;
	uint32_t time;
	uint32_t at_3C[2];
} TurnToTargetSteeringUpdate_Locals;

/* The update of a TurnToTargetSteering with no timeout: works out the direction to face (flags) and
   turns the entity's yaw and pitch to it (EntityComputeYawTurn, EntityComputePitchTurn). */
uint32_t TurnToTargetSteeringUpdate(uint32_t entry, uint32_t object, uint32_t time, uint32_t arg3, uint32_t arg4)
{
	TurnToTargetSteeringUpdate_Locals *local = NULL;
	uint32_t zero = 0;
	uint8_t flags = 0;
	uint32_t aim_in = 0, aim_out = 0, aligned = 0, entity_2 = 0, finished = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, off_aim = 0, on_yaw = 0, on_yaw_2 = 0, result = 0, steering_handle = 0, target = 0, target_object = 0, turn_to_target_steering = 0;
	uint32_t vector3 = 0, a_2 = 0;
	float direction_y = 0, direction_z = 0;
	double f0 = 0, ignored64 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x44u;
	frame = g_esp;
	local = (TurnToTargetSteeringUpdate_Locals *)XBOX_PTR(frame);
	local->at_30 = entry;
	local->at_34 = object;
	local->time = time;
	local->at_3C[0] = arg3;
	local->at_3C[1] = arg4;
	steering_handle = MEM32(local->at_30);
	turn_to_target_steering = local->at_34;
	result = Steering_entity_handle(turn_to_target_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_2 = result;
	}
	else
		entity_2 = GameObjectLastObject;
	local->at_14[0].u = 0u;
	local->at_14[1].u = 0u;
	local->at_14[2].u = 0u;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x44u;
		return result;
	}
	flags = (uint8_t)TurnToTargetSteering_flags(turn_to_target_steering);
	if ((flags & 0x10u) == 0u)
	{
		if ((flags & 0x20u) == 0u)
		{
			target = TurnToTargetSteering_target(turn_to_target_steering);
			if (target == 0u)
			{
				if ((flags & 2u) == 0u)
				{
					vector3 = entity_2 + 8u;
					a_2 = turn_to_target_steering + 0x18u;
					VectorSubtract(frame + 0x14u, a_2, vector3);
				}
				else
				{
					direction_y = Vector3_y(TurnToTargetSteering_direction_VA(turn_to_target_steering));
					direction_z = Vector3_z(TurnToTargetSteering_direction_VA(turn_to_target_steering));
					local->at_14[0].f = Vector3_x(TurnToTargetSteering_direction_VA(turn_to_target_steering));
					local->at_14[1].f = direction_y;
					local->at_14[2].f = direction_z;
				}
			}
			else
			{
				if (target != GameObjectLastHandle)
					GameObjectFromHandle(target, &target_object, &ignored, &ignored_2);
				else
					target_object = GameObjectLastObject;
				if (target_object == 0u)
					SteeringFinish(steering_handle, turn_to_target_steering, 1u, 0u, 1u);
				else if ((((uint8_t)TurnToTargetSteering_flags(turn_to_target_steering)) & 4u) == 0u)
				{
					vector3 = entity_2 + 8u;
					a_2 = target_object + 8u;
					VectorSubtract(frame + 0x14u, a_2, vector3);
				}
				else
				{
					local->at_14[0].u = MEM32(target_object + 0x38u);
					local->at_14[1].u = MEM32(target_object + 0x44u);
					local->at_14[2].u = MEM32(target_object + 0x50u);
				}
			}
		}
		else
			Vector3NormalizeReturnLength(frame + 0x14u, entity_2 + 0x14u);
	}
	else
	{
		local->at_14[0].f = Vector3_x(Entity_wanted_direction_VA(entity_2));
		local->at_14[1].f = Vector3_y(Entity_wanted_direction_VA(entity_2));
		local->at_14[2].f = Vector3_z(Entity_wanted_direction_VA(entity_2));
	}
	if ((((uint8_t)TurnToTargetSteering_flags(turn_to_target_steering)) & 8u) != 0u)
	{
		local->at_4[1] = 0xBF800000u;
		local->at_4[3] = frame + 0x14u;
		local->at_4[2] = frame + 0x14u;
		aim_in = local->at_4[3];
		aim_out = local->at_4[2];
		y = x87_round(FLOAT_AT(aim_in + 4u) * x87_float(local->at_4[1]));
		t1 = x87_round(FLOAT_AT(aim_in + 8u) * x87_float(local->at_4[1]));
		Vector3_x(aim_out) = (float)x87_round(FLOAT_AT(aim_in) * x87_float(local->at_4[1]));
		Vector3_y(aim_out) = (float)y;
		Vector3_z(aim_out) = (float)t1;
	}
	VectorNormalize(frame + 0x14u, &ignored_3, &ignored64);
	ObjectHandleGetForward(Steering_entity_handle(turn_to_target_steering), frame + 0x20u);
	if (fabs(x87_round((double)local->at_20[0] - x87_float(local->at_14[0].u))) > 0.03f || fabs(x87_round((double)local->at_20[1] - x87_float(local->at_14[1].u))) > 0.03f || fabs(x87_round((double)local->at_20[2] - x87_float(local->at_14[2].u))) > 0.03f)
		off_aim = 1u;
	else
		off_aim = 0u;
	zero = off_aim == 0u;
	aligned = zero;
	if (aligned != 0u && !(fabs((double)Entity_pitch_speed(entity_2)) > 0.0001f))
	{
		f0 = fabs((double)Entity_yaw_speed(entity_2));
		t2 = 0.0001f;
		result = (uint16_t)x87_status(f0, t2, 0u);
		if (!(f0 > t2))
		{
			if (aligned == 0u)
			{
				TurnToTargetSteering_facing(turn_to_target_steering) = 0u;
				g_esp = g_esp + 0x44u;
				return result;
			}
			finished = TurnToTargetSteering_facing(turn_to_target_steering);
			if (finished == 0u)
				finished = SteeringFinish(steering_handle, turn_to_target_steering, 1u, 1u, ~TurnToTargetSteering_flags(turn_to_target_steering) & 1u);
			TurnToTargetSteering_facing(turn_to_target_steering) = 1u;
			g_esp = g_esp + 0x44u;
			return finished;
		}
	}
	MatrixGetHeadingPitch(entity_2 + 0x30u, frame + 0x34u, frame + 4u);
	MatrixGetPitchHeading(frame + 0x14u, frame + 0x30u, frame);
	if (MEM32(EntitySpec_walks(Entity_spec(entity_2))) != 0u || (Steering_entity_handle(turn_to_target_steering) & 0x3F800u) == 0x10000u)
	{
		result = EntityComputeYawTurn(entity_2, local->at_34, local->at_30);
		aligned = result;
		if (aligned == 0u)
		{
			TurnToTargetSteering_facing(turn_to_target_steering) = 0u;
			g_esp = g_esp + 0x44u;
			return result;
		}
		finished = TurnToTargetSteering_facing(turn_to_target_steering);
		if (finished == 0u)
			finished = SteeringFinish(steering_handle, turn_to_target_steering, 1u, 1u, ~TurnToTargetSteering_flags(turn_to_target_steering) & 1u);
		TurnToTargetSteering_facing(turn_to_target_steering) = 1u;
		g_esp = g_esp + 0x44u;
		return finished;
	}
	on_yaw = EntityComputeYawTurn(entity_2, local->at_34, local->at_30);
	on_yaw_2 = on_yaw;
	result = EntityComputePitchTurn(entity_2, local->at_4[0], local->at_0);
	if (on_yaw_2 == 0u || result == 0u)
	{
		TurnToTargetSteering_facing(turn_to_target_steering) = 0u;
		g_esp = g_esp + 0x44u;
		return result;
	}
	finished = TurnToTargetSteering_facing(turn_to_target_steering);
	if (finished == 0u)
		finished = SteeringFinish(steering_handle, turn_to_target_steering, 1u, 1u, ~TurnToTargetSteering_flags(turn_to_target_steering) & 1u);
	TurnToTargetSteering_facing(turn_to_target_steering) = 1u;
	g_esp = g_esp + 0x44u;
	return finished;
}

/* TurnToTargetSteering_StateMachine's answer to 0xFFF9: copies the 0x2C-byte start (flags, timeout,
   target, point, direction); with a timeout of 1 or more the entry's timer gets it, else
   TurnToTargetSteeringUpdate is installed. */
void TurnToTargetSteeringInit(uint32_t object, uint32_t game_object_entry, uint32_t data)
{
	uint32_t entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, timeout = 0, turn_to_target_steering = 0, update = 0;

	turn_to_target_steering = object;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &ignored, &ignored_2, &ignored_3);
	Steering_entity_handle(turn_to_target_steering) = Steering_entity_handle(data);
	Steering_redirect(turn_to_target_steering) = Steering_redirect(data);
	TurnToTargetSteering_flags(turn_to_target_steering) = TurnToTargetSteeringStart_flags(data);
	TurnToTargetSteering_target(turn_to_target_steering) = TurnToTargetSteeringStart_target(data);
	Vector3_x(TurnToTargetSteering_point_VA(turn_to_target_steering)) = TurnToTargetSteeringStart_point(data)[0];
	Vector3_y(TurnToTargetSteering_point_VA(turn_to_target_steering)) = TurnToTargetSteeringStart_point(data)[1];
	Vector3_z(TurnToTargetSteering_point_VA(turn_to_target_steering)) = TurnToTargetSteeringStart_point(data)[2];
	Vector3_x(TurnToTargetSteering_direction_VA(turn_to_target_steering)) = TurnToTargetSteeringStart_direction(data)[0];
	Vector3_y(TurnToTargetSteering_direction_VA(turn_to_target_steering)) = TurnToTargetSteeringStart_direction(data)[1];
	Vector3_z(TurnToTargetSteering_direction_VA(turn_to_target_steering)) = TurnToTargetSteeringStart_direction(data)[2];
	update = 0u;
	TurnToTargetSteering_facing(turn_to_target_steering) = 0u;
	timeout = TurnToTargetSteering_timeout(turn_to_target_steering);
	if ((int32_t)timeout <= 0)
	{
		GameObjectEntry_timer(game_object_entry) = -1;
		GameObjectEntry_update(game_object_entry) = TurnToTargetSteeringUpdate_VA;
		return;
	}
	GameObjectEntry_timer(game_object_entry) = timeout;
	GameObjectEntry_update(game_object_entry) = update;
}

/* The TurnToTargetSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TurnToTargetSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t entity_handle = 0, game_object_entry = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, turn_to_target_steering = 0, turn_to_target_steering_3 = 0;

	game_object_entry = entry;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		TurnToTargetSteeringInit(object, game_object_entry, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id == 0xFFFAu)
	{
		turn_to_target_steering = object;
		GameObjectEntry_update(game_object_entry) = 0u;
		if (Steering_redirect(turn_to_target_steering) != 0u)
			return 1u;
		SteeringClearEntitySlot(turn_to_target_steering, 1u);
		return 1u;
	}
	if (id != 0xFFFBu)
		return 0u;
	turn_to_target_steering_3 = object;
	entity_handle = Steering_entity_handle(turn_to_target_steering_3);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &ignored, &ignored_2, &ignored_3);
	GameObjectEntry_timer(game_object_entry) = TurnToTargetSteering_timeout(turn_to_target_steering_3);
	return 1u;
}

/* Registers the TurnToTargetSteering type (Steering 11), the entity's +0xA4, made again when its target
   at +0xC0 changes (EntityFaceTarget): FireOnTarget's and TurnTowardsSound's: fills its GameObjectType
   and stores it in its family. */
void TurnToTargetSteering_Register(uint32_t family)
{
	GameObjectType_startup(TurnToTargetSteeringType_VA) = 0u;
	GameObjectType_shutdown(TurnToTargetSteeringType_VA) = 0u;
	GameObjectType_load(TurnToTargetSteeringType_VA) = 0u;
	GameObjectType_collect(TurnToTargetSteeringType_VA) = 0u;
	GameObjectType_version(TurnToTargetSteeringType_VA) = 0u;
	GameObjectType_flags(TurnToTargetSteeringType_VA) = 0u;
	GameObjectType_size(TurnToTargetSteeringType_VA) = 0x34u;
	GameObjectType_state_machine(TurnToTargetSteeringType_VA) = TurnToTargetSteering_StateMachine_VA;
	GameObjectFamily_types(family)[11] = TurnToTargetSteeringType_VA;
}

/* Destroys the steering of the first handle and makes a new FollowAtOffsetSteering from the data of the
   second argument, when the entity it names still exists; writes the new handle back. */
uint32_t FollowAtOffsetSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t entity = 0, entity_handle = 0, follow_at_offset_steering_start = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0;
	uint32_t steering_handle_2 = 0;

	steering_handle_2 = steering_handle;
	follow_at_offset_steering_start = data;
	entity_handle = Steering_entity_handle(follow_at_offset_steering_start);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	GameObjectDestroy(steering_handle_2, &ignored_3, &ignored, &ignored_2);
	GameObjectCreate(0xAu, 0xDu, follow_at_offset_steering_start, 0x3Cu, &object_handle, &ignored, &ignored_2);
	return object_handle;
}

/* The FollowAtOffsetSteering's update, installed by FollowAtOffsetSteeringInit: destroys the steering
   when the object it follows or the one it moves is gone; otherwise puts the moved object at the offset
   from the followed one and, with flag 0x10, gives it a velocity toward that point. */
uint32_t FollowAtOffsetSteeringUpdate(uint32_t entry, uint32_t steering)
{
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, follow_at_offset_steering = 0, frame = 0, goal_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, other = 0, other_object = 0, pass_direction = 0, position = 0, result = 0, steering_handle = 0, to_goal = 0, to_goal_2 = 0;
	float stack = 0;
	double arrival_radius = 0, ignored64 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	steering_handle = GameObjectEntry_handle(entry);
	follow_at_offset_steering = steering;
	entity_handle = Steering_entity_handle(follow_at_offset_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = FollowAtOffsetSteering_other(follow_at_offset_steering);
	if (other != GameObjectLastHandle)
		GameObjectFromHandle(other, &other_object, &ignored, &ignored_2);
	else
		other_object = GameObjectLastObject;
	if (entity_2 == 0u || other_object == 0u)
	{
		result = SteeringFinish(steering_handle, follow_at_offset_steering, 0u, 0u, 1u);
		g_esp = g_esp + 0x18u;
		return result;
	}
	ObjectPointAtOffset(FollowAtOffsetSteering_flags(follow_at_offset_steering) & 0x1000u, 1u, other_object, follow_at_offset_steering + 0x14u, frame + 0xCu);
	result = MoveToPointSteeringSetDestination(FollowAtOffsetSteering_move(follow_at_offset_steering), frame + 0xCu);
	result = (result & ~0xFFu) | ((uint8_t)FollowAtOffsetSteering_flags(follow_at_offset_steering));
	if ((result & 0x10u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return result;
	}
	goal_point = frame + 0xCu;
	position = entity_2 + 8u;
	to_goal = frame;
	y = x87_round((double)Vector3_y(goal_point) - (double)Vector3_y(position));
	t1 = x87_round((double)Vector3_z(goal_point) - (double)Vector3_z(position));
	Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(goal_point) - (double)Vector3_x(position));
	Vector3_y(to_goal) = (float)y;
	Vector3_z(to_goal) = (float)t1;
	VectorNormalize(frame, &ignored_3, &ignored64);
	arrival_radius = MoveToPointSteeringGetArrivalRadius(FollowAtOffsetSteering_move(follow_at_offset_steering));
	stack = (float)x87_round(arrival_radius * 1e+01);
	to_goal_2 = frame;
	pass_direction = frame;
	y = x87_round((double)Vector3_y(to_goal_2) * stack);
	t2 = x87_round((double)Vector3_z(to_goal_2) * stack);
	Vector3_x(pass_direction) = (float)x87_round((double)Vector3_x(to_goal_2) * stack);
	Vector3_y(pass_direction) = (float)y;
	Vector3_z(pass_direction) = (float)t2;
	result = MoveToPointSteeringSetPassDirection(FollowAtOffsetSteering_move(follow_at_offset_steering), frame);
	g_esp = g_esp + 0x18u;
	return result;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
	uint32_t at_18[2];
	float seek_weight;
	float avoidance_weight;
	uint32_t at_28[2];
	uint32_t flags;
	uint32_t goal_x;
	uint32_t goal_y;
	uint32_t goal_z;
	float speed;
	float forward_limit;
	uint32_t velocity_x;
	uint32_t velocity_y;
	uint32_t velocity_z;
	float average_seconds;
	float average_decay;
} FollowAtOffsetSteeringInit_Locals;

/* Sets up a FollowAtOffsetSteering and its MoveToPointSteering to the point at the offset from the
   leader (ObjectPointAtOffset), with the line-of-sight check for an entity that does not walk; installs
   FollowAtOffsetSteeringUpdate, or finishes when either object is gone. */
void FollowAtOffsetSteeringInit(uint32_t data, uint32_t entry, uint32_t steering_handle, uint32_t object)
{
	FollowAtOffsetSteeringInit_Locals *local = NULL;
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_handle = 0, flags = 0, flags_2 = 0, follow_at_offset_steering = 0, frame = 0, goal_point = 0, goal_x = 0, goal_y = 0, goal_z = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move = 0, offset = 0, other = 0, position = 0, steering_handle_3 = 0, to_goal = 0, to_goal_2 = 0, velocity_ptr = 0, velocity_x = 0, velocity_y = 0, velocity_z = 0;
	uint32_t steering_handle_4 = 0, entry_2 = 0;
	float stack = 0;
	float average_decay = 0, average_seconds = 0, avoidance_weight = 0, forward_limit = 0, seek_weight = 0, speed = 0;
	double f1 = 0, ignored64 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (FollowAtOffsetSteeringInit_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	steering_handle_4 = steering_handle;
	entity_handle = Steering_entity_handle(data);
	follow_at_offset_steering = object;
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = FollowAtOffsetSteeringStart_other(data);
	if (other != GameObjectLastHandle)
		GameObjectFromHandle(other, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if (entity_2 == 0u || entity == 0u)
	{
		steering_handle_3 = steering_handle;
		SteeringFinish(steering_handle_3, follow_at_offset_steering, 0u, 0u, 1u);
		g_esp = g_esp + 0x5Cu;
		return;
	}
	Steering_entity_handle(follow_at_offset_steering) = Steering_entity_handle(data);
	Steering_redirect(follow_at_offset_steering) = Steering_redirect(data);
	flags = FollowAtOffsetSteeringStart_flags(data) | 8u;
	FollowAtOffsetSteering_flags(follow_at_offset_steering) = flags;
	if (MEM32(EntitySpec_walks(Entity_spec(entity_2))) == 0u)
		FollowAtOffsetSteering_flags(follow_at_offset_steering) = flags | 0x800u;
	FollowAtOffsetSteering_other(follow_at_offset_steering) = FollowAtOffsetSteeringStart_other(data);
	offset = follow_at_offset_steering + 0x14u;
	Vector3_x(offset) = FollowAtOffsetSteeringStart_offset(data)[0];
	Vector3_y(FollowAtOffsetSteering_offset_VA(follow_at_offset_steering)) = FollowAtOffsetSteeringStart_offset(data)[1];
	Vector3_z(FollowAtOffsetSteering_offset_VA(follow_at_offset_steering)) = FollowAtOffsetSteeringStart_offset(data)[2];
	ObjectPointAtOffset(FollowAtOffsetSteering_flags(follow_at_offset_steering) & 0x1000u, 1u, entity, offset, frame + 0xCu);
	if ((((uint8_t)FollowAtOffsetSteering_flags(follow_at_offset_steering)) & 0x10u) != 0u)
	{
		goal_point = frame + 0xCu;
		position = entity_2 + 8u;
		to_goal = frame;
		y = x87_round((double)Vector3_y(goal_point) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(goal_point) - (double)Vector3_z(position));
		Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(goal_point) - (double)Vector3_x(position));
		Vector3_y(to_goal) = (float)y;
		Vector3_z(to_goal) = (float)t1;
		VectorNormalize(frame, &ignored_3, &ignored64);
		stack = (float)x87_round((double)FollowAtOffsetSteeringStart_speed(data) * 1e+01);
		to_goal_2 = frame;
		velocity_ptr = frame;
		f1 = x87_round((double)Vector3_y(to_goal_2) * stack);
		t2 = x87_round((double)Vector3_z(to_goal_2) * stack);
		MEMF(velocity_ptr) = (float)x87_round((double)Vector3_x(to_goal_2) * stack);
		MEMF(velocity_ptr + 4u) = (float)f1;
		MEMF(velocity_ptr + 8u) = (float)t2;
	}
	flags_2 = FollowAtOffsetSteering_flags(follow_at_offset_steering);
	x86_rep_stos32(frame + 0x18u, 0u, 0x11u);
	local->at_18[0] = Steering_entity_handle(data);
	goal_x = local->at_C[0];
	local->flags = flags_2;
	goal_z = local->at_C[2];
	local->goal_x = goal_x;
	velocity_x = local->at_0[0];
	local->at_18[1] = steering_handle_4;
	goal_y = local->at_C[1];
	local->goal_z = goal_z;
	velocity_z = local->at_0[2];
	local->velocity_x = velocity_x;
	forward_limit = FollowAtOffsetSteeringStart_forward_limit(data);
	local->goal_y = goal_y;
	velocity_y = local->at_0[1];
	local->velocity_z = velocity_z;
	average_decay = FollowAtOffsetSteeringStart_average_decay(data);
	local->forward_limit = forward_limit;
	average_seconds = FollowAtOffsetSteeringStart_average_seconds(data);
	local->velocity_y = velocity_y;
	speed = FollowAtOffsetSteeringStart_speed(data);
	local->average_decay = average_decay;
	avoidance_weight = FollowAtOffsetSteeringStart_avoidance_weight(data);
	local->average_seconds = average_seconds;
	eax = MEM32(data + 0x10u);
	local->speed = speed;
	seek_weight = FollowAtOffsetSteeringStart_seek_weight(data);
	local->avoidance_weight = avoidance_weight;
	local->at_28[0] = eax;
	move = FollowAtOffsetSteering_move(follow_at_offset_steering);
	local->seek_weight = seek_weight;
	local->at_28[1] = MEM32(data + 0x14u);
	move = MoveToPointSteeringReplace(move, frame + 0x18u);
	FollowAtOffsetSteering_move(follow_at_offset_steering) = move;
	GameObjectEntry_update(entry_2) = FollowAtOffsetSteeringUpdate_VA;
	g_esp = g_esp + 0x5Cu;
}

/* The FollowAtOffsetSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FollowAtOffsetSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t follow_at_offset_steering = 0, follow_at_offset_steering_2 = 0, game_object_entry = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, reached = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0xFFFAu)
		{
			if (id != 0xF005u)
				return 0u;
			reached = MEM32(data + 4u);
			SteeringFinish(handle, object, 0u, reached, 0u);
			return 1u;
		}
		follow_at_offset_steering = object;
		GameObjectEntry_update(game_object_entry) = 0u;
		GameObjectDestroy(FollowAtOffsetSteering_move(follow_at_offset_steering), &ignored, &ignored_2, &ignored_3);
		FollowAtOffsetSteering_move(follow_at_offset_steering) = 0u;
		SteeringClearEntitySlot(follow_at_offset_steering, 0u);
		return 1u;
	}
	follow_at_offset_steering_2 = object;
	FollowAtOffsetSteeringInit(data, game_object_entry, handle, follow_at_offset_steering_2);
	return 1u;
}

/* Registers the FollowAtOffsetSteering type (Steering 13), made by FollowAtOffsetSteeringReplace
   (0xD6330, 0x3C bytes) through EntityReplaceFollowAtOffsetSteering alone, which hands it the entity,
   another object's handle and a vector of three floats: AIGroupUpdate's, for a group's members. Of its
   own code only the descriptions were read: on its start it makes a MoveToPointSteering
   (FollowAtOffsetSteeringInit) whose update, 0xD6380, makes it again: fills its GameObjectType and
   stores it in its family. */
void FollowAtOffsetSteering_Register(uint32_t family)
{
	GameObjectType_startup(FollowAtOffsetSteeringType_VA) = 0u;
	GameObjectType_shutdown(FollowAtOffsetSteeringType_VA) = 0u;
	GameObjectType_load(FollowAtOffsetSteeringType_VA) = 0u;
	GameObjectType_collect(FollowAtOffsetSteeringType_VA) = 0u;
	GameObjectType_version(FollowAtOffsetSteeringType_VA) = 0u;
	GameObjectType_flags(FollowAtOffsetSteeringType_VA) = 0u;
	GameObjectType_size(FollowAtOffsetSteeringType_VA) = 0x20u;
	GameObjectType_state_machine(FollowAtOffsetSteeringType_VA) = FollowAtOffsetSteering_StateMachine_VA;
	GameObjectFamily_types(family)[13] = FollowAtOffsetSteeringType_VA;
}

/* Sets up a MaintainDistSteering from its start (entity, redirect, turn_input, other), zeroes its point
   and turn_side and the entity's sideways, jetpack and boost controls. */
void MaintainDistSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t entity = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	MaintainDistSteering_turn_input(object) = MaintainDistSteeringStart_turn_input(data);
	MaintainDistSteering_other(object) = MaintainDistSteeringStart_other(data);
	Vector3_x(MaintainDistSteering_point_VA(object)) = 0.0f;
	Vector3_y(MaintainDistSteering_point_VA(object)) = 0.0f;
	Vector3_z(MaintainDistSteering_point_VA(object)) = 0.0f;
	MaintainDistSteering_turn_side(object) = 0;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t redirect;
	uint32_t turn_speed;
	uint32_t target_handle;    /* the handle of an Entity */
} MaintainDistSteeringSet_Locals;

/* Starts or restarts a MaintainDistSteering on an entity, which backs it away from the other object:
   restarts the move steering it has when that is one, else destroys it and makes one. Hands back its
   handle. */
uint32_t MaintainDistSteeringSet(uint32_t steering_handle, uint32_t entity_handle, uint32_t redirect, uint32_t target_handle, uint32_t turn_speed)
{
	MaintainDistSteeringSet_Locals *local = NULL;
	uint32_t entity = 0, entity_handle_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, maintain_dist_steering = 0, maintain_dist_steering_handle = 0, object_handle = 0;
	uint32_t steering_handle_2 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (MaintainDistSteeringSet_Locals *)XBOX_PTR(frame);
	steering_handle_2 = steering_handle;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x10u;
		return entity;
	}
	local->at_0 = 0u;
	local->redirect = 0u;
	local->at_0 = entity_handle_2;
	maintain_dist_steering_handle = steering_handle_2;
	local->turn_speed = 0u;
	local->redirect = redirect;
	local->target_handle = 0u;
	local->turn_speed = turn_speed;
	local->target_handle = target_handle;
	if ((maintain_dist_steering_handle & 0x3F800u) != 0x4800u)
	{
		GameObjectDestroy(maintain_dist_steering_handle, &ignored_3, &ignored, &ignored_2);
		GameObjectCreate(0xAu, 9u, frame, 0x10u, &object_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x10u;
		return object_handle;
	}
	if (maintain_dist_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(maintain_dist_steering_handle, &maintain_dist_steering, &ignored, &ignored_2);
	else
		maintain_dist_steering = GameObjectLastObject;
	if (maintain_dist_steering == 0u)
	{
		GameObjectDestroy(maintain_dist_steering_handle, &ignored_3, &ignored, &ignored_2);
		GameObjectCreate(0xAu, 9u, frame, 0x10u, &object_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x10u;
		return object_handle;
	}
	GameObjectSendMessage(0xFFF9u, 0u, maintain_dist_steering_handle, frame, 0x10u, 0u, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x10u;
	return maintain_dist_steering_handle;
}

/* Ends a MaintainDistSteering when the entity is within a radius of its point and all but stopped,
   zeroing its turn, forward, sideways and jetpack controls. */
uint32_t MaintainDistSteeringCheckArrived(uint32_t entity, uint32_t steering_handle, uint32_t object, uint32_t distance)
{
	uint32_t vector3 = 0, vector3_2 = 0, velocity = 0;

	if (FLOAT_AT(EntitySpec_radius(Entity_spec(entity))) > x87_float(distance))
	{
		velocity = entity + 0x14u;
		vector3 = velocity;
		vector3_2 = velocity;
		if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))) < 0.001f))
			return 0u;
		Entity_turn(entity) = 0.0f;
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		SteeringFinish(steering_handle, object, 0u, 1u, 1u);
		return 1u;
	}
	return 0u;
}

typedef volatile struct
{
	float at_0[3];
	uint8_t gap_C[4];
	uint32_t at_10;
} MaintainDistSteeringUpdate_Locals;

/* The MaintainDistSteering's update: keeps the entity facing the other object (SteeringFaceTarget) and
   takes it to its point by turn_side: 0 drives forward or back to it, 1 or -1 strafes; ends on arrival. */
uint32_t MaintainDistSteeringUpdate(uint32_t entry, uint32_t object)
{
	MaintainDistSteeringUpdate_Locals *local = NULL;
	uint32_t answered = 0, arrived = 0, entity_3 = 0, forward = 0, forward_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, maintain_dist_steering = 0, point = 0, position = 0, result = 0, steering_handle = 0, to_point = 0, to_point_2 = 0, turn_side = 0, velocity = 0;
	float angular_velocity = 0, stack = 0;
	double length = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (MaintainDistSteeringUpdate_Locals *)XBOX_PTR(frame);
	steering_handle = GameObjectEntry_handle(entry);
	maintain_dist_steering = object;
	result = Steering_entity_handle(maintain_dist_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_3 = result;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return result;
	}
	point = maintain_dist_steering + 0x10u;
	position = entity_3 + 8u;
	to_point = frame + 0xCu;
	y = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
	t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
	Vector3_x(to_point) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
	Vector3_y(to_point) = (float)y;
	Vector3_z(to_point) = (float)t1;
	local->at_10 = 0u;
	VectorNormalize(frame + 0xCu, &ignored_3, &length);
	stack = (float)length;
	arrived = MaintainDistSteeringCheckArrived(entity_3, steering_handle, maintain_dist_steering, float_to_bits(stack));
	if (arrived == 0u)
	{
		turn_side = MaintainDistSteering_turn_side(maintain_dist_steering);
		if (turn_side == 0u)
		{
			local->at_0[0] = Entity_orientation(entity_3)[2];
			local->at_0[1] = Entity_orientation(entity_3)[5];
			local->at_0[2] = Entity_orientation(entity_3)[8];
			forward = frame;
			velocity = entity_3 + 0x14u;
			angular_velocity = (float)x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_z(velocity)) + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(velocity)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(velocity))));
			forward_2 = frame;
			to_point_2 = frame + 0xCu;
			EntityComputeForwardDrive(entity_3, float_to_bits(angular_velocity), float_to_bits((float)x87_round((double)(float)x87_round(x87_round((double)Vector3_z(forward_2) * (double)Vector3_z(to_point_2)) + x87_round(x87_round((double)Vector3_y(forward_2) * (double)Vector3_y(to_point_2)) + x87_round((double)Vector3_x(forward_2) * (double)Vector3_x(to_point_2)))) * stack)), MaintainDistSteering_turn_input_BITS(maintain_dist_steering));
			result = SteeringFaceTarget(Steering_entity_handle(maintain_dist_steering), MaintainDistSteering_other(maintain_dist_steering));
			g_esp = g_esp + 0x18u;
			return result;
		}
		if (turn_side == 1u)
		{
			Entity_control_sideways(entity_3) = MaintainDistSteering_turn_input(maintain_dist_steering);
			Entity_control_forward(entity_3) = 0.0f;
			result = SteeringFaceTarget(Steering_entity_handle(maintain_dist_steering), MaintainDistSteering_other(maintain_dist_steering));
			g_esp = g_esp + 0x18u;
			return result;
		}
		if (turn_side != 0xFFFFFFFFu)
		{
			Entity_control_forward(entity_3) = 0.0f;
			result = SteeringFaceTarget(Steering_entity_handle(maintain_dist_steering), MaintainDistSteering_other(maintain_dist_steering));
			g_esp = g_esp + 0x18u;
			return result;
		}
		Entity_control_sideways(entity_3) = (float)x87_round((double)MaintainDistSteering_turn_input(maintain_dist_steering) * -1.0);
		Entity_control_forward(entity_3) = 0.0f;
		result = SteeringFaceTarget(Steering_entity_handle(maintain_dist_steering), MaintainDistSteering_other(maintain_dist_steering));
		g_esp = g_esp + 0x18u;
		return result;
	}
	answered = SteeringFinish(steering_handle, maintain_dist_steering, 0u, 1u, 1u);
	g_esp = g_esp + 0x18u;
	return answered;
}

/* The MaintainDistSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MaintainDistSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, id = 0, state_2 = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
			return 0u;
		id = GameObjectMessage_id(message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
				return 0u;
			MaintainDistSteeringPickPoint(object);
			GameObjectEntry_timer(game_object_entry) = 5;
			return 1u;
		}
		GameObjectEntry_update(game_object_entry) = MaintainDistSteeringUpdate_VA;
		MaintainDistSteeringPickPoint(object);
		GameObjectEntry_timer(game_object_entry) = 5;
		return 1u;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		MaintainDistSteeringInit(game_object_entry, object, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 0u);
	return 1u;
}

/* Registers the MaintainDistSteering type (Steering 9), the one the AI script's MaintainDist makes
   (AIActionMaintainDist): fills its GameObjectType and stores it in its family. */
void MaintainDistSteering_Register(uint32_t family)
{
	GameObjectType_startup(MaintainDistSteeringType_VA) = 0u;
	GameObjectType_shutdown(MaintainDistSteeringType_VA) = 0u;
	GameObjectType_load(MaintainDistSteeringType_VA) = 0u;
	GameObjectType_collect(MaintainDistSteeringType_VA) = 0u;
	GameObjectType_version(MaintainDistSteeringType_VA) = 0u;
	GameObjectType_flags(MaintainDistSteeringType_VA) = 0u;
	GameObjectType_size(MaintainDistSteeringType_VA) = 0x20u;
	GameObjectType_state_machine(MaintainDistSteeringType_VA) = MaintainDistSteering_StateMachine_VA;
	GameObjectFamily_types(family)[9] = MaintainDistSteeringType_VA;
}

/* As a FollowPathSteering ends: destroys the MoveToPointSteering it made, clears the entity's
   move_steering and its own update. */
void FollowPathSteeringDestroy(uint32_t object, uint32_t entry)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	EntityGetAI(entity);
	GameObjectDestroy(MEM32(object + 8u), &ignored_3, &ignored, &ignored_2);
	MEM32(object + 8u) = 0u;
	SteeringClearEntitySlot(object, 0u);
	GameObjectEntry_update(entry_2) = 0u;
}

/* Destroys the steering whose handle it is given and creates a FollowPathSteering (GameObject family 10,
   type 14), returning its handle. */
uint32_t FollowPathSteeringReplace(uint32_t old_handle, uint32_t data)
{
	uint32_t entity = 0, entity_handle = 0, follow_path_steering_start = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0;
	uint32_t old_handle_2 = 0;

	old_handle_2 = old_handle;
	follow_path_steering_start = data;
	entity_handle = Steering_entity_handle(follow_path_steering_start);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	GameObjectDestroy(old_handle_2, &ignored_3, &ignored, &ignored_2);
	GameObjectCreate(0xAu, 0xEu, follow_path_steering_start, 0x3Cu, &object_handle, &ignored, &ignored_2);
	return object_handle;
}

typedef volatile struct
{
	uint32_t entity;    /* Entity * */
	uint32_t at_4;
	uint32_t point_ptr;    /* PathPoint * */
	uint32_t last_segment;
	uint32_t at_10[4];
	union { uint32_t u; float f; } at_20[2];
} FollowPathSteeringInit_Locals;

/* Sets up a FollowPathSteering from its start: measures the path's segments, picks the one to begin on
   (the nearest when -1) and how many to go, and sends the entity to its first point
   (FollowPathSteeringMoveToPoint); gives up with no entity or path. */
void FollowPathSteeringInit(uint32_t data, uint32_t object, uint32_t steering_handle)
{
	FollowPathSteeringInit_Locals *local = NULL;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t closing_vector = 0, closing_vector_2 = 0, direction = 0, end_segment = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, flags = 0, follow_path_steering = 0, follow_path_steering_start = 0, frame = 0, ignored = 0, ignored_2 = 0, last_handle = 0, last_position = 0, last_segment = 0, linked = 0, linked_object = 0, looping = 0, next_position = 0, path = 0, path_2 = 0, point_count = 0, point_ptr = 0, point_ptr_2 = 0, position = 0, segment = 0, segment_vector = 0, segment_vector_2 = 0, segments_left = 0, steering_handle_3 = 0;
	uint32_t steering_handle_4 = 0;
	uint32_t t1 = 0, t4 = 0, t7 = 0, t8 = 0;
	double y = 0, t2 = 0, t3 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (FollowPathSteeringInit_Locals *)XBOX_PTR(frame);
	steering_handle_4 = steering_handle;
	follow_path_steering_start = data;
	entity_handle_2 = Steering_entity_handle(follow_path_steering_start);
	follow_path_steering = object;
	if (entity_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	last_handle = GameObjectLastHandle;
	local->entity = entity;
	linked_object = FollowPathSteeringStart_linked_object(follow_path_steering_start);
	if (linked_object != last_handle)
		GameObjectFromHandle(linked_object, &linked, &ignored, &ignored_2);
	else
		linked = GameObjectLastObject;
	if (local->entity == 0u)
	{
		steering_handle_3 = steering_handle;
		SteeringFinish(steering_handle_3, follow_path_steering, 0u, 0u, 1u);
		g_esp = g_esp + 0x34u;
		return;
	}
	path_2 = FollowPathSteeringStart_path(follow_path_steering_start);
	if (path_2 == 0u || PathPointList_points(path_2) == 0u)
	{
		steering_handle_3 = steering_handle;
		SteeringFinish(steering_handle_3, follow_path_steering, 0u, 0u, 1u);
		g_esp = g_esp + 0x34u;
		return;
	}
	if (linked != 0u || FollowPathSteeringStart_linked_object(follow_path_steering_start) == 0u)
	{
		Steering_entity_handle(follow_path_steering) = Steering_entity_handle(follow_path_steering_start);
		Steering_redirect(follow_path_steering) = Steering_redirect(follow_path_steering_start);
		FollowPathSteering_flags(follow_path_steering) = FollowPathSteeringStart_flags(follow_path_steering_start) | 0x18u;
		FollowPathSteering_path(follow_path_steering) = FollowPathSteeringStart_path(follow_path_steering_start);
		FollowPathSteering_segment(follow_path_steering) = FollowPathSteeringStart_segment(follow_path_steering_start);
		FollowPathSteering_steps(follow_path_steering) = FollowPathSteeringStart_steps(follow_path_steering_start);
		FollowPathSteering_direction(follow_path_steering) = FollowPathSteeringStart_direction(follow_path_steering_start);
		FollowPathSteering_linked_object(follow_path_steering) = FollowPathSteeringStart_linked_object(follow_path_steering_start);
		FollowPathSteering_move_start_word_2(follow_path_steering) = MEM32(follow_path_steering_start + 0x8u);
		FollowPathSteering_avoidance_weight(follow_path_steering) = FollowPathSteeringStart_avoidance_weight(follow_path_steering_start);
		FollowPathSteering_move_start_word_4(follow_path_steering) = MEM32(follow_path_steering_start + 0x10u);
		FollowPathSteering_move_start_word_5(follow_path_steering) = MEM32(follow_path_steering_start + 0x14u);
		FollowPathSteering_move_start_word_11(follow_path_steering) = MEM32(follow_path_steering_start + 0x30u);
		FollowPathSteering_speed(follow_path_steering) = FollowPathSteeringStart_speed(follow_path_steering_start);
		if (((FollowPathSteering_flags(follow_path_steering) >> 8) & 0x40u) == 0u)
			local->at_10[0] = 0u;
		else
		{
			t1 = FollowPathSteering_steps(follow_path_steering);
			local->at_10[0] = 1u;
			if (t1 != 0xFFFFFFFFu)
				local->at_10[0] = 0u;
		}
		path = FollowPathSteering_path(follow_path_steering);
		point_count = PathPointList_point_count(path);
		point_ptr = PathPointList_points(path);
		last_segment = point_count - 1u;
		local->point_ptr = point_ptr;
		local->last_segment = last_segment;
		if ((int32_t)last_segment > 0)
		{
			local->at_10[1] = frame + 0x28u;
			local->at_20[0].u = frame + 0x28u;
			local->at_4 = last_segment;
			point_ptr += 0x1Cu;
			do
			{
				local->at_10[2] = point_ptr - 0x1Cu;
				local->at_10[3] = point_ptr + 4u;
				next_position = local->at_10[3];
				position = local->at_10[2];
				segment_vector = local->at_10[1];
				y = x87_round((double)Vector3_y(next_position) - (double)Vector3_y(position));
				t2 = x87_round((double)Vector3_z(next_position) - (double)Vector3_z(position));
				Vector3_x(segment_vector) = (float)x87_round((double)Vector3_x(next_position) - (double)Vector3_x(position));
				Vector3_y(segment_vector) = (float)y;
				Vector3_z(segment_vector) = (float)t2;
				segment_vector_2 = local->at_20[0].u;
				t3 = x87_round((double)Vector3_z(segment_vector_2) * (double)Vector3_z(segment_vector_2));
				local->at_20[1].f = (float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round((double)Vector3_y(segment_vector_2) * (double)Vector3_y(segment_vector_2)) + x87_round((double)Vector3_x(segment_vector_2) * (double)Vector3_x(segment_vector_2))))));
				segments_left = local->at_4;
				MEM32(point_ptr) = local->at_20[1].u;
				t4 = segments_left;
				local->at_4 = t4 - 1u;
				point_ptr += 0x20u;
			} while (t4 != 1u);
			last_segment = local->last_segment;
			point_ptr = local->point_ptr;
		}
		if (((FollowPathSteering_flags(follow_path_steering) >> 8) & 0x20u) != 0u)
		{
			point_ptr += point_count << 5;
			local->at_20[0].u = point_ptr - 0x20u;
			local->at_20[1].u = frame + 0x28u;
			point_ptr_2 = local->point_ptr;
			last_position = local->at_20[0].u;
			closing_vector = local->at_20[1].u;
			y = x87_round((double)Vector3_y(PathPoint_position_VA(point_ptr_2)) - (double)Vector3_y(last_position));
			t5 = x87_round((double)Vector3_z(PathPoint_position_VA(point_ptr_2)) - (double)Vector3_z(last_position));
			Vector3_x(closing_vector) = (float)x87_round((double)Vector3_x(PathPoint_position_VA(point_ptr_2)) - (double)Vector3_x(last_position));
			Vector3_y(closing_vector) = (float)y;
			Vector3_z(closing_vector) = (float)t5;
			local->at_20[1].u = frame + 0x28u;
			closing_vector_2 = local->at_20[1].u;
			t6 = x87_round((double)Vector3_z(closing_vector_2) * (double)Vector3_z(closing_vector_2));
			local->at_20[0].f = (float)x87_round(sqrt(x87_round(t6 + x87_round(x87_round((double)Vector3_y(closing_vector_2) * (double)Vector3_y(closing_vector_2)) + x87_round((double)Vector3_x(closing_vector_2) * (double)Vector3_x(closing_vector_2))))));
			last_segment = local->last_segment;
			MEM32(point_ptr - 4u) = local->at_20[0].u;
		}
		flags = FollowPathSteering_flags(follow_path_steering);
		FollowPathSteering_flag_2(follow_path_steering) = flags & 2u;
		FollowPathSteering_flag_4(follow_path_steering) = flags & 4u;
		FollowPathSteering_flags(follow_path_steering) = flags & ~6u;
		if (point_count == 1u)
			FollowPathSteering_segment(follow_path_steering) = 0;
		if ((uint32_t)FollowPathSteering_segment(follow_path_steering) == 0xFFFFFFFFu)
		{
			segment = FollowPathSteeringFindNearestSegment(follow_path_steering, local->entity + 8u);
			FollowPathSteering_segment(follow_path_steering) = segment;
		}
		segment = FollowPathSteering_segment(follow_path_steering);
		FollowPathSteering_next_segment(follow_path_steering) = segment;
		if ((int32_t)segment < 0)
		{
			SteeringFinish(steering_handle_4, follow_path_steering, 0u, 0u, 1u);
			g_esp = g_esp + 0x34u;
			return;
		}
		t7 = segment - last_segment;
		overflow = x86_overflow_sub32(segment, last_segment, 0u);
		zero = t7 == 0u;
		negative = t7 >> 31;
		if (((negative ^ overflow) | zero) == 0u || FollowPathSteering_path(follow_path_steering) == 0u)
		{
			SteeringFinish(steering_handle_4, follow_path_steering, 0u, 0u, 1u);
			g_esp = g_esp + 0x34u;
			return;
		}
		t8 = FollowPathSteering_flags(follow_path_steering) & 0x2000u;
		local->at_20[1].u = t8;
		if (t8 == 0u)
		{
			end_segment = FollowPathSteering_steps(follow_path_steering);
			if (end_segment != 0xFFFFFFFFu)
			{
				end_segment = FollowPathSteering_direction(follow_path_steering) * end_segment + segment;
				if ((int32_t)end_segment <= (int32_t)last_segment)
				{
					if ((int32_t)end_segment < 0)
						FollowPathSteering_steps(follow_path_steering) = segment;
				}
				else
					FollowPathSteering_steps(follow_path_steering) = point_count - segment - 1u;
			}
			else
			{
				direction = FollowPathSteering_direction(follow_path_steering);
				if ((int32_t)direction <= 0)
				{
					overflow = 0u;
					negative = direction >> 31;
					FollowPathSteering_steps(follow_path_steering) = (((negative ^ overflow) == 0u) - 1u) & segment;
				}
				else
					FollowPathSteering_steps(follow_path_steering) = point_count - segment - 1u;
			}
		}
		if (local->at_10[0] == 0u)
			FollowPathSteering_last_segment(follow_path_steering) = FollowPathSteering_steps(follow_path_steering);
		else
			FollowPathSteering_last_segment(follow_path_steering) = last_segment;
		if ((uint32_t)FollowPathSteering_last_segment(follow_path_steering) == 0u)
			FollowPathSteering_direction(follow_path_steering) = 0;
		if (local->at_20[1].u != 0u || ((FollowPathSteering_flags(follow_path_steering) >> 8) & 0x40u) != 0u)
			looping = 1u;
		else
			looping = 0u;
		FollowPathSteering_looping(follow_path_steering) = looping;
		if (FollowPathSteering_direction(follow_path_steering) >= 0)
		{
			entity_handle = Steering_entity_handle(follow_path_steering_start);
			if (entity_handle != GameObjectLastHandle)
				GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			entity_3 = entity;
			FollowPathSteeringMoveToPoint(FollowPathSteering_segment(follow_path_steering), steering_handle_4, entity_3);
			g_esp = g_esp + 0x34u;
			return;
		}
		FollowPathSteering_next_segment(follow_path_steering) = segment + 1u;
		entity_handle = Steering_entity_handle(follow_path_steering_start);
		if (entity_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
			entity_2 = entity;
		}
		else
			entity_2 = GameObjectLastObject;
		FollowPathSteeringMoveToPoint(FollowPathSteering_segment(follow_path_steering) + 1u, steering_handle_4, entity_2);
		g_esp = g_esp + 0x34u;
		return;
	}
	SteeringFinish(steering_handle_4, follow_path_steering, 0u, 0u, 1u);
	g_esp = g_esp + 0x34u;
}

/* The FollowPathSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FollowPathSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t follow_path_steering = 0, follow_path_steering_2 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
	uint32_t data_4 = 0;

	data_4 = data;
	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id == 0xFFFAu)
		{
			FollowPathSteeringDestroy(object, game_object_entry);
			return 1u;
		}
		if (id != 0xF005u)
			return 0u;
		follow_path_steering_2 = object;
		FollowPathSteeringOnArrival(follow_path_steering_2, game_object_entry, handle, data_4, time, sender);
		return 1u;
	}
	follow_path_steering = object;
	FollowPathSteeringInit(data, follow_path_steering, handle);
	return 1u;
}

/* Registers the FollowPathSteering type (Steering 14), the one the AI script's FollowPath makes, and a
   vehicle's as it loads: MilitaryTransport's and ZenRetrieval's: fills its GameObjectType and stores it
   in its family. */
void FollowPathSteering_Register(uint32_t family)
{
	GameObjectType_startup(FollowPathSteeringType_VA) = 0u;
	GameObjectType_shutdown(FollowPathSteeringType_VA) = 0u;
	GameObjectType_load(FollowPathSteeringType_VA) = 0u;
	GameObjectType_collect(FollowPathSteeringType_VA) = 0u;
	GameObjectType_version(FollowPathSteeringType_VA) = 0u;
	GameObjectType_flags(FollowPathSteeringType_VA) = 0u;
	GameObjectType_size(FollowPathSteeringType_VA) = 0x54u;
	GameObjectType_state_machine(FollowPathSteeringType_VA) = FollowPathSteering_StateMachine_VA;
	GameObjectFamily_types(family)[14] = FollowPathSteeringType_VA;
}

/* Destroys an entity's move steering and makes a LandingSteering from the start given, when the entity
   exists; hands back its handle. */
uint32_t LandingSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, landing_steering_start = 0, object_handle = 0;
	uint32_t steering_handle_2 = 0;

	steering_handle_2 = steering_handle;
	landing_steering_start = data;
	entity_handle = Steering_entity_handle(landing_steering_start);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	GameObjectDestroy(steering_handle_2, &ignored_3, &ignored, &ignored_2);
	GameObjectCreate(0xAu, 0x10u, landing_steering_start, 0x1Cu, &object_handle, &ignored, &ignored_2);
	return object_handle;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} LandingSteeringCheckTargetReached_Locals;

/* Whether a LandingSteering has arrived (on its point and all but stopped): stops the entity, reports it
   once (SteeringFinish) and, without flag 8, ends the steering. */
uint32_t LandingSteeringCheckTargetReached(uint32_t entity, uint32_t object, uint32_t steering_handle)
{
	LandingSteeringCheckTargetReached_Locals *local = NULL;
	uint32_t ebp = 0, frame = 0, ignored = 0, point = 0, position = 0, to_target = 0, vector3 = 0, vector3_2 = 0, velocity = 0;
	uint32_t steering_handle_2 = 0;
	double f1 = 0, length = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (LandingSteeringCheckTargetReached_Locals *)XBOX_PTR(frame);
	steering_handle_2 = steering_handle;
	point = object + 0xCu;
	position = entity + 8u;
	to_target = frame;
	f1 = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
	t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
	MEMF(to_target) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
	MEMF(to_target + 4u) = (float)f1;
	MEMF(to_target + 8u) = (float)t1;
	ebp = 0u;
	if (MEM32(EntitySpec_walks(Entity_spec(entity))) != 0u)
		local->at_4 = ebp;
	VectorNormalize(frame, &ignored, &length);
	if (length < 0.05f || LandingSteering_arrive_now(object) != ebp)
	{
		velocity = entity + 0x14u;
		vector3 = velocity;
		vector3_2 = velocity;
		if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))) < 4.0))
		{
			LandingSteering_arrived(object) = ebp;
			g_esp = g_esp + 0xCu;
			return 0u;
		}
		Entity_control_forward(entity) = 0.0f;
		Entity_control_sideways(entity) = 0.0f;
		Entity_control_jetpack(entity) = 0.0f;
		Vector3_x(velocity) = 0.0f;
		Vector3_y(Entity_velocity_VA(entity)) = 0.0f;
		Vector3_z(Entity_velocity_VA(entity)) = 0.0f;
		if (LandingSteering_arrived(object) == ebp)
			SteeringFinish(steering_handle_2, object, ebp, 1u, ~(LandingSteering_flags(object) >> 3) & 1u);
		LandingSteering_arrive_now(object) = ebp;
		LandingSteering_arrived(object) = 1u;
		g_esp = g_esp + 0xCu;
		return 1u;
	}
	LandingSteering_arrived(object) = ebp;
	g_esp = g_esp + 0xCu;
	return 0u;
}

typedef volatile struct
{
	float at_0[3];
	uint8_t gap_C[12];
	float at_18[3];
	float at_24[3];
	float at_30[3];
} LandingSteeringUpdate_Locals;

/* The LandingSteering's update: until it arrives, eases the entity's velocity toward the point, at speed
   times its top vertical speed and slower as it nears, and sets its forward, sideways and jetpack
   controls to match. */
uint32_t LandingSteeringUpdate(uint32_t entry, uint32_t object)
{
	LandingSteeringUpdate_Locals *local = NULL;
	uint32_t direction = 0, entity = 0, forward = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, landing_steering = 0, point = 0, position = 0, result = 0, right = 0, speed_backward = 0, steering_handle = 0, steering_handle_2 = 0, to_target = 0, up = 0, vector3 = 0, vector3_3 = 0, velocity = 0, wanted_velocity = 0;
	float stack = 0, stack_44 = 0, stack_48 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (LandingSteeringUpdate_Locals *)XBOX_PTR(frame);
	landing_steering = object;
	steering_handle = GameObjectEntry_handle(entry);
	result = Steering_entity_handle(landing_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		steering_handle_2 = steering_handle;
		result = LandingSteeringCheckTargetReached(entity, landing_steering, steering_handle_2);
		if (result != 0u)
		{
			g_esp = g_esp + 0x3Cu;
			return result;
		}
		point = landing_steering + 0xCu;
		position = entity + 8u;
		to_target = frame + 0xCu;
		f1 = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
		MEMF(to_target) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
		MEMF(to_target + 4u) = (float)f1;
		MEMF(to_target + 8u) = (float)t1;
		VectorNormalize(frame + 0xCu, &ignored_3, &f0);
		stack_200000 = (float)f0;
		f0 = x87_round(f0 * 0.025f);
		if (f0 > (double)LandingSteering_speed(landing_steering))
			f0 = (double)LandingSteering_speed(landing_steering);
		stack_1FFFFC = (float)x87_round(FLOAT_AT(EntitySpec_speed_vertical(Entity_spec(entity))) * f0);
		direction = frame + 0xCu;
		wanted_velocity = frame;
		y = x87_round((double)Vector3_y(direction) * stack_1FFFFC);
		t2 = x87_round((double)Vector3_z(direction) * stack_1FFFFC);
		Vector3_x(wanted_velocity) = (float)x87_round((double)Vector3_x(direction) * stack_1FFFFC);
		Vector3_y(wanted_velocity) = (float)y;
		Vector3_z(wanted_velocity) = (float)t2;
		velocity = entity + 0x14u;
		vector3_3 = velocity;
		t3 = x87_round((double)Vector3_z(vector3_3) * (double)Vector3_z(vector3_3));
		stack_44 = (float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round((double)Vector3_y(vector3_3) * (double)Vector3_y(vector3_3)) + x87_round((double)Vector3_x(vector3_3) * (double)Vector3_x(vector3_3))))));
		if (stack_200000 < 4e+01 || fabs(x87_round(stack_44 - x87_round(FLOAT_AT(EntitySpec_speed_vertical(Entity_spec(entity))) * (double)LandingSteering_speed(landing_steering)))) < 0.02f)
		{
			Vector3_x(velocity) = local->at_0[0];
			Vector3_y(Entity_velocity_VA(entity)) = local->at_0[1];
			Vector3_z(Entity_velocity_VA(entity)) = local->at_0[2];
		}
		else
			VectorLerp(velocity, velocity, frame, 0x3D99999Au);
		local->at_18[0] = Entity_orientation(entity)[0];
		local->at_18[1] = Entity_orientation(entity)[3];
		local->at_18[2] = Entity_orientation(entity)[6];
		local->at_24[0] = Entity_orientation(entity)[1];
		local->at_24[1] = Entity_orientation(entity)[4];
		local->at_24[2] = Entity_orientation(entity)[7];
		local->at_30[0] = Entity_orientation(entity)[2];
		local->at_30[1] = Entity_orientation(entity)[5];
		local->at_30[2] = Entity_orientation(entity)[8];
		forward = frame + 0x30u;
		vector3 = velocity;
		t4 = x87_round((double)Vector3_z(forward) * (double)Vector3_z(vector3));
		stack_200000 = (float)x87_round(t4 + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(vector3))));
		right = frame + 0x18u;
		vector3 = velocity;
		t5 = x87_round(FLOAT_AT(right + 8u) * (double)Vector3_z(vector3));
		stack_48 = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(right + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(right) * (double)Vector3_x(vector3))));
		up = frame + 0x24u;
		vector3 = velocity;
		t6 = x87_round(FLOAT_AT(up + 8u) * (double)Vector3_z(vector3));
		stack = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(up + 4u) * (double)Vector3_y(vector3)) + x87_round(FLOAT_AT(up) * (double)Vector3_x(vector3))));
		if (stack_200000 > 0.0f)
		{
			Entity_control_forward(entity) = (float)x87_round(stack_200000 / FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity))));
			result = Entity_spec(entity);
			Entity_control_sideways(entity) = (float)x87_round(stack_48 / FLOAT_AT(EntitySpec_speed_sideways(result)));
			Entity_control_jetpack(entity) = (float)x87_round(stack / FLOAT_AT(EntitySpec_speed_vertical(result)));
			g_esp = g_esp + 0x3Cu;
			return result;
		}
		if (!(stack_200000 < 0.0f))
		{
			Entity_control_forward(entity) = 0.0f;
			result = Entity_spec(entity);
			Entity_control_sideways(entity) = (float)x87_round(stack_48 / FLOAT_AT(EntitySpec_speed_sideways(result)));
			Entity_control_jetpack(entity) = (float)x87_round(stack / FLOAT_AT(EntitySpec_speed_vertical(result)));
			g_esp = g_esp + 0x3Cu;
			return result;
		}
		speed_backward = EntitySpec_speed_backward(Entity_spec(entity));
		if (!(FLOAT_AT(speed_backward) > 0.0f))
		{
			Entity_control_forward(entity) = 0.0f;
			result = Entity_spec(entity);
			Entity_control_sideways(entity) = (float)x87_round(stack_48 / FLOAT_AT(EntitySpec_speed_sideways(result)));
			Entity_control_jetpack(entity) = (float)x87_round(stack / FLOAT_AT(EntitySpec_speed_vertical(result)));
			g_esp = g_esp + 0x3Cu;
			return result;
		}
		Entity_control_forward(entity) = (float)x87_round(stack_200000 / FLOAT_AT(speed_backward));
		result = Entity_spec(entity);
		Entity_control_sideways(entity) = (float)x87_round(stack_48 / FLOAT_AT(EntitySpec_speed_sideways(result)));
		Entity_control_jetpack(entity) = (float)x87_round(stack / FLOAT_AT(EntitySpec_speed_vertical(result)));
		g_esp = g_esp + 0x3Cu;
		return result;
	}
	g_esp = g_esp + 0x3Cu;
	return result;
}

/* Sets up a LandingSteering from its LandingSteeringStart, not yet arrived, and installs
   LandingSteeringUpdate. */
void LandingSteeringInit(uint32_t object, uint32_t data, uint32_t entry)
{
	uint32_t entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &ignored, &ignored_2, &ignored_3);
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	LandingSteering_flags(object) = LandingSteeringStart_flags(data);
	Vector3_x(LandingSteering_point_VA(object)) = LandingSteeringStart_point(data)[0];
	Vector3_y(LandingSteering_point_VA(object)) = LandingSteeringStart_point(data)[1];
	Vector3_z(LandingSteering_point_VA(object)) = LandingSteeringStart_point(data)[2];
	LandingSteering_speed(object) = LandingSteeringStart_speed(data);
	LandingSteering_arrive_now(object) = 0u;
	LandingSteering_arrived(object) = 0u;
	GameObjectEntry_update(entry_2) = LandingSteeringUpdate_VA;
}

/* The LandingSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LandingSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, id = 0;

	game_object_entry = entry;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0xFFFAu)
			return 0u;
		GameObjectEntry_update(game_object_entry) = 0u;
		SteeringClearEntitySlot(object, 0u);
		return 1u;
	}
	LandingSteeringInit(object, data, game_object_entry);
	return 1u;
}

/* Registers the LandingSteering type (Steering 16), made by LandingSteeringReplace (0xF55A0, 0x1C
   bytes), which only four ships call after picking their nearest object: ZenReEntryPod, ZenReconShip,
   ZenShuttle, SeaSergeant. "Landing" is the main session's reading of what they pick; by its functions'
   descriptions (not read line by line) it steers to its point and destroys itself once there and slower
   than 2 (LandingSteeringCheckTargetReached, LandingSteeringUpdate): fills its GameObjectType and stores
   it in its family. */
void LandingSteering_Register(uint32_t family)
{
	GameObjectType_startup(LandingSteeringType_VA) = 0u;
	GameObjectType_shutdown(LandingSteeringType_VA) = 0u;
	GameObjectType_load(LandingSteeringType_VA) = 0u;
	GameObjectType_collect(LandingSteeringType_VA) = 0u;
	GameObjectType_version(LandingSteeringType_VA) = 0u;
	GameObjectType_flags(LandingSteeringType_VA) = 0u;
	GameObjectType_size(LandingSteeringType_VA) = 0x24u;
	GameObjectType_state_machine(LandingSteeringType_VA) = LandingSteering_StateMachine_VA;
	GameObjectFamily_types(family)[16] = LandingSteeringType_VA;
}

/* Each tick sets the entity's velocity to the one that takes it to the point at its offset from the
   other object in one frame (30.30303 a second), or ends itself with a message when either is gone. */
uint32_t AttachToObjectSteeringUpdate(uint32_t entry, uint32_t steering)
{
	uint32_t answered = 0, attach_to_object_steering = 0, entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, goal_point = 0, goal_point_2 = 0, ignored = 0, ignored_2 = 0, object = 0, other = 0, other_object = 0, other_position = 0, position = 0, steering_handle = 0, to_goal = 0, to_goal_2 = 0, velocity = 0, world_offset = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	attach_to_object_steering = steering;
	steering_handle = GameObjectEntry_handle(entry);
	entity_handle = Steering_entity_handle(attach_to_object_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = AttachToObjectSteering_other(attach_to_object_steering);
	if (other != GameObjectLastHandle)
	{
		GameObjectFromHandle(other, &object, &ignored, &ignored_2);
		other_object = object;
	}
	else
		other_object = GameObjectLastObject;
	if (entity_2 == 0u || other_object == 0u)
	{
		answered = SteeringFinish(steering_handle, attach_to_object_steering, 0u, 0u, 1u);
		g_esp = g_esp + 0x24u;
		return answered;
	}
	Matrix3x3MultiplyVector(frame + 0x18u, other_object + 0x30u, attach_to_object_steering + 0x14u);
	other_position = other_object + 8u;
	world_offset = frame + 0x18u;
	goal_point = frame;
	y = x87_round((double)Vector3_y(other_position) + (double)Vector3_y(world_offset));
	t1 = x87_round((double)Vector3_z(other_position) + (double)Vector3_z(world_offset));
	Vector3_x(goal_point) = (float)x87_round((double)Vector3_x(other_position) + (double)Vector3_x(world_offset));
	Vector3_y(goal_point) = (float)y;
	Vector3_z(goal_point) = (float)t1;
	goal_point_2 = frame;
	position = entity_2 + 8u;
	to_goal = frame + 0xCu;
	y = x87_round((double)Vector3_y(goal_point_2) - (double)Vector3_y(position));
	t2 = x87_round((double)Vector3_z(goal_point_2) - (double)Vector3_z(position));
	Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(goal_point_2) - (double)Vector3_x(position));
	Vector3_y(to_goal) = (float)y;
	Vector3_z(to_goal) = (float)t2;
	to_goal_2 = frame + 0xCu;
	velocity = entity_2 + 0x14u;
	y = x87_round((double)Vector3_y(to_goal_2) * x87_float(0x41F26C9Bu));
	t3 = x87_round((double)Vector3_z(to_goal_2) * x87_float(0x41F26C9Bu));
	Vector3_x(velocity) = (float)x87_round((double)Vector3_x(to_goal_2) * x87_float(0x41F26C9Bu));
	Vector3_y(velocity) = (float)y;
	Vector3_z(velocity) = (float)t3;
	g_esp = g_esp + 0x24u;
	return velocity;
}

typedef volatile struct
{
	uint32_t at_0[3];
	float at_C[3];
} AttachToObjectSteeringInit_Locals;

/* Puts the entity at the offset from the other object (the offset turned by its matrix, plus its point)
   and installs the update that keeps it there; ends itself when either is gone. */
void AttachToObjectSteeringInit(uint32_t data, uint32_t object, uint32_t entry, uint32_t steering_handle)
{
	AttachToObjectSteeringInit_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, goal_point = 0, goal_point_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, offset = 0, other = 0, other_object = 0, position = 0, steering_handle_3 = 0, to_goal = 0, to_goal_2 = 0, vector3 = 0, velocity_ptr = 0, world_offset = 0;
	uint32_t entry_2 = 0;
	float stack_1C = 0;
	double f1 = 0, ignored64 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AttachToObjectSteeringInit_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = AttachToObjectSteeringStart_other(data);
	if (other != GameObjectLastHandle)
	{
		GameObjectFromHandle(other, &entity, &ignored, &ignored_2);
		other_object = entity;
	}
	else
		other_object = GameObjectLastObject;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if (entity_2 == 0u || other_object == 0u)
	{
		steering_handle_3 = steering_handle;
		SteeringFinish(steering_handle_3, object, 0u, 0u, 1u);
		g_esp = g_esp + 0x18u;
		return;
	}
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	AttachToObjectSteering_flags(object) = AttachToObjectSteeringStart_flags(data) | 8u;
	AttachToObjectSteering_other(object) = AttachToObjectSteeringStart_other(data);
	offset = object + 0x14u;
	Vector3_x(offset) = AttachToObjectSteeringStart_offset(data)[0];
	Vector3_y(AttachToObjectSteering_offset_VA(object)) = AttachToObjectSteeringStart_offset(data)[1];
	Vector3_z(AttachToObjectSteering_offset_VA(object)) = AttachToObjectSteeringStart_offset(data)[2];
	Matrix3x3MultiplyVector(frame + 0xCu, other_object + 0x30u, offset);
	world_offset = frame + 0xCu;
	goal_point = frame + 0xCu;
	other_object += 8u;
	y = x87_round((double)Vector3_y(other_object) + (double)Vector3_y(world_offset));
	t1 = x87_round((double)Vector3_z(other_object) + (double)Vector3_z(world_offset));
	Vector3_x(goal_point) = (float)x87_round((double)Vector3_x(other_object) + (double)Vector3_x(world_offset));
	Vector3_y(goal_point) = (float)y;
	Vector3_z(goal_point) = (float)t1;
	position = entity_2 + 8u;
	Vector3_x(position) = local->at_C[0];
	Vector3_y(Entity_position_VA(entity_2)) = local->at_C[1];
	Vector3_z(Entity_position_VA(entity_2)) = local->at_C[2];
	if ((((uint8_t)AttachToObjectSteering_flags(object)) & 0x10u) != 0u)
	{
		goal_point_2 = frame + 0xCu;
		vector3 = position;
		to_goal = frame;
		y = x87_round((double)Vector3_y(goal_point_2) - (double)Vector3_y(vector3));
		t2 = x87_round((double)Vector3_z(goal_point_2) - (double)Vector3_z(vector3));
		Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(goal_point_2) - (double)Vector3_x(vector3));
		Vector3_y(to_goal) = (float)y;
		Vector3_z(to_goal) = (float)t2;
		VectorNormalize(frame, &ignored_3, &ignored64);
		stack_1C = (float)x87_round(FLOAT_AT(data + 0x2Cu) * 1e+01);
		to_goal_2 = frame;
		velocity_ptr = frame;
		f1 = x87_round((double)Vector3_y(to_goal_2) * stack_1C);
		t3 = x87_round((double)Vector3_z(to_goal_2) * stack_1C);
		MEMF(velocity_ptr) = (float)x87_round((double)Vector3_x(to_goal_2) * stack_1C);
		MEMF(velocity_ptr + 4u) = (float)f1;
		MEMF(velocity_ptr + 8u) = (float)t3;
	}
	GameObjectEntry_update(entry_2) = AttachToObjectSteeringUpdate_VA;
	g_esp = g_esp + 0x18u;
}

/* The AttachToObjectSteering type's state machine: 0xFFF9 puts the entity at its offset
   (AttachToObjectSteeringInit), 0xFFFA destroys its move and clears its slot, 0xF005 passes a message
   on. */
uint32_t AttachToObjectSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t attach_to_object_steering = 0, game_object_entry = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, reached = 0, steering_handle = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0xFFFAu)
		{
			if (id != 0xF005u)
				return 0u;
			reached = MEM32(data + 4u);
			SteeringFinish(handle, object, 0u, reached, 0u);
			return 1u;
		}
		attach_to_object_steering = object;
		GameObjectEntry_update(game_object_entry) = 0u;
		GameObjectDestroy(MEM32(attach_to_object_steering + 0x8u), &ignored, &ignored_2, &ignored_3);
		MEM32(attach_to_object_steering + 0x8u) = 0u;
		SteeringClearEntitySlot(attach_to_object_steering, 0u);
		return 1u;
	}
	steering_handle = handle;
	AttachToObjectSteeringInit(data, object_2, game_object_entry, steering_handle);
	return 1u;
}

/* Registers the AttachToObjectSteering type (Steering 15): fills its GameObjectType and stores it in its
   family. */
void AttachToObjectSteering_Register(uint32_t family)
{
	GameObjectType_startup(AttachToObjectSteeringType_VA) = 0u;
	GameObjectType_shutdown(AttachToObjectSteeringType_VA) = 0u;
	GameObjectType_load(AttachToObjectSteeringType_VA) = 0u;
	GameObjectType_collect(AttachToObjectSteeringType_VA) = 0u;
	GameObjectType_version(AttachToObjectSteeringType_VA) = 0u;
	GameObjectType_flags(AttachToObjectSteeringType_VA) = 0u;
	GameObjectType_size(AttachToObjectSteeringType_VA) = 0x20u;
	GameObjectType_state_machine(AttachToObjectSteeringType_VA) = AttachToObjectSteering_StateMachine_VA;
	GameObjectFamily_types(family)[15] = AttachToObjectSteeringType_VA;
}

/* Copies a FollowWithinRangeSteering's four words (the entity, the other object and the distance) and
   clears its point and its move. */
void FollowWithinRangeSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, other = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &ignored, &ignored_2, &ignored_3);
	other = FollowWithinRangeSteeringStart_other(data);
	if (other != GameObjectLastHandle)
		GameObjectFromHandle(other, &ignored, &ignored_2, &ignored_3);
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	FollowWithinRangeSteering_other(object) = FollowWithinRangeSteeringStart_other(data);
	FollowWithinRangeSteering_distance(object) = FollowWithinRangeSteeringStart_distance(data);
	Vector3_x(FollowWithinRangeSteering_last_point_VA(object)) = 3.4028235e+38f;
	Vector3_y(FollowWithinRangeSteering_last_point_VA(object)) = 3.4028235e+38f;
	Vector3_z(FollowWithinRangeSteering_last_point_VA(object)) = 3.4028235e+38f;
	FollowWithinRangeSteering_move(object) = 0u;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

typedef volatile struct
{
	float at_0[3];
} FollowWithinRangeSteeringUpdate_Locals;

/* Every 500 ms: with the other object gone, ends itself; while it is farther than the distance, makes
   the entity move to the point at that distance from it (LevelBoundsSteeringSet), else stops that move. */
void FollowWithinRangeSteeringUpdate(uint32_t object, uint32_t entry, uint32_t steering_handle)
{
	FollowWithinRangeSteeringUpdate_Locals *local = NULL;
	uint32_t direction = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, frame = 0, goal_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_point = 0, move = 0, other = 0, position = 0, position_2 = 0, steering_handle_2 = 0, to_other = 0, vector3 = 0, vector3_2 = 0;
	uint32_t steering_handle_4 = 0, entry_2 = 0;
	float stack_1C = 0, stack = 0, stack_2C = 0;
	float goal_x = 0, goal_y = 0, goal_z = 0;
	double distance_squared = 0, f1 = 0, length = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (FollowWithinRangeSteeringUpdate_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	steering_handle_4 = steering_handle;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = FollowWithinRangeSteering_other(object);
	if (other != GameObjectLastHandle)
		GameObjectFromHandle(other, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	if (entity != 0u)
	{
		position_2 = entity + 8u;
		vector3_2 = position_2;
		position = entity_2 + 8u;
		to_other = frame + 0xCu;
		f1 = x87_round((double)Vector3_y(vector3_2) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(vector3_2) - (double)Vector3_z(position));
		MEMF(to_other) = (float)x87_round((double)Vector3_x(vector3_2) - (double)Vector3_x(position));
		MEMF(to_other + 4u) = (float)f1;
		MEMF(to_other + 8u) = (float)t1;
		VectorNormalize(frame + 0xCu, &ignored_3, &length);
		stack_1C = (float)length;
		stack = (float)-(double)FollowWithinRangeSteering_distance(object);
		direction = frame + 0xCu;
		vector3 = position_2;
		goal_point = frame;
		t2 = x87_round((double)Vector3_z(direction) * stack);
		t3 = x87_round(x87_round((double)Vector3_x(direction) * stack) + (double)Vector3_x(vector3));
		t4 = x87_round(x87_round((double)Vector3_y(direction) * stack) + (double)Vector3_y(vector3));
		Vector3_z(goal_point) = (float)x87_round(t2 + (double)Vector3_z(vector3));
		Vector3_x(goal_point) = (float)t3;
		Vector3_y(goal_point) = (float)t4;
		last_point = object + 0x10u;
		stack_2C = (float)FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
		distance_squared = Vector3DistanceSquared(frame, last_point);
		if (!(x87_round((double)stack_2C * stack_2C) < distance_squared))
		{
			GameObjectEntry_timer(entry_2) = 0x1F4;
			g_esp = g_esp + 0x18u;
			return;
		}
		if (!(stack_1C > (double)FollowWithinRangeSteering_distance(object)))
		{
			GameObjectDestroy(FollowWithinRangeSteering_move(object), &ignored_3, &ignored, &ignored_2);
			FollowWithinRangeSteering_move(object) = 0u;
			Entity_control_forward(entity_2) = 0.0f;
			Entity_turn(entity_2) = 0.0f;
			GameObjectEntry_timer(entry_2) = 0x1F4;
			g_esp = g_esp + 0x18u;
			return;
		}
		move = LevelBoundsSteeringSet(FollowWithinRangeSteering_move(object), Steering_entity_handle(object), steering_handle_4, frame, 0x3F800000u, 0u);
		goal_y = local->at_0[1];
		goal_x = local->at_0[0];
		FollowWithinRangeSteering_move(object) = move;
		goal_z = local->at_0[2];
		Vector3_x(last_point) = goal_x;
		Vector3_y(FollowWithinRangeSteering_last_point_VA(object)) = goal_y;
		Vector3_z(FollowWithinRangeSteering_last_point_VA(object)) = goal_z;
		GameObjectEntry_timer(entry_2) = 0x1F4;
		g_esp = g_esp + 0x18u;
		return;
	}
	entity_3 = entity;
	steering_handle_2 = steering_handle;
	SteeringFinish(steering_handle_2, object, entity_3, 1u, 1u);
	g_esp = g_esp + 0x18u;
}

/* The FollowWithinRangeSteering type's state machine: 0xFFF9 copies its data
   (FollowWithinRangeSteeringInit), 0xFFFD or 0xFFFB follows (FollowWithinRangeSteeringUpdate), 0xFFFA
   destroys the move it made and clears its slot. */
uint32_t FollowWithinRangeSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t follow_within_range_steering = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, state_2 = 0, steering_handle = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 == 0u)
		{
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu || id == 0xFFFBu)
			{
				steering_handle = handle;
				FollowWithinRangeSteeringUpdate(object_2, game_object_entry, steering_handle);
				return 1u;
			}
		}
		return 0u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		FollowWithinRangeSteeringInit(game_object_entry, object, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	follow_within_range_steering = object;
	GameObjectDestroy(FollowWithinRangeSteering_move(follow_within_range_steering), &ignored, &ignored_2, &ignored_3);
	SteeringClearEntitySlot(follow_within_range_steering, 0u);
	return 1u;
}

/* Registers the FollowWithinRangeSteering type (Steering 8): fills its GameObjectType and stores it in
   its family. */
void FollowWithinRangeSteering_Register(uint32_t family)
{
	GameObjectType_startup(FollowWithinRangeSteeringType_VA) = 0u;
	GameObjectType_shutdown(FollowWithinRangeSteeringType_VA) = 0u;
	GameObjectType_load(FollowWithinRangeSteeringType_VA) = 0u;
	GameObjectType_collect(FollowWithinRangeSteeringType_VA) = 0u;
	GameObjectType_version(FollowWithinRangeSteeringType_VA) = 0u;
	GameObjectType_flags(FollowWithinRangeSteeringType_VA) = 0u;
	GameObjectType_size(FollowWithinRangeSteeringType_VA) = 0x20u;
	GameObjectType_state_machine(FollowWithinRangeSteeringType_VA) = FollowWithinRangeSteering_StateMachine_VA;
	GameObjectFamily_types(family)[8] = FollowWithinRangeSteeringType_VA;
}

/* Copies a StayAtOffsetSteering's seven words (the entity, the other object, the offset and whether it
   is in the other's frame) and clears its last point and its move. */
void StayAtOffsetSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, other = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &ignored, &ignored_2, &ignored_3);
	other = StayAtOffsetSteeringStart_other(data);
	if (other != GameObjectLastHandle)
		GameObjectFromHandle(other, &ignored, &ignored_2, &ignored_3);
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	StayAtOffsetSteering_other(object) = StayAtOffsetSteeringStart_other(data);
	Vector3_x(StayAtOffsetSteering_offset_VA(object)) = StayAtOffsetSteeringStart_offset(data)[0];
	Vector3_y(StayAtOffsetSteering_offset_VA(object)) = StayAtOffsetSteeringStart_offset(data)[1];
	Vector3_z(StayAtOffsetSteering_offset_VA(object)) = StayAtOffsetSteeringStart_offset(data)[2];
	StayAtOffsetSteering_own_frame(object) = StayAtOffsetSteeringStart_own_frame(data);
	Vector3_x(StayAtOffsetSteering_last_point_VA(object)) = 3.4028235e+38f;
	Vector3_y(StayAtOffsetSteering_last_point_VA(object)) = 3.4028235e+38f;
	Vector3_z(StayAtOffsetSteering_last_point_VA(object)) = 3.4028235e+38f;
	StayAtOffsetSteering_move(object) = 0u;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

typedef volatile struct
{
	float at_0[3];
} StayAtOffsetSteeringUpdate_Locals;

/* Every 500 ms: ends itself with the other object gone, else takes the point at the offset from it (in
   its frame when the flag is set) and, if it moved farther than the entity's radius from the last, makes
   the entity move to it (LevelBoundsSteeringSet). */
void StayAtOffsetSteeringUpdate(uint32_t object, uint32_t entry, uint32_t steering_handle)
{
	StayAtOffsetSteeringUpdate_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, frame = 0, goal_moved = 0, goal_moved_2 = 0, goal_moved_3 = 0, goal_point = 0, goal_point_2 = 0, ignored = 0, ignored_2 = 0, last_point = 0, move = 0, offset = 0, other = 0, position = 0, steering_handle_2 = 0, vector3 = 0;
	uint32_t steering_handle_4 = 0, entry_2 = 0;
	float stack = 0;
	float goal_x = 0, goal_y = 0, goal_z = 0;
	double f1 = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (StayAtOffsetSteeringUpdate_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	steering_handle_4 = steering_handle;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = StayAtOffsetSteering_other(object);
	if (other != GameObjectLastHandle)
		GameObjectFromHandle(other, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	if (entity != 0u)
	{
		if (StayAtOffsetSteering_own_frame(object) == 0u)
		{
			position = entity + 8u;
			offset = object + 0xCu;
			goal_point = frame;
			y = x87_round((double)Vector3_y(position) + (double)Vector3_y(offset));
			t1 = x87_round((double)Vector3_z(position) + (double)Vector3_z(offset));
			Vector3_x(goal_point) = (float)x87_round((double)Vector3_x(position) + (double)Vector3_x(offset));
			Vector3_y(goal_point) = (float)y;
			Vector3_z(goal_point) = (float)t1;
		}
		else
			vcTransformPoint(frame, entity + 0x30u, object + 0xCu, entity + 8u);
		last_point = object + 0x1Cu;
		goal_point_2 = frame;
		vector3 = last_point;
		goal_moved = frame + 0xCu;
		f1 = x87_round((double)Vector3_y(goal_point_2) - (double)Vector3_y(vector3));
		t2 = x87_round((double)Vector3_z(goal_point_2) - (double)Vector3_z(vector3));
		MEMF(goal_moved) = (float)x87_round((double)Vector3_x(goal_point_2) - (double)Vector3_x(vector3));
		MEMF(goal_moved + 4u) = (float)f1;
		MEMF(goal_moved + 8u) = (float)t2;
		stack = (float)FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
		goal_moved_2 = frame + 0xCu;
		goal_moved_3 = frame + 0xCu;
		if (x87_round((double)stack * stack) < (float)x87_round(x87_round(FLOAT_AT(goal_moved_2 + 8u) * FLOAT_AT(goal_moved_3 + 8u)) + x87_round(x87_round(FLOAT_AT(goal_moved_2 + 4u) * FLOAT_AT(goal_moved_3 + 4u)) + x87_round(FLOAT_AT(goal_moved_2) * FLOAT_AT(goal_moved_3)))))
		{
			move = LevelBoundsSteeringSet(StayAtOffsetSteering_move(object), Steering_entity_handle(object), steering_handle_4, frame, 0x3F800000u, 0u);
			goal_x = local->at_0[0];
			goal_y = local->at_0[1];
			StayAtOffsetSteering_move(object) = move;
			goal_z = local->at_0[2];
			Vector3_x(last_point) = goal_x;
			Vector3_y(StayAtOffsetSteering_last_point_VA(object)) = goal_y;
			Vector3_z(StayAtOffsetSteering_last_point_VA(object)) = goal_z;
		}
		GameObjectEntry_timer(entry_2) = 0x1F4;
		g_esp = g_esp + 0x18u;
		return;
	}
	entity_3 = entity;
	steering_handle_2 = steering_handle;
	SteeringFinish(steering_handle_2, object, entity_3, 1u, 1u);
	g_esp = g_esp + 0x18u;
}

/* The StayAtOffsetSteering type's state machine: 0xFFF9 copies its data (StayAtOffsetSteeringInit),
   0xFFFD or 0xFFFB checks the point (StayAtOffsetSteeringUpdate), 0xFFFA destroys the move it made and
   clears its slot. */
uint32_t StayAtOffsetSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, state_2 = 0, stay_at_offset_steering = 0, steering_handle = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 == 0u)
		{
			id = GameObjectMessage_id(game_object_message);
			if (id == 0xFFFDu || id == 0xFFFBu)
			{
				steering_handle = handle;
				StayAtOffsetSteeringUpdate(object_2, game_object_entry, steering_handle);
				return 1u;
			}
		}
		return 0u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		StayAtOffsetSteeringInit(game_object_entry, object, data);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	stay_at_offset_steering = object;
	GameObjectDestroy(StayAtOffsetSteering_move(stay_at_offset_steering), &ignored, &ignored_2, &ignored_3);
	SteeringClearEntitySlot(stay_at_offset_steering, 0u);
	return 1u;
}

/* Registers the StayAtOffsetSteering type (Steering 4): fills its GameObjectType and stores it in its
   family. */
void StayAtOffsetSteering_Register(uint32_t family)
{
	GameObjectType_startup(StayAtOffsetSteeringType_VA) = 0u;
	GameObjectType_shutdown(StayAtOffsetSteeringType_VA) = 0u;
	GameObjectType_load(StayAtOffsetSteeringType_VA) = 0u;
	GameObjectType_collect(StayAtOffsetSteeringType_VA) = 0u;
	GameObjectType_version(StayAtOffsetSteeringType_VA) = 0u;
	GameObjectType_flags(StayAtOffsetSteeringType_VA) = 0u;
	GameObjectType_size(StayAtOffsetSteeringType_VA) = 0x2Cu;
	GameObjectType_state_machine(StayAtOffsetSteeringType_VA) = StayAtOffsetSteering_StateMachine_VA;
	GameObjectFamily_types(family)[4] = StayAtOffsetSteeringType_VA;
}

/* Copies a FaceObjectSteering's three words (the entity, the other object) from the message, zeroes the
   entity's input words (+0x20 to +0x2C) and flags it to start. */
void FaceObjectSteeringInit(uint32_t game_object_entry, uint32_t data, uint32_t object)
{
	uint32_t entity = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	FaceObjectSteering_other(object) = FaceObjectSteeringStart_other(data);
	Entity_control_forward(entity) = 0.0f;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	flags = GameObjectEntry_flags(game_object_entry) | 1u;
	GameObjectEntry_next_state(game_object_entry) = 0;
	GameObjectEntry_flags(game_object_entry) = flags;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} SteeringFaceTarget_Locals;

/* Turns the first object towards the second: the vector between their positions as headings, and, when
   it differs beyond the tolerance, EntityComputeYawTurn. FaceObjectSteering, MaintainDistSteering and
   StrafeAttackSteering use it. */
uint32_t SteeringFaceTarget(uint32_t entity_handle, uint32_t target_handle)
{
	SteeringFaceTarget_Locals *local = NULL;
	uint32_t entity = 0, entity_3 = 0, entity_handle_2 = 0, entity_handle_3 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, result = 0, target_position = 0, to_target = 0;
	float yaw = 0, target_yaw = 0;
	double f1 = 0, heading = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (SteeringFaceTarget_Locals *)XBOX_PTR(frame);
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	entity_handle_3 = target_handle;
	if (entity_handle_3 != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle_3, &result, &ignored, &ignored_2);
	else
		result = GameObjectLastObject;
	if (entity_3 != 0u && result != 0u)
	{
		target_position = result + 8u;
		position = entity_3 + 8u;
		to_target = frame;
		f1 = x87_round((double)Vector3_y(target_position) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(target_position) - (double)Vector3_z(position));
		MEMF(to_target) = (float)x87_round((double)Vector3_x(target_position) - (double)Vector3_x(position));
		MEMF(to_target + 4u) = (float)f1;
		MEMF(to_target + 8u) = (float)t1;
		local->at_4 = 0u;
		VectorNormalize(frame, &ignored_3, &ignored64);
		heading = MatrixGetForwardHeading(entity_3 + 0x30u);
		yaw = (float)heading;
		heading = MatrixGetBasisHeading(frame);
		target_yaw = (float)heading;
		ObjectHandleGetForward(entity_handle_2, frame + 0xCu);
		result = VectorDiffersBeyondTolerance(frame + 0xCu, frame);
		if (result != 0u)
			result = EntityComputeYawTurn(entity_3, float_to_bits(yaw), float_to_bits(target_yaw));
	}
	g_esp = g_esp + 0x18u;
	return result;
}

/* Turns the entity's yaw to face the other object, with the steering's two handles (SteeringFaceTarget). */
uint32_t FaceObjectSteeringUpdate(uint32_t object)
{
	uint32_t steering = 0;

	steering = object;
	return SteeringFaceTarget(Steering_entity_handle(steering), MEM32(steering + 8u));
}

/* The FaceObjectSteering type's state machine: 0xFFF9 copies its three words (FaceObjectSteeringInit),
   0xFFFD in state 0 installs the facing (FaceObjectSteeringUpdate), 0xFFFA clears its slot in the
   entity's refs. */
uint32_t FaceObjectSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, id = 0, state_2 = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u || GameObjectMessage_id(message) != 0xFFFDu)
			return 0u;
		GameObjectEntry_update(game_object_entry) = FaceObjectSteeringUpdate_VA;
		return 1u;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		FaceObjectSteeringInit(game_object_entry, data, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 1u);
	return 1u;
}

/* Registers the FaceObjectSteering type (Steering 3): fills its GameObjectType and stores it in its
   family. */
void FaceObjectSteering_Register(uint32_t family)
{
	GameObjectType_startup(FaceObjectSteeringType_VA) = 0u;
	GameObjectType_shutdown(FaceObjectSteeringType_VA) = 0u;
	GameObjectType_load(FaceObjectSteeringType_VA) = 0u;
	GameObjectType_collect(FaceObjectSteeringType_VA) = 0u;
	GameObjectType_version(FaceObjectSteeringType_VA) = 0u;
	GameObjectType_flags(FaceObjectSteeringType_VA) = 0u;
	GameObjectType_size(FaceObjectSteeringType_VA) = 0xCu;
	GameObjectType_state_machine(FaceObjectSteeringType_VA) = FaceObjectSteering_StateMachine_VA;
	GameObjectFamily_types(family)[3] = FaceObjectSteeringType_VA;
}

/* Copies a TurnToHeadingSteering's five words from the message, zeroes the entity's input words (+0x20
   to +0x2C) and flags it to start. */
void TurnToHeadingSteeringInit(uint32_t entry, uint32_t data, uint32_t object)
{
	uint32_t entity = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	TurnToHeadingSteering_heading(object)[0] = TurnToHeadingSteeringStart_heading(data)[0];
	TurnToHeadingSteering_heading(object)[1] = TurnToHeadingSteeringStart_heading(data)[1];
	TurnToHeadingSteering_heading(object)[2] = TurnToHeadingSteeringStart_heading(data)[2];
	Entity_control_forward(entity) = 0.0f;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

/* Turns the entity's yaw toward the direction vector of the steering (EntityComputeYawTurn) while it
   differs beyond the tolerance, and ends itself with a message once it faces it. */
uint32_t TurnToHeadingSteeringUpdate(uint32_t entry, uint32_t steering)
{
	uint32_t differs = 0, entity_2 = 0, frame = 0, heading_2 = 0, ignored = 0, ignored_2 = 0, result = 0, steering_handle = 0, turn_to_heading_steering = 0;
	float yaw_2 = 0, target_yaw = 0;
	double heading = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	steering_handle = GameObjectEntry_handle(entry);
	turn_to_heading_steering = steering;
	result = Steering_entity_handle(turn_to_heading_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_2 = result;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return result;
	}
	heading = MatrixGetForwardHeading(entity_2 + 0x30u);
	yaw_2 = (float)heading;
	heading_2 = turn_to_heading_steering + 8u;
	heading = MatrixGetBasisHeading(heading_2);
	target_yaw = (float)heading;
	ObjectHandleGetForward(Steering_entity_handle(turn_to_heading_steering), frame);
	differs = VectorDiffersBeyondTolerance(frame, heading_2);
	if (differs != 0u)
	{
		result = EntityComputeYawTurn(entity_2, float_to_bits(yaw_2), float_to_bits(target_yaw));
		if (result != 0u)
			result = SteeringFinish(steering_handle, turn_to_heading_steering, 1u, 1u, 1u);
		g_esp = g_esp + 0xCu;
		return result;
	}
	result = SteeringFinish(steering_handle, turn_to_heading_steering, 1u, 1u, 1u);
	g_esp = g_esp + 0xCu;
	return result;
}

/* The TurnToHeadingSteering type's state machine: 0xFFF9 copies its data and zeroes the entity's input
   words, 0xFFFD in state 0 installs the turn (TurnToHeadingSteeringUpdate), 0xFFFA clears its slot in
   the entity's refs. */
uint32_t TurnToHeadingSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, id = 0, state_2 = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u || GameObjectMessage_id(message) != 0xFFFDu)
			return 0u;
		GameObjectEntry_update(game_object_entry) = TurnToHeadingSteeringUpdate_VA;
		return 1u;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		TurnToHeadingSteeringInit(game_object_entry, data, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 1u);
	return 1u;
}

/* Registers the TurnToHeadingSteering type (Steering 2): fills its GameObjectType and stores it in its
   family. */
void TurnToHeadingSteering_Register(uint32_t family)
{
	GameObjectType_startup(TurnToHeadingSteeringType_VA) = 0u;
	GameObjectType_shutdown(TurnToHeadingSteeringType_VA) = 0u;
	GameObjectType_load(TurnToHeadingSteeringType_VA) = 0u;
	GameObjectType_collect(TurnToHeadingSteeringType_VA) = 0u;
	GameObjectType_version(TurnToHeadingSteeringType_VA) = 0u;
	GameObjectType_flags(TurnToHeadingSteeringType_VA) = 0u;
	GameObjectType_size(TurnToHeadingSteeringType_VA) = 0x14u;
	GameObjectType_state_machine(TurnToHeadingSteeringType_VA) = TurnToHeadingSteering_StateMachine_VA;
	GameObjectFamily_types(family)[2] = TurnToHeadingSteeringType_VA;
}

/* Sets the entity's control_sideways by the steering's turn_side: 0, turn_input, or turn_input negated. */
uint32_t TurnToPointSteeringApplyStrafe(uint32_t result, uint32_t object)
{
	uint32_t entity_handle = 0, ignored = 0, ignored_2 = 0, side_minus_one = 0, turn_side = 0, turn_to_point_steering = 0;
	uint32_t t1 = 0, t2 = 0;

	turn_to_point_steering = object;
	if (turn_to_point_steering == 0u)
		return result;
	entity_handle = Steering_entity_handle(turn_to_point_steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &result, &ignored, &ignored_2);
	else
		result = GameObjectLastObject;
	t1 = TurnToPointSteering_turn_side(turn_to_point_steering);
	turn_side = t1;
	if (t1 == 0u)
	{
		Entity_control_sideways(result) = 0.0f;
		return result;
	}
	t2 = turn_side;
	side_minus_one = t2 - 1u;
	if (t2 == 1u)
	{
		Entity_control_sideways(result) = TurnToPointSteering_turn_input(turn_to_point_steering);
		return result;
	}
	if (side_minus_one != 1u)
		return result;
	Entity_control_sideways(result) = (float)x87_round((double)TurnToPointSteering_turn_input(turn_to_point_steering) * -1.0);
	return result;
}

/* Rolls which way a TurnToPointSteering strafes next (turn_side: 0 none, 1 positive, 2 negative) from
   the one it has and a roll of 0 to 99, and when to roll again (next_change): after the AI's skill delay
   (AIRandomDelayBySkill) for none, 1.5 to 1.8 s for a side. */
uint32_t TurnToPointSteeringRollStrafe(uint32_t result, uint32_t object, uint32_t delay_ms, uint32_t angle)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t angle_2 = 0, angle_3 = 0, angle_4 = 0, entity = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, random_number = 0, random_wait = 0, side_minus_one = 0, turn_side = 0, turn_side_2 = 0, turn_to_point_steering = 0;
	uint32_t delay_ms_3 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;
	double delay_ms_2 = 0;

	delay_ms_3 = delay_ms;
	turn_to_point_steering = object;
	if (turn_to_point_steering == 0u)
		return result;
	t1 = TurnToPointSteering_turn_side(turn_to_point_steering);
	turn_side = t1;
	if (t1 == 0u)
	{
		angle_3 = angle;
		t2 = angle_3 - 0x3Cu;
		overflow = x86_overflow_sub32(angle_3, 0x3Cu, 0u);
		zero = t2 == 0u;
		negative = t2 >> 31;
		turn_side_2 = (((negative ^ overflow) | zero) == 0u) + 1u;
		TurnToPointSteering_turn_side(turn_to_point_steering) = turn_side_2;
	}
	else
	{
		t3 = turn_side;
		side_minus_one = t3 - 1u;
		if (t3 == 1u)
		{
			angle_4 = angle;
			t4 = angle_4 - 0x3Cu;
			overflow = x86_overflow_sub32(angle_4, 0x3Cu, 0u);
			zero = t4 == 0u;
			negative = t4 >> 31;
			TurnToPointSteering_turn_side(turn_to_point_steering) = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
		}
		else if (side_minus_one == 1u)
		{
			angle_2 = angle;
			t5 = angle_2 - 0x3Cu;
			overflow = x86_overflow_sub32(angle_2, 0x3Cu, 0u);
			zero = t5 == 0u;
			negative = t5 >> 31;
			TurnToPointSteering_turn_side(turn_to_point_steering) = (negative ^ overflow) | zero;
		}
		else
		{
			angle_2 = angle;
			if ((int32_t)angle_2 > 0x21)
			{
				t6 = angle_2 - 0x42u;
				overflow = x86_overflow_sub32(angle_2, 0x42u, 0u);
				zero = t6 == 0u;
				negative = t6 >> 31;
				turn_side_2 = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
				TurnToPointSteering_turn_side(turn_to_point_steering) = turn_side_2;
			}
			else
				TurnToPointSteering_turn_side(turn_to_point_steering) = 1;
		}
	}
	result = TurnToPointSteering_turn_side(turn_to_point_steering);
	if (result != 0u)
	{
		if ((int32_t)result <= 0 || (int32_t)result > 2)
			return result;
		random_number = vcRandom();
		random_wait = x86_urem64(0u, random_number, 0x12Cu);
		result = delay_ms;
		TurnToPointSteering_next_change(turn_to_point_steering) = random_wait + result + 0x5DCu;
		return result;
	}
	entity_handle = Steering_entity_handle(turn_to_point_steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_ai = EntityGetAI(entity);
	delay_ms_2 = AIRandomDelayBySkill(entity_ai);
	result = x87_ftol(delay_ms_2) + delay_ms_3;
	TurnToPointSteering_next_change(turn_to_point_steering) = result;
	return result;
}

/* Whether a TurnToPointSteering has reached its point: within twice the larger of the entity's radius
   and a frame's travel at top speed, it stops the entity's turn and pitch, sets control_forward to
   turn_input and ends the steering (SteeringFinish). */
uint32_t TurnToPointSteeringCheckArrived(uint32_t entity_spec, uint32_t entity, uint32_t steering, uint32_t steering_handle, uint32_t distance)
{
	uint32_t radius = 0;
	double f0 = 0;

	radius = EntitySpec_radius(entity_spec);
	f0 = x87_round(FLOAT_AT(EntitySpec_speed_forward(entity_spec)) * 0.033f);
	if (!(f0 > FLOAT_AT(radius)))
		f0 = FLOAT_AT(radius);
	if (!(x87_float(distance) < x87_round(f0 + f0)))
		return 0u;
	Entity_turn(entity) = 0.0f;
	Entity_control_pitch(entity) = 0.0f;
	Entity_control_forward(entity) = TurnToPointSteering_turn_input(steering);
	SteeringFinish(steering_handle, steering, 0u, 1u, 1u);
	return 1u;
}

/* Copies a TurnToPointSteering's data from the message (the entity, the point, the turn rate limited to
   the entity's top speed over its mass, three more words), zeroes the entity's input words (+0x24 to
   +0x2C) and flags it to start. */
void TurnToPointSteeringInit(uint32_t game_object_entry, uint32_t data, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, spec = 0;
	double turn_input = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	spec = Entity_spec(entity_2);
	turn_input = x87_round(FLOAT_AT(EntitySpec_speed_minimum(spec)) / FLOAT_AT(EntitySpec_speed_forward(spec)));
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	if (!(turn_input > (double)Vector3_z(TurnToPointSteering_point_VA(data))))
	{
		if (!((double)Vector3_z(TurnToPointSteering_point_VA(data)) > 1.0))
			turn_input = (double)Vector3_z(TurnToPointSteering_point_VA(data));
		else
			turn_input = 1.0;
	}
	TurnToPointSteering_turn_input(object) = (float)turn_input;
	Vector3_x(TurnToPointSteering_point_VA(object)) = MEMF(data + 0x8u);
	Vector3_y(TurnToPointSteering_point_VA(object)) = Vector3_x(TurnToPointSteering_point_VA(data));
	Vector3_z(TurnToPointSteering_point_VA(object)) = Vector3_y(TurnToPointSteering_point_VA(data));
	TurnToPointSteering_alert(object) = TurnToPointSteering_turn_input_BITS(data);
	TurnToPointSteering_next_change(object) = TurnToPointSteering_turn_side(data);
	TurnToPointSteering_turn_side(object) = TurnToPointSteering_alert(data);
	Entity_control_sideways(entity_2) = 0.0f;
	Entity_control_jetpack(entity_2) = 0.0f;
	Entity_control_boost(entity_2) = 0.0f;
	GameObjectEntry_next_state(game_object_entry) = 0;
	GameObjectEntry_flags(game_object_entry) |= 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8;
	union { uint32_t u; float f; } at_C;
	uint32_t vector3;    /* Vector3 * */
	uint32_t vector3_2;    /* Vector3 * */
	uint32_t steering_handle;
	uint8_t gap_1C[16];
	uint32_t entry;    /* GameObjectEntry * */
	uint32_t at_30;
	uint32_t time;
	uint32_t at_38[3];
} TurnToPointSteeringUpdateTurn_Locals;

/* Update of state 0 of a TurnToPointSteering: turns the entity's yaw and pitch to the point and, when
   both are done, goes to state 2. */
uint32_t TurnToPointSteeringUpdateTurn(uint32_t entry, uint32_t object, uint32_t time, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
	TurnToPointSteeringUpdateTurn_Locals *local = NULL;
	uint32_t alert = 0, entity_3 = 0, entry_2 = 0, flags = 0, frame = 0, goal_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, on_pitch = 0, on_yaw = 0, on_yaw_2 = 0, position = 0, result = 0, spec = 0, time_2 = 0, to_goal = 0, turn_to_point_steering = 0;
	uint32_t t3 = 0;
	double f0 = 0, length = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x44u;
	frame = g_esp;
	local = (TurnToPointSteeringUpdateTurn_Locals *)XBOX_PTR(frame);
	local->entry = entry;
	local->at_30 = object;
	local->time = time;
	local->at_38[0] = arg3;
	local->at_38[1] = arg4;
	local->at_38[2] = arg5;
	turn_to_point_steering = local->at_30;
	result = Steering_entity_handle(turn_to_point_steering);
	local->steering_handle = MEM32(local->entry);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_3 = result;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 == 0u)
	{
		g_esp = g_esp + 0x44u;
		return result;
	}
	spec = Entity_spec(entity_3);
	result = EntityGetAI(entity_3);
	if (result == 0u)
	{
		g_esp = g_esp + 0x44u;
		return result;
	}
	alert = AIUpdateAlert(result);
	TurnToPointSteering_alert(turn_to_point_steering) = alert;
	local->vector3 = entity_3 + 8u;
	local->vector3_2 = turn_to_point_steering + 0xCu;
	local->at_C.u = frame + 0x1Cu;
	goal_point = local->vector3_2;
	position = local->vector3;
	to_goal = local->at_C.u;
	y = x87_round((double)Vector3_y(goal_point) - (double)Vector3_y(position));
	t1 = x87_round((double)Vector3_z(goal_point) - (double)Vector3_z(position));
	Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(goal_point) - (double)Vector3_x(position));
	Vector3_y(to_goal) = (float)y;
	Vector3_z(to_goal) = (float)t1;
	VectorNormalize(frame + 0x1Cu, &ignored_3, &length);
	local->at_C.f = (float)length;
	result = spec;
	result = TurnToPointSteeringCheckArrived(result, entity_3, turn_to_point_steering, local->steering_handle, local->at_C.u);
	if (result != 0u)
	{
		g_esp = g_esp + 0x44u;
		return result;
	}
	MatrixGetHeadingPitch(entity_3 + 0x30u, frame, frame + 8u);
	MatrixGetPitchHeading(frame + 0x1Cu, frame + 0x30u, frame + 4u);
	on_yaw = EntityComputeYawTurn(entity_3, local->at_0, local->at_30);
	on_yaw_2 = on_yaw;
	on_pitch = EntityComputePitchTurn(entity_3, local->at_8, local->at_4);
	if (on_yaw_2 == 0u || on_pitch == 0u)
	{
		Entity_control_forward(entity_3) = (float)x87_round(FLOAT_AT(EntitySpec_speed_minimum(spec)) / FLOAT_AT(EntitySpec_speed_forward(spec)));
		result = TurnToPointSteering_alert(turn_to_point_steering);
		if (result == 0u)
		{
			g_esp = g_esp + 0x44u;
			return result;
		}
		f0 = x87_float(local->at_C.u);
		t2 = 15.0;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (!(f0 > t2))
		{
			g_esp = g_esp + 0x44u;
			return result;
		}
		time_2 = local->time;
		if (TurnToPointSteering_next_change(turn_to_point_steering) < time_2)
		{
			result = vcRandom();
			t3 = x86_urem64(0u, result, 0x64u);
			result = x86_udiv64(0u, result, 0x64u);
			result = TurnToPointSteeringRollStrafe(result, turn_to_point_steering, time_2, t3);
		}
		result = TurnToPointSteeringApplyStrafe(result, turn_to_point_steering);
		g_esp = g_esp + 0x44u;
		return result;
	}
	entry_2 = local->entry;
	Entity_control_forward(entity_3) = TurnToPointSteering_turn_input(turn_to_point_steering);
	flags = GameObjectEntry_flags(entry_2) | 1u;
	GameObjectEntry_next_state(entry_2) = 2;
	GameObjectEntry_flags(entry_2) = flags;
	g_esp = g_esp + 0x44u;
	return entry_2;
}

/* The TurnToPointSteering's update in state 1: flies straight on at full speed, with no turn or pitch,
   until the point is far enough for the entity to turn back to it, then goes to state 2; ends on arrival
   (TurnToPointSteeringCheckArrived), and an alert AI strafes meanwhile. */
uint32_t TurnToPointSteeringUpdatePullAway(uint32_t entry, uint32_t object, uint32_t time)
{
	uint32_t alert = 0, entity_2 = 0, flags = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, now = 0, pitch_rate = 0, point = 0, position = 0, result = 0, spec = 0, spec_2 = 0, to_goal = 0, turn_to_point_steering = 0, yaw_rate = 0;
	uint32_t handle = 0, time_2 = 0, entry_2 = 0;
	float stack_1FFFFC = 0;
	uint32_t t3 = 0;
	double f0 = 0, length = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entry_2 = entry;
	time_2 = time;
	turn_to_point_steering = object;
	result = Steering_entity_handle(turn_to_point_steering);
	handle = GameObjectEntry_handle(entry);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_2 = result;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 != 0u)
	{
		spec_2 = Entity_spec(entity_2);
		result = EntityGetAI(entity_2);
		if (result != 0u)
		{
			alert = AIUpdateAlert(result);
			TurnToPointSteering_alert(turn_to_point_steering) = alert;
			point = turn_to_point_steering + 0xCu;
			position = entity_2 + 8u;
			to_goal = frame;
			y = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
			t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
			Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
			Vector3_y(to_goal) = (float)y;
			Vector3_z(to_goal) = (float)t1;
			VectorNormalize(frame, &ignored_3, &length);
			stack_1FFFFC = (float)length;
			result = spec_2;
			result = TurnToPointSteeringCheckArrived(result, entity_2, turn_to_point_steering, handle, float_to_bits(stack_1FFFFC));
			if (result != 0u)
			{
				g_esp = g_esp + 0xCu;
				return result;
			}
			spec = Entity_spec(entity_2);
			yaw_rate = EntitySpec_yaw_rate(spec);
			pitch_rate = EntitySpec_pitch_rate(spec);
			if (!(FLOAT_AT(yaw_rate) < FLOAT_AT(pitch_rate)))
				f0 = FLOAT_AT(pitch_rate);
			else
				f0 = FLOAT_AT(yaw_rate);
			if (!(stack_1FFFFC < x87_round(FLOAT_AT(EntitySpec_speed_minimum(spec)) * x87_round(3.6e+02 / f0))))
			{
				result = entry_2;
				flags = GameObjectEntry_flags(result) | 1u;
				GameObjectEntry_next_state(result) = 2;
				GameObjectEntry_flags(result) = flags;
				result = 0u;
			}
			else
			{
				result = 0u;
				Entity_turn(entity_2) = 0.0f;
				Entity_control_pitch(entity_2) = 0.0f;
				Entity_control_forward(entity_2) = 1.0;
				Entity_control_boost(entity_2) = 0.0f;
			}
			if (TurnToPointSteering_alert(turn_to_point_steering) != result)
			{
				f0 = stack_1FFFFC;
				t2 = 15.0;
				result = (uint16_t)x87_status(f0, t2, 0u);
				if (f0 > t2)
				{
					now = time_2;
					if (TurnToPointSteering_next_change(turn_to_point_steering) < now)
					{
						result = vcRandom();
						t3 = x86_urem64(0u, result, 0x64u);
						result = x86_udiv64(0u, result, 0x64u);
						result = TurnToPointSteeringRollStrafe(result, turn_to_point_steering, now, t3);
					}
					result = TurnToPointSteeringApplyStrafe(result, turn_to_point_steering);
				}
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return result;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	union { uint32_t u; float f; } at_8;
	uint32_t vector3;    /* Vector3 * */
	uint32_t vector3_2;    /* Vector3 * */
	uint32_t steering_handle;
	uint8_t gap_18[16];
	uint32_t at_28;
	uint32_t at_2C;
	uint32_t time;
	uint32_t at_34[3];
} TurnToPointSteeringUpdateHold_Locals;

/* Update of state 2 of a TurnToPointSteering: keeps turning to the point; with both turns done the
   entity's +0x20 input is the steering's turn_input. */
uint32_t TurnToPointSteeringUpdateHold(uint32_t entry, uint32_t object, uint32_t time, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
	TurnToPointSteeringUpdateHold_Locals *local = NULL;
	uint32_t alert = 0, entity_3 = 0, frame = 0, goal_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, on_pitch = 0, on_yaw = 0, on_yaw_2 = 0, position = 0, result = 0, spec = 0, time_2 = 0, to_goal = 0, turn_to_point_steering = 0;
	uint32_t t3 = 0;
	double f0 = 0, length = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (TurnToPointSteeringUpdateHold_Locals *)XBOX_PTR(frame);
	local->at_28 = entry;
	local->at_2C = object;
	local->time = time;
	local->at_34[0] = arg3;
	local->at_34[1] = arg4;
	local->at_34[2] = arg5;
	turn_to_point_steering = local->at_2C;
	result = Steering_entity_handle(turn_to_point_steering);
	local->steering_handle = MEM32(local->at_28);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_3 = result;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 != 0u)
	{
		spec = Entity_spec(entity_3);
		result = EntityGetAI(entity_3);
		if (result != 0u)
		{
			alert = AIUpdateAlert(result);
			TurnToPointSteering_alert(turn_to_point_steering) = alert;
			local->vector3 = entity_3 + 8u;
			local->vector3_2 = turn_to_point_steering + 0xCu;
			local->at_8.u = frame + 0x18u;
			goal_point = local->vector3_2;
			position = local->vector3;
			to_goal = local->at_8.u;
			y = x87_round((double)Vector3_y(goal_point) - (double)Vector3_y(position));
			t1 = x87_round((double)Vector3_z(goal_point) - (double)Vector3_z(position));
			Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(goal_point) - (double)Vector3_x(position));
			Vector3_y(to_goal) = (float)y;
			Vector3_z(to_goal) = (float)t1;
			VectorNormalize(frame + 0x18u, &ignored_3, &length);
			local->at_8.f = (float)length;
			result = spec;
			result = TurnToPointSteeringCheckArrived(result, entity_3, turn_to_point_steering, local->steering_handle, local->at_8.u);
			if (result != 0u)
			{
				g_esp = g_esp + 0x40u;
				return result;
			}
			MatrixGetHeadingPitch(entity_3 + 0x30u, frame + 0x2Cu, frame + 4u);
			MatrixGetPitchHeading(frame + 0x18u, frame + 0x28u, frame);
			on_yaw = EntityComputeYawTurn(entity_3, local->at_2C, local->at_28);
			on_yaw_2 = on_yaw;
			on_pitch = EntityComputePitchTurn(entity_3, local->at_4, local->at_0);
			if (on_yaw_2 == 0u || on_pitch == 0u)
				Entity_control_forward(entity_3) = (float)x87_round(FLOAT_AT(EntitySpec_speed_minimum(spec)) / FLOAT_AT(EntitySpec_speed_forward(spec)));
			else
				Entity_control_forward(entity_3) = TurnToPointSteering_turn_input(turn_to_point_steering);
			result = TurnToPointSteering_alert(turn_to_point_steering);
			if (result != 0u)
			{
				f0 = x87_float(local->at_8.u);
				t2 = 15.0;
				result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
				if (f0 > t2)
				{
					time_2 = local->time;
					if (TurnToPointSteering_next_change(turn_to_point_steering) < time_2)
					{
						result = vcRandom();
						t3 = x86_urem64(0u, result, 0x64u);
						result = x86_udiv64(0u, result, 0x64u);
						result = TurnToPointSteeringRollStrafe(result, turn_to_point_steering, time_2, t3);
					}
					result = TurnToPointSteeringApplyStrafe(result, turn_to_point_steering);
				}
			}
		}
	}
	g_esp = g_esp + 0x40u;
	return result;
}

typedef volatile struct
{
	float at_0[3];
} TurnToPointSteeringActivate_Locals;

/* On a TurnToPointSteering's first tick: stores the message's number as its timer and the entity's speed
   along its forward vector, in fractions of its top speed times the turn rate, as the steering's current
   rate. */
void TurnToPointSteeringActivate(uint32_t object, uint32_t entry)
{
	TurnToPointSteeringActivate_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, forward = 0, frame = 0, ignored = 0, ignored_2 = 0, pitch_rate = 0, spec = 0, velocity = 0, yaw_rate = 0;
	uint32_t entry_2 = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (TurnToPointSteeringActivate_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	spec = Entity_spec(entity_2);
	pitch_rate = EntitySpec_pitch_rate(spec);
	f0 = x87_round(x87_round(FLOAT_AT(EntitySpec_yaw_rate(spec)) * FLOAT_AT(EntitySpec_mass(spec))) / FLOAT_AT(EntitySpec_yaw_thrust(spec)));
	yaw_rate = EntitySpec_yaw_rate(spec);
	if (!(FLOAT_AT(yaw_rate) < FLOAT_AT(pitch_rate)))
		f1 = FLOAT_AT(pitch_rate);
	else
		f1 = FLOAT_AT(yaw_rate);
	GameObjectEntry_timer(entry_2) = x87_ftol(x87_round(x87_round(x87_round(45.0 / f1) + x87_round(f0 + f0)) * 1e+03));
	local->at_0[0] = Entity_orientation(entity_2)[2];
	local->at_0[1] = Entity_orientation(entity_2)[5];
	local->at_0[2] = Entity_orientation(entity_2)[8];
	forward = frame;
	velocity = entity_2 + 0x14u;
	MEMF(object + 8u) = (float)x87_round(fabs(x87_round((float)x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_z(velocity)) + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(velocity)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(velocity)))) / FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity_2))))) * (double)TurnToPointSteering_turn_input(object));
	g_esp = g_esp + 0xCu;
}

/* The TurnToPointSteering type's state machine: 0xFFF9 copies its data (TurnToPointSteeringInit); state
   0 turns to the point (TurnToPointSteeringUpdateTurn), and 0xFFFB, its wait run out, sends it to state
   1, which pulls away (TurnToPointSteeringUpdatePullAway); state 2 holds the course
   (TurnToPointSteeringUpdateHold); 0xFFFA clears its slot in the entity. */
uint32_t TurnToPointSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t game_object_entry = 0, game_object_message = 0, id = 0, state_2 = 0;

	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				if (state_2 != 2u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
					return 0u;
				GameObjectEntry_update(game_object_entry) = TurnToPointSteeringUpdateHold_VA;
				return 1u;
			}
			if (GameObjectMessage_id(game_object_message) != 0xFFFDu)
				return 0u;
			GameObjectEntry_update(game_object_entry) = TurnToPointSteeringUpdatePullAway_VA;
			return 1u;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
				return 0u;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			return 1u;
		}
		TurnToPointSteeringActivate(object, game_object_entry);
		GameObjectEntry_update(game_object_entry) = TurnToPointSteeringUpdateTurn_VA;
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
		return 1u;
	if (id == 0xFFF9u)
	{
		TurnToPointSteeringInit(game_object_entry, data, object);
		return 1u;
	}
	if (id == 0xFFFEu)
		return 1u;
	if (id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 0u);
	return 1u;
}

/* Registers the TurnToPointSteering type (Steering 1): fills its GameObjectType and stores it in its
   family. */
void TurnToPointSteering_Register(uint32_t family)
{
	GameObjectType_startup(TurnToPointSteeringType_VA) = 0u;
	GameObjectType_shutdown(TurnToPointSteeringType_VA) = 0u;
	GameObjectType_load(TurnToPointSteeringType_VA) = 0u;
	GameObjectType_collect(TurnToPointSteeringType_VA) = 0u;
	GameObjectType_version(TurnToPointSteeringType_VA) = 0u;
	GameObjectType_flags(TurnToPointSteeringType_VA) = 0u;
	GameObjectType_size(TurnToPointSteeringType_VA) = 0x28u;
	GameObjectType_state_machine(TurnToPointSteeringType_VA) = TurnToPointSteering_StateMachine_VA;
	GameObjectFamily_types(family)[1] = TurnToPointSteeringType_VA;
}

/* Sets the entity's control_sideways by the steering's mode: 0, input_scale, or input_scale negated. */
void LevelBoundsSteeringApplyStrafe(uint32_t object)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, level_bounds_steering = 0, mode_minus_one = 0, mode_value = 0;
	uint32_t t1 = 0, t2 = 0;

	level_bounds_steering = object;
	if (level_bounds_steering == 0u)
		return;
	entity_handle = Steering_entity_handle(level_bounds_steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	t1 = LevelBoundsSteering_mode(level_bounds_steering);
	mode_value = t1;
	if (t1 == 0u)
	{
		Entity_control_sideways(entity) = 0.0f;
		return;
	}
	t2 = mode_value;
	mode_minus_one = t2 - 1u;
	if (t2 == 1u)
	{
		Entity_control_sideways(entity) = LevelBoundsSteering_input_scale(level_bounds_steering);
		return;
	}
	if (mode_minus_one != 1u)
		return;
	Entity_control_sideways(entity) = (float)x87_round((double)LevelBoundsSteering_input_scale(level_bounds_steering) * -1.0);
}

/* Rolls which way a LevelBoundsSteering strafes next (mode: 0 none, 1 positive, 2 negative) from the one
   it has and a roll of 0 to 99, and when to roll again: after the AI's skill delay for none, 100 to 499
   ms for a side. */
void LevelBoundsSteeringRollStrafe(uint32_t object, uint32_t delay_ms, uint32_t angle)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t angle_2 = 0, angle_3 = 0, angle_4 = 0, entity = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, level_bounds_steering = 0, mode = 0, mode_2 = 0, mode_minus_one = 0, mode_value = 0, random_number = 0;
	uint32_t delay_ms_3 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;
	double delay_ms_2 = 0;

	delay_ms_3 = delay_ms;
	level_bounds_steering = object;
	if (level_bounds_steering == 0u)
		return;
	t1 = LevelBoundsSteering_mode(level_bounds_steering);
	mode_value = t1;
	if (t1 == 0u)
	{
		angle_3 = angle;
		t2 = angle_3 - 0x3Cu;
		overflow = x86_overflow_sub32(angle_3, 0x3Cu, 0u);
		zero = t2 == 0u;
		negative = t2 >> 31;
		mode_2 = (((negative ^ overflow) | zero) == 0u) + 1u;
		LevelBoundsSteering_mode(level_bounds_steering) = mode_2;
	}
	else
	{
		t3 = mode_value;
		mode_minus_one = t3 - 1u;
		if (t3 == 1u)
		{
			angle_4 = angle;
			t4 = angle_4 - 0x3Cu;
			overflow = x86_overflow_sub32(angle_4, 0x3Cu, 0u);
			zero = t4 == 0u;
			negative = t4 >> 31;
			LevelBoundsSteering_mode(level_bounds_steering) = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
		}
		else if (mode_minus_one == 1u)
		{
			angle_2 = angle;
			t5 = angle_2 - 0x3Cu;
			overflow = x86_overflow_sub32(angle_2, 0x3Cu, 0u);
			zero = t5 == 0u;
			negative = t5 >> 31;
			LevelBoundsSteering_mode(level_bounds_steering) = (negative ^ overflow) | zero;
		}
		else
		{
			angle_2 = angle;
			if ((int32_t)angle_2 > 0x21)
			{
				t6 = angle_2 - 0x42u;
				overflow = x86_overflow_sub32(angle_2, 0x42u, 0u);
				zero = t6 == 0u;
				negative = t6 >> 31;
				mode_2 = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
				LevelBoundsSteering_mode(level_bounds_steering) = mode_2;
			}
			else
				LevelBoundsSteering_mode(level_bounds_steering) = 1;
		}
	}
	mode = LevelBoundsSteering_mode(level_bounds_steering);
	if (mode != 0u)
	{
		if ((int32_t)mode <= 0 || (int32_t)mode > 2)
			return;
		random_number = vcRandom();
		LevelBoundsSteering_next_change(level_bounds_steering) = x86_urem64(0u, random_number, 0x190u) + delay_ms + 0x64u;
		return;
	}
	entity_handle = Steering_entity_handle(level_bounds_steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_ai = EntityGetAI(entity);
	delay_ms_2 = AIRandomDelayBySkill(entity_ai);
	LevelBoundsSteering_next_change(level_bounds_steering) = x87_ftol(delay_ms_2) + delay_ms_3;
}

/* Sets up a LevelBoundsSteering from its LevelBoundsSteeringStart, zeroes the entity's sideways, jetpack
   and boost controls and starts it in state 0. */
void LevelBoundsSteeringInit(uint32_t entry, uint32_t data, uint32_t object)
{
	uint32_t entity = 0, entity_handle = 0, flags = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	LevelBoundsSteering_input_scale(object) = LevelBoundsSteeringStart_input_scale(data);
	LevelBoundsSteering_range_scale(object) = LevelBoundsSteeringStart_range_scale(data);
	LevelBoundsSteering_alert(object) = LevelBoundsSteeringStart_alert(data);
	Vector3_x(LevelBoundsSteering_point_VA(object)) = LevelBoundsSteeringStart_point(data)[0];
	Vector3_y(LevelBoundsSteering_point_VA(object)) = LevelBoundsSteeringStart_point(data)[1];
	Vector3_z(LevelBoundsSteering_point_VA(object)) = LevelBoundsSteeringStart_point(data)[2];
	LevelBoundsSteering_mode(object) = LevelBoundsSteeringStart_mode(data);
	LevelBoundsSteering_next_change(object) = LevelBoundsSteeringStart_next_change(data);
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	Entity_control_boost(entity) = 0.0f;
	flags = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = flags;
}

/* Ends a LevelBoundsSteering when the entity has arrived: within range_scale of its radii of the point,
   or within 2 radii and all but stopped, in which case its turn, forward, sideways and jetpack controls
   are zeroed. */
uint32_t LevelBoundsSteeringCheckArrived(uint32_t entity, uint32_t steering, uint32_t steering_handle, uint32_t distance)
{
	uint32_t vector3 = 0, vector3_2 = 0, velocity = 0;
	double f0 = 0;

	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity)));
	if (!(x87_round(f0 + f0) > x87_float(distance)))
	{
		if (!(x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity))) * (double)LevelBoundsSteering_range_scale(steering)) > x87_float(distance)))
			return 0u;
		SteeringFinish(steering_handle, steering, 0u, 1u, 1u);
		return 1u;
	}
	velocity = entity + 0x14u;
	vector3 = velocity;
	vector3_2 = velocity;
	if (!((float)x87_round(x87_round((double)Vector3_z(vector3) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3) * (double)Vector3_x(vector3_2)))) < 0.001f))
	{
		if (!(x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity))) * (double)LevelBoundsSteering_range_scale(steering)) > x87_float(distance)))
			return 0u;
		SteeringFinish(steering_handle, steering, 0u, 1u, 1u);
		return 1u;
	}
	Entity_turn(entity) = 0.0f;
	Entity_control_forward(entity) = 0.0f;
	Entity_control_sideways(entity) = 0.0f;
	Entity_control_jetpack(entity) = 0.0f;
	SteeringFinish(steering_handle, steering, 0u, 1u, 1u);
	return 1u;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} LevelBoundsSteeringUpdateTurn_Locals;

/* The LevelBoundsSteering's update in state 0: drives on at its speed while it turns the entity to the
   point, and goes to state 2 once it faces it. */
uint32_t LevelBoundsSteeringUpdateTurn(uint32_t entry, uint32_t object)
{
	LevelBoundsSteeringUpdateTurn_Locals *local = NULL;
	uint32_t differs = 0, entity_3 = 0, flags = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_bounds_steering = 0, point = 0, position = 0, radius = 0, result = 0, to_goal = 0;
	uint32_t entry_2 = 0;
	float yaw = 0, stack_1FFFFC = 0;
	double f0 = 0, heading = 0, length = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (LevelBoundsSteeringUpdateTurn_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	level_bounds_steering = object;
	handle = GameObjectEntry_handle(entry);
	result = Steering_entity_handle(level_bounds_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_3 = result;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 != 0u)
	{
		Entity_control_forward(entity_3) = LevelBoundsSteering_speed(level_bounds_steering);
		point = level_bounds_steering + 0xCu;
		position = entity_3 + 8u;
		to_goal = frame;
		y = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
		Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
		Vector3_y(to_goal) = (float)y;
		Vector3_z(to_goal) = (float)t1;
		local->at_4 = 0u;
		VectorNormalize(frame, &ignored_3, &length);
		stack_1FFFFC = (float)length;
		result = LevelBoundsSteeringCheckArrived(entity_3, level_bounds_steering, handle, float_to_bits(stack_1FFFFC));
		if (result == 0u)
		{
			radius = EntitySpec_radius(Entity_spec(entity_3));
			f0 = FLOAT_AT(radius);
			t2 = stack_1FFFFC;
			result = (radius & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
			if (!(f0 < t2))
			{
				g_esp = g_esp + 0x18u;
				return result;
			}
			heading = MatrixGetForwardHeading(entity_3 + 0x30u);
			yaw = (float)heading;
			heading = MatrixGetBasisHeading(frame);
			stack_1FFFFC = (float)heading;
			ObjectHandleGetForward(Steering_entity_handle(level_bounds_steering), frame + 0xCu);
			differs = VectorDiffersBeyondTolerance(frame + 0xCu, frame);
			if (differs != 0u)
			{
				result = EntityComputeYawTurn(entity_3, float_to_bits(yaw), float_to_bits(stack_1FFFFC));
				if (result == 0u)
				{
					g_esp = g_esp + 0x18u;
					return result;
				}
			}
			result = entry_2;
			flags = GameObjectEntry_flags(result) | 1u;
			GameObjectEntry_next_state(result) = 2;
			GameObjectEntry_flags(result) = flags;
		}
	}
	g_esp = g_esp + 0x18u;
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} LevelBoundsSteeringUpdateTurnInPlace_Locals;

/* The LevelBoundsSteering's update in state 1: stands still and turns the entity to the point, going to
   state 2 once it faces it. */
uint32_t LevelBoundsSteeringUpdateTurnInPlace(uint32_t entry, uint32_t object)
{
	LevelBoundsSteeringUpdateTurnInPlace_Locals *local = NULL;
	uint32_t entity_3 = 0, flags = 0, frame = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_bounds_steering = 0, point = 0, position = 0, result = 0, to_goal = 0;
	uint32_t entry_2 = 0;
	float yaw = 0;
	double heading = 0, length = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (LevelBoundsSteeringUpdateTurnInPlace_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	level_bounds_steering = object;
	handle = GameObjectEntry_handle(entry);
	result = Steering_entity_handle(level_bounds_steering);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_3 = result;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 != 0u)
	{
		Entity_control_forward(entity_3) = 0.0f;
		point = level_bounds_steering + 0xCu;
		position = entity_3 + 8u;
		to_goal = frame;
		y = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
		t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
		Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
		Vector3_y(to_goal) = (float)y;
		Vector3_z(to_goal) = (float)t1;
		local->at_4 = 0u;
		VectorNormalize(frame, &ignored_3, &length);
		result = LevelBoundsSteeringCheckArrived(entity_3, level_bounds_steering, handle, float_to_bits((float)length));
		if (result == 0u)
		{
			heading = MatrixGetForwardHeading(entity_3 + 0x30u);
			yaw = (float)heading;
			heading = MatrixGetBasisHeading(frame);
			result = EntityComputeYawTurn(entity_3, float_to_bits(yaw), float_to_bits((float)heading));
			if (result != 0u)
			{
				result = entry_2;
				flags = GameObjectEntry_flags(result) | 1u;
				GameObjectEntry_next_state(result) = 2;
				GameObjectEntry_flags(result) = flags;
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return result;
}

typedef volatile struct
{
	float at_0[3];
	uint8_t gap_C[4];
	uint32_t at_10;
} LevelBoundsSteeringUpdateDrive_Locals;

/* The LevelBoundsSteering's update in state 2: drives the entity to the point
   (EntityComputeForwardDrive) while it keeps facing it, strafing at random when the AI is alert, and
   ends once it has stopped there. */
uint32_t LevelBoundsSteeringUpdateDrive(uint32_t entry, uint32_t object, uint32_t time)
{
	LevelBoundsSteeringUpdateDrive_Locals *local = NULL;
	uint32_t alert = 0, entity_3 = 0, forward = 0, forward_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_bounds_steering = 0, now = 0, on_forward = 0, on_yaw = 0, on_yaw_2 = 0, point = 0, position = 0, random_number = 0, result = 0, steering_handle = 0, to_goal = 0, to_goal_2 = 0, velocity = 0;
	uint32_t steering_handle_3 = 0, stack = 0, time_2 = 0;
	float yaw = 0, stack_200000 = 0;
	double heading = 0, length = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (LevelBoundsSteeringUpdateDrive_Locals *)XBOX_PTR(frame);
	time_2 = time;
	level_bounds_steering = object;
	steering_handle = GameObjectEntry_handle(entry);
	result = Steering_entity_handle(level_bounds_steering);
	steering_handle_3 = steering_handle;
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity_3 = result;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 != 0u)
	{
		result = EntityGetAI(entity_3);
		if (result != 0u)
		{
			alert = AIUpdateAlert(result);
			LevelBoundsSteering_alert(level_bounds_steering) = alert;
			point = level_bounds_steering + 0xCu;
			position = entity_3 + 8u;
			to_goal = frame + 0xCu;
			y = x87_round((double)Vector3_y(point) - (double)Vector3_y(position));
			t1 = x87_round((double)Vector3_z(point) - (double)Vector3_z(position));
			Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(point) - (double)Vector3_x(position));
			Vector3_y(to_goal) = (float)y;
			Vector3_z(to_goal) = (float)t1;
			local->at_10 = 0u;
			VectorNormalize(frame + 0xCu, &ignored_3, &length);
			stack_200000 = (float)length;
			result = LevelBoundsSteeringCheckArrived(entity_3, level_bounds_steering, steering_handle, float_to_bits(stack_200000));
			if (result != 0u)
			{
				g_esp = g_esp + 0x18u;
				return result;
			}
			local->at_0[0] = Entity_orientation(entity_3)[2];
			local->at_0[1] = Entity_orientation(entity_3)[5];
			local->at_0[2] = Entity_orientation(entity_3)[8];
			forward = frame;
			velocity = entity_3 + 0x14u;
			stack = float_to_bits((float)x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_z(velocity)) + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(velocity)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(velocity)))));
			forward_2 = frame;
			to_goal_2 = frame + 0xCu;
			stack_200000 = (float)x87_round((double)(float)x87_round(x87_round((double)Vector3_z(forward_2) * (double)Vector3_z(to_goal_2)) + x87_round(x87_round((double)Vector3_y(forward_2) * (double)Vector3_y(to_goal_2)) + x87_round((double)Vector3_x(forward_2) * (double)Vector3_x(to_goal_2)))) * stack_200000);
			on_forward = EntityComputeForwardDrive(entity_3, stack, float_to_bits(stack_200000), LevelBoundsSteering_input_scale_BITS(level_bounds_steering));
			stack = on_forward;
			heading = MatrixGetForwardHeading(entity_3 + 0x30u);
			yaw = (float)heading;
			if (!(FLOAT_AT(EntitySpec_radius(Entity_spec(entity_3))) > stack_200000))
			{
				heading = MatrixGetBasisHeading(frame + 0xCu);
				on_yaw_2 = EntityComputeYawTurn(entity_3, float_to_bits(yaw), float_to_bits((float)heading));
				on_yaw = on_yaw_2;
			}
			else
			{
				on_yaw = 1u;
				Entity_turn(entity_3) = 0.0f;
			}
			if (LevelBoundsSteering_alert(level_bounds_steering) == 0u)
			{
				result = stack;
				if (result == 0u || on_yaw == 0u)
				{
					g_esp = g_esp + 0x18u;
					return result;
				}
				result = SteeringFinish(steering_handle_3, level_bounds_steering, 0u, 1u, 1u);
				g_esp = g_esp + 0x18u;
				return result;
			}
			now = time_2;
			if (LevelBoundsSteering_next_change(level_bounds_steering) < now)
			{
				random_number = vcRandom();
				LevelBoundsSteeringRollStrafe(level_bounds_steering, now, x86_urem64(0u, random_number, 0x64u));
			}
			LevelBoundsSteeringApplyStrafe(level_bounds_steering);
			result = stack;
			if (result != 0u && on_yaw != 0u)
				result = SteeringFinish(steering_handle_3, level_bounds_steering, 0u, 1u, 1u);
			g_esp = g_esp + 0x18u;
			return result;
		}
	}
	g_esp = g_esp + 0x18u;
	return result;
}

typedef volatile struct
{
	float at_0[3];
} LevelBoundsSteeringActivate_Locals;

/* As state 0 starts: gives the entry the time the entity takes to turn half round as its wait, and keeps
   the entity going at the speed it already has, as a fraction of its top speed (1 at most, 0 under 0.1)
   times input_scale. */
void LevelBoundsSteeringActivate(uint32_t object, uint32_t entry)
{
	LevelBoundsSteeringActivate_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, forward = 0, frame = 0, ignored = 0, ignored_2 = 0, velocity = 0;
	uint32_t entry_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (LevelBoundsSteeringActivate_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	GameObjectEntry_timer(entry_2) = x87_ftol(x87_round(x87_round(1.8e+02 / FLOAT_AT(EntitySpec_yaw_rate(Entity_spec(entity_2)))) * 1e+03));
	local->at_0[0] = Entity_orientation(entity_2)[2];
	local->at_0[1] = Entity_orientation(entity_2)[5];
	local->at_0[2] = Entity_orientation(entity_2)[8];
	forward = frame;
	velocity = entity_2 + 0x14u;
	f0 = fabs(x87_round((float)x87_round(x87_round((double)Vector3_z(forward) * (double)Vector3_z(velocity)) + x87_round(x87_round((double)Vector3_y(forward) * (double)Vector3_y(velocity)) + x87_round((double)Vector3_x(forward) * (double)Vector3_x(velocity)))) / FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity_2)))));
	LevelBoundsSteering_speed(object) = (float)f0;
	if (1.0 < f0)
		f0 = 1.0;
	f0 = x87_round(f0 * (double)LevelBoundsSteering_input_scale(object));
	LevelBoundsSteering_speed(object) = (float)f0;
	if (f0 < 0.1f)
		LevelBoundsSteering_speed(object) = 0.0f;
	Entity_control_forward(entity_2) = LevelBoundsSteering_speed(object);
	g_esp = g_esp + 0xCu;
}

/* The LevelBoundsSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LevelBoundsSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t entry_2 = 0, message_id = 0, message_ptr = 0, state_2 = 0;

	state_2 = state;
	message_ptr = message;
	entry_2 = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u)
			{
				if (state_2 != 2u || GameObjectMessage_id(message_ptr) != 0xFFFDu)
					return 0u;
				GameObjectEntry_update(entry_2) = LevelBoundsSteeringUpdateDrive_VA;
				return 1u;
			}
			if (GameObjectMessage_id(message_ptr) != 0xFFFDu)
				return 0u;
			GameObjectEntry_update(entry_2) = LevelBoundsSteeringUpdateTurnInPlace_VA;
			return 1u;
		}
		message_id = GameObjectMessage_id(message_ptr);
		if (message_id != 0xFFFDu)
		{
			if (message_id != 0xFFFBu)
				return 0u;
			GameObjectEntry_flags(entry_2) |= 1u;
			GameObjectEntry_next_state(entry_2) = 1;
			return 1u;
		}
		LevelBoundsSteeringActivate(object, entry_2);
		GameObjectEntry_update(entry_2) = LevelBoundsSteeringUpdateTurn_VA;
		return 1u;
	}
	message_id = GameObjectMessage_id(message_ptr);
	if (message_id == 0xFFFFu)
		return 1u;
	if (message_id == 0xFFF9u)
	{
		LevelBoundsSteeringInit(entry_2, data, object);
		return 1u;
	}
	if (message_id == 0xFFFEu)
		return 1u;
	if (message_id != 0xFFFAu)
		return 0u;
	SteeringClearEntitySlot(object, 0u);
	return 1u;
}

/* LevelBoundsSteering_StateMachine entered 4 bytes in, after it loads the state: 0xFFF9 sets it up
   (LevelBoundsSteeringInit); state 0 turns while it drives on (LevelBoundsSteeringUpdateTurn), 0xFFFB,
   its wait run out, sends it to state 1, which turns standing (LevelBoundsSteeringUpdateTurnInPlace);
   state 2 drives to the point (LevelBoundsSteeringUpdateDrive); 0xFFFA clears its slot. */
uint32_t LevelBoundsSteering_StateMachineTail(uint32_t state, uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t state_entry, uint32_t state_object, uint32_t arg2, uint32_t message, uint32_t message_data, uint32_t arg5)
{
	uint32_t data = 0, data_word = 0, data_word_2 = 0, eax = 0, ecx = 0, entry = 0, esi_2 = 0, handle = 0, message_id = 0, message_ptr = 0, object = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = state_entry;
	MEM32(g_esp + 8u) = state_object;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = message;
	MEM32(g_esp + 0x14u) = message_data;
	MEM32(g_esp + 0x18u) = arg5;
	message_ptr = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	entry = MEM32(g_esp + 8u);
	handle = GameObjectEntry_handle(entry);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(message_ptr + 4u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (state != 0x7FFFu)
	{
		if (state != 0u)
		{
			if (state != 1u)
			{
				if (state == 2u && MEM32(message_ptr) == 0xFFFDu)
				{
					GameObjectEntry_update(entry) = LevelBoundsSteeringUpdateDrive_VA;
					g_esp = g_esp + 4u;
					g_esp = g_esp + 4u;
					g_esp = g_esp + 4u;
					g_esp = g_esp + 0x1Cu;
					return 1u;
				}
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				return 0u;
			}
			if (MEM32(message_ptr) != 0xFFFDu)
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				return 0u;
			}
			g_esp = g_esp + 4u;
			GameObjectEntry_update(entry) = LevelBoundsSteeringUpdateTurnInPlace_VA;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return 1u;
		}
		message_id = MEM32(message_ptr);
		if (message_id != 0xFFFDu)
		{
			if (message_id != 0xFFFBu)
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				return 0u;
			}
			GameObjectEntry_flags(entry) |= 1u;
			g_esp = g_esp + 4u;
			GameObjectEntry_next_state(entry) = 1;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return 1u;
		}
		data_word = MEM32(g_esp + 0x24u);
		data_word_2 = MEM32(g_esp + 0x20u);
		object = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = data_word;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = data_word_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = handle;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entry;
		LevelBoundsSteeringActivate(object, MEM32(g_esp));
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 4u;
		GameObjectEntry_update(entry) = LevelBoundsSteeringUpdateTurn_VA;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		return 1u;
	}
	message_id = MEM32(message_ptr);
	if (message_id == 0xFFFFu)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		return 1u;
	}
	if (message_id != 0xFFF9u)
	{
		if (message_id == 0xFFFEu)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return 1u;
		}
		if (message_id != 0xFFFAu)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return 0u;
		}
		ecx = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = handle;
		SteeringClearEntitySlot(MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		g_esp = g_esp + 0xCu;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		return 1u;
	}
	eax = MEM32(g_esp + 0x24u);
	object = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	data = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = handle;
	LevelBoundsSteeringInit(entry, data, object);
	g_esp = g_esp + 0xCu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	return 1u;
}

/* Registers the LevelBoundsSteering type (Steering 0), made where an object's point leaves the level's
   box (LevelBoundsMin, BoxClampPointToInsetBox): fills its GameObjectType and stores it in its family. */
uint32_t LevelBoundsSteering_Register(uint32_t family)
{
	uint32_t game_object_family = 0;

	GameObjectType_startup(LevelBoundsSteeringType_VA) = 0u;
	GameObjectType_shutdown(LevelBoundsSteeringType_VA) = 0u;
	GameObjectType_load(LevelBoundsSteeringType_VA) = 0u;
	GameObjectType_collect(LevelBoundsSteeringType_VA) = 0u;
	GameObjectType_version(LevelBoundsSteeringType_VA) = 0u;
	GameObjectType_flags(LevelBoundsSteeringType_VA) = 0u;
	game_object_family = family;
	GameObjectType_size(LevelBoundsSteeringType_VA) = 0x2Cu;
	GameObjectType_state_machine(LevelBoundsSteeringType_VA) = LevelBoundsSteering_StateMachine_VA;
	GameObjectFamily_types(game_object_family)[0] = LevelBoundsSteeringType_VA;
	return game_object_family;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C;
	uint32_t redirect;
	uint8_t gap_14[12];
	uint32_t input_scale;
	uint32_t at_24;
	uint32_t alert;
	uint32_t mode;
	uint32_t next_change;
} LevelBoundsSteeringSet_Locals;

/* Sends an entity to a point with a LevelBoundsSteering, the point clamped into the level's box less two
   of its radii: restarts the one it has when the point moved more than a radius, else destroys the old
   steering and makes one. Hands back its handle. */
uint32_t LevelBoundsSteeringSet(uint32_t steering_handle, uint32_t entity_handle, uint32_t redirect, uint32_t point, uint32_t input_scale, uint32_t range_scale)
{
	LevelBoundsSteeringSet_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_handle_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_bounds_steering = 0, level_bounds_steering_handle = 0, object_handle = 0, point_2 = 0, to_goal = 0, to_goal_2 = 0, to_goal_3 = 0, vector3 = 0;
	uint32_t point_3 = 0, steering_handle_2 = 0;
	float stack_1FFFFC = 0;
	double f0 = 0, y = 0, t1 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (LevelBoundsSteeringSet_Locals *)XBOX_PTR(frame);
	steering_handle_2 = steering_handle;
	point_3 = point;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	object_handle = 0u;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x34u;
		return object_handle;
	}
	x86_rep_stos32(frame + 0xCu, object_handle, 0xAu);
	local->redirect = redirect;
	local->at_C = entity_handle_2;
	local->input_scale = input_scale;
	if (!(2.0 > x87_float(range_scale)))
		local->at_24 = range_scale;
	else
		local->at_24 = 0x40000000u;
	local->alert = 0u;
	local->mode = 0xFFFFFFFFu;
	local->next_change = 0u;
	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
	BoxClampPointToInsetBox(LevelBoundsMin_VA, point_3, float_to_bits((float)x87_round(f0 + f0)), frame + 0x14u);
	level_bounds_steering_handle = steering_handle_2;
	if ((level_bounds_steering_handle & 0x3F800u) != 0u)
	{
		GameObjectDestroy(level_bounds_steering_handle, &ignored_3, &ignored, &ignored_2);
		GameObjectCreate(0xAu, 0u, frame + 0xCu, 0x28u, &object_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x34u;
		return object_handle;
	}
	if (level_bounds_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(level_bounds_steering_handle, &level_bounds_steering, &ignored, &ignored_2);
	else
		level_bounds_steering = GameObjectLastObject;
	if (level_bounds_steering == 0u)
	{
		GameObjectDestroy(level_bounds_steering_handle, &ignored_3, &ignored, &ignored_2);
		GameObjectCreate(0xAu, 0u, frame + 0xCu, 0x28u, &object_handle, &ignored, &ignored_2);
		g_esp = g_esp + 0x34u;
		return object_handle;
	}
	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
	local->alert = LevelBoundsSteering_alert(level_bounds_steering);
	local->mode = LevelBoundsSteering_mode(level_bounds_steering);
	stack_1FFFFC = (float)f0;
	local->next_change = LevelBoundsSteering_next_change(level_bounds_steering);
	point_2 = level_bounds_steering + 0xCu;
	vector3 = point_3;
	to_goal = frame;
	y = x87_round((double)Vector3_y(point_2) - (double)Vector3_y(vector3));
	t1 = x87_round((double)Vector3_z(point_2) - (double)Vector3_z(vector3));
	Vector3_x(to_goal) = (float)x87_round((double)Vector3_x(point_2) - (double)Vector3_x(vector3));
	Vector3_y(to_goal) = (float)y;
	Vector3_z(to_goal) = (float)t1;
	to_goal_2 = frame;
	to_goal_3 = frame;
	if (x87_round((double)stack_1FFFFC * stack_1FFFFC) < (float)x87_round(x87_round((double)Vector3_z(to_goal_2) * (double)Vector3_z(to_goal_3)) + x87_round(x87_round((double)Vector3_y(to_goal_2) * (double)Vector3_y(to_goal_3)) + x87_round((double)Vector3_x(to_goal_2) * (double)Vector3_x(to_goal_3)))))
		GameObjectSendMessage(0xFFF9u, 0u, level_bounds_steering_handle, frame + 0xCu, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
	g_esp = g_esp + 0x34u;
	return level_bounds_steering_handle;
}

/* Sets up a rolling weighted average of floats (mode 0) or vectors (mode 1): its decay (0 to 1), a ring
   of duration x 33 samples (1 at least, capacity at most) and the ring's buffer. */
void WeightedAverageInit(uint32_t average, uint32_t mode, uint32_t decay, uint32_t duration, uint32_t capacity)
{
	uint32_t average_mode = 0, capacity_2 = 0, edi = 0, float_samples = 0, length = 0, length_high = 0, mode_2 = 0, vector_samples = 0, weighted_average = 0;
	uint32_t t2 = 0;
	uint64_t t1 = 0;
	double decay_2 = 0;

	mode_2 = mode;
	weighted_average = average;
	WeightedAverage_mode(weighted_average) = mode_2;
	if (!(x87_float(decay) < 0.0f))
	{
		if (!(x87_float(decay) > 1.0))
			decay_2 = x87_float(decay);
		else
			decay_2 = 1.0;
	}
	else
		decay_2 = 0.0f;
	WeightedAverage_decay(weighted_average) = (float)decay_2;
	capacity_2 = capacity;
	WeightedAverage_duration(weighted_average) = duration;
	WeightedAverage_capacity(weighted_average) = capacity_2;
	t1 = x87_ftol(x87_round(x87_float(duration) * 33.0));
	length = t1;
	length_high = t1 >> 32;
	if (length != 0u)
	{
		if (capacity_2 < length)
			length = capacity_2;
	}
	else
		length = 1u;
	edi = 0u;
	WeightedAverage_length(weighted_average) = length;
	t2 = mode_2;
	average_mode = t2;
	WeightedAverage_newest(weighted_average) = 0u;
	WeightedAverage_count(weighted_average) = 0u;
	WeightedAverage_mean(weighted_average) = 0.0f;
	Vector3_x(WeightedAverage_mean_vector_VA(weighted_average)) = 0.0f;
	Vector3_y(WeightedAverage_mean_vector_VA(weighted_average)) = 0.0f;
	Vector3_z(WeightedAverage_mean_vector_VA(weighted_average)) = 0.0f;
	if (t2 == 0u)
	{
		g_edx = length_high;
		x86_call(crt_calloc, 0x00104E34u, 2, capacity_2, 4u);
		float_samples = g_eax;
		WeightedAverage_float_samples(weighted_average) = float_samples;
		WeightedAverage_vector_samples(weighted_average) = edi;
		return;
	}
	if (average_mode != 1u)
		return;
	WeightedAverage_float_samples(weighted_average) = edi;
	g_edx = length_high;
	x86_call(crt_calloc, 0x00104E21u, 2, capacity_2, 0xCu);
	vector_samples = g_eax;
	WeightedAverage_vector_samples(weighted_average) = vector_samples;
}

/* Frees a rolling average's sample buffer. */
void WeightedAverageFree(uint32_t passthrough, uint32_t average)
{
	uint32_t float_samples = 0, ignored = 0, ignored_2 = 0, vector_samples = 0, weighted_average = 0;

	weighted_average = average;
	float_samples = WeightedAverage_float_samples(weighted_average);
	if (float_samples != 0u)
	{
		g_edx = passthrough;
		x86_call(crt_free, 0x00104E62u, 1, float_samples);
		passthrough = g_edx;
	}
	vector_samples = WeightedAverage_vector_samples(weighted_average);
	if (vector_samples == 0u)
		return;
	g_edx = passthrough;
	x86_call(crt_free, 0x00000000u, 1, vector_samples);
	ignored = g_eax;
	ignored_2 = g_ecx;
	passthrough = g_edx;
}

/* Adds a sample to a rolling average's ring, over the oldest once the ring holds its length. */
void WeightedAveragePush(uint32_t average, uint32_t sample)
{
	uint32_t average_mode = 0, count = 0, length = 0, newest = 0, sample_2 = 0, weighted_average = 0;
	uint32_t t1 = 0;

	weighted_average = average;
	count = WeightedAverage_count(weighted_average);
	length = WeightedAverage_length(weighted_average);
	if (length <= count)
	{
		newest = WeightedAverage_newest(weighted_average) + 1u;
		WeightedAverage_newest(weighted_average) = newest;
		if (newest == length)
			WeightedAverage_newest(weighted_average) = 0u;
	}
	else
	{
		WeightedAverage_newest(weighted_average) = count;
		WeightedAverage_count(weighted_average) = count + 1u;
	}
	t1 = WeightedAverage_mode(weighted_average);
	average_mode = t1;
	if (t1 == 0u)
	{
		MEM32(WeightedAverage_float_samples(weighted_average) + WeightedAverage_newest(weighted_average) * 4u) = MEM32(sample);
		return;
	}
	if (average_mode != 1u)
		return;
	sample_2 = sample;
	MEM32(WeightedAverage_vector_samples(weighted_average) + WeightedAverage_newest(weighted_average) * 3u * 4u) = MEM32(sample_2);
	MEM32(WeightedAverage_vector_samples(weighted_average) + WeightedAverage_newest(weighted_average) * 3u * 4u + 4u) = MEM32(sample_2 + 4u);
	MEM32(WeightedAverage_vector_samples(weighted_average) + WeightedAverage_newest(weighted_average) * 3u * 4u + 8u) = MEM32(sample_2 + 8u);
}

/* Works out a float average's mean: the samples from the newest back, each weighing decay times the one
   after it, over the sum of the weights. */
void WeightedAverageComputeFloat(uint32_t average)
{
	uint32_t count = 0, float_samples = 0, last_index = 0, sample_count = 0, sample_index = 0, taken = 0, unrolled = 0, weighted_average = 0;
	uint32_t stack_8 = 0;
	float stack = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t5 = 0;
	double decay = 0, f0 = 0, f1 = 0, t4 = 0;

	weighted_average = average;
	count = WeightedAverage_count(weighted_average);
	decay = (double)WeightedAverage_decay(weighted_average);
	sample_count = WeightedAverage_length(weighted_average);
	stack_200000 = (float)decay;
	stack_8 = 0x3F800000u;
	if (count < sample_count)
		sample_count = count;
	sample_index = WeightedAverage_newest(weighted_average);
	stack = (float)decay;
	float_samples = WeightedAverage_float_samples(weighted_average);
	f0 = FLOAT_AT(float_samples + sample_index * 4u);
	last_index = sample_count - 1u;
	sample_index--;
	taken = 1u;
	if ((int32_t)last_index < 4)
		f1 = x87_float(0x3F800000u);
	else
	{
		unrolled = 4u;
		do
		{
			if ((int32_t)sample_index < 0)
				sample_index = last_index;
			t1 = sample_index - 1u;
			sample_index = t1;
			f0 = x87_round(f0 + x87_round(stack_200000 * FLOAT_AT(float_samples + sample_index * 4u + 4u)));
			stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) + stack_200000));
			stack_200000 = (float)x87_round((double)stack * stack_200000);
			if ((int32_t)t1 < 0)
				sample_index = last_index;
			t2 = sample_index - 1u;
			sample_index = t2;
			f0 = x87_round(f0 + x87_round(stack_200000 * FLOAT_AT(float_samples + sample_index * 4u + 4u)));
			stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) + stack_200000));
			stack_200000 = (float)x87_round((double)stack * stack_200000);
			if ((int32_t)t2 < 0)
				sample_index = last_index;
			t3 = sample_index - 1u;
			sample_index = t3;
			f0 = x87_round(f0 + x87_round(stack_200000 * FLOAT_AT(float_samples + sample_index * 4u + 4u)));
			stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) + stack_200000));
			stack_200000 = (float)x87_round((double)stack * stack_200000);
			if ((int32_t)t3 < 0)
				sample_index = last_index;
			unrolled += 4u;
			f1 = x87_round(stack_200000 * FLOAT_AT(float_samples + sample_index * 4u));
			sample_index--;
			taken += 4u;
			f0 = x87_round(f0 + f1);
			f1 = x87_round(x87_float(stack_8) + stack_200000);
			stack_8 = float_to_bits((float)f1);
			stack_200000 = (float)x87_round((double)stack * stack_200000);
		} while ((int32_t)unrolled < (int32_t)sample_count);
	}
	if ((int32_t)sample_count <= (int32_t)taken)
	{
		t4 = f1;
		WeightedAverage_mean(weighted_average) = (float)x87_round(f0 / t4);
		return;
	}
	sample_count -= taken;
	do
	{
		if ((int32_t)sample_index < 0)
			sample_index = last_index;
		sample_index--;
		t5 = sample_count;
		sample_count = t5 - 1u;
		f0 = x87_round(f0 + x87_round(stack_200000 * FLOAT_AT(float_samples + sample_index * 4u + 4u)));
		f1 = x87_round(f1 + stack_200000);
		stack_200000 = (float)x87_round((double)stack * stack_200000);
	} while (t5 != 1u);
	t4 = f1;
	WeightedAverage_mean(weighted_average) = (float)x87_round(f0 / t4);
}

typedef volatile struct
{
	uint32_t at_0[3];
} WeightedAverageComputeVector_Locals;

/* Works out a vector average's mean: the samples from the newest back, each weighing decay times the one
   after it, over the sum of the weights. */
void WeightedAverageComputeVector(uint32_t weighted_average)
{
	WeightedAverageComputeVector_Locals *local = NULL;
	uint32_t count = 0, frame = 0, mean_vector = 0, newest = 0, newest_ptr = 0, sample_count = 0, sample_index = 0, sample_ptr = 0, samples_left = 0, sum_in = 0, sum_out = 0, sum_ptr = 0, weighted_average_2 = 0;
	uint32_t stack_18 = 0, stack_1C = 0, stack_20 = 0;
	float stack = 0, stack_24 = 0;
	uint32_t t4 = 0;
	double decay = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (WeightedAverageComputeVector_Locals *)XBOX_PTR(frame);
	weighted_average_2 = weighted_average;
	count = WeightedAverage_count(weighted_average_2);
	decay = (double)WeightedAverage_decay(weighted_average_2);
	stack_24 = (float)decay;
	sample_count = WeightedAverage_length(weighted_average_2);
	stack_20 = 0x3F800000u;
	if (count < sample_count)
		sample_count = count;
	stack = (float)decay;
	newest = WeightedAverage_newest(weighted_average_2);
	newest_ptr = WeightedAverage_vector_samples(weighted_average_2) + newest * 3u * 4u;
	local->at_0[0] = MEM32(newest_ptr);
	local->at_0[1] = MEM32(newest_ptr + 4u);
	local->at_0[2] = MEM32(newest_ptr + 8u);
	sample_index = newest - 1u;
	if ((int32_t)sample_count > 1)
	{
		stack_18 = frame;
		stack_1C = frame;
		samples_left = sample_count - 1u;
		do
		{
			if ((int32_t)sample_index < 0)
				sample_index = sample_count - 1u;
			sample_ptr = WeightedAverage_vector_samples(weighted_average_2) + sample_index * 3u * 4u;
			sum_in = stack_18;
			sum_out = stack_1C;
			t1 = x87_round(FLOAT_AT(sample_ptr + 8u) * stack_24);
			t2 = x87_round(x87_round(FLOAT_AT(sample_ptr) * stack_24) + FLOAT_AT(sum_in));
			t3 = x87_round(x87_round(FLOAT_AT(sample_ptr + 4u) * stack_24) + FLOAT_AT(sum_in + 4u));
			Vector3_z(sum_out) = (float)x87_round(t1 + FLOAT_AT(sum_in + 8u));
			Vector3_x(sum_out) = (float)t2;
			Vector3_y(sum_out) = (float)t3;
			sample_index--;
			t4 = samples_left;
			samples_left = t4 - 1u;
			stack_20 = float_to_bits((float)x87_round(x87_float(stack_20) + stack_24));
			stack_24 = (float)x87_round((double)stack * stack_24);
		} while (t4 != 1u);
	}
	stack = (float)x87_round(1.0 / x87_float(stack_20));
	sum_ptr = frame;
	mean_vector = weighted_average_2 + 0x20u;
	y = x87_round(FLOAT_AT(sum_ptr + 4u) * stack);
	t5 = x87_round(FLOAT_AT(sum_ptr + 8u) * stack);
	Vector3_x(mean_vector) = (float)x87_round(FLOAT_AT(sum_ptr) * stack);
	Vector3_y(mean_vector) = (float)y;
	Vector3_z(mean_vector) = (float)t5;
	g_esp = g_esp + 0xCu;
}

/* Writes out the weighted mean of a rolling average's samples, a float (mode 0) or a vector (mode 1):
   the newest weighs 1 and each older one decay times the one after it. */
void WeightedAverageGet(uint32_t average, uint32_t out)
{
	uint32_t average_mode = 0, out_2 = 0, weighted_average = 0;
	uint32_t t1 = 0;

	weighted_average = average;
	t1 = WeightedAverage_mode(weighted_average);
	average_mode = t1;
	if (t1 == 0u)
	{
		WeightedAverageComputeFloat(weighted_average);
		MEMF(out) = WeightedAverage_mean(weighted_average);
		return;
	}
	if (average_mode != 1u)
		return;
	WeightedAverageComputeVector(weighted_average);
	out_2 = out;
	MEMF(out_2) = Vector3_x(WeightedAverage_mean_vector_VA(weighted_average));
	MEMF(out_2 + 4u) = Vector3_y(WeightedAverage_mean_vector_VA(weighted_average));
	MEMF(out_2 + 8u) = Vector3_z(WeightedAverage_mean_vector_VA(weighted_average));
}

void SteeringFamilyRegister_entry(void)
{
	g_eax = SteeringFamilyRegister();
	g_esp += 4u;
}

void SteeringDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SteeringDestroy(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SteeringFinish_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SteeringFinish(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SteeringClearEntitySlot_entry(void)
{
	SteeringClearEntitySlot(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectPointAtOffset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectPointAtOffset(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MoveToPointSteeringClearForces_entry(void)
{
	MoveToPointSteeringClearForces(g_eax);
	g_esp += 4u;
}

void PointIsOutsideLevelBounds_entry(void)
{
	g_eax = PointIsOutsideLevelBounds(g_ecx, ARG32(0));
	g_esp += 4u;
}

void MoveToPointSteeringReplace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MoveToPointSteeringReplace(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MoveToPointSteeringGetArrivalRadius_entry(void)
{
	x87_push(MoveToPointSteeringGetArrivalRadius(ARG32(0)));
	g_esp += 4u;
}

void MoveToPointSteeringSetFlags_entry(void)
{
	MoveToPointSteeringSetFlags(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MoveToPointSteeringSetControls_entry(void)
{
	MoveToPointSteeringSetControls(g_eax, g_ecx, ARG32(0));
	g_esp += 4u;
}

void MoveToPointSteeringCheckArrived_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MoveToPointSteeringCheckArrived(g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MoveToPointSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MoveToPointSteeringUpdate(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MoveToPointSteeringInit_entry(void)
{
	MoveToPointSteeringInit(g_ebx, g_esi, g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MoveToPointSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MoveToPointSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MoveToPointSteering_Register_entry(void)
{
	MoveToPointSteering_Register(ARG32(0));
	g_esp += 4u;
}

void StrafeAttackSteeringRandomizePattern_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StrafeAttackSteeringRandomizePattern(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteeringAdvanceStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StrafeAttackSteeringAdvanceStep(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteeringUpdateStrafeLeft_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrafeAttackSteeringUpdateStrafeLeft(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteeringUpdateTurnPositive_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrafeAttackSteeringUpdateTurnPositive(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteeringUpdateHold_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrafeAttackSteeringUpdateHold(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteeringInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StrafeAttackSteeringInit(g_eax, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrafeAttackSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteering_Register_entry(void)
{
	StrafeAttackSteering_Register(ARG32(0));
	g_esp += 4u;
}

void StrafeAttackSteeringCreateOrUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrafeAttackSteeringCreateOrUpdate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LookAroundSteeringRandomizePattern_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LookAroundSteeringRandomizePattern(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LookAroundSteeringAdvanceStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LookAroundSteeringAdvanceStep(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LookAroundSteeringUpdateTurnNegative_entry(void)
{
	g_eax = LookAroundSteeringUpdateTurnNegative(ARG32(1));
	g_esp += 4u;
}

void LookAroundSteeringUpdateTurnPositive_entry(void)
{
	g_eax = LookAroundSteeringUpdateTurnPositive(ARG32(1));
	g_esp += 4u;
}

void LookAroundSteeringUpdateHold_entry(void)
{
	g_eax = LookAroundSteeringUpdateHold(ARG32(1));
	g_esp += 4u;
}

void LookAroundSteeringInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LookAroundSteeringInit(g_ebx, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LookAroundSteeringCheckSides_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LookAroundSteeringCheckSides(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LookAroundSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LookAroundSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LookAroundSteering_Register_entry(void)
{
	LookAroundSteering_Register(ARG32(0));
	g_esp += 4u;
}

void HoldInputSteeringUpdate_entry(void)
{
	g_eax = HoldInputSteeringUpdate(g_esi, g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void HoldInputSteeringInit_entry(void)
{
	g_eax = HoldInputSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void HoldInputSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HoldInputSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HoldInputSteering_Register_entry(void)
{
	HoldInputSteering_Register(ARG32(0));
	g_esp += 4u;
}

void TurnToTargetSteeringReplace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToTargetSteeringReplace(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToTargetSteeringSetAimTarget_entry(void)
{
	g_eax = TurnToTargetSteeringSetAimTarget(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void TurnToTargetSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToTargetSteeringUpdate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToTargetSteeringInit_entry(void)
{
	TurnToTargetSteeringInit(g_eax, g_ebx, g_edi);
	g_esp += 4u;
}

void TurnToTargetSteering_StateMachine_entry(void)
{
	g_eax = TurnToTargetSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TurnToTargetSteering_Register_entry(void)
{
	TurnToTargetSteering_Register(ARG32(0));
	g_esp += 4u;
}

void FollowAtOffsetSteeringReplace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowAtOffsetSteeringReplace(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowAtOffsetSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowAtOffsetSteeringUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowAtOffsetSteeringInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowAtOffsetSteeringInit(g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowAtOffsetSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowAtOffsetSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowAtOffsetSteering_Register_entry(void)
{
	FollowAtOffsetSteering_Register(ARG32(0));
	g_esp += 4u;
}

void MaintainDistSteeringInit_entry(void)
{
	MaintainDistSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void MaintainDistSteeringSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MaintainDistSteeringSet(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MaintainDistSteeringCheckArrived_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MaintainDistSteeringCheckArrived(g_edx, ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MaintainDistSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MaintainDistSteeringUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MaintainDistSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MaintainDistSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MaintainDistSteering_Register_entry(void)
{
	MaintainDistSteering_Register(ARG32(0));
	g_esp += 4u;
}

void FollowPathSteeringDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowPathSteeringDestroy(g_esi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteeringReplace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowPathSteeringReplace(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteeringInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowPathSteeringInit(g_eax, g_ecx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowPathSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteering_Register_entry(void)
{
	FollowPathSteering_Register(ARG32(0));
	g_esp += 4u;
}

void LandingSteeringReplace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LandingSteeringReplace(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LandingSteeringCheckTargetReached_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LandingSteeringCheckTargetReached(g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LandingSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LandingSteeringUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LandingSteeringInit_entry(void)
{
	LandingSteeringInit(g_esi, g_edi, ARG32(0));
	g_esp += 4u;
}

void LandingSteering_StateMachine_entry(void)
{
	g_eax = LandingSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void LandingSteering_Register_entry(void)
{
	LandingSteering_Register(ARG32(0));
	g_esp += 4u;
}

void AttachToObjectSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AttachToObjectSteeringUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AttachToObjectSteeringInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AttachToObjectSteeringInit(g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AttachToObjectSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AttachToObjectSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AttachToObjectSteering_Register_entry(void)
{
	AttachToObjectSteering_Register(ARG32(0));
	g_esp += 4u;
}

void FollowWithinRangeSteeringInit_entry(void)
{
	FollowWithinRangeSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void FollowWithinRangeSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowWithinRangeSteeringUpdate(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowWithinRangeSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowWithinRangeSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowWithinRangeSteering_Register_entry(void)
{
	FollowWithinRangeSteering_Register(ARG32(0));
	g_esp += 4u;
}

void StayAtOffsetSteeringInit_entry(void)
{
	StayAtOffsetSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void StayAtOffsetSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	StayAtOffsetSteeringUpdate(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StayAtOffsetSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StayAtOffsetSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StayAtOffsetSteering_Register_entry(void)
{
	StayAtOffsetSteering_Register(ARG32(0));
	g_esp += 4u;
}

void FaceObjectSteeringInit_entry(void)
{
	FaceObjectSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void SteeringFaceTarget_entry(void)
{
	g_eax = SteeringFaceTarget(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FaceObjectSteeringUpdate_entry(void)
{
	g_eax = FaceObjectSteeringUpdate(ARG32(1));
	g_esp += 4u;
}

void FaceObjectSteering_StateMachine_entry(void)
{
	g_eax = FaceObjectSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void FaceObjectSteering_Register_entry(void)
{
	FaceObjectSteering_Register(ARG32(0));
	g_esp += 4u;
}

void TurnToHeadingSteeringInit_entry(void)
{
	TurnToHeadingSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void TurnToHeadingSteeringUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToHeadingSteeringUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToHeadingSteering_StateMachine_entry(void)
{
	g_eax = TurnToHeadingSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TurnToHeadingSteering_Register_entry(void)
{
	TurnToHeadingSteering_Register(ARG32(0));
	g_esp += 4u;
}

void TurnToPointSteeringApplyStrafe_entry(void)
{
	g_eax = TurnToPointSteeringApplyStrafe(g_eax, ARG32(0));
	g_esp += 4u;
}

void TurnToPointSteeringRollStrafe_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToPointSteeringRollStrafe(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToPointSteeringCheckArrived_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToPointSteeringCheckArrived(g_eax, g_ecx, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToPointSteeringInit_entry(void)
{
	TurnToPointSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void TurnToPointSteeringUpdateTurn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToPointSteeringUpdateTurn(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToPointSteeringUpdatePullAway_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToPointSteeringUpdatePullAway(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToPointSteeringUpdateHold_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurnToPointSteeringUpdateHold(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurnToPointSteeringActivate_entry(void)
{
	TurnToPointSteeringActivate(g_edi, ARG32(0));
	g_esp += 4u;
}

void TurnToPointSteering_StateMachine_entry(void)
{
	g_eax = TurnToPointSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TurnToPointSteering_Register_entry(void)
{
	TurnToPointSteering_Register(ARG32(0));
	g_esp += 4u;
}

void LevelBoundsSteeringApplyStrafe_entry(void)
{
	LevelBoundsSteeringApplyStrafe(ARG32(0));
	g_esp += 4u;
}

void LevelBoundsSteeringRollStrafe_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LevelBoundsSteeringRollStrafe(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelBoundsSteeringInit_entry(void)
{
	LevelBoundsSteeringInit(g_ebx, g_esi, g_edi);
	g_esp += 4u;
}

void LevelBoundsSteeringCheckArrived_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelBoundsSteeringCheckArrived(g_edx, g_esi, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelBoundsSteeringUpdateTurn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelBoundsSteeringUpdateTurn(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelBoundsSteeringUpdateTurnInPlace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelBoundsSteeringUpdateTurnInPlace(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelBoundsSteeringUpdateDrive_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelBoundsSteeringUpdateDrive(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelBoundsSteeringActivate_entry(void)
{
	LevelBoundsSteeringActivate(g_edi, ARG32(0));
	g_esp += 4u;
}

void LevelBoundsSteering_StateMachine_entry(void)
{
	g_eax = LevelBoundsSteering_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void LevelBoundsSteering_StateMachineTail_entry(void)
{
	g_eax = LevelBoundsSteering_StateMachineTail(g_ecx, g_ebx, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_esp += 4u;
}

void LevelBoundsSteering_Register_entry(void)
{
	g_eax = LevelBoundsSteering_Register(ARG32(0));
	g_esp += 4u;
}

void LevelBoundsSteeringSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelBoundsSteeringSet(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeightedAverageInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WeightedAverageInit(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeightedAverageFree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WeightedAverageFree(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeightedAveragePush_entry(void)
{
	WeightedAveragePush(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void WeightedAverageComputeFloat_entry(void)
{
	WeightedAverageComputeFloat(ARG32(0));
	g_esp += 4u;
}

void WeightedAverageComputeVector_entry(void)
{
	WeightedAverageComputeVector(g_eax);
	g_esp += 4u;
}

void WeightedAverageGet_entry(void)
{
	WeightedAverageGet(ARG32(0), ARG32(1));
	g_esp += 4u;
}
