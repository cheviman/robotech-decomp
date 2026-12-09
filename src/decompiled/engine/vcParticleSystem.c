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
	uint32_t eax = 0, esi = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	g_edx = edx;
	x86_call(crt_calloc, 0x00131F6Eu, 2, 1u, 0x1A8u);
	eax = g_eax;
	esi = eax;
	MEM32(esi + 0xC8u) = 0u;
	MEM32(esi + 0xBCu) = 0u;
	MEM32(esi + 0xC0u) = 0xC11CCCCDu;
	MEM32(esi + 0xC4u) = 0u;
	vcSceneObjectInit(saved_handle, esi, 0x16u);
	MEM32(esi + 0x174u) = 0u;
	MEM32(esi + 0x11Cu) = 0u;
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x160u) = 0xFFFFFFFFu;
	MEM32(esi + 0x164u) = 1u;
	MEM32(esi + 0x168u) = 0x3D4CCCCDu;
	MEM32(esi + 0x16Cu) = 0x3F800000u;
	MEM32(esi + 0x178u) = 0x32u;
	return esi;
}

/* The vcParticleSystem class destroy: lets go of the object it draws with (+0xC8), frees its particle
   array (+0x180), takes it out of the scene and frees it. */
uint32_t vcParticleSystem_Destroy(uint32_t edx, uint32_t handle, uint32_t object)
{
	uint32_t eax = 0, edx_2 = 0, vc_particle_system = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	vc_particle_system = object;
	vcObjectRelease(vcParticleSystem_object(vc_particle_system));
	g_edx = edx;
	x86_call(crt_free, 0x0013201Du, 1, vcParticleSystem_particles(vc_particle_system));
	edx_2 = saved_handle;
	vcSceneObjectRemove(edx_2, vc_particle_system);
	g_edx = edx_2;
	x86_call(crt_free, 0x0013202Eu, 1, vc_particle_system);
	eax = g_eax;
	return eax;
}

/* The vcParticleSystem size in bytes: 0x1F0 and 72 for each of its particles (the room it has, +0x178),
   plus its object size when asked with the children. */
uint32_t vcParticleSystem_GetSize(uint32_t object, uint32_t what)
{
	uint32_t eax = 0, esi = 0, vc_particle_system = 0, what_2 = 0;

	vc_particle_system = object;
	what_2 = what;
	esi = vcParticleSystem_particle_capacity(vc_particle_system) * 9u * 8u + 0x1F0u;
	if (what_2 == 0u)
		return esi;
	eax = vcObjectGetSize(vcParticleSystem_object(vc_particle_system), what_2);
	eax += esi;
	return eax;
}

/* Takes a free particle of a system and sets it at a position with a velocity and a size, its life,
   color, frame and turn from the system's settings; hands back the particle, or 0 when none is free. */
