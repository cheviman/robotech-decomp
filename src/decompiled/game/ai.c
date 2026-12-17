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
uint32_t ObjectPairIsVisibleByHandle(uint32_t handle_a, uint32_t object_a, uint32_t handle_b)
{
	uint32_t eax = 0, handle_b_2 = 0, ignored = 0, ignored_2 = 0, object_a_2 = 0;

	object_a_2 = object_a;
	if (object_a_2 == 0u || handle_a == 0u)
		return 0u;
	handle_b_2 = handle_b;
	if (handle_b_2 == 0u)
		return 1u;
	if (handle_b_2 != GameObjectLastHandle)
		GameObjectFromHandle(handle_b_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return 0u;
	if (handle_b_2 != GameObjectLastHandle)
		GameObjectFromHandle(handle_b_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	return ObjectPairIsVisible(object_a_2, handle_b_2, eax, 0u);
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
	uint32_t eax = 0;

	eax = EntityAIPoolReset(EntityAIs_VA);
	DoNothing();
	return eax;
}

/* Returns the EntityAI of number N in EntityAIs (EntityAIPoolGet on the pool). */
uint32_t EntityAIFromIndex(uint32_t index)
{
	uint32_t ai_number = 0, entity_ai = 0, ignored = 0;

	ai_number = index;
	EntityAIPoolGet(EntityAIs_VA, ai_number, &entity_ai, &ignored);
	return entity_ai;
}

/* Whether the AI's entity sees the object of the handle within its attention_radius
   (ObjectPairIsVisible). */
uint32_t AICanSeeObject(uint32_t ai, uint32_t target_handle)
{
	uint32_t eax = 0, edi = 0, ignored = 0, ignored_2 = 0, object = 0, target_handle_2 = 0;
	uint32_t ai_2 = 0;

	ai_2 = ai;
	target_handle_2 = target_handle;
	if (target_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle_2, &object, &ignored, &ignored_2);
		edi = object;
	}
	else
		edi = GameObjectLastObject;
	eax = MEM32(ai_2 + 0x44u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	return ObjectPairIsVisible(eax, target_handle_2, edi, 0u);
}

/* Each frame: sets TimedEventsTime, rebuilds the target list when asked, frees the AIs whose entity is
   gone and counts those on side -1 (AIEnemyTeamCount). */
uint32_t EntityAIPoolUpdate(void)
{
	uint32_t eax = 0, ebp = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	uint32_t t1 = 0;

	i = 0u;
	TimedEventsTime = vcGameTime;
	t1 = TargetListRebuildRequested;
	AIsUpdatedThisTick = 0u;
	AIEnemyTeamCount = 0u;
	if (t1 != 0u)
	{
		TargetListBuild(&ignored, &ignored_2);
		TargetListRebuildRequested = i;
	}
	ebp = 0xFFFFFFFFu;
	do
	{
		EntityAIPoolGet(EntityAIs_VA, i, &entity_ai, &ignored_3);
		entity_ai_2 = entity_ai;
		eax = EntityAI_pool_index(entity_ai_2);
		if (eax != ebp)
		{
			owner = EntityAI_owner(entity_ai_2);
			if (owner != GameObjectLastHandle)
			{
				GameObjectFromHandle(owner, &entity, &ignored_3, &ignored_2);
				entity_2 = entity;
			}
			else
				entity_2 = GameObjectLastObject;
			ObjectHandleIsAlive(EntityAI_owner(entity_ai_2), &eax, &ignored_3, &ignored_2);
			if (eax == 0u || entity_2 == 0u)
			{
				eax = EntityAIPoolReleaseByIndex(EntityAIs_VA, i);
				i--;
			}
			else if ((uint32_t)Entity_side(entity_2) == ebp)
				AIEnemyTeamCount = AIEnemyTeamCount + 1u;
		}
		i++;
	} while ((int32_t)i < 0x26);
	return eax;
}

/* Calls an AI's reset_behaviour with its entity. */
void AICallResetBehaviour(uint32_t ai)
{
	uint32_t entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = ai;
	if (entity_ai == 0u || EntityAI_reset_behaviour(entity_ai) == 0u)
		return;
	owner = EntityAI_owner(entity_ai);
	if (owner == GameObjectLastHandle)
	{
		x86_icall(EntityAI_reset_behaviour(entity_ai), 0x0001EAA5u, 0x0001EAABu, 2, entity_ai, GameObjectLastObject);
		return;
	}
	GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	x86_icall(EntityAI_reset_behaviour(entity_ai), 0x0001EABBu, 0x0001EAC1u, 2, entity_ai, entity);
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
	uint32_t entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			eax = EntityAI_on_event(entity_ai);
			if (eax != 0u)
				eax = x86_icall(eax, 0x0001EB22u, 0x0001EB24u, 3, entity_ai, entity_2, event);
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
	uint32_t ai_condition = 0, ai_condition_2 = 0, ai_rule_2 = 0, eax = 0, entity_2 = 0;
	uint32_t ai_2 = 0;

	ai_2 = ai;
	if (ai == 0u)
		return 0u;
	ai_rule_2 = ai_rule;
	if (ai_rule_2 == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
	ebx = 0u;
	if (AIRule_condition_count(ai_rule_2) <= 0)
		return 1u;
	eax = 0u;
	do
	{
		ai_condition = AIRuleGetCondition(ai_rule_2, eax);
		ai_condition_2 = ai_condition;
		if (ai_condition_2 != 0u)
		{
			eax = x86_icall(AICondition_function(ai_condition_2), 0x0001EB71u, 0x0001EB74u, 3, ai_2, entity_2, AICondition_parameter_BITS(ai_condition_2));
			if (eax != AICondition_expected(ai_condition_2))
				return 0u;
		}
		ebx++;
		eax = (int16_t)ebx;
	} while ((int32_t)eax < AIRule_condition_count(ai_rule_2));
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4[4];
	uint32_t state_number;
	uint32_t rule_index;
	uint8_t gap_1C[12];
	uint32_t at_28;
} AIScheduleRule_Locals;

/* Queues the AI's rule rule_index of state state_number as an event of kind 6, due delay_ms from now and
   100, 50 or 10 ms more by detail (0, 1, 2). */
uint32_t AIScheduleRule(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t state_number, uint32_t rule_index, uint32_t delay_ms)
{
	AIScheduleRule_Locals *local = NULL;
	uint32_t detail = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, entity_ai = 0, event_data = 0, frame = 0, owner = 0, rule_index_2 = 0, state_number_2 = 0;
	uint32_t stack_1FFFF0 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (AIScheduleRule_Locals *)XBOX_PTR(frame);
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
		EventDataClear(frame);
		ecx = MEM32(entity_2 + 8u);
		edx = MEM32(entity_2 + 0xCu);
		local->at_4[2] = MEM32(entity_2 + 0x10u);
		detail = EntityAI_detail(entity_ai);
		local->at_4[0] = ecx;
		state_number_2 = state_number;
		local->at_4[1] = edx;
		rule_index_2 = rule_index;
		local->at_4[3] = 4u;
		local->state_number = state_number_2;
		local->at_0 = 6u;
		local->rule_index = rule_index_2;
		if (detail <= 4u)
		{
			switch (detail)
			{
			case 0:
				eax_2 = delay_ms + 0x64u;
				break;
			case 1:
				eax_2 = delay_ms + 0x32u;
				break;
			case 2:
				eax_2 = delay_ms + 0xAu;
				break;
			case 3:
			case 4:
				edi = stack_1FFFF0 + TimedEventsTime;
				event_data = EventDataCreate(6u, frame + 4u, 4u, state_number_2, rule_index_2, frame + 0x1Cu, local->at_28, EntityAI_pool_index(entity_ai));
				owner = EntityAI_owner(entity_ai);
				eax = TimedEventQueue(entity_ai, edi, event_data, owner, owner, edi, EntityAI_pool_index(entity_ai));
				g_esp = g_esp + 0x34u;
				return eax;
			}
			stack_1FFFF0 = eax_2;
		}
		edi = stack_1FFFF0 + TimedEventsTime;
		event_data = EventDataCreate(6u, frame + 4u, 4u, state_number_2, rule_index_2, frame + 0x1Cu, local->at_28, EntityAI_pool_index(entity_ai));
		owner = EntityAI_owner(entity_ai);
		eax = TimedEventQueue(entity_ai, edi, event_data, owner, owner, edi, EntityAI_pool_index(entity_ai));
		g_esp = g_esp + 0x34u;
		return eax;
	}
	g_esp = g_esp + 0x34u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	float at_4[3];
	uint32_t at_10;
	uint32_t state;
	uint32_t at_18;
	uint8_t gap_1C[12];
	uint32_t at_28;
} AIScheduleStateStart_Locals;

/* Unless the AI's flags 0x100 stops it, replaces its queued event of kind 8, the check of its target,
   with one due delay_ms from now and 100, 50 or 10 ms more by detail. */
uint32_t AIScheduleStateStart(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t delay_ms)
{
	AIScheduleStateStart_Locals *local = NULL;
	uint32_t eax_2 = 0, edi = 0, entity_2 = 0, entity_ai = 0, event_data = 0, frame = 0, owner = 0, state = 0;
	uint32_t stack_1FFFF8 = 0;
	float position = 0, position_3 = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (AIScheduleStateStart_Locals *)XBOX_PTR(frame);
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
			EventDataClear(frame);
			position = Entity_position(entity_2)[1];
			position_3 = Entity_position(entity_2)[2];
			local->at_4[0] = Entity_position(entity_2)[0];
			local->at_4[1] = position;
			local->at_4[2] = position_3;
			local->at_10 = 4u;
			state = AIGetState(entity_ai);
			local->state = state;
			eax_2 = EntityAI_detail(entity_ai);
			local->at_0 = 8u;
			if (eax_2 <= 4u)
			{
				switch (eax_2)
				{
				case 0:
					eax_2 = delay_ms + 0x64u;
					stack_1FFFF8 = eax_2;
					break;
				case 1:
					eax_2 = delay_ms + 0x32u;
					stack_1FFFF8 = eax_2;
					break;
				case 2:
					eax_2 = delay_ms + 0xAu;
					stack_1FFFF8 = eax_2;
					break;
				case 3:
				case 4:
					break;
				}
			}
			edi = vcGameTime + stack_1FFFF8;
			TimedEventRemoveMatching(eax_2, EntityAI_owner(entity_ai), EntityAI_pool_index(entity_ai), 1u, 8u);
			event_data = EventDataCreate(local->at_0, frame + 4u, local->at_10, local->state, local->at_18, frame + 0x1Cu, local->at_28, EntityAI_pool_index(entity_ai));
			owner = EntityAI_owner(entity_ai);
			eax = TimedEventQueue(entity_ai, edi, event_data, owner, owner, edi, EntityAI_pool_index(entity_ai));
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

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[12];
	float at_18;
	uint32_t at_1C[11];
} SceneRaycastIsClear_Locals;

/* Whether nothing of the level stands between two points: a ray from the first to the second hits
   nothing. */
uint32_t SceneRaycastIsClear(uint32_t start, uint32_t end)
{
	SceneRaycastIsClear_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, end_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, start_2 = 0, start_3 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (SceneRaycastIsClear_Locals *)XBOX_PTR(frame);
	local->at_1C[0] = 0u;
	local->at_1C[1] = 0u;
	local->at_1C[2] = 0u;
	local->at_1C[3] = 0u;
	local->at_1C[4] = 0u;
	local->at_1C[5] = 0u;
	local->at_1C[6] = 0u;
	local->at_1C[7] = 0u;
	local->at_1C[8] = 0u;
	local->at_1C[9] = 0u;
	local->at_1C[10] = 0u;
	end_2 = end;
	start_2 = start;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(end_2 + 4u) - FLOAT_AT(start_2 + 4u));
	t1 = x87_round(FLOAT_AT(end_2 + 8u) - FLOAT_AT(start_2 + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(end_2) - FLOAT_AT(start_2));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	start_3 = start;
	ecx = MEM32(start_3);
	edx = MEM32(start_3 + 4u);
	eax = MEM32(start_3 + 8u);
	local->at_0[0] = ecx;
	local->at_0[1] = edx;
	local->at_0[2] = eax;
	ebx = frame + 0xCu;
	local->at_18 = (float)x87_round(sqrt(x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	local->at_1C[0] = 0u;
	local->at_1C[2] = 0x1CBE4u;
	SceneHitTreeRaycast(frame, 1u, frame + 0x1Cu, &eax, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = eax - eax - carry + 1u;
	g_esp = g_esp + 0x48u;
	return eax;
}

/* Sets up an AI as the level starts: a behaviour record, a group, the functions for its kind, the
   behaviour reset into Idle, a weapon choice, its transform and start_mode sent to the owner, skill and
   aim_scatter, the entity's position as origin, its assigned_target turned into an entity, and
   player_radius. */
void AIInitialize(uint32_t ai, uint32_t owner)
{
	uint32_t assigned_target = 0, change_state = 0, choose_weapon = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_ai = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner_3 = 0, player_radius = 0, skill = 0, state_flags = 0, state_flags_2 = 0;
	uint32_t entity_ai_3 = 0;
	uint32_t t1 = 0;

	entity_ai = ai;
	ebx = 0u;
	if (entity_ai != 0u)
	{
		entity = owner;
		if (entity == ebx)
			return;
		t1 = EntityAI_behaviour_instance(entity_ai);
		EntityAI_push(entity_ai)[0] = 0.0f;
		EntityAI_push(entity_ai)[1] = 0.0f;
		EntityAI_push(entity_ai)[2] = 0.0f;
		if (t1 == 0xFFFFFFFFu)
			AIBehaviourInstanceAllocate(entity_ai);
		if (EntityAI_group(entity_ai) == ebx)
			AIGroupCreate(entity_ai);
		entity_ai_3 = entity_ai;
		if ((uint32_t)EntityAI_kind(entity_ai) == 2u)
			AIObjectInstallHandlers(entity_ai_3);
		else
			AIInstallFunctions(entity_ai_3);
		AICallResetBehaviour(entity_ai);
		choose_weapon = EntityAI_choose_weapon(entity_ai);
		if (choose_weapon != ebx)
			x86_icall(choose_weapon, 0x0001F2AFu, 0x0001F2B1u, 2, entity_ai, entity);
		EntityRequestMode(EntityAI_owner(entity_ai), EntityAI_transform(entity_ai));
		GameObjectSendSetMode(EntityAI_owner(entity_ai), EntityAI_start_mode(entity_ai));
		skill = TypeIndexGet(entity_ai);
		EntityAI_skill(entity_ai) = skill;
		AISetAimScatterFromSkill(entity_ai);
		owner_3 = EntityAI_owner(entity_ai);
		EntityAI_detail(entity_ai) = ebx;
		GameObjectSendMessage(0x3EEu, owner_3, owner_3, ebx, ebx, 0u, &ignored, &ignored_2, &ignored_3);
		AIRequestState(ignored, entity_ai, 1u);
		if ((EntityAI_state_flags(entity_ai) & 0x200000u) != 0u)
		{
			change_state = EntityAI_change_state(entity_ai);
			if (change_state != ebx)
				x86_icall(change_state, 0x0001F318u, 0x0001F31Au, 2, entity_ai, entity);
		}
		EntityAI_origin(entity_ai)[0] = Entity_position(entity)[0];
		EntityAI_origin(entity_ai)[1] = Entity_position(entity)[1];
		EntityAI_origin(entity_ai)[2] = Entity_position(entity)[2];
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target != ebx)
		{
			ecx = ((int32_t)assigned_target >> 18) & 0x1Fu;
			if (ecx != 1u)
			{
				if (ecx == 5u)
				{
					if (assigned_target != GameObjectLastHandle)
						GameObjectFromHandle(assigned_target, &eax, &ignored_2, &ignored_3);
					else
						eax = GameObjectLastObject;
					if (eax == ebx)
						EntityAI_assigned_target(entity_ai) = ebx;
					else
						EntityAI_assigned_target(entity_ai) = MEM32(eax + 0x40u);
				}
			}
			else
			{
				if (assigned_target != GameObjectLastHandle)
					GameObjectFromHandle(assigned_target, &eax, &ignored_2, &ignored_3);
				else
					eax = GameObjectLastObject;
				if (eax == ebx)
					EntityAI_assigned_target(entity_ai) = ebx;
				else
					EntityAI_assigned_target(entity_ai) = MEM32(eax + 0x44u);
			}
			if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 4u) != 0u)
				AITakeAssignedTarget(entity_ai, entity);
		}
		flags = EntityAI_flags(entity_ai);
		if ((flags & 8u) != 0u)
			EntityAI_flags(entity_ai) = flags | 0x10u;
		AIEnableLockOn(entity_ai);
		owner_3 = EntityAI_owner(entity_ai);
		GameObjectSendMessage(0x3EFu, owner_3, owner_3, ebx, ebx, 0u, &ignored, &ignored_2, &ignored_3);
		player_radius = EntityAI_attention_radius(entity_ai);
		state_flags = EntityAI_state_flags(entity_ai) & ~0x100000u;
		EntityAI_state_flags(entity_ai) = state_flags;
		state_flags_2 = state_flags;
		if ((int32_t)player_radius < 0x3E8)
			player_radius = 0x3E8u;
		EntityAI_player_radius(entity_ai) = player_radius;
		if (EntityAI_path(entity_ai) == ebx)
			EntityAI_state_flags(entity_ai) = state_flags_2 & ~0x21F00u;
	}
}

/* Runs rule number rule_index of the state the AI is in, when the AI is on, run (detail not 0) and on a
   live channel: calls the rule's action with its parameter if its conditions hold, and queues the rule
   again after its period, 5 at least, times 33 ms (AIScheduleRule). */
uint32_t AIRunRule(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t rule_index)
{
	uint32_t action_function = 0, ai_behaviour = 0, ai_rule = 0, conditions_hold = 0, delay_ms = 0, entity_2 = 0, entity_ai = 0, period = 0;
	uint32_t rule_index_3 = 0;

	rule_index_3 = rule_index;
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
					eax = AIGetBehaviourInstance(entity_ai);
					ai_behaviour = eax;
					if (ai_behaviour != 0u)
					{
						eax = AIStateGetRule(AIBehaviour_current(ai_behaviour), rule_index);
						ai_rule = eax;
						if (ai_rule == 0u)
							return eax;
						conditions_hold = AIRuleConditionsHold(entity_ai, entity_2, ai_rule);
						if (conditions_hold != 0u)
						{
							action_function = AIRule_action_function(ai_rule);
							if (action_function != 0u)
								x86_icall(action_function, 0x0001F487u, 0x0001F489u, 3, entity_ai, entity_2, AIRule_parameter_BITS(ai_rule));
						}
						period = AIRule_period(ai_rule);
						if ((int32_t)period <= 5)
							period = 5u;
						delay_ms = period * 0x21u;
						eax = AIBehaviour_state(ai_behaviour);
						eax = AIScheduleRule(eax, entity_ai, entity_2, eax, rule_index_3, delay_ms);
					}
				}
			}
		}
	}
	return eax;
}

/* Unused: LevelAIInitialize without its building of the path graph, the fire steps and the figures. */
uint32_t AIsInitialize(void)
{
	uint32_t eax = 0, entity = 0, entity_ai = 0, entity_ai_3 = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	double f0 = 0, t1 = 0;

	TargetListBuild(&ignored, &ignored_2);
	entity_ai = EntityAIPoolFindFirstActive(EntityAIs_VA);
	entity_ai_3 = entity_ai;
	if (entity_ai_3 != 0u)
	{
		do
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored_3, &ignored_2);
			else
				entity = GameObjectLastObject;
			AIInitialize(entity_ai_3, entity);
			entity_ai = EntityAIPoolFindNextActive(EntityAIs_VA);
			entity_ai_3 = entity_ai;
		} while (entity_ai_3 != 0u);
	}
	eax = EntityAICount;
	i = 0u;
	if ((int32_t)eax > 0)
	{
		do
		{
			EntityAIPoolGet(EntityAIs_VA, i, &entity_ai, &ignored_3);
			entity_ai_3 = entity_ai;
			if (entity_ai_3 != 0u)
			{
				owner = EntityAI_owner(entity_ai_3);
				if (owner != GameObjectLastHandle)
					GameObjectFromHandle(owner, &entity, &ignored_3, &ignored_2);
				else
					entity = GameObjectLastObject;
				EntitySetLockOnEnabled(entity, 1u);
			}
			eax = EntityAICount;
			i++;
		} while ((int32_t)i < (int32_t)eax);
	}
	i = 0u;
	if ((int32_t)eax <= 0)
	{
		f0 = 4e+03;
		t1 = (double)LevelFarPlane;
		AIGroupDestroyCallback = AIGroupDestroy_VA;
		TargetListRebuildRequested = 1u;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (!(f0 < t1))
		{
			AIFarDistance = LevelFarPlane;
			return eax;
		}
		AIFarDistance = 4e+03;
		return eax;
	}
	do
	{
		EntityAIPoolGet(EntityAIs_VA, i, &entity_ai, &ignored_3);
		entity_ai_3 = entity_ai;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored_3, &ignored_2);
			else
				entity = GameObjectLastObject;
			AIScheduleStateStart(entity, entity_ai_3, entity, 0u);
		}
		eax = EntityAICount;
		i++;
	} while ((int32_t)i < (int32_t)eax);
	f0 = 4e+03;
	t1 = (double)LevelFarPlane;
	AIGroupDestroyCallback = AIGroupDestroy_VA;
	TargetListRebuildRequested = 1u;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		AIFarDistance = LevelFarPlane;
		return eax;
	}
	AIFarDistance = 4e+03;
	return eax;
}

/* Walks the rules of the state the AI arg0 of entity arg1 is in and runs the ones whose action is of
   class arg4 (AIActionClasses): an unscheduled rule, when arg2 is set, at once (its conditions, then its
   action); a scheduled one, when arg3 is set, through AIRunRule, which queues it again. */
uint32_t AIRunRulesOfClass(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled, uint32_t action_class)
{
	uint32_t action_function = 0, ai_rule = 0, ai_rule_2 = 0, conditions_hold = 0, eax_2 = 0, entity_2 = 0, entity_ai = 0, i = 0;
	uint32_t action_class_2 = 0, run_scheduled_2 = 0, run_unscheduled_2 = 0, saved_eax = 0;

	run_unscheduled_2 = run_unscheduled;
	run_scheduled_2 = run_scheduled;
	action_class_2 = action_class;
	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u)
		return eax;
	eax = AIGetBehaviourInstance(entity_ai);
	if (eax == 0u)
		return eax;
	eax = AIBehaviour_current(eax);
	saved_eax = eax;
	if (eax == 0u)
		return eax;
	i = 0u;
	if (AIState_rule_count(eax) <= 0)
		return eax;
	for (;;)
	{
		ai_rule = AIStateGetRule(eax, i);
		ai_rule_2 = ai_rule;
		if (ai_rule_2 == 0u)
		{
			eax = MEM32(saved_eax + 0x80u);
			i++;
			if ((int32_t)eax <= (int32_t)i)
				break;
			eax = saved_eax;
			continue;
		}
		eax_2 = AIRule_unscheduled(ai_rule_2);
		if (eax_2 == 0u)
		{
			if (run_scheduled_2 == 0u)
			{
				eax = MEM32(saved_eax + 0x80u);
				i++;
				if ((int32_t)eax <= (int32_t)i)
					break;
				eax = saved_eax;
				continue;
			}
		}
		else
		{
			if (run_unscheduled_2 == 0u)
			{
				eax = MEM32(saved_eax + 0x80u);
				i++;
				if ((int32_t)eax <= (int32_t)i)
					break;
				eax = saved_eax;
				continue;
			}
			if (eax_2 == 0u)
			{
				if (run_scheduled_2 == 0u)
				{
					eax = MEM32(saved_eax + 0x80u);
					i++;
					if ((int32_t)eax <= (int32_t)i)
						break;
					eax = saved_eax;
					continue;
				}
			}
		}
		if (AIActionClasses((uint32_t)AIRule_action(ai_rule_2)) == action_class_2)
		{
			if (eax_2 == 0u)
				AIRunRule(eax_2, entity_ai, entity_2, i);
			else
			{
				conditions_hold = AIRuleConditionsHold(entity_ai, entity_2, ai_rule_2);
				if (conditions_hold != 0u)
				{
					action_function = AIRule_action_function(ai_rule_2);
					if (action_function != 0u)
						x86_icall(action_function, 0x0001F6AFu, 0x0001F6B1u, 3, entity_ai, entity_2, AIRule_parameter_BITS(ai_rule_2));
				}
			}
		}
		eax = MEM32(saved_eax + 0x80u);
		i++;
		if ((int32_t)eax <= (int32_t)i)
			break;
		eax = saved_eax;
	}
	return eax;
}

/* Runs the rules of the AI's state by their actions' class (AIRunRulesOfClass): class 4, the ones that
   change the state, first; then, unless one asked for a state (the instance's next_state), classes 1, 2
   and 3. run_unscheduled and run_scheduled choose the unscheduled and the scheduled rules. */
uint32_t AIRunStateRules(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled)
{
	uint32_t entity_2 = 0, entity_ai = 0, run_scheduled_2 = 0, run_unscheduled_2 = 0;
	uint32_t saved_eax = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = AIGetBehaviourInstance(entity_ai);
		saved_eax = eax;
		if (eax != 0u)
		{
			entity_2 = entity;
			if (entity_2 != 0u)
			{
				run_scheduled_2 = run_scheduled;
				run_unscheduled_2 = run_unscheduled;
				AIRunRulesOfClass(eax, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 4u);
				eax = saved_eax;
				if ((uint32_t)AIBehaviour_next_state(eax) == 0u)
				{
					eax = AIRunRulesOfClass(eax, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 1u);
					eax = AIRunRulesOfClass(eax, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 2u);
					eax = AIRunRulesOfClass(eax, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 3u);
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
	uint32_t entity_ai = 0, owner_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		owner_2 = owner;
		if (owner_2 != 0u)
		{
			eax = EntityAI_pool_index(entity_ai);
			eax = TimedEventRemoveMatching(eax, EntityAI_owner(entity_ai), eax, 1u, 6u);
			eax = AIRunStateRules(eax, entity_ai, owner_2, 0u, 1u);
			eax = AIScheduleStateStart(eax, entity_ai, owner_2, 0u);
		}
	}
	return eax;
}

/* Runs the rules of the AI's state that are run at once rather than queued. */
void AIRunUnscheduledRules(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
			AIRunStateRules(entity_2, entity_ai, entity_2, 1u, 0u);
	}
}

/* The end of a change of state: stops the AI where it is when it comes from a state (AIActionStop),
   takes the state asked for (AIBehaviourEnterNextState) and starts its rules (AIStartStateRules). */
uint32_t AIEnterNextState(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint32_t ai_behaviour = 0, ai_behaviour_3 = 0, entity = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u && (uint32_t)EntityAI_behaviour_instance(entity_ai) != 0xFFFFFFFFu)
	{
		entity = owner;
		if (entity != 0u)
		{
			ai_behaviour = AIGetBehaviourInstance(entity_ai);
			ai_behaviour_3 = ai_behaviour;
			if ((uint32_t)AIBehaviour_previous_state(ai_behaviour_3) != 0u)
				AIActionStop(ai_behaviour, entity_ai);
			eax = AIBehaviourEnterNextState(ai_behaviour_3);
			eax = AIStartStateRules(eax, entity_ai, entity);
		}
	}
	return eax;
}

/* Keeps the AI's distances: to the nearer player (player_distance), to its target (target_distance,
   dropping one with no position), to destination and to origin; sets detail from them and starts the
   state's rules when detail was 0. */
uint32_t AIUpdateDistances(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint8_t flags_2 = 0;
	uint32_t alive = 0, assigned_target = 0, assigned_target_position = 0, can_see = 0, destination = 0, detail = 0, edi = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, flags = 0, frame = 0, has_position = 0, ignored = 0, ignored_3 = 0, origin = 0, player = 0, player_2 = 0, player_3 = 0, player_handle = 0, position = 0, position_2 = 0;
	uint32_t detail_2 = 0, owner_2 = 0;
	double assigned_target_distance = 0, distance = 0, f0 = 0, f1 = 0, f2 = 0, player_distance = 0, target_distance = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	owner_2 = owner;
	entity_ai = ai;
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
			assigned_target_position = entity_ai + 0x74u;
			ObjectHandleGetPosition(assigned_target, assigned_target_position);
			assigned_target_distance = VectorDistance(assigned_target_position, owner_2 + 8u);
			EntityAI_assigned_target_distance(entity_ai) = (float)assigned_target_distance;
			ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &assigned_target, &ignored, &ignored_3);
			if (assigned_target == 0u)
			{
				EntityAI_assigned_target(entity_ai) = assigned_target;
				if (EntityAI_target_type(entity_ai) < 0)
					EntityAI_target_flags(entity_ai) &= ~8u;
			}
		}
		ObjectHandleIsAlive(Players(0), &alive, &ignored, &ignored_3);
		if (alive != 0u)
		{
			player_handle = Players(0);
			if (player_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(player_handle, &player_3, &ignored, &ignored_3);
				player = player_3;
			}
			else
				player = GameObjectLastObject;
			entity_handle = Player_entity_handle(player);
			if (entity_handle != GameObjectLastHandle)
				GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_3);
			else
				entity_2 = GameObjectLastObject;
			player_distance = VectorDistance(owner_2 + 8u, entity_2 + 8u);
			EntityAI_player_distance(entity_ai) = (float)player_distance;
		}
		ObjectHandleIsAlive(Players(1), &alive, &ignored, &ignored_3);
		if (alive != 0u)
		{
			player_handle = Players(1);
			if (player_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(player_handle, &player_3, &ignored, &ignored_3);
				player_2 = player_3;
			}
			else
				player_2 = GameObjectLastObject;
			entity_handle = Player_entity_handle(player_2);
			if (entity_handle != GameObjectLastHandle)
				GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_3);
			else
				entity_2 = GameObjectLastObject;
			edi = owner_2 + 8u;
			distance = VectorDistance(edi, entity_2 + 8u);
			if (!(distance > (double)EntityAI_player_distance(entity_ai)))
			{
				entity_handle = Player_entity_handle(player_2);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_3);
				else
					entity_2 = GameObjectLastObject;
				player_distance = VectorDistance(edi, entity_2 + 8u);
			}
			else
				player_distance = (double)EntityAI_player_distance(entity_ai);
			EntityAI_player_distance(entity_ai) = (float)player_distance;
		}
		if (player == 0u)
		{
			if (player_2 == 0u)
				flags = EntityAI_flags(entity_ai) & ~2u;
			else
			{
				can_see = AICanSeeObject(entity_ai, MEM32(player_2 + 0x44u));
				if (can_see == 0u)
					flags = EntityAI_flags(entity_ai) & ~2u;
				else
					flags = EntityAI_flags(entity_ai) | 2u;
			}
		}
		else
		{
			can_see = AICanSeeObject(entity_ai, MEM32(player + 0x44u));
			if (can_see != 0u)
				flags = EntityAI_flags(entity_ai) | 2u;
			else if (player_2 == 0u)
				flags = EntityAI_flags(entity_ai) & ~2u;
			else
			{
				can_see = AICanSeeObject(entity_ai, MEM32(player_2 + 0x44u));
				if (can_see == 0u)
					flags = EntityAI_flags(entity_ai) & ~2u;
				else
					flags = EntityAI_flags(entity_ai) | 2u;
			}
		}
		detail = EntityAI_detail(entity_ai);
		EntityAI_flags(entity_ai) = flags;
		detail_2 = detail;
		entity_handle = ObjectGetTargetHandle(owner_2);
		entity_handle_3 = entity_handle;
		has_position = ObjectHandleGetPosition(entity_handle_3, frame);
		entity = owner_2;
		if (has_position == 0u)
		{
			EntityAI_target_distance(entity_ai) = 0.0f;
			EntityAI_target(entity_ai) = 0u;
			EntityAI_state_flags(entity_ai) &= ~0x80000u;
		}
		else
		{
			target_distance = VectorDistance(entity + 8u, frame);
			EntityAI_target_distance(entity_ai) = (float)target_distance;
		}
		position_2 = entity + 8u;
		position = position_2;
		destination = entity_ai + 0x58u;
		f0 = x87_round(FLOAT_AT(position) - FLOAT_AT(destination));
		f1 = x87_round(FLOAT_AT(position + 4u) - FLOAT_AT(destination + 4u));
		f2 = x87_round(FLOAT_AT(position + 8u) - FLOAT_AT(destination + 8u));
		EntityAI_destination_distance(entity_ai) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		position = position_2;
		origin = entity_ai + 0xA8u;
		f0 = x87_round(FLOAT_AT(position) - FLOAT_AT(origin));
		f1 = x87_round(FLOAT_AT(position + 4u) - FLOAT_AT(origin + 4u));
		f2 = x87_round(FLOAT_AT(position + 8u) - FLOAT_AT(origin + 8u));
		EntityAI_origin_distance(entity_ai) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		if (entity_handle_3 != 0u)
		{
			if (!((double)(int32_t)EntityAI_attention_radius(entity_ai) >= (double)EntityAI_target_distance(entity_ai)) || !((double)(int32_t)EntityAI_player_radius(entity_ai) >= (double)EntityAI_player_distance(entity_ai)))
			{
				EntityAI_detail(entity_ai) = 2;
				AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
				eax = EntityAI_detail(entity_ai);
				if ((int32_t)eax > 0 && (int32_t)eax <= 4)
				{
					eax = detail_2;
					if (eax == 0u)
						eax = AIStartStateRules(eax, entity_ai, entity);
				}
				g_esp = g_esp + 0xCu;
				return eax;
			}
			EntityAI_detail(entity_ai) = 3;
			AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
			eax = EntityAI_detail(entity_ai);
			if ((int32_t)eax > 0 && (int32_t)eax <= 4)
			{
				eax = detail_2;
				if (eax == 0u)
					eax = AIStartStateRules(eax, entity_ai, entity);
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
			flags_2 = (uint8_t)EntityAI_flags(entity_ai);
			if ((flags_2 & 2u) != 0u || (double)EntityAI_player_distance(entity_ai) <= (double)AIFarDistance || (flags_2 & 0x20u) == 0u)
			{
				EntityAI_detail(entity_ai) = 1;
				AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
				eax = EntityAI_detail(entity_ai);
				if ((int32_t)eax > 0 && (int32_t)eax <= 4)
				{
					eax = detail_2;
					if (eax == 0u)
						eax = AIStartStateRules(eax, entity_ai, entity);
				}
				g_esp = g_esp + 0xCu;
				return eax;
			}
			EntityAI_detail(entity_ai) = 4;
		}
		eax = EntityAI_detail(entity_ai);
		if ((int32_t)eax > 0 && (int32_t)eax <= 4)
		{
			eax = detail_2;
			if (eax == 0u)
				eax = AIStartStateRules(eax, entity_ai, entity);
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Brings an AI's distances up to date and starts the rules of its state. */
uint32_t AIRefreshAndStartRules(uint32_t eax, uint32_t unit, uint32_t target)
{
	uint32_t entity = 0, entity_ai = 0;

	entity_ai = unit;
	if (entity_ai != 0u)
	{
		entity = target;
		if (entity != 0u)
		{
			eax = AIUpdateDistances(eax, entity_ai, entity);
			eax = AIStartStateRules(eax, entity_ai, entity);
		}
	}
	return eax;
}

/* The AI's update, from its entity's own. Switched off, on no live channel or at detail 0 it stops the
   entity (AIActionStop); otherwise it counts its timers, drops locks out of range, updates its
   distances, answers a state request and runs its group or, in none, its behaviour (AIThink), and stops
   controls left held with no move_steering. */
void AIUpdate(uint32_t entity_ai, uint32_t entity_record)
{
	uint32_t eax = 0, entity = 0, entity_ai_2 = 0, has_group = 0, held = 0, ignored = 0, ignored_2 = 0, second_timer = 0;

	entity_ai_2 = entity_ai;
	if (entity_ai_2 == 0u)
		return;
	entity = entity_record;
	if (entity == 0u)
		return;
	if ((MEM8(EntityAI_flags_VA(entity_ai_2)) & 1u) == 0u || (EntityAI_channels(entity_ai_2) & AIChannelMask) == 0u)
	{
		AIActionStop(eax, entity_ai_2);
		return;
	}
	ObjectHandleIsAlive(EntityAI_owner(entity_ai_2), &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return;
	second_timer = EntityAI_second_timer(entity_ai_2);
	EntityAI_timer(entity_ai_2)++;
	EntityAI_second_timer(entity_ai_2) = second_timer + 1u;
	EntityAI_move_flags(entity_ai_2) = 0u;
	EntityAI_turn_flags(entity_ai_2) = 0u;
	EntityDropTargetOutOfRange(entity + 0x1A0u);
	AIUpdateDistances(eax, entity_ai_2, entity);
	if ((uint32_t)EntityAI_detail(entity_ai_2) == 0u)
	{
		AIActionStop(eax, entity_ai_2);
		return;
	}
	AIAnswerStateRequest(entity_ai_2, entity);
	AIGroupRefresh(EntityAI_group(entity_ai_2));
	has_group = EntityListHasEntries(EntityAI_group(entity_ai_2));
	if (has_group != 0u)
	{
		AIGroupUpdate(EntityAI_group(entity_ai_2));
		if (Entity_move_steering(entity) == 0u && ((double)Entity_control_forward(entity) != 0.0f || (double)Entity_control_sideways(entity) != 0.0f))
			SteeringDestroy(EntityAI_owner(entity_ai_2), 1u, 0u);
		EntityAI_timers_start(entity_ai_2) = TimedEventsTime;
		return;
	}
	held = AIIsHeldByGroup(EntityAI_group(entity_ai_2));
	if (held != 0u)
	{
		if (Entity_move_steering(entity) == 0u && ((double)Entity_control_forward(entity) != 0.0f || (double)Entity_control_sideways(entity) != 0.0f))
			SteeringDestroy(EntityAI_owner(entity_ai_2), 1u, 0u);
		EntityAI_timers_start(entity_ai_2) = TimedEventsTime;
		return;
	}
	AIThink(entity_ai_2, entity);
	if (Entity_move_steering(entity) == 0u && ((double)Entity_control_forward(entity) != 0.0f || (double)Entity_control_sideways(entity) != 0.0f))
		SteeringDestroy(EntityAI_owner(entity_ai_2), 1u, 0u);
	EntityAI_timers_start(entity_ai_2) = TimedEventsTime;
}

/* The level's AI channel action: turns the channels of the mask on or off in AIChannelMask; turned on,
   every AI of those channels measures its distances again (AIUpdateDistances) and starts its state's
   rules (AIStartStateRules). */
void AIChannelActionSetEnabled(uint32_t mask, uint32_t enabled)
{
	uint32_t eax = 0, ebx = 0, entity_ai_owner_ptr = 0, esi = 0, ignored = 0, ignored_2 = 0, mask_2 = 0;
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
	entity_ai_owner_ptr = EntityAI_owner_VA(EntityAIs_VA);
	do
	{
		if (MEM32(entity_ai_owner_ptr + 8u) != 0xFFFFFFFFu && (MEM32(entity_ai_owner_ptr - 0x24u) & mask_2) != 0u)
		{
			eax = MEM32(entity_ai_owner_ptr);
			if (eax != GameObjectLastHandle)
			{
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
				esi = eax;
			}
			else
				esi = GameObjectLastObject;
			if (entity_ai_owner_ptr - 0x44u != 0u && esi != 0u)
			{
				ebx = entity_ai_owner_ptr - 0x44u;
				AIUpdateDistances(eax, ebx, esi);
				AIStartStateRules(eax, ebx, esi);
			}
		}
		entity_ai_owner_ptr += 0x300u;
	} while ((int32_t)entity_ai_owner_ptr < 0x2B5DA4);
}

/* Gives the address 0x1E6BD8 of the list of target handles of the objects whose team (+0x184) is 1, the
   one TargetListBuild fills; TeamCountWithinRadius walks it. */
uint32_t TargetListPositiveTeamGetEntries(void)
{
	return TargetListPositive_VA;
}

/* Gives the address 0x1E6C58 of the list of target handles of the objects whose team (+0x184) is -1, the
   one TargetListBuild fills; TeamCountWithinRadius walks it. */
uint32_t TargetListNegativeTeamGetEntries(void)
{
	return TargetListNegative_VA;
}

/* Gives the number of handles in the team 1 target list (the count at 0x1E6BD0). */
uint32_t TargetListPositiveTeamGetCount(void)
{
	return TargetListPositiveCount;
}

/* Gives the number of handles in the team -1 target list (the count at 0x1E6C50). */
uint32_t TargetListNegativeTeamGetCount(void)
{
	return TargetListNegativeCount;
}

/* Lists who may be targeted, for team 1 and for team -1, up to 30 each: the entities that pass
   HandleIsValidTarget among those with an AI, the players' and the targetable types (HandleIsVehicle). */
void TargetListBuild(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_ai = 0, esi = 0, game_object_family = 0, ignored = 0, ignored_2 = 0, is_vehicle = 0, object = 0, player_handle = 0, target_list_negative_index = 0, target_list_positive_index = 0, type_count = 0, valid_target = 0;
	uint32_t saved_edx = 0, stack = 0, stack_C = 0, stack_10 = 0;

	x86_rep_stos32(TargetListNegative_VA, 0u, 0x1Eu);
	x86_rep_stos32(TargetListPositive_VA, 0u, 0x1Eu);
	game_object_family = GameObjectFamilies(2);
	type_count = GameObjectFamily_type_count(game_object_family);
	*p_edx = 0u;
	TargetListPositiveCount = 0u;
	TargetListNegativeCount = 0u;
	stack = 0u;
	if ((int32_t)type_count <= 0)
	{
		*p_eax = game_object_family;
		return;
	}
	stack_10 = 0x10u;
	do
	{
		ebp = MEM32(stack_10 + game_object_family);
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
							GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
							ebx = object;
						}
						else
							ebx = GameObjectLastObject;
						entity_ai = EntityGetAI(ebx);
						if (entity_ai != 0u)
						{
							valid_target = HandleIsValidTarget(esi);
							if (valid_target != 0u)
							{
								target_list_positive_index = TargetListPositiveCount;
								if ((int32_t)target_list_positive_index < 0x1E && MEM32(ebx + 0x184u) == 1u)
								{
									TargetListPositive(target_list_positive_index) = esi;
									TargetListPositiveCount = target_list_positive_index + 1u;
								}
								target_list_negative_index = TargetListNegativeCount;
								if ((int32_t)target_list_negative_index < 0x1E && MEM32(ebx + 0x184u) == 0xFFFFFFFFu)
								{
									TargetListNegative(target_list_negative_index) = esi;
									TargetListNegativeCount = target_list_negative_index + 1u;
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
							is_vehicle = HandleIsVehicle(esi);
							if (is_vehicle != 0u || edi != 0u)
							{
								valid_target = HandleIsValidTarget(esi);
								if (valid_target != 0u)
								{
									target_list_positive_index = TargetListPositiveCount;
									if ((int32_t)target_list_positive_index < 0x1E && MEM32(ebx + 0x184u) == 1u)
									{
										TargetListPositive(target_list_positive_index) = esi;
										TargetListPositiveCount = target_list_positive_index + 1u;
									}
									target_list_negative_index = TargetListNegativeCount;
									if ((int32_t)target_list_negative_index < 0x1E && MEM32(ebx + 0x184u) == 0xFFFFFFFFu)
									{
										TargetListNegative(target_list_negative_index) = esi;
										TargetListNegativeCount = target_list_negative_index + 1u;
									}
								}
							}
						}
					}
					ecx = stack_C + 1u;
					stack_C = ecx;
				} while ((int32_t)ecx < (int32_t)saved_edx);
				game_object_family = GameObjectFamilies(2);
			}
		}
		*p_edx = GameObjectFamily_type_count(game_object_family);
		ecx = stack + 1u;
		stack = ecx;
		stack_10 = stack_10 + 4u;
	} while ((int32_t)ecx < (int32_t)*p_edx);
	*p_eax = game_object_family;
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
uint32_t PairTableAddObject(uint32_t value, uint32_t object)
{
	uint32_t ebx = 0, edx = 0, esi = 0, object_pair_next_free = 0;

	edx = ObjectPairNextFree;
	if (edx == 0xFFFFFFFFu)
		return 0u;
	esi = edx + 1u;
	ebx = edx;
	if ((int32_t)esi < 0x3A)
		x86_rep_stos32((edx * 0x3Au + esi) * 4u + ObjectPairCache_VA, 0u, 0x3Au - esi);
	MEM32(edx * 0xECu + ObjectPairCache_VA) = value;
	MEM32(object + 0x21Cu) = edx;
	object_pair_next_free = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x3Au);
	ObjectPairNextFree = object_pair_next_free;
	if (object_pair_next_free == ebx)
	{
		ObjectPairNextFree = 0xFFFFFFFFu;
		return 1u;
	}
	while (MEM32(object_pair_next_free * 0xECu + ObjectPairCache_VA) != 0u)
	{
		object_pair_next_free = x86_srem64((uint32_t)((int32_t)(object_pair_next_free + 1u) >> 31), object_pair_next_free + 1u, 0x3Au);
		if (object_pair_next_free == ebx)
		{
			ObjectPairNextFree = object_pair_next_free;
			ObjectPairNextFree = 0xFFFFFFFFu;
			return 1u;
		}
	}
	ObjectPairNextFree = object_pair_next_free;
	if (object_pair_next_free != ebx)
		return 1u;
	ObjectPairNextFree = 0xFFFFFFFFu;
	return 1u;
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
		return 0u;
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx ^= eax;
		eax ^= ecx;
		ecx ^= eax;
	}
	return ObjectPairCache(eax * 0x3Au + ecx) & 0x7FFFFFFFu;
}

