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
	uint32_t eax = 0, esi = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00137B2Eu, 2, 1u, 0x1A0u);
	eax = g_eax;
	esi = eax;
	MEM32(esi + 0xC8u) = 0u;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xC0u) = 0xC11CCCCDu;
	MEM32(esi + 0xC4u) = 0u;
	vcSceneObjectInit(handle_2, esi, 0x12u);
	MEM32(esi + 0x16Cu) = 0u;
	MEM32(esi + 0x11Cu) = 0u;
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x160u) = 0x3D4CCCCDu;
	MEM32(esi + 0x164u) = 0x3F800000u;
	MEM32(esi + 0x170u) = 0x32u;
	return esi;
}

/* The vcBeamParticleSystem class destroy: lets go of the object it draws with (+0xC8), frees its
   particle array (+0x178), takes it out of the scene and frees it. */
uint32_t vcBeamParticleSystem_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, vc_beam_particle_system = 0;
	uint32_t handle_2 = 0;

	handle_2 = handle;
	vc_beam_particle_system = object;
	vcObjectRelease(vcBeamParticleSystem_object(vc_beam_particle_system));
	g_edx = edx;
	x86_call(crt_free, 0x00137BCDu, 1, vcBeamParticleSystem_particles(vc_beam_particle_system));
	edx_2 = handle_2;
	vcSceneObjectRemove(edx_2, vc_beam_particle_system);
	g_edx = edx_2;
	x86_call(crt_free, 0x00137BDEu, 1, vc_beam_particle_system);
	eax = g_eax;
	return eax;
}

/* The vcBeamParticleSystem size in bytes: 0x1EC and 0x4C for each of its particles (the room it has,
   +0x170), plus its object size when asked with the children. */
uint32_t vcBeamParticleSystem_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, esi = 0, vc_beam_particle_system = 0, with_children_2 = 0;

	vc_beam_particle_system = object;
	with_children_2 = with_children;
	esi = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system) * 0x4Cu + 0x1ECu;
	if (with_children_2 == 0u)
		return esi;
	eax = vcObjectGetSize(vcBeamParticleSystem_object(vc_beam_particle_system), with_children_2);
	eax += esi;
	return eax;
}

/* Links a beam particle system's particles into its free list, keeping the first as the head of the live
   ones, with none alive. */
void vcBeamParticleSystemBuildFreeList(uint32_t esi)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0;

	eax = vcBeamParticleSystem_particles(esi);
	edi = 0u;
	vcBeamParticle_next(eax) = 0u;
	vcBeamParticle_life_left_ms(eax) = -1;
	ecx = vcBeamParticleSystem_particle_capacity(esi) * 0x4Cu + vcBeamParticleSystem_particles(esi);
	eax += 0x4Cu;
	vcBeamParticleSystem_free_particle(esi) = eax;
	if (eax != ecx)
	{
		do
		{
			edx = eax + 0x4Cu;
			MEM32(eax + 0x48u) = edx;
			MEM32(eax + 0x30u) = edi;
			eax = edx;
		} while (eax != ecx);
	}
	MEM32(eax + 0x48u) = edi;
	vcBeamParticleSystem_live_count(esi) = edi;
}

typedef volatile struct
{
	uint8_t gap_0[12];
	float at_C[2];
	uint32_t at_14[3];
	union { uint32_t u; float f; } at_20[2];
	uint32_t at_28;
	uint32_t position;    /* into vcBeamParticle, at 0x4 */
} vcBeamParticleSystemAimBeams_Locals;

/* Moves the start of each active beam of the system (the list at +0x178) to a point and, when it is
   given a direction, turns each beam's end 5 percent of the way toward it for the same length: the
   cannon weapons call it every frame. */