void vcParticleSystemNewParticle(uint32_t ebx, uint32_t edi, uint32_t velocity, uint32_t size, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, ecx_2 = 0, esi = 0, ignored = 0, vector3 = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0, t1 = 0;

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
	f0 = vcRandomSpread();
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
		f0 = vcRandomUnit();
		eax = MEM32(edi + 0x15Cu) * MEM32(edi + 0x158u) - 1u;
		stack = eax;
		f1 = (double)(int32_t)eax;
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
			f0 = vcRandomUnit();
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
		ColorAveragePacked(MEM32(esi + 0x34u), eax, &eax, &ecx_2, &ignored);
		MEM32(esi + 0x34u) = eax;
	}
	if (FLOAT_AT(edi + 0xF0u) >= 1.0)
		MEM32(esi) = MEM32(esi) | 1u;
	else
	{
		f0 = vcRandomUnit();
		if (f0 < FLOAT_AT(edi + 0xF0u))
			MEM32(esi) = MEM32(esi) | 1u;
	}
	ecx_2 = size;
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
	f0 = vcRandomSpread();
	MEMF(esi + 0x38u) = (float)f0;
	f0 = vcRandomSpread();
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
uint32_t vcParticleSystem_InUse(uint32_t handle, uint32_t object, uint32_t time)
{
	uint8_t ebx_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_2 = 0, time_2 = 0;
	uint32_t stack_10C = 0, saved_time = 0, saved_handle = 0;
	float stack_1FFFFC = 0;
	uint8_t t1 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0;

	g_esp = g_esp - 0x108u;
	frame = g_esp;
	saved_handle = handle;
	saved_time = time;
	object_2 = object;
	t1 = MEM8(object_2 + 0xECu) & 4u;
	MEM32(frame + 0x20u) = object_2;
	if (t1 != 0u)
	{
		g_esp = g_esp + 0x108u;
		return 0u;
	}
	ecx = MEM32(object_2 + 0x188u);
	MEM32(frame + 0xB8u) = object_2 + 0x194u;
	MEM32(frame + 0xA8u) = object_2 + 0x24u;
	MEM32(object_2 + 0x188u) = ecx + 0x21u;
	ebx = MEM32(frame + 0xA8u);
	ecx = MEM32(frame + 0xB8u);
	eax = frame + 0xD4u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round(FLOAT_AT(object_2 + 0x130u) * 30.30303f);
	MEM32(frame + 0xA8u) = frame + 0xD4u;
	stack_1FFFFC = (float)f0;
	MEM32(frame + 0xB8u) = frame + 0xD4u;
	ebx = MEM32(frame + 0xA8u);
	eax = MEM32(frame + 0xB8u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * stack_1FFFFC);
	t3 = x87_round(FLOAT_AT(ebx + 8u) * stack_1FFFFC);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack_1FFFFC);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	MEM32(frame + 0xA8u) = object_2 + 0xBCu;
	MEM32(frame + 0xB8u) = frame + 0xC8u;
	ebx = MEM32(frame + 0xA8u);
	eax = MEM32(frame + 0xB8u);
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	ebx = MEM32(object_2 + 0xECu);
	if ((ebx & 0x30u) == 0u)
	{
		if ((ebx & 8u) == 0u)
		{
			time_2 = time;
			edx = time_2 - MEM32(object_2 + 0x190u);
			f0 = (double)(int32_t)edx;
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			esi = x87_ftol(x87_round(x87_round(f0 * 0.001f) * FLOAT_AT(object_2 + 0x104u)));
			if ((int32_t)esi > 0)
				MEM32(object_2 + 0x190u) = time_2;
			eax = MEM32(object_2 + 0x100u);
			if (eax != 0u && eax < MEM32(object_2 + 0x188u))
				esi = 0u;
		}
		else
		{
			esi = x87_ftol(FLOAT_AT(object_2 + 0x104u));
			MEM32(object_2 + 0xECu) = ebx & ~0x1000u;
		}
		MEM32(frame + 0xB8u) = 0u;
		if ((int32_t)esi > 0)
		{
			stack_10C = object_2 + 0x24u;
			MEM32(frame + 0x58u) = frame + 0x78u;
			MEM32(frame + 0x54u) = frame + 0x84u;
			MEM32(frame + 0x68u) = frame + 0xE0u;
			MEM32(frame + 0x50u) = frame + 0xBCu;
			ecx = frame + 0xBCu;
			MEM32(frame + 0xFCu) = ecx;
			MEM32(frame + 0x100u) = frame + 0xD4u;
			MEM32(frame + 0xF8u) = frame + 0x5Cu;
			do
			{
				f0_2 = vcRandomSpread();
				MEMF(frame + 0x78u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(object_2 + 0xF4u)) * 0.5);
				f0_2 = vcRandomSpread();
				MEMF(frame + 0x7Cu) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(object_2 + 0xF8u)) * 0.5);
				f0_2 = vcRandomSpread();
				MEMF(frame + 0x80u) = (float)x87_round(x87_round(f0_2 * FLOAT_AT(object_2 + 0xFCu)) * 0.5);
				eax = MEM32(frame + 0x54u);
				ebx = MEM32(frame + 0x20u);
				ecx = MEM32(frame + 0x58u);
				edx = stack_10C;
				f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
				t5 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
				MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t5;
				f0_2 = vcRandomUnit();
				stack_1FFFFC = (float)x87_round(f0_2 * 3.1415927f);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(object_2 + 0x12Cu)) * 0.017453292f);
				MEMF(frame + 0xA8u) = (float)f0_2;
				MEMF(frame + 0x1Cu) = (float)x87_sin(f0_2);
				f0_2 = vcRandomSpread();
				f0_2 = x87_round(x87_round(f0_2 * FLOAT_AT(object_2 + 0x124u)) + FLOAT_AT(object_2 + 0x120u));
				MEMF(frame + 0xE0u) = (float)x87_round(x87_round(x87_cos(stack_1FFFFC) * FLOAT_AT(frame + 0x1Cu)) * f0_2);
				MEMF(frame + 0xE4u) = (float)x87_round(x87_round(x87_sin(stack_1FFFFC) * FLOAT_AT(frame + 0x1Cu)) * f0_2);
				MEMF(frame + 0xE8u) = (float)x87_round(x87_cos(FLOAT_AT(frame + 0xA8u)) * f0_2);
				eax = MEM32(frame + 0x50u);
				ebx = MEM32(frame + 0x20u);
				ecx = MEM32(frame + 0x68u);
				f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
				t6 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				ebx = MEM32(frame + 0x100u);
				ecx = MEM32(frame + 0xFCu);
				eax = MEM32(frame + 0xF8u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t7 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				f0_2 = vcRandomSpread();
				ecx = float_to_bits((float)x87_round(x87_round(f0_2 * FLOAT_AT(object_2 + 0x10Cu)) + FLOAT_AT(object_2 + 0x108u)));
				vcParticleSystemNewParticle(frame + 0x84u, object_2, frame + 0x5Cu, ecx, &eax, &ecx);
				if (eax == 0u)
					break;
				eax = MEM32(frame + 0xB8u) + 1u;
				MEM32(frame + 0xB8u) = eax;
			} while ((int32_t)eax < (int32_t)esi);
		}
	}
	eax = MEM32(object_2 + 0x180u);
	esi = MEM32(eax + 0x40u);
	if ((MEM8(object_2 + 0xECu) & 1u) != 0u)
	{
		MEM32(frame + 0x90u) = 0x7F7FFFFFu;
		MEM32(frame + 0x94u) = 0x7F7FFFFFu;
		MEM32(frame + 0x98u) = 0x7F7FFFFFu;
		MEM32(frame + 0x9Cu) = 0xFF7FFFFFu;
		MEM32(frame + 0xA0u) = 0xFF7FFFFFu;
		MEM32(frame + 0xA4u) = 0xFF7FFFFFu;
	}
	if (esi != 0u)
	{
		do
		{
			edx = MEM32(esi + 0x30u) - 0x21u;
			MEM32(esi + 0x30u) = edx;
			if ((int32_t)edx > 0)
			{
				MEM32(frame + 0xACu) = MEM32(esi + 4u);
				MEM32(frame + 0xB0u) = MEM32(esi + 8u);
				MEM32(frame + 0xB4u) = MEM32(esi + 0xCu);
				edx = esi + 0x1Cu;
				MEM32(frame + 0xFCu) = frame + 0xC8u;
				MEM32(frame + 0xF8u) = edx;
				MEM32(frame + 0x100u) = edx;
				ebx = MEM32(frame + 0xF8u);
				ecx = MEM32(frame + 0xFCu);
				eax = MEM32(frame + 0x100u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t8 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t8;
				if (FLOAT_AT(object_2 + 0x128u) > 0.0f)
				{
					f0 = -FLOAT_AT(object_2 + 0x128u);
					if (!(f0 > FLOAT_AT(edx)))
					{
						if (!(FLOAT_AT(edx) > FLOAT_AT(object_2 + 0x128u)))
							f0 = FLOAT_AT(edx);
						else
							f0 = FLOAT_AT(object_2 + 0x128u);
					}
					MEMF(edx) = (float)f0;
					f0 = -FLOAT_AT(object_2 + 0x128u);
					if (!(f0 > FLOAT_AT(esi + 0x20u)))
					{
						if (!(FLOAT_AT(esi + 0x20u) > FLOAT_AT(object_2 + 0x128u)))
							f0 = FLOAT_AT(esi + 0x20u);
						else
							f0 = FLOAT_AT(object_2 + 0x128u);
					}
					MEMF(esi + 0x20u) = (float)f0;
					f0 = -FLOAT_AT(object_2 + 0x128u);
					if (!(f0 > FLOAT_AT(esi + 0x24u)))
					{
						if (!(FLOAT_AT(esi + 0x24u) > FLOAT_AT(object_2 + 0x128u)))
							f0 = FLOAT_AT(esi + 0x24u);
						else
							f0 = FLOAT_AT(object_2 + 0x128u);
					}
					MEMF(esi + 0x24u) = (float)f0;
				}
				MEM32(frame + 0xF8u) = edx;
				edx = esi + 4u;
				MEM32(frame + 0x50u) = 0x3D072B02u;
				MEM32(frame + 0xFCu) = edx;
				MEM32(frame + 0x100u) = edx;
				ebx = MEM32(frame + 0xF8u);
				ecx = MEM32(frame + 0xFCu);
				eax = MEM32(frame + 0x100u);
				t9 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x50u)) + FLOAT_AT(ecx));
				t10 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x50u)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x50u)) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t9;
				MEMF(eax + 4u) = (float)t10;
				if ((MEM8(object_2 + 0xECu) & 2u) != 0u)
				{
					MEM32(frame + 0xFCu) = esi + 0x10u;
					MEM32(frame + 0xF8u) = edx;
					MEM32(frame + 0x100u) = frame + 0x5Cu;
					ebx = MEM32(frame + 0xF8u);
					ecx = MEM32(frame + 0xFCu);
					eax = MEM32(frame + 0x100u);
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					t11 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t11;
					MEM32(frame + 0x100u) = frame + 0x5Cu;
					ebx = MEM32(frame + 0x100u);
					f0 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t12 = x87_round(FLOAT_AT(ebx + 4u) * f1);
						t13 = x87_round(f3 * FLOAT_AT(ebx));
						MEMF(ebx + 8u) = (float)x87_round(FLOAT_AT(ebx + 8u) * f3);
						MEMF(ebx + 4u) = (float)t12;
						MEMF(ebx) = (float)t13;
						stack_1FFFFC = (float)f0;
					}
					else
						stack_1FFFFC = (float)f0;
					f0 = stack_1FFFFC;
					if (stack_1FFFFC > FLOAT_AT(object_2 + 0x168u))
						f0 = FLOAT_AT(object_2 + 0x168u);
					if (f0 > 0.0001f)
					{
						MEMF(frame + 0x100u) = (float)-f0;
						MEM32(frame + 0x68u) = frame + 0x5Cu;
						MEM32(frame + 0xF8u) = edx;
						MEM32(frame + 0xFCu) = esi + 0x10u;
						ebx = MEM32(frame + 0x68u);
						ecx = MEM32(frame + 0xF8u);
						eax = MEM32(frame + 0xFCu);
						t14 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x100u)) + FLOAT_AT(ecx));
						t15 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x100u)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x100u)) + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t14;
						MEMF(eax + 4u) = (float)t15;
					}
				}
				if ((MEM8(esi) & 1u) != 0u)
				{
					ecx = MEM32(frame + 0xB0u);
					MEM32(frame + 0x24u) = 0u;
					MEM32(frame + 0x28u) = 0u;
					MEM32(frame + 0x2Cu) = 0u;
					MEM32(frame + 0x30u) = 0u;
					MEM32(frame + 0x34u) = 0u;
					MEM32(frame + 0x38u) = 0u;
					MEM32(frame + 0x3Cu) = 0u;
					MEM32(frame + 0x40u) = 0u;
					MEM32(frame + 0x44u) = 0u;
					MEM32(frame + 0x48u) = 0u;
					MEM32(frame + 0x4Cu) = 0u;
					MEM32(frame) = MEM32(frame + 0xACu);
					eax = MEM32(frame + 0xB4u);
					MEM32(frame + 4u) = ecx;
					MEM32(frame + 0xF8u) = edx;
					MEM32(frame + 8u) = eax;
					MEM32(frame + 0xFCu) = frame + 0xACu;
					MEM32(frame + 0x100u) = frame + 0xCu;
					ebx = MEM32(frame + 0xF8u);
					ecx = MEM32(frame + 0xFCu);
					eax = MEM32(frame + 0x100u);
					f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
					t16 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t16;
					MEM32(frame + 0x100u) = frame + 0xCu;
					ebx = MEM32(frame + 0x100u);
					f0 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
					if (!(0.0f >= f0))
					{
						f0 = x87_round(sqrt(f0));
						f1 = x87_round(1.0 / f0);
						f3 = f1;
						t17 = x87_round(FLOAT_AT(ebx + 4u) * f1);
						t18 = x87_round(f3 * FLOAT_AT(ebx));
						MEMF(ebx + 8u) = (float)x87_round(FLOAT_AT(ebx + 8u) * f3);
						MEMF(ebx + 4u) = (float)t17;
						MEMF(ebx) = (float)t18;
						MEMF(frame + 0x54u) = (float)f0;
					}
					else
						MEMF(frame + 0x54u) = (float)f0;
					edx = MEM32(object_2 + 0x170u);
					eax = MEM32(object_2 + 0x174u);
					MEM32(frame + 0x18u) = MEM32(frame + 0x54u);
					MEM32(frame + 0x24u) = edx;
					MEM32(frame + 0x2Cu) = eax;
					SceneHitTreeRaycast(frame, 0u, frame + 0x24u, &eax, &ignored);
					if (eax != 0u && FLOAT_AT(frame + 0x34u) > 0.0001f)
					{
						ecx = MEM32(esi + 0x20u);
						edx = MEM32(esi + 0x24u);
						MEM32(frame + 0x6Cu) = MEM32(esi + 0x1Cu);
						MEM32(frame + 0x70u) = ecx;
						MEM32(frame + 0x74u) = edx;
						VectorNormalize(frame + 0x6Cu, &ignored_2, &f0_2);
						MEMF(frame + 0x68u) = (float)f0_2;
						MEM32(frame + 0x58u) = 0xBF800000u;
						MEM32(frame + 0xFCu) = frame + 0x6Cu;
						MEM32(frame + 0x100u) = frame + 0x6Cu;
						ebx = MEM32(frame + 0xFCu);
						eax = MEM32(frame + 0x100u);
						f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x58u));
						t19 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x58u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x58u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t19;
						ecx = MEM32(frame + 0x3Cu);
						edx = MEM32(frame + 0x40u);
						MEM32(frame + 0x84u) = MEM32(frame + 0x38u);
						MEM32(frame + 0x88u) = ecx;
						MEM32(frame + 0x8Cu) = edx;
						MEM32(frame + 0x100u) = frame + 0x84u;
						MEM32(frame + 0xFCu) = frame + 0x6Cu;
						ebx = MEM32(frame + 0xFCu);
						ecx = MEM32(frame + 0x100u);
						MEMF(frame + 0xB8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
						f0 = FLOAT_AT(frame + 0xB8u);
						MEM32(frame + 0xF8u) = frame + 0x84u;
						MEMF(frame + 0x100u) = (float)x87_round(f0 + f0);
						MEM32(frame + 0xFCu) = frame + 0x78u;
						ebx = MEM32(frame + 0xF8u);
						eax = MEM32(frame + 0xFCu);
						f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x100u));
						t20 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x100u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x100u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t20;
						MEM32(frame + 0xF8u) = frame + 0x78u;
						edx = esi + 0x1Cu;
						MEM32(frame + 0xFCu) = frame + 0x6Cu;
						MEM32(frame + 0x100u) = edx;
						ebx = MEM32(frame + 0xF8u);
						ecx = MEM32(frame + 0xFCu);
						eax = MEM32(frame + 0x100u);
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						t21 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t21;
						MEM32(frame + 0xFCu) = edx;
						MEM32(frame + 0x100u) = edx;
						ebx = MEM32(frame + 0xFCu);
						eax = MEM32(frame + 0x100u);
						f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 0x68u));
						t22 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 0x68u));
						MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 0x68u));
						MEMF(eax + 4u) = (float)f1;
						MEMF(eax + 8u) = (float)t22;
						edx = MEM32(frame + 0x48u);
						eax = esi + 4u;
						MEM32(eax) = MEM32(frame + 0x44u);
						ecx = MEM32(frame + 0x4Cu);
						MEM32(esi + 8u) = edx;
						edx = MEM32(frame + 0x44u);
						MEM32(esi + 0xCu) = ecx;
						ecx = MEM32(frame + 0x48u);
						MEM32(esi + 0x10u) = edx;
						edx = MEM32(frame + 0x4Cu);
						MEM32(esi + 0x14u) = ecx;
						MEM32(esi + 0x18u) = edx;
						ecx = MEM32(object_2 + 0x1A0u);
						if (ecx != 0u)
						{
							eax = x86_icall(ecx, 0x00132B42u, 0x00132B44u, 6, saved_handle, frame + 0x24u, eax, frame + 0x84u, MEM32(frame + 0xB8u), MEM32(object_2 + 0x1A4u));
							if (eax == 0u)
								MEM32(esi + 0x30u) = eax;
						}
					}
				}
				ebx_2 = (uint8_t)MEM32(object_2 + 0xECu);
				if ((ebx_2 & 1u) != 0u)
				{
					BoxAddPoint(eax, esi + 4u, frame + 0x90u);
					if ((ebx_2 & 2u) != 0u)
						BoxAddPoint(eax, esi + 0x10u, frame + 0x90u);
				}
				eax = esi;
				esi = MEM32(esi + 0x40u);
			}
			else
			{
				MEM32(eax + 0x40u) = MEM32(esi + 0x40u);
				MEM32(esi + 0x40u) = MEM32(object_2 + 0x184u);
				ecx = MEM32(object_2 + 0x17Cu);
				MEM32(object_2 + 0x184u) = esi;
				esi = MEM32(eax + 0x40u);
				MEM32(object_2 + 0x17Cu) = ecx - 1u;
			}
		} while (esi != 0u);
	}
	if ((MEM8(object_2 + 0xECu) & 1u) != 0u)
	{
		f0 = x87_round(FLOAT_AT(object_2 + 0x10Cu) + FLOAT_AT(object_2 + 0x108u));
		MEM32(frame + 0x100u) = frame + 0xECu;
		MEMF(frame + 0xECu) = (float)f0;
		MEM32(frame + 0xFCu) = frame + 0x90u;
		MEMF(frame + 0xF0u) = (float)f0;
		MEMF(frame + 0xF4u) = (float)f0;
		ebx = MEM32(frame + 0xFCu);
		ecx = MEM32(frame + 0x100u);
		eax = frame + 0x90u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t23 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t23;
		MEM32(frame + 0x100u) = frame + 0xECu;
		MEM32(frame + 0xFCu) = frame + 0x9Cu;
		ebx = MEM32(frame + 0xFCu);
		ecx = MEM32(frame + 0x100u);
		eax = frame + 0x9Cu;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t24 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t24;
		BoundingBoxTransformToLocal(object_2 + 0x60u, frame + 0x90u, object_2, object_2 + 0x24u);
		SceneObjectInsertBoundsAndHitBounds(object_2, object_2, object_2 + 0x24u, &ignored_2, &ignored_3);
	}
	ecx = MEM32(object_2 + 0x28u);
	eax = object_2 + 0x24u;
	MEM32(object_2 + 0x194u) = MEM32(object_2 + 0x24u);
	edx = MEM32(object_2 + 0x2Cu);
	MEM32(object_2 + 0x198u) = ecx;
	MEM32(object_2 + 0x19Cu) = edx;
	MEM32(object_2 + 0x18Cu) = saved_time;
	ecx = MEM32(object_2 + 0x100u);
	if (ecx == 0u || MEM32(object_2 + 0x188u) <= MEM32(object_2 + 0x114u) + MEM32(object_2 + 0x110u) + ecx)
	{
		if ((MEM8(object_2 + 0xECu) & 0x10u) == 0u || MEM32(object_2 + 0x17Cu) != 0u)
		{
			g_esp = g_esp + 0x108u;
			return 1u;
		}
		g_esp = g_esp + 0x108u;
		return 0u;
	}
	MEM32(object_2 + 0x60u) = 0x7F7FFFFFu;
	MEM32(object_2 + 0x64u) = 0x7F7FFFFFu;
	MEM32(object_2 + 0x68u) = 0x7F7FFFFFu;
	MEM32(object_2 + 0x6Cu) = 0xFF7FFFFFu;
	MEM32(object_2 + 0x70u) = 0xFF7FFFFFu;
	MEM32(object_2 + 0x74u) = 0xFF7FFFFFu;
	SceneObjectInsertBoundsAndHitBounds(object_2, object_2, eax, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x108u;
	return 0u;
}

