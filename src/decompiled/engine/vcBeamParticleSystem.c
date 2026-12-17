/**
 *    Name:        engine/vcBeamParticleSystem.c
 *    Description: the engine's vcBeamParticleSystem class: its registration and callbacks
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The vcBeamParticleSystem class create: a scene object of 0x1A0 bytes with its settings at their starts
   (+0x160 0.05, +0x164 1.0, +0x170 the 0x32 particles it has room for) and its object (+0xC8) empty. */
uint32_t vcBeamParticleSystem_Create(uint32_t edx, uint32_t handle)
{
	uint32_t allocation = 0, vc_beam_particle_system = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00137B2Eu, 2, 1u, 0x1A0u);
	allocation = g_eax;
	vc_beam_particle_system = allocation;
	vcBeamParticleSystem_object(vc_beam_particle_system) = 0u;
	Vector3_x(vcBeamParticleSystem_acceleration_VA(vc_beam_particle_system)) = 0.0f;
	Vector3_y(vcBeamParticleSystem_acceleration_VA(vc_beam_particle_system)) = -9.8f;
	Vector3_z(vcBeamParticleSystem_acceleration_VA(vc_beam_particle_system)) = 0.0f;
	vcSceneObjectInit(handle_2, vc_beam_particle_system, 0x12u);
	vcBeamParticleSystem_hit_layers(vc_beam_particle_system) = 0u;
	vcBeamParticleSystem_fade_in_ms(vc_beam_particle_system) = 0u;
	vcBeamParticleSystem_frames_across(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_frames_down(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_max_length(vc_beam_particle_system) = 0.05f;
	vcBeamParticleSystem_end_size_scale(vc_beam_particle_system) = 1.0;
	vcBeamParticleSystem_particle_capacity(vc_beam_particle_system) = 0x32;
	return vc_beam_particle_system;
}

/* The vcBeamParticleSystem class destroy: lets go of the object it draws with (+0xC8), frees its
   particle array (+0x178), takes it out of the scene and frees it. */
uint32_t vcBeamParticleSystem_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t result = 0, system_handle = 0, vc_beam_particle_system = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_beam_particle_system = object;
	vcObjectRelease(vcBeamParticleSystem_object(vc_beam_particle_system));
	g_edx = edx;
	x86_call(crt_free, 0x00137BCDu, 1, vcBeamParticleSystem_particles(vc_beam_particle_system));
	system_handle = handle_2;
	vcSceneObjectRemove(system_handle, vc_beam_particle_system);
	g_edx = system_handle;
	x86_call(crt_free, 0x00137BDEu, 1, vc_beam_particle_system);
	result = g_eax;
	return result;
}

/* The vcBeamParticleSystem size in bytes: 0x1EC and 0x4C for each of its particles (the room it has,
   +0x170), plus its object size when asked with the children. */
uint32_t vcBeamParticleSystem_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t own_size = 0, size = 0, vc_beam_particle_system = 0, with_children_2 = 0;

	vc_beam_particle_system = object;
	with_children_2 = with_children;
	own_size = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system) * 0x4Cu + 0x1ECu;
	if (with_children_2 == 0u)
		return own_size;
	size = vcObjectGetSize(vcBeamParticleSystem_object(vc_beam_particle_system), with_children_2);
	size += own_size;
	return size;
}

/* Links a beam particle system's particles into its free list, keeping the first as the head of the live
   ones, with none alive. */
void vcBeamParticleSystemBuildFreeList(uint32_t vc_beam_particle_system)
{
	uint32_t edi = 0, next_particle = 0, particle = 0, particles_end = 0;

	particle = vcBeamParticleSystem_particles(vc_beam_particle_system);
	edi = 0u;
	vcBeamParticle_next(particle) = 0u;
	vcBeamParticle_life_left_ms(particle) = -1;
	particles_end = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system) * 0x4Cu + vcBeamParticleSystem_particles(vc_beam_particle_system);
	particle += 0x4Cu;
	vcBeamParticleSystem_free_particle(vc_beam_particle_system) = particle;
	if (particle != particles_end)
	{
		do
		{
			next_particle = particle + 0x4Cu;
			vcBeamParticle_next(particle) = next_particle;
			vcBeamParticle_life_left_ms(particle) = edi;
			particle = next_particle;
		} while (particle != particles_end);
	}
	vcBeamParticle_next(particle) = edi;
	vcBeamParticleSystem_live_count(vc_beam_particle_system) = edi;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	float at_C[2];
	uint32_t at_14[3];
	union { uint32_t u; float f; } at_20[2];
	uint32_t vector3;    /* Vector3 * */
	uint32_t position;    /* Vector3 * */
} vcBeamParticleSystemAimBeams_Locals;

/* Moves the start of each active beam of the system (the list at +0x178) to a point and, when it is
   given a direction, turns each beam's end 5 percent of the way toward it for the same length: the
   cannon weapons call it every frame. */
