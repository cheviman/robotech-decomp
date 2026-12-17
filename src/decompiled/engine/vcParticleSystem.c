/**
 *    Name:        engine/vcParticleSystem.c
 *    Description: the engine's vcParticleSystem class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcParticleSystem class create: a scene object of 0x1A8 bytes with its particle settings at their
   starts (+0x168 0.05, +0x16C 1.0, +0x178 the 0x32 particles it has room for) and its object (+0xC8)
   empty. */
uint32_t vcParticleSystem_Create(uint32_t edx, uint32_t handle)
{
	uint32_t allocation = 0, vc_particle_system = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00131F6Eu, 2, 1u, 0x1A8u);
	allocation = g_eax;
	vc_particle_system = allocation;
	vcParticleSystem_object(vc_particle_system) = 0u;
	Vector3_x(vcParticleSystem_acceleration_VA(vc_particle_system)) = 0.0f;
	Vector3_y(vcParticleSystem_acceleration_VA(vc_particle_system)) = -9.8f;
	Vector3_z(vcParticleSystem_acceleration_VA(vc_particle_system)) = 0.0f;
	vcSceneObjectInit(handle_2, vc_particle_system, 0x16u);
	vcParticleSystem_hit_layers(vc_particle_system) = 0u;
	vcParticleSystem_fade_in_ms(vc_particle_system) = 0u;
	vcParticleSystem_frames_across(vc_particle_system) = 1u;
	vcParticleSystem_frames_down(vc_particle_system) = 1u;
	vcParticleSystem_frame(vc_particle_system) = -1;
	vcParticleSystem_animate_frames(vc_particle_system) = 1u;
	vcParticleSystem_streak_length(vc_particle_system) = 0.05f;
	vcParticleSystem_end_size_scale(vc_particle_system) = 1.0;
	vcParticleSystem_particle_capacity(vc_particle_system) = 0x32;
	return vc_particle_system;
}

/* The vcParticleSystem class destroy: lets go of the object it draws with (+0xC8), frees its particle
   array (+0x180), takes it out of the scene and frees it. */
uint32_t vcParticleSystem_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t result = 0, system_handle = 0, vc_particle_system = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_particle_system = object;
	vcObjectRelease(vcParticleSystem_object(vc_particle_system));
	g_edx = edx;
	x86_call(crt_free, 0x0013201Du, 1, vcParticleSystem_particles(vc_particle_system));
	system_handle = handle_2;
	vcSceneObjectRemove(system_handle, vc_particle_system);
	g_edx = system_handle;
	x86_call(crt_free, 0x0013202Eu, 1, vc_particle_system);
	result = g_eax;
	return result;
}

/* The vcParticleSystem size in bytes: 0x1F0 and 72 for each of its particles (the room it has, +0x178),
   plus its object size when asked with the children. */
uint32_t vcParticleSystem_GetSize(uint32_t object, uint32_t what)
{
	uint32_t own_size = 0, size = 0, vc_particle_system = 0, what_2 = 0;

	vc_particle_system = object;
	what_2 = what;
	own_size = vcParticleSystem_particle_capacity(vc_particle_system) * 9u * 8u + 0x1F0u;
	if (what_2 == 0u)
		return own_size;
	size = vcObjectGetSize(vcParticleSystem_object(vc_particle_system), what_2);
	size += own_size;
	return size;
}

/* Takes a free particle of a system and sets it at a position with a velocity and a size, its life,
   color, frame and turn from the system's settings; hands back the particle, or 0 when none is free. */
void vcParticleSystemNewParticle(uint32_t position, uint32_t vc_particle_system, uint32_t velocity, uint32_t size, uint32_t *p_particle, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t color = 0, color_count = 0, ecx_2 = 0, free_particle = 0, ignored = 0, last_frame = 0, life_ms = 0, size_2 = 0, vc_particle = 0, vector3 = 0;
	uint32_t stack = 0;
	double f1 = 0, random_spread = 0, random_unit = 0, turn_cos = 0, t1 = 0;

	stack = ecx;
	vector3 = velocity;
	free_particle = vcParticleSystem_free_particle(vc_particle_system);
	if (free_particle == 0u)
	{
		*p_particle = 0u;
		ecx_2 = stack;
		*p_ecx = ecx_2;
		return;
	}
	vcParticleSystem_live_count(vc_particle_system)++;
	vc_particle = vcParticleSystem_particles(vc_particle_system);
	vcParticleSystem_free_particle(vc_particle_system) = vcParticle_next(free_particle);
	vcParticle_next(free_particle) = vcParticle_next(vc_particle);
	vcParticle_next(vcParticleSystem_particles(vc_particle_system)) = free_particle;
	vcParticle_flags(free_particle) = 0u;
	random_spread = vcRandomSpread();
	f1 = (double)(int32_t)vcParticleSystem_life_spread_ms(vc_particle_system);
	if ((int32_t)vcParticleSystem_life_spread_ms(vc_particle_system) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	life_ms = x87_ftol(x87_round(random_spread * f1)) + vcParticleSystem_life_ms(vc_particle_system);
	vcParticle_life_ms(free_particle) = life_ms;
	vcParticle_life_left_ms(free_particle) = life_ms;
	Vector3_x(vcParticle_position_VA(free_particle)) = Vector3_x(position);
	Vector3_y(vcParticle_position_VA(free_particle)) = Vector3_y(position);
	Vector3_z(vcParticle_position_VA(free_particle)) = Vector3_z(position);
	Vector3_x(vcParticle_tail_position_VA(free_particle)) = Vector3_x(position);
	Vector3_y(vcParticle_tail_position_VA(free_particle)) = Vector3_y(position);
	Vector3_z(vcParticle_tail_position_VA(free_particle)) = Vector3_z(position);
	Vector3_x(vcParticle_velocity_VA(free_particle)) = Vector3_x(vector3);
	ecx_2 = Vector3_y_BITS(vector3);
	Vector3_y_BITS(vcParticle_velocity_VA(free_particle)) = ecx_2;
	Vector3_z(vcParticle_velocity_VA(free_particle)) = Vector3_z(vector3);
	if (vcParticleSystem_animate_frames(vc_particle_system) == 0u)
	{
		random_unit = vcRandomUnit();
		last_frame = vcParticleSystem_frames_down(vc_particle_system) * vcParticleSystem_frames_across(vc_particle_system) - 1u;
		stack = last_frame;
		f1 = (double)(int32_t)last_frame;
		if ((int32_t)last_frame < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		vcParticle_frame(free_particle) = x87_ftol(x87_round(random_unit * f1));
	}
	else
		vcParticle_frame(free_particle) = 0xFFFFFFFFu;
	color_count = vcParticleSystem_color_count(vc_particle_system);
	if (color_count != 0u)
	{
		if (color_count != 1u)
		{
			random_unit = vcRandomUnit();
			vcParticle_color(free_particle) = vcParticleSystem_colors(vc_particle_system)[(int32_t)((uint32_t)x87_ftol(x87_round(random_unit * (double)(int32_t)vcParticleSystem_color_count(vc_particle_system))))] & 0xFFFFFFu;
		}
		else
		{
			ecx_2 = vcParticleSystem_colors(vc_particle_system)[0] & 0xFFFFFFu;
			vcParticle_color(free_particle) = ecx_2;
		}
	}
	else
		vcParticle_color(free_particle) = 0xFFFFFFu;
	if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 0x40u) != 0u)
	{
		color = ColorGetPackedVertexColor();
		ColorAveragePacked(vcParticle_color(free_particle), color, &color, &ecx_2, &ignored);
		vcParticle_color(free_particle) = color;
	}
	if ((double)vcParticleSystem_collide_fraction(vc_particle_system) >= 1.0)
		vcParticle_flags(free_particle) |= 1u;
	else
	{
		random_unit = vcRandomUnit();
		if (random_unit < (double)vcParticleSystem_collide_fraction(vc_particle_system))
			vcParticle_flags(free_particle) |= 1u;
	}
	size_2 = size;
	vcParticle_size_BITS(free_particle) = size_2;
	if ((int8_t)((uint8_t)vcParticleSystem_flags(vc_particle_system)) < 0)
	{
		vcParticle_turn_cos(free_particle) = 1.0;
		vcParticle_turn_sin(free_particle) = -1.0;
		*p_particle = free_particle;
		ecx_2 = stack;
		*p_ecx = ecx_2;
		return;
	}
	turn_cos = vcRandomSpread();
	vcParticle_turn_cos(free_particle) = (float)turn_cos;
	random_spread = vcRandomSpread();
	f1 = (double)vcParticle_turn_cos(free_particle);
	*p_particle = free_particle;
	f1 = x87_round(1.0 / x87_round(sqrt(x87_round(x87_round(random_spread * random_spread) + x87_round(f1 * f1)))));
	vcParticle_turn_cos(free_particle) = (float)x87_round(f1 * (double)vcParticle_turn_cos(free_particle));
	t1 = f1;
	vcParticle_turn_sin(free_particle) = (float)x87_round(random_spread * t1);
	ecx_2 = stack;
	*p_ecx = ecx_2;
}

/* Links a particle system's particles into its free list, keeping the first as the head of the live
   ones, with none alive. */
void ObjectBuildElementFreeList(uint32_t vc_particle_system)
{
	uint32_t edi = 0, next_particle = 0, particle = 0, particles_end = 0;

	particle = vcParticleSystem_particles(vc_particle_system);
	edi = 0u;
	vcParticle_next(particle) = 0u;
	vcParticle_life_left_ms(particle) = -1;
	particles_end = vcParticleSystem_particles(vc_particle_system) + vcParticleSystem_particle_capacity(vc_particle_system) * 9u * 8u;
	particle += 0x48u;
	vcParticleSystem_free_particle(vc_particle_system) = particle;
	if (particle != particles_end)
	{
		do
		{
			next_particle = particle + 0x48u;
			vcParticle_next(particle) = next_particle;
			vcParticle_life_left_ms(particle) = edi;
			particle = next_particle;
		} while (particle != particles_end);
	}
	vcParticle_next(particle) = edi;
	vcParticleSystem_live_count(vc_particle_system) = edi;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[12];
	uint32_t at_18;
	float at_1C;
	uint32_t at_20;
	uint32_t at_24[2];
	uint32_t hit_layers;
	uint32_t at_30[5];
	union { uint32_t u; float f; } at_44[3];
	uint32_t at_50;
	union { uint32_t u; float f; } at_54;
	uint32_t at_58;
	uint8_t gap_5C[12];
	union { uint32_t u; float f; } at_68;
	float at_6C;
	float velocity_y;
	float velocity_z;
	float at_78[3];
	uint32_t at_84[3];
	uint32_t at_90[3];
	uint32_t at_9C[3];
	union { uint32_t u; float f; } at_A8;
	union { uint32_t u; float f; } at_AC[4];
	uint8_t gap_BC[36];
	float at_E0[3];
	float at_EC[3];
	uint32_t at_F8[2];
	union { uint32_t u; float f; } at_100;
} vcParticleSystem_InUse_Locals;

/* The vcParticleSystem class per-frame update (its in_use callback, given the time): spawns the
   particles that came due since the last time (the system's rate a second, for as long as it emits),
   each at a random spot of its emitter box with a random direction and speed
   (vcParticleSystemNewParticle), then widens the system's box to hold them. Hands back 1 while it is
   alive, 0 when its life is over, or at once while it is paused. */