/* Culls the system's box against the view and queues its draw. */
uint32_t vcParticleSystemQueueDraw(uint32_t handle, uint32_t view, uint32_t visible)
{
	uint32_t zero = 0;
	uint32_t draw_record = 0, draw_record_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, handle_2 = 0, ignored = 0, ignored_2 = 0, view_2 = 0;
	uint32_t saved_visible = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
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
	PlaneSetTransformInverse(frame + 0x18u, view_2 + 0x90u, edi, edi + 0x24u);
	if (saved_visible == 0u)
	{
		BoxClassifyAgainstPlanes(frame + 0x18u, edi + 0x60u, &eax, &ignored_2);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x78u;
			return eax;
		}
		zero = eax - 2u == 0u;
		ebp = (((zero == 0u) - 1u) & 0x1Fu) + 0x60u;
	}
	BoxGetCornersByDirection(edi + 0x60u, frame + 0x18u, frame, frame + 0xCu, &ignored, &edx);
	draw_record = ArrayAppendSlot(edx, view_2, 1u);
	draw_record_2 = draw_record;
	DrawRecord_draw(draw_record_2) = vcParticleSystemDraw_VA;
	DrawRecord_object(draw_record_2) = handle_2;
	MEM32(draw_record_2 + 0x48u) = 0u;
	ebx = frame + 0x18u;
	ecx = frame;
	DrawRecord_depth(draw_record_2) = (float)x87_round((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) - FLOAT_AT(frame + 0x24u));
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
void vcParticleSystemComputeBounds(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = *p_eax;
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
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
	eax_2 = MEM32(esi + 0x180u);
	*p_edx = esi + 0xF4u;
	stack_8C = *p_edx;
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x68u;
		*p_eax = eax_2;
		return;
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
	*p_edx = stack_78;
	t3 = x87_round(x87_float(stack_84) - f0);
	MEM32(esi + 0x70u) = *p_edx;
	stack_74 = float_to_bits((float)x87_round(f0 + x87_float(stack_74)));
	eax_2 = stack_74;
	MEM32(esi + 0x74u) = eax_2;
	MEMF(esi + 0x60u) = (float)x87_round(x87_float(stack_88) - f0);
	MEMF(esi + 0x64u) = (float)t3;
	SceneObjectInsertBoundsAndHitBounds(esi, esi, esi + 0x24u, &eax_2, p_edx);
	g_esp = g_esp + 0x68u;
	*p_eax = eax_2;
}