/* For the AI script's CallStrike: of the spawn group nodes of kind 5 that still have something to spawn,
   sends the one nearest the entity message 0x2B8E. */
uint32_t AICallStrikeOnNearestSpawnGroup(uint32_t object_handle, uint32_t object)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_3 = 0, own_part = 0, spawned_all = 0;
	uint32_t saved_eax = 0, stack_1C = 0, stack = 0, object_2 = 0, object_handle_2 = 0;
	float stack_24 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	object_handle_2 = object_handle;
	object_2 = object;
	eax = object;
	i = 0u;
	stack = 0x501502F9u;
	stack_1C = 0u;
	if (eax != 0u)
	{
		edi = GameObjectFamily_types(GameObjectFamilies(11))[15];
		eax = MEM32(edi + 0x28u);
		saved_eax = eax;
		if ((int32_t)eax <= (int32_t)i)
		{
			g_esp = g_esp + 0xCu;
			return eax;
		}
		do
		{
			esi = MEM32((MEM32(edi) + 0x1Cu) * i + MEM32(edi + 0x24u));
			if ((int32_t)(esi & 0x7F800000u) > 0)
			{
				own_part = NodeGetOwnPart(esi);
				if (MEM32(own_part + 0x354u) == 5u)
				{
					spawned_all = SpawnGroupNodeHasSpawnedAll(esi);
					if (spawned_all == 0u)
					{
						ObjectHandleGetPosition(esi, frame);
						ebx = object_2 + 8u;
						ecx = frame;
						f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						stack_24 = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
						if (stack_24 < x87_float(stack))
						{
							stack_1C = esi;
							stack = float_to_bits(stack_24);
						}
					}
				}
			}
			i++;
		} while ((int32_t)i < (int32_t)saved_eax);
		eax = stack_1C;
		if (eax != 0u)
			GameObjectSendMessage(0x2B8Eu, object_handle_2, eax, 0u, 0u, 0u, &eax, &ignored, &ignored_3);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Whether the target is ahead of the entity: the direction to it is within about 70 degrees of the
   entity's forward (a dot product over 0.35). */
uint32_t ObjectIsInFrontCone(uint32_t entity, uint32_t entity_handle, uint32_t target)
{
	uint32_t alive = 0, eax = 0, ebx = 0, ecx = 0, entity_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, target_2 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	target_2 = target;
	if (target_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	ObjectHandleIsAlive(entity_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	ebx = target_2 + 8u;
	position = entity_2 + 8u;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(position + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(position + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(position));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	VectorNormalize(frame, &ignored_3, &ignored64);
	EntityGetForward(frame + 0xCu, entity_2);
	ebx = frame;
	ecx = frame + 0xCu;
	if (!((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) > 0.35))
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	g_esp = g_esp + 0x18u;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[12];
	float length;
} ObjectPairLineOfSightClear_Locals;

/* Computes the distance between two objects and returns 1 when a SceneHitTreeRaycast between them is
   clear, 0 when blocked. */
uint32_t ObjectPairLineOfSightClear(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t distance_out)
{
	ObjectPairLineOfSightClear_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t distance_out_2 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object_a_2 = 0, object_b_2 = 0;
	double f1 = 0, length = 0, t1 = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (ObjectPairLineOfSightClear_Locals *)XBOX_PTR(frame);
	object_a_2 = object_a;
	if (object_a_2 == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return 0u;
	}
	object_b_2 = object_b;
	if (object_b_2 == 0u)
	{
		g_esp = g_esp + 0x1Cu;
		return 0u;
	}
	SceneHitQuery_ignore_a(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_ignore_b(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_hit_object(ObjectPairLineQuery_VA) = 0u;
	SceneHitQuery_hit_distance(ObjectPairLineQuery_VA) = 0.0f;
	SceneHitQuery_hit_normal(ObjectPairLineQuery_VA)[0] = 0.0f;
	SceneHitQuery_hit_normal(ObjectPairLineQuery_VA)[1] = 0.0f;
	SceneHitQuery_hit_normal(ObjectPairLineQuery_VA)[2] = 0.0f;
	SceneHitQuery_hit_point(ObjectPairLineQuery_VA)[0] = 0.0f;
	SceneHitQuery_hit_point(ObjectPairLineQuery_VA)[1] = 0.0f;
	SceneHitQuery_hit_point(ObjectPairLineQuery_VA)[2] = 0.0f;
	SceneHitQuery_layers(ObjectPairLineQuery_VA) = 0x1DBF4u;
	if ((handle_b & 0x3F800u) == 0x800u)
		SceneHitQuery_layers(ObjectPairLineQuery_VA) = 0x1FBF4u;
	SceneHitQuery_ignore_a(ObjectPairLineQuery_VA) = MEM32(object_a_2 + 0x194u);
	esi = object_a_2 + 0xB8u;
	SceneHitQuery_ignore_b(ObjectPairLineQuery_VA) = MEM32(object_b_2 + 0x194u);
	ebx = object_b_2 + 0xB8u;
	ecx = esi;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = MEM32(object_a_2 + 0xBCu);
	local->at_0[0] = MEM32(esi);
	ecx = MEM32(object_a_2 + 0xC0u);
	local->at_0[1] = eax;
	local->at_0[2] = ecx;
	VectorNormalize(frame + 0xCu, &ignored, &length);
	local->length = (float)length;
	distance_out_2 = distance_out;
	if (distance_out_2 != 0u)
		MEMF(distance_out_2) = (float)length;
	SceneHitTreeRaycast(frame, 0u, ObjectPairLineQuery_VA, &eax, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = eax - eax - carry + 1u;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* For a walking entity, starts activity 15 and backs it away from its target (MaintainDistSteeringSet,
   the input scaled by skill), unless the target is 3 radii away or more and ahead of it. */
uint32_t AIStartMaintainDist(uint32_t eax, uint32_t entity_handle, uint32_t entity, uint32_t target_handle, uint32_t turn_speed)
{
	uint32_t eax_2 = 0, entity_2 = 0, entity_ai = 0, entity_handle_2 = 0, frame = 0, ignored = 0, ignored_3 = 0, target_handle_2 = 0;
	float turn_speed_3 = 0;
	double distance = 0, scaled_amount = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_2 = entity;
	if (entity_2 != 0u)
	{
		entity_handle_2 = entity_handle;
		eax = EntityGetAI(entity_2);
		entity_ai = eax;
		if (entity_ai != 0u)
		{
			scaled_amount = AIScaleBySkill(entity_ai, turn_speed);
			turn_speed_3 = (float)scaled_amount;
			eax = MEM32(EntitySpec_walks(Entity_spec(entity_2)));
			if (eax != 0u)
			{
				eax = AIStartActivity(entity_ai, 0xFu);
				if (eax == 0u)
				{
					g_esp = g_esp + 0xCu;
					return eax;
				}
				target_handle_2 = target_handle;
				ObjectHandleGetPosition(target_handle_2, frame);
				distance = VectorDistance(entity_2 + 8u, frame);
				if (x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))) * 3.0) > distance)
				{
					eax = MaintainDistSteeringSet(Entity_move_steering(entity_2), entity_handle_2, 0u, target_handle_2, float_to_bits(turn_speed_3));
					Entity_move_steering(entity_2) = eax;
					g_esp = g_esp + 0xCu;
					return eax;
				}
				if (target_handle_2 != GameObjectLastHandle)
					GameObjectFromHandle(target_handle_2, &eax_2, &ignored, &ignored_3);
				else
					eax_2 = GameObjectLastObject;
				eax = ObjectIsInFrontCone(entity_2, entity_handle_2, eax_2);
				if (eax == 0u)
				{
					eax = MaintainDistSteeringSet(Entity_move_steering(entity_2), entity_handle_2, 0u, target_handle_2, float_to_bits(turn_speed_3));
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

typedef volatile struct
{
	uint32_t at_0;
} ObjectPairMeasure_Locals;

/* Measures a pair of entities for the table: their distance and whether the line between them is clear
   (ObjectPairLineOfSightClear), kept for 300 ms. */
uint32_t ObjectPairMeasure(uint32_t eax, uint32_t ecx, uint32_t larger_index, uint32_t object_a, uint32_t handle_b, uint32_t object_b)
{
	ObjectPairMeasure_Locals *local = NULL;
	uint32_t esi = 0, frame = 0, line_clear = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (ObjectPairMeasure_Locals *)XBOX_PTR(frame);
	local->at_0 = ecx;
	esi = eax;
	ObjectPairMeasureCount = ObjectPairMeasureCount + 1u;
	ObjectPairCache(larger_index * 0x3Au + esi) = vcGameTime + 0x12Cu;
	line_clear = ObjectPairLineOfSightClear(object_a, handle_b, object_b, frame);
	f0 = x87_float(local->at_0);
	if (line_clear == 0u)
	{
		ObjectPairCache(esi * 0x3Au + larger_index) = x87_ftol(f0) & 0x7FFFFFFFu;
		g_esp = g_esp + 4u;
		return 0u;
	}
	ObjectPairCache(esi * 0x3Au + larger_index) = x87_ftol(f0) | 0x80000000u;
	g_esp = g_esp + 4u;
	return 1u;
}

/* The distance between two entities from the table of pairs, measuring it again (ObjectPairMeasure) when
   there is none or it is old; 0 for one without a pair_slot. */
uint32_t ObjectPairGetDistance(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t expiry_out)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, expiry_out_2 = 0, object_pair_cache_entry = 0, pair_slot = 0, pair_slot_2 = 0;

	entity = object_a;
	pair_slot = Entity_pair_slot(entity);
	entity_2 = object_b;
	pair_slot_2 = Entity_pair_slot(entity_2);
	if ((int32_t)pair_slot < 0 || (int32_t)pair_slot_2 < 0)
		return 0u;
	expiry_out_2 = expiry_out;
	if ((int32_t)pair_slot_2 <= (int32_t)pair_slot)
	{
		if (expiry_out_2 != 0u)
			MEM32(expiry_out_2) = ObjectPairCache(pair_slot_2 * 0x3Au + pair_slot);
		object_pair_cache_entry = (pair_slot * 0x3Au + pair_slot_2) * 4u + ObjectPairCache_VA;
		if ((MEM32(object_pair_cache_entry) & 0x7FFFFFFFu) != 0u && vcGameTime <= ObjectPairCache(pair_slot_2 * 0x3Au + pair_slot))
			return MEM32(object_pair_cache_entry) & 0x7FFFFFFFu;
		eax = pair_slot;
		ObjectPairMeasure(eax, pair_slot, pair_slot_2, entity, handle_b, entity_2);
		return MEM32(object_pair_cache_entry) & 0x7FFFFFFFu;
	}
	if (expiry_out_2 != 0u)
		MEM32(expiry_out_2) = ObjectPairCache(pair_slot * 0x3Au + pair_slot_2);
	object_pair_cache_entry = (pair_slot_2 * 0x3Au + pair_slot) * 4u + ObjectPairCache_VA;
	if ((MEM32(object_pair_cache_entry) & 0x7FFFFFFFu) == 0u || ObjectPairCache(pair_slot * 0x3Au + pair_slot_2) < vcGameTime)
	{
		eax = pair_slot_2;
		ObjectPairMeasure(eax, pair_slot, pair_slot, entity, handle_b, entity_2);
	}
	return MEM32(object_pair_cache_entry) & 0x7FFFFFFFu;
}

/* Whether two entities see each other, from the table of pairs: measured again (ObjectPairMeasure) once
   the answer is 300 ms old; also gives how long a kept answer still holds. */
uint32_t ObjectPairIsVisible(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t remaining_ms)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, handle_b_2 = 0, remaining_ms_2 = 0;

	entity = object_a;
	if (entity == 0u)
		return 0u;
	entity_2 = object_b;
	if (entity_2 == 0u)
		return 0u;
	edi = Entity_pair_slot(entity);
	eax = Entity_pair_slot(entity_2);
	if ((int32_t)edi < 0 || (int32_t)eax < 0)
		return 0u;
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
		return 0u - (0u - carry);
	}
	handle_b_2 = handle_b;
	eax = ObjectPairMeasure(eax, handle_b_2, edi, entity, handle_b_2, entity_2);
	return eax;
}

/* Empties count AIBehaviour records (no state or activity, number -1, no name, no states, not in use),
   then the script's states and rules. */
void AIBehavioursClear(uint32_t behaviours, uint32_t count)
{
	uint16_t esi = 0;
	uint32_t count_2 = 0, eax = 0, ebx = 0, edx = 0;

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
		edx = eax * 0xB8u + behaviours;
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
	return 0u;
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
	uint32_t eax = 0;

	eax = AIData;
	if (eax != 0u)
	{
		g_eax = eax;
		eax = vcObjectRelease(eax);
		AIData = 0u;
	}
	return eax;
}

/* Empties the script's behaviours and the AIs' copies, then loads the AIData resource
   (gcAIData/aidata.spt). */
uint32_t AIDataCreate(void)
{
	uint32_t ai_data = 0;

	AIBehavioursClear(AIBehaviours_VA, 0x64u);
	AIBehavioursClear(AIBehaviourInstances_VA, 0x26u);
	ai_data = vcObjectGet(0x22u, AIDataText_VA);
	AIData = ai_data;
	return ai_data;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4[2];
	uint16_t at_C;
} gcAIDataReadBehaviours_Locals;

/* The third part of aidata.spt: clears the 100 AIBehaviours and reads each behaviour between 0x193 and
   0x194: 0x195 the state it starts in, 0x196 its activity (the file writes 0x195 in its place), 0x197
   its name, and for each of its states 0x199 the state's number (1 to 13) and 0x198 the state's name,
   found with AIStateFindByName and stored in states[number]. A behaviour counts once it had a state. */
void gcAIDataReadBehaviours(uint32_t file)
{
	gcAIDataReadBehaviours_Locals *local = NULL;
	uint32_t ai_behaviour_activity_ptr = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, number = 0, state_index = 0;
	uint32_t file_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (gcAIDataReadBehaviours_Locals *)XBOX_PTR(frame);
	file_2 = file;
	ebx = 0u;
	local->at_C = 0u;
	x86_rep_stos32(frame + 0xEu, 0u, 0xCu);
	local->at_4[0] = 0u;
	local->at_4[1] = 0u;
	local->at_0 = 0u;
	ai_behaviour_activity_ptr = AIBehaviour_activity_VA(AIBehaviours_VA);
	ebp = 0x64u;
	do
	{
		MEM32(ai_behaviour_activity_ptr - 0xCu) = ebx;
		MEM32(ai_behaviour_activity_ptr - 8u) = ebx;
		MEM32(ai_behaviour_activity_ptr) = ebx;
		MEM32(ai_behaviour_activity_ptr + 4u) = 0xFFFFFFFFu;
		MEM8(ai_behaviour_activity_ptr + 8u) = ebx;
		MEM32(ai_behaviour_activity_ptr - 4u) = ebx;
		MEM32(ai_behaviour_activity_ptr + 0xA8u) = ebx;
		x86_rep_stos32(ai_behaviour_activity_ptr + 0x6Cu, 0u, 0xEu);
		eax = MEM32(ai_behaviour_activity_ptr + 0xA4u);
		if (eax != ebx)
			AIStateClear(eax);
		MEM32(ai_behaviour_activity_ptr + 0xA4u) = ebx;
		t1 = ebp;
		ebp = t1 - 1u;
		ai_behaviour_activity_ptr += 0xB8u;
	} while (t1 != 1u);
	esi = file_2;
	AIBehaviourCount = ebx;
	if (esi == ebx)
	{
		g_esp = g_esp + 0x40u;
		return;
	}
	vcFileReadU32(esi, frame);
	if (local->at_0 != 0x191u)
	{
		do
		{
			vcFileReadU32(esi, frame);
			eax = local->at_0;
			if (eax == 0x192u)
			{
				g_esp = g_esp + 0x40u;
				return;
			}
		} while (eax != 0x191u);
	}
	for (;;)
	{
		vcFileReadU32(esi, frame);
		eax = local->at_0;
		if (eax == 0x193u)
		{
			local->at_4[1] = ebx;
			local->at_4[0] = 0xFFFFFFFFu;
			continue;
		}
		if (eax == 0x195u)
		{
			vcFileReadU32(esi, AIBehaviours((uint32_t)AIBehaviourCount));
			eax = local->at_0;
		}
		if (eax == 0x196u)
		{
			vcFileReadU32(esi, AIBehaviour_activity_VA(AIBehaviours((uint32_t)AIBehaviourCount)));
			eax = local->at_0;
		}
		if (eax == 0x197u)
		{
			vcFileReadBytes(esi, AIBehaviour_name_VA(AIBehaviours((uint32_t)AIBehaviourCount)), 0x64u);
			eax = local->at_0;
		}
		if (eax == 0x199u)
		{
			vcFileReadU32(esi, frame + 4u);
			eax = local->at_0;
		}
		if (eax == 0x198u)
		{
			vcFileReadBytes(esi, frame + 0xCu, 0x32u);
			state_index = AIStateFindByName(frame + 0xCu);
			if ((int32_t)ebx <= (int32_t)state_index)
			{
				ecx = local->at_4[0];
				if ((int32_t)ebx <= (int32_t)ecx)
				{
					MEM32((AIBehaviourCount * 0x2Eu + ecx) * 4u + AIBehaviour_states_VA(AIBehaviours_VA)) = AIStates(state_index);
					local->at_4[1] = 1u;
				}
			}
			eax = local->at_0;
		}
		if (eax == 0x194u)
		{
			if (local->at_4[1] == ebx)
				continue;
			number = AIBehaviourCount;
			AIBehaviour_number(AIBehaviours(number)) = number;
			AIBehaviourCount = number + 1u;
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
	uint32_t ai_behaviour = 0, current = 0, next_state = 0;

	ai_behaviour = behaviour;
	if (ai_behaviour != 0u)
	{
		next_state = AIBehaviour_next_state(ai_behaviour);
		if ((int32_t)next_state >= 0 && (int32_t)next_state < 0xE)
		{
			current = AIBehaviour_states(ai_behaviour)[(int32_t)next_state];
			if (current != 0u)
				AIBehaviour_current(ai_behaviour) = current;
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
					return MEM32(eax + 8u);
			}
		}
	}
	return 0u;
}

/* Takes a free record of AIBehaviourInstances for the AI, empty and in use, and notes it in
   behaviour_instance. */
void AIBehaviourInstanceAllocate(uint32_t ai)
{
	uint32_t ai_behaviour_in_use_ptr = 0, ecx = 0, edx = 0, entity_ai = 0;

	edx = 0u;
	ai_behaviour_in_use_ptr = AIBehaviour_in_use_VA(AIBehaviourInstances_VA);
	do
	{
		if (MEM32(ai_behaviour_in_use_ptr) == 0u)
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
		ai_behaviour_in_use_ptr += 0xB8u;
	} while ((int32_t)ai_behaviour_in_use_ptr < 0x2AA3C4);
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
		return 0u;
	eax = EntityAI_behaviour_instance(entity_ai);
	if (eax == 0xFFFFFFFFu || (int32_t)eax > 0x26)
		return 0u;
	eax = eax * 0xB8u;
	if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
		return 0u;
	eax += 0x2A87C0u;
	if (eax == 0u)
		return 0u;
	eax = MEM32(eax);
	if (eax > 0xDu)
		return 1u;
	jump_target = MEM32(MEM8(eax + 0x2FB10u) * 4u + 0x2FAFCu);
	switch (jump_target)
	{
	case 0x02FAE7u:
		return 0u;
	case 0x02FAEAu:
		return 2u;
	case 0x02FAF0u:
		return 3u;
	case 0x02FAF6u:
		return 1u;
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
					return MEM32(eax);
			}
		}
	}
	return 0u;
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
					return MEM32(eax + 0xCu);
			}
		}
	}
	return 0u;
}

/* Whether the AI may drop what it is doing for activity: yes with no behaviour or nothing in hand, and
   otherwise by a fixed table of the two. An AI held to its path leaves the path activity only for itself
   or a look around. */
uint32_t AICanStartActivity(uint32_t ai, uint32_t activity)
{
	uint32_t zero = 0;
	uint32_t activity_2 = 0, eax = 0, entity_ai = 0, esi = 0, own_part = 0, path = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	eax = EntityAI_behaviour_instance(entity_ai);
	if (eax == 0xFFFFFFFFu || (int32_t)eax > 0x26)
		return 1u;
	eax = eax * 0xB8u;
	if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
		return 1u;
	eax += 0x2A87C0u;
	if (eax == 0u)
		return 1u;
	esi = MEM32(eax + 0xCu);
	if (esi == 0u)
		return 1u;
	path = EntityAI_path(entity_ai);
	activity_2 = activity;
	if (path != 0u)
	{
		own_part = NodeGetOwnPart(path);
		if (own_part != 0u && ((MEM8(own_part + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u) && activity_2 != 6u && activity_2 != 0xDu && esi == 6u)
			return 0u;
	}
	if (activity_2 > 0x10u)
		return 0u;
	switch (activity_2)
	{
	case 1:
	case 6:
	case 7:
		if (esi == 5u)
			return 0u;
		if (esi != 2u)
			return 1u;
		return 0u;
	case 2:
		if (esi == 5u)
			return 0u;
		if (esi != 0xCu)
			return 1u;
		return 0u;
	case 5:
		if (esi == 6u)
			return 0u;
		if (esi != 7u)
			return 1u;
		return 0u;
	case 9:
		if (esi == 2u)
			return 0u;
		if (esi == activity_2 || esi == 2u || esi == 0xCu || esi == 0xEu)
			return 0u;
		if (esi != 6u)
			return 1u;
		return 0u;
	case 10:
		if (esi == activity_2 || esi == 2u || esi == 0xCu || esi == 0xEu)
			return 0u;
		if (esi != 6u)
			return 1u;
		return 0u;
	case 11:
		if (esi == 8u || esi == 0xBu)
			return 0u;
		if (esi != 0xEu)
			return 1u;
		return 0u;
	case 12:
		if (esi == 5u)
			return 0u;
		if (esi != 6u)
			return 1u;
		return 0u;
	case 13:
		zero = esi - 6u == 0u;
		if (zero)
			return 1u;
		return 0u;
	case 8:
		return 0u;
	case 16:
		zero = esi - 0xDu == 0u;
		if (zero)
			return 1u;
		return 0u;
	case 15:
		if (esi == 0xFu || esi == 0xDu || esi == 1u)
			return 1u;
		return 0u;
	case 0:
	case 3:
	case 4:
	case 14:
		return 1u;
	}
	unreachable();
}

/* Makes activity what the AI is doing, when AICanStartActivity allows it, and says whether it did. */
uint32_t AIStartActivity(uint32_t ai, uint32_t activity)
{
	uint32_t activity_2 = 0, can_start = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	activity_2 = activity;
	can_start = AICanStartActivity(entity_ai, activity_2);
	if (can_start != 0u)
	{
		AISetActivity(entity_ai, activity_2);
		return 1u;
	}
	return can_start;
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

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[4];
	uint32_t at_8;
	uint8_t gap_C[4];
	uint32_t at_10;
	uint32_t at_14;
} gcAIDataReadRules_Locals;

/* The first part of gcAIData/aidata.spt: clears AIRules and reads each rule into the next one (its
   action with AIActionFunctions' entry, three words, name, period and number), 200 at most. Each of the
   rule's conditions (the value asked for as over 0, its parameter, its number with AIConditionFunctions'
   entry) is added to AIConditions and to the rule. */
void gcAIDataReadRules(uint32_t file)
{
	gcAIDataReadRules_Locals *local = NULL;
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t ai_action_function_index = 0, ai_condition_function_index = 0, ai_rule_index = 0, ai_rule_offset = 0, condition_index = 0, eax = 0, ebx = 0, edi = 0, esi = 0, frame = 0;
	uint32_t file_2 = 0;
	uint32_t jump_target = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (gcAIDataReadRules_Locals *)XBOX_PTR(frame);
	file_2 = file;
	edi = 0u;
	ebx = 0u;
	AIRulesClear();
	esi = file_2;
	if (esi != 0u)
	{
		vcFileReadU32(esi, frame);
		eax = local->at_0;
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
					edi = 0u;
					vcFileReadU32(esi, AIRules((uint32_t)AIRuleCount));
					ai_rule_offset = AIRuleCount * 0xB0u;
					ai_action_function_index = MEM32(ai_rule_offset + AIRules_VA);
					if ((int32_t)ai_action_function_index >= 0 && (int32_t)ai_action_function_index < 0x30)
					{
						MEM32(ai_rule_offset + AIRule_action_function_VA(AIRules_VA)) = AIActionFunctions(ai_action_function_index);
						edi = 1u;
					}
					vcFileReadU32(esi, ai_rule_offset + AIRule_has_conditions_VA(AIRules_VA));
					vcFileReadU32(esi, AIRule_unscheduled_VA(AIRules((uint32_t)AIRuleCount)));
					vcFileReadU32(esi, AIRule_parameter_VA(AIRules((uint32_t)AIRuleCount)));
					vcFileReadBytes(esi, AIRule_name_VA(AIRules((uint32_t)AIRuleCount)), 0x32u);
					vcFileReadU32(esi, AIRule_period_VA(AIRules((uint32_t)AIRuleCount)));
					break;
				case 0x02FF56u:
					if (edi != 0u)
					{
						ai_rule_index = AIRuleCount;
						AIRule_number(AIRules(ai_rule_index)) = ai_rule_index;
						ai_rule_index++;
						AIRuleCount = ai_rule_index;
						if ((int32_t)ai_rule_index >= 0xC8)
						{
							g_esp = g_esp + 0x18u;
							return;
						}
					}
					break;
				case 0x02FF87u:
					AIConditionClear(frame + 4u);
					ebx = 0u;
					vcFileReadU32(esi, frame + 4u);
					vcFileReadU32(esi, frame + 8u);
					eax = local->at_8;
					overflow = 0u;
					zero = eax == 0u;
					negative = eax >> 31;
					local->at_8 = ((negative ^ overflow) | zero) == 0u;
					vcFileReadU32(esi, frame + 0xCu);
					vcFileReadU32(esi, frame + 0x14u);
					ai_condition_function_index = local->at_14;
					if ((int32_t)ai_condition_function_index >= 0 && (int32_t)ai_condition_function_index < 0x25)
					{
						local->at_10 = AIConditionFunctions(ai_condition_function_index);
						ebx = 1u;
					}
					break;
				case 0x02FFF0u:
					if (ebx != 0u)
					{
						condition_index = AIConditionsAdd(frame + 4u);
						if (condition_index != 0xFFFFFFFFu)
							AIRuleAddCondition(AIRules((uint32_t)AIRuleCount), condition_index * 5u * 4u + AIConditions_VA);
					}
					break;
				case 0x030047u:
					g_esp = g_esp + 0x18u;
					return;
				}
				vcFileReadU32(esi, frame);
				eax = local->at_0;
			} while (eax != 0xFDE8u);
		}
	}
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint16_t at_4;
} gcAIDataReadStates_Locals;

/* The second part of aidata.spt: clears the 30 AIStates and reads each state between 0x12E and 0x12F:
   0x132 its number, 0x131 its name, and for each 0x130 a rule's name in 100 bytes, found with
   AIRuleFindByName and added with AIStateAddRule. A state counts once it had a name. */
void gcAIDataReadStates(uint32_t file)
{
	gcAIDataReadStates_Locals *local = NULL;
	uint32_t ai_state_rules_ptr = 0, eax = 0, ebx = 0, edi = 0, esi = 0, file_2 = 0, frame = 0, rule_index = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (gcAIDataReadStates_Locals *)XBOX_PTR(frame);
	ebx = 0u;
	local->at_4 = 0u;
	edi = frame + 6u;
	x86_rep_stos32(edi, 0u, 0x18u);
	MEM16(edi + 0x60u) = 0u;
	local->at_0 = 0u;
	ai_state_rules_ptr = AIState_rules_VA(AIStates_VA);
	esi = 0x1Eu;
	do
	{
		if (ai_state_rules_ptr - 4u != 0u)
		{
			MEM32(ai_state_rules_ptr - 4u) = 0xFFFFFFFFu;
			MEM8(ai_state_rules_ptr + 0x80u) = 0u;
			x86_rep_stos32(ai_state_rules_ptr, 0u, 0x1Eu);
			MEM32(ai_state_rules_ptr + 0x78u) = 0u;
			MEM32(ai_state_rules_ptr + 0x7Cu) = 0u;
		}
		t1 = esi;
		esi = t1 - 1u;
		ai_state_rules_ptr += 0xB8u;
	} while (t1 != 1u);
	file_2 = file;
	AIStateCount = 0u;
	if (file_2 != 0u)
	{
		do
		{
			vcFileReadU32(file_2, frame);
			eax = local->at_0;
			if (eax == 0x12Du)
			{
				g_esp = g_esp + 0x68u;
				return;
			}
		} while (eax != 0x12Cu);
		for (;;)
		{
			vcFileReadU32(file_2, frame);
			eax = local->at_0;
			if (eax == 0x12Du)
				break;
			if (eax == 0x12Eu)
			{
				ebx = 0u;
				continue;
			}
			if (eax == 0x132u)
			{
				vcFileReadU32(file_2, AIStates((uint32_t)AIStateCount));
				eax = local->at_0;
			}
			if (eax == 0x131u)
			{
				vcFileReadBytes(file_2, AIState_name_VA(AIStates((uint32_t)AIStateCount)), 0x32u);
				eax = local->at_0;
				ebx = 1u;
			}
			if (eax == 0x130u)
			{
				vcFileReadBytes(file_2, frame + 4u, 0x64u);
				rule_index = AIRuleFindByName(frame + 4u);
				if ((int32_t)rule_index >= 0)
					AIStateAddRule(AIStates((uint32_t)AIStateCount), AIRules(rule_index));
				eax = local->at_0;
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
	uint32_t ai_state_index = 0, eax = 0, name_2 = 0;

	esi = 0u;
	if (AIStateCount <= 0)
		return 0xFFFFFFFFu;
	name_2 = name;
	ai_state_index = 0u;
	for (;;)
	{
		eax = x86_call(crt_stricmp, 0x00030245u, 2, AIState_name_VA(AIStates(ai_state_index)), name_2);
		if (eax == 0u)
			break;
		esi++;
		ai_state_index = (int16_t)esi;
		if (AIStateCount <= (int32_t)ai_state_index)
			return 0xFFFFFFFFu;
	}
	return (int16_t)esi;
}

/* Empties the 30 AIStates: number -1, no name, no rules. */
void AIStatesClear(void)
{
	uint32_t ai_state_rules_ptr = 0, ebx = 0, esi = 0;
	uint32_t t1 = 0;

	ai_state_rules_ptr = AIState_rules_VA(AIStates_VA);
	esi = 0x1Eu;
	ebx = 0u;
	do
	{
		if (ai_state_rules_ptr - 4u != 0u)
		{
			MEM32(ai_state_rules_ptr - 4u) = 0xFFFFFFFFu;
			MEM8(ai_state_rules_ptr + 0x80u) = ebx;
			x86_rep_stos32(ai_state_rules_ptr, 0u, 0x1Eu);
			MEM32(ai_state_rules_ptr + 0x78u) = ebx;
			MEM32(ai_state_rules_ptr + 0x7Cu) = ebx;
		}
		t1 = esi;
		esi = t1 - 1u;
		ai_state_rules_ptr += 0xB8u;
	} while (t1 != 1u);
}

/* Empties the 30 AIStates as the game closes, a second copy of AIStatesClear. */
uint32_t AIStatesShutdown(void)
{
	uint32_t ai_state_rules_ptr = 0, eax = 0, ebx = 0;

	ai_state_rules_ptr = AIState_rules_VA(AIStates_VA);
	ebx = 0u;
	do
	{
		eax = ai_state_rules_ptr - 4u;
		if (eax != 0u)
		{
			eax = 0u;
			MEM32(ai_state_rules_ptr - 4u) = 0xFFFFFFFFu;
			MEM8(ai_state_rules_ptr + 0x80u) = ebx;
			x86_rep_stos32(ai_state_rules_ptr, 0u, 0x1Eu);
			MEM32(ai_state_rules_ptr + 0x78u) = ebx;
			MEM32(ai_state_rules_ptr + 0x7Cu) = ebx;
		}
		ai_state_rules_ptr += 0xB8u;
	} while ((int32_t)ai_state_rules_ptr < 0x2A87B4);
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
	MEM32(ai_pool + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(ai_pool) = 0;
	AIPool_live_count(ai_pool) = 0;
	return 0u;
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
		return 0u;
	eax = AIPool_current(ai_pool);
	if ((int32_t)eax < 0 && (int32_t)(eax + 1u) >= 0x26)
		return 0u;
	eax++;
	if ((int32_t)eax >= 0x26)
	{
		AIPool_current(ai_pool) = 0x26;
		return 0u;
	}
	ecx = ((eax * 3u) << 8) + ai_pool + 0x4Cu;
	while (MEM32(ecx) != eax)
	{
		eax++;
		ecx += 0x300u;
		if ((int32_t)eax >= 0x26)
		{
			AIPool_current(ai_pool) = 0x26;
			return 0u;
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
	uint32_t ai_pool = 0, current = 0, eax = 0, esi = 0;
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
			AIBehaviourInstanceRelease(esi);
		if (MEM32(esi + 0x2A4u) != 0u)
		{
			eax = AIGroupDestroyCallback;
			if (eax != 0u)
				x86_icall(eax, 0x0009B642u, 0x0009B644u, 1, esi);
		}
		EntityAISetSlot(esi, 0xFFFFFFFFu, 0u, MEM32(esi + 0x2C8u), MEM32(esi + 0x2C4u));
		if ((uint32_t)AIPoolReleasingAll == 0u)
			AIAssignPath(esi, 0u, 1u, 0u);
		MEM32(esi + 0x4Cu) = 0xFFFFFFFFu;
		AIPool_live_count(ai_pool)--;
		TargetListRequestRebuild();
		return;
	}
}

/* Frees the EntityAI of number slot; says whether the number was one. */
uint32_t EntityAIPoolReleaseByIndex(uint32_t pool, uint32_t slot)
{
	uint32_t ai_pool = 0, slot_2 = 0;

	ai_pool = pool;
	if (ai_pool != 0u)
	{
		slot_2 = slot;
		if ((int32_t)slot_2 >= 0 && (int32_t)slot_2 < 0x26 && ((slot_2 * 3u) << 8) + ai_pool != 0u)
		{
			AIPool_current(ai_pool) = slot_2;
			EntityAIPoolReleaseCurrent(ai_pool);
			return 1u;
		}
	}
	return 0u;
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
	uint32_t ai_fire_step_row = 0, choose_weapon = 0, count_2 = 0, eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, weapon_choice = 0, weapon_step = 0;
	uint32_t table_2 = 0;

	table_2 = table;
	entity_ai = object;
	if (entity_ai == 0u)
		return 0u;
	count_2 = count;
	if (count_2 == 0u)
		return 0u;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
		return 0u;
	weapon_choice = EntityAI_weapon_choice(entity_ai);
	if ((int32_t)weapon_choice < 0 || (int32_t)count_2 <= (int32_t)weapon_choice)
	{
		choose_weapon = EntityAI_choose_weapon(entity_ai);
		if (choose_weapon == 0u)
			return 0u;
		x86_icall(choose_weapon, 0x0009B7CBu, 0x0009B7CDu, 2, entity_ai, entity_2);
	}
	weapon_choice = EntityAI_weapon_choice(entity_ai);
	if ((int32_t)weapon_choice < 0)
		return 0u;
	weapon_step = EntityAI_weapon_step(entity_ai);
	if ((int32_t)weapon_step < 0)
		return 0u;
	ai_fire_step_row = table_2;
	if ((int32_t)MEM32(weapon_choice * 0x2Cu + ai_fire_step_row + 0x28u) <= (int32_t)weapon_step)
		return 0u;
	eax = AIFireStepRow_callbacks(ai_fire_step_row)[(int32_t)(weapon_choice * 0xBu + weapon_step)];
	if (eax != 0u)
	{
		EntityAI_weapon_step(entity_ai) = weapon_step + 1u;
		x86_icall(eax, 0x0009B807u, 0x0009B809u, 1, entity_ai);
	}
	if (AIFireStepRow_callbacks(ai_fire_step_row)[(int32_t)(EntityAI_weapon_choice(entity_ai) * 0xBu + EntityAI_weapon_step(entity_ai))] == 0u)
	{
		choose_weapon = EntityAI_choose_weapon(entity_ai);
		if (choose_weapon != 0u)
			x86_icall(choose_weapon, 0x0009B82Fu, 0x0009B831u, 2, entity_ai, entity_2);
	}
	return 1u;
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
	uint32_t entity_ai = 0, entity_ai_2 = 0;

	entity_ai = source;
	if (entity_ai != 0u)
	{
		entity_ai_2 = destination;
		if (entity_ai_2 != 0u)
		{
			EntityAI_move_destination(entity_ai_2)[0] = EntityAI_move_destination(entity_ai)[0];
			EntityAI_move_destination(entity_ai_2)[1] = EntityAI_move_destination(entity_ai)[1];
			EntityAI_move_destination(entity_ai_2)[2] = EntityAI_move_destination(entity_ai)[2];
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
			EntityAI_skill(entity_ai_2) = EntityAI_skill(entity_ai);
			EntityAISetSkillTier(entity_ai_2);
			MEM32(entity_ai_2 + 0x30u) = MEM32(entity_ai + 0x30u);
			EntityAI_behaviour(entity_ai_2) = EntityAI_behaviour(entity_ai);
			EntityAI_behaviour_instance(entity_ai_2) = EntityAI_behaviour_instance(entity_ai);
			EntityAI_destination_distance(entity_ai_2) = EntityAI_destination_distance(entity_ai);
			EntityAI_player_distance(entity_ai_2) = EntityAI_player_distance(entity_ai);
			EntityAI_origin(entity_ai_2)[0] = EntityAI_origin(entity_ai)[0];
			EntityAI_origin(entity_ai_2)[1] = EntityAI_origin(entity_ai)[1];
			EntityAI_origin(entity_ai_2)[2] = EntityAI_origin(entity_ai)[2];
			EntityAI_push(entity_ai_2)[0] = EntityAI_push(entity_ai)[0];
			EntityAI_push(entity_ai_2)[1] = EntityAI_push(entity_ai)[1];
			EntityAI_push(entity_ai_2)[2] = EntityAI_push(entity_ai)[2];
			EntityAI_path(entity_ai_2) = EntityAI_path(entity_ai);
			EntityAI_path_node(entity_ai_2) = EntityAI_path_node(entity_ai);
			EntityAI_previous_path(entity_ai_2) = EntityAI_previous_path(entity_ai);
			EntityAI_left_path(entity_ai_2) = EntityAI_left_path(entity_ai);
			EntityRouteCopy(entity_ai_2 + 0xD8u, entity_ai + 0xD8u);
			EntityAI_destination(entity_ai_2)[0] = EntityAI_destination(entity_ai)[0];
			EntityAI_destination(entity_ai_2)[1] = EntityAI_destination(entity_ai)[1];
			EntityAI_destination(entity_ai_2)[2] = EntityAI_destination(entity_ai)[2];
			EntityAI_origin_distance(entity_ai_2) = EntityAI_origin_distance(entity_ai);
			EntityAI_activity_radius(entity_ai_2) = EntityAI_activity_radius(entity_ai);
			EntityAI_kind(entity_ai_2) = EntityAI_kind(entity_ai);
			EntityAI_timer(entity_ai_2) = EntityAI_timer(entity_ai);
			EntityAI_second_timer(entity_ai_2) = EntityAI_second_timer(entity_ai);
			EntityAI_reset_behaviour(entity_ai_2) = EntityAI_reset_behaviour(entity_ai);
			EntityAI_change_state(entity_ai_2) = EntityAI_change_state(entity_ai);
			EntityAI_on_event(entity_ai_2) = EntityAI_on_event(entity_ai);
			EntityAI_unused_between_handlers(entity_ai_2) = EntityAI_unused_between_handlers(entity_ai);
			EntityAI_team(entity_ai_2) = EntityAI_team(entity_ai);
			EntityAI_group_spacing(entity_ai_2) = EntityAI_group_spacing(entity_ai);
			EntityAI_target_distance(entity_ai_2) = EntityAI_target_distance(entity_ai);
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
			EntityAI_assigned_target_position(entity_ai_2)[0] = EntityAI_assigned_target_position(entity_ai)[0];
			EntityAI_assigned_target_position(entity_ai_2)[1] = EntityAI_assigned_target_position(entity_ai)[1];
			EntityAI_assigned_target_position(entity_ai_2)[2] = EntityAI_assigned_target_position(entity_ai)[2];
			EntityAI_assigned_target_distance(entity_ai_2) = EntityAI_assigned_target_distance(entity_ai);
			EntityAI_next_update(entity_ai_2) = EntityAI_next_update(entity_ai);
			EntityAI_update_stagger(entity_ai_2) = EntityAI_update_stagger(entity_ai);
			EntityAI_player_radius(entity_ai_2) = EntityAI_player_radius(entity_ai);
			EntityAI_aim_scatter(entity_ai_2) = EntityAI_aim_scatter(entity_ai);
			AISetAimScatterFromSkill(entity_ai_2);
		}
	}
}

/* Sets an AI to its defaults: on, on channel 1, skill 3, with no target, path, route, group, behaviour
   or theme and no place in the pool. */
void EntityAIInit(uint32_t ai)
{
	uint32_t edi = 0, entity_ai = 0, flags = 0, flags_2 = 0, state_flags = 0;

	entity_ai = ai;
	edi = 0u;
	if (entity_ai != 0u)
	{
		EntityAI_channels(entity_ai) = 1u;
		EntityAI_unused_before_number(entity_ai) = edi;
		EntityAI_move_destination(entity_ai)[0] = 0.0f;
		EntityAI_move_destination(entity_ai)[1] = 0.0f;
		EntityAI_move_destination(entity_ai)[2] = 0.0f;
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
		EntityAISetSkillTier(entity_ai);
		flags = EntityAI_flags(entity_ai) & ~2u;
		EntityAI_group_limit(entity_ai) = edi;
		EntityAI_owner(entity_ai) = edi;
		EntityAI_assigned_target(entity_ai) = edi;
		EntityAI_destination(entity_ai)[0] = 0.0f;
		EntityAI_destination(entity_ai)[1] = 0.0f;
		EntityAI_destination(entity_ai)[2] = 0.0f;
		EntityAI_skill(entity_ai) = 3;
		MEM32(entity_ai + 0x30u) = edi;
		EntityAI_behaviour(entity_ai) = edi;
		EntityAI_behaviour_instance(entity_ai) = -1;
		EntityAI_player_distance(entity_ai) = 0.0f;
		EntityAI_flags(entity_ai) = flags;
		EntityAI_kind(entity_ai) = edi;
		EntityAI_target(entity_ai) = edi;
		EntityAI_target_distance(entity_ai) = 0.0f;
		EntityAI_facing_target(entity_ai) = edi;
		EntityAI_last_hostile(entity_ai) = edi;
		EntityAI_destination_distance(entity_ai) = 0.0f;
		EntityAI_path(entity_ai) = edi;
		EntityAI_previous_path(entity_ai) = edi;
		EntityAI_path_node(entity_ai) = edi;
		EntityAI_left_path(entity_ai) = edi;
		EntityRouteClear(entity_ai + 0xD8u);
		EntityAI_timer(entity_ai) = edi;
		EntityAI_second_timer(entity_ai) = edi;
		EntityAI_origin(entity_ai)[0] = 0.0f;
		EntityAI_origin(entity_ai)[1] = 0.0f;
		EntityAI_origin(entity_ai)[2] = 0.0f;
		EntityAI_push(entity_ai)[0] = 0.0f;
		EntityAI_push(entity_ai)[1] = 0.0f;
		EntityAI_push(entity_ai)[2] = 0.0f;
		EntityAI_origin_distance(entity_ai) = 0.0f;
		EntityAI_activity_radius(entity_ai) = 0.0f;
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
		state_flags = EntityAI_state_flags(entity_ai) & ~0x4001Fu;
		flags_2 = EntityAI_flags(entity_ai) & ~4u;
		EntityAI_group_refresh(entity_ai) = edi;
		EntityAI_group_id(entity_ai) = edi;
		EntityAI_flags(entity_ai) = flags_2;
		EntityAI_unused_before_approach(entity_ai) = edi;
		EntityAI_engage_wait(entity_ai) = edi;
		EntityAI_timers_start(entity_ai) = edi;
		EntityAI_state_flags(entity_ai) = state_flags;
		EntityAI_assigned_target_position(entity_ai)[0] = 0.0f;
		EntityAI_assigned_target_position(entity_ai)[1] = 0.0f;
		EntityAI_assigned_target_position(entity_ai)[2] = 0.0f;
		EntityAI_assigned_target_distance(entity_ai) = 0.0f;
		EntityAI_next_update(entity_ai) = edi;
		EntityAI_update_stagger(entity_ai) = edi;
		EntityAI_player_radius(entity_ai) = edi;
		AISetAimScatterFromSkill(entity_ai);
	}
}

/* Copies the AI given into the first free EntityAI, with its number as pool_index and update_stagger the
   number modulo 25, and clears that number's timed events; says whether there was room. */
uint32_t EntityAIPoolAdd(uint32_t pool, uint32_t entity_ai)
{
	uint32_t ai_pool = 0, eax = 0, ebx = 0, ecx = 0, entity_ai_2 = 0, pool_index = 0;

	ai_pool = pool;
	ecx = 0x26u;
	if (ai_pool == 0u || (int32_t)ecx <= AIPool_live_count(ai_pool))
	{
		pool_index = 0xFFFFFFFFu;
		if ((int32_t)ecx <= AIPool_live_count(ai_pool) || pool_index == 0xFFFFFFFFu)
			return 0u;
		ebx = ((pool_index * 3u) << 8) + ai_pool;
		EntityAIInit(ebx);
		entity_ai_2 = entity_ai;
		EntityAI_pool_index(entity_ai_2) = pool_index;
		EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)pool_index >> 31), pool_index, 0x19u);
		EntityAICopy(ebx, entity_ai_2);
		AIPool_live_count(ai_pool)++;
		TargetListRequestRebuild();
		TimedEventRowClear(EntityAI_pool_index(entity_ai_2));
		return 1u;
	}
	pool_index = 0u;
	eax = ai_pool + 0x4Cu;
	do
	{
		if (MEM32(eax) == 0xFFFFFFFFu)
		{
			if ((int32_t)ecx <= AIPool_live_count(ai_pool) || pool_index == 0xFFFFFFFFu)
				return 0u;
			ebx = ((pool_index * 3u) << 8) + ai_pool;
			EntityAIInit(ebx);
			entity_ai_2 = entity_ai;
			EntityAI_pool_index(entity_ai_2) = pool_index;
			EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)pool_index >> 31), pool_index, 0x19u);
			EntityAICopy(ebx, entity_ai_2);
			AIPool_live_count(ai_pool)++;
			TargetListRequestRebuild();
			TimedEventRowClear(EntityAI_pool_index(entity_ai_2));
			return 1u;
		}
		eax += 0x300u;
		pool_index++;
	} while ((int32_t)pool_index < (int32_t)ecx);
	pool_index = 0xFFFFFFFFu;
	if ((int32_t)ecx <= AIPool_live_count(ai_pool) || pool_index == 0xFFFFFFFFu)
		return 0u;
	ebx = ((pool_index * 3u) << 8) + ai_pool;
	EntityAIInit(ebx);
	entity_ai_2 = entity_ai;
	EntityAI_pool_index(entity_ai_2) = pool_index;
	EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)pool_index >> 31), pool_index, 0x19u);
	EntityAICopy(ebx, entity_ai_2);
	AIPool_live_count(ai_pool)++;
	TargetListRequestRebuild();
	TimedEventRowClear(EntityAI_pool_index(entity_ai_2));
	return 1u;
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
			EntityAICopy(ai_theme + 0x104u, ai_theme_2 + 0x104u);
		}
	}
}

