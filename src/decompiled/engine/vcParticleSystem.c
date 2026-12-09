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
	uint32_t count = 0, eax = 0, esi = 0, flags = 0, ignored = 0, object = 0, size = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	size = 0x1A8u;
	count = 1u;
	g_edx = edx;
	x86_call(crt_calloc, 0x00131F6Eu, 2, count, size);
	eax = g_eax;
	ignored = g_ecx;
	edx = g_edx;
	esi = eax;
	flags = 0x16u;
	object = esi;
	handle = saved_handle;
	MEM32(esi + 0xC8u) = 0u;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xC0u) = 0xC11CCCCDu;
	MEM32(esi + 0xC4u) = 0u;
	x86_call(vcSceneObjectInit_entry, 0x00131F9Bu, 3, handle, object, flags);
	MEM32(esi + 0x174u) = 0u;
	MEM32(esi + 0x11Cu) = 0u;
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x160u) = 0xFFFFFFFFu;
	MEM32(esi + 0x164u) = 1u;
	MEM32(esi + 0x168u) = 0x3D4CCCCDu;
	MEM32(esi + 0x16Cu) = 0x3F800000u;
	MEM32(esi + 0x178u) = 0x32u;
	eax = esi;
	return eax;
}

/* The vcParticleSystem class destroy: lets go of the object it draws with (+0xC8), frees its particle
   array (+0x180), takes it out of the scene and frees it. */
uint32_t vcParticleSystem_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, ignored = 0, ignored_2 = 0, object_2 = 0, particles = 0, vc_particle_system = 0, vc_particle_system_2 = 0, vc_particle_system_3 = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_particle_system = object;
	object_2 = vcParticleSystem_object(vc_particle_system);
	g_edx = edx;
	x86_call(vcObjectRelease_entry, 0x00132011u, 1, object_2);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	particles = vcParticleSystem_particles(vc_particle_system);
	g_edx = edx;
	x86_call(crt_free, 0x0013201Du, 1, particles);
	ignored = g_eax;
	ignored_2 = g_ecx;
	edx = g_edx;
	edx_2 = saved_handle;
	vc_particle_system_3 = vc_particle_system;
	handle = edx_2;
	g_edx = edx_2;
	x86_call(vcSceneObjectRemove_entry, 0x00132028u, 2, handle, vc_particle_system_3);
	edx_2 = g_edx;
	vc_particle_system_2 = vc_particle_system;
	g_edx = edx_2;
	x86_call(crt_free, 0x0013202Eu, 1, vc_particle_system_2);
	eax = g_eax;
	ignored_2 = g_ecx;
	edx_2 = g_edx;
	return eax;
}

/* The vcParticleSystem size in bytes: 0x1F0 and 72 for each of its particles (the room it has, +0x178),
   plus its object size when asked with the children. */
uint32_t vcParticleSystem_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, esi = 0, object_2 = 0, vc_particle_system = 0, what_2 = 0, what_3 = 0;

	vc_particle_system = object;
	what_2 = what;
	esi = vcParticleSystem_particle_capacity(vc_particle_system) * 9u * 8u + 0x1F0u;
	if (what_2 == 0u)
	{
		eax = esi;
		return eax;
	}
	what_3 = what_2;
	object_2 = vcParticleSystem_object(vc_particle_system);
	eax = x86_call(vcObjectGetSize_entry, 0x0013206Au, 2, object_2, what_3);
	eax += esi;
	return eax;
}

/* Takes a free particle of a system and sets it at a position with a velocity and a size, its life,
   color, frame and turn from the system's settings; hands back the particle, or 0 when none is free. */
void vcParticleSystemNewParticle(uint32_t ebx, uint32_t edi, uint32_t velocity, uint32_t size, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t color_a = 0, color_b = 0, eax = 0, ecx_2 = 0, esi = 0, ignored = 0, vector3 = 0;
	uint32_t stack = 0, saved_size = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	saved_size = size;
	stack = ecx;
	vector3 = velocity;
	esi = MEM32(edi + 0x184u);
	if (esi == 0u)
	{
		eax = 0u;
		ecx_2 = stack;
		*p_eax = eax;
		*p_ecx = ecx_2;
		return;
	}
	MEM32(edi + 0x17Cu)++;
	ecx_2 = vcParticleSystem_particles(edi);
	MEM32(edi + 0x184u) = MEM32(esi + 0x40u);
	MEM32(esi + 0x40u) = MEM32(ecx_2 + 0x40u);
	MEM32(vcParticleSystem_particles(edi) + 0x40u) = esi;
	MEM32(esi) = 0u;
	x86_call(vcRandomSpread_entry, 0x001320C6u, 0);
	ecx_2 = g_ecx;
	f0 = x87_pop();
	f1 = (double)(int32_t)MEM32(edi + 0x114u);
	if ((int32_t)MEM32(edi + 0x114u) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	eax = x87_ftol(x87_round(f0 * f1)) + MEM32(edi + 0x110u);
	MEM32(esi + 0x2Cu) = eax;
	MEM32(esi + 0x30u) = eax;
	MEM32(esi + 4u) = Vector3_x_BITS(ebx);
	MEM32(esi + 8u) = Vector3_y_BITS(ebx);
	MEM32(esi + 0xCu) = Vector3_z_BITS(ebx);
	MEM32(esi + 0x10u) = Vector3_x_BITS(ebx);
	MEM32(esi + 0x14u) = Vector3_y_BITS(ebx);
	MEM32(esi + 0x18u) = Vector3_z_BITS(ebx);
	MEM32(esi + 0x1Cu) = Vector3_x_BITS(vector3);
	ecx_2 = Vector3_y_BITS(vector3);
	MEM32(esi + 0x20u) = ecx_2;
	MEM32(esi + 0x24u) = Vector3_z_BITS(vector3);
	if (MEM32(edi + 0x164u) == 0u)
	{
		g_ecx = ecx_2;
		x86_call(vcRandomUnit_entry, 0x0013213Du, 0);
		ecx_2 = g_ecx;
		f0 = x87_pop();
		eax = MEM32(edi + 0x15Cu) * MEM32(edi + 0x158u) - 1u;
		stack = eax;
		f1 = (double)(int32_t)stack;
		if ((int32_t)eax < 0)
			f1 = x87_round(f1 + 4.2949673e+09f);
		MEM32(esi + 0x44u) = x87_ftol(x87_round(f0 * f1));
	}
	else
		MEM32(esi + 0x44u) = 0xFFFFFFFFu;
	eax = MEM32(edi + 0x134u);
	if (eax != 0u)
	{
		if (eax != 1u)
		{
			g_ecx = ecx_2;
			x86_call(vcRandomUnit_entry, 0x00132195u, 0);
			ecx_2 = g_ecx;
			f0 = x87_pop();
			MEM32(esi + 0x34u) = MEM32((uint32_t)(edi + x87_ftol(x87_round(f0 * (double)(int32_t)MEM32(edi + 0x134u))) * 4u + 0x138u)) & 0xFFFFFFu;
		}
		else
		{
			ecx_2 = MEM32(edi + 0x138u) & 0xFFFFFFu;
			MEM32(esi + 0x34u) = ecx_2;
		}
	}
	else
		MEM32(esi + 0x34u) = 0xFFFFFFu;
	if ((MEM8(edi + 0xECu) & 0x40u) != 0u)
	{
		eax = ColorGetPackedVertexColor();
		color_b = eax;
		color_a = MEM32(esi + 0x34u);
		ColorAveragePacked(color_a, color_b, &eax, &ecx_2, &ignored);
		MEM32(esi + 0x34u) = eax;
	}
	if (FLOAT_AT(edi + 0xF0u) >= 1.0)
		MEM32(esi) = MEM32(esi) | 1u;
	else
	{
		x86_call(vcRandomUnit_entry, 0x001321E6u, 0);
		ecx_2 = g_ecx;
		f0 = x87_pop();
		if (f0 < FLOAT_AT(edi + 0xF0u))
			MEM32(esi) = MEM32(esi) | 1u;
	}
	ecx_2 = saved_size;
	MEM32(esi + 0x28u) = ecx_2;
	if ((int8_t)MEM8(edi + 0xECu) < 0)
	{
		MEM32(esi + 0x38u) = 0x3F800000u;
		MEM32(esi + 0x3Cu) = 0xBF800000u;
		eax = esi;
		ecx_2 = stack;
		*p_eax = eax;
		*p_ecx = ecx_2;
		return;
	}
	g_ecx = ecx_2;
	x86_call(vcRandomSpread_entry, 0x00132220u, 0);
	ecx_2 = g_ecx;
	f0 = x87_pop();
	MEMF(esi + 0x38u) = (float)f0;
	x86_call(vcRandomSpread_entry, 0x00132228u, 0);
	ecx_2 = g_ecx;
	f0 = x87_pop();
	f1 = FLOAT_AT(esi + 0x38u);
	eax = esi;
	f1 = x87_round(1.0 / x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(f1 * f1)))));
	MEMF(esi + 0x38u) = (float)x87_round(f1 * FLOAT_AT(esi + 0x38u));
	t1 = f1;
	MEMF(esi + 0x3Cu) = (float)x87_round(f0 * t1);
	ecx_2 = stack;
	*p_eax = eax;
	*p_ecx = ecx_2;
}

/* Links a particle system's particles into its free list, keeping the first as the head of the live
   ones, with none alive. */
void ObjectBuildElementFreeList(uint32_t edx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0;

	eax = vcParticleSystem_particles(edx);
	edi = 0u;
	MEM32(eax + 0x40u) = 0u;
	MEM32(eax + 0x30u) = 0xFFFFFFFFu;
	esi = vcParticleSystem_particles(edx) + vcParticleSystem_particle_capacity(edx) * 9u * 8u;
	eax += 0x48u;
	MEM32(edx + 0x184u) = eax;
	if (eax != esi)
	{
		do
		{
			ecx = eax + 0x48u;
			MEM32(eax + 0x40u) = ecx;
			MEM32(eax + 0x30u) = edi;
			eax = ecx;
		} while (eax != esi);
	}
	MEM32(eax + 0x40u) = edi;
	MEM32(edx + 0x17Cu) = edi;
}

/* The vcParticleSystem class per-frame update (its in_use callback, given the time): spawns the
   particles that came due since the last time (the system's rate a second, for as long as it emits),
   each at a random spot of its emitter box with a random direction and speed
   (vcParticleSystemNewParticle), then widens the system's box to hold them. Hands back 1 while it is
   alive, 0 when its life is over, or at once while it is paused. */