/* Gives a particle system room for a number of particles (particle_capacity, a new array only when it
   changes), with every particle free and its age at 0. */
void vcParticleSystemSetCount(uint32_t edx, uint32_t handle, uint32_t count)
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
	if (MEM32(esi + 0x178u) != count_2)
	{
		edx_2 = MEM32(esi + 0x180u);
		g_edx = edx_2;
		x86_call(crt_free, 0x001333D3u, 1, edx_2);
		edx_2 = g_edx;
		g_edx = edx_2;
		x86_call(crt_calloc, 0x001333DEu, 2, count_2 + 1u, 0x48u);
		eax = g_eax;
		MEM32(esi + 0x178u) = count_2;
		MEM32(esi + 0x180u) = eax;
		ObjectBuildElementFreeList(esi);
		MEM32(esi + 0x188u) = 0u;
		return;
	}
	if (MEM32(esi + 0x180u) == 0u)
	{
		g_edx = edx;
		x86_call(crt_calloc, 0x001333FCu, 2, count_2 + 1u, 0x48u);
		eax = g_eax;
		MEM32(esi + 0x180u) = eax;
	}
	ObjectBuildElementFreeList(esi);
	MEM32(esi + 0x188u) = 0u;
}

/* Lets the system make particles again (clears bit 0x20), counting and timing from now. */
uint32_t vcParticleSystemStartEmitting(uint32_t handle)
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
				eax = handle_2;
				vcParticleSystemComputeBounds(&eax, &edx);
			}
			vcObjectReleaseLater(handle_2, 0u);
			return edx;
		}
	}
	edx = MEM32(eax + 0x28u);
	MEM32(eax + 0x194u) = MEM32(eax + 0x24u);
	MEM32(eax + 0x19Cu) = MEM32(eax + 0x2Cu);
	t1 = MEM8(eax + 0xECu) & 1u;
	MEM32(eax + 0x198u) = edx;
	if (t1 == 0u)
	{
		eax = handle_2;
		vcParticleSystemComputeBounds(&eax, &edx);
	}
	vcObjectReleaseLater(handle_2, 0u);
	return edx;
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
void vcParticleSystemRestart(uint32_t edx, uint32_t handle)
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
	vcParticleSystemSetCount(edx, handle_2, MEM32(eax + 0x178u));
	vcParticleSystemStartEmitting(handle_2);
}

/* Pauses a particle system (its update stops, its age keeping the time it had run) or lets it go on,
   spawning from now and back in the update queue. */
void vcParticleSystemSetPaused(uint32_t handle, uint32_t paused)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle_2 = 0;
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
			MEM32(eax + 0xECu) = edx & ~4u;
			MEM32(eax + 0x18Cu) = ecx;
			MEM32(eax + 0x190u) = ecx;
			vcObjectReleaseLater(handle_2, 0u);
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
	uint32_t eax = 0, ecx = 0, edi = 0, handle_2 = 0, ignored = 0, position_2 = 0;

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
	vcParticleSystemNewParticle(position_2, edi, velocity, size, &eax, &ignored);
	g_eax = eax;
	vcObjectReleaseLater(handle_2, 0u);
	return eax;
}

/* The vcParticleSystem class copy: fills the new system from the given one (0x6A words), takes a
   reference on its object, clears its particles and counters and makes room for the same number of
   particles (vcParticleSystemSetCount), then copies the scene object part. */