/* Copies new_theme into the first free entry of AIThemes, numbers it and counts it; says whether there
   was room. */
void AIThemesAdd(uint32_t new_theme)
{
	uint32_t ai_theme = 0, ai_theme_number_ptr = 0, ai_theme_offset = 0, eax = 0, edi = 0;

	ai_theme = new_theme;
	if (ai_theme == 0u)
		return;
	edi = 0u;
	ai_theme_number_ptr = AITheme_number_VA(AIThemes_VA);
	while (MEM32(ai_theme_number_ptr) != 0xFFFFFFFFu)
	{
		ai_theme_number_ptr += 0x404u;
		edi++;
		if ((int32_t)ai_theme_number_ptr >= 0x2A7300)
			return;
	}
	if (edi == 0xFFFFFFFFu)
		return;
	ai_theme_offset = edi * 0x404u;
	AIThemeCopy(ai_theme_offset + AIThemes_VA, ai_theme);
	eax = AIThemeCount;
	MEM32(ai_theme_offset + AITheme_number_VA(AIThemes_VA)) = edi;
	AIThemeCount = eax + 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8;
	uint32_t at_C;
	uint32_t at_10;
	uint32_t at_14;
	uint32_t at_18;
	uint32_t at_1C;
	uint32_t at_20;
	uint32_t at_24;
	uint32_t at_28;
	uint32_t at_2C;
	uint32_t at_30;
	uint32_t at_34;
	uint32_t at_38;
	uint32_t at_3C;
	uint32_t at_40;
	uint32_t at_44;
} AIThemeRead_Locals;

/* Reads one theme: its version, its name, a word saying the values follow, and then behaviour,
   skill_tier, skill, group_limit, attention_radius, one more value, kind, activity_radius, group_mode,
   group_spacing, team (2 read as -1), transform, formation, battle_range (1000 when 0), whether it moves
   along paths and, from version 2, start_mode. A theme whose behaviour is -1 keeps its name alone. */
void AIThemeRead(uint32_t theme, uint32_t arg1, uint32_t file)
{
	AIThemeRead_Locals *local = NULL;
	uint8_t ecx_2 = 0;
	uint32_t ai = 0, ai_theme = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, file_3 = 0, frame = 0;

	g_esp = g_esp - 0x148u;
	frame = g_esp;
	local = (AIThemeRead_Locals *)XBOX_PTR(frame);
	ebx = 0u;
	ai_theme = theme;
	local->at_38 = 0u;
	local->at_44 = 2u;
	local->at_4 = 0u;
	if (ai_theme != 0u)
	{
		ai = ai_theme + 0x104u;
		if (arg1 != ebx)
		{
			g_esp = g_esp + 0x148u;
			return;
		}
		local->at_C = 0xFFFFFFFFu;
		local->at_2C = ebx;
		local->at_14 = ebx;
		local->at_1C = ebx;
		local->at_34 = ebx;
		local->at_3C = ebx;
		local->at_10 = ebx;
		local->at_24 = 1u;
		local->at_0 = ebx;
		local->at_8 = ebx;
		local->at_28 = ebx;
		local->at_30 = ebx;
		local->at_40 = ebx;
		local->at_18 = ebx;
		local->at_20 = ebx;
		EntityAIInit(ai);
		AITheme_number(ai_theme) = -1;
		file_3 = file;
		MEM8(AITheme_name_VA(ai_theme)) = ebx;
		vcFileReadU32(file_3, frame + 0x44u);
		vcFileReadBytes(file_3, frame + 0x48u, 0x100u);
		vcFileReadU32(file_3, frame + 4u);
		if (local->at_4 != ebx)
		{
			vcFileReadU32(file_3, frame + 0xCu);
			vcFileReadU32(file_3, frame + 0x2Cu);
			vcFileReadU32(file_3, frame + 0x14u);
			vcFileReadU32(file_3, frame + 0x3Cu);
			vcFileReadU32(file_3, frame + 0x1Cu);
			vcFileReadU32(file_3, frame + 0x34u);
			vcFileReadU32(file_3, frame + 0x24u);
			vcFileReadU32(file_3, frame + 0x10u);
			vcFileReadU32(file_3, frame + 0x28u);
			vcFileReadU32(file_3, frame + 0x30u);
			vcFileReadU32(file_3, frame + 0x38u);
			vcFileReadU32(file_3, frame);
			vcFileReadU32(file_3, frame + 0x40u);
			vcFileReadU32(file_3, frame + 0x18u);
			vcFileReadU32(file_3, frame + 0x20u);
			if ((int32_t)local->at_44 > 1)
				vcFileReadU32(file_3, frame + 8u);
		}
		eax = local->at_C;
		if (eax == 0xFFFFFFFFu)
		{
			eax = frame + 0x48u;
			edx = ai_theme - (frame + 0x48u);
			do
			{
				ecx_2 = MEM8(eax);
				MEM8(edx + eax) = ecx_2;
				eax++;
			} while (ecx_2 != ebx);
			g_esp = g_esp + 0x148u;
			return;
		}
		edx = local->at_14;
		MEM32(ai + 0x38u) = local->at_2C;
		ecx = local->at_1C;
		MEM32(ai + 0x34u) = edx;
		edx = local->at_34;
		MEM32(ai + 0x24u) = ecx;
		ecx = MEM32(ai);
		MEM32(ai + 0x30u) = edx;
		edx = local->at_8;
		MEM32(ai + 0x3Cu) = eax;
		eax = local->at_3C;
		MEM32(ai + 0x2A0u) = edx;
		edx = local->at_20;
		MEM32(ai + 0x2Cu) = eax;
		eax = local->at_24;
		MEM32(ai) = ecx & ~2u;
		ecx = local->at_0;
		MEM32(ai + 0x40u) = eax;
		eax = local->at_10;
		MEM32(ai + 0x29Cu) = ecx;
		ecx = local->at_18;
		MEM32(ai + 0xA4u) = eax;
		MEM32(ai + 0x28u) = ecx;
		FlagsSetMask(ai, 8u, edx);
		if (MEM32(ai + 0x28u) == ebx)
			MEM32(ai + 0x28u) = 0x3E8u;
		ecx = local->at_30;
		MEM32(ai + 0x2ACu) = local->at_28;
		eax = local->at_38;
		MEM32(ai + 0x2B0u) = ecx;
		if (eax != 2u)
			MEM32(ai + 0x298u) = eax;
		else
			MEM32(ai + 0x298u) = 0xFFFFFFFFu;
		MEM32(ai + 0x2B4u) = local->at_40;
		AISetAimScatterFromSkill(ai);
		eax = frame + 0x48u;
		edx = ai_theme - (frame + 0x48u);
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
	uint32_t ai_theme = 0;

	ai_theme = AIThemes_VA;
	do
	{
		if (ai_theme != 0u)
		{
			EntityAIInit(ai_theme + 0x104u);
			MEM32(ai_theme + 0x100u) = 0xFFFFFFFFu;
			MEM8(ai_theme) = 0u;
		}
		ai_theme += 0x404u;
	} while ((int32_t)ai_theme < 0x2A7200);
}

/* Gives the AI the theme of number theme_number: its behaviour, skill, radii, group settings, team
   (which becomes the owner's side) and the rest, notes the number in theme and sets aim_scatter by the
   skill. Used for a level's entity, a spawn group's and the AI Set Theme action. */
uint32_t AISetTheme(uint32_t ai, uint32_t theme_number)
{
	uint32_t ai_theme_offset = 0, edi = 0, entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, team = 0, theme_number_2 = 0;

	theme_number_2 = theme_number;
	if ((int32_t)theme_number_2 < 0 || (int32_t)theme_number_2 >= 0xC8)
		edi = 0u;
	else
	{
		ai_theme_offset = theme_number_2 * 0x404u;
		if (MEM32(ai_theme_offset + AITheme_number_VA(AIThemes_VA)) == 0xFFFFFFFFu)
			edi = 0u;
		else
			edi = ai_theme_offset + AIThemes_VA;
	}
	entity_ai = ai;
	if (entity_ai == 0u || edi == 0u)
		return 0u;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return 0u;
	EntityAI_behaviour(entity_ai) = MEM32(edi + 0x140u);
	EntityAI_skill_tier(entity_ai) = MEM32(edi + 0x13Cu);
	EntityAI_skill(entity_ai) = MEM32(edi + 0x138u);
	EntityAI_group_limit(entity_ai) = MEM32(edi + 0x130u);
	EntityAI_attention_radius(entity_ai) = MEM32(edi + 0x128u);
	MEM32(entity_ai + 0x30u) = MEM32(edi + 0x134u);
	EntityAI_transform(entity_ai) = MEM32(edi + 0x3A0u);
	EntityAI_start_mode(entity_ai) = MEM32(edi + 0x3A4u);
	EntityAI_activity_radius(entity_ai) = MEMF(edi + 0x1A8u);
	EntityAI_battle_range(entity_ai) = MEM32(edi + 0x12Cu);
	EntityAI_group_mode(entity_ai) = MEM32(edi + 0x3B0u);
	EntityAI_group_spacing(entity_ai) = MEM32(edi + 0x3B4u);
	team = MEM32(edi + 0x39Cu);
	if (team != 2u)
		EntityAI_team(entity_ai) = team;
	else
		EntityAI_team(entity_ai) = -1;
	Entity_side(entity) = EntityAI_team(entity_ai);
	EntityAI_formation(entity_ai) = MEM32(edi + 0x3B8u);
	EntityAI_theme(entity_ai) = theme_number_2;
	AISetAimScatterFromSkill(entity_ai);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
} gcAIDataReadThemes_Locals;

/* The fourth part of aidata.spt: clears AIThemes and, until the word 0x63DD, reads a theme (AIThemeRead)
   and adds it (AIThemesAdd); called from gcAIData_Load after the three other parts. */
void gcAIDataReadThemes(uint32_t file)
{
	gcAIDataReadThemes_Locals *local = NULL;
	uint32_t esi = 0, frame = 0;
	uint32_t file_3 = 0;

	g_esp = g_esp - 0x408u;
	frame = g_esp;
	local = (gcAIDataReadThemes_Locals *)XBOX_PTR(frame);
	file_3 = file;
	local->at_0 = 0u;
	AIThemesClear();
	esi = file_3;
	vcFileReadU32(esi, frame);
	if (local->at_0 != 0x63DDu)
	{
		do
		{
			AIThemeRead(frame + 4u, 0u, esi);
			AIThemesAdd(frame + 4u);
			vcFileReadU32(esi, frame);
		} while (local->at_0 != 0x63DDu);
	}
	g_esp = g_esp + 0x408u;
}

/* Puts the AI member in the group's first empty slot, twenty at most, and says whether there was room. */
uint32_t AIGroupAddMember(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, ecx = 0, member_index = 0;

	ai_group = group;
	if (ai_group == 0u || AIGroup_count(ai_group) >= 0x14)
		return 0u;
	member_index = 0u;
	ecx = ai_group + 8u;
	while (MEM32(ecx) != 0u)
	{
		member_index++;
		ecx += 4u;
		if ((int32_t)member_index >= 0x14)
			return 0u;
	}
	if (member_index != 0xFFFFFFFFu)
	{
		AIGroup_members(ai_group)[(int32_t)member_index] = member;
		AIGroup_count(ai_group)++;
		return 1u;
	}
	return 0u;
}

/* The member in slot position, which becomes the group's cursor. */
uint32_t AIGroupGetMember(uint32_t group, uint32_t position)
{
	uint32_t ai_group = 0, position_2 = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		position_2 = position;
		if ((int32_t)position_2 >= 0 && (int32_t)position_2 < 0x14)
		{
			AIGroup_cursor(ai_group) = position_2;
			return AIGroup_members(ai_group)[(int32_t)position_2];
		}
	}
	return 0u;
}

/* The member in the lowest filled slot, which every group function takes as the leader; the cursor stays
   on it. */
uint32_t AIGroupGetFirstMember(uint32_t group)
{
	uint32_t ai_group = 0, ecx = 0, member_index = 0;

	ai_group = group;
	member_index = 0u;
	if (ai_group == 0u)
		return member_index;
	ecx = ai_group + 8u;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = member_index;
			return AIGroup_members(ai_group)[(int32_t)member_index];
		}
		member_index++;
		ecx += 4u;
	} while ((int32_t)member_index < 0x14);
	member_index = 0u;
	return member_index;
}

/* The next member after the cursor, which moves to it, or 0. */
uint32_t AIGroupGetNextMember(uint32_t group)
{
	uint32_t ai_group = 0, cursor = 0, ecx = 0;

	ai_group = group;
	if (ai_group == 0u)
		return 0u;
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
		return 0u;
	ecx = ai_group + cursor * 4u + 8u;
	while (MEM32(ecx) == 0u)
	{
		cursor++;
		ecx += 4u;
		if ((int32_t)cursor >= 0x14)
			return 0u;
	}
	AIGroup_cursor(ai_group) = cursor;
	return AIGroup_members(ai_group)[(int32_t)cursor];
}

/* Takes the AI member out of the group: its own record leads again with no parent, and it may ask for
   states again. */
uint32_t AIGroupRemoveMember(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, eax = 0, edx = 0, entity_ai = 0, group_2 = 0, member_index = 0;

	ai_group = group;
	entity_ai = member;
	group_2 = EntityAI_group(entity_ai);
	eax = 0u;
	if (ai_group == 0u)
		return eax;
	member_index = 0u;
	edx = ai_group + 8u;
	while (MEM32(edx) != entity_ai)
	{
		edx += 4u;
		member_index++;
		if ((int32_t)member_index >= 0x14)
			return eax;
	}
	if (member_index == 0xFFFFFFFFu)
		return eax;
	if (group_2 != eax)
	{
		AIGroup_leads(group_2) = 1;
		AIGroup_parent(group_2) = eax;
	}
	EntityAI_state_flags(entity_ai) &= ~0x81u;
	if ((int32_t)eax <= (int32_t)member_index && (int32_t)member_index < 0x14)
	{
		AIGroup_members(ai_group)[(int32_t)member_index] = eax;
		AIGroup_count(ai_group)--;
	}
	eax = 1u;
	return eax;
}

/* Takes every member out of the group and leaves it empty, with no formation. */
uint32_t AIGroupClear(uint32_t eax, uint32_t group)
{
	uint32_t ai_group = 0, esi = 0, i = 0, ignored = 0, ignored_2 = 0;

	ai_group = group;
	if (ai_group == 0u)
		return eax;
	i = 0u;
	esi = ai_group + 8u;
	do
	{
		eax = MEM32(esi);
		if (eax == 0u)
		{
			if ((int32_t)i >= 0 && (int32_t)i < 0x14)
			{
				MEM32(esi) = 0u;
				AIGroup_count(ai_group)--;
			}
		}
		else
		{
			ObjectHandleIsAlive(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
			if (eax == 0u)
			{
				if ((int32_t)i >= 0 && (int32_t)i < 0x14)
				{
					MEM32(esi) = 0u;
					AIGroup_count(ai_group)--;
				}
			}
			else
				eax = AIGroupRemoveMember(ai_group, MEM32(esi));
		}
		i++;
		esi += 4u;
	} while ((int32_t)i < 0x14);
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
	uint32_t ai_group = 0, eax = 0;

	ai_group = group_entry;
	eax = 0u;
	if (ai_group == 0u)
		return eax;
	AIGroup_leads(ai_group) = 1;
	AIGroup_mode(ai_group) = eax;
	AIGroup_unused_words(ai_group)[3] = eax;
	AIGroup_radius(ai_group) = 5e+04;
	AIGroup_assign_roles(ai_group) = eax;
	AIGroup_spacing(ai_group) = 5e+03;
	AIGroup_formation(ai_group) = eax;
	AIGroup_place_function(ai_group) = eax;
	AIGroup_in_use(ai_group) = eax;
	AIGroup_unused_words(ai_group)[0] = eax;
	AIGroup_unused_words(ai_group)[1] = eax;
	AIGroup_unused_words(ai_group)[2] = eax;
	AIGroup_state(ai_group) = 1;
	AIGroup_parent(ai_group) = eax;
	x86_rep_stos32(ai_group + 0x7Cu, eax, 8u);
	return AIGroupClear(eax, ai_group);
}

/* Makes a follower like its leader: whether a player is in sight, detail, and, when the states differ,
   the leader's state, entered at once. */
void AIGroupCopyLeaderState(uint32_t ai_group, uint32_t member)
{
	uint32_t ai_behaviour = 0, ai_group_2 = 0, cursor = 0, ecx = 0, entity = 0, entity_ai = 0, esi = 0, ignored = 0, ignored_3 = 0, owner = 0, state = 0, state_2 = 0;

	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
		return;
	entity_ai = member;
	if (entity_ai == 0u)
		return;
	cursor = 0u;
	ecx = ai_group_2 + 8u;
	while (MEM32(ecx) == 0u)
	{
		cursor++;
		ecx += 4u;
		if ((int32_t)cursor >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group_2) = cursor;
	esi = AIGroup_members(ai_group_2)[(int32_t)cursor];
	if (esi == 0u)
		return;
	FlagsSetMask(entity_ai, 2u, MEM32(esi) & 2u);
	EntityAI_detail(entity_ai) = MEM32(esi + 0x50u);
	ai_behaviour = AIGetBehaviourInstance(entity_ai);
	if (ai_behaviour == 0u)
		return;
	state = AIGetState(esi);
	state_2 = state;
	state = AIGetState(entity_ai);
	if (state == state_2)
		return;
	EntityAI_state_flags(entity_ai) &= ~0x80u;
	state = AIGetState(esi);
	AIRequestState(state, entity_ai, state);
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_3);
	else
		entity = GameObjectLastObject;
	AIAnswerStateRequest(entity_ai, entity);
	EntityAI_state_flags(entity_ai) |= 0x80u;
}

/* Gives the followers the leader's target, or, when the leader holds locks, deals its lock_targets out
   to them in turn. */
void AIGroupSetMemberTargets(uint32_t group)
{
	uint16_t ecx_2 = 0;
	uint32_t ai_group = 0, cursor = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0;

	ai_group = group;
	ebp = 0u;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u)
		return;
	cursor = 0u;
	ecx = ai_group + 8u;
	while (MEM32(ecx) == 0u)
	{
		cursor++;
		ecx += 4u;
		if ((int32_t)cursor >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group) = cursor;
	edi = AIGroup_members(ai_group)[(int32_t)cursor];
	if (edi == 0u)
		return;
	eax = MEM32(edi + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &object, &ignored, &ignored_2);
		esi = object;
	}
	else
		esi = GameObjectLastObject;
	if (esi != 0u)
	{
		entity_handle = ObjectGetTargetHandle(esi);
		esi += 0x1A0u;
		entity_handle_2 = entity_handle;
		if (esi != 0u)
		{
			entity_ai = AIGroupGetNextMember(ai_group);
			if (entity_ai == 0u)
				return;
			do
			{
				ecx_2 = MEM16(esi + 4u);
				ebp++;
				if ((int32_t)(int16_t)ecx_2 <= (int32_t)ebp)
					ebp = 0u;
				if ((int16_t)ecx_2 <= 0)
					ecx = entity_handle_2;
				else
					ecx = MEM32(esi + ebp * 4u + 8u);
				AISetTarget(entity_ai, ecx);
				entity_ai = AIGroupGetNextMember(ai_group);
			} while (entity_ai != 0u);
		}
	}
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
	uint8_t gap_8[4];
	uint32_t at_C;
} AIGroupAssignRoles_Locals;

/* Gives the members of a group of mode 1 their roles, which AIGroupUpdate picks a handler by: a role of
   2 to 7 is kept, the first member leads (1), and of those without one up to five get 3 and the rest 6. */
void AIGroupAssignRoles(uint32_t group_record)
{
	AIGroupAssignRoles_Locals *local = NULL;
	bool L_09D754 = false, leave_loop = false;
	uint32_t ai_group = 0, cursor = 0, eax = 0, ecx = 0, esi = 0, frame = 0, members = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (AIGroupAssignRoles_Locals *)XBOX_PTR(frame);
	ai_group = group_record;
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	cursor = 0u;
	x86_rep_stos32(frame, 0u, 8u);
	members = ai_group + 8u;
	ecx = members;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			esi = AIGroup_members(ai_group)[(int32_t)cursor];
			break;
		}
		ecx += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			esi = 0u;
			break;
		}
	}
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor < 0x14)
	{
		ecx = ai_group + cursor * 4u + 8u;
		do
		{
			if (MEM32(ecx) != 0u)
			{
				AIGroup_cursor(ai_group) = cursor;
				eax = AIGroup_members(ai_group)[(int32_t)cursor];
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
							eax = frame + ecx * 4u;
							MEM32(eax) = MEM32(eax) + 1u;
						}
						cursor = AIGroup_cursor(ai_group) + 1u;
						if ((int32_t)cursor >= 0x14)
						{
							leave_loop = true;
							break;
						}
						ecx = ai_group + cursor * 4u + 8u;
						do
						{
							if (MEM32(ecx) != 0u)
							{
								AIGroup_cursor(ai_group) = cursor;
								eax = AIGroup_members(ai_group)[(int32_t)cursor];
								if (eax == 0u)
									break;
								L_09D754 = true;
							}
							if (L_09D754)
								break;
							ecx += 4u;
							cursor++;
						} while ((int32_t)cursor < 0x14);
					} while (L_09D754);
					if (leave_loop)
						break;
					break;
				}
				break;
			}
			ecx += 4u;
			cursor++;
		} while ((int32_t)cursor < 0x14);
	}
	local->at_4 = local->at_4 + 1u;
	MEM32(esi + 0x2A8u) = 1u;
	cursor = 0u;
	ecx = members;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			break;
		}
		ecx += 4u;
		cursor++;
	} while ((int32_t)cursor < 0x14);
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	ecx = ai_group + cursor * 4u + 8u;
	while (MEM32(ecx) == 0u)
	{
		ecx += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
	}
	AIGroup_cursor(ai_group) = cursor;
	eax = AIGroup_members(ai_group)[(int32_t)cursor];
	if (eax == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	esi = local->at_C;
	do
	{
		if (MEM32(eax + 0x2A8u) == 0u)
		{
			if (local->at_4 != 0u)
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
				local->at_4 = 1u;
			}
		}
		cursor = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)cursor >= 0x14)
			break;
		ecx = ai_group + cursor * 4u + 8u;
		while (MEM32(ecx) == 0u)
		{
			ecx += 4u;
			cursor++;
			if ((int32_t)cursor >= 0x14)
			{
				g_esp = g_esp + 0x20u;
				return;
			}
		}
		AIGroup_cursor(ai_group) = cursor;
		eax = AIGroup_members(ai_group)[(int32_t)cursor];
	} while (eax != 0u);
	g_esp = g_esp + 0x20u;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	uint32_t at_4;
} AIGroupAssignRolesSecondary_Locals;