uint32_t vcBeamParticleSystemAimBeams(uint32_t system, uint32_t position, uint32_t direction)
{
	vcBeamParticleSystemAimBeams_Locals *local = NULL;
	uint32_t end_position = 0, end_position_2 = 0, end_position_3 = 0, frame = 0, offset = 0, offset_2 = 0, position_2 = 0, position_3 = 0, result = 0, vc_beam_particle = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, velocity = 0;
	double f0 = 0, f1 = 0, f3 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (vcBeamParticleSystemAimBeams_Locals *)XBOX_PTR(frame);
	result = system;
	vc_beam_particle = vcBeamParticleSystem_particles(result);
	if (vc_beam_particle == 0u)
	{
		g_esp = g_esp + 0x34u;
		return result;
	}
	do
	{
		if ((((uint8_t)vcBeamParticle_flags(vc_beam_particle)) & 4u) != 0u)
		{
			vector3 = position;
			position_2 = vc_beam_particle + 4u;
			Vector3_x(position_2) = Vector3_x(vector3);
			Vector3_y(vcBeamParticle_position_VA(vc_beam_particle)) = Vector3_y(vector3);
			Vector3_z(vcBeamParticle_position_VA(vc_beam_particle)) = Vector3_z(vector3);
			result = direction;
			if (result != 0u)
			{
				end_position_2 = vc_beam_particle + 0x10u;
				local->position = position_2;
				local->vector3 = end_position_2;
				end_position_3 = local->vector3;
				position_3 = local->position;
				offset = frame;
				y = x87_round((double)Vector3_y(end_position_3) - (double)Vector3_y(position_3));
				t1 = x87_round((double)Vector3_z(end_position_3) - (double)Vector3_z(position_3));
				Vector3_x(offset) = (float)x87_round((double)Vector3_x(end_position_3) - (double)Vector3_x(position_3));
				Vector3_y(offset) = (float)y;
				Vector3_z(offset) = (float)t1;
				offset_2 = frame;
				f0 = x87_round(x87_round((double)Vector3_z(offset_2) * (double)Vector3_z(offset_2)) + x87_round(x87_round((double)Vector3_y(offset_2) * (double)Vector3_y(offset_2)) + x87_round((double)Vector3_x(offset_2) * (double)Vector3_x(offset_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t2 = x87_round((double)Vector3_y(offset_2) * f1);
					t3 = x87_round(f3 * (double)Vector3_x(offset_2));
					Vector3_z(offset_2) = (float)x87_round((double)Vector3_z(offset_2) * f3);
					Vector3_y(offset_2) = (float)t2;
					Vector3_x(offset_2) = (float)t3;
					local->at_20[1].f = (float)f0;
				}
				else
					local->at_20[1].f = (float)f0;
				local->at_14[1] = local->at_20[1].u;
				velocity = vc_beam_particle + 0x1Cu;
				f0 = x87_round(x87_round((double)Vector3_z(velocity) * (double)Vector3_z(velocity)) + x87_round(x87_round((double)Vector3_y(velocity) * (double)Vector3_y(velocity)) + x87_round((double)Vector3_x(velocity) * (double)Vector3_x(velocity))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t4 = x87_round((double)Vector3_y(velocity) * f1);
					t5 = x87_round(f3 * (double)Vector3_x(velocity));
					Vector3_z(velocity) = (float)x87_round((double)Vector3_z(velocity) * f3);
					Vector3_y(velocity) = (float)t4;
					Vector3_x(velocity) = (float)t5;
					local->at_20[0].f = (float)f0;
				}
				else
					local->at_20[0].f = (float)f0;
				local->at_14[0] = local->at_20[0].u;
				vector3_2 = direction;
				f0 = x87_round(x87_round((double)Vector3_z(vector3_2) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3_2) * (double)Vector3_x(vector3_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t6 = x87_round((double)Vector3_y(vector3_2) * f1);
					t7 = x87_round(f3 * (double)Vector3_x(vector3_2));
					Vector3_z(vector3_2) = (float)x87_round((double)Vector3_z(vector3_2) * f3);
					Vector3_y(vector3_2) = (float)t6;
					Vector3_x(vector3_2) = (float)t7;
					local->at_C[1] = (float)f0;
				}
				else
					local->at_C[1] = (float)f0;
				local->at_14[2] = 0x3D4CCCCDu;
				offset_2 = frame;
				vector3_3 = direction;
				vector3 = direction;
				t8 = x87_round(x87_round(x87_round((double)Vector3_y(vector3_3) - (double)Vector3_y(offset_2)) * x87_float(local->at_14[2])) + (double)Vector3_y(offset_2));
				t9 = x87_round(x87_round(x87_round((double)Vector3_z(vector3_3) - (double)Vector3_z(offset_2)) * x87_float(local->at_14[2])) + (double)Vector3_z(offset_2));
				Vector3_x(vector3) = (float)x87_round(x87_round(x87_round((double)Vector3_x(vector3_3) - (double)Vector3_x(offset_2)) * x87_float(local->at_14[2])) + (double)Vector3_x(offset_2));
				Vector3_y(vector3) = (float)t8;
				Vector3_z(vector3) = (float)t9;
				vector3_2 = direction;
				f0 = x87_round(x87_round((double)Vector3_z(vector3_2) * (double)Vector3_z(vector3_2)) + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Vector3_y(vector3_2)) + x87_round((double)Vector3_x(vector3_2) * (double)Vector3_x(vector3_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t10 = x87_round((double)Vector3_y(vector3_2) * f1);
					t11 = x87_round(f3 * (double)Vector3_x(vector3_2));
					Vector3_z(vector3_2) = (float)x87_round((double)Vector3_z(vector3_2) * f3);
					Vector3_y(vector3_2) = (float)t10;
					Vector3_x(vector3_2) = (float)t11;
					local->at_C[0] = (float)f0;
				}
				else
					local->at_C[0] = (float)f0;
				local->vector3 = position_2;
				vector3_2 = direction;
				position_3 = local->vector3;
				end_position = end_position_2;
				t12 = x87_round(x87_round((double)Vector3_x(vector3_2) * x87_float(local->at_14[1])) + (double)Vector3_x(position_3));
				t13 = x87_round(x87_round((double)Vector3_y(vector3_2) * x87_float(local->at_14[1])) + (double)Vector3_y(position_3));
				Vector3_z(end_position) = (float)x87_round(x87_round((double)Vector3_z(vector3_2) * x87_float(local->at_14[1])) + (double)Vector3_z(position_3));
				Vector3_x(end_position) = (float)t12;
				Vector3_y(end_position) = (float)t13;
				vector3_2 = direction;
				result = vc_beam_particle + 0x1Cu;
				y = x87_round((double)Vector3_y(vector3_2) * x87_float(local->at_14[0]));
				t14 = x87_round((double)Vector3_z(vector3_2) * x87_float(local->at_14[0]));
				Vector3_x(result) = (float)x87_round((double)Vector3_x(vector3_2) * x87_float(local->at_14[0]));
				Vector3_y(result) = (float)y;
				Vector3_z(result) = (float)t14;
			}
		}
		vc_beam_particle = vcBeamParticle_next(vc_beam_particle);
	} while (vc_beam_particle != 0u);
	g_esp = g_esp + 0x34u;
	return result;
}

typedef volatile struct
{
	float at_0[3];
	float at_C[3];
	uint32_t at_18;
	uint8_t gap_1C[36];
	union { uint32_t u; float f; } at_40;
	float at_44;
	union { uint32_t u; float f; } at_48;
	union { uint32_t u; float f; } at_4C[4];
	uint32_t at_5C[3];
	uint32_t at_68[3];
	uint32_t at_74[3];
	union { uint32_t u; float f; } at_80;
	uint32_t at_84;
	union { uint32_t u; float f; } at_88;
	union { uint32_t u; float f; } at_8C[3];
	float at_98;
	float velocity_y;
	float velocity_z;
	float at_A4[3];
	union { uint32_t u; float f; } at_B0;
	uint32_t at_B4[3];
	uint32_t at_C0[2];
	uint32_t hit_layers;
	uint32_t at_CC;
	union { uint32_t u; float f; } at_D0;
	uint32_t at_D4[3];
	union { uint32_t u; float f; } at_E0[3];
	uint32_t at_EC;
	uint32_t from_y;
	uint32_t from_z;
	uint32_t direction_x;
	uint32_t direction_y;
	uint32_t direction_z;
	uint32_t reach;
	float length;
	uint8_t gap_10C[24];
	uint32_t at_124[2];
	uint32_t hit_layers_2;
	uint32_t at_130[8];
	float at_150;
	float end_position_y;
	float end_position_z;
	uint8_t gap_15C[12];
	float at_168;
} vcBeamParticleSystem_InUse_Locals;

/* The vcBeamParticleSystem class per-frame update (its in_use callback, given the time): spawns the
   particles that came due since the last time (the system's rate a second, for as long as it emits),
   then moves each live one, ages it and keeps its speed within its limit, and widens the system's box to
   hold them. Hands back 1 while it is alive, 0 when its life is over, or at once while it is paused. */
uint32_t vcBeamParticleSystem_InUse(uint32_t handle, uint32_t object, uint32_t time)
{
	vcBeamParticleSystem_InUse_Locals *local = NULL;
	uint8_t flags_3 = 0;
	uint32_t acceleration = 0, age_ms = 0, back_direction = 0, back_direction_2 = 0, bounds_max = 0, bounds_max_2 = 0, bounds_min = 0, bounds_min_2 = 0, direction = 0, direction_x = 0, direction_y = 0, direction_z = 0, ecx = 0, emit_duration_ms = 0, emit_duration_ms_2 = 0, emit_velocity = 0, emitter_offset = 0, emitter_velocity = 0, emitter_velocity_2 = 0, end_position = 0, end_position_2 = 0, flags = 0, flags_2 = 0, frame = 0, from_y = 0, from_z = 0, hit = 0, hit_callback = 0, hit_layers = 0, i = 0, ignore_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_position = 0, life_left_ms = 0, life_left_ms_2 = 0, live_count = 0, local_velocity = 0, new_particle = 0, new_start = 0, next = 0, normal = 0, normal_y = 0, normal_z = 0, particle_position = 0, particle_position_2 = 0, position = 0, position_2 = 0, position_3 = 0, position_4 = 0, position_5 = 0, position_6 = 0, previous_position = 0, reach = 0, since_spawn_ms = 0, size_margin = 0, spawn_count = 0, spawn_position = 0, spawn_velocity = 0, start_point = 0, start_point_2 = 0, system_flags = 0, system_position = 0, system_position_2 = 0, time_2 = 0, vc_beam_particle = 0, vc_beam_particle_2 = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, velocity = 0, velocity_2 = 0, velocity_3 = 0, velocity_4 = 0, velocity_5 = 0, velocity_direction = 0, velocity_step = 0, velocity_step_2 = 0;
	uint32_t saved_ecx = 0, stack_178 = 0, time_3 = 0, handle_2 = 0;
	float stack = 0;
	uint8_t t1 = 0, t21 = 0;
	float end_position_y = 0, end_position_z = 0, hit_x = 0, hit_y = 0, length = 0, length_3 = 0, position_y = 0, position_z = 0, system_position_y = 0, system_position_z = 0, velocity_y = 0, velocity_z = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, length_2 = 0, random_spread = 0, random_unit = 0, x = 0, y = 0, y_2 = 0, z = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t22 = 0, t23 = 0;

	g_esp = g_esp - 0x16Cu;
	frame = g_esp;
	local = (vcBeamParticleSystem_InUse_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	time_3 = time;
	vc_beam_particle_system = object;
	t1 = ((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 4u;
	local->at_80.u = vc_beam_particle_system;
	if (t1 != 0u)
	{
		g_esp = g_esp + 0x16Cu;
		return 0u;
	}
	age_ms = vcBeamParticleSystem_age_ms(vc_beam_particle_system);
	local->at_40.u = vc_beam_particle_system + 0x24u;
	vcBeamParticleSystem_age_ms(vc_beam_particle_system) = age_ms + 0x21u;
	local->at_48.u = frame + 0x1Cu;
	system_position = local->at_40.u;
	last_position = vc_beam_particle_system + 0x18Cu;
	emitter_velocity_2 = local->at_48.u;
	y = x87_round(FLOAT_AT(system_position + 4u) - (double)Vector3_y(last_position));
	t2 = x87_round(FLOAT_AT(system_position + 8u) - (double)Vector3_z(last_position));
	Vector3_x(emitter_velocity_2) = (float)x87_round(FLOAT_AT(system_position) - (double)Vector3_x(last_position));
	Vector3_y(emitter_velocity_2) = (float)y;
	Vector3_z(emitter_velocity_2) = (float)t2;
	f0 = x87_round((double)vcBeamParticleSystem_inherit_velocity(vc_beam_particle_system) * 30.30303f);
	local->at_40.u = frame + 0x1Cu;
	local->at_48.f = (float)f0;
	emitter_velocity = local->at_40.u;
	emitter_velocity_2 = frame + 0x1Cu;
	y = x87_round((double)Vector3_y(emitter_velocity) * x87_float(local->at_48.u));
	t3 = x87_round((double)Vector3_z(emitter_velocity) * x87_float(local->at_48.u));
	Vector3_x(emitter_velocity_2) = (float)x87_round((double)Vector3_x(emitter_velocity) * x87_float(local->at_48.u));
	Vector3_y(emitter_velocity_2) = (float)y;
	Vector3_z(emitter_velocity_2) = (float)t3;
	local->at_48.u = 0x3D072B02u;
	local->at_40.u = vc_beam_particle_system + 0xBCu;
	acceleration = local->at_40.u;
	velocity_step_2 = frame + 0x34u;
	y = x87_round((double)Vector3_y(acceleration) * x87_float(local->at_48.u));
	t4 = x87_round((double)Vector3_z(acceleration) * x87_float(local->at_48.u));
	Vector3_x(velocity_step_2) = (float)x87_round((double)Vector3_x(acceleration) * x87_float(local->at_48.u));
	Vector3_y(velocity_step_2) = (float)y;
	Vector3_z(velocity_step_2) = (float)t4;
	flags = vcBeamParticleSystem_flags(vc_beam_particle_system);
	if ((flags & 0x30u) == 0u)
	{
		if ((flags & 8u) == 0u)
		{
			time_2 = time;
			since_spawn_ms = time_2 - vcBeamParticleSystem_last_spawn(vc_beam_particle_system);
			local->at_88.u = since_spawn_ms;
			f0 = (double)(int32_t)local->at_88.u;
			if ((int32_t)since_spawn_ms < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			spawn_count = x87_ftol(x87_round(x87_round(f0 * 0.001f) * (double)vcBeamParticleSystem_rate(vc_beam_particle_system)));
			if ((int32_t)spawn_count > 0)
				vcBeamParticleSystem_last_spawn(vc_beam_particle_system) = time_2;
			emit_duration_ms_2 = vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system);
			if (emit_duration_ms_2 != 0u && emit_duration_ms_2 < vcBeamParticleSystem_age_ms(vc_beam_particle_system))
				spawn_count = 0u;
		}
		else if (((flags >> 8) & 0x10u) == 0u)
			spawn_count = local->at_88.u;
		else
		{
			spawn_count = x87_ftol((double)vcBeamParticleSystem_rate(vc_beam_particle_system));
			vcBeamParticleSystem_flags(vc_beam_particle_system) = flags & ~0x1000u;
		}
		i = 0u;
		if ((int32_t)spawn_count > 0)
		{
			local->at_48.u = vc_beam_particle_system + 0x24u;
			local->at_B0.u = frame + 0x8Cu;
			local->at_4C[3].u = frame + 0x4Cu;
			local->at_B4[2] = frame + 0xCu;
			local->at_84 = frame + 0x28u;
			ecx = frame + 0x28u;
			saved_ecx = ecx;
			stack_178 = frame + 0x1Cu;
			local->at_18 = frame + 0x98u;
			do
			{
				random_spread = vcRandomSpread();
				local->at_8C[0].f = (float)x87_round(x87_round(random_spread * (double)Vector3_x(vcBeamParticleSystem_emitter_size_VA(vc_beam_particle_system))) * 0.5);
				random_spread = vcRandomSpread();
				local->at_8C[1].f = (float)x87_round(x87_round(random_spread * (double)Vector3_y(vcBeamParticleSystem_emitter_size_VA(vc_beam_particle_system))) * 0.5);
				random_spread = vcRandomSpread();
				local->at_8C[2].f = (float)x87_round(x87_round(random_spread * (double)Vector3_z(vcBeamParticleSystem_emitter_size_VA(vc_beam_particle_system))) * 0.5);
				spawn_position = local->at_4C[3].u;
				vc_beam_particle_system_2 = local->at_80.u;
				emitter_offset = local->at_B0.u;
				system_position_2 = local->at_48.u;
				y = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[3] * (double)Vector3_x(emitter_offset)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[4] * (double)Vector3_y(emitter_offset)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[5] * (double)Vector3_z(emitter_offset)))) + FLOAT_AT(system_position_2 + 4u));
				t5 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[6] * (double)Vector3_x(emitter_offset)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[7] * (double)Vector3_y(emitter_offset)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[8] * (double)Vector3_z(emitter_offset)))) + FLOAT_AT(system_position_2 + 8u));
				Vector3_x(spawn_position) = (float)x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[0] * (double)Vector3_x(emitter_offset)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[1] * (double)Vector3_y(emitter_offset)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[2] * (double)Vector3_z(emitter_offset)))) + FLOAT_AT(system_position_2));
				Vector3_y(spawn_position) = (float)y;
				Vector3_z(spawn_position) = (float)t5;
				random_unit = vcRandomUnit();
				stack = (float)x87_round(random_unit * 3.1415927f);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * (double)vcBeamParticleSystem_spread_angle(vc_beam_particle_system)) * 0.017453292f);
				local->at_44 = (float)f0_2;
				local->at_40.f = (float)x87_sin(f0_2);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * (double)vcBeamParticleSystem_speed_spread(vc_beam_particle_system)) + (double)vcBeamParticleSystem_speed(vc_beam_particle_system));
				local->at_C[0] = (float)x87_round(x87_round(x87_cos(stack) * x87_float(local->at_40.u)) * f0_2);
				local->at_C[1] = (float)x87_round(x87_round(x87_sin(stack) * x87_float(local->at_40.u)) * f0_2);
				local->at_C[2] = (float)x87_round(x87_cos((double)local->at_44) * f0_2);
				emit_velocity = local->at_84;
				vc_beam_particle_system_2 = local->at_80.u;
				local_velocity = local->at_B4[2];
				y = x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[5] * (double)Vector3_z(local_velocity)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[4] * (double)Vector3_y(local_velocity)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[3] * (double)Vector3_x(local_velocity))));
				t6 = x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[8] * (double)Vector3_z(local_velocity)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[7] * (double)Vector3_y(local_velocity)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[6] * (double)Vector3_x(local_velocity))));
				Vector3_x(emit_velocity) = (float)x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[2] * (double)Vector3_z(local_velocity)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[1] * (double)Vector3_y(local_velocity)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[0] * (double)Vector3_x(local_velocity))));
				Vector3_y(emit_velocity) = (float)y;
				Vector3_z(emit_velocity) = (float)t6;
				emitter_velocity = stack_178;
				ecx = saved_ecx;
				spawn_velocity = local->at_18;
				y = x87_round((double)Vector3_y(emitter_velocity) + FLOAT_AT(ecx + 4u));
				t7 = x87_round((double)Vector3_z(emitter_velocity) + FLOAT_AT(ecx + 8u));
				Vector3_x(spawn_velocity) = (float)x87_round((double)Vector3_x(emitter_velocity) + FLOAT_AT(ecx));
				Vector3_y(spawn_velocity) = (float)y;
				Vector3_z(spawn_velocity) = (float)t7;
				random_spread = vcRandomSpread();
				new_particle = frame + 0x4Cu;
				ecx = float_to_bits((float)x87_round(x87_round(random_spread * (double)vcBeamParticleSystem_size_spread(vc_beam_particle_system)) + (double)vcBeamParticleSystem_size(vc_beam_particle_system)));
				vcBeamParticleSystemNewParticle(vc_beam_particle_system, frame + 0x98u, ecx, &new_particle, &ecx);
				if (new_particle == 0u)
					break;
				i++;
			} while ((int32_t)i < (int32_t)spawn_count);
		}
	}
	vc_beam_particle_2 = vcBeamParticleSystem_particles(vc_beam_particle_system);
	next = vcBeamParticle_next(vc_beam_particle_2);
	if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u) != 0u)
	{
		local->at_68[0] = 0x7F7FFFFFu;
		local->at_68[1] = 0x7F7FFFFFu;
		local->at_68[2] = 0x7F7FFFFFu;
		local->at_74[0] = 0xFF7FFFFFu;
		local->at_74[1] = 0xFF7FFFFFu;
		local->at_74[2] = 0xFF7FFFFFu;
	}
	if (next != 0u)
	{
		do
		{
			if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 0x20u) != 0u)
				vcBeamParticle_flags(next) &= ~4u;
			if ((((uint8_t)vcBeamParticle_flags(next)) & 4u) != 0u)
			{
				velocity = next + 0x1Cu;
				local->at_40.u = 0u;
				velocity_2 = velocity;
				local->at_48.f = (float)x87_round(sqrt(x87_round(x87_round((double)Vector3_z(velocity_2) * (double)Vector3_z(velocity_2)) + x87_round(x87_round((double)Vector3_y(velocity_2) * (double)Vector3_y(velocity_2)) + x87_round((double)Vector3_x(velocity_2) * (double)Vector3_x(velocity_2))))));
				if (!(x87_float(local->at_48.u) > 0.0f))
					local->at_B0.u = 0x3D072B02u;
				else
					local->at_B0.f = (float)x87_round(x87_float(local->at_48.u) * 0.033f);
				f0 = x87_round(x87_float(local->at_B0.u) + (double)vcBeamParticle_grown_length(next));
				vcBeamParticle_grown_length(next) = (float)f0;
				if (f0 > (double)vcBeamParticleSystem_max_length(vc_beam_particle_system))
				{
					f0 = x87_round(f0 - (double)vcBeamParticleSystem_max_length(vc_beam_particle_system));
					vcBeamParticle_grown_length(next) = vcBeamParticleSystem_max_length(vc_beam_particle_system);
					flags_2 = vcBeamParticle_flags(next);
					local->at_40.f = (float)f0;
					vcBeamParticle_flags(next) = flags_2 & ~4u;
					Vector3NormalizeReturnLength(frame + 0x118u, velocity);
					particle_position_2 = next + 4u;
					f0 = x87_round(x87_float(local->at_40.u) - x87_float(local->at_B0.u));
					local->at_84 = frame + 0x118u;
					stack_178 = float_to_bits((float)f0);
					local->at_18 = particle_position_2;
					velocity_direction = local->at_84;
					particle_position = local->at_18;
					t8 = x87_round(x87_round((double)Vector3_x(velocity_direction) * x87_float(stack_178)) + (double)Vector3_x(particle_position));
					t9 = x87_round(x87_round((double)Vector3_y(velocity_direction) * x87_float(stack_178)) + (double)Vector3_y(particle_position));
					Vector3_z(particle_position_2) = (float)x87_round(x87_round((double)Vector3_z(velocity_direction) * x87_float(stack_178)) + (double)Vector3_z(particle_position));
					Vector3_x(particle_position_2) = (float)t8;
					Vector3_y(particle_position_2) = (float)t9;
				}
				vcBeamParticle_length(next) = (float)x87_round(x87_round(x87_float(local->at_B0.u) - x87_float(local->at_40.u)) + (double)vcBeamParticle_length(next));
			}
			life_left_ms = vcBeamParticle_life_left_ms(next) - 0x21u;
			vcBeamParticle_life_left_ms(next) = life_left_ms;
			if ((int32_t)life_left_ms > 0)
			{
				position_4 = next + 4u;
				local->at_A4[0] = Vector3_x(vcBeamParticle_position_VA(next));
				local->at_A4[1] = Vector3_y(vcBeamParticle_position_VA(next));
				local->at_A4[2] = Vector3_z(vcBeamParticle_position_VA(next));
				if ((((uint8_t)vcBeamParticle_flags(next)) & 4u) == 0u)
				{
					velocity_5 = next + 0x1Cu;
					local->at_18 = velocity_5;
					velocity_2 = local->at_18;
					velocity_step = frame + 0x34u;
					velocity_3 = velocity_5;
					y = x87_round((double)Vector3_y(velocity_2) + (double)Vector3_y(velocity_step));
					t10 = x87_round((double)Vector3_z(velocity_2) + (double)Vector3_z(velocity_step));
					Vector3_x(velocity_3) = (float)x87_round((double)Vector3_x(velocity_2) + (double)Vector3_x(velocity_step));
					Vector3_y(velocity_3) = (float)y;
					Vector3_z(velocity_3) = (float)t10;
					if ((double)vcBeamParticleSystem_max_speed(vc_beam_particle_system) > 0.0f)
					{
						x = -(double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						if (!(x > (double)Vector3_x(velocity_5)))
						{
							if (!((double)Vector3_x(velocity_5) > (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system)))
								x = (double)Vector3_x(velocity_5);
							else
								x = (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						}
						Vector3_x(velocity_5) = (float)x;
						y_2 = -(double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						if (!(y_2 > (double)Vector3_y(vcBeamParticle_velocity_VA(next))))
						{
							if (!((double)Vector3_y(vcBeamParticle_velocity_VA(next)) > (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system)))
								y_2 = (double)Vector3_y(vcBeamParticle_velocity_VA(next));
							else
								y_2 = (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						}
						Vector3_y(vcBeamParticle_velocity_VA(next)) = (float)y_2;
						z = -(double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						if (!(z > (double)Vector3_z(vcBeamParticle_velocity_VA(next))))
						{
							if (!((double)Vector3_z(vcBeamParticle_velocity_VA(next)) > (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system)))
								z = (double)Vector3_z(vcBeamParticle_velocity_VA(next));
							else
								z = (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						}
						Vector3_z(vcBeamParticle_velocity_VA(next)) = (float)z;
					}
					local->at_B4[2] = 0x3D072B02u;
					local->at_18 = velocity_5;
					velocity_2 = local->at_18;
					position = position_4;
					position_3 = position_4;
					t11 = x87_round(x87_round((double)Vector3_x(velocity_2) * x87_float(local->at_B4[2])) + (double)Vector3_x(position));
					t12 = x87_round(x87_round((double)Vector3_y(velocity_2) * x87_float(local->at_B4[2])) + (double)Vector3_y(position));
					Vector3_z(position_3) = (float)x87_round(x87_round((double)Vector3_z(velocity_2) * x87_float(local->at_B4[2])) + (double)Vector3_z(position));
					Vector3_x(position_3) = (float)t11;
					Vector3_y(position_3) = (float)t12;
				}
				velocity_4 = next + 0x1Cu;
				Vector3NormalizeReturnLength(frame + 0x5Cu, velocity_4);
				length = vcBeamParticle_length(next);
				local->at_18 = frame + 0x5Cu;
				position_6 = next + 4u;
				local->length = length;
				direction = local->at_18;
				position = position_6;
				end_position_2 = next + 0x10u;
				t13 = x87_round(x87_round((double)Vector3_x(direction) * (double)local->length) + (double)Vector3_x(position));
				t14 = x87_round(x87_round((double)Vector3_y(direction) * (double)local->length) + (double)Vector3_y(position));
				Vector3_z(end_position_2) = (float)x87_round(x87_round((double)Vector3_z(direction) * (double)local->length) + (double)Vector3_z(position));
				Vector3_x(end_position_2) = (float)t13;
				Vector3_y(end_position_2) = (float)t14;
				if ((((uint8_t)vcBeamParticle_flags(next)) & 1u) != 0u)
				{
					position_y = Vector3_y(vcBeamParticle_position_VA(next));
					local->at_C0[0] = 0u;
					local->at_C0[1] = 0u;
					local->hit_layers = 0u;
					local->at_CC = 0u;
					local->at_D0.u = 0u;
					local->at_D4[0] = 0u;
					local->at_D4[1] = 0u;
					local->at_D4[2] = 0u;
					local->at_E0[0].u = 0u;
					local->at_E0[1].u = 0u;
					local->at_E0[2].u = 0u;
					local->at_4C[0].f = Vector3_x(position_6);
					position_z = Vector3_z(vcBeamParticle_position_VA(next));
					local->at_4C[1].f = position_y;
					length = vcBeamParticle_length(next);
					local->at_4C[2].f = position_z;
					local->at_80.f = length;
					position_2 = position_6;
					previous_position = frame + 0xA4u;
					f0 = x87_round((double)Vector3_x(position_2) - (double)Vector3_x(previous_position));
					f1 = x87_round((double)Vector3_y(position_2) - (double)Vector3_y(previous_position));
					f2 = x87_round((double)Vector3_z(position_2) - (double)Vector3_z(previous_position));
					stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
					if (stack > (double)vcBeamParticle_length(next))
					{
						f0 = x87_round(stack - (double)vcBeamParticle_length(next));
						local->at_84 = frame + 0x5Cu;
						stack_178 = float_to_bits((float)-f0);
						local->at_18 = frame + 0x4Cu;
						direction = local->at_84;
						start_point = local->at_18;
						start_point_2 = frame + 0x4Cu;
						t15 = x87_round(x87_round((double)Vector3_x(direction) * x87_float(stack_178)) + (double)Vector3_x(start_point));
						t16 = x87_round(x87_round((double)Vector3_y(direction) * x87_float(stack_178)) + (double)Vector3_y(start_point));
						Vector3_z(start_point_2) = (float)x87_round(x87_round((double)Vector3_z(direction) * x87_float(stack_178)) + (double)Vector3_z(start_point));
						Vector3_x(start_point_2) = (float)t15;
						Vector3_y(start_point_2) = (float)t16;
						local->at_80.f = stack;
					}
					from_y = local->at_4C[1].u;
					from_z = local->at_4C[2].u;
					local->at_EC = local->at_4C[0].u;
					direction_x = local->at_5C[0];
					local->from_y = from_y;
					direction_y = local->at_5C[1];
					local->direction_x = direction_x;
					reach = local->at_80.u;
					local->direction_y = direction_y;
					ignore_object = vcBeamParticleSystem_ignore_object(vc_beam_particle_system);
					local->reach = reach;
					local->from_z = from_z;
					direction_z = local->at_5C[2];
					local->at_C0[0] = ignore_object;
					local->direction_z = direction_z;
					local->hit_layers = vcBeamParticleSystem_hit_layers(vc_beam_particle_system);
					SceneHitTreeRaycast(frame + 0xECu, 0u, frame + 0xC0u, &hit, &ignored);
					if (hit != 0u && x87_float(local->at_D0.u) > 0.0001f)
					{
						velocity_y = Vector3_y(vcBeamParticle_velocity_VA(next));
						velocity_z = Vector3_z(vcBeamParticle_velocity_VA(next));
						local->at_98 = Vector3_x(velocity_4);
						local->velocity_y = velocity_y;
						local->velocity_z = velocity_z;
						VectorNormalize(frame + 0x98u, &ignored_2, &length_2);
						local->at_44 = (float)length_2;
						local->at_B4[1] = 0xBF800000u;
						back_direction = frame + 0x98u;
						back_direction_2 = frame + 0x98u;
						y = x87_round((double)Vector3_y(back_direction) * x87_float(local->at_B4[1]));
						t17 = x87_round((double)Vector3_z(back_direction) * x87_float(local->at_B4[1]));
						Vector3_x(back_direction_2) = (float)x87_round((double)Vector3_x(back_direction) * x87_float(local->at_B4[1]));
						Vector3_y(back_direction_2) = (float)y;
						Vector3_z(back_direction_2) = (float)t17;
						normal_y = local->at_D4[1];
						normal_z = local->at_D4[2];
						local->at_8C[0].u = local->at_D4[0];
						local->at_8C[1].u = normal_y;
						local->at_8C[2].u = normal_z;
						back_direction = frame + 0x98u;
						normal = frame + 0x8Cu;
						local->at_88.f = (float)x87_round(x87_round((double)Vector3_z(back_direction) * (double)Vector3_z(normal)) + x87_round(x87_round((double)Vector3_y(back_direction) * (double)Vector3_y(normal)) + x87_round((double)Vector3_x(back_direction) * (double)Vector3_x(normal))));
						flags_3 = (uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system);
						if ((flags_3 & 2u) != 0u)
						{
							if ((flags_3 & 0x40u) != 0u)
							{
								f0 = (double)local->at_44;
								ecx = 0u;
								local->at_124[0] = 0u;
								local->at_124[1] = 0u;
								local->hit_layers_2 = 0u;
								local->at_130[0] = 0u;
								local->at_130[1] = 0u;
								local->at_130[2] = 0u;
								local->at_130[3] = 0u;
								local->at_130[4] = 0u;
								local->at_130[5] = 0u;
								local->at_130[6] = 0u;
								local->at_130[7] = 0u;
								if (!(f0 > 0.0f))
									local->at_4C[3].u = 0x3D072B02u;
								else
									local->at_4C[3].f = (float)x87_round((double)local->at_44 * 0.033f);
								end_position_y = Vector3_y(vcBeamParticle_end_position_VA(next));
								local->at_150 = Vector3_x(vcBeamParticle_end_position_VA(next));
								end_position_z = Vector3_z(vcBeamParticle_end_position_VA(next));
								local->end_position_y = end_position_y;
								local->end_position_z = end_position_z;
								local->at_B4[0] = 0xBF800000u;
								direction = frame + 0x5Cu;
								back_direction_2 = frame + 0x15Cu;
								y = x87_round((double)Vector3_y(direction) * x87_float(local->at_B4[0]));
								t18 = x87_round((double)Vector3_z(direction) * x87_float(local->at_B4[0]));
								Vector3_x(back_direction_2) = (float)x87_round((double)Vector3_x(direction) * x87_float(local->at_B4[0]));
								Vector3_y(back_direction_2) = (float)y;
								Vector3_z(back_direction_2) = (float)t18;
								f0 = x87_round(x87_float(local->at_80.u) - x87_float(local->at_D0.u));
								hit_layers = vcBeamParticleSystem_hit_layers(vc_beam_particle_system);
								local->at_124[0] = vcBeamParticleSystem_ignore_object(vc_beam_particle_system);
								f0 = x87_round(f0 - x87_float(local->at_4C[3].u));
								local->hit_layers_2 = hit_layers;
								local->at_168 = (float)f0;
								SceneHitTreeRaycast(frame + 0x150u, ecx, frame + 0x124u, &hit, &ignored);
								if (hit == 0u)
									f0 = x87_round(x87_float(local->at_80.u) - x87_float(local->at_D0.u));
								else
									f0 = x87_float(local->at_130[1]);
								local->at_44 = (float)x87_round(f0 - x87_float(local->at_4C[3].u));
								if (x87_round(x87_float(local->at_4C[3].u) * 1.2f) <= (double)local->at_44)
								{
									stack_178 = float_to_bits((float)-(double)local->at_44);
									local->at_84 = frame + 0x5Cu;
									local->at_18 = next + 0x10u;
									direction = local->at_84;
									end_position = local->at_18;
									new_start = frame + 0x10Cu;
									t19 = x87_round(x87_round((double)Vector3_x(direction) * x87_float(stack_178)) + (double)Vector3_x(end_position));
									t20 = x87_round(x87_round((double)Vector3_y(direction) * x87_float(stack_178)) + (double)Vector3_y(end_position));
									Vector3_z(new_start) = (float)x87_round(x87_round((double)Vector3_z(direction) * x87_float(stack_178)) + (double)Vector3_z(end_position));
									Vector3_x(new_start) = (float)t19;
									Vector3_y(new_start) = (float)t20;
									vc_beam_particle = frame + 0x10Cu;
									vcBeamParticleSystemNewParticle(vc_beam_particle_system, velocity_4, vcBeamParticle_size_BITS(next), &vc_beam_particle, &ignored);
									if (vc_beam_particle != 0u)
									{
										length_3 = local->at_44;
										vcBeamParticle_flags(vc_beam_particle) &= ~4u;
										vcBeamParticle_life_left_ms(vc_beam_particle) = vcBeamParticle_life_left_ms(next);
										vcBeamParticle_length(vc_beam_particle) = length_3;
									}
								}
							}
							hit_x = local->at_E0[0].f;
							hit_y = local->at_E0[1].f;
							vcBeamParticle_length(next) = local->at_D0.f;
							Vector3_z(vcBeamParticle_end_position_VA(next)) = local->at_E0[2].f;
							t21 = ((uint8_t)vcBeamParticle_flags(next)) & 4u;
							Vector3_x(vcBeamParticle_end_position_VA(next)) = hit_x;
							Vector3_y(vcBeamParticle_end_position_VA(next)) = hit_y;
							if (t21 == 0u && x87_float(local->at_D0.u) < x87_float(local->at_4C[3].u))
								vcBeamParticle_life_left_ms(next) = 0;
						}
						hit_callback = vcBeamParticleSystem_hit_callback(vc_beam_particle_system);
						if (hit_callback != 0u)
						{
							life_left_ms_2 = x86_icall(hit_callback, 0x00138E4Du, 0x00138E4Fu, 6, handle_2, frame + 0xC0u, frame + 0xE0u, frame + 0x8Cu, local->at_88.u, vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system));
							if (life_left_ms_2 == 0u)
								vcBeamParticle_life_left_ms(next) = life_left_ms_2;
						}
					}
				}
				system_flags = vcBeamParticleSystem_flags(vc_beam_particle_system);
				if ((system_flags & 1u) != 0u)
				{
					if ((system_flags & 2u) != 0u)
						BoxAddPoint(system_flags, next + 4u, frame + 0x68u);
					BoxAddPoint(system_flags, next + 0x10u, frame + 0x68u);
				}
				vc_beam_particle_2 = next;
				next = vcBeamParticle_next(next);
			}
			else
			{
				vcBeamParticle_next(vc_beam_particle_2) = vcBeamParticle_next(next);
				vcBeamParticle_next(next) = vcBeamParticleSystem_free_particle(vc_beam_particle_system);
				live_count = vcBeamParticleSystem_live_count(vc_beam_particle_system);
				vcBeamParticleSystem_free_particle(vc_beam_particle_system) = next;
				next = vcBeamParticle_next(vc_beam_particle_2);
				vcBeamParticleSystem_live_count(vc_beam_particle_system) = live_count - 1u;
			}
		} while (next != 0u);
	}
	if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u) != 0u)
	{
		f0 = x87_round((double)vcBeamParticleSystem_size_spread(vc_beam_particle_system) + (double)vcBeamParticleSystem_size(vc_beam_particle_system));
		local->at_B4[0] = frame;
		local->at_0[0] = (float)f0;
		local->at_B4[1] = frame + 0x68u;
		local->at_0[1] = (float)f0;
		local->at_88.u = frame + 0x68u;
		local->at_0[2] = (float)f0;
		bounds_min = local->at_B4[1];
		size_margin = local->at_B4[0];
		bounds_min_2 = local->at_88.u;
		y = x87_round((double)Vector3_y(bounds_min) - (double)Vector3_y(size_margin));
		t22 = x87_round((double)Vector3_z(bounds_min) - (double)Vector3_z(size_margin));
		Vector3_x(bounds_min_2) = (float)x87_round((double)Vector3_x(bounds_min) - (double)Vector3_x(size_margin));
		Vector3_y(bounds_min_2) = (float)y;
		Vector3_z(bounds_min_2) = (float)t22;
		local->at_B4[0] = frame;
		local->at_B4[1] = frame + 0x74u;
		local->at_88.u = frame + 0x74u;
		bounds_max = local->at_B4[1];
		size_margin = local->at_B4[0];
		bounds_max_2 = local->at_88.u;
		y = x87_round((double)Vector3_y(bounds_max) + (double)Vector3_y(size_margin));
		t23 = x87_round((double)Vector3_z(bounds_max) + (double)Vector3_z(size_margin));
		Vector3_x(bounds_max_2) = (float)x87_round((double)Vector3_x(bounds_max) + (double)Vector3_x(size_margin));
		Vector3_y(bounds_max_2) = (float)y;
		Vector3_z(bounds_max_2) = (float)t23;
		position_5 = vc_beam_particle_system + 0x24u;
		BoundingBoxTransformToLocal(vc_beam_particle_system + 0x60u, frame + 0x68u, vc_beam_particle_system, position_5);
		SceneObjectInsertBoundsAndHitBounds(vc_beam_particle_system, vc_beam_particle_system, position_5, &ignored_2, &ignored_3);
	}
	system_position_y = vcSceneObject_position(vc_beam_particle_system)[1];
	position_3 = vc_beam_particle_system + 0x24u;
	Vector3_x(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = vcSceneObject_position(vc_beam_particle_system)[0];
	system_position_z = vcSceneObject_position(vc_beam_particle_system)[2];
	Vector3_y(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = system_position_y;
	Vector3_z(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = system_position_z;
	vcBeamParticleSystem_last_update(vc_beam_particle_system) = time_3;
	emit_duration_ms = vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system);
	if (emit_duration_ms == 0u || vcBeamParticleSystem_age_ms(vc_beam_particle_system) <= vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) + vcBeamParticleSystem_life_ms(vc_beam_particle_system) + emit_duration_ms)
	{
		if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 0x10u) == 0u || (uint32_t)vcBeamParticleSystem_live_count(vc_beam_particle_system) != 0u)
		{
			g_esp = g_esp + 0x16Cu;
			return 1u;
		}
		g_esp = g_esp + 0x16Cu;
		return 0u;
	}
	vcSceneObject_bounds_min(vc_beam_particle_system)[0] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_beam_particle_system)[1] = 3.4028235e+38f;
	vcSceneObject_bounds_min(vc_beam_particle_system)[2] = 3.4028235e+38f;
	vcSceneObject_bounds_max(vc_beam_particle_system)[0] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_beam_particle_system)[1] = -3.4028235e+38f;
	vcSceneObject_bounds_max(vc_beam_particle_system)[2] = -3.4028235e+38f;
	SceneObjectInsertBoundsAndHitBounds(vc_beam_particle_system, vc_beam_particle_system, position_3, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x16Cu;
	return 0u;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	float at_24;
} vcBeamParticleSystemQueueDraw_Locals;

