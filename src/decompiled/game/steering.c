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
	uint32_t definition = 0, eax = 0, family = 0, ignored = 0;

	x86_rep_stos32(SteeringFamily_VA, 0u, 0x86u);
	family = SteeringFamily_VA;
	GameObjectFamily_name(SteeringFamily_VA) = SteeringFamilyName_VA;
	GameObjectFamily_startup(SteeringFamily_VA) = 0u;
	GameObjectFamily_shutdown(SteeringFamily_VA) = 0u;
	GameObjectFamily_version(SteeringFamily_VA) = 0u;
	GameObjectFamily_type_count(SteeringFamily_VA) = 0x11u;
	LevelBoundsSteering_Register(family);
	family = SteeringFamily_VA;
	TurnToPointSteering_Register(family);
	family = SteeringFamily_VA;
	TurnToHeadingSteering_Register(family);
	family = SteeringFamily_VA;
	FaceObjectSteering_Register(family);
	family = SteeringFamily_VA;
	StayAtOffsetSteering_Register(family);
	family = SteeringFamily_VA;
	StrafeAttackSteering_Register(family);
	family = SteeringFamily_VA;
	LookAroundSteering_Register(family);
	family = SteeringFamily_VA;
	HoldInputSteering_Register(family);
	family = SteeringFamily_VA;
	MaintainDistSteering_Register(family);
	family = SteeringFamily_VA;
	FollowWithinRangeSteering_Register(family);
	family = SteeringFamily_VA;
	MoveToPointSteering_Register(family);
	family = SteeringFamily_VA;
	TurnToTargetSteering_Register(family);
	family = SteeringFamily_VA;
	FollowAtOffsetSteering_Register(family);
	family = SteeringFamily_VA;
	FollowPathSteering_Register(family);
	family = SteeringFamily_VA;
	AttachToObjectSteering_Register(family);
	family = SteeringFamily_VA;
	LandingSteering_Register(family);
	definition = SteeringFamily_VA;
	family = 0xAu;
	GameObjectRegisterFamily(family, definition, &eax, &ignored);
	return eax;
}

/* Stops an entity: destroys its turn_steering when destroy_turn is set and its move_steering when
   destroy_move is, and zeroes its controls. */
uint32_t SteeringDestroy(uint32_t entity_handle, uint32_t destroy_turn, uint32_t destroy_move)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, steering_handle = 0;
	uint32_t saved_destroy_move = 0, saved_destroy_turn = 0;

	saved_destroy_turn = destroy_turn;
	saved_destroy_move = destroy_move;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		entity_handle = entity_handle_2;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	eax = saved_destroy_turn;
	edi = 0u;
	if (eax != 0u)
	{
		eax = Entity_turn_steering(entity_2);
		if (eax != edi)
		{
			steering_handle = eax;
			GameObjectDestroy(steering_handle, &eax, &ignored, &ignored_2);
			Entity_turn_steering(entity_2) = edi;
		}
	}
	if (saved_destroy_move != edi)
	{
		eax = Entity_move_steering(entity_2);
		if (eax != edi)
		{
			steering_handle = eax;
			GameObjectDestroy(steering_handle, &eax, &ignored, &ignored_2);
			Entity_move_steering(entity_2) = edi;
		}
	}
	Entity_control_boost_BITS(entity_2) = edi;
	Entity_control_forward_BITS(entity_2) = edi;
	Entity_control_sideways_BITS(entity_2) = edi;
	Entity_control_jetpack_BITS(entity_2) = edi;
	Entity_turn_BITS(entity_2) = edi;
	Entity_control_pitch_BITS(entity_2) = edi;
	Entity_control_roll_BITS(entity_2) = edi;
	return eax;
}

/* Reports that a steering is done: sends message 0xF005 (kind: 0 a move, 1 a turn; and 1 when it got
   there, 0 when it gave up) to its redirect, or without one to its entity, destroying the steering first
   when asked. */
void SteeringFinish(uint32_t steering_handle, uint32_t object, uint32_t kind, uint32_t arg3, uint32_t destroy, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, object_2 = 0, receiver = 0, sender = 0, steering_handle_2 = 0;

	object_2 = object;
	eax = MEM32(object_2 + 4u);
	esi = eax;
	g_esp = g_esp - 8u;
	if (eax == 0u)
		esi = MEM32(object_2);
	*p_ecx = kind;
	steering_handle_2 = steering_handle;
	MEM32(g_esp + 4u) = arg3;
	MEM32(g_esp) = *p_ecx;
	if (destroy != 0u)
	{
		handle = steering_handle_2;
		GameObjectDestroy(handle, &ignored, p_ecx, &ignored_2);
	}
	data_size = 8u;
	data = g_esp;
	receiver = esi;
	sender = steering_handle_2;
	message_id = 0xF005u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, p_ecx, &ignored_2, &esi);
	g_esp = g_esp + 8u;
	*p_eax = eax;
}

/* As a steering ends: clears its entity's move_steering (turn 0) or turn_steering (turn 1); a redirected
   steering only drops its redirect and leaves the entity's handle alone. */
void SteeringClearEntitySlot(uint32_t object, uint32_t slot)
{
	uint32_t entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, steering = 0;
	uint32_t saved_slot = 0;

	saved_slot = slot;
	steering = object;
	if (Steering_redirect(steering) != 0u)
	{
		Steering_redirect(steering) = 0u;
		return;
	}
	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
		MEM32(entity + saved_slot * 4u + 0xA0u) = 0u;
}

/* The point at an offset from an object: in its own axes when the first argument is set
   (vcTransformPoint), else in the world's; when the second is set the object's position is first pulled
   inside the level's box (LevelGetBounds) less a margin. FollowAtOffsetSteering and the path moves
   (FollowPathSteeringMoveToPoint, FollowPathSteeringRetargetPoint) use it. */
void ObjectPointAtOffset(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t *p_ebx, uint32_t *p_esi)
{
	uint32_t ebx = *p_ebx;
	uint32_t esi = *p_esi;
	uint32_t bounds_inset_a = 0, bounds_inset_b = 0, bounds_out = 0, eax = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, handle = 0, level_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 0x54u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x68u);
	ecx = MEM32(esi_2 + 0xCu);
	edx = MEM32(esi_2 + 0x10u);
	MEM32(g_esp + 0x2Cu) = MEM32(esi_2 + 8u);
	eax = MEM32(g_esp + 0x64u);
	MEM32(g_esp + 0x30u) = ecx;
	MEM32(g_esp + 0x34u) = edx;
	if (eax != 0u)
	{
		ecx = LevelInPlay;
		eax = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		level_handle = MEM32(g_esp);
		bounds_out = MEM32(g_esp + 4u);
		LevelGetBounds(level_handle, bounds_out);
		ecx = LevelInPlay;
		edx = g_esp + 0x70u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = g_esp + 0x70u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		handle = MEM32(g_esp);
		bounds_inset_a = MEM32(g_esp + 4u);
		bounds_inset_b = MEM32(g_esp + 8u);
		vcObjectCacheResolveFields(handle, bounds_inset_a, bounds_inset_b);
		edx = g_esp + 0x58u;
		eax = g_esp + 0x64u;
		ecx = g_esp + 0x28u;
		g_esp = g_esp + 0x14u;
		MEM32(g_esp + 0xCu) = edx;
		MEM32(g_esp + 0x10u) = eax;
		MEM32(g_esp + 8u) = ecx;
		ebx_2 = MEM32(g_esp + 0x10u);
		ecx = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 8u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		MEM32(g_esp + 0x10u) = 0x3F000000u;
		MEM32(g_esp + 8u) = g_esp + 0x14u;
		MEM32(g_esp + 0xCu) = g_esp + 0x14u;
		ebx_2 = MEM32(g_esp + 8u);
		eax = MEM32(g_esp + 0xCu);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x10u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x10u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x10u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		MEM32(g_esp + 0xCu) = g_esp + 0x14u;
		MEM32(g_esp + 8u) = g_esp + 0x44u;
		MEM32(g_esp + 0x10u) = g_esp + 0x38u;
		ebx_2 = MEM32(g_esp + 8u);
		ecx = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 0x10u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		f0 = x87_round(FLOAT_AT(g_esp + 0x64u) + FLOAT_AT(g_esp + 0x68u));
		f1 = x87_round(FLOAT_AT(g_esp + 0x14u) - f0);
		MEM32(g_esp + 0xCu) = g_esp + 0x38u;
		MEM32(g_esp + 8u) = g_esp + 0x2Cu;
		MEM32(g_esp + 0x10u) = g_esp + 0x20u;
		MEMF(g_esp + 0x14u) = (float)f1;
		MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(g_esp + 0x18u) - f0);
		MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x1Cu) - f0);
		ebx_2 = MEM32(g_esp + 8u);
		ecx = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 0x10u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		f0 = -FLOAT_AT(g_esp + 0x14u);
		if (!(FLOAT_AT(g_esp + 0x20u) < f0))
		{
			if (FLOAT_AT(g_esp + 0x20u) > FLOAT_AT(g_esp + 0x14u))
				MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x14u);
		}
		else
			MEMF(g_esp + 0x20u) = (float)f0;
		f0 = -FLOAT_AT(g_esp + 0x18u);
		if (!(FLOAT_AT(g_esp + 0x24u) < f0))
		{
			if (FLOAT_AT(g_esp + 0x24u) > FLOAT_AT(g_esp + 0x18u))
				MEM32(g_esp + 0x24u) = MEM32(g_esp + 0x18u);
		}
		else
			MEMF(g_esp + 0x24u) = (float)f0;
		f0 = -FLOAT_AT(g_esp + 0x1Cu);
		if (!(FLOAT_AT(g_esp + 0x28u) < f0))
		{
			if (FLOAT_AT(g_esp + 0x28u) > FLOAT_AT(g_esp + 0x1Cu))
				MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x1Cu);
		}
		else
			MEMF(g_esp + 0x28u) = (float)f0;
		MEM32(g_esp + 0xCu) = g_esp + 0x20u;
		MEM32(g_esp + 8u) = g_esp + 0x38u;
		MEM32(g_esp + 0x10u) = g_esp + 0x2Cu;
		ebx_2 = MEM32(g_esp + 8u);
		ecx = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 0x10u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t5 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
	}
	ecx = g_esp + 0x2Cu;
	if (MEM32(g_esp + 0x60u) == 0u)
	{
		MEM32(g_esp + 0x60u) = ecx;
		ebx_2 = MEM32(g_esp + 0x60u);
		ecx = MEM32(g_esp + 0x6Cu);
		eax = MEM32(g_esp + 0x70u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t6 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t6;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x54u;
		g_esp = g_esp + 0x18u;
		*p_ebx = ebx_2;
		*p_esi = esi_2;
		return;
	}
	edx = MEM32(g_esp + 0x6Cu);
	eax = MEM32(g_esp + 0x70u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x30u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	x86_call(vcTransformPoint_entry, 0x000AC938u, 0);
	g_esp = g_esp + 0x10u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x54u;
	g_esp = g_esp + 0x18u;
	*p_ebx = ebx_2;
	*p_esi = esi_2;
}

/* Clears a MoveToPointSteering's four force records (each: in use, weight, force, the function that
   works it out and its argument). */
void MoveToPointSteeringClearForces(uint32_t steering_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, move_to_point_steering_handle = 0;
	uint32_t t1 = 0;

	if (steering_handle != GameObjectLastHandle)
	{
		move_to_point_steering_handle = steering_handle;
		GameObjectFromHandle(move_to_point_steering_handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = 0u;
	if (eax == 0u)
		return;
	edx = 4u;
	eax += 0xCu;
	do
	{
		MEM32(eax - 4u) = ecx;
		MEM32(eax) = ecx;
		MEM32(eax + 4u) = ecx;
		MEM32(eax + 8u) = ecx;
		MEM32(eax + 0xCu) = ecx;
		MEM32(eax + 0x10u) = ecx;
		MEM32(eax + 0x14u) = ecx;
		t1 = edx;
		edx = t1 - 1u;
		eax += 0x1Cu;
	} while (t1 != 1u);
}

/* Whether a point is outside the level's box (LevelBoundsMin, LevelBoundsMax) drawn in by margin. */
uint32_t PointIsOutsideLevelBounds(uint32_t position, uint32_t margin)
{
	uint32_t eax = 0;

	if (x87_round((double)LevelBoundsMin(0) + x87_float(margin)) > (double)Vector3_x(position) || x87_round((double)LevelBoundsMax(0) - x87_float(margin)) < (double)Vector3_x(position) || x87_round((double)LevelBoundsMin(1) + x87_float(margin)) > (double)Vector3_y(position) || x87_round((double)LevelBoundsMax(1) - x87_float(margin)) < (double)Vector3_y(position) || x87_round((double)LevelBoundsMin(2) + x87_float(margin)) > (double)Vector3_z(position) || x87_round((double)LevelBoundsMax(2) - x87_float(margin)) < (double)Vector3_z(position))
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Destroys the steering of the first handle and makes a new MoveToPointSteering from the data of the
   second argument, when the entity that data names still exists; hands back the new handle. */
uint32_t MoveToPointSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move_to_point_steering_start = 0, move_to_point_steering_start_2 = 0, start_data_size = 0, type = 0;
	uint32_t saved_steering_handle = 0;

	saved_steering_handle = steering_handle;
	move_to_point_steering_start = data;
	entity_handle = Steering_entity_handle(move_to_point_steering_start);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	handle = saved_steering_handle;
	GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	start_data_size = 0x44u;
	move_to_point_steering_start_2 = move_to_point_steering_start;
	type = 0xAu;
	family = 0xAu;
	GameObjectCreate(family, type, move_to_point_steering_start_2, start_data_size, &eax, &ignored, &ignored_2);
	return eax;
}

/* The arrival radius of the MoveToPointSteering of a handle, 0 when it is gone. */
double MoveToPointSteeringGetArrivalRadius(uint32_t steering_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, steering_handle_2 = 0;
	double f0 = 0;

	steering_handle_2 = steering_handle;
	if (steering_handle_2 != GameObjectLastHandle)
	{
		handle = steering_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	f0 = FLOAT_AT(eax + 0x94u);
	return f0;
}

/* Sets the flags (+0x78) of the MoveToPointSteering a handle names: FollowPathSteeringRetargetPoint
   gives the one FollowPathSteering made for its next node the flag word of the path steering, after
   setting its destination (MoveToPointSteeringSetDestination, +0x7C) and its vector
   (MoveToPointSteeringSetPassDirection, +0x9C). */
void MoveToPointSteeringSetFlags(uint32_t steering_handle, uint32_t flags)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, steering_handle_2 = 0;
	uint32_t saved_flags = 0;

	saved_flags = flags;
	steering_handle_2 = steering_handle;
	if (steering_handle_2 != GameObjectLastHandle)
	{
		handle = steering_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
		MEM32(eax + 0x78u) = saved_flags;
}

/* Sets an entity's controls (+0x20 forward, +0x24 sideways, +0x28 jetpack) from where the move-to-point
   steering wants to go, each clamped to -1..1. */
void MoveToPointSteeringSetControls(uint32_t eax, uint32_t ecx, uint32_t arg0)
{
	uint32_t eax_2 = 0, ebx = 0, ecx_2 = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_38 = 0, saved_arg0 = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x24u;
	saved_arg0 = arg0;
	esi = ecx;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	eax_2 = MEM32(eax_2);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edx = eax_2;
	}
	else
		edx = GameObjectLastObject;
	if (edx == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	ecx_2 = MEM32(esi + 0x14u);
	MEM32(g_esp + 0x18u) = MEM32(esi + 8u);
	eax_2 = MEM32(esi + 0x20u);
	MEM32(g_esp + 0x1Cu) = ecx_2;
	ecx_2 = MEM32(esi);
	MEM32(g_esp + 0x20u) = eax_2;
	eax_2 = MEM32(esi + 0xCu);
	MEM32(g_esp + 0xCu) = ecx_2;
	ecx_2 = MEM32(esi + 0x18u);
	MEM32(g_esp + 0x10u) = eax_2;
	eax_2 = MEM32(esi + 4u);
	MEM32(g_esp + 0x14u) = ecx_2;
	ecx_2 = MEM32(esi + 0x10u);
	MEM32(g_esp) = eax_2;
	eax_2 = MEM32(esi + 0x1Cu);
	MEM32(g_esp + 4u) = ecx_2;
	MEM32(g_esp + 8u) = eax_2;
	eax_2 = edx + 0x14u;
	stack_30 = eax_2;
	stack_34 = g_esp + 0x18u;
	ebx = stack_34;
	ecx_2 = stack_30;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_38 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	stack_30 = eax_2;
	stack_34 = g_esp + 0xCu;
	ebx = stack_34;
	ecx_2 = stack_30;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_2C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	stack_30 = eax_2;
	stack_34 = g_esp;
	ebx = stack_34;
	ecx_2 = stack_30;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	stack_30 = g_esp + 0x18u;
	ebx = stack_30;
	ecx_2 = saved_arg0;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_34 = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	f0 = x87_round(x87_float(stack_34) + x87_float(stack_38));
	stack_34 = g_esp + 0xCu;
	stack_30 = float_to_bits((float)f0);
	ebx = stack_34;
	ecx_2 = saved_arg0;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_38 = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	f0 = x87_round(x87_float(stack_38) + x87_float(stack_2C));
	stack_2C = g_esp;
	stack_38 = float_to_bits((float)f0);
	ebx = stack_2C;
	ecx_2 = saved_arg0;
	t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_34 = float_to_bits((float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	ecx_2 = MEM32(edx);
	stack_34 = float_to_bits((float)x87_round(x87_float(stack_34) + x87_float(stack)));
	if (!(x87_float(stack_30) >= 0.0f))
		esi = MEM32(ecx_2 + 0x6Cu);
	else
		esi = MEM32(ecx_2 + 0x68u);
	if (!(FLOAT_AT(esi) > 0.0f))
		f0 = 0.0f;
	else
		f0 = x87_round(x87_float(stack_30) / FLOAT_AT(esi));
	esi = MEM32(ecx_2 + 0x74u);
	if (!(FLOAT_AT(esi) > 0.0f))
		stack_38 = 0u;
	else
		stack_38 = float_to_bits((float)x87_round(x87_float(stack_38) / FLOAT_AT(esi)));
	ecx_2 = MEM32(ecx_2 + 0x70u);
	if (!(FLOAT_AT(ecx_2) > 0.0f))
		stack_34 = 0u;
	else
		stack_34 = float_to_bits((float)x87_round(x87_float(stack_34) / FLOAT_AT(ecx_2)));
	if (!(f0 < -1.0))
	{
		if (f0 > 1.0)
			f0 = 1.0;
	}
	else
		f0 = -1.0;
	MEMF(edx + 0x20u) = (float)f0;
	if (!(x87_float(stack_38) < -1.0))
	{
		if (!(x87_float(stack_38) > 1.0))
			f0 = x87_float(stack_38);
		else
			f0 = 1.0;
	}
	else
		f0 = -1.0;
	MEMF(edx + 0x24u) = (float)f0;
	if (x87_float(stack_34) < -1.0)
	{
		MEMF(edx + 0x28u) = (float)-1.0;
		g_esp = g_esp + 0x24u;
		return;
	}
	if (x87_float(stack_34) > 1.0)
	{
		MEMF(edx + 0x28u) = (float)1.0;
		g_esp = g_esp + 0x24u;
		return;
	}
	MEMF(edx + 0x28u) = (float)x87_float(stack_34);
	g_esp = g_esp + 0x24u;
}

/* Whether a MoveToPointSteering has arrived, reporting it once (SteeringFinish): within its arrival
   radius of the destination (height ignored for walkers) or, with flag 0x10, past it; with flag 2 only
   once the entity has all but stopped; with flag 1 once it is farther than the radius. */
uint32_t MoveToPointSteeringCheckArrived(uint32_t steering, uint32_t entity, uint32_t own_handle)
{
	uint16_t flags = 0, flags_2 = 0;
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, kind = 0, move_to_point_steering = 0, spec = 0, steering_handle = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_own_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x18u;
	saved_own_handle = own_handle;
	stack = steering + 0x7Cu;
	ebp = entity + 8u;
	stack_24 = ebp;
	stack_28 = g_esp;
	ebx = stack;
	ecx = stack_24;
	eax = stack_28;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	spec = Entity_spec(entity);
	if (MEM32(EntitySpec_walks(spec)) != 0u)
		MEM32(g_esp + 4u) = 0u;
	vector = g_esp;
	VectorNormalize(spec, vector, &ignored, &ebx, &ebp, &f0);
	stack_28 = float_to_bits((float)f0);
	flags = (uint16_t)MoveToPointSteering_flags(steering);
	if ((flags & 1u) == 0u)
	{
		edx = 0u;
		if ((flags & 0x10u) != 0u)
		{
			stack_24 = steering + 0x7Cu;
			stack_1C = ebp;
			stack = g_esp + 0xCu;
			ebx = stack_1C;
			ecx = stack_24;
			eax = stack;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			ebp = steering + 0x9Cu;
			stack_1C = ebp;
			stack = g_esp + 0xCu;
			ebx = stack;
			ecx = stack_1C;
			t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			stack_24 = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
			if (x87_float(stack_24) > 0.0f)
			{
				stack_1C = ebp;
				ebx = stack_1C;
				t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
				stack = float_to_bits((float)x87_round(sqrt(x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
				if (x87_float(stack_28) <= x87_float(stack))
					edx = 1u;
			}
		}
		if (!(x87_float(stack_28) < (double)MoveToPointSteering_speed(steering)) && MEM32(steering + 0xA8u) == 0u && edx == 0u)
		{
			MoveToPointSteering_arrival_sent(steering) = 0u;
			eax = 0u;
			g_esp = g_esp + 0x18u;
			return eax;
		}
		flags_2 = (uint16_t)MoveToPointSteering_flags(steering);
		if ((flags_2 & 2u) == 0u)
		{
			if (MoveToPointSteering_arrival_sent(steering) == 0u)
			{
				destroy = ~(uint32_t)(flags_2 >> 3) & 1u;
				arg3 = 1u;
				kind = 0u;
				move_to_point_steering = steering;
				steering_handle = saved_own_handle;
				MoveToPointSteering_arrival_sent(steering) = 1u;
				SteeringFinish(steering_handle, move_to_point_steering, kind, arg3, destroy, &ignored, &ignored_2);
			}
			eax = 1u;
			g_esp = g_esp + 0x18u;
			return eax;
		}
		eax = entity + 0x14u;
		stack_1C = eax;
		stack = eax;
		ebx = stack;
		ecx = stack_1C;
		t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_24 = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (!(x87_float(stack_24) < 4.0))
		{
			MoveToPointSteering_arrival_sent(steering) = 0u;
			eax = 0u;
			g_esp = g_esp + 0x18u;
			return eax;
		}
		ebx = 0u;
		Entity_control_forward_BITS(entity) = 0u;
		Entity_control_sideways_BITS(entity) = 0u;
		Entity_control_jetpack_BITS(entity) = 0u;
		if (MoveToPointSteering_arrival_sent(steering) == 0u)
		{
			destroy = ~(MoveToPointSteering_flags(steering) >> 3) & 1u;
			arg3 = 1u;
			kind = ebx;
			move_to_point_steering = steering;
			steering_handle = saved_own_handle;
			MoveToPointSteering_arrival_sent(steering) = 1u;
			SteeringFinish(steering_handle, move_to_point_steering, kind, arg3, destroy, &ignored, &ignored_2);
		}
		MEM32(steering + 0xA8u) = ebx;
		eax = 1u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	if (!(x87_float(stack_28) > (double)MoveToPointSteering_speed(steering)))
	{
		MoveToPointSteering_arrival_sent(steering) = 0u;
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	if (MoveToPointSteering_arrival_sent(steering) == 0u)
	{
		destroy = ~(uint32_t)(flags >> 3) & 1u;
		arg3 = 1u;
		kind = 0u;
		move_to_point_steering = steering;
		steering_handle = saved_own_handle;
		SteeringFinish(steering_handle, move_to_point_steering, kind, arg3, destroy, &ignored, &ignored_2);
	}
	eax = 1u;
	MoveToPointSteering_arrival_sent(steering) = 1u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* The MoveToPointSteering's update: until it has arrived, sets the entity's controls from its forces,
   forward limited to the steering's speed; gives up when the destination leaves the level's box or stays
   out of sight (flag 0x800); boosts (flag 0x40) while the destination runs ahead faster than 0.9 of top
   speed. */
uint32_t MoveToPointSteeringUpdate(uint32_t entry, uint32_t object, uint32_t time)
{
	bool L_0D47E1 = false;
	uint8_t flags = 0;
	uint32_t a = 0, a_2 = 0, arg0 = 0, arg3 = 0, average = 0, b = 0, b_2 = 0, destroy = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, margin = 0, move_to_point_steering = 0, move_to_point_steering_2 = 0, out = 0, out_2 = 0, own_handle = 0, position = 0, position_2 = 0, result = 0, sample = 0, steering_handle = 0, time_ms = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_38 = 0, saved_time = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x30u;
	stack_200000 = entry;
	stack_1FFFFC = object;
	saved_time = time;
	ebx = MEM32(stack_200000);
	move_to_point_steering = stack_1FFFFC;
	eax = Steering_entity_handle(move_to_point_steering);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	if (((MoveToPointSteering_flags(move_to_point_steering) >> 8) & 1u) != 0u)
	{
		position = g_esp;
		eax = ebx;
		MoveToPointSteeringBlendForces(eax, position);
		ecx = entity + 0x30u;
		arg0 = g_esp;
		eax = ebx;
		MoveToPointSteeringSetControls(eax, ecx, arg0);
		f0 = -FLOAT_AT(move_to_point_steering + 0x98u);
		if (!(f0 > (double)Entity_control_forward(entity)))
		{
			if (!((double)Entity_control_forward(entity) > FLOAT_AT(move_to_point_steering + 0x98u)))
				f0 = (double)Entity_control_forward(entity);
			else
				f0 = FLOAT_AT(move_to_point_steering + 0x98u);
		}
		Entity_control_forward(entity) = (float)f0;
	}
	else
	{
		own_handle = ebx;
		eax = MoveToPointSteeringCheckArrived(move_to_point_steering, entity, own_handle);
		if (eax == 0u)
		{
			position = g_esp;
			eax = ebx;
			MoveToPointSteeringBlendForces(eax, position);
			ecx = entity + 0x30u;
			arg0 = g_esp;
			eax = ebx;
			MoveToPointSteeringSetControls(eax, ecx, arg0);
			f0 = -FLOAT_AT(move_to_point_steering + 0x98u);
			if (!(f0 > (double)Entity_control_forward(entity)))
			{
				if (!((double)Entity_control_forward(entity) > FLOAT_AT(move_to_point_steering + 0x98u)))
					f0 = (double)Entity_control_forward(entity);
				else
					f0 = FLOAT_AT(move_to_point_steering + 0x98u);
			}
			Entity_control_forward(entity) = (float)f0;
		}
	}
	if ((MEM8(MoveToPointSteering_flags_VA(move_to_point_steering)) & 0x20u) != 0u)
	{
		ebp = move_to_point_steering + 0x7Cu;
		sample = ebp;
		average = move_to_point_steering + 0xB0u;
		WeightedAveragePush(average, sample);
		out_2 = ebp;
		average = move_to_point_steering + 0xB0u;
		WeightedAverageGet(average, out_2);
	}
	flags = (uint8_t)MoveToPointSteering_flags(move_to_point_steering);
	stack_200000 = 0x43C80000u;
	if ((int8_t)flags >= 0)
		stack_200000 = 0u;
	position_2 = move_to_point_steering + 0x7Cu;
	margin = stack_200000;
	eax = PointIsOutsideLevelBounds(position_2, margin);
	if (eax != 0u)
	{
		if ((flags & 8u) == 0u)
		{
			destroy = 1u;
			arg3 = 0u;
			kind = 0u;
			move_to_point_steering_2 = move_to_point_steering;
			steering_handle = ebx;
			SteeringFinish(steering_handle, move_to_point_steering_2, kind, arg3, destroy, &eax, &ignored);
			g_esp = g_esp + 0x30u;
			return eax;
		}
		destroy = 0u;
		arg3 = 0u;
		kind = 0u;
		move_to_point_steering_2 = move_to_point_steering;
		steering_handle = ebx;
		SteeringFinish(steering_handle, move_to_point_steering_2, kind, arg3, destroy, &ignored_3, &ignored);
	}
	L_0D47E1 = ((MoveToPointSteering_flags(move_to_point_steering) >> 8) & 8u) == 0u;
	if (!L_0D47E1)
	{
		ebp = saved_time;
		time_ms = ebp;
		eax = EntityLineOfSightCheck(move_to_point_steering, entity, time_ms);
		L_0D47E1 = eax == 0u;
		if (!L_0D47E1)
		{
			if ((MEM8(MoveToPointSteering_flags_VA(move_to_point_steering)) & 8u) == 0u)
			{
				destroy = 1u;
				arg3 = 0u;
				kind = 0u;
				move_to_point_steering_2 = move_to_point_steering;
				steering_handle = ebx;
				SteeringFinish(steering_handle, move_to_point_steering_2, kind, arg3, destroy, &eax, &ignored);
				g_esp = g_esp + 0x30u;
				return eax;
			}
			destroy = 0u;
			arg3 = 0u;
			kind = 0u;
			move_to_point_steering_2 = move_to_point_steering;
			steering_handle = ebx;
			MoveToPointSteering_los_next_time(move_to_point_steering) = MoveToPointSteering_los_interval(move_to_point_steering) + ebp;
			SteeringFinish(steering_handle, move_to_point_steering_2, kind, arg3, destroy, &ignored_3, &ignored);
		}
	}
	Entity_control_boost_BITS(entity) = 0u;
	if ((MEM8(MoveToPointSteering_flags_VA(move_to_point_steering)) & 0x40u) != 0u && (double)Entity_control_forward(entity) > 0.0f)
	{
		MEM32(g_esp + 0x18u) = Entity_orientation_BITS(entity)[2];
		MEM32(g_esp + 0x1Cu) = Entity_orientation_BITS(entity)[5];
		ebp = move_to_point_steering + 0x7Cu;
		MEM32(g_esp + 0x20u) = Entity_orientation_BITS(entity)[8];
		stack_1FFFFC = entity + 8u;
		stack_38 = ebp;
		stack_200000 = g_esp + 0x24u;
		ebx = stack_38;
		ecx = stack_1FFFFC;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		vector_2 = g_esp + 0x24u;
		result = g_esp + 0xCu;
		Vector3NormalizeReturnLength(result, vector_2, &ignored, &f0_2);
		stack = float_to_bits((float)f0_2);
		stack_200000 = g_esp + 0xCu;
		stack_1FFFFC = g_esp + 0x18u;
		ebx = stack_1FFFFC;
		ecx = stack_200000;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_38 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (x87_float(stack_38) > 0.5)
		{
			b_2 = move_to_point_steering + 0x88u;
			a_2 = ebp;
			out = g_esp + 0xCu;
			VectorSubtract(out, a_2, b_2);
			ecx = g_esp + 0xCu;
			vector = ecx;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &f0_2);
			b = g_esp + 0xCu;
			stack_200000 = float_to_bits((float)x87_round(f0_2 * 33.0));
			a = g_esp + 0x18u;
			f0_2 = Vector3DotProduct(a, b);
			if (f0_2 > 0.707f && x87_round(FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity))) * 0.9f) < x87_float(stack_200000) && x87_float(stack) > (double)MoveToPointSteering_speed(move_to_point_steering))
				Entity_control_boost_BITS(entity) = 0x3F800000u;
		}
	}
	eax = MoveToPointSteering_destination_BITS(move_to_point_steering)[0];
	ecx = MoveToPointSteering_destination_BITS(move_to_point_steering)[1];
	edx = MoveToPointSteering_destination_BITS(move_to_point_steering)[2];
	MoveToPointSteering_start_position_BITS(move_to_point_steering)[0] = eax;
	MoveToPointSteering_start_position_BITS(move_to_point_steering)[1] = ecx;
	MoveToPointSteering_start_position_BITS(move_to_point_steering)[2] = edx;
	g_esp = g_esp + 0x30u;
	return eax;
}

/* Sets up a MoveToPointSteering from its start: entity, flags, destination, arrival radius and speed,
   the seek force (MoveToPointSteeringSeekForce) and, when weighted, the obstacle avoidance
   (EntityUpdateAvoidanceSteering), a line-of-sight check every 250 ms, and installs
   MoveToPointSteeringUpdate. */
void MoveToPointSteeringInit(uint32_t steering_handle, uint32_t object, uint32_t data, uint32_t entry, uint32_t time)
{
	uint32_t eax = 0, ecx = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, steering_handle_2 = 0;
	uint32_t saved_time = 0, saved_entry = 0;
	double f0 = 0;

	saved_entry = entry;
	saved_time = time;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &ignored, &ignored_2, &ignored_3);
	}
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	MoveToPointSteering_flags(object) = MoveToPointSteeringStart_flags(data);
	MEM32(object + 0x98u) = MEM32(data + 0x2Cu);
	MoveToPointSteering_speed_BITS(object) = MoveToPointSteeringStart_speed_BITS(data);
	MoveToPointSteering_destination_BITS(object)[0] = MoveToPointSteeringStart_destination_BITS(data)[0];
	MoveToPointSteering_destination_BITS(object)[1] = MoveToPointSteeringStart_destination_BITS(data)[1];
	MoveToPointSteering_destination_BITS(object)[2] = MoveToPointSteeringStart_destination_BITS(data)[2];
	MoveToPointSteering_start_position_BITS(object)[0] = MoveToPointSteeringStart_destination_BITS(data)[0];
	MoveToPointSteering_start_position_BITS(object)[1] = MoveToPointSteeringStart_destination_BITS(data)[1];
	MoveToPointSteering_start_position_BITS(object)[2] = MoveToPointSteeringStart_destination_BITS(data)[2];
	MoveToPointSteering_velocity_BITS(object)[0] = MEM32(data + 0x30u);
	MoveToPointSteering_velocity_BITS(object)[1] = MEM32(data + 0x34u);
	ecx = MEM32(data + 0x38u);
	MEM32(object + 0xA8u) = 0u;
	MoveToPointSteering_arrival_sent(object) = 0u;
	steering_handle_2 = steering_handle;
	MoveToPointSteering_velocity_BITS(object)[2] = ecx;
	MoveToPointSteeringClearForces(steering_handle_2);
	MoveToPointSteering_active(object) = 1u;
	if (!(FLOAT_AT(data + 8u) > 0.0001f))
		f0 = 0.0001f;
	else
		f0 = FLOAT_AT(data + 8u);
	MEMF(object + 0xCu) = (float)f0;
	MEM32(object + 0x1Cu) = 0xD36E0u;
	MEM32(object + 0x20u) = steering_handle;
	if ((double)MoveToPointSteeringStart_avoidance_weight(data) > 0.0f)
	{
		MEM32(object + 0x24u) = 1u;
		MEM32(object + 0x28u) = MoveToPointSteeringStart_avoidance_weight_BITS(data);
		MEM32(object + 0x38u) = 0xD3A80u;
		MEM32(object + 0x3Cu) = steering_handle;
	}
	MEM32(object + 0xB4u) = MEM32(data + 0x40u);
	MEM32(object + 0xB8u) = MEM32(data + 0x3Cu);
	eax = x87_ftol(x87_round(FLOAT_AT(data + 0x3Cu) * 33.0));
	if (eax != 0u)
	{
		if (eax > 0x5Au)
			eax = 0x5Au;
	}
	else
		eax = 1u;
	MEM32(object + 0xC0u) = eax;
	eax = saved_time;
	MoveToPointSteering_los_clear_time(object) = eax;
	MoveToPointSteering_los_interval(object) = 0xFAu;
	MoveToPointSteering_los_next_time(object) = eax + 0xFAu;
	MoveToPointSteering_los_hold_time(object) = 0x2EEu;
	MoveToPointSteering_los_blocked(object) = 0u;
	MEM32(saved_entry + 8u) = 0xD4680u;
}

/* The MoveToPointSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MoveToPointSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t average = 0, capacity = 0, data_2 = 0, decay = 0, duration = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, mode = 0, move_to_point_steering = 0, sender = 0, slot = 0, time_2 = 0;

	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id != 0xFFFFu)
	{
		if (id != 0xFFF9u)
		{
			if (id == 0xFFFEu)
			{
				average = object + 0xB0u;
				WeightedAverageFree(sender, average);
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFAu)
			{
				eax = 0u;
				return eax;
			}
			GameObjectEntry_update(game_object_entry) = 0u;
			slot = 0u;
			SteeringClearEntitySlot(object, slot);
			eax = 1u;
			return eax;
		}
		move_to_point_steering = object;
		data_2 = data;
		time_2 = time;
		game_object_entry_2 = game_object_entry;
		MoveToPointSteeringInit(handle, move_to_point_steering, data_2, game_object_entry_2, time_2);
		eax = 1u;
		return eax;
	}
	capacity = 0x5Au;
	duration = 0u;
	decay = 0u;
	eax = object + 0xB0u;
	mode = 1u;
	average = eax;
	WeightedAverageInit(average, mode, decay, duration, capacity);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(MoveToPointSteeringType_VA) = 0xD4AE0u;
	GameObjectFamily_types(family)[10] = MoveToPointSteeringType_VA;
}

/* Gives a StrafeAttackSteering a new pattern at random (1 to 8 for kind 0, 1 to 4 for kind 1), starts it
   at step 0 and goes to its hold state. */
void StrafeAttackSteeringRandomizePattern(uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, game_object_entry = 0, ignored = 0, strafe_attack_steering = 0;
	uint32_t t1 = 0;

	game_object_entry = entry;
	if (game_object_entry != 0u)
	{
		strafe_attack_steering = object;
		if (strafe_attack_steering == 0u)
			return;
		t1 = StrafeAttackSteering_kind(strafe_attack_steering);
		eax = t1;
		if (t1 == 0u)
		{
			x86_call(vcRandom_entry, 0x000D4C0Cu, 0);
			eax = g_eax;
			ignored = g_ecx;
			eax &= 7u;
			StrafeAttackSteering_pattern(strafe_attack_steering) = eax + 1u;
			StrafeAttackSteering_step(strafe_attack_steering) = 0;
			eax = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) = eax;
		}
		else if (eax == 1u)
		{
			x86_call(vcRandom_entry, 0x000D4C02u, 0);
			eax = g_eax;
			ignored = g_ecx;
			eax &= 3u;
			StrafeAttackSteering_pattern(strafe_attack_steering) = eax + 1u;
			StrafeAttackSteering_step(strafe_attack_steering) = 0;
			eax = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) = eax;
			return;
		}
	}
}

/* Moves a StrafeAttackSteering one step on in its pattern: sets the next state (0 or 4 strafe left, 1 or
   3 strafe right, 2 hold) and picks a new pattern when this one has run out. */
void StrafeAttackSteeringAdvanceStep(uint32_t steering_entry)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, object = 0;

	game_object_entry = steering_entry;
	edi = 0u;
	if (game_object_entry == 0u)
		return;
	handle = GameObjectEntry_handle(game_object_entry);
	if (handle != GameObjectLastHandle)
	{
		handle_2 = handle;
		GameObjectFromHandle(handle_2, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == edi)
		return;
	ecx = MEM32(eax + 0x18u) - 1u;
	if (ecx > 7u)
	{
		object = eax;
		game_object_entry_2 = game_object_entry;
		StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
		return;
	}
	switch (ecx)
	{
	case 0:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 2:
		case 5:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
		case 7:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 1:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 1:
		case 4:
		case 6:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 7:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 2:
		case 3:
		case 5:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 2:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 2:
		case 5:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
		case 7:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 3:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 3:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 1:
		case 2:
		case 4:
		case 5:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 6:
		case 7:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 4:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 0xBu)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 4:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 1:
		case 3:
		case 8:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 6:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 2:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 5:
		case 7:
		case 10:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 5:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 0xBu)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 4:
		case 8:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 5:
		case 7:
		case 10:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 2:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 6:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 1:
		case 3:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 6:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 0xCu)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 5:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 2:
		case 4:
		case 10:
		case 12:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 7:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 1:
		case 3:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 6:
		case 8:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	case 7:
		ecx = MEM32(eax + 0x14u);
		if (ecx > 0xCu)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringRandomizePattern(game_object_entry_2, object);
			return;
		}
		switch (ecx)
		{
		case 5:
		case 9:
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 6:
		case 8:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 1:
		case 3:
		case 11:
			GameObjectEntry_next_state(game_object_entry) = 3;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 7:
			GameObjectEntry_next_state(game_object_entry) = 4;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		case 0:
		case 2:
		case 4:
		case 10:
		case 12:
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) |= 1u;
			MEM32(eax + 0x14u) = MEM32(eax + 0x14u) + 1u;
			return;
		}
		break;
	}
}

