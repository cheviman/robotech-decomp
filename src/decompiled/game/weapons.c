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
	uint16_t compare_status = 0;
	uint32_t entity = 0, frame = 0, relative_position = 0, relative_position_2 = 0, relative_position_3 = 0, relative_velocity = 0, relative_velocity_2 = 0, relative_velocity_3 = 0, target_point = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, velocity = 0;
	float stack_1C = 0, stack = 0, stack_1FFFF4 = 0, stack_1FFFF8 = 0;
	double f0 = 0, f1 = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	entity = target;
	velocity = entity + 0x14u;
	vector3_2 = shooter_velocity;
	relative_velocity_3 = frame;
	y = x87_round((double)Vector3_y(velocity) - (double)Vector3_y(vector3_2));
	t1 = x87_round((double)Vector3_z(velocity) - (double)Vector3_z(vector3_2));
	Vector3_x(relative_velocity_3) = (float)x87_round((double)Vector3_x(velocity) - (double)Vector3_x(vector3_2));
	Vector3_y(relative_velocity_3) = (float)y;
	Vector3_z(relative_velocity_3) = (float)t1;
	target_point = entity + 0xB8u;
	vector3 = target_point;
	vector3_2 = shooter_position;
	relative_position_3 = frame + 0xCu;
	y = x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2));
	t2 = x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2));
	Vector3_x(relative_position_3) = (float)x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2));
	Vector3_y(relative_position_3) = (float)y;
	Vector3_z(relative_position_3) = (float)t2;
	relative_velocity = frame;
	relative_velocity_2 = frame;
	stack_1FFFF8 = (float)x87_round((float)x87_round(x87_round((double)Vector3_z(relative_velocity) * (double)Vector3_z(relative_velocity_2)) + x87_round(x87_round((double)Vector3_y(relative_velocity) * (double)Vector3_y(relative_velocity_2)) + x87_round((double)Vector3_x(relative_velocity) * (double)Vector3_x(relative_velocity_2)))) - x87_round(x87_float(speed) * x87_float(speed)));
	relative_position = frame + 0xCu;
	relative_velocity_2 = frame;
	f0 = (float)x87_round(x87_round((double)Vector3_z(relative_position) * (double)Vector3_z(relative_velocity_2)) + x87_round(x87_round((double)Vector3_y(relative_position) * (double)Vector3_y(relative_velocity_2)) + x87_round((double)Vector3_x(relative_position) * (double)Vector3_x(relative_velocity_2))));
	stack_1FFFF4 = (float)x87_round(f0 + f0);
	relative_position = frame + 0xCu;
	relative_position_2 = frame + 0xCu;
	stack = (float)x87_round(x87_round((double)Vector3_z(relative_position) * (double)Vector3_z(relative_position_2)) + x87_round(x87_round((double)Vector3_y(relative_position) * (double)Vector3_y(relative_position_2)) + x87_round((double)Vector3_x(relative_position) * (double)Vector3_x(relative_position_2))));
	if (!(fabs(stack_1FFFF8) < 0.0001f))
	{
		f0 = x87_round(x87_round((double)stack_1FFFF4 * stack_1FFFF4) - x87_round(x87_round((double)stack * stack_1FFFF8) * 4.0));
		stack_1C = (float)f0;
		if (!(f0 >= 0.0f))
		{
			vector3_3 = aim_point;
			Vector3_x(vector3_3) = Vector3_x(target_point);
			Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
			Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
			g_esp = g_esp + 0x18u;
			return vector3_3;
		}
		f0 = stack_1FFFF8;
		f0 = x87_round(1.0 / x87_round(f0 + f0));
		f1 = x87_round(sqrt(stack_1C));
		stack_1FFFF8 = (float)x87_round(x87_round(f1 - stack_1FFFF4) * f0);
		f0 = x87_round(f0 * x87_round(-stack_1FFFF4 - f1));
		compare_status = (uint16_t)x87_status(f0, 0.0f, 1u);
		if (!(stack_1FFFF8 >= 0.0f))
		{
			if (((compare_status >> 8) & 1u) != 0u)
			{
				vector3_3 = aim_point;
				Vector3_x(vector3_3) = Vector3_x(target_point);
				Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
				Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
				g_esp = g_esp + 0x18u;
				return vector3_3;
			}
			stack_1FFFF4 = (float)f0;
			if (f0 <= 0.0001f)
			{
				vector3_3 = aim_point;
				Vector3_x(vector3_3) = Vector3_x(target_point);
				Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
				Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
				g_esp = g_esp + 0x18u;
				return vector3_3;
			}
			relative_velocity = frame;
			vector3_2 = target_point;
			vector3_3 = aim_point;
			t3 = x87_round(x87_round((double)Vector3_x(relative_velocity) * stack_1FFFF4) + (double)Vector3_x(vector3_2));
			t4 = x87_round(x87_round((double)Vector3_y(relative_velocity) * stack_1FFFF4) + (double)Vector3_y(vector3_2));
			Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_z(relative_velocity) * stack_1FFFF4) + (double)Vector3_z(vector3_2));
			Vector3_x(vector3_3) = (float)t3;
			Vector3_y(vector3_3) = (float)t4;
			g_esp = g_esp + 0x18u;
			return vector3_3;
		}
		if (((compare_status >> 8) & 1u) != 0u || stack_1FFFF8 < f0)
		{
			f0 = stack_1FFFF8;
			stack_1FFFF4 = (float)f0;
			if (f0 <= 0.0001f)
			{
				vector3_3 = aim_point;
				Vector3_x(vector3_3) = Vector3_x(target_point);
				Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
				Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
				g_esp = g_esp + 0x18u;
				return vector3_3;
			}
			relative_velocity = frame;
			vector3_2 = target_point;
			vector3_3 = aim_point;
			t3 = x87_round(x87_round((double)Vector3_x(relative_velocity) * stack_1FFFF4) + (double)Vector3_x(vector3_2));
			t4 = x87_round(x87_round((double)Vector3_y(relative_velocity) * stack_1FFFF4) + (double)Vector3_y(vector3_2));
			Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_z(relative_velocity) * stack_1FFFF4) + (double)Vector3_z(vector3_2));
			Vector3_x(vector3_3) = (float)t3;
			Vector3_y(vector3_3) = (float)t4;
			g_esp = g_esp + 0x18u;
			return vector3_3;
		}
		stack_1FFFF4 = (float)f0;
		if (f0 <= 0.0001f)
		{
			vector3_3 = aim_point;
			Vector3_x(vector3_3) = Vector3_x(target_point);
			Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
			Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
			g_esp = g_esp + 0x18u;
			return vector3_3;
		}
		relative_velocity = frame;
		vector3_2 = target_point;
		vector3_3 = aim_point;
		t3 = x87_round(x87_round((double)Vector3_x(relative_velocity) * stack_1FFFF4) + (double)Vector3_x(vector3_2));
		t4 = x87_round(x87_round((double)Vector3_y(relative_velocity) * stack_1FFFF4) + (double)Vector3_y(vector3_2));
		Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_z(relative_velocity) * stack_1FFFF4) + (double)Vector3_z(vector3_2));
		Vector3_x(vector3_3) = (float)t3;
		Vector3_y(vector3_3) = (float)t4;
		g_esp = g_esp + 0x18u;
		return vector3_3;
	}
	if (!(fabs(stack_1FFFF4) > 0.0001f))
	{
		vector3_3 = aim_point;
		Vector3_x(vector3_3) = Vector3_x(target_point);
		Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
		Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
		g_esp = g_esp + 0x18u;
		return vector3_3;
	}
	f0 = -x87_round((double)stack / stack_1FFFF4);
	stack_1FFFF4 = (float)f0;
	if (f0 <= 0.0001f)
	{
		vector3_3 = aim_point;
		Vector3_x(vector3_3) = Vector3_x(target_point);
		Vector3_y(vector3_3) = Vector3_y(Entity_target_point_VA(entity));
		Vector3_z(vector3_3) = Vector3_z(Entity_target_point_VA(entity));
		g_esp = g_esp + 0x18u;
		return vector3_3;
	}
	relative_velocity = frame;
	vector3_2 = target_point;
	vector3_3 = aim_point;
	t3 = x87_round(x87_round((double)Vector3_x(relative_velocity) * stack_1FFFF4) + (double)Vector3_x(vector3_2));
	t4 = x87_round(x87_round((double)Vector3_y(relative_velocity) * stack_1FFFF4) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3_3) = (float)x87_round(x87_round((double)Vector3_z(relative_velocity) * stack_1FFFF4) + (double)Vector3_z(vector3_2));
	Vector3_x(vector3_3) = (float)t3;
	Vector3_y(vector3_3) = (float)t4;
	g_esp = g_esp + 0x18u;
	return vector3_3;
}

typedef volatile struct
{
	float at_0[3];
} WeaponComputeInterceptAimPoint_Locals;

/* Resolves the entity handle at owner+0x198 through EntityAIPoolGet(0x2AEB60, ...) and, unless the
   owner's flags 0x88000 are set, solves the quadratic time-of-flight to that entity's position and
   velocity with VectorScaleAdd, seeding the aim with vcRandomCosmeticSpread/vcRandomCosmeticUnit spread,
   and writes the resulting three-float aim vector to the caller's pointer. */
uint32_t WeaponComputeInterceptAimPoint(uint32_t eax, uint32_t ecx, uint32_t shooter, uint32_t target, uint32_t speed, uint32_t aim_point)
{
	WeaponComputeInterceptAimPoint_Locals *local = NULL;
	uint16_t compare_status = 0;
	uint32_t aim_offset = 0, aim_offset_2 = 0, aim_offset_3 = 0, entity = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, frame = 0, out_vector = 0, position_2 = 0, relative_velocity = 0, relative_velocity_2 = 0, relative_velocity_3 = 0, scattered_point = 0, speed_2 = 0, target_point = 0, vector3 = 0, vector3_4 = 0, velocity_2 = 0, velocity_3 = 0, velocity_scatter = 0;
	uint32_t aim_point_2 = 0, speed_3 = 0, target_2 = 0;
	float stack = 0, stack_3C = 0, stack_40 = 0, stack_200000 = 0;
	float y = 0, z = 0;
	double f0 = 0, f1 = 0, random_spread = 0, random_unit = 0, y_2 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (WeaponComputeInterceptAimPoint_Locals *)XBOX_PTR(frame);
	target_2 = target;
	speed_3 = speed;
	aim_point_2 = aim_point;
	entity = shooter;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	EntityAIPoolGet(EntityAIs_VA, Entity_ai(entity), &entity_ai, &ecx);
	entity_ai_2 = entity_ai;
	if (entity_ai_2 == 0u || (Entity_flags(entity) & 0x88000u) != 0u)
	{
		vector3_4 = aim_point;
		speed_2 = speed;
		eax = EntityComputeLeadPoint(entity + 8u, entity + 0x14u, target_2, speed_2, vector3_4);
		g_esp = g_esp + 0x30u;
		return eax;
	}
	f0 = (double)Entity_aim_scatter_x(entity);
	if (!((double)Entity_aim_scatter_x(entity) < 0.0f))
	{
		f0 = x87_round(f0 - 0.5);
		if (!(f0 < 0.0f))
		{
			if (f0 > (double)Entity_aim_scatter_x(entity))
				f0 = (double)Entity_aim_scatter_x(entity);
		}
		else
			f0 = 0.0f;
	}
	else
	{
		f0 = x87_round(f0 + 0.5);
		if (f0 < (double)Entity_aim_scatter_x(entity))
			f0 = (double)Entity_aim_scatter_x(entity);
		else if (f0 > 0.0f)
			f0 = 0.0f;
	}
	Entity_aim_scatter_x(entity) = (float)f0;
	f0 = (double)Entity_aim_scatter_y(entity);
	if (!((double)Entity_aim_scatter_y(entity) < 0.0f))
	{
		f0 = x87_round(f0 - 0.5);
		if (!(f0 < 0.0f))
		{
			if (f0 > (double)Entity_aim_scatter_y(entity))
				f0 = (double)Entity_aim_scatter_y(entity);
		}
		else
			f0 = 0.0f;
	}
	else
	{
		f0 = x87_round(f0 + 0.5);
		if (f0 < (double)Entity_aim_scatter_y(entity))
			f0 = (double)Entity_aim_scatter_y(entity);
		else if (f0 > 0.0f)
			f0 = 0.0f;
	}
	Entity_aim_scatter_y(entity) = (float)f0;
	entity_3 = target_2;
	target_point = entity_3 + 0xB8u;
	if ((fabs(x87_round((double)Vector3_x(Entity_aim_scatter_point_VA(entity)) - (double)Vector3_x(Entity_target_point_VA(entity_3)))) > 1.0 || fabs(x87_round((double)Vector3_y(Entity_aim_scatter_point_VA(entity)) - (double)Vector3_y(Entity_target_point_VA(entity_3)))) > 1.0 || fabs(x87_round((double)Vector3_z(Entity_aim_scatter_point_VA(entity)) - (double)Vector3_z(Entity_target_point_VA(entity_3)))) > 1.0) && fabs((double)Entity_aim_scatter_x(entity)) <= 0.5 && fabs((double)Entity_aim_scatter_y(entity)) <= 0.5)
	{
		random_spread = vcRandomCosmeticSpread();
		Entity_aim_scatter_x(entity) = (float)x87_round(random_spread * (double)EntityAI_aim_scatter(entity_ai_2));
		random_unit = vcRandomCosmeticUnit();
		Entity_aim_scatter_y(entity) = (float)x87_round(x87_round(x87_round(random_unit * (double)EntityAI_aim_scatter(entity_ai_2)) * 0.25) * 3.0);
	}
	Vector3_x(Entity_aim_scatter_point_VA(entity)) = Vector3_x(target_point);
	velocity_scatter = Entity_aim_scatter_x_BITS(entity);
	Vector3_y(Entity_aim_scatter_point_VA(entity)) = Vector3_y(Entity_target_point_VA(entity_3));
	Vector3_z(Entity_aim_scatter_point_VA(entity)) = Vector3_z(Entity_target_point_VA(entity_3));
	VectorScaleAdd(frame + 0x24u, target_point, entity_3 + 0x30u, velocity_scatter);
	VectorScaleAdd(frame, frame + 0x24u, entity_3 + 0x3Cu, Entity_aim_scatter_y_BITS(entity));
	scattered_point = frame;
	position_2 = entity + 8u;
	aim_offset = frame + 0x18u;
	y_2 = x87_round((double)Vector3_y(scattered_point) - (double)Vector3_y(position_2));
	t1 = x87_round((double)Vector3_z(scattered_point) - (double)Vector3_z(position_2));
	Vector3_x(aim_offset) = (float)x87_round((double)Vector3_x(scattered_point) - (double)Vector3_x(position_2));
	Vector3_y(aim_offset) = (float)y_2;
	Vector3_z(aim_offset) = (float)t1;
	velocity_3 = entity_3 + 0x14u;
	velocity_2 = entity + 0x14u;
	relative_velocity = frame + 0xCu;
	y_2 = x87_round((double)Vector3_y(velocity_3) - (double)Vector3_y(velocity_2));
	t2 = x87_round((double)Vector3_z(velocity_3) - (double)Vector3_z(velocity_2));
	Vector3_x(relative_velocity) = (float)x87_round((double)Vector3_x(velocity_3) - (double)Vector3_x(velocity_2));
	Vector3_y(relative_velocity) = (float)y_2;
	Vector3_z(relative_velocity) = (float)t2;
	relative_velocity_3 = frame + 0xCu;
	relative_velocity_2 = frame + 0xCu;
	stack_40 = (float)x87_round((float)x87_round(x87_round((double)Vector3_z(relative_velocity_3) * (double)Vector3_z(relative_velocity_2)) + x87_round(x87_round((double)Vector3_y(relative_velocity_3) * (double)Vector3_y(relative_velocity_2)) + x87_round((double)Vector3_x(relative_velocity_3) * (double)Vector3_x(relative_velocity_2)))) - x87_round(x87_float(speed_3) * x87_float(speed_3)));
	aim_offset_3 = frame + 0x18u;
	relative_velocity_2 = frame + 0xCu;
	f0 = (float)x87_round(x87_round((double)Vector3_z(aim_offset_3) * (double)Vector3_z(relative_velocity_2)) + x87_round(x87_round((double)Vector3_y(aim_offset_3) * (double)Vector3_y(relative_velocity_2)) + x87_round((double)Vector3_x(aim_offset_3) * (double)Vector3_x(relative_velocity_2))));
	stack_200000 = (float)x87_round(f0 + f0);
	aim_offset_3 = frame + 0x18u;
	aim_offset_2 = frame + 0x18u;
	stack_3C = (float)x87_round(x87_round((double)Vector3_z(aim_offset_3) * (double)Vector3_z(aim_offset_2)) + x87_round(x87_round((double)Vector3_y(aim_offset_3) * (double)Vector3_y(aim_offset_2)) + x87_round((double)Vector3_x(aim_offset_3) * (double)Vector3_x(aim_offset_2))));
	if (!(fabs(stack_40) < 0.0001f))
	{
		f0 = x87_round(x87_round((double)stack_200000 * stack_200000) - x87_round(x87_round((double)stack_3C * stack_40) * 4.0));
		stack = (float)f0;
		if (!(f0 >= 0.0f))
		{
			vector3 = aim_point_2;
			y = local->at_0[1];
			Vector3_x(vector3) = (float)(double)local->at_0[0];
			z = local->at_0[2];
			Vector3_y(vector3) = y;
			Vector3_z(vector3) = z;
			g_esp = g_esp + 0x30u;
			return vector3;
		}
		f0 = stack_40;
		f0 = x87_round(1.0 / x87_round(f0 + f0));
		f1 = x87_round(sqrt(stack));
		stack_40 = (float)x87_round(x87_round(f1 - stack_200000) * f0);
		f0 = x87_round(f0 * x87_round(-stack_200000 - f1));
		compare_status = (uint16_t)x87_status(f0, 0.0f, 1u);
		if (!(stack_40 >= 0.0f))
		{
			if (((compare_status >> 8) & 1u) != 0u)
			{
				vector3 = aim_point_2;
				y = local->at_0[1];
				Vector3_x(vector3) = (float)(double)local->at_0[0];
				z = local->at_0[2];
				Vector3_y(vector3) = y;
				Vector3_z(vector3) = z;
				g_esp = g_esp + 0x30u;
				return vector3;
			}
			stack_200000 = (float)f0;
			if (f0 <= 0.0001f)
			{
				vector3 = aim_point_2;
				y = local->at_0[1];
				Vector3_x(vector3) = (float)(double)local->at_0[0];
				z = local->at_0[2];
				Vector3_y(vector3) = y;
				Vector3_z(vector3) = z;
				g_esp = g_esp + 0x30u;
				return vector3;
			}
			out_vector = VectorScaleAdd(aim_point_2, frame, frame + 0xCu, float_to_bits(stack_200000));
			g_esp = g_esp + 0x30u;
			return out_vector;
		}
		if (((compare_status >> 8) & 1u) != 0u || stack_40 < f0)
		{
			f0 = stack_40;
			stack_200000 = (float)f0;
			if (f0 <= 0.0001f)
			{
				vector3 = aim_point_2;
				y = local->at_0[1];
				Vector3_x(vector3) = (float)(double)local->at_0[0];
				z = local->at_0[2];
				Vector3_y(vector3) = y;
				Vector3_z(vector3) = z;
				g_esp = g_esp + 0x30u;
				return vector3;
			}
			out_vector = VectorScaleAdd(aim_point_2, frame, frame + 0xCu, float_to_bits(stack_200000));
			g_esp = g_esp + 0x30u;
			return out_vector;
		}
		stack_200000 = (float)f0;
		if (f0 <= 0.0001f)
		{
			vector3 = aim_point_2;
			y = local->at_0[1];
			Vector3_x(vector3) = (float)(double)local->at_0[0];
			z = local->at_0[2];
			Vector3_y(vector3) = y;
			Vector3_z(vector3) = z;
			g_esp = g_esp + 0x30u;
			return vector3;
		}
		out_vector = VectorScaleAdd(aim_point_2, frame, frame + 0xCu, float_to_bits(stack_200000));
		g_esp = g_esp + 0x30u;
		return out_vector;
	}
	if (!(fabs(stack_200000) > 0.0001f))
	{
		vector3 = aim_point_2;
		y = local->at_0[1];
		Vector3_x(vector3) = (float)(double)local->at_0[0];
		z = local->at_0[2];
		Vector3_y(vector3) = y;
		Vector3_z(vector3) = z;
		g_esp = g_esp + 0x30u;
		return vector3;
	}
	f0 = -x87_round((double)stack_3C / stack_200000);
	stack_200000 = (float)f0;
	if (f0 <= 0.0001f)
	{
		vector3 = aim_point_2;
		y = local->at_0[1];
		Vector3_x(vector3) = (float)(double)local->at_0[0];
		z = local->at_0[2];
		Vector3_y(vector3) = y;
		Vector3_z(vector3) = z;
		g_esp = g_esp + 0x30u;
		return vector3;
	}
	out_vector = VectorScaleAdd(aim_point_2, frame, frame + 0xCu, float_to_bits(stack_200000));
	g_esp = g_esp + 0x30u;
	return out_vector;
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

typedef volatile struct
{
	uint32_t at_0;
	uint32_t model;
	uint32_t node;
	uint32_t shell_node;
	uint32_t ammo;
} WeaponCreate_Locals;

/* Creates a weapon of a type (GameObjectCreate, the Weapon family) with five words of start data from
   its other arguments. Hands back its handle. */
uint32_t WeaponCreate(uint32_t type, uint32_t owner, uint32_t model, uint32_t node, uint32_t shell_node, uint32_t ammo)
{
	WeaponCreate_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, model_2 = 0, object_handle = 0, type_2 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (WeaponCreate_Locals *)XBOX_PTR(frame);
	model_2 = model;
	local->at_0 = 0u;
	local->model = 0u;
	local->node = 0u;
	local->shell_node = 0u;
	local->ammo = 0u;
	local->at_0 = owner;
	local->node = node;
	local->shell_node = shell_node;
	local->model = model_2;
	type_2 = type;
	local->ammo = ammo;
	GameObjectCreate(3u, type_2, frame, 0x14u, &object_handle, &ignored, &ignored_2);
	g_esp = g_esp + 0x14u;
	return object_handle;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t missiles;
	uint32_t at_8[2];
	uint8_t gap_10[32];
	uint32_t at_30;
	uint32_t cost_scale;
	uint32_t at_38;
} WeaponFireMissiles_Locals;

/* Resolves the game object from weapon's handle, sends it GameObjectSendMessage with a 0x3C-byte
   parameter block built from the eight arguments and a count-limited parameter array, then reserves or
   advances the memory pool by the size the message reports and adds that size to the total for
   Players(0) or Players(1). */
void WeaponFireMissiles(uint32_t weapon_handle, uint32_t missiles, uint32_t arg2, uint32_t arg3, uint32_t cost_scale, uint32_t arg5, uint32_t target_count, uint32_t targets, uint32_t *p_missiles_fired, uint32_t *p_edi)
{
	WeaponFireMissiles_Locals *local = NULL;
	uint32_t controller = 0, edx = 0, entity = 0, entity_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_launcher_handle = 0, missiles_launched = 0, owner = 0, target_count_2 = 0, total_missiles = 0;
	uint32_t stack_4C = 0, stack_1FFFE8 = 0, weapon_handle_2 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (WeaponFireMissiles_Locals *)XBOX_PTR(frame);
	weapon_handle_2 = weapon_handle;
	missile_launcher_handle = weapon_handle;
	if (missile_launcher_handle != GameObjectLastHandle)
		GameObjectFromHandle(missile_launcher_handle, p_missiles_fired, &ignored, &ignored_2);
	else
		*p_missiles_fired = GameObjectLastObject;
	target_count_2 = target_count;
	total_missiles = missiles * target_count_2;
	stack_1FFFE8 = 0u;
	if (*p_missiles_fired == 0u)
	{
		g_esp = g_esp + 0x3Cu;
		return;
	}
	owner = Weapon_owner(*p_missiles_fired);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u || (Entity_controller(entity_2) & 0x7C0000u) != 0x40000u)
	{
		*p_missiles_fired = MissileBudgetHasRoom(total_missiles);
		if (*p_missiles_fired == 0u)
		{
			g_esp = g_esp + 0x3Cu;
			return;
		}
	}
	else
		stack_1FFFE8 = 1u;
	stack_4C = *p_edi;
	x86_rep_stos32(frame, 0u, 0xFu);
	local->at_0 = arg3;
	local->at_30 = arg5;
	local->cost_scale = cost_scale;
	local->at_8[1] = target_count_2;
	if ((int32_t)target_count_2 >= 8)
		local->at_8[1] = 8u;
	edx = arg2;
	x86_rep_movs32(frame + 0x10u, targets, target_count_2);
	local->missiles = missiles;
	local->at_8[0] = edx;
	local->at_38 = 0u;
	GameObjectSendMessage(0x3E9u, 0u, weapon_handle_2, frame, 0x3Cu, 0u, &ignored_3, &ignored, &ignored_2);
	*p_edi = stack_4C;
	if (local->at_38 == 0u)
	{
		*p_missiles_fired = local->at_38;
		g_esp = g_esp + 0x3Cu;
		return;
	}
	missiles_launched = local->missiles * local->at_8[1];
	stack_4C = missiles_launched;
	if (stack_1FFFE8 == 0u)
	{
		MissileBudgetTake(stack_4C);
		*p_missiles_fired = local->at_38;
		g_esp = g_esp + 0x3Cu;
		return;
	}
	MissileBudgetAdd(stack_4C);
	if (entity_2 == 0u)
	{
		*p_missiles_fired = local->at_38;
		g_esp = g_esp + 0x3Cu;
		return;
	}
	controller = Entity_controller(entity_2);
	if (controller == Players(0))
	{
		PlayerMissilesFired(0) = PlayerMissilesFired(0) + missiles_launched;
		*p_missiles_fired = local->at_38;
		g_esp = g_esp + 0x3Cu;
		return;
	}
	if (controller != Players(1))
	{
		*p_missiles_fired = local->at_38;
		g_esp = g_esp + 0x3Cu;
		return;
	}
	PlayerMissilesFired(1) = PlayerMissilesFired(1) + missiles_launched;
	*p_missiles_fired = local->at_38;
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

typedef volatile struct
{
	uint32_t at_0[3];
} WaterBulletHitPlaySound_Locals;

/* A shot or warhead hitting water: makes a splash and a ripple there (WaterEmitSplash, WaterEmitRipple)
   and plays the hit's sound (WaterPlayBulletHitSound). */
uint32_t WaterBulletHitPlaySound(uint32_t object_handle, uint32_t position)
{
	WaterBulletHitPlaySound_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, object_handle_2 = 0, position_2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (WaterBulletHitPlaySound_Locals *)XBOX_PTR(frame);
	position_2 = position;
	object_handle_2 = object_handle;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	WaterEmitSplash(object_handle_2, position_2, frame);
	WaterEmitRipple(object_handle_2, position_2, frame);
	eax = WaterPlayBulletHitSound(position_2);
	g_esp = g_esp + 0xCu;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t shots;
	float x;
	float y;
	float z;
	uint32_t at_14;
	uint8_t gap_18[32];
	float x_2;
	float y_2;
	float z_2;
	uint32_t accuracy;
	uint32_t damage_scale;
	uint32_t cost_scale;
	uint32_t at_50;
} WeaponFire_Locals;

/* Fires a weapon: sends it message 0x3E8 with a WeaponShot (how many shots, the scales of its damage and
   its cost, up to eight targets, its owner's velocity, a direction where there is one) and hands back
   whether it fired (WeaponShot.fired, which the weapon's fire function sets). For a shot fired it makes
   the shells' effect (VeritechBulletsEffect) at the weapon's shell node where it has one, and adds the
   shots to the count of the player that controls its owner (PlayerShotsFired). */
uint32_t WeaponFire(uint32_t weapon_handle, uint32_t shots, uint32_t player_trigger, uint32_t cost_scale, uint32_t damage_scale, uint32_t target_count, uint32_t targets, uint32_t velocity, uint32_t direction, uint32_t accuracy)
{
	WeaponFire_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, fired = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, shell_node = 0, shots_2 = 0, target_count_2 = 0, vector3 = 0, weapon = 0, weapon_2 = 0, weapon_handle_2 = 0;
	float x = 0, y = 0, z = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (WeaponFire_Locals *)XBOX_PTR(frame);
	weapon_handle_2 = weapon_handle;
	if (weapon_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(weapon_handle_2, &weapon, &ignored, &ignored_2);
		weapon_2 = weapon;
	}
	else
		weapon_2 = GameObjectLastObject;
	x86_rep_stos32(frame, 0u, 0x15u);
	local->damage_scale = damage_scale;
	target_count_2 = target_count;
	local->at_0 = player_trigger;
	local->cost_scale = cost_scale;
	local->at_14 = target_count_2;
	if ((int32_t)target_count_2 >= 8)
		local->at_14 = 8u;
	vector3 = velocity;
	y = Vector3_y(vector3);
	x86_rep_movs32(frame + 0x18u, targets, target_count_2);
	x = Vector3_x(vector3);
	shots_2 = shots;
	local->z = Vector3_z(vector3);
	vector3 = direction;
	local->shots = shots_2;
	local->x = x;
	local->y = y;
	if (vector3 != 0u)
	{
		x = Vector3_x(vector3);
		y = Vector3_y(vector3);
		z = Vector3_z(vector3);
		local->x_2 = x;
		local->y_2 = y;
		local->z_2 = z;
	}
	local->accuracy = accuracy;
	local->at_50 = 0u;
	GameObjectSendMessage(0x3E8u, 0u, weapon_handle_2, frame, 0x54u, 0u, &ignored_3, &ignored, &ignored_2);
	shell_node = Weapon_shell_node(weapon_2);
	if (shell_node != 0xFFFFFFFFu)
	{
		fired = local->at_50;
		if (fired == 0u)
		{
			g_esp = g_esp + 0x84u;
			return fired;
		}
		SceneObjectGetAttachedTransform(Weapon_model(weapon_2), shell_node, frame + 0x60u, frame + 0x54u, &ignored_3, &ignored);
		EffectCreateInstance(0x40u, 0u, 0xFFFFFFFFu, 0u, frame + 0x54u, frame + 0x60u, 0u, &ignored_3, &ignored);
	}
	fired = local->at_50;
	if (fired == 0u)
	{
		g_esp = g_esp + 0x84u;
		return fired;
	}
	owner = Weapon_owner(weapon_2);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
		fired = local->at_50;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x84u;
		return fired;
	}
	if (Entity_controller(entity_2) == Players(0))
		PlayerShotsFired(0) = PlayerShotsFired(0) + shots_2;
	if (Entity_controller(entity_2) == Players(1))
		PlayerShotsFired(1) = PlayerShotsFired(1) + shots_2;
	g_esp = g_esp + 0x84u;
	return fired;
}

typedef volatile struct
{
	float at_0[3];
} WeaponComputeShotDirection_Locals;

/* Works out the direction a weapon's shot leaves in: from the origin it is given toward the target
   handle (the aim point is the ray's hit on the target's sphere, or WeaponComputeInterceptAimPoint's for
   the kinds of pair ObjectPairGetCachedDistance puts at 0x1A and over), taken into the frame of the
   weapon's matrix and held inside a cone of the angle it is given (a target outside it is aimed at the
   cone's edge), with a random spread added when its accuracy is under 1. The answer is 1 when it aimed
   (or had no target), 0 when the target is behind the weapon; the direction is then the matrix's own
   forward axis, as it is with no target. */
uint32_t WeaponComputeShotDirection(uint32_t weapon, uint32_t target_handle, uint32_t muzzle_rotation, uint32_t muzzle_position, uint32_t aim_angle, uint32_t accuracy, uint32_t direction)
{
	WeaponComputeShotDirection_Locals *local = NULL;
	uint32_t aim_offset = 0, aim_point = 0, distance = 0, entity = 0, entity_3 = 0, entity_4 = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix3x3 = 0, owner = 0, scattered_point = 0, shot_speed = 0, vector3 = 0, vector3_3 = 0, vector3_4 = 0, weapon_2 = 0;
	uint32_t aim_angle_2 = 0, muzzle_position_2 = 0;
	float stack_1FFFFC = 0, stack = 0;
	double f0 = 0, length = 0, random_spread = 0, random_unit = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (WeaponComputeShotDirection_Locals *)XBOX_PTR(frame);
	muzzle_position_2 = muzzle_position;
	aim_angle_2 = aim_angle;
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	entity_handle = target_handle;
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_4 = entity;
	}
	else
		entity_4 = GameObjectLastObject;
	matrix3x3 = muzzle_rotation;
	vector3 = direction;
	Vector3_x(vector3) = Matrix3x3_xz(matrix3x3);
	Vector3_y(vector3) = Matrix3x3_yz(matrix3x3);
	Vector3_z(vector3) = Matrix3x3_zz(matrix3x3);
	if (entity_4 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	distance = ObjectPairGetCachedDistance(entity_3, entity_4);
	if ((int32_t)distance <= 0x19)
		EntityComputeLeadPoint(muzzle_position_2, entity_3 + 0x14u, entity_4, MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2))), frame + 0xCu);
	else
	{
		shot_speed = MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2)));
		WeaponComputeInterceptAimPoint(distance, shot_speed, entity_3, entity_4, shot_speed, frame + 0xCu);
	}
	aim_point = frame + 0xCu;
	vector3_3 = muzzle_position_2;
	aim_offset = frame + 0x18u;
	y = x87_round((double)Vector3_y(aim_point) - (double)Vector3_y(vector3_3));
	t1 = x87_round((double)Vector3_z(aim_point) - (double)Vector3_z(vector3_3));
	Vector3_x(aim_offset) = (float)x87_round((double)Vector3_x(aim_point) - (double)Vector3_x(vector3_3));
	Vector3_y(aim_offset) = (float)y;
	Vector3_z(aim_offset) = (float)t1;
	Matrix3x3MultiplyVectorTransposed(frame, matrix3x3, frame + 0x18u, &ignored_3, &ignored);
	if ((double)local->at_0[2] < 0.0001f)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	stack_1FFFFC = (float)x87_round(x87_tan(x87_round(x87_float(aim_angle_2) * 0.017453292f)) * (double)local->at_0[2]);
	if (x87_float(accuracy) < 1.0)
	{
		random_unit = vcRandomUnit();
		if (random_unit > x87_float(accuracy))
		{
			stack = (float)x87_round(x87_round(1.0 - x87_float(accuracy)) * 0.5);
			random_spread = vcRandomSpread();
			local->at_0[0] = (float)x87_round(x87_round(x87_round(random_spread * stack) * stack_1FFFFC) + (double)local->at_0[0]);
			random_spread = vcRandomSpread();
			local->at_0[1] = (float)x87_round(x87_round(x87_round(random_spread * stack) * stack_1FFFFC) + (double)local->at_0[1]);
		}
	}
	if (!((double)local->at_0[0] > stack_1FFFFC))
	{
		f0 = -stack_1FFFFC;
		if ((double)local->at_0[0] < f0)
			local->at_0[0] = (float)f0;
	}
	else
		local->at_0[0] = stack_1FFFFC;
	if (!((double)local->at_0[1] > stack_1FFFFC))
	{
		f0 = -stack_1FFFFC;
		if ((double)local->at_0[1] < f0)
			local->at_0[1] = (float)f0;
	}
	else
		local->at_0[1] = stack_1FFFFC;
	vcTransformPoint(frame + 0xCu, matrix3x3, frame, muzzle_position_2);
	scattered_point = frame + 0xCu;
	vector3_3 = muzzle_position_2;
	vector3 = direction;
	y = x87_round((double)Vector3_y(scattered_point) - (double)Vector3_y(vector3_3));
	t2 = x87_round((double)Vector3_z(scattered_point) - (double)Vector3_z(vector3_3));
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(scattered_point) - (double)Vector3_x(vector3_3));
	Vector3_y(vector3) = (float)y;
	Vector3_z(vector3) = (float)t2;
	vector3_4 = direction;
	VectorNormalize(vector3_4, &ignored_3, &length);
	if (!(length < 0.0001f))
	{
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	Vector3_x(vector3_4) = Matrix3x3_xz(matrix3x3);
	Vector3_y(vector3_4) = Matrix3x3_yz(matrix3x3);
	Vector3_z(vector3_4) = Matrix3x3_zz(matrix3x3);
	g_esp = g_esp + 0x24u;
	return 0u;
}

/* Swaps the target handle at edi+0x40 to the handle at esi+4 or esi+0xC and moves the passed handle
   between the 8-slot lists at +0x220 of the old and new target objects resolved by GameObjectFromHandle. */