uint32_t vcParticleSystem_InUse(uint32_t handle, uint32_t object, uint32_t time)
{
	vcParticleSystem_InUse_Locals *local = NULL;
	uint8_t flags_2 = 0;
	uint32_t acceleration = 0, age_ms = 0, back_direction = 0, back_direction_2 = 0, back_direction_3 = 0, bounds_max = 0, bounds_max_2 = 0, bounds_min = 0, bounds_min_2 = 0, eax = 0, ecx = 0, edx = 0, emit_duration_ms = 0, emit_duration_ms_2 = 0, emit_velocity = 0, emit_velocity_2 = 0, emitter_offset = 0, flags = 0, frame = 0, hit_callback = 0, hit_layers = 0, hit_normal = 0, hit_normal_2 = 0, ignore_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_position = 0, life_left_ms = 0, live_count = 0, local_velocity = 0, movement = 0, movement_2 = 0, next = 0, next_spawn = 0, old_position = 0, position = 0, position_2 = 0, position_3 = 0, position_4 = 0, ray_direction = 0, ray_direction_2 = 0, reflection = 0, reflection_2 = 0, since_spawn_ms = 0, size_margin = 0, spawn_count = 0, spawn_position = 0, spawn_velocity = 0, streak = 0, system_position = 0, system_position_2 = 0, tail_position = 0, time_2 = 0, vc_particle = 0, vc_particle_system = 0, vc_particle_system_2 = 0, vector3 = 0, velocity = 0, velocity_2 = 0, velocity_3 = 0, velocity_step = 0, velocity_step_2 = 0;
	uint32_t system_position_3 = 0, time_3 = 0, handle_2 = 0;
	float stack_1FFFFC = 0;
	uint8_t t1 = 0;
	float hit_x_tail = 0, hit_y = 0, hit_y_tail = 0, hit_z = 0, hit_z_tail = 0, system_position_y = 0, system_position_z = 0, velocity_y = 0, velocity_z = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, length = 0, random_spread = 0, random_unit = 0, x = 0, y = 0, y_2 = 0, z = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0;

	g_esp = g_esp - 0x108u;
	frame = g_esp;
	local = (vcParticleSystem_InUse_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	time_3 = time;
	vc_particle_system = object;
	t1 = ((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 4u;
	local->at_20 = vc_particle_system;
	if (t1 != 0u)
	{
		g_esp = g_esp + 0x108u;
		return 0u;
	}
	age_ms = vcParticleSystem_age_ms(vc_particle_system);
	local->at_AC[3].u = vc_particle_system + 0x194u;
	local->at_A8.u = vc_particle_system + 0x24u;
	vcParticleSystem_age_ms(vc_particle_system) = age_ms + 0x21u;
	system_position = local->at_A8.u;
	last_position = local->at_AC[3].u;
	movement_2 = frame + 0xD4u;
	y = x87_round(FLOAT_AT(system_position + 4u) - (double)Vector3_y(last_position));
	t2 = x87_round(FLOAT_AT(system_position + 8u) - (double)Vector3_z(last_position));
	Vector3_x(movement_2) = (float)x87_round(FLOAT_AT(system_position) - (double)Vector3_x(last_position));
	Vector3_y(movement_2) = (float)y;
	Vector3_z(movement_2) = (float)t2;
	f0 = x87_round((double)vcParticleSystem_inherit_velocity(vc_particle_system) * 30.30303f);
	local->at_A8.u = frame + 0xD4u;
	stack_1FFFFC = (float)f0;
	local->at_AC[3].u = frame + 0xD4u;
	movement = local->at_A8.u;
	movement_2 = local->at_AC[3].u;
	y = x87_round((double)Vector3_y(movement) * stack_1FFFFC);
	t3 = x87_round((double)Vector3_z(movement) * stack_1FFFFC);
	Vector3_x(movement_2) = (float)x87_round((double)Vector3_x(movement) * stack_1FFFFC);
	Vector3_y(movement_2) = (float)y;
	Vector3_z(movement_2) = (float)t3;
	local->at_A8.u = vc_particle_system + 0xBCu;
	local->at_AC[3].u = frame + 0xC8u;
	acceleration = local->at_A8.u;
	velocity_step_2 = local->at_AC[3].u;
	y = x87_round((double)Vector3_y(acceleration) * x87_float(0x3D072B02u));
	t4 = x87_round((double)Vector3_z(acceleration) * x87_float(0x3D072B02u));
	Vector3_x(velocity_step_2) = (float)x87_round((double)Vector3_x(acceleration) * x87_float(0x3D072B02u));
	Vector3_y(velocity_step_2) = (float)y;
	Vector3_z(velocity_step_2) = (float)t4;
	flags = vcParticleSystem_flags(vc_particle_system);
	if ((flags & 0x30u) == 0u)
	{
		if ((flags & 8u) == 0u)
		{
			time_2 = time;
			since_spawn_ms = time_2 - vcParticleSystem_last_spawn(vc_particle_system);
			f0 = (double)(int32_t)since_spawn_ms;
			if ((int32_t)since_spawn_ms < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			spawn_count = x87_ftol(x87_round(x87_round(f0 * 0.001f) * (double)vcParticleSystem_rate(vc_particle_system)));
			if ((int32_t)spawn_count > 0)
				vcParticleSystem_last_spawn(vc_particle_system) = time_2;
			emit_duration_ms_2 = vcParticleSystem_emit_duration_ms(vc_particle_system);
			if (emit_duration_ms_2 != 0u && emit_duration_ms_2 < vcParticleSystem_age_ms(vc_particle_system))
				spawn_count = 0u;
		}
		else
		{
			spawn_count = x87_ftol((double)vcParticleSystem_rate(vc_particle_system));
			vcParticleSystem_flags(vc_particle_system) = flags & ~0x1000u;
		}
		local->at_AC[3].u = 0u;
		if ((int32_t)spawn_count > 0)
		{
			system_position_3 = vc_particle_system + 0x24u;
			local->at_58 = frame + 0x78u;
			local->at_54.u = frame + 0x84u;
			local->at_68.u = frame + 0xE0u;
			local->at_50 = frame + 0xBCu;
			ecx = frame + 0xBCu;
			local->at_F8[1] = ecx;
			local->at_100.u = frame + 0xD4u;
			local->at_F8[0] = frame + 0x5Cu;
			do
			{
				random_spread = vcRandomSpread();
				local->at_78[0] = (float)x87_round(x87_round(random_spread * (double)Vector3_x(vcParticleSystem_emitter_size_VA(vc_particle_system))) * 0.5);
				random_spread = vcRandomSpread();
				local->at_78[1] = (float)x87_round(x87_round(random_spread * (double)Vector3_y(vcParticleSystem_emitter_size_VA(vc_particle_system))) * 0.5);
				random_spread = vcRandomSpread();
				local->at_78[2] = (float)x87_round(x87_round(random_spread * (double)Vector3_z(vcParticleSystem_emitter_size_VA(vc_particle_system))) * 0.5);
				spawn_position = local->at_54.u;
				vc_particle_system_2 = local->at_20;
				emitter_offset = local->at_58;
				system_position_2 = system_position_3;
				y = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[3] * (double)Vector3_x(emitter_offset)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[4] * (double)Vector3_y(emitter_offset)) + x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[5] * (double)Vector3_z(emitter_offset)))) + FLOAT_AT(system_position_2 + 4u));
				t5 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[6] * (double)Vector3_x(emitter_offset)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[7] * (double)Vector3_y(emitter_offset)) + x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[8] * (double)Vector3_z(emitter_offset)))) + FLOAT_AT(system_position_2 + 8u));
				Vector3_x(spawn_position) = (float)x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[0] * (double)Vector3_x(emitter_offset)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[1] * (double)Vector3_y(emitter_offset)) + x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[2] * (double)Vector3_z(emitter_offset)))) + FLOAT_AT(system_position_2));
				Vector3_y(spawn_position) = (float)y;
				Vector3_z(spawn_position) = (float)t5;
				random_unit = vcRandomUnit();
				stack_1FFFFC = (float)x87_round(random_unit * 3.1415927f);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * (double)vcParticleSystem_spread_angle(vc_particle_system)) * 0.017453292f);
				local->at_A8.f = (float)f0_2;
				local->at_1C = (float)x87_sin(f0_2);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * (double)vcParticleSystem_speed_spread(vc_particle_system)) + (double)vcParticleSystem_speed(vc_particle_system));
				local->at_E0[0] = (float)x87_round(x87_round(x87_cos(stack_1FFFFC) * (double)local->at_1C) * f0_2);
				local->at_E0[1] = (float)x87_round(x87_round(x87_sin(stack_1FFFFC) * (double)local->at_1C) * f0_2);
				local->at_E0[2] = (float)x87_round(x87_cos(x87_float(local->at_A8.u)) * f0_2);
				emit_velocity_2 = local->at_50;
				vc_particle_system_2 = local->at_20;
				local_velocity = local->at_68.u;
				y = x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[5] * (double)Vector3_z(local_velocity)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[4] * (double)Vector3_y(local_velocity)) + x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[3] * (double)Vector3_x(local_velocity))));
				t6 = x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[8] * (double)Vector3_z(local_velocity)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[7] * (double)Vector3_y(local_velocity)) + x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[6] * (double)Vector3_x(local_velocity))));
				Vector3_x(emit_velocity_2) = (float)x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[2] * (double)Vector3_z(local_velocity)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[1] * (double)Vector3_y(local_velocity)) + x87_round((double)vcSceneObject_rotation(vc_particle_system_2)[0] * (double)Vector3_x(local_velocity))));
				Vector3_y(emit_velocity_2) = (float)y;
				Vector3_z(emit_velocity_2) = (float)t6;
				movement = local->at_100.u;
				emit_velocity = local->at_F8[1];
				spawn_velocity = local->at_F8[0];
				y = x87_round((double)Vector3_y(movement) + (double)Vector3_y(emit_velocity));
				t7 = x87_round((double)Vector3_z(movement) + (double)Vector3_z(emit_velocity));
				Vector3_x(spawn_velocity) = (float)x87_round((double)Vector3_x(movement) + (double)Vector3_x(emit_velocity));
				Vector3_y(spawn_velocity) = (float)y;
				Vector3_z(spawn_velocity) = (float)t7;
				random_spread = vcRandomSpread();
				ecx = float_to_bits((float)x87_round(x87_round(random_spread * (double)vcParticleSystem_size_spread(vc_particle_system)) + (double)vcParticleSystem_size(vc_particle_system)));
				vcParticleSystemNewParticle(frame + 0x84u, vc_particle_system, frame + 0x5Cu, ecx, &vc_particle, &ecx);
				if (vc_particle == 0u)
					break;
				next_spawn = local->at_AC[3].u + 1u;
				local->at_AC[3].u = next_spawn;
			} while ((int32_t)next_spawn < (int32_t)spawn_count);
		}
	}
	vc_particle = vcParticleSystem_particles(vc_particle_system);
	next = vcParticle_next(vc_particle);
	if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u) != 0u)
	{
		local->at_90[0] = 0x7F7FFFFFu;
		local->at_90[1] = 0x7F7FFFFFu;
		local->at_90[2] = 0x7F7FFFFFu;
		local->at_9C[0] = 0xFF7FFFFFu;
		local->at_9C[1] = 0xFF7FFFFFu;
		local->at_9C[2] = 0xFF7FFFFFu;
	}
	if (next != 0u)
	{
		do
		{
			life_left_ms = vcParticle_life_left_ms(next) - 0x21u;
			vcParticle_life_left_ms(next) = life_left_ms;
			if ((int32_t)life_left_ms > 0)
			{
				local->at_AC[0].f = Vector3_x(vcParticle_position_VA(next));
				local->at_AC[1].f = Vector3_y(vcParticle_position_VA(next));
				local->at_AC[2].f = Vector3_z(vcParticle_position_VA(next));
				velocity_3 = next + 0x1Cu;
				local->at_F8[1] = frame + 0xC8u;
				local->at_F8[0] = velocity_3;
				local->at_100.u = velocity_3;
				velocity = local->at_F8[0];
				velocity_step = local->at_F8[1];
				velocity_2 = local->at_100.u;
				y = x87_round((double)Vector3_y(velocity) + (double)Vector3_y(velocity_step));
				t8 = x87_round((double)Vector3_z(velocity) + (double)Vector3_z(velocity_step));
				Vector3_x(velocity_2) = (float)x87_round((double)Vector3_x(velocity) + (double)Vector3_x(velocity_step));
				Vector3_y(velocity_2) = (float)y;
				Vector3_z(velocity_2) = (float)t8;
				if ((double)vcParticleSystem_max_speed(vc_particle_system) > 0.0f)
				{
					x = -(double)vcParticleSystem_max_speed(vc_particle_system);
					if (!(x > (double)Vector3_x(velocity_3)))
					{
						if (!((double)Vector3_x(velocity_3) > (double)vcParticleSystem_max_speed(vc_particle_system)))
							x = (double)Vector3_x(velocity_3);
						else
							x = (double)vcParticleSystem_max_speed(vc_particle_system);
					}
					Vector3_x(velocity_3) = (float)x;
					y_2 = -(double)vcParticleSystem_max_speed(vc_particle_system);
					if (!(y_2 > (double)Vector3_y(vcParticle_velocity_VA(next))))
					{
						if (!((double)Vector3_y(vcParticle_velocity_VA(next)) > (double)vcParticleSystem_max_speed(vc_particle_system)))
							y_2 = (double)Vector3_y(vcParticle_velocity_VA(next));
						else
							y_2 = (double)vcParticleSystem_max_speed(vc_particle_system);
					}
					Vector3_y(vcParticle_velocity_VA(next)) = (float)y_2;
					z = -(double)vcParticleSystem_max_speed(vc_particle_system);
					if (!(z > (double)Vector3_z(vcParticle_velocity_VA(next))))
					{
						if (!((double)Vector3_z(vcParticle_velocity_VA(next)) > (double)vcParticleSystem_max_speed(vc_particle_system)))
							z = (double)Vector3_z(vcParticle_velocity_VA(next));
						else
							z = (double)vcParticleSystem_max_speed(vc_particle_system);
					}
					Vector3_z(vcParticle_velocity_VA(next)) = (float)z;
				}
				local->at_F8[0] = velocity_3;
				position_4 = next + 4u;
				local->at_50 = 0x3D072B02u;
				local->at_F8[1] = position_4;
				local->at_100.u = position_4;
				velocity = local->at_F8[0];
				position = local->at_F8[1];
				vector3 = local->at_100.u;
				t9 = x87_round(x87_round((double)Vector3_x(velocity) * x87_float(local->at_50)) + (double)Vector3_x(position));
				t10 = x87_round(x87_round((double)Vector3_y(velocity) * x87_float(local->at_50)) + (double)Vector3_y(position));
				Vector3_z(vector3) = (float)x87_round(x87_round((double)Vector3_z(velocity) * x87_float(local->at_50)) + (double)Vector3_z(position));
				Vector3_x(vector3) = (float)t9;
				Vector3_y(vector3) = (float)t10;
				if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 2u) != 0u)
				{
					local->at_F8[1] = next + 0x10u;
					local->at_F8[0] = position_4;
					local->at_100.u = frame + 0x5Cu;
					position_2 = local->at_F8[0];
					tail_position = local->at_F8[1];
					vector3 = local->at_100.u;
					f1 = x87_round((double)Vector3_y(position_2) - (double)Vector3_y(tail_position));
					t11 = x87_round((double)Vector3_z(position_2) - (double)Vector3_z(tail_position));
					MEMF(vector3) = (float)x87_round((double)Vector3_x(position_2) - (double)Vector3_x(tail_position));
					MEMF(vector3 + 4u) = (float)f1;
					MEMF(vector3 + 8u) = (float)t11;
					local->at_100.u = frame + 0x5Cu;
					streak = local->at_100.u;
					f0 = x87_round(x87_round((double)Vector3_z(streak) * (double)Vector3_z(streak)) + x87_round(x87_round((double)Vector3_y(streak) * (double)Vector3_y(streak)) + x87_round((double)Vector3_x(streak) * (double)Vector3_x(streak))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t12 = x87_round((double)Vector3_y(streak) * f1);
						t13 = x87_round(f3 * (double)Vector3_x(streak));
						Vector3_z(streak) = (float)x87_round((double)Vector3_z(streak) * f3);
						Vector3_y(streak) = (float)t12;
						Vector3_x(streak) = (float)t13;
						stack_1FFFFC = (float)f0;
					}
					else
						stack_1FFFFC = (float)f0;
					f0 = stack_1FFFFC;
					if (stack_1FFFFC > (double)vcParticleSystem_streak_length(vc_particle_system))
						f0 = (double)vcParticleSystem_streak_length(vc_particle_system);
					if (f0 > 0.0001f)
					{
						local->at_100.f = (float)-f0;
						local->at_68.u = frame + 0x5Cu;
						local->at_F8[0] = position_4;
						local->at_F8[1] = next + 0x10u;
						streak = local->at_68.u;
						position = local->at_F8[0];
						vector3 = local->at_F8[1];
						t14 = x87_round(x87_round((double)Vector3_x(streak) * x87_float(local->at_100.u)) + (double)Vector3_x(position));
						t15 = x87_round(x87_round((double)Vector3_y(streak) * x87_float(local->at_100.u)) + (double)Vector3_y(position));
						Vector3_z(vector3) = (float)x87_round(x87_round((double)Vector3_z(streak) * x87_float(local->at_100.u)) + (double)Vector3_z(position));
						Vector3_x(vector3) = (float)t14;
						Vector3_y(vector3) = (float)t15;
					}
				}
				if ((((uint8_t)vcParticle_flags(next)) & 1u) != 0u)
				{
					ecx = local->at_AC[1].u;
					local->at_24[0] = 0u;
					local->at_24[1] = 0u;
					local->hit_layers = 0u;
					local->at_30[0] = 0u;
					local->at_30[1] = 0u;
					local->at_30[2] = 0u;
					local->at_30[3] = 0u;
					local->at_30[4] = 0u;
					local->at_44[0].u = 0u;
					local->at_44[1].u = 0u;
					local->at_44[2].u = 0u;
					local->at_0[0] = local->at_AC[0].u;
					eax = local->at_AC[2].u;
					local->at_0[1] = ecx;
					local->at_F8[0] = position_4;
					local->at_0[2] = eax;
					local->at_F8[1] = frame + 0xACu;
					local->at_100.u = frame + 0xCu;
					position_2 = local->at_F8[0];
					old_position = local->at_F8[1];
					ray_direction_2 = local->at_100.u;
					y = x87_round((double)Vector3_y(position_2) - (double)Vector3_y(old_position));
					t16 = x87_round((double)Vector3_z(position_2) - (double)Vector3_z(old_position));
					Vector3_x(ray_direction_2) = (float)x87_round((double)Vector3_x(position_2) - (double)Vector3_x(old_position));
					Vector3_y(ray_direction_2) = (float)y;
					Vector3_z(ray_direction_2) = (float)t16;
					local->at_100.u = frame + 0xCu;
					ray_direction = local->at_100.u;
					f0 = x87_round(x87_round((double)Vector3_z(ray_direction) * (double)Vector3_z(ray_direction)) + x87_round(x87_round((double)Vector3_y(ray_direction) * (double)Vector3_y(ray_direction)) + x87_round((double)Vector3_x(ray_direction) * (double)Vector3_x(ray_direction))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t17 = x87_round((double)Vector3_y(ray_direction) * f1);
						t18 = x87_round(f3 * (double)Vector3_x(ray_direction));
						Vector3_z(ray_direction) = (float)x87_round((double)Vector3_z(ray_direction) * f3);
						Vector3_y(ray_direction) = (float)t17;
						Vector3_x(ray_direction) = (float)t18;
						local->at_54.f = (float)f0;
					}
					else
						local->at_54.f = (float)f0;
					ignore_object = vcParticleSystem_ignore_object(vc_particle_system);
					hit_layers = vcParticleSystem_hit_layers(vc_particle_system);
					local->at_18 = local->at_54.u;
					local->at_24[0] = ignore_object;
					local->hit_layers = hit_layers;
					SceneHitTreeRaycast(frame, 0u, frame + 0x24u, &vector3, &ignored);
					if (vector3 != 0u && x87_float(local->at_30[1]) > 0.0001f)
					{
						velocity_y = Vector3_y(vcParticle_velocity_VA(next));
						velocity_z = Vector3_z(vcParticle_velocity_VA(next));
						local->at_6C = Vector3_x(vcParticle_velocity_VA(next));
						local->velocity_y = velocity_y;
						local->velocity_z = velocity_z;
						VectorNormalize(frame + 0x6Cu, &ignored_2, &length);
						local->at_68.f = (float)length;
						local->at_58 = 0xBF800000u;
						local->at_F8[1] = frame + 0x6Cu;
						local->at_100.u = frame + 0x6Cu;
						back_direction_2 = local->at_F8[1];
						back_direction_3 = local->at_100.u;
						y = x87_round((double)Vector3_y(back_direction_2) * x87_float(local->at_58));
						t19 = x87_round((double)Vector3_z(back_direction_2) * x87_float(local->at_58));
						Vector3_x(back_direction_3) = (float)x87_round((double)Vector3_x(back_direction_2) * x87_float(local->at_58));
						Vector3_y(back_direction_3) = (float)y;
						Vector3_z(back_direction_3) = (float)t19;
						ecx = local->at_30[3];
						edx = local->at_30[4];
						local->at_84[0] = local->at_30[2];
						local->at_84[1] = ecx;
						local->at_84[2] = edx;
						local->at_100.u = frame + 0x84u;
						local->at_F8[1] = frame + 0x6Cu;
						back_direction_2 = local->at_F8[1];
						hit_normal = local->at_100.u;
						local->at_AC[3].f = (float)x87_round(x87_round((double)Vector3_z(back_direction_2) * (double)Vector3_z(hit_normal)) + x87_round(x87_round((double)Vector3_y(back_direction_2) * (double)Vector3_y(hit_normal)) + x87_round((double)Vector3_x(back_direction_2) * (double)Vector3_x(hit_normal))));
						f0 = x87_float(local->at_AC[3].u);
						local->at_F8[0] = frame + 0x84u;
						local->at_100.f = (float)x87_round(f0 + f0);
						local->at_F8[1] = frame + 0x78u;
						hit_normal_2 = local->at_F8[0];
						reflection_2 = local->at_F8[1];
						y = x87_round((double)Vector3_y(hit_normal_2) * x87_float(local->at_100.u));
						t20 = x87_round((double)Vector3_z(hit_normal_2) * x87_float(local->at_100.u));
						Vector3_x(reflection_2) = (float)x87_round((double)Vector3_x(hit_normal_2) * x87_float(local->at_100.u));
						Vector3_y(reflection_2) = (float)y;
						Vector3_z(reflection_2) = (float)t20;
						local->at_F8[0] = frame + 0x78u;
						velocity_3 = next + 0x1Cu;
						local->at_F8[1] = frame + 0x6Cu;
						local->at_100.u = velocity_3;
						reflection = local->at_F8[0];
						back_direction = local->at_F8[1];
						velocity_2 = local->at_100.u;
						y = x87_round((double)Vector3_y(reflection) - (double)Vector3_y(back_direction));
						t21 = x87_round((double)Vector3_z(reflection) - (double)Vector3_z(back_direction));
						Vector3_x(velocity_2) = (float)x87_round((double)Vector3_x(reflection) - (double)Vector3_x(back_direction));
						Vector3_y(velocity_2) = (float)y;
						Vector3_z(velocity_2) = (float)t21;
						local->at_F8[1] = velocity_3;
						local->at_100.u = velocity_3;
						velocity = local->at_F8[1];
						velocity_2 = local->at_100.u;
						y = x87_round((double)Vector3_y(velocity) * x87_float(local->at_68.u));
						t22 = x87_round((double)Vector3_z(velocity) * x87_float(local->at_68.u));
						Vector3_x(velocity_2) = (float)x87_round((double)Vector3_x(velocity) * x87_float(local->at_68.u));
						Vector3_y(velocity_2) = (float)y;
						Vector3_z(velocity_2) = (float)t22;
						hit_y = local->at_44[1].f;
						vector3 = next + 4u;
						Vector3_x(vector3) = local->at_44[0].f;
						hit_z = local->at_44[2].f;
						Vector3_y(vcParticle_position_VA(next)) = hit_y;
						hit_x_tail = local->at_44[0].f;
						Vector3_z(vcParticle_position_VA(next)) = hit_z;
						hit_y_tail = local->at_44[1].f;
						Vector3_x(vcParticle_tail_position_VA(next)) = hit_x_tail;
						hit_z_tail = local->at_44[2].f;
						Vector3_y(vcParticle_tail_position_VA(next)) = hit_y_tail;
						Vector3_z(vcParticle_tail_position_VA(next)) = hit_z_tail;
						hit_callback = vcParticleSystem_hit_callback(vc_particle_system);
						if (hit_callback != 0u)
						{
							vector3 = x86_icall(hit_callback, 0x00132B42u, 0x00132B44u, 6, handle_2, frame + 0x24u, vector3, frame + 0x84u, local->at_AC[3].u, vcParticleSystem_hit_callback_data(vc_particle_system));
							if (vector3 == 0u)
								vcParticle_life_left_ms(next) = vector3;
						}
					}
				}
				flags_2 = (uint8_t)vcParticleSystem_flags(vc_particle_system);
				if ((flags_2 & 1u) != 0u)
				{
					BoxAddPoint(vector3, next + 4u, frame + 0x90u);
					if ((flags_2 & 2u) != 0u)
						BoxAddPoint(vector3, next + 0x10u, frame + 0x90u);
				}
				vc_particle = next;
				next = vcParticle_next(next);
			}
			else
			{
				vcParticle_next(vc_particle) = vcParticle_next(next);
				vcParticle_next(next) = vcParticleSystem_free_particle(vc_particle_system);
				live_count = vcParticleSystem_live_count(vc_particle_system);
				vcParticleSystem_free_particle(vc_particle_system) = next;
				next = vcParticle_next(vc_particle);
				vcParticleSystem_live_count(vc_particle_system) = live_count - 1u;
			}
		} while (next != 0u);
	}
	if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u) != 0u)
	{
		f0 = x87_round((double)vcParticleSystem_size_spread(vc_particle_system) + (double)vcParticleSystem_size(vc_particle_system));
		local->at_100.u = frame + 0xECu;
		local->at_EC[0] = (float)f0;
		local->at_F8[1] = frame + 0x90u;
		local->at_EC[1] = (float)f0;
		local->at_EC[2] = (float)f0;
		bounds_min = local->at_F8[1];
		size_margin = local->at_100.u;
		bounds_min_2 = frame + 0x90u;
		y = x87_round((double)Vector3_y(bounds_min) - (double)Vector3_y(size_margin));
		t23 = x87_round((double)Vector3_z(bounds_min) - (double)Vector3_z(size_margin));
		Vector3_x(bounds_min_2) = (float)x87_round((double)Vector3_x(bounds_min) - (double)Vector3_x(size_margin));
		Vector3_y(bounds_min_2) = (float)y;
		Vector3_z(bounds_min_2) = (float)t23;
		local->at_100.u = frame + 0xECu;
		local->at_F8[1] = frame + 0x9Cu;
		bounds_max = local->at_F8[1];
		size_margin = local->at_100.u;
		bounds_max_2 = frame + 0x9Cu;
		y = x87_round((double)Vector3_y(bounds_max) + (double)Vector3_y(size_margin));
		t24 = x87_round((double)Vector3_z(bounds_max) + (double)Vector3_z(size_margin));
		Vector3_x(bounds_max_2) = (float)x87_round((double)Vector3_x(bounds_max) + (double)Vector3_x(size_margin));
		Vector3_y(bounds_max_2) = (float)y;
		Vector3_z(bounds_max_2) = (float)t24;
		BoundingBoxTransformToLocal(vc_particle_system + 0x60u, frame + 0x90u, vc_particle_system, vc_particle_system + 0x24u);
		SceneObjectInsertBoundsAndHitBounds(vc_particle_system, vc_particle_system, vc_particle_system + 0x24u, &ignored_2, &ignored_3);
	}
	system_position_y = vcSceneObject_position(vc_particle_system)[1];
	position_3 = vc_particle_system + 0x24u;
	Vector3_x(vcParticleSystem_last_position_VA(vc_particle_system)) = vcSceneObject_position(vc_particle_system)[0];
	system_position_z = vcSceneObject_position(vc_particle_system)[2];
	Vector3_y(vcParticleSystem_last_position_VA(vc_particle_system)) = system_position_y;
	Vector3_z(vcParticleSystem_last_position_VA(vc_particle_system)) = system_position_z;
	vcParticleSystem_last_update(vc_particle_system) = time_3;
	emit_duration_ms = vcParticleSystem_emit_duration_ms(vc_particle_system);
	if (emit_duration_ms == 0u || vcParticleSystem_age_ms(vc_particle_system) <= vcParticleSystem_life_spread_ms(vc_particle_system) + vcParticleSystem_life_ms(vc_particle_system) + emit_duration_ms)
	{
		if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 0x10u) == 0u || (uint32_t)vcParticleSystem_live_count(vc_particle_system) != 0u)
		{
			g_esp = g_esp + 0x108u;
			return 1u;
		}
		g_esp = g_esp + 0x108u;
		return 0u;
	}
	vcSceneObject_bounds_min(vc_particle_system)[0] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_particle_system)[1] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_particle_system)[2] = 3.4028235e+38f;
	vcSceneObject_bounds_max(vc_particle_system)[0] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_particle_system)[1] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_particle_system)[2] = -3.4028235e+38f;
	SceneObjectInsertBoundsAndHitBounds(vc_particle_system, vc_particle_system, position_3, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x108u;
	return 0u;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	float at_24;
} vcParticleSystemQueueDraw_Locals;