/* Gives the members of a group of mode 2 their roles: a role of 2 to 7 is kept, the first member leads
   (1) and the others without one get 7. */
void AIGroupAssignRolesSecondary(uint32_t group)
{
	AIGroupAssignRolesSecondary_Locals *local = NULL;
	bool L_09D8E5 = false, leave_loop = false;
	uint32_t ai_group = 0, cursor = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, members = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (AIGroupAssignRolesSecondary_Locals *)XBOX_PTR(frame);
	ai_group = group;
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	cursor = 0u;
	x86_rep_stos32(frame, 0u, 8u);
	members = ai_group + 8u;
	ecx = members;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			esi = AIGroup_members(ai_group)[(int32_t)cursor];
			break;
		}
		ecx += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			esi = 0u;
			break;
		}
	}
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor < 0x14)
	{
		ecx = ai_group + cursor * 4u + 8u;
		do
		{
			if (MEM32(ecx) != 0u)
			{
				AIGroup_cursor(ai_group) = cursor;
				eax = AIGroup_members(ai_group)[(int32_t)cursor];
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
							eax = frame + ecx * 4u;
							MEM32(eax) = MEM32(eax) + 1u;
						}
						cursor = AIGroup_cursor(ai_group) + 1u;
						if ((int32_t)cursor >= 0x14)
						{
							leave_loop = true;
							break;
						}
						ecx = ai_group + cursor * 4u + 8u;
						do
						{
							if (MEM32(ecx) != 0u)
							{
								AIGroup_cursor(ai_group) = cursor;
								eax = AIGroup_members(ai_group)[(int32_t)cursor];
								if (eax == 0u)
									break;
								L_09D8E5 = true;
							}
							if (L_09D8E5)
								break;
							ecx += 4u;
							cursor++;
						} while ((int32_t)cursor < 0x14);
					} while (L_09D8E5);
					if (leave_loop)
						break;
					break;
				}
				break;
			}
			ecx += 4u;
			cursor++;
		} while ((int32_t)cursor < 0x14);
	}
	ebx = local->at_4;
	MEM32(esi + 0x2A8u) = 1u;
	cursor = 0u;
	ecx = members;
	ebx++;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			break;
		}
		ecx += 4u;
		cursor++;
	} while ((int32_t)cursor < 0x14);
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	ecx = ai_group + cursor * 4u + 8u;
	while (MEM32(ecx) == 0u)
	{
		ecx += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
	}
	AIGroup_cursor(ai_group) = cursor;
	eax = AIGroup_members(ai_group)[(int32_t)cursor];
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
		cursor = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)cursor >= 0x14)
			break;
		ecx = ai_group + cursor * 4u + 8u;
		while (MEM32(ecx) == 0u)
		{
			ecx += 4u;
			cursor++;
			if ((int32_t)cursor >= 0x14)
			{
				g_esp = g_esp + 0x20u;
				return;
			}
		}
		AIGroup_cursor(ai_group) = cursor;
		eax = AIGroup_members(ai_group)[(int32_t)cursor];
	} while (eax != 0u);
	g_esp = g_esp + 0x20u;
}

/* The followers' role handler: runs the member's unscheduled rules and delivers its due timed events. */
uint32_t AIGroupMemberRunRules(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		entity_ai = member;
		AIGroup_cursor(ai_group) = 0;
		if (entity_ai == 0u)
			return ai_group;
		owner = EntityAI_owner(entity_ai);
		if (owner != GameObjectLastHandle)
			GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		else
			entity = GameObjectLastObject;
		AIRunUnscheduledRules(entity_ai, entity);
		ai_group = EntityAI_pool_index(entity_ai);
		ai_group = TimedEventsDeliverDueTo(ai_group, EntityAI_owner(entity_ai), ai_group);
	}
	return ai_group;
}

/* Takes a free record of AIGroups for the AI, reset and in use, as its group; says whether there was
   one. */
void AIGroupAllocate(uint32_t ai)
{
	uint32_t ai_group_in_use_ptr = 0, entity_ai = 0, esi = 0, group = 0;

	esi = 0u;
	ai_group_in_use_ptr = AIGroup_in_use_VA(AIGroups_VA);
	do
	{
		if (MEM32(ai_group_in_use_ptr) == 0u)
		{
			entity_ai = ai;
			if (entity_ai == 0u || (int32_t)esi < 0 || (int32_t)esi >= 0x26)
				return;
			esi = esi * 0xB0u;
			group = esi + AIGroups_VA;
			EntityAI_group(entity_ai) = group;
			AIGroupReset(group);
			MEM32(esi + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
			return;
		}
		esi++;
		ai_group_in_use_ptr += 0xB0u;
	} while ((int32_t)ai_group_in_use_ptr < 0x274F7C);
	esi = 0xFFFFFFFFu;
	entity_ai = ai;
	if (entity_ai == 0u || (int32_t)esi < 0 || (int32_t)esi >= 0x26)
		return;
	esi = esi * 0xB0u;
	group = esi + AIGroups_VA;
	EntityAI_group(entity_ai) = group;
	AIGroupReset(group);
	MEM32(esi + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
}

/* Compares the floats at two pointers for crt_qsort: -1, 0 or 1. */
uint32_t FloatCompare(uint32_t first, uint32_t second)
{
	uint32_t first_2 = 0, second_2 = 0;

	first_2 = first;
	if (first_2 == 0u)
		return 0u;
	second_2 = second;
	if (second_2 == 0u || FLOAT_AT(first_2) == FLOAT_AT(second_2))
		return 0u;
	if (FLOAT_AT(first_2) < FLOAT_AT(second_2))
		return 0xFFFFFFFFu;
	if (!(FLOAT_AT(first_2) > FLOAT_AT(second_2)))
		return 0u;
	return 1u;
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
		AIGroup_place_function(ai_group) = AIGroupPlaceWedge_VA;
		return;
	case 2:
		AIGroup_formation(ai_group) = 3;
		AIGroup_place_function(ai_group) = AIGroupPlaceColumn_VA;
		return;
	case 3:
		AIGroup_formation(ai_group) = 4;
		AIGroup_place_function(ai_group) = AIGroupPlaceBlock_VA;
		return;
	case 5:
		AIGroup_formation(ai_group) = 6;
		AIGroup_place_function(ai_group) = AIGroupPlaceInvertedWedge_VA;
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
	cursor = 0u;
	edx = ai_group + 8u;
	do
	{
		if (MEM32(edx) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			break;
		}
		cursor++;
		edx += 4u;
	} while ((int32_t)cursor < 0x14);
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
		return;
	edx = ai_group + cursor * 4u + 8u;
	while (MEM32(edx) == 0u)
	{
		cursor++;
		edx += 4u;
		if ((int32_t)cursor >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group) = cursor;
	eax = AIGroup_members(ai_group)[(int32_t)cursor];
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
				AIGroup_members(ai_group)[(int32_t)cursor] = 0u;
				AIGroup_count(ai_group)--;
			}
		}
		cursor = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)cursor >= 0x14)
			break;
		edx = ai_group + cursor * 4u + 8u;
		while (MEM32(edx) == 0u)
		{
			cursor++;
			edx += 4u;
			if ((int32_t)cursor >= 0x14)
				return;
		}
		AIGroup_cursor(ai_group) = cursor;
		eax = AIGroup_members(ai_group)[(int32_t)cursor];
	} while (eax != 0u);
}

/* Takes each follower of the group out and puts it back, so that they fill the lowest slots; AIGroupJoin
   calls it before adding another. */
void AIGroupRebuild(uint32_t member, uint32_t group)
{
	uint32_t ai_group = 0, cursor = 0, ebp = 0, edi = 0;

	if (member != 0u)
	{
		ai_group = group;
		if (ai_group != 0u)
		{
			cursor = 1u;
			if (AIGroup_count(ai_group) <= 1)
				return;
			ebp = ai_group + 0xCu;
			do
			{
				if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
				{
					AIGroup_cursor(ai_group) = cursor;
					edi = MEM32(ebp);
					if (edi != 0u)
					{
						AIGroupRemoveMember(ai_group, edi);
						AIGroupJoin(ai_group, edi);
					}
				}
				ebp += 4u;
				cursor++;
			} while ((int32_t)cursor < AIGroup_count(ai_group));
		}
	}
}

/* Empties the AI's group, gives its record back and leaves the AI without one. */
uint32_t AIGroupDestroy(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_group(entity_ai);
		if (eax != 0u)
		{
			AIGroupClear(eax, eax);
			eax = EntityAI_group(entity_ai);
			if (eax != 0u)
			{
				eax = AIGroupReset(eax);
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
	uint32_t added = 0, ai_group_2 = 0, entity_ai = 0, group_3 = 0;

	entity_ai = member;
	if (entity_ai == 0u)
		return;
	ai_group_2 = ai_group;
	AIGroupRebuild(entity_ai, ai_group_2);
	added = AIGroupAddMember(ai_group_2, entity_ai);
	group_3 = EntityAI_group(entity_ai);
	if (added != 0u && group_3 != 0u)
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
	uint32_t ai_group = 0, ai_group_3 = 0, alive = 0, cursor = 0, cursor_2 = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, i = 0, i_2 = 0, i_3 = 0, ignored = 0, ignored_2 = 0, object = 0, place_function = 0, role_handler_index = 0, state = 0, state_category = 0, target_handle = 0;
	uint32_t saved_ebp = 0, saved_eax_2 = 0, saved_eax = 0, group_record_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	group_record_2 = group_record;
	ai_group = group_record;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u)
		return;
	cursor = 0u;
	ecx = ai_group + 8u;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			eax = AIGroup_members(ai_group)[(int32_t)cursor];
			break;
		}
		ecx += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			eax = 0u;
			break;
		}
	}
	saved_eax = eax;
	state_category = AIGetStateCategory(eax);
	if (state_category != 2u)
	{
		i_3 = 1u;
		edi = ai_group + 0xCu;
		do
		{
			esi = MEM32(edi);
			if (esi != 0u)
			{
				state_category = AIGetStateCategory(esi);
				if (state_category == 2u || MEM32(esi + 0xBCu) != 0u)
				{
					ObjectHandleIsAlive(MEM32(esi + 0xBCu), &alive, &ignored, &ignored_2);
					if (alive == 0u)
						break;
					esi = MEM32(esi + 0xBCu);
					if (esi == 0u)
						break;
					target_handle = esi;
					esi = saved_eax;
					AISetTarget(esi, target_handle);
					AIRequestState(alive, esi, 3u);
					break;
				}
			}
			edi += 4u;
			i_3++;
		} while ((int32_t)i_3 < 0x14);
	}
	i_2 = 1u;
	eax = ai_group + 0xCu;
	esi = 0x80000u;
	for (;;)
	{
		ecx = MEM32(eax);
		if (ecx == 0u || (MEM32(ecx + 4u) & esi) == 0u)
		{
			eax += 4u;
			i_2++;
			if ((int32_t)i_2 < 0x14)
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
		role_handler_index = MEM32(ebp + 0x2A8u);
		if ((int32_t)role_handler_index > 0 && (int32_t)role_handler_index < 8)
		{
			eax = AIGroup_role_handlers(ai_group)[(int32_t)role_handler_index];
			if (eax != 0u)
			{
				x86_icall(eax, 0x0009DE54u, 0x0009DE56u, 2, ai_group, ebp);
				eax = MEM32(ebp + 0x44u);
				if (eax != GameObjectLastHandle)
					GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				AIAnswerStateRequest(ebp, eax);
			}
		}
	}
	AIGroupSetMemberTargets(ai_group);
	esi = ai_group + 0xCu;
	edi = 0x13u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
			AIGroupCopyLeaderState(ai_group, eax);
		t1 = edi;
		edi = t1 - 1u;
		esi += 4u;
	} while (t1 != 1u);
	state = AIGroup_state(ai_group);
	if (state != 1u)
	{
		if (state == 2u)
		{
			cursor = 1u;
			if (AIGroup_count(ai_group) > 1)
			{
				edx = ai_group + 0xCu;
				do
				{
					if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
					{
						AIGroup_cursor(ai_group) = cursor;
						ecx = MEM32(edx);
						if (ecx != 0u)
							MEM32(ecx + 4u) = MEM32(ecx + 4u) & ~1u;
					}
					edx += 4u;
					cursor++;
				} while ((int32_t)cursor < AIGroup_count(ai_group));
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
						GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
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
						AIGroupSpreadMembers(ai_group);
						esi = ai_group + 0xCu;
						edi = 0x13u;
						do
						{
							eax = MEM32(esi);
							if (eax != 0u && (MEM8(eax + 4u) & 0x10u) == 0u)
							{
								eax = MEM32(eax + 0x44u);
								if (eax != GameObjectLastHandle)
									GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
								else
									eax = GameObjectLastObject;
								ecx = MEM32(esi);
								EntityStartMoveToPoint(MEM32(ecx + 0x44u), eax, ecx + 0x58u, 0x3F800000u, 0x40800000u);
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
									GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
								else
									eax = GameObjectLastObject;
								if (MEM32(eax + 0xA0u) != 0u)
								{
									eax = MEM32(MEM32(esi) + 0x44u);
									if (eax != GameObjectLastHandle)
										GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
									AIActionStop(eax, MEM32(esi));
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
					ai_group_3 = group_record_2;
					eax = ai_group_3 + 0xCu;
					i = 1u;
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
								x86_icall(place_function, 0x0009E02Eu, 0x0009E030u, 3, ai_group_3, i, ebp);
								ebp++;
								saved_ebp = ebp;
								if ((MEM8(esi + 4u) & 0x10u) == 0u)
								{
									eax = MEM32(esi + 0x44u);
									if (eax != GameObjectLastHandle)
									{
										GameObjectFromHandle(eax, &object, &ignored, &ignored_2);
										ebp = object;
									}
									else
										ebp = GameObjectLastObject;
									eax = MEM32(esi + 0x18u);
									ecx = MEM32(esi + 0x44u);
									MEM32(esi + 0x1Cu) = MEM32(esi + 0x1Cu) | 0x10u;
									edi = esi + 0x58u;
									MEM32(esi + 0x18u) = eax | 0x1078u;
									EntityReplaceTurnSteering(eax, ecx, ebp, edi, 1u);
									EntityReplaceFollowAtOffsetSteering(MEM32(esi + 0x44u), ebp, MEM32(saved_eax + 0x44u), edi);
									ebp = saved_ebp;
									ai_group_3 = group_record_2;
								}
							}
						}
						eax = saved_eax_2 + 4u;
						i++;
						saved_eax_2 = eax;
					} while ((int32_t)i < 0x14);
					ai_group = group_record_2;
					break;
				case 4:
					break;
				}
			}
		}
	}
	cursor_2 = 1u;
	if (AIGroup_count(ai_group) <= 1)
		return;
	ebp = ai_group + 0xCu;
	do
	{
		if ((int32_t)cursor_2 >= 0 && (int32_t)cursor_2 < 0x14)
		{
			AIGroup_cursor(ai_group) = cursor_2;
			esi = MEM32(ebp);
			if (esi != 0u && (uint32_t)AIGroup_mode(ai_group) != 0u)
			{
				role_handler_index = MEM32(esi + 0x2A8u);
				if ((int32_t)role_handler_index > 0 && (int32_t)role_handler_index < 8)
				{
					eax = AIGroup_role_handlers(ai_group)[(int32_t)role_handler_index];
					if (eax != 0u)
					{
						x86_icall(eax, 0x0009E138u, 0x0009E13Au, 2, ai_group, esi);
						eax = MEM32(esi + 0x44u);
						if (eax != GameObjectLastHandle)
							GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
						else
							eax = GameObjectLastObject;
						AIAnswerStateRequest(esi, eax);
					}
				}
			}
		}
		ebp += 4u;
		cursor_2++;
	} while ((int32_t)cursor_2 < AIGroup_count(ai_group));
}

/* Whether the AI's group record shows it following another group that is still in formation, so that it
   does not act on its own. */
uint32_t AIIsHeldByGroup(uint32_t group)
{
	uint32_t zero = 0;
	uint32_t ai_group = 0, parent = 0;

	ai_group = group;
	if (ai_group != 0u && (uint32_t)AIGroup_mode(ai_group) != 0u)
	{
		parent = AIGroup_parent(ai_group);
		if (parent == 0u || (uint32_t)AIGroup_state(parent) != 2u)
		{
			zero = (uint32_t)AIGroup_leads(ai_group) == 0u;
			return zero;
		}
	}
	return 0u;
}

/* Reorders the group's slots by each member's distance from the one in the first slot, the empty ones
   last. */
uint32_t AIGroupSortNearestFirst(uint32_t edi, uint32_t group)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, frame = 0, group_2 = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_ebp = 0, saved_edi = 0, group_3 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x108u;
	frame = g_esp;
	group_3 = group;
	group_2 = group;
	i = 0u;
	if (group_2 == 0u)
	{
		g_esp = g_esp + 0x108u;
		return edi;
	}
	eax = frame + 0x18u;
	ecx = 0x14u;
	do
	{
		if (eax != i)
		{
			MEM32(eax + 4u) = i;
			MEM32(eax) = i;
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
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	EntityCopyPosition(eax, frame + 0xCu);
	do
	{
		ebx = MEM32(ebp);
		MEM32(frame + 0x1Cu + i * 8u) = i;
		if (ebx != 0u)
		{
			eax = MEM32(edi_2 + 0x44u);
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			EntityCopyPosition(eax, frame);
			ebx = frame;
			ecx = frame + 0xCu;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(frame + 0x18u + i * 8u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		}
		else
			MEM32(frame + 0x18u + i * 8u) = 0x501502F9u;
		i++;
		ebp += 4u;
	} while ((int32_t)i < 0x14);
	x86_call(crt_qsort, 0x0009E348u, 4, frame + 0x18u, 0x14u, 8u, FloatCompare_VA);
	i_2 = 0u;
	do
	{
		MEM32(frame + 0xB8u + i_2 * 4u) = MEM32(group_3 + MEM32(frame + 0x1Cu + i_2 * 8u) * 4u + 8u);
		i_2++;
	} while ((int32_t)i_2 < 0x14);
	x86_rep_movs32(saved_ebp, frame + 0xB8u, 0x14u);
	edi = saved_edi;
	g_esp = g_esp + 0x108u;
	return edi;
}

/* Meant to give the slot of the member nearest to the one in slot member; it measures that one against
   itself every time and so always gives 0, the leader's slot. */
uint32_t AIGroupFindNearestMember(uint32_t group, uint32_t reference_index)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, group_2 = 0, ignored = 0, ignored_2 = 0, reference_index_2 = 0;
	uint32_t stack = 0, stack_28 = 0, stack_200000 = 0;
	float stack_2C = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	group_2 = group;
	eax = 0xFFFFFFFFu;
	stack_28 = 0x501502F9u;
	stack = 0xFFFFFFFFu;
	if (group_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return eax;
	}
	reference_index_2 = reference_index;
	eax = MEM32(MEM32(group_2 + reference_index_2 * 4u + 8u) + 0x44u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	EntityCopyPosition(eax, frame + 0xCu);
	stack_200000 = 0u;
	do
	{
		if ((int32_t)reference_index_2 >= 0 && (int32_t)reference_index_2 < 0x14)
		{
			MEM32(group_2 + 0x58u) = reference_index_2;
			esi = MEM32(group_2 + reference_index_2 * 4u + 8u);
			if (esi != 0u)
			{
				eax = MEM32(esi + 0x44u);
				if (eax != GameObjectLastHandle)
					GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				EntityCopyPosition(eax, frame);
				ebx = frame;
				ecx = frame + 0xCu;
				f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				stack_2C = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
				if (stack_2C < x87_float(stack_28))
				{
					stack_28 = float_to_bits(stack_2C);
					stack = stack_200000;
				}
			}
		}
		eax = stack_200000 + 1u;
		stack_200000 = eax;
	} while ((int32_t)eax < 0x14);
	eax = stack;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* For a group that takes in the AIs near it: drops the members that died, are of another kind or are
   beyond radius, takes in unheld AIs of the same side and kind within spacing, up to the leader's
   group_limit (ten at most), and gives out roles again. */
void AIGroupRefreshNearby(uint32_t group)
{
	bool L_09E5C2 = false, leave_loop = false;
	uint32_t ai_group = 0, alive = 0, assign_roles = 0, count = 0, cursor = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi = 0, frame = 0, group_2 = 0, group_limit = 0, group_limit_2 = 0, held = 0, i = 0, ignored = 0, ignored_2 = 0, object = 0, owner = 0;
	uint32_t saved_ebp = 0, side = 0, entity_ai_5 = 0, i_2 = 0, entity_5 = 0;
	double distance = 0, f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	ai_group = group;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u || AIGroup_count(ai_group) <= 0)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	entity_ai = AIGroupGetFirstMember(ai_group);
	entity_ai_2 = entity_ai;
	owner = EntityAI_owner(entity_ai_2);
	entity_ai_5 = entity_ai_2;
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	EntityCopyPosition(entity_3, frame + 0xCu);
	ebp = MEM32(EntitySpec_walks(Entity_spec(entity_3)));
	saved_ebp = ebp;
	side = Entity_side(entity_3);
	entity_ai = AIGroupGetNextMember(ai_group);
	esi = entity_ai;
	if (esi != 0u)
	{
		for (;;)
		{
			leave_loop = false;
			do
			{
				L_09E5C2 = false;
				eax = MEM32(esi + 0x44u);
				if (eax != GameObjectLastHandle)
				{
					GameObjectFromHandle(eax, &object, &ignored, &ignored_2);
					ebx = object;
				}
				else
					ebx = GameObjectLastObject;
				ObjectHandleIsAlive(MEM32(esi + 0x44u), &alive, &ignored, &ignored_2);
				if (alive != 0u)
				{
					if (MEM32(MEM32(MEM32(ebx) + 0xE8u)) != ebp)
						AIGroupRemoveMember(ai_group, esi);
					else
					{
						EntityCopyPosition(ebx, frame);
						ebx = frame + 0xCu;
						ecx = frame;
						f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
						f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
						f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
						if ((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) >= (double)AIGroup_radius(ai_group))
							AIGroupRemoveMember(ai_group, esi);
					}
				}
				else
				{
					cursor = AIGroup_cursor(ai_group);
					if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
					{
						AIGroup_members(ai_group)[(int32_t)cursor] = 0u;
						AIGroup_count(ai_group)--;
					}
				}
				cursor = AIGroup_cursor(ai_group) + 1u;
				if ((int32_t)cursor >= 0x14)
				{
					leave_loop = true;
					break;
				}
				ecx = ai_group + cursor * 4u + 8u;
				do
				{
					if (MEM32(ecx) != 0u)
					{
						AIGroup_cursor(ai_group) = cursor;
						esi = AIGroup_members(ai_group)[(int32_t)cursor];
						if (esi == 0u)
							break;
						L_09E5C2 = true;
					}
					if (L_09E5C2)
						break;
					cursor++;
					ecx += 4u;
				} while ((int32_t)cursor < 0x14);
			} while (L_09E5C2);
			if (leave_loop)
				break;
			break;
		}
	}
	i = 0u;
	i_2 = 0u;
	do
	{
		if (EntityAICount <= (int32_t)i)
			break;
		count = AIGroup_count(ai_group);
		if ((int32_t)count >= 0xA)
			break;
		entity_ai_2 = entity_ai_5;
		group_limit = EntityAI_group_limit(entity_ai_2);
		if ((int32_t)group_limit >= 0xA)
			group_limit = 0xAu;
		if ((int32_t)group_limit <= (int32_t)count)
			break;
		EntityAIPoolGet(EntityAIs_VA, i, &entity_ai, &ignored);
		entity_ai_3 = entity_ai;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			entity_5 = entity;
			if (entity != 0u)
			{
				ObjectHandleIsAlive(EntityAI_owner(entity_ai_3), &alive, &ignored, &ignored_2);
				if (alive != 0u && (uint32_t)EntityAI_pool_index(entity_ai_3) != (uint32_t)EntityAI_pool_index(entity_ai_2))
				{
					group_limit_2 = EntityAI_group_limit(entity_ai_2);
					if (EntityAI_group_limit(entity_ai_3) < (int32_t)group_limit_2)
					{
						group_2 = EntityAI_group(entity_ai_3);
						held = AIIsHeldByGroup(group_2);
						if (held == 0u)
						{
							entity_2 = entity_5;
							if (side == (uint32_t)Entity_side(entity_2) && saved_ebp == MEM32(EntitySpec_walks(Entity_spec(entity_2))) && (uint32_t)AIGroup_leads(group_2) != 0u)
							{
								group_limit = group_limit_2;
								if ((int32_t)group_limit_2 >= 0xA)
									group_limit = 0xAu;
								if ((int32_t)((uint32_t)AIGroup_count(group_2) + AIGroup_count(ai_group)) <= (int32_t)group_limit)
								{
									EntityCopyPosition(entity_2, frame);
									distance = VectorDistance(frame + 0xCu, frame);
									if (distance < (double)AIGroup_spacing(ai_group))
										AIGroupJoin(ai_group, entity_ai_3);
								}
							}
						}
						i = i_2;
					}
				}
			}
		}
		i++;
		i_2 = i;
	} while ((int32_t)i < 0x14);
	assign_roles = AIGroup_assign_roles(ai_group);
	if (assign_roles != 0u)
		x86_icall(assign_roles, 0x0009E7FDu, 0x0009E7FFu, 1, ai_group);
	g_esp = g_esp + 0x18u;
}

/* For a group made by group_id: drops the members with another one, takes in the unheld AIs of the
   leader's side that have it, up to group_limit (ten at most), and gives out roles again. */
void AIGroupRefreshByGroupId(uint32_t group)
{
	bool L_09E880 = false, leave_loop = false;
	uint32_t ai_group = 0, alive = 0, assign_roles = 0, count = 0, cursor = 0, eax = 0, ebp = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi = 0, group_2 = 0, group_limit = 0, group_limit_2 = 0, held = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	uint32_t side = 0, stack = 0, entity_ai_5 = 0;

	ai_group = group;
	ebp = 0u;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == ebp || AIGroup_count(ai_group) <= (int32_t)ebp)
		return;
	entity_ai = AIGroupGetFirstMember(ai_group);
	entity_ai_2 = entity_ai;
	owner = EntityAI_owner(entity_ai_2);
	entity_ai_5 = entity_ai_2;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity_2, &ignored, &ignored_2);
	else
		entity_2 = GameObjectLastObject;
	side = Entity_side(entity_2);
	entity_ai = AIGroupGetNextMember(ai_group);
	esi = entity_ai;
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
					GameObjectFromHandle(eax, &ignored_3, &ignored, &ignored_2);
				ObjectHandleIsAlive(MEM32(esi + 0x44u), &alive, &ignored, &ignored_2);
				if (alive == 0u)
				{
					cursor = AIGroup_cursor(ai_group);
					if ((int32_t)ebp <= (int32_t)cursor && (int32_t)cursor < 0x14)
					{
						AIGroup_members(ai_group)[(int32_t)cursor] = ebp;
						AIGroup_count(ai_group)--;
					}
				}
				if (MEM32(esi + 0x2E4u) != (uint32_t)EntityAI_group_id(entity_ai_2))
					AIGroupRemoveMember(ai_group, esi);
				cursor = AIGroup_cursor(ai_group) + 1u;
				if ((int32_t)cursor >= 0x14)
				{
					leave_loop = true;
					break;
				}
				ecx = ai_group + cursor * 4u + 8u;
				do
				{
					if (MEM32(ecx) != ebp)
					{
						AIGroup_cursor(ai_group) = cursor;
						esi = AIGroup_members(ai_group)[(int32_t)cursor];
						if (esi == ebp)
							break;
						L_09E880 = true;
					}
					if (L_09E880)
						break;
					ecx += 4u;
					cursor++;
				} while ((int32_t)cursor < 0x14);
			} while (L_09E880);
			if (leave_loop)
				break;
			break;
		}
	}
	edx = 0u;
	stack = 0u;
	do
	{
		if (EntityAICount <= (int32_t)edx)
			break;
		count = AIGroup_count(ai_group);
		if ((int32_t)count >= 0xA)
			break;
		group_limit = EntityAI_group_limit(entity_ai_2);
		if ((int32_t)group_limit >= 0xA)
			group_limit = 0xAu;
		if ((int32_t)group_limit <= (int32_t)count)
			break;
		EntityAIPoolGet(EntityAIs_VA, edx, &entity_ai, &ignored);
		entity_ai_3 = entity_ai;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
			{
				GameObjectFromHandle(owner, &entity_2, &ignored, &ignored_2);
				entity = entity_2;
			}
			else
				entity = GameObjectLastObject;
			if (entity != 0u)
			{
				ObjectHandleIsAlive(EntityAI_owner(entity_ai_3), &alive, &ignored, &ignored_2);
				if (alive != 0u && (uint32_t)EntityAI_pool_index(entity_ai_3) != (uint32_t)EntityAI_pool_index(entity_ai_2))
				{
					group_limit_2 = EntityAI_group_limit(entity_ai_2);
					if (EntityAI_group_limit(entity_ai_3) < (int32_t)group_limit_2 && side == (uint32_t)Entity_side(entity))
					{
						group_2 = EntityAI_group(entity_ai_3);
						held = AIIsHeldByGroup(group_2);
						if (held == 0u)
						{
							if ((int32_t)group_limit_2 >= 0xA)
								group_limit_2 = 0xAu;
							if ((int32_t)((uint32_t)AIGroup_count(group_2) + AIGroup_count(ai_group)) <= (int32_t)group_limit_2 && (uint32_t)EntityAI_group_id(entity_ai_3) == MEM32(entity_ai_5 + 0x2E4u))
								AIGroupJoin(ai_group, entity_ai_3);
						}
					}
					entity_ai_2 = entity_ai_5;
				}
			}
		}
		edx = stack + 1u;
		stack = edx;
	} while ((int32_t)edx < 0x14);
	assign_roles = AIGroup_assign_roles(ai_group);
	if (assign_roles != 0u)
		x86_icall(assign_roles, 0x0009E9F6u, 0x0009E9F8u, 1, ai_group);
}

/* Renews a leader's members, unless held by another group: by nearness when its group_refresh is 0, by
   group_id when 1. */
void AIGroupRefresh(uint32_t group)
{
	uint32_t ai_group = 0, entity_ai = 0, group_refresh = 0, held = 0;

	ai_group = group;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u || AIGroup_count(ai_group) <= 0)
		return;
	held = AIIsHeldByGroup(ai_group);
	if (held != 0u)
		return;
	entity_ai = AIGroupGetFirstMember(ai_group);
	group_refresh = EntityAI_group_refresh(entity_ai);
	if (group_refresh == 0u)
	{
		AIGroupRefreshNearby(ai_group);
		return;
	}
	if (group_refresh != 1u)
		return;
	AIGroupRefreshByGroupId(ai_group);
}

/* Sets a group up in mode 1 around the AI: handlers for roles 1, 3 and 6, the AI joined as leader and
   free to ask for states, roles given out. */
void AIGroupInitPrimary(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, entity_ai = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		entity_ai = member;
		AIGroup_role_handlers(ai_group)[1] = AIGroupRunLeader_VA;
		AIGroup_role_handlers(ai_group)[3] = AIGroupMemberRunRules_VA;
		AIGroup_role_handlers(ai_group)[6] = AIGroupMemberRunRules_VA;
		AIGroup_assign_roles(ai_group) = AIGroupAssignRoles_VA;
		AIGroup_mode(ai_group) = 1;
		AIGroupJoin(ai_group, entity_ai);
		EntityAI_state_flags(entity_ai) &= ~0x80u;
		AIGroupAssignRoles(ai_group);
	}
}

/* Sets a group up in mode 2 around the AI: handlers for roles 1 and 7, the AI joined as leader and free
   to ask for states, roles given out. */
void AIGroupInitSecondary(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, entity_ai = 0;

	ai_group = group;
	if (ai_group != 0u)
	{
		entity_ai = member;
		AIGroup_role_handlers(ai_group)[1] = AIGroupRunLeader_VA;
		AIGroup_role_handlers(ai_group)[7] = AIGroupMemberRunRules_VA;
		AIGroup_assign_roles(ai_group) = AIGroupAssignRolesSecondary_VA;
		AIGroup_mode(ai_group) = 2;
		AIGroupJoin(ai_group, entity_ai);
		EntityAI_state_flags(entity_ai) &= ~0x80u;
		AIGroupAssignRolesSecondary(ai_group);
	}
}

/* Gives the AI a group record and, when its group_mode is 1 or 2, sets the group up for that mode with
   its formation and group_spacing. */
void AIGroupCreate(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0, group = 0;
	uint32_t t1 = 0;
	double spacing = 0;

	entity_ai = ai;
	AIGroupAllocate(entity_ai);
	group = EntityAI_group(entity_ai);
	if (group == 0u)
		return;
	t1 = EntityAI_group_mode(entity_ai);
	eax = t1 - 1u;
	if (t1 == 1u)
		AIGroupInitPrimary(group, entity_ai);
	else
	{
		if (eax != 1u)
			return;
		AIGroupInitSecondary(group, entity_ai);
	}
	AIGroupSetFormation(group, entity_ai);
	if (AIGroup_count(group) >= 1)
	{
		spacing = (double)(int32_t)EntityAI_group_spacing(entity_ai);
		AIGroup_leads(group) = 1;
		AIGroup_spacing(group) = (float)spacing;
	}
	AIGroup_radius(group) = 5e+04;
}

/* Rolls whether an AI that has its target fires: a chance in 100 of 35, 45, 75, 85 or 100 at skills 1 to
   5 (25 otherwise), 10 less on easy and 10 more on hard for an AI of team -1. */
uint32_t AIRollSkillChance(uint32_t ai)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, edx = 0, entity_ai = 0, esi = 0, random_number = 0;
	uint32_t t1 = 0, t2 = 0;

	entity_ai = ai;
	esi = 0u;
	if (entity_ai == 0u)
		return 0u;
	random_number = vcRandom();
	edx = x86_urem64(0u, random_number, 0x64u);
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
		return negative ^ overflow;
	}
	switch (eax)
	{
	case 0:
		esi += 0x23u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		return negative ^ overflow;
	case 1:
		esi += 0x2Du;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		return negative ^ overflow;
	case 2:
		esi += 0x4Bu;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		return negative ^ overflow;
	case 3:
		esi += 0x55u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		return negative ^ overflow;
	case 4:
		esi += 0x64u;
		overflow = x86_overflow_sub32(edx, esi, 0u);
		negative = (edx - esi) >> 31;
		return negative ^ overflow;
	}
	unreachable();
}

/* A random wait in ms by the AI's skill, shorter the higher it is: 1500 to 2699 at skill 1, 800 to 1599,
   400 to 799, 200 to 399, 50 to 149 at skill 5, 400 to 799 otherwise; 1 without an AI. */
double AIRandomDelayBySkill(uint32_t ai)
{
	uint32_t eax = 0, edx = 0, entity_ai = 0, random_number = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		f0 = 1.0;
		return f0;
	}
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x190u) + 0x190u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	}
	switch (eax)
	{
	case 0:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x4B0u) + 0x5DCu;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 1:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x320u) + 0x320u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 2:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x190u) + 0x190u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 3:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0xC8u) + 0xC8u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 4:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x64u) + 0x32u;
		f0 = (double)(int32_t)edx;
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
	uint32_t eax = 0, edx = 0, entity_ai = 0, random_number = 0;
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
		f0 = 0.0f;
		return f0;
	}
	switch (eax)
	{
	case 0:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x5DCu) + 0xDACu;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 1:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x320u) + 0xBB8u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 2:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x320u) + 0x960u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 3:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x320u) + 0x708u;
		f0 = (double)(int32_t)edx;
		if ((int32_t)edx >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 4:
		random_number = vcRandom();
		edx = x86_urem64(0u, random_number, 0x190u) + 0x4B0u;
		f0 = (double)(int32_t)edx;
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
		return 2u;
	switch (eax)
	{
	case 0:
	case 1:
		return 1u;
	case 3:
		return 4u;
	case 4:
		return 0x186A0u;
	case 2:
		return 2u;
	}
	unreachable();
}

/* The AI's skill, 0 without an AI. */
uint32_t TypeIndexGet(uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
		return EntityAI_skill(entity_ai);
	return entity_ai;
}

/* Sets the AI's aim_scatter from its skill (AISkillAimScatter: 40, 25, 15, 9 and 0.01 at skills 1 to 5,
   55 otherwise); for team -1, 15 more on easy and 10 less on hard, never below 0. */
void AISetAimScatterFromSkill(uint32_t ai)
{
	uint32_t eax = 0, entity_ai = 0;
	uint32_t t1 = 0;
	float aim_scatter = 0;
	double aim_scatter_2 = 0;

	entity_ai = ai;
	eax = EntityAI_skill(entity_ai) - 1u;
	if (eax > 4u)
	{
		aim_scatter = AimScatterBySkill_unskilled(AISkillAimScatter_VA);
		EntityAI_aim_scatter(entity_ai) = aim_scatter;
	}
	else
	{
		switch (eax)
		{
		case 0:
			EntityAI_aim_scatter(entity_ai) = AimScatterBySkill_skill_1(AISkillAimScatter_VA);
			break;
		case 1:
			aim_scatter = AimScatterBySkill_skill_2(AISkillAimScatter_VA);
			EntityAI_aim_scatter(entity_ai) = aim_scatter;
			if ((uint32_t)EntityAI_team(entity_ai) != 0xFFFFFFFFu)
			{
				if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
					EntityAI_aim_scatter(entity_ai) = 0.0f;
				return;
			}
			t1 = Difficulty;
			eax = t1;
			if (t1 == 0u)
				aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
			else
			{
				if (eax != 2u)
				{
					if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
						EntityAI_aim_scatter(entity_ai) = 0.0f;
					return;
				}
				aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) - 1e+01);
			}
			EntityAI_aim_scatter(entity_ai) = (float)aim_scatter_2;
			if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
				EntityAI_aim_scatter(entity_ai) = 0.0f;
			return;
		case 2:
			EntityAI_aim_scatter(entity_ai) = AimScatterBySkill_skill_3(AISkillAimScatter_VA);
			break;
		case 3:
			aim_scatter = AimScatterBySkill_skill_4(AISkillAimScatter_VA);
			EntityAI_aim_scatter(entity_ai) = aim_scatter;
			if ((uint32_t)EntityAI_team(entity_ai) != 0xFFFFFFFFu)
			{
				if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
					EntityAI_aim_scatter(entity_ai) = 0.0f;
				return;
			}
			t1 = Difficulty;
			eax = t1;
			if (t1 == 0u)
				aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
			else
			{
				if (eax != 2u)
				{
					if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
						EntityAI_aim_scatter(entity_ai) = 0.0f;
					return;
				}
				aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) - 1e+01);
			}
			EntityAI_aim_scatter(entity_ai) = (float)aim_scatter_2;
			if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
				EntityAI_aim_scatter(entity_ai) = 0.0f;
			return;
		case 4:
			EntityAI_aim_scatter(entity_ai) = AimScatterBySkill_skill_5(AISkillAimScatter_VA);
			break;
		}
	}
	if ((uint32_t)EntityAI_team(entity_ai) != 0xFFFFFFFFu)
	{
		if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
			EntityAI_aim_scatter(entity_ai) = 0.0f;
		return;
	}
	t1 = Difficulty;
	eax = t1;
	if (t1 == 0u)
		aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
	else
	{
		if (eax != 2u)
		{
			if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
				EntityAI_aim_scatter(entity_ai) = 0.0f;
			return;
		}
		aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) - 1e+01);
	}
	EntityAI_aim_scatter(entity_ai) = (float)aim_scatter_2;
	if ((double)EntityAI_aim_scatter(entity_ai) < 0.0f)
		EntityAI_aim_scatter(entity_ai) = 0.0f;
}