uint32_t vcBeamParticleSystemAimBeams(uint32_t system, uint32_t position, uint32_t direction)
{
	vcBeamParticleSystemAimBeams_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, end_position = 0, end_position_2 = 0, frame = 0, position_2 = 0, position_3 = 0, vc_beam_particle = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, velocity = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (vcBeamParticleSystemAimBeams_Locals *)XBOX_PTR(frame);
	eax = system;
	vc_beam_particle = vcBeamParticleSystem_particles(eax);
	if (vc_beam_particle == 0u)
	{
		g_esp = g_esp + 0x34u;
		return eax;
	}
	do
	{
		if ((MEM8(vcBeamParticle_flags_VA(vc_beam_particle)) & 4u) != 0u)
		{
			vector3 = position;
			position_2 = vc_beam_particle + 4u;
			MEMF(position_2) = Vector3_x(vector3);
			vcBeamParticle_position(vc_beam_particle)[1] = Vector3_y(vector3);
			vcBeamParticle_position(vc_beam_particle)[2] = Vector3_z(vector3);
			eax = direction;
			if (eax != 0u)
			{
				end_position_2 = vc_beam_particle + 0x10u;
				local->position = position_2;
				local->at_28 = end_position_2;
				ebx = local->at_28;
				position_3 = local->position;
				eax = frame;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(position_3 + 4u));
				t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(position_3 + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(position_3));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				ebx = frame;
				f0 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t2 = x87_round(FLOAT_AT(ebx + 4u) * f1);
					t3 = x87_round(f3 * FLOAT_AT(ebx));
					MEMF(ebx + 8u) = (float)x87_round(FLOAT_AT(ebx + 8u) * f3);
					MEMF(ebx + 4u) = (float)t2;
					MEMF(ebx) = (float)t3;
					local->at_20[1].f = (float)f0;
				}
				else
					local->at_20[1].f = (float)f0;
				local->at_14[1] = local->at_20[1].u;
				velocity = vc_beam_particle + 0x1Cu;
				f0 = x87_round(x87_round(FLOAT_AT(velocity + 8u) * FLOAT_AT(velocity + 8u)) + x87_round(x87_round(FLOAT_AT(velocity + 4u) * FLOAT_AT(velocity + 4u)) + x87_round(FLOAT_AT(velocity) * FLOAT_AT(velocity))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t4 = x87_round(FLOAT_AT(velocity + 4u) * f1);
					t5 = x87_round(f3 * FLOAT_AT(velocity));
					MEMF(velocity + 8u) = (float)x87_round(FLOAT_AT(velocity + 8u) * f3);
					MEMF(velocity + 4u) = (float)t4;
					MEMF(velocity) = (float)t5;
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
				ebx = frame;
				vector3_3 = direction;
				vector3 = direction;
				t8 = x87_round(x87_round(x87_round((double)Vector3_y(vector3_3) - FLOAT_AT(ebx + 4u)) * x87_float(local->at_14[2])) + FLOAT_AT(ebx + 4u));
				t9 = x87_round(x87_round(x87_round((double)Vector3_z(vector3_3) - FLOAT_AT(ebx + 8u)) * x87_float(local->at_14[2])) + FLOAT_AT(ebx + 8u));
				Vector3_x(vector3) = (float)x87_round(x87_round(x87_round((double)Vector3_x(vector3_3) - FLOAT_AT(ebx)) * x87_float(local->at_14[2])) + FLOAT_AT(ebx));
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
				local->at_28 = position_2;
				vector3_2 = direction;
				ecx = local->at_28;
				end_position = end_position_2;
				t12 = x87_round(x87_round((double)Vector3_x(vector3_2) * x87_float(local->at_14[1])) + FLOAT_AT(ecx));
				t13 = x87_round(x87_round((double)Vector3_y(vector3_2) * x87_float(local->at_14[1])) + FLOAT_AT(ecx + 4u));
				MEMF(end_position + 8u) = (float)x87_round(x87_round((double)Vector3_z(vector3_2) * x87_float(local->at_14[1])) + FLOAT_AT(ecx + 8u));
				MEMF(end_position) = (float)t12;
				MEMF(end_position + 4u) = (float)t13;
				vector3_2 = direction;
				eax = vc_beam_particle + 0x1Cu;
				f1 = x87_round((double)Vector3_y(vector3_2) * x87_float(local->at_14[0]));
				t14 = x87_round((double)Vector3_z(vector3_2) * x87_float(local->at_14[0]));
				MEMF(eax) = (float)x87_round((double)Vector3_x(vector3_2) * x87_float(local->at_14[0]));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t14;
			}
		}
		vc_beam_particle = vcBeamParticle_next(vc_beam_particle);
	} while (vc_beam_particle != 0u);
	g_esp = g_esp + 0x34u;
	return eax;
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
	uint32_t at_4C;
	union { uint32_t u; float f; } at_50[3];
	uint32_t at_5C[3];
	uint32_t at_68[3];
	uint32_t at_74[3];
	union { uint32_t u; float f; } at_80;
	uint32_t at_84;
	union { uint32_t u; float f; } at_88;
	union { uint32_t u; float f; } at_8C[3];
	uint32_t at_98;
	float at_9C[2];
	float at_A4[3];
	union { uint32_t u; float f; } at_B0;
	uint32_t at_B4[3];
	uint32_t at_C0[2];
	uint32_t hit_layers;
	uint32_t at_CC;
	union { uint32_t u; float f; } at_D0;
	uint32_t at_D4[3];
	union { uint32_t u; float f; } at_E0[3];
	uint32_t at_EC[7];
	float length;
	uint8_t gap_10C[24];
	uint32_t at_124[2];
	uint32_t hit_layers_2;
	uint32_t at_130[8];
	float at_150[3];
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
	uint32_t age_ms = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, emit_duration_ms = 0, emit_duration_ms_2 = 0, end_position = 0, esi = 0, flags = 0, flags_2 = 0, frame = 0, hit_callback = 0, hit_layers = 0, i = 0, ignore_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_position = 0, life_left_ms = 0, life_left_ms_2 = 0, live_count = 0, next = 0, position = 0, position_2 = 0, position_3 = 0, position_4 = 0, position_5 = 0, position_6 = 0, time_2 = 0, vc_beam_particle = 0, vc_beam_particle_2 = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, velocity = 0, velocity_2 = 0, velocity_3 = 0, velocity_4 = 0, velocity_5 = 0;
	uint32_t saved_ecx = 0, stack_178 = 0, time_3 = 0, handle_2 = 0;
	float stack = 0;
	uint8_t t1 = 0, t21 = 0;
	float end_position_2 = 0, end_position_3 = 0, end_position_4 = 0, last_position_2 = 0, last_position_3 = 0, length = 0, length_3 = 0, position_10 = 0, position_9 = 0, velocity_7 = 0, velocity_8 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, length_2 = 0, random_spread = 0, random_unit = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t22 = 0, t23 = 0;

	g_esp = g_esp - 0x16Cu;
	frame = g_esp;
	local = (vcBeamParticleSystem_InUse_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	time_3 = time;
	vc_beam_particle_system = object;
	t1 = MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 4u;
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
	ebx = local->at_40.u;
	last_position = vc_beam_particle_system + 0x18Cu;
	eax = local->at_48.u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(last_position + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(last_position + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(last_position));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round(FLOAT_AT(vc_beam_particle_system + 0x130u) * 30.30303f);
	local->at_40.u = frame + 0x1Cu;
	local->at_48.f = (float)f0;
	ebx = local->at_40.u;
	eax = frame + 0x1Cu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_48.u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_48.u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_48.u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	local->at_48.u = 0x3D072B02u;
	local->at_40.u = vc_beam_particle_system + 0xBCu;
	ebx = local->at_40.u;
	eax = frame + 0x34u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_48.u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_48.u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_48.u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	flags = vcBeamParticleSystem_flags(vc_beam_particle_system);
	if ((flags & 0x30u) == 0u)
	{
		if ((flags & 8u) == 0u)
		{
			time_2 = time;
			edx = time_2 - vcBeamParticleSystem_last_spawn(vc_beam_particle_system);
			local->at_88.u = edx;
			f0 = (double)(int32_t)local->at_88.u;
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			esi = x87_ftol(x87_round(x87_round(f0 * 0.001f) * (double)vcBeamParticleSystem_rate(vc_beam_particle_system)));
			if ((int32_t)esi > 0)
				vcBeamParticleSystem_last_spawn(vc_beam_particle_system) = time_2;
			emit_duration_ms_2 = vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system);
			if (emit_duration_ms_2 != 0u && emit_duration_ms_2 < vcBeamParticleSystem_age_ms(vc_beam_particle_system))
				esi = 0u;
		}
		else if (((flags >> 8) & 0x10u) == 0u)
			esi = local->at_88.u;
		else
		{
			esi = x87_ftol((double)vcBeamParticleSystem_rate(vc_beam_particle_system));
			vcBeamParticleSystem_flags(vc_beam_particle_system) = flags & ~0x1000u;
		}
		i = 0u;
		if ((int32_t)esi > 0)
		{
			local->at_48.u = vc_beam_particle_system + 0x24u;
			local->at_B0.u = frame + 0x8Cu;
			local->at_50[2].u = frame + 0x4Cu;
			local->at_B4[2] = frame + 0xCu;
			local->at_84 = frame + 0x28u;
			ecx = frame + 0x28u;
			saved_ecx = ecx;
			stack_178 = frame + 0x1Cu;
			local->at_18 = frame + 0x98u;
			do
			{
				random_spread = vcRandomSpread();
				local->at_8C[0].f = (float)x87_round(x87_round(random_spread * (double)vcBeamParticleSystem_emitter_size(vc_beam_particle_system)[0]) * 0.5);
				random_spread = vcRandomSpread();
				local->at_8C[1].f = (float)x87_round(x87_round(random_spread * (double)vcBeamParticleSystem_emitter_size(vc_beam_particle_system)[1]) * 0.5);
				random_spread = vcRandomSpread();
				local->at_8C[2].f = (float)x87_round(x87_round(random_spread * (double)vcBeamParticleSystem_emitter_size(vc_beam_particle_system)[2]) * 0.5);
				eax = local->at_50[2].u;
				vc_beam_particle_system_2 = local->at_80.u;
				ecx = local->at_B0.u;
				edx = local->at_48.u;
				f1 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[3] * FLOAT_AT(ecx)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[4] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[5] * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t5 = x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[6] * FLOAT_AT(ecx)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[7] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[8] * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[0] * FLOAT_AT(ecx)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[1] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[2] * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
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
				eax = local->at_84;
				vc_beam_particle_system_2 = local->at_80.u;
				ecx = local->at_B4[2];
				f1 = x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[5] * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[4] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[3] * FLOAT_AT(ecx))));
				t6 = x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[8] * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[7] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[6] * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[2] * FLOAT_AT(ecx + 8u)) + x87_round(x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[1] * FLOAT_AT(ecx + 4u)) + x87_round((double)vcSceneObject_rotation(vc_beam_particle_system_2)[0] * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				ebx = stack_178;
				ecx = saved_ecx;
				eax = local->at_18;
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t7 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				random_spread = vcRandomSpread();
				eax = frame + 0x4Cu;
				ecx = float_to_bits((float)x87_round(x87_round(random_spread * (double)vcBeamParticleSystem_size_spread(vc_beam_particle_system)) + (double)vcBeamParticleSystem_size(vc_beam_particle_system)));
				vcBeamParticleSystemNewParticle(vc_beam_particle_system, frame + 0x98u, ecx, &eax, &ecx);
				if (eax == 0u)
					break;
				i++;
			} while ((int32_t)i < (int32_t)esi);
		}
	}
	vc_beam_particle_2 = vcBeamParticleSystem_particles(vc_beam_particle_system);
	next = vcBeamParticle_next(vc_beam_particle_2);
	if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u) != 0u)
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
			if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 0x20u) != 0u)
				vcBeamParticle_flags(next) &= ~4u;
			if ((MEM8(vcBeamParticle_flags_VA(next)) & 4u) != 0u)
			{
				velocity = next + 0x1Cu;
				local->at_40.u = 0u;
				velocity_2 = velocity;
				local->at_48.f = (float)x87_round(sqrt(x87_round(x87_round(FLOAT_AT(velocity_2 + 8u) * FLOAT_AT(velocity_2 + 8u)) + x87_round(x87_round(FLOAT_AT(velocity_2 + 4u) * FLOAT_AT(velocity_2 + 4u)) + x87_round(FLOAT_AT(velocity_2) * FLOAT_AT(velocity_2))))));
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
					eax = next + 4u;
					f0 = x87_round(x87_float(local->at_40.u) - x87_float(local->at_B0.u));
					local->at_84 = frame + 0x118u;
					stack_178 = float_to_bits((float)f0);
					local->at_18 = eax;
					ebx = local->at_84;
					ecx = local->at_18;
					t8 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
					t9 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178)) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t8;
					MEMF(eax + 4u) = (float)t9;
				}
				vcBeamParticle_length(next) = (float)x87_round(x87_round(x87_float(local->at_B0.u) - x87_float(local->at_40.u)) + (double)vcBeamParticle_length(next));
			}
			life_left_ms = vcBeamParticle_life_left_ms(next) - 0x21u;
			vcBeamParticle_life_left_ms(next) = life_left_ms;
			if ((int32_t)life_left_ms > 0)
			{
				position_4 = next + 4u;
				local->at_A4[0] = vcBeamParticle_position(next)[0];
				local->at_A4[1] = vcBeamParticle_position(next)[1];
				local->at_A4[2] = vcBeamParticle_position(next)[2];
				if ((MEM8(vcBeamParticle_flags_VA(next)) & 4u) == 0u)
				{
					velocity_5 = next + 0x1Cu;
					local->at_18 = velocity_5;
					ebx = local->at_18;
					ecx = frame + 0x34u;
					velocity_3 = velocity_5;
					f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
					t10 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
					MEMF(velocity_3) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
					MEMF(velocity_3 + 4u) = (float)f1;
					MEMF(velocity_3 + 8u) = (float)t10;
					if ((double)vcBeamParticleSystem_max_speed(vc_beam_particle_system) > 0.0f)
					{
						f0 = -(double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						if (!(f0 > FLOAT_AT(velocity_5)))
						{
							if (!(FLOAT_AT(velocity_5) > (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system)))
								f0 = FLOAT_AT(velocity_5);
							else
								f0 = (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						}
						MEMF(velocity_5) = (float)f0;
						f0 = -(double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						if (!(f0 > (double)vcBeamParticle_velocity(next)[1]))
						{
							if (!((double)vcBeamParticle_velocity(next)[1] > (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system)))
								f0 = (double)vcBeamParticle_velocity(next)[1];
							else
								f0 = (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						}
						vcBeamParticle_velocity(next)[1] = (float)f0;
						f0 = -(double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						if (!(f0 > (double)vcBeamParticle_velocity(next)[2]))
						{
							if (!((double)vcBeamParticle_velocity(next)[2] > (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system)))
								f0 = (double)vcBeamParticle_velocity(next)[2];
							else
								f0 = (double)vcBeamParticleSystem_max_speed(vc_beam_particle_system);
						}
						vcBeamParticle_velocity(next)[2] = (float)f0;
					}
					local->at_B4[2] = 0x3D072B02u;
					local->at_18 = velocity_5;
					ebx = local->at_18;
					position = position_4;
					position_3 = position_4;
					t11 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(local->at_B4[2])) + FLOAT_AT(position));
					t12 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_B4[2])) + FLOAT_AT(position + 4u));
					MEMF(position_3 + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_B4[2])) + FLOAT_AT(position + 8u));
					MEMF(position_3) = (float)t11;
					MEMF(position_3 + 4u) = (float)t12;
				}
				velocity_4 = next + 0x1Cu;
				Vector3NormalizeReturnLength(frame + 0x5Cu, velocity_4);
				length = vcBeamParticle_length(next);
				local->at_18 = frame + 0x5Cu;
				position_6 = next + 4u;
				local->length = length;
				ebx = local->at_18;
				position = position_6;
				end_position = next + 0x10u;
				t13 = x87_round(x87_round(FLOAT_AT(ebx) * (double)local->length) + FLOAT_AT(position));
				t14 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)local->length) + FLOAT_AT(position + 4u));
				MEMF(end_position + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * (double)local->length) + FLOAT_AT(position + 8u));
				MEMF(end_position) = (float)t13;
				MEMF(end_position + 4u) = (float)t14;
				if ((MEM8(vcBeamParticle_flags_VA(next)) & 1u) != 0u)
				{
					position_9 = vcBeamParticle_position(next)[1];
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
					local->at_4C = MEM32(position_6);
					position_10 = vcBeamParticle_position(next)[2];
					local->at_50[0].f = position_9;
					length = vcBeamParticle_length(next);
					local->at_50[1].f = position_10;
					local->at_80.f = length;
					position_2 = position_6;
					ecx = frame + 0xA4u;
					f0 = x87_round(FLOAT_AT(position_2) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(ecx + 8u));
					stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
					if (stack > (double)vcBeamParticle_length(next))
					{
						f0 = x87_round(stack - (double)vcBeamParticle_length(next));
						local->at_84 = frame + 0x5Cu;
						stack_178 = float_to_bits((float)-f0);
						local->at_18 = frame + 0x4Cu;
						ebx = local->at_84;
						ecx = local->at_18;
						eax = frame + 0x4Cu;
						t15 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
						t16 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178)) + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t15;
						MEMF(eax + 4u) = (float)t16;
						local->at_80.f = stack;
					}
					eax = local->at_50[0].u;
					ecx = local->at_50[1].u;
					local->at_EC[0] = local->at_4C;
					edx = local->at_5C[0];
					local->at_EC[1] = eax;
					eax = local->at_5C[1];
					local->at_EC[3] = edx;
					edx = local->at_80.u;
					local->at_EC[4] = eax;
					ignore_object = vcBeamParticleSystem_ignore_object(vc_beam_particle_system);
					local->at_EC[6] = edx;
					local->at_EC[2] = ecx;
					ecx = local->at_5C[2];
					local->at_C0[0] = ignore_object;
					local->at_EC[5] = ecx;
					local->hit_layers = vcBeamParticleSystem_hit_layers(vc_beam_particle_system);
					SceneHitTreeRaycast(frame + 0xECu, 0u, frame + 0xC0u, &eax, &ignored);
					if (eax != 0u && x87_float(local->at_D0.u) > 0.0001f)
					{
						velocity_7 = vcBeamParticle_velocity(next)[1];
						velocity_8 = vcBeamParticle_velocity(next)[2];
						local->at_98 = MEM32(velocity_4);
						local->at_9C[0] = velocity_7;
						local->at_9C[1] = velocity_8;
						VectorNormalize(frame + 0x98u, &ignored_2, &length_2);
						local->at_44 = (float)length_2;
						local->at_B4[1] = 0xBF800000u;
						ebx = frame + 0x98u;
						eax = frame + 0x98u;
						f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_B4[1]));
						t17 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_B4[1]));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_B4[1]));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t17;
						edx = local->at_D4[1];
						eax = local->at_D4[2];
						local->at_8C[0].u = local->at_D4[0];
						local->at_8C[1].u = edx;
						local->at_8C[2].u = eax;
						ebx = frame + 0x98u;
						ecx = frame + 0x8Cu;
						local->at_88.f = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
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
									local->at_50[2].u = 0x3D072B02u;
								else
									local->at_50[2].f = (float)x87_round((double)local->at_44 * 0.033f);
								end_position_2 = vcBeamParticle_end_position(next)[1];
								local->at_150[0] = vcBeamParticle_end_position(next)[0];
								end_position_3 = vcBeamParticle_end_position(next)[2];
								local->at_150[1] = end_position_2;
								local->at_150[2] = end_position_3;
								local->at_B4[0] = 0xBF800000u;
								ebx = frame + 0x5Cu;
								eax = frame + 0x15Cu;
								f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_B4[0]));
								t18 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_B4[0]));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_B4[0]));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t18;
								f0 = x87_round(x87_float(local->at_80.u) - x87_float(local->at_D0.u));
								hit_layers = vcBeamParticleSystem_hit_layers(vc_beam_particle_system);
								local->at_124[0] = vcBeamParticleSystem_ignore_object(vc_beam_particle_system);
								f0 = x87_round(f0 - x87_float(local->at_50[2].u));
								local->hit_layers_2 = hit_layers;
								local->at_168 = (float)f0;
								SceneHitTreeRaycast(frame + 0x150u, ecx, frame + 0x124u, &eax, &ignored);
								if (eax == 0u)
									f0 = x87_round(x87_float(local->at_80.u) - x87_float(local->at_D0.u));
								else
									f0 = x87_float(local->at_130[1]);
								local->at_44 = (float)x87_round(f0 - x87_float(local->at_50[2].u));
								if (x87_round(x87_float(local->at_50[2].u) * 1.2f) <= (double)local->at_44)
								{
									stack_178 = float_to_bits((float)-(double)local->at_44);
									local->at_84 = frame + 0x5Cu;
									local->at_18 = next + 0x10u;
									ebx = local->at_84;
									ecx = local->at_18;
									eax = frame + 0x10Cu;
									t19 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
									t20 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
									MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178)) + FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)t19;
									MEMF(eax + 4u) = (float)t20;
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
							end_position_4 = local->at_E0[0].f;
							end_position_2 = local->at_E0[1].f;
							vcBeamParticle_length(next) = local->at_D0.f;
							vcBeamParticle_end_position(next)[2] = local->at_E0[2].f;
							t21 = MEM8(vcBeamParticle_flags_VA(next)) & 4u;
							vcBeamParticle_end_position(next)[0] = end_position_4;
							vcBeamParticle_end_position(next)[1] = end_position_2;
							if (t21 == 0u && x87_float(local->at_D0.u) < x87_float(local->at_50[2].u))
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
				eax = vcBeamParticleSystem_flags(vc_beam_particle_system);
				if ((eax & 1u) != 0u)
				{
					if ((eax & 2u) != 0u)
						BoxAddPoint(eax, next + 4u, frame + 0x68u);
					BoxAddPoint(eax, next + 0x10u, frame + 0x68u);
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
	if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u) != 0u)
	{
		f0 = x87_round((double)vcBeamParticleSystem_size_spread(vc_beam_particle_system) + (double)vcBeamParticleSystem_size(vc_beam_particle_system));
		local->at_B4[0] = frame;
		local->at_0[0] = (float)f0;
		local->at_B4[1] = frame + 0x68u;
		local->at_0[1] = (float)f0;
		local->at_88.u = frame + 0x68u;
		local->at_0[2] = (float)f0;
		ebx = local->at_B4[1];
		ecx = local->at_B4[0];
		eax = local->at_88.u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t22 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t22;
		local->at_B4[0] = frame;
		local->at_B4[1] = frame + 0x74u;
		local->at_88.u = frame + 0x74u;
		ebx = local->at_B4[1];
		ecx = local->at_B4[0];
		eax = local->at_88.u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t23 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t23;
		position_5 = vc_beam_particle_system + 0x24u;
		BoundingBoxTransformToLocal(vc_beam_particle_system + 0x60u, frame + 0x68u, vc_beam_particle_system, position_5);
		SceneObjectInsertBoundsAndHitBounds(vc_beam_particle_system, vc_beam_particle_system, position_5, &ignored_2, &ignored_3);
	}
	last_position_2 = vcSceneObject_position(vc_beam_particle_system)[1];
	position_3 = vc_beam_particle_system + 0x24u;
	vcBeamParticleSystem_last_position(vc_beam_particle_system)[0] = vcSceneObject_position(vc_beam_particle_system)[0];
	last_position_3 = vcSceneObject_position(vc_beam_particle_system)[2];
	vcBeamParticleSystem_last_position(vc_beam_particle_system)[1] = last_position_2;
	vcBeamParticleSystem_last_position(vc_beam_particle_system)[2] = last_position_3;
	vcBeamParticleSystem_last_update(vc_beam_particle_system) = time_3;
	emit_duration_ms = vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system);
	if (emit_duration_ms == 0u || vcBeamParticleSystem_age_ms(vc_beam_particle_system) <= vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) + vcBeamParticleSystem_life_ms(vc_beam_particle_system) + emit_duration_ms)
	{
		if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 0x10u) == 0u || (uint32_t)vcBeamParticleSystem_live_count(vc_beam_particle_system) != 0u)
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
	uint32_t camera_2 = 0, corner_a_ptr = 0, draw_record = 0, draw_record_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0, vc_instance = 0;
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
	BoxGetCornersByDirection(vc_beam_particle_system + 0x60u, frame + 0x18u, frame, frame + 0xCu, &ignored, &corner_a_ptr);
	draw_record = ArrayAppendSlot(corner_a_ptr, camera_2, 1u);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = vcBeamParticleSystemDraw_VA;
	DrawRecord_object(draw_record_2) = vc_beam_particle_system_handle;
	DrawRecord_part(draw_record_2) = edi;
	ebx = frame + 0x18u;
	ecx = frame;
	depth = x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) - (double)local->at_24);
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
	eax = vcBeamParticleSystem_object(vc_beam_particle_system);
	vcObjectCacheResolve(&eax, &ignored_2);
	if (eax == edi)
		DrawRecord_sort_order(draw_record_2) = 0x32;
	else
		DrawRecord_sort_order(draw_record_2) = MEM32(eax + 0x40u);
	vc_instance = vcBeamParticleSystem_object(vc_beam_particle_system);
	DrawRecord_sort_handle(draw_record_2) = vc_instance;
	MEM32(draw_record_2 + 0x54u) = stack;
	g_esp = g_esp + 0x78u;
	return vc_instance;
}

