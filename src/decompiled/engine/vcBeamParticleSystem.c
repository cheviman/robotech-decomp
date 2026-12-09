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
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x1A0u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00137B2Eu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x12u;
	object = esi;
	handle = saved_handle;
	MEM32(esi + 0xC8u) = 0u;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xC0u) = 0xC11CCCCDu;
	MEM32(esi + 0xC4u) = 0u;
	x86_call(vcSceneObjectInit_entry, 0x00137B5Bu, 3, handle, object, flags);
	MEM32(esi + 0x16Cu) = 0u;
	MEM32(esi + 0x11Cu) = 0u;
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x160u) = 0x3D4CCCCDu;
	MEM32(esi + 0x164u) = 0x3F800000u;
	MEM32(esi + 0x170u) = 0x32u;
	eax = esi;
	return eax;
}

/* The vcBeamParticleSystem class destroy: lets go of the object it draws with (+0xC8), frees its
   particle array (+0x178), takes it out of the scene and frees it. */
uint32_t vcBeamParticleSystem_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, object_2 = 0, particles = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, vc_beam_particle_system_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_beam_particle_system = object;
	object_2 = vcBeamParticleSystem_object(vc_beam_particle_system);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x00137BC1u, 1, object_2);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	particles = vcBeamParticleSystem_particles(vc_beam_particle_system);
	g_edx = edx;
	x86_call(crt_free, 0x00137BCDu, 1, particles);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = saved_handle;
	vc_beam_particle_system_3 = vc_beam_particle_system;
	handle = edx_2;
	g_edx = edx_2;
	x86_call(vcSceneObjectRemove_entry, 0x00137BD8u, 2, handle, vc_beam_particle_system_3);
	edx_2 = g_edx;
	vc_beam_particle_system_2 = vc_beam_particle_system;
	g_edx = edx_2;
	x86_call(crt_free, 0x00137BDEu, 1, vc_beam_particle_system_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The vcBeamParticleSystem size in bytes: 0x1EC and 0x4C for each of its particles (the room it has,
   +0x170), plus its object size when asked with the children. */
uint32_t vcBeamParticleSystem_GetSize(uint32_t object, uint32_t with_children)
{
	uint32_t eax = 0, esi = 0, object_2 = 0, vc_beam_particle_system = 0, what = 0, with_children_2 = 0;

	vc_beam_particle_system = object;
	with_children_2 = with_children;
	esi = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system) * 0x4Cu + 0x1ECu;
	if (with_children_2 == 0u)
	{
		eax = esi;
		return eax;
	}
	what = with_children_2;
	object_2 = vcBeamParticleSystem_object(vc_beam_particle_system);
	eax = x86_call(vcObjectGetSize_entry, 0x00137C39u, 2, object_2, what);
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
uint32_t vcBeamParticleSystemAimBeams(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t system, uint32_t position, uint32_t direction)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = system;
	MEM32(g_esp + 8u) = position;
	MEM32(g_esp + 0xCu) = direction;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x30u;
	eax = MEM32(ebp_2 + 8u);
	edx = MEM32(eax + 0x178u);
	if (edx == 0u)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	do
	{
		if ((MEM8(edx) & 4u) != 0u)
		{
			eax = MEM32(ebp_2 + 0xCu);
			esi_2 = edx + 4u;
			MEM32(esi_2) = MEM32(eax);
			MEM32(edx + 8u) = MEM32(eax + 4u);
			MEM32(edx + 0xCu) = MEM32(eax + 8u);
			eax = MEM32(ebp_2 + 0x10u);
			if (eax != 0u)
			{
				edi_2 = edx + 0x10u;
				MEM32(ebp_2 - 4u) = esi_2;
				MEM32(ebp_2 - 8u) = edi_2;
				MEM32(ebp_2 + 8u) = ebp_2 - 0x30u;
				ebx_2 = MEM32(ebp_2 - 8u);
				ecx = MEM32(ebp_2 - 4u);
				eax = MEM32(ebp_2 + 8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				MEM32(ebp_2 + 8u) = ebp_2 - 0x30u;
				ebx_2 = MEM32(ebp_2 + 8u);
				t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t4 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t5 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t3;
					MEMF(ebx_2 + 4u) = (float)t4;
					MEMF(ebx_2) = (float)t5;
					MEMF(ebp_2 - 0xCu) = (float)f0;
				}
				else
					MEMF(ebp_2 - 0xCu) = (float)f0;
				MEM32(ebp_2 - 0x18u) = MEM32(ebp_2 - 0xCu);
				MEM32(ebp_2 + 8u) = edx + 0x1Cu;
				ebx_2 = MEM32(ebp_2 + 8u);
				t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t7 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t8 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t9 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t7;
					MEMF(ebx_2 + 4u) = (float)t8;
					MEMF(ebx_2) = (float)t9;
					MEMF(ebp_2 - 0x10u) = (float)f0;
				}
				else
					MEMF(ebp_2 - 0x10u) = (float)f0;
				MEM32(ebp_2 - 0x1Cu) = MEM32(ebp_2 - 0x10u);
				ebx_2 = MEM32(ebp_2 + 0x10u);
				t10 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t10 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t11 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t12 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t13 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t11;
					MEMF(ebx_2 + 4u) = (float)t12;
					MEMF(ebx_2) = (float)t13;
					MEMF(ebp_2 - 0x20u) = (float)f0;
				}
				else
					MEMF(ebp_2 - 0x20u) = (float)f0;
				MEM32(ebp_2 - 0x14u) = 0x3D4CCCCDu;
				MEM32(ebp_2 + 8u) = ebp_2 - 0x30u;
				ebx_2 = MEM32(ebp_2 + 8u);
				ecx = MEM32(ebp_2 + 0x10u);
				eax = MEM32(ebp_2 + 0x10u);
				t14 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx_2 + 8u));
				t15 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx_2)) * FLOAT_AT(ebp_2 - 0x14u));
				t16 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx_2 + 4u)) * FLOAT_AT(ebp_2 - 0x14u));
				t17 = x87_round(t14 * FLOAT_AT(ebp_2 - 0x14u));
				t18 = x87_round(t15 + FLOAT_AT(ebx_2));
				t19 = x87_round(t16 + FLOAT_AT(ebx_2 + 4u));
				t20 = x87_round(t17 + FLOAT_AT(ebx_2 + 8u));
				MEMF(eax) = (float)t18;
				MEMF(eax + 4u) = (float)t19;
				MEMF(eax + 8u) = (float)t20;
				ebx_2 = MEM32(ebp_2 + 0x10u);
				t21 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0 = x87_round(t21 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t22 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t23 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t24 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t22;
					MEMF(ebx_2 + 4u) = (float)t23;
					MEMF(ebx_2) = (float)t24;
					MEMF(ebp_2 - 0x24u) = (float)f0;
				}
				else
					MEMF(ebp_2 - 0x24u) = (float)f0;
				MEM32(ebp_2 - 8u) = esi_2;
				MEM32(ebp_2 + 8u) = edi_2;
				ebx_2 = MEM32(ebp_2 + 0x10u);
				ecx = MEM32(ebp_2 - 8u);
				eax = MEM32(ebp_2 + 8u);
				t25 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x18u));
				t26 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x18u)) + FLOAT_AT(ecx));
				t27 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x18u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(t25 + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t26;
				MEMF(eax + 4u) = (float)t27;
				MEM32(ebp_2 + 8u) = edx + 0x1Cu;
				ebx_2 = MEM32(ebp_2 + 0x10u);
				eax = MEM32(ebp_2 + 8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x1Cu));
				t28 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x1Cu));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x1Cu));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t28;
			}
		}
		edx = MEM32(edx + 0x48u);
	} while (edx != 0u);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* The vcBeamParticleSystem class per-frame update (its in_use callback, given the time): spawns the
   particles that came due since the last time (the system's rate a second, for as long as it emits),
   then moves each live one, ages it and keeps its speed within its limit, and widens the system's box to
   hold them. Hands back 1 while it is alive, 0 when its life is over, or at once while it is paused. */
uint32_t vcBeamParticleSystem_InUse(uint32_t handle, uint32_t object, uint32_t time)
{
	uint8_t eax_2 = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, box = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, filter = 0, hit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, position = 0, position_2 = 0, ray = 0, result = 0, rotation = 0, rotation_2 = 0, scale = 0, time_2 = 0, vector = 0, vector_2 = 0, velocity = 0;
	uint32_t stack = 0, stack_174 = 0, stack_178 = 0, saved_time = 0, saved_handle = 0;
	uint8_t t1 = 0, t31 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0, ignored64 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t32 = 0, t33 = 0;

	g_esp = g_esp - 0x16Cu;
	saved_handle = handle;
	saved_time = time;
	edi = object;
	t1 = MEM8(edi + 0xECu) & 4u;
	MEM32(g_esp + 0x80u) = edi;
	if (t1 != 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x16Cu;
		return eax;
	}
	ecx = MEM32(edi + 0x180u);
	stack = edi + 0x18Cu;
	MEM32(g_esp + 0x40u) = edi + 0x24u;
	MEM32(edi + 0x180u) = ecx + 0x21u;
	MEM32(g_esp + 0x48u) = g_esp + 0x1Cu;
	ebx = MEM32(g_esp + 0x40u);
	ecx = stack;
	eax = MEM32(g_esp + 0x48u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round(FLOAT_AT(edi + 0x130u) * 30.30303f);
	MEM32(g_esp + 0x40u) = g_esp + 0x1Cu;
	MEMF(g_esp + 0x48u) = (float)f0;
	stack = g_esp + 0x1Cu;
	ebx = MEM32(g_esp + 0x40u);
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x48u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x48u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x48u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	MEM32(g_esp + 0x48u) = 0x3D072B02u;
	MEM32(g_esp + 0x40u) = edi + 0xBCu;
	stack = g_esp + 0x34u;
	ebx = MEM32(g_esp + 0x40u);
	eax = stack;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x48u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x48u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x48u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	ebx = MEM32(edi + 0xECu);
	if ((ebx & 0x30u) == 0u)
	{
		if ((ebx & 8u) == 0u)
		{
			time_2 = time;
			edx = time_2 - MEM32(edi + 0x188u);
			MEM32(g_esp + 0x88u) = edx;
			f0 = (double)(int32_t)MEM32(g_esp + 0x88u);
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
			esi = MEM32(g_esp + 0x88u);
		else
		{
			esi = x87_ftol(FLOAT_AT(edi + 0x104u));
			MEM32(edi + 0xECu) = ebx & ~0x1000u;
		}
		ebp = 0u;
		if ((int32_t)esi > 0)
		{
			MEM32(g_esp + 0x48u) = edi + 0x24u;
			MEM32(g_esp + 0xB0u) = g_esp + 0x8Cu;
			MEM32(g_esp + 0x58u) = g_esp + 0x4Cu;
			MEM32(g_esp + 0xBCu) = g_esp + 0xCu;
			MEM32(g_esp + 0x84u) = g_esp + 0x28u;
			ecx = g_esp + 0x28u;
			stack_174 = ecx;
			stack_178 = g_esp + 0x1Cu;
			MEM32(g_esp + 0x18u) = g_esp + 0x98u;
			do
			{
				g_ecx = ecx;
				x86_call(vcRandomSpread_entry, 0x00138385u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				MEMF(g_esp + 0x8Cu) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0xF4u)) * 0.5);
				g_ecx = ecx;
				x86_call(vcRandomSpread_entry, 0x0013839Du, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				MEMF(g_esp + 0x90u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0xF8u)) * 0.5);
				x86_call(vcRandomSpread_entry, 0x001383B5u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				MEMF(g_esp + 0x94u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0xFCu)) * 0.5);
				eax = MEM32(g_esp + 0x58u);
				ebx = MEM32(g_esp + 0x80u);
				ecx = MEM32(g_esp + 0xB0u);
				edx = MEM32(g_esp + 0x48u);
				f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t5 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				g_ecx = ecx;
				x86_call(vcRandomUnit_entry, 0x00138433u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				stack = float_to_bits((float)x87_round(f0_2 * 3.1415927f));
				g_ecx = ecx;
				x86_call(vcRandomSpread_entry, 0x00138442u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0x12Cu)) * 0.017453292f);
				MEMF(g_esp + 0x44u) = (float)f0_2;
				MEMF(g_esp + 0x40u) = (float)x87_sin(f0_2);
				x86_call(vcRandomSpread_entry, 0x0013845Du, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0x124u)) + FLOAT_AT(edi + 0x120u));
				MEMF(g_esp + 0xCu) = (float)x87_round(x87_round(x87_cos(x87_float(stack)) * FLOAT_AT(g_esp + 0x40u)) * f0_2);
				MEMF(g_esp + 0x10u) = (float)x87_round(x87_round(x87_sin(x87_float(stack)) * FLOAT_AT(g_esp + 0x40u)) * f0_2);
				MEMF(g_esp + 0x14u) = (float)x87_round(x87_cos(FLOAT_AT(g_esp + 0x44u)) * f0_2);
				eax = MEM32(g_esp + 0x84u);
				ebx = MEM32(g_esp + 0x80u);
				ecx = MEM32(g_esp + 0xBCu);
				t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
				t7 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
				t8 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
				t9 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t9;
				ebx = stack_178;
				ecx = stack_174;
				eax = MEM32(g_esp + 0x18u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t10 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t10;
				x86_call(vcRandomSpread_entry, 0x00138525u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				eax = g_esp + 0x4Cu;
				stack = float_to_bits((float)x87_round(x87_round(f0_2 * FLOAT_AT(edi + 0x10Cu)) + FLOAT_AT(edi + 0x108u)));
				ecx = stack;
				scale = ecx;
				velocity = g_esp + 0x98u;
				vcBeamParticleSystemNewParticle(edi, velocity, scale, &eax, &ecx);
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
		MEM32(g_esp + 0x68u) = 0x7F7FFFFFu;
		MEM32(g_esp + 0x6Cu) = 0x7F7FFFFFu;
		MEM32(g_esp + 0x70u) = 0x7F7FFFFFu;
		MEM32(g_esp + 0x74u) = 0xFF7FFFFFu;
		MEM32(g_esp + 0x78u) = 0xFF7FFFFFu;
		MEM32(g_esp + 0x7Cu) = 0xFF7FFFFFu;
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
				MEM32(g_esp + 0x40u) = 0u;
				stack_178 = ecx;
				ebx = stack_178;
				t11 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
				MEMF(g_esp + 0x48u) = (float)x87_round(sqrt(x87_round(t11 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
				if (!(FLOAT_AT(g_esp + 0x48u) > 0.0f))
					MEM32(g_esp + 0xB0u) = 0x3D072B02u;
				else
					MEMF(g_esp + 0xB0u) = (float)x87_round(FLOAT_AT(g_esp + 0x48u) * 0.033f);
				f0 = x87_round(FLOAT_AT(g_esp + 0xB0u) + FLOAT_AT(esi + 0x44u));
				MEMF(esi + 0x44u) = (float)f0;
				if (f0 > FLOAT_AT(edi + 0x160u))
				{
					f0 = x87_round(f0 - FLOAT_AT(edi + 0x160u));
					MEM32(esi + 0x44u) = MEM32(edi + 0x160u);
					eax = MEM32(esi);
					vector = ecx;
					MEMF(g_esp + 0x40u) = (float)f0;
					result = g_esp + 0x118u;
					MEM32(esi) = eax & ~4u;
					Vector3NormalizeReturnLength(result, vector, &ignored, &ignored64);
					eax = esi + 4u;
					f0 = x87_round(FLOAT_AT(g_esp + 0x40u) - FLOAT_AT(g_esp + 0xB0u));
					MEM32(g_esp + 0x84u) = g_esp + 0x118u;
					stack_178 = float_to_bits((float)f0);
					MEM32(g_esp + 0x18u) = eax;
					stack_174 = eax;
					ebx = MEM32(g_esp + 0x84u);
					ecx = MEM32(g_esp + 0x18u);
					eax = stack_174;
					t12 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178));
					t13 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
					t14 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t12 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t13;
					MEMF(eax + 4u) = (float)t14;
				}
				MEMF(esi + 0x40u) = (float)x87_round(x87_round(FLOAT_AT(g_esp + 0xB0u) - FLOAT_AT(g_esp + 0x40u)) + FLOAT_AT(esi + 0x40u));
			}
			ecx = MEM32(esi + 0x30u) - 0x21u;
			MEM32(esi + 0x30u) = ecx;
			if ((int32_t)ecx > 0)
			{
				ebp = esi + 4u;
				MEM32(g_esp + 0xA4u) = MEM32(esi + 4u);
				MEM32(g_esp + 0xA8u) = MEM32(esi + 8u);
				MEM32(g_esp + 0xACu) = MEM32(esi + 0xCu);
				if ((MEM8(esi) & 4u) == 0u)
				{
					stack_174 = g_esp + 0x34u;
					edx = esi + 0x1Cu;
					MEM32(g_esp + 0x18u) = edx;
					stack_178 = edx;
					ebx = MEM32(g_esp + 0x18u);
					ecx = stack_174;
					eax = stack_178;
					f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
					t15 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t15;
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
					MEM32(g_esp + 0xBCu) = 0x3D072B02u;
					MEM32(g_esp + 0x18u) = edx;
					stack_174 = ebp;
					stack_178 = ebp;
					ebx = MEM32(g_esp + 0x18u);
					ecx = stack_174;
					eax = stack_178;
					t16 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0xBCu));
					t17 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0xBCu)) + FLOAT_AT(ecx));
					t18 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0xBCu)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t16 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t17;
					MEMF(eax + 4u) = (float)t18;
				}
				ebp = esi + 0x1Cu;
				vector = ebp;
				result = g_esp + 0x5Cu;
				Vector3NormalizeReturnLength(result, vector, &ignored, &ignored64);
				ecx = MEM32(esi + 0x40u);
				MEM32(g_esp + 0x18u) = g_esp + 0x5Cu;
				edx = esi + 4u;
				MEM32(g_esp + 0x108u) = ecx;
				stack_174 = edx;
				stack_178 = esi + 0x10u;
				ebx = MEM32(g_esp + 0x18u);
				ecx = stack_174;
				eax = stack_178;
				t19 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x108u));
				t20 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x108u)) + FLOAT_AT(ecx));
				t21 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x108u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(t19 + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t20;
				MEMF(eax + 4u) = (float)t21;
				if ((MEM8(esi) & 1u) != 0u)
				{
					ecx = MEM32(esi + 8u);
					MEM32(g_esp + 0xC0u) = 0u;
					MEM32(g_esp + 0xC4u) = 0u;
					MEM32(g_esp + 0xC8u) = 0u;
					MEM32(g_esp + 0xCCu) = 0u;
					MEM32(g_esp + 0xD0u) = 0u;
					MEM32(g_esp + 0xD4u) = 0u;
					MEM32(g_esp + 0xD8u) = 0u;
					MEM32(g_esp + 0xDCu) = 0u;
					MEM32(g_esp + 0xE0u) = 0u;
					MEM32(g_esp + 0xE4u) = 0u;
					MEM32(g_esp + 0xE8u) = 0u;
					MEM32(g_esp + 0x4Cu) = MEM32(edx);
					eax = MEM32(esi + 0xCu);
					MEM32(g_esp + 0x50u) = ecx;
					ecx = MEM32(esi + 0x40u);
					MEM32(g_esp + 0x54u) = eax;
					MEM32(g_esp + 0x80u) = ecx;
					stack_178 = g_esp + 0xA4u;
					stack_174 = edx;
					ebx = stack_174;
					ecx = stack_178;
					f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
					if (x87_float(stack) > FLOAT_AT(esi + 0x40u))
					{
						f0 = x87_round(x87_float(stack) - FLOAT_AT(esi + 0x40u));
						MEM32(g_esp + 0x84u) = g_esp + 0x5Cu;
						stack_178 = float_to_bits((float)-f0);
						MEM32(g_esp + 0x18u) = g_esp + 0x4Cu;
						stack_174 = g_esp + 0x4Cu;
						ebx = MEM32(g_esp + 0x84u);
						ecx = MEM32(g_esp + 0x18u);
						eax = stack_174;
						t22 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178));
						t23 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
						t24 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t22 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t23;
						MEMF(eax + 4u) = (float)t24;
						MEM32(g_esp + 0x80u) = stack;
					}
					eax = MEM32(g_esp + 0x50u);
					ecx = MEM32(g_esp + 0x54u);
					MEM32(g_esp + 0xECu) = MEM32(g_esp + 0x4Cu);
					edx = MEM32(g_esp + 0x5Cu);
					MEM32(g_esp + 0xF0u) = eax;
					eax = MEM32(g_esp + 0x60u);
					MEM32(g_esp + 0xF8u) = edx;
					edx = MEM32(g_esp + 0x80u);
					MEM32(g_esp + 0xFCu) = eax;
					eax = MEM32(edi + 0x168u);
					MEM32(g_esp + 0x104u) = edx;
					MEM32(g_esp + 0xF4u) = ecx;
					ecx = MEM32(g_esp + 0x64u);
					hit = g_esp + 0xC0u;
					MEM32(g_esp + 0xC0u) = eax;
					MEM32(g_esp + 0x100u) = ecx;
					filter = 0u;
					ray = g_esp + 0xECu;
					MEM32(g_esp + 0xC8u) = MEM32(edi + 0x16Cu);
					SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
					if (eax != 0u && FLOAT_AT(g_esp + 0xD0u) > 0.0001f)
					{
						edx = MEM32(esi + 0x20u);
						eax = MEM32(esi + 0x24u);
						MEM32(g_esp + 0x98u) = MEM32(ebp);
						ecx = g_esp + 0x98u;
						vector_2 = ecx;
						MEM32(g_esp + 0x9Cu) = edx;
						MEM32(g_esp + 0xA0u) = eax;
						VectorNormalize(ecx, vector_2, &ignored_2, &ebx, &ebp, &f0_2);
						MEMF(g_esp + 0x44u) = (float)f0_2;
						MEM32(g_esp + 0xB8u) = 0xBF800000u;
						stack_174 = g_esp + 0x98u;
						stack_178 = g_esp + 0x98u;
						ebx = stack_174;
						eax = stack_178;
						f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0xB8u));
						t25 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0xB8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0xB8u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t25;
						edx = MEM32(g_esp + 0xD8u);
						eax = MEM32(g_esp + 0xDCu);
						MEM32(g_esp + 0x8Cu) = MEM32(g_esp + 0xD4u);
						MEM32(g_esp + 0x90u) = edx;
						MEM32(g_esp + 0x94u) = eax;
						stack_178 = g_esp + 0x8Cu;
						stack_174 = g_esp + 0x98u;
						ebx = stack_174;
						ecx = stack_178;
						t26 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
						MEMF(g_esp + 0x88u) = (float)x87_round(t26 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
						eax_2 = (uint8_t)MEM32(edi + 0xECu);
						if ((eax_2 & 2u) != 0u)
						{
							if ((eax_2 & 0x40u) != 0u)
							{
								f0 = FLOAT_AT(g_esp + 0x44u);
								ecx = 0u;
								MEM32(g_esp + 0x124u) = 0u;
								MEM32(g_esp + 0x128u) = 0u;
								MEM32(g_esp + 0x12Cu) = 0u;
								MEM32(g_esp + 0x130u) = 0u;
								MEM32(g_esp + 0x134u) = 0u;
								MEM32(g_esp + 0x138u) = 0u;
								MEM32(g_esp + 0x13Cu) = 0u;
								MEM32(g_esp + 0x140u) = 0u;
								MEM32(g_esp + 0x144u) = 0u;
								MEM32(g_esp + 0x148u) = 0u;
								MEM32(g_esp + 0x14Cu) = 0u;
								if (!(f0 > 0.0f))
									MEM32(g_esp + 0x58u) = 0x3D072B02u;
								else
									MEMF(g_esp + 0x58u) = (float)x87_round(FLOAT_AT(g_esp + 0x44u) * 0.033f);
								edx = MEM32(esi + 0x14u);
								MEM32(g_esp + 0x150u) = MEM32(esi + 0x10u);
								eax = MEM32(esi + 0x18u);
								MEM32(g_esp + 0x154u) = edx;
								MEM32(g_esp + 0x158u) = eax;
								MEM32(g_esp + 0xB4u) = 0xBF800000u;
								stack_174 = g_esp + 0x5Cu;
								stack_178 = g_esp + 0x15Cu;
								ebx = stack_174;
								eax = stack_178;
								f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0xB4u));
								t27 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0xB4u));
								MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0xB4u));
								MEMF(eax + 4u) = (float)f1;
								MEMF(eax + 8u) = (float)t27;
								f0 = x87_round(FLOAT_AT(g_esp + 0x80u) - FLOAT_AT(g_esp + 0xD0u));
								eax = MEM32(edi + 0x16Cu);
								MEM32(g_esp + 0x124u) = MEM32(edi + 0x168u);
								f0 = x87_round(f0 - FLOAT_AT(g_esp + 0x58u));
								hit = g_esp + 0x124u;
								MEM32(g_esp + 0x12Cu) = eax;
								filter = ecx;
								MEMF(g_esp + 0x168u) = (float)f0;
								ray = g_esp + 0x150u;
								SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
								if (eax == 0u)
									f0 = x87_round(FLOAT_AT(g_esp + 0x80u) - FLOAT_AT(g_esp + 0xD0u));
								else
									f0 = FLOAT_AT(g_esp + 0x134u);
								MEMF(g_esp + 0x44u) = (float)x87_round(f0 - FLOAT_AT(g_esp + 0x58u));
								if (x87_round(FLOAT_AT(g_esp + 0x58u) * 1.2f) <= FLOAT_AT(g_esp + 0x44u))
								{
									stack_178 = float_to_bits((float)-FLOAT_AT(g_esp + 0x44u));
									MEM32(g_esp + 0x84u) = g_esp + 0x5Cu;
									MEM32(g_esp + 0x18u) = esi + 0x10u;
									stack_174 = g_esp + 0x10Cu;
									ebx = MEM32(g_esp + 0x84u);
									ecx = MEM32(g_esp + 0x18u);
									eax = stack_174;
									t28 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_178));
									t29 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_178)) + FLOAT_AT(ecx));
									t30 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_178)) + FLOAT_AT(ecx + 4u));
									MEMF(eax + 8u) = (float)x87_round(t28 + FLOAT_AT(ecx + 8u));
									MEMF(eax) = (float)t29;
									MEMF(eax + 4u) = (float)t30;
									scale = MEM32(esi + 0x28u);
									velocity = ebp;
									eax = g_esp + 0x10Cu;
									vcBeamParticleSystemNewParticle(edi, velocity, scale, &eax, &ignored);
									if (eax != 0u)
									{
										edx = MEM32(g_esp + 0x44u);
										MEM32(eax) = MEM32(eax) & ~4u;
										MEM32(eax + 0x30u) = MEM32(esi + 0x30u);
										MEM32(eax + 0x40u) = edx;
									}
								}
							}
							ecx = MEM32(g_esp + 0xE0u);
							edx = MEM32(g_esp + 0xE4u);
							MEM32(esi + 0x40u) = MEM32(g_esp + 0xD0u);
							MEM32(esi + 0x18u) = MEM32(g_esp + 0xE8u);
							t31 = MEM8(esi) & 4u;
							MEM32(esi + 0x10u) = ecx;
							MEM32(esi + 0x14u) = edx;
							if (t31 == 0u && FLOAT_AT(g_esp + 0xD0u) < FLOAT_AT(g_esp + 0x58u))
								MEM32(esi + 0x30u) = 0u;
						}
						eax = MEM32(edi + 0x198u);
						if (eax != 0u)
						{
							arg5 = MEM32(edi + 0x19Cu);
							arg4 = MEM32(g_esp + 0x88u);
							arg3 = g_esp + 0x8Cu;
							arg2 = g_esp + 0xE0u;
							arg1 = g_esp + 0xC0u;
							arg0 = saved_handle;
							eax = x86_icall(eax, 0x00138E4Du, 0x00138E4Fu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
							if (eax == 0u)
								MEM32(esi + 0x30u) = eax;
						}
					}
				}
				eax = MEM32(edi + 0xECu);
				if ((eax & 1u) != 0u)
				{
					if ((eax & 2u) != 0u)
					{
						ecx = esi + 4u;
						edx = g_esp + 0x68u;
						BoxAddPoint(eax, ecx, edx);
					}
					ecx = esi + 0x10u;
					edx = g_esp + 0x68u;
					BoxAddPoint(eax, ecx, edx);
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
		MEM32(g_esp + 0xB4u) = g_esp;
		MEMF(g_esp) = (float)f0;
		MEM32(g_esp + 0xB8u) = g_esp + 0x68u;
		MEMF(g_esp + 4u) = (float)f0;
		MEM32(g_esp + 0x88u) = g_esp + 0x68u;
		MEMF(g_esp + 8u) = (float)f0;
		ebx = MEM32(g_esp + 0xB8u);
		ecx = MEM32(g_esp + 0xB4u);
		eax = MEM32(g_esp + 0x88u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t32 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t32;
		MEM32(g_esp + 0xB4u) = g_esp;
		MEM32(g_esp + 0xB8u) = g_esp + 0x74u;
		MEM32(g_esp + 0x88u) = g_esp + 0x74u;
		ebx = MEM32(g_esp + 0xB8u);
		ecx = MEM32(g_esp + 0xB4u);
		eax = MEM32(g_esp + 0x88u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t33 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t33;
		esi = edi + 0x24u;
		position_2 = esi;
		rotation = edi;
		box = g_esp + 0x68u;
		result = edi + 0x60u;
		BoundingBoxTransformToLocal(result, box, rotation, position_2);
		position = esi;
		rotation_2 = edi;
		object_2 = edi;
		SceneObjectInsertBoundsAndHitBounds(object_2, rotation_2, position, &ignored_2, &ignored_3);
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
			eax = 1u;
			g_esp = g_esp + 0x16Cu;
			return eax;
		}
		eax = 0u;
		g_esp = g_esp + 0x16Cu;
		return eax;
	}
	position = eax;
	MEM32(edi + 0x60u) = 0x7F7FFFFFu;
	MEM32(edi + 0x64u) = 0x7F7FFFFFu;
	MEM32(edi + 0x68u) = 0x7F7FFFFFu;
	rotation_2 = edi;
	object_2 = edi;
	MEM32(edi + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(edi + 0x70u) = 0xFF7FFFFFu;
	MEM32(edi + 0x74u) = 0xFF7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(object_2, rotation_2, position, &ignored_2, &ignored_3);
	eax = 0u;
	g_esp = g_esp + 0x16Cu;
	return eax;
}

/* The vcBeamParticleSystem's draw callback: when it has live beams and its box is in view, queues
   vcBeamParticleSystemDraw for it. */
uint32_t vcBeamParticleSystemQueueDraw(uint32_t handle, uint32_t camera, uint32_t skip_cull)
{
	uint32_t zero = 0;
	uint32_t box = 0, box_2 = 0, camera_2 = 0, camera_3 = 0, corner_a = 0, corner_b = 0, direction = 0, draw_record = 0, draw_record_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, list_index = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, rotation = 0;
	uint32_t stack_7C = 0, stack = 0, stack_84 = 0, stack_88 = 0, saved_skip_cull = 0;
	double f0 = 0, t1 = 0;

	g_esp = g_esp - 0x78u;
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
	stack_88 = 0x7Fu;
	if (MEM32(ebp + 0x174u) == edi)
	{
		g_esp = g_esp + 0x78u;
		return eax;
	}
	camera_2 = camera;
	position = ebp + 0x24u;
	rotation = ebp;
	planes = camera_2 + 0x90u;
	new_planes = g_esp + 0x18u;
	PlaneSetTransformInverse(new_planes, planes, rotation, position);
	if (saved_skip_cull == edi)
	{
		box = ebp + 0x60u;
		planes_2 = g_esp + 0x18u;
		BoxClassifyAgainstPlanes(planes_2, box, &eax, &ignored_2);
		if (eax == edi)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		zero = eax - 2u == 0u;
		stack_88 = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	corner_b = g_esp + 0xCu;
	stack = g_esp + 0x18u;
	corner_a = g_esp;
	direction = g_esp + 0x18u;
	box_2 = ebp + 0x60u;
	BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &edx);
	list_index = 1u;
	camera_3 = camera_2;
	draw_record = ArrayAppendSlot(edx, camera_3, list_index);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = 0x144110u;
	DrawRecord_object(draw_record_2) = handle_2;
	MEM32(draw_record_2 + 0x48u) = edi;
	stack_7C = g_esp;
	ebx = stack;
	ecx = stack_7C;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_84 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_round(x87_float(stack_84) - FLOAT_AT(g_esp + 0x24u));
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
	MEM32(draw_record_2 + 0x54u) = stack_88;
	g_esp = g_esp + 0x78u;
	return eax;
}

/* Computes the box a beam particle system's beams can reach, from its emitter box, cone, speeds, life
   and acceleration, and puts it in the scene. */
void vcBeamParticleSystemComputeBounds(uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t eax = *p_eax;
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object = 0, out = 0, position = 0, rotation = 0, vector = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, f4 = 0, f5 = 0, f6 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x90u;
	t1 = vcObjectCacheHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	if (eax != t1)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			esi_2 = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax_2 = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			esi_2 = eax_2;
		}
	}
	else
		esi_2 = vcObjectCacheData;
	eax_2 = MEM32(esi_2 + 0x178u);
	MEM32(g_esp + 0x10u) = esi_2 + 0xF4u;
	if (eax_2 != 0u)
	{
		eax_2 = MEM32(esi_2 + 0x114u) + MEM32(esi_2 + 0x110u);
		MEM32(g_esp + 0x68u) = eax_2;
		f0 = (double)(int32_t)MEM32(g_esp + 0x68u);
		if ((int32_t)eax_2 < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0x4Cu) = (float)x87_round(f0 * 0.001f);
		if (!(FLOAT_AT(esi_2 + 0x12Cu) < 1.8e+02))
			MEM32(g_esp + 0x30u) = 0x43340000u;
		else
			MEM32(g_esp + 0x30u) = MEM32(esi_2 + 0x12Cu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0xBCu;
		eax_2 = g_esp + 0x54u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax_2;
		out = MEM32(g_esp);
		matrix = MEM32(g_esp + 4u);
		vector = MEM32(g_esp + 8u);
		Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &ignored, &ignored_2);
		ecx = g_esp + 0x68u;
		g_esp = g_esp + 0xCu;
		MEM32(g_esp + 0xCu) = 0xBF000000u;
		MEM32(g_esp + 0x2Cu) = ecx;
		ebx_2 = MEM32(g_esp + 0x10u);
		eax_2 = MEM32(g_esp + 0x2Cu);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0xCu));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0xCu));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0xCu));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t2;
		MEM32(g_esp + 0x2Cu) = 0x3F000000u;
		MEM32(g_esp + 0xCu) = g_esp + 0x74u;
		ebx_2 = MEM32(g_esp + 0x10u);
		eax_2 = MEM32(g_esp + 0xCu);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x2Cu));
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x2Cu));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x2Cu));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t3;
		f0 = 0.0f;
		ecx = MEM32(g_esp + 0x60u);
		f1 = x87_round(FLOAT_AT(g_esp + 0x30u) + 45.0);
		edx = MEM32(g_esp + 0x64u);
		MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x5Cu);
		eax_2 = MEM32(g_esp + 0x74u);
		MEMF(g_esp + 0x2Cu) = (float)f1;
		MEM32(g_esp + 0x18u) = ecx;
		ecx = MEM32(g_esp + 0x78u);
		MEM32(g_esp + 0x1Cu) = edx;
		edx = MEM32(g_esp + 0x7Cu);
		MEM32(g_esp + 0x20u) = eax_2;
		MEM32(g_esp + 0x24u) = ecx;
		MEM32(g_esp + 0x28u) = edx;
		do
		{
			if (f0 > FLOAT_AT(g_esp + 0x2Cu))
				break;
			if (!(f0 < FLOAT_AT(g_esp + 0x30u)))
				f1 = FLOAT_AT(g_esp + 0x30u);
			else
				f1 = f0;
			f1 = x87_round(f1 * 0.017453292f);
			MEMD(g_esp + 0x68u) = f1;
			f1 = x87_sin(f1);
			f2 = 0.0f;
			MEMF(g_esp + 0x90u) = (float)x87_round(FLOAT_AT(esi_2 + 0x120u) + FLOAT_AT(esi_2 + 0x124u));
			MEMF(g_esp + 0x68u) = (float)x87_cos(MEMD(g_esp + 0x68u));
			do
			{
				f3 = FLOAT_AT(g_esp + 0x90u);
				f4 = x87_round(f2 * 0.017453292f);
				MEMF(g_esp + 0x94u) = (float)x87_round(x87_cos(f4) * f1);
				MEMF(g_esp + 0x80u) = (float)x87_round(x87_sin(f4) * f1);
				for (;;)
				{
					ecx = 0u;
					MEMF(g_esp + 0x84u) = (float)x87_round(FLOAT_AT(g_esp + 0x94u) * f3);
					MEMF(g_esp + 0x88u) = (float)x87_round(FLOAT_AT(g_esp + 0x80u) * f3);
					MEMF(g_esp + 0x8Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x68u) * f3);
					do
					{
						MEMF(g_esp + 0x10u) = (float)x87_round(x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x4Cu) * FLOAT_AT(g_esp + ecx + 0x50u)) * 0.5) + FLOAT_AT(g_esp + ecx + 0x84u)) * FLOAT_AT(g_esp + 0x4Cu));
						f4 = 0.0f;
						if (FLOAT_AT(g_esp + ecx + 0x50u) > 0.0001f || FLOAT_AT(g_esp + ecx + 0x50u) < -0.0001f)
						{
							f5 = -x87_round(FLOAT_AT(g_esp + ecx + 0x84u) / FLOAT_AT(g_esp + ecx + 0x50u));
							MEMF(g_esp + 0xCu) = (float)f5;
							if (f5 > 0.0f && FLOAT_AT(g_esp + 0xCu) < FLOAT_AT(g_esp + 0x4Cu))
								f4 = x87_round(x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0xCu) * FLOAT_AT(g_esp + ecx + 0x50u)) * 0.5) + FLOAT_AT(g_esp + ecx + 0x84u)) * FLOAT_AT(g_esp + 0xCu));
						}
						if (!(FLOAT_AT(g_esp + 0x10u) < f4))
							f5 = f4;
						else
							f5 = FLOAT_AT(g_esp + 0x10u);
						MEMF(g_esp + ecx + 0x40u) = (float)f5;
						f6 = x87_round(f5 + FLOAT_AT(g_esp + ecx + 0x5Cu));
						MEMF(g_esp + 0xCu) = (float)f6;
						if (f6 < f5)
							MEM32(g_esp + ecx + 0x40u) = MEM32(g_esp + 0xCu);
						if (FLOAT_AT(g_esp + 0x10u) > f4)
							f4 = FLOAT_AT(g_esp + 0x10u);
						MEMF(g_esp + ecx + 0x34u) = (float)f4;
						f5 = x87_round(f4 + FLOAT_AT(g_esp + ecx + 0x74u));
						MEMF(g_esp + 0xCu) = (float)f5;
						if (f5 > f4)
							MEM32(g_esp + ecx + 0x34u) = MEM32(g_esp + 0xCu);
						ecx += 4u;
					} while ((int32_t)ecx < 0xC);
					if (FLOAT_AT(g_esp + 0x40u) < FLOAT_AT(g_esp + 0x14u))
						MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x40u);
					if (FLOAT_AT(g_esp + 0x44u) < FLOAT_AT(g_esp + 0x18u))
						MEM32(g_esp + 0x18u) = MEM32(g_esp + 0x44u);
					if (FLOAT_AT(g_esp + 0x48u) < FLOAT_AT(g_esp + 0x1Cu))
						MEM32(g_esp + 0x1Cu) = MEM32(g_esp + 0x48u);
					if (FLOAT_AT(g_esp + 0x40u) > FLOAT_AT(g_esp + 0x20u))
						MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x40u);
					if (FLOAT_AT(g_esp + 0x44u) > FLOAT_AT(g_esp + 0x24u))
						MEM32(g_esp + 0x24u) = MEM32(g_esp + 0x44u);
					if (FLOAT_AT(g_esp + 0x48u) > FLOAT_AT(g_esp + 0x28u))
						MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x48u);
					if (FLOAT_AT(g_esp + 0x34u) < FLOAT_AT(g_esp + 0x14u))
						MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x34u);
					if (FLOAT_AT(g_esp + 0x38u) < FLOAT_AT(g_esp + 0x18u))
						MEM32(g_esp + 0x18u) = MEM32(g_esp + 0x38u);
					if (FLOAT_AT(g_esp + 0x3Cu) < FLOAT_AT(g_esp + 0x1Cu))
						MEM32(g_esp + 0x1Cu) = MEM32(g_esp + 0x3Cu);
					if (FLOAT_AT(g_esp + 0x34u) > FLOAT_AT(g_esp + 0x20u))
						MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x34u);
					if (FLOAT_AT(g_esp + 0x38u) > FLOAT_AT(g_esp + 0x24u))
						MEM32(g_esp + 0x24u) = MEM32(g_esp + 0x38u);
					if (FLOAT_AT(g_esp + 0x3Cu) > FLOAT_AT(g_esp + 0x28u))
						MEM32(g_esp + 0x28u) = MEM32(g_esp + 0x3Cu);
					if (!(FLOAT_AT(esi_2 + 0x124u) > 0.0f) || !(f3 > FLOAT_AT(esi_2 + 0x120u)))
						break;
					f3 = x87_round(FLOAT_AT(esi_2 + 0x120u) - FLOAT_AT(esi_2 + 0x124u));
				}
				f2 = x87_round(f2 + 9e+01);
			} while (f2 < 3.6e+02);
			f0 = x87_round(f0 + 45.0);
		} while (f0 <= 1.8e+02);
		f0 = x87_round(FLOAT_AT(esi_2 + 0x10Cu) + FLOAT_AT(esi_2 + 0x108u));
		f1 = x87_round(FLOAT_AT(g_esp + 0x14u) - f0);
		f2 = x87_round(FLOAT_AT(g_esp + 0x18u) - f0);
		MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x1Cu) - f0);
		MEM32(esi_2 + 0x68u) = MEM32(g_esp + 0x1Cu);
		MEMF(g_esp + 0x20u) = (float)x87_round(f0 + FLOAT_AT(g_esp + 0x20u));
		MEM32(esi_2 + 0x6Cu) = MEM32(g_esp + 0x20u);
		f3 = x87_round(f0 + FLOAT_AT(g_esp + 0x24u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		MEMF(g_esp + 0x2Cu) = (float)f3;
		edx = MEM32(g_esp + 0x2Cu);
		t4 = f2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		f2 = x87_round(f0 + FLOAT_AT(g_esp + 0x34u));
		MEM32(esi_2 + 0x70u) = edx;
		MEMF(g_esp + 0x34u) = (float)f2;
		eax_2 = MEM32(g_esp + 0x34u);
		MEM32(esi_2 + 0x74u) = eax_2;
		MEMF(esi_2 + 0x60u) = (float)f1;
		MEMF(esi_2 + 0x64u) = (float)t4;
		object = MEM32(g_esp);
		rotation = MEM32(g_esp + 4u);
		position = MEM32(g_esp + 8u);
		SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &eax_2, &ignored_3);
		g_esp = g_esp + 0xCu;
	}
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax_2;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Sets the object a beam particle system draws its beams with (vcBeamParticleSystem.object), moving the
   references. */