/* The StrafeAttackSteering's update in states 0 (1 s) and 4 (3 s): strafes left while it keeps facing
   the target (SteeringFaceTarget); ends when the target is dead. */
uint32_t StrafeAttackSteeringUpdateStrafeLeft(uint32_t ebp, uint32_t entry, uint32_t object)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, entity = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, steering_handle = 0, strafe_attack_steering = 0, strafe_attack_steering_2 = 0, target = 0, target_2 = 0;
	double turn_input = 0;

	handle = GameObjectEntry_handle(entry);
	strafe_attack_steering = object;
	eax = Steering_entity_handle(strafe_attack_steering);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return eax;
	target = StrafeAttackSteering_target(strafe_attack_steering);
	ObjectHandleIsAlive(target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		turn_input = (double)StrafeAttackSteering_turn_input(strafe_attack_steering);
		Entity_control_forward_BITS(entity) = 0u;
		Entity_control_sideways(entity) = (float)x87_round(turn_input * -1.0);
		target_2 = StrafeAttackSteering_target(strafe_attack_steering);
		entity_handle = Steering_entity_handle(strafe_attack_steering);
		eax = SteeringFaceTarget(ebp, entity_handle, target_2);
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = eax;
	strafe_attack_steering_2 = strafe_attack_steering;
	steering_handle = handle;
	SteeringFinish(steering_handle, strafe_attack_steering_2, kind, arg3, destroy, &eax, &ignored);
	return eax;
}

/* The StrafeAttackSteering's update in states 1 (1 s) and 3 (3 s): strafes right while it keeps facing
   the target (SteeringFaceTarget); ends when the target is dead. */
uint32_t StrafeAttackSteeringUpdateTurnPositive(uint32_t ebp, uint32_t entry, uint32_t object)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, entity = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, steering_handle = 0, strafe_attack_steering = 0, strafe_attack_steering_2 = 0, target = 0, target_2 = 0;

	handle = GameObjectEntry_handle(entry);
	strafe_attack_steering = object;
	eax = Steering_entity_handle(strafe_attack_steering);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return eax;
	target = StrafeAttackSteering_target(strafe_attack_steering);
	ObjectHandleIsAlive(target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		Entity_control_sideways_BITS(entity) = StrafeAttackSteering_turn_input_BITS(strafe_attack_steering);
		Entity_control_forward_BITS(entity) = 0u;
		target_2 = StrafeAttackSteering_target(strafe_attack_steering);
		entity_handle = Steering_entity_handle(strafe_attack_steering);
		eax = SteeringFaceTarget(ebp, entity_handle, target_2);
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = eax;
	strafe_attack_steering_2 = strafe_attack_steering;
	steering_handle = handle;
	SteeringFinish(steering_handle, strafe_attack_steering_2, kind, arg3, destroy, &eax, &ignored);
	return eax;
}

/* The StrafeAttackSteering's update in state 2: stands still (forward, sideways, jetpack and boost 0)
   facing the target; ends when the target is dead. */
uint32_t StrafeAttackSteeringUpdateHold(uint32_t entry, uint32_t object)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebx = 0, entity = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, steering_handle = 0, strafe_attack_steering = 0, strafe_attack_steering_2 = 0, target = 0, target_2 = 0;

	handle = GameObjectEntry_handle(entry);
	strafe_attack_steering = object;
	eax = Steering_entity_handle(strafe_attack_steering);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	ebx = 0u;
	if (entity == 0u)
		return eax;
	target = StrafeAttackSteering_target(strafe_attack_steering);
	ObjectHandleIsAlive(target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		Entity_control_sideways_BITS(entity) = ebx;
		Entity_control_jetpack_BITS(entity) = ebx;
		Entity_control_forward_BITS(entity) = ebx;
		Entity_control_boost_BITS(entity) = ebx;
		target_2 = StrafeAttackSteering_target(strafe_attack_steering);
		entity_handle = Steering_entity_handle(strafe_attack_steering);
		eax = SteeringFaceTarget(handle, entity_handle, target_2);
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = ebx;
	strafe_attack_steering_2 = strafe_attack_steering;
	steering_handle = handle;
	SteeringFinish(steering_handle, strafe_attack_steering_2, kind, arg3, destroy, &eax, &ignored);
	return eax;
}

/* Sets up a StrafeAttackSteering from its StrafeAttackSteeringStart, zeroes the entity's sideways,
   jetpack and boost controls and picks its first pattern. */
void StrafeAttackSteeringInit(uint32_t data, uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, kind = 0, strafe_attack_steering_start = 0;
	uint32_t t1 = 0;

	strafe_attack_steering_start = data;
	entity_handle = Steering_entity_handle(strafe_attack_steering_start);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(strafe_attack_steering_start);
	Steering_redirect(object) = Steering_redirect(strafe_attack_steering_start);
	StrafeAttackSteering_turn_input_BITS(object) = StrafeAttackSteeringStart_turn_input_BITS(strafe_attack_steering_start);
	StrafeAttackSteering_target(object) = StrafeAttackSteeringStart_target(strafe_attack_steering_start);
	kind = StrafeAttackSteeringStart_kind(strafe_attack_steering_start);
	edi = 0u;
	StrafeAttackSteering_kind(object) = kind;
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	Entity_control_boost_BITS(entity) = 0u;
	if (entry == 0u)
		return;
	t1 = StrafeAttackSteering_kind(object);
	eax = t1 - edi;
	if (t1 == edi)
	{
		x86_call(vcRandom_entry, 0x000D50A3u, 0);
		eax = g_eax;
		ignored = g_ecx;
		eax &= 7u;
		StrafeAttackSteering_pattern(object) = eax + 1u;
		StrafeAttackSteering_step(object) = edi;
		eax = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 2;
		GameObjectEntry_flags(entry) = eax;
	}
	else if (eax == 1u)
	{
		x86_call(vcRandom_entry, 0x000D5099u, 0);
		eax = g_eax;
		ignored = g_ecx;
		eax &= 3u;
		StrafeAttackSteering_pattern(object) = eax + 1u;
		StrafeAttackSteering_step(object) = edi;
		eax = GameObjectEntry_flags(entry) | 1u;
		GameObjectEntry_next_state(entry) = 2;
		GameObjectEntry_flags(entry) = eax;
		return;
	}
}

/* The StrafeAttackSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t StrafeAttackSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, game_object_entry = 0, game_object_entry_2 = 0, id = 0, ignored = 0, ignored_2 = 0, slot = 0, state_2 = 0, steering = 0;
	double f0 = 0;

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
						{
							eax = 0u;
							return eax;
						}
						id = GameObjectMessage_id(message);
						if (id == 0xFFFDu)
						{
							GameObjectEntry_update(game_object_entry) = 0xD4EC0u;
							GameObjectEntry_timer(game_object_entry) = 0xBB8;
							eax = 1u;
							return eax;
						}
						if (id != 0xFFFBu)
						{
							eax = 0u;
							return eax;
						}
						game_object_entry_2 = game_object_entry;
						StrafeAttackSteeringState = 4u;
						StrafeAttackSteeringAdvanceStep(game_object_entry_2);
						eax = 1u;
						return eax;
					}
					id = GameObjectMessage_id(message);
					if (id == 0xFFFDu)
					{
						GameObjectEntry_update(game_object_entry) = 0xD4F40u;
						GameObjectEntry_timer(game_object_entry) = 0xBB8;
						eax = 1u;
						return eax;
					}
					if (id != 0xFFFBu)
					{
						eax = 0u;
						return eax;
					}
					game_object_entry_2 = game_object_entry;
					StrafeAttackSteeringState = 3u;
					StrafeAttackSteeringAdvanceStep(game_object_entry_2);
					eax = 1u;
					return eax;
				}
				id = GameObjectMessage_id(message);
				if (id != 0xFFFDu)
				{
					if (id != 0xFFFBu)
					{
						eax = 0u;
						return eax;
					}
					game_object_entry_2 = game_object_entry;
					StrafeAttackSteeringState = 2u;
					StrafeAttackSteeringAdvanceStep(game_object_entry_2);
					eax = 1u;
					return eax;
				}
				steering = object;
				GameObjectEntry_update(game_object_entry) = 0xD4FC0u;
				entity_handle = Steering_entity_handle(steering);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle_2 = entity_handle;
					GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
				}
				else
					entity = GameObjectLastObject;
				entity_2 = entity;
				entity_ai = EntityGetAI(entity_2);
				if (entity_ai == 0u)
				{
					GameObjectEntry_timer(game_object_entry) = 0x960;
					eax = 1u;
					return eax;
				}
				entity_handle = Steering_entity_handle(steering);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle_2 = entity_handle;
					GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
				}
				else
					entity = GameObjectLastObject;
				entity_2 = entity;
				entity_ai = EntityGetAI(entity_2);
				entity_ai_2 = entity_ai;
				f0 = AIRandomDelayBySkill(entity_ai_2);
				GameObjectEntry_timer(game_object_entry) = x87_ftol(f0);
				eax = 1u;
				return eax;
			}
			id = GameObjectMessage_id(message);
			if (id == 0xFFFDu)
			{
				GameObjectEntry_update(game_object_entry) = 0xD4F40u;
				GameObjectEntry_timer(game_object_entry) = 0x3E8;
				eax = 1u;
				return eax;
			}
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			game_object_entry_2 = game_object_entry;
			StrafeAttackSteeringState = 1u;
			StrafeAttackSteeringAdvanceStep(game_object_entry_2);
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_update(game_object_entry) = 0xD4EC0u;
			GameObjectEntry_timer(game_object_entry) = 0x3E8;
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFBu)
		{
			eax = 0u;
			return eax;
		}
		game_object_entry_2 = game_object_entry;
		StrafeAttackSteeringState = 0u;
		StrafeAttackSteeringAdvanceStep(game_object_entry_2);
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		steering = object;
		data_2 = data;
		StrafeAttackSteeringInit(data_2, game_object_entry, steering);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 0u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(StrafeAttackSteeringType_VA) = 0xD50C0u;
	GameObjectFamily_types(family)[5] = StrafeAttackSteeringType_VA;
}

/* Starts or restarts a StrafeAttackSteering on an entity (target, turn_input, kind): restarts the move
   steering it has when that is one, else destroys it and makes one. Hands back its handle. */
uint32_t StrafeAttackSteeringCreateOrUpdate(uint32_t steering_handle, uint32_t entity_handle, uint32_t redirect, uint32_t target_handle, uint32_t turn_input, uint32_t kind)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, entity_handle_2 = 0, esi = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender = 0, start_data = 0, start_data_size = 0, type = 0;
	uint32_t saved_kind = 0, saved_turn_input = 0, saved_target_handle = 0, saved_redirect = 0, saved_steering_handle = 0;

	g_esp = g_esp - 0x14u;
	saved_steering_handle = steering_handle;
	saved_redirect = redirect;
	saved_target_handle = target_handle;
	saved_turn_input = turn_input;
	saved_kind = kind;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		handle = entity_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x14u;
		return eax;
	}
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp) = entity_handle_2;
	esi = saved_steering_handle;
	MEM32(g_esp + 0xCu) = saved_turn_input;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 4u) = saved_redirect;
	MEM32(g_esp + 8u) = saved_target_handle;
	MEM32(g_esp + 0x10u) = saved_kind;
	if ((esi & 0x3F800u) != 0x2800u)
	{
		handle = esi;
		GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
		start_data_size = 0x14u;
		start_data = g_esp;
		type = 5u;
		family = 0xAu;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x14u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		handle = esi;
		GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
		start_data_size = 0x14u;
		start_data = g_esp;
		type = 5u;
		family = 0xAu;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x14u;
		return eax;
	}
	data_size = 0x14u;
	data = g_esp;
	receiver = esi;
	sender = 0u;
	message_id = 0xFFF9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
	eax = esi;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Gives a LookAroundSteering a new pattern at random (1 to 6), starts it at step 0 and goes to its hold
   state. */
uint32_t LookAroundSteeringRandomizePattern(uint32_t eax, uint32_t entry, uint32_t object)
{
	uint32_t eax_2 = 0, game_object_entry = 0, ignored = 0, look_around_steering = 0;

	game_object_entry = entry;
	if (game_object_entry != 0u)
	{
		look_around_steering = object;
		if (look_around_steering != 0u)
		{
			x86_call(vcRandom_entry, 0x000D5457u, 0);
			eax_2 = g_eax;
			ignored = g_ecx;
			LookAroundSteering_step(look_around_steering) = 0;
			LookAroundSteering_pattern(look_around_steering) = x86_urem64(0u, eax_2, 6u) + 1u;
			eax = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			GameObjectEntry_flags(game_object_entry) = eax;
		}
	}
	return eax;
}

/* Moves a LookAroundSteering on one step of its pattern: sets the next state (0 turn negative, 1 turn
   positive, 2 hold) from pattern and step, and picks a new pattern (LookAroundSteeringRandomizePattern)
   when the pattern has run out. */