uint32_t vcParticleSystem_Copy(uint32_t handle, uint32_t source)
{
	uint32_t ebx = 0, ecx = 0, handle_2 = 0, particle_capacity = 0, vc_particle_system = 0;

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
	vcObjectAddRef(MEM32(ebx + 0xC8u));
	vc_particle_system = source;
	MEM32(ebx + 0x1A0u) = 0u;
	MEM32(ebx + 0x1A4u) = 0u;
	MEM32(ebx + 0x184u) = 0u;
	MEM32(ebx + 0x180u) = 0u;
	MEM32(ebx + 0x178u) = 0u;
	MEM32(ebx + 0x17Cu) = 0u;
	MEM32(ebx + 0x188u) = 0u;
	particle_capacity = vcParticleSystem_particle_capacity(vc_particle_system);
	vcParticleSystemSetCount(particle_capacity, handle_2, particle_capacity);
	vcSceneObjectCopy(handle_2, vc_particle_system);
	return ebx;
}

/* The vcParticleSystem class load: hands back 0 for a file older than version 3; otherwise reads its
   settings (a triple at +0xBC, the object it draws its particles with at +0xC8 through vcObjectLoad, the
   particle count, then words and triples from +0xEC on, the newer ones by version), and makes room for
   that many particles (vcParticleSystemSetCount). Hands back 1. */
uint32_t vcParticleSystem_Load(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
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
	ebp = ebx + 0xF4u;
	edi = ebx + 0x108u;
	if (MEM32(frame + 8u) < 3u)
	{
		g_esp = g_esp + 0x1Cu;
		return 0u;
	}
	esi = MEM32(frame + 4u);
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
	vcFileReadU32(esi, edi + 0x60u);
	edx = g_edx;
	ebx = MEM32(frame + 8u);
	if (ebx < 4u)
	{
		MEM32(edi + 0x64u) = 0x3F800000u;
		MEM32(edi + 0x14u) = 0u;
	}
	else
	{
		vcFileReadU32(esi, edi + 0x64u);
		vcFileReadU32(esi, edi + 0x14u);
		edx = g_edx;
	}
	if (ebx >= 5u)
	{
		vcFileReadU32(esi, edi + 0x6Cu);
		edx = g_edx;
	}
	if (ebx >= 6u)
	{
		vcFileReadU32(esi, edi + 0x58u);
		edx = g_edx;
	}
	if (ebx >= 7u)
	{
		vcFileReadU32(esi, edi + 0x5Cu);
		edx = g_edx;
	}
	vcParticleSystemSetCount(edx, MEM32(frame), MEM32(frame + 0xCu));
	g_esp = g_esp + 0x1Cu;
	return 1u;
}

/* The vcParticleSystem class reload: skips the 12 bytes of its own settings, reloads the object it draws
   with (+0xC8) and sizes its particle array again (vcParticleSystemSetCount). Hands back 1. */
uint32_t vcParticleSystem_Reload(uint32_t handle, uint32_t file, uint32_t object)
{
	uint32_t edx = 0, file_2 = 0, vc_particle_system = 0;
	uint32_t saved_handle = 0;

	saved_handle = handle;
	file_2 = file;
	vcFileSkip(file_2, 0xCu);
	vc_particle_system = object;
	vcObjectReload(file_2, vcParticleSystem_object(vc_particle_system));
	edx = saved_handle;
	vcParticleSystemSetCount(edx, edx, vcParticleSystem_particle_capacity(vc_particle_system));
	return 1u;
}

/* The vcParticleSystem's moved callback: computes its bounds again (vcParticleSystemComputeBounds)
   unless it keeps a fixed box. */
uint32_t vcParticleSystemMoved(uint32_t handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0;

	eax = handle;
	if (eax == vcObjectCacheHandle)
	{
		ecx = vcObjectCacheData;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		vcParticleSystemComputeBounds(&eax, &ignored);
		return eax;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		ecx = 0u;
		if ((MEM8(ecx + 0xECu) & 1u) != 0u)
			return eax;
		vcParticleSystemComputeBounds(&eax, &ignored);
		return eax;
	}
	edx = vcClassByType(eax >> 16);
	vcObjectCacheHandle = eax;
	ecx = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	vcObjectCacheData = ecx;
	if ((MEM8(ecx + 0xECu) & 1u) != 0u)
		return eax;
	vcParticleSystemComputeBounds(&eax, &ignored);
	return eax;
}

/* Registers the vcParticleSystem class (type 0xB, room for 0x200 systems) with its callbacks, and its
   object type for the scene with their queue and draw functions. */
uint32_t vcParticleSystem_Register(void)
{
	uint8_t eax_2 = 0, ecx = 0;
	uint32_t eax = 0, edx = 0, frame = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	edx = MEM32(VcParticleSystemText_VA + 0x8u);
	x86_rep_stos32(frame, 0u, 0x17u);
	eax = MEM32(VcParticleSystemText_VA);
	MEM32(frame + 8u) = MEM32(VcParticleSystemText_VA + 0x4u);
	ecx = MEM8(VcParticleSystemText_VA + 0x10u);
	MEM32(frame + 4u) = eax;
	eax = MEM32(VcParticleSystemText_VA + 0xCu);
	MEM8(frame + 0x14u) = ecx;
	MEM32(frame + 0xCu) = edx;
	edx = (edx & ~0xFFFFu) | MEM16(0x1A8CDCu);
	MEM32(frame + 0x10u) = eax;
	eax_2 = MEM8(0x1A8CDEu);
	MEM32(frame + 0x30u) = 4u;
	MEM32(frame + 0x3Cu) = vcParticleSystem_Collect_VA;
	MEM32(frame + 0x54u) = vcParticleSystem_GetSize_VA;
	MEM32(frame + 0x34u) = vcParticleSystem_Create_VA;
	MEM32(frame + 0x4Cu) = vcParticleSystem_Copy_VA;
	MEM32(frame + 0x38u) = vcParticleSystem_Destroy_VA;
	MEM32(frame + 0x40u) = vcParticleSystem_Load_VA;
	MEM32(frame + 0x44u) = vcParticleSystem_Reload_VA;
	MEM32(frame + 0x50u) = vcParticleSystem_InUse_VA;
	MEM32(frame) = 0xBu;
	MEM16(frame + 0x24u) = edx;
	MEM8(frame + 0x26u) = eax_2;
	MEM32(frame + 0x28u) = 7u;
	vcRegisterClass(frame, 0x200u);
	edx = frame + 0x5Cu;
	x86_rep_stos32(frame + 0x5Cu, 0u, 0xAu);
	MEM32(frame + 0x7Cu) = ObjectCacheGetData_VA;
	MEM32(frame + 0x64u) = vcParticleSystemQueueDraw_VA;
	MEM32(frame + 0x60u) = vcParticleSystemMoved_VA;
	MEM32(frame + 0x6Cu) = 0u;
	vcSceneObjectRegisterType(0xBu, edx);
	g_esp = g_esp + 0x84u;
	return edx;
}

/* The collect of vcParticleSystem and vcBeamParticleSystem: collects the one object they draw with
   (+0xC8) and hands back the changed bits with its. */
uint32_t vcParticleSystem_Collect(uint32_t object, uint32_t changed, uint32_t list)
{
	uint32_t eax = 0, object_2 = 0;

	object_2 = vcParticleSystem_object(object);
	eax = vcObjectCollectChanged(object_2, list);
	eax |= changed;
	return eax;
}

/* Takes a free beam of a beam particle system and sets it at a position with a velocity, its life and
   color from the system's settings; hands back the beam, or 0 when none is free. */