void WeaponHitTriggerRetarget(uint32_t data, uint32_t trigger, uint32_t trigger_handle)
{
	uint32_t carried_object = 0, eax = 0, i = 0, ignored = 0, ignored_2 = 0, new_entity = 0, new_object = 0, object = 0, slots_left = 0, trigger_handle_2 = 0, trigger_slot = 0, watched = 0, watched_family = 0;
	uint32_t t1 = 0;

	trigger_handle_2 = trigger_handle;
	if (data == 0u)
		return;
	new_object = ObjectReplacedMessage_new_object(data);
	if (new_object != GameObjectLastHandle)
	{
		GameObjectFromHandle(new_object, &object, &ignored, &ignored_2);
		new_entity = object;
	}
	else
		new_entity = GameObjectLastObject;
	watched = OnWeaponHitTrigger_watched(trigger);
	watched_family = ((int32_t)watched >> 18) & 0x1Fu;
	if (watched_family != 0xBu || (watched & 0x3F800u) != 0x800u || watched != ObjectReplacedMessage_old_node(data))
	{
		if (watched_family == 2u && watched == ObjectReplacedMessage_old_object(data))
		{
			if (watched != GameObjectLastHandle)
				GameObjectFromHandle(watched, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			OnWeaponHitTrigger_watched(trigger) = ObjectReplacedMessage_new_object(data);
			if (eax != 0u)
			{
				eax += 0x220u;
				slots_left = 8u;
				do
				{
					if (MEM32(eax) == trigger_handle_2)
						MEM32(eax) = 0u;
					eax += 4u;
					t1 = slots_left;
					slots_left = t1 - 1u;
				} while (t1 != 1u);
			}
		}
	}
	else
	{
		PlayerStandInEntityNodeGetObject(watched, &carried_object, &ignored);
		if (carried_object != GameObjectLastHandle)
		{
			PlayerStandInEntityNodeGetObject(OnWeaponHitTrigger_watched(trigger), &carried_object, &ignored);
			GameObjectFromHandle(carried_object, &eax, &ignored, &ignored_2);
			OnWeaponHitTrigger_watched(trigger) = ObjectReplacedMessage_new_node(data);
			if (eax != 0u)
			{
				eax += 0x220u;
				slots_left = 8u;
				do
				{
					if (MEM32(eax) == trigger_handle_2)
						MEM32(eax) = 0u;
					eax += 4u;
					t1 = slots_left;
					slots_left = t1 - 1u;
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
				slots_left = 8u;
				do
				{
					if (MEM32(eax) == trigger_handle_2)
						MEM32(eax) = 0u;
					eax += 4u;
					t1 = slots_left;
					slots_left = t1 - 1u;
				} while (t1 != 1u);
			}
		}
	}
	if (new_entity == 0u)
		return;
	i = 0u;
	trigger_slot = new_entity + 0x220u;
	while (MEM32(trigger_slot) != 0u)
	{
		i++;
		trigger_slot += 4u;
		if ((int32_t)i >= 8)
			return;
	}
	MEM32(new_entity + i * 4u + 0x220u) = trigger_handle_2;
}

/* Initializes the trigger object from the template at 0x1A2798 through TriggerInitialize, clears its
   target handle and list fields, and stores -1 in saved_arg0+0x18. */
void WeaponHitTriggerInit(uint32_t data, uint32_t trigger, uint32_t entry, uint32_t trigger_handle)
{
	uint32_t data_2 = 0, edi = 0, on_weapon_hit_trigger = 0, trigger_handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	edi = 0u;
	if (data != 0u)
	{
		data_2 = data;
		trigger_handle_2 = trigger_handle;
		TriggerInitialize(trigger_handle_2, trigger, data_2);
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
		GameObjectEntry_timer(entry_2) = -1;
	}
}

/* Adds the passed handle to the 8-slot list at +0x220 of the object named by the trigger's target handle
   (esi+0x40), resolving it through PlayerStandInEntityNodeGetObject or NodeGetOwnPart depending on the
   type field and setting esi+0x4C. */
void WeaponHitTriggerTargetListAdd(uint32_t trigger, uint32_t trigger_handle)
{
	uint32_t zero = 0;
	uint32_t carried_family = 0, carried_object = 0, entity = 0, hit_trigger_index = 0, i = 0, ignored = 0, ignored_2 = 0, j = 0, member_entity = 0, member_handle = 0, member_slot = 0, on_weapon_hit_trigger = 0, own_part = 0, own_part_2 = 0, player = 0, trigger_handle_2 = 0, trigger_slot = 0, watched = 0, watched_2 = 0, watched_type = 0;

	trigger_handle_2 = trigger_handle;
	on_weapon_hit_trigger = trigger;
	watched = OnWeaponHitTrigger_watched(on_weapon_hit_trigger);
	if ((watched & 0x7C0000u) != 0x2C0000u)
	{
		OnWeaponHitTrigger_registered(on_weapon_hit_trigger) = 1u;
		return;
	}
	watched_type = ((int32_t)watched >> 11) & 0x7Fu;
	if (watched_type != 1u)
	{
		if (watched_type != 0xFu)
			return;
		own_part = NodeGetOwnPart(watched);
		own_part_2 = own_part;
		i = 0u;
		if (own_part_2 == 0u)
		{
			OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = i;
			return;
		}
		if ((int32_t)MEM32(own_part_2 + 0x350u) <= (int32_t)i)
			return;
		member_slot = own_part_2 + 0x18u;
		do
		{
			if (MEM32(member_slot + 0x194u) != 0u)
			{
				member_handle = MEM32(member_slot);
				if (member_handle != 0u)
				{
					if (member_handle != GameObjectLastHandle)
						GameObjectFromHandle(member_handle, &member_entity, &ignored, &ignored_2);
					else
						member_entity = GameObjectLastObject;
					if (member_entity != 0u)
					{
						j = 0u;
						trigger_slot = member_entity + 0x220u;
						do
						{
							if (MEM32(trigger_slot) == 0u)
							{
								MEM32(member_entity + j * 4u + 0x220u) = trigger_handle_2;
								break;
							}
							trigger_slot += 4u;
							j++;
						} while ((int32_t)j < 8);
					}
				}
			}
			member_slot += 4u;
			i++;
		} while ((int32_t)i < (int32_t)MEM32(own_part_2 + 0x350u));
		return;
	}
	PlayerStandInEntityNodeGetObject(watched, &carried_object, &ignored);
	carried_family = ((int32_t)carried_object >> 18) & 0x1Fu;
	if (carried_family != 1u)
	{
		zero = carried_family - 2u == 0u;
		watched_2 = ((zero == 0u) - 1u) & carried_object;
		OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = watched_2;
	}
	else
	{
		if (carried_object != GameObjectLastHandle)
			GameObjectFromHandle(carried_object, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		if (player == 0u)
			OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = 0u;
		else
		{
			watched_2 = MEM32(player + 0x44u);
			OnWeaponHitTrigger_watched(on_weapon_hit_trigger) = watched_2;
		}
	}
	watched = OnWeaponHitTrigger_watched(on_weapon_hit_trigger);
	if (watched != GameObjectLastHandle)
		GameObjectFromHandle(watched, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return;
	hit_trigger_index = 0u;
	trigger_slot = entity + 0x220u;
	do
	{
		if (MEM32(trigger_slot) == 0u)
		{
			Entity_hit_triggers(entity)[(int32_t)hit_trigger_index] = trigger_handle_2;
			OnWeaponHitTrigger_registered(on_weapon_hit_trigger) = 1u;
			return;
		}
		trigger_slot += 4u;
		hit_trigger_index++;
	} while ((int32_t)hit_trigger_index < 8);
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
	uint32_t pod_officer_sled_heavy_cannon_weapon_material = 0;

	vcObjectListCreate(PodOfficerSledHeavyCannonWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(PodOfficerSledHeavyCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	pod_officer_sled_heavy_cannon_weapon_material = vcObjectGet(2u, HeavyCannonConstants_material_VA(PodOfficerSledHeavyCannonWeaponConstants_VA));
	PodOfficerSledHeavyCannonWeaponMaterial = pod_officer_sled_heavy_cannon_weapon_material;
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
	HeavyCannonSpec_min_range(PodOfficerSledHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_min_range_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodOfficerSledHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_min_range_VA(PodOfficerSledHeavyCannonWeaponConstants_VA);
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
	uint32_t pod_officer_skarred_heavy_cannon_weapon_material = 0;

	vcObjectListCreate(PodOfficerSkarredHeavyCannonWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	pod_officer_skarred_heavy_cannon_weapon_material = vcObjectGet(2u, HeavyCannonConstants_material_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA));
	PodOfficerSkarredHeavyCannonWeaponMaterial = pod_officer_skarred_heavy_cannon_weapon_material;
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
	HeavyCannonSpec_min_range(PodOfficerSkarredHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_min_range_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodOfficerSkarredHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_min_range_VA(PodOfficerSkarredHeavyCannonWeaponConstants_VA);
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
	uint32_t male_power_armor_sniper_weapon_material = 0;

	vcObjectListCreate(MalePowerArmorSniperWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(MalePowerArmorSniperWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	male_power_armor_sniper_weapon_material = vcObjectGet(2u, HeavyCannonConstants_material_VA(MalePowerArmorSniperWeaponConstants_VA));
	MalePowerArmorSniperWeaponMaterial = male_power_armor_sniper_weapon_material;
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
	HeavyCannonSpec_min_range(MalePowerArmorSniperWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_min_range_VA(MalePowerArmorSniperWeaponConstants_VA);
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
	WeaponSpec_min_range(MalePowerArmorSniperWeaponSpec_VA) = HeavyCannonConstants_min_range_VA(MalePowerArmorSniperWeaponConstants_VA);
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
	uint32_t pod_officer_heavy_cannon_weapon_material = 0;

	vcObjectListCreate(PodOfficerHeavyCannonWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(PodOfficerHeavyCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	pod_officer_heavy_cannon_weapon_material = vcObjectGet(2u, HeavyCannonConstants_material_VA(PodOfficerHeavyCannonWeaponConstants_VA));
	PodOfficerHeavyCannonWeaponMaterial = pod_officer_heavy_cannon_weapon_material;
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
	HeavyCannonSpec_min_range(PodOfficerHeavyCannonWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_min_range_VA(PodOfficerHeavyCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodOfficerHeavyCannonWeaponSpec_VA) = HeavyCannonConstants_min_range_VA(PodOfficerHeavyCannonWeaponConstants_VA);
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
	uint32_t male_power_armor_railgun_weapon_material = 0;

	vcObjectListCreate(MalePowerArmorRailgunWeaponSounds_VA, 8u, HeavyCannonConstants_sound_VA(MalePowerArmorRailgunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	male_power_armor_railgun_weapon_material = vcObjectGet(2u, HeavyCannonConstants_material_VA(MalePowerArmorRailgunWeaponConstants_VA));
	MalePowerArmorRailgunWeaponMaterial = male_power_armor_railgun_weapon_material;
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
	HeavyCannonSpec_min_range(MalePowerArmorRailgunWeaponHeavyCannonSpec_VA) = HeavyCannonConstants_min_range_VA(MalePowerArmorRailgunWeaponConstants_VA);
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
	WeaponSpec_min_range(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_min_range_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_range(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_range_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_speed(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_speed_VA(MalePowerArmorRailgunWeaponConstants_VA);
	WeaponSpec_alert_radius(MalePowerArmorRailgunWeaponSpec_VA) = HeavyCannonConstants_alert_radius_VA(MalePowerArmorRailgunWeaponConstants_VA);
	MalePowerArmorRailgunWeaponMaterial = 0u;
}

/* The MacIICannonWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t MacIICannonWeapon_Startup(void)
{
	uint32_t mac_ii_cannon_weapon_material = 0;

	mac_ii_cannon_weapon_material = vcObjectGet(2u, 0x1A3D28u);
	MacIICannonWeaponMaterial = mac_ii_cannon_weapon_material;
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
void MacIICannonWeapon_SetTarget(uint32_t data, uint32_t weapon, uint32_t weapon_handle)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, owner = 0, shell_data = 0, shell_object = 0, shell_object_2 = 0, vc_object_cache_data = 0;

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
			SceneObjectRebuildBounds(shell_object_2, shell_object_2);
			return;
		}
		vcObjectCacheHandle = shell_object;
		vc_object_cache_data = MEM32((shell_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(shell_object >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		shell_data = vc_object_cache_data;
	}
	else
		shell_data = vcObjectCacheData;
	if (shell_data == 0u)
	{
		shell_object_2 = MacIICannonWeapon_shell_object(weapon);
		SceneObjectRebuildBounds(shell_object_2, shell_object_2);
		return;
	}
	owner = WeaponStart_owner(data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	vcBeamParticleSystem_ignore_object(shell_data) = Entity_model(entity);
	vcBeamParticleSystem_hit_layers(shell_data) = 0x1CFC1u;
	vcBeamParticleSystem_hit_callback_data(shell_data) = weapon_handle;
	shell_object_2 = MacIICannonWeapon_shell_object(weapon);
	SceneObjectRebuildBounds(shell_object_2, shell_object_2);
}

/* Creates the weapon's scene object with vcObjectCreate and MacIICannonWeaponSpec_VA, sets its fields,
   and registers MacIICannonWeaponImpact as a callback via vcBeamParticleSystemSetHitCallback. */
void MacIICannonWeapon_Create(uint32_t weapon, uint32_t handle)
{
	uint32_t ebx = 0, object_handle = 0, shell_data = 0, vc_object_cache_data = 0;
	uint32_t handle_2 = 0;
	uint64_t t1 = 0;
	float streak_length = 0;
	double gravity = 0;

	handle_2 = handle;
	Weapon_weapon_spec(weapon) = MacIICannonWeaponSpec_VA;
	object_handle = vcObjectCreate(0x1Eu);
	MacIICannonWeapon_shell_object(weapon) = object_handle;
	ebx = 0u;
	if (object_handle != vcObjectCacheHandle)
	{
		if (object_handle == ebx || (object_handle & ~0xFFFFFFu) != 0u)
			shell_data = 0u;
		else
		{
			vcObjectCacheHandle = object_handle;
			vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			shell_data = vc_object_cache_data;
		}
	}
	else
		shell_data = vcObjectCacheData;
	SceneObjectSetRefCountedObject(MacIICannonWeapon_shell_object(weapon), MacIICannonWeaponMaterial);
	vcBeamParticleSystem_flags(shell_data) = 0xD3u;
	gravity = LevelGravityGet();
	if (gravity != 0.0f)
	{
		vcBeamParticleSystem_acceleration(shell_data)[0] = 0.0f;
		vcBeamParticleSystem_acceleration(shell_data)[1] = -5e+01;
		vcBeamParticleSystem_acceleration(shell_data)[2] = 0.0f;
	}
	streak_length = MacIICannonConstants_length(MacIICannonWeaponConstants_VA);
	vcBeamParticleSystem_rate(shell_data) = 0.0f;
	vcBeamParticleSystem_emit_duration_ms(shell_data) = ebx;
	vcBeamParticleSystem_collide_fraction(shell_data) = 1.0;
	vcBeamParticleSystem_frames_across(shell_data) = 1u;
	vcBeamParticleSystem_frames_down(shell_data) = 1u;
	vcBeamParticleSystem_color_count(shell_data) = 1u;
	vcBeamParticleSystem_max_length(shell_data) = streak_length;
	vcBeamParticleSystem_life_ms(shell_data) = 0xFA0u;
	vcBeamParticleSystem_life_spread_ms(shell_data) = ebx;
	vcBeamParticleSystem_fade_out_ms(shell_data) = 0xFAu;
	vcBeamParticleSystem_size(shell_data) = 0.0f;
	vcBeamParticleSystem_size_spread(shell_data) = 0.0f;
	t1 = x87_ftol(32.0);
	vcBeamParticleSystem_colors(shell_data)[0] = ((((uint32_t)(uint8_t)x87_ftol(224.0) << 8) + (uint8_t)x87_ftol(0.0f)) << 8) + (uint8_t)t1;
	vcBeamParticleSystemSetCount(t1 >> 32, MacIICannonWeapon_shell_object(weapon), 0x14u);
	SceneObjectDeactivate(MacIICannonWeapon_shell_object(weapon));
	vcSceneObjectChangeFlags(MacIICannonWeapon_shell_object(weapon), ebx, 4u);
	vcBeamParticleSystemSetHitCallback(MacIICannonWeapon_shell_object(weapon), MacIICannonWeaponImpact_VA, handle_2);
}

/* Runs the Mac II cannon firing path: computes a scaled value from the weapon fields, tests it through
   WeaponFireCheck, creates a type-0x2B object with EffectCreateInstance, and sets the fired flag at
   offset 0x50. */
void MacIICannonWeapon_Fire(uint32_t weapon, uint32_t shot, uint32_t time)
{
	uint32_t aimed = 0, ammo = 0, can_fire = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0, shot_direction = 0, shot_velocity = 0, target_count = 0, time_2 = 0, velocity = 0;
	float stack = 0, stack_5C = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	target_count = WeaponShot_target_count(shot);
	time_2 = time;
	f0 = x87_round(x87_round((double)(int32_t)WeaponShot_shots(shot) * (double)WeaponShot_cost_scale(shot)) * FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(weapon))));
	WeaponShot_fired(shot) = 0u;
	stack_5C = (float)f0;
	if (target_count != 0u)
	{
		can_fire = WeaponFireCheck(weapon, time_2, MEM32(Weapon_ammo(weapon)), float_to_bits(stack_5C));
		if (can_fire != 0u)
		{
			SceneObjectGetAttachedTransform(Weapon_model(weapon), Weapon_node(weapon), frame + 0x24u, frame, &ignored, &ignored_2);
			aimed = WeaponComputeShotDirection(weapon, WeaponShot_targets(shot)[0], frame + 0x24u, frame, MacIICannonConstants_aim_angle_BITS(MacIICannonWeaponConstants_VA), WeaponShot_accuracy_BITS(shot), frame + 0xCu);
			if (aimed != 0u || WeaponShot_player_trigger(shot) != 0u)
			{
				OrthonormalBasisBuildFromDirection(frame + 0x24u, frame + 0xCu, &ignored, &ignored_2);
				stack = MacIICannonConstants_speed(MacIICannonWeaponConstants_VA);
				shot_direction = frame + 0xCu;
				velocity = shot + 8u;
				shot_velocity = frame + 0x18u;
				t1 = x87_round((double)Vector3_z(shot_direction) * stack);
				t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * stack) + (double)Vector3_x(velocity));
				t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * stack) + (double)Vector3_y(velocity));
				Vector3_z(shot_velocity) = (float)x87_round(t1 + (double)Vector3_z(velocity));
				Vector3_x(shot_velocity) = (float)t2;
				Vector3_y(shot_velocity) = (float)t3;
				EffectCreateInstance(0x2Bu, Weapon_model(weapon), Weapon_node(weapon), 0u, frame, frame + 0x24u, 0u, &ignored, &ignored_2);
				vcBeamParticleSystemEmitParticle(MacIICannonWeapon_shell_object(weapon), frame, frame + 0x18u, MacIICannonConstants_shot_size_BITS(MacIICannonWeaponConstants_VA));
				object_handle = vcObjectListGetNext(MacIICannonWeaponSounds_VA);
				vcSoundPlayAtPoint(object_handle, frame);
				ammo = Weapon_ammo(weapon);
				MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - stack_5C);
				Weapon_last_shot(weapon) = time_2;
				WeaponShot_fired(shot) = 1u;
			}
		}
	}
	g_esp = g_esp + 0x48u;
}

/* The MacIICannonWeapon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t MacIICannonWeapon_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_message = 0, handle = 0, id = 0, mac_ii_cannon_weapon = 0, mac_ii_cannon_weapon_2 = 0, weapon_handle = 0;

	handle = GameObjectEntry_handle(entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		mac_ii_cannon_weapon_2 = object;
		MacIICannonWeapon_Create(mac_ii_cannon_weapon_2, handle);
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
	mac_ii_cannon_weapon = object;
	weapon_handle = handle;
	MacIICannonWeapon_SetTarget(data, mac_ii_cannon_weapon, weapon_handle);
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
	WeaponSpec_min_range(MacIICannonWeaponSpec_VA) = MacIICannonConstants_min_range_VA(MacIICannonWeaponConstants_VA);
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
	uint32_t eax = 0, ignored = 0, ignored_3 = 0, sumo_pack_weapon_model_entry = 0;

	sumo_pack_weapon_model_entry = SumoPackWeaponModels_VA;
	do
	{
		vcObjectRelease(MEM32(sumo_pack_weapon_model_entry));
		sumo_pack_weapon_model_entry += 4u;
	} while ((int32_t)sumo_pack_weapon_model_entry < 0x21D814);
	GameObjectTypeRelease(3u, 9u, &ignored, &ignored_3);
	GameObjectTypeRelease(3u, 5u, &eax, &ignored_3);
	return eax;
}

/* Loads the Sumo pack weapon text by calling ObjectFindEmbeddedChildIndex for each 0x1A42xx string and
   storing the results in the 0x21D854 through 0x21D88C globals. */
void SumoPackWeaponFindModelNodes(uint32_t model)
{
	uint32_t embedded_child_index = 0, model_2 = 0;

	model_2 = model;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoBackpackText_VA);
	SumoPackWeaponModelNodes(0) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoChestText_VA);
	SumoPackWeaponModelNodes(1) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoCrotchpieceText_VA);
	SumoPackWeaponModelNodes(2) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoLeftshoulderText_VA);
	SumoPackWeaponModelNodes(3) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoRightshoulderText_VA);
	SumoPackWeaponModelNodes(4) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoLeftthighText_VA);
	SumoPackWeaponModelNodes(5) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoRightthighText_VA);
	SumoPackWeaponModelNodes(6) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoLeftlegFrontText_VA);
	SumoPackWeaponModelNodes(7) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoLeftlegBackText_VA);
	SumoPackWeaponModelNodes(8) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoRightlegFrontText_VA);
	SumoPackWeaponModelNodes(9) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoRightlegBackText_VA);
	SumoPackWeaponModelNodes(10) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoLeftarmFrontText_VA);
	SumoPackWeaponModelNodes(11) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoLeftarmBackText_VA);
	SumoPackWeaponModelNodes(12) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoRightarmFrontText_VA);
	SumoPackWeaponModelNodes(13) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SumoRightarmBackText_VA);
	SumoPackWeaponModelNodes(14) = embedded_child_index;
}

/* The SumoPackWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SumoPackWeapon_Startup(void)
{
	uint32_t backpack_model = 0, chest_r_node = 0, ebx = 0, edi = 0, esi = 0, handle = 0, hip_l_node = 0, hip_r_node = 0, leg_l01_node = 0, leg_l03_node = 0, leg_r01_node = 0, leg_r03_node = 0, model_slot = 0, multi_sub_object_handle = 0, multi_sub_object_handle_2 = 0, shoulder_l_node = 0, shoulder_r_node = 0, slots_left = 0, spread_slot = 0, sumo_pack_weapon_sumo_chest_l_node = 0, sumo_pack_weapon_sumo_chest_r_node = 0, sumo_pack_weapon_sumo_hip_l_node = 0, sumo_pack_weapon_sumo_hip_r_node = 0, sumo_pack_weapon_sumo_jetpack_effect_l_node = 0, sumo_pack_weapon_sumo_jetpack_effect_r_node = 0, sumo_pack_weapon_sumo_leg_l01_node = 0, sumo_pack_weapon_sumo_leg_l03_node = 0, sumo_pack_weapon_sumo_leg_r01_node = 0, sumo_pack_weapon_sumo_leg_r03_node = 0, sumo_pack_weapon_sumo_shoulder_l_node = 0, sumo_pack_weapon_sumo_shoulder_r_node = 0, sumo_pack_weapon_sumo_wrist_l_node = 0, sumo_pack_weapon_sumo_wrist_r_node = 0, tube_node_slot = 0, type_flags = 0;
	uint32_t type_flags_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	type_flags = LevelObjectGetTypeFlags();
	type_flags_2 = type_flags;
	SumoPackWeaponPieceCount = 0xFu;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoBackpackText_VA);
	SumoPackWeaponModels(0) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoChestText_VA);
	SumoPackWeaponModels(1) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoCrotchpieceText_VA);
	SumoPackWeaponModels(2) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftshoulderText_VA);
	SumoPackWeaponModels(3) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightshoulderText_VA);
	SumoPackWeaponModels(4) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftthighText_VA);
	SumoPackWeaponModels(5) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightthighText_VA);
	SumoPackWeaponModels(6) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftlegFrontText_VA);
	SumoPackWeaponModels(7) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftlegBackText_VA);
	SumoPackWeaponModels(8) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightlegFrontText_VA);
	SumoPackWeaponModels(9) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightlegBackText_VA);
	SumoPackWeaponModels(10) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftarmFrontText_VA);
	SumoPackWeaponModels(11) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoLeftarmBackText_VA);
	SumoPackWeaponModels(12) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightarmFrontText_VA);
	SumoPackWeaponModels(13) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponSumoRightarmBackText_VA);
	SumoPackWeaponModels(14) = multi_sub_object_handle;
	model_slot = SumoPackWeaponModels_VA;
	esi = 0u;
	ebx = 4u;
	do
	{
		vcSceneObjectChangeFlags(MEM32(model_slot), 0x14u, esi);
		model_slot += ebx;
	} while ((int32_t)model_slot < 0x21D814);
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SumoPackWeaponVf1axText_VA);
	multi_sub_object_handle_2 = multi_sub_object_handle;
	SumoPackWeaponFindModelNodes(multi_sub_object_handle_2);
	vcObjectRelease(multi_sub_object_handle_2);
	sumo_pack_weapon_sumo_chest_l_node = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(1), SumoChestLText_VA);
	handle = SumoPackWeaponModels(1);
	SumoPackWeaponSumoChestLNode = sumo_pack_weapon_sumo_chest_l_node;
	sumo_pack_weapon_sumo_chest_r_node = ObjectFindEmbeddedChildIndex(handle, SumoChestRText_VA);
	SumoPackWeaponSumoChestRNode = sumo_pack_weapon_sumo_chest_r_node;
	sumo_pack_weapon_sumo_shoulder_l_node = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(3), SumoShoulderLText_VA);
	handle = SumoPackWeaponModels(4);
	SumoPackWeaponSumoShoulderLNode = sumo_pack_weapon_sumo_shoulder_l_node;
	sumo_pack_weapon_sumo_shoulder_r_node = ObjectFindEmbeddedChildIndex(handle, SumoShoulderRText_VA);
	handle = SumoPackWeaponModels(5);
	SumoPackWeaponSumoShoulderRNode = sumo_pack_weapon_sumo_shoulder_r_node;
	sumo_pack_weapon_sumo_hip_l_node = ObjectFindEmbeddedChildIndex(handle, SumoHipLText_VA);
	SumoPackWeaponSumoHipLNode = sumo_pack_weapon_sumo_hip_l_node;
	sumo_pack_weapon_sumo_hip_r_node = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(6), SumoHipRText_VA);
	handle = SumoPackWeaponModels(7);
	SumoPackWeaponSumoHipRNode = sumo_pack_weapon_sumo_hip_r_node;
	sumo_pack_weapon_sumo_leg_l01_node = ObjectFindEmbeddedChildIndex(handle, SumoLegL01Text_VA);
	handle = SumoPackWeaponModels(8);
	SumoPackWeaponSumoLegL01Node = sumo_pack_weapon_sumo_leg_l01_node;
	sumo_pack_weapon_sumo_leg_l03_node = ObjectFindEmbeddedChildIndex(handle, SumoLegL03Text_VA);
	SumoPackWeaponSumoLegL03Node = sumo_pack_weapon_sumo_leg_l03_node;
	sumo_pack_weapon_sumo_leg_r01_node = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(9), SumoLegR01Text_VA);
	handle = SumoPackWeaponModels(10);
	SumoPackWeaponSumoLegR01Node = sumo_pack_weapon_sumo_leg_r01_node;
	sumo_pack_weapon_sumo_leg_r03_node = ObjectFindEmbeddedChildIndex(handle, SumoLegR03Text_VA);
	handle = SumoPackWeaponModels(12);
	SumoPackWeaponSumoLegR03Node = sumo_pack_weapon_sumo_leg_r03_node;
	sumo_pack_weapon_sumo_wrist_l_node = ObjectFindEmbeddedChildIndex(handle, SumoWristLText_VA);
	SumoPackWeaponSumoWristLNode = sumo_pack_weapon_sumo_wrist_l_node;
	sumo_pack_weapon_sumo_wrist_r_node = ObjectFindEmbeddedChildIndex(SumoPackWeaponModels(14), SumoWristRText_VA);
	SumoPackWeaponSumoWristRNode = sumo_pack_weapon_sumo_wrist_r_node;
	spread_slot = MissileLauncherData_volley_spread_VA(SumoPackWeaponLaunchers_VA) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SumoPackWeaponLaunchers_VA);
	edi = 0x3F800000u;
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = ebx;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = edi;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			spread_slot += 0xCu;
			t1 = slots_left;
			slots_left = t1 - 1u;
		} while (t1 != 1u);
		tube_node_slot += ebx;
	} while ((int32_t)tube_node_slot < 0x21D8BC);
	leg_l01_node = SumoPackWeaponSumoLegL01Node;
	shoulder_r_node = SumoPackWeaponSumoShoulderRNode;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[0] = SumoPackWeaponSumoShoulderLNode;
	leg_r01_node = SumoPackWeaponSumoLegR01Node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[2] = leg_l01_node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[3] = leg_r01_node;
	MissileLauncherData_drift_centre(SumoPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_drift_spread(SumoPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_fire_mode(SumoPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_tube_count(SumoPackWeaponLaunchers(0)) = ebx;
	MissileLauncherData_per_tube(SumoPackWeaponLaunchers(0)) = ebx;
	MissileLauncherData_launch_gap(SumoPackWeaponLaunchers(0)) = 0xC8u;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[0] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[1] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[2] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[3] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[4] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[5] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[6] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[7] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[8] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[9] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[10] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[11] = 0.0f;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(0))[1] = shoulder_r_node;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[12] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[13] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[14] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[15] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[16] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[17] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[18] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[19] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[20] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[21] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[22] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[23] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[24] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[25] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[26] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[27] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[28] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[29] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[30] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[31] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[32] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[33] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[34] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[35] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[36] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[37] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[38] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[39] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[40] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[41] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[42] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[43] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[44] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[45] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[46] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(0))[47] = 0.0f;
	spread_slot = MissileLauncherData_volley_spread_VA(SumoPackWeaponLaunchers(1)) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SumoPackWeaponLaunchers(1));
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = ebx;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = edi;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			spread_slot += 0xCu;
			t2 = slots_left;
			slots_left = t2 - 1u;
		} while (t2 != 1u);
		tube_node_slot += ebx;
	} while ((int32_t)tube_node_slot < 0x21DB34);
	chest_r_node = SumoPackWeaponSumoChestRNode;
	leg_l03_node = SumoPackWeaponSumoLegL03Node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[0] = SumoPackWeaponSumoChestLNode;
	leg_r03_node = SumoPackWeaponSumoLegR03Node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[1] = chest_r_node;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[2] = leg_l03_node;
	MissileLauncherData_drift_centre(SumoPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_drift_spread(SumoPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_fire_mode(SumoPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_tube_count(SumoPackWeaponLaunchers(1)) = ebx;
	MissileLauncherData_per_tube(SumoPackWeaponLaunchers(1)) = ebx;
	MissileLauncherData_launch_gap(SumoPackWeaponLaunchers(1)) = 0xC8u;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[0] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[1] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[2] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[3] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[4] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[5] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[6] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[7] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[8] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[9] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[10] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[11] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[12] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[13] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[14] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[15] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[16] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[17] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[18] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[19] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[20] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[21] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[22] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[23] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[24] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[25] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[26] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[27] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[28] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[29] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[30] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[31] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[32] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[33] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[34] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[35] = 0.0f;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(1))[3] = leg_r03_node;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[36] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[37] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[38] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[39] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[40] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[41] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[42] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[43] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[44] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[45] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[46] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(1))[47] = 0.0f;
	spread_slot = MissileLauncherData_volley_spread_VA(SumoPackWeaponLaunchers(2)) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SumoPackWeaponLaunchers(2));
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = ebx;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = edi;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			spread_slot += 0xCu;
			t3 = slots_left;
			slots_left = t3 - 1u;
		} while (t3 != 1u);
		tube_node_slot += ebx;
	} while ((int32_t)tube_node_slot < 0x21DDAC);
	shoulder_l_node = SumoPackWeaponSumoShoulderLNode;
	hip_l_node = SumoPackWeaponSumoHipLNode;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[1] = SumoPackWeaponSumoShoulderRNode;
	backpack_model = SumoPackWeaponModels(0);
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[0] = shoulder_l_node;
	hip_r_node = SumoPackWeaponSumoHipRNode;
	MissileLauncherData_drift_centre(SumoPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_drift_spread(SumoPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_fire_mode(SumoPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_tube_count(SumoPackWeaponLaunchers(2)) = ebx;
	MissileLauncherData_per_tube(SumoPackWeaponLaunchers(2)) = ebx;
	MissileLauncherData_launch_gap(SumoPackWeaponLaunchers(2)) = 0xC8u;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[0] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[1] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[2] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[3] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[4] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[5] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[6] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[7] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[8] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[9] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[10] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[11] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[12] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[13] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[14] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[15] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[16] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[17] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[18] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[19] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[20] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[21] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[22] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[23] = 0.0f;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[2] = hip_l_node;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[24] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[25] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[26] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[27] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[28] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[29] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[30] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[31] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[32] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[33] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[34] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[35] = 0.0f;
	MissileLauncherData_tube_nodes(SumoPackWeaponLaunchers(2))[3] = hip_r_node;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[36] = -1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[37] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[38] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[39] = -0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[40] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[41] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[42] = 0.33f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[43] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[44] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[45] = 1.0;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[46] = 0.0f;
	MissileLauncherData_volley_spread(SumoPackWeaponLaunchers(2))[47] = 0.0f;
	sumo_pack_weapon_sumo_jetpack_effect_l_node = ObjectFindEmbeddedChildIndex(backpack_model, SumoJetpackEffectLText_VA);
	handle = SumoPackWeaponModels(0);
	SumoPackWeaponSumoJetpackEffectLNode = sumo_pack_weapon_sumo_jetpack_effect_l_node;
	sumo_pack_weapon_sumo_jetpack_effect_r_node = ObjectFindEmbeddedChildIndex(handle, SumoJetpackEffectRText_VA);
	SumoPackWeaponSumoJetpackEffectRNode = sumo_pack_weapon_sumo_jetpack_effect_r_node;
	if (type_flags_2 == 8u)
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
	WeaponSpec_min_range(SumoPackWeaponSpec_VA) = PackWeaponConstants_min_range_VA(SumoPackWeaponConstants_VA);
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
	uint32_t eax = 0, ignored = 0, ignored_3 = 0, super_veritech_pack_weapon_model_entry = 0;

	super_veritech_pack_weapon_model_entry = SuperVeritechPackWeaponModels_VA;
	do
	{
		vcObjectRelease(MEM32(super_veritech_pack_weapon_model_entry));
		super_veritech_pack_weapon_model_entry += 4u;
	} while ((int32_t)super_veritech_pack_weapon_model_entry < 0x21E2EC);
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
	uint32_t embedded_child_index = 0, model_2 = 0;

	model_2 = model;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SVBackboostersText_VA);
	SuperVeritechPackWeaponModelNodes(0) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SVLegboosterLText_VA);
	SuperVeritechPackWeaponModelNodes(1) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SVLegboosterRText_VA);
	SuperVeritechPackWeaponModelNodes(2) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SVArmboosterLText_VA);
	SuperVeritechPackWeaponModelNodes(3) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, SVArmboosterRText_VA);
	SuperVeritechPackWeaponModelNodes(4) = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, GuardianMisslesLeftText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[0] = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, GuardianMisslesRightText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[1] = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, MisslesLeftText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[0] = embedded_child_index;
	embedded_child_index = ObjectFindEmbeddedChildIndex(model_2, MisslesRightText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[1] = embedded_child_index;
}

/* The SuperVeritechPackWeapon type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t SuperVeritechPackWeapon_Startup(void)
{
	uint32_t back_missile_l_node = 0, back_missile_r_node = 0, back_missile_r_node_2 = 0, ebx = 0, embedded_child_index = 0, esi = 0, handle = 0, multi_sub_object_handle = 0, per_tube = 0, slots_left = 0, spread_slot = 0, super_veritech_pack_weapon_model_entry = 0, super_veritech_pack_weapon_sv_back_missile_l_node = 0, super_veritech_pack_weapon_sv_back_missile_r_node = 0, super_veritech_pack_weapon_sv_exhaust_effect_l_node = 0, super_veritech_pack_weapon_sv_exhaust_effect_r_node = 0, tube_count = 0, tube_node_slot = 0, type_flags = 0, vf1ax_model = 0;
	uint32_t type_flags_2 = 0, vf1ax_model_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	type_flags = LevelObjectGetTypeFlags();
	type_flags_2 = type_flags;
	SuperVeritechPackWeaponPieceCount = 5u;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SvBackboostersText_VA);
	SuperVeritechPackWeaponModels(0) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SvLegboosterLText_VA);
	SuperVeritechPackWeaponModels(1) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SvLegboosterRText_VA);
	SuperVeritechPackWeaponModels(2) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SvArmboosterLText_VA);
	SuperVeritechPackWeaponModels(3) = multi_sub_object_handle;
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SvArmboosterRText_VA);
	SuperVeritechPackWeaponModels(4) = multi_sub_object_handle;
	esi = 0u;
	super_veritech_pack_weapon_model_entry = SuperVeritechPackWeaponModels_VA;
	do
	{
		vcSceneObjectChangeFlags(MEM32(super_veritech_pack_weapon_model_entry), 0x14u, esi);
		super_veritech_pack_weapon_model_entry += 4u;
	} while ((int32_t)super_veritech_pack_weapon_model_entry < 0x21E2EC);
	multi_sub_object_handle = vcMultiSubObjectCreateByName(SuperVeritechPackWeaponVf1axText_VA);
	vf1ax_model = multi_sub_object_handle;
	vf1ax_model_2 = vf1ax_model;
	SuperVeritechPackWeaponFindModelNodes(vf1ax_model);
	super_veritech_pack_weapon_sv_back_missile_l_node = ObjectFindEmbeddedChildIndex(SuperVeritechPackWeaponModels(0), SVBackMissileLText_VA);
	handle = SuperVeritechPackWeaponModels(0);
	SuperVeritechPackWeaponSVBackMissileLNode = super_veritech_pack_weapon_sv_back_missile_l_node;
	super_veritech_pack_weapon_sv_back_missile_r_node = ObjectFindEmbeddedChildIndex(handle, SVBackMissileRText_VA);
	SuperVeritechPackWeaponSVBackMissileRNode = super_veritech_pack_weapon_sv_back_missile_r_node;
	spread_slot = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers_VA) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers_VA);
	ebx = 0x3F800000u;
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = 4u;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = ebx;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			t1 = slots_left;
			slots_left = t1 - 1u;
			spread_slot += 0xCu;
		} while (t1 != 1u);
		tube_node_slot += 4u;
	} while ((int32_t)tube_node_slot < 0x21E3BC);
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(0)) = esi;
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(0)) = 2u;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(0)) = 4u;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(0)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(0)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(0)) = 0xC8u;
	embedded_child_index = ObjectFindEmbeddedChildIndex(vf1ax_model, GuardianMisslesLeftText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[0] = embedded_child_index;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[0] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[1] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[2] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[3] = 0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[4] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[5] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[6] = -0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[7] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[8] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[9] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[10] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[11] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[0] = 0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[1] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[2] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[3] = 0.15f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[4] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[5] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[6] = -0.15f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[7] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[8] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[9] = -0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[10] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[11] = 0.0f;
	embedded_child_index = ObjectFindEmbeddedChildIndex(vf1ax_model, GuardianMisslesRightText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(0))[1] = embedded_child_index;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[12] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[13] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[14] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[15] = -0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[16] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[17] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[18] = 0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[19] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[20] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[21] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[22] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(0))[23] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[12] = -0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[13] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[14] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[15] = -0.15f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[16] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[17] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[18] = 0.15f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[19] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[20] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[21] = 0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[22] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(0))[23] = 0.0f;
	spread_slot = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers(1)) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers(1));
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = 4u;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = ebx;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			t2 = slots_left;
			slots_left = t2 - 1u;
			spread_slot += 0xCu;
		} while (t2 != 1u);
		tube_node_slot += 4u;
	} while ((int32_t)tube_node_slot < 0x21E634);
	back_missile_r_node = SuperVeritechPackWeaponSVBackMissileRNode;
	tube_count = 2u;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(1))[0] = SuperVeritechPackWeaponSVBackMissileLNode;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(1))[1] = back_missile_r_node;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(1)) = esi;
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(1)) = 2u;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(1)) = 4u;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(1)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(1)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(1)) = 0xC8u;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[0] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[1] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[2] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[3] = 0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[4] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[5] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[6] = -0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[7] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[8] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[9] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[10] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[11] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[0] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[1] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[2] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[3] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[4] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[5] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[6] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[7] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[8] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[9] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[10] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[11] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[12] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[13] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[14] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[15] = -0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[16] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[17] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[18] = 0.33f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[19] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[20] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[21] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[22] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(1))[23] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[12] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[13] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[14] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[15] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[16] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[17] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[18] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[19] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[20] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[21] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[22] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(1))[23] = 0.0f;
	spread_slot = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers(2)) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers(2));
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = 4u;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = ebx;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			t3 = slots_left;
			slots_left = t3 - 1u;
			spread_slot += 0xCu;
		} while (t3 != 1u);
		tube_node_slot += 4u;
	} while ((int32_t)tube_node_slot < 0x21E8AC);
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(2)) = tube_count;
	per_tube = 3u;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(2)) = esi;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(2)) = 3u;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(2)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(2)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(2)) = 0xC8u;
	embedded_child_index = ObjectFindEmbeddedChildIndex(vf1ax_model_2, MisslesLeftText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[0] = embedded_child_index;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[0] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[1] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[2] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[3] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[4] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[5] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[6] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[7] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[8] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[0] = 0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[1] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[2] = -2.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[3] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[4] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[5] = -2.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[6] = -0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[7] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[8] = -2.0;
	embedded_child_index = ObjectFindEmbeddedChildIndex(vf1ax_model_2, MisslesRightText_VA);
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(2))[1] = embedded_child_index;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[12] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[13] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[14] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[15] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[16] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[17] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[18] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[19] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(2))[20] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[12] = -0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[13] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[14] = -2.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[15] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[16] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[17] = -2.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[18] = 0.4f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[19] = -3.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(2))[20] = -2.0;
	spread_slot = MissileLauncherData_volley_spread_VA(SuperVeritechPackWeaponLaunchers(3)) + 0x8u;
	tube_node_slot = MissileLauncherData_tube_nodes_VA(SuperVeritechPackWeaponLaunchers(3));
	do
	{
		MEM32(tube_node_slot - 0x10u) = esi;
		MEM32(tube_node_slot) = 0xFFFFFFFFu;
		slots_left = 4u;
		do
		{
			MEM32(spread_slot - 8u) = esi;
			MEM32(spread_slot - 4u) = esi;
			MEM32(spread_slot) = esi;
			MEM32(spread_slot + 0xB8u) = esi;
			MEM32(spread_slot + 0xBCu) = esi;
			MEM32(spread_slot + 0xC0u) = ebx;
			MEM32(spread_slot + 0x178u) = esi;
			MEM32(spread_slot + 0x17Cu) = esi;
			MEM32(spread_slot + 0x180u) = esi;
			t4 = slots_left;
			slots_left = t4 - 1u;
			spread_slot += 0xCu;
		} while (t4 != 1u);
		tube_node_slot += 4u;
	} while ((int32_t)tube_node_slot < 0x21EB24);
	back_missile_l_node = SuperVeritechPackWeaponSVBackMissileLNode;
	back_missile_r_node_2 = SuperVeritechPackWeaponSVBackMissileRNode;
	MissileLauncherData_fire_mode(SuperVeritechPackWeaponLaunchers(3)) = esi;
	MissileLauncherData_tube_count(SuperVeritechPackWeaponLaunchers(3)) = 2u;
	MissileLauncherData_per_tube(SuperVeritechPackWeaponLaunchers(3)) = per_tube;
	MissileLauncherData_drift_centre(SuperVeritechPackWeaponLaunchers(3)) = 0x15Eu;
	MissileLauncherData_drift_spread(SuperVeritechPackWeaponLaunchers(3)) = 0x64u;
	MissileLauncherData_launch_gap(SuperVeritechPackWeaponLaunchers(3)) = 0xC8u;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(3))[0] = back_missile_l_node;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[0] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[1] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[2] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[3] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[4] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[5] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[6] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[7] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[8] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[0] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[1] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[2] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[3] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[4] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[5] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[6] = -12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[7] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[8] = 0.0f;
	MissileLauncherData_tube_nodes(SuperVeritechPackWeaponLaunchers(3))[1] = back_missile_r_node_2;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[12] = -1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[13] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[14] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[15] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[16] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[17] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[18] = 1.0;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[19] = 0.0f;
	MissileLauncherData_volley_spread(SuperVeritechPackWeaponLaunchers(3))[20] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[12] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[13] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[14] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[15] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[16] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[17] = 0.0f;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[18] = 12.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[19] = 5.0;
	MissileLauncherData_tube_offsets(SuperVeritechPackWeaponLaunchers(3))[20] = 0.0f;
	vcObjectRelease(vf1ax_model_2);
	super_veritech_pack_weapon_sv_exhaust_effect_l_node = ObjectFindEmbeddedChildIndex(SuperVeritechPackWeaponModels(0), SVExhaustEffectLText_VA);
	handle = SuperVeritechPackWeaponModels(0);
	SuperVeritechPackWeaponSVExhaustEffectLNode = super_veritech_pack_weapon_sv_exhaust_effect_l_node;
	super_veritech_pack_weapon_sv_exhaust_effect_r_node = ObjectFindEmbeddedChildIndex(handle, SVExhaustEffectRText_VA);
	SuperVeritechPackWeaponSVExhaustEffectRNode = super_veritech_pack_weapon_sv_exhaust_effect_r_node;
	if (type_flags_2 == 8u)
		return GameObjectTypeUse(4u, 0x1Bu);
	GameObjectTypeUse(4u, 0x39u);
	GameObjectTypeUse(4u, 0x1Bu);
	GameObjectTypeUse(per_tube, 9u);
	GameObjectTypeUse(per_tube, 0xAu);
	GameObjectTypeUse(per_tube, 5u);
	return GameObjectTypeUse(per_tube, 6u);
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
	WeaponSpec_min_range(SuperVeritechPackWeaponSpec_VA) = PackWeaponConstants_min_range_VA(SuperVeritechPackWeaponConstants_VA);
	WeaponSpec_range(SuperVeritechPackWeaponSpec_VA) = PackWeaponConstants_range_VA(SuperVeritechPackWeaponConstants_VA);
	WeaponSpec_damage(SuperVeritechPackWeaponSpec_VA) = SuperVeritechPackWeaponConstants_VA;
}

/* Creates two EffectCreateInstance effects (id 0x1B) at the object's scene attachment nodes (offsets
   0x5C and 0x60) and stores their handles at offsets 0x20 and 0x24 when the handle's class code is 0xC
   or 0xD. */