uint32_t LookAroundSteeringAdvanceStep(uint32_t eax, uint32_t entry)
{
	uint32_t ecx = 0, edi = 0, edx = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, object = 0;
	uint32_t t1 = 0, t2 = 0;

	game_object_entry = entry;
	edi = 0u;
	if (game_object_entry == 0u)
		return eax;
	handle = GameObjectEntry_handle(game_object_entry);
	if (handle != GameObjectLastHandle)
	{
		handle_2 = handle;
		GameObjectFromHandle(handle_2, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == edi)
		return eax;
	ecx = MEM32(eax + 0xCu) - 1u;
	if (ecx > 5u)
	{
		object = eax;
		game_object_entry_2 = game_object_entry;
		eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
		return eax;
	}
	switch (ecx)
	{
	case 0:
		ecx = MEM32(eax + 8u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
			return eax;
		}
		switch (ecx)
		{
		case 2:
		case 5:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
		case 7:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		break;
	case 1:
		ecx = MEM32(eax + 8u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
			return eax;
		}
		switch (ecx)
		{
		case 2:
		case 3:
		case 5:
			ecx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = ecx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 1:
		case 4:
		case 6:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 0:
		case 7:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		break;
	case 2:
		ecx = MEM32(eax + 8u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
			return eax;
		}
		switch (ecx)
		{
		case 0:
		case 1:
		case 3:
		case 4:
		case 6:
			ecx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = ecx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 7:
			ecx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = ecx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 2:
		case 5:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		break;
	case 3:
		ecx = MEM32(eax + 8u);
		if (ecx > 7u)
		{
			object = eax;
			game_object_entry_2 = game_object_entry;
			eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
			return eax;
		}
		switch (ecx)
		{
		case 6:
			ecx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = ecx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 0:
		case 7:
			ecx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = ecx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 3:
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		case 1:
		case 2:
		case 4:
		case 5:
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		break;
	case 4:
		t1 = MEM32(eax + 8u);
		ecx = t1 - edi;
		if (t1 == edi)
		{
			ecx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = edi;
			GameObjectEntry_flags(game_object_entry) = ecx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		if (ecx == 1u)
		{
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		object = eax;
		game_object_entry_2 = game_object_entry;
		eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
		return eax;
	case 5:
		t2 = MEM32(eax + 8u);
		ecx = t2 - edi;
		if (t2 == edi)
		{
			edx = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			GameObjectEntry_flags(game_object_entry) = edx;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		if (ecx == 1u)
		{
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 2;
			MEM32(eax + 8u) = MEM32(eax + 8u) + 1u;
			return eax;
		}
		object = eax;
		game_object_entry_2 = game_object_entry;
		eax = LookAroundSteeringRandomizePattern(eax, game_object_entry_2, object);
		return eax;
	}
	unreachable();
}

/* The LookAroundSteering's update in its state 0: sets the turn direction (+0x60) of the object it moves
   to -1 and keeps it in 0x220FC0. */
uint32_t LookAroundSteeringUpdateTurnNegative(uint32_t steering)
{
	uint32_t entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		Entity_turn_BITS(entity) = 0xBF800000u;
		LookAroundSteeringTurnedObject = entity;
	}
	return entity;
}

/* The LookAroundSteering's update in its state 1: sets the turn direction (+0x60) of the object it moves
   to +1 and keeps it in 0x220FC0. */
uint32_t LookAroundSteeringUpdateTurnPositive(uint32_t steering)
{
	uint32_t entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		Entity_turn_BITS(entity) = 0x3F800000u;
		LookAroundSteeringTurnedObject = entity;
	}
	return entity;
}

/* The LookAroundSteering's update in its state 2: sets the turn direction (+0x60) of the object it moves
   to 0, so it holds its heading. */
uint32_t LookAroundSteeringUpdateHold(uint32_t steering)
{
	uint32_t entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
		Entity_turn_BITS(entity) = 0u;
	return entity;
}

/* Sets up a LookAroundSteering from its start: the entity and the redirect, step 0, a pattern at random
   (1 to 6); zeroes the entity's sideways, jetpack and boost controls and starts it in its hold state. */
void LookAroundSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, steering = 0;

	steering = data;
	entity_handle = Steering_entity_handle(steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(steering);
	Steering_redirect(object) = Steering_redirect(steering);
	LookAroundSteering_step(object) = 0;
	x86_call(vcRandom_entry, 0x000D56FBu, 0);
	eax = g_eax;
	ignored = g_ecx;
	LookAroundSteering_pattern(object) = x86_urem64(0u, eax, 6u) + 1u;
	Entity_control_sideways_BITS(entity_2) = 0u;
	Entity_control_jetpack_BITS(entity_2) = 0u;
	Entity_control_boost_BITS(entity_2) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 2;
	GameObjectEntry_flags(entry) = eax;
}

/* Casts a ray 150 units to each side of the entity: 0 when both are clear, 2 when only the first side
   (its orientation's x axis) is blocked, 1 when only the other is, one of the two at random when both
   are; LookAroundSteering_StateMachine takes pattern 5 or 6 from it. */
uint32_t LookAroundSteeringCheckSides(uint32_t entity, uint32_t distance)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, filter = 0, hit = 0, ignored = 0, model = 0, ray = 0;
	uint32_t stack_4C = 0, stack = 0, saved_distance = 0, saved_entity = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	saved_entity = entity;
	saved_distance = distance;
	entity_2 = saved_entity;
	edi = 0u;
	ebp = 0u;
	if (entity_2 == 0u || Entity_ai(entity_2) < (int32_t)edi)
	{
		eax = 0u;
		g_esp = g_esp + 0x48u;
		return eax;
	}
	edx = Entity_orientation_BITS(entity_2)[6];
	ecx = Entity_orientation_BITS(entity_2)[3];
	MEM32(g_esp + 0xCu) = Entity_orientation_BITS(entity_2)[0];
	eax = Entity_position_BITS(entity_2)[0];
	MEM32(g_esp + 0x14u) = edx;
	edx = Entity_position_BITS(entity_2)[2];
	MEM32(g_esp) = eax;
	MEM32(g_esp + 8u) = edx;
	MEM32(g_esp + 0x10u) = ecx;
	ecx = Entity_position_BITS(entity_2)[1];
	hit = g_esp + 0x1Cu;
	MEM32(g_esp + 0x18u) = distance;
	MEM32(g_esp + 4u) = ecx;
	model = Entity_model(entity_2);
	filter = 1u;
	ebx = 0x9BF0u;
	ray = g_esp;
	MEM32(g_esp + 0x20u) = edi;
	MEM32(g_esp + 0x28u) = edi;
	MEM32(g_esp + 0x2Cu) = ebp;
	MEM32(g_esp + 0x30u) = ebp;
	MEM32(g_esp + 0x34u) = ebp;
	MEM32(g_esp + 0x38u) = ebp;
	MEM32(g_esp + 0x3Cu) = ebp;
	MEM32(g_esp + 0x40u) = ebp;
	MEM32(g_esp + 0x44u) = ebp;
	MEM32(g_esp + 0x1Cu) = model;
	MEM32(g_esp + 0x24u) = 0x9BF0u;
	SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
	if (eax != 0u)
		ebp = 2u;
	model = Entity_model(entity_2);
	MEM32(g_esp + 0x20u) = edi;
	MEM32(g_esp + 0x28u) = edi;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	MEM32(g_esp + 0x1Cu) = model;
	MEM32(g_esp + 0x24u) = ebx;
	stack_4C = g_esp + 0xCu;
	stack = g_esp + 0xCu;
	ebx = stack_4C;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF800000u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF800000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF800000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	hit = g_esp + 0x1Cu;
	filter = 1u;
	ray = g_esp;
	MEM32(g_esp + 0x18u) = saved_distance;
	SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
	if (eax == 0u)
	{
		eax = ebp;
		g_esp = g_esp + 0x48u;
		return eax;
	}
	if (ebp != edi)
	{
		x86_call(vcRandom_entry, 0x000D593Fu, 0);
		eax = g_eax;
		ignored = g_ecx;
		if ((eax & 1u) == 0u)
			ebp = 1u;
		eax = ebp;
		g_esp = g_esp + 0x48u;
		return eax;
	}
	ebp = 1u;
	eax = ebp;
	g_esp = g_esp + 0x48u;
	return eax;
}

/* The LookAroundSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LookAroundSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, distance = 0, eax = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, game_object_entry = 0, game_object_entry_2 = 0, id = 0, ignored = 0, ignored_2 = 0, look_around_steering = 0, slot = 0, state_2 = 0;
	double f0 = 0;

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
					eax = 0u;
					return eax;
				}
				eax = GameObjectMessage_id(message);
				if (eax != 0xFFFDu)
				{
					if (eax != 0xFFFBu)
					{
						eax = 0u;
						return eax;
					}
					game_object_entry_2 = game_object_entry;
					LookAroundSteeringState = 2u;
					LookAroundSteeringAdvanceStep(eax, game_object_entry_2);
					eax = 1u;
					return eax;
				}
				look_around_steering = object;
				GameObjectEntry_update(game_object_entry) = 0xD5690u;
				entity_handle = Steering_entity_handle(look_around_steering);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle_2 = entity_handle;
					GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
				}
				else
					entity = GameObjectLastObject;
				if (entity == 0u)
				{
					x86_call(vcRandom_entry, 0x000D5B82u, 0);
					eax = g_eax;
					ignored = g_ecx;
					edx = x86_urem64(0u, eax, 0x320u);
					eax = 1u;
					GameObjectEntry_timer(game_object_entry) = edx + 0x960u;
					return eax;
				}
				entity_handle = Steering_entity_handle(look_around_steering);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle_2 = entity_handle;
					GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
				}
				else
					entity = GameObjectLastObject;
				entity_2 = entity;
				entity_ai = EntityGetAI(entity_2);
				if (entity_ai == 0u)
				{
					x86_call(vcRandom_entry, 0x000D5B82u, 0);
					eax = g_eax;
					ignored = g_ecx;
					edx = x86_urem64(0u, eax, 0x320u);
					eax = 1u;
					GameObjectEntry_timer(game_object_entry) = edx + 0x960u;
					return eax;
				}
				entity_handle = Steering_entity_handle(look_around_steering);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle_2 = entity_handle;
					GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
					entity_4 = entity;
				}
				else
					entity_4 = GameObjectLastObject;
				entity_2 = entity_4;
				entity_ai = EntityGetAI(entity_2);
				entity_ai_2 = entity_ai;
				f0 = AIRandomLookPauseBySkill(entity_ai_2);
				distance = 0x43160000u;
				entity_3 = entity_4;
				GameObjectEntry_timer(game_object_entry) = x87_ftol(f0);
				eax = LookAroundSteeringCheckSides(entity_3, distance);
				if (eax == 1u)
				{
					LookAroundSteering_pattern(look_around_steering) = 6;
					LookAroundSteering_step(look_around_steering) = 0;
					return eax;
				}
				if (eax != 2u)
				{
					eax = 1u;
					return eax;
				}
				LookAroundSteering_pattern(look_around_steering) = 5;
				LookAroundSteering_step(look_around_steering) = 0;
				eax = 1u;
				return eax;
			}
			eax = GameObjectMessage_id(message);
			if (eax != 0xFFFDu)
			{
				if (eax != 0xFFFBu)
				{
					eax = 0u;
					return eax;
				}
				game_object_entry_2 = game_object_entry;
				LookAroundSteeringState = 1u;
				LookAroundSteeringAdvanceStep(eax, game_object_entry_2);
				eax = 1u;
				return eax;
			}
			GameObjectEntry_update(game_object_entry) = 0xD5660u;
			x86_call(vcRandom_entry, 0x000D5A57u, 0);
			eax = g_eax;
			ignored = g_ecx;
			edx = x86_urem64(0u, eax, 0xC8u);
			eax = 1u;
			GameObjectEntry_timer(game_object_entry) = edx + 0x3E8u;
			return eax;
		}
		eax = GameObjectMessage_id(message);
		if (eax != 0xFFFDu)
		{
			if (eax != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			game_object_entry_2 = game_object_entry;
			LookAroundSteeringState = 0u;
			LookAroundSteeringAdvanceStep(eax, game_object_entry_2);
			eax = 1u;
			return eax;
		}
		GameObjectEntry_update(game_object_entry) = 0xD5630u;
		x86_call(vcRandom_entry, 0x000D59F9u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0xC8u);
		eax = 1u;
		GameObjectEntry_timer(game_object_entry) = edx + 0x3E8u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		look_around_steering = object;
		data_2 = data;
		LookAroundSteeringInit(game_object_entry, look_around_steering, data_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 1u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(LookAroundSteeringType_VA) = 0xD5960u;
	GameObjectFamily_types(family)[6] = LookAroundSteeringType_VA;
}

/* The HoldInputSteering's update: holds the entity's controls as its buttons say (1 forward, 2 backward,
   4 strafe right, 8 strafe left; with none, from its direction vector), jetpack and boost held full. */
uint32_t HoldInputSteeringUpdate(uint32_t esi, uint32_t edi, uint32_t entry, uint32_t object)
{
	uint32_t bitangent = 0, direction = 0, eax = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix = 0, tangent = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = object;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x28u);
	eax = MEM32(edi_2);
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		esi_2 = GameObjectLastObject;
	if (esi_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(edi_2 + 0x14u);
	f0 = 0.0f;
	MEM32(g_esp + 0x28u) = 0u;
	if (eax != 0u)
	{
		if ((eax & 1u) == 0u)
		{
			if ((eax & 2u) != 0u)
				MEM32(g_esp + 0x28u) = 0xBF800000u;
		}
		else
			MEM32(g_esp + 0x28u) = 0x3F800000u;
		if ((eax & 4u) == 0u)
		{
			if ((eax & 8u) != 0u)
				f0 = -1.0;
		}
		else
			f0 = 1.0;
	}
	else
	{
		g_esp = g_esp - 4u;
		edi_2 += 8u;
		MEM32(g_esp) = edi_2;
		matrix = MEM32(g_esp);
		f0 = MatrixGetBasisHeading(matrix);
		MEMF(g_esp + 0x2Cu) = (float)f0;
		eax = g_esp + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		direction = MEM32(g_esp);
		tangent = MEM32(g_esp + 4u);
		bitangent = MEM32(g_esp + 8u);
		Vector3BuildBasis(direction, tangent, bitangent);
		edx = g_esp + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		matrix = MEM32(g_esp);
		f0 = MatrixGetBasisHeading(matrix);
		g_esp = g_esp + 0x14u;
	}
	MEMF(esi_2 + 0x24u) = (float)f0;
	MEM32(esi_2 + 0x28u) = 0x3F800000u;
	MEM32(esi_2 + 0x2Cu) = 0x3F800000u;
	eax = MEM32(g_esp + 0x28u);
	MEM32(esi_2 + 0x20u) = eax;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Copies a HoldInputSteering's start, zeroes the entity's forward, sideways, jetpack and boost controls
   and starts it. */
uint32_t HoldInputSteeringInit(uint32_t entry, uint32_t data, uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	MEM32(object + 0x8u) = MEM32(data + 0x8u);
	MEM32(object + 0xCu) = MEM32(data + 0xCu);
	MEM32(object + 0x10u) = MEM32(data + 0x10u);
	HoldInputSteering_buttons(object) = HoldInputSteeringStart_buttons(data);
	Entity_control_forward_BITS(entity) = 0u;
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	Entity_control_boost_BITS(entity) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
	return eax;
}

/* The HoldInputSteering type's state machine: 0xFFF9 copies its data (HoldInputSteeringInit), 0xFFFD
   holds the controls (HoldInputSteeringUpdate) for 100 ms, 0xFFFB, the time up, finishes it
   (SteeringFinish), 0xFFFA clears the entity's slot. */
uint32_t HoldInputSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg3 = 0, data_2 = 0, destroy = 0, eax = 0, game_object_entry = 0, handle = 0, hold_input_steering = 0, id = 0, ignored = 0, ignored_2 = 0, kind = 0, slot = 0, state_2 = 0, steering_handle = 0;

	state_2 = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			eax = 0u;
			return eax;
		}
		id = GameObjectMessage_id(message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_update(game_object_entry) = 0xD5C10u;
			GameObjectEntry_timer(game_object_entry) = 0x64;
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFBu)
		{
			eax = 0u;
			return eax;
		}
		destroy = 1u;
		arg3 = 1u;
		kind = 0u;
		steering_handle = handle;
		SteeringFinish(steering_handle, object, kind, arg3, destroy, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		data_2 = data;
		hold_input_steering = object;
		HoldInputSteeringInit(game_object_entry, data_2, hold_input_steering);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 0u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(HoldInputSteeringType_VA) = 0xD5D40u;
	GameObjectFamily_types(family)[7] = HoldInputSteeringType_VA;
}

/* Destroys the steering of the first handle and makes a new TurnToTargetSteering from the data of the
   second argument, when the entity it names still exists. */
uint32_t TurnToTargetSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, start_data_size = 0, turn_to_target_steering_start = 0, turn_to_target_steering_start_2 = 0, type = 0;
	uint32_t saved_steering_handle = 0;

	saved_steering_handle = steering_handle;
	turn_to_target_steering_start = data;
	entity_handle = Steering_entity_handle(turn_to_target_steering_start);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	handle = saved_steering_handle;
	GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	start_data_size = 0x2Cu;
	turn_to_target_steering_start_2 = turn_to_target_steering_start;
	type = 0xBu;
	family = 0xAu;
	GameObjectCreate(family, type, turn_to_target_steering_start_2, start_data_size, &eax, &ignored, &ignored_2);
	return eax;
}

/* Of the TurnToTargetSteering of a handle: with a target and the switch set, makes the target the one it
   faces and keeps its flags (saved_flags) while it does; otherwise gives the flags back.
   MalePowerArmorUpdate and FemalePowerArmorUpdate call it for the entity's +0xA4. */
uint32_t TurnToTargetSteeringSetAimTarget(uint32_t steering_handle, uint32_t target_handle, uint32_t enabled)
{
	uint32_t ecx = 0, flags = 0, ignored = 0, ignored_2 = 0, turn_to_target_steering = 0, turn_to_target_steering_handle = 0, turn_to_target_steering_handle_2 = 0;
	uint32_t saved_enabled = 0, saved_target_handle = 0;

	saved_target_handle = target_handle;
	saved_enabled = enabled;
	turn_to_target_steering_handle = steering_handle;
	if (turn_to_target_steering_handle != GameObjectLastHandle)
	{
		turn_to_target_steering_handle_2 = turn_to_target_steering_handle;
		GameObjectFromHandle(turn_to_target_steering_handle_2, &turn_to_target_steering, &ignored, &ignored_2);
	}
	else
		turn_to_target_steering = GameObjectLastObject;
	if (turn_to_target_steering == 0u)
		return turn_to_target_steering;
	ecx = saved_target_handle;
	if (ecx == 0u || saved_enabled == 0u)
	{
		TurnToTargetSteering_flags(turn_to_target_steering) = TurnToTargetSteering_saved_flags(turn_to_target_steering);
		return turn_to_target_steering;
	}
	TurnToTargetSteering_target(turn_to_target_steering) = ecx;
	flags = TurnToTargetSteering_flags(turn_to_target_steering);
	if (flags == 0u)
		return turn_to_target_steering;
	TurnToTargetSteering_saved_flags(turn_to_target_steering) = flags;
	TurnToTargetSteering_flags(turn_to_target_steering) = 0u;
	return turn_to_target_steering;
}

/* The update of a TurnToTargetSteering with no timeout: works out the direction to face (flags) and
   turns the entity's yaw and pitch to it (EntityComputeYawTurn, EntityComputePitchTurn). */
uint32_t TurnToTargetSteeringUpdate(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
	bool L_0D60E6 = false;
	uint32_t zero = 0;
	uint8_t ecx_2 = 0;
	uint32_t a = 0, arg3_2 = 0, b = 0, destroy = 0, direction = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity = 0, esi_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, matrix = 0, object = 0, object_handle = 0, out = 0, pitch = 0, pitch_2 = 0, result = 0, steering_handle = 0, target_pitch = 0, target_yaw = 0, vector = 0, vector_2 = 0, yaw = 0;
	uint8_t t1 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	eax = MEM32(g_esp + 4u);
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(eax);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x40u);
	eax = MEM32(edi_2);
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		esi_2 = GameObjectLastObject;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	if (esi_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x2Cu;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	ecx_2 = (uint8_t)MEM32(edi_2 + 8u);
	if ((ecx_2 & 0x10u) == 0u)
	{
		if ((ecx_2 & 0x20u) == 0u)
		{
			eax = MEM32(edi_2 + 0x14u);
			if (eax == 0u)
			{
				if ((ecx_2 & 2u) == 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2 + 8u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2 + 0x18u;
					edx = g_esp + 0x28u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					out = MEM32(g_esp);
					a = MEM32(g_esp + 4u);
					b = MEM32(g_esp + 8u);
					ecx = VectorSubtract(out, a, b);
					g_esp = g_esp + 0xCu;
				}
				else
				{
					ecx = MEM32(edi_2 + 0x28u);
					edx = MEM32(edi_2 + 0x2Cu);
					MEM32(g_esp + 0x20u) = MEM32(edi_2 + 0x24u);
					MEM32(g_esp + 0x24u) = ecx;
					MEM32(g_esp + 0x28u) = edx;
				}
			}
			else
			{
				if (eax != GameObjectLastHandle)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					handle = MEM32(g_esp);
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					g_esp = g_esp + 4u;
				}
				else
					eax = GameObjectLastObject;
				if (eax == 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 1u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 1u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edi_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2;
					steering_handle = MEM32(g_esp);
					object = MEM32(g_esp + 4u);
					kind = MEM32(g_esp + 8u);
					arg3_2 = MEM32(g_esp + 0xCu);
					destroy = MEM32(g_esp + 0x10u);
					SteeringFinish(steering_handle, object, kind, arg3_2, destroy, &ignored_3, &ecx);
					g_esp = g_esp + 0x14u;
				}
				else if ((MEM8(edi_2 + 8u) & 4u) == 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2 + 8u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax + 8u;
					edx = g_esp + 0x28u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					out = MEM32(g_esp);
					a = MEM32(g_esp + 4u);
					b = MEM32(g_esp + 8u);
					ecx = VectorSubtract(out, a, b);
					g_esp = g_esp + 0xCu;
				}
				else
				{
					ecx = MEM32(eax + 0x38u);
					MEM32(g_esp + 0x20u) = ecx;
					MEM32(g_esp + 0x24u) = MEM32(eax + 0x44u);
					MEM32(g_esp + 0x28u) = MEM32(eax + 0x50u);
				}
			}
		}
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2 + 0x14u;
			edx = g_esp + 0x24u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			result = MEM32(g_esp);
			vector_2 = MEM32(g_esp + 4u);
			Vector3NormalizeReturnLength(result, vector_2, &ecx, &ignored64);
			g_esp = g_esp + 8u;
		}
	}
	else
	{
		ecx = MEM32(esi_2 + 0x20Cu);
		MEM32(g_esp + 0x20u) = ecx;
		MEM32(g_esp + 0x24u) = MEM32(esi_2 + 0x210u);
		MEM32(g_esp + 0x28u) = MEM32(esi_2 + 0x214u);
	}
	t1 = MEM8(edi_2 + 8u) & 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	if (t1 != 0u)
	{
		ecx = g_esp + 0x24u;
		MEM32(g_esp + 0x18u) = 0xBF800000u;
		MEM32(g_esp + 0x20u) = g_esp + 0x24u;
		MEM32(g_esp + 0x1Cu) = ecx;
		ebx = MEM32(g_esp + 0x20u);
		eax = MEM32(g_esp + 0x1Cu);
		f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x18u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x18u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x18u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
	}
	edx = g_esp + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	vector = MEM32(g_esp);
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp_2, &ignored64);
	ecx = MEM32(edi_2);
	eax = g_esp + 0x34u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	object_handle = MEM32(g_esp);
	direction = MEM32(g_esp + 4u);
	ObjectHandleGetForward(object_handle, direction, &ebx, &ebp_2);
	f0 = fabs(x87_round(FLOAT_AT(g_esp + 0x3Cu) - FLOAT_AT(g_esp + 0x30u)));
	g_esp = g_esp + 0xCu;
	if (f0 > 0.03f || fabs(x87_round(FLOAT_AT(g_esp + 0x34u) - FLOAT_AT(g_esp + 0x28u))) > 0.03f || fabs(x87_round(FLOAT_AT(g_esp + 0x38u) - FLOAT_AT(g_esp + 0x2Cu))) > 0.03f)
		eax = 1u;
	else
		eax = 0u;
	zero = eax == 0u;
	ecx = zero;
	L_0D60E6 = ecx == 0u || fabs(FLOAT_AT(esi_2 + 0x54u)) > 0.0001f;
	if (!L_0D60E6)
	{
		f0 = fabs(FLOAT_AT(esi_2 + 0x58u));
		t3 = 0.0001f;
		eax = (uint16_t)x87_status(f0, t3, 0u);
		L_0D60E6 = f0 > t3;
		if (!L_0D60E6)
		{
			if (ecx == 0u)
			{
				MEM32(edi_2 + 0x10u) = 0u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x2Cu;
				g_esp = g_esp + 0x18u;
				return eax;
			}
		}
	}
	if (L_0D60E6)
	{
		edx = g_esp + 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = g_esp + 0x48u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x30u;
		matrix = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch_2 = MEM32(g_esp + 8u);
		MatrixGetHeadingPitch(matrix, heading, pitch_2);
		edx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = g_esp + 0x50u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x38u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		matrix = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch_2 = MEM32(g_esp + 8u);
		MatrixGetPitchHeading(matrix, heading, pitch_2);
		g_esp = g_esp + 0x18u;
		if (MEM32(MEM32(MEM32(esi_2) + 0xE8u)) != 0u || (MEM32(edi_2) & 0x3F800u) == 0x10000u)
		{
			eax = MEM32(g_esp + 0x40u);
			ecx = MEM32(g_esp + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			entity = MEM32(g_esp);
			yaw = MEM32(g_esp + 4u);
			target_yaw = MEM32(g_esp + 8u);
			eax = EntityComputeYawTurn(entity, yaw, target_yaw);
			ecx = eax;
			g_esp = g_esp + 0xCu;
			if (ecx == 0u)
			{
				MEM32(edi_2 + 0x10u) = 0u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x2Cu;
				g_esp = g_esp + 0x18u;
				return eax;
			}
		}
		else
		{
			edx = MEM32(g_esp + 0x40u);
			eax = MEM32(g_esp + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			entity = MEM32(g_esp);
			yaw = MEM32(g_esp + 4u);
			target_yaw = MEM32(g_esp + 8u);
			eax = EntityComputeYawTurn(entity, yaw, target_yaw);
			ecx = MEM32(g_esp + 0x1Cu);
			edx = MEM32(g_esp + 0x20u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			ebx_2 = eax;
			entity = MEM32(g_esp);
			pitch = MEM32(g_esp + 4u);
			target_pitch = MEM32(g_esp + 8u);
			eax = EntityComputePitchTurn(entity, pitch, target_pitch);
			g_esp = g_esp + 0x18u;
			if (ebx_2 == 0u || eax == 0u)
			{
				MEM32(edi_2 + 0x10u) = 0u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x2Cu;
				g_esp = g_esp + 0x18u;
				return eax;
			}
		}
	}
	eax = MEM32(edi_2 + 0x10u);
	if (eax == 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ~MEM32(edi_2 + 8u) & 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		steering_handle = MEM32(g_esp);
		object = MEM32(g_esp + 4u);
		kind = MEM32(g_esp + 8u);
		arg3_2 = MEM32(g_esp + 0xCu);
		destroy = MEM32(g_esp + 0x10u);
		SteeringFinish(steering_handle, object, kind, arg3_2, destroy, &eax, &ignored);
		g_esp = g_esp + 0x14u;
	}
	MEM32(edi_2 + 0x10u) = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x2Cu;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* TurnToTargetSteering_StateMachine's answer to 0xFFF9: copies the 0x2C-byte start (flags, timeout,
   target, point, direction); with a timeout of 1 or more the entry's timer gets it, else
   TurnToTargetSteeringUpdate is installed. */
void TurnToTargetSteeringInit(uint32_t eax, uint32_t ebx, uint32_t edi)
{
	uint32_t eax_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, timeout = 0, turn_to_target_steering = 0;

	turn_to_target_steering = eax;
	entity_handle = Steering_entity_handle(edi);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &ignored, &ignored_2, &ignored_3);
	}
	Steering_entity_handle(turn_to_target_steering) = Steering_entity_handle(edi);
	Steering_redirect(turn_to_target_steering) = Steering_redirect(edi);
	TurnToTargetSteering_flags(turn_to_target_steering) = TurnToTargetSteeringStart_flags(edi);
	TurnToTargetSteering_target(turn_to_target_steering) = TurnToTargetSteeringStart_target(edi);
	TurnToTargetSteering_point_BITS(turn_to_target_steering)[0] = TurnToTargetSteeringStart_point_BITS(edi)[0];
	TurnToTargetSteering_point_BITS(turn_to_target_steering)[1] = TurnToTargetSteeringStart_point_BITS(edi)[1];
	TurnToTargetSteering_point_BITS(turn_to_target_steering)[2] = TurnToTargetSteeringStart_point_BITS(edi)[2];
	TurnToTargetSteering_direction_BITS(turn_to_target_steering)[0] = TurnToTargetSteeringStart_direction_BITS(edi)[0];
	TurnToTargetSteering_direction_BITS(turn_to_target_steering)[1] = TurnToTargetSteeringStart_direction_BITS(edi)[1];
	TurnToTargetSteering_direction_BITS(turn_to_target_steering)[2] = TurnToTargetSteeringStart_direction_BITS(edi)[2];
	eax_2 = 0u;
	MEM32(turn_to_target_steering + 0x10u) = 0u;
	timeout = TurnToTargetSteering_timeout(turn_to_target_steering);
	if ((int32_t)timeout <= 0)
	{
		GameObjectEntry_timer(ebx) = -1;
		GameObjectEntry_update(ebx) = 0xD5EE0u;
		return;
	}
	GameObjectEntry_timer(ebx) = timeout;
	GameObjectEntry_update(ebx) = eax_2;
}

/* The TurnToTargetSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t TurnToTargetSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, entity_handle = 0, entity_handle_2 = 0, game_object_entry = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, slot = 0, turn_to_target_steering = 0, turn_to_target_steering_2 = 0, turn_to_target_steering_3 = 0;

	game_object_entry = entry;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		data_2 = data;
		turn_to_target_steering = object;
		TurnToTargetSteeringInit(turn_to_target_steering, game_object_entry, data_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFAu)
	{
		turn_to_target_steering = object;
		GameObjectEntry_update(game_object_entry) = 0u;
		if (Steering_redirect(turn_to_target_steering) != 0u)
		{
			eax = 1u;
			return eax;
		}
		slot = 1u;
		turn_to_target_steering_2 = turn_to_target_steering;
		SteeringClearEntitySlot(turn_to_target_steering_2, slot);
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFBu)
	{
		eax = 0u;
		return eax;
	}
	turn_to_target_steering_3 = object;
	entity_handle = Steering_entity_handle(turn_to_target_steering_3);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &ignored, &ignored_2, &ignored_3);
	}
	GameObjectEntry_timer(game_object_entry) = TurnToTargetSteering_timeout(turn_to_target_steering_3);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(TurnToTargetSteeringType_VA) = 0xD6230u;
	GameObjectFamily_types(family)[11] = TurnToTargetSteeringType_VA;
}

/* Destroys the steering of the first handle and makes a new FollowAtOffsetSteering from the data of the
   second argument, when the entity it names still exists; writes the new handle back. */
uint32_t FollowAtOffsetSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, family = 0, follow_at_offset_steering_start = 0, follow_at_offset_steering_start_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, start_data_size = 0, type = 0;
	uint32_t saved_steering_handle = 0;

	saved_steering_handle = steering_handle;
	follow_at_offset_steering_start = data;
	entity_handle = Steering_entity_handle(follow_at_offset_steering_start);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	handle = saved_steering_handle;
	GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	start_data_size = 0x3Cu;
	follow_at_offset_steering_start_2 = follow_at_offset_steering_start;
	type = 0xDu;
	family = 0xAu;
	GameObjectCreate(family, type, follow_at_offset_steering_start_2, start_data_size, &eax, &ignored, &ignored_2);
	return eax;
}

/* The FollowAtOffsetSteering's update, installed by FollowAtOffsetSteeringInit: destroys the steering
   when the object it follows or the one it moves is gone; otherwise puts the moved object at the offset
   from the followed one and, with flag 0x10, gives it a velocity toward that point. */
uint32_t FollowAtOffsetSteeringUpdate(uint32_t ebp, uint32_t entry, uint32_t steering)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, destroy = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, object = 0, object_handle = 0, position = 0, steering_handle = 0, vector = 0, vector_2 = 0;
	uint32_t stack_1C = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack = entry;
	stack_1FFFFC = steering;
	ebx = MEM32(stack);
	esi = stack_1FFFFC;
	eax = MEM32(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = MEM32(esi + 0x10u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (edi == 0u || eax == 0u)
	{
		destroy = 1u;
		arg3 = 0u;
		kind = 0u;
		object = esi;
		steering_handle = ebx;
		SteeringFinish(steering_handle, object, kind, arg3, destroy, &eax, &ignored);
		g_esp = g_esp + 0x18u;
		return eax;
	}
	arg4 = g_esp + 0xCu;
	arg3 = esi + 0x14u;
	arg2 = eax;
	arg1 = 1u;
	arg0 = MEM32(esi + 0xCu) & 0x1000u;
	ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &esi);
	position = g_esp + 0xCu;
	object_handle = MEM32(esi + 8u);
	eax = MoveToPointSteeringSetDestination(object_handle, position);
	eax = (eax & ~0xFFu) | MEM8(esi + 0xCu);
	if ((eax & 0x10u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack_1FFFFC = edi + 8u;
	stack_1C = g_esp + 0xCu;
	stack = g_esp;
	ebx = stack_1C;
	ecx = stack_1FFFFC;
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = g_esp;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
	steering_handle = MEM32(esi + 8u);
	f0 = MoveToPointSteeringGetArrivalRadius(steering_handle);
	stack = float_to_bits((float)x87_round(f0 * 1e+01));
	stack_1C = g_esp;
	stack_1FFFFC = g_esp;
	ebx = stack_1C;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	vector_2 = g_esp;
	object_handle = MEM32(esi + 8u);
	eax = MoveToPointSteeringSetPassDirection(object_handle, vector_2);
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Sets up a FollowAtOffsetSteering and its MoveToPointSteering to the point at the offset from the
   leader (ObjectPointAtOffset), with the line-of-sight check for an entity that does not walk; installs
   FollowAtOffsetSteeringUpdate, or finishes when either object is gone. */
void FollowAtOffsetSteeringInit(uint32_t ebx, uint32_t data, uint32_t entry, uint32_t steering_handle, uint32_t object)
{
	uint32_t arg0 = 0, arg1 = 0, arg3 = 0, arg4 = 0, data_2 = 0, destroy = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, object_2 = 0, other = 0, steering_handle_2 = 0, vector = 0;
	uint32_t stack = 0, stack_64 = 0, stack_68 = 0, saved_steering_handle = 0, saved_entry = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x5Cu;
	saved_entry = entry;
	saved_steering_handle = steering_handle;
	entity_handle = Steering_entity_handle(data);
	ebp = object;
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = FollowAtOffsetSteeringStart_other(data);
	if (other != GameObjectLastHandle)
	{
		entity_handle_2 = other;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (entity_2 == 0u || entity == 0u)
	{
		destroy = 1u;
		arg3 = 0u;
		kind = 0u;
		object_2 = ebp;
		steering_handle_2 = saved_steering_handle;
		SteeringFinish(steering_handle_2, object_2, kind, arg3, destroy, &ignored_3, &ignored);
		g_esp = g_esp + 0x5Cu;
		return;
	}
	MEM32(ebp) = Steering_entity_handle(data);
	MEM32(ebp + 4u) = Steering_redirect(data);
	ecx = FollowAtOffsetSteeringStart_flags(data) | 8u;
	MEM32(ebp + 0xCu) = ecx;
	if (MEM32(EntitySpec_walks(Entity_spec(entity_2))) == 0u)
		MEM32(ebp + 0xCu) = ecx | 0x800u;
	MEM32(ebp + 0x10u) = FollowAtOffsetSteeringStart_other(data);
	ecx = ebp + 0x14u;
	MEM32(ecx) = FollowAtOffsetSteeringStart_offset_BITS(data)[0];
	MEM32(ebp + 0x18u) = FollowAtOffsetSteeringStart_offset_BITS(data)[1];
	MEM32(ebp + 0x1Cu) = FollowAtOffsetSteeringStart_offset_BITS(data)[2];
	arg4 = g_esp + 0xCu;
	arg3 = ecx;
	entity_3 = entity;
	arg1 = 1u;
	arg0 = MEM32(ebp + 0xCu) & 0x1000u;
	ObjectPointAtOffset(arg0, arg1, entity_3, arg3, arg4, &ebx, &data);
	if ((MEM8(ebp + 0xCu) & 0x10u) != 0u)
	{
		stack_64 = entity_2 + 8u;
		stack = g_esp + 0xCu;
		stack_68 = g_esp;
		ebx_2 = stack;
		ecx = stack_64;
		eax = stack_68;
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		vector = g_esp;
		VectorNormalize(ecx, vector, &ignored_3, &ebx_2, &ebp, &ignored64);
		stack_68 = g_esp;
		stack = float_to_bits((float)x87_round(FLOAT_AT(data + 0x2Cu) * 1e+01));
		stack_64 = g_esp;
		ebx_2 = stack_68;
		eax = stack_64;
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * x87_float(stack));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * x87_float(stack));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * x87_float(stack));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
	}
	edx = MEM32(ebp + 0xCu);
	x86_rep_stos32(g_esp + 0x18u, 0u, 0x11u);
	MEM32(g_esp + 0x18u) = MEM32(data);
	eax = MEM32(g_esp + 0xCu);
	MEM32(g_esp + 0x30u) = edx;
	edx = MEM32(g_esp + 0x14u);
	MEM32(g_esp + 0x34u) = eax;
	eax = MEM32(g_esp);
	MEM32(g_esp + 0x1Cu) = saved_steering_handle;
	ecx = MEM32(g_esp + 0x10u);
	MEM32(g_esp + 0x3Cu) = edx;
	edx = MEM32(g_esp + 8u);
	MEM32(g_esp + 0x48u) = eax;
	eax = MEM32(data + 0x30u);
	MEM32(g_esp + 0x38u) = ecx;
	ecx = MEM32(g_esp + 4u);
	MEM32(g_esp + 0x50u) = edx;
	edx = MEM32(data + 0x38u);
	MEM32(g_esp + 0x44u) = eax;
	eax = MEM32(data + 0x34u);
	MEM32(g_esp + 0x4Cu) = ecx;
	ecx = MEM32(data + 0x2Cu);
	MEM32(g_esp + 0x58u) = edx;
	edx = MEM32(data + 0xCu);
	MEM32(g_esp + 0x54u) = eax;
	eax = MEM32(data + 0x10u);
	MEM32(g_esp + 0x40u) = ecx;
	ecx = MEM32(data + 8u);
	MEM32(g_esp + 0x24u) = edx;
	MEM32(g_esp + 0x28u) = eax;
	eax = MEM32(ebp + 8u);
	MEM32(g_esp + 0x20u) = ecx;
	data_2 = g_esp + 0x18u;
	steering_handle_2 = eax;
	MEM32(g_esp + 0x2Cu) = MEM32(data + 0x14u);
	eax = MoveToPointSteeringReplace(steering_handle_2, data_2);
	MEM32(ebp + 8u) = eax;
	MEM32(saved_entry + 8u) = 0xD6380u;
	g_esp = g_esp + 0x5Cu;
}

/* The FollowAtOffsetSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FollowAtOffsetSteering_StateMachine(uint32_t ebx, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg3 = 0, data_2 = 0, destroy = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, object_2 = 0, object_3 = 0, slot = 0, steering_handle = 0, steering_handle_2 = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			if (id != 0xF005u)
			{
				eax = 0u;
				return eax;
			}
			eax = MEM32(data + 4u);
			destroy = 0u;
			arg3 = eax;
			kind = 0u;
			steering_handle_2 = handle;
			SteeringFinish(steering_handle_2, object, kind, arg3, destroy, &ignored, &ignored_2);
			eax = 1u;
			return eax;
		}
		object_2 = object;
		GameObjectEntry_update(game_object_entry) = 0u;
		handle_2 = MEM32(object_2 + 8u);
		GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
		slot = 0u;
		object = object_2;
		MEM32(object_2 + 8u) = 0u;
		SteeringClearEntitySlot(object, slot);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	object_3 = object;
	steering_handle = handle;
	game_object_entry_2 = game_object_entry;
	FollowAtOffsetSteeringInit(ebx, data_2, game_object_entry_2, steering_handle, object_3);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(FollowAtOffsetSteeringType_VA) = 0xD6720u;
	GameObjectFamily_types(family)[13] = FollowAtOffsetSteeringType_VA;
}

/* Sets up a MaintainDistSteering from its start (entity, redirect, turn_input, other), zeroes its point
   and turn_side and the entity's sideways, jetpack and boost controls. */
void MaintainDistSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	MaintainDistSteering_turn_input_BITS(object) = MaintainDistSteeringStart_turn_input_BITS(data);
	MaintainDistSteering_other(object) = MaintainDistSteeringStart_other(data);
	MaintainDistSteering_point_BITS(object)[0] = 0u;
	MaintainDistSteering_point_BITS(object)[1] = 0u;
	MaintainDistSteering_point_BITS(object)[2] = 0u;
	MaintainDistSteering_turn_side(object) = 0;
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	Entity_control_boost_BITS(entity) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Starts or restarts a MaintainDistSteering on an entity, which backs it away from the other object:
   restarts the move steering it has when that is one, else destroys it and makes one. Hands back its
   handle. */
uint32_t MaintainDistSteeringSet(uint32_t steering_handle, uint32_t entity_handle, uint32_t redirect, uint32_t target_handle, uint32_t turn_speed)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, entity_handle_2 = 0, esi = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender = 0, start_data = 0, start_data_size = 0, type = 0;
	uint32_t saved_turn_speed = 0, saved_target_handle = 0, saved_redirect = 0, saved_steering_handle = 0;

	g_esp = g_esp - 0x10u;
	saved_steering_handle = steering_handle;
	saved_redirect = redirect;
	saved_target_handle = target_handle;
	saved_turn_speed = turn_speed;
	entity_handle_2 = entity_handle;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		handle = entity_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x10u;
		return eax;
	}
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp) = entity_handle_2;
	esi = saved_steering_handle;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 4u) = saved_redirect;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 8u) = saved_turn_speed;
	MEM32(g_esp + 0xCu) = saved_target_handle;
	if ((esi & 0x3F800u) != 0x4800u)
	{
		handle = esi;
		GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
		start_data_size = 0x10u;
		start_data = g_esp;
		type = 9u;
		family = 0xAu;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x10u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		handle = esi;
		GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
		start_data_size = 0x10u;
		start_data = g_esp;
		type = 9u;
		family = 0xAu;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x10u;
		return eax;
	}
	data_size = 0x10u;
	data = g_esp;
	receiver = esi;
	sender = 0u;
	message_id = 0xFFF9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
	eax = esi;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Ends a MaintainDistSteering when the entity is within a radius of its point and all but stopped,
   zeroing its turn, forward, sideways and jetpack controls. */
