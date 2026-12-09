/**
 *    Name:        game/ai.c
 *    Description: the AI: its script's reader (gcAIData), each entity's AI record, its rules' conditions and actions
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Whether an entity has a clear line of sight to the object of a handle (ObjectPairIsVisible): 1 for no
   handle, 0 when the entity or the object is gone. */
void ObjectPairIsVisibleByHandle(uint32_t handle_a, uint32_t object_a, uint32_t handle_b, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t handle = 0, handle_b_2 = 0, ignored = 0, ignored_2 = 0, object_a_2 = 0, object_b = 0, remaining_ms = 0;

	object_a_2 = object_a;
	if (object_a_2 == 0u || handle_a == 0u)
	{
		*p_eax = 0u;
		return;
	}
	handle_b_2 = handle_b;
	if (handle_b_2 == 0u)
	{
		*p_eax = 1u;
		return;
	}
	if (handle_b_2 != GameObjectLastHandle)
	{
		handle = handle_b_2;
		GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
	}
	else
		*p_eax = GameObjectLastObject;
	if (*p_eax == 0u)
	{
		*p_eax = 0u;
		return;
	}
	if (handle_b_2 != GameObjectLastHandle)
	{
		handle = handle_b_2;
		GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
	}
	else
		*p_eax = GameObjectLastObject;
	remaining_ms = 0u;
	object_b = *p_eax;
	handle_b = handle_b_2;
	object_a = object_a_2;
	ObjectPairIsVisible(object_a, handle_b, object_b, remaining_ms, p_eax, p_ebp);
}

/* Not a function: the end of ObjectPairIsVisibleByHandle: it hands back what eax holds. Nothing calls
   it. */
uint32_t ObjectPairIsVisibleByHandleTail(uint32_t eax)
{
	return eax;
}

/* Not a function: the return of ObjectPairIsVisibleByHandle, which the disassembler cut off as a
   function of its own: a lone ret. Nothing calls it. */
void ObjectPairIsVisibleByHandleReturn(void)
{
}

/* Asks for the list of targets to be made again: sets the flag EntityAIPoolUpdate looks at (it calls
   TargetListBuild and clears it). Entities that take damage, the AI's theme and the pool's slots ask for
   it. */
void TargetListRequestRebuild(void)
{
	TargetListRebuildRequested = 1u;
}

/* Empties the pool of EntityAIs. */
uint32_t EntityAIPoolInitialize(void)
{
	uint32_t eax = 0, pool = 0;

	pool = EntityAIs_VA;
	eax = EntityAIPoolReset(pool);
	DoNothing();
	return eax;
}

/* Returns the EntityAI of number N in EntityAIs (EntityAIPoolGet on the pool). */
uint32_t EntityAIFromIndex(uint32_t index)
{
	uint32_t ai_number = 0, entity_ai = 0, ignored = 0, pool = 0;

	ai_number = index;
	pool = EntityAIs_VA;
	EntityAIPoolGet(pool, ai_number, &entity_ai, &ignored);
	return entity_ai;
}

/* Whether the AI's entity sees the object of the handle within its attention_radius
   (ObjectPairIsVisible). */
void AICanSeeObject(uint32_t ai, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, edi = 0, handle = 0, handle_b = 0, ignored = 0, ignored_2 = 0, object_a = 0, object_b = 0, remaining_ms = 0, target_handle_2 = 0;
	uint32_t saved_ai = 0;

	saved_ai = ai;
	target_handle_2 = target_handle;
	if (target_handle_2 != GameObjectLastHandle)
	{
		handle = target_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = MEM32(saved_ai + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	remaining_ms = 0u;
	object_b = edi;
	handle_b = target_handle_2;
	object_a = eax;
	*p_eax = eax;
	ObjectPairIsVisible(object_a, handle_b, object_b, remaining_ms, p_eax, p_ebp);
}

/* Each frame: sets TimedEventsTime, rebuilds the target list when asked, frees the AIs whose entity is
   gone and counts those on side -1 (AIEnemyTeamCount). */
uint32_t EntityAIPoolUpdate(void)
{
	uint32_t ai_number = 0, eax = 0, ebp = 0, edi = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, pool = 0, slot = 0;
	uint32_t t1 = 0;

	edi = 0u;
	TimedEventsTime = vcGameTime;
	t1 = TargetListRebuildRequested;
	AIsUpdatedThisTick = 0u;
	AIEnemyTeamCount = 0u;
	if (t1 != 0u)
	{
		TargetListBuild(&ignored, &ignored_2);
		TargetListRebuildRequested = edi;
	}
	ebp = 0xFFFFFFFFu;
	do
	{
		ai_number = edi;
		pool = EntityAIs_VA;
		EntityAIPoolGet(pool, ai_number, &entity_ai, &ignored_3);
		entity_ai_2 = entity_ai;
		eax = EntityAI_pool_index(entity_ai_2);
		if (eax != ebp)
		{
			owner = EntityAI_owner(entity_ai_2);
			if (owner != GameObjectLastHandle)
			{
				entity_handle = owner;
				GameObjectFromHandle(entity_handle, &entity, &ignored_3, &ignored_2);
				entity_2 = entity;
			}
			else
				entity_2 = GameObjectLastObject;
			owner_2 = EntityAI_owner(entity_ai_2);
			ObjectHandleIsAlive(owner_2, &eax, &ignored_3, &ignored_2);
			if (eax == 0u || entity_2 == 0u)
			{
				slot = edi;
				pool = EntityAIs_VA;
				eax = EntityAIPoolReleaseByIndex(pool, slot);
				edi--;
			}
			else if ((uint32_t)Entity_side(entity_2) == ebp)
				AIEnemyTeamCount = AIEnemyTeamCount + 1u;
		}
		edi++;
	} while ((int32_t)edi < 0x26);
	return eax;
}

/* Calls an AI's reset_behaviour with its entity. */
void AICallResetBehaviour(uint32_t ai)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai == 0u || EntityAI_reset_behaviour(entity_ai) == 0u)
		return;
	owner = EntityAI_owner(entity_ai);
	if (owner == GameObjectLastHandle)
	{
		entity_2 = GameObjectLastObject;
		entity_ai_2 = entity_ai;
		x86_icall(EntityAI_reset_behaviour(entity_ai), 0x0001EAA5u, 0x0001EAABu, 2, entity_ai_2, entity_2);
		return;
	}
	entity_handle = owner;
	GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	entity_2 = entity;
	entity_ai_2 = entity_ai;
	x86_icall(EntityAI_reset_behaviour(entity_ai), 0x0001EABBu, 0x0001EAC1u, 2, entity_ai_2, entity_2);
}

/* Not a function: the return of AICallResetBehaviour, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
uint32_t AICallResetBehaviourReturn(uint32_t eax)
{
	return eax;
}

/* When the AI has asked for a state (state_flags bit 0x200000, set by AIRequestState) calls its
   change_state function (AIChangeState) with the entity. AIUpdate, AIGroupUpdate and
   AIGroupCopyLeaderState call it. */
void AIAnswerStateRequest(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = entity;
	ecx = MEM32(g_esp + 4u);
	if (ecx != 0u)
	{
		edx = MEM32(g_esp + 8u);
		if (edx != 0u && (MEM32(ecx + 4u) & 0x200000u) != 0u)
		{
			eax = MEM32(ecx + 0x28Cu);
			if (eax == 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			MEM32(g_esp + 8u) = edx;
			MEM32(g_esp + 4u) = ecx;
			g_esp = g_esp + 4u;
			x86_icall(eax, 0x0001EAFBu, 0x0001EAFDu, 0);
			g_esp = g_esp - 4u;
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	g_esp = g_esp + 0xCu;
}

/* Hands an event to the AI of an entity, through its on_event. */
uint32_t AIDeliverEvent(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			eax = EntityAI_on_event(entity_ai);
			if (eax != 0u)
			{
				entity = entity_2;
				entity_ai_2 = entity_ai;
				eax = x86_icall(eax, 0x0001EB22u, 0x0001EB24u, 3, entity_ai_2, entity, event);
			}
		}
	}
	return eax;
}

/* Whether every condition of the rule ai_rule holds for the AI ai of entity entity: calls each
   AICondition's function with the AI, the entity and the condition's parameter, and hands back 0 at the
   first whose answer is not the value expected. */
uint32_t AIRuleConditionsHold(uint32_t ai, uint32_t entity, uint32_t ai_rule)
{
	uint16_t ebx = 0;
	uint32_t ai_condition = 0, ai_condition_2 = 0, ai_rule_2 = 0, ai_rule_3 = 0, eax = 0, entity_2 = 0, entity_ai = 0, parameter = 0, slot = 0;
	uint32_t saved_ai = 0;

	saved_ai = ai;
	if (ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	ai_rule_2 = ai_rule;
	if (ai_rule_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	ebx = 0u;
	if (AIRule_condition_count(ai_rule_2) <= 0)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	do
	{
		slot = eax;
		ai_rule_3 = ai_rule_2;
		ai_condition = AIRuleGetCondition(ai_rule_3, slot);
		ai_condition_2 = ai_condition;
		if (ai_condition_2 != 0u)
		{
			parameter = AICondition_parameter_BITS(ai_condition_2);
			entity = entity_2;
			entity_ai = saved_ai;
			eax = x86_icall(AICondition_function(ai_condition_2), 0x0001EB71u, 0x0001EB74u, 3, entity_ai, entity, parameter);
			if (eax != AICondition_expected(ai_condition_2))
			{
				eax = 0u;
				return eax;
			}
		}
		ebx++;
		eax = (int16_t)ebx;
	} while ((int32_t)eax < AIRule_condition_count(ai_rule_2));
	eax = 1u;
	return eax;
}

/* Queues the AI's rule rule_index of state state_number as an event of kind 6, due delay_ms from now and
   100, 50 or 10 ms more by detail (0, 1, 2). */
uint32_t AIScheduleRule(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t state_number, uint32_t rule_index, uint32_t delay_ms)
{
	uint32_t arg2 = 0, arg6 = 0, data = 0, detail = 0, due_time = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, kind = 0, owner = 0, point = 0, pool_entry = 0, pool_index = 0, pool_index_2 = 0, position = 0, rule = 0, value = 0;
	uint32_t stack_1FFFF0 = 0, saved_rule_index = 0, saved_state_number = 0;

	g_esp = g_esp - 0x34u;
	saved_state_number = state_number;
	saved_rule_index = rule_index;
	stack_1FFFF0 = delay_ms;
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
		{
			g_esp = g_esp + 0x34u;
			return eax;
		}
		pool_entry = g_esp;
		EventDataClear(pool_entry);
		ecx = MEM32(entity_2 + 8u);
		edx = MEM32(entity_2 + 0xCu);
		MEM32(g_esp + 0xCu) = MEM32(entity_2 + 0x10u);
		detail = EntityAI_detail(entity_ai);
		MEM32(g_esp + 4u) = ecx;
		ecx = saved_state_number;
		MEM32(g_esp + 8u) = edx;
		edx = saved_rule_index;
		MEM32(g_esp + 0x10u) = 4u;
		MEM32(g_esp + 0x14u) = ecx;
		MEM32(g_esp) = 6u;
		MEM32(g_esp + 0x18u) = edx;
		if (detail <= 4u)
		{
			switch (detail)
			{
			case 0:
				eax_2 = stack_1FFFF0 + 0x64u;
				break;
			case 1:
				eax_2 = stack_1FFFF0 + 0x32u;
				break;
			case 2:
				eax_2 = stack_1FFFF0 + 0xAu;
				break;
			case 3:
			case 4:
				edi = stack_1FFFF0 + TimedEventsTime;
				pool_index = EntityAI_pool_index(entity_ai);
				arg6 = MEM32(g_esp + 0x28u);
				point = g_esp + 0x1Cu;
				rule = edx;
				value = ecx;
				arg2 = 4u;
				position = g_esp + 4u;
				kind = 6u;
				eax_2 = EventDataCreate(kind, position, arg2, value, rule, point, arg6, pool_index);
				owner = EntityAI_owner(entity_ai);
				pool_index_2 = EntityAI_pool_index(entity_ai);
				due_time = edi;
				entity_handle = owner;
				entity_handle_2 = owner;
				data = eax_2;
				eax = TimedEventQueue(entity_ai, edi, data, entity_handle_2, entity_handle, due_time, pool_index_2);
				g_esp = g_esp + 0x34u;
				return eax;
			}
			stack_1FFFF0 = eax_2;
		}
		edi = stack_1FFFF0 + TimedEventsTime;
		pool_index = EntityAI_pool_index(entity_ai);
		arg6 = MEM32(g_esp + 0x28u);
		point = g_esp + 0x1Cu;
		rule = edx;
		value = ecx;
		arg2 = 4u;
		position = g_esp + 4u;
		kind = 6u;
		eax_2 = EventDataCreate(kind, position, arg2, value, rule, point, arg6, pool_index);
		owner = EntityAI_owner(entity_ai);
		pool_index_2 = EntityAI_pool_index(entity_ai);
		due_time = edi;
		entity_handle = owner;
		entity_handle_2 = owner;
		data = eax_2;
		eax = TimedEventQueue(entity_ai, edi, data, entity_handle_2, entity_handle, due_time, pool_index_2);
		g_esp = g_esp + 0x34u;
		return eax;
	}
	g_esp = g_esp + 0x34u;
	return eax;
}

/* Unless the AI's flags 0x100 stops it, replaces its queued event of kind 8, the check of its target,
   with one due delay_ms from now and 100, 50 or 10 ms more by detail. */
uint32_t AIScheduleStateStart(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t delay_ms)
{
	uint32_t arg2 = 0, arg6 = 0, data = 0, due_time = 0, eax_2 = 0, edi = 0, edx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, kind = 0, kind_2 = 0, owner = 0, owner_2 = 0, point = 0, pool_entry = 0, pool_index = 0, pool_index_2 = 0, pool_index_3 = 0, position = 0, rule = 0, value = 0;
	uint32_t stack_1FFFF8 = 0;

	g_esp = g_esp - 0x34u;
	stack_1FFFF8 = delay_ms;
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_flags(entity_ai);
		if (((eax >> 8) & 1u) == 0u)
		{
			entity_2 = entity;
			if (entity_2 == 0u)
			{
				g_esp = g_esp + 0x34u;
				return eax;
			}
			pool_entry = g_esp;
			EventDataClear(pool_entry);
			edx = Entity_position_BITS(entity_2)[1];
			eax_2 = Entity_position_BITS(entity_2)[2];
			entity_ai_2 = entity_ai;
			MEM32(g_esp + 4u) = Entity_position_BITS(entity_2)[0];
			MEM32(g_esp + 8u) = edx;
			MEM32(g_esp + 0xCu) = eax_2;
			MEM32(g_esp + 0x10u) = 4u;
			eax_2 = AIGetState(entity_ai_2);
			MEM32(g_esp + 0x14u) = eax_2;
			eax_2 = EntityAI_detail(entity_ai);
			MEM32(g_esp) = 8u;
			if (eax_2 <= 4u)
			{
				switch (eax_2)
				{
				case 0:
					eax_2 = stack_1FFFF8 + 0x64u;
					stack_1FFFF8 = eax_2;
					break;
				case 1:
					eax_2 = stack_1FFFF8 + 0x32u;
					stack_1FFFF8 = eax_2;
					break;
				case 2:
					eax_2 = stack_1FFFF8 + 0xAu;
					stack_1FFFF8 = eax_2;
					break;
				case 3:
				case 4:
					break;
				}
			}
			kind_2 = 8u;
			arg2 = 1u;
			edi = vcGameTime + stack_1FFFF8;
			pool_index = EntityAI_pool_index(entity_ai);
			owner = EntityAI_owner(entity_ai);
			TimedEventRemoveMatching(eax_2, owner, pool_index, arg2, kind_2);
			pool_index_2 = EntityAI_pool_index(entity_ai);
			arg6 = MEM32(g_esp + 0x28u);
			point = g_esp + 0x1Cu;
			rule = MEM32(g_esp + 0x18u);
			value = MEM32(g_esp + 0x14u);
			arg2 = MEM32(g_esp + 0x10u);
			position = g_esp + 4u;
			kind = MEM32(g_esp);
			eax_2 = EventDataCreate(kind, position, arg2, value, rule, point, arg6, pool_index_2);
			owner_2 = EntityAI_owner(entity_ai);
			pool_index_3 = EntityAI_pool_index(entity_ai);
			due_time = edi;
			entity_handle = owner_2;
			entity_handle_2 = owner_2;
			data = eax_2;
			eax = TimedEventQueue(entity_ai, edi, data, entity_handle_2, entity_handle, due_time, pool_index_3);
		}
	}
	g_esp = g_esp + 0x34u;
	return eax;
}

/* A jump to MovementPatternFigureNodesDestroy, which the game runs as it closes. */
uint32_t MovementPatternFigureNodesDestroyAll(void)
{
	return MovementPatternFigureNodesDestroy();
}

/* Whether nothing of the level stands between two points: a ray from the first to the second hits
   nothing. */
void SceneRaycastIsClear(uint32_t start, uint32_t end, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, end_2 = 0, filter = 0, hit = 0, ignored = 0, ignored_2 = 0, ray = 0, vector = 0;
	uint32_t stack_4C = 0, stack = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x48u;
	stack = start;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x20u) = 0u;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	stack_4C = g_esp + 0xCu;
	end_2 = end;
	ecx = stack;
	eax = stack_4C;
	f1 = x87_round(FLOAT_AT(end_2 + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(end_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(end_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = stack;
	ecx = MEM32(eax);
	edx = MEM32(eax + 4u);
	eax = MEM32(eax + 8u);
	MEM32(g_esp) = ecx;
	ecx = g_esp + 0xCu;
	MEM32(g_esp + 4u) = edx;
	MEM32(g_esp + 8u) = eax;
	stack = ecx;
	ebx = stack;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
	stack_4C = float_to_bits((float)x87_round(sqrt(x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx)))))));
	vector = g_esp + 0xCu;
	MEM32(g_esp + 0x18u) = stack_4C;
	VectorNormalize(ecx, vector, &ignored, &ebx, p_ebp, &ignored64);
	hit = g_esp + 0x1Cu;
	filter = 1u;
	ray = g_esp;
	MEM32(g_esp + 0x1Cu) = 0u;
	MEM32(g_esp + 0x24u) = 0x1CBE4u;
	SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	g_esp = g_esp + 0x48u;
	eax = eax - eax - carry + 1u;
	*p_eax = eax;
}

/* Sets up an AI as the level starts: a behaviour record, a group, the functions for its kind, the
   behaviour reset into Idle, a weapon choice, its transform and start_mode sent to the owner, skill and
   aim_scatter, the entity's position as origin, its assigned_target turned into an entity, and
   player_radius. */
void AIInitialize(uint32_t ai, uint32_t owner)
{
	uint32_t arg5 = 0, choose_weapon = 0, data = 0, data_size = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, mode = 0, next_state = 0, object_handle = 0, owner_2 = 0, receiver = 0, sender = 0, transform = 0;
	uint32_t saved_entity_ai = 0;
	uint32_t t1 = 0;

	entity_ai = ai;
	ebx = 0u;
	if (entity_ai != 0u)
	{
		entity = owner;
		if (entity == ebx)
			return;
		t1 = EntityAI_behaviour_instance(entity_ai);
		EntityAI_push_BITS(entity_ai)[0] = ebx;
		EntityAI_push_BITS(entity_ai)[1] = ebx;
		EntityAI_push_BITS(entity_ai)[2] = ebx;
		if (t1 == 0xFFFFFFFFu)
		{
			entity_ai_2 = entity_ai;
			AIBehaviourInstanceAllocate(entity_ai_2);
		}
		if (EntityAI_group(entity_ai) == ebx)
		{
			entity_ai_2 = entity_ai;
			AIGroupCreate(entity_ai_2);
		}
		saved_entity_ai = entity_ai;
		if ((uint32_t)EntityAI_kind(entity_ai) == 2u)
		{
			entity_ai_2 = saved_entity_ai;
			AIObjectInstallHandlers(entity_ai_2);
		}
		else
		{
			entity_ai_2 = saved_entity_ai;
			AIInstallFunctions(entity_ai_2);
		}
		entity_ai_2 = entity_ai;
		AICallResetBehaviour(entity_ai_2);
		choose_weapon = EntityAI_choose_weapon(entity_ai);
		if (choose_weapon != ebx)
		{
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			x86_icall(choose_weapon, 0x0001F2AFu, 0x0001F2B1u, 2, entity_ai_2, entity_2);
		}
		transform = EntityAI_transform(entity_ai);
		owner_2 = EntityAI_owner(entity_ai);
		EntityRequestMode(owner_2, transform, &ignored, &entity_ai);
		mode = MEM32(entity_ai + 0x2A0u);
		object_handle = MEM32(entity_ai + 0x44u);
		entity_ai = GameObjectSendSetMode(entity_ai, object_handle, mode);
		ai = entity_ai;
		eax = TypeIndexGet(ai);
		ai = entity_ai;
		MEM32(entity_ai + 0x34u) = eax;
		AISetAimScatterFromSkill(ai);
		eax = MEM32(entity_ai + 0x44u);
		data_size = ebx;
		data = ebx;
		receiver = eax;
		sender = eax;
		message_id = 0x3EEu;
		MEM32(entity_ai + 0x50u) = ebx;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &entity_ai);
		next_state = 1u;
		ai = entity_ai;
		AIRequestState(ignored, ai, next_state);
		if ((MEM32(entity_ai + 4u) & 0x200000u) != 0u)
		{
			eax = MEM32(entity_ai + 0x28Cu);
			if (eax != ebx)
			{
				entity_2 = entity;
				entity_ai_2 = entity_ai;
				x86_icall(eax, 0x0001F318u, 0x0001F31Au, 2, entity_ai_2, entity_2);
			}
		}
		MEM32(entity_ai + 0xA8u) = Entity_position_BITS(entity)[0];
		MEM32(entity_ai + 0xACu) = Entity_position_BITS(entity)[1];
		MEM32(entity_ai + 0xB0u) = Entity_position_BITS(entity)[2];
		eax = MEM32(entity_ai + 0x70u);
		if (eax != ebx)
		{
			ecx = ((int32_t)eax >> 18) & 0x1Fu;
			if (ecx != 1u)
			{
				if (ecx == 5u)
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
					}
					else
						eax = GameObjectLastObject;
					if (eax == ebx)
						MEM32(entity_ai + 0x70u) = ebx;
					else
						MEM32(entity_ai + 0x70u) = MEM32(eax + 0x40u);
				}
			}
			else
			{
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
				}
				else
					eax = GameObjectLastObject;
				if (eax == ebx)
					MEM32(entity_ai + 0x70u) = ebx;
				else
					MEM32(entity_ai + 0x70u) = MEM32(eax + 0x44u);
			}
			if ((MEM8(entity_ai + 8u) & 4u) != 0u)
			{
				entity_2 = entity;
				ai = entity_ai;
				AITakeAssignedTarget(ai, entity_2);
			}
		}
		eax = MEM32(entity_ai);
		if ((eax & 8u) != 0u)
			MEM32(entity_ai) = eax | 0x10u;
		ai = entity_ai;
		AIEnableLockOn(ai);
		eax = MEM32(entity_ai + 0x44u);
		data_size = ebx;
		data = ebx;
		receiver = eax;
		sender = eax;
		message_id = 0x3EFu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &entity_ai);
		eax = MEM32(entity_ai + 0x24u);
		edi = MEM32(entity_ai + 4u) & ~0x100000u;
		MEM32(entity_ai + 4u) = edi;
		ecx = edi;
		if ((int32_t)eax < 0x3E8)
			eax = 0x3E8u;
		MEM32(entity_ai + 0x2F8u) = eax;
		if (MEM32(entity_ai + 0xC8u) == ebx)
			MEM32(entity_ai + 4u) = ecx & ~0x21F00u;
	}
}

/* Runs rule number rule_index of the state the AI is in, when the AI is on, run (detail not 0) and on a
   live channel: calls the rule's action with its parameter if its conditions hold, and queues the rule
   again after its period, 5 at least, times 33 ms (AIScheduleRule). */
uint32_t AIRunRule(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t rule_index)
{
	uint32_t action_function = 0, ai_behaviour = 0, ai_rule = 0, ai_rule_2 = 0, current = 0, delay_ms = 0, eax_2 = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, index = 0, parameter = 0, rule_index_2 = 0, state_number = 0;
	uint32_t saved_rule_index = 0;

	saved_rule_index = rule_index;
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			eax = EntityAI_detail(entity_ai);
			if (eax != 0u && (MEM8(EntityAI_flags_VA(entity_ai)) & 1u) != 0u)
			{
				eax = AIChannelMask;
				if ((EntityAI_channels(entity_ai) & eax) != 0u)
				{
					entity_ai_2 = entity_ai;
					eax = AIGetBehaviourInstance(entity_ai_2);
					ai_behaviour = eax;
					if (ai_behaviour != 0u)
					{
						index = saved_rule_index;
						current = AIBehaviour_current(ai_behaviour);
						eax = AIStateGetRule(current, index);
						ai_rule = eax;
						if (ai_rule == 0u)
							return eax;
						ai_rule_2 = ai_rule;
						entity = entity_2;
						entity_ai_2 = entity_ai;
						eax_2 = AIRuleConditionsHold(entity_ai_2, entity, ai_rule_2);
						if (eax_2 != 0u)
						{
							action_function = AIRule_action_function(ai_rule);
							if (action_function != 0u)
							{
								parameter = AIRule_parameter_BITS(ai_rule);
								entity = entity_2;
								entity_ai_2 = entity_ai;
								x86_icall(action_function, 0x0001F487u, 0x0001F489u, 3, entity_ai_2, entity, parameter);
							}
						}
						eax_2 = AIRule_period(ai_rule);
						if ((int32_t)eax_2 <= 5)
							eax_2 = 5u;
						delay_ms = eax_2 * 0x21u;
						eax = AIBehaviour_state(ai_behaviour);
						rule_index_2 = saved_rule_index;
						state_number = eax;
						entity = entity_2;
						entity_ai_2 = entity_ai;
						eax = AIScheduleRule(eax, entity_ai_2, entity, state_number, rule_index_2, delay_ms);
					}
				}
			}
		}
	}
	return eax;
}

/* Unused: LevelAIInitialize without its building of the path graph, the fire steps and the figures. */
void AIsInitialize(uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t ai = 0, ai_number = 0, delay_ms = 0, eax = 0, edi = 0, enabled = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_2 = 0, pool = 0;
	double f0 = 0, t1 = 0;

	TargetListBuild(&ignored, &ignored_2);
	pool = EntityAIs_VA;
	entity_ai = EntityAIPoolFindFirstActive(pool);
	esi = entity_ai;
	if (esi != 0u)
	{
		do
		{
			eax = MEM32(esi + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			owner_2 = eax;
			ai = esi;
			AIInitialize(ai, owner_2);
			pool = EntityAIs_VA;
			eax = EntityAIPoolFindNextActive(pool);
			esi = eax;
		} while (esi != 0u);
	}
	eax = EntityAICount;
	edi = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			ai_number = edi;
			pool = EntityAIs_VA;
			EntityAIPoolGet(pool, ai_number, &entity_ai, &ignored_3);
			entity_ai_3 = entity_ai;
			if (entity_ai_3 != 0u)
			{
				owner = EntityAI_owner(entity_ai_3);
				if (owner != GameObjectLastHandle)
				{
					entity_handle = owner;
					GameObjectFromHandle(entity_handle, &entity, &ignored_3, &ignored_2);
				}
				else
					entity = GameObjectLastObject;
				enabled = 1u;
				entity_2 = entity;
				EntitySetLockOnEnabled(entity_2, enabled);
			}
			eax = EntityAICount;
			edi++;
		} while ((int32_t)edi < (int32_t)eax);
	}
	edi = 0u;
	if ((int32_t)eax <= 0)
	{
		f0 = 4e+03;
		t1 = (double)LevelFarPlane;
		AIGroupDestroyCallback = 0x9DCB0u;
		TargetListRebuildRequested = 1u;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (!(f0 < t1))
		{
			AIFarDistance_BITS = LevelFarPlane_BITS;
			*p_eax = eax;
			return;
		}
		AIFarDistance_BITS = 0x457A0000u;
		*p_eax = eax;
		return;
	}
	do
	{
		ai_number = edi;
		pool = EntityAIs_VA;
		EntityAIPoolGet(pool, ai_number, &entity_ai, &ignored_3);
		entity_ai_3 = entity_ai;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
			{
				entity_handle = owner;
				GameObjectFromHandle(entity_handle, &entity, &ignored_3, &ignored_2);
			}
			else
				entity = GameObjectLastObject;
			delay_ms = 0u;
			entity_2 = entity;
			entity_ai_2 = entity_ai_3;
			AIScheduleStateStart(entity, entity_ai_2, entity_2, delay_ms);
		}
		eax = EntityAICount;
		edi++;
	} while ((int32_t)edi < (int32_t)eax);
	f0 = 4e+03;
	t1 = (double)LevelFarPlane;
	AIGroupDestroyCallback = 0x9DCB0u;
	TargetListRebuildRequested = 1u;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		AIFarDistance_BITS = LevelFarPlane_BITS;
		*p_eax = eax;
		return;
	}
	AIFarDistance_BITS = 0x457A0000u;
	*p_eax = eax;
}

/* Walks the rules of the state the AI arg0 of entity arg1 is in and runs the ones whose action is of
   class arg4 (AIActionClasses): an unscheduled rule, when arg2 is set, at once (its conditions, then its
   action); a scheduled one, when arg3 is set, through AIRunRule, which queues it again. */
uint32_t AIRunRulesOfClass(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled, uint32_t action_class)
{
	uint32_t action_function = 0, ai_rule = 0, ai_rule_2 = 0, ai_rule_3 = 0, ai_state = 0, eax_2 = 0, edi = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, index = 0, parameter = 0, rule_index = 0;
	uint32_t saved_action_class = 0, saved_run_scheduled = 0, saved_run_unscheduled = 0, stack = 0;

	stack = ai;
	saved_run_unscheduled = run_unscheduled;
	saved_run_scheduled = run_scheduled;
	saved_action_class = action_class;
	entity_ai = stack;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u)
		return eax;
	entity_ai_2 = entity_ai;
	eax = AIGetBehaviourInstance(entity_ai_2);
	if (eax == 0u)
		return eax;
	eax = AIBehaviour_current(eax);
	stack = eax;
	if (eax == 0u)
		return eax;
	edi = 0u;
	if (AIState_rule_count(eax) <= 0)
		return eax;
	for (;;)
	{
		index = edi;
		ai_state = eax;
		ai_rule = AIStateGetRule(ai_state, index);
		ai_rule_2 = ai_rule;
		if (ai_rule_2 == 0u)
		{
			eax = MEM32(stack + 0x80u);
			edi++;
			if ((int32_t)eax <= (int32_t)edi)
				break;
			eax = stack;
			continue;
		}
		eax_2 = AIRule_unscheduled(ai_rule_2);
		if (eax_2 == 0u)
		{
			if (saved_run_scheduled == 0u)
			{
				eax = MEM32(stack + 0x80u);
				edi++;
				if ((int32_t)eax <= (int32_t)edi)
					break;
				eax = stack;
				continue;
			}
		}
		else
		{
			if (saved_run_unscheduled == 0u)
			{
				eax = MEM32(stack + 0x80u);
				edi++;
				if ((int32_t)eax <= (int32_t)edi)
					break;
				eax = stack;
				continue;
			}
			if (eax_2 == 0u)
			{
				if (saved_run_scheduled == 0u)
				{
					eax = MEM32(stack + 0x80u);
					edi++;
					if ((int32_t)eax <= (int32_t)edi)
						break;
					eax = stack;
					continue;
				}
			}
		}
		if (AIActionClasses((uint32_t)AIRule_action(ai_rule_2)) == saved_action_class)
		{
			if (eax_2 == 0u)
			{
				rule_index = edi;
				entity = entity_2;
				entity_ai_2 = entity_ai;
				AIRunRule(eax_2, entity_ai_2, entity, rule_index);
			}
			else
			{
				ai_rule_3 = ai_rule_2;
				entity = entity_2;
				entity_ai_2 = entity_ai;
				eax_2 = AIRuleConditionsHold(entity_ai_2, entity, ai_rule_3);
				if (eax_2 != 0u)
				{
					action_function = AIRule_action_function(ai_rule_2);
					if (action_function != 0u)
					{
						parameter = AIRule_parameter_BITS(ai_rule_2);
						entity = entity_2;
						entity_ai_2 = entity_ai;
						x86_icall(action_function, 0x0001F6AFu, 0x0001F6B1u, 3, entity_ai_2, entity, parameter);
					}
				}
			}
		}
		eax = MEM32(stack + 0x80u);
		edi++;
		if ((int32_t)eax <= (int32_t)edi)
			break;
		eax = stack;
	}
	return eax;
}

/* Runs the rules of the AI's state by their actions' class (AIRunRulesOfClass): class 4, the ones that
   change the state, first; then, unless one asked for a state (the instance's next_state), classes 1, 2
   and 3. run_unscheduled and run_scheduled choose the unscheduled and the scheduled rules. */
uint32_t AIRunStateRules(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled)
{
	uint32_t action_class = 0, ebp = 0, ebx = 0, edi = 0, entity_ai = 0, entity_ai_2 = 0;
	uint32_t saved_run_scheduled = 0, saved_run_unscheduled = 0, saved_entity = 0, stack = 0;

	stack = ai;
	saved_entity = entity;
	saved_run_unscheduled = run_unscheduled;
	saved_run_scheduled = run_scheduled;
	entity_ai = stack;
	if (entity_ai != 0u)
	{
		entity_ai_2 = entity_ai;
		eax = AIGetBehaviourInstance(entity_ai_2);
		stack = eax;
		if (eax != 0u)
		{
			edi = saved_entity;
			if (edi != 0u)
			{
				ebx = saved_run_scheduled;
				ebp = saved_run_unscheduled;
				action_class = 4u;
				run_scheduled = ebx;
				run_unscheduled = ebp;
				entity = edi;
				entity_ai_2 = entity_ai;
				AIRunRulesOfClass(eax, entity_ai_2, entity, run_unscheduled, run_scheduled, action_class);
				eax = stack;
				if ((uint32_t)AIBehaviour_next_state(eax) == 0u)
				{
					action_class = 1u;
					run_scheduled = ebx;
					run_unscheduled = ebp;
					entity = edi;
					entity_ai_2 = entity_ai;
					eax = AIRunRulesOfClass(eax, entity_ai_2, entity, run_unscheduled, run_scheduled, action_class);
					action_class = 2u;
					run_scheduled = ebx;
					run_unscheduled = ebp;
					entity = edi;
					entity_ai_2 = entity_ai;
					eax = AIRunRulesOfClass(eax, entity_ai_2, entity, run_unscheduled, run_scheduled, action_class);
					action_class = 3u;
					run_scheduled = ebx;
					run_unscheduled = ebp;
					entity = edi;
					entity_ai_2 = entity_ai;
					eax = AIRunRulesOfClass(eax, entity_ai_2, entity, run_unscheduled, run_scheduled, action_class);
				}
			}
		}
	}
	return eax;
}

/* Starts the rules of the state the AI is in: drops the owner's pending rule events (kind 6), runs every
   scheduled rule once (AIRunStateRules), which queues each, and queues the state's start
   (AIScheduleStateStart). From AIEnterNextState, and from AIUpdateDistances, AIRefreshAndStartRules and
   AIChannelActionSetEnabled. */
uint32_t AIStartStateRules(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint32_t arg2 = 0, delay_ms = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, kind = 0, owner_2 = 0, owner_3 = 0, row = 0, run_scheduled = 0, run_unscheduled = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		owner_2 = owner;
		if (owner_2 != 0u)
		{
			eax = EntityAI_pool_index(entity_ai);
			kind = 6u;
			arg2 = 1u;
			row = eax;
			owner_3 = EntityAI_owner(entity_ai);
			eax = TimedEventRemoveMatching(eax, owner_3, row, arg2, kind);
			run_scheduled = 1u;
			run_unscheduled = 0u;
			entity = owner_2;
			entity_ai_2 = entity_ai;
			eax = AIRunStateRules(eax, entity_ai_2, entity, run_unscheduled, run_scheduled);
			delay_ms = 0u;
			entity = owner_2;
			entity_ai_2 = entity_ai;
			eax = AIScheduleStateStart(eax, entity_ai_2, entity, delay_ms);
		}
	}
	return eax;
}

/* Runs the rules of the AI's state that are run at once rather than queued. */
void AIRunUnscheduledRules(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, run_scheduled = 0, run_unscheduled = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			run_scheduled = 0u;
			run_unscheduled = 1u;
			entity = entity_2;
			entity_ai_2 = entity_ai;
			AIRunStateRules(entity_2, entity_ai_2, entity, run_unscheduled, run_scheduled);
		}
	}
}

/* The end of a change of state: stops the AI where it is when it comes from a state (AIActionStop),
   takes the state asked for (AIBehaviourEnterNextState) and starts its rules (AIStartStateRules). */
uint32_t AIEnterNextState(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint32_t ai_behaviour = 0, ai_behaviour_2 = 0, ai_behaviour_3 = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u && (uint32_t)EntityAI_behaviour_instance(entity_ai) != 0xFFFFFFFFu)
	{
		entity = owner;
		if (entity != 0u)
		{
			entity_ai_2 = entity_ai;
			ai_behaviour = AIGetBehaviourInstance(entity_ai_2);
			ai_behaviour_3 = ai_behaviour;
			if ((uint32_t)AIBehaviour_previous_state(ai_behaviour_3) != 0u)
			{
				entity_ai_2 = entity_ai;
				AIActionStop(ai_behaviour, entity_ai_2);
			}
			ai_behaviour_2 = ai_behaviour_3;
			eax = AIBehaviourEnterNextState(ai_behaviour_2);
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			eax = AIStartStateRules(eax, entity_ai_2, entity_2);
		}
	}
	return eax;
}

/* Keeps the AI's distances: to the nearer player (player_distance), to its target (target_distance,
   dropping one with no position), to destination and to origin; sets detail from them and starts the
   state's rules when detail was 0. */
uint32_t AIUpdateDistances(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint8_t flags = 0;
	uint32_t a = 0, assigned_target = 0, assigned_target_2 = 0, b = 0, detail = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_3 = 0, object_handle = 0, owner_2 = 0, player = 0, player_2 = 0, player_3 = 0, player_handle = 0, player_handle_2 = 0, target_handle = 0, vector = 0;
	uint32_t saved_detail = 0, stack = 0, stack_18 = 0, saved_owner = 0, stack_200000 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = ai;
	saved_owner = owner;
	entity_ai = stack_200000;
	player = 0u;
	player_2 = 0u;
	if (entity_ai != 0u)
	{
		eax = owner;
		if (eax == 0u)
		{
			g_esp = g_esp + 0xCu;
			return eax;
		}
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target != 0u)
		{
			edi = entity_ai + 0x74u;
			vector = edi;
			object_handle = assigned_target;
			ObjectHandleGetPosition(object_handle, vector);
			b = saved_owner + 8u;
			a = edi;
			f0 = VectorDistance(a, b);
			EntityAI_assigned_target_distance(entity_ai) = (float)f0;
			assigned_target_2 = EntityAI_assigned_target(entity_ai);
			ObjectHandleIsAlive(assigned_target_2, &eax_2, &ignored, &ignored_3);
			if (eax_2 == 0u)
			{
				EntityAI_assigned_target(entity_ai) = eax_2;
				if (EntityAI_target_type(entity_ai) < 0)
					EntityAI_target_flags(entity_ai) &= ~8u;
			}
		}
		player_handle_2 = Players(0);
		ObjectHandleIsAlive(player_handle_2, &eax_2, &ignored, &ignored_3);
		if (eax_2 != 0u)
		{
			player_handle = Players(0);
			if (player_handle != GameObjectLastHandle)
			{
				player_handle_2 = player_handle;
				GameObjectFromHandle(player_handle_2, &player_3, &ignored, &ignored_3);
				player = player_3;
			}
			else
				player = GameObjectLastObject;
			entity_handle = Player_entity_handle(player);
			if (entity_handle != GameObjectLastHandle)
			{
				entity_handle_2 = entity_handle;
				GameObjectFromHandle(entity_handle_2, &entity_2, &ignored, &ignored_3);
			}
			else
				entity_2 = GameObjectLastObject;
			b = entity_2 + 8u;
			a = saved_owner + 8u;
			f0 = VectorDistance(a, b);
			EntityAI_player_distance(entity_ai) = (float)f0;
		}
		player_handle_2 = Players(1);
		ObjectHandleIsAlive(player_handle_2, &eax_2, &ignored, &ignored_3);
		if (eax_2 != 0u)
		{
			player_handle = Players(1);
			if (player_handle != GameObjectLastHandle)
			{
				player_handle_2 = player_handle;
				GameObjectFromHandle(player_handle_2, &player_3, &ignored, &ignored_3);
				player_2 = player_3;
			}
			else
				player_2 = GameObjectLastObject;
			entity_handle = Player_entity_handle(player_2);
			if (entity_handle != GameObjectLastHandle)
			{
				entity_handle_2 = entity_handle;
				GameObjectFromHandle(entity_handle_2, &entity_2, &ignored, &ignored_3);
			}
			else
				entity_2 = GameObjectLastObject;
			b = entity_2 + 8u;
			edi = saved_owner + 8u;
			a = edi;
			f0 = VectorDistance(a, b);
			if (!(f0 > (double)EntityAI_player_distance(entity_ai)))
			{
				entity_handle = Player_entity_handle(player_2);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle_2 = entity_handle;
					GameObjectFromHandle(entity_handle_2, &entity_2, &ignored, &ignored_3);
				}
				else
					entity_2 = GameObjectLastObject;
				b = entity_2 + 8u;
				a = edi;
				f0 = VectorDistance(a, b);
			}
			else
				f0 = (double)EntityAI_player_distance(entity_ai);
			EntityAI_player_distance(entity_ai) = (float)f0;
		}
		if (player == 0u)
		{
			if (player_2 == 0u)
				eax_2 = EntityAI_flags(entity_ai) & ~2u;
			else
			{
				target_handle = MEM32(player_2 + 0x44u);
				entity_ai_2 = entity_ai;
				AICanSeeObject(entity_ai_2, target_handle, &eax_2, &player_2);
				if (eax_2 == 0u)
					eax_2 = EntityAI_flags(entity_ai) & ~2u;
				else
					eax_2 = EntityAI_flags(entity_ai) | 2u;
			}
		}
		else
		{
			target_handle = MEM32(player + 0x44u);
			entity_ai_2 = entity_ai;
			AICanSeeObject(entity_ai_2, target_handle, &eax_2, &player_2);
			if (eax_2 != 0u)
				eax_2 = EntityAI_flags(entity_ai) | 2u;
			else if (player_2 == 0u)
				eax_2 = EntityAI_flags(entity_ai) & ~2u;
			else
			{
				target_handle = MEM32(player_2 + 0x44u);
				entity_ai_2 = entity_ai;
				AICanSeeObject(entity_ai_2, target_handle, &eax_2, &player_2);
				if (eax_2 == 0u)
					eax_2 = EntityAI_flags(entity_ai) & ~2u;
				else
					eax_2 = EntityAI_flags(entity_ai) | 2u;
			}
		}
		detail = EntityAI_detail(entity_ai);
		EntityAI_flags(entity_ai) = eax_2;
		entity_3 = saved_owner;
		owner_2 = EntityAI_owner(entity_ai);
		saved_detail = detail;
		ObjectGetTargetHandle(owner_2, entity_3, &eax_2, &ignored);
		edi = eax_2;
		vector = g_esp;
		object_handle = edi;
		eax_2 = ObjectHandleGetPosition(object_handle, vector);
		entity = saved_owner;
		if (eax_2 == 0u)
		{
			EntityAI_target_distance_BITS(entity_ai) = 0u;
			EntityAI_target(entity_ai) = 0u;
			EntityAI_state_flags(entity_ai) &= ~0x80000u;
		}
		else
		{
			b = g_esp;
			a = entity + 8u;
			f0 = VectorDistance(a, b);
			EntityAI_target_distance(entity_ai) = (float)f0;
		}
		eax_2 = entity + 8u;
		stack_200000 = entity_ai + 0x58u;
		stack_18 = eax_2;
		ebx = stack_18;
		ecx = stack_200000;
		f0_2 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0_2 * f0_2) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		EntityAI_destination_distance_BITS(entity_ai) = stack;
		stack_200000 = entity_ai + 0xA8u;
		stack = eax_2;
		ebx = stack;
		ecx = stack_200000;
		f0_2 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_18 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0_2 * f0_2) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		EntityAI_origin_distance_BITS(entity_ai) = stack_18;
		if (edi != 0u)
		{
			if (!((double)(int32_t)EntityAI_attention_radius(entity_ai) >= (double)EntityAI_target_distance(entity_ai)) || !((double)(int32_t)EntityAI_player_radius(entity_ai) >= (double)EntityAI_player_distance(entity_ai)))
			{
				EntityAI_detail(entity_ai) = 2;
				AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
				eax = EntityAI_detail(entity_ai);
				if ((int32_t)eax > 0 && (int32_t)eax <= 4)
				{
					eax = saved_detail;
					if (eax == 0u)
					{
						entity_3 = entity;
						entity_ai_2 = entity_ai;
						eax = AIStartStateRules(eax, entity_ai_2, entity_3);
					}
				}
				g_esp = g_esp + 0xCu;
				return eax;
			}
			EntityAI_detail(entity_ai) = 3;
			AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
			eax = EntityAI_detail(entity_ai);
			if ((int32_t)eax > 0 && (int32_t)eax <= 4)
			{
				eax = saved_detail;
				if (eax == 0u)
				{
					entity_3 = entity;
					entity_ai_2 = entity_ai;
					eax = AIStartStateRules(eax, entity_ai_2, entity_3);
				}
			}
			g_esp = g_esp + 0xCu;
			return eax;
		}
		if ((double)(int32_t)EntityAI_player_radius(entity_ai) >= (double)EntityAI_player_distance(entity_ai))
		{
			EntityAI_detail(entity_ai) = 2;
			AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
		}
		else
		{
			flags = (uint8_t)EntityAI_flags(entity_ai);
			if ((flags & 2u) != 0u || (double)EntityAI_player_distance(entity_ai) <= (double)AIFarDistance || (flags & 0x20u) == 0u)
			{
				EntityAI_detail(entity_ai) = 1;
				AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
				eax = EntityAI_detail(entity_ai);
				if ((int32_t)eax > 0 && (int32_t)eax <= 4)
				{
					eax = saved_detail;
					if (eax == 0u)
					{
						entity_3 = entity;
						entity_ai_2 = entity_ai;
						eax = AIStartStateRules(eax, entity_ai_2, entity_3);
					}
				}
				g_esp = g_esp + 0xCu;
				return eax;
			}
			EntityAI_detail(entity_ai) = 4;
		}
		eax = EntityAI_detail(entity_ai);
		if ((int32_t)eax > 0 && (int32_t)eax <= 4)
		{
			eax = saved_detail;
			if (eax == 0u)
			{
				entity_3 = entity;
				entity_ai_2 = entity_ai;
				eax = AIStartStateRules(eax, entity_ai_2, entity_3);
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Brings an AI's distances up to date and starts the rules of its state. */
uint32_t AIRefreshAndStartRules(uint32_t eax, uint32_t unit, uint32_t target)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = unit;
	if (entity_ai != 0u)
	{
		entity = target;
		if (entity != 0u)
		{
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			eax = AIUpdateDistances(eax, entity_ai_2, entity_2);
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			eax = AIStartStateRules(eax, entity_ai_2, entity_2);
		}
	}
	return eax;
}

/* The AI's update, from its entity's own. Switched off, on no live channel or at detail 0 it stops the
   entity (AIActionStop); otherwise it counts its timers, drops locks out of range, updates its
   distances, answers a state request and runs its group or, in none, its behaviour (AIThink), and stops
   controls left held with no move_steering. */
uint32_t AIUpdate(uint32_t ebx, uint32_t ebp, uint32_t entity_ai, uint32_t entity_record)
{
	uint32_t destroy_move = 0, destroy_turn = 0, eax = 0, edi = 0, entity = 0, entity_ai_2 = 0, group = 0, ignored = 0, ignored_2 = 0, owner = 0, second_timer = 0, tracker = 0;

	entity_ai_2 = entity_ai;
	if (entity_ai_2 == 0u)
		return ebp;
	edi = entity_record;
	if (edi == 0u)
		return ebp;
	if ((MEM8(EntityAI_flags_VA(entity_ai_2)) & 1u) == 0u || (EntityAI_channels(entity_ai_2) & AIChannelMask) == 0u)
	{
		entity_ai = entity_ai_2;
		AIActionStop(eax, entity_ai);
		return ebp;
	}
	owner = EntityAI_owner(entity_ai_2);
	ObjectHandleIsAlive(owner, &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return ebp;
	second_timer = EntityAI_second_timer(entity_ai_2);
	EntityAI_timer(entity_ai_2)++;
	tracker = edi + 0x1A0u;
	EntityAI_second_timer(entity_ai_2) = second_timer + 1u;
	EntityAI_move_flags(entity_ai_2) = 0u;
	EntityAI_turn_flags(entity_ai_2) = 0u;
	EntityDropTargetOutOfRange(tracker);
	entity = edi;
	entity_ai = entity_ai_2;
	AIUpdateDistances(eax, entity_ai, entity);
	if ((uint32_t)EntityAI_detail(entity_ai_2) == 0u)
	{
		entity_ai = entity_ai_2;
		AIActionStop(eax, entity_ai);
		return ebp;
	}
	entity = edi;
	entity_ai = entity_ai_2;
	AIAnswerStateRequest(entity_ai, entity);
	group = EntityAI_group(entity_ai_2);
	AIGroupRefresh(ebx, group, &ebp, &edi);
	group = EntityAI_group(entity_ai_2);
	eax = EntityListHasEntries(group);
	if (eax != 0u)
	{
		group = EntityAI_group(entity_ai_2);
		AIGroupUpdate(group);
		if (MEM32(edi + 0xA0u) == 0u && (FLOAT_AT(edi + 0x20u) != 0.0f || FLOAT_AT(edi + 0x24u) != 0.0f))
		{
			destroy_move = 0u;
			destroy_turn = 1u;
			owner = EntityAI_owner(entity_ai_2);
			SteeringDestroy(owner, destroy_turn, destroy_move);
		}
		EntityAI_timers_start(entity_ai_2) = TimedEventsTime;
		return ebp;
	}
	group = EntityAI_group(entity_ai_2);
	eax = AIIsHeldByGroup(group);
	if (eax != 0u)
	{
		if (MEM32(edi + 0xA0u) == 0u && (FLOAT_AT(edi + 0x20u) != 0.0f || FLOAT_AT(edi + 0x24u) != 0.0f))
		{
			destroy_move = 0u;
			destroy_turn = 1u;
			owner = EntityAI_owner(entity_ai_2);
			SteeringDestroy(owner, destroy_turn, destroy_move);
		}
		EntityAI_timers_start(entity_ai_2) = TimedEventsTime;
		return ebp;
	}
	entity = edi;
	entity_ai = entity_ai_2;
	AIThink(entity_ai, entity);
	if (MEM32(edi + 0xA0u) == 0u && (FLOAT_AT(edi + 0x20u) != 0.0f || FLOAT_AT(edi + 0x24u) != 0.0f))
	{
		destroy_move = 0u;
		destroy_turn = 1u;
		owner = EntityAI_owner(entity_ai_2);
		SteeringDestroy(owner, destroy_turn, destroy_move);
	}
	EntityAI_timers_start(entity_ai_2) = TimedEventsTime;
	return ebp;
}

/* The level's AI channel action: turns the channels of the mask on or off in AIChannelMask; turned on,
   every AI of those channels measures its distances again (AIUpdateDistances) and starts its state's
   rules (AIStartStateRules). */
void AIChannelActionSetEnabled(uint32_t mask, uint32_t enabled)
{
	uint32_t ai = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mask_2 = 0, owner = 0;
	uint32_t t1 = 0;

	t1 = enabled;
	eax = AIChannelMask;
	if (t1 == 0u)
	{
		AIChannelMask = eax & ~mask;
		return;
	}
	mask_2 = mask;
	AIChannelMask = eax | mask_2;
	edi = EntityAI_owner_VA(EntityAIs_VA);
	do
	{
		if (MEM32(edi + 8u) != 0xFFFFFFFFu && (MEM32(edi - 0x24u) & mask_2) != 0u)
		{
			eax = MEM32(edi);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				esi = eax;
			}
			else
				esi = GameObjectLastObject;
			if (edi - 0x44u != 0u && esi != 0u)
			{
				ebx = edi - 0x44u;
				owner = esi;
				ai = ebx;
				AIUpdateDistances(eax, ai, owner);
				owner = esi;
				ai = ebx;
				AIStartStateRules(eax, ai, owner);
			}
		}
		edi += 0x300u;
	} while ((int32_t)edi < 0x2B5DA4);
}

/* Gives the address 0x1E6BD8 of the list of target handles of the objects whose team (+0x184) is 1, the
   one TargetListBuild fills; TeamCountWithinRadius walks it. */
uint32_t TargetListPositiveTeamGetEntries(void)
{
	uint32_t eax = 0;

	eax = TargetListPositive_VA;
	return eax;
}

/* Gives the address 0x1E6C58 of the list of target handles of the objects whose team (+0x184) is -1, the
   one TargetListBuild fills; TeamCountWithinRadius walks it. */
uint32_t TargetListNegativeTeamGetEntries(void)
{
	uint32_t eax = 0;

	eax = TargetListNegative_VA;
	return eax;
}

/* Gives the number of handles in the team 1 target list (the count at 0x1E6BD0). */
uint32_t TargetListPositiveTeamGetCount(void)
{
	uint32_t eax = 0;

	eax = TargetListPositiveCount;
	return eax;
}

/* Gives the number of handles in the team -1 target list (the count at 0x1E6C50). */
uint32_t TargetListNegativeTeamGetCount(void)
{
	uint32_t eax = 0;

	eax = TargetListNegativeCount;
	return eax;
}

/* Lists who may be targeted, for team 1 and for team -1, up to 30 each: the entities that pass
   HandleIsValidTarget among those with an AI, the players' and the targetable types (HandleIsVehicle). */
void TargetListBuild(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, player_handle = 0, target_handle = 0;
	uint32_t saved_edx = 0, stack = 0, stack_C = 0, stack_10 = 0;

	x86_rep_stos32(TargetListNegative_VA, 0u, 0x1Eu);
	x86_rep_stos32(TargetListPositive_VA, 0u, 0x1Eu);
	eax = GameObjectFamilies(2);
	ecx = MEM32(eax + 0x20Cu);
	edx = 0u;
	TargetListPositiveCount = 0u;
	TargetListNegativeCount = 0u;
	stack = 0u;
	if ((int32_t)ecx <= 0)
	{
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	stack_10 = 0x10u;
	do
	{
		ebp = MEM32(stack_10 + eax);
		if (ebp != 0u)
		{
			edx = MEM32(ebp + 0x28u);
			ecx = 0u;
			saved_edx = edx;
			stack_C = 0u;
			if ((int32_t)edx > 0)
			{
				do
				{
					esi = MEM32((MEM32(ebp) + 0x1Cu) * ecx + MEM32(ebp + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							ebx = eax;
						}
						else
							ebx = GameObjectLastObject;
						entity = ebx;
						entity_ai = EntityGetAI(entity);
						if (entity_ai != 0u)
						{
							target_handle = esi;
							HandleIsValidTarget(target_handle, &eax, &ignored);
							if (eax != 0u)
							{
								eax = TargetListPositiveCount;
								if ((int32_t)eax < 0x1E && MEM32(ebx + 0x184u) == 1u)
								{
									TargetListPositive(eax) = esi;
									TargetListPositiveCount = eax + 1u;
								}
								eax = TargetListNegativeCount;
								if ((int32_t)eax < 0x1E && MEM32(ebx + 0x184u) == 0xFFFFFFFFu)
								{
									TargetListNegative(eax) = esi;
									TargetListNegativeCount = eax + 1u;
								}
							}
						}
						else
						{
							player_handle = Players(0);
							edi = 0u;
							if (player_handle != 0u && MEM32(ebx + 0x18Cu) == player_handle)
								edi = 1u;
							player_handle = Players(1);
							if (player_handle != 0u && MEM32(ebx + 0x18Cu) == player_handle)
								edi = 1u;
							target_handle = esi;
							eax = HandleIsVehicle(target_handle);
							if (eax != 0u || edi != 0u)
							{
								target_handle = esi;
								HandleIsValidTarget(target_handle, &eax, &ignored);
								if (eax != 0u)
								{
									eax = TargetListPositiveCount;
									if ((int32_t)eax < 0x1E && MEM32(ebx + 0x184u) == 1u)
									{
										TargetListPositive(eax) = esi;
										TargetListPositiveCount = eax + 1u;
									}
									eax = TargetListNegativeCount;
									if ((int32_t)eax < 0x1E && MEM32(ebx + 0x184u) == 0xFFFFFFFFu)
									{
										TargetListNegative(eax) = esi;
										TargetListNegativeCount = eax + 1u;
									}
								}
							}
						}
					}
					ecx = stack_C + 1u;
					stack_C = ecx;
				} while ((int32_t)ecx < (int32_t)saved_edx);
				eax = GameObjectFamilies(2);
			}
		}
		edx = MEM32(eax + 0x20Cu);
		ecx = stack + 1u;
		stack = ecx;
		stack_10 = stack_10 + 4u;
	} while ((int32_t)ecx < (int32_t)edx);
	*p_eax = eax;
	*p_edx = edx;
}

/* Sets the kind of an entity's AI, from the level's entity or the spawn group; 2 gets the other set of
   functions. */
uint32_t EntityAISetKind(uint32_t eax, uint32_t table, uint32_t entity, uint32_t value)
{
	uint32_t entity_ai = 0;

	entity_ai = table;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			eax = Entity_ai(eax);
			if ((int32_t)eax >= 0 && (int32_t)eax < 0x26)
			{
				eax = (eax * 3u) << 8;
				MEM32(eax + entity_ai + 0x40u) = value;
			}
		}
	}
	return eax;
}

/* Gives an entity a free row of the table of pairs (58 of them) as its pair_slot, its handle on the
   diagonal; 0 when the table is full. */
void PairTableAddObject(uint32_t ebx, uint32_t value, uint32_t object, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t ebx_2 = 0, edx = 0, esi_2 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = value;
	MEM32(g_esp + 8u) = object;
	edx = ObjectPairNextFree;
	if (edx == 0xFFFFFFFFu)
	{
		*p_eax = 0u;
		g_esp = g_esp + 0xCu;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = edx + 1u;
	ebx_2 = edx;
	if ((int32_t)esi_2 < 0x3A)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_edi;
		x86_rep_stos32((edx * 0x3Au + esi_2) * 4u + ObjectPairCache_VA, 0u, 0x3Au - esi_2);
		*p_edi = MEM32(g_esp);
		g_esp = g_esp + 4u;
	}
	MEM32(edx * 0xECu + ObjectPairCache_VA) = MEM32(g_esp + 0xCu);
	MEM32(MEM32(g_esp + 0x10u) + 0x21Cu) = edx;
	edx = x86_srem64((uint32_t)((int32_t)esi_2 >> 31), esi_2, 0x3Au);
	ObjectPairNextFree = edx;
	if (edx == ebx_2)
	{
		ObjectPairNextFree = 0xFFFFFFFFu;
		esi_2 = MEM32(g_esp);
		*p_eax = 1u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_esi = esi_2;
		return;
	}
	do
	{
		if (MEM32(edx * 0xECu + ObjectPairCache_VA) == 0u)
		{
			ObjectPairNextFree = edx;
			if (edx != ebx_2)
			{
				esi_2 = MEM32(g_esp);
				*p_eax = 1u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0xCu;
				*p_esi = esi_2;
				return;
			}
			ObjectPairNextFree = 0xFFFFFFFFu;
			esi_2 = MEM32(g_esp);
			*p_eax = 1u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0xCu;
			*p_esi = esi_2;
			return;
		}
		edx = x86_srem64((uint32_t)((int32_t)(edx + 1u) >> 31), edx + 1u, 0x3Au);
	} while (edx != ebx_2);
	esi_2 = MEM32(g_esp);
	ObjectPairNextFree = edx;
	ObjectPairNextFree = 0xFFFFFFFFu;
	*p_eax = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_esi = esi_2;
}

/* Frees an entity's row of the table of pairs, which becomes the next one given. */
void PairTableRemoveObject(uint32_t object)
{
	uint32_t pair_slot = 0;

	pair_slot = Entity_pair_slot(object);
	if (pair_slot != 0xFFFFFFFFu)
	{
		ObjectPairNextFree = pair_slot;
		x86_rep_stos32(pair_slot * 0xE8u + ObjectPairCache_VA, 0u, 0x3Au);
		MEM32(pair_slot * 0xECu + ObjectPairCache_VA) = 0u;
	}
}

/* The distance between two entities as the table of pairs last had it, 0 for one without a pair_slot. */
uint32_t ObjectPairGetCachedDistance(uint32_t object, uint32_t other)
{
	uint32_t eax = 0, ecx = 0;

	ecx = Entity_pair_slot(object);
	eax = Entity_pair_slot(other);
	if ((int32_t)ecx < 0 || (int32_t)eax < 0)
	{
		eax = 0u;
		return eax;
	}
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx ^= eax;
		eax ^= ecx;
		ecx ^= eax;
	}
	eax = ObjectPairCache(eax * 0x3Au + ecx) & 0x7FFFFFFFu;
	return eax;
}

/* For the AI script's CallStrike: of the spawn group nodes of kind 5 that still have something to spawn,
   sends the one nearest the entity message 0x2B8E. */
void AICallStrikeOnNearestSpawnGroup(uint32_t object_handle, uint32_t object, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_3 = 0, message_id = 0, node_handle = 0, receiver = 0, sender = 0, vector = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, saved_esi = 0, saved_object = 0, saved_object_handle = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	saved_object_handle = object_handle;
	saved_object = object;
	eax = object;
	ebp = 0u;
	stack_20 = 0x501502F9u;
	stack_1C = 0u;
	if (eax != 0u)
	{
		edi = MEM32(GameObjectFamilies(11) + 0x4Cu);
		eax = MEM32(edi + 0x28u);
		saved_eax = eax;
		if ((int32_t)eax <= (int32_t)ebp)
		{
			g_esp = g_esp + 0xCu;
			*p_eax = eax;
			return;
		}
		saved_esi = *p_esi;
		do
		{
			esi = MEM32((MEM32(edi) + 0x1Cu) * ebp + MEM32(edi + 0x24u));
			if ((int32_t)(esi & 0x7F800000u) > 0)
			{
				node_handle = esi;
				eax = NodeGetOwnPart(node_handle);
				if (MEM32(eax + 0x354u) == 5u)
				{
					node_handle = esi;
					eax = SpawnGroupNodeHasSpawnedAll(node_handle);
					if (eax == 0u)
					{
						vector = g_esp;
						object_handle = esi;
						ObjectHandleGetPosition(object_handle, vector);
						stack_18 = g_esp;
						stack = saved_object + 8u;
						ebx = stack;
						ecx = stack_18;
						f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						stack_24 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
						if (x87_float(stack_24) < x87_float(stack_20))
						{
							stack_1C = esi;
							stack_20 = stack_24;
						}
					}
				}
			}
			ebp++;
		} while ((int32_t)ebp < (int32_t)saved_eax);
		eax = stack_1C;
		*p_esi = saved_esi;
		if (eax != 0u)
		{
			data_size = 0u;
			data = 0u;
			receiver = eax;
			sender = saved_object_handle;
			message_id = 0x2B8Eu;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_3, p_esi);
		}
	}
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
}

/* Whether the target is ahead of the entity: the direction to it is within about 70 degrees of the
   entity's forward (a dot product over 0.35). */
uint32_t ObjectIsInFrontCone(uint32_t entity, uint32_t entity_handle, uint32_t target)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, entity_2 = 0, entity_3 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, out = 0, target_2 = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_200000 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = entity;
	entity_2 = stack_200000;
	if (entity_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	target_2 = target;
	if (target_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	ebp = entity_handle;
	handle = ebp;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack = entity_2 + 8u;
	stack_1C = target_2 + 8u;
	stack_200000 = g_esp;
	ebx = stack_1C;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = g_esp;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
	entity_3 = entity_2;
	out = g_esp + 0xCu;
	EntityGetForward(out, entity_3, &ebx, &ebp);
	stack_200000 = g_esp + 0xCu;
	stack_1C = g_esp;
	ebx = stack_1C;
	ecx = stack_200000;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (!(x87_float(stack) > 0.35))
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Computes the distance between two objects and returns 1 when a SceneHitTreeRaycast between them is
   clear, 0 when blocked. */
void ObjectPairLineOfSightClear(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t distance_out, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, filter = 0, hit = 0, ignored = 0, ignored_2 = 0, object_b_2 = 0, ray = 0, vector = 0;
	uint32_t stack = 0, saved_esi = 0, saved_distance_out = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x1Cu;
	stack_1FFFFC = object_a;
	saved_distance_out = distance_out;
	edx = stack_1FFFFC;
	if (edx == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x1Cu;
		*p_eax = eax;
		return;
	}
	object_b_2 = object_b;
	if (object_b_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x1Cu;
		*p_eax = eax;
		return;
	}
	SceneHitQuery_ignore_a(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_ignore_b(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_hit_object(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_hit_distance_BITS(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_hit_normal_BITS(ObjectPairLineQuery_VA)[0] = 0u;
	SceneHitQuery_hit_normal_BITS(ObjectPairLineQuery_VA)[1] = 0u;
	SceneHitQuery_hit_normal_BITS(ObjectPairLineQuery_VA)[2] = 0u;
	SceneHitQuery_hit_point_BITS(ObjectPairLineQuery_VA)[0] = 0u;
	SceneHitQuery_hit_point_BITS(ObjectPairLineQuery_VA)[1] = 0u;
	SceneHitQuery_hit_point_BITS(ObjectPairLineQuery_VA)[2] = 0u;
	SceneHitQuery_layers(ObjectPairLineQuery_VA) = 0x1DBF4u;
	if ((handle_b & 0x3F800u) == 0x800u)
		SceneHitQuery_layers(ObjectPairLineQuery_VA) = 0x1FBF4u;
	SceneHitQuery_ignore_a(ObjectPairLineQuery_VA) = MEM32(edx + 0x194u);
	stack = object_b_2 + 0xB8u;
	esi = edx + 0xB8u;
	SceneHitQuery_ignore_b(ObjectPairLineQuery_VA) = MEM32(object_b_2 + 0x194u);
	saved_esi = esi;
	stack_1FFFFC = g_esp + 0xCu;
	ebx = stack;
	ecx = saved_esi;
	eax = stack_1FFFFC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = MEM32(edx + 0xBCu);
	MEM32(g_esp) = MEM32(esi);
	ecx = MEM32(edx + 0xC0u);
	vector = g_esp + 0xCu;
	MEM32(g_esp + 4u) = eax;
	MEM32(g_esp + 8u) = ecx;
	VectorNormalize(ecx, vector, &ignored, &ebx, p_ebp, &f0);
	MEMF(g_esp + 0x18u) = (float)f0;
	eax = saved_distance_out;
	if (eax != 0u)
		MEMF(eax) = (float)f0;
	hit = ObjectPairLineQuery_VA;
	filter = 0u;
	ray = g_esp;
	SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = eax - eax - carry + 1u;
	g_esp = g_esp + 0x1Cu;
	*p_eax = eax;
}

/* For a walking entity, starts activity 15 and backs it away from its target (MaintainDistSteeringSet,
   the input scaled by skill), unless the target is 3 radii away or more and ahead of it. */
uint32_t AIStartMaintainDist(uint32_t eax, uint32_t entity_handle, uint32_t entity, uint32_t target_handle, uint32_t turn_speed)
{
	uint32_t a = 0, activity = 0, amount = 0, b = 0, eax_2 = 0, edi = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle_2 = 0, entity_handle_3 = 0, handle = 0, ignored = 0, ignored_3 = 0, move_steering = 0, object_handle = 0, redirect = 0, target = 0, target_handle_2 = 0, turn_speed_2 = 0, vector = 0;
	uint32_t stack_1FFFF4 = 0, saved_target_handle = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_target_handle = target_handle;
	stack_1FFFF4 = turn_speed;
	entity_2 = entity;
	if (entity_2 != 0u)
	{
		entity_handle_2 = entity_handle;
		entity = entity_2;
		eax = EntityGetAI(entity);
		entity_ai = eax;
		if (entity_ai != 0u)
		{
			amount = stack_1FFFF4;
			entity_ai_2 = entity_ai;
			f0 = AIScaleBySkill(entity_ai_2, amount);
			stack_1FFFF4 = float_to_bits((float)f0);
			eax = MEM32(EntitySpec_walks(Entity_spec(entity_2)));
			if (eax != 0u)
			{
				activity = 0xFu;
				entity_ai_2 = entity_ai;
				eax = AIStartActivity(entity_ai_2, activity);
				if (eax == 0u)
				{
					g_esp = g_esp + 0xCu;
					return eax;
				}
				edi = saved_target_handle;
				vector = g_esp;
				object_handle = edi;
				ObjectHandleGetPosition(object_handle, vector);
				b = g_esp;
				a = entity_2 + 8u;
				f0 = VectorDistance(a, b);
				if (x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))) * 3.0) > f0)
				{
					turn_speed_2 = stack_1FFFF4;
					target_handle_2 = edi;
					redirect = 0u;
					entity_handle_3 = entity_handle_2;
					move_steering = Entity_move_steering(entity_2);
					eax = MaintainDistSteeringSet(move_steering, entity_handle_3, redirect, target_handle_2, turn_speed_2);
					Entity_move_steering(entity_2) = eax;
					g_esp = g_esp + 0xCu;
					return eax;
				}
				if (edi != GameObjectLastHandle)
				{
					handle = edi;
					GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
				}
				else
					eax_2 = GameObjectLastObject;
				target = eax_2;
				entity_handle_3 = entity_handle_2;
				entity_3 = entity_2;
				eax = ObjectIsInFrontCone(entity_3, entity_handle_3, target);
				if (eax == 0u)
				{
					turn_speed_2 = stack_1FFFF4;
					target_handle_2 = edi;
					redirect = 0u;
					entity_handle_3 = entity_handle_2;
					move_steering = Entity_move_steering(entity_2);
					eax = MaintainDistSteeringSet(move_steering, entity_handle_3, redirect, target_handle_2, turn_speed_2);
					Entity_move_steering(entity_2) = eax;
					g_esp = g_esp + 0xCu;
					return eax;
				}
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Measures a pair of entities for the table: their distance and whether the line between them is clear
   (ObjectPairLineOfSightClear), kept for 300 ms. */
void ObjectPairMeasure(uint32_t ecx, uint32_t larger_index, uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t distance_out = 0, esi = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	esi = *p_eax;
	ObjectPairMeasureCount = ObjectPairMeasureCount + 1u;
	ObjectPairCache(larger_index * 0x3Au + esi) = vcGameTime + 0x12Cu;
	distance_out = g_esp;
	ObjectPairLineOfSightClear(object_a, handle_b, object_b, distance_out, p_eax, p_ebp);
	f0 = FLOAT_AT(g_esp);
	if (*p_eax == 0u)
	{
		ObjectPairCache(esi * 0x3Au + larger_index) = x87_ftol(f0) & 0x7FFFFFFFu;
		*p_eax = 0u;
		g_esp = g_esp + 4u;
		return;
	}
	ObjectPairCache(esi * 0x3Au + larger_index) = x87_ftol(f0) | 0x80000000u;
	*p_eax = 1u;
	g_esp = g_esp + 4u;
}

/* The distance between two entities from the table of pairs, measuring it again (ObjectPairMeasure) when
   there is none or it is old; 0 for one without a pair_slot. */
uint32_t ObjectPairGetDistance(uint32_t ebp, uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t expiry_out)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, esi = 0, expiry_out_2 = 0, larger_index = 0, pair_slot = 0, pair_slot_2 = 0;

	entity = object_a;
	pair_slot = Entity_pair_slot(entity);
	entity_2 = object_b;
	pair_slot_2 = Entity_pair_slot(entity_2);
	if ((int32_t)pair_slot < 0 || (int32_t)pair_slot_2 < 0)
	{
		eax = 0u;
		return eax;
	}
	expiry_out_2 = expiry_out;
	if ((int32_t)pair_slot_2 <= (int32_t)pair_slot)
	{
		if (expiry_out_2 != 0u)
			MEM32(expiry_out_2) = ObjectPairCache(pair_slot_2 * 0x3Au + pair_slot);
		esi = (pair_slot * 0x3Au + pair_slot_2) * 4u + ObjectPairCache_VA;
		if ((MEM32(esi) & 0x7FFFFFFFu) != 0u)
		{
			ebp = vcGameTime;
			if (ebp <= ObjectPairCache(pair_slot_2 * 0x3Au + pair_slot))
			{
				eax = MEM32(esi) & 0x7FFFFFFFu;
				return eax;
			}
		}
		entity_3 = entity_2;
		entity_4 = entity;
		eax = pair_slot;
		ObjectPairMeasure(pair_slot, pair_slot_2, entity_4, handle_b, entity_3, &eax, &ebp);
		eax = MEM32(esi) & 0x7FFFFFFFu;
		return eax;
	}
	if (expiry_out_2 != 0u)
		MEM32(expiry_out_2) = ObjectPairCache(pair_slot * 0x3Au + pair_slot_2);
	esi = (pair_slot_2 * 0x3Au + pair_slot) * 4u + ObjectPairCache_VA;
	if ((MEM32(esi) & 0x7FFFFFFFu) != 0u)
	{
		ebp = vcGameTime;
		if (ObjectPairCache(pair_slot * 0x3Au + pair_slot_2) < ebp)
		{
			entity_3 = entity_2;
			entity_4 = entity;
			eax = pair_slot_2;
			larger_index = pair_slot;
			ObjectPairMeasure(pair_slot, larger_index, entity_4, handle_b, entity_3, &eax, &ebp);
		}
		eax = MEM32(esi) & 0x7FFFFFFFu;
		return eax;
	}
	entity_3 = entity_2;
	entity_4 = entity;
	eax = pair_slot_2;
	larger_index = pair_slot;
	ObjectPairMeasure(pair_slot, larger_index, entity_4, handle_b, entity_3, &eax, &ebp);
	eax = MEM32(esi) & 0x7FFFFFFFu;
	return eax;
}

/* Whether two entities see each other, from the table of pairs: measured again (ObjectPairMeasure) once
   the answer is 300 ms old; also gives how long a kept answer still holds. */
void ObjectPairIsVisible(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t remaining_ms, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, handle_b_2 = 0, remaining_ms_2 = 0;

	entity = object_a;
	if (entity == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	entity_2 = object_b;
	if (entity_2 == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	edi = Entity_pair_slot(entity);
	eax = Entity_pair_slot(entity_2);
	if ((int32_t)edi < 0 || (int32_t)eax < 0)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	if ((int32_t)eax < (int32_t)edi)
	{
		edi ^= eax;
		eax ^= edi;
		edi ^= eax;
	}
	ecx = ObjectPairCache(edi * 0x3Au + eax);
	ebx = vcGameTime;
	if (ebx < ecx)
	{
		ObjectPairCacheHits = ObjectPairCacheHits + 1u;
		remaining_ms_2 = remaining_ms;
		if (remaining_ms_2 != 0u)
			MEM32(remaining_ms_2) = ecx - ebx;
		carry = (ObjectPairCache(eax * 0x3Au + edi) & 0x80000000u) > 0u;
		eax = 0u - (0u - carry);
		*p_eax = eax;
		return;
	}
	handle_b_2 = handle_b;
	entity_3 = entity_2;
	handle_b = handle_b_2;
	entity_4 = entity;
	*p_eax = eax;
	ObjectPairMeasure(handle_b_2, edi, entity_4, handle_b, entity_3, p_eax, p_ebp);
}

/* Empties count AIBehaviour records (no state or activity, number -1, no name, no states, not in use),
   then the script's states and rules. */
void AIBehavioursClear(uint32_t behaviours, uint32_t count)
{
	uint16_t esi = 0;
	uint32_t count_2 = 0, eax = 0, ebx = 0, edx = 0;
	uint32_t saved_behaviours = 0;

	saved_behaviours = behaviours;
	count_2 = count;
	ebx = 0u;
	esi = 0u;
	if ((int32_t)count_2 <= 0)
	{
		AIStatesClear();
		AIRulesClear();
		return;
	}
	eax = 0u;
	do
	{
		edx = eax * 0xB8u + saved_behaviours;
		MEM32(edx) = ebx;
		MEM32(edx + 4u) = ebx;
		MEM32(edx + 8u) = ebx;
		MEM32(edx + 0xCu) = ebx;
		MEM32(edx + 0x10u) = 0xFFFFFFFFu;
		MEM8(edx + 0x14u) = ebx;
		MEM32(edx + 0xB4u) = ebx;
		esi++;
		x86_rep_stos32(edx + 0x78u, 0u, 0xEu);
		eax = (int16_t)esi;
		MEM32(edx + 0xB0u) = ebx;
	} while ((int32_t)eax < (int32_t)count_2);
	AIStatesClear();
	AIRulesClear();
}

/* Empties the script's states and rules. */
uint32_t AIStatesAndRulesClear(void)
{
	AIStatesClear();
	return AIRulesClear();
}

/* Copies a behaviour record, all but its in_use mark: how an AI gets its own copy of one of the script's
   behaviours. */
void AIBehaviourCopy(uint32_t destination, uint32_t source)
{
	uint8_t edx = 0;
	uint32_t ai_behaviour = 0, ai_behaviour_2 = 0, ecx = 0, edi = 0, edx_2 = 0;
	uint32_t t1 = 0;

	ai_behaviour = destination;
	if (ai_behaviour != 0u)
	{
		ai_behaviour_2 = source;
		if (ai_behaviour_2 == 0u)
			return;
		AIBehaviour_state(ai_behaviour) = AIBehaviour_state(ai_behaviour_2);
		AIBehaviour_next_state(ai_behaviour) = AIBehaviour_next_state(ai_behaviour_2);
		AIBehaviour_activity(ai_behaviour) = AIBehaviour_activity(ai_behaviour_2);
		AIBehaviour_current(ai_behaviour) = AIBehaviour_current(ai_behaviour_2);
		AIBehaviour_number(ai_behaviour) = AIBehaviour_number(ai_behaviour_2);
		AIBehaviour_previous_state(ai_behaviour) = AIBehaviour_previous_state(ai_behaviour_2);
		ecx = ai_behaviour_2 + 0x14u;
		edi = ai_behaviour - ecx + 0x14u;
		do
		{
			edx = MEM8(ecx);
			MEM8(edi + ecx) = edx;
			ecx++;
		} while (edx != 0u);
		ecx = ai_behaviour + 0x78u;
		edx_2 = ai_behaviour_2 - ai_behaviour;
		edi = 0xEu;
		do
		{
			MEM32(ecx) = MEM32(edx_2 + ecx);
			ecx += 4u;
			t1 = edi;
			edi = t1 - 1u;
		} while (t1 != 1u);
		AIBehaviour_current(ai_behaviour) = AIBehaviour_current(ai_behaviour_2);
	}
}

/* The AI's own behaviour record in AIBehaviourInstances, or 0 when it has none. */
uint32_t AIGetBehaviourInstance(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_behaviour_instance(entity_ai);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* Notes in the AI's behaviour what it is now doing (activity); AIStartActivity calls it. */
void AISetActivity(uint32_t ai, uint32_t activity)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_behaviour_instance(entity_ai);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				if (eax != 0u)
					MEM32(eax + 0xCu) = activity;
			}
		}
	}
}

/* Releases the AIData resource and forgets it. */
uint32_t AIDataRelease(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = AIData;
	if (eax != 0u)
	{
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x0002F69Fu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		AIData = 0u;
	}
	return eax;
}

/* Empties the script's behaviours and the AIs' copies, then loads the AIData resource
   (gcAIData/aidata.spt). */
uint32_t AIDataCreate(void)
{
	uint32_t behaviours = 0, count = 0, eax = 0, name = 0, type = 0;

	count = 0x64u;
	behaviours = AIBehaviours_VA;
	AIBehavioursClear(behaviours, count);
	count = 0x26u;
	behaviours = AIBehaviourInstances_VA;
	AIBehavioursClear(behaviours, count);
	name = AIDataText_VA;
	type = 0x22u;
	eax = x86_call(vcObjectGet_entry, 0x0002F6D4u, 2, type, name);
	AIData = eax;
	return eax;
}

/* The third part of aidata.spt: clears the 100 AIBehaviours and reads each behaviour between 0x193 and
   0x194: 0x195 the state it starts in, 0x196 its activity (the file writes 0x195 in its place), 0x197
   its name, and for each of its states 0x199 the state's number (1 to 13) and 0x198 the state's name,
   found with AIStateFindByName and stored in states[number]. A behaviour counts once it had a state. */
void gcAIDataReadBehaviours(uint32_t file)
{
	uint32_t bytes = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, name = 0, state = 0, to = 0;
	uint32_t saved_file = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x40u;
	saved_file = file;
	ebx = 0u;
	MEM16(g_esp + 0xCu) = 0u;
	x86_rep_stos32(g_esp + 0xEu, 0u, 0xCu);
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp) = 0u;
	esi = AIBehaviour_activity_VA(AIBehaviours_VA);
	ebp = 0x64u;
	do
	{
		MEM32(esi - 0xCu) = ebx;
		MEM32(esi - 8u) = ebx;
		MEM32(esi) = ebx;
		MEM32(esi + 4u) = 0xFFFFFFFFu;
		MEM8(esi + 8u) = ebx;
		MEM32(esi - 4u) = ebx;
		MEM32(esi + 0xA8u) = ebx;
		x86_rep_stos32(esi + 0x6Cu, 0u, 0xEu);
		eax = MEM32(esi + 0xA4u);
		if (eax != ebx)
		{
			state = eax;
			AIStateClear(state);
		}
		MEM32(esi + 0xA4u) = ebx;
		t1 = ebp;
		ebp = t1 - 1u;
		esi += 0xB8u;
	} while (t1 != 1u);
	esi = saved_file;
	AIBehaviourCount = ebx;
	if (esi == ebx)
	{
		g_esp = g_esp + 0x40u;
		return;
	}
	to = g_esp;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0002F777u, 2, file, to);
	ignored = g_edx;
	if (MEM32(g_esp) != 0x191u)
	{
		do
		{
			to = g_esp;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x0002F790u, 2, file, to);
			ignored = g_edx;
			eax = MEM32(g_esp);
			if (eax == 0x192u)
			{
				g_esp = g_esp + 0x40u;
				return;
			}
		} while (eax != 0x191u);
	}
	for (;;)
	{
		to = g_esp;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x0002F7BBu, 2, file, to);
		ignored = g_edx;
		eax = MEM32(g_esp);
		if (eax == 0x193u)
		{
			MEM32(g_esp + 8u) = ebx;
			MEM32(g_esp + 4u) = 0xFFFFFFFFu;
			continue;
		}
		if (eax == 0x195u)
		{
			to = AIBehaviours((uint32_t)AIBehaviourCount);
			file = esi;
			x86_call(vcFileReadU32_entry, 0x0002F7F5u, 2, file, to);
			ignored = g_edx;
			eax = MEM32(g_esp);
		}
		if (eax == 0x196u)
		{
			to = AIBehaviour_activity_VA(AIBehaviours((uint32_t)AIBehaviourCount));
			file = esi;
			x86_call(vcFileReadU32_entry, 0x0002F81Cu, 2, file, to);
			ignored = g_edx;
			eax = MEM32(g_esp);
		}
		if (eax == 0x197u)
		{
			bytes = 0x64u;
			to = AIBehaviour_name_VA(AIBehaviours((uint32_t)AIBehaviourCount));
			file = esi;
			x86_call(vcFileReadBytes_entry, 0x0002F845u, 3, file, to, bytes);
			eax = MEM32(g_esp);
		}
		if (eax == 0x199u)
		{
			to = g_esp + 4u;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x0002F85Eu, 2, file, to);
			ignored = g_edx;
			eax = MEM32(g_esp);
		}
		if (eax == 0x198u)
		{
			bytes = 0x32u;
			to = g_esp + 0xCu;
			file = esi;
			x86_call(vcFileReadBytes_entry, 0x0002F879u, 3, file, to, bytes);
			name = g_esp + 0xCu;
			eax = AIStateFindByName(name);
			if ((int32_t)ebx <= (int32_t)eax)
			{
				ecx = MEM32(g_esp + 4u);
				if ((int32_t)ebx <= (int32_t)ecx)
				{
					MEM32((AIBehaviourCount * 0x2Eu + ecx) * 4u + AIBehaviour_states_VA(AIBehaviours_VA)) = AIStates(eax);
					MEM32(g_esp + 8u) = 1u;
				}
			}
			eax = MEM32(g_esp);
		}
		if (eax == 0x194u)
		{
			if (MEM32(g_esp + 8u) == ebx)
				continue;
			eax = AIBehaviourCount;
			AIBehaviour_number(AIBehaviours(eax)) = eax;
			AIBehaviourCount = eax + 1u;
			continue;
		}
		if (eax == 0x192u)
			break;
	}
	g_esp = g_esp + 0x40u;
}

/* Makes the state asked for the instance's state: when next_state is 0 to 13, current becomes
   states[next_state] if the behaviour has one, previous_state the state it was in, and next_state 0. */
uint32_t AIBehaviourEnterNextState(uint32_t behaviour)
{
	uint32_t ai_behaviour = 0, edx = 0, next_state = 0;

	ai_behaviour = behaviour;
	if (ai_behaviour != 0u)
	{
		next_state = AIBehaviour_next_state(ai_behaviour);
		if ((int32_t)next_state >= 0 && (int32_t)next_state < 0xE)
		{
			edx = MEM32(ai_behaviour + next_state * 4u + 0x78u);
			if (edx != 0u)
				AIBehaviour_current(ai_behaviour) = edx;
			AIBehaviour_previous_state(ai_behaviour) = AIBehaviour_state(ai_behaviour);
			AIBehaviour_state(ai_behaviour) = next_state;
			AIBehaviour_next_state(ai_behaviour) = 0;
		}
	}
	return ai_behaviour;
}

/* The AI's instance's previous_state, 0 without one: what AIActionGoPreviousState asks for. */
uint32_t AIGetPreviousState(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_behaviour_instance(entity_ai);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				if (eax != 0u)
				{
					eax = MEM32(eax + 8u);
					return eax;
				}
			}
		}
	}
	eax = 0u;
	return eax;
}

/* Takes a free record of AIBehaviourInstances for the AI, empty and in use, and notes it in
   behaviour_instance. */
void AIBehaviourInstanceAllocate(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity_ai = 0;

	edx = 0u;
	eax = AIBehaviour_in_use_VA(AIBehaviourInstances_VA);
	do
	{
		if (MEM32(eax) == 0u)
		{
			entity_ai = ai;
			if (entity_ai == 0u || (int32_t)edx < 0 || (int32_t)edx >= 0x26)
				return;
			EntityAI_behaviour_instance(entity_ai) = edx;
			edx = edx * 0xB8u;
			x86_rep_stos32(edx + AIBehaviourInstances_VA, 0u, 0x2Eu);
			ecx = AIBehaviourInstanceCount;
			MEM32(edx + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) = 1u;
			AIBehaviourInstanceCount = ecx + 1u;
			return;
		}
		edx++;
		eax += 0xB8u;
	} while ((int32_t)eax < 0x2AA3C4);
	edx = 0xFFFFFFFFu;
	entity_ai = ai;
	if (entity_ai == 0u || (int32_t)edx < 0 || (int32_t)edx >= 0x26)
		return;
	EntityAI_behaviour_instance(entity_ai) = edx;
	edx = edx * 0xB8u;
	x86_rep_stos32(edx + AIBehaviourInstances_VA, 0u, 0x2Eu);
	ecx = AIBehaviourInstanceCount;
	MEM32(edx + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) = 1u;
	AIBehaviourInstanceCount = ecx + 1u;
}

/* Gives the AI's behaviour record back and leaves it without one. */
void AIBehaviourInstanceRelease(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return;
	eax = EntityAI_behaviour_instance(entity_ai);
	if (eax == 0xFFFFFFFFu || (int32_t)eax > 0x26)
		return;
	eax = eax * 0xB8u;
	if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
		return;
	eax += 0x2A87C0u;
	if (eax == 0u)
		return;
	if (MEM32(eax + 0xB4u) != 0u)
		AIBehaviourInstanceCount = AIBehaviourInstanceCount - 1u;
	MEM32(eax + 0xB4u) = 0u;
	EntityAI_behaviour_instance(entity_ai) = -1;
}

/* Asks the AI for the state next_state: puts it in its behaviour's next_state and marks state_flags
   0x200000 for change_state to answer; nothing while state_flags 0x80 forbids it. The Go actions' and
   the event reactions' way into a state. */
uint32_t AIRequestState(uint32_t eax, uint32_t ai, uint32_t next_state)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_behaviour_instance(entity_ai);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				if (eax != 0u && (int8_t)MEM8(EntityAI_state_flags_VA(entity_ai)) >= 0)
				{
					MEM32(eax + 4u) = next_state;
					EntityAI_state_flags(entity_ai) |= 0x200000u;
				}
			}
		}
	}
	return eax;
}

/* The kind of state the AI is in: 0 for none; 2 for Alert, Attack, Pursue and Search, the ones with
   something noticed; 3 for states 4, 5, 6 and 12; 1 for the rest (Idle, Return, Pause). GoAlert runs
   from 1 alone, and the event reactions ask for Alert unless it is 2. */
uint32_t AIGetStateCategory(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;
	uint32_t jump_target = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_behaviour_instance(entity_ai);
	if (eax == 0xFFFFFFFFu || (int32_t)eax > 0x26)
	{
		eax = 0u;
		return eax;
	}
	eax = eax * 0xB8u;
	if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax += 0x2A87C0u;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(eax);
	if (eax > 0xDu)
	{
		eax = 1u;
		return eax;
	}
	jump_target = MEM32(MEM8(eax + 0x2FB10u) * 4u + 0x2FAFCu);
	switch (jump_target)
	{
	case 0x02FAE7u:
		eax = 0u;
		return eax;
	case 0x02FAEAu:
		eax = 2u;
		return eax;
	case 0x02FAF0u:
		eax = 3u;
		return eax;
	case 0x02FAF6u:
		eax = 1u;
		return eax;
	}
	unreachable();
}

/* The number of the state the AI's behaviour is in (1 Idle, 2 Alert, 3 Attack, 7 Return, 8 Pursue, 9
   Search, 13 Pause), or 0 without a behaviour. */
uint32_t AIGetState(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_behaviour_instance(entity_ai);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				if (eax != 0u)
				{
					eax = MEM32(eax);
					return eax;
				}
			}
		}
	}
	eax = 0u;
	return eax;
}

/* The AI's instance's activity, 0 without one. */
uint32_t AIGetActivity(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_behaviour_instance(entity_ai);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				if (eax != 0u)
				{
					eax = MEM32(eax + 0xCu);
					return eax;
				}
			}
		}
	}
	eax = 0u;
	return eax;
}

/* Whether the AI may drop what it is doing for activity: yes with no behaviour or nothing in hand, and
   otherwise by a fixed table of the two. An AI held to its path leaves the path activity only for itself
   or a look around. */
uint32_t AICanStartActivity(uint32_t ai, uint32_t activity)
{
	uint32_t zero = 0;
	uint32_t activity_2 = 0, eax = 0, entity_ai = 0, esi = 0, path = 0, path_node_handle = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_behaviour_instance(entity_ai);
	if (eax == 0xFFFFFFFFu || (int32_t)eax > 0x26)
	{
		eax = 1u;
		return eax;
	}
	eax = eax * 0xB8u;
	if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
	{
		eax = 1u;
		return eax;
	}
	eax += 0x2A87C0u;
	if (eax == 0u)
	{
		eax = 1u;
		return eax;
	}
	esi = MEM32(eax + 0xCu);
	if (esi == 0u)
	{
		eax = 1u;
		return eax;
	}
	path = EntityAI_path(entity_ai);
	activity_2 = activity;
	if (path != 0u)
	{
		path_node_handle = path;
		eax = NodeGetOwnPart(path_node_handle);
		if (eax != 0u && ((MEM8(eax + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u) && activity_2 != 6u && activity_2 != 0xDu && esi == 6u)
		{
			eax = 0u;
			return eax;
		}
	}
	if (activity_2 > 0x10u)
	{
		eax = 0u;
		return eax;
	}
	switch (activity_2)
	{
	case 1:
	case 6:
	case 7:
		if (esi == 5u)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 2u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 2:
		if (esi == 5u)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 0xCu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 5:
		if (esi == 6u)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 7u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 9:
		if (esi == 2u)
		{
			eax = 0u;
			return eax;
		}
		if (esi == activity_2 || esi == 2u || esi == 0xCu || esi == 0xEu)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 6u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 10:
		if (esi == activity_2 || esi == 2u || esi == 0xCu || esi == 0xEu)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 6u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 11:
		if (esi == 8u || esi == 0xBu)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 0xEu)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 12:
		if (esi == 5u)
		{
			eax = 0u;
			return eax;
		}
		if (esi != 6u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 13:
		zero = esi - 6u == 0u;
		if (zero)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 8:
		eax = 0u;
		return eax;
	case 16:
		zero = esi - 0xDu == 0u;
		if (zero)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 15:
		if (esi == 0xFu || esi == 0xDu || esi == 1u)
		{
			eax = 1u;
			return eax;
		}
		eax = 0u;
		return eax;
	case 0:
	case 3:
	case 4:
	case 14:
		eax = 1u;
		return eax;
	}
	unreachable();
}

/* Makes activity what the AI is doing, when AICanStartActivity allows it, and says whether it did. */
uint32_t AIStartActivity(uint32_t ai, uint32_t activity)
{
	uint32_t activity_2 = 0, eax = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	activity_2 = activity;
	activity = activity_2;
	entity_ai_2 = entity_ai;
	eax = AICanStartActivity(entity_ai_2, activity);
	if (eax != 0u)
	{
		activity = activity_2;
		entity_ai_2 = entity_ai;
		AISetActivity(entity_ai_2, activity);
		eax = 1u;
		return eax;
	}
	return eax;
}

/* Empties a state: no rules, rule_count 0. */
void AIStateClear(uint32_t state)
{
	uint32_t ai_state = 0;

	ai_state = state;
	if (ai_state != 0u)
	{
		x86_rep_stos32(ai_state + 4u, 0u, 0x1Eu);
		AIState_rule_cursor(ai_state) = 0;
		AIState_rule_count(ai_state) = 0;
	}
}

/* The first part of gcAIData/aidata.spt: clears AIRules and reads each rule into the next one (its
   action with AIActionFunctions' entry, three words, name, period and number), 200 at most. Each of the
   rule's conditions (the value asked for as over 0, its parameter, its number with AIConditionFunctions'
   entry) is added to AIConditions and to the rule. */
void gcAIDataReadRules(uint32_t file)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t bytes = 0, condition = 0, condition_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, rule = 0, to = 0;
	uint32_t saved_file = 0;
	uint32_t jump_target = 0;

	g_esp = g_esp - 0x18u;
	saved_file = file;
	edi = 0u;
	ebx = 0u;
	AIRulesClear();
	esi = saved_file;
	if (esi != 0u)
	{
		to = g_esp;
		file = esi;
		x86_call(vcFileReadU32_entry, 0x0002FE56u, 2, file, to);
		ignored = g_edx;
		eax = MEM32(g_esp);
		if (eax != 0xFDE8u)
		{
			do
			{
				if (eax == 0xFFFFFFFFu)
					break;
				eax -= 0xC8u;
				if (eax > 0xDu)
					break;
				jump_target = MEM32(MEM8(eax + 0x30064u) * 4u + 0x30050u);
				switch (jump_target)
				{
				case 0x02FE95u:
					to = AIRules((uint32_t)AIRuleCount);
					file = esi;
					edi = 0u;
					x86_call(vcFileReadU32_entry, 0x0002FEB0u, 2, file, to);
					ignored = g_edx;
					eax = AIRuleCount * 0xB0u;
					ecx = MEM32(eax + AIRules_VA);
					if ((int32_t)ecx >= 0 && (int32_t)ecx < 0x30)
					{
						MEM32(eax + AIRule_action_function_VA(AIRules_VA)) = AIActionFunctions(ecx);
						edi = 1u;
					}
					to = eax + AIRule_has_conditions_VA(AIRules_VA);
					file = esi;
					x86_call(vcFileReadU32_entry, 0x0002FEECu, 2, file, to);
					ignored = g_edx;
					to = AIRule_unscheduled_VA(AIRules((uint32_t)AIRuleCount));
					file = esi;
					x86_call(vcFileReadU32_entry, 0x0002FF03u, 2, file, to);
					ignored = g_edx;
					to = AIRule_parameter_VA(AIRules((uint32_t)AIRuleCount));
					file = esi;
					x86_call(vcFileReadU32_entry, 0x0002FF1Cu, 2, file, to);
					ignored = g_edx;
					bytes = 0x32u;
					to = AIRule_name_VA(AIRules((uint32_t)AIRuleCount));
					file = esi;
					x86_call(vcFileReadBytes_entry, 0x0002FF37u, 3, file, to, bytes);
					to = AIRule_period_VA(AIRules((uint32_t)AIRuleCount));
					file = esi;
					x86_call(vcFileReadU32_entry, 0x0002FF4Eu, 2, file, to);
					ignored = g_edx;
					break;
				case 0x02FF56u:
					if (edi != 0u)
					{
						eax = AIRuleCount;
						AIRule_number(AIRules(eax)) = eax;
						eax++;
						AIRuleCount = eax;
						if ((int32_t)eax >= 0xC8)
						{
							g_esp = g_esp + 0x18u;
							return;
						}
					}
					break;
				case 0x02FF87u:
					condition_2 = g_esp + 4u;
					AIConditionClear(condition_2);
					to = g_esp + 4u;
					file = esi;
					ebx = 0u;
					x86_call(vcFileReadU32_entry, 0x0002FF9Eu, 2, file, to);
					ignored = g_edx;
					to = g_esp + 8u;
					file = esi;
					x86_call(vcFileReadU32_entry, 0x0002FFA9u, 2, file, to);
					ignored = g_edx;
					eax = MEM32(g_esp + 8u);
					overflow = 0u;
					zero = eax == 0u;
					negative = eax >> 31;
					to = g_esp + 0xCu;
					file = esi;
					MEM32(g_esp + 8u) = ((negative ^ overflow) | zero) == 0u;
					x86_call(vcFileReadU32_entry, 0x0002FFC3u, 2, file, to);
					ignored = g_edx;
					to = g_esp + 0x14u;
					file = esi;
					x86_call(vcFileReadU32_entry, 0x0002FFCEu, 2, file, to);
					ignored = g_edx;
					eax = MEM32(g_esp + 0x14u);
					if ((int32_t)eax >= 0 && (int32_t)eax < 0x25)
					{
						MEM32(g_esp + 0x10u) = AIConditionFunctions(eax);
						ebx = 1u;
					}
					break;
				case 0x02FFF0u:
					if (ebx != 0u)
					{
						condition_2 = g_esp + 4u;
						eax = AIConditionsAdd(condition_2);
						if (eax != 0xFFFFFFFFu)
						{
							condition = eax * 5u * 4u + AIConditions_VA;
							rule = AIRules((uint32_t)AIRuleCount);
							AIRuleAddCondition(rule, condition);
						}
					}
					break;
				case 0x030047u:
					g_esp = g_esp + 0x18u;
					return;
				}
				to = g_esp;
				file = esi;
				x86_call(vcFileReadU32_entry, 0x00030035u, 2, file, to);
				ignored = g_edx;
				eax = MEM32(g_esp);
			} while (eax != 0xFDE8u);
		}
	}
	g_esp = g_esp + 0x18u;
}

/* The second part of aidata.spt: clears the 30 AIStates and reads each state between 0x12E and 0x12F:
   0x132 its number, 0x131 its name, and for each 0x130 a rule's name in 100 bytes, found with
   AIRuleFindByName and added with AIStateAddRule. A state counts once it had a name. */
void gcAIDataReadStates(uint32_t file)
{
	uint32_t bytes = 0, eax = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, name = 0, rule = 0, state = 0, to = 0;
	uint32_t saved_file = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x68u;
	saved_file = file;
	MEM16(g_esp + 4u) = 0u;
	edi = g_esp + 6u;
	x86_rep_stos32(edi, 0u, 0x18u);
	MEM16(edi + 0x60u) = 0u;
	MEM32(g_esp) = 0u;
	edx = AIState_rules_VA(AIStates_VA);
	esi = 0x1Eu;
	ebx = 0u;
	do
	{
		if (edx - 4u != 0u)
		{
			MEM32(edx - 4u) = 0xFFFFFFFFu;
			MEM8(edx + 0x80u) = 0u;
			x86_rep_stos32(edx, 0u, 0x1Eu);
			MEM32(edx + 0x78u) = 0u;
			MEM32(edx + 0x7Cu) = 0u;
		}
		t1 = esi;
		esi = t1 - 1u;
		edx += 0xB8u;
	} while (t1 != 1u);
	esi = saved_file;
	AIStateCount = 0u;
	if (esi != 0u)
	{
		do
		{
			to = g_esp;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x00030100u, 2, file, to);
			ignored = g_edx;
			eax = MEM32(g_esp);
			if (eax == 0x12Du)
			{
				g_esp = g_esp + 0x68u;
				return;
			}
		} while (eax != 0x12Cu);
		for (;;)
		{
			to = g_esp;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x0003012Bu, 2, file, to);
			ignored = g_edx;
			eax = MEM32(g_esp);
			if (eax == 0x12Du)
				break;
			if (eax == 0x12Eu)
			{
				ebx = 0u;
				continue;
			}
			if (eax == 0x132u)
			{
				to = AIStates((uint32_t)AIStateCount);
				file = esi;
				x86_call(vcFileReadU32_entry, 0x00030166u, 2, file, to);
				ignored = g_edx;
				eax = MEM32(g_esp);
			}
			if (eax == 0x131u)
			{
				bytes = 0x32u;
				to = AIState_name_VA(AIStates((uint32_t)AIStateCount));
				file = esi;
				x86_call(vcFileReadBytes_entry, 0x0003018Fu, 3, file, to, bytes);
				eax = MEM32(g_esp);
				ebx = 1u;
			}
			if (eax == 0x130u)
			{
				bytes = 0x64u;
				to = g_esp + 4u;
				file = esi;
				x86_call(vcFileReadBytes_entry, 0x000301AFu, 3, file, to, bytes);
				name = g_esp + 4u;
				eax = AIRuleFindByName(name);
				if ((int32_t)eax >= 0)
				{
					rule = AIRules(eax);
					state = AIStates((uint32_t)AIStateCount);
					AIStateAddRule(state, rule);
				}
				eax = MEM32(g_esp);
			}
			if (eax == 0x12Fu)
			{
				if (ebx == 0u)
					continue;
				AIStateCount = AIStateCount + 1u;
				continue;
			}
			if (eax == 0x12Du)
				break;
		}
	}
	g_esp = g_esp + 0x68u;
}

/* The number in AIStates of the state called name, case aside, or -1. */
uint32_t AIStateFindByName(uint32_t name)
{
	uint16_t esi = 0;
	uint32_t eax = 0, first = 0, name_2 = 0, second = 0;

	esi = 0u;
	if (AIStateCount <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	name_2 = name;
	eax = 0u;
	for (;;)
	{
		second = name_2;
		first = AIState_name_VA(AIStates(eax));
		eax = x86_call(crt_stricmp, 0x00030245u, 2, first, second);
		if (eax == 0u)
			break;
		esi++;
		eax = (int16_t)esi;
		if (AIStateCount <= (int32_t)eax)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = (int16_t)esi;
	return eax;
}

/* Empties the 30 AIStates: number -1, no name, no rules. */
void AIStatesClear(void)
{
	uint32_t ebx = 0, edx = 0, esi = 0;
	uint32_t t1 = 0;

	edx = AIState_rules_VA(AIStates_VA);
	esi = 0x1Eu;
	ebx = 0u;
	do
	{
		if (edx - 4u != 0u)
		{
			MEM32(edx - 4u) = 0xFFFFFFFFu;
			MEM8(edx + 0x80u) = ebx;
			x86_rep_stos32(edx, 0u, 0x1Eu);
			MEM32(edx + 0x78u) = ebx;
			MEM32(edx + 0x7Cu) = ebx;
		}
		t1 = esi;
		esi = t1 - 1u;
		edx += 0xB8u;
	} while (t1 != 1u);
}

/* Empties the 30 AIStates as the game closes, a second copy of AIStatesClear. */
uint32_t AIStatesShutdown(void)
{
	uint32_t eax = 0, ebx = 0, edx = 0;

	edx = AIState_rules_VA(AIStates_VA);
	ebx = 0u;
	do
	{
		eax = edx - 4u;
		if (eax != 0u)
		{
			eax = 0u;
			MEM32(edx - 4u) = 0xFFFFFFFFu;
			MEM8(edx + 0x80u) = ebx;
			x86_rep_stos32(edx, 0u, 0x1Eu);
			MEM32(edx + 0x78u) = ebx;
			MEM32(edx + 0x7Cu) = ebx;
		}
		edx += 0xB8u;
	} while ((int32_t)edx < 0x2A87B4);
	return eax;
}

/* Returns the result of AIDataCreate. */
uint32_t AIDataCreateInstance(void)
{
	return AIDataCreate();
}

/* Marks the 38 EntityAIs free and the pool empty. */
uint32_t EntityAIPoolReset(uint32_t pool)
{
	uint32_t ai_pool = 0, eax = 0, ecx = 0;
	uint32_t t1 = 0;

	ai_pool = pool;
	eax = ai_pool + 0x4Cu;
	ecx = 0x26u;
	do
	{
		MEM32(eax) = 0xFFFFFFFFu;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 0x300u;
	} while (t1 != 1u);
	eax = 0u;
	MEM32(ai_pool + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(ai_pool) = 0;
	AIPool_live_count(ai_pool) = 0;
	return eax;
}

/* Starts the AI's timer and second_timer over; the Go actions call it as they ask for a state. */
uint32_t AIRestartTimers(uint32_t ai)
{
	uint32_t ecx = 0, entity_ai = 0;

	entity_ai = ai;
	ecx = 0u;
	if (entity_ai != 0u)
	{
		EntityAI_timer(entity_ai) = ecx;
		EntityAI_second_timer(entity_ai) = ecx;
		EntityAI_state_flags(entity_ai) &= ~2u;
		EntityAI_timers_start(entity_ai) = vcGameTime;
	}
	return entity_ai;
}

/* The record of number index in the pool (0 to 37), in use or not, or 0 past them. */
void EntityAIPoolGet(uint32_t pool, uint32_t ai_number, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0;

	eax = ai_number;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0x26)
	{
		*p_ecx = pool;
		if (*p_ecx != 0u)
		{
			eax = ((eax * 3u) << 8) + *p_ecx;
			*p_eax = eax;
			return;
		}
	}
	eax = 0u;
	*p_eax = eax;
}

/* The next EntityAI in use after the pool's cursor, which moves to it, or 0. */
uint32_t EntityAIPoolFindNextActive(uint32_t pool)
{
	uint32_t ai_pool = 0, eax = 0, ecx = 0;

	ai_pool = pool;
	if (ai_pool == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = AIPool_current(ai_pool);
	if ((int32_t)eax < 0 && (int32_t)(eax + 1u) >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	eax++;
	if ((int32_t)eax >= 0x26)
	{
		AIPool_current(ai_pool) = 0x26;
		eax = 0u;
		return eax;
	}
	ecx = ((eax * 3u) << 8) + ai_pool + 0x4Cu;
	while (MEM32(ecx) != eax)
	{
		eax++;
		ecx += 0x300u;
		if ((int32_t)eax >= 0x26)
		{
			AIPool_current(ai_pool) = 0x26;
			eax = 0u;
			return eax;
		}
	}
	AIPool_current(ai_pool) = eax;
	eax = ((eax * 3u) << 8) + ai_pool;
	return eax;
}

/* Frees the EntityAI under the pool's cursor: gives back its behaviour record, group, figure slot and
   path, and asks for the target list to be rebuilt. */
void EntityAIPoolReleaseCurrent(uint32_t pool)
{
	uint32_t ai = 0, ai_data = 0, ai_pool = 0, arg0 = 0, attach_flags = 0, current = 0, direction = 0, eax = 0, esi = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0, target_node = 0;
	uint32_t t1 = 0;

	ai_pool = pool;
	if (ai_pool == 0u)
		return;
	current = AIPool_current(ai_pool);
	if ((int32_t)current >= 0 || (int32_t)current < 0x26)
	{
		t1 = ((current * 3u) << 8) + ai_pool;
		esi = t1;
		if (t1 == 0u)
			return;
		if ((int32_t)MEM32(esi + 0x284u) >= 0)
		{
			ai = esi;
			AIBehaviourInstanceRelease(ai);
		}
		if (MEM32(esi + 0x2A4u) != 0u)
		{
			eax = AIGroupDestroyCallback;
			if (eax != 0u)
			{
				arg0 = esi;
				x86_icall(eax, 0x0009B642u, 0x0009B644u, 1, arg0);
			}
		}
		old_slot = MEM32(esi + 0x2C4u);
		old_kind = MEM32(esi + 0x2C8u);
		new_slot = 0u;
		new_kind = 0xFFFFFFFFu;
		ai = esi;
		EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
		if ((uint32_t)AIPoolReleasingAll == 0u)
		{
			attach_flags = 0u;
			direction = 1u;
			target_node = 0u;
			ai_data = esi;
			AIAssignPath(ai_data, target_node, direction, attach_flags);
		}
		MEM32(esi + 0x4Cu) = 0xFFFFFFFFu;
		AIPool_live_count(ai_pool)--;
		TargetListRequestRebuild();
		return;
	}
}

/* Frees the EntityAI of number slot; says whether the number was one. */
uint32_t EntityAIPoolReleaseByIndex(uint32_t pool, uint32_t slot)
{
	uint32_t ai_pool = 0, ai_pool_2 = 0, eax = 0, slot_2 = 0;

	ai_pool = pool;
	if (ai_pool != 0u)
	{
		slot_2 = slot;
		if ((int32_t)slot_2 >= 0 && (int32_t)slot_2 < 0x26 && ((slot_2 * 3u) << 8) + ai_pool != 0u)
		{
			ai_pool_2 = ai_pool;
			AIPool_current(ai_pool) = slot_2;
			EntityAIPoolReleaseCurrent(ai_pool_2);
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Empties one row of a fire step table. */
void AIFireStepsRowClear(uint32_t callback)
{
	uint32_t ai_fire_step_row = 0;

	ai_fire_step_row = callback;
	if (ai_fire_step_row != 0u)
	{
		AIFireStepRow_count(ai_fire_step_row) = 0;
		x86_rep_stos32(ai_fire_step_row, 0u, 0xAu);
	}
}

/* Runs an AI's next fire step from table, the row being its weapon_choice and the place in it
   weapon_step, and says whether a step ran. With no row chosen, or the row used up, it asks
   choose_weapon again. */
uint32_t AIFireStepsRunNext(uint32_t table, uint32_t count, uint32_t object)
{
	uint32_t ai_fire_step_row = 0, choose_weapon = 0, count_2 = 0, eax = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0, weapon_choice = 0, weapon_step = 0;
	uint32_t saved_table = 0;

	saved_table = table;
	entity_ai = object;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	count_2 = count;
	if (count_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	weapon_choice = EntityAI_weapon_choice(entity_ai);
	if ((int32_t)weapon_choice < 0 || (int32_t)count_2 <= (int32_t)weapon_choice)
	{
		choose_weapon = EntityAI_choose_weapon(entity_ai);
		if (choose_weapon == 0u)
		{
			eax = 0u;
			return eax;
		}
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		x86_icall(choose_weapon, 0x0009B7CBu, 0x0009B7CDu, 2, entity_ai_2, entity_3);
	}
	weapon_choice = EntityAI_weapon_choice(entity_ai);
	if ((int32_t)weapon_choice < 0)
	{
		eax = 0u;
		return eax;
	}
	weapon_step = EntityAI_weapon_step(entity_ai);
	if ((int32_t)weapon_step < 0)
	{
		eax = 0u;
		return eax;
	}
	ai_fire_step_row = saved_table;
	if ((int32_t)MEM32(weapon_choice * 0x2Cu + ai_fire_step_row + 0x28u) <= (int32_t)weapon_step)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(ai_fire_step_row + (weapon_choice * 0xBu + weapon_step) * 4u);
	if (eax != 0u)
	{
		entity_ai_2 = entity_ai;
		EntityAI_weapon_step(entity_ai) = weapon_step + 1u;
		x86_icall(eax, 0x0009B807u, 0x0009B809u, 1, entity_ai_2);
	}
	if (MEM32(ai_fire_step_row + (EntityAI_weapon_choice(entity_ai) * 0xBu + EntityAI_weapon_step(entity_ai)) * 4u) == 0u)
	{
		choose_weapon = EntityAI_choose_weapon(entity_ai);
		if (choose_weapon != 0u)
		{
			entity_3 = entity_2;
			entity_ai_2 = entity_ai;
			x86_icall(choose_weapon, 0x0009B82Fu, 0x0009B831u, 2, entity_ai_2, entity_3);
		}
	}
	eax = 1u;
	return eax;
}

/* Sets or clears the bits of the flags word at flags according to mask mask and boolean set, returning
   flags. */
uint32_t FlagsSetMask(uint32_t flags, uint32_t mask, uint32_t set)
{
	uint32_t entity_ai = 0;

	entity_ai = flags;
	if (entity_ai == 0u)
		return entity_ai;
	if (set != 0u)
	{
		EntityAI_flags(entity_ai) |= mask;
		return entity_ai;
	}
	EntityAI_flags(entity_ai) &= ~mask;
	return entity_ai;
}

/* Sets the AI's skill_tier from its skill: 0 for skill 0, 1 for 1 and 2, then 2, 3 and 4 for skills 3, 4
   and 5; a skill over 5 leaves it as it was. */
void EntityAISetSkillTier(uint32_t ai)
{
	uint32_t entity_ai = 0, skill = 0;

	entity_ai = ai;
	skill = EntityAI_skill(entity_ai);
	if (skill > 5u)
		return;
	switch (skill)
	{
	case 0:
		EntityAI_skill_tier(entity_ai) = 0;
		return;
	case 1:
	case 2:
		EntityAI_skill_tier(entity_ai) = 1;
		return;
	case 3:
		EntityAI_skill_tier(entity_ai) = 2;
		return;
	case 4:
		EntityAI_skill_tier(entity_ai) = 3;
		return;
	case 5:
		EntityAI_skill_tier(entity_ai) = 4;
		return;
	}
}

/* Copies an AI's settings and state over another, route included, then redoes skill_tier and
   aim_scatter. */
void EntityAICopy(uint32_t destination, uint32_t source)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, route = 0, source_route = 0;

	entity_ai = source;
	if (entity_ai != 0u)
	{
		entity_ai_2 = destination;
		if (entity_ai_2 != 0u)
		{
			EntityAI_move_destination_BITS(entity_ai_2)[0] = EntityAI_move_destination_BITS(entity_ai)[0];
			EntityAI_move_destination_BITS(entity_ai_2)[1] = EntityAI_move_destination_BITS(entity_ai)[1];
			EntityAI_move_destination_BITS(entity_ai_2)[2] = EntityAI_move_destination_BITS(entity_ai)[2];
			EntityAI_channels(entity_ai_2) = EntityAI_channels(entity_ai);
			EntityAI_state_flags(entity_ai_2) = EntityAI_state_flags(entity_ai);
			EntityAI_flags(entity_ai_2) = EntityAI_flags(entity_ai);
			EntityAI_unused_head(entity_ai_2)[0] = EntityAI_unused_head(entity_ai)[0];
			EntityAI_unused_head(entity_ai_2)[1] = EntityAI_unused_head(entity_ai)[1];
			EntityAI_target_flags(entity_ai_2) = EntityAI_target_flags(entity_ai);
			EntityAI_move_flags(entity_ai_2) = EntityAI_move_flags(entity_ai);
			EntityAI_turn_flags(entity_ai_2) = EntityAI_turn_flags(entity_ai);
			EntityAI_unused_head(entity_ai_2)[2] = EntityAI_unused_head(entity_ai)[2];
			EntityAI_target_type(entity_ai_2) = EntityAI_target_type(entity_ai);
			EntityAI_unused_before_number(entity_ai_2) = EntityAI_unused_before_number(entity_ai);
			EntityAI_attention_radius(entity_ai_2) = EntityAI_attention_radius(entity_ai);
			EntityAI_battle_range(entity_ai_2) = EntityAI_battle_range(entity_ai);
			EntityAI_detail(entity_ai_2) = EntityAI_detail(entity_ai);
			EntityAI_group_limit(entity_ai_2) = EntityAI_group_limit(entity_ai);
			EntityAI_owner(entity_ai_2) = EntityAI_owner(entity_ai);
			EntityAI_assigned_target(entity_ai_2) = EntityAI_assigned_target(entity_ai);
			entity_ai_3 = entity_ai_2;
			EntityAI_skill(entity_ai_2) = EntityAI_skill(entity_ai);
			EntityAISetSkillTier(entity_ai_3);
			MEM32(entity_ai_2 + 0x30u) = MEM32(entity_ai + 0x30u);
			EntityAI_behaviour(entity_ai_2) = EntityAI_behaviour(entity_ai);
			EntityAI_behaviour_instance(entity_ai_2) = EntityAI_behaviour_instance(entity_ai);
			EntityAI_destination_distance_BITS(entity_ai_2) = EntityAI_destination_distance_BITS(entity_ai);
			EntityAI_player_distance_BITS(entity_ai_2) = EntityAI_player_distance_BITS(entity_ai);
			EntityAI_origin_BITS(entity_ai_2)[0] = EntityAI_origin_BITS(entity_ai)[0];
			EntityAI_origin_BITS(entity_ai_2)[1] = EntityAI_origin_BITS(entity_ai)[1];
			EntityAI_origin_BITS(entity_ai_2)[2] = EntityAI_origin_BITS(entity_ai)[2];
			EntityAI_push_BITS(entity_ai_2)[0] = EntityAI_push_BITS(entity_ai)[0];
			EntityAI_push_BITS(entity_ai_2)[1] = EntityAI_push_BITS(entity_ai)[1];
			EntityAI_push_BITS(entity_ai_2)[2] = EntityAI_push_BITS(entity_ai)[2];
			EntityAI_path(entity_ai_2) = EntityAI_path(entity_ai);
			EntityAI_path_node(entity_ai_2) = EntityAI_path_node(entity_ai);
			EntityAI_previous_path(entity_ai_2) = EntityAI_previous_path(entity_ai);
			source_route = entity_ai + 0xD8u;
			route = entity_ai_2 + 0xD8u;
			EntityAI_left_path(entity_ai_2) = EntityAI_left_path(entity_ai);
			EntityRouteCopy(route, source_route);
			EntityAI_destination_BITS(entity_ai_2)[0] = EntityAI_destination_BITS(entity_ai)[0];
			EntityAI_destination_BITS(entity_ai_2)[1] = EntityAI_destination_BITS(entity_ai)[1];
			EntityAI_destination_BITS(entity_ai_2)[2] = EntityAI_destination_BITS(entity_ai)[2];
			EntityAI_origin_distance_BITS(entity_ai_2) = EntityAI_origin_distance_BITS(entity_ai);
			EntityAI_activity_radius_BITS(entity_ai_2) = EntityAI_activity_radius_BITS(entity_ai);
			EntityAI_kind(entity_ai_2) = EntityAI_kind(entity_ai);
			EntityAI_timer(entity_ai_2) = EntityAI_timer(entity_ai);
			EntityAI_second_timer(entity_ai_2) = EntityAI_second_timer(entity_ai);
			EntityAI_reset_behaviour(entity_ai_2) = EntityAI_reset_behaviour(entity_ai);
			EntityAI_change_state(entity_ai_2) = EntityAI_change_state(entity_ai);
			EntityAI_on_event(entity_ai_2) = EntityAI_on_event(entity_ai);
			EntityAI_unused_between_handlers(entity_ai_2) = EntityAI_unused_between_handlers(entity_ai);
			EntityAI_team(entity_ai_2) = EntityAI_team(entity_ai);
			EntityAI_group_spacing(entity_ai_2) = EntityAI_group_spacing(entity_ai);
			EntityAI_target_distance_BITS(entity_ai_2) = EntityAI_target_distance_BITS(entity_ai);
			EntityAI_target(entity_ai_2) = EntityAI_target(entity_ai);
			EntityAI_facing_target(entity_ai_2) = EntityAI_facing_target(entity_ai);
			EntityAI_transform(entity_ai_2) = EntityAI_transform(entity_ai);
			EntityAI_start_mode(entity_ai_2) = EntityAI_start_mode(entity_ai);
			EntityAI_pool_index(entity_ai_2) = EntityAI_pool_index(entity_ai);
			EntityAI_last_hostile(entity_ai_2) = EntityAI_last_hostile(entity_ai);
			EntityAI_group(entity_ai_2) = EntityAI_group(entity_ai);
			EntityAI_role(entity_ai_2) = EntityAI_role(entity_ai);
			EntityAI_group_mode(entity_ai_2) = EntityAI_group_mode(entity_ai);
			EntityAI_formation(entity_ai_2) = EntityAI_formation(entity_ai);
			EntityAI_unused_after_formation_time(entity_ai_2) = EntityAI_unused_after_formation_time(entity_ai);
			EntityAI_figure_point(entity_ai_2) = EntityAI_figure_point(entity_ai);
			EntityAI_figure_kind(entity_ai_2) = EntityAI_figure_kind(entity_ai);
			EntityAI_formation_time(entity_ai_2) = EntityAI_formation_time(entity_ai);
			EntityAI_figure_slot(entity_ai_2) = EntityAI_figure_slot(entity_ai);
			EntityAI_weapon_choice(entity_ai_2) = EntityAI_weapon_choice(entity_ai);
			EntityAI_weapon_step(entity_ai_2) = EntityAI_weapon_step(entity_ai);
			EntityAI_choose_weapon(entity_ai_2) = EntityAI_choose_weapon(entity_ai);
			EntityAI_fire_on_target(entity_ai_2) = EntityAI_fire_on_target(entity_ai);
			EntityAI_theme(entity_ai_2) = EntityAI_theme(entity_ai);
			EntityAI_unused_before_approach(entity_ai_2) = EntityAI_unused_before_approach(entity_ai);
			EntityAI_engage_wait(entity_ai_2) = EntityAI_engage_wait(entity_ai);
			EntityAI_timers_start(entity_ai_2) = EntityAI_timers_start(entity_ai);
			EntityAI_assigned_target_position_BITS(entity_ai_2)[0] = EntityAI_assigned_target_position_BITS(entity_ai)[0];
			EntityAI_assigned_target_position_BITS(entity_ai_2)[1] = EntityAI_assigned_target_position_BITS(entity_ai)[1];
			EntityAI_assigned_target_position_BITS(entity_ai_2)[2] = EntityAI_assigned_target_position_BITS(entity_ai)[2];
			EntityAI_assigned_target_distance_BITS(entity_ai_2) = EntityAI_assigned_target_distance_BITS(entity_ai);
			EntityAI_next_update(entity_ai_2) = EntityAI_next_update(entity_ai);
			EntityAI_update_stagger(entity_ai_2) = EntityAI_update_stagger(entity_ai);
			EntityAI_player_radius(entity_ai_2) = EntityAI_player_radius(entity_ai);
			entity_ai_3 = entity_ai_2;
			EntityAI_aim_scatter_BITS(entity_ai_2) = EntityAI_aim_scatter_BITS(entity_ai);
			AISetAimScatterFromSkill(entity_ai_3);
		}
	}
}

/* Sets an AI to its defaults: on, on channel 1, skill 3, with no target, path, route, group, behaviour
   or theme and no place in the pool. */
void EntityAIInit(uint32_t ai)
{
	uint32_t ebx = 0, edi = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, route = 0;

	entity_ai = ai;
	edi = 0u;
	if (entity_ai != 0u)
	{
		entity_ai_2 = entity_ai;
		EntityAI_channels(entity_ai) = 1u;
		EntityAI_unused_before_number(entity_ai) = edi;
		EntityAI_move_destination_BITS(entity_ai)[0] = edi;
		EntityAI_move_destination_BITS(entity_ai)[1] = edi;
		EntityAI_move_destination_BITS(entity_ai)[2] = edi;
		EntityAI_state_flags(entity_ai) = edi;
		EntityAI_unused_head(entity_ai)[0] = edi;
		EntityAI_unused_head(entity_ai)[1] = edi;
		EntityAI_target_flags(entity_ai) = edi;
		EntityAI_move_flags(entity_ai) = edi;
		EntityAI_turn_flags(entity_ai) = edi;
		EntityAI_unused_head(entity_ai)[2] = edi;
		EntityAI_target_type(entity_ai) = -1;
		EntityAI_flags(entity_ai) = 1u;
		EntityAI_attention_radius(entity_ai) = edi;
		EntityAI_battle_range(entity_ai) = edi;
		EntityAI_detail(entity_ai) = edi;
		EntityAISetSkillTier(entity_ai_2);
		edx = EntityAI_flags(entity_ai) & ~2u;
		route = entity_ai + 0xD8u;
		EntityAI_group_limit(entity_ai) = edi;
		EntityAI_owner(entity_ai) = edi;
		EntityAI_assigned_target(entity_ai) = edi;
		EntityAI_destination_BITS(entity_ai)[0] = edi;
		EntityAI_destination_BITS(entity_ai)[1] = edi;
		EntityAI_destination_BITS(entity_ai)[2] = edi;
		EntityAI_skill(entity_ai) = 3;
		MEM32(entity_ai + 0x30u) = edi;
		EntityAI_behaviour(entity_ai) = edi;
		EntityAI_behaviour_instance(entity_ai) = -1;
		EntityAI_player_distance_BITS(entity_ai) = edi;
		EntityAI_flags(entity_ai) = edx;
		EntityAI_kind(entity_ai) = edi;
		EntityAI_target(entity_ai) = edi;
		EntityAI_target_distance_BITS(entity_ai) = edi;
		EntityAI_facing_target(entity_ai) = edi;
		EntityAI_last_hostile(entity_ai) = edi;
		EntityAI_destination_distance_BITS(entity_ai) = edi;
		EntityAI_path(entity_ai) = edi;
		EntityAI_previous_path(entity_ai) = edi;
		EntityAI_path_node(entity_ai) = edi;
		EntityAI_left_path(entity_ai) = edi;
		EntityRouteClear(route);
		EntityAI_timer(entity_ai) = edi;
		EntityAI_second_timer(entity_ai) = edi;
		EntityAI_origin_BITS(entity_ai)[0] = edi;
		EntityAI_origin_BITS(entity_ai)[1] = edi;
		EntityAI_origin_BITS(entity_ai)[2] = edi;
		EntityAI_push_BITS(entity_ai)[0] = edi;
		EntityAI_push_BITS(entity_ai)[1] = edi;
		EntityAI_push_BITS(entity_ai)[2] = edi;
		EntityAI_origin_distance_BITS(entity_ai) = edi;
		EntityAI_activity_radius_BITS(entity_ai) = edi;
		EntityAI_reset_behaviour(entity_ai) = edi;
		EntityAI_change_state(entity_ai) = edi;
		EntityAI_on_event(entity_ai) = edi;
		EntityAI_unused_between_handlers(entity_ai) = edi;
		EntityAI_team(entity_ai) = 2;
		EntityAI_group_spacing(entity_ai) = edi;
		EntityAI_transform(entity_ai) = edi;
		EntityAI_start_mode(entity_ai) = edi;
		EntityAI_pool_index(entity_ai) = -1;
		EntityAI_group(entity_ai) = edi;
		EntityAI_role(entity_ai) = edi;
		EntityAI_group_mode(entity_ai) = edi;
		EntityAI_formation(entity_ai) = edi;
		EntityAI_formation_time(entity_ai) = edi;
		EntityAI_unused_after_formation_time(entity_ai) = edi;
		EntityAI_figure_point(entity_ai) = edi;
		EntityAI_figure_kind(entity_ai) = edi;
		EntityAI_figure_slot(entity_ai) = -1;
		EntityAI_weapon_choice(entity_ai) = -1;
		EntityAI_weapon_step(entity_ai) = -1;
		EntityAI_choose_weapon(entity_ai) = edi;
		EntityAI_fire_on_target(entity_ai) = edi;
		EntityAI_theme(entity_ai) = -1;
		edx = EntityAI_state_flags(entity_ai) & ~0x4001Fu;
		ebx = EntityAI_flags(entity_ai) & ~4u;
		entity_ai_2 = entity_ai;
		EntityAI_group_refresh(entity_ai) = edi;
		EntityAI_group_id(entity_ai) = edi;
		EntityAI_flags(entity_ai) = ebx;
		EntityAI_unused_before_approach(entity_ai) = edi;
		EntityAI_engage_wait(entity_ai) = edi;
		EntityAI_timers_start(entity_ai) = edi;
		EntityAI_state_flags(entity_ai) = edx;
		EntityAI_assigned_target_position_BITS(entity_ai)[0] = edi;
		EntityAI_assigned_target_position_BITS(entity_ai)[1] = edi;
		EntityAI_assigned_target_position_BITS(entity_ai)[2] = edi;
		EntityAI_assigned_target_distance_BITS(entity_ai) = edi;
		EntityAI_next_update(entity_ai) = edi;
		EntityAI_update_stagger(entity_ai) = edi;
		EntityAI_player_radius(entity_ai) = edi;
		AISetAimScatterFromSkill(entity_ai_2);
	}
}

/* Copies the AI given into the first free EntityAI, with its number as pool_index and update_stagger the
   number modulo 25, and clears that number's timed events; says whether there was room. */
uint32_t EntityAIPoolAdd(uint32_t pool, uint32_t entity_ai)
{
	uint32_t ai = 0, ai_pool = 0, destination = 0, eax = 0, ebx = 0, ecx = 0, entity_ai_2 = 0, esi = 0, pool_index = 0;
	uint32_t saved_entity_ai = 0;

	saved_entity_ai = entity_ai;
	ai_pool = pool;
	ecx = 0x26u;
	if (ai_pool == 0u || (int32_t)ecx <= AIPool_live_count(ai_pool))
	{
		esi = 0xFFFFFFFFu;
		if ((int32_t)ecx <= AIPool_live_count(ai_pool) || esi == 0xFFFFFFFFu)
		{
			eax = 0u;
			return eax;
		}
		ebx = ((esi * 3u) << 8) + ai_pool;
		ai = ebx;
		EntityAIInit(ai);
		entity_ai_2 = saved_entity_ai;
		entity_ai = entity_ai_2;
		destination = ebx;
		EntityAI_pool_index(entity_ai_2) = esi;
		EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x19u);
		EntityAICopy(destination, entity_ai);
		AIPool_live_count(ai_pool)++;
		TargetListRequestRebuild();
		pool_index = EntityAI_pool_index(entity_ai_2);
		TimedEventRowClear(pool_index);
		eax = 1u;
		return eax;
	}
	esi = 0u;
	eax = ai_pool + 0x4Cu;
	do
	{
		if (MEM32(eax) == 0xFFFFFFFFu)
		{
			if ((int32_t)ecx <= AIPool_live_count(ai_pool) || esi == 0xFFFFFFFFu)
			{
				eax = 0u;
				return eax;
			}
			ebx = ((esi * 3u) << 8) + ai_pool;
			ai = ebx;
			EntityAIInit(ai);
			entity_ai_2 = saved_entity_ai;
			entity_ai = entity_ai_2;
			destination = ebx;
			EntityAI_pool_index(entity_ai_2) = esi;
			EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x19u);
			EntityAICopy(destination, entity_ai);
			AIPool_live_count(ai_pool)++;
			TargetListRequestRebuild();
			pool_index = EntityAI_pool_index(entity_ai_2);
			TimedEventRowClear(pool_index);
			eax = 1u;
			return eax;
		}
		eax += 0x300u;
		esi++;
	} while ((int32_t)esi < (int32_t)ecx);
	esi = 0xFFFFFFFFu;
	if ((int32_t)ecx <= AIPool_live_count(ai_pool) || esi == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	ebx = ((esi * 3u) << 8) + ai_pool;
	ai = ebx;
	EntityAIInit(ai);
	entity_ai_2 = saved_entity_ai;
	entity_ai = entity_ai_2;
	destination = ebx;
	EntityAI_pool_index(entity_ai_2) = esi;
	EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x19u);
	EntityAICopy(destination, entity_ai);
	AIPool_live_count(ai_pool)++;
	TargetListRequestRebuild();
	pool_index = EntityAI_pool_index(entity_ai_2);
	TimedEventRowClear(pool_index);
	eax = 1u;
	return eax;
}

/* Copies a theme: its name, its number and the AI settings in it. */
void AIThemeCopy(uint32_t destination, uint32_t source)
{
	uint8_t ecx = 0;
	uint32_t ai_theme = 0, ai_theme_2 = 0, eax = 0, edx = 0;

	ai_theme = destination;
	if (ai_theme != 0u)
	{
		ai_theme_2 = source;
		if (ai_theme_2 != 0u)
		{
			eax = ai_theme_2;
			edx = ai_theme - ai_theme_2;
			do
			{
				ecx = MEM8(eax);
				MEM8(edx + eax) = ecx;
				eax++;
			} while (ecx != 0u);
			AITheme_number(ai_theme) = AITheme_number(ai_theme_2);
			source = ai_theme_2 + 0x104u;
			destination = ai_theme + 0x104u;
			EntityAICopy(destination, source);
		}
	}
}

/* Copies new_theme into the first free entry of AIThemes, numbers it and counts it; says whether there
   was room. */
void AIThemesAdd(uint32_t new_theme)
{
	uint32_t ai_theme = 0, ai_theme_2 = 0, destination = 0, eax = 0, edi = 0, esi = 0;

	ai_theme = new_theme;
	if (ai_theme == 0u)
		return;
	edi = 0u;
	eax = AITheme_number_VA(AIThemes_VA);
	while (MEM32(eax) != 0xFFFFFFFFu)
	{
		eax += 0x404u;
		edi++;
		if ((int32_t)eax >= 0x2A7300)
			return;
	}
	if (edi == 0xFFFFFFFFu)
		return;
	esi = edi * 0x404u;
	ai_theme_2 = ai_theme;
	destination = esi + AIThemes_VA;
	AIThemeCopy(destination, ai_theme_2);
	eax = AIThemeCount;
	MEM32(esi + AITheme_number_VA(AIThemes_VA)) = edi;
	AIThemeCount = eax + 1u;
}

/* Reads one theme: its version, its name, a word saying the values follow, and then behaviour,
   skill_tier, skill, group_limit, attention_radius, one more value, kind, activity_radius, group_mode,
   group_spacing, team (2 read as -1), transform, formation, battle_range (1000 when 0), whether it moves
   along paths and, from version 2, start_mode. A theme whose behaviour is -1 keeps its name alone. */
void AIThemeRead(uint32_t theme, uint32_t arg1, uint32_t file)
{
	uint8_t ecx_2 = 0;
	uint32_t ai = 0, ai_theme = 0, bytes = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, flags = 0, ignored = 0, mask = 0, set = 0, to = 0;
	uint32_t saved_file = 0;

	g_esp = g_esp - 0x148u;
	saved_file = file;
	ebx = 0u;
	ai_theme = theme;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x44u) = 2u;
	MEM32(g_esp + 4u) = 0u;
	if (ai_theme != 0u)
	{
		esi = ai_theme + 0x104u;
		if (arg1 != ebx)
		{
			g_esp = g_esp + 0x148u;
			return;
		}
		ai = esi;
		MEM32(g_esp + 0xCu) = 0xFFFFFFFFu;
		MEM32(g_esp + 0x2Cu) = ebx;
		MEM32(g_esp + 0x14u) = ebx;
		MEM32(g_esp + 0x1Cu) = ebx;
		MEM32(g_esp + 0x34u) = ebx;
		MEM32(g_esp + 0x3Cu) = ebx;
		MEM32(g_esp + 0x10u) = ebx;
		MEM32(g_esp + 0x24u) = 1u;
		MEM32(g_esp) = ebx;
		MEM32(g_esp + 8u) = ebx;
		MEM32(g_esp + 0x28u) = ebx;
		MEM32(g_esp + 0x30u) = ebx;
		MEM32(g_esp + 0x40u) = ebx;
		MEM32(g_esp + 0x18u) = ebx;
		MEM32(g_esp + 0x20u) = ebx;
		EntityAIInit(ai);
		AITheme_number(ai_theme) = -1;
		edi = saved_file;
		to = g_esp + 0x44u;
		file_2 = edi;
		MEM8(AITheme_name_VA(ai_theme)) = ebx;
		x86_call(vcFileReadU32_entry, 0x0009C312u, 2, file_2, to);
		ignored = g_edx;
		bytes = 0x100u;
		to = g_esp + 0x48u;
		file_2 = edi;
		x86_call(vcFileReadBytes_entry, 0x0009C322u, 3, file_2, to, bytes);
		to = g_esp + 4u;
		file_2 = edi;
		x86_call(vcFileReadU32_entry, 0x0009C32Du, 2, file_2, to);
		ignored = g_edx;
		if (MEM32(g_esp + 4u) != ebx)
		{
			to = g_esp + 0xCu;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C347u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x2Cu;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C352u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x14u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C35Du, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x3Cu;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C368u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x1Cu;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C373u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x34u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C37Eu, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x24u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C389u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x10u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C394u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x28u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3A2u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x30u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3ADu, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x38u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3B8u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3C3u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x40u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3CEu, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x18u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3D9u, 2, file_2, to);
			ignored = g_edx;
			to = g_esp + 0x20u;
			file_2 = edi;
			x86_call(vcFileReadU32_entry, 0x0009C3E4u, 2, file_2, to);
			ignored = g_edx;
			if ((int32_t)MEM32(g_esp + 0x44u) > 1)
			{
				to = g_esp + 8u;
				file_2 = edi;
				x86_call(vcFileReadU32_entry, 0x0009C3FEu, 2, file_2, to);
				ignored = g_edx;
			}
		}
		eax = MEM32(g_esp + 0xCu);
		if (eax == 0xFFFFFFFFu)
		{
			eax = g_esp + 0x48u;
			edx = ai_theme - (g_esp + 0x48u);
			do
			{
				ecx_2 = MEM8(eax);
				MEM8(edx + eax) = ecx_2;
				eax++;
			} while (ecx_2 != ebx);
			g_esp = g_esp + 0x148u;
			return;
		}
		edx = MEM32(g_esp + 0x14u);
		MEM32(esi + 0x38u) = MEM32(g_esp + 0x2Cu);
		ecx = MEM32(g_esp + 0x1Cu);
		MEM32(esi + 0x34u) = edx;
		edx = MEM32(g_esp + 0x34u);
		MEM32(esi + 0x24u) = ecx;
		ecx = MEM32(esi);
		MEM32(esi + 0x30u) = edx;
		edx = MEM32(g_esp + 8u);
		MEM32(esi + 0x3Cu) = eax;
		eax = MEM32(g_esp + 0x3Cu);
		MEM32(esi + 0x2A0u) = edx;
		edx = MEM32(g_esp + 0x20u);
		MEM32(esi + 0x2Cu) = eax;
		eax = MEM32(g_esp + 0x24u);
		MEM32(esi) = ecx & ~2u;
		ecx = MEM32(g_esp);
		set = edx;
		MEM32(esi + 0x40u) = eax;
		eax = MEM32(g_esp + 0x10u);
		MEM32(esi + 0x29Cu) = ecx;
		ecx = MEM32(g_esp + 0x18u);
		mask = 8u;
		flags = esi;
		MEM32(esi + 0xA4u) = eax;
		MEM32(esi + 0x28u) = ecx;
		FlagsSetMask(flags, mask, set);
		if (MEM32(esi + 0x28u) == ebx)
			MEM32(esi + 0x28u) = 0x3E8u;
		ecx = MEM32(g_esp + 0x30u);
		MEM32(esi + 0x2ACu) = MEM32(g_esp + 0x28u);
		eax = MEM32(g_esp + 0x38u);
		MEM32(esi + 0x2B0u) = ecx;
		if (eax != 2u)
			MEM32(esi + 0x298u) = eax;
		else
			MEM32(esi + 0x298u) = 0xFFFFFFFFu;
		ai = esi;
		MEM32(esi + 0x2B4u) = MEM32(g_esp + 0x40u);
		AISetAimScatterFromSkill(ai);
		eax = g_esp + 0x48u;
		edx = ai_theme - (g_esp + 0x48u);
		do
		{
			ecx_2 = MEM8(eax);
			MEM8(edx + eax) = ecx_2;
			eax++;
		} while (ecx_2 != ebx);
		g_esp = g_esp + 0x148u;
		return;
	}
	g_esp = g_esp + 0x148u;
}

/* Empties the 200 AIThemes: no name, number -1 and a fresh AI in each. */
void AIThemesClear(void)
{
	uint32_t ai = 0, esi = 0;

	esi = AIThemes_VA;
	do
	{
		if (esi != 0u)
		{
			ai = esi + 0x104u;
			EntityAIInit(ai);
			MEM32(esi + 0x100u) = 0xFFFFFFFFu;
			MEM8(esi) = 0u;
		}
		esi += 0x404u;
	} while ((int32_t)esi < 0x2A7200);
}

/* Gives the AI the theme of number theme_number: its behaviour, skill, radii, group settings, team
   (which becomes the owner's side) and the rest, notes the number in theme and sets aim_scatter by the
   skill. Used for a level's entity, a spawn group's and the AI Set Theme action. */
uint32_t AISetTheme(uint32_t ai, uint32_t theme_number)
{
	uint32_t eax = 0, ecx = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0, theme_number_2 = 0;

	theme_number_2 = theme_number;
	if ((int32_t)theme_number_2 < 0 || (int32_t)theme_number_2 >= 0xC8)
		edi = 0u;
	else
	{
		eax = theme_number_2 * 0x404u;
		if (MEM32(eax + AITheme_number_VA(AIThemes_VA)) == 0xFFFFFFFFu)
			edi = 0u;
		else
			edi = eax + AIThemes_VA;
	}
	entity_ai = ai;
	if (entity_ai == 0u || edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
	{
		eax = 0u;
		return eax;
	}
	EntityAI_behaviour(entity_ai) = MEM32(edi + 0x140u);
	EntityAI_skill_tier(entity_ai) = MEM32(edi + 0x13Cu);
	EntityAI_skill(entity_ai) = MEM32(edi + 0x138u);
	EntityAI_group_limit(entity_ai) = MEM32(edi + 0x130u);
	EntityAI_attention_radius(entity_ai) = MEM32(edi + 0x128u);
	MEM32(entity_ai + 0x30u) = MEM32(edi + 0x134u);
	EntityAI_transform(entity_ai) = MEM32(edi + 0x3A0u);
	EntityAI_start_mode(entity_ai) = MEM32(edi + 0x3A4u);
	EntityAI_activity_radius_BITS(entity_ai) = MEM32(edi + 0x1A8u);
	EntityAI_battle_range(entity_ai) = MEM32(edi + 0x12Cu);
	EntityAI_group_mode(entity_ai) = MEM32(edi + 0x3B0u);
	EntityAI_group_spacing(entity_ai) = MEM32(edi + 0x3B4u);
	ecx = MEM32(edi + 0x39Cu);
	if (ecx != 2u)
		EntityAI_team(entity_ai) = ecx;
	else
		EntityAI_team(entity_ai) = -1;
	Entity_side(entity) = EntityAI_team(entity_ai);
	entity_ai_2 = entity_ai;
	EntityAI_formation(entity_ai) = MEM32(edi + 0x3B8u);
	EntityAI_theme(entity_ai) = theme_number_2;
	AISetAimScatterFromSkill(entity_ai_2);
	eax = 1u;
	return eax;
}

/* The fourth part of aidata.spt: clears AIThemes and, until the word 0x63DD, reads a theme (AIThemeRead)
   and adds it (AIThemesAdd); called from gcAIData_Load after the three other parts. */
void gcAIDataReadThemes(uint32_t file)
{
	uint32_t arg1 = 0, esi = 0, file_2 = 0, ignored = 0, new_theme = 0, theme = 0, to = 0;
	uint32_t saved_file = 0;

	g_esp = g_esp - 0x408u;
	saved_file = file;
	MEM32(g_esp) = 0u;
	AIThemesClear();
	esi = saved_file;
	to = g_esp;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0009C696u, 2, file, to);
	ignored = g_edx;
	if (MEM32(g_esp) != 0x63DDu)
	{
		do
		{
			file_2 = esi;
			arg1 = 0u;
			theme = g_esp + 4u;
			AIThemeRead(theme, arg1, file_2);
			new_theme = g_esp + 4u;
			AIThemesAdd(new_theme);
			to = g_esp;
			file = esi;
			x86_call(vcFileReadU32_entry, 0x0009C6C6u, 2, file, to);
			ignored = g_edx;
		} while (MEM32(g_esp) != 0x63DDu);
	}
	g_esp = g_esp + 0x408u;
}

/* Puts the AI member in the group's first empty slot, twenty at most, and says whether there was room. */
uint32_t AIGroupAddMember(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, eax = 0, ecx = 0;

	ai_group = group;
	if (ai_group == 0u || AIGroup_count(ai_group) >= 0x14)
	{
		eax = 0u;
		return eax;
	}
	eax = 0u;
	ecx = ai_group + 8u;
	while (MEM32(ecx) != 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 0x14)
		{
			eax = 0u;
			return eax;
		}
	}
	if (eax != 0xFFFFFFFFu)
	{
		MEM32(ai_group + eax * 4u + 8u) = member;
		AIGroup_count(ai_group)++;
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* The member in slot position, which becomes the group's cursor. */
uint32_t AIGroupGetMember(uint32_t group, uint32_t position)
{
	uint32_t ai_group = 0, eax = 0, position_2 = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		position_2 = position;
		if ((int32_t)position_2 >= 0 && (int32_t)position_2 < 0x14)
		{
			AIGroup_cursor(ai_group) = position_2;
			eax = MEM32(ai_group + position_2 * 4u + 8u);
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* The member in the lowest filled slot, which every group function takes as the leader; the cursor stays
   on it. */
uint32_t AIGroupGetFirstMember(uint32_t group)
{
	uint32_t ai_group = 0, eax = 0, ecx = 0;

	ai_group = group;
	eax = 0u;
	if (ai_group == 0u)
		return eax;
	ecx = ai_group + 8u;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			eax = MEM32(ai_group + eax * 4u + 8u);
			return eax;
		}
		eax++;
		ecx += 4u;
	} while ((int32_t)eax < 0x14);
	eax = 0u;
	return eax;
}

/* The next member after the cursor, which moves to it, or 0. */
uint32_t AIGroupGetNextMember(uint32_t group)
{
	uint32_t ai_group = 0, eax = 0, ecx = 0;

	ai_group = group;
	if (ai_group == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)eax >= 0x14)
	{
		eax = 0u;
		return eax;
	}
	ecx = ai_group + eax * 4u + 8u;
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 0x14)
		{
			eax = 0u;
			return eax;
		}
	}
	AIGroup_cursor(ai_group) = eax;
	eax = MEM32(ai_group + eax * 4u + 8u);
	return eax;
}

/* Takes the AI member out of the group: its own record leads again with no parent, and it may ask for
   states again. */
uint32_t AIGroupRemoveMember(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, eax = 0, ecx = 0, edx = 0, entity_ai = 0, group_2 = 0;

	ai_group = group;
	entity_ai = member;
	group_2 = EntityAI_group(entity_ai);
	eax = 0u;
	if (ai_group == 0u)
		return eax;
	ecx = 0u;
	edx = ai_group + 8u;
	while (MEM32(edx) != entity_ai)
	{
		edx += 4u;
		ecx++;
		if ((int32_t)ecx >= 0x14)
			return eax;
	}
	if (ecx == 0xFFFFFFFFu)
		return eax;
	if (group_2 != eax)
	{
		AIGroup_leads(group_2) = 1;
		AIGroup_parent(group_2) = eax;
	}
	EntityAI_state_flags(entity_ai) &= ~0x81u;
	if ((int32_t)eax <= (int32_t)ecx && (int32_t)ecx < 0x14)
	{
		MEM32(ai_group + ecx * 4u + 8u) = eax;
		AIGroup_count(ai_group)--;
	}
	eax = 1u;
	return eax;
}

/* Takes every member out of the group and leaves it empty, with no formation. */
uint32_t AIGroupClear(uint32_t eax, uint32_t group)
{
	uint32_t ai_group = 0, ai_group_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, member = 0;

	ai_group = group;
	if (ai_group == 0u)
		return eax;
	edi = 0u;
	esi = ai_group + 8u;
	do
	{
		eax = MEM32(esi);
		if (eax == 0u)
		{
			if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
			{
				MEM32(esi) = 0u;
				AIGroup_count(ai_group)--;
			}
		}
		else
		{
			handle = MEM32(eax + 0x44u);
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax == 0u)
			{
				if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
				{
					MEM32(esi) = 0u;
					AIGroup_count(ai_group)--;
				}
			}
			else
			{
				member = MEM32(esi);
				ai_group_2 = ai_group;
				eax = AIGroupRemoveMember(ai_group_2, member);
			}
		}
		edi++;
		esi += 4u;
	} while ((int32_t)edi < 0x14);
	AIGroup_count(ai_group) = 0;
	AIGroup_cursor(ai_group) = -1;
	AIGroup_formation(ai_group) = 0;
	AIGroup_place_function(ai_group) = 0u;
	return eax;
}

/* Sets an AIGroup record to its start: leading, no mode, parent or formation, spacing 5000, radius
   50000, no members and not in use. */
uint32_t AIGroupReset(uint32_t group_entry)
{
	uint32_t ai_group = 0, ai_group_2 = 0, eax = 0;

	ai_group = group_entry;
	eax = 0u;
	if (ai_group == 0u)
		return eax;
	AIGroup_leads(ai_group) = 1;
	AIGroup_mode(ai_group) = eax;
	AIGroup_unused_words(ai_group)[3] = eax;
	AIGroup_radius_BITS(ai_group) = 0x47435000u;
	AIGroup_assign_roles(ai_group) = eax;
	AIGroup_spacing_BITS(ai_group) = 0x459C4000u;
	AIGroup_formation(ai_group) = eax;
	AIGroup_place_function(ai_group) = eax;
	AIGroup_in_use(ai_group) = eax;
	AIGroup_unused_words(ai_group)[0] = eax;
	AIGroup_unused_words(ai_group)[1] = eax;
	AIGroup_unused_words(ai_group)[2] = eax;
	AIGroup_state(ai_group) = 1;
	AIGroup_parent(ai_group) = eax;
	x86_rep_stos32(ai_group + 0x7Cu, eax, 8u);
	ai_group_2 = ai_group;
	return AIGroupClear(eax, ai_group_2);
}

/* Makes a follower like its leader: whether a player is in sight, detail, and, when the states differ,
   the leader's state, entered at once. */
void AIGroupCopyLeaderState(uint32_t ai_group, uint32_t member)
{
	uint32_t ai = 0, ai_behaviour = 0, ai_group_2 = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, ignored = 0, ignored_3 = 0, mask = 0, next_state = 0, owner = 0, set = 0;

	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
		return;
	entity_ai = member;
	if (entity_ai == 0u)
		return;
	eax = 0u;
	ecx = ai_group_2 + 8u;
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group_2) = eax;
	esi = MEM32(ai_group_2 + eax * 4u + 8u);
	if (esi == 0u)
		return;
	set = MEM32(esi) & 2u;
	mask = 2u;
	entity_ai_2 = entity_ai;
	FlagsSetMask(entity_ai_2, mask, set);
	entity_ai_2 = entity_ai;
	EntityAI_detail(entity_ai) = MEM32(esi + 0x50u);
	ai_behaviour = AIGetBehaviourInstance(entity_ai_2);
	if (ai_behaviour == 0u)
		return;
	ai = esi;
	eax = AIGetState(ai);
	entity_ai_2 = entity_ai;
	ebx = eax;
	eax = AIGetState(entity_ai_2);
	if (eax == ebx)
		return;
	ai = esi;
	EntityAI_state_flags(entity_ai) &= ~0x80u;
	eax = AIGetState(ai);
	next_state = eax;
	entity_ai_2 = entity_ai;
	AIRequestState(eax, entity_ai_2, next_state);
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_3);
	}
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	entity_ai_2 = entity_ai;
	AIAnswerStateRequest(entity_ai_2, entity_2);
	EntityAI_state_flags(entity_ai) |= 0x80u;
}

/* Gives the followers the leader's target, or, when the leader holds locks, deals its lock_targets out
   to them in turn. */
void AIGroupSetMemberTargets(uint32_t group)
{
	uint16_t ecx_2 = 0;
	uint32_t ai_group = 0, ai_group_2 = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle = 0;

	ai_group = group;
	ebp = 0u;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u)
		return;
	eax = 0u;
	ecx = ai_group + 8u;
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group) = eax;
	edi = MEM32(ai_group + eax * 4u + 8u);
	if (edi == 0u)
		return;
	eax = MEM32(edi + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi != 0u)
	{
		entity = esi;
		entity_handle = MEM32(edi + 0x44u);
		ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
		esi += 0x1A0u;
		edi = eax;
		if (esi != 0u)
		{
			ai_group_2 = ai_group;
			entity_ai = AIGroupGetNextMember(ai_group_2);
			if (entity_ai == 0u)
				return;
			do
			{
				ecx_2 = MEM16(esi + 4u);
				ebp++;
				if ((int32_t)(int16_t)ecx_2 <= (int32_t)ebp)
					ebp = 0u;
				if ((int16_t)ecx_2 <= 0)
					ecx = edi;
				else
					ecx = MEM32(esi + ebp * 4u + 8u);
				target_handle = ecx;
				entity_ai_2 = entity_ai;
				AISetTarget(entity_ai_2, target_handle);
				ai_group_2 = ai_group;
				entity_ai = AIGroupGetNextMember(ai_group_2);
			} while (entity_ai != 0u);
		}
	}
}

/* Gives the members of a group of mode 1 their roles, which AIGroupUpdate picks a handler by: a role of
   2 to 7 is kept, the first member leads (1), and of those without one up to five get 3 and the rest 6. */
void AIGroupAssignRoles(uint32_t group_record)
{
	bool L_09D754 = false, leave_loop = false;
	uint32_t ai_group = 0, eax = 0, ecx = 0, edi = 0, esi = 0;

	ai_group = group_record;
	g_esp = g_esp - 0x20u;
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	eax = 0u;
	x86_rep_stos32(g_esp, 0u, 8u);
	edi = ai_group + 8u;
	ecx = edi;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			esi = MEM32(ai_group + eax * 4u + 8u);
			break;
		}
		ecx += 4u;
		eax++;
		if ((int32_t)eax >= 0x14)
		{
			esi = 0u;
			break;
		}
	}
	eax = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)eax < 0x14)
	{
		ecx = ai_group + eax * 4u + 8u;
		do
		{
			if (MEM32(ecx) != 0u)
			{
				AIGroup_cursor(ai_group) = eax;
				eax = MEM32(ai_group + eax * 4u + 8u);
				if (eax == 0u)
					break;
				for (;;)
				{
					leave_loop = false;
					do
					{
						L_09D754 = false;
						ecx = MEM32(eax + 0x2A8u);
						if ((int32_t)ecx <= 1 || (int32_t)ecx >= 8)
							MEM32(eax + 0x2A8u) = 0u;
						else
						{
							eax = g_esp + ecx * 4u;
							MEM32(eax) = MEM32(eax) + 1u;
						}
						eax = AIGroup_cursor(ai_group) + 1u;
						if ((int32_t)eax >= 0x14)
						{
							leave_loop = true;
							break;
						}
						ecx = ai_group + eax * 4u + 8u;
						do
						{
							if (MEM32(ecx) != 0u)
							{
								AIGroup_cursor(ai_group) = eax;
								eax = MEM32(ai_group + eax * 4u + 8u);
								if (eax == 0u)
									break;
								L_09D754 = true;
							}
							if (L_09D754)
								break;
							ecx += 4u;
							eax++;
						} while ((int32_t)eax < 0x14);
					} while (L_09D754);
					if (leave_loop)
						break;
					break;
				}
				break;
			}
			ecx += 4u;
			eax++;
		} while ((int32_t)eax < 0x14);
	}
	MEM32(g_esp + 4u) = MEM32(g_esp + 4u) + 1u;
	MEM32(esi + 0x2A8u) = 1u;
	eax = 0u;
	ecx = edi;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			break;
		}
		ecx += 4u;
		eax++;
	} while ((int32_t)eax < 0x14);
	eax = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)eax >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	ecx = ai_group + eax * 4u + 8u;
	while (MEM32(ecx) == 0u)
	{
		ecx += 4u;
		eax++;
		if ((int32_t)eax >= 0x14)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
	}
	AIGroup_cursor(ai_group) = eax;
	eax = MEM32(ai_group + eax * 4u + 8u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	esi = MEM32(g_esp + 0xCu);
	do
	{
		if (MEM32(eax + 0x2A8u) == 0u)
		{
			if (MEM32(g_esp + 4u) != 0u)
			{
				if ((int32_t)esi > 4)
					MEM32(eax + 0x2A8u) = 6u;
				else
				{
					MEM32(eax + 0x2A8u) = 3u;
					esi++;
				}
			}
			else
			{
				MEM32(eax + 0x2A8u) = 1u;
				MEM32(g_esp + 4u) = 1u;
			}
		}
		eax = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)eax >= 0x14)
			break;
		ecx = ai_group + eax * 4u + 8u;
		while (MEM32(ecx) == 0u)
		{
			ecx += 4u;
			eax++;
			if ((int32_t)eax >= 0x14)
			{
				g_esp = g_esp + 0x20u;
				return;
			}
		}
		AIGroup_cursor(ai_group) = eax;
		eax = MEM32(ai_group + eax * 4u + 8u);
	} while (eax != 0u);
	g_esp = g_esp + 0x20u;
}

/* Gives the members of a group of mode 2 their roles: a role of 2 to 7 is kept, the first member leads
   (1) and the others without one get 7. */
void AIGroupAssignRolesSecondary(uint32_t group)
{
	bool L_09D8E5 = false, leave_loop = false;
	uint32_t ai_group = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;

	ai_group = group;
	g_esp = g_esp - 0x20u;
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	eax = 0u;
	x86_rep_stos32(g_esp, 0u, 8u);
	edi = ai_group + 8u;
	ecx = edi;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			esi = MEM32(ai_group + eax * 4u + 8u);
			break;
		}
		ecx += 4u;
		eax++;
		if ((int32_t)eax >= 0x14)
		{
			esi = 0u;
			break;
		}
	}
	eax = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)eax < 0x14)
	{
		ecx = ai_group + eax * 4u + 8u;
		do
		{
			if (MEM32(ecx) != 0u)
			{
				AIGroup_cursor(ai_group) = eax;
				eax = MEM32(ai_group + eax * 4u + 8u);
				if (eax == 0u)
					break;
				for (;;)
				{
					leave_loop = false;
					do
					{
						L_09D8E5 = false;
						ecx = MEM32(eax + 0x2A8u);
						if ((int32_t)ecx <= 1 || (int32_t)ecx >= 8)
							MEM32(eax + 0x2A8u) = 0u;
						else
						{
							eax = g_esp + ecx * 4u;
							MEM32(eax) = MEM32(eax) + 1u;
						}
						eax = AIGroup_cursor(ai_group) + 1u;
						if ((int32_t)eax >= 0x14)
						{
							leave_loop = true;
							break;
						}
						ecx = ai_group + eax * 4u + 8u;
						do
						{
							if (MEM32(ecx) != 0u)
							{
								AIGroup_cursor(ai_group) = eax;
								eax = MEM32(ai_group + eax * 4u + 8u);
								if (eax == 0u)
									break;
								L_09D8E5 = true;
							}
							if (L_09D8E5)
								break;
							ecx += 4u;
							eax++;
						} while ((int32_t)eax < 0x14);
					} while (L_09D8E5);
					if (leave_loop)
						break;
					break;
				}
				break;
			}
			ecx += 4u;
			eax++;
		} while ((int32_t)eax < 0x14);
	}
	ebx = MEM32(g_esp + 4u);
	MEM32(esi + 0x2A8u) = 1u;
	eax = 0u;
	ecx = edi;
	ebx++;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			break;
		}
		ecx += 4u;
		eax++;
	} while ((int32_t)eax < 0x14);
	eax = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)eax >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	ecx = ai_group + eax * 4u + 8u;
	while (MEM32(ecx) == 0u)
	{
		ecx += 4u;
		eax++;
		if ((int32_t)eax >= 0x14)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
	}
	AIGroup_cursor(ai_group) = eax;
	eax = MEM32(ai_group + eax * 4u + 8u);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	edi = 7u;
	do
	{
		if (MEM32(eax + 0x2A8u) == 0u)
		{
			if (ebx != 0u)
				MEM32(eax + 0x2A8u) = edi;
			else
			{
				ebx = 1u;
				MEM32(eax + 0x2A8u) = 1u;
			}
		}
		eax = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)eax >= 0x14)
			break;
		ecx = ai_group + eax * 4u + 8u;
		while (MEM32(ecx) == 0u)
		{
			ecx += 4u;
			eax++;
			if ((int32_t)eax >= 0x14)
			{
				g_esp = g_esp + 0x20u;
				return;
			}
		}
		AIGroup_cursor(ai_group) = eax;
		eax = MEM32(ai_group + eax * 4u + 8u);
	} while (eax != 0u);
	g_esp = g_esp + 0x20u;
}

/* The followers' role handler: runs the member's unscheduled rules and delivers its due timed events. */
uint32_t AIGroupMemberRunRules(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0, owner_2 = 0, row = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		entity_ai = member;
		AIGroup_cursor(ai_group) = 0;
		if (entity_ai == 0u)
			return ai_group;
		owner = EntityAI_owner(entity_ai);
		if (owner != GameObjectLastHandle)
		{
			entity_handle = owner;
			GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		}
		else
			entity = GameObjectLastObject;
		entity_2 = entity;
		entity_ai_2 = entity_ai;
		AIRunUnscheduledRules(entity_ai_2, entity_2);
		ai_group = EntityAI_pool_index(entity_ai);
		row = ai_group;
		owner_2 = EntityAI_owner(entity_ai);
		ai_group = TimedEventsDeliverDueTo(ai_group, owner_2, row);
	}
	return ai_group;
}

/* Takes a free record of AIGroups for the AI, reset and in use, as its group; says whether there was
   one. */
void AIGroupAllocate(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0, esi = 0, group_entry = 0;

	esi = 0u;
	eax = AIGroup_in_use_VA(AIGroups_VA);
	do
	{
		if (MEM32(eax) == 0u)
		{
			entity_ai = ai;
			if (entity_ai == 0u || (int32_t)esi < 0 || (int32_t)esi >= 0x26)
				return;
			esi = esi * 0xB0u;
			eax = esi + AIGroups_VA;
			group_entry = eax;
			EntityAI_group(entity_ai) = eax;
			AIGroupReset(group_entry);
			MEM32(esi + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
			return;
		}
		esi++;
		eax += 0xB0u;
	} while ((int32_t)eax < 0x274F7C);
	esi = 0xFFFFFFFFu;
	entity_ai = ai;
	if (entity_ai == 0u || (int32_t)esi < 0 || (int32_t)esi >= 0x26)
		return;
	esi = esi * 0xB0u;
	eax = esi + AIGroups_VA;
	group_entry = eax;
	EntityAI_group(entity_ai) = eax;
	AIGroupReset(group_entry);
	MEM32(esi + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
}

/* Compares the floats at two pointers for crt_qsort: -1, 0 or 1. */
uint32_t FloatCompare(uint32_t first, uint32_t second)
{
	uint32_t eax = 0, first_2 = 0, second_2 = 0;

	first_2 = first;
	if (first_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	second_2 = second;
	if (second_2 == 0u || FLOAT_AT(first_2) == FLOAT_AT(second_2))
	{
		eax = 0u;
		return eax;
	}
	if (FLOAT_AT(first_2) < FLOAT_AT(second_2))
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	if (!(FLOAT_AT(first_2) > FLOAT_AT(second_2)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Sets the group's formation from the AI's: 2 wedge, 3 column, 4 block, 6 inverted wedge, each with its
   place_function; 1 the flocking, with none; anything else none. */
void AIGroupSetFormation(uint32_t group, uint32_t ai)
{
	uint32_t ai_group = 0, ecx = 0, edx = 0, entity_ai = 0;

	ai_group = group;
	edx = 0u;
	if (ai_group == 0u)
		return;
	entity_ai = ai;
	if (entity_ai == edx)
		return;
	ecx = EntityAI_formation(entity_ai) - 1u;
	if (ecx > 5u)
	{
		AIGroup_formation(ai_group) = edx;
		AIGroup_place_function(ai_group) = edx;
		return;
	}
	switch (ecx)
	{
	case 0:
		AIGroup_formation(ai_group) = 1;
		AIGroup_place_function(ai_group) = edx;
		return;
	case 1:
		AIGroup_formation(ai_group) = 2;
		AIGroup_place_function(ai_group) = 0xF6320u;
		return;
	case 2:
		AIGroup_formation(ai_group) = 3;
		AIGroup_place_function(ai_group) = 0xF6350u;
		return;
	case 3:
		AIGroup_formation(ai_group) = 4;
		AIGroup_place_function(ai_group) = 0xF6380u;
		return;
	case 5:
		AIGroup_formation(ai_group) = 6;
		AIGroup_place_function(ai_group) = 0xF63B0u;
		return;
	case 4:
		AIGroup_formation(ai_group) = edx;
		AIGroup_place_function(ai_group) = edx;
		return;
	}
}

/* Empties the slot of the follower whose entity is owner_handle. */
void AIGroupRemoveMemberByHandle(uint32_t group, uint32_t owner_handle)
{
	uint32_t ai_group = 0, cursor = 0, eax = 0, ebx = 0, edx = 0, owner_handle_2 = 0;

	ai_group = group;
	ebx = 0u;
	if (ai_group == 0u)
		return;
	eax = 0u;
	edx = ai_group + 8u;
	do
	{
		if (MEM32(edx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			break;
		}
		eax++;
		edx += 4u;
	} while ((int32_t)eax < 0x14);
	eax = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)eax >= 0x14)
		return;
	edx = ai_group + eax * 4u + 8u;
	while (MEM32(edx) == 0u)
	{
		eax++;
		edx += 4u;
		if ((int32_t)eax >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group) = eax;
	eax = MEM32(ai_group + eax * 4u + 8u);
	if (eax == 0u)
		return;
	owner_handle_2 = owner_handle;
	do
	{
		if (ebx != 0u)
			break;
		if (MEM32(eax + 0x44u) == owner_handle_2)
		{
			cursor = AIGroup_cursor(ai_group);
			ebx = 1u;
			if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
			{
				MEM32(ai_group + cursor * 4u + 8u) = 0u;
				AIGroup_count(ai_group)--;
			}
		}
		eax = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)eax >= 0x14)
			break;
		edx = ai_group + eax * 4u + 8u;
		while (MEM32(edx) == 0u)
		{
			eax++;
			edx += 4u;
			if ((int32_t)eax >= 0x14)
				return;
		}
		AIGroup_cursor(ai_group) = eax;
		eax = MEM32(ai_group + eax * 4u + 8u);
	} while (eax != 0u);
}

/* Takes each follower of the group out and puts it back, so that they fill the lowest slots; AIGroupJoin
   calls it before adding another. */
void AIGroupRebuild(uint32_t member, uint32_t group)
{
	uint32_t ai_group = 0, ai_group_2 = 0, ebp = 0, edi = 0, esi = 0, member_2 = 0;

	if (member != 0u)
	{
		ai_group = group;
		if (ai_group != 0u)
		{
			esi = 1u;
			if (AIGroup_count(ai_group) <= 1)
				return;
			ebp = ai_group + 0xCu;
			do
			{
				if ((int32_t)esi >= 0 && (int32_t)esi < 0x14)
				{
					AIGroup_cursor(ai_group) = esi;
					edi = MEM32(ebp);
					if (edi != 0u)
					{
						member_2 = edi;
						ai_group_2 = ai_group;
						AIGroupRemoveMember(ai_group_2, member_2);
						member_2 = edi;
						ai_group_2 = ai_group;
						AIGroupJoin(ai_group_2, member_2);
					}
				}
				ebp += 4u;
				esi++;
			} while ((int32_t)esi < AIGroup_count(ai_group));
		}
	}
}

/* Empties the AI's group, gives its record back and leaves the AI without one. */
uint32_t AIGroupDestroy(uint32_t eax, uint32_t ai)
{
	uint32_t ai_group = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_group(entity_ai);
		if (eax != 0u)
		{
			ai_group = eax;
			AIGroupClear(eax, ai_group);
			eax = EntityAI_group(entity_ai);
			if (eax != 0u)
			{
				ai_group = eax;
				eax = AIGroupReset(ai_group);
				EntityAI_group(entity_ai) = 0u;
			}
		}
	}
	return eax;
}

/* Puts the AI member into ai_group: its own record stops leading and takes that group as parent, and it
   may no longer ask for states of its own. */
void AIGroupJoin(uint32_t ai_group, uint32_t member)
{
	uint32_t ai_group_2 = 0, eax = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, group = 0, group_2 = 0, group_3 = 0;

	entity_ai = member;
	if (entity_ai == 0u)
		return;
	ai_group_2 = ai_group;
	group = ai_group_2;
	entity_ai_3 = entity_ai;
	AIGroupRebuild(entity_ai_3, group);
	entity_ai_2 = entity_ai;
	group_2 = ai_group_2;
	eax = AIGroupAddMember(group_2, entity_ai_2);
	group_3 = EntityAI_group(entity_ai);
	if (eax != 0u && group_3 != 0u)
	{
		AIGroup_leads(group_3) = 0;
		AIGroup_parent(group_3) = ai_group_2;
	}
	EntityAI_state_flags(entity_ai) |= 0x80u;
}

/* A leader's update in place of its own: with nothing noticed, it attacks the target of the first member
   that has one; its role handler runs, the followers get targets and its state, and every 660 ms they
   are placed (formation 1 flocks them, the others put each at an offset from the leader) unless a member
   has broken the group up (state 2). Then the followers' role handlers run. */
void AIGroupUpdate(uint32_t group_record)
{
	uint32_t ai = 0, ai_group = 0, ai_group_2 = 0, ai_group_3 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, entity_record = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, member = 0, next_state = 0, object = 0, offset = 0, place_function = 0, position = 0, radius_scale = 0, speed = 0, state = 0, target_handle = 0, target_handle_2 = 0, use_point = 0;
	uint32_t saved_ebp = 0, saved_eax_2 = 0, saved_eax = 0, saved_group_record = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	saved_group_record = group_record;
	ai_group = group_record;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u)
		return;
	eax = 0u;
	ecx = ai_group + 8u;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = eax;
			eax = MEM32(ai_group + eax * 4u + 8u);
			break;
		}
		ecx += 4u;
		eax++;
		if ((int32_t)eax >= 0x14)
		{
			eax = 0u;
			break;
		}
	}
	ai = eax;
	saved_eax = eax;
	eax = AIGetStateCategory(ai);
	if (eax != 2u)
	{
		ebp = 1u;
		edi = ai_group + 0xCu;
		do
		{
			esi = MEM32(edi);
			if (esi != 0u)
			{
				ai = esi;
				eax = AIGetStateCategory(ai);
				if (eax == 2u || MEM32(esi + 0xBCu) != 0u)
				{
					handle = MEM32(esi + 0xBCu);
					ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
					if (eax == 0u)
						break;
					esi = MEM32(esi + 0xBCu);
					if (esi == 0u)
						break;
					target_handle_2 = esi;
					esi = saved_eax;
					object = esi;
					AISetTarget(object, target_handle_2);
					next_state = 3u;
					ai = esi;
					AIRequestState(eax, ai, next_state);
					break;
				}
			}
			edi += 4u;
			ebp++;
		} while ((int32_t)ebp < 0x14);
	}
	edx = 1u;
	eax = ai_group + 0xCu;
	esi = 0x80000u;
	for (;;)
	{
		ecx = MEM32(eax);
		if (ecx == 0u || (MEM32(ecx + 4u) & esi) == 0u)
		{
			eax += 4u;
			edx++;
			if ((int32_t)edx < 0x14)
				continue;
			AIGroup_state(ai_group) = 1;
			break;
		}
		AIGroup_state(ai_group) = 2;
		break;
	}
	ebp = saved_eax;
	MEM32(ebp + 4u) = MEM32(ebp + 4u) & ~1u;
	if ((uint32_t)AIGroup_mode(ai_group) != 0u)
	{
		eax = MEM32(ebp + 0x2A8u);
		if ((int32_t)eax > 0 && (int32_t)eax < 8)
		{
			eax = MEM32(ai_group + eax * 4u + 0x7Cu);
			if (eax != 0u)
			{
				arg1 = ebp;
				ai_group_2 = ai_group;
				x86_icall(eax, 0x0009DE54u, 0x0009DE56u, 2, ai_group_2, arg1);
				eax = MEM32(ebp + 0x44u);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				entity = eax;
				ai = ebp;
				AIAnswerStateRequest(ai, entity);
			}
		}
	}
	ai_group_2 = ai_group;
	AIGroupSetMemberTargets(ai_group_2);
	esi = ai_group + 0xCu;
	edi = 0x13u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			member = eax;
			ai_group_2 = ai_group;
			AIGroupCopyLeaderState(ai_group_2, member);
		}
		t1 = edi;
		edi = t1 - 1u;
		esi += 4u;
	} while (t1 != 1u);
	state = AIGroup_state(ai_group);
	if (state != 1u)
	{
		if (state == 2u)
		{
			eax = 1u;
			if (AIGroup_count(ai_group) > 1)
			{
				edx = ai_group + 0xCu;
				do
				{
					if ((int32_t)eax >= 0 && (int32_t)eax < 0x14)
					{
						AIGroup_cursor(ai_group) = eax;
						ecx = MEM32(edx);
						if (ecx != 0u)
							MEM32(ecx + 4u) = MEM32(ecx + 4u) & ~1u;
					}
					edx += 4u;
					eax++;
				} while ((int32_t)eax < AIGroup_count(ai_group));
			}
		}
	}
	else
	{
		eax = TimedEventsTime;
		if (MEM32(ebp + 0x2B8u) + 0x294u < eax)
		{
			MEM32(ebp + 0x2B8u) = eax;
			eax = AIGroup_formation(ai_group) - 1u;
			if (eax <= 5u)
			{
				switch (eax)
				{
				case 0:
					ebp = MEM32(ebp + 0x44u);
					if (ebp != GameObjectLastHandle)
					{
						handle = ebp;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					}
					else
						eax = GameObjectLastObject;
					edx = ai_group + 0xCu;
					esi = 0x13u;
					edi = 1u;
					do
					{
						ecx = MEM32(edx);
						if (ecx != 0u)
							MEM32(ecx + 4u) = MEM32(ecx + 4u) | edi;
						t2 = esi;
						esi = t2 - 1u;
						edx += 4u;
					} while (t2 != 1u);
					if (eax == 0u || MEM32(eax + 0xA0u) != 0u)
					{
						ai_group_2 = ai_group;
						ai_group = AIGroupSpreadMembers(ai_group, ebp, esi, edi, ai_group_2);
						esi = ai_group + 0xCu;
						edi = 0x13u;
						do
						{
							eax = MEM32(esi);
							if (eax != 0u && (MEM8(eax + 4u) & 0x10u) == 0u)
							{
								eax = MEM32(eax + 0x44u);
								if (eax != GameObjectLastHandle)
								{
									handle = eax;
									GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
								}
								else
									eax = GameObjectLastObject;
								ecx = MEM32(esi);
								radius_scale = 0x40800000u;
								speed = 0x3F800000u;
								position = ecx + 0x58u;
								entity = eax;
								entity_handle = MEM32(ecx + 0x44u);
								EntityStartMoveToPoint(entity_handle, entity, position, speed, radius_scale);
							}
							t3 = edi;
							edi = t3 - 1u;
							esi += 4u;
						} while (t3 != 1u);
					}
					else
					{
						esi = ai_group + 0xCu;
						edi = 0x13u;
						do
						{
							eax = MEM32(esi);
							if (eax != 0u)
							{
								eax = MEM32(eax + 0x44u);
								if (eax != GameObjectLastHandle)
								{
									handle = eax;
									GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
								}
								else
									eax = GameObjectLastObject;
								if (MEM32(eax + 0xA0u) != 0u)
								{
									eax = MEM32(MEM32(esi) + 0x44u);
									if (eax != GameObjectLastHandle)
									{
										handle = eax;
										GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
									}
									ai = MEM32(esi);
									AIActionStop(eax, ai);
								}
							}
							t4 = edi;
							edi = t4 - 1u;
							esi += 4u;
						} while (t4 != 1u);
					}
					break;
				case 1:
				case 2:
				case 3:
				case 5:
					ai_group_3 = saved_group_record;
					eax = ai_group_3 + 0xCu;
					ebx = 1u;
					ebp = 0u;
					saved_eax_2 = eax;
					do
					{
						esi = MEM32(eax);
						if (esi != 0u)
						{
							MEM32(esi + 4u) = MEM32(esi + 4u) | 1u;
							place_function = AIGroup_place_function(ai_group_3);
							if (place_function != 0u)
							{
								arg2 = ebp;
								arg1 = ebx;
								ai_group_2 = ai_group_3;
								x86_icall(place_function, 0x0009E02Eu, 0x0009E030u, 3, ai_group_2, arg1, arg2);
								ebp++;
								saved_ebp = ebp;
								if ((MEM8(esi + 4u) & 0x10u) == 0u)
								{
									eax = MEM32(esi + 0x44u);
									if (eax != GameObjectLastHandle)
									{
										handle = eax;
										GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
										ebp = eax;
									}
									else
										ebp = GameObjectLastObject;
									eax = MEM32(esi + 0x18u);
									ecx = MEM32(esi + 0x44u);
									MEM32(esi + 0x1Cu) = MEM32(esi + 0x1Cu) | 0x10u;
									use_point = 1u;
									edi = esi + 0x58u;
									position = edi;
									entity = ebp;
									target_handle = ecx;
									MEM32(esi + 0x18u) = eax | 0x1078u;
									EntityReplaceTurnSteering(eax, target_handle, entity, position, use_point);
									offset = edi;
									followed_handle = MEM32(saved_eax + 0x44u);
									entity_record = ebp;
									entity_handle = MEM32(esi + 0x44u);
									EntityReplaceFollowAtOffsetSteering(entity_handle, entity_record, followed_handle, offset);
									ebp = saved_ebp;
									ai_group_3 = saved_group_record;
								}
							}
						}
						eax = saved_eax_2 + 4u;
						ebx++;
						saved_eax_2 = eax;
					} while ((int32_t)ebx < 0x14);
					ai_group = saved_group_record;
					break;
				case 4:
					break;
				}
			}
		}
	}
	edi = 1u;
	if ((int32_t)MEM32(ai_group + 0x5Cu) <= 1)
		return;
	ebp = ai_group + 0xCu;
	do
	{
		if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
		{
			MEM32(ai_group + 0x58u) = edi;
			esi = MEM32(ebp);
			if (esi != 0u && MEM32(ai_group + 4u) != 0u)
			{
				eax = MEM32(esi + 0x2A8u);
				if ((int32_t)eax > 0 && (int32_t)eax < 8)
				{
					eax = MEM32(ai_group + eax * 4u + 0x7Cu);
					if (eax != 0u)
					{
						arg1 = esi;
						ai_group_2 = ai_group;
						x86_icall(eax, 0x0009E138u, 0x0009E13Au, 2, ai_group_2, arg1);
						eax = MEM32(esi + 0x44u);
						if (eax != GameObjectLastHandle)
						{
							handle = eax;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						}
						else
							eax = GameObjectLastObject;
						entity = eax;
						ai = esi;
						AIAnswerStateRequest(ai, entity);
					}
				}
			}
		}
		ebp += 4u;
		edi++;
	} while ((int32_t)edi < (int32_t)MEM32(ai_group + 0x5Cu));
}

/* Whether the AI's group record shows it following another group that is still in formation, so that it
   does not act on its own. */
uint32_t AIIsHeldByGroup(uint32_t group)
{
	uint32_t zero = 0;
	uint32_t ai_group = 0, eax = 0, parent = 0;

	ai_group = group;
	if (ai_group != 0u && (uint32_t)AIGroup_mode(ai_group) != 0u)
	{
		parent = AIGroup_parent(ai_group);
		if (parent == 0u || (uint32_t)AIGroup_state(parent) != 2u)
		{
			zero = (uint32_t)AIGroup_leads(ai_group) == 0u;
			eax = zero;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Reorders the group's slots by each member's distance from the one in the first slot, the empty ones
   last. */
uint32_t AIGroupSortNearestFirst(uint32_t edi, uint32_t group)
{
	uint32_t base = 0, compare = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, esi = 0, group_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, out = 0, size = 0;
	uint32_t stack_10C = 0, stack = 0, stack_114 = 0, saved_ebp = 0, saved_edi = 0, saved_group = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x108u;
	saved_group = group;
	group_2 = group;
	esi = 0u;
	if (group_2 == 0u)
	{
		g_esp = g_esp + 0x108u;
		return edi;
	}
	eax = g_esp + 0x18u;
	ecx = 0x14u;
	do
	{
		if (eax != esi)
		{
			MEM32(eax + 4u) = esi;
			MEM32(eax) = esi;
		}
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 8u;
	} while (t1 != 1u);
	ebp = group_2 + 8u;
	saved_edi = edi;
	edi_2 = MEM32(ebp);
	eax = MEM32(edi_2 + 0x44u);
	saved_ebp = ebp;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	out = g_esp + 0xCu;
	object = eax;
	EntityCopyPosition(object, out);
	do
	{
		ebx = MEM32(ebp);
		MEM32(g_esp + 0x1Cu + esi * 8u) = esi;
		if (ebx != 0u)
		{
			eax = MEM32(edi_2 + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			out = g_esp;
			object = eax;
			EntityCopyPosition(object, out);
			stack_10C = g_esp + 0xCu;
			stack = g_esp;
			ebx = stack;
			ecx = stack_10C;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			stack_114 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
			MEMF(g_esp + 0x18u + esi * 8u) = (float)x87_float(stack_114);
		}
		else
			MEM32(g_esp + 0x18u + esi * 8u) = 0x501502F9u;
		ebp += 4u;
		esi++;
	} while ((int32_t)esi < 0x14);
	compare = 0x9DAA0u;
	size = 8u;
	count = 0x14u;
	base = g_esp + 0x18u;
	x86_call(crt_qsort, 0x0009E348u, 4, base, count, size, compare);
	eax = 0u;
	do
	{
		MEM32(g_esp + 0xB8u + eax * 4u) = MEM32(saved_group + MEM32(g_esp + 0x1Cu + eax * 8u) * 4u + 8u);
		eax++;
	} while ((int32_t)eax < 0x14);
	x86_rep_movs32(saved_ebp, g_esp + 0xB8u, 0x14u);
	edi = saved_edi;
	g_esp = g_esp + 0x108u;
	return edi;
}

/* Meant to give the slot of the member nearest to the one in slot member; it measures that one against
   itself every time and so always gives 0, the leader's slot. */
uint32_t AIGroupFindNearestMember(uint32_t group, uint32_t reference_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, out = 0, reference_index_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = group;
	ebp = stack_200000;
	eax = 0xFFFFFFFFu;
	stack_28 = 0x501502F9u;
	stack_24 = 0xFFFFFFFFu;
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	reference_index_2 = reference_index;
	eax = MEM32(MEM32(ebp + reference_index_2 * 4u + 8u) + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	out = g_esp + 0xCu;
	object = eax;
	EntityCopyPosition(object, out);
	stack_200000 = 0u;
	do
	{
		if ((int32_t)reference_index_2 >= 0 && (int32_t)reference_index_2 < 0x14)
		{
			MEM32(ebp + 0x58u) = reference_index_2;
			esi = MEM32(ebp + reference_index_2 * 4u + 8u);
			if (esi != 0u)
			{
				eax = MEM32(esi + 0x44u);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				out = g_esp;
				object = eax;
				EntityCopyPosition(object, out);
				stack = g_esp + 0xCu;
				stack_1C = g_esp;
				ebx = stack_1C;
				ecx = stack;
				f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				stack_2C = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
				if (x87_float(stack_2C) < x87_float(stack_28))
				{
					stack_28 = stack_2C;
					stack_24 = stack_200000;
				}
			}
		}
		eax = stack_200000 + 1u;
		stack_200000 = eax;
	} while ((int32_t)eax < 0x14);
	eax = stack_24;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* For a group that takes in the AIs near it: drops the members that died, are of another kind or are
   beyond radius, takes in unheld AIs of the same side and kind within spacing, up to the leader's
   group_limit (ten at most), and gives out roles again. */
void AIGroupRefreshNearby(uint32_t ebx, uint32_t esi, uint32_t group, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t edi = *p_edi;
	bool L_09E5C2 = false, leave_loop = false;
	uint32_t a = 0, ai_group = 0, ai_number = 0, b = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi_2 = 0, group_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, member = 0, object = 0, out = 0, owner = 0, owner_2 = 0, pool = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = group;
	g_esp = g_esp - 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x34u);
	if (edi_2 == 0u || MEM32(edi_2 + 4u) == 0u || (int32_t)MEM32(edi_2 + 0x5Cu) <= 0)
	{
		edi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x2Cu;
		g_esp = g_esp + 8u;
		*p_edi = edi_2;
		return;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	group = MEM32(g_esp);
	entity_ai = AIGroupGetFirstMember(group);
	ecx = GameObjectLastHandle;
	entity_ai_2 = entity_ai;
	owner = EntityAI_owner(entity_ai_2);
	g_esp = g_esp + 4u;
	MEM32(g_esp + 0x18u) = entity_ai_2;
	if (owner != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = owner;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		esi_2 = GameObjectLastObject;
	owner_2 = EntityAI_owner(entity_ai_2);
	eax = g_esp + 0x30u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = owner_2;
	object = MEM32(g_esp + 4u);
	out = MEM32(g_esp + 8u);
	EntityCopyPosition(object, out);
	ebp = MEM32(MEM32(MEM32(esi_2) + 0xE8u));
	ecx = MEM32(esi_2 + 0x184u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	MEM32(g_esp + 0x30u) = ebp;
	MEM32(g_esp + 0x2Cu) = ecx;
	group = MEM32(g_esp);
	entity_ai = AIGroupGetNextMember(group);
	esi_2 = entity_ai;
	g_esp = g_esp + 0x10u;
	if (esi_2 != 0u)
	{
		for (;;)
		{
			leave_loop = false;
			do
			{
				L_09E5C2 = false;
				eax = MEM32(esi_2 + 0x44u);
				if (eax != GameObjectLastHandle)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					handle = MEM32(g_esp);
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					ebx_2 = eax;
					g_esp = g_esp + 4u;
				}
				else
					ebx_2 = GameObjectLastObject;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(esi_2 + 0x44u);
				handle = MEM32(g_esp);
				ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
				if (eax != 0u)
				{
					if (MEM32(MEM32(MEM32(ebx_2) + 0xE8u)) != ebp)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = esi_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edi_2;
						group = MEM32(g_esp);
						member = MEM32(g_esp + 4u);
						AIGroupRemoveMember(group, member);
						g_esp = g_esp + 8u;
					}
					else
					{
						eax = MEM32(esi_2 + 0x44u);
						edx = g_esp + 0x24u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = edx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebx_2;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = eax;
						object = MEM32(g_esp + 4u);
						out = MEM32(g_esp + 8u);
						EntityCopyPosition(object, out);
						ecx = g_esp + 0x30u;
						edx = g_esp + 0x3Cu;
						g_esp = g_esp + 0xCu;
						MEM32(g_esp + 0x40u) = ecx;
						MEM32(g_esp + 0x10u) = edx;
						ebx_2 = MEM32(g_esp + 0x10u);
						ecx = MEM32(g_esp + 0x40u);
						f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
						f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
						f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(g_esp + 0x14u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
						if (FLOAT_AT(g_esp + 0x14u) >= FLOAT_AT(edi_2 + 0x74u))
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edi_2;
							group = MEM32(g_esp);
							member = MEM32(g_esp + 4u);
							AIGroupRemoveMember(group, member);
							g_esp = g_esp + 8u;
						}
					}
				}
				else
				{
					eax = MEM32(edi_2 + 0x58u);
					if ((int32_t)eax >= 0 && (int32_t)eax < 0x14)
					{
						MEM32(edi_2 + eax * 4u + 8u) = 0u;
						MEM32(edi_2 + 0x5Cu) = MEM32(edi_2 + 0x5Cu) - 1u;
					}
				}
				eax = MEM32(edi_2 + 0x58u) + 1u;
				if ((int32_t)eax >= 0x14)
				{
					leave_loop = true;
					break;
				}
				ecx = edi_2 + eax * 4u + 8u;
				do
				{
					if (MEM32(ecx) != 0u)
					{
						MEM32(edi_2 + 0x58u) = eax;
						esi_2 = MEM32(edi_2 + eax * 4u + 8u);
						if (esi_2 == 0u)
							break;
						L_09E5C2 = true;
					}
					if (L_09E5C2)
						break;
					ecx += 4u;
					eax++;
				} while ((int32_t)eax < 0x14);
			} while (L_09E5C2);
			if (leave_loop)
				break;
			break;
		}
	}
	ebp = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	do
	{
		if (EntityAICount <= (int32_t)ebp)
			break;
		ecx = MEM32(edi_2 + 0x5Cu);
		if ((int32_t)ecx >= 0xA)
			break;
		ebx_2 = MEM32(g_esp + 0x18u);
		eax = MEM32(ebx_2 + 0x2Cu);
		if ((int32_t)eax >= 0xA)
			eax = 0xAu;
		if ((int32_t)eax <= (int32_t)ecx)
			break;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = EntityAIs_VA;
		pool = MEM32(g_esp);
		ai_number = MEM32(g_esp + 4u);
		EntityAIPoolGet(pool, ai_number, &entity_ai, &ignored);
		entity_ai_3 = entity_ai;
		g_esp = g_esp + 8u;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = owner;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			MEM32(g_esp + 0x40u) = eax;
			if (eax != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = EntityAI_owner(entity_ai_3);
				handle = MEM32(g_esp);
				ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
				g_esp = g_esp + 4u;
				if (eax != 0u && (uint32_t)EntityAI_pool_index(entity_ai_3) != MEM32(ebx_2 + 0x4Cu))
				{
					ebx_2 = MEM32(ebx_2 + 0x2Cu);
					if (EntityAI_group_limit(entity_ai_3) < (int32_t)ebx_2)
					{
						group_2 = EntityAI_group(entity_ai_3);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = group_2;
						group = MEM32(g_esp);
						eax = AIIsHeldByGroup(group);
						g_esp = g_esp + 4u;
						if (eax == 0u)
						{
							ecx = MEM32(g_esp + 0x40u);
							if (MEM32(g_esp + 0x1Cu) == MEM32(ecx + 0x184u) && MEM32(g_esp + 0x20u) == MEM32(MEM32(MEM32(ecx) + 0xE8u)) && (uint32_t)AIGroup_leads(group_2) != 0u)
							{
								eax = ebx_2;
								if ((int32_t)ebx_2 >= 0xA)
									eax = 0xAu;
								if ((int32_t)(AIGroup_count(group_2) + MEM32(edi_2 + 0x5Cu)) <= (int32_t)eax)
								{
									eax = g_esp + 0x24u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = EntityAI_owner(entity_ai_3);
									object = MEM32(g_esp + 4u);
									out = MEM32(g_esp + 8u);
									EntityCopyPosition(object, out);
									edx = g_esp + 0x30u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = edx;
									eax = g_esp + 0x40u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									a = MEM32(g_esp);
									b = MEM32(g_esp + 4u);
									f0_2 = VectorDistance(a, b);
									g_esp = g_esp + 0x14u;
									if (f0_2 < FLOAT_AT(edi_2 + 0x70u))
									{
										g_esp = g_esp - 4u;
										MEM32(g_esp) = entity_ai_3;
										g_esp = g_esp - 4u;
										MEM32(g_esp) = edi_2;
										ai_group = MEM32(g_esp);
										member = MEM32(g_esp + 4u);
										AIGroupJoin(ai_group, member);
										g_esp = g_esp + 8u;
									}
								}
							}
						}
						ebp = MEM32(g_esp + 0x10u);
					}
				}
			}
		}
		ebp++;
		MEM32(g_esp + 0x10u) = ebp;
	} while ((int32_t)ebp < 0x14);
	eax = MEM32(edi_2 + 0x78u);
	g_esp = g_esp + 4u;
	*p_ebp = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	if (eax != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		x86_icall(eax, 0x0009E7FDu, 0x0009E7FFu, 0);
		g_esp = g_esp + 4u;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x2Cu;
	g_esp = g_esp + 8u;
	*p_edi = edi_2;
}

/* For a group made by group_id: drops the members with another one, takes in the unheld AIs of the
   leader's side that have it, up to group_limit (ten at most), and gives out roles again. */
void AIGroupRefreshByGroupId(uint32_t group)
{
	bool L_09E880 = false, leave_loop = false;
	uint32_t ai_group = 0, ai_number = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, entity_ai_4 = 0, entity_ai_5 = 0, entity_ai_6 = 0, entity_handle = 0, esi = 0, group_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, owner = 0, owner_2 = 0, pool = 0;
	uint32_t stack = 0, stack_8 = 0, stack_200000 = 0;

	stack_200000 = group;
	entity_ai = stack_200000;
	ebp = 0u;
	if (entity_ai == 0u || EntityAI_state_flags(entity_ai) == ebp || (int32_t)EntityAI_destination_BITS(entity_ai)[1] <= (int32_t)ebp)
		return;
	entity_ai_2 = entity_ai;
	entity_ai_3 = AIGroupGetFirstMember(entity_ai_2);
	entity_ai_4 = entity_ai_3;
	owner_2 = EntityAI_owner(entity_ai_4);
	stack_200000 = entity_ai_4;
	if (owner_2 != GameObjectLastHandle)
	{
		entity_handle = owner_2;
		GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
	}
	else
		entity_2 = GameObjectLastObject;
	entity_ai_2 = entity_ai;
	stack = Entity_side(entity_2);
	entity_ai_3 = AIGroupGetNextMember(entity_ai_2);
	esi = entity_ai_3;
	if (esi != ebp)
	{
		for (;;)
		{
			leave_loop = false;
			do
			{
				L_09E880 = false;
				eax = MEM32(esi + 0x44u);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &ignored_3, &ignored, &ignored_2);
				}
				handle = MEM32(esi + 0x44u);
				ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
				if (eax == 0u)
				{
					eax = EntityAI_destination_BITS(entity_ai)[0];
					if ((int32_t)ebp <= (int32_t)eax && (int32_t)eax < 0x14)
					{
						MEM32(entity_ai + eax * 4u + 8u) = ebp;
						EntityAI_destination_BITS(entity_ai)[1]--;
					}
				}
				if (MEM32(esi + 0x2E4u) != (uint32_t)EntityAI_group_id(entity_ai_4))
				{
					member = esi;
					entity_ai_2 = entity_ai;
					AIGroupRemoveMember(entity_ai_2, member);
				}
				eax = EntityAI_destination_BITS(entity_ai)[0] + 1u;
				if ((int32_t)eax >= 0x14)
				{
					leave_loop = true;
					break;
				}
				ecx = entity_ai + eax * 4u + 8u;
				do
				{
					if (MEM32(ecx) != ebp)
					{
						EntityAI_destination_BITS(entity_ai)[0] = eax;
						esi = MEM32(entity_ai + eax * 4u + 8u);
						if (esi == ebp)
							break;
						L_09E880 = true;
					}
					if (L_09E880)
						break;
					ecx += 4u;
					eax++;
				} while ((int32_t)eax < 0x14);
			} while (L_09E880);
			if (leave_loop)
				break;
			break;
		}
	}
	edx = 0u;
	stack_8 = 0u;
	do
	{
		if (EntityAICount <= (int32_t)edx)
			break;
		ecx = EntityAI_destination_BITS(entity_ai)[1];
		if ((int32_t)ecx >= 0xA)
			break;
		eax = EntityAI_group_limit(entity_ai_4);
		if ((int32_t)eax >= 0xA)
			eax = 0xAu;
		if ((int32_t)eax <= (int32_t)ecx)
			break;
		ai_number = edx;
		pool = EntityAIs_VA;
		EntityAIPoolGet(pool, ai_number, &entity_ai_3, &ignored);
		entity_ai_5 = entity_ai_3;
		if (entity_ai_5 != 0u)
		{
			owner_2 = EntityAI_owner(entity_ai_5);
			if (owner_2 != GameObjectLastHandle)
			{
				entity_handle = owner_2;
				GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
				entity = entity_2;
			}
			else
				entity = GameObjectLastObject;
			if (entity != 0u)
			{
				owner = EntityAI_owner(entity_ai_5);
				ObjectHandleIsAlive(owner, &eax, &ignored, &ignored_2);
				if (eax != 0u && (uint32_t)EntityAI_pool_index(entity_ai_5) != (uint32_t)EntityAI_pool_index(entity_ai_4))
				{
					ebx = EntityAI_group_limit(entity_ai_4);
					if (EntityAI_group_limit(entity_ai_5) < (int32_t)ebx && stack == (uint32_t)Entity_side(entity))
					{
						group_2 = EntityAI_group(entity_ai_5);
						ai_group = group_2;
						eax = AIIsHeldByGroup(ai_group);
						if (eax == 0u)
						{
							if ((int32_t)ebx >= 0xA)
								ebx = 0xAu;
							if ((int32_t)(AIGroup_count(group_2) + EntityAI_destination_BITS(entity_ai)[1]) <= (int32_t)ebx && (uint32_t)EntityAI_group_id(entity_ai_5) == MEM32(stack_200000 + 0x2E4u))
							{
								entity_ai_6 = entity_ai_5;
								entity_ai_2 = entity_ai;
								AIGroupJoin(entity_ai_2, entity_ai_6);
							}
						}
					}
					entity_ai_4 = stack_200000;
				}
			}
		}
		edx = stack_8 + 1u;
		stack_8 = edx;
	} while ((int32_t)edx < 0x14);
	eax = EntityAI_assigned_target_position_BITS(entity_ai)[1];
	if (eax != 0u)
	{
		entity_ai_2 = entity_ai;
		x86_icall(eax, 0x0009E9F6u, 0x0009E9F8u, 1, entity_ai_2);
	}
}

/* Renews a leader's members, unless held by another group: by nearness when its group_refresh is 0, by
   group_id when 1. */
void AIGroupRefresh(uint32_t ebx, uint32_t group, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t ai_group = 0, ai_group_2 = 0, eax = 0, entity_ai = 0, group_refresh = 0;

	ai_group = group;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u || AIGroup_count(ai_group) <= 0)
		return;
	ai_group_2 = ai_group;
	eax = AIIsHeldByGroup(ai_group_2);
	if (eax != 0u)
		return;
	ai_group_2 = ai_group;
	entity_ai = AIGroupGetFirstMember(ai_group_2);
	group_refresh = EntityAI_group_refresh(entity_ai);
	if (group_refresh == 0u)
	{
		ai_group_2 = ai_group;
		AIGroupRefreshNearby(ebx, ai_group, ai_group_2, p_ebp, p_edi);
		return;
	}
	if (group_refresh != 1u)
		return;
	ai_group_2 = ai_group;
	AIGroupRefreshByGroupId(ai_group_2);
}

/* Sets a group up in mode 1 around the AI: handlers for roles 1, 3 and 6, the AI joined as leader and
   free to ask for states, roles given out. */
void AIGroupInitPrimary(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, ai_group_2 = 0, entity_ai = 0, entity_ai_2 = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		entity_ai = member;
		entity_ai_2 = entity_ai;
		ai_group_2 = ai_group;
		AIGroup_role_handlers(ai_group)[1] = 0x9E1C0u;
		AIGroup_role_handlers(ai_group)[3] = 0x9D9F0u;
		AIGroup_role_handlers(ai_group)[6] = 0x9D9F0u;
		AIGroup_assign_roles(ai_group) = 0x9D6F0u;
		AIGroup_mode(ai_group) = 1;
		AIGroupJoin(ai_group_2, entity_ai_2);
		ai_group_2 = ai_group;
		EntityAI_state_flags(entity_ai) &= ~0x80u;
		AIGroupAssignRoles(ai_group_2);
	}
}

/* Sets a group up in mode 2 around the AI: handlers for roles 1 and 7, the AI joined as leader and free
   to ask for states, roles given out. */
void AIGroupInitSecondary(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, ai_group_2 = 0, entity_ai = 0, entity_ai_2 = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		entity_ai = member;
		entity_ai_2 = entity_ai;
		ai_group_2 = ai_group;
		AIGroup_role_handlers(ai_group)[1] = 0x9E1C0u;
		AIGroup_role_handlers(ai_group)[7] = 0x9D9F0u;
		AIGroup_assign_roles(ai_group) = 0x9D880u;
		AIGroup_mode(ai_group) = 2;
		AIGroupJoin(ai_group_2, entity_ai_2);
		ai_group_2 = ai_group;
		EntityAI_state_flags(entity_ai) &= ~0x80u;
		AIGroupAssignRolesSecondary(ai_group_2);
	}
}

/* Gives the AI a group record and, when its group_mode is 1 or 2, sets the group up for that mode with
   its formation and group_spacing. */
void AIGroupCreate(uint32_t ai)
{
	uint32_t ai_group = 0, eax = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, group = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	entity_ai = ai;
	entity_ai_2 = entity_ai;
	AIGroupAllocate(entity_ai_2);
	group = EntityAI_group(entity_ai);
	if (group == 0u)
		return;
	t1 = EntityAI_group_mode(entity_ai);
	eax = t1 - 1u;
	if (t1 == 1u)
	{
		entity_ai_3 = entity_ai;
		ai_group = group;
		AIGroupInitPrimary(ai_group, entity_ai_3);
	}
	else
	{
		if (eax != 1u)
			return;
		entity_ai_3 = entity_ai;
		ai_group = group;
		AIGroupInitSecondary(ai_group, entity_ai_3);
	}
	entity_ai_3 = entity_ai;
	ai_group = group;
	AIGroupSetFormation(ai_group, entity_ai_3);
	if (AIGroup_count(group) >= 1)
	{
		f0 = (double)(int32_t)EntityAI_group_spacing(entity_ai);
		AIGroup_leads(group) = 1;
		AIGroup_spacing(group) = (float)f0;
	}
	AIGroup_radius_BITS(group) = 0x47435000u;
}

/* Rolls whether an AI that has its target fires: a chance in 100 of 35, 45, 75, 85 or 100 at skills 1 to
   5 (25 otherwise), 10 less on easy and 10 more on hard for an AI of team -1. */
uint32_t AIRollSkillChance(uint32_t ai)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, edx = 0, entity_ai = 0, esi = 0, ignored = 0;
	uint32_t t1 = 0, t2 = 0;

	entity_ai = ai;
	esi = 0u;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	x86_call(vcRandom_entry, 0x000A57D6u, 0);
	eax = g_eax;
	ignored = g_ecx;
	edx = x86_urem64(0u, eax, 0x64u);
	if ((uint32_t)EntityAI_team(entity_ai) == 0xFFFFFFFFu)
	{
		t1 = Difficulty;
		eax = t1;
		if (t1 == 0u)
			esi = 0xFFFFFFF6u;
		else
		{
			t2 = eax;
			eax = t2 - 1u;
			if (t2 == 1u)
				esi = 0u;
			else if (eax == 1u)
				esi = 0xAu;
		}
	}
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		esi += 0x19u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	}
	switch (eax)
	{
	case 0:
		esi += 0x23u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	case 1:
		esi += 0x2Du;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	case 2:
		esi += 0x4Bu;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	case 3:
		esi += 0x55u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	case 4:
		esi += 0x64u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	}
	unreachable();
}

/* A random wait in ms by the AI's skill, shorter the higher it is: 1500 to 2699 at skill 1, 800 to 1599,
   400 to 799, 200 to 399, 50 to 149 at skill 5, 400 to 799 otherwise; 1 without an AI. */
double AIRandomDelayBySkill(uint32_t ai)
{
	uint32_t eax = 0, edx = 0, entity_ai = 0, ignored = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	entity_ai = stack;
	if (entity_ai == 0u)
	{
		f0 = 1.0;
		return f0;
	}
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		x86_call(vcRandom_entry, 0x000A5A12u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x190u) + 0x190u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	}
	switch (eax)
	{
	case 0:
		x86_call(vcRandom_entry, 0x000A5988u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x4B0u) + 0x5DCu;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 1:
		x86_call(vcRandom_entry, 0x000A59A9u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x320u) + 0x320u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 2:
		x86_call(vcRandom_entry, 0x000A59C3u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x190u) + 0x190u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 3:
		x86_call(vcRandom_entry, 0x000A59DDu, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0xC8u) + 0xC8u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 4:
		x86_call(vcRandom_entry, 0x000A59F7u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x64u) + 0x32u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	}
	unreachable();
}

/* Scales a steering's input by the AI's skill: 0.8 at skill 1, 0.85, 0.9, 0.95, and unchanged at 5 or
   any other; 0 without an AI. */
double AIScaleBySkill(uint32_t ai, uint32_t amount)
{
	uint32_t eax = 0, entity_ai = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		f0 = x87_float(amount);
		return f0;
	}
	switch (eax)
	{
	case 0:
		f0 = x87_round(x87_float(amount) * 0.8f);
		return f0;
	case 1:
		f0 = x87_round(x87_float(amount) * 0.85f);
		return f0;
	case 2:
		f0 = x87_round(x87_float(amount) * 0.9f);
		return f0;
	case 3:
		f0 = x87_round(x87_float(amount) * 0.95f);
		return f0;
	case 4:
		f0 = x87_float(amount);
		return f0;
	}
	unreachable();
}

/* How long, in ms, a LookAroundSteering holds still before its next move, at random by the AI's skill:
   3500 to 4999 at skill 1, 3000 to 3799, 2400 to 3199, 1800 to 2599, and 1200 to 1599 at skill 5; 0
   without an AI or a skill of 1 to 5. */
double AIRandomLookPauseBySkill(uint32_t ai)
{
	uint32_t eax = 0, edx = 0, entity_ai = 0, ignored = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	entity_ai = stack;
	if (entity_ai == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		f0 = 0.0f;
		return f0;
	}
	switch (eax)
	{
	case 0:
		x86_call(vcRandom_entry, 0x000A5AE5u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x5DCu) + 0xDACu;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 1:
		x86_call(vcRandom_entry, 0x000A5B10u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x320u) + 0xBB8u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 2:
		x86_call(vcRandom_entry, 0x000A5B3Bu, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x320u) + 0x960u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 3:
		x86_call(vcRandom_entry, 0x000A5B62u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x320u) + 0x708u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 4:
		x86_call(vcRandom_entry, 0x000A5B89u, 0);
		eax = g_eax;
		ignored = g_ecx;
		edx = x86_urem64(0u, eax, 0x190u) + 0x4B0u;
		stack = edx;
		f0 = (double)(int32_t)stack;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	}
	unreachable();
}

/* The most strikes an AI calls, by its skill: 1 at skills 1 and 2, 4 at 4, 100000 at 5, else 2; 0
   without an AI. */
uint32_t AIGetStrikeLimitBySkill(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		eax = 2u;
		return eax;
	}
	switch (eax)
	{
	case 0:
	case 1:
		eax = 1u;
		return eax;
	case 3:
		eax = 4u;
		return eax;
	case 4:
		eax = 0x186A0u;
		return eax;
	case 2:
		eax = 2u;
		return eax;
	}
	unreachable();
}

/* The AI's skill, 0 without an AI. */
uint32_t TypeIndexGet(uint32_t ai)
{
	uint32_t entity_ai = 0, skill = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		skill = EntityAI_skill(entity_ai);
		return skill;
	}
	return entity_ai;
}

/* Sets the AI's aim_scatter from its skill (AISkillAimScatter: 40, 25, 15, 9 and 0.01 at skills 1 to 5,
   55 otherwise); for team -1, 15 more on easy and 10 less on hard, never below 0. */
void AISetAimScatterFromSkill(uint32_t ai)
{
	uint32_t eax = 0, edx = 0, entity_ai = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	entity_ai = ai;
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		edx = AimScatterBySkill_unskilled_BITS(AISkillAimScatter_VA);
		EntityAI_aim_scatter_BITS(entity_ai) = edx;
	}
	else
	{
		switch (eax)
		{
		case 0:
			EntityAI_aim_scatter_BITS(entity_ai) = AimScatterBySkill_skill_1_BITS(AISkillAimScatter_VA);
			break;
		case 1:
			edx = AimScatterBySkill_skill_2_BITS(AISkillAimScatter_VA);
			EntityAI_aim_scatter_BITS(entity_ai) = edx;
			if ((uint32_t)EntityAI_team(entity_ai) != 0xFFFFFFFFu)
			{
				if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
					EntityAI_aim_scatter_BITS(entity_ai) = 0u;
				return;
			}
			t1 = Difficulty;
			eax = t1;
			if (t1 == 0u)
				f0 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
			else
			{
				if (eax != 2u)
				{
					if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
						EntityAI_aim_scatter_BITS(entity_ai) = 0u;
					return;
				}
				f0 = x87_round((double)EntityAI_aim_scatter(entity_ai) - 1e+01);
			}
			EntityAI_aim_scatter(entity_ai) = (float)f0;
			if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
				EntityAI_aim_scatter_BITS(entity_ai) = 0u;
			return;
		case 2:
			EntityAI_aim_scatter_BITS(entity_ai) = AimScatterBySkill_skill_3_BITS(AISkillAimScatter_VA);
			break;
		case 3:
			edx = AimScatterBySkill_skill_4_BITS(AISkillAimScatter_VA);
			EntityAI_aim_scatter_BITS(entity_ai) = edx;
			if ((uint32_t)EntityAI_team(entity_ai) != 0xFFFFFFFFu)
			{
				if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
					EntityAI_aim_scatter_BITS(entity_ai) = 0u;
				return;
			}
			t1 = Difficulty;
			eax = t1;
			if (t1 == 0u)
				f0 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
			else
			{
				if (eax != 2u)
				{
					if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
						EntityAI_aim_scatter_BITS(entity_ai) = 0u;
					return;
				}
				f0 = x87_round((double)EntityAI_aim_scatter(entity_ai) - 1e+01);
			}
			EntityAI_aim_scatter(entity_ai) = (float)f0;
			if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
				EntityAI_aim_scatter_BITS(entity_ai) = 0u;
			return;
		case 4:
			EntityAI_aim_scatter_BITS(entity_ai) = AimScatterBySkill_skill_5_BITS(AISkillAimScatter_VA);
			break;
		}
	}
	if ((uint32_t)EntityAI_team(entity_ai) != 0xFFFFFFFFu)
	{
		if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
			EntityAI_aim_scatter_BITS(entity_ai) = 0u;
		return;
	}
	t1 = Difficulty;
	eax = t1;
	if (t1 == 0u)
		f0 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
	else
	{
		if (eax != 2u)
		{
			if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
				EntityAI_aim_scatter_BITS(entity_ai) = 0u;
			return;
		}
		f0 = x87_round((double)EntityAI_aim_scatter(entity_ai) - 1e+01);
	}
	EntityAI_aim_scatter(entity_ai) = (float)f0;
	if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
		EntityAI_aim_scatter_BITS(entity_ai) = 0u;
}

/* Whether the AI's entity is alert, put in its state_flags bit 0x2000 and handed back (0, and nothing
   put, without an entity or while it stays where it is, state_flags 1): with state_flags 0x4000 and its
   target alive, alert when the target is within the target's own gun range (the target's gun_spec,
   +0xAC, its range at +8 when above 0) or else within the AI's battle_range; for an entity that flies
   (EntitySpec.walks 0) skill 3 is alert too when its target (+0xBC) is outside its view cone
   (EntityViewConeContains), and skills 3 to 5 whenever it has a target. */
uint32_t AIUpdateAlert(uint32_t ai)
{
	uint16_t eax_2 = 0;
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, mask = 0, owner = 0, owner_2 = 0, set = 0, skill = 0, target = 0, target_handle = 0;
	uint32_t stack = 0;
	double f0 = 0, t1 = 0;

	stack = ai;
	entity_ai = stack;
	ebp = 0u;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 != 0u)
	{
		eax = entity_ai + 4u;
		stack = eax;
		eax_2 = (uint16_t)MEM32(eax);
		if ((eax_2 & 1u) != 0u)
		{
			eax = 0u;
			return eax;
		}
		if (((eax_2 >> 8) & 0x40u) != 0u)
		{
			entity_3 = entity_2;
			owner_2 = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
			handle = eax;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				entity_3 = entity_2;
				owner_2 = EntityAI_owner(entity_ai);
				ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
				if (eax != GameObjectLastHandle)
				{
					entity_3 = entity_2;
					owner_2 = EntityAI_owner(entity_ai);
					ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					edi = eax;
				}
				else
					edi = GameObjectLastObject;
				b = entity_2 + 8u;
				a = edi + 8u;
				f0 = VectorDistance(a, b);
				edi = MEM32(edi + 0xACu);
				if (edi == 0u)
				{
					t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
					eax_2 = (uint16_t)x87_status(f0, t1, 0u);
				}
				else
				{
					edi = MEM32(edi + 8u);
					if (edi == 0u || !(FLOAT_AT(edi) > 0.0f))
					{
						t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
						eax_2 = (uint16_t)x87_status(f0, t1, 0u);
					}
					else
						eax_2 = (uint16_t)x87_status(f0, FLOAT_AT(edi), 0u);
				}
				if (x86_parity_even((eax_2 >> 8) & 0x41u) == 0u)
					ebp = 1u;
			}
		}
		if (MEM32(EntitySpec_walks(Entity_spec(entity_2))) == 0u)
		{
			skill = EntityAI_skill(entity_ai);
			if (skill != 3u)
			{
				if ((int32_t)skill > 3 && (int32_t)skill <= 5)
				{
					entity_3 = entity_2;
					owner_2 = EntityAI_owner(entity_ai);
					ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
					if (eax != 0u)
						ebp = 1u;
				}
				set = ebp;
				mask = 0x2000u;
				flags = stack;
				FlagsSetMask(flags, mask, set);
				eax = ebp;
				return eax;
			}
			target = EntityAI_target(entity_ai);
			if (target == 0u)
			{
				entity_3 = entity_2;
				owner_2 = EntityAI_owner(entity_ai);
				ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
				if (eax != 0u)
					ebp = 1u;
				set = ebp;
				mask = 0x2000u;
				flags = stack;
				FlagsSetMask(flags, mask, set);
				eax = ebp;
				return eax;
			}
			target_handle = target;
			entity_3 = entity_2;
			EntityViewConeContains(entity_3, target_handle, &eax, &ebp);
			if (eax != 0u)
			{
				entity_3 = entity_2;
				owner_2 = EntityAI_owner(entity_ai);
				ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
				if (eax != 0u)
					ebp = 1u;
				set = ebp;
				mask = 0x2000u;
				flags = stack;
				FlagsSetMask(flags, mask, set);
				eax = ebp;
				return eax;
			}
			ebp = 1u;
			entity_3 = entity_2;
			owner_2 = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
			if (eax != 0u)
				ebp = 1u;
			set = ebp;
			mask = 0x2000u;
			flags = stack;
			FlagsSetMask(flags, mask, set);
			eax = ebp;
			return eax;
		}
		set = ebp;
		mask = 0x2000u;
		flags = stack;
		FlagsSetMask(flags, mask, set);
		eax = ebp;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* The fire_on_target of an AI of kind 2: its next step from AIFireStepRows. */
uint32_t AIFireNextStep(uint32_t ai)
{
	uint32_t count = 0, eax = 0, entity_ai = 0, table = 0;

	entity_ai = ai;
	count = AIFireStepRowCount;
	table = AIFireStepRows_VA;
	eax = AIFireStepsRunNext(table, count, entity_ai);
	return eax;
}

/* The answer of an AI of kind 2 to an object that made itself noticed: as EntityEngageTarget, but with
   no check of whether it may take it. */
void EntityAIReactToEventSource(uint32_t ai, uint32_t entity, uint32_t source_handle)
{
	uint32_t delay_ms = 0, eax = 0, ebp = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, frames = 0, handle = 0, ignored = 0, ignored_2 = 0, next_state = 0, other_side = 0, owner = 0, side = 0, source_handle_2 = 0, target = 0, target_handle = 0, target_handle_2 = 0;
	uint32_t stack = 0;

	entity_ai = ai;
	ebp = 0u;
	if (entity_ai == 0u)
		return;
	entity_2 = entity;
	if (entity_2 == 0u)
		return;
	source_handle_2 = source_handle;
	handle = source_handle_2;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return;
	if (EntityAI_target(entity_ai) == source_handle_2)
	{
		target_handle = source_handle_2;
		entity = entity_2;
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		EntityViewConeContains(entity, target_handle, &eax, &ebp);
		if (eax != 0u)
			return;
		EntityAI_state_flags(entity_ai) |= 0x80000u;
		return;
	}
	entity = entity_2;
	owner = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner, entity, &eax, &ignored);
	if (source_handle_2 == eax)
	{
		target_handle = source_handle_2;
		entity = entity_2;
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		EntityViewConeContains(entity, target_handle, &eax, &ebp);
		if (eax == 0u)
			EntityAI_state_flags(entity_ai) |= 0x80000u;
		return;
	}
	target = EntityAI_target(entity_ai);
	ObjectHandleIsAlive(target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
		ebp = 1u;
	if (source_handle_2 != GameObjectLastHandle)
	{
		handle = source_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return;
	other_side = MEM32(eax + 0x184u);
	side = Entity_side(entity_2);
	eax = SidesAreHostile(side, other_side);
	if (eax == 0u)
		return;
	if (ebp != 0u)
	{
		x86_call(vcRandom_entry, 0x000A5F4Au, 0);
		eax = g_eax;
		ignored = g_ecx;
		frames = x86_urem64(0u, eax, 0x96u) + 0x12Cu;
		target_handle = source_handle_2;
		entity = entity_2;
		EntityHoldTarget(entity, target_handle, frames);
		target_handle = source_handle_2;
		entity = entity_2;
		EntityViewConeContains(entity, target_handle, &eax, &ebp);
	}
	else
	{
		target_handle_2 = source_handle_2;
		entity_ai_2 = entity_ai;
		AISetTarget(entity_ai_2, target_handle_2);
		target_handle = source_handle_2;
		entity = entity_2;
		EntityViewConeContains(entity, target_handle, &eax, &ebp);
	}
	if (eax == 0u)
		EntityAI_state_flags(entity_ai) |= 0x80000u;
	x86_call(vcRandom_entry, 0x000A5F83u, 0);
	eax = g_eax;
	ignored = g_ecx;
	delay_ms = x86_urem64(0u, eax, 0x3E8u) + 0x3E8u;
	entity = entity_2;
	EntityDelayRetarget(entity, delay_ms);
	entity_ai_2 = entity_ai;
	eax = AIGetState(entity_ai_2);
	if (eax == 2u)
	{
		stack = 3u;
		entity_ai_2 = entity_ai;
		next_state = stack;
		AIRequestState(eax, entity_ai_2, next_state);
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		return;
	}
	entity_ai_2 = entity_ai;
	eax = AIGetStateCategory(entity_ai_2);
	if (eax != 2u)
	{
		stack = 2u;
		entity_ai_2 = entity_ai;
		next_state = stack;
		AIRequestState(eax, entity_ai_2, next_state);
	}
	EntityAI_state_flags(entity_ai) |= 0x4000u;
}

/* Fills AIFireStepRows, the fire steps of the AIs of kind 2: a row that pulls the gun's trigger and one
   that pulls the missiles'. */
void AIFireStepsInit(void)
{
	uint32_t callback = 0, esi = 0;

	esi = AIFireStepRows_VA;
	do
	{
		callback = esi;
		AIFireStepsRowClear(callback);
		esi += 0x2Cu;
	} while ((int32_t)esi < 0x2734B8);
	AIFireStepRow_callbacks(AIFireStepRows(0))[0] = 0xA68C0u;
	AIFireStepRow_count(AIFireStepRows(0)) = 1u;
	AIFireStepRow_callbacks(AIFireStepRows(1))[0] = 0xA68D0u;
	AIFireStepRow_count(AIFireStepRows(1)) = 1u;
	AIFireStepRowCount = 2u;
}

/* Not a function: the return of AIFireStepsInit, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
void AIFireStepsInitReturn(void)
{
}

/* Gives an AI of kind 2 its functions: AIResetBehaviour, AIObjectChangeState, EntityEventDispatch,
   AIUpdateWeaponChoice and AIFireNextStep. */
void AIObjectInstallHandlers(uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		EntityAI_reset_behaviour(entity_ai) = 0xA6770u;
		EntityAI_change_state(entity_ai) = 0xA6180u;
		EntityAI_on_event(entity_ai) = 0xA6050u;
		EntityAI_choose_weapon(entity_ai) = 0xA6E40u;
		EntityAI_fire_on_target(entity_ai) = 0xA5E60u;
	}
}

/* The fire_on_target of an AI: its next step from AIDataFireStepRows. */
uint32_t AIDataFireNextStep(uint32_t object)
{
	uint32_t count = 0, eax = 0, entity_ai = 0, table = 0;

	entity_ai = object;
	count = AIDataFireStepRowCount;
	table = AIDataFireStepRows_VA;
	eax = AIFireStepsRunNext(table, count, entity_ai);
	return eax;
}

/* Gives the AI its behaviour again: copies AIBehaviours[behaviour] into its instance (AIBehaviourCopy),
   activity 0, no current state, next_state 1 (Idle), and calls its change_state. */
uint32_t AIResetBehaviour(uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, ai_behaviour = 0, ai_behaviour_2 = 0, ai_behaviour_3 = 0, behaviour = 0, eax = 0, entity_ai = 0, entity_ai_2 = 0, source = 0;
	uint32_t saved_entity = 0;

	saved_entity = entity;
	entity_ai = ai;
	if ((uint32_t)EntityAI_behaviour_instance(entity_ai) == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	entity_ai_2 = entity_ai;
	ai_behaviour_2 = AIGetBehaviourInstance(entity_ai_2);
	ai_behaviour_3 = ai_behaviour_2;
	behaviour = EntityAI_behaviour(entity_ai);
	if ((int32_t)behaviour >= 0 && (int32_t)behaviour < AIBehaviourCount)
	{
		source = AIBehaviours(behaviour);
		ai_behaviour = ai_behaviour_3;
		AIBehaviourCopy(ai_behaviour, source);
	}
	activity = 0u;
	entity_ai_2 = entity_ai;
	AIStartActivity(entity_ai_2, activity);
	entity = saved_entity;
	entity_ai_2 = entity_ai;
	AIBehaviour_current(ai_behaviour_3) = 0u;
	AIBehaviour_next_state(ai_behaviour_3) = 1;
	x86_icall(EntityAI_change_state(entity_ai), 0x000A67D1u, 0x000A67D7u, 2, entity_ai_2, entity);
	eax = 1u;
	return eax;
}

/* Pulls an AI entity's first trigger (flag 4, and 0x10 in one case) when its gun_ammo covers a shot of
   gun_spec. */
uint32_t AIPullGunTrigger(uint32_t ai)
{
	uint32_t cost = 0, eax = 0, entity = 0, entity_handle = 0, gun_spec = 0, ignored = 0, ignored_2 = 0;
	double gun_ammo = 0, t1 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_owner(eax);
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
	gun_spec = Entity_gun_spec(entity);
	if (gun_spec != 0u)
	{
		cost = WeaponSpec_cost(gun_spec);
		if (cost != 0u && FLOAT_AT(cost) > 0.0f)
		{
			gun_ammo = (double)Entity_gun_ammo(entity);
			t1 = FLOAT_AT(cost);
			eax = (gun_spec & ~0xFFFFu) | (uint16_t)x87_status(gun_ammo, t1, 0u);
			if (!(gun_ammo < t1))
			{
				eax = Entity_flags(entity) | 4u;
				Entity_flags(entity) = eax;
				if ((eax & 0x80000u) != 0u)
				{
					eax |= 0x10u;
					Entity_flags(entity) = eax;
				}
			}
			return eax;
		}
	}
	eax = Entity_flags(entity) | 4u;
	Entity_flags(entity) = eax;
	if ((eax & 0x80000u) != 0u)
	{
		eax |= 0x10u;
		Entity_flags(entity) = eax;
	}
	return eax;
}

/* Pulls an AI entity's second trigger (flag 8) when its missiles cover a shot of launcher_spec. */
uint32_t AIPullMissileTrigger(uint32_t ai)
{
	uint32_t cost = 0, eax = 0, entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, missiles = 0, t1 = 0, t2 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_owner(eax);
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
	eax = Entity_launcher_spec(entity);
	if (eax != 0u)
	{
		cost = WeaponSpec_cost(eax);
		if (cost != 0u)
		{
			f0 = FLOAT_AT(cost);
			t1 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
			if (f0 > t1)
			{
				missiles = (double)Entity_missiles(entity);
				t2 = FLOAT_AT(cost);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(missiles, t2, 0u);
				if (!(missiles < t2))
					Entity_flags(entity) |= 8u;
				return eax;
			}
		}
	}
	Entity_flags(entity) |= 8u;
	return eax;
}

/* The gun's fire step as the tables hold it: a jump to AIPullGunTrigger. */
uint32_t AIPullGunTriggerEntry(uint32_t ai)
{
	return AIPullGunTrigger(ai);
}

/* The missiles' fire step as the tables hold it: a jump to AIPullMissileTrigger. */
uint32_t AIPullMissileTriggerEntry(uint32_t ai)
{
	return AIPullMissileTrigger(ai);
}

/* Chooses by the target's distance against the gun's and the launcher's ranges, the missiles left
   (against a share of EntitySpec.missiles set by skill_tier) and a random roll: 1 missiles, 0 gun, -1
   none. */
uint32_t AIChooseWeapon(uint32_t ai)
{
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, gun_spec = 0, handle = 0, ignored = 0, ignored_2 = 0, launcher_spec = 0, object_handle = 0, owner = 0, owner_2 = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f0_2 = 0, t1 = 0;

	entity_ai = ai;
	ebp = 0u;
	g_esp = g_esp - 0xCu;
	stack_20 = 0u;
	stack = 0u;
	stack_1C = 0xFFFFFFFFu;
	stack_14 = 0u;
	stack_18 = 0u;
	if (entity_ai == 0u)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == ebp)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (Entity_gun_spec(entity_2) != ebp)
		stack_14 = 1u;
	if (Entity_launcher_spec(entity_2) != ebp)
		stack_18 = 1u;
	if (stack_14 != ebp || stack_18 != ebp)
	{
		entity_3 = entity_2;
		owner_2 = EntityAI_owner(entity_ai);
		ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
		edi = eax;
		handle = edi;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax == 0u)
		{
			eax = 0xFFFFFFFFu;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		vector = g_esp;
		object_handle = edi;
		eax = ObjectHandleGetPosition(object_handle, vector);
		if (eax == 0u)
		{
			eax = 0xFFFFFFFFu;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		b = entity_2 + 8u;
		a = g_esp;
		f0 = VectorDistance(a, b);
		launcher_spec = Entity_launcher_spec(entity_2);
		if (launcher_spec != 0u && f0 <= FLOAT_AT(WeaponSpec_range(launcher_spec)) && f0 >= FLOAT_AT(MEM32(launcher_spec + 0x4u)))
			stack_20 = 1u;
		gun_spec = Entity_gun_spec(entity_2);
		if (gun_spec != 0u && f0 <= FLOAT_AT(WeaponSpec_range(gun_spec)))
		{
			t1 = FLOAT_AT(MEM32(gun_spec + 0x4u));
			if (f0 >= t1)
				stack = 1u;
		}
		edi = stack_18;
		if (edi == 0u)
			stack_20 = edi;
		entity_ai_2 = entity_ai;
		eax = AIRollMissileChance(entity_ai_2);
		ecx = eax;
		eax = EntityAI_skill_tier(entity_ai) - 1u;
		if (eax > 3u)
			f0_2 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.7f);
		else
		{
			switch (eax)
			{
			case 3:
				f0_2 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.1f);
				break;
			case 0:
				f0_2 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.9f);
				break;
			case 2:
				f0_2 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.3f);
				break;
			case 1:
				f0_2 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.7f);
				if (f0_2 < (double)Entity_missiles(entity_2))
					ebp = 1u;
				if (edi != 0u && stack_20 != 0u && ebp != 0u && ecx != 0u)
				{
					stack_1C = 1u;
					eax = stack_1C;
					g_esp = g_esp + 0xCu;
					return eax;
				}
				if (stack_14 != 0u && stack != 0u)
				{
					eax = 0u;
					g_esp = g_esp + 0xCu;
					return eax;
				}
				if (edi == 0u || stack_20 == 0u)
				{
					eax = stack_1C;
					g_esp = g_esp + 0xCu;
					return eax;
				}
				stack_1C = 1u;
				eax = stack_1C;
				g_esp = g_esp + 0xCu;
				return eax;
			}
		}
		if (f0_2 < (double)Entity_missiles(entity_2))
			ebp = 1u;
		if (edi != 0u && stack_20 != 0u && ebp != 0u && ecx != 0u)
		{
			stack_1C = 1u;
			eax = stack_1C;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		if (stack_14 != 0u && stack != 0u)
		{
			eax = 0u;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		if (edi == 0u || stack_20 == 0u)
		{
			eax = stack_1C;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		stack_1C = 1u;
		eax = stack_1C;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 0xFFFFFFFFu;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The AI's on_event, by the event's kind: 2 and 3 a point to go to, 4 an object that made itself noticed
   (EntityEngageTarget), 5 EntityStateEnterOnEvent, 6 a rule's turn and 7 an activity to start, both only
   while still in the state they were queued in, 8 the check of its target. */
uint32_t AIOnEvent(uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t a = 0, b = 0, data = 0, eax = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, position = 0, rule = 0, rule_2 = 0, timed_event = 0, value = 0, value_2 = 0;

	timed_event = event;
	if (timed_event == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	data = TimedEvent_data(timed_event);
	b = data + 4u;
	a = entity_2 + 8u;
	VectorDistance(a, b);
	eax = EventData_kind(data) - 2u;
	if (eax > 6u)
	{
		eax = 1u;
		return eax;
	}
	switch (eax)
	{
	case 6:
		entity = entity_2;
		entity_ai_2 = entity_ai;
		AIUpdateTarget(entity_ai_2, entity);
		eax = 1u;
		return eax;
	case 4:
		entity_ai_2 = entity_ai;
		eax = AIGetState(entity_ai_2);
		if (EventData_value(data) != eax)
		{
			eax = 1u;
			return eax;
		}
		rule_2 = EventData_rule(data);
		entity = entity_2;
		entity_ai_2 = entity_ai;
		AIRunRule(eax, entity_ai_2, entity, rule_2);
		eax = 1u;
		return eax;
	case 3:
		value = EventData_value(data);
		entity_ai_2 = entity_ai;
		EntityStateEnterOnEvent(entity_ai_2, value);
		eax = 1u;
		return eax;
	case 2:
		break;
	case 0:
	case 1:
		position = data + 0x1Cu;
		entity_ai_2 = entity_ai;
		EntitySetMoveDestination(entity_ai_2, position);
		eax = 1u;
		return eax;
	case 5:
		entity_ai_2 = entity_ai;
		eax = AIGetState(entity_ai_2);
		if (EventData_value(data) == eax)
		{
			rule = EventData_rule(data);
			entity_ai_2 = entity_ai;
			AIStartActivity(entity_ai_2, rule);
		}
		eax = 1u;
		return eax;
	}
	value_2 = EventData_value(data);
	entity = entity_2;
	entity_ai_2 = entity_ai;
	EntityEngageTarget(timed_event, entity_ai_2, entity, value_2);
	eax = 1u;
	return eax;
}

/* Answers a state asked for (state_flags 0x200000, cleared here) for the AI ai: nothing when none is
   asked, when it is the one it is in or when the behaviour has no rules for it; else the state's own
   entry (Idle drops the target and takes the path it had left; Alert from Idle sends the owner 0x3F0,
   and with a target sets bit 0x200 of the owner's +4; Attack on a path leaves it, left_path keeping it,
   and aims at the target with EntityFaceTarget; Search sets the owner's 0x200 with a target), then
   clears the timer and bit 0x2000 of state_flags and AIEnterNextState. */
uint32_t AIChangeState(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t arg5 = 0, attach_flags = 0, data = 0, data_size = 0, direction = 0, eax_2 = 0, ebp = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, next_state = 0, owner = 0, owner_2 = 0, path_node_handle = 0, path_node_handle_2 = 0, state = 0, target_handle = 0;
	uint32_t saved_entity = 0, stack = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax == 0u)
			return eax;
		eax = EntityAI_owner(entity_ai);
		EntityAI_state_flags(entity_ai) &= ~0x200000u;
		if (eax != GameObjectLastHandle)
		{
			entity_handle = eax;
			GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
			entity_2 = eax;
		}
		else
			entity_2 = GameObjectLastObject;
		if ((uint32_t)EntityAI_behaviour_instance(entity_ai) != 0xFFFFFFFFu)
		{
			entity_ai_2 = entity_ai;
			eax = AIGetBehaviourInstance(entity_ai_2);
			next_state = AIBehaviour_next_state(eax);
			if (next_state == 0u)
				return eax;
			state = AIBehaviour_state(eax);
			if (state == next_state && AIBehaviour_current(eax) != 0u)
			{
				AIBehaviour_next_state(eax) = 0;
				return eax;
			}
			eax = MEM32(eax + next_state * 4u + 0x78u);
			if (eax == 0u || (int32_t)MEM32(eax + 0x80u) <= 0)
				return eax;
			if (next_state > 9u)
			{
				entity = entity_2;
				ebp = MEM32(entity_ai + 4u) & ~0x2000u;
				ai = entity_ai;
				MEM32(entity_ai + 0x98u) = 0u;
				MEM32(entity_ai + 4u) = ebp;
				eax = AIEnterNextState(eax, ai, entity);
			}
			else
			{
				switch (next_state)
				{
				case 1:
					eax = EntityAI_path(entity_ai);
					EntityAI_target(entity_ai) = 0u;
					if (eax != 0u || (MEM8(EntityAI_flags_VA(entity_ai)) & 8u) != 0u)
					{
						entity = entity_2;
						ebp = MEM32(entity_ai + 4u) & ~0x2000u;
						ai = entity_ai;
						MEM32(entity_ai + 0x98u) = 0u;
						MEM32(entity_ai + 4u) = ebp;
						eax = AIEnterNextState(eax, ai, entity);
						return eax;
					}
					eax = EntityAI_left_path(entity_ai);
					if (eax == 0u)
					{
						entity = entity_2;
						ebp = MEM32(entity_ai + 4u) & ~0x2000u;
						ai = entity_ai;
						MEM32(entity_ai + 0x98u) = 0u;
						MEM32(entity_ai + 4u) = ebp;
						eax = AIEnterNextState(eax, ai, entity);
						return eax;
					}
					attach_flags = 0u;
					direction = 1u;
					path_node_handle_2 = eax;
					entity_ai_2 = entity_ai;
					eax = AIAssignPath(entity_ai_2, path_node_handle_2, direction, attach_flags);
					entity = entity_2;
					ebp = MEM32(entity_ai + 4u) & ~0x2000u;
					ai = entity_ai;
					MEM32(entity_ai + 0x98u) = 0u;
					MEM32(entity_ai + 4u) = ebp;
					eax = AIEnterNextState(eax, ai, entity);
					return eax;
				case 2:
					if (state == 1u)
					{
						owner = EntityAI_owner(entity_ai);
						data_size = 0u;
						data = 0u;
						entity_handle_3 = owner;
						entity_handle_2 = owner;
						message_id = 0x3F0u;
						arg5 = 0u;
						GameObjectSendMessage(message_id, entity_handle_2, entity_handle_3, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &entity_ai);
					}
					saved_entity = entity_2;
					stack = MEM32(entity_ai + 0x44u);
					entity_handle = stack;
					entity = saved_entity;
					ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
					if (eax == 0u)
					{
						entity = entity_2;
						ebp = MEM32(entity_ai + 4u) & ~0x2000u;
						ai = entity_ai;
						MEM32(entity_ai + 0x98u) = 0u;
						MEM32(entity_ai + 4u) = ebp;
						eax = AIEnterNextState(eax, ai, entity);
						return eax;
					}
					Entity_flags(entity_2) |= 0x200u;
					entity = entity_2;
					ebp = MEM32(entity_ai + 4u) & ~0x2000u;
					ai = entity_ai;
					MEM32(entity_ai + 0x98u) = 0u;
					MEM32(entity_ai + 4u) = ebp;
					eax = AIEnterNextState(eax, ai, entity);
					return eax;
				case 3:
					eax = EntityAI_path(entity_ai);
					if (eax == 0u)
					{
						entity = entity_2;
						ebp = MEM32(entity_ai + 4u) & ~0x2000u;
						ai = entity_ai;
						MEM32(entity_ai + 0x98u) = 0u;
						MEM32(entity_ai + 4u) = ebp;
						eax = AIEnterNextState(eax, ai, entity);
						return eax;
					}
					path_node_handle = eax;
					eax = NodeGetOwnPart(path_node_handle);
					if (eax == 0u || (MEM8(eax + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
					{
						entity = entity_2;
						ebp = MEM32(entity_ai + 4u) & ~0x2000u;
						ai = entity_ai;
						MEM32(entity_ai + 0x98u) = 0u;
						MEM32(entity_ai + 4u) = ebp;
						eax = AIEnterNextState(eax, ai, entity);
						return eax;
					}
					entity_ai_2 = entity_ai;
					EntityAI_left_path(entity_ai) = EntityAI_path(entity_ai);
					AILeavePath(entity_ai_2);
					entity = entity_2;
					owner_2 = EntityAI_owner(entity_ai);
					ObjectGetTargetHandle(owner_2, entity, &eax_2, &ignored);
					target_handle = eax_2;
					entity = entity_2;
					owner_2 = EntityAI_owner(entity_ai);
					eax = EntityFaceTarget(owner_2, entity, target_handle);
					entity = entity_2;
					ebp = MEM32(entity_ai + 4u) & ~0x2000u;
					ai = entity_ai;
					MEM32(entity_ai + 0x98u) = 0u;
					MEM32(entity_ai + 4u) = ebp;
					eax = AIEnterNextState(eax, ai, entity);
					return eax;
				case 9:
					saved_entity = entity_2;
					stack = EntityAI_owner(entity_ai);
					entity_handle = stack;
					entity = saved_entity;
					ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
					if (eax != 0u)
						Entity_flags(entity_2) |= 0x200u;
					entity = entity_2;
					ebp = MEM32(entity_ai + 4u) & ~0x2000u;
					ai = entity_ai;
					MEM32(entity_ai + 0x98u) = 0u;
					MEM32(entity_ai + 4u) = ebp;
					eax = AIEnterNextState(eax, ai, entity);
					return eax;
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
					entity = entity_2;
					ebp = MEM32(entity_ai + 4u) & ~0x2000u;
					ai = entity_ai;
					MEM32(entity_ai + 0x98u) = 0u;
					MEM32(entity_ai + 4u) = ebp;
					eax = AIEnterNextState(eax, ai, entity);
					return eax;
				case 0:
					break;
				}
			}
		}
	}
	return eax;
}

/* Fills AIDataFireStepRows, the fire steps of every other AI: a row that pulls the gun's trigger and one
   that pulls the missiles'. */
void AIDataInitFireSteps(void)
{
	uint32_t callback = 0, esi = 0;

	esi = AIDataFireStepRows_VA;
	do
	{
		callback = esi;
		AIFireStepsRowClear(callback);
		esi += 0x2Cu;
	} while ((int32_t)esi < 0x2732F8);
	AIFireStepRow_callbacks(AIDataFireStepRows(0))[0] = 0xA68C0u;
	AIFireStepRow_count(AIDataFireStepRows(0)) = 1u;
	AIFireStepRow_callbacks(AIDataFireStepRows(1))[0] = 0xA68D0u;
	AIFireStepRow_count(AIDataFireStepRows(1)) = 1u;
	AIDataFireStepRowCount = 2u;
}

/* The choose_weapon of an AI: with a live target, puts gun or missiles in weapon_choice
   (AIChooseWeapon), starts that row over and says whether there is one. */
uint32_t AIUpdateWeaponChoice(uint32_t ai, uint32_t target_handle)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity = target_handle;
		if (entity != 0u)
		{
			entity_2 = entity;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity_2, &eax, &ignored);
			handle = eax;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax == 0u)
			{
				eax = 0u;
				return eax;
			}
			entity_ai_2 = entity_ai;
			eax = AIChooseWeapon(entity_ai_2);
			overflow = 0u;
			negative = eax >> 31;
			EntityAI_weapon_choice(entity_ai) = eax;
			EntityAI_weapon_step(entity_ai) = 0;
			eax = (negative ^ overflow) == 0u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Gives an AI its functions: AIResetBehaviour, AIChangeState, AIOnEvent, AIUpdateWeaponChoice and
   AIDataFireNextStep. Every AI but those of kind 2. */
void AIInstallFunctions(uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		EntityAI_reset_behaviour(entity_ai) = 0xA6770u;
		EntityAI_change_state(entity_ai) = 0xA6C20u;
		EntityAI_on_event(entity_ai) = 0xA6AF0u;
		EntityAI_choose_weapon(entity_ai) = 0xA6E40u;
		EntityAI_fire_on_target(entity_ai) = 0xA6380u;
	}
}

/* The AI script's condition 0x21, which no rule of aidata.spt uses: whether the AI's assigned_target is
   alive (ObjectHandleIsAlive). */
uint32_t AIConditionHasAssignedTarget(uint32_t ai)
{
	uint32_t carry = 0;
	uint32_t assigned_target = 0, eax = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	assigned_target = EntityAI_assigned_target(entity_ai);
	ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* The AI script's condition 0x01, which no rule of aidata.spt uses: whether the AI's detail is 3, which
   AIUpdateDistances sets when it has a target within attention_radius and a player within player_radius. */
uint32_t AIConditionTargetAndPlayerNear(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		zero = EntityAI_detail(entity_ai) - 3u == 0u;
		eax = zero;
		return eax;
	}
	return entity_ai;
}

/* The AI script's conditions 0x03 and 0x0F, which no rule of aidata.spt uses: whether the AI follows a
   path (EntityAI.path). */
uint32_t AIConditionHasPath(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		zero = EntityAI_path(entity_ai) == 0u;
		eax = zero == 0u;
		return eax;
	}
	return entity_ai;
}

/* The AI script's condition 0x04, which no rule of aidata.spt uses: whether AIGetStateCategory is not 2,
   the AI in none of Alert, Attack, Pursue and Search. */
uint32_t AIConditionNotEngaged(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t eax = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_ai_2 = entity_ai;
		eax = AIGetStateCategory(entity_ai_2);
		zero = eax - 2u == 0u;
		eax = zero == 0u;
		return eax;
	}
	return entity_ai;
}

/* The AI script's condition 0x05, which no rule of aidata.spt uses: bit 1 of the AI's flags, which
   AIUpdateDistances sets when a player and the entity see each other (AICanSeeObject) and clears when
   not. */
uint32_t AIConditionPlayerInSight(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = (MEM8(EntityAI_flags_VA(entity_ai)) >> 1) & 1u;
		return eax;
	}
	return entity_ai;
}

/* Condition 0x06 (MoveTowardsTarget_NotVisible asks for it false): whether the target is alive and the
   AI sees it (AICanSeeObject). */
uint32_t AIConditionTargetVisible(uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax, &ignored);
			esi = eax;
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				target_handle = esi;
				entity_ai_2 = entity_ai;
				AICanSeeObject(entity_ai_2, target_handle, &eax, &ebp);
				if (eax != 0u)
				{
					eax = 1u;
					return eax;
				}
			}
		}
	}
	eax = 0u;
	return eax;
}

/* The AI script's condition 0x07 (the table at 0x1B1A48), which no rule of aidata.spt uses: with both
   arguments non-null, whether the entity's target (ObjectGetTargetHandle), when valid, is in mode 0
   (VeritechIsInMode: a veritech's battloid). */
uint32_t AIConditionTargetIsBattloid(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax, &ignored);
			esi = eax;
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				mode = 0u;
				entity_3 = esi;
				eax = VeritechIsInMode(entity_3, mode);
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* The AI script's condition 0x08 (the table at 0x1B1A48), which no rule of aidata.spt uses: with both
   arguments non-null, whether the entity's target (ObjectGetTargetHandle), when valid, is in mode 1
   (VeritechIsInMode: guardian). */
uint32_t AIConditionTargetIsGuardian(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax, &ignored);
			esi = eax;
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				mode = 1u;
				entity_3 = esi;
				eax = VeritechIsInMode(entity_3, mode);
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* The AI script's condition 0x09 (the table at 0x1B1A48), which no rule of aidata.spt uses: with both
   arguments non-null, whether the entity's target (ObjectGetTargetHandle), when valid, is in mode 2
   (VeritechIsInMode: fighter). */
uint32_t AIConditionTargetIsFighter(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax, &ignored);
			esi = eax;
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				mode = 2u;
				entity_3 = esi;
				eax = VeritechIsInMode(entity_3, mode);
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* Condition 0x0A (GoIdle_TimedOut, CallStrike, FindOverrideTarget, Go_PreviousState_Timer_15): adds the
   time since the AI's last update to timer and answers whether it has reached 33 times the parameter,
   starting it over when it has. */
uint32_t AIConditionTimerElapsed(uint32_t ai, uint32_t frames)
{
	uint32_t eax = 0, ecx = 0, entity_ai = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	entity_ai = stack;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	stack = vcGameTime - EntityAI_timers_start(entity_ai);
	ecx = EntityAI_timer(entity_ai) + x87_ftol(x87_round((double)(int32_t)stack * 0.033f));
	EntityAI_timer(entity_ai) = ecx;
	f0 = (double)(int32_t)EntityAI_timer(entity_ai);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	if (!(x87_round(x87_float(frames) * 33.0) <= f0))
	{
		eax = 0u;
		return eax;
	}
	EntityAI_timer(entity_ai) = 0u;
	eax = 1u;
	return eax;
}

/* Condition 0x13, in no rule of aidata.spt: as AIConditionTimerElapsed on second_timer, which also gains
   1 each time the answer is no. */
uint32_t AIConditionSecondTimerElapsed(uint32_t ai, uint32_t frames)
{
	uint32_t eax = 0, ecx = 0, entity_ai = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	entity_ai = stack;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	stack = vcGameTime - EntityAI_timers_start(entity_ai);
	ecx = EntityAI_second_timer(entity_ai) + x87_ftol(x87_round((double)(int32_t)stack * 0.033f));
	EntityAI_second_timer(entity_ai) = ecx;
	f0 = (double)(int32_t)EntityAI_second_timer(entity_ai);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	if (x87_round(x87_float(frames) * 33.0) <= f0)
	{
		EntityAI_second_timer(entity_ai) = 0u;
		eax = 1u;
		return eax;
	}
	EntityAI_second_timer(entity_ai) = ecx + 1u;
	eax = 0u;
	return eax;
}

/* Conditions 0x14 and 0x1E (MoveWithinBattleRange and MoveWithinRange_AttendActivityRad ask for it
   false): whether target_distance is at most the lesser of battle_range and the gun's range. */
uint32_t AIConditionWithinBattleRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0, gun_spec = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	gun_spec = Entity_gun_spec(entity_2);
	if (gun_spec == 0u)
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
	else
	{
		range = WeaponSpec_range(gun_spec);
		if (FLOAT_AT(range) == 0.0f)
		{
			f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
			if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f0 < FLOAT_AT(range)))
			f0 = FLOAT_AT(range);
	}
	if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Condition 0x0B (FireOnTarget, GoAttack_TargetInRange; GoSearch_TargetOutOfRange false): whether
   target_distance is at most the greater of battle_range and the gun's range. */
uint32_t AIConditionTargetInRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0, gun_spec = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	gun_spec = Entity_gun_spec(entity_2);
	if (gun_spec == 0u)
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
	else
	{
		range = WeaponSpec_range(gun_spec);
		if (FLOAT_AT(range) == 0.0f)
		{
			f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
			if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f0 > FLOAT_AT(range)))
			f0 = FLOAT_AT(range);
	}
	if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Condition 0x15, in no rule of aidata.spt: whether target_distance is at most the lesser of
   battle_range and the missile launcher's range. */
uint32_t AIConditionWithinMissileBattleRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0, launcher_spec = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	launcher_spec = Entity_launcher_spec(entity_2);
	if (launcher_spec == 0u)
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
	else
	{
		range = WeaponSpec_range(launcher_spec);
		if (FLOAT_AT(range) == 0.0f)
		{
			f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
			if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f0 < FLOAT_AT(range)))
			f0 = FLOAT_AT(range);
	}
	if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x0C, which no rule of aidata.spt uses: whether destination_distance, as
   AIUpdateDistances last kept it, is at most the parameter distance. */
uint32_t AIConditionDestinationDistanceUnder(uint32_t ai, uint32_t distance)
{
	uint32_t eax = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u || !((double)EntityAI_destination_distance(entity_ai) <= x87_float(distance)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x10, which no rule of aidata.spt uses: whether the AI's activity
   (AIGetActivity) is the parameter activity as an integer. */
uint32_t AIConditionActivityIs(uint32_t ai, uint32_t activity)
{
	uint32_t eax = 0, entity_ai = 0, entity_ai_2 = 0;
	uint32_t saved_activity = 0, stack = 0;

	stack = ai;
	saved_activity = activity;
	entity_ai = stack;
	if (entity_ai != 0u)
	{
		entity_ai_2 = entity_ai;
		eax = AIGetActivity(entity_ai_2);
		stack = eax;
		if ((double)(int32_t)stack == x87_float(saved_activity))
		{
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Condition 0x18, in no rule of aidata.spt: whether the entity is a veritech in the mode the parameter
   numbers (0 battloid, 1 guardian, 2 fighter). */
uint32_t AIConditionOwnerModeIs(uint32_t ai, uint32_t mode)
{
	uint32_t eax = 0, entity_ai = 0, mode_2 = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		mode_2 = x87_ftol(x87_float(mode));
		owner = EntityAI_owner(entity_ai);
		eax = VeritechIsInMode(owner, mode_2);
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Condition 0x1C (GoAlerted, GoAttacking; GoIdle_NoTarget and GoReturn_NoTarget false): whether the AI's
   target is alive. */
uint32_t AIConditionHasTarget(uint32_t ai)
{
	uint32_t carry = 0;
	uint32_t eax = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, target = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	target = EntityAI_target(entity_ai);
	ObjectHandleIsAlive(target, &eax, &ignored, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Condition 0x1D (GoReturn_HaveGoneTooFar asks for it false): whether the entity is within
   activity_radius of its origin, four of its radii allowed for. */
uint32_t AIConditionWithinOriginRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0, spec = 0;
	double f0 = 0;

	entity_ai = ai;
	f0 = 0.0f;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	spec = Entity_spec(entity_2);
	if (spec != 0u)
		f0 = x87_round((double)EntityAI_origin_distance(entity_ai) - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0));
	if (!(f0 < (double)EntityAI_activity_radius(entity_ai)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Condition 0x17 (GoIdle_HaveReturned): whether the entity is within the parameter of its origin, two of
   its radii allowed for. */
uint32_t AIConditionHasReturned(uint32_t ai, uint32_t entity, uint32_t distance)
{
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0, spec = 0;
	double f0 = 0;

	entity_2 = entity;
	f0 = 0.0f;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	spec = Entity_spec(entity_2);
	if (spec != 0u)
	{
		f0 = FLOAT_AT(EntitySpec_radius(spec));
		f0 = x87_round((double)EntityAI_origin_distance(entity_ai) - x87_round(f0 + f0));
	}
	if (!(f0 < x87_float(distance)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Condition 0x12, in no rule of aidata.spt: whether the entity's hit_points are over the parameter. */
uint32_t AIConditionHitPointsOver(uint32_t ai, uint32_t entity, uint32_t hit_points)
{
	uint32_t eax = 0, entity_2 = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && !((double)Entity_hit_points(entity_2) <= x87_float(hit_points)))
		{
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Takes every condition off a rule. */
uint32_t AIRuleClearConditions(uint32_t rule)
{
	uint32_t ai_rule = 0, eax = 0;

	ai_rule = rule;
	eax = 0u;
	x86_rep_stos32(ai_rule + 0x18u, 0u, 0xAu);
	AIRule_condition_cursor(ai_rule) = 0;
	AIRule_condition_count(ai_rule) = 0;
	return eax;
}

/* Copies one AICondition record over another. */
void AIConditionCopy(uint32_t destination, uint32_t source)
{
	uint32_t ai_condition = 0, ai_condition_2 = 0;

	ai_condition = source;
	if (ai_condition != 0u)
	{
		ai_condition_2 = destination;
		if (ai_condition_2 != 0u)
		{
			AICondition_parameter_BITS(ai_condition_2) = AICondition_parameter_BITS(ai_condition);
			AICondition_function(ai_condition_2) = AICondition_function(ai_condition);
			AICondition_expected(ai_condition_2) = AICondition_expected(ai_condition);
			AICondition_number_in_file(ai_condition_2) = AICondition_number_in_file(ai_condition);
			AICondition_number(ai_condition_2) = AICondition_number(ai_condition);
		}
	}
}

/* AIConditionCopy entered 4 bytes in, after it loads its second argument into ecx: copies the five
   dwords of the record ecx into destination and returns destination. Nothing calls it: the decompiler
   split it off. */
uint32_t AIConditionCopyTail(uint32_t eax, uint32_t source, uint32_t destination)
{
	if (source != 0u)
	{
		eax = destination;
		if (eax != 0u)
		{
			AICondition_parameter_BITS(eax) = AICondition_parameter_BITS(source);
			AICondition_function(eax) = AICondition_function(source);
			AICondition_expected(eax) = AICondition_expected(source);
			AICondition_number_in_file(eax) = AICondition_number_in_file(source);
			AICondition_number(eax) = AICondition_number(source);
		}
	}
	return eax;
}

/* Adds condition to the rule's list, nine at most, and says whether there was room. */
void AIRuleAddCondition(uint32_t rule, uint32_t condition)
{
	uint32_t ai_rule = 0, condition_count = 0;

	ai_rule = rule;
	if (ai_rule != 0u)
	{
		condition_count = AIRule_condition_count(ai_rule);
		if ((int32_t)(condition_count + 1u) < 0xA)
		{
			MEM32(ai_rule + condition_count * 4u + 0x18u) = condition;
			AIRule_condition_count(ai_rule)++;
			return;
		}
	}
}

/* The rule's condition in slot, or 0 past condition_count; notes the slot in condition_cursor. */
uint32_t AIRuleGetCondition(uint32_t rule, uint32_t slot)
{
	uint32_t ai_rule = 0, eax = 0, slot_2 = 0;

	slot_2 = slot;
	if ((int32_t)slot_2 >= 0)
	{
		ai_rule = rule;
		if ((int32_t)slot_2 < AIRule_condition_count(ai_rule) && (int32_t)slot_2 < 0xA)
		{
			AIRule_condition_cursor(ai_rule) = slot_2;
			eax = MEM32(ai_rule + slot_2 * 4u + 0x18u);
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* The first free record of AIConditions (no function), or -1 when all 1000 are taken. */
uint32_t AIConditionsFindFree(void)
{
	uint16_t ecx = 0;
	uint32_t eax = 0;

	ecx = 0u;
	do
	{
		if (MEM32((int16_t)ecx * 5u * 4u + AICondition_function_VA(AIConditions_VA)) == 0u)
		{
			eax = (int16_t)ecx;
			return eax;
		}
		ecx++;
	} while ((int16_t)ecx < 0x3E8);
	eax = 0xFFFFFFFFu;
	return eax;
}

/* How many objects of the entity's team (the target list of side -1, or of side 1) are within distance
   of it, itself included. */
uint32_t TeamCountWithinRadius(uint32_t entity, uint32_t distance)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, object_handle = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, saved_distance = 0, saved_entity = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entity = entity;
	saved_distance = distance;
	ebx = entity;
	esi = 0u;
	stack_1C = 0u;
	if (ebx == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (MEM32(ebx + 0x184u) != 0xFFFFFFFFu)
	{
		eax = TargetListPositiveTeamGetEntries();
		ebp = eax;
		eax = TargetListPositiveTeamGetCount();
	}
	else
	{
		eax = TargetListNegativeTeamGetEntries();
		ebp = eax;
		eax = TargetListNegativeTeamGetCount();
	}
	edi = eax;
	if ((int32_t)edi <= (int32_t)esi)
	{
		eax = stack_1C;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	for (;;)
	{
		vector = g_esp;
		object_handle = MEM32(ebp + esi * 4u);
		eax = ObjectHandleGetPosition(object_handle, vector);
		if (eax != 0u)
		{
			stack_18 = ebx + 8u;
			stack_14 = g_esp;
			ebx = stack_14;
			ecx = stack_18;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
			if ((double)(int32_t)saved_distance >= x87_float(stack))
				stack_1C = stack_1C + 1u;
		}
		esi++;
		if ((int32_t)edi <= (int32_t)esi)
			break;
		ebx = saved_entity;
	}
	eax = stack_1C;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Condition 0x23, in no rule of aidata.spt: whether TeamCountWithinRadius finds nobody within
   attention_radius of the entity. */
uint32_t AIConditionNoTeammateNearby(uint32_t ai, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t attention_radius = 0, eax = 0, entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
		{
			eax = 0u;
			return eax;
		}
		attention_radius = EntityAI_attention_radius(entity_ai);
		entity = entity_2;
		eax = TeamCountWithinRadius(entity, attention_radius);
		carry = eax != 0u;
		eax = 0u - eax;
		eax = eax - eax - carry + 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* The AI script's condition 0x24, which no rule of aidata.spt uses: with a live target, whether the
   target's team has more within attention_radius of the target than the entity's team has within it of
   the entity (TeamCountWithinRadius twice). */
uint32_t AIConditionOutnumbered(uint32_t ai, uint32_t entity)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t attention_radius = 0, eax = 0, edi = 0, entity_2 = 0, entity_ai = 0, handle = 0, ignored = 0, ignored_2 = 0, target = 0, target_2 = 0;
	uint32_t t1 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	target_2 = EntityAI_target(entity_ai);
	ObjectHandleIsAlive(target_2, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	attention_radius = EntityAI_attention_radius(entity_ai);
	entity = entity_2;
	eax = TeamCountWithinRadius(entity, attention_radius);
	edi = eax;
	target = EntityAI_target(entity_ai);
	if (target != GameObjectLastHandle)
	{
		handle = target;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	attention_radius = EntityAI_attention_radius(entity_ai);
	entity = eax;
	eax = TeamCountWithinRadius(entity, attention_radius);
	t1 = eax - edi;
	overflow = x86_overflow_sub32(eax, edi, 0u);
	zero = t1 == 0u;
	negative = t1 >> 31;
	eax = ((negative ^ overflow) | zero) == 0u;
	return eax;
}

/* Condition 0x22, Flee_ReversePath's: with a path, whether the node the AI heads to is nearer to the
   nearest live one of its entity's lock_targets than the entity is. */
uint32_t AIConditionPathLeadsToTarget(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, path = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = ai;
	entity_ai = stack_200000;
	stack_20 = 0x49742400u;
	stack_18 = 0xFFFFFFFFu;
	if (entity_ai == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u || EntityAI_path(entity_ai) == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = 0u;
	if (Entity_lock_count(entity_2) <= 0)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	ebp = entity_2 + 0x1A8u;
	do
	{
		handle = MEM32(ebp);
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax != 0u)
		{
			vector = g_esp;
			object_handle = MEM32(ebp);
			ObjectHandleGetPosition(object_handle, vector);
			stack_14 = g_esp;
			stack = entity_2 + 8u;
			ebx = stack;
			ecx = stack_14;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			stack_1C = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
			if (x87_float(stack_1C) < x87_float(stack_20))
			{
				stack_18 = esi;
				stack_20 = stack_1C;
			}
		}
		ebp += 4u;
		esi++;
	} while ((int32_t)esi < (int32_t)Entity_lock_count(entity_2));
	eax = stack_18;
	if (eax == 0xFFFFFFFFu)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	vector = g_esp;
	object_handle = MEM32(entity_2 + eax * 4u + 0x1A8u);
	ObjectHandleGetPosition(object_handle, vector);
	entity_ai_2 = stack_200000;
	path = EntityAI_path(entity_ai_2);
	eax = NodeGetOwnPart(path);
	stack_200000 = g_esp;
	stack = ((uint32_t)EntityAI_path_node(entity_ai_2) << 5) + MEM32(eax + 8u);
	ebx = stack;
	ecx = stack_200000;
	f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	stack_14 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	if (!(x87_float(stack_14) < x87_float(stack_20)))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Condition 0x20, in no rule of aidata.spt: whether the assigned_target is within the parameter radius
   of the entity. */
uint32_t AIConditionAssignedTargetWithin(uint32_t ai, uint32_t entity, uint32_t radius)
{
	uint32_t a = 0, assigned_target = 0, b = 0, eax = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, vector = 0;
	uint32_t saved_radius = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_radius = radius;
	entity_ai = ai;
	if (entity_ai == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 != 0u)
	{
		assigned_target = EntityAI_assigned_target(entity_ai);
		ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
		if (eax != 0u)
		{
			vector = g_esp;
			assigned_target = EntityAI_assigned_target(entity_ai);
			ObjectHandleGetPosition(assigned_target, vector);
			b = g_esp;
			a = entity_2 + 8u;
			f0 = VectorDistance(a, b);
			if (f0 <= x87_float(saved_radius))
			{
				eax = 1u;
				g_esp = g_esp + 0xCu;
				return eax;
			}
		}
	}
	eax = 0u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Condition 0x1F, in no rule of aidata.spt: whether the assigned_target is alive and within the lesser
   of battle_range and the gun's range. */
uint32_t AIConditionAssignedTargetInBattleRange(uint32_t arg0, uint32_t arg1)
{
	uint16_t eax_2 = 0;
	uint32_t a = 0, b = 0, eax = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, vector = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0;

	edi = arg0;
	g_esp = g_esp - 0xCu;
	if (edi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = arg1;
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	handle = MEM32(edi + 0x70u);
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	vector = g_esp;
	object_handle = MEM32(edi + 0x70u);
	ObjectHandleGetPosition(object_handle, vector);
	b = g_esp;
	a = esi + 8u;
	f0 = VectorDistance(a, b);
	eax = MEM32(esi + 0xACu);
	if (eax == 0u)
	{
		t1 = (double)(int32_t)MEM32(edi + 0x28u);
		eax_2 = (uint16_t)x87_status(f0, t1, 0u);
	}
	else
	{
		ecx = MEM32(eax + 8u);
		if (FLOAT_AT(ecx) == 0.0f)
		{
			t1 = (double)(int32_t)MEM32(edi + 0x28u);
			eax_2 = (uint16_t)x87_status(f0, t1, 0u);
			if (x86_parity_even((eax_2 >> 8) & 0x41u))
			{
				eax = 0u;
				g_esp = g_esp + 0xCu;
				return eax;
			}
			eax = 1u;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		f1 = (double)(int32_t)MEM32(edi + 0x28u);
		if (!(f1 < FLOAT_AT(ecx)))
			f1 = FLOAT_AT(ecx);
		t2 = f1;
		eax_2 = (uint16_t)x87_status(f0, t2, 0u);
	}
	if (x86_parity_even((eax_2 >> 8) & 0x41u))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Condition 0x0E, in no rule of aidata.spt: whether the entity is within the parameter radius of
   destination. */
uint32_t AIConditionNearDestination(uint32_t ebx, uint32_t ai, uint32_t entity, uint32_t radius)
{
	uint32_t eax = 0, ebx_2 = 0, ecx = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = entity;
	MEM32(g_esp + 0xCu) = radius;
	ecx = MEM32(g_esp + 4u);
	g_esp = g_esp - 8u;
	if (ecx == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = MEM32(g_esp + 0x10u);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	MEM32(g_esp + 0x10u) = eax + 8u;
	MEM32(g_esp + 4u) = ecx + 0x58u;
	ebx_2 = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp + 0x10u);
	f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(g_esp + 8u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
	f0 = FLOAT_AT(g_esp + 8u);
	t1 = FLOAT_AT(g_esp + 0x18u);
	g_esp = g_esp + 4u;
	if (!(f0 <= t1))
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Condition 0x11 (GoAlerted, GoAttacking_TargetInAttentionRadius; GoPursue false): whether the target is
   within attention_radius, four of the entity's radii allowed for. */
uint32_t AIConditionTargetInAttentionRadius(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, owner = 0, owner_2 = 0, spec = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_1FFFFC = entity;
	entity_2 = stack_1FFFFC;
	if (entity_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity = entity_2;
		owner_2 = EntityAI_owner(entity_ai);
		ObjectGetTargetHandle(owner_2, entity, &eax, &ignored);
		edi = eax;
		if (edi == 0u)
		{
			eax = 0u;
			g_esp = g_esp + 0x18u;
			return eax;
		}
		owner = EntityAI_owner(entity_ai);
		if (owner != GameObjectLastHandle)
		{
			entity_handle = owner;
			GameObjectFromHandle(entity_handle, &entity_3, &ignored, &ignored_2);
		}
		else
			entity_3 = GameObjectLastObject;
		ecx = Entity_position_BITS(entity_3)[0];
		owner = EntityAI_owner(entity_ai);
		MEM32(g_esp) = ecx;
		if (owner != GameObjectLastHandle)
		{
			entity_handle = owner;
			GameObjectFromHandle(entity_handle, &entity_3, &ignored, &ignored_2);
		}
		else
			entity_3 = GameObjectLastObject;
		edx = Entity_position_BITS(entity_3)[1];
		owner = EntityAI_owner(entity_ai);
		t1 = GameObjectLastHandle;
		MEM32(g_esp + 4u) = edx;
		if (owner != t1)
		{
			entity_handle = owner;
			GameObjectFromHandle(entity_handle, &entity_3, &ignored, &ignored_2);
		}
		else
			entity_3 = GameObjectLastObject;
		vector = g_esp + 0xCu;
		object_handle = edi;
		MEM32(g_esp + 8u) = Entity_position_BITS(entity_3)[2];
		ObjectHandleGetPosition(object_handle, vector);
		stack = g_esp + 0xCu;
		stack_1C = g_esp;
		ebx = stack_1C;
		ecx = stack;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_1FFFFC = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		f0 = x87_float(stack_1FFFFC);
		spec = Entity_spec(entity_2);
		if (spec != 0u)
			f0 = x87_round(x87_float(stack_1FFFFC) - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0));
		t2 = (double)(int32_t)EntityAI_attention_radius(entity_ai);
		if (f0 > t2)
		{
			eax = 0u;
			g_esp = g_esp + 0x18u;
			return eax;
		}
		eax = 1u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	eax = 0u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Condition 0x16 (GoAlert_TargetWithinActivityRange; GoReturn_HaveGoneTooFar false): meant to ask
   whether the target is within activity_radius of the AI's origin, it throws that distance away and,
   with a live target, answers as AIConditionWithinOriginRange does of the AI itself. */
uint32_t AIConditionTargetInActivityRange(uint32_t ai, uint32_t entity)
{
	uint32_t a = 0, b = 0, eax = 0, edi = 0, entity_2 = 0, entity_ai = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, owner = 0, spec = 0, vector = 0;
	double f0 = 0;

	entity_ai = ai;
	g_esp = g_esp - 0xCu;
	if (entity_ai == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity = entity_2;
	owner = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner, entity, &eax, &ignored);
	edi = eax;
	handle = edi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	vector = g_esp;
	object_handle = edi;
	ObjectHandleGetPosition(object_handle, vector);
	b = entity_ai + 0xA8u;
	a = g_esp;
	f0 = VectorDistance(a, b);
	spec = Entity_spec(entity_2);
	if (spec != 0u)
		f0 = x87_round((double)EntityAI_origin_distance(entity_ai) - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0));
	if (!(f0 < (double)EntityAI_activity_radius(entity_ai)))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Empties a condition record: nothing expected, no function, number -1. */
void AIConditionClear(uint32_t condition)
{
	uint32_t ai_condition = 0, ecx = 0;

	ai_condition = condition;
	ecx = 0u;
	if (ai_condition != 0u)
	{
		AICondition_parameter_BITS(ai_condition) = ecx;
		AICondition_function(ai_condition) = ecx;
		AICondition_expected(ai_condition) = ecx;
		AICondition_number_in_file(ai_condition) = ecx;
		AICondition_number(ai_condition) = -1;
	}
}

/* Copies condition into a free record of AIConditions and returns its index, or -1 when all 1000 are
   taken. */
uint32_t AIConditionsAdd(uint32_t condition)
{
	uint32_t ai_condition = 0, ai_condition_2 = 0, destination = 0, eax = 0, esi = 0;

	ai_condition = condition;
	if (ai_condition != 0u && AIConditionCount < 0x3E8)
	{
		eax = AIConditionsFindFree();
		esi = eax;
		if (esi == 0xFFFFFFFFu)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
		ai_condition_2 = ai_condition;
		destination = esi * 5u * 4u + AIConditions_VA;
		AIConditionCopy(destination, ai_condition_2);
		AIConditionCount = AIConditionCount + 1u;
		eax = esi;
		return eax;
	}
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Starts an AI on a path (AIActionFollowPath): activity 6, a follow-path steering and a turn-to-target
   one on its entity. */
uint32_t AIStartFollowPath(uint32_t ai_data, uint32_t owner_entity)
{
	uint32_t activity = 0, data = 0, eax = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, move_flags = 0, move_steering = 0, owner = 0, owner_2 = 0, path_node_handle = 0, state_flags = 0, steering_handle = 0, turn_flags = 0, turn_steering = 0;
	uint32_t stack_6C = 0, saved_owner_entity = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x68u;
	stack = ai_data;
	saved_owner_entity = owner_entity;
	entity_ai = stack;
	eax = EntityAI_path(entity_ai);
	edi = 1u;
	stack_6C = 1u;
	if (eax != 0u)
	{
		path_node_handle = eax;
		eax = NodeGetOwnPart(path_node_handle);
		stack = eax;
		eax = (eax & ~0xFFu) | MEM8(EntityAI_flags_VA(entity_ai));
		if ((eax & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
		{
			activity = 6u;
			entity_ai_2 = entity_ai;
			eax = AIStartActivity(entity_ai_2, activity);
			if (eax == 0u)
			{
				g_esp = g_esp + 0x68u;
				return eax;
			}
			entity_2 = saved_owner_entity;
			ecx = EntityAI_state_flags(entity_ai) & ~0x100u;
			entity = entity_2;
			owner_2 = EntityAI_owner(entity_ai);
			EntityAI_move_flags(entity_ai) = 0u;
			EntityAI_state_flags(entity_ai) = ecx;
			EntityAI_turn_flags(entity_ai) = edi;
			ObjectGetTargetHandle(owner_2, entity, &eax, &ignored);
			if (eax == 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
				EntityAI_turn_flags(entity_ai) |= 0x10u;
			state_flags = EntityAI_state_flags(entity_ai);
			if (((state_flags >> 8) & 0x10u) != 0u)
				EntityAI_move_flags(entity_ai) |= 0x2000u;
			if (((state_flags >> 8) & 2u) != 0u)
				stack_6C = 0xFFFFFFFFu;
			if (((state_flags >> 8) & 8u) != 0u)
				EntityAI_move_flags(entity_ai) |= 0x4000u;
			if ((state_flags & 0x1000000u) != 0u)
				EntityAI_move_flags(entity_ai) |= 0x400u;
			x86_rep_stos32(g_esp + 0x2Cu, 0u, 0xFu);
			MEM32(g_esp + 0x2Cu) = EntityAI_owner(entity_ai);
			move_flags = EntityAI_move_flags(entity_ai);
			MEM32(g_esp + 0x30u) = 0u;
			MEM32(g_esp + 0x44u) = move_flags;
			MEM32(g_esp + 0x64u) = 0u;
			MEM32(g_esp + 0x48u) = stack;
			MEM32(g_esp + 0x4Cu) = 0xFFFFFFFFu;
			MEM32(g_esp + 0x50u) = 0xFFFFFFFFu;
			MEM32(g_esp + 0x54u) = stack_6C;
			MEM32(g_esp + 0x5Cu) = 0x3F800000u;
			MEM32(g_esp + 0x34u) = 0x3F800000u;
			if ((state_flags & 0x800000u) == 0u)
			{
				f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
				MEM32(g_esp + 0x38u) = 0x41200000u;
				f0 = x87_round(f0 * 4.0);
			}
			else
			{
				f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
				MEM32(g_esp + 0x38u) = 0u;
				f0 = x87_round(f0 * 2.5);
			}
			move_steering = Entity_move_steering(entity_2);
			MEMF(g_esp + 0x58u) = (float)f0;
			data = g_esp + 0x2Cu;
			steering_handle = move_steering;
			eax = FollowPathSteeringReplace(steering_handle, data);
			Entity_move_steering(entity_2) = eax;
			x86_rep_stos32(g_esp, 0u, 0xBu);
			owner = EntityAI_owner(entity_ai);
			turn_flags = EntityAI_turn_flags(entity_ai);
			entity = entity_2;
			edi = 0u;
			entity_handle = owner;
			MEM32(g_esp) = owner;
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 8u) = turn_flags;
			ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
			MEM32(g_esp + 0x10u) = eax;
			if ((EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
				MEM32(g_esp + 0x10u) = edi;
			data = g_esp;
			turn_steering = Entity_turn_steering(entity_2);
			MEM32(g_esp + 0x14u) = 0u;
			MEM32(g_esp + 0x18u) = 0u;
			MEM32(g_esp + 0x1Cu) = 0u;
			MEM32(g_esp + 0x20u) = 0u;
			MEM32(g_esp + 0x24u) = 0u;
			MEM32(g_esp + 0x28u) = 0u;
			MEM32(g_esp + 0xCu) = edi;
			eax = TurnToTargetSteeringReplace(turn_steering, data);
			Entity_turn_steering(entity_2) = eax;
			edx = EntityAI_state_flags(entity_ai) & ~0x12u;
			EntityAI_state_flags(entity_ai) = edx;
			eax = edx;
			if (Entity_move_steering(entity_2) != edi)
			{
				eax |= 4u;
				EntityAI_state_flags(entity_ai) = eax;
			}
		}
	}
	g_esp = g_esp + 0x68u;
	return eax;
}

/* Makes the three movement pattern figures, paths of eight points each that an AI flies round a target,
   and empties the counts of their six slots. */
void MovementPatternFiguresCreate(uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebp_2 = 0, ecx = 0, edx = 0, esi_2 = 0, family = 0, ignored = 0, ignored_2 = 0, node_handle = 0, position = 0, start_data = 0, start_data_size = 0, type = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x90u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_edi;
	x86_rep_stos32(g_esp + 0x18u, 0u, 0x20u);
	esi_2 = 0u;
	if (MovementPatternFigure1NodeMade == 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		eax = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MovementPatternFigure1Text_VA;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		MEM32(g_esp + 0x64u) = esi_2;
		MEM32(g_esp + 0x74u) = 0x3F800000u;
		MEM32(g_esp + 0x78u) = esi_2;
		MEM32(g_esp + 0x7Cu) = esi_2;
		MEM32(g_esp + 0x80u) = esi_2;
		MEM32(g_esp + 0x84u) = 0x3F800000u;
		MEM32(g_esp + 0x88u) = esi_2;
		MEM32(g_esp + 0x8Cu) = esi_2;
		MEM32(g_esp + 0x90u) = esi_2;
		MEM32(g_esp + 0x94u) = 0x3F800000u;
		x86_call(crt_strncpy, 0x000A7EA1u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80u;
		ecx = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xEu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		MEM32(g_esp + 0xA8u) = esi_2;
		MEM32(g_esp + 0xACu) = esi_2;
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
		MovementPatternFigure1Node = eax;
		g_esp = g_esp + 0x1Cu;
		if (eax != esi_2)
		{
			edx = g_esp + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x14u) = 0x44AF0000u;
			MEM32(g_esp + 0x18u) = 0xC0800000u;
			MEM32(g_esp + 0x1Cu) = 0xC44D0000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure1Node;
			eax = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x1Cu) = 0x42A00000u;
			MEM32(g_esp + 0x20u) = 0x40000000u;
			MEM32(g_esp + 0x24u) = 0x42F00000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure1Node;
			edx = g_esp + 0x1Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x24u) = 0xC4BB8000u;
			MEM32(g_esp + 0x28u) = 0x40800000u;
			MEM32(g_esp + 0x2Cu) = 0x43E10000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			edx = MovementPatternFigure1Node;
			ecx = g_esp + 0x24u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x2Cu) = 0xC1A00000u;
			MEM32(g_esp + 0x30u) = 0xC0800000u;
			MEM32(g_esp + 0x34u) = 0xC2C80000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure1Node;
			eax = g_esp + 0x2Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x34u) = 0x44A28000u;
			MEM32(g_esp + 0x38u) = 0xC0000000u;
			MEM32(g_esp + 0x3Cu) = 0x44228000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure1Node;
			edx = g_esp + 0x34u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x3Cu) = 0xC3C80000u;
			MEM32(g_esp + 0x40u) = 0x40800000u;
			MEM32(g_esp + 0x44u) = 0xC4960000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			edx = MovementPatternFigure1Node;
			ecx = g_esp + 0x3Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x44u) = 0x43480000u;
			MEM32(g_esp + 0x48u) = esi_2;
			MEM32(g_esp + 0x4Cu) = 0x44A28000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure1Node;
			eax = g_esp + 0x44u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x4Cu) = 0xC2C80000u;
			MEM32(g_esp + 0x50u) = 0xC0000000u;
			MEM32(g_esp + 0x54u) = esi_2;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			MovementPatternFigure1NodeUnused(0) = esi_2;
			MovementPatternFigure1NodeUnused(1) = esi_2;
			MovementPatternFigure1NodeUnused(2) = esi_2;
			MovementPatternFigure1NodeMade = 1u;
			g_esp = g_esp + 0x40u;
			x86_rep_stos32(MovementPatternFigureSlotUsers_VA, 0u, 6u);
		}
	}
	if (MovementPatternFigure3NodeMade == esi_2)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		edx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MovementPatternFigure3Text_VA;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		MEM32(g_esp + 0x64u) = esi_2;
		MEM32(g_esp + 0x74u) = 0x3F800000u;
		MEM32(g_esp + 0x78u) = 0u;
		MEM32(g_esp + 0x7Cu) = 0u;
		MEM32(g_esp + 0x80u) = 0u;
		MEM32(g_esp + 0x84u) = 0x3F800000u;
		MEM32(g_esp + 0x88u) = 0u;
		MEM32(g_esp + 0x8Cu) = 0u;
		MEM32(g_esp + 0x90u) = 0u;
		MEM32(g_esp + 0x94u) = 0x3F800000u;
		x86_call(crt_strncpy, 0x000A80B2u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80u;
		eax = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xEu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		MEM32(g_esp + 0xA8u) = esi_2;
		MEM32(g_esp + 0xACu) = esi_2;
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &edx);
		MovementPatternFigure3Node = eax;
		g_esp = g_esp + 0x1Cu;
		if (eax != esi_2)
		{
			ecx = g_esp + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x14u) = 0xC4160000u;
			MEM32(g_esp + 0x18u) = 0xC0800000u;
			MEM32(g_esp + 0x1Cu) = 0x43C80000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure3Node;
			edx = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x1Cu) = 0xC2C80000u;
			MEM32(g_esp + 0x20u) = 0x40000000u;
			MEM32(g_esp + 0x24u) = 0xC2C80000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			edx = MovementPatternFigure3Node;
			ecx = g_esp + 0x1Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x24u) = 0x44480000u;
			MEM32(g_esp + 0x28u) = 0x40800000u;
			MEM32(g_esp + 0x2Cu) = 0x43F00000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure3Node;
			eax = g_esp + 0x24u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x2Cu) = 0xC3070000u;
			MEM32(g_esp + 0x30u) = 0xC0800000u;
			MEM32(g_esp + 0x34u) = 0x42A40000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure3Node;
			edx = g_esp + 0x2Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x34u) = 0xC40B4000u;
			MEM32(g_esp + 0x38u) = 0xC0000000u;
			MEM32(g_esp + 0x3Cu) = 0xC43B8000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			edx = MovementPatternFigure3Node;
			ecx = g_esp + 0x34u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x3Cu) = 0xC3260000u;
			MEM32(g_esp + 0x40u) = 0x40800000u;
			MEM32(g_esp + 0x44u) = 0xC2B80000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure3Node;
			eax = g_esp + 0x3Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x44u) = 0x44140000u;
			MEM32(g_esp + 0x48u) = 0u;
			MEM32(g_esp + 0x4Cu) = 0xC4228000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure3Node;
			edx = g_esp + 0x44u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x4Cu) = 0x42540000u;
			MEM32(g_esp + 0x50u) = 0xC0000000u;
			MEM32(g_esp + 0x54u) = 0x43200000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			MovementPatternFigure3NodeUnused(0) = 0u;
			MovementPatternFigure3NodeUnused(1) = 0u;
			MovementPatternFigure3NodeUnused(2) = 0u;
			MovementPatternFigure3NodeMade = 1u;
			g_esp = g_esp + 0x40u;
			x86_rep_stos32(MovementPatternFigure1SlotUsers_VA, 0u, 6u);
		}
	}
	if (MovementPatternFigure4NodeMade == esi_2)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x40u;
		ecx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = MovementPatternFigure4Text_VA;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 0x64u) = esi_2;
		MEM32(g_esp + 0x74u) = 0x3F800000u;
		MEM32(g_esp + 0x78u) = 0u;
		MEM32(g_esp + 0x7Cu) = 0u;
		MEM32(g_esp + 0x80u) = 0u;
		MEM32(g_esp + 0x84u) = 0x3F800000u;
		MEM32(g_esp + 0x88u) = 0u;
		MEM32(g_esp + 0x8Cu) = 0u;
		MEM32(g_esp + 0x90u) = 0u;
		MEM32(g_esp + 0x94u) = 0x3F800000u;
		x86_call(crt_strncpy, 0x000A82D6u, 0);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x80u;
		edx = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xEu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0xBu;
		MEM32(g_esp + 0xA8u) = esi_2;
		MEM32(g_esp + 0xACu) = esi_2;
		family = MEM32(g_esp);
		type = MEM32(g_esp + 4u);
		start_data = MEM32(g_esp + 8u);
		start_data_size = MEM32(g_esp + 0xCu);
		GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &edx);
		MovementPatternFigure4Node = eax;
		g_esp = g_esp + 0x1Cu;
		if (eax != esi_2)
		{
			ecx = g_esp + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x14u) = 0x44794000u;
			MEM32(g_esp + 0x18u) = 0xC0800000u;
			MEM32(g_esp + 0x1Cu) = 0xC3FF0000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure4Node;
			edx = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x1Cu) = 0xC3480000u;
			MEM32(g_esp + 0x20u) = 0x40800000u;
			MEM32(g_esp + 0x24u) = 0u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			edx = MovementPatternFigure4Node;
			ecx = g_esp + 0x1Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x24u) = 0x448D4000u;
			MEM32(g_esp + 0x28u) = 0x40000000u;
			MEM32(g_esp + 0x2Cu) = 0x44354000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure4Node;
			eax = g_esp + 0x24u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x2Cu) = 0xC2C80000u;
			MEM32(g_esp + 0x30u) = 0xC0000000u;
			MEM32(g_esp + 0x34u) = 0xC3480000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure4Node;
			edx = g_esp + 0x2Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x34u) = 0xC3F40000u;
			MEM32(g_esp + 0x38u) = 0xC0800000u;
			MEM32(g_esp + 0x3Cu) = 0x44740000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			edx = MovementPatternFigure4Node;
			ecx = g_esp + 0x34u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x3Cu) = 0x43480000u;
			MEM32(g_esp + 0x40u) = 0xC0000000u;
			MEM32(g_esp + 0x44u) = 0xC46E0000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			ecx = MovementPatternFigure4Node;
			eax = g_esp + 0x3Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x44u) = 0x42CE0000u;
			MEM32(g_esp + 0x48u) = 0u;
			MEM32(g_esp + 0x4Cu) = 0x42F00000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			eax = MovementPatternFigure4Node;
			edx = g_esp + 0x44u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x4Cu) = 0xC475C000u;
			MEM32(g_esp + 0x50u) = 0xC0000000u;
			MEM32(g_esp + 0x54u) = 0x42C80000u;
			node_handle = MEM32(g_esp);
			position = MEM32(g_esp + 4u);
			PathNodeAddPoint(node_handle, position, &edx, &ebp_2);
			MovementPatternFigure4NodeUnused(3) = 0u;
			MovementPatternFigure4NodeUnused(4) = 0u;
			MovementPatternFigure4NodeUnused(5) = 0u;
			MovementPatternFigure4NodeMade = 1u;
			g_esp = g_esp + 0x40u;
			x86_rep_stos32(MovementPatternFigure2SlotUsers_VA, 0u, 6u);
		}
	}
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* Steps the AI's figure_point and says whether its figure_slot and the point are still valid, the eight
   not used up. */
uint32_t MovementPatternFigureAdvancePoint(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, entity_ai = 0, figure_point = 0, figure_slot = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	entity_ai = ai;
	t1 = EntityAI_figure_point(entity_ai) + 1u;
	EntityAI_figure_point(entity_ai) = t1;
	if ((int32_t)t1 < 0)
		EntityAI_figure_point(entity_ai) = 0;
	t2 = EntityAI_figure_kind(entity_ai);
	ecx = t2;
	if (t2 == 0u)
	{
		figure_slot = EntityAI_figure_slot(entity_ai);
		if ((int32_t)figure_slot >= 0 && (int32_t)figure_slot < 6)
		{
			figure_point = EntityAI_figure_point(entity_ai);
			if ((int32_t)figure_point >= 0 && (int32_t)figure_point < 8)
			{
				eax = 1u;
				return eax;
			}
		}
		eax = 0u;
		return eax;
	}
	t3 = ecx;
	ecx = t3 - 1u;
	if (t3 == 1u || ecx == 1u)
	{
		figure_slot = EntityAI_figure_slot(entity_ai);
		if ((int32_t)figure_slot < 0 || (int32_t)figure_slot >= 6)
		{
			eax = 0u;
			return eax;
		}
		figure_point = EntityAI_figure_point(entity_ai);
		if ((int32_t)figure_point < 0 || (int32_t)figure_point >= 8)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Destroys MovementPatternFigure1Node, MovementPatternFigure3Node and MovementPatternFigure4Node with
   GameObjectDestroy and clears their made flags. */
uint32_t MovementPatternFigureNodesDestroy(void)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = MovementPatternFigure1NodeMade;
	esi = 0u;
	if (eax != 0u)
	{
		eax = MovementPatternFigure1Node;
		handle = eax;
		GameObjectDestroy(handle, &eax, &ignored, &ignored_2);
		MovementPatternFigure1Node = esi;
		MovementPatternFigure1NodeMade = esi;
	}
	if (MovementPatternFigure3NodeMade != esi)
	{
		handle = MovementPatternFigure3Node;
		GameObjectDestroy(handle, &eax, &ignored, &ignored_2);
		MovementPatternFigure3Node = esi;
		MovementPatternFigure3NodeMade = esi;
	}
	if (MovementPatternFigure4NodeMade != esi)
	{
		handle = MovementPatternFigure4Node;
		GameObjectDestroy(handle, &eax, &ignored, &ignored_2);
		MovementPatternFigure4Node = esi;
		MovementPatternFigure4NodeMade = esi;
	}
	return eax;
}

/* Moves the AI's hold from one figure slot to another: takes one off the old slot's count, adds one to
   the new one's and keeps it in figure_kind and figure_slot. */
uint32_t EntityAISetSlot(uint32_t ai, uint32_t new_kind, uint32_t new_slot, uint32_t old_kind, uint32_t old_slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ecx = 0, entity_ai = 0, new_kind_2 = 0, new_slot_2 = 0, old_slot_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	t1 = old_kind;
	eax = t1;
	if (t1 == 0u)
	{
		old_slot_2 = old_slot;
		if ((int32_t)old_slot_2 >= 0 && (int32_t)old_slot_2 < 6)
		{
			overflow = 0u;
			eax = MovementPatternFigureSlotUsers(old_slot_2) - 1u;
			negative = eax >> 31;
			MovementPatternFigureSlotUsers(old_slot_2) = eax & ((negative ^ overflow) - 1u);
		}
	}
	else
	{
		t2 = eax;
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			old_slot_2 = old_slot;
			if ((int32_t)old_slot_2 >= 0 && (int32_t)old_slot_2 < 6)
			{
				overflow = 0u;
				eax = MovementPatternFigure1SlotUsers(old_slot_2) - 1u;
				negative = eax >> 31;
				MovementPatternFigure1SlotUsers(old_slot_2) = eax & ((negative ^ overflow) - 1u);
			}
		}
		else if (eax == 1u)
		{
			old_slot_2 = old_slot;
			if ((int32_t)old_slot_2 >= 0 && (int32_t)old_slot_2 < 6)
			{
				overflow = 0u;
				eax = MovementPatternFigure2SlotUsers(old_slot_2) - 1u;
				negative = eax >> 31;
				MovementPatternFigure2SlotUsers(old_slot_2) = eax & ((negative ^ overflow) - 1u);
			}
		}
	}
	new_kind_2 = new_kind;
	new_slot_2 = new_slot;
	t3 = new_kind_2;
	ecx = t3;
	if (t3 == 0u)
	{
		if ((int32_t)new_slot_2 >= 0 && (int32_t)new_slot_2 < 6)
			MovementPatternFigureSlotUsers(new_slot_2) = MovementPatternFigureSlotUsers(new_slot_2) + 1u;
		entity_ai = ai;
		EntityAI_figure_slot(entity_ai) = new_slot_2;
		EntityAI_figure_kind(entity_ai) = new_kind_2;
		return new_slot_2;
	}
	t4 = ecx;
	ecx = t4 - 1u;
	if (t4 == 1u)
	{
		if ((int32_t)new_slot_2 < 0 || (int32_t)new_slot_2 >= 6)
		{
			entity_ai = ai;
			EntityAI_figure_slot(entity_ai) = new_slot_2;
			EntityAI_figure_kind(entity_ai) = new_kind_2;
			return new_slot_2;
		}
		MovementPatternFigure1SlotUsers(new_slot_2) = MovementPatternFigure1SlotUsers(new_slot_2) + 1u;
		entity_ai = ai;
		EntityAI_figure_slot(entity_ai) = new_slot_2;
		EntityAI_figure_kind(entity_ai) = new_kind_2;
		return new_slot_2;
	}
	if (ecx != 1u || (int32_t)new_slot_2 < 0 || (int32_t)new_slot_2 >= 6)
	{
		entity_ai = ai;
		EntityAI_figure_slot(entity_ai) = new_slot_2;
		EntityAI_figure_kind(entity_ai) = new_kind_2;
		return new_slot_2;
	}
	MovementPatternFigure2SlotUsers(new_slot_2) = MovementPatternFigure2SlotUsers(new_slot_2) + 1u;
	entity_ai = ai;
	EntityAI_figure_slot(entity_ai) = new_slot_2;
	EntityAI_figure_kind(entity_ai) = new_kind_2;
	return new_slot_2;
}

/* The middle of EntityAISetSlot (0xA8570), entered at the point where it takes one off the count of an
   old index of kind 2 (the table at 0x26E280) before it adds one to the new one and stores the index at
   +0x2C4 and the kind at +0x2C8. Nothing calls it: the decompiler split it off, and the word 0xA8587 at
   0x2C1530 is not a table's but data that happens to hold the number. */
uint32_t EntityAISetSlotTail(uint32_t ecx, uint32_t ai, uint32_t new_kind, uint32_t new_slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ecx_2 = 0, edx = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = new_kind;
	MEM32(g_esp + 0xCu) = new_slot;
	if ((int32_t)ecx < 6)
	{
		overflow = 0u;
		eax = MovementPatternFigure2SlotUsers(ecx) - 1u;
		negative = eax >> 31;
		MovementPatternFigure2SlotUsers(ecx) = eax & ((negative ^ overflow) - 1u);
	}
	edx = MEM32(g_esp + 8u);
	eax = MEM32(g_esp + 0xCu);
	t1 = edx;
	ecx_2 = t1;
	if (t1 == 0u)
	{
		if ((int32_t)eax >= 0 && (int32_t)eax < 6)
			MovementPatternFigureSlotUsers(eax) = MovementPatternFigureSlotUsers(eax) + 1u;
		ecx_2 = MEM32(g_esp + 4u);
		MEM32(ecx_2 + 0x2C4u) = eax;
		MEM32(ecx_2 + 0x2C8u) = edx;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	t2 = ecx_2;
	ecx_2 = t2 - 1u;
	if (t2 == 1u)
	{
		if ((int32_t)eax < 0 || (int32_t)eax >= 6)
		{
			ecx_2 = MEM32(g_esp + 4u);
			MEM32(ecx_2 + 0x2C4u) = eax;
			MEM32(ecx_2 + 0x2C8u) = edx;
			g_esp = g_esp + 0x10u;
			return eax;
		}
		MovementPatternFigure1SlotUsers(eax) = MovementPatternFigure1SlotUsers(eax) + 1u;
		ecx_2 = MEM32(g_esp + 4u);
		MEM32(ecx_2 + 0x2C4u) = eax;
		MEM32(ecx_2 + 0x2C8u) = edx;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	if (ecx_2 != 1u || (int32_t)eax < 0 || (int32_t)eax >= 6)
	{
		ecx_2 = MEM32(g_esp + 4u);
		MEM32(ecx_2 + 0x2C4u) = eax;
		MEM32(ecx_2 + 0x2C8u) = edx;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	MovementPatternFigure2SlotUsers(eax) = MovementPatternFigure2SlotUsers(eax) + 1u;
	ecx_2 = MEM32(g_esp + 4u);
	MEM32(ecx_2 + 0x2C4u) = eax;
	MEM32(ecx_2 + 0x2C8u) = edx;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Gives the way an assigned path is gone along: -1, backward, when bit 9 of its flags is set, else 1. */
void AIAssignPathActionGetDirection(uint16_t flags, uint32_t sign_out)
{
	uint32_t sign_out_2 = 0;

	sign_out_2 = sign_out;
	if (sign_out_2 != 0u)
	{
		MEM32(sign_out_2) = 1u;
		if (((flags >> 8) & 2u) != 0u)
			MEM32(sign_out_2) = 0xFFFFFFFFu;
	}
}

/* Unused: AIAssignPathActionGetDirection entered 8 bytes in, past its test of the output pointer. */
void AIPathActionSetTargetSignFromFlags(uint32_t sign_out, uint16_t flags)
{
	MEM32(sign_out) = 1u;
	if (((flags >> 8) & 2u) != 0u)
		MEM32(sign_out) = 0xFFFFFFFFu;
}

/* Puts in destination a point 600 to 900 past the target (900 to 1200 for one that flies), on the line
   from the entity through it, and follows the target with it as offset. */
uint32_t AIFollowAtRandomOffset(uint32_t eax, uint32_t ai_data, uint32_t followed_handle, uint32_t target_handle)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, followed_handle_2 = 0, ignored = 0, ignored_2 = 0, object_handle = 0, offset = 0, out = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_1FFFF8 = 0, saved_followed_handle = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	saved_followed_handle = followed_handle;
	stack_1FFFF8 = target_handle;
	ebp = stack_1FFFF8;
	if (ebp != 0u)
	{
		entity_ai = ai_data;
		if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		entity = followed_handle;
		out = g_esp + 0x18u;
		entity_2 = entity;
		EntityCopyPosition(entity_2, out);
		MEM32(g_esp + 0x1Cu) = EntityAI_destination_BITS(entity_ai)[1];
		x86_call(vcRandom_entry, 0x000A8FDFu, 0);
		eax_2 = g_eax;
		ignored = g_ecx;
		object_handle = ebp;
		edi = x86_urem64(0u, eax_2, 0x12Cu) + 0x258u;
		stack_1FFFF8 = edi;
		eax_2 = ObjectHandleWalks(object_handle);
		if (eax_2 == 0u)
			stack_1FFFF8 = edi + 0x12Cu;
		vector = g_esp + 0xCu;
		object_handle = ebp;
		ObjectHandleGetPosition(object_handle, vector);
		stack_2C = entity + 8u;
		stack = g_esp + 0xCu;
		stack_30 = g_esp;
		ebx = stack;
		ecx = stack_2C;
		eax_2 = stack_30;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		vector_2 = g_esp;
		VectorNormalize(ecx, vector_2, &ignored_2, &ebx, &ebp, &ignored64);
		f0 = (double)(int32_t)stack_1FFFF8;
		stack = g_esp;
		stack_2C = g_esp + 0xCu;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp) * f0);
		stack_1FFFF8 = g_esp + 0xCu;
		MEMF(g_esp + 8u) = (float)x87_round(f0 * FLOAT_AT(g_esp + 8u));
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) * 5.0);
		ebx = stack_2C;
		ecx = stack;
		eax_2 = stack_1FFFF8;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t2;
		ecx = MEM32(g_esp + 0xCu);
		eax = entity_ai + 0x58u;
		offset = eax;
		EntityAI_destination_BITS(entity_ai)[1] = MEM32(g_esp + 0x10u);
		followed_handle_2 = ebp;
		MEM32(eax) = ecx;
		entity_2 = saved_followed_handle;
		entity_ai_2 = entity_ai;
		EntityAI_destination_BITS(entity_ai)[2] = MEM32(g_esp + 0x14u);
		eax = EntityStartFollowAtOffset(eax, entity_ai_2, entity_2, followed_handle_2, offset);
	}
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Follows the AI's target, 150 ahead of it. */
uint32_t AIFollowTargetAtOffset(uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, offset = 0, owner = 0, owner_2 = 0;

	entity_ai = object;
	owner = EntityAI_owner(entity_ai);
	g_esp = g_esp - 0xCu;
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_3 = entity_2;
	owner_2 = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner_2, entity_3, &eax, &ignored);
	esi = eax;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0x43160000u;
		if (esi != 0u)
		{
			offset = g_esp;
			followed_handle = esi;
			entity_3 = entity_2;
			entity_ai_2 = entity_ai;
			eax = EntityStartFollowAtOffset(eax, entity_ai_2, entity_3, followed_handle, offset);
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Follows the AI's target at a random offset (AIFollowAtRandomOffset), unless it already has a move
   under way. */
uint32_t AIFollowTargetAtRandomOffset(uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	entity_ai = object;
	eax = EntityAI_owner(entity_ai);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if ((MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
	{
		entity_2 = entity;
		owner = EntityAI_owner(entity_ai);
		ObjectGetTargetHandle(owner, entity_2, &eax, &ignored);
		esi = eax;
		handle = esi;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax != 0u)
		{
			target_handle = esi;
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			eax = AIFollowAtRandomOffset(eax, entity_ai_2, entity_2, target_handle);
		}
	}
	return eax;
}

/* Follows the assigned_target, 150 ahead of it. */
uint32_t AIFollowAssignedTargetAtOffset(uint32_t object)
{
	uint32_t assigned_target = 0, eax = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, followed_handle = 0, ignored = 0, ignored_2 = 0, offset = 0, owner = 0;

	entity_ai = object;
	owner = EntityAI_owner(entity_ai);
	g_esp = g_esp - 0xCu;
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	assigned_target = EntityAI_assigned_target(entity_ai);
	ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		eax = EntityAI_assigned_target(entity_ai);
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0x43160000u;
		if (eax != 0u)
		{
			offset = g_esp;
			followed_handle = eax;
			entity_3 = entity_2;
			entity_ai_2 = entity_ai;
			eax = EntityStartFollowAtOffset(eax, entity_ai_2, entity_3, followed_handle, offset);
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Follows the assigned_target at a random offset, unless landed or already moving. */
uint32_t AIFollowAssignedTargetAtRandomOffset(uint32_t object)
{
	uint32_t assigned_target = 0, assigned_target_2 = 0, eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0;

	entity_ai = object;
	eax = EntityAI_owner(entity_ai);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
	{
		assigned_target = EntityAI_assigned_target(entity_ai);
		ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
		if (eax != 0u)
		{
			assigned_target_2 = EntityAI_assigned_target(entity_ai);
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			eax = AIFollowAtRandomOffset(eax, entity_ai_2, entity_2, assigned_target_2);
		}
	}
	return eax;
}

/* Gives the place of a figure's point (0 to 7) turned for a slot (0 to 5): the first figure by the
   slot's heading and a random tilt, the other two by the slot's three angles. Says whether the numbers
   were valid. */
uint32_t MovementPatternFigureGetWorldPoint(uint32_t figure, uint32_t slot, uint32_t point_index, uint32_t world_point)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, node_handle = 0, out = 0, pitch = 0, point = 0, point_index_2 = 0, position = 0, roll = 0, rotation = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, saved_world_point = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x24u;
	saved_world_point = world_point;
	eax = slot;
	if ((int32_t)eax < 0)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	point_index_2 = point_index;
	if ((int32_t)point_index_2 < 0)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	t1 = figure;
	ecx = t1;
	if (t1 == 0u)
	{
		if ((int32_t)eax >= 6 || (int32_t)point_index_2 >= 8)
		{
			eax = 0u;
			g_esp = g_esp + 0x24u;
			return eax;
		}
		esi = MovementPatternFigure1Node;
		ecx = eax * 3u;
		stack_30 = float_to_bits((float)FLOAT_AT(ecx * 4u + MovementPatternFigure1SlotAngles_VA));
		g_ecx = ecx;
		x86_call(vcRandomSpread_entry, 0x000A939Eu, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		stack_2C = float_to_bits((float)x87_round(f0 * 1e+01));
		x86_call(vcRandomSpread_entry, 0x000A93ADu, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		stack = float_to_bits((float)x87_round(f0 * 1e+01));
	}
	else
	{
		t2 = ecx;
		ecx = t2 - 1u;
		if (t2 == 1u)
		{
			if ((int32_t)eax >= 6 || (int32_t)point_index_2 >= 8)
			{
				eax = 0u;
				g_esp = g_esp + 0x24u;
				return eax;
			}
			esi = MovementPatternFigure3Node;
			eax = (eax * 3u) << 2;
			stack_30 = MEM32(eax + MovementPatternFigure3SlotAngles_VA);
			stack_2C = MEM32(eax + (MovementPatternFigure3SlotAngles_VA + 0x4u));
			stack = MEM32(eax + (MovementPatternFigure3SlotAngles_VA + 0x8u));
		}
		else
		{
			if (ecx != 1u || (int32_t)eax >= 6 || (int32_t)point_index_2 >= 8)
			{
				eax = 0u;
				g_esp = g_esp + 0x24u;
				return eax;
			}
			esi = MovementPatternFigure4Node;
			eax = (eax * 3u) << 2;
			stack_30 = MEM32(eax + MovementPatternFigure4SlotAngles_VA);
			stack_2C = MEM32(eax + (MovementPatternFigure4SlotAngles_VA + 0x4u));
			stack = MEM32(eax + (MovementPatternFigure4SlotAngles_VA + 0x8u));
		}
	}
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	node_handle = esi;
	eax = NodeGetOwnPart(node_handle);
	roll = stack;
	esi = eax;
	pitch = stack_2C;
	heading = stack_30;
	out = g_esp;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	position = ebx + 0x7Cu;
	point = (point_index_2 << 5) + MEM32(esi + 8u);
	rotation = g_esp;
	out = saved_world_point;
	x86_call(vcTransformPoint_entry, 0x000A9414u, 4, out, rotation, point, position);
	ignored_2 = g_edx;
	eax = 1u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Starts the AI over on the first figure, on a slot nobody holds or the least held one. */
uint32_t MovementPatternFigureAssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, figure_kind = 0, figure_slot = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	edx = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	eax = 0x989680u;
	ecx = 0u;
	do
	{
		if ((int32_t)MovementPatternFigureSlotUsers(ecx) <= 0)
		{
			edx = ecx;
			if (ecx != 0xFFFFFFFFu)
			{
				old_slot = figure_slot;
				old_kind = figure_kind;
				new_slot = edx;
				new_kind = 0u;
				entity_ai_2 = entity_ai;
				eax = EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
				return eax;
			}
			break;
		}
		ecx++;
	} while ((int32_t)ecx < 6);
	ecx = MovementPatternFigureSlotUsers(0);
	if ((int32_t)ecx < 0x989680)
	{
		eax = ecx;
		edx = 0u;
	}
	ecx = MovementPatternFigureSlotUsers(1);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		edx = 1u;
	}
	ecx = MovementPatternFigureSlotUsers(2);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		edx = 2u;
	}
	ecx = MovementPatternFigureSlotUsers(3);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		edx = 3u;
	}
	ecx = MovementPatternFigureSlotUsers(4);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		edx = 4u;
	}
	if ((int32_t)eax <= (int32_t)MovementPatternFigureSlotUsers(5))
	{
		if (edx != 0xFFFFFFFFu)
		{
			old_slot = figure_slot;
			old_kind = figure_kind;
			new_slot = edx;
			new_kind = 0u;
			entity_ai_2 = entity_ai;
			eax = EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
		}
		return eax;
	}
	old_slot = figure_slot;
	old_kind = figure_kind;
	new_slot = 5u;
	new_kind = 0u;
	entity_ai_2 = entity_ai;
	eax = EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
	return eax;
}

/* The same for the second movement pattern (MovementPatternFigure1SlotUsers,
   MovementPatternFigure1WorldPointApply's). */
uint32_t MovementPatternFigure1AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, figure_kind = 0, figure_slot = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	edx = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	ecx = 0x989680u;
	eax = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure1SlotUsers(eax) <= 0)
		{
			edx = eax;
			if (eax != 0xFFFFFFFFu)
			{
				old_slot = figure_slot;
				old_kind = figure_kind;
				new_slot = edx;
				new_kind = 1u;
				entity_ai_2 = entity_ai;
				eax = EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
				return eax;
			}
			break;
		}
		eax++;
	} while ((int32_t)eax < 6);
	eax = MovementPatternFigure1SlotUsers(0);
	if ((int32_t)eax < 0x989680)
	{
		ecx = eax;
		edx = 0u;
	}
	eax = MovementPatternFigure1SlotUsers(1);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 1u;
	}
	eax = MovementPatternFigure1SlotUsers(2);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 2u;
	}
	eax = MovementPatternFigure1SlotUsers(3);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 3u;
	}
	eax = MovementPatternFigure1SlotUsers(4);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 4u;
	}
	if ((int32_t)ecx <= (int32_t)MovementPatternFigure1SlotUsers(5))
	{
		if (edx != 0xFFFFFFFFu)
		{
			old_slot = figure_slot;
			old_kind = figure_kind;
			new_slot = edx;
			new_kind = 1u;
			entity_ai_2 = entity_ai;
			eax = EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
		}
		return eax;
	}
	old_slot = figure_slot;
	old_kind = figure_kind;
	new_slot = 5u;
	new_kind = 1u;
	entity_ai_2 = entity_ai;
	eax = EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
	return eax;
}

/* Starts the AI over on the third figure, on a slot nobody holds or the least held one. */
void MovementPatternFigure2AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, figure_kind = 0, figure_slot = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	edx = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	ecx = 0x989680u;
	eax = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure2SlotUsers(eax) <= 0)
		{
			edx = eax;
			if (eax != 0xFFFFFFFFu)
			{
				old_slot = figure_slot;
				old_kind = figure_kind;
				new_slot = edx;
				new_kind = 2u;
				entity_ai_2 = entity_ai;
				EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
				return;
			}
			break;
		}
		eax++;
	} while ((int32_t)eax < 6);
	eax = MovementPatternFigure2SlotUsers(0);
	if ((int32_t)eax < 0x989680)
	{
		ecx = eax;
		edx = 0u;
	}
	eax = MovementPatternFigure2SlotUsers(1);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 1u;
	}
	eax = MovementPatternFigure2SlotUsers(2);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 2u;
	}
	eax = MovementPatternFigure2SlotUsers(3);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 3u;
	}
	eax = MovementPatternFigure2SlotUsers(4);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		edx = 4u;
	}
	if ((int32_t)ecx <= (int32_t)MovementPatternFigure2SlotUsers(5))
	{
		if (edx != 0xFFFFFFFFu)
		{
			old_slot = figure_slot;
			old_kind = figure_kind;
			new_slot = edx;
			new_kind = 2u;
			entity_ai_2 = entity_ai;
			EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
		}
		return;
	}
	old_slot = figure_slot;
	old_kind = figure_kind;
	new_slot = 5u;
	new_kind = 2u;
	entity_ai_2 = entity_ai;
	EntityAISetSlot(entity_ai_2, new_kind, new_slot, old_kind, old_slot);
}

/* Flies the AI to the next point of the first figure round target, taking a slot when it has none or has
   used up its eight points, and keeps that point, two radii higher, as the offset it follows at. */
uint32_t MovementPatternFigureWorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	uint32_t eax_2 = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, figure = 0, figure_point = 0, followed_handle = 0, offset = 0, slot = 0, target_handle_2 = 0, world_point = 0;
	uint32_t saved_owner = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_owner = owner;
	target_handle_2 = target_handle;
	if (target_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_ai = object;
	entity_ai_2 = entity_ai;
	eax_2 = MovementPatternFigureAdvancePoint(entity_ai_2);
	if (eax_2 == 0u)
	{
		entity_ai_2 = entity_ai;
		MovementPatternFigureAssignLeastUsedSlot(entity_ai_2);
	}
	eax = EntityAI_figure_slot(entity_ai);
	if ((int32_t)eax >= 0)
	{
		world_point = g_esp;
		figure_point = EntityAI_figure_point(entity_ai);
		slot = eax;
		figure = 0u;
		MovementPatternFigureGetWorldPoint(figure, slot, figure_point, world_point);
		eax = saved_owner;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(eax)));
		offset = g_esp;
		followed_handle = target_handle_2;
		entity = eax;
		entity_ai_2 = entity_ai;
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 + f0) + FLOAT_AT(g_esp + 4u));
		eax = EntityStartFollowAtOffset(eax, entity_ai_2, entity, followed_handle, offset);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* MovementPatternFigureWorldPointApply for the second figure. */
uint32_t MovementPatternFigure1WorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	uint32_t eax_2 = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, figure = 0, figure_point = 0, followed_handle = 0, offset = 0, slot = 0, target_handle_2 = 0, world_point = 0;
	uint32_t saved_owner = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_owner = owner;
	target_handle_2 = target_handle;
	if (target_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_ai = object;
	entity_ai_2 = entity_ai;
	eax_2 = MovementPatternFigureAdvancePoint(entity_ai_2);
	if (eax_2 == 0u)
	{
		entity_ai_2 = entity_ai;
		MovementPatternFigure1AssignLeastUsedSlot(entity_ai_2);
	}
	eax = EntityAI_figure_slot(entity_ai);
	if ((int32_t)eax >= 0)
	{
		world_point = g_esp;
		figure_point = EntityAI_figure_point(entity_ai);
		slot = eax;
		figure = 1u;
		MovementPatternFigureGetWorldPoint(figure, slot, figure_point, world_point);
		eax = saved_owner;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(eax)));
		offset = g_esp;
		followed_handle = target_handle_2;
		entity = eax;
		entity_ai_2 = entity_ai;
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 + f0) + FLOAT_AT(g_esp + 4u));
		eax = EntityStartFollowAtOffset(eax, entity_ai_2, entity, followed_handle, offset);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* MovementPatternFigureWorldPointApply for the third figure. */
uint32_t MovementPatternFigure2WorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	uint32_t eax_2 = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, figure = 0, figure_point = 0, followed_handle = 0, offset = 0, slot = 0, target_handle_2 = 0, world_point = 0;
	uint32_t saved_owner = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_owner = owner;
	target_handle_2 = target_handle;
	if (target_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_ai = object;
	entity_ai_2 = entity_ai;
	eax_2 = MovementPatternFigureAdvancePoint(entity_ai_2);
	if (eax_2 == 0u)
	{
		entity_ai_2 = entity_ai;
		MovementPatternFigure2AssignLeastUsedSlot(entity_ai_2);
	}
	eax = EntityAI_figure_slot(entity_ai);
	if ((int32_t)eax >= 0)
	{
		world_point = g_esp;
		figure_point = EntityAI_figure_point(entity_ai);
		slot = eax;
		figure = 2u;
		MovementPatternFigureGetWorldPoint(figure, slot, figure_point, world_point);
		eax = saved_owner;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(eax)));
		offset = g_esp;
		followed_handle = target_handle_2;
		entity = eax;
		entity_ai_2 = entity_ai;
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 + f0) + FLOAT_AT(g_esp + 4u));
		eax = EntityStartFollowAtOffset(eax, entity_ai_2, entity, followed_handle, offset);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Flies the first figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigureApply(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, owner_2 = 0, target_handle = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_3 = entity_2;
	owner_2 = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner_2, entity_3, &eax_2, &ignored);
	esi = eax_2;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		target_handle = esi;
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		eax = MovementPatternFigureWorldPointApply(eax, entity_ai_2, entity_3, target_handle);
	}
	return eax;
}

/* Flies the second figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigure1Apply(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, owner_2 = 0, target_handle = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_3 = entity_2;
	owner_2 = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner_2, entity_3, &eax_2, &ignored);
	esi = eax_2;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		target_handle = esi;
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		eax = MovementPatternFigure1WorldPointApply(eax, entity_ai_2, entity_3, target_handle);
	}
	return eax;
}

/* Flies the third figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigure2Apply(uint32_t eax, uint32_t ai)
{
	uint32_t eax_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, owner_2 = 0, target_handle = 0;

	entity_ai = ai;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_3 = entity_2;
	owner_2 = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner_2, entity_3, &eax_2, &ignored);
	esi = eax_2;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		target_handle = esi;
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		eax = MovementPatternFigure2WorldPointApply(eax, entity_ai_2, entity_3, target_handle);
	}
	return eax;
}

/* Flies the second figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigure1WorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t assigned_target = 0, assigned_target_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	assigned_target = EntityAI_assigned_target(entity_ai);
	ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		assigned_target_2 = EntityAI_assigned_target(entity_ai);
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		eax = MovementPatternFigure1WorldPointApply(eax, entity_ai_2, entity_3, assigned_target_2);
	}
	return eax;
}

/* Flies the third figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigure2WorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t assigned_target = 0, assigned_target_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	assigned_target = EntityAI_assigned_target(entity_ai);
	ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		assigned_target_2 = EntityAI_assigned_target(entity_ai);
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		eax = MovementPatternFigure2WorldPointApply(eax, entity_ai_2, entity_3, assigned_target_2);
	}
	return eax;
}

/* Flies the first figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigureWorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t assigned_target = 0, assigned_target_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	assigned_target = EntityAI_assigned_target(entity_ai);
	ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		assigned_target_2 = EntityAI_assigned_target(entity_ai);
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		eax = MovementPatternFigureWorldPointApply(eax, entity_ai_2, entity_3, assigned_target_2);
	}
	return eax;
}

/* Moves an AI that is not landed toward a target, to a point short of it by standoff less four radii, by
   the path graph when it moves along paths; a point within four radii of the present destination is not
   taken. */
void AIMoveTowardTarget(uint32_t ai_data, uint32_t target_handle, uint32_t arg2)
{
	uint32_t a = 0, ai = 0, b = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, owner_entity = 0, point = 0, radius_scale = 0, speed = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, saved_edi = 0, saved_arg2 = 0, saved_target_handle = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = ai_data;
	saved_target_handle = target_handle;
	saved_arg2 = arg2;
	entity = stack_200000;
	if ((MEM8(Entity_spec_VA(entity)) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	eax = Entity_orientation_BITS(entity)[5];
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_target_handle;
	handle = edi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if ((MEM8(Entity_spec_VA(entity)) & 8u) == 0u)
	{
		vector_2 = g_esp + 0x18u;
		object_handle = edi;
		ObjectHandleGetPosition(object_handle, vector_2);
		edi = esi + 8u;
		saved_edi = edi;
		stack_2C = g_esp + 0x18u;
		stack_200000 = g_esp + 0xCu;
		ebx = stack_2C;
		ecx = saved_edi;
		eax = stack_200000;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		vector = g_esp + 0xCu;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &entity, &ignored64);
		b = edi;
		a = g_esp + 0x18u;
		f0 = VectorDistance(a, b);
		stack = g_esp + 0xCu;
		saved_edi = edi;
		stack_2C = g_esp;
		stack_200000 = float_to_bits((float)x87_round(f0 - x87_round(x87_float(saved_arg2) - x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) * 4.0))));
		ebx = stack;
		ecx = saved_edi;
		eax = stack_2C;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_200000)) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		edi = entity + 0x58u;
		b = edi;
		a = g_esp;
		f0 = VectorDistance(a, b);
		if (!(x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) * 4.0) > f0))
		{
			ecx = MEM32(g_esp + 4u);
			edx = MEM32(g_esp + 8u);
			radius_scale = 0u;
			speed = 0x3F4CCCCDu;
			point = edi;
			owner_entity = esi;
			ai = entity;
			MEM32(edi) = MEM32(g_esp);
			MEM32(entity + 0x5Cu) = ecx;
			MEM32(entity + 0x60u) = edx;
			EntityMoveAndTurnToPoint(eax, ai, owner_entity, point, speed, radius_scale);
		}
		g_esp = g_esp + 0x24u;
		return;
	}
	followed_handle = edi;
	entity_3 = esi;
	entity_2 = entity;
	EntityFollowPathToPoint(entity, entity_2, entity_3, followed_handle);
	g_esp = g_esp + 0x24u;
}

/* Sends the AI all the way to the target, turned to it, by the path graph when it moves along paths. */
uint32_t AIApproachTarget(uint32_t ebp, uint32_t object, uint32_t target_handle)
{
	uint32_t eax = 0, ebx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, owner = 0, point = 0, radius_scale = 0, speed = 0, vector = 0;
	uint32_t saved_target_handle = 0;

	g_esp = g_esp - 0xCu;
	saved_target_handle = target_handle;
	entity_ai = object;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ebx = saved_target_handle;
	handle = ebx;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 8u) == 0u)
	{
		vector = g_esp;
		object_handle = ebx;
		eax = ObjectHandleGetPosition(object_handle, vector);
		radius_scale = 0u;
		speed = 0x3F800000u;
		point = g_esp;
		entity_3 = entity_2;
		entity_ai_2 = entity_ai;
		EntityAI_move_flags(entity_ai) |= 1u;
		eax = EntityMoveAndTurnToPoint(eax, entity_ai_2, entity_3, point, speed, radius_scale);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	followed_handle = ebx;
	entity_3 = entity_2;
	entity_ai_2 = entity_ai;
	eax = EntityFollowPathToPoint(ebp, entity_ai_2, entity_3, followed_handle);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* When the target is alive and distance is limit or more, moves toward it as far as limit
   (AIMoveTowardTarget); says whether it did. */
uint32_t AIMoveTowardTargetIfBeyond(uint32_t object, uint32_t limit, uint32_t target_handle, uint32_t distance)
{
	uint32_t arg2 = 0, eax = 0, entity = 0, entity_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle_2 = 0, target_handle_3 = 0;
	uint32_t saved_distance = 0, saved_limit = 0, saved_object = 0;

	saved_object = object;
	saved_limit = limit;
	saved_distance = distance;
	target_handle_2 = target_handle;
	handle = target_handle_2;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u || !(x87_float(saved_distance) >= x87_float(saved_limit)))
	{
		eax = 0u;
		return eax;
	}
	entity_2 = saved_object;
	Entity_velocity_BITS(entity_2)[1] |= 6u;
	arg2 = saved_limit;
	target_handle_3 = target_handle_2;
	entity = entity_2;
	AIMoveTowardTarget(entity, target_handle_3, arg2);
	eax = 1u;
	return eax;
}

/* For the level's "AI Land" action: unless the AI has landed already, takes it off its path, sends it to
   the landing node (by the path graph when it moves along paths), turned to the node's heading, and
   leaves orders for its arrival. */
void AIStartLanding(uint32_t ebp, uint32_t object, uint32_t owner_entity, uint32_t point)
{
	uint32_t eax = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, heading = 0, ignored = 0, matrix = 0, out = 0, owner = 0, pitch = 0, position = 0, radius_scale = 0, roll = 0, speed = 0, use_point = 0;
	uint32_t saved_point = 0, saved_owner_entity = 0;

	g_esp = g_esp - 0x18u;
	saved_owner_entity = owner_entity;
	saved_point = point;
	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	entity_ai_2 = entity_ai;
	AILeavePath(entity_ai_2);
	eax = EntityAI_flags(entity_ai);
	edi = saved_point;
	entity = saved_owner_entity;
	if ((eax & 0x40u) == 0u)
	{
		if ((eax & 8u) == 0u)
		{
			radius_scale = 0x40400000u;
			speed = 0x3F800000u;
			point = edi;
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			EntityMoveAndTurnToPoint(eax, entity_ai_2, entity_2, point, speed, radius_scale);
		}
		else
		{
			position = edi;
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			EntityAI_state_flags(entity_ai) |= 0x400000u;
			EntityStepAlongPath(entity_ai_2, entity_2, position, &ignored, &ebp);
		}
	}
	roll = g_esp + 8u;
	pitch = g_esp + 4u;
	heading = g_esp;
	matrix = edi + 0xCu;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	pitch = MEM32(g_esp + 4u);
	heading = MEM32(g_esp);
	out = g_esp + 0xCu;
	VectorSetFromHeadingPitch(out, heading, pitch);
	use_point = 0u;
	position = g_esp + 0xCu;
	entity_2 = entity;
	owner = EntityAI_owner(entity_ai);
	EntityReplaceTurnToTargetSteering(ignored, owner, entity_2, position, use_point);
	if (Entity_move_steering(entity) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	ecx = 4u;
	EntityAI_state_flags(entity_ai) |= 4u;
	EntityAI_unused_head(entity_ai)[2] = 1u;
	if ((MEM8(edi + 0x30u) & 1u) != 0u)
		EntityAI_unused_head(entity_ai)[2] = 0x41u;
	if ((MEM8(edi + 0x30u) & 2u) != 0u)
		EntityAI_unused_head(entity_ai)[2] |= ecx;
	g_esp = g_esp + 0x18u;
}

/* For the level's "AI TakeOff" action: takes the AI off its path, clears its landed flag, sends it to
   the take-off node (by the path graph when it moves along paths), turned to the node's heading, and
   leaves orders for its arrival. */
void AIStartTakeOff(uint32_t ebp, uint32_t object, uint32_t owner_entity, uint32_t point)
{
	uint32_t eax = 0, ebx = 0, edx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, heading = 0, ignored = 0, matrix = 0, out = 0, owner = 0, pitch = 0, position = 0, radius_scale = 0, roll = 0, speed = 0, use_point = 0;
	uint32_t saved_point = 0, saved_owner_entity = 0;

	g_esp = g_esp - 0x18u;
	saved_owner_entity = owner_entity;
	saved_point = point;
	entity_ai = object;
	entity_ai_2 = entity_ai;
	AILeavePath(entity_ai_2);
	ebx = saved_point;
	entity = saved_owner_entity;
	edx = EntityAI_flags(entity_ai) & ~0x40u;
	eax = edx;
	EntityAI_flags(entity_ai) = edx;
	if (0u == 0u)
	{
		if ((eax & 8u) == 0u)
		{
			radius_scale = 0x40400000u;
			speed = 0x3F800000u;
			point = ebx;
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			EntityMoveAndTurnToPoint(eax, entity_ai_2, entity_2, point, speed, radius_scale);
		}
		else
		{
			position = ebx;
			entity_2 = entity;
			entity_ai_2 = entity_ai;
			EntityAI_state_flags(entity_ai) |= 0x400000u;
			EntityStepAlongPath(entity_ai_2, entity_2, position, &ignored, &ebp);
		}
	}
	roll = g_esp + 8u;
	pitch = g_esp + 4u;
	heading = g_esp;
	matrix = ebx + 0xCu;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	pitch = MEM32(g_esp + 4u);
	heading = MEM32(g_esp);
	out = g_esp + 0xCu;
	VectorSetFromHeadingPitch(out, heading, pitch);
	use_point = 0u;
	position = g_esp + 0xCu;
	entity_2 = entity;
	owner = EntityAI_owner(entity_ai);
	EntityReplaceTurnToTargetSteering(ignored, owner, entity_2, position, use_point);
	if (Entity_move_steering(entity) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	eax = 4u;
	EntityAI_state_flags(entity_ai) |= 4u;
	EntityAI_unused_head(entity_ai)[2] = 9u;
	if ((MEM8(ebx + 0x30u) & 1u) != 0u)
		EntityAI_unused_head(entity_ai)[2] = 0x49u;
	if ((MEM8(ebx + 0x30u) & 2u) != 0u)
		EntityAI_unused_head(entity_ai)[2] |= eax;
	g_esp = g_esp + 0x18u;
}

/* Actions 0x01 and 0x03, in no rule of aidata.spt: unless told to stay, starts activity 2, moving to its
   target, and nothing more. */
uint32_t AIActionStartMovingToTarget(uint32_t ai)
{
	uint32_t activity = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
	{
		activity = 2u;
		entity_ai_2 = entity_ai;
		entity_ai = AIStartActivity(entity_ai_2, activity);
	}
	return entity_ai;
}

/* The MoveWithinBattleRange and MoveWithinRange_AttendActivityRad action: unless told to stay, starts
   activity 2 and moves toward a live target while it is farther than the lesser of battle_range and the
   gun's range. */
uint32_t AIActionMoveWithinRange(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, eax_2 = 0, ebx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, gun_spec = 0, handle = 0, ignored = 0, ignored_2 = 0, limit = 0, owner = 0, range = 0, target_distance = 0, target_handle = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	entity_ai = stack;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u)
		return eax;
	entity = entity_2;
	owner = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner, entity, &eax_2, &ignored);
	ebx = eax_2;
	handle = ebx;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return eax;
	activity = 2u;
	entity_ai_2 = entity_ai;
	eax = AIStartActivity(entity_ai_2, activity);
	if (eax == 0u)
		return eax;
	gun_spec = Entity_gun_spec(entity_2);
	if (gun_spec == 0u)
	{
		target_distance = EntityAI_target_distance_BITS(entity_ai);
		target_handle = ebx;
		limit = float_to_bits((float)(double)(int32_t)EntityAI_battle_range(entity_ai));
		entity_ai_2 = entity_ai;
		eax = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
		return eax;
	}
	range = WeaponSpec_range(gun_spec);
	if (FLOAT_AT(range) == 0.0f)
	{
		target_distance = EntityAI_target_distance_BITS(entity_ai);
		target_handle = ebx;
		limit = float_to_bits((float)(double)(int32_t)EntityAI_battle_range(entity_ai));
		entity_ai_2 = entity_ai;
		eax = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
		return eax;
	}
	f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
	if (!(f0 < FLOAT_AT(range)))
	{
		target_distance = EntityAI_target_distance_BITS(entity_ai);
		target_handle = ebx;
		limit = MEM32(range);
		entity_ai_2 = entity_ai;
		eax_2 = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
		return eax_2;
	}
	stack = float_to_bits((float)f0);
	target_distance = EntityAI_target_distance_BITS(entity_ai);
	target_handle = ebx;
	limit = stack;
	entity_ai_2 = entity_ai;
	eax_2 = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
	return eax_2;
}

/* The MoveTowardsTarget_NotVisible rules' action: unless told to stay, starts activity 2 and moves in
   until as near as the gun's minimum range (at most battle_range), or, with none, two radii. */
uint32_t AIActionMoveTowardsTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, eax_2 = 0, ebx = 0, ecx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, gun_spec = 0, ignored = 0, limit = 0, owner = 0, radius = 0, spec = 0, target_distance = 0, target_handle = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	entity_ai = stack;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
		{
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax, &ignored);
			ebx = eax;
			if (ebx != 0u)
			{
				activity = 2u;
				entity_ai_2 = entity_ai;
				eax = AIStartActivity(entity_ai_2, activity);
				if (eax == 0u)
					return eax;
				gun_spec = Entity_gun_spec(entity_2);
				if (gun_spec != 0u)
				{
					ecx = MEM32(gun_spec + 0x4u);
					if (FLOAT_AT(ecx) > 0.0f)
					{
						f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
						if (!(f0 < FLOAT_AT(ecx)))
						{
							target_distance = EntityAI_target_distance_BITS(entity_ai);
							target_handle = ebx;
							limit = MEM32(ecx);
							entity_ai_2 = entity_ai;
							eax_2 = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
							return eax_2;
						}
						stack = float_to_bits((float)f0);
						target_distance = EntityAI_target_distance_BITS(entity_ai);
						target_handle = ebx;
						limit = stack;
						entity_ai_2 = entity_ai;
						eax_2 = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
						return eax_2;
					}
				}
				spec = Entity_spec(entity_2);
				if (spec != 0u)
				{
					radius = EntitySpec_radius(spec);
					if (radius == 0u || !(FLOAT_AT(radius) > 0.0f))
					{
						target_distance = EntityAI_target_distance_BITS(entity_ai);
						target_handle = ebx;
						limit = float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(entity_ai) * 0.25));
						entity_ai_2 = entity_ai;
						eax = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
						return eax;
					}
					f0 = FLOAT_AT(radius);
					target_distance = EntityAI_target_distance_BITS(entity_ai);
					target_handle = ebx;
					limit = float_to_bits((float)x87_round(f0 + f0));
					entity_ai_2 = entity_ai;
					eax_2 = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
					return eax_2;
				}
				target_distance = EntityAI_target_distance_BITS(entity_ai);
				target_handle = ebx;
				limit = float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(entity_ai) * 0.25));
				entity_ai_2 = entity_ai;
				eax = AIMoveTowardTargetIfBeyond(entity_ai_2, limit, target_handle, target_distance);
				return eax;
			}
		}
	}
	return eax;
}

/* The FindOverrideTarget action: with two or more lock_targets and no target held, holds the second as
   the entity's target for 10 to 15 s. */
uint32_t AIActionFindOverrideTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t eax_2 = 0, entity_2 = 0, entity_handle = 0, frames = 0, ignored = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && Entity_lock_count(entity_2) > 1)
		{
			eax = Entity_target_handle(entity_2);
			if (eax == 0u)
			{
				x86_call(vcRandom_entry, 0x000AB10Bu, 0);
				eax_2 = g_eax;
				ignored = g_ecx;
				frames = x86_urem64(0u, eax_2, 0x96u) + 0x12Cu;
				entity_handle = Entity_lock_targets(entity_2)[1];
				entity = entity_2;
				eax = EntityHoldTarget(entity, entity_handle, frames);
			}
		}
	}
	return eax;
}

/* The DropTarget action: with two or more locks, forgets the AI's target. */
uint32_t AIActionDropTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax != 0u && Entity_lock_count(eax) > 1)
			EntityAI_target(entity_ai) = 0u;
	}
	return eax;
}

/* The FireOnTarget action: with a valid target, turns the entity to face it and, when the skill roll
   passes (AIRollSkillChance), runs fire_on_target. */
uint32_t AIActionFireOnTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t choose_weapon = 0, eax_2 = 0, ebx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, ignored = 0, owner = 0, target_handle = 0, target_handle_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
			return eax;
		entity = entity_2;
		owner = EntityAI_owner(entity_ai);
		ObjectGetTargetHandle(owner, entity, &eax_2, &ignored);
		ebx = eax_2;
		if (EntityAI_fire_on_target(entity_ai) == 0u)
		{
			choose_weapon = EntityAI_choose_weapon(entity_ai);
			if (choose_weapon != 0u)
			{
				entity = entity_2;
				entity_ai_2 = entity_ai;
				x86_icall(choose_weapon, 0x000AB1A8u, 0x000AB1AAu, 2, entity_ai_2, entity);
			}
		}
		target_handle = ebx;
		HandleIsValidTarget(target_handle, &eax, &ignored);
		if (eax != 0u)
		{
			eax = EntityAI_fire_on_target(entity_ai);
			if (eax != 0u)
			{
				target_handle_2 = ebx;
				entity = entity_2;
				owner = EntityAI_owner(entity_ai);
				EntityFaceTarget(owner, entity, target_handle_2);
				entity_ai_2 = entity_ai;
				eax = AIRollSkillChance(entity_ai_2);
				if (eax != 0u)
				{
					entity_ai_2 = entity_ai;
					eax = x86_icall(EntityAI_fire_on_target(entity_ai), 0x000AB1DDu, 0x000AB1E3u, 1, entity_ai_2);
				}
			}
		}
	}
	return eax;
}

/* The AI script's action 0x08 (rule LookAround): the entity looks about (EntityStartLookAround). */
uint32_t AIActionLookAround(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 5u) == 0u)
		{
			entity_ai = EntityAI_owner(entity_ai);
			entity = entity_2;
			entity_handle = entity_ai;
			entity_ai = EntityStartLookAround(entity_ai, entity_handle, entity);
		}
	}
	return entity_ai;
}

/* The FollowPath action: starts the AI along its path (AIStartFollowPath), unless it is told to stay. */
uint32_t AIActionFollowPath(uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
	{
		entity_ai_2 = entity_ai;
		entity_ai = AIStartFollowPath(entity_ai_2, entity);
	}
	return entity_ai;
}

/* The ReturnToOrigin action: unless told to stay, starts activity 2, makes origin the destination and
   goes there. */
uint32_t AIActionReturnToOrigin(uint32_t eax, uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, eax_2 = 0, ecx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, position = 0, state_flags = 0;
	uint32_t saved_entity = 0;

	saved_entity = entity;
	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
	{
		activity = 2u;
		entity_ai_2 = entity_ai;
		eax = AIStartActivity(entity_ai_2, activity);
		if (eax != 0u)
		{
			ecx = EntityAI_origin_BITS(entity_ai)[0];
			entity_2 = saved_entity;
			eax_2 = entity_ai + 0x58u;
			EntityAI_destination_BITS(entity_ai)[1] = EntityAI_origin_BITS(entity_ai)[1];
			state_flags = EntityAI_state_flags(entity_ai);
			position = eax_2;
			MEM32(eax_2) = ecx;
			entity = entity_2;
			entity_ai_2 = entity_ai;
			EntityAI_destination_BITS(entity_ai)[2] = EntityAI_origin_BITS(entity_ai)[2];
			EntityAI_state_flags(entity_ai) = state_flags & ~0x10u;
			EntityUpdateMovement(ebp, entity_ai_2, entity, position);
			eax = Entity_move_steering(entity_2);
			if (eax != 0u)
				EntityAI_state_flags(entity_ai) |= 4u;
		}
	}
	return eax;
}

/* The AI script's action 0x1E (table slot 0x1B1C30), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 11, one no behaviour of the file has (AIGetStateCategory puts it with
   Idle, Return and Pause): AIRequestState(ai, 11) and AIRestartTimers. Does nothing without an AI. */
uint32_t AIActionGoState11(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		next_state = 0xBu;
		entity_ai_2 = entity_ai;
		AIRequestState(eax, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		eax = AIRestartTimers(entity_ai_2);
	}
	return eax;
}

/* Action 0x21, in no rule of aidata.spt, and what the code itself stops an AI with: ends its move
   steering, makes where it is its destination and starts activity 0. */
uint32_t AIActionStop(uint32_t eax, uint32_t ai)
{
	uint32_t activity = 0, destroy_move = 0, destroy_turn = 0, ecx = 0, edx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0, owner_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return eax;
	destroy_move = 1u;
	destroy_turn = 0u;
	owner_2 = EntityAI_owner(entity_ai);
	SteeringDestroy(owner_2, destroy_turn, destroy_move);
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	ecx = Entity_position_BITS(entity)[0];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination_BITS(entity_ai)[0] = ecx;
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	edx = Entity_position_BITS(entity)[1];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination_BITS(entity_ai)[1] = edx;
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	ecx = (EntityAI_state_flags(entity_ai) & ~0x40004u) | 0x10u;
	activity = 0u;
	entity_ai_2 = entity_ai;
	EntityAI_destination_BITS(entity_ai)[2] = Entity_position_BITS(entity)[2];
	EntityAI_state_flags(entity_ai) = ecx;
	AIStartActivity(entity_ai_2, activity);
	eax = EntityAI_state_flags(entity_ai) | 0x100u;
	EntityAI_state_flags(entity_ai) = eax;
	return eax;
}

/* The AI script's action 0x22 (rule AlertCallStrike): while the AI has strikes left by its skill
   (AIGetStrikeLimitBySkill) and is not already calling, sends its owner message 0x3EC with 1 and marks
   it calling. */
uint32_t AIActionAlertCallStrike(uint32_t eax, uint32_t esi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
	uint32_t ai = 0, arg5 = 0, data = 0, data_size = 0, eax_2 = 0, ecx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0x14u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 8u);
	if (esi_2 != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		ai = MEM32(g_esp);
		eax = AIGetStrikeLimitBySkill(ai);
		g_esp = g_esp + 4u;
		if ((int32_t)MEM32(esi_2 + 0x2E8u) < (int32_t)eax && (MEM8(esi_2 + 4u) & 8u) == 0u)
		{
			eax_2 = MEM32(esi_2 + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
			ecx = g_esp + 0xCu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x3ECu;
			MEM32(g_esp + 0x1Cu) = 1u;
			message_id = MEM32(g_esp);
			sender = MEM32(g_esp + 4u);
			receiver = MEM32(g_esp + 8u);
			data = MEM32(g_esp + 0xCu);
			data_size = MEM32(g_esp + 0x10u);
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
			g_esp = g_esp + 0x14u;
			eax = MEM32(esi_2 + 4u) | 8u;
			MEM32(esi_2 + 4u) = eax;
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14u;
	return eax;
}

/* The AI script's action 0x23 (rule CallStrike): ends the call AIActionAlertCallStrike began: counts the
   strike, sends the owner message 0x3EC with 0 and calls the nearest spawn group in
   (AICallStrikeOnNearestSpawnGroup). */
uint32_t AIActionCallStrike(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
	uint32_t ai = 0, arg5 = 0, data = 0, data_size = 0, eax_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, object = 0, object_handle = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = arg2;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 8u);
	if (esi_2 == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(esi_2 + 0x2E8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	ai = MEM32(g_esp);
	eax = AIGetStrikeLimitBySkill(ai);
	g_esp = g_esp + 4u;
	if ((int32_t)edi_2 < (int32_t)eax)
	{
		eax = MEM32(esi_2 + 4u);
		if ((eax & 8u) != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
			ecx = g_esp + 0x10u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(esi_2 + 4u) = eax & ~8u;
			eax_2 = MEM32(esi_2 + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x3ECu;
			MEM32(esi_2 + 0x2E8u) = edi_2 + 1u;
			MEM32(g_esp + 0x20u) = 0u;
			message_id = MEM32(g_esp);
			sender = MEM32(g_esp + 4u);
			receiver = MEM32(g_esp + 8u);
			data = MEM32(g_esp + 0xCu);
			data_size = MEM32(g_esp + 0x10u);
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi_2);
			edx = MEM32(g_esp + 0x24u);
			eax_2 = MEM32(esi_2 + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			object_handle = MEM32(g_esp);
			object = MEM32(g_esp + 4u);
			AICallStrikeOnNearestSpawnGroup(object_handle, object, &eax, &esi_2);
			g_esp = g_esp + 0x1Cu;
			MEM32(esi_2 + 0x2ECu) = 0u;
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* When assigned_target is an entity, takes that entity's target as the AI's own, or, when it has none,
   its AI's last_hostile. */
void AITakeLinkedTarget(uint32_t ai, uint32_t entity)
{
	uint32_t assigned_target = 0, assigned_target_2 = 0, eax = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, entity_ai_4 = 0, handle = 0, ignored = 0, ignored_2 = 0, last_hostile = 0, target_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target == 0u || entity == 0u || (assigned_target & 0x7C0000u) != 0x80000u)
			return;
		if (assigned_target != GameObjectLastHandle)
		{
			handle = assigned_target;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		entity = eax;
		assigned_target_2 = EntityAI_assigned_target(entity_ai);
		ObjectGetTargetHandle(assigned_target_2, entity, &eax, &ignored);
		if (eax != 0u)
		{
			target_handle = eax;
			entity_ai_3 = entity_ai;
			AISetTarget(entity_ai_3, target_handle);
			return;
		}
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target != GameObjectLastHandle)
		{
			handle = assigned_target;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		entity = eax;
		entity_ai_2 = EntityGetAI(entity);
		entity_ai_4 = entity_ai_2;
		if (entity_ai_4 != 0u)
		{
			last_hostile = EntityAI_last_hostile(entity_ai_4);
			ObjectHandleIsAlive(last_hostile, &eax, &ignored, &ignored_2);
			if (eax != 0u)
			{
				eax = EntityAI_last_hostile(entity_ai_4);
				if (eax != 0u)
				{
					target_handle = eax;
					entity_ai_3 = entity_ai;
					AISetTarget(entity_ai_3, target_handle);
					return;
				}
			}
		}
	}
}

/* Makes assigned_target the AI's target: picks one first when there is none and target_type is not
   negative, replaces a dead one the same way, and asks for Attack when the AI is to keep to it
   (target_flags 8). */
void AITakeAssignedTarget(uint32_t ai, uint32_t entity)
{
	bool L_0AB624 = false;
	uint32_t assigned_target = 0, eax = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return;
	assigned_target = EntityAI_assigned_target(entity_ai);
	entity_2 = entity;
	if (assigned_target != 0u)
		L_0AB624 = true;
	else if (EntityAI_target_type(entity_ai) >= 0)
	{
		entity = entity_2;
		entity_ai_2 = entity_ai;
		EntitySelectTarget(entity_ai_2, entity);
		assigned_target = EntityAI_assigned_target(entity_ai);
		L_0AB624 = assigned_target != 0u;
	}
	if (L_0AB624)
	{
		if (EntityAI_target(entity_ai) == assigned_target)
			return;
		handle = assigned_target;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax == 0u)
		{
			EntityAI_assigned_target(entity_ai) = eax;
			if (EntityAI_target_type(entity_ai) < 0)
			{
				EntityAI_target_flags(entity_ai) &= ~8u;
				return;
			}
			entity = entity_2;
			entity_ai_2 = entity_ai;
			EntitySelectTarget(entity_ai_2, entity);
			if (EntityAI_assigned_target(entity_ai) == 0u)
				return;
		}
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 8u) != 0u)
		{
			entity_ai_2 = entity_ai;
			eax = AIGetStateCategory(entity_ai_2);
			if (eax != 2u)
			{
				next_state = 3u;
				entity_ai_2 = entity_ai;
				AIRequestState(eax, entity_ai_2, next_state);
			}
		}
		EntityAI_target(entity_ai) = EntityAI_assigned_target(entity_ai);
	}
}

/* The StrafeAttack action: for an AI that is not landed or told to stay, while it is alert
   (AIUpdateAlert) it strafes round its target, or, moving along paths, goes to a node that sees it; no
   longer alert, it stops the strafe. */
uint32_t AIActionStrafeAttack(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t zero = 0;
	uint32_t eax_2 = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, kind = 0, owner = 0, speed = 0, target = 0, target_2 = 0, target_handle = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u || (MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
		return eax;
	entity_ai_2 = entity_ai;
	eax_2 = AIUpdateAlert(entity_ai_2);
	if (eax_2 != 0u)
	{
		eax_2 = EntityAI_flags(entity_ai);
		if ((eax_2 & 8u) == 0u)
		{
			if ((eax_2 & 0x10u) == 0u)
			{
				eax = EntityAI_target(entity_ai);
				kind = 0u;
				speed = 0x3F800000u;
				target_handle = eax;
				entity = entity_2;
				owner = EntityAI_owner(entity_ai);
				eax = EntityStartStrafeAttack(eax, owner, entity, target_handle, speed, kind);
				return eax;
			}
			kind = 1u;
			speed = 0x3F800000u;
			target_2 = EntityAI_target(entity_ai);
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			eax_2 = EntityStartStrafeAttack(eax_2, owner, entity, target_2, speed, kind);
			return eax_2;
		}
		eax = Entity_move_steering(entity_2);
		if (eax != 0u)
			return eax;
		target = EntityAI_target(entity_ai);
		entity_ai_2 = entity_ai;
		eax = AIMoveToNodeInSight(entity_ai_2, target);
		zero = eax == 0u;
		if (zero == 0u)
			return eax;
		entity_ai_2 = entity_ai;
		eax = AIActionStop(eax, entity_ai_2);
		return eax;
	}
	eax = Entity_move_steering(entity_2);
	if (eax == 0u)
		return eax;
	eax &= 0x3F800u;
	zero = eax - 0x2800u == 0u;
	if (zero == 0u)
		return eax;
	entity_ai_2 = entity_ai;
	eax = AIActionStop(eax, entity_ai_2);
	return eax;
}

/* The AI script's action 0x26 (the table at 0x1B1BB8), which no rule of aidata.spt uses: resolves the
   entity's target handle (ObjectGetTargetHandle) and moves it toward it (AIApproachTarget). */
uint32_t AIActionApproachTarget(uint32_t eax, uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t eax_2 = 0, entity_ai = 0, entity_ai_2 = 0, ignored = 0, owner = 0, target_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity = eax;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax_2, &ignored);
			target_handle = eax_2;
			entity_ai_2 = entity_ai;
			eax = AIApproachTarget(ebp, entity_ai_2, target_handle);
		}
	}
	return eax;
}

/* The Go_PreviousState_Timer_15 action: asks for the state the behaviour was in before (previous_state)
   and starts the timers over. */
uint32_t AIActionGoPreviousState(uint32_t eax, uint32_t ai)
{
	uint32_t eax_2 = 0, entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_ai_2 = entity_ai;
		eax_2 = AIGetPreviousState(entity_ai_2);
		next_state = eax_2;
		entity_ai_2 = entity_ai;
		AIRequestState(eax_2, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		eax = AIRestartTimers(entity_ai_2);
	}
	return eax;
}

/* Adds rule to the state's list, 30 at most, and says whether there was room. */
void AIStateAddRule(uint32_t state, uint32_t rule)
{
	uint32_t ai_state = 0, rule_count = 0;

	ai_state = state;
	rule_count = AIState_rule_count(ai_state);
	if ((int32_t)rule_count < 0x1E)
	{
		MEM32(ai_state + rule_count * 4u + 4u) = rule;
		AIState_rule_count(ai_state)++;
		return;
	}
}

/* The state's rule in slot index, or 0 past rule_count; notes the slot as the one last handed out. */
uint32_t AIStateGetRule(uint32_t state, uint32_t index)
{
	uint32_t ai_state = 0, eax = 0, index_2 = 0;

	ai_state = state;
	if (ai_state != 0u)
	{
		index_2 = index;
		if ((int32_t)index_2 >= 0 && (int32_t)index_2 < 0x1E && (int32_t)index_2 < AIState_rule_count(ai_state))
		{
			AIState_rule_cursor(ai_state) = index_2;
			eax = MEM32(ai_state + index_2 * 4u + 4u);
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* The number in AIRules of the rule called name, case aside, or -1. */
uint32_t AIRuleFindByName(uint32_t name)
{
	uint16_t esi = 0;
	uint32_t eax = 0, first = 0, name_2 = 0, second = 0;

	esi = 0u;
	if (AIRuleCount <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	name_2 = name;
	eax = 0u;
	for (;;)
	{
		second = name_2;
		first = AIRule_name_VA(AIRules(eax));
		eax = x86_call(crt_stricmp, 0x000AB845u, 2, first, second);
		if (eax == 0u)
			break;
		esi++;
		eax = (int16_t)esi;
		if (AIRuleCount <= (int32_t)eax)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = (int16_t)esi;
	return eax;
}

/* Empties the 200 AIRules (no action, no conditions, no name) and zeroes AIRuleCount. */
uint32_t AIRulesClear(void)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, rule = 0;

	esi = AIRule_action_function_VA(AIRules_VA);
	ebx = 0u;
	do
	{
		eax = esi - 0x14u;
		if (eax != 0u)
		{
			edi = esi - 0x14u;
			rule = edi;
			eax = AIRuleClearConditions(rule);
			MEM32(esi - 0x10u) = ebx;
			MEM32(esi) = ebx;
			MEM32(esi + 0x34u) = ebx;
			MEM32(edi) = ebx;
			MEM32(esi - 8u) = ebx;
			MEM32(esi - 0xCu) = 0xFFFFFFFFu;
			MEM8(esi + 0x38u) = ebx;
			MEM32(esi - 4u) = ebx;
		}
		esi += 0xB0u;
	} while ((int32_t)esi < 0x259A54);
	AIRuleCount = ebx;
	return eax;
}

/* The TurnTowardsSound action: while timer is under 331, starts activity 16 and turns the entity to
   move_destination, where the sound came from; after that it stops the AI and its steerings. */
uint32_t AIActionTurnTowardsSound(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, destroy_move = 0, destroy_turn = 0, eax_2 = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, owner = 0, position = 0, use_point = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u)
		return eax;
	eax = EntityAI_state_flags(entity_ai);
	if ((eax & 1u) != 0u)
		return eax;
	if (EntityAI_timer(entity_ai) <= 0x14Au)
	{
		if ((eax & 4u) != 0u)
			return eax;
		activity = 0x10u;
		entity_ai_2 = entity_ai;
		eax = AIStartActivity(entity_ai_2, activity);
		if (eax == 0u)
			return eax;
		use_point = 0u;
		position = entity_ai + 0x64u;
		entity = entity_2;
		owner = EntityAI_owner(entity_ai);
		eax = EntityReplaceTurnToTargetSteering(eax, owner, entity, position, use_point);
		return eax;
	}
	entity_ai_2 = entity_ai;
	eax = AIGetActivity(entity_ai_2);
	if (eax != 0x10u)
		return eax;
	entity_ai_2 = entity_ai;
	AIActionStop(eax, entity_ai_2);
	destroy_move = 1u;
	destroy_turn = 1u;
	owner = EntityAI_owner(entity_ai);
	eax_2 = SteeringDestroy(owner, destroy_turn, destroy_move);
	return eax_2;
}

/* Action 0x2E, in no rule of aidata.spt: finds, of the level's paths, the one whose node is nearest the
   target with a clear line to it, and keeps it where nothing reads it. */
uint32_t AIActionFindNearestTarget(uint32_t ai, uint32_t entity)
{
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, end = 0, entity_2 = 0, entity_ai = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object_handle = 0, owner = 0, radius = 0, spec = 0, start = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, saved_entity = 0, saved_ai = 0;
	double f0 = 0;

	g_esp = g_esp - 0x18u;
	saved_ai = ai;
	saved_entity = entity;
	entity_ai = ai;
	ebx = 0u;
	stack_1C = 0u;
	stack = 0x49742400u;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != ebx && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 5u) == 0u)
		{
			entity = entity_2;
			owner = EntityAI_owner(entity_ai);
			ObjectGetTargetHandle(owner, entity, &eax, &ignored);
			esi = eax;
			handle = esi;
			ObjectHandleIsAlive(handle, &entity_ai, &ignored, &ignored_2);
			if (entity_ai != 0u)
			{
				vector = g_esp + 0xCu;
				object_handle = esi;
				entity_ai = ObjectHandleGetPosition(object_handle, vector);
				edi = MEM32(GameObjectFamilies(11) + 0x68u);
				ebp = MEM32(edi + 0x28u);
				if ((int32_t)ebp <= 0)
				{
					g_esp = g_esp + 0x18u;
					return entity_ai;
				}
				do
				{
					esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						node_handle = esi;
						eax = NodeGetOwnPart(node_handle);
						if (eax != 0u)
						{
							MEM32(g_esp) = MEM32(eax);
							MEM32(g_esp + 4u) = MEM32(eax + 4u);
							MEM32(g_esp + 8u) = MEM32(eax + 8u);
							spec = Entity_spec(saved_entity);
							if (spec != 0u)
							{
								radius = EntitySpec_radius(spec);
								if (radius != 0u)
									MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) + FLOAT_AT(radius));
							}
							end = g_esp + 0xCu;
							start = g_esp;
							SceneRaycastIsClear(start, end, &eax, &ebp);
							if (eax != 0u)
							{
								b = g_esp + 0xCu;
								a = g_esp;
								f0 = VectorDistance(a, b);
								if (f0 < x87_float(stack))
								{
									stack = float_to_bits((float)f0);
									stack_1C = esi;
								}
							}
						}
					}
					ebx++;
				} while ((int32_t)ebx < (int32_t)ebp);
				entity_ai = stack_1C;
				if (entity_ai != 0u)
					MEM32(saved_ai + 0x48u) = entity_ai;
			}
		}
	}
	g_esp = g_esp + 0x18u;
	return entity_ai;
}

/* The Flee_ReversePath action: stops the AI and puts it on its path again, running it the other way. */
uint32_t AIActionFleeReversePath(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t attach_flags = 0, direction = 0, eax_2 = 0, entity_ai = 0, entity_ai_2 = 0, path = 0, state_flags = 0;
	uint32_t saved_state_flags = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	eax = entity;
	if (eax == 0u || EntityAI_path(entity_ai) == 0u)
		return eax;
	entity_ai_2 = entity_ai;
	AIActionStop(eax, entity_ai_2);
	state_flags = EntityAI_state_flags(entity_ai);
	saved_state_flags = state_flags;
	if (((state_flags >> 8) & 2u) == 0u)
	{
		direction = 0xFFFFFFFFu;
		path = EntityAI_path(entity_ai);
		entity_ai_2 = entity_ai;
		attach_flags = saved_state_flags;
		eax = AIAssignPath(entity_ai_2, path, direction, attach_flags);
		return eax;
	}
	direction = 1u;
	path = EntityAI_path(entity_ai);
	entity_ai_2 = entity_ai;
	attach_flags = saved_state_flags;
	eax_2 = AIAssignPath(entity_ai_2, path, direction, attach_flags);
	return eax_2;
}

/* The AI script's action 0x28 (rule MaintainDist): with the target under 50 away, stops the AI and
   starts activity 15: an AI that moves along paths goes to a path node (EntityFollowPathNearTarget), any
   other backs off (AIStartMaintainDist). */
uint32_t AIActionMaintainDist(uint32_t eax, uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, eax_2 = 0, ebx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, ignored = 0, min_distance = 0, owner = 0, target_handle = 0, turn_speed = 0;
	double target_distance = 0, t1 = 0, t2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u)
		return eax;
	target_distance = (double)EntityAI_target_distance(entity_ai);
	t1 = 5e+01;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(target_distance, t1, 0u);
	if (target_distance >= t1)
		return eax;
	target_distance = (double)EntityAI_target_distance(entity_ai);
	t2 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(target_distance, t2, 0u);
	if (target_distance == t2)
		return eax;
	activity = 0xFu;
	entity_ai_2 = entity_ai;
	eax = AIStartActivity(entity_ai_2, activity);
	if (eax == 0u)
		return eax;
	entity = entity_2;
	owner = EntityAI_owner(entity_ai);
	ObjectGetTargetHandle(owner, entity, &eax, &ignored);
	entity_ai_2 = entity_ai;
	ebx = eax;
	eax = AIActionStop(eax, entity_ai_2);
	eax = (eax & ~0xFFu) | MEM8(EntityAI_flags_VA(entity_ai));
	if ((eax & 8u) != 0u)
	{
		target_handle = ebx;
		min_distance = 0x42480000u;
		entity_ai_2 = entity_ai;
		eax_2 = EntityFollowPathNearTarget(ebp, entity_ai_2, min_distance, target_handle);
		return eax_2;
	}
	turn_speed = 0x3F4CCCCDu;
	target_handle = ebx;
	entity = entity_2;
	owner = EntityAI_owner(entity_ai);
	eax = AIStartMaintainDist(eax, owner, entity, target_handle, turn_speed);
	return eax;
}

/* The GoIdle_NoTarget, GoIdle_TimedOut and GoIdle_HaveReturned action: forgets the target, asks for Idle
   and starts the timers over. */
uint32_t AIActionGoIdle(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		next_state = 1u;
		entity_ai_2 = entity_ai;
		EntityAI_target(entity_ai) = 0u;
		AIRequestState(eax, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		eax = AIRestartTimers(entity_ai_2);
	}
	return eax;
}

/* The AI script's action 0x0E (aidata.spt, the table at 0x1B1BB8), the rules GoAlerted and
   GoAlert_TargetWithinActivityRange. Enters AI state 2, Alert (AIRequestState), unless
   AIGetStateCategory says it is there. */
uint32_t AIActionGoAlert(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_ai_2 = entity_ai;
		eax = AIGetStateCategory(entity_ai_2);
		if (eax == 1u)
		{
			next_state = 2u;
			entity_ai_2 = entity_ai;
			eax = AIRequestState(eax, entity_ai_2, next_state);
		}
	}
	return eax;
}

/* The GoAttacking rules' action: asks for Attack and starts second_timer over, timer running on. */
uint32_t AIActionGoAttack(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0, timer = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			next_state = 3u;
			entity_ai_2 = entity_ai;
			AIRequestState(eax, entity_ai_2, next_state);
			timer = EntityAI_timer(entity_ai);
			entity_ai_2 = entity_ai;
			eax = AIRestartTimers(entity_ai_2);
			EntityAI_timer(entity_ai) = timer;
		}
	}
	return eax;
}

/* The AI script's action 0x10 (aidata.spt, the table at 0x1B1BB8), the rule GoPursue. Enters AI state 8,
   Pursue (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoPursue(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_state_flags(entity_ai);
		if ((eax & 1u) == 0u && (eax & 0x20000u) == 0u)
		{
			next_state = 8u;
			entity_ai_2 = entity_ai;
			AIRequestState(eax, entity_ai_2, next_state);
			entity_ai_2 = entity_ai;
			eax = AIRestartTimers(entity_ai_2);
		}
	}
	return eax;
}

/* The AI script's action 0x11 (aidata.spt, the table at 0x1B1BB8), the rule GoSearch_TargetOutOfRange.
   Enters AI state 9, Search (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoSearch(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_state_flags(entity_ai);
		if ((eax & 1u) == 0u && (eax & 0x20000u) == 0u)
		{
			next_state = 9u;
			entity_ai_2 = entity_ai;
			AIRequestState(eax, entity_ai_2, next_state);
			entity_ai_2 = entity_ai;
			eax = AIRestartTimers(entity_ai_2);
		}
	}
	return eax;
}

/* The GoReturn_NoTarget and GoReturn_HaveGoneTooFar action: forgets the target, asks for Return and
   starts the timers over. */
uint32_t AIActionGoReturn(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = ((int32_t)EntityAI_owner(entity_ai) >> 11) & 0x7Fu;
		if (eax != 0x29u && eax != 0x37u)
		{
			eax = EntityAI_state_flags(entity_ai);
			if ((eax & 1u) == 0u && (EntityAI_path(entity_ai) == 0u || (eax & 0x20000u) == 0u))
			{
				next_state = 7u;
				entity_ai_2 = entity_ai;
				EntityAI_target(entity_ai) = 0u;
				AIRequestState(eax, entity_ai_2, next_state);
				entity_ai_2 = entity_ai;
				eax = AIRestartTimers(entity_ai_2);
			}
		}
	}
	return eax;
}

/* The AI script's action 0x13 (table slot 0x1B1C04), which no rule of aidata.spt uses:
   AIRequestState(ai, 4), AIRestartTimers, then clears bit 0 of state_flags (the bit that keeps GoPursue,
   GoSearch and GoReturn from running). State 4 is one no behaviour of the file has (AIGetStateCategory
   puts it in 3). */
uint32_t AIActionGoState4(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		next_state = 4u;
		entity_ai_2 = entity_ai;
		AIRequestState(eax, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		AIRestartTimers(entity_ai_2);
		eax = EntityAI_state_flags(entity_ai) & ~1u;
		EntityAI_state_flags(entity_ai) = eax;
	}
	return eax;
}

/* The AI script's action 0x14 (table slot 0x1B1C08), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 5, one no behaviour of the file has (category 3): AIRequestState(ai, 5)
   and AIRestartTimers. */
uint32_t AIActionGoState5(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		next_state = 5u;
		entity_ai_2 = entity_ai;
		AIRequestState(eax, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		eax = AIRestartTimers(entity_ai_2);
	}
	return eax;
}

/* The AI script's action 0x15 (table slot 0x1B1C0C), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 10, one no behaviour of the file has (category 1, with Idle, Return and
   Pause): AIRequestState(ai, 10) and AIRestartTimers. */
uint32_t AIActionGoState10(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		next_state = 0xAu;
		entity_ai_2 = entity_ai;
		AIRequestState(eax, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		eax = AIRestartTimers(entity_ai_2);
	}
	return eax;
}

/* The AI script's action 0x16 (table slot 0x1B1C10), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 12, one no behaviour of the file has (category 3): AIRequestState(ai, 12)
   and AIRestartTimers. */
uint32_t AIActionGoState12(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0, entity_ai_2 = 0, next_state = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		next_state = 0xCu;
		entity_ai_2 = entity_ai;
		AIRequestState(eax, entity_ai_2, next_state);
		entity_ai_2 = entity_ai;
		eax = AIRestartTimers(entity_ai_2);
	}
	return eax;
}

/* The AI script's action 0x17 (table slot 0x1B1C14), which no rule of aidata.spt uses: starts activity
   6, the one AIActionFollowMovementPattern starts, and when it is taken steps path_node by one if the AI
   holds a path (+0xC8), then AIRestartTimers. */
uint32_t AIActionStartMovementPatternNextNode(uint32_t eax, uint32_t ai_data)
{
	uint32_t activity = 0, entity_ai = 0, entity_ai_2 = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		activity = 6u;
		entity_ai_2 = entity_ai;
		eax = AIStartActivity(entity_ai_2, activity);
		if (eax != 0u)
		{
			if (EntityAI_path(entity_ai) != 0u)
				EntityAI_path_node(entity_ai)++;
			entity_ai_2 = entity_ai;
			eax = AIRestartTimers(entity_ai_2);
		}
	}
	return eax;
}

/* The AI script's action 0x1D (the table at 0x1B1BB8), which no rule of aidata.spt uses: sends the owner
   the parameter mode as an integer with EntityRequestMode, what the level's "AI Set Transform" action
   does. */
uint32_t AIActionSetTransform(uint32_t eax, uint32_t ai, uint32_t mode)
{
	uint32_t entity_ai = 0, mode_2 = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		mode_2 = x87_ftol(x87_float(mode));
		owner = EntityAI_owner(entity_ai);
		EntityRequestMode(owner, mode_2, &eax, &entity_ai);
	}
	return eax;
}

/* Action 0x2C, in no rule of aidata.spt: starts activity 6 on the assigned_target and, by the parameter,
   follows it 150 ahead (1), at a random offset (2) or flies the figure its speed calls for round it (3). */
uint32_t AIActionMovementPatternByMode(uint32_t eax, uint32_t ai, uint32_t mode)
{
	uint32_t a = 0, activity = 0, assigned_target = 0, assigned_target_2 = 0, b = 0, eax_2 = 0, entity_ai = 0, entity_ai_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entity_ai = 0, saved_mode = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0, t4 = 0, t5 = 0;

	saved_mode = mode;
	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	eax = EntityAI_state_flags(entity_ai);
	if ((eax & 1u) != 0u || (eax & 0x20000u) != 0u)
		return eax;
	assigned_target = EntityAI_assigned_target(entity_ai);
	ObjectHandleIsAlive(assigned_target, &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return eax;
	activity = 6u;
	entity_ai_2 = entity_ai;
	eax = AIStartActivity(entity_ai_2, activity);
	if (eax == 0u)
		return eax;
	t1 = x87_ftol(x87_float(saved_mode));
	eax_2 = t1 - 1u;
	if (t1 == 1u)
	{
		entity_ai_2 = entity_ai;
		eax = AIFollowAssignedTargetAtOffset(entity_ai_2);
		return eax;
	}
	t2 = eax_2;
	eax_2 = t2 - 1u;
	if (t2 == 1u)
	{
		entity_ai_2 = entity_ai;
		eax_2 = AIFollowAssignedTargetAtRandomOffset(entity_ai_2);
		return eax_2;
	}
	t3 = eax_2;
	eax = t3 - 1u;
	if (t3 != 1u)
		return eax;
	assigned_target_2 = EntityAI_assigned_target(entity_ai);
	eax = ((int32_t)assigned_target_2 >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 5u)
			return eax;
		saved_entity_ai = entity_ai;
		entity_ai_2 = saved_entity_ai;
		eax = ObjectApplyMovementPatternFigureWorldPoint(eax, entity_ai_2);
		return eax;
	}
	if (assigned_target_2 != GameObjectLastHandle)
	{
		handle = assigned_target_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	eax += 0x14u;
	b = eax;
	a = eax;
	f0 = Vector3DotProduct(a, b);
	t4 = 2.25e+04;
	saved_entity_ai = entity_ai;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 1u);
	if (f0 > t4)
	{
		entity_ai_2 = saved_entity_ai;
		eax = ObjectApplyMovementPatternFigure2WorldPoint(eax, entity_ai_2);
		return eax;
	}
	t5 = 5625.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
	if (!(f0 > t5))
	{
		entity_ai_2 = saved_entity_ai;
		eax = ObjectApplyMovementPatternFigureWorldPoint(eax, entity_ai_2);
		return eax;
	}
	entity_ai_2 = saved_entity_ai;
	eax = ObjectApplyMovementPatternFigure1WorldPoint(eax, entity_ai_2);
	return eax;
}

/* The FollowMovementPattern action: starts activity 6 on the target and, by the parameter, follows it
   150 ahead (1), at a random offset (2) or, as the file asks, flies a figure round it (3): which one by
   the target's speed (over 150, over 75, slower or a player). */
uint32_t AIActionFollowMovementPattern(uint32_t esi, uint32_t edi, uint32_t ai, uint32_t entity, uint32_t mode)
{
	uint32_t a = 0, activity = 0, b = 0, eax = 0, ecx = 0, edi_2 = 0, entity_handle = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = entity;
	MEM32(g_esp + 0xCu) = mode;
	eax = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0xCu);
	ecx = MEM32(edi_2 + 0x44u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	entity_handle = MEM32(g_esp);
	entity = MEM32(g_esp + 4u);
	ObjectGetTargetHandle(entity_handle, entity, &eax, &ignored);
	esi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	handle = MEM32(g_esp);
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	g_esp = g_esp + 0xCu;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = MEM32(edi_2 + 4u);
	if ((eax & 1u) != 0u || (eax & 0x20000u) != 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 6u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	ai = MEM32(g_esp);
	activity = MEM32(g_esp + 4u);
	eax = AIStartActivity(ai, activity);
	g_esp = g_esp + 8u;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	t1 = x87_ftol(FLOAT_AT(g_esp + 0x14u));
	eax = t1 - 1u;
	if (t1 == 1u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		object = MEM32(g_esp);
		eax = AIFollowTargetAtOffset(object);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		object = MEM32(g_esp);
		eax = AIFollowTargetAtRandomOffset(object);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	t3 = eax;
	eax = t3 - 1u;
	if (t3 != 1u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = ((int32_t)esi_2 >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 5u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return eax;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		object = MEM32(g_esp);
		eax = ObjectTargetMovementPatternFigureApply(eax, object);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	if (esi_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	eax += 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	a = MEM32(g_esp);
	b = MEM32(g_esp + 4u);
	f0 = Vector3DotProduct(a, b);
	t4 = 2.25e+04;
	g_esp = g_esp + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 1u);
	if (!(f0 > t4))
	{
		t5 = 5625.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			object = MEM32(g_esp);
			eax = ObjectTargetMovementPatternFigureApply(eax, object);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return eax;
		}
		object = MEM32(g_esp);
		eax = ObjectTargetMovementPatternFigure1Apply(eax, object);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	ai = MEM32(g_esp);
	eax = ObjectTargetMovementPatternFigure2Apply(eax, ai);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	return eax;
}

/* Reads the AI's script (aidata.spt) in its four parts, one after the other: the rules
   (gcAIDataReadRules), the states, the behaviours and the themes. Hands back 1. */
uint32_t gcAIData_Load(uint32_t file)
{
	uint32_t eax = 0, file_2 = 0, file_3 = 0;

	file_2 = file;
	file_3 = file_2;
	gcAIDataReadRules(file_3);
	file_3 = file_2;
	gcAIDataReadStates(file_3);
	file_3 = file_2;
	gcAIDataReadBehaviours(file_3);
	file_3 = file_2;
	gcAIDataReadThemes(file_3);
	eax = 1u;
	return eax;
}

/* Releases the AIData resource as the level closes. */
uint32_t AIShutdown(void)
{
	return AIDataRelease();
}

/* Copies a formation template, 30 floats: ten slots of an offset of three floats each, in the leader's
   frame, in units of twice the follower's radius. */
void FormationTemplateCopy(uint32_t destination, uint32_t source)
{
	uint32_t formation_template = 0, formation_template_2 = 0;

	formation_template = destination;
	if (formation_template != 0u)
	{
		formation_template_2 = source;
		if (formation_template_2 != 0u)
		{
			FormationTemplate_offsets_BITS(formation_template)[0] = FormationTemplate_offsets_BITS(formation_template_2)[0];
			FormationTemplate_offsets_BITS(formation_template)[1] = FormationTemplate_offsets_BITS(formation_template_2)[1];
			FormationTemplate_offsets_BITS(formation_template)[2] = FormationTemplate_offsets_BITS(formation_template_2)[2];
			FormationTemplate_offsets_BITS(formation_template)[3] = FormationTemplate_offsets_BITS(formation_template_2)[3];
			FormationTemplate_offsets_BITS(formation_template)[4] = FormationTemplate_offsets_BITS(formation_template_2)[4];
			FormationTemplate_offsets_BITS(formation_template)[5] = FormationTemplate_offsets_BITS(formation_template_2)[5];
			FormationTemplate_offsets_BITS(formation_template)[6] = FormationTemplate_offsets_BITS(formation_template_2)[6];
			FormationTemplate_offsets_BITS(formation_template)[7] = FormationTemplate_offsets_BITS(formation_template_2)[7];
			FormationTemplate_offsets_BITS(formation_template)[8] = FormationTemplate_offsets_BITS(formation_template_2)[8];
			FormationTemplate_offsets_BITS(formation_template)[9] = FormationTemplate_offsets_BITS(formation_template_2)[9];
			FormationTemplate_offsets_BITS(formation_template)[10] = FormationTemplate_offsets_BITS(formation_template_2)[10];
			FormationTemplate_offsets_BITS(formation_template)[11] = FormationTemplate_offsets_BITS(formation_template_2)[11];
			FormationTemplate_offsets_BITS(formation_template)[12] = FormationTemplate_offsets_BITS(formation_template_2)[12];
			FormationTemplate_offsets_BITS(formation_template)[13] = FormationTemplate_offsets_BITS(formation_template_2)[13];
			FormationTemplate_offsets_BITS(formation_template)[14] = FormationTemplate_offsets_BITS(formation_template_2)[14];
			FormationTemplate_offsets_BITS(formation_template)[15] = FormationTemplate_offsets_BITS(formation_template_2)[15];
			FormationTemplate_offsets_BITS(formation_template)[16] = FormationTemplate_offsets_BITS(formation_template_2)[16];
			FormationTemplate_offsets_BITS(formation_template)[17] = FormationTemplate_offsets_BITS(formation_template_2)[17];
			FormationTemplate_offsets_BITS(formation_template)[18] = FormationTemplate_offsets_BITS(formation_template_2)[18];
			FormationTemplate_offsets_BITS(formation_template)[19] = FormationTemplate_offsets_BITS(formation_template_2)[19];
			FormationTemplate_offsets_BITS(formation_template)[20] = FormationTemplate_offsets_BITS(formation_template_2)[20];
			FormationTemplate_offsets_BITS(formation_template)[21] = FormationTemplate_offsets_BITS(formation_template_2)[21];
			FormationTemplate_offsets_BITS(formation_template)[22] = FormationTemplate_offsets_BITS(formation_template_2)[22];
			FormationTemplate_offsets_BITS(formation_template)[23] = FormationTemplate_offsets_BITS(formation_template_2)[23];
			FormationTemplate_offsets_BITS(formation_template)[24] = FormationTemplate_offsets_BITS(formation_template_2)[24];
			FormationTemplate_offsets_BITS(formation_template)[25] = FormationTemplate_offsets_BITS(formation_template_2)[25];
			FormationTemplate_offsets_BITS(formation_template)[26] = FormationTemplate_offsets_BITS(formation_template_2)[26];
			FormationTemplate_offsets_BITS(formation_template)[27] = FormationTemplate_offsets_BITS(formation_template_2)[27];
			FormationTemplate_offsets_BITS(formation_template)[28] = FormationTemplate_offsets_BITS(formation_template_2)[28];
			FormationTemplate_offsets_BITS(formation_template)[29] = FormationTemplate_offsets_BITS(formation_template_2)[29];
		}
	}
}

/* Copies into the second argument the template of the formation kind (2, 3, 4 or 6) for the group's
   number of members (+0x5C, 2 to 10) from the tables at 0x1B77F0: kind 2 a wedge, 3 a single file, 4 two
   files side by side, 6 a wedge ahead of the leader. */
void FormationTemplateGet(uint32_t ai_group, uint32_t template, uint32_t formation)
{
	uint32_t ai_group_2 = 0, eax = 0, ecx = 0, formation_template = 0, formation_template_2 = 0, formation_template_3 = 0, formation_template_4 = 0, source = 0;

	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
		return;
	ecx = formation - 1u;
	if (ecx > 5u)
		return;
	switch (ecx)
	{
	case 1:
		eax = AIGroup_count(ai_group_2) - 2u;
		if (eax > 8u)
			return;
		switch (eax)
		{
		case 0:
			formation_template = template;
			source = FormationWedgeTemplates_VA;
			formation_template_3 = formation_template;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 1:
			formation_template_2 = template;
			source = FormationWedgeTemplates(1);
			formation_template_3 = formation_template_2;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 2:
			formation_template_4 = template;
			source = FormationWedgeTemplates(2);
			formation_template_3 = formation_template_4;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 3:
			formation_template = template;
			source = FormationWedgeTemplates(3);
			formation_template_3 = formation_template;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 4:
			formation_template_2 = template;
			source = FormationWedgeTemplates(4);
			formation_template_3 = formation_template_2;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 5:
			formation_template_4 = template;
			source = FormationWedgeTemplates(5);
			formation_template_3 = formation_template_4;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 6:
			formation_template = template;
			source = FormationWedgeTemplates(6);
			formation_template_3 = formation_template;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 7:
			formation_template_2 = template;
			source = FormationWedgeTemplates(7);
			formation_template_3 = formation_template_2;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 8:
			formation_template_4 = template;
			source = FormationWedgeTemplates(8);
			formation_template_3 = formation_template_4;
			FormationTemplateCopy(formation_template_3, source);
			return;
		}
		break;
	case 2:
		formation_template = template;
		source = FormationColumnTemplate_VA;
		formation_template_3 = formation_template;
		FormationTemplateCopy(formation_template_3, source);
		return;
	case 5:
		formation_template_2 = template;
		source = FormationInvertedWedgeTemplate_VA;
		formation_template_3 = formation_template_2;
		FormationTemplateCopy(formation_template_3, source);
		return;
	case 3:
		eax = AIGroup_count(ai_group_2) - 2u;
		if (eax > 8u)
			return;
		switch (eax)
		{
		case 0:
			formation_template_4 = template;
			source = FormationBlockTemplates_VA;
			formation_template_3 = formation_template_4;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 1:
			formation_template = template;
			source = FormationBlockTemplates(1);
			formation_template_3 = formation_template;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 2:
			formation_template_2 = template;
			source = FormationBlockTemplates(2);
			formation_template_3 = formation_template_2;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 3:
			formation_template_4 = template;
			source = FormationBlockTemplates(3);
			formation_template_3 = formation_template_4;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 4:
			formation_template = template;
			source = FormationBlockTemplates(4);
			formation_template_3 = formation_template;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 5:
			formation_template_2 = template;
			source = FormationBlockTemplates(5);
			formation_template_3 = formation_template_2;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 6:
			formation_template_4 = template;
			source = FormationBlockTemplates(6);
			formation_template_3 = formation_template_4;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 7:
			formation_template = template;
			source = FormationBlockTemplates(7);
			formation_template_3 = formation_template;
			FormationTemplateCopy(formation_template_3, source);
			return;
		case 8:
			formation_template_2 = template;
			source = FormationBlockTemplates(8);
			formation_template_3 = formation_template_2;
			FormationTemplateCopy(formation_template_3, source);
			return;
		}
		break;
	case 0:
	case 4:
		return;
	}
}

/* Adds the leader's heading to the push of the member in slot index: the alignment rule of the flocking. */
void AIGroupMemberAlignWithLeader(uint32_t group, uint32_t member_index, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object = 0, out = 0, out_2 = 0, owner = 0, pitch = 0, position = 0, roll = 0, vector = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = group;
	MEM32(g_esp + 8u) = member_index;
	g_esp = g_esp - 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x4Cu);
	if (esi_2 == 0u)
	{
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x44u;
		g_esp = g_esp + 0xCu;
		*p_esi = esi_2;
		return;
	}
	eax = MEM32(g_esp + 0x50u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	group = MEM32(g_esp);
	position = MEM32(g_esp + 4u);
	entity_ai_3 = AIGroupGetMember(group, position);
	entity_ai_2 = entity_ai_3;
	g_esp = g_esp + 8u;
	if (entity_ai_2 != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		group = MEM32(g_esp);
		entity_ai_3 = AIGroupGetFirstMember(group);
		entity_ai = entity_ai_3;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = EntityAI_owner(entity_ai);
		handle = MEM32(g_esp);
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 8u;
		if (eax == 0u)
		{
			*p_edi = MEM32(g_esp);
			g_esp = g_esp + 4u;
			esi_2 = MEM32(g_esp);
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x44u;
			g_esp = g_esp + 0xCu;
			*p_esi = esi_2;
			return;
		}
		owner = EntityAI_owner(entity_ai);
		if (owner != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = owner;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = GameObjectLastObject;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = *p_ebx;
		edx = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = EntityAI_owner(entity_ai);
		object = MEM32(g_esp + 4u);
		out_2 = MEM32(g_esp + 8u);
		EntityCopyOrientation(object, out_2);
		ecx = g_esp + 0x1Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x64u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		eax = g_esp + 0x20u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		matrix = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch = MEM32(g_esp + 8u);
		roll = MEM32(g_esp + 0xCu);
		MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
		edx = MEM32(g_esp + 0x70u);
		eax = MEM32(g_esp + 0x28u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		out = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch = MEM32(g_esp + 8u);
		VectorSetFromHeadingPitch(out, heading, pitch);
		edx = g_esp + 0x48u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		vector = MEM32(g_esp);
		VectorNormalize(ecx, vector, &ignored_3, p_ebx, p_ebp, &ignored64);
		MEM32(g_esp + 0x44u) = g_esp + 0x4Cu;
		eax = entity_ai_2 + 0x88u;
		g_esp = g_esp + 0x2Cu;
		MEM32(g_esp + 0x1Cu) = eax;
		MEM32(g_esp + 0x14u) = eax;
		ebx = MEM32(g_esp + 0x1Cu);
		ecx = MEM32(g_esp + 0x18u);
		eax = MEM32(g_esp + 0x14u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		*p_ebx = MEM32(g_esp);
		g_esp = g_esp + 4u;
	}
	*p_edi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x44u;
	g_esp = g_esp + 0xCu;
	*p_esi = esi_2;
}

/* The flocking's spacing rule: adds to the member's push a unit vector toward point when distance is
   over 1, away from it when under. */
uint32_t AIGroupMemberKeepSpacing(uint32_t ebp, uint32_t ai_group, uint32_t member_index, uint32_t distance, uint32_t point)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, out = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, saved_point = 0, saved_distance = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = ai_group;
	saved_distance = distance;
	saved_point = point;
	eax = stack_200000;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x18u;
		return ebp;
	}
	esi = MEM32(eax + member_index * 4u + 8u);
	eax = MEM32(esi + 0x44u);
	stack_1C = distance;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	out = g_esp + 0xCu;
	object = eax;
	EntityCopyPosition(object, out);
	stack = g_esp + 0xCu;
	stack_200000 = g_esp;
	ebx = saved_point;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	t2 = x87_float(saved_distance);
	f0 = x87_float(saved_distance);
	if (!(t2 < 1.0))
	{
		ecx = g_esp;
		if (!(f0 > 1.0))
		{
			stack = g_esp;
			stack_1C = ecx;
			ebx = stack;
			eax = stack_1C;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0u));
			t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0u));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
		}
		else
		{
			stack = ecx;
			stack_200000 = g_esp;
			ebx = stack;
			eax = stack_200000;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1C));
			t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1C));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1C));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t4;
		}
	}
	else
	{
		stack_200000 = float_to_bits((float)-f0);
		stack_1C = g_esp;
		stack = g_esp;
		ebx = stack_1C;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000));
		t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_200000));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
	}
	vector = g_esp;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
	stack_1C = g_esp;
	eax = esi + 0x88u;
	stack = eax;
	stack_200000 = eax;
	ebx = stack;
	ecx = stack_1C;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t6 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t6;
	g_esp = g_esp + 0x18u;
	return ebp;
}

/* The flocking's cohesion rule: divides the sum of the members' positions by their number and adds to
   the member's push the way there. The sum passed in is divided again at each call, so later followers
   aim nearer the origin. */
uint32_t AIGroupMemberSteerToCentre(uint32_t ebp, uint32_t ai_group, uint32_t member_index, uint32_t centre)
{
	uint32_t ai_group_2 = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, out = 0, owner = 0, vector = 0;
	uint32_t saved_eax = 0, stack = 0, saved_centre = 0, stack_200000 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = ai_group;
	saved_centre = centre;
	ai_group_2 = stack_200000;
	if (ai_group_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return ebp;
	}
	ai_group = ai_group_2;
	entity_ai = AIGroupGetMember(ai_group, member_index);
	entity_ai_2 = entity_ai;
	stack_200000 = float_to_bits((float)x87_round(1.0 / (double)(int32_t)AIGroup_count(ai_group_2)));
	ebx = saved_centre;
	eax = saved_centre;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_200000));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	owner = EntityAI_owner(entity_ai_2);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
	}
	else
		entity_2 = GameObjectLastObject;
	out = g_esp + 0xCu;
	entity = entity_2;
	EntityCopyPosition(entity, out);
	stack = g_esp + 0xCu;
	stack_200000 = g_esp;
	ebx = saved_centre;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	vector = g_esp;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
	stack = g_esp;
	eax = entity_ai_2 + 0x88u;
	saved_eax = eax;
	stack_200000 = eax;
	ebx = saved_eax;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	g_esp = g_esp + 0x18u;
	return ebp;
}

/* Gives the member in slot its place in a formation: the template's offset for that place, scaled by
   twice the member's radius, goes in its destination as the offset it keeps from the leader. */
uint32_t AIGroupPlaceInFormation(uint32_t eax, uint32_t ai_group, uint32_t member_index, uint32_t slot, uint32_t formation)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, formation_2 = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, owner = 0, pitch = 0, roll = 0, template = 0, vector = 0;
	uint32_t saved_formation = 0, saved_slot = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA8u;
	saved_slot = slot;
	saved_formation = formation;
	ebp = ai_group;
	if (ebp != 0u)
	{
		ai_group = ebp;
		eax = AIGroupGetMember(ai_group, member_index);
		entity_ai = eax;
		if (entity_ai != 0u)
		{
			ai_group = ebp;
			eax = AIGroupGetFirstMember(ai_group);
			if (eax == 0u)
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			owner = EntityAI_owner(eax);
			if (owner != GameObjectLastHandle)
			{
				entity_handle = owner;
				GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				ebx = entity;
			}
			else
				ebx = GameObjectLastObject;
			owner = EntityAI_owner(entity_ai);
			if (owner != GameObjectLastHandle)
			{
				entity_handle = owner;
				GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
				entity_2 = entity;
			}
			else
				entity_2 = GameObjectLastObject;
			formation_2 = saved_formation;
			template = g_esp + 0x30u;
			ai_group = ebp;
			FormationTemplateGet(ai_group, template, formation_2);
			roll = g_esp + 8u;
			pitch = g_esp + 4u;
			heading = g_esp;
			ebx += 0x30u;
			matrix = ebx;
			MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
			ecx = MEM32(g_esp);
			pitch = MEM32(g_esp + 4u);
			heading = ecx;
			out = g_esp + 0x24u;
			VectorSetFromHeadingPitch(out, heading, pitch);
			vector = g_esp + 0x24u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			MEM32(g_esp + 0x1Cu) = 0xBF800000u;
			MEM32(g_esp + 0x20u) = g_esp + 0x24u;
			MEM32(g_esp + 0xCu) = g_esp + 0x24u;
			ebx = MEM32(g_esp + 0x20u);
			eax_2 = MEM32(g_esp + 0xCu);
			f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x1Cu));
			t1 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x1Cu));
			MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x1Cu));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t1;
			eax_2 = (saved_slot * 3u) << 2;
			MEMF(g_esp + 0x10u) = (float)FLOAT_AT(g_esp + 0x30u + eax_2);
			MEM32(g_esp + 0x1Cu) = g_esp + 0x10u;
			MEMF(g_esp + 0x14u) = (float)FLOAT_AT(g_esp + 0x34u + eax_2);
			MEMF(g_esp + 0x18u) = (float)FLOAT_AT(g_esp + 0x38u + eax_2);
			f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
			MEM32(g_esp + 0xCu) = g_esp + 0x10u;
			MEMF(g_esp + 0x20u) = (float)x87_round(f0 + f0);
			ebx = MEM32(g_esp + 0x1Cu);
			eax_2 = MEM32(g_esp + 0xCu);
			f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x20u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x20u));
			MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x20u));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t2;
			EntityAI_destination_BITS(entity_ai)[0] = MEM32(g_esp + 0x10u);
			EntityAI_destination_BITS(entity_ai)[1] = MEM32(g_esp + 0x14u);
			EntityAI_destination_BITS(entity_ai)[2] = MEM32(g_esp + 0x18u);
			eax = EntityAI_state_flags(entity_ai) & ~0x10u;
			EntityAI_state_flags(entity_ai) = eax;
		}
	}
	g_esp = g_esp + 0xA8u;
	return eax;
}

/* The kind 2 callback of AIGroupSetFormation: places the child of the slot in the wedge, the followers
   back and out on both sides of the leader. */
uint32_t AIGroupPlaceWedge(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0, formation = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		formation = 2u;
		slot = eax;
		eax = member_index;
		member_index = eax;
		eax = AIGroupPlaceInFormation(eax, ai_group, member_index, slot, formation);
	}
	return eax;
}

/* The kind 3 callback of AIGroupSetFormation: places the child of the slot in a single file behind the
   leader, 3 units apart. */
uint32_t AIGroupPlaceColumn(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0, formation = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		formation = 3u;
		slot = eax;
		eax = member_index;
		member_index = eax;
		eax = AIGroupPlaceInFormation(eax, ai_group, member_index, slot, formation);
	}
	return eax;
}

/* The kind 4 callback of AIGroupSetFormation: places the child of the slot in two files side by side
   behind the leader. */
uint32_t AIGroupPlaceBlock(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0, formation = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		formation = 4u;
		slot = eax;
		eax = member_index;
		member_index = eax;
		eax = AIGroupPlaceInFormation(eax, ai_group, member_index, slot, formation);
	}
	return eax;
}

/* The kind 6 callback of AIGroupSetFormation: places the child of the slot in a wedge ahead of the
   leader, the followers out and in front on both sides. */
uint32_t AIGroupPlaceInvertedWedge(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0, formation = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		formation = 6u;
		slot = eax;
		eax = member_index;
		member_index = eax;
		eax = AIGroupPlaceInFormation(eax, ai_group, member_index, slot, formation);
	}
	return eax;
}

/* The flocking of formation 1: sorts the members by distance from the leader, then gives each follower a
   destination 100 units from the leader, level, along the sum of three pushes: spacing, the leader's
   heading and the group's centre. */
uint32_t AIGroupSpreadMembers(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t group)
{
	uint32_t ai_group = 0, centre = 0, distance = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, entity_ai_4 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_3 = 0, member_index = 0, object = 0, out = 0, owner = 0, owner_2 = 0, point = 0, position = 0, reference_index = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = group;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp - 0x44u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(ebp_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	group = MEM32(g_esp);
	position = MEM32(g_esp + 4u);
	AIGroupGetMember(group, position);
	g_esp = g_esp + 8u;
	if (edi_2 == 0u)
	{
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return ebx;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	group = MEM32(g_esp);
	edi_2 = AIGroupSortNearestFirst(edi_2, group);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	group = MEM32(g_esp);
	entity_ai_2 = AIGroupGetFirstMember(group);
	MEM32(ebp_2 - 0x18u) = entity_ai_2;
	MEM32(ebp_2 - 0x44u) = 0u;
	MEM32(ebp_2 - 0x40u) = 0u;
	MEM32(ebp_2 - 0x3Cu) = 0u;
	esi_2 = 0u;
	g_esp = g_esp + 8u;
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		group = MEM32(g_esp);
		position = MEM32(g_esp + 4u);
		entity_ai_2 = AIGroupGetMember(group, position);
		entity_ai_3 = entity_ai_2;
		g_esp = g_esp + 8u;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = owner;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			owner_2 = EntityAI_owner(entity_ai_3);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = owner_2;
			object = MEM32(g_esp + 4u);
			out = MEM32(g_esp + 8u);
			EntityCopyPosition(object, out);
			MEM32(ebp_2 - 4u) = ebp_2 - 0x38u;
			MEM32(ebp_2 - 0xCu) = ebp_2 - 0x44u;
			MEM32(ebp_2 - 8u) = ebp_2 - 0x44u;
			ebx_2 = MEM32(ebp_2 - 0xCu);
			ecx = MEM32(ebp_2 - 4u);
			eax = MEM32(ebp_2 - 8u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			g_esp = g_esp + 0xCu;
		}
		esi_2++;
	} while ((int32_t)esi_2 < 0x26);
	eax = MEM32(edi_2 + 0x5Cu);
	ebx_2 = 1u;
	MEM32(ebp_2 - 4u) = 1u;
	if ((int32_t)eax <= 1)
	{
		g_esp = g_esp + 4u;
		ebx = MEM32(g_esp);
		g_esp = ebp_2;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return ebx;
	}
	do
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		group = MEM32(g_esp);
		position = MEM32(g_esp + 4u);
		entity_ai_2 = AIGroupGetMember(group, position);
		entity_ai_4 = entity_ai_2;
		g_esp = g_esp + 8u;
		if (entity_ai_4 != 0u)
		{
			owner = EntityAI_owner(entity_ai_4);
			if (owner != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = owner;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			owner_2 = EntityAI_owner(entity_ai_4);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = owner_2;
			object = MEM32(g_esp + 4u);
			out = MEM32(g_esp + 8u);
			EntityCopyPosition(object, out);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			group = MEM32(g_esp);
			reference_index = MEM32(g_esp + 4u);
			eax = AIGroupFindNearestMember(group, reference_index);
			g_esp = g_esp + 0x14u;
			if ((int32_t)eax < 0 || (int32_t)eax >= 0x26)
			{
				eax = MEM32(ebp_2 - 0x38u);
				ecx = MEM32(ebp_2 - 0x34u);
				edx = MEM32(ebp_2 - 0x30u);
				MEM32(ebp_2 - 8u) = 0x3F800000u;
				MEM32(ebp_2 - 0x2Cu) = eax;
				MEM32(ebp_2 - 0x28u) = ecx;
				MEM32(ebp_2 - 0x24u) = edx;
			}
			else
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				group = MEM32(g_esp);
				position = MEM32(g_esp + 4u);
				entity_ai_2 = AIGroupGetMember(group, position);
				entity_ai = entity_ai_2;
				owner = EntityAI_owner(entity_ai);
				g_esp = g_esp + 8u;
				if (owner != GameObjectLastHandle)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = owner;
					handle = MEM32(g_esp);
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
					g_esp = g_esp + 4u;
				}
				else
					eax = GameObjectLastObject;
				owner_2 = EntityAI_owner(entity_ai);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x2Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = owner_2;
				object = MEM32(g_esp + 4u);
				out = MEM32(g_esp + 8u);
				EntityCopyPosition(object, out);
				MEM32(ebp_2 - 0xCu) = ebp_2 - 0x38u;
				MEM32(ebp_2 - 0x10u) = ebp_2 - 0x2Cu;
				ebx_2 = MEM32(ebp_2 - 0x10u);
				ecx = MEM32(ebp_2 - 0xCu);
				f0 = x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
				f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
				f2 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(ebp_2 - 0x14u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
				ebx_2 = MEM32(ebp_2 - 4u);
				MEM32(ebp_2 - 8u) = MEM32(ebp_2 - 0x14u);
				g_esp = g_esp + 0xCu;
			}
			ecx = MEM32(ebp_2 - 8u);
			edx = MEM32(ebp_2 + 8u);
			edi_2 = entity_ai_4 + 0x88u;
			MEM32(edi_2) = 0u;
			EntityAI_push_BITS(entity_ai_4)[1] = 0u;
			EntityAI_push_BITS(entity_ai_4)[2] = 0u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x2Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			ai_group = MEM32(g_esp);
			member_index = MEM32(g_esp + 4u);
			distance = MEM32(g_esp + 8u);
			point = MEM32(g_esp + 0xCu);
			ebp_2 = AIGroupMemberKeepSpacing(ebp_2, ai_group, member_index, distance, point);
			eax = MEM32(ebp_2 + 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			group = MEM32(g_esp);
			member_index = MEM32(g_esp + 4u);
			AIGroupMemberAlignWithLeader(group, member_index, &ebx_2, &ebp_2, &entity_ai_4, &edi_2);
			edx = MEM32(ebp_2 + 8u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x44u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			ai_group = MEM32(g_esp);
			member_index = MEM32(g_esp + 4u);
			centre = MEM32(g_esp + 8u);
			ebp_2 = AIGroupMemberSteerToCentre(ebp_2, ai_group, member_index, centre);
			MEM32(ebp_2 - 0x10u) = edi_2;
			ebx_2 = MEM32(ebp_2 - 0x10u);
			t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebx_2 + 8u));
			f0 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebx_2))));
			g_esp = g_esp + 0x24u;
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
				MEMF(ebp_2 - 0x20u) = (float)f0;
			}
			else
				MEMF(ebp_2 - 0x20u) = (float)f0;
			ebx_2 = MEM32(ebp_2 - 0x18u);
			eax = MEM32(ebx_2 + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			edx = MEM32(ebx_2 + 0x44u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x2Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			object = MEM32(g_esp + 4u);
			out = MEM32(g_esp + 8u);
			EntityCopyPosition(object, out);
			MEM32(ebp_2 - 0x1Cu) = 0x42C80000u;
			MEM32(ebp_2 - 0xCu) = edi_2;
			MEM32(ebp_2 - 0x10u) = edi_2;
			ebx_2 = MEM32(ebp_2 - 0xCu);
			eax = MEM32(ebp_2 - 0x10u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ebp_2 - 0x1Cu));
			t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ebp_2 - 0x1Cu));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ebp_2 - 0x1Cu));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			MEM32(entity_ai_4 + 0x8Cu) = 0u;
			MEM32(ebp_2 - 0xCu) = edi_2;
			MEM32(ebp_2 - 0x20u) = ebp_2 - 0x2Cu;
			MEM32(ebp_2 - 0x10u) = entity_ai_4 + 0x58u;
			ebx_2 = MEM32(ebp_2 - 0x20u);
			ecx = MEM32(ebp_2 - 0xCu);
			eax = MEM32(ebp_2 - 0x10u);
			f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
			t7 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t7;
			edi_2 = MEM32(ebp_2 + 8u);
			ebx_2 = MEM32(ebp_2 - 4u);
			MEM32(entity_ai_4 + 4u) = MEM32(entity_ai_4 + 4u) & ~0x10u;
			g_esp = g_esp + 0xCu;
		}
		eax = MEM32(edi_2 + 0x5Cu);
		ebx_2++;
		MEM32(ebp_2 - 4u) = ebx_2;
	} while ((int32_t)ebx_2 < (int32_t)eax);
	g_esp = g_esp + 4u;
	ebx = MEM32(g_esp);
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	return ebx;
}

/* When a PlayerStandInEntityNode's entity takes its place, puts the new handle where the
   OnAITargetTrigger held the node's, as watched or as target. */
void AITargetTriggerReplaceTargetHandles(uint32_t object, uint32_t data)
{
	uint32_t target = 0, watched = 0;

	if (data == 0u)
		return;
	watched = OnAITargetTrigger_watched(object);
	if ((watched & 0x7C0000u) == 0x2C0000u && (watched & 0x3F800u) == 0x800u && watched == ObjectReplacedMessage_old_node(data))
	{
		OnAITargetTrigger_watched(object) = ObjectReplacedMessage_new_node(data);
		return;
	}
	target = OnAITargetTrigger_target(object);
	if ((target & 0x7C0000u) == 0x2C0000u && (target & 0x3F800u) == 0x800u && target == ObjectReplacedMessage_old_node(data))
		OnAITargetTrigger_target(object) = ObjectReplacedMessage_new_node(data);
}

/* Sets up an OnAITargetTrigger: the Trigger part, its name "On AI Target", no watched and no target,
   target_type -1. */
void AITargetTriggerReset(uint32_t data, uint32_t object, uint32_t entry, uint32_t trigger_handle)
{
	uint32_t data_2 = 0, handle = 0, on_ai_target_trigger = 0, on_ai_target_trigger_2 = 0, trigger_handle_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		trigger_handle_2 = trigger_handle;
		on_ai_target_trigger = object;
		handle = trigger_handle_2;
		TriggerInitialize(handle, on_ai_target_trigger, data_2);
		on_ai_target_trigger_2 = object;
		MEM32(Trigger_name_VA(on_ai_target_trigger_2)) = MEM32(OnAITargetText_VA);
		MEM32(Trigger_name_VA(on_ai_target_trigger_2) + 0x4u) = MEM32(OnAITargetText_VA + 0x4u);
		MEM32(Trigger_name_VA(on_ai_target_trigger_2) + 0x8u) = MEM32(OnAITargetText_VA + 0x8u);
		MEM8(Trigger_name_VA(on_ai_target_trigger_2) + 0xCu) = MEM8(OnAITargetText_VA + 0xCu);
		OnAITargetTrigger_watched(object) = 0u;
		OnAITargetTrigger_target(object) = 0u;
		OnAITargetTrigger_resolved(object) = 0u;
		OnAITargetTrigger_target_type(object) = -1;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Whether an entity's target (its AI's, or without an AI its first locked one) is the object given, or
   any member of the spawn group given. */
uint32_t AITargetTriggerContainsEntity(uint32_t target_handle, uint32_t entity)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, esi = 0, node_handle = 0, target_handle_2 = 0;

	entity_2 = entity;
	entity_3 = entity_2;
	target_handle_2 = target_handle;
	ebx = 0u;
	entity_ai = EntityGetAI(entity_3);
	if (entity_ai == 0u)
	{
		if (Entity_lock_on(entity_2) == 0u)
		{
			eax = 0u;
			return eax;
		}
		esi = Entity_lock_targets(entity_2)[0];
	}
	else
		esi = EntityAI_target(entity_ai);
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	if ((target_handle_2 & 0x7C0000u) != 0x2C0000u || (target_handle_2 & 0x3F800u) != 0x7800u)
	{
		if (esi == target_handle_2 && target_handle_2 != 0u)
			ebx = 1u;
		eax = ebx;
		return eax;
	}
	node_handle = target_handle_2;
	eax = NodeGetOwnPart(node_handle);
	edi = MEM32(eax + 0x350u);
	edx = 0u;
	if ((int32_t)edi <= 0)
	{
		eax = ebx;
		return eax;
	}
	eax += 0x18u;
	for (;;)
	{
		if (MEM32(eax + 0x194u) != 0u)
		{
			ecx = MEM32(eax);
			if (ecx != 0u && esi == ecx)
				break;
		}
		edx++;
		eax += 4u;
		if ((int32_t)edi <= (int32_t)edx)
		{
			eax = ebx;
			return eax;
		}
	}
	ebx = 1u;
	eax = ebx;
	return eax;
}

/* For OnAITargetTrigger and HasLOSTrigger: turns a PlayerStandInEntityNode in either of the trigger's
   two handles into its player's entity (0 when there is none). */
void AITargetTriggerResolveTargetHandles(uint32_t object)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ecx = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, target = 0, watched = 0;

	watched = OnAITargetTrigger_watched(object);
	if ((watched & 0x7C0000u) == 0x2C0000u && (watched & 0x3F800u) == 0x800u)
	{
		entity_handle = watched;
		PlayerStandInEntityNodeGetObject(entity_handle, &eax, &ignored);
		ecx = ((int32_t)eax >> 18) & 0x1Fu;
		if (ecx != 1u)
		{
			zero = ecx - 2u == 0u;
			OnAITargetTrigger_watched(object) = ((zero == 0u) - 1u) & eax;
		}
		else
		{
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
			{
				OnAITargetTrigger_watched(object) = 0u;
				return;
			}
			OnAITargetTrigger_watched(object) = MEM32(eax + 0x44u);
		}
	}
	target = OnAITargetTrigger_target(object);
	if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x800u)
		return;
	node_handle = target;
	PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
	ecx = ((int32_t)eax >> 18) & 0x1Fu;
	if (ecx != 1u)
	{
		zero = ecx - 2u == 0u;
		OnAITargetTrigger_target(object) = ((zero == 0u) - 1u) & eax;
		return;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		OnAITargetTrigger_target(object) = 0u;
		return;
	}
	OnAITargetTrigger_target(object) = MEM32(eax + 0x44u);
}

/* Evaluates an OnAITargetTrigger: true while the watched entity, or a member of the watched spawn group,
   targets the trigger's target or, when target_type is set, anything of that type. */
void AITargetTriggerEvaluate(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, entity_ai = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, on_ai_target_trigger = 0, on_ai_target_trigger_2 = 0, target = 0, watched = 0;
	uint32_t saved_eax = 0, stack = 0;

	on_ai_target_trigger = object;
	MEM32(data) = Trigger_state(on_ai_target_trigger);
	ebx = 0u;
	if (OnAITargetTrigger_watched(on_ai_target_trigger) == 0u)
	{
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) == 0u)
			return;
		on_ai_target_trigger_2 = on_ai_target_trigger;
		TriggerFlagClear(on_ai_target_trigger_2);
		return;
	}
	if (OnAITargetTrigger_resolved(on_ai_target_trigger) == ebx)
	{
		AITargetTriggerResolveTargetHandles(on_ai_target_trigger);
		OnAITargetTrigger_resolved(on_ai_target_trigger) = 1u;
	}
	watched = OnAITargetTrigger_watched(on_ai_target_trigger);
	eax = ((int32_t)watched >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 0xBu || (watched & 0x3F800u) != 0x7800u)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) == 0u)
				return;
			on_ai_target_trigger_2 = on_ai_target_trigger;
			TriggerFlagClear(on_ai_target_trigger_2);
			return;
		}
		entity_handle = watched;
		eax = NodeGetOwnPart(entity_handle);
		saved_eax = eax;
		if (eax == ebx)
		{
			OnAITargetTrigger_watched(on_ai_target_trigger) = ebx;
			return;
		}
		stack = ebx;
		if ((int32_t)MEM32(eax + 0x350u) <= (int32_t)ebx)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			{
				on_ai_target_trigger_2 = on_ai_target_trigger;
				TriggerFlagClear(on_ai_target_trigger_2);
			}
			return;
		}
		ebp = eax + 0x18u;
		do
		{
			if (MEM32(ebp + 0x194u) == 0u)
			{
				if (ebx != 0u)
				{
					if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
						return;
					on_ai_target_trigger_2 = on_ai_target_trigger;
					TriggerFlagSet(on_ai_target_trigger_2);
					return;
				}
			}
			else
			{
				eax = MEM32(ebp);
				if (eax == 0u)
				{
					if (ebx != 0u)
					{
						if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
							return;
						on_ai_target_trigger_2 = on_ai_target_trigger;
						TriggerFlagSet(on_ai_target_trigger_2);
						return;
					}
				}
				else
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						edi = eax;
					}
					else
						edi = GameObjectLastObject;
					if (edi == 0u || MEM32(edi + 0x1A0u) == 0u)
					{
						if (ebx != 0u)
						{
							if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
								return;
							on_ai_target_trigger_2 = on_ai_target_trigger;
							TriggerFlagSet(on_ai_target_trigger_2);
							return;
						}
					}
					else
					{
						target = OnAITargetTrigger_target(on_ai_target_trigger);
						if (target == 0u)
						{
							entity = edi;
							entity_ai = EntityGetAI(entity);
							if (entity_ai == 0u)
								edi = MEM32(edi + 0x1A8u);
							else
								edi = EntityAI_target(entity_ai);
							if (edi != 0u && (((int32_t)edi >> 11) & 0x7Fu) == (uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger))
							{
								if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
									return;
								on_ai_target_trigger_2 = on_ai_target_trigger;
								TriggerFlagSet(on_ai_target_trigger_2);
								return;
							}
							ebx = 0u;
						}
						else
						{
							entity_3 = edi;
							eax = AITargetTriggerContainsEntity(target, entity_3);
							ebx = eax;
							if (ebx != 0u)
							{
								if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
									return;
								on_ai_target_trigger_2 = on_ai_target_trigger;
								TriggerFlagSet(on_ai_target_trigger_2);
								return;
							}
						}
					}
				}
			}
			ebp += 4u;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(saved_eax + 0x350u));
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
		{
			on_ai_target_trigger_2 = on_ai_target_trigger;
			TriggerFlagClear(on_ai_target_trigger_2);
		}
		return;
	}
	if (watched != GameObjectLastHandle)
	{
		entity_handle = watched;
		GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
		entity_4 = entity_2;
	}
	else
		entity_4 = GameObjectLastObject;
	if (entity_4 == ebx)
	{
		OnAITargetTrigger_watched(on_ai_target_trigger) = ebx;
		return;
	}
	if ((uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger) == 0xFFFFFFFFu)
	{
		target = OnAITargetTrigger_target(on_ai_target_trigger);
		entity_3 = entity_4;
		eax = AITargetTriggerContainsEntity(target, entity_3);
		if (eax == ebx)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			{
				on_ai_target_trigger_2 = on_ai_target_trigger;
				TriggerFlagClear(on_ai_target_trigger_2);
			}
			return;
		}
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			return;
		on_ai_target_trigger_2 = on_ai_target_trigger;
		TriggerFlagSet(on_ai_target_trigger_2);
		return;
	}
	entity = entity_4;
	entity_ai = EntityGetAI(entity);
	if (entity_ai == ebx)
	{
		if (Entity_lock_on(entity_4) == ebx)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			{
				on_ai_target_trigger_2 = on_ai_target_trigger;
				TriggerFlagClear(on_ai_target_trigger_2);
			}
			return;
		}
		edi = Entity_lock_targets(entity_4)[0];
	}
	else
		edi = EntityAI_target(entity_ai);
	if (edi == ebx || (((int32_t)edi >> 11) & 0x7Fu) != (uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger))
	{
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
		{
			on_ai_target_trigger_2 = on_ai_target_trigger;
			TriggerFlagClear(on_ai_target_trigger_2);
		}
		return;
	}
	if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
		return;
	on_ai_target_trigger_2 = on_ai_target_trigger;
	TriggerFlagSet(on_ai_target_trigger_2);
}

void ObjectPairIsVisibleByHandle_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	ObjectPairIsVisibleByHandle(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void ObjectPairIsVisibleByHandleTail_entry(void)
{
	g_eax = ObjectPairIsVisibleByHandleTail(g_eax);
	g_esp += 4u;
}

void ObjectPairIsVisibleByHandleReturn_entry(void)
{
	ObjectPairIsVisibleByHandleReturn();
	g_esp += 4u;
}

void TargetListRequestRebuild_entry(void)
{
	TargetListRequestRebuild();
	g_esp += 4u;
}

void EntityAIPoolInitialize_entry(void)
{
	g_eax = EntityAIPoolInitialize();
	g_esp += 4u;
}

void EntityAIFromIndex_entry(void)
{
	g_eax = EntityAIFromIndex(ARG32(0));
	g_esp += 4u;
}

void AICanSeeObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	AICanSeeObject(ARG32(0), ARG32(1), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void EntityAIPoolUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityAIPoolUpdate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AICallResetBehaviour_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AICallResetBehaviour(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AICallResetBehaviourReturn_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AICallResetBehaviourReturn(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIAnswerStateRequest_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIAnswerStateRequest(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIDeliverEvent_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIDeliverEvent(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRuleConditionsHold_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRuleConditionsHold(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIScheduleRule_entry(void)
{
	g_eax = AIScheduleRule(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void AIScheduleStateStart_entry(void)
{
	g_eax = AIScheduleStateStart(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MovementPatternFigureNodesDestroyAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigureNodesDestroyAll();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneRaycastIsClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	SceneRaycastIsClear(ARG32(0), ARG32(1), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void AIInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIInitialize(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRunRule_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRunRule(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIsInitialize_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	AIsInitialize(&eax_out, &ebx_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void AIRunRulesOfClass_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRunRulesOfClass(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRunStateRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRunStateRules(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIStartStateRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIStartStateRules(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRunUnscheduledRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIRunUnscheduledRules(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIEnterNextState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIEnterNextState(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIUpdateDistances_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIUpdateDistances(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRefreshAndStartRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRefreshAndStartRules(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = AIUpdate(g_ebx, g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIChannelActionSetEnabled_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIChannelActionSetEnabled(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TargetListPositiveTeamGetEntries_entry(void)
{
	g_eax = TargetListPositiveTeamGetEntries();
	g_esp += 4u;
}

void TargetListNegativeTeamGetEntries_entry(void)
{
	g_eax = TargetListNegativeTeamGetEntries();
	g_esp += 4u;
}

void TargetListPositiveTeamGetCount_entry(void)
{
	g_eax = TargetListPositiveTeamGetCount();
	g_esp += 4u;
}

void TargetListNegativeTeamGetCount_entry(void)
{
	g_eax = TargetListNegativeTeamGetCount();
	g_esp += 4u;
}

void TargetListBuild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	TargetListBuild(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void EntityAISetKind_entry(void)
{
	g_eax = EntityAISetKind(g_eax, ARG32(0), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void PairTableAddObject_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PairTableAddObject(g_ebx, ARG32(0), ARG32(1), &eax_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PairTableRemoveObject_entry(void)
{
	PairTableRemoveObject(ARG32(1));
	g_esp += 4u;
}

void ObjectPairGetCachedDistance_entry(void)
{
	g_eax = ObjectPairGetCachedDistance(ARG32(1), ARG32(3));
	g_esp += 4u;
}

void AICallStrikeOnNearestSpawnGroup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	AICallStrikeOnNearestSpawnGroup(ARG32(0), ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void ObjectIsInFrontCone_entry(void)
{
	g_eax = ObjectIsInFrontCone(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectPairLineOfSightClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	ObjectPairLineOfSightClear(ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void AIStartMaintainDist_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIStartMaintainDist(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectPairMeasure_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	ObjectPairMeasure(g_ecx, g_edi, ARG32(1), ARG32(2), ARG32(3), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void ObjectPairGetDistance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectPairGetDistance(g_ebp, ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectPairIsVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	ObjectPairIsVisible(ARG32(1), ARG32(2), ARG32(3), ARG32(5), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void AIBehavioursClear_entry(void)
{
	AIBehavioursClear(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIStatesAndRulesClear_entry(void)
{
	g_eax = AIStatesAndRulesClear();
	g_esp += 4u;
}

void AIBehaviourCopy_entry(void)
{
	AIBehaviourCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGetBehaviourInstance_entry(void)
{
	g_eax = AIGetBehaviourInstance(ARG32(0));
	g_esp += 4u;
}

void AISetActivity_entry(void)
{
	AISetActivity(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIDataRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIDataRelease();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIDataCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIDataCreate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcAIDataReadBehaviours_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	gcAIDataReadBehaviours(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIBehaviourEnterNextState_entry(void)
{
	g_eax = AIBehaviourEnterNextState(ARG32(0));
	g_esp += 4u;
}

void AIGetPreviousState_entry(void)
{
	g_eax = AIGetPreviousState(ARG32(0));
	g_esp += 4u;
}

void AIBehaviourInstanceAllocate_entry(void)
{
	AIBehaviourInstanceAllocate(ARG32(0));
	g_esp += 4u;
}

void AIBehaviourInstanceRelease_entry(void)
{
	AIBehaviourInstanceRelease(ARG32(0));
	g_esp += 4u;
}

void AIRequestState_entry(void)
{
	g_eax = AIRequestState(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGetStateCategory_entry(void)
{
	g_eax = AIGetStateCategory(ARG32(0));
	g_esp += 4u;
}

void AIGetState_entry(void)
{
	g_eax = AIGetState(ARG32(0));
	g_esp += 4u;
}

void AIGetActivity_entry(void)
{
	g_eax = AIGetActivity(ARG32(0));
	g_esp += 4u;
}

void AICanStartActivity_entry(void)
{
	g_eax = AICanStartActivity(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIStartActivity_entry(void)
{
	g_eax = AIStartActivity(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIStateClear_entry(void)
{
	AIStateClear(ARG32(0));
	g_esp += 4u;
}

void gcAIDataReadRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	gcAIDataReadRules(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcAIDataReadStates_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	gcAIDataReadStates(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIStateFindByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIStateFindByName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIStatesClear_entry(void)
{
	AIStatesClear();
	g_esp += 4u;
}

void AIStatesShutdown_entry(void)
{
	g_eax = AIStatesShutdown();
	g_esp += 4u;
}

void AIDataCreateInstance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIDataCreateInstance();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityAIPoolReset_entry(void)
{
	g_eax = EntityAIPoolReset(ARG32(0));
	g_esp += 4u;
}

void AIRestartTimers_entry(void)
{
	g_eax = AIRestartTimers(ARG32(0));
	g_esp += 4u;
}

void EntityAIPoolGet_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	EntityAIPoolGet(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void EntityAIPoolFindNextActive_entry(void)
{
	g_eax = EntityAIPoolFindNextActive(ARG32(0));
	g_esp += 4u;
}

void EntityAIPoolReleaseCurrent_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EntityAIPoolReleaseCurrent(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityAIPoolReleaseByIndex_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntityAIPoolReleaseByIndex(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFireStepsRowClear_entry(void)
{
	AIFireStepsRowClear(ARG32(0));
	g_esp += 4u;
}

void AIFireStepsRunNext_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFireStepsRunNext(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FlagsSetMask_entry(void)
{
	g_eax = FlagsSetMask(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void EntityAISetSkillTier_entry(void)
{
	EntityAISetSkillTier(ARG32(0));
	g_esp += 4u;
}

void EntityAICopy_entry(void)
{
	EntityAICopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EntityAIInit_entry(void)
{
	EntityAIInit(ARG32(0));
	g_esp += 4u;
}

void EntityAIPoolAdd_entry(void)
{
	g_eax = EntityAIPoolAdd(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIThemeCopy_entry(void)
{
	AIThemeCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIThemesAdd_entry(void)
{
	AIThemesAdd(ARG32(0));
	g_esp += 4u;
}

void AIThemeRead_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIThemeRead(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIThemesClear_entry(void)
{
	AIThemesClear();
	g_esp += 4u;
}

void AISetTheme_entry(void)
{
	g_eax = AISetTheme(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void gcAIDataReadThemes_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	gcAIDataReadThemes(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGroupAddMember_entry(void)
{
	g_eax = AIGroupAddMember(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupGetMember_entry(void)
{
	g_eax = AIGroupGetMember(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupGetFirstMember_entry(void)
{
	g_eax = AIGroupGetFirstMember(ARG32(0));
	g_esp += 4u;
}

void AIGroupGetNextMember_entry(void)
{
	g_eax = AIGroupGetNextMember(ARG32(0));
	g_esp += 4u;
}

void AIGroupRemoveMember_entry(void)
{
	g_eax = AIGroupRemoveMember(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupClear_entry(void)
{
	g_eax = AIGroupClear(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIGroupReset_entry(void)
{
	g_eax = AIGroupReset(ARG32(0));
	g_esp += 4u;
}

void AIGroupCopyLeaderState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupCopyLeaderState(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGroupSetMemberTargets_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupSetMemberTargets(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGroupAssignRoles_entry(void)
{
	AIGroupAssignRoles(ARG32(0));
	g_esp += 4u;
}

void AIGroupAssignRolesSecondary_entry(void)
{
	AIGroupAssignRolesSecondary(ARG32(0));
	g_esp += 4u;
}

void AIGroupMemberRunRules_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIGroupMemberRunRules(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGroupAllocate_entry(void)
{
	AIGroupAllocate(ARG32(0));
	g_esp += 4u;
}

void FloatCompare_entry(void)
{
	g_eax = FloatCompare(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupSetFormation_entry(void)
{
	AIGroupSetFormation(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupRemoveMemberByHandle_entry(void)
{
	AIGroupRemoveMemberByHandle(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupRebuild_entry(void)
{
	AIGroupRebuild(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupDestroy_entry(void)
{
	g_eax = AIGroupDestroy(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIGroupJoin_entry(void)
{
	AIGroupJoin(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupUpdate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIIsHeldByGroup_entry(void)
{
	g_eax = AIIsHeldByGroup(ARG32(0));
	g_esp += 4u;
}

void AIGroupSortNearestFirst_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	g_edi = AIGroupSortNearestFirst(g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_esp += 4u;
}

void AIGroupFindNearestMember_entry(void)
{
	g_eax = AIGroupFindNearestMember(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupRefreshNearby_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	AIGroupRefreshNearby(g_ebx, g_esi, ARG32(0), &ebp_out, &edi_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_ebp = ebp_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void AIGroupRefreshByGroupId_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupRefreshByGroupId(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGroupRefresh_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi;
	uint32_t ebp_out = g_ebp;
	uint32_t edi_out = g_edi;
	AIGroupRefresh(g_ebx, ARG32(0), &ebp_out, &edi_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_ebp = ebp_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void AIGroupInitPrimary_entry(void)
{
	AIGroupInitPrimary(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupInitSecondary_entry(void)
{
	AIGroupInitSecondary(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupCreate_entry(void)
{
	AIGroupCreate(ARG32(0));
	g_esp += 4u;
}

void AIRollSkillChance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRollSkillChance(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRandomDelayBySkill_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(AIRandomDelayBySkill(ARG32(0)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIScaleBySkill_entry(void)
{
	x87_push(AIScaleBySkill(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void AIRandomLookPauseBySkill_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(AIRandomLookPauseBySkill(ARG32(0)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGetStrikeLimitBySkill_entry(void)
{
	g_eax = AIGetStrikeLimitBySkill(ARG32(0));
	g_esp += 4u;
}

void TypeIndexGet_entry(void)
{
	g_eax = TypeIndexGet(ARG32(0));
	g_esp += 4u;
}

void AISetAimScatterFromSkill_entry(void)
{
	AISetAimScatterFromSkill(ARG32(0));
	g_esp += 4u;
}

void AIUpdateAlert_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIUpdateAlert(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFireNextStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFireNextStep(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityAIReactToEventSource_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EntityAIReactToEventSource(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFireStepsInit_entry(void)
{
	AIFireStepsInit();
	g_esp += 4u;
}

void AIFireStepsInitReturn_entry(void)
{
	AIFireStepsInitReturn();
	g_esp += 4u;
}

void AIObjectInstallHandlers_entry(void)
{
	AIObjectInstallHandlers(ARG32(0));
	g_esp += 4u;
}

void AIDataFireNextStep_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIDataFireNextStep(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIResetBehaviour_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIResetBehaviour(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIPullGunTrigger_entry(void)
{
	g_eax = AIPullGunTrigger(ARG32(0));
	g_esp += 4u;
}

void AIPullMissileTrigger_entry(void)
{
	g_eax = AIPullMissileTrigger(ARG32(0));
	g_esp += 4u;
}

void AIPullGunTriggerEntry_entry(void)
{
	g_eax = AIPullGunTriggerEntry(ARG32(0));
	g_esp += 4u;
}

void AIPullMissileTriggerEntry_entry(void)
{
	g_eax = AIPullMissileTriggerEntry(ARG32(0));
	g_esp += 4u;
}

void AIChooseWeapon_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIChooseWeapon(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIOnEvent_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIOnEvent(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIChangeState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIChangeState(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIDataInitFireSteps_entry(void)
{
	AIDataInitFireSteps();
	g_esp += 4u;
}

void AIUpdateWeaponChoice_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIUpdateWeaponChoice(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIInstallFunctions_entry(void)
{
	AIInstallFunctions(ARG32(0));
	g_esp += 4u;
}

void AIConditionHasAssignedTarget_entry(void)
{
	g_eax = AIConditionHasAssignedTarget(ARG32(0));
	g_esp += 4u;
}

void AIConditionTargetAndPlayerNear_entry(void)
{
	g_eax = AIConditionTargetAndPlayerNear(ARG32(0));
	g_esp += 4u;
}

void AIConditionHasPath_entry(void)
{
	g_eax = AIConditionHasPath(ARG32(0));
	g_esp += 4u;
}

void AIConditionNotEngaged_entry(void)
{
	g_eax = AIConditionNotEngaged(ARG32(0));
	g_esp += 4u;
}

void AIConditionPlayerInSight_entry(void)
{
	g_eax = AIConditionPlayerInSight(ARG32(0));
	g_esp += 4u;
}

void AIConditionTargetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionTargetVisible(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionTargetIsBattloid_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionTargetIsBattloid(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionTargetIsGuardian_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionTargetIsGuardian(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionTargetIsFighter_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionTargetIsFighter(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionTimerElapsed_entry(void)
{
	g_eax = AIConditionTimerElapsed(ARG32(0), ARG32(2));
	g_esp += 4u;
}

void AIConditionSecondTimerElapsed_entry(void)
{
	g_eax = AIConditionSecondTimerElapsed(ARG32(0), ARG32(2));
	g_esp += 4u;
}

void AIConditionWithinBattleRange_entry(void)
{
	g_eax = AIConditionWithinBattleRange(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionTargetInRange_entry(void)
{
	g_eax = AIConditionTargetInRange(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionWithinMissileBattleRange_entry(void)
{
	g_eax = AIConditionWithinMissileBattleRange(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionDestinationDistanceUnder_entry(void)
{
	g_eax = AIConditionDestinationDistanceUnder(ARG32(0), ARG32(2));
	g_esp += 4u;
}

void AIConditionActivityIs_entry(void)
{
	g_eax = AIConditionActivityIs(ARG32(0), ARG32(2));
	g_esp += 4u;
}

void AIConditionOwnerModeIs_entry(void)
{
	g_eax = AIConditionOwnerModeIs(ARG32(0), ARG32(2));
	g_esp += 4u;
}

void AIConditionHasTarget_entry(void)
{
	g_eax = AIConditionHasTarget(ARG32(0));
	g_esp += 4u;
}

void AIConditionWithinOriginRange_entry(void)
{
	g_eax = AIConditionWithinOriginRange(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionHasReturned_entry(void)
{
	g_eax = AIConditionHasReturned(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIConditionHitPointsOver_entry(void)
{
	g_eax = AIConditionHitPointsOver(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIRuleClearConditions_entry(void)
{
	g_eax = AIRuleClearConditions(ARG32(0));
	g_esp += 4u;
}

void AIConditionCopy_entry(void)
{
	AIConditionCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionCopyTail_entry(void)
{
	g_eax = AIConditionCopyTail(g_eax, g_ecx, ARG32(0));
	g_esp += 4u;
}

void AIRuleAddCondition_entry(void)
{
	AIRuleAddCondition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIRuleGetCondition_entry(void)
{
	g_eax = AIRuleGetCondition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionsFindFree_entry(void)
{
	g_eax = AIConditionsFindFree();
	g_esp += 4u;
}

void TeamCountWithinRadius_entry(void)
{
	g_eax = TeamCountWithinRadius(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIConditionNoTeammateNearby_entry(void)
{
	g_eax = AIConditionNoTeammateNearby(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionOutnumbered_entry(void)
{
	g_eax = AIConditionOutnumbered(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionPathLeadsToTarget_entry(void)
{
	g_eax = AIConditionPathLeadsToTarget(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionAssignedTargetWithin_entry(void)
{
	g_eax = AIConditionAssignedTargetWithin(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIConditionAssignedTargetInBattleRange_entry(void)
{
	g_eax = AIConditionAssignedTargetInBattleRange(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIConditionNearDestination_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionNearDestination(g_ebx, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionTargetInAttentionRadius_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionTargetInAttentionRadius(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionTargetInActivityRange_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionTargetInActivityRange(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionClear_entry(void)
{
	AIConditionClear(ARG32(0));
	g_esp += 4u;
}

void AIConditionsAdd_entry(void)
{
	g_eax = AIConditionsAdd(ARG32(0));
	g_esp += 4u;
}

void AIStartFollowPath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIStartFollowPath(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovementPatternFiguresCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	MovementPatternFiguresCreate(&ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void MovementPatternFigureAdvancePoint_entry(void)
{
	g_eax = MovementPatternFigureAdvancePoint(ARG32(0));
	g_esp += 4u;
}

void MovementPatternFigureNodesDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigureNodesDestroy();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityAISetSlot_entry(void)
{
	g_eax = EntityAISetSlot(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void EntityAISetSlotTail_entry(void)
{
	g_eax = EntityAISetSlotTail(g_ecx, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIAssignPathActionGetDirection_entry(void)
{
	AIAssignPathActionGetDirection(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIPathActionSetTargetSignFromFlags_entry(void)
{
	AIPathActionSetTargetSignFromFlags(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIFollowAtRandomOffset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFollowAtRandomOffset(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFollowTargetAtOffset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFollowTargetAtOffset(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFollowTargetAtRandomOffset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFollowTargetAtRandomOffset(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFollowAssignedTargetAtOffset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFollowAssignedTargetAtOffset(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFollowAssignedTargetAtRandomOffset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIFollowAssignedTargetAtRandomOffset(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovementPatternFigureGetWorldPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigureGetWorldPoint(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovementPatternFigureAssignLeastUsedSlot_entry(void)
{
	g_eax = MovementPatternFigureAssignLeastUsedSlot(ARG32(0));
	g_esp += 4u;
}

void MovementPatternFigure1AssignLeastUsedSlot_entry(void)
{
	g_eax = MovementPatternFigure1AssignLeastUsedSlot(ARG32(0));
	g_esp += 4u;
}

void MovementPatternFigure2AssignLeastUsedSlot_entry(void)
{
	MovementPatternFigure2AssignLeastUsedSlot(ARG32(0));
	g_esp += 4u;
}

void MovementPatternFigureWorldPointApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigureWorldPointApply(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovementPatternFigure1WorldPointApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigure1WorldPointApply(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MovementPatternFigure2WorldPointApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigure2WorldPointApply(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectTargetMovementPatternFigureApply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectTargetMovementPatternFigureApply(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectTargetMovementPatternFigure1Apply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectTargetMovementPatternFigure1Apply(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectTargetMovementPatternFigure2Apply_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectTargetMovementPatternFigure2Apply(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectApplyMovementPatternFigure1WorldPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectApplyMovementPatternFigure1WorldPoint(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectApplyMovementPatternFigure2WorldPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectApplyMovementPatternFigure2WorldPoint(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectApplyMovementPatternFigureWorldPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectApplyMovementPatternFigureWorldPoint(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIMoveTowardTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIMoveTowardTarget(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIApproachTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIApproachTarget(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIMoveTowardTargetIfBeyond_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIMoveTowardTargetIfBeyond(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIStartLanding_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIStartLanding(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIStartTakeOff_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIStartTakeOff(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionStartMovingToTarget_entry(void)
{
	g_eax = AIActionStartMovingToTarget(ARG32(0));
	g_esp += 4u;
}

void AIActionMoveWithinRange_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionMoveWithinRange(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionMoveTowardsTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionMoveTowardsTarget(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionFindOverrideTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionFindOverrideTarget(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionDropTarget_entry(void)
{
	g_eax = AIActionDropTarget(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIActionFireOnTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionFireOnTarget(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionLookAround_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionLookAround(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionFollowPath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionFollowPath(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionReturnToOrigin_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionReturnToOrigin(g_eax, g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionGoState11_entry(void)
{
	g_eax = AIActionGoState11(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionStop_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionStop(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionAlertCallStrike_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionAlertCallStrike(g_eax, g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionCallStrike_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionCallStrike(g_eax, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AITakeLinkedTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AITakeLinkedTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AITakeAssignedTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AITakeAssignedTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionStrafeAttack_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionStrafeAttack(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionApproachTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionApproachTarget(g_eax, g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionGoPreviousState_entry(void)
{
	g_eax = AIActionGoPreviousState(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIStateAddRule_entry(void)
{
	AIStateAddRule(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIStateGetRule_entry(void)
{
	g_eax = AIStateGetRule(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIRuleFindByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIRuleFindByName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRulesClear_entry(void)
{
	g_eax = AIRulesClear();
	g_esp += 4u;
}

void AIActionTurnTowardsSound_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionTurnTowardsSound(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionFindNearestTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionFindNearestTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionFleeReversePath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionFleeReversePath(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionMaintainDist_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionMaintainDist(g_eax, g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionGoIdle_entry(void)
{
	g_eax = AIActionGoIdle(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoAlert_entry(void)
{
	g_eax = AIActionGoAlert(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoAttack_entry(void)
{
	g_eax = AIActionGoAttack(g_eax, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIActionGoPursue_entry(void)
{
	g_eax = AIActionGoPursue(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoSearch_entry(void)
{
	g_eax = AIActionGoSearch(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoReturn_entry(void)
{
	g_eax = AIActionGoReturn(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoState4_entry(void)
{
	g_eax = AIActionGoState4(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoState5_entry(void)
{
	g_eax = AIActionGoState5(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoState10_entry(void)
{
	g_eax = AIActionGoState10(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionGoState12_entry(void)
{
	g_eax = AIActionGoState12(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionStartMovementPatternNextNode_entry(void)
{
	g_eax = AIActionStartMovementPatternNextNode(g_eax, ARG32(0));
	g_esp += 4u;
}

void AIActionSetTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionSetTransform(g_eax, ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionMovementPatternByMode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionMovementPatternByMode(g_eax, ARG32(0), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionFollowMovementPattern_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionFollowMovementPattern(g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void gcAIData_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = gcAIData_Load(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIShutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FormationTemplateCopy_entry(void)
{
	FormationTemplateCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FormationTemplateGet_entry(void)
{
	FormationTemplateGet(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIGroupMemberAlignWithLeader_entry(void)
{
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	AIGroupMemberAlignWithLeader(ARG32(0), ARG32(1), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void AIGroupMemberKeepSpacing_entry(void)
{
	g_ebp = AIGroupMemberKeepSpacing(g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void AIGroupMemberSteerToCentre_entry(void)
{
	g_ebp = AIGroupMemberSteerToCentre(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIGroupPlaceInFormation_entry(void)
{
	g_eax = AIGroupPlaceInFormation(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void AIGroupPlaceWedge_entry(void)
{
	g_eax = AIGroupPlaceWedge(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIGroupPlaceColumn_entry(void)
{
	g_eax = AIGroupPlaceColumn(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIGroupPlaceBlock_entry(void)
{
	g_eax = AIGroupPlaceBlock(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIGroupPlaceInvertedWedge_entry(void)
{
	g_eax = AIGroupPlaceInvertedWedge(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AIGroupSpreadMembers_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ebx = AIGroupSpreadMembers(g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AITargetTriggerReplaceTargetHandles_entry(void)
{
	AITargetTriggerReplaceTargetHandles(g_ecx, g_edx);
	g_esp += 4u;
}

void AITargetTriggerReset_entry(void)
{
	AITargetTriggerReset(g_eax, g_esi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AITargetTriggerContainsEntity_entry(void)
{
	g_eax = AITargetTriggerContainsEntity(g_ecx, g_edx);
	g_esp += 4u;
}

void AITargetTriggerResolveTargetHandles_entry(void)
{
	AITargetTriggerResolveTargetHandles(g_esi);
	g_esp += 4u;
}

void AITargetTriggerEvaluate_entry(void)
{
	AITargetTriggerEvaluate(g_eax, g_ecx);
	g_esp += 4u;
}