uint32_t ArmourPackWeaponCreateThrusts(uint32_t object_handle)
{
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_handle = 0, eax = 0, edi = 0, effect_handle = 0, ignored = 0, ignored_2 = 0, piece_scene = 0;
	uint32_t t1 = 0;

	eax = GameObjectLastHandle;
	armour_pack_weapon_handle = object_handle;
	if (armour_pack_weapon_handle != eax)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &eax, &ignored, &ignored_2);
		armour_pack_weapon = eax;
	}
	else
		armour_pack_weapon = GameObjectLastObject;
	if (armour_pack_weapon != 0u)
	{
		t1 = ((int32_t)armour_pack_weapon_handle >> 11) & 0x7Fu;
		edi = t1 - 0xCu;
		if (t1 == 0xCu || edi == 1u)
		{
			EffectCreateInstance(0x1Bu, ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0], MEM32(ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x5Cu), 0u, 0u, 0u, 0u, &effect_handle, &ignored);
			piece_scene = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0];
			ArmourPackWeapon_thrust_effects(armour_pack_weapon)[0] = effect_handle;
			EffectCreateInstance(0x1Bu, piece_scene, MEM32(ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x60u), 0u, 0u, 0u, 0u, &eax, &ignored);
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
	uint32_t armour_pack_weapon = 0, eax = 0, ignored = 0, ignored_2 = 0, thrust_effect_handle = 0;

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
		thrust_effect_handle = ArmourPackWeapon_thrust_effects(armour_pack_weapon)[1];
		ArmourPackWeapon_thrust_effects(armour_pack_weapon)[0] = 0u;
		GameObjectDestroy(thrust_effect_handle, &eax, &ignored, &ignored_2);
		ArmourPackWeapon_thrust_effects(armour_pack_weapon)[1] = 0u;
	}
	return eax;
}

/* Gives the two thrust effects an armour pack weapon holds (+0x20 and +0x24) the boost
   ThrustEffectSetBoost takes; VeritechUpdate calls it for the pack the veritech wears
   (Veritech.pack_weapon, +0x2A4) with the same value it gives its own two thrusts. */
void ArmourPackWeaponSetThrustBoost(uint32_t weapon_handle, uint32_t boost)
{
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_2 = 0, armour_pack_weapon_handle = 0, boost_2 = 0, ignored = 0, ignored_2 = 0;

	armour_pack_weapon_handle = weapon_handle;
	if (armour_pack_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &armour_pack_weapon, &ignored, &ignored_2);
		armour_pack_weapon_2 = armour_pack_weapon;
	}
	else
		armour_pack_weapon_2 = GameObjectLastObject;
	if (armour_pack_weapon_2 != 0u)
	{
		boost_2 = boost;
		ThrustEffectSetBoost(ArmourPackWeapon_thrust_effects(armour_pack_weapon_2)[0], boost_2);
		ThrustEffectSetBoost(ArmourPackWeapon_thrust_effects(armour_pack_weapon_2)[1], boost_2);
	}
}

typedef volatile struct
{
	uint32_t at_0[2];
} SumoPackWeaponFireMissiles_Locals;

/* The sumo pack's missile volley: at the owner's targets from one of two launchers in turn, with the
   owner's accuracy. */
uint32_t SumoPackWeaponFireMissiles(uint32_t weapon_handle)
{
	SumoPackWeaponFireMissiles_Locals *local = NULL;
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_2 = 0, armour_pack_weapon_handle = 0, entity = 0, entity_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, launcher_index = 0, missiles_fired = 0, next_launcher = 0, next_launcher_2 = 0, next_launcher_3 = 0, owner_2 = 0, target_total = 0;
	uint32_t stack = 0, target_count = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x28u;
	frame = g_esp;
	local = (SumoPackWeaponFireMissiles_Locals *)XBOX_PTR(frame);
	armour_pack_weapon_handle = weapon_handle;
	if (armour_pack_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &armour_pack_weapon, &ignored, &ignored_2);
		armour_pack_weapon_2 = armour_pack_weapon;
	}
	else
		armour_pack_weapon_2 = GameObjectLastObject;
	owner_2 = Weapon_owner(armour_pack_weapon_2);
	if (owner_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	local->at_0[0] = 1u;
	local->at_0[1] = 2u;
	if (entity_2 == 0u || (armour_pack_weapon_handle & 0x3F800u) != 0x6800u)
	{
		g_esp = g_esp + 0x28u;
		return 0u;
	}
	EntityScaleBySkill(Weapon_owner(armour_pack_weapon_2), float_to_bits((float)FLOAT_AT(EntitySpec_accuracy_second(Entity_spec(entity_2)))), 0x3E99999Au);
	target_total = ObjectGetTargetHandles(entity_2, Entity_missile_volley(entity_2), frame + 8u);
	if ((((uint8_t)Entity_motion_flags(entity_2)) & 1u) != 0u)
	{
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[0], 8u, 4u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, target_total, frame + 8u, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	target_total--;
	if (target_total > 3u)
	{
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	switch (target_total)
	{
	case 0:
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 8u, 4u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, frame + 8u, &missiles_fired, &ignored_4);
		if (missiles_fired == 0u)
		{
			g_esp = g_esp + 0x28u;
			return 1u;
		}
		t1 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t1;
		if ((int32_t)t1 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		g_esp = g_esp + 0x28u;
		return 1u;
	case 1:
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 8u, 4u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, frame + 8u, &ignored_3, &entity_2);
		t2 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t2;
		if ((int32_t)t2 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		stack = frame + 0xCu;
		target_count = 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + next_launcher * 4u))], 8u, 4u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, stack, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_3 = t3;
		if ((int32_t)t3 < 0)
			next_launcher_3 = ((next_launcher_3 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_3;
		g_esp = g_esp + 0x28u;
		return 1u;
	case 2:
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 8u, 4u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, frame + 8u, &ignored_3, &entity_2);
		t4 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t4;
		if ((int32_t)t4 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		launcher_index = MEM32(frame + next_launcher * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)launcher_index], 8u, 4u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, frame + 0x10u, &ignored_3, &ignored_4);
		t5 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_2 = t5;
		if ((int32_t)t5 < 0)
			next_launcher_2 = ((next_launcher_2 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_2;
		g_esp = g_esp + 0x28u;
		return 1u;
	case 3:
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 8u, 4u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, frame + 8u, &ignored_3, &entity_2);
		t6 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t6;
		if ((int32_t)t6 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		stack = frame + 0x10u;
		target_count = 2u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + next_launcher * 4u))], 8u, 4u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, stack, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_3 = t3;
		if ((int32_t)t3 < 0)
			next_launcher_3 = ((next_launcher_3 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_3;
		g_esp = g_esp + 0x28u;
		return 1u;
	}
	unreachable();
}

/* For the armour pack weapon's scene object of the slot in edi (+0x44 + 4 per slot): places it at the
   attach transform of the slot (SceneObjectGetAttachedTransform, SceneObjectSetTransform), attaches it
   with vcSceneObjectAttach and marks it unused with ObjectStopFade. Its caller makes five of them. */
void ArmourPackWeaponAttachSceneObject(uint32_t handle, uint32_t object, uint32_t slot, uint32_t arg0)
{
	uint32_t attach_bone = 0, frame = 0, ignored = 0, ignored_2 = 0, piece_index = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	piece_index = arg0;
	SceneObjectGetAttachedTransform(handle, MEM32(ArmourPackWeapon_pack_record(object) + piece_index * 4u + 0x9Cu), frame + 0xCu, frame, &ignored, &ignored_2);
	SceneObjectSetTransform(ArmourPackWeapon_slot_scenes(object)[(int32_t)slot], frame + 0xCu, frame);
	attach_bone = ObjectGetAttachPointBone(handle, MEM32(ArmourPackWeapon_pack_record(object) + piece_index * 4u + 0x9Cu));
	vcSceneObjectAttach(ArmourPackWeapon_slot_scenes(object)[(int32_t)slot], handle, attach_bone);
	ObjectStopFade(ArmourPackWeapon_slot_scenes(object)[(int32_t)slot]);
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
void ArmourPackWeaponCreate(uint32_t object, uint32_t handle, uint32_t data)
{
	uint16_t flags = 0;
	uint32_t armour_pack_weapon = 0, ebp = 0, edi = 0, entity = 0, entity_handle = 0, frame = 0, handle_2 = 0, i = 0, ignored = 0, ignored_2 = 0, missile_launcher = 0, missile_launcher_handle = 0, missile_launcher_handle_2 = 0, missiles_ptr = 0, owner = 0, pack_record = 0, piece_slot = 0, type_flags = 0, weapon_handle = 0, weapon_start = 0;
	uint32_t stack = 0, ammo_2 = 0, entity_handle_4 = 0, type_2 = 0, missiles_ptr_2 = 0, entity_handle_5 = 0, type_3 = 0, owner_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	weapon_start = data;
	armour_pack_weapon = object;
	handle_2 = handle;
	type_flags = LevelObjectGetTypeFlags();
	MEM32(frame) = type_flags;
	Weapon_owner(armour_pack_weapon) = WeaponStart_owner(weapon_start);
	Weapon_model(armour_pack_weapon) = WeaponStart_model(weapon_start);
	Weapon_node(armour_pack_weapon) = WeaponStart_node(weapon_start);
	Weapon_shell_node(armour_pack_weapon) = WeaponStart_shell_node(weapon_start);
	owner = Weapon_owner(armour_pack_weapon);
	Weapon_ammo(armour_pack_weapon) = WeaponStart_ammo(weapon_start);
	owner_2 = owner;
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		stack = entity;
	}
	else
		stack = GameObjectLastObject;
	t1 = ((int32_t)handle_2 >> 11) & 0x7Fu;
	edi = t1 - 0xCu;
	if (t1 == 0xCu)
	{
		SuperVeritechPackWeaponFindModelNodes(WeaponStart_model(weapon_start));
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0u, 0u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 1u, 1u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 2u, 2u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 3u, 3u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 4u, 4u);
		edi = stack;
		if (edi != 0u && (MEM32(MEM32(edi + 0x2C4u) + 0xF98u) != 0u || (MEM8(frame) & 8u) == 0u))
		{
			flags = (uint16_t)Entity_flags(edi);
			entity_handle = owner_2;
			edi += 0xB0u;
			ammo_2 = edi;
			entity_handle_4 = entity_handle;
			if ((int8_t)(flags >> 8) >= 0)
			{
				weapon_handle = WeaponCreate(5u, entity_handle_4, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, ammo_2);
				ArmourPackWeapon_launchers(armour_pack_weapon)[0] = weapon_handle;
				weapon_handle = WeaponCreate(5u, entity_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, edi);
				ArmourPackWeapon_launchers(armour_pack_weapon)[1] = weapon_handle;
				weapon_handle = WeaponCreate(6u, entity_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, edi);
				ammo_2 = edi;
				entity_handle_4 = entity_handle;
				type_2 = 6u;
			}
			else
			{
				weapon_handle = WeaponCreate(9u, entity_handle_4, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, ammo_2);
				ArmourPackWeapon_launchers(armour_pack_weapon)[0] = weapon_handle;
				weapon_handle = WeaponCreate(9u, entity_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, edi);
				ArmourPackWeapon_launchers(armour_pack_weapon)[1] = weapon_handle;
				weapon_handle = WeaponCreate(0xAu, entity_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, edi);
				ammo_2 = edi;
				entity_handle_4 = entity_handle;
				type_2 = 0xAu;
			}
			ArmourPackWeapon_launchers(armour_pack_weapon)[2] = weapon_handle;
			weapon_handle = WeaponCreate(type_2, entity_handle_4, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, ammo_2);
			data = ArmourPackWeapon_pack_record(armour_pack_weapon) + 0xD8u;
			missile_launcher_handle_2 = ArmourPackWeapon_launchers(armour_pack_weapon)[0];
			ArmourPackWeapon_launchers(armour_pack_weapon)[3] = weapon_handle;
			MissileLauncherSetData(missile_launcher_handle_2, data);
			MissileLauncherSetData(ArmourPackWeapon_launchers(armour_pack_weapon)[1], ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x350u);
			MissileLauncherSetData(ArmourPackWeapon_launchers(armour_pack_weapon)[2], ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x5C8u);
			MissileLauncherSetData(ArmourPackWeapon_launchers(armour_pack_weapon)[3], ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x840u);
			missile_launcher_handle = ArmourPackWeapon_launchers(armour_pack_weapon)[1];
			if (missile_launcher_handle != GameObjectLastHandle)
				GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
			else
				missile_launcher = GameObjectLastObject;
			if (missile_launcher != 0u)
			{
				MissileLauncher_tube_models(missile_launcher)[0] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0];
				MissileLauncher_tube_models(missile_launcher)[1] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0];
			}
			missile_launcher_handle = ArmourPackWeapon_launchers(armour_pack_weapon)[3];
			if (missile_launcher_handle != GameObjectLastHandle)
				GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
			else
				missile_launcher = GameObjectLastObject;
			if (missile_launcher != 0u)
			{
				MissileLauncher_tube_models(missile_launcher)[0] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0];
				MissileLauncher_tube_models(missile_launcher)[1] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0];
			}
		}
	}
	else if (edi == 1u)
	{
		SumoPackWeaponFindModelNodes(WeaponStart_model(weapon_start));
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0u, 0u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 1u, 1u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 2u, 2u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 3u, 3u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 4u, 4u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 5u, 5u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 6u, 6u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 7u, 7u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 8u, 8u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 9u, 9u);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0xAu, 0xAu);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0xBu, 0xBu);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0xCu, 0xCu);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0xDu, 0xDu);
		ArmourPackWeaponAttachSceneObject(WeaponStart_model(weapon_start), armour_pack_weapon, 0xEu, 0xEu);
		entity = stack;
		if (entity != 0u && (MEM32(MEM32(entity + 0x2C4u) + 0xF98u) != 0u || (MEM8(frame) & 8u) == 0u))
		{
			entity_handle = owner_2;
			missiles_ptr = entity + 0xB0u;
			ammo_2 = missiles_ptr;
			entity_handle_4 = entity_handle;
			if ((int8_t)(Entity_flags(entity) >> 8) >= 0)
			{
				weapon_handle = WeaponCreate(5u, entity_handle_4, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, ammo_2);
				ArmourPackWeapon_launchers(armour_pack_weapon)[0] = weapon_handle;
				weapon_handle = WeaponCreate(5u, entity_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, missiles_ptr);
				missiles_ptr_2 = missiles_ptr;
				entity_handle_5 = entity_handle;
				type_3 = 5u;
			}
			else
			{
				weapon_handle = WeaponCreate(9u, entity_handle_4, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, ammo_2);
				ArmourPackWeapon_launchers(armour_pack_weapon)[0] = weapon_handle;
				weapon_handle = WeaponCreate(9u, entity_handle, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, missiles_ptr);
				missiles_ptr_2 = missiles_ptr;
				entity_handle_5 = entity_handle;
				type_3 = 9u;
			}
			ArmourPackWeapon_launchers(armour_pack_weapon)[1] = weapon_handle;
			weapon_handle = WeaponCreate(type_3, entity_handle_5, 0u, 0xFFFFFFFFu, 0xFFFFFFFFu, missiles_ptr_2);
			pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon);
			ArmourPackWeapon_launchers(armour_pack_weapon)[2] = weapon_handle;
			MissileLauncherSetData(ArmourPackWeapon_launchers(armour_pack_weapon)[0], pack_record + 0xD8u);
			MissileLauncherSetData(ArmourPackWeapon_launchers(armour_pack_weapon)[1], ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x350u);
			MissileLauncherSetData(ArmourPackWeapon_launchers(armour_pack_weapon)[2], ArmourPackWeapon_pack_record(armour_pack_weapon) + 0x5C8u);
			missile_launcher_handle = ArmourPackWeapon_launchers(armour_pack_weapon)[0];
			if (missile_launcher_handle != GameObjectLastHandle)
				GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
			else
				missile_launcher = GameObjectLastObject;
			if (missile_launcher != 0u)
			{
				MissileLauncher_tube_models(missile_launcher)[0] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[3];
				MissileLauncher_tube_models(missile_launcher)[1] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[4];
				MissileLauncher_tube_models(missile_launcher)[2] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[7];
				MissileLauncher_tube_models(missile_launcher)[3] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[9];
			}
			missile_launcher_handle = ArmourPackWeapon_launchers(armour_pack_weapon)[1];
			if (missile_launcher_handle != GameObjectLastHandle)
				GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
			else
				missile_launcher = GameObjectLastObject;
			if (missile_launcher != 0u)
			{
				MissileLauncher_tube_models(missile_launcher)[0] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[1];
				MissileLauncher_tube_models(missile_launcher)[1] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[1];
				MissileLauncher_tube_models(missile_launcher)[2] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[8];
				MissileLauncher_tube_models(missile_launcher)[3] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[10];
			}
			missile_launcher_handle = ArmourPackWeapon_launchers(armour_pack_weapon)[2];
			if (missile_launcher_handle != GameObjectLastHandle)
				GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
			else
				missile_launcher = GameObjectLastObject;
			if (missile_launcher != 0u)
			{
				MissileLauncher_tube_models(missile_launcher)[0] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[3];
				MissileLauncher_tube_models(missile_launcher)[1] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[4];
				MissileLauncher_tube_models(missile_launcher)[2] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[5];
				MissileLauncher_tube_models(missile_launcher)[3] = ArmourPackWeapon_slot_scenes(armour_pack_weapon)[6];
			}
		}
	}
	ebp = 0u;
	i = 0u;
	if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)) <= 0)
	{
		ArmourPackWeapon_next_launcher(armour_pack_weapon) = ebp;
		ArmourPackWeapon_clones_time(armour_pack_weapon) = ebp;
		ArmourPackWeapon_pieces_fading(armour_pack_weapon) = ebp;
		g_esp = g_esp + 4u;
		return;
	}
	piece_slot = armour_pack_weapon + 0x44u;
	do
	{
		vcSceneObjectChangeFlags(MEM32(piece_slot), ebp, 0x14u);
		vcSceneObjectSetUser(MEM32(piece_slot), owner_2);
		vcSceneObjectSetCollisionGroups(MEM32(piece_slot), 0x1010u);
		piece_slot += 4u;
		i++;
	} while ((int32_t)i < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)));
	ArmourPackWeapon_next_launcher(armour_pack_weapon) = ebp;
	ArmourPackWeapon_clones_time(armour_pack_weapon) = ebp;
	ArmourPackWeapon_pieces_fading(armour_pack_weapon) = ebp;
	g_esp = g_esp + 4u;
}

/* Picks a model descriptor by the selector bits of its argument (SuperVeritechPackWeaponGetSpec when the
   selector is 0xC, SumoPackWeaponGetSpec when it is 0xD, otherwise the descriptor already at offset
   0x1C), stores it at offsets 0x1C and 0x0, then clones each of its scene objects with vcObjectClone
   into the array at offset 0x44 and clears the part handles at 0x28 and 0x20. */
void ArmourPackWeaponCreatePieces(uint32_t handle, uint32_t object)
{
	uint32_t clone_handle = 0, eax = 0, i = 0, model_offset = 0, pack_record = 0, piece_slot = 0, thrust_effects = 0;
	uint32_t t1 = 0;

	t1 = ((int32_t)handle >> 11) & 0x7Fu;
	eax = t1 - 0xCu;
	if (t1 == 0xCu)
		pack_record = SuperVeritechPackWeaponGetSpec();
	else
	{
		if (eax != 1u)
		{
			pack_record = ArmourPackWeapon_pack_record(object);
			Weapon_weapon_spec(object) = pack_record;
			i = 0u;
			if (ArmourPackRecord_piece_count(pack_record) <= 0)
			{
				x86_rep_stos32(object + 0x28u, 0u, 7u);
				thrust_effects = object + 0x20u;
				MEM32(thrust_effects) = 0u;
				MEM32(thrust_effects + 4u) = 0u;
				return;
			}
			model_offset = 0x20u;
			piece_slot = object + 0x44u;
			do
			{
				clone_handle = vcObjectClone(MEM32(ArmourPackWeapon_pack_record(object) + model_offset));
				MEM32(piece_slot) = clone_handle;
				model_offset += 4u;
				piece_slot += 4u;
				i++;
			} while ((int32_t)i < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(object)));
			x86_rep_stos32(object + 0x28u, 0u, 7u);
			thrust_effects = object + 0x20u;
			MEM32(thrust_effects) = 0u;
			MEM32(thrust_effects + 4u) = 0u;
			return;
		}
		pack_record = SumoPackWeaponGetSpec();
	}
	ArmourPackWeapon_pack_record(object) = pack_record;
	pack_record = ArmourPackWeapon_pack_record(object);
	Weapon_weapon_spec(object) = pack_record;
	i = 0u;
	if (ArmourPackRecord_piece_count(pack_record) <= 0)
	{
		x86_rep_stos32(object + 0x28u, 0u, 7u);
		thrust_effects = object + 0x20u;
		MEM32(thrust_effects) = 0u;
		MEM32(thrust_effects + 4u) = 0u;
		return;
	}
	model_offset = 0x20u;
	piece_slot = object + 0x44u;
	do
	{
		clone_handle = vcObjectClone(MEM32(ArmourPackWeapon_pack_record(object) + model_offset));
		MEM32(piece_slot) = clone_handle;
		model_offset += 4u;
		piece_slot += 4u;
		i++;
	} while ((int32_t)i < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(object)));
	x86_rep_stos32(object + 0x28u, 0u, 7u);
	thrust_effects = object + 0x20u;
	MEM32(thrust_effects) = 0u;
	MEM32(thrust_effects + 4u) = 0u;
}

/* Detaches every cloned scene object at offset 0x44 with vcSceneObjectChangeFlags, vcSceneObjectAttach
   and vcSceneObjectSetUser, destroys the seven game objects at offset 0x28 and the two at offset 0x20
   with GameObjectDestroy, and clears the field at offset 8 of its second argument. */
uint32_t ArmourPackWeaponClear(uint32_t object, uint32_t entry)
{
	uint32_t eax = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, launcher_handle = 0, launcher_slot = 0, piece_slot = 0, slots_left = 0, thrust_slot = 0;
	uint32_t entry_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	entry_2 = entry;
	i = 0u;
	if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(object)) > 0)
	{
		piece_slot = object + 0x44u;
		do
		{
			vcSceneObjectChangeFlags(MEM32(piece_slot), 0x14u, 0u);
			vcSceneObjectAttach(MEM32(piece_slot), 0u, 0xFFFFFFFFu);
			vcSceneObjectSetUser(MEM32(piece_slot), 0u);
			i++;
			piece_slot += 4u;
		} while ((int32_t)i < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(object)));
	}
	launcher_slot = object + 0x28u;
	slots_left = 7u;
	do
	{
		launcher_handle = MEM32(launcher_slot);
		if (launcher_handle != 0u)
		{
			GameObjectDestroy(launcher_handle, &ignored, &ignored_2, &ignored_3);
			MEM32(launcher_slot) = 0u;
		}
		launcher_slot += 4u;
		t1 = slots_left;
		slots_left = t1 - 1u;
	} while (t1 != 1u);
	thrust_slot = object + 0x20u;
	slots_left = 2u;
	do
	{
		eax = MEM32(thrust_slot);
		if (eax != 0u)
		{
			GameObjectDestroy(eax, &eax, &ignored_2, &ignored_3);
			MEM32(thrust_slot) = 0u;
		}
		thrust_slot += 4u;
		t2 = slots_left;
		slots_left = t2 - 1u;
	} while (t2 != 1u);
	GameObjectEntry_update(entry_2) = 0u;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle (or GameObjectLastObject) and calls
   vcSceneObjectChangeFlags on every cloned scene object at offset 0x44, passing flags 0x14/0 when its
   second argument is 0 and 0x10/4 otherwise. */
uint32_t ArmourPackWeaponSetVisible(uint32_t object_handle, uint32_t visible)
{
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_2 = 0, armour_pack_weapon_handle = 0, i = 0, ignored = 0, ignored_2 = 0, pack_record = 0, piece_slot = 0, visible_2 = 0;
	uint32_t clear = 0, set = 0, handle_2 = 0;

	armour_pack_weapon_handle = object_handle;
	if (armour_pack_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &armour_pack_weapon, &ignored, &ignored_2);
		armour_pack_weapon_2 = armour_pack_weapon;
	}
	else
		armour_pack_weapon_2 = GameObjectLastObject;
	pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon_2);
	i = 0u;
	if (ArmourPackRecord_piece_count(pack_record) <= 0)
		return pack_record;
	visible_2 = visible;
	piece_slot = armour_pack_weapon_2 + 0x44u;
	do
	{
		if (visible_2 == 0u)
		{
			clear = 0u;
			set = 0x14u;
			handle_2 = MEM32(piece_slot);
		}
		else
		{
			clear = 4u;
			set = 0x10u;
			handle_2 = MEM32(piece_slot);
		}
		vcSceneObjectChangeFlags(handle_2, set, clear);
		pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon_2);
		i++;
		piece_slot += 4u;
	} while ((int32_t)i < ArmourPackRecord_piece_count(pack_record));
	return pack_record;
}

/* Resolves a GameObject handle and marks each of its scene objects used with ObjectFadeIn when used is
   nonzero, otherwise calls ObjectFadeOut. */
