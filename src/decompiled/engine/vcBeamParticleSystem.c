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
	uint32_t saved_handle = 0;

	saved_handle = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00137B2Eu, 2, 1u, 0x1A0u);
	eax = g_eax;
	esi = eax;
	MEM32(esi + 0xC8u) = 0u;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xC0u) = 0xC11CCCCDu;
	MEM32(esi + 0xC4u) = 0u;
	vcSceneObjectInit(saved_handle, esi, 0x12u);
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
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_beam_particle_system = object;
	vcObjectRelease(vcBeamParticleSystem_object(vc_beam_particle_system));
	g_edx = edx;
	x86_call(crt_free, 0x00137BCDu, 1, vcBeamParticleSystem_particles(vc_beam_particle_system));
	edx_2 = saved_handle;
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

	eax = MEM32(esi + 0x178u);
	edi = 0u;
	MEM32(eax + 0x48u) = 0u;
	MEM32(eax + 0x30u) = 0xFFFFFFFFu;
	ecx = MEM32(esi + 0x170u) * 0x4Cu + MEM32(esi + 0x178u);
	eax += 0x4Cu;
	MEM32(esi + 0x17Cu) = eax;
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
	MEM32(esi + 0x174u) = edi;
}

/* Moves the start of each active beam of the system (the list at +0x178) to a point and, when it is
   given a direction, turns each beam's end 5 percent of the way toward it for the same length: the
   cannon weapons call it every frame. */