/* Culls the system's box against the view and queues its draw. */
uint32_t vcParticleSystemQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	vcParticleSystemQueueDraw_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t box_corner = 0, clip_flags = 0, cull_result = 0, draw_record = 0, draw_record_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, layer = 0, object_record = 0, vc_class = 0, vc_particle_system = 0, vc_particle_system_handle = 0, view_2 = 0, view_direction = 0;
	uint32_t visible_2 = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
	local = (vcParticleSystemQueueDraw_Locals *)XBOX_PTR(frame);
	visible_2 = visible;
	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_particle_system_handle;
			vc_particle_system = MEM32((vc_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	cull_result = vcParticleSystem_live_count(vc_particle_system);
	clip_flags = 0x7Fu;
	if (cull_result == 0u)
	{
		g_esp = g_esp + 0x78u;
		return cull_result;
	}
	view_2 = view;
	PlaneSetTransformInverse(frame + 0x18u, view_2 + 0x90u, vc_particle_system, vc_particle_system + 0x24u);
	if (visible_2 == 0u)
	{
		BoxClassifyAgainstPlanes(frame + 0x18u, vc_particle_system + 0x60u, &cull_result, &ignored_2);
		if (cull_result == 0u)
		{
			g_esp = g_esp + 0x78u;
			return cull_result;
		}
		zero = cull_result - 2u == 0u;
		clip_flags = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(vc_particle_system + 0x60u, frame + 0x18u, frame, frame + 0xCu, &ignored, &layer);
	draw_record = ArrayAppendSlot(layer, view_2, 1u);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = vcParticleSystemDraw_VA;
	DrawRecord_object(draw_record_2) = vc_particle_system_handle;
	DrawRecord_part(draw_record_2) = 0u;
	view_direction = frame + 0x18u;
	box_corner = frame;
	DrawRecord_depth(draw_record_2) = (float)x87_round((float)x87_round(x87_round((double)Vector3_z(view_direction) * (double)Vector3_z(box_corner)) + x87_round(x87_round((double)Vector3_y(view_direction) * (double)Vector3_y(box_corner)) + x87_round((double)Vector3_x(view_direction) * (double)Vector3_x(box_corner)))) - (double)local->at_24);
	object_record = vcParticleSystem_object(vc_particle_system);
	vcObjectCacheResolve(&object_record, &ignored_2);
	if (object_record == 0u)
		DrawRecord_sort_order(draw_record_2) = 0x32;
	else
		DrawRecord_sort_order(draw_record_2) = MEM32(object_record + 0x40u);
	cull_result = vcParticleSystem_object(vc_particle_system);
	DrawRecord_sort_handle(draw_record_2) = cull_result;
	DrawRecord_clip_flags(draw_record_2) = clip_flags;
	g_esp = g_esp + 0x78u;
	return cull_result;
}

/* Computes the box a particle system's particles can reach, from its emitter box, cone, speeds, life,
   acceleration and particle size, and puts it in the scene. */
void vcParticleSystemComputeBounds(uint32_t *p_handle, uint32_t *p_edx)
{
	uint32_t handle = *p_handle;
	uint32_t axis_offset = 0, emitter_max = 0, emitter_min = 0, emitter_size = 0, frame = 0, ignored = 0, ignored_2 = 0, longest_life_ms = 0, result = 0, vc_particle_system = 0, vc_particle_system_2 = 0;
	uint32_t stack_74 = 0, stack_78 = 0, stack_84 = 0, stack_88 = 0, stack_8C = 0;
	float stack_6C = 0, stack = 0, stack_7C = 0, stack_80 = 0, stack_90 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	if (handle != vcObjectCacheHandle)
	{
		if (handle == 0u || (handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = handle;
			vc_particle_system_2 = MEM32((handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle >> 16)));
			vcObjectCacheData = vc_particle_system_2;
			vc_particle_system = vc_particle_system_2;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	result = vcParticleSystem_particles(vc_particle_system);
	*p_edx = vc_particle_system + 0xF4u;
	stack_8C = *p_edx;
	if (result == 0u)
	{
		g_esp = g_esp + 0x68u;
		*p_handle = result;
		return;
	}
	longest_life_ms = vcParticleSystem_life_spread_ms(vc_particle_system) + vcParticleSystem_life_ms(vc_particle_system);
	MEM32(frame + 0x34u) = longest_life_ms;
	f0 = (double)(int32_t)MEM32(frame + 0x34u);
	if ((int32_t)longest_life_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(frame + 0x18u) = (float)x87_round(f0 * 0.001f);
	if (!((double)vcParticleSystem_spread_angle(vc_particle_system) < 1.8e+02))
		stack_6C = 1.8e+02;
	else
		stack_6C = vcParticleSystem_spread_angle(vc_particle_system);
	Matrix3x3MultiplyVectorTransposed(frame + 0x1Cu, vc_particle_system, vc_particle_system + 0xBCu, &ignored, &ignored_2);
	emitter_size = stack_8C;
	emitter_min = frame + 0x28u;
	y = x87_round((double)Vector3_y(emitter_size) * x87_float(0xBF000000u));
	t1 = x87_round((double)Vector3_z(emitter_size) * x87_float(0xBF000000u));
	Vector3_x(emitter_min) = (float)x87_round((double)Vector3_x(emitter_size) * x87_float(0xBF000000u));
	Vector3_y(emitter_min) = (float)y;
	Vector3_z(emitter_min) = (float)t1;
	emitter_size = stack_8C;
	emitter_max = frame + 0x40u;
	y = x87_round((double)Vector3_y(emitter_size) * x87_float(0x3F000000u));
	t2 = x87_round((double)Vector3_z(emitter_size) * x87_float(0x3F000000u));
	Vector3_x(emitter_max) = (float)x87_round((double)Vector3_x(emitter_size) * x87_float(0x3F000000u));
	Vector3_y(emitter_max) = (float)y;
	Vector3_z(emitter_max) = (float)t2;
	f0 = 0.0f;
	stack_88 = MEM32(frame + 0x28u);
	stack = (float)x87_round(stack_6C + 45.0);
	stack_84 = MEM32(frame + 0x2Cu);
	stack_80 = MEMF(frame + 0x30u);
	stack_7C = MEMF(frame + 0x40u);
	stack_78 = MEM32(frame + 0x44u);
	stack_74 = MEM32(frame + 0x48u);
	do
	{
		if (f0 > stack)
			break;
		if (!(f0 < stack_6C))
			f1 = stack_6C;
		else
			f1 = f0;
		f1 = x87_round(f1 * 0.017453292f);
		MEMD(frame + 0x34u) = f1;
		f1 = x87_sin(f1);
		f2 = 0.0f;
		MEMF(frame + 0x5Cu) = (float)x87_round((double)vcParticleSystem_speed(vc_particle_system) + (double)vcParticleSystem_speed_spread(vc_particle_system));
		MEMF(frame + 0x34u) = (float)x87_cos(MEMD(frame + 0x34u));
		do
		{
			f3 = FLOAT_AT(frame + 0x5Cu);
			f4 = x87_round(f2 * 0.017453292f);
			MEMF(frame + 0x60u) = (float)x87_round(x87_cos(f4) * f1);
			MEMF(frame + 0x4Cu) = (float)x87_round(x87_sin(f4) * f1);
			for (;;)
			{
				axis_offset = 0u;
				MEMF(frame + 0x50u) = (float)x87_round(FLOAT_AT(frame + 0x60u) * f3);
				MEMF(frame + 0x54u) = (float)x87_round(FLOAT_AT(frame + 0x4Cu) * f3);
				MEMF(frame + 0x58u) = (float)x87_round(FLOAT_AT(frame + 0x34u) * f3);
				do
				{
					stack_8C = float_to_bits((float)x87_round(x87_round(x87_round(x87_round(FLOAT_AT(frame + 0x18u) * FLOAT_AT(frame + 0x1Cu + axis_offset)) * 0.5) + FLOAT_AT(frame + 0x50u + axis_offset)) * FLOAT_AT(frame + 0x18u)));
					f4 = 0.0f;
					if (FLOAT_AT(frame + 0x1Cu + axis_offset) > 0.0001f || FLOAT_AT(frame + 0x1Cu + axis_offset) < -0.0001f)
					{
						f5 = -x87_round(FLOAT_AT(frame + 0x50u + axis_offset) / FLOAT_AT(frame + 0x1Cu + axis_offset));
						stack_90 = (float)f5;
						if (f5 > 0.0f && stack_90 < FLOAT_AT(frame + 0x18u))
							f4 = x87_round(x87_round(x87_round(x87_round(stack_90 * FLOAT_AT(frame + 0x1Cu + axis_offset)) * 0.5) + FLOAT_AT(frame + 0x50u + axis_offset)) * stack_90);
					}
					if (!(x87_float(stack_8C) < f4))
						f5 = f4;
					else
						f5 = x87_float(stack_8C);
					MEMF(frame + 0xCu + axis_offset) = (float)f5;
					f6 = x87_round(f5 + FLOAT_AT(frame + 0x28u + axis_offset));
					stack_90 = (float)f6;
					if (f6 < f5)
						MEMF(frame + 0xCu + axis_offset) = stack_90;
					if (x87_float(stack_8C) > f4)
						f4 = x87_float(stack_8C);
					MEMF(frame + axis_offset) = (float)f4;
					f5 = x87_round(f4 + FLOAT_AT(frame + 0x40u + axis_offset));
					stack_90 = (float)f5;
					if (f5 > f4)
						MEMF(frame + axis_offset) = stack_90;
					axis_offset += 4u;
				} while ((int32_t)axis_offset < 0xC);
				if (FLOAT_AT(frame + 0xCu) < x87_float(stack_88))
					stack_88 = MEM32(frame + 0xCu);
				if (FLOAT_AT(frame + 0x10u) < x87_float(stack_84))
					stack_84 = MEM32(frame + 0x10u);
				if (FLOAT_AT(frame + 0x14u) < stack_80)
					stack_80 = MEMF(frame + 0x14u);
				if (FLOAT_AT(frame + 0xCu) > stack_7C)
					stack_7C = MEMF(frame + 0xCu);
				if (FLOAT_AT(frame + 0x10u) > x87_float(stack_78))
					stack_78 = MEM32(frame + 0x10u);
				if (FLOAT_AT(frame + 0x14u) > x87_float(stack_74))
					stack_74 = MEM32(frame + 0x14u);
				if (FLOAT_AT(frame) < x87_float(stack_88))
					stack_88 = MEM32(frame);
				if (FLOAT_AT(frame + 4u) < x87_float(stack_84))
					stack_84 = MEM32(frame + 4u);
				if (FLOAT_AT(frame + 8u) < stack_80)
					stack_80 = MEMF(frame + 8u);
				if (FLOAT_AT(frame) > stack_7C)
					stack_7C = MEMF(frame);
				if (FLOAT_AT(frame + 4u) > x87_float(stack_78))
					stack_78 = MEM32(frame + 4u);
				if (FLOAT_AT(frame + 8u) > x87_float(stack_74))
					stack_74 = MEM32(frame + 8u);
				if (!((double)vcParticleSystem_speed_spread(vc_particle_system) > 0.0f) || !(f3 > (double)vcParticleSystem_speed(vc_particle_system)))
					break;
				f3 = x87_round((double)vcParticleSystem_speed(vc_particle_system) - (double)vcParticleSystem_speed_spread(vc_particle_system));
			}
			f2 = x87_round(f2 + 9e+01);
		} while (f2 < 3.6e+02);
		f0 = x87_round(f0 + 45.0);
	} while (f0 <= 1.8e+02);
	f0 = x87_round((double)vcParticleSystem_size_spread(vc_particle_system) + (double)vcParticleSystem_size(vc_particle_system));
	stack_80 = (float)x87_round(stack_80 - f0);
	vcSceneObject_bounds_min(vc_particle_system)[2] = stack_80;
	stack_7C = (float)x87_round(f0 + stack_7C);
	vcSceneObject_bounds_max(vc_particle_system)[0] = stack_7C;
	stack_78 = float_to_bits((float)x87_round(f0 + x87_float(stack_78)));
	*p_edx = stack_78;
	t3 = x87_round(x87_float(stack_84) - f0);
	vcSceneObject_bounds_max_BITS(vc_particle_system)[1] = *p_edx;
	stack_74 = float_to_bits((float)x87_round(f0 + x87_float(stack_74)));
	result = stack_74;
	vcSceneObject_bounds_max_BITS(vc_particle_system)[2] = result;
	vcSceneObject_bounds_min(vc_particle_system)[0] = (float)x87_round(x87_float(stack_88) - f0);
	vcSceneObject_bounds_min(vc_particle_system)[1] = (float)t3;
	SceneObjectInsertBoundsAndHitBounds(vc_particle_system, vc_particle_system, vc_particle_system + 0x24u, &result, p_edx);
	g_esp = g_esp + 0x68u;
	*p_handle = result;
}

/* Gives a particle system room for a number of particles (particle_capacity, a new array only when it
   changes), with every particle free and its age at 0. */
void vcParticleSystemSetCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, old_particles = 0, particles = 0, vc_particle_system = 0, vc_particle_system_2 = 0, vc_particle_system_handle = 0;

	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_particle_system_handle;
			edx = vcClassByType(vc_particle_system_handle >> 16);
			vc_particle_system = MEM32((vc_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_particle_system;
			vc_particle_system_2 = vc_particle_system;
		}
	}
	else
		vc_particle_system_2 = vcObjectCacheData;
	count_2 = count;
	if ((uint32_t)vcParticleSystem_particle_capacity(vc_particle_system_2) != count_2)
	{
		old_particles = vcParticleSystem_particles(vc_particle_system_2);
		g_edx = old_particles;
		x86_call(crt_free, 0x001333D3u, 1, old_particles);
		old_particles = g_edx;
		g_edx = old_particles;
		x86_call(crt_calloc, 0x001333DEu, 2, count_2 + 1u, 0x48u);
		particles = g_eax;
		vcParticleSystem_particle_capacity(vc_particle_system_2) = count_2;
		vcParticleSystem_particles(vc_particle_system_2) = particles;
		ObjectBuildElementFreeList(vc_particle_system_2);
		vcParticleSystem_age_ms(vc_particle_system_2) = 0u;
		return;
	}
	if (vcParticleSystem_particles(vc_particle_system_2) == 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x001333FCu, 2, count_2 + 1u, 0x48u);
		particles = g_eax;
		vcParticleSystem_particles(vc_particle_system_2) = particles;
	}
	ObjectBuildElementFreeList(vc_particle_system_2);
	vcParticleSystem_age_ms(vc_particle_system_2) = 0u;
}

/* Lets the system make particles again (clears bit 0x20), counting and timing from now. */
uint32_t vcParticleSystemStartEmitting(uint32_t handle)
{
	uint32_t flags = 0, game_time = 0, position_y = 0, result = 0, vc_class = 0, vc_particle_system = 0, vc_particle_system_handle = 0;
	uint8_t t1 = 0;

	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_particle_system_handle;
			vc_particle_system = MEM32((vc_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	game_time = vcGameTime;
	flags = vcParticleSystem_flags(vc_particle_system) & ~0x20u;
	vcParticleSystem_flags(vc_particle_system) = flags;
	if ((flags & 8u) == 0u)
	{
		vcParticleSystem_age_ms(vc_particle_system) = 0u;
		vcParticleSystem_last_update(vc_particle_system) = game_time;
		vcParticleSystem_last_spawn(vc_particle_system) = game_time;
	}
	else
	{
		vcParticleSystem_flags(vc_particle_system) = flags | 0x1000u;
		if (vcParticleSystem_age_ms(vc_particle_system) == 0u)
		{
			vcParticleSystem_last_update(vc_particle_system) = game_time;
			vcParticleSystem_last_spawn(vc_particle_system) = game_time;
			position_y = vcSceneObject_position_BITS(vc_particle_system)[1];
			Vector3_x(vcParticleSystem_last_position_VA(vc_particle_system)) = vcSceneObject_position(vc_particle_system)[0];
			Vector3_z(vcParticleSystem_last_position_VA(vc_particle_system)) = vcSceneObject_position(vc_particle_system)[2];
			t1 = ((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u;
			Vector3_y_BITS(vcParticleSystem_last_position_VA(vc_particle_system)) = position_y;
			if (t1 == 0u)
			{
				result = vc_particle_system_handle;
				vcParticleSystemComputeBounds(&result, &position_y);
			}
			vcObjectReleaseLater(vc_particle_system_handle, 0u);
			return position_y;
		}
	}
	position_y = vcSceneObject_position_BITS(vc_particle_system)[1];
	Vector3_x(vcParticleSystem_last_position_VA(vc_particle_system)) = vcSceneObject_position(vc_particle_system)[0];
	Vector3_z(vcParticleSystem_last_position_VA(vc_particle_system)) = vcSceneObject_position(vc_particle_system)[2];
	t1 = ((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u;
	Vector3_y_BITS(vcParticleSystem_last_position_VA(vc_particle_system)) = position_y;
	if (t1 == 0u)
	{
		result = vc_particle_system_handle;
		vcParticleSystemComputeBounds(&result, &position_y);
	}
	vcObjectReleaseLater(vc_particle_system_handle, 0u);
	return position_y;
}

/* Stops the system from making new particles (bit 0x20 of its flags); those alive finish their lives. */
uint32_t vcParticleSystemStopEmitting(uint32_t handle)
{
	uint32_t vc_particle_system = 0;

	vc_particle_system = handle;
	if (vc_particle_system == vcObjectCacheHandle)
	{
		vc_particle_system = vcObjectCacheData;
		if (vc_particle_system != 0u)
			vcParticleSystem_flags(vc_particle_system) |= 0x20u;
		return vc_particle_system;
	}
	if (vc_particle_system == 0u || (vc_particle_system & ~0xFFFFFFu) != 0u)
		return vc_particle_system;
	vcObjectCacheHandle = vc_particle_system;
	vc_particle_system = MEM32((vc_particle_system & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_particle_system >> 16)));
	vcObjectCacheData = vc_particle_system;
	if (vc_particle_system != 0u)
		vcParticleSystem_flags(vc_particle_system) |= 0x20u;
	return vc_particle_system;
}

/* Clears every particle of a system (vcParticleSystemSetCount with the same capacity) and starts it
   emitting again. */
void vcParticleSystemRestart(uint32_t edx, uint32_t handle)
{
	uint32_t vc_class = 0, vc_particle_system = 0, vc_particle_system_handle = 0;

	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_particle_system_handle >> 16);
			edx = (vc_particle_system_handle & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = vc_particle_system_handle;
			vc_particle_system = MEM32(edx + vcClass_instances(vc_class));
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	vcParticleSystemSetCount(edx, vc_particle_system_handle, vcParticleSystem_particle_capacity(vc_particle_system));
	vcParticleSystemStartEmitting(vc_particle_system_handle);
}

/* Pauses a particle system (its update stops, its age keeping the time it had run) or lets it go on,
   spawning from now and back in the update queue. */
void vcParticleSystemSetPaused(uint32_t handle, uint32_t paused)
{
	uint32_t flags = 0, game_time = 0, last_update = 0, vc_class = 0, vc_particle_system = 0, vc_particle_system_handle = 0;
	uint32_t t1 = 0;

	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_particle_system_handle;
			vc_particle_system = MEM32((vc_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	game_time = vcGameTime;
	t1 = paused;
	flags = vcParticleSystem_flags(vc_particle_system);
	if (t1 == 0u)
	{
		if ((flags & 4u) != 0u)
		{
			vcParticleSystem_flags(vc_particle_system) = flags & ~4u;
			vcParticleSystem_last_update(vc_particle_system) = game_time;
			vcParticleSystem_last_spawn(vc_particle_system) = game_time;
			vcObjectReleaseLater(vc_particle_system_handle, 0u);
		}
		return;
	}
	if ((flags & 4u) != 0u)
		return;
	last_update = vcParticleSystem_last_update(vc_particle_system);
	vcParticleSystem_flags(vc_particle_system) = flags | 4u;
	vcParticleSystem_age_ms(vc_particle_system) += game_time - last_update;
}

/* Emits one particle of a particle system from outside, at a position with a velocity and a size
   (vcParticleSystemNewParticle), and puts the system in the update queue. */
uint32_t vcParticleSystemEmitParticle(uint32_t handle, uint32_t position, uint32_t velocity, uint32_t size)
{
	uint32_t ignored = 0, position_2 = 0, vc_class = 0, vc_particle = 0, vc_particle_system = 0, vc_particle_system_handle = 0;

	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_particle_system_handle;
			vc_particle_system = MEM32((vc_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	position_2 = position;
	vcParticleSystemNewParticle(position_2, vc_particle_system, velocity, size, &vc_particle, &ignored);
	g_eax = vc_particle;
	vcObjectReleaseLater(vc_particle_system_handle, 0u);
	return vc_particle;
}

/* The vcParticleSystem class copy: fills the new system from the given one (0x6A words), takes a
   reference on its object, clears its particles and counters and makes room for the same number of
   particles (vcParticleSystemSetCount), then copies the scene object part. */
uint32_t vcParticleSystem_Copy(uint32_t handle, uint32_t source)
{
	uint32_t particle_capacity = 0, vc_class = 0, vc_particle_system = 0, vc_particle_system_3 = 0, vc_particle_system_handle = 0;

	vc_particle_system_handle = handle;
	if (vc_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_particle_system_handle == 0u || (vc_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_particle_system_handle;
			vc_particle_system = MEM32((vc_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_particle_system;
		}
	}
	else
		vc_particle_system = vcObjectCacheData;
	x86_rep_movs32(vc_particle_system, source, 0x6Au);
	vcObjectAddRef(vcParticleSystem_object(vc_particle_system));
	vc_particle_system_3 = source;
	vcParticleSystem_hit_callback(vc_particle_system) = 0u;
	vcParticleSystem_hit_callback_data(vc_particle_system) = 0u;
	vcParticleSystem_free_particle(vc_particle_system) = 0u;
	vcParticleSystem_particles(vc_particle_system) = 0u;
	vcParticleSystem_particle_capacity(vc_particle_system) = 0;
	vcParticleSystem_live_count(vc_particle_system) = 0;
	vcParticleSystem_age_ms(vc_particle_system) = 0u;
	particle_capacity = vcParticleSystem_particle_capacity(vc_particle_system_3);
	vcParticleSystemSetCount(particle_capacity, vc_particle_system_handle, particle_capacity);
	vcSceneObjectCopy(vc_particle_system_handle, vc_particle_system_3);
	return vc_particle_system;
}

typedef volatile struct
{
	uint32_t handle;    /* the handle of a vcParticleSystem */
	uint32_t file;
	uint32_t version;
	uint32_t at_C[4];
} vcParticleSystem_Load_Locals;

/* The vcParticleSystem class load: hands back 0 for a file older than version 3; otherwise reads its
   settings (a triple at +0xBC, the object it draws its particles with at +0xC8 through vcObjectLoad, the
   particle count, then words and triples from +0xEC on, the newer ones by version), and makes room for
   that many particles (vcParticleSystemSetCount). Hands back 1. */
uint32_t vcParticleSystem_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcParticleSystem_Load_Locals *local = NULL;
	uint32_t edx = 0, emission = 0, emitter_size = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object_2 = 0, vc_particle_system = 0, version_2 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (vcParticleSystem_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->version = version;
	local->at_C[0] = object;
	local->at_C[1] = arg4;
	local->at_C[2] = arg5;
	local->at_C[3] = arg6;
	vc_particle_system = local->at_C[0];
	emitter_size = vc_particle_system + 0xF4u;
	emission = vc_particle_system + 0x108u;
	if (local->version < 3u)
	{
		g_esp = g_esp + 0x1Cu;
		return 0u;
	}
	file_2 = local->file;
	FileReadTriples(file_2, vc_particle_system + 0xBCu, 1u, &ignored, &ignored_2);
	object_2 = vcObjectLoad(file_2);
	vcParticleSystem_object(vc_particle_system) = object_2;
	vcFileReadU32(file_2, frame + 0xCu);
	vcFileReadU32(file_2, vc_particle_system + 0xECu);
	vcFileReadU32(file_2, vc_particle_system + 0xF0u);
	FileReadTriples(file_2, emitter_size, 1u, &ignored, &ignored_2);
	vcFileReadU32(file_2, emitter_size + 0xCu);
	vcFileReadU32(file_2, emitter_size + 0x10u);
	vcFileReadU32(file_2, emission);
	vcFileReadU32(file_2, emission + 4u);
	vcFileReadU32(file_2, emission + 8u);
	vcFileReadU32(file_2, emission + 0xCu);
	vcFileReadU32(file_2, emission + 0x10u);
	vcFileReadU32(file_2, emission + 0x18u);
	vcFileReadU32(file_2, emission + 0x1Cu);
	vcFileReadU32(file_2, emission + 0x24u);
	vcFileReadU32(file_2, emission + 0x28u);
	vcFileReadU32(file_2, emission + 0x2Cu);
	vcFileReadU32s(file_2, emission + 0x30u, 8u);
	vcFileReadU32(file_2, emission + 0x50u);
	vcFileReadU32(file_2, emission + 0x54u);
	vcFileReadU32(file_2, emission + 0x60u);
	edx = g_edx;
	version_2 = local->version;
	if (version_2 < 4u)
	{
		MEM32(emission + 0x64u) = 0x3F800000u;
		MEM32(emission + 0x14u) = 0u;
	}
	else
	{
		vcFileReadU32(file_2, emission + 0x64u);
		vcFileReadU32(file_2, emission + 0x14u);
		edx = g_edx;
	}
	if (version_2 >= 5u)
	{
		vcFileReadU32(file_2, emission + 0x6Cu);
		edx = g_edx;
	}
	if (version_2 >= 6u)
	{
		vcFileReadU32(file_2, emission + 0x58u);
		edx = g_edx;
	}
	if (version_2 >= 7u)
	{
		vcFileReadU32(file_2, emission + 0x5Cu);
		edx = g_edx;
	}
	vcParticleSystemSetCount(edx, local->handle, local->at_C[0]);
	g_esp = g_esp + 0x1Cu;
	return 1u;
}

/* The vcParticleSystem class reload: skips the 12 bytes of its own settings, reloads the object it draws
   with (+0xC8) and sizes its particle array again (vcParticleSystemSetCount). Hands back 1. */
uint32_t vcParticleSystem_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t file_2 = 0, vc_particle_system = 0, vc_particle_system_handle = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	vcFileSkip(file_2, 0xCu);
	vc_particle_system = object;
	vcObjectReload(file_2, vcParticleSystem_object(vc_particle_system));
	vc_particle_system_handle = handle_2;
	vcParticleSystemSetCount(vc_particle_system_handle, vc_particle_system_handle, vcParticleSystem_particle_capacity(vc_particle_system));
	return 1u;
}

/* The vcParticleSystem's moved callback: computes its bounds again (vcParticleSystemComputeBounds)
   unless it keeps a fixed box. */
uint32_t vcParticleSystemMoved(uint32_t handle)
{
	uint32_t ignored = 0, result = 0, vc_class = 0, vc_particle_system = 0;

	result = handle;
	if (result == vcObjectCacheHandle)
	{
		vc_particle_system = vcObjectCacheData;
		if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u) != 0u)
			return result;
		vcParticleSystemComputeBounds(&result, &ignored);
		return result;
	}
	if (result == 0u || (result & ~0xFFFFFFu) != 0u)
	{
		vc_particle_system = 0u;
		if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u) != 0u)
			return result;
		vcParticleSystemComputeBounds(&result, &ignored);
		return result;
	}
	vc_class = vcClassByType(result >> 16);
	vcObjectCacheHandle = result;
	vc_particle_system = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_particle_system;
	if ((((uint8_t)vcParticleSystem_flags(vc_particle_system)) & 1u) != 0u)
		return result;
	vcParticleSystemComputeBounds(&result, &ignored);
	return result;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t name_word;
	uint32_t at_8;
	uint32_t name_word_2;
	uint32_t name_word_3;
	uint8_t name_byte;
	uint8_t gap_15[15];
	uint16_t name_word_4;
	uint8_t name_byte_2;
	uint8_t gap_27[1];
	uint32_t at_28;
	uint8_t gap_2C[4];
	uint32_t at_30[6];
	uint8_t gap_48[4];
	uint32_t at_4C[3];
	uint8_t gap_58[8];
	uint32_t at_60[2];
	uint8_t gap_68[4];
	uint32_t at_6C;
	uint8_t gap_70[12];
	uint32_t at_7C;
} vcParticleSystem_Register_Locals;

/* Registers the vcParticleSystem class (type 0xB, room for 0x200 systems) with its callbacks, and its
   object type for the scene with their queue and draw functions. */
uint32_t vcParticleSystem_Register(void)
{
	vcParticleSystem_Register_Locals *local = NULL;
	uint8_t name_byte = 0, name_byte_2 = 0;
	uint32_t frame = 0, name_word = 0, name_word_2 = 0, type_descriptor = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcParticleSystem_Register_Locals *)XBOX_PTR(frame);
	name_word = MEM32(VcParticleSystemText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	name_word_2 = MEM32(VcParticleSystemText_VA);
	local->at_8 = MEM32(VcParticleSystemText_VA + 0x4u);
	name_byte_2 = MEM8(VcParticleSystemText_VA + 0x10u);
	local->name_word = name_word_2;
	name_word_2 = MEM32(VcParticleSystemText_VA + 0xCu);
	local->name_byte = name_byte_2;
	local->name_word_2 = name_word;
	name_word = (name_word & ~0xFFFFu) | MEM16(0x1A8CDCu);
	local->name_word_3 = name_word_2;
	name_byte = MEM8(0x1A8CDEu);
	local->at_30[0] = 4u;
	local->at_30[3] = vcParticleSystem_Collect_VA;
	local->at_4C[2] = vcParticleSystem_GetSize_VA;
	local->at_30[1] = vcParticleSystem_Create_VA;
	local->at_4C[0] = vcParticleSystem_Copy_VA;
	local->at_30[2] = vcParticleSystem_Destroy_VA;
	local->at_30[4] = vcParticleSystem_Load_VA;
	local->at_30[5] = vcParticleSystem_Reload_VA;
	local->at_4C[1] = vcParticleSystem_InUse_VA;
	local->at_0 = 0xBu;
	local->name_word_4 = name_word;
	local->name_byte_2 = name_byte;
	local->at_28 = 7u;
	vcRegisterClass(frame, 0x200u);
	type_descriptor = frame + 0x5Cu;
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_60[1] = vcParticleSystemQueueDraw_VA;
	local->at_60[0] = vcParticleSystemMoved_VA;
	local->at_6C = 0u;
	vcSceneObjectRegisterType(0xBu, type_descriptor);
	g_esp = g_esp + 0x84u;
	return type_descriptor;
}

/* The collect of vcParticleSystem and vcBeamParticleSystem: collects the one object they draw with
   (+0xC8) and hands back the changed bits with its. */
uint32_t vcParticleSystem_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t changed_bits = 0, object_2 = 0;

	object_2 = vcParticleSystem_object(object);
	changed_bits = vcObjectCollectChanged(object_2, list);
	changed_bits |= changed;
	return changed_bits;
}

/* Takes a free beam of a beam particle system and sets it at a position with a velocity, its life and
   color from the system's settings; hands back the beam, or 0 when none is free. */
void vcBeamParticleSystemNewParticle(uint32_t vc_beam_particle_system, uint32_t velocity, uint32_t scale, uint32_t *p_particle, uint32_t *p_ecx)
{
	uint32_t color = 0, color_count = 0, free_particle = 0, ignored = 0, ignored_2 = 0, life_ms = 0, vc_beam_particle = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	float velocity_y = 0;
	double f0 = 0, f1 = 0, random_spread = 0, random_unit = 0, turn_cos = 0, turn_cos_2 = 0;

	stack = *p_ecx;
	vector3 = velocity;
	free_particle = vcBeamParticleSystem_free_particle(vc_beam_particle_system);
	vector3_2 = *p_particle;
	if (free_particle == 0u)
	{
		*p_particle = 0u;
		*p_ecx = stack;
		return;
	}
	vc_beam_particle = vcBeamParticleSystem_particles(vc_beam_particle_system);
	vcBeamParticleSystem_live_count(vc_beam_particle_system)++;
	vcBeamParticleSystem_free_particle(vc_beam_particle_system) = vcBeamParticle_next(free_particle);
	vcBeamParticle_next(free_particle) = vcBeamParticle_next(vc_beam_particle);
	vcBeamParticle_next(vcBeamParticleSystem_particles(vc_beam_particle_system)) = free_particle;
	vcBeamParticle_flags(free_particle) = 0u;
	random_spread = vcRandomSpread();
	f1 = (double)(int32_t)vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system);
	if ((int32_t)vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	life_ms = x87_ftol(x87_round(random_spread * f1)) + vcBeamParticleSystem_life_ms(vc_beam_particle_system);
	vcBeamParticle_life_ms(free_particle) = life_ms;
	vcBeamParticle_life_left_ms(free_particle) = life_ms;
	Vector3_x(vcBeamParticle_position_VA(free_particle)) = Vector3_x(vector3_2);
	Vector3_y(vcBeamParticle_position_VA(free_particle)) = Vector3_y(vector3_2);
	Vector3_z(vcBeamParticle_position_VA(free_particle)) = Vector3_z(vector3_2);
	Vector3_x(vcBeamParticle_end_position_VA(free_particle)) = Vector3_x(vector3_2);
	Vector3_y(vcBeamParticle_end_position_VA(free_particle)) = Vector3_y(vector3_2);
	Vector3_z(vcBeamParticle_end_position_VA(free_particle)) = Vector3_z(vector3_2);
	Vector3_x(vcBeamParticle_velocity_VA(free_particle)) = Vector3_x(vector3);
	velocity_y = Vector3_y(vector3);
	Vector3_y(vcBeamParticle_velocity_VA(free_particle)) = velocity_y;
	Vector3_z(vcBeamParticle_velocity_VA(free_particle)) = Vector3_z(vector3);
	color_count = vcBeamParticleSystem_color_count(vc_beam_particle_system);
	if (color_count != 0u)
	{
		if (color_count != 1u)
		{
			random_unit = vcRandomUnit();
			vcBeamParticle_color(free_particle) = vcBeamParticleSystem_colors(vc_beam_particle_system)[(int32_t)((uint32_t)x87_ftol(x87_round(random_unit * (double)(int32_t)vcBeamParticleSystem_color_count(vc_beam_particle_system))))] & 0xFFFFFFu;
		}
		else
			vcBeamParticle_color(free_particle) = vcBeamParticleSystem_colors(vc_beam_particle_system)[0] & 0xFFFFFFu;
	}
	else
		vcBeamParticle_color(free_particle) = 0xFFFFFFu;
	color = ColorGetPackedVertexColor();
	ColorAveragePacked(vcBeamParticle_color(free_particle), color, &color, &ignored, &ignored_2);
	vcBeamParticle_color(free_particle) = color;
	if ((double)vcBeamParticleSystem_collide_fraction(vc_beam_particle_system) >= 1.0)
		vcBeamParticle_flags(free_particle) |= 1u;
	else
	{
		random_unit = vcRandomUnit();
		if (random_unit < (double)vcBeamParticleSystem_collide_fraction(vc_beam_particle_system))
			vcBeamParticle_flags(free_particle) |= 1u;
	}
	vcBeamParticle_size_BITS(free_particle) = scale;
	turn_cos = vcRandomSpread();
	vcBeamParticle_turn_cos(free_particle) = (float)turn_cos;
	random_spread = vcRandomSpread();
	stack = float_to_bits((float)random_spread);
	turn_cos_2 = (double)vcBeamParticle_turn_cos(free_particle);
	vcBeamParticle_turn_sin_BITS(free_particle) = stack;
	if ((!(turn_cos_2 < 0.0001f) || !((double)vcBeamParticle_turn_cos(free_particle) > -0.0001f)) && (!(x87_float(stack) < 0.0001f) || !(x87_float(stack) > -0.0001f)))
	{
		f0 = (double)vcBeamParticle_turn_cos(free_particle);
		f0 = x87_round(1.0 / x87_round(sqrt(x87_round(x87_round(x87_float(stack) * x87_float(stack)) + x87_round(f0 * f0)))));
		vcBeamParticle_turn_cos(free_particle) = (float)x87_round(f0 * (double)vcBeamParticle_turn_cos(free_particle));
		vcBeamParticle_turn_sin(free_particle) = (float)x87_round(x87_float(stack) * f0);
	}
	vcBeamParticle_length(free_particle) = 0.0f;
	vcBeamParticle_grown_length(free_particle) = 0.0f;
	if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 2u) != 0u)
		vcBeamParticle_flags(free_particle) |= 4u;
	*p_particle = free_particle;
	*p_ecx = stack;
}

typedef volatile struct
{
	uint32_t at_0[2];
	union { uint32_t u; float f; } at_8[2];
	uint32_t at_10;
	float at_14[2];
	uint32_t at_1C;
	float at_20[2];
	uint32_t at_28;
	union { uint32_t u; float f; } at_2C[3];
	uint8_t gap_38[12];
	float at_44[2];
	uint8_t gap_4C[4];
	uint32_t at_50[3];
	union { uint32_t u; float f; } at_5C[2];
	uint32_t at_64;
	union { uint32_t u; float f; } at_68;
	uint32_t at_6C[2];
	union { uint32_t u; float f; } at_74[2];
	float at_7C[2];
	union { uint32_t u; float f; } at_84;
	uint32_t color;
	uint32_t at_8C[2];
	float at_94[2];
	union { uint32_t u; float f; } at_9C;
	uint32_t color_2;
	float at_A4;
	uint32_t at_A8;
	float at_AC[2];
	union { uint32_t u; float f; } at_B4;
	uint32_t color_3;
	union { uint32_t u; float f; } at_BC;
	float at_C0;
	float at_C4[2];
	union { uint32_t u; float f; } at_CC;
	uint32_t color_4;
	uint32_t at_D4;
	union { uint32_t u; float f; } at_D8;
	uint8_t gap_DC[12];
	uint32_t color_5;
	uint32_t at_EC[2];
	uint8_t gap_F4[12];
	uint32_t color_6;
	uint32_t at_104[2];
	uint8_t gap_10C[12];
	uint32_t color_7;
	uint32_t at_11C[2];
	uint8_t gap_124[12];
	uint32_t color_8;
	uint32_t at_134[2];
	uint8_t gap_13C[56];
	uint32_t at_174[2];
} vcParticleSystemDraw_Locals;

/* Draws a particle system's live particles as quads facing the camera (lying flat or stretched along
   their path where the system says so), each sized and faded by its age and with its frame of the
   texture sheet. */
uint32_t vcParticleSystemDraw(uint32_t camera, uint32_t item)
{
	vcParticleSystemDraw_Locals *local = NULL;
	uint16_t system_flags = 0;
	uint32_t age_ms = 0, camera_2 = 0, camera_4 = 0, camera_5 = 0, camera_offset = 0, camera_offset_2 = 0, camera_rotation = 0, color = 0, eax = 0, ecx = 0, edx = 0, fade_in_ms = 0, fade_out_elapsed = 0, fade_out_ms = 0, frame = 0, frame_count = 0, frames_across = 0, frames_down = 0, ignored = 0, ignored_2 = 0, life_left_ms = 0, object = 0, particle = 0, particle_position = 0, picture = 0, picture_column = 0, result = 0, side = 0, side_2 = 0, side_3 = 0, tail_position = 0, vc_object_cache_data = 0, vc_particle_system = 0, vertex = 0, vertices = 0, view_position = 0, view_position_2 = 0, view_tail = 0, view_tail_2 = 0;
	uint32_t camera_6 = 0;
	uint32_t t1 = 0, t7 = 0, t8 = 0;
	double f0 = 0, f1 = 0, f2 = 0, size = 0, y = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0;

	g_esp = g_esp - 0x180u;
	frame = g_esp;
	local = (vcParticleSystemDraw_Locals *)XBOX_PTR(frame);
	camera_6 = camera;
	object = DrawRecord_object(item);
	if (object != vcObjectCacheHandle)
	{
		ecx = 0u;
		if (object == 0u || (object & ~0xFFFFFFu) != 0u)
			local->at_50[0] = ecx;
		else
		{
			vcObjectCacheHandle = object;
			vc_object_cache_data = MEM32((object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			local->at_50[0] = vc_object_cache_data;
		}
		vc_particle_system = local->at_50[0];
	}
	else
	{
		vc_particle_system = vcObjectCacheData;
		local->at_50[0] = vc_particle_system;
		ecx = 0u;
	}
	result = vcParticleSystem_particles(vc_particle_system);
	t1 = vcParticle_next(result);
	local->at_50[2] = ecx;
	local->at_64 = ecx;
	if (t1 == ecx)
	{
		g_esp = g_esp + 0x180u;
		return result;
	}
	fade_out_ms = vcParticleSystem_fade_out_ms(vc_particle_system);
	local->at_174[0] = fade_out_ms;
	if (fade_out_ms == ecx)
		local->at_74[1].u = 0u;
	else
	{
		local->at_5C[1].u = fade_out_ms;
		f0 = (double)(int32_t)local->at_5C[1].u;
		if ((int32_t)fade_out_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_74[1].f = (float)x87_round(255.0 / f0);
	}
	fade_in_ms = vcParticleSystem_fade_in_ms(vc_particle_system);
	local->at_174[1] = fade_in_ms;
	if (fade_in_ms == ecx)
		local->at_74[0].u = 0u;
	else
	{
		local->at_5C[1].u = fade_in_ms;
		f0 = (double)(int32_t)local->at_5C[1].u;
		if ((int32_t)fade_in_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_74[0].f = (float)x87_round(255.0 / f0);
	}
	frames_across = vcParticleSystem_frames_across(vc_particle_system);
	frames_down = vcParticleSystem_frames_down(vc_particle_system);
	frame_count = frames_across * frames_down;
	local->at_6C[1] = frame_count;
	if ((int32_t)frame_count <= 1)
	{
		local->at_68.u = 0x3F800000u;
		local->at_5C[0].u = 0x3F800000u;
	}
	else
	{
		local->at_5C[1].u = frames_across;
		f0 = (double)(int32_t)local->at_5C[1].u;
		if ((int32_t)frames_across < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_5C[1].u = frames_down;
		local->at_68.f = (float)x87_round(1.0 / f0);
		f0 = (double)(int32_t)local->at_5C[1].u;
		if ((int32_t)frames_down < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		local->at_5C[0].f = (float)x87_round(1.0 / f0);
	}
	vertices = VertexBufferLockSpace(2u, (uint32_t)vcParticleSystem_live_count(vc_particle_system) << 3, frame);
	local->at_50[1] = vertices;
	particle = vcParticle_next(vcParticleSystem_particles(vc_particle_system));
	local->at_6C[0] = particle;
	if (particle != 0u)
	{
		for (;;)
		{
			size = (double)vcParticle_size(particle);
			system_flags = (uint16_t)vcParticleSystem_flags(vc_particle_system);
			f1 = x87_round(1.0 - x87_round((double)(int32_t)vcParticle_life_left_ms(particle) / (double)(int32_t)vcParticle_life_ms(particle)));
			local->at_8[1].f = (float)x87_round(x87_round(x87_round(f1 * (double)vcParticleSystem_end_size_scale(vc_particle_system)) * size) + x87_round(x87_round(1.0 - f1) * size));
			if (((system_flags >> 8) & 1u) == 0u)
			{
				local->at_10 = particle + 4u;
				local->at_2C[0].u = frame + 0x38u;
				particle_position = local->at_10;
				camera_2 = camera_6;
				camera_offset = local->at_2C[0].u;
				y = x87_round((double)Vector3_y(particle_position) - (double)Camera_position(camera_2)[1]);
				t2 = x87_round((double)Vector3_z(particle_position) - (double)Camera_position(camera_2)[2]);
				Vector3_x(camera_offset) = (float)x87_round((double)Vector3_x(particle_position) - (double)Camera_position(camera_2)[0]);
				Vector3_y(camera_offset) = (float)y;
				Vector3_z(camera_offset) = (float)t2;
				camera_5 = camera_6;
				local->at_2C[0].u = frame + 0x38u;
				local->at_10 = camera_5 + 0xCu;
				local->at_0[1] = frame + 0x14u;
				view_position = local->at_0[1];
				camera_rotation = local->at_10;
				camera_offset_2 = local->at_2C[0].u;
				t3 = x87_round((double)Matrix3x3_zx(camera_rotation) * (double)Vector3_z(camera_offset_2));
				t4 = x87_round((double)Matrix3x3_zy(camera_rotation) * (double)Vector3_z(camera_offset_2));
				y = x87_round(t4 + x87_round(x87_round((double)Matrix3x3_yy(camera_rotation) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xy(camera_rotation) * (double)Vector3_x(camera_offset_2))));
				t5 = x87_round((double)Matrix3x3_zz(camera_rotation) * (double)Vector3_z(camera_offset_2));
				t6 = x87_round(t5 + x87_round(x87_round((double)Matrix3x3_yz(camera_rotation) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xz(camera_rotation) * (double)Vector3_x(camera_offset_2))));
				Vector3_x(view_position) = (float)x87_round(t3 + x87_round(x87_round((double)Matrix3x3_yx(camera_rotation) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xx(camera_rotation) * (double)Vector3_x(camera_offset_2))));
				Vector3_y(view_position) = (float)y;
				Vector3_z(view_position) = (float)t6;
				if (x87_float(local->at_1C) < (double)Camera_near_plane(camera_5))
				{
					particle = vcParticle_next(particle);
					local->at_6C[0] = particle;
					if (particle == 0u)
						break;
					particle = local->at_6C[0];
					frame_count = local->at_6C[1];
					continue;
				}
				frame_count = local->at_6C[1];
			}
			if ((int32_t)frame_count <= 1)
			{
				local->at_2C[2].u = 0u;
				local->at_2C[1].u = 0u;
			}
			else
			{
				if (vcParticleSystem_animate_frames(vc_particle_system) == 0u)
				{
					picture = vcParticleSystem_frame(vc_particle_system);
					if ((int32_t)picture < 0)
						picture = vcParticle_frame(particle);
				}
				else
					picture = x87_ftol(x87_round(x87_round(1.0 - x87_round((double)(int32_t)vcParticle_life_left_ms(particle) / (double)(int32_t)vcParticle_life_ms(particle))) * (double)(int32_t)local->at_6C[1]));
				if (picture == frame_count)
					picture = frame_count - 1u;
				frames_across = vcParticleSystem_frames_across(vc_particle_system);
				t7 = x86_urem64(0u, picture, frames_across);
				picture = x86_udiv64(0u, picture, frames_across);
				picture_column = t7;
				local->at_8[0].u = picture_column;
				f0 = (double)(int32_t)local->at_8[0].u;
				if ((int32_t)picture_column < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				f0 = x87_round(f0 * x87_float(local->at_68.u));
				local->at_8[0].u = picture;
				local->at_2C[2].f = (float)f0;
				f0 = (double)(int32_t)local->at_8[0].u;
				if ((int32_t)picture < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				local->at_2C[1].f = (float)x87_round(f0 * x87_float(local->at_5C[0].u));
			}
			life_left_ms = vcParticle_life_left_ms(particle);
			fade_out_elapsed = local->at_174[0];
			if (fade_out_elapsed <= life_left_ms)
			{
				age_ms = vcParticle_life_ms(particle) - life_left_ms;
				t8 = local->at_174[1];
				local->at_0[1] = age_ms;
				if (t8 <= age_ms)
					color = vcParticle_color(particle) | 0xFF000000u;
				else
					color = (x87_ftol(x87_round((double)(int32_t)local->at_0[1] * x87_float(local->at_74[0].u))) << 24) | vcParticle_color(particle);
			}
			else
			{
				fade_out_elapsed -= life_left_ms;
				local->at_8[0].u = fade_out_elapsed;
				f0 = (double)(int32_t)local->at_8[0].u;
				if ((int32_t)fade_out_elapsed < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				color = (x87_ftol(x87_round(255.0 - x87_round(f0 * x87_float(local->at_74[1].u)))) << 24) | vcParticle_color(particle);
			}
			system_flags = (uint16_t)vcParticleSystem_flags(vc_particle_system);
			local->at_10 = frame + 0x7Cu;
			if ((system_flags & 2u) == 0u)
			{
				f0 = x87_round(x87_float(local->at_8[1].u) * (double)vcParticle_turn_cos(particle));
				ecx = local->at_2C[2].u;
				local->at_8[1].f = (float)x87_round(x87_float(local->at_8[1].u) * (double)vcParticle_turn_sin(particle));
				if (((system_flags >> 8) & 1u) != 0u)
				{
					local->at_7C[0] = (float)x87_round(f0 + (double)Vector3_x(vcParticle_position_VA(particle)));
					f1 = x87_float(local->at_8[1].u);
					local->at_7C[1] = Vector3_y(vcParticle_position_VA(particle));
					f1 = x87_round(f1 + (double)Vector3_z(vcParticle_position_VA(particle)));
					eax = local->at_2C[1].u;
					local->color = color;
					local->at_8C[0] = ecx;
					local->at_84.f = (float)f1;
					local->at_8C[1] = eax;
					local->at_94[0] = (float)x87_round(x87_float(local->at_8[1].u) + (double)Vector3_x(vcParticle_position_VA(particle)));
					local->at_94[1] = Vector3_y(vcParticle_position_VA(particle));
					f1 = x87_round((double)Vector3_z(vcParticle_position_VA(particle)) - f0);
					local->color_2 = color;
					local->at_A8 = eax;
					local->at_9C.f = (float)f1;
					f1 = x87_round(x87_float(local->at_2C[2].u) + x87_float(local->at_68.u));
					local->at_A4 = (float)f1;
					local->at_AC[0] = (float)x87_round((double)Vector3_x(vcParticle_position_VA(particle)) - f0);
					local->at_AC[1] = Vector3_y(vcParticle_position_VA(particle));
					f2 = x87_round((double)Vector3_z(vcParticle_position_VA(particle)) - x87_float(local->at_8[1].u));
					local->color_3 = color;
					local->at_B4.f = (float)f2;
					local->at_BC.f = (float)f1;
					f1 = x87_round(x87_float(local->at_2C[1].u) + x87_float(local->at_5C[0].u));
					local->at_C0 = (float)f1;
					local->at_C4[0] = (float)x87_round((double)Vector3_x(vcParticle_position_VA(particle)) - x87_float(local->at_8[1].u));
					t9 = f1;
					f1 = f0;
					f0 = t9;
					local->at_C4[1] = Vector3_y(vcParticle_position_VA(particle));
					local->at_CC.f = (float)x87_round((double)Vector3_z(vcParticle_position_VA(particle)) - -f1);
				}
				else
				{
					f1 = x87_round((double)local->at_14[0] + f0);
					local->at_84.u = local->at_1C;
					eax = local->at_2C[1].u;
					local->at_8C[0] = ecx;
					local->at_7C[0] = (float)f1;
					ecx = local->at_1C;
					f1 = x87_float(local->at_8[1].u);
					local->at_8C[1] = eax;
					f1 = x87_round(f1 + (double)local->at_14[1]);
					local->at_A8 = eax;
					local->color = color;
					local->at_7C[1] = (float)f1;
					local->at_9C.u = ecx;
					f1 = x87_float(local->at_8[1].u);
					local->color_2 = color;
					f1 = x87_round(f1 + (double)local->at_14[0]);
					local->at_B4.u = ecx;
					local->color_3 = color;
					local->at_CC.u = ecx;
					local->at_94[0] = (float)f1;
					local->at_94[1] = (float)x87_round((double)local->at_14[1] - f0);
					f1 = x87_round(x87_float(local->at_2C[2].u) + x87_float(local->at_68.u));
					local->at_A4 = (float)f1;
					local->at_AC[0] = (float)x87_round((double)local->at_14[0] - f0);
					local->at_AC[1] = (float)x87_round((double)local->at_14[1] - x87_float(local->at_8[1].u));
					local->at_BC.f = (float)f1;
					f1 = x87_round(x87_float(local->at_2C[1].u) + x87_float(local->at_5C[0].u));
					local->at_C0 = (float)f1;
					local->at_C4[0] = (float)x87_round((double)local->at_14[0] - x87_float(local->at_8[1].u));
					t10 = f1;
					f1 = f0;
					f0 = t10;
					local->at_C4[1] = (float)x87_round((double)local->at_14[1] - -f1);
				}
				ecx = local->at_2C[2].u;
				local->at_D8.f = (float)f0;
				local->color_4 = color;
				local->at_D4 = ecx;
				local->at_0[1] = 0x60u;
				local->at_8[0].u = frame + 0x7Cu;
				x86_rep_movs32(local->at_50[1], local->at_8[0].u, local->at_0[1] >> 2);
				vc_particle_system = local->at_50[0];
				particle = local->at_6C[0];
				ecx = local->at_50[2] + 2u;
				eax = local->at_64 + 4u;
				local->at_50[1] = local->at_50[1] + 0x60u;
				local->at_50[2] = ecx;
				local->at_64 = eax;
			}
			else
			{
				local->at_2C[0].u = particle + 0x10u;
				local->at_0[1] = frame + 0x38u;
				tail_position = local->at_2C[0].u;
				camera_2 = camera_6;
				camera_offset = local->at_0[1];
				y = x87_round((double)Vector3_y(tail_position) - (double)Camera_position(camera_2)[1]);
				t11 = x87_round((double)Vector3_z(tail_position) - (double)Camera_position(camera_2)[2]);
				Vector3_x(camera_offset) = (float)x87_round((double)Vector3_x(tail_position) - (double)Camera_position(camera_2)[0]);
				Vector3_y(camera_offset) = (float)y;
				Vector3_z(camera_offset) = (float)t11;
				local->at_0[1] = frame + 0x38u;
				local->at_2C[0].u = camera_6 + 0xCu;
				local->at_8[0].u = frame + 0x44u;
				view_tail = local->at_8[0].u;
				camera_rotation = local->at_2C[0].u;
				camera_offset_2 = local->at_0[1];
				t12 = x87_round((double)Matrix3x3_zx(camera_rotation) * (double)Vector3_z(camera_offset_2));
				t13 = x87_round((double)Matrix3x3_zy(camera_rotation) * (double)Vector3_z(camera_offset_2));
				y = x87_round(t13 + x87_round(x87_round((double)Matrix3x3_yy(camera_rotation) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xy(camera_rotation) * (double)Vector3_x(camera_offset_2))));
				t14 = x87_round((double)Matrix3x3_zz(camera_rotation) * (double)Vector3_z(camera_offset_2));
				t15 = x87_round(t14 + x87_round(x87_round((double)Matrix3x3_yz(camera_rotation) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xz(camera_rotation) * (double)Vector3_x(camera_offset_2))));
				Vector3_x(view_tail) = (float)x87_round(t12 + x87_round(x87_round((double)Matrix3x3_yx(camera_rotation) * (double)Vector3_y(camera_offset_2)) + x87_round((double)Matrix3x3_xx(camera_rotation) * (double)Vector3_x(camera_offset_2))));
				Vector3_y(view_tail) = (float)y;
				Vector3_z(view_tail) = (float)t15;
				f0 = x87_round((double)local->at_14[1] - (double)local->at_44[1]);
				local->at_28 = 0u;
				local->at_20[0] = (float)f0;
				f0 = (double)local->at_44[0];
				local->at_8[0].u = frame + 0x20u;
				f0 = x87_round(f0 - (double)local->at_14[0]);
				local->at_0[1] = frame + 0x20u;
				local->at_20[1] = (float)f0;
				side_3 = local->at_0[1];
				side_2 = local->at_8[0].u;
				t16 = x87_round((double)Vector3_z(side_3) * (double)Vector3_z(side_2));
				local->at_5C[1].f = (float)x87_round(t16 + x87_round(x87_round((double)Vector3_y(side_3) * (double)Vector3_y(side_2)) + x87_round((double)Vector3_x(side_3) * (double)Vector3_x(side_2))));
				f0 = x87_round(sqrt(x87_float(local->at_5C[1].u)));
				if (f0 < 0.0001f)
				{
					particle = vcParticle_next(particle);
					local->at_6C[0] = particle;
					if (particle == 0u)
						break;
					particle = local->at_6C[0];
					frame_count = local->at_6C[1];
					continue;
				}
				f1 = x87_round(x87_float(local->at_8[1].u) / f0);
				local->at_2C[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x20u;
				local->at_8[0].f = (float)f1;
				side_3 = local->at_2C[0].u;
				side = local->at_0[1];
				y = x87_round((double)Vector3_y(side_3) * x87_float(local->at_8[0].u));
				t17 = x87_round((double)Vector3_z(side_3) * x87_float(local->at_8[0].u));
				Vector3_x(side) = (float)x87_round((double)Vector3_x(side_3) * x87_float(local->at_8[0].u));
				Vector3_y(side) = (float)y;
				Vector3_z(side) = (float)t17;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x14u;
				view_position_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_position_2) + (double)Vector3_y(side_2));
				t18 = x87_round((double)Vector3_z(view_position_2) + (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_position_2) + (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t18;
				eax = local->at_2C[1].u;
				local->at_8C[0] = local->at_2C[2].u;
				local->at_8C[1] = eax;
				local->at_10 = frame + 0x94u;
				local->color = color;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x44u;
				view_tail_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_tail_2) + (double)Vector3_y(side_2));
				t19 = x87_round((double)Vector3_z(view_tail_2) + (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_tail_2) + (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t19;
				f0 = x87_round(x87_float(local->at_2C[2].u) + x87_float(local->at_68.u));
				local->at_A8 = local->at_2C[1].u;
				local->at_10 = frame + 0xACu;
				local->at_8[1].f = (float)f0;
				local->at_A4 = (float)f0;
				local->color_2 = color;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x44u;
				view_tail_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_tail_2) - (double)Vector3_y(side_2));
				t20 = x87_round((double)Vector3_z(view_tail_2) - (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_tail_2) - (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t20;
				f0 = x87_round(x87_float(local->at_2C[1].u) + x87_float(local->at_5C[0].u));
				local->at_BC.u = local->at_8[1].u;
				local->at_10 = frame + 0xC4u;
				local->at_2C[0].f = (float)f0;
				local->at_C0 = (float)f0;
				local->color_3 = color;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x14u;
				view_position_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_position_2) - (double)Vector3_y(side_2));
				t21 = x87_round((double)Vector3_z(view_position_2) - (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_position_2) - (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t21;
				f0 = (double)local->at_20[1];
				ecx = local->at_2C[0].u;
				f1 = -(double)local->at_20[0];
				local->at_D4 = local->at_2C[2].u;
				local->at_20[1] = (float)f1;
				local->at_D8.u = ecx;
				local->at_10 = frame + 0xDCu;
				local->at_20[0] = (float)-f0;
				local->color_4 = color;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x14u;
				view_position_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_position_2) + (double)Vector3_y(side_2));
				t22 = x87_round((double)Vector3_z(view_position_2) + (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_position_2) + (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t22;
				eax = local->at_2C[1].u;
				local->at_EC[0] = local->at_2C[2].u;
				local->at_EC[1] = eax;
				local->color_5 = color;
				local->at_10 = frame + 0xF4u;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x44u;
				view_tail_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_tail_2) + (double)Vector3_y(side_2));
				t23 = x87_round((double)Vector3_z(view_tail_2) + (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_tail_2) + (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t23;
				ecx = local->at_2C[1].u;
				local->at_104[0] = local->at_8[1].u;
				local->at_104[1] = ecx;
				local->at_10 = frame + 0x10Cu;
				local->color_6 = color;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x44u;
				view_tail_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_tail_2) - (double)Vector3_y(side_2));
				t24 = x87_round((double)Vector3_z(view_tail_2) - (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_tail_2) - (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t24;
				eax = local->at_2C[0].u;
				local->at_11C[0] = local->at_8[1].u;
				local->at_11C[1] = eax;
				local->at_10 = frame + 0x124u;
				local->color_7 = color;
				local->at_8[0].u = frame + 0x20u;
				local->at_0[1] = frame + 0x14u;
				view_position_2 = local->at_0[1];
				side_2 = local->at_8[0].u;
				vertex = local->at_10;
				y = x87_round((double)Vector3_y(view_position_2) - (double)Vector3_y(side_2));
				t25 = x87_round((double)Vector3_z(view_position_2) - (double)Vector3_z(side_2));
				Vector3_x(ColorUvVertex_position_VA(vertex)) = (float)x87_round((double)Vector3_x(view_position_2) - (double)Vector3_x(side_2));
				Vector3_y(ColorUvVertex_position_VA(vertex)) = (float)y;
				Vector3_z(ColorUvVertex_position_VA(vertex)) = (float)t25;
				eax = local->at_2C[0].u;
				local->color_8 = color;
				edx = local->at_2C[2].u;
				local->at_134[1] = eax;
				local->at_134[0] = edx;
				local->at_0[1] = 0xC0u;
				local->at_8[0].u = frame + 0x7Cu;
				x86_rep_movs32(local->at_50[1], local->at_8[0].u, local->at_0[1] >> 2);
				vc_particle_system = local->at_50[0];
				particle = local->at_6C[0];
				ecx = local->at_50[2] + 4u;
				eax = local->at_64 + 8u;
				local->at_50[1] = local->at_50[1] + 0xC0u;
				local->at_50[2] = ecx;
				local->at_64 = eax;
			}
			particle = vcParticle_next(particle);
			local->at_6C[0] = particle;
			if (particle == 0u)
				break;
			particle = local->at_6C[0];
			frame_count = local->at_6C[1];
		}
	}
	DoNothing();
	result = local->at_50[2];
	if ((int32_t)result <= 0)
	{
		g_esp = g_esp + 0x180u;
		return result;
	}
	camera_4 = camera_6;
	RenderMaterialBind(vc_particle_system + 0xC8u, camera_4, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSetOrDefault(0u);
	if (((vcParticleSystem_flags(vc_particle_system) >> 8) & 1u) == 0u)
		WorldTransformSet(0u);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = 0u;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001440BFu, 1, 0u);
	}
	x86_call(D3DDevice_DrawVertices, 0x001440D3u, 3, 8u, local->at_0[0], local->at_64);
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001440EDu, 1, eax);
	}
	result = WorldTransformSet(camera_4 + 0x150u);
	g_esp = g_esp + 0x180u;
	return result;
}

void vcParticleSystem_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemNewParticle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcParticleSystemNewParticle(g_ebx, g_edi, ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ObjectBuildElementFreeList_entry(void)
{
	ObjectBuildElementFreeList(g_edx);
	g_esp += 4u;
}

void vcParticleSystem_InUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_InUse(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystemQueueDraw(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemComputeBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	vcParticleSystemComputeBounds(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void vcParticleSystemSetCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcParticleSystemSetCount(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemStartEmitting_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcParticleSystemStartEmitting(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemStopEmitting_entry(void)
{
	g_eax = vcParticleSystemStopEmitting(ARG32(0));
	g_esp += 4u;
}

void vcParticleSystemRestart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcParticleSystemRestart(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemSetPaused_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcParticleSystemSetPaused(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemEmitParticle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystemEmitParticle(ARG32(0), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_Reload(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystemMoved_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystemMoved(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = vcParticleSystem_Register();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcParticleSystem_Collect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystem_Collect(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemNewParticle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	vcBeamParticleSystemNewParticle(g_edi, ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void vcParticleSystemDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcParticleSystemDraw(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