uint32_t vcParticleSystem_InUse(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t object, uint32_t time)
{
	uint8_t ebx_3 = 0;
	uint32_t box = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, filter = 0, hit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, position = 0, position_2 = 0, ray = 0, result = 0, rotation = 0, rotation_2 = 0, size = 0, vector = 0, velocity = 0;
	uint8_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0, t27 = 0, t28 = 0, t29 = 0, t30 = 0, t31 = 0, t32 = 0, t33 = 0, t34 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = handle;
	MEM32(g_esp + 8u) = object;
	MEM32(g_esp + 0xCu) = time;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x6Cu;
	g_esp = g_esp - 0x108u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 0x78u);
	t1 = MEM8(edi_2 + 0xECu) & 4u;
	MEM32(ebp_2 - 0x78u) = edi_2;
	if (t1 != 0u)
	{
		eax = 0u;
		g_esp = ebp_2 + 0x6Cu;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	ecx = MEM32(edi_2 + 0x188u);
	MEM32(ebp_2 + 0x20u) = edi_2 + 0x194u;
	MEM32(ebp_2 + 0x10u) = edi_2 + 0x24u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	MEM32(edi_2 + 0x188u) = ecx + 0x21u;
	MEM32(ebp_2 + 0x78u) = ebp_2 + 0x3Cu;
	ebx_2 = MEM32(ebp_2 + 0x10u);
	ecx = MEM32(ebp_2 + 0x20u);
	eax = MEM32(ebp_2 + 0x78u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round(FLOAT_AT(edi_2 + 0x130u) * 30.30303f);
	MEM32(ebp_2 + 0x10u) = ebp_2 + 0x3Cu;
	MEMF(ebp_2 + 0x78u) = (float)f0;
	MEM32(ebp_2 + 0x20u) = ebp_2 + 0x3Cu;
	ebx_2 = MEM32(ebp_2 + 0x10u);
	eax = MEM32(ebp_2 + 0x20u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x78u));
	t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x78u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x78u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	MEM32(ebp_2 + 0x78u) = 0x3D072B02u;
	MEM32(ebp_2 + 0x10u) = edi_2 + 0xBCu;
	MEM32(ebp_2 + 0x20u) = ebp_2 + 0x30u;
	ebx_2 = MEM32(ebp_2 + 0x10u);
	eax = MEM32(ebp_2 + 0x20u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x78u));
	t4 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x78u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x78u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	ebx_2 = MEM32(edi_2 + 0xECu);
	if ((ebx_2 & 0x30u) == 0u)
	{
		if ((ebx_2 & 8u) == 0u)
		{
			ebx_2 = MEM32(ebp_2 + 0x7Cu);
			edx = ebx_2 - MEM32(edi_2 + 0x190u);
			MEM32(ebp_2 + 0x78u) = edx;
			f0 = (double)(int32_t)MEM32(ebp_2 + 0x78u);
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			esi_2 = x87_ftol(x87_round(x87_round(f0 * 0.001f) * FLOAT_AT(edi_2 + 0x104u)));
			if ((int32_t)esi_2 > 0)
				MEM32(edi_2 + 0x190u) = ebx_2;
			eax = MEM32(edi_2 + 0x100u);
			if (eax != 0u && eax < MEM32(edi_2 + 0x188u))
				esi_2 = 0u;
		}
		else
		{
			esi_2 = x87_ftol(FLOAT_AT(edi_2 + 0x104u));
			MEM32(edi_2 + 0xECu) = ebx_2 & ~0x1000u;
		}
		MEM32(ebp_2 + 0x20u) = 0u;
		if ((int32_t)esi_2 > 0)
		{
			MEM32(ebp_2 - 0x9Cu) = edi_2 + 0x24u;
			MEM32(ebp_2 - 0x40u) = ebp_2 - 0x20u;
			MEM32(ebp_2 - 0x44u) = ebp_2 - 0x14u;
			MEM32(ebp_2 - 0x30u) = ebp_2 + 0x48u;
			MEM32(ebp_2 - 0x48u) = ebp_2 + 0x24u;
			ecx = ebp_2 + 0x24u;
			MEM32(ebp_2 + 0x64u) = ecx;
			MEM32(ebp_2 + 0x68u) = ebp_2 + 0x3Cu;
			MEM32(ebp_2 + 0x60u) = ebp_2 - 0x3Cu;
			do
			{
				g_ecx = ecx;
				x86_call(vcRandomSpread_entry, 0x00132455u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				MEMF(ebp_2 - 0x20u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi_2 + 0xF4u)) * 0.5);
				g_ecx = ecx;
				x86_call(vcRandomSpread_entry, 0x00132469u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				MEMF(ebp_2 - 0x1Cu) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi_2 + 0xF8u)) * 0.5);
				x86_call(vcRandomSpread_entry, 0x0013247Du, 0);
				f0_2 = x87_pop();
				MEMF(ebp_2 - 0x18u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi_2 + 0xFCu)) * 0.5);
				eax = MEM32(ebp_2 - 0x44u);
				ebx_2 = MEM32(ebp_2 - 0x78u);
				ecx = MEM32(ebp_2 - 0x40u);
				edx = MEM32(ebp_2 - 0x9Cu);
				f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t5 = x87_round(x87_round(x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				g_ecx = ecx;
				x86_call(vcRandomUnit_entry, 0x001324F0u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				MEMF(ebp_2 + 0x78u) = (float)x87_round(f0_2 * 3.1415927f);
				g_ecx = ecx;
				x86_call(vcRandomSpread_entry, 0x001324FEu, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(edi_2 + 0x12Cu)) * 0.017453292f);
				MEMF(ebp_2 + 0x10u) = (float)f0_2;
				MEMF(ebp_2 - 0x7Cu) = (float)x87_sin(f0_2);
				x86_call(vcRandomSpread_entry, 0x00132517u, 0);
				f0_2 = x87_pop();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(edi_2 + 0x124u)) + FLOAT_AT(edi_2 + 0x120u));
				MEMF(ebp_2 + 0x48u) = (float)x87_round(x87_round(x87_cos(FLOAT_AT(ebp_2 + 0x78u)) * FLOAT_AT(ebp_2 - 0x7Cu)) * f0_2);
				MEMF(ebp_2 + 0x4Cu) = (float)x87_round(x87_round(x87_sin(FLOAT_AT(ebp_2 + 0x78u)) * FLOAT_AT(ebp_2 - 0x7Cu)) * f0_2);
				MEMF(ebp_2 + 0x50u) = (float)x87_round(x87_cos(FLOAT_AT(ebp_2 + 0x10u)) * f0_2);
				eax = MEM32(ebp_2 - 0x48u);
				ebx_2 = MEM32(ebp_2 - 0x78u);
				ecx = MEM32(ebp_2 - 0x30u);
				t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
				t7 = x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx))));
				t8 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
				t9 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t9;
				ebx_2 = MEM32(ebp_2 + 0x68u);
				ecx = MEM32(ebp_2 + 0x64u);
				eax = MEM32(ebp_2 + 0x60u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t10 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t10;
				x86_call(vcRandomSpread_entry, 0x001325C8u, 0);
				f0_2 = x87_pop();
				ebx_2 = ebp_2 - 0x14u;
				MEMF(ebp_2 + 0x78u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(edi_2 + 0x10Cu)) + FLOAT_AT(edi_2 + 0x108u));
				ecx = MEM32(ebp_2 + 0x78u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x3Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				velocity = MEM32(g_esp + 4u);
				size = MEM32(g_esp + 8u);
				vcParticleSystemNewParticle(ebx_2, edi_2, velocity, size, &eax, &ecx);
				g_esp = g_esp + 0xCu;
				if (eax == 0u)
					break;
				eax = MEM32(ebp_2 + 0x20u) + 1u;
				MEM32(ebp_2 + 0x20u) = eax;
			} while ((int32_t)eax < (int32_t)esi_2);
		}
	}
	eax = MEM32(edi_2 + 0x180u);
	esi_2 = MEM32(eax + 0x40u);
	if ((MEM8(edi_2 + 0xECu) & 1u) != 0u)
	{
		MEM32(ebp_2 - 8u) = 0x7F7FFFFFu;
		MEM32(ebp_2 - 4u) = 0x7F7FFFFFu;
		MEM32(ebp_2) = 0x7F7FFFFFu;
		MEM32(ebp_2 + 4u) = 0xFF7FFFFFu;
		MEM32(ebp_2 + 8u) = 0xFF7FFFFFu;
		MEM32(ebp_2 + 0xCu) = 0xFF7FFFFFu;
	}
	if (esi_2 != 0u)
	{
		do
		{
			edx = MEM32(esi_2 + 0x30u) - 0x21u;
			MEM32(esi_2 + 0x30u) = edx;
			if ((int32_t)edx > 0)
			{
				MEM32(ebp_2 + 0x14u) = MEM32(esi_2 + 4u);
				MEM32(ebp_2 + 0x18u) = MEM32(esi_2 + 8u);
				MEM32(ebp_2 + 0x1Cu) = MEM32(esi_2 + 0xCu);
				edx = esi_2 + 0x1Cu;
				MEM32(ebp_2 + 0x64u) = ebp_2 + 0x30u;
				MEM32(ebp_2 + 0x60u) = edx;
				MEM32(ebp_2 + 0x68u) = edx;
				ebx_2 = MEM32(ebp_2 + 0x60u);
				ecx = MEM32(ebp_2 + 0x64u);
				eax = MEM32(ebp_2 + 0x68u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t11 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t11;
				if (FLOAT_AT(edi_2 + 0x128u) > 0.0f)
				{
					f0 = -FLOAT_AT(edi_2 + 0x128u);
					if (!(f0 > FLOAT_AT(edx)))
					{
						if (!(FLOAT_AT(edx) > FLOAT_AT(edi_2 + 0x128u)))
							f0 = FLOAT_AT(edx);
						else
							f0 = FLOAT_AT(edi_2 + 0x128u);
					}
					MEMF(edx) = (float)f0;
					f0 = -FLOAT_AT(edi_2 + 0x128u);
					if (!(f0 > FLOAT_AT(esi_2 + 0x20u)))
					{
						if (!(FLOAT_AT(esi_2 + 0x20u) > FLOAT_AT(edi_2 + 0x128u)))
							f0 = FLOAT_AT(esi_2 + 0x20u);
						else
							f0 = FLOAT_AT(edi_2 + 0x128u);
					}
					MEMF(esi_2 + 0x20u) = (float)f0;
					f0 = -FLOAT_AT(edi_2 + 0x128u);
					if (!(f0 > FLOAT_AT(esi_2 + 0x24u)))
					{
						if (!(FLOAT_AT(esi_2 + 0x24u) > FLOAT_AT(edi_2 + 0x128u)))
							f0 = FLOAT_AT(esi_2 + 0x24u);
						else
							f0 = FLOAT_AT(edi_2 + 0x128u);
					}
					MEMF(esi_2 + 0x24u) = (float)f0;
				}
				MEM32(ebp_2 + 0x60u) = edx;
				edx = esi_2 + 4u;
				MEM32(ebp_2 - 0x48u) = 0x3D072B02u;
				MEM32(ebp_2 + 0x64u) = edx;
				MEM32(ebp_2 + 0x68u) = edx;
				ebx_2 = MEM32(ebp_2 + 0x60u);
				ecx = MEM32(ebp_2 + 0x64u);
				eax = MEM32(ebp_2 + 0x68u);
				t12 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x48u));
				t13 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x48u)) + FLOAT_AT(ecx));
				t14 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x48u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(t12 + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t13;
				MEMF(eax + 4u) = (float)t14;
				if ((MEM8(edi_2 + 0xECu) & 2u) != 0u)
				{
					MEM32(ebp_2 + 0x64u) = esi_2 + 0x10u;
					MEM32(ebp_2 + 0x60u) = edx;
					MEM32(ebp_2 + 0x68u) = ebp_2 - 0x3Cu;
					ebx_2 = MEM32(ebp_2 + 0x60u);
					ecx = MEM32(ebp_2 + 0x64u);
					eax = MEM32(ebp_2 + 0x68u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t15 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t15;
					MEM32(ebp_2 + 0x68u) = ebp_2 - 0x3Cu;
					ebx_2 = MEM32(ebp_2 + 0x68u);
					t16 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
					f0 = x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t17 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
						t18 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
						t19 = x87_round(f3 * FLOAT_AT(ebx_2));
						MEMF(ebx_2 + 8u) = (float)t17;
						MEMF(ebx_2 + 4u) = (float)t18;
						MEMF(ebx_2) = (float)t19;
						MEMF(ebp_2 + 0x78u) = (float)f0;
					}
					else
						MEMF(ebp_2 + 0x78u) = (float)f0;
					f0 = FLOAT_AT(ebp_2 + 0x78u);
					if (FLOAT_AT(ebp_2 + 0x78u) > FLOAT_AT(edi_2 + 0x168u))
						f0 = FLOAT_AT(edi_2 + 0x168u);
					if (f0 > 0.0001f)
					{
						MEMF(ebp_2 + 0x68u) = (float)-f0;
						MEM32(ebp_2 - 0x30u) = ebp_2 - 0x3Cu;
						MEM32(ebp_2 + 0x60u) = edx;
						MEM32(ebp_2 + 0x64u) = esi_2 + 0x10u;
						ebx_2 = MEM32(ebp_2 - 0x30u);
						ecx = MEM32(ebp_2 + 0x60u);
						eax = MEM32(ebp_2 + 0x64u);
						t20 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x68u));
						t21 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x68u)) + FLOAT_AT(ecx));
						t22 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x68u)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t20 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t21;
						MEMF(eax + 4u) = (float)t22;
					}
				}
				if ((MEM8(esi_2) & 1u) != 0u)
				{
					ecx = MEM32(ebp_2 + 0x18u);
					MEM32(ebp_2 - 0x74u) = 0u;
					MEM32(ebp_2 - 0x70u) = 0u;
					MEM32(ebp_2 - 0x6Cu) = 0u;
					MEM32(ebp_2 - 0x68u) = 0u;
					MEM32(ebp_2 - 0x64u) = 0u;
					MEM32(ebp_2 - 0x60u) = 0u;
					MEM32(ebp_2 - 0x5Cu) = 0u;
					MEM32(ebp_2 - 0x58u) = 0u;
					MEM32(ebp_2 - 0x54u) = 0u;
					MEM32(ebp_2 - 0x50u) = 0u;
					MEM32(ebp_2 - 0x4Cu) = 0u;
					MEM32(ebp_2 - 0x98u) = MEM32(ebp_2 + 0x14u);
					eax = MEM32(ebp_2 + 0x1Cu);
					MEM32(ebp_2 - 0x94u) = ecx;
					MEM32(ebp_2 + 0x60u) = edx;
					MEM32(ebp_2 - 0x90u) = eax;
					MEM32(ebp_2 + 0x64u) = ebp_2 + 0x14u;
					MEM32(ebp_2 + 0x68u) = ebp_2 - 0x8Cu;
					ebx_2 = MEM32(ebp_2 + 0x60u);
					ecx = MEM32(ebp_2 + 0x64u);
					eax = MEM32(ebp_2 + 0x68u);
					f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
					t23 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t23;
					MEM32(ebp_2 + 0x68u) = ebp_2 - 0x8Cu;
					ebx_2 = MEM32(ebp_2 + 0x68u);
					t24 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
					f0 = x87_round(t24 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t25 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
						t26 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
						t27 = x87_round(f3 * FLOAT_AT(ebx_2));
						MEMF(ebx_2 + 8u) = (float)t25;
						MEMF(ebx_2 + 4u) = (float)t26;
						MEMF(ebx_2) = (float)t27;
						MEMF(ebp_2 - 0x44u) = (float)f0;
					}
					else
						MEMF(ebp_2 - 0x44u) = (float)f0;
					edx = MEM32(edi_2 + 0x170u);
					eax = MEM32(edi_2 + 0x174u);
					MEM32(ebp_2 - 0x80u) = MEM32(ebp_2 - 0x44u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 - 0x74u;
					MEM32(ebp_2 - 0x74u) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 - 0x98u;
					MEM32(ebp_2 - 0x6Cu) = eax;
					ray = MEM32(g_esp);
					filter = MEM32(g_esp + 4u);
					hit = MEM32(g_esp + 8u);
					SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
					g_esp = g_esp + 0xCu;
					if (eax != 0u && FLOAT_AT(ebp_2 - 0x64u) > 0.0001f)
					{
						ecx = MEM32(esi_2 + 0x20u);
						edx = MEM32(esi_2 + 0x24u);
						MEM32(ebp_2 - 0x2Cu) = MEM32(esi_2 + 0x1Cu);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp_2 - 0x2Cu;
						MEM32(ebp_2 - 0x28u) = ecx;
						MEM32(ebp_2 - 0x24u) = edx;
						vector = MEM32(g_esp);
						VectorNormalize(ecx, vector, &ignored_2, &ebx_2, &ebp_2, &f0_2);
						MEMF(ebp_2 - 0x30u) = (float)f0_2;
						MEM32(ebp_2 - 0x40u) = 0xBF800000u;
						MEM32(ebp_2 + 0x64u) = ebp_2 - 0x2Cu;
						MEM32(ebp_2 + 0x68u) = ebp_2 - 0x2Cu;
						ebx_2 = MEM32(ebp_2 + 0x64u);
						eax = MEM32(ebp_2 + 0x68u);
						f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x40u));
						t28 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x40u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x40u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t28;
						ecx = MEM32(ebp_2 - 0x5Cu);
						edx = MEM32(ebp_2 - 0x58u);
						MEM32(ebp_2 - 0x14u) = MEM32(ebp_2 - 0x60u);
						MEM32(ebp_2 - 0x10u) = ecx;
						MEM32(ebp_2 - 0xCu) = edx;
						MEM32(ebp_2 + 0x68u) = ebp_2 - 0x14u;
						MEM32(ebp_2 + 0x64u) = ebp_2 - 0x2Cu;
						ebx_2 = MEM32(ebp_2 + 0x64u);
						ecx = MEM32(ebp_2 + 0x68u);
						t29 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
						MEMF(ebp_2 + 0x20u) = (float)x87_round(t29 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
						f0 = FLOAT_AT(ebp_2 + 0x20u);
						MEM32(ebp_2 + 0x60u) = ebp_2 - 0x14u;
						MEMF(ebp_2 + 0x68u) = (float)x87_round(f0 + f0);
						MEM32(ebp_2 + 0x64u) = ebp_2 - 0x20u;
						ebx_2 = MEM32(ebp_2 + 0x60u);
						eax = MEM32(ebp_2 + 0x64u);
						f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x68u));
						t30 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x68u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x68u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t30;
						MEM32(ebp_2 + 0x60u) = ebp_2 - 0x20u;
						edx = esi_2 + 0x1Cu;
						MEM32(ebp_2 + 0x64u) = ebp_2 - 0x2Cu;
						MEM32(ebp_2 + 0x68u) = edx;
						ebx_2 = MEM32(ebp_2 + 0x60u);
						ecx = MEM32(ebp_2 + 0x64u);
						eax = MEM32(ebp_2 + 0x68u);
						f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
						t31 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t31;
						MEM32(ebp_2 + 0x64u) = edx;
						MEM32(ebp_2 + 0x68u) = edx;
						ebx_2 = MEM32(ebp_2 + 0x64u);
						eax = MEM32(ebp_2 + 0x68u);
						f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x30u));
						t32 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x30u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x30u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t32;
						edx = MEM32(ebp_2 - 0x50u);
						eax = esi_2 + 4u;
						MEM32(eax) = MEM32(ebp_2 - 0x54u);
						ecx = MEM32(ebp_2 - 0x4Cu);
						MEM32(esi_2 + 8u) = edx;
						edx = MEM32(ebp_2 - 0x54u);
						MEM32(esi_2 + 0xCu) = ecx;
						ecx = MEM32(ebp_2 - 0x50u);
						MEM32(esi_2 + 0x10u) = edx;
						edx = MEM32(ebp_2 - 0x4Cu);
						MEM32(esi_2 + 0x14u) = ecx;
						MEM32(esi_2 + 0x18u) = edx;
						ecx = MEM32(edi_2 + 0x1A0u);
						g_esp = g_esp + 4u;
						if (ecx != 0u)
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(edi_2 + 0x1A4u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MEM32(ebp_2 + 0x20u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebp_2 - 0x14u;
							edx = MEM32(ebp_2 + 0x74u);
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ebp_2 - 0x74u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx;
							eax = x86_icall(ecx, 0x00132B42u, 0x00132B44u, 0);
							g_esp = g_esp + 0x18u;
							if (eax == 0u)
								MEM32(esi_2 + 0x30u) = eax;
						}
					}
				}
				ebx_3 = (uint8_t)MEM32(edi_2 + 0xECu);
				if ((ebx_3 & 1u) != 0u)
				{
					ecx = esi_2 + 4u;
					edx = ebp_2 - 8u;
					BoxAddPoint(eax, ecx, edx);
					if ((ebx_3 & 2u) != 0u)
					{
						ecx = esi_2 + 0x10u;
						edx = ebp_2 - 8u;
						BoxAddPoint(eax, ecx, edx);
					}
				}
				eax = esi_2;
				esi_2 = MEM32(esi_2 + 0x40u);
			}
			else
			{
				MEM32(eax + 0x40u) = MEM32(esi_2 + 0x40u);
				MEM32(esi_2 + 0x40u) = MEM32(edi_2 + 0x184u);
				ecx = MEM32(edi_2 + 0x17Cu);
				MEM32(edi_2 + 0x184u) = esi_2;
				esi_2 = MEM32(eax + 0x40u);
				MEM32(edi_2 + 0x17Cu) = ecx - 1u;
			}
		} while (esi_2 != 0u);
	}
	if ((MEM8(edi_2 + 0xECu) & 1u) != 0u)
	{
		f0 = x87_round(FLOAT_AT(edi_2 + 0x10Cu) + FLOAT_AT(edi_2 + 0x108u));
		MEM32(ebp_2 + 0x68u) = ebp_2 + 0x54u;
		MEMF(ebp_2 + 0x54u) = (float)f0;
		MEM32(ebp_2 + 0x64u) = ebp_2 - 8u;
		MEMF(ebp_2 + 0x58u) = (float)f0;
		MEM32(ebp_2 + 0x78u) = ebp_2 - 8u;
		MEMF(ebp_2 + 0x5Cu) = (float)f0;
		ebx_2 = MEM32(ebp_2 + 0x64u);
		ecx = MEM32(ebp_2 + 0x68u);
		eax = MEM32(ebp_2 + 0x78u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t33 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t33;
		MEM32(ebp_2 + 0x68u) = ebp_2 + 0x54u;
		MEM32(ebp_2 + 0x64u) = ebp_2 + 4u;
		MEM32(ebp_2 + 0x78u) = ebp_2 + 4u;
		ebx_2 = MEM32(ebp_2 + 0x64u);
		ecx = MEM32(ebp_2 + 0x68u);
		eax = MEM32(ebp_2 + 0x78u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
		t34 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t34;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x60u;
		result = MEM32(g_esp);
		box = MEM32(g_esp + 4u);
		rotation_2 = MEM32(g_esp + 8u);
		position_2 = MEM32(g_esp + 0xCu);
		BoundingBoxTransformToLocal(result, box, rotation_2, position_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		object_2 = MEM32(g_esp);
		rotation = MEM32(g_esp + 4u);
		position = MEM32(g_esp + 8u);
		SceneObjectInsertBoundsAndHitBounds(object_2, rotation, position, &ignored_2, &ignored_3);
		g_esp = g_esp + 0x1Cu;
	}
	ecx = MEM32(edi_2 + 0x28u);
	eax = edi_2 + 0x24u;
	MEM32(edi_2 + 0x194u) = MEM32(edi_2 + 0x24u);
	edx = MEM32(edi_2 + 0x2Cu);
	MEM32(edi_2 + 0x198u) = ecx;
	ecx = MEM32(ebp_2 + 0x7Cu);
	MEM32(edi_2 + 0x19Cu) = edx;
	MEM32(edi_2 + 0x18Cu) = ecx;
	ecx = MEM32(edi_2 + 0x100u);
	if (ecx == 0u || MEM32(edi_2 + 0x188u) <= MEM32(edi_2 + 0x114u) + MEM32(edi_2 + 0x110u) + ecx)
	{
		if ((MEM8(edi_2 + 0xECu) & 0x10u) == 0u || MEM32(edi_2 + 0x17Cu) != 0u)
		{
			eax = 1u;
			g_esp = ebp_2 + 0x6Cu;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return eax;
		}
		eax = 0u;
		g_esp = ebp_2 + 0x6Cu;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MEM32(edi_2 + 0x60u) = 0x7F7FFFFFu;
	MEM32(edi_2 + 0x64u) = 0x7F7FFFFFu;
	MEM32(edi_2 + 0x68u) = 0x7F7FFFFFu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	MEM32(edi_2 + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(edi_2 + 0x70u) = 0xFF7FFFFFu;
	MEM32(edi_2 + 0x74u) = 0xFF7FFFFFu;
	object_2 = MEM32(g_esp);
	rotation = MEM32(g_esp + 4u);
	position = MEM32(g_esp + 8u);
	SceneObjectInsertBoundsAndHitBounds(object_2, rotation, position, &ignored_2, &ignored_3);
	eax = 0u;
	g_esp = ebp_2 + 0x6Cu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Culls the system's box against the view and queues its draw. */
uint32_t vcParticleSystemQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	uint32_t zero = 0;
	uint32_t box = 0, box_2 = 0, corner_a = 0, corner_b = 0, direction = 0, draw_record = 0, draw_record_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, list_index = 0, new_planes = 0, planes = 0, planes_2 = 0, position = 0, rotation = 0, view_2 = 0, view_3 = 0;
	uint32_t stack_7C = 0, stack = 0, stack_84 = 0, saved_visible = 0;
	double t1 = 0;

	g_esp = g_esp - 0x78u;
	saved_visible = visible;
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
	eax = MEM32(edi + 0x17Cu);
	ebp = 0x7Fu;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x78u;
		return eax;
	}
	view_2 = view;
	position = edi + 0x24u;
	rotation = edi;
	planes = view_2 + 0x90u;
	new_planes = g_esp + 0x18u;
	PlaneSetTransformInverse(new_planes, planes, rotation, position);
	if (saved_visible == 0u)
	{
		box = edi + 0x60u;
		planes_2 = g_esp + 0x18u;
		BoxClassifyAgainstPlanes(planes_2, box, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		zero = eax - 2u == 0u;
		ebp = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	corner_b = g_esp + 0xCu;
	stack = g_esp + 0x18u;
	corner_a = g_esp;
	direction = g_esp + 0x18u;
	box_2 = edi + 0x60u;
	BoxGetCornersByDirection(box_2, direction, corner_a, corner_b, &ignored, &edx);
	list_index = 1u;
	view_3 = view_2;
	draw_record = ArrayAppendSlot(edx, view_3, list_index);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = 0x1434C0u;
	DrawRecord_object(draw_record_2) = handle_2;
	MEM32(draw_record_2 + 0x48u) = 0u;
	stack_7C = g_esp;
	ebx = stack;
	ecx = stack_7C;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_84 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	DrawRecord_depth(draw_record_2) = (float)x87_round(x87_float(stack_84) - FLOAT_AT(g_esp + 0x24u));
	eax = MEM32(edi + 0xC8u);
	vcObjectCacheResolve(&eax, &ignored_2);
	if (eax == 0u)
		DrawRecord_sort_order(draw_record_2) = 0x32;
	else
		DrawRecord_sort_order(draw_record_2) = MEM32(eax + 0x40u);
	eax = MEM32(edi + 0xC8u);
	DrawRecord_sort_handle(draw_record_2) = eax;
	MEM32(draw_record_2 + 0x54u) = ebp;
	g_esp = g_esp + 0x78u;
	return eax;
}

/* Computes the box a particle system's particles can reach, from its emitter box, cone, speeds, life,
   acceleration and particle size, and puts it in the scene. */
void vcParticleSystemComputeBounds(uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t eax = *p_eax;
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, matrix = 0, object = 0, out = 0, position = 0, rotation = 0, vector = 0;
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
	eax_2 = MEM32(esi_2 + 0x180u);
	edx = esi_2 + 0xF4u;
	MEM32(g_esp + 0x10u) = edx;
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
		SceneObjectInsertBoundsAndHitBounds(object, rotation, position, &eax_2, &edx);
		g_esp = g_esp + 0xCu;
	}
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax_2;
	*p_edx = edx;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Gives a particle system room for a number of particles (particle_capacity, a new array only when it
   changes), with every particle free and its age at 0. */
void vcParticleSystemSetCount(uint32_t edx, uint32_t handle, uint32_t count)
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
	if (MEM32(esi + 0x178u) != count_2)
	{
		edx_2 = MEM32(esi + 0x180u);
		ptr = edx_2;
		g_edx = edx_2;
		x86_call(crt_free, 0x001333D3u, 1, ptr);
		ignored = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		size = 0x48u;
		count_3 = count_2 + 1u;
		g_edx = edx_2;
		x86_call(crt_calloc, 0x001333DEu, 2, count_3, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx_2 = g_edx;
		MEM32(esi + 0x178u) = count_2;
		MEM32(esi + 0x180u) = eax;
		edx_2 = esi;
		ObjectBuildElementFreeList(edx_2);
		MEM32(esi + 0x188u) = 0u;
		return;
	}
	if (MEM32(esi + 0x180u) == 0u)
	{
		size = 0x48u;
		count_3 = count_2 + 1u;
		g_edx = edx;
		x86_call(crt_calloc, 0x001333FCu, 2, count_3, size);
		eax = g_eax;
		ignored_2 = g_ecx;
		edx = g_edx;
		MEM32(esi + 0x180u) = eax;
	}
	edx_2 = esi;
	ObjectBuildElementFreeList(edx_2);
	MEM32(esi + 0x188u) = 0u;
}

/* Lets the system make particles again (clears bit 0x20), counting and timing from now. */
void vcParticleSystemStartEmitting(uint32_t handle, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t check = 0, eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0;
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
		MEM32(eax + 0x188u) = 0u;
		MEM32(eax + 0x18Cu) = edx;
		MEM32(eax + 0x190u) = edx;
	}
	else
	{
		MEM32(eax + 0xECu) = ecx | 0x1000u;
		if (MEM32(eax + 0x188u) == 0u)
		{
			MEM32(eax + 0x18Cu) = edx;
			MEM32(eax + 0x190u) = edx;
			edx = MEM32(eax + 0x28u);
			MEM32(eax + 0x194u) = MEM32(eax + 0x24u);
			MEM32(eax + 0x19Cu) = MEM32(eax + 0x2Cu);
			t1 = MEM8(eax + 0xECu) & 1u;
			MEM32(eax + 0x198u) = edx;
			if (t1 == 0u)
			{
				eax = esi;
				vcParticleSystemComputeBounds(&eax, &edx, p_ebx, p_ebp, &esi);
			}
			check = 0u;
			handle = esi;
			g_edx = edx;
			x86_call(vcObjectReleaseLater_entry, 0x001334E8u, 2, handle, check);
			ignored = g_eax;
			edx = g_edx;
			*p_edx = edx;
			return;
		}
	}
	edx = MEM32(eax + 0x28u);
	MEM32(eax + 0x194u) = MEM32(eax + 0x24u);
	MEM32(eax + 0x19Cu) = MEM32(eax + 0x2Cu);
	t1 = MEM8(eax + 0xECu) & 1u;
	MEM32(eax + 0x198u) = edx;
	if (t1 == 0u)
	{
		eax = esi;
		vcParticleSystemComputeBounds(&eax, &edx, p_ebx, p_ebp, &esi);
	}
	check = 0u;
	handle = esi;
	g_edx = edx;
	x86_call(vcObjectReleaseLater_entry, 0x001334E8u, 2, handle, check);
	ignored = g_eax;
	edx = g_edx;
	*p_edx = edx;
}

/* Stops the system from making new particles (bit 0x20 of its flags); those alive finish their lives. */
uint32_t vcParticleSystemStopEmitting(uint32_t handle)
{
	uint32_t eax = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax != 0u)
			MEM32(eax + 0xECu) = MEM32(eax + 0xECu) | 0x20u;
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
		return eax;
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax != 0u)
		MEM32(eax + 0xECu) = MEM32(eax + 0xECu) | 0x20u;
	return eax;
}

/* Clears every particle of a system (vcParticleSystemSetCount with the same capacity) and starts it
   emitting again. */
uint32_t vcParticleSystemRestart(uint32_t edx, uint32_t ebx, uint32_t ebp, uint32_t handle)
{
	uint32_t count = 0, eax = 0, ecx = 0, handle_2 = 0, ignored = 0;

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
	count = MEM32(eax + 0x178u);
	handle = handle_2;
	vcParticleSystemSetCount(edx, handle, count);
	handle = handle_2;
	vcParticleSystemStartEmitting(handle, &ignored, &ebx, &ebp);
	return ebx;
}

/* Pauses a particle system (its update stops, its age keeping the time it had run) or lets it go on,
   spawning from now and back in the update queue. */
void vcParticleSystemSetPaused(uint32_t handle, uint32_t paused)
{
	uint32_t check = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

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
	ecx = vcGameTime;
	t1 = paused;
	edx = MEM32(eax + 0xECu);
	if (t1 == 0u)
	{
		if ((edx & 4u) != 0u)
		{
			check = 0u;
			handle = handle_2;
			MEM32(eax + 0xECu) = edx & ~4u;
			MEM32(eax + 0x18Cu) = ecx;
			MEM32(eax + 0x190u) = ecx;
			x86_call(vcObjectReleaseLater_entry, 0x00133659u, 2, handle, check);
			ignored = g_eax;
			ignored_2 = g_edx;
		}
		return;
	}
	if ((edx & 4u) != 0u)
		return;
	esi = MEM32(eax + 0x18Cu);
	MEM32(eax + 0xECu) = edx | 4u;
	MEM32(eax + 0x188u) = MEM32(eax + 0x188u) + (ecx - esi);
}

/* Emits one particle of a particle system from outside, at a position with a velocity and a size
   (vcParticleSystemNewParticle), and puts the system in the update queue. */
uint32_t vcParticleSystemEmitParticle(uint32_t handle, uint32_t position, uint32_t velocity, uint32_t size)
{
	uint32_t check = 0, eax = 0, ecx = 0, edi = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, position_2 = 0, size_2 = 0, velocity_2 = 0;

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
	position_2 = position;
	size_2 = size;
	velocity_2 = velocity;
	vcParticleSystemNewParticle(position_2, edi, velocity_2, size_2, &eax, &ignored);
	check = 0u;
	handle = handle_2;
	g_eax = eax;
	x86_call(vcObjectReleaseLater_entry, 0x001336D1u, 2, handle, check);
	eax = g_eax;
	ignored_2 = g_edx;
	return eax;
}

/* The vcParticleSystem class copy: fills the new system from the given one (0x6A words), takes a
   reference on its object, clears its particles and counters and makes room for the same number of
   particles (vcParticleSystemSetCount), then copies the scene object part. */
uint32_t vcParticleSystem_Copy(uint32_t handle, uint32_t source)
{
	uint32_t count = 0, eax = 0, ebx = 0, ecx = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, particle_capacity = 0, vc_particle_system = 0, vc_particle_system_2 = 0;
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
	x86_rep_movs32(ebx, source, 0x6Au);
	handle = MEM32(ebx + 0xC8u);
	x86_call(vcObjectAddRef_entry, 0x0013374Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	vc_particle_system = saved_source;
	MEM32(ebx + 0x1A0u) = 0u;
	MEM32(ebx + 0x1A4u) = 0u;
	MEM32(ebx + 0x184u) = 0u;
	MEM32(ebx + 0x180u) = 0u;
	MEM32(ebx + 0x178u) = 0u;
	MEM32(ebx + 0x17Cu) = 0u;
	MEM32(ebx + 0x188u) = 0u;
	particle_capacity = vcParticleSystem_particle_capacity(vc_particle_system);
	count = particle_capacity;
	handle = handle_2;
	vcParticleSystemSetCount(particle_capacity, handle, count);
	vc_particle_system_2 = vc_particle_system;
	handle = handle_2;
	x86_call(vcSceneObjectCopy_entry, 0x0013378Fu, 2, handle, vc_particle_system_2);
	eax = ebx;
	return eax;
}

/* The vcParticleSystem class load: hands back 0 for a file older than version 3; otherwise reads its
   settings (a triple at +0xBC, the object it draws its particles with at +0xC8 through vcObjectLoad, the
   particle count, then words and triples from +0xEC on, the newer ones by version), and makes room for
   that many particles (vcParticleSystemSetCount). Hands back 1. */
uint32_t vcParticleSystem_Load(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t buffer = 0, count = 0, count_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, file = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = arg5;
	MEM32(g_esp + 0x1Cu) = arg6;
	t1 = MEM32(g_esp + 0xCu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	ebx_2 = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	ebp_2 = ebx_2 + 0xF4u;
	edi_2 = ebx_2 + 0x108u;
	if (t1 >= 3u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi;
		esi_2 = MEM32(g_esp + 0x18u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 0xBCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		file = MEM32(g_esp);
		buffer = MEM32(g_esp + 4u);
		count_2 = MEM32(g_esp + 8u);
		FileReadTriples(file, buffer, count_2, &ignored, &ignored_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		eax = x86_call(vcObjectLoad_entry, 0x001337DAu, 0);
		ecx = g_esp + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		MEM32(ebx_2 + 0xC8u) = eax;
		x86_call(vcFileReadU32_entry, 0x001337EBu, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 0xECu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x001337F8u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2 + 0xF0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133805u, 0);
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
		x86_call(vcFileReadU32_entry, 0x00133818u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133822u, 0);
		g_esp = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013382Cu, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133836u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133840u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013384Au, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x10u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133854u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x18u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013385Eu, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133868u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x24u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133872u, 0);
		g_esp = g_esp + 0x40u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013387Fu, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x00133889u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32s_entry, 0x00133895u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x50u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x0013389Fu, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x54u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x001338A9u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2 + 0x60u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		x86_call(vcFileReadU32_entry, 0x001338B3u, 0);
		edx = g_edx;
		ebx_2 = MEM32(g_esp + 0x50u);
		g_esp = g_esp + 0x34u;
		if (ebx_2 < 4u)
		{
			MEM32(edi_2 + 0x64u) = 0x3F800000u;
			MEM32(edi_2 + 0x14u) = 0u;
		}
		else
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2 + 0x64u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x001338C9u, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2 + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x001338D3u, 0);
			edx = g_edx;
			g_esp = g_esp + 0x10u;
		}
		if (ebx_2 >= 5u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2 + 0x6Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x001338F5u, 0);
			edx = g_edx;
			g_esp = g_esp + 8u;
		}
		if (ebx_2 >= 6u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2 + 0x58u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00133907u, 0);
			edx = g_edx;
			g_esp = g_esp + 8u;
		}
		if (ebx_2 >= 7u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2 + 0x5Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			x86_call(vcFileReadU32_entry, 0x00133919u, 0);
			edx = g_edx;
			g_esp = g_esp + 8u;
		}
		eax = MEM32(g_esp + 0x20u);
		ecx = MEM32(g_esp + 0x14u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		handle = MEM32(g_esp);
		count = MEM32(g_esp + 4u);
		vcParticleSystemSetCount(edx, handle, count);
		g_esp = g_esp + 8u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		eax = 1u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x20u;
		return eax;
	}
	g_esp = g_esp + 4u;
	eax = 0u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The vcParticleSystem class reload: skips the 12 bytes of its own settings, reloads the object it draws
   with (+0xC8) and sizes its particle array again (vcParticleSystemSetCount). Hands back 1. */
uint32_t vcParticleSystem_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t bytes = 0, eax = 0, edx = 0, file_2 = 0, file_3 = 0, object_2 = 0, particle_capacity = 0, vc_particle_system = 0;
	uint32_t saved_object = 0, saved_handle = 0;

	saved_handle = handle;
	saved_object = object;
	file_2 = file;
	bytes = 0xCu;
	file_3 = file_2;
	x86_call(vcFileSkip_entry, 0x0013394Eu, 2, file_3, bytes);
	vc_particle_system = saved_object;
	object_2 = vcParticleSystem_object(vc_particle_system);
	file_3 = file_2;
	x86_call(vcObjectReload_entry, 0x0013395Fu, 2, file_3, object_2);
	edx = saved_handle;
	particle_capacity = vcParticleSystem_particle_capacity(vc_particle_system);
	handle = edx;
	vcParticleSystemSetCount(edx, handle, particle_capacity);
	eax = 1u;
	return eax;
}

/* The vcParticleSystem's moved callback: computes its bounds again (vcParticleSystemComputeBounds)
   unless it keeps a fixed box. */
uint32_t vcParticleSystemMoved(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		vcParticleSystemComputeBounds(&eax, &ignored, &ebx, &ebp, &esi);
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		vcParticleSystemComputeBounds(&eax, &ignored, &ebx, &ebp, &esi);
		return eax;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	if ((MEM8(ecx + 0xECu) & 1u) != 0u)
		return eax;
	vcParticleSystemComputeBounds(&eax, &ignored, &ebx, &ebp, &esi);
	return eax;
}

/* Registers the vcParticleSystem class (type 0xB, room for 0x200 systems) with its callbacks, and its
   object type for the scene with their queue and draw functions. */
uint32_t vcParticleSystem_Register(void)
{
	uint8_t eax_2 = 0, ecx = 0;
	uint32_t capacity = 0, desc = 0, eax = 0, edx = 0, functions = 0, type = 0;
	uint32_t saved_edx = 0;

	edx = MEM32(VcParticleSystemText_VA + 0x8u);
	g_esp = g_esp - 0x84u;
	x86_rep_stos32(g_esp, 0u, 0x17u);
	eax = MEM32(VcParticleSystemText_VA);
	MEM32(g_esp + 8u) = MEM32(VcParticleSystemText_VA + 0x4u);
	ecx = MEM8(VcParticleSystemText_VA + 0x10u);
	MEM32(g_esp + 4u) = eax;
	eax = MEM32(VcParticleSystemText_VA + 0xCu);
	MEM8(g_esp + 0x14u) = ecx;
	MEM32(g_esp + 0xCu) = edx;
	edx = (edx & ~0xFFFFu) | MEM16(0x1A8CDCu);
	MEM32(g_esp + 0x10u) = eax;
	eax_2 = MEM8(0x1A8CDEu);
	capacity = 0x200u;
	desc = g_esp;
	MEM32(g_esp + 0x30u) = 4u;
	MEM32(g_esp + 0x3Cu) = 0x137BF0u;
	MEM32(g_esp + 0x54u) = 0x132040u;
	MEM32(g_esp + 0x34u) = 0x131F60u;
	MEM32(g_esp + 0x4Cu) = 0x1336E0u;
	MEM32(g_esp + 0x38u) = 0x132000u;
	MEM32(g_esp + 0x40u) = 0x1337A0u;
	MEM32(g_esp + 0x44u) = 0x133940u;
	MEM32(g_esp + 0x50u) = 0x1322B0u;
	MEM32(g_esp) = 0xBu;
	MEM16(g_esp + 0x24u) = edx;
	MEM8(g_esp + 0x26u) = eax_2;
	MEM32(g_esp + 0x28u) = 7u;
	g_edx = edx;
	x86_call(vcRegisterClass_entry, 0x00133AA0u, 2, desc, capacity);
	edx = g_edx;
	edx = g_esp + 0x5Cu;
	saved_edx = edx;
	x86_rep_stos32(g_esp + 0x5Cu, 0u, 0xAu);
	type = 0xBu;
	MEM32(g_esp + 0x7Cu) = 0x127D80u;
	MEM32(g_esp + 0x64u) = 0x132CD0u;
	MEM32(g_esp + 0x60u) = 0x133980u;
	MEM32(g_esp + 0x6Cu) = 0u;
	functions = saved_edx;
	x86_call(vcSceneObjectRegisterType_entry, 0x00133ADBu, 2, type, functions);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* The collect of vcParticleSystem and vcBeamParticleSystem: collects the one object they draw with
   (+0xC8) and hands back the changed bits with its. */
uint32_t vcParticleSystem_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, handle = 0, list_2 = 0, object_2 = 0;
	uint32_t saved_changed = 0;

	saved_changed = changed;
	object_2 = vcParticleSystem_object(object);
	list_2 = list;
	handle = object_2;
	eax = x86_call(vcObjectCollectChanged_entry, 0x00137C05u, 2, handle, list_2);
	eax |= saved_changed;
	return eax;
}

/* Takes a free beam of a beam particle system and sets it at a position with a velocity, its life and
   color from the system's settings; hands back the beam, or 0 when none is free. */
void vcBeamParticleSystemNewParticle(uint32_t edi, uint32_t velocity, uint32_t scale, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = *p_eax;
	uint32_t ecx = *p_ecx;
	uint32_t color_a = 0, color_b = 0, eax_2 = 0, ebx = 0, ecx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, saved_scale = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	saved_scale = scale;
	stack = ecx;
	vector3 = velocity;
	esi = MEM32(edi + 0x17Cu);
	vector3_2 = eax;
	if (esi == 0u)
	{
		eax_2 = 0u;
		ecx_2 = stack;
		*p_eax = eax_2;
		*p_ecx = ecx_2;
		return;
	}
	ecx_2 = vcParticleSystem_particle_capacity(edi);
	MEM32(edi + 0x174u)++;
	MEM32(edi + 0x17Cu) = MEM32(esi + 0x48u);
	MEM32(esi + 0x48u) = MEM32(ecx_2 + 0x48u);
	MEM32(vcParticleSystem_particle_capacity(edi) + 0x48u) = esi;
	MEM32(esi) = 0u;
	x86_call(vcRandomSpread_entry, 0x00137CA1u, 0);
	ecx_2 = g_ecx;
	f0 = x87_pop();
	f1 = (double)(int32_t)MEM32(edi + 0x114u);
	if ((int32_t)MEM32(edi + 0x114u) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	eax_2 = x87_ftol(x87_round(f0 * f1)) + MEM32(edi + 0x110u);
	MEM32(esi + 0x2Cu) = eax_2;
	MEM32(esi + 0x30u) = eax_2;
	MEM32(esi + 4u) = Vector3_x_BITS(vector3_2);
	MEM32(esi + 8u) = Vector3_y_BITS(vector3_2);
	MEM32(esi + 0xCu) = Vector3_z_BITS(vector3_2);
	MEM32(esi + 0x10u) = Vector3_x_BITS(vector3_2);
	MEM32(esi + 0x14u) = Vector3_y_BITS(vector3_2);
	MEM32(esi + 0x18u) = Vector3_z_BITS(vector3_2);
	MEM32(esi + 0x1Cu) = Vector3_x_BITS(vector3);
	ecx_2 = Vector3_y_BITS(vector3);
	MEM32(esi + 0x20u) = ecx_2;
	MEM32(esi + 0x24u) = Vector3_z_BITS(vector3);
	eax_2 = MEM32(edi + 0x134u);
	ebx = 0u;
	if (eax_2 != 0u)
	{
		if (eax_2 != 1u)
		{
			x86_call(vcRandomUnit_entry, 0x00137D2Fu, 0);
			ecx_2 = g_ecx;
			f0 = x87_pop();
			MEM32(esi + 0x34u) = MEM32((uint32_t)(edi + x87_ftol(x87_round(f0 * (double)(int32_t)MEM32(edi + 0x134u))) * 4u + 0x138u)) & 0xFFFFFFu;
		}
		else
			MEM32(esi + 0x34u) = MEM32(edi + 0x138u) & 0xFFFFFFu;
	}
	else
		MEM32(esi + 0x34u) = 0xFFFFFFu;
	eax_2 = ColorGetPackedVertexColor();
	color_b = eax_2;
	color_a = MEM32(esi + 0x34u);
	ColorAveragePacked(color_a, color_b, &eax_2, &ignored, &ignored_2);
	MEM32(esi + 0x34u) = eax_2;
	if (FLOAT_AT(edi + 0xF0u) >= 1.0)
		MEM32(esi) = MEM32(esi) | 1u;
	else
	{
		g_ecx = ignored;
		x86_call(vcRandomUnit_entry, 0x00137D77u, 0);
		ignored = g_ecx;
		f0 = x87_pop();
		if (f0 < FLOAT_AT(edi + 0xF0u))
			MEM32(esi) = MEM32(esi) | 1u;
	}
	MEM32(esi + 0x28u) = saved_scale;
	g_ecx = ignored;
	x86_call(vcRandomSpread_entry, 0x00137D93u, 0);
	ignored = g_ecx;
	f0 = x87_pop();
	MEMF(esi + 0x38u) = (float)f0;
	x86_call(vcRandomSpread_entry, 0x00137D9Bu, 0);
	ignored = g_ecx;
	f0 = x87_pop();
	stack = float_to_bits((float)f0);
	f0_2 = FLOAT_AT(esi + 0x38u);
	MEM32(esi + 0x3Cu) = stack;
	if ((!(f0_2 < 0.0001f) || !(FLOAT_AT(esi + 0x38u) > -0.0001f)) && (!(x87_float(stack) < 0.0001f) || !(x87_float(stack) > -0.0001f)))
	{
		f0_2 = FLOAT_AT(esi + 0x38u);
		f0_2 = x87_round(1.0 / x87_round(sqrt(x87_round(x87_round(x87_float(stack) * x87_float(stack)) + x87_round(f0_2 * f0_2)))));
		MEMF(esi + 0x38u) = (float)x87_round(f0_2 * FLOAT_AT(esi + 0x38u));
		MEMF(esi + 0x3Cu) = (float)x87_round(x87_float(stack) * f0_2);
	}
	MEM32(esi + 0x40u) = ebx;
	MEM32(esi + 0x44u) = ebx;
	if ((MEM8(edi + 0xECu) & 2u) != 0u)
		MEM32(esi) = MEM32(esi) | 4u;
	eax_2 = esi;
	ecx_2 = stack;
	*p_eax = eax_2;
	*p_ecx = ecx_2;
}

/* Draws a particle system's live particles as quads facing the camera (lying flat or stretched along
   their path where the system says so), each sized and faded by its age and with its frame of the
   texture sheet. */
uint32_t vcParticleSystemDraw(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t camera, uint32_t item)
{
	uint16_t eax_2 = 0;
	uint32_t camera_2 = 0, count = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, lights = 0, material = 0, matrix = 0, more_lights = 0, slot = 0, start_out = 0, vertex_count = 0;
	uint32_t t1 = 0, t2 = 0, t8 = 0, t9 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0, t26 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = camera;
	MEM32(g_esp + 8u) = item;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~0x3Fu;
	eax = MEM32(MEM32(ebp_2 + 0xCu) + 0x40u);
	t1 = vcObjectCacheHandle;
	g_esp = g_esp - 0x1B4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != t1)
	{
		ecx = 0u;
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(g_esp + 0x94u) = ecx;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(g_esp + 0x94u) = eax;
		}
		edi_2 = MEM32(g_esp + 0x94u);
	}
	else
	{
		edi_2 = vcObjectCacheData;
		MEM32(g_esp + 0x94u) = edi_2;
		ecx = 0u;
	}
	eax = MEM32(edi_2 + 0x180u);
	t2 = MEM32(eax + 0x40u);
	MEM32(g_esp + 0x9Cu) = ecx;
	MEM32(g_esp + 0xA8u) = ecx;
	if (t2 == ecx)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(edi_2 + 0x118u);
	MEM32(g_esp + 0x1B8u) = eax;
	if (eax == ecx)
		MEM32(g_esp + 0xBCu) = 0u;
	else
	{
		MEM32(g_esp + 0xA4u) = eax;
		f0 = (double)(int32_t)MEM32(g_esp + 0xA4u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0xBCu) = (float)x87_round(255.0 / f0);
	}
	eax = MEM32(edi_2 + 0x11Cu);
	MEM32(g_esp + 0x1BCu) = eax;
	if (eax == ecx)
		MEM32(g_esp + 0xB8u) = 0u;
	else
	{
		MEM32(g_esp + 0xA4u) = eax;
		f0 = (double)(int32_t)MEM32(g_esp + 0xA4u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0xB8u) = (float)x87_round(255.0 / f0);
	}
	ecx = MEM32(edi_2 + 0x158u);
	eax = MEM32(edi_2 + 0x15Cu);
	ebx_2 = ecx * eax;
	MEM32(g_esp + 0xB4u) = ebx_2;
	if ((int32_t)ebx_2 <= 1)
	{
		MEM32(g_esp + 0xACu) = 0x3F800000u;
		MEM32(g_esp + 0xA0u) = 0x3F800000u;
	}
	else
	{
		MEM32(g_esp + 0xA4u) = ecx;
		f0 = (double)(int32_t)MEM32(g_esp + 0xA4u);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(g_esp + 0xA4u) = eax;
		MEMF(g_esp + 0xACu) = (float)x87_round(1.0 / f0);
		f0 = (double)(int32_t)MEM32(g_esp + 0xA4u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(g_esp + 0xA0u) = (float)x87_round(1.0 / f0);
	}
	edx = MEM32(edi_2 + 0x17Cu);
	ecx = g_esp + 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx << 3;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	slot = MEM32(g_esp);
	vertex_count = MEM32(g_esp + 4u);
	start_out = MEM32(g_esp + 8u);
	eax = VertexBufferLockSpace(slot, vertex_count, start_out);
	MEM32(g_esp + 0xA4u) = eax;
	esi_2 = MEM32(MEM32(edi_2 + 0x180u) + 0x40u);
	g_esp = g_esp + 0xCu;
	MEM32(g_esp + 0xB0u) = esi_2;
	if (esi_2 != 0u)
	{
		for (;;)
		{
			f0 = FLOAT_AT(esi_2 + 0x28u);
			eax_2 = (uint16_t)MEM32(edi_2 + 0xECu);
			f1 = x87_round(1.0 - x87_round((double)(int32_t)MEM32(esi_2 + 0x30u) / (double)(int32_t)MEM32(esi_2 + 0x2Cu)));
			MEMF(g_esp + 0x50u) = (float)x87_round(x87_round(x87_round(f1 * FLOAT_AT(edi_2 + 0x16Cu)) * f0) + x87_round(x87_round(1.0 - f1) * f0));
			if (((eax_2 >> 8) & 1u) == 0u)
			{
				MEM32(g_esp + 0x54u) = esi_2 + 4u;
				MEM32(g_esp + 0x70u) = g_esp + 0x7Cu;
				ebx_2 = MEM32(g_esp + 0x54u);
				ecx = MEM32(ebp_2 + 8u);
				eax = MEM32(g_esp + 0x70u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t3;
				edx = MEM32(ebp_2 + 8u);
				MEM32(g_esp + 0x70u) = g_esp + 0x7Cu;
				MEM32(g_esp + 0x54u) = edx + 0xCu;
				MEM32(g_esp + 0x48u) = g_esp + 0x58u;
				eax = MEM32(g_esp + 0x48u);
				ebx_2 = MEM32(g_esp + 0x54u);
				ecx = MEM32(g_esp + 0x70u);
				t4 = x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx + 8u));
				t5 = x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx))));
				t6 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
				t7 = x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				if (FLOAT_AT(g_esp + 0x60u) < FLOAT_AT(edx + 0x2ACu))
				{
					esi_2 = MEM32(esi_2 + 0x40u);
					MEM32(g_esp + 0xB0u) = esi_2;
					if (esi_2 == 0u)
						break;
					esi_2 = MEM32(g_esp + 0xB0u);
					ebx_2 = MEM32(g_esp + 0xB4u);
					continue;
				}
				ebx_2 = MEM32(g_esp + 0xB4u);
			}
			if ((int32_t)ebx_2 <= 1)
			{
				MEM32(g_esp + 0x78u) = 0u;
				MEM32(g_esp + 0x74u) = 0u;
			}
			else
			{
				if (MEM32(edi_2 + 0x164u) == 0u)
				{
					eax = MEM32(edi_2 + 0x160u);
					if ((int32_t)eax < 0)
						eax = MEM32(esi_2 + 0x44u);
				}
				else
					eax = x87_ftol(x87_round(x87_round(1.0 - x87_round((double)(int32_t)MEM32(esi_2 + 0x30u) / (double)(int32_t)MEM32(esi_2 + 0x2Cu))) * (double)(int32_t)MEM32(g_esp + 0xB4u)));
				if (eax == ebx_2)
					eax = ebx_2 - 1u;
				ecx = MEM32(edi_2 + 0x158u);
				t8 = x86_urem64(0u, eax, ecx);
				eax = x86_udiv64(0u, eax, ecx);
				edx = t8;
				MEM32(g_esp + 0x4Cu) = edx;
				f0 = (double)(int32_t)MEM32(g_esp + 0x4Cu);
				if ((int32_t)edx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				f0 = x87_round(f0 * FLOAT_AT(g_esp + 0xACu));
				MEM32(g_esp + 0x4Cu) = eax;
				MEMF(g_esp + 0x78u) = (float)f0;
				f0 = (double)(int32_t)MEM32(g_esp + 0x4Cu);
				if ((int32_t)eax < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				MEMF(g_esp + 0x74u) = (float)x87_round(f0 * FLOAT_AT(g_esp + 0xA0u));
			}
			eax = MEM32(esi_2 + 0x30u);
			ecx = MEM32(g_esp + 0x1B8u);
			if (ecx <= eax)
			{
				ecx = MEM32(esi_2 + 0x2Cu) - eax;
				t9 = MEM32(g_esp + 0x1BCu);
				MEM32(g_esp + 0x48u) = ecx;
				if (t9 <= ecx)
					edx = MEM32(esi_2 + 0x34u) | 0xFF000000u;
				else
					edx = (x87_ftol(x87_round((double)(int32_t)MEM32(g_esp + 0x48u) * FLOAT_AT(g_esp + 0xB8u))) << 24) | MEM32(esi_2 + 0x34u);
			}
			else
			{
				ecx -= eax;
				MEM32(g_esp + 0x4Cu) = ecx;
				f0 = (double)(int32_t)MEM32(g_esp + 0x4Cu);
				if ((int32_t)ecx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				edx = (x87_ftol(x87_round(255.0 - x87_round(f0 * FLOAT_AT(g_esp + 0xBCu)))) << 24) | MEM32(esi_2 + 0x34u);
			}
			eax_2 = (uint16_t)MEM32(edi_2 + 0xECu);
			MEM32(g_esp + 0x54u) = g_esp + 0xC0u;
			if ((eax_2 & 2u) == 0u)
			{
				f0 = x87_round(FLOAT_AT(g_esp + 0x50u) * FLOAT_AT(esi_2 + 0x38u));
				ecx = MEM32(g_esp + 0x78u);
				MEMF(g_esp + 0x50u) = (float)x87_round(FLOAT_AT(g_esp + 0x50u) * FLOAT_AT(esi_2 + 0x3Cu));
				if (((eax_2 >> 8) & 1u) != 0u)
				{
					MEMF(g_esp + 0xC0u) = (float)x87_round(f0 + FLOAT_AT(esi_2 + 4u));
					f1 = FLOAT_AT(g_esp + 0x50u);
					MEM32(g_esp + 0xC4u) = MEM32(esi_2 + 8u);
					f1 = x87_round(f1 + FLOAT_AT(esi_2 + 0xCu));
					eax = MEM32(g_esp + 0x74u);
					MEM32(g_esp + 0xCCu) = edx;
					MEM32(g_esp + 0xD0u) = ecx;
					MEMF(g_esp + 0xC8u) = (float)f1;
					MEM32(g_esp + 0xD4u) = eax;
					MEMF(g_esp + 0xD8u) = (float)x87_round(FLOAT_AT(g_esp + 0x50u) + FLOAT_AT(esi_2 + 4u));
					MEM32(g_esp + 0xDCu) = MEM32(esi_2 + 8u);
					f1 = x87_round(FLOAT_AT(esi_2 + 0xCu) - f0);
					MEM32(g_esp + 0xE4u) = edx;
					MEM32(g_esp + 0xECu) = eax;
					MEMF(g_esp + 0xE0u) = (float)f1;
					f1 = x87_round(FLOAT_AT(g_esp + 0x78u) + FLOAT_AT(g_esp + 0xACu));
					MEMF(g_esp + 0xE8u) = (float)f1;
					MEMF(g_esp + 0xF0u) = (float)x87_round(FLOAT_AT(esi_2 + 4u) - f0);
					MEM32(g_esp + 0xF4u) = MEM32(esi_2 + 8u);
					f2 = x87_round(FLOAT_AT(esi_2 + 0xCu) - FLOAT_AT(g_esp + 0x50u));
					MEM32(g_esp + 0xFCu) = edx;
					MEMF(g_esp + 0xF8u) = (float)f2;
					MEMF(g_esp + 0x100u) = (float)f1;
					f1 = x87_round(FLOAT_AT(g_esp + 0x74u) + FLOAT_AT(g_esp + 0xA0u));
					MEMF(g_esp + 0x104u) = (float)f1;
					MEMF(g_esp + 0x108u) = (float)x87_round(FLOAT_AT(esi_2 + 4u) - FLOAT_AT(g_esp + 0x50u));
					t10 = f1;
					f1 = f0;
					f0 = t10;
					MEM32(g_esp + 0x10Cu) = MEM32(esi_2 + 8u);
					MEMF(g_esp + 0x110u) = (float)x87_round(FLOAT_AT(esi_2 + 0xCu) - -f1);
				}
				else
				{
					f1 = x87_round(FLOAT_AT(g_esp + 0x58u) + f0);
					MEM32(g_esp + 0xC8u) = MEM32(g_esp + 0x60u);
					eax = MEM32(g_esp + 0x74u);
					MEM32(g_esp + 0xD0u) = ecx;
					MEMF(g_esp + 0xC0u) = (float)f1;
					ecx = MEM32(g_esp + 0x60u);
					f1 = FLOAT_AT(g_esp + 0x50u);
					MEM32(g_esp + 0xD4u) = eax;
					f1 = x87_round(f1 + FLOAT_AT(g_esp + 0x5Cu));
					MEM32(g_esp + 0xECu) = eax;
					MEM32(g_esp + 0xCCu) = edx;
					MEMF(g_esp + 0xC4u) = (float)f1;
					MEM32(g_esp + 0xE0u) = ecx;
					f1 = FLOAT_AT(g_esp + 0x50u);
					MEM32(g_esp + 0xE4u) = edx;
					f1 = x87_round(f1 + FLOAT_AT(g_esp + 0x58u));
					MEM32(g_esp + 0xF8u) = ecx;
					MEM32(g_esp + 0xFCu) = edx;
					MEM32(g_esp + 0x110u) = ecx;
					MEMF(g_esp + 0xD8u) = (float)f1;
					MEMF(g_esp + 0xDCu) = (float)x87_round(FLOAT_AT(g_esp + 0x5Cu) - f0);
					f1 = x87_round(FLOAT_AT(g_esp + 0x78u) + FLOAT_AT(g_esp + 0xACu));
					MEMF(g_esp + 0xE8u) = (float)f1;
					MEMF(g_esp + 0xF0u) = (float)x87_round(FLOAT_AT(g_esp + 0x58u) - f0);
					MEMF(g_esp + 0xF4u) = (float)x87_round(FLOAT_AT(g_esp + 0x5Cu) - FLOAT_AT(g_esp + 0x50u));
					MEMF(g_esp + 0x100u) = (float)f1;
					f1 = x87_round(FLOAT_AT(g_esp + 0x74u) + FLOAT_AT(g_esp + 0xA0u));
					MEMF(g_esp + 0x104u) = (float)f1;
					MEMF(g_esp + 0x108u) = (float)x87_round(FLOAT_AT(g_esp + 0x58u) - FLOAT_AT(g_esp + 0x50u));
					t11 = f1;
					f1 = f0;
					f0 = t11;
					MEMF(g_esp + 0x10Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x5Cu) - -f1);
				}
				ecx = MEM32(g_esp + 0x78u);
				MEMF(g_esp + 0x11Cu) = (float)f0;
				MEM32(g_esp + 0x114u) = edx;
				MEM32(g_esp + 0x118u) = ecx;
				MEM32(g_esp + 0x48u) = 0x60u;
				MEM32(g_esp + 0x4Cu) = g_esp + 0xC0u;
				x86_rep_movs32(MEM32(g_esp + 0x98u), MEM32(g_esp + 0x4Cu), MEM32(g_esp + 0x48u) >> 2);
				edi_2 = MEM32(g_esp + 0x94u);
				esi_2 = MEM32(g_esp + 0xB0u);
				ecx = MEM32(g_esp + 0x9Cu) + 2u;
				eax = MEM32(g_esp + 0xA8u) + 4u;
				MEM32(g_esp + 0x98u) = MEM32(g_esp + 0x98u) + 0x60u;
				MEM32(g_esp + 0x9Cu) = ecx;
				MEM32(g_esp + 0xA8u) = eax;
			}
			else
			{
				MEM32(g_esp + 0x70u) = esi_2 + 0x10u;
				MEM32(g_esp + 0x48u) = g_esp + 0x7Cu;
				ebx_2 = MEM32(g_esp + 0x70u);
				ecx = MEM32(ebp_2 + 8u);
				eax = MEM32(g_esp + 0x48u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t12 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t12;
				ecx = MEM32(ebp_2 + 8u);
				MEM32(g_esp + 0x48u) = g_esp + 0x7Cu;
				MEM32(g_esp + 0x70u) = ecx + 0xCu;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x88u;
				eax = MEM32(g_esp + 0x4Cu);
				ebx_2 = MEM32(g_esp + 0x70u);
				ecx = MEM32(g_esp + 0x48u);
				t13 = x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx + 8u));
				t14 = x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx))));
				t15 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u));
				t16 = x87_round(t15 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t13 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t16;
				f0 = x87_round(FLOAT_AT(g_esp + 0x5Cu) - FLOAT_AT(g_esp + 0x8Cu));
				MEM32(g_esp + 0x6Cu) = 0u;
				MEMF(g_esp + 0x64u) = (float)f0;
				f0 = FLOAT_AT(g_esp + 0x88u);
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				f0 = x87_round(f0 - FLOAT_AT(g_esp + 0x58u));
				MEM32(g_esp + 0x48u) = g_esp + 0x64u;
				MEMF(g_esp + 0x68u) = (float)f0;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				t17 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
				MEMF(g_esp + 0xA4u) = (float)x87_round(t17 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
				f0 = x87_round(sqrt(FLOAT_AT(g_esp + 0xA4u)));
				if (f0 < 0.0001f)
				{
					esi_2 = MEM32(esi_2 + 0x40u);
					MEM32(g_esp + 0xB0u) = esi_2;
					if (esi_2 == 0u)
						break;
					esi_2 = MEM32(g_esp + 0xB0u);
					ebx_2 = MEM32(g_esp + 0xB4u);
					continue;
				}
				f1 = x87_round(FLOAT_AT(g_esp + 0x50u) / f0);
				MEM32(g_esp + 0x70u) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x64u;
				MEMF(g_esp + 0x4Cu) = (float)f1;
				ebx_2 = MEM32(g_esp + 0x70u);
				eax = MEM32(g_esp + 0x48u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x4Cu));
				t18 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x4Cu));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x4Cu));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t18;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x58u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t19 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t19;
				eax = MEM32(g_esp + 0x74u);
				MEM32(g_esp + 0xD0u) = MEM32(g_esp + 0x78u);
				MEM32(g_esp + 0xD4u) = eax;
				MEM32(g_esp + 0x54u) = g_esp + 0xD8u;
				MEM32(g_esp + 0xCCu) = edx;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x88u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t20 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t20;
				f0 = x87_round(FLOAT_AT(g_esp + 0x78u) + FLOAT_AT(g_esp + 0xACu));
				MEM32(g_esp + 0xECu) = MEM32(g_esp + 0x74u);
				MEM32(g_esp + 0x54u) = g_esp + 0xF0u;
				MEMF(g_esp + 0x50u) = (float)f0;
				MEMF(g_esp + 0xE8u) = (float)f0;
				MEM32(g_esp + 0xE4u) = edx;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x88u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t21 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t21;
				f0 = x87_round(FLOAT_AT(g_esp + 0x74u) + FLOAT_AT(g_esp + 0xA0u));
				MEM32(g_esp + 0x100u) = MEM32(g_esp + 0x50u);
				MEM32(g_esp + 0x54u) = g_esp + 0x108u;
				MEMF(g_esp + 0x70u) = (float)f0;
				MEMF(g_esp + 0x104u) = (float)f0;
				MEM32(g_esp + 0xFCu) = edx;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x58u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t22 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t22;
				f0 = FLOAT_AT(g_esp + 0x68u);
				ecx = MEM32(g_esp + 0x70u);
				f1 = -FLOAT_AT(g_esp + 0x64u);
				MEM32(g_esp + 0x118u) = MEM32(g_esp + 0x78u);
				MEMF(g_esp + 0x68u) = (float)f1;
				MEM32(g_esp + 0x11Cu) = ecx;
				MEM32(g_esp + 0x54u) = g_esp + 0x120u;
				MEMF(g_esp + 0x64u) = (float)-f0;
				MEM32(g_esp + 0x114u) = edx;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x58u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t23 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t23;
				eax = MEM32(g_esp + 0x74u);
				MEM32(g_esp + 0x130u) = MEM32(g_esp + 0x78u);
				MEM32(g_esp + 0x134u) = eax;
				MEM32(g_esp + 0x12Cu) = edx;
				MEM32(g_esp + 0x54u) = g_esp + 0x138u;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x88u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t24 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t24;
				ecx = MEM32(g_esp + 0x74u);
				MEM32(g_esp + 0x148u) = MEM32(g_esp + 0x50u);
				MEM32(g_esp + 0x14Cu) = ecx;
				MEM32(g_esp + 0x54u) = g_esp + 0x150u;
				MEM32(g_esp + 0x144u) = edx;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x88u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t25 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t25;
				eax = MEM32(g_esp + 0x70u);
				MEM32(g_esp + 0x160u) = MEM32(g_esp + 0x50u);
				MEM32(g_esp + 0x164u) = eax;
				MEM32(g_esp + 0x54u) = g_esp + 0x168u;
				MEM32(g_esp + 0x15Cu) = edx;
				MEM32(g_esp + 0x4Cu) = g_esp + 0x64u;
				MEM32(g_esp + 0x48u) = g_esp + 0x58u;
				ebx_2 = MEM32(g_esp + 0x48u);
				ecx = MEM32(g_esp + 0x4Cu);
				eax = MEM32(g_esp + 0x54u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t26 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t26;
				eax = MEM32(g_esp + 0x70u);
				MEM32(g_esp + 0x174u) = edx;
				edx = MEM32(g_esp + 0x78u);
				MEM32(g_esp + 0x17Cu) = eax;
				MEM32(g_esp + 0x178u) = edx;
				MEM32(g_esp + 0x48u) = 0xC0u;
				MEM32(g_esp + 0x4Cu) = g_esp + 0xC0u;
				x86_rep_movs32(MEM32(g_esp + 0x98u), MEM32(g_esp + 0x4Cu), MEM32(g_esp + 0x48u) >> 2);
				edi_2 = MEM32(g_esp + 0x94u);
				esi_2 = MEM32(g_esp + 0xB0u);
				ecx = MEM32(g_esp + 0x9Cu) + 4u;
				eax = MEM32(g_esp + 0xA8u) + 8u;
				MEM32(g_esp + 0x98u) = MEM32(g_esp + 0x98u) + 0xC0u;
				MEM32(g_esp + 0x9Cu) = ecx;
				MEM32(g_esp + 0xA8u) = eax;
			}
			esi_2 = MEM32(esi_2 + 0x40u);
			MEM32(g_esp + 0xB0u) = esi_2;
			if (esi_2 == 0u)
				break;
			esi_2 = MEM32(g_esp + 0xB0u);
			ebx_2 = MEM32(g_esp + 0xB4u);
		}
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	DoNothing();
	eax = MEM32(g_esp + 0xA0u);
	g_esp = g_esp + 4u;
	if ((int32_t)eax <= 0)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi_2 = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2 + 0xC8u;
	material = MEM32(g_esp);
	camera_2 = MEM32(g_esp + 4u);
	RenderMaterialBind(material, camera_2, &ignored, &ignored_2, &ebx_2, &ebp_2, &esi_2, &edi_2);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	lights = MEM32(g_esp);
	more_lights = MEM32(g_esp + 4u);
	count = MEM32(g_esp + 8u);
	LightEnableFromObjectLists(lights, more_lights, count);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	matrix = MEM32(g_esp);
	TransformSetOrDefault(matrix);
	g_esp = g_esp + 0x18u;
	if (((MEM32(edi_2 + 0xECu) >> 8) & 1u) == 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		matrix = MEM32(g_esp);
		WorldTransformSet(matrix);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 2u;
	slot = MEM32(g_esp);
	VertexBufferSetStream(slot);
	g_esp = g_esp + 4u;
	if (vcRenderStates(147) != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		vcRenderStates(147) = 0u;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001440BFu, 0);
		g_esp = g_esp + 4u;
	}
	ecx = MEM32(g_esp + 0xA8u);
	edx = MEM32(g_esp + 0x44u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 8u;
	x86_call(D3DDevice_DrawVertices, 0x001440D3u, 0);
	eax = 0x901u;
	g_esp = g_esp + 0xCu;
	if (vcRenderStates(147) != 0x901u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001440EDu, 0);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2 + 0x150u;
	matrix = MEM32(g_esp);
	eax = WorldTransformSet(matrix);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	return eax;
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
	g_eax = vcParticleSystem_InUse(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2));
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
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	vcParticleSystemComputeBounds(&eax_out, &edx_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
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
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	vcParticleSystemStartEmitting(ARG32(0), &edx_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void vcParticleSystemStopEmitting_entry(void)
{
	g_eax = vcParticleSystemStopEmitting(ARG32(0));
	g_esp += 4u;
}

void vcParticleSystemRestart_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ebx = vcParticleSystemRestart(g_edx, g_ebx, g_ebp, ARG32(0));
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
	g_eax = vcParticleSystem_Load(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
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
	g_eax = vcParticleSystemMoved(g_ebx, g_ebp, g_esi, ARG32(0));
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
	g_eax = vcParticleSystemDraw(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