uint32_t vcBeamParticleSystemAimBeams(uint32_t system, uint32_t position, uint32_t direction)
{
	uint32_t direction_2 = 0, direction_3 = 0, direction_4 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, position_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	eax = system;
	edx = MEM32(eax + 0x178u);
	if (edx == 0u)
	{
		g_esp = g_esp + 0x34u;
		return eax;
	}
	do
	{
		if ((MEM8(edx) & 4u) != 0u)
		{
			position_2 = position;
			esi = edx + 4u;
			MEM32(esi) = MEM32(position_2);
			MEM32(edx + 8u) = MEM32(position_2 + 4u);
			MEM32(edx + 0xCu) = MEM32(position_2 + 8u);
			eax = direction;
			if (eax != 0u)
			{
				edi = edx + 0x10u;
				MEM32(frame + 0x2Cu) = esi;
				MEM32(frame + 0x28u) = edi;
				ebx = MEM32(frame + 0x28u);
				ecx = MEM32(frame + 0x2Cu);
				eax = frame;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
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
					MEMF(frame + 0x24u) = (float)f0;
				}
				else
					MEMF(frame + 0x24u) = (float)f0;
				MEM32(frame + 0x18u) = MEM32(frame + 0x24u);
				ebx = edx + 0x1Cu;
				f0 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t4 = x87_round(FLOAT_AT(ebx + 4u) * f1);
					t5 = x87_round(f3 * FLOAT_AT(ebx));
					MEMF(ebx + 8u) = (float)x87_round(FLOAT_AT(ebx + 8u) * f3);
					MEMF(ebx + 4u) = (float)t4;
					MEMF(ebx) = (float)t5;
					MEMF(frame + 0x20u) = (float)f0;
				}
				else
					MEMF(frame + 0x20u) = (float)f0;
				MEM32(frame + 0x14u) = MEM32(frame + 0x20u);
				direction_3 = direction;
				f0 = x87_round(x87_round(FLOAT_AT(direction_3 + 8u) * FLOAT_AT(direction_3 + 8u)) + x87_round(x87_round(FLOAT_AT(direction_3 + 4u) * FLOAT_AT(direction_3 + 4u)) + x87_round(FLOAT_AT(direction_3) * FLOAT_AT(direction_3))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t6 = x87_round(FLOAT_AT(direction_3 + 4u) * f1);
					t7 = x87_round(f3 * FLOAT_AT(direction_3));
					MEMF(direction_3 + 8u) = (float)x87_round(FLOAT_AT(direction_3 + 8u) * f3);
					MEMF(direction_3 + 4u) = (float)t6;
					MEMF(direction_3) = (float)t7;
					MEMF(frame + 0x10u) = (float)f0;
				}
				else
					MEMF(frame + 0x10u) = (float)f0;
				MEM32(frame + 0x1Cu) = 0x3D4CCCCDu;
				ebx = frame;
				direction_4 = direction;
				direction_2 = direction;
				t8 = x87_round(x87_round(x87_round(FLOAT_AT(direction_4 + 4u) - FLOAT_AT(ebx + 4u)) * FLOAT_AT(frame + 0x1Cu)) + FLOAT_AT(ebx + 4u));
				t9 = x87_round(x87_round(x87_round(FLOAT_AT(direction_4 + 8u) - FLOAT_AT(ebx + 8u)) * FLOAT_AT(frame + 0x1Cu)) + FLOAT_AT(ebx + 8u));
				MEMF(direction_2) = (float)x87_round(x87_round(x87_round(FLOAT_AT(direction_4) - FLOAT_AT(ebx)) * FLOAT_AT(frame + 0x1Cu)) + FLOAT_AT(ebx));
				MEMF(direction_2 + 4u) = (float)t8;
				MEMF(direction_2 + 8u) = (float)t9;
				direction_3 = direction;
				f0 = x87_round(x87_round(FLOAT_AT(direction_3 + 8u) * FLOAT_AT(direction_3 + 8u)) + x87_round(x87_round(FLOAT_AT(direction_3 + 4u) * FLOAT_AT(direction_3 + 4u)) + x87_round(FLOAT_AT(direction_3) * FLOAT_AT(direction_3))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t10 = x87_round(FLOAT_AT(direction_3 + 4u) * f1);
					t11 = x87_round(f3 * FLOAT_AT(direction_3));
					MEMF(direction_3 + 8u) = (float)x87_round(FLOAT_AT(direction_3 + 8u) * f3);
					MEMF(direction_3 + 4u) = (float)t10;
					MEMF(direction_3) = (float)t11;
					MEMF(frame + 0xCu) = (float)f0;
				}
				else
					MEMF(frame + 0xCu) = (float)f0;
				MEM32(frame + 0x28u) = esi;
				direction_3 = direction;
				ecx = MEM32(frame + 0x28u);
				eax = edi;
				t12 = x87_round(x87_round(FLOAT_AT(direction_3) * FLOAT_AT(frame + 0x18u)) + FLOAT_AT(ecx));
				t13 = x87_round(x87_round(FLOAT_AT(direction_3 + 4u) * FLOAT_AT(frame + 0x18u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(direction_3 + 8u) * FLOAT_AT(frame + 0x18u)) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t12;
				MEMF(eax + 4u) = (float)t13;
				direction_3 = direction;
				eax = edx + 0x1Cu;
				f1 = x87_round(FLOAT_AT(direction_3 + 4u) * FLOAT_AT(frame + 0x14u));
				t14 = x87_round(FLOAT_AT(direction_3 + 8u) * FLOAT_AT(frame + 0x14u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(direction_3) * FLOAT_AT(frame + 0x14u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t14;
			}
		}
		edx = MEM32(edx + 0x48u);
	} while (edx != 0u);
	g_esp = g_esp + 0x34u;
	return eax;
}

/* The vcBeamParticleSystem class per-frame update (its in_use callback, given the time): spawns the
   particles that came due since the last time (the system's rate a second, for as long as it emits),
   then moves each live one, ages it and keeps its speed within its limit, and widens the system's box to
   hold them. Hands back 1 while it is alive, 0 when its life is over, or at once while it is paused. */
uint32_t vcBeamParticleSystem_InUse(uint32_t handle, uint32_t object, uint32_t time)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, time_2 = 0;
	uint32_t saved_ecx = 0, stack_178 = 0, saved_time = 0, saved_handle = 0;
	float stack = 0;
	uint8_t t1 = 0, t21 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t22 = 0, t23 = 0;

	g_esp = g_esp - 0x16Cu;
	frame = g_esp;
	saved_handle = handle;
	saved_time = time;
	edi = object;
	t1 = MEM8(edi + 0xECu) & 4u;
	MEM32(frame + 0x80u) = edi;
	if (t1 != 0u)
	{
		g_esp = g_esp + 0x16Cu;
		return 0u;
	}
	ecx = MEM32(edi + 0x180u);
	MEM32(frame + 0x40u) = edi + 0x24u;
	MEM32(edi + 0x180u) = ecx + 0x21u;
	MEM32(frame + 0x48u) = frame + 0x1Cu;
	ebx = MEM32(frame + 0x40u);
	ecx = edi + 0x18Cu;
	eax = MEM32(frame + 0x48u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round(FLOAT_AT(edi + 0x130u) * 30.30303f);
	MEM32(frame + 0x40u) = frame + 0x1Cu;
	MEMF(frame + 0x48u) = (float)f0;
	ebx = MEM32(frame + 0x40u);
	eax = frame + 0x1Cu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x48u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x48u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x48u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	MEM32(frame + 0x48u) = 0x3D072B02u;
	MEM32(frame + 0x40u) = edi + 0xBCu;
	ebx = MEM32(frame + 0x40u);
	eax = frame + 0x34u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x48u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x48u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x48u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	ebx = MEM32(edi + 0xECu);
	if ((ebx & 0x30u) == 0u)
	{
		if ((ebx & 8u) == 0u)
		{
			time_2 = time;
			edx = time_2 - MEM32(edi + 0x188u);
			MEM32(frame + 0x88u) = edx;
			f0 = (double)(int32_t)MEM32(frame + 0x88u);
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			esi = x87_ftol(x87_round(x87_round(f0 * 0.001f) * FLOAT_AT(edi + 0x104u)));
			if ((int32_t)esi > 0)
				MEM32(edi + 0x188u) = time_2;
			eax = MEM32(edi + 0x100u);
			if (eax != 0u && eax < MEM32(edi + 0x180u))
				esi = 0u;
		}
		else if (((ebx >> 8) & 0x10u) == 0u)
			esi = MEM32(frame + 0x88u);
		else
		{
			esi = x87_ftol(FLOAT_AT(edi + 0x104u));
			MEM32(edi + 0xECu) = ebx & ~0x1000u;
		}
		ebp = 0u;
		if ((int32_t)esi > 0)
		{
			MEM32(frame + 0x48u) = edi + 0x24u;
			MEM32(frame + 0xB0u) = frame + 0x8Cu;
			MEM32(frame + 0x58u) = frame + 0x4Cu;
			MEM32(frame + 0xBCu) = frame + 0xCu;
			MEM32(frame + 0x84u) = frame + 0x28u;
			ecx = frame + 0x28u;
			saved_ecx = ecx;
			stack_178 = frame + 0x1Cu;
			MEM32(frame + 0x18u) = frame + 0x98u;
			do
			{
				f0_2 = vcRandomSpread();
				MEMF(frame + 0x8Cu) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0xF4u)) * 0.5);
				f0_2 = vcRandomSpread();
				MEMF(frame + 0x90u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0xF8u)) * 0.5);
				f0_2 = vcRandomSpread();
				MEMF(frame + 0x94u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0xFCu)) * 0.5);
				eax = MEM32(frame + 0x58u);
				ebx = MEM32(frame + 0x80u);
				ecx = MEM32(frame + 0xB0u);
				edx = MEM32(frame + 0x48u);
				f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t5 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				f0_2 = vcRandomUnit();
				stack = (float)x87_round(f0_2 * 3.1415927f);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0x12Cu)) * 0.017453292f);
				MEMF(frame + 0x44u) = (float)f0_2;
				MEMF(frame + 0x40u) = (float)x87_sin(f0_2);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0x124u)) + FLOAT_AT(edi + 0x120u));
				MEMF(frame + 0xCu) = (float)x87_round(x87_round(x87_cos(stack) * FLOAT_AT(frame + 0x40u)) * f0_2);
				MEMF(frame + 0x10u) = (float)x87_round(x87_round(x87_sin(stack) * FLOAT_AT(frame + 0x40u)) * f0_2);
				MEMF(frame + 0x14u) = (float)x87_round(x87_cos(FLOAT_AT(frame + 0x44u)) * f0_2);
				eax = MEM32(frame + 0x84u);
				ebx = MEM32(frame + 0x80u);
				ecx = MEM32(frame + 0xBCu);
				f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
				t6 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				ebx = stack_178;
				ecx = saved_ecx;
				eax = MEM32(frame + 0x18u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t7 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				f0_2 = vcRandomSpread();
				eax = frame + 0x4Cu;
				ecx = float_to_bits((float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0x10Cu)) + FLOAT_AT(edi + 0x108u)));
				vcBeamParticleSystemNewParticle(edi, frame + 0x98u, ecx, &eax, &ecx);
				if (eax == 0u)
					break;
				ebp++;
			} while ((int32_t)ebp < (int32_t)esi);
		}
	}
	ebp = MEM32(edi + 0x178u);
	esi = MEM32(ebp + 0x48u);
	if ((MEM8(edi + 0xECu) & 1u) != 0u)
	{
		MEM32(frame + 0x68u) = 0x7F7FFFFFu;
		MEM32(frame + 0x6Cu) = 0x7F7FFFFFu;
		MEM32(frame + 0x70u) = 0x7F7FFFFFu;
		MEM32(frame + 0x74u) = 0xFF7FFFFFu;
		MEM32(frame + 0x78u) = 0xFF7FFFFFu;
		MEM32(frame + 0x7Cu) = 0xFF7FFFFFu;
	}
	if (esi != 0u)
	{
		do
		{
			if ((MEM8(edi + 0xECu) & 0x20u) != 0u)
				MEM32(esi) = MEM32(esi) & ~4u;
			if ((MEM8(esi) & 4u) != 0u)
			{
				ecx = esi + 0x1Cu;
				MEM32(frame + 0x40u) = 0u;
				ebx = ecx;
				MEMF(frame + 0x48u) = (float)x87_round(sqrt(x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
				if (!(FLOAT_AT(frame + 0x48u) > 0.0f))
					MEM32(frame + 0xB0u) = 0x3D072B02u;
				else
					MEMF(frame + 0xB0u) = (float)x87_round(FLOAT_AT(frame + 0x48u) * 0.033f);
				f0 = x87_round(FLOAT_AT(frame + 0xB0u) + FLOAT_AT(esi + 0x44u));
				MEMF(esi + 0x44u) = (float)f0;
				if (f0 > FLOAT_AT(edi + 0x160u))
				{
					f0 = x87_round(f0 - FLOAT_AT(edi + 0x160u));
					MEM32(esi + 0x44u) = MEM32(edi + 0x160u);
					eax = MEM32(esi);
					MEMF(frame + 0x40u) = (float)f0;
					MEM32(esi) = eax & ~4u;
					Vector3NormalizeReturnLength(frame + 0x118u, ecx);
					eax = esi + 4u;
					f0 = x87_round(FLOAT_AT(frame + 0x40u) - FLOAT_AT(frame + 0xB0u));
					MEM32(frame + 0x84u) = frame + 0x118u;
					stack_178 = float_to_bits((float)f0);
					MEM32(frame + 0x18u) = eax;
					ebx = MEM32(frame + 0x84u);
					ecx = MEM32(frame + 0x18u);
					t8 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
					t9 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178)) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t8;
					MEMF(eax + 4u) = (float)t9;
				}
				MEMF(esi + 0x40u) = (float)x87_round(x87_round(FLOAT_AT(frame + 0xB0u) - FLOAT_AT(frame + 0x40u)) + FLOAT_AT(esi + 0x40u));
			}
			ecx = MEM32(esi + 0x30u) - 0x21u;
			MEM32(esi + 0x30u) = ecx;
			if ((int32_t)ecx > 0)
			{
				ebp = esi + 4u;
				MEM32(frame + 0xA4u) = MEM32(esi + 4u);
				MEM32(frame + 0xA8u) = MEM32(esi + 8u);
				MEM32(frame + 0xACu) = MEM32(esi + 0xCu);
				if ((MEM8(esi) & 4u) == 0u)
				{
					edx = esi + 0x1Cu;
					MEM32(frame + 0x18u) = edx;
					ebx = MEM32(frame + 0x18u);
					ecx = frame + 0x34u;
					eax = edx;
					f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
					t10 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t10;
					if (FLOAT_AT(edi + 0x128u) > 0.0f)
					{
						f0 = -FLOAT_AT(edi + 0x128u);
						if (!(f0 > FLOAT_AT(edx)))
						{
							if (!(FLOAT_AT(edx) > FLOAT_AT(edi + 0x128u)))
								f0 = FLOAT_AT(edx);
							else
								f0 = FLOAT_AT(edi + 0x128u);
						}
						MEMF(edx) = (float)f0;
						f0 = -FLOAT_AT(edi + 0x128u);
						if (!(f0 > FLOAT_AT(esi + 0x20u)))
						{
							if (!(FLOAT_AT(esi + 0x20u) > FLOAT_AT(edi + 0x128u)))
								f0 = FLOAT_AT(esi + 0x20u);
							else
								f0 = FLOAT_AT(edi + 0x128u);
						}
						MEMF(esi + 0x20u) = (float)f0;
						f0 = -FLOAT_AT(edi + 0x128u);
						if (!(f0 > FLOAT_AT(esi + 0x24u)))
						{
							if (!(FLOAT_AT(esi + 0x24u) > FLOAT_AT(edi + 0x128u)))
								f0 = FLOAT_AT(esi + 0x24u);
							else
								f0 = FLOAT_AT(edi + 0x128u);
						}
						MEMF(esi + 0x24u) = (float)f0;
					}
					MEM32(frame + 0xBCu) = 0x3D072B02u;
					MEM32(frame + 0x18u) = edx;
					ebx = MEM32(frame + 0x18u);
					ecx = ebp;
					eax = ebp;
					t11 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0xBCu)) + FLOAT_AT(ecx));
					t12 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0xBCu)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0xBCu)) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t11;
					MEMF(eax + 4u) = (float)t12;
				}
				ebp = esi + 0x1Cu;
				Vector3NormalizeReturnLength(frame + 0x5Cu, ebp);
				ecx = MEM32(esi + 0x40u);
				MEM32(frame + 0x18u) = frame + 0x5Cu;
				edx = esi + 4u;
				MEM32(frame + 0x108u) = ecx;
				ebx = MEM32(frame + 0x18u);
				ecx = edx;
				eax = esi + 0x10u;
				t13 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x108u)) + FLOAT_AT(ecx));
				t14 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x108u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x108u)) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t13;
				MEMF(eax + 4u) = (float)t14;
				if ((MEM8(esi) & 1u) != 0u)
				{
					ecx = MEM32(esi + 8u);
					MEM32(frame + 0xC0u) = 0u;
					MEM32(frame + 0xC4u) = 0u;
					MEM32(frame + 0xC8u) = 0u;
					MEM32(frame + 0xCCu) = 0u;
					MEM32(frame + 0xD0u) = 0u;
					MEM32(frame + 0xD4u) = 0u;
					MEM32(frame + 0xD8u) = 0u;
					MEM32(frame + 0xDCu) = 0u;
					MEM32(frame + 0xE0u) = 0u;
					MEM32(frame + 0xE4u) = 0u;
					MEM32(frame + 0xE8u) = 0u;
					MEM32(frame + 0x4Cu) = MEM32(edx);
					eax = MEM32(esi + 0xCu);
					MEM32(frame + 0x50u) = ecx;
					ecx = MEM32(esi + 0x40u);
					MEM32(frame + 0x54u) = eax;
					MEM32(frame + 0x80u) = ecx;
					ebx = edx;
					ecx = frame + 0xA4u;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
					if (stack > FLOAT_AT(esi + 0x40u))
					{
						f0 = x87_round(stack - FLOAT_AT(esi + 0x40u));
						MEM32(frame + 0x84u) = frame + 0x5Cu;
						stack_178 = float_to_bits((float)-f0);
						MEM32(frame + 0x18u) = frame + 0x4Cu;
						ebx = MEM32(frame + 0x84u);
						ecx = MEM32(frame + 0x18u);
						eax = frame + 0x4Cu;
						t15 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
						t16 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178)) + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t15;
						MEMF(eax + 4u) = (float)t16;
						MEM32(frame + 0x80u) = float_to_bits(stack);
					}
					eax = MEM32(frame + 0x50u);
					ecx = MEM32(frame + 0x54u);
					MEM32(frame + 0xECu) = MEM32(frame + 0x4Cu);
					edx = MEM32(frame + 0x5Cu);
					MEM32(frame + 0xF0u) = eax;
					eax = MEM32(frame + 0x60u);
					MEM32(frame + 0xF8u) = edx;
					edx = MEM32(frame + 0x80u);
					MEM32(frame + 0xFCu) = eax;
					eax = MEM32(edi + 0x168u);
					MEM32(frame + 0x104u) = edx;
					MEM32(frame + 0xF4u) = ecx;
					ecx = MEM32(frame + 0x64u);
					MEM32(frame + 0xC0u) = eax;
					MEM32(frame + 0x100u) = ecx;
					MEM32(frame + 0xC8u) = MEM32(edi + 0x16Cu);
					SceneHitTreeRaycast(frame + 0xECu, 0u, frame + 0xC0u, &eax, &ignored);
					if (eax != 0u && FLOAT_AT(frame + 0xD0u) > 0.0001f)
					{
						edx = MEM32(esi + 0x20u);
						eax = MEM32(esi + 0x24u);
						MEM32(frame + 0x98u) = MEM32(ebp);
						MEM32(frame + 0x9Cu) = edx;
						MEM32(frame + 0xA0u) = eax;
						VectorNormalize(frame + 0x98u, &ignored_2, &f0_2);
						MEMF(frame + 0x44u) = (float)f0_2;
						MEM32(frame + 0xB8u) = 0xBF800000u;
						ebx = frame + 0x98u;
						eax = frame + 0x98u;
						f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0xB8u));
						t17 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0xB8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0xB8u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t17;
						edx = MEM32(frame + 0xD8u);
						eax = MEM32(frame + 0xDCu);
						MEM32(frame + 0x8Cu) = MEM32(frame + 0xD4u);
						MEM32(frame + 0x90u) = edx;
						MEM32(frame + 0x94u) = eax;
						ebx = frame + 0x98u;
						ecx = frame + 0x8Cu;
						MEMF(frame + 0x88u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
						eax_2 = (uint8_t)MEM32(edi + 0xECu);
						if ((eax_2 & 2u) != 0u)
						{
							if ((eax_2 & 0x40u) != 0u)
							{
								f0 = FLOAT_AT(frame + 0x44u);
								ecx = 0u;
								MEM32(frame + 0x124u) = 0u;
								MEM32(frame + 0x128u) = 0u;
								MEM32(frame + 0x12Cu) = 0u;
								MEM32(frame + 0x130u) = 0u;
								MEM32(frame + 0x134u) = 0u;
								MEM32(frame + 0x138u) = 0u;
								MEM32(frame + 0x13Cu) = 0u;
								MEM32(frame + 0x140u) = 0u;
								MEM32(frame + 0x144u) = 0u;
								MEM32(frame + 0x148u) = 0u;
								MEM32(frame + 0x14Cu) = 0u;
								if (!(f0 > 0.0f))
									MEM32(frame + 0x58u) = 0x3D072B02u;
								else
									MEMF(frame + 0x58u) = (float)x87_round(FLOAT_AT(frame + 0x44u) * 0.033f);
								edx = MEM32(esi + 0x14u);
								MEM32(frame + 0x150u) = MEM32(esi + 0x10u);
								eax = MEM32(esi + 0x18u);
								MEM32(frame + 0x154u) = edx;
								MEM32(frame + 0x158u) = eax;
								MEM32(frame + 0xB4u) = 0xBF800000u;
								ebx = frame + 0x5Cu;
								eax = frame + 0x15Cu;
								f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0xB4u));
								t18 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0xB4u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0xB4u));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t18;
								f0 = x87_round(FLOAT_AT(frame + 0x80u) - FLOAT_AT(frame + 0xD0u));
								eax = MEM32(edi + 0x16Cu);
								MEM32(frame + 0x124u) = MEM32(edi + 0x168u);
								f0 = x87_round(f0 - FLOAT_AT(frame + 0x58u));
								MEM32(frame + 0x12Cu) = eax;
								MEMF(frame + 0x168u) = (float)f0;
								SceneHitTreeRaycast(frame + 0x150u, ecx, frame + 0x124u, &eax, &ignored);
								if (eax == 0u)
									f0 = x87_round(FLOAT_AT(frame + 0x80u) - FLOAT_AT(frame + 0xD0u));
								else
									f0 = FLOAT_AT(frame + 0x134u);
								MEMF(frame + 0x44u) = (float)x87_round(f0 - FLOAT_AT(frame + 0x58u));
								if (x87_round(FLOAT_AT(frame + 0x58u) * 1.2f) <= FLOAT_AT(frame + 0x44u))
								{
									stack_178 = float_to_bits((float)-FLOAT_AT(frame + 0x44u));
									MEM32(frame + 0x84u) = frame + 0x5Cu;
									MEM32(frame + 0x18u) = esi + 0x10u;
									ebx = MEM32(frame + 0x84u);
									ecx = MEM32(frame + 0x18u);
									eax = frame + 0x10Cu;
									t19 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
									t20 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
									MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178)) + FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)t19;
									MEMF(eax + 4u) = (float)t20;
									eax = frame + 0x10Cu;
									vcBeamParticleSystemNewParticle(edi, ebp, MEM32(esi + 0x28u), &eax, &ignored);
									if (eax != 0u)
									{
										edx = MEM32(frame + 0x44u);
										MEM32(eax) = MEM32(eax) & ~4u;
										MEM32(eax + 0x30u) = MEM32(esi + 0x30u);
										MEM32(eax + 0x40u) = edx;
									}
								}
							}
							ecx = MEM32(frame + 0xE0u);
							edx = MEM32(frame + 0xE4u);
							MEM32(esi + 0x40u) = MEM32(frame + 0xD0u);
							MEM32(esi + 0x18u) = MEM32(frame + 0xE8u);
							t21 = MEM8(esi) & 4u;
							MEM32(esi + 0x10u) = ecx;
							MEM32(esi + 0x14u) = edx;
							if (t21 == 0u && FLOAT_AT(frame + 0xD0u) < FLOAT_AT(frame + 0x58u))
								MEM32(esi + 0x30u) = 0u;
						}
						eax = MEM32(edi + 0x198u);
						if (eax != 0u)
						{
							eax = x86_icall(eax, 0x00138E4Du, 0x00138E4Fu, 6, saved_handle, frame + 0xC0u, frame + 0xE0u, frame + 0x8Cu, MEM32(frame + 0x88u), MEM32(edi + 0x19Cu));
							if (eax == 0u)
								MEM32(esi + 0x30u) = eax;
						}
					}
				}
				eax = MEM32(edi + 0xECu);
				if ((eax & 1u) != 0u)
				{
					if ((eax & 2u) != 0u)
						BoxAddPoint(eax, esi + 4u, frame + 0x68u);
					BoxAddPoint(eax, esi + 0x10u, frame + 0x68u);
				}
				ebp = esi;
				esi = MEM32(esi + 0x48u);
			}
			else
			{
				MEM32(ebp + 0x48u) = MEM32(esi + 0x48u);
				MEM32(esi + 0x48u) = MEM32(edi + 0x17Cu);
				eax = MEM32(edi + 0x174u);
				MEM32(edi + 0x17Cu) = esi;
				esi = MEM32(ebp + 0x48u);
				MEM32(edi + 0x174u) = eax - 1u;
			}
		} while (esi != 0u);
	}
	if ((MEM8(edi + 0xECu) & 1u) != 0u)
	{
		f0 = x87_round(FLOAT_AT(edi + 0x10Cu) + FLOAT_AT(edi + 0x108u));
		MEM32(frame + 0xB4u) = frame;
		MEMF(frame) = (float)f0;
		MEM32(frame + 0xB8u) = frame + 0x68u;
		MEMF(frame + 4u) = (float)f0;
		MEM32(frame + 0x88u) = frame + 0x68u;
		MEMF(frame + 8u) = (float)f0;
		ebx = MEM32(frame + 0xB8u);
		ecx = MEM32(frame + 0xB4u);
		eax = MEM32(frame + 0x88u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t22 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t22;
		MEM32(frame + 0xB4u) = frame;
		MEM32(frame + 0xB8u) = frame + 0x74u;
		MEM32(frame + 0x88u) = frame + 0x74u;
		ebx = MEM32(frame + 0xB8u);
		ecx = MEM32(frame + 0xB4u);
		eax = MEM32(frame + 0x88u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t23 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t23;
		esi = edi + 0x24u;
		BoundingBoxTransformToLocal(edi + 0x60u, frame + 0x68u, edi, esi);
		SceneObjectInsertBoundsAndHitBounds(edi, edi, esi, &ignored_2, &ignored_3);
	}
	ecx = MEM32(edi + 0x28u);
	eax = edi + 0x24u;
	MEM32(edi + 0x18Cu) = MEM32(edi + 0x24u);
	edx = MEM32(edi + 0x2Cu);
	MEM32(edi + 0x190u) = ecx;
	MEM32(edi + 0x194u) = edx;
	MEM32(edi + 0x184u) = saved_time;
	ecx = MEM32(edi + 0x100u);
	if (ecx == 0u || MEM32(edi + 0x180u) <= MEM32(edi + 0x114u) + MEM32(edi + 0x110u) + ecx)
	{
		if ((MEM8(edi + 0xECu) & 0x10u) == 0u || MEM32(edi + 0x174u) != 0u)
		{
			g_esp = g_esp + 0x16Cu;
			return 1u;
		}
		g_esp = g_esp + 0x16Cu;
		return 0u;
	}
	MEM32(edi + 0x60u) = 0x7F7FFFFFu;
	MEM32(edi + 0x64u) = 0x7F7FFFFFu;
	MEM32(edi + 0x68u) = 0x7F7FFFFFu;
	MEM32(edi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(edi + 0x70u) = 0xFF7FFFFFu;
	MEM32(edi + 0x74u) = 0xFF7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(edi, edi, eax, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x16Cu;
	return 0u;
}

/* The vcBeamParticleSystem's draw callback: when it has live beams and its box is in view, queues
   vcBeamParticleSystemDraw for it. */
uint32_t vcBeamParticleSystemQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t zero = 0;
	uint32_t camera_2 = 0, draw_record = 0, draw_record_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_skip_cull = 0;
	double f0 = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
	saved_skip_cull = skip_cull;
	eax = vcObjectCacheHandle;
	handle_2 = handle;
	edi = 0u;
	if (handle_2 != eax)
	{
		if (handle_2 == edi || (handle_2 & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			eax = MEM32(ecx + 0x6Cu);
			ebp = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + eax);
			vcObjectCacheData = ebp;
		}
	}
	else
		ebp = vcObjectCacheData;
	stack = 0x7Fu;
	if (MEM32(ebp + 0x174u) == edi)
	{
		g_esp = g_esp + 0x78u;
		return eax;
	}
	camera_2 = camera;
	PlaneSetTransformInverse(frame + 0x18u, camera_2 + 0x90u, ebp, ebp + 0x24u);
	if (saved_skip_cull == edi)
	{
		BoxClassifyAgainstPlanes(frame + 0x18u, ebp + 0x60u, &eax, &ignored_2);
		if (eax == edi)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		zero = eax - 2u == 0u;
		stack = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(ebp + 0x60u, frame + 0x18u, frame, frame + 0xCu, &ignored, &edx);
	draw_record = ArrayAppendSlot(edx, camera_2, 1u);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = vcBeamParticleSystemDraw_VA;
	DrawRecord_object(draw_record_2) = handle_2;
	MEM32(draw_record_2 + 0x48u) = edi;
	ebx = frame + 0x18u;
	ecx = frame;
	f0 = x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) - FLOAT_AT(frame + 0x24u));
	Matrix4x4_xx_BITS(DrawRecord_transform_VA(draw_record_2)) = 0x3F800000u;
	Matrix4x4_xy_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	DrawRecord_depth(draw_record_2) = (float)f0;
	Matrix4x4_xz_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_xw_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_yx_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_yy_BITS(DrawRecord_transform_VA(draw_record_2)) = 0x3F800000u;
	Matrix4x4_yz_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_yw_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_zx_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_zy_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_zz_BITS(DrawRecord_transform_VA(draw_record_2)) = 0x3F800000u;
	Matrix4x4_zw_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_translation_x_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_translation_y_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_translation_z_BITS(DrawRecord_transform_VA(draw_record_2)) = edi;
	Matrix4x4_translation_w_BITS(DrawRecord_transform_VA(draw_record_2)) = 0x3F800000u;
	eax = MEM32(ebp + 0xC8u);
	vcObjectCacheResolve(&eax, &ignored_2);
	if (eax == edi)
		DrawRecord_sort_order(draw_record_2) = 0x32;
	else
		DrawRecord_sort_order(draw_record_2) = MEM32(eax + 0x40u);
	eax = MEM32(ebp + 0xC8u);
	DrawRecord_sort_handle(draw_record_2) = eax;
	MEM32(draw_record_2 + 0x54u) = stack;
	g_esp = g_esp + 0x78u;
	return eax;
}

/* Computes the box a beam particle system's beams can reach, from its emitter box, cone, speeds, life
   and acceleration, and puts it in the scene. */
uint32_t vcBeamParticleSystemComputeBounds(uint32_t eax)
{
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_6C = 0, stack_74 = 0, stack_78 = 0, stack_7C = 0, stack_80 = 0, stack_84 = 0, stack_88 = 0, stack_8C = 0;
	float stack = 0, stack_90 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax_2 = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			esi = eax_2;
		}
	}
	else
		esi = vcObjectCacheData;
	eax_2 = MEM32(esi + 0x178u);
	stack_8C = esi + 0xF4u;
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x68u;
		return eax_2;
	}
	eax_2 = MEM32(esi + 0x114u) + MEM32(esi + 0x110u);
	MEM32(frame + 0x34u) = eax_2;
	f0 = (double)(int32_t)MEM32(frame + 0x34u);
	if ((int32_t)eax_2 < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	MEMF(frame + 0x18u) = (float)x87_round(f0 * 0.001f);
	if (!(FLOAT_AT(esi + 0x12Cu) < 1.8e+02))
		stack_6C = 0x43340000u;
	else
		stack_6C = MEM32(esi + 0x12Cu);
	Matrix3x3MultiplyVectorTransposed(frame + 0x1Cu, esi, esi + 0xBCu, &ignored, &ignored_2);
	ebx = stack_8C;
	eax_2 = frame + 0x28u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF000000u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF000000u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF000000u));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	ebx = stack_8C;
	eax_2 = frame + 0x40u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3F000000u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3F000000u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3F000000u));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t2;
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
						MEM32(frame + 0xCu + ecx) = float_to_bits(stack_90);
					if (x87_float(stack_8C) > f4)
						f4 = x87_float(stack_8C);
					MEMF(frame + ecx) = (float)f4;
					f5 = x87_round(f4 + FLOAT_AT(frame + 0x40u + ecx));
					stack_90 = (float)f5;
					if (f5 > f4)
						MEM32(frame + ecx) = float_to_bits(stack_90);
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
	eax_2 = stack_74;
	MEM32(esi + 0x74u) = eax_2;
	MEMF(esi + 0x60u) = (float)x87_round(x87_float(stack_88) - f0);
	MEMF(esi + 0x64u) = (float)t3;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax_2, &ignored_3);
	g_esp = g_esp + 0x68u;
	return eax_2;
}