/* Whether the AI's entity is alert, put in its state_flags bit 0x2000 and handed back (0, and nothing
   put, without an entity or while it stays where it is, state_flags 1): with state_flags 0x4000 and its
   target alive, alert when the target is within the target's own gun range (the target's gun_spec,
   +0xAC, its range at +8 when above 0) or else within the AI's battle_range; for an entity that flies
   (EntitySpec.walks 0) skill 3 is alert too when its target (+0xBC) is outside its view cone
   (EntityViewConeContains), and skills 3 to 5 whenever it has a target. */
uint32_t AIUpdateAlert(uint32_t ai)
{
	uint16_t eax = 0;
	uint32_t alive = 0, ebp = 0, entity = 0, entity_2 = 0, entity_4 = 0, entity_ai = 0, entity_handle = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, in_view = 0, owner = 0, range = 0, skill = 0, state_flags_ptr = 0, target = 0;
	uint32_t state_flags_ptr_2 = 0;
	double distance = 0, t1 = 0;

	entity_ai = ai;
	ebp = 0u;
	if (entity_ai == 0u)
		return 0u;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 != 0u)
	{
		state_flags_ptr = entity_ai + 4u;
		state_flags_ptr_2 = state_flags_ptr;
		eax = (uint16_t)MEM32(state_flags_ptr);
		if ((eax & 1u) != 0u)
			return 0u;
		if (((eax >> 8) & 0x40u) != 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity_2);
			ObjectHandleIsAlive(entity_handle, &alive, &ignored, &ignored_2);
			if (alive != 0u)
			{
				entity_handle = ObjectGetTargetHandle(entity_2);
				if (entity_handle != GameObjectLastHandle)
				{
					entity_handle = ObjectGetTargetHandle(entity_2);
					GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
					entity_4 = entity;
				}
				else
					entity_4 = GameObjectLastObject;
				distance = VectorDistance(entity_4 + 8u, entity_2 + 8u);
				gun_spec = Entity_gun_spec(entity_4);
				if (gun_spec == 0u)
				{
					t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
					eax = (uint16_t)x87_status(distance, t1, 0u);
				}
				else
				{
					range = WeaponSpec_range(gun_spec);
					if (range == 0u || !(FLOAT_AT(range) > 0.0f))
					{
						t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
						eax = (uint16_t)x87_status(distance, t1, 0u);
					}
					else
						eax = (uint16_t)x87_status(distance, FLOAT_AT(range), 0u);
				}
				if (x86_parity_even((eax >> 8) & 0x41u) == 0u)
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
					entity_handle = ObjectGetTargetHandle(entity_2);
					if (entity_handle != 0u)
						ebp = 1u;
				}
				FlagsSetMask(state_flags_ptr_2, 0x2000u, ebp);
				return ebp;
			}
			target = EntityAI_target(entity_ai);
			if (target == 0u)
			{
				entity_handle = ObjectGetTargetHandle(entity_2);
				if (entity_handle != 0u)
					ebp = 1u;
				FlagsSetMask(state_flags_ptr_2, 0x2000u, ebp);
				return ebp;
			}
			in_view = EntityViewConeContains(entity_2, target);
			if (in_view != 0u)
			{
				entity_handle = ObjectGetTargetHandle(entity_2);
				if (entity_handle != 0u)
					ebp = 1u;
				FlagsSetMask(state_flags_ptr_2, 0x2000u, ebp);
				return ebp;
			}
			ebp = 1u;
			entity_handle = ObjectGetTargetHandle(entity_2);
			if (entity_handle != 0u)
				ebp = 1u;
			FlagsSetMask(state_flags_ptr_2, 0x2000u, ebp);
			return ebp;
		}
		FlagsSetMask(state_flags_ptr_2, 0x2000u, ebp);
		return ebp;
	}
	return 0u;
}

/* The fire_on_target of an AI of kind 2: its next step from AIFireStepRows. */
uint32_t AIFireNextStep(uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	return AIFireStepsRunNext(AIFireStepRows_VA, AIFireStepRowCount, entity_ai);
}

/* The answer of an AI of kind 2 to an object that made itself noticed: as EntityEngageTarget, but with
   no check of whether it may take it. */
void EntityAIReactToEventSource(uint32_t ai, uint32_t entity, uint32_t source_handle)
{
	uint32_t alive = 0, eax = 0, ebp = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, hostile = 0, ignored = 0, ignored_2 = 0, in_view = 0, random_number = 0, source_handle_2 = 0;
	uint32_t next_state = 0;

	entity_ai = ai;
	ebp = 0u;
	if (entity_ai == 0u)
		return;
	entity_2 = entity;
	if (entity_2 == 0u)
		return;
	source_handle_2 = source_handle;
	ObjectHandleIsAlive(source_handle_2, &alive, &ignored, &ignored_2);
	if (alive == 0u)
		return;
	if (EntityAI_target(entity_ai) == source_handle_2)
	{
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		in_view = EntityViewConeContains(entity_2, source_handle_2);
		if (in_view != 0u)
			return;
		EntityAI_state_flags(entity_ai) |= 0x80000u;
		return;
	}
	entity_handle = ObjectGetTargetHandle(entity_2);
	if (source_handle_2 == entity_handle)
	{
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		in_view = EntityViewConeContains(entity_2, source_handle_2);
		if (in_view == 0u)
			EntityAI_state_flags(entity_ai) |= 0x80000u;
		return;
	}
	ObjectHandleIsAlive(EntityAI_target(entity_ai), &alive, &ignored, &ignored_2);
	if (alive != 0u)
		ebp = 1u;
	if (source_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(source_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return;
	hostile = SidesAreHostile(Entity_side(entity_2), MEM32(eax + 0x184u));
	if (hostile == 0u)
		return;
	if (ebp != 0u)
	{
		random_number = vcRandom();
		EntityHoldTarget(entity_2, source_handle_2, x86_urem64(0u, random_number, 0x96u) + 0x12Cu);
		in_view = EntityViewConeContains(entity_2, source_handle_2);
	}
	else
	{
		AISetTarget(entity_ai, source_handle_2);
		in_view = EntityViewConeContains(entity_2, source_handle_2);
	}
	if (in_view == 0u)
		EntityAI_state_flags(entity_ai) |= 0x80000u;
	random_number = vcRandom();
	EntityDelayRetarget(entity_2, x86_urem64(0u, random_number, 0x3E8u) + 0x3E8u);
	eax = AIGetState(entity_ai);
	if (eax == 2u)
	{
		next_state = 3u;
		AIRequestState(eax, entity_ai, next_state);
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		return;
	}
	eax = AIGetStateCategory(entity_ai);
	if (eax != 2u)
	{
		next_state = 2u;
		AIRequestState(eax, entity_ai, next_state);
	}
	EntityAI_state_flags(entity_ai) |= 0x4000u;
}

/* Fills AIFireStepRows, the fire steps of the AIs of kind 2: a row that pulls the gun's trigger and one
   that pulls the missiles'. */
void AIFireStepsInit(void)
{
	uint32_t esi = 0;

	esi = AIFireStepRows_VA;
	do
	{
		AIFireStepsRowClear(esi);
		esi += 0x2Cu;
	} while ((int32_t)esi < 0x2734B8);
	AIFireStepRow_callbacks(AIFireStepRows(0))[0] = AIPullGunTriggerEntry_VA;
	AIFireStepRow_count(AIFireStepRows(0)) = 1u;
	AIFireStepRow_callbacks(AIFireStepRows(1))[0] = AIPullMissileTriggerEntry_VA;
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
		EntityAI_reset_behaviour(entity_ai) = AIResetBehaviour_VA;
		EntityAI_change_state(entity_ai) = AIObjectChangeState_VA;
		EntityAI_on_event(entity_ai) = EntityEventDispatch_VA;
		EntityAI_choose_weapon(entity_ai) = AIUpdateWeaponChoice_VA;
		EntityAI_fire_on_target(entity_ai) = AIFireNextStep_VA;
	}
}

/* The fire_on_target of an AI: its next step from AIDataFireStepRows. */
uint32_t AIDataFireNextStep(uint32_t object)
{
	uint32_t entity_ai = 0;

	entity_ai = object;
	return AIFireStepsRunNext(AIDataFireStepRows_VA, AIDataFireStepRowCount, entity_ai);
}

/* Gives the AI its behaviour again: copies AIBehaviours[behaviour] into its instance (AIBehaviourCopy),
   activity 0, no current state, next_state 1 (Idle), and calls its change_state. */
uint32_t AIResetBehaviour(uint32_t ai, uint32_t entity)
{
	uint32_t ai_behaviour = 0, ai_behaviour_3 = 0, behaviour = 0, entity_ai = 0;
	uint32_t entity_2 = 0;

	entity_2 = entity;
	entity_ai = ai;
	if ((uint32_t)EntityAI_behaviour_instance(entity_ai) == 0xFFFFFFFFu)
		return 0u;
	ai_behaviour = AIGetBehaviourInstance(entity_ai);
	ai_behaviour_3 = ai_behaviour;
	behaviour = EntityAI_behaviour(entity_ai);
	if ((int32_t)behaviour >= 0 && (int32_t)behaviour < AIBehaviourCount)
		AIBehaviourCopy(ai_behaviour_3, AIBehaviours(behaviour));
	AIStartActivity(entity_ai, 0u);
	AIBehaviour_current(ai_behaviour_3) = 0u;
	AIBehaviour_next_state(ai_behaviour_3) = 1;
	x86_icall(EntityAI_change_state(entity_ai), 0x000A67D1u, 0x000A67D7u, 2, entity_ai, entity_2);
	return 1u;
}

/* Pulls an AI entity's first trigger (flag 4, and 0x10 in one case) when its gun_ammo covers a shot of
   gun_spec. */
uint32_t AIPullGunTrigger(uint32_t ai)
{
	uint32_t cost = 0, eax = 0, entity = 0, gun_spec = 0, ignored = 0, ignored_2 = 0;
	double gun_ammo = 0, t1 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_owner(eax);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t cost = 0, eax = 0, entity = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, missiles = 0, t1 = 0, t2 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_owner(eax);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t alive = 0, eax = 0, ebp = 0, edi = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, fires = 0, fires_2 = 0, frame = 0, gun_spec = 0, has_position = 0, ignored = 0, ignored_2 = 0, launcher_spec = 0, owner = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double distance = 0, f0 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_ai = ai;
	ebp = 0u;
	stack_20 = 0u;
	stack = 0u;
	stack_1C = 0xFFFFFFFFu;
	stack_14 = 0u;
	stack_18 = 0u;
	if (entity_ai == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0xFFFFFFFFu;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == ebp)
	{
		g_esp = g_esp + 0xCu;
		return 0xFFFFFFFFu;
	}
	if (Entity_gun_spec(entity_2) != ebp)
		stack_14 = 1u;
	if (Entity_launcher_spec(entity_2) != ebp)
		stack_18 = 1u;
	if (stack_14 != ebp || stack_18 != ebp)
	{
		entity_handle = ObjectGetTargetHandle(entity_2);
		entity_handle_3 = entity_handle;
		ObjectHandleIsAlive(entity_handle_3, &alive, &ignored, &ignored_2);
		if (alive == 0u)
		{
			g_esp = g_esp + 0xCu;
			return 0xFFFFFFFFu;
		}
		has_position = ObjectHandleGetPosition(entity_handle_3, frame);
		if (has_position == 0u)
		{
			g_esp = g_esp + 0xCu;
			return 0xFFFFFFFFu;
		}
		distance = VectorDistance(frame, entity_2 + 8u);
		launcher_spec = Entity_launcher_spec(entity_2);
		if (launcher_spec != 0u && distance <= FLOAT_AT(WeaponSpec_range(launcher_spec)) && distance >= FLOAT_AT(WeaponSpec_min_range(launcher_spec)))
			stack_20 = 1u;
		gun_spec = Entity_gun_spec(entity_2);
		if (gun_spec != 0u && distance <= FLOAT_AT(WeaponSpec_range(gun_spec)))
		{
			t1 = FLOAT_AT(WeaponSpec_min_range(gun_spec));
			if (distance >= t1)
				stack = 1u;
		}
		edi = stack_18;
		if (edi == 0u)
			stack_20 = edi;
		fires = AIRollMissileChance(entity_ai);
		fires_2 = fires;
		eax = EntityAI_skill_tier(entity_ai) - 1u;
		if (eax > 3u)
			f0 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.7f);
		else
		{
			switch (eax)
			{
			case 3:
				f0 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.1f);
				break;
			case 0:
				f0 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.9f);
				break;
			case 2:
				f0 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.3f);
				break;
			case 1:
				f0 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.7f);
				if (f0 < (double)Entity_missiles(entity_2))
					ebp = 1u;
				if (edi != 0u && stack_20 != 0u && ebp != 0u && fires_2 != 0u)
				{
					stack_1C = 1u;
					g_esp = g_esp + 0xCu;
					return stack_1C;
				}
				if (stack_14 != 0u && stack != 0u)
				{
					g_esp = g_esp + 0xCu;
					return 0u;
				}
				if (edi == 0u || stack_20 == 0u)
				{
					g_esp = g_esp + 0xCu;
					return stack_1C;
				}
				stack_1C = 1u;
				g_esp = g_esp + 0xCu;
				return stack_1C;
			}
		}
		if (f0 < (double)Entity_missiles(entity_2))
			ebp = 1u;
		if (edi != 0u && stack_20 != 0u && ebp != 0u && fires_2 != 0u)
		{
			stack_1C = 1u;
			g_esp = g_esp + 0xCu;
			return stack_1C;
		}
		if (stack_14 != 0u && stack != 0u)
		{
			g_esp = g_esp + 0xCu;
			return 0u;
		}
		if (edi == 0u || stack_20 == 0u)
		{
			g_esp = g_esp + 0xCu;
			return stack_1C;
		}
		stack_1C = 1u;
		g_esp = g_esp + 0xCu;
		return stack_1C;
	}
	g_esp = g_esp + 0xCu;
	return 0xFFFFFFFFu;
}

/* The AI's on_event, by the event's kind: 2 and 3 a point to go to, 4 an object that made itself noticed
   (EntityEngageTarget), 5 EntityStateEnterOnEvent, 6 a rule's turn and 7 an activity to start, both only
   while still in the state they were queued in, 8 the check of its target. */
uint32_t AIOnEvent(uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t data = 0, eax = 0, entity_2 = 0, entity_ai = 0, state = 0, timed_event = 0;

	timed_event = event;
	if (timed_event == 0u)
		return 0u;
	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
	data = TimedEvent_data(timed_event);
	VectorDistance(entity_2 + 8u, data + 4u);
	eax = EventData_kind(data) - 2u;
	if (eax > 6u)
		return 1u;
	switch (eax)
	{
	case 6:
		AIUpdateTarget(entity_ai, entity_2);
		return 1u;
	case 4:
		state = AIGetState(entity_ai);
		if (EventData_value(data) != state)
			return 1u;
		AIRunRule(state, entity_ai, entity_2, EventData_rule(data));
		return 1u;
	case 3:
		EntityStateEnterOnEvent(entity_ai, EventData_value(data));
		return 1u;
	case 2:
		break;
	case 0:
	case 1:
		EntitySetMoveDestination(entity_ai, data + 0x1Cu);
		return 1u;
	case 5:
		state = AIGetState(entity_ai);
		if (EventData_value(data) == state)
			AIStartActivity(entity_ai, EventData_rule(data));
		return 1u;
	}
	EntityEngageTarget(entity_ai, entity_2, EventData_value(data));
	return 1u;
}

/* Answers a state asked for (state_flags 0x200000, cleared here) for the AI ai: nothing when none is
   asked, when it is the one it is in or when the behaviour has no rules for it; else the state's own
   entry (Idle drops the target and takes the path it had left; Alert from Idle sends the owner 0x3F0,
   and with a target sets bit 0x200 of the owner's +4; Attack on a path leaves it, left_path keeping it,
   and aims at the target with EntityFaceTarget; Search sets the owner's 0x200 with a target), then
   clears the timer and bit 0x2000 of state_flags and AIEnterNextState. */
uint32_t AIChangeState(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, next_state = 0, owner = 0, state = 0, state_flags = 0;
	uint32_t entity_3 = 0;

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
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			entity_2 = eax;
		}
		else
			entity_2 = GameObjectLastObject;
		if ((uint32_t)EntityAI_behaviour_instance(entity_ai) != 0xFFFFFFFFu)
		{
			eax = AIGetBehaviourInstance(entity_ai);
			next_state = AIBehaviour_next_state(eax);
			if (next_state == 0u)
				return eax;
			state = AIBehaviour_state(eax);
			if (state == next_state && AIBehaviour_current(eax) != 0u)
			{
				AIBehaviour_next_state(eax) = 0;
				return eax;
			}
			eax = AIBehaviour_states(eax)[(int32_t)next_state];
			if (eax == 0u || (int32_t)MEM32(eax + 0x80u) <= 0)
				return eax;
			if (next_state > 9u)
			{
				state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
				EntityAI_timer(entity_ai) = 0u;
				EntityAI_state_flags(entity_ai) = state_flags;
				eax = AIEnterNextState(eax, entity_ai, entity_2);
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
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						eax = AIEnterNextState(eax, entity_ai, entity_2);
						return eax;
					}
					eax = EntityAI_left_path(entity_ai);
					if (eax == 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						eax = AIEnterNextState(eax, entity_ai, entity_2);
						return eax;
					}
					eax = AIAssignPath(entity_ai, eax, 1u, 0u);
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					eax = AIEnterNextState(eax, entity_ai, entity_2);
					return eax;
				case 2:
					if (state == 1u)
					{
						owner = EntityAI_owner(entity_ai);
						GameObjectSendMessage(0x3F0u, owner, owner, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2);
					}
					entity_3 = entity_2;
					eax = ObjectGetTargetHandle(entity_3);
					if (eax == 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						eax = AIEnterNextState(eax, entity_ai, entity_2);
						return eax;
					}
					Entity_flags(entity_2) |= 0x200u;
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					eax = AIEnterNextState(eax, entity_ai, entity_2);
					return eax;
				case 3:
					eax = EntityAI_path(entity_ai);
					if (eax == 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						eax = AIEnterNextState(eax, entity_ai, entity_2);
						return eax;
					}
					eax = NodeGetOwnPart(eax);
					if (eax == 0u || (MEM8(eax + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						eax = AIEnterNextState(eax, entity_ai, entity_2);
						return eax;
					}
					EntityAI_left_path(entity_ai) = EntityAI_path(entity_ai);
					AILeavePath(entity_ai);
					entity_handle = ObjectGetTargetHandle(entity_2);
					eax = EntityFaceTarget(EntityAI_owner(entity_ai), entity_2, entity_handle);
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					eax = AIEnterNextState(eax, entity_ai, entity_2);
					return eax;
				case 9:
					entity_3 = entity_2;
					eax = ObjectGetTargetHandle(entity_3);
					if (eax != 0u)
						Entity_flags(entity_2) |= 0x200u;
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					eax = AIEnterNextState(eax, entity_ai, entity_2);
					return eax;
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					eax = AIEnterNextState(eax, entity_ai, entity_2);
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
	uint32_t esi = 0;

	esi = AIDataFireStepRows_VA;
	do
	{
		AIFireStepsRowClear(esi);
		esi += 0x2Cu;
	} while ((int32_t)esi < 0x2732F8);
	AIFireStepRow_callbacks(AIDataFireStepRows(0))[0] = AIPullGunTriggerEntry_VA;
	AIFireStepRow_count(AIDataFireStepRows(0)) = 1u;
	AIFireStepRow_callbacks(AIDataFireStepRows(1))[0] = AIPullMissileTriggerEntry_VA;
	AIFireStepRow_count(AIDataFireStepRows(1)) = 1u;
	AIDataFireStepRowCount = 2u;
}

/* The choose_weapon of an AI: with a live target, puts gun or missiles in weapon_choice
   (AIChooseWeapon), starts that row over and says whether there is one. */
uint32_t AIUpdateWeaponChoice(uint32_t ai, uint32_t target_handle)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t alive = 0, entity = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, weapon_choice = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity = target_handle;
		if (entity != 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity);
			ObjectHandleIsAlive(entity_handle, &alive, &ignored, &ignored_2);
			if (alive == 0u)
				return 0u;
			weapon_choice = AIChooseWeapon(entity_ai);
			overflow = 0u;
			negative = weapon_choice >> 31;
			EntityAI_weapon_choice(entity_ai) = weapon_choice;
			EntityAI_weapon_step(entity_ai) = 0;
			return (negative ^ overflow) == 0u;
		}
	}
	return 0u;
}

/* Gives an AI its functions: AIResetBehaviour, AIChangeState, AIOnEvent, AIUpdateWeaponChoice and
   AIDataFireNextStep. Every AI but those of kind 2. */
void AIInstallFunctions(uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		EntityAI_reset_behaviour(entity_ai) = AIResetBehaviour_VA;
		EntityAI_change_state(entity_ai) = AIChangeState_VA;
		EntityAI_on_event(entity_ai) = AIOnEvent_VA;
		EntityAI_choose_weapon(entity_ai) = AIUpdateWeaponChoice_VA;
		EntityAI_fire_on_target(entity_ai) = AIDataFireNextStep_VA;
	}
}

/* The AI script's condition 0x21, which no rule of aidata.spt uses: whether the AI's assigned_target is
   alive (ObjectHandleIsAlive). */
uint32_t AIConditionHasAssignedTarget(uint32_t ai)
{
	uint32_t carry = 0;
	uint32_t eax = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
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
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		zero = EntityAI_detail(entity_ai) - 3u == 0u;
		return zero;
	}
	return entity_ai;
}

/* The AI script's conditions 0x03 and 0x0F, which no rule of aidata.spt uses: whether the AI follows a
   path (EntityAI.path). */
uint32_t AIConditionHasPath(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		zero = EntityAI_path(entity_ai) == 0u;
		return zero == 0u;
	}
	return entity_ai;
}

/* The AI script's condition 0x04, which no rule of aidata.spt uses: whether AIGetStateCategory is not 2,
   the AI in none of Alert, Attack, Pursue and Search. */
uint32_t AIConditionNotEngaged(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t entity_ai = 0, state_category = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		state_category = AIGetStateCategory(entity_ai);
		zero = state_category - 2u == 0u;
		return zero == 0u;
	}
	return entity_ai;
}

/* The AI script's condition 0x05, which no rule of aidata.spt uses: bit 1 of the AI's flags, which
   AIUpdateDistances sets when a player and the entity see each other (AICanSeeObject) and clears when
   not. */
uint32_t AIConditionPlayerInSight(uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
		return (MEM8(EntityAI_flags_VA(entity_ai)) >> 1) & 1u;
	return entity_ai;
}

/* Condition 0x06 (MoveTowardsTarget_NotVisible asks for it false): whether the target is alive and the
   AI sees it (AICanSeeObject). */
uint32_t AIConditionTargetVisible(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, can_see = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity_2);
			entity_handle_3 = entity_handle;
			ObjectHandleIsAlive(entity_handle_3, &alive, &ignored, &ignored_2);
			if (alive != 0u)
			{
				can_see = AICanSeeObject(entity_ai, entity_handle_3);
				if (can_see != 0u)
					return 1u;
			}
		}
	}
	return 0u;
}

/* The AI script's condition 0x07 (the table at 0x1B1A48), which no rule of aidata.spt uses: with both
   arguments non-null, whether the entity's target (ObjectGetTargetHandle), when valid, is in mode 0
   (VeritechIsInMode: a veritech's battloid). */
uint32_t AIConditionTargetIsBattloid(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity_2);
			entity_handle_2 = entity_handle;
			ObjectHandleIsAlive(entity_handle_2, &alive, &ignored, &ignored_2);
			if (alive != 0u)
				return VeritechIsInMode(entity_handle_2, 0u);
		}
	}
	return 0u;
}

/* The AI script's condition 0x08 (the table at 0x1B1A48), which no rule of aidata.spt uses: with both
   arguments non-null, whether the entity's target (ObjectGetTargetHandle), when valid, is in mode 1
   (VeritechIsInMode: guardian). */
uint32_t AIConditionTargetIsGuardian(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity_2);
			entity_handle_2 = entity_handle;
			ObjectHandleIsAlive(entity_handle_2, &alive, &ignored, &ignored_2);
			if (alive != 0u)
				return VeritechIsInMode(entity_handle_2, 1u);
		}
	}
	return 0u;
}

/* The AI script's condition 0x09 (the table at 0x1B1A48), which no rule of aidata.spt uses: with both
   arguments non-null, whether the entity's target (ObjectGetTargetHandle), when valid, is in mode 2
   (VeritechIsInMode: fighter). */
uint32_t AIConditionTargetIsFighter(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity_2);
			entity_handle_2 = entity_handle;
			ObjectHandleIsAlive(entity_handle_2, &alive, &ignored, &ignored_2);
			if (alive != 0u)
				return VeritechIsInMode(entity_handle_2, 2u);
		}
	}
	return 0u;
}

/* Condition 0x0A (GoIdle_TimedOut, CallStrike, FindOverrideTarget, Go_PreviousState_Timer_15): adds the
   time since the AI's last update to timer and answers whether it has reached 33 times the parameter,
   starting it over when it has. */
uint32_t AIConditionTimerElapsed(uint32_t ai, uint32_t frames)
{
	uint32_t entity_ai = 0, timer = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	timer = EntityAI_timer(entity_ai) + x87_ftol(x87_round((double)(int32_t)(vcGameTime - EntityAI_timers_start(entity_ai)) * 0.033f));
	EntityAI_timer(entity_ai) = timer;
	f0 = (double)(int32_t)EntityAI_timer(entity_ai);
	if ((int32_t)timer < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	if (!(x87_round(x87_float(frames) * 33.0) <= f0))
		return 0u;
	EntityAI_timer(entity_ai) = 0u;
	return 1u;
}

/* Condition 0x13, in no rule of aidata.spt: as AIConditionTimerElapsed on second_timer, which also gains
   1 each time the answer is no. */
uint32_t AIConditionSecondTimerElapsed(uint32_t ai, uint32_t frames)
{
	uint32_t entity_ai = 0, second_timer = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	second_timer = EntityAI_second_timer(entity_ai) + x87_ftol(x87_round((double)(int32_t)(vcGameTime - EntityAI_timers_start(entity_ai)) * 0.033f));
	EntityAI_second_timer(entity_ai) = second_timer;
	f0 = (double)(int32_t)EntityAI_second_timer(entity_ai);
	if ((int32_t)second_timer < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	if (x87_round(x87_float(frames) * 33.0) <= f0)
	{
		EntityAI_second_timer(entity_ai) = 0u;
		return 1u;
	}
	EntityAI_second_timer(entity_ai) = second_timer + 1u;
	return 0u;
}

/* Conditions 0x14 and 0x1E (MoveWithinBattleRange and MoveWithinRange_AttendActivityRad ask for it
   false): whether target_distance is at most the lesser of battle_range and the gun's range. */
uint32_t AIConditionWithinBattleRange(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, gun_spec = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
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
				return 0u;
			return 1u;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f0 < FLOAT_AT(range)))
			f0 = FLOAT_AT(range);
	}
	if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
		return 0u;
	return 1u;
}

/* Condition 0x0B (FireOnTarget, GoAttack_TargetInRange; GoSearch_TargetOutOfRange false): whether
   target_distance is at most the greater of battle_range and the gun's range. */
uint32_t AIConditionTargetInRange(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, gun_spec = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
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
				return 0u;
			return 1u;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f0 > FLOAT_AT(range)))
			f0 = FLOAT_AT(range);
	}
	if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
		return 0u;
	return 1u;
}

/* Condition 0x15, in no rule of aidata.spt: whether target_distance is at most the lesser of
   battle_range and the missile launcher's range. */
uint32_t AIConditionWithinMissileBattleRange(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, launcher_spec = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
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
				return 0u;
			return 1u;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f0 < FLOAT_AT(range)))
			f0 = FLOAT_AT(range);
	}
	if (!(f0 >= (double)EntityAI_target_distance(entity_ai)))
		return 0u;
	return 1u;
}

/* The AI script's condition 0x0C, which no rule of aidata.spt uses: whether destination_distance, as
   AIUpdateDistances last kept it, is at most the parameter distance. */
uint32_t AIConditionDestinationDistanceUnder(uint32_t ai, uint32_t distance)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u || !((double)EntityAI_destination_distance(entity_ai) <= x87_float(distance)))
		return 0u;
	return 1u;
}

/* The AI script's condition 0x10, which no rule of aidata.spt uses: whether the AI's activity
   (AIGetActivity) is the parameter activity as an integer. */
uint32_t AIConditionActivityIs(uint32_t ai, uint32_t activity)
{
	uint32_t activity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		activity_2 = AIGetActivity(entity_ai);
		if ((double)(int32_t)activity_2 == x87_float(activity))
			return 1u;
	}
	return 0u;
}

/* Condition 0x18, in no rule of aidata.spt: whether the entity is a veritech in the mode the parameter
   numbers (0 battloid, 1 guardian, 2 fighter). */
uint32_t AIConditionOwnerModeIs(uint32_t ai, uint32_t mode)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
		return VeritechIsInMode(EntityAI_owner(entity_ai), x87_ftol(x87_float(mode)));
	return 0u;
}

/* Condition 0x1C (GoAlerted, GoAttacking; GoIdle_NoTarget and GoReturn_NoTarget false): whether the AI's
   target is alive. */
uint32_t AIConditionHasTarget(uint32_t ai)
{
	uint32_t carry = 0;
	uint32_t eax = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	ObjectHandleIsAlive(EntityAI_target(entity_ai), &eax, &ignored, &ignored_2);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* Condition 0x1D (GoReturn_HaveGoneTooFar asks for it false): whether the entity is within
   activity_radius of its origin, four of its radii allowed for. */
uint32_t AIConditionWithinOriginRange(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, spec = 0;
	double f0 = 0;

	entity_ai = ai;
	f0 = 0.0f;
	if (entity_ai == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
	spec = Entity_spec(entity_2);
	if (spec != 0u)
		f0 = x87_round((double)EntityAI_origin_distance(entity_ai) - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0));
	if (!(f0 < (double)EntityAI_activity_radius(entity_ai)))
		return 0u;
	return 1u;
}

/* Condition 0x17 (GoIdle_HaveReturned): whether the entity is within the parameter of its origin, two of
   its radii allowed for. */
uint32_t AIConditionHasReturned(uint32_t ai, uint32_t entity, uint32_t distance)
{
	uint32_t entity_2 = 0, entity_ai = 0, spec = 0;
	double f0 = 0;

	entity_2 = entity;
	f0 = 0.0f;
	if (entity_2 == 0u)
		return 0u;
	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	spec = Entity_spec(entity_2);
	if (spec != 0u)
	{
		f0 = FLOAT_AT(EntitySpec_radius(spec));
		f0 = x87_round((double)EntityAI_origin_distance(entity_ai) - x87_round(f0 + f0));
	}
	if (!(f0 < x87_float(distance)))
		return 0u;
	return 1u;
}

/* Condition 0x12, in no rule of aidata.spt: whether the entity's hit_points are over the parameter. */
uint32_t AIConditionHitPointsOver(uint32_t ai, uint32_t entity, uint32_t hit_points)
{
	uint32_t entity_2 = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && !((double)Entity_hit_points(entity_2) <= x87_float(hit_points)))
			return 1u;
	}
	return 0u;
}

/* Takes every condition off a rule. */
uint32_t AIRuleClearConditions(uint32_t rule)
{
	uint32_t ai_rule = 0;

	ai_rule = rule;
	x86_rep_stos32(ai_rule + 0x18u, 0u, 0xAu);
	AIRule_condition_cursor(ai_rule) = 0;
	AIRule_condition_count(ai_rule) = 0;
	return 0u;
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
			AICondition_parameter(ai_condition_2) = AICondition_parameter(ai_condition);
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
			AICondition_parameter(eax) = AICondition_parameter(source);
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
			AIRule_conditions(ai_rule)[(int32_t)condition_count] = condition;
			AIRule_condition_count(ai_rule)++;
			return;
		}
	}
}

/* The rule's condition in slot, or 0 past condition_count; notes the slot in condition_cursor. */
uint32_t AIRuleGetCondition(uint32_t rule, uint32_t slot)
{
	uint32_t ai_rule = 0, slot_2 = 0;

	slot_2 = slot;
	if ((int32_t)slot_2 >= 0)
	{
		ai_rule = rule;
		if ((int32_t)slot_2 < AIRule_condition_count(ai_rule) && (int32_t)slot_2 < 0xA)
		{
			AIRule_condition_cursor(ai_rule) = slot_2;
			return AIRule_conditions(ai_rule)[(int32_t)slot_2];
		}
	}
	return 0u;
}

/* The first free record of AIConditions (no function), or -1 when all 1000 are taken. */
uint32_t AIConditionsFindFree(void)
{
	uint16_t i = 0;

	i = 0u;
	do
	{
		if (MEM32((int16_t)i * 5u * 4u + AICondition_function_VA(AIConditions_VA)) == 0u)
			return (int16_t)i;
		i++;
	} while ((int16_t)i < 0x3E8);
	return 0xFFFFFFFFu;
}

/* How many objects of the entity's team (the target list of side -1, or of side 1) are within distance
   of it, itself included. */
uint32_t TeamCountWithinRadius(uint32_t entity, uint32_t distance)
{
	uint32_t ebp = 0, ebx = 0, ecx = 0, frame = 0, has_position = 0, i = 0, target_count = 0, target_count_2 = 0, target_handles = 0;
	uint32_t stack = 0, stack_1C = 0, distance_2 = 0, entity_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_2 = entity;
	distance_2 = distance;
	ebx = entity;
	i = 0u;
	stack_1C = 0u;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	if (MEM32(ebx + 0x184u) != 0xFFFFFFFFu)
	{
		target_handles = TargetListPositiveTeamGetEntries();
		ebp = target_handles;
		target_count = TargetListPositiveTeamGetCount();
	}
	else
	{
		target_handles = TargetListNegativeTeamGetEntries();
		ebp = target_handles;
		target_count = TargetListNegativeTeamGetCount();
	}
	target_count_2 = target_count;
	if ((int32_t)target_count_2 <= (int32_t)i)
	{
		g_esp = g_esp + 0xCu;
		return stack_1C;
	}
	for (;;)
	{
		has_position = ObjectHandleGetPosition(MEM32(ebp + i * 4u), frame);
		if (has_position != 0u)
		{
			stack = ebx + 8u;
			ebx = frame;
			ecx = stack;
			f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			if ((double)(int32_t)distance_2 >= (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))))
				stack_1C = stack_1C + 1u;
		}
		i++;
		if ((int32_t)target_count_2 <= (int32_t)i)
			break;
		ebx = entity_2;
	}
	g_esp = g_esp + 0xCu;
	return stack_1C;
}

/* Condition 0x23, in no rule of aidata.spt: whether TeamCountWithinRadius finds nobody within
   attention_radius of the entity. */
uint32_t AIConditionNoTeammateNearby(uint32_t ai, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t eax = 0, entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
			return 0u;
		eax = TeamCountWithinRadius(entity_2, EntityAI_attention_radius(entity_ai));
		carry = eax != 0u;
		eax = 0u - eax;
		eax = eax - eax - carry + 1u;
		return eax;
	}
	return 0u;
}

/* The AI script's condition 0x24, which no rule of aidata.spt uses: with a live target, whether the
   target's team has more within attention_radius of the target than the entity's team has within it of
   the entity (TeamCountWithinRadius twice). */
uint32_t AIConditionOutnumbered(uint32_t ai, uint32_t entity)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t alive = 0, eax = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, target = 0, team_count = 0, team_count_2 = 0;
	uint32_t t1 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	entity_2 = entity;
	if (entity_2 == 0u)
		return 0u;
	ObjectHandleIsAlive(EntityAI_target(entity_ai), &alive, &ignored, &ignored_2);
	if (alive == 0u)
		return 0u;
	team_count = TeamCountWithinRadius(entity_2, EntityAI_attention_radius(entity_ai));
	team_count_2 = team_count;
	target = EntityAI_target(entity_ai);
	if (target != GameObjectLastHandle)
		GameObjectFromHandle(target, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	team_count = TeamCountWithinRadius(eax, EntityAI_attention_radius(entity_ai));
	t1 = team_count - team_count_2;
	overflow = x86_overflow_sub32(team_count, team_count_2, 0u);
	zero = t1 == 0u;
	negative = t1 >> 31;
	return ((negative ^ overflow) | zero) == 0u;
}

/* Condition 0x22, Flee_ReversePath's: with a path, whether the node the AI heads to is nearer to the
   nearest live one of its entity's lock_targets than the entity is. */