uint32_t MaintainDistSteeringCheckArrived(uint32_t entity, uint32_t steering_handle, uint32_t object, uint32_t distance)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, kind = 0;
	uint32_t stack = 0, saved_eax = 0, stack_1FFFF4 = 0;
	double t1 = 0;

	stack_1FFFF4 = distance;
	if (!(FLOAT_AT(EntitySpec_radius(Entity_spec(entity))) > x87_float(stack_1FFFF4)))
	{
		eax = 0u;
		return eax;
	}
	eax = entity + 0x14u;
	stack_1FFFF4 = eax;
	saved_eax = eax;
	ebx = saved_eax;
	ecx = stack_1FFFF4;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (!(x87_float(stack) < 0.001f))
	{
		eax = 0u;
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	Entity_turn_BITS(entity) = 0u;
	Entity_control_forward_BITS(entity) = 0u;
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	kind = 0u;
	SteeringFinish(steering_handle, object, kind, arg3, destroy, &ignored, &ignored_2);
	eax = 1u;
	return eax;
}

/* The MaintainDistSteering's update: keeps the entity facing the other object (SteeringFaceTarget) and
   takes it to its point by turn_side: 0 drives forward or back to it, 1 or -1 strafes; ends on arrival. */
uint32_t MaintainDistSteeringUpdate(uint32_t entry, uint32_t object)
{
	uint32_t angle_error = 0, angular_velocity = 0, arg3 = 0, destroy = 0, distance = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, steering_handle = 0, target_handle = 0, turn_amount = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = entry;
	stack_1FFFFC = object;
	ebp = MEM32(stack_200000);
	edi = stack_1FFFFC;
	eax = MEM32(edi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack_1FFFFC = esi + 8u;
	stack_24 = edi + 0x10u;
	stack_200000 = g_esp + 0xCu;
	ebx = stack_24;
	ecx = stack_1FFFFC;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ecx = g_esp + 0xCu;
	vector = ecx;
	MEM32(g_esp + 0x10u) = 0u;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &f0);
	stack_200000 = float_to_bits((float)f0);
	distance = stack_200000;
	object = edi;
	steering_handle = ebp;
	entity_2 = esi;
	eax = MaintainDistSteeringCheckArrived(entity_2, steering_handle, object, distance);
	if (eax == 0u)
	{
		eax = MEM32(edi + 0x1Cu);
		if (eax != 0u)
		{
			if (eax == 1u)
			{
				MEM32(esi + 0x24u) = MEM32(edi + 0xCu);
				MEM32(esi + 0x20u) = 0u;
				target_handle = MEM32(edi + 8u);
				entity_handle = MEM32(edi);
				eax = SteeringFaceTarget(ebp, entity_handle, target_handle);
				g_esp = g_esp + 0x18u;
				return eax;
			}
			if (eax != 0xFFFFFFFFu)
			{
				MEM32(esi + 0x20u) = 0u;
				target_handle = MEM32(edi + 8u);
				entity_handle = MEM32(edi);
				eax = SteeringFaceTarget(ebp, entity_handle, target_handle);
				g_esp = g_esp + 0x18u;
				return eax;
			}
			MEMF(esi + 0x24u) = (float)x87_round(FLOAT_AT(edi + 0xCu) * -1.0);
			MEM32(esi + 0x20u) = 0u;
			target_handle = MEM32(edi + 8u);
			entity_handle = MEM32(edi);
			eax = SteeringFaceTarget(ebp, entity_handle, target_handle);
			g_esp = g_esp + 0x18u;
			return eax;
		}
		MEM32(g_esp) = MEM32(esi + 0x38u);
		MEM32(g_esp + 4u) = MEM32(esi + 0x44u);
		MEM32(g_esp + 8u) = MEM32(esi + 0x50u);
		stack_1FFFFC = esi + 0x14u;
		stack_24 = g_esp;
		ebx = stack_24;
		ecx = stack_1FFFFC;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_1C = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		stack_1FFFFC = g_esp + 0xCu;
		stack_24 = g_esp;
		ebx = stack_24;
		ecx = stack_1FFFFC;
		t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		turn_amount = MEM32(edi + 0xCu);
		angle_error = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_200000)));
		angular_velocity = stack_1C;
		entity = esi;
		EntityComputeForwardDrive(entity, angular_velocity, angle_error, turn_amount);
		target_handle = MEM32(edi + 8u);
		entity_handle = MEM32(edi);
		eax = SteeringFaceTarget(ebp, entity_handle, target_handle);
		g_esp = g_esp + 0x18u;
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = 0u;
	object = edi;
	steering_handle = ebp;
	SteeringFinish(steering_handle, object, kind, arg3, destroy, &eax, &ignored);
	g_esp = g_esp + 0x18u;
	return eax;
}

/* The MaintainDistSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MaintainDistSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, game_object_entry = 0, id = 0, maintain_dist_steering = 0, maintain_dist_steering_2 = 0, slot = 0, state_2 = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			eax = 0u;
			return eax;
		}
		id = GameObjectMessage_id(message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			maintain_dist_steering = object;
			MaintainDistSteeringPickPoint(maintain_dist_steering);
			GameObjectEntry_timer(game_object_entry) = 5;
			eax = 1u;
			return eax;
		}
		GameObjectEntry_update(game_object_entry) = 0xD6CE0u;
		maintain_dist_steering = object;
		MaintainDistSteeringPickPoint(maintain_dist_steering);
		GameObjectEntry_timer(game_object_entry) = 5;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		maintain_dist_steering_2 = object;
		data_2 = data;
		MaintainDistSteeringInit(game_object_entry, maintain_dist_steering_2, data_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 0u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(MaintainDistSteeringType_VA) = 0xD6E80u;
	GameObjectFamily_types(family)[9] = MaintainDistSteeringType_VA;
}

/* As a FollowPathSteering ends: destroys the MoveToPointSteering it made, clears the entity's
   move_steering and its own update. */
void FollowPathSteeringDestroy(uint32_t object, uint32_t entry)
{
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, slot = 0, steering = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	EntityGetAI(entity_2);
	handle = MEM32(object + 8u);
	GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	slot = 0u;
	steering = object;
	MEM32(object + 8u) = 0u;
	SteeringClearEntitySlot(steering, slot);
	MEM32(saved_entry + 8u) = 0u;
}

/* Destroys the steering whose handle it is given and creates a FollowPathSteering (GameObject family 10,
   type 14), returning its handle. */
uint32_t FollowPathSteeringReplace(uint32_t old_handle, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, family = 0, follow_path_steering_start = 0, follow_path_steering_start_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, start_data_size = 0, type = 0;
	uint32_t saved_old_handle = 0;

	saved_old_handle = old_handle;
	follow_path_steering_start = data;
	entity_handle = Steering_entity_handle(follow_path_steering_start);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	handle = saved_old_handle;
	GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	start_data_size = 0x3Cu;
	follow_path_steering_start_2 = follow_path_steering_start;
	type = 0xEu;
	family = 0xAu;
	GameObjectCreate(family, type, follow_path_steering_start_2, start_data_size, &eax, &ignored, &ignored_2);
	return eax;
}

/* Sets up a FollowPathSteering from its start: measures the path's segments, picks the one to begin on
   (the nearest when -1) and how many to go, and sends the entity to its first point
   (FollowPathSteeringMoveToPoint); gives up with no entity or path. */