/* Sets the object a beam particle system draws its beams with (vcBeamParticleSystem.object), moving the
   references. */
void SceneObjectSetRefCountedObject(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, object_handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	object_handle_2 = object_handle;
	vcObjectAddRef(object_handle_2);
	vcObjectRelease(MEM32(esi + 0xC8u));
	MEM32(esi + 0xC8u) = object_handle_2;
}

/* Gives a beam particle system room for a number of beams (particle_capacity, a new array only when it
   changes), with every one free and its age at 0. */
void vcBeamParticleSystemSetCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, eax = 0, edx_2 = 0, esi = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			edx = vcClassByType(handle_2 >> 16);
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	count_2 = count;
	if (MEM32(esi + 0x170u) != count_2)
	{
		edx_2 = MEM32(esi + 0x178u);
		g_edx = edx_2;
		x86_call(crt_free, 0x001397E3u, 1, edx_2);
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(crt_calloc, 0x001397EEu, 2, count_2 + 1u, 0x4Cu);
		eax = g_eax;
		MEM32(esi + 0x170u) = count_2;
		MEM32(esi + 0x178u) = eax;
		vcBeamParticleSystemBuildFreeList(esi);
		MEM32(esi + 0x180u) = 0u;
		return;
	}
	if (MEM32(esi + 0x178u) == 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x0013980Cu, 2, count_2 + 1u, 0x4Cu);
		eax = g_eax;
		MEM32(esi + 0x178u) = eax;
	}
	vcBeamParticleSystemBuildFreeList(esi);
	MEM32(esi + 0x180u) = 0u;
}