void ArmourPackWeaponSetPiecesUsed(uint32_t object_handle, uint32_t used, uint32_t arg2)
{
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_2 = 0, armour_pack_weapon_handle = 0, fade_time = 0, i = 0, ignored = 0, ignored_2 = 0, piece_slot = 0;
	uint32_t fade_time_2 = 0, used_2 = 0;

	used_2 = used;
	armour_pack_weapon_handle = object_handle;
	if (armour_pack_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &armour_pack_weapon, &ignored, &ignored_2);
		armour_pack_weapon_2 = armour_pack_weapon;
	}
	else
		armour_pack_weapon_2 = GameObjectLastObject;
	i = 0u;
	if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon_2)) <= 0)
		return;
	fade_time = arg2;
	piece_slot = armour_pack_weapon_2 + 0x44u;
	do
	{
		fade_time_2 = fade_time;
		if (used_2 == 0u)
			ObjectFadeOut(MEM32(piece_slot), fade_time_2);
		else
			ObjectFadeIn(MEM32(piece_slot), fade_time_2);
		i++;
		piece_slot += 4u;
	} while ((int32_t)i < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon_2)));
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t at_8[3];
	uint32_t at_14[3];
	uint8_t gap_20[24];
	float at_38[9];
} SuperVeritechPackWeaponFireGuardian_Locals;

/* Fires the guardian's pack volley: six missiles at each of up to five targets, its two launchers taking
   turns. */
uint32_t SuperVeritechPackWeaponFireGuardian(uint32_t pack_handle, uint32_t target_total, uint32_t target_list)
{
	SuperVeritechPackWeaponFireGuardian_Locals *local = NULL;
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_2 = 0, armour_pack_weapon_handle = 0, eax = 0, entity = 0, entity_2 = 0, first_targets = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, launcher_index = 0, missiles_fired = 0, next_launcher = 0, next_launcher_2 = 0, owner = 0;
	uint32_t targets_2 = 0, target_count = 0, target_list_2 = 0, target_total_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (SuperVeritechPackWeaponFireGuardian_Locals *)XBOX_PTR(frame);
	target_total_2 = target_total;
	target_list_2 = target_list;
	armour_pack_weapon_handle = pack_handle;
	if (armour_pack_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &armour_pack_weapon, &ignored, &ignored_2);
		armour_pack_weapon_2 = armour_pack_weapon;
	}
	else
		armour_pack_weapon_2 = GameObjectLastObject;
	owner = Weapon_owner(armour_pack_weapon_2);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	local->at_8[0] = 0xC1400000u;
	local->at_8[1] = 0x40A00000u;
	local->at_8[2] = 0u;
	local->at_14[0] = 0x41400000u;
	local->at_14[1] = 0x40A00000u;
	local->at_14[2] = 0u;
	local->at_0[0] = 0u;
	local->at_0[1] = 1u;
	if (entity_2 == 0u || (armour_pack_weapon_handle & 0x3F800u) != 0x6000u)
	{
		g_esp = g_esp + 0x5Cu;
		return 0u;
	}
	EntityScaleBySkill(Weapon_owner(armour_pack_weapon_2), float_to_bits((float)FLOAT_AT(EntitySpec_accuracy_second(Entity_spec(entity_2)))), 0x3E99999Au);
	local->at_38[0] = Entity_orientation(entity_2)[0];
	local->at_38[1] = Entity_orientation(entity_2)[1];
	local->at_38[2] = Entity_orientation(entity_2)[2];
	local->at_38[3] = Entity_orientation(entity_2)[3];
	local->at_38[4] = Entity_orientation(entity_2)[4];
	local->at_38[5] = Entity_orientation(entity_2)[5];
	local->at_38[6] = Entity_orientation(entity_2)[6];
	local->at_38[7] = Entity_orientation(entity_2)[7];
	local->at_38[8] = Entity_orientation(entity_2)[8];
	MatrixRotateZ(frame + 0x38u, float_to_bits((float)x87_round((double)Entity_roll_angle(entity_2) * 0.017453292f)));
	Matrix3x3MultiplyVector(frame + 0x20u, frame + 0x38u, frame + 8u);
	Matrix3x3MultiplyVector(frame + 0x2Cu, frame + 0x38u, frame + 0x14u);
	eax = target_total_2 - 1u;
	if (eax > 4u)
	{
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	switch (eax)
	{
	case 0:
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, target_list_2, &missiles_fired, &ignored_4);
		if (missiles_fired == 0u)
		{
			g_esp = g_esp + 0x5Cu;
			return 1u;
		}
		t1 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t1;
		if ((int32_t)t1 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 1:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, first_targets, &ignored_3, &entity_2);
		t2 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t2;
		if ((int32_t)t2 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 4u;
		target_count = 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + next_launcher * 4u))], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_2 = t3;
		if ((int32_t)t3 < 0)
			next_launcher_2 = ((next_launcher_2 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_2;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 2:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, first_targets, &ignored_3, &entity_2);
		t4 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t4;
		if ((int32_t)t4 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 8u;
		target_count = 1u;
		launcher_index = MEM32(frame + next_launcher * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)launcher_index], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 3:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, first_targets, &ignored_3, &entity_2);
		t5 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t5;
		if ((int32_t)t5 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 8u;
		target_count = 2u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + next_launcher * 4u))], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_2 = t3;
		if ((int32_t)t3 < 0)
			next_launcher_2 = ((next_launcher_2 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_2;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 4:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 3u, first_targets, &ignored_3, &entity_2);
		t6 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t6;
		if ((int32_t)t6 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 8u;
		target_count = 2u;
		launcher_index = MEM32(frame + next_launcher * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)launcher_index], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	unreachable();
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t at_8[3];
	uint32_t at_14[3];
	uint8_t gap_20[24];
	float at_38[9];
} SuperVeritechPackWeaponFireFighter_Locals;

/* Fires the fighter's pack volley: six missiles at each of up to five targets, its two launchers taking
   turns. */
uint32_t SuperVeritechPackWeaponFireFighter(uint32_t owner_handle, uint32_t target_total, uint32_t target_list)
{
	SuperVeritechPackWeaponFireFighter_Locals *local = NULL;
	uint32_t armour_pack_weapon = 0, armour_pack_weapon_2 = 0, armour_pack_weapon_handle = 0, eax = 0, entity = 0, entity_2 = 0, first_targets = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, launcher_index = 0, missiles_fired = 0, next_launcher = 0, next_launcher_2 = 0, owner = 0;
	uint32_t targets_2 = 0, target_count = 0, target_list_2 = 0, target_total_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x5Cu;
	frame = g_esp;
	local = (SuperVeritechPackWeaponFireFighter_Locals *)XBOX_PTR(frame);
	target_total_2 = target_total;
	target_list_2 = target_list;
	armour_pack_weapon_handle = owner_handle;
	if (armour_pack_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(armour_pack_weapon_handle, &armour_pack_weapon, &ignored, &ignored_2);
		armour_pack_weapon_2 = armour_pack_weapon;
	}
	else
		armour_pack_weapon_2 = GameObjectLastObject;
	owner = Weapon_owner(armour_pack_weapon_2);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	local->at_8[0] = 0xC1200000u;
	local->at_8[1] = 0x40400000u;
	local->at_8[2] = 0xC0000000u;
	local->at_14[0] = 0x41200000u;
	local->at_14[1] = 0x40400000u;
	local->at_14[2] = 0xC0000000u;
	local->at_0[0] = 2u;
	local->at_0[1] = 3u;
	if (entity_2 == 0u || (armour_pack_weapon_handle & 0x3F800u) != 0x6000u)
	{
		g_esp = g_esp + 0x5Cu;
		return 0u;
	}
	EntityScaleBySkill(Weapon_owner(armour_pack_weapon_2), float_to_bits((float)FLOAT_AT(EntitySpec_accuracy_second(Entity_spec(entity_2)))), 0x3E99999Au);
	local->at_38[0] = Entity_orientation(entity_2)[0];
	local->at_38[1] = Entity_orientation(entity_2)[1];
	local->at_38[2] = Entity_orientation(entity_2)[2];
	local->at_38[3] = Entity_orientation(entity_2)[3];
	local->at_38[4] = Entity_orientation(entity_2)[4];
	local->at_38[5] = Entity_orientation(entity_2)[5];
	local->at_38[6] = Entity_orientation(entity_2)[6];
	local->at_38[7] = Entity_orientation(entity_2)[7];
	local->at_38[8] = Entity_orientation(entity_2)[8];
	MatrixRotateZ(frame + 0x38u, float_to_bits((float)x87_round((double)Entity_roll_angle(entity_2) * 0.017453292f)));
	Matrix3x3MultiplyVector(frame + 0x20u, frame + 0x38u, frame + 8u);
	Matrix3x3MultiplyVector(frame + 0x2Cu, frame + 0x38u, frame + 0x14u);
	eax = target_total_2 - 1u;
	if (eax > 4u)
	{
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	switch (eax)
	{
	case 0:
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, target_list_2, &missiles_fired, &ignored_4);
		if (missiles_fired == 0u)
		{
			g_esp = g_esp + 0x5Cu;
			return 1u;
		}
		t1 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t1;
		if ((int32_t)t1 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 1:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 1u, first_targets, &ignored_3, &entity_2);
		t2 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t2;
		if ((int32_t)t2 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 4u;
		target_count = 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + next_launcher * 4u))], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_2 = t3;
		if ((int32_t)t3 < 0)
			next_launcher_2 = ((next_launcher_2 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_2;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 2:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, first_targets, &ignored_3, &entity_2);
		t4 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t4;
		if ((int32_t)t4 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 8u;
		target_count = 1u;
		launcher_index = MEM32(frame + next_launcher * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)launcher_index], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 3:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 2u, first_targets, &ignored_3, &entity_2);
		t5 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t5;
		if ((int32_t)t5 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 8u;
		target_count = 2u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + next_launcher * 4u))], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		t3 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher_2 = t3;
		if ((int32_t)t3 < 0)
			next_launcher_2 = ((next_launcher_2 - 1u) | 0xFFFFFFFEu) + 1u;
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher_2;
		g_esp = g_esp + 0x5Cu;
		return 1u;
	case 4:
		first_targets = target_list_2;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)(MEM32(frame + ArmourPackWeapon_next_launcher(armour_pack_weapon_2) * 4u))], 6u, 2u, Entity_flags(entity_2) & 0x10u, 0x3F800000u, 0x3F800000u, 3u, first_targets, &ignored_3, &entity_2);
		t6 = (ArmourPackWeapon_next_launcher(armour_pack_weapon_2) + 1u) & 0x80000001u;
		next_launcher = t6;
		if ((int32_t)t6 < 0)
			next_launcher = ((next_launcher - 1u) | 0xFFFFFFFEu) + 1u;
		targets_2 = first_targets + 0xCu;
		target_count = 2u;
		launcher_index = MEM32(frame + next_launcher * 4u);
		ArmourPackWeapon_next_launcher(armour_pack_weapon_2) = next_launcher;
		WeaponFireMissiles(ArmourPackWeapon_launchers(armour_pack_weapon_2)[(int32_t)launcher_index], 6u, 2u, MEM32(entity_2 + 4u) & 0x10u, 0x3F800000u, 0x3F800000u, target_count, targets_2, &ignored_3, &ignored_4);
		g_esp = g_esp + 0x5Cu;
		return 1u;
	}
	unreachable();
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
	uint8_t gap_C[12];
	uint32_t velocity_slot;
	uint32_t at_1C[3];
} ArmourPackWeaponUpdateEjected_Locals;

/* Resolves the object from the handle at its argument with GameObjectFromHandle and, when it exists,
   composes each clone's transform from vcSceneObjectGetTransform with MatrixSetEulerAngles and
   Matrix3x3Multiply to create scene objects through SceneObjectSetTransform, releases them through
   ObjectFadeOut when the clone flag is unset, and calls GameObjectDestroy on the handle when the object
   is gone. */
uint32_t ArmourPackWeaponUpdateEjected(uint32_t entry, uint32_t object, uint32_t time)
{
	ArmourPackWeaponUpdateEjected_Locals *local = NULL;
	uint32_t armour_pack_record = 0, armour_pack_weapon = 0, entity = 0, frame = 0, gravity_step = 0, handle = 0, i = 0, ignored = 0, ignored_2 = 0, owner = 0, pack_record = 0, piece_position = 0, piece_position_2 = 0, piece_slot = 0, piece_slot_2 = 0, piece_velocity = 0, piece_velocity_2 = 0, piece_velocity_3 = 0, pieces_done = 0, velocity_slot = 0;
	uint32_t stack = 0, time_2 = 0;
	double gravity = 0, y = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (ArmourPackWeaponUpdateEjected_Locals *)XBOX_PTR(frame);
	time_2 = time;
	handle = GameObjectEntry_handle(entry);
	armour_pack_weapon = object;
	owner = Weapon_owner(armour_pack_weapon);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	local->at_0 = 0u;
	local->at_4.u = 0u;
	local->at_8 = 0u;
	if (entity == 0u)
	{
		GameObjectDestroy(handle, &entity, &ignored, &ignored_2);
		g_esp = g_esp + 0x94u;
		return entity;
	}
	gravity = LevelGravityGet();
	pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon);
	stack = 0u;
	local->at_4.f = (float)x87_round(gravity * 0.0005445f);
	if (ArmourPackRecord_piece_count(pack_record) > 0)
	{
		local->at_1C[1] = frame + 0xCu;
		local->at_1C[2] = frame + 0xCu;
		local->at_1C[0] = frame;
		velocity_slot = armour_pack_weapon + 0x88u;
		piece_slot = armour_pack_weapon + 0x44u;
		do
		{
			vcSceneObjectGetTransform(MEM32(piece_slot), frame + 0x70u, frame + 0xCu);
			MatrixSetEulerAngles(frame + 0x4Cu, MEM32(velocity_slot + 0xB8u), MEM32(velocity_slot + 0xB4u), MEM32(velocity_slot + 0xBCu));
			Matrix3x3Multiply(frame + 0x28u, frame + 0x70u, frame + 0x4Cu);
			piece_position_2 = local->at_1C[1];
			piece_velocity_2 = velocity_slot;
			piece_position = local->at_1C[2];
			y = x87_round((double)Vector3_y(piece_position_2) + (double)Vector3_y(piece_velocity_2));
			t1 = x87_round((double)Vector3_z(piece_position_2) + (double)Vector3_z(piece_velocity_2));
			Vector3_x(piece_position) = (float)x87_round((double)Vector3_x(piece_position_2) + (double)Vector3_x(piece_velocity_2));
			Vector3_y(piece_position) = (float)y;
			Vector3_z(piece_position) = (float)t1;
			SceneObjectSetTransform(MEM32(piece_slot), frame + 0x28u, frame + 0xCu);
			local->velocity_slot = velocity_slot;
			piece_velocity_3 = local->velocity_slot;
			gravity_step = local->at_1C[0];
			piece_velocity = velocity_slot;
			y = x87_round((double)Vector3_y(piece_velocity_3) + (double)Vector3_y(gravity_step));
			t2 = x87_round((double)Vector3_z(piece_velocity_3) + (double)Vector3_z(gravity_step));
			Vector3_x(piece_velocity) = (float)x87_round((double)Vector3_x(piece_velocity_3) + (double)Vector3_x(gravity_step));
			Vector3_y(piece_velocity) = (float)y;
			Vector3_z(piece_velocity) = (float)t2;
			pieces_done = stack + 1u;
			piece_slot += 4u;
			velocity_slot += 0xCu;
			stack = pieces_done;
		} while ((int32_t)pieces_done < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)));
	}
	armour_pack_record = ArmourPackWeapon_pieces_fading(armour_pack_weapon);
	if (armour_pack_record != 0u || time_2 < ArmourPackWeapon_clones_time(armour_pack_weapon))
	{
		g_esp = g_esp + 0x94u;
		return armour_pack_record;
	}
	armour_pack_record = ArmourPackWeapon_pack_record(armour_pack_weapon);
	i = 0u;
	if (ArmourPackRecord_piece_count(armour_pack_record) > 0)
	{
		piece_slot_2 = armour_pack_weapon + 0x44u;
		do
		{
			ObjectFadeOut(MEM32(piece_slot_2), 0x5DCu);
			armour_pack_record = ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon));
			i++;
			piece_slot_2 += 4u;
		} while ((int32_t)i < (int32_t)armour_pack_record);
	}
	ArmourPackWeapon_pieces_fading(armour_pack_weapon) = 1u;
	g_esp = g_esp + 0x94u;
	return armour_pack_record;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	uint32_t at_30[5];
	uint32_t vector3;    /* Vector3 * */
	uint32_t vector3_2;    /* Vector3 * */
	uint32_t at_4C[7];
	uint8_t gap_68[8];
	uint32_t at_70;
	uint8_t gap_74[8];
	uint32_t at_7C;
	uint8_t gap_80[8];
	uint32_t at_88;
	uint32_t pieces_done;
	union { uint32_t u; float f; } at_90;
	uint8_t gap_94[24];
	uint32_t at_AC;
	uint32_t piece_forward_y;
	uint32_t piece_forward_z;
	union { uint32_t u; float f; } at_B8;
} ArmourPackWeaponEject_Locals;

/* Ejects the armour pack: detaches its pieces from the owner, gives each a random velocity and spin, and
   makes the effects of their parting. */
uint32_t ArmourPackWeaponEject(uint32_t entry, uint32_t object)
{
	ArmourPackWeaponEject_Locals *local = NULL;
	uint32_t edi = 0, entity = 0, entity_position = 0, entity_velocity = 0, flags = 0, frame = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, piece_count = 0, piece_forward = 0, piece_forward_2 = 0, piece_forward_3 = 0, piece_forward_y = 0, piece_forward_z = 0, piece_offset = 0, piece_offset_2 = 0, piece_offset_3 = 0, piece_position = 0, piece_velocity = 0, piece_velocity_2 = 0, piece_velocity_3 = 0, pieces_done = 0, pieces_total = 0, spin_slot = 0;
	uint32_t object_2 = 0, entry_2 = 0;
	double f0 = 0, f1 = 0, f3 = 0, length = 0, random_spread = 0, y = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0xC0u;
	frame = g_esp;
	local = (ArmourPackWeaponEject_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	object_2 = object;
	edi = object;
	owner = Weapon_owner(edi);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		piece_count = ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(edi));
		local->pieces_done = 0u;
		if ((int32_t)piece_count > 0)
		{
			local->at_4C[3] = frame + 0xACu;
			local->at_30[3] = frame + 0xACu;
			local->vector3_2 = entity + 8u;
			local->at_30[4] = frame + 0x94u;
			local->at_4C[1] = frame + 0xA0u;
			local->at_30[1] = frame + 0xA0u;
			local->at_30[0] = frame + 0xA0u;
			local->at_4C[4] = frame + 0xA0u;
			local->at_4C[6] = frame + 0xA0u;
			local->at_4C[0] = frame + 0xACu;
			spin_slot = edi + 0x140u;
			local->at_4C[2] = frame + 0xACu;
			local->at_30[2] = frame + 0xACu;
			local->vector3 = entity + 0x14u;
			local->at_4C[5] = 0x3D072B02u;
			edi += 0x44u;
			do
			{
				vcSceneObjectAttach(MEM32(edi), 0u, 0xFFFFFFFFu);
				vcSceneObjectSetUser(MEM32(edi), 0u);
				vcSceneObjectChangeFlags(MEM32(edi), 0u, 0x10u);
				vcSceneObjectGetTransform(MEM32(edi), frame + 0x68u, frame + 0x94u);
				piece_forward_y = local->at_7C;
				piece_forward_z = local->at_88;
				local->at_AC = local->at_70;
				local->piece_forward_y = piece_forward_y;
				local->piece_forward_z = piece_forward_z;
				random_spread = vcRandomSpread();
				local->at_B8.f = (float)x87_round(x87_round(random_spread * 3.0) + 12.0);
				piece_forward_3 = local->at_4C[3];
				piece_forward = local->at_30[3];
				y = x87_round((double)Vector3_y(piece_forward_3) * x87_float(local->at_B8.u));
				t1 = x87_round((double)Vector3_z(piece_forward_3) * x87_float(local->at_B8.u));
				Vector3_x(piece_forward) = (float)x87_round((double)Vector3_x(piece_forward_3) * x87_float(local->at_B8.u));
				Vector3_y(piece_forward) = (float)y;
				Vector3_z(piece_forward) = (float)t1;
				piece_position = local->at_30[4];
				entity_position = local->vector3_2;
				piece_offset = local->at_4C[1];
				y = x87_round((double)Vector3_y(piece_position) - (double)Vector3_y(entity_position));
				t2 = x87_round((double)Vector3_z(piece_position) - (double)Vector3_z(entity_position));
				Vector3_x(piece_offset) = (float)x87_round((double)Vector3_x(piece_position) - (double)Vector3_x(entity_position));
				Vector3_y(piece_offset) = (float)y;
				Vector3_z(piece_offset) = (float)t2;
				piece_offset_3 = local->at_30[1];
				t3 = x87_round((double)Vector3_z(piece_offset_3) * (double)Vector3_z(piece_offset_3));
				f0 = x87_round(t3 + x87_round(x87_round((double)Vector3_y(piece_offset_3) * (double)Vector3_y(piece_offset_3)) + x87_round((double)Vector3_x(piece_offset_3) * (double)Vector3_x(piece_offset_3))));
				if (!(0.0f >= f0))
				{
					f0 = x87_round(sqrt(f0));
					f1 = x87_round(1.0 / f0);
					f3 = f1;
					t4 = x87_round((double)Vector3_z(piece_offset_3) * f3);
					t5 = x87_round((double)Vector3_y(piece_offset_3) * f1);
					t6 = x87_round(f3 * (double)Vector3_x(piece_offset_3));
					Vector3_z(piece_offset_3) = (float)t4;
					Vector3_y(piece_offset_3) = (float)t5;
					Vector3_x(piece_offset_3) = (float)t6;
					local->at_90.f = (float)f0;
				}
				else
					local->at_90.f = (float)f0;
				random_spread = vcRandomSpread();
				local->at_B8.f = (float)x87_round(x87_round(random_spread + random_spread) + 1e+01);
				piece_offset_3 = local->at_30[0];
				piece_offset = local->at_4C[4];
				y = x87_round((double)Vector3_y(piece_offset_3) * x87_float(local->at_B8.u));
				t7 = x87_round((double)Vector3_z(piece_offset_3) * x87_float(local->at_B8.u));
				Vector3_x(piece_offset) = (float)x87_round((double)Vector3_x(piece_offset_3) * x87_float(local->at_B8.u));
				Vector3_y(piece_offset) = (float)y;
				Vector3_z(piece_offset) = (float)t7;
				piece_forward_3 = local->at_4C[0];
				piece_offset_2 = local->at_4C[6];
				piece_forward = local->at_4C[2];
				y = x87_round((double)Vector3_y(piece_forward_3) + (double)Vector3_y(piece_offset_2));
				t8 = x87_round((double)Vector3_z(piece_forward_3) + (double)Vector3_z(piece_offset_2));
				Vector3_x(piece_forward) = (float)x87_round((double)Vector3_x(piece_forward_3) + (double)Vector3_x(piece_offset_2));
				Vector3_y(piece_forward) = (float)y;
				Vector3_z(piece_forward) = (float)t8;
				piece_velocity_2 = spin_slot - 0xB8u;
				local->at_B8.u = piece_velocity_2;
				entity_velocity = local->vector3;
				piece_forward_2 = local->at_30[2];
				piece_velocity = local->at_B8.u;
				y = x87_round((double)Vector3_y(entity_velocity) + (double)Vector3_y(piece_forward_2));
				t9 = x87_round((double)Vector3_z(entity_velocity) + (double)Vector3_z(piece_forward_2));
				Vector3_x(piece_velocity) = (float)x87_round((double)Vector3_x(entity_velocity) + (double)Vector3_x(piece_forward_2));
				Vector3_y(piece_velocity) = (float)y;
				Vector3_z(piece_velocity) = (float)t9;
				local->at_90.u = piece_velocity_2;
				local->at_B8.u = piece_velocity_2;
				piece_velocity_3 = local->at_90.u;
				piece_velocity = local->at_B8.u;
				y = x87_round((double)Vector3_y(piece_velocity_3) * x87_float(local->at_4C[5]));
				t10 = x87_round((double)Vector3_z(piece_velocity_3) * x87_float(local->at_4C[5]));
				Vector3_x(piece_velocity) = (float)x87_round((double)Vector3_x(piece_velocity_3) * x87_float(local->at_4C[5]));
				Vector3_y(piece_velocity) = (float)y;
				Vector3_z(piece_velocity) = (float)t10;
				random_spread = vcRandomSpread();
				MEMF(spin_slot - 4u) = (float)x87_round(random_spread * 0.65999997f);
				random_spread = vcRandomSpread();
				MEMF(spin_slot) = (float)x87_round(random_spread * 1.485f);
				random_spread = vcRandomSpread();
				MEMF(spin_slot + 4u) = (float)x87_round(random_spread * 0.32999998f);
				if (!(fabs(x87_float(local->at_7C)) < 1.0))
				{
					MEM32(spin_slot + 0xB0u) = 0u;
					MEM32(spin_slot + 0xB4u) = 0x42B40000u;
					MEM32(spin_slot + 0xB8u) = 0u;
				}
				else
					MatrixGetHeadingPitchRoll(frame + 0x68u, spin_slot + 0xB4u, spin_slot + 0xB0u, spin_slot + 0xB8u);
				length = Vector3NormalizeReturnLength(frame + 0x24u, spin_slot - 0xB8u);
				local->at_90.f = (float)x87_round(length * 30.30303f);
				OrthonormalBasisBuildFromDirection(frame, frame + 0x24u, &ignored_3, &ignored);
				EffectCreateInstance(0x39u, 0u, 0xFFFFFFFFu, float_to_bits((float)x87_round(x87_float(local->at_90.u) * 0.75)), frame + 0x94u, frame, 0u, &ignored_3, &ignored);
				pieces_total = MEM32(ArmourPackWeapon_pack_record(object_2) + 0x1Cu);
				edi += 4u;
				spin_slot += 0xCu;
				pieces_done = local->pieces_done + 1u;
				local->pieces_done = pieces_done;
			} while ((int32_t)pieces_done < (int32_t)pieces_total);
		}
	}
	game_object_entry = entry_2;
	flags = GameObjectEntry_flags(game_object_entry) | 1u;
	GameObjectEntry_next_state(game_object_entry) = 1;
	GameObjectEntry_flags(game_object_entry) = flags;
	g_esp = g_esp + 0xC0u;
	return game_object_entry;
}

/* Runs the super veritech and sumo packs: makes their pieces when created, ejects them on destruction if
   they show, flies the ejected pieces and releases the clones. */