void FollowPathSteeringInit(uint32_t data, uint32_t object, uint32_t steering_handle)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, entity_handle_3 = 0, flags = 0, follow_handle = 0, follow_path_steering = 0, follow_path_steering_2 = 0, follow_path_steering_start = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, linked_object = 0, object_2 = 0, path = 0, path_2 = 0, point_count = 0, position = 0, steering_handle_2 = 0;
	uint32_t saved_steering_handle = 0;
	uint32_t t1 = 0, t4 = 0, t7 = 0, t8 = 0;
	double f1 = 0, t2 = 0, t3 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x34u;
	saved_steering_handle = steering_handle;
	follow_path_steering_start = data;
	entity_handle_2 = Steering_entity_handle(follow_path_steering_start);
	follow_path_steering = object;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		entity_handle_3 = entity_handle_2;
		GameObjectFromHandle(entity_handle_3, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	MEM32(g_esp) = entity;
	linked_object = FollowPathSteeringStart_linked_object(follow_path_steering_start);
	if (linked_object != ecx)
	{
		handle = linked_object;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (MEM32(g_esp) == 0u)
	{
		destroy = 1u;
		arg3 = 0u;
		kind = 0u;
		follow_path_steering_2 = follow_path_steering;
		steering_handle_2 = saved_steering_handle;
		SteeringFinish(steering_handle_2, follow_path_steering_2, kind, arg3, destroy, &ignored_3, &ignored);
		g_esp = g_esp + 0x34u;
		return;
	}
	path_2 = FollowPathSteeringStart_path(follow_path_steering_start);
	if (path_2 == 0u || PathPointList_points(path_2) == 0u)
	{
		destroy = 1u;
		arg3 = 0u;
		kind = 0u;
		follow_path_steering_2 = follow_path_steering;
		steering_handle_2 = saved_steering_handle;
		SteeringFinish(steering_handle_2, follow_path_steering_2, kind, arg3, destroy, &ignored_3, &ignored);
		g_esp = g_esp + 0x34u;
		return;
	}
	if (eax != 0u || FollowPathSteeringStart_linked_object(follow_path_steering_start) == 0u)
	{
		Steering_entity_handle(follow_path_steering) = Steering_entity_handle(follow_path_steering_start);
		Steering_redirect(follow_path_steering) = Steering_redirect(follow_path_steering_start);
		FollowPathSteering_flags(follow_path_steering) = FollowPathSteeringStart_flags(follow_path_steering_start) | 0x18u;
		FollowPathSteering_path(follow_path_steering) = FollowPathSteeringStart_path(follow_path_steering_start);
		FollowPathSteering_segment(follow_path_steering) = FollowPathSteeringStart_segment(follow_path_steering_start);
		FollowPathSteering_steps(follow_path_steering) = FollowPathSteeringStart_steps(follow_path_steering_start);
		FollowPathSteering_direction(follow_path_steering) = FollowPathSteeringStart_direction(follow_path_steering_start);
		FollowPathSteering_linked_object(follow_path_steering) = FollowPathSteeringStart_linked_object(follow_path_steering_start);
		MEM32(follow_path_steering + 0x38u) = MEM32(follow_path_steering_start + 0x8u);
		FollowPathSteering_avoidance_weight_BITS(follow_path_steering) = FollowPathSteeringStart_avoidance_weight_BITS(follow_path_steering_start);
		MEM32(follow_path_steering + 0x40u) = MEM32(follow_path_steering_start + 0x10u);
		MEM32(follow_path_steering + 0x44u) = MEM32(follow_path_steering_start + 0x14u);
		MEM32(follow_path_steering + 0x4Cu) = MEM32(follow_path_steering_start + 0x30u);
		FollowPathSteering_speed_BITS(follow_path_steering) = FollowPathSteeringStart_speed_BITS(follow_path_steering_start);
		if (((FollowPathSteering_flags(follow_path_steering) >> 8) & 0x40u) == 0u)
			MEM32(g_esp + 0x10u) = 0u;
		else
		{
			t1 = FollowPathSteering_steps(follow_path_steering);
			MEM32(g_esp + 0x10u) = 1u;
			if (t1 != 0xFFFFFFFFu)
				MEM32(g_esp + 0x10u) = 0u;
		}
		path = FollowPathSteering_path(follow_path_steering);
		point_count = PathPointList_point_count(path);
		edx = PathPointList_points(path);
		ebx = point_count - 1u;
		MEM32(g_esp + 8u) = edx;
		MEM32(g_esp + 0xCu) = ebx;
		if ((int32_t)ebx > 0)
		{
			MEM32(g_esp + 0x14u) = g_esp + 0x28u;
			MEM32(g_esp + 0x20u) = g_esp + 0x28u;
			MEM32(g_esp + 4u) = ebx;
			edx += 0x1Cu;
			do
			{
				MEM32(g_esp + 0x18u) = edx - 0x1Cu;
				MEM32(g_esp + 0x1Cu) = edx + 4u;
				ebx = MEM32(g_esp + 0x1Cu);
				ecx = MEM32(g_esp + 0x18u);
				eax = MEM32(g_esp + 0x14u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t2;
				ebx = MEM32(g_esp + 0x20u);
				t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
				MEMF(g_esp + 0x24u) = (float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
				eax = MEM32(g_esp + 4u);
				MEM32(edx) = MEM32(g_esp + 0x24u);
				t4 = eax;
				MEM32(g_esp + 4u) = t4 - 1u;
				edx += 0x20u;
			} while (t4 != 1u);
			ebx = MEM32(g_esp + 0xCu);
			edx = MEM32(g_esp + 8u);
		}
		if (((FollowPathSteering_flags(follow_path_steering) >> 8) & 0x20u) != 0u)
		{
			edx += point_count << 5;
			MEM32(g_esp + 0x20u) = edx - 0x20u;
			MEM32(g_esp + 0x24u) = g_esp + 0x28u;
			ebx = MEM32(g_esp + 8u);
			ecx = MEM32(g_esp + 0x20u);
			eax = MEM32(g_esp + 0x24u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t5;
			MEM32(g_esp + 0x24u) = g_esp + 0x28u;
			ebx = MEM32(g_esp + 0x24u);
			t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
			MEMF(g_esp + 0x20u) = (float)x87_round(sqrt(x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
			ebx = MEM32(g_esp + 0xCu);
			MEM32(edx - 4u) = MEM32(g_esp + 0x20u);
		}
		flags = FollowPathSteering_flags(follow_path_steering);
		FollowPathSteering_flag_2(follow_path_steering) = flags & 2u;
		FollowPathSteering_flag_4(follow_path_steering) = flags & 4u;
		FollowPathSteering_flags(follow_path_steering) = flags & ~6u;
		if (point_count == 1u)
			FollowPathSteering_segment(follow_path_steering) = 0;
		if ((uint32_t)FollowPathSteering_segment(follow_path_steering) == 0xFFFFFFFFu)
		{
			position = MEM32(g_esp) + 8u;
			FollowPathSteeringFindNearestSegment(position, &eax, &follow_path_steering);
			MEM32(follow_path_steering + 0x14u) = eax;
		}
		eax = MEM32(follow_path_steering + 0x14u);
		MEM32(follow_path_steering + 0x2Cu) = eax;
		if ((int32_t)eax < 0)
		{
			destroy = 1u;
			arg3 = 0u;
			kind = 0u;
			object_2 = follow_path_steering;
			steering_handle_2 = saved_steering_handle;
			SteeringFinish(steering_handle_2, object_2, kind, arg3, destroy, &ignored_3, &ignored);
			g_esp = g_esp + 0x34u;
			return;
		}
		t7 = eax - ebx;
		overflow = x86_overflow_sub32(eax, ebx, 0u);
		zero = t7 == 0u;
		negative = t7 >> 31;
		if (((negative ^ overflow) | zero) == 0u || MEM32(follow_path_steering + 0x10u) == 0u)
		{
			destroy = 1u;
			arg3 = 0u;
			kind = 0u;
			object_2 = follow_path_steering;
			steering_handle_2 = saved_steering_handle;
			SteeringFinish(steering_handle_2, object_2, kind, arg3, destroy, &ignored_3, &ignored);
			g_esp = g_esp + 0x34u;
			return;
		}
		t8 = MEM32(follow_path_steering + 0xCu) & 0x2000u;
		MEM32(g_esp + 0x24u) = t8;
		if (t8 == 0u)
		{
			ecx = MEM32(follow_path_steering + 0x1Cu);
			if (ecx != 0xFFFFFFFFu)
			{
				ecx = MEM32(follow_path_steering + 0x20u) * ecx + eax;
				if ((int32_t)ecx <= (int32_t)ebx)
				{
					if ((int32_t)ecx < 0)
						MEM32(follow_path_steering + 0x1Cu) = eax;
				}
				else
					MEM32(follow_path_steering + 0x1Cu) = point_count - eax - 1u;
			}
			else
			{
				ecx = MEM32(follow_path_steering + 0x20u);
				if ((int32_t)ecx <= 0)
				{
					overflow = 0u;
					negative = ecx >> 31;
					MEM32(follow_path_steering + 0x1Cu) = (((negative ^ overflow) == 0u) - 1u) & eax;
				}
				else
					MEM32(follow_path_steering + 0x1Cu) = point_count - eax - 1u;
			}
		}
		if (MEM32(g_esp + 0x10u) == 0u)
			MEM32(follow_path_steering + 0x18u) = MEM32(follow_path_steering + 0x1Cu);
		else
			MEM32(follow_path_steering + 0x18u) = ebx;
		if (MEM32(follow_path_steering + 0x18u) == 0u)
			MEM32(follow_path_steering + 0x20u) = 0u;
		if (MEM32(g_esp + 0x24u) != 0u || ((MEM32(follow_path_steering + 0xCu) >> 8) & 0x40u) != 0u)
			ecx = 1u;
		else
			ecx = 0u;
		MEM32(follow_path_steering + 0x30u) = ecx;
		if ((int32_t)MEM32(follow_path_steering + 0x20u) >= 0)
		{
			entity_handle = Steering_entity_handle(follow_path_steering_start);
			if (entity_handle != GameObjectLastHandle)
			{
				entity_handle_3 = entity_handle;
				GameObjectFromHandle(entity_handle_3, &entity, &ignored, &ignored_2);
			}
			else
				entity = GameObjectLastObject;
			entity_3 = entity;
			follow_handle = saved_steering_handle;
			eax = MEM32(follow_path_steering + 0x14u);
			FollowPathSteeringMoveToPoint(eax, follow_handle, entity_3);
			g_esp = g_esp + 0x34u;
			return;
		}
		MEM32(follow_path_steering + 0x2Cu) = eax + 1u;
		entity_handle = Steering_entity_handle(follow_path_steering_start);
		if (entity_handle != GameObjectLastHandle)
		{
			entity_handle_3 = entity_handle;
			GameObjectFromHandle(entity_handle_3, &entity, &ignored, &ignored_2);
			entity_2 = entity;
		}
		else
			entity_2 = GameObjectLastObject;
		entity_3 = entity_2;
		follow_handle = saved_steering_handle;
		eax = MEM32(follow_path_steering + 0x14u) + 1u;
		FollowPathSteeringMoveToPoint(eax, follow_handle, entity_3);
		g_esp = g_esp + 0x34u;
		return;
	}
	destroy = 1u;
	arg3 = 0u;
	kind = 0u;
	object_2 = follow_path_steering;
	steering_handle_2 = saved_steering_handle;
	SteeringFinish(steering_handle_2, object_2, kind, arg3, destroy, &ignored_3, &ignored);
	g_esp = g_esp + 0x34u;
}

/* The FollowPathSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FollowPathSteering_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t control_handle = 0, data_2 = 0, data_3 = 0, eax = 0, ecx = 0, follow_path_steering = 0, follow_path_steering_2 = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, sender = 0, sender_2 = 0, steering_handle = 0, time_2 = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id == 0xFFFAu)
		{
			follow_path_steering_2 = object;
			game_object_entry_2 = game_object_entry;
			FollowPathSteeringDestroy(follow_path_steering_2, game_object_entry_2);
			eax = 1u;
			return eax;
		}
		if (id != 0xF005u)
		{
			eax = 0u;
			return eax;
		}
		follow_path_steering_2 = object;
		sender_2 = sender;
		ecx = saved_data;
		time_2 = time;
		data_3 = ecx;
		control_handle = handle;
		game_object_entry_2 = game_object_entry;
		FollowPathSteeringOnArrival(ecx, ebx, ebp, follow_path_steering_2, handle, game_object_entry_2, control_handle, data_3, time_2, sender_2);
		eax = 1u;
		return eax;
	}
	follow_path_steering = object;
	steering_handle = handle;
	data_2 = data;
	FollowPathSteeringInit(data_2, follow_path_steering, steering_handle);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(FollowPathSteeringType_VA) = 0xF3C20u;
	GameObjectFamily_types(family)[14] = FollowPathSteeringType_VA;
}

/* Destroys an entity's move steering and makes a LandingSteering from the start given, when the entity
   exists; hands back its handle. */
uint32_t LandingSteeringReplace(uint32_t steering_handle, uint32_t data)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, landing_steering_start = 0, landing_steering_start_2 = 0, start_data_size = 0, type = 0;
	uint32_t saved_steering_handle = 0;

	saved_steering_handle = steering_handle;
	landing_steering_start = data;
	entity_handle = Steering_entity_handle(landing_steering_start);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return entity;
	handle = saved_steering_handle;
	GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	start_data_size = 0x1Cu;
	landing_steering_start_2 = landing_steering_start;
	type = 0x10u;
	family = 0xAu;
	GameObjectCreate(family, type, landing_steering_start_2, start_data_size, &eax, &ignored, &ignored_2);
	return eax;
}

/* Whether a LandingSteering has arrived (on its point and all but stopped): stops the entity, reports it
   once (SteeringFinish) and, without flag 8, ends the steering. */
uint32_t LandingSteeringCheckTargetReached(uint32_t entity, uint32_t object, uint32_t steering_handle)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, kind = 0, landing_steering = 0, vector = 0, walks = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, saved_steering_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	saved_steering_handle = steering_handle;
	stack_14 = entity + 8u;
	stack = object + 0xCu;
	stack_18 = g_esp;
	ebx = stack;
	ecx = stack_14;
	eax = stack_18;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	walks = EntitySpec_walks(Entity_spec(entity));
	ebp = 0u;
	if (MEM32(walks) != 0u)
		MEM32(g_esp + 4u) = ebp;
	vector = g_esp;
	VectorNormalize(walks, vector, &ignored, &ebx, &ebp, &f0);
	if (f0 < 0.05f || LandingSteering_arrive_now(object) != ebp)
	{
		edx = entity + 0x14u;
		stack = edx;
		stack_14 = edx;
		ebx = stack_14;
		ecx = stack;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_18 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (!(x87_float(stack_18) < 4.0))
		{
			LandingSteering_arrived(object) = ebp;
			eax = 0u;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		MEM32(edx) = ebp;
		Entity_velocity_BITS(entity)[1] = ebp;
		Entity_velocity_BITS(entity)[2] = ebp;
		if (LandingSteering_arrived(object) == ebp)
		{
			destroy = ~(LandingSteering_flags(object) >> 3) & 1u;
			arg3 = 1u;
			kind = ebp;
			landing_steering = object;
			steering_handle = saved_steering_handle;
			SteeringFinish(steering_handle, landing_steering, kind, arg3, destroy, &ignored, &ignored_2);
		}
		LandingSteering_arrive_now(object) = ebp;
		LandingSteering_arrived(object) = 1u;
		eax = 1u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	LandingSteering_arrived(object) = ebp;
	eax = 0u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The LandingSteering's update: until it arrives, eases the entity's velocity toward the point, at speed
   times its top vertical speed and slower as it nears, and sets its forward, sideways and jetpack
   controls to match. */
uint32_t LandingSteeringUpdate(uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_handle = 0, entity_spec = 0, fraction = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, landing_steering = 0, landing_steering_2 = 0, out = 0, speed_backward = 0, steering_handle = 0, to = 0, vector = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x3Cu;
	stack_200000 = entry;
	stack_1FFFFC = object;
	landing_steering = stack_1FFFFC;
	edi = MEM32(stack_200000);
	entity_spec = Steering_entity_handle(landing_steering);
	if (entity_spec != GameObjectLastHandle)
	{
		entity_handle = entity_spec;
		GameObjectFromHandle(entity_handle, &entity_spec, &ignored, &ignored_2);
		entity = entity_spec;
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		steering_handle = edi;
		landing_steering_2 = landing_steering;
		entity_spec = LandingSteeringCheckTargetReached(entity, landing_steering_2, steering_handle);
		if (entity_spec != 0u)
		{
			g_esp = g_esp + 0x3Cu;
			return entity_spec;
		}
		stack_1FFFFC = entity + 8u;
		stack_48 = landing_steering + 0xCu;
		stack_200000 = g_esp + 0xCu;
		ebx = stack_48;
		ecx = stack_1FFFFC;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ecx = g_esp + 0xCu;
		vector = ecx;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &landing_steering, &f0);
		stack_200000 = float_to_bits((float)f0);
		f0 = x87_round(f0 * 0.025f);
		if (f0 > FLOAT_AT(landing_steering + 0x18u))
			f0 = FLOAT_AT(landing_steering + 0x18u);
		stack_44 = g_esp + 0xCu;
		stack_1FFFFC = float_to_bits((float)x87_round(FLOAT_AT(EntitySpec_speed_vertical(Entity_spec(entity))) * f0));
		stack_48 = g_esp;
		ebx = stack_44;
		eax = stack_48;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC));
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		edi = entity + 0x14u;
		stack_1FFFFC = edi;
		ebx = stack_1FFFFC;
		t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
		stack_44 = float_to_bits((float)x87_round(sqrt(x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
		if (x87_float(stack_200000) < 4e+01 || fabs(x87_round(x87_float(stack_44) - x87_round(FLOAT_AT(EntitySpec_speed_vertical(Entity_spec(entity))) * FLOAT_AT(landing_steering + 0x18u)))) < 0.02f)
		{
			MEM32(edi) = MEM32(g_esp);
			Entity_velocity_BITS(entity)[1] = MEM32(g_esp + 4u);
			Entity_velocity_BITS(entity)[2] = MEM32(g_esp + 8u);
		}
		else
		{
			fraction = 0x3D99999Au;
			to = g_esp;
			from = edi;
			out = edi;
			VectorLerp(out, from, to, fraction);
		}
		MEM32(g_esp + 0x18u) = Entity_orientation_BITS(entity)[0];
		MEM32(g_esp + 0x1Cu) = Entity_orientation_BITS(entity)[3];
		MEM32(g_esp + 0x20u) = Entity_orientation_BITS(entity)[6];
		MEM32(g_esp + 0x24u) = Entity_orientation_BITS(entity)[1];
		MEM32(g_esp + 0x28u) = Entity_orientation_BITS(entity)[4];
		MEM32(g_esp + 0x2Cu) = Entity_orientation_BITS(entity)[7];
		MEM32(g_esp + 0x30u) = Entity_orientation_BITS(entity)[2];
		MEM32(g_esp + 0x34u) = Entity_orientation_BITS(entity)[5];
		MEM32(g_esp + 0x38u) = Entity_orientation_BITS(entity)[8];
		stack_1FFFFC = edi;
		stack_44 = g_esp + 0x30u;
		ebx = stack_44;
		ecx = stack_1FFFFC;
		t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_200000 = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		stack_1FFFFC = edi;
		stack_44 = g_esp + 0x18u;
		ebx = stack_44;
		ecx = stack_1FFFFC;
		t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_48 = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		stack_1FFFFC = edi;
		stack_44 = g_esp + 0x24u;
		ebx = stack_44;
		ecx = stack_1FFFFC;
		t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack = float_to_bits((float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (x87_float(stack_200000) > 0.0f)
		{
			Entity_control_forward(entity) = (float)x87_round(x87_float(stack_200000) / FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity))));
			entity_spec = Entity_spec(entity);
			Entity_control_sideways(entity) = (float)x87_round(x87_float(stack_48) / FLOAT_AT(EntitySpec_speed_sideways(entity_spec)));
			Entity_control_jetpack(entity) = (float)x87_round(x87_float(stack) / FLOAT_AT(EntitySpec_speed_vertical(entity_spec)));
			g_esp = g_esp + 0x3Cu;
			return entity_spec;
		}
		if (!(x87_float(stack_200000) < 0.0f))
		{
			Entity_control_forward_BITS(entity) = 0u;
			entity_spec = Entity_spec(entity);
			Entity_control_sideways(entity) = (float)x87_round(x87_float(stack_48) / FLOAT_AT(EntitySpec_speed_sideways(entity_spec)));
			Entity_control_jetpack(entity) = (float)x87_round(x87_float(stack) / FLOAT_AT(EntitySpec_speed_vertical(entity_spec)));
			g_esp = g_esp + 0x3Cu;
			return entity_spec;
		}
		speed_backward = EntitySpec_speed_backward(Entity_spec(entity));
		if (!(FLOAT_AT(speed_backward) > 0.0f))
		{
			Entity_control_forward_BITS(entity) = 0u;
			entity_spec = Entity_spec(entity);
			Entity_control_sideways(entity) = (float)x87_round(x87_float(stack_48) / FLOAT_AT(EntitySpec_speed_sideways(entity_spec)));
			Entity_control_jetpack(entity) = (float)x87_round(x87_float(stack) / FLOAT_AT(EntitySpec_speed_vertical(entity_spec)));
			g_esp = g_esp + 0x3Cu;
			return entity_spec;
		}
		Entity_control_forward(entity) = (float)x87_round(x87_float(stack_200000) / FLOAT_AT(speed_backward));
		entity_spec = Entity_spec(entity);
		Entity_control_sideways(entity) = (float)x87_round(x87_float(stack_48) / FLOAT_AT(EntitySpec_speed_sideways(entity_spec)));
		Entity_control_jetpack(entity) = (float)x87_round(x87_float(stack) / FLOAT_AT(EntitySpec_speed_vertical(entity_spec)));
		g_esp = g_esp + 0x3Cu;
		return entity_spec;
	}
	g_esp = g_esp + 0x3Cu;
	return entity_spec;
}

/* Sets up a LandingSteering from its LandingSteeringStart, not yet arrived, and installs
   LandingSteeringUpdate. */
void LandingSteeringInit(uint32_t object, uint32_t data, uint32_t entry)
{
	uint32_t entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &ignored, &ignored_2, &ignored_3);
	}
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	LandingSteering_flags(object) = LandingSteeringStart_flags(data);
	LandingSteering_point_BITS(object)[0] = LandingSteeringStart_point_BITS(data)[0];
	LandingSteering_point_BITS(object)[1] = LandingSteeringStart_point_BITS(data)[1];
	LandingSteering_point_BITS(object)[2] = LandingSteeringStart_point_BITS(data)[2];
	LandingSteering_speed_BITS(object) = LandingSteeringStart_speed_BITS(data);
	LandingSteering_arrive_now(object) = 0u;
	LandingSteering_arrived(object) = 0u;
	MEM32(saved_entry + 8u) = 0xF5700u;
}

/* The LandingSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LandingSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, id = 0, landing_steering = 0, slot = 0;

	game_object_entry = entry;
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			eax = 0u;
			return eax;
		}
		GameObjectEntry_update(game_object_entry) = 0u;
		slot = 0u;
		SteeringClearEntitySlot(object, slot);
		eax = 1u;
		return eax;
	}
	landing_steering = object;
	data_2 = data;
	game_object_entry_2 = game_object_entry;
	LandingSteeringInit(landing_steering, data_2, game_object_entry_2);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(LandingSteeringType_VA) = 0xF5A10u;
	GameObjectFamily_types(family)[16] = LandingSteeringType_VA;
}

/* Each tick sets the entity's velocity to the one that takes it to the point at its offset from the
   other object in one frame (30.30303 a second), or ends itself with a message when either is gone. */
uint32_t AttachToObjectSteeringUpdate(uint32_t entry, uint32_t steering)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, matrix = 0, object = 0, out = 0, steering_handle = 0, vector = 0;
	uint32_t stack = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = entry;
	stack_1FFFFC = steering;
	ebx = stack_1FFFFC;
	ebp = MEM32(stack_200000);
	eax = MEM32(ebx);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = MEM32(ebx + 0x10u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (edi == 0u || esi == 0u)
	{
		destroy = 1u;
		arg3 = 0u;
		kind = 0u;
		object = ebx;
		steering_handle = ebp;
		SteeringFinish(steering_handle, object, kind, arg3, destroy, &eax, &ignored);
		g_esp = g_esp + 0x24u;
		return eax;
	}
	vector = ebx + 0x14u;
	matrix = esi + 0x30u;
	out = g_esp + 0x18u;
	Matrix3x3MultiplyVector(out, matrix, vector);
	stack_1FFFFC = g_esp + 0x18u;
	stack = esi + 8u;
	stack_200000 = g_esp;
	ebx = stack;
	ecx = stack_1FFFFC;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_1FFFFC = edi + 8u;
	stack = g_esp;
	stack_200000 = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_1FFFFC;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	stack = g_esp + 0xCu;
	stack_1FFFFC = edi + 0x14u;
	ebx = stack;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x41F26C9Bu));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x41F26C9Bu));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x41F26C9Bu));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Puts the entity at the offset from the other object (the offset turned by its matrix, plus its point)
   and installs the update that keeps it there; ends itself when either is gone. */
void AttachToObjectSteeringInit(uint32_t data, uint32_t object, uint32_t entry, uint32_t steering_handle)
{
	uint32_t arg3 = 0, attach_to_object_steering = 0, destroy = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, matrix = 0, other = 0, out = 0, steering_handle_2 = 0, vector = 0, vector_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, saved_steering_handle = 0, saved_entry = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry = entry;
	saved_steering_handle = steering_handle;
	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = AttachToObjectSteeringStart_other(data);
	if (other != GameObjectLastHandle)
	{
		entity_handle_2 = other;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (entity_2 == 0u || entity_3 == 0u)
	{
		destroy = 1u;
		arg3 = 0u;
		kind = 0u;
		attach_to_object_steering = object;
		steering_handle_2 = saved_steering_handle;
		SteeringFinish(steering_handle_2, attach_to_object_steering, kind, arg3, destroy, &ignored_3, &ignored);
		g_esp = g_esp + 0x18u;
		return;
	}
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	AttachToObjectSteering_flags(object) = AttachToObjectSteeringStart_flags(data) | 8u;
	AttachToObjectSteering_other(object) = AttachToObjectSteeringStart_other(data);
	eax = object + 0x14u;
	MEM32(eax) = AttachToObjectSteeringStart_offset_BITS(data)[0];
	AttachToObjectSteering_offset_BITS(object)[1] = AttachToObjectSteeringStart_offset_BITS(data)[1];
	vector_2 = eax;
	matrix = entity_3 + 0x30u;
	out = g_esp + 0xCu;
	AttachToObjectSteering_offset_BITS(object)[2] = AttachToObjectSteeringStart_offset_BITS(data)[2];
	Matrix3x3MultiplyVector(out, matrix, vector_2);
	stack = g_esp + 0xCu;
	stack_1C = entity_3 + 8u;
	stack_24 = g_esp + 0xCu;
	ebx = stack_1C;
	ecx = stack;
	eax = stack_24;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = entity_2 + 8u;
	MEM32(eax) = MEM32(g_esp + 0xCu);
	Entity_position_BITS(entity_2)[1] = MEM32(g_esp + 0x10u);
	Entity_position_BITS(entity_2)[2] = MEM32(g_esp + 0x14u);
	if ((MEM8(AttachToObjectSteering_flags_VA(object)) & 0x10u) != 0u)
	{
		stack = eax;
		stack_24 = g_esp + 0xCu;
		stack_1C = g_esp;
		ebx = stack_24;
		ecx = stack;
		eax = stack_1C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ecx = g_esp;
		vector = ecx;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &entity_2, &ignored64);
		stack_24 = g_esp;
		stack_1C = float_to_bits((float)x87_round(FLOAT_AT(data + 0x2Cu) * 1e+01));
		stack = g_esp;
		ebx = stack_24;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1C));
		t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1C));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1C));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
	}
	MEM32(saved_entry + 8u) = 0xFE0A0u;
	g_esp = g_esp + 0x18u;
}

/* The AttachToObjectSteering type's state machine: 0xFFF9 puts the entity at its offset
   (AttachToObjectSteeringInit), 0xFFFA destroys its move and clears its slot, 0xF005 passes a message
   on. */
uint32_t AttachToObjectSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t arg3 = 0, data_2 = 0, destroy = 0, eax = 0, edx = 0, game_object_entry = 0, game_object_entry_2 = 0, handle = 0, handle_2 = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, object_2 = 0, object_3 = 0, slot = 0, steering_handle = 0, steering_handle_2 = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
		{
			eax = 1u;
			return eax;
		}
		if (id != 0xFFFAu)
		{
			if (id != 0xF005u)
			{
				eax = 0u;
				return eax;
			}
			edx = MEM32(data + 4u);
			destroy = 0u;
			arg3 = edx;
			kind = 0u;
			steering_handle_2 = handle;
			SteeringFinish(steering_handle_2, object, kind, arg3, destroy, &ignored, &ignored_2);
			eax = 1u;
			return eax;
		}
		object_3 = object;
		GameObjectEntry_update(game_object_entry) = 0u;
		handle_2 = MEM32(object_3 + 8u);
		GameObjectDestroy(handle_2, &ignored, &ignored_2, &ignored_3);
		slot = 0u;
		object = object_3;
		MEM32(object_3 + 8u) = 0u;
		SteeringClearEntitySlot(object, slot);
		eax = 1u;
		return eax;
	}
	data_2 = data;
	steering_handle = handle;
	object_2 = saved_object;
	game_object_entry_2 = game_object_entry;
	AttachToObjectSteeringInit(data_2, object_2, game_object_entry_2, steering_handle);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(AttachToObjectSteeringType_VA) = 0xFE3B0u;
	GameObjectFamily_types(family)[15] = AttachToObjectSteeringType_VA;
}

/* Copies a FollowWithinRangeSteering's four words (the entity, the other object and the distance) and
   clears its point and its move. */
void FollowWithinRangeSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t eax = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, other = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &ignored, &ignored_2, &ignored_3);
	}
	other = FollowWithinRangeSteeringStart_other(data);
	if (other != GameObjectLastHandle)
	{
		handle = other;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	FollowWithinRangeSteering_other(object) = FollowWithinRangeSteeringStart_other(data);
	FollowWithinRangeSteering_distance_BITS(object) = FollowWithinRangeSteeringStart_distance_BITS(data);
	FollowWithinRangeSteering_last_point_BITS(object)[0] = 0x7F7FFFFFu;
	FollowWithinRangeSteering_last_point_BITS(object)[1] = 0x7F7FFFFFu;
	FollowWithinRangeSteering_last_point_BITS(object)[2] = 0x7F7FFFFFu;
	FollowWithinRangeSteering_move(object) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Every 500 ms: with the other object gone, ends itself; while it is farther than the distance, makes
   the entity move to the point at that distance from it (LevelBoundsSteeringSet), else stops that move. */
void FollowWithinRangeSteeringUpdate(uint32_t object, uint32_t entry, uint32_t steering_handle)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, entity_handle_3 = 0, follow_within_range_steering = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, input_scale = 0, move = 0, other = 0, point = 0, point_a = 0, point_b = 0, range_scale = 0, redirect = 0, steering_handle_2 = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, saved_steering_handle = 0, saved_entry = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry = entry;
	saved_steering_handle = steering_handle;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = FollowWithinRangeSteering_other(object);
	if (other != GameObjectLastHandle)
	{
		entity_handle_2 = other;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	if (entity != 0u)
	{
		ebp = entity + 8u;
		stack_28 = entity_2 + 8u;
		stack_24 = ebp;
		stack_2C = g_esp + 0xCu;
		ebx = stack_24;
		ecx = stack_28;
		eax = stack_2C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		vector = g_esp + 0xCu;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &f0);
		stack_1C = float_to_bits((float)f0);
		stack_24 = float_to_bits((float)-(double)FollowWithinRangeSteering_distance(object));
		stack = g_esp + 0xCu;
		stack_2C = ebp;
		stack_28 = g_esp;
		ebx = stack;
		ecx = stack_2C;
		eax = stack_28;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_24));
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_24)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_24)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		ebx = object + 0x10u;
		point_b = ebx;
		stack_2C = float_to_bits((float)FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))));
		point_a = g_esp;
		f0 = Vector3DistanceSquared(point_a, point_b);
		if (!(x87_round(x87_float(stack_2C) * x87_float(stack_2C)) < f0))
		{
			MEM32(saved_entry + 0x18u) = 0x1F4u;
			g_esp = g_esp + 0x18u;
			return;
		}
		if (!(x87_float(stack_1C) > (double)FollowWithinRangeSteering_distance(object)))
		{
			move = FollowWithinRangeSteering_move(object);
			GameObjectDestroy(move, &ignored_3, &ignored, &ignored_2);
			FollowWithinRangeSteering_move(object) = 0u;
			Entity_control_forward_BITS(entity_2) = 0u;
			Entity_turn_BITS(entity_2) = 0u;
			MEM32(saved_entry + 0x18u) = 0x1F4u;
			g_esp = g_esp + 0x18u;
			return;
		}
		range_scale = 0u;
		input_scale = 0x3F800000u;
		point = g_esp;
		redirect = saved_steering_handle;
		entity_handle_3 = Steering_entity_handle(object);
		move = FollowWithinRangeSteering_move(object);
		eax = LevelBoundsSteeringSet(move, entity_handle_3, redirect, point, input_scale, range_scale);
		edx = MEM32(g_esp + 4u);
		ecx = MEM32(g_esp);
		FollowWithinRangeSteering_move(object) = eax;
		eax = MEM32(g_esp + 8u);
		MEM32(ebx) = ecx;
		FollowWithinRangeSteering_last_point_BITS(object)[1] = edx;
		FollowWithinRangeSteering_last_point_BITS(object)[2] = eax;
		MEM32(saved_entry + 0x18u) = 0x1F4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	destroy = 1u;
	arg3 = 1u;
	entity_3 = entity;
	follow_within_range_steering = object;
	steering_handle_2 = saved_steering_handle;
	SteeringFinish(steering_handle_2, follow_within_range_steering, entity_3, arg3, destroy, &ignored_3, &ignored);
	g_esp = g_esp + 0x18u;
}

