/**
 *    Name:        game/weapons.c
 *    Description: the game's weapons, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* The point to shoot at to hit a moving entity: its target_point moved by (its velocity - the shooter's)
   times the shot's time of flight, from a quadratic; its target_point when there is no solution. */
uint32_t EntityComputeLeadPoint(uint32_t shooter_position, uint32_t shooter_velocity, uint32_t target, uint32_t speed, uint32_t aim_point)
{
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0x18u;
	stack_1FFFF8 = target;
	stack_1FFFF4 = speed;
	edx = stack_1FFFF8;
	stack_24 = edx + 0x14u;
	stack_1FFFF8 = g_esp;
	ebx = stack_24;
	ecx = shooter_velocity;
	eax = stack_1FFFF8;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	esi = edx + 0xB8u;
	stack_24 = esi;
	stack_1FFFF8 = g_esp + 0xCu;
	ebx = stack_24;
	ecx = shooter_position;
	eax = stack_1FFFF8;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	stack_1FFFF8 = g_esp;
	stack_24 = g_esp;
	ebx = stack_24;
	ecx = stack_1FFFF8;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_round(x87_float(stack_1FFFF4) * x87_float(stack_1FFFF4));
	stack_1FFFF4 = g_esp;
	f0 = x87_round(x87_float(stack) - f0);
	stack = g_esp + 0xCu;
	stack_1FFFF8 = float_to_bits((float)f0);
	ebx = stack;
	ecx = stack_1FFFF4;
	t4 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_24 = float_to_bits((float)x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	f0 = x87_float(stack_24);
	stack = g_esp + 0xCu;
	stack_1C = g_esp + 0xCu;
	stack_1FFFF4 = float_to_bits((float)x87_round(f0 + f0));
	ebx = stack_1C;
	ecx = stack;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_24 = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (!(fabs(x87_float(stack_1FFFF8)) < 0.0001f))
	{
		f0 = x87_round(x87_round(x87_float(stack_1FFFF4) * x87_float(stack_1FFFF4)) - x87_round(x87_round(x87_float(stack_24) * x87_float(stack_1FFFF8)) * 4.0));
		stack_1C = float_to_bits((float)f0);
		if (f0 >= 0.0f)
		{
			f0 = x87_float(stack_1FFFF8);
			f0 = x87_round(1.0 / x87_round(f0 + f0));
			f1 = x87_round(sqrt(x87_float(stack_1C)));
			stack_1FFFF8 = float_to_bits((float)x87_round(x87_round(f1 - x87_float(stack_1FFFF4)) * f0));
			f0 = x87_round(f0 * x87_round(-x87_float(stack_1FFFF4) - f1));
			eax_2 = (uint16_t)x87_status(f0, 0.0f, 1u);
			if (!(x87_float(stack_1FFFF8) >= 0.0f))
			{
				if (((eax_2 >> 8) & 1u) == 0u)
				{
					stack_1FFFF4 = float_to_bits((float)f0);
					if (!(f0 <= 0.0001f))
					{
						stack_1C = g_esp;
						stack_1FFFF8 = esi;
						ebx = stack_1C;
						ecx = stack_1FFFF8;
						eax = aim_point;
						t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF4));
						t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx));
						t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx + 4u));
						MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
						MEMF(eax) = (float)t7;
						MEMF(eax + 4u) = (float)t8;
						g_esp = g_esp + 0x18u;
						return eax;
					}
				}
			}
			else if (((eax_2 >> 8) & 1u) != 0u || x87_float(stack_1FFFF8) < f0)
			{
				f0 = x87_float(stack_1FFFF8);
				stack_1FFFF4 = float_to_bits((float)f0);
				if (!(f0 <= 0.0001f))
				{
					stack_1C = g_esp;
					stack_1FFFF8 = esi;
					ebx = stack_1C;
					ecx = stack_1FFFF8;
					eax = aim_point;
					t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF4));
					t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx));
					t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t7;
					MEMF(eax + 4u) = (float)t8;
					g_esp = g_esp + 0x18u;
					return eax;
				}
			}
			else
			{
				stack_1FFFF4 = float_to_bits((float)f0);
				if (!(f0 <= 0.0001f))
				{
					stack_1C = g_esp;
					stack_1FFFF8 = esi;
					ebx = stack_1C;
					ecx = stack_1FFFF8;
					eax = aim_point;
					t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF4));
					t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx));
					t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t7;
					MEMF(eax + 4u) = (float)t8;
					g_esp = g_esp + 0x18u;
					return eax;
				}
			}
		}
	}
	else if (fabs(x87_float(stack_1FFFF4)) > 0.0001f)
	{
		f0 = -x87_round(x87_float(stack_24) / x87_float(stack_1FFFF4));
		stack_1FFFF4 = float_to_bits((float)f0);
		if (!(f0 <= 0.0001f))
		{
			stack_1C = g_esp;
			stack_1FFFF8 = esi;
			ebx = stack_1C;
			ecx = stack_1FFFF8;
			eax = aim_point;
			t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF4));
			t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx));
			t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF4)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t7;
			MEMF(eax + 4u) = (float)t8;
			g_esp = g_esp + 0x18u;
			return eax;
		}
	}
	eax = aim_point;
	MEM32(eax) = MEM32(esi);
	MEM32(eax + 4u) = MEM32(edx + 0xBCu);
	MEM32(eax + 8u) = MEM32(edx + 0xC0u);
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Resolves the entity handle at owner+0x198 through EntityAIPoolGet(0x2AEB60, ...) and, unless the
   owner's flags 0x88000 are set, solves the quadratic time-of-flight to that entity's position and
   velocity with VectorScaleAdd, seeding the aim with vcRandomCosmeticSpread/vcRandomCosmeticUnit spread,
   and writes the resulting three-float aim vector to the caller's pointer. */
uint32_t WeaponComputeInterceptAimPoint(uint32_t eax, uint32_t ecx, uint32_t shooter, uint32_t target, uint32_t speed, uint32_t aim_point)
{
	uint16_t eax_3 = 0;
	uint32_t eax_2 = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, entity_ai = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, saved_aim_point = 0, saved_speed = 0, saved_target = 0, stack_200000 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x30u;
	stack_200000 = shooter;
	saved_target = target;
	saved_speed = speed;
	saved_aim_point = aim_point;
	esi = stack_200000;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	EntityAIPoolGet(EntityAIs_VA, MEM32(esi + 0x198u), &eax_2, &ecx);
	entity_ai = eax_2;
	if (entity_ai == 0u || (MEM32(esi + 4u) & 0x88000u) != 0u)
	{
		eax = EntityComputeLeadPoint(esi + 8u, esi + 0x14u, saved_target, saved_speed, saved_aim_point);
		g_esp = g_esp + 0x30u;
		return eax;
	}
	t1 = FLOAT_AT(esi + 0x24Cu);
	f0 = FLOAT_AT(esi + 0x24Cu);
	if (!(t1 < 0.0f))
	{
		f0 = x87_round(f0 - 0.5);
		if (!(f0 < 0.0f))
		{
			if (f0 > FLOAT_AT(esi + 0x24Cu))
				f0 = FLOAT_AT(esi + 0x24Cu);
		}
		else
			f0 = 0.0f;
	}
	else
	{
		f0 = x87_round(f0 + 0.5);
		if (f0 < FLOAT_AT(esi + 0x24Cu))
			f0 = FLOAT_AT(esi + 0x24Cu);
		else if (f0 > 0.0f)
			f0 = 0.0f;
	}
	MEMF(esi + 0x24Cu) = (float)f0;
	t2 = FLOAT_AT(esi + 0x250u);
	f0 = FLOAT_AT(esi + 0x250u);
	if (!(t2 < 0.0f))
	{
		f0 = x87_round(f0 - 0.5);
		if (!(f0 < 0.0f))
		{
			if (f0 > FLOAT_AT(esi + 0x250u))
				f0 = FLOAT_AT(esi + 0x250u);
		}
		else
			f0 = 0.0f;
	}
	else
	{
		f0 = x87_round(f0 + 0.5);
		if (f0 < FLOAT_AT(esi + 0x250u))
			f0 = FLOAT_AT(esi + 0x250u);
		else if (f0 > 0.0f)
			f0 = 0.0f;
	}
	MEMF(esi + 0x250u) = (float)f0;
	edi = saved_target;
	ebx = edi + 0xB8u;
	if ((fabs(x87_round(FLOAT_AT(esi + 0x254u) - FLOAT_AT(edi + 0xB8u))) > 1.0 || fabs(x87_round(FLOAT_AT(esi + 0x258u) - FLOAT_AT(edi + 0xBCu))) > 1.0 || fabs(x87_round(FLOAT_AT(esi + 0x25Cu) - FLOAT_AT(edi + 0xC0u))) > 1.0) && fabs(FLOAT_AT(esi + 0x24Cu)) <= 0.5 && fabs(FLOAT_AT(esi + 0x250u)) <= 0.5)
	{
		f0_2 = vcRandomCosmeticSpread();
		MEMF(esi + 0x24Cu) = (float)x87_round(f0_2 * (double)EntityAI_aim_scatter(entity_ai));
		f0_2 = vcRandomCosmeticUnit();
		MEMF(esi + 0x250u) = (float)x87_round(x87_round(x87_round(f0_2 * (double)EntityAI_aim_scatter(entity_ai)) * 0.25) * 3.0);
	}
	MEM32(esi + 0x254u) = MEM32(ebx);
	ecx_2 = MEM32(esi + 0x24Cu);
	MEM32(esi + 0x258u) = MEM32(edi + 0xBCu);
	MEM32(esi + 0x25Cu) = MEM32(edi + 0xC0u);
	VectorScaleAdd(g_esp + 0x24u, ebx, edi + 0x30u, ecx_2, &ignored, &ignored_2);
	VectorScaleAdd(g_esp, g_esp + 0x24u, edi + 0x3Cu, MEM32(esi + 0x250u), &ignored, &ignored_2);
	stack_3C = esi + 8u;
	stack_40 = g_esp;
	stack_200000 = g_esp + 0x18u;
	ebx = stack_40;
	ecx_2 = stack_3C;
	eax_2 = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx_2 + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx_2 + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx_2));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t3;
	stack_3C = esi + 0x14u;
	stack_40 = edi + 0x14u;
	stack_200000 = g_esp + 0xCu;
	ebx = stack_40;
	ecx_2 = stack_3C;
	eax_2 = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx_2 + 4u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx_2 + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx_2));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t4;
	stack_200000 = g_esp + 0xCu;
	stack_3C = g_esp + 0xCu;
	ebx = stack_3C;
	ecx_2 = stack_200000;
	t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_40 = float_to_bits((float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	stack_200000 = g_esp + 0xCu;
	stack_3C = g_esp + 0x18u;
	stack_40 = float_to_bits((float)x87_round(x87_float(stack_40) - x87_round(x87_float(saved_speed) * x87_float(saved_speed))));
	ebx = stack_3C;
	ecx_2 = stack_200000;
	t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_38 = float_to_bits((float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	f0 = x87_float(stack_38);
	stack_38 = g_esp + 0x18u;
	stack = g_esp + 0x18u;
	stack_200000 = float_to_bits((float)x87_round(f0 + f0));
	ebx = stack;
	ecx_2 = stack_38;
	t7 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx_2 + 8u));
	stack_3C = float_to_bits((float)x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx_2)))));
	if (!(fabs(x87_float(stack_40)) < 0.0001f))
	{
		f0 = x87_round(x87_round(x87_float(stack_200000) * x87_float(stack_200000)) - x87_round(x87_round(x87_float(stack_3C) * x87_float(stack_40)) * 4.0));
		stack = float_to_bits((float)f0);
		if (!(f0 >= 0.0f))
		{
			eax_2 = saved_aim_point;
			ecx_2 = MEM32(g_esp + 4u);
			MEMF(eax_2) = (float)FLOAT_AT(g_esp);
			edx = MEM32(g_esp + 8u);
			MEM32(eax_2 + 4u) = ecx_2;
			MEM32(eax_2 + 8u) = edx;
			g_esp = g_esp + 0x30u;
			return eax_2;
		}
		f0 = x87_float(stack_40);
		f0 = x87_round(1.0 / x87_round(f0 + f0));
		f1 = x87_round(sqrt(x87_float(stack)));
		stack_40 = float_to_bits((float)x87_round(x87_round(f1 - x87_float(stack_200000)) * f0));
		f0 = x87_round(f0 * x87_round(-x87_float(stack_200000) - f1));
		eax_3 = (uint16_t)x87_status(f0, 0.0f, 1u);
		if (!(x87_float(stack_40) >= 0.0f))
		{
			if (((eax_3 >> 8) & 1u) != 0u)
			{
				eax_2 = saved_aim_point;
				ecx_2 = MEM32(g_esp + 4u);
				MEMF(eax_2) = (float)FLOAT_AT(g_esp);
				edx = MEM32(g_esp + 8u);
				MEM32(eax_2 + 4u) = ecx_2;
				MEM32(eax_2 + 8u) = edx;
				g_esp = g_esp + 0x30u;
				return eax_2;
			}
			stack_200000 = float_to_bits((float)f0);
			if (f0 <= 0.0001f)
			{
				eax_2 = saved_aim_point;
				ecx_2 = MEM32(g_esp + 4u);
				MEMF(eax_2) = (float)FLOAT_AT(g_esp);
				edx = MEM32(g_esp + 8u);
				MEM32(eax_2 + 4u) = ecx_2;
				MEM32(eax_2 + 8u) = edx;
				g_esp = g_esp + 0x30u;
				return eax_2;
			}
			VectorScaleAdd(saved_aim_point, g_esp, g_esp + 0xCu, stack_200000, &eax_2, &ignored_2);
			g_esp = g_esp + 0x30u;
			return eax_2;
		}
		if (((eax_3 >> 8) & 1u) != 0u || x87_float(stack_40) < f0)
		{
			f0 = x87_float(stack_40);
			stack_200000 = float_to_bits((float)f0);
			if (f0 <= 0.0001f)
			{
				eax_2 = saved_aim_point;
				ecx_2 = MEM32(g_esp + 4u);
				MEMF(eax_2) = (float)FLOAT_AT(g_esp);
				edx = MEM32(g_esp + 8u);
				MEM32(eax_2 + 4u) = ecx_2;
				MEM32(eax_2 + 8u) = edx;
				g_esp = g_esp + 0x30u;
				return eax_2;
			}
			VectorScaleAdd(saved_aim_point, g_esp, g_esp + 0xCu, stack_200000, &eax_2, &ignored_2);
			g_esp = g_esp + 0x30u;
			return eax_2;
		}
		stack_200000 = float_to_bits((float)f0);
		if (f0 <= 0.0001f)
		{
			eax_2 = saved_aim_point;
			ecx_2 = MEM32(g_esp + 4u);
			MEMF(eax_2) = (float)FLOAT_AT(g_esp);
			edx = MEM32(g_esp + 8u);
			MEM32(eax_2 + 4u) = ecx_2;
			MEM32(eax_2 + 8u) = edx;
			g_esp = g_esp + 0x30u;
			return eax_2;
		}
		VectorScaleAdd(saved_aim_point, g_esp, g_esp + 0xCu, stack_200000, &eax_2, &ignored_2);
		g_esp = g_esp + 0x30u;
		return eax_2;
	}
	if (!(fabs(x87_float(stack_200000)) > 0.0001f))
	{
		eax_2 = saved_aim_point;
		ecx_2 = MEM32(g_esp + 4u);
		MEMF(eax_2) = (float)FLOAT_AT(g_esp);
		edx = MEM32(g_esp + 8u);
		MEM32(eax_2 + 4u) = ecx_2;
		MEM32(eax_2 + 8u) = edx;
		g_esp = g_esp + 0x30u;
		return eax_2;
	}
	f0 = -x87_round(x87_float(stack_3C) / x87_float(stack_200000));
	stack_200000 = float_to_bits((float)f0);
	if (f0 <= 0.0001f)
	{
		eax_2 = saved_aim_point;
		ecx_2 = MEM32(g_esp + 4u);
		MEMF(eax_2) = (float)FLOAT_AT(g_esp);
		edx = MEM32(g_esp + 8u);
		MEM32(eax_2 + 4u) = ecx_2;
		MEM32(eax_2 + 8u) = edx;
		g_esp = g_esp + 0x30u;
		return eax_2;
	}
	VectorScaleAdd(saved_aim_point, g_esp, g_esp + 0xCu, stack_200000, &eax_2, &ignored_2);
	g_esp = g_esp + 0x30u;
	return eax_2;
}

/* Calls GameObjectTypeUse with type 4 and subtype 0x40, the startup slot of the weapon game object
   family, returning its result. */
uint32_t WeaponFamilyStartup(void)
{
	return GameObjectTypeUse(4u, 0x40u);
}

/* The Weapon family's shutdown (the slot +8 of its record in registries.json, hence the one
   WeaponFamilyRegister stores): lets go of the use of type 0x40 of family 4 that WeaponFamilyStartup
   took. */
uint32_t WeaponFamilyShutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(4u, 0x40u, &eax, &ignored);
	return eax;
}

/* Fills the weapon family block at WeaponFamily_VA (name WeaponText_VA, startup/shutdown
   0x27E10/0x27E20, type count 0x2E), registers every weapon type through their *_Register functions, and
   hands the family to GameObjectRegisterFamily with type 3. */
void WeaponFamilyRegister(void)
{
	uint32_t ignored = 0, ignored_2 = 0;

	x86_rep_stos32(WeaponFamily_VA, 0u, 0x86u);
	GameObjectFamily_name(WeaponFamily_VA) = WeaponText_VA;
	GameObjectFamily_startup(WeaponFamily_VA) = WeaponFamilyStartup_VA;
	GameObjectFamily_shutdown(WeaponFamily_VA) = WeaponFamilyShutdown_VA;
	GameObjectFamily_version(WeaponFamily_VA) = 0u;
	GameObjectFamily_type_count(WeaponFamily_VA) = 0x2Eu;
	DoNothing();
	GU11GunPodWeapon_Register(WeaponFamily_VA);
	GU11AntiMissileGunPodWeapon_Register(WeaponFamily_VA);
	GU11SniperGunPodWeapon_Register(WeaponFamily_VA);
	GU11FighterGunPodWeapon_Register(WeaponFamily_VA);
	FPAPairedTriBarrelLaserWeapon_Register(WeaponFamily_VA);
	FPAPairedAutoCannonWeapon_Register(WeaponFamily_VA);
	ZenCruiserTurretCannonWeapon_Register(WeaponFamily_VA);
	ZenCruiserTurret1CannonWeapon_Register(WeaponFamily_VA);
	ZenReconShipCannonWeapon_Register(WeaponFamily_VA);
	ARMDTurretCannonWeapon_Register(WeaponFamily_VA);
	FlareWeapon_Register(WeaponFamily_VA);
	RDFLightMissileLauncherWeapon_Register(WeaponFamily_VA);
	RDFHeavyMissileLauncherWeapon_Register(WeaponFamily_VA);
	ZenLightMissileLauncherWeapon_Register(WeaponFamily_VA);
	ZenHeavyMissileLauncherWeapon_Register(WeaponFamily_VA);
	PlayerRDFLightMissileLauncherWeapon_Register(WeaponFamily_VA);
	PlayerRDFHeavyMissileLauncherWeapon_Register(WeaponFamily_VA);
	FPAMissileLauncherWeapon_Register(WeaponFamily_VA);
	PodOfficerSledMissileLauncherWeapon_Register(WeaponFamily_VA);
	PodParticleCannonWeapon_Register(WeaponFamily_VA);
	PodAutoCannonWeapon_Register(WeaponFamily_VA);
	ZenWarriorLitePulseRifleWeapon_Register(WeaponFamily_VA);
	ZenWarriorHeavyChaingunWeapon_Register(WeaponFamily_VA);
	ZenWarriorScavengerPulseRifleWeapon_Register(WeaponFamily_VA);
	ZenWarriorNoArmourPulseRifleWeapon_Register(WeaponFamily_VA);
	FighterPodGunWeapon_Register(WeaponFamily_VA);
	MalePowerArmorImpactCannonWeapon_Register(WeaponFamily_VA);
	MalePowerArmorPulseRifleWeapon_Register(WeaponFamily_VA);
	FPAAutoCannonWeapon_Register(WeaponFamily_VA);
	FPATriBarrelLaserWeapon_Register(WeaponFamily_VA);
	ExcaliburMachineGunWeapon_Register(WeaponFamily_VA);
	GladiatorMachineGunWeapon_Register(WeaponFamily_VA);
	MacIIArmWeapon_Register(WeaponFamily_VA);
	RaiderXMachineGunWeapon_Register(WeaponFamily_VA);
	PodOfficerArmCannonWeapon_Register(WeaponFamily_VA);
	DoNothing();
	SuperVeritechPackWeapon_Register(WeaponFamily_VA);
	SumoPackWeapon_Register(WeaponFamily_VA);
	MacIICannonWeapon_Register(WeaponFamily_VA);
	MalePowerArmorRailgunWeapon_Register(WeaponFamily_VA);
	PodOfficerHeavyCannonWeapon_Register(WeaponFamily_VA);
	MalePowerArmorSniperWeapon_Register(WeaponFamily_VA);
	PodOfficerSkarredHeavyCannonWeapon_Register(WeaponFamily_VA);
	PodOfficerSledHeavyCannonWeapon_Register(WeaponFamily_VA);
	GameObjectRegisterFamily(3u, WeaponFamily_VA, &ignored, &ignored_2);
}

/* What GameSystemsShutdown calls for the Weapon types: 43 calls of DoNothing, one for each of the 43
   types the family registers, none of which has a shutdown of its own. */
void WeaponTypesShutdown(void)
{
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
	DoNothing();
}

/* Creates a weapon of a type (GameObjectCreate, the Weapon family) with five words of start data from
   its other arguments. Hands back its handle. */
uint32_t WeaponCreate(uint32_t type, uint32_t owner, uint32_t model, uint32_t node, uint32_t shell_node, uint32_t ammo)
{
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_2 = 0, type_2 = 0;

	edx = model;
	g_esp = g_esp - 0x14u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp) = owner;
	MEM32(g_esp + 8u) = node;
	MEM32(g_esp + 0xCu) = shell_node;
	MEM32(g_esp + 4u) = edx;
	type_2 = type;
	MEM32(g_esp + 0x10u) = ammo;
	GameObjectCreate(3u, type_2, g_esp, 0x14u, &eax, &ignored, &ignored_2);
	g_esp = g_esp + 0x14u;
	return eax;
}

/* Resolves the game object from weapon's handle, sends it GameObjectSendMessage with a 0x3C-byte
   parameter block built from the eight arguments and a count-limited parameter array, then reserves or
   advances the memory pool by the size the message reports and adds that size to the total for
   Players(0) or Players(1). */
void WeaponFireMissiles(uint32_t weapon, uint32_t missiles, uint32_t arg2, uint32_t arg3, uint32_t cost_scale, uint32_t arg5, uint32_t target_count, uint32_t targets, uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t controller = 0, ebx = 0, ecx = 0, entity = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	uint32_t stack_4C = 0, saved_targets = 0, stack_1FFFE8 = 0, saved_arg5 = 0, saved_cost_scale = 0, saved_arg3 = 0, saved_arg2 = 0, saved_missiles = 0, saved_weapon = 0;

	g_esp = g_esp - 0x3Cu;
	saved_weapon = weapon;
	saved_missiles = missiles;
	saved_arg2 = arg2;
	saved_arg3 = arg3;
	saved_cost_scale = cost_scale;
	saved_arg5 = arg5;
	stack_1FFFE8 = target_count;
	saved_targets = targets;
	*p_eax = weapon;
	if (*p_eax != GameObjectLastHandle)
		GameObjectFromHandle(*p_eax, p_eax, &ignored, &ignored_2);
	else
		*p_eax = GameObjectLastObject;
	ebx = stack_1FFFE8;
	esi = saved_missiles * ebx;
	stack_1FFFE8 = 0u;
	if (*p_eax == 0u)
	{
		g_esp = g_esp + 0x3Cu;
		return;
	}
	owner = Weapon_owner(*p_eax);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, p_eax, &ignored, &ignored_2);
		entity = *p_eax;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u || (Entity_controller(entity) & 0x7C0000u) != 0x40000u)
	{
		*p_eax = MissileBudgetHasRoom(esi);
		if (*p_eax == 0u)
		{
			g_esp = g_esp + 0x3Cu;
			return;
		}
	}
	else
		stack_1FFFE8 = 1u;
	stack_4C = *p_edi;
	x86_rep_stos32(g_esp, 0u, 0xFu);
	MEM32(g_esp) = saved_arg3;
	MEM32(g_esp + 0x30u) = saved_arg5;
	MEM32(g_esp + 0x34u) = saved_cost_scale;
	MEM32(g_esp + 0xCu) = ebx;
	if ((int32_t)ebx >= 8)
		MEM32(g_esp + 0xCu) = 8u;
	esi = saved_targets;
	ecx = ebx;
	x86_rep_movs32(g_esp + 0x10u, esi, ecx);
	esi += ecx * 4u;
	MEM32(g_esp + 4u) = saved_missiles;
	MEM32(g_esp + 8u) = saved_arg2;
	MEM32(g_esp + 0x38u) = 0u;
	GameObjectSendMessage(0x3E9u, 0u, saved_weapon, g_esp, 0x3Cu, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	*p_edi = stack_4C;
	if (MEM32(g_esp + 0x38u) == 0u)
	{
		*p_eax = MEM32(g_esp + 0x38u);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	esi = MEM32(g_esp + 4u) * MEM32(g_esp + 0xCu);
	stack_4C = esi;
	if (stack_1FFFE8 == 0u)
	{
		MissileBudgetTake(stack_4C);
		*p_eax = MEM32(g_esp + 0x38u);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	MissileBudgetAdd(stack_4C);
	if (entity == 0u)
	{
		*p_eax = MEM32(g_esp + 0x38u);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	controller = Entity_controller(entity);
	if (controller == Players(0))
	{
		PlayerMissilesFired(0) = PlayerMissilesFired(0) + esi;
		*p_eax = MEM32(g_esp + 0x38u);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	if (controller != Players(1))
	{
		*p_eax = MEM32(g_esp + 0x38u);
		g_esp = g_esp + 0x3Cu;
		return;
	}
	PlayerMissilesFired(1) = PlayerMissilesFired(1) + esi;
	*p_eax = MEM32(g_esp + 0x38u);
	g_esp = g_esp + 0x3Cu;
}

/* Whether a weapon can fire now: its reload time (WeaponSpec.reload) has passed since its last shot (the
   weapon's +0x10) and the ammo it is handed covers the cost. With the time passed and the ammo short it
   sets its owner's flag 0x2000 and says no. */
uint32_t WeaponFireCheck(uint32_t weapon, uint32_t time, uint32_t ammo, uint32_t cost)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, owner = 0, weapon_2 = 0;

	weapon_2 = weapon;
	if (time - Weapon_last_shot(weapon_2) <= MEM32(WeaponSpec_reload(Weapon_weapon_spec(weapon_2))))
		return 0u;
	if (x87_round(x87_float(ammo) - x87_float(cost)) >= 0.0f)
		return 1u;
	owner = Weapon_owner(weapon_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
		Entity_flags(entity) |= 0x2000u;
	return 0u;
}

/* A shot or warhead hitting water: makes a splash and a ripple there (WaterEmitSplash, WaterEmitRipple)
   and plays the hit's sound (WaterPlayBulletHitSound). */
uint32_t WaterBulletHitPlaySound(uint32_t object_handle, uint32_t position)
{
	uint32_t eax = 0, edi = 0, esi = 0;

	esi = position;
	edi = object_handle;
	g_esp = g_esp - 0xCu;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	WaterEmitSplash(edi, esi, g_esp);
	WaterEmitRipple(edi, esi, g_esp);
	eax = WaterPlayBulletHitSound(esi);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Fires a weapon: sends it message 0x3E8 with a WeaponShot (how many shots, the scales of its damage and
   its cost, up to eight targets, its owner's velocity, a direction where there is one) and hands back
   whether it fired (WeaponShot.fired, which the weapon's fire function sets). For a shot fired it makes
   the shells' effect (VeritechBulletsEffect) at the weapon's shell node where it has one, and adds the
   shots to the count of the player that controls its owner (PlayerShotsFired). */
void WeaponFire(uint32_t weapon, uint32_t shots, uint32_t player_trigger, uint32_t cost_scale, uint32_t damage_scale, uint32_t target_count, uint32_t targets, uint32_t velocity, uint32_t direction, uint32_t accuracy, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edx = 0, entity = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, weapon_2 = 0;
	uint32_t saved_accuracy = 0, saved_direction = 0, saved_velocity = 0, saved_targets = 0, saved_target_count = 0, saved_damage_scale = 0, saved_cost_scale = 0, saved_player_trigger = 0, saved_shots = 0;

	g_esp = g_esp - 0x84u;
	saved_shots = shots;
	saved_player_trigger = player_trigger;
	saved_cost_scale = cost_scale;
	saved_damage_scale = damage_scale;
	saved_target_count = target_count;
	saved_targets = targets;
	saved_velocity = velocity;
	saved_direction = direction;
	saved_accuracy = accuracy;
	ebp = weapon;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		weapon_2 = eax;
	}
	else
		weapon_2 = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 0x15u);
	MEM32(g_esp + 0x48u) = saved_damage_scale;
	ecx = saved_target_count;
	MEM32(g_esp) = saved_player_trigger;
	MEM32(g_esp + 0x4Cu) = saved_cost_scale;
	MEM32(g_esp + 0x14u) = ecx;
	if ((int32_t)ecx >= 8)
		MEM32(g_esp + 0x14u) = 8u;
	eax = saved_velocity;
	edx = MEM32(eax + 4u);
	x86_rep_movs32(g_esp + 0x18u, saved_targets, ecx);
	ecx = MEM32(eax);
	esi = saved_shots;
	MEM32(g_esp + 0x10u) = MEM32(eax + 8u);
	eax = saved_direction;
	MEM32(g_esp + 4u) = esi;
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 0xCu) = edx;
	if (eax != 0u)
	{
		ecx = MEM32(eax);
		edx = MEM32(eax + 4u);
		eax = MEM32(eax + 8u);
		MEM32(g_esp + 0x38u) = ecx;
		MEM32(g_esp + 0x3Cu) = edx;
		MEM32(g_esp + 0x40u) = eax;
	}
	MEM32(g_esp + 0x44u) = saved_accuracy;
	MEM32(g_esp + 0x50u) = 0u;
	GameObjectSendMessage(0x3E8u, 0u, ebp, g_esp, 0x54u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	entity = Weapon_shell_node(weapon_2);
	if (entity != 0xFFFFFFFFu)
	{
		eax = MEM32(g_esp + 0x50u);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x84u;
			*p_eax = eax;
			*p_ecx = entity;
			return;
		}
		SceneObjectGetAttachedTransform(Weapon_model(weapon_2), entity, g_esp + 0x60u, g_esp + 0x54u, &ignored_3, &ignored);
		EffectCreateInstance(0x40u, 0u, 0xFFFFFFFFu, 0u, g_esp + 0x54u, g_esp + 0x60u, 0u, &ignored_3, &entity);
	}
	eax = MEM32(g_esp + 0x50u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x84u;
		*p_eax = eax;
		*p_ecx = entity;
		return;
	}
	owner = Weapon_owner(weapon_2);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
		entity = eax;
		eax = MEM32(g_esp + 0x50u);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x84u;
		*p_eax = eax;
		*p_ecx = entity;
		return;
	}
	if (Entity_controller(entity) == Players(0))
		PlayerShotsFired(0) = PlayerShotsFired(0) + esi;
	entity = Entity_controller(entity);
	if (entity == Players(1))
		PlayerShotsFired(1) = PlayerShotsFired(1) + esi;
	g_esp = g_esp + 0x84u;
	*p_eax = eax;
	*p_ecx = entity;
}

/* Works out the direction a weapon's shot leaves in: from the origin it is given toward the target
   handle (the aim point is the ray's hit on the target's sphere, or WeaponComputeInterceptAimPoint's for
   the kinds of pair ObjectPairGetCachedDistance puts at 0x1A and over), taken into the frame of the
   weapon's matrix and held inside a cone of the angle it is given (a target outside it is aimed at the
   cone's edge), with a random spread added when its accuracy is under 1. The answer is 1 when it aimed
   (or had no target), 0 when the target is behind the weapon; the direction is then the matrix's own
   forward axis, as it is with no target. */
uint32_t WeaponComputeShotDirection(uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4, uint32_t arg5, uint32_t arg6)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_arg6 = 0, saved_arg5 = 0, saved_arg4 = 0, saved_arg3 = 0, saved_arg2 = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	stack = arg0;
	stack_1FFFFC = arg1;
	saved_arg2 = arg2;
	saved_arg3 = arg3;
	saved_arg4 = arg4;
	saved_arg5 = arg5;
	saved_arg6 = arg6;
	ebx = stack;
	eax = MEM32(ebx + 4u);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = stack_1FFFFC;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	ebp = saved_arg2;
	eax = saved_arg6;
	MEM32(eax) = MEM32(ebp + 8u);
	MEM32(eax + 4u) = MEM32(ebp + 0x14u);
	MEM32(eax + 8u) = MEM32(ebp + 0x20u);
	if (esi == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	eax = ObjectPairGetCachedDistance(edi, esi);
	if ((int32_t)eax <= 0x19)
		EntityComputeLeadPoint(saved_arg3, edi + 0x14u, esi, MEM32(MEM32(MEM32(ebx) + 0x14u)), g_esp + 0xCu);
	else
	{
		ecx = MEM32(MEM32(MEM32(ebx) + 0x14u));
		WeaponComputeInterceptAimPoint(eax, ecx, edi, esi, ecx, g_esp + 0xCu);
	}
	stack = g_esp + 0xCu;
	stack_1FFFFC = g_esp + 0x18u;
	ebx = stack;
	ecx = saved_arg3;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	Matrix3x3MultiplyVectorTransposed(g_esp, ebp, g_esp + 0x18u, &ignored_3, &ignored);
	if (FLOAT_AT(g_esp + 8u) < 0.0001f)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	stack_1FFFFC = float_to_bits((float)x87_round(x87_tan(x87_round(x87_float(saved_arg4) * 0.017453292f)) * FLOAT_AT(g_esp + 8u)));
	if (x87_float(saved_arg5) < 1.0)
	{
		f0 = vcRandomUnit();
		if (f0 > x87_float(saved_arg5))
		{
			stack = float_to_bits((float)x87_round(x87_round(1.0 - x87_float(saved_arg5)) * 0.5));
			f0 = vcRandomSpread();
			MEMF(g_esp) = (float)x87_round(x87_round(x87_round(f0 * x87_float(stack)) * x87_float(stack_1FFFFC)) + FLOAT_AT(g_esp));
			f0 = vcRandomSpread();
			MEMF(g_esp + 4u) = (float)x87_round(x87_round(x87_round(f0 * x87_float(stack)) * x87_float(stack_1FFFFC)) + FLOAT_AT(g_esp + 4u));
		}
	}
	if (!(FLOAT_AT(g_esp) > x87_float(stack_1FFFFC)))
	{
		f0_2 = -x87_float(stack_1FFFFC);
		if (FLOAT_AT(g_esp) < f0_2)
			MEMF(g_esp) = (float)f0_2;
	}
	else
		MEM32(g_esp) = stack_1FFFFC;
	if (!(FLOAT_AT(g_esp + 4u) > x87_float(stack_1FFFFC)))
	{
		f0_2 = -x87_float(stack_1FFFFC);
		if (FLOAT_AT(g_esp + 4u) < f0_2)
			MEMF(g_esp + 4u) = (float)f0_2;
	}
	else
		MEM32(g_esp + 4u) = stack_1FFFFC;
	vcTransformPoint(g_esp + 0xCu, ebp, g_esp, saved_arg3);
	stack_1FFFFC = g_esp + 0xCu;
	ebx = stack_1FFFFC;
	ecx = saved_arg3;
	eax = saved_arg6;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	esi = saved_arg6;
	VectorNormalize(ecx, esi, &ignored_3, &ebx, &ebp, &f0);
	if (!(f0 < 0.0001f))
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	MEM32(esi) = MEM32(ebp + 8u);
	MEM32(esi + 4u) = MEM32(ebp + 0x14u);
	MEM32(esi + 8u) = MEM32(ebp + 0x20u);
	g_esp = g_esp + 0x24u;
	return 0u;
}

/* Swaps the target handle at edi+0x40 to the handle at esi+4 or esi+0xC and moves the passed handle
   between the 8-slot lists at +0x220 of the old and new target objects resolved by GameObjectFromHandle. */
void WeaponHitTriggerRetarget(uint32_t data, uint32_t trigger, uint32_t trigger_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, new_object = 0, watched = 0;
	uint32_t t1 = 0;

	ebp = trigger_handle;
	if (data == 0u)
		return;
	new_object = ObjectReplacedMessage_new_object(data);
	if (new_object != GameObjectLastHandle)
	{
		GameObjectFromHandle(new_object, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	watched = OnWeaponHitTrigger_watched(trigger);
	eax = ((int32_t)watched >> 18) & 0x1Fu;
	if (eax != 0xBu || (watched & 0x3F800u) != 0x800u || watched != ObjectReplacedMessage_old_node(data))
	{
		if (eax == 2u && watched == ObjectReplacedMessage_old_object(data))
		{
			if (watched != GameObjectLastHandle)
				GameObjectFromHandle(watched, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			OnWeaponHitTrigger_watched(trigger) = ObjectReplacedMessage_new_object(data);
			if (eax != 0u)
			{
				eax += 0x220u;
				ecx = 8u;
				do
				{
					if (MEM32(eax) == ebp)
						MEM32(eax) = 0u;
					eax += 4u;
					t1 = ecx;
					ecx = t1 - 1u;
				} while (t1 != 1u);
			}
		}
	}
	else
	{
		PlayerStandInEntityNodeGetObject(watched, &eax, &ignored);
		if (eax != GameObjectLastHandle)
		{
			PlayerStandInEntityNodeGetObject(OnWeaponHitTrigger_watched(trigger), &eax, &ignored);
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			OnWeaponHitTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
			if (eax != 0u)
			{
				eax += 0x220u;
				ecx = 8u;
				do
				{
					if (MEM32(eax) == ebp)
						MEM32(eax) = 0u;
					eax += 4u;
					t1 = ecx;
					ecx = t1 - 1u;
				} while (t1 != 1u);
			}
		}
		else
		{
			eax = GameObjectLastObject;
			OnWeaponHitTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
			if (eax != 0u)
			{
				eax += 0x220u;
				ecx = 8u;
				do
				{
					if (MEM32(eax) == ebp)
						MEM32(eax) = 0u;
					eax += 4u;
					t1 = ecx;
					ecx = t1 - 1u;
				} while (t1 != 1u);
			}
		}
	}
	if (ebx == 0u)
		return;
	eax = 0u;
	ecx = ebx + 0x220u;
	while (MEM32(ecx) != 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 8)
			return;
	}
	MEM32(ebx + eax * 4u + 0x220u) = ebp;
}

/* Initializes the trigger object from the template at 0x1A2798 through TriggerInitialize, clears its
   target handle and list fields, and stores -1 in saved_arg0+0x18. */
void WeaponHitTriggerInit(uint32_t eax, uint32_t trigger, uint32_t entry, uint32_t trigger_handle)
{
	uint32_t data = 0, eax_2 = 0, edi = 0, on_weapon_hit_trigger = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	edi = 0u;
	if (eax != 0u)
	{
		data = eax;
		eax_2 = trigger_handle;
		TriggerInitialize(eax_2, trigger, data);
		on_weapon_hit_trigger = trigger;
		MEM32(Trigger_name_VA(on_weapon_hit_trigger)) = MEM32(OnWeaponHitText_VA);
		MEM32(Trigger_name_VA(on_weapon_hit_trigger) + 0x4u) = MEM32(OnWeaponHitText_VA + 0x4u);
		MEM32(Trigger_name_VA(on_weapon_hit_trigger) + 0x8u) = MEM32(OnWeaponHitText_VA + 0x8u);
		MEM16(Trigger_name_VA(on_weapon_hit_trigger) + 0xCu) = MEM16(OnWeaponHitText_VA + 0xCu);
		Trigger_flags(trigger) |= 1u;
		OnWeaponHitTrigger_watched(trigger) = edi;
		OnWeaponHitTrigger_weapon_kind(trigger) = edi;
		OnWeaponHitTrigger_hits_needed(trigger) = 1;
		OnWeaponHitTrigger_hit_count(trigger) = edi;
		OnWeaponHitTrigger_registered(trigger) = edi;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Adds the passed handle to the 8-slot list at +0x220 of the object named by the trigger's target handle
   (esi+0x40), resolving it through PlayerStandInEntityNodeGetObject or NodeGetOwnPart depending on the
   type field and setting esi+0x4C. */
void WeaponHitTriggerTargetListAdd(uint32_t trigger, uint32_t trigger_handle)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, on_weapon_hit_trigger = 0, watched = 0;

	ebp = trigger_handle;
	on_weapon_hit_trigger = trigger;
	watched = OnWeaponHitTrigger_watched(on_weapon_hit_trigger);
	if ((watched & 0x7C0000u) != 0x2C0000u)
	{
		OnWeaponHitTrigger_registered(on_weapon_hit_trigger) = 1u;
		return;
	}
	ecx = ((int32_t)watched >> 11) & 0x7Fu;
	if (ecx != 1u)
	{
		if (ecx != 0xFu)
			return;
		eax = NodeGetOwnPart(watched);
		edi = eax;
		ebx = 0u;
		if (edi == 0u)
		{
			OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = ebx;
			return;
		}
		if ((int32_t)MEM32(edi + 0x350u) <= (int32_t)ebx)
			return;
		esi = edi + 0x18u;
		do
		{
			if (MEM32(esi + 0x194u) != 0u)
			{
				eax = MEM32(esi);
				if (eax != 0u)
				{
					if (eax != GameObjectLastHandle)
						GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
					else
						eax = GameObjectLastObject;
					if (eax != 0u)
					{
						ecx = 0u;
						edx = eax + 0x220u;
						do
						{
							if (MEM32(edx) == 0u)
							{
								MEM32(eax + ecx * 4u + 0x220u) = ebp;
								break;
							}
							edx += 4u;
							ecx++;
						} while ((int32_t)ecx < 8);
					}
				}
			}
			esi += 4u;
			ebx++;
		} while ((int32_t)ebx < (int32_t)MEM32(edi + 0x350u));
		return;
	}
	PlayerStandInEntityNodeGetObject(watched, &eax, &ignored);
	ecx = ((int32_t)eax >> 18) & 0x1Fu;
	if (ecx != 1u)
	{
		zero = ecx - 2u == 0u;
		edx = ((zero == 0u) - 1u) & eax;
		OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = edx;
	}
	else
	{
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
			OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = 0u;
		else
		{
			edx = MEM32(eax + 0x44u);
			OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = edx;
		}
	}
	watched = OnWeaponHitTrigger_watched(on_weapon_hit_trigger);
	if (watched != GameObjectLastHandle)
		GameObjectFromHandle(watched, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return;
	ecx = 0u;
	edx = eax + 0x220u;
	do
	{
		if (MEM32(edx) == 0u)
		{
			MEM32(eax + ecx * 4u + 0x220u) = ebp;
			OnWeaponHitTrigger_registered(on_weapon_hit_trigger) = 1u;
			return;
		}
		edx += 4u;
		ecx++;
	} while ((int32_t)ecx < 8);
	OnWeaponHitTrigger_registered(on_weapon_hit_trigger) = 1u;
}

/* Returns the PodOfficerSledHeavyCannonWeaponSpec_VA global that HeavyShotWeaponCreate stores into its
   edi+0x1C slot. */
uint32_t PodOfficerSledHeavyCannonWeaponSpecGet(void)
{
	return PodOfficerSledHeavyCannonWeaponSpec_VA;
}

/* The PodOfficerSledHeavyCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PodOfficerSledHeavyCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(PodOfficerSledHeavyCannonWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(PodOfficerSledHeavyCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, HeavyCannonConstants_material_VA(PodOfficerSledHeavyCannonWeaponConstants_VA));
	PodOfficerSledHeavyCannonWeaponMaterial = eax;
	PodOfficerSledHeavyCannonWeaponEffectTypes(0) = 0x2Fu;
	PodOfficerSledHeavyCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Fu);
}

/* The PodOfficerSledHeavyCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t PodOfficerSledHeavyCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(PodOfficerSledHeavyCannonWeaponMaterial);
	PodOfficerSledHeavyCannonWeaponMaterial = 0u;
	vcObjectListRelease(PodOfficerSledHeavyCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Fu, &eax, &ignored_3);
	return eax;
}

/* Registers the PodOfficerSledHeavyCannonWeapon type (Weapon 44), its sound
   OfficerPod_FireHeavyCannon_M.wav: PodOfficerSled's: fills its GameObjectType and stores it in its
   family. */
void PodOfficerSledHeavyCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(PodOfficerSledHeavyCannonWeaponType_VA) = 0x2Cu;
	GameObjectType_startup(PodOfficerSledHeavyCannonWeaponType_VA) = PodOfficerSledHeavyCannonWeapon_Startup_VA;
	GameObjectType_shutdown(PodOfficerSledHeavyCannonWeaponType_VA) = PodOfficerSledHeavyCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodOfficerSledHeavyCannonWeaponType_VA) = HeavyShotWeaponStateMachine_VA;
	GameObjectType_load(PodOfficerSledHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_collect(PodOfficerSledHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_version(PodOfficerSledHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_flags(PodOfficerSledHeavyCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[44] = PodOfficerSledHeavyCannonWeaponType_VA;
	x86_rep_stos32(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA, 0u, 0xBu);
	HeavyCannonSpec_aim_angle(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = PodOfficerSledHeavyCannonWeaponConstants_VA;
	HeavyCannonSpec_damage(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_damage_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_cost(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_cost_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	MEM32(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA + 0xCu) = HeavyCannonConstants_unused_second_word_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_range(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_range_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_reload(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_reload_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_life(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_life_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_fade(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_fade_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_shot_delay(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_shot_delay_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_width(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_width_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_color(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_color_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	x86_rep_stos32(PodOfficerSledHeavyCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_damage_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	WeaponSpec_cost(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_cost_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	WeaponSpec_reload(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_reload_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	MEM32(PodOfficerSledHeavyCannonWeaponSpec_VA + 0x4u) = HeavyCannonConstants_unused_second_word_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	WeaponSpec_range(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_range_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	WeaponSpec_speed(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_speed_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_alert_radius_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
	PodOfficerSledHeavyCannonWeaponMaterial = 0u;
}

/* Returns the PodOfficerSkarredHeavyCannonWeaponSpec_VA global that HeavyShotWeaponCreate stores into
   its edi+0x1C slot. */
uint32_t PodOfficerSkarredHeavyCannonWeaponSpecGet(void)
{
	return PodOfficerSkarredHeavyCannonWeaponSpec_VA;
}

/* The PodOfficerSkarredHeavyCannonWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t PodOfficerSkarredHeavyCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(PodOfficerSkarredHeavyCannonWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, HeavyCannonConstants_material_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA));
	PodOfficerSkarredHeavyCannonWeaponMaterial = eax;
	PodOfficerSkarredHeavyCannonWeaponEffectTypes(0) = 0x2Fu;
	PodOfficerSkarredHeavyCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Fu);
}

/* The PodOfficerSkarredHeavyCannonWeapon type's last release (GameObjectTypeRelease): lets go of what
   its objects share. */
uint32_t PodOfficerSkarredHeavyCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(PodOfficerSkarredHeavyCannonWeaponMaterial);
	PodOfficerSkarredHeavyCannonWeaponMaterial = 0u;
	vcObjectListRelease(PodOfficerSkarredHeavyCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Fu, &eax, &ignored_3);
	return eax;
}

/* Registers the PodOfficerSkarredHeavyCannonWeapon type (Weapon 43), its sound
   OfficerPod_FireHeavyCannon_M.wav: the two PodOfficerSkarred's: fills its GameObjectType and stores it
   in its family. */
void PodOfficerSkarredHeavyCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(PodOfficerSkarredHeavyCannonWeaponType_VA) = 0x2Cu;
	GameObjectType_startup(PodOfficerSkarredHeavyCannonWeaponType_VA) = PodOfficerSkarredHeavyCannonWeapon_Startup_VA;
	GameObjectType_shutdown(PodOfficerSkarredHeavyCannonWeaponType_VA) = PodOfficerSkarredHeavyCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodOfficerSkarredHeavyCannonWeaponType_VA) = HeavyShotWeaponStateMachine_VA;
	GameObjectType_load(PodOfficerSkarredHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_collect(PodOfficerSkarredHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_version(PodOfficerSkarredHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_flags(PodOfficerSkarredHeavyCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[43] = PodOfficerSkarredHeavyCannonWeaponType_VA;
	x86_rep_stos32(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA, 0u, 0xBu);
	HeavyCannonSpec_aim_angle(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = PodOfficerSkarredHeavyCannonWeaponConstants_VA;
	HeavyCannonSpec_damage(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_damage_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_cost(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_cost_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	MEM32(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA + 0xCu) = HeavyCannonConstants_unused_second_word_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_range(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_range_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_reload(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_reload_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_life(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_life_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_fade(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_fade_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_shot_delay(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_shot_delay_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_width(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_width_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_color(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_color_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	x86_rep_stos32(PodOfficerSkarredHeavyCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_damage_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	WeaponSpec_cost(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_cost_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	WeaponSpec_reload(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_reload_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	MEM32(PodOfficerSkarredHeavyCannonWeaponSpec_VA + 0x4u) = HeavyCannonConstants_unused_second_word_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	WeaponSpec_range(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_range_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	WeaponSpec_speed(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_speed_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_alert_radius_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
	PodOfficerSkarredHeavyCannonWeaponMaterial = 0u;
}

/* Returns the address of the spec structure at 0x21D450 that MalePowerArmorSniperWeapon_Register fills
   in, as the spec for the weapon type dispatched in HeavyShotWeaponCreate. */
uint32_t PodOfficerHeavyCannonWeaponGetRegisteredSpec(void)
{
	return MalePowerArmorSniperWeaponSpec_VA;
}

/* The MalePowerArmorSniperWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MalePowerArmorSniperWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(MalePowerArmorSniperWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(MalePowerArmorSniperWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, HeavyCannonConstants_material_VA(MalePowerArmorSniperWeaponConstants_VA));
	MalePowerArmorSniperWeaponMaterial = eax;
	MalePowerArmorSniperWeaponEffectTypes(0) = 0x2Fu;
	MalePowerArmorSniperWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Fu);
}

/* The MalePowerArmorSniperWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t MalePowerArmorSniperWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(MalePowerArmorSniperWeaponMaterial);
	MalePowerArmorSniperWeaponMaterial = 0u;
	vcObjectListRelease(MalePowerArmorSniperWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Fu, &eax, &ignored_3);
	return eax;
}

/* Registers the MalePowerArmorSniperWeapon type (Weapon 42), it uses MPASniperEffect (fx_mpa_sniper):
   made by MalePowerArmorInit: fills its GameObjectType and stores it in its family. */
void MalePowerArmorSniperWeapon_Register(uint32_t family)
{
	GameObjectType_size(MalePowerArmorSniperWeaponType_VA) = 0x2Cu;
	GameObjectType_startup(MalePowerArmorSniperWeaponType_VA) = MalePowerArmorSniperWeapon_Startup_VA;
	GameObjectType_shutdown(MalePowerArmorSniperWeaponType_VA) = MalePowerArmorSniperWeapon_Shutdown_VA;
	GameObjectType_state_machine(MalePowerArmorSniperWeaponType_VA) = HeavyShotWeaponStateMachine_VA;
	GameObjectType_load(MalePowerArmorSniperWeaponType_VA) = 0u;
	GameObjectType_collect(MalePowerArmorSniperWeaponType_VA) = 0u;
	GameObjectType_version(MalePowerArmorSniperWeaponType_VA) = 0u;
	GameObjectType_flags(MalePowerArmorSniperWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[42] = MalePowerArmorSniperWeaponType_VA;
	x86_rep_stos32(MalePowerArmorSniperWeaponHeavyCannonSpec_VA, 0u, 0xBu);
	HeavyCannonSpec_aim_angle(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = MalePowerArmorSniperWeaponConstants_VA;
	HeavyCannonSpec_damage(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_damage_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_cost(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_cost_VA(MalePowerArmorSniperWeaponConstants_VA);
	MEM32(MalePowerArmorSniperWeaponHeavyCannonSpec_VA + 0xCu) = HeavyCannonConstants_unused_second_word_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_range(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_range_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_reload(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_reload_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_trail_life(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_life_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_trail_fade(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_fade_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_shot_delay(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_shot_delay_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_trail_width(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_width_VA(MalePowerArmorSniperWeaponConstants_VA);
	HeavyCannonSpec_color(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_color_VA(MalePowerArmorSniperWeaponConstants_VA);
	x86_rep_stos32(MalePowerArmorSniperWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_damage_VA(MalePowerArmorSniperWeaponConstants_VA);
	WeaponSpec_cost(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_cost_VA(MalePowerArmorSniperWeaponConstants_VA);
	WeaponSpec_reload(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_reload_VA(MalePowerArmorSniperWeaponConstants_VA);
	MEM32(MalePowerArmorSniperWeaponSpec_VA + 0x4u) = HeavyCannonConstants_unused_second_word_VA(MalePowerArmorSniperWeaponConstants_VA);
	WeaponSpec_range(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_range_VA(MalePowerArmorSniperWeaponConstants_VA);
	WeaponSpec_speed(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_speed_VA(MalePowerArmorSniperWeaponConstants_VA);
	WeaponSpec_alert_radius(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_alert_radius_VA(MalePowerArmorSniperWeaponConstants_VA);
	MalePowerArmorSniperWeaponMaterial = 0u;
}

/* Returns PodOfficerHeavyCannonWeaponSpec_VA as the spec for the weapon type dispatched in
   HeavyShotWeaponCreate. */
uint32_t PodOfficerHeavyCannonWeaponGetSpec(void)
{
	return PodOfficerHeavyCannonWeaponSpec_VA;
}

/* The PodOfficerHeavyCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PodOfficerHeavyCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(PodOfficerHeavyCannonWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(PodOfficerHeavyCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, HeavyCannonConstants_material_VA(PodOfficerHeavyCannonWeaponConstants_VA));
	PodOfficerHeavyCannonWeaponMaterial = eax;
	PodOfficerHeavyCannonWeaponEffectTypes(0) = 0x2Fu;
	PodOfficerHeavyCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Fu);
}

/* The PodOfficerHeavyCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t PodOfficerHeavyCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(PodOfficerHeavyCannonWeaponMaterial);
	PodOfficerHeavyCannonWeaponMaterial = 0u;
	vcObjectListRelease(PodOfficerHeavyCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Fu, &eax, &ignored_3);
	return eax;
}

/* Registers the PodOfficerHeavyCannonWeapon type (Weapon 40), its sound
   OfficerPod_FireHeavyCannon_M.wav: PodOfficer's: fills its GameObjectType and stores it in its family. */
void PodOfficerHeavyCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(PodOfficerHeavyCannonWeaponType_VA) = 0x2Cu;
	GameObjectType_startup(PodOfficerHeavyCannonWeaponType_VA) = PodOfficerHeavyCannonWeapon_Startup_VA;
	GameObjectType_shutdown(PodOfficerHeavyCannonWeaponType_VA) = PodOfficerHeavyCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodOfficerHeavyCannonWeaponType_VA) = HeavyShotWeaponStateMachine_VA;
	GameObjectType_load(PodOfficerHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_collect(PodOfficerHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_version(PodOfficerHeavyCannonWeaponType_VA) = 0u;
	GameObjectType_flags(PodOfficerHeavyCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[40] = PodOfficerHeavyCannonWeaponType_VA;
	x86_rep_stos32(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA, 0u, 0xBu);
	HeavyCannonSpec_aim_angle(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = PodOfficerHeavyCannonWeaponConstants_VA;
	HeavyCannonSpec_damage(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_damage_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_cost(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_cost_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	MEM32(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA + 0xCu) = HeavyCannonConstants_unused_second_word_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_range(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_range_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_reload(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_reload_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_life(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_life_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_fade(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_fade_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_shot_delay(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_shot_delay_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_trail_width(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_width_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	HeavyCannonSpec_color(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_color_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	x86_rep_stos32(PodOfficerHeavyCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_damage_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	WeaponSpec_cost(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_cost_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	WeaponSpec_reload(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_reload_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	MEM32(PodOfficerHeavyCannonWeaponSpec_VA + 0x4u) = HeavyCannonConstants_unused_second_word_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	WeaponSpec_range(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_range_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	WeaponSpec_speed(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_speed_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_alert_radius_VA(PodOfficerHeavyCannonWeaponConstants_VA);
	PodOfficerHeavyCannonWeaponMaterial = 0u;
}

/* Returns MalePowerArmorRailgunWeaponSpec_VA as the spec for the weapon type dispatched in
   HeavyShotWeaponCreate. */
uint32_t MalePowerArmorRailgunWeaponGetSpec(void)
{
	return MalePowerArmorRailgunWeaponSpec_VA;
}

/* The MalePowerArmorRailgunWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MalePowerArmorRailgunWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(MalePowerArmorRailgunWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(MalePowerArmorRailgunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, HeavyCannonConstants_material_VA(MalePowerArmorRailgunWeaponConstants_VA));
	MalePowerArmorRailgunWeaponMaterial = eax;
	MalePowerArmorRailgunWeaponEffectTypes(0) = 0x2Fu;
	MalePowerArmorRailgunWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Fu);
}

/* The MalePowerArmorRailgunWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t MalePowerArmorRailgunWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(MalePowerArmorRailgunWeaponMaterial);
	MalePowerArmorRailgunWeaponMaterial = 0u;
	vcObjectListRelease(MalePowerArmorRailgunWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Fu, &eax, &ignored_3);
	return eax;
}

/* Registers the MalePowerArmorRailgunWeapon type (Weapon 39), its sound railgun_m.wav: the male power
   armours': fills its GameObjectType and stores it in its family. */
void MalePowerArmorRailgunWeapon_Register(uint32_t family)
{
	GameObjectType_size(MalePowerArmorRailgunWeaponType_VA) = 0x2Cu;
	GameObjectType_startup(MalePowerArmorRailgunWeaponType_VA) = MalePowerArmorRailgunWeapon_Startup_VA;
	GameObjectType_shutdown(MalePowerArmorRailgunWeaponType_VA) = MalePowerArmorRailgunWeapon_Shutdown_VA;
	GameObjectType_state_machine(MalePowerArmorRailgunWeaponType_VA) = HeavyShotWeaponStateMachine_VA;
	GameObjectType_load(MalePowerArmorRailgunWeaponType_VA) = 0u;
	GameObjectType_collect(MalePowerArmorRailgunWeaponType_VA) = 0u;
	GameObjectType_version(MalePowerArmorRailgunWeaponType_VA) = 0u;
	GameObjectType_flags(MalePowerArmorRailgunWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[39] = MalePowerArmorRailgunWeaponType_VA;
	x86_rep_stos32(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA, 0u, 0xBu);
	HeavyCannonSpec_aim_angle(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = MalePowerArmorRailgunWeaponConstants_VA;
	HeavyCannonSpec_damage(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_damage_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_cost(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_cost_VA(MalePowerArmorRailgunWeaponConstants_VA);
	MEM32(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA + 0xCu) = HeavyCannonConstants_unused_second_word_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_range(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_range_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_reload(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_reload_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_trail_life(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_life_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_trail_fade(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_fade_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_shot_delay(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_shot_delay_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_trail_width(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_trail_width_VA(MalePowerArmorRailgunWeaponConstants_VA);
	HeavyCannonSpec_color(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_color_VA(MalePowerArmorRailgunWeaponConstants_VA);
	x86_rep_stos32(MalePowerArmorRailgunWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_damage_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_cost(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_cost_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_reload(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_reload_VA(MalePowerArmorRailgunWeaponConstants_VA);
	MEM32(MalePowerArmorRailgunWeaponSpec_VA + 0x4u) = HeavyCannonConstants_unused_second_word_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_range(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_range_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_speed(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_speed_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_alert_radius(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_alert_radius_VA(MalePowerArmorRailgunWeaponConstants_VA);
	MalePowerArmorRailgunWeaponMaterial = 0u;
}

/* The MacIICannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MacIICannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGet(2u, 0x1A3D28u);
	MacIICannonWeaponMaterial = eax;
	vcObjectListCreate(MacIICannonWeaponSounds_VA, 8u, MAC2FireCannonMWavText_VA, 0x44160000u, 0x453B8000u);
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	GameObjectTypeUse(4u, 0x2Bu);
	return GameObjectTypeUse(4u, 1u);
}

/* The MacIICannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MacIICannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(MacIICannonWeaponMaterial);
	MacIICannonWeaponMaterial = 0u;
	vcObjectListRelease(MacIICannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Bu, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 1u, &eax, &ignored_3);
	return eax;
}

/* Copies the given matrix and handle into the weapon, sets a timer, resolves a handle with
   GameObjectFromHandle, and stores fields on the weapon's scene object before calling
   SceneObjectRebuildBounds. */
void MacIICannonWeapon_SetTarget(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t weapon, uint32_t weapon_handle)
{
	uint32_t eax = 0, edi = 0, entity = 0, ignored = 0, ignored_2 = 0, owner = 0, shell_object = 0, shell_object_2 = 0;
	uint32_t saved_weapon_handle = 0;

	saved_weapon_handle = weapon_handle;
	Weapon_owner(weapon) = WeaponStart_owner(data);
	Weapon_model(weapon) = WeaponStart_model(data);
	Weapon_node(weapon) = WeaponStart_node(data);
	Weapon_shell_node(weapon) = WeaponStart_shell_node(data);
	Weapon_ammo(weapon) = WeaponStart_ammo(data);
	shell_object = MacIICannonWeapon_shell_object(weapon);
	Weapon_last_shot(weapon) = 0xFFFE7960u;
	if (shell_object != vcObjectCacheHandle)
	{
		if (shell_object == 0u || (shell_object & ~0xFFFFFFu) != 0u)
		{
			shell_object_2 = MacIICannonWeapon_shell_object(weapon);
			SceneObjectRebuildBounds(shell_object_2, shell_object_2, &ebx, &ebp);
			return;
		}
		vcObjectCacheHandle = shell_object;
		eax = MEM32((shell_object & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(shell_object >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		edi = eax;
	}
	else
		edi = vcObjectCacheData;
	if (edi == 0u)
	{
		shell_object_2 = MacIICannonWeapon_shell_object(weapon);
		SceneObjectRebuildBounds(shell_object_2, shell_object_2, &ebx, &ebp);
		return;
	}
	owner = WeaponStart_owner(data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	MEM32(edi + 0x168u) = Entity_model(entity);
	MEM32(edi + 0x16Cu) = 0x1CFC1u;
	MEM32(edi + 0x19Cu) = saved_weapon_handle;
	shell_object_2 = MacIICannonWeapon_shell_object(weapon);
	SceneObjectRebuildBounds(shell_object_2, shell_object_2, &ebx, &ebp);
}

/* Creates the weapon's scene object with vcObjectCreate and MacIICannonWeaponSpec_VA, sets its fields,
   and registers MacIICannonWeaponImpact as a callback via vcBeamParticleSystemSetHitCallback. */
void MacIICannonWeapon_Create(uint32_t weapon, uint32_t handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0;
	uint32_t saved_handle = 0;
	uint64_t t1 = 0;
	double f0 = 0;

	saved_handle = handle;
	Weapon_weapon_spec(weapon) = MacIICannonWeaponSpec_VA;
	eax = vcObjectCreate(0x1Eu);
	MacIICannonWeapon_shell_object(weapon) = eax;
	ebx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	SceneObjectSetRefCountedObject(MacIICannonWeapon_shell_object(weapon), MacIICannonWeaponMaterial);
	MEM32(esi + 0xECu) = 0xD3u;
	f0 = LevelGravityGet();
	if (f0 != 0.0f)
	{
		MEM32(esi + 0xBCu) = ebx;
		MEM32(esi + 0xC0u) = 0xC2480000u;
		MEM32(esi + 0xC4u) = ebx;
	}
	ecx = MacIICannonConstants_length_BITS(MacIICannonWeaponConstants_VA);
	MEM32(esi + 0x104u) = ebx;
	MEM32(esi + 0x100u) = ebx;
	MEM32(esi + 0xF0u) = 0x3F800000u;
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x134u) = 1u;
	MEM32(esi + 0x160u) = ecx;
	MEM32(esi + 0x110u) = 0xFA0u;
	MEM32(esi + 0x114u) = ebx;
	MEM32(esi + 0x118u) = 0xFAu;
	MEM32(esi + 0x108u) = ebx;
	MEM32(esi + 0x10Cu) = ebx;
	t1 = x87_ftol(32.0);
	ebp = ((((uint32_t)(uint8_t)x87_ftol(224.0) << 8) + (uint8_t)x87_ftol(0.0f)) << 8) + (uint8_t)t1;
	MEM32(esi + 0x138u) = ebp;
	vcBeamParticleSystemSetCount(t1 >> 32, MacIICannonWeapon_shell_object(weapon), 0x14u);
	SceneObjectDeactivate(MacIICannonWeapon_shell_object(weapon), &ebx, &ebp);
	vcSceneObjectChangeFlags(MacIICannonWeapon_shell_object(weapon), ebx, 4u);
	vcBeamParticleSystemSetHitCallback(MacIICannonWeapon_shell_object(weapon), MacIICannonWeaponImpact_VA, saved_handle);
}

/* Runs the Mac II cannon firing path: computes a scaled value from the weapon fields, tests it through
   WeaponFireCheck, creates a type-0x2B object with EffectCreateInstance, and sets the fired flag at
   offset 0x50. */
void MacIICannonWeapon_Fire(uint32_t weapon, uint32_t shot, uint32_t time)
{
	uint32_t ammo = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, target_count = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, stack_58 = 0, stack_5C = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	target_count = WeaponShot_target_count(shot);
	ebp = time;
	f0 = x87_round(x87_round((double)(int32_t)WeaponShot_shots(shot) * (double)WeaponShot_cost_scale(shot)) * FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(weapon))));
	WeaponShot_fired(shot) = 0u;
	g_esp = g_esp - 0x48u;
	stack_5C = float_to_bits((float)f0);
	if (target_count != 0u)
	{
		eax = WeaponFireCheck(weapon, ebp, MEM32(Weapon_ammo(weapon)), stack_5C);
		if (eax != 0u)
		{
			SceneObjectGetAttachedTransform(Weapon_model(weapon), Weapon_node(weapon), g_esp + 0x24u, g_esp, &ignored, &ignored_2);
			eax = WeaponComputeShotDirection(weapon, WeaponShot_targets(shot)[0], g_esp + 0x24u, g_esp, MacIICannonConstants_aim_angle_BITS(MacIICannonWeaponConstants_VA), WeaponShot_accuracy_BITS(shot), g_esp + 0xCu);
			if (eax != 0u || WeaponShot_player_trigger(shot) != 0u)
			{
				OrthonormalBasisBuildFromDirection(g_esp + 0x24u, g_esp + 0xCu, &ignored, &ignored_2, &ebp);
				stack_58 = MacIICannonConstants_speed_BITS(MacIICannonWeaponConstants_VA);
				stack_4C = g_esp + 0xCu;
				stack = shot + 8u;
				stack_54 = g_esp + 0x18u;
				ebx = stack_4C;
				ecx = stack;
				eax = stack_54;
				t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_58));
				t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_58)) + FLOAT_AT(ecx));
				t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_58)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t2;
				MEMF(eax + 4u) = (float)t3;
				EffectCreateInstance(0x2Bu, Weapon_model(weapon), Weapon_node(weapon), 0u, g_esp, g_esp + 0x24u, 0u, &ignored, &ignored_2);
				vcBeamParticleSystemEmitParticle(MacIICannonWeapon_shell_object(weapon), g_esp, g_esp + 0x18u, MacIICannonConstants_shot_size_BITS(MacIICannonWeaponConstants_VA));
				eax = vcObjectListGetNext(MacIICannonWeaponSounds_VA);
				vcSoundPlayAtPoint(eax, g_esp);
				ammo = Weapon_ammo(weapon);
				MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - x87_float(stack_5C));
				Weapon_last_shot(weapon) = ebp;
				WeaponShot_fired(shot) = 1u;
			}
		}
	}
	g_esp = g_esp + 0x48u;
}

/* The MacIICannonWeapon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MacIICannonWeapon_StateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, weapon = 0, weapon_2 = 0, weapon_handle = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		weapon_2 = object;
		MacIICannonWeapon_Create(weapon_2, handle);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			vcBeamParticleSystemStop(MacIICannonWeapon_shell_object(object));
			return 1u;
		}
		if (id == 0xFFFEu)
		{
			vcObjectRelease(MacIICannonWeapon_shell_object(object));
			return 1u;
		}
		if (id != 0x3E8u)
			return 0u;
		MacIICannonWeapon_Fire(object, data, time);
		return 1u;
	}
	weapon = object;
	weapon_handle = handle;
	MacIICannonWeapon_SetTarget(data, ebx, ebp, weapon, weapon_handle);
	return 1u;
}

/* Registers the MacIICannonWeapon type (Weapon 33), its sound MAC2_FireCannon_M.wav: MacII's: fills its
   GameObjectType and stores it in its family. */
void MacIICannonWeapon_Register(uint32_t family)
{
	GameObjectType_load(MacIICannonWeaponType_VA) = 0u;
	GameObjectType_collect(MacIICannonWeaponType_VA) = 0u;
	GameObjectType_version(MacIICannonWeaponType_VA) = 0u;
	GameObjectType_flags(MacIICannonWeaponType_VA) = 0u;
	GameObjectType_size(MacIICannonWeaponType_VA) = 0x20u;
	GameObjectType_startup(MacIICannonWeaponType_VA) = MacIICannonWeapon_Startup_VA;
	GameObjectType_shutdown(MacIICannonWeaponType_VA) = MacIICannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(MacIICannonWeaponType_VA) = MacIICannonWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[33] = MacIICannonWeaponType_VA;
	x86_rep_stos32(MacIICannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(MacIICannonWeaponSpec_VA) = MacIICannonConstants_cost_VA(MacIICannonWeaponConstants_VA);
	WeaponSpec_reload(MacIICannonWeaponSpec_VA) = MacIICannonConstants_reload_VA(MacIICannonWeaponConstants_VA);
	MEM32(MacIICannonWeaponSpec_VA + 0x4u) = MacIICannonConstants_unused_second_word_VA(MacIICannonWeaponConstants_VA);
	WeaponSpec_range(MacIICannonWeaponSpec_VA) = MacIICannonConstants_range_VA(MacIICannonWeaponConstants_VA);
	WeaponSpec_damage(MacIICannonWeaponSpec_VA) = MacIICannonWeaponConstants_VA;
	WeaponSpec_speed(MacIICannonWeaponSpec_VA) = MacIICannonConstants_speed_VA(MacIICannonWeaponConstants_VA);
	WeaponSpec_alert_radius(MacIICannonWeaponSpec_VA) = MacIICannonWeaponAlertRadius_VA;
}

/* Returns the SumoPackWeaponSpec_VA pointer that callers use as the Sumo pack weapon spec. */
uint32_t SumoPackWeaponGetSpec(void)
{
	return SumoPackWeaponSpec_VA;
}

/* The SumoPackWeapon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t SumoPackWeapon_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_3 = 0;

	esi = SumoPackWeaponModels_VA;
	do
	{
		vcObjectRelease(MEM32(esi));
		esi += 4u;
	} while ((int32_t)esi < 0x21D814);
	GameObjectTypeRelease(3u, 9u, &ignored, &ignored_3);
	GameObjectTypeRelease(3u, 5u, &eax, &ignored_3);
	return eax;
}

/* Loads the Sumo pack weapon text by calling ObjectFindEmbeddedChildIndex for each 0x1A42xx string and
   storing the results in the 0x21D854 through 0x21D88C globals. */
void SumoPackWeaponFindModelNodes(uint32_t model)
{
	uint32_t eax = 0, esi = 0;

	esi = model;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoBackpackText_VA);
	SumoPackWeaponModelNodes(0) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoChestText_VA);
	SumoPackWeaponModelNodes(1) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoCrotchpieceText_VA);
	SumoPackWeaponModelNodes(2) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoLeftshoulderText_VA);
	SumoPackWeaponModelNodes(3) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoRightshoulderText_VA);
	SumoPackWeaponModelNodes(4) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoLeftthighText_VA);
	SumoPackWeaponModelNodes(5) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoRightthighText_VA);
	SumoPackWeaponModelNodes(6) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoLeftlegFrontText_VA);
	SumoPackWeaponModelNodes(7) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoLeftlegBackText_VA);
	SumoPackWeaponModelNodes(8) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoRightlegFrontText_VA);
	SumoPackWeaponModelNodes(9) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoRightlegBackText_VA);
	SumoPackWeaponModelNodes(10) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoLeftarmFrontText_VA);
	SumoPackWeaponModelNodes(11) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoLeftarmBackText_VA);
	SumoPackWeaponModelNodes(12) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoRightarmFrontText_VA);
	SumoPackWeaponModelNodes(13) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SumoRightarmBackText_VA);
	SumoPackWeaponModelNodes(14) = eax;
}

/* The SumoPackWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SumoPackWeapon_Startup(void)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0;
	uint32_t saved_eax = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	eax = LevelObjectGetTypeFlags();
	saved_eax = eax;
	SumoPackWeaponPieceCount = 0xFu;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoBackpackText_VA);
	SumoPackWeaponModels(0) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoChestText_VA);
	SumoPackWeaponModels(1) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoCrotchpieceText_VA);
	SumoPackWeaponModels(2) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftshoulderText_VA);
	SumoPackWeaponModels(3) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightshoulderText_VA);
	SumoPackWeaponModels(4) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftthighText_VA);
	SumoPackWeaponModels(5) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightthighText_VA);
	SumoPackWeaponModels(6) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftlegFrontText_VA);
	SumoPackWeaponModels(7) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftlegBackText_VA);
	SumoPackWeaponModels(8) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightlegFrontText_VA);
	SumoPackWeaponModels(9) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightlegBackText_VA);
	SumoPackWeaponModels(10) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftarmFrontText_VA);
	SumoPackWeaponModels(11) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftarmBackText_VA);
	SumoPackWeaponModels(12) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightarmFrontText_VA);
	SumoPackWeaponModels(13) = eax;
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightarmBackText_VA);
	SumoPackWeaponModels(14) = eax;
	edi = SumoPackWeaponModels_VA;
	esi = 0u;
	ebx = 4u;
	do
	{
		vcSceneObjectChangeFlags(MEM32(edi), 0x14u, esi);
		edi += ebx;
	} while ((int32_t)edi < 0x21D814);
	eax = vcMultiSubObjectCreateByName(SumoPackWeaponVf1axText_VA);
	edi = eax;
	SumoPackWeaponFindModelNodes(edi);
	vcObjectRelease(edi);
	eax = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(1), SumoChestLText_VA);
	handle = SumoPackWeaponModels(1);
	SumoPackWeaponSumoChestLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoChestRText_VA);
	SumoPackWeaponSumoChestRNode = eax;
	eax = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(3), SumoShoulderLText_VA);
	handle = SumoPackWeaponModels(4);
	SumoPackWeaponSumoShoulderLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoShoulderRText_VA);
	handle = SumoPackWeaponModels(5);
	SumoPackWeaponSumoShoulderRNode = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoHipLText_VA);
	SumoPackWeaponSumoHipLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(6), SumoHipRText_VA);
	handle = SumoPackWeaponModels(7);
	SumoPackWeaponSumoHipRNode = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoLegL01Text_VA);
	handle = SumoPackWeaponModels(8);
	SumoPackWeaponSumoLegL01Node = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoLegL03Text_VA);
	SumoPackWeaponSumoLegL03Node = eax;
	eax = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(9), SumoLegR01Text_VA);
	handle = SumoPackWeaponModels(10);
	SumoPackWeaponSumoLegR01Node = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoLegR03Text_VA);
	handle = SumoPackWeaponModels(12);
	SumoPackWeaponSumoLegR03Node = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoWristLText_VA);
	SumoPackWeaponSumoWristLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(14), SumoWristRText_VA);
	SumoPackWeaponSumoWristRNode = eax;
	eax = MissileLauncherData_volley_spread_VA(SumoPackWeaponLaunchers_VA) + 0x8u;
	ecx = MissileLauncherData_tube_nodes_VA(SumoPackWeaponLaunchers_VA);
	edi = 0x3F800000u;
	do
	{
		MEM32(ecx - 0x10u) = esi;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = ebx;
		do
		{
			MEM32(eax - 8u) = esi;
			MEM32(eax - 4u) = esi;
			MEM32(eax) = esi;
			MEM32(eax + 0xB8u) = esi;
			MEM32(eax + 0xBCu) = esi;
			MEM32(eax + 0xC0u) = edi;
			MEM32(eax + 0x178u) = esi;
			MEM32(eax + 0x17Cu) = esi;
			MEM32(eax + 0x180u) = esi;
			eax += 0xCu;
			t1 = edx;
			edx = t1 - 1u;
		} while (t1 != 1u);
		ecx += ebx;
	} while ((int32_t)ecx < 0x21D8BC);
	eax = SumoPackWeaponSumoLegL01Node;
	edx = SumoPackWeaponSumoShoulderRNode;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[0] = SumoPackWeaponSumoShoulderLNode;
	ecx = SumoPackWeaponSumoLegR01Node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[2] = eax;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[3] = ecx;
	MissileLauncherData_drift_centre(SumoPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_drift_spread(SumoPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_fire_mode(SumoPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_tube_count(SumoPackWeaponLaunchers(0)) = ebx;
	MissileLauncherData_per_tube(SumoPackWeaponLaunchers(0)) = ebx;
	MissileLauncherData_launch_gap(SumoPackWeaponLaunchers(0)) = 0xC8u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[3] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[6] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[8] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[9] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[10] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[11] = 0u;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[1] = edx;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[15] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[18] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[20] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[21] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[22] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[23] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[24] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[25] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[26] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[27] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[28] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[29] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[30] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[31] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[32] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[33] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[34] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[35] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[36] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[37] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[38] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[39] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[40] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[41] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[42] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[43] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[44] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[45] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[46] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(0))[47] = 0u;
	eax = MissileLauncherData_volley_spread_VA(SumoPackWeaponLaunchers(1)) + 0x8u;
	ecx = MissileLauncherData_tube_nodes_VA(SumoPackWeaponLaunchers(1));
	do
	{
		MEM32(ecx - 0x10u) = esi;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = ebx;
		do
		{
			MEM32(eax - 8u) = esi;
			MEM32(eax - 4u) = esi;
			MEM32(eax) = esi;
			MEM32(eax + 0xB8u) = esi;
			MEM32(eax + 0xBCu) = esi;
			MEM32(eax + 0xC0u) = edi;
			MEM32(eax + 0x178u) = esi;
			MEM32(eax + 0x17Cu) = esi;
			MEM32(eax + 0x180u) = esi;
			eax += 0xCu;
			t2 = edx;
			edx = t2 - 1u;
		} while (t2 != 1u);
		ecx += ebx;
	} while ((int32_t)ecx < 0x21DB34);
	eax = SumoPackWeaponSumoChestRNode;
	ecx = SumoPackWeaponSumoLegL03Node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[0] = SumoPackWeaponSumoChestLNode;
	edx = SumoPackWeaponSumoLegR03Node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[1] = eax;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[2] = ecx;
	MissileLauncherData_drift_centre(SumoPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_drift_spread(SumoPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_fire_mode(SumoPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_tube_count(SumoPackWeaponLaunchers(1)) = ebx;
	MissileLauncherData_per_tube(SumoPackWeaponLaunchers(1)) = ebx;
	MissileLauncherData_launch_gap(SumoPackWeaponLaunchers(1)) = 0xC8u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[3] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[6] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[8] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[9] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[10] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[11] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[15] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[18] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[20] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[21] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[22] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[23] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[24] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[25] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[26] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[27] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[28] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[29] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[30] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[31] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[32] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[33] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[34] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[35] = 0u;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[3] = edx;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[36] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[37] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[38] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[39] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[40] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[41] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[42] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[43] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[44] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[45] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[46] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(1))[47] = 0u;
	eax = MissileLauncherData_volley_spread_VA(SumoPackWeaponLaunchers(2)) + 0x8u;
	ecx = MissileLauncherData_tube_nodes_VA(SumoPackWeaponLaunchers(2));
	do
	{
		MEM32(ecx - 0x10u) = esi;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = ebx;
		do
		{
			MEM32(eax - 8u) = esi;
			MEM32(eax - 4u) = esi;
			MEM32(eax) = esi;
			MEM32(eax + 0xB8u) = esi;
			MEM32(eax + 0xBCu) = esi;
			MEM32(eax + 0xC0u) = edi;
			MEM32(eax + 0x178u) = esi;
			MEM32(eax + 0x17Cu) = esi;
			MEM32(eax + 0x180u) = esi;
			eax += 0xCu;
			t3 = edx;
			edx = t3 - 1u;
		} while (t3 != 1u);
		ecx += ebx;
	} while ((int32_t)ecx < 0x21DDAC);
	eax = SumoPackWeaponSumoShoulderLNode;
	edx = SumoPackWeaponSumoHipLNode;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[1] = SumoPackWeaponSumoShoulderRNode;
	ecx = SumoPackWeaponModels(0);
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[0] = eax;
	eax = SumoPackWeaponSumoHipRNode;
	MissileLauncherData_drift_centre(SumoPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_drift_spread(SumoPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_fire_mode(SumoPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_tube_count(SumoPackWeaponLaunchers(2)) = ebx;
	MissileLauncherData_per_tube(SumoPackWeaponLaunchers(2)) = ebx;
	MissileLauncherData_launch_gap(SumoPackWeaponLaunchers(2)) = 0xC8u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[3] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[6] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[8] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[9] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[10] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[11] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[15] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[18] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[20] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[21] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[22] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[23] = 0u;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[2] = edx;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[24] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[25] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[26] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[27] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[28] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[29] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[30] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[31] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[32] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[33] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[34] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[35] = 0u;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[3] = eax;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[36] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[37] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[38] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[39] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[40] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[41] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[42] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[43] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[44] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[45] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[46] = 0u;
	MissileLauncherData_volley_spread_BITS(SumoPackWeaponLaunchers(2))[47] = 0u;
	eax = ObjectFindEmbeddedChildIndex(ecx, SumoJetpackEffectLText_VA);
	handle = SumoPackWeaponModels(0);
	SumoPackWeaponSumoJetpackEffectLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(handle, SumoJetpackEffectRText_VA);
	SumoPackWeaponSumoJetpackEffectRNode = eax;
	if (saved_eax == 8u)
		return GameObjectTypeUse(ebx, 0x1Bu);
	GameObjectTypeUse(3u, 9u);
	return GameObjectTypeUse(3u, 5u);
}

/* Registers the SumoPackWeapon type (Weapon 13), its assets sumo_chest, sumo_backpack, sumo shoulder:
   armour pieces of a VF-1, with missile launchers of their own: fills its GameObjectType and stores it
   in its family. */
void SumoPackWeapon_Register(uint32_t family)
{
	GameObjectType_load(SumoPackWeaponType_VA) = 0u;
	GameObjectType_collect(SumoPackWeaponType_VA) = 0u;
	GameObjectType_version(SumoPackWeaponType_VA) = 0u;
	GameObjectType_flags(SumoPackWeaponType_VA) = 0u;
	GameObjectType_size(SumoPackWeaponType_VA) = 0x2A8u;
	GameObjectType_startup(SumoPackWeaponType_VA) = SumoPackWeapon_Startup_VA;
	GameObjectType_shutdown(SumoPackWeaponType_VA) = SumoPackWeapon_Shutdown_VA;
	GameObjectType_state_machine(SumoPackWeaponType_VA) = ArmourPackWeaponStateMachine_VA;
	GameObjectFamily_types(family)[13] = SumoPackWeaponType_VA;
	x86_rep_stos32(SumoPackWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(SumoPackWeaponSpec_VA) = PackWeaponConstants_cost_VA(SumoPackWeaponConstants_VA);
	WeaponSpec_reload(SumoPackWeaponSpec_VA) = PackWeaponConstants_reload_VA(SumoPackWeaponConstants_VA);
	MEM32(SumoPackWeaponSpec_VA + 0x4u) = PackWeaponConstants_unused_second_word_VA(SumoPackWeaponConstants_VA);
	WeaponSpec_range(SumoPackWeaponSpec_VA) = PackWeaponConstants_range_VA(SumoPackWeaponConstants_VA);
	WeaponSpec_damage(SumoPackWeaponSpec_VA) = SumoPackWeaponConstants_VA;
}

/* Hands back SuperVeritechPackWeaponSpec, which a veritech takes as its pack's record. */
uint32_t SuperVeritechPackWeaponGetSpec(void)
{
	return SuperVeritechPackWeaponSpec_VA;
}

/* The SuperVeritechPackWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t SuperVeritechPackWeapon_Shutdown(void)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_3 = 0;

	esi = SuperVeritechPackWeaponModels_VA;
	do
	{
		vcObjectRelease(MEM32(esi));
		esi += 4u;
	} while ((int32_t)esi < 0x21E2EC);
	GameObjectTypeRelease(3u, 9u, &ignored, &ignored_3);
	GameObjectTypeRelease(3u, 0xAu, &ignored, &ignored_3);
	GameObjectTypeRelease(3u, 5u, &ignored, &ignored_3);
	GameObjectTypeRelease(3u, 6u, &eax, &ignored_3);
	return eax;
}

/* Finds the model nodes of the super pack's back, leg and arm boosters and of the guardian's and
   fighter's missile launchers. */
void SuperVeritechPackWeaponFindModelNodes(uint32_t model)
{
	uint32_t eax = 0, esi = 0;

	esi = model;
	eax = ObjectFindEmbeddedChildIndex(esi, SVBackboostersText_VA);
	SuperVeritechPackWeaponModelNodes(0) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SVLegboosterLText_VA);
	SuperVeritechPackWeaponModelNodes(1) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SVLegboosterRText_VA);
	SuperVeritechPackWeaponModelNodes(2) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SVArmboosterLText_VA);
	SuperVeritechPackWeaponModelNodes(3) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, SVArmboosterRText_VA);
	SuperVeritechPackWeaponModelNodes(4) = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, GuardianMisslesLeftText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[0] = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, GuardianMisslesRightText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[1] = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, MisslesLeftText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[0] = eax;
	eax = ObjectFindEmbeddedChildIndex(esi, MisslesRightText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[1] = eax;
}

/* The SuperVeritechPackWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SuperVeritechPackWeapon_Startup(uint32_t ebx, uint32_t esi, uint32_t edi)
{
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	eax = LevelObjectGetTypeFlags();
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SvBackboostersText_VA;
	MEM32(g_esp + 0x14u) = eax;
	SuperVeritechPackWeaponPieceCount = 5u;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SvLegboosterLText_VA;
	SuperVeritechPackWeaponModels(0) = eax;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SvLegboosterRText_VA;
	SuperVeritechPackWeaponModels(1) = eax;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SvArmboosterLText_VA;
	SuperVeritechPackWeaponModels(2) = eax;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SvArmboosterRText_VA;
	SuperVeritechPackWeaponModels(3) = eax;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
	SuperVeritechPackWeaponModels(4) = eax;
	esi_2 = 0u;
	edi_2 = SuperVeritechPackWeaponModels_VA;
	g_esp = g_esp + 0x14u;
	do
	{
		eax = MEM32(edi_2);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x14u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		x86_call(vcSceneObjectChangeFlags_entry, 0x000CA6ABu, 0);
		g_esp = g_esp + 0xCu;
		edi_2 += 4u;
	} while ((int32_t)edi_2 < 0x21E2EC);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SuperVeritechPackWeaponVf1axText_VA;
	eax = vcMultiSubObjectCreateByName(MEM32(g_esp));
	edi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	MEM32(g_esp + 0x14u) = edi_2;
	SuperVeritechPackWeaponFindModelNodes(MEM32(g_esp));
	ecx = SuperVeritechPackWeaponModels(0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SVBackMissileLText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	edx = SuperVeritechPackWeaponModels(0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SVBackMissileRText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	SuperVeritechPackWeaponSVBackMissileLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	SuperVeritechPackWeaponSVBackMissileRNode = eax;
	eax = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers_VA) + 0x8u;
	ebx_2 = 0x3F800000u;
	ecx = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers_VA);
	g_esp = g_esp + 0x18u;
	do
	{
		MEM32(ecx - 0x10u) = esi_2;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = 4u;
		do
		{
			MEM32(eax - 8u) = esi_2;
			MEM32(eax - 4u) = esi_2;
			MEM32(eax) = esi_2;
			MEM32(eax + 0xB8u) = esi_2;
			MEM32(eax + 0xBCu) = esi_2;
			MEM32(eax + 0xC0u) = ebx_2;
			MEM32(eax + 0x178u) = esi_2;
			MEM32(eax + 0x17Cu) = esi_2;
			MEM32(eax + 0x180u) = esi_2;
			t1 = edx;
			edx = t1 - 1u;
			eax += 0xCu;
		} while (t1 != 1u);
		ecx += 4u;
	} while ((int32_t)ecx < 0x21E3BC);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = GuardianMisslesLeftText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(0)) = esi_2;
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(0)) = 2u;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(0)) = 4u;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(0)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(0)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(0)) = 0xC8u;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = GuardianMisslesRightText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[0] = eax;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[3] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[6] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[8] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[9] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[10] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[11] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[0] = 0x3ECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[1] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[2] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[3] = 0x3E19999Au;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[4] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[5] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[6] = 0xBE19999Au;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[7] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[8] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[9] = 0xBECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[10] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[11] = 0u;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[1] = eax;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[15] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[18] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[20] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[21] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[22] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(0))[23] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[12] = 0xBECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[13] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[14] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[15] = 0xBE19999Au;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[16] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[17] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[18] = 0x3E19999Au;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[19] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[20] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[21] = 0x3ECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[22] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(0))[23] = 0u;
	eax = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers(1)) + 0x8u;
	ecx = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers(1));
	g_esp = g_esp + 0x10u;
	do
	{
		MEM32(ecx - 0x10u) = esi_2;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = 4u;
		do
		{
			MEM32(eax - 8u) = esi_2;
			MEM32(eax - 4u) = esi_2;
			MEM32(eax) = esi_2;
			MEM32(eax + 0xB8u) = esi_2;
			MEM32(eax + 0xBCu) = esi_2;
			MEM32(eax + 0xC0u) = ebx_2;
			MEM32(eax + 0x178u) = esi_2;
			MEM32(eax + 0x17Cu) = esi_2;
			MEM32(eax + 0x180u) = esi_2;
			t2 = edx;
			edx = t2 - 1u;
			eax += 0xCu;
		} while (t2 != 1u);
		ecx += 4u;
	} while ((int32_t)ecx < 0x21E634);
	ecx = SuperVeritechPackWeaponSVBackMissileRNode;
	edi_2 = 2u;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(1))[0] = SuperVeritechPackWeaponSVBackMissileLNode;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(1))[1] = ecx;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(1)) = esi_2;
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(1)) = 2u;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(1)) = 4u;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(1)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(1)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(1)) = 0xC8u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[3] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[6] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[8] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[9] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[10] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[11] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[0] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[1] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[2] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[3] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[4] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[5] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[6] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[7] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[8] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[9] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[10] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[11] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[15] = 0xBEA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[18] = 0x3EA8F5C3u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[20] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[21] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[22] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(1))[23] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[12] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[13] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[14] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[15] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[16] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[17] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[18] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[19] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[20] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[21] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[22] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(1))[23] = 0u;
	eax = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers(2)) + 0x8u;
	ecx = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers(2));
	do
	{
		MEM32(ecx - 0x10u) = esi_2;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = 4u;
		do
		{
			MEM32(eax - 8u) = esi_2;
			MEM32(eax - 4u) = esi_2;
			MEM32(eax) = esi_2;
			MEM32(eax + 0xB8u) = esi_2;
			MEM32(eax + 0xBCu) = esi_2;
			MEM32(eax + 0xC0u) = ebx_2;
			MEM32(eax + 0x178u) = esi_2;
			MEM32(eax + 0x17Cu) = esi_2;
			MEM32(eax + 0x180u) = esi_2;
			t3 = edx;
			edx = t3 - 1u;
			eax += 0xCu;
		} while (t3 != 1u);
		ecx += 4u;
	} while ((int32_t)ecx < 0x21E8AC);
	edx = MEM32(g_esp + 0xCu);
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(2)) = edi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MisslesLeftText_VA;
	edi_2 = 3u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(2)) = esi_2;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(2)) = 3u;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(2)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(2)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(2)) = 0xC8u;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[0] = eax;
	eax = MEM32(g_esp + 0x14u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MisslesRightText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[3] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[6] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[8] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[0] = 0x3ECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[1] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[2] = 0xC0000000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[3] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[4] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[5] = 0xC0000000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[6] = 0xBECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[7] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[8] = 0xC0000000u;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[1] = eax;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[15] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[18] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(2))[20] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[12] = 0xBECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[13] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[14] = 0xC0000000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[15] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[16] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[17] = 0xC0000000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[18] = 0x3ECCCCCDu;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[19] = 0xC0400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(2))[20] = 0xC0000000u;
	eax = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers(3)) + 0x8u;
	ecx = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers(3));
	g_esp = g_esp + 0x10u;
	do
	{
		MEM32(ecx - 0x10u) = esi_2;
		MEM32(ecx) = 0xFFFFFFFFu;
		edx = 4u;
		do
		{
			MEM32(eax - 8u) = esi_2;
			MEM32(eax - 4u) = esi_2;
			MEM32(eax) = esi_2;
			MEM32(eax + 0xB8u) = esi_2;
			MEM32(eax + 0xBCu) = esi_2;
			MEM32(eax + 0xC0u) = ebx_2;
			MEM32(eax + 0x178u) = esi_2;
			MEM32(eax + 0x17Cu) = esi_2;
			MEM32(eax + 0x180u) = esi_2;
			t4 = edx;
			edx = t4 - 1u;
			eax += 0xCu;
		} while (t4 != 1u);
		ecx += 4u;
	} while ((int32_t)ecx < 0x21EB24);
	eax = MEM32(g_esp + 0xCu);
	ecx = SuperVeritechPackWeaponSVBackMissileLNode;
	edx = SuperVeritechPackWeaponSVBackMissileRNode;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(3)) = esi_2;
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(3)) = 2u;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(3)) = edi_2;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(3)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(3)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(3)) = 0xC8u;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(3))[0] = ecx;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[0] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[1] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[2] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[3] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[4] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[5] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[6] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[7] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[8] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[0] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[1] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[2] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[3] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[4] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[5] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[6] = 0xC1400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[7] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[8] = 0u;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(3))[1] = edx;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[12] = 0xBF800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[13] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[14] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[15] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[16] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[17] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[18] = 0x3F800000u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[19] = 0u;
	MissileLauncherData_volley_spread_BITS(SuperVeritechPackWeaponLaunchers(3))[20] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[12] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[13] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[14] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[15] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[16] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[17] = 0u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[18] = 0x41400000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[19] = 0x40A00000u;
	MissileLauncherData_tube_offsets_BITS(SuperVeritechPackWeaponLaunchers(3))[20] = 0u;
	x86_call(vcObjectRelease_entry, 0x000CB05Bu, 0);
	ecx = SuperVeritechPackWeaponModels(0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SVExhaustEffectLText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	edx = SuperVeritechPackWeaponModels(0);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = SVExhaustEffectRText_VA;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	SuperVeritechPackWeaponSVExhaustEffectLNode = eax;
	eax = ObjectFindEmbeddedChildIndex(MEM32(g_esp), MEM32(g_esp + 4u));
	SuperVeritechPackWeaponSVExhaustEffectRNode = eax;
	eax = MEM32(g_esp + 0x24u);
	g_esp = g_esp + 0x14u;
	if (eax != 8u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x39u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x1Bu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 9u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xAu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 5u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 6u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		eax = GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 0x30u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x1Bu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 4u;
	eax = GameObjectTypeUse(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp + 8u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	return eax;
}

/* Registers the SuperVeritechPackWeapon type (Weapon 12), its assets SV_back_missile, sv_backboosters,
   sv_armbooster: a VF-1's, with missile launchers of its own: fills its GameObjectType and stores it in
   its family. */
void SuperVeritechPackWeapon_Register(uint32_t family)
{
	GameObjectType_load(SuperVeritechPackWeaponType_VA) = 0u;
	GameObjectType_collect(SuperVeritechPackWeaponType_VA) = 0u;
	GameObjectType_version(SuperVeritechPackWeaponType_VA) = 0u;
	GameObjectType_flags(SuperVeritechPackWeaponType_VA) = 0u;
	GameObjectType_size(SuperVeritechPackWeaponType_VA) = 0x2A8u;
	GameObjectType_startup(SuperVeritechPackWeaponType_VA) = SuperVeritechPackWeapon_Startup_VA;
	GameObjectType_shutdown(SuperVeritechPackWeaponType_VA) = SuperVeritechPackWeapon_Shutdown_VA;
	GameObjectType_state_machine(SuperVeritechPackWeaponType_VA) = ArmourPackWeaponStateMachine_VA;
	GameObjectFamily_types(family)[12] = SuperVeritechPackWeaponType_VA;
	x86_rep_stos32(SuperVeritechPackWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(SuperVeritechPackWeaponSpec_VA) = PackWeaponConstants_cost_VA(SuperVeritechPackWeaponConstants_VA);
	WeaponSpec_reload(SuperVeritechPackWeaponSpec_VA) = PackWeaponConstants_reload_VA(SuperVeritechPackWeaponConstants_VA);
	MEM32(SuperVeritechPackWeaponSpec_VA + 0x4u) = PackWeaponConstants_unused_second_word_VA(SuperVeritechPackWeaponConstants_VA);
	WeaponSpec_range(SuperVeritechPackWeaponSpec_VA) = PackWeaponConstants_range_VA(SuperVeritechPackWeaponConstants_VA);
	WeaponSpec_damage(SuperVeritechPackWeaponSpec_VA) = SuperVeritechPackWeaponConstants_VA;
}

/* Creates two EffectCreateInstance effects (id 0x1B) at the object's scene attachment nodes (offsets
   0x5C and 0x60) and stores their handles at offsets 0x20 and 0x24 when the handle's class code is 0xC
   or 0xD. */
uint32_t ArmourPackWeaponCreateThrusts(uint32_t object_handle)
{
	uint32_t armour_pack_weapon = 0, eax = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	eax = GameObjectLastHandle;
	edi = object_handle;
	if (edi != eax)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	if (armour_pack_weapon != 0u)
	{
		t1 = ((int32_t)edi >> 11) & 0x7Fu;
		edi = t1 - 0xCu;
		if (t1 == 0xCu || edi == 1u)
		{
			EffectCreateInstance(0x1Bu, ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0], MEM32(ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x5Cu), 0u, 0u, 0u, 0u, &eax, &ignored);
			edx = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0];
			ArmourPackWeapon_thrust_effects(armour_pack_weapon)[0] = eax;
			EffectCreateInstance(0x1Bu, edx, MEM32(ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x60u), 0u, 0u, 0u, 0u, &eax, &ignored);
			ArmourPackWeapon_thrust_effects(armour_pack_weapon)[1] = eax;
		}
	}
	return eax;
}

/* Resolves the object from its handle with GameObjectFromHandle (using GameObjectLastObject when the
   handle is GameObjectLastHandle) and, when it exists, calls GameObjectDestroy on the game objects held
   in the object's 0x20 and 0x24 fields and clears both fields to 0. */
uint32_t ArmourPackWeaponDestroyThrusts(uint32_t object_handle)
{
	uint32_t armour_pack_weapon = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	if (armour_pack_weapon != 0u)
	{
		eax = ArmourPackWeapon_thrust_effects(armour_pack_weapon)[0];
		GameObjectDestroy(eax, &eax, &ignored, &ignored_2);
		handle = ArmourPackWeapon_thrust_effects(armour_pack_weapon)[1];
		ArmourPackWeapon_thrust_effects(armour_pack_weapon)[0] = 0u;
		GameObjectDestroy(handle, &eax, &ignored, &ignored_2);
		ArmourPackWeapon_thrust_effects(armour_pack_weapon)[1] = 0u;
	}
	return eax;
}

/* Gives the two thrust effects an armour pack weapon holds (+0x20 and +0x24) the boost
   ThrustEffectSetBoost takes; VeritechUpdate calls it for the pack the veritech wears
   (Veritech.pack_weapon, +0x2A4) with the same value it gives its own two thrusts. */
void ArmourPackWeaponSetThrustBoost(uint32_t weapon, uint32_t boost)
{
	uint32_t armour_pack_weapon = 0, eax = 0, edi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_boost = 0;

	saved_boost = boost;
	eax = weapon;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	if (armour_pack_weapon != 0u)
	{
		edi = saved_boost;
		ThrustEffectSetBoost(ArmourPackWeapon_thrust_effects(armour_pack_weapon)[0], edi);
		ThrustEffectSetBoost(ArmourPackWeapon_thrust_effects(armour_pack_weapon)[1], edi);
	}
}

/* The sumo pack's missile volley: at the owner's targets from one of two launchers in turn, with the
   owner's accuracy. */
uint32_t SumoPackWeaponFireMissiles(uint32_t weapon_handle)
{
	uint32_t armour_pack_weapon = 0, eax = 0, ebp = 0, ecx = 0, edx = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, owner_2 = 0;
	uint32_t stack = 0, stack_5C = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	ebp = weapon_handle;
	g_esp = g_esp - 0x28u;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	owner_2 = Weapon_owner(armour_pack_weapon);
	if (owner_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner_2, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	MEM32(g_esp) = 1u;
	MEM32(g_esp + 4u) = 2u;
	if (entity == 0u || (ebp & 0x3F800u) != 0x6800u)
	{
		g_esp = g_esp + 0x28u;
		return 0u;
	}
	EntityScaleBySkill(Weapon_owner(armour_pack_weapon), float_to_bits((float)FLOAT_AT(EntitySpec_accuracy_second(Entity_spec(entity)))), 0x3E99999Au);
	eax = ObjectGetTargetHandles(entity, Entity_missile_volley(entity), g_esp + 8u);
	if ((MEM8(Entity_motion_flags_VA(entity)) & 1u) != 0u)
	{
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon)[0], 8u, 4u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, eax, g_esp + 8u, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	eax--;
	if (eax > 3u)
	{
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	switch (eax)
	{
	case 0:
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 8u, 4u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, g_esp + 8u, &eax, &ignored_4);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x28u;
			return 1u;
		}
		t1 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t1;
		if ((int32_t)t1 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		g_esp = g_esp + 0x28u;
		return 1u;
	case 1:
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 8u, 4u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, g_esp + 8u, &ignored_3, &entity);
		t2 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t2;
		if ((int32_t)t2 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack = g_esp + 0xCu;
		stack_5C = 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + eax * 4u) * 4u + 0x28u), 8u, 4u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack_5C, stack, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		edx = t3;
		if ((int32_t)t3 < 0)
			edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = edx;
		g_esp = g_esp + 0x28u;
		return 1u;
	case 2:
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 8u, 4u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, g_esp + 8u, &ignored_3, &entity);
		t4 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t4;
		if ((int32_t)t4 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		edx = MEM32(g_esp + eax * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + edx * 4u + 0x28u), 8u, 4u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, g_esp + 0x10u, &ignored_3, &ignored_4);
		t5 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		ecx = t5;
		if ((int32_t)t5 < 0)
			ecx = ((ecx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = ecx;
		g_esp = g_esp + 0x28u;
		return 1u;
	case 3:
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 8u, 4u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, g_esp + 8u, &ignored_3, &entity);
		t6 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t6;
		if ((int32_t)t6 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack = g_esp + 0x10u;
		stack_5C = 2u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + eax * 4u) * 4u + 0x28u), 8u, 4u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack_5C, stack, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		edx = t3;
		if ((int32_t)t3 < 0)
			edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = edx;
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	unreachable();
}

/* For the armour pack weapon's scene object of the slot in edi (+0x44 + 4 per slot): places it at the
   attach transform of the slot (SceneObjectGetAttachedTransform, SceneObjectSetTransform), attaches it
   with vcSceneObjectAttach and marks it unused with ObjectStopFade. Its caller makes five of them. */
void ArmourPackWeaponAttachSceneObject(uint32_t ebx, uint32_t object, uint32_t slot, uint32_t arg0)
{
	uint32_t eax = 0, ebp = 0, ignored = 0, ignored_2 = 0;

	ebp = arg0;
	g_esp = g_esp - 0x30u;
	SceneObjectGetAttachedTransform(ebx, MEM32(ArmourPackWeapon_pack_record(object) + ebp * 4u + 0x9Cu), g_esp + 0xCu, g_esp, &ignored, &ignored_2);
	SceneObjectSetTransform(MEM32(object + slot * 4u + 0x44u), g_esp + 0xCu, g_esp);
	eax = ObjectGetAttachPointBone(ebx, MEM32(ArmourPackWeapon_pack_record(object) + ebp * 4u + 0x9Cu));
	vcSceneObjectAttach(MEM32(object + slot * 4u + 0x44u), ebx, eax);
	ObjectStopFade(MEM32(object + slot * 4u + 0x44u));
	g_esp = g_esp + 0x30u;
}

/* Sets up an armour pack weapon (SuperVeritechPackWeapon or SumoPackWeapon, the handle's type 12 or 13):
   copies the creation record (WeaponStart: owner, model, node, shell_node, ammo) into the Weapon, finds
   the model's nodes (SuperVeritechPackWeaponFindModelNodes, SumoPackWeaponFindModelNodes) and attaches
   each slot's scene object (ArmourPackWeaponAttachSceneObject, 5 or 15 slots). When the owner resolves
   and its +0x2C4 record's +0xF98 is set or the level object's type flags lack 8, it creates the missile
   launchers at +0x28 on with WeaponCreate, the owner's missiles (+0xB0) as their ammo: the player's RDF
   ones (types 9 and 10) when the owner's flags have 0x8000, else 5 and 6, two light and two heavy for
   the super veritech pack and three light for the sumo; it gives each its data from the pack record
   (MissileLauncherSetData, +0xD8 on) and hands them the pack's slot scene objects. */
void ArmourPackWeaponCreate(uint32_t object, uint32_t handle, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t data)
{
	uint16_t eax_2 = 0, ecx = 0;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = data;
	g_esp = g_esp - 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0x18u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	esi_2 = object;
	edi_2 = handle;
	eax = LevelObjectGetTypeFlags();
	MEM32(g_esp + 0x14u) = eax;
	MEM32(esi_2 + 4u) = MEM32(ebp_2);
	MEM32(esi_2 + 8u) = MEM32(ebp_2 + 4u);
	MEM32(esi_2 + 0xCu) = MEM32(ebp_2 + 8u);
	MEM32(esi_2 + 0x18u) = MEM32(ebp_2 + 0xCu);
	eax = MEM32(esi_2 + 4u);
	MEM32(esi_2 + 0x14u) = MEM32(ebp_2 + 0x10u);
	t1 = GameObjectLastHandle;
	MEM32(g_esp + 0x20u) = eax;
	if (eax != t1)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
		MEM32(g_esp + 0x10u) = eax;
	}
	else
		MEM32(g_esp + 0x10u) = GameObjectLastObject;
	t2 = ((int32_t)edi_2 >> 11) & 0x7Fu;
	edi_2 = t2 - 0xCu;
	if (t2 == 0xCu)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(ebp_2 + 4u);
		SuperVeritechPackWeaponFindModelNodes(MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 1u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 2u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 2u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 3u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 3u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 4u, MEM32(g_esp));
		edi_2 = MEM32(g_esp + 0x28u);
		g_esp = g_esp + 0x18u;
		if (edi_2 != 0u && (MEM32(MEM32(edi_2 + 0x2C4u) + 0xF98u) != 0u || (MEM8(g_esp + 0x14u) & 8u) == 0u))
		{
			eax_2 = (uint16_t)MEM32(edi_2 + 4u);
			ebx_2 = MEM32(g_esp + 0x20u);
			g_esp = g_esp - 4u;
			edi_2 += 0xB0u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFFFFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFFFFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			if ((int8_t)(eax_2 >> 8) >= 0)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 5u;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 5u;
				MEM32(esi_2 + 0x28u) = eax;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 6u;
				MEM32(esi_2 + 0x2Cu) = eax;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp + 0x48u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 6u;
			}
			else
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 9u;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 9u;
				MEM32(esi_2 + 0x28u) = eax;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xAu;
				MEM32(esi_2 + 0x2Cu) = eax;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp + 0x48u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xAu;
			}
			MEM32(esi_2 + 0x30u) = eax;
			eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
			edx = MEM32(esi_2 + 0x28u);
			g_esp = g_esp + 0x18u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(esi_2 + 0x1Cu) + 0xD8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(esi_2 + 0x34u) = eax;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			ecx_2 = MEM32(esi_2 + 0x2Cu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(esi_2 + 0x1Cu) + 0x350u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			eax = MEM32(esi_2 + 0x30u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(esi_2 + 0x1Cu) + 0x5C8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			edx = MEM32(esi_2 + 0x34u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(esi_2 + 0x1Cu) + 0x840u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			eax = MEM32(esi_2 + 0x2Cu);
			g_esp = g_esp + 0x20u;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				MEM32(eax + 0x2Cu) = MEM32(esi_2 + 0x44u);
				MEM32(eax + 0x30u) = MEM32(esi_2 + 0x44u);
			}
			eax = MEM32(esi_2 + 0x34u);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				MEM32(eax + 0x2Cu) = MEM32(esi_2 + 0x44u);
				MEM32(eax + 0x30u) = MEM32(esi_2 + 0x44u);
			}
		}
	}
	else if (edi_2 == 1u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MEM32(ebp_2 + 4u);
		SumoPackWeaponFindModelNodes(MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 1u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 2u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 2u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 3u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 3u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 4u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 5u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 5u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 6u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 6u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 7u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 7u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 8u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 8u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 9u;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 9u, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xAu;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0xAu, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0xBu, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xCu;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0xCu, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xDu;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0xDu, MEM32(g_esp));
		ebx_2 = MEM32(ebp_2 + 4u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xEu;
		ArmourPackWeaponAttachSceneObject(ebx_2, esi_2, 0xEu, MEM32(g_esp));
		eax = MEM32(g_esp + 0x50u);
		g_esp = g_esp + 0x40u;
		if (eax != 0u && (MEM32(MEM32(eax + 0x2C4u) + 0xF98u) != 0u || (MEM8(g_esp + 0x14u) & 8u) == 0u))
		{
			ecx = (uint16_t)MEM32(eax + 4u);
			ebx_2 = MEM32(g_esp + 0x20u);
			edi_2 = eax + 0xB0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFFFFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFFFFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			if ((int8_t)(ecx >> 8) >= 0)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 5u;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 5u;
				MEM32(esi_2 + 0x28u) = eax;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 5u;
			}
			else
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 9u;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 9u;
				MEM32(esi_2 + 0x28u) = eax;
				eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 9u;
			}
			MEM32(esi_2 + 0x2Cu) = eax;
			eax = WeaponCreate(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u));
			edx = MEM32(esi_2 + 0x1Cu) + 0xD8u;
			MEM32(esi_2 + 0x30u) = eax;
			eax = MEM32(esi_2 + 0x28u);
			g_esp = g_esp + 0x48u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			edx = MEM32(esi_2 + 0x2Cu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(esi_2 + 0x1Cu) + 0x350u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			ecx_2 = MEM32(esi_2 + 0x30u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(esi_2 + 0x1Cu) + 0x5C8u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			MissileLauncherSetData(MEM32(g_esp), MEM32(g_esp + 4u));
			eax = MEM32(esi_2 + 0x28u);
			g_esp = g_esp + 0x18u;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				MEM32(eax + 0x2Cu) = MEM32(esi_2 + 0x50u);
				MEM32(eax + 0x30u) = MEM32(esi_2 + 0x54u);
				MEM32(eax + 0x34u) = MEM32(esi_2 + 0x60u);
				MEM32(eax + 0x38u) = MEM32(esi_2 + 0x68u);
			}
			eax = MEM32(esi_2 + 0x2Cu);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				MEM32(eax + 0x2Cu) = MEM32(esi_2 + 0x48u);
				MEM32(eax + 0x30u) = MEM32(esi_2 + 0x48u);
				MEM32(eax + 0x34u) = MEM32(esi_2 + 0x64u);
				MEM32(eax + 0x38u) = MEM32(esi_2 + 0x6Cu);
			}
			eax = MEM32(esi_2 + 0x30u);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				MEM32(eax + 0x2Cu) = MEM32(esi_2 + 0x50u);
				MEM32(eax + 0x30u) = MEM32(esi_2 + 0x54u);
				MEM32(eax + 0x34u) = MEM32(esi_2 + 0x58u);
				MEM32(eax + 0x38u) = MEM32(esi_2 + 0x5Cu);
			}
		}
	}
	ebp_2 = 0u;
	ebx_2 = 0u;
	if ((int32_t)MEM32(MEM32(esi_2 + 0x1Cu) + 0x1Cu) > 0)
	{
		edi_2 = esi_2 + 0x44u;
		do
		{
			ecx_2 = MEM32(edi_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			x86_call(vcSceneObjectChangeFlags_entry, 0x000CBACBu, 0);
			edx = MEM32(g_esp + 0x2Cu);
			eax = MEM32(edi_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			x86_call(vcSceneObjectSetUser_entry, 0x000CBAD8u, 0);
			ecx_2 = MEM32(edi_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x1010u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			vcSceneObjectSetCollisionGroups(MEM32(g_esp), MEM32(g_esp + 4u));
			ebx_2++;
			edi_2 += 4u;
			g_esp = g_esp + 0x1Cu;
		} while ((int32_t)ebx_2 < (int32_t)MEM32(MEM32(esi_2 + 0x1Cu) + 0x1Cu));
	}
	MEM32(esi_2 + 0x2A4u) = ebp_2;
	MEM32(esi_2 + 0x80u) = ebp_2;
	MEM32(esi_2 + 0x84u) = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0xCu;
}

/* Picks a model descriptor by the selector bits of its argument (SuperVeritechPackWeaponGetSpec when the
   selector is 0xC, SumoPackWeaponGetSpec when it is 0xD, otherwise the descriptor already at offset
   0x1C), stores it at offsets 0x1C and 0x0, then clones each of its scene objects with vcObjectClone
   into the array at offset 0x44 and clears the part handles at 0x28 and 0x20. */
void ArmourPackWeaponCreatePieces(uint32_t eax, uint32_t esi)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, edi = 0, pack_record = 0;
	uint32_t t1 = 0;

	t1 = ((int32_t)eax >> 11) & 0x7Fu;
	eax_2 = t1 - 0xCu;
	if (t1 == 0xCu)
		eax_2 = SuperVeritechPackWeaponGetSpec();
	else
	{
		if (eax_2 != 1u)
		{
			pack_record = ArmourPackWeapon_pack_record(esi);
			Weapon_weapon_spec(esi) = pack_record;
			ebp = 0u;
			if (ArmourPackRecord_piece_count(pack_record) <= 0)
			{
				x86_rep_stos32(esi + 0x28u, 0u, 7u);
				eax_2 = esi + 0x20u;
				MEM32(eax_2) = 0u;
				MEM32(eax_2 + 4u) = 0u;
				return;
			}
			edi = 0x20u;
			ebx = esi + 0x44u;
			do
			{
				eax_2 = vcObjectClone(MEM32(ArmourPackWeapon_pack_record(esi) + edi));
				MEM32(ebx) = eax_2;
				edi += 4u;
				ebx += 4u;
				ebp++;
			} while ((int32_t)ebp < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(esi)));
			x86_rep_stos32(esi + 0x28u, 0u, 7u);
			eax_2 = esi + 0x20u;
			MEM32(eax_2) = 0u;
			MEM32(eax_2 + 4u) = 0u;
			return;
		}
		eax_2 = SumoPackWeaponGetSpec();
	}
	ArmourPackWeapon_pack_record(esi) = eax_2;
	pack_record = ArmourPackWeapon_pack_record(esi);
	Weapon_weapon_spec(esi) = pack_record;
	ebp = 0u;
	if (ArmourPackRecord_piece_count(pack_record) <= 0)
	{
		x86_rep_stos32(esi + 0x28u, 0u, 7u);
		eax_2 = esi + 0x20u;
		MEM32(eax_2) = 0u;
		MEM32(eax_2 + 4u) = 0u;
		return;
	}
	edi = 0x20u;
	ebx = esi + 0x44u;
	do
	{
		eax_2 = vcObjectClone(MEM32(ArmourPackWeapon_pack_record(esi) + edi));
		MEM32(ebx) = eax_2;
		edi += 4u;
		ebx += 4u;
		ebp++;
	} while ((int32_t)ebp < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(esi)));
	x86_rep_stos32(esi + 0x28u, 0u, 7u);
	eax_2 = esi + 0x20u;
	MEM32(eax_2) = 0u;
	MEM32(eax_2 + 4u) = 0u;
}

/* Detaches every cloned scene object at offset 0x44 with vcSceneObjectChangeFlags, vcSceneObjectAttach
   and vcSceneObjectSetUser, destroys the seven game objects at offset 0x28 and the two at offset 0x20
   with GameObjectDestroy, and clears the field at offset 8 of its second argument. */
uint32_t ArmourPackWeaponClear(uint32_t object, uint32_t entry)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0, t2 = 0;

	saved_entry = entry;
	edi = 0u;
	if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(object)) > 0)
	{
		esi = object + 0x44u;
		do
		{
			vcSceneObjectChangeFlags(MEM32(esi), 0x14u, 0u);
			vcSceneObjectAttach(MEM32(esi), 0u, 0xFFFFFFFFu);
			vcSceneObjectSetUser(MEM32(esi), 0u);
			edi++;
			esi += 4u;
		} while ((int32_t)edi < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(object)));
	}
	esi = object + 0x28u;
	edi = 7u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
			MEM32(esi) = 0u;
		}
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	esi = object + 0x20u;
	edi = 2u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			GameObjectDestroy(eax, &eax, &ignored_2, &ignored_3);
			MEM32(esi) = 0u;
		}
		esi += 4u;
		t2 = edi;
		edi = t2 - 1u;
	} while (t2 != 1u);
	MEM32(saved_entry + 8u) = 0u;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle (or GameObjectLastObject) and calls
   vcSceneObjectChangeFlags on every cloned scene object at offset 0x44, passing flags 0x14/0 when its
   second argument is 0 and 0x10/4 otherwise. */
uint32_t ArmourPackWeaponSetVisible(uint32_t object_handle, uint32_t visible)
{
	uint32_t armour_pack_weapon = 0, eax = 0, ebp = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, pack_record = 0;
	uint32_t stack = 0, stack_18 = 0, stack_1C = 0, saved_visible = 0;

	saved_visible = visible;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon);
	edi = 0u;
	if (ArmourPackRecord_piece_count(pack_record) <= 0)
		return pack_record;
	ebp = saved_visible;
	esi = armour_pack_weapon + 0x44u;
	do
	{
		if (ebp == 0u)
		{
			stack = 0u;
			stack_18 = 0x14u;
			stack_1C = MEM32(esi);
		}
		else
		{
			stack = 4u;
			stack_18 = 0x10u;
			stack_1C = MEM32(esi);
		}
		vcSceneObjectChangeFlags(stack_1C, stack_18, stack);
		pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon);
		edi++;
		esi += 4u;
	} while ((int32_t)edi < ArmourPackRecord_piece_count(pack_record));
	return pack_record;
}

/* Resolves a GameObject handle and marks each of its scene objects used with ObjectFadeIn when used is
   nonzero, otherwise calls ObjectFadeOut. */
void ArmourPackWeaponSetPiecesUsed(uint32_t object_handle, uint32_t used, uint32_t arg2)
{
	uint32_t armour_pack_weapon = 0, eax = 0, ebp = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_ebp = 0, saved_arg2 = 0, saved_used = 0;

	saved_used = used;
	saved_arg2 = arg2;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	edi = 0u;
	if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)) <= 0)
		return;
	ebp = saved_arg2;
	esi = armour_pack_weapon + 0x44u;
	do
	{
		saved_ebp = ebp;
		if (saved_used == 0u)
			ObjectFadeOut(MEM32(esi), saved_ebp);
		else
			ObjectFadeIn(MEM32(esi), saved_ebp);
		edi++;
		esi += 4u;
	} while ((int32_t)edi < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)));
}

/* Fires the guardian's pack volley: six missiles at each of up to five targets, its two launchers taking
   turns. */
uint32_t SuperVeritechPackWeaponFireGuardian(uint32_t pack_handle, uint32_t target_total, uint32_t target_list)
{
	uint32_t armour_pack_weapon = 0, eax = 0, ebx = 0, edx = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, owner = 0;
	uint32_t stack_8C = 0, stack = 0, saved_target_list = 0, saved_target_total = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x5Cu;
	saved_target_total = target_total;
	saved_target_list = target_list;
	ebx = pack_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	owner = Weapon_owner(armour_pack_weapon);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	MEM32(g_esp + 8u) = 0xC1400000u;
	MEM32(g_esp + 0xCu) = 0x40A00000u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0x41400000u;
	MEM32(g_esp + 0x18u) = 0x40A00000u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 1u;
	if (entity == 0u || (ebx & 0x3F800u) != 0x6000u)
	{
		g_esp = g_esp + 0x5Cu;
		return 0u;
	}
	EntityScaleBySkill(Weapon_owner(armour_pack_weapon), float_to_bits((float)FLOAT_AT(EntitySpec_accuracy_second(Entity_spec(entity)))), 0x3E99999Au);
	MEM32(g_esp + 0x38u) = Entity_orientation_BITS(entity)[0];
	MEM32(g_esp + 0x3Cu) = Entity_orientation_BITS(entity)[1];
	MEM32(g_esp + 0x40u) = Entity_orientation_BITS(entity)[2];
	MEM32(g_esp + 0x44u) = Entity_orientation_BITS(entity)[3];
	MEM32(g_esp + 0x48u) = Entity_orientation_BITS(entity)[4];
	MEM32(g_esp + 0x4Cu) = Entity_orientation_BITS(entity)[5];
	MEM32(g_esp + 0x50u) = Entity_orientation_BITS(entity)[6];
	MEM32(g_esp + 0x54u) = Entity_orientation_BITS(entity)[7];
	MEM32(g_esp + 0x58u) = Entity_orientation_BITS(entity)[8];
	MatrixRotateZ(g_esp + 0x38u, float_to_bits((float)x87_round((double)Entity_roll_angle(entity) * 0.017453292f)));
	Matrix3x3MultiplyVector(g_esp + 0x20u, g_esp + 0x38u, g_esp + 8u);
	Matrix3x3MultiplyVector(g_esp + 0x2Cu, g_esp + 0x38u, g_esp + 0x14u);
	eax = saved_target_total - 1u;
	if (eax > 4u)
	{
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	switch (eax)
	{
	case 0:
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, saved_target_list, &eax, &ignored_4);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x5Cu;
			return 1u;
		}
		t1 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t1;
		if ((int32_t)t1 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 1:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, ebx, &ignored_3, &entity);
		t2 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t2;
		if ((int32_t)t2 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 4u;
		stack = 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + eax * 4u) * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		edx = t3;
		if ((int32_t)t3 < 0)
			edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = edx;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 2:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, ebx, &ignored_3, &entity);
		t4 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t4;
		if ((int32_t)t4 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 8u;
		stack = 1u;
		edx = MEM32(g_esp + eax * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + edx * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 3:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, ebx, &ignored_3, &entity);
		t5 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t5;
		if ((int32_t)t5 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 8u;
		stack = 2u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + eax * 4u) * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		edx = t3;
		if ((int32_t)t3 < 0)
			edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = edx;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 4:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 3u, ebx, &ignored_3, &entity);
		t6 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t6;
		if ((int32_t)t6 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 8u;
		stack = 2u;
		edx = MEM32(g_esp + eax * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + edx * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	unreachable();
}

/* Fires the fighter's pack volley: six missiles at each of up to five targets, its two launchers taking
   turns. */
uint32_t SuperVeritechPackWeaponFireFighter(uint32_t owner_handle, uint32_t target_total, uint32_t target_list)
{
	uint32_t armour_pack_weapon = 0, eax = 0, ebx = 0, edx = 0, entity = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, owner = 0;
	uint32_t stack_8C = 0, stack = 0, saved_target_list = 0, saved_target_total = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x5Cu;
	saved_target_total = target_total;
	saved_target_list = target_list;
	ebx = owner_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	owner = Weapon_owner(armour_pack_weapon);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	MEM32(g_esp + 8u) = 0xC1200000u;
	MEM32(g_esp + 0xCu) = 0x40400000u;
	MEM32(g_esp + 0x10u) = 0xC0000000u;
	MEM32(g_esp + 0x14u) = 0x41200000u;
	MEM32(g_esp + 0x18u) = 0x40400000u;
	MEM32(g_esp + 0x1Cu) = 0xC0000000u;
	MEM32(g_esp) = 2u;
	MEM32(g_esp + 4u) = 3u;
	if (entity == 0u || (ebx & 0x3F800u) != 0x6000u)
	{
		g_esp = g_esp + 0x5Cu;
		return 0u;
	}
	EntityScaleBySkill(Weapon_owner(armour_pack_weapon), float_to_bits((float)FLOAT_AT(EntitySpec_accuracy_second(Entity_spec(entity)))), 0x3E99999Au);
	MEM32(g_esp + 0x38u) = Entity_orientation_BITS(entity)[0];
	MEM32(g_esp + 0x3Cu) = Entity_orientation_BITS(entity)[1];
	MEM32(g_esp + 0x40u) = Entity_orientation_BITS(entity)[2];
	MEM32(g_esp + 0x44u) = Entity_orientation_BITS(entity)[3];
	MEM32(g_esp + 0x48u) = Entity_orientation_BITS(entity)[4];
	MEM32(g_esp + 0x4Cu) = Entity_orientation_BITS(entity)[5];
	MEM32(g_esp + 0x50u) = Entity_orientation_BITS(entity)[6];
	MEM32(g_esp + 0x54u) = Entity_orientation_BITS(entity)[7];
	MEM32(g_esp + 0x58u) = Entity_orientation_BITS(entity)[8];
	MatrixRotateZ(g_esp + 0x38u, float_to_bits((float)x87_round((double)Entity_roll_angle(entity) * 0.017453292f)));
	Matrix3x3MultiplyVector(g_esp + 0x20u, g_esp + 0x38u, g_esp + 8u);
	Matrix3x3MultiplyVector(g_esp + 0x2Cu, g_esp + 0x38u, g_esp + 0x14u);
	eax = saved_target_total - 1u;
	if (eax > 4u)
	{
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	switch (eax)
	{
	case 0:
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, saved_target_list, &eax, &ignored_4);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x5Cu;
			return 1u;
		}
		t1 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t1;
		if ((int32_t)t1 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 1:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, ebx, &ignored_3, &entity);
		t2 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t2;
		if ((int32_t)t2 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 4u;
		stack = 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + eax * 4u) * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		edx = t3;
		if ((int32_t)t3 < 0)
			edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = edx;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 2:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, ebx, &ignored_3, &entity);
		t4 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t4;
		if ((int32_t)t4 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 8u;
		stack = 1u;
		edx = MEM32(g_esp + eax * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + edx * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 3:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, ebx, &ignored_3, &entity);
		t5 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t5;
		if ((int32_t)t5 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 8u;
		stack = 2u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + eax * 4u) * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		edx = t3;
		if ((int32_t)t3 < 0)
			edx = ((edx - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = edx;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 4:
		ebx = saved_target_list;
		WeaponFireMissiles(MEM32(armour_pack_weapon + MEM32(g_esp + ArmourPackWeapon_next_launcher(armour_pack_weapon) * 4u) * 4u + 0x28u), 6u, 2u, Entity_flags(entity) & 0x10u, 0x3F800000u, 0x3F800000u, 3u, ebx, &ignored_3, &entity);
		t6 = (ArmourPackWeapon_next_launcher(armour_pack_weapon) + 1u) & 0x80000001u;
		eax = t6;
		if ((int32_t)t6 < 0)
			eax = ((eax - 1u) | 0xFFFFFFFEu) + 1u;
		stack_8C = ebx + 0xCu;
		stack = 2u;
		edx = MEM32(g_esp + eax * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = eax;
		WeaponFireMissiles(MEM32(armour_pack_weapon + edx * 4u + 0x28u), 6u, 2u, MEM32(entity + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, stack, stack_8C, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	unreachable();
}

/* Resolves the object from the handle at its argument with GameObjectFromHandle and, when it exists,
   composes each clone's transform from vcSceneObjectGetTransform with MatrixSetEulerAngles and
   Matrix3x3Multiply to create scene objects through SceneObjectSetTransform, releases them through
   ObjectFadeOut when the clone flag is unset, and calls GameObjectDestroy on the handle when the object
   is gone. */
uint32_t ArmourPackWeaponUpdateEjected(uint32_t entry, uint32_t object, uint32_t time)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_esi = 0, saved_time = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x94u;
	saved_time = time;
	esi = MEM32(entry);
	edi = object;
	eax = MEM32(edi + 4u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (eax == 0u)
	{
		GameObjectDestroy(esi, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 0x94u;
		return eax;
	}
	f0 = LevelGravityGet();
	ecx = MEM32(edi + 0x1Cu);
	stack = 0u;
	MEMF(g_esp + 4u) = (float)x87_round(f0 * 0.0005445f);
	if ((int32_t)MEM32(ecx + 0x1Cu) > 0)
	{
		MEM32(g_esp + 0x20u) = g_esp + 0xCu;
		MEM32(g_esp + 0x24u) = g_esp + 0xCu;
		MEM32(g_esp + 0x1Cu) = g_esp;
		esi = edi + 0x88u;
		ebp = edi + 0x44u;
		do
		{
			vcSceneObjectGetTransform(MEM32(ebp), g_esp + 0x70u, g_esp + 0xCu);
			MatrixSetEulerAngles(g_esp + 0x4Cu, MEM32(esi + 0xB8u), MEM32(esi + 0xB4u), MEM32(esi + 0xBCu));
			Matrix3x3Multiply(g_esp + 0x28u, g_esp + 0x70u, g_esp + 0x4Cu);
			saved_esi = esi;
			ebx = MEM32(g_esp + 0x20u);
			ecx = saved_esi;
			eax = MEM32(g_esp + 0x24u);
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			SceneObjectSetTransform(MEM32(ebp), g_esp + 0x28u, g_esp + 0xCu);
			MEM32(g_esp + 0x18u) = esi;
			saved_esi = esi;
			ebx = MEM32(g_esp + 0x18u);
			ecx = MEM32(g_esp + 0x1Cu);
			eax = saved_esi;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
			eax = stack + 1u;
			ebp += 4u;
			esi += 0xCu;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(MEM32(edi + 0x1Cu) + 0x1Cu));
	}
	eax = MEM32(edi + 0x84u);
	if (eax != 0u || saved_time < MEM32(edi + 0x80u))
	{
		g_esp = g_esp + 0x94u;
		return eax;
	}
	eax = MEM32(edi + 0x1Cu);
	esi = 0u;
	if ((int32_t)MEM32(eax + 0x1Cu) > 0)
	{
		ebx = edi + 0x44u;
		do
		{
			ObjectFadeOut(MEM32(ebx), 0x5DCu);
			eax = MEM32(MEM32(edi + 0x1Cu) + 0x1Cu);
			esi++;
			ebx += 4u;
		} while ((int32_t)esi < (int32_t)eax);
	}
	MEM32(edi + 0x84u) = 1u;
	g_esp = g_esp + 0x94u;
	return eax;
}

/* Ejects the armour pack: detaches its pieces from the owner, gives each a random velocity and spin, and
   makes the effects of their parting. */
uint32_t ArmourPackWeaponEject(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t arg1, uint32_t object)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = entry;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = object;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x60u;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0xBCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 0x70u);
	eax = MEM32(edi_2 + 4u);
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		edx = MEM32(MEM32(edi_2 + 0x1Cu) + 0x1Cu);
		MEM32(ebp_2 + 0x30u) = 0u;
		if ((int32_t)edx > 0)
		{
			MEM32(ebp_2 - 4u) = ebp_2 + 0x50u;
			MEM32(ebp_2 - 0x20u) = ebp_2 + 0x50u;
			MEM32(ebp_2 - 0x14u) = eax + 8u;
			MEM32(ebp_2 - 0x1Cu) = ebp_2 + 0x38u;
			MEM32(ebp_2 - 0xCu) = ebp_2 + 0x44u;
			MEM32(ebp_2 - 0x28u) = ebp_2 + 0x44u;
			MEM32(ebp_2 - 0x2Cu) = ebp_2 + 0x44u;
			MEM32(ebp_2) = ebp_2 + 0x44u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx;
			MEM32(ebp_2 + 8u) = ebp_2 + 0x44u;
			MEM32(ebp_2 - 0x10u) = ebp_2 + 0x50u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi;
			esi_2 = edi_2 + 0x140u;
			MEM32(ebp_2 - 8u) = ebp_2 + 0x50u;
			MEM32(ebp_2 - 0x24u) = ebp_2 + 0x50u;
			MEM32(ebp_2 - 0x18u) = eax + 0x14u;
			MEM32(ebp_2 + 4u) = 0x3D072B02u;
			edi_2 += 0x44u;
			do
			{
				edx = MEM32(edi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				x86_call(vcSceneObjectAttach_entry, 0x000CC6DCu, 0);
				eax = MEM32(edi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				x86_call(vcSceneObjectSetUser_entry, 0x000CC6E6u, 0);
				ecx = MEM32(edi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				x86_call(vcSceneObjectChangeFlags_entry, 0x000CC6F2u, 0);
				ecx = MEM32(edi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x38u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0xCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				x86_call(vcSceneObjectGetTransform_entry, 0x000CC702u, 0);
				eax = MEM32(ebp_2 + 0x20u);
				ecx = MEM32(ebp_2 + 0x2Cu);
				MEM32(ebp_2 + 0x50u) = MEM32(ebp_2 + 0x14u);
				MEM32(ebp_2 + 0x54u) = eax;
				MEM32(ebp_2 + 0x58u) = ecx;
				g_esp = g_esp + 0x2Cu;
				f0 = vcRandomSpread();
				MEMF(ebp_2 + 0x5Cu) = (float)x87_round(x87_round(f0 * 3.0) + 12.0);
				ebx_2 = MEM32(ebp_2 - 4u);
				eax = MEM32(ebp_2 - 0x20u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x5Cu));
				t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x5Cu));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x5Cu));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t1;
				ebx_2 = MEM32(ebp_2 - 0x1Cu);
				ecx = MEM32(ebp_2 - 0x14u);
				eax = MEM32(ebp_2 - 0xCu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				t2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t2;
				ebx_2 = MEM32(ebp_2 - 0x28u);
				t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
				f0_2 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
				if (!(0.0f >= f0_2))
				{
					f0_2 = x87_round(sqrt(f0_2));
					f1 = x87_round(1.0 / f0_2);
					f3 = f1;
					t4 = x87_round(FLOAT_AT(ebx_2 + 8u) * f3);
					t5 = x87_round(FLOAT_AT(ebx_2 + 4u) * f1);
					t6 = x87_round(f3 * FLOAT_AT(ebx_2));
					MEMF(ebx_2 + 8u) = (float)t4;
					MEMF(ebx_2 + 4u) = (float)t5;
					MEMF(ebx_2) = (float)t6;
					MEMF(ebp_2 + 0x34u) = (float)f0_2;
				}
				else
					MEMF(ebp_2 + 0x34u) = (float)f0_2;
				f0 = vcRandomSpread();
				MEMF(ebp_2 + 0x5Cu) = (float)x87_round(x87_round(f0 + f0) + 1e+01);
				ebx_2 = MEM32(ebp_2 - 0x2Cu);
				eax = MEM32(ebp_2);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 0x5Cu));
				t7 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 0x5Cu));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 0x5Cu));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t7;
				ebx_2 = MEM32(ebp_2 - 0x10u);
				ecx = MEM32(ebp_2 + 8u);
				eax = MEM32(ebp_2 - 8u);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t8 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t8;
				edx = esi_2 - 0xB8u;
				MEM32(ebp_2 + 0x5Cu) = edx;
				ebx_2 = MEM32(ebp_2 - 0x18u);
				ecx = MEM32(ebp_2 - 0x24u);
				eax = MEM32(ebp_2 + 0x5Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
				t9 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t9;
				MEM32(ebp_2 + 0x34u) = edx;
				MEM32(ebp_2 + 0x5Cu) = edx;
				ebx_2 = MEM32(ebp_2 + 0x34u);
				eax = MEM32(ebp_2 + 0x5Cu);
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 + 4u));
				t10 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 + 4u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 + 4u));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t10;
				f0 = vcRandomSpread();
				MEMF(esi_2 - 4u) = (float)x87_round(f0 * 0.65999997f);
				f0 = vcRandomSpread();
				MEMF(esi_2) = (float)x87_round(f0 * 1.485f);
				f0 = vcRandomSpread();
				MEMF(esi_2 + 4u) = (float)x87_round(f0 * 0.32999998f);
				if (!(fabs(FLOAT_AT(ebp_2 + 0x20u)) < 1.0))
				{
					MEM32(esi_2 + 0xB0u) = 0u;
					MEM32(esi_2 + 0xB4u) = 0x42B40000u;
					MEM32(esi_2 + 0xB8u) = 0u;
				}
				else
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2 + 0xB8u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2 + 0xB0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2 + 0xB4u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2 + 0xCu;
					MatrixGetHeadingPitchRoll(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
					g_esp = g_esp + 0x10u;
				}
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2 - 0xB8u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x38u;
				Vector3NormalizeReturnLength(MEM32(g_esp), MEM32(g_esp + 4u), &ignored, &f0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x38u;
				MEMF(ebp_2 + 0x34u) = (float)x87_round(f0 * 30.30303f);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x5Cu;
				OrthonormalBasisBuildFromDirection(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_3, &ignored, &ebp_2);
				f0_2 = x87_round(FLOAT_AT(ebp_2 + 0x34u) * 0.75);
				g_esp = g_esp + 0x10u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x5Cu;
				ecx = ebp_2 + 0x38u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				MEMF(g_esp) = (float)f0_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x39u;
				EffectCreateInstance(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u), &ignored_3, &ignored);
				edx = MEM32(MEM32(MEM32(ebp_2 + 0x70u) + 0x1Cu) + 0x1Cu);
				eax = MEM32(ebp_2 + 0x30u) + 1u;
				edi_2 += 4u;
				esi_2 += 0xCu;
				MEM32(ebp_2 + 0x30u) = eax;
				g_esp = g_esp + 0x1Cu;
			} while ((int32_t)eax < (int32_t)edx);
		}
	}
	eax = MEM32(ebp_2 + 0x68u);
	edx = MEM32(eax + 0x10u) | 1u;
	MEM16(eax + 0xEu) = 1u;
	MEM32(eax + 0x10u) = edx;
	g_esp = ebp_2 + 0x60u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Runs the super veritech and sumo packs: makes their pieces when created, ejects them on destruction if
   they show, flies the ejected pieces and releases the clones. */
uint32_t ArmourPackWeaponStateMachine(uint32_t ebx, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t armour_pack_weapon = 0, eax = 0, ecx = 0, edi = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, sender = 0;
	uint32_t saved_data = 0, saved_object = 0;
	uint8_t t1 = 0;

	saved_object = object;
	saved_data = data;
	ecx = state;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (ecx != 0x7FFFu)
	{
		if (ecx != 1u)
			return 0u;
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_update(game_object_entry) = ArmourPackWeaponUpdateEjected_VA;
			ArmourPackWeapon_clones_time(object) = time + 0x1F4u;
			GameObjectEntry_timer(game_object_entry) = 0x7D0;
			return ecx;
		}
		if (id != 0xFFFBu && id != 0xFFFAu)
			return 0u;
		ArmourPackWeaponClear(object, game_object_entry);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		ArmourPackWeaponCreatePieces(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			armour_pack_weapon = object;
			eax = vcSceneObjectGetFlags(ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0]);
			t1 = eax & 4u;
			eax = saved_data;
			if (t1 != 0u)
			{
				ArmourPackWeaponClear(armour_pack_weapon, game_object_entry);
				return 1u;
			}
			MEM32(eax) = 0u;
			ArmourPackWeaponEject(armour_pack_weapon, sender, game_object_entry, handle, game_object_entry, handle, armour_pack_weapon);
			return 1u;
		}
		if (id != 0xFFFEu)
			return 0u;
		armour_pack_weapon = object;
		edi = 0u;
		if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)) <= 0)
			return 1u;
		esi = armour_pack_weapon + 0x44u;
		do
		{
			vcObjectRelease(MEM32(esi));
			MEM32(esi) = 0u;
			edi++;
			esi += 4u;
		} while ((int32_t)edi < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)));
		return 1u;
	}
	ArmourPackWeaponCreate(saved_object, handle, ebx, sender, game_object_entry, handle, game_object_entry, data);
	return 1u;
}

/* Returns the PodOfficerArmCannonWeaponSpec_VA pointer to the pod officer arm cannon weapon spec. */
uint32_t PodOfficerArmCannonWeaponSpecGet(void)
{
	return PodOfficerArmCannonWeaponSpec_VA;
}

/* The PodOfficerArmCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PodOfficerArmCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(PodOfficerArmCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(PodOfficerArmCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(PodOfficerArmCannonWeaponConstants_VA));
	PodOfficerArmCannonWeaponMaterial = eax;
	PodOfficerArmCannonWeaponEffectTypes(0) = 0x29u;
	PodOfficerArmCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The PodOfficerArmCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PodOfficerArmCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(PodOfficerArmCannonWeaponMaterial);
	PodOfficerArmCannonWeaponMaterial = 0u;
	vcObjectListRelease(PodOfficerArmCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the PodOfficerArmCannonWeapon type (Weapon 31), its sound OfficerPod_ArmCannon_M.wav: every
   Pod Officer's: fills its GameObjectType and stores it in its family. */
void PodOfficerArmCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(PodOfficerArmCannonWeaponType_VA) = 0xA8u;
	GameObjectType_startup(PodOfficerArmCannonWeaponType_VA) = PodOfficerArmCannonWeapon_Startup_VA;
	GameObjectType_shutdown(PodOfficerArmCannonWeaponType_VA) = PodOfficerArmCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodOfficerArmCannonWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(PodOfficerArmCannonWeaponType_VA) = 0u;
	GameObjectType_collect(PodOfficerArmCannonWeaponType_VA) = 0u;
	GameObjectType_version(PodOfficerArmCannonWeaponType_VA) = 0u;
	GameObjectType_flags(PodOfficerArmCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[31] = PodOfficerArmCannonWeaponType_VA;
	x86_rep_stos32(PodOfficerArmCannonWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(PodOfficerArmCannonWeaponGunSpec_VA) = PodOfficerArmCannonWeaponConstants_VA;
	GunSpec_damage(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_damage_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_cost(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_cost_VA(PodOfficerArmCannonWeaponConstants_VA);
	MEM32(PodOfficerArmCannonWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_range(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_range_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_reload(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_reload_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_shots(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_shots_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_life(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_life_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_speed(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_speed_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_length(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_length_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_shot_size(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_color(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_color_VA(PodOfficerArmCannonWeaponConstants_VA);
	MEM32(PodOfficerArmCannonWeaponGunSpec_VA + 0x30u) = PodOfficerArmCannonWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_shot_gap_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_shot_gap_random(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_burst_gap(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_burst_gap_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_burst_gap_random(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_burst_shots(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_burst_shots_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_burst_shots_random(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(PodOfficerArmCannonWeaponConstants_VA);
	x86_rep_stos32(PodOfficerArmCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_damage_VA(PodOfficerArmCannonWeaponConstants_VA);
	WeaponSpec_cost(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_cost_VA(PodOfficerArmCannonWeaponConstants_VA);
	WeaponSpec_reload(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_reload_VA(PodOfficerArmCannonWeaponConstants_VA);
	MEM32(PodOfficerArmCannonWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(PodOfficerArmCannonWeaponConstants_VA);
	WeaponSpec_range(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_range_VA(PodOfficerArmCannonWeaponConstants_VA);
	WeaponSpec_speed(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_speed_VA(PodOfficerArmCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_alert_radius_VA(PodOfficerArmCannonWeaponConstants_VA);
	PodOfficerArmCannonWeaponMaterial = 0u;
}

/* Returns the RaiderXMachineGunWeaponSpec_VA pointer to the Raider X machine gun weapon spec. */
uint32_t RaiderXMachineGunWeaponSpecGet(void)
{
	return RaiderXMachineGunWeaponSpec_VA;
}

/* The RaiderXMachineGunWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RaiderXMachineGunWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(RaiderXMachineGunWeaponSounds_VA, 8u, GunConstants_sound_VA(RaiderXMachineGunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(RaiderXMachineGunWeaponConstants_VA));
	RaiderXMachineGunWeaponMaterial = eax;
	RaiderXMachineGunWeaponEffectTypes(0) = 0x28u;
	RaiderXMachineGunWeaponEffectTypes(1) = 0x34u;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x28u);
}

/* The RaiderXMachineGunWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t RaiderXMachineGunWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(RaiderXMachineGunWeaponMaterial);
	RaiderXMachineGunWeaponMaterial = 0u;
	vcObjectListRelease(RaiderXMachineGunWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x28u, &eax, &ignored_3);
	return eax;
}

/* Registers the RaiderXMachineGunWeapon type (Weapon 30), its sound MachineGunBurst_M.wav: RaiderX's:
   fills its GameObjectType and stores it in its family. */
void RaiderXMachineGunWeapon_Register(uint32_t family)
{
	GameObjectType_size(RaiderXMachineGunWeaponType_VA) = 0xA8u;
	GameObjectType_startup(RaiderXMachineGunWeaponType_VA) = RaiderXMachineGunWeapon_Startup_VA;
	GameObjectType_shutdown(RaiderXMachineGunWeaponType_VA) = RaiderXMachineGunWeapon_Shutdown_VA;
	GameObjectType_state_machine(RaiderXMachineGunWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(RaiderXMachineGunWeaponType_VA) = 0u;
	GameObjectType_collect(RaiderXMachineGunWeaponType_VA) = 0u;
	GameObjectType_version(RaiderXMachineGunWeaponType_VA) = 0u;
	GameObjectType_flags(RaiderXMachineGunWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[30] = RaiderXMachineGunWeaponType_VA;
	x86_rep_stos32(RaiderXMachineGunWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(RaiderXMachineGunWeaponGunSpec_VA) = RaiderXMachineGunWeaponConstants_VA;
	GunSpec_damage(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_damage_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_cost(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_cost_VA(RaiderXMachineGunWeaponConstants_VA);
	MEM32(RaiderXMachineGunWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_range(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_range_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_reload(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_reload_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_shots(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_shots_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_life(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_life_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_speed(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_speed_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_length(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_length_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_shot_size(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_color(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_color_VA(RaiderXMachineGunWeaponConstants_VA);
	MEM32(RaiderXMachineGunWeaponGunSpec_VA + 0x30u) = RaiderXMachineGunWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_shot_gap_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_shot_gap_random(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_burst_gap(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_burst_gap_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_burst_gap_random(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_burst_shots(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_burst_shots_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_burst_shots_random(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(RaiderXMachineGunWeaponConstants_VA);
	x86_rep_stos32(RaiderXMachineGunWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(RaiderXMachineGunWeaponSpec_VA) = GunConstants_damage_VA(RaiderXMachineGunWeaponConstants_VA);
	WeaponSpec_cost(RaiderXMachineGunWeaponSpec_VA) = GunConstants_cost_VA(RaiderXMachineGunWeaponConstants_VA);
	WeaponSpec_reload(RaiderXMachineGunWeaponSpec_VA) = GunConstants_reload_VA(RaiderXMachineGunWeaponConstants_VA);
	MEM32(RaiderXMachineGunWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(RaiderXMachineGunWeaponConstants_VA);
	WeaponSpec_range(RaiderXMachineGunWeaponSpec_VA) = GunConstants_range_VA(RaiderXMachineGunWeaponConstants_VA);
	WeaponSpec_speed(RaiderXMachineGunWeaponSpec_VA) = GunConstants_speed_VA(RaiderXMachineGunWeaponConstants_VA);
	WeaponSpec_alert_radius(RaiderXMachineGunWeaponSpec_VA) = GunConstants_alert_radius_VA(RaiderXMachineGunWeaponConstants_VA);
	RaiderXMachineGunWeaponMaterial = 0u;
}

/* Returns the MacIIArmWeaponSpec_VA pointer to the Mac II arm weapon spec. */
uint32_t MacIIArmWeaponSpecGet(void)
{
	return MacIIArmWeaponSpec_VA;
}

/* The MacIIArmWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MacIIArmWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(MacIIArmWeaponSounds_VA, 8u, GunConstants_sound_VA(MacIIArmWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(MacIIArmWeaponConstants_VA));
	MacIIArmWeaponMaterial = eax;
	MacIIArmWeaponEffectTypes(0) = 0x2Cu;
	MacIIArmWeaponEffectTypes(1) = 0x34u;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Cu);
}

/* The MacIIArmWeapon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t MacIIArmWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(MacIIArmWeaponMaterial);
	MacIIArmWeaponMaterial = 0u;
	vcObjectListRelease(MacIIArmWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Cu, &eax, &ignored_3);
	return eax;
}

/* Registers the MacIIArmWeapon type (Weapon 29), its sound MAC2_FireArmWeapon_M.wav: MacII's: fills its
   GameObjectType and stores it in its family. */
void MacIIArmWeapon_Register(uint32_t family)
{
	GameObjectType_size(MacIIArmWeaponType_VA) = 0xA8u;
	GameObjectType_startup(MacIIArmWeaponType_VA) = MacIIArmWeapon_Startup_VA;
	GameObjectType_shutdown(MacIIArmWeaponType_VA) = MacIIArmWeapon_Shutdown_VA;
	GameObjectType_state_machine(MacIIArmWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(MacIIArmWeaponType_VA) = 0u;
	GameObjectType_collect(MacIIArmWeaponType_VA) = 0u;
	GameObjectType_version(MacIIArmWeaponType_VA) = 0u;
	GameObjectType_flags(MacIIArmWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[29] = MacIIArmWeaponType_VA;
	x86_rep_stos32(MacIIArmWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(MacIIArmWeaponGunSpec_VA) = MacIIArmWeaponConstants_VA;
	GunSpec_damage(MacIIArmWeaponGunSpec_VA) = GunConstants_damage_VA(MacIIArmWeaponConstants_VA);
	GunSpec_cost(MacIIArmWeaponGunSpec_VA) = GunConstants_cost_VA(MacIIArmWeaponConstants_VA);
	MEM32(MacIIArmWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(MacIIArmWeaponConstants_VA);
	GunSpec_range(MacIIArmWeaponGunSpec_VA) = GunConstants_range_VA(MacIIArmWeaponConstants_VA);
	GunSpec_reload(MacIIArmWeaponGunSpec_VA) = GunConstants_reload_VA(MacIIArmWeaponConstants_VA);
	GunSpec_shots(MacIIArmWeaponGunSpec_VA) = GunConstants_shots_VA(MacIIArmWeaponConstants_VA);
	GunSpec_life(MacIIArmWeaponGunSpec_VA) = GunConstants_life_VA(MacIIArmWeaponConstants_VA);
	GunSpec_speed(MacIIArmWeaponGunSpec_VA) = GunConstants_speed_VA(MacIIArmWeaponConstants_VA);
	GunSpec_length(MacIIArmWeaponGunSpec_VA) = GunConstants_length_VA(MacIIArmWeaponConstants_VA);
	GunSpec_shot_size(MacIIArmWeaponGunSpec_VA) = GunConstants_shot_size_VA(MacIIArmWeaponConstants_VA);
	GunSpec_color(MacIIArmWeaponGunSpec_VA) = GunConstants_color_VA(MacIIArmWeaponConstants_VA);
	MEM32(MacIIArmWeaponGunSpec_VA + 0x30u) = MacIIArmWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(MacIIArmWeaponGunSpec_VA) = GunConstants_shot_gap_VA(MacIIArmWeaponConstants_VA);
	GunSpec_shot_gap_random(MacIIArmWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(MacIIArmWeaponConstants_VA);
	GunSpec_burst_gap(MacIIArmWeaponGunSpec_VA) = GunConstants_burst_gap_VA(MacIIArmWeaponConstants_VA);
	GunSpec_burst_gap_random(MacIIArmWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(MacIIArmWeaponConstants_VA);
	GunSpec_burst_shots(MacIIArmWeaponGunSpec_VA) = GunConstants_burst_shots_VA(MacIIArmWeaponConstants_VA);
	GunSpec_burst_shots_random(MacIIArmWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(MacIIArmWeaponConstants_VA);
	x86_rep_stos32(MacIIArmWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(MacIIArmWeaponSpec_VA) = GunConstants_damage_VA(MacIIArmWeaponConstants_VA);
	WeaponSpec_cost(MacIIArmWeaponSpec_VA) = GunConstants_cost_VA(MacIIArmWeaponConstants_VA);
	WeaponSpec_reload(MacIIArmWeaponSpec_VA) = GunConstants_reload_VA(MacIIArmWeaponConstants_VA);
	MEM32(MacIIArmWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(MacIIArmWeaponConstants_VA);
	WeaponSpec_range(MacIIArmWeaponSpec_VA) = GunConstants_range_VA(MacIIArmWeaponConstants_VA);
	WeaponSpec_speed(MacIIArmWeaponSpec_VA) = GunConstants_speed_VA(MacIIArmWeaponConstants_VA);
	WeaponSpec_alert_radius(MacIIArmWeaponSpec_VA) = GunConstants_alert_radius_VA(MacIIArmWeaponConstants_VA);
	MacIIArmWeaponMaterial = 0u;
}

/* Returns the GladiatorMachineGunWeaponSpec_VA pointer to the Gladiator machine gun weapon spec. */
uint32_t GladiatorMachineGunWeaponSpecGet(void)
{
	return GladiatorMachineGunWeaponSpec_VA;
}

/* The GladiatorMachineGunWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GladiatorMachineGunWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(GladiatorMachineGunWeaponSounds_VA, 8u, GunConstants_sound_VA(GladiatorMachineGunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(GladiatorMachineGunWeaponConstants_VA));
	GladiatorMachineGunWeaponMaterial = eax;
	GladiatorMachineGunWeaponEffectTypes(0) = 0x28u;
	GladiatorMachineGunWeaponEffectTypes(1) = 0x34u;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x28u);
}

/* The GladiatorMachineGunWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GladiatorMachineGunWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(GladiatorMachineGunWeaponMaterial);
	GladiatorMachineGunWeaponMaterial = 0u;
	vcObjectListRelease(GladiatorMachineGunWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x28u, &eax, &ignored_3);
	return eax;
}

/* Registers the GladiatorMachineGunWeapon type (Weapon 28), its sound MachineGunLoop_M.wav: Gladiator's:
   fills its GameObjectType and stores it in its family. */
void GladiatorMachineGunWeapon_Register(uint32_t family)
{
	GameObjectType_size(GladiatorMachineGunWeaponType_VA) = 0xA8u;
	GameObjectType_startup(GladiatorMachineGunWeaponType_VA) = GladiatorMachineGunWeapon_Startup_VA;
	GameObjectType_shutdown(GladiatorMachineGunWeaponType_VA) = GladiatorMachineGunWeapon_Shutdown_VA;
	GameObjectType_state_machine(GladiatorMachineGunWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(GladiatorMachineGunWeaponType_VA) = 0u;
	GameObjectType_collect(GladiatorMachineGunWeaponType_VA) = 0u;
	GameObjectType_version(GladiatorMachineGunWeaponType_VA) = 0u;
	GameObjectType_flags(GladiatorMachineGunWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[28] = GladiatorMachineGunWeaponType_VA;
	x86_rep_stos32(GladiatorMachineGunWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(GladiatorMachineGunWeaponGunSpec_VA) = GladiatorMachineGunWeaponConstants_VA;
	GunSpec_damage(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_damage_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_cost(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_cost_VA(GladiatorMachineGunWeaponConstants_VA);
	MEM32(GladiatorMachineGunWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_range(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_range_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_reload(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_reload_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_shots(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_shots_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_life(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_life_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_speed(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_speed_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_length(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_length_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_shot_size(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_color(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_color_VA(GladiatorMachineGunWeaponConstants_VA);
	MEM32(GladiatorMachineGunWeaponGunSpec_VA + 0x30u) = GladiatorMachineGunWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_shot_gap_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_shot_gap_random(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_burst_gap(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_burst_gap_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_burst_gap_random(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_burst_shots(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_burst_shots_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_burst_shots_random(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(GladiatorMachineGunWeaponConstants_VA);
	x86_rep_stos32(GladiatorMachineGunWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(GladiatorMachineGunWeaponSpec_VA) = GunConstants_damage_VA(GladiatorMachineGunWeaponConstants_VA);
	WeaponSpec_cost(GladiatorMachineGunWeaponSpec_VA) = GunConstants_cost_VA(GladiatorMachineGunWeaponConstants_VA);
	WeaponSpec_reload(GladiatorMachineGunWeaponSpec_VA) = GunConstants_reload_VA(GladiatorMachineGunWeaponConstants_VA);
	MEM32(GladiatorMachineGunWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(GladiatorMachineGunWeaponConstants_VA);
	WeaponSpec_range(GladiatorMachineGunWeaponSpec_VA) = GunConstants_range_VA(GladiatorMachineGunWeaponConstants_VA);
	WeaponSpec_speed(GladiatorMachineGunWeaponSpec_VA) = GunConstants_speed_VA(GladiatorMachineGunWeaponConstants_VA);
	WeaponSpec_alert_radius(GladiatorMachineGunWeaponSpec_VA) = GunConstants_alert_radius_VA(GladiatorMachineGunWeaponConstants_VA);
	GladiatorMachineGunWeaponMaterial = 0u;
}

/* Returns ExcaliburMachineGunWeaponSpec_VA as the weapon spec for this family. */
uint32_t ExcaliburMachineGunWeaponSpecGet(void)
{
	return ExcaliburMachineGunWeaponSpec_VA;
}

/* The ExcaliburMachineGunWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ExcaliburMachineGunWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(ExcaliburMachineGunWeaponSounds_VA, 8u, GunConstants_sound_VA(ExcaliburMachineGunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(ExcaliburMachineGunWeaponConstants_VA));
	ExcaliburMachineGunWeaponMaterial = eax;
	ExcaliburMachineGunWeaponEffectTypes(0) = 0x28u;
	ExcaliburMachineGunWeaponEffectTypes(1) = 0x34u;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x28u);
}

/* The ExcaliburMachineGunWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ExcaliburMachineGunWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ExcaliburMachineGunWeaponMaterial);
	ExcaliburMachineGunWeaponMaterial = 0u;
	vcObjectListRelease(ExcaliburMachineGunWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x28u, &eax, &ignored_3);
	return eax;
}

/* Registers the ExcaliburMachineGunWeapon type (Weapon 27), its sound MachineGunLoop_M.wav: the
   Excaliburs': fills its GameObjectType and stores it in its family. */
void ExcaliburMachineGunWeapon_Register(uint32_t family)
{
	GameObjectType_size(ExcaliburMachineGunWeaponType_VA) = 0xA8u;
	GameObjectType_startup(ExcaliburMachineGunWeaponType_VA) = ExcaliburMachineGunWeapon_Startup_VA;
	GameObjectType_shutdown(ExcaliburMachineGunWeaponType_VA) = ExcaliburMachineGunWeapon_Shutdown_VA;
	GameObjectType_state_machine(ExcaliburMachineGunWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(ExcaliburMachineGunWeaponType_VA) = 0u;
	GameObjectType_collect(ExcaliburMachineGunWeaponType_VA) = 0u;
	GameObjectType_version(ExcaliburMachineGunWeaponType_VA) = 0u;
	GameObjectType_flags(ExcaliburMachineGunWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[27] = ExcaliburMachineGunWeaponType_VA;
	x86_rep_stos32(ExcaliburMachineGunWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(ExcaliburMachineGunWeaponGunSpec_VA) = ExcaliburMachineGunWeaponConstants_VA;
	GunSpec_damage(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_damage_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_cost(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_cost_VA(ExcaliburMachineGunWeaponConstants_VA);
	MEM32(ExcaliburMachineGunWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_range(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_range_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_reload(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_reload_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_shots(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_shots_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_life(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_life_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_speed(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_speed_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_length(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_length_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_shot_size(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_color(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_color_VA(ExcaliburMachineGunWeaponConstants_VA);
	MEM32(ExcaliburMachineGunWeaponGunSpec_VA + 0x30u) = ExcaliburMachineGunWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_shot_gap_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_shot_gap_random(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_burst_gap(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_burst_gap_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_burst_gap_random(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_burst_shots(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_burst_shots_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_burst_shots_random(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(ExcaliburMachineGunWeaponConstants_VA);
	x86_rep_stos32(ExcaliburMachineGunWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_damage_VA(ExcaliburMachineGunWeaponConstants_VA);
	WeaponSpec_cost(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_cost_VA(ExcaliburMachineGunWeaponConstants_VA);
	WeaponSpec_reload(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_reload_VA(ExcaliburMachineGunWeaponConstants_VA);
	MEM32(ExcaliburMachineGunWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(ExcaliburMachineGunWeaponConstants_VA);
	WeaponSpec_range(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_range_VA(ExcaliburMachineGunWeaponConstants_VA);
	WeaponSpec_speed(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_speed_VA(ExcaliburMachineGunWeaponConstants_VA);
	WeaponSpec_alert_radius(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_alert_radius_VA(ExcaliburMachineGunWeaponConstants_VA);
	ExcaliburMachineGunWeaponMaterial = 0u;
}

/* Returns the address of the scene object type data at 0x21F2E0, which DirectFireWeaponCreate stores as
   the created object's type. */
uint32_t FPATriBarrelLaserWeaponSpecGet(void)
{
	return FPATriBarrelLaserWeaponSpec_VA;
}

/* The FPATriBarrelLaserWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPATriBarrelLaserWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(FPATriBarrelLaserWeaponSounds_VA, 8u, GunConstants_sound_VA(FPATriBarrelLaserWeaponConstants_VA), 0x43FA0000u, 0x451C4000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(FPATriBarrelLaserWeaponConstants_VA));
	FPATriBarrelLaserWeaponMaterial = eax;
	FPATriBarrelLaserWeaponEffectTypes(0) = 0x2Eu;
	FPATriBarrelLaserWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Eu);
}

/* The FPATriBarrelLaserWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FPATriBarrelLaserWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(FPATriBarrelLaserWeaponMaterial);
	FPATriBarrelLaserWeaponMaterial = 0u;
	vcObjectListRelease(FPATriBarrelLaserWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Eu, &eax, &ignored_3);
	return eax;
}

/* Registers the FPATriBarrelLaserWeapon type (Weapon 26), its sound tri-barrellaser_m.wav: one on every
   other female power armour (FemalePowerArmorInit): fills its GameObjectType and stores it in its
   family. */
void FPATriBarrelLaserWeapon_Register(uint32_t family)
{
	GameObjectType_size(FPATriBarrelLaserWeaponType_VA) = 0xA8u;
	GameObjectType_startup(FPATriBarrelLaserWeaponType_VA) = FPATriBarrelLaserWeapon_Startup_VA;
	GameObjectType_shutdown(FPATriBarrelLaserWeaponType_VA) = FPATriBarrelLaserWeapon_Shutdown_VA;
	GameObjectType_state_machine(FPATriBarrelLaserWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(FPATriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_collect(FPATriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_version(FPATriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_flags(FPATriBarrelLaserWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[26] = FPATriBarrelLaserWeaponType_VA;
	x86_rep_stos32(FPATriBarrelLaserWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(FPATriBarrelLaserWeaponGunSpec_VA) = FPATriBarrelLaserWeaponConstants_VA;
	GunSpec_damage(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_damage_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_cost(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_cost_VA(FPATriBarrelLaserWeaponConstants_VA);
	MEM32(FPATriBarrelLaserWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_range(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_range_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_reload(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_reload_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_shots(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_shots_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_life(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_life_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_speed(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_speed_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_length(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_length_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_shot_size(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_shot_size_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_color(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_color_VA(FPATriBarrelLaserWeaponConstants_VA);
	MEM32(FPATriBarrelLaserWeaponGunSpec_VA + 0x30u) = FPATriBarrelLaserWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_shot_gap_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_shot_gap_random(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_burst_gap(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_burst_gap_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_burst_gap_random(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_burst_shots(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_burst_shots_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_burst_shots_random(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(FPATriBarrelLaserWeaponConstants_VA);
	x86_rep_stos32(FPATriBarrelLaserWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_damage_VA(FPATriBarrelLaserWeaponConstants_VA);
	WeaponSpec_cost(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_cost_VA(FPATriBarrelLaserWeaponConstants_VA);
	WeaponSpec_reload(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_reload_VA(FPATriBarrelLaserWeaponConstants_VA);
	MEM32(FPATriBarrelLaserWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(FPATriBarrelLaserWeaponConstants_VA);
	WeaponSpec_range(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_range_VA(FPATriBarrelLaserWeaponConstants_VA);
	WeaponSpec_speed(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_speed_VA(FPATriBarrelLaserWeaponConstants_VA);
	WeaponSpec_alert_radius(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_alert_radius_VA(FPATriBarrelLaserWeaponConstants_VA);
	FPATriBarrelLaserWeaponMaterial = 0u;
}

/* Returns the address of the FPAAutoCannonWeapon's WeaponSpec (0x21F3E8, 0x48 bytes after its type's
   record); DirectFireWeaponCreate stores it for its type code 0x19 (Weapon 25). */
uint32_t FPAAutoCannonWeaponSpecGet(void)
{
	return FPAAutoCannonWeaponSpec_VA;
}

/* The FPAAutoCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAAutoCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(FPAAutoCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(FPAAutoCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(FPAAutoCannonWeaponConstants_VA));
	FPAAutoCannonWeaponMaterial = eax;
	FPAAutoCannonWeaponEffectTypes(0) = 0x29u;
	FPAAutoCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The FPAAutoCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FPAAutoCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(FPAAutoCannonWeaponMaterial);
	FPAAutoCannonWeaponMaterial = 0u;
	vcObjectListRelease(FPAAutoCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the FPAAutoCannonWeapon type (Weapon 25), its sound autocannonloop_m.wav: one on every other
   female power armour (FemalePowerArmorInit): fills its GameObjectType and stores it in its family. */
void FPAAutoCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(FPAAutoCannonWeaponType_VA) = 0xA8u;
	GameObjectType_startup(FPAAutoCannonWeaponType_VA) = FPAAutoCannonWeapon_Startup_VA;
	GameObjectType_shutdown(FPAAutoCannonWeaponType_VA) = FPAAutoCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(FPAAutoCannonWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(FPAAutoCannonWeaponType_VA) = 0u;
	GameObjectType_collect(FPAAutoCannonWeaponType_VA) = 0u;
	GameObjectType_version(FPAAutoCannonWeaponType_VA) = 0u;
	GameObjectType_flags(FPAAutoCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[25] = FPAAutoCannonWeaponType_VA;
	x86_rep_stos32(FPAAutoCannonWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(FPAAutoCannonWeaponGunSpec_VA) = FPAAutoCannonWeaponConstants_VA;
	GunSpec_damage(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_damage_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_cost(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_cost_VA(FPAAutoCannonWeaponConstants_VA);
	MEM32(FPAAutoCannonWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_range(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_range_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_reload(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_reload_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_shots(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_shots_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_life(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_life_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_speed(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_speed_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_length(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_length_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_shot_size(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_color(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_color_VA(FPAAutoCannonWeaponConstants_VA);
	MEM32(FPAAutoCannonWeaponGunSpec_VA + 0x30u) = FPAAutoCannonWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_shot_gap_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_shot_gap_random(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_burst_gap(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_burst_gap_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_burst_gap_random(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_burst_shots(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_burst_shots_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_burst_shots_random(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(FPAAutoCannonWeaponConstants_VA);
	x86_rep_stos32(FPAAutoCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(FPAAutoCannonWeaponSpec_VA) = GunConstants_damage_VA(FPAAutoCannonWeaponConstants_VA);
	WeaponSpec_cost(FPAAutoCannonWeaponSpec_VA) = GunConstants_cost_VA(FPAAutoCannonWeaponConstants_VA);
	WeaponSpec_reload(FPAAutoCannonWeaponSpec_VA) = GunConstants_reload_VA(FPAAutoCannonWeaponConstants_VA);
	MEM32(FPAAutoCannonWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(FPAAutoCannonWeaponConstants_VA);
	WeaponSpec_range(FPAAutoCannonWeaponSpec_VA) = GunConstants_range_VA(FPAAutoCannonWeaponConstants_VA);
	WeaponSpec_speed(FPAAutoCannonWeaponSpec_VA) = GunConstants_speed_VA(FPAAutoCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(FPAAutoCannonWeaponSpec_VA) = GunConstants_alert_radius_VA(FPAAutoCannonWeaponConstants_VA);
	FPAAutoCannonWeaponMaterial = 0u;
}

/* Returns MalePowerArmorPulseRifleWeaponSpec_VA as the weapon spec for this family. */
uint32_t MalePowerArmorPulseRifleWeaponSpecGet(void)
{
	return MalePowerArmorPulseRifleWeaponSpec_VA;
}

/* The MalePowerArmorPulseRifleWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MalePowerArmorPulseRifleWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(MalePowerArmorPulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(MalePowerArmorPulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(MalePowerArmorPulseRifleWeaponConstants_VA));
	MalePowerArmorPulseRifleWeaponMaterial = eax;
	MalePowerArmorPulseRifleWeaponEffectTypes(0) = 0x29u;
	MalePowerArmorPulseRifleWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The MalePowerArmorPulseRifleWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t MalePowerArmorPulseRifleWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(MalePowerArmorPulseRifleWeaponMaterial);
	MalePowerArmorPulseRifleWeaponMaterial = 0u;
	vcObjectListRelease(MalePowerArmorPulseRifleWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the MalePowerArmorPulseRifleWeapon type (Weapon 35), its sound pulserifle_m.wav: the male
   power armours': fills its GameObjectType and stores it in its family. */
void MalePowerArmorPulseRifleWeapon_Register(uint32_t family)
{
	GameObjectType_size(MalePowerArmorPulseRifleWeaponType_VA) = 0xA8u;
	GameObjectType_startup(MalePowerArmorPulseRifleWeaponType_VA) = MalePowerArmorPulseRifleWeapon_Startup_VA;
	GameObjectType_shutdown(MalePowerArmorPulseRifleWeaponType_VA) = MalePowerArmorPulseRifleWeapon_Shutdown_VA;
	GameObjectType_state_machine(MalePowerArmorPulseRifleWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(MalePowerArmorPulseRifleWeaponType_VA) = 0u;
	GameObjectType_collect(MalePowerArmorPulseRifleWeaponType_VA) = 0u;
	GameObjectType_version(MalePowerArmorPulseRifleWeaponType_VA) = 0u;
	GameObjectType_flags(MalePowerArmorPulseRifleWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[35] = MalePowerArmorPulseRifleWeaponType_VA;
	x86_rep_stos32(MalePowerArmorPulseRifleWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(MalePowerArmorPulseRifleWeaponGunSpec_VA) = MalePowerArmorPulseRifleWeaponConstants_VA;
	GunSpec_damage(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_damage_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_cost(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_cost_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	MEM32(MalePowerArmorPulseRifleWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_range(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_reload(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_shots(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_life(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_speed(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_length(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_shot_size(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_color(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	MEM32(MalePowerArmorPulseRifleWeaponGunSpec_VA + 0x30u) = MalePowerArmorPulseRifleWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_shot_gap_random(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_burst_gap(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_burst_gap_random(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_burst_shots(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_burst_shots_random(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	x86_rep_stos32(MalePowerArmorPulseRifleWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_damage_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	WeaponSpec_cost(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_cost_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	WeaponSpec_reload(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_reload_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	MEM32(MalePowerArmorPulseRifleWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	WeaponSpec_range(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_range_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	WeaponSpec_speed(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_speed_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	WeaponSpec_alert_radius(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_alert_radius_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	MalePowerArmorPulseRifleWeaponMaterial = 0u;
}

/* Returns MalePowerArmorImpactCannonWeaponSpec_VA as the weapon spec for this family. */
uint32_t MalePowerArmorImpactCannonWeaponSpecGet(void)
{
	return MalePowerArmorImpactCannonWeaponSpec_VA;
}

/* The MalePowerArmorImpactCannonWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t MalePowerArmorImpactCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(MalePowerArmorImpactCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(MalePowerArmorImpactCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(MalePowerArmorImpactCannonWeaponConstants_VA));
	MalePowerArmorImpactCannonWeaponMaterial = eax;
	MalePowerArmorImpactCannonWeaponEffectTypes(0) = 0x29u;
	MalePowerArmorImpactCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The MalePowerArmorImpactCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t MalePowerArmorImpactCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(MalePowerArmorImpactCannonWeaponMaterial);
	MalePowerArmorImpactCannonWeaponMaterial = 0u;
	vcObjectListRelease(MalePowerArmorImpactCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the MalePowerArmorImpactCannonWeapon type (Weapon 22), its sound impactcannon_m.wav: the
   male power armours': fills its GameObjectType and stores it in its family. */
void MalePowerArmorImpactCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(MalePowerArmorImpactCannonWeaponType_VA) = 0xA8u;
	GameObjectType_startup(MalePowerArmorImpactCannonWeaponType_VA) = MalePowerArmorImpactCannonWeapon_Startup_VA;
	GameObjectType_shutdown(MalePowerArmorImpactCannonWeaponType_VA) = MalePowerArmorImpactCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(MalePowerArmorImpactCannonWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(MalePowerArmorImpactCannonWeaponType_VA) = 0u;
	GameObjectType_collect(MalePowerArmorImpactCannonWeaponType_VA) = 0u;
	GameObjectType_version(MalePowerArmorImpactCannonWeaponType_VA) = 0u;
	GameObjectType_flags(MalePowerArmorImpactCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[22] = MalePowerArmorImpactCannonWeaponType_VA;
	x86_rep_stos32(MalePowerArmorImpactCannonWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(MalePowerArmorImpactCannonWeaponGunSpec_VA) = MalePowerArmorImpactCannonWeaponConstants_VA;
	GunSpec_damage(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_damage_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_cost(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_cost_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	MEM32(MalePowerArmorImpactCannonWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_range(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_range_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_reload(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_reload_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_shots(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_shots_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_life(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_life_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_speed(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_speed_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_length(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_length_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_shot_size(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_color(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_color_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	MEM32(MalePowerArmorImpactCannonWeaponGunSpec_VA + 0x30u) = MalePowerArmorImpactCannonWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_shot_gap_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_shot_gap_random(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_burst_gap(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_burst_gap_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_burst_gap_random(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_burst_shots(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_burst_shots_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_burst_shots_random(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	x86_rep_stos32(MalePowerArmorImpactCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_damage_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	WeaponSpec_cost(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_cost_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	WeaponSpec_reload(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_reload_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	MEM32(MalePowerArmorImpactCannonWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	WeaponSpec_range(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_range_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	WeaponSpec_speed(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_speed_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_alert_radius_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	MalePowerArmorImpactCannonWeaponMaterial = 0u;
}

/* Returns FighterPodGunWeaponSpec_VA as the weapon spec for this family. */
uint32_t FighterPodGunWeaponSpecGet(void)
{
	return FighterPodGunWeaponSpec_VA;
}

/* The FighterPodGunWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FighterPodGunWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(FighterPodGunWeaponSounds_VA, 8u, GunConstants_sound_VA(FighterPodGunWeaponConstants_VA), 0x43FA0000u, 0x451C4000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(FighterPodGunWeaponConstants_VA));
	FighterPodGunWeaponMaterial = eax;
	FighterPodGunWeaponEffectTypes(0) = 0x32u;
	FighterPodGunWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x32u);
}

/* The FighterPodGunWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FighterPodGunWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(FighterPodGunWeaponMaterial);
	FighterPodGunWeaponMaterial = 0u;
	vcObjectListRelease(FighterPodGunWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x32u, &eax, &ignored_3);
	return eax;
}

/* Registers the FighterPodGunWeapon type (Weapon 21), its sound fighterpodgun.wav: FighterPod's: fills
   its GameObjectType and stores it in its family. */
void FighterPodGunWeapon_Register(uint32_t family)
{
	GameObjectType_size(FighterPodGunWeaponType_VA) = 0xA8u;
	GameObjectType_startup(FighterPodGunWeaponType_VA) = FighterPodGunWeapon_Startup_VA;
	GameObjectType_shutdown(FighterPodGunWeaponType_VA) = FighterPodGunWeapon_Shutdown_VA;
	GameObjectType_state_machine(FighterPodGunWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(FighterPodGunWeaponType_VA) = 0u;
	GameObjectType_collect(FighterPodGunWeaponType_VA) = 0u;
	GameObjectType_version(FighterPodGunWeaponType_VA) = 0u;
	GameObjectType_flags(FighterPodGunWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[21] = FighterPodGunWeaponType_VA;
	x86_rep_stos32(FighterPodGunWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(FighterPodGunWeaponGunSpec_VA) = FighterPodGunWeaponConstants_VA;
	GunSpec_damage(FighterPodGunWeaponGunSpec_VA) = GunConstants_damage_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_cost(FighterPodGunWeaponGunSpec_VA) = GunConstants_cost_VA(FighterPodGunWeaponConstants_VA);
	MEM32(FighterPodGunWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_range(FighterPodGunWeaponGunSpec_VA) = GunConstants_range_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_reload(FighterPodGunWeaponGunSpec_VA) = GunConstants_reload_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_shots(FighterPodGunWeaponGunSpec_VA) = GunConstants_shots_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_life(FighterPodGunWeaponGunSpec_VA) = GunConstants_life_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_speed(FighterPodGunWeaponGunSpec_VA) = GunConstants_speed_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_length(FighterPodGunWeaponGunSpec_VA) = GunConstants_length_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_shot_size(FighterPodGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_color(FighterPodGunWeaponGunSpec_VA) = GunConstants_color_VA(FighterPodGunWeaponConstants_VA);
	MEM32(FighterPodGunWeaponGunSpec_VA + 0x30u) = FighterPodGunWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(FighterPodGunWeaponGunSpec_VA) = GunConstants_shot_gap_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_shot_gap_random(FighterPodGunWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_burst_gap(FighterPodGunWeaponGunSpec_VA) = GunConstants_burst_gap_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_burst_gap_random(FighterPodGunWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_burst_shots(FighterPodGunWeaponGunSpec_VA) = GunConstants_burst_shots_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_burst_shots_random(FighterPodGunWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(FighterPodGunWeaponConstants_VA);
	x86_rep_stos32(FighterPodGunWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(FighterPodGunWeaponSpec_VA) = GunConstants_damage_VA(FighterPodGunWeaponConstants_VA);
	WeaponSpec_cost(FighterPodGunWeaponSpec_VA) = GunConstants_cost_VA(FighterPodGunWeaponConstants_VA);
	WeaponSpec_reload(FighterPodGunWeaponSpec_VA) = GunConstants_reload_VA(FighterPodGunWeaponConstants_VA);
	MEM32(FighterPodGunWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(FighterPodGunWeaponConstants_VA);
	WeaponSpec_range(FighterPodGunWeaponSpec_VA) = GunConstants_range_VA(FighterPodGunWeaponConstants_VA);
	WeaponSpec_speed(FighterPodGunWeaponSpec_VA) = GunConstants_speed_VA(FighterPodGunWeaponConstants_VA);
	WeaponSpec_alert_radius(FighterPodGunWeaponSpec_VA) = GunConstants_alert_radius_VA(FighterPodGunWeaponConstants_VA);
	FighterPodGunWeaponMaterial = 0u;
}

/* Returns ZenWarriorNoArmourPulseRifleWeaponSpec_VA as the weapon spec for this family. */
uint32_t ZenWarriorNoArmourPulseRifleWeaponSpecGet(void)
{
	return ZenWarriorNoArmourPulseRifleWeaponSpec_VA;
}

/* The ZenWarriorNoArmourPulseRifleWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t ZenWarriorNoArmourPulseRifleWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(ZenWarriorNoArmourPulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA));
	ZenWarriorNoArmourPulseRifleWeaponMaterial = eax;
	ZenWarriorNoArmourPulseRifleWeaponEffectTypes(0) = 0x29u;
	ZenWarriorNoArmourPulseRifleWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The ZenWarriorNoArmourPulseRifleWeapon type's last release (GameObjectTypeRelease): lets go of what
   its objects share. */
uint32_t ZenWarriorNoArmourPulseRifleWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenWarriorNoArmourPulseRifleWeaponMaterial);
	ZenWarriorNoArmourPulseRifleWeaponMaterial = 0u;
	vcObjectListRelease(ZenWarriorNoArmourPulseRifleWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenWarriorNoArmourPulseRifleWeapon type (Weapon 20), its sound pulserifle_m.wav:
   ZenWarriorNoArmour's: fills its GameObjectType and stores it in its family. */
void ZenWarriorNoArmourPulseRifleWeapon_Register(uint32_t family)
{
	GameObjectType_size(ZenWarriorNoArmourPulseRifleWeaponType_VA) = 0xA8u;
	GameObjectType_startup(ZenWarriorNoArmourPulseRifleWeaponType_VA) = ZenWarriorNoArmourPulseRifleWeapon_Startup_VA;
	GameObjectType_shutdown(ZenWarriorNoArmourPulseRifleWeaponType_VA) = ZenWarriorNoArmourPulseRifleWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenWarriorNoArmourPulseRifleWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(ZenWarriorNoArmourPulseRifleWeaponType_VA) = 0u;
	GameObjectType_collect(ZenWarriorNoArmourPulseRifleWeaponType_VA) = 0u;
	GameObjectType_version(ZenWarriorNoArmourPulseRifleWeaponType_VA) = 0u;
	GameObjectType_flags(ZenWarriorNoArmourPulseRifleWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[20] = ZenWarriorNoArmourPulseRifleWeaponType_VA;
	x86_rep_stos32(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = ZenWarriorNoArmourPulseRifleWeaponConstants_VA;
	GunSpec_damage(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_damage_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_cost(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_cost_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_range(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_reload(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_shots(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_life(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_speed(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_length(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_color(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA + 0x30u) = ZenWarriorNoArmourPulseRifleWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_shot_gap_random(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_burst_gap(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_burst_gap_random(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_burst_shots(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_burst_shots_random(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	x86_rep_stos32(ZenWarriorNoArmourPulseRifleWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_damage_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	WeaponSpec_cost(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_cost_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	WeaponSpec_reload(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_reload_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorNoArmourPulseRifleWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	WeaponSpec_range(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_range_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	WeaponSpec_speed(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_speed_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_alert_radius_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	ZenWarriorNoArmourPulseRifleWeaponMaterial = 0u;
}

/* Returns ZenWarriorScavengerPulseRifleWeaponSpec_VA as the weapon spec for this family. */
uint32_t ZenWarriorScavengerPulseRifleWeaponSpecGet(void)
{
	return ZenWarriorScavengerPulseRifleWeaponSpec_VA;
}

/* The ZenWarriorScavengerPulseRifleWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t ZenWarriorScavengerPulseRifleWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(ZenWarriorScavengerPulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA));
	ZenWarriorScavengerPulseRifleWeaponMaterial = eax;
	ZenWarriorScavengerPulseRifleWeaponEffectTypes(0) = 0x29u;
	ZenWarriorScavengerPulseRifleWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The ZenWarriorScavengerPulseRifleWeapon type's last release (GameObjectTypeRelease): lets go of what
   its objects share. */
uint32_t ZenWarriorScavengerPulseRifleWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenWarriorScavengerPulseRifleWeaponMaterial);
	ZenWarriorScavengerPulseRifleWeaponMaterial = 0u;
	vcObjectListRelease(ZenWarriorScavengerPulseRifleWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenWarriorScavengerPulseRifleWeapon type (Weapon 19), its sound pulserifle_m.wav:
   ZenWarriorScavenger's: fills its GameObjectType and stores it in its family. */
void ZenWarriorScavengerPulseRifleWeapon_Register(uint32_t family)
{
	GameObjectType_size(ZenWarriorScavengerPulseRifleWeaponType_VA) = 0xA8u;
	GameObjectType_startup(ZenWarriorScavengerPulseRifleWeaponType_VA) = ZenWarriorScavengerPulseRifleWeapon_Startup_VA;
	GameObjectType_shutdown(ZenWarriorScavengerPulseRifleWeaponType_VA) = ZenWarriorScavengerPulseRifleWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenWarriorScavengerPulseRifleWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(ZenWarriorScavengerPulseRifleWeaponType_VA) = 0u;
	GameObjectType_collect(ZenWarriorScavengerPulseRifleWeaponType_VA) = 0u;
	GameObjectType_version(ZenWarriorScavengerPulseRifleWeaponType_VA) = 0u;
	GameObjectType_flags(ZenWarriorScavengerPulseRifleWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[19] = ZenWarriorScavengerPulseRifleWeaponType_VA;
	x86_rep_stos32(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = ZenWarriorScavengerPulseRifleWeaponConstants_VA;
	GunSpec_damage(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_damage_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_cost(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_cost_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_range(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_reload(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_shots(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_life(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_speed(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_length(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_color(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA + 0x30u) = ZenWarriorScavengerPulseRifleWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_shot_gap_random(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_burst_gap(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_burst_gap_random(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_burst_shots(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_burst_shots_random(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	x86_rep_stos32(ZenWarriorScavengerPulseRifleWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_damage_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	WeaponSpec_cost(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_cost_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	WeaponSpec_reload(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_reload_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorScavengerPulseRifleWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	WeaponSpec_range(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_range_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	WeaponSpec_speed(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_speed_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_alert_radius_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	ZenWarriorScavengerPulseRifleWeaponMaterial = 0u;
}

/* Returns ZenWarriorHeavyChaingunWeaponSpec_VA as the weapon spec for this family. */
uint32_t ZenWarriorHeavyChaingunWeaponSpecGet(void)
{
	return ZenWarriorHeavyChaingunWeaponSpec_VA;
}

/* The ZenWarriorHeavyChaingunWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenWarriorHeavyChaingunWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(ZenWarriorHeavyChaingunWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorHeavyChaingunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorHeavyChaingunWeaponConstants_VA));
	ZenWarriorHeavyChaingunWeaponMaterial = eax;
	ZenWarriorHeavyChaingunWeaponEffectTypes(0) = 0x29u;
	ZenWarriorHeavyChaingunWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The ZenWarriorHeavyChaingunWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenWarriorHeavyChaingunWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenWarriorHeavyChaingunWeaponMaterial);
	ZenWarriorHeavyChaingunWeaponMaterial = 0u;
	vcObjectListRelease(ZenWarriorHeavyChaingunWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenWarriorHeavyChaingunWeapon type (Weapon 18), its sound firestormchaingunloop_m.wav:
   ZenWarriorHeavy's: fills its GameObjectType and stores it in its family. */
void ZenWarriorHeavyChaingunWeapon_Register(uint32_t family)
{
	GameObjectType_size(ZenWarriorHeavyChaingunWeaponType_VA) = 0xA8u;
	GameObjectType_startup(ZenWarriorHeavyChaingunWeaponType_VA) = ZenWarriorHeavyChaingunWeapon_Startup_VA;
	GameObjectType_shutdown(ZenWarriorHeavyChaingunWeaponType_VA) = ZenWarriorHeavyChaingunWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenWarriorHeavyChaingunWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(ZenWarriorHeavyChaingunWeaponType_VA) = 0u;
	GameObjectType_collect(ZenWarriorHeavyChaingunWeaponType_VA) = 0u;
	GameObjectType_version(ZenWarriorHeavyChaingunWeaponType_VA) = 0u;
	GameObjectType_flags(ZenWarriorHeavyChaingunWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[18] = ZenWarriorHeavyChaingunWeaponType_VA;
	x86_rep_stos32(ZenWarriorHeavyChaingunWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = ZenWarriorHeavyChaingunWeaponConstants_VA;
	GunSpec_damage(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_damage_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_cost(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_cost_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	MEM32(ZenWarriorHeavyChaingunWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_range(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_reload(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_shots(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_life(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_speed(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_length(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_color(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	MEM32(ZenWarriorHeavyChaingunWeaponGunSpec_VA + 0x30u) = ZenWarriorHeavyChaingunWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_shot_gap_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_shot_gap_random(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_burst_gap(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_burst_gap_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_burst_gap_random(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_burst_shots(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_burst_shots_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_burst_shots_random(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	x86_rep_stos32(ZenWarriorHeavyChaingunWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_damage_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	WeaponSpec_cost(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_cost_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	WeaponSpec_reload(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_reload_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	MEM32(ZenWarriorHeavyChaingunWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	WeaponSpec_range(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_range_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	WeaponSpec_speed(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_speed_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_alert_radius_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	ZenWarriorHeavyChaingunWeaponMaterial = 0u;
}

/* Returns ZenWarriorLitePulseRifleWeaponSpec_VA as the weapon spec for this family. */
uint32_t ZenWarriorLitePulseRifleWeaponSpecGet(void)
{
	return ZenWarriorLitePulseRifleWeaponSpec_VA;
}

/* The ZenWarriorLitePulseRifleWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenWarriorLitePulseRifleWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(ZenWarriorLitePulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorLitePulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorLitePulseRifleWeaponConstants_VA));
	ZenWarriorLitePulseRifleWeaponMaterial = eax;
	ZenWarriorLitePulseRifleWeaponEffectTypes(0) = 0x29u;
	ZenWarriorLitePulseRifleWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The ZenWarriorLitePulseRifleWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenWarriorLitePulseRifleWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenWarriorLitePulseRifleWeaponMaterial);
	ZenWarriorLitePulseRifleWeaponMaterial = 0u;
	vcObjectListRelease(ZenWarriorLitePulseRifleWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenWarriorLitePulseRifleWeapon type (Weapon 17), its sound pulserifle_m.wav:
   ZenWarriorLite's: fills its GameObjectType and stores it in its family. */
void ZenWarriorLitePulseRifleWeapon_Register(uint32_t family)
{
	GameObjectType_size(ZenWarriorLitePulseRifleWeaponType_VA) = 0xA8u;
	GameObjectType_startup(ZenWarriorLitePulseRifleWeaponType_VA) = ZenWarriorLitePulseRifleWeapon_Startup_VA;
	GameObjectType_shutdown(ZenWarriorLitePulseRifleWeaponType_VA) = ZenWarriorLitePulseRifleWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenWarriorLitePulseRifleWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(ZenWarriorLitePulseRifleWeaponType_VA) = 0u;
	GameObjectType_collect(ZenWarriorLitePulseRifleWeaponType_VA) = 0u;
	GameObjectType_version(ZenWarriorLitePulseRifleWeaponType_VA) = 0u;
	GameObjectType_flags(ZenWarriorLitePulseRifleWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[17] = ZenWarriorLitePulseRifleWeaponType_VA;
	x86_rep_stos32(ZenWarriorLitePulseRifleWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = ZenWarriorLitePulseRifleWeaponConstants_VA;
	GunSpec_damage(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_damage_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_cost(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_cost_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorLitePulseRifleWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_range(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_reload(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_shots(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_life(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_speed(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_length(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_color(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorLitePulseRifleWeaponGunSpec_VA + 0x30u) = ZenWarriorLitePulseRifleWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_shot_gap_random(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_burst_gap(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_burst_gap_random(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_burst_shots(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_burst_shots_random(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	x86_rep_stos32(ZenWarriorLitePulseRifleWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_damage_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	WeaponSpec_cost(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_cost_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	WeaponSpec_reload(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_reload_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	MEM32(ZenWarriorLitePulseRifleWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	WeaponSpec_range(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_range_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	WeaponSpec_speed(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_speed_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_alert_radius_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	ZenWarriorLitePulseRifleWeaponMaterial = 0u;
}

/* Returns PodAutoCannonWeaponSpec_VA as the weapon spec for this family. */
uint32_t PodAutoCannonWeaponSpecGet(void)
{
	return PodAutoCannonWeaponSpec_VA;
}

/* The PodAutoCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PodAutoCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(PodAutoCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(PodAutoCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(PodAutoCannonWeaponConstants_VA));
	PodAutoCannonWeaponMaterial = eax;
	PodAutoCannonWeaponEffectTypes(0) = 0x29u;
	PodAutoCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The PodAutoCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PodAutoCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(PodAutoCannonWeaponMaterial);
	PodAutoCannonWeaponMaterial = 0u;
	vcObjectListRelease(PodAutoCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the PodAutoCannonWeapon type (Weapon 16), its sound AutoCannonLoop_M.wav: the standard
   battle pods': fills its GameObjectType and stores it in its family. */
void PodAutoCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(PodAutoCannonWeaponType_VA) = 0xA8u;
	GameObjectType_startup(PodAutoCannonWeaponType_VA) = PodAutoCannonWeapon_Startup_VA;
	GameObjectType_shutdown(PodAutoCannonWeaponType_VA) = PodAutoCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodAutoCannonWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(PodAutoCannonWeaponType_VA) = 0u;
	GameObjectType_collect(PodAutoCannonWeaponType_VA) = 0u;
	GameObjectType_version(PodAutoCannonWeaponType_VA) = 0u;
	GameObjectType_flags(PodAutoCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[16] = PodAutoCannonWeaponType_VA;
	x86_rep_stos32(PodAutoCannonWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(PodAutoCannonWeaponGunSpec_VA) = PodAutoCannonWeaponConstants_VA;
	GunSpec_damage(PodAutoCannonWeaponGunSpec_VA) = GunConstants_damage_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_cost(PodAutoCannonWeaponGunSpec_VA) = GunConstants_cost_VA(PodAutoCannonWeaponConstants_VA);
	MEM32(PodAutoCannonWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_range(PodAutoCannonWeaponGunSpec_VA) = GunConstants_range_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_reload(PodAutoCannonWeaponGunSpec_VA) = GunConstants_reload_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_shots(PodAutoCannonWeaponGunSpec_VA) = GunConstants_shots_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_life(PodAutoCannonWeaponGunSpec_VA) = GunConstants_life_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_speed(PodAutoCannonWeaponGunSpec_VA) = GunConstants_speed_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_length(PodAutoCannonWeaponGunSpec_VA) = GunConstants_length_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_shot_size(PodAutoCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_color(PodAutoCannonWeaponGunSpec_VA) = GunConstants_color_VA(PodAutoCannonWeaponConstants_VA);
	MEM32(PodAutoCannonWeaponGunSpec_VA + 0x30u) = PodAutoCannonWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(PodAutoCannonWeaponGunSpec_VA) = GunConstants_shot_gap_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_shot_gap_random(PodAutoCannonWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_burst_gap(PodAutoCannonWeaponGunSpec_VA) = GunConstants_burst_gap_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_burst_gap_random(PodAutoCannonWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_burst_shots(PodAutoCannonWeaponGunSpec_VA) = GunConstants_burst_shots_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_burst_shots_random(PodAutoCannonWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(PodAutoCannonWeaponConstants_VA);
	x86_rep_stos32(PodAutoCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(PodAutoCannonWeaponSpec_VA) = GunConstants_damage_VA(PodAutoCannonWeaponConstants_VA);
	WeaponSpec_cost(PodAutoCannonWeaponSpec_VA) = GunConstants_cost_VA(PodAutoCannonWeaponConstants_VA);
	WeaponSpec_reload(PodAutoCannonWeaponSpec_VA) = GunConstants_reload_VA(PodAutoCannonWeaponConstants_VA);
	MEM32(PodAutoCannonWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(PodAutoCannonWeaponConstants_VA);
	WeaponSpec_range(PodAutoCannonWeaponSpec_VA) = GunConstants_range_VA(PodAutoCannonWeaponConstants_VA);
	WeaponSpec_speed(PodAutoCannonWeaponSpec_VA) = GunConstants_speed_VA(PodAutoCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(PodAutoCannonWeaponSpec_VA) = GunConstants_alert_radius_VA(PodAutoCannonWeaponConstants_VA);
	PodAutoCannonWeaponMaterial = 0u;
}

/* Returns PodParticleCannonWeaponSpec_VA as the weapon spec for this family. */
uint32_t PodParticleCannonWeaponSpecGet(void)
{
	return PodParticleCannonWeaponSpec_VA;
}

/* The PodParticleCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t PodParticleCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(PodParticleCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(PodParticleCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	eax = vcObjectGet(2u, GunConstants_material_VA(PodParticleCannonWeaponConstants_VA));
	PodParticleCannonWeaponMaterial = eax;
	PodParticleCannonWeaponEffectTypes(0) = 0x29u;
	PodParticleCannonWeaponEffectTypes(1) = 0x35u;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The PodParticleCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t PodParticleCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(PodParticleCannonWeaponMaterial);
	PodParticleCannonWeaponMaterial = 0u;
	vcObjectListRelease(PodParticleCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the PodParticleCannonWeapon type (Weapon 15), its sound Pod_Particle_Cannon_M.wav: every
   battle pod's: fills its GameObjectType and stores it in its family. */
void PodParticleCannonWeapon_Register(uint32_t family)
{
	GameObjectType_size(PodParticleCannonWeaponType_VA) = 0xA8u;
	GameObjectType_startup(PodParticleCannonWeaponType_VA) = PodParticleCannonWeapon_Startup_VA;
	GameObjectType_shutdown(PodParticleCannonWeaponType_VA) = PodParticleCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodParticleCannonWeaponType_VA) = DirectFireWeaponStateMachine_VA;
	GameObjectType_load(PodParticleCannonWeaponType_VA) = 0u;
	GameObjectType_collect(PodParticleCannonWeaponType_VA) = 0u;
	GameObjectType_version(PodParticleCannonWeaponType_VA) = 0u;
	GameObjectType_flags(PodParticleCannonWeaponType_VA) = 0u;
	GameObjectFamily_types(family)[15] = PodParticleCannonWeaponType_VA;
	x86_rep_stos32(PodParticleCannonWeaponGunSpec_VA, 0u, 0x13u);
	GunSpec_aim_angle(PodParticleCannonWeaponGunSpec_VA) = PodParticleCannonWeaponConstants_VA;
	GunSpec_damage(PodParticleCannonWeaponGunSpec_VA) = GunConstants_damage_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_cost(PodParticleCannonWeaponGunSpec_VA) = GunConstants_cost_VA(PodParticleCannonWeaponConstants_VA);
	MEM32(PodParticleCannonWeaponGunSpec_VA + 0xCu) = GunConstants_unused_second_word_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_range(PodParticleCannonWeaponGunSpec_VA) = GunConstants_range_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_reload(PodParticleCannonWeaponGunSpec_VA) = GunConstants_reload_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_shots(PodParticleCannonWeaponGunSpec_VA) = GunConstants_shots_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_life(PodParticleCannonWeaponGunSpec_VA) = GunConstants_life_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_speed(PodParticleCannonWeaponGunSpec_VA) = GunConstants_speed_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_length(PodParticleCannonWeaponGunSpec_VA) = GunConstants_length_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_shot_size(PodParticleCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_color(PodParticleCannonWeaponGunSpec_VA) = GunConstants_color_VA(PodParticleCannonWeaponConstants_VA);
	MEM32(PodParticleCannonWeaponGunSpec_VA + 0x30u) = PodParticleCannonWeaponConstants_VA + 0xBCu;
	GunSpec_shot_gap(PodParticleCannonWeaponGunSpec_VA) = GunConstants_shot_gap_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_shot_gap_random(PodParticleCannonWeaponGunSpec_VA) = GunConstants_shot_gap_random_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_burst_gap(PodParticleCannonWeaponGunSpec_VA) = GunConstants_burst_gap_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_burst_gap_random(PodParticleCannonWeaponGunSpec_VA) = GunConstants_burst_gap_random_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_burst_shots(PodParticleCannonWeaponGunSpec_VA) = GunConstants_burst_shots_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_burst_shots_random(PodParticleCannonWeaponGunSpec_VA) = GunConstants_burst_shots_random_VA(PodParticleCannonWeaponConstants_VA);
	x86_rep_stos32(PodParticleCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_damage(PodParticleCannonWeaponSpec_VA) = GunConstants_damage_VA(PodParticleCannonWeaponConstants_VA);
	WeaponSpec_cost(PodParticleCannonWeaponSpec_VA) = GunConstants_cost_VA(PodParticleCannonWeaponConstants_VA);
	WeaponSpec_reload(PodParticleCannonWeaponSpec_VA) = GunConstants_reload_VA(PodParticleCannonWeaponConstants_VA);
	MEM32(PodParticleCannonWeaponSpec_VA + 0x4u) = GunConstants_unused_second_word_VA(PodParticleCannonWeaponConstants_VA);
	WeaponSpec_range(PodParticleCannonWeaponSpec_VA) = GunConstants_range_VA(PodParticleCannonWeaponConstants_VA);
	WeaponSpec_speed(PodParticleCannonWeaponSpec_VA) = GunConstants_speed_VA(PodParticleCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(PodParticleCannonWeaponSpec_VA) = GunConstants_alert_radius_VA(PodParticleCannonWeaponConstants_VA);
	PodParticleCannonWeaponMaterial = 0u;
}

/* Returns PodOfficerSledMissileLauncherWeaponSpec_VA as the weapon spec for this family. */
uint32_t PodOfficerSledMissileLauncherWeaponSpecGet(void)
{
	return PodOfficerSledMissileLauncherWeaponSpec_VA;
}

/* The PodOfficerSledMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t PodOfficerSledMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x4Du);
}

/* The PodOfficerSledMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what
   its objects share. */
uint32_t PodOfficerSledMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x4Du, &eax, &ignored);
	return eax;
}

/* Registers the PodOfficerSledMissileLauncherWeapon type (Weapon 14), it fires PodOfficerSledMissile:
   PodOfficerSled's: fills its GameObjectType and stores it in its family. */
void PodOfficerSledMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(PodOfficerSledMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(PodOfficerSledMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(PodOfficerSledMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(PodOfficerSledMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(PodOfficerSledMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(PodOfficerSledMissileLauncherWeaponType_VA) = PodOfficerSledMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(PodOfficerSledMissileLauncherWeaponType_VA) = PodOfficerSledMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(PodOfficerSledMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[14] = PodOfficerSledMissileLauncherWeaponType_VA;
	x86_rep_stos32(PodOfficerSledMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(PodOfficerSledMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(PodOfficerSledMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(PodOfficerSledMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(PodOfficerSledMissileLauncherWeaponConstants_VA);
	MEM32(PodOfficerSledMissileLauncherWeaponSpec_VA + 0x4u) = PodOfficerSledMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(PodOfficerSledMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(PodOfficerSledMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(PodOfficerSledMissileLauncherWeaponSpec_VA) = PodOfficerSledMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(PodOfficerSledMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(PodOfficerSledMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the FPA missile launcher weapon spec. */
uint32_t FPAMissileLauncherWeaponSpecGet(void)
{
	return FPAMissileLauncherWeaponSpec_VA;
}

/* The FPAMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x4Cu);
}

/* The FPAMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FPAMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x4Cu, &eax, &ignored);
	return eax;
}

/* Registers the FPAMissileLauncherWeapon type (Weapon 11), it fires FPAMissile: the female power
   armours': fills its GameObjectType and stores it in its family. */
void FPAMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(FPAMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(FPAMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(FPAMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(FPAMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(FPAMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(FPAMissileLauncherWeaponType_VA) = FPAMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(FPAMissileLauncherWeaponType_VA) = FPAMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(FPAMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[11] = FPAMissileLauncherWeaponType_VA;
	x86_rep_stos32(FPAMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(FPAMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(FPAMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(FPAMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(FPAMissileLauncherWeaponConstants_VA);
	MEM32(FPAMissileLauncherWeaponSpec_VA + 0x4u) = FPAMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(FPAMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(FPAMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(FPAMissileLauncherWeaponSpec_VA) = FPAMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(FPAMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(FPAMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the player RDF heavy missile launcher weapon spec. */
uint32_t PlayerRDFHeavyMissileLauncherWeaponSpecGet(void)
{
	return PlayerRDFHeavyMissileLauncherWeaponSpec_VA;
}

/* The PlayerRDFHeavyMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t PlayerRDFHeavyMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x49u);
}

/* The PlayerRDFHeavyMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what
   its objects share. */
uint32_t PlayerRDFHeavyMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x49u, &eax, &ignored);
	return eax;
}

/* Registers the PlayerRDFHeavyMissileLauncherWeapon type (Weapon 10), it fires PlayerRDFHeavyMissile: a
   player's veritech's, and its super veritech pack's: fills its GameObjectType and stores it in its
   family. */
void PlayerRDFHeavyMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(PlayerRDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(PlayerRDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(PlayerRDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(PlayerRDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(PlayerRDFHeavyMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(PlayerRDFHeavyMissileLauncherWeaponType_VA) = PlayerRDFHeavyMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(PlayerRDFHeavyMissileLauncherWeaponType_VA) = PlayerRDFHeavyMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(PlayerRDFHeavyMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[10] = PlayerRDFHeavyMissileLauncherWeaponType_VA;
	x86_rep_stos32(PlayerRDFHeavyMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(PlayerRDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(PlayerRDFHeavyMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(PlayerRDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(PlayerRDFHeavyMissileLauncherWeaponConstants_VA);
	MEM32(PlayerRDFHeavyMissileLauncherWeaponSpec_VA + 0x4u) = PlayerRDFHeavyMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(PlayerRDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(PlayerRDFHeavyMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(PlayerRDFHeavyMissileLauncherWeaponSpec_VA) = PlayerRDFHeavyMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(PlayerRDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(PlayerRDFHeavyMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the player RDF light missile launcher weapon spec. */
uint32_t PlayerRDFLightMissileLauncherWeaponSpecGet(void)
{
	return PlayerRDFLightMissileLauncherWeaponSpec_VA;
}

/* The PlayerRDFLightMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects
   share. */
uint32_t PlayerRDFLightMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x48u);
}

/* The PlayerRDFLightMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what
   its objects share. */
uint32_t PlayerRDFLightMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x48u, &eax, &ignored);
	return eax;
}

/* Registers the PlayerRDFLightMissileLauncherWeapon type (Weapon 9), it fires PlayerRDFLightMissile: a
   player's veritech's, and its packs': fills its GameObjectType and stores it in its family. */
void PlayerRDFLightMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(PlayerRDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(PlayerRDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(PlayerRDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(PlayerRDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(PlayerRDFLightMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(PlayerRDFLightMissileLauncherWeaponType_VA) = PlayerRDFLightMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(PlayerRDFLightMissileLauncherWeaponType_VA) = PlayerRDFLightMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(PlayerRDFLightMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[9] = PlayerRDFLightMissileLauncherWeaponType_VA;
	x86_rep_stos32(PlayerRDFLightMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(PlayerRDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(PlayerRDFLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(PlayerRDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(PlayerRDFLightMissileLauncherWeaponConstants_VA);
	MEM32(PlayerRDFLightMissileLauncherWeaponSpec_VA + 0x4u) = PlayerRDFLightMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(PlayerRDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(PlayerRDFLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(PlayerRDFLightMissileLauncherWeaponSpec_VA) = PlayerRDFLightMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(PlayerRDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(PlayerRDFLightMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the Zen heavy missile launcher weapon spec. */
uint32_t ZenHeavyMissileLauncherWeaponSpecGet(void)
{
	return ZenHeavyMissileLauncherWeaponSpec_VA;
}

/* The ZenHeavyMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenHeavyMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x4Bu);
}

/* The ZenHeavyMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenHeavyMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x4Bu, &eax, &ignored);
	return eax;
}

/* Registers the ZenHeavyMissileLauncherWeapon type (Weapon 8), it fires ZenHeavyMissile: the heavy
   artillery pods', the heavy missile turret's, the recon ship's, the fighter pod's: fills its
   GameObjectType and stores it in its family. */
void ZenHeavyMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(ZenHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(ZenHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(ZenHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(ZenHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(ZenHeavyMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(ZenHeavyMissileLauncherWeaponType_VA) = ZenHeavyMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(ZenHeavyMissileLauncherWeaponType_VA) = ZenHeavyMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenHeavyMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[8] = ZenHeavyMissileLauncherWeaponType_VA;
	x86_rep_stos32(ZenHeavyMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(ZenHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(ZenHeavyMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(ZenHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(ZenHeavyMissileLauncherWeaponConstants_VA);
	MEM32(ZenHeavyMissileLauncherWeaponSpec_VA + 0x4u) = ZenHeavyMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(ZenHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(ZenHeavyMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(ZenHeavyMissileLauncherWeaponSpec_VA) = ZenHeavyMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(ZenHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(ZenHeavyMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the Zen light missile launcher weapon spec. */
uint32_t ZenLightMissileLauncherWeaponSpecGet(void)
{
	return ZenLightMissileLauncherWeaponSpec_VA;
}

/* The ZenLightMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenLightMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x4Au);
}

/* The ZenLightMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenLightMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x4Au, &eax, &ignored);
	return eax;
}

/* Registers the ZenLightMissileLauncherWeapon type (Weapon 7), it fires ZenLightMissile: the light
   artillery pods' and the light missile turrets': fills its GameObjectType and stores it in its family. */
void ZenLightMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(ZenLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(ZenLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(ZenLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(ZenLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(ZenLightMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(ZenLightMissileLauncherWeaponType_VA) = ZenLightMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(ZenLightMissileLauncherWeaponType_VA) = ZenLightMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenLightMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[7] = ZenLightMissileLauncherWeaponType_VA;
	x86_rep_stos32(ZenLightMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(ZenLightMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(ZenLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(ZenLightMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(ZenLightMissileLauncherWeaponConstants_VA);
	MEM32(ZenLightMissileLauncherWeaponSpec_VA + 0x4u) = ZenLightMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(ZenLightMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(ZenLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(ZenLightMissileLauncherWeaponSpec_VA) = ZenLightMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(ZenLightMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(ZenLightMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the RDF heavy missile launcher weapon spec. */
uint32_t RDFHeavyMissileLauncherWeaponSpecGet(void)
{
	return RDFHeavyMissileLauncherWeaponSpec_VA;
}

/* The RDFHeavyMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RDFHeavyMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x47u);
}

/* The RDFHeavyMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t RDFHeavyMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x47u, &eax, &ignored);
	return eax;
}

/* Registers the RDFHeavyMissileLauncherWeapon type (Weapon 6), it fires RDFHeavyMissile: a veritech's no
   player controls, and its super veritech pack's: fills its GameObjectType and stores it in its family. */
void RDFHeavyMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(RDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(RDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(RDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(RDFHeavyMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(RDFHeavyMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(RDFHeavyMissileLauncherWeaponType_VA) = RDFHeavyMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(RDFHeavyMissileLauncherWeaponType_VA) = RDFHeavyMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(RDFHeavyMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[6] = RDFHeavyMissileLauncherWeaponType_VA;
	x86_rep_stos32(RDFHeavyMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(RDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(RDFHeavyMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(RDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(RDFHeavyMissileLauncherWeaponConstants_VA);
	MEM32(RDFHeavyMissileLauncherWeaponSpec_VA + 0x4u) = RDFHeavyMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(RDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(RDFHeavyMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(RDFHeavyMissileLauncherWeaponSpec_VA) = RDFHeavyMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(RDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(RDFHeavyMissileLauncherWeaponConstants_VA);
}

/* Returns the address of the RDF light missile launcher weapon spec. */
uint32_t RDFLightMissileLauncherWeaponSpecGet(void)
{
	return RDFLightMissileLauncherWeaponSpec_VA;
}

/* The RDFLightMissileLauncherWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t RDFLightMissileLauncherWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x46u);
}

/* The RDFLightMissileLauncherWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t RDFLightMissileLauncherWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x46u, &eax, &ignored);
	return eax;
}

/* Registers the RDFLightMissileLauncherWeapon type (Weapon 5), it fires RDFLightMissile: a veritech's no
   player controls, and its packs': fills its GameObjectType and stores it in its family. */
void RDFLightMissileLauncherWeapon_Register(uint32_t family)
{
	GameObjectType_load(RDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_collect(RDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_version(RDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_flags(RDFLightMissileLauncherWeaponType_VA) = 0u;
	GameObjectType_size(RDFLightMissileLauncherWeaponType_VA) = 0x2DCu;
	GameObjectType_startup(RDFLightMissileLauncherWeaponType_VA) = RDFLightMissileLauncherWeapon_Startup_VA;
	GameObjectType_shutdown(RDFLightMissileLauncherWeaponType_VA) = RDFLightMissileLauncherWeapon_Shutdown_VA;
	GameObjectType_state_machine(RDFLightMissileLauncherWeaponType_VA) = MissileLauncherWeaponStateMachine_VA;
	GameObjectFamily_types(family)[5] = RDFLightMissileLauncherWeaponType_VA;
	x86_rep_stos32(RDFLightMissileLauncherWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_cost_VA(RDFLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_reload(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_reload_VA(RDFLightMissileLauncherWeaponConstants_VA);
	MEM32(RDFLightMissileLauncherWeaponSpec_VA + 0x4u) = RDFLightMissileLauncherWeaponConstants_VA + 0x8u;
	WeaponSpec_range(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(RDFLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(RDFLightMissileLauncherWeaponSpec_VA) = RDFLightMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(RDFLightMissileLauncherWeaponConstants_VA);
}

/* Rounds FLOAT_AT(MEM32(esi)) times ebx+0x4C into a fire interval, and when WeaponFireCheck accepts the
   shot, subtracts the interval from esi+0x14, builds a transform through SceneObjectGetAttachedTransform
   and MatrixGetHeadingPitchRoll, creates the flare GameObject with GameObjectCreate and sets ebx+0x50. */
void FlareWeaponFire(uint32_t shot, uint32_t weapon, uint32_t time)
{
	uint32_t ammo = 0, eax = 0, ebp = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, node = 0, owner = 0;
	uint32_t stack = 0, stack_9C = 0;
	double f0 = 0;

	ebp = time;
	f0 = x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(weapon))) * (double)WeaponShot_cost_scale(shot));
	WeaponShot_fired(shot) = 0u;
	g_esp = g_esp - 0x8Cu;
	stack = float_to_bits((float)f0);
	eax = WeaponFireCheck(weapon, ebp, MEM32(Weapon_ammo(weapon)), stack);
	if (eax != 0u)
	{
		ammo = Weapon_ammo(weapon);
		MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - x87_float(stack));
		stack_9C = g_esp;
		model = Weapon_model(weapon);
		x86_rep_stos32(g_esp + 0xCu, 0u, 0x17u);
		node = Weapon_node(weapon);
		Weapon_last_shot(weapon) = ebp;
		SceneObjectGetAttachedTransform(model, node, g_esp + 0x68u, stack_9C, &ignored, &ignored_2);
		MatrixGetHeadingPitchRoll(g_esp + 0x68u, g_esp + 0x18u, g_esp + 0x1Cu, g_esp + 0x20u);
		ecx = MEM32(g_esp);
		eax = MEM32(g_esp + 8u);
		MEM32(g_esp + 0x10u) = MEM32(g_esp + 4u);
		MEM32(g_esp + 0x28u) = WeaponShot_velocity_BITS(shot)[1];
		MEM32(g_esp + 0xCu) = ecx;
		ecx = WeaponShot_velocity_BITS(shot)[0];
		MEM32(g_esp + 0x14u) = eax;
		eax = WeaponShot_velocity_BITS(shot)[2];
		MEM32(g_esp + 0x24u) = ecx;
		owner = Weapon_owner(weapon);
		MEM32(g_esp + 0x2Cu) = eax;
		MEM32(g_esp + 0x40u) = 0u;
		MEM32(g_esp + 0x48u) = owner;
		GameObjectCreate(2u, 0x45u, g_esp + 0xCu, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		Weapon_last_shot(weapon) = ebp;
		WeaponShot_fired(shot) = 1u;
	}
	g_esp = g_esp + 0x8Cu;
}

/* The FlareWeapon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FlareWeapon_StateMachine(uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, game_object_message = 0, id = 0, weapon = 0;

	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		Weapon_weapon_spec(object) = FlareWeaponSpec_VA;
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x3E8u)
			return 0u;
		FlareWeaponFire(data, object, time);
		return 1u;
	}
	eax = data;
	weapon = object;
	Weapon_owner(weapon) = MEM32(eax);
	Weapon_model(weapon) = MEM32(eax + 4u);
	Weapon_node(weapon) = MEM32(eax + 8u);
	Weapon_shell_node(weapon) = MEM32(eax + 0xCu);
	Weapon_ammo(weapon) = MEM32(eax + 0x10u);
	return 1u;
}

/* The FlareWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FlareWeapon_Startup(void)
{
	return GameObjectTypeUse(2u, 0x45u);
}

/* The FlareWeapon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t FlareWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0;

	GameObjectTypeRelease(2u, 0x45u, &eax, &ignored);
	return eax;
}

/* Registers the FlareWeapon type (Weapon 4), it creates the Flare entities; the VF-1s': fills its
   GameObjectType and stores it in its family. */
void FlareWeapon_Register(uint32_t family)
{
	GameObjectType_load(FlareWeaponType_VA) = 0u;
	GameObjectType_collect(FlareWeaponType_VA) = 0u;
	GameObjectType_version(FlareWeaponType_VA) = 0u;
	GameObjectType_flags(FlareWeaponType_VA) = 0u;
	GameObjectType_size(FlareWeaponType_VA) = 0x1Cu;
	GameObjectType_startup(FlareWeaponType_VA) = FlareWeapon_Startup_VA;
	GameObjectType_shutdown(FlareWeaponType_VA) = FlareWeapon_Shutdown_VA;
	GameObjectType_state_machine(FlareWeaponType_VA) = FlareWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[4] = FlareWeaponType_VA;
	x86_rep_stos32(FlareWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(FlareWeaponSpec_VA) = LauncherConstants_cost_VA(FlareWeaponConstants_VA);
	WeaponSpec_reload(FlareWeaponSpec_VA) = LauncherConstants_reload_VA(FlareWeaponConstants_VA);
	MEM32(FlareWeaponSpec_VA + 0x4u) = FlareWeaponConstants_VA + 0x8u;
	WeaponSpec_range(FlareWeaponSpec_VA) = LauncherConstants_range_VA(FlareWeaponConstants_VA);
	WeaponSpec_damage(FlareWeaponSpec_VA) = FlareWeaponConstants_VA;
	WeaponSpec_alert_radius(FlareWeaponSpec_VA) = LauncherConstants_alert_radius_VA(FlareWeaponConstants_VA);
}

/* Returns the address of the ARMD turret cannon weapon spec. */
uint32_t ARMDTurretCannonWeaponSpecGet(void)
{
	return ARMDTurretCannonWeaponSpec_VA;
}

/* The ARMDTurretCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ARMDTurretCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGet(2u, TurretCannonConstants_material_VA(ARMDTurretCannonWeaponConstants_VA));
	ARMDTurretCannonWeaponMaterial = eax;
	ARMDTurretCannonWeaponEffectTypes(0) = 0x30u;
	ARMDTurretCannonWeaponEffectTypes(1) = 0x35u;
	vcObjectListCreate(ARMDTurretCannonWeaponSounds_VA, 8u, TurretCannonConstants_sound_VA(ARMDTurretCannonWeaponConstants_VA), 0x44160000u, 0x453B8000u);
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x30u);
}

/* The ARMDTurretCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ARMDTurretCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ARMDTurretCannonWeaponMaterial);
	ARMDTurretCannonWeaponMaterial = 0u;
	vcObjectListRelease(ARMDTurretCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x30u, &eax, &ignored_3);
	return eax;
}

/* Registers the ARMDTurretCannonWeapon type (Weapon 45), its sound turret_cannon1.wav: ARMDTurret's:
   fills its GameObjectType and stores it in its family. */
void ARMDTurretCannonWeapon_Register(uint32_t family)
{
	GameObjectType_load(ARMDTurretCannonWeaponType_VA) = 0u;
	GameObjectType_collect(ARMDTurretCannonWeaponType_VA) = 0u;
	GameObjectType_version(ARMDTurretCannonWeaponType_VA) = 0u;
	GameObjectType_flags(ARMDTurretCannonWeaponType_VA) = 0u;
	GameObjectType_size(ARMDTurretCannonWeaponType_VA) = 0x3Cu;
	GameObjectType_startup(ARMDTurretCannonWeaponType_VA) = ARMDTurretCannonWeapon_Startup_VA;
	GameObjectType_shutdown(ARMDTurretCannonWeaponType_VA) = ARMDTurretCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(ARMDTurretCannonWeaponType_VA) = TurretCannonWeaponStateMachine_VA;
	GameObjectFamily_types(family)[45] = ARMDTurretCannonWeaponType_VA;
	x86_rep_stos32(ARMDTurretCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_cost_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_reload(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_reload_VA(ARMDTurretCannonWeaponConstants_VA);
	MEM32(ARMDTurretCannonWeaponSpec_VA + 0x4u) = TurretCannonConstants_unused_second_word_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_range(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_damage(ARMDTurretCannonWeaponSpec_VA) = ARMDTurretCannonWeaponConstants_VA;
	WeaponSpec_speed(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ARMDTurretCannonWeaponConstants_VA);
	x86_rep_stos32(ARMDTurretCannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_damage(ARMDTurretCannonWeaponTurretCannonSpec_VA) = ARMDTurretCannonWeaponConstants_VA;
	TurretCannonSpec_cost(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ARMDTurretCannonWeaponConstants_VA);
	MEM32(ARMDTurretCannonWeaponTurretCannonSpec_VA + 0xCu) = TurretCannonConstants_unused_second_word_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_range(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_range_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_reload(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_reload_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_owner_reload(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_owner_reload_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_shots(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shots_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_life(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_life_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_speed(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_speed_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_length(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_length_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_shot_size(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shot_size_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_color(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_color_VA(ARMDTurretCannonWeaponConstants_VA);
}

/* Returns the address of the Zen recon ship cannon weapon spec. */
uint32_t ZenReconShipCannonWeaponSpecGet(void)
{
	return ZenReconShipCannonWeaponSpec_VA;
}

/* The ZenReconShipCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenReconShipCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGet(2u, TurretCannonConstants_material_VA(ZenReconShipCannonWeaponConstants_VA));
	ZenReconShipCannonWeaponMaterial = eax;
	ZenReconShipCannonWeaponEffectTypes(0) = 0x31u;
	ZenReconShipCannonWeaponEffectTypes(1) = 0x35u;
	vcObjectListCreate(ZenReconShipCannonWeaponSounds_VA, 8u, TurretCannonConstants_sound_VA(ZenReconShipCannonWeaponConstants_VA), 0x44160000u, 0x453B8000u);
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x31u);
}

/* The ZenReconShipCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t ZenReconShipCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenReconShipCannonWeaponMaterial);
	ZenReconShipCannonWeaponMaterial = 0u;
	vcObjectListRelease(ZenReconShipCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x31u, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenReconShipCannonWeapon type (Weapon 38), its sound turret_cannon1.wav: ZenReconShip's:
   fills its GameObjectType and stores it in its family. */
void ZenReconShipCannonWeapon_Register(uint32_t family)
{
	GameObjectType_load(ZenReconShipCannonWeaponType_VA) = 0u;
	GameObjectType_collect(ZenReconShipCannonWeaponType_VA) = 0u;
	GameObjectType_version(ZenReconShipCannonWeaponType_VA) = 0u;
	GameObjectType_flags(ZenReconShipCannonWeaponType_VA) = 0u;
	GameObjectType_size(ZenReconShipCannonWeaponType_VA) = 0x3Cu;
	GameObjectType_startup(ZenReconShipCannonWeaponType_VA) = ZenReconShipCannonWeapon_Startup_VA;
	GameObjectType_shutdown(ZenReconShipCannonWeaponType_VA) = ZenReconShipCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenReconShipCannonWeaponType_VA) = TurretCannonWeaponStateMachine_VA;
	GameObjectFamily_types(family)[38] = ZenReconShipCannonWeaponType_VA;
	x86_rep_stos32(ZenReconShipCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_cost_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_reload(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_reload_VA(ZenReconShipCannonWeaponConstants_VA);
	MEM32(ZenReconShipCannonWeaponSpec_VA + 0x4u) = TurretCannonConstants_unused_second_word_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_range(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_damage(ZenReconShipCannonWeaponSpec_VA) = ZenReconShipCannonWeaponConstants_VA;
	WeaponSpec_speed(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ZenReconShipCannonWeaponConstants_VA);
	x86_rep_stos32(ZenReconShipCannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_damage(ZenReconShipCannonWeaponTurretCannonSpec_VA) = ZenReconShipCannonWeaponConstants_VA;
	TurretCannonSpec_cost(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ZenReconShipCannonWeaponConstants_VA);
	MEM32(ZenReconShipCannonWeaponTurretCannonSpec_VA + 0xCu) = TurretCannonConstants_unused_second_word_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_range(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_range_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_reload(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_reload_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_owner_reload(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_owner_reload_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_shots(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shots_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_life(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_life_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_speed(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_speed_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_length(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_length_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_shot_size(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shot_size_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_color(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_color_VA(ZenReconShipCannonWeaponConstants_VA);
}

/* Returns the address of the Zen cruiser turret 1 cannon weapon spec. */
uint32_t ZenCruiserTurret1CannonWeaponSpecGet(void)
{
	return ZenCruiserTurret1CannonWeaponSpec_VA;
}

/* The ZenCruiserTurret1CannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCruiserTurret1CannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGet(2u, TurretCannonConstants_material_VA(ZenCruiserTurret1CannonWeaponConstants_VA));
	ZenCruiserTurret1CannonWeaponMaterial = eax;
	ZenCruiserTurret1CannonWeaponEffectTypes(0) = 0x33u;
	ZenCruiserTurret1CannonWeaponEffectTypes(1) = 0x35u;
	vcObjectListCreate(ZenCruiserTurret1CannonWeaponSounds_VA, 8u, TurretCannonConstants_sound_VA(ZenCruiserTurret1CannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x33u);
}

/* The ZenCruiserTurret1CannonWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenCruiserTurret1CannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenCruiserTurret1CannonWeaponMaterial);
	ZenCruiserTurret1CannonWeaponMaterial = 0u;
	vcObjectListRelease(ZenCruiserTurret1CannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x33u, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenCruiserTurret1CannonWeapon type (Weapon 37), its sound turret_cannon1.wav:
   ZenCruiserTurret1's: fills its GameObjectType and stores it in its family. */
void ZenCruiserTurret1CannonWeapon_Register(uint32_t family)
{
	GameObjectType_load(ZenCruiserTurret1CannonWeaponType_VA) = 0u;
	GameObjectType_collect(ZenCruiserTurret1CannonWeaponType_VA) = 0u;
	GameObjectType_version(ZenCruiserTurret1CannonWeaponType_VA) = 0u;
	GameObjectType_flags(ZenCruiserTurret1CannonWeaponType_VA) = 0u;
	GameObjectType_size(ZenCruiserTurret1CannonWeaponType_VA) = 0x3Cu;
	GameObjectType_startup(ZenCruiserTurret1CannonWeaponType_VA) = ZenCruiserTurret1CannonWeapon_Startup_VA;
	GameObjectType_shutdown(ZenCruiserTurret1CannonWeaponType_VA) = ZenCruiserTurret1CannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenCruiserTurret1CannonWeaponType_VA) = TurretCannonWeaponStateMachine_VA;
	GameObjectFamily_types(family)[37] = ZenCruiserTurret1CannonWeaponType_VA;
	x86_rep_stos32(ZenCruiserTurret1CannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_cost_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_reload(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_reload_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	MEM32(ZenCruiserTurret1CannonWeaponSpec_VA + 0x4u) = TurretCannonConstants_unused_second_word_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_range(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_damage(ZenCruiserTurret1CannonWeaponSpec_VA) = ZenCruiserTurret1CannonWeaponConstants_VA;
	WeaponSpec_speed(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	x86_rep_stos32(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_damage(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = ZenCruiserTurret1CannonWeaponConstants_VA;
	TurretCannonSpec_cost(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	MEM32(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA + 0xCu) = TurretCannonConstants_unused_second_word_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_range(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_range_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_reload(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_reload_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_owner_reload(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_owner_reload_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_shots(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shots_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_life(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_life_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_speed(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_speed_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_length(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_length_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_shot_size(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shot_size_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_color(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_color_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
}

/* Returns the address of the Zen cruiser turret cannon weapon spec. */
uint32_t ZenCruiserTurretCannonWeaponSpecGet(void)
{
	return ZenCruiserTurretCannonWeaponSpec_VA;
}

/* The ZenCruiserTurretCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t ZenCruiserTurretCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	eax = vcObjectGet(2u, TurretCannonConstants_material_VA(ZenCruiserTurretCannonWeaponConstants_VA));
	ZenCruiserTurretCannonWeaponMaterial = eax;
	ZenCruiserTurretCannonWeaponEffectTypes(0) = 0x2Au;
	ZenCruiserTurretCannonWeaponEffectTypes(1) = 0x35u;
	vcObjectListCreate(ZenCruiserTurretCannonWeaponSounds_VA, 8u, TurretCannonConstants_sound_VA(ZenCruiserTurretCannonWeaponConstants_VA), 0x44160000u, 0x453B8000u);
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Au);
}

/* The ZenCruiserTurretCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t ZenCruiserTurretCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(ZenCruiserTurretCannonWeaponMaterial);
	ZenCruiserTurretCannonWeaponMaterial = 0u;
	vcObjectListRelease(ZenCruiserTurretCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Au, &eax, &ignored_3);
	return eax;
}

/* Registers the ZenCruiserTurretCannonWeapon type (Weapon 36), its sound turret_cannon1.wav:
   ZenCruiserTurret's: fills its GameObjectType and stores it in its family. */
void ZenCruiserTurretCannonWeapon_Register(uint32_t family)
{
	GameObjectType_load(ZenCruiserTurretCannonWeaponType_VA) = 0u;
	GameObjectType_collect(ZenCruiserTurretCannonWeaponType_VA) = 0u;
	GameObjectType_version(ZenCruiserTurretCannonWeaponType_VA) = 0u;
	GameObjectType_flags(ZenCruiserTurretCannonWeaponType_VA) = 0u;
	GameObjectType_size(ZenCruiserTurretCannonWeaponType_VA) = 0x3Cu;
	GameObjectType_startup(ZenCruiserTurretCannonWeaponType_VA) = ZenCruiserTurretCannonWeapon_Startup_VA;
	GameObjectType_shutdown(ZenCruiserTurretCannonWeaponType_VA) = ZenCruiserTurretCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(ZenCruiserTurretCannonWeaponType_VA) = TurretCannonWeaponStateMachine_VA;
	GameObjectFamily_types(family)[36] = ZenCruiserTurretCannonWeaponType_VA;
	x86_rep_stos32(ZenCruiserTurretCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_cost_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_reload(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_reload_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	MEM32(ZenCruiserTurretCannonWeaponSpec_VA + 0x4u) = TurretCannonConstants_unused_second_word_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_range(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_damage(ZenCruiserTurretCannonWeaponSpec_VA) = ZenCruiserTurretCannonWeaponConstants_VA;
	WeaponSpec_speed(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	x86_rep_stos32(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_damage(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = ZenCruiserTurretCannonWeaponConstants_VA;
	TurretCannonSpec_cost(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	MEM32(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA + 0xCu) = TurretCannonConstants_unused_second_word_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_range(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_range_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_reload(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_reload_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_owner_reload(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_owner_reload_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_shots(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shots_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_life(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_life_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_speed(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_speed_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_length(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_length_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_shot_size(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_shot_size_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_color(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_color_VA(ZenCruiserTurretCannonWeaponConstants_VA);
}

/* Returns the address of FPAPairedAutoCannonWeaponSpec, the constants of the FPA paired auto cannon,
   which GunPodWeaponCreate (shared by the six gun-pod weapon types) stores on the weapon it makes. */
uint32_t FPAPairedAutoCannonWeaponSpecGet(void)
{
	return FPAPairedAutoCannonWeaponSpec_VA;
}

/* The FPAPairedAutoCannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAPairedAutoCannonWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(FPAPairedAutoCannonWeaponSounds_VA, 8u, GunPodConstants_sound_VA(FPAPairedAutoCannonWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	eax = vcObjectGet(2u, GunPodConstants_material_VA(FPAPairedAutoCannonWeaponConstants_VA));
	FPAPairedAutoCannonWeaponMaterial = eax;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x29u);
}

/* The FPAPairedAutoCannonWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t FPAPairedAutoCannonWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(FPAPairedAutoCannonWeaponMaterial);
	FPAPairedAutoCannonWeaponMaterial = 0u;
	vcObjectListRelease(FPAPairedAutoCannonWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x29u, &eax, &ignored_3);
	return eax;
}

/* Registers the FPAPairedAutoCannonWeapon type (Weapon 24), its sound autocannonloop_m.wav: two of it on
   a female power armour whose start flags are 0xC000 (FemalePowerArmorInit): fills its GameObjectType
   and stores it in its family. */
void FPAPairedAutoCannonWeapon_Register(uint32_t family)
{
	GameObjectType_load(FPAPairedAutoCannonWeaponType_VA) = 0u;
	GameObjectType_collect(FPAPairedAutoCannonWeaponType_VA) = 0u;
	GameObjectType_version(FPAPairedAutoCannonWeaponType_VA) = 0u;
	GameObjectType_flags(FPAPairedAutoCannonWeaponType_VA) = 0u;
	GameObjectType_size(FPAPairedAutoCannonWeaponType_VA) = 0x30u;
	GameObjectType_startup(FPAPairedAutoCannonWeaponType_VA) = FPAPairedAutoCannonWeapon_Startup_VA;
	GameObjectType_shutdown(FPAPairedAutoCannonWeaponType_VA) = FPAPairedAutoCannonWeapon_Shutdown_VA;
	GameObjectType_state_machine(FPAPairedAutoCannonWeaponType_VA) = GunPodWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[24] = FPAPairedAutoCannonWeaponType_VA;
	x86_rep_stos32(FPAPairedAutoCannonWeaponGunPodSpec_VA, 0u, 0xCu);
	GunPodSpec_aim_angle(FPAPairedAutoCannonWeaponGunPodSpec_VA) = FPAPairedAutoCannonWeaponConstants_VA;
	GunPodSpec_damage(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_damage_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_damage_scale(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_damage_scale_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_cost(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_cost_VA(FPAPairedAutoCannonWeaponConstants_VA);
	MEM32(FPAPairedAutoCannonWeaponGunPodSpec_VA + 0x10u) = GunPodConstants_unused_second_word_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_range(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_range_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_reload(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_reload_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_shots(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_shots_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_life(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_life_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_speed(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_speed_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_length(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_length_VA(FPAPairedAutoCannonWeaponConstants_VA);
	GunPodSpec_shot_size(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_shot_size_VA(FPAPairedAutoCannonWeaponConstants_VA);
	x86_rep_stos32(FPAPairedAutoCannonWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_cost_VA(FPAPairedAutoCannonWeaponConstants_VA);
	WeaponSpec_reload(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_reload_VA(FPAPairedAutoCannonWeaponConstants_VA);
	MEM32(FPAPairedAutoCannonWeaponSpec_VA + 0x4u) = GunPodConstants_unused_second_word_VA(FPAPairedAutoCannonWeaponConstants_VA);
	WeaponSpec_range(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_range_VA(FPAPairedAutoCannonWeaponConstants_VA);
	WeaponSpec_damage(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_damage_VA(FPAPairedAutoCannonWeaponConstants_VA);
	WeaponSpec_speed(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_speed_VA(FPAPairedAutoCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_alert_radius_VA(FPAPairedAutoCannonWeaponConstants_VA);
}

/* Returns the address of FPAPairedTriBarrelLaserWeaponSpec, the constants of the FPA paired tri-barrel
   laser, which GunPodWeaponCreate stores on the weapon it makes. */
uint32_t FPAPairedTriBarrelLaserWeaponSpecGet(void)
{
	return FPAPairedTriBarrelLaserWeaponSpec_VA;
}

/* The FPAPairedTriBarrelLaserWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t FPAPairedTriBarrelLaserWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(FPAPairedTriBarrelLaserWeaponSounds_VA, 8u, GunPodConstants_sound_VA(FPAPairedTriBarrelLaserWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	eax = vcObjectGet(2u, GunPodConstants_material_VA(FPAPairedTriBarrelLaserWeaponConstants_VA));
	FPAPairedTriBarrelLaserWeaponMaterial = eax;
	GameObjectTypeUse(4u, 0x35u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x2Eu);
}

/* The FPAPairedTriBarrelLaserWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t FPAPairedTriBarrelLaserWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(FPAPairedTriBarrelLaserWeaponMaterial);
	FPAPairedTriBarrelLaserWeaponMaterial = 0u;
	vcObjectListRelease(FPAPairedTriBarrelLaserWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x35u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x2Eu, &eax, &ignored_3);
	return eax;
}

/* Registers the FPAPairedTriBarrelLaserWeapon type (Weapon 23), its sound tri-barrellaser_m.wav: two of
   it on a female power armour whose start flags are 0xC000 (FemalePowerArmorInit): fills its
   GameObjectType and stores it in its family. */
void FPAPairedTriBarrelLaserWeapon_Register(uint32_t family)
{
	GameObjectType_load(FPAPairedTriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_collect(FPAPairedTriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_version(FPAPairedTriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_flags(FPAPairedTriBarrelLaserWeaponType_VA) = 0u;
	GameObjectType_size(FPAPairedTriBarrelLaserWeaponType_VA) = 0x30u;
	GameObjectType_startup(FPAPairedTriBarrelLaserWeaponType_VA) = FPAPairedTriBarrelLaserWeapon_Startup_VA;
	GameObjectType_shutdown(FPAPairedTriBarrelLaserWeaponType_VA) = FPAPairedTriBarrelLaserWeapon_Shutdown_VA;
	GameObjectType_state_machine(FPAPairedTriBarrelLaserWeaponType_VA) = GunPodWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[23] = FPAPairedTriBarrelLaserWeaponType_VA;
	x86_rep_stos32(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA, 0u, 0xCu);
	GunPodSpec_aim_angle(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = FPAPairedTriBarrelLaserWeaponConstants_VA;
	GunPodSpec_damage(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_damage_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_damage_scale(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_damage_scale_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_cost(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_cost_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	MEM32(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA + 0x10u) = GunPodConstants_unused_second_word_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_range(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_range_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_reload(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_reload_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_shots(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_shots_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_life(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_life_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_speed(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_speed_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_length(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_length_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	GunPodSpec_shot_size(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_shot_size_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	x86_rep_stos32(FPAPairedTriBarrelLaserWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_cost_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	WeaponSpec_reload(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_reload_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	MEM32(FPAPairedTriBarrelLaserWeaponSpec_VA + 0x4u) = GunPodConstants_unused_second_word_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	WeaponSpec_range(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_range_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	WeaponSpec_damage(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_damage_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	WeaponSpec_speed(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_speed_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
	WeaponSpec_alert_radius(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_alert_radius_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
}

/* Returns the address of GU11FighterGunPodWeaponSpec, the constants of the GU-11 fighter gun pod, which
   GunPodWeaponCreate stores on the weapon it makes. */
uint32_t GU11FighterGunPodWeaponSpecGet(void)
{
	return GU11FighterGunPodWeaponSpec_VA;
}

/* The GU11FighterGunPodWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GU11FighterGunPodWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(GU11FighterGunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11FighterGunPodWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	eax = vcObjectGet(2u, GunPodConstants_material_VA(GU11FighterGunPodWeaponConstants_VA));
	GU11FighterGunPodWeaponMaterial = eax;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x27u);
}

/* The GU11FighterGunPodWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GU11FighterGunPodWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(GU11FighterGunPodWeaponMaterial);
	GU11FighterGunPodWeaponMaterial = 0u;
	vcObjectListRelease(GU11FighterGunPodWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x27u, &eax, &ignored_3);
	return eax;
}

/* Registers the GU11FighterGunPodWeapon type (Weapon 34), its sound gu11_long.wav: every veritech's
   GU-11 as a fighter, the only gun of VF1AXFighter and VF1SXFighter: fills its GameObjectType and stores
   it in its family. */
void GU11FighterGunPodWeapon_Register(uint32_t family)
{
	GameObjectType_load(GU11FighterGunPodWeaponType_VA) = 0u;
	GameObjectType_collect(GU11FighterGunPodWeaponType_VA) = 0u;
	GameObjectType_version(GU11FighterGunPodWeaponType_VA) = 0u;
	GameObjectType_flags(GU11FighterGunPodWeaponType_VA) = 0u;
	GameObjectType_size(GU11FighterGunPodWeaponType_VA) = 0x30u;
	GameObjectType_startup(GU11FighterGunPodWeaponType_VA) = GU11FighterGunPodWeapon_Startup_VA;
	GameObjectType_shutdown(GU11FighterGunPodWeaponType_VA) = GU11FighterGunPodWeapon_Shutdown_VA;
	GameObjectType_state_machine(GU11FighterGunPodWeaponType_VA) = GunPodWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[34] = GU11FighterGunPodWeaponType_VA;
	x86_rep_stos32(GU11FighterGunPodWeaponGunPodSpec_VA, 0u, 0xCu);
	GunPodSpec_aim_angle(GU11FighterGunPodWeaponGunPodSpec_VA) = GU11FighterGunPodWeaponConstants_VA;
	GunPodSpec_damage(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_damage_scale(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_scale_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_cost(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_cost_VA(GU11FighterGunPodWeaponConstants_VA);
	MEM32(GU11FighterGunPodWeaponGunPodSpec_VA + 0x10u) = GunPodConstants_unused_second_word_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_range(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_range_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_reload(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_reload_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_shots(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_shots_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_life(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_life_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_speed(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_speed_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_length(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_length_VA(GU11FighterGunPodWeaponConstants_VA);
	GunPodSpec_shot_size(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_shot_size_VA(GU11FighterGunPodWeaponConstants_VA);
	x86_rep_stos32(GU11FighterGunPodWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_cost_VA(GU11FighterGunPodWeaponConstants_VA);
	WeaponSpec_reload(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_reload_VA(GU11FighterGunPodWeaponConstants_VA);
	MEM32(GU11FighterGunPodWeaponSpec_VA + 0x4u) = GunPodConstants_unused_second_word_VA(GU11FighterGunPodWeaponConstants_VA);
	WeaponSpec_range(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_range_VA(GU11FighterGunPodWeaponConstants_VA);
	WeaponSpec_damage(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_damage_VA(GU11FighterGunPodWeaponConstants_VA);
	WeaponSpec_speed(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_speed_VA(GU11FighterGunPodWeaponConstants_VA);
	WeaponSpec_alert_radius(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_alert_radius_VA(GU11FighterGunPodWeaponConstants_VA);
}

/* Returns the address of the static name table that the second WeaponFamilyRegister type-manager setup
   fills; GunPodWeaponCreate stores the returned pointer on the element it creates. */
uint32_t GU11SniperGunPodWeaponSpecGet(void)
{
	return GU11SniperGunPodWeaponSpec_VA;
}

/* The GU11SniperGunPodWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GU11SniperGunPodWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(GU11SniperGunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11SniperGunPodWeaponConstants_VA), 0x43160000u, 0x443B8000u);
	eax = vcObjectGet(2u, GunPodConstants_material_VA(GU11SniperGunPodWeaponConstants_VA));
	GU11SniperGunPodWeaponMaterial = eax;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x27u);
}

/* The GU11SniperGunPodWeapon type's last release (GameObjectTypeRelease): lets go of what its objects
   share. */
uint32_t GU11SniperGunPodWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(GU11SniperGunPodWeaponMaterial);
	GU11SniperGunPodWeaponMaterial = 0u;
	vcObjectListRelease(GU11SniperGunPodWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x27u, &eax, &ignored_3);
	return eax;
}

/* Registers the GU11SniperGunPodWeapon type (Weapon 2), its sound gu11_long.wav: every veritech's GU-11
   at its sniper shot (SniperHit; 500 damage, 12000 range): fills its GameObjectType and stores it in its
   family. */
void GU11SniperGunPodWeapon_Register(uint32_t family)
{
	GameObjectType_load(GU11SniperGunPodWeaponType_VA) = 0u;
	GameObjectType_collect(GU11SniperGunPodWeaponType_VA) = 0u;
	GameObjectType_version(GU11SniperGunPodWeaponType_VA) = 0u;
	GameObjectType_flags(GU11SniperGunPodWeaponType_VA) = 0u;
	GameObjectType_size(GU11SniperGunPodWeaponType_VA) = 0x30u;
	GameObjectType_startup(GU11SniperGunPodWeaponType_VA) = GU11SniperGunPodWeapon_Startup_VA;
	GameObjectType_shutdown(GU11SniperGunPodWeaponType_VA) = GU11SniperGunPodWeapon_Shutdown_VA;
	GameObjectType_state_machine(GU11SniperGunPodWeaponType_VA) = GunPodWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[2] = GU11SniperGunPodWeaponType_VA;
	x86_rep_stos32(GU11SniperGunPodWeaponGunPodSpec_VA, 0u, 0xCu);
	GunPodSpec_aim_angle(GU11SniperGunPodWeaponGunPodSpec_VA) = GU11SniperGunPodWeaponConstants_VA;
	GunPodSpec_damage(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_damage_scale(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_scale_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_cost(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_cost_VA(GU11SniperGunPodWeaponConstants_VA);
	MEM32(GU11SniperGunPodWeaponGunPodSpec_VA + 0x10u) = GunPodConstants_unused_second_word_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_range(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_range_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_reload(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_reload_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_shots(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_shots_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_life(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_life_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_speed(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_speed_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_length(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_length_VA(GU11SniperGunPodWeaponConstants_VA);
	GunPodSpec_shot_size(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_shot_size_VA(GU11SniperGunPodWeaponConstants_VA);
	x86_rep_stos32(GU11SniperGunPodWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_cost_VA(GU11SniperGunPodWeaponConstants_VA);
	WeaponSpec_reload(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_reload_VA(GU11SniperGunPodWeaponConstants_VA);
	MEM32(GU11SniperGunPodWeaponSpec_VA + 0x4u) = GunPodConstants_unused_second_word_VA(GU11SniperGunPodWeaponConstants_VA);
	WeaponSpec_range(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_range_VA(GU11SniperGunPodWeaponConstants_VA);
	WeaponSpec_damage(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_damage_VA(GU11SniperGunPodWeaponConstants_VA);
	WeaponSpec_speed(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_speed_VA(GU11SniperGunPodWeaponConstants_VA);
	WeaponSpec_alert_radius(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_alert_radius_VA(GU11SniperGunPodWeaponConstants_VA);
}

/* Returns the address of the static name table that the first WeaponFamilyRegister type-manager setup
   fills; GunPodWeaponCreate stores the returned pointer on the element it creates. */
uint32_t GU11AntiMissileGunPodWeaponSpecGet(void)
{
	return GU11AntiMissileGunPodWeaponSpec_VA;
}

/* The GU11AntiMissileGunPodWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GU11AntiMissileGunPodWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(GU11AntiMissileGunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11AntiMissileGunPodWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	eax = vcObjectGet(2u, GunPodConstants_material_VA(GU11AntiMissileGunPodWeaponConstants_VA));
	GU11AntiMissileGunPodWeaponMaterial = eax;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x27u);
}

/* The GU11AntiMissileGunPodWeapon type's last release (GameObjectTypeRelease): lets go of what its
   objects share. */
uint32_t GU11AntiMissileGunPodWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(GU11AntiMissileGunPodWeaponMaterial);
	GU11AntiMissileGunPodWeaponMaterial = 0u;
	vcObjectListRelease(GU11AntiMissileGunPodWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x27u, &eax, &ignored_3);
	return eax;
}

/* Registers the GU11AntiMissileGunPodWeapon type (Weapon 1), its sound gu11_long.wav: the battloid's
   second trigger, at the nearest missile (Entity 70 to 77) not of its side (VeritechBattloidFire fires
   the slot +0x28C at the entity's +0x2C0); text 0x4D6, "In Battloid mode, the secondary weapon can shoot
   down enemy missiles.": fills its GameObjectType and stores it in its family. */
void GU11AntiMissileGunPodWeapon_Register(uint32_t family)
{
	GameObjectType_load(GU11AntiMissileGunPodWeaponType_VA) = 0u;
	GameObjectType_collect(GU11AntiMissileGunPodWeaponType_VA) = 0u;
	GameObjectType_version(GU11AntiMissileGunPodWeaponType_VA) = 0u;
	GameObjectType_flags(GU11AntiMissileGunPodWeaponType_VA) = 0u;
	GameObjectType_size(GU11AntiMissileGunPodWeaponType_VA) = 0x30u;
	GameObjectType_startup(GU11AntiMissileGunPodWeaponType_VA) = GU11AntiMissileGunPodWeapon_Startup_VA;
	GameObjectType_shutdown(GU11AntiMissileGunPodWeaponType_VA) = GU11AntiMissileGunPodWeapon_Shutdown_VA;
	GameObjectType_state_machine(GU11AntiMissileGunPodWeaponType_VA) = GunPodWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[1] = GU11AntiMissileGunPodWeaponType_VA;
	x86_rep_stos32(GU11AntiMissileGunPodWeaponGunPodSpec_VA, 0u, 0xCu);
	GunPodSpec_aim_angle(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GU11AntiMissileGunPodWeaponConstants_VA;
	GunPodSpec_damage(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_damage_scale(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_scale_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_cost(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_cost_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	MEM32(GU11AntiMissileGunPodWeaponGunPodSpec_VA + 0x10u) = GunPodConstants_unused_second_word_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_range(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_range_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_reload(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_reload_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_shots(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_shots_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_life(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_life_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_speed(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_speed_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_length(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_length_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	GunPodSpec_shot_size(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_shot_size_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	x86_rep_stos32(GU11AntiMissileGunPodWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_cost_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	WeaponSpec_reload(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_reload_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	MEM32(GU11AntiMissileGunPodWeaponSpec_VA + 0x4u) = GunPodConstants_unused_second_word_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	WeaponSpec_range(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_range_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	WeaponSpec_damage(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_damage_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	WeaponSpec_speed(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_speed_VA(GU11AntiMissileGunPodWeaponConstants_VA);
	WeaponSpec_alert_radius(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_alert_radius_VA(GU11AntiMissileGunPodWeaponConstants_VA);
}

/* returns the address of the weapon family's static list of type/name pointers at 0x2209B8. */
uint32_t GU11GunPodWeaponSpecGet(void)
{
	return GU11GunPodWeaponSpec_VA;
}

/* The GU11GunPodWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t GU11GunPodWeapon_Startup(void)
{
	uint32_t eax = 0;

	vcObjectListCreate(GU11GunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11GunPodWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	eax = vcObjectGet(2u, GunPodConstants_material_VA(GU11GunPodWeaponConstants_VA));
	GU11GunPodWeaponMaterial = eax;
	GameObjectTypeUse(4u, 0x34u);
	GameObjectTypeUse(4u, 0x36u);
	GameObjectTypeUse(4u, 0x38u);
	return GameObjectTypeUse(4u, 0x27u);
}

/* The GU11GunPodWeapon type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t GU11GunPodWeapon_Shutdown(void)
{
	uint32_t eax = 0, ignored = 0, ignored_3 = 0;

	vcObjectRelease(GU11GunPodWeaponMaterial);
	GU11GunPodWeaponMaterial = 0u;
	vcObjectListRelease(GU11GunPodWeaponSounds_VA);
	GameObjectTypeRelease(4u, 0x34u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x36u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x38u, &ignored, &ignored_3);
	GameObjectTypeRelease(4u, 0x27u, &eax, &ignored_3);
	return eax;
}

/* Registers the GU11GunPodWeapon type (Weapon 0), its sound gu11_long.wav: every veritech's GU-11 as a
   battloid and as a guardian, the first trigger's (VeritechBattloidFire and VeritechGuardianFire fire
   the slot +0x288): fills its GameObjectType and stores it in its family. */
void GU11GunPodWeapon_Register(uint32_t family)
{
	GameObjectType_load(GU11GunPodWeaponType_VA) = 0u;
	GameObjectType_collect(GU11GunPodWeaponType_VA) = 0u;
	GameObjectType_version(GU11GunPodWeaponType_VA) = 0u;
	GameObjectType_flags(GU11GunPodWeaponType_VA) = 0u;
	GameObjectType_size(GU11GunPodWeaponType_VA) = 0x30u;
	GameObjectType_startup(GU11GunPodWeaponType_VA) = GU11GunPodWeapon_Startup_VA;
	GameObjectType_shutdown(GU11GunPodWeaponType_VA) = GU11GunPodWeapon_Shutdown_VA;
	GameObjectType_state_machine(GU11GunPodWeaponType_VA) = GunPodWeapon_StateMachine_VA;
	GameObjectFamily_types(family)[0] = GU11GunPodWeaponType_VA;
	x86_rep_stos32(GU11GunPodWeaponGunPodSpec_VA, 0u, 0xCu);
	GunPodSpec_aim_angle(GU11GunPodWeaponGunPodSpec_VA) = GU11GunPodWeaponConstants_VA;
	GunPodSpec_damage(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_damage_scale(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_damage_scale_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_cost(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_cost_VA(GU11GunPodWeaponConstants_VA);
	MEM32(GU11GunPodWeaponGunPodSpec_VA + 0x10u) = GunPodConstants_unused_second_word_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_range(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_range_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_reload(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_reload_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_shots(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_shots_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_life(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_life_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_speed(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_speed_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_length(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_length_VA(GU11GunPodWeaponConstants_VA);
	GunPodSpec_shot_size(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_shot_size_VA(GU11GunPodWeaponConstants_VA);
	x86_rep_stos32(GU11GunPodWeaponSpec_VA, 0u, 7u);
	WeaponSpec_cost(GU11GunPodWeaponSpec_VA) = GunPodConstants_cost_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_reload(GU11GunPodWeaponSpec_VA) = GunPodConstants_reload_VA(GU11GunPodWeaponConstants_VA);
	MEM32(GU11GunPodWeaponSpec_VA + 0x4u) = GunPodConstants_unused_second_word_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_range(GU11GunPodWeaponSpec_VA) = GunPodConstants_range_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_damage(GU11GunPodWeaponSpec_VA) = GunPodConstants_damage_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_speed(GU11GunPodWeaponSpec_VA) = GunPodConstants_speed_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_alert_radius(GU11GunPodWeaponSpec_VA) = GunPodConstants_alert_radius_VA(GU11GunPodWeaponConstants_VA);
}

/* What a shot of a gun (Weapon 0, 1, 23, 24 and 34: GunPodWeaponCreate sets it on the shot's scene
   object) does to what it hits: sends it the damage (0xF001) of the weapon's WeaponSpec, 100000 under
   BACKSTABBER's cheat (Cheats' 0x400) when an entity a player controls fired it; then the hit's effects. */
uint32_t GunHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon)
{
	uint16_t eax_2 = 0;
	uint32_t damage = 0, eax = 0, edi = 0, esi = 0, hit_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, scene_hit_query = 0, vector3 = 0, weapon_2 = 0, weapon_spec = 0, x = 0, y = 0;
	uint32_t saved_eax = 0, saved_weapon = 0, saved_hit_direction = 0, saved_hit_position = 0, saved_hit = 0;
	double f0 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_hit = hit;
	saved_hit_position = hit_position;
	saved_hit_direction = hit_direction;
	saved_weapon = weapon;
	eax = weapon;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		weapon_2 = eax;
	}
	else
		weapon_2 = GameObjectLastObject;
	if (weapon_2 == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	owner = Weapon_owner(weapon_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = saved_hit;
	eax = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	esi = eax;
	if (esi != 0u)
	{
		weapon_spec = Weapon_weapon_spec(weapon_2);
		x86_rep_stos32(g_esp + 0x24u, 0u, 0xAu);
		owner_2 = Weapon_owner(weapon_2);
		MEM32(g_esp + 0x24u) = MEM32(g_esp + 0x24u) | 4u;
		damage = WeaponSpec_damage(weapon_spec);
		hit_object = SceneHitQuery_hit_object(scene_hit_query);
		f0 = FLOAT_AT(damage);
		vector3 = saved_hit_position;
		MEM32(g_esp + 0x28u) = owner_2;
		x = Vector3_x_BITS(vector3);
		MEM32(g_esp + 0x30u) = hit_object;
		y = Vector3_y_BITS(vector3);
		MEM32(g_esp + 0x3Cu) = Vector3_z_BITS(vector3);
		vector3 = saved_hit_direction;
		MEM32(g_esp + 0x34u) = x;
		MEMF(g_esp + 0x2Cu) = (float)f0;
		MEM32(g_esp + 0x38u) = y;
		MEMF(g_esp + 0x40u) = (float)-(double)Vector3_x(vector3);
		MEMF(g_esp + 0x44u) = (float)-(double)Vector3_y(vector3);
		MEMF(g_esp + 0x48u) = (float)-(double)Vector3_z(vector3);
		eax = CheatIsOn(0x400u);
		if (eax != 0u && (MEM32(saved_eax + 0x18Cu) & 0x7C0000u) == 0x40000u)
			MEM32(g_esp + 0x2Cu) = 0x47C35000u;
		GameObjectSendMessage(0xF001u, 0u, esi, g_esp + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	}
	edi = saved_weapon;
	esi = scene_hit_query + 0x20u;
	AIAlertNearPoint(edi, Weapon_owner(weapon_2), esi, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(weapon_2)))));
	OrthonormalBasisBuildFromDirection(g_esp, scene_hit_query + 0x14u, &ignored_3, &ignored, &weapon_2);
	eax_2 = MEM16(SceneHitQuery_hit_object_VA(scene_hit_query) + 0x2u);
	if (eax_2 != 0xEu)
	{
		if (eax_2 != 0x13u)
		{
			edi = ((int32_t)edi >> 11) & 0x7Fu;
			if ((int32_t)edi < 0x17 || (int32_t)edi > 0x18)
			{
				EffectCreateInstance(0x34u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
				g_esp = g_esp + 0x4Cu;
				return 0u;
			}
			EffectCreateInstance(0x35u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		WaterBulletHitPlaySound(SceneHitQuery_hit_object(scene_hit_query), esi);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	eax = SceneHitQuery_hit_object(scene_hit_query);
	vcObjectCacheResolve(&eax, &ignored_2);
	DecalMgrRequestDecal(MEM32(eax + 0x2A7ACu), esi, 0u);
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 0u;
}

/* resolves the firing entity from a handle, computes the muzzle and spread from the entity's transform,
   and spawns one entity per projectile through EffectCreateInstance with GameObjectType 0x2E, 0x29 or
   0x27, consuming ammo. */
uint32_t GunPodWeaponFire(uint32_t weapon_handle, uint32_t time_ms, uint32_t shot)
{
	uint32_t ammo = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, gun_pod_weapon = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, stack_64 = 0, stack_68 = 0, stack_6C = 0, stack_70 = 0, stack_74 = 0, stack_78 = 0, stack_7C = 0, stack_1FFFF8 = 0, saved_time_ms = 0, stack_200000 = 0;
	uint32_t t4 = 0;
	double f0 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	stack_200000 = weapon_handle;
	saved_time_ms = time_ms;
	stack_1FFFF8 = shot;
	ebp = stack_200000;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		gun_pod_weapon = eax;
	}
	else
		gun_pod_weapon = GameObjectLastObject;
	edi = stack_1FFFF8;
	eax = MEM32(edi + 0x14u);
	f0 = x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(gun_pod_weapon))) * FLOAT_AT(edi + 0x4Cu));
	MEM32(edi + 0x50u) = 0u;
	stack_200000 = float_to_bits((float)x87_round(f0 * (double)(int32_t)MEM32(edi + 4u)));
	if (eax != 0u)
	{
		eax = WeaponFireCheck(gun_pod_weapon, saved_time_ms, MEM32(Weapon_ammo(gun_pod_weapon)), stack_200000);
		if (eax != 0u)
		{
			SceneObjectGetAttachedTransform(Weapon_model(gun_pod_weapon), Weapon_node(gun_pod_weapon), g_esp + 0x24u, g_esp, &ignored_3, &ignored);
			eax = WeaponComputeShotDirection(gun_pod_weapon, MEM32(edi + 0x18u), g_esp + 0x24u, g_esp, float_to_bits((float)FLOAT_AT(GunPodSpec_aim_angle(GunPodWeapon_spec(gun_pod_weapon)))), MEM32(edi + 0x44u), g_esp + 0xCu);
			if (eax == 0u && MEM32(edi) == 0u)
			{
				g_esp = g_esp + 0x48u;
				return eax;
			}
			stack_1FFFF8 = float_to_bits((float)FLOAT_AT(GunPodSpec_speed(GunPodWeapon_spec(gun_pod_weapon))));
			stack_4C = g_esp + 0xCu;
			stack = edi + 8u;
			stack_54 = g_esp + 0x18u;
			ebx = stack_4C;
			ecx = stack;
			eax = stack_54;
			t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
			t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx));
			t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t2;
			MEMF(eax + 4u) = (float)t3;
			ebx = 0u;
			if ((int32_t)MEM32(edi + 4u) > 0)
			{
				do
				{
					vcBeamParticleSystemEmitParticle(GunPodWeapon_shots(gun_pod_weapon), g_esp, g_esp + 0x18u, float_to_bits((float)FLOAT_AT(GunPodSpec_shot_size(GunPodWeapon_spec(gun_pod_weapon)))));
					ebx++;
				} while ((int32_t)ebx < (int32_t)MEM32(edi + 4u));
			}
			Vector3NormalizeReturnLength(g_esp + 0xCu, g_esp + 0x18u, &ignored, &ignored64);
			OrthonormalBasisBuildFromDirection(g_esp + 0x24u, g_esp + 0xCu, &ignored_3, &ignored, &ebp);
			t4 = ((int32_t)ebp >> 11) & 0x7Fu;
			eax = t4 - 0x17u;
			stack_64 = 0u;
			if (t4 == 0x17u)
			{
				stack_68 = g_esp + 0x24u;
				stack_6C = g_esp;
				stack_70 = 0u;
				stack_74 = Weapon_node(gun_pod_weapon);
				stack_78 = Weapon_model(gun_pod_weapon);
				stack_7C = 0x2Eu;
			}
			else if (eax == 1u)
			{
				stack_68 = g_esp + 0x24u;
				stack_6C = g_esp;
				stack_70 = 0u;
				stack_74 = Weapon_node(gun_pod_weapon);
				stack_78 = Weapon_model(gun_pod_weapon);
				stack_7C = 0x29u;
			}
			else
			{
				stack_68 = g_esp + 0x24u;
				stack_6C = g_esp;
				stack_70 = 0u;
				stack_74 = Weapon_node(gun_pod_weapon);
				stack_78 = Weapon_model(gun_pod_weapon);
				stack_7C = 0x27u;
			}
			EffectCreateInstance(stack_7C, stack_78, stack_74, stack_70, stack_6C, stack_68, stack_64, &ignored_3, &ignored);
			eax = vcObjectListGetNext(GunPodWeapon_type_record(gun_pod_weapon) + 0x50u);
			vcSoundPlayAtPoint(eax, g_esp);
			ammo = Weapon_ammo(gun_pod_weapon);
			MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - x87_float(stack_200000));
			eax = saved_time_ms;
			Weapon_last_shot(gun_pod_weapon) = eax;
			MEM32(edi + 0x50u) = 1u;
		}
	}
	g_esp = g_esp + 0x48u;
	return eax;
}

/* What a shot of Weapon 2 does to what it hits, the one SNIPER's cheat is read for (its text: one shot
   sniper kills): sends it the damage (0xF001), the weapon's +0x2C (a fixed one past twice its
   WeaponSpec's damage with two players and the flag at 0x1BC6B4; times the factor at 0x1A5BE4 on Entity
   41 and 55), 100000 under BACKSTABBER's (0x400) or SNIPER's (0x800) when an entity a player controls
   fired it; then the hit's effects. */
uint32_t SniperHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon)
{
	uint16_t eax_2 = 0;
	uint32_t eax = 0, esi = 0, gun_pod_weapon = 0, hit_object = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, scene_hit_query = 0, vector3 = 0, weapon_spec = 0, x = 0, y = 0;
	uint32_t saved_eax = 0, saved_weapon = 0, saved_hit_direction = 0, saved_hit_position = 0, saved_hit = 0;
	double f0 = 0, x_2 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_hit = hit;
	saved_hit_position = hit_position;
	saved_hit_direction = hit_direction;
	saved_weapon = weapon;
	eax = weapon;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		gun_pod_weapon = eax;
	}
	else
		gun_pod_weapon = GameObjectLastObject;
	if (gun_pod_weapon == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	owner = Weapon_owner(gun_pod_weapon);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = saved_hit;
	weapon_spec = Weapon_weapon_spec(gun_pod_weapon);
	eax = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	esi = eax;
	if (esi != 0u)
	{
		if (PlayerCount < 2 || (uint32_t)VersusSniperOn == 0u)
			f0 = (double)GunPodWeapon_damage(gun_pod_weapon);
		else
		{
			f0 = FLOAT_AT(WeaponSpec_damage(weapon_spec));
			if (!(x87_round(x87_round(f0 + f0) - 1e+01) <= (double)GunPodWeapon_damage(gun_pod_weapon)))
				f0 = (double)GunPodWeapon_damage(gun_pod_weapon);
			else
				f0 = 1e+04;
		}
		if ((esi & 0x7C0000u) == 0x80000u)
		{
			eax = ((int32_t)esi >> 11) & 0x7Fu;
			if (eax == 0x29u || eax == 0x37u)
				f0 = x87_round(f0 * 3.8f);
		}
		hit_object = SceneHitQuery_hit_object(scene_hit_query);
		x86_rep_stos32(g_esp + 0x24u, 0u, 0xAu);
		MEMF(g_esp + 0x2Cu) = (float)f0;
		owner_2 = Weapon_owner(gun_pod_weapon);
		MEM32(g_esp + 0x24u) = MEM32(g_esp + 0x24u) | 1u;
		vector3 = saved_hit_position;
		MEM32(g_esp + 0x28u) = owner_2;
		x = Vector3_x_BITS(vector3);
		MEM32(g_esp + 0x30u) = hit_object;
		y = Vector3_y_BITS(vector3);
		MEM32(g_esp + 0x3Cu) = Vector3_z_BITS(vector3);
		vector3 = saved_hit_direction;
		MEM32(g_esp + 0x34u) = x;
		x_2 = (double)Vector3_x(vector3);
		MEM32(g_esp + 0x38u) = y;
		MEMF(g_esp + 0x40u) = (float)-x_2;
		MEMF(g_esp + 0x44u) = (float)-(double)Vector3_y(vector3);
		MEMF(g_esp + 0x48u) = (float)-(double)Vector3_z(vector3);
		eax = CheatIsOn(0x400u);
		if (eax != 0u)
		{
			if ((MEM32(saved_eax + 0x18Cu) & 0x7C0000u) == 0x40000u)
				MEM32(g_esp + 0x2Cu) = 0x47C35000u;
		}
		else
		{
			eax = CheatIsOn(0x800u);
			if (eax != 0u)
			{
				if ((MEM32(saved_eax + 0x18Cu) & 0x7C0000u) == 0x40000u)
					MEM32(g_esp + 0x2Cu) = 0x47C35000u;
			}
		}
		GameObjectSendMessage(0xF001u, 0u, esi, g_esp + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	}
	esi = scene_hit_query + 0x20u;
	AIAlertNearPoint(saved_weapon, Weapon_owner(gun_pod_weapon), esi, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(gun_pod_weapon)))));
	x86_rep_stos32(g_esp, 0u, 9u);
	OrthonormalBasisBuildFromDirection(g_esp, scene_hit_query + 0x14u, &ignored_3, &ignored, &gun_pod_weapon);
	eax_2 = MEM16(SceneHitQuery_hit_object_VA(scene_hit_query) + 0x2u);
	if (eax_2 != 0xEu)
	{
		if (eax_2 != 0x13u)
		{
			EffectCreateInstance(0x34u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		WaterBulletHitPlaySound(SceneHitQuery_hit_object(scene_hit_query), esi);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	eax = SceneHitQuery_hit_object(scene_hit_query);
	vcObjectCacheResolve(&eax, &ignored_2);
	DecalMgrRequestDecal(MEM32(eax + 0x2A7ACu), esi, 2u);
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, esi, g_esp, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 0u;
}

/* Scales the scene object's float by arg2's +0x4C float and +0x4 count, calls WeaponFireCheck and, when
   it succeeds, takes the transform with SceneObjectGetAttachedTransform, creates an effect with
   EffectCreateInstance (type 0x27) and spawns arg2's +0x4 particles with
   vcBeamParticleSystemEmitParticle along a computed vector, then advances with vcObjectListGetNext and
   vcSoundPlayAtPoint and sets arg2+0x50. */
uint32_t SniperGunPodWeaponFire(uint32_t weapon_handle, uint32_t time_ms, uint32_t shot)
{
	uint32_t camera = 0, controller = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, gun_pod_weapon = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, node = 0, player = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, stack_1FFFF8 = 0, saved_time_ms = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x3Cu;
	stack_200000 = weapon_handle;
	saved_time_ms = time_ms;
	stack_1FFFF8 = shot;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		gun_pod_weapon = eax;
	}
	else
		gun_pod_weapon = GameObjectLastObject;
	edi = stack_1FFFF8;
	eax = Weapon_owner(gun_pod_weapon);
	stack_200000 = float_to_bits((float)x87_round(x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(gun_pod_weapon))) * FLOAT_AT(edi + 0x4Cu)) * (double)(int32_t)MEM32(edi + 4u)));
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	MEM32(edi + 0x50u) = 0u;
	if (entity != 0u)
	{
		eax = WeaponFireCheck(gun_pod_weapon, saved_time_ms, MEM32(Weapon_ammo(gun_pod_weapon)), stack_200000);
		if (eax == 0u)
		{
			g_esp = g_esp + 0x3Cu;
			return eax;
		}
		node = Weapon_node(gun_pod_weapon);
		model = Weapon_model(gun_pod_weapon);
		GunPodWeapon_damage(gun_pod_weapon) = (float)x87_round(x87_round(FLOAT_AT(GunPodSpec_damage_scale(GunPodWeapon_spec(gun_pod_weapon))) * FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(gun_pod_weapon)))) * FLOAT_AT(edi + 0x48u));
		SceneObjectGetAttachedTransform(model, node, g_esp + 0x18u, g_esp, &ignored_3, &ignored);
		EffectCreateInstance(0x27u, Weapon_model(gun_pod_weapon), Weapon_node(gun_pod_weapon), 0u, g_esp, g_esp + 0x18u, 0u, &ignored_3, &ignored);
		controller = Entity_controller(entity);
		if (controller != GameObjectLastHandle)
			GameObjectFromHandle(controller, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		if (player != 0u)
		{
			camera = PlayerView_camera(Player_view_VA(player));
			if (camera != 0u)
			{
				MEM32(g_esp) = Camera_position_BITS(camera)[0];
				MEM32(g_esp + 4u) = Camera_position_BITS(PlayerView_camera(Player_view_VA(player)))[1];
				MEM32(g_esp + 8u) = Camera_position_BITS(PlayerView_camera(Player_view_VA(player)))[2];
			}
		}
		ebp = edi + 8u;
		edx = edi + 0x38u;
		stack_1FFFF8 = ebp;
		stack_48 = edx;
		ebx = stack_48;
		ecx = stack_1FFFF8;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		stack_44 = float_to_bits((float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
		if (!(x87_float(stack_44) > 0.0f))
		{
			stack_44 = edx;
			stack_1FFFF8 = float_to_bits((float)FLOAT_AT(GunPodSpec_speed(GunPodWeapon_spec(gun_pod_weapon))));
			stack = g_esp + 0xCu;
			ebx = stack_44;
			eax = stack;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
		}
		else
		{
			stack_1FFFF8 = float_to_bits((float)FLOAT_AT(GunPodSpec_speed(GunPodWeapon_spec(gun_pod_weapon))));
			stack = edx;
			stack_48 = ebp;
			stack_44 = g_esp + 0xCu;
			ebx = stack;
			ecx = stack_48;
			eax = stack_44;
			t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFF8));
			t4 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx));
			t5 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFF8)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t3 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t4;
			MEMF(eax + 4u) = (float)t5;
		}
		ebx = 0u;
		if ((int32_t)MEM32(edi + 4u) > 0)
		{
			do
			{
				vcBeamParticleSystemEmitParticle(GunPodWeapon_shots(gun_pod_weapon), g_esp, g_esp + 0xCu, float_to_bits((float)FLOAT_AT(GunPodSpec_shot_size(GunPodWeapon_spec(gun_pod_weapon)))));
				ebx++;
			} while ((int32_t)ebx < (int32_t)MEM32(edi + 4u));
		}
		eax = vcObjectListGetNext(GunPodWeapon_type_record(gun_pod_weapon) + 0x50u);
		vcSoundPlayAtPoint(eax, g_esp);
		eax = Weapon_ammo(gun_pod_weapon);
		MEMF(eax) = (float)x87_round(FLOAT_AT(eax) - x87_float(stack_200000));
		Weapon_last_shot(gun_pod_weapon) = saved_time_ms;
		MEM32(edi + 0x50u) = 1u;
	}
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Copies five fields from ecx into the screen element, then looks up its cached vcObject by handle and
   sets render flags (0x40 or 0x80, 0x8000 or 0x10000, 0x4F01) and field 0x19C from ebx before calling
   SceneObjectRebuildBounds. */
void GunPodWeaponInit(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t object)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity = 0, esi = 0, ignored = 0, ignored_2 = 0, owner = 0, shots = 0, shots_2 = 0;
	uint32_t saved_ebp = 0;
	uint32_t t1 = 0;

	Weapon_owner(object) = WeaponStart_owner(data);
	Weapon_model(object) = WeaponStart_model(data);
	Weapon_node(object) = WeaponStart_node(data);
	Weapon_shell_node(object) = WeaponStart_shell_node(data);
	Weapon_ammo(object) = WeaponStart_ammo(data);
	shots = GunPodWeapon_shots(object);
	if (shots != vcObjectCacheHandle)
	{
		if (shots == 0u || (shots & ~0xFFFFFFu) != 0u)
		{
			shots_2 = GunPodWeapon_shots(object);
			SceneObjectRebuildBounds(shots_2, shots_2, &ebx, &ebp);
			return;
		}
		vcObjectCacheHandle = shots;
		eax = MEM32((shots & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(shots >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		esi = eax;
	}
	else
		esi = vcObjectCacheData;
	if (esi == 0u)
	{
		shots_2 = GunPodWeapon_shots(object);
		SceneObjectRebuildBounds(shots_2, shots_2, &ebx, &ebp);
		return;
	}
	owner = WeaponStart_owner(data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	MEM32(esi + 0x168u) = Entity_model(entity);
	ecx = ((int32_t)ebx >> 11) & 0x7Fu;
	if (ecx != 1u && ecx != 0x17u)
	{
		MEM32(esi + 0x16Cu) = 0x180C0u;
		MEM32(esi + 0x16Cu) = MEM32(esi + 0x16Cu) | 0x4F01u;
		MEM32(esi + 0x19Cu) = ebx;
		shots_2 = GunPodWeapon_shots(object);
		SceneObjectRebuildBounds(shots_2, shots_2, &ebx, &ebp);
		return;
	}
	edx = 0xFFFFFFFFu;
	if ((uint32_t)Entity_side(entity) != 0xFFFFFFFFu)
		MEM32(esi + 0x16Cu) = 0x40u;
	else
		MEM32(esi + 0x16Cu) = 0x80u;
	saved_ebp = ebp;
	ecx = 0x8000u;
	if ((0x8000u & Entity_flags(entity)) == 0u)
	{
		ebp = saved_ebp;
		MEM32(esi + 0x16Cu) = MEM32(esi + 0x16Cu) | 0x4F01u;
		MEM32(esi + 0x19Cu) = ebx;
		shots_2 = GunPodWeapon_shots(object);
		SceneObjectRebuildBounds(shots_2, shots_2, &ebx, &ebp);
		return;
	}
	t1 = Entity_side(entity);
	eax = MEM32(esi + 0x16Cu);
	if (t1 != edx)
		eax |= ecx;
	else
		eax |= 0x10000u;
	MEM32(esi + 0x16Cu) = eax;
	ebp = saved_ebp;
	MEM32(esi + 0x16Cu) = MEM32(esi + 0x16Cu) | 0x4F01u;
	MEM32(esi + 0x19Cu) = ebx;
	shots_2 = GunPodWeapon_shots(object);
	SceneObjectRebuildBounds(shots_2, shots_2, &ebx, &ebp);
}

/* Creates a vcObject scene object for a screen element, sets its scene fields via
   SceneObjectSetRefCountedObject, vcBeamParticleSystemSetCount, SceneObjectDeactivate and
   vcSceneObjectChangeFlags, and assigns the element's model name through
   vcBeamParticleSystemSetHitCallback. */
void GunPodWeaponCreate(uint32_t esi, uint32_t weapon_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, shots = 0, shots_2 = 0, shots_3 = 0, type_record = 0, type_record_2 = 0;
	uint32_t jump_target = 0, t1 = 0, jump_target_2 = 0;

	ebp = weapon_handle;
	edi = ((int32_t)ebp >> 11) & 0x7Fu;
	if (edi <= 0x22u)
	{
		jump_target = MEM32(MEM8(edi + 0xD18ACu) * 4u + 0xD1890u);
		switch (jump_target)
		{
		case 0x0D16D1u:
			eax = GU11GunPodWeaponSpecGet();
			GunPodWeapon_type_record(esi) = eax;
			break;
		case 0x0D16D8u:
			eax = GU11AntiMissileGunPodWeaponSpecGet();
			GunPodWeapon_type_record(esi) = eax;
			break;
		case 0x0D16DFu:
			eax = GU11SniperGunPodWeaponSpecGet();
			GunPodWeapon_type_record(esi) = eax;
			break;
		case 0x0D16E6u:
			eax = GU11FighterGunPodWeaponSpecGet();
			GunPodWeapon_type_record(esi) = eax;
			break;
		case 0x0D16EDu:
			eax = FPAPairedTriBarrelLaserWeaponSpecGet();
			GunPodWeapon_type_record(esi) = eax;
			break;
		case 0x0D16F4u:
			eax = FPAPairedAutoCannonWeaponSpecGet();
			GunPodWeapon_type_record(esi) = eax;
			break;
		case 0x0D16FCu:
			break;
		}
	}
	type_record = GunPodWeapon_type_record(esi);
	Weapon_weapon_spec(esi) = type_record;
	GunPodWeapon_spec(esi) = type_record + 0x1Cu;
	eax = vcObjectCreate(0x1Eu);
	type_record_2 = GunPodWeapon_type_record(esi);
	GunPodWeapon_shots(esi) = eax;
	SceneObjectSetRefCountedObject(eax, GunPodWeaponRecord_material(type_record_2));
	shots = GunPodWeapon_shots(esi);
	ebx = 0u;
	if (shots != vcObjectCacheHandle)
	{
		if (shots == ebx || (shots & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = shots;
			eax = MEM32((shots & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(shots >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	MEM32(eax + 0xECu) = 0x93u;
	MEM32(eax + 0xBCu) = ebx;
	MEM32(eax + 0xC0u) = ebx;
	MEM32(eax + 0xC4u) = ebx;
	MEM32(eax + 0x104u) = ebx;
	MEM32(eax + 0x100u) = ebx;
	MEM32(eax + 0xF0u) = 0x3F800000u;
	MEM32(eax + 0x114u) = ebx;
	MEM32(eax + 0x118u) = 0xFAu;
	MEM32(eax + 0x108u) = ebx;
	MEM32(eax + 0x10Cu) = ebx;
	MEM32(eax + 0x158u) = 1u;
	MEM32(eax + 0x15Cu) = 1u;
	MEM32(eax + 0x134u) = 1u;
	MEM32(eax + 0x110u) = MEM32(GunPodSpec_life(GunPodWeaponRecord_gun_pod_spec_VA(GunPodWeapon_type_record(esi))));
	MEM32(eax + 0x160u) = MEM32(GunPodSpec_length(GunPodWeaponRecord_gun_pod_spec_VA(GunPodWeapon_type_record(esi))));
	t1 = edi;
	ecx = t1 - 0x17u;
	if (t1 == 0x17u)
		MEM32(eax + 0x138u) = 0xEF40u;
	else if (ecx == 1u)
		MEM32(eax + 0x138u) = 0xEFDAu;
	else
		MEM32(eax + 0x138u) = 0xBE2D00u;
	shots_3 = GunPodWeapon_shots(esi);
	vcBeamParticleSystemSetCount(shots_3, shots_3, MEM32(GunPodSpec_shots(GunPodWeaponRecord_gun_pod_spec_VA(GunPodWeapon_type_record(esi)))));
	SceneObjectDeactivate(GunPodWeapon_shots(esi), &ebx, &ebp);
	vcSceneObjectChangeFlags(GunPodWeapon_shots(esi), ebx, 4u);
	if (edi <= 0x22u)
	{
		jump_target_2 = MEM32(MEM8(edi + 0xD18DCu) * 4u + 0xD18D0u);
		switch (jump_target_2)
		{
		case 0x0D1856u:
			shots_2 = GunPodWeapon_shots(esi);
			GunPodWeapon_fire(esi) = GunPodWeaponFire_VA;
			vcBeamParticleSystemSetHitCallback(shots_2, GunHit_VA, ebp);
			return;
		case 0x0D1872u:
			shots_2 = GunPodWeapon_shots(esi);
			GunPodWeapon_fire(esi) = SniperGunPodWeaponFire_VA;
			vcBeamParticleSystemSetHitCallback(shots_2, SniperHit_VA, ebp);
			break;
		case 0x0D188Bu:
			break;
		}
	}
}

/* The state machine six weapon types share, the four GU-11s (Weapon 0, 1, GU11SniperGunPodWeapon,
   GU11FighterGunPodWeapon) and FPAPairedTriBarrelLaserWeapon and FPAPairedAutoCannonWeapon: on 0xFFFF
   creates its scene object (GunPodWeaponCreate), on 0xFFF9 sets it up (GunPodWeaponInit), on 0xFFFE
   releases the vcObject at +0x24, on 0x3E8 calls the function at +0x28 with the object and the message's
   two arguments. */
uint32_t GunPodWeapon_StateMachine(uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t esi = 0, game_object_message = 0, gun_pod_weapon = 0, gun_pod_weapon_2 = 0, handle = 0, id = 0;

	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		esi = object;
		GunPodWeaponCreate(esi, handle);
		return 1u;
	}
	if (id == 0xFFF9u)
	{
		GunPodWeaponInit(data, handle, ebp, object);
		return 1u;
	}
	if (id != 0xFFFEu)
	{
		if (id != 0x3E8u)
			return 0u;
		gun_pod_weapon = object;
		x86_icall(GunPodWeapon_fire(gun_pod_weapon), 0x000D19AFu, 0x000D19B2u, 3, handle, time, data);
		return 1u;
	}
	gun_pod_weapon_2 = object;
	vcObjectRelease(GunPodWeapon_shots(gun_pod_weapon_2));
	GunPodWeapon_shots(gun_pod_weapon_2) = 0u;
	return 1u;
}

/* Creates the missile a launcher fires (GameObjectCreate, the Entity family): the missile's type goes
   with the launcher's weapon type (none for SuperVeritechPackWeapon and SumoPackWeapon, whose launchers
   are weapons of their own). Hands back its handle. */
void MissileLauncherCreateMissile(uint32_t eax, uint32_t ecx)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = (((int32_t)eax >> 11) & 0x7Fu) - 5u;
	if (eax > 9u)
		return;
	switch (eax)
	{
	case 0:
		GameObjectCreate(2u, 0x46u, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 1:
		GameObjectCreate(2u, 0x47u, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 2:
		GameObjectCreate(2u, 0x4Au, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 3:
		GameObjectCreate(2u, 0x4Bu, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 4:
		GameObjectCreate(2u, 0x48u, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 5:
		GameObjectCreate(2u, 0x49u, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 6:
		GameObjectCreate(2u, 0x4Cu, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 9:
		GameObjectCreate(2u, 0x4Du, ecx, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 7:
	case 8:
		return;
	}
}

/* Computes the per-missile damage and spread from the launcher data, resolves the launcher object with
   GameObjectFromHandle, and calls MissileLauncherCreateMissile once per hardpoint, then applies
   SceneObjectGetAttachedTransform/EffectCreateInstance effects when the target handle's type is 0x28. */
uint32_t MissileLauncherCreateMissiles(uint32_t volley, uint32_t launcher_handle, uint32_t weapon, uint32_t target_index)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_launcher = 0;
	uint32_t stack_B0 = 0, saved_target_index = 0, saved_weapon = 0;
	double f0 = 0;

	g_esp = g_esp - 0xACu;
	saved_weapon = weapon;
	saved_target_index = target_index;
	ebp = launcher_handle;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		missile_launcher = eax;
	}
	else
		missile_launcher = GameObjectLastObject;
	f0 = FLOAT_AT(MEM32(MEM32(saved_weapon)));
	x86_rep_stos32(g_esp + 0xCu, 0u, 8u);
	eax = MissileVolley_missiles(volley);
	MEM32(g_esp + 0xCu) = ebp;
	eax = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, (uint32_t)MissileLauncher_tubes(missile_launcher));
	MEM32(g_esp + 0x18u) = 1u;
	stack_B0 = float_to_bits((float)x87_round(f0 * (double)MissileVolley_cost_scale(volley)));
	MEM32(g_esp + 0x10u) = eax;
	MEM32(g_esp + 0x14u) = MissileLauncher_launch_gap(missile_launcher) * saved_target_index;
	x86_rep_stos32(g_esp + 0x50u, 0u, 0x17u);
	eax = saved_weapon;
	MEM32(g_esp + 0x8Cu) = MEM32(eax + 4u);
	MEM32(g_esp + 0xA8u) = g_esp + 0xCu;
	edi = 0u;
	if (MissileLauncher_tubes(missile_launcher) > 0)
	{
		do
		{
			MEM32(g_esp + 0x74u) = MEM32(volley + saved_target_index * 4u + 0x10u);
			MEM32(g_esp + 0x1Cu) = edi;
			MissileLauncherCreateMissile(ebp, g_esp + 0x50u);
			edi++;
		} while ((int32_t)edi < MissileLauncher_tubes(missile_launcher));
		eax = saved_weapon;
	}
	ecx = MEM32(eax + 0x14u);
	MEMF(ecx) = (float)x87_round(FLOAT_AT(ecx) - x87_float(stack_B0));
	eax = MEM32(eax + 4u);
	if ((eax & 0x3F800u) != 0x14000u)
	{
		g_esp = g_esp + 0xACu;
		return volley;
	}
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	SceneObjectGetAttachedTransform(MEM32(edi + 0x194u), MissileLauncher_tube_nodes(missile_launcher)[0], g_esp + 0x2Cu, g_esp, &ignored_3, &ignored);
	EffectCreateInstance(0x2Du, MEM32(edi + 0x194u), MissileLauncher_tube_nodes(missile_launcher)[0], 0u, g_esp, g_esp + 0x2Cu, 0u, &ignored_3, &ignored);
	SceneObjectGetAttachedTransform(MEM32(edi + 0x194u), MissileLauncher_tube_nodes(missile_launcher)[1], g_esp + 0x2Cu, g_esp, &ignored_3, &ignored);
	EffectCreateInstance(0x2Du, MEM32(edi + 0x194u), MissileLauncher_tube_nodes(missile_launcher)[1], 0u, g_esp, g_esp + 0x2Cu, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0xACu;
	return volley;
}

/* Copies the spec fields at eax into the launcher at edx, sets its counts to 1, and clears its 4x4
   missile slot arrays and trailing state block (ending with count1*count2 at +0x298). */
void MissileLauncherInitialize(uint32_t spec, uint32_t object, uint32_t entry)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t saved_entry = 0;
	uint32_t t1 = 0, t2 = 0;

	saved_entry = entry;
	Weapon_owner(object) = MissileLauncherData_fire_mode(spec);
	Weapon_model(object) = MissileLauncherData_tube_count(spec);
	Weapon_node(object) = MissileLauncherData_per_tube(spec);
	Weapon_shell_node(object) = MissileLauncherData_tube_models(spec)[0];
	Weapon_ammo(object) = MissileLauncherData_tube_models(spec)[1];
	esi = 0u;
	MissileLauncher_tubes(object) = 1;
	MissileLauncher_per_tube(object) = 1;
	MissileLauncher_fire_mode(object) = 0;
	eax = object + 0x54u;
	ecx = object + 0x3Cu;
	ebx = 4u;
	ebp = 0x3F800000u;
	do
	{
		MEM32(ecx - 0x10u) = esi;
		MEM32(ecx) = 0xFFFFFFFFu;
		edi = 4u;
		do
		{
			MEM32(eax - 8u) = esi;
			MEM32(eax - 4u) = esi;
			MEM32(eax) = esi;
			MEM32(eax + 0xB8u) = esi;
			MEM32(eax + 0xBCu) = esi;
			MEM32(eax + 0xC0u) = ebp;
			MEM32(eax + 0x178u) = esi;
			MEM32(eax + 0x17Cu) = esi;
			MEM32(eax + 0x180u) = esi;
			t1 = edi;
			edi = t1 - 1u;
			eax += 0xCu;
		} while (t1 != 1u);
		t2 = ebx;
		ebx = t2 - 1u;
		ecx += 4u;
	} while (t2 != 1u);
	MissileLauncher_drift_time(object) = esi;
	MissileLauncher_drift_spread(object) = esi;
	MissileLauncher_launch_gap(object) = esi;
	ebx = object + 0x298u;
	x86_rep_stos32(ebx, 0u, 0x11u);
	MEM32(ebx) = (uint32_t)MissileLauncher_per_tube(object) * MissileLauncher_tubes(object);
	MEM32(saved_entry + 8u) = esi;
}

/* Maps a weapon id (bits 11..17 minus 5) through a switch to the matching
   ...MissileLauncherWeaponSpecGet and stores it at the launcher's +0x1C and +0. */
void MissileLauncherWeaponSpecLookup(uint32_t object_handle, uint32_t object)
{
	uint32_t eax = 0;

	object_handle = (((int32_t)object_handle >> 11) & 0x7Fu) - 5u;
	if (object_handle <= 9u)
	{
		switch (object_handle)
		{
		case 0:
			eax = RDFLightMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 1:
			eax = RDFHeavyMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 2:
			eax = ZenLightMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 3:
			eax = ZenHeavyMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 4:
			eax = PlayerRDFLightMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 5:
			eax = PlayerRDFHeavyMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 6:
			eax = FPAMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			Weapon_weapon_spec(object) = eax;
			return;
		case 9:
			eax = PodOfficerSledMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = eax;
			break;
		case 7:
		case 8:
			break;
		}
	}
	Weapon_weapon_spec(object) = MissileLauncher_spec_copy(object);
}

/* Computes the salvo spread from the launcher's field 0x34, its missile count at 0xC and a float read
   from the object at esi, calls WeaponFireCheck, then fires each missile through
   MissileLauncherCreateMissiles, setting the target at 0x10 and the fired flag at 0x38. */
void MissileLauncherFireMissiles(uint32_t launcher, uint32_t object, uint32_t launcher_handle, uint32_t time_ms)
{
	uint32_t eax = 0, ebp = 0, edi = 0, edx = 0, missile_volley = 0;
	uint32_t saved_time_ms = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	stack_1FFFFC = launcher_handle;
	saved_time_ms = time_ms;
	missile_volley = launcher;
	ebp = stack_1FFFFC;
	edi = 0u;
	f0 = x87_round(x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(object))) * (double)MissileVolley_cost_scale(missile_volley)) * (double)(int32_t)MissileVolley_target_count(missile_volley));
	MissileVolley_fired(missile_volley) = 0;
	stack_1FFFFC = float_to_bits((float)f0);
	edx = time_ms;
	eax = WeaponFireCheck(object, edx, MEM32(Weapon_ammo(object)), stack_1FFFFC);
	if (eax == 0u)
		return;
	if (MissileVolley_target_count(missile_volley) <= 0)
	{
		Weapon_last_shot(object) = saved_time_ms;
		MEM32(missile_volley + 0x38u) = 1u;
		return;
	}
	do
	{
		t1 = MissileLauncher_fire_mode(object);
		eax = t1;
		if (t1 == 0u || eax == 1u)
			missile_volley = MissileLauncherCreateMissiles(missile_volley, ebp, object, edi);
		edi++;
	} while ((int32_t)edi < (int32_t)MEM32(missile_volley + 0xCu));
	Weapon_last_shot(object) = saved_time_ms;
	MEM32(missile_volley + 0x38u) = 1u;
}

/* Runs the RDF and Zentraedi light and heavy missile launchers: looks up the spec and sets the launcher
   up when created, and fires a volley on message 0x3E9. */
uint32_t MissileLauncherWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, launcher_handle = 0, object_2 = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		MissileLauncherWeaponSpecLookup(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFEu)
			return 1u;
		if (id != 0x3E9u)
			return 0u;
		object_2 = object;
		launcher_handle = handle;
		MissileLauncherFireMissiles(data, object_2, launcher_handle, time);
		return 1u;
	}
	MissileLauncherInitialize(data, object, game_object_entry);
	return 1u;
}

/* Resolves object_handle via GameObjectFromHandle or uses GameObjectLastObject, then copies 0x9E dwords
   from data into the object at offset 0x20. */
uint32_t MissileLauncherSetData(uint32_t object_handle, uint32_t data)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		x86_rep_movs32(eax + 0x20u, saved_data, 0x9Eu);
		return eax;
	}
	eax = GameObjectLastObject;
	x86_rep_movs32(eax + 0x20u, data, 0x9Eu);
	return eax;
}

/* Resolves object_handle via GameObjectFromHandle or uses GameObjectLastObject, zeroes 0x11 dwords at
   offset 0x298 and sets the first to the product of MEM32(edx+0x28) and MEM32(edx+0x24). */
uint32_t MissileLauncherResetState(uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, missile_launcher = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		missile_launcher = eax;
	}
	else
		missile_launcher = GameObjectLastObject;
	esi = missile_launcher + 0x298u;
	x86_rep_stos32(esi, 0u, 0x11u);
	eax = (uint32_t)MissileLauncher_per_tube(missile_launcher) * MissileLauncher_tubes(missile_launcher);
	MEM32(esi) = eax;
	return eax;
}

/* The turret cannon shot's hit: sends the damage (0xF001) to what was hit and makes the effects for its
   surface. */
uint32_t TurretCannonWeaponShotHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon)
{
	uint16_t ebx = 0;
	uint32_t eax = 0, ebp = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, scene_hit_query = 0, turret_cannon_weapon = 0, vector3 = 0, weapon_spec = 0, y = 0;
	uint32_t saved_hit_direction = 0, saved_hit_position = 0, saved_hit = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_hit = hit;
	saved_hit_position = hit_position;
	saved_hit_direction = hit_direction;
	ebp = weapon;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		turret_cannon_weapon = eax;
	}
	else
		turret_cannon_weapon = GameObjectLastObject;
	if (turret_cannon_weapon == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = saved_hit;
	eax = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	edx = eax;
	if (edx != 0u)
	{
		x86_rep_stos32(g_esp + 0x24u, 0u, 0xAu);
		weapon_spec = Weapon_weapon_spec(turret_cannon_weapon);
		edi = MEM32(g_esp + 0x24u);
		f0 = FLOAT_AT(WeaponSpec_damage(weapon_spec));
		f1 = FLOAT_AT(TurretCannonSpec_length(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(turret_cannon_weapon))));
		f2 = x87_round(FLOAT_AT(WeaponSpec_speed(weapon_spec)) * 0.033f);
		owner = Weapon_owner(turret_cannon_weapon);
		MEM32(g_esp + 0x30u) = SceneHitQuery_hit_object(scene_hit_query);
		vector3 = saved_hit_position;
		MEM32(g_esp + 0x28u) = owner;
		MEM32(g_esp + 0x34u) = Vector3_x_BITS(vector3);
		y = Vector3_y_BITS(vector3);
		MEM32(g_esp + 0x3Cu) = Vector3_z_BITS(vector3);
		vector3 = saved_hit_direction;
		MEM32(g_esp + 0x38u) = y;
		MEM32(g_esp + 0x24u) = edi | 0x10u;
		MEMF(g_esp + 0x2Cu) = (float)x87_round(f0 / x87_round(f1 / f2));
		MEMF(g_esp + 0x40u) = (float)-(double)Vector3_x(vector3);
		MEMF(g_esp + 0x44u) = (float)-(double)Vector3_y(vector3);
		MEMF(g_esp + 0x48u) = (float)-(double)Vector3_z(vector3);
		GameObjectSendMessage(0xF001u, 0u, edx, g_esp + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2, &turret_cannon_weapon);
	}
	edi = scene_hit_query + 0x20u;
	AIAlertNearPoint(ebp, MEM32(turret_cannon_weapon + 4u), edi, float_to_bits((float)FLOAT_AT(MEM32(MEM32(turret_cannon_weapon) + 0x18u))));
	OrthonormalBasisBuildFromDirection(g_esp, scene_hit_query + 0x14u, &ignored_3, &ignored, &ebp);
	ebx = MEM16(SceneHitQuery_hit_object_VA(scene_hit_query) + 0x2u);
	if (ebx != 0xEu)
	{
		if (ebx != 0x13u)
			EffectCreateInstance(MEM32(MEM32(turret_cannon_weapon + 0x1Cu) + 0xA0u), 0u, 0xFFFFFFFFu, 0u, edi, g_esp, 0u, &ignored_3, &ignored);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 1u;
}

/* The turret cannon shot's update: aims the streak, with the target where it still is. */
uint32_t TurretCannonWeaponAimShot(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t weapon)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	esi = weapon;
	eax = MEM32(esi + 0x24u);
	g_esp = g_esp - 0x3Cu;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	SceneObjectGetAttachedTransform(MEM32(esi + 8u), MEM32(esi + 0xCu), g_esp + 0x18u, g_esp, &ignored, &ignored_2);
	ObjectHandleIsAlive(MEM32(esi + 0x28u), &eax, &ignored_2, &ignored_3);
	if (eax == 0u)
	{
		eax = vcBeamParticleSystemAimBeams(ebx, ebp, esi, edi, MEM32(esi + 0x24u), g_esp, 0u);
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	eax = WeaponComputeShotDirection(esi, MEM32(esi + 0x28u), g_esp + 0x18u, g_esp, float_to_bits((float)FLOAT_AT(MEM32(MEM32(esi + 0x1Cu) + 0x1Cu))), MEM32(esi + 0x2Cu), g_esp + 0xCu);
	if (eax == 0u)
	{
		eax = vcBeamParticleSystemAimBeams(ebx, ebp, esi, edi, MEM32(esi + 0x24u), g_esp, 0u);
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	eax = vcBeamParticleSystemAimBeams(ebx, ebp, esi, edi, MEM32(esi + 0x24u), g_esp, g_esp + 0xCu);
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Hands back a turret cannon's reload time for its owner: the value its TurretCannonSpec's owner_reload
   points at, the weapon resolved from its handle (the last object's when it is the last handle). */
uint32_t TurretCannonGetOwnerReload(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return MEM32(MEM32(MEM32(eax + 0x1Cu) + 0x34u));
	}
	return MEM32(MEM32(MEM32(GameObjectLastObject + 0x1Cu) + 0x34u));
}

/* Copies the transform from ecx into esi, resolves the object handle at ecx, and writes the resulting
   object pointer, the constant 0x1CFC1 and arg1 into the vcObject fields at 0x168, 0x16C and 0x19C
   before calling SceneObjectRebuildBounds. */
void TurretCannonWeaponInit(uint32_t data, uint32_t ebx, uint32_t ebp, uint32_t object, uint32_t weapon_handle)
{
	uint32_t eax = 0, edi = 0, entity = 0, ignored = 0, ignored_2 = 0, owner = 0, shot_object = 0, shot_object_2 = 0;
	uint32_t saved_weapon_handle = 0;

	saved_weapon_handle = weapon_handle;
	Weapon_owner(object) = WeaponStart_owner(data);
	Weapon_model(object) = WeaponStart_model(data);
	Weapon_node(object) = WeaponStart_node(data);
	Weapon_shell_node(object) = WeaponStart_shell_node(data);
	Weapon_ammo(object) = WeaponStart_ammo(data);
	shot_object = TurretCannonWeapon_shot_object(object);
	TurretCannonWeapon_shot_particle(object) = 0u;
	if (shot_object != vcObjectCacheHandle)
	{
		if (shot_object == 0u || (shot_object & ~0xFFFFFFu) != 0u)
		{
			shot_object_2 = TurretCannonWeapon_shot_object(object);
			SceneObjectRebuildBounds(shot_object_2, shot_object_2, &ebx, &ebp);
			return;
		}
		vcObjectCacheHandle = shot_object;
		eax = MEM32((shot_object & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(shot_object >> 16) + 0x6Cu));
		vcObjectCacheData = eax;
		edi = eax;
	}
	else
		edi = vcObjectCacheData;
	if (edi == 0u)
	{
		shot_object_2 = TurretCannonWeapon_shot_object(object);
		SceneObjectRebuildBounds(shot_object_2, shot_object_2, &ebx, &ebp);
		return;
	}
	owner = WeaponStart_owner(data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	MEM32(edi + 0x168u) = Entity_model(entity);
	MEM32(edi + 0x16Cu) = 0x1CFC1u;
	MEM32(edi + 0x19Cu) = saved_weapon_handle;
	shot_object_2 = TurretCannonWeapon_shot_object(object);
	SceneObjectRebuildBounds(shot_object_2, shot_object_2, &ebx, &ebp);
}

/* Selects a cannon weapon spec by the encoded turret type in arg1, creates the weapon's vcObject, and
   sets its state callbacks and fields. */
void TurretCannonCreate(uint32_t edi, uint32_t weapon_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, type_record = 0;
	uint32_t stack = 0, stack_8 = 0;
	uint32_t jump_target = 0;

	ebp = weapon_handle;
	eax = (((int32_t)ebp >> 11) & 0x7Fu) - 0x24u;
	if (eax <= 9u)
	{
		jump_target = MEM32(MEM8(eax + 0xF41F8u) * 4u + 0xF41E4u);
		switch (jump_target)
		{
		case 0x0F4058u:
			eax = ZenCruiserTurretCannonWeaponSpecGet();
			TurretCannonWeapon_type_record(edi) = eax;
			break;
		case 0x0F405Fu:
			eax = ZenCruiserTurret1CannonWeaponSpecGet();
			TurretCannonWeapon_type_record(edi) = eax;
			break;
		case 0x0F4066u:
			eax = ZenReconShipCannonWeaponSpecGet();
			TurretCannonWeapon_type_record(edi) = eax;
			break;
		case 0x0F406Du:
			eax = ARMDTurretCannonWeaponSpecGet();
			TurretCannonWeapon_type_record(edi) = eax;
			break;
		case 0x0F4075u:
			break;
		}
	}
	Weapon_weapon_spec(edi) = TurretCannonWeapon_type_record(edi);
	eax = vcObjectCreate(0x1Eu);
	TurretCannonWeapon_shot_object(edi) = eax;
	ebx = 0u;
	if (eax != vcObjectCacheHandle)
	{
		if (eax == ebx || (eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = eax;
			eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	SceneObjectSetRefCountedObject(TurretCannonWeapon_shot_object(edi), TurretCannonWeaponRecord_material(TurretCannonWeapon_type_record(edi)));
	MEM32(esi + 0xECu) = 0xD3u;
	vcBeamParticleSystemSetHitCallback(TurretCannonWeapon_shot_object(edi), TurretCannonWeaponShotHit_VA, ebp);
	MEM32(esi + 0xBCu) = ebx;
	MEM32(esi + 0xC0u) = ebx;
	MEM32(esi + 0xC4u) = ebx;
	MEM32(esi + 0x104u) = ebx;
	MEM32(esi + 0x100u) = ebx;
	MEM32(esi + 0xF0u) = 0x3F800000u;
	MEM32(esi + 0x110u) = MEM32(TurretCannonSpec_life(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(edi))));
	MEM32(esi + 0x114u) = ebx;
	MEM32(esi + 0x118u) = 0xFAu;
	MEM32(esi + 0x108u) = ebx;
	MEM32(esi + 0x10Cu) = ebx;
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x134u) = 1u;
	type_record = TurretCannonWeapon_type_record(edi);
	TurretCannonWeapon_shot_particle(edi) = ebx;
	TurretCannonWeapon_target(edi) = ebx;
	eax = TurretCannonSpec_color(TurretCannonWeaponRecord_turret_cannon_spec_VA(type_record));
	stack_8 = MEM32(eax + 4u);
	stack = MEM32(eax + 8u);
	ebx = ((((uint32_t)(uint8_t)x87_ftol(FLOAT_AT(eax)) << 8) + (uint8_t)x87_ftol(x87_float(stack_8))) << 8) + (uint8_t)x87_ftol(x87_float(stack));
	MEM32(esi + 0x138u) = ebx;
	MEMF(esi + 0x160u) = (float)FLOAT_AT(TurretCannonSpec_length(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(edi))));
	edx = TurretCannonSpec_shots(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(edi)));
	vcBeamParticleSystemSetCount(edx, TurretCannonWeapon_shot_object(edi), MEM32(edx));
	SceneObjectDeactivate(TurretCannonWeapon_shot_object(edi), &ebx, &ebp);
}

/* Spawns the cannon's muzzle effect with EffectCreateInstance, builds its orientation with
   OrthonormalBasisBuildFromDirection, and updates the weapon object's cooldown and effect fields. */
void TurretCannonWeaponFire(uint32_t esi, uint32_t edi, uint32_t entry, uint32_t time_ms)
{
	uint32_t ammo = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	uint32_t stack_4C = 0, saved_ebp = 0, stack = 0, stack_58 = 0, stack_5C = 0, saved_time_ms = 0, saved_entry = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	saved_entry = entry;
	saved_time_ms = time_ms;
	owner = Weapon_owner(esi);
	stack_5C = float_to_bits((float)x87_round(x87_round((double)(int32_t)MEM32(edi + 4u) * FLOAT_AT(edi + 0x4Cu)) * FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(esi)))));
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &ignored, &ignored_2, &ignored_3);
	eax = MEM32(edi + 0x14u);
	MEM32(edi + 0x50u) = 0u;
	if (eax != 0u)
	{
		eax = WeaponFireCheck(esi, saved_time_ms, MEM32(Weapon_ammo(esi)), stack_5C);
		if (eax != 0u)
		{
			SceneObjectGetAttachedTransform(Weapon_model(esi), Weapon_node(esi), g_esp + 0x24u, g_esp, &ignored, &ignored_2);
			eax = WeaponComputeShotDirection(esi, MEM32(edi + 0x18u), g_esp + 0x24u, g_esp, float_to_bits((float)FLOAT_AT(TurretCannonSpec_aim_angle(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(esi))))), MEM32(edi + 0x44u), g_esp + 0xCu);
			if (eax != 0u || MEM32(edi) != 0u)
			{
				ebp = edi + 8u;
				stack_58 = float_to_bits((float)FLOAT_AT(TurretCannonSpec_speed(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(esi)))));
				stack_4C = g_esp + 0xCu;
				saved_ebp = ebp;
				stack = g_esp + 0x18u;
				ebx = stack_4C;
				ecx = saved_ebp;
				eax = stack;
				t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_58));
				t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_58)) + FLOAT_AT(ecx));
				t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_58)) + FLOAT_AT(ecx + 4u));
				MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)t2;
				MEMF(eax + 4u) = (float)t3;
				eax = vcBeamParticleSystemEmitParticle(TurretCannonWeapon_shot_object(esi), g_esp, g_esp + 0x18u, float_to_bits((float)FLOAT_AT(TurretCannonSpec_shot_size(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(esi))))));
				TurretCannonWeapon_shot_particle(esi) = eax;
				OrthonormalBasisBuildFromDirection(g_esp + 0x24u, g_esp + 0xCu, &ignored, &ignored_2, &ebp);
				EffectCreateInstance(MEM32(TurretCannonWeapon_type_record(esi) + 0x9Cu), Weapon_model(esi), Weapon_node(esi), 0u, g_esp, g_esp + 0x24u, 0u, &ignored, &ignored_2);
				eax = vcObjectListGetNext(TurretCannonWeapon_type_record(esi) + 0x54u);
				vcSoundPlayAtPoint(eax, g_esp);
				ammo = Weapon_ammo(esi);
				MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - x87_float(stack_5C));
				Weapon_last_shot(esi) = saved_time_ms;
				TurretCannonWeapon_target(esi) = MEM32(edi + 0x18u);
				TurretCannonWeapon_accuracy_BITS(esi) = MEM32(edi + 0x44u);
				TurretCannonWeapon_velocity_BITS(esi)[0] = MEM32(ebp);
				TurretCannonWeapon_velocity_BITS(esi)[1] = MEM32(edi + 0xCu);
				TurretCannonWeapon_velocity_BITS(esi)[2] = MEM32(edi + 0x10u);
				MEM32(edi + 0x50u) = 1u;
				if ((Weapon_owner(esi) & 0x3F800u) == 0xC800u)
					MEM32(saved_entry + 8u) = TurretCannonWeaponAimShot_VA;
			}
		}
	}
	g_esp = g_esp + 0x48u;
}

/* Dispatches the cannon object's events: create/initialize on 0xFFFF, fire on 0x3E8, enter state on
   0xFFFA, release on 0xFFFE, and TurretCannonWeaponInit on 0xFFF9. */
uint32_t TurretCannonWeaponStateMachine(uint32_t ebx, uint32_t ebp, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t edi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, object_2 = 0, weapon_handle = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		edi = object;
		TurretCannonCreate(edi, handle);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFAu)
		{
			if (id == 0xFFFEu)
			{
				vcObjectRelease(TurretCannonWeapon_shot_object(object));
				return 1u;
			}
			if (id != 0x3E8u)
				return 0u;
			TurretCannonWeaponFire(object, data, game_object_entry, time);
			return 1u;
		}
		GameObjectEntry_update(game_object_entry) = 0u;
		GameObjectEntry_timer(game_object_entry) = -1;
		vcBeamParticleSystemStop(TurretCannonWeapon_shot_object(object));
		return 1u;
	}
	object_2 = object;
	weapon_handle = handle;
	TurretCannonWeaponInit(data, ebx, ebp, object_2, weapon_handle);
	return 1u;
}

/* A heavy cannon's shot: the effect at its muzzle, the cost taken from the ammunition, and
   WeaponShot.fired set. */
void HeavyShotWeaponFire(uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t time_ms)
{
	uint32_t ammo = 0, ammo_3 = 0, eax = 0, ebp = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0;
	double f0 = 0;

	edx = MEM32(edi + 0x44u);
	f0 = x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(esi))) * FLOAT_AT(edi + 0x4Cu));
	ebp = time_ms;
	MEM32(edi + 0x50u) = 0u;
	g_esp = g_esp - 0x3Cu;
	stack = float_to_bits((float)f0);
	ammo = Weapon_ammo(esi);
	HeavyShotWeapon_accuracy_BITS(esi) = edx;
	eax = WeaponFireCheck(esi, ebp, MEM32(ammo), stack);
	if (eax != 0u)
	{
		SceneObjectGetAttachedTransform(Weapon_model(esi), Weapon_node(esi), g_esp + 0x18u, g_esp, &ignored, &ignored_2);
		eax = WeaponComputeShotDirection(esi, MEM32(edi + 0x18u), g_esp + 0x18u, g_esp, float_to_bits((float)FLOAT_AT(HeavyCannonSpec_aim_angle(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(esi))))), HeavyShotWeapon_accuracy_BITS(esi), g_esp + 0xCu);
		if (eax != 0u || MEM32(edi) != 0u)
		{
			OrthonormalBasisBuildFromDirection(g_esp + 0x18u, g_esp + 0xCu, &ignored, &ignored_2, &ebp);
			EffectCreateInstance(MEM32(HeavyShotWeapon_type_record(esi) + 0x94u), Weapon_model(esi), Weapon_node(esi), 0u, g_esp, g_esp + 0x18u, 0u, &ignored, &ignored_2);
			vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(esi), 4u, 0u);
			ammo_3 = Weapon_ammo(esi);
			MEMF(ammo_3) = (float)x87_round(FLOAT_AT(ammo_3) - x87_float(stack));
			Weapon_last_shot(esi) = ebp;
			MEM32(edi + 0x50u) = 1u;
			ecx = MEM32(ebx + 0x10u) | 1u;
			MEM16(ebx + 0xEu) = 1u;
			MEM32(ebx + 0x10u) = ecx;
		}
	}
	g_esp = g_esp + 0x3Cu;
}

/* A heavy cannon's shot arriving: casts the ray, sends the damage (0xF001) to what it hits, and makes
   the hit's effects and sound. */
uint32_t HeavyShotWeaponShoot(uint32_t entry, uint32_t weapon)
{
	uint32_t zero = 0;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, flags = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, weapon_2 = 0, weapon_spec = 0;
	uint32_t stack_EC = 0, stack = 0, stack_104 = 0, stack_108 = 0, stack_10C = 0, stack_110 = 0, saved_entry = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0xE8u;
	saved_entry = entry;
	eax = GameObjectLastHandle;
	weapon_2 = weapon;
	owner_2 = Weapon_owner(weapon_2);
	stack_EC = GameObjectEntry_handle(entry);
	if (owner_2 != eax)
	{
		GameObjectFromHandle(owner_2, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	ebp = 0u;
	if (entity == 0u)
	{
		MEM32(saved_entry + 8u) = ebp;
		g_esp = g_esp + 0xE8u;
		return eax;
	}
	SceneObjectGetAttachedTransform(Weapon_model(weapon_2), Weapon_node(weapon_2), g_esp + 0xA0u, g_esp + 0x2Cu, &ignored_3, &ignored);
	stack = g_esp + 0x38u;
	stack_104 = MEM32(weapon_2 + 0x28u);
	stack_108 = float_to_bits((float)FLOAT_AT(MEM32(MEM32(weapon_2 + 0x1Cu) + 0x1Cu)));
	stack_10C = g_esp + 0x2Cu;
	stack_110 = g_esp + 0xA0u;
	ObjectGetTargetHandle(owner_2, entity, &eax, &ignored);
	WeaponComputeShotDirection(weapon_2, eax, stack_110, stack_10C, stack_108, stack_104, stack);
	edx = MEM32(g_esp + 0x30u);
	eax = MEM32(g_esp + 0x34u);
	MEM32(g_esp + 0x50u) = MEM32(g_esp + 0x2Cu);
	MEM32(g_esp + 0x5Cu) = MEM32(g_esp + 0x38u);
	weapon_spec = Weapon_weapon_spec(weapon_2);
	MEM32(g_esp + 0x54u) = edx;
	edx = MEM32(g_esp + 0x3Cu);
	MEM32(g_esp + 0x58u) = eax;
	eax = MEM32(g_esp + 0x40u);
	MEM32(g_esp) = ebp;
	MEM32(g_esp + 8u) = ebp;
	MEM32(g_esp + 0x60u) = edx;
	MEM32(g_esp + 0x64u) = eax;
	MEM32(g_esp + 4u) = ebp;
	MEM32(g_esp + 0xCu) = ebp;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEMF(g_esp + 0x68u) = (float)FLOAT_AT(WeaponSpec_range(weapon_spec));
	MEM32(g_esp) = Entity_model(entity);
	MEM32(g_esp + 8u) = 0xCF01u;
	zero = Entity_side(entity) + 1u == 0u;
	MEM32(g_esp + 8u) = (((zero == 0u) - 1u) & 0x40u) + 0xCF41u;
	SceneHitTreeRaycast(g_esp + 0x50u, ebp, g_esp, &eax, &ignored);
	if (eax == 0u)
	{
		stack_EC = MEM32(g_esp + 0x68u);
		MEM32(g_esp + 0x48u) = g_esp + 0x5Cu;
		MEM32(g_esp + 0x44u) = g_esp + 0x50u;
		MEM32(g_esp + 0x4Cu) = g_esp + 0x6Cu;
		ebx = MEM32(g_esp + 0x48u);
		ecx = MEM32(g_esp + 0x44u);
		eax = MEM32(g_esp + 0x4Cu);
		t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_EC));
		t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_EC)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_EC)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
		stack = g_esp + 0x6Cu;
		stack_104 = g_esp + 0xA0u;
		stack_108 = MEM32(weapon_2 + 0x20u);
	}
	else
	{
		eax = vcSceneObjectGetUser(MEM32(g_esp + 0xCu));
		edx = eax;
		if (edx != ebp)
		{
			x86_rep_stos32(g_esp + 0x78u, 0u, 0xAu);
			owner = Weapon_owner(weapon_2);
			f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(weapon_2)));
			MEM32(g_esp + 0x78u) = MEM32(g_esp + 0x78u) | 1u;
			MEM32(g_esp + 0x84u) = MEM32(g_esp + 0xCu);
			MEM32(g_esp + 0x8Cu) = MEM32(g_esp + 0x24u);
			MEM32(g_esp + 0x7Cu) = owner;
			MEM32(g_esp + 0x88u) = MEM32(g_esp + 0x20u);
			eax = MEM32(g_esp + 0x28u);
			MEMF(g_esp + 0x80u) = (float)f0;
			MEM32(g_esp + 0x90u) = eax;
			GameObjectSendMessage(0xF001u, ebp, edx, g_esp + 0x78u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2, &weapon_2);
		}
		AIAlertNearPoint(stack_EC, MEM32(weapon_2 + 4u), g_esp + 0x20u, float_to_bits((float)FLOAT_AT(MEM32(MEM32(weapon_2) + 0x18u))));
		OrthonormalBasisBuildFromDirection(g_esp + 0xC4u, g_esp + 0x14u, &ignored_3, &ignored, &ebp);
		ecx = MEM32(g_esp + 0xCu);
		eax_2 = (uint16_t)(ecx >> 16);
		if (eax_2 != 0xEu)
		{
			if (eax_2 != 0x13u)
			{
				EffectCreateInstance(MEM32(MEM32(weapon_2 + 0x1Cu) + 0x98u), ebp, 0xFFFFFFFFu, ebp, g_esp + 0x20u, g_esp + 0xC4u, ebp, &ignored_3, &ignored);
				stack = g_esp + 0x20u;
				stack_104 = g_esp + 0xA0u;
				stack_108 = MEM32(weapon_2 + 0x20u);
			}
			else
			{
				WaterBulletHitPlaySound(ecx, g_esp + 0x20u);
				stack = g_esp + 0x20u;
				stack_104 = g_esp + 0xA0u;
				stack_108 = MEM32(weapon_2 + 0x20u);
			}
		}
		else
		{
			EffectCreateInstance(0x36u, ebp, 0xFFFFFFFFu, ebp, g_esp + 0x20u, g_esp + 0xC4u, ebp, &ignored_3, &ignored);
			EffectCreateInstance(0x38u, ebp, 0xFFFFFFFFu, ebp, g_esp + 0x20u, g_esp + 0xC4u, ebp, &ignored_3, &ignored);
			stack = g_esp + 0x20u;
			stack_104 = g_esp + 0xA0u;
			stack_108 = MEM32(weapon_2 + 0x20u);
		}
	}
	SceneObjectSetTransform(stack_108, stack_104, stack);
	eax = vcObjectListGetNext(MEM32(weapon_2 + 0x1Cu) + 0x4Cu);
	vcSoundPlayAtPoint(eax, g_esp + 0x2Cu);
	game_object_entry = saved_entry;
	flags = GameObjectEntry_flags(game_object_entry);
	GameObjectEntry_update(game_object_entry) = ebp;
	GameObjectEntry_next_state(game_object_entry) = ebp;
	GameObjectEntry_flags(game_object_entry) = flags | 1u;
	g_esp = g_esp + 0xE8u;
	return game_object_entry;
}

/* Clears the flags of the scene object at esi+0x20 with vcSceneObjectChangeFlags, calls
   SceneObjectResetPointList on it, and resets the component's vtable at edi+8 and id at edi+0x18 to -1. */
void HeavyShotWeaponStartShot(uint32_t esi, uint32_t edi)
{
	uint32_t ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x30u;
	SceneObjectGetAttachedTransform(Weapon_model(esi), Weapon_node(esi), g_esp + 0xCu, g_esp, &ignored, &ignored_2);
	SceneObjectSetTransform(HeavyShotWeapon_shot_object(esi), g_esp + 0xCu, g_esp);
	vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(esi), 0u, 4u);
	SceneObjectResetPointList(HeavyShotWeapon_shot_object(esi));
	GameObjectEntry_update(edi) = HeavyShotWeaponShoot_VA;
	GameObjectEntry_timer(edi) = -1;
	g_esp = g_esp + 0x30u;
}

/* A HeavyShotWeapon's creation: picks its type's records and makes the trail its shot is drawn with. */
void HeavyShotWeaponCreate(uint32_t eax, uint32_t edi)
{
	uint32_t eax_2 = 0, ecx = 0, esi = 0, shot_object = 0, type_record = 0;
	uint32_t stack = 0, stack_8 = 0;

	eax = (((int32_t)eax >> 11) & 0x7Fu) - 0x27u;
	if (eax <= 5u)
	{
		switch (eax)
		{
		case 0:
			eax_2 = MalePowerArmorRailgunWeaponGetSpec();
			HeavyShotWeapon_type_record(edi) = eax_2;
			break;
		case 1:
			eax_2 = PodOfficerHeavyCannonWeaponGetSpec();
			HeavyShotWeapon_type_record(edi) = eax_2;
			break;
		case 3:
			eax_2 = PodOfficerHeavyCannonWeaponGetRegisteredSpec();
			HeavyShotWeapon_type_record(edi) = eax_2;
			break;
		case 4:
			eax_2 = PodOfficerSkarredHeavyCannonWeaponSpecGet();
			HeavyShotWeapon_type_record(edi) = eax_2;
			break;
		case 5:
			eax_2 = PodOfficerSledHeavyCannonWeaponSpecGet();
			HeavyShotWeapon_type_record(edi) = eax_2;
			break;
		case 2:
			break;
		}
	}
	Weapon_weapon_spec(edi) = HeavyShotWeapon_type_record(edi);
	eax_2 = vcObjectCreate(0xDu);
	type_record = HeavyShotWeapon_type_record(edi);
	HeavyShotWeapon_shot_object(edi) = eax_2;
	ecx = MEM32(type_record + 0x48u);
	if (ecx != 0u)
		vcGeometryTrailSetMaterial(ecx, eax_2, ecx);
	shot_object = HeavyShotWeapon_shot_object(edi);
	if (shot_object != vcObjectCacheHandle)
	{
		if (shot_object == 0u || (shot_object & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = shot_object;
			eax_2 = MEM32((shot_object & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(shot_object >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			esi = eax_2;
		}
	}
	else
		esi = vcObjectCacheData;
	MEM32(esi + 0xE4u) = MEM32(HeavyCannonSpec_trail_life(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(edi))));
	MEM32(esi + 0xE8u) = MEM32(HeavyCannonSpec_trail_fade(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(edi))));
	MEM32(esi + 0xECu) = 1u;
	MEM32(esi + 0xF0u) = MEM32(HeavyCannonSpec_trail_width(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(edi))));
	MEM32(esi + 0xF4u) = 0x40A00000u;
	MEM32(esi + 0xF8u) = 0u;
	MEM32(esi + 0xFCu) = 0u;
	MEM32(esi + 0x100u) = 0u;
	eax_2 = HeavyCannonSpec_color(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(edi)));
	stack_8 = MEM32(eax_2 + 4u);
	stack = MEM32(eax_2 + 8u);
	MEM32(esi + 0x118u) = (((((uint8_t)x87_ftol(FLOAT_AT(eax_2)) + 0xFF00u) << 8) + (uint8_t)x87_ftol(x87_float(stack_8))) << 8) + (uint8_t)x87_ftol(x87_float(stack));
	vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(edi), 0x12006u, 0u);
	vcGeometryTrailSetPointCount(HeavyShotWeapon_shot_object(edi), 2u);
}

/* Dispatches a scene object message (state 0, 1 or 0x7FFF plus an event code read from message) to
   HeavyShotWeaponFire, HeavyShotWeaponStartShot, HeavyShotWeaponCreate or vcObjectRelease, and stores
   values in the component at entry. */
uint32_t HeavyShotWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, edx = 0, esi = 0, game_object_entry = 0, game_object_message = 0, handle = 0, heavy_shot_weapon = 0, heavy_shot_weapon_2 = 0, id = 0;

	edx = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (edx != 0x7FFFu)
	{
		if (edx == 0u)
		{
			if (GameObjectMessage_id(game_object_message) != 0x3E8u)
				return 0u;
			esi = object;
			HeavyShotWeaponFire(game_object_entry, esi, data, time);
			return 1u;
		}
		if (edx != 1u)
			return 0u;
		id = GameObjectMessage_id(game_object_message);
		if (id != 0xFFFDu)
		{
			if (id != 0xFFFBu)
				return 0u;
			heavy_shot_weapon = object;
			HeavyShotWeaponStartShot(heavy_shot_weapon, game_object_entry);
			return 1u;
		}
		heavy_shot_weapon = object;
		edx = MEM32(HeavyCannonSpec_shot_delay(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(heavy_shot_weapon))));
		if ((int32_t)edx <= 0)
		{
			HeavyShotWeaponStartShot(heavy_shot_weapon, game_object_entry);
			return 1u;
		}
		GameObjectEntry_timer(game_object_entry) = edx;
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		HeavyShotWeaponCreate(handle, object);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			GameObjectEntry_update(game_object_entry) = 0u;
			GameObjectEntry_timer(game_object_entry) = -1;
			return 1u;
		}
		if (id != 0xFFFEu)
			return 0u;
		vcObjectRelease(HeavyShotWeapon_shot_object(object));
		return 1u;
	}
	eax = data;
	heavy_shot_weapon_2 = object;
	Weapon_owner(heavy_shot_weapon_2) = MEM32(eax);
	Weapon_model(heavy_shot_weapon_2) = MEM32(eax + 4u);
	Weapon_node(heavy_shot_weapon_2) = MEM32(eax + 8u);
	Weapon_shell_node(heavy_shot_weapon_2) = MEM32(eax + 0xCu);
	Weapon_ammo(heavy_shot_weapon_2) = MEM32(eax + 0x10u);
	GameObjectEntry_flags(game_object_entry) |= 1u;
	GameObjectEntry_next_state(game_object_entry) = 0;
	return 1u;
}

/* Resolves a projectile's impact on the game object for the handle (via GameObjectFromHandle): sends
   message 0xF001 with the impact position through GameObjectSendMessage, applies AIAlertNearPoint and
   OrthonormalBasisBuildFromDirection, then plays WaterBulletHitPlaySound and returns 1 when the surface
   value at offset 0xE of the hit object is 0x13, creates effects 0x36 and 0x38 with EffectCreateInstance
   when it is 0xE, and otherwise creates the object's own effect id with EffectCreateInstance, returning
   0 (also 0 when the handle yields no object). */
uint32_t DirectFireWeaponShotHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon)
{
	uint16_t eax_2 = 0;
	uint32_t direct_fire_weapon = 0, eax = 0, ebp = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, scene_hit_query = 0, vector3 = 0, y = 0;
	uint32_t saved_hit_direction = 0, saved_hit_position = 0, saved_hit = 0;
	double f0 = 0;

	g_esp = g_esp - 0x4Cu;
	saved_hit = hit;
	saved_hit_position = hit_position;
	saved_hit_direction = hit_direction;
	ebp = weapon;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		direct_fire_weapon = eax;
	}
	else
		direct_fire_weapon = GameObjectLastObject;
	if (direct_fire_weapon == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = saved_hit;
	eax = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	edx = eax;
	if (edx != 0u)
	{
		x86_rep_stos32(g_esp + 0x24u, 0u, 0xAu);
		owner = Weapon_owner(direct_fire_weapon);
		f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(direct_fire_weapon)));
		MEM32(g_esp + 0x30u) = SceneHitQuery_hit_object(scene_hit_query);
		vector3 = saved_hit_position;
		MEM32(g_esp + 0x28u) = owner;
		MEM32(g_esp + 0x34u) = Vector3_x_BITS(vector3);
		y = Vector3_y_BITS(vector3);
		MEM32(g_esp + 0x3Cu) = Vector3_z_BITS(vector3);
		vector3 = saved_hit_direction;
		MEM32(g_esp + 0x38u) = y;
		MEMF(g_esp + 0x2Cu) = (float)f0;
		MEMF(g_esp + 0x40u) = (float)-(double)Vector3_x(vector3);
		MEMF(g_esp + 0x44u) = (float)-(double)Vector3_y(vector3);
		MEMF(g_esp + 0x48u) = (float)-(double)Vector3_z(vector3);
		GameObjectSendMessage(0xF001u, 0u, edx, g_esp + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2, &direct_fire_weapon);
	}
	edi = scene_hit_query + 0x20u;
	AIAlertNearPoint(ebp, MEM32(direct_fire_weapon + 4u), edi, float_to_bits((float)FLOAT_AT(MEM32(MEM32(direct_fire_weapon) + 0x18u))));
	OrthonormalBasisBuildFromDirection(g_esp, scene_hit_query + 0x14u, &ignored_3, &ignored, &ebp);
	eax_2 = MEM16(SceneHitQuery_hit_object_VA(scene_hit_query) + 0x2u);
	if (eax_2 != 0xEu)
	{
		if (eax_2 != 0x13u)
		{
			EffectCreateInstance(MEM32(MEM32(direct_fire_weapon + 0x1Cu) + 0xB8u), 0u, 0xFFFFFFFFu, 0u, edi, g_esp, 0u, &ignored_3, &ignored);
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		WaterBulletHitPlaySound(SceneHitQuery_hit_object(scene_hit_query), edi);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 0u;
}

/* The direct-fire weapons' answer to a shot (message 0x3E8, its data a WeaponShot): when no burst is
   under way (emits_left under 1), the shot has a target and ready_time has passed, it takes shots times
   cost_scale times the WeaponSpec's cost off the ammo, keeps the shot's first word and accuracy (+0x34,
   +0x38) for the burst, starts it (the entry's state 1 and flag 1) and sets last_shot and the shot's
   fired; with too little ammo it sets its owner's flag 0x2000 instead (Player_Update's no-ammo click). */
void DirectFireWeaponFire(uint32_t object, uint32_t entry, uint32_t data, uint32_t time)
{
	uint32_t ammo = 0, direct_fire_weapon = 0, ebp = 0, entity = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0;
	uint32_t stack = 0;

	ebp = time;
	direct_fire_weapon = object;
	owner_2 = Weapon_owner(direct_fire_weapon);
	stack = float_to_bits((float)x87_round(x87_round((double)(int32_t)WeaponShot_shots(data) * (double)WeaponShot_cost_scale(data)) * FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(direct_fire_weapon)))));
	if (owner_2 != GameObjectLastHandle)
		GameObjectFromHandle(owner_2, &ignored, &ignored_2, &ignored_3);
	WeaponShot_fired(data) = 0u;
	if (DirectFireWeapon_emits_left(direct_fire_weapon) > 0 || (uint32_t)WeaponShot_target_count(data) == 0u || ebp < DirectFireWeapon_ready_time(direct_fire_weapon))
		return;
	if (!(x87_round(FLOAT_AT(Weapon_ammo(direct_fire_weapon)) - x87_float(stack)) >= 0.0f))
	{
		owner = Weapon_owner(direct_fire_weapon);
		if (owner == GameObjectLastHandle)
		{
			entity = GameObjectLastObject;
			Entity_flags(entity) |= 0x2000u;
			return;
		}
		GameObjectFromHandle(owner, &entity, &ignored_2, &ignored_3);
		Entity_flags(entity) |= 0x2000u;
		return;
	}
	DirectFireWeapon_fire_without_aim(direct_fire_weapon) = WeaponShot_player_trigger(data);
	DirectFireWeapon_accuracy_BITS(direct_fire_weapon) = WeaponShot_accuracy_BITS(data);
	flags = GameObjectEntry_flags(entry);
	GameObjectEntry_next_state(entry) = 1;
	GameObjectEntry_flags(entry) = flags | 1u;
	ammo = Weapon_ammo(direct_fire_weapon);
	MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - x87_float(stack));
	Weapon_last_shot(direct_fire_weapon) = ebp;
	WeaponShot_fired(data) = 1u;
}

/* A direct fire gun's emission in mode 0: one shot from the weapon's own node. */
void DirectFireWeaponShootFromNode(uint32_t emitter, uint32_t edi)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, stack_58 = 0, stack_64 = 0, stack_68 = 0, stack_6C = 0, stack_70 = 0, stack_74 = 0;
	double ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	ebp = Weapon_owner(edi);
	g_esp = g_esp - 0x48u;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	SceneObjectGetAttachedTransform(Weapon_model(edi), Weapon_node(edi), g_esp + 0x24u, g_esp, &ignored_3, &ignored);
	stack_64 = g_esp + 0xCu;
	stack_68 = DirectFireWeapon_accuracy_BITS(emitter);
	stack_6C = float_to_bits((float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter)))));
	stack_70 = g_esp;
	stack_74 = g_esp + 0x24u;
	ObjectGetTargetHandle(ebp, ebx, &eax, &ignored);
	eax = WeaponComputeShotDirection(edi, eax, stack_74, stack_70, stack_6C, stack_68, stack_64);
	if (eax != 0u || DirectFireWeapon_fire_without_aim(emitter) != 0u)
	{
		stack_58 = MEM32(WeaponSpec_speed(Weapon_weapon_spec(edi)));
		stack_4C = g_esp + 0xCu;
		stack = ebx + 0x14u;
		stack_54 = g_esp + 0x18u;
		ebx = stack_4C;
		ecx = stack;
		eax = stack_54;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_58));
		t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_58)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_58)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
		vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), g_esp, g_esp + 0x18u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
		Vector3NormalizeReturnLength(g_esp + 0xCu, g_esp + 0x18u, &ignored, &ignored64);
		OrthonormalBasisBuildFromDirection(g_esp + 0x24u, g_esp + 0xCu, &ignored_3, &ignored, &ebp);
		EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), Weapon_model(edi), Weapon_node(edi), 0u, g_esp, g_esp + 0x24u, 0u, &ignored_3, &ignored);
		eax = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
		vcSoundPlayAtPoint(eax, g_esp);
		DirectFireWeapon_fire_without_aim(emitter) = 1u;
	}
	g_esp = g_esp + 0x48u;
}

/* A direct fire gun's emission in mode 1: every barrel of the next mount. */
void DirectFireWeaponShootMount(uint32_t emitter, uint32_t weapon)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, next_mount = 0, owner = 0, weapon_2 = 0;
	uint32_t stack = 0, saved_eax = 0, stack_A0 = 0, stack_A4 = 0, stack_B4 = 0, stack_B8 = 0, stack_BC = 0, stack_C0 = 0, stack_C4 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	ecx = GameObjectLastHandle;
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	g_esp = g_esp - 0x94u;
	MEM32(g_esp + 0x38u) = owner;
	if (owner != ecx)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	next_mount = DirectFireWeapon_next_mount(emitter);
	saved_eax = eax;
	SceneObjectGetAttachedTransform(Weapon_model(weapon_2), MEM32(emitter + next_mount * 4u + 0x40u), g_esp + 0x4Cu, g_esp + 0x18u, &ignored_3, &ignored);
	stack = 0u;
	if ((int32_t)MEM32(emitter + next_mount * 4u + 0x4Cu) <= 0)
	{
		eax = DirectFireWeapon_next_mount(emitter) + 1u;
		DirectFireWeapon_next_mount(emitter) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, (uint32_t)DirectFireWeapon_mount_count(emitter));
		eax = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
		vcSoundPlayAtPoint(eax, g_esp + 0x18u);
		DirectFireWeapon_fire_without_aim(emitter) = 1u;
		g_esp = g_esp + 0x94u;
		return;
	}
	MEM32(g_esp + 0x40u) = g_esp + 0x18u;
	MEM32(g_esp + 0x48u) = g_esp + 0x4Cu;
	MEM32(g_esp + 0x34u) = g_esp + 0xCu;
	stack_A0 = emitter + next_mount * 9u * 4u + 0x54u;
	do
	{
		stack_A4 = stack_A0;
		eax = MEM32(g_esp + 0x34u);
		ebx = MEM32(g_esp + 0x48u);
		ecx = stack_A4;
		edx = MEM32(g_esp + 0x40u);
		f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
		t1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
		MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		ebx = saved_eax;
		stack_B4 = g_esp;
		stack_B8 = DirectFireWeapon_accuracy_BITS(emitter);
		stack_BC = float_to_bits((float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter)))));
		stack_C0 = g_esp + 0xCu;
		stack_C4 = g_esp + 0x4Cu;
		ObjectGetTargetHandle(MEM32(g_esp + 0x38u), ebx, &eax, &ignored);
		eax = WeaponComputeShotDirection(weapon_2, eax, stack_C4, stack_C0, stack_BC, stack_B8, stack_B4);
		if (eax == 0u && DirectFireWeapon_fire_without_aim(emitter) == 0u)
		{
			g_esp = g_esp + 0x94u;
			return;
		}
		MEM32(g_esp + 0x30u) = MEM32(MEM32(MEM32(weapon_2) + 0x14u));
		MEM32(g_esp + 0x3Cu) = g_esp;
		MEM32(g_esp + 0x44u) = ebx + 0x14u;
		stack_A4 = g_esp + 0x24u;
		ebx = MEM32(g_esp + 0x3Cu);
		ecx = MEM32(g_esp + 0x44u);
		eax = stack_A4;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x30u));
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x30u)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x30u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), g_esp + 0xCu, g_esp + 0x24u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
		Vector3NormalizeReturnLength(g_esp, g_esp + 0x24u, &ignored, &ignored64);
		OrthonormalBasisBuildFromDirection(g_esp + 0x70u, g_esp, &ignored_3, &ignored, &weapon_2);
		EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), MEM32(weapon_2 + 8u), MEM32(emitter + next_mount * 4u + 0x40u), 0u, g_esp + 0xCu, g_esp + 0x70u, 0u, &ignored_3, &ignored);
		eax = stack + 1u;
		stack = eax;
		stack_A0 = stack_A0 + 0xCu;
	} while ((int32_t)eax < (int32_t)MEM32(emitter + next_mount * 4u + 0x4Cu));
	eax = DirectFireWeapon_next_mount(emitter) + 1u;
	DirectFireWeapon_next_mount(emitter) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, (uint32_t)DirectFireWeapon_mount_count(emitter));
	eax = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
	vcSoundPlayAtPoint(eax, g_esp + 0x18u);
	DirectFireWeapon_fire_without_aim(emitter) = 1u;
	g_esp = g_esp + 0x94u;
}

/* A direct fire gun's emission in mode 2: one barrel, the mounts in turn. */
void DirectFireWeaponShootNextBarrel(uint32_t emitter, uint32_t weapon)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, next_mount = 0, owner = 0, weapon_2 = 0;
	uint32_t saved_eax = 0, stack = 0, stack_88 = 0, stack_8C = 0, stack_90 = 0, stack_A0 = 0, stack_A4 = 0, stack_A8 = 0, stack_AC = 0, stack_B0 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	g_esp = g_esp - 0x7Cu;
	stack_90 = owner;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	next_mount = DirectFireWeapon_next_mount(emitter);
	saved_eax = eax;
	SceneObjectGetAttachedTransform(Weapon_model(weapon_2), MEM32(emitter + next_mount * 4u + 0x40u), g_esp + 0x34u, g_esp + 0x24u, &ignored_3, &ignored);
	eax = next_mount * 3u + MEM32(emitter + next_mount * 4u + 0xA0u) + 7u;
	MEM32(g_esp + 0x30u) = g_esp + 0x24u;
	stack_8C = emitter + eax * 3u * 4u;
	stack_88 = g_esp + 0x34u;
	stack = g_esp + 0xCu;
	eax = stack;
	ebx = stack_88;
	ecx = stack_8C;
	edx = MEM32(g_esp + 0x30u);
	f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
	t1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
	MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = saved_eax;
	stack_A0 = g_esp;
	stack_A4 = DirectFireWeapon_accuracy_BITS(emitter);
	stack_A8 = float_to_bits((float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter)))));
	stack_AC = g_esp + 0xCu;
	stack_B0 = g_esp + 0x34u;
	ObjectGetTargetHandle(stack_90, ebx, &eax, &ignored);
	eax = WeaponComputeShotDirection(weapon_2, eax, stack_B0, stack_AC, stack_A8, stack_A4, stack_A0);
	if (eax != 0u || DirectFireWeapon_fire_without_aim(emitter) != 0u)
	{
		stack_90 = MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2)));
		stack_8C = g_esp;
		stack_88 = ebx + 0x14u;
		stack = g_esp + 0x18u;
		ebx = stack_8C;
		ecx = stack_88;
		eax = stack;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_90));
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_90)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_90)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), g_esp + 0xCu, g_esp + 0x18u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
		Vector3NormalizeReturnLength(g_esp, g_esp + 0x18u, &ignored, &ignored64);
		OrthonormalBasisBuildFromDirection(g_esp + 0x58u, g_esp, &ignored_3, &ignored, &weapon_2);
		EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), MEM32(weapon_2 + 8u), MEM32(emitter + next_mount * 4u + 0x40u), 0u, g_esp + 0xCu, g_esp + 0x58u, 0u, &ignored_3, &ignored);
		eax = MEM32(emitter + next_mount * 4u + 0xA0u) + 1u;
		MEM32(emitter + next_mount * 4u + 0xA0u) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(emitter + next_mount * 4u + 0x4Cu));
		eax = DirectFireWeapon_next_mount(emitter) + 1u;
		list = DirectFireWeapon_type_record(emitter) + 0x6Cu;
		DirectFireWeapon_next_mount(emitter) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, (uint32_t)DirectFireWeapon_mount_count(emitter));
		eax = vcObjectListGetNext(list);
		vcSoundPlayAtPoint(eax, g_esp + 0x24u);
		DirectFireWeapon_fire_without_aim(emitter) = 1u;
	}
	g_esp = g_esp + 0x7Cu;
}

/* A direct fire gun's emission in mode 3: every barrel of both mounts. */
void DirectFireWeaponShootAllBarrels(uint32_t emitter, uint32_t edi, uint32_t arg0, uint32_t weapon, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	bool L_10163B = false;
	uint32_t accuracy = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, shot_object = 0, type_record = 0, type_record_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = weapon;
	g_esp = g_esp - 0xACu;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = MEM32(g_esp + 0xBCu);
	eax = MEM32(ebp_2 + 4u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM32(g_esp + 0x54u) = eax;
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	MEM32(g_esp + 0x20u) = eax;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0xCu) = emitter + 0x54u;
	edi_2 = emitter + 0x40u;
	for (;;)
	{
		eax = MEM32(edi_2);
		if (eax != 0xFFFFFFFFu)
		{
			edx = g_esp + 0x3Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			edx = MEM32(ebp_2 + 8u);
			ecx = g_esp + 0x74u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			SceneObjectGetAttachedTransform(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored_3, &ignored);
			eax = MEM32(edi_2 + 0xCu);
			g_esp = g_esp + 0x10u;
			MEM32(g_esp + 0x1Cu) = 0u;
			if ((int32_t)eax > 0)
			{
				MEM32(g_esp + 0x5Cu) = g_esp + 0x3Cu;
				eax = MEM32(g_esp + 0xCu);
				MEM32(g_esp + 0x6Cu) = g_esp + 0x70u;
				MEM32(g_esp + 0x58u) = g_esp + 0x30u;
				MEM32(g_esp + 0x10u) = eax;
				for (;;)
				{
					MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x10u);
					eax = MEM32(g_esp + 0x58u);
					ebx_2 = MEM32(g_esp + 0x6Cu);
					ecx = MEM32(g_esp + 0x14u);
					edx = MEM32(g_esp + 0x5Cu);
					f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
					t1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
					MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
					MEMF(eax + 4u) = (float)f1;
					MEMF(eax + 8u) = (float)t1;
					type_record = DirectFireWeapon_type_record(emitter);
					accuracy = DirectFireWeapon_accuracy_BITS(emitter);
					ebx_2 = MEM32(g_esp + 0x20u);
					edx = g_esp + 0x24u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					f0 = FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(type_record)));
					edx = MEM32(g_esp + 0x58u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = accuracy;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = type_record;
					eax = g_esp + 0x3Cu;
					MEMF(g_esp) = (float)f0;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					ecx = g_esp + 0x80u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					ObjectGetTargetHandle(MEM32(g_esp), MEM32(g_esp + 4u), &eax, &ignored);
					g_esp = g_esp + 8u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2;
					eax = WeaponComputeShotDirection(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u));
					g_esp = g_esp + 0x1Cu;
					if (eax == 0u && DirectFireWeapon_fire_without_aim(emitter) == 0u)
						break;
					MEM32(g_esp + 0x64u) = MEM32(MEM32(MEM32(ebp_2) + 0x14u));
					MEM32(g_esp + 0x60u) = g_esp + 0x24u;
					MEM32(g_esp + 0x68u) = ebx_2 + 0x14u;
					MEM32(g_esp + 0x14u) = g_esp + 0x48u;
					ebx_2 = MEM32(g_esp + 0x60u);
					ecx = MEM32(g_esp + 0x68u);
					eax = MEM32(g_esp + 0x14u);
					t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x64u));
					t3 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x64u)) + FLOAT_AT(ecx));
					t4 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x64u)) + FLOAT_AT(ecx + 4u));
					MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
					MEMF(eax) = (float)t3;
					MEMF(eax + 4u) = (float)t4;
					f0 = FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))));
					shot_object = DirectFireWeapon_shot_object(emitter);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					ecx = g_esp + 0x4Cu;
					MEMF(g_esp) = (float)f0;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					edx = g_esp + 0x38u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 1u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = shot_object;
					vcBeamParticleSystemEmitParticle(MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u));
					ecx = g_esp + 0x5Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					edx = g_esp + 0x3Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					Vector3NormalizeReturnLength(MEM32(g_esp), MEM32(g_esp + 4u), &ignored, &ignored64);
					eax = g_esp + 0x40u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					ecx = g_esp + 0xB4u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					OrthonormalBasisBuildFromDirection(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_3, &ignored, &ebp_2);
					ecx = MEM32(edi_2);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					edx = g_esp + 0xBCu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					edx = MEM32(ebp_2 + 8u);
					eax = g_esp + 0x5Cu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					type_record_2 = DirectFireWeapon_type_record(emitter);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					ecx = MEM32(type_record_2 + 0xB4u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx;
					EffectCreateInstance(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u), &ignored_3, &ignored);
					eax = MEM32(g_esp + 0x5Cu);
					edx = MEM32(g_esp + 0x50u);
					ecx = MEM32(edi_2 + 0xCu);
					g_esp = g_esp + 0x40u;
					eax++;
					MEM32(g_esp + 0x1Cu) = eax;
					MEM32(g_esp + 0x10u) = edx + 0xCu;
					if ((int32_t)eax < (int32_t)ecx)
						continue;
					L_10163B = true;
					break;
				}
				if (!L_10163B)
					break;
			}
		}
		L_10163B = false;
		eax = MEM32(g_esp + 0x18u) + 1u;
		edx = MEM32(g_esp + 0xCu) + 0x24u;
		edi_2 += 4u;
		MEM32(g_esp + 0x18u) = eax;
		MEM32(g_esp + 0xCu) = edx;
		if ((int32_t)eax >= 2)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = DirectFireWeapon_type_record(emitter) + 0x6Cu;
			eax = vcObjectListGetNext(MEM32(g_esp));
			ecx = g_esp + 0x40u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			vcSoundPlayAtPoint(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp + 0xCu;
			DirectFireWeapon_fire_without_aim(emitter) = 1u;
			break;
		}
	}
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xACu;
	g_esp = g_esp + 0xCu;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
}

/* A direct fire gun's emission in mode 4: the next barrel of each mount. */
void DirectFireWeaponShootEachMount(uint32_t emitter, uint32_t weapon)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, weapon_2 = 0;
	uint32_t saved_eax = 0, stack_8C = 0, stack = 0, stack_94 = 0, stack_98 = 0, stack_A8 = 0, stack_AC = 0, stack_B0 = 0, stack_B4 = 0, stack_B8 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	ecx = GameObjectLastHandle;
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	g_esp = g_esp - 0x84u;
	MEM32(g_esp + 0x30u) = owner;
	if (owner != ecx)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ebx = 0u;
	saved_eax = eax;
	stack_8C = 0u;
	edi = emitter + 0x40u;
	do
	{
		eax = MEM32(edi);
		if (eax != 0xFFFFFFFFu)
		{
			SceneObjectGetAttachedTransform(MEM32(weapon_2 + 8u), eax, g_esp + 0x3Cu, g_esp + 0x18u, &ignored_3, &ignored);
			eax = (ebx + MEM32(edi + 0x60u) + 7u) * 3u;
			MEM32(g_esp + 0x38u) = g_esp + 0x18u;
			stack = emitter + eax * 4u;
			stack_94 = g_esp + 0x3Cu;
			stack_98 = g_esp;
			eax = stack_98;
			ebx = stack_94;
			ecx = stack;
			edx = MEM32(g_esp + 0x38u);
			f1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 4u));
			t1 = x87_round(x87_round(x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx + 8u));
			MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)))) + FLOAT_AT(edx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			ebx = saved_eax;
			stack_A8 = g_esp + 0xCu;
			stack_AC = DirectFireWeapon_accuracy_BITS(emitter);
			stack_B0 = float_to_bits((float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter)))));
			stack_B4 = g_esp;
			stack_B8 = g_esp + 0x3Cu;
			ObjectGetTargetHandle(MEM32(g_esp + 0x30u), ebx, &eax, &ignored);
			eax = WeaponComputeShotDirection(weapon_2, eax, stack_B8, stack_B4, stack_B0, stack_AC, stack_A8);
			if (eax == 0u && DirectFireWeapon_fire_without_aim(emitter) == 0u)
			{
				g_esp = g_esp + 0x84u;
				return;
			}
			MEM32(g_esp + 0x34u) = MEM32(MEM32(MEM32(weapon_2) + 0x14u));
			stack = g_esp + 0xCu;
			stack_94 = ebx + 0x14u;
			stack_98 = g_esp + 0x24u;
			ebx = stack;
			ecx = stack_94;
			eax = stack_98;
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x34u));
			t3 = x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x34u)) + FLOAT_AT(ecx));
			t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x34u)) + FLOAT_AT(ecx + 4u));
			MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)t3;
			MEMF(eax + 4u) = (float)t4;
			vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), g_esp, g_esp + 0x24u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
			Vector3NormalizeReturnLength(g_esp + 0xCu, g_esp + 0x24u, &ignored, &ignored64);
			OrthonormalBasisBuildFromDirection(g_esp + 0x60u, g_esp + 0xCu, &ignored_3, &ignored, &weapon_2);
			EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), MEM32(weapon_2 + 8u), MEM32(edi), 0u, g_esp, g_esp + 0x60u, 0u, &ignored_3, &ignored);
			eax = MEM32(edi + 0x60u) + 1u;
			ebx = stack_8C;
			MEM32(edi + 0x60u) = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, MEM32(edi + 0xCu));
		}
		edi += 4u;
		ebx += 3u;
		stack_8C = ebx;
	} while ((int32_t)ebx < 6);
	eax = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
	vcSoundPlayAtPoint(eax, g_esp + 0x18u);
	DirectFireWeapon_fire_without_aim(emitter) = 1u;
	g_esp = g_esp + 0x84u;
}

/* Advances the emitter's countdown and emission time using the object's interval and jitter fields,
   calls the mode-specific emit function, and clears the emitter's callback when it finishes. */
uint32_t DirectFireWeaponBurstUpdate(uint32_t edi, uint32_t entry, uint32_t emitter, uint32_t time)
{
	uint32_t direct_fire_weapon = 0, eax = 0, ebp = 0, ecx = 0, edi_2 = 0, edx = 0, game_object_entry = 0, type_record = 0;
	uint32_t t1 = 0;

	game_object_entry = entry;
	eax = GameObjectEntry_handle(game_object_entry);
	ebp = time;
	direct_fire_weapon = emitter;
	if (ebp < DirectFireWeapon_next_emit_time(direct_fire_weapon))
		return eax;
	ecx = DirectFireWeapon_emit_mode(direct_fire_weapon) - 1u;
	if (ecx > 3u)
		DirectFireWeaponShootFromNode(direct_fire_weapon, direct_fire_weapon);
	else
	{
		switch (ecx)
		{
		case 0:
			DirectFireWeaponShootMount(direct_fire_weapon, direct_fire_weapon);
			break;
		case 1:
			DirectFireWeaponShootNextBarrel(direct_fire_weapon, direct_fire_weapon);
			break;
		case 2:
			DirectFireWeaponShootAllBarrels(direct_fire_weapon, edi, eax, direct_fire_weapon, &game_object_entry, &ebp);
			break;
		case 3:
			DirectFireWeaponShootEachMount(direct_fire_weapon, direct_fire_weapon);
			break;
		}
	}
	edx = DirectFireWeapon_emits_left(direct_fire_weapon) - 1u;
	t1 = edx;
	type_record = DirectFireWeapon_type_record(direct_fire_weapon);
	DirectFireWeapon_emits_left(direct_fire_weapon) = edx;
	if ((int32_t)t1 <= 0)
	{
		DirectFireWeapon_ready_time(direct_fire_weapon) = MEM32(GunSpec_burst_gap(DirectFireWeaponRecord_gun_spec_VA(type_record))) + ebp;
		if ((int32_t)MEM32(GunSpec_burst_gap_random(DirectFireWeaponRecord_gun_spec_VA(type_record))) <= 0)
		{
			MEM32(game_object_entry + 8u) = 0u;
			MEM16(game_object_entry + 0xEu) = 0u;
			eax = MEM32(game_object_entry + 0x10u) | 1u;
			MEM32(game_object_entry + 0x18u) = 0xFFFFFFFFu;
			MEM32(game_object_entry + 0x10u) = eax;
			return eax;
		}
		eax = vcRandom();
		edi_2 = x86_urem64(0u, eax, MEM32(GunSpec_burst_gap_random(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon)))) + 1u);
		eax = vcRandom();
		if ((eax & 1u) != 0u)
			edi_2 = 0u - edi_2;
		DirectFireWeapon_ready_time(direct_fire_weapon) += edi_2;
		MEM32(game_object_entry + 8u) = 0u;
		MEM16(game_object_entry + 0xEu) = 0u;
		eax = MEM32(game_object_entry + 0x10u) | 1u;
		MEM32(game_object_entry + 0x18u) = 0xFFFFFFFFu;
		MEM32(game_object_entry + 0x10u) = eax;
		return eax;
	}
	DirectFireWeapon_next_emit_time(direct_fire_weapon) += MEM32(GunSpec_shot_gap(DirectFireWeaponRecord_gun_spec_VA(type_record)));
	eax = GunSpec_shot_gap_random(DirectFireWeaponRecord_gun_spec_VA(type_record));
	if ((int32_t)MEM32(eax) <= 0)
		return eax;
	eax = vcRandom();
	edi_2 = x86_urem64(0u, eax, MEM32(GunSpec_shot_gap_random(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon)))) + 1u);
	eax = vcRandom();
	if ((eax & 1u) != 0u)
		edi_2 = 0u - edi_2;
	eax = DirectFireWeapon_next_emit_time(direct_fire_weapon) + edi_2;
	DirectFireWeapon_next_emit_time(direct_fire_weapon) = eax;
	return eax;
}

/* Initializes the emitter's next emission time and count from the object's fields and sets
   DirectFireWeaponBurstUpdate as the update callback. */
void DirectFireWeaponBurstStart(uint32_t time, uint32_t entry, uint32_t emitter)
{
	uint32_t eax = 0, edi = 0, type_record = 0;

	DirectFireWeapon_next_emit_time(emitter) = time;
	type_record = DirectFireWeapon_type_record(emitter);
	DirectFireWeapon_emits_left(emitter) = MEM32(GunSpec_burst_shots(DirectFireWeaponRecord_gun_spec_VA(type_record)));
	if ((int32_t)MEM32(GunSpec_burst_shots_random(DirectFireWeaponRecord_gun_spec_VA(type_record))) <= 0)
	{
		GameObjectEntry_update(entry) = DirectFireWeaponBurstUpdate_VA;
		return;
	}
	eax = vcRandom();
	edi = x86_urem64(0u, eax, MEM32(GunSpec_burst_shots_random(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter)))) + 1u);
	eax = vcRandom();
	if ((eax & 1u) != 0u)
		edi = 0u - edi;
	DirectFireWeapon_emits_left(emitter) += edi;
	GameObjectEntry_update(entry) = DirectFireWeaponBurstUpdate_VA;
}

/* What the 16 shot weapon types do on the place message (0xFFF9, from DirectFireWeaponStateMachine):
   copies the position and orientation of the message into the object, takes from the shooter the owner
   (+0x168) and the team flags (+0x16C, +0x19C) when the vcObject is in the cache, and rebuilds the
   bounds with SceneObjectRebuildBounds. */
void DirectFireWeaponInit(uint32_t data, uint32_t shot, uint32_t entry, uint32_t shot_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, entity = 0, ignored = 0, ignored_2 = 0, owner = 0, shot_object = 0;
	uint32_t saved_shot_handle = 0;

	saved_shot_handle = shot_handle;
	Weapon_owner(shot) = WeaponStart_owner(data);
	Weapon_model(shot) = WeaponStart_model(data);
	Weapon_node(shot) = WeaponStart_node(data);
	Weapon_shell_node(shot) = WeaponStart_shell_node(data);
	Weapon_ammo(shot) = WeaponStart_ammo(data);
	shot_object = DirectFireWeapon_shot_object(shot);
	edx = vcObjectCacheHandle;
	ebp = entry;
	ebx = 0u;
	if (shot_object == edx)
	{
		edi = vcObjectCacheData;
		if (edi != ebx)
		{
			owner = WeaponStart_owner(data);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			MEM32(edi + 0x168u) = Entity_model(entity);
			if ((uint32_t)Entity_side(entity) != 0xFFFFFFFFu)
				MEM32(edi + 0x16Cu) = 0x8040u;
			else
				MEM32(edi + 0x16Cu) = 0x80u;
			eax = saved_shot_handle;
			edx = eax & 0x3F800u;
			if (edx != 0xD000u)
				MEM32(edi + 0x16Cu) = MEM32(edi + 0x16Cu) | 0x8000u;
			MEM32(edi + 0x16Cu) = MEM32(edi + 0x16Cu) | 0x4F01u;
			MEM32(edi + 0x19Cu) = eax;
		}
		SceneObjectRebuildBounds(edx, DirectFireWeapon_shot_object(shot), &ebx, &ebp);
		MEM32(shot + 0x24u) = ebx;
		DirectFireWeapon_ready_time(shot) = ebx;
		DirectFireWeapon_next_emit_time(shot) = ebx;
		DirectFireWeapon_emits_left(shot) = ebx;
		eax = MEM32(ebp + 0x10u) | 1u;
		MEM16(ebp + 0xEu) = ebx;
		MEM32(ebp + 0x10u) = eax;
		return;
	}
	if (shot_object != ebx && (shot_object & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = shot_object;
		edx = MEM32(vcClassByType(shot_object >> 16) + 0x6Cu);
		eax = MEM32((shot_object & 0xFFFFu) * 0x4Cu + edx);
		vcObjectCacheData = eax;
		edi = eax;
		if (edi != ebx)
		{
			owner = WeaponStart_owner(data);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			MEM32(edi + 0x168u) = Entity_model(entity);
			if ((uint32_t)Entity_side(entity) != 0xFFFFFFFFu)
				MEM32(edi + 0x16Cu) = 0x8040u;
			else
				MEM32(edi + 0x16Cu) = 0x80u;
			eax = saved_shot_handle;
			edx = eax & 0x3F800u;
			if (edx != 0xD000u)
				MEM32(edi + 0x16Cu) = MEM32(edi + 0x16Cu) | 0x8000u;
			MEM32(edi + 0x16Cu) = MEM32(edi + 0x16Cu) | 0x4F01u;
			MEM32(edi + 0x19Cu) = eax;
		}
	}
	SceneObjectRebuildBounds(edx, DirectFireWeapon_shot_object(shot), &ebx, &ebp);
	MEM32(shot + 0x24u) = ebx;
	DirectFireWeapon_ready_time(shot) = ebx;
	DirectFireWeapon_next_emit_time(shot) = ebx;
	DirectFireWeapon_emits_left(shot) = ebx;
	eax = MEM32(ebp + 0x10u) | 1u;
	MEM16(ebp + 0xEu) = ebx;
	MEM32(ebp + 0x10u) = eax;
}

/* A DirectFireWeapon's creation: picks its type's records by the type number in its handle and makes the
   vcBeamParticleSystem its shots are drawn with. */
void DirectFireWeaponCreate(uint32_t edi, uint32_t type_code)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, esi = 0, shot_object = 0, shot_object_3 = 0, type_record = 0;
	uint32_t stack = 0, stack_8 = 0, saved_type_code = 0;

	saved_type_code = type_code;
	eax = (((int32_t)type_code >> 11) & 0x7Fu) - 0xFu;
	if (eax <= 0x14u)
	{
		switch (eax)
		{
		case 0:
			eax = PodParticleCannonWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 1:
			eax = PodAutoCannonWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 2:
			eax = ZenWarriorLitePulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 3:
			eax = ZenWarriorHeavyChaingunWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 4:
			eax = ZenWarriorScavengerPulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 5:
			eax = ZenWarriorNoArmourPulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 6:
			eax = FighterPodGunWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 7:
			eax = MalePowerArmorImpactCannonWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 20:
			eax = MalePowerArmorPulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 10:
			eax = FPAAutoCannonWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 11:
			eax = FPATriBarrelLaserWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 12:
			eax = ExcaliburMachineGunWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 13:
			eax = GladiatorMachineGunWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 14:
			eax = MacIIArmWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 15:
			eax = RaiderXMachineGunWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 16:
			eax = PodOfficerArmCannonWeaponSpecGet();
			DirectFireWeapon_type_record(edi) = eax;
			break;
		case 8:
		case 9:
		case 17:
		case 18:
		case 19:
			break;
		}
	}
	Weapon_weapon_spec(edi) = DirectFireWeapon_type_record(edi);
	eax = vcObjectCreate(0x1Eu);
	type_record = DirectFireWeapon_type_record(edi);
	DirectFireWeapon_shot_object(edi) = eax;
	SceneObjectSetRefCountedObject(eax, DirectFireWeaponRecord_material(type_record));
	shot_object = DirectFireWeapon_shot_object(edi);
	ebx = 0u;
	if (shot_object != vcObjectCacheHandle)
	{
		if (shot_object == ebx || (shot_object & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = shot_object;
			eax = MEM32((shot_object & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(shot_object >> 16) + 0x6Cu));
			vcObjectCacheData = eax;
			esi = eax;
		}
	}
	else
		esi = vcObjectCacheData;
	MEM32(esi + 0xECu) = 0x93u;
	MEM32(esi + 0xBCu) = ebx;
	MEM32(esi + 0xC0u) = ebx;
	MEM32(esi + 0xC4u) = ebx;
	MEM32(esi + 0x104u) = ebx;
	MEM32(esi + 0x100u) = ebx;
	MEM32(esi + 0xF0u) = 0x3F800000u;
	MEM32(esi + 0x110u) = MEM32(GunSpec_life(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(edi))));
	MEM32(esi + 0x158u) = 1u;
	MEM32(esi + 0x15Cu) = 1u;
	MEM32(esi + 0x134u) = 1u;
	MEM32(esi + 0x114u) = ebx;
	MEM32(esi + 0x118u) = 0xFAu;
	MEM32(esi + 0x108u) = ebx;
	MEM32(esi + 0x10Cu) = ebx;
	eax = GunSpec_color(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(edi)));
	stack_8 = MEM32(eax + 4u);
	stack = MEM32(eax + 8u);
	ebp = (((((uint8_t)x87_ftol(FLOAT_AT(eax)) + 0xFF00u) << 8) + (uint8_t)x87_ftol(x87_float(stack_8))) << 8) + (uint8_t)x87_ftol(x87_float(stack));
	MEM32(esi + 0x138u) = ebp;
	MEM32(esi + 0x160u) = MEM32(GunSpec_length(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(edi))));
	shot_object_3 = DirectFireWeapon_shot_object(edi);
	vcBeamParticleSystemSetCount(shot_object_3, shot_object_3, MEM32(GunSpec_shots(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(edi)))));
	SceneObjectDeactivate(DirectFireWeapon_shot_object(edi), &ebx, &ebp);
	vcSceneObjectChangeFlags(DirectFireWeapon_shot_object(edi), ebx, 4u);
	vcBeamParticleSystemSetHitCallback(DirectFireWeapon_shot_object(edi), DirectFireWeaponShotHit_VA, saved_type_code);
}

/* The state machine the sixteen direct-fire weapons share (the machine guns, pulse rifles, auto cannons
   and particle cannon of the Pods, Zen warriors, power armours and FPA): 0xFFFF creates the scene object
   (DirectFireWeaponCreate), 0xFFF9 places it (DirectFireWeaponInit), 0xFFFE releases it, 0xFFFA enters
   the state, and a shot (0x3E8) damages the target at once (DirectFireWeaponFire) with no projectile;
   message 1/0xFFFD starts its effect emitter. */
uint32_t DirectFireWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t direct_fire_weapon = 0, edi = 0, edx = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, shot = 0, shot_object = 0;
	uint32_t saved_object = 0;

	saved_object = object;
	edx = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (edx != 0x7FFFu)
	{
		if (edx != 0u)
		{
			if (edx != 1u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
				return 0u;
			DirectFireWeaponBurstStart(time, game_object_entry, object);
			return 1u;
		}
		if (GameObjectMessage_id(game_object_message) != 0x3E8u)
			return 0u;
		DirectFireWeaponFire(saved_object, game_object_entry, data, time);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		edi = object;
		DirectFireWeaponCreate(edi, handle);
		return 1u;
	}
	if (id != 0xFFF9u)
	{
		if (id != 0xFFFAu)
		{
			if (id != 0xFFFEu)
				return 0u;
			vcObjectRelease(DirectFireWeapon_shot_object(object));
			return 1u;
		}
		direct_fire_weapon = object;
		shot_object = DirectFireWeapon_shot_object(direct_fire_weapon);
		DirectFireWeapon_emits_left(direct_fire_weapon) = 0;
		vcBeamParticleSystemStop(shot_object);
		return 1u;
	}
	shot = object;
	DirectFireWeaponInit(data, shot, game_object_entry, handle);
	return 1u;
}

void EntityComputeLeadPoint_entry(void)
{
	g_eax = EntityComputeLeadPoint(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void WeaponComputeInterceptAimPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WeaponComputeInterceptAimPoint(g_eax, g_ecx, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeaponFamilyStartup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WeaponFamilyStartup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeaponFamilyShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WeaponFamilyShutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeaponFamilyRegister_entry(void)
{
	WeaponFamilyRegister();
	g_esp += 4u;
}

void WeaponTypesShutdown_entry(void)
{
	WeaponTypesShutdown();
	g_esp += 4u;
}

void WeaponCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WeaponCreate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeaponFireMissiles_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	WeaponFireMissiles(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), &eax_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void WeaponFireCheck_entry(void)
{
	g_eax = WeaponFireCheck(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void WaterBulletHitPlaySound_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WaterBulletHitPlaySound(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeaponFire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	WeaponFire(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void WeaponComputeShotDirection_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = WeaponComputeShotDirection(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WeaponHitTriggerRetarget_entry(void)
{
	WeaponHitTriggerRetarget(g_esi, g_edi, ARG32(1));
	g_esp += 4u;
}

void WeaponHitTriggerInit_entry(void)
{
	WeaponHitTriggerInit(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void WeaponHitTriggerTargetListAdd_entry(void)
{
	WeaponHitTriggerTargetListAdd(g_eax, ARG32(0));
	g_esp += 4u;
}

void PodOfficerSledHeavyCannonWeaponSpecGet_entry(void)
{
	g_eax = PodOfficerSledHeavyCannonWeaponSpecGet();
	g_esp += 4u;
}

void PodOfficerSledHeavyCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerSledHeavyCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerSledHeavyCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerSledHeavyCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerSledHeavyCannonWeapon_Register_entry(void)
{
	PodOfficerSledHeavyCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PodOfficerSkarredHeavyCannonWeaponSpecGet_entry(void)
{
	g_eax = PodOfficerSkarredHeavyCannonWeaponSpecGet();
	g_esp += 4u;
}

void PodOfficerSkarredHeavyCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerSkarredHeavyCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerSkarredHeavyCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerSkarredHeavyCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerSkarredHeavyCannonWeapon_Register_entry(void)
{
	PodOfficerSkarredHeavyCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PodOfficerHeavyCannonWeaponGetRegisteredSpec_entry(void)
{
	g_eax = PodOfficerHeavyCannonWeaponGetRegisteredSpec();
	g_esp += 4u;
}

void MalePowerArmorSniperWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorSniperWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorSniperWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorSniperWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorSniperWeapon_Register_entry(void)
{
	MalePowerArmorSniperWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PodOfficerHeavyCannonWeaponGetSpec_entry(void)
{
	g_eax = PodOfficerHeavyCannonWeaponGetSpec();
	g_esp += 4u;
}

void PodOfficerHeavyCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerHeavyCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerHeavyCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerHeavyCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerHeavyCannonWeapon_Register_entry(void)
{
	PodOfficerHeavyCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void MalePowerArmorRailgunWeaponGetSpec_entry(void)
{
	g_eax = MalePowerArmorRailgunWeaponGetSpec();
	g_esp += 4u;
}

void MalePowerArmorRailgunWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorRailgunWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorRailgunWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorRailgunWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorRailgunWeapon_Register_entry(void)
{
	MalePowerArmorRailgunWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void MacIICannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MacIICannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MacIICannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeapon_SetTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MacIICannonWeapon_SetTarget(g_ecx, g_ebx, g_ebp, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeapon_Create_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MacIICannonWeapon_Create(g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeapon_Fire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MacIICannonWeapon_Fire(g_esi, g_edi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeapon_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MacIICannonWeapon_StateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeapon_Register_entry(void)
{
	MacIICannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void SumoPackWeaponGetSpec_entry(void)
{
	g_eax = SumoPackWeaponGetSpec();
	g_esp += 4u;
}

void SumoPackWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SumoPackWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SumoPackWeaponFindModelNodes_entry(void)
{
	SumoPackWeaponFindModelNodes(ARG32(0));
	g_esp += 4u;
}

void SumoPackWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SumoPackWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SumoPackWeapon_Register_entry(void)
{
	SumoPackWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void SuperVeritechPackWeaponGetSpec_entry(void)
{
	g_eax = SuperVeritechPackWeaponGetSpec();
	g_esp += 4u;
}

void SuperVeritechPackWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SuperVeritechPackWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SuperVeritechPackWeaponFindModelNodes_entry(void)
{
	SuperVeritechPackWeaponFindModelNodes(ARG32(0));
	g_esp += 4u;
}

void SuperVeritechPackWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SuperVeritechPackWeapon_Startup(g_ebx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SuperVeritechPackWeapon_Register_entry(void)
{
	SuperVeritechPackWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ArmourPackWeaponCreateThrusts_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponCreateThrusts(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponDestroyThrusts_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponDestroyThrusts(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponSetThrustBoost_entry(void)
{
	ArmourPackWeaponSetThrustBoost(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SumoPackWeaponFireMissiles_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SumoPackWeaponFireMissiles(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponAttachSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ArmourPackWeaponAttachSceneObject(g_ebx, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ArmourPackWeaponCreate(g_eax, g_ecx, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponCreatePieces_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ArmourPackWeaponCreatePieces(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponClear(g_ebx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponSetVisible(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponSetPiecesUsed_entry(void)
{
	ArmourPackWeaponSetPiecesUsed(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SuperVeritechPackWeaponFireGuardian_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SuperVeritechPackWeaponFireGuardian(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SuperVeritechPackWeaponFireFighter_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SuperVeritechPackWeaponFireFighter(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponUpdateEjected_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponUpdateEjected(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponEject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponEject(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponStateMachine(g_ebx, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerArmCannonWeaponSpecGet_entry(void)
{
	g_eax = PodOfficerArmCannonWeaponSpecGet();
	g_esp += 4u;
}

void PodOfficerArmCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerArmCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerArmCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerArmCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerArmCannonWeapon_Register_entry(void)
{
	PodOfficerArmCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void RaiderXMachineGunWeaponSpecGet_entry(void)
{
	g_eax = RaiderXMachineGunWeaponSpecGet();
	g_esp += 4u;
}

void RaiderXMachineGunWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RaiderXMachineGunWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RaiderXMachineGunWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RaiderXMachineGunWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RaiderXMachineGunWeapon_Register_entry(void)
{
	RaiderXMachineGunWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void MacIIArmWeaponSpecGet_entry(void)
{
	g_eax = MacIIArmWeaponSpecGet();
	g_esp += 4u;
}

void MacIIArmWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MacIIArmWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIIArmWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MacIIArmWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIIArmWeapon_Register_entry(void)
{
	MacIIArmWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void GladiatorMachineGunWeaponSpecGet_entry(void)
{
	g_eax = GladiatorMachineGunWeaponSpecGet();
	g_esp += 4u;
}

void GladiatorMachineGunWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GladiatorMachineGunWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GladiatorMachineGunWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GladiatorMachineGunWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GladiatorMachineGunWeapon_Register_entry(void)
{
	GladiatorMachineGunWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ExcaliburMachineGunWeaponSpecGet_entry(void)
{
	g_eax = ExcaliburMachineGunWeaponSpecGet();
	g_esp += 4u;
}

void ExcaliburMachineGunWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ExcaliburMachineGunWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ExcaliburMachineGunWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ExcaliburMachineGunWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ExcaliburMachineGunWeapon_Register_entry(void)
{
	ExcaliburMachineGunWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FPATriBarrelLaserWeaponSpecGet_entry(void)
{
	g_eax = FPATriBarrelLaserWeaponSpecGet();
	g_esp += 4u;
}

void FPATriBarrelLaserWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPATriBarrelLaserWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPATriBarrelLaserWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPATriBarrelLaserWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPATriBarrelLaserWeapon_Register_entry(void)
{
	FPATriBarrelLaserWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FPAAutoCannonWeaponSpecGet_entry(void)
{
	g_eax = FPAAutoCannonWeaponSpecGet();
	g_esp += 4u;
}

void FPAAutoCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAAutoCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAAutoCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAAutoCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAAutoCannonWeapon_Register_entry(void)
{
	FPAAutoCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void MalePowerArmorPulseRifleWeaponSpecGet_entry(void)
{
	g_eax = MalePowerArmorPulseRifleWeaponSpecGet();
	g_esp += 4u;
}

void MalePowerArmorPulseRifleWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorPulseRifleWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorPulseRifleWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorPulseRifleWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorPulseRifleWeapon_Register_entry(void)
{
	MalePowerArmorPulseRifleWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void MalePowerArmorImpactCannonWeaponSpecGet_entry(void)
{
	g_eax = MalePowerArmorImpactCannonWeaponSpecGet();
	g_esp += 4u;
}

void MalePowerArmorImpactCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorImpactCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorImpactCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MalePowerArmorImpactCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MalePowerArmorImpactCannonWeapon_Register_entry(void)
{
	MalePowerArmorImpactCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FighterPodGunWeaponSpecGet_entry(void)
{
	g_eax = FighterPodGunWeaponSpecGet();
	g_esp += 4u;
}

void FighterPodGunWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FighterPodGunWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FighterPodGunWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FighterPodGunWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FighterPodGunWeapon_Register_entry(void)
{
	FighterPodGunWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenWarriorNoArmourPulseRifleWeaponSpecGet_entry(void)
{
	g_eax = ZenWarriorNoArmourPulseRifleWeaponSpecGet();
	g_esp += 4u;
}

void ZenWarriorNoArmourPulseRifleWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorNoArmourPulseRifleWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorNoArmourPulseRifleWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorNoArmourPulseRifleWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorNoArmourPulseRifleWeapon_Register_entry(void)
{
	ZenWarriorNoArmourPulseRifleWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenWarriorScavengerPulseRifleWeaponSpecGet_entry(void)
{
	g_eax = ZenWarriorScavengerPulseRifleWeaponSpecGet();
	g_esp += 4u;
}

void ZenWarriorScavengerPulseRifleWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorScavengerPulseRifleWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorScavengerPulseRifleWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorScavengerPulseRifleWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorScavengerPulseRifleWeapon_Register_entry(void)
{
	ZenWarriorScavengerPulseRifleWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenWarriorHeavyChaingunWeaponSpecGet_entry(void)
{
	g_eax = ZenWarriorHeavyChaingunWeaponSpecGet();
	g_esp += 4u;
}

void ZenWarriorHeavyChaingunWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorHeavyChaingunWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorHeavyChaingunWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorHeavyChaingunWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorHeavyChaingunWeapon_Register_entry(void)
{
	ZenWarriorHeavyChaingunWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenWarriorLitePulseRifleWeaponSpecGet_entry(void)
{
	g_eax = ZenWarriorLitePulseRifleWeaponSpecGet();
	g_esp += 4u;
}

void ZenWarriorLitePulseRifleWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorLitePulseRifleWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorLitePulseRifleWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenWarriorLitePulseRifleWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenWarriorLitePulseRifleWeapon_Register_entry(void)
{
	ZenWarriorLitePulseRifleWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PodAutoCannonWeaponSpecGet_entry(void)
{
	g_eax = PodAutoCannonWeaponSpecGet();
	g_esp += 4u;
}

void PodAutoCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodAutoCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodAutoCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodAutoCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodAutoCannonWeapon_Register_entry(void)
{
	PodAutoCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PodParticleCannonWeaponSpecGet_entry(void)
{
	g_eax = PodParticleCannonWeaponSpecGet();
	g_esp += 4u;
}

void PodParticleCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodParticleCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodParticleCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodParticleCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodParticleCannonWeapon_Register_entry(void)
{
	PodParticleCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PodOfficerSledMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = PodOfficerSledMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void PodOfficerSledMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerSledMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerSledMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PodOfficerSledMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PodOfficerSledMissileLauncherWeapon_Register_entry(void)
{
	PodOfficerSledMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FPAMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = FPAMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void FPAMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAMissileLauncherWeapon_Register_entry(void)
{
	FPAMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PlayerRDFHeavyMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = PlayerRDFHeavyMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void PlayerRDFHeavyMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRDFHeavyMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRDFHeavyMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRDFHeavyMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRDFHeavyMissileLauncherWeapon_Register_entry(void)
{
	PlayerRDFHeavyMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void PlayerRDFLightMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = PlayerRDFLightMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void PlayerRDFLightMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRDFLightMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRDFLightMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRDFLightMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRDFLightMissileLauncherWeapon_Register_entry(void)
{
	PlayerRDFLightMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenHeavyMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = ZenHeavyMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void ZenHeavyMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenHeavyMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenHeavyMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenHeavyMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenHeavyMissileLauncherWeapon_Register_entry(void)
{
	ZenHeavyMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenLightMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = ZenLightMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void ZenLightMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenLightMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenLightMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenLightMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenLightMissileLauncherWeapon_Register_entry(void)
{
	ZenLightMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void RDFHeavyMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = RDFHeavyMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void RDFHeavyMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFHeavyMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFHeavyMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFHeavyMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFHeavyMissileLauncherWeapon_Register_entry(void)
{
	RDFHeavyMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void RDFLightMissileLauncherWeaponSpecGet_entry(void)
{
	g_eax = RDFLightMissileLauncherWeaponSpecGet();
	g_esp += 4u;
}

void RDFLightMissileLauncherWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFLightMissileLauncherWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFLightMissileLauncherWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = RDFLightMissileLauncherWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void RDFLightMissileLauncherWeapon_Register_entry(void)
{
	RDFLightMissileLauncherWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FlareWeaponFire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FlareWeaponFire(g_ebx, g_esi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FlareWeapon_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FlareWeapon_StateMachine(ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FlareWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FlareWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FlareWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FlareWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FlareWeapon_Register_entry(void)
{
	FlareWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ARMDTurretCannonWeaponSpecGet_entry(void)
{
	g_eax = ARMDTurretCannonWeaponSpecGet();
	g_esp += 4u;
}

void ARMDTurretCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ARMDTurretCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ARMDTurretCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ARMDTurretCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ARMDTurretCannonWeapon_Register_entry(void)
{
	ARMDTurretCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenReconShipCannonWeaponSpecGet_entry(void)
{
	g_eax = ZenReconShipCannonWeaponSpecGet();
	g_esp += 4u;
}

void ZenReconShipCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenReconShipCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenReconShipCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenReconShipCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenReconShipCannonWeapon_Register_entry(void)
{
	ZenReconShipCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenCruiserTurret1CannonWeaponSpecGet_entry(void)
{
	g_eax = ZenCruiserTurret1CannonWeaponSpecGet();
	g_esp += 4u;
}

void ZenCruiserTurret1CannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurret1CannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurret1CannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurret1CannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurret1CannonWeapon_Register_entry(void)
{
	ZenCruiserTurret1CannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void ZenCruiserTurretCannonWeaponSpecGet_entry(void)
{
	g_eax = ZenCruiserTurretCannonWeaponSpecGet();
	g_esp += 4u;
}

void ZenCruiserTurretCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurretCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurretCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCruiserTurretCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCruiserTurretCannonWeapon_Register_entry(void)
{
	ZenCruiserTurretCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FPAPairedAutoCannonWeaponSpecGet_entry(void)
{
	g_eax = FPAPairedAutoCannonWeaponSpecGet();
	g_esp += 4u;
}

void FPAPairedAutoCannonWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAPairedAutoCannonWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAPairedAutoCannonWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAPairedAutoCannonWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAPairedAutoCannonWeapon_Register_entry(void)
{
	FPAPairedAutoCannonWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void FPAPairedTriBarrelLaserWeaponSpecGet_entry(void)
{
	g_eax = FPAPairedTriBarrelLaserWeaponSpecGet();
	g_esp += 4u;
}

void FPAPairedTriBarrelLaserWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAPairedTriBarrelLaserWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAPairedTriBarrelLaserWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FPAPairedTriBarrelLaserWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FPAPairedTriBarrelLaserWeapon_Register_entry(void)
{
	FPAPairedTriBarrelLaserWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void GU11FighterGunPodWeaponSpecGet_entry(void)
{
	g_eax = GU11FighterGunPodWeaponSpecGet();
	g_esp += 4u;
}

void GU11FighterGunPodWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11FighterGunPodWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11FighterGunPodWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11FighterGunPodWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11FighterGunPodWeapon_Register_entry(void)
{
	GU11FighterGunPodWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void GU11SniperGunPodWeaponSpecGet_entry(void)
{
	g_eax = GU11SniperGunPodWeaponSpecGet();
	g_esp += 4u;
}

void GU11SniperGunPodWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11SniperGunPodWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11SniperGunPodWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11SniperGunPodWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11SniperGunPodWeapon_Register_entry(void)
{
	GU11SniperGunPodWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void GU11AntiMissileGunPodWeaponSpecGet_entry(void)
{
	g_eax = GU11AntiMissileGunPodWeaponSpecGet();
	g_esp += 4u;
}

void GU11AntiMissileGunPodWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11AntiMissileGunPodWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11AntiMissileGunPodWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11AntiMissileGunPodWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11AntiMissileGunPodWeapon_Register_entry(void)
{
	GU11AntiMissileGunPodWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void GU11GunPodWeaponSpecGet_entry(void)
{
	g_eax = GU11GunPodWeaponSpecGet();
	g_esp += 4u;
}

void GU11GunPodWeapon_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11GunPodWeapon_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11GunPodWeapon_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GU11GunPodWeapon_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GU11GunPodWeapon_Register_entry(void)
{
	GU11GunPodWeapon_Register(ARG32(0));
	g_esp += 4u;
}

void GunHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunHit(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunPodWeaponFire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunPodWeaponFire(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SniperHit(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SniperGunPodWeaponFire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SniperGunPodWeaponFire(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunPodWeaponInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GunPodWeaponInit(g_ecx, g_ebx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunPodWeaponCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GunPodWeaponCreate(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GunPodWeapon_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GunPodWeapon_StateMachine(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLauncherCreateMissile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileLauncherCreateMissile(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLauncherCreateMissiles_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ebx = MissileLauncherCreateMissiles(g_ebx, ARG32(0), ARG32(1), ARG32(2));
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLauncherInitialize_entry(void)
{
	MissileLauncherInitialize(g_eax, g_edx, ARG32(0));
	g_esp += 4u;
}

void MissileLauncherWeaponSpecLookup_entry(void)
{
	MissileLauncherWeaponSpecLookup(g_eax, g_esi);
	g_esp += 4u;
}

void MissileLauncherFireMissiles_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileLauncherFireMissiles(g_eax, g_esi, ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLauncherWeaponStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissileLauncherWeaponStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissileLauncherSetData_entry(void)
{
	g_eax = MissileLauncherSetData(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MissileLauncherResetState_entry(void)
{
	g_eax = MissileLauncherResetState(ARG32(0));
	g_esp += 4u;
}

void TurretCannonWeaponShotHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurretCannonWeaponShotHit(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurretCannonWeaponAimShot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurretCannonWeaponAimShot(g_ebx, g_ebp, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurretCannonGetOwnerReload_entry(void)
{
	g_eax = TurretCannonGetOwnerReload(ARG32(0));
	g_esp += 4u;
}

void TurretCannonWeaponInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TurretCannonWeaponInit(g_ecx, g_ebx, g_ebp, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurretCannonCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TurretCannonCreate(g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurretCannonWeaponFire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	TurretCannonWeaponFire(g_esi, g_edi, ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TurretCannonWeaponStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TurretCannonWeaponStateMachine(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyShotWeaponFire_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HeavyShotWeaponFire(g_ebx, g_esi, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyShotWeaponShoot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HeavyShotWeaponShoot(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyShotWeaponStartShot_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HeavyShotWeaponStartShot(g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyShotWeaponCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	HeavyShotWeaponCreate(g_eax, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void HeavyShotWeaponStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = HeavyShotWeaponStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponShotHit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DirectFireWeaponShotHit(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponFire_entry(void)
{
	DirectFireWeaponFire(g_eax, g_ebx, g_edi, ARG32(1));
	g_esp += 4u;
}

void DirectFireWeaponShootFromNode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponShootFromNode(g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponShootMount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponShootMount(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponShootNextBarrel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponShootNextBarrel(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponShootAllBarrels_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	DirectFireWeaponShootAllBarrels(g_esi, g_edi, ARG32(0), ARG32(1), &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void DirectFireWeaponShootEachMount_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponShootEachMount(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponBurstUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DirectFireWeaponBurstUpdate(g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponBurstStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponBurstStart(g_eax, g_ebx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponInit(g_ecx, g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponCreate(g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DirectFireWeaponStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DirectFireWeaponStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