/* Starts a beam particle system emitting again, counting and spawning from now: computes its bounds
   unless it keeps a fixed box and puts it in the update queue. */
void SceneObjectDeactivate(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0;
	uint8_t t1 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	edx = vcGameTime;
	ecx = MEM32(eax + 0xECu) & ~0x20u;
	MEM32(eax + 0xECu) = ecx;
	if ((ecx & 8u) == 0u)
	{
		MEM32(eax + 0x180u) = 0u;
		MEM32(eax + 0x184u) = edx;
		MEM32(eax + 0x188u) = edx;
	}
	else
	{
		MEM32(eax + 0xECu) = ecx | 0x1000u;
		if (MEM32(eax + 0x180u) == 0u)
		{
			MEM32(eax + 0x184u) = edx;
			MEM32(eax + 0x188u) = edx;
			edx = MEM32(eax + 0x28u);
			MEM32(eax + 0x18Cu) = MEM32(eax + 0x24u);
			MEM32(eax + 0x194u) = MEM32(eax + 0x2Cu);
			t1 = MEM8(eax + 0xECu) & 1u;
			MEM32(eax + 0x190u) = edx;
			if (t1 == 0u)
			{
				eax = handle_2;
				vcBeamParticleSystemComputeBounds(eax);
			}
			vcObjectReleaseLater(handle_2, 0u);
			return;
		}
	}
	edx = MEM32(eax + 0x28u);
	MEM32(eax + 0x18Cu) = MEM32(eax + 0x24u);
	MEM32(eax + 0x194u) = MEM32(eax + 0x2Cu);
	t1 = MEM8(eax + 0xECu) & 1u;
	MEM32(eax + 0x190u) = edx;
	if (t1 == 0u)
	{
		eax = handle_2;
		vcBeamParticleSystemComputeBounds(eax);
	}
	vcObjectReleaseLater(handle_2, 0u);
}