/* The FollowWithinRangeSteering type's state machine: 0xFFF9 copies its data
   (FollowWithinRangeSteeringInit), 0xFFFD or 0xFFFB follows (FollowWithinRangeSteeringUpdate), 0xFFFA
   destroys the move it made and clears its slot. */
uint32_t FollowWithinRangeSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, follow_within_range_steering = 0, follow_within_range_steering_2 = 0, follow_within_range_steering_3 = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move = 0, slot = 0, state_2 = 0, steering_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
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
				follow_within_range_steering = saved_object;
				game_object_entry_2 = game_object_entry;
				FollowWithinRangeSteeringUpdate(follow_within_range_steering, game_object_entry_2, steering_handle);
				eax = 1u;
				return eax;
			}
		}
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		data_2 = data;
		follow_within_range_steering = object;
		FollowWithinRangeSteeringInit(game_object_entry, follow_within_range_steering, data_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	follow_within_range_steering_2 = object;
	move = FollowWithinRangeSteering_move(follow_within_range_steering_2);
	GameObjectDestroy(move, &ignored, &ignored_2, &ignored_3);
	slot = 0u;
	follow_within_range_steering_3 = follow_within_range_steering_2;
	SteeringClearEntitySlot(follow_within_range_steering_3, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(FollowWithinRangeSteeringType_VA) = 0xFE6D0u;
	GameObjectFamily_types(family)[8] = FollowWithinRangeSteeringType_VA;
}

/* Copies a StayAtOffsetSteering's seven words (the entity, the other object, the offset and whether it
   is in the other's frame) and clears its last point and its move. */
void StayAtOffsetSteeringInit(uint32_t entry, uint32_t object, uint32_t data)
{
	uint32_t eax = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, other = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &ignored, &ignored_2, &ignored_3);
	}
	other = StayAtOffsetSteeringStart_other(data);
	if (other != GameObjectLastHandle)
	{
		handle = other;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	StayAtOffsetSteering_other(object) = StayAtOffsetSteeringStart_other(data);
	StayAtOffsetSteering_offset_BITS(object)[0] = StayAtOffsetSteeringStart_offset_BITS(data)[0];
	StayAtOffsetSteering_offset_BITS(object)[1] = StayAtOffsetSteeringStart_offset_BITS(data)[1];
	StayAtOffsetSteering_offset_BITS(object)[2] = StayAtOffsetSteeringStart_offset_BITS(data)[2];
	StayAtOffsetSteering_own_frame(object) = StayAtOffsetSteeringStart_own_frame(data);
	StayAtOffsetSteering_last_point_BITS(object)[0] = 0x7F7FFFFFu;
	StayAtOffsetSteering_last_point_BITS(object)[1] = 0x7F7FFFFFu;
	StayAtOffsetSteering_last_point_BITS(object)[2] = 0x7F7FFFFFu;
	StayAtOffsetSteering_move(object) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Every 500 ms: ends itself with the other object gone, else takes the point at the offset from it (in
   its frame when the flag is set) and, if it moved farther than the entity's radius from the last, makes
   the entity move to it (LevelBoundsSteeringSet). */
void StayAtOffsetSteeringUpdate(uint32_t object, uint32_t entry, uint32_t steering_handle)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, input_scale = 0, move = 0, other = 0, out = 0, point = 0, point_2 = 0, position = 0, range_scale = 0, redirect = 0, rotation = 0, stay_at_offset_steering = 0, steering_handle_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_steering_handle = 0, saved_entry = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry = entry;
	saved_steering_handle = steering_handle;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = StayAtOffsetSteering_other(object);
	if (other != GameObjectLastHandle)
	{
		entity_handle_2 = other;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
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
			stack_24 = object + 0xCu;
			stack = entity + 8u;
			stack_28 = g_esp;
			ebx = stack;
			ecx = stack_24;
			eax = stack_28;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
		}
		else
		{
			position = entity + 8u;
			point_2 = object + 0xCu;
			rotation = entity + 0x30u;
			out = g_esp;
			x86_call(vcTransformPoint_entry, 0x000FE8D1u, 4, out, rotation, point_2, position);
			ignored_2 = g_edx;
		}
		edi = object + 0x1Cu;
		stack_24 = edi;
		stack_28 = g_esp;
		stack = g_esp + 0xCu;
		ebx = stack_28;
		ecx = stack_24;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		stack_28 = float_to_bits((float)FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))));
		stack = g_esp + 0xCu;
		stack_24 = g_esp + 0xCu;
		ebx = stack_24;
		ecx = stack;
		t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_1C = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (x87_round(x87_float(stack_28) * x87_float(stack_28)) < x87_float(stack_1C))
		{
			range_scale = 0u;
			input_scale = 0x3F800000u;
			point = g_esp;
			redirect = saved_steering_handle;
			entity_handle_3 = Steering_entity_handle(object);
			move = StayAtOffsetSteering_move(object);
			eax = LevelBoundsSteeringSet(move, entity_handle_3, redirect, point, input_scale, range_scale);
			ecx = MEM32(g_esp);
			edx = MEM32(g_esp + 4u);
			StayAtOffsetSteering_move(object) = eax;
			eax = MEM32(g_esp + 8u);
			MEM32(edi) = ecx;
			StayAtOffsetSteering_last_point_BITS(object)[1] = edx;
			StayAtOffsetSteering_last_point_BITS(object)[2] = eax;
		}
		MEM32(saved_entry + 0x18u) = 0x1F4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	destroy = 1u;
	arg3 = 1u;
	entity_3 = entity;
	stay_at_offset_steering = object;
	steering_handle_2 = saved_steering_handle;
	SteeringFinish(steering_handle_2, stay_at_offset_steering, entity_3, arg3, destroy, &ignored_3, &ignored);
	g_esp = g_esp + 0x18u;
}

/* The StayAtOffsetSteering type's state machine: 0xFFF9 copies its data (StayAtOffsetSteeringInit),
   0xFFFD or 0xFFFB checks the point (StayAtOffsetSteeringUpdate), 0xFFFA destroys the move it made and
   clears its slot. */
uint32_t StayAtOffsetSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move = 0, slot = 0, state_2 = 0, stay_at_offset_steering = 0, stay_at_offset_steering_2 = 0, stay_at_offset_steering_3 = 0, steering_handle = 0;
	uint32_t saved_object = 0;

	saved_object = object;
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
				stay_at_offset_steering = saved_object;
				game_object_entry_2 = game_object_entry;
				StayAtOffsetSteeringUpdate(stay_at_offset_steering, game_object_entry_2, steering_handle);
				eax = 1u;
				return eax;
			}
		}
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		data_2 = data;
		stay_at_offset_steering = object;
		StayAtOffsetSteeringInit(game_object_entry, stay_at_offset_steering, data_2);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	stay_at_offset_steering_2 = object;
	move = StayAtOffsetSteering_move(stay_at_offset_steering_2);
	GameObjectDestroy(move, &ignored, &ignored_2, &ignored_3);
	slot = 0u;
	stay_at_offset_steering_3 = stay_at_offset_steering_2;
	SteeringClearEntitySlot(stay_at_offset_steering_3, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(StayAtOffsetSteeringType_VA) = 0xFE9F0u;
	GameObjectFamily_types(family)[4] = StayAtOffsetSteeringType_VA;
}

/* Copies a FaceObjectSteering's three words (the entity, the other object) from the message, zeroes the
   entity's input words (+0x20 to +0x2C) and flags it to start. */
void FaceObjectSteeringInit(uint32_t ebx, uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = MEM32(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	Steering_entity_handle(edi) = MEM32(esi);
	Steering_redirect(edi) = MEM32(esi + 4u);
	FaceObjectSteering_other(edi) = MEM32(esi + 8u);
	MEM32(eax + 0x20u) = 0u;
	MEM32(eax + 0x24u) = 0u;
	MEM32(eax + 0x28u) = 0u;
	MEM32(eax + 0x2Cu) = 0u;
	eax = GameObjectEntry_flags(ebx) | 1u;
	GameObjectEntry_next_state(ebx) = 0;
	GameObjectEntry_flags(ebx) = eax;
}

/* Turns the first object towards the second: the vector between their positions as headings, and, when
   it differs beyond the tolerance, EntityComputeYawTurn. FaceObjectSteering, MaintainDistSteering and
   StrafeAttackSteering use it. */
uint32_t SteeringFaceTarget(uint32_t ebp, uint32_t entity_handle, uint32_t target_handle)
{
	uint32_t a = 0, b = 0, direction = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_handle_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_handle = 0, target_yaw = 0, vector = 0, yaw = 0;
	uint32_t stack_1C = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	stack = entity_handle;
	stack_1FFFFC = target_handle;
	edi = stack;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	entity_handle_2 = stack_1FFFFC;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		entity_handle = entity_handle_2;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (esi != 0u && eax != 0u)
	{
		stack_1FFFFC = esi + 8u;
		stack_1C = eax + 8u;
		stack = g_esp;
		ebx = stack_1C;
		ecx = stack_1FFFFC;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		vector = g_esp;
		MEM32(g_esp + 4u) = 0u;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
		matrix = esi + 0x30u;
		f0 = MatrixGetForwardHeading(matrix);
		stack_1FFFFC = float_to_bits((float)f0);
		matrix = g_esp;
		f0 = MatrixGetBasisHeading(matrix);
		stack = float_to_bits((float)f0);
		direction = g_esp + 0xCu;
		object_handle = edi;
		ObjectHandleGetForward(object_handle, direction, &ebx, &ebp);
		b = g_esp;
		a = g_esp + 0xCu;
		eax = VectorDiffersBeyondTolerance(a, b);
		if (eax != 0u)
		{
			target_yaw = stack;
			yaw = stack_1FFFFC;
			entity = esi;
			eax = EntityComputeYawTurn(entity, yaw, target_yaw);
		}
	}
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Turns the entity's yaw to face the other object, with the steering's two handles (SteeringFaceTarget). */
uint32_t FaceObjectSteeringUpdate(uint32_t ebp, uint32_t object)
{
	uint32_t eax = 0, entity_handle = 0, steering = 0, target_handle = 0;

	steering = object;
	target_handle = MEM32(steering + 8u);
	entity_handle = Steering_entity_handle(steering);
	eax = SteeringFaceTarget(ebp, entity_handle, target_handle);
	return eax;
}

/* The FaceObjectSteering type's state machine: 0xFFF9 copies its three words (FaceObjectSteeringInit),
   0xFFFD in state 0 installs the facing (FaceObjectSteeringUpdate), 0xFFFA clears its slot in the
   entity's refs. */
uint32_t FaceObjectSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, face_object_steering = 0, game_object_entry = 0, id = 0, slot = 0, state_2 = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u || GameObjectMessage_id(message) != 0xFFFDu)
		{
			eax = 0u;
			return eax;
		}
		GameObjectEntry_update(game_object_entry) = 0xFEC50u;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		data_2 = data;
		face_object_steering = object;
		FaceObjectSteeringInit(game_object_entry, data_2, face_object_steering);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 1u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(FaceObjectSteeringType_VA) = 0xFEC70u;
	GameObjectFamily_types(family)[3] = FaceObjectSteeringType_VA;
}

/* Copies a TurnToHeadingSteering's five words from the message, zeroes the entity's input words (+0x20
   to +0x2C) and flags it to start. */
void TurnToHeadingSteeringInit(uint32_t entry, uint32_t data, uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	TurnToHeadingSteering_heading_BITS(object)[0] = TurnToHeadingSteeringStart_heading_BITS(data)[0];
	TurnToHeadingSteering_heading_BITS(object)[1] = TurnToHeadingSteeringStart_heading_BITS(data)[1];
	TurnToHeadingSteering_heading_BITS(object)[2] = TurnToHeadingSteeringStart_heading_BITS(data)[2];
	Entity_control_forward_BITS(entity) = 0u;
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	Entity_control_boost_BITS(entity) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Turns the entity's yaw toward the direction vector of the steering (EntityComputeYawTurn) while it
   differs beyond the tolerance, and ends itself with a message once it faces it. */
uint32_t TurnToHeadingSteeringUpdate(uint32_t entry, uint32_t steering)
{
	uint32_t a = 0, arg3 = 0, b = 0, destroy = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, matrix = 0, object = 0, object_handle = 0, steering_handle = 0, target_yaw = 0, yaw = 0;
	uint32_t stack_1FFFFC = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	stack = entry;
	stack_1FFFFC = steering;
	ebp = MEM32(stack);
	esi = stack_1FFFFC;
	eax = MEM32(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	matrix = ebx + 0x30u;
	f0 = MatrixGetForwardHeading(matrix);
	stack_1FFFFC = float_to_bits((float)f0);
	edi = esi + 8u;
	matrix = edi;
	f0 = MatrixGetBasisHeading(matrix);
	stack = float_to_bits((float)f0);
	direction = g_esp;
	object_handle = MEM32(esi);
	ObjectHandleGetForward(object_handle, direction, &ebx, &ebp);
	b = edi;
	a = g_esp;
	eax = VectorDiffersBeyondTolerance(a, b);
	if (eax != 0u)
	{
		target_yaw = stack;
		yaw = stack_1FFFFC;
		entity = ebx;
		eax = EntityComputeYawTurn(entity, yaw, target_yaw);
		if (eax != 0u)
		{
			destroy = 1u;
			arg3 = 1u;
			kind = 1u;
			object = esi;
			steering_handle = ebp;
			SteeringFinish(steering_handle, object, kind, arg3, destroy, &eax, &ignored);
		}
		g_esp = g_esp + 0xCu;
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = 1u;
	object = esi;
	steering_handle = ebp;
	SteeringFinish(steering_handle, object, kind, arg3, destroy, &eax, &ignored);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The TurnToHeadingSteering type's state machine: 0xFFF9 copies its data and zeroes the entity's input
   words, 0xFFFD in state 0 installs the turn (TurnToHeadingSteeringUpdate), 0xFFFA clears its slot in
   the entity's refs. */
uint32_t TurnToHeadingSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, game_object_entry = 0, id = 0, slot = 0, state_2 = 0, turn_to_heading_steering = 0;

	state_2 = state;
	game_object_entry = entry;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u || GameObjectMessage_id(message) != 0xFFFDu)
		{
			eax = 0u;
			return eax;
		}
		GameObjectEntry_update(game_object_entry) = 0xFEE00u;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		data_2 = data;
		turn_to_heading_steering = object;
		TurnToHeadingSteeringInit(game_object_entry, data_2, turn_to_heading_steering);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 1u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(TurnToHeadingSteeringType_VA) = 0xFEEA0u;
	GameObjectFamily_types(family)[2] = TurnToHeadingSteeringType_VA;
}

/* Sets the entity's control_sideways by the steering's turn_side: 0, turn_input, or turn_input negated. */
uint32_t TurnToPointSteeringApplyStrafe(uint32_t eax, uint32_t object)
{
	uint32_t ecx = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, turn_to_point_steering = 0;
	uint32_t t1 = 0, t2 = 0;

	turn_to_point_steering = object;
	if (turn_to_point_steering == 0u)
		return eax;
	entity_handle = Steering_entity_handle(turn_to_point_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	t1 = TurnToPointSteering_turn_side(turn_to_point_steering);
	ecx = t1;
	if (t1 == 0u)
	{
		Entity_control_sideways_BITS(eax) = 0u;
		return eax;
	}
	t2 = ecx;
	ecx = t2 - 1u;
	if (t2 == 1u)
	{
		Entity_control_sideways_BITS(eax) = TurnToPointSteering_turn_input_BITS(turn_to_point_steering);
		return eax;
	}
	if (ecx != 1u)
		return eax;
	Entity_control_sideways(eax) = (float)x87_round((double)TurnToPointSteering_turn_input(turn_to_point_steering) * -1.0);
	return eax;
}

/* Rolls which way a TurnToPointSteering strafes next (turn_side: 0 none, 1 positive, 2 negative) from
   the one it has and a roll of 0 to 99, and when to roll again (next_change): after the AI's skill delay
   (AIRandomDelayBySkill) for none, 1.5 to 1.8 s for a side. */
uint32_t TurnToPointSteeringRollStrafe(uint32_t eax, uint32_t object, uint32_t delay_ms, uint32_t angle)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t angle_2 = 0, angle_3 = 0, angle_4 = 0, eax_2 = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, turn_to_point_steering = 0;
	uint32_t saved_delay_ms = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;
	double f0 = 0;

	saved_delay_ms = delay_ms;
	turn_to_point_steering = object;
	if (turn_to_point_steering == 0u)
		return eax;
	t1 = TurnToPointSteering_turn_side(turn_to_point_steering);
	eax_2 = t1;
	if (t1 == 0u)
	{
		angle_3 = angle;
		t2 = angle_3 - 0x3Cu;
		overflow = x86_overflow_sub32(angle_3, 0x3Cu, 0u);
		zero = t2 == 0u;
		negative = t2 >> 31;
		ecx = (((negative ^ overflow) | zero) == 0u) + 1u;
		TurnToPointSteering_turn_side(turn_to_point_steering) = ecx;
	}
	else
	{
		t3 = eax_2;
		eax_2 = t3 - 1u;
		if (t3 == 1u)
		{
			angle_4 = angle;
			t4 = angle_4 - 0x3Cu;
			overflow = x86_overflow_sub32(angle_4, 0x3Cu, 0u);
			zero = t4 == 0u;
			negative = t4 >> 31;
			TurnToPointSteering_turn_side(turn_to_point_steering) = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
		}
		else if (eax_2 == 1u)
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
				ecx = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
				TurnToPointSteering_turn_side(turn_to_point_steering) = ecx;
			}
			else
				TurnToPointSteering_turn_side(turn_to_point_steering) = 1;
		}
	}
	eax = TurnToPointSteering_turn_side(turn_to_point_steering);
	if (eax != 0u)
	{
		if ((int32_t)eax <= 0 || (int32_t)eax > 2)
			return eax;
		x86_call(vcRandom_entry, 0x000FF054u, 0);
		eax_2 = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax_2, 0x12Cu);
		eax_2 = saved_delay_ms;
		TurnToPointSteering_next_change(turn_to_point_steering) = edx + eax_2 + 0x5DCu;
		return eax_2;
	}
	entity_handle = Steering_entity_handle(turn_to_point_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	entity_ai = EntityGetAI(entity_2);
	entity_ai_2 = entity_ai;
	f0 = AIRandomDelayBySkill(entity_ai_2);
	eax = x87_ftol(f0) + saved_delay_ms;
	TurnToPointSteering_next_change(turn_to_point_steering) = eax;
	return eax;
}

/* Whether a TurnToPointSteering has reached its point: within twice the larger of the entity's radius
   and a frame's travel at top speed, it stops the entity's turn and pitch, sets control_forward to
   turn_input and ends the steering (SteeringFinish). */