void vcBeamParticleSystemNewParticle(uint32_t edi, uint32_t velocity, uint32_t scale, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = *p_eax;
	uint32_t ecx = *p_ecx;
	uint32_t eax_2 = 0, ebx = 0, ecx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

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
	f0 = vcRandomSpread();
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
			f0 = vcRandomUnit();
			MEM32(esi + 0x34u) = MEM32((uint32_t)(edi + x87_ftol(x87_round(f0 * (double)(int32_t)MEM32(edi + 0x134u))) * 4u + 0x138u)) & 0xFFFFFFu;
		}
		else
			MEM32(esi + 0x34u) = MEM32(edi + 0x138u) & 0xFFFFFFu;
	}
	else
		MEM32(esi + 0x34u) = 0xFFFFFFu;
	eax_2 = ColorGetPackedVertexColor();
	ColorAveragePacked(MEM32(esi + 0x34u), eax_2, &eax_2, &ignored, &ignored_2);
	MEM32(esi + 0x34u) = eax_2;
	if (FLOAT_AT(edi + 0xF0u) >= 1.0)
		MEM32(esi) = MEM32(esi) | 1u;
	else
	{
		f0 = vcRandomUnit();
		if (f0 < FLOAT_AT(edi + 0xF0u))
			MEM32(esi) = MEM32(esi) | 1u;
	}
	MEM32(esi + 0x28u) = scale;
	f0 = vcRandomSpread();
	MEMF(esi + 0x38u) = (float)f0;
	f0 = vcRandomSpread();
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
uint32_t vcParticleSystemDraw(uint32_t camera, uint32_t item)
{
	uint16_t eax_2 = 0;
	uint32_t camera_2 = 0, camera_4 = 0, camera_5 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_camera = 0;
	uint32_t t1 = 0, t7 = 0, t8 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0, t18 = 0, t19 = 0, t20 = 0, t21 = 0, t22 = 0, t23 = 0, t24 = 0, t25 = 0;

	g_esp = g_esp - 0x180u;
	frame = g_esp;
	saved_camera = camera;
	eax = MEM32(item + 0x40u);
	if (eax != vcObjectCacheHandle)
	{
		ecx = 0u;
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
			MEM32(frame + 0x50u) = ecx;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			MEM32(frame + 0x50u) = eax;
		}
		edi = MEM32(frame + 0x50u);
	}
	else
	{
		edi = vcObjectCacheData;
		MEM32(frame + 0x50u) = edi;
		ecx = 0u;
	}
	eax = MEM32(edi + 0x180u);
	t1 = MEM32(eax + 0x40u);
	MEM32(frame + 0x58u) = ecx;
	MEM32(frame + 0x64u) = ecx;
	if (t1 == ecx)
	{
		g_esp = g_esp + 0x180u;
		return eax;
	}
	eax = MEM32(edi + 0x118u);
	MEM32(frame + 0x174u) = eax;
	if (eax == ecx)
		MEM32(frame + 0x78u) = 0u;
	else
	{
		MEM32(frame + 0x60u) = eax;
		f0 = (double)(int32_t)MEM32(frame + 0x60u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(frame + 0x78u) = (float)x87_round(255.0 / f0);
	}
	eax = MEM32(edi + 0x11Cu);
	MEM32(frame + 0x178u) = eax;
	if (eax == ecx)
		MEM32(frame + 0x74u) = 0u;
	else
	{
		MEM32(frame + 0x60u) = eax;
		f0 = (double)(int32_t)MEM32(frame + 0x60u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(frame + 0x74u) = (float)x87_round(255.0 / f0);
	}
	ecx = MEM32(edi + 0x158u);
	eax = MEM32(edi + 0x15Cu);
	ebx = ecx * eax;
	MEM32(frame + 0x70u) = ebx;
	if ((int32_t)ebx <= 1)
	{
		MEM32(frame + 0x68u) = 0x3F800000u;
		MEM32(frame + 0x5Cu) = 0x3F800000u;
	}
	else
	{
		MEM32(frame + 0x60u) = ecx;
		f0 = (double)(int32_t)MEM32(frame + 0x60u);
		if ((int32_t)ecx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEM32(frame + 0x60u) = eax;
		MEMF(frame + 0x68u) = (float)x87_round(1.0 / f0);
		f0 = (double)(int32_t)MEM32(frame + 0x60u);
		if ((int32_t)eax < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		MEMF(frame + 0x5Cu) = (float)x87_round(1.0 / f0);
	}
	eax = VertexBufferLockSpace(2u, MEM32(edi + 0x17Cu) << 3, frame);
	MEM32(frame + 0x54u) = eax;
	esi = MEM32(MEM32(edi + 0x180u) + 0x40u);
	MEM32(frame + 0x6Cu) = esi;
	if (esi != 0u)
	{
		for (;;)
		{
			f0 = FLOAT_AT(esi + 0x28u);
			eax_2 = (uint16_t)MEM32(edi + 0xECu);
			f1 = x87_round(1.0 - x87_round((double)(int32_t)MEM32(esi + 0x30u) / (double)(int32_t)MEM32(esi + 0x2Cu)));
			MEMF(frame + 0xCu) = (float)x87_round(x87_round(x87_round(f1 * FLOAT_AT(edi + 0x16Cu)) * f0) + x87_round(x87_round(1.0 - f1) * f0));
			if (((eax_2 >> 8) & 1u) == 0u)
			{
				MEM32(frame + 0x10u) = esi + 4u;
				MEM32(frame + 0x2Cu) = frame + 0x38u;
				ebx = MEM32(frame + 0x10u);
				camera_2 = saved_camera;
				eax = MEM32(frame + 0x2Cu);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(camera_2)[1]);
				t2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(camera_2)[2]);
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(camera_2)[0]);
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t2;
				camera_5 = saved_camera;
				MEM32(frame + 0x2Cu) = frame + 0x38u;
				MEM32(frame + 0x10u) = camera_5 + 0xCu;
				MEM32(frame + 4u) = frame + 0x14u;
				eax = MEM32(frame + 4u);
				ebx = MEM32(frame + 0x10u);
				ecx = MEM32(frame + 0x2Cu);
				t3 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
				t4 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
				t5 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
				t6 = x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t6;
				if (FLOAT_AT(frame + 0x1Cu) < (double)Camera_near_plane(camera_5))
				{
					esi = MEM32(esi + 0x40u);
					MEM32(frame + 0x6Cu) = esi;
					if (esi == 0u)
						break;
					esi = MEM32(frame + 0x6Cu);
					ebx = MEM32(frame + 0x70u);
					continue;
				}
				ebx = MEM32(frame + 0x70u);
			}
			if ((int32_t)ebx <= 1)
			{
				MEM32(frame + 0x34u) = 0u;
				MEM32(frame + 0x30u) = 0u;
			}
			else
			{
				if (MEM32(edi + 0x164u) == 0u)
				{
					eax = MEM32(edi + 0x160u);
					if ((int32_t)eax < 0)
						eax = MEM32(esi + 0x44u);
				}
				else
					eax = x87_ftol(x87_round(x87_round(1.0 - x87_round((double)(int32_t)MEM32(esi + 0x30u) / (double)(int32_t)MEM32(esi + 0x2Cu))) * (double)(int32_t)MEM32(frame + 0x70u)));
				if (eax == ebx)
					eax = ebx - 1u;
				ecx = MEM32(edi + 0x158u);
				t7 = x86_urem64(0u, eax, ecx);
				eax = x86_udiv64(0u, eax, ecx);
				edx = t7;
				MEM32(frame + 8u) = edx;
				f0 = (double)(int32_t)MEM32(frame + 8u);
				if ((int32_t)edx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				f0 = x87_round(f0 * FLOAT_AT(frame + 0x68u));
				MEM32(frame + 8u) = eax;
				MEMF(frame + 0x34u) = (float)f0;
				f0 = (double)(int32_t)MEM32(frame + 8u);
				if ((int32_t)eax < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				MEMF(frame + 0x30u) = (float)x87_round(f0 * FLOAT_AT(frame + 0x5Cu));
			}
			eax = MEM32(esi + 0x30u);
			ecx = MEM32(frame + 0x174u);
			if (ecx <= eax)
			{
				ecx = MEM32(esi + 0x2Cu) - eax;
				t8 = MEM32(frame + 0x178u);
				MEM32(frame + 4u) = ecx;
				if (t8 <= ecx)
					edx = MEM32(esi + 0x34u) | 0xFF000000u;
				else
					edx = (x87_ftol(x87_round((double)(int32_t)MEM32(frame + 4u) * FLOAT_AT(frame + 0x74u))) << 24) | MEM32(esi + 0x34u);
			}
			else
			{
				ecx -= eax;
				MEM32(frame + 8u) = ecx;
				f0 = (double)(int32_t)MEM32(frame + 8u);
				if ((int32_t)ecx < 0)
					f0 = x87_round(f0 + 4.2949673e+09f);
				edx = (x87_ftol(x87_round(255.0 - x87_round(f0 * FLOAT_AT(frame + 0x78u)))) << 24) | MEM32(esi + 0x34u);
			}
			eax_2 = (uint16_t)MEM32(edi + 0xECu);
			MEM32(frame + 0x10u) = frame + 0x7Cu;
			if ((eax_2 & 2u) == 0u)
			{
				f0 = x87_round(FLOAT_AT(frame + 0xCu) * FLOAT_AT(esi + 0x38u));
				ecx = MEM32(frame + 0x34u);
				MEMF(frame + 0xCu) = (float)x87_round(FLOAT_AT(frame + 0xCu) * FLOAT_AT(esi + 0x3Cu));
				if (((eax_2 >> 8) & 1u) != 0u)
				{
					MEMF(frame + 0x7Cu) = (float)x87_round(f0 + FLOAT_AT(esi + 4u));
					f1 = FLOAT_AT(frame + 0xCu);
					MEM32(frame + 0x80u) = MEM32(esi + 8u);
					f1 = x87_round(f1 + FLOAT_AT(esi + 0xCu));
					eax = MEM32(frame + 0x30u);
					MEM32(frame + 0x88u) = edx;
					MEM32(frame + 0x8Cu) = ecx;
					MEMF(frame + 0x84u) = (float)f1;
					MEM32(frame + 0x90u) = eax;
					MEMF(frame + 0x94u) = (float)x87_round(FLOAT_AT(frame + 0xCu) + FLOAT_AT(esi + 4u));
					MEM32(frame + 0x98u) = MEM32(esi + 8u);
					f1 = x87_round(FLOAT_AT(esi + 0xCu) - f0);
					MEM32(frame + 0xA0u) = edx;
					MEM32(frame + 0xA8u) = eax;
					MEMF(frame + 0x9Cu) = (float)f1;
					f1 = x87_round(FLOAT_AT(frame + 0x34u) + FLOAT_AT(frame + 0x68u));
					MEMF(frame + 0xA4u) = (float)f1;
					MEMF(frame + 0xACu) = (float)x87_round(FLOAT_AT(esi + 4u) - f0);
					MEM32(frame + 0xB0u) = MEM32(esi + 8u);
					f2 = x87_round(FLOAT_AT(esi + 0xCu) - FLOAT_AT(frame + 0xCu));
					MEM32(frame + 0xB8u) = edx;
					MEMF(frame + 0xB4u) = (float)f2;
					MEMF(frame + 0xBCu) = (float)f1;
					f1 = x87_round(FLOAT_AT(frame + 0x30u) + FLOAT_AT(frame + 0x5Cu));
					MEMF(frame + 0xC0u) = (float)f1;
					MEMF(frame + 0xC4u) = (float)x87_round(FLOAT_AT(esi + 4u) - FLOAT_AT(frame + 0xCu));
					t9 = f1;
					f1 = f0;
					f0 = t9;
					MEM32(frame + 0xC8u) = MEM32(esi + 8u);
					MEMF(frame + 0xCCu) = (float)x87_round(FLOAT_AT(esi + 0xCu) - -f1);
				}
				else
				{
					f1 = x87_round(FLOAT_AT(frame + 0x14u) + f0);
					MEM32(frame + 0x84u) = MEM32(frame + 0x1Cu);
					eax = MEM32(frame + 0x30u);
					MEM32(frame + 0x8Cu) = ecx;
					MEMF(frame + 0x7Cu) = (float)f1;
					ecx = MEM32(frame + 0x1Cu);
					f1 = FLOAT_AT(frame + 0xCu);
					MEM32(frame + 0x90u) = eax;
					f1 = x87_round(f1 + FLOAT_AT(frame + 0x18u));
					MEM32(frame + 0xA8u) = eax;
					MEM32(frame + 0x88u) = edx;
					MEMF(frame + 0x80u) = (float)f1;
					MEM32(frame + 0x9Cu) = ecx;
					f1 = FLOAT_AT(frame + 0xCu);
					MEM32(frame + 0xA0u) = edx;
					f1 = x87_round(f1 + FLOAT_AT(frame + 0x14u));
					MEM32(frame + 0xB4u) = ecx;
					MEM32(frame + 0xB8u) = edx;
					MEM32(frame + 0xCCu) = ecx;
					MEMF(frame + 0x94u) = (float)f1;
					MEMF(frame + 0x98u) = (float)x87_round(FLOAT_AT(frame + 0x18u) - f0);
					f1 = x87_round(FLOAT_AT(frame + 0x34u) + FLOAT_AT(frame + 0x68u));
					MEMF(frame + 0xA4u) = (float)f1;
					MEMF(frame + 0xACu) = (float)x87_round(FLOAT_AT(frame + 0x14u) - f0);
					MEMF(frame + 0xB0u) = (float)x87_round(FLOAT_AT(frame + 0x18u) - FLOAT_AT(frame + 0xCu));
					MEMF(frame + 0xBCu) = (float)f1;
					f1 = x87_round(FLOAT_AT(frame + 0x30u) + FLOAT_AT(frame + 0x5Cu));
					MEMF(frame + 0xC0u) = (float)f1;
					MEMF(frame + 0xC4u) = (float)x87_round(FLOAT_AT(frame + 0x14u) - FLOAT_AT(frame + 0xCu));
					t10 = f1;
					f1 = f0;
					f0 = t10;
					MEMF(frame + 0xC8u) = (float)x87_round(FLOAT_AT(frame + 0x18u) - -f1);
				}
				ecx = MEM32(frame + 0x34u);
				MEMF(frame + 0xD8u) = (float)f0;
				MEM32(frame + 0xD0u) = edx;
				MEM32(frame + 0xD4u) = ecx;
				MEM32(frame + 4u) = 0x60u;
				MEM32(frame + 8u) = frame + 0x7Cu;
				x86_rep_movs32(MEM32(frame + 0x54u), MEM32(frame + 8u), MEM32(frame + 4u) >> 2);
				edi = MEM32(frame + 0x50u);
				esi = MEM32(frame + 0x6Cu);
				ecx = MEM32(frame + 0x58u) + 2u;
				eax = MEM32(frame + 0x64u) + 4u;
				MEM32(frame + 0x54u) = MEM32(frame + 0x54u) + 0x60u;
				MEM32(frame + 0x58u) = ecx;
				MEM32(frame + 0x64u) = eax;
			}
			else
			{
				MEM32(frame + 0x2Cu) = esi + 0x10u;
				MEM32(frame + 4u) = frame + 0x38u;
				ebx = MEM32(frame + 0x2Cu);
				camera_2 = saved_camera;
				eax = MEM32(frame + 4u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Camera_position(camera_2)[1]);
				t11 = x87_round(FLOAT_AT(ebx + 8u) - (double)Camera_position(camera_2)[2]);
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - (double)Camera_position(camera_2)[0]);
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t11;
				MEM32(frame + 4u) = frame + 0x38u;
				MEM32(frame + 0x2Cu) = saved_camera + 0xCu;
				MEM32(frame + 8u) = frame + 0x44u;
				eax = MEM32(frame + 8u);
				ebx = MEM32(frame + 0x2Cu);
				ecx = MEM32(frame + 4u);
				t12 = x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx + 8u));
				t13 = x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 8u));
				f1 = x87_round(t13 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx))));
				t14 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
				t15 = x87_round(t14 + x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx))));
				MEMF(eax) = (float)x87_round(t12 + x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t15;
				f0 = x87_round(FLOAT_AT(frame + 0x18u) - FLOAT_AT(frame + 0x48u));
				MEM32(frame + 0x28u) = 0u;
				MEMF(frame + 0x20u) = (float)f0;
				f0 = FLOAT_AT(frame + 0x44u);
				MEM32(frame + 8u) = frame + 0x20u;
				f0 = x87_round(f0 - FLOAT_AT(frame + 0x14u));
				MEM32(frame + 4u) = frame + 0x20u;
				MEMF(frame + 0x24u) = (float)f0;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				t16 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
				MEMF(frame + 0x60u) = (float)x87_round(t16 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
				f0 = x87_round(sqrt(FLOAT_AT(frame + 0x60u)));
				if (f0 < 0.0001f)
				{
					esi = MEM32(esi + 0x40u);
					MEM32(frame + 0x6Cu) = esi;
					if (esi == 0u)
						break;
					esi = MEM32(frame + 0x6Cu);
					ebx = MEM32(frame + 0x70u);
					continue;
				}
				f1 = x87_round(FLOAT_AT(frame + 0xCu) / f0);
				MEM32(frame + 0x2Cu) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x20u;
				MEMF(frame + 8u) = (float)f1;
				ebx = MEM32(frame + 0x2Cu);
				eax = MEM32(frame + 4u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(frame + 8u));
				t17 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(frame + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(frame + 8u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t17;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x14u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t18 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t18;
				eax = MEM32(frame + 0x30u);
				MEM32(frame + 0x8Cu) = MEM32(frame + 0x34u);
				MEM32(frame + 0x90u) = eax;
				MEM32(frame + 0x10u) = frame + 0x94u;
				MEM32(frame + 0x88u) = edx;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x44u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t19 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t19;
				f0 = x87_round(FLOAT_AT(frame + 0x34u) + FLOAT_AT(frame + 0x68u));
				MEM32(frame + 0xA8u) = MEM32(frame + 0x30u);
				MEM32(frame + 0x10u) = frame + 0xACu;
				MEMF(frame + 0xCu) = (float)f0;
				MEMF(frame + 0xA4u) = (float)f0;
				MEM32(frame + 0xA0u) = edx;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x44u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t20 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t20;
				f0 = x87_round(FLOAT_AT(frame + 0x30u) + FLOAT_AT(frame + 0x5Cu));
				MEM32(frame + 0xBCu) = MEM32(frame + 0xCu);
				MEM32(frame + 0x10u) = frame + 0xC4u;
				MEMF(frame + 0x2Cu) = (float)f0;
				MEMF(frame + 0xC0u) = (float)f0;
				MEM32(frame + 0xB8u) = edx;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x14u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t21 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t21;
				f0 = FLOAT_AT(frame + 0x24u);
				ecx = MEM32(frame + 0x2Cu);
				f1 = -FLOAT_AT(frame + 0x20u);
				MEM32(frame + 0xD4u) = MEM32(frame + 0x34u);
				MEMF(frame + 0x24u) = (float)f1;
				MEM32(frame + 0xD8u) = ecx;
				MEM32(frame + 0x10u) = frame + 0xDCu;
				MEMF(frame + 0x20u) = (float)-f0;
				MEM32(frame + 0xD0u) = edx;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x14u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t22 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t22;
				eax = MEM32(frame + 0x30u);
				MEM32(frame + 0xECu) = MEM32(frame + 0x34u);
				MEM32(frame + 0xF0u) = eax;
				MEM32(frame + 0xE8u) = edx;
				MEM32(frame + 0x10u) = frame + 0xF4u;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x44u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t23 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t23;
				ecx = MEM32(frame + 0x30u);
				MEM32(frame + 0x104u) = MEM32(frame + 0xCu);
				MEM32(frame + 0x108u) = ecx;
				MEM32(frame + 0x10u) = frame + 0x10Cu;
				MEM32(frame + 0x100u) = edx;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x44u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t24 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t24;
				eax = MEM32(frame + 0x2Cu);
				MEM32(frame + 0x11Cu) = MEM32(frame + 0xCu);
				MEM32(frame + 0x120u) = eax;
				MEM32(frame + 0x10u) = frame + 0x124u;
				MEM32(frame + 0x118u) = edx;
				MEM32(frame + 8u) = frame + 0x20u;
				MEM32(frame + 4u) = frame + 0x14u;
				ebx = MEM32(frame + 4u);
				ecx = MEM32(frame + 8u);
				eax = MEM32(frame + 0x10u);
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t25 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t25;
				eax = MEM32(frame + 0x2Cu);
				MEM32(frame + 0x130u) = edx;
				edx = MEM32(frame + 0x34u);
				MEM32(frame + 0x138u) = eax;
				MEM32(frame + 0x134u) = edx;
				MEM32(frame + 4u) = 0xC0u;
				MEM32(frame + 8u) = frame + 0x7Cu;
				x86_rep_movs32(MEM32(frame + 0x54u), MEM32(frame + 8u), MEM32(frame + 4u) >> 2);
				edi = MEM32(frame + 0x50u);
				esi = MEM32(frame + 0x6Cu);
				ecx = MEM32(frame + 0x58u) + 4u;
				eax = MEM32(frame + 0x64u) + 8u;
				MEM32(frame + 0x54u) = MEM32(frame + 0x54u) + 0xC0u;
				MEM32(frame + 0x58u) = ecx;
				MEM32(frame + 0x64u) = eax;
			}
			esi = MEM32(esi + 0x40u);
			MEM32(frame + 0x6Cu) = esi;
			if (esi == 0u)
				break;
			esi = MEM32(frame + 0x6Cu);
			ebx = MEM32(frame + 0x70u);
		}
	}
	DoNothing();
	eax = MEM32(frame + 0x58u);
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0x180u;
		return eax;
	}
	camera_4 = saved_camera;
	RenderMaterialBind(edi + 0xC8u, camera_4, &ignored, &ignored_2);
	LightEnableFromObjectLists(0u, 0u, 0u);
	TransformSetOrDefault(0u);
	if (((MEM32(edi + 0xECu) >> 8) & 1u) == 0u)
		WorldTransformSet(0u);
	VertexBufferSetStream(2u);
	if (vcRenderStates(147) != 0u)
	{
		vcRenderStates(147) = 0u;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001440BFu, 1, 0u);
	}
	x86_call(D3DDevice_DrawVertices, 0x001440D3u, 3, 8u, MEM32(frame), MEM32(frame + 0x64u));
	eax = 0x901u;
	if (vcRenderStates(147) != 0x901u)
	{
		vcRenderStates(147) = eax;
		x86_call(D3DDevice_SetRenderState_CullMode, 0x001440EDu, 1, eax);
	}
	eax = WorldTransformSet(camera_4 + 0x150u);
	g_esp = g_esp + 0x180u;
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