/* Stops a beam particle system from making new beams; those flying finish. */
void vcBeamParticleSystemStop(uint32_t handle)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0xECu) = MEM32(eax + 0xECu) | 0x20u;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
	{
		MEM32(0xECu) = MEM32(0xECu) | 0x20u;
		return;
	}
	vcObjectCacheHandle = handle_2;
	eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEM32(eax + 0xECu) = MEM32(eax + 0xECu) | 0x20u;
}

/* Restarts a beam particle system: frees every beam (vcBeamParticleSystemSetCount with the same
   capacity) and starts it (SceneObjectDeactivate). The weapons' set-up calls it. */
void SceneObjectRebuildBounds(uint32_t edx, uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			edx = (handle_2 & 0xFFFFu) * 0x4Cu;
			vcObjectCacheHandle = handle_2;
			eax = MEM32(edx + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	vcBeamParticleSystemSetCount(edx, handle_2, MEM32(eax + 0x170u));
	SceneObjectDeactivate(handle_2);
}

/* Gives a beam particle system the function it calls where one of its beams hits the scene and the word
   handed to it (the weapon); a beam whose call answers 0 ends. */
void vcBeamParticleSystemSetHitCallback(uint32_t handle, uint32_t hit_callback, uint32_t callback_data)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEM32(eax + 0x198u) = hit_callback;
		MEM32(eax + 0x19Cu) = callback_data;
		return;
	}
	if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
		eax = 0u;
	else
	{
		vcObjectCacheHandle = handle_2;
		eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
	}
	MEM32(eax + 0x198u) = hit_callback;
	MEM32(eax + 0x19Cu) = callback_data;
}