uint32_t TurnToPointSteeringCheckArrived(uint32_t entity_spec, uint32_t entity, uint32_t steering, uint32_t steering_handle, uint32_t distance)
{
	uint32_t arg3 = 0, destroy = 0, ignored = 0, ignored_2 = 0, kind = 0, radius = 0, turn_to_point_steering = 0;
	double f0 = 0;

	radius = EntitySpec_radius(entity_spec);
	f0 = x87_round(FLOAT_AT(EntitySpec_speed_forward(entity_spec)) * 0.033f);
	if (!(f0 > FLOAT_AT(radius)))
		f0 = FLOAT_AT(radius);
	if (!(x87_float(distance) < x87_round(f0 + f0)))
	{
		entity_spec = 0u;
		return entity_spec;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = 0u;
	Entity_turn_BITS(entity) = 0u;
	Entity_control_pitch_BITS(entity) = 0u;
	turn_to_point_steering = steering;
	Entity_control_forward_BITS(entity) = TurnToPointSteering_turn_input_BITS(steering);
	SteeringFinish(steering_handle, turn_to_point_steering, kind, arg3, destroy, &ignored, &ignored_2);
	entity_spec = 1u;
	return entity_spec;
}

/* Copies a TurnToPointSteering's data from the message (the entity, the point, the turn rate limited to
   the entity's top speed over its mass, three more words), zeroes the entity's input words (+0x24 to
   +0x2C) and flags it to start. */
void TurnToPointSteeringInit(uint32_t ebx, uint32_t esi, uint32_t edi)
{
	uint32_t entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, spec = 0;
	double f0 = 0;

	entity_handle = Steering_entity_handle(esi);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	spec = Entity_spec(entity_2);
	f0 = x87_round(FLOAT_AT(EntitySpec_speed_minimum(spec)) / FLOAT_AT(EntitySpec_speed_forward(spec)));
	Steering_entity_handle(edi) = Steering_entity_handle(esi);
	Steering_redirect(edi) = Steering_redirect(esi);
	if (!(f0 > (double)TurnToPointSteering_point(esi)[2]))
	{
		if (!((double)TurnToPointSteering_point(esi)[2] > 1.0))
			f0 = (double)TurnToPointSteering_point(esi)[2];
		else
			f0 = 1.0;
	}
	TurnToPointSteering_turn_input(edi) = (float)f0;
	TurnToPointSteering_point_BITS(edi)[0] = MEM32(esi + 0x8u);
	TurnToPointSteering_point_BITS(edi)[1] = TurnToPointSteering_point_BITS(esi)[0];
	TurnToPointSteering_point_BITS(edi)[2] = TurnToPointSteering_point_BITS(esi)[1];
	TurnToPointSteering_alert(edi) = TurnToPointSteering_turn_input_BITS(esi);
	TurnToPointSteering_next_change(edi) = TurnToPointSteering_turn_side(esi);
	TurnToPointSteering_turn_side(edi) = TurnToPointSteering_alert(esi);
	Entity_control_sideways_BITS(entity_2) = 0u;
	Entity_control_jetpack_BITS(entity_2) = 0u;
	Entity_control_boost_BITS(entity_2) = 0u;
	GameObjectEntry_next_state(ebx) = 0;
	GameObjectEntry_flags(ebx) |= 1u;
}

/* Update of state 0 of a TurnToPointSteering: turns the entity's yaw and pitch to the point and, when
   both are done, goes to state 2. */
uint32_t TurnToPointSteeringUpdateTurn(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
	uint32_t ai = 0, angle = 0, delay_ms = 0, distance = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, esi_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object = 0, pitch = 0, pitch_2 = 0, steering_handle = 0, target_pitch = 0, target_yaw = 0, vector = 0, yaw = 0;
	uint32_t t1 = 0, t4 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	g_esp = g_esp - 0x28u;
	ecx = MEM32(MEM32(g_esp + 0x2Cu));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x34u);
	eax = MEM32(esi_2);
	MEM32(g_esp + 0x1Cu) = ecx;
	t1 = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		edi_2 = GameObjectLastObject;
	if (edi_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x28u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	edx = MEM32(esi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	entity_3 = MEM32(g_esp + 4u);
	eax = EntityGetAI(entity_3);
	g_esp = g_esp + 8u;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x28u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	ai = MEM32(g_esp);
	eax = AIUpdateAlert(ai);
	MEM32(esi_2 + 0x1Cu) = eax;
	edx = g_esp + 0x30u;
	g_esp = g_esp + 4u;
	MEM32(g_esp + 0x20u) = edi_2 + 8u;
	MEM32(g_esp + 0x24u) = esi_2 + 0xCu;
	MEM32(g_esp + 0x1Cu) = edx;
	ebx_2 = MEM32(g_esp + 0x24u);
	ecx = MEM32(g_esp + 0x20u);
	eax = MEM32(g_esp + 0x1Cu);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	eax = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	vector = MEM32(g_esp);
	VectorNormalize(ecx, vector, &ignored_3, &ebx_2, &ebp_2, &f0);
	MEMF(g_esp + 0x20u) = (float)f0;
	ecx = MEM32(g_esp + 0x20u);
	edx = MEM32(g_esp + 0x2Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	eax = ebp_2;
	entity = edi_2;
	steering_handle = MEM32(g_esp);
	distance = MEM32(g_esp + 4u);
	eax = TurnToPointSteeringCheckArrived(eax, entity, esi_2, steering_handle, distance);
	g_esp = g_esp + 0xCu;
	if (eax != 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x28u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	eax = g_esp + 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	ecx = g_esp + 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x30u;
	matrix = MEM32(g_esp);
	heading = MEM32(g_esp + 4u);
	pitch_2 = MEM32(g_esp + 8u);
	MatrixGetHeadingPitch(matrix, heading, pitch_2);
	eax = g_esp + 0x20u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	ecx = g_esp + 0x50u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	edx = g_esp + 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	matrix = MEM32(g_esp);
	heading = MEM32(g_esp + 4u);
	pitch_2 = MEM32(g_esp + 8u);
	MatrixGetPitchHeading(matrix, heading, pitch_2);
	eax = MEM32(g_esp + 0x58u);
	ecx = MEM32(g_esp + 0x28u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	entity_2 = MEM32(g_esp);
	yaw = MEM32(g_esp + 4u);
	target_yaw = MEM32(g_esp + 8u);
	eax = EntityComputeYawTurn(entity_2, yaw, target_yaw);
	edx = MEM32(g_esp + 0x38u);
	ebx_2 = eax;
	eax = MEM32(g_esp + 0x3Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	entity_2 = MEM32(g_esp);
	pitch = MEM32(g_esp + 4u);
	target_pitch = MEM32(g_esp + 8u);
	eax = EntityComputePitchTurn(entity_2, pitch, target_pitch);
	g_esp = g_esp + 0x30u;
	if (ebx_2 == 0u || eax == 0u)
	{
		MEMF(edi_2 + 0x20u) = (float)x87_round(FLOAT_AT(MEM32(ebp_2 + 0x78u)) / FLOAT_AT(MEM32(ebp_2 + 0x68u)));
		eax = MEM32(esi_2 + 0x1Cu);
		if (eax == 0u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x28u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		f0_2 = FLOAT_AT(g_esp + 0x1Cu);
		t3 = 15.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0_2, t3, 0u);
		if (!(f0_2 > t3))
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x28u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		edi_2 = MEM32(g_esp + 0x44u);
		if (MEM32(esi_2 + 0x24u) < edi_2)
		{
			eax = x86_call(vcRandom_entry, 0x000FF31Cu, 0);
			t4 = x86_urem64(0u, eax, 0x64u);
			eax = x86_udiv64(0u, eax, 0x64u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = t4;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			object = MEM32(g_esp);
			delay_ms = MEM32(g_esp + 4u);
			angle = MEM32(g_esp + 8u);
			eax = TurnToPointSteeringRollStrafe(eax, object, delay_ms, angle);
			g_esp = g_esp + 0xCu;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		object = MEM32(g_esp);
		eax = TurnToPointSteeringApplyStrafe(eax, object);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x28u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	eax = MEM32(g_esp + 0x3Cu);
	MEM32(edi_2 + 0x20u) = MEM32(esi_2 + 0x18u);
	ecx = MEM32(eax + 0x10u) | 1u;
	g_esp = g_esp + 4u;
	MEM16(eax + 0xEu) = 2u;
	MEM32(eax + 0x10u) = ecx;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x28u;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* The TurnToPointSteering's update in state 1: flies straight on at full speed, with no turn or pitch,
   until the point is far enough for the entity to turn back to it, then goes to state 2; ends on arrival
   (TurnToPointSteeringCheckArrived), and an alert AI strafes meanwhile. */
uint32_t TurnToPointSteeringUpdatePullAway(uint32_t entry, uint32_t object, uint32_t time)
{
	uint32_t angle = 0, delay_ms = 0, distance = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pitch_rate = 0, spec = 0, steering_handle = 0, turn_to_point_steering = 0, turn_to_point_steering_2 = 0, vector = 0, yaw_rate = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, saved_time = 0, stack_1FFFFC = 0, saved_entry = 0;
	uint32_t t3 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entry = entry;
	stack_1FFFFC = object;
	saved_time = time;
	turn_to_point_steering = stack_1FFFFC;
	eax = Steering_entity_handle(turn_to_point_steering);
	stack = MEM32(entry);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity_2 = eax;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 != 0u)
	{
		ebp = Entity_spec(entity_2);
		entity_3 = entity_2;
		eax = EntityGetAI(entity_3);
		if (eax != 0u)
		{
			entity_ai = eax;
			eax = AIUpdateAlert(entity_ai);
			TurnToPointSteering_alert(turn_to_point_steering) = eax;
			stack_18 = entity_2 + 8u;
			stack_14 = turn_to_point_steering + 0xCu;
			stack_1FFFFC = g_esp;
			ebx = stack_14;
			ecx = stack_18;
			eax = stack_1FFFFC;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			vector = g_esp;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &f0);
			stack_1FFFFC = float_to_bits((float)f0);
			distance = stack_1FFFFC;
			steering_handle = stack;
			eax = ebp;
			entity = entity_2;
			eax = TurnToPointSteeringCheckArrived(eax, entity, turn_to_point_steering, steering_handle, distance);
			if (eax != 0u)
			{
				g_esp = g_esp + 0xCu;
				return eax;
			}
			spec = Entity_spec(entity_2);
			yaw_rate = EntitySpec_yaw_rate(spec);
			pitch_rate = EntitySpec_pitch_rate(spec);
			if (!(FLOAT_AT(yaw_rate) < FLOAT_AT(pitch_rate)))
				f0_2 = FLOAT_AT(pitch_rate);
			else
				f0_2 = FLOAT_AT(yaw_rate);
			if (!(x87_float(stack_1FFFFC) < x87_round(FLOAT_AT(EntitySpec_speed_minimum(spec)) * x87_round(3.6e+02 / f0_2))))
			{
				eax = saved_entry;
				ecx = MEM32(eax + 0x10u) | 1u;
				MEM16(eax + 0xEu) = 2u;
				MEM32(eax + 0x10u) = ecx;
				eax = 0u;
			}
			else
			{
				eax = 0u;
				Entity_turn_BITS(entity_2) = 0u;
				Entity_control_pitch_BITS(entity_2) = 0u;
				Entity_control_forward_BITS(entity_2) = 0x3F800000u;
				Entity_control_boost_BITS(entity_2) = 0u;
			}
			if (TurnToPointSteering_alert(turn_to_point_steering) != eax)
			{
				f0_2 = x87_float(stack_1FFFFC);
				t2 = 15.0;
				eax = (uint16_t)x87_status(f0_2, t2, 0u);
				if (f0_2 > t2)
				{
					edi = saved_time;
					if (TurnToPointSteering_next_change(turn_to_point_steering) < edi)
					{
						x86_call(vcRandom_entry, 0x000FF49Eu, 0);
						eax = g_eax;
						ignored = g_ecx;
						t3 = x86_urem64(0u, eax, 0x64u);
						eax = x86_udiv64(0u, eax, 0x64u);
						angle = t3;
						delay_ms = edi;
						turn_to_point_steering_2 = turn_to_point_steering;
						eax = TurnToPointSteeringRollStrafe(eax, turn_to_point_steering_2, delay_ms, angle);
					}
					turn_to_point_steering_2 = turn_to_point_steering;
					eax = TurnToPointSteeringApplyStrafe(eax, turn_to_point_steering_2);
				}
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Update of state 2 of a TurnToPointSteering: keeps turning to the point; with both turns done the
   entity's +0x20 input is the steering's turn_input. */
uint32_t TurnToPointSteeringUpdateHold(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5)
{
	uint32_t ai = 0, angle = 0, delay_ms = 0, distance = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, esi_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object = 0, pitch = 0, pitch_2 = 0, steering_handle = 0, target_pitch = 0, target_yaw = 0, vector = 0, yaw = 0;
	uint32_t t1 = 0, t4 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	g_esp = g_esp - 0x24u;
	ecx = MEM32(MEM32(g_esp + 0x28u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x30u);
	eax = MEM32(esi_2);
	MEM32(g_esp + 0x18u) = ecx;
	t1 = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		edi_2 = GameObjectLastObject;
	if (edi_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x24u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	edx = MEM32(esi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	entity_3 = MEM32(g_esp + 4u);
	eax = EntityGetAI(entity_3);
	g_esp = g_esp + 8u;
	if (eax != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ai = MEM32(g_esp);
		eax = AIUpdateAlert(ai);
		MEM32(esi_2 + 0x1Cu) = eax;
		edx = g_esp + 0x2Cu;
		g_esp = g_esp + 4u;
		MEM32(g_esp + 0x1Cu) = edi_2 + 8u;
		MEM32(g_esp + 0x20u) = esi_2 + 0xCu;
		MEM32(g_esp + 0x18u) = edx;
		ebx_2 = MEM32(g_esp + 0x20u);
		ecx = MEM32(g_esp + 0x1Cu);
		eax = MEM32(g_esp + 0x18u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		eax = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vector = MEM32(g_esp);
		VectorNormalize(ecx, vector, &ignored_3, &ebx_2, &ebp_2, &f0);
		MEMF(g_esp + 0x1Cu) = (float)f0;
		ecx = MEM32(g_esp + 0x1Cu);
		edx = MEM32(g_esp + 0x28u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = ebp_2;
		entity = edi_2;
		steering_handle = MEM32(g_esp);
		distance = MEM32(g_esp + 4u);
		eax = TurnToPointSteeringCheckArrived(eax, entity, esi_2, steering_handle, distance);
		g_esp = g_esp + 0xCu;
		if (eax != 0u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x24u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		eax = g_esp + 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x30u;
		matrix = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch_2 = MEM32(g_esp + 8u);
		MatrixGetHeadingPitch(matrix, heading, pitch_2);
		eax = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x48u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x3Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		matrix = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch_2 = MEM32(g_esp + 8u);
		MatrixGetPitchHeading(matrix, heading, pitch_2);
		eax = MEM32(g_esp + 0x50u);
		ecx = MEM32(g_esp + 0x54u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		entity_2 = MEM32(g_esp);
		yaw = MEM32(g_esp + 4u);
		target_yaw = MEM32(g_esp + 8u);
		eax = EntityComputeYawTurn(entity_2, yaw, target_yaw);
		edx = MEM32(g_esp + 0x34u);
		ebx_2 = eax;
		eax = MEM32(g_esp + 0x38u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		entity_2 = MEM32(g_esp);
		pitch = MEM32(g_esp + 4u);
		target_pitch = MEM32(g_esp + 8u);
		eax = EntityComputePitchTurn(entity_2, pitch, target_pitch);
		g_esp = g_esp + 0x30u;
		if (ebx_2 == 0u || eax == 0u)
			MEMF(edi_2 + 0x20u) = (float)x87_round(FLOAT_AT(MEM32(ebp_2 + 0x78u)) / FLOAT_AT(MEM32(ebp_2 + 0x68u)));
		else
			MEM32(edi_2 + 0x20u) = MEM32(esi_2 + 0x18u);
		eax = MEM32(esi_2 + 0x1Cu);
		if (eax != 0u)
		{
			f0_2 = FLOAT_AT(g_esp + 0x18u);
			t3 = 15.0;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0_2, t3, 0u);
			if (!(f0_2 > t3))
			{
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x24u;
				g_esp = g_esp + 0x1Cu;
				return eax;
			}
			edi_2 = MEM32(g_esp + 0x40u);
			if (MEM32(esi_2 + 0x24u) < edi_2)
			{
				eax = x86_call(vcRandom_entry, 0x000FF623u, 0);
				t4 = x86_urem64(0u, eax, 0x64u);
				eax = x86_udiv64(0u, eax, 0x64u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = t4;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				object = MEM32(g_esp);
				delay_ms = MEM32(g_esp + 4u);
				angle = MEM32(g_esp + 8u);
				eax = TurnToPointSteeringRollStrafe(eax, object, delay_ms, angle);
				g_esp = g_esp + 0xCu;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			object = MEM32(g_esp);
			eax = TurnToPointSteeringApplyStrafe(eax, object);
			g_esp = g_esp + 4u;
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x24u;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* On a TurnToPointSteering's first tick: stores the message's number as its timer and the entity's speed
   along its forward vector, in fractions of its top speed times the turn rate, as the steering's current
   rate. */
void TurnToPointSteeringActivate(uint32_t edi, uint32_t entry)
{
	uint32_t ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, pitch_rate = 0, spec = 0, yaw_rate = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, saved_entry = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entry = entry;
	entity_handle = Steering_entity_handle(edi);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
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
	t1 = x87_round(45.0 / f1);
	MEM32(saved_entry + 0x18u) = x87_ftol(x87_round(x87_round(t1 + x87_round(f0 + f0)) * 1e+03));
	MEM32(g_esp) = Entity_orientation_BITS(entity_2)[2];
	MEM32(g_esp + 4u) = Entity_orientation_BITS(entity_2)[5];
	MEM32(g_esp + 8u) = Entity_orientation_BITS(entity_2)[8];
	stack_18 = entity_2 + 0x14u;
	stack_14 = g_esp;
	ebx = stack_14;
	ecx = stack_18;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	MEMF(edi + 8u) = (float)x87_round(fabs(x87_round(x87_float(stack) / FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity_2))))) * (double)TurnToPointSteering_turn_input(edi));
	g_esp = g_esp + 0xCu;
}

/* The TurnToPointSteering type's state machine: 0xFFF9 copies its data (TurnToPointSteeringInit); state
   0 turns to the point (TurnToPointSteeringUpdateTurn), and 0xFFFB, its wait run out, sends it to state
   1, which pulls away (TurnToPointSteeringUpdatePullAway); state 2 holds the course
   (TurnToPointSteeringUpdateHold); 0xFFFA clears its slot in the entity. */
uint32_t TurnToPointSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, id = 0, slot = 0, state_2 = 0, turn_to_point_steering = 0;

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
				{
					eax = 0u;
					return eax;
				}
				GameObjectEntry_update(game_object_entry) = 0xFF4D0u;
				eax = 1u;
				return eax;
			}
			if (GameObjectMessage_id(game_object_message) != 0xFFFDu)
			{
				eax = 0u;
				return eax;
			}
			GameObjectEntry_update(game_object_entry) = 0xFF350u;
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			eax = 1u;
			return eax;
		}
		turn_to_point_steering = object;
		game_object_entry_2 = game_object_entry;
		TurnToPointSteeringActivate(turn_to_point_steering, game_object_entry_2);
		GameObjectEntry_update(game_object_entry) = 0xFF1B0u;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		turn_to_point_steering = object;
		data_2 = data;
		TurnToPointSteeringInit(game_object_entry, data_2, turn_to_point_steering);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 0u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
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
	GameObjectType_state_machine(TurnToPointSteeringType_VA) = 0xFF740u;
	GameObjectFamily_types(family)[1] = TurnToPointSteeringType_VA;
}

/* Sets the entity's control_sideways by the steering's mode: 0, input_scale, or input_scale negated. */
void LevelBoundsSteeringApplyStrafe(uint32_t object)
{
	uint32_t ecx = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, level_bounds_steering = 0;
	uint32_t t1 = 0, t2 = 0;

	level_bounds_steering = object;
	if (level_bounds_steering == 0u)
		return;
	entity_handle = Steering_entity_handle(level_bounds_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	t1 = LevelBoundsSteering_mode(level_bounds_steering);
	ecx = t1;
	if (t1 == 0u)
	{
		Entity_control_sideways_BITS(entity) = 0u;
		return;
	}
	t2 = ecx;
	ecx = t2 - 1u;
	if (t2 == 1u)
	{
		Entity_control_sideways_BITS(entity) = LevelBoundsSteering_input_scale_BITS(level_bounds_steering);
		return;
	}
	if (ecx != 1u)
		return;
	Entity_control_sideways(entity) = (float)x87_round((double)LevelBoundsSteering_input_scale(level_bounds_steering) * -1.0);
}

/* Rolls which way a LevelBoundsSteering strafes next (mode: 0 none, 1 positive, 2 negative) from the one
   it has and a roll of 0 to 99, and when to roll again: after the AI's skill delay for none, 100 to 499
   ms for a side. */
void LevelBoundsSteeringRollStrafe(uint32_t object, uint32_t delay_ms, uint32_t angle)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t angle_2 = 0, angle_3 = 0, angle_4 = 0, eax = 0, ecx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, level_bounds_steering = 0, mode = 0;
	uint32_t saved_delay_ms = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;
	double f0 = 0;

	saved_delay_ms = delay_ms;
	level_bounds_steering = object;
	if (level_bounds_steering == 0u)
		return;
	t1 = LevelBoundsSteering_mode(level_bounds_steering);
	eax = t1;
	if (t1 == 0u)
	{
		angle_3 = angle;
		t2 = angle_3 - 0x3Cu;
		overflow = x86_overflow_sub32(angle_3, 0x3Cu, 0u);
		zero = t2 == 0u;
		negative = t2 >> 31;
		ecx = (((negative ^ overflow) | zero) == 0u) + 1u;
		LevelBoundsSteering_mode(level_bounds_steering) = ecx;
	}
	else
	{
		t3 = eax;
		eax = t3 - 1u;
		if (t3 == 1u)
		{
			angle_4 = angle;
			t4 = angle_4 - 0x3Cu;
			overflow = x86_overflow_sub32(angle_4, 0x3Cu, 0u);
			zero = t4 == 0u;
			negative = t4 >> 31;
			LevelBoundsSteering_mode(level_bounds_steering) = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
		}
		else if (eax == 1u)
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
				ecx = ((((negative ^ overflow) | zero) == 0u) - 1u) & 2u;
				LevelBoundsSteering_mode(level_bounds_steering) = ecx;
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
		x86_call(vcRandom_entry, 0x000FF974u, 0);
		eax = g_eax;
		ignored = g_ecx;
		LevelBoundsSteering_next_change(level_bounds_steering) = x86_urem64(0u, eax, 0x190u) + saved_delay_ms + 0x64u;
		return;
	}
	entity_handle = Steering_entity_handle(level_bounds_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	entity_ai = EntityGetAI(entity_2);
	entity_ai_2 = entity_ai;
	f0 = AIRandomDelayBySkill(entity_ai_2);
	LevelBoundsSteering_next_change(level_bounds_steering) = x87_ftol(f0) + saved_delay_ms;
}

/* Sets up a LevelBoundsSteering from its LevelBoundsSteeringStart, zeroes the entity's sideways, jetpack
   and boost controls and starts it in state 0. */
void LevelBoundsSteeringInit(uint32_t entry, uint32_t data, uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	entity_handle = Steering_entity_handle(data);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	Steering_entity_handle(object) = Steering_entity_handle(data);
	Steering_redirect(object) = Steering_redirect(data);
	LevelBoundsSteering_input_scale_BITS(object) = LevelBoundsSteeringStart_input_scale_BITS(data);
	LevelBoundsSteering_range_scale_BITS(object) = LevelBoundsSteeringStart_range_scale_BITS(data);
	LevelBoundsSteering_alert(object) = LevelBoundsSteeringStart_alert(data);
	LevelBoundsSteering_point_BITS(object)[0] = LevelBoundsSteeringStart_point_BITS(data)[0];
	LevelBoundsSteering_point_BITS(object)[1] = LevelBoundsSteeringStart_point_BITS(data)[1];
	LevelBoundsSteering_point_BITS(object)[2] = LevelBoundsSteeringStart_point_BITS(data)[2];
	LevelBoundsSteering_mode(object) = LevelBoundsSteeringStart_mode(data);
	LevelBoundsSteering_next_change(object) = LevelBoundsSteeringStart_next_change(data);
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	Entity_control_boost_BITS(entity) = 0u;
	eax = GameObjectEntry_flags(entry) | 1u;
	GameObjectEntry_next_state(entry) = 0;
	GameObjectEntry_flags(entry) = eax;
}

/* Ends a LevelBoundsSteering when the entity has arrived: within range_scale of its radii of the point,
   or within 2 radii and all but stopped, in which case its turn, forward, sideways and jetpack controls
   are zeroed. */
uint32_t LevelBoundsSteeringCheckArrived(uint32_t entity, uint32_t steering, uint32_t steering_handle, uint32_t distance)
{
	uint32_t arg3 = 0, destroy = 0, eax = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, kind = 0, level_bounds_steering = 0, steering_handle_2 = 0;
	uint32_t stack = 0, saved_eax_2 = 0, saved_eax = 0;
	double f0 = 0, t1 = 0;

	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity)));
	if (!(x87_round(f0 + f0) > x87_float(distance)))
	{
		if (!(x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity))) * (double)LevelBoundsSteering_range_scale(steering)) > x87_float(distance)))
		{
			eax = 0u;
			return eax;
		}
		destroy = 1u;
		arg3 = 1u;
		kind = 0u;
		level_bounds_steering = steering;
		steering_handle_2 = steering_handle;
		SteeringFinish(steering_handle_2, level_bounds_steering, kind, arg3, destroy, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	eax = entity + 0x14u;
	saved_eax = eax;
	saved_eax_2 = eax;
	ebx = saved_eax_2;
	ecx = saved_eax;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (!(x87_float(stack) < 0.001f))
	{
		if (!(x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity))) * (double)LevelBoundsSteering_range_scale(steering)) > x87_float(distance)))
		{
			eax = 0u;
			return eax;
		}
		destroy = 1u;
		arg3 = 1u;
		kind = 0u;
		level_bounds_steering = steering;
		steering_handle_2 = steering_handle;
		SteeringFinish(steering_handle_2, level_bounds_steering, kind, arg3, destroy, &ignored, &ignored_2);
		eax = 1u;
		return eax;
	}
	destroy = 1u;
	arg3 = 1u;
	kind = 0u;
	level_bounds_steering = steering;
	steering_handle_2 = steering_handle;
	Entity_turn_BITS(entity) = 0u;
	Entity_control_forward_BITS(entity) = 0u;
	Entity_control_sideways_BITS(entity) = 0u;
	Entity_control_jetpack_BITS(entity) = 0u;
	SteeringFinish(steering_handle_2, level_bounds_steering, kind, arg3, destroy, &ignored, &ignored_2);
	eax = 1u;
	return eax;
}

/* The LevelBoundsSteering's update in state 0: drives on at its speed while it turns the entity to the
   point, and goes to state 2 once it faces it. */
uint32_t LevelBoundsSteeringUpdateTurn(uint32_t ebx, uint32_t entry, uint32_t object)
{
	uint32_t a = 0, b = 0, direction = 0, distance = 0, eax = 0, ebx_2 = 0, ecx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_bounds_steering = 0, matrix = 0, steering_handle = 0, target_yaw = 0, vector = 0, yaw = 0;
	uint32_t stack_1C = 0, stack = 0, saved_ebx = 0, stack_1FFFFC = 0, saved_entry = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry = entry;
	stack_1FFFFC = object;
	level_bounds_steering = stack_1FFFFC;
	steering_handle = MEM32(entry);
	eax = Steering_entity_handle(level_bounds_steering);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity_3 = eax;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 != 0u)
	{
		Entity_control_forward_BITS(entity_3) = LevelBoundsSteering_speed_BITS(level_bounds_steering);
		saved_ebx = ebx;
		stack = entity_3 + 8u;
		stack_1C = level_bounds_steering + 0xCu;
		stack_1FFFFC = g_esp;
		ebx_2 = stack_1C;
		ecx = stack;
		eax = stack_1FFFFC;
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		vector = g_esp;
		MEM32(g_esp + 4u) = 0u;
		VectorNormalize(ecx, vector, &ignored_3, &ebx_2, &entity_3, &f0);
		stack_1FFFFC = float_to_bits((float)f0);
		distance = stack_1FFFFC;
		entity_2 = entity_3;
		eax = LevelBoundsSteeringCheckArrived(entity_2, level_bounds_steering, steering_handle, distance);
		ebx_2 = saved_ebx;
		if (eax == 0u)
		{
			eax = MEM32(MEM32(entity_3) + 0x30u);
			f0_2 = FLOAT_AT(eax);
			t2 = x87_float(stack_1FFFFC);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0_2, t2, 0u);
			if (!(f0_2 < t2))
			{
				g_esp = g_esp + 0x18u;
				return eax;
			}
			matrix = entity_3 + 0x30u;
			f0 = MatrixGetForwardHeading(matrix);
			stack_1C = float_to_bits((float)f0);
			matrix = g_esp;
			f0 = MatrixGetBasisHeading(matrix);
			stack_1FFFFC = float_to_bits((float)f0);
			direction = g_esp + 0xCu;
			entity_handle = Steering_entity_handle(level_bounds_steering);
			ObjectHandleGetForward(entity_handle, direction, &ebx_2, &entity_3);
			b = g_esp;
			a = g_esp + 0xCu;
			eax = VectorDiffersBeyondTolerance(a, b);
			if (eax != 0u)
			{
				target_yaw = stack_1FFFFC;
				yaw = stack_1C;
				entity = entity_3;
				eax = EntityComputeYawTurn(entity, yaw, target_yaw);
				if (eax == 0u)
				{
					g_esp = g_esp + 0x18u;
					return eax;
				}
			}
			eax = saved_entry;
			ecx = MEM32(eax + 0x10u) | 1u;
			MEM16(eax + 0xEu) = 2u;
			MEM32(eax + 0x10u) = ecx;
		}
	}
	g_esp = g_esp + 0x18u;
	return eax;
}

/* The LevelBoundsSteering's update in state 1: stands still and turns the entity to the point, going to
   state 2 once it faces it. */
uint32_t LevelBoundsSteeringUpdateTurnInPlace(uint32_t entry, uint32_t object)
{
	uint32_t distance = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_bounds_steering = 0, matrix = 0, steering_handle = 0, target_yaw = 0, vector = 0, yaw = 0;
	uint32_t stack = 0, stack_14 = 0, stack_1FFFFC = 0, saved_entry = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	saved_entry = entry;
	stack_1FFFFC = object;
	level_bounds_steering = stack_1FFFFC;
	steering_handle = MEM32(entry);
	eax = Steering_entity_handle(level_bounds_steering);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity_3 = eax;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_3 != 0u)
	{
		Entity_control_forward_BITS(entity_3) = 0u;
		stack_14 = entity_3 + 8u;
		stack = level_bounds_steering + 0xCu;
		stack_1FFFFC = g_esp;
		ebx = stack;
		ecx = stack_14;
		eax = stack_1FFFFC;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ecx = g_esp;
		vector = ecx;
		MEM32(g_esp + 4u) = 0u;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &entity_3, &f0);
		stack_1FFFFC = float_to_bits((float)f0);
		distance = stack_1FFFFC;
		entity_2 = entity_3;
		eax = LevelBoundsSteeringCheckArrived(entity_2, level_bounds_steering, steering_handle, distance);
		if (eax == 0u)
		{
			matrix = entity_3 + 0x30u;
			f0 = MatrixGetForwardHeading(matrix);
			stack = float_to_bits((float)f0);
			matrix = g_esp;
			f0 = MatrixGetBasisHeading(matrix);
			stack_1FFFFC = float_to_bits((float)f0);
			target_yaw = stack_1FFFFC;
			yaw = stack;
			entity = entity_3;
			eax = EntityComputeYawTurn(entity, yaw, target_yaw);
			if (eax != 0u)
			{
				eax = saved_entry;
				ecx = MEM32(eax + 0x10u) | 1u;
				MEM16(eax + 0xEu) = 2u;
				MEM32(eax + 0x10u) = ecx;
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The LevelBoundsSteering's update in state 2: drives the entity to the point
   (EntityComputeForwardDrive) while it keeps facing it, strafing at random when the AI is alert, and
   ends once it has stopped there. */
uint32_t LevelBoundsSteeringUpdateDrive(uint32_t entry, uint32_t object, uint32_t time)
{
	uint32_t angle = 0, angle_error = 0, angular_velocity = 0, arg3 = 0, delay_ms = 0, destroy = 0, distance = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, input_scale = 0, kind = 0, level_bounds_steering = 0, level_bounds_steering_2 = 0, level_bounds_steering_3 = 0, matrix = 0, steering_handle = 0, target_yaw = 0, vector = 0, yaw = 0;
	uint32_t saved_edi = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_time = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = entry;
	stack_1FFFFC = object;
	saved_time = time;
	level_bounds_steering = stack_1FFFFC;
	edi = MEM32(stack_200000);
	eax = Steering_entity_handle(level_bounds_steering);
	saved_edi = edi;
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = GameObjectLastObject;
	if (ebp != 0u)
	{
		entity_3 = ebp;
		eax = EntityGetAI(entity_3);
		if (eax != 0u)
		{
			entity_ai = eax;
			eax = AIUpdateAlert(entity_ai);
			LevelBoundsSteering_alert(level_bounds_steering) = eax;
			stack_1FFFFC = ebp + 8u;
			stack_28 = level_bounds_steering + 0xCu;
			stack_200000 = g_esp + 0xCu;
			ebx = stack_28;
			ecx = stack_1FFFFC;
			eax = stack_200000;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			vector = g_esp + 0xCu;
			MEM32(g_esp + 0x10u) = 0u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &f0);
			stack_200000 = float_to_bits((float)f0);
			distance = stack_200000;
			entity_2 = ebp;
			eax = LevelBoundsSteeringCheckArrived(entity_2, level_bounds_steering, edi, distance);
			if (eax != 0u)
			{
				g_esp = g_esp + 0x18u;
				return eax;
			}
			MEM32(g_esp) = MEM32(ebp + 0x38u);
			MEM32(g_esp + 4u) = MEM32(ebp + 0x44u);
			MEM32(g_esp + 8u) = MEM32(ebp + 0x50u);
			stack_1FFFFC = ebp + 0x14u;
			stack_28 = g_esp;
			ebx = stack_28;
			ecx = stack_1FFFFC;
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
			stack_1FFFFC = g_esp + 0xCu;
			stack_28 = g_esp;
			ebx = stack_28;
			ecx = stack_1FFFFC;
			t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
			stack_24 = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
			input_scale = LevelBoundsSteering_input_scale_BITS(level_bounds_steering);
			stack_200000 = float_to_bits((float)x87_round(x87_float(stack_24) * x87_float(stack_200000)));
			angle_error = stack_200000;
			angular_velocity = stack;
			entity = ebp;
			eax = EntityComputeForwardDrive(entity, angular_velocity, angle_error, input_scale);
			stack = eax;
			matrix = ebp + 0x30u;
			f0 = MatrixGetForwardHeading(matrix);
			stack_1FFFFC = float_to_bits((float)f0);
			if (!(FLOAT_AT(MEM32(MEM32(ebp) + 0x30u)) > x87_float(stack_200000)))
			{
				matrix = g_esp + 0xCu;
				f0 = MatrixGetBasisHeading(matrix);
				stack_200000 = float_to_bits((float)f0);
				target_yaw = stack_200000;
				yaw = stack_1FFFFC;
				entity = ebp;
				eax = EntityComputeYawTurn(entity, yaw, target_yaw);
				edi = eax;
			}
			else
			{
				edi = 1u;
				MEM32(ebp + 0x60u) = 0u;
			}
			if (LevelBoundsSteering_alert(level_bounds_steering) == 0u)
			{
				eax = stack;
				if (eax == 0u || edi == 0u)
				{
					g_esp = g_esp + 0x18u;
					return eax;
				}
				destroy = 1u;
				arg3 = 1u;
				kind = 0u;
				level_bounds_steering_3 = level_bounds_steering;
				steering_handle = saved_edi;
				SteeringFinish(steering_handle, level_bounds_steering_3, kind, arg3, destroy, &eax, &ignored);
				g_esp = g_esp + 0x18u;
				return eax;
			}
			ebx = saved_time;
			if (LevelBoundsSteering_next_change(level_bounds_steering) < ebx)
			{
				x86_call(vcRandom_entry, 0x000FFEFEu, 0);
				eax = g_eax;
				ignored = g_ecx;
				angle = x86_urem64(0u, eax, 0x64u);
				delay_ms = ebx;
				level_bounds_steering_2 = level_bounds_steering;
				LevelBoundsSteeringRollStrafe(level_bounds_steering_2, delay_ms, angle);
			}
			level_bounds_steering_2 = level_bounds_steering;
			LevelBoundsSteeringApplyStrafe(level_bounds_steering_2);
			eax = stack;
			if (eax != 0u && edi != 0u)
			{
				destroy = 1u;
				arg3 = 1u;
				kind = 0u;
				level_bounds_steering_3 = level_bounds_steering;
				steering_handle = saved_edi;
				SteeringFinish(steering_handle, level_bounds_steering_3, kind, arg3, destroy, &eax, &ignored);
			}
			g_esp = g_esp + 0x18u;
			return eax;
		}
	}
	g_esp = g_esp + 0x18u;
	return eax;
}

/* As state 0 starts: gives the entry the time the entity takes to turn half round as its wait, and keeps
   the entity going at the speed it already has, as a fraction of its top speed (1 at most, 0 under 0.1)
   times input_scale. */
void LevelBoundsSteeringActivate(uint32_t object, uint32_t entry)
{
	uint32_t ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, saved_entry = 0;
	double f0 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	saved_entry = entry;
	entity_handle = Steering_entity_handle(object);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	MEM32(saved_entry + 0x18u) = x87_ftol(x87_round(x87_round(1.8e+02 / FLOAT_AT(EntitySpec_yaw_rate(Entity_spec(entity_2)))) * 1e+03));
	MEM32(g_esp) = Entity_orientation_BITS(entity_2)[2];
	MEM32(g_esp + 4u) = Entity_orientation_BITS(entity_2)[5];
	MEM32(g_esp + 8u) = Entity_orientation_BITS(entity_2)[8];
	stack_18 = entity_2 + 0x14u;
	stack_14 = g_esp;
	ebx = stack_14;
	ecx = stack_18;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = fabs(x87_round(x87_float(stack) / FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity_2)))));
	LevelBoundsSteering_speed(object) = (float)f0;
	if (1.0 < f0)
		f0 = 1.0;
	f0 = x87_round(f0 * (double)LevelBoundsSteering_input_scale(object));
	LevelBoundsSteering_speed(object) = (float)f0;
	if (f0 < 0.1f)
		LevelBoundsSteering_speed_BITS(object) = 0u;
	Entity_control_forward_BITS(entity_2) = LevelBoundsSteering_speed_BITS(object);
	g_esp = g_esp + 0xCu;
}

/* The LevelBoundsSteering type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t LevelBoundsSteering_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, id = 0, level_bounds_steering = 0, slot = 0, state_2 = 0;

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
				{
					eax = 0u;
					return eax;
				}
				GameObjectEntry_update(game_object_entry) = 0xFFD30u;
				eax = 1u;
				return eax;
			}
			if (GameObjectMessage_id(game_object_message) != 0xFFFDu)
			{
				eax = 0u;
				return eax;
			}
			GameObjectEntry_update(game_object_entry) = 0xFFC30u;
			eax = 1u;
			return eax;
		}
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
			{
				eax = 0u;
				return eax;
			}
			GameObjectEntry_flags(game_object_entry) |= 1u;
			GameObjectEntry_next_state(game_object_entry) = 1;
			eax = 1u;
			return eax;
		}
		level_bounds_steering = object;
		game_object_entry_2 = game_object_entry;
		LevelBoundsSteeringActivate(level_bounds_steering, game_object_entry_2);
		GameObjectEntry_update(game_object_entry) = 0xFFB00u;
		eax = 1u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id == 0xFFF9u)
	{
		level_bounds_steering = object;
		data_2 = data;
		LevelBoundsSteeringInit(game_object_entry, data_2, level_bounds_steering);
		eax = 1u;
		return eax;
	}
	if (id == 0xFFFEu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFFAu)
	{
		eax = 0u;
		return eax;
	}
	slot = 0u;
	SteeringClearEntitySlot(object, slot);
	eax = 1u;
	return eax;
}

/* LevelBoundsSteering_StateMachine entered 4 bytes in, after it loads the state: 0xFFF9 sets it up
   (LevelBoundsSteeringInit); state 0 turns while it drives on (LevelBoundsSteeringUpdateTurn), 0xFFFB,
   its wait run out, sends it to state 1, which turns standing (LevelBoundsSteeringUpdateTurnInPlace);
   state 2 drives to the point (LevelBoundsSteeringUpdateDrive); 0xFFFA clears its slot. */
uint32_t LevelBoundsSteering_StateMachineTail(uint32_t ecx, uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t state_entry, uint32_t state_object, uint32_t arg2, uint32_t message, uint32_t message_data, uint32_t arg5)
{
	uint32_t data = 0, eax = 0, ebx_2 = 0, ecx_2 = 0, edx = 0, entry = 0, esi_2 = 0, object = 0, object_2 = 0, slot = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = state_entry;
	MEM32(g_esp + 8u) = state_object;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = message;
	MEM32(g_esp + 0x14u) = message_data;
	MEM32(g_esp + 0x18u) = arg5;
	eax = MEM32(g_esp + 0x10u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 8u);
	edx = MEM32(ebx_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(eax + 4u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (ecx != 0x7FFFu)
	{
		if (ecx != 0u)
		{
			if (ecx != 1u)
			{
				if (ecx == 2u && MEM32(eax) == 0xFFFDu)
				{
					MEM32(ebx_2 + 8u) = 0xFFD30u;
					g_esp = g_esp + 4u;
					eax = 1u;
					g_esp = g_esp + 4u;
					g_esp = g_esp + 4u;
					g_esp = g_esp + 0x1Cu;
					return eax;
				}
				g_esp = g_esp + 4u;
				eax = 0u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				return eax;
			}
			if (MEM32(eax) != 0xFFFDu)
			{
				g_esp = g_esp + 4u;
				eax = 0u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				return eax;
			}
			g_esp = g_esp + 4u;
			MEM32(ebx_2 + 8u) = 0xFFC30u;
			eax = 1u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		eax = MEM32(eax);
		if (eax != 0xFFFDu)
		{
			if (eax != 0xFFFBu)
			{
				g_esp = g_esp + 4u;
				eax = 0u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x1Cu;
				return eax;
			}
			MEM32(ebx_2 + 0x10u) = MEM32(ebx_2 + 0x10u) | 1u;
			g_esp = g_esp + 4u;
			MEM16(ebx_2 + 0xEu) = 1u;
			eax = 1u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		eax = MEM32(g_esp + 0x24u);
		ecx_2 = MEM32(g_esp + 0x20u);
		object = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		entry = MEM32(g_esp);
		LevelBoundsSteeringActivate(object, entry);
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 4u;
		MEM32(ebx_2 + 8u) = 0xFFB00u;
		eax = 1u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	eax = MEM32(eax);
	if (eax == 0xFFFFu)
	{
		g_esp = g_esp + 4u;
		eax = 1u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	if (eax != 0xFFF9u)
	{
		if (eax == 0xFFFEu)
		{
			g_esp = g_esp + 4u;
			eax = 1u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		if (eax != 0xFFFAu)
		{
			g_esp = g_esp + 4u;
			eax = 0u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		ecx_2 = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		object_2 = MEM32(g_esp + 4u);
		slot = MEM32(g_esp + 8u);
		SteeringClearEntitySlot(object_2, slot);
		g_esp = g_esp + 0xCu;
		g_esp = g_esp + 4u;
		eax = 1u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	eax = MEM32(g_esp + 0x24u);
	object = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	data = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	LevelBoundsSteeringInit(ebx_2, data, object);
	g_esp = g_esp + 0xCu;
	g_esp = g_esp + 4u;
	eax = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x1Cu;
	return eax;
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
	GameObjectType_state_machine(LevelBoundsSteeringType_VA) = 0x100040u;
	GameObjectFamily_types(game_object_family)[0] = LevelBoundsSteeringType_VA;
	return game_object_family;
}

/* Sends an entity to a point with a LevelBoundsSteering, the point clamped into the level's box less two
   of its radii: restarts the one it has when the point moved more than a radius, else destroys the old
   steering and makes one. Hands back its handle. */
uint32_t LevelBoundsSteeringSet(uint32_t steering_handle, uint32_t entity_handle, uint32_t redirect, uint32_t point, uint32_t input_scale, uint32_t range_scale)
{
	uint32_t arg5 = 0, box = 0, data = 0, data_size = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle_2 = 0, entity_handle_3 = 0, esi = 0, family = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, inset = 0, level_bounds_steering = 0, level_bounds_steering_handle = 0, level_bounds_steering_handle_2 = 0, message_id = 0, result = 0, sender = 0, start_data = 0, start_data_size = 0, type = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, stack_3C = 0, stack_40 = 0, saved_range_scale = 0, saved_input_scale = 0, saved_point = 0, saved_redirect = 0, stack_1FFFFC = 0, saved_steering_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x34u;
	saved_steering_handle = steering_handle;
	stack_1FFFFC = entity_handle;
	saved_redirect = redirect;
	saved_point = point;
	saved_input_scale = input_scale;
	saved_range_scale = range_scale;
	entity_handle_2 = stack_1FFFFC;
	if (entity_handle_2 != GameObjectLastHandle)
	{
		entity_handle_3 = entity_handle_2;
		GameObjectFromHandle(entity_handle_3, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	eax = 0u;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x34u;
		return eax;
	}
	x86_rep_stos32(g_esp + 0xCu, eax, 0xAu);
	MEM32(g_esp + 0x10u) = saved_redirect;
	MEM32(g_esp + 0xCu) = entity_handle_2;
	MEM32(g_esp + 0x20u) = saved_input_scale;
	if (!(2.0 > x87_float(saved_range_scale)))
		MEM32(g_esp + 0x24u) = saved_range_scale;
	else
		MEM32(g_esp + 0x24u) = 0x40000000u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0xFFFFFFFFu;
	MEM32(g_esp + 0x30u) = 0u;
	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
	result = g_esp + 0x14u;
	inset = float_to_bits((float)x87_round(f0 + f0));
	vector3_2 = saved_point;
	box = LevelBoundsMin_VA;
	BoxClampPointToInsetBox(box, vector3_2, inset, result);
	esi = saved_steering_handle;
	if ((esi & 0x3F800u) != 0u)
	{
		level_bounds_steering_handle = esi;
		GameObjectDestroy(level_bounds_steering_handle, &ignored_3, &ignored, &ignored_2);
		start_data_size = 0x28u;
		start_data = g_esp + 0xCu;
		type = 0u;
		family = 0xAu;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x34u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		level_bounds_steering_handle = esi;
		GameObjectFromHandle(level_bounds_steering_handle, &level_bounds_steering, &ignored, &ignored_2);
	}
	else
		level_bounds_steering = GameObjectLastObject;
	if (level_bounds_steering == 0u)
	{
		level_bounds_steering_handle = esi;
		GameObjectDestroy(level_bounds_steering_handle, &ignored_3, &ignored, &ignored_2);
		start_data_size = 0x28u;
		start_data = g_esp + 0xCu;
		type = 0u;
		family = 0xAu;
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x34u;
		return eax;
	}
	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
	MEM32(g_esp + 0x28u) = LevelBoundsSteering_alert(level_bounds_steering);
	MEM32(g_esp + 0x2Cu) = LevelBoundsSteering_mode(level_bounds_steering);
	stack_1FFFFC = float_to_bits((float)f0);
	MEM32(g_esp + 0x30u) = LevelBoundsSteering_next_change(level_bounds_steering);
	stack_3C = level_bounds_steering + 0xCu;
	stack_40 = g_esp;
	ebx = stack_3C;
	vector3 = saved_point;
	eax = stack_40;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_3C = g_esp;
	stack_40 = g_esp;
	ebx = stack_40;
	ecx = stack_3C;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (x87_round(x87_float(stack_1FFFFC) * x87_float(stack_1FFFFC)) < x87_float(stack))
	{
		data_size = 0x28u;
		data = g_esp + 0xCu;
		level_bounds_steering_handle_2 = esi;
		sender = 0u;
		message_id = 0xFFF9u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, level_bounds_steering_handle_2, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
	}
	eax = esi;
	g_esp = g_esp + 0x34u;
	return eax;
}

/* Sets up a rolling weighted average of floats (mode 0) or vectors (mode 1): its decay (0 to 1), a ring
   of duration x 33 samples (1 at least, capacity at most) and the ring's buffer. */
void WeightedAverageInit(uint32_t average, uint32_t mode, uint32_t decay, uint32_t duration, uint32_t capacity)
{
	uint32_t capacity_2 = 0, count = 0, eax = 0, edi = 0, edx = 0, ignored = 0, mode_2 = 0, size = 0, weighted_average = 0;
	uint32_t t2 = 0;
	uint64_t t1 = 0;
	double f0 = 0;

	mode_2 = mode;
	weighted_average = average;
	WeightedAverage_mode(weighted_average) = mode_2;
	if (!(x87_float(decay) < 0.0f))
	{
		if (!(x87_float(decay) > 1.0))
			f0 = x87_float(decay);
		else
			f0 = 1.0;
	}
	else
		f0 = 0.0f;
	WeightedAverage_decay(weighted_average) = (float)f0;
	capacity_2 = capacity;
	WeightedAverage_duration(weighted_average) = duration;
	WeightedAverage_capacity(weighted_average) = capacity_2;
	t1 = x87_ftol(x87_round(x87_float(duration) * 33.0));
	eax = t1;
	edx = t1 >> 32;
	if (eax != 0u)
	{
		if (capacity_2 < eax)
			eax = capacity_2;
	}
	else
		eax = 1u;
	edi = 0u;
	WeightedAverage_length(weighted_average) = eax;
	t2 = mode_2;
	eax = t2;
	WeightedAverage_newest(weighted_average) = 0u;
	WeightedAverage_count(weighted_average) = 0u;
	WeightedAverage_mean_BITS(weighted_average) = 0u;
	WeightedAverage_mean_vector_BITS(weighted_average)[0] = 0u;
	WeightedAverage_mean_vector_BITS(weighted_average)[1] = 0u;
	WeightedAverage_mean_vector_BITS(weighted_average)[2] = 0u;
	if (t2 == 0u)
	{
		size = 4u;
		count = capacity_2;
		g_edx = edx;
		x86_call(crt_calloc, 0x00104E34u, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		WeightedAverage_float_samples(weighted_average) = eax;
		WeightedAverage_vector_samples(weighted_average) = edi;
		return;
	}
	if (eax != 1u)
		return;
	size = 0xCu;
	count = capacity_2;
	WeightedAverage_float_samples(weighted_average) = edi;
	g_edx = edx;
	x86_call(crt_calloc, 0x00104E21u, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	WeightedAverage_vector_samples(weighted_average) = eax;
}

/* Frees a rolling average's sample buffer. */
void WeightedAverageFree(uint32_t edx, uint32_t average)
{
	uint32_t float_samples = 0, ignored = 0, ignored_2 = 0, ptr = 0, vector_samples = 0, weighted_average = 0;

	weighted_average = average;
	float_samples = WeightedAverage_float_samples(weighted_average);
	if (float_samples != 0u)
	{
		ptr = float_samples;
		g_edx = edx;
		x86_call(crt_free, 0x00104E62u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
	}
	vector_samples = WeightedAverage_vector_samples(weighted_average);
	if (vector_samples == 0u)
		return;
	ptr = vector_samples;
	g_edx = edx;
	x86_call(crt_free, 0x00000000u, 1, ptr);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
}

/* Adds a sample to a rolling average's ring, over the oldest once the ring holds its length. */
void WeightedAveragePush(uint32_t average, uint32_t sample)
{
	uint32_t count = 0, ecx = 0, esi = 0, length = 0, sample_2 = 0, weighted_average = 0;
	uint32_t t1 = 0;

	weighted_average = average;
	count = WeightedAverage_count(weighted_average);
	length = WeightedAverage_length(weighted_average);
	if (length <= count)
	{
		esi = WeightedAverage_newest(weighted_average) + 1u;
		WeightedAverage_newest(weighted_average) = esi;
		if (esi == length)
			WeightedAverage_newest(weighted_average) = 0u;
	}
	else
	{
		WeightedAverage_newest(weighted_average) = count;
		WeightedAverage_count(weighted_average) = count + 1u;
	}
	t1 = WeightedAverage_mode(weighted_average);
	ecx = t1;
	if (t1 == 0u)
	{
		MEM32(WeightedAverage_float_samples(weighted_average) + WeightedAverage_newest(weighted_average) * 4u) = MEM32(sample);
		return;
	}
	if (ecx != 1u)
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
	uint32_t count = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, float_samples = 0, weighted_average = 0;
	uint32_t stack = 0, stack_8 = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t5 = 0;
	double decay = 0, f0 = 0, f1 = 0, t4 = 0;

	stack_200000 = average;
	weighted_average = stack_200000;
	count = WeightedAverage_count(weighted_average);
	decay = (double)WeightedAverage_decay(weighted_average);
	edx = WeightedAverage_length(weighted_average);
	stack_200000 = float_to_bits((float)decay);
	stack_8 = 0x3F800000u;
	if (count < edx)
		edx = count;
	eax = WeightedAverage_newest(weighted_average);
	stack = float_to_bits((float)decay);
	float_samples = WeightedAverage_float_samples(weighted_average);
	f0 = FLOAT_AT(float_samples + eax * 4u);
	esi = edx - 1u;
	eax--;
	ebx = 1u;
	if ((int32_t)esi < 4)
		f1 = x87_float(stack_8);
	else
	{
		edi = 4u;
		do
		{
			if ((int32_t)eax < 0)
				eax = esi;
			t1 = eax - 1u;
			eax = t1;
			f0 = x87_round(f0 + x87_round(x87_float(stack_200000) * FLOAT_AT(float_samples + eax * 4u + 4u)));
			stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) + x87_float(stack_200000)));
			stack_200000 = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_200000)));
			if ((int32_t)t1 < 0)
				eax = esi;
			t2 = eax - 1u;
			eax = t2;
			f0 = x87_round(f0 + x87_round(x87_float(stack_200000) * FLOAT_AT(float_samples + eax * 4u + 4u)));
			stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) + x87_float(stack_200000)));
			stack_200000 = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_200000)));
			if ((int32_t)t2 < 0)
				eax = esi;
			t3 = eax - 1u;
			eax = t3;
			f0 = x87_round(f0 + x87_round(x87_float(stack_200000) * FLOAT_AT(float_samples + eax * 4u + 4u)));
			stack_8 = float_to_bits((float)x87_round(x87_float(stack_8) + x87_float(stack_200000)));
			stack_200000 = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_200000)));
			if ((int32_t)t3 < 0)
				eax = esi;
			edi += 4u;
			f1 = x87_round(x87_float(stack_200000) * FLOAT_AT(float_samples + eax * 4u));
			eax--;
			ebx += 4u;
			f0 = x87_round(f0 + f1);
			f1 = x87_round(x87_float(stack_8) + x87_float(stack_200000));
			stack_8 = float_to_bits((float)f1);
			stack_200000 = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_200000)));
		} while ((int32_t)edi < (int32_t)edx);
	}
	if ((int32_t)edx <= (int32_t)ebx)
	{
		t4 = f1;
		WeightedAverage_mean(weighted_average) = (float)x87_round(f0 / t4);
		return;
	}
	edx -= ebx;
	do
	{
		if ((int32_t)eax < 0)
			eax = esi;
		eax--;
		t5 = edx;
		edx = t5 - 1u;
		f0 = x87_round(f0 + x87_round(x87_float(stack_200000) * FLOAT_AT(float_samples + eax * 4u + 4u)));
		f1 = x87_round(f1 + x87_float(stack_200000));
		stack_200000 = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_200000)));
	} while (t5 != 1u);
	t4 = f1;
	WeightedAverage_mean(weighted_average) = (float)x87_round(f0 / t4);
}