uint32_t ArmourPackWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t armour_pack_weapon = 0, flags = 0, game_object_entry = 0, game_object_message = 0, handle = 0, i = 0, id = 0, slot_scene_ptr = 0, state_2 = 0, weapon_start = 0;
	uint32_t object_2 = 0;
	uint8_t t1 = 0;

	object_2 = object;
	state_2 = state;
	game_object_message = message;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 1u)
			return 0u;
		id = GameObjectMessage_id(game_object_message);
		if (id == 0xFFFDu)
		{
			GameObjectEntry_update(game_object_entry) = ArmourPackWeaponUpdateEjected_VA;
			ArmourPackWeapon_clones_time(object) = time + 0x1F4u;
			GameObjectEntry_timer(game_object_entry) = 0x7D0;
			return state_2;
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
			flags = vcSceneObjectGetFlags(ArmourPackWeapon_slot_scenes(armour_pack_weapon)[0]);
			t1 = flags & 4u;
			weapon_start = data;
			if (t1 != 0u)
			{
				ArmourPackWeaponClear(armour_pack_weapon, game_object_entry);
				return 1u;
			}
			WeaponStart_owner(weapon_start) = 0u;
			ArmourPackWeaponEject(game_object_entry, armour_pack_weapon);
			return 1u;
		}
		if (id != 0xFFFEu)
			return 0u;
		armour_pack_weapon = object;
		i = 0u;
		if (ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)) <= 0)
			return 1u;
		slot_scene_ptr = armour_pack_weapon + 0x44u;
		do
		{
			vcObjectRelease(MEM32(slot_scene_ptr));
			MEM32(slot_scene_ptr) = 0u;
			i++;
			slot_scene_ptr += 4u;
		} while ((int32_t)i < ArmourPackRecord_piece_count(ArmourPackWeapon_pack_record(armour_pack_weapon)));
		return 1u;
	}
	ArmourPackWeaponCreate(object_2, handle, data);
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
	uint32_t pod_officer_arm_cannon_weapon_material = 0;

	vcObjectListCreate(PodOfficerArmCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(PodOfficerArmCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	pod_officer_arm_cannon_weapon_material = vcObjectGet(2u, GunConstants_material_VA(PodOfficerArmCannonWeaponConstants_VA));
	PodOfficerArmCannonWeaponMaterial = pod_officer_arm_cannon_weapon_material;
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
	GunSpec_min_range(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_min_range_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_range(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_range_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_reload(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_reload_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_shots(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_shots_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_life(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_life_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_speed(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_speed_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_length(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_length_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_shot_size(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_color(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_color_VA(PodOfficerArmCannonWeaponConstants_VA);
	GunSpec_unused_after_color(PodOfficerArmCannonWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(PodOfficerArmCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodOfficerArmCannonWeaponSpec_VA) = GunConstants_min_range_VA(PodOfficerArmCannonWeaponConstants_VA);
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
	uint32_t raider_x_machine_gun_weapon_material = 0;

	vcObjectListCreate(RaiderXMachineGunWeaponSounds_VA, 8u, GunConstants_sound_VA(RaiderXMachineGunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	raider_x_machine_gun_weapon_material = vcObjectGet(2u, GunConstants_material_VA(RaiderXMachineGunWeaponConstants_VA));
	RaiderXMachineGunWeaponMaterial = raider_x_machine_gun_weapon_material;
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
	GunSpec_min_range(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_min_range_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_range(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_range_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_reload(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_reload_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_shots(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_shots_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_life(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_life_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_speed(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_speed_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_length(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_length_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_shot_size(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_color(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_color_VA(RaiderXMachineGunWeaponConstants_VA);
	GunSpec_unused_after_color(RaiderXMachineGunWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(RaiderXMachineGunWeaponConstants_VA);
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
	WeaponSpec_min_range(RaiderXMachineGunWeaponSpec_VA) = GunConstants_min_range_VA(RaiderXMachineGunWeaponConstants_VA);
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
	uint32_t mac_ii_arm_weapon_material = 0;

	vcObjectListCreate(MacIIArmWeaponSounds_VA, 8u, GunConstants_sound_VA(MacIIArmWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	mac_ii_arm_weapon_material = vcObjectGet(2u, GunConstants_material_VA(MacIIArmWeaponConstants_VA));
	MacIIArmWeaponMaterial = mac_ii_arm_weapon_material;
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
	GunSpec_min_range(MacIIArmWeaponGunSpec_VA) = GunConstants_min_range_VA(MacIIArmWeaponConstants_VA);
	GunSpec_range(MacIIArmWeaponGunSpec_VA) = GunConstants_range_VA(MacIIArmWeaponConstants_VA);
	GunSpec_reload(MacIIArmWeaponGunSpec_VA) = GunConstants_reload_VA(MacIIArmWeaponConstants_VA);
	GunSpec_shots(MacIIArmWeaponGunSpec_VA) = GunConstants_shots_VA(MacIIArmWeaponConstants_VA);
	GunSpec_life(MacIIArmWeaponGunSpec_VA) = GunConstants_life_VA(MacIIArmWeaponConstants_VA);
	GunSpec_speed(MacIIArmWeaponGunSpec_VA) = GunConstants_speed_VA(MacIIArmWeaponConstants_VA);
	GunSpec_length(MacIIArmWeaponGunSpec_VA) = GunConstants_length_VA(MacIIArmWeaponConstants_VA);
	GunSpec_shot_size(MacIIArmWeaponGunSpec_VA) = GunConstants_shot_size_VA(MacIIArmWeaponConstants_VA);
	GunSpec_color(MacIIArmWeaponGunSpec_VA) = GunConstants_color_VA(MacIIArmWeaponConstants_VA);
	GunSpec_unused_after_color(MacIIArmWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(MacIIArmWeaponConstants_VA);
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
	WeaponSpec_min_range(MacIIArmWeaponSpec_VA) = GunConstants_min_range_VA(MacIIArmWeaponConstants_VA);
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
	uint32_t gladiator_machine_gun_weapon_material = 0;

	vcObjectListCreate(GladiatorMachineGunWeaponSounds_VA, 8u, GunConstants_sound_VA(GladiatorMachineGunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	gladiator_machine_gun_weapon_material = vcObjectGet(2u, GunConstants_material_VA(GladiatorMachineGunWeaponConstants_VA));
	GladiatorMachineGunWeaponMaterial = gladiator_machine_gun_weapon_material;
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
	GunSpec_min_range(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_min_range_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_range(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_range_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_reload(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_reload_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_shots(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_shots_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_life(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_life_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_speed(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_speed_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_length(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_length_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_shot_size(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_color(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_color_VA(GladiatorMachineGunWeaponConstants_VA);
	GunSpec_unused_after_color(GladiatorMachineGunWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(GladiatorMachineGunWeaponConstants_VA);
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
	WeaponSpec_min_range(GladiatorMachineGunWeaponSpec_VA) = GunConstants_min_range_VA(GladiatorMachineGunWeaponConstants_VA);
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
	uint32_t excalibur_machine_gun_weapon_material = 0;

	vcObjectListCreate(ExcaliburMachineGunWeaponSounds_VA, 8u, GunConstants_sound_VA(ExcaliburMachineGunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	excalibur_machine_gun_weapon_material = vcObjectGet(2u, GunConstants_material_VA(ExcaliburMachineGunWeaponConstants_VA));
	ExcaliburMachineGunWeaponMaterial = excalibur_machine_gun_weapon_material;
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
	GunSpec_min_range(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_min_range_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_range(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_range_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_reload(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_reload_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_shots(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_shots_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_life(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_life_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_speed(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_speed_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_length(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_length_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_shot_size(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_color(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_color_VA(ExcaliburMachineGunWeaponConstants_VA);
	GunSpec_unused_after_color(ExcaliburMachineGunWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(ExcaliburMachineGunWeaponConstants_VA);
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
	WeaponSpec_min_range(ExcaliburMachineGunWeaponSpec_VA) = GunConstants_min_range_VA(ExcaliburMachineGunWeaponConstants_VA);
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
	uint32_t fpa_tri_barrel_laser_weapon_material = 0;

	vcObjectListCreate(FPATriBarrelLaserWeaponSounds_VA, 8u, GunConstants_sound_VA(FPATriBarrelLaserWeaponConstants_VA), 0x43FA0000u, 0x451C4000u);
	fpa_tri_barrel_laser_weapon_material = vcObjectGet(2u, GunConstants_material_VA(FPATriBarrelLaserWeaponConstants_VA));
	FPATriBarrelLaserWeaponMaterial = fpa_tri_barrel_laser_weapon_material;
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
	GunSpec_min_range(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_min_range_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_range(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_range_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_reload(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_reload_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_shots(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_shots_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_life(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_life_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_speed(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_speed_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_length(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_length_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_shot_size(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_shot_size_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_color(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_color_VA(FPATriBarrelLaserWeaponConstants_VA);
	GunSpec_unused_after_color(FPATriBarrelLaserWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(FPATriBarrelLaserWeaponConstants_VA);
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
	WeaponSpec_min_range(FPATriBarrelLaserWeaponSpec_VA) = GunConstants_min_range_VA(FPATriBarrelLaserWeaponConstants_VA);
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
	uint32_t fpa_auto_cannon_weapon_material = 0;

	vcObjectListCreate(FPAAutoCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(FPAAutoCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	fpa_auto_cannon_weapon_material = vcObjectGet(2u, GunConstants_material_VA(FPAAutoCannonWeaponConstants_VA));
	FPAAutoCannonWeaponMaterial = fpa_auto_cannon_weapon_material;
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
	GunSpec_min_range(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_min_range_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_range(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_range_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_reload(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_reload_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_shots(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_shots_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_life(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_life_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_speed(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_speed_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_length(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_length_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_shot_size(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_color(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_color_VA(FPAAutoCannonWeaponConstants_VA);
	GunSpec_unused_after_color(FPAAutoCannonWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(FPAAutoCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(FPAAutoCannonWeaponSpec_VA) = GunConstants_min_range_VA(FPAAutoCannonWeaponConstants_VA);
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
	uint32_t male_power_armor_pulse_rifle_weapon_material = 0;

	vcObjectListCreate(MalePowerArmorPulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(MalePowerArmorPulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	male_power_armor_pulse_rifle_weapon_material = vcObjectGet(2u, GunConstants_material_VA(MalePowerArmorPulseRifleWeaponConstants_VA));
	MalePowerArmorPulseRifleWeaponMaterial = male_power_armor_pulse_rifle_weapon_material;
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
	GunSpec_min_range(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_min_range_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_range(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_reload(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_shots(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_life(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_speed(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_length(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_shot_size(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_color(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
	GunSpec_unused_after_color(MalePowerArmorPulseRifleWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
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
	WeaponSpec_min_range(MalePowerArmorPulseRifleWeaponSpec_VA) = GunConstants_min_range_VA(MalePowerArmorPulseRifleWeaponConstants_VA);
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
	uint32_t male_power_armor_impact_cannon_weapon_material = 0;

	vcObjectListCreate(MalePowerArmorImpactCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(MalePowerArmorImpactCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	male_power_armor_impact_cannon_weapon_material = vcObjectGet(2u, GunConstants_material_VA(MalePowerArmorImpactCannonWeaponConstants_VA));
	MalePowerArmorImpactCannonWeaponMaterial = male_power_armor_impact_cannon_weapon_material;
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
	GunSpec_min_range(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_min_range_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_range(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_range_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_reload(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_reload_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_shots(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_shots_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_life(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_life_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_speed(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_speed_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_length(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_length_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_shot_size(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_color(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_color_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
	GunSpec_unused_after_color(MalePowerArmorImpactCannonWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(MalePowerArmorImpactCannonWeaponSpec_VA) = GunConstants_min_range_VA(MalePowerArmorImpactCannonWeaponConstants_VA);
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
	uint32_t fighter_pod_gun_weapon_material = 0;

	vcObjectListCreate(FighterPodGunWeaponSounds_VA, 8u, GunConstants_sound_VA(FighterPodGunWeaponConstants_VA), 0x43FA0000u, 0x451C4000u);
	fighter_pod_gun_weapon_material = vcObjectGet(2u, GunConstants_material_VA(FighterPodGunWeaponConstants_VA));
	FighterPodGunWeaponMaterial = fighter_pod_gun_weapon_material;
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
	GunSpec_min_range(FighterPodGunWeaponGunSpec_VA) = GunConstants_min_range_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_range(FighterPodGunWeaponGunSpec_VA) = GunConstants_range_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_reload(FighterPodGunWeaponGunSpec_VA) = GunConstants_reload_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_shots(FighterPodGunWeaponGunSpec_VA) = GunConstants_shots_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_life(FighterPodGunWeaponGunSpec_VA) = GunConstants_life_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_speed(FighterPodGunWeaponGunSpec_VA) = GunConstants_speed_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_length(FighterPodGunWeaponGunSpec_VA) = GunConstants_length_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_shot_size(FighterPodGunWeaponGunSpec_VA) = GunConstants_shot_size_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_color(FighterPodGunWeaponGunSpec_VA) = GunConstants_color_VA(FighterPodGunWeaponConstants_VA);
	GunSpec_unused_after_color(FighterPodGunWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(FighterPodGunWeaponConstants_VA);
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
	WeaponSpec_min_range(FighterPodGunWeaponSpec_VA) = GunConstants_min_range_VA(FighterPodGunWeaponConstants_VA);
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
	uint32_t zen_warrior_no_armour_pulse_rifle_weapon_material = 0;

	vcObjectListCreate(ZenWarriorNoArmourPulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	zen_warrior_no_armour_pulse_rifle_weapon_material = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA));
	ZenWarriorNoArmourPulseRifleWeaponMaterial = zen_warrior_no_armour_pulse_rifle_weapon_material;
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
	GunSpec_min_range(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_min_range_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_range(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_reload(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_shots(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_life(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_speed(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_length(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_color(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
	GunSpec_unused_after_color(ZenWarriorNoArmourPulseRifleWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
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
	WeaponSpec_min_range(ZenWarriorNoArmourPulseRifleWeaponSpec_VA) = GunConstants_min_range_VA(ZenWarriorNoArmourPulseRifleWeaponConstants_VA);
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
	uint32_t zen_warrior_scavenger_pulse_rifle_weapon_material = 0;

	vcObjectListCreate(ZenWarriorScavengerPulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	zen_warrior_scavenger_pulse_rifle_weapon_material = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA));
	ZenWarriorScavengerPulseRifleWeaponMaterial = zen_warrior_scavenger_pulse_rifle_weapon_material;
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
	GunSpec_min_range(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_min_range_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_range(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_reload(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_shots(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_life(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_speed(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_length(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_color(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
	GunSpec_unused_after_color(ZenWarriorScavengerPulseRifleWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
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
	WeaponSpec_min_range(ZenWarriorScavengerPulseRifleWeaponSpec_VA) = GunConstants_min_range_VA(ZenWarriorScavengerPulseRifleWeaponConstants_VA);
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
	uint32_t zen_warrior_heavy_chaingun_weapon_material = 0;

	vcObjectListCreate(ZenWarriorHeavyChaingunWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorHeavyChaingunWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	zen_warrior_heavy_chaingun_weapon_material = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorHeavyChaingunWeaponConstants_VA));
	ZenWarriorHeavyChaingunWeaponMaterial = zen_warrior_heavy_chaingun_weapon_material;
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
	GunSpec_min_range(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_min_range_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_range(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_reload(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_shots(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_life(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_speed(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_length(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_color(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
	GunSpec_unused_after_color(ZenWarriorHeavyChaingunWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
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
	WeaponSpec_min_range(ZenWarriorHeavyChaingunWeaponSpec_VA) = GunConstants_min_range_VA(ZenWarriorHeavyChaingunWeaponConstants_VA);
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
	uint32_t zen_warrior_lite_pulse_rifle_weapon_material = 0;

	vcObjectListCreate(ZenWarriorLitePulseRifleWeaponSounds_VA, 8u, GunConstants_sound_VA(ZenWarriorLitePulseRifleWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	zen_warrior_lite_pulse_rifle_weapon_material = vcObjectGet(2u, GunConstants_material_VA(ZenWarriorLitePulseRifleWeaponConstants_VA));
	ZenWarriorLitePulseRifleWeaponMaterial = zen_warrior_lite_pulse_rifle_weapon_material;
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
	GunSpec_min_range(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_min_range_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_range(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_range_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_reload(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_reload_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_shots(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_shots_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_life(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_life_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_speed(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_speed_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_length(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_length_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_shot_size(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_shot_size_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_color(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_color_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
	GunSpec_unused_after_color(ZenWarriorLitePulseRifleWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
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
	WeaponSpec_min_range(ZenWarriorLitePulseRifleWeaponSpec_VA) = GunConstants_min_range_VA(ZenWarriorLitePulseRifleWeaponConstants_VA);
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
	uint32_t pod_auto_cannon_weapon_material = 0;

	vcObjectListCreate(PodAutoCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(PodAutoCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	pod_auto_cannon_weapon_material = vcObjectGet(2u, GunConstants_material_VA(PodAutoCannonWeaponConstants_VA));
	PodAutoCannonWeaponMaterial = pod_auto_cannon_weapon_material;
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
	GunSpec_min_range(PodAutoCannonWeaponGunSpec_VA) = GunConstants_min_range_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_range(PodAutoCannonWeaponGunSpec_VA) = GunConstants_range_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_reload(PodAutoCannonWeaponGunSpec_VA) = GunConstants_reload_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_shots(PodAutoCannonWeaponGunSpec_VA) = GunConstants_shots_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_life(PodAutoCannonWeaponGunSpec_VA) = GunConstants_life_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_speed(PodAutoCannonWeaponGunSpec_VA) = GunConstants_speed_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_length(PodAutoCannonWeaponGunSpec_VA) = GunConstants_length_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_shot_size(PodAutoCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_color(PodAutoCannonWeaponGunSpec_VA) = GunConstants_color_VA(PodAutoCannonWeaponConstants_VA);
	GunSpec_unused_after_color(PodAutoCannonWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(PodAutoCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodAutoCannonWeaponSpec_VA) = GunConstants_min_range_VA(PodAutoCannonWeaponConstants_VA);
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
	uint32_t pod_particle_cannon_weapon_material = 0;

	vcObjectListCreate(PodParticleCannonWeaponSounds_VA, 8u, GunConstants_sound_VA(PodParticleCannonWeaponConstants_VA), 0x43C80000u, 0x44FA0000u);
	pod_particle_cannon_weapon_material = vcObjectGet(2u, GunConstants_material_VA(PodParticleCannonWeaponConstants_VA));
	PodParticleCannonWeaponMaterial = pod_particle_cannon_weapon_material;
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
	GunSpec_min_range(PodParticleCannonWeaponGunSpec_VA) = GunConstants_min_range_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_range(PodParticleCannonWeaponGunSpec_VA) = GunConstants_range_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_reload(PodParticleCannonWeaponGunSpec_VA) = GunConstants_reload_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_shots(PodParticleCannonWeaponGunSpec_VA) = GunConstants_shots_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_life(PodParticleCannonWeaponGunSpec_VA) = GunConstants_life_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_speed(PodParticleCannonWeaponGunSpec_VA) = GunConstants_speed_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_length(PodParticleCannonWeaponGunSpec_VA) = GunConstants_length_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_shot_size(PodParticleCannonWeaponGunSpec_VA) = GunConstants_shot_size_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_color(PodParticleCannonWeaponGunSpec_VA) = GunConstants_color_VA(PodParticleCannonWeaponConstants_VA);
	GunSpec_unused_after_color(PodParticleCannonWeaponGunSpec_VA) = GunConstants_unused_after_alert_radius_VA(PodParticleCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodParticleCannonWeaponSpec_VA) = GunConstants_min_range_VA(PodParticleCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(PodOfficerSledMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(PodOfficerSledMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(FPAMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(FPAMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(PlayerRDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(PlayerRDFHeavyMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(PlayerRDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(PlayerRDFLightMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(ZenHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(ZenHeavyMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(ZenLightMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(ZenLightMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(RDFHeavyMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(RDFHeavyMissileLauncherWeaponConstants_VA);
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
	WeaponSpec_min_range(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_min_range_VA(RDFLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_range(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_range_VA(RDFLightMissileLauncherWeaponConstants_VA);
	WeaponSpec_damage(RDFLightMissileLauncherWeaponSpec_VA) = RDFLightMissileLauncherWeaponConstants_VA;
	WeaponSpec_alert_radius(RDFLightMissileLauncherWeaponSpec_VA) = LauncherConstants_alert_radius_VA(RDFLightMissileLauncherWeaponConstants_VA);
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[2];
	uint32_t position_z;
	uint8_t gap_18[12];
	float velocity_x;
	float at_28;
	float velocity_z;
	uint8_t gap_30[16];
	uint32_t at_40;
	uint8_t gap_44[4];
	uint32_t owner;    /* the handle of an Entity */
} FlareWeaponFire_Locals;

/* Rounds FLOAT_AT(MEM32(esi)) times ebx+0x4C into a fire interval, and when WeaponFireCheck accepts the
   shot, subtracts the interval from esi+0x14, builds a transform through SceneObjectGetAttachedTransform
   and MatrixGetHeadingPitchRoll, creates the flare GameObject with GameObjectCreate and sets ebx+0x50. */
void FlareWeaponFire(uint32_t shot, uint32_t weapon, uint32_t time)
{
	FlareWeaponFire_Locals *local = NULL;
	uint32_t ammo = 0, can_fire = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, node = 0, owner = 0, position_x = 0, position_z = 0, time_2 = 0;
	float stack = 0;
	float velocity_x = 0, velocity_z = 0;
	double f0 = 0;

	g_esp = g_esp - 0x8Cu;
	frame = g_esp;
	local = (FlareWeaponFire_Locals *)XBOX_PTR(frame);
	time_2 = time;
	f0 = x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(weapon))) * (double)WeaponShot_cost_scale(shot));
	WeaponShot_fired(shot) = 0u;
	stack = (float)f0;
	can_fire = WeaponFireCheck(weapon, time_2, MEM32(Weapon_ammo(weapon)), float_to_bits(stack));
	if (can_fire != 0u)
	{
		ammo = Weapon_ammo(weapon);
		MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - stack);
		model = Weapon_model(weapon);
		x86_rep_stos32(frame + 0xCu, 0u, 0x17u);
		node = Weapon_node(weapon);
		Weapon_last_shot(weapon) = time_2;
		SceneObjectGetAttachedTransform(model, node, frame + 0x68u, frame, &ignored, &ignored_2);
		MatrixGetHeadingPitchRoll(frame + 0x68u, frame + 0x18u, frame + 0x1Cu, frame + 0x20u);
		position_x = local->at_0[0];
		position_z = local->at_0[2];
		local->at_C[1] = local->at_0[1];
		local->at_28 = Vector3_y(WeaponShot_velocity_VA(shot));
		local->at_C[0] = position_x;
		velocity_x = Vector3_x(WeaponShot_velocity_VA(shot));
		local->position_z = position_z;
		velocity_z = Vector3_z(WeaponShot_velocity_VA(shot));
		local->velocity_x = velocity_x;
		owner = Weapon_owner(weapon);
		local->velocity_z = velocity_z;
		local->at_40 = 0u;
		local->owner = owner;
		GameObjectCreate(2u, 0x45u, frame + 0xCu, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		Weapon_last_shot(weapon) = time_2;
		WeaponShot_fired(shot) = 1u;
	}
	g_esp = g_esp + 0x8Cu;
}

/* The FlareWeapon type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t FlareWeapon_StateMachine(uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_message = 0, id = 0, weapon = 0, weapon_start = 0;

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
	weapon_start = data;
	weapon = object;
	Weapon_owner(weapon) = WeaponStart_owner(weapon_start);
	Weapon_model(weapon) = WeaponStart_model(weapon_start);
	Weapon_node(weapon) = WeaponStart_node(weapon_start);
	Weapon_shell_node(weapon) = WeaponStart_shell_node(weapon_start);
	Weapon_ammo(weapon) = WeaponStart_ammo(weapon_start);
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
	WeaponSpec_min_range(FlareWeaponSpec_VA) = LauncherConstants_min_range_VA(FlareWeaponConstants_VA);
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
	uint32_t armd_turret_cannon_weapon_material = 0;

	armd_turret_cannon_weapon_material = vcObjectGet(2u, TurretCannonConstants_material_VA(ARMDTurretCannonWeaponConstants_VA));
	ARMDTurretCannonWeaponMaterial = armd_turret_cannon_weapon_material;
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
	WeaponSpec_min_range(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_min_range_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_range(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_damage(ARMDTurretCannonWeaponSpec_VA) = ARMDTurretCannonWeaponConstants_VA;
	WeaponSpec_speed(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ARMDTurretCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ARMDTurretCannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ARMDTurretCannonWeaponConstants_VA);
	x86_rep_stos32(ARMDTurretCannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_damage(ARMDTurretCannonWeaponTurretCannonSpec_VA) = ARMDTurretCannonWeaponConstants_VA;
	TurretCannonSpec_cost(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ARMDTurretCannonWeaponConstants_VA);
	TurretCannonSpec_min_range(ARMDTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_min_range_VA(ARMDTurretCannonWeaponConstants_VA);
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
	uint32_t zen_recon_ship_cannon_weapon_material = 0;

	zen_recon_ship_cannon_weapon_material = vcObjectGet(2u, TurretCannonConstants_material_VA(ZenReconShipCannonWeaponConstants_VA));
	ZenReconShipCannonWeaponMaterial = zen_recon_ship_cannon_weapon_material;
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
	WeaponSpec_min_range(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_min_range_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_range(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_damage(ZenReconShipCannonWeaponSpec_VA) = ZenReconShipCannonWeaponConstants_VA;
	WeaponSpec_speed(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ZenReconShipCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenReconShipCannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ZenReconShipCannonWeaponConstants_VA);
	x86_rep_stos32(ZenReconShipCannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_damage(ZenReconShipCannonWeaponTurretCannonSpec_VA) = ZenReconShipCannonWeaponConstants_VA;
	TurretCannonSpec_cost(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ZenReconShipCannonWeaponConstants_VA);
	TurretCannonSpec_min_range(ZenReconShipCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_min_range_VA(ZenReconShipCannonWeaponConstants_VA);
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
	uint32_t zen_cruiser_turret1_cannon_weapon_material = 0;

	zen_cruiser_turret1_cannon_weapon_material = vcObjectGet(2u, TurretCannonConstants_material_VA(ZenCruiserTurret1CannonWeaponConstants_VA));
	ZenCruiserTurret1CannonWeaponMaterial = zen_cruiser_turret1_cannon_weapon_material;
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
	WeaponSpec_min_range(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_min_range_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_range(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_damage(ZenCruiserTurret1CannonWeaponSpec_VA) = ZenCruiserTurret1CannonWeaponConstants_VA;
	WeaponSpec_speed(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenCruiserTurret1CannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	x86_rep_stos32(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_damage(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = ZenCruiserTurret1CannonWeaponConstants_VA;
	TurretCannonSpec_cost(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
	TurretCannonSpec_min_range(ZenCruiserTurret1CannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_min_range_VA(ZenCruiserTurret1CannonWeaponConstants_VA);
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
	uint32_t zen_cruiser_turret_cannon_weapon_material = 0;

	zen_cruiser_turret_cannon_weapon_material = vcObjectGet(2u, TurretCannonConstants_material_VA(ZenCruiserTurretCannonWeaponConstants_VA));
	ZenCruiserTurretCannonWeaponMaterial = zen_cruiser_turret_cannon_weapon_material;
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
	WeaponSpec_min_range(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_min_range_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_range(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_range_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_damage(ZenCruiserTurretCannonWeaponSpec_VA) = ZenCruiserTurretCannonWeaponConstants_VA;
	WeaponSpec_speed(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_speed_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	WeaponSpec_alert_radius(ZenCruiserTurretCannonWeaponSpec_VA) = TurretCannonConstants_alert_radius_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	x86_rep_stos32(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA, 0u, 0xDu);
	TurretCannonSpec_aim_angle(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_aim_angle_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_damage(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = ZenCruiserTurretCannonWeaponConstants_VA;
	TurretCannonSpec_cost(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_cost_VA(ZenCruiserTurretCannonWeaponConstants_VA);
	TurretCannonSpec_min_range(ZenCruiserTurretCannonWeaponTurretCannonSpec_VA) = TurretCannonConstants_min_range_VA(ZenCruiserTurretCannonWeaponConstants_VA);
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
	uint32_t fpa_paired_auto_cannon_weapon_material = 0;

	vcObjectListCreate(FPAPairedAutoCannonWeaponSounds_VA, 8u, GunPodConstants_sound_VA(FPAPairedAutoCannonWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	fpa_paired_auto_cannon_weapon_material = vcObjectGet(2u, GunPodConstants_material_VA(FPAPairedAutoCannonWeaponConstants_VA));
	FPAPairedAutoCannonWeaponMaterial = fpa_paired_auto_cannon_weapon_material;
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
	GunPodSpec_min_range(FPAPairedAutoCannonWeaponGunPodSpec_VA) = GunPodConstants_min_range_VA(FPAPairedAutoCannonWeaponConstants_VA);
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
	WeaponSpec_min_range(FPAPairedAutoCannonWeaponSpec_VA) = GunPodConstants_min_range_VA(FPAPairedAutoCannonWeaponConstants_VA);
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
	uint32_t fpa_paired_tri_barrel_laser_weapon_material = 0;

	vcObjectListCreate(FPAPairedTriBarrelLaserWeaponSounds_VA, 8u, GunPodConstants_sound_VA(FPAPairedTriBarrelLaserWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	fpa_paired_tri_barrel_laser_weapon_material = vcObjectGet(2u, GunPodConstants_material_VA(FPAPairedTriBarrelLaserWeaponConstants_VA));
	FPAPairedTriBarrelLaserWeaponMaterial = fpa_paired_tri_barrel_laser_weapon_material;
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
	GunPodSpec_min_range(FPAPairedTriBarrelLaserWeaponGunPodSpec_VA) = GunPodConstants_min_range_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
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
	WeaponSpec_min_range(FPAPairedTriBarrelLaserWeaponSpec_VA) = GunPodConstants_min_range_VA(FPAPairedTriBarrelLaserWeaponConstants_VA);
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
	uint32_t gu11_fighter_gun_pod_weapon_material = 0;

	vcObjectListCreate(GU11FighterGunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11FighterGunPodWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	gu11_fighter_gun_pod_weapon_material = vcObjectGet(2u, GunPodConstants_material_VA(GU11FighterGunPodWeaponConstants_VA));
	GU11FighterGunPodWeaponMaterial = gu11_fighter_gun_pod_weapon_material;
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
	GunPodSpec_min_range(GU11FighterGunPodWeaponGunPodSpec_VA) = GunPodConstants_min_range_VA(GU11FighterGunPodWeaponConstants_VA);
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
	WeaponSpec_min_range(GU11FighterGunPodWeaponSpec_VA) = GunPodConstants_min_range_VA(GU11FighterGunPodWeaponConstants_VA);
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
	uint32_t gu11_sniper_gun_pod_weapon_material = 0;

	vcObjectListCreate(GU11SniperGunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11SniperGunPodWeaponConstants_VA), 0x43160000u, 0x443B8000u);
	gu11_sniper_gun_pod_weapon_material = vcObjectGet(2u, GunPodConstants_material_VA(GU11SniperGunPodWeaponConstants_VA));
	GU11SniperGunPodWeaponMaterial = gu11_sniper_gun_pod_weapon_material;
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
	GunPodSpec_min_range(GU11SniperGunPodWeaponGunPodSpec_VA) = GunPodConstants_min_range_VA(GU11SniperGunPodWeaponConstants_VA);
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
	WeaponSpec_min_range(GU11SniperGunPodWeaponSpec_VA) = GunPodConstants_min_range_VA(GU11SniperGunPodWeaponConstants_VA);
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
	uint32_t gu11_anti_missile_gun_pod_weapon_material = 0;

	vcObjectListCreate(GU11AntiMissileGunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11AntiMissileGunPodWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	gu11_anti_missile_gun_pod_weapon_material = vcObjectGet(2u, GunPodConstants_material_VA(GU11AntiMissileGunPodWeaponConstants_VA));
	GU11AntiMissileGunPodWeaponMaterial = gu11_anti_missile_gun_pod_weapon_material;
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
	GunPodSpec_min_range(GU11AntiMissileGunPodWeaponGunPodSpec_VA) = GunPodConstants_min_range_VA(GU11AntiMissileGunPodWeaponConstants_VA);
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
	WeaponSpec_min_range(GU11AntiMissileGunPodWeaponSpec_VA) = GunPodConstants_min_range_VA(GU11AntiMissileGunPodWeaponConstants_VA);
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
	uint32_t gu11_gun_pod_weapon_material = 0;

	vcObjectListCreate(GU11GunPodWeaponSounds_VA, 8u, GunPodConstants_sound_VA(GU11GunPodWeaponConstants_VA), 0x43480000u, 0x447A0000u);
	gu11_gun_pod_weapon_material = vcObjectGet(2u, GunPodConstants_material_VA(GU11GunPodWeaponConstants_VA));
	GU11GunPodWeaponMaterial = gu11_gun_pod_weapon_material;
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
	GunPodSpec_min_range(GU11GunPodWeaponGunPodSpec_VA) = GunPodConstants_min_range_VA(GU11GunPodWeaponConstants_VA);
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
	WeaponSpec_min_range(GU11GunPodWeaponSpec_VA) = GunPodConstants_min_range_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_range(GU11GunPodWeaponSpec_VA) = GunPodConstants_range_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_damage(GU11GunPodWeaponSpec_VA) = GunPodConstants_damage_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_speed(GU11GunPodWeaponSpec_VA) = GunPodConstants_speed_VA(GU11GunPodWeaponConstants_VA);
	WeaponSpec_alert_radius(GU11GunPodWeaponSpec_VA) = GunPodConstants_alert_radius_VA(GU11GunPodWeaponConstants_VA);
}

typedef volatile struct
{
	uint8_t gap_0[36];
	uint32_t at_24;
	uint32_t owner;    /* the handle of an Entity */
	union { uint32_t u; float f; } at_2C;
	uint32_t hit_object;
	float x;
	float y;
	float z;
	float at_40[3];
} GunHit_Locals;

/* What a shot of a gun (Weapon 0, 1, 23, 24 and 34: GunPodWeaponCreate sets it on the shot's scene
   object) does to what it hits: sends it the damage (0xF001) of the weapon's WeaponSpec, 100000 under
   BACKSTABBER's cheat (Cheats' 0x400) when an entity a player controls fired it; then the hit's effects. */
uint32_t GunHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon_handle)
{
	GunHit_Locals *local = NULL;
	uint16_t hit_class = 0;
	uint32_t cheat_on = 0, damage = 0, eax = 0, edi = 0, entity = 0, frame = 0, hit_object = 0, hit_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, scene_hit_query = 0, user = 0, user_2 = 0, vector3 = 0, weapon = 0, weapon_2 = 0, weapon_handle_2 = 0, weapon_spec = 0;
	uint32_t entity_2 = 0, weapon_handle_4 = 0;
	float x = 0, y = 0;
	double f0 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	local = (GunHit_Locals *)XBOX_PTR(frame);
	weapon_handle_4 = weapon_handle;
	weapon_handle_2 = weapon_handle;
	if (weapon_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(weapon_handle_2, &weapon, &ignored, &ignored_2);
		weapon_2 = weapon;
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
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = hit;
	user = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	user_2 = user;
	if (user_2 != 0u)
	{
		weapon_spec = Weapon_weapon_spec(weapon_2);
		x86_rep_stos32(frame + 0x24u, 0u, 0xAu);
		owner_2 = Weapon_owner(weapon_2);
		local->at_24 = local->at_24 | 4u;
		damage = WeaponSpec_damage(weapon_spec);
		hit_object = SceneHitQuery_hit_object(scene_hit_query);
		f0 = FLOAT_AT(damage);
		vector3 = hit_position;
		local->owner = owner_2;
		x = Vector3_x(vector3);
		local->hit_object = hit_object;
		y = Vector3_y(vector3);
		local->z = Vector3_z(vector3);
		vector3 = hit_direction;
		local->x = x;
		local->at_2C.f = (float)f0;
		local->y = y;
		local->at_40[0] = (float)-(double)Vector3_x(vector3);
		local->at_40[1] = (float)-(double)Vector3_y(vector3);
		local->at_40[2] = (float)-(double)Vector3_z(vector3);
		cheat_on = CheatIsOn(0x400u);
		if (cheat_on != 0u && (Entity_controller(entity_2) & 0x7C0000u) == 0x40000u)
			local->at_2C.u = 0x47C35000u;
		GameObjectSendMessage(0xF001u, 0u, user_2, frame + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
	}
	edi = weapon_handle_4;
	hit_point = scene_hit_query + 0x20u;
	AIAlertNearPoint(edi, Weapon_owner(weapon_2), hit_point, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(weapon_2)))));
	OrthonormalBasisBuildFromDirection(frame, scene_hit_query + 0x14u, &ignored_3, &ignored);
	hit_class = ((uint16_t)(SceneHitQuery_hit_object(scene_hit_query) >> 16));
	if (hit_class != 0xEu)
	{
		if (hit_class != 0x13u)
		{
			edi = ((int32_t)edi >> 11) & 0x7Fu;
			if ((int32_t)edi < 0x17 || (int32_t)edi > 0x18)
			{
				EffectCreateInstance(0x34u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
				g_esp = g_esp + 0x4Cu;
				return 0u;
			}
			EffectCreateInstance(0x35u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		WaterBulletHitPlaySound(SceneHitQuery_hit_object(scene_hit_query), hit_point);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	eax = SceneHitQuery_hit_object(scene_hit_query);
	vcObjectCacheResolve(&eax, &ignored_2);
	DecalMgrRequestDecal(MEM32(eax + 0x2A7ACu), hit_point, 0u);
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 0u;
}

/* resolves the firing entity from a handle, computes the muzzle and spread from the entity's transform,
   and spawns one entity per projectile through EffectCreateInstance with GameObjectType 0x2E, 0x29 or
   0x27, consuming ammo. */
uint32_t GunPodWeaponFire(uint32_t weapon_handle, uint32_t time_ms, uint32_t shot)
{
	uint32_t ammo = 0, eax = 0, frame = 0, gun_pod_weapon = 0, gun_pod_weapon_3 = 0, gun_pod_weapon_handle = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, particle_velocity = 0, shot_direction = 0, velocity = 0, weapon_shot = 0;
	uint32_t stack = 0, stack_6C = 0, node = 0, model = 0, type = 0, time_ms_2 = 0;
	float stack_1FFFF8 = 0, stack_200000 = 0;
	uint32_t t4 = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	time_ms_2 = time_ms;
	gun_pod_weapon_handle = weapon_handle;
	if (gun_pod_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(gun_pod_weapon_handle, &gun_pod_weapon, &ignored, &ignored_2);
		gun_pod_weapon_3 = gun_pod_weapon;
	}
	else
		gun_pod_weapon_3 = GameObjectLastObject;
	weapon_shot = shot;
	eax = WeaponShot_target_count(weapon_shot);
	f0 = x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(gun_pod_weapon_3))) * (double)WeaponShot_cost_scale(weapon_shot));
	WeaponShot_fired(weapon_shot) = 0u;
	stack_200000 = (float)x87_round(f0 * (double)(int32_t)WeaponShot_shots(weapon_shot));
	if (eax != 0u)
	{
		eax = WeaponFireCheck(gun_pod_weapon_3, time_ms, MEM32(Weapon_ammo(gun_pod_weapon_3)), float_to_bits(stack_200000));
		if (eax != 0u)
		{
			SceneObjectGetAttachedTransform(Weapon_model(gun_pod_weapon_3), Weapon_node(gun_pod_weapon_3), frame + 0x24u, frame, &ignored_3, &ignored);
			eax = WeaponComputeShotDirection(gun_pod_weapon_3, WeaponShot_targets(weapon_shot)[0], frame + 0x24u, frame, float_to_bits((float)FLOAT_AT(GunPodSpec_aim_angle(GunPodWeapon_spec(gun_pod_weapon_3)))), WeaponShot_accuracy_BITS(weapon_shot), frame + 0xCu);
			if (eax == 0u && WeaponShot_player_trigger(weapon_shot) == 0u)
			{
				g_esp = g_esp + 0x48u;
				return eax;
			}
			stack_1FFFF8 = (float)FLOAT_AT(GunPodSpec_speed(GunPodWeapon_spec(gun_pod_weapon_3)));
			shot_direction = frame + 0xCu;
			velocity = weapon_shot + 8u;
			particle_velocity = frame + 0x18u;
			t1 = x87_round((double)Vector3_z(shot_direction) * stack_1FFFF8);
			t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * stack_1FFFF8) + (double)Vector3_x(velocity));
			t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * stack_1FFFF8) + (double)Vector3_y(velocity));
			Vector3_z(particle_velocity) = (float)x87_round(t1 + (double)Vector3_z(velocity));
			Vector3_x(particle_velocity) = (float)t2;
			Vector3_y(particle_velocity) = (float)t3;
			i = 0u;
			if (WeaponShot_shots(weapon_shot) > 0)
			{
				do
				{
					vcBeamParticleSystemEmitParticle(GunPodWeapon_shots(gun_pod_weapon_3), frame, frame + 0x18u, float_to_bits((float)FLOAT_AT(GunPodSpec_shot_size(GunPodWeapon_spec(gun_pod_weapon_3)))));
					i++;
				} while ((int32_t)i < WeaponShot_shots(weapon_shot));
			}
			Vector3NormalizeReturnLength(frame + 0xCu, frame + 0x18u);
			OrthonormalBasisBuildFromDirection(frame + 0x24u, frame + 0xCu, &ignored_3, &ignored);
			t4 = ((int32_t)gun_pod_weapon_handle >> 11) & 0x7Fu;
			eax = t4 - 0x17u;
			if (t4 == 0x17u)
			{
				stack = frame + 0x24u;
				stack_6C = frame;
				node = Weapon_node(gun_pod_weapon_3);
				model = Weapon_model(gun_pod_weapon_3);
				type = 0x2Eu;
			}
			else if (eax == 1u)
			{
				stack = frame + 0x24u;
				stack_6C = frame;
				node = Weapon_node(gun_pod_weapon_3);
				model = Weapon_model(gun_pod_weapon_3);
				type = 0x29u;
			}
			else
			{
				stack = frame + 0x24u;
				stack_6C = frame;
				node = Weapon_node(gun_pod_weapon_3);
				model = Weapon_model(gun_pod_weapon_3);
				type = 0x27u;
			}
			EffectCreateInstance(type, model, node, 0u, stack_6C, stack, 0u, &ignored_3, &ignored);
			object_handle = vcObjectListGetNext(GunPodWeapon_type_record(gun_pod_weapon_3) + 0x50u);
			vcSoundPlayAtPoint(object_handle, frame);
			ammo = Weapon_ammo(gun_pod_weapon_3);
			MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - stack_200000);
			eax = time_ms_2;
			Weapon_last_shot(gun_pod_weapon_3) = eax;
			WeaponShot_fired(weapon_shot) = 1u;
		}
	}
	g_esp = g_esp + 0x48u;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	uint32_t at_24;
	uint32_t owner;    /* the handle of an Entity */
	union { uint32_t u; float f; } at_2C;
	uint32_t hit_object;
	float x;
	float y;
	float z;
	float at_40[3];
} SniperHit_Locals;

/* What a shot of Weapon 2 does to what it hits, the one SNIPER's cheat is read for (its text: one shot
   sniper kills): sends it the damage (0xF001), the weapon's +0x2C (a fixed one past twice its
   WeaponSpec's damage with two players and the flag at 0x1BC6B4; times the factor at 0x1A5BE4 on Entity
   41 and 55), 100000 under BACKSTABBER's (0x400) or SNIPER's (0x800) when an entity a player controls
   fired it; then the hit's effects. */
uint32_t SniperHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon_handle)
{
	SniperHit_Locals *local = NULL;
	uint16_t hit_class = 0;
	uint32_t cheat_on = 0, eax = 0, entity = 0, frame = 0, gun_pod_weapon = 0, gun_pod_weapon_2 = 0, gun_pod_weapon_handle = 0, hit_object = 0, hit_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, scene_hit_query = 0, user = 0, user_2 = 0, user_type = 0, vector3 = 0, weapon_spec = 0;
	uint32_t entity_2 = 0, weapon_handle_2 = 0;
	float x = 0, y = 0;
	double f0 = 0, x_2 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	local = (SniperHit_Locals *)XBOX_PTR(frame);
	weapon_handle_2 = weapon_handle;
	gun_pod_weapon_handle = weapon_handle;
	if (gun_pod_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(gun_pod_weapon_handle, &gun_pod_weapon, &ignored, &ignored_2);
		gun_pod_weapon_2 = gun_pod_weapon;
	}
	else
		gun_pod_weapon_2 = GameObjectLastObject;
	if (gun_pod_weapon_2 == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	owner = Weapon_owner(gun_pod_weapon_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	if (entity == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = hit;
	weapon_spec = Weapon_weapon_spec(gun_pod_weapon_2);
	user = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	user_2 = user;
	if (user_2 != 0u)
	{
		if (PlayerCount < 2 || (uint32_t)VersusSniperOn == 0u)
			f0 = (double)GunPodWeapon_damage(gun_pod_weapon_2);
		else
		{
			f0 = FLOAT_AT(WeaponSpec_damage(weapon_spec));
			if (!(x87_round(x87_round(f0 + f0) - 1e+01) <= (double)GunPodWeapon_damage(gun_pod_weapon_2)))
				f0 = (double)GunPodWeapon_damage(gun_pod_weapon_2);
			else
				f0 = 1e+04;
		}
		if ((user_2 & 0x7C0000u) == 0x80000u)
		{
			user_type = ((int32_t)user_2 >> 11) & 0x7Fu;
			if (user_type == 0x29u || user_type == 0x37u)
				f0 = x87_round(f0 * 3.8f);
		}
		hit_object = SceneHitQuery_hit_object(scene_hit_query);
		x86_rep_stos32(frame + 0x24u, 0u, 0xAu);
		local->at_2C.f = (float)f0;
		owner_2 = Weapon_owner(gun_pod_weapon_2);
		local->at_24 = local->at_24 | 1u;
		vector3 = hit_position;
		local->owner = owner_2;
		x = Vector3_x(vector3);
		local->hit_object = hit_object;
		y = Vector3_y(vector3);
		local->z = Vector3_z(vector3);
		vector3 = hit_direction;
		local->x = x;
		x_2 = (double)Vector3_x(vector3);
		local->y = y;
		local->at_40[0] = (float)-x_2;
		local->at_40[1] = (float)-(double)Vector3_y(vector3);
		local->at_40[2] = (float)-(double)Vector3_z(vector3);
		cheat_on = CheatIsOn(0x400u);
		if (cheat_on != 0u)
		{
			if ((Entity_controller(entity_2) & 0x7C0000u) == 0x40000u)
				local->at_2C.u = 0x47C35000u;
		}
		else
		{
			cheat_on = CheatIsOn(0x800u);
			if (cheat_on != 0u)
			{
				if ((Entity_controller(entity_2) & 0x7C0000u) == 0x40000u)
					local->at_2C.u = 0x47C35000u;
			}
		}
		GameObjectSendMessage(0xF001u, 0u, user_2, frame + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
	}
	hit_point = scene_hit_query + 0x20u;
	AIAlertNearPoint(weapon_handle_2, Weapon_owner(gun_pod_weapon_2), hit_point, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(gun_pod_weapon_2)))));
	x86_rep_stos32(frame, 0u, 9u);
	OrthonormalBasisBuildFromDirection(frame, scene_hit_query + 0x14u, &ignored_3, &ignored);
	hit_class = ((uint16_t)(SceneHitQuery_hit_object(scene_hit_query) >> 16));
	if (hit_class != 0xEu)
	{
		if (hit_class != 0x13u)
		{
			EffectCreateInstance(0x34u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		WaterBulletHitPlaySound(SceneHitQuery_hit_object(scene_hit_query), hit_point);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	eax = SceneHitQuery_hit_object(scene_hit_query);
	vcObjectCacheResolve(&eax, &ignored_2);
	DecalMgrRequestDecal(MEM32(eax + 0x2A7ACu), hit_point, 2u);
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 0u;
}

typedef volatile struct
{
	float at_0[3];
} SniperGunPodWeaponFire_Locals;

/* Scales the scene object's float by arg2's +0x4C float and +0x4 count, calls WeaponFireCheck and, when
   it succeeds, takes the transform with SceneObjectGetAttachedTransform, creates an effect with
   EffectCreateInstance (type 0x27) and spawns arg2's +0x4 particles with
   vcBeamParticleSystemEmitParticle along a computed vector, then advances with vcObjectListGetNext and
   vcSoundPlayAtPoint and sets arg2+0x50. */
uint32_t SniperGunPodWeaponFire(uint32_t weapon_handle, uint32_t time_ms, uint32_t shot)
{
	SniperGunPodWeaponFire_Locals *local = NULL;
	uint32_t camera = 0, controller = 0, direction = 0, eax = 0, entity = 0, frame = 0, gun_pod_weapon = 0, gun_pod_weapon_3 = 0, gun_pod_weapon_handle = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, node = 0, object_handle = 0, particle_velocity = 0, player = 0, vector3 = 0, vector3_2 = 0, velocity = 0, weapon_shot = 0;
	uint32_t time_ms_2 = 0;
	float stack_1FFFF8 = 0, stack = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	local = (SniperGunPodWeaponFire_Locals *)XBOX_PTR(frame);
	time_ms_2 = time_ms;
	gun_pod_weapon_handle = weapon_handle;
	if (gun_pod_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(gun_pod_weapon_handle, &gun_pod_weapon, &ignored, &ignored_2);
		gun_pod_weapon_3 = gun_pod_weapon;
	}
	else
		gun_pod_weapon_3 = GameObjectLastObject;
	weapon_shot = shot;
	eax = Weapon_owner(gun_pod_weapon_3);
	stack = (float)x87_round(x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(gun_pod_weapon_3))) * (double)WeaponShot_cost_scale(weapon_shot)) * (double)(int32_t)WeaponShot_shots(weapon_shot));
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	WeaponShot_fired(weapon_shot) = 0u;
	if (entity != 0u)
	{
		eax = WeaponFireCheck(gun_pod_weapon_3, time_ms, MEM32(Weapon_ammo(gun_pod_weapon_3)), float_to_bits(stack));
		if (eax == 0u)
		{
			g_esp = g_esp + 0x3Cu;
			return eax;
		}
		node = Weapon_node(gun_pod_weapon_3);
		model = Weapon_model(gun_pod_weapon_3);
		GunPodWeapon_damage(gun_pod_weapon_3) = (float)x87_round(x87_round(FLOAT_AT(GunPodSpec_damage_scale(GunPodWeapon_spec(gun_pod_weapon_3))) * FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(gun_pod_weapon_3)))) * (double)WeaponShot_damage_scale(weapon_shot));
		SceneObjectGetAttachedTransform(model, node, frame + 0x18u, frame, &ignored_3, &ignored);
		EffectCreateInstance(0x27u, Weapon_model(gun_pod_weapon_3), Weapon_node(gun_pod_weapon_3), 0u, frame, frame + 0x18u, 0u, &ignored_3, &ignored);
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
				local->at_0[0] = Camera_position(camera)[0];
				local->at_0[1] = Camera_position(PlayerView_camera(Player_view_VA(player)))[1];
				local->at_0[2] = Camera_position(PlayerView_camera(Player_view_VA(player)))[2];
			}
		}
		velocity = weapon_shot + 8u;
		direction = weapon_shot + 0x38u;
		vector3_2 = direction;
		vector3 = velocity;
		if (!((float)x87_round(x87_round((double)Vector3_z(vector3_2) * (double)Vector3_z(vector3)) + x87_round(x87_round((double)Vector3_y(vector3_2) * (double)Vector3_y(vector3)) + x87_round((double)Vector3_x(vector3_2) * (double)Vector3_x(vector3)))) > 0.0f))
		{
			stack_1FFFF8 = (float)FLOAT_AT(GunPodSpec_speed(GunPodWeapon_spec(gun_pod_weapon_3)));
			vector3_2 = direction;
			particle_velocity = frame + 0xCu;
			y = x87_round((double)Vector3_y(vector3_2) * stack_1FFFF8);
			t1 = x87_round((double)Vector3_z(vector3_2) * stack_1FFFF8);
			Vector3_x(particle_velocity) = (float)x87_round((double)Vector3_x(vector3_2) * stack_1FFFF8);
			Vector3_y(particle_velocity) = (float)y;
			Vector3_z(particle_velocity) = (float)t1;
		}
		else
		{
			stack_1FFFF8 = (float)FLOAT_AT(GunPodSpec_speed(GunPodWeapon_spec(gun_pod_weapon_3)));
			vector3_2 = direction;
			vector3 = velocity;
			particle_velocity = frame + 0xCu;
			t2 = x87_round(x87_round((double)Vector3_x(vector3_2) * stack_1FFFF8) + (double)Vector3_x(vector3));
			t3 = x87_round(x87_round((double)Vector3_y(vector3_2) * stack_1FFFF8) + (double)Vector3_y(vector3));
			Vector3_z(particle_velocity) = (float)x87_round(x87_round((double)Vector3_z(vector3_2) * stack_1FFFF8) + (double)Vector3_z(vector3));
			Vector3_x(particle_velocity) = (float)t2;
			Vector3_y(particle_velocity) = (float)t3;
		}
		i = 0u;
		if (WeaponShot_shots(weapon_shot) > 0)
		{
			do
			{
				vcBeamParticleSystemEmitParticle(GunPodWeapon_shots(gun_pod_weapon_3), frame, frame + 0xCu, float_to_bits((float)FLOAT_AT(GunPodSpec_shot_size(GunPodWeapon_spec(gun_pod_weapon_3)))));
				i++;
			} while ((int32_t)i < WeaponShot_shots(weapon_shot));
		}
		object_handle = vcObjectListGetNext(GunPodWeapon_type_record(gun_pod_weapon_3) + 0x50u);
		vcSoundPlayAtPoint(object_handle, frame);
		eax = Weapon_ammo(gun_pod_weapon_3);
		MEMF(eax) = (float)x87_round(FLOAT_AT(eax) - stack);
		Weapon_last_shot(gun_pod_weapon_3) = time_ms_2;
		WeaponShot_fired(weapon_shot) = 1u;
	}
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Copies five fields from ecx into the screen element, then looks up its cached vcObject by handle and
   sets render flags (0x40 or 0x80, 0x8000 or 0x10000, 0x4F01) and field 0x19C from ebx before calling
   SceneObjectRebuildBounds. */
void GunPodWeaponInit(uint32_t data, uint32_t handle, uint32_t object)
{
	uint32_t ecx = 0, edx = 0, entity = 0, hit_layers = 0, ignored = 0, ignored_2 = 0, owner = 0, shots = 0, shots_2 = 0, vc_beam_particle_system = 0, vc_beam_particle_system_2 = 0, weapon_type = 0;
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
			SceneObjectRebuildBounds(shots_2, shots_2);
			return;
		}
		vcObjectCacheHandle = shots;
		vc_beam_particle_system = MEM32((shots & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(shots >> 16)));
		vcObjectCacheData = vc_beam_particle_system;
		vc_beam_particle_system_2 = vc_beam_particle_system;
	}
	else
		vc_beam_particle_system_2 = vcObjectCacheData;
	if (vc_beam_particle_system_2 == 0u)
	{
		shots_2 = GunPodWeapon_shots(object);
		SceneObjectRebuildBounds(shots_2, shots_2);
		return;
	}
	owner = WeaponStart_owner(data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	vcBeamParticleSystem_ignore_object(vc_beam_particle_system_2) = Entity_model(entity);
	weapon_type = ((int32_t)handle >> 11) & 0x7Fu;
	if (weapon_type != 1u && weapon_type != 0x17u)
	{
		vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) = 0x180C0u;
		vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) |= 0x4F01u;
		vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system_2) = handle;
		shots_2 = GunPodWeapon_shots(object);
		SceneObjectRebuildBounds(shots_2, shots_2);
		return;
	}
	edx = 0xFFFFFFFFu;
	if ((uint32_t)Entity_side(entity) != 0xFFFFFFFFu)
		vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) = 0x40u;
	else
		vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) = 0x80u;
	ecx = 0x8000u;
	if ((0x8000u & Entity_flags(entity)) == 0u)
	{
		vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) |= 0x4F01u;
		vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system_2) = handle;
		shots_2 = GunPodWeapon_shots(object);
		SceneObjectRebuildBounds(shots_2, shots_2);
		return;
	}
	t1 = Entity_side(entity);
	hit_layers = vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2);
	if (t1 != edx)
		hit_layers |= ecx;
	else
		hit_layers |= 0x10000u;
	vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) = hit_layers;
	vcBeamParticleSystem_hit_layers(vc_beam_particle_system_2) |= 0x4F01u;
	vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system_2) = handle;
	shots_2 = GunPodWeapon_shots(object);
	SceneObjectRebuildBounds(shots_2, shots_2);
}

/* Creates a vcObject scene object for a screen element, sets its scene fields via
   SceneObjectSetRefCountedObject, vcBeamParticleSystemSetCount, SceneObjectDeactivate and
   vcSceneObjectChangeFlags, and assigns the element's model name through
   vcBeamParticleSystemSetHitCallback. */
void GunPodWeaponCreate(uint32_t gun_pod_weapon, uint32_t weapon_handle)
{
	uint32_t ebx = 0, ecx = 0, gun_pod_weapon_handle = 0, shots = 0, shots_2 = 0, shots_3 = 0, type_record = 0, type_record_2 = 0, vc_beam_particle_system = 0, weapon_type = 0;
	uint32_t jump_target = 0, t1 = 0, jump_target_2 = 0;

	gun_pod_weapon_handle = weapon_handle;
	weapon_type = ((int32_t)gun_pod_weapon_handle >> 11) & 0x7Fu;
	if (weapon_type <= 0x22u)
	{
		jump_target = MEM32(MEM8(weapon_type + 0xD18ACu) * 4u + 0xD1890u);
		switch (jump_target)
		{
		case 0x0D16D1u:
			type_record = GU11GunPodWeaponSpecGet();
			GunPodWeapon_type_record(gun_pod_weapon) = type_record;
			break;
		case 0x0D16D8u:
			type_record = GU11AntiMissileGunPodWeaponSpecGet();
			GunPodWeapon_type_record(gun_pod_weapon) = type_record;
			break;
		case 0x0D16DFu:
			type_record = GU11SniperGunPodWeaponSpecGet();
			GunPodWeapon_type_record(gun_pod_weapon) = type_record;
			break;
		case 0x0D16E6u:
			type_record = GU11FighterGunPodWeaponSpecGet();
			GunPodWeapon_type_record(gun_pod_weapon) = type_record;
			break;
		case 0x0D16EDu:
			type_record = FPAPairedTriBarrelLaserWeaponSpecGet();
			GunPodWeapon_type_record(gun_pod_weapon) = type_record;
			break;
		case 0x0D16F4u:
			type_record = FPAPairedAutoCannonWeaponSpecGet();
			GunPodWeapon_type_record(gun_pod_weapon) = type_record;
			break;
		case 0x0D16FCu:
			break;
		}
	}
	type_record = GunPodWeapon_type_record(gun_pod_weapon);
	Weapon_weapon_spec(gun_pod_weapon) = type_record;
	GunPodWeapon_spec(gun_pod_weapon) = type_record + 0x1Cu;
	shots = vcObjectCreate(0x1Eu);
	type_record_2 = GunPodWeapon_type_record(gun_pod_weapon);
	GunPodWeapon_shots(gun_pod_weapon) = shots;
	SceneObjectSetRefCountedObject(shots, GunPodWeaponRecord_material(type_record_2));
	shots = GunPodWeapon_shots(gun_pod_weapon);
	ebx = 0u;
	if (shots != vcObjectCacheHandle)
	{
		if (shots == ebx || (shots & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = shots;
			vc_beam_particle_system = MEM32((shots & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(shots >> 16)));
			vcObjectCacheData = vc_beam_particle_system;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	vcBeamParticleSystem_flags(vc_beam_particle_system) = 0x93u;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[0] = 0.0f;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[1] = 0.0f;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[2] = 0.0f;
	vcBeamParticleSystem_rate(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system) = ebx;
	vcBeamParticleSystem_collide_fraction(vc_beam_particle_system) = 1.0;
	vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) = ebx;
	vcBeamParticleSystem_fade_out_ms(vc_beam_particle_system) = 0xFAu;
	vcBeamParticleSystem_size(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_size_spread(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_frames_across(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_frames_down(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_color_count(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_life_ms(vc_beam_particle_system) = MEM32(GunPodSpec_life(GunPodWeaponRecord_gun_pod_spec_VA(GunPodWeapon_type_record(gun_pod_weapon))));
	vcBeamParticleSystem_max_length(vc_beam_particle_system) = MEMF(GunPodSpec_length(GunPodWeaponRecord_gun_pod_spec_VA(GunPodWeapon_type_record(gun_pod_weapon))));
	t1 = weapon_type;
	ecx = t1 - 0x17u;
	if (t1 == 0x17u)
		vcBeamParticleSystem_colors(vc_beam_particle_system)[0] = 0xEF40u;
	else if (ecx == 1u)
		vcBeamParticleSystem_colors(vc_beam_particle_system)[0] = 0xEFDAu;
	else
		vcBeamParticleSystem_colors(vc_beam_particle_system)[0] = 0xBE2D00u;
	shots_3 = GunPodWeapon_shots(gun_pod_weapon);
	vcBeamParticleSystemSetCount(shots_3, shots_3, MEM32(GunPodSpec_shots(GunPodWeaponRecord_gun_pod_spec_VA(GunPodWeapon_type_record(gun_pod_weapon)))));
	SceneObjectDeactivate(GunPodWeapon_shots(gun_pod_weapon));
	vcSceneObjectChangeFlags(GunPodWeapon_shots(gun_pod_weapon), ebx, 4u);
	if (weapon_type <= 0x22u)
	{
		jump_target_2 = MEM32(MEM8(weapon_type + 0xD18DCu) * 4u + 0xD18D0u);
		switch (jump_target_2)
		{
		case 0x0D1856u:
			shots_2 = GunPodWeapon_shots(gun_pod_weapon);
			GunPodWeapon_fire(gun_pod_weapon) = GunPodWeaponFire_VA;
			vcBeamParticleSystemSetHitCallback(shots_2, GunHit_VA, gun_pod_weapon_handle);
			return;
		case 0x0D1872u:
			shots_2 = GunPodWeapon_shots(gun_pod_weapon);
			GunPodWeapon_fire(gun_pod_weapon) = SniperGunPodWeaponFire_VA;
			vcBeamParticleSystemSetHitCallback(shots_2, SniperHit_VA, gun_pod_weapon_handle);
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
uint32_t GunPodWeapon_StateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_message = 0, gun_pod_weapon = 0, gun_pod_weapon_2 = 0, handle = 0, id = 0;

	game_object_message = message;
	handle = GameObjectEntry_handle(entry);
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		gun_pod_weapon_2 = object;
		GunPodWeaponCreate(gun_pod_weapon_2, handle);
		return 1u;
	}
	if (id == 0xFFF9u)
	{
		GunPodWeaponInit(data, handle, object);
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
void MissileLauncherCreateMissile(uint32_t missile_launcher_handle, uint32_t start_data)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;

	missile_launcher_handle = (((int32_t)missile_launcher_handle >> 11) & 0x7Fu) - 5u;
	if (missile_launcher_handle > 9u)
		return;
	switch (missile_launcher_handle)
	{
	case 0:
		GameObjectCreate(2u, 0x46u, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 1:
		GameObjectCreate(2u, 0x47u, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 2:
		GameObjectCreate(2u, 0x4Au, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 3:
		GameObjectCreate(2u, 0x4Bu, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 4:
		GameObjectCreate(2u, 0x48u, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 5:
		GameObjectCreate(2u, 0x49u, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 6:
		GameObjectCreate(2u, 0x4Cu, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 9:
		GameObjectCreate(2u, 0x4Du, start_data, 0x5Cu, &ignored, &ignored_2, &ignored_3);
		return;
	case 7:
	case 8:
		return;
	}
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[4];
	uint32_t i;
	uint8_t gap_20[84];
	uint32_t entity_handle;    /* the handle of an Entity */
	uint8_t gap_78[20];
	uint32_t owner;    /* the handle of an Entity */
	uint8_t gap_90[24];
	uint32_t at_A8;
} MissileLauncherCreateMissiles_Locals;

/* Computes the per-missile damage and spread from the launcher data, resolves the launcher object with
   GameObjectFromHandle, and calls MissileLauncherCreateMissile once per hardpoint, then applies
   SceneObjectGetAttachedTransform/EffectCreateInstance effects when the target handle's type is 0x28. */
void MissileLauncherCreateMissiles(uint32_t volley, uint32_t launcher_handle, uint32_t weapon, uint32_t target_index)
{
	MissileLauncherCreateMissiles_Locals *local = NULL;
	uint32_t ammo = 0, eax = 0, entity = 0, entity_2 = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, missile_launcher = 0, missile_launcher_2 = 0, missile_launcher_handle = 0, owner = 0, weapon_2 = 0;
	uint32_t target_index_2 = 0, weapon_3 = 0;
	float stack_B0 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xACu;
	frame = g_esp;
	local = (MissileLauncherCreateMissiles_Locals *)XBOX_PTR(frame);
	weapon_3 = weapon;
	target_index_2 = target_index;
	missile_launcher_handle = launcher_handle;
	if (missile_launcher_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
		missile_launcher_2 = missile_launcher;
	}
	else
		missile_launcher_2 = GameObjectLastObject;
	f0 = FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(weapon)));
	x86_rep_stos32(frame + 0xCu, 0u, 8u);
	eax = MissileVolley_missiles(volley);
	local->at_C[0] = missile_launcher_handle;
	eax = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, (uint32_t)MissileLauncher_tubes(missile_launcher_2));
	local->at_C[3] = 1u;
	stack_B0 = (float)x87_round(f0 * (double)MissileVolley_cost_scale(volley));
	local->at_C[1] = eax;
	local->at_C[2] = MissileLauncher_launch_gap(missile_launcher_2) * target_index;
	x86_rep_stos32(frame + 0x50u, 0u, 0x17u);
	weapon_2 = weapon;
	local->owner = Weapon_owner(weapon_2);
	local->at_A8 = frame + 0xCu;
	i = 0u;
	if (MissileLauncher_tubes(missile_launcher_2) > 0)
	{
		do
		{
			local->entity_handle = MissileVolley_targets(volley)[(int32_t)target_index_2];
			local->i = i;
			MissileLauncherCreateMissile(missile_launcher_handle, frame + 0x50u);
			i++;
		} while ((int32_t)i < MissileLauncher_tubes(missile_launcher_2));
		weapon_2 = weapon_3;
	}
	ammo = Weapon_ammo(weapon_2);
	MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - stack_B0);
	owner = Weapon_owner(weapon_2);
	if ((owner & 0x3F800u) != 0x14000u)
	{
		g_esp = g_esp + 0xACu;
		return;
	}
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	SceneObjectGetAttachedTransform(Entity_model(entity_2), MissileLauncher_tube_nodes(missile_launcher_2)[0], frame + 0x2Cu, frame, &ignored_3, &ignored);
	EffectCreateInstance(0x2Du, Entity_model(entity_2), MissileLauncher_tube_nodes(missile_launcher_2)[0], 0u, frame, frame + 0x2Cu, 0u, &ignored_3, &ignored);
	SceneObjectGetAttachedTransform(Entity_model(entity_2), MissileLauncher_tube_nodes(missile_launcher_2)[1], frame + 0x2Cu, frame, &ignored_3, &ignored);
	EffectCreateInstance(0x2Du, Entity_model(entity_2), MissileLauncher_tube_nodes(missile_launcher_2)[1], 0u, frame, frame + 0x2Cu, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0xACu;
}

/* Copies the spec fields at eax into the launcher at edx, sets its counts to 1, and clears its 4x4
   missile slot arrays and trailing state block (ending with count1*count2 at +0x298). */
void MissileLauncherInitialize(uint32_t spec, uint32_t object, uint32_t entry)
{
	uint32_t ebp = 0, esi = 0, launcher_state = 0, tube_slot = 0, tubes_left = 0, vector_slot = 0, vectors_left = 0;
	uint32_t t1 = 0, t2 = 0;

	Weapon_owner(object) = WeaponStart_owner(spec);
	Weapon_model(object) = WeaponStart_model(spec);
	Weapon_node(object) = WeaponStart_node(spec);
	Weapon_shell_node(object) = WeaponStart_shell_node(spec);
	Weapon_ammo(object) = WeaponStart_ammo(spec);
	esi = 0u;
	MissileLauncher_tubes(object) = 1;
	MissileLauncher_per_tube(object) = 1;
	MissileLauncher_fire_mode(object) = 0;
	vector_slot = object + 0x54u;
	tube_slot = object + 0x3Cu;
	tubes_left = 4u;
	ebp = 0x3F800000u;
	do
	{
		MEM32(tube_slot - 0x10u) = esi;
		MEM32(tube_slot) = 0xFFFFFFFFu;
		vectors_left = 4u;
		do
		{
			MEM32(vector_slot - 8u) = esi;
			MEM32(vector_slot - 4u) = esi;
			MEM32(vector_slot) = esi;
			MEM32(vector_slot + 0xB8u) = esi;
			MEM32(vector_slot + 0xBCu) = esi;
			MEM32(vector_slot + 0xC0u) = ebp;
			MEM32(vector_slot + 0x178u) = esi;
			MEM32(vector_slot + 0x17Cu) = esi;
			MEM32(vector_slot + 0x180u) = esi;
			t1 = vectors_left;
			vectors_left = t1 - 1u;
			vector_slot += 0xCu;
		} while (t1 != 1u);
		t2 = tubes_left;
		tubes_left = t2 - 1u;
		tube_slot += 4u;
	} while (t2 != 1u);
	MissileLauncher_drift_time(object) = esi;
	MissileLauncher_drift_spread(object) = esi;
	MissileLauncher_launch_gap(object) = esi;
	launcher_state = object + 0x298u;
	x86_rep_stos32(launcher_state, 0u, 0x11u);
	MEM32(launcher_state) = (uint32_t)MissileLauncher_per_tube(object) * MissileLauncher_tubes(object);
	GameObjectEntry_update(entry) = esi;
}

/* Maps a weapon id (bits 11..17 minus 5) through a switch to the matching
   ...MissileLauncherWeaponSpecGet and stores it at the launcher's +0x1C and +0. */
void MissileLauncherWeaponSpecLookup(uint32_t object_handle, uint32_t object)
{
	uint32_t spec_copy = 0, weapon_spec = 0;

	object_handle = (((int32_t)object_handle >> 11) & 0x7Fu) - 5u;
	if (object_handle <= 9u)
	{
		switch (object_handle)
		{
		case 0:
			weapon_spec = RDFLightMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 1:
			weapon_spec = RDFHeavyMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 2:
			weapon_spec = ZenLightMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 3:
			weapon_spec = ZenHeavyMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 4:
			weapon_spec = PlayerRDFLightMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 5:
			weapon_spec = PlayerRDFHeavyMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 6:
			weapon_spec = FPAMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = weapon_spec;
			Weapon_weapon_spec(object) = weapon_spec;
			return;
		case 9:
			spec_copy = PodOfficerSledMissileLauncherWeaponSpecGet();
			MissileLauncher_spec_copy(object) = spec_copy;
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
	uint32_t can_fire = 0, fire_mode = 0, i = 0, launcher_handle_2 = 0, missile_volley = 0, time_ms_2 = 0;
	uint32_t time_ms_3 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	time_ms_3 = time_ms;
	missile_volley = launcher;
	launcher_handle_2 = launcher_handle;
	i = 0u;
	f0 = x87_round(x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(object))) * (double)MissileVolley_cost_scale(missile_volley)) * (double)(int32_t)MissileVolley_target_count(missile_volley));
	MissileVolley_fired(missile_volley) = 0;
	time_ms_2 = time_ms;
	can_fire = WeaponFireCheck(object, time_ms_2, MEM32(Weapon_ammo(object)), float_to_bits((float)f0));
	if (can_fire == 0u)
		return;
	if (MissileVolley_target_count(missile_volley) <= 0)
	{
		Weapon_last_shot(object) = time_ms_3;
		MissileVolley_fired(missile_volley) = 1;
		return;
	}
	do
	{
		t1 = MissileLauncher_fire_mode(object);
		fire_mode = t1;
		if (t1 == 0u || fire_mode == 1u)
			MissileLauncherCreateMissiles(missile_volley, launcher_handle_2, object, i);
		i++;
	} while ((int32_t)i < MissileVolley_target_count(missile_volley));
	Weapon_last_shot(object) = time_ms_3;
	MissileVolley_fired(missile_volley) = 1;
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
	uint32_t ignored = 0, ignored_2 = 0, missile_launcher = 0, missile_launcher_handle = 0;

	missile_launcher_handle = object_handle;
	if (missile_launcher_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
		x86_rep_movs32(missile_launcher + 0x20u, data, 0x9Eu);
		return missile_launcher;
	}
	missile_launcher = GameObjectLastObject;
	x86_rep_movs32(missile_launcher + 0x20u, data, 0x9Eu);
	return missile_launcher;
}

/* Resolves object_handle via GameObjectFromHandle or uses GameObjectLastObject, zeroes 0x11 dwords at
   offset 0x298 and sets the first to the product of MEM32(edx+0x28) and MEM32(edx+0x24). */
uint32_t MissileLauncherResetState(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, launcher_state = 0, missile_launcher = 0, missile_launcher_2 = 0, missile_launcher_handle = 0;

	missile_launcher_handle = object_handle;
	if (missile_launcher_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(missile_launcher_handle, &missile_launcher, &ignored, &ignored_2);
		missile_launcher_2 = missile_launcher;
	}
	else
		missile_launcher_2 = GameObjectLastObject;
	launcher_state = missile_launcher_2 + 0x298u;
	x86_rep_stos32(launcher_state, 0u, 0x11u);
	eax = (uint32_t)MissileLauncher_per_tube(missile_launcher_2) * MissileLauncher_tubes(missile_launcher_2);
	MEM32(launcher_state) = eax;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	uint32_t at_24;
	uint32_t owner;    /* the handle of an Entity */
	float at_2C;
	uint32_t hit_object;
	float x;
	float y;
	float z;
	float at_40[3];
} TurretCannonWeaponShotHit_Locals;

/* The turret cannon shot's hit: sends the damage (0xF001) to what was hit and makes the effects for its
   surface. */
uint32_t TurretCannonWeaponShotHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon_handle)
{
	TurretCannonWeaponShotHit_Locals *local = NULL;
	uint16_t hit_class = 0;
	uint32_t damage_flags = 0, frame = 0, hit_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, scene_hit_query = 0, turret_cannon_weapon = 0, turret_cannon_weapon_2 = 0, turret_cannon_weapon_handle = 0, user = 0, user_2 = 0, vector3 = 0, weapon_spec = 0;
	float y = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	local = (TurretCannonWeaponShotHit_Locals *)XBOX_PTR(frame);
	turret_cannon_weapon_handle = weapon_handle;
	if (turret_cannon_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(turret_cannon_weapon_handle, &turret_cannon_weapon, &ignored, &ignored_2);
		turret_cannon_weapon_2 = turret_cannon_weapon;
	}
	else
		turret_cannon_weapon_2 = GameObjectLastObject;
	if (turret_cannon_weapon_2 == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = hit;
	user = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	user_2 = user;
	if (user_2 != 0u)
	{
		x86_rep_stos32(frame + 0x24u, 0u, 0xAu);
		weapon_spec = Weapon_weapon_spec(turret_cannon_weapon_2);
		damage_flags = local->at_24;
		f0 = FLOAT_AT(WeaponSpec_damage(weapon_spec));
		f1 = FLOAT_AT(TurretCannonSpec_length(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(turret_cannon_weapon_2))));
		f2 = x87_round(FLOAT_AT(WeaponSpec_speed(weapon_spec)) * 0.033f);
		owner = Weapon_owner(turret_cannon_weapon_2);
		local->hit_object = SceneHitQuery_hit_object(scene_hit_query);
		vector3 = hit_position;
		local->owner = owner;
		local->x = Vector3_x(vector3);
		y = Vector3_y(vector3);
		local->z = Vector3_z(vector3);
		vector3 = hit_direction;
		local->y = y;
		local->at_24 = damage_flags | 0x10u;
		local->at_2C = (float)x87_round(f0 / x87_round(f1 / f2));
		local->at_40[0] = (float)-(double)Vector3_x(vector3);
		local->at_40[1] = (float)-(double)Vector3_y(vector3);
		local->at_40[2] = (float)-(double)Vector3_z(vector3);
		GameObjectSendMessage(0xF001u, 0u, user_2, frame + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
	}
	hit_point = scene_hit_query + 0x20u;
	AIAlertNearPoint(turret_cannon_weapon_handle, Weapon_owner(turret_cannon_weapon_2), hit_point, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(turret_cannon_weapon_2)))));
	OrthonormalBasisBuildFromDirection(frame, scene_hit_query + 0x14u, &ignored_3, &ignored);
	hit_class = ((uint16_t)(SceneHitQuery_hit_object(scene_hit_query) >> 16));
	if (hit_class != 0xEu)
	{
		if (hit_class != 0x13u)
			EffectCreateInstance(MEM32(TurretCannonWeapon_type_record(turret_cannon_weapon_2) + 0xA0u), 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x4Cu;
	return 1u;
}

/* The turret cannon shot's update: aims the streak, with the target where it still is. */
uint32_t TurretCannonWeaponAimShot(uint32_t weapon)
{
	uint32_t aimed = 0, alive = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, turret_cannon_weapon = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	turret_cannon_weapon = weapon;
	eax = TurretCannonWeapon_shot_system(turret_cannon_weapon);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	SceneObjectGetAttachedTransform(Weapon_model(turret_cannon_weapon), Weapon_node(turret_cannon_weapon), frame + 0x18u, frame, &ignored, &ignored_2);
	ObjectHandleIsAlive(TurretCannonWeapon_target(turret_cannon_weapon), &alive, &ignored_2, &ignored_3);
	if (alive == 0u)
	{
		eax = vcBeamParticleSystemAimBeams(TurretCannonWeapon_shot_system(turret_cannon_weapon), frame, 0u);
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	aimed = WeaponComputeShotDirection(turret_cannon_weapon, TurretCannonWeapon_target(turret_cannon_weapon), frame + 0x18u, frame, float_to_bits((float)FLOAT_AT(TurretCannonSpec_aim_angle(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(turret_cannon_weapon))))), TurretCannonWeapon_accuracy_BITS(turret_cannon_weapon), frame + 0xCu);
	if (aimed == 0u)
	{
		eax = vcBeamParticleSystemAimBeams(TurretCannonWeapon_shot_system(turret_cannon_weapon), frame, 0u);
		g_esp = g_esp + 0x3Cu;
		return eax;
	}
	eax = vcBeamParticleSystemAimBeams(TurretCannonWeapon_shot_system(turret_cannon_weapon), frame, frame + 0xCu);
	g_esp = g_esp + 0x3Cu;
	return eax;
}

/* Hands back a turret cannon's reload time for its owner: the value its TurretCannonSpec's owner_reload
   points at, the weapon resolved from its handle (the last object's when it is the last handle). */
uint32_t TurretCannonGetOwnerReload(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, object = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		return MEM32(MEM32(MEM32(object + 0x1Cu) + 0x34u));
	}
	return MEM32(MEM32(MEM32(GameObjectLastObject + 0x1Cu) + 0x34u));
}

/* Copies the transform from ecx into esi, resolves the object handle at ecx, and writes the resulting
   object pointer, the constant 0x1CFC1 and arg1 into the vcObject fields at 0x168, 0x16C and 0x19C
   before calling SceneObjectRebuildBounds. */
void TurretCannonWeaponInit(uint32_t data, uint32_t object, uint32_t weapon_handle)
{
	uint32_t entity = 0, ignored = 0, ignored_2 = 0, owner = 0, shot_object = 0, shot_object_2 = 0, vc_beam_particle_system = 0, vc_object_cache_data = 0;

	Weapon_owner(object) = WeaponStart_owner(data);
	Weapon_model(object) = WeaponStart_model(data);
	Weapon_node(object) = WeaponStart_node(data);
	Weapon_shell_node(object) = WeaponStart_shell_node(data);
	Weapon_ammo(object) = WeaponStart_ammo(data);
	shot_object = TurretCannonWeapon_shot_object(object);
	TurretCannonWeapon_shot_system(object) = 0u;
	if (shot_object != vcObjectCacheHandle)
	{
		if (shot_object == 0u || (shot_object & ~0xFFFFFFu) != 0u)
		{
			shot_object_2 = TurretCannonWeapon_shot_object(object);
			SceneObjectRebuildBounds(shot_object_2, shot_object_2);
			return;
		}
		vcObjectCacheHandle = shot_object;
		vc_object_cache_data = MEM32((shot_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(shot_object >> 16)));
		vcObjectCacheData = vc_object_cache_data;
		vc_beam_particle_system = vc_object_cache_data;
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	if (vc_beam_particle_system == 0u)
	{
		shot_object_2 = TurretCannonWeapon_shot_object(object);
		SceneObjectRebuildBounds(shot_object_2, shot_object_2);
		return;
	}
	owner = WeaponStart_owner(data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	vcBeamParticleSystem_ignore_object(vc_beam_particle_system) = Entity_model(entity);
	vcBeamParticleSystem_hit_layers(vc_beam_particle_system) = 0x1CFC1u;
	vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system) = weapon_handle;
	shot_object_2 = TurretCannonWeapon_shot_object(object);
	SceneObjectRebuildBounds(shot_object_2, shot_object_2);
}

/* Selects a cannon weapon spec by the encoded turret type in arg1, creates the weapon's vcObject, and
   sets its state callbacks and fields. */
void TurretCannonCreate(uint32_t turret_cannon_weapon, uint32_t weapon_handle)
{
	uint32_t color = 0, ebx = 0, object_handle = 0, shots_ptr = 0, type_index = 0, type_record = 0, vc_beam_particle_system = 0, vc_object_cache_data = 0, weapon_handle_2 = 0;
	uint32_t jump_target = 0;

	weapon_handle_2 = weapon_handle;
	type_index = (((int32_t)weapon_handle_2 >> 11) & 0x7Fu) - 0x24u;
	if (type_index <= 9u)
	{
		jump_target = MEM32(MEM8(type_index + 0xF41F8u) * 4u + 0xF41E4u);
		switch (jump_target)
		{
		case 0x0F4058u:
			type_record = ZenCruiserTurretCannonWeaponSpecGet();
			TurretCannonWeapon_type_record(turret_cannon_weapon) = type_record;
			break;
		case 0x0F405Fu:
			type_record = ZenCruiserTurret1CannonWeaponSpecGet();
			TurretCannonWeapon_type_record(turret_cannon_weapon) = type_record;
			break;
		case 0x0F4066u:
			type_record = ZenReconShipCannonWeaponSpecGet();
			TurretCannonWeapon_type_record(turret_cannon_weapon) = type_record;
			break;
		case 0x0F406Du:
			type_record = ARMDTurretCannonWeaponSpecGet();
			TurretCannonWeapon_type_record(turret_cannon_weapon) = type_record;
			break;
		case 0x0F4075u:
			break;
		}
	}
	Weapon_weapon_spec(turret_cannon_weapon) = TurretCannonWeapon_type_record(turret_cannon_weapon);
	object_handle = vcObjectCreate(0x1Eu);
	TurretCannonWeapon_shot_object(turret_cannon_weapon) = object_handle;
	ebx = 0u;
	if (object_handle != vcObjectCacheHandle)
	{
		if (object_handle == ebx || (object_handle & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = object_handle;
			vc_object_cache_data = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			vc_beam_particle_system = vc_object_cache_data;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	SceneObjectSetRefCountedObject(TurretCannonWeapon_shot_object(turret_cannon_weapon), TurretCannonWeaponRecord_material(TurretCannonWeapon_type_record(turret_cannon_weapon)));
	vcBeamParticleSystem_flags(vc_beam_particle_system) = 0xD3u;
	vcBeamParticleSystemSetHitCallback(TurretCannonWeapon_shot_object(turret_cannon_weapon), TurretCannonWeaponShotHit_VA, weapon_handle_2);
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[0] = 0.0f;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[1] = 0.0f;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[2] = 0.0f;
	vcBeamParticleSystem_rate(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system) = ebx;
	vcBeamParticleSystem_collide_fraction(vc_beam_particle_system) = 1.0;
	vcBeamParticleSystem_life_ms(vc_beam_particle_system) = MEM32(TurretCannonSpec_life(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(turret_cannon_weapon))));
	vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) = ebx;
	vcBeamParticleSystem_fade_out_ms(vc_beam_particle_system) = 0xFAu;
	vcBeamParticleSystem_size(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_size_spread(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_frames_across(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_frames_down(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_color_count(vc_beam_particle_system) = 1u;
	type_record = TurretCannonWeapon_type_record(turret_cannon_weapon);
	TurretCannonWeapon_shot_system(turret_cannon_weapon) = ebx;
	TurretCannonWeapon_target(turret_cannon_weapon) = ebx;
	color = TurretCannonSpec_color(TurretCannonWeaponRecord_turret_cannon_spec_VA(type_record));
	vcBeamParticleSystem_colors(vc_beam_particle_system)[0] = ((((uint32_t)(uint8_t)x87_ftol(FLOAT_AT(color)) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 4u))) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 8u));
	vcBeamParticleSystem_max_length(vc_beam_particle_system) = (float)FLOAT_AT(TurretCannonSpec_length(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(turret_cannon_weapon))));
	shots_ptr = TurretCannonSpec_shots(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(turret_cannon_weapon)));
	vcBeamParticleSystemSetCount(shots_ptr, TurretCannonWeapon_shot_object(turret_cannon_weapon), MEM32(shots_ptr));
	SceneObjectDeactivate(TurretCannonWeapon_shot_object(turret_cannon_weapon));
}

/* Spawns the cannon's muzzle effect with EffectCreateInstance, builds its orientation with
   OrthonormalBasisBuildFromDirection, and updates the weapon object's cooldown and effect fields. */
void TurretCannonWeaponFire(uint32_t object, uint32_t shot, uint32_t entry, uint32_t time_ms)
{
	uint32_t aimed = 0, ammo = 0, can_fire = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, owner = 0, particle_velocity = 0, shot_direction = 0, target_count = 0, time_ms_2 = 0, vc_beam_particle_system = 0, vector3 = 0, velocity = 0;
	uint32_t time_ms_3 = 0, entry_2 = 0;
	float stack = 0, stack_5C = 0;
	double t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	entry_2 = entry;
	time_ms_3 = time_ms;
	owner = Weapon_owner(object);
	stack_5C = (float)x87_round(x87_round((double)(int32_t)WeaponShot_shots(shot) * (double)WeaponShot_cost_scale(shot)) * FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(object))));
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &ignored, &ignored_2, &ignored_3);
	target_count = WeaponShot_target_count(shot);
	WeaponShot_fired(shot) = 0u;
	if (target_count != 0u)
	{
		time_ms_2 = time_ms;
		can_fire = WeaponFireCheck(object, time_ms_2, MEM32(Weapon_ammo(object)), float_to_bits(stack_5C));
		if (can_fire != 0u)
		{
			SceneObjectGetAttachedTransform(Weapon_model(object), Weapon_node(object), frame + 0x24u, frame, &ignored, &ignored_2);
			aimed = WeaponComputeShotDirection(object, WeaponShot_targets(shot)[0], frame + 0x24u, frame, float_to_bits((float)FLOAT_AT(TurretCannonSpec_aim_angle(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(object))))), WeaponShot_accuracy_BITS(shot), frame + 0xCu);
			if (aimed != 0u || WeaponShot_player_trigger(shot) != 0u)
			{
				velocity = shot + 8u;
				stack = (float)FLOAT_AT(TurretCannonSpec_speed(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(object))));
				shot_direction = frame + 0xCu;
				vector3 = velocity;
				particle_velocity = frame + 0x18u;
				t1 = x87_round((double)Vector3_z(shot_direction) * stack);
				t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * stack) + (double)Vector3_x(vector3));
				t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * stack) + (double)Vector3_y(vector3));
				Vector3_z(particle_velocity) = (float)x87_round(t1 + (double)Vector3_z(vector3));
				Vector3_x(particle_velocity) = (float)t2;
				Vector3_y(particle_velocity) = (float)t3;
				vc_beam_particle_system = vcBeamParticleSystemEmitParticle(TurretCannonWeapon_shot_object(object), frame, frame + 0x18u, float_to_bits((float)FLOAT_AT(TurretCannonSpec_shot_size(TurretCannonWeaponRecord_turret_cannon_spec_VA(TurretCannonWeapon_type_record(object))))));
				TurretCannonWeapon_shot_system(object) = vc_beam_particle_system;
				OrthonormalBasisBuildFromDirection(frame + 0x24u, frame + 0xCu, &ignored, &ignored_2);
				EffectCreateInstance(MEM32(TurretCannonWeapon_type_record(object) + 0x9Cu), Weapon_model(object), Weapon_node(object), 0u, frame, frame + 0x24u, 0u, &ignored, &ignored_2);
				object_handle = vcObjectListGetNext(TurretCannonWeapon_type_record(object) + 0x54u);
				vcSoundPlayAtPoint(object_handle, frame);
				ammo = Weapon_ammo(object);
				MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - stack_5C);
				Weapon_last_shot(object) = time_ms_3;
				TurretCannonWeapon_target(object) = WeaponShot_targets(shot)[0];
				TurretCannonWeapon_accuracy(object) = WeaponShot_accuracy(shot);
				TurretCannonWeapon_velocity(object)[0] = Vector3_x(velocity);
				TurretCannonWeapon_velocity(object)[1] = Vector3_y(WeaponShot_velocity_VA(shot));
				TurretCannonWeapon_velocity(object)[2] = Vector3_z(WeaponShot_velocity_VA(shot));
				WeaponShot_fired(shot) = 1u;
				if ((Weapon_owner(object) & 0x3F800u) == 0xC800u)
					GameObjectEntry_update(entry_2) = TurretCannonWeaponAimShot_VA;
			}
		}
	}
	g_esp = g_esp + 0x48u;
}

/* Dispatches the cannon object's events: create/initialize on 0xFFFF, fire on 0x3E8, enter state on
   0xFFFA, release on 0xFFFE, and TurretCannonWeaponInit on 0xFFF9. */
uint32_t TurretCannonWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, turret_cannon_weapon = 0, turret_cannon_weapon_2 = 0, weapon_handle = 0;

	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state != 0x7FFFu)
		return 0u;
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		turret_cannon_weapon_2 = object;
		TurretCannonCreate(turret_cannon_weapon_2, handle);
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
	turret_cannon_weapon = object;
	weapon_handle = handle;
	TurretCannonWeaponInit(data, turret_cannon_weapon, weapon_handle);
	return 1u;
}

/* A heavy cannon's shot: the effect at its muzzle, the cost taken from the ammunition, and
   WeaponShot.fired set. */
void HeavyShotWeaponFire(uint32_t entry, uint32_t heavy_shot_weapon, uint32_t shot, uint32_t time_ms)
{
	uint32_t aimed = 0, ammo = 0, ammo_3 = 0, can_fire = 0, flags = 0, frame = 0, ignored = 0, ignored_2 = 0, time_ms_2 = 0;
	float stack = 0;
	float accuracy = 0;
	double f0 = 0;

	g_esp = g_esp - 0x3Cu;
	frame = g_esp;
	accuracy = WeaponShot_accuracy(shot);
	f0 = x87_round(FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(heavy_shot_weapon))) * (double)WeaponShot_cost_scale(shot));
	time_ms_2 = time_ms;
	WeaponShot_fired(shot) = 0u;
	stack = (float)f0;
	ammo = Weapon_ammo(heavy_shot_weapon);
	HeavyShotWeapon_accuracy(heavy_shot_weapon) = accuracy;
	can_fire = WeaponFireCheck(heavy_shot_weapon, time_ms_2, MEM32(ammo), float_to_bits(stack));
	if (can_fire != 0u)
	{
		SceneObjectGetAttachedTransform(Weapon_model(heavy_shot_weapon), Weapon_node(heavy_shot_weapon), frame + 0x18u, frame, &ignored, &ignored_2);
		aimed = WeaponComputeShotDirection(heavy_shot_weapon, WeaponShot_targets(shot)[0], frame + 0x18u, frame, float_to_bits((float)FLOAT_AT(HeavyCannonSpec_aim_angle(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(heavy_shot_weapon))))), HeavyShotWeapon_accuracy_BITS(heavy_shot_weapon), frame + 0xCu);
		if (aimed != 0u || WeaponShot_player_trigger(shot) != 0u)
		{
			OrthonormalBasisBuildFromDirection(frame + 0x18u, frame + 0xCu, &ignored, &ignored_2);
			EffectCreateInstance(MEM32(HeavyShotWeapon_type_record(heavy_shot_weapon) + 0x94u), Weapon_model(heavy_shot_weapon), Weapon_node(heavy_shot_weapon), 0u, frame, frame + 0x18u, 0u, &ignored, &ignored_2);
			vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(heavy_shot_weapon), 4u, 0u);
			ammo_3 = Weapon_ammo(heavy_shot_weapon);
			MEMF(ammo_3) = (float)x87_round(FLOAT_AT(ammo_3) - stack);
			Weapon_last_shot(heavy_shot_weapon) = time_ms_2;
			WeaponShot_fired(shot) = 1u;
			flags = GameObjectEntry_flags(entry) | 1u;
			GameObjectEntry_next_state(entry) = 1;
			GameObjectEntry_flags(entry) = flags;
		}
	}
	g_esp = g_esp + 0x3Cu;
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint32_t at_14[3];
	uint32_t at_20[3];
	uint32_t at_2C[3];
	uint32_t at_38[6];
	uint32_t at_50;
	uint32_t position_y;
	uint32_t position_z;
	uint32_t at_5C;
	uint32_t direction_y;
	uint32_t direction_z;
	union { uint32_t u; float f; } at_68;
	uint8_t gap_6C[12];
	uint32_t at_78;
	uint32_t owner;    /* the handle of an Entity */
	float at_80;
	uint32_t at_84[3];
	uint32_t hit_point_z;
} HeavyShotWeaponShoot_Locals;

/* A heavy cannon's shot arriving: casts the ray, sends the damage (0xF001) to what it hits, and makes
   the hit's effects and sound. */
uint32_t HeavyShotWeaponShoot(uint32_t entry, uint32_t weapon)
{
	HeavyShotWeaponShoot_Locals *local = NULL;
	uint32_t zero = 0;
	uint16_t hit_class = 0;
	uint32_t direction_y = 0, direction_z = 0, eax = 0, ebp = 0, entity = 0, entity_handle = 0, flags = 0, frame = 0, game_object_entry = 0, heavy_shot_weapon = 0, hit_found = 0, hit_object = 0, hit_point_z = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, owner = 0, owner_2 = 0, position_y = 0, position_z = 0, ray_direction = 0, ray_end = 0, ray_origin = 0, user = 0, user_2 = 0, weapon_spec = 0;
	uint32_t stack_EC = 0, stack = 0, stack_104 = 0, stack_108 = 0, entry_2 = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xE8u;
	frame = g_esp;
	local = (HeavyShotWeaponShoot_Locals *)XBOX_PTR(frame);
	entry_2 = entry;
	eax = GameObjectLastHandle;
	heavy_shot_weapon = weapon;
	owner_2 = Weapon_owner(heavy_shot_weapon);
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
		GameObjectEntry_update(entry_2) = ebp;
		g_esp = g_esp + 0xE8u;
		return eax;
	}
	SceneObjectGetAttachedTransform(Weapon_model(heavy_shot_weapon), Weapon_node(heavy_shot_weapon), frame + 0xA0u, frame + 0x2Cu, &ignored_3, &ignored);
	stack_104 = HeavyShotWeapon_accuracy_BITS(heavy_shot_weapon);
	stack_108 = float_to_bits((float)FLOAT_AT(HeavyCannonSpec_aim_angle(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(heavy_shot_weapon)))));
	entity_handle = ObjectGetTargetHandle(entity);
	WeaponComputeShotDirection(heavy_shot_weapon, entity_handle, frame + 0xA0u, frame + 0x2Cu, stack_108, stack_104, frame + 0x38u);
	position_y = local->at_2C[1];
	position_z = local->at_2C[2];
	local->at_50 = local->at_2C[0];
	local->at_5C = local->at_38[0];
	weapon_spec = Weapon_weapon_spec(heavy_shot_weapon);
	local->position_y = position_y;
	direction_y = local->at_38[1];
	local->position_z = position_z;
	direction_z = local->at_38[2];
	local->at_0[0] = ebp;
	local->at_0[2] = ebp;
	local->direction_y = direction_y;
	local->direction_z = direction_z;
	local->at_0[1] = ebp;
	local->at_0[3] = ebp;
	local->at_0[4] = 0u;
	local->at_14[0] = 0u;
	local->at_14[1] = 0u;
	local->at_14[2] = 0u;
	local->at_20[0] = 0u;
	local->at_20[1] = 0u;
	local->at_20[2] = 0u;
	local->at_68.f = (float)FLOAT_AT(WeaponSpec_range(weapon_spec));
	local->at_0[0] = Entity_model(entity);
	local->at_0[2] = 0xCF01u;
	zero = Entity_side(entity) + 1u == 0u;
	local->at_0[2] = (((zero == 0u) - 1u) & 0x40u) + 0xCF41u;
	SceneHitTreeRaycast(frame + 0x50u, ebp, frame, &hit_found, &ignored);
	if (hit_found == 0u)
	{
		stack_EC = local->at_68.u;
		local->at_38[4] = frame + 0x5Cu;
		local->at_38[3] = frame + 0x50u;
		local->at_38[5] = frame + 0x6Cu;
		ray_direction = local->at_38[4];
		ray_origin = local->at_38[3];
		ray_end = local->at_38[5];
		t1 = x87_round(x87_round((double)Vector3_x(ray_direction) * x87_float(stack_EC)) + (double)Vector3_x(ray_origin));
		t2 = x87_round(x87_round((double)Vector3_y(ray_direction) * x87_float(stack_EC)) + (double)Vector3_y(ray_origin));
		Vector3_z(ray_end) = (float)x87_round(x87_round((double)Vector3_z(ray_direction) * x87_float(stack_EC)) + (double)Vector3_z(ray_origin));
		Vector3_x(ray_end) = (float)t1;
		Vector3_y(ray_end) = (float)t2;
		stack = frame + 0x6Cu;
		stack_104 = frame + 0xA0u;
		stack_108 = HeavyShotWeapon_shot_object(heavy_shot_weapon);
	}
	else
	{
		user = vcSceneObjectGetUser(local->at_0[3]);
		user_2 = user;
		if (user_2 != ebp)
		{
			x86_rep_stos32(frame + 0x78u, 0u, 0xAu);
			owner = Weapon_owner(heavy_shot_weapon);
			f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(heavy_shot_weapon)));
			local->at_78 = local->at_78 | 1u;
			local->at_84[0] = local->at_0[3];
			local->at_84[2] = local->at_20[1];
			local->owner = owner;
			local->at_84[1] = local->at_20[0];
			hit_point_z = local->at_20[2];
			local->at_80 = (float)f0;
			local->hit_point_z = hit_point_z;
			GameObjectSendMessage(0xF001u, ebp, user_2, frame + 0x78u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
		}
		AIAlertNearPoint(stack_EC, Weapon_owner(heavy_shot_weapon), frame + 0x20u, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(heavy_shot_weapon)))));
		OrthonormalBasisBuildFromDirection(frame + 0xC4u, frame + 0x14u, &ignored_3, &ignored);
		hit_object = local->at_0[3];
		hit_class = (uint16_t)(hit_object >> 16);
		if (hit_class != 0xEu)
		{
			if (hit_class != 0x13u)
			{
				EffectCreateInstance(MEM32(HeavyShotWeapon_type_record(heavy_shot_weapon) + 0x98u), ebp, 0xFFFFFFFFu, ebp, frame + 0x20u, frame + 0xC4u, ebp, &ignored_3, &ignored);
				stack = frame + 0x20u;
				stack_104 = frame + 0xA0u;
				stack_108 = HeavyShotWeapon_shot_object(heavy_shot_weapon);
			}
			else
			{
				WaterBulletHitPlaySound(hit_object, frame + 0x20u);
				stack = frame + 0x20u;
				stack_104 = frame + 0xA0u;
				stack_108 = HeavyShotWeapon_shot_object(heavy_shot_weapon);
			}
		}
		else
		{
			EffectCreateInstance(0x36u, ebp, 0xFFFFFFFFu, ebp, frame + 0x20u, frame + 0xC4u, ebp, &ignored_3, &ignored);
			EffectCreateInstance(0x38u, ebp, 0xFFFFFFFFu, ebp, frame + 0x20u, frame + 0xC4u, ebp, &ignored_3, &ignored);
			stack = frame + 0x20u;
			stack_104 = frame + 0xA0u;
			stack_108 = HeavyShotWeapon_shot_object(heavy_shot_weapon);
		}
	}
	SceneObjectSetTransform(stack_108, stack_104, stack);
	object_handle = vcObjectListGetNext(HeavyShotWeapon_type_record(heavy_shot_weapon) + 0x4Cu);
	vcSoundPlayAtPoint(object_handle, frame + 0x2Cu);
	game_object_entry = entry_2;
	flags = GameObjectEntry_flags(game_object_entry);
	GameObjectEntry_update(game_object_entry) = ebp;
	GameObjectEntry_next_state(game_object_entry) = ebp;
	GameObjectEntry_flags(game_object_entry) = flags | 1u;
	g_esp = g_esp + 0xE8u;
	return game_object_entry;
}

/* Clears the flags of the scene object at esi+0x20 with vcSceneObjectChangeFlags, calls
   SceneObjectResetPointList on it, and resets the component's vtable at edi+8 and id at edi+0x18 to -1. */
void HeavyShotWeaponStartShot(uint32_t heavy_shot_weapon, uint32_t game_object_entry)
{
	uint32_t frame = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	SceneObjectGetAttachedTransform(Weapon_model(heavy_shot_weapon), Weapon_node(heavy_shot_weapon), frame + 0xCu, frame, &ignored, &ignored_2);
	SceneObjectSetTransform(HeavyShotWeapon_shot_object(heavy_shot_weapon), frame + 0xCu, frame);
	vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(heavy_shot_weapon), 0u, 4u);
	SceneObjectResetPointList(HeavyShotWeapon_shot_object(heavy_shot_weapon));
	GameObjectEntry_update(game_object_entry) = HeavyShotWeaponShoot_VA;
	GameObjectEntry_timer(game_object_entry) = -1;
	g_esp = g_esp + 0x30u;
}

/* A HeavyShotWeapon's creation: picks its type's records and makes the trail its shot is drawn with. */
void HeavyShotWeaponCreate(uint32_t handle, uint32_t object)
{
	uint32_t color = 0, material = 0, shot_object = 0, type_record = 0, type_record_2 = 0, vc_geometry_trail = 0, vc_object_cache_data = 0;

	handle = (((int32_t)handle >> 11) & 0x7Fu) - 0x27u;
	if (handle <= 5u)
	{
		switch (handle)
		{
		case 0:
			type_record = MalePowerArmorRailgunWeaponGetSpec();
			HeavyShotWeapon_type_record(object) = type_record;
			break;
		case 1:
			type_record = PodOfficerHeavyCannonWeaponGetSpec();
			HeavyShotWeapon_type_record(object) = type_record;
			break;
		case 3:
			type_record = PodOfficerHeavyCannonWeaponGetRegisteredSpec();
			HeavyShotWeapon_type_record(object) = type_record;
			break;
		case 4:
			type_record = PodOfficerSkarredHeavyCannonWeaponSpecGet();
			HeavyShotWeapon_type_record(object) = type_record;
			break;
		case 5:
			type_record = PodOfficerSledHeavyCannonWeaponSpecGet();
			HeavyShotWeapon_type_record(object) = type_record;
			break;
		case 2:
			break;
		}
	}
	Weapon_weapon_spec(object) = HeavyShotWeapon_type_record(object);
	shot_object = vcObjectCreate(0xDu);
	type_record_2 = HeavyShotWeapon_type_record(object);
	HeavyShotWeapon_shot_object(object) = shot_object;
	material = MEM32(type_record_2 + 0x48u);
	if (material != 0u)
		vcGeometryTrailSetMaterial(material, shot_object, material);
	shot_object = HeavyShotWeapon_shot_object(object);
	if (shot_object == vcObjectCacheHandle)
	{
		vc_geometry_trail = vcObjectCacheData;
		vcGeometryTrail_life_ms(vc_geometry_trail) = MEM32(HeavyCannonSpec_trail_life(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
		vcGeometryTrail_fade_ms(vc_geometry_trail) = MEM32(HeavyCannonSpec_trail_fade(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
		vcGeometryTrail_gap_ms(vc_geometry_trail) = 1u;
		vcGeometryTrail_width(vc_geometry_trail) = MEMF(HeavyCannonSpec_trail_width(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
		vcGeometryTrail_min_distance(vc_geometry_trail) = 5.0;
		vcGeometryTrail_distance_fade(vc_geometry_trail) = 0u;
		vcGeometryTrail_fade_start_distance(vc_geometry_trail) = 0.0f;
		vcGeometryTrail_fade_end_distance(vc_geometry_trail) = 0.0f;
		color = HeavyCannonSpec_color(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object)));
		vcGeometryTrail_color(vc_geometry_trail) = (((((uint8_t)x87_ftol(FLOAT_AT(color)) + 0xFF00u) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 4u))) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 8u));
		vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(object), 0x12006u, 0u);
		vcGeometryTrailSetPointCount(HeavyShotWeapon_shot_object(object), 2u);
		return;
	}
	if (shot_object == 0u || (shot_object & ~0xFFFFFFu) != 0u)
	{
		vc_geometry_trail = 0u;
		vcGeometryTrail_life_ms(vc_geometry_trail) = MEM32(HeavyCannonSpec_trail_life(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
		vcGeometryTrail_fade_ms(vc_geometry_trail) = MEM32(HeavyCannonSpec_trail_fade(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
		vcGeometryTrail_gap_ms(vc_geometry_trail) = 1u;
		vcGeometryTrail_width(vc_geometry_trail) = MEMF(HeavyCannonSpec_trail_width(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
		vcGeometryTrail_min_distance(vc_geometry_trail) = 5.0;
		vcGeometryTrail_distance_fade(vc_geometry_trail) = 0u;
		vcGeometryTrail_fade_start_distance(vc_geometry_trail) = 0.0f;
		vcGeometryTrail_fade_end_distance(vc_geometry_trail) = 0.0f;
		color = HeavyCannonSpec_color(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object)));
		vcGeometryTrail_color(vc_geometry_trail) = (((((uint8_t)x87_ftol(FLOAT_AT(color)) + 0xFF00u) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 4u))) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 8u));
		vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(object), 0x12006u, 0u);
		vcGeometryTrailSetPointCount(HeavyShotWeapon_shot_object(object), 2u);
		return;
	}
	vcObjectCacheHandle = shot_object;
	vc_object_cache_data = MEM32((shot_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(shot_object >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	vc_geometry_trail = vc_object_cache_data;
	vcGeometryTrail_life_ms(vc_geometry_trail) = MEM32(HeavyCannonSpec_trail_life(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
	vcGeometryTrail_fade_ms(vc_geometry_trail) = MEM32(HeavyCannonSpec_trail_fade(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
	vcGeometryTrail_gap_ms(vc_geometry_trail) = 1u;
	vcGeometryTrail_width(vc_geometry_trail) = MEMF(HeavyCannonSpec_trail_width(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object))));
	vcGeometryTrail_min_distance(vc_geometry_trail) = 5.0;
	vcGeometryTrail_distance_fade(vc_geometry_trail) = 0u;
	vcGeometryTrail_fade_start_distance(vc_geometry_trail) = 0.0f;
	vcGeometryTrail_fade_end_distance(vc_geometry_trail) = 0.0f;
	color = HeavyCannonSpec_color(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(object)));
	vcGeometryTrail_color(vc_geometry_trail) = (((((uint8_t)x87_ftol(FLOAT_AT(color)) + 0xFF00u) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 4u))) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 8u));
	vcSceneObjectChangeFlags(HeavyShotWeapon_shot_object(object), 0x12006u, 0u);
	vcGeometryTrailSetPointCount(HeavyShotWeapon_shot_object(object), 2u);
}

/* Dispatches a scene object message (state 0, 1 or 0x7FFF plus an event code read from message) to
   HeavyShotWeaponFire, HeavyShotWeaponStartShot, HeavyShotWeaponCreate or vcObjectRelease, and stores
   values in the component at entry. */
uint32_t HeavyShotWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t game_object_entry = 0, game_object_message = 0, handle = 0, heavy_shot_weapon = 0, heavy_shot_weapon_3 = 0, id = 0, state_2 = 0, timer = 0, weapon_start = 0;

	state_2 = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 == 0u)
		{
			if (GameObjectMessage_id(game_object_message) != 0x3E8u)
				return 0u;
			heavy_shot_weapon = object;
			HeavyShotWeaponFire(game_object_entry, heavy_shot_weapon, data, time);
			return 1u;
		}
		if (state_2 != 1u)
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
		timer = MEM32(HeavyCannonSpec_shot_delay(HeavyShotWeaponRecord_heavy_cannon_spec_VA(HeavyShotWeapon_type_record(heavy_shot_weapon))));
		if ((int32_t)timer <= 0)
		{
			HeavyShotWeaponStartShot(heavy_shot_weapon, game_object_entry);
			return 1u;
		}
		GameObjectEntry_timer(game_object_entry) = timer;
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
	weapon_start = data;
	heavy_shot_weapon_3 = object;
	Weapon_owner(heavy_shot_weapon_3) = WeaponStart_owner(weapon_start);
	Weapon_model(heavy_shot_weapon_3) = WeaponStart_model(weapon_start);
	Weapon_node(heavy_shot_weapon_3) = WeaponStart_node(weapon_start);
	Weapon_shell_node(heavy_shot_weapon_3) = WeaponStart_shell_node(weapon_start);
	Weapon_ammo(heavy_shot_weapon_3) = WeaponStart_ammo(weapon_start);
	GameObjectEntry_flags(game_object_entry) |= 1u;
	GameObjectEntry_next_state(game_object_entry) = 0;
	return 1u;
}

typedef volatile struct
{
	uint8_t gap_0[40];
	uint32_t owner;    /* the handle of an Entity */
	float at_2C;
	uint32_t hit_object;
	float x;
	float y;
	float z;
	float at_40[3];
} DirectFireWeaponShotHit_Locals;

/* Resolves a projectile's impact on the game object for the handle (via GameObjectFromHandle): sends
   message 0xF001 with the impact position through GameObjectSendMessage, applies AIAlertNearPoint and
   OrthonormalBasisBuildFromDirection, then plays WaterBulletHitPlaySound and returns 1 when the surface
   value at offset 0xE of the hit object is 0x13, creates effects 0x36 and 0x38 with EffectCreateInstance
   when it is 0xE, and otherwise creates the object's own effect id with EffectCreateInstance, returning
   0 (also 0 when the handle yields no object). */
uint32_t DirectFireWeaponShotHit(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t weapon_handle)
{
	DirectFireWeaponShotHit_Locals *local = NULL;
	uint16_t hit_class = 0;
	uint32_t direct_fire_weapon = 0, direct_fire_weapon_2 = 0, direct_fire_weapon_handle = 0, frame = 0, hit_point = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, scene_hit_query = 0, user = 0, user_2 = 0, vector3 = 0;
	float y = 0;
	double f0 = 0;

	g_esp = g_esp - 0x4Cu;
	frame = g_esp;
	local = (DirectFireWeaponShotHit_Locals *)XBOX_PTR(frame);
	direct_fire_weapon_handle = weapon_handle;
	if (direct_fire_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(direct_fire_weapon_handle, &direct_fire_weapon, &ignored, &ignored_2);
		direct_fire_weapon_2 = direct_fire_weapon;
	}
	else
		direct_fire_weapon_2 = GameObjectLastObject;
	if (direct_fire_weapon_2 == 0u)
	{
		g_esp = g_esp + 0x4Cu;
		return 0u;
	}
	scene_hit_query = hit;
	user = vcSceneObjectGetUser(SceneHitQuery_hit_object(scene_hit_query));
	user_2 = user;
	if (user_2 != 0u)
	{
		x86_rep_stos32(frame + 0x24u, 0u, 0xAu);
		owner = Weapon_owner(direct_fire_weapon_2);
		f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(direct_fire_weapon_2)));
		local->hit_object = SceneHitQuery_hit_object(scene_hit_query);
		vector3 = hit_position;
		local->owner = owner;
		local->x = Vector3_x(vector3);
		y = Vector3_y(vector3);
		local->z = Vector3_z(vector3);
		vector3 = hit_direction;
		local->y = y;
		local->at_2C = (float)f0;
		local->at_40[0] = (float)-(double)Vector3_x(vector3);
		local->at_40[1] = (float)-(double)Vector3_y(vector3);
		local->at_40[2] = (float)-(double)Vector3_z(vector3);
		GameObjectSendMessage(0xF001u, 0u, user_2, frame + 0x24u, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
	}
	hit_point = scene_hit_query + 0x20u;
	AIAlertNearPoint(direct_fire_weapon_handle, Weapon_owner(direct_fire_weapon_2), hit_point, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(direct_fire_weapon_2)))));
	OrthonormalBasisBuildFromDirection(frame, scene_hit_query + 0x14u, &ignored_3, &ignored);
	hit_class = ((uint16_t)(SceneHitQuery_hit_object(scene_hit_query) >> 16));
	if (hit_class != 0xEu)
	{
		if (hit_class != 0x13u)
		{
			EffectCreateInstance(MEM32(DirectFireWeapon_type_record(direct_fire_weapon_2) + 0xB8u), 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
			g_esp = g_esp + 0x4Cu;
			return 0u;
		}
		WaterBulletHitPlaySound(SceneHitQuery_hit_object(scene_hit_query), hit_point);
		g_esp = g_esp + 0x4Cu;
		return 1u;
	}
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, hit_point, frame, 0u, &ignored_3, &ignored);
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
	uint32_t ammo = 0, direct_fire_weapon = 0, entity = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, time_2 = 0;
	float stack = 0;

	time_2 = time;
	direct_fire_weapon = object;
	owner_2 = Weapon_owner(direct_fire_weapon);
	stack = (float)x87_round(x87_round((double)(int32_t)WeaponShot_shots(data) * (double)WeaponShot_cost_scale(data)) * FLOAT_AT(WeaponSpec_cost(Weapon_weapon_spec(direct_fire_weapon))));
	if (owner_2 != GameObjectLastHandle)
		GameObjectFromHandle(owner_2, &ignored, &ignored_2, &ignored_3);
	WeaponShot_fired(data) = 0u;
	if (DirectFireWeapon_emits_left(direct_fire_weapon) > 0 || (uint32_t)WeaponShot_target_count(data) == 0u || time_2 < DirectFireWeapon_ready_time(direct_fire_weapon))
		return;
	if (!(x87_round(FLOAT_AT(Weapon_ammo(direct_fire_weapon)) - stack) >= 0.0f))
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
	DirectFireWeapon_accuracy(direct_fire_weapon) = WeaponShot_accuracy(data);
	flags = GameObjectEntry_flags(entry);
	GameObjectEntry_next_state(entry) = 1;
	GameObjectEntry_flags(entry) = flags | 1u;
	ammo = Weapon_ammo(direct_fire_weapon);
	MEMF(ammo) = (float)x87_round(FLOAT_AT(ammo) - stack);
	Weapon_last_shot(direct_fire_weapon) = time_2;
	WeaponShot_fired(data) = 1u;
}

/* A direct fire gun's emission in mode 0: one shot from the weapon's own node. */
void DirectFireWeaponShootFromNode(uint32_t emitter, uint32_t direct_fire_weapon)
{
	uint32_t aimed = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_velocity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, owner = 0, particle_velocity = 0, shot_direction = 0;
	uint32_t entity_velocity_2 = 0, stack = 0, accuracy = 0;
	float aim_angle = 0;
	double t1 = 0, t2 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	owner = Weapon_owner(direct_fire_weapon);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	SceneObjectGetAttachedTransform(Weapon_model(direct_fire_weapon), Weapon_node(direct_fire_weapon), frame + 0x24u, frame, &ignored_3, &ignored);
	accuracy = DirectFireWeapon_accuracy_BITS(emitter);
	aim_angle = (float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))));
	entity_handle = ObjectGetTargetHandle(entity_2);
	aimed = WeaponComputeShotDirection(direct_fire_weapon, entity_handle, frame + 0x24u, frame, float_to_bits(aim_angle), accuracy, frame + 0xCu);
	if (aimed != 0u || DirectFireWeapon_fire_without_aim(emitter) != 0u)
	{
		stack = MEM32(WeaponSpec_speed(Weapon_weapon_spec(direct_fire_weapon)));
		entity_velocity_2 = entity_2 + 0x14u;
		shot_direction = frame + 0xCu;
		entity_velocity = entity_velocity_2;
		particle_velocity = frame + 0x18u;
		t1 = x87_round(x87_round((double)Vector3_x(shot_direction) * x87_float(stack)) + (double)Vector3_x(entity_velocity));
		t2 = x87_round(x87_round((double)Vector3_y(shot_direction) * x87_float(stack)) + (double)Vector3_y(entity_velocity));
		Vector3_z(particle_velocity) = (float)x87_round(x87_round((double)Vector3_z(shot_direction) * x87_float(stack)) + (double)Vector3_z(entity_velocity));
		Vector3_x(particle_velocity) = (float)t1;
		Vector3_y(particle_velocity) = (float)t2;
		vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), frame, frame + 0x18u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
		Vector3NormalizeReturnLength(frame + 0xCu, frame + 0x18u);
		OrthonormalBasisBuildFromDirection(frame + 0x24u, frame + 0xCu, &ignored_3, &ignored);
		EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), Weapon_model(direct_fire_weapon), Weapon_node(direct_fire_weapon), 0u, frame, frame + 0x24u, 0u, &ignored_3, &ignored);
		object_handle = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
		vcSoundPlayAtPoint(object_handle, frame);
		DirectFireWeapon_fire_without_aim(emitter) = 1u;
	}
	g_esp = g_esp + 0x48u;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	uint32_t at_30[2];
	uint32_t owner;    /* the handle of an Entity */
	uint32_t at_3C[2];
	uint32_t vector3;    /* Vector3 * */
	uint32_t at_48;
} DirectFireWeaponShootMount_Locals;

/* A direct fire gun's emission in mode 1: every barrel of the next mount. */
void DirectFireWeaponShootMount(uint32_t emitter, uint32_t weapon)
{
	DirectFireWeaponShootMount_Locals *local = NULL;
	uint32_t aimed = 0, barrel_offset = 0, barrels_fired = 0, entity = 0, entity_3 = 0, entity_handle = 0, entity_velocity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, mount_position = 0, mount_rotation = 0, muzzle_position = 0, next_mount = 0, next_mount_plus_one = 0, object_handle = 0, owner = 0, particle_velocity = 0, shot_direction = 0, weapon_2 = 0;
	uint32_t stack = 0, entity_4 = 0, stack_A0 = 0, accuracy = 0;
	float aim_angle = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (DirectFireWeaponShootMount_Locals *)XBOX_PTR(frame);
	last_handle = GameObjectLastHandle;
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	local->owner = owner;
	if (owner != last_handle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	next_mount = DirectFireWeapon_next_mount(emitter);
	entity_4 = entity;
	SceneObjectGetAttachedTransform(Weapon_model(weapon_2), DirectFireWeapon_mount_nodes(emitter)[(int32_t)next_mount], frame + 0x4Cu, frame + 0x18u, &ignored_3, &ignored);
	stack = 0u;
	if (DirectFireWeapon_barrel_counts(emitter)[(int32_t)next_mount] <= 0)
	{
		next_mount_plus_one = DirectFireWeapon_next_mount(emitter) + 1u;
		DirectFireWeapon_next_mount(emitter) = x86_srem64((uint32_t)((int32_t)next_mount_plus_one >> 31), next_mount_plus_one, (uint32_t)DirectFireWeapon_mount_count(emitter));
		object_handle = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
		vcSoundPlayAtPoint(object_handle, frame + 0x18u);
		DirectFireWeapon_fire_without_aim(emitter) = 1u;
		g_esp = g_esp + 0x94u;
		return;
	}
	local->at_3C[1] = frame + 0x18u;
	local->at_48 = frame + 0x4Cu;
	local->at_30[1] = frame + 0xCu;
	stack_A0 = emitter + next_mount * 9u * 4u + 0x54u;
	do
	{
		muzzle_position = local->at_30[1];
		mount_rotation = local->at_48;
		barrel_offset = stack_A0;
		mount_position = local->at_3C[1];
		y = x87_round(x87_round(x87_round((double)Matrix3x3_yx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_yy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_yz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_y(mount_position));
		t1 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_zy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_zz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_z(mount_position));
		Vector3_x(muzzle_position) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_xy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_xz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_x(mount_position));
		Vector3_y(muzzle_position) = (float)y;
		Vector3_z(muzzle_position) = (float)t1;
		entity_3 = entity_4;
		accuracy = DirectFireWeapon_accuracy_BITS(emitter);
		aim_angle = (float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))));
		entity_handle = ObjectGetTargetHandle(entity_3);
		aimed = WeaponComputeShotDirection(weapon_2, entity_handle, frame + 0x4Cu, frame + 0xCu, float_to_bits(aim_angle), accuracy, frame);
		if (aimed == 0u && DirectFireWeapon_fire_without_aim(emitter) == 0u)
		{
			g_esp = g_esp + 0x94u;
			return;
		}
		local->at_30[0] = MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2)));
		local->at_3C[0] = frame;
		local->vector3 = entity_3 + 0x14u;
		shot_direction = local->at_3C[0];
		entity_velocity = local->vector3;
		particle_velocity = frame + 0x24u;
		t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * x87_float(local->at_30[0])) + (double)Vector3_x(entity_velocity));
		t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * x87_float(local->at_30[0])) + (double)Vector3_y(entity_velocity));
		Vector3_z(particle_velocity) = (float)x87_round(x87_round((double)Vector3_z(shot_direction) * x87_float(local->at_30[0])) + (double)Vector3_z(entity_velocity));
		Vector3_x(particle_velocity) = (float)t2;
		Vector3_y(particle_velocity) = (float)t3;
		vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), frame + 0xCu, frame + 0x24u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
		Vector3NormalizeReturnLength(frame, frame + 0x24u);
		OrthonormalBasisBuildFromDirection(frame + 0x70u, frame, &ignored_3, &ignored);
		EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), Weapon_model(weapon_2), DirectFireWeapon_mount_nodes(emitter)[(int32_t)next_mount], 0u, frame + 0xCu, frame + 0x70u, 0u, &ignored_3, &ignored);
		barrels_fired = stack + 1u;
		stack = barrels_fired;
		stack_A0 = stack_A0 + 0xCu;
	} while ((int32_t)barrels_fired < DirectFireWeapon_barrel_counts(emitter)[(int32_t)next_mount]);
	next_mount_plus_one = DirectFireWeapon_next_mount(emitter) + 1u;
	DirectFireWeapon_next_mount(emitter) = x86_srem64((uint32_t)((int32_t)next_mount_plus_one >> 31), next_mount_plus_one, (uint32_t)DirectFireWeapon_mount_count(emitter));
	object_handle = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
	vcSoundPlayAtPoint(object_handle, frame + 0x18u);
	DirectFireWeapon_fire_without_aim(emitter) = 1u;
	g_esp = g_esp + 0x94u;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	uint32_t at_30;
} DirectFireWeaponShootNextBarrel_Locals;

/* A direct fire gun's emission in mode 2: one barrel, the mounts in turn. */
void DirectFireWeaponShootNextBarrel(uint32_t emitter, uint32_t weapon)
{
	DirectFireWeaponShootNextBarrel_Locals *local = NULL;
	uint32_t aimed = 0, barrel_offset = 0, barrel_vector_index = 0, entity = 0, entity_3 = 0, entity_handle = 0, entity_velocity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, mount_position = 0, mount_rotation = 0, muzzle_position = 0, next_barrel_plus_one = 0, next_mount = 0, next_mount_plus_one = 0, object_handle = 0, owner = 0, particle_velocity = 0, shot_direction = 0, weapon_2 = 0;
	uint32_t entity_4 = 0, entity_velocity_2 = 0, barrel_offset_2 = 0, stack = 0, accuracy = 0;
	float aim_angle = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x7Cu;
	frame = g_esp;
	local = (DirectFireWeaponShootNextBarrel_Locals *)XBOX_PTR(frame);
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	next_mount = DirectFireWeapon_next_mount(emitter);
	entity_4 = entity;
	SceneObjectGetAttachedTransform(Weapon_model(weapon_2), DirectFireWeapon_mount_nodes(emitter)[(int32_t)next_mount], frame + 0x34u, frame + 0x24u, &ignored_3, &ignored);
	barrel_vector_index = next_mount * 3u + DirectFireWeapon_next_barrel(emitter)[(int32_t)next_mount] + 7u;
	local->at_30 = frame + 0x24u;
	barrel_offset_2 = emitter + barrel_vector_index * 3u * 4u;
	muzzle_position = frame + 0xCu;
	mount_rotation = frame + 0x34u;
	barrel_offset = barrel_offset_2;
	mount_position = local->at_30;
	y = x87_round(x87_round(x87_round((double)Matrix3x3_yx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_yy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_yz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_y(mount_position));
	t1 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_zy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_zz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_z(mount_position));
	Vector3_x(muzzle_position) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_xy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_xz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_x(mount_position));
	Vector3_y(muzzle_position) = (float)y;
	Vector3_z(muzzle_position) = (float)t1;
	entity_3 = entity_4;
	accuracy = DirectFireWeapon_accuracy_BITS(emitter);
	aim_angle = (float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))));
	entity_handle = ObjectGetTargetHandle(entity_3);
	aimed = WeaponComputeShotDirection(weapon_2, entity_handle, frame + 0x34u, frame + 0xCu, float_to_bits(aim_angle), accuracy, frame);
	if (aimed != 0u || DirectFireWeapon_fire_without_aim(emitter) != 0u)
	{
		stack = MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2)));
		entity_velocity_2 = entity_3 + 0x14u;
		shot_direction = frame;
		entity_velocity = entity_velocity_2;
		particle_velocity = frame + 0x18u;
		t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * x87_float(stack)) + (double)Vector3_x(entity_velocity));
		t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * x87_float(stack)) + (double)Vector3_y(entity_velocity));
		Vector3_z(particle_velocity) = (float)x87_round(x87_round((double)Vector3_z(shot_direction) * x87_float(stack)) + (double)Vector3_z(entity_velocity));
		Vector3_x(particle_velocity) = (float)t2;
		Vector3_y(particle_velocity) = (float)t3;
		vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), frame + 0xCu, frame + 0x18u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
		Vector3NormalizeReturnLength(frame, frame + 0x18u);
		OrthonormalBasisBuildFromDirection(frame + 0x58u, frame, &ignored_3, &ignored);
		EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), Weapon_model(weapon_2), DirectFireWeapon_mount_nodes(emitter)[(int32_t)next_mount], 0u, frame + 0xCu, frame + 0x58u, 0u, &ignored_3, &ignored);
		next_barrel_plus_one = DirectFireWeapon_next_barrel(emitter)[(int32_t)next_mount] + 1u;
		DirectFireWeapon_next_barrel(emitter)[(int32_t)next_mount] = x86_srem64((uint32_t)((int32_t)next_barrel_plus_one >> 31), next_barrel_plus_one, (uint32_t)DirectFireWeapon_barrel_counts(emitter)[(int32_t)next_mount]);
		next_mount_plus_one = DirectFireWeapon_next_mount(emitter) + 1u;
		list = DirectFireWeapon_type_record(emitter) + 0x6Cu;
		DirectFireWeapon_next_mount(emitter) = x86_srem64((uint32_t)((int32_t)next_mount_plus_one >> 31), next_mount_plus_one, (uint32_t)DirectFireWeapon_mount_count(emitter));
		object_handle = vcObjectListGetNext(list);
		vcSoundPlayAtPoint(object_handle, frame + 0x24u);
		DirectFireWeapon_fire_without_aim(emitter) = 1u;
	}
	g_esp = g_esp + 0x7Cu;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	uint32_t owner;    /* the handle of an Entity */
	uint32_t at_34[4];
	uint32_t vector3;    /* Vector3 * */
	uint32_t at_48;
} DirectFireWeaponShootAllBarrels_Locals;

/* A direct fire gun's emission in mode 3: every barrel of both mounts. */
void DirectFireWeaponShootAllBarrels(uint32_t emitter, uint32_t weapon)
{
	DirectFireWeaponShootAllBarrels_Locals *local = NULL;
	uint32_t aimed = 0, barrel_offset = 0, barrels_fired = 0, entity = 0, entity_3 = 0, entity_handle = 0, entity_velocity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, mount_node = 0, mount_position = 0, mount_rotation = 0, mount_slot = 0, mounts_done = 0, muzzle_position = 0, object_handle = 0, owner = 0, particle_velocity = 0, shot_direction = 0, weapon_2 = 0;
	uint32_t entity_4 = 0, stack_9C = 0, stack_A0 = 0, stack_A8 = 0, stack_AC = 0, accuracy = 0;
	float aim_angle = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (DirectFireWeaponShootAllBarrels_Locals *)XBOX_PTR(frame);
	last_handle = GameObjectLastHandle;
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	local->owner = owner;
	if (owner != last_handle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_4 = entity;
	stack_A0 = 0u;
	stack_AC = emitter + 0x54u;
	mount_slot = emitter + 0x40u;
	do
	{
		mount_node = MEM32(mount_slot);
		if (mount_node != 0xFFFFFFFFu)
		{
			SceneObjectGetAttachedTransform(Weapon_model(weapon_2), mount_node, frame + 0x4Cu, frame + 0x18u, &ignored_3, &ignored);
			stack_9C = 0u;
			if ((int32_t)MEM32(mount_slot + 0xCu) > 0)
			{
				local->at_34[1] = frame + 0x18u;
				local->at_48 = frame + 0x4Cu;
				local->at_34[0] = frame + 0xCu;
				stack_A8 = stack_AC;
				do
				{
					muzzle_position = local->at_34[0];
					mount_rotation = local->at_48;
					barrel_offset = stack_A8;
					mount_position = local->at_34[1];
					y = x87_round(x87_round(x87_round((double)Matrix3x3_yx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_yy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_yz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_y(mount_position));
					t1 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_zy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_zz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_z(mount_position));
					Vector3_x(muzzle_position) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_xy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_xz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_x(mount_position));
					Vector3_y(muzzle_position) = (float)y;
					Vector3_z(muzzle_position) = (float)t1;
					entity_3 = entity_4;
					accuracy = DirectFireWeapon_accuracy_BITS(emitter);
					aim_angle = (float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))));
					entity_handle = ObjectGetTargetHandle(entity_3);
					aimed = WeaponComputeShotDirection(weapon_2, entity_handle, frame + 0x4Cu, frame + 0xCu, float_to_bits(aim_angle), accuracy, frame);
					if (aimed == 0u && DirectFireWeapon_fire_without_aim(emitter) == 0u)
					{
						g_esp = g_esp + 0x94u;
						return;
					}
					local->at_34[3] = MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2)));
					local->at_34[2] = frame;
					local->vector3 = entity_3 + 0x14u;
					shot_direction = local->at_34[2];
					entity_velocity = local->vector3;
					particle_velocity = frame + 0x24u;
					t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * x87_float(local->at_34[3])) + (double)Vector3_x(entity_velocity));
					t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * x87_float(local->at_34[3])) + (double)Vector3_y(entity_velocity));
					Vector3_z(particle_velocity) = (float)x87_round(x87_round((double)Vector3_z(shot_direction) * x87_float(local->at_34[3])) + (double)Vector3_z(entity_velocity));
					Vector3_x(particle_velocity) = (float)t2;
					Vector3_y(particle_velocity) = (float)t3;
					vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), frame + 0xCu, frame + 0x24u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
					Vector3NormalizeReturnLength(frame, frame + 0x24u);
					OrthonormalBasisBuildFromDirection(frame + 0x70u, frame, &ignored_3, &ignored);
					EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), Weapon_model(weapon_2), MEM32(mount_slot), 0u, frame + 0xCu, frame + 0x70u, 0u, &ignored_3, &ignored);
					barrels_fired = stack_9C + 1u;
					stack_9C = barrels_fired;
					stack_A8 = stack_A8 + 0xCu;
				} while ((int32_t)barrels_fired < (int32_t)MEM32(mount_slot + 0xCu));
			}
		}
		mounts_done = stack_A0 + 1u;
		mount_slot += 4u;
		stack_A0 = mounts_done;
		stack_AC = stack_AC + 0x24u;
	} while ((int32_t)mounts_done < 2);
	object_handle = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
	vcSoundPlayAtPoint(object_handle, frame + 0x18u);
	DirectFireWeapon_fire_without_aim(emitter) = 1u;
	g_esp = g_esp + 0x94u;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	uint32_t owner;    /* the handle of an Entity */
	uint32_t at_34[2];
} DirectFireWeaponShootEachMount_Locals;

/* A direct fire gun's emission in mode 4: the next barrel of each mount. */
void DirectFireWeaponShootEachMount(uint32_t emitter, uint32_t weapon)
{
	DirectFireWeaponShootEachMount_Locals *local = NULL;
	uint32_t aimed = 0, barrel_base = 0, barrel_offset = 0, barrel_word_index = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_velocity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_handle = 0, mount_node = 0, mount_position = 0, mount_rotation = 0, mount_slot = 0, muzzle_position = 0, next_barrel_plus_one = 0, object_handle = 0, owner = 0, particle_velocity = 0, shot_direction = 0, weapon_2 = 0;
	uint32_t entity_4 = 0, barrel_base_2 = 0, entity_velocity_2 = 0, accuracy = 0;
	float aim_angle = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (DirectFireWeaponShootEachMount_Locals *)XBOX_PTR(frame);
	last_handle = GameObjectLastHandle;
	weapon_2 = weapon;
	owner = Weapon_owner(weapon_2);
	local->owner = owner;
	if (owner != last_handle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	barrel_base = 0u;
	entity_4 = entity;
	barrel_base_2 = 0u;
	mount_slot = emitter + 0x40u;
	do
	{
		mount_node = MEM32(mount_slot);
		if (mount_node != 0xFFFFFFFFu)
		{
			SceneObjectGetAttachedTransform(Weapon_model(weapon_2), mount_node, frame + 0x3Cu, frame + 0x18u, &ignored_3, &ignored);
			barrel_word_index = (barrel_base + MEM32(mount_slot + 0x60u) + 7u) * 3u;
			local->at_34[1] = frame + 0x18u;
			barrel_offset = emitter + barrel_word_index * 4u;
			muzzle_position = frame;
			mount_rotation = frame + 0x3Cu;
			mount_position = local->at_34[1];
			y = x87_round(x87_round(x87_round((double)Matrix3x3_yx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_yy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_yz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_y(mount_position));
			t1 = x87_round(x87_round(x87_round((double)Matrix3x3_zx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_zy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_zz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_z(mount_position));
			Vector3_x(muzzle_position) = (float)x87_round(x87_round(x87_round((double)Matrix3x3_xx(mount_rotation) * (double)Vector3_x(barrel_offset)) + x87_round(x87_round((double)Matrix3x3_xy(mount_rotation) * (double)Vector3_y(barrel_offset)) + x87_round((double)Matrix3x3_xz(mount_rotation) * (double)Vector3_z(barrel_offset)))) + (double)Vector3_x(mount_position));
			Vector3_y(muzzle_position) = (float)y;
			Vector3_z(muzzle_position) = (float)t1;
			entity_2 = entity_4;
			accuracy = DirectFireWeapon_accuracy_BITS(emitter);
			aim_angle = (float)FLOAT_AT(GunSpec_aim_angle(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))));
			entity_handle = ObjectGetTargetHandle(entity_2);
			aimed = WeaponComputeShotDirection(weapon_2, entity_handle, frame + 0x3Cu, frame, float_to_bits(aim_angle), accuracy, frame + 0xCu);
			if (aimed == 0u && DirectFireWeapon_fire_without_aim(emitter) == 0u)
			{
				g_esp = g_esp + 0x84u;
				return;
			}
			local->at_34[0] = MEM32(WeaponSpec_speed(Weapon_weapon_spec(weapon_2)));
			entity_velocity_2 = entity_2 + 0x14u;
			shot_direction = frame + 0xCu;
			entity_velocity = entity_velocity_2;
			particle_velocity = frame + 0x24u;
			t2 = x87_round(x87_round((double)Vector3_x(shot_direction) * x87_float(local->at_34[0])) + (double)Vector3_x(entity_velocity));
			t3 = x87_round(x87_round((double)Vector3_y(shot_direction) * x87_float(local->at_34[0])) + (double)Vector3_y(entity_velocity));
			Vector3_z(particle_velocity) = (float)x87_round(x87_round((double)Vector3_z(shot_direction) * x87_float(local->at_34[0])) + (double)Vector3_z(entity_velocity));
			Vector3_x(particle_velocity) = (float)t2;
			Vector3_y(particle_velocity) = (float)t3;
			vcBeamParticleSystemEmitParticle(DirectFireWeapon_shot_object(emitter), frame, frame + 0x24u, float_to_bits((float)FLOAT_AT(GunSpec_shot_size(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter))))));
			Vector3NormalizeReturnLength(frame + 0xCu, frame + 0x24u);
			OrthonormalBasisBuildFromDirection(frame + 0x60u, frame + 0xCu, &ignored_3, &ignored);
			EffectCreateInstance(MEM32(DirectFireWeapon_type_record(emitter) + 0xB4u), Weapon_model(weapon_2), MEM32(mount_slot), 0u, frame, frame + 0x60u, 0u, &ignored_3, &ignored);
			next_barrel_plus_one = MEM32(mount_slot + 0x60u) + 1u;
			barrel_base = barrel_base_2;
			MEM32(mount_slot + 0x60u) = x86_srem64((uint32_t)((int32_t)next_barrel_plus_one >> 31), next_barrel_plus_one, MEM32(mount_slot + 0xCu));
		}
		barrel_base += 3u;
		mount_slot += 4u;
		barrel_base_2 = barrel_base;
	} while ((int32_t)barrel_base < 6);
	object_handle = vcObjectListGetNext(DirectFireWeapon_type_record(emitter) + 0x6Cu);
	vcSoundPlayAtPoint(object_handle, frame + 0x18u);
	DirectFireWeapon_fire_without_aim(emitter) = 1u;
	g_esp = g_esp + 0x84u;
}

/* Advances the emitter's countdown and emission time using the object's interval and jitter fields,
   calls the mode-specific emit function, and clears the emitter's callback when it finishes. */
uint32_t DirectFireWeaponBurstUpdate(uint32_t entry, uint32_t emitter, uint32_t time)
{
	uint32_t burst_gap_jitter = 0, direct_fire_weapon = 0, eax = 0, emit_mode_index = 0, emits_left = 0, game_object_entry = 0, next_emit_time = 0, random_number = 0, shot_gap_jitter = 0, time_2 = 0, type_record = 0;
	uint32_t t1 = 0;

	game_object_entry = entry;
	eax = GameObjectEntry_handle(game_object_entry);
	time_2 = time;
	direct_fire_weapon = emitter;
	if (time_2 < DirectFireWeapon_next_emit_time(direct_fire_weapon))
		return eax;
	emit_mode_index = DirectFireWeapon_emit_mode(direct_fire_weapon) - 1u;
	if (emit_mode_index > 3u)
		DirectFireWeaponShootFromNode(direct_fire_weapon, direct_fire_weapon);
	else
	{
		switch (emit_mode_index)
		{
		case 0:
			DirectFireWeaponShootMount(direct_fire_weapon, direct_fire_weapon);
			break;
		case 1:
			DirectFireWeaponShootNextBarrel(direct_fire_weapon, direct_fire_weapon);
			break;
		case 2:
			DirectFireWeaponShootAllBarrels(direct_fire_weapon, direct_fire_weapon);
			break;
		case 3:
			DirectFireWeaponShootEachMount(direct_fire_weapon, direct_fire_weapon);
			break;
		}
	}
	emits_left = DirectFireWeapon_emits_left(direct_fire_weapon) - 1u;
	t1 = emits_left;
	type_record = DirectFireWeapon_type_record(direct_fire_weapon);
	DirectFireWeapon_emits_left(direct_fire_weapon) = emits_left;
	if ((int32_t)t1 <= 0)
	{
		DirectFireWeapon_ready_time(direct_fire_weapon) = MEM32(GunSpec_burst_gap(DirectFireWeaponRecord_gun_spec_VA(type_record))) + time_2;
		if ((int32_t)MEM32(GunSpec_burst_gap_random(DirectFireWeaponRecord_gun_spec_VA(type_record))) <= 0)
		{
			GameObjectEntry_update(game_object_entry) = 0u;
			GameObjectEntry_next_state(game_object_entry) = 0;
			eax = GameObjectEntry_flags(game_object_entry) | 1u;
			GameObjectEntry_timer(game_object_entry) = -1;
			GameObjectEntry_flags(game_object_entry) = eax;
			return eax;
		}
		random_number = vcRandom();
		burst_gap_jitter = x86_urem64(0u, random_number, MEM32(GunSpec_burst_gap_random(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon)))) + 1u);
		random_number = vcRandom();
		if ((random_number & 1u) != 0u)
			burst_gap_jitter = 0u - burst_gap_jitter;
		DirectFireWeapon_ready_time(direct_fire_weapon) += burst_gap_jitter;
		GameObjectEntry_update(game_object_entry) = 0u;
		GameObjectEntry_next_state(game_object_entry) = 0;
		eax = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_timer(game_object_entry) = -1;
		GameObjectEntry_flags(game_object_entry) = eax;
		return eax;
	}
	DirectFireWeapon_next_emit_time(direct_fire_weapon) += MEM32(GunSpec_shot_gap(DirectFireWeaponRecord_gun_spec_VA(type_record)));
	eax = GunSpec_shot_gap_random(DirectFireWeaponRecord_gun_spec_VA(type_record));
	if ((int32_t)MEM32(eax) <= 0)
		return eax;
	random_number = vcRandom();
	shot_gap_jitter = x86_urem64(0u, random_number, MEM32(GunSpec_shot_gap_random(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon)))) + 1u);
	random_number = vcRandom();
	if ((random_number & 1u) != 0u)
		shot_gap_jitter = 0u - shot_gap_jitter;
	next_emit_time = DirectFireWeapon_next_emit_time(direct_fire_weapon) + shot_gap_jitter;
	DirectFireWeapon_next_emit_time(direct_fire_weapon) = next_emit_time;
	return next_emit_time;
}

/* Initializes the emitter's next emission time and count from the object's fields and sets
   DirectFireWeaponBurstUpdate as the update callback. */
void DirectFireWeaponBurstStart(uint32_t time, uint32_t entry, uint32_t emitter)
{
	uint32_t burst_shots_jitter = 0, random_number = 0, type_record = 0;

	DirectFireWeapon_next_emit_time(emitter) = time;
	type_record = DirectFireWeapon_type_record(emitter);
	DirectFireWeapon_emits_left(emitter) = MEM32(GunSpec_burst_shots(DirectFireWeaponRecord_gun_spec_VA(type_record)));
	if ((int32_t)MEM32(GunSpec_burst_shots_random(DirectFireWeaponRecord_gun_spec_VA(type_record))) <= 0)
	{
		GameObjectEntry_update(entry) = DirectFireWeaponBurstUpdate_VA;
		return;
	}
	random_number = vcRandom();
	burst_shots_jitter = x86_urem64(0u, random_number, MEM32(GunSpec_burst_shots_random(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(emitter)))) + 1u);
	random_number = vcRandom();
	if ((random_number & 1u) != 0u)
		burst_shots_jitter = 0u - burst_shots_jitter;
	DirectFireWeapon_emits_left(emitter) += burst_shots_jitter;
	GameObjectEntry_update(entry) = DirectFireWeaponBurstUpdate_VA;
}

/* What the 16 shot weapon types do on the place message (0xFFF9, from DirectFireWeaponStateMachine):
   copies the position and orientation of the message into the object, takes from the shooter the owner
   (+0x168) and the team flags (+0x16C, +0x19C) when the vcObject is in the cache, and rebuilds the
   bounds with SceneObjectRebuildBounds. */
void DirectFireWeaponInit(uint32_t data, uint32_t shot, uint32_t entry, uint32_t shot_handle)
{
	uint32_t ebx = 0, entity = 0, flags = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, owner = 0, shot_handle_2 = 0, shot_object = 0, vc_beam_particle_system = 0, vc_instance = 0, vc_object_cache_data = 0;

	Weapon_owner(shot) = WeaponStart_owner(data);
	Weapon_model(shot) = WeaponStart_model(data);
	Weapon_node(shot) = WeaponStart_node(data);
	Weapon_shell_node(shot) = WeaponStart_shell_node(data);
	Weapon_ammo(shot) = WeaponStart_ammo(data);
	shot_object = DirectFireWeapon_shot_object(shot);
	vc_instance = vcObjectCacheHandle;
	game_object_entry = entry;
	ebx = 0u;
	if (shot_object == vc_instance)
	{
		vc_beam_particle_system = vcObjectCacheData;
		if (vc_beam_particle_system != ebx)
		{
			owner = WeaponStart_owner(data);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			vcBeamParticleSystem_ignore_object(vc_beam_particle_system) = Entity_model(entity);
			if ((uint32_t)Entity_side(entity) != 0xFFFFFFFFu)
				vcBeamParticleSystem_hit_layers(vc_beam_particle_system) = 0x8040u;
			else
				vcBeamParticleSystem_hit_layers(vc_beam_particle_system) = 0x80u;
			shot_handle_2 = shot_handle;
			vc_instance = shot_handle_2 & 0x3F800u;
			if (vc_instance != 0xD000u)
				vcBeamParticleSystem_hit_layers(vc_beam_particle_system) |= 0x8000u;
			vcBeamParticleSystem_hit_layers(vc_beam_particle_system) |= 0x4F01u;
			vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system) = shot_handle_2;
		}
		SceneObjectRebuildBounds(vc_instance, DirectFireWeapon_shot_object(shot));
		MEM32(shot + 0x24u) = ebx;
		DirectFireWeapon_ready_time(shot) = ebx;
		DirectFireWeapon_next_emit_time(shot) = ebx;
		DirectFireWeapon_emits_left(shot) = ebx;
		flags = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = ebx;
		GameObjectEntry_flags(game_object_entry) = flags;
		return;
	}
	if (shot_object != ebx && (shot_object & ~0xFFFFFFu) == 0u)
	{
		vcObjectCacheHandle = shot_object;
		vc_instance = vcClass_instances(vcClassByType(shot_object >> 16));
		vc_object_cache_data = MEM32((shot_object & 0xFFFFu) * 0x4Cu + vc_instance);
		vcObjectCacheData = vc_object_cache_data;
		vc_beam_particle_system = vc_object_cache_data;
		if (vc_beam_particle_system != ebx)
		{
			owner = WeaponStart_owner(data);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			vcBeamParticleSystem_ignore_object(vc_beam_particle_system) = Entity_model(entity);
			if ((uint32_t)Entity_side(entity) != 0xFFFFFFFFu)
				vcBeamParticleSystem_hit_layers(vc_beam_particle_system) = 0x8040u;
			else
				vcBeamParticleSystem_hit_layers(vc_beam_particle_system) = 0x80u;
			shot_handle_2 = shot_handle;
			vc_instance = shot_handle_2 & 0x3F800u;
			if (vc_instance != 0xD000u)
				vcBeamParticleSystem_hit_layers(vc_beam_particle_system) |= 0x8000u;
			vcBeamParticleSystem_hit_layers(vc_beam_particle_system) |= 0x4F01u;
			vcBeamParticleSystem_hit_callback_data(vc_beam_particle_system) = shot_handle_2;
		}
	}
	SceneObjectRebuildBounds(vc_instance, DirectFireWeapon_shot_object(shot));
	MEM32(shot + 0x24u) = ebx;
	DirectFireWeapon_ready_time(shot) = ebx;
	DirectFireWeapon_next_emit_time(shot) = ebx;
	DirectFireWeapon_emits_left(shot) = ebx;
	flags = GameObjectEntry_flags(game_object_entry) | 1u;
	GameObjectEntry_next_state(game_object_entry) = ebx;
	GameObjectEntry_flags(game_object_entry) = flags;
}

/* A DirectFireWeapon's creation: picks its type's records by the type number in its handle and makes the
   vcBeamParticleSystem its shots are drawn with. */
void DirectFireWeaponCreate(uint32_t direct_fire_weapon, uint32_t type_code)
{
	uint32_t color = 0, ebx = 0, shot_object = 0, shot_object_3 = 0, type_index = 0, type_record = 0, type_record_2 = 0, vc_beam_particle_system = 0, vc_object_cache_data = 0;
	uint32_t type_code_2 = 0;

	type_code_2 = type_code;
	type_index = (((int32_t)type_code >> 11) & 0x7Fu) - 0xFu;
	if (type_index <= 0x14u)
	{
		switch (type_index)
		{
		case 0:
			type_record = PodParticleCannonWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 1:
			type_record = PodAutoCannonWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 2:
			type_record = ZenWarriorLitePulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 3:
			type_record = ZenWarriorHeavyChaingunWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 4:
			type_record = ZenWarriorScavengerPulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 5:
			type_record = ZenWarriorNoArmourPulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 6:
			type_record = FighterPodGunWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 7:
			type_record = MalePowerArmorImpactCannonWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 20:
			type_record = MalePowerArmorPulseRifleWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 10:
			type_record = FPAAutoCannonWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 11:
			type_record = FPATriBarrelLaserWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 12:
			type_record = ExcaliburMachineGunWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 13:
			type_record = GladiatorMachineGunWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 14:
			type_record = MacIIArmWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 15:
			type_record = RaiderXMachineGunWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 16:
			type_record = PodOfficerArmCannonWeaponSpecGet();
			DirectFireWeapon_type_record(direct_fire_weapon) = type_record;
			break;
		case 8:
		case 9:
		case 17:
		case 18:
		case 19:
			break;
		}
	}
	Weapon_weapon_spec(direct_fire_weapon) = DirectFireWeapon_type_record(direct_fire_weapon);
	shot_object = vcObjectCreate(0x1Eu);
	type_record_2 = DirectFireWeapon_type_record(direct_fire_weapon);
	DirectFireWeapon_shot_object(direct_fire_weapon) = shot_object;
	SceneObjectSetRefCountedObject(shot_object, DirectFireWeaponRecord_material(type_record_2));
	shot_object = DirectFireWeapon_shot_object(direct_fire_weapon);
	ebx = 0u;
	if (shot_object != vcObjectCacheHandle)
	{
		if (shot_object == ebx || (shot_object & ~0xFFFFFFu) != 0u)
			vc_beam_particle_system = 0u;
		else
		{
			vcObjectCacheHandle = shot_object;
			vc_object_cache_data = MEM32((shot_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(shot_object >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			vc_beam_particle_system = vc_object_cache_data;
		}
	}
	else
		vc_beam_particle_system = vcObjectCacheData;
	vcBeamParticleSystem_flags(vc_beam_particle_system) = 0x93u;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[0] = 0.0f;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[1] = 0.0f;
	vcBeamParticleSystem_acceleration(vc_beam_particle_system)[2] = 0.0f;
	vcBeamParticleSystem_rate(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_emit_duration_ms(vc_beam_particle_system) = ebx;
	vcBeamParticleSystem_collide_fraction(vc_beam_particle_system) = 1.0;
	vcBeamParticleSystem_life_ms(vc_beam_particle_system) = MEM32(GunSpec_life(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon))));
	vcBeamParticleSystem_frames_across(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_frames_down(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_color_count(vc_beam_particle_system) = 1u;
	vcBeamParticleSystem_life_spread_ms(vc_beam_particle_system) = ebx;
	vcBeamParticleSystem_fade_out_ms(vc_beam_particle_system) = 0xFAu;
	vcBeamParticleSystem_size(vc_beam_particle_system) = 0.0f;
	vcBeamParticleSystem_size_spread(vc_beam_particle_system) = 0.0f;
	color = GunSpec_color(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon)));
	vcBeamParticleSystem_colors(vc_beam_particle_system)[0] = (((((uint8_t)x87_ftol(FLOAT_AT(color)) + 0xFF00u) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 4u))) << 8) + (uint8_t)x87_ftol(FLOAT_AT(color + 8u));
	vcBeamParticleSystem_max_length(vc_beam_particle_system) = MEMF(GunSpec_length(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon))));
	shot_object_3 = DirectFireWeapon_shot_object(direct_fire_weapon);
	vcBeamParticleSystemSetCount(shot_object_3, shot_object_3, MEM32(GunSpec_shots(DirectFireWeaponRecord_gun_spec_VA(DirectFireWeapon_type_record(direct_fire_weapon)))));
	SceneObjectDeactivate(DirectFireWeapon_shot_object(direct_fire_weapon));
	vcSceneObjectChangeFlags(DirectFireWeapon_shot_object(direct_fire_weapon), ebx, 4u);
	vcBeamParticleSystemSetHitCallback(DirectFireWeapon_shot_object(direct_fire_weapon), DirectFireWeaponShotHit_VA, type_code_2);
}

/* The state machine the sixteen direct-fire weapons share (the machine guns, pulse rifles, auto cannons
   and particle cannon of the Pods, Zen warriors, power armours and FPA): 0xFFFF creates the scene object
   (DirectFireWeaponCreate), 0xFFF9 places it (DirectFireWeaponInit), 0xFFFE releases it, 0xFFFA enters
   the state, and a shot (0x3E8) damages the target at once (DirectFireWeaponFire) with no projectile;
   message 1/0xFFFD starts its effect emitter. */
uint32_t DirectFireWeaponStateMachine(uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t direct_fire_weapon = 0, direct_fire_weapon_2 = 0, direct_fire_weapon_3 = 0, game_object_entry = 0, game_object_message = 0, handle = 0, id = 0, shot_object = 0, state_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	state_2 = state;
	game_object_entry = entry;
	handle = GameObjectEntry_handle(game_object_entry);
	game_object_message = message;
	if (state_2 != 0x7FFFu)
	{
		if (state_2 != 0u)
		{
			if (state_2 != 1u || GameObjectMessage_id(game_object_message) != 0xFFFDu)
				return 0u;
			DirectFireWeaponBurstStart(time, game_object_entry, object);
			return 1u;
		}
		if (GameObjectMessage_id(game_object_message) != 0x3E8u)
			return 0u;
		DirectFireWeaponFire(object_2, game_object_entry, data, time);
		return 1u;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		direct_fire_weapon_3 = object;
		DirectFireWeaponCreate(direct_fire_weapon_3, handle);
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
	direct_fire_weapon_2 = object;
	DirectFireWeaponInit(data, direct_fire_weapon_2, game_object_entry, handle);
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
	g_eax = WeaponFire(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	MacIICannonWeapon_SetTarget(g_ecx, g_esi, ARG32(1));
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
	g_eax = MacIICannonWeapon_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	g_eax = SuperVeritechPackWeapon_Startup();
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
	ArmourPackWeaponCreate(g_eax, g_ecx, ARG32(1));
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
	g_eax = ArmourPackWeaponEject(ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ArmourPackWeaponStateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ArmourPackWeaponStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	GunPodWeaponInit(g_ecx, g_ebx, g_edi);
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
	g_eax = GunPodWeapon_StateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissileLauncherCreateMissiles(g_ebx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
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
	g_eax = TurretCannonWeaponAimShot(ARG32(1));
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
	TurretCannonWeaponInit(g_ecx, g_esi, ARG32(1));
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
	g_eax = TurretCannonWeaponStateMachine(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	DirectFireWeaponShootAllBarrels(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = DirectFireWeaponBurstUpdate(ARG32(0), ARG32(1), ARG32(2));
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