/* Computes the box a beam particle system's beams can reach, from its emitter box, cone, speeds, life
   and acceleration, and puts it in the scene. */
uint32_t vcBeamParticleSystemComputeBounds(uint32_t vc_object_cache_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vc_object_cache_data = 0;
	uint32_t stack_6C = 0, stack_74 = 0, stack_78 = 0, stack_7C = 0, stack_80 = 0, stack_84 = 0, stack_88 = 0, stack_8C = 0;
	float stack = 0, stack_90 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	eax = MEM32(esi + 0x178u);
	stack_8C = esi + 0xF4u;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x68u;
		return eax;
	}
	eax = MEM32(esi + 0x114u) + MEM32(esi + 0x110u);
	MEM32(frame + 0x34u) = eax;
	f0 = (double)(int32_t)MEM32(frame + 0x34u);
	if ((int32_t)eax < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(frame + 0x18u) = (float)x87_round(f0 * 0.001f);
	if (!(FLOAT_AT(esi + 0x12Cu) < 1.8e+02))
		stack_6C = 0x43340000u;
	else
		stack_6C = MEM32(esi + 0x12Cu);
	Matrix3x3MultiplyVectorTransposed(frame + 0x1Cu, esi, esi + 0xBCu, &ignored, &ignored_2);
	ebx = stack_8C;
	eax = frame + 0x28u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF000000u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF000000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF000000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = stack_8C;
	eax = frame + 0x40u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3F000000u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3F000000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3F000000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = 0.0f;
	stack_88 = MEM32(frame + 0x28u);
	stack = (float)x87_round(x87_float(stack_6C) + 45.0);
	stack_84 = MEM32(frame + 0x2Cu);
	stack_80 = MEM32(frame + 0x30u);
	stack_7C = MEM32(frame + 0x40u);
	stack_78 = MEM32(frame + 0x44u);
	stack_74 = MEM32(frame + 0x48u);
	do
	{
		if (f0 > stack)
			break;
		if (!(f0 < x87_float(stack_6C)))
			f1 = x87_float(stack_6C);
		else
			f1 = f0;
		f1 = x87_round(f1 * 0.017453292f);
		MEMD(frame + 0x34u) = f1;
		f1 = x87_sin(f1);
		f2 = 0.0f;
		MEMF(frame + 0x5Cu) = (float)x87_round(FLOAT_AT(esi + 0x120u) + FLOAT_AT(esi + 0x124u));
		MEMF(frame + 0x34u) = (float)x87_cos(MEMD(frame + 0x34u));
		do
		{
			f3 = FLOAT_AT(frame + 0x5Cu);
			f4 = x87_round(f2 * 0.017453292f);
			MEMF(frame + 0x60u) = (float)x87_round(x87_cos(f4) * f1);
			MEMF(frame + 0x4Cu) = (float)x87_round(x87_sin(f4) * f1);
			for (;;)
			{
				ecx = 0u;
				MEMF(frame + 0x50u) = (float)x87_round(FLOAT_AT(frame + 0x60u) * f3);
				MEMF(frame + 0x54u) = (float)x87_round(FLOAT_AT(frame + 0x4Cu) * f3);
				MEMF(frame + 0x58u) = (float)x87_round(FLOAT_AT(frame + 0x34u) * f3);
				do
				{
					stack_8C = float_to_bits((float)x87_round(x87_round(x87_round(x87_round(FLOAT_AT(frame + 0x18u) * FLOAT_AT(frame + 0x1Cu + ecx)) * 0.5) + FLOAT_AT(frame + 0x50u + ecx)) * FLOAT_AT(frame + 0x18u)));
					f4 = 0.0f;
					if (FLOAT_AT(frame + 0x1Cu + ecx) > 0.0001f || FLOAT_AT(frame + 0x1Cu + ecx) < -0.0001f)
					{
						f5 = -x87_round(FLOAT_AT(frame + 0x50u + ecx) / FLOAT_AT(frame + 0x1Cu + ecx));
						stack_90 = (float)f5;
						if (f5 > 0.0f && stack_90 < FLOAT_AT(frame + 0x18u))
							f4 = x87_round(x87_round(x87_round(x87_round(stack_90 * FLOAT_AT(frame + 0x1Cu + ecx)) * 0.5) + FLOAT_AT(frame + 0x50u + ecx)) * stack_90);
					}
					if (!(x87_float(stack_8C) < f4))
						f5 = f4;
					else
						f5 = x87_float(stack_8C);
					MEMF(frame + 0xCu + ecx) = (float)f5;
					f6 = x87_round(f5 + FLOAT_AT(frame + 0x28u + ecx));
					stack_90 = (float)f6;
					if (f6 < f5)
						MEMF(frame + 0xCu + ecx) = stack_90;
					if (x87_float(stack_8C) > f4)
						f4 = x87_float(stack_8C);
					MEMF(frame + ecx) = (float)f4;
					f5 = x87_round(f4 + FLOAT_AT(frame + 0x40u + ecx));
					stack_90 = (float)f5;
					if (f5 > f4)
						MEMF(frame + ecx) = stack_90;
					ecx += 4u;
				} while ((int32_t)ecx < 0xC);
				if (FLOAT_AT(frame + 0xCu) < x87_float(stack_88))
					stack_88 = MEM32(frame + 0xCu);
				if (FLOAT_AT(frame + 0x10u) < x87_float(stack_84))
					stack_84 = MEM32(frame + 0x10u);
				if (FLOAT_AT(frame + 0x14u) < x87_float(stack_80))
					stack_80 = MEM32(frame + 0x14u);
				if (FLOAT_AT(frame + 0xCu) > x87_float(stack_7C))
					stack_7C = MEM32(frame + 0xCu);
				if (FLOAT_AT(frame + 0x10u) > x87_float(stack_78))
					stack_78 = MEM32(frame + 0x10u);
				if (FLOAT_AT(frame + 0x14u) > x87_float(stack_74))
					stack_74 = MEM32(frame + 0x14u);
				if (FLOAT_AT(frame) < x87_float(stack_88))
					stack_88 = MEM32(frame);
				if (FLOAT_AT(frame + 4u) < x87_float(stack_84))
					stack_84 = MEM32(frame + 4u);
				if (FLOAT_AT(frame + 8u) < x87_float(stack_80))
					stack_80 = MEM32(frame + 8u);
				if (FLOAT_AT(frame) > x87_float(stack_7C))
					stack_7C = MEM32(frame);
				if (FLOAT_AT(frame + 4u) > x87_float(stack_78))
					stack_78 = MEM32(frame + 4u);
				if (FLOAT_AT(frame + 8u) > x87_float(stack_74))
					stack_74 = MEM32(frame + 8u);
				if (!(FLOAT_AT(esi + 0x124u) > 0.0f) || !(f3 > FLOAT_AT(esi + 0x120u)))
					break;
				f3 = x87_round(FLOAT_AT(esi + 0x120u) - FLOAT_AT(esi + 0x124u));
			}
			f2 = x87_round(f2 + 9e+01);
		} while (f2 < 3.6e+02);
		f0 = x87_round(f0 + 45.0);
	} while (f0 <= 1.8e+02);
	f0 = x87_round(FLOAT_AT(esi + 0x10Cu) + FLOAT_AT(esi + 0x108u));
	stack_80 = float_to_bits((float)x87_round(x87_float(stack_80) - f0));
	MEM32(esi + 0x68u) = stack_80;
	stack_7C = float_to_bits((float)x87_round(f0 + x87_float(stack_7C)));
	MEM32(esi + 0x6Cu) = stack_7C;
	stack_78 = float_to_bits((float)x87_round(f0 + x87_float(stack_78)));
	t3 = x87_round(x87_float(stack_84) - f0);
	MEM32(esi + 0x70u) = stack_78;
	stack_74 = float_to_bits((float)x87_round(f0 + x87_float(stack_74)));
	eax = stack_74;
	MEM32(esi + 0x74u) = eax;
	MEMF(esi + 0x60u) = (float)x87_round(x87_float(stack_88) - f0);
	MEMF(esi + 0x64u) = (float)t3;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax, &ignored_3);
	g_esp = g_esp + 0x68u;
	return eax;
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
	uint32_t count_2 = 0, edx_2 = 0, particles = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, vc_beam_particle_system_handle = 0;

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
		edx_2 = vcBeamParticleSystem_particles(vc_beam_particle_system_2);
		g_edx = edx_2;
		x86_call(crt_free, 0x001397E3u, 1, edx_2);
		edx_2 = g_edx;
		g_edx = edx_2;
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
	uint32_t edx = 0, flags = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0, vc_object_cache_handle = 0;
	uint8_t t1 = 0;
	float last_position = 0;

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
	edx = vcGameTime;
	flags = vcBeamParticleSystem_flags(vc_beam_particle_system) & ~0x20u;
	vcBeamParticleSystem_flags(vc_beam_particle_system) = flags;
	if ((flags & 8u) == 0u)
	{
		vcBeamParticleSystem_age_ms(vc_beam_particle_system) = 0u;
		vcBeamParticleSystem_last_update(vc_beam_particle_system) = edx;
		vcBeamParticleSystem_last_spawn(vc_beam_particle_system) = edx;
	}
	else
	{
		vcBeamParticleSystem_flags(vc_beam_particle_system) = flags | 0x1000u;
		if (vcBeamParticleSystem_age_ms(vc_beam_particle_system) == 0u)
		{
			vcBeamParticleSystem_last_update(vc_beam_particle_system) = edx;
			vcBeamParticleSystem_last_spawn(vc_beam_particle_system) = edx;
			last_position = vcSceneObject_position(vc_beam_particle_system)[1];
			vcBeamParticleSystem_last_position(vc_beam_particle_system)[0] = vcSceneObject_position(vc_beam_particle_system)[0];
			vcBeamParticleSystem_last_position(vc_beam_particle_system)[2] = vcSceneObject_position(vc_beam_particle_system)[2];
			t1 = MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u;
			vcBeamParticleSystem_last_position(vc_beam_particle_system)[1] = last_position;
			if (t1 == 0u)
			{
				vc_object_cache_handle = vc_beam_particle_system_handle;
				vcBeamParticleSystemComputeBounds(vc_object_cache_handle);
			}
			vcObjectReleaseLater(vc_beam_particle_system_handle, 0u);
			return;
		}
	}
	last_position = vcSceneObject_position(vc_beam_particle_system)[1];
	vcBeamParticleSystem_last_position(vc_beam_particle_system)[0] = vcSceneObject_position(vc_beam_particle_system)[0];
	vcBeamParticleSystem_last_position(vc_beam_particle_system)[2] = vcSceneObject_position(vc_beam_particle_system)[2];
	t1 = MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u;
	vcBeamParticleSystem_last_position(vc_beam_particle_system)[1] = last_position;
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
	uint32_t eax = 0, ignored = 0, vc_beam_particle_system = 0, vc_beam_particle_system_handle = 0, vc_class = 0;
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
	eax = position_2;
	vcBeamParticleSystemNewParticle(vc_beam_particle_system, velocity, scale, &eax, &ignored);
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
	uint32_t handle;
	uint32_t at_4[2];
	uint32_t at_C[4];
} vcBeamParticleSystem_Load_Locals;