/* Works out a vector average's mean: the samples from the newest back, each weighing decay times the one
   after it, over the sum of the weights. */
void WeightedAverageComputeVector(uint32_t eax)
{
	uint32_t count = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, newest = 0, weighted_average = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0;
	uint32_t t4 = 0;
	double decay = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	weighted_average = eax;
	count = WeightedAverage_count(weighted_average);
	decay = (double)WeightedAverage_decay(weighted_average);
	g_esp = g_esp - 0xCu;
	stack_24 = float_to_bits((float)decay);
	edi = WeightedAverage_length(weighted_average);
	stack_20 = 0x3F800000u;
	if (count < edi)
		edi = count;
	stack = float_to_bits((float)decay);
	newest = WeightedAverage_newest(weighted_average);
	ecx = WeightedAverage_vector_samples(weighted_average) + newest * 3u * 4u;
	MEM32(g_esp) = MEM32(ecx);
	MEM32(g_esp + 4u) = MEM32(ecx + 4u);
	MEM32(g_esp + 8u) = MEM32(ecx + 8u);
	edx = newest - 1u;
	if ((int32_t)edi > 1)
	{
		stack_18 = g_esp;
		stack_1C = g_esp;
		ebp = edi - 1u;
		do
		{
			if ((int32_t)edx < 0)
				edx = edi - 1u;
			stack_14 = WeightedAverage_vector_samples(weighted_average) + edx * 3u * 4u;
			ebx = stack_14;
			ecx = stack_18;
			eax_2 = stack_1C;
			t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_24));
			t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_24)) + FLOAT_AT(ecx));
			t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_24)) + FLOAT_AT(ecx + 4u));
			MEMF(eax_2 + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
			MEMF(eax_2) = (float)t2;
			MEMF(eax_2 + 4u) = (float)t3;
			edx--;
			t4 = ebp;
			ebp = t4 - 1u;
			stack_20 = float_to_bits((float)x87_round(x87_float(stack_20) + x87_float(stack_24)));
			stack_24 = float_to_bits((float)x87_round(x87_float(stack) * x87_float(stack_24)));
		} while (t4 != 1u);
	}
	stack_18 = g_esp;
	stack_14 = weighted_average + 0x20u;
	stack = float_to_bits((float)x87_round(1.0 / x87_float(stack_20)));
	ebx = stack_18;
	eax_2 = stack_14;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack));
	t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t5;
	g_esp = g_esp + 0xCu;
}

/* Writes out the weighted mean of a rolling average's samples, a float (mode 0) or a vector (mode 1):
   the newest weighs 1 and each older one decay times the one after it. */
void WeightedAverageGet(uint32_t average, uint32_t out)
{
	uint32_t eax = 0, weighted_average = 0, weighted_average_2 = 0, weighted_average_3 = 0;
	uint32_t saved_out = 0;
	uint32_t t1 = 0;

	saved_out = out;
	weighted_average = average;
	t1 = WeightedAverage_mode(weighted_average);
	eax = t1;
	if (t1 == 0u)
	{
		weighted_average_3 = weighted_average;
		WeightedAverageComputeFloat(weighted_average_3);
		MEM32(saved_out) = WeightedAverage_mean_BITS(weighted_average);
		return;
	}
	if (eax != 1u)
		return;
	weighted_average_2 = weighted_average;
	WeightedAverageComputeVector(weighted_average_2);
	eax = saved_out;
	MEM32(eax) = WeightedAverage_mean_vector_BITS(weighted_average)[0];
	MEM32(eax + 4u) = WeightedAverage_mean_vector_BITS(weighted_average)[1];
	MEM32(eax + 8u) = WeightedAverage_mean_vector_BITS(weighted_average)[2];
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
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SteeringFinish(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SteeringClearEntitySlot_entry(void)
{
	SteeringClearEntitySlot(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectPointAtOffset_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	ObjectPointAtOffset(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &ebx_out, &esi_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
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
	g_eax = StrafeAttackSteeringUpdateStrafeLeft(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StrafeAttackSteeringUpdateTurnPositive_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrafeAttackSteeringUpdateTurnPositive(g_ebp, ARG32(0), ARG32(1));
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
	g_eax = TurnToTargetSteeringUpdate(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	g_eax = FollowAtOffsetSteeringUpdate(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowAtOffsetSteeringInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowAtOffsetSteeringInit(g_ebx, g_esi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowAtOffsetSteering_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowAtOffsetSteering_StateMachine(g_ebx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	g_eax = FollowPathSteering_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	g_eax = SteeringFaceTarget(g_ebp, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FaceObjectSteeringUpdate_entry(void)
{
	g_eax = FaceObjectSteeringUpdate(g_ebp, ARG32(1));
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
	g_eax = TurnToPointSteeringUpdateTurn(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	g_eax = TurnToPointSteeringUpdateHold(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	g_eax = LevelBoundsSteeringUpdateTurn(g_ebx, ARG32(0), ARG32(1));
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