uint32_t AIConditionPathLeadsToTarget(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, ebp = 0, ebx = 0, ecx = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, lock_target_index = 0, own_part = 0, position = 0;
	uint32_t lock_target_index_2 = 0, stack = 0, ai_2 = 0;
	float stack_1C = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	ai_2 = ai;
	entity_ai = ai;
	stack = 0x49742400u;
	lock_target_index_2 = 0xFFFFFFFFu;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && EntityAI_path(entity_ai) != 0u)
		{
			i = 0u;
			if (Entity_lock_count(entity_2) <= 0)
			{
				g_esp = g_esp + 0xCu;
				return 0u;
			}
			ebp = entity_2 + 0x1A8u;
			do
			{
				ObjectHandleIsAlive(MEM32(ebp), &alive, &ignored, &ignored_2);
				if (alive != 0u)
				{
					ObjectHandleGetPosition(MEM32(ebp), frame);
					position = entity_2 + 8u;
					ecx = frame;
					f0 = x87_round(FLOAT_AT(position) - FLOAT_AT(ecx));
					f1 = x87_round(FLOAT_AT(position + 4u) - FLOAT_AT(ecx + 4u));
					f2 = x87_round(FLOAT_AT(position + 8u) - FLOAT_AT(ecx + 8u));
					stack_1C = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
					if (stack_1C < x87_float(stack))
					{
						lock_target_index_2 = i;
						stack = float_to_bits(stack_1C);
					}
				}
				i++;
				ebp += 4u;
			} while ((int32_t)i < (int32_t)Entity_lock_count(entity_2));
			lock_target_index = lock_target_index_2;
			if (lock_target_index != 0xFFFFFFFFu)
			{
				ObjectHandleGetPosition(Entity_lock_targets(entity_2)[(int32_t)lock_target_index], frame);
				entity_ai_2 = ai_2;
				own_part = NodeGetOwnPart(EntityAI_path(entity_ai_2));
				ebx = ((uint32_t)EntityAI_path_node(entity_ai_2) << 5) + MEM32(own_part + 8u);
				ecx = frame;
				f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				if ((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) < x87_float(stack))
				{
					g_esp = g_esp + 0xCu;
					return 1u;
				}
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return 0u;
}

/* Condition 0x20, in no rule of aidata.spt: whether the assigned_target is within the parameter radius
   of the entity. */
uint32_t AIConditionAssignedTargetWithin(uint32_t ai, uint32_t entity, uint32_t radius)
{
	uint32_t alive = 0, entity_2 = 0, entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t radius_2 = 0;
	double distance = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	radius_2 = radius;
	entity_ai = ai;
	if (entity_ai == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	entity_2 = entity;
	if (entity_2 != 0u)
	{
		ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &alive, &ignored, &ignored_2);
		if (alive != 0u)
		{
			ObjectHandleGetPosition(EntityAI_assigned_target(entity_ai), frame);
			distance = VectorDistance(entity_2 + 8u, frame);
			if (distance <= x87_float(radius_2))
			{
				g_esp = g_esp + 0xCu;
				return 1u;
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return 0u;
}

/* Condition 0x1F, in no rule of aidata.spt: whether the assigned_target is alive and within the lesser
   of battle_range and the gun's range. */
uint32_t AIConditionAssignedTargetInBattleRange(uint32_t arg0, uint32_t arg1)
{
	uint16_t eax_2 = 0;
	uint32_t alive = 0, eax = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	double distance = 0, f1 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	edi = arg0;
	if (edi == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	esi = arg1;
	if (esi == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	ObjectHandleIsAlive(MEM32(edi + 0x70u), &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	ObjectHandleGetPosition(MEM32(edi + 0x70u), frame);
	distance = VectorDistance(esi + 8u, frame);
	eax = MEM32(esi + 0xACu);
	if (eax == 0u)
	{
		t1 = (double)(int32_t)MEM32(edi + 0x28u);
		eax_2 = (uint16_t)x87_status(distance, t1, 0u);
	}
	else
	{
		ecx = MEM32(eax + 8u);
		if (FLOAT_AT(ecx) == 0.0f)
		{
			t1 = (double)(int32_t)MEM32(edi + 0x28u);
			eax_2 = (uint16_t)x87_status(distance, t1, 0u);
			if (x86_parity_even((eax_2 >> 8) & 0x41u))
			{
				g_esp = g_esp + 0xCu;
				return 0u;
			}
			g_esp = g_esp + 0xCu;
			return 1u;
		}
		f1 = (double)(int32_t)MEM32(edi + 0x28u);
		if (!(f1 < FLOAT_AT(ecx)))
			f1 = FLOAT_AT(ecx);
		t2 = f1;
		eax_2 = (uint16_t)x87_status(distance, t2, 0u);
	}
	if (x86_parity_even((eax_2 >> 8) & 0x41u))
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	g_esp = g_esp + 0xCu;
	return 1u;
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
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return 0u;
	}
	eax = MEM32(g_esp + 0x10u);
	if (eax == 0u)
	{
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return 0u;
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
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return 0u;
	}
	g_esp = g_esp + 8u;
	g_esp = g_esp + 0x10u;
	return 1u;
}

typedef volatile struct
{
	float at_0[3];
} AIConditionTargetInAttentionRadius_Locals;

/* Condition 0x11 (GoAlerted, GoAttacking_TargetInAttentionRadius; GoPursue false): whether the target is
   within attention_radius, four of the entity's radii allowed for. */
uint32_t AIConditionTargetInAttentionRadius(uint32_t ai, uint32_t entity)
{
	AIConditionTargetInAttentionRadius_Locals *local = NULL;
	uint32_t ebx = 0, ecx = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0, spec = 0;
	float stack_1FFFFC = 0;
	uint32_t t1 = 0;
	float position = 0, position_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIConditionTargetInAttentionRadius_Locals *)XBOX_PTR(frame);
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_handle = ObjectGetTargetHandle(entity_2);
		entity_handle_2 = entity_handle;
		if (entity_handle_2 == 0u)
		{
			g_esp = g_esp + 0x18u;
			return 0u;
		}
		owner = EntityAI_owner(entity_ai);
		if (owner != GameObjectLastHandle)
			GameObjectFromHandle(owner, &entity_3, &ignored, &ignored_2);
		else
			entity_3 = GameObjectLastObject;
		position = Entity_position(entity_3)[0];
		owner = EntityAI_owner(entity_ai);
		local->at_0[0] = position;
		if (owner != GameObjectLastHandle)
			GameObjectFromHandle(owner, &entity_3, &ignored, &ignored_2);
		else
			entity_3 = GameObjectLastObject;
		position_2 = Entity_position(entity_3)[1];
		owner = EntityAI_owner(entity_ai);
		t1 = GameObjectLastHandle;
		local->at_0[1] = position_2;
		if (owner != t1)
			GameObjectFromHandle(owner, &entity_3, &ignored, &ignored_2);
		else
			entity_3 = GameObjectLastObject;
		local->at_0[2] = Entity_position(entity_3)[2];
		ObjectHandleGetPosition(entity_handle_2, frame + 0xCu);
		ebx = frame;
		ecx = frame + 0xCu;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_1FFFFC = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		f0 = stack_1FFFFC;
		spec = Entity_spec(entity_2);
		if (spec != 0u)
			f0 = x87_round(stack_1FFFFC - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0));
		t2 = (double)(int32_t)EntityAI_attention_radius(entity_ai);
		if (f0 > t2)
		{
			g_esp = g_esp + 0x18u;
			return 0u;
		}
		g_esp = g_esp + 0x18u;
		return 1u;
	}
	g_esp = g_esp + 0x18u;
	return 0u;
}

/* Condition 0x16 (GoAlert_TargetWithinActivityRange; GoReturn_HaveGoneTooFar false): meant to ask
   whether the target is within activity_radius of the AI's origin, it throws that distance away and,
   with a live target, answers as AIConditionWithinOriginRange does of the AI itself. */
uint32_t AIConditionTargetInActivityRange(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, spec = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_ai = ai;
	if (entity_ai == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	entity_2 = entity;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_2 = entity_handle;
	ObjectHandleIsAlive(entity_handle_2, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	ObjectHandleGetPosition(entity_handle_2, frame);
	f0 = VectorDistance(frame, entity_ai + 0xA8u);
	spec = Entity_spec(entity_2);
	if (spec != 0u)
		f0 = x87_round((double)EntityAI_origin_distance(entity_ai) - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0));
	if (!(f0 < (double)EntityAI_activity_radius(entity_ai)))
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	g_esp = g_esp + 0xCu;
	return 1u;
}

/* Empties a condition record: nothing expected, no function, number -1. */
void AIConditionClear(uint32_t condition)
{
	uint32_t ai_condition = 0, ecx = 0;

	ai_condition = condition;
	ecx = 0u;
	if (ai_condition != 0u)
	{
		AICondition_parameter(ai_condition) = 0.0f;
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
	uint32_t ai_condition = 0, condition_index = 0, condition_index_2 = 0;

	ai_condition = condition;
	if (ai_condition != 0u && AIConditionCount < 0x3E8)
	{
		condition_index = AIConditionsFindFree();
		condition_index_2 = condition_index;
		if (condition_index_2 == 0xFFFFFFFFu)
			return 0xFFFFFFFFu;
		AIConditionCopy(condition_index_2 * 5u * 4u + AIConditions_VA, ai_condition);
		AIConditionCount = AIConditionCount + 1u;
		return condition_index_2;
	}
	return 0xFFFFFFFFu;
}

typedef volatile struct
{
	uint32_t at_0[2];
	uint32_t turn_flags;
	uint32_t at_C[8];
	uint32_t at_2C[4];
	uint8_t gap_3C[8];
	uint32_t move_flags;
	uint32_t at_48[4];
	float at_58;
	uint32_t at_5C;
	uint8_t gap_60[4];
	uint32_t at_64;
} AIStartFollowPath_Locals;

/* Starts an AI on a path (AIActionFollowPath): activity 6, a follow-path steering and a turn-to-target
   one on its entity. */
uint32_t AIStartFollowPath(uint32_t ai_data, uint32_t owner_entity)
{
	AIStartFollowPath_Locals *local = NULL;
	uint32_t eax = 0, edi = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, frame = 0, move_flags = 0, move_steering = 0, state_flags = 0, state_flags_2 = 0, turn_flags = 0, turn_flags_2 = 0, turn_steering = 0, turn_steering_2 = 0;
	uint32_t stack_6C = 0, owner_entity_2 = 0, saved_eax = 0;
	double f0 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (AIStartFollowPath_Locals *)XBOX_PTR(frame);
	owner_entity_2 = owner_entity;
	entity_ai = ai_data;
	eax = EntityAI_path(entity_ai);
	turn_flags = 1u;
	stack_6C = 1u;
	if (eax != 0u)
	{
		eax = NodeGetOwnPart(eax);
		saved_eax = eax;
		eax = (eax & ~0xFFu) | MEM8(EntityAI_flags_VA(entity_ai));
		if ((eax & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
		{
			eax = AIStartActivity(entity_ai, 6u);
			if (eax == 0u)
			{
				g_esp = g_esp + 0x68u;
				return eax;
			}
			entity_2 = owner_entity_2;
			state_flags = EntityAI_state_flags(entity_ai) & ~0x100u;
			EntityAI_move_flags(entity_ai) = 0u;
			EntityAI_state_flags(entity_ai) = state_flags;
			EntityAI_turn_flags(entity_ai) = turn_flags;
			entity_handle = ObjectGetTargetHandle(entity_2);
			if (entity_handle == 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
				EntityAI_turn_flags(entity_ai) |= 0x10u;
			state_flags_2 = EntityAI_state_flags(entity_ai);
			if (((state_flags_2 >> 8) & 0x10u) != 0u)
				EntityAI_move_flags(entity_ai) |= 0x2000u;
			if (((state_flags_2 >> 8) & 2u) != 0u)
				stack_6C = 0xFFFFFFFFu;
			if (((state_flags_2 >> 8) & 8u) != 0u)
				EntityAI_move_flags(entity_ai) |= 0x4000u;
			if ((state_flags_2 & 0x1000000u) != 0u)
				EntityAI_move_flags(entity_ai) |= 0x400u;
			x86_rep_stos32(frame + 0x2Cu, 0u, 0xFu);
			local->at_2C[0] = EntityAI_owner(entity_ai);
			move_flags = EntityAI_move_flags(entity_ai);
			local->at_2C[1] = 0u;
			local->move_flags = move_flags;
			local->at_64 = 0u;
			local->at_48[0] = saved_eax;
			local->at_48[1] = 0xFFFFFFFFu;
			local->at_48[2] = 0xFFFFFFFFu;
			local->at_48[3] = stack_6C;
			local->at_5C = 0x3F800000u;
			local->at_2C[2] = 0x3F800000u;
			if ((state_flags_2 & 0x800000u) == 0u)
			{
				f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
				local->at_2C[3] = 0x41200000u;
				f0 = x87_round(f0 * 4.0);
			}
			else
			{
				f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
				local->at_2C[3] = 0u;
				f0 = x87_round(f0 * 2.5);
			}
			move_steering = Entity_move_steering(entity_2);
			local->at_58 = (float)f0;
			move_steering = FollowPathSteeringReplace(move_steering, frame + 0x2Cu);
			Entity_move_steering(entity_2) = move_steering;
			x86_rep_stos32(frame, 0u, 0xBu);
			turn_flags_2 = EntityAI_turn_flags(entity_ai);
			edi = 0u;
			local->at_0[0] = EntityAI_owner(entity_ai);
			local->at_0[1] = 0u;
			local->turn_flags = turn_flags_2;
			entity_handle = ObjectGetTargetHandle(entity_2);
			local->at_C[1] = entity_handle;
			if ((EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
				local->at_C[1] = edi;
			turn_steering_2 = Entity_turn_steering(entity_2);
			local->at_C[2] = 0u;
			local->at_C[3] = 0u;
			local->at_C[4] = 0u;
			local->at_C[5] = 0u;
			local->at_C[6] = 0u;
			local->at_C[7] = 0u;
			local->at_C[0] = edi;
			turn_steering = TurnToTargetSteeringReplace(turn_steering_2, frame);
			Entity_turn_steering(entity_2) = turn_steering;
			state_flags_2 = EntityAI_state_flags(entity_ai) & ~0x12u;
			EntityAI_state_flags(entity_ai) = state_flags_2;
			eax = state_flags_2;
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

typedef volatile struct
{
	uint32_t at_0[3];
	uint8_t gap_C[64];
	uint32_t at_4C;
	uint8_t gap_50[12];
	uint32_t at_5C[11];
} MovementPatternFiguresCreate_Locals;

/* Makes the three movement pattern figures, paths of eight points each that an AI flies round a target,
   and empties the counts of their six slots. */
void MovementPatternFiguresCreate(void)
{
	MovementPatternFiguresCreate_Locals *local = NULL;
	uint32_t edx = 0, esi = 0, frame = 0, ignored = 0, movement_pattern_figure1_node = 0, movement_pattern_figure3_node = 0, movement_pattern_figure4_node = 0, node_handle = 0;

	g_esp = g_esp - 0x90u;
	frame = g_esp;
	local = (MovementPatternFiguresCreate_Locals *)XBOX_PTR(frame);
	x86_rep_stos32(frame + 0xCu, 0u, 0x20u);
	esi = 0u;
	if (MovementPatternFigure1NodeMade == 0u)
	{
		local->at_4C = esi;
		local->at_5C[0] = 0x3F800000u;
		local->at_5C[1] = esi;
		local->at_5C[2] = esi;
		local->at_5C[3] = esi;
		local->at_5C[4] = 0x3F800000u;
		local->at_5C[5] = esi;
		local->at_5C[6] = esi;
		local->at_5C[7] = esi;
		local->at_5C[8] = 0x3F800000u;
		x86_call(crt_strncpy, 0x000A7EA1u, 3, frame + 0xCu, MovementPatternFigure1Text_VA, 0x40u);
		local->at_5C[9] = esi;
		local->at_5C[10] = esi;
		GameObjectCreate(0xBu, 0xEu, frame + 0xCu, 0x80u, &movement_pattern_figure1_node, &ignored, &edx);
		MovementPatternFigure1Node = movement_pattern_figure1_node;
		if (movement_pattern_figure1_node != esi)
		{
			edx = frame;
			local->at_0[0] = 0x44AF0000u;
			local->at_0[1] = 0xC0800000u;
			local->at_0[2] = 0xC44D0000u;
			edx = PathNodeAddPoint(edx, movement_pattern_figure1_node, edx);
			node_handle = MovementPatternFigure1Node;
			local->at_0[0] = 0x42A00000u;
			local->at_0[1] = 0x40000000u;
			local->at_0[2] = 0x42F00000u;
			PathNodeAddPoint(edx, node_handle, frame);
			edx = frame;
			node_handle = MovementPatternFigure1Node;
			local->at_0[0] = 0xC4BB8000u;
			local->at_0[1] = 0x40800000u;
			local->at_0[2] = 0x43E10000u;
			PathNodeAddPoint(edx, node_handle, edx);
			edx = MovementPatternFigure1Node;
			local->at_0[0] = 0xC1A00000u;
			local->at_0[1] = 0xC0800000u;
			local->at_0[2] = 0xC2C80000u;
			edx = PathNodeAddPoint(edx, edx, frame);
			node_handle = MovementPatternFigure1Node;
			local->at_0[0] = 0x44A28000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = 0x44228000u;
			PathNodeAddPoint(edx, node_handle, frame);
			edx = frame;
			node_handle = MovementPatternFigure1Node;
			local->at_0[0] = 0xC3C80000u;
			local->at_0[1] = 0x40800000u;
			local->at_0[2] = 0xC4960000u;
			PathNodeAddPoint(edx, node_handle, edx);
			edx = MovementPatternFigure1Node;
			local->at_0[0] = 0x43480000u;
			local->at_0[1] = esi;
			local->at_0[2] = 0x44A28000u;
			edx = PathNodeAddPoint(edx, edx, frame);
			node_handle = MovementPatternFigure1Node;
			local->at_0[0] = 0xC2C80000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = esi;
			PathNodeAddPoint(edx, node_handle, frame);
			MovementPatternFigure1NodeUnused(0) = esi;
			MovementPatternFigure1NodeUnused(1) = esi;
			MovementPatternFigure1NodeUnused(2) = esi;
			MovementPatternFigure1NodeMade = 1u;
			x86_rep_stos32(MovementPatternFigureSlotUsers_VA, 0u, 6u);
		}
	}
	if (MovementPatternFigure3NodeMade == esi)
	{
		local->at_4C = esi;
		local->at_5C[0] = 0x3F800000u;
		local->at_5C[1] = 0u;
		local->at_5C[2] = 0u;
		local->at_5C[3] = 0u;
		local->at_5C[4] = 0x3F800000u;
		local->at_5C[5] = 0u;
		local->at_5C[6] = 0u;
		local->at_5C[7] = 0u;
		local->at_5C[8] = 0x3F800000u;
		x86_call(crt_strncpy, 0x000A80B2u, 3, frame + 0xCu, MovementPatternFigure3Text_VA, 0x40u);
		local->at_5C[9] = esi;
		local->at_5C[10] = esi;
		GameObjectCreate(0xBu, 0xEu, frame + 0xCu, 0x80u, &movement_pattern_figure3_node, &ignored, &edx);
		MovementPatternFigure3Node = movement_pattern_figure3_node;
		if (movement_pattern_figure3_node != esi)
		{
			local->at_0[0] = 0xC4160000u;
			local->at_0[1] = 0xC0800000u;
			local->at_0[2] = 0x43C80000u;
			PathNodeAddPoint(edx, movement_pattern_figure3_node, frame);
			edx = frame;
			node_handle = MovementPatternFigure3Node;
			local->at_0[0] = 0xC2C80000u;
			local->at_0[1] = 0x40000000u;
			local->at_0[2] = 0xC2C80000u;
			PathNodeAddPoint(edx, node_handle, edx);
			edx = MovementPatternFigure3Node;
			local->at_0[0] = 0x44480000u;
			local->at_0[1] = 0x40800000u;
			local->at_0[2] = 0x43F00000u;
			edx = PathNodeAddPoint(edx, edx, frame);
			node_handle = MovementPatternFigure3Node;
			local->at_0[0] = 0xC3070000u;
			local->at_0[1] = 0xC0800000u;
			local->at_0[2] = 0x42A40000u;
			PathNodeAddPoint(edx, node_handle, frame);
			edx = frame;
			node_handle = MovementPatternFigure3Node;
			local->at_0[0] = 0xC40B4000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = 0xC43B8000u;
			PathNodeAddPoint(edx, node_handle, edx);
			edx = MovementPatternFigure3Node;
			local->at_0[0] = 0xC3260000u;
			local->at_0[1] = 0x40800000u;
			local->at_0[2] = 0xC2B80000u;
			edx = PathNodeAddPoint(edx, edx, frame);
			node_handle = MovementPatternFigure3Node;
			local->at_0[0] = 0x44140000u;
			local->at_0[1] = 0u;
			local->at_0[2] = 0xC4228000u;
			PathNodeAddPoint(edx, node_handle, frame);
			edx = frame;
			node_handle = MovementPatternFigure3Node;
			local->at_0[0] = 0x42540000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = 0x43200000u;
			PathNodeAddPoint(edx, node_handle, edx);
			MovementPatternFigure3NodeUnused(0) = 0u;
			MovementPatternFigure3NodeUnused(1) = 0u;
			MovementPatternFigure3NodeUnused(2) = 0u;
			MovementPatternFigure3NodeMade = 1u;
			x86_rep_stos32(MovementPatternFigure1SlotUsers_VA, 0u, 6u);
		}
	}
	if (MovementPatternFigure4NodeMade == esi)
	{
		local->at_4C = esi;
		local->at_5C[0] = 0x3F800000u;
		local->at_5C[1] = 0u;
		local->at_5C[2] = 0u;
		local->at_5C[3] = 0u;
		local->at_5C[4] = 0x3F800000u;
		local->at_5C[5] = 0u;
		local->at_5C[6] = 0u;
		local->at_5C[7] = 0u;
		local->at_5C[8] = 0x3F800000u;
		x86_call(crt_strncpy, 0x000A82D6u, 3, frame + 0xCu, MovementPatternFigure4Text_VA, 0x40u);
		local->at_5C[9] = esi;
		local->at_5C[10] = esi;
		GameObjectCreate(0xBu, 0xEu, frame + 0xCu, 0x80u, &movement_pattern_figure4_node, &ignored, &edx);
		MovementPatternFigure4Node = movement_pattern_figure4_node;
		if (movement_pattern_figure4_node != esi)
		{
			local->at_0[0] = 0x44794000u;
			local->at_0[1] = 0xC0800000u;
			local->at_0[2] = 0xC3FF0000u;
			PathNodeAddPoint(edx, movement_pattern_figure4_node, frame);
			edx = frame;
			node_handle = MovementPatternFigure4Node;
			local->at_0[0] = 0xC3480000u;
			local->at_0[1] = 0x40800000u;
			local->at_0[2] = 0u;
			PathNodeAddPoint(edx, node_handle, edx);
			edx = MovementPatternFigure4Node;
			local->at_0[0] = 0x448D4000u;
			local->at_0[1] = 0x40000000u;
			local->at_0[2] = 0x44354000u;
			edx = PathNodeAddPoint(edx, edx, frame);
			node_handle = MovementPatternFigure4Node;
			local->at_0[0] = 0xC2C80000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = 0xC3480000u;
			PathNodeAddPoint(edx, node_handle, frame);
			edx = frame;
			node_handle = MovementPatternFigure4Node;
			local->at_0[0] = 0xC3F40000u;
			local->at_0[1] = 0xC0800000u;
			local->at_0[2] = 0x44740000u;
			PathNodeAddPoint(edx, node_handle, edx);
			edx = MovementPatternFigure4Node;
			local->at_0[0] = 0x43480000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = 0xC46E0000u;
			edx = PathNodeAddPoint(edx, edx, frame);
			node_handle = MovementPatternFigure4Node;
			local->at_0[0] = 0x42CE0000u;
			local->at_0[1] = 0u;
			local->at_0[2] = 0x42F00000u;
			PathNodeAddPoint(edx, node_handle, frame);
			edx = frame;
			node_handle = MovementPatternFigure4Node;
			local->at_0[0] = 0xC475C000u;
			local->at_0[1] = 0xC0000000u;
			local->at_0[2] = 0x42C80000u;
			PathNodeAddPoint(edx, node_handle, edx);
			MovementPatternFigure4NodeUnused(3) = 0u;
			MovementPatternFigure4NodeUnused(4) = 0u;
			MovementPatternFigure4NodeUnused(5) = 0u;
			MovementPatternFigure4NodeMade = 1u;
			x86_rep_stos32(MovementPatternFigure2SlotUsers_VA, 0u, 6u);
		}
	}
	g_esp = g_esp + 0x90u;
}

/* Steps the AI's figure_point and says whether its figure_slot and the point are still valid, the eight
   not used up. */
uint32_t MovementPatternFigureAdvancePoint(uint32_t ai)
{
	uint32_t ecx = 0, entity_ai = 0, figure_point = 0, figure_slot = 0;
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
				return 1u;
		}
		return 0u;
	}
	t3 = ecx;
	ecx = t3 - 1u;
	if (t3 == 1u || ecx == 1u)
	{
		figure_slot = EntityAI_figure_slot(entity_ai);
		if ((int32_t)figure_slot < 0 || (int32_t)figure_slot >= 6)
			return 0u;
		figure_point = EntityAI_figure_point(entity_ai);
		if ((int32_t)figure_point < 0 || (int32_t)figure_point >= 8)
			return 0u;
		return 1u;
	}
	return 0u;
}

/* Destroys MovementPatternFigure1Node, MovementPatternFigure3Node and MovementPatternFigure4Node with
   GameObjectDestroy and clears their made flags. */
uint32_t MovementPatternFigureNodesDestroy(void)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;

	eax = MovementPatternFigure1NodeMade;
	esi = 0u;
	if (eax != 0u)
	{
		eax = MovementPatternFigure1Node;
		GameObjectDestroy(eax, &eax, &ignored, &ignored_2);
		MovementPatternFigure1Node = esi;
		MovementPatternFigure1NodeMade = esi;
	}
	if (MovementPatternFigure3NodeMade != esi)
	{
		GameObjectDestroy(MovementPatternFigure3Node, &eax, &ignored, &ignored_2);
		MovementPatternFigure3Node = esi;
		MovementPatternFigure3NodeMade = esi;
	}
	if (MovementPatternFigure4NodeMade != esi)
	{
		GameObjectDestroy(MovementPatternFigure4Node, &eax, &ignored, &ignored_2);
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

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C;
	float at_10[2];
	uint8_t gap_18[4];
	float at_1C;
} AIFollowAtRandomOffset_Locals;

/* Puts in destination a point 600 to 900 past the target (900 to 1200 for one that flies), on the line
   from the entity through it, and follows the target with it as offset. */
uint32_t AIFollowAtRandomOffset(uint32_t eax, uint32_t ai_data, uint32_t followed_handle, uint32_t target_handle)
{
	AIFollowAtRandomOffset_Locals *local = NULL;
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_ai = 0, frame = 0, ignored = 0, random_number = 0, target_handle_2 = 0, walks = 0;
	uint32_t stack_2C = 0, followed_handle_3 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (AIFollowAtRandomOffset_Locals *)XBOX_PTR(frame);
	followed_handle_3 = followed_handle;
	target_handle_2 = target_handle;
	if (target_handle_2 != 0u)
	{
		entity_ai = ai_data;
		if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		entity = followed_handle;
		EntityCopyPosition(entity, frame + 0x18u);
		local->at_1C = EntityAI_destination(entity_ai)[1];
		random_number = vcRandom();
		edi = x86_urem64(0u, random_number, 0x12Cu) + 0x258u;
		walks = ObjectHandleWalks(target_handle_2);
		if (walks == 0u)
			edi += 0x12Cu;
		ObjectHandleGetPosition(target_handle_2, frame + 0xCu);
		stack_2C = entity + 8u;
		ebx = frame + 0xCu;
		ecx = stack_2C;
		eax_2 = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		VectorNormalize(frame, &ignored, &ignored64);
		f0 = (double)(int32_t)edi;
		local->at_0[0] = (float)x87_round((double)local->at_0[0] * f0);
		local->at_0[2] = (float)x87_round(f0 * (double)local->at_0[2]);
		local->at_0[1] = (float)x87_round((double)local->at_0[1] * 5.0);
		ebx = frame + 0xCu;
		ecx = frame;
		eax_2 = frame + 0xCu;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t2;
		ecx = local->at_C;
		eax = entity_ai + 0x58u;
		EntityAI_destination(entity_ai)[1] = local->at_10[0];
		MEM32(eax) = ecx;
		EntityAI_destination(entity_ai)[2] = local->at_10[1];
		eax = EntityStartFollowAtOffset(eax, entity_ai, followed_handle_3, target_handle_2, eax);
	}
	g_esp = g_esp + 0x24u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
} AIFollowTargetAtOffset_Locals;

/* Follows the AI's target, 150 ahead of it. */
uint32_t AIFollowTargetAtOffset(uint32_t object)
{
	AIFollowTargetAtOffset_Locals *local = NULL;
	uint32_t alive = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (AIFollowTargetAtOffset_Locals *)XBOX_PTR(frame);
	entity_ai = object;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_3 = entity_handle;
	ObjectHandleIsAlive(entity_handle_3, &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		local->at_0[0] = 0u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0x43160000u;
		if (entity_handle_3 != 0u)
			alive = EntityStartFollowAtOffset(alive, entity_ai, entity_2, entity_handle_3, frame);
	}
	g_esp = g_esp + 0xCu;
	return alive;
}

/* Follows the AI's target at a random offset (AIFollowAtRandomOffset), unless it already has a move
   under way. */
uint32_t AIFollowTargetAtRandomOffset(uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0;

	entity_ai = object;
	eax = EntityAI_owner(entity_ai);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if ((MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
	{
		entity_handle = ObjectGetTargetHandle(entity);
		entity_handle_3 = entity_handle;
		ObjectHandleIsAlive(entity_handle_3, &eax, &ignored, &ignored_2);
		if (eax != 0u)
			eax = AIFollowAtRandomOffset(eax, entity_ai, entity, entity_handle_3);
	}
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
} AIFollowAssignedTargetAtOffset_Locals;

/* Follows the assigned_target, 150 ahead of it. */
uint32_t AIFollowAssignedTargetAtOffset(uint32_t object)
{
	AIFollowAssignedTargetAtOffset_Locals *local = NULL;
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (AIFollowAssignedTargetAtOffset_Locals *)XBOX_PTR(frame);
	entity_ai = object;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		eax = EntityAI_assigned_target(entity_ai);
		local->at_0[0] = 0u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0x43160000u;
		if (eax != 0u)
			eax = EntityStartFollowAtOffset(eax, entity_ai, entity_2, eax, frame);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Follows the assigned_target at a random offset, unless landed or already moving. */
uint32_t AIFollowAssignedTargetAtRandomOffset(uint32_t object)
{
	uint32_t eax = 0, entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;

	entity_ai = object;
	eax = EntityAI_owner(entity_ai);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
	{
		ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
		if (eax != 0u)
			eax = AIFollowAtRandomOffset(eax, entity_ai, entity, EntityAI_assigned_target(entity_ai));
	}
	return eax;
}

/* Gives the place of a figure's point (0 to 7) turned for a slot (0 to 5): the first figure by the
   slot's heading and a random tilt, the other two by the slot's three angles. Says whether the numbers
   were valid. */
uint32_t MovementPatternFigureGetWorldPoint(uint32_t figure, uint32_t slot, uint32_t point_index, uint32_t world_point)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, own_part = 0, own_part_2 = 0, point_index_2 = 0;
	uint32_t roll = 0, pitch = 0, heading_2 = 0, world_point_2 = 0;
	uint32_t t1 = 0, t2 = 0;
	double random_spread = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	world_point_2 = world_point;
	eax = slot;
	if ((int32_t)eax < 0)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	point_index_2 = point_index;
	if ((int32_t)point_index_2 < 0)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	t1 = figure;
	ecx = t1;
	if (t1 == 0u)
	{
		if ((int32_t)eax >= 6 || (int32_t)point_index_2 >= 8)
		{
			g_esp = g_esp + 0x24u;
			return 0u;
		}
		esi = MovementPatternFigure1Node;
		ecx = eax * 3u;
		heading_2 = float_to_bits((float)FLOAT_AT(ecx * 4u + MovementPatternFigure1SlotAngles_VA));
		random_spread = vcRandomSpread();
		pitch = float_to_bits((float)x87_round(random_spread * 1e+01));
		random_spread = vcRandomSpread();
		roll = float_to_bits((float)x87_round(random_spread * 1e+01));
	}
	else
	{
		t2 = ecx;
		ecx = t2 - 1u;
		if (t2 == 1u)
		{
			if ((int32_t)eax >= 6 || (int32_t)point_index_2 >= 8)
			{
				g_esp = g_esp + 0x24u;
				return 0u;
			}
			esi = MovementPatternFigure3Node;
			eax = (eax * 3u) << 2;
			heading_2 = MEM32(eax + MovementPatternFigure3SlotAngles_VA);
			pitch = MEM32(eax + (MovementPatternFigure3SlotAngles_VA + 0x4u));
			roll = MEM32(eax + (MovementPatternFigure3SlotAngles_VA + 0x8u));
		}
		else
		{
			if (ecx != 1u || (int32_t)eax >= 6 || (int32_t)point_index_2 >= 8)
			{
				g_esp = g_esp + 0x24u;
				return 0u;
			}
			esi = MovementPatternFigure4Node;
			eax = (eax * 3u) << 2;
			heading_2 = MEM32(eax + MovementPatternFigure4SlotAngles_VA);
			pitch = MEM32(eax + (MovementPatternFigure4SlotAngles_VA + 0x4u));
			roll = MEM32(eax + (MovementPatternFigure4SlotAngles_VA + 0x8u));
		}
	}
	if (esi == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	if (esi != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
		ebx = object;
	}
	else
		ebx = GameObjectLastObject;
	own_part = NodeGetOwnPart(esi);
	own_part_2 = own_part;
	MatrixSetEulerAngles(frame, heading_2, pitch, roll);
	vcTransformPoint(world_point_2, frame, (point_index_2 << 5) + MEM32(own_part_2 + 8u), ebx + 0x7Cu);
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Starts the AI over on the first figure, on a slot nobody holds or the least held one. */
uint32_t MovementPatternFigureAssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t eax = 0, ecx = 0, entity_ai = 0, figure_kind = 0, figure_slot = 0, movement_pattern_figure_slot_user_index = 0, movement_pattern_figure_slot_user_index_2 = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	movement_pattern_figure_slot_user_index = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	eax = 0x989680u;
	movement_pattern_figure_slot_user_index_2 = 0u;
	do
	{
		if ((int32_t)MovementPatternFigureSlotUsers(movement_pattern_figure_slot_user_index_2) <= 0)
		{
			movement_pattern_figure_slot_user_index = movement_pattern_figure_slot_user_index_2;
			if (movement_pattern_figure_slot_user_index_2 != 0xFFFFFFFFu)
			{
				eax = EntityAISetSlot(entity_ai, 0u, movement_pattern_figure_slot_user_index, figure_kind, figure_slot);
				return eax;
			}
			break;
		}
		movement_pattern_figure_slot_user_index_2++;
	} while ((int32_t)movement_pattern_figure_slot_user_index_2 < 6);
	ecx = MovementPatternFigureSlotUsers(0);
	if ((int32_t)ecx < 0x989680)
	{
		eax = ecx;
		movement_pattern_figure_slot_user_index = 0u;
	}
	ecx = MovementPatternFigureSlotUsers(1);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		movement_pattern_figure_slot_user_index = 1u;
	}
	ecx = MovementPatternFigureSlotUsers(2);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		movement_pattern_figure_slot_user_index = 2u;
	}
	ecx = MovementPatternFigureSlotUsers(3);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		movement_pattern_figure_slot_user_index = 3u;
	}
	ecx = MovementPatternFigureSlotUsers(4);
	if ((int32_t)ecx < (int32_t)eax)
	{
		eax = ecx;
		movement_pattern_figure_slot_user_index = 4u;
	}
	if ((int32_t)eax <= (int32_t)MovementPatternFigureSlotUsers(5))
	{
		if (movement_pattern_figure_slot_user_index != 0xFFFFFFFFu)
			eax = EntityAISetSlot(entity_ai, 0u, movement_pattern_figure_slot_user_index, figure_kind, figure_slot);
		return eax;
	}
	return EntityAISetSlot(entity_ai, 0u, 5u, figure_kind, figure_slot);
}

/* The same for the second movement pattern (MovementPatternFigure1SlotUsers,
   MovementPatternFigure1WorldPointApply's). */
uint32_t MovementPatternFigure1AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t eax = 0, ecx = 0, entity_ai = 0, figure_kind = 0, figure_slot = 0, movement_pattern_figure1_slot_user_index = 0, movement_pattern_figure1_slot_user_index_2 = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	movement_pattern_figure1_slot_user_index = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	ecx = 0x989680u;
	movement_pattern_figure1_slot_user_index_2 = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure1SlotUsers(movement_pattern_figure1_slot_user_index_2) <= 0)
		{
			movement_pattern_figure1_slot_user_index = movement_pattern_figure1_slot_user_index_2;
			if (movement_pattern_figure1_slot_user_index_2 != 0xFFFFFFFFu)
			{
				eax = EntityAISetSlot(entity_ai, 1u, movement_pattern_figure1_slot_user_index, figure_kind, figure_slot);
				return eax;
			}
			break;
		}
		movement_pattern_figure1_slot_user_index_2++;
	} while ((int32_t)movement_pattern_figure1_slot_user_index_2 < 6);
	eax = MovementPatternFigure1SlotUsers(0);
	if ((int32_t)eax < 0x989680)
	{
		ecx = eax;
		movement_pattern_figure1_slot_user_index = 0u;
	}
	eax = MovementPatternFigure1SlotUsers(1);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure1_slot_user_index = 1u;
	}
	eax = MovementPatternFigure1SlotUsers(2);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure1_slot_user_index = 2u;
	}
	eax = MovementPatternFigure1SlotUsers(3);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure1_slot_user_index = 3u;
	}
	eax = MovementPatternFigure1SlotUsers(4);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure1_slot_user_index = 4u;
	}
	if ((int32_t)ecx <= (int32_t)MovementPatternFigure1SlotUsers(5))
	{
		if (movement_pattern_figure1_slot_user_index != 0xFFFFFFFFu)
			eax = EntityAISetSlot(entity_ai, 1u, movement_pattern_figure1_slot_user_index, figure_kind, figure_slot);
		return eax;
	}
	return EntityAISetSlot(entity_ai, 1u, 5u, figure_kind, figure_slot);
}

/* Starts the AI over on the third figure, on a slot nobody holds or the least held one. */
void MovementPatternFigure2AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t eax = 0, ecx = 0, entity_ai = 0, figure_kind = 0, figure_slot = 0, movement_pattern_figure2_slot_user_index = 0, movement_pattern_figure2_slot_user_index_2 = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	movement_pattern_figure2_slot_user_index = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	ecx = 0x989680u;
	movement_pattern_figure2_slot_user_index_2 = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure2SlotUsers(movement_pattern_figure2_slot_user_index_2) <= 0)
		{
			movement_pattern_figure2_slot_user_index = movement_pattern_figure2_slot_user_index_2;
			if (movement_pattern_figure2_slot_user_index_2 != 0xFFFFFFFFu)
			{
				EntityAISetSlot(entity_ai, 2u, movement_pattern_figure2_slot_user_index, figure_kind, figure_slot);
				return;
			}
			break;
		}
		movement_pattern_figure2_slot_user_index_2++;
	} while ((int32_t)movement_pattern_figure2_slot_user_index_2 < 6);
	eax = MovementPatternFigure2SlotUsers(0);
	if ((int32_t)eax < 0x989680)
	{
		ecx = eax;
		movement_pattern_figure2_slot_user_index = 0u;
	}
	eax = MovementPatternFigure2SlotUsers(1);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure2_slot_user_index = 1u;
	}
	eax = MovementPatternFigure2SlotUsers(2);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure2_slot_user_index = 2u;
	}
	eax = MovementPatternFigure2SlotUsers(3);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure2_slot_user_index = 3u;
	}
	eax = MovementPatternFigure2SlotUsers(4);
	if ((int32_t)eax < (int32_t)ecx)
	{
		ecx = eax;
		movement_pattern_figure2_slot_user_index = 4u;
	}
	if ((int32_t)ecx <= (int32_t)MovementPatternFigure2SlotUsers(5))
	{
		if (movement_pattern_figure2_slot_user_index != 0xFFFFFFFFu)
			EntityAISetSlot(entity_ai, 2u, movement_pattern_figure2_slot_user_index, figure_kind, figure_slot);
		return;
	}
	EntityAISetSlot(entity_ai, 2u, 5u, figure_kind, figure_slot);
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
} MovementPatternFigureWorldPointApply_Locals;