/* The vcBeamParticleSystem class load: reads its settings (a triple at +0xBC, the object it draws its
   beams with at +0xC8 through vcObjectLoad, the particle count, then words and triples from +0xEC to
   +0x164 and +0x11C), and makes room for that many particles (vcBeamParticleSystemSetCount). Hands back
   1. */
uint32_t vcBeamParticleSystem_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	vcBeamParticleSystem_Load_Locals *local = NULL;
	uint32_t ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (vcBeamParticleSystem_Load_Locals *)XBOX_PTR(frame);
	local->handle = arg0;
	local->at_4[0] = arg1;
	local->at_4[1] = arg2;
	local->at_C[0] = arg3;
	local->at_C[1] = arg4;
	local->at_C[2] = arg5;
	local->at_C[3] = arg6;
	ebx = local->at_C[0];
	esi = local->at_4[0];
	ebp = ebx + 0xF4u;
	edi = ebx + 0x108u;
	FileReadTriples(esi, ebx + 0xBCu, 1u, &ignored, &ignored_2);
	object_handle = vcObjectLoad(esi);
	MEM32(ebx + 0xC8u) = object_handle;
	vcFileReadU32(esi, frame + 0xCu);
	vcFileReadU32(esi, ebx + 0xECu);
	vcFileReadU32(esi, ebx + 0xF0u);
	FileReadTriples(esi, ebp, 1u, &ignored, &ignored_2);
	vcFileReadU32(esi, ebp + 0xCu);
	vcFileReadU32(esi, ebp + 0x10u);
	vcFileReadU32(esi, edi);
	vcFileReadU32(esi, edi + 4u);
	vcFileReadU32(esi, edi + 8u);
	vcFileReadU32(esi, edi + 0xCu);
	vcFileReadU32(esi, edi + 0x10u);
	vcFileReadU32(esi, edi + 0x18u);
	vcFileReadU32(esi, edi + 0x1Cu);
	vcFileReadU32(esi, edi + 0x24u);
	vcFileReadU32(esi, edi + 0x28u);
	vcFileReadU32(esi, edi + 0x2Cu);
	vcFileReadU32s(esi, edi + 0x30u, 8u);
	vcFileReadU32(esi, edi + 0x50u);
	vcFileReadU32(esi, edi + 0x54u);
	vcFileReadU32(esi, edi + 0x58u);
	vcFileReadU32(esi, edi + 0x5Cu);
	vcFileReadU32(esi, edi + 0x14u);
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
	uint32_t eax = 0, vc_beam_particle_system = 0, vc_class = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		vc_beam_particle_system = vcObjectCacheData;
		if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u) != 0u)
			return eax;
		return vcBeamParticleSystemComputeBounds(eax);
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		vc_beam_particle_system = 0u;
		if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u) != 0u)
			return eax;
		return vcBeamParticleSystemComputeBounds(eax);
	}
	vc_class = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	vc_beam_particle_system = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	vcObjectCacheData = vc_beam_particle_system;
	if ((MEM8(vcBeamParticleSystem_flags_VA(vc_beam_particle_system)) & 1u) != 0u)
		return eax;
	return vcBeamParticleSystemComputeBounds(eax);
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
	uint32_t edi = 0, frame = 0;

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
	edi = frame + 4u;
	x86_rep_movs32(edi, VcBeamParticleSystemText_VA, 5u);
	MEM8(edi + 0x14u) = MEM8(VcBeamParticleSystemText_VA + 0x14u);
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