void SceneObjectSetRefCountedObject(uint32_t handle, uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle_2 = 0;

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
	handle = object_handle_2;
	x86_call(vcObjectAddRef_entry, 0x00139765u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = MEM32(esi + 0xC8u);
	x86_call(vcObjectRelease_entry, 0x00139771u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	MEM32(esi + 0xC8u) = object_handle_2;
}

/* Gives a beam particle system room for a number of beams (particle_capacity, a new array only when it
   changes), with every one free and its age at 0. */
void vcBeamParticleSystemSetCount(uint32_t edx, uint32_t handle, uint32_t count)
{
	uint32_t count_2 = 0, count_3 = 0, eax = 0, edx_2 = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;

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
		ptr = edx_2;
		g_edx = edx_2;
		x86_call(crt_free, 0x001397E3u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		size = 0x4Cu;
		count_3 = count_2 + 1u;
		g_edx = edx_2;
		x86_call(crt_calloc, 0x001397EEu, 2, count_3, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		MEM32(esi + 0x170u) = count_2;
		MEM32(esi + 0x178u) = eax;
		vcBeamParticleSystemBuildFreeList(esi);
		MEM32(esi + 0x180u) = 0u;
		return;
	}
	if (MEM32(esi + 0x178u) == 0u)
	{
		size = 0x4Cu;
		count_3 = count_2 + 1u;
		g_edx = edx;
		x86_call(crt_calloc, 0x0013980Cu, 2, count_3, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x178u) = eax;
	}
	vcBeamParticleSystemBuildFreeList(esi);
	MEM32(esi + 0x180u) = 0u;
}

/* Starts a beam particle system emitting again, counting and spawning from now: computes its bounds
   unless it keeps a fixed box and puts it in the update queue. */
void SceneObjectDeactivate(uint32_t handle, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t check = 0, eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint8_t t1 = 0;

	esi = handle;
	if (esi != vcObjectCacheHandle)
	{
		if (esi == 0u || (esi & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			ecx = vcClassByType(esi >> 16);
			vcObjectCacheHandle = esi;
			eax = MEM32((esi & 0xFFFFu) * 0x4Cu + MEM32(ecx + 0x6Cu));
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
				eax = esi;
				vcBeamParticleSystemComputeBounds(&eax, p_ebx, p_ebp, &esi);
			}
			check = 0u;
			handle = esi;
			x86_call(vcObjectReleaseLater_entry, 0x001398F8u, 2, handle, check);
			ignored = g_eax;
			ignored_2 = g_edx;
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
		eax = esi;
		vcBeamParticleSystemComputeBounds(&eax, p_ebx, p_ebp, &esi);
	}
	check = 0u;
	handle = esi;
	x86_call(vcObjectReleaseLater_entry, 0x001398F8u, 2, handle, check);
	ignored = g_eax;
	ignored_2 = g_edx;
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
void SceneObjectRebuildBounds(uint32_t edx, uint32_t handle, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t count = 0, eax = 0, ecx = 0, handle_2 = 0;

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
	count = MEM32(eax + 0x170u);
	handle = handle_2;
	vcBeamParticleSystemSetCount(edx, handle, count);
	handle = handle_2;
	SceneObjectDeactivate(handle, p_ebx, p_ebp);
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
	uint32_t check = 0, eax = 0, ecx = 0, edi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, scale_2 = 0, velocity_2 = 0;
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
	scale_2 = scale;
	velocity_2 = velocity;
	eax = saved_position;
	vcBeamParticleSystemNewParticle(edi, velocity_2, scale_2, &eax, &ignored);
	check = 0u;
	handle = handle_2;
	x86_call(vcObjectReleaseLater_entry, 0x00139AB0u, 2, handle, check);
	ignored_2 = g_eax;
	ignored_3 = g_edx;
	eax = edi;
	return eax;
}

/* The vcBeamParticleSystem class copy: fills the new system from the given one (0x68 words), takes a
   reference on its object, clears its particles and counters and makes room for the same number
   (vcBeamParticleSystemSetCount), then copies the scene object part. */
uint32_t vcBeamParticleSystem_Copy(uint32_t handle, uint32_t source)
{
	uint32_t count = 0, eax = 0, ebx = 0, ecx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, particle_capacity = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0;
	uint32_t saved_source = 0;

	saved_source = source;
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
	handle = MEM32(ebx + 0xC8u);
	x86_call(vcObjectAddRef_entry, 0x00139B2Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	vc_beam_particle_system = saved_source;
	MEM32(ebx + 0x198u) = 0u;
	MEM32(ebx + 0x19Cu) = 0u;
	MEM32(ebx + 0x17Cu) = 0u;
	MEM32(ebx + 0x178u) = 0u;
	MEM32(ebx + 0x170u) = 0u;
	MEM32(ebx + 0x174u) = 0u;
	MEM32(ebx + 0x180u) = 0u;
	particle_capacity = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system);
	count = particle_capacity;
	handle = handle_2;
	vcBeamParticleSystemSetCount(particle_capacity, handle, count);
	vc_beam_particle_system_2 = vc_beam_particle_system;
	handle = handle_2;
	x86_call(vcSceneObjectCopy_entry, 0x00139B6Fu, 2, handle, vc_beam_particle_system_2);
	eax = ebx;
	return eax;
}

/* The vcBeamParticleSystem class load: reads its settings (a triple at +0xBC, the object it draws its
   beams with at +0xC8 through vcObjectLoad, the particle count, then words and triples from +0xEC to
   +0x164 and +0x11C), and makes room for that many particles (vcBeamParticleSystemSetCount). Hands back
   1. */
uint32_t vcBeamParticleSystem_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t buffer = 0, count = 0, count_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, file = 0, handle = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2 + 0xBCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	ebp_2 = ebx_2 + 0xF4u;
	edi_2 = ebx_2 + 0x108u;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	count_2 = MEM32(g_esp + 8u);
	FileReadTriples(file, buffer, count_2, &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	eax = x86_call(vcObjectLoad_entry, 0x00139BADu, 0);
	ecx = g_esp + 0x30u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	MEM32(ebx_2 + 0xC8u) = eax;
	x86_call(vcFileReadU32_entry, 0x00139BBEu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2 + 0xECu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139BCBu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx_2 + 0xF0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139BD8u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	file = MEM32(g_esp);
	buffer = MEM32(g_esp + 4u);
	count_2 = MEM32(g_esp + 8u);
	FileReadTriples(file, buffer, count_2, &ignored, &ignored_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2 + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139BEBu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp_2 + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139BF5u, 0);
	g_esp = g_esp + 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139BFFu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C09u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C13u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C1Du, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x10u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C27u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x18u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C31u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x1Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C3Bu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C45u, 0);
	g_esp = g_esp + 0x40u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x28u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C52u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C5Cu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x30u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32s_entry, 0x00139C68u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x50u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C72u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x54u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C7Cu, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x58u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C86u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x5Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C90u, 0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	x86_call(vcFileReadU32_entry, 0x00139C9Au, 0);
	edx = g_edx;
	eax = MEM32(g_esp + 0x64u);
	ecx = MEM32(g_esp + 0x58u);
	g_esp = g_esp + 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	handle = MEM32(g_esp);
	count = MEM32(g_esp + 4u);
	vcBeamParticleSystemSetCount(edx, handle, count);
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	eax = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The vcBeamParticleSystem class reload: skips the 12 bytes of its own settings, reloads the object it
   draws with (+0xC8) and sizes its particle array again. Hands back 1. */
uint32_t vcBeamParticleSystem_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, edx = 0, file_2 = 0, file_3 = 0, object_2 = 0, particle_capacity = 0, vc_beam_particle_system = 0;
	uint32_t saved_object = 0, saved_handle = 0;

	saved_handle = handle;
	saved_object = object;
	file_2 = file;
	bytes = 0xCu;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x00139CCEu, 2, file_3, bytes);
	vc_beam_particle_system = saved_object;
	object_2 = vcBeamParticleSystem_object(vc_beam_particle_system);
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x00139CDFu, 2, file_3, object_2);
	edx = saved_handle;
	particle_capacity = vcBeamParticleSystem_particle_capacity(vc_beam_particle_system);
	handle = edx;
	vcBeamParticleSystemSetCount(edx, handle, particle_capacity);
	eax = 1u;
	return eax;
}

/* The vcBeamParticleSystem's moved callback: computes its bounds again
   (vcBeamParticleSystemComputeBounds) unless it keeps a fixed box. */
uint32_t vcBeamParticleSystemMoved(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		vcBeamParticleSystemComputeBounds(&eax, &ebx, &ebp, &esi);
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		vcBeamParticleSystemComputeBounds(&eax, &ebx, &ebp, &esi);
		return eax;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	if ((MEM8(ecx + 0xECu) & 1u) != 0u)
		return eax;
	vcBeamParticleSystemComputeBounds(&eax, &ebx, &ebp, &esi);
	return eax;
}

/* Registers the vcBeamParticleSystem class (type 0x1E, file tag bps, room for 0x80 systems) with its
   callbacks, and its object type for the scene. */
void vcBeamParticleSystem_Register(uint32_t edx)
{
	uint32_t capacity = 0, desc = 0, edi = 0, functions = 0, type = 0;

	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	MEM32(g_esp + 0x30u) = 4u;
	MEM32(g_esp + 0x3Cu) = 0x137BF0u;
	MEM32(g_esp + 0x54u) = 0x137C10u;
	MEM32(g_esp + 0x34u) = 0x137B20u;
	MEM32(g_esp + 0x4Cu) = 0x139AC0u;
	MEM32(g_esp + 0x38u) = 0x137BB0u;
	MEM32(g_esp + 0x40u) = 0x139B80u;
	MEM32(g_esp + 0x44u) = 0x139CC0u;
	MEM32(g_esp + 0x50u) = 0x138190u;
	MEM32(g_esp) = 0x1Eu;
	edi = g_esp + 4u;
	x86_rep_movs32(edi, VcBeamParticleSystemText_VA, 5u);
	MEM8(edi + 0x14u) = MEM8(VcBeamParticleSystemText_VA + 0x14u);
	capacity = 0x80u;
	desc = g_esp;
	MEM32(g_esp + 0x24u) = 0x737062u;
	MEM32(g_esp + 0x28u) = 0u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00139DF3u, 2, desc, capacity);
	edx = g_edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	functions = g_esp + 0x5Cu;
	type = 0x1Eu;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x139030u;
	MEM32(g_esp + 0x60u) = 0x139D00u;
	MEM32(g_esp + 0x6Cu) = 0u;
	x86_call(vcSceneObjectRegisterType_entry, 0x00139E2Eu, 2, type, functions);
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
	g_eax = vcBeamParticleSystemAimBeams(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2));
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
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	vcBeamParticleSystemComputeBounds(&eax_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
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
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	SceneObjectDeactivate(ARG32(0), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void vcBeamParticleSystemStop_entry(void)
{
	vcBeamParticleSystemStop(ARG32(0));
	g_esp += 4u;
}

void SceneObjectRebuildBounds_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	SceneObjectRebuildBounds(g_edx, ARG32(0), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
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
	g_eax = vcBeamParticleSystem_Load(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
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
	g_eax = vcBeamParticleSystemMoved(g_ebx, g_ebp, g_esi, ARG32(0));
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