/* Flies the AI to the next point of the first figure round target, taking a slot when it has none or has
   used up its eight points, and keeps that point, two radii higher, as the offset it follows at. */
uint32_t MovementPatternFigureWorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	MovementPatternFigureWorldPointApply_Locals *local = NULL;
	uint32_t entity_ai = 0, frame = 0, target_handle_2 = 0, valid = 0;
	uint32_t owner_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (MovementPatternFigureWorldPointApply_Locals *)XBOX_PTR(frame);
	owner_2 = owner;
	target_handle_2 = target_handle;
	if (target_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_ai = object;
	valid = MovementPatternFigureAdvancePoint(entity_ai);
	if (valid == 0u)
		MovementPatternFigureAssignLeastUsedSlot(entity_ai);
	eax = EntityAI_figure_slot(entity_ai);
	if ((int32_t)eax >= 0)
	{
		MovementPatternFigureGetWorldPoint(0u, eax, EntityAI_figure_point(entity_ai), frame);
		eax = owner_2;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(eax)));
		local->at_4 = (float)x87_round(x87_round(f0 + f0) + (double)local->at_4);
		eax = EntityStartFollowAtOffset(eax, entity_ai, eax, target_handle_2, frame);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
} MovementPatternFigure1WorldPointApply_Locals;

/* MovementPatternFigureWorldPointApply for the second figure. */
uint32_t MovementPatternFigure1WorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	MovementPatternFigure1WorldPointApply_Locals *local = NULL;
	uint32_t entity_ai = 0, frame = 0, target_handle_2 = 0, valid = 0;
	uint32_t owner_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (MovementPatternFigure1WorldPointApply_Locals *)XBOX_PTR(frame);
	owner_2 = owner;
	target_handle_2 = target_handle;
	if (target_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_ai = object;
	valid = MovementPatternFigureAdvancePoint(entity_ai);
	if (valid == 0u)
		MovementPatternFigure1AssignLeastUsedSlot(entity_ai);
	eax = EntityAI_figure_slot(entity_ai);
	if ((int32_t)eax >= 0)
	{
		MovementPatternFigureGetWorldPoint(1u, eax, EntityAI_figure_point(entity_ai), frame);
		eax = owner_2;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(eax)));
		local->at_4 = (float)x87_round(x87_round(f0 + f0) + (double)local->at_4);
		eax = EntityStartFollowAtOffset(eax, entity_ai, eax, target_handle_2, frame);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
} MovementPatternFigure2WorldPointApply_Locals;

/* MovementPatternFigureWorldPointApply for the third figure. */
uint32_t MovementPatternFigure2WorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	MovementPatternFigure2WorldPointApply_Locals *local = NULL;
	uint32_t entity_ai = 0, frame = 0, target_handle_2 = 0, valid = 0;
	uint32_t owner_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (MovementPatternFigure2WorldPointApply_Locals *)XBOX_PTR(frame);
	owner_2 = owner;
	target_handle_2 = target_handle;
	if (target_handle_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity_ai = object;
	valid = MovementPatternFigureAdvancePoint(entity_ai);
	if (valid == 0u)
		MovementPatternFigure2AssignLeastUsedSlot(entity_ai);
	eax = EntityAI_figure_slot(entity_ai);
	if ((int32_t)eax >= 0)
	{
		MovementPatternFigureGetWorldPoint(2u, eax, EntityAI_figure_point(entity_ai), frame);
		eax = owner_2;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(eax)));
		local->at_4 = (float)x87_round(x87_round(f0 + f0) + (double)local->at_4);
		eax = EntityStartFollowAtOffset(eax, entity_ai, eax, target_handle_2, frame);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Flies the first figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigureApply(uint32_t eax, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_3 = entity_handle;
	ObjectHandleIsAlive(entity_handle_3, &eax, &ignored, &ignored_2);
	if (eax != 0u)
		eax = MovementPatternFigureWorldPointApply(eax, entity_ai, entity_2, entity_handle_3);
	return eax;
}

/* Flies the second figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigure1Apply(uint32_t eax, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_3 = entity_handle;
	ObjectHandleIsAlive(entity_handle_3, &eax, &ignored, &ignored_2);
	if (eax != 0u)
		eax = MovementPatternFigure1WorldPointApply(eax, entity_ai, entity_2, entity_handle_3);
	return eax;
}

/* Flies the third figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigure2Apply(uint32_t eax, uint32_t ai)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = ai;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_3 = entity_handle;
	ObjectHandleIsAlive(entity_handle_3, &eax, &ignored, &ignored_2);
	if (eax != 0u)
		eax = MovementPatternFigure2WorldPointApply(eax, entity_ai, entity_2, entity_handle_3);
	return eax;
}

/* Flies the second figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigure1WorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
	if (eax != 0u)
		eax = MovementPatternFigure1WorldPointApply(eax, entity_ai, entity_2, EntityAI_assigned_target(entity_ai));
	return eax;
}

/* Flies the third figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigure2WorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
	if (eax != 0u)
		eax = MovementPatternFigure2WorldPointApply(eax, entity_ai, entity_2, EntityAI_assigned_target(entity_ai));
	return eax;
}

/* Flies the first figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigureWorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
	if (eax != 0u)
		eax = MovementPatternFigureWorldPointApply(eax, entity_ai, entity_2, EntityAI_assigned_target(entity_ai));
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	float at_4[2];
} AIMoveTowardTarget_Locals;

/* Moves an AI that is not landed toward a target, to a point short of it by standoff less four radii, by
   the path graph when it moves along paths; a point within four radii of the present destination is not
   taken. */
void AIMoveTowardTarget(uint32_t ai_data, uint32_t target_handle, uint32_t limit)
{
	AIMoveTowardTarget_Locals *local = NULL;
	uint32_t alive = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, target_handle_2 = 0, yaw_speed_ptr = 0;
	uint32_t limit_2 = 0;
	float stack = 0;
	float roll_speed = 0, turn = 0;
	double distance = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (AIMoveTowardTarget_Locals *)XBOX_PTR(frame);
	limit_2 = limit;
	entity = ai_data;
	if ((MEM8(Entity_spec_VA(entity)) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	eax = Entity_orientation_BITS(entity)[5];
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &object, &ignored, &ignored_2);
		esi = object;
	}
	else
		esi = GameObjectLastObject;
	target_handle_2 = target_handle;
	ObjectHandleIsAlive(target_handle_2, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if ((MEM8(Entity_spec_VA(entity)) & 8u) == 0u)
	{
		ObjectHandleGetPosition(target_handle_2, frame + 0x18u);
		edi = esi + 8u;
		ebx = frame + 0x18u;
		ecx = edi;
		eax = frame + 0xCu;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		VectorNormalize(frame + 0xCu, &ignored_3, &ignored64);
		distance = VectorDistance(frame + 0x18u, edi);
		stack = (float)x87_round(distance - x87_round(x87_float(limit_2) - x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) * 4.0)));
		ebx = frame + 0xCu;
		ecx = edi;
		eax = frame;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * stack);
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * stack) + FLOAT_AT(ecx));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * stack) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		yaw_speed_ptr = entity + 0x58u;
		distance = VectorDistance(frame, yaw_speed_ptr);
		if (!(x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) * 4.0) > distance))
		{
			roll_speed = local->at_4[0];
			turn = local->at_4[1];
			MEM32(yaw_speed_ptr) = local->at_0;
			Entity_roll_speed(entity) = roll_speed;
			Entity_turn(entity) = turn;
			EntityMoveAndTurnToPoint(eax, entity, esi, yaw_speed_ptr, 0x3F4CCCCDu, 0u);
		}
		g_esp = g_esp + 0x24u;
		return;
	}
	EntityFollowPathToPoint(entity, esi, target_handle_2);
	g_esp = g_esp + 0x24u;
}

/* Sends the AI all the way to the target, turned to it, by the path graph when it moves along paths. */
uint32_t AIApproachTarget(uint32_t object, uint32_t target_handle)
{
	uint32_t eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle_2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_ai = object;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	target_handle_2 = target_handle;
	ObjectHandleIsAlive(target_handle_2, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 8u) == 0u)
	{
		eax = ObjectHandleGetPosition(target_handle_2, frame);
		EntityAI_move_flags(entity_ai) |= 1u;
		eax = EntityMoveAndTurnToPoint(eax, entity_ai, entity_2, frame, 0x3F800000u, 0u);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = EntityFollowPathToPoint(entity_ai, entity_2, target_handle_2);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* When the target is alive and distance is limit or more, moves toward it as far as limit
   (AIMoveTowardTarget); says whether it did. */
uint32_t AIMoveTowardTargetIfBeyond(uint32_t object, uint32_t limit, uint32_t target_handle, uint32_t distance)
{
	uint32_t alive = 0, entity = 0, ignored = 0, ignored_2 = 0, limit_2 = 0, target_handle_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	target_handle_2 = target_handle;
	ObjectHandleIsAlive(target_handle_2, &alive, &ignored, &ignored_2);
	if (alive == 0u || !(x87_float(distance) >= x87_float(limit)))
		return 0u;
	entity = object_2;
	Entity_velocity_BITS(entity)[1] |= 6u;
	limit_2 = limit;
	AIMoveTowardTarget(entity, target_handle_2, limit_2);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} AIStartLanding_Locals;

/* For the level's "AI Land" action: unless the AI has landed already, takes it off its path, sends it to
   the landing node (by the path graph when it moves along paths), turned to the node's heading, and
   leaves orders for its arrival. */
void AIStartLanding(uint32_t object, uint32_t owner_entity, uint32_t point)
{
	AIStartLanding_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edi = 0, entity = 0, entity_ai = 0, frame = 0, ignored = 0;
	uint32_t point_2 = 0, owner_entity_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIStartLanding_Locals *)XBOX_PTR(frame);
	owner_entity_2 = owner_entity;
	point_2 = point;
	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	AILeavePath(entity_ai);
	eax = EntityAI_flags(entity_ai);
	edi = point_2;
	entity = owner_entity_2;
	if ((eax & 0x40u) == 0u)
	{
		if ((eax & 8u) == 0u)
			EntityMoveAndTurnToPoint(eax, entity_ai, entity, edi, 0x3F800000u, 0x40400000u);
		else
		{
			EntityAI_state_flags(entity_ai) |= 0x400000u;
			EntityStepAlongPath(eax, entity_ai, entity, edi);
		}
	}
	MatrixGetHeadingPitchRoll(edi + 0xCu, frame, frame + 4u, frame + 8u);
	VectorSetFromHeadingPitch(frame + 0xCu, local->at_0, local->at_4);
	EntityReplaceTurnToTargetSteering(ignored, EntityAI_owner(entity_ai), entity, frame + 0xCu, 0u);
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

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} AIStartTakeOff_Locals;

/* For the level's "AI TakeOff" action: takes the AI off its path, clears its landed flag, sends it to
   the take-off node (by the path graph when it moves along paths), turned to the node's heading, and
   leaves orders for its arrival. */
void AIStartTakeOff(uint32_t object, uint32_t owner_entity, uint32_t point)
{
	AIStartTakeOff_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, entity = 0, entity_ai = 0, flags = 0, frame = 0, ignored = 0;
	uint32_t point_2 = 0, owner_entity_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIStartTakeOff_Locals *)XBOX_PTR(frame);
	owner_entity_2 = owner_entity;
	point_2 = point;
	entity_ai = object;
	AILeavePath(entity_ai);
	ebx = point_2;
	entity = owner_entity_2;
	flags = EntityAI_flags(entity_ai) & ~0x40u;
	eax = flags;
	EntityAI_flags(entity_ai) = flags;
	if (0u == 0u)
	{
		if ((eax & 8u) == 0u)
			EntityMoveAndTurnToPoint(eax, entity_ai, entity, ebx, 0x3F800000u, 0x40400000u);
		else
		{
			EntityAI_state_flags(entity_ai) |= 0x400000u;
			EntityStepAlongPath(eax, entity_ai, entity, ebx);
		}
	}
	MatrixGetHeadingPitchRoll(ebx + 0xCu, frame, frame + 4u, frame + 8u);
	VectorSetFromHeadingPitch(frame + 0xCu, local->at_0, local->at_4);
	EntityReplaceTurnToTargetSteering(ignored, EntityAI_owner(entity_ai), entity, frame + 0xCu, 0u);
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
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
		entity_ai = AIStartActivity(entity_ai, 2u);
	return entity_ai;
}

/* The MoveWithinBattleRange and MoveWithinRange_AttendActivityRad action: unless told to stay, starts
   activity 2 and moves toward a live target while it is farther than the lesser of battle_range and the
   gun's range. */
uint32_t AIActionMoveWithinRange(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u)
		return eax;
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_2 = entity_handle;
	ObjectHandleIsAlive(entity_handle_2, &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return eax;
	eax = AIStartActivity(entity_ai, 2u);
	if (eax == 0u)
		return eax;
	gun_spec = Entity_gun_spec(entity_2);
	if (gun_spec == 0u)
	{
		eax = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)(double)(int32_t)EntityAI_battle_range(entity_ai)), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
		return eax;
	}
	range = WeaponSpec_range(gun_spec);
	if (FLOAT_AT(range) == 0.0f)
	{
		eax = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)(double)(int32_t)EntityAI_battle_range(entity_ai)), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
		return eax;
	}
	f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
	if (!(f0 < FLOAT_AT(range)))
		return AIMoveTowardTargetIfBeyond(entity_ai, MEM32(range), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
	return AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)f0), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
}

/* The MoveTowardsTarget_NotVisible rules' action: unless told to stay, starts activity 2 and moves in
   until as near as the gun's minimum range (at most battle_range), or, with none, two radii. */
uint32_t AIActionMoveTowardsTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, gun_spec = 0, min_range = 0, radius = 0, spec = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
		{
			eax = ObjectGetTargetHandle(entity_2);
			entity_handle = eax;
			if (entity_handle != 0u)
			{
				eax = AIStartActivity(entity_ai, 2u);
				if (eax == 0u)
					return eax;
				gun_spec = Entity_gun_spec(entity_2);
				if (gun_spec != 0u)
				{
					min_range = WeaponSpec_min_range(gun_spec);
					if (FLOAT_AT(min_range) > 0.0f)
					{
						f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
						if (!(f0 < FLOAT_AT(min_range)))
							return AIMoveTowardTargetIfBeyond(entity_ai, MEM32(min_range), entity_handle, EntityAI_target_distance_BITS(entity_ai));
						return AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)f0), entity_handle, EntityAI_target_distance_BITS(entity_ai));
					}
				}
				spec = Entity_spec(entity_2);
				if (spec != 0u)
				{
					radius = EntitySpec_radius(spec);
					if (radius == 0u || !(FLOAT_AT(radius) > 0.0f))
					{
						eax = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(entity_ai) * 0.25)), entity_handle, EntityAI_target_distance_BITS(entity_ai));
						return eax;
					}
					f0 = FLOAT_AT(radius);
					return AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)x87_round(f0 + f0)), entity_handle, EntityAI_target_distance_BITS(entity_ai));
				}
				eax = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(entity_ai) * 0.25)), entity_handle, EntityAI_target_distance_BITS(entity_ai));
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
	uint32_t entity_2 = 0, random_number = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && Entity_lock_count(entity_2) > 1)
		{
			eax = Entity_target_handle(entity_2);
			if (eax == 0u)
			{
				random_number = vcRandom();
				eax = EntityHoldTarget(entity_2, Entity_lock_targets(entity_2)[1], x86_urem64(0u, random_number, 0x96u) + 0x12Cu);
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
	uint32_t choose_weapon = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
			return eax;
		entity_handle = ObjectGetTargetHandle(entity_2);
		entity_handle_2 = entity_handle;
		if (EntityAI_fire_on_target(entity_ai) == 0u)
		{
			choose_weapon = EntityAI_choose_weapon(entity_ai);
			if (choose_weapon != 0u)
				x86_icall(choose_weapon, 0x000AB1A8u, 0x000AB1AAu, 2, entity_ai, entity_2);
		}
		eax = HandleIsValidTarget(entity_handle_2);
		if (eax != 0u)
		{
			eax = EntityAI_fire_on_target(entity_ai);
			if (eax != 0u)
			{
				EntityFaceTarget(EntityAI_owner(entity_ai), entity_2, entity_handle_2);
				eax = AIRollSkillChance(entity_ai);
				if (eax != 0u)
					eax = x86_icall(EntityAI_fire_on_target(entity_ai), 0x000AB1DDu, 0x000AB1E3u, 1, entity_ai);
			}
		}
	}
	return eax;
}

/* The AI script's action 0x08 (rule LookAround): the entity looks about (EntityStartLookAround). */
uint32_t AIActionLookAround(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, entity_2 = 0;

	eax = ai;
	if (eax != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && (MEM8(EntityAI_state_flags_VA(eax)) & 5u) == 0u)
		{
			eax = EntityAI_owner(eax);
			eax = EntityStartLookAround(eax, eax, entity_2);
		}
	}
	return eax;
}

/* The FollowPath action: starts the AI along its path (AIStartFollowPath), unless it is told to stay. */
uint32_t AIActionFollowPath(uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
		entity_ai = AIStartFollowPath(entity_ai, entity);
	return entity_ai;
}

/* The ReturnToOrigin action: unless told to stay, starts activity 2, makes origin the destination and
   goes there. */
uint32_t AIActionReturnToOrigin(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t destination = 0, entity_2 = 0, entity_ai = 0, state_flags = 0;
	uint32_t entity_3 = 0;
	float origin = 0;

	entity_3 = entity;
	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
	{
		eax = AIStartActivity(entity_ai, 2u);
		if (eax != 0u)
		{
			origin = EntityAI_origin(entity_ai)[0];
			entity_2 = entity_3;
			destination = entity_ai + 0x58u;
			EntityAI_destination(entity_ai)[1] = EntityAI_origin(entity_ai)[1];
			state_flags = EntityAI_state_flags(entity_ai);
			MEMF(destination) = origin;
			EntityAI_destination(entity_ai)[2] = EntityAI_origin(entity_ai)[2];
			EntityAI_state_flags(entity_ai) = state_flags & ~0x10u;
			EntityUpdateMovement(entity_ai, entity_2, destination);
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
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(eax, entity_ai, 0xBu);
		eax = AIRestartTimers(entity_ai);
	}
	return eax;
}

/* Action 0x21, in no rule of aidata.spt, and what the code itself stops an AI with: ends its move
   steering, makes where it is its destination and starts activity 0. */
uint32_t AIActionStop(uint32_t eax, uint32_t ai)
{
	uint32_t entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, state_flags = 0;
	float destination = 0, destination_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return eax;
	SteeringDestroy(EntityAI_owner(entity_ai), 0u, 1u);
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	destination = Entity_position(entity)[0];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination(entity_ai)[0] = destination;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	destination_2 = Entity_position(entity)[1];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination(entity_ai)[1] = destination_2;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	state_flags = (EntityAI_state_flags(entity_ai) & ~0x40004u) | 0x10u;
	EntityAI_destination(entity_ai)[2] = Entity_position(entity)[2];
	EntityAI_state_flags(entity_ai) = state_flags;
	AIStartActivity(entity_ai, 0u);
	eax = EntityAI_state_flags(entity_ai) | 0x100u;
	EntityAI_state_flags(entity_ai) = eax;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[4];
} AIActionAlertCallStrike_Locals;

/* The AI script's action 0x22 (rule AlertCallStrike): while the AI has strikes left by its skill
   (AIGetStrikeLimitBySkill) and is not already calling, sends its owner message 0x3EC with 1 and marks
   it calling. */
uint32_t AIActionAlertCallStrike(uint32_t eax, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3)
{
	AIActionAlertCallStrike_Locals *local = NULL;
	uint32_t eax_2 = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (AIActionAlertCallStrike_Locals *)XBOX_PTR(frame);
	local->at_0[0] = arg0;
	local->at_0[1] = arg1;
	local->at_0[2] = arg2;
	local->at_0[3] = arg3;
	esi = local->at_0[0];
	if (esi != 0u)
	{
		eax = AIGetStrikeLimitBySkill(esi);
		if ((int32_t)MEM32(esi + 0x2E8u) < (int32_t)eax && (MEM8(esi + 4u) & 8u) == 0u)
		{
			eax_2 = MEM32(esi + 0x44u);
			local->at_0[0] = 1u;
			GameObjectSendMessage(0x3ECu, eax_2, eax_2, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
			eax = MEM32(esi + 4u) | 8u;
			MEM32(esi + 4u) = eax;
		}
	}
	g_esp = g_esp + 0x10u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t object;
	uint32_t at_8[3];
} AIActionCallStrike_Locals;

/* The AI script's action 0x23 (rule CallStrike): ends the call AIActionAlertCallStrike began: counts the
   strike, sends the owner message 0x3EC with 0 and calls the nearest spawn group in
   (AICallStrikeOnNearestSpawnGroup). */
uint32_t AIActionCallStrike(uint32_t eax, uint32_t arg0, uint32_t arg1, uint32_t arg2, uint32_t arg3, uint32_t arg4)
{
	AIActionCallStrike_Locals *local = NULL;
	uint32_t eax_2 = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (AIActionCallStrike_Locals *)XBOX_PTR(frame);
	local->at_0 = arg0;
	local->object = arg1;
	local->at_8[0] = arg2;
	local->at_8[1] = arg3;
	local->at_8[2] = arg4;
	esi = local->at_0;
	if (esi != 0u)
	{
		edi = MEM32(esi + 0x2E8u);
		eax = AIGetStrikeLimitBySkill(esi);
		if ((int32_t)edi < (int32_t)eax)
		{
			eax = MEM32(esi + 4u);
			if ((eax & 8u) != 0u)
			{
				MEM32(esi + 4u) = eax & ~8u;
				eax_2 = MEM32(esi + 0x44u);
				MEM32(esi + 0x2E8u) = edi + 1u;
				local->at_0 = 0u;
				GameObjectSendMessage(0x3ECu, eax_2, eax_2, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
				eax = AICallStrikeOnNearestSpawnGroup(MEM32(esi + 0x44u), local->object);
				MEM32(esi + 0x2ECu) = 0u;
			}
		}
	}
	g_esp = g_esp + 0x14u;
	return eax;
}

/* When assigned_target is an entity, takes that entity's target as the AI's own, or, when it has none,
   its AI's last_hostile. */
void AITakeLinkedTarget(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, assigned_target = 0, eax = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_4 = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target == 0u || entity == 0u || (assigned_target & 0x7C0000u) != 0x80000u)
			return;
		if (assigned_target != GameObjectLastHandle)
			GameObjectFromHandle(assigned_target, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		eax = ObjectGetTargetHandle(eax);
		if (eax != 0u)
		{
			AISetTarget(entity_ai, eax);
			return;
		}
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target != GameObjectLastHandle)
			GameObjectFromHandle(assigned_target, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		entity_ai_2 = EntityGetAI(eax);
		entity_ai_4 = entity_ai_2;
		if (entity_ai_4 != 0u)
		{
			ObjectHandleIsAlive(EntityAI_last_hostile(entity_ai_4), &alive, &ignored, &ignored_2);
			if (alive != 0u)
			{
				eax = EntityAI_last_hostile(entity_ai_4);
				if (eax != 0u)
				{
					AISetTarget(entity_ai, eax);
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
	uint32_t assigned_target = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, state_category = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return;
	assigned_target = EntityAI_assigned_target(entity_ai);
	entity_2 = entity;
	if (assigned_target != 0u)
		L_0AB624 = true;
	else if (EntityAI_target_type(entity_ai) >= 0)
	{
		EntitySelectTarget(entity_ai, entity_2);
		assigned_target = EntityAI_assigned_target(entity_ai);
		L_0AB624 = assigned_target != 0u;
	}
	if (L_0AB624)
	{
		if (EntityAI_target(entity_ai) == assigned_target)
			return;
		ObjectHandleIsAlive(assigned_target, &assigned_target, &ignored, &ignored_2);
		if (assigned_target == 0u)
		{
			EntityAI_assigned_target(entity_ai) = assigned_target;
			if (EntityAI_target_type(entity_ai) < 0)
			{
				EntityAI_target_flags(entity_ai) &= ~8u;
				return;
			}
			EntitySelectTarget(entity_ai, entity_2);
			if (EntityAI_assigned_target(entity_ai) == 0u)
				return;
		}
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 8u) != 0u)
		{
			state_category = AIGetStateCategory(entity_ai);
			if (state_category != 2u)
				AIRequestState(state_category, entity_ai, 3u);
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
	uint32_t alert = 0, eax_2 = 0, entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u || (MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
		return eax;
	alert = AIUpdateAlert(entity_ai);
	if (alert != 0u)
	{
		eax_2 = EntityAI_flags(entity_ai);
		if ((eax_2 & 8u) == 0u)
		{
			if ((eax_2 & 0x10u) == 0u)
			{
				eax = EntityAI_target(entity_ai);
				eax = EntityStartStrafeAttack(eax, EntityAI_owner(entity_ai), entity_2, eax, 0x3F800000u, 0u);
				return eax;
			}
			eax_2 = EntityStartStrafeAttack(eax_2, EntityAI_owner(entity_ai), entity_2, EntityAI_target(entity_ai), 0x3F800000u, 1u);
			return eax_2;
		}
		eax = Entity_move_steering(entity_2);
		if (eax != 0u)
			return eax;
		eax = AIMoveToNodeInSight(entity_ai, EntityAI_target(entity_ai));
		zero = eax == 0u;
		if (zero == 0u)
			return eax;
		eax = AIActionStop(eax, entity_ai);
		return eax;
	}
	eax = Entity_move_steering(entity_2);
	if (eax == 0u)
		return eax;
	eax &= 0x3F800u;
	zero = eax - 0x2800u == 0u;
	if (zero == 0u)
		return eax;
	eax = AIActionStop(eax, entity_ai);
	return eax;
}

/* The AI script's action 0x26 (the table at 0x1B1BB8), which no rule of aidata.spt uses: resolves the
   entity's target handle (ObjectGetTargetHandle) and moves it toward it (AIApproachTarget). */
uint32_t AIActionApproachTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, entity_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity_handle = ObjectGetTargetHandle(eax);
			eax = AIApproachTarget(entity_ai, entity_handle);
		}
	}
	return eax;
}

/* The Go_PreviousState_Timer_15 action: asks for the state the behaviour was in before (previous_state)
   and starts the timers over. */
uint32_t AIActionGoPreviousState(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0, previous_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		previous_state = AIGetPreviousState(entity_ai);
		AIRequestState(previous_state, entity_ai, previous_state);
		eax = AIRestartTimers(entity_ai);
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
		AIState_rules(ai_state)[(int32_t)rule_count] = rule;
		AIState_rule_count(ai_state)++;
		return;
	}
}

/* The state's rule in slot index, or 0 past rule_count; notes the slot as the one last handed out. */
uint32_t AIStateGetRule(uint32_t state, uint32_t index)
{
	uint32_t ai_state = 0, index_2 = 0;

	ai_state = state;
	if (ai_state != 0u)
	{
		index_2 = index;
		if ((int32_t)index_2 >= 0 && (int32_t)index_2 < 0x1E && (int32_t)index_2 < AIState_rule_count(ai_state))
		{
			AIState_rule_cursor(ai_state) = index_2;
			return AIState_rules(ai_state)[(int32_t)index_2];
		}
	}
	return 0u;
}

/* The number in AIRules of the rule called name, case aside, or -1. */
uint32_t AIRuleFindByName(uint32_t name)
{
	uint16_t esi = 0;
	uint32_t ai_rule_index = 0, eax = 0, name_2 = 0;

	esi = 0u;
	if (AIRuleCount <= 0)
		return 0xFFFFFFFFu;
	name_2 = name;
	ai_rule_index = 0u;
	for (;;)
	{
		eax = x86_call(crt_stricmp, 0x000AB845u, 2, AIRule_name_VA(AIRules(ai_rule_index)), name_2);
		if (eax == 0u)
			break;
		esi++;
		ai_rule_index = (int16_t)esi;
		if (AIRuleCount <= (int32_t)ai_rule_index)
			return 0xFFFFFFFFu;
	}
	return (int16_t)esi;
}

/* Empties the 200 AIRules (no action, no conditions, no name) and zeroes AIRuleCount. */
uint32_t AIRulesClear(void)
{
	uint32_t ai_rule_action_function_ptr = 0, eax = 0, ebx = 0, edi = 0;

	ai_rule_action_function_ptr = AIRule_action_function_VA(AIRules_VA);
	ebx = 0u;
	do
	{
		eax = ai_rule_action_function_ptr - 0x14u;
		if (eax != 0u)
		{
			edi = ai_rule_action_function_ptr - 0x14u;
			eax = AIRuleClearConditions(edi);
			MEM32(ai_rule_action_function_ptr - 0x10u) = ebx;
			MEM32(ai_rule_action_function_ptr) = ebx;
			MEM32(ai_rule_action_function_ptr + 0x34u) = ebx;
			MEM32(edi) = ebx;
			MEM32(ai_rule_action_function_ptr - 8u) = ebx;
			MEM32(ai_rule_action_function_ptr - 0xCu) = 0xFFFFFFFFu;
			MEM8(ai_rule_action_function_ptr + 0x38u) = ebx;
			MEM32(ai_rule_action_function_ptr - 4u) = ebx;
		}
		ai_rule_action_function_ptr += 0xB0u;
	} while ((int32_t)ai_rule_action_function_ptr < 0x259A54);
	AIRuleCount = ebx;
	return eax;
}

/* The TurnTowardsSound action: while timer is under 331, starts activity 16 and turns the entity to
   move_destination, where the sound came from; after that it stops the AI and its steerings. */
uint32_t AIActionTurnTowardsSound(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0;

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
		eax = AIStartActivity(entity_ai, 0x10u);
		if (eax == 0u)
			return eax;
		eax = EntityReplaceTurnToTargetSteering(eax, EntityAI_owner(entity_ai), entity_2, entity_ai + 0x64u, 0u);
		return eax;
	}
	eax = AIGetActivity(entity_ai);
	if (eax != 0x10u)
		return eax;
	AIActionStop(eax, entity_ai);
	return SteeringDestroy(EntityAI_owner(entity_ai), 1u, 1u);
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
} AIActionFindNearestTarget_Locals;

/* Action 0x2E, in no rule of aidata.spt: finds, of the level's paths, the one whose node is nearest the
   target with a clear line to it, and keeps it where nothing reads it. */
uint32_t AIActionFindNearestTarget(uint32_t ai, uint32_t entity)
{
	AIActionFindNearestTarget_Locals *local = NULL;
	uint32_t ebp = 0, edi = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, own_part = 0, radius = 0, ray_clear = 0, spec = 0;
	uint32_t entity_ai_2 = 0, stack = 0, entity_3 = 0, ai_2 = 0;
	double distance = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIActionFindNearestTarget_Locals *)XBOX_PTR(frame);
	ai_2 = ai;
	entity_3 = entity;
	entity_ai = ai;
	i = 0u;
	entity_ai_2 = 0u;
	stack = 0x49742400u;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != i && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 5u) == 0u)
		{
			entity_handle = ObjectGetTargetHandle(entity_2);
			entity_handle_2 = entity_handle;
			ObjectHandleIsAlive(entity_handle_2, &entity_ai, &ignored, &ignored_2);
			if (entity_ai != 0u)
			{
				entity_ai = ObjectHandleGetPosition(entity_handle_2, frame + 0xCu);
				edi = GameObjectFamily_types(GameObjectFamilies(11))[22];
				ebp = MEM32(edi + 0x28u);
				if ((int32_t)ebp <= 0)
				{
					g_esp = g_esp + 0x18u;
					return entity_ai;
				}
				do
				{
					esi = MEM32((MEM32(edi) + 0x1Cu) * i + MEM32(edi + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						own_part = NodeGetOwnPart(esi);
						if (own_part != 0u)
						{
							local->at_0 = MEM32(own_part);
							local->at_4.u = MEM32(own_part + 4u);
							local->at_8 = MEM32(own_part + 8u);
							spec = Entity_spec(entity_3);
							if (spec != 0u)
							{
								radius = EntitySpec_radius(spec);
								if (radius != 0u)
									local->at_4.f = (float)x87_round(x87_float(local->at_4.u) + FLOAT_AT(radius));
							}
							ray_clear = SceneRaycastIsClear(frame, frame + 0xCu);
							if (ray_clear != 0u)
							{
								distance = VectorDistance(frame, frame + 0xCu);
								if (distance < x87_float(stack))
								{
									stack = float_to_bits((float)distance);
									entity_ai_2 = esi;
								}
							}
						}
					}
					i++;
				} while ((int32_t)i < (int32_t)ebp);
				entity_ai = entity_ai_2;
				if (entity_ai != 0u)
					MEM32(ai_2 + 0x48u) = entity_ai;
			}
		}
	}
	g_esp = g_esp + 0x18u;
	return entity_ai;
}

/* The Flee_ReversePath action: stops the AI and puts it on its path again, running it the other way. */
uint32_t AIActionFleeReversePath(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, state_flags = 0;
	uint32_t state_flags_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	eax = entity;
	if (eax == 0u || EntityAI_path(entity_ai) == 0u)
		return eax;
	AIActionStop(eax, entity_ai);
	state_flags = EntityAI_state_flags(entity_ai);
	state_flags_2 = state_flags;
	if (((state_flags >> 8) & 2u) == 0u)
	{
		eax = AIAssignPath(entity_ai, EntityAI_path(entity_ai), 0xFFFFFFFFu, state_flags_2);
		return eax;
	}
	return AIAssignPath(entity_ai, EntityAI_path(entity_ai), 1u, state_flags_2);
}

/* The AI script's action 0x28 (rule MaintainDist): with the target under 50 away, stops the AI and
   starts activity 15: an AI that moves along paths goes to a path node (EntityFollowPathNearTarget), any
   other backs off (AIStartMaintainDist). */
uint32_t AIActionMaintainDist(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0;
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
	eax = AIStartActivity(entity_ai, 0xFu);
	if (eax == 0u)
		return eax;
	eax = ObjectGetTargetHandle(entity_2);
	entity_handle = eax;
	eax = AIActionStop(eax, entity_ai);
	eax = (eax & ~0xFFu) | MEM8(EntityAI_flags_VA(entity_ai));
	if ((eax & 8u) != 0u)
		return EntityFollowPathNearTarget(entity_ai, 0x42480000u, entity_handle);
	eax = AIStartMaintainDist(eax, EntityAI_owner(entity_ai), entity_2, entity_handle, 0x3F4CCCCDu);
	return eax;
}

/* The GoIdle_NoTarget, GoIdle_TimedOut and GoIdle_HaveReturned action: forgets the target, asks for Idle
   and starts the timers over. */
uint32_t AIActionGoIdle(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		EntityAI_target(entity_ai) = 0u;
		AIRequestState(eax, entity_ai, 1u);
		eax = AIRestartTimers(entity_ai);
	}
	return eax;
}

/* The AI script's action 0x0E (aidata.spt, the table at 0x1B1BB8), the rules GoAlerted and
   GoAlert_TargetWithinActivityRange. Enters AI state 2, Alert (AIRequestState), unless
   AIGetStateCategory says it is there. */
uint32_t AIActionGoAlert(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = AIGetStateCategory(entity_ai);
		if (eax == 1u)
			eax = AIRequestState(eax, entity_ai, 2u);
	}
	return eax;
}

/* The GoAttacking rules' action: asks for Attack and starts second_timer over, timer running on. */
uint32_t AIActionGoAttack(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, timer = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			AIRequestState(eax, entity_ai, 3u);
			timer = EntityAI_timer(entity_ai);
			eax = AIRestartTimers(entity_ai);
			EntityAI_timer(entity_ai) = timer;
		}
	}
	return eax;
}

/* The AI script's action 0x10 (aidata.spt, the table at 0x1B1BB8), the rule GoPursue. Enters AI state 8,
   Pursue (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoPursue(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_state_flags(entity_ai);
		if ((eax & 1u) == 0u && (eax & 0x20000u) == 0u)
		{
			AIRequestState(eax, entity_ai, 8u);
			eax = AIRestartTimers(entity_ai);
		}
	}
	return eax;
}

/* The AI script's action 0x11 (aidata.spt, the table at 0x1B1BB8), the rule GoSearch_TargetOutOfRange.
   Enters AI state 9, Search (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoSearch(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = EntityAI_state_flags(entity_ai);
		if ((eax & 1u) == 0u && (eax & 0x20000u) == 0u)
		{
			AIRequestState(eax, entity_ai, 9u);
			eax = AIRestartTimers(entity_ai);
		}
	}
	return eax;
}

/* The GoReturn_NoTarget and GoReturn_HaveGoneTooFar action: forgets the target, asks for Return and
   starts the timers over. */