/* Fires one beam of a beam particle system from outside, at a position with a velocity
   (vcBeamParticleSystemNewParticle), and puts the system in the update queue. */
uint32_t vcBeamParticleSystemEmitParticle(uint32_t handle, uint32_t position, uint32_t velocity, uint32_t scale)
{
	uint32_t eax = 0, ecx = 0, edi = 0, handle_2 = 0, ignored = 0;
	uint32_t saved_position = 0;

	saved_position = position;
	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			edi = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			edi = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = edi;
		}
	}
	else
		edi = vcObjectCacheData;
	eax = saved_position;
	vcBeamParticleSystemNewParticle(edi, velocity, scale, &eax, &ignored);
	vcObjectReleaseLater(handle_2, 0u);
	return edi;
}

/* The vcBeamParticleSystem class copy: fills the new system from the given one (0x68 words), takes a
   reference on its object, clears its particles and counters and makes room for the same number
   (vcBeamParticleSystemSetCount), then copies the scene object part. */
uint32_t vcBeamParticleSystem_Copy(uint32_t handle, uint32_t source)
{
	uint32_t ebx = 0, ecx = 0, handle_2 = 0, particle_capacity = 0, vc_beam_particle_system = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			ebx = 0u;
		else
		{
			ecx = vcClassByType(handle_2 >> 16);
			vcObjectCacheHandle = handle_2;
			ebx = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
			vcObjectCacheData = ebx;
		}
	}
	else
		ebx = vcObjectCacheData;
	x86_rep_movs32(ebx, source, 0x68u);
	vcObjectAddRef(MEM32(ebx + 0xC8u));
	vc_beam_particle_system = source;
	MEM32(ebx + 0x198u) = 0u;
	MEM32(ebx + 0x19Cu) = 0u;
	MEM32(ebx + 0x17Cu) = 0u;
	MEM32(ebx + 0x178u) = 0u;
	MEM32(ebx + 0x170u) = 0u;
	MEM32(ebx + 0x174u) = 0u;
	MEM32(ebx + 0x180u) = 0u;
	particle_capacity = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system);
	vcBeamParticleSystemSetCount(particle_capacity, handle_2, particle_capacity);
	vcSceneObjectCopy(handle_2, vc_beam_particle_system);
	return ebx;
}