/* The vcBeamParticleSystem's draw callback: when it has live beams and its box is in view, queues
   vcBeamParticleSystemDraw for it. */
uint32_t vcBeamParticleSystemQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	vcBeamParticleSystemQueueDraw_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t box_corner = 0, camera_2 = 0, draw_record = 0, draw_record_2 = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, layer = 0, object_record = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0, vc_instance = 0, view_direction = 0;
	uint32_t stack = 0, skip_cull_2 = 0;
	double depth = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
	local = (vcBeamParticleSystemQueueDraw_Locals *)XBOX_PTR(frame);
	skip_cull_2 = skip_cull;
	vc_instance = vcObjectCacheHandle;
	vc_beam_particle_system_handle = handle;
	edi = 0u;
	if (vc_beam_particle_system_handle != vc_instance)
	{
		if (vc_beam_particle_system_handle == edi || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_beam_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			vc_instance = vcClass_instances(vc_class);
			vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vc_instance);
			vcObjectCacheData = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	stack = 0x7Fu;
	if ((uint32_t)vcBeamParticleSystem_live_count(vc_beam_particle_system) == edi)
	{
		g_esp = g_esp + 0x78u;
		return vc_instance;
	}
	camera_2 = camera;
	PlaneSetTransformInverse(frame + 0x18u, camera_2 + 0x90u, vc_beam_particle_system, vc_beam_particle_system + 0x24u);
	if (skip_cull_2 == edi)
	{
		BoxClassifyAgainstPlanes(frame + 0x18u, vc_beam_particle_system + 0x60u, &vc_instance, &ignored_2);
		if (vc_instance == edi)
		{
			g_esp = g_esp + 0x78u;
			return vc_instance;
		}
		zero = vc_instance - 2u == 0u;
		stack = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(vc_beam_particle_system + 0x60u, frame + 0x18u, frame, frame + 0xCu, &ignored, &layer);
	draw_record = ArrayAppendSlot(layer, camera_2, 1u);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = vcBeamParticleSystemDraw_VA;
	DrawRecord_object(draw_record_2) = vc_beam_particle_system_handle;
	DrawRecord_part(draw_record_2) = edi;
	view_direction = frame + 0x18u;
	box_corner = frame;
	depth = x87_round((float)x87_round(x87_round((double)Vector3_z(view_direction) * (double)Vector3_z(box_corner)) + x87_round(x87_round((double)Vector3_y(view_direction) * (double)Vector3_y(box_corner)) + x87_round((double)Vector3_x(view_direction) * (double)Vector3_x(box_corner)))) - (double)local->at_24);
	Matrix4x4_xx(DrawRecord_transform_VA(draw_record_2)) = 1.0;
	Matrix4x4_xy(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	DrawRecord_depth(draw_record_2) = (float)depth;
	Matrix4x4_xz(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_xw(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_yx(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_yy(DrawRecord_transform_VA(draw_record_2)) = 1.0;
	Matrix4x4_yz(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_yw(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_zx(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_zy(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_zz(DrawRecord_transform_VA(draw_record_2)) = 1.0;
	Matrix4x4_zw(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_translation_x(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_translation_y(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_translation_z(DrawRecord_transform_VA(draw_record_2)) = 0.0f;
	Matrix4x4_translation_w(DrawRecord_transform_VA(draw_record_2)) = 1.0;
	object_record = vcBeamParticleSystem_object(vc_beam_particle_system);
	vcObjectCacheResolve(&object_record, &ignored_2);
	if (object_record == edi)
		DrawRecord_sort_order(draw_record_2) = 0x32;
	else
		DrawRecord_sort_order(draw_record_2) = MEM32(object_record + 0x40u);
	vc_instance = vcBeamParticleSystem_object(vc_beam_particle_system);
	DrawRecord_sort_handle(draw_record_2) = vc_instance;
	DrawRecord_clip_flags(draw_record_2) = stack;
	g_esp = g_esp + 0x78u;
	return vc_instance;
}

/* Computes the box a beam particle system's beams can reach, from its emitter box, cone, speeds, life
   and acceleration, and puts it in the scene. */
uint32_t vcBeamParticleSystemComputeBounds(uint32_t vc_object_cache_handle)
{
	uint32_t axis_offset = 0, emitter_max = 0, emitter_min = 0, emitter_size = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, longest_life_ms = 0, result = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0;
	uint32_t stack_74 = 0, stack_84 = 0, stack_88 = 0, stack_8C = 0;
	float stack_6C = 0, stack = 0, stack_78 = 0, stack_7C = 0, stack_80 = 0, stack_90 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_beam_particle_system_2 = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_beam_particle_system_2;
			vc_beam_particle_system = vc_beam_particle_system_2;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	result = vcBeamParticleSystem_particles(vc_beam_particle_system);
	stack_8C = vc_beam_particle_system + 0xF4u;
	if (result == 0u)
	{
		g_esp = g_esp + 0x68u;
		return result;
	}
	longest_life_ms = vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) + vcBeamParticleSystem_life_ms(vc_beam_particle_system);
	MEM32(frame + 0x34u) = longest_life_ms;
	f0 = (double)(int32_t)MEM32(frame + 0x34u);
	if ((int32_t)longest_life_ms < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(frame + 0x18u) = (float)x87_round(f0 * 0.001f);
	if (!((double)vcBeamParticleSystem_spread_angle(vc_beam_particle_system) < 1.8e+02))
		stack_6C = 1.8e+02;
	else
		stack_6C = vcBeamParticleSystem_spread_angle(vc_beam_particle_system);
	Matrix3x3MultiplyVectorTransposed(frame + 0x1Cu, vc_beam_particle_system, vc_beam_particle_system + 0xBCu, &ignored, &ignored_2);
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
	stack_78 = MEMF(frame + 0x44u);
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
		MEMF(frame + 0x5Cu) = (float)x87_round((double)vcBeamParticleSystem_speed(vc_beam_particle_system) + (double)vcBeamParticleSystem_speed_spread(vc_beam_particle_system));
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
				if (FLOAT_AT(frame + 0x10u) > stack_78)
					stack_78 = MEMF(frame + 0x10u);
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
				if (FLOAT_AT(frame + 4u) > stack_78)
					stack_78 = MEMF(frame + 4u);
				if (FLOAT_AT(frame + 8u) > x87_float(stack_74))
					stack_74 = MEM32(frame + 8u);
				if (!((double)vcBeamParticleSystem_speed_spread(vc_beam_particle_system) > 0.0f) || !(f3 > (double)vcBeamParticleSystem_speed(vc_beam_particle_system)))
					break;
				f3 = x87_round((double)vcBeamParticleSystem_speed(vc_beam_particle_system) - (double)vcBeamParticleSystem_speed_spread(vc_beam_particle_system));
			}
			f2 = x87_round(f2 + 9e+01);
		} while (f2 < 3.6e+02);
		f0 = x87_round(f0 + 45.0);
	} while (f0 <= 1.8e+02);
	f0 = x87_round((double)vcBeamParticleSystem_size_spread(vc_beam_particle_system) + (double)vcBeamParticleSystem_size(vc_beam_particle_system));
	stack_80 = (float)x87_round(stack_80 - f0);
	vcSceneObject_bounds_min(vc_beam_particle_system)[2] = stack_80;
	stack_7C = (float)x87_round(f0 + stack_7C);
	vcSceneObject_bounds_max(vc_beam_particle_system)[0] = stack_7C;
	stack_78 = (float)x87_round(f0 + stack_78);
	t3 = x87_round(x87_float(stack_84) - f0);
	vcSceneObject_bounds_max(vc_beam_particle_system)[1] = stack_78;
	stack_74 = float_to_bits((float)x87_round(f0 + x87_float(stack_74)));
	result = stack_74;
	vcSceneObject_bounds_max_BITS(vc_beam_particle_system)[2] = result;
	vcSceneObject_bounds_min(vc_beam_particle_system)[0] = (float)x87_round(x87_float(stack_88) - f0);
	vcSceneObject_bounds_min(vc_beam_particle_system)[1] = (float)t3;
	SceneObjectInsertBoundsAndHitBounds(vc_beam_particle_system, vc_beam_particle_system, vc_beam_particle_system + 0x24u, &result, &ignored_3);
	g_esp = g_esp + 0x68u;
	return result;
}

/* Sets the object a beam particle system draws its beams with (vcBeamParticleSystem.object), moving the
   references. */
void SceneObjectSetRefCountedObject(uint32_t handle, uint32_t object_handle)
{
	uint32_t object_handle_2 = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, vc_beam_particle_system_handle = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_beam_particle_system_handle >> 16)));
			vcObjectCacheData = vc_beam_particle_system;
			vc_beam_particle_system_2 = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system_2 = vcObjectCacheData;
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	vcObjectRelease(vcBeamParticleSystem_object(vc_beam_particle_system_2));
	vcBeamParticleSystem_object(vc_beam_particle_system_2) = object_handle_2;
}

/* Gives a beam particle system room for a number of beams (particle_capacity, a new array only when it
   changes), with every one free and its age at 0. */
void vcBeamParticleSystemSetCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, old_particles = 0, particles = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, vc_beam_particle_system_handle = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system_2 = 0u;
		else
		{
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			edx = vcClassByType(vc_beam_particle_system_handle >> 16);
			vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
			vcObjectCacheData = vc_beam_particle_system;
			vc_beam_particle_system_2 = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system_2 = vcObjectCacheData;
	count_2 = count;
	if ((uint32_t)vcBeamParticleSystem_particle_capacity(vc_beam_particle_system_2) != count_2)
	{
		old_particles = vcBeamParticleSystem_particles(vc_beam_particle_system_2);
		g_edx = old_particles;
		x86_call(crt_free, 0x001397E3u, 1, old_particles);
		old_particles = g_edx;
		g_edx = old_particles;
		x86_call(crt_calloc, 0x001397EEu, 2, count_2 + 1u, 0x4Cu);
		particles = g_eax;
		vcBeamParticleSystem_particle_capacity(vc_beam_particle_system_2) = count_2;
		vcBeamParticleSystem_particles(vc_beam_particle_system_2) = particles;
		vcBeamParticleSystemBuildFreeList(vc_beam_particle_system_2);
		vcBeamParticleSystem_age_ms(vc_beam_particle_system_2) = 0u;
		return;
	}
	if (vcBeamParticleSystem_particles(vc_beam_particle_system_2) == 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013980Cu, 2, count_2 + 1u, 0x4Cu);
		particles = g_eax;
		vcBeamParticleSystem_particles(vc_beam_particle_system_2) = particles;
	}
	vcBeamParticleSystemBuildFreeList(vc_beam_particle_system_2);
	vcBeamParticleSystem_age_ms(vc_beam_particle_system_2) = 0u;
}

/* Starts a beam particle system emitting again, counting and spawning from now: computes its bounds
   unless it keeps a fixed box and puts it in the update queue. */
void SceneObjectDeactivate(uint32_t handle)
{
	uint32_t flags = 0, game_time = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0, vc_object_cache_handle = 0;
	uint8_t t1 = 0;
	float position_y = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_beam_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	game_time = vcGameTime;
	flags = vcBeamParticleSystem_flags(vc_beam_particle_system) & ~0x20u;
	vcBeamParticleSystem_flags(vc_beam_particle_system) = flags;
	if ((flags & 8u) == 0u)
	{
		vcBeamParticleSystem_age_ms(vc_beam_particle_system) = 0u;
		vcBeamParticleSystem_last_update(vc_beam_particle_system) = game_time;
		vcBeamParticleSystem_last_spawn(vc_beam_particle_system) = game_time;
	}
	else
	{
		vcBeamParticleSystem_flags(vc_beam_particle_system) = flags | 0x1000u;
		if (vcBeamParticleSystem_age_ms(vc_beam_particle_system) == 0u)
		{
			vcBeamParticleSystem_last_update(vc_beam_particle_system) = game_time;
			vcBeamParticleSystem_last_spawn(vc_beam_particle_system) = game_time;
			position_y = vcSceneObject_position(vc_beam_particle_system)[1];
			Vector3_x(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = vcSceneObject_position(vc_beam_particle_system)[0];
			Vector3_z(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = vcSceneObject_position(vc_beam_particle_system)[2];
			t1 = ((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u;
			Vector3_y(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = position_y;
			if (t1 == 0u)
			{
				vc_object_cache_handle = vc_beam_particle_system_handle;
				vcBeamParticleSystemComputeBounds(vc_object_cache_handle);
			}
			vcObjectReleaseLater(vc_beam_particle_system_handle, 0u);
			return;
		}
	}
	position_y = vcSceneObject_position(vc_beam_particle_system)[1];
	Vector3_x(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = vcSceneObject_position(vc_beam_particle_system)[0];
	Vector3_z(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = vcSceneObject_position(vc_beam_particle_system)[2];
	t1 = ((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u;
	Vector3_y(vcBeamParticleSystem_last_position_VA(vc_beam_particle_system)) = position_y;
	if (t1 == 0u)
	{
		vc_object_cache_handle = vc_beam_particle_system_handle;
		vcBeamParticleSystemComputeBounds(vc_object_cache_handle);
	}
	vcObjectReleaseLater(vc_beam_particle_system_handle, 0u);
}

/* Stops a beam particle system from making new beams; those flying finish. */
void vcBeamParticleSystemStop(uint32_t handle)
{
	uint32_t vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle == vcObjectCacheHandle)
	{
		vc_beam_particle_system = vcObjectCacheData;
		vcBeamParticleSystem_flags(vc_beam_particle_system) |= 0x20u;
		return;
	}
	if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xECu) = MEM32(0xECu) | 0x20u;
		return;
	}
	vcObjectCacheHandle = vc_beam_particle_system_handle;
	vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_beam_particle_system_handle >> 16)));
	vcObjectCacheData = vc_beam_particle_system;
	vcBeamParticleSystem_flags(vc_beam_particle_system) |= 0x20u;
}

/* Restarts a beam particle system: frees every beam (vcBeamParticleSystemSetCount with the same
   capacity) and starts it (SceneObjectDeactivate). The weapons' set-up calls it. */
void SceneObjectRebuildBounds(uint32_t edx, uint32_t handle)
{
	uint32_t vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_beam_particle_system_handle >> 16);
			edx = (vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			vc_beam_particle_system = MEM32(edx + vcClass_instances(vc_class));
			vcObjectCacheData = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	vcBeamParticleSystemSetCount(edx, vc_beam_particle_system_handle, vcBeamParticleSystem_particle_capacity(vc_beam_particle_system));
	SceneObjectDeactivate(vc_beam_particle_system_handle);
}

/* Gives a beam particle system the function it calls where one of its beams hits the scene and the word
   handed to it (the weapon); a beam whose call answers 0 ends. */
void vcBeamParticleSystemSetHitCallback(uint32_t handle, uint32_t hit_callback, uint32_t callback_data)
{
	uint32_t vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle == vcObjectCacheHandle)
	{
		vc_beam_particle_system = vcObjectCacheData;
		vcBeamParticleSystem_hit_callback(vc_beam_particle_system) = hit_callback;
		vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system) = callback_data;
		return;
	}
	if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
		vc_beam_particle_system = 0u;
	else
	{
		vcObjectCacheHandle = vc_beam_particle_system_handle;
		vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_beam_particle_system_handle >> 16)));
		vcObjectCacheData = vc_beam_particle_system;
	}
	vcBeamParticleSystem_hit_callback(vc_beam_particle_system) = hit_callback;
	vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system) = callback_data;
}

/* Fires one beam of a beam particle system from outside, at a position with a velocity
   (vcBeamParticleSystemNewParticle), and puts the system in the update queue. */
uint32_t vcBeamParticleSystemEmitParticle(uint32_t handle, uint32_t position, uint32_t velocity, uint32_t scale)
{
	uint32_t ignored = 0, particle = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0;
	uint32_t position_2 = 0;

	position_2 = position;
	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_beam_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	particle = position_2;
	vcBeamParticleSystemNewParticle(vc_beam_particle_system, velocity, scale, &particle, &ignored);
	vcObjectReleaseLater(vc_beam_particle_system_handle, 0u);
	return vc_beam_particle_system;
}

/* The vcBeamParticleSystem class copy: fills the new system from the given one (0x68 words), takes a
   reference on its object, clears its particles and counters and makes room for the same number
   (vcBeamParticleSystemSetCount), then copies the scene object part. */
uint32_t vcBeamParticleSystem_Copy(uint32_t handle, uint32_t source)
{
	uint32_t particle_capacity = 0, vc_beam_particle_system = 0, vc_beam_particle_system_3 = 0, vc_beam_particle_system_handle = 0, vc_class = 0;

	vc_beam_particle_system_handle = handle;
	if (vc_beam_particle_system_handle != vcObjectCacheHandle)
	{
		if (vc_beam_particle_system_handle == 0u || (vc_beam_particle_system_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vc_class = vcClassByType(vc_beam_particle_system_handle >> 16);
			vcObjectCacheHandle = vc_beam_particle_system_handle;
			vc_beam_particle_system = MEM32((vc_beam_particle_system_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	x86_rep_movs32(vc_beam_particle_system, source, 0x68u);
	vcObjectAddRef(vcBeamParticleSystem_object(vc_beam_particle_system));
	vc_beam_particle_system_3 = source;
	vcBeamParticleSystem_hit_callback(vc_beam_particle_system) = 0u;
	vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system) = 0u;
	vcBeamParticleSystem_free_particle(vc_beam_particle_system) = 0u;
	vcBeamParticleSystem_particles(vc_beam_particle_system) = 0u;
	vcBeamParticleSystem_particle_capacity(vc_beam_particle_system) = 0;
	vcBeamParticleSystem_live_count(vc_beam_particle_system) = 0;
	vcBeamParticleSystem_age_ms(vc_beam_particle_system) = 0u;
	particle_capacity = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system_3);
	vcBeamParticleSystemSetCount(particle_capacity, vc_beam_particle_system_handle, particle_capacity);
	vcSceneObjectCopy(vc_beam_particle_system_handle, vc_beam_particle_system_3);
	return vc_beam_particle_system;
}

typedef volatile struct
{
	uint32_t handle;    /* the handle of a vcBeamParticleSystem */
	uint32_t file;
	uint32_t version;
	uint32_t at_C[4];
} vcBeamParticleSystem_Load_Locals;

/* The vcBeamParticleSystem class load: reads its settings (a triple at +0xBC, the object it draws its
   beams with at +0xC8 through vcObjectLoad, the particle count, then words and triples from +0xEC to
   +0x164 and +0x11C), and makes room for that many particles (vcBeamParticleSystemSetCount). Hands back
   1. */
uint32_t vcBeamParticleSystem_Load(uint32_t handle, uint32_t file, uint32_t version, uint32_t object, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcBeamParticleSystem_Load_Locals *local = NULL;
	uint32_t edx = 0, emission = 0, emitter_size = 0, file_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, object_2 = 0, vc_beam_particle_system = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (vcBeamParticleSystem_Load_Locals *)XBOX_PTR(frame);
	local->handle = handle;
	local->file = file;
	local->version = version;
	local->at_C[0] = object;
	local->at_C[1] = arg4;
	local->at_C[2] = arg5;
	local->at_C[3] = arg6;
	vc_beam_particle_system = local->at_C[0];
	file_2 = local->file;
	emitter_size = vc_beam_particle_system + 0xF4u;
	emission = vc_beam_particle_system + 0x108u;
	FileReadTriples(file_2, vc_beam_particle_system + 0xBCu, 1u, &ignored, &ignored_2);
	object_2 = vcObjectLoad(file_2);
	vcBeamParticleSystem_object(vc_beam_particle_system) = object_2;
	vcFileReadU32(file_2, frame + 0xCu);
	vcFileReadU32(file_2, vc_beam_particle_system + 0xECu);
	vcFileReadU32(file_2, vc_beam_particle_system + 0xF0u);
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
	vcFileReadU32(file_2, emission + 0x58u);
	vcFileReadU32(file_2, emission + 0x5Cu);
	vcFileReadU32(file_2, emission + 0x14u);
	edx = g_edx;
	vcBeamParticleSystemSetCount(edx, local->handle, local->at_C[0]);
	g_esp = g_esp + 0x1Cu;
	return 1u;
}

/* The vcBeamParticleSystem class reload: skips the 12 bytes of its own settings, reloads the object it
   draws with (+0xC8) and sizes its particle array again. Hands back 1. */
uint32_t vcBeamParticleSystem_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t file_2 = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	file_2 = file;
	vcFileSkip(file_2, 0xCu);
	vc_beam_particle_system = object;
	vcObjectReload(file_2, vcBeamParticleSystem_object(vc_beam_particle_system));
	vc_beam_particle_system_handle = handle_2;
	vcBeamParticleSystemSetCount(vc_beam_particle_system_handle, vc_beam_particle_system_handle, vcBeamParticleSystem_particle_capacity(vc_beam_particle_system));
	return 1u;
}

/* The vcBeamParticleSystem's moved callback: computes its bounds again
   (vcBeamParticleSystemComputeBounds) unless it keeps a fixed box. */
uint32_t vcBeamParticleSystemMoved(uint32_t handle)
{
	uint32_t result = 0, vc_beam_particle_system = 0, vc_class = 0;

	result = handle;
	if (result == vcObjectCacheHandle)
	{
		vc_beam_particle_system = vcObjectCacheData;
		if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u) != 0u)
			return result;
		return vcBeamParticleSystemComputeBounds(result);
	}
	if (result == 0u || (result & ~0xFFFFFFu) != 0u)
	{
		vc_beam_particle_system = 0u;
		if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u) != 0u)
			return result;
		return vcBeamParticleSystemComputeBounds(result);
	}
	vc_class = vcClassByType(result >> 16);
	vcObjectCacheHandle = result;
	vc_beam_particle_system = MEM32((result & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_beam_particle_system;
	if ((((uint8_t)vcBeamParticleSystem_flags(vc_beam_particle_system)) & 1u) != 0u)
		return result;
	return vcBeamParticleSystemComputeBounds(result);
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[32];
	uint32_t at_24[2];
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
} vcBeamParticleSystem_Register_Locals;

/* Registers the vcBeamParticleSystem class (type 0x1E, file tag bps, room for 0x80 systems) with its
   callbacks, and its object type for the scene. */
void vcBeamParticleSystem_Register(uint32_t edx)
{
	vcBeamParticleSystem_Register_Locals *local = NULL;
	uint32_t class_name = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (vcBeamParticleSystem_Register_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame, 0u, 0x17u);
	local->at_30[0] = 4u;
	local->at_30[3] = vcParticleSystem_Collect_VA;
	local->at_4C[2] = vcBeamParticleSystem_GetSize_VA;
	local->at_30[1] = vcBeamParticleSystem_Create_VA;
	local->at_4C[0] = vcBeamParticleSystem_Copy_VA;
	local->at_30[2] = vcBeamParticleSystem_Destroy_VA;
	local->at_30[4] = vcBeamParticleSystem_Load_VA;
	local->at_30[5] = vcBeamParticleSystem_Reload_VA;
	local->at_4C[1] = vcBeamParticleSystem_InUse_VA;
	local->at_0 = 0x1Eu;
	class_name = frame + 4u;
	x86_rep_movs32(class_name, VcBeamParticleSystemText_VA, 5u);
	MEM8(class_name + 0x14u) = MEM8(VcBeamParticleSystemText_VA + 0x14u);
	local->at_24[0] = 0x737062u;
	local->at_24[1] = 0u;
	vcRegisterClass(frame, 0x80u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	local->at_7C = ObjectCacheGetData_VA;
	local->at_60[1] = vcBeamParticleSystemQueueDraw_VA;
	local->at_60[0] = vcBeamParticleSystemMoved_VA;
	local->at_6C = 0u;
	vcSceneObjectRegisterType(0x1Eu, frame + 0x5Cu);
	g_esp = g_esp + 0x84u;
}

void vcBeamParticleSystem_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_Create(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystem_Destroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_Destroy(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystem_GetSize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_GetSize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemBuildFreeList_entry(void)
{
	vcBeamParticleSystemBuildFreeList(g_esi);
	g_esp += 4u;
}

void vcBeamParticleSystemAimBeams_entry(void)
{
	g_eax = vcBeamParticleSystemAimBeams(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void vcBeamParticleSystem_InUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_InUse(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemQueueDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystemQueueDraw(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemComputeBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystemComputeBounds(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectSetRefCountedObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectSetRefCountedObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemSetCount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcBeamParticleSystemSetCount(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectDeactivate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectDeactivate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemStop_entry(void)
{
	vcBeamParticleSystemStop(ARG32(0));
	g_esp += 4u;
}

void SceneObjectRebuildBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectRebuildBounds(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemSetHitCallback_entry(void)
{
	vcBeamParticleSystemSetHitCallback(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void vcBeamParticleSystemEmitParticle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystemEmitParticle(ARG32(0), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystem_Copy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_Copy(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystem_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_Load(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystem_Reload_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystem_Reload(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystemMoved_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = vcBeamParticleSystemMoved(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void vcBeamParticleSystem_Register_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	vcBeamParticleSystem_Register(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