uint32_t AIActionGoReturn(uint32_t eax, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		eax = ((int32_t)EntityAI_owner(entity_ai) >> 11) & 0x7Fu;
		if (eax != 0x29u && eax != 0x37u)
		{
			eax = EntityAI_state_flags(entity_ai);
			if ((eax & 1u) == 0u && (EntityAI_path(entity_ai) == 0u || (eax & 0x20000u) == 0u))
			{
				EntityAI_target(entity_ai) = 0u;
				AIRequestState(eax, entity_ai, 7u);
				eax = AIRestartTimers(entity_ai);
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
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(eax, entity_ai, 4u);
		AIRestartTimers(entity_ai);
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
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(eax, entity_ai, 5u);
		eax = AIRestartTimers(entity_ai);
	}
	return eax;
}

/* The AI script's action 0x15 (table slot 0x1B1C0C), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 10, one no behaviour of the file has (category 1, with Idle, Return and
   Pause): AIRequestState(ai, 10) and AIRestartTimers. */
uint32_t AIActionGoState10(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(eax, entity_ai, 0xAu);
		eax = AIRestartTimers(entity_ai);
	}
	return eax;
}

/* The AI script's action 0x16 (table slot 0x1B1C10), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 12, one no behaviour of the file has (category 3): AIRequestState(ai, 12)
   and AIRestartTimers. */
uint32_t AIActionGoState12(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(eax, entity_ai, 0xCu);
		eax = AIRestartTimers(entity_ai);
	}
	return eax;
}

/* The AI script's action 0x17 (table slot 0x1B1C14), which no rule of aidata.spt uses: starts activity
   6, the one AIActionFollowMovementPattern starts, and when it is taken steps path_node by one if the AI
   holds a path (+0xC8), then AIRestartTimers. */
uint32_t AIActionStartMovementPatternNextNode(uint32_t eax, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		eax = AIStartActivity(entity_ai, 6u);
		if (eax != 0u)
		{
			if (EntityAI_path(entity_ai) != 0u)
				EntityAI_path_node(entity_ai)++;
			eax = AIRestartTimers(entity_ai);
		}
	}
	return eax;
}

/* The AI script's action 0x1D (the table at 0x1B1BB8), which no rule of aidata.spt uses: sends the owner
   the parameter mode as an integer with EntityRequestMode, what the level's "AI Set Transform" action
   does. */
uint32_t AIActionSetTransform(uint32_t eax, uint32_t ai, uint32_t mode)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
		eax = EntityRequestMode(EntityAI_owner(entity_ai), x87_ftol(x87_float(mode)));
	return eax;
}

/* Action 0x2C, in no rule of aidata.spt: starts activity 6 on the assigned_target and, by the parameter,
   follows it 150 ahead (1), at a random offset (2) or flies the figure its speed calls for round it (3). */
uint32_t AIActionMovementPatternByMode(uint32_t eax, uint32_t ai, uint32_t mode)
{
	uint32_t assigned_target_2 = 0, eax_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;
	uint32_t entity_ai_3 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double dot = 0, t4 = 0, t5 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return eax;
	eax = EntityAI_state_flags(entity_ai);
	if ((eax & 1u) != 0u || (eax & 0x20000u) != 0u)
		return eax;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &eax, &ignored, &ignored_2);
	if (eax == 0u)
		return eax;
	eax = AIStartActivity(entity_ai, 6u);
	if (eax == 0u)
		return eax;
	t1 = x87_ftol(x87_float(mode));
	eax_2 = t1 - 1u;
	if (t1 == 1u)
	{
		eax = AIFollowAssignedTargetAtOffset(entity_ai);
		return eax;
	}
	t2 = eax_2;
	eax_2 = t2 - 1u;
	if (t2 == 1u)
		return AIFollowAssignedTargetAtRandomOffset(entity_ai);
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
		entity_ai_3 = entity_ai;
		eax = ObjectApplyMovementPatternFigureWorldPoint(eax, entity_ai_3);
		return eax;
	}
	if (assigned_target_2 != GameObjectLastHandle)
		GameObjectFromHandle(assigned_target_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	eax += 0x14u;
	dot = Vector3DotProduct(eax, eax);
	t4 = 2.25e+04;
	entity_ai_3 = entity_ai;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(dot, t4, 1u);
	if (dot > t4)
	{
		eax = ObjectApplyMovementPatternFigure2WorldPoint(eax, entity_ai_3);
		return eax;
	}
	t5 = 5625.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(dot, t5, 0u);
	if (!(dot > t5))
	{
		eax = ObjectApplyMovementPatternFigureWorldPoint(eax, entity_ai_3);
		return eax;
	}
	eax = ObjectApplyMovementPatternFigure1WorldPoint(eax, entity_ai_3);
	return eax;
}

/* The FollowMovementPattern action: starts activity 6 on the target and, by the parameter, follows it
   150 ahead (1), at a random offset (2) or, as the file asks, flies a figure round it (3): which one by
   the target's speed (over 150, over 75, slower or a player). */
uint32_t AIActionFollowMovementPattern(uint32_t esi, uint32_t edi, uint32_t ai, uint32_t entity, uint32_t mode)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double dot = 0, t4 = 0, t5 = 0;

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
	entity_handle = ObjectGetTargetHandle(MEM32(g_esp + 4u));
	entity_handle_2 = entity_handle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = entity_handle_2;
	ObjectHandleIsAlive(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
	eax = AIStartActivity(MEM32(g_esp), MEM32(g_esp + 4u));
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
		eax = AIFollowTargetAtOffset(MEM32(g_esp));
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
		eax = AIFollowTargetAtRandomOffset(MEM32(g_esp));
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
	eax = ((int32_t)entity_handle_2 >> 18) & 0x1Fu;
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
		eax = ObjectTargetMovementPatternFigureApply(eax, MEM32(g_esp));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	if (entity_handle_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_handle_2;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	eax += 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	dot = Vector3DotProduct(MEM32(g_esp), MEM32(g_esp + 4u));
	t4 = 2.25e+04;
	g_esp = g_esp + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(dot, t4, 1u);
	if (!(dot > t4))
	{
		t5 = 5625.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(dot, t5, 0u);
		if (!(dot > t5))
		{
			eax = ObjectTargetMovementPatternFigureApply(eax, MEM32(g_esp));
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return eax;
		}
		eax = ObjectTargetMovementPatternFigure1Apply(eax, MEM32(g_esp));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return eax;
	}
	eax = ObjectTargetMovementPatternFigure2Apply(eax, MEM32(g_esp));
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
	uint32_t file_2 = 0;

	file_2 = file;
	gcAIDataReadRules(file_2);
	gcAIDataReadStates(file_2);
	gcAIDataReadBehaviours(file_2);
	gcAIDataReadThemes(file_2);
	return 1u;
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
			FormationTemplate_offsets(formation_template)[0] = FormationTemplate_offsets(formation_template_2)[0];
			FormationTemplate_offsets(formation_template)[1] = FormationTemplate_offsets(formation_template_2)[1];
			FormationTemplate_offsets(formation_template)[2] = FormationTemplate_offsets(formation_template_2)[2];
			FormationTemplate_offsets(formation_template)[3] = FormationTemplate_offsets(formation_template_2)[3];
			FormationTemplate_offsets(formation_template)[4] = FormationTemplate_offsets(formation_template_2)[4];
			FormationTemplate_offsets(formation_template)[5] = FormationTemplate_offsets(formation_template_2)[5];
			FormationTemplate_offsets(formation_template)[6] = FormationTemplate_offsets(formation_template_2)[6];
			FormationTemplate_offsets(formation_template)[7] = FormationTemplate_offsets(formation_template_2)[7];
			FormationTemplate_offsets(formation_template)[8] = FormationTemplate_offsets(formation_template_2)[8];
			FormationTemplate_offsets(formation_template)[9] = FormationTemplate_offsets(formation_template_2)[9];
			FormationTemplate_offsets(formation_template)[10] = FormationTemplate_offsets(formation_template_2)[10];
			FormationTemplate_offsets(formation_template)[11] = FormationTemplate_offsets(formation_template_2)[11];
			FormationTemplate_offsets(formation_template)[12] = FormationTemplate_offsets(formation_template_2)[12];
			FormationTemplate_offsets(formation_template)[13] = FormationTemplate_offsets(formation_template_2)[13];
			FormationTemplate_offsets(formation_template)[14] = FormationTemplate_offsets(formation_template_2)[14];
			FormationTemplate_offsets(formation_template)[15] = FormationTemplate_offsets(formation_template_2)[15];
			FormationTemplate_offsets(formation_template)[16] = FormationTemplate_offsets(formation_template_2)[16];
			FormationTemplate_offsets(formation_template)[17] = FormationTemplate_offsets(formation_template_2)[17];
			FormationTemplate_offsets(formation_template)[18] = FormationTemplate_offsets(formation_template_2)[18];
			FormationTemplate_offsets(formation_template)[19] = FormationTemplate_offsets(formation_template_2)[19];
			FormationTemplate_offsets(formation_template)[20] = FormationTemplate_offsets(formation_template_2)[20];
			FormationTemplate_offsets(formation_template)[21] = FormationTemplate_offsets(formation_template_2)[21];
			FormationTemplate_offsets(formation_template)[22] = FormationTemplate_offsets(formation_template_2)[22];
			FormationTemplate_offsets(formation_template)[23] = FormationTemplate_offsets(formation_template_2)[23];
			FormationTemplate_offsets(formation_template)[24] = FormationTemplate_offsets(formation_template_2)[24];
			FormationTemplate_offsets(formation_template)[25] = FormationTemplate_offsets(formation_template_2)[25];
			FormationTemplate_offsets(formation_template)[26] = FormationTemplate_offsets(formation_template_2)[26];
			FormationTemplate_offsets(formation_template)[27] = FormationTemplate_offsets(formation_template_2)[27];
			FormationTemplate_offsets(formation_template)[28] = FormationTemplate_offsets(formation_template_2)[28];
			FormationTemplate_offsets(formation_template)[29] = FormationTemplate_offsets(formation_template_2)[29];
		}
	}
}

/* Copies into the second argument the template of the formation kind (2, 3, 4 or 6) for the group's
   number of members (+0x5C, 2 to 10) from the tables at 0x1B77F0: kind 2 a wedge, 3 a single file, 4 two
   files side by side, 6 a wedge ahead of the leader. */
void FormationTemplateGet(uint32_t ai_group, uint32_t template, uint32_t formation)
{
	uint32_t ai_group_2 = 0, eax = 0, ecx = 0, formation_template = 0, formation_template_2 = 0, formation_template_4 = 0;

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
			FormationTemplateCopy(formation_template, FormationWedgeTemplates_VA);
			return;
		case 1:
			formation_template_2 = template;
			FormationTemplateCopy(formation_template_2, FormationWedgeTemplates(1));
			return;
		case 2:
			formation_template_4 = template;
			FormationTemplateCopy(formation_template_4, FormationWedgeTemplates(2));
			return;
		case 3:
			formation_template = template;
			FormationTemplateCopy(formation_template, FormationWedgeTemplates(3));
			return;
		case 4:
			formation_template_2 = template;
			FormationTemplateCopy(formation_template_2, FormationWedgeTemplates(4));
			return;
		case 5:
			formation_template_4 = template;
			FormationTemplateCopy(formation_template_4, FormationWedgeTemplates(5));
			return;
		case 6:
			formation_template = template;
			FormationTemplateCopy(formation_template, FormationWedgeTemplates(6));
			return;
		case 7:
			formation_template_2 = template;
			FormationTemplateCopy(formation_template_2, FormationWedgeTemplates(7));
			return;
		case 8:
			formation_template_4 = template;
			FormationTemplateCopy(formation_template_4, FormationWedgeTemplates(8));
			return;
		}
		break;
	case 2:
		formation_template = template;
		FormationTemplateCopy(formation_template, FormationColumnTemplate_VA);
		return;
	case 5:
		formation_template_2 = template;
		FormationTemplateCopy(formation_template_2, FormationInvertedWedgeTemplate_VA);
		return;
	case 3:
		eax = AIGroup_count(ai_group_2) - 2u;
		if (eax > 8u)
			return;
		switch (eax)
		{
		case 0:
			formation_template_4 = template;
			FormationTemplateCopy(formation_template_4, FormationBlockTemplates_VA);
			return;
		case 1:
			formation_template = template;
			FormationTemplateCopy(formation_template, FormationBlockTemplates(1));
			return;
		case 2:
			formation_template_2 = template;
			FormationTemplateCopy(formation_template_2, FormationBlockTemplates(2));
			return;
		case 3:
			formation_template_4 = template;
			FormationTemplateCopy(formation_template_4, FormationBlockTemplates(3));
			return;
		case 4:
			formation_template = template;
			FormationTemplateCopy(formation_template, FormationBlockTemplates(4));
			return;
		case 5:
			formation_template_2 = template;
			FormationTemplateCopy(formation_template_2, FormationBlockTemplates(5));
			return;
		case 6:
			formation_template_4 = template;
			FormationTemplateCopy(formation_template_4, FormationBlockTemplates(6));
			return;
		case 7:
			formation_template = template;
			FormationTemplateCopy(formation_template, FormationBlockTemplates(7));
			return;
		case 8:
			formation_template_2 = template;
			FormationTemplateCopy(formation_template_2, FormationBlockTemplates(8));
			return;
		}
		break;
	case 0:
	case 4:
		return;
	}
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[4];
	uint32_t push;    /* into EntityAI, at 0x88 */
	uint32_t at_C;
	uint32_t push_2;    /* into EntityAI, at 0x88 */
	uint8_t gap_14[52];
	uint32_t at_48;
	uint32_t member_index;
} AIGroupMemberAlignWithLeader_Locals;

/* Adds the leader's heading to the push of the member in slot index: the alignment rule of the flocking. */
void AIGroupMemberAlignWithLeader(uint32_t group, uint32_t member_index)
{
	AIGroupMemberAlignWithLeader_Locals *local = NULL;
	uint32_t alive = 0, ecx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, push = 0, push_2 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	local = (AIGroupMemberAlignWithLeader_Locals *)XBOX_PTR(frame);
	local->at_48 = group;
	local->member_index = member_index;
	esi = local->at_48;
	if (esi != 0u)
	{
		entity_ai_2 = AIGroupGetMember(esi, local->member_index);
		entity_ai_3 = entity_ai_2;
		if (entity_ai_3 != 0u)
		{
			entity_ai_2 = AIGroupGetFirstMember(esi);
			entity_ai = entity_ai_2;
			ObjectHandleIsAlive(EntityAI_owner(entity_ai), &alive, &ignored, &ignored_2);
			if (alive == 0u)
			{
				g_esp = g_esp + 0x50u;
				return;
			}
			owner = EntityAI_owner(entity_ai);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
			else
				entity = GameObjectLastObject;
			EntityCopyOrientation(entity, frame + 0x20u);
			MatrixGetHeadingPitchRoll(frame + 0x20u, frame, frame + 0x48u, frame + 4u);
			VectorSetFromHeadingPitch(frame + 0x14u, local->at_0, local->at_48);
			VectorNormalize(frame + 0x14u, &ignored_3, &ignored64);
			local->at_C = frame + 0x14u;
			push = entity_ai_3 + 0x88u;
			local->push_2 = push;
			local->push = push;
			push_2 = local->push_2;
			ecx = local->at_C;
			push = local->push;
			f1 = x87_round(FLOAT_AT(push_2 + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(push_2 + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(push) = (float)x87_round(FLOAT_AT(push_2) + FLOAT_AT(ecx));
			MEMF(push + 4u) = (float)f1;
			MEMF(push + 8u) = (float)t1;
		}
	}
	g_esp = g_esp + 0x50u;
}

/* The flocking's spacing rule: adds to the member's push a unit vector toward point when distance is
   over 1, away from it when under. */
void AIGroupMemberKeepSpacing(uint32_t ai_group, uint32_t member_index, uint32_t distance, uint32_t point)
{
	uint32_t ai_group_2 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, point_2 = 0;
	uint32_t distance_3 = 0, distance_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	distance_2 = distance;
	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	esi = MEM32(ai_group_2 + member_index * 4u + 8u);
	eax = MEM32(esi + 0x44u);
	distance_3 = distance;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	EntityCopyPosition(eax, frame + 0xCu);
	point_2 = point;
	ecx = frame + 0xCu;
	eax = frame;
	f1 = x87_round(FLOAT_AT(point_2 + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(point_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(point_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	f0 = x87_float(distance_2);
	if (!(x87_float(distance_2) < 1.0))
	{
		ecx = frame;
		if (!(f0 > 1.0))
		{
			ebx = frame;
			eax = ecx;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0u));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
		}
		else
		{
			ebx = ecx;
			eax = frame;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(distance_3));
			t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(distance_3));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(distance_3));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t3;
		}
	}
	else
	{
		stack = (float)-f0;
		ebx = frame;
		eax = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * stack);
		t4 = x87_round(FLOAT_AT(ebx + 8u) * stack);
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
	}
	VectorNormalize(frame, &ignored_3, &ignored64);
	eax = esi + 0x88u;
	ebx = eax;
	ecx = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	g_esp = g_esp + 0x18u;
}

/* The flocking's cohesion rule: divides the sum of the members' positions by their number and adds to
   the member's push the way there. The sum passed in is divided again at each call, so later followers
   aim nearer the origin. */
void AIGroupMemberSteerToCentre(uint32_t ai_group, uint32_t member_index, uint32_t centre)
{
	uint32_t ai_group_2 = 0, centre_2 = 0, centre_3 = 0, eax = 0, ebx = 0, ecx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	uint32_t centre_4 = 0;
	float stack = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	centre_4 = centre;
	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	entity_ai = AIGroupGetMember(ai_group_2, member_index);
	entity_ai_2 = entity_ai;
	stack = (float)x87_round(1.0 / (double)(int32_t)AIGroup_count(ai_group_2));
	centre_3 = centre;
	centre_2 = centre;
	f1 = x87_round(FLOAT_AT(centre_3 + 4u) * stack);
	t1 = x87_round(FLOAT_AT(centre_3 + 8u) * stack);
	MEMF(centre_2) = (float)x87_round(FLOAT_AT(centre_3) * stack);
	MEMF(centre_2 + 4u) = (float)f1;
	MEMF(centre_2 + 8u) = (float)t1;
	owner = EntityAI_owner(entity_ai_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	EntityCopyPosition(entity, frame + 0xCu);
	ebx = centre_4;
	ecx = frame + 0xCu;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	VectorNormalize(frame, &ignored_3, &ignored64);
	eax = entity_ai_2 + 0x88u;
	ebx = eax;
	ecx = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint8_t gap_8[4];
	uint32_t at_C;
	float at_10[3];
	uint32_t at_1C;
	union { uint32_t u; float f; } at_20;
} AIGroupPlaceInFormation_Locals;

/* Gives the member in slot its place in a formation: the template's offset for that place, scaled by
   twice the member's radius, goes in its destination as the offset it keeps from the leader. */
uint32_t AIGroupPlaceInFormation(uint32_t eax, uint32_t ai_group, uint32_t member_index, uint32_t slot, uint32_t formation)
{
	AIGroupPlaceInFormation_Locals *local = NULL;
	uint32_t ai_group_2 = 0, eax_2 = 0, ebx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
	uint32_t slot_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA8u;
	frame = g_esp;
	local = (AIGroupPlaceInFormation_Locals *)XBOX_PTR(frame);
	slot_2 = slot;
	ai_group_2 = ai_group;
	if (ai_group_2 != 0u)
	{
		eax = AIGroupGetMember(ai_group_2, member_index);
		entity_ai = eax;
		if (entity_ai != 0u)
		{
			eax = AIGroupGetFirstMember(ai_group_2);
			if (eax == 0u)
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			owner = EntityAI_owner(eax);
			if (owner != GameObjectLastHandle)
			{
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
				entity_2 = entity;
			}
			else
				entity_2 = GameObjectLastObject;
			owner = EntityAI_owner(entity_ai);
			if (owner != GameObjectLastHandle)
			{
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
				entity_3 = entity;
			}
			else
				entity_3 = GameObjectLastObject;
			FormationTemplateGet(ai_group_2, frame + 0x30u, formation);
			MatrixGetHeadingPitchRoll(entity_2 + 0x30u, frame, frame + 4u, frame + 8u);
			VectorSetFromHeadingPitch(frame + 0x24u, local->at_0, local->at_4);
			VectorNormalize(frame + 0x24u, &ignored_3, &ignored64);
			local->at_1C = 0xBF800000u;
			local->at_20.u = frame + 0x24u;
			local->at_C = frame + 0x24u;
			ebx = local->at_20.u;
			eax_2 = local->at_C;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_1C));
			t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_1C));
			MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_1C));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t1;
			eax_2 = (slot_2 * 3u) << 2;
			local->at_10[0] = (float)FLOAT_AT(frame + 0x30u + eax_2);
			local->at_1C = frame + 0x10u;
			local->at_10[1] = (float)FLOAT_AT(frame + 0x34u + eax_2);
			local->at_10[2] = (float)FLOAT_AT(frame + 0x38u + eax_2);
			f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_3)));
			local->at_C = frame + 0x10u;
			local->at_20.f = (float)x87_round(f0 + f0);
			ebx = local->at_1C;
			eax_2 = local->at_C;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_20.u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_20.u));
			MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_20.u));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t2;
			EntityAI_destination(entity_ai)[0] = local->at_10[0];
			EntityAI_destination(entity_ai)[1] = local->at_10[1];
			EntityAI_destination(entity_ai)[2] = local->at_10[2];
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
	uint32_t eax = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		slot = eax;
		eax = member_index;
		eax = AIGroupPlaceInFormation(eax, ai_group, eax, slot, 2u);
	}
	return eax;
}

/* The kind 3 callback of AIGroupSetFormation: places the child of the slot in a single file behind the
   leader, 3 units apart. */
uint32_t AIGroupPlaceColumn(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		slot = eax;
		eax = member_index;
		eax = AIGroupPlaceInFormation(eax, ai_group, eax, slot, 3u);
	}
	return eax;
}

/* The kind 4 callback of AIGroupSetFormation: places the child of the slot in two files side by side
   behind the leader. */
uint32_t AIGroupPlaceBlock(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		slot = eax;
		eax = member_index;
		eax = AIGroupPlaceInFormation(eax, ai_group, eax, slot, 4u);
	}
	return eax;
}

/* The kind 6 callback of AIGroupSetFormation: places the child of the slot in a wedge ahead of the
   leader, the followers out and in front on both sides. */
uint32_t AIGroupPlaceInvertedWedge(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t eax = 0;

	eax = slot;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0xA)
	{
		slot = eax;
		eax = member_index;
		eax = AIGroupPlaceInFormation(eax, ai_group, eax, slot, 6u);
	}
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
	uint32_t at_18[3];
	union { uint32_t u; float f; } at_24;
	uint32_t at_28;
	uint32_t entity_ai;    /* EntityAI * */
	union { uint32_t u; float f; } at_30;
	uint32_t at_34[4];
} AIGroupSpreadMembers_Locals;

/* The flocking of formation 1: sorts the members by distance from the leader, then gives each follower a
   destination 100 units from the leader, level, along the sum of three pushes: spacing, the leader's
   heading and the group's centre. */
void AIGroupSpreadMembers(uint32_t group)
{
	AIGroupSpreadMembers_Locals *local = NULL;
	uint32_t ai_group = 0, eax = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, frame = 0, i = 0, i_2 = 0, ignored = 0, ignored_3 = 0, owner = 0, push = 0;
	uint32_t group_2 = 0;
	double f0 = 0, f1 = 0, f2 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (AIGroupSpreadMembers_Locals *)XBOX_PTR(frame);
	group_2 = group;
	ai_group = group;
	AIGroupGetMember(ai_group, 0u);
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	ai_group = AIGroupSortNearestFirst(ai_group, ai_group);
	entity_ai = AIGroupGetFirstMember(ai_group);
	local->entity_ai = entity_ai;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	i = 0u;
	do
	{
		entity_ai = AIGroupGetMember(ai_group, i);
		entity_ai_3 = entity_ai;
		if (entity_ai_3 != 0u)
		{
			owner = EntityAI_owner(entity_ai_3);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_3);
			else
				entity = GameObjectLastObject;
			EntityCopyPosition(entity, frame + 0xCu);
			local->at_34[3] = frame + 0xCu;
			local->at_34[1] = frame;
			local->at_34[2] = frame;
			ebx = local->at_34[1];
			ecx = local->at_34[3];
			eax = local->at_34[2];
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
		}
		i++;
	} while ((int32_t)i < 0x26);
	eax = MEM32(ai_group + 0x5Cu);
	i_2 = 1u;
	local->at_34[3] = 1u;
	if ((int32_t)eax <= 1)
	{
		g_esp = g_esp + 0x48u;
		return;
	}
	do
	{
		entity_ai = AIGroupGetMember(ai_group, i_2);
		entity_ai_2 = entity_ai;
		if (entity_ai_2 != 0u)
		{
			owner = EntityAI_owner(entity_ai_2);
			if (owner != GameObjectLastHandle)
				GameObjectFromHandle(owner, &entity, &ignored, &ignored_3);
			else
				entity = GameObjectLastObject;
			EntityCopyPosition(entity, frame + 0xCu);
			eax = AIGroupFindNearestMember(ai_group, i_2);
			if ((int32_t)eax < 0 || (int32_t)eax >= 0x26)
			{
				eax = local->at_C[0];
				ecx = local->at_C[1];
				edx = local->at_C[2];
				local->at_34[2] = 0x3F800000u;
				local->at_18[0] = eax;
				local->at_18[1] = ecx;
				local->at_18[2] = edx;
			}
			else
			{
				entity_ai = AIGroupGetMember(ai_group, eax);
				owner = EntityAI_owner(entity_ai);
				if (owner != GameObjectLastHandle)
					GameObjectFromHandle(owner, &entity, &ignored, &ignored_3);
				else
					entity = GameObjectLastObject;
				EntityCopyPosition(entity, frame + 0x18u);
				local->at_34[1] = frame + 0xCu;
				local->at_34[0] = frame + 0x18u;
				ebx = local->at_34[0];
				ecx = local->at_34[1];
				f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				local->at_30.f = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
				i_2 = local->at_34[3];
				local->at_34[2] = local->at_30.u;
			}
			ecx = local->at_34[2];
			push = entity_ai_2 + 0x88u;
			MEM32(push) = 0u;
			EntityAI_push(entity_ai_2)[1] = 0.0f;
			EntityAI_push(entity_ai_2)[2] = 0.0f;
			AIGroupMemberKeepSpacing(group_2, i_2, ecx, frame + 0x18u);
			AIGroupMemberAlignWithLeader(group_2, i_2);
			AIGroupMemberSteerToCentre(group_2, i_2, frame);
			local->at_34[0] = push;
			ebx = local->at_34[0];
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
			f0 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))));
			if (!(0.0f >= f0))
			{
				f0 = x87_round(sqrt(f0));
				f1 = x87_round(1.0 / f0);
				f3 = f1;
				t3 = x87_round(FLOAT_AT(ebx + 8u) * f3);
				t4 = x87_round(FLOAT_AT(ebx + 4u) * f1);
				t5 = x87_round(f3 * FLOAT_AT(ebx));
				MEMF(ebx + 8u) = (float)t3;
				MEMF(ebx + 4u) = (float)t4;
				MEMF(ebx) = (float)t5;
				local->at_24.f = (float)f0;
			}
			else
				local->at_24.f = (float)f0;
			eax = MEM32(local->entity_ai + 0x44u);
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_3);
			else
				eax = GameObjectLastObject;
			EntityCopyPosition(eax, frame + 0x18u);
			local->at_28 = 0x42C80000u;
			local->at_34[1] = push;
			local->at_34[0] = push;
			ebx = local->at_34[1];
			eax = local->at_34[0];
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_28));
			t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_28));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(local->at_28));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t6;
			EntityAI_push(entity_ai_2)[1] = 0.0f;
			local->at_34[1] = push;
			local->at_24.u = frame + 0x18u;
			local->at_34[0] = entity_ai_2 + 0x58u;
			ebx = local->at_24.u;
			ecx = local->at_34[1];
			eax = local->at_34[0];
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t7 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t7;
			ai_group = group_2;
			i_2 = local->at_34[3];
			EntityAI_state_flags(entity_ai_2) &= ~0x10u;
		}
		eax = MEM32(ai_group + 0x5Cu);
		i_2++;
		local->at_34[3] = i_2;
	} while ((int32_t)i_2 < (int32_t)eax);
	g_esp = g_esp + 0x48u;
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
	uint32_t data_2 = 0, on_ai_target_trigger = 0, trigger_handle_2 = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	if (data != 0u)
	{
		data_2 = data;
		trigger_handle_2 = trigger_handle;
		TriggerInitialize(trigger_handle_2, object, data_2);
		on_ai_target_trigger = object;
		MEM32(Trigger_name_VA(on_ai_target_trigger)) = MEM32(OnAITargetText_VA);
		MEM32(Trigger_name_VA(on_ai_target_trigger) + 0x4u) = MEM32(OnAITargetText_VA + 0x4u);
		MEM32(Trigger_name_VA(on_ai_target_trigger) + 0x8u) = MEM32(OnAITargetText_VA + 0x8u);
		MEM8(Trigger_name_VA(on_ai_target_trigger) + 0xCu) = MEM8(OnAITargetText_VA + 0xCu);
		OnAITargetTrigger_watched(object) = 0u;
		OnAITargetTrigger_target(object) = 0u;
		OnAITargetTrigger_resolved(object) = 0u;
		OnAITargetTrigger_target_type(object) = -1;
		MEM32(entry_2 + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Whether an entity's target (its AI's, or without an AI its first locked one) is the object given, or
   any member of the spawn group given. */
uint32_t AITargetTriggerContainsEntity(uint32_t target_handle, uint32_t entity)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, entity_2 = 0, entity_ai = 0, esi = 0, i = 0, target_handle_2 = 0;

	entity_2 = entity;
	target_handle_2 = target_handle;
	ebx = 0u;
	entity_ai = EntityGetAI(entity_2);
	if (entity_ai == 0u)
	{
		if (Entity_lock_on(entity_2) == 0u)
			return 0u;
		esi = Entity_lock_targets(entity_2)[0];
	}
	else
		esi = EntityAI_target(entity_ai);
	if (esi == 0u)
		return 0u;
	if ((target_handle_2 & 0x7C0000u) != 0x2C0000u || (target_handle_2 & 0x3F800u) != 0x7800u)
	{
		if (esi == target_handle_2 && target_handle_2 != 0u)
			ebx = 1u;
		return ebx;
	}
	eax = NodeGetOwnPart(target_handle_2);
	edi = MEM32(eax + 0x350u);
	i = 0u;
	if ((int32_t)edi <= 0)
		return ebx;
	eax += 0x18u;
	for (;;)
	{
		if (MEM32(eax + 0x194u) != 0u)
		{
			ecx = MEM32(eax);
			if (ecx != 0u && esi == ecx)
				break;
		}
		i++;
		eax += 4u;
		if ((int32_t)edi <= (int32_t)i)
			return ebx;
	}
	ebx = 1u;
	return ebx;
}

/* For OnAITargetTrigger and HasLOSTrigger: turns a PlayerStandInEntityNode in either of the trigger's
   two handles into its player's entity (0 when there is none). */
void AITargetTriggerResolveTargetHandles(uint32_t object)
{
	uint32_t zero = 0;
	uint32_t carried_object = 0, eax = 0, ecx = 0, ignored = 0, ignored_2 = 0, target = 0, watched = 0;

	watched = OnAITargetTrigger_watched(object);
	if ((watched & 0x7C0000u) == 0x2C0000u && (watched & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(watched, &carried_object, &ignored);
		ecx = ((int32_t)carried_object >> 18) & 0x1Fu;
		if (ecx != 1u)
		{
			zero = ecx - 2u == 0u;
			OnAITargetTrigger_watched(object) = ((zero == 0u) - 1u) & carried_object;
		}
		else
		{
			if (carried_object != GameObjectLastHandle)
				GameObjectFromHandle(carried_object, &eax, &ignored, &ignored_2);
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
	PlayerStandInEntityNodeGetObject(target, &carried_object, &ignored);
	ecx = ((int32_t)carried_object >> 18) & 0x1Fu;
	if (ecx != 1u)
	{
		zero = ecx - 2u == 0u;
		OnAITargetTrigger_target(object) = ((zero == 0u) - 1u) & carried_object;
		return;
	}
	if (carried_object != GameObjectLastHandle)
		GameObjectFromHandle(carried_object, &eax, &ignored, &ignored_2);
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
	uint32_t contains = 0, contains_2 = 0, eax = 0, ebp = 0, edi = 0, entity_2 = 0, entity_4 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, on_ai_target_trigger = 0, own_part = 0, target = 0, watched = 0;
	uint32_t own_part_2 = 0, stack = 0;

	on_ai_target_trigger = object;
	MEM32(data) = Trigger_state(on_ai_target_trigger);
	contains = 0u;
	if (OnAITargetTrigger_watched(on_ai_target_trigger) == 0u)
	{
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) == 0u)
			return;
		TriggerFlagClear(on_ai_target_trigger);
		return;
	}
	if (OnAITargetTrigger_resolved(on_ai_target_trigger) == contains)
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
			TriggerFlagClear(on_ai_target_trigger);
			return;
		}
		own_part = NodeGetOwnPart(watched);
		own_part_2 = own_part;
		if (own_part == contains)
		{
			OnAITargetTrigger_watched(on_ai_target_trigger) = contains;
			return;
		}
		stack = contains;
		if ((int32_t)MEM32(own_part + 0x350u) <= (int32_t)contains)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
				TriggerFlagClear(on_ai_target_trigger);
			return;
		}
		ebp = own_part + 0x18u;
		do
		{
			if (MEM32(ebp + 0x194u) == 0u)
			{
				if (contains != 0u)
				{
					if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
						return;
					TriggerFlagSet(on_ai_target_trigger);
					return;
				}
			}
			else
			{
				eax = MEM32(ebp);
				if (eax == 0u)
				{
					if (contains != 0u)
					{
						if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
							return;
						TriggerFlagSet(on_ai_target_trigger);
						return;
					}
				}
				else
				{
					if (eax != GameObjectLastHandle)
					{
						GameObjectFromHandle(eax, &object, &ignored, &ignored_2);
						edi = object;
					}
					else
						edi = GameObjectLastObject;
					if (edi == 0u || MEM32(edi + 0x1A0u) == 0u)
					{
						if (contains != 0u)
						{
							if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
								return;
							TriggerFlagSet(on_ai_target_trigger);
							return;
						}
					}
					else
					{
						target = OnAITargetTrigger_target(on_ai_target_trigger);
						if (target == 0u)
						{
							entity_ai = EntityGetAI(edi);
							if (entity_ai == 0u)
								edi = MEM32(edi + 0x1A8u);
							else
								edi = EntityAI_target(entity_ai);
							if (edi != 0u && (((int32_t)edi >> 11) & 0x7Fu) == (uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger))
							{
								if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
									return;
								TriggerFlagSet(on_ai_target_trigger);
								return;
							}
							contains = 0u;
						}
						else
						{
							contains_2 = AITargetTriggerContainsEntity(target, edi);
							contains = contains_2;
							if (contains != 0u)
							{
								if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
									return;
								TriggerFlagSet(on_ai_target_trigger);
								return;
							}
						}
					}
				}
			}
			ebp += 4u;
			eax = stack + 1u;
			stack = eax;
		} while ((int32_t)eax < (int32_t)MEM32(own_part_2 + 0x350u));
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			TriggerFlagClear(on_ai_target_trigger);
		return;
	}
	if (watched != GameObjectLastHandle)
	{
		GameObjectFromHandle(watched, &entity_2, &ignored, &ignored_2);
		entity_4 = entity_2;
	}
	else
		entity_4 = GameObjectLastObject;
	if (entity_4 == contains)
	{
		OnAITargetTrigger_watched(on_ai_target_trigger) = contains;
		return;
	}
	if ((uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger) == 0xFFFFFFFFu)
	{
		contains_2 = AITargetTriggerContainsEntity(OnAITargetTrigger_target(on_ai_target_trigger), entity_4);
		if (contains_2 == contains)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
				TriggerFlagClear(on_ai_target_trigger);
			return;
		}
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			return;
		TriggerFlagSet(on_ai_target_trigger);
		return;
	}
	entity_ai = EntityGetAI(entity_4);
	if (entity_ai == contains)
	{
		if (Entity_lock_on(entity_4) == contains)
		{
			if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
				TriggerFlagClear(on_ai_target_trigger);
			return;
		}
		edi = Entity_lock_targets(entity_4)[0];
	}
	else
		edi = EntityAI_target(entity_ai);
	if (edi == contains || (((int32_t)edi >> 11) & 0x7Fu) != (uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger))
	{
		if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
			TriggerFlagClear(on_ai_target_trigger);
		return;
	}
	if ((MEM8(Trigger_state_VA(on_ai_target_trigger)) & 2u) != 0u)
		return;
	TriggerFlagSet(on_ai_target_trigger);
}

void ObjectPairIsVisibleByHandle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectPairIsVisibleByHandle(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AICanSeeObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SceneRaycastIsClear(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIsInitialize();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIUpdate(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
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
	g_eax = PairTableAddObject(ARG32(0), ARG32(1));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AICallStrikeOnNearestSpawnGroup(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectIsInFrontCone_entry(void)
{
	g_eax = ObjectIsInFrontCone(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectPairLineOfSightClear_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectPairLineOfSightClear(ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectPairMeasure(g_eax, g_ecx, g_edi, ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectPairGetDistance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectPairGetDistance(ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectPairIsVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectPairIsVisible(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupRefreshNearby(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupRefresh(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = AIConditionTargetVisible(ARG32(0), ARG32(1));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MovementPatternFiguresCreate();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = AIApproachTarget(ARG32(0), ARG32(1));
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
	AIStartLanding(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIStartTakeOff_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIStartTakeOff(ARG32(0), ARG32(1), ARG32(2));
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
	g_eax = AIActionReturnToOrigin(g_eax, ARG32(0), ARG32(1));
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
	g_eax = AIActionAlertCallStrike(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIActionCallStrike_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionCallStrike(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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
	g_eax = AIActionApproachTarget(g_eax, ARG32(0), ARG32(1));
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
	g_eax = AIActionMaintainDist(g_eax, ARG32(0), ARG32(1));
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
	AIGroupMemberAlignWithLeader(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void AIGroupMemberKeepSpacing_entry(void)
{
	AIGroupMemberKeepSpacing(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void AIGroupMemberSteerToCentre_entry(void)
{
	AIGroupMemberSteerToCentre(ARG32(0), ARG32(1), ARG32(2));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupSpreadMembers(ARG32(0));
	g_ebx = ebx_kept;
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