/* The vcBeamParticleSystem class load: reads its settings (a triple at +0xBC, the object it draws its
   beams with at +0xC8 through vcObjectLoad, the particle count, then words and triples from +0xEC to
   +0x164 and +0x11C), and makes room for that many particles (vcBeamParticleSystemSetCount). Hands back
   1. */
uint32_t vcBeamParticleSystem_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	MEM32(frame) = arg0;
	MEM32(frame + 4u) = arg1;
	MEM32(frame + 8u) = arg2;
	MEM32(frame + 0xCu) = arg3;
	MEM32(frame + 0x10u) = arg4;
	MEM32(frame + 0x14u) = arg5;
	MEM32(frame + 0x18u) = arg6;
	ebx = MEM32(frame + 0xCu);
	esi = MEM32(frame + 4u);
	ebp = ebx + 0xF4u;
	edi = ebx + 0x108u;
	FileReadTriples(esi, ebx + 0xBCu, 1u, &ignored, &ignored_2);
	eax = vcObjectLoad(esi);
	MEM32(ebx + 0xC8u) = eax;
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
	vcBeamParticleSystemSetCount(edx, MEM32(frame), MEM32(frame + 0xCu));
	g_esp = g_esp + 0x1Cu;
	return 1u;
}

/* The vcBeamParticleSystem class reload: skips the 12 bytes of its own settings, reloads the object it
   draws with (+0xC8) and sizes its particle array again. Hands back 1. */
uint32_t vcBeamParticleSystem_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t edx = 0, file_2 = 0, vc_beam_particle_system = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	vcFileSkip(file_2, 0xCu);
	vc_beam_particle_system = object;
	vcObjectReload(file_2, vcBeamParticleSystem_object(vc_beam_particle_system));
	edx = saved_handle;
	vcBeamParticleSystemSetCount(edx, edx, vcBeamParticleSystem_particle_capacity(vc_beam_particle_system));
	return 1u;
}

/* The vcBeamParticleSystem's moved callback: computes its bounds again
   (vcBeamParticleSystemComputeBounds) unless it keeps a fixed box. */
uint32_t vcBeamParticleSystemMoved(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		return vcBeamParticleSystemComputeBounds(eax);
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		return vcBeamParticleSystemComputeBounds(eax);
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	if ((MEM8(ecx + 0xECu) & 1u) != 0u)
		return eax;
	return vcBeamParticleSystemComputeBounds(eax);
}

/* Registers the vcBeamParticleSystem class (type 0x1E, file tag bps, room for 0x80 systems) with its
   callbacks, and its object type for the scene. */
void vcBeamParticleSystem_Register(uint32_t edx)
{
	uint32_t edi = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	x86_rep_stos32(frame, 0u, 0x17u);
	MEM32(frame + 0x30u) = 4u;
	MEM32(frame + 0x3Cu) = vcParticleSystem_Collect_VA;
	MEM32(frame + 0x54u) = vcBeamParticleSystem_GetSize_VA;
	MEM32(frame + 0x34u) = vcBeamParticleSystem_Create_VA;
	MEM32(frame + 0x4Cu) = vcBeamParticleSystem_Copy_VA;
	MEM32(frame + 0x38u) = vcBeamParticleSystem_Destroy_VA;
	MEM32(frame + 0x40u) = vcBeamParticleSystem_Load_VA;
	MEM32(frame + 0x44u) = vcBeamParticleSystem_Reload_VA;
	MEM32(frame + 0x50u) = vcBeamParticleSystem_InUse_VA;
	MEM32(frame) = 0x1Eu;
	edi = frame + 4u;
	x86_rep_movs32(edi, VcBeamParticleSystemText_VA, 5u);
	MEM8(edi + 0x14u) = MEM8(VcBeamParticleSystemText_VA + 0x14u);
	MEM32(frame + 0x24u) = 0x737062u;
	MEM32(frame + 0x28u) = 0u;
	vcRegisterClass(frame, 0x80u);
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	MEM32(frame + 0x7Cu) = ObjectCacheGetData_VA;
	MEM32(frame + 0x64u) = vcBeamParticleSystemQueueDraw_VA;
	MEM32(frame + 0x60u) = vcBeamParticleSystemMoved_VA;
	MEM32(frame + 0x6Cu) = 0u;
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
