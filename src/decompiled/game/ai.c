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
	uint32_t handle_b_2 = 0, ignored = 0, ignored_2 = 0, object_a_2 = 0, object_b = 0;

	object_a_2 = object_a;
	if (object_a_2 == 0u || handle_a == 0u)
		return 0u;
	handle_b_2 = handle_b;
	if (handle_b_2 == 0u)
		return 1u;
	if (handle_b_2 != GameObjectLastHandle)
		GameObjectFromHandle(handle_b_2, &object_b, &ignored, &ignored_2);
	else
		object_b = GameObjectLastObject;
	if (object_b == 0u)
		return 0u;
	if (handle_b_2 != GameObjectLastHandle)
		GameObjectFromHandle(handle_b_2, &object_b, &ignored, &ignored_2);
	else
		object_b = GameObjectLastObject;
	return ObjectPairIsVisible(object_a_2, handle_b_2, object_b, 0u);
}

/* Not a function: the end of ObjectPairIsVisibleByHandle: it hands back what eax holds. Nothing calls
   it. */
uint32_t ObjectPairIsVisibleByHandleTail(uint32_t result)
{
	return result;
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
	uint32_t result = 0;

	result = EntityAIPoolReset(EntityAIs_VA);
	DoNothing();
	return result;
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
	uint32_t ignored = 0, ignored_2 = 0, object = 0, object_2 = 0, owner_handle = 0, target_handle_2 = 0, viewer = 0;
	uint32_t ai_2 = 0;

	ai_2 = ai;
	target_handle_2 = target_handle;
	if (target_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(target_handle_2, &object, &ignored, &ignored_2);
		object_2 = object;
	}
	else
		object_2 = GameObjectLastObject;
	owner_handle = MEM32(ai_2 + 0x44u);
	if (owner_handle != GameObjectLastHandle)
		GameObjectFromHandle(owner_handle, &viewer, &ignored, &ignored_2);
	else
		viewer = GameObjectLastObject;
	return ObjectPairIsVisible(viewer, target_handle_2, object_2, 0u);
}

/* Each frame: sets TimedEventsTime, rebuilds the target list when asked, frees the AIs whose entity is
   gone and counts those on side -1 (AIEnemyTeamCount). */
uint32_t EntityAIPoolUpdate(void)
{
	uint32_t ebp = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, result = 0;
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
		result = EntityAI_pool_index(entity_ai_2);
		if (result != ebp)
		{
			owner = EntityAI_owner(entity_ai_2);
			if (owner != GameObjectLastHandle)
			{
				GameObjectFromHandle(owner, &entity, &ignored_3, &ignored_2);
				entity_2 = entity;
			}
			else
				entity_2 = GameObjectLastObject;
			ObjectHandleIsAlive(EntityAI_owner(entity_ai_2), &result, &ignored_3, &ignored_2);
			if (result == 0u || entity_2 == 0u)
			{
				result = EntityAIPoolReleaseByIndex(EntityAIs_VA, i);
				i--;
			}
			else if ((uint32_t)Entity_side(entity_2) == ebp)
				AIEnemyTeamCount = AIEnemyTeamCount + 1u;
		}
		i++;
	} while ((int32_t)i < 0x26);
	return result;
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
uint32_t AICallResetBehaviourReturn(uint32_t result)
{
	return result;
}

/* When the AI has asked for a state (state_flags bit 0x200000, set by AIRequestState) calls its
   change_state function (AIChangeState) with the entity. AIUpdate, AIGroupUpdate and
   AIGroupCopyLeaderState call it. */
void AIAnswerStateRequest(uint32_t ai, uint32_t entity)
{
	uint32_t answer_state_request = 0, entity_ai = 0, owner_entity = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = entity;
	entity_ai = MEM32(g_esp + 4u);
	if (entity_ai != 0u)
	{
		owner_entity = MEM32(g_esp + 8u);
		if (owner_entity != 0u && (MEM32(entity_ai + 4u) & 0x200000u) != 0u)
		{
			answer_state_request = MEM32(entity_ai + 0x28Cu);
			if (answer_state_request == 0u)
			{
				g_esp = g_esp + 0xCu;
				return;
			}
			MEM32(g_esp + 8u) = owner_entity;
			MEM32(g_esp + 4u) = entity_ai;
			g_esp = g_esp + 4u;
			x86_icall(answer_state_request, 0x0001EAFBu, 0x0001EAFDu, 0);
			g_esp = g_esp - 4u;
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	g_esp = g_esp + 0xCu;
}

/* Hands an event to the AI of an entity, through its on_event. */
uint32_t AIDeliverEvent(uint32_t result, uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u)
		{
			result = EntityAI_on_event(entity_ai);
			if (result != 0u)
				result = x86_icall(result, 0x0001EB22u, 0x0001EB24u, 3, entity_ai, entity_2, event);
		}
	}
	return result;
}

/* Whether every condition of the rule ai_rule holds for the AI ai of entity entity: calls each
   AICondition's function with the AI, the entity and the condition's parameter, and hands back 0 at the
   first whose answer is not the value expected. */
uint32_t AIRuleConditionsHold(uint32_t ai, uint32_t entity, uint32_t ai_rule)
{
	uint16_t condition_count_done = 0;
	uint32_t ai_condition = 0, ai_condition_2 = 0, ai_rule_2 = 0, condition_index = 0, condition_result = 0, entity_2 = 0;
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
	condition_count_done = 0u;
	if (AIRule_condition_count(ai_rule_2) <= 0)
		return 1u;
	condition_index = 0u;
	do
	{
		ai_condition = AIRuleGetCondition(ai_rule_2, condition_index);
		ai_condition_2 = ai_condition;
		if (ai_condition_2 != 0u)
		{
			condition_result = x86_icall(AICondition_function(ai_condition_2), 0x0001EB71u, 0x0001EB74u, 3, ai_2, entity_2, AICondition_parameter_BITS(ai_condition_2));
			if (condition_result != AICondition_expected(ai_condition_2))
				return 0u;
		}
		condition_count_done++;
		condition_index = (int16_t)condition_count_done;
	} while ((int32_t)condition_index < AIRule_condition_count(ai_rule_2));
	return 1u;
}

typedef volatile struct
{
	uint32_t pool_entry_kind;
	float position_x;
	float event_y;
	float position_z;
	uint32_t pool_entry_unused_word;
	uint32_t state_number;
	uint32_t rule_index;
	uint8_t gap_1C[12];
	uint32_t pool_entry_distance_squared;
} AIScheduleRule_Locals;

/* Queues the AI's rule rule_index of state state_number as an event of kind 6, due delay_ms from now and
   100, 50 or 10 ms more by detail (0, 1, 2). */
uint32_t AIScheduleRule(uint32_t result, uint32_t ai, uint32_t entity, uint32_t state_number, uint32_t rule_index, uint32_t delay_ms)
{
	AIScheduleRule_Locals *local = NULL;
	uint32_t delay = 0, detail = 0, due_time = 0, entity_2 = 0, entity_ai = 0, event_data = 0, frame = 0, owner = 0, rule_index_2 = 0, state_number_2 = 0;
	uint32_t stack_1FFFF0 = 0;
	float event_x = 0, event_y = 0;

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
			return result;
		}
		EventDataClear(frame);
		event_x = Entity_position(entity_2)[0];
		event_y = Entity_position(entity_2)[1];
		local->position_z = Entity_position(entity_2)[2];
		detail = EntityAI_detail(entity_ai);
		local->position_x = event_x;
		state_number_2 = state_number;
		local->event_y = event_y;
		rule_index_2 = rule_index;
		local->pool_entry_unused_word = 4u;
		local->state_number = state_number_2;
		local->pool_entry_kind = 6u;
		local->rule_index = rule_index_2;
		if (detail <= 4u)
		{
			switch (detail)
			{
			case 0:
				delay = delay_ms + 0x64u;
				break;
			case 1:
				delay = delay_ms + 0x32u;
				break;
			case 2:
				delay = delay_ms + 0xAu;
				break;
			case 3:
			case 4:
				due_time = stack_1FFFF0 + TimedEventsTime;
				event_data = EventDataCreate(6u, frame + 4u, 4u, state_number_2, rule_index_2, frame + 0x1Cu, local->pool_entry_distance_squared, EntityAI_pool_index(entity_ai));
				owner = EntityAI_owner(entity_ai);
				result = TimedEventQueue(entity_ai, due_time, event_data, owner, owner, due_time, EntityAI_pool_index(entity_ai));
				g_esp = g_esp + 0x34u;
				return result;
			}
			stack_1FFFF0 = delay;
		}
		due_time = stack_1FFFF0 + TimedEventsTime;
		event_data = EventDataCreate(6u, frame + 4u, 4u, state_number_2, rule_index_2, frame + 0x1Cu, local->pool_entry_distance_squared, EntityAI_pool_index(entity_ai));
		owner = EntityAI_owner(entity_ai);
		result = TimedEventQueue(entity_ai, due_time, event_data, owner, owner, due_time, EntityAI_pool_index(entity_ai));
		g_esp = g_esp + 0x34u;
		return result;
	}
	g_esp = g_esp + 0x34u;
	return result;
}

typedef volatile struct
{
	uint32_t pool_entry_kind;
	float position_x;
	float event_y;
	float event_z;
	uint32_t pool_entry_unused_word;
	uint32_t state;
	uint32_t pool_entry_rule;
	uint8_t gap_1C[12];
	uint32_t pool_entry_distance_squared;
} AIScheduleStateStart_Locals;

/* Unless the AI's flags 0x100 stops it, replaces its queued event of kind 8, the check of its target,
   with one due delay_ms from now and 100, 50 or 10 ms more by detail. */
uint32_t AIScheduleStateStart(uint32_t result, uint32_t ai, uint32_t entity, uint32_t delay_ms)
{
	AIScheduleStateStart_Locals *local = NULL;
	uint32_t detail = 0, due_time = 0, entity_2 = 0, entity_ai = 0, event_data = 0, frame = 0, owner = 0, state = 0;
	uint32_t stack_1FFFF8 = 0;
	float event_y = 0, event_z = 0;

	g_esp = g_esp - 0x34u;
	frame = g_esp;
	local = (AIScheduleStateStart_Locals *)XBOX_PTR(frame);
	stack_1FFFF8 = delay_ms;
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = EntityAI_flags(entity_ai);
		if (((result >> 8) & 1u) == 0u)
		{
			entity_2 = entity;
			if (entity_2 == 0u)
			{
				g_esp = g_esp + 0x34u;
				return result;
			}
			EventDataClear(frame);
			event_y = Entity_position(entity_2)[1];
			event_z = Entity_position(entity_2)[2];
			local->position_x = Entity_position(entity_2)[0];
			local->event_y = event_y;
			local->event_z = event_z;
			local->pool_entry_unused_word = 4u;
			state = AIGetState(entity_ai);
			local->state = state;
			detail = EntityAI_detail(entity_ai);
			local->pool_entry_kind = 8u;
			if (detail <= 4u)
			{
				switch (detail)
				{
				case 0:
					detail = delay_ms + 0x64u;
					stack_1FFFF8 = detail;
					break;
				case 1:
					detail = delay_ms + 0x32u;
					stack_1FFFF8 = detail;
					break;
				case 2:
					detail = delay_ms + 0xAu;
					stack_1FFFF8 = detail;
					break;
				case 3:
				case 4:
					break;
				}
			}
			due_time = vcGameTime + stack_1FFFF8;
			TimedEventRemoveMatching(detail, EntityAI_owner(entity_ai), EntityAI_pool_index(entity_ai), 1u, 8u);
			event_data = EventDataCreate(local->pool_entry_kind, frame + 4u, local->pool_entry_unused_word, local->state, local->pool_entry_rule, frame + 0x1Cu, local->pool_entry_distance_squared, EntityAI_pool_index(entity_ai));
			owner = EntityAI_owner(entity_ai);
			result = TimedEventQueue(entity_ai, due_time, event_data, owner, owner, due_time, EntityAI_pool_index(entity_ai));
		}
	}
	g_esp = g_esp + 0x34u;
	return result;
}

/* A jump to MovementPatternFigureNodesDestroy, which the game runs as it closes. */
uint32_t MovementPatternFigureNodesDestroyAll(void)
{
	return MovementPatternFigureNodesDestroy();
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t start_y;
	uint32_t start_z;
	float direction_x;
	float direction_y;
	float direction_z;
	float ray_length;
	uint32_t hit_ignore_a;
	uint32_t hit_ignore_b;
	uint32_t hit_layers;
	uint32_t hit_object;
	uint32_t hit_distance;
	uint32_t hit_normal[3];
	uint32_t hit_point[3];
} SceneRaycastIsClear_Locals;

/* Whether nothing of the level stands between two points: a ray from the first to the second hits
   nothing. */
uint32_t SceneRaycastIsClear(uint32_t start, uint32_t end)
{
	SceneRaycastIsClear_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t direction = 0, direction_2 = 0, end_2 = 0, frame = 0, hit = 0, ignored = 0, ignored_2 = 0, start_2 = 0, start_3 = 0, start_x = 0, start_y = 0, start_z = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (SceneRaycastIsClear_Locals *)XBOX_PTR(frame);
	local->hit_ignore_a = 0u;
	local->hit_ignore_b = 0u;
	local->hit_layers = 0u;
	local->hit_object = 0u;
	local->hit_distance = 0u;
	local->hit_normal[0] = 0u;
	local->hit_normal[1] = 0u;
	local->hit_normal[2] = 0u;
	local->hit_point[0] = 0u;
	local->hit_point[1] = 0u;
	local->hit_point[2] = 0u;
	end_2 = end;
	start_2 = start;
	direction = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(end_2 + 4u) - FLOAT_AT(start_2 + 4u));
	t1 = x87_round(FLOAT_AT(end_2 + 8u) - FLOAT_AT(start_2 + 8u));
	local->direction_x = (float)x87_round(FLOAT_AT(end_2) - FLOAT_AT(start_2));
	local->direction_y = (float)f1;
	local->direction_z = (float)t1;
	start_3 = start;
	start_x = MEM32(start_3);
	start_y = MEM32(start_3 + 4u);
	start_z = MEM32(start_3 + 8u);
	local->at_0 = start_x;
	local->start_y = start_y;
	local->start_z = start_z;
	direction_2 = frame + 0xCu;
	local->ray_length = (float)x87_round(sqrt(x87_round(x87_round((double)local->direction_z * (double)local->direction_z) + x87_round(x87_round((double)local->direction_y * (double)local->direction_y) + x87_round((double)local->direction_x * (double)local->direction_x)))));
	VectorNormalize(frame + 0xCu, &ignored, &ignored64);
	local->hit_ignore_a = 0u;
	local->hit_layers = 0x1CBE4u;
	SceneHitTreeRaycast(frame, 1u, frame + 0x1Cu, &hit, &ignored_2);
	carry = hit != 0u;
	hit = 0u - hit;
	hit = hit - hit - carry + 1u;
	g_esp = g_esp + 0x48u;
	return hit;
}

/* Sets up an AI as the level starts: a behaviour record, a group, the functions for its kind, the
   behaviour reset into Idle, a weapon choice, its transform and start_mode sent to the owner, skill and
   aim_scatter, the entity's position as origin, its assigned_target turned into an entity, and
   player_radius. */
void AIInitialize(uint32_t ai, uint32_t owner)
{
	uint32_t assigned_target = 0, change_state = 0, choose_weapon = 0, ebx = 0, entity = 0, entity_ai = 0, flags = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner_3 = 0, player_radius = 0, skill = 0, state_flags = 0, state_flags_2 = 0, target_family = 0, target_object = 0;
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
			target_family = ((int32_t)assigned_target >> 18) & 0x1Fu;
			if (target_family != 1u)
			{
				if (target_family == 5u)
				{
					if (assigned_target != GameObjectLastHandle)
						GameObjectFromHandle(assigned_target, &target_object, &ignored_2, &ignored_3);
					else
						target_object = GameObjectLastObject;
					if (target_object == ebx)
						EntityAI_assigned_target(entity_ai) = ebx;
					else
						EntityAI_assigned_target(entity_ai) = MEM32(target_object + 0x40u);
				}
			}
			else
			{
				if (assigned_target != GameObjectLastHandle)
					GameObjectFromHandle(assigned_target, &target_object, &ignored_2, &ignored_3);
				else
					target_object = GameObjectLastObject;
				if (target_object == ebx)
					EntityAI_assigned_target(entity_ai) = ebx;
				else
					EntityAI_assigned_target(entity_ai) = MEM32(target_object + 0x44u);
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
uint32_t AIRunRule(uint32_t result, uint32_t ai, uint32_t entity, uint32_t rule_index)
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
			result = EntityAI_detail(entity_ai);
			if (result != 0u && (MEM8(EntityAI_flags_VA(entity_ai)) & 1u) != 0u)
			{
				result = AIChannelMask;
				if ((EntityAI_channels(entity_ai) & result) != 0u)
				{
					result = AIGetBehaviourInstance(entity_ai);
					ai_behaviour = result;
					if (ai_behaviour != 0u)
					{
						result = AIStateGetRule(AIBehaviour_current(ai_behaviour), rule_index);
						ai_rule = result;
						if (ai_rule == 0u)
							return result;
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
						result = AIBehaviour_state(ai_behaviour);
						result = AIScheduleRule(result, entity_ai, entity_2, result, rule_index_3, delay_ms);
					}
				}
			}
		}
	}
	return result;
}

/* Unused: LevelAIInitialize without its building of the path graph, the fire steps and the figures. */
uint32_t AIsInitialize(void)
{
	uint32_t count = 0, entity = 0, entity_ai = 0, entity_ai_3 = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;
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
	count = EntityAICount;
	i = 0u;
	if ((int32_t)count > 0)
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
			count = EntityAICount;
			i++;
		} while ((int32_t)i < (int32_t)count);
	}
	i = 0u;
	if ((int32_t)count <= 0)
	{
		f0 = 4e+03;
		t1 = (double)LevelFarPlane;
		AIGroupDestroyCallback = AIGroupDestroy_VA;
		TargetListRebuildRequested = 1u;
		count = (count & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (!(f0 < t1))
		{
			AIFarDistance = LevelFarPlane;
			return count;
		}
		AIFarDistance = 4e+03;
		return count;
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
		count = EntityAICount;
		i++;
	} while ((int32_t)i < (int32_t)count);
	f0 = 4e+03;
	t1 = (double)LevelFarPlane;
	AIGroupDestroyCallback = AIGroupDestroy_VA;
	TargetListRebuildRequested = 1u;
	count = (count & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 < t1))
	{
		AIFarDistance = LevelFarPlane;
		return count;
	}
	AIFarDistance = 4e+03;
	return count;
}

/* Walks the rules of the state the AI arg0 of entity arg1 is in and runs the ones whose action is of
   class arg4 (AIActionClasses): an unscheduled rule, when arg2 is set, at once (its conditions, then its
   action); a scheduled one, when arg3 is set, through AIRunRule, which queues it again. */
uint32_t AIRunRulesOfClass(uint32_t result, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled, uint32_t action_class)
{
	uint32_t action_function = 0, ai_rule = 0, ai_rule_2 = 0, conditions_hold = 0, entity_2 = 0, entity_ai = 0, i = 0, unscheduled = 0;
	uint32_t action_class_2 = 0, run_scheduled_2 = 0, run_unscheduled_2 = 0, result_2 = 0;

	run_unscheduled_2 = run_unscheduled;
	run_scheduled_2 = run_scheduled;
	action_class_2 = action_class;
	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	entity_2 = entity;
	if (entity_2 == 0u)
		return result;
	result = AIGetBehaviourInstance(entity_ai);
	if (result == 0u)
		return result;
	result = AIBehaviour_current(result);
	result_2 = result;
	if (result == 0u)
		return result;
	i = 0u;
	if (AIState_rule_count(result) <= 0)
		return result;
	for (;;)
	{
		ai_rule = AIStateGetRule(result, i);
		ai_rule_2 = ai_rule;
		if (ai_rule_2 == 0u)
		{
			result = MEM32(result_2 + 0x80u);
			i++;
			if ((int32_t)result <= (int32_t)i)
				break;
			result = result_2;
			continue;
		}
		unscheduled = AIRule_unscheduled(ai_rule_2);
		if (unscheduled == 0u)
		{
			if (run_scheduled_2 == 0u)
			{
				result = MEM32(result_2 + 0x80u);
				i++;
				if ((int32_t)result <= (int32_t)i)
					break;
				result = result_2;
				continue;
			}
		}
		else
		{
			if (run_unscheduled_2 == 0u)
			{
				result = MEM32(result_2 + 0x80u);
				i++;
				if ((int32_t)result <= (int32_t)i)
					break;
				result = result_2;
				continue;
			}
			if (unscheduled == 0u)
			{
				if (run_scheduled_2 == 0u)
				{
					result = MEM32(result_2 + 0x80u);
					i++;
					if ((int32_t)result <= (int32_t)i)
						break;
					result = result_2;
					continue;
				}
			}
		}
		if (AIActionClasses((uint32_t)AIRule_action(ai_rule_2)) == action_class_2)
		{
			if (unscheduled == 0u)
				AIRunRule(unscheduled, entity_ai, entity_2, i);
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
		result = MEM32(result_2 + 0x80u);
		i++;
		if ((int32_t)result <= (int32_t)i)
			break;
		result = result_2;
	}
	return result;
}

/* Runs the rules of the AI's state by their actions' class (AIRunRulesOfClass): class 4, the ones that
   change the state, first; then, unless one asked for a state (the instance's next_state), classes 1, 2
   and 3. run_unscheduled and run_scheduled choose the unscheduled and the scheduled rules. */
uint32_t AIRunStateRules(uint32_t result, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled)
{
	uint32_t entity_2 = 0, entity_ai = 0, run_scheduled_2 = 0, run_unscheduled_2 = 0;
	uint32_t result_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = AIGetBehaviourInstance(entity_ai);
		result_2 = result;
		if (result != 0u)
		{
			entity_2 = entity;
			if (entity_2 != 0u)
			{
				run_scheduled_2 = run_scheduled;
				run_unscheduled_2 = run_unscheduled;
				AIRunRulesOfClass(result, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 4u);
				result = result_2;
				if ((uint32_t)AIBehaviour_next_state(result) == 0u)
				{
					result = AIRunRulesOfClass(result, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 1u);
					result = AIRunRulesOfClass(result, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 2u);
					result = AIRunRulesOfClass(result, entity_ai, entity_2, run_unscheduled_2, run_scheduled_2, 3u);
				}
			}
		}
	}
	return result;
}

/* Starts the rules of the state the AI is in: drops the owner's pending rule events (kind 6), runs every
   scheduled rule once (AIRunStateRules), which queues each, and queues the state's start
   (AIScheduleStateStart). From AIEnterNextState, and from AIUpdateDistances, AIRefreshAndStartRules and
   AIChannelActionSetEnabled. */
uint32_t AIStartStateRules(uint32_t result, uint32_t ai, uint32_t owner)
{
	uint32_t entity = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity = owner;
		if (entity != 0u)
		{
			result = EntityAI_pool_index(entity_ai);
			result = TimedEventRemoveMatching(result, EntityAI_owner(entity_ai), result, 1u, 6u);
			result = AIRunStateRules(result, entity_ai, entity, 0u, 1u);
			result = AIScheduleStateStart(result, entity_ai, entity, 0u);
		}
	}
	return result;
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
uint32_t AIEnterNextState(uint32_t result, uint32_t ai, uint32_t owner)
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
			result = AIBehaviourEnterNextState(ai_behaviour_3);
			result = AIStartStateRules(result, entity_ai, entity);
		}
	}
	return result;
}

/* Keeps the AI's distances: to the nearer player (player_distance), to its target (target_distance,
   dropping one with no position), to destination and to origin; sets detail from them and starts the
   state's rules when detail was 0. */
uint32_t AIUpdateDistances(uint32_t result, uint32_t ai, uint32_t owner)
{
	uint8_t flags_2 = 0;
	uint32_t alive = 0, assigned_target = 0, assigned_target_position = 0, can_see = 0, destination = 0, detail = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, flags = 0, frame = 0, has_position = 0, ignored = 0, ignored_3 = 0, origin = 0, owner_position = 0, player = 0, player_2 = 0, player_3 = 0, player_handle = 0, position = 0, position_2 = 0;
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
		result = owner;
		if (result == 0u)
		{
			g_esp = g_esp + 0xCu;
			return result;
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
			owner_position = owner_2 + 8u;
			distance = VectorDistance(owner_position, entity_2 + 8u);
			if (!(distance > (double)EntityAI_player_distance(entity_ai)))
			{
				entity_handle = Player_entity_handle(player_2);
				if (entity_handle != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_3);
				else
					entity_2 = GameObjectLastObject;
				player_distance = VectorDistance(owner_position, entity_2 + 8u);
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
				result = EntityAI_detail(entity_ai);
				if ((int32_t)result > 0 && (int32_t)result <= 4)
				{
					result = detail_2;
					if (result == 0u)
						result = AIStartStateRules(result, entity_ai, entity);
				}
				g_esp = g_esp + 0xCu;
				return result;
			}
			EntityAI_detail(entity_ai) = 3;
			AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
			result = EntityAI_detail(entity_ai);
			if ((int32_t)result > 0 && (int32_t)result <= 4)
			{
				result = detail_2;
				if (result == 0u)
					result = AIStartStateRules(result, entity_ai, entity);
			}
			g_esp = g_esp + 0xCu;
			return result;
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
				result = EntityAI_detail(entity_ai);
				if ((int32_t)result > 0 && (int32_t)result <= 4)
				{
					result = detail_2;
					if (result == 0u)
						result = AIStartStateRules(result, entity_ai, entity);
				}
				g_esp = g_esp + 0xCu;
				return result;
			}
			EntityAI_detail(entity_ai) = 4;
		}
		result = EntityAI_detail(entity_ai);
		if ((int32_t)result > 0 && (int32_t)result <= 4)
		{
			result = detail_2;
			if (result == 0u)
				result = AIStartStateRules(result, entity_ai, entity);
		}
	}
	g_esp = g_esp + 0xCu;
	return result;
}

/* Brings an AI's distances up to date and starts the rules of its state. */
uint32_t AIRefreshAndStartRules(uint32_t result, uint32_t unit, uint32_t target)
{
	uint32_t entity = 0, entity_ai = 0;

	entity_ai = unit;
	if (entity_ai != 0u)
	{
		entity = target;
		if (entity != 0u)
		{
			result = AIUpdateDistances(result, entity_ai, entity);
			result = AIStartStateRules(result, entity_ai, entity);
		}
	}
	return result;
}

/* The AI's update, from its entity's own. Switched off, on no live channel or at detail 0 it stops the
   entity (AIActionStop); otherwise it counts its timers, drops locks out of range, updates its
   distances, answers a state request and runs its group or, in none, its behaviour (AIThink), and stops
   controls left held with no move_steering. */
void AIUpdate(uint32_t entity_ai, uint32_t entity_record)
{
	uint32_t alive = 0, entity = 0, entity_ai_2 = 0, has_group = 0, held = 0, ignored = 0, ignored_2 = 0, second_timer = 0;

	entity_ai_2 = entity_ai;
	if (entity_ai_2 == 0u)
		return;
	entity = entity_record;
	if (entity == 0u)
		return;
	if ((MEM8(EntityAI_flags_VA(entity_ai_2)) & 1u) == 0u || (EntityAI_channels(entity_ai_2) & AIChannelMask) == 0u)
	{
		AIActionStop(alive, entity_ai_2);
		return;
	}
	ObjectHandleIsAlive(EntityAI_owner(entity_ai_2), &alive, &ignored, &ignored_2);
	if (alive == 0u)
		return;
	second_timer = EntityAI_second_timer(entity_ai_2);
	EntityAI_timer(entity_ai_2)++;
	EntityAI_second_timer(entity_ai_2) = second_timer + 1u;
	EntityAI_move_flags(entity_ai_2) = 0u;
	EntityAI_turn_flags(entity_ai_2) = 0u;
	EntityDropTargetOutOfRange(entity + 0x1A0u);
	AIUpdateDistances(alive, entity_ai_2, entity);
	if ((uint32_t)EntityAI_detail(entity_ai_2) == 0u)
	{
		AIActionStop(alive, entity_ai_2);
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
	uint32_t channel_mask = 0, entity = 0, entity_ai = 0, entity_ai_owner_ptr = 0, ignored = 0, ignored_2 = 0, mask_2 = 0, owner_handle = 0;
	uint32_t t1 = 0;

	t1 = enabled;
	channel_mask = AIChannelMask;
	if (t1 == 0u)
	{
		AIChannelMask = channel_mask & ~mask;
		return;
	}
	mask_2 = mask;
	AIChannelMask = channel_mask | mask_2;
	entity_ai_owner_ptr = EntityAI_owner_VA(EntityAIs_VA);
	do
	{
		if (MEM32(entity_ai_owner_ptr + 8u) != 0xFFFFFFFFu && (MEM32(entity_ai_owner_ptr - 0x24u) & mask_2) != 0u)
		{
			owner_handle = MEM32(entity_ai_owner_ptr);
			if (owner_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(owner_handle, &owner_handle, &ignored, &ignored_2);
				entity = owner_handle;
			}
			else
				entity = GameObjectLastObject;
			if (entity_ai_owner_ptr - 0x44u != 0u && entity != 0u)
			{
				entity_ai = entity_ai_owner_ptr - 0x44u;
				AIUpdateDistances(owner_handle, entity_ai, entity);
				AIStartStateRules(owner_handle, entity_ai, entity);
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
void TargetListBuild(uint32_t *p_game_object_family, uint32_t *p_type_count)
{
	uint32_t entity = 0, entity_ai = 0, game_object_family = 0, ignored = 0, ignored_2 = 0, index = 0, is_player = 0, is_vehicle = 0, object = 0, object_count = 0, object_handle = 0, object_type = 0, player_handle = 0, target_list_negative_index = 0, target_list_positive_index = 0, type_count = 0, type_index = 0, valid_target = 0;
	uint32_t object_count_2 = 0, stack = 0, stack_C = 0, stack_10 = 0;

	x86_rep_stos32(TargetListNegative_VA, 0u, 0x1Eu);
	x86_rep_stos32(TargetListPositive_VA, 0u, 0x1Eu);
	game_object_family = GameObjectFamilies(2);
	type_count = GameObjectFamily_type_count(game_object_family);
	*p_type_count = 0u;
	TargetListPositiveCount = 0u;
	TargetListNegativeCount = 0u;
	stack = 0u;
	if ((int32_t)type_count <= 0)
	{
		*p_game_object_family = game_object_family;
		return;
	}
	stack_10 = 0x10u;
	do
	{
		object_type = MEM32(stack_10 + game_object_family);
		if (object_type != 0u)
		{
			object_count = MEM32(object_type + 0x28u);
			index = 0u;
			object_count_2 = object_count;
			stack_C = 0u;
			if ((int32_t)object_count > 0)
			{
				do
				{
					object_handle = MEM32((MEM32(object_type) + 0x1Cu) * index + MEM32(object_type + 0x24u));
					if ((int32_t)(object_handle & 0x7F800000u) > 0)
					{
						if (object_handle != GameObjectLastHandle)
						{
							GameObjectFromHandle(object_handle, &object, &ignored, &ignored_2);
							entity = object;
						}
						else
							entity = GameObjectLastObject;
						entity_ai = EntityGetAI(entity);
						if (entity_ai != 0u)
						{
							valid_target = HandleIsValidTarget(object_handle);
							if (valid_target != 0u)
							{
								target_list_positive_index = TargetListPositiveCount;
								if ((int32_t)target_list_positive_index < 0x1E && MEM32(entity + 0x184u) == 1u)
								{
									TargetListPositive(target_list_positive_index) = object_handle;
									TargetListPositiveCount = target_list_positive_index + 1u;
								}
								target_list_negative_index = TargetListNegativeCount;
								if ((int32_t)target_list_negative_index < 0x1E && MEM32(entity + 0x184u) == 0xFFFFFFFFu)
								{
									TargetListNegative(target_list_negative_index) = object_handle;
									TargetListNegativeCount = target_list_negative_index + 1u;
								}
							}
						}
						else
						{
							player_handle = Players(0);
							is_player = 0u;
							if (player_handle != 0u && MEM32(entity + 0x18Cu) == player_handle)
								is_player = 1u;
							player_handle = Players(1);
							if (player_handle != 0u && MEM32(entity + 0x18Cu) == player_handle)
								is_player = 1u;
							is_vehicle = HandleIsVehicle(object_handle);
							if (is_vehicle != 0u || is_player != 0u)
							{
								valid_target = HandleIsValidTarget(object_handle);
								if (valid_target != 0u)
								{
									target_list_positive_index = TargetListPositiveCount;
									if ((int32_t)target_list_positive_index < 0x1E && MEM32(entity + 0x184u) == 1u)
									{
										TargetListPositive(target_list_positive_index) = object_handle;
										TargetListPositiveCount = target_list_positive_index + 1u;
									}
									target_list_negative_index = TargetListNegativeCount;
									if ((int32_t)target_list_negative_index < 0x1E && MEM32(entity + 0x184u) == 0xFFFFFFFFu)
									{
										TargetListNegative(target_list_negative_index) = object_handle;
										TargetListNegativeCount = target_list_negative_index + 1u;
									}
								}
							}
						}
					}
					index = stack_C + 1u;
					stack_C = index;
				} while ((int32_t)index < (int32_t)object_count_2);
				game_object_family = GameObjectFamilies(2);
			}
		}
		*p_type_count = GameObjectFamily_type_count(game_object_family);
		type_index = stack + 1u;
		stack = type_index;
		stack_10 = stack_10 + 4u;
	} while ((int32_t)type_index < (int32_t)*p_type_count);
	*p_game_object_family = game_object_family;
}

/* Sets the kind of an entity's AI, from the level's entity or the spawn group; 2 gets the other set of
   functions. */
uint32_t EntityAISetKind(uint32_t result, uint32_t table, uint32_t entity, uint32_t value)
{
	uint32_t entity_ai = 0;

	entity_ai = table;
	if (entity_ai != 0u)
	{
		result = entity;
		if (result != 0u)
		{
			result = Entity_ai(result);
			if ((int32_t)result >= 0 && (int32_t)result < 0x26)
			{
				result = (result * 3u) << 8;
				MEM32(result + entity_ai + 0x40u) = value;
			}
		}
	}
	return result;
}

/* Gives an entity a free row of the table of pairs (58 of them) as its pair_slot, its handle on the
   diagonal; 0 when the table is full. */
uint32_t PairTableAddObject(uint32_t value, uint32_t object)
{
	uint32_t first_slot = 0, next_slot = 0, object_pair_next_free = 0, slot = 0;

	slot = ObjectPairNextFree;
	if (slot == 0xFFFFFFFFu)
		return 0u;
	next_slot = slot + 1u;
	first_slot = slot;
	if ((int32_t)next_slot < 0x3A)
		x86_rep_stos32((slot * 0x3Au + next_slot) * 4u + ObjectPairCache_VA, 0u, 0x3Au - next_slot);
	MEM32(slot * 0xECu + ObjectPairCache_VA) = value;
	MEM32(object + 0x21Cu) = slot;
	object_pair_next_free = x86_srem64((uint32_t)((int32_t)next_slot >> 31), next_slot, 0x3Au);
	ObjectPairNextFree = object_pair_next_free;
	if (object_pair_next_free == first_slot)
	{
		ObjectPairNextFree = 0xFFFFFFFFu;
		return 1u;
	}
	while (MEM32(object_pair_next_free * 0xECu + ObjectPairCache_VA) != 0u)
	{
		object_pair_next_free = x86_srem64((uint32_t)((int32_t)(object_pair_next_free + 1u) >> 31), object_pair_next_free + 1u, 0x3Au);
		if (object_pair_next_free == first_slot)
		{
			ObjectPairNextFree = object_pair_next_free;
			ObjectPairNextFree = 0xFFFFFFFFu;
			return 1u;
		}
	}
	ObjectPairNextFree = object_pair_next_free;
	if (object_pair_next_free != first_slot)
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
	uint32_t other_slot = 0, slot = 0;

	slot = Entity_pair_slot(object);
	other_slot = Entity_pair_slot(other);
	if ((int32_t)slot < 0 || (int32_t)other_slot < 0)
		return 0u;
	if ((int32_t)other_slot < (int32_t)slot)
	{
		slot ^= other_slot;
		other_slot ^= slot;
		slot ^= other_slot;
	}
	return ObjectPairCache(other_slot * 0x3Au + slot) & 0x7FFFFFFFu;
}

/* For the AI script's CallStrike: of the spawn group nodes of kind 5 that still have something to spawn,
   sends the one nearest the entity message 0x2B8E. */
uint32_t AICallStrikeOnNearestSpawnGroup(uint32_t object_handle, uint32_t object)
{
	uint32_t frame = 0, group_position = 0, i = 0, ignored = 0, ignored_3 = 0, node_handle = 0, object_position = 0, own_part = 0, result = 0, spawn_group_type = 0, spawned_all = 0;
	uint32_t result_3 = 0, result_2 = 0, stack = 0, object_2 = 0, object_handle_2 = 0;
	float stack_24 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	object_handle_2 = object_handle;
	object_2 = object;
	result = object;
	i = 0u;
	stack = 0x501502F9u;
	result_2 = 0u;
	if (result != 0u)
	{
		spawn_group_type = GameObjectFamily_types(GameObjectFamilies(11))[15];
		result = MEM32(spawn_group_type + 0x28u);
		result_3 = result;
		if ((int32_t)result <= (int32_t)i)
		{
			g_esp = g_esp + 0xCu;
			return result;
		}
		do
		{
			node_handle = MEM32((MEM32(spawn_group_type) + 0x1Cu) * i + MEM32(spawn_group_type + 0x24u));
			if ((int32_t)(node_handle & 0x7F800000u) > 0)
			{
				own_part = NodeGetOwnPart(node_handle);
				if (MEM32(own_part + 0x354u) == 5u)
				{
					spawned_all = SpawnGroupNodeHasSpawnedAll(node_handle);
					if (spawned_all == 0u)
					{
						ObjectHandleGetPosition(node_handle, frame);
						object_position = object_2 + 8u;
						group_position = frame;
						f0 = x87_round(FLOAT_AT(object_position) - FLOAT_AT(group_position));
						f1 = x87_round(FLOAT_AT(object_position + 4u) - FLOAT_AT(group_position + 4u));
						f2 = x87_round(FLOAT_AT(object_position + 8u) - FLOAT_AT(group_position + 8u));
						stack_24 = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
						if (stack_24 < x87_float(stack))
						{
							result_2 = node_handle;
							stack = float_to_bits(stack_24);
						}
					}
				}
			}
			i++;
		} while ((int32_t)i < (int32_t)result_3);
		result = result_2;
		if (result != 0u)
			GameObjectSendMessage(0x2B8Eu, object_handle_2, result, 0u, 0u, 0u, &result, &ignored, &ignored_3);
	}
	g_esp = g_esp + 0xCu;
	return result;
}

typedef volatile struct
{
	float direction_x;
	float direction_y;
	float direction_z;
	float forward_x;
	float forward_y;
	float forward_z;
} ObjectIsInFrontCone_Locals;

/* Whether the target is ahead of the entity: the direction to it is within about 70 degrees of the
   entity's forward (a dot product over 0.35). */
uint32_t ObjectIsInFrontCone(uint32_t entity, uint32_t entity_handle, uint32_t target)
{
	ObjectIsInFrontCone_Locals *local = NULL;
	uint32_t alive = 0, direction = 0, direction_2 = 0, entity_2 = 0, forward = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, target_2 = 0, target_position = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (ObjectIsInFrontCone_Locals *)XBOX_PTR(frame);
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
	target_position = target_2 + 8u;
	position = entity_2 + 8u;
	direction = frame;
	f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(position + 4u));
	t1 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(position + 8u));
	local->direction_x = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(position));
	local->direction_y = (float)f1;
	local->direction_z = (float)t1;
	VectorNormalize(frame, &ignored_3, &ignored64);
	EntityGetForward(frame + 0xCu, entity_2);
	direction_2 = frame;
	forward = frame + 0xCu;
	if (!((float)x87_round(x87_round((double)local->direction_z * (double)local->forward_z) + x87_round(x87_round((double)local->direction_y * (double)local->forward_y) + x87_round((double)local->direction_x * (double)local->forward_x))) > 0.35))
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	g_esp = g_esp + 0x18u;
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t start_y;
	uint32_t start_z;
	float direction_x;
	float direction_y;
	float direction_z;
	float length;
} ObjectPairLineOfSightClear_Locals;

/* Computes the distance between two objects and returns 1 when a SceneHitTreeRaycast between them is
   clear, 0 when blocked. */
uint32_t ObjectPairLineOfSightClear(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t distance_out)
{
	ObjectPairLineOfSightClear_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t direction = 0, distance_out_2 = 0, frame = 0, hit = 0, ignored = 0, ignored_2 = 0, object_a_2 = 0, object_b_2 = 0, position_a = 0, position_a_2 = 0, position_b = 0, start_y = 0, start_z = 0;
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
	position_a = object_a_2 + 0xB8u;
	SceneHitQuery_ignore_b(ObjectPairLineQuery_VA) = MEM32(object_b_2 + 0x194u);
	position_b = object_b_2 + 0xB8u;
	position_a_2 = position_a;
	direction = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(position_b + 4u) - FLOAT_AT(position_a_2 + 4u));
	t1 = x87_round(FLOAT_AT(position_b + 8u) - FLOAT_AT(position_a_2 + 8u));
	local->direction_x = (float)x87_round(FLOAT_AT(position_b) - FLOAT_AT(position_a_2));
	local->direction_y = (float)f1;
	local->direction_z = (float)t1;
	start_y = MEM32(object_a_2 + 0xBCu);
	local->at_0 = MEM32(position_a);
	start_z = MEM32(object_a_2 + 0xC0u);
	local->start_y = start_y;
	local->start_z = start_z;
	VectorNormalize(frame + 0xCu, &ignored, &length);
	local->length = (float)length;
	distance_out_2 = distance_out;
	if (distance_out_2 != 0u)
		MEMF(distance_out_2) = (float)length;
	SceneHitTreeRaycast(frame, 0u, ObjectPairLineQuery_VA, &hit, &ignored_2);
	carry = hit != 0u;
	hit = 0u - hit;
	hit = hit - hit - carry + 1u;
	g_esp = g_esp + 0x1Cu;
	return hit;
}

/* For a walking entity, starts activity 15 and backs it away from its target (MaintainDistSteeringSet,
   the input scaled by skill), unless the target is 3 radii away or more and ahead of it. */
uint32_t AIStartMaintainDist(uint32_t result, uint32_t entity_handle, uint32_t entity, uint32_t target_handle, uint32_t turn_speed)
{
	uint32_t entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle_2 = 0, entity_handle_4 = 0, frame = 0, ignored = 0, ignored_3 = 0;
	float turn_speed_3 = 0;
	double distance = 0, scaled_amount = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_2 = entity;
	if (entity_2 != 0u)
	{
		entity_handle_2 = entity_handle;
		result = EntityGetAI(entity_2);
		entity_ai = result;
		if (entity_ai != 0u)
		{
			scaled_amount = AIScaleBySkill(entity_ai, turn_speed);
			turn_speed_3 = (float)scaled_amount;
			result = MEM32(EntitySpec_walks(Entity_spec(entity_2)));
			if (result != 0u)
			{
				result = AIStartActivity(entity_ai, 0xFu);
				if (result == 0u)
				{
					g_esp = g_esp + 0xCu;
					return result;
				}
				entity_handle_4 = target_handle;
				ObjectHandleGetPosition(entity_handle_4, frame);
				distance = VectorDistance(entity_2 + 8u, frame);
				if (x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))) * 3.0) > distance)
				{
					result = MaintainDistSteeringSet(Entity_move_steering(entity_2), entity_handle_2, 0u, entity_handle_4, float_to_bits(turn_speed_3));
					Entity_move_steering(entity_2) = result;
					g_esp = g_esp + 0xCu;
					return result;
				}
				if (entity_handle_4 != GameObjectLastHandle)
					GameObjectFromHandle(entity_handle_4, &entity_3, &ignored, &ignored_3);
				else
					entity_3 = GameObjectLastObject;
				result = ObjectIsInFrontCone(entity_2, entity_handle_2, entity_3);
				if (result == 0u)
				{
					result = MaintainDistSteeringSet(Entity_move_steering(entity_2), entity_handle_2, 0u, entity_handle_4, float_to_bits(turn_speed_3));
					Entity_move_steering(entity_2) = result;
					g_esp = g_esp + 0xCu;
					return result;
				}
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return result;
}

typedef volatile struct
{
	uint32_t distance_out;
} ObjectPairMeasure_Locals;

/* Measures a pair of entities for the table: their distance and whether the line between them is clear
   (ObjectPairLineOfSightClear), kept for 300 ms. */
uint32_t ObjectPairMeasure(uint32_t other_index, uint32_t distance_initial, uint32_t larger_index, uint32_t object_a, uint32_t handle_b, uint32_t object_b)
{
	ObjectPairMeasure_Locals *local = NULL;
	uint32_t frame = 0, line_clear = 0, other_index_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (ObjectPairMeasure_Locals *)XBOX_PTR(frame);
	local->distance_out = distance_initial;
	other_index_2 = other_index;
	ObjectPairMeasureCount = ObjectPairMeasureCount + 1u;
	ObjectPairCache(larger_index * 0x3Au + other_index_2) = vcGameTime + 0x12Cu;
	line_clear = ObjectPairLineOfSightClear(object_a, handle_b, object_b, frame);
	f0 = x87_float(local->distance_out);
	if (line_clear == 0u)
	{
		ObjectPairCache(other_index_2 * 0x3Au + larger_index) = x87_ftol(f0) & 0x7FFFFFFFu;
		g_esp = g_esp + 4u;
		return 0u;
	}
	ObjectPairCache(other_index_2 * 0x3Au + larger_index) = x87_ftol(f0) | 0x80000000u;
	g_esp = g_esp + 4u;
	return 1u;
}

/* The distance between two entities from the table of pairs, measuring it again (ObjectPairMeasure) when
   there is none or it is old; 0 for one without a pair_slot. */
uint32_t ObjectPairGetDistance(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t expiry_out)
{
	uint32_t entity = 0, entity_2 = 0, expiry_out_2 = 0, object_pair_cache_entry = 0, other_index = 0, pair_slot = 0, pair_slot_2 = 0;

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
		other_index = pair_slot;
		ObjectPairMeasure(other_index, pair_slot, pair_slot_2, entity, handle_b, entity_2);
		return MEM32(object_pair_cache_entry) & 0x7FFFFFFFu;
	}
	if (expiry_out_2 != 0u)
		MEM32(expiry_out_2) = ObjectPairCache(pair_slot * 0x3Au + pair_slot_2);
	object_pair_cache_entry = (pair_slot_2 * 0x3Au + pair_slot) * 4u + ObjectPairCache_VA;
	if ((MEM32(object_pair_cache_entry) & 0x7FFFFFFFu) == 0u || ObjectPairCache(pair_slot * 0x3Au + pair_slot_2) < vcGameTime)
	{
		other_index = pair_slot_2;
		ObjectPairMeasure(other_index, pair_slot, pair_slot, entity, handle_b, entity_2);
	}
	return MEM32(object_pair_cache_entry) & 0x7FFFFFFFu;
}

/* Whether two entities see each other, from the table of pairs: measured again (ObjectPairMeasure) once
   the answer is 300 ms old; also gives how long a kept answer still holds. */
uint32_t ObjectPairIsVisible(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t remaining_ms)
{
	uint32_t carry = 0;
	uint32_t entity = 0, entity_2 = 0, expiry = 0, handle_b_2 = 0, now = 0, other_slot = 0, remaining_ms_2 = 0, slot = 0;

	entity = object_a;
	if (entity == 0u)
		return 0u;
	entity_2 = object_b;
	if (entity_2 == 0u)
		return 0u;
	slot = Entity_pair_slot(entity);
	other_slot = Entity_pair_slot(entity_2);
	if ((int32_t)slot < 0 || (int32_t)other_slot < 0)
		return 0u;
	if ((int32_t)other_slot < (int32_t)slot)
	{
		slot ^= other_slot;
		other_slot ^= slot;
		slot ^= other_slot;
	}
	expiry = ObjectPairCache(slot * 0x3Au + other_slot);
	now = vcGameTime;
	if (now < expiry)
	{
		ObjectPairCacheHits = ObjectPairCacheHits + 1u;
		remaining_ms_2 = remaining_ms;
		if (remaining_ms_2 != 0u)
			MEM32(remaining_ms_2) = expiry - now;
		carry = (ObjectPairCache(other_slot * 0x3Au + slot) & 0x80000000u) > 0u;
		return 0u - (0u - carry);
	}
	handle_b_2 = handle_b;
	other_slot = ObjectPairMeasure(other_slot, handle_b_2, slot, entity, handle_b_2, entity_2);
	return other_slot;
}

/* Empties count AIBehaviour records (no state or activity, number -1, no name, no states, not in use),
   then the script's states and rules. */
void AIBehavioursClear(uint32_t behaviours, uint32_t count)
{
	uint16_t i = 0;
	uint32_t behaviour = 0, count_2 = 0, ebx = 0, index = 0;

	count_2 = count;
	ebx = 0u;
	i = 0u;
	if ((int32_t)count_2 <= 0)
	{
		AIStatesClear();
		AIRulesClear();
		return;
	}
	index = 0u;
	do
	{
		behaviour = index * 0xB8u + behaviours;
		MEM32(behaviour) = ebx;
		MEM32(behaviour + 4u) = ebx;
		MEM32(behaviour + 8u) = ebx;
		MEM32(behaviour + 0xCu) = ebx;
		MEM32(behaviour + 0x10u) = 0xFFFFFFFFu;
		MEM8(behaviour + 0x14u) = ebx;
		MEM32(behaviour + 0xB4u) = ebx;
		i++;
		x86_rep_stos32(behaviour + 0x78u, 0u, 0xEu);
		index = (int16_t)i;
		MEM32(behaviour + 0xB0u) = ebx;
	} while ((int32_t)index < (int32_t)count_2);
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
	uint8_t character = 0;
	uint32_t ai_behaviour = 0, ai_behaviour_2 = 0, destination_word = 0, name_offset = 0, source_name = 0, source_offset = 0, words_left = 0;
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
		source_name = ai_behaviour_2 + 0x14u;
		name_offset = ai_behaviour - source_name + 0x14u;
		do
		{
			character = MEM8(source_name);
			MEM8(name_offset + source_name) = character;
			source_name++;
		} while (character != 0u);
		destination_word = ai_behaviour + 0x78u;
		source_offset = ai_behaviour_2 - ai_behaviour;
		words_left = 0xEu;
		do
		{
			MEM32(destination_word) = MEM32(source_offset + destination_word);
			destination_word += 4u;
			t1 = words_left;
			words_left = t1 - 1u;
		} while (t1 != 1u);
		AIBehaviour_current(ai_behaviour) = AIBehaviour_current(ai_behaviour_2);
	}
}

/* The AI's own behaviour record in AIBehaviourInstances, or 0 when it has none. */
uint32_t AIGetBehaviourInstance(uint32_t ai)
{
	uint32_t behaviour_instance = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		behaviour_instance = EntityAI_behaviour_instance(entity_ai);
		if (behaviour_instance != 0xFFFFFFFFu && (int32_t)behaviour_instance <= 0x26)
		{
			behaviour_instance = behaviour_instance * 0xB8u;
			if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				behaviour_instance += 0x2A87C0u;
				return behaviour_instance;
			}
		}
	}
	return 0u;
}

/* Notes in the AI's behaviour what it is now doing (activity); AIStartActivity calls it. */
void AISetActivity(uint32_t ai, uint32_t activity)
{
	uint32_t behaviour_instance = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		behaviour_instance = EntityAI_behaviour_instance(entity_ai);
		if (behaviour_instance != 0xFFFFFFFFu && (int32_t)behaviour_instance <= 0x26)
		{
			behaviour_instance = behaviour_instance * 0xB8u;
			if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				behaviour_instance += 0x2A87C0u;
				if (behaviour_instance != 0u)
					MEM32(behaviour_instance + 0xCu) = activity;
			}
		}
	}
}

/* Releases the AIData resource and forgets it. */
uint32_t AIDataRelease(void)
{
	uint32_t ai_data = 0;

	ai_data = AIData;
	if (ai_data != 0u)
	{
		g_eax = ai_data;
		ai_data = vcObjectRelease(ai_data);
		AIData = 0u;
	}
	return ai_data;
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
	uint16_t name;
} gcAIDataReadBehaviours_Locals;

/* The third part of aidata.spt: clears the 100 AIBehaviours and reads each behaviour between 0x193 and
   0x194: 0x195 the state it starts in, 0x196 its activity (the file writes 0x195 in its place), 0x197
   its name, and for each of its states 0x199 the state's number (1 to 13) and 0x198 the state's name,
   found with AIStateFindByName and stored in states[number]. A behaviour counts once it had a state. */
void gcAIDataReadBehaviours(uint32_t file)
{
	gcAIDataReadBehaviours_Locals *local = NULL;
	uint32_t ai_behaviour_activity_ptr = 0, behaviours_left = 0, ebx = 0, frame = 0, number = 0, state = 0, state_index = 0, state_number = 0, stream = 0, tag = 0;
	uint32_t file_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x40u;
	frame = g_esp;
	local = (gcAIDataReadBehaviours_Locals *)XBOX_PTR(frame);
	file_2 = file;
	ebx = 0u;
	local->name = 0u;
	x86_rep_stos32(frame + 0xEu, 0u, 0xCu);
	local->at_4[0] = 0u;
	local->at_4[1] = 0u;
	local->at_0 = 0u;
	ai_behaviour_activity_ptr = AIBehaviour_activity_VA(AIBehaviours_VA);
	behaviours_left = 0x64u;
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
		state = MEM32(ai_behaviour_activity_ptr + 0xA4u);
		if (state != ebx)
			AIStateClear(state);
		MEM32(ai_behaviour_activity_ptr + 0xA4u) = ebx;
		t1 = behaviours_left;
		behaviours_left = t1 - 1u;
		ai_behaviour_activity_ptr += 0xB8u;
	} while (t1 != 1u);
	stream = file_2;
	AIBehaviourCount = ebx;
	if (stream == ebx)
	{
		g_esp = g_esp + 0x40u;
		return;
	}
	vcFileReadU32(stream, frame);
	if (local->at_0 != 0x191u)
	{
		do
		{
			vcFileReadU32(stream, frame);
			tag = local->at_0;
			if (tag == 0x192u)
			{
				g_esp = g_esp + 0x40u;
				return;
			}
		} while (tag != 0x191u);
	}
	for (;;)
	{
		vcFileReadU32(stream, frame);
		tag = local->at_0;
		if (tag == 0x193u)
		{
			local->at_4[1] = ebx;
			local->at_4[0] = 0xFFFFFFFFu;
			continue;
		}
		if (tag == 0x195u)
		{
			vcFileReadU32(stream, AIBehaviours((uint32_t)AIBehaviourCount));
			tag = local->at_0;
		}
		if (tag == 0x196u)
		{
			vcFileReadU32(stream, AIBehaviour_activity_VA(AIBehaviours((uint32_t)AIBehaviourCount)));
			tag = local->at_0;
		}
		if (tag == 0x197u)
		{
			vcFileReadBytes(stream, AIBehaviour_name_VA(AIBehaviours((uint32_t)AIBehaviourCount)), 0x64u);
			tag = local->at_0;
		}
		if (tag == 0x199u)
		{
			vcFileReadU32(stream, frame + 4u);
			tag = local->at_0;
		}
		if (tag == 0x198u)
		{
			vcFileReadBytes(stream, frame + 0xCu, 0x32u);
			state_index = AIStateFindByName(frame + 0xCu);
			if ((int32_t)ebx <= (int32_t)state_index)
			{
				state_number = local->at_4[0];
				if ((int32_t)ebx <= (int32_t)state_number)
				{
					MEM32((AIBehaviourCount * 0x2Eu + state_number) * 4u + AIBehaviour_states_VA(AIBehaviours_VA)) = AIStates(state_index);
					local->at_4[1] = 1u;
				}
			}
			tag = local->at_0;
		}
		if (tag == 0x194u)
		{
			if (local->at_4[1] == ebx)
				continue;
			number = AIBehaviourCount;
			AIBehaviour_number(AIBehaviours(number)) = number;
			AIBehaviourCount = number + 1u;
			continue;
		}
		if (tag == 0x192u)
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
	uint32_t behaviour_instance = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		behaviour_instance = EntityAI_behaviour_instance(entity_ai);
		if (behaviour_instance != 0xFFFFFFFFu && (int32_t)behaviour_instance <= 0x26)
		{
			behaviour_instance = behaviour_instance * 0xB8u;
			if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				behaviour_instance += 0x2A87C0u;
				if (behaviour_instance != 0u)
					return MEM32(behaviour_instance + 8u);
			}
		}
	}
	return 0u;
}

/* Takes a free record of AIBehaviourInstances for the AI, empty and in use, and notes it in
   behaviour_instance. */
void AIBehaviourInstanceAllocate(uint32_t ai)
{
	uint32_t ai_behaviour_in_use_ptr = 0, entity_ai = 0, index = 0, instance_count = 0;

	index = 0u;
	ai_behaviour_in_use_ptr = AIBehaviour_in_use_VA(AIBehaviourInstances_VA);
	do
	{
		if (MEM32(ai_behaviour_in_use_ptr) == 0u)
		{
			entity_ai = ai;
			if (entity_ai == 0u || (int32_t)index < 0 || (int32_t)index >= 0x26)
				return;
			EntityAI_behaviour_instance(entity_ai) = index;
			index = index * 0xB8u;
			x86_rep_stos32(index + AIBehaviourInstances_VA, 0u, 0x2Eu);
			instance_count = AIBehaviourInstanceCount;
			MEM32(index + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) = 1u;
			AIBehaviourInstanceCount = instance_count + 1u;
			return;
		}
		index++;
		ai_behaviour_in_use_ptr += 0xB8u;
	} while ((int32_t)ai_behaviour_in_use_ptr < 0x2AA3C4);
	index = 0xFFFFFFFFu;
	entity_ai = ai;
	if (entity_ai == 0u || (int32_t)index < 0 || (int32_t)index >= 0x26)
		return;
	EntityAI_behaviour_instance(entity_ai) = index;
	index = index * 0xB8u;
	x86_rep_stos32(index + AIBehaviourInstances_VA, 0u, 0x2Eu);
	instance_count = AIBehaviourInstanceCount;
	MEM32(index + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) = 1u;
	AIBehaviourInstanceCount = instance_count + 1u;
}

/* Gives the AI's behaviour record back and leaves it without one. */
void AIBehaviourInstanceRelease(uint32_t ai)
{
	uint32_t behaviour_instance = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return;
	behaviour_instance = EntityAI_behaviour_instance(entity_ai);
	if (behaviour_instance == 0xFFFFFFFFu || (int32_t)behaviour_instance > 0x26)
		return;
	behaviour_instance = behaviour_instance * 0xB8u;
	if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
		return;
	behaviour_instance += 0x2A87C0u;
	if (behaviour_instance == 0u)
		return;
	if (MEM32(behaviour_instance + 0xB4u) != 0u)
		AIBehaviourInstanceCount = AIBehaviourInstanceCount - 1u;
	MEM32(behaviour_instance + 0xB4u) = 0u;
	EntityAI_behaviour_instance(entity_ai) = -1;
}

/* Asks the AI for the state next_state: puts it in its behaviour's next_state and marks state_flags
   0x200000 for change_state to answer; nothing while state_flags 0x80 forbids it. The Go actions' and
   the event reactions' way into a state. */
uint32_t AIRequestState(uint32_t result, uint32_t ai, uint32_t next_state)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = EntityAI_behaviour_instance(entity_ai);
		if (result != 0xFFFFFFFFu && (int32_t)result <= 0x26)
		{
			result = result * 0xB8u;
			if (MEM32(result + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				result += 0x2A87C0u;
				if (result != 0u && (int8_t)MEM8(EntityAI_state_flags_VA(entity_ai)) >= 0)
				{
					MEM32(result + 4u) = next_state;
					EntityAI_state_flags(entity_ai) |= 0x200000u;
				}
			}
		}
	}
	return result;
}

/* The kind of state the AI is in: 0 for none; 2 for Alert, Attack, Pursue and Search, the ones with
   something noticed; 3 for states 4, 5, 6 and 12; 1 for the rest (Idle, Return, Pause). GoAlert runs
   from 1 alone, and the event reactions ask for Alert unless it is 2. */
uint32_t AIGetStateCategory(uint32_t ai)
{
	uint32_t behaviour_instance = 0, entity_ai = 0, state = 0;
	uint32_t jump_target = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	behaviour_instance = EntityAI_behaviour_instance(entity_ai);
	if (behaviour_instance == 0xFFFFFFFFu || (int32_t)behaviour_instance > 0x26)
		return 0u;
	behaviour_instance = behaviour_instance * 0xB8u;
	if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
		return 0u;
	behaviour_instance += 0x2A87C0u;
	if (behaviour_instance == 0u)
		return 0u;
	state = MEM32(behaviour_instance);
	if (state > 0xDu)
		return 1u;
	jump_target = MEM32(MEM8(state + 0x2FB10u) * 4u + 0x2FAFCu);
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
	uint32_t behaviour_instance = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		behaviour_instance = EntityAI_behaviour_instance(entity_ai);
		if (behaviour_instance != 0xFFFFFFFFu && (int32_t)behaviour_instance <= 0x26)
		{
			behaviour_instance = behaviour_instance * 0xB8u;
			if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				behaviour_instance += 0x2A87C0u;
				if (behaviour_instance != 0u)
					return MEM32(behaviour_instance);
			}
		}
	}
	return 0u;
}

/* The AI's instance's activity, 0 without one. */
uint32_t AIGetActivity(uint32_t ai)
{
	uint32_t behaviour_instance = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		behaviour_instance = EntityAI_behaviour_instance(entity_ai);
		if (behaviour_instance != 0xFFFFFFFFu && (int32_t)behaviour_instance <= 0x26)
		{
			behaviour_instance = behaviour_instance * 0xB8u;
			if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				behaviour_instance += 0x2A87C0u;
				if (behaviour_instance != 0u)
					return MEM32(behaviour_instance + 0xCu);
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
	uint32_t activity_2 = 0, behaviour_instance = 0, current_activity = 0, entity_ai = 0, own_part = 0, path = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return 0u;
	behaviour_instance = EntityAI_behaviour_instance(entity_ai);
	if (behaviour_instance == 0xFFFFFFFFu || (int32_t)behaviour_instance > 0x26)
		return 1u;
	behaviour_instance = behaviour_instance * 0xB8u;
	if (MEM32(behaviour_instance + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) == 0u)
		return 1u;
	behaviour_instance += 0x2A87C0u;
	if (behaviour_instance == 0u)
		return 1u;
	current_activity = MEM32(behaviour_instance + 0xCu);
	if (current_activity == 0u)
		return 1u;
	path = EntityAI_path(entity_ai);
	activity_2 = activity;
	if (path != 0u)
	{
		own_part = NodeGetOwnPart(path);
		if (own_part != 0u && ((MEM8(own_part + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u) && activity_2 != 6u && activity_2 != 0xDu && current_activity == 6u)
			return 0u;
	}
	if (activity_2 > 0x10u)
		return 0u;
	switch (activity_2)
	{
	case 1:
	case 6:
	case 7:
		if (current_activity == 5u)
			return 0u;
		if (current_activity != 2u)
			return 1u;
		return 0u;
	case 2:
		if (current_activity == 5u)
			return 0u;
		if (current_activity != 0xCu)
			return 1u;
		return 0u;
	case 5:
		if (current_activity == 6u)
			return 0u;
		if (current_activity != 7u)
			return 1u;
		return 0u;
	case 9:
		if (current_activity == 2u)
			return 0u;
		if (current_activity == activity_2 || current_activity == 2u || current_activity == 0xCu || current_activity == 0xEu)
			return 0u;
		if (current_activity != 6u)
			return 1u;
		return 0u;
	case 10:
		if (current_activity == activity_2 || current_activity == 2u || current_activity == 0xCu || current_activity == 0xEu)
			return 0u;
		if (current_activity != 6u)
			return 1u;
		return 0u;
	case 11:
		if (current_activity == 8u || current_activity == 0xBu)
			return 0u;
		if (current_activity != 0xEu)
			return 1u;
		return 0u;
	case 12:
		if (current_activity == 5u)
			return 0u;
		if (current_activity != 6u)
			return 1u;
		return 0u;
	case 13:
		zero = current_activity - 6u == 0u;
		if (zero)
			return 1u;
		return 0u;
	case 8:
		return 0u;
	case 16:
		zero = current_activity - 0xDu == 0u;
		if (zero)
			return 1u;
		return 0u;
	case 15:
		if (current_activity == 0xFu || current_activity == 0xDu || current_activity == 1u)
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
	uint32_t ai_action_function_index = 0, ai_condition_function_index = 0, ai_rule_index = 0, ai_rule_offset = 0, condition_index = 0, condition_read = 0, expected = 0, frame = 0, rule_read = 0, stream = 0, tag = 0;
	uint32_t file_2 = 0;
	uint32_t jump_target = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (gcAIDataReadRules_Locals *)XBOX_PTR(frame);
	file_2 = file;
	rule_read = 0u;
	condition_read = 0u;
	AIRulesClear();
	stream = file_2;
	if (stream != 0u)
	{
		vcFileReadU32(stream, frame);
		tag = local->at_0;
		if (tag != 0xFDE8u)
		{
			do
			{
				if (tag == 0xFFFFFFFFu)
					break;
				tag -= 0xC8u;
				if (tag > 0xDu)
					break;
				jump_target = MEM32(MEM8(tag + 0x30064u) * 4u + 0x30050u);
				switch (jump_target)
				{
				case 0x02FE95u:
					rule_read = 0u;
					vcFileReadU32(stream, AIRules((uint32_t)AIRuleCount));
					ai_rule_offset = AIRuleCount * 0xB0u;
					ai_action_function_index = MEM32(ai_rule_offset + AIRules_VA);
					if ((int32_t)ai_action_function_index >= 0 && (int32_t)ai_action_function_index < 0x30)
					{
						MEM32(ai_rule_offset + AIRule_action_function_VA(AIRules_VA)) = AIActionFunctions(ai_action_function_index);
						rule_read = 1u;
					}
					vcFileReadU32(stream, ai_rule_offset + AIRule_has_conditions_VA(AIRules_VA));
					vcFileReadU32(stream, AIRule_unscheduled_VA(AIRules((uint32_t)AIRuleCount)));
					vcFileReadU32(stream, AIRule_parameter_VA(AIRules((uint32_t)AIRuleCount)));
					vcFileReadBytes(stream, AIRule_name_VA(AIRules((uint32_t)AIRuleCount)), 0x32u);
					vcFileReadU32(stream, AIRule_period_VA(AIRules((uint32_t)AIRuleCount)));
					break;
				case 0x02FF56u:
					if (rule_read != 0u)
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
					condition_read = 0u;
					vcFileReadU32(stream, frame + 4u);
					vcFileReadU32(stream, frame + 8u);
					expected = local->at_8;
					overflow = 0u;
					zero = expected == 0u;
					negative = expected >> 31;
					local->at_8 = ((negative ^ overflow) | zero) == 0u;
					vcFileReadU32(stream, frame + 0xCu);
					vcFileReadU32(stream, frame + 0x14u);
					ai_condition_function_index = local->at_14;
					if ((int32_t)ai_condition_function_index >= 0 && (int32_t)ai_condition_function_index < 0x25)
					{
						local->at_10 = AIConditionFunctions(ai_condition_function_index);
						condition_read = 1u;
					}
					break;
				case 0x02FFF0u:
					if (condition_read != 0u)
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
				vcFileReadU32(stream, frame);
				tag = local->at_0;
			} while (tag != 0xFDE8u);
		}
	}
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint16_t name;
	uint8_t gap_6[96];
	uint16_t at_66;
} gcAIDataReadStates_Locals;

/* The second part of aidata.spt: clears the 30 AIStates and reads each state between 0x12E and 0x12F:
   0x132 its number, 0x131 its name, and for each 0x130 a rule's name in 100 bytes, found with
   AIRuleFindByName and added with AIStateAddRule. A state counts once it had a name. */
void gcAIDataReadStates(uint32_t file)
{
	gcAIDataReadStates_Locals *local = NULL;
	uint32_t ai_state_rules_ptr = 0, file_2 = 0, frame = 0, name_buffer = 0, rule_index = 0, state_read = 0, states_left = 0, tag = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (gcAIDataReadStates_Locals *)XBOX_PTR(frame);
	state_read = 0u;
	local->name = 0u;
	name_buffer = frame + 6u;
	x86_rep_stos32(name_buffer, 0u, 0x18u);
	local->at_66 = 0u;
	local->at_0 = 0u;
	ai_state_rules_ptr = AIState_rules_VA(AIStates_VA);
	states_left = 0x1Eu;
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
		t1 = states_left;
		states_left = t1 - 1u;
		ai_state_rules_ptr += 0xB8u;
	} while (t1 != 1u);
	file_2 = file;
	AIStateCount = 0u;
	if (file_2 != 0u)
	{
		do
		{
			vcFileReadU32(file_2, frame);
			tag = local->at_0;
			if (tag == 0x12Du)
			{
				g_esp = g_esp + 0x68u;
				return;
			}
		} while (tag != 0x12Cu);
		for (;;)
		{
			vcFileReadU32(file_2, frame);
			tag = local->at_0;
			if (tag == 0x12Du)
				break;
			if (tag == 0x12Eu)
			{
				state_read = 0u;
				continue;
			}
			if (tag == 0x132u)
			{
				vcFileReadU32(file_2, AIStates((uint32_t)AIStateCount));
				tag = local->at_0;
			}
			if (tag == 0x131u)
			{
				vcFileReadBytes(file_2, AIState_name_VA(AIStates((uint32_t)AIStateCount)), 0x32u);
				tag = local->at_0;
				state_read = 1u;
			}
			if (tag == 0x130u)
			{
				vcFileReadBytes(file_2, frame + 4u, 0x64u);
				rule_index = AIRuleFindByName(frame + 4u);
				if ((int32_t)rule_index >= 0)
					AIStateAddRule(AIStates((uint32_t)AIStateCount), AIRules(rule_index));
				tag = local->at_0;
			}
			if (tag == 0x12Fu)
			{
				if (state_read == 0u)
					continue;
				AIStateCount = AIStateCount + 1u;
				continue;
			}
			if (tag == 0x12Du)
				break;
		}
	}
	g_esp = g_esp + 0x68u;
}

/* The number in AIStates of the state called name, case aside, or -1. */
uint32_t AIStateFindByName(uint32_t name)
{
	uint16_t index = 0;
	uint32_t ai_state_index = 0, compare = 0, name_2 = 0;

	index = 0u;
	if (AIStateCount <= 0)
		return 0xFFFFFFFFu;
	name_2 = name;
	ai_state_index = 0u;
	for (;;)
	{
		compare = x86_call(crt_stricmp, 0x00030245u, 2, AIState_name_VA(AIStates(ai_state_index)), name_2);
		if (compare == 0u)
			break;
		index++;
		ai_state_index = (int16_t)index;
		if (AIStateCount <= (int32_t)ai_state_index)
			return 0xFFFFFFFFu;
	}
	return (int16_t)index;
}

/* Empties the 30 AIStates: number -1, no name, no rules. */
void AIStatesClear(void)
{
	uint32_t ai_state_rules_ptr = 0, ebx = 0, states_left = 0;
	uint32_t t1 = 0;

	ai_state_rules_ptr = AIState_rules_VA(AIStates_VA);
	states_left = 0x1Eu;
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
		t1 = states_left;
		states_left = t1 - 1u;
		ai_state_rules_ptr += 0xB8u;
	} while (t1 != 1u);
}

/* Empties the 30 AIStates as the game closes, a second copy of AIStatesClear. */
uint32_t AIStatesShutdown(void)
{
	uint32_t ai_state = 0, ai_state_rules_ptr = 0, ebx = 0;

	ai_state_rules_ptr = AIState_rules_VA(AIStates_VA);
	ebx = 0u;
	do
	{
		ai_state = ai_state_rules_ptr - 4u;
		if (ai_state != 0u)
		{
			ai_state = 0u;
			MEM32(ai_state_rules_ptr - 4u) = 0xFFFFFFFFu;
			MEM8(ai_state_rules_ptr + 0x80u) = ebx;
			x86_rep_stos32(ai_state_rules_ptr, 0u, 0x1Eu);
			MEM32(ai_state_rules_ptr + 0x78u) = ebx;
			MEM32(ai_state_rules_ptr + 0x7Cu) = ebx;
		}
		ai_state_rules_ptr += 0xB8u;
	} while ((int32_t)ai_state_rules_ptr < 0x2A87B4);
	return ai_state;
}

/* Returns the result of AIDataCreate. */
uint32_t AIDataCreateInstance(void)
{
	return AIDataCreate();
}

/* Marks the 38 EntityAIs free and the pool empty. */
uint32_t EntityAIPoolReset(uint32_t pool)
{
	uint32_t ai_pool = 0, owner_ptr = 0, slots_left = 0;
	uint32_t t1 = 0;

	ai_pool = pool;
	owner_ptr = ai_pool + 0x4Cu;
	slots_left = 0x26u;
	do
	{
		MEM32(owner_ptr) = 0xFFFFFFFFu;
		t1 = slots_left;
		slots_left = t1 - 1u;
		owner_ptr += 0x300u;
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
void EntityAIPoolGet(uint32_t pool, uint32_t ai_number, uint32_t *p_entity_ai, uint32_t *p_ecx)
{
	uint32_t found_ai = 0;

	found_ai = ai_number;
	if ((int32_t)found_ai >= 0 && (int32_t)found_ai < 0x26)
	{
		*p_ecx = pool;
		if (*p_ecx != 0u)
		{
			found_ai = ((found_ai * 3u) << 8) + *p_ecx;
			*p_entity_ai = found_ai;
			return;
		}
	}
	found_ai = 0u;
	*p_entity_ai = found_ai;
}

/* The next EntityAI in use after the pool's cursor, which moves to it, or 0. */
uint32_t EntityAIPoolFindNextActive(uint32_t pool)
{
	uint32_t ai_pool = 0, current = 0, owner_ptr = 0;

	ai_pool = pool;
	if (ai_pool == 0u)
		return 0u;
	current = AIPool_current(ai_pool);
	if ((int32_t)current < 0 && (int32_t)(current + 1u) >= 0x26)
		return 0u;
	current++;
	if ((int32_t)current >= 0x26)
	{
		AIPool_current(ai_pool) = 0x26;
		return 0u;
	}
	owner_ptr = ((current * 3u) << 8) + ai_pool + 0x4Cu;
	while (MEM32(owner_ptr) != current)
	{
		current++;
		owner_ptr += 0x300u;
		if ((int32_t)current >= 0x26)
		{
			AIPool_current(ai_pool) = 0x26;
			return 0u;
		}
	}
	AIPool_current(ai_pool) = current;
	current = ((current * 3u) << 8) + ai_pool;
	return current;
}

/* Frees the EntityAI under the pool's cursor: gives back its behaviour record, group, figure slot and
   path, and asks for the target list to be rebuilt. */
void EntityAIPoolReleaseCurrent(uint32_t pool)
{
	uint32_t ai_pool = 0, current = 0, entity_ai = 0, group_destroy_callback = 0;
	uint32_t t1 = 0;

	ai_pool = pool;
	if (ai_pool == 0u)
		return;
	current = AIPool_current(ai_pool);
	if ((int32_t)current >= 0 || (int32_t)current < 0x26)
	{
		t1 = ((current * 3u) << 8) + ai_pool;
		entity_ai = t1;
		if (t1 == 0u)
			return;
		if ((int32_t)MEM32(entity_ai + 0x284u) >= 0)
			AIBehaviourInstanceRelease(entity_ai);
		if (MEM32(entity_ai + 0x2A4u) != 0u)
		{
			group_destroy_callback = AIGroupDestroyCallback;
			if (group_destroy_callback != 0u)
				x86_icall(group_destroy_callback, 0x0009B642u, 0x0009B644u, 1, entity_ai);
		}
		EntityAISetSlot(entity_ai, 0xFFFFFFFFu, 0u, MEM32(entity_ai + 0x2C8u), MEM32(entity_ai + 0x2C4u));
		if ((uint32_t)AIPoolReleasingAll == 0u)
			AIAssignPath(entity_ai, 0u, 1u, 0u);
		MEM32(entity_ai + 0x4Cu) = 0xFFFFFFFFu;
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
	uint32_t ai_fire_step_row = 0, choose_weapon = 0, count_2 = 0, entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, step_callback = 0, weapon_choice = 0, weapon_step = 0;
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
	step_callback = AIFireStepRow_callbacks(ai_fire_step_row)[(int32_t)(weapon_choice * 0xBu + weapon_step)];
	if (step_callback != 0u)
	{
		EntityAI_weapon_step(entity_ai) = weapon_step + 1u;
		x86_icall(step_callback, 0x0009B807u, 0x0009B809u, 1, entity_ai);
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
			EntityAI_steering_result_flags(entity_ai_2) = EntityAI_steering_result_flags(entity_ai);
			EntityAI_steering_result_base(entity_ai_2) = EntityAI_steering_result_base(entity_ai);
			EntityAI_target_flags(entity_ai_2) = EntityAI_target_flags(entity_ai);
			EntityAI_move_flags(entity_ai_2) = EntityAI_move_flags(entity_ai);
			EntityAI_turn_flags(entity_ai_2) = EntityAI_turn_flags(entity_ai);
			EntityAI_arrival_flags(entity_ai_2) = EntityAI_arrival_flags(entity_ai);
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
			EntityAI_unused_after_group_limit(entity_ai_2) = EntityAI_unused_after_group_limit(entity_ai);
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
			EntityAI_strikes_called(entity_ai_2) = EntityAI_strikes_called(entity_ai);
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
		EntityAI_steering_result_flags(entity_ai) = edi;
		EntityAI_steering_result_base(entity_ai) = edi;
		EntityAI_target_flags(entity_ai) = edi;
		EntityAI_move_flags(entity_ai) = edi;
		EntityAI_turn_flags(entity_ai) = edi;
		EntityAI_arrival_flags(entity_ai) = edi;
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
		EntityAI_unused_after_group_limit(entity_ai) = edi;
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
		EntityAI_strikes_called(entity_ai) = edi;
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
	uint32_t ai_pool = 0, ecx = 0, entity_ai_2 = 0, owner_ptr = 0, pool_index = 0, slot_ai = 0;

	ai_pool = pool;
	ecx = 0x26u;
	if (ai_pool == 0u || (int32_t)ecx <= AIPool_live_count(ai_pool))
	{
		pool_index = 0xFFFFFFFFu;
		if ((int32_t)ecx <= AIPool_live_count(ai_pool) || pool_index == 0xFFFFFFFFu)
			return 0u;
		slot_ai = ((pool_index * 3u) << 8) + ai_pool;
		EntityAIInit(slot_ai);
		entity_ai_2 = entity_ai;
		EntityAI_pool_index(entity_ai_2) = pool_index;
		EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)pool_index >> 31), pool_index, 0x19u);
		EntityAICopy(slot_ai, entity_ai_2);
		AIPool_live_count(ai_pool)++;
		TargetListRequestRebuild();
		TimedEventRowClear(EntityAI_pool_index(entity_ai_2));
		return 1u;
	}
	pool_index = 0u;
	owner_ptr = ai_pool + 0x4Cu;
	do
	{
		if (MEM32(owner_ptr) == 0xFFFFFFFFu)
		{
			if ((int32_t)ecx <= AIPool_live_count(ai_pool) || pool_index == 0xFFFFFFFFu)
				return 0u;
			slot_ai = ((pool_index * 3u) << 8) + ai_pool;
			EntityAIInit(slot_ai);
			entity_ai_2 = entity_ai;
			EntityAI_pool_index(entity_ai_2) = pool_index;
			EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)pool_index >> 31), pool_index, 0x19u);
			EntityAICopy(slot_ai, entity_ai_2);
			AIPool_live_count(ai_pool)++;
			TargetListRequestRebuild();
			TimedEventRowClear(EntityAI_pool_index(entity_ai_2));
			return 1u;
		}
		owner_ptr += 0x300u;
		pool_index++;
	} while ((int32_t)pool_index < (int32_t)ecx);
	pool_index = 0xFFFFFFFFu;
	if ((int32_t)ecx <= AIPool_live_count(ai_pool) || pool_index == 0xFFFFFFFFu)
		return 0u;
	slot_ai = ((pool_index * 3u) << 8) + ai_pool;
	EntityAIInit(slot_ai);
	entity_ai_2 = entity_ai;
	EntityAI_pool_index(entity_ai_2) = pool_index;
	EntityAI_update_stagger(entity_ai_2) = x86_srem64((uint32_t)((int32_t)pool_index >> 31), pool_index, 0x19u);
	EntityAICopy(slot_ai, entity_ai_2);
	AIPool_live_count(ai_pool)++;
	TargetListRequestRebuild();
	TimedEventRowClear(EntityAI_pool_index(entity_ai_2));
	return 1u;
}

/* Copies a theme: its name, its number and the AI settings in it. */
void AIThemeCopy(uint32_t destination, uint32_t source)
{
	uint8_t character = 0;
	uint32_t ai_theme = 0, ai_theme_2 = 0, name_offset = 0, source_name = 0;

	ai_theme = destination;
	if (ai_theme != 0u)
	{
		ai_theme_2 = source;
		if (ai_theme_2 != 0u)
		{
			source_name = ai_theme_2;
			name_offset = ai_theme - ai_theme_2;
			do
			{
				character = MEM8(source_name);
				MEM8(name_offset + source_name) = character;
				source_name++;
			} while (character != 0u);
			AITheme_number(ai_theme) = AITheme_number(ai_theme_2);
			EntityAICopy(ai_theme + 0x104u, ai_theme_2 + 0x104u);
		}
	}
}

/* Copies new_theme into the first free entry of AIThemes, numbers it and counts it; says whether there
   was room. */
void AIThemesAdd(uint32_t new_theme)
{
	uint32_t ai_theme = 0, ai_theme_number_ptr = 0, ai_theme_offset = 0, theme_count = 0, theme_index = 0;

	ai_theme = new_theme;
	if (ai_theme == 0u)
		return;
	theme_index = 0u;
	ai_theme_number_ptr = AITheme_number_VA(AIThemes_VA);
	while (MEM32(ai_theme_number_ptr) != 0xFFFFFFFFu)
	{
		ai_theme_number_ptr += 0x404u;
		theme_index++;
		if ((int32_t)ai_theme_number_ptr >= 0x2A7300)
			return;
	}
	if (theme_index == 0xFFFFFFFFu)
		return;
	ai_theme_offset = theme_index * 0x404u;
	AIThemeCopy(ai_theme_offset + AIThemes_VA, ai_theme);
	theme_count = AIThemeCount;
	MEM32(ai_theme_offset + AITheme_number_VA(AIThemes_VA)) = theme_index;
	AIThemeCount = theme_count + 1u;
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
	uint8_t character = 0;
	uint32_t activity_radius = 0, ai = 0, ai_theme = 0, attention_radius = 0, battle_range = 0, behaviour_number = 0, ebx = 0, file_3 = 0, flags = 0, frame = 0, group_limit = 0, group_spacing = 0, kind = 0, lock_on_flag = 0, name_offset = 0, name_source = 0, skill = 0, start_mode = 0, team = 0, transform = 0, unused_value = 0;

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
		behaviour_number = local->at_C;
		if (behaviour_number == 0xFFFFFFFFu)
		{
			name_source = frame + 0x48u;
			name_offset = ai_theme - (frame + 0x48u);
			do
			{
				character = MEM8(name_source);
				MEM8(name_offset + name_source) = character;
				name_source++;
			} while (character != ebx);
			g_esp = g_esp + 0x148u;
			return;
		}
		skill = local->at_14;
		MEM32(ai + 0x38u) = local->at_2C;
		attention_radius = local->at_1C;
		MEM32(ai + 0x34u) = skill;
		unused_value = local->at_34;
		MEM32(ai + 0x24u) = attention_radius;
		flags = MEM32(ai);
		MEM32(ai + 0x30u) = unused_value;
		start_mode = local->at_8;
		MEM32(ai + 0x3Cu) = behaviour_number;
		group_limit = local->at_3C;
		MEM32(ai + 0x2A0u) = start_mode;
		lock_on_flag = local->at_20;
		MEM32(ai + 0x2Cu) = group_limit;
		kind = local->at_24;
		MEM32(ai) = flags & ~2u;
		transform = local->at_0;
		MEM32(ai + 0x40u) = kind;
		activity_radius = local->at_10;
		MEM32(ai + 0x29Cu) = transform;
		battle_range = local->at_18;
		MEM32(ai + 0xA4u) = activity_radius;
		MEM32(ai + 0x28u) = battle_range;
		FlagsSetMask(ai, 8u, lock_on_flag);
		if (MEM32(ai + 0x28u) == ebx)
			MEM32(ai + 0x28u) = 0x3E8u;
		group_spacing = local->at_30;
		MEM32(ai + 0x2ACu) = local->at_28;
		team = local->at_38;
		MEM32(ai + 0x2B0u) = group_spacing;
		if (team != 2u)
			MEM32(ai + 0x298u) = team;
		else
			MEM32(ai + 0x298u) = 0xFFFFFFFFu;
		MEM32(ai + 0x2B4u) = local->at_40;
		AISetAimScatterFromSkill(ai);
		name_source = frame + 0x48u;
		name_offset = ai_theme - (frame + 0x48u);
		do
		{
			character = MEM8(name_source);
			MEM8(name_offset + name_source) = character;
			name_source++;
		} while (character != ebx);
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
	uint32_t ai_theme = 0, ai_theme_offset = 0, entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, team = 0, theme_number_2 = 0;

	theme_number_2 = theme_number;
	if ((int32_t)theme_number_2 < 0 || (int32_t)theme_number_2 >= 0xC8)
		ai_theme = 0u;
	else
	{
		ai_theme_offset = theme_number_2 * 0x404u;
		if (MEM32(ai_theme_offset + AITheme_number_VA(AIThemes_VA)) == 0xFFFFFFFFu)
			ai_theme = 0u;
		else
			ai_theme = ai_theme_offset + AIThemes_VA;
	}
	entity_ai = ai;
	if (entity_ai == 0u || ai_theme == 0u)
		return 0u;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return 0u;
	EntityAI_behaviour(entity_ai) = MEM32(ai_theme + 0x140u);
	EntityAI_skill_tier(entity_ai) = MEM32(ai_theme + 0x13Cu);
	EntityAI_skill(entity_ai) = MEM32(ai_theme + 0x138u);
	EntityAI_group_limit(entity_ai) = MEM32(ai_theme + 0x130u);
	EntityAI_attention_radius(entity_ai) = MEM32(ai_theme + 0x128u);
	EntityAI_unused_after_group_limit(entity_ai) = MEM32(ai_theme + 0x134u);
	EntityAI_transform(entity_ai) = MEM32(ai_theme + 0x3A0u);
	EntityAI_start_mode(entity_ai) = MEM32(ai_theme + 0x3A4u);
	EntityAI_activity_radius(entity_ai) = MEMF(ai_theme + 0x1A8u);
	EntityAI_battle_range(entity_ai) = MEM32(ai_theme + 0x12Cu);
	EntityAI_group_mode(entity_ai) = MEM32(ai_theme + 0x3B0u);
	EntityAI_group_spacing(entity_ai) = MEM32(ai_theme + 0x3B4u);
	team = MEM32(ai_theme + 0x39Cu);
	if (team != 2u)
		EntityAI_team(entity_ai) = team;
	else
		EntityAI_team(entity_ai) = -1;
	Entity_side(entity) = EntityAI_team(entity_ai);
	EntityAI_formation(entity_ai) = MEM32(ai_theme + 0x3B8u);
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
	uint32_t frame = 0, stream = 0;
	uint32_t file_3 = 0;

	g_esp = g_esp - 0x408u;
	frame = g_esp;
	local = (gcAIDataReadThemes_Locals *)XBOX_PTR(frame);
	file_3 = file;
	local->at_0 = 0u;
	AIThemesClear();
	stream = file_3;
	vcFileReadU32(stream, frame);
	if (local->at_0 != 0x63DDu)
	{
		do
		{
			AIThemeRead(frame + 4u, 0u, stream);
			AIThemesAdd(frame + 4u);
			vcFileReadU32(stream, frame);
		} while (local->at_0 != 0x63DDu);
	}
	g_esp = g_esp + 0x408u;
}

/* Puts the AI member in the group's first empty slot, twenty at most, and says whether there was room. */
uint32_t AIGroupAddMember(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, member_index = 0, member_ptr = 0;

	ai_group = group;
	if (ai_group == 0u || AIGroup_count(ai_group) >= 0x14)
		return 0u;
	member_index = 0u;
	member_ptr = ai_group + 8u;
	while (MEM32(member_ptr) != 0u)
	{
		member_index++;
		member_ptr += 4u;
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
	uint32_t ai_group = 0, member_index = 0, member_ptr = 0;

	ai_group = group;
	member_index = 0u;
	if (ai_group == 0u)
		return member_index;
	member_ptr = ai_group + 8u;
	do
	{
		if (MEM32(member_ptr) != 0u)
		{
			AIGroup_cursor(ai_group) = member_index;
			return AIGroup_members(ai_group)[(int32_t)member_index];
		}
		member_index++;
		member_ptr += 4u;
	} while ((int32_t)member_index < 0x14);
	member_index = 0u;
	return member_index;
}

/* The next member after the cursor, which moves to it, or 0. */
uint32_t AIGroupGetNextMember(uint32_t group)
{
	uint32_t ai_group = 0, cursor = 0, member_ptr = 0;

	ai_group = group;
	if (ai_group == 0u)
		return 0u;
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
		return 0u;
	member_ptr = ai_group + cursor * 4u + 8u;
	while (MEM32(member_ptr) == 0u)
	{
		cursor++;
		member_ptr += 4u;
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
	uint32_t ai_group = 0, entity_ai = 0, group_2 = 0, member_index = 0, member_ptr = 0, result = 0;

	ai_group = group;
	entity_ai = member;
	group_2 = EntityAI_group(entity_ai);
	result = 0u;
	if (ai_group == 0u)
		return result;
	member_index = 0u;
	member_ptr = ai_group + 8u;
	while (MEM32(member_ptr) != entity_ai)
	{
		member_ptr += 4u;
		member_index++;
		if ((int32_t)member_index >= 0x14)
			return result;
	}
	if (member_index == 0xFFFFFFFFu)
		return result;
	if (group_2 != result)
	{
		AIGroup_leads(group_2) = 1;
		AIGroup_parent(group_2) = result;
	}
	EntityAI_state_flags(entity_ai) &= ~0x81u;
	if ((int32_t)result <= (int32_t)member_index && (int32_t)member_index < 0x14)
	{
		AIGroup_members(ai_group)[(int32_t)member_index] = result;
		AIGroup_count(ai_group)--;
	}
	result = 1u;
	return result;
}

/* Takes every member out of the group and leaves it empty, with no formation. */
uint32_t AIGroupClear(uint32_t result, uint32_t group)
{
	uint32_t ai_group = 0, i = 0, ignored = 0, ignored_2 = 0, member_ptr = 0;

	ai_group = group;
	if (ai_group == 0u)
		return result;
	i = 0u;
	member_ptr = ai_group + 8u;
	do
	{
		result = MEM32(member_ptr);
		if (result == 0u)
		{
			if ((int32_t)i >= 0 && (int32_t)i < 0x14)
			{
				MEM32(member_ptr) = 0u;
				AIGroup_count(ai_group)--;
			}
		}
		else
		{
			ObjectHandleIsAlive(MEM32(result + 0x44u), &result, &ignored, &ignored_2);
			if (result == 0u)
			{
				if ((int32_t)i >= 0 && (int32_t)i < 0x14)
				{
					MEM32(member_ptr) = 0u;
					AIGroup_count(ai_group)--;
				}
			}
			else
				result = AIGroupRemoveMember(ai_group, MEM32(member_ptr));
		}
		i++;
		member_ptr += 4u;
	} while ((int32_t)i < 0x14);
	AIGroup_count(ai_group) = 0;
	AIGroup_cursor(ai_group) = -1;
	AIGroup_formation(ai_group) = 0;
	AIGroup_place_function(ai_group) = 0u;
	return result;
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
	uint32_t ai_behaviour = 0, ai_group_2 = 0, cursor = 0, entity = 0, entity_ai = 0, ignored = 0, ignored_3 = 0, leader = 0, member_ptr = 0, owner = 0, state = 0, state_2 = 0;

	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
		return;
	entity_ai = member;
	if (entity_ai == 0u)
		return;
	cursor = 0u;
	member_ptr = ai_group_2 + 8u;
	while (MEM32(member_ptr) == 0u)
	{
		cursor++;
		member_ptr += 4u;
		if ((int32_t)cursor >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group_2) = cursor;
	leader = AIGroup_members(ai_group_2)[(int32_t)cursor];
	if (leader == 0u)
		return;
	FlagsSetMask(entity_ai, 2u, MEM32(leader) & 2u);
	EntityAI_detail(entity_ai) = MEM32(leader + 0x50u);
	ai_behaviour = AIGetBehaviourInstance(entity_ai);
	if (ai_behaviour == 0u)
		return;
	state = AIGetState(leader);
	state_2 = state;
	state = AIGetState(entity_ai);
	if (state == state_2)
		return;
	EntityAI_state_flags(entity_ai) &= ~0x80u;
	state = AIGetState(leader);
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
	uint16_t target_count = 0;
	uint32_t ai_group = 0, cursor = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, leader = 0, member_ptr = 0, object = 0, owner_handle = 0, target_handle = 0, target_index = 0, targets = 0;

	ai_group = group;
	target_index = 0u;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u)
		return;
	cursor = 0u;
	member_ptr = ai_group + 8u;
	while (MEM32(member_ptr) == 0u)
	{
		cursor++;
		member_ptr += 4u;
		if ((int32_t)cursor >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group) = cursor;
	leader = AIGroup_members(ai_group)[(int32_t)cursor];
	if (leader == 0u)
		return;
	owner_handle = MEM32(leader + 0x44u);
	if (owner_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner_handle, &object, &ignored, &ignored_2);
		targets = object;
	}
	else
		targets = GameObjectLastObject;
	if (targets != 0u)
	{
		entity_handle = ObjectGetTargetHandle(targets);
		targets += 0x1A0u;
		entity_handle_2 = entity_handle;
		if (targets != 0u)
		{
			entity_ai = AIGroupGetNextMember(ai_group);
			if (entity_ai == 0u)
				return;
			do
			{
				target_count = MEM16(targets + 4u);
				target_index++;
				if ((int32_t)(int16_t)target_count <= (int32_t)target_index)
					target_index = 0u;
				if ((int16_t)target_count <= 0)
					target_handle = entity_handle_2;
				else
					target_handle = MEM32(targets + target_index * 4u + 8u);
				AISetTarget(entity_ai, target_handle);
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
	uint32_t ai_group = 0, cursor = 0, frame = 0, leader = 0, member = 0, member_ptr = 0, members = 0, role = 0, role_count_ptr = 0, role_three_count = 0;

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
	member_ptr = members;
	for (;;)
	{
		if (MEM32(member_ptr) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			leader = AIGroup_members(ai_group)[(int32_t)cursor];
			break;
		}
		member_ptr += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			leader = 0u;
			break;
		}
	}
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor < 0x14)
	{
		member_ptr = ai_group + cursor * 4u + 8u;
		do
		{
			if (MEM32(member_ptr) != 0u)
			{
				AIGroup_cursor(ai_group) = cursor;
				member = AIGroup_members(ai_group)[(int32_t)cursor];
				if (member == 0u)
					break;
				for (;;)
				{
					leave_loop = false;
					do
					{
						L_09D754 = false;
						role = MEM32(member + 0x2A8u);
						if ((int32_t)role <= 1 || (int32_t)role >= 8)
							MEM32(member + 0x2A8u) = 0u;
						else
						{
							role_count_ptr = frame + role * 4u;
							MEM32(role_count_ptr) = MEM32(role_count_ptr) + 1u;
						}
						cursor = AIGroup_cursor(ai_group) + 1u;
						if ((int32_t)cursor >= 0x14)
						{
							leave_loop = true;
							break;
						}
						member_ptr = ai_group + cursor * 4u + 8u;
						do
						{
							if (MEM32(member_ptr) != 0u)
							{
								AIGroup_cursor(ai_group) = cursor;
								member = AIGroup_members(ai_group)[(int32_t)cursor];
								if (member == 0u)
									break;
								L_09D754 = true;
							}
							if (L_09D754)
								break;
							member_ptr += 4u;
							cursor++;
						} while ((int32_t)cursor < 0x14);
					} while (L_09D754);
					if (leave_loop)
						break;
					break;
				}
				break;
			}
			member_ptr += 4u;
			cursor++;
		} while ((int32_t)cursor < 0x14);
	}
	local->at_4 = local->at_4 + 1u;
	MEM32(leader + 0x2A8u) = 1u;
	cursor = 0u;
	member_ptr = members;
	do
	{
		if (MEM32(member_ptr) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			break;
		}
		member_ptr += 4u;
		cursor++;
	} while ((int32_t)cursor < 0x14);
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	member_ptr = ai_group + cursor * 4u + 8u;
	while (MEM32(member_ptr) == 0u)
	{
		member_ptr += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
	}
	AIGroup_cursor(ai_group) = cursor;
	member = AIGroup_members(ai_group)[(int32_t)cursor];
	if (member == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	role_three_count = local->at_C;
	do
	{
		if (MEM32(member + 0x2A8u) == 0u)
		{
			if (local->at_4 != 0u)
			{
				if ((int32_t)role_three_count > 4)
					MEM32(member + 0x2A8u) = 6u;
				else
				{
					MEM32(member + 0x2A8u) = 3u;
					role_three_count++;
				}
			}
			else
			{
				MEM32(member + 0x2A8u) = 1u;
				local->at_4 = 1u;
			}
		}
		cursor = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)cursor >= 0x14)
			break;
		member_ptr = ai_group + cursor * 4u + 8u;
		while (MEM32(member_ptr) == 0u)
		{
			member_ptr += 4u;
			cursor++;
			if ((int32_t)cursor >= 0x14)
			{
				g_esp = g_esp + 0x20u;
				return;
			}
		}
		AIGroup_cursor(ai_group) = cursor;
		member = AIGroup_members(ai_group)[(int32_t)cursor];
	} while (member != 0u);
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
	uint32_t ai_group = 0, cursor = 0, edi = 0, frame = 0, leader = 0, member = 0, member_ptr = 0, members = 0, role = 0, role_count_ptr = 0, role_one_count = 0;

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
	member_ptr = members;
	for (;;)
	{
		if (MEM32(member_ptr) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			leader = AIGroup_members(ai_group)[(int32_t)cursor];
			break;
		}
		member_ptr += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			leader = 0u;
			break;
		}
	}
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor < 0x14)
	{
		member_ptr = ai_group + cursor * 4u + 8u;
		do
		{
			if (MEM32(member_ptr) != 0u)
			{
				AIGroup_cursor(ai_group) = cursor;
				member = AIGroup_members(ai_group)[(int32_t)cursor];
				if (member == 0u)
					break;
				for (;;)
				{
					leave_loop = false;
					do
					{
						L_09D8E5 = false;
						role = MEM32(member + 0x2A8u);
						if ((int32_t)role <= 1 || (int32_t)role >= 8)
							MEM32(member + 0x2A8u) = 0u;
						else
						{
							role_count_ptr = frame + role * 4u;
							MEM32(role_count_ptr) = MEM32(role_count_ptr) + 1u;
						}
						cursor = AIGroup_cursor(ai_group) + 1u;
						if ((int32_t)cursor >= 0x14)
						{
							leave_loop = true;
							break;
						}
						member_ptr = ai_group + cursor * 4u + 8u;
						do
						{
							if (MEM32(member_ptr) != 0u)
							{
								AIGroup_cursor(ai_group) = cursor;
								member = AIGroup_members(ai_group)[(int32_t)cursor];
								if (member == 0u)
									break;
								L_09D8E5 = true;
							}
							if (L_09D8E5)
								break;
							member_ptr += 4u;
							cursor++;
						} while ((int32_t)cursor < 0x14);
					} while (L_09D8E5);
					if (leave_loop)
						break;
					break;
				}
				break;
			}
			member_ptr += 4u;
			cursor++;
		} while ((int32_t)cursor < 0x14);
	}
	role_one_count = local->at_4;
	MEM32(leader + 0x2A8u) = 1u;
	cursor = 0u;
	member_ptr = members;
	role_one_count++;
	do
	{
		if (MEM32(member_ptr) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			break;
		}
		member_ptr += 4u;
		cursor++;
	} while ((int32_t)cursor < 0x14);
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	member_ptr = ai_group + cursor * 4u + 8u;
	while (MEM32(member_ptr) == 0u)
	{
		member_ptr += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			g_esp = g_esp + 0x20u;
			return;
		}
	}
	AIGroup_cursor(ai_group) = cursor;
	member = AIGroup_members(ai_group)[(int32_t)cursor];
	if (member == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	edi = 7u;
	do
	{
		if (MEM32(member + 0x2A8u) == 0u)
		{
			if (role_one_count != 0u)
				MEM32(member + 0x2A8u) = edi;
			else
			{
				role_one_count = 1u;
				MEM32(member + 0x2A8u) = 1u;
			}
		}
		cursor = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)cursor >= 0x14)
			break;
		member_ptr = ai_group + cursor * 4u + 8u;
		while (MEM32(member_ptr) == 0u)
		{
			member_ptr += 4u;
			cursor++;
			if ((int32_t)cursor >= 0x14)
			{
				g_esp = g_esp + 0x20u;
				return;
			}
		}
		AIGroup_cursor(ai_group) = cursor;
		member = AIGroup_members(ai_group)[(int32_t)cursor];
	} while (member != 0u);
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
	uint32_t ai_group_in_use_ptr = 0, entity_ai = 0, group = 0, index = 0;

	index = 0u;
	ai_group_in_use_ptr = AIGroup_in_use_VA(AIGroups_VA);
	do
	{
		if (MEM32(ai_group_in_use_ptr) == 0u)
		{
			entity_ai = ai;
			if (entity_ai == 0u || (int32_t)index < 0 || (int32_t)index >= 0x26)
				return;
			index = index * 0xB0u;
			group = index + AIGroups_VA;
			EntityAI_group(entity_ai) = group;
			AIGroupReset(group);
			MEM32(index + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
			return;
		}
		index++;
		ai_group_in_use_ptr += 0xB0u;
	} while ((int32_t)ai_group_in_use_ptr < 0x274F7C);
	index = 0xFFFFFFFFu;
	entity_ai = ai;
	if (entity_ai == 0u || (int32_t)index < 0 || (int32_t)index >= 0x26)
		return;
	index = index * 0xB0u;
	group = index + AIGroups_VA;
	EntityAI_group(entity_ai) = group;
	AIGroupReset(group);
	MEM32(index + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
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
	uint32_t ai_group = 0, edx = 0, entity_ai = 0, formation_index = 0;

	ai_group = group;
	edx = 0u;
	if (ai_group == 0u)
		return;
	entity_ai = ai;
	if (entity_ai == edx)
		return;
	formation_index = EntityAI_formation(entity_ai) - 1u;
	if (formation_index > 5u)
	{
		AIGroup_formation(ai_group) = edx;
		AIGroup_place_function(ai_group) = edx;
		return;
	}
	switch (formation_index)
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
	uint32_t ai_group = 0, cursor = 0, found = 0, member = 0, member_ptr = 0, owner_handle_2 = 0;

	ai_group = group;
	found = 0u;
	if (ai_group == 0u)
		return;
	cursor = 0u;
	member_ptr = ai_group + 8u;
	do
	{
		if (MEM32(member_ptr) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			break;
		}
		cursor++;
		member_ptr += 4u;
	} while ((int32_t)cursor < 0x14);
	cursor = AIGroup_cursor(ai_group) + 1u;
	if ((int32_t)cursor >= 0x14)
		return;
	member_ptr = ai_group + cursor * 4u + 8u;
	while (MEM32(member_ptr) == 0u)
	{
		cursor++;
		member_ptr += 4u;
		if ((int32_t)cursor >= 0x14)
			return;
	}
	AIGroup_cursor(ai_group) = cursor;
	member = AIGroup_members(ai_group)[(int32_t)cursor];
	if (member == 0u)
		return;
	owner_handle_2 = owner_handle;
	do
	{
		if (found != 0u)
			break;
		if (MEM32(member + 0x44u) == owner_handle_2)
		{
			cursor = AIGroup_cursor(ai_group);
			found = 1u;
			if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
			{
				AIGroup_members(ai_group)[(int32_t)cursor] = 0u;
				AIGroup_count(ai_group)--;
			}
		}
		cursor = AIGroup_cursor(ai_group) + 1u;
		if ((int32_t)cursor >= 0x14)
			break;
		member_ptr = ai_group + cursor * 4u + 8u;
		while (MEM32(member_ptr) == 0u)
		{
			cursor++;
			member_ptr += 4u;
			if ((int32_t)cursor >= 0x14)
				return;
		}
		AIGroup_cursor(ai_group) = cursor;
		member = AIGroup_members(ai_group)[(int32_t)cursor];
	} while (member != 0u);
}

/* Takes each follower of the group out and puts it back, so that they fill the lowest slots; AIGroupJoin
   calls it before adding another. */
void AIGroupRebuild(uint32_t member, uint32_t group)
{
	uint32_t ai_group = 0, cursor = 0, member_2 = 0, member_ptr = 0;

	if (member != 0u)
	{
		ai_group = group;
		if (ai_group != 0u)
		{
			cursor = 1u;
			if (AIGroup_count(ai_group) <= 1)
				return;
			member_ptr = ai_group + 0xCu;
			do
			{
				if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
				{
					AIGroup_cursor(ai_group) = cursor;
					member_2 = MEM32(member_ptr);
					if (member_2 != 0u)
					{
						AIGroupRemoveMember(ai_group, member_2);
						AIGroupJoin(ai_group, member_2);
					}
				}
				member_ptr += 4u;
				cursor++;
			} while ((int32_t)cursor < AIGroup_count(ai_group));
		}
	}
}

/* Empties the AI's group, gives its record back and leaves the AI without one. */
uint32_t AIGroupDestroy(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = EntityAI_group(entity_ai);
		if (result != 0u)
		{
			AIGroupClear(result, result);
			result = EntityAI_group(entity_ai);
			if (result != 0u)
			{
				result = AIGroupReset(result);
				EntityAI_group(entity_ai) = 0u;
			}
		}
	}
	return result;
}

/* Puts the AI member into ai_group: its own record stops leading and takes that group as parent, and it
   may no longer ask for states of its own. */
void AIGroupJoin(uint32_t ai_group, uint32_t member)
{
	uint32_t added = 0, ai_group_2 = 0, entity_ai = 0, group = 0;

	entity_ai = member;
	if (entity_ai == 0u)
		return;
	ai_group_2 = ai_group;
	AIGroupRebuild(entity_ai, ai_group_2);
	added = AIGroupAddMember(ai_group_2, entity_ai);
	group = EntityAI_group(entity_ai);
	if (added != 0u && group != 0u)
	{
		AIGroup_leads(group) = 0;
		AIGroup_parent(group) = ai_group_2;
	}
	EntityAI_state_flags(entity_ai) |= 0x80u;
}

/* A leader's update in place of its own: with nothing noticed, it attacks the target of the first member
   that has one; its role handler runs, the followers get targets and its state, and every 660 ms they
   are placed (formation 1 flocks them, the others put each at an offset from the leader) unless a member
   has broken the group up (state 2). Then the followers' role handlers run. */
void AIGroupUpdate(uint32_t group_record)
{
	uint32_t ai_group = 0, ai_group_3 = 0, alive = 0, cursor = 0, cursor_2 = 0, destination = 0, edi = 0, esi = 0, formation_index = 0, i = 0, i_2 = 0, i_3 = 0, ignored = 0, ignored_2 = 0, leader = 0, leader_ai = 0, leader_copy = 0, leader_object = 0, member = 0, member_2 = 0, member_3 = 0, member_object = 0, member_object_2 = 0, member_ptr = 0, member_ptr_2 = 0, member_ptr_3 = 0, member_ptr_4 = 0, member_ptr_5 = 0, member_ptr_6 = 0, members_left = 0, members_left_2 = 0, move_flags = 0, now = 0, object = 0, owner_handle = 0, owner_handle_2 = 0, owner_handle_3 = 0, owner_object = 0, place = 0, place_function = 0, role_handler = 0, role_handler_index = 0, state = 0, state_category = 0, target_handle = 0, target_handle_3 = 0;
	uint32_t place_3 = 0, member_ptr_7 = 0, leader_2 = 0, group_record_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	group_record_2 = group_record;
	ai_group = group_record;
	if (ai_group == 0u || (uint32_t)AIGroup_mode(ai_group) == 0u)
		return;
	cursor = 0u;
	member_ptr_2 = ai_group + 8u;
	for (;;)
	{
		if (MEM32(member_ptr_2) != 0u)
		{
			AIGroup_cursor(ai_group) = cursor;
			leader = AIGroup_members(ai_group)[(int32_t)cursor];
			break;
		}
		member_ptr_2 += 4u;
		cursor++;
		if ((int32_t)cursor >= 0x14)
		{
			leader = 0u;
			break;
		}
	}
	leader_2 = leader;
	state_category = AIGetStateCategory(leader);
	if (state_category != 2u)
	{
		i_3 = 1u;
		member_ptr_6 = ai_group + 0xCu;
		do
		{
			member_3 = MEM32(member_ptr_6);
			if (member_3 != 0u)
			{
				state_category = AIGetStateCategory(member_3);
				if (state_category == 2u || MEM32(member_3 + 0xBCu) != 0u)
				{
					ObjectHandleIsAlive(MEM32(member_3 + 0xBCu), &alive, &ignored, &ignored_2);
					if (alive == 0u)
						break;
					target_handle = MEM32(member_3 + 0xBCu);
					if (target_handle == 0u)
						break;
					target_handle_3 = target_handle;
					leader_copy = leader_2;
					AISetTarget(leader_copy, target_handle_3);
					AIRequestState(alive, leader_copy, 3u);
					break;
				}
			}
			member_ptr_6 += 4u;
			i_3++;
		} while ((int32_t)i_3 < 0x14);
	}
	i_2 = 1u;
	member_ptr = ai_group + 0xCu;
	esi = 0x80000u;
	for (;;)
	{
		member_2 = MEM32(member_ptr);
		if (member_2 == 0u || (MEM32(member_2 + 4u) & esi) == 0u)
		{
			member_ptr += 4u;
			i_2++;
			if ((int32_t)i_2 < 0x14)
				continue;
			AIGroup_state(ai_group) = 1;
			break;
		}
		AIGroup_state(ai_group) = 2;
		break;
	}
	leader_ai = leader_2;
	MEM32(leader_ai + 4u) = MEM32(leader_ai + 4u) & ~1u;
	if ((uint32_t)AIGroup_mode(ai_group) != 0u)
	{
		role_handler_index = MEM32(leader_ai + 0x2A8u);
		if ((int32_t)role_handler_index > 0 && (int32_t)role_handler_index < 8)
		{
			role_handler = AIGroup_role_handlers(ai_group)[(int32_t)role_handler_index];
			if (role_handler != 0u)
			{
				x86_icall(role_handler, 0x0009DE54u, 0x0009DE56u, 2, ai_group, leader_ai);
				owner_handle = MEM32(leader_ai + 0x44u);
				if (owner_handle != GameObjectLastHandle)
					GameObjectFromHandle(owner_handle, &owner_object, &ignored, &ignored_2);
				else
					owner_object = GameObjectLastObject;
				AIAnswerStateRequest(leader_ai, owner_object);
			}
		}
	}
	AIGroupSetMemberTargets(ai_group);
	member_ptr_4 = ai_group + 0xCu;
	members_left_2 = 0x13u;
	do
	{
		member = MEM32(member_ptr_4);
		if (member != 0u)
			AIGroupCopyLeaderState(ai_group, member);
		t1 = members_left_2;
		members_left_2 = t1 - 1u;
		member_ptr_4 += 4u;
	} while (t1 != 1u);
	state = AIGroup_state(ai_group);
	if (state != 1u)
	{
		if (state == 2u)
		{
			cursor = 1u;
			if (AIGroup_count(ai_group) > 1)
			{
				member_ptr_3 = ai_group + 0xCu;
				do
				{
					if ((int32_t)cursor >= 0 && (int32_t)cursor < 0x14)
					{
						AIGroup_cursor(ai_group) = cursor;
						member_2 = MEM32(member_ptr_3);
						if (member_2 != 0u)
							MEM32(member_2 + 4u) = MEM32(member_2 + 4u) & ~1u;
					}
					member_ptr_3 += 4u;
					cursor++;
				} while ((int32_t)cursor < AIGroup_count(ai_group));
			}
		}
	}
	else
	{
		now = TimedEventsTime;
		if (MEM32(leader_ai + 0x2B8u) + 0x294u < now)
		{
			MEM32(leader_ai + 0x2B8u) = now;
			formation_index = AIGroup_formation(ai_group) - 1u;
			if (formation_index <= 5u)
			{
				switch (formation_index)
				{
				case 0:
					owner_handle_3 = MEM32(leader_ai + 0x44u);
					if (owner_handle_3 != GameObjectLastHandle)
						GameObjectFromHandle(owner_handle_3, &leader_object, &ignored, &ignored_2);
					else
						leader_object = GameObjectLastObject;
					member_ptr_3 = ai_group + 0xCu;
					members_left = 0x13u;
					edi = 1u;
					do
					{
						member_2 = MEM32(member_ptr_3);
						if (member_2 != 0u)
							MEM32(member_2 + 4u) = MEM32(member_2 + 4u) | edi;
						t2 = members_left;
						members_left = t2 - 1u;
						member_ptr_3 += 4u;
					} while (t2 != 1u);
					if (leader_object == 0u || MEM32(leader_object + 0xA0u) != 0u)
					{
						AIGroupSpreadMembers(ai_group);
						member_ptr_4 = ai_group + 0xCu;
						members_left_2 = 0x13u;
						do
						{
							member = MEM32(member_ptr_4);
							if (member != 0u && (MEM8(member + 4u) & 0x10u) == 0u)
							{
								owner_handle = MEM32(member + 0x44u);
								if (owner_handle != GameObjectLastHandle)
									GameObjectFromHandle(owner_handle, &member_object, &ignored, &ignored_2);
								else
									member_object = GameObjectLastObject;
								member_2 = MEM32(member_ptr_4);
								EntityStartMoveToPoint(MEM32(member_2 + 0x44u), member_object, member_2 + 0x58u, 0x3F800000u, 0x40800000u);
							}
							t3 = members_left_2;
							members_left_2 = t3 - 1u;
							member_ptr_4 += 4u;
						} while (t3 != 1u);
					}
					else
					{
						member_ptr_4 = ai_group + 0xCu;
						members_left_2 = 0x13u;
						do
						{
							member = MEM32(member_ptr_4);
							if (member != 0u)
							{
								owner_handle = MEM32(member + 0x44u);
								if (owner_handle != GameObjectLastHandle)
									GameObjectFromHandle(owner_handle, &member_object, &ignored, &ignored_2);
								else
									member_object = GameObjectLastObject;
								if (MEM32(member_object + 0xA0u) != 0u)
								{
									member_object = MEM32(MEM32(member_ptr_4) + 0x44u);
									if (member_object != GameObjectLastHandle)
										GameObjectFromHandle(member_object, &member_object, &ignored, &ignored_2);
									AIActionStop(member_object, MEM32(member_ptr_4));
								}
							}
							t4 = members_left_2;
							members_left_2 = t4 - 1u;
							member_ptr_4 += 4u;
						} while (t4 != 1u);
					}
					break;
				case 1:
				case 2:
				case 3:
				case 5:
					ai_group_3 = group_record_2;
					member_ptr = ai_group_3 + 0xCu;
					i = 1u;
					place = 0u;
					member_ptr_7 = member_ptr;
					do
					{
						member_3 = MEM32(member_ptr);
						if (member_3 != 0u)
						{
							MEM32(member_3 + 4u) = MEM32(member_3 + 4u) | 1u;
							place_function = AIGroup_place_function(ai_group_3);
							if (place_function != 0u)
							{
								x86_icall(place_function, 0x0009E02Eu, 0x0009E030u, 3, ai_group_3, i, place);
								place++;
								place_3 = place;
								if ((MEM8(member_3 + 4u) & 0x10u) == 0u)
								{
									owner_handle = MEM32(member_3 + 0x44u);
									if (owner_handle != GameObjectLastHandle)
									{
										GameObjectFromHandle(owner_handle, &object, &ignored, &ignored_2);
										member_object_2 = object;
									}
									else
										member_object_2 = GameObjectLastObject;
									move_flags = MEM32(member_3 + 0x18u);
									owner_handle_2 = MEM32(member_3 + 0x44u);
									MEM32(member_3 + 0x1Cu) = MEM32(member_3 + 0x1Cu) | 0x10u;
									destination = member_3 + 0x58u;
									MEM32(member_3 + 0x18u) = move_flags | 0x1078u;
									EntityReplaceTurnSteering(move_flags, owner_handle_2, member_object_2, destination, 1u);
									EntityReplaceFollowAtOffsetSteering(MEM32(member_3 + 0x44u), member_object_2, MEM32(leader_2 + 0x44u), destination);
									place = place_3;
									ai_group_3 = group_record_2;
								}
							}
						}
						member_ptr = member_ptr_7 + 4u;
						i++;
						member_ptr_7 = member_ptr;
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
	member_ptr_5 = ai_group + 0xCu;
	do
	{
		if ((int32_t)cursor_2 >= 0 && (int32_t)cursor_2 < 0x14)
		{
			AIGroup_cursor(ai_group) = cursor_2;
			member_3 = MEM32(member_ptr_5);
			if (member_3 != 0u && (uint32_t)AIGroup_mode(ai_group) != 0u)
			{
				role_handler_index = MEM32(member_3 + 0x2A8u);
				if ((int32_t)role_handler_index > 0 && (int32_t)role_handler_index < 8)
				{
					role_handler = AIGroup_role_handlers(ai_group)[(int32_t)role_handler_index];
					if (role_handler != 0u)
					{
						x86_icall(role_handler, 0x0009E138u, 0x0009E13Au, 2, ai_group, member_3);
						owner_handle = MEM32(member_3 + 0x44u);
						if (owner_handle != GameObjectLastHandle)
							GameObjectFromHandle(owner_handle, &member_object, &ignored, &ignored_2);
						else
							member_object = GameObjectLastObject;
						AIAnswerStateRequest(member_3, member_object);
					}
				}
			}
		}
		member_ptr_5 += 4u;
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
uint32_t AIGroupSortNearestFirst(uint32_t passthrough, uint32_t group)
{
	uint32_t ai_group = 0, entries_left = 0, frame = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, leader = 0, leader_handle = 0, leader_object = 0, leader_object_again = 0, leader_position = 0, member = 0, member_ptr = 0, other_position = 0, sort_entry = 0;
	uint32_t member_ptr_2 = 0, passthrough_2 = 0, group_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x108u;
	frame = g_esp;
	group_2 = group;
	ai_group = group;
	i = 0u;
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x108u;
		return passthrough;
	}
	sort_entry = frame + 0x18u;
	entries_left = 0x14u;
	do
	{
		if (sort_entry != i)
		{
			MEM32(sort_entry + 4u) = i;
			MEM32(sort_entry) = i;
		}
		t1 = entries_left;
		entries_left = t1 - 1u;
		sort_entry += 8u;
	} while (t1 != 1u);
	member_ptr = ai_group + 8u;
	passthrough_2 = passthrough;
	leader = MEM32(member_ptr);
	leader_handle = MEM32(leader + 0x44u);
	member_ptr_2 = member_ptr;
	if (leader_handle != GameObjectLastHandle)
		GameObjectFromHandle(leader_handle, &leader_object, &ignored, &ignored_2);
	else
		leader_object = GameObjectLastObject;
	EntityCopyPosition(leader_object, frame + 0xCu);
	do
	{
		member = MEM32(member_ptr);
		MEM32(frame + 0x1Cu + i * 8u) = i;
		if (member != 0u)
		{
			leader_handle = MEM32(leader + 0x44u);
			if (leader_handle != GameObjectLastHandle)
				GameObjectFromHandle(leader_handle, &leader_object_again, &ignored, &ignored_2);
			else
				leader_object_again = GameObjectLastObject;
			EntityCopyPosition(leader_object_again, frame);
			other_position = frame;
			leader_position = frame + 0xCu;
			f0 = x87_round(FLOAT_AT(other_position) - FLOAT_AT(leader_position));
			f1 = x87_round(FLOAT_AT(other_position + 4u) - FLOAT_AT(leader_position + 4u));
			f2 = x87_round(FLOAT_AT(other_position + 8u) - FLOAT_AT(leader_position + 8u));
			MEMF(frame + 0x18u + i * 8u) = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
		}
		else
			MEM32(frame + 0x18u + i * 8u) = 0x501502F9u;
		i++;
		member_ptr += 4u;
	} while ((int32_t)i < 0x14);
	x86_call(crt_qsort, 0x0009E348u, 4, frame + 0x18u, 0x14u, 8u, FloatCompare_VA);
	i_2 = 0u;
	do
	{
		MEM32(frame + 0xB8u + i_2 * 4u) = AIGroup_members(group_2)[(int32_t)(MEM32(frame + 0x1Cu + i_2 * 8u))];
		i_2++;
	} while ((int32_t)i_2 < 0x14);
	x86_rep_movs32(member_ptr_2, frame + 0xB8u, 0x14u);
	passthrough = passthrough_2;
	g_esp = g_esp + 0x108u;
	return passthrough;
}

/* Meant to give the slot of the member nearest to the one in slot member; it measures that one against
   itself every time and so always gives 0, the leader's slot. */
uint32_t AIGroupFindNearestMember(uint32_t group, uint32_t reference_index)
{
	uint32_t ai_group = 0, frame = 0, ignored = 0, ignored_2 = 0, member = 0, member_object = 0, member_position = 0, next_index = 0, owner_handle = 0, reference_index_2 = 0, reference_object = 0, reference_position = 0, result = 0;
	uint32_t result_2 = 0, stack = 0, stack_200000 = 0;
	float stack_2C = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	ai_group = group;
	result = 0xFFFFFFFFu;
	stack = 0x501502F9u;
	result_2 = 0xFFFFFFFFu;
	if (ai_group == 0u)
	{
		g_esp = g_esp + 0x18u;
		return result;
	}
	reference_index_2 = reference_index;
	owner_handle = MEM32(AIGroup_members(ai_group)[(int32_t)reference_index_2] + 0x44u);
	if (owner_handle != GameObjectLastHandle)
		GameObjectFromHandle(owner_handle, &reference_object, &ignored, &ignored_2);
	else
		reference_object = GameObjectLastObject;
	EntityCopyPosition(reference_object, frame + 0xCu);
	stack_200000 = 0u;
	do
	{
		if ((int32_t)reference_index_2 >= 0 && (int32_t)reference_index_2 < 0x14)
		{
			AIGroup_cursor(ai_group) = reference_index_2;
			member = AIGroup_members(ai_group)[(int32_t)reference_index_2];
			if (member != 0u)
			{
				owner_handle = MEM32(member + 0x44u);
				if (owner_handle != GameObjectLastHandle)
					GameObjectFromHandle(owner_handle, &member_object, &ignored, &ignored_2);
				else
					member_object = GameObjectLastObject;
				EntityCopyPosition(member_object, frame);
				member_position = frame;
				reference_position = frame + 0xCu;
				f0 = x87_round(FLOAT_AT(member_position) - FLOAT_AT(reference_position));
				f1 = x87_round(FLOAT_AT(member_position + 4u) - FLOAT_AT(reference_position + 4u));
				f2 = x87_round(FLOAT_AT(member_position + 8u) - FLOAT_AT(reference_position + 8u));
				stack_2C = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
				if (stack_2C < x87_float(stack))
				{
					stack = float_to_bits(stack_2C);
					result_2 = stack_200000;
				}
			}
		}
		next_index = stack_200000 + 1u;
		stack_200000 = next_index;
	} while ((int32_t)next_index < 0x14);
	result = result_2;
	g_esp = g_esp + 0x18u;
	return result;
}

/* For a group that takes in the AIs near it: drops the members that died, are of another kind or are
   beyond radius, takes in unheld AIs of the same side and kind within spacing, up to the leader's
   group_limit (ten at most), and gives out roles again. */
void AIGroupRefreshNearby(uint32_t group)
{
	bool L_09E5C2 = false, leave_loop = false;
	uint32_t ai_group = 0, alive = 0, assign_roles = 0, count = 0, cursor = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, frame = 0, group_2 = 0, group_limit = 0, group_limit_2 = 0, held = 0, i = 0, ignored = 0, ignored_2 = 0, leader_position = 0, member = 0, member_object = 0, member_position = 0, member_ptr = 0, object = 0, owner = 0, owner_handle = 0, walks = 0;
	uint32_t walks_2 = 0, side = 0, entity_ai_5 = 0, i_2 = 0, entity_5 = 0;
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
	walks = MEM32(EntitySpec_walks(Entity_spec(entity_3)));
	walks_2 = walks;
	side = Entity_side(entity_3);
	entity_ai = AIGroupGetNextMember(ai_group);
	member = entity_ai;
	if (member != 0u)
	{
		for (;;)
		{
			leave_loop = false;
			do
			{
				L_09E5C2 = false;
				owner_handle = MEM32(member + 0x44u);
				if (owner_handle != GameObjectLastHandle)
				{
					GameObjectFromHandle(owner_handle, &object, &ignored, &ignored_2);
					member_object = object;
				}
				else
					member_object = GameObjectLastObject;
				ObjectHandleIsAlive(MEM32(member + 0x44u), &alive, &ignored, &ignored_2);
				if (alive != 0u)
				{
					if (MEM32(MEM32(MEM32(member_object) + 0xE8u)) != walks)
						AIGroupRemoveMember(ai_group, member);
					else
					{
						EntityCopyPosition(member_object, frame);
						leader_position = frame + 0xCu;
						member_position = frame;
						f0 = x87_round(FLOAT_AT(leader_position) - FLOAT_AT(member_position));
						f1 = x87_round(FLOAT_AT(leader_position + 4u) - FLOAT_AT(member_position + 4u));
						f2 = x87_round(FLOAT_AT(leader_position + 8u) - FLOAT_AT(member_position + 8u));
						if ((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))) >= (double)AIGroup_radius(ai_group))
							AIGroupRemoveMember(ai_group, member);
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
				member_ptr = ai_group + cursor * 4u + 8u;
				do
				{
					if (MEM32(member_ptr) != 0u)
					{
						AIGroup_cursor(ai_group) = cursor;
						member = AIGroup_members(ai_group)[(int32_t)cursor];
						if (member == 0u)
							break;
						L_09E5C2 = true;
					}
					if (L_09E5C2)
						break;
					cursor++;
					member_ptr += 4u;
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
							if (side == (uint32_t)Entity_side(entity_2) && walks_2 == MEM32(EntitySpec_walks(Entity_spec(entity_2))) && (uint32_t)AIGroup_leads(group_2) != 0u)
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
	uint32_t ai_group = 0, alive = 0, assign_roles = 0, count = 0, cursor = 0, ebp = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, group_2 = 0, group_limit = 0, group_limit_2 = 0, held = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, member_ptr = 0, owner = 0, owner_handle = 0, pool_number = 0;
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
	member = entity_ai;
	if (member != ebp)
	{
		for (;;)
		{
			leave_loop = false;
			do
			{
				L_09E880 = false;
				owner_handle = MEM32(member + 0x44u);
				if (owner_handle != GameObjectLastHandle)
					GameObjectFromHandle(owner_handle, &ignored_3, &ignored, &ignored_2);
				ObjectHandleIsAlive(MEM32(member + 0x44u), &alive, &ignored, &ignored_2);
				if (alive == 0u)
				{
					cursor = AIGroup_cursor(ai_group);
					if ((int32_t)ebp <= (int32_t)cursor && (int32_t)cursor < 0x14)
					{
						AIGroup_members(ai_group)[(int32_t)cursor] = ebp;
						AIGroup_count(ai_group)--;
					}
				}
				if (MEM32(member + 0x2E4u) != (uint32_t)EntityAI_group_id(entity_ai_2))
					AIGroupRemoveMember(ai_group, member);
				cursor = AIGroup_cursor(ai_group) + 1u;
				if ((int32_t)cursor >= 0x14)
				{
					leave_loop = true;
					break;
				}
				member_ptr = ai_group + cursor * 4u + 8u;
				do
				{
					if (MEM32(member_ptr) != ebp)
					{
						AIGroup_cursor(ai_group) = cursor;
						member = AIGroup_members(ai_group)[(int32_t)cursor];
						if (member == ebp)
							break;
						L_09E880 = true;
					}
					if (L_09E880)
						break;
					member_ptr += 4u;
					cursor++;
				} while ((int32_t)cursor < 0x14);
			} while (L_09E880);
			if (leave_loop)
				break;
			break;
		}
	}
	pool_number = 0u;
	stack = 0u;
	do
	{
		if (EntityAICount <= (int32_t)pool_number)
			break;
		count = AIGroup_count(ai_group);
		if ((int32_t)count >= 0xA)
			break;
		group_limit = EntityAI_group_limit(entity_ai_2);
		if ((int32_t)group_limit >= 0xA)
			group_limit = 0xAu;
		if ((int32_t)group_limit <= (int32_t)count)
			break;
		EntityAIPoolGet(EntityAIs_VA, pool_number, &entity_ai, &ignored);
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
		pool_number = stack + 1u;
		stack = pool_number;
	} while ((int32_t)pool_number < 0x14);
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
	uint32_t entity_ai = 0, group = 0, mode_minus_one = 0;
	uint32_t t1 = 0;
	double spacing = 0;

	entity_ai = ai;
	AIGroupAllocate(entity_ai);
	group = EntityAI_group(entity_ai);
	if (group == 0u)
		return;
	t1 = EntityAI_group_mode(entity_ai);
	mode_minus_one = t1 - 1u;
	if (t1 == 1u)
		AIGroupInitPrimary(group, entity_ai);
	else
	{
		if (mode_minus_one != 1u)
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
	uint32_t difficulty = 0, difficulty_minus_one = 0, entity_ai = 0, random_number = 0, roll = 0, skill_minus_one = 0, threshold = 0;
	uint32_t t1 = 0, t2 = 0;

	entity_ai = ai;
	threshold = 0u;
	if (entity_ai == 0u)
		return 0u;
	random_number = vcRandom();
	roll = x86_urem64(0u, random_number, 0x64u);
	if ((uint32_t)EntityAI_team(entity_ai) == 0xFFFFFFFFu)
	{
		t1 = Difficulty;
		difficulty = t1;
		if (t1 == 0u)
			threshold = 0xFFFFFFF6u;
		else
		{
			t2 = difficulty;
			difficulty_minus_one = t2 - 1u;
			if (t2 == 1u)
				threshold = 0u;
			else if (difficulty_minus_one == 1u)
				threshold = 0xAu;
		}
	}
	skill_minus_one = EntityAI_skill(entity_ai) - 1u;
	if (skill_minus_one > 4u)
	{
		threshold += 0x19u;
		overflow = x86_overflow_sub32(roll, threshold, 0u);
		negative = (roll - threshold) >> 31;
		return negative ^ overflow;
	}
	switch (skill_minus_one)
	{
	case 0:
		threshold += 0x23u;
		overflow = x86_overflow_sub32(roll, threshold, 0u);
		negative = (roll - threshold) >> 31;
		return negative ^ overflow;
	case 1:
		threshold += 0x2Du;
		overflow = x86_overflow_sub32(roll, threshold, 0u);
		negative = (roll - threshold) >> 31;
		return negative ^ overflow;
	case 2:
		threshold += 0x4Bu;
		overflow = x86_overflow_sub32(roll, threshold, 0u);
		negative = (roll - threshold) >> 31;
		return negative ^ overflow;
	case 3:
		threshold += 0x55u;
		overflow = x86_overflow_sub32(roll, threshold, 0u);
		negative = (roll - threshold) >> 31;
		return negative ^ overflow;
	case 4:
		threshold += 0x64u;
		overflow = x86_overflow_sub32(roll, threshold, 0u);
		negative = (roll - threshold) >> 31;
		return negative ^ overflow;
	}
	unreachable();
}

/* A random wait in ms by the AI's skill, shorter the higher it is: 1500 to 2699 at skill 1, 800 to 1599,
   400 to 799, 200 to 399, 50 to 149 at skill 5, 400 to 799 otherwise; 1 without an AI. */
double AIRandomDelayBySkill(uint32_t ai)
{
	uint32_t delay_ms = 0, entity_ai = 0, random_number = 0, skill_minus_one = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		f0 = 1.0;
		return f0;
	}
	skill_minus_one = EntityAI_skill(entity_ai) - 1u;
	if (skill_minus_one > 4u)
	{
		random_number = vcRandom();
		delay_ms = x86_urem64(0u, random_number, 0x190u) + 0x190u;
		f0 = (double)(int32_t)delay_ms;
		if ((int32_t)delay_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	}
	switch (skill_minus_one)
	{
	case 0:
		random_number = vcRandom();
		delay_ms = x86_urem64(0u, random_number, 0x4B0u) + 0x5DCu;
		f0 = (double)(int32_t)delay_ms;
		if ((int32_t)delay_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 1:
		random_number = vcRandom();
		delay_ms = x86_urem64(0u, random_number, 0x320u) + 0x320u;
		f0 = (double)(int32_t)delay_ms;
		if ((int32_t)delay_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 2:
		random_number = vcRandom();
		delay_ms = x86_urem64(0u, random_number, 0x190u) + 0x190u;
		f0 = (double)(int32_t)delay_ms;
		if ((int32_t)delay_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 3:
		random_number = vcRandom();
		delay_ms = x86_urem64(0u, random_number, 0xC8u) + 0xC8u;
		f0 = (double)(int32_t)delay_ms;
		if ((int32_t)delay_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 4:
		random_number = vcRandom();
		delay_ms = x86_urem64(0u, random_number, 0x64u) + 0x32u;
		f0 = (double)(int32_t)delay_ms;
		if ((int32_t)delay_ms < 0)
			f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	}
	unreachable();
}

/* Scales a steering's input by the AI's skill: 0.8 at skill 1, 0.85, 0.9, 0.95, and unchanged at 5 or
   any other; 0 without an AI. */
double AIScaleBySkill(uint32_t ai, uint32_t amount)
{
	uint32_t entity_ai = 0, skill_minus_one = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	skill_minus_one = EntityAI_skill(entity_ai) - 1u;
	if (skill_minus_one > 4u)
	{
		f0 = x87_float(amount);
		return f0;
	}
	switch (skill_minus_one)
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
	uint32_t entity_ai = 0, pause_ms = 0, random_number = 0, skill_minus_one = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	skill_minus_one = EntityAI_skill(entity_ai) - 1u;
	if (skill_minus_one > 4u)
	{
		f0 = 0.0f;
		return f0;
	}
	switch (skill_minus_one)
	{
	case 0:
		random_number = vcRandom();
		pause_ms = x86_urem64(0u, random_number, 0x5DCu) + 0xDACu;
		f0 = (double)(int32_t)pause_ms;
		if ((int32_t)pause_ms >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 1:
		random_number = vcRandom();
		pause_ms = x86_urem64(0u, random_number, 0x320u) + 0xBB8u;
		f0 = (double)(int32_t)pause_ms;
		if ((int32_t)pause_ms >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 2:
		random_number = vcRandom();
		pause_ms = x86_urem64(0u, random_number, 0x320u) + 0x960u;
		f0 = (double)(int32_t)pause_ms;
		if ((int32_t)pause_ms >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 3:
		random_number = vcRandom();
		pause_ms = x86_urem64(0u, random_number, 0x320u) + 0x708u;
		f0 = (double)(int32_t)pause_ms;
		if ((int32_t)pause_ms >= 0)
			return f0;
		f0 = x87_round(f0 + 4.2949673e+09f);
		return f0;
	case 4:
		random_number = vcRandom();
		pause_ms = x86_urem64(0u, random_number, 0x190u) + 0x4B0u;
		f0 = (double)(int32_t)pause_ms;
		if ((int32_t)pause_ms >= 0)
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
	uint32_t entity_ai = 0, skill_minus_one = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	skill_minus_one = EntityAI_skill(entity_ai) - 1u;
	if (skill_minus_one > 4u)
		return 2u;
	switch (skill_minus_one)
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
	uint32_t difficulty = 0, entity_ai = 0, skill_minus_one = 0;
	uint32_t t1 = 0;
	float aim_scatter = 0;
	double aim_scatter_2 = 0;

	entity_ai = ai;
	skill_minus_one = EntityAI_skill(entity_ai) - 1u;
	if (skill_minus_one > 4u)
	{
		aim_scatter = AimScatterBySkill_unskilled(AISkillAimScatter_VA);
		EntityAI_aim_scatter(entity_ai) = aim_scatter;
	}
	else
	{
		switch (skill_minus_one)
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
			difficulty = t1;
			if (t1 == 0u)
				aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
			else
			{
				if (difficulty != 2u)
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
			difficulty = t1;
			if (t1 == 0u)
				aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
			else
			{
				if (difficulty != 2u)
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
	difficulty = t1;
	if (t1 == 0u)
		aim_scatter_2 = x87_round((double)EntityAI_aim_scatter(entity_ai) + 15.0);
	else
	{
		if (difficulty != 2u)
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
	uint16_t compare_status = 0, state_flags = 0;
	uint32_t alert = 0, alive = 0, entity = 0, entity_2 = 0, entity_4 = 0, entity_ai = 0, entity_handle = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, in_view = 0, owner = 0, range = 0, skill = 0, state_flags_ptr = 0, target = 0;
	uint32_t state_flags_ptr_2 = 0;
	double distance = 0, t1 = 0;

	entity_ai = ai;
	alert = 0u;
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
		state_flags = (uint16_t)MEM32(state_flags_ptr);
		if ((state_flags & 1u) != 0u)
			return 0u;
		if (((state_flags >> 8) & 0x40u) != 0u)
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
					compare_status = (uint16_t)x87_status(distance, t1, 0u);
				}
				else
				{
					range = WeaponSpec_range(gun_spec);
					if (range == 0u || !(FLOAT_AT(range) > 0.0f))
					{
						t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
						compare_status = (uint16_t)x87_status(distance, t1, 0u);
					}
					else
						compare_status = (uint16_t)x87_status(distance, FLOAT_AT(range), 0u);
				}
				if (x86_parity_even((compare_status >> 8) & 0x41u) == 0u)
					alert = 1u;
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
						alert = 1u;
				}
				FlagsSetMask(state_flags_ptr_2, 0x2000u, alert);
				return alert;
			}
			target = EntityAI_target(entity_ai);
			if (target == 0u)
			{
				entity_handle = ObjectGetTargetHandle(entity_2);
				if (entity_handle != 0u)
					alert = 1u;
				FlagsSetMask(state_flags_ptr_2, 0x2000u, alert);
				return alert;
			}
			in_view = EntityViewConeContains(entity_2, target);
			if (in_view != 0u)
			{
				entity_handle = ObjectGetTargetHandle(entity_2);
				if (entity_handle != 0u)
					alert = 1u;
				FlagsSetMask(state_flags_ptr_2, 0x2000u, alert);
				return alert;
			}
			alert = 1u;
			entity_handle = ObjectGetTargetHandle(entity_2);
			if (entity_handle != 0u)
				alert = 1u;
			FlagsSetMask(state_flags_ptr_2, 0x2000u, alert);
			return alert;
		}
		FlagsSetMask(state_flags_ptr_2, 0x2000u, alert);
		return alert;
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
	uint32_t alive = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, has_target = 0, hostile = 0, ignored = 0, ignored_2 = 0, in_view = 0, random_number = 0, source_handle_2 = 0, source_object = 0, state = 0;
	uint32_t next_state = 0;

	entity_ai = ai;
	has_target = 0u;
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
		has_target = 1u;
	if (source_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(source_handle_2, &source_object, &ignored, &ignored_2);
	else
		source_object = GameObjectLastObject;
	if (source_object == 0u)
		return;
	hostile = SidesAreHostile(Entity_side(entity_2), MEM32(source_object + 0x184u));
	if (hostile == 0u)
		return;
	if (has_target != 0u)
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
	state = AIGetState(entity_ai);
	if (state == 2u)
	{
		next_state = 3u;
		AIRequestState(state, entity_ai, next_state);
		EntityAI_state_flags(entity_ai) |= 0x4000u;
		return;
	}
	state = AIGetStateCategory(entity_ai);
	if (state != 2u)
	{
		next_state = 2u;
		AIRequestState(state, entity_ai, next_state);
	}
	EntityAI_state_flags(entity_ai) |= 0x4000u;
}

/* Fills AIFireStepRows, the fire steps of the AIs of kind 2: a row that pulls the gun's trigger and one
   that pulls the missiles'. */
void AIFireStepsInit(void)
{
	uint32_t row = 0;

	row = AIFireStepRows_VA;
	do
	{
		AIFireStepsRowClear(row);
		row += 0x2Cu;
	} while ((int32_t)row < 0x2734B8);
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
	uint32_t cost = 0, entity = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, result = 0;
	double gun_ammo = 0, t1 = 0;

	result = ai;
	if (result == 0u)
		return result;
	result = EntityAI_owner(result);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return result;
	gun_spec = Entity_gun_spec(entity);
	if (gun_spec != 0u)
	{
		cost = WeaponSpec_cost(gun_spec);
		if (cost != 0u && FLOAT_AT(cost) > 0.0f)
		{
			gun_ammo = (double)Entity_gun_ammo(entity);
			t1 = FLOAT_AT(cost);
			result = (gun_spec & ~0xFFFFu) | (uint16_t)x87_status(gun_ammo, t1, 0u);
			if (!(gun_ammo < t1))
			{
				result = Entity_flags(entity) | 4u;
				Entity_flags(entity) = result;
				if ((result & 0x80000u) != 0u)
				{
					result |= 0x10u;
					Entity_flags(entity) = result;
				}
			}
			return result;
		}
	}
	result = Entity_flags(entity) | 4u;
	Entity_flags(entity) = result;
	if ((result & 0x80000u) != 0u)
	{
		result |= 0x10u;
		Entity_flags(entity) = result;
	}
	return result;
}

/* Pulls an AI entity's second trigger (flag 8) when its missiles cover a shot of launcher_spec. */
uint32_t AIPullMissileTrigger(uint32_t ai)
{
	uint32_t cost = 0, entity = 0, ignored = 0, ignored_2 = 0, result = 0;
	double f0 = 0, missiles = 0, t1 = 0, t2 = 0;

	result = ai;
	if (result == 0u)
		return result;
	result = EntityAI_owner(result);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return result;
	result = Entity_launcher_spec(entity);
	if (result != 0u)
	{
		cost = WeaponSpec_cost(result);
		if (cost != 0u)
		{
			f0 = FLOAT_AT(cost);
			t1 = 0.0f;
			result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
			if (f0 > t1)
			{
				missiles = (double)Entity_missiles(entity);
				t2 = FLOAT_AT(cost);
				result = (result & ~0xFFFFu) | (uint16_t)x87_status(missiles, t2, 0u);
				if (!(missiles < t2))
					Entity_flags(entity) |= 8u;
				return result;
			}
		}
	}
	Entity_flags(entity) |= 8u;
	return result;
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
	uint32_t alive = 0, choice = 0, enough_missiles = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, fires = 0, fires_2 = 0, frame = 0, gun_spec = 0, has_launcher = 0, has_position = 0, ignored = 0, ignored_2 = 0, launcher_spec = 0, owner = 0, skill_tier_minus_one = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, choice_2 = 0, stack_20 = 0;
	double distance = 0, f0 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_ai = ai;
	enough_missiles = 0u;
	stack_20 = 0u;
	stack = 0u;
	choice_2 = 0xFFFFFFFFu;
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
	if (entity_2 == enough_missiles)
	{
		g_esp = g_esp + 0xCu;
		return 0xFFFFFFFFu;
	}
	if (Entity_gun_spec(entity_2) != enough_missiles)
		stack_14 = 1u;
	if (Entity_launcher_spec(entity_2) != enough_missiles)
		stack_18 = 1u;
	if (stack_14 != enough_missiles || stack_18 != enough_missiles)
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
		has_launcher = stack_18;
		if (has_launcher == 0u)
			stack_20 = has_launcher;
		fires = AIRollMissileChance(entity_ai);
		fires_2 = fires;
		skill_tier_minus_one = EntityAI_skill_tier(entity_ai) - 1u;
		if (skill_tier_minus_one > 3u)
			f0 = x87_round(FLOAT_AT(EntitySpec_missiles(Entity_spec(entity_2))) * 0.7f);
		else
		{
			switch (skill_tier_minus_one)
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
					enough_missiles = 1u;
				if (has_launcher != 0u && stack_20 != 0u && enough_missiles != 0u && fires_2 != 0u)
				{
					choice_2 = 1u;
					choice = choice_2;
					g_esp = g_esp + 0xCu;
					return choice;
				}
				if (stack_14 != 0u && stack != 0u)
				{
					g_esp = g_esp + 0xCu;
					return 0u;
				}
				if (has_launcher == 0u || stack_20 == 0u)
				{
					choice = choice_2;
					g_esp = g_esp + 0xCu;
					return choice;
				}
				choice_2 = 1u;
				choice = choice_2;
				g_esp = g_esp + 0xCu;
				return choice;
			}
		}
		if (f0 < (double)Entity_missiles(entity_2))
			enough_missiles = 1u;
		if (has_launcher != 0u && stack_20 != 0u && enough_missiles != 0u && fires_2 != 0u)
		{
			choice_2 = 1u;
			choice = choice_2;
			g_esp = g_esp + 0xCu;
			return choice;
		}
		if (stack_14 != 0u && stack != 0u)
		{
			g_esp = g_esp + 0xCu;
			return 0u;
		}
		if (has_launcher == 0u || stack_20 == 0u)
		{
			choice = choice_2;
			g_esp = g_esp + 0xCu;
			return choice;
		}
		choice_2 = 1u;
		choice = choice_2;
		g_esp = g_esp + 0xCu;
		return choice;
	}
	g_esp = g_esp + 0xCu;
	return 0xFFFFFFFFu;
}

/* The AI's on_event, by the event's kind: 2 and 3 a point to go to, 4 an object that made itself noticed
   (EntityEngageTarget), 5 EntityStateEnterOnEvent, 6 a rule's turn and 7 an activity to start, both only
   while still in the state they were queued in, 8 the check of its target. */
uint32_t AIOnEvent(uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t data = 0, entity_2 = 0, entity_ai = 0, kind_minus_two = 0, state = 0, timed_event = 0;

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
	kind_minus_two = EventData_kind(data) - 2u;
	if (kind_minus_two > 6u)
		return 1u;
	switch (kind_minus_two)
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
uint32_t AIChangeState(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, next_state = 0, owner = 0, state = 0, state_flags = 0;
	uint32_t entity_3 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = entity;
		if (result == 0u)
			return result;
		result = EntityAI_owner(entity_ai);
		EntityAI_state_flags(entity_ai) &= ~0x200000u;
		if (result != GameObjectLastHandle)
		{
			GameObjectFromHandle(result, &result, &ignored, &ignored_2);
			entity_2 = result;
		}
		else
			entity_2 = GameObjectLastObject;
		if ((uint32_t)EntityAI_behaviour_instance(entity_ai) != 0xFFFFFFFFu)
		{
			result = AIGetBehaviourInstance(entity_ai);
			next_state = AIBehaviour_next_state(result);
			if (next_state == 0u)
				return result;
			state = AIBehaviour_state(result);
			if (state == next_state && AIBehaviour_current(result) != 0u)
			{
				AIBehaviour_next_state(result) = 0;
				return result;
			}
			result = AIBehaviour_states(result)[(int32_t)next_state];
			if (result == 0u || (int32_t)MEM32(result + 0x80u) <= 0)
				return result;
			if (next_state > 9u)
			{
				state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
				EntityAI_timer(entity_ai) = 0u;
				EntityAI_state_flags(entity_ai) = state_flags;
				result = AIEnterNextState(result, entity_ai, entity_2);
			}
			else
			{
				switch (next_state)
				{
				case 1:
					result = EntityAI_path(entity_ai);
					EntityAI_target(entity_ai) = 0u;
					if (result != 0u || (MEM8(EntityAI_flags_VA(entity_ai)) & 8u) != 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						result = AIEnterNextState(result, entity_ai, entity_2);
						return result;
					}
					result = EntityAI_left_path(entity_ai);
					if (result == 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						result = AIEnterNextState(result, entity_ai, entity_2);
						return result;
					}
					result = AIAssignPath(entity_ai, result, 1u, 0u);
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					result = AIEnterNextState(result, entity_ai, entity_2);
					return result;
				case 2:
					if (state == 1u)
					{
						owner = EntityAI_owner(entity_ai);
						GameObjectSendMessage(0x3F0u, owner, owner, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2);
					}
					entity_3 = entity_2;
					result = ObjectGetTargetHandle(entity_3);
					if (result == 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						result = AIEnterNextState(result, entity_ai, entity_2);
						return result;
					}
					Entity_flags(entity_2) |= 0x200u;
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					result = AIEnterNextState(result, entity_ai, entity_2);
					return result;
				case 3:
					result = EntityAI_path(entity_ai);
					if (result == 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						result = AIEnterNextState(result, entity_ai, entity_2);
						return result;
					}
					result = NodeGetOwnPart(result);
					if (result == 0u || (MEM8(result + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
					{
						state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
						EntityAI_timer(entity_ai) = 0u;
						EntityAI_state_flags(entity_ai) = state_flags;
						result = AIEnterNextState(result, entity_ai, entity_2);
						return result;
					}
					EntityAI_left_path(entity_ai) = EntityAI_path(entity_ai);
					AILeavePath(entity_ai);
					entity_handle = ObjectGetTargetHandle(entity_2);
					result = EntityFaceTarget(EntityAI_owner(entity_ai), entity_2, entity_handle);
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					result = AIEnterNextState(result, entity_ai, entity_2);
					return result;
				case 9:
					entity_3 = entity_2;
					result = ObjectGetTargetHandle(entity_3);
					if (result != 0u)
						Entity_flags(entity_2) |= 0x200u;
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					result = AIEnterNextState(result, entity_ai, entity_2);
					return result;
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
					state_flags = EntityAI_state_flags(entity_ai) & ~0x2000u;
					EntityAI_timer(entity_ai) = 0u;
					EntityAI_state_flags(entity_ai) = state_flags;
					result = AIEnterNextState(result, entity_ai, entity_2);
					return result;
				case 0:
					break;
				}
			}
		}
	}
	return result;
}

/* Fills AIDataFireStepRows, the fire steps of every other AI: a row that pulls the gun's trigger and one
   that pulls the missiles'. */
void AIDataInitFireSteps(void)
{
	uint32_t row = 0;

	row = AIDataFireStepRows_VA;
	do
	{
		AIFireStepsRowClear(row);
		row += 0x2Cu;
	} while ((int32_t)row < 0x2732F8);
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
	uint32_t alive = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &alive, &ignored, &ignored_2);
	carry = alive != 0u;
	alive = 0u - alive;
	alive = 0u - (alive - alive - carry);
	return alive;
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
	uint32_t alive = 0, entity_ai = 0, ignored = 0, ignored_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return entity_ai;
	ObjectHandleIsAlive(EntityAI_target(entity_ai), &alive, &ignored, &ignored_2);
	carry = alive != 0u;
	alive = 0u - alive;
	alive = 0u - (alive - alive - carry);
	return alive;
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
uint32_t AIConditionCopyTail(uint32_t result, uint32_t source, uint32_t destination)
{
	if (source != 0u)
	{
		result = destination;
		if (result != 0u)
		{
			AICondition_parameter(result) = AICondition_parameter(source);
			AICondition_function(result) = AICondition_function(source);
			AICondition_expected(result) = AICondition_expected(source);
			AICondition_number_in_file(result) = AICondition_number_in_file(source);
			AICondition_number(result) = AICondition_number(source);
		}
	}
	return result;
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
	uint32_t entity_2 = 0, entity_position = 0, frame = 0, handles = 0, has_position = 0, i = 0, target_count = 0, target_count_2 = 0, target_handles = 0, target_position = 0;
	uint32_t entity_position_2 = 0, stack_1C = 0, distance_2 = 0, entity_3 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_3 = entity;
	distance_2 = distance;
	entity_2 = entity;
	i = 0u;
	stack_1C = 0u;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	if ((uint32_t)Entity_side(entity_2) != 0xFFFFFFFFu)
	{
		target_handles = TargetListPositiveTeamGetEntries();
		handles = target_handles;
		target_count = TargetListPositiveTeamGetCount();
	}
	else
	{
		target_handles = TargetListNegativeTeamGetEntries();
		handles = target_handles;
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
		has_position = ObjectHandleGetPosition(MEM32(handles + i * 4u), frame);
		if (has_position != 0u)
		{
			entity_position_2 = entity_2 + 8u;
			target_position = frame;
			entity_position = entity_position_2;
			f0 = x87_round(FLOAT_AT(target_position) - FLOAT_AT(entity_position));
			f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(entity_position + 4u));
			f2 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(entity_position + 8u));
			if ((double)(int32_t)distance_2 >= (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))))
				stack_1C = stack_1C + 1u;
		}
		i++;
		if ((int32_t)target_count_2 <= (int32_t)i)
			break;
		entity_2 = entity_3;
	}
	g_esp = g_esp + 0xCu;
	return stack_1C;
}

/* Condition 0x23, in no rule of aidata.spt: whether TeamCountWithinRadius finds nobody within
   attention_radius of the entity. */
uint32_t AIConditionNoTeammateNearby(uint32_t ai, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t entity_2 = 0, entity_ai = 0, result = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
			return 0u;
		result = TeamCountWithinRadius(entity_2, EntityAI_attention_radius(entity_ai));
		carry = result != 0u;
		result = 0u - result;
		result = result - result - carry + 1u;
		return result;
	}
	return 0u;
}

/* The AI script's condition 0x24, which no rule of aidata.spt uses: with a live target, whether the
   target's team has more within attention_radius of the target than the entity's team has within it of
   the entity (TeamCountWithinRadius twice). */
uint32_t AIConditionOutnumbered(uint32_t ai, uint32_t entity)
{
	uint32_t zero = 0, negative = 0, overflow = 0;
	uint32_t alive = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, target = 0, target_object = 0, team_count = 0, team_count_2 = 0;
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
		GameObjectFromHandle(target, &target_object, &ignored, &ignored_2);
	else
		target_object = GameObjectLastObject;
	team_count = TeamCountWithinRadius(target_object, EntityAI_attention_radius(entity_ai));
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
	uint32_t alive = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, lock_position = 0, lock_target_index = 0, lock_target_ptr = 0, node_position = 0, own_part = 0, position = 0, target_position = 0;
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
			lock_target_ptr = entity_2 + 0x1A8u;
			do
			{
				ObjectHandleIsAlive(MEM32(lock_target_ptr), &alive, &ignored, &ignored_2);
				if (alive != 0u)
				{
					ObjectHandleGetPosition(MEM32(lock_target_ptr), frame);
					position = entity_2 + 8u;
					lock_position = frame;
					f0 = x87_round(FLOAT_AT(position) - FLOAT_AT(lock_position));
					f1 = x87_round(FLOAT_AT(position + 4u) - FLOAT_AT(lock_position + 4u));
					f2 = x87_round(FLOAT_AT(position + 8u) - FLOAT_AT(lock_position + 8u));
					stack_1C = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
					if (stack_1C < x87_float(stack))
					{
						lock_target_index_2 = i;
						stack = float_to_bits(stack_1C);
					}
				}
				i++;
				lock_target_ptr += 4u;
			} while ((int32_t)i < (int32_t)Entity_lock_count(entity_2));
			lock_target_index = lock_target_index_2;
			if (lock_target_index != 0xFFFFFFFFu)
			{
				ObjectHandleGetPosition(Entity_lock_targets(entity_2)[(int32_t)lock_target_index], frame);
				entity_ai_2 = ai_2;
				own_part = NodeGetOwnPart(EntityAI_path(entity_ai_2));
				node_position = ((uint32_t)EntityAI_path_node(entity_ai_2) << 5) + MEM32(own_part + 8u);
				target_position = frame;
				f0 = x87_round(FLOAT_AT(node_position) - FLOAT_AT(target_position));
				f1 = x87_round(FLOAT_AT(node_position + 4u) - FLOAT_AT(target_position + 4u));
				f2 = x87_round(FLOAT_AT(node_position + 8u) - FLOAT_AT(target_position + 8u));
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
uint32_t AIConditionAssignedTargetInBattleRange(uint32_t ai, uint32_t entity)
{
	uint16_t compare_status = 0;
	uint32_t alive = 0, entity_2 = 0, entity_ai = 0, frame = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, range = 0;
	double distance = 0, f1 = 0, t1 = 0, t2 = 0;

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
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0xCu;
		return 0u;
	}
	ObjectHandleGetPosition(EntityAI_assigned_target(entity_ai), frame);
	distance = VectorDistance(entity_2 + 8u, frame);
	gun_spec = Entity_gun_spec(entity_2);
	if (gun_spec == 0u)
	{
		t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		compare_status = (uint16_t)x87_status(distance, t1, 0u);
	}
	else
	{
		range = WeaponSpec_range(gun_spec);
		if (FLOAT_AT(range) == 0.0f)
		{
			t1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
			compare_status = (uint16_t)x87_status(distance, t1, 0u);
			if (x86_parity_even((compare_status >> 8) & 0x41u))
			{
				g_esp = g_esp + 0xCu;
				return 0u;
			}
			g_esp = g_esp + 0xCu;
			return 1u;
		}
		f1 = (double)(int32_t)EntityAI_battle_range(entity_ai);
		if (!(f1 < FLOAT_AT(range)))
			f1 = FLOAT_AT(range);
		t2 = f1;
		compare_status = (uint16_t)x87_status(distance, t2, 0u);
	}
	if (x86_parity_even((compare_status >> 8) & 0x41u))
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
	uint32_t destination = 0, entity_2 = 0, entity_ai = 0, entity_position = 0;
	double f0 = 0, f1 = 0, f2 = 0, t1 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = entity;
	MEM32(g_esp + 0xCu) = radius;
	entity_ai = MEM32(g_esp + 4u);
	g_esp = g_esp - 8u;
	if (entity_ai == 0u)
	{
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return 0u;
	}
	entity_2 = MEM32(g_esp + 0x10u);
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 8u;
		g_esp = g_esp + 0x10u;
		return 0u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	MEM32(g_esp + 0x10u) = entity_2 + 8u;
	MEM32(g_esp + 4u) = entity_ai + 0x58u;
	destination = MEM32(g_esp + 4u);
	entity_position = MEM32(g_esp + 0x10u);
	f0 = x87_round(FLOAT_AT(destination) - FLOAT_AT(entity_position));
	f1 = x87_round(FLOAT_AT(destination + 4u) - FLOAT_AT(entity_position + 4u));
	f2 = x87_round(FLOAT_AT(destination + 8u) - FLOAT_AT(entity_position + 8u));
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
	float entity_position[3];
} AIConditionTargetInAttentionRadius_Locals;

/* Condition 0x11 (GoAlerted, GoAttacking_TargetInAttentionRadius; GoPursue false): whether the target is
   within attention_radius, four of the entity's radii allowed for. */
uint32_t AIConditionTargetInAttentionRadius(uint32_t ai, uint32_t entity)
{
	AIConditionTargetInAttentionRadius_Locals *local = NULL;
	uint32_t entity_2 = 0, entity_3 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, entity_position = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0, spec = 0, target_position = 0;
	float stack_1FFFFC = 0;
	uint32_t t1 = 0;
	float position_x = 0, position_y = 0;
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
		position_x = Entity_position(entity_3)[0];
		owner = EntityAI_owner(entity_ai);
		local->entity_position[0] = position_x;
		if (owner != GameObjectLastHandle)
			GameObjectFromHandle(owner, &entity_3, &ignored, &ignored_2);
		else
			entity_3 = GameObjectLastObject;
		position_y = Entity_position(entity_3)[1];
		owner = EntityAI_owner(entity_ai);
		t1 = GameObjectLastHandle;
		local->entity_position[1] = position_y;
		if (owner != t1)
			GameObjectFromHandle(owner, &entity_3, &ignored, &ignored_2);
		else
			entity_3 = GameObjectLastObject;
		local->entity_position[2] = Entity_position(entity_3)[2];
		ObjectHandleGetPosition(entity_handle_2, frame + 0xCu);
		entity_position = frame;
		target_position = frame + 0xCu;
		f0 = x87_round(FLOAT_AT(entity_position) - FLOAT_AT(target_position));
		f1 = x87_round(FLOAT_AT(entity_position + 4u) - FLOAT_AT(target_position + 4u));
		f2 = x87_round(FLOAT_AT(entity_position + 8u) - FLOAT_AT(target_position + 8u));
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
	uint32_t turn_to_target_steering_start_entity_handle;
	uint32_t turn_to_target_steering_start_redirect;
	uint32_t turn_flags;
	uint32_t at_C;
	uint32_t turn_to_target_steering_start_target;
	uint32_t turn_to_target_steering_start_point[3];
	uint32_t turn_to_target_steering_start_direction[3];
	uint32_t follow_path_steering_start_entity_handle;
	uint32_t follow_path_steering_start_redirect;
	uint32_t at_34;
	uint32_t follow_path_steering_start_avoidance_weight;
	uint8_t gap_3C[8];
	uint32_t move_flags;
	uint32_t follow_path_steering_start_path;
	uint32_t follow_path_steering_start_segment;
	uint32_t follow_path_steering_start_steps;
	uint32_t follow_path_steering_start_direction;
	float follow_path_steering_start_speed;
	uint32_t at_5C;
	uint8_t gap_60[4];
	uint32_t follow_path_steering_start_linked_object;
} AIStartFollowPath_Locals;

/* Starts an AI on a path (AIActionFollowPath): activity 6, a follow-path steering and a turn-to-target
   one on its entity. */
uint32_t AIStartFollowPath(uint32_t ai_data, uint32_t owner_entity)
{
	AIStartFollowPath_Locals *local = NULL;
	uint32_t edi = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, frame = 0, move_flags = 0, move_steering = 0, result = 0, state_flags = 0, state_flags_2 = 0, turn_flags = 0, turn_flags_2 = 0, turn_steering = 0, turn_steering_2 = 0;
	uint32_t stack_6C = 0, owner_entity_2 = 0, result_2 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x68u;
	frame = g_esp;
	local = (AIStartFollowPath_Locals *)XBOX_PTR(frame);
	owner_entity_2 = owner_entity;
	entity_ai = ai_data;
	result = EntityAI_path(entity_ai);
	turn_flags = 1u;
	stack_6C = 1u;
	if (result != 0u)
	{
		result = NodeGetOwnPart(result);
		result_2 = result;
		result = (result & ~0xFFu) | MEM8(EntityAI_flags_VA(entity_ai));
		if ((result & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
		{
			result = AIStartActivity(entity_ai, 6u);
			if (result == 0u)
			{
				g_esp = g_esp + 0x68u;
				return result;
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
			local->follow_path_steering_start_entity_handle = EntityAI_owner(entity_ai);
			move_flags = EntityAI_move_flags(entity_ai);
			local->follow_path_steering_start_redirect = 0u;
			local->move_flags = move_flags;
			local->follow_path_steering_start_linked_object = 0u;
			local->follow_path_steering_start_path = result_2;
			local->follow_path_steering_start_segment = 0xFFFFFFFFu;
			local->follow_path_steering_start_steps = 0xFFFFFFFFu;
			local->follow_path_steering_start_direction = stack_6C;
			local->at_5C = 0x3F800000u;
			local->at_34 = 0x3F800000u;
			if ((state_flags_2 & 0x800000u) == 0u)
			{
				f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
				local->follow_path_steering_start_avoidance_weight = 0x41200000u;
				f0 = x87_round(f0 * 4.0);
			}
			else
			{
				f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
				local->follow_path_steering_start_avoidance_weight = 0u;
				f0 = x87_round(f0 * 2.5);
			}
			move_steering = Entity_move_steering(entity_2);
			local->follow_path_steering_start_speed = (float)f0;
			move_steering = FollowPathSteeringReplace(move_steering, frame + 0x2Cu);
			Entity_move_steering(entity_2) = move_steering;
			x86_rep_stos32(frame, 0u, 0xBu);
			turn_flags_2 = EntityAI_turn_flags(entity_ai);
			edi = 0u;
			local->turn_to_target_steering_start_entity_handle = EntityAI_owner(entity_ai);
			local->turn_to_target_steering_start_redirect = 0u;
			local->turn_flags = turn_flags_2;
			entity_handle = ObjectGetTargetHandle(entity_2);
			local->turn_to_target_steering_start_target = entity_handle;
			if ((EntityAI_state_flags(entity_ai) & 0x20000u) != 0u)
				local->turn_to_target_steering_start_target = edi;
			turn_steering_2 = Entity_turn_steering(entity_2);
			local->turn_to_target_steering_start_point[0] = 0u;
			local->turn_to_target_steering_start_point[1] = 0u;
			local->turn_to_target_steering_start_point[2] = 0u;
			local->turn_to_target_steering_start_direction[0] = 0u;
			local->turn_to_target_steering_start_direction[1] = 0u;
			local->turn_to_target_steering_start_direction[2] = 0u;
			local->at_C = edi;
			turn_steering = TurnToTargetSteeringReplace(turn_steering_2, frame);
			Entity_turn_steering(entity_2) = turn_steering;
			state_flags_2 = EntityAI_state_flags(entity_ai) & ~0x12u;
			EntityAI_state_flags(entity_ai) = state_flags_2;
			result = state_flags_2;
			if (Entity_move_steering(entity_2) != edi)
			{
				result |= 4u;
				EntityAI_state_flags(entity_ai) = result;
			}
		}
	}
	g_esp = g_esp + 0x68u;
	return result;
}

typedef volatile struct
{
	uint32_t position_x;
	uint32_t position_y;
	uint32_t position_z;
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
	uint32_t esi = 0, frame = 0, ignored = 0, last_point = 0, movement_pattern_figure1_node = 0, movement_pattern_figure3_node = 0, movement_pattern_figure4_node = 0, node_handle = 0;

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
		GameObjectCreate(0xBu, 0xEu, frame + 0xCu, 0x80u, &movement_pattern_figure1_node, &ignored, &last_point);
		MovementPatternFigure1Node = movement_pattern_figure1_node;
		if (movement_pattern_figure1_node != esi)
		{
			last_point = frame;
			local->position_x = 0x44AF0000u;
			local->position_y = 0xC0800000u;
			local->position_z = 0xC44D0000u;
			last_point = PathNodeAddPoint(last_point, movement_pattern_figure1_node, last_point);
			node_handle = MovementPatternFigure1Node;
			local->position_x = 0x42A00000u;
			local->position_y = 0x40000000u;
			local->position_z = 0x42F00000u;
			PathNodeAddPoint(last_point, node_handle, frame);
			last_point = frame;
			node_handle = MovementPatternFigure1Node;
			local->position_x = 0xC4BB8000u;
			local->position_y = 0x40800000u;
			local->position_z = 0x43E10000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
			last_point = MovementPatternFigure1Node;
			local->position_x = 0xC1A00000u;
			local->position_y = 0xC0800000u;
			local->position_z = 0xC2C80000u;
			last_point = PathNodeAddPoint(last_point, last_point, frame);
			node_handle = MovementPatternFigure1Node;
			local->position_x = 0x44A28000u;
			local->position_y = 0xC0000000u;
			local->position_z = 0x44228000u;
			PathNodeAddPoint(last_point, node_handle, frame);
			last_point = frame;
			node_handle = MovementPatternFigure1Node;
			local->position_x = 0xC3C80000u;
			local->position_y = 0x40800000u;
			local->position_z = 0xC4960000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
			last_point = MovementPatternFigure1Node;
			local->position_x = 0x43480000u;
			local->position_y = esi;
			local->position_z = 0x44A28000u;
			last_point = PathNodeAddPoint(last_point, last_point, frame);
			node_handle = MovementPatternFigure1Node;
			local->position_x = 0xC2C80000u;
			local->position_y = 0xC0000000u;
			local->position_z = esi;
			PathNodeAddPoint(last_point, node_handle, frame);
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
		GameObjectCreate(0xBu, 0xEu, frame + 0xCu, 0x80u, &movement_pattern_figure3_node, &ignored, &last_point);
		MovementPatternFigure3Node = movement_pattern_figure3_node;
		if (movement_pattern_figure3_node != esi)
		{
			local->position_x = 0xC4160000u;
			local->position_y = 0xC0800000u;
			local->position_z = 0x43C80000u;
			PathNodeAddPoint(last_point, movement_pattern_figure3_node, frame);
			last_point = frame;
			node_handle = MovementPatternFigure3Node;
			local->position_x = 0xC2C80000u;
			local->position_y = 0x40000000u;
			local->position_z = 0xC2C80000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
			last_point = MovementPatternFigure3Node;
			local->position_x = 0x44480000u;
			local->position_y = 0x40800000u;
			local->position_z = 0x43F00000u;
			last_point = PathNodeAddPoint(last_point, last_point, frame);
			node_handle = MovementPatternFigure3Node;
			local->position_x = 0xC3070000u;
			local->position_y = 0xC0800000u;
			local->position_z = 0x42A40000u;
			PathNodeAddPoint(last_point, node_handle, frame);
			last_point = frame;
			node_handle = MovementPatternFigure3Node;
			local->position_x = 0xC40B4000u;
			local->position_y = 0xC0000000u;
			local->position_z = 0xC43B8000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
			last_point = MovementPatternFigure3Node;
			local->position_x = 0xC3260000u;
			local->position_y = 0x40800000u;
			local->position_z = 0xC2B80000u;
			last_point = PathNodeAddPoint(last_point, last_point, frame);
			node_handle = MovementPatternFigure3Node;
			local->position_x = 0x44140000u;
			local->position_y = 0u;
			local->position_z = 0xC4228000u;
			PathNodeAddPoint(last_point, node_handle, frame);
			last_point = frame;
			node_handle = MovementPatternFigure3Node;
			local->position_x = 0x42540000u;
			local->position_y = 0xC0000000u;
			local->position_z = 0x43200000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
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
		GameObjectCreate(0xBu, 0xEu, frame + 0xCu, 0x80u, &movement_pattern_figure4_node, &ignored, &last_point);
		MovementPatternFigure4Node = movement_pattern_figure4_node;
		if (movement_pattern_figure4_node != esi)
		{
			local->position_x = 0x44794000u;
			local->position_y = 0xC0800000u;
			local->position_z = 0xC3FF0000u;
			PathNodeAddPoint(last_point, movement_pattern_figure4_node, frame);
			last_point = frame;
			node_handle = MovementPatternFigure4Node;
			local->position_x = 0xC3480000u;
			local->position_y = 0x40800000u;
			local->position_z = 0u;
			PathNodeAddPoint(last_point, node_handle, last_point);
			last_point = MovementPatternFigure4Node;
			local->position_x = 0x448D4000u;
			local->position_y = 0x40000000u;
			local->position_z = 0x44354000u;
			last_point = PathNodeAddPoint(last_point, last_point, frame);
			node_handle = MovementPatternFigure4Node;
			local->position_x = 0xC2C80000u;
			local->position_y = 0xC0000000u;
			local->position_z = 0xC3480000u;
			PathNodeAddPoint(last_point, node_handle, frame);
			last_point = frame;
			node_handle = MovementPatternFigure4Node;
			local->position_x = 0xC3F40000u;
			local->position_y = 0xC0800000u;
			local->position_z = 0x44740000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
			last_point = MovementPatternFigure4Node;
			local->position_x = 0x43480000u;
			local->position_y = 0xC0000000u;
			local->position_z = 0xC46E0000u;
			last_point = PathNodeAddPoint(last_point, last_point, frame);
			node_handle = MovementPatternFigure4Node;
			local->position_x = 0x42CE0000u;
			local->position_y = 0u;
			local->position_z = 0x42F00000u;
			PathNodeAddPoint(last_point, node_handle, frame);
			last_point = frame;
			node_handle = MovementPatternFigure4Node;
			local->position_x = 0xC475C000u;
			local->position_y = 0xC0000000u;
			local->position_z = 0x42C80000u;
			PathNodeAddPoint(last_point, node_handle, last_point);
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
	uint32_t entity_ai = 0, figure_kind = 0, figure_kind_minus_one = 0, figure_point = 0, figure_slot = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	entity_ai = ai;
	t1 = EntityAI_figure_point(entity_ai) + 1u;
	EntityAI_figure_point(entity_ai) = t1;
	if ((int32_t)t1 < 0)
		EntityAI_figure_point(entity_ai) = 0;
	t2 = EntityAI_figure_kind(entity_ai);
	figure_kind = t2;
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
	t3 = figure_kind;
	figure_kind_minus_one = t3 - 1u;
	if (t3 == 1u || figure_kind_minus_one == 1u)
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
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, result = 0;

	result = MovementPatternFigure1NodeMade;
	esi = 0u;
	if (result != 0u)
	{
		result = MovementPatternFigure1Node;
		GameObjectDestroy(result, &result, &ignored, &ignored_2);
		MovementPatternFigure1Node = esi;
		MovementPatternFigure1NodeMade = esi;
	}
	if (MovementPatternFigure3NodeMade != esi)
	{
		GameObjectDestroy(MovementPatternFigure3Node, &result, &ignored, &ignored_2);
		MovementPatternFigure3Node = esi;
		MovementPatternFigure3NodeMade = esi;
	}
	if (MovementPatternFigure4NodeMade != esi)
	{
		GameObjectDestroy(MovementPatternFigure4Node, &result, &ignored, &ignored_2);
		MovementPatternFigure4Node = esi;
		MovementPatternFigure4NodeMade = esi;
	}
	return result;
}

/* Moves the AI's hold from one figure slot to another: takes one off the old slot's count, adds one to
   the new one's and keeps it in figure_kind and figure_slot. */
uint32_t EntityAISetSlot(uint32_t ai, uint32_t new_kind, uint32_t new_slot, uint32_t old_kind, uint32_t old_slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t entity_ai = 0, figure_kind = 0, kind = 0, kind_minus_one = 0, old_figure_kind = 0, old_kind_minus_one = 0, old_slot_2 = 0, slot = 0, users = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	t1 = old_kind;
	old_figure_kind = t1;
	if (t1 == 0u)
	{
		old_slot_2 = old_slot;
		if ((int32_t)old_slot_2 >= 0 && (int32_t)old_slot_2 < 6)
		{
			overflow = 0u;
			users = MovementPatternFigureSlotUsers(old_slot_2) - 1u;
			negative = users >> 31;
			MovementPatternFigureSlotUsers(old_slot_2) = users & ((negative ^ overflow) - 1u);
		}
	}
	else
	{
		t2 = old_figure_kind;
		old_kind_minus_one = t2 - 1u;
		if (t2 == 1u)
		{
			old_slot_2 = old_slot;
			if ((int32_t)old_slot_2 >= 0 && (int32_t)old_slot_2 < 6)
			{
				overflow = 0u;
				users = MovementPatternFigure1SlotUsers(old_slot_2) - 1u;
				negative = users >> 31;
				MovementPatternFigure1SlotUsers(old_slot_2) = users & ((negative ^ overflow) - 1u);
			}
		}
		else if (old_kind_minus_one == 1u)
		{
			old_slot_2 = old_slot;
			if ((int32_t)old_slot_2 >= 0 && (int32_t)old_slot_2 < 6)
			{
				overflow = 0u;
				users = MovementPatternFigure2SlotUsers(old_slot_2) - 1u;
				negative = users >> 31;
				MovementPatternFigure2SlotUsers(old_slot_2) = users & ((negative ^ overflow) - 1u);
			}
		}
	}
	kind = new_kind;
	slot = new_slot;
	t3 = kind;
	figure_kind = t3;
	if (t3 == 0u)
	{
		if ((int32_t)slot >= 0 && (int32_t)slot < 6)
			MovementPatternFigureSlotUsers(slot) = MovementPatternFigureSlotUsers(slot) + 1u;
		entity_ai = ai;
		EntityAI_figure_slot(entity_ai) = slot;
		EntityAI_figure_kind(entity_ai) = kind;
		return slot;
	}
	t4 = figure_kind;
	kind_minus_one = t4 - 1u;
	if (t4 == 1u)
	{
		if ((int32_t)slot < 0 || (int32_t)slot >= 6)
		{
			entity_ai = ai;
			EntityAI_figure_slot(entity_ai) = slot;
			EntityAI_figure_kind(entity_ai) = kind;
			return slot;
		}
		MovementPatternFigure1SlotUsers(slot) = MovementPatternFigure1SlotUsers(slot) + 1u;
		entity_ai = ai;
		EntityAI_figure_slot(entity_ai) = slot;
		EntityAI_figure_kind(entity_ai) = kind;
		return slot;
	}
	if (kind_minus_one != 1u || (int32_t)slot < 0 || (int32_t)slot >= 6)
	{
		entity_ai = ai;
		EntityAI_figure_slot(entity_ai) = slot;
		EntityAI_figure_kind(entity_ai) = kind;
		return slot;
	}
	MovementPatternFigure2SlotUsers(slot) = MovementPatternFigure2SlotUsers(slot) + 1u;
	entity_ai = ai;
	EntityAI_figure_slot(entity_ai) = slot;
	EntityAI_figure_kind(entity_ai) = kind;
	return slot;
}

/* The middle of EntityAISetSlot (0xA8570), entered at the point where it takes one off the count of an
   old index of kind 2 (the table at 0x26E280) before it adds one to the new one and stores the index at
   +0x2C4 and the kind at +0x2C8. Nothing calls it: the decompiler split it off, and the word 0xA8587 at
   0x2C1530 is not a table's but data that happens to hold the number. */
uint32_t EntityAISetSlotTail(uint32_t figure_slot, uint32_t ai, uint32_t new_kind, uint32_t new_slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t entity_ai = 0, figure_kind = 0, kind = 0, kind_minus_one = 0, slot = 0, users = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = new_kind;
	MEM32(g_esp + 0xCu) = new_slot;
	if ((int32_t)figure_slot < 6)
	{
		overflow = 0u;
		users = MovementPatternFigure2SlotUsers(figure_slot) - 1u;
		negative = users >> 31;
		MovementPatternFigure2SlotUsers(figure_slot) = users & ((negative ^ overflow) - 1u);
	}
	kind = MEM32(g_esp + 8u);
	slot = MEM32(g_esp + 0xCu);
	t1 = kind;
	figure_kind = t1;
	if (t1 == 0u)
	{
		if ((int32_t)slot >= 0 && (int32_t)slot < 6)
			MovementPatternFigureSlotUsers(slot) = MovementPatternFigureSlotUsers(slot) + 1u;
		entity_ai = MEM32(g_esp + 4u);
		MEM32(entity_ai + 0x2C4u) = slot;
		MEM32(entity_ai + 0x2C8u) = kind;
		g_esp = g_esp + 0x10u;
		return slot;
	}
	t2 = figure_kind;
	kind_minus_one = t2 - 1u;
	if (t2 == 1u)
	{
		if ((int32_t)slot < 0 || (int32_t)slot >= 6)
		{
			entity_ai = MEM32(g_esp + 4u);
			MEM32(entity_ai + 0x2C4u) = slot;
			MEM32(entity_ai + 0x2C8u) = kind;
			g_esp = g_esp + 0x10u;
			return slot;
		}
		MovementPatternFigure1SlotUsers(slot) = MovementPatternFigure1SlotUsers(slot) + 1u;
		entity_ai = MEM32(g_esp + 4u);
		MEM32(entity_ai + 0x2C4u) = slot;
		MEM32(entity_ai + 0x2C8u) = kind;
		g_esp = g_esp + 0x10u;
		return slot;
	}
	if (kind_minus_one != 1u || (int32_t)slot < 0 || (int32_t)slot >= 6)
	{
		entity_ai = MEM32(g_esp + 4u);
		MEM32(entity_ai + 0x2C4u) = slot;
		MEM32(entity_ai + 0x2C8u) = kind;
		g_esp = g_esp + 0x10u;
		return slot;
	}
	MovementPatternFigure2SlotUsers(slot) = MovementPatternFigure2SlotUsers(slot) + 1u;
	entity_ai = MEM32(g_esp + 4u);
	MEM32(entity_ai + 0x2C4u) = slot;
	MEM32(entity_ai + 0x2C8u) = kind;
	g_esp = g_esp + 0x10u;
	return slot;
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
	float vector3_x;
	float vector3_y;
	float vector3_z;
	uint32_t vector3_x_2;
	float vector3_y_2;
	float vector3_z_2;
	uint8_t gap_18[4];
	float at_1C;
} AIFollowAtRandomOffset_Locals;

/* Puts in destination a point 600 to 900 past the target (900 to 1200 for one that flies), on the line
   from the entity through it, and follows the target with it as offset. */
uint32_t AIFollowAtRandomOffset(uint32_t result, uint32_t ai_data, uint32_t followed_handle, uint32_t target_handle)
{
	AIFollowAtRandomOffset_Locals *local = NULL;
	uint32_t destination_point = 0, destination_x = 0, direction = 0, entity = 0, entity_ai = 0, entity_position = 0, frame = 0, ignored = 0, offset = 0, offset_distance = 0, random_number = 0, target_handle_2 = 0, target_position = 0, target_position_2 = 0, walks = 0;
	uint32_t entity_position_2 = 0, followed_handle_3 = 0;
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
			return result;
		}
		entity = followed_handle;
		EntityCopyPosition(entity, frame + 0x18u);
		local->at_1C = EntityAI_destination(entity_ai)[1];
		random_number = vcRandom();
		offset_distance = x86_urem64(0u, random_number, 0x12Cu) + 0x258u;
		walks = ObjectHandleWalks(target_handle_2);
		if (walks == 0u)
			offset_distance += 0x12Cu;
		ObjectHandleGetPosition(target_handle_2, frame + 0xCu);
		entity_position_2 = entity + 8u;
		target_position = frame + 0xCu;
		entity_position = entity_position_2;
		direction = frame;
		f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(entity_position + 4u));
		t1 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(entity_position + 8u));
		MEMF(direction) = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(entity_position));
		MEMF(direction + 4u) = (float)f1;
		MEMF(direction + 8u) = (float)t1;
		VectorNormalize(frame, &ignored, &ignored64);
		f0 = (double)(int32_t)offset_distance;
		local->vector3_x = (float)x87_round((double)local->vector3_x * f0);
		local->vector3_z = (float)x87_round(f0 * (double)local->vector3_z);
		local->vector3_y = (float)x87_round((double)local->vector3_y * 5.0);
		target_position_2 = frame + 0xCu;
		offset = frame;
		destination_point = frame + 0xCu;
		f1 = x87_round(FLOAT_AT(target_position_2 + 4u) + FLOAT_AT(offset + 4u));
		t2 = x87_round(FLOAT_AT(target_position_2 + 8u) + FLOAT_AT(offset + 8u));
		MEMF(destination_point) = (float)x87_round(FLOAT_AT(target_position_2) + FLOAT_AT(offset));
		MEMF(destination_point + 4u) = (float)f1;
		MEMF(destination_point + 8u) = (float)t2;
		destination_x = local->vector3_x_2;
		result = entity_ai + 0x58u;
		EntityAI_destination(entity_ai)[1] = local->vector3_y_2;
		MEM32(result) = destination_x;
		EntityAI_destination(entity_ai)[2] = local->vector3_z_2;
		result = EntityStartFollowAtOffset(result, entity_ai, followed_handle_3, target_handle_2, result);
	}
	g_esp = g_esp + 0x24u;
	return result;
}

typedef volatile struct
{
	uint32_t offset[3];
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
		local->offset[0] = 0u;
		local->offset[1] = 0u;
		local->offset[2] = 0x43160000u;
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
	uint32_t entity = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, result = 0;

	entity_ai = object;
	result = EntityAI_owner(entity_ai);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if ((MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
	{
		entity_handle = ObjectGetTargetHandle(entity);
		entity_handle_3 = entity_handle;
		ObjectHandleIsAlive(entity_handle_3, &result, &ignored, &ignored_2);
		if (result != 0u)
			result = AIFollowAtRandomOffset(result, entity_ai, entity, entity_handle_3);
	}
	return result;
}

typedef volatile struct
{
	uint32_t offset[3];
} AIFollowAssignedTargetAtOffset_Locals;

/* Follows the assigned_target, 150 ahead of it. */
uint32_t AIFollowAssignedTargetAtOffset(uint32_t object)
{
	AIFollowAssignedTargetAtOffset_Locals *local = NULL;
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0, result = 0;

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
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &result, &ignored, &ignored_2);
	if (result != 0u)
	{
		result = EntityAI_assigned_target(entity_ai);
		local->offset[0] = 0u;
		local->offset[1] = 0u;
		local->offset[2] = 0x43160000u;
		if (result != 0u)
			result = EntityStartFollowAtOffset(result, entity_ai, entity_2, result, frame);
	}
	g_esp = g_esp + 0xCu;
	return result;
}

/* Follows the assigned_target at a random offset, unless landed or already moving. */
uint32_t AIFollowAssignedTargetAtRandomOffset(uint32_t object)
{
	uint32_t entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, result = 0;

	entity_ai = object;
	result = EntityAI_owner(entity_ai);
	if (result != GameObjectLastHandle)
	{
		GameObjectFromHandle(result, &result, &ignored, &ignored_2);
		entity = result;
	}
	else
		entity = GameObjectLastObject;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) == 0u)
	{
		ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &result, &ignored, &ignored_2);
		if (result != 0u)
			result = AIFollowAtRandomOffset(result, entity_ai, entity, EntityAI_assigned_target(entity_ai));
	}
	return result;
}

/* Gives the place of a figure's point (0 to 7) turned for a slot (0 to 5): the first figure by the
   slot's heading and a random tilt, the other two by the slot's three angles. Says whether the numbers
   were valid. */
uint32_t MovementPatternFigureGetWorldPoint(uint32_t figure, uint32_t slot, uint32_t point_index, uint32_t world_point)
{
	uint32_t angle_index = 0, figure_kind = 0, figure_kind_minus_one = 0, frame = 0, ignored = 0, ignored_2 = 0, node_handle = 0, node_object = 0, object = 0, own_part = 0, own_part_2 = 0, point_index_2 = 0, slot_number = 0;
	uint32_t roll = 0, pitch = 0, heading_2 = 0, world_point_2 = 0;
	uint32_t t1 = 0, t2 = 0;
	double random_spread = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	world_point_2 = world_point;
	slot_number = slot;
	if ((int32_t)slot_number < 0)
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
	figure_kind = t1;
	if (t1 == 0u)
	{
		if ((int32_t)slot_number >= 6 || (int32_t)point_index_2 >= 8)
		{
			g_esp = g_esp + 0x24u;
			return 0u;
		}
		node_handle = MovementPatternFigure1Node;
		angle_index = slot_number * 3u;
		heading_2 = float_to_bits((float)FLOAT_AT(angle_index * 4u + MovementPatternFigure1SlotAngles_VA));
		random_spread = vcRandomSpread();
		pitch = float_to_bits((float)x87_round(random_spread * 1e+01));
		random_spread = vcRandomSpread();
		roll = float_to_bits((float)x87_round(random_spread * 1e+01));
	}
	else
	{
		t2 = figure_kind;
		figure_kind_minus_one = t2 - 1u;
		if (t2 == 1u)
		{
			if ((int32_t)slot_number >= 6 || (int32_t)point_index_2 >= 8)
			{
				g_esp = g_esp + 0x24u;
				return 0u;
			}
			node_handle = MovementPatternFigure3Node;
			slot_number = (slot_number * 3u) << 2;
			heading_2 = MEM32(slot_number + MovementPatternFigure3SlotAngles_VA);
			pitch = MEM32(slot_number + (MovementPatternFigure3SlotAngles_VA + 0x4u));
			roll = MEM32(slot_number + (MovementPatternFigure3SlotAngles_VA + 0x8u));
		}
		else
		{
			if (figure_kind_minus_one != 1u || (int32_t)slot_number >= 6 || (int32_t)point_index_2 >= 8)
			{
				g_esp = g_esp + 0x24u;
				return 0u;
			}
			node_handle = MovementPatternFigure4Node;
			slot_number = (slot_number * 3u) << 2;
			heading_2 = MEM32(slot_number + MovementPatternFigure4SlotAngles_VA);
			pitch = MEM32(slot_number + (MovementPatternFigure4SlotAngles_VA + 0x4u));
			roll = MEM32(slot_number + (MovementPatternFigure4SlotAngles_VA + 0x8u));
		}
	}
	if (node_handle == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		node_object = object;
	}
	else
		node_object = GameObjectLastObject;
	own_part = NodeGetOwnPart(node_handle);
	own_part_2 = own_part;
	MatrixSetEulerAngles(frame, heading_2, pitch, roll);
	vcTransformPoint(world_point_2, frame, (point_index_2 << 5) + MEM32(own_part_2 + 8u), node_object + 0x7Cu);
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Starts the AI over on the first figure, on a slot nobody holds or the least held one. */
uint32_t MovementPatternFigureAssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t entity_ai = 0, figure_kind = 0, figure_slot = 0, least_users = 0, movement_pattern_figure_slot_user_index = 0, movement_pattern_figure_slot_user_index_2 = 0, users = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	movement_pattern_figure_slot_user_index = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	least_users = 0x989680u;
	movement_pattern_figure_slot_user_index_2 = 0u;
	do
	{
		if ((int32_t)MovementPatternFigureSlotUsers(movement_pattern_figure_slot_user_index_2) <= 0)
		{
			movement_pattern_figure_slot_user_index = movement_pattern_figure_slot_user_index_2;
			if (movement_pattern_figure_slot_user_index_2 != 0xFFFFFFFFu)
			{
				least_users = EntityAISetSlot(entity_ai, 0u, movement_pattern_figure_slot_user_index, figure_kind, figure_slot);
				return least_users;
			}
			break;
		}
		movement_pattern_figure_slot_user_index_2++;
	} while ((int32_t)movement_pattern_figure_slot_user_index_2 < 6);
	users = MovementPatternFigureSlotUsers(0);
	if ((int32_t)users < 0x989680)
	{
		least_users = users;
		movement_pattern_figure_slot_user_index = 0u;
	}
	users = MovementPatternFigureSlotUsers(1);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure_slot_user_index = 1u;
	}
	users = MovementPatternFigureSlotUsers(2);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure_slot_user_index = 2u;
	}
	users = MovementPatternFigureSlotUsers(3);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure_slot_user_index = 3u;
	}
	users = MovementPatternFigureSlotUsers(4);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure_slot_user_index = 4u;
	}
	if ((int32_t)least_users <= (int32_t)MovementPatternFigureSlotUsers(5))
	{
		if (movement_pattern_figure_slot_user_index != 0xFFFFFFFFu)
			least_users = EntityAISetSlot(entity_ai, 0u, movement_pattern_figure_slot_user_index, figure_kind, figure_slot);
		return least_users;
	}
	return EntityAISetSlot(entity_ai, 0u, 5u, figure_kind, figure_slot);
}

/* The same for the second movement pattern (MovementPatternFigure1SlotUsers,
   MovementPatternFigure1WorldPointApply's). */
uint32_t MovementPatternFigure1AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t entity_ai = 0, figure_kind = 0, figure_slot = 0, least_users = 0, movement_pattern_figure1_slot_user_index = 0, movement_pattern_figure1_slot_user_index_2 = 0, users = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	movement_pattern_figure1_slot_user_index = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	least_users = 0x989680u;
	movement_pattern_figure1_slot_user_index_2 = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure1SlotUsers(movement_pattern_figure1_slot_user_index_2) <= 0)
		{
			movement_pattern_figure1_slot_user_index = movement_pattern_figure1_slot_user_index_2;
			if (movement_pattern_figure1_slot_user_index_2 != 0xFFFFFFFFu)
			{
				users = EntityAISetSlot(entity_ai, 1u, movement_pattern_figure1_slot_user_index, figure_kind, figure_slot);
				return users;
			}
			break;
		}
		movement_pattern_figure1_slot_user_index_2++;
	} while ((int32_t)movement_pattern_figure1_slot_user_index_2 < 6);
	users = MovementPatternFigure1SlotUsers(0);
	if ((int32_t)users < 0x989680)
	{
		least_users = users;
		movement_pattern_figure1_slot_user_index = 0u;
	}
	users = MovementPatternFigure1SlotUsers(1);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure1_slot_user_index = 1u;
	}
	users = MovementPatternFigure1SlotUsers(2);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure1_slot_user_index = 2u;
	}
	users = MovementPatternFigure1SlotUsers(3);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure1_slot_user_index = 3u;
	}
	users = MovementPatternFigure1SlotUsers(4);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure1_slot_user_index = 4u;
	}
	if ((int32_t)least_users <= (int32_t)MovementPatternFigure1SlotUsers(5))
	{
		if (movement_pattern_figure1_slot_user_index != 0xFFFFFFFFu)
			users = EntityAISetSlot(entity_ai, 1u, movement_pattern_figure1_slot_user_index, figure_kind, figure_slot);
		return users;
	}
	return EntityAISetSlot(entity_ai, 1u, 5u, figure_kind, figure_slot);
}

/* Starts the AI over on the third figure, on a slot nobody holds or the least held one. */
void MovementPatternFigure2AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t entity_ai = 0, figure_kind = 0, figure_slot = 0, least_users = 0, movement_pattern_figure2_slot_user_index = 0, movement_pattern_figure2_slot_user_index_2 = 0, users = 0;

	entity_ai = ai_data;
	figure_slot = EntityAI_figure_slot(entity_ai);
	figure_kind = EntityAI_figure_kind(entity_ai);
	movement_pattern_figure2_slot_user_index = 0xFFFFFFFFu;
	EntityAI_figure_point(entity_ai) = 0;
	least_users = 0x989680u;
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
	users = MovementPatternFigure2SlotUsers(0);
	if ((int32_t)users < 0x989680)
	{
		least_users = users;
		movement_pattern_figure2_slot_user_index = 0u;
	}
	users = MovementPatternFigure2SlotUsers(1);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure2_slot_user_index = 1u;
	}
	users = MovementPatternFigure2SlotUsers(2);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure2_slot_user_index = 2u;
	}
	users = MovementPatternFigure2SlotUsers(3);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure2_slot_user_index = 3u;
	}
	users = MovementPatternFigure2SlotUsers(4);
	if ((int32_t)users < (int32_t)least_users)
	{
		least_users = users;
		movement_pattern_figure2_slot_user_index = 4u;
	}
	if ((int32_t)least_users <= (int32_t)MovementPatternFigure2SlotUsers(5))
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
uint32_t MovementPatternFigureWorldPointApply(uint32_t result, uint32_t object, uint32_t owner, uint32_t target_handle)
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
		return result;
	}
	entity_ai = object;
	valid = MovementPatternFigureAdvancePoint(entity_ai);
	if (valid == 0u)
		MovementPatternFigureAssignLeastUsedSlot(entity_ai);
	result = EntityAI_figure_slot(entity_ai);
	if ((int32_t)result >= 0)
	{
		MovementPatternFigureGetWorldPoint(0u, result, EntityAI_figure_point(entity_ai), frame);
		result = owner_2;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(result)));
		local->at_4 = (float)x87_round(x87_round(f0 + f0) + (double)local->at_4);
		result = EntityStartFollowAtOffset(result, entity_ai, result, target_handle_2, frame);
	}
	g_esp = g_esp + 0xCu;
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
} MovementPatternFigure1WorldPointApply_Locals;

/* MovementPatternFigureWorldPointApply for the second figure. */
uint32_t MovementPatternFigure1WorldPointApply(uint32_t result, uint32_t object, uint32_t owner, uint32_t target_handle)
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
		return result;
	}
	entity_ai = object;
	valid = MovementPatternFigureAdvancePoint(entity_ai);
	if (valid == 0u)
		MovementPatternFigure1AssignLeastUsedSlot(entity_ai);
	result = EntityAI_figure_slot(entity_ai);
	if ((int32_t)result >= 0)
	{
		MovementPatternFigureGetWorldPoint(1u, result, EntityAI_figure_point(entity_ai), frame);
		result = owner_2;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(result)));
		local->at_4 = (float)x87_round(x87_round(f0 + f0) + (double)local->at_4);
		result = EntityStartFollowAtOffset(result, entity_ai, result, target_handle_2, frame);
	}
	g_esp = g_esp + 0xCu;
	return result;
}

typedef volatile struct
{
	uint8_t gap_0[4];
	float at_4;
} MovementPatternFigure2WorldPointApply_Locals;

/* MovementPatternFigureWorldPointApply for the third figure. */
uint32_t MovementPatternFigure2WorldPointApply(uint32_t result, uint32_t object, uint32_t owner, uint32_t target_handle)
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
		return result;
	}
	entity_ai = object;
	valid = MovementPatternFigureAdvancePoint(entity_ai);
	if (valid == 0u)
		MovementPatternFigure2AssignLeastUsedSlot(entity_ai);
	result = EntityAI_figure_slot(entity_ai);
	if ((int32_t)result >= 0)
	{
		MovementPatternFigureGetWorldPoint(2u, result, EntityAI_figure_point(entity_ai), frame);
		result = owner_2;
		f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(result)));
		local->at_4 = (float)x87_round(x87_round(f0 + f0) + (double)local->at_4);
		result = EntityStartFollowAtOffset(result, entity_ai, result, target_handle_2, frame);
	}
	g_esp = g_esp + 0xCu;
	return result;
}

/* Flies the first figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigureApply(uint32_t result, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return result;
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
	ObjectHandleIsAlive(entity_handle_3, &result, &ignored, &ignored_2);
	if (result != 0u)
		result = MovementPatternFigureWorldPointApply(result, entity_ai, entity_2, entity_handle_3);
	return result;
}

/* Flies the second figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigure1Apply(uint32_t result, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return result;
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
	ObjectHandleIsAlive(entity_handle_3, &result, &ignored, &ignored_2);
	if (result != 0u)
		result = MovementPatternFigure1WorldPointApply(result, entity_ai, entity_2, entity_handle_3);
	return result;
}

/* Flies the third figure round the AI's target, unless it is landed or already moving. */
uint32_t ObjectTargetMovementPatternFigure2Apply(uint32_t result, uint32_t ai)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_3 = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = ai;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return result;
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
	ObjectHandleIsAlive(entity_handle_3, &result, &ignored, &ignored_2);
	if (result != 0u)
		result = MovementPatternFigure2WorldPointApply(result, entity_ai, entity_2, entity_handle_3);
	return result;
}

/* Flies the second figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigure1WorldPoint(uint32_t result, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return result;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &result, &ignored, &ignored_2);
	if (result != 0u)
		result = MovementPatternFigure1WorldPointApply(result, entity_ai, entity_2, EntityAI_assigned_target(entity_ai));
	return result;
}

/* Flies the third figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigure2WorldPoint(uint32_t result, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return result;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &result, &ignored, &ignored_2);
	if (result != 0u)
		result = MovementPatternFigure2WorldPointApply(result, entity_ai, entity_2, EntityAI_assigned_target(entity_ai));
	return result;
}

/* Flies the first figure round the assigned_target, unless the AI is landed or already moving. */
uint32_t ObjectApplyMovementPatternFigureWorldPoint(uint32_t result, uint32_t object)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0;

	entity_ai = object;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 4u) != 0u)
		return result;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &result, &ignored, &ignored_2);
	if (result != 0u)
		result = MovementPatternFigureWorldPointApply(result, entity_ai, entity_2, EntityAI_assigned_target(entity_ai));
	return result;
}

typedef volatile struct
{
	uint32_t vector3_x;
	float vector3_y;
	float vector3_z;
} AIMoveTowardTarget_Locals;

/* Moves an AI that is not landed toward a target, to a point short of it by standoff less four radii, by
   the path graph when it moves along paths; a point within four radii of the present destination is not
   taken. */
void AIMoveTowardTarget(uint32_t ai_data, uint32_t target_handle, uint32_t limit)
{
	AIMoveTowardTarget_Locals *local = NULL;
	uint32_t alive = 0, destination = 0, direction = 0, direction_2 = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, point = 0, position = 0, position_2 = 0, target_position = 0;
	uint32_t limit_2 = 0;
	float stack = 0;
	float point_y = 0, point_z = 0;
	double distance = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (AIMoveTowardTarget_Locals *)XBOX_PTR(frame);
	limit_2 = limit;
	entity_ai = ai_data;
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_handle = target_handle;
	ObjectHandleIsAlive(entity_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 8u) == 0u)
	{
		ObjectHandleGetPosition(entity_handle, frame + 0x18u);
		position_2 = entity_2 + 8u;
		target_position = frame + 0x18u;
		position = position_2;
		direction = frame + 0xCu;
		f1 = x87_round(FLOAT_AT(target_position + 4u) - FLOAT_AT(position + 4u));
		t1 = x87_round(FLOAT_AT(target_position + 8u) - FLOAT_AT(position + 8u));
		MEMF(direction) = (float)x87_round(FLOAT_AT(target_position) - FLOAT_AT(position));
		MEMF(direction + 4u) = (float)f1;
		MEMF(direction + 8u) = (float)t1;
		VectorNormalize(frame + 0xCu, &ignored_3, &ignored64);
		distance = VectorDistance(frame + 0x18u, position_2);
		stack = (float)x87_round(distance - x87_round(x87_float(limit_2) - x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))) * 4.0)));
		direction_2 = frame + 0xCu;
		position = position_2;
		point = frame;
		t2 = x87_round(FLOAT_AT(direction_2 + 8u) * stack);
		t3 = x87_round(x87_round(FLOAT_AT(direction_2) * stack) + FLOAT_AT(position));
		t4 = x87_round(x87_round(FLOAT_AT(direction_2 + 4u) * stack) + FLOAT_AT(position + 4u));
		MEMF(point + 8u) = (float)x87_round(t2 + FLOAT_AT(position + 8u));
		MEMF(point) = (float)t3;
		MEMF(point + 4u) = (float)t4;
		destination = entity_ai + 0x58u;
		distance = VectorDistance(frame, destination);
		if (!(x87_round(FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2))) * 4.0) > distance))
		{
			point_y = local->vector3_y;
			point_z = local->vector3_z;
			MEM32(destination) = local->vector3_x;
			EntityAI_destination(entity_ai)[1] = point_y;
			EntityAI_destination(entity_ai)[2] = point_z;
			EntityMoveAndTurnToPoint(point, entity_ai, entity_2, destination, 0x3F4CCCCDu, 0u);
		}
		g_esp = g_esp + 0x24u;
		return;
	}
	EntityFollowPathToPoint(entity_ai, entity_2, entity_handle);
	g_esp = g_esp + 0x24u;
}

/* Sends the AI all the way to the target, turned to it, by the path graph when it moves along paths. */
uint32_t AIApproachTarget(uint32_t object, uint32_t target_handle)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, owner = 0, result = 0;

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
	entity_handle = target_handle;
	ObjectHandleIsAlive(entity_handle, &result, &ignored, &ignored_2);
	if (result == 0u)
	{
		g_esp = g_esp + 0xCu;
		return result;
	}
	if ((MEM8(EntityAI_flags_VA(entity_ai)) & 8u) == 0u)
	{
		result = ObjectHandleGetPosition(entity_handle, frame);
		EntityAI_move_flags(entity_ai) |= 1u;
		result = EntityMoveAndTurnToPoint(result, entity_ai, entity_2, frame, 0x3F800000u, 0u);
		g_esp = g_esp + 0xCu;
		return result;
	}
	result = EntityFollowPathToPoint(entity_ai, entity_2, entity_handle);
	g_esp = g_esp + 0xCu;
	return result;
}

/* When the target is alive and distance is limit or more, moves toward it as far as limit
   (AIMoveTowardTarget); says whether it did. */
uint32_t AIMoveTowardTargetIfBeyond(uint32_t object, uint32_t limit, uint32_t target_handle, uint32_t distance)
{
	uint32_t alive = 0, entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, limit_2 = 0;
	uint32_t object_2 = 0;

	object_2 = object;
	entity_handle = target_handle;
	ObjectHandleIsAlive(entity_handle, &alive, &ignored, &ignored_2);
	if (alive == 0u || !(x87_float(distance) >= x87_float(limit)))
		return 0u;
	entity = object_2;
	Entity_velocity_BITS(entity)[1] |= 6u;
	limit_2 = limit;
	AIMoveTowardTarget(entity, entity_handle, limit_2);
	return 1u;
}

typedef volatile struct
{
	uint32_t heading;
	uint32_t pitch;
} AIStartLanding_Locals;

/* For the level's "AI Land" action: unless the AI has landed already, takes it off its path, sends it to
   the landing node (by the path graph when it moves along paths), turned to the node's heading, and
   leaves orders for its arrival. */
void AIStartLanding(uint32_t object, uint32_t owner_entity, uint32_t point)
{
	AIStartLanding_Locals *local = NULL;
	uint32_t ecx = 0, entity = 0, entity_ai = 0, flags = 0, frame = 0, ignored = 0, landing_point = 0;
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
	flags = EntityAI_flags(entity_ai);
	landing_point = point_2;
	entity = owner_entity_2;
	if ((flags & 0x40u) == 0u)
	{
		if ((flags & 8u) == 0u)
			EntityMoveAndTurnToPoint(flags, entity_ai, entity, landing_point, 0x3F800000u, 0x40400000u);
		else
		{
			EntityAI_state_flags(entity_ai) |= 0x400000u;
			EntityStepAlongPath(flags, entity_ai, entity, landing_point);
		}
	}
	MatrixGetHeadingPitchRoll(landing_point + 0xCu, frame, frame + 4u, frame + 8u);
	VectorSetFromHeadingPitch(frame + 0xCu, local->heading, local->pitch);
	EntityReplaceTurnToTargetSteering(ignored, EntityAI_owner(entity_ai), entity, frame + 0xCu, 0u);
	if (Entity_move_steering(entity) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	ecx = 4u;
	EntityAI_state_flags(entity_ai) |= 4u;
	EntityAI_arrival_flags(entity_ai) = 1u;
	if ((MEM8(landing_point + 0x30u) & 1u) != 0u)
		EntityAI_arrival_flags(entity_ai) = 0x41u;
	if ((MEM8(landing_point + 0x30u) & 2u) != 0u)
		EntityAI_arrival_flags(entity_ai) |= ecx;
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t heading;
	uint32_t pitch;
} AIStartTakeOff_Locals;

/* For the level's "AI TakeOff" action: takes the AI off its path, clears its landed flag, sends it to
   the take-off node (by the path graph when it moves along paths), turned to the node's heading, and
   leaves orders for its arrival. */
void AIStartTakeOff(uint32_t object, uint32_t owner_entity, uint32_t point)
{
	AIStartTakeOff_Locals *local = NULL;
	uint32_t eax = 0, entity = 0, entity_ai = 0, flags = 0, flags_2 = 0, frame = 0, ignored = 0, take_off_point = 0;
	uint32_t point_2 = 0, owner_entity_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIStartTakeOff_Locals *)XBOX_PTR(frame);
	owner_entity_2 = owner_entity;
	point_2 = point;
	entity_ai = object;
	AILeavePath(entity_ai);
	take_off_point = point_2;
	entity = owner_entity_2;
	flags_2 = EntityAI_flags(entity_ai) & ~0x40u;
	flags = flags_2;
	EntityAI_flags(entity_ai) = flags_2;
	if (0u == 0u)
	{
		if ((flags & 8u) == 0u)
			EntityMoveAndTurnToPoint(flags, entity_ai, entity, take_off_point, 0x3F800000u, 0x40400000u);
		else
		{
			EntityAI_state_flags(entity_ai) |= 0x400000u;
			EntityStepAlongPath(flags, entity_ai, entity, take_off_point);
		}
	}
	MatrixGetHeadingPitchRoll(take_off_point + 0xCu, frame, frame + 4u, frame + 8u);
	VectorSetFromHeadingPitch(frame + 0xCu, local->heading, local->pitch);
	EntityReplaceTurnToTargetSteering(ignored, EntityAI_owner(entity_ai), entity, frame + 0xCu, 0u);
	if (Entity_move_steering(entity) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	eax = 4u;
	EntityAI_state_flags(entity_ai) |= 4u;
	EntityAI_arrival_flags(entity_ai) = 9u;
	if ((MEM8(take_off_point + 0x30u) & 1u) != 0u)
		EntityAI_arrival_flags(entity_ai) = 0x49u;
	if ((MEM8(take_off_point + 0x30u) & 2u) != 0u)
		EntityAI_arrival_flags(entity_ai) |= eax;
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
uint32_t AIActionMoveWithinRange(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, range = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u)
		return result;
	entity_handle = ObjectGetTargetHandle(entity_2);
	entity_handle_2 = entity_handle;
	ObjectHandleIsAlive(entity_handle_2, &result, &ignored, &ignored_2);
	if (result == 0u)
		return result;
	result = AIStartActivity(entity_ai, 2u);
	if (result == 0u)
		return result;
	gun_spec = Entity_gun_spec(entity_2);
	if (gun_spec == 0u)
	{
		result = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)(double)(int32_t)EntityAI_battle_range(entity_ai)), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
		return result;
	}
	range = WeaponSpec_range(gun_spec);
	if (FLOAT_AT(range) == 0.0f)
	{
		result = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)(double)(int32_t)EntityAI_battle_range(entity_ai)), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
		return result;
	}
	f0 = (double)(int32_t)EntityAI_battle_range(entity_ai);
	if (!(f0 < FLOAT_AT(range)))
		return AIMoveTowardTargetIfBeyond(entity_ai, MEM32(range), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
	return AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)f0), entity_handle_2, EntityAI_target_distance_BITS(entity_ai));
}

/* The MoveTowardsTarget_NotVisible rules' action: unless told to stay, starts activity 2 and moves in
   until as near as the gun's minimum range (at most battle_range), or, with none, two radii. */
uint32_t AIActionMoveTowardsTarget(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, gun_spec = 0, min_range = 0, radius = 0, spec = 0;
	double f0 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
		{
			result = ObjectGetTargetHandle(entity_2);
			entity_handle = result;
			if (entity_handle != 0u)
			{
				result = AIStartActivity(entity_ai, 2u);
				if (result == 0u)
					return result;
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
						result = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(entity_ai) * 0.25)), entity_handle, EntityAI_target_distance_BITS(entity_ai));
						return result;
					}
					f0 = FLOAT_AT(radius);
					return AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)x87_round(f0 + f0)), entity_handle, EntityAI_target_distance_BITS(entity_ai));
				}
				result = AIMoveTowardTargetIfBeyond(entity_ai, float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(entity_ai) * 0.25)), entity_handle, EntityAI_target_distance_BITS(entity_ai));
				return result;
			}
		}
	}
	return result;
}

/* The FindOverrideTarget action: with two or more lock_targets and no target held, holds the second as
   the entity's target for 10 to 15 s. */
uint32_t AIActionFindOverrideTarget(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, random_number = 0;

	if (ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && Entity_lock_count(entity_2) > 1)
		{
			result = Entity_target_handle(entity_2);
			if (result == 0u)
			{
				random_number = vcRandom();
				result = EntityHoldTarget(entity_2, Entity_lock_targets(entity_2)[1], x86_urem64(0u, random_number, 0x96u) + 0x12Cu);
			}
		}
	}
	return result;
}

/* The DropTarget action: with two or more locks, forgets the AI's target. */
uint32_t AIActionDropTarget(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = entity;
		if (result != 0u && Entity_lock_count(result) > 1)
			EntityAI_target(entity_ai) = 0u;
	}
	return result;
}

/* The FireOnTarget action: with a valid target, turns the entity to face it and, when the skill roll
   passes (AIRollSkillChance), runs fire_on_target. */
uint32_t AIActionFireOnTarget(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t choose_weapon = 0, entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		entity_2 = entity;
		if (entity_2 == 0u)
			return result;
		entity_handle = ObjectGetTargetHandle(entity_2);
		entity_handle_2 = entity_handle;
		if (EntityAI_fire_on_target(entity_ai) == 0u)
		{
			choose_weapon = EntityAI_choose_weapon(entity_ai);
			if (choose_weapon != 0u)
				x86_icall(choose_weapon, 0x000AB1A8u, 0x000AB1AAu, 2, entity_ai, entity_2);
		}
		result = HandleIsValidTarget(entity_handle_2);
		if (result != 0u)
		{
			result = EntityAI_fire_on_target(entity_ai);
			if (result != 0u)
			{
				EntityFaceTarget(EntityAI_owner(entity_ai), entity_2, entity_handle_2);
				result = AIRollSkillChance(entity_ai);
				if (result != 0u)
					result = x86_icall(EntityAI_fire_on_target(entity_ai), 0x000AB1DDu, 0x000AB1E3u, 1, entity_ai);
			}
		}
	}
	return result;
}

/* The AI script's action 0x08 (rule LookAround): the entity looks about (EntityStartLookAround). */
uint32_t AIActionLookAround(uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, result = 0;

	result = ai;
	if (result != 0u)
	{
		entity_2 = entity;
		if (entity_2 != 0u && (MEM8(EntityAI_state_flags_VA(result)) & 5u) == 0u)
		{
			result = EntityAI_owner(result);
			result = EntityStartLookAround(result, result, entity_2);
		}
	}
	return result;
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
uint32_t AIActionReturnToOrigin(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t destination = 0, entity_2 = 0, entity_ai = 0, state_flags = 0;
	uint32_t entity_3 = 0;
	float origin_x = 0;

	entity_3 = entity;
	entity_ai = ai;
	if (entity_ai != 0u && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) == 0u)
	{
		result = AIStartActivity(entity_ai, 2u);
		if (result != 0u)
		{
			origin_x = EntityAI_origin(entity_ai)[0];
			entity_2 = entity_3;
			destination = entity_ai + 0x58u;
			EntityAI_destination(entity_ai)[1] = EntityAI_origin(entity_ai)[1];
			state_flags = EntityAI_state_flags(entity_ai);
			MEMF(destination) = origin_x;
			EntityAI_destination(entity_ai)[2] = EntityAI_origin(entity_ai)[2];
			EntityAI_state_flags(entity_ai) = state_flags & ~0x10u;
			EntityUpdateMovement(entity_ai, entity_2, destination);
			result = Entity_move_steering(entity_2);
			if (result != 0u)
				EntityAI_state_flags(entity_ai) |= 4u;
		}
	}
	return result;
}

/* The AI script's action 0x1E (table slot 0x1B1C30), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 11, one no behaviour of the file has (AIGetStateCategory puts it with
   Idle, Return and Pause): AIRequestState(ai, 11) and AIRestartTimers. Does nothing without an AI. */
uint32_t AIActionGoState11(uint32_t result, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(result, entity_ai, 0xBu);
		result = AIRestartTimers(entity_ai);
	}
	return result;
}

/* Action 0x21, in no rule of aidata.spt, and what the code itself stops an AI with: ends its move
   steering, makes where it is its destination and starts activity 0. */
uint32_t AIActionStop(uint32_t result, uint32_t ai)
{
	uint32_t entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, state_flags = 0;
	float position_x = 0, position_y = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &result, &ignored, &ignored_2);
	else
		result = GameObjectLastObject;
	if (result == 0u)
		return result;
	SteeringDestroy(EntityAI_owner(entity_ai), 0u, 1u);
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	position_x = Entity_position(entity)[0];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination(entity_ai)[0] = position_x;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	position_y = Entity_position(entity)[1];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination(entity_ai)[1] = position_y;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	state_flags = (EntityAI_state_flags(entity_ai) & ~0x40004u) | 0x10u;
	EntityAI_destination(entity_ai)[2] = Entity_position(entity)[2];
	EntityAI_state_flags(entity_ai) = state_flags;
	AIStartActivity(entity_ai, 0u);
	result = EntityAI_state_flags(entity_ai) | 0x100u;
	EntityAI_state_flags(entity_ai) = result;
	return result;
}

typedef volatile struct
{
	uint32_t data[4];
} AIActionAlertCallStrike_Locals;

/* The AI script's action 0x22 (rule AlertCallStrike): while the AI has strikes left by its skill
   (AIGetStrikeLimitBySkill) and is not already calling, sends its owner message 0x3EC with 1 and marks
   it calling. */
uint32_t AIActionAlertCallStrike(uint32_t result, uint32_t ai, uint32_t entity, uint32_t parameter, uint32_t arg3)
{
	AIActionAlertCallStrike_Locals *local = NULL;
	uint32_t entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0;

	g_esp = g_esp - 0x10u;
	frame = g_esp;
	local = (AIActionAlertCallStrike_Locals *)XBOX_PTR(frame);
	local->data[0] = ai;
	local->data[1] = entity;
	local->data[2] = parameter;
	local->data[3] = arg3;
	entity_ai = local->data[0];
	if (entity_ai != 0u)
	{
		result = AIGetStrikeLimitBySkill(entity_ai);
		if (EntityAI_strikes_called(entity_ai) < (int32_t)result && (MEM8(EntityAI_state_flags_VA(entity_ai)) & 8u) == 0u)
		{
			owner = EntityAI_owner(entity_ai);
			local->data[0] = 1u;
			GameObjectSendMessage(0x3ECu, owner, owner, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
			result = EntityAI_state_flags(entity_ai) | 8u;
			EntityAI_state_flags(entity_ai) = result;
		}
	}
	g_esp = g_esp + 0x10u;
	return result;
}

typedef volatile struct
{
	uint32_t data;
	uint32_t entity;    /* Entity * */
	uint32_t parameter;
	uint32_t at_C[2];
} AIActionCallStrike_Locals;

/* The AI script's action 0x23 (rule CallStrike): ends the call AIActionAlertCallStrike began: counts the
   strike, sends the owner message 0x3EC with 0 and calls the nearest spawn group in
   (AICallStrikeOnNearestSpawnGroup). */
uint32_t AIActionCallStrike(uint32_t result, uint32_t ai, uint32_t entity, uint32_t parameter, uint32_t arg3, uint32_t arg4)
{
	AIActionCallStrike_Locals *local = NULL;
	uint32_t entity_ai = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, strikes_called = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (AIActionCallStrike_Locals *)XBOX_PTR(frame);
	local->data = ai;
	local->entity = entity;
	local->parameter = parameter;
	local->at_C[0] = arg3;
	local->at_C[1] = arg4;
	entity_ai = local->data;
	if (entity_ai != 0u)
	{
		strikes_called = EntityAI_strikes_called(entity_ai);
		result = AIGetStrikeLimitBySkill(entity_ai);
		if ((int32_t)strikes_called < (int32_t)result)
		{
			result = EntityAI_state_flags(entity_ai);
			if ((result & 8u) != 0u)
			{
				EntityAI_state_flags(entity_ai) = result & ~8u;
				owner = EntityAI_owner(entity_ai);
				EntityAI_strikes_called(entity_ai) = strikes_called + 1u;
				local->data = 0u;
				GameObjectSendMessage(0x3ECu, owner, owner, frame, 4u, 0u, &ignored, &ignored_2, &ignored_3);
				result = AICallStrikeOnNearestSpawnGroup(EntityAI_owner(entity_ai), local->entity);
				EntityAI_engage_wait(entity_ai) = 0;
			}
		}
	}
	g_esp = g_esp + 0x14u;
	return result;
}

/* When assigned_target is an entity, takes that entity's target as the AI's own, or, when it has none,
   its AI's last_hostile. */
void AITakeLinkedTarget(uint32_t ai, uint32_t entity)
{
	uint32_t alive = 0, assigned_object = 0, assigned_target = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_4 = 0, ignored = 0, ignored_2 = 0, target_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target == 0u || entity == 0u || (assigned_target & 0x7C0000u) != 0x80000u)
			return;
		if (assigned_target != GameObjectLastHandle)
			GameObjectFromHandle(assigned_target, &assigned_object, &ignored, &ignored_2);
		else
			assigned_object = GameObjectLastObject;
		target_handle = ObjectGetTargetHandle(assigned_object);
		if (target_handle != 0u)
		{
			AISetTarget(entity_ai, target_handle);
			return;
		}
		assigned_target = EntityAI_assigned_target(entity_ai);
		if (assigned_target != GameObjectLastHandle)
			GameObjectFromHandle(assigned_target, &assigned_object, &ignored, &ignored_2);
		else
			assigned_object = GameObjectLastObject;
		entity_ai_2 = EntityGetAI(assigned_object);
		entity_ai_4 = entity_ai_2;
		if (entity_ai_4 != 0u)
		{
			ObjectHandleIsAlive(EntityAI_last_hostile(entity_ai_4), &alive, &ignored, &ignored_2);
			if (alive != 0u)
			{
				target_handle = EntityAI_last_hostile(entity_ai_4);
				if (target_handle != 0u)
				{
					AISetTarget(entity_ai, target_handle);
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
uint32_t AIActionStrafeAttack(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t zero = 0;
	uint32_t alert = 0, entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u || (MEM8(EntityAI_flags_VA(entity_ai)) & 0x40u) != 0u)
		return result;
	alert = AIUpdateAlert(entity_ai);
	if (alert != 0u)
	{
		result = EntityAI_flags(entity_ai);
		if ((result & 8u) == 0u)
		{
			if ((result & 0x10u) == 0u)
			{
				result = EntityAI_target(entity_ai);
				result = EntityStartStrafeAttack(result, EntityAI_owner(entity_ai), entity_2, result, 0x3F800000u, 0u);
				return result;
			}
			result = EntityStartStrafeAttack(result, EntityAI_owner(entity_ai), entity_2, EntityAI_target(entity_ai), 0x3F800000u, 1u);
			return result;
		}
		result = Entity_move_steering(entity_2);
		if (result != 0u)
			return result;
		result = AIMoveToNodeInSight(entity_ai, EntityAI_target(entity_ai));
		zero = result == 0u;
		if (zero == 0u)
			return result;
		result = AIActionStop(result, entity_ai);
		return result;
	}
	result = Entity_move_steering(entity_2);
	if (result == 0u)
		return result;
	result &= 0x3F800u;
	zero = result - 0x2800u == 0u;
	if (zero == 0u)
		return result;
	result = AIActionStop(result, entity_ai);
	return result;
}

/* The AI script's action 0x26 (the table at 0x1B1BB8), which no rule of aidata.spt uses: resolves the
   entity's target handle (ObjectGetTargetHandle) and moves it toward it (AIApproachTarget). */
uint32_t AIActionApproachTarget(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, entity_handle = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = entity;
		if (result != 0u)
		{
			entity_handle = ObjectGetTargetHandle(result);
			result = AIApproachTarget(entity_ai, entity_handle);
		}
	}
	return result;
}

/* The Go_PreviousState_Timer_15 action: asks for the state the behaviour was in before (previous_state)
   and starts the timers over. */
uint32_t AIActionGoPreviousState(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0, previous_state = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		previous_state = AIGetPreviousState(entity_ai);
		AIRequestState(previous_state, entity_ai, previous_state);
		result = AIRestartTimers(entity_ai);
	}
	return result;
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
	uint16_t rule_number = 0;
	uint32_t ai_rule_index = 0, compare = 0, name_2 = 0;

	rule_number = 0u;
	if (AIRuleCount <= 0)
		return 0xFFFFFFFFu;
	name_2 = name;
	ai_rule_index = 0u;
	for (;;)
	{
		compare = x86_call(crt_stricmp, 0x000AB845u, 2, AIRule_name_VA(AIRules(ai_rule_index)), name_2);
		if (compare == 0u)
			break;
		rule_number++;
		ai_rule_index = (int16_t)rule_number;
		if (AIRuleCount <= (int32_t)ai_rule_index)
			return 0xFFFFFFFFu;
	}
	return (int16_t)rule_number;
}

/* Empties the 200 AIRules (no action, no conditions, no name) and zeroes AIRuleCount. */
uint32_t AIRulesClear(void)
{
	uint32_t ai_rule = 0, ai_rule_action_function_ptr = 0, ebx = 0, rule_ptr = 0;

	ai_rule_action_function_ptr = AIRule_action_function_VA(AIRules_VA);
	ebx = 0u;
	do
	{
		ai_rule = ai_rule_action_function_ptr - 0x14u;
		if (ai_rule != 0u)
		{
			rule_ptr = ai_rule_action_function_ptr - 0x14u;
			ai_rule = AIRuleClearConditions(rule_ptr);
			MEM32(ai_rule_action_function_ptr - 0x10u) = ebx;
			MEM32(ai_rule_action_function_ptr) = ebx;
			MEM32(ai_rule_action_function_ptr + 0x34u) = ebx;
			MEM32(rule_ptr) = ebx;
			MEM32(ai_rule_action_function_ptr - 8u) = ebx;
			MEM32(ai_rule_action_function_ptr - 0xCu) = 0xFFFFFFFFu;
			MEM8(ai_rule_action_function_ptr + 0x38u) = ebx;
			MEM32(ai_rule_action_function_ptr - 4u) = ebx;
		}
		ai_rule_action_function_ptr += 0xB0u;
	} while ((int32_t)ai_rule_action_function_ptr < 0x259A54);
	AIRuleCount = ebx;
	return ai_rule;
}

/* The TurnTowardsSound action: while timer is under 331, starts activity 16 and turns the entity to
   move_destination, where the sound came from; after that it stops the AI and its steerings. */
uint32_t AIActionTurnTowardsSound(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	entity_2 = entity;
	if (entity_2 == 0u)
		return result;
	result = EntityAI_state_flags(entity_ai);
	if ((result & 1u) != 0u)
		return result;
	if (EntityAI_timer(entity_ai) <= 0x14Au)
	{
		if ((result & 4u) != 0u)
			return result;
		result = AIStartActivity(entity_ai, 0x10u);
		if (result == 0u)
			return result;
		result = EntityReplaceTurnToTargetSteering(result, EntityAI_owner(entity_ai), entity_2, entity_ai + 0x64u, 0u);
		return result;
	}
	result = AIGetActivity(entity_ai);
	if (result != 0x10u)
		return result;
	AIActionStop(result, entity_ai);
	return SteeringDestroy(EntityAI_owner(entity_ai), 1u, 1u);
}

typedef volatile struct
{
	uint32_t start_x;
	union { uint32_t u; float f; } start_y;
	uint32_t start_z;
} AIActionFindNearestTarget_Locals;

/* Action 0x2E, in no rule of aidata.spt: finds, of the level's paths, the one whose node is nearest the
   target with a clear line to it, and keeps it where nothing reads it. */
uint32_t AIActionFindNearestTarget(uint32_t ai, uint32_t entity)
{
	AIActionFindNearestTarget_Locals *local = NULL;
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, node_count = 0, node_handle = 0, node_type = 0, own_part = 0, radius = 0, ray_clear = 0, spec = 0;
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
				node_type = GameObjectFamily_types(GameObjectFamilies(11))[22];
				node_count = MEM32(node_type + 0x28u);
				if ((int32_t)node_count <= 0)
				{
					g_esp = g_esp + 0x18u;
					return entity_ai;
				}
				do
				{
					node_handle = MEM32((MEM32(node_type) + 0x1Cu) * i + MEM32(node_type + 0x24u));
					if ((int32_t)(node_handle & 0x7F800000u) > 0)
					{
						own_part = NodeGetOwnPart(node_handle);
						if (own_part != 0u)
						{
							local->start_x = MEM32(own_part);
							local->start_y.u = MEM32(own_part + 4u);
							local->start_z = MEM32(own_part + 8u);
							spec = Entity_spec(entity_3);
							if (spec != 0u)
							{
								radius = EntitySpec_radius(spec);
								if (radius != 0u)
									local->start_y.f = (float)x87_round(x87_float(local->start_y.u) + FLOAT_AT(radius));
							}
							ray_clear = SceneRaycastIsClear(frame, frame + 0xCu);
							if (ray_clear != 0u)
							{
								distance = VectorDistance(frame, frame + 0xCu);
								if (distance < x87_float(stack))
								{
									stack = float_to_bits((float)distance);
									entity_ai_2 = node_handle;
								}
							}
						}
					}
					i++;
				} while ((int32_t)i < (int32_t)node_count);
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
uint32_t AIActionFleeReversePath(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, state_flags = 0;
	uint32_t state_flags_2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	result = entity;
	if (result == 0u || EntityAI_path(entity_ai) == 0u)
		return result;
	AIActionStop(result, entity_ai);
	state_flags = EntityAI_state_flags(entity_ai);
	state_flags_2 = state_flags;
	if (((state_flags >> 8) & 2u) == 0u)
	{
		result = AIAssignPath(entity_ai, EntityAI_path(entity_ai), 0xFFFFFFFFu, state_flags_2);
		return result;
	}
	return AIAssignPath(entity_ai, EntityAI_path(entity_ai), 1u, state_flags_2);
}

/* The AI script's action 0x28 (rule MaintainDist): with the target under 50 away, stops the AI and
   starts activity 15: an AI that moves along paths goes to a path node (EntityFollowPathNearTarget), any
   other backs off (AIStartMaintainDist). */
uint32_t AIActionMaintainDist(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0;
	double target_distance = 0, t1 = 0, t2 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	entity_2 = entity;
	if (entity_2 == 0u || (MEM8(EntityAI_state_flags_VA(entity_ai)) & 1u) != 0u)
		return result;
	target_distance = (double)EntityAI_target_distance(entity_ai);
	t1 = 5e+01;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(target_distance, t1, 0u);
	if (target_distance >= t1)
		return result;
	target_distance = (double)EntityAI_target_distance(entity_ai);
	t2 = 0.0f;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(target_distance, t2, 0u);
	if (target_distance == t2)
		return result;
	result = AIStartActivity(entity_ai, 0xFu);
	if (result == 0u)
		return result;
	result = ObjectGetTargetHandle(entity_2);
	entity_handle = result;
	result = AIActionStop(result, entity_ai);
	result = (result & ~0xFFu) | MEM8(EntityAI_flags_VA(entity_ai));
	if ((result & 8u) != 0u)
		return EntityFollowPathNearTarget(entity_ai, 0x42480000u, entity_handle);
	result = AIStartMaintainDist(result, EntityAI_owner(entity_ai), entity_2, entity_handle, 0x3F4CCCCDu);
	return result;
}

/* The GoIdle_NoTarget, GoIdle_TimedOut and GoIdle_HaveReturned action: forgets the target, asks for Idle
   and starts the timers over. */
uint32_t AIActionGoIdle(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		EntityAI_target(entity_ai) = 0u;
		AIRequestState(result, entity_ai, 1u);
		result = AIRestartTimers(entity_ai);
	}
	return result;
}

/* The AI script's action 0x0E (aidata.spt, the table at 0x1B1BB8), the rules GoAlerted and
   GoAlert_TargetWithinActivityRange. Enters AI state 2, Alert (AIRequestState), unless
   AIGetStateCategory says it is there. */
uint32_t AIActionGoAlert(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = AIGetStateCategory(entity_ai);
		if (result == 1u)
			result = AIRequestState(result, entity_ai, 2u);
	}
	return result;
}

/* The GoAttacking rules' action: asks for Attack and starts second_timer over, timer running on. */
uint32_t AIActionGoAttack(uint32_t result, uint32_t ai, uint32_t entity)
{
	uint32_t entity_ai = 0, timer = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = entity;
		if (result != 0u)
		{
			AIRequestState(result, entity_ai, 3u);
			timer = EntityAI_timer(entity_ai);
			result = AIRestartTimers(entity_ai);
			EntityAI_timer(entity_ai) = timer;
		}
	}
	return result;
}

/* The AI script's action 0x10 (aidata.spt, the table at 0x1B1BB8), the rule GoPursue. Enters AI state 8,
   Pursue (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoPursue(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = EntityAI_state_flags(entity_ai);
		if ((result & 1u) == 0u && (result & 0x20000u) == 0u)
		{
			AIRequestState(result, entity_ai, 8u);
			result = AIRestartTimers(entity_ai);
		}
	}
	return result;
}

/* The AI script's action 0x11 (aidata.spt, the table at 0x1B1BB8), the rule GoSearch_TargetOutOfRange.
   Enters AI state 9, Search (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoSearch(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = EntityAI_state_flags(entity_ai);
		if ((result & 1u) == 0u && (result & 0x20000u) == 0u)
		{
			AIRequestState(result, entity_ai, 9u);
			result = AIRestartTimers(entity_ai);
		}
	}
	return result;
}

/* The GoReturn_NoTarget and GoReturn_HaveGoneTooFar action: forgets the target, asks for Return and
   starts the timers over. */
uint32_t AIActionGoReturn(uint32_t result, uint32_t ai)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
	{
		result = ((int32_t)EntityAI_owner(entity_ai) >> 11) & 0x7Fu;
		if (result != 0x29u && result != 0x37u)
		{
			result = EntityAI_state_flags(entity_ai);
			if ((result & 1u) == 0u && (EntityAI_path(entity_ai) == 0u || (result & 0x20000u) == 0u))
			{
				EntityAI_target(entity_ai) = 0u;
				AIRequestState(result, entity_ai, 7u);
				result = AIRestartTimers(entity_ai);
			}
		}
	}
	return result;
}

/* The AI script's action 0x13 (table slot 0x1B1C04), which no rule of aidata.spt uses:
   AIRequestState(ai, 4), AIRestartTimers, then clears bit 0 of state_flags (the bit that keeps GoPursue,
   GoSearch and GoReturn from running). State 4 is one no behaviour of the file has (AIGetStateCategory
   puts it in 3). */
uint32_t AIActionGoState4(uint32_t result, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(result, entity_ai, 4u);
		AIRestartTimers(entity_ai);
		result = EntityAI_state_flags(entity_ai) & ~1u;
		EntityAI_state_flags(entity_ai) = result;
	}
	return result;
}

/* The AI script's action 0x14 (table slot 0x1B1C08), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 5, one no behaviour of the file has (category 3): AIRequestState(ai, 5)
   and AIRestartTimers. */
uint32_t AIActionGoState5(uint32_t result, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(result, entity_ai, 5u);
		result = AIRestartTimers(entity_ai);
	}
	return result;
}

/* The AI script's action 0x15 (table slot 0x1B1C0C), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 10, one no behaviour of the file has (category 1, with Idle, Return and
   Pause): AIRequestState(ai, 10) and AIRestartTimers. */
uint32_t AIActionGoState10(uint32_t result, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(result, entity_ai, 0xAu);
		result = AIRestartTimers(entity_ai);
	}
	return result;
}

/* The AI script's action 0x16 (table slot 0x1B1C10), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 12, one no behaviour of the file has (category 3): AIRequestState(ai, 12)
   and AIRestartTimers. */
uint32_t AIActionGoState12(uint32_t result, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		AIRequestState(result, entity_ai, 0xCu);
		result = AIRestartTimers(entity_ai);
	}
	return result;
}

/* The AI script's action 0x17 (table slot 0x1B1C14), which no rule of aidata.spt uses: starts activity
   6, the one AIActionFollowMovementPattern starts, and when it is taken steps path_node by one if the AI
   holds a path (+0xC8), then AIRestartTimers. */
uint32_t AIActionStartMovementPatternNextNode(uint32_t result, uint32_t ai_data)
{
	uint32_t entity_ai = 0;

	entity_ai = ai_data;
	if (entity_ai != 0u)
	{
		result = AIStartActivity(entity_ai, 6u);
		if (result != 0u)
		{
			if (EntityAI_path(entity_ai) != 0u)
				EntityAI_path_node(entity_ai)++;
			result = AIRestartTimers(entity_ai);
		}
	}
	return result;
}

/* The AI script's action 0x1D (the table at 0x1B1BB8), which no rule of aidata.spt uses: sends the owner
   the parameter mode as an integer with EntityRequestMode, what the level's "AI Set Transform" action
   does. */
uint32_t AIActionSetTransform(uint32_t result, uint32_t ai, uint32_t mode)
{
	uint32_t entity_ai = 0;

	entity_ai = ai;
	if (entity_ai != 0u)
		result = EntityRequestMode(EntityAI_owner(entity_ai), x87_ftol(x87_float(mode)));
	return result;
}

/* Action 0x2C, in no rule of aidata.spt: starts activity 6 on the assigned_target and, by the parameter,
   follows it 150 ahead (1), at a random offset (2) or flies the figure its speed calls for round it (3). */
uint32_t AIActionMovementPatternByMode(uint32_t result, uint32_t ai, uint32_t mode)
{
	uint32_t assigned_target_2 = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, mode_minus_one = 0, mode_minus_two = 0;
	uint32_t entity_ai_3 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double dot = 0, t4 = 0, t5 = 0;

	entity_ai = ai;
	if (entity_ai == 0u)
		return result;
	result = EntityAI_state_flags(entity_ai);
	if ((result & 1u) != 0u || (result & 0x20000u) != 0u)
		return result;
	ObjectHandleIsAlive(EntityAI_assigned_target(entity_ai), &result, &ignored, &ignored_2);
	if (result == 0u)
		return result;
	result = AIStartActivity(entity_ai, 6u);
	if (result == 0u)
		return result;
	t1 = x87_ftol(x87_float(mode));
	mode_minus_one = t1 - 1u;
	if (t1 == 1u)
	{
		result = AIFollowAssignedTargetAtOffset(entity_ai);
		return result;
	}
	t2 = mode_minus_one;
	mode_minus_two = t2 - 1u;
	if (t2 == 1u)
		return AIFollowAssignedTargetAtRandomOffset(entity_ai);
	t3 = mode_minus_two;
	result = t3 - 1u;
	if (t3 != 1u)
		return result;
	assigned_target_2 = EntityAI_assigned_target(entity_ai);
	result = ((int32_t)assigned_target_2 >> 18) & 0x1Fu;
	if (result != 2u)
	{
		if (result != 5u)
			return result;
		entity_ai_3 = entity_ai;
		result = ObjectApplyMovementPatternFigureWorldPoint(result, entity_ai_3);
		return result;
	}
	if (assigned_target_2 != GameObjectLastHandle)
		GameObjectFromHandle(assigned_target_2, &result, &ignored, &ignored_2);
	else
		result = GameObjectLastObject;
	result += 0x14u;
	dot = Vector3DotProduct(result, result);
	t4 = 2.25e+04;
	entity_ai_3 = entity_ai;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(dot, t4, 1u);
	if (dot > t4)
	{
		result = ObjectApplyMovementPatternFigure2WorldPoint(result, entity_ai_3);
		return result;
	}
	t5 = 5625.0;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(dot, t5, 0u);
	if (!(dot > t5))
	{
		result = ObjectApplyMovementPatternFigureWorldPoint(result, entity_ai_3);
		return result;
	}
	result = ObjectApplyMovementPatternFigure1WorldPoint(result, entity_ai_3);
	return result;
}

/* The FollowMovementPattern action: starts activity 6 on the target and, by the parameter, follows it
   150 ahead (1), at a random offset (2) or, as the file asks, flies a figure round it (3): which one by
   the target's speed (over 150, over 75, slower or a player). */
uint32_t AIActionFollowMovementPattern(uint32_t esi, uint32_t edi, uint32_t ai, uint32_t entity, uint32_t mode)
{
	uint32_t entity_2 = 0, entity_ai = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, mode_minus_one = 0, mode_minus_two = 0, owner_handle = 0, result = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double dot = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = entity;
	MEM32(g_esp + 0xCu) = mode;
	entity_2 = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	entity_ai = MEM32(g_esp + 0xCu);
	owner_handle = MEM32(entity_ai + 0x44u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = entity_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = owner_handle;
	entity_handle = ObjectGetTargetHandle(MEM32(g_esp + 4u));
	entity_handle_2 = entity_handle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = entity_handle_2;
	ObjectHandleIsAlive(MEM32(g_esp), &result, &ignored, &ignored_2);
	g_esp = g_esp + 0xCu;
	if (result == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	result = MEM32(entity_ai + 4u);
	if ((result & 1u) != 0u || (result & 0x20000u) != 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 6u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = entity_ai;
	result = AIStartActivity(MEM32(g_esp), MEM32(g_esp + 4u));
	g_esp = g_esp + 8u;
	if (result == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	t1 = x87_ftol(FLOAT_AT(g_esp + 0x14u));
	mode_minus_one = t1 - 1u;
	if (t1 == 1u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_ai;
		result = AIFollowTargetAtOffset(MEM32(g_esp));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	t2 = mode_minus_one;
	mode_minus_two = t2 - 1u;
	if (t2 == 1u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_ai;
		result = AIFollowTargetAtRandomOffset(MEM32(g_esp));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	t3 = mode_minus_two;
	result = t3 - 1u;
	if (t3 != 1u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	result = ((int32_t)entity_handle_2 >> 18) & 0x1Fu;
	if (result != 2u)
	{
		if (result != 5u)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return result;
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_ai;
		result = ObjectTargetMovementPatternFigureApply(result, MEM32(g_esp));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	if (entity_handle_2 != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_handle_2;
		GameObjectFromHandle(MEM32(g_esp), &result, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		result = GameObjectLastObject;
	result += 0x14u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = result;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = result;
	dot = Vector3DotProduct(MEM32(g_esp), MEM32(g_esp + 4u));
	t4 = 2.25e+04;
	g_esp = g_esp + 8u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = entity_ai;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(dot, t4, 1u);
	if (!(dot > t4))
	{
		t5 = 5625.0;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(dot, t5, 0u);
		if (!(dot > t5))
		{
			result = ObjectTargetMovementPatternFigureApply(result, MEM32(g_esp));
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x10u;
			return result;
		}
		result = ObjectTargetMovementPatternFigure1Apply(result, MEM32(g_esp));
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x10u;
		return result;
	}
	result = ObjectTargetMovementPatternFigure2Apply(result, MEM32(g_esp));
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	return result;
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
	uint32_t ai_group_2 = 0, count_index = 0, formation_index = 0, formation_template = 0, formation_template_2 = 0, formation_template_4 = 0;

	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
		return;
	formation_index = formation - 1u;
	if (formation_index > 5u)
		return;
	switch (formation_index)
	{
	case 1:
		count_index = AIGroup_count(ai_group_2) - 2u;
		if (count_index > 8u)
			return;
		switch (count_index)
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
		count_index = AIGroup_count(ai_group_2) - 2u;
		if (count_index > 8u)
			return;
		switch (count_index)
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
	uint32_t heading;
	uint8_t gap_4[4];
	uint32_t push;    /* into EntityAI, at 0x88 */
	uint32_t at_C;
	uint32_t push_2;    /* into EntityAI, at 0x88 */
	uint8_t gap_14[52];
	uint32_t pitch;
	uint32_t member_index;
} AIGroupMemberAlignWithLeader_Locals;

/* Adds the leader's heading to the push of the member in slot index: the alignment rule of the flocking. */
void AIGroupMemberAlignWithLeader(uint32_t group, uint32_t member_index)
{
	AIGroupMemberAlignWithLeader_Locals *local = NULL;
	uint32_t ai_group = 0, alive = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, frame = 0, heading_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, push = 0, push_2 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x50u;
	frame = g_esp;
	local = (AIGroupMemberAlignWithLeader_Locals *)XBOX_PTR(frame);
	local->pitch = group;
	local->member_index = member_index;
	ai_group = local->pitch;
	if (ai_group != 0u)
	{
		entity_ai_2 = AIGroupGetMember(ai_group, local->member_index);
		entity_ai_3 = entity_ai_2;
		if (entity_ai_3 != 0u)
		{
			entity_ai_2 = AIGroupGetFirstMember(ai_group);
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
			VectorSetFromHeadingPitch(frame + 0x14u, local->heading, local->pitch);
			VectorNormalize(frame + 0x14u, &ignored_3, &ignored64);
			local->at_C = frame + 0x14u;
			push = entity_ai_3 + 0x88u;
			local->push_2 = push;
			local->push = push;
			push_2 = local->push_2;
			heading_2 = local->at_C;
			push = local->push;
			f1 = x87_round(FLOAT_AT(push_2 + 4u) + FLOAT_AT(heading_2 + 4u));
			t1 = x87_round(FLOAT_AT(push_2 + 8u) + FLOAT_AT(heading_2 + 8u));
			MEMF(push) = (float)x87_round(FLOAT_AT(push_2) + FLOAT_AT(heading_2));
			MEMF(push + 4u) = (float)f1;
			MEMF(push + 8u) = (float)t1;
		}
	}
	g_esp = g_esp + 0x50u;
}

typedef volatile struct
{
	float vector3_x;
	float vector3_y;
	float vector3_z;
	float member_position_x;
	float member_position_y;
	float member_position_z;
} AIGroupMemberKeepSpacing_Locals;

/* The flocking's spacing rule: adds to the member's push a unit vector toward point when distance is
   over 1, away from it when under. */
void AIGroupMemberKeepSpacing(uint32_t ai_group, uint32_t member_index, uint32_t distance, uint32_t point)
{
	AIGroupMemberKeepSpacing_Locals *local = NULL;
	uint32_t ai_group_2 = 0, direction = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, member_object = 0, member_position = 0, offset = 0, offset_2 = 0, offset_in = 0, offset_out = 0, owner_handle = 0, point_2 = 0, push = 0, push_in = 0;
	uint32_t distance_3 = 0, distance_2 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIGroupMemberKeepSpacing_Locals *)XBOX_PTR(frame);
	distance_2 = distance;
	ai_group_2 = ai_group;
	if (ai_group_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	member = MEM32(ai_group_2 + member_index * 4u + 8u);
	owner_handle = MEM32(member + 0x44u);
	distance_3 = distance;
	if (owner_handle != GameObjectLastHandle)
		GameObjectFromHandle(owner_handle, &member_object, &ignored, &ignored_2);
	else
		member_object = GameObjectLastObject;
	EntityCopyPosition(member_object, frame + 0xCu);
	point_2 = point;
	member_position = frame + 0xCu;
	offset = frame;
	f1 = x87_round(FLOAT_AT(point_2 + 4u) - (double)local->member_position_y);
	t1 = x87_round(FLOAT_AT(point_2 + 8u) - (double)local->member_position_z);
	local->vector3_x = (float)x87_round(FLOAT_AT(point_2) - (double)local->member_position_x);
	local->vector3_y = (float)f1;
	local->vector3_z = (float)t1;
	f0 = x87_float(distance_2);
	if (!(x87_float(distance_2) < 1.0))
	{
		offset_2 = frame;
		if (!(f0 > 1.0))
		{
			offset_in = frame;
			offset_out = offset_2;
			f1 = x87_round(FLOAT_AT(offset_in + 4u) * x87_float(0u));
			t2 = x87_round(FLOAT_AT(offset_in + 8u) * x87_float(0u));
			MEMF(offset_out) = (float)x87_round(FLOAT_AT(offset_in) * x87_float(0u));
			MEMF(offset_out + 4u) = (float)f1;
			MEMF(offset_out + 8u) = (float)t2;
		}
		else
		{
			offset_in = offset_2;
			offset_out = frame;
			f1 = x87_round(FLOAT_AT(offset_in + 4u) * x87_float(distance_3));
			t3 = x87_round(FLOAT_AT(offset_in + 8u) * x87_float(distance_3));
			MEMF(offset_out) = (float)x87_round(FLOAT_AT(offset_in) * x87_float(distance_3));
			MEMF(offset_out + 4u) = (float)f1;
			MEMF(offset_out + 8u) = (float)t3;
		}
	}
	else
	{
		stack = (float)-f0;
		offset_in = frame;
		offset_out = frame;
		f1 = x87_round(FLOAT_AT(offset_in + 4u) * stack);
		t4 = x87_round(FLOAT_AT(offset_in + 8u) * stack);
		MEMF(offset_out) = (float)x87_round(FLOAT_AT(offset_in) * stack);
		MEMF(offset_out + 4u) = (float)f1;
		MEMF(offset_out + 8u) = (float)t4;
	}
	VectorNormalize(frame, &ignored_3, &ignored64);
	push = member + 0x88u;
	push_in = push;
	direction = frame;
	f1 = x87_round(FLOAT_AT(push_in + 4u) + (double)local->vector3_y);
	t5 = x87_round(FLOAT_AT(push_in + 8u) + (double)local->vector3_z);
	MEMF(push) = (float)x87_round(FLOAT_AT(push_in) + (double)local->vector3_x);
	MEMF(push + 4u) = (float)f1;
	MEMF(push + 8u) = (float)t5;
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	float direction_x;
	float direction_y;
	float direction_z;
	float member_position_x;
	float member_position_y;
	float member_position_z;
} AIGroupMemberSteerToCentre_Locals;

/* The flocking's cohesion rule: divides the sum of the members' positions by their number and adds to
   the member's push the way there. The sum passed in is divided again at each call, so later followers
   aim nearer the origin. */
void AIGroupMemberSteerToCentre(uint32_t ai_group, uint32_t member_index, uint32_t centre)
{
	AIGroupMemberSteerToCentre_Locals *local = NULL;
	uint32_t ai_group_2 = 0, centre_2 = 0, centre_3 = 0, centre_point = 0, direction = 0, direction_2 = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member_position = 0, owner = 0, push = 0, push_in = 0;
	uint32_t centre_4 = 0;
	float stack = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (AIGroupMemberSteerToCentre_Locals *)XBOX_PTR(frame);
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
	centre_point = centre_4;
	member_position = frame + 0xCu;
	direction = frame;
	f1 = x87_round(FLOAT_AT(centre_point + 4u) - (double)local->member_position_y);
	t2 = x87_round(FLOAT_AT(centre_point + 8u) - (double)local->member_position_z);
	local->direction_x = (float)x87_round(FLOAT_AT(centre_point) - (double)local->member_position_x);
	local->direction_y = (float)f1;
	local->direction_z = (float)t2;
	VectorNormalize(frame, &ignored_3, &ignored64);
	push = entity_ai_2 + 0x88u;
	push_in = push;
	direction_2 = frame;
	f1 = x87_round(FLOAT_AT(push_in + 4u) + (double)local->direction_y);
	t3 = x87_round(FLOAT_AT(push_in + 8u) + (double)local->direction_z);
	MEMF(push) = (float)x87_round(FLOAT_AT(push_in) + (double)local->direction_x);
	MEMF(push + 4u) = (float)f1;
	MEMF(push + 8u) = (float)t3;
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	uint32_t heading;
	uint32_t pitch;
	uint8_t gap_8[4];
	uint32_t at_C;
	float at_10[3];
	uint32_t at_1C;
	union { uint32_t u; float f; } at_20;
} AIGroupPlaceInFormation_Locals;

/* Gives the member in slot its place in a formation: the template's offset for that place, scaled by
   twice the member's radius, goes in its destination as the offset it keeps from the leader. */
uint32_t AIGroupPlaceInFormation(uint32_t result, uint32_t ai_group, uint32_t member_index, uint32_t slot, uint32_t formation)
{
	AIGroupPlaceInFormation_Locals *local = NULL;
	uint32_t ai_group_2 = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_ai = 0, frame = 0, heading = 0, heading_out = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, offset = 0, offset_out = 0, owner = 0, slot_offset = 0;
	uint32_t slot_2 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA8u;
	frame = g_esp;
	local = (AIGroupPlaceInFormation_Locals *)XBOX_PTR(frame);
	slot_2 = slot;
	ai_group_2 = ai_group;
	if (ai_group_2 != 0u)
	{
		result = AIGroupGetMember(ai_group_2, member_index);
		entity_ai = result;
		if (entity_ai != 0u)
		{
			result = AIGroupGetFirstMember(ai_group_2);
			if (result == 0u)
			{
				g_esp = g_esp + 0xA8u;
				return result;
			}
			owner = EntityAI_owner(result);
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
			VectorSetFromHeadingPitch(frame + 0x24u, local->heading, local->pitch);
			VectorNormalize(frame + 0x24u, &ignored_3, &ignored64);
			local->at_1C = 0xBF800000u;
			local->at_20.u = frame + 0x24u;
			local->at_C = frame + 0x24u;
			heading = local->at_20.u;
			heading_out = local->at_C;
			f1 = x87_round(FLOAT_AT(heading + 4u) * x87_float(local->at_1C));
			t1 = x87_round(FLOAT_AT(heading + 8u) * x87_float(local->at_1C));
			MEMF(heading_out) = (float)x87_round(FLOAT_AT(heading) * x87_float(local->at_1C));
			MEMF(heading_out + 4u) = (float)f1;
			MEMF(heading_out + 8u) = (float)t1;
			slot_offset = (slot_2 * 3u) << 2;
			local->at_10[0] = (float)FLOAT_AT(frame + 0x30u + slot_offset);
			local->at_1C = frame + 0x10u;
			local->at_10[1] = (float)FLOAT_AT(frame + 0x34u + slot_offset);
			local->at_10[2] = (float)FLOAT_AT(frame + 0x38u + slot_offset);
			f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_3)));
			local->at_C = frame + 0x10u;
			local->at_20.f = (float)x87_round(f0 + f0);
			offset = local->at_1C;
			offset_out = local->at_C;
			f1 = x87_round(FLOAT_AT(offset + 4u) * x87_float(local->at_20.u));
			t2 = x87_round(FLOAT_AT(offset + 8u) * x87_float(local->at_20.u));
			MEMF(offset_out) = (float)x87_round(FLOAT_AT(offset) * x87_float(local->at_20.u));
			MEMF(offset_out + 4u) = (float)f1;
			MEMF(offset_out + 8u) = (float)t2;
			EntityAI_destination(entity_ai)[0] = local->at_10[0];
			EntityAI_destination(entity_ai)[1] = local->at_10[1];
			EntityAI_destination(entity_ai)[2] = local->at_10[2];
			result = EntityAI_state_flags(entity_ai) & ~0x10u;
			EntityAI_state_flags(entity_ai) = result;
		}
	}
	g_esp = g_esp + 0xA8u;
	return result;
}

/* The kind 2 callback of AIGroupSetFormation: places the child of the slot in the wedge, the followers
   back and out on both sides of the leader. */
uint32_t AIGroupPlaceWedge(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t result = 0;

	result = slot;
	if ((int32_t)result >= 0 && (int32_t)result < 0xA)
	{
		slot = result;
		result = member_index;
		result = AIGroupPlaceInFormation(result, ai_group, result, slot, 2u);
	}
	return result;
}

/* The kind 3 callback of AIGroupSetFormation: places the child of the slot in a single file behind the
   leader, 3 units apart. */
uint32_t AIGroupPlaceColumn(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t result = 0;

	result = slot;
	if ((int32_t)result >= 0 && (int32_t)result < 0xA)
	{
		slot = result;
		result = member_index;
		result = AIGroupPlaceInFormation(result, ai_group, result, slot, 3u);
	}
	return result;
}

/* The kind 4 callback of AIGroupSetFormation: places the child of the slot in two files side by side
   behind the leader. */
uint32_t AIGroupPlaceBlock(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t result = 0;

	result = slot;
	if ((int32_t)result >= 0 && (int32_t)result < 0xA)
	{
		slot = result;
		result = member_index;
		result = AIGroupPlaceInFormation(result, ai_group, result, slot, 4u);
	}
	return result;
}

/* The kind 6 callback of AIGroupSetFormation: places the child of the slot in a wedge ahead of the
   leader, the followers out and in front on both sides. */
uint32_t AIGroupPlaceInvertedWedge(uint32_t ai_group, uint32_t member_index, uint32_t slot)
{
	uint32_t result = 0;

	result = slot;
	if ((int32_t)result >= 0 && (int32_t)result < 0xA)
	{
		slot = result;
		result = member_index;
		result = AIGroupPlaceInFormation(result, ai_group, result, slot, 6u);
	}
	return result;
}

typedef volatile struct
{
	uint32_t centre[3];
	uint32_t vector3_x;
	uint32_t vector3_y;
	uint32_t vector3_z;
	uint32_t point_x;
	uint32_t position_y;
	uint32_t position_z;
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
	uint32_t ai_group = 0, destination = 0, distance = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_ai_3 = 0, frame = 0, i = 0, i_2 = 0, ignored = 0, ignored_3 = 0, leader_handle = 0, leader_object = 0, leader_position = 0, member_count = 0, member_position = 0, nearest_index = 0, nearest_position = 0, owner = 0, position = 0, position_x = 0, position_y = 0, position_z = 0, push = 0, push_2 = 0, push_3 = 0, push_in = 0, push_out = 0, sum = 0, sum_out = 0;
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
	local->centre[0] = 0u;
	local->centre[1] = 0u;
	local->centre[2] = 0u;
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
			sum = local->at_34[1];
			position = local->at_34[3];
			sum_out = local->at_34[2];
			f1 = x87_round(FLOAT_AT(sum + 4u) + FLOAT_AT(position + 4u));
			t1 = x87_round(FLOAT_AT(sum + 8u) + FLOAT_AT(position + 8u));
			MEMF(sum_out) = (float)x87_round(FLOAT_AT(sum) + FLOAT_AT(position));
			MEMF(sum_out + 4u) = (float)f1;
			MEMF(sum_out + 8u) = (float)t1;
		}
		i++;
	} while ((int32_t)i < 0x26);
	member_count = MEM32(ai_group + 0x5Cu);
	i_2 = 1u;
	local->at_34[3] = 1u;
	if ((int32_t)member_count <= 1)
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
			nearest_index = AIGroupFindNearestMember(ai_group, i_2);
			if ((int32_t)nearest_index < 0 || (int32_t)nearest_index >= 0x26)
			{
				position_x = local->vector3_x;
				position_y = local->vector3_y;
				position_z = local->vector3_z;
				local->at_34[2] = 0x3F800000u;
				local->point_x = position_x;
				local->position_y = position_y;
				local->position_z = position_z;
			}
			else
			{
				entity_ai = AIGroupGetMember(ai_group, nearest_index);
				owner = EntityAI_owner(entity_ai);
				if (owner != GameObjectLastHandle)
					GameObjectFromHandle(owner, &entity, &ignored, &ignored_3);
				else
					entity = GameObjectLastObject;
				EntityCopyPosition(entity, frame + 0x18u);
				local->at_34[1] = frame + 0xCu;
				local->at_34[0] = frame + 0x18u;
				nearest_position = local->at_34[0];
				member_position = local->at_34[1];
				f0 = x87_round(FLOAT_AT(nearest_position) - FLOAT_AT(member_position));
				f1 = x87_round(FLOAT_AT(nearest_position + 4u) - FLOAT_AT(member_position + 4u));
				f2 = x87_round(FLOAT_AT(nearest_position + 8u) - FLOAT_AT(member_position + 8u));
				local->at_30.f = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
				i_2 = local->at_34[3];
				local->at_34[2] = local->at_30.u;
			}
			distance = local->at_34[2];
			push = entity_ai_2 + 0x88u;
			MEM32(push) = 0u;
			EntityAI_push(entity_ai_2)[1] = 0.0f;
			EntityAI_push(entity_ai_2)[2] = 0.0f;
			AIGroupMemberKeepSpacing(group_2, i_2, distance, frame + 0x18u);
			AIGroupMemberAlignWithLeader(group_2, i_2);
			AIGroupMemberSteerToCentre(group_2, i_2, frame);
			local->at_34[0] = push;
			push_in = local->at_34[0];
			t2 = x87_round(FLOAT_AT(push_in + 8u) * FLOAT_AT(push_in + 8u));
			f0 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(push_in + 4u) * FLOAT_AT(push_in + 4u)) + x87_round(FLOAT_AT(push_in) * FLOAT_AT(push_in))));
			if (!(0.0f >= f0))
			{
				f0 = x87_round(sqrt(f0));
				f1 = x87_round(1.0 / f0);
				f3 = f1;
				t3 = x87_round(FLOAT_AT(push_in + 8u) * f3);
				t4 = x87_round(FLOAT_AT(push_in + 4u) * f1);
				t5 = x87_round(f3 * FLOAT_AT(push_in));
				MEMF(push_in + 8u) = (float)t3;
				MEMF(push_in + 4u) = (float)t4;
				MEMF(push_in) = (float)t5;
				local->at_24.f = (float)f0;
			}
			else
				local->at_24.f = (float)f0;
			leader_handle = MEM32(local->entity_ai + 0x44u);
			if (leader_handle != GameObjectLastHandle)
				GameObjectFromHandle(leader_handle, &leader_object, &ignored, &ignored_3);
			else
				leader_object = GameObjectLastObject;
			EntityCopyPosition(leader_object, frame + 0x18u);
			local->at_28 = 0x42C80000u;
			local->at_34[1] = push;
			local->at_34[0] = push;
			push_2 = local->at_34[1];
			push_out = local->at_34[0];
			f1 = x87_round(FLOAT_AT(push_2 + 4u) * x87_float(local->at_28));
			t6 = x87_round(FLOAT_AT(push_2 + 8u) * x87_float(local->at_28));
			MEMF(push_out) = (float)x87_round(FLOAT_AT(push_2) * x87_float(local->at_28));
			MEMF(push_out + 4u) = (float)f1;
			MEMF(push_out + 8u) = (float)t6;
			EntityAI_push(entity_ai_2)[1] = 0.0f;
			local->at_34[1] = push;
			local->at_24.u = frame + 0x18u;
			local->at_34[0] = entity_ai_2 + 0x58u;
			leader_position = local->at_24.u;
			push_3 = local->at_34[1];
			destination = local->at_34[0];
			f1 = x87_round(FLOAT_AT(leader_position + 4u) + FLOAT_AT(push_3 + 4u));
			t7 = x87_round(FLOAT_AT(leader_position + 8u) + FLOAT_AT(push_3 + 8u));
			MEMF(destination) = (float)x87_round(FLOAT_AT(leader_position) + FLOAT_AT(push_3));
			MEMF(destination + 4u) = (float)f1;
			MEMF(destination + 8u) = (float)t7;
			ai_group = group_2;
			i_2 = local->at_34[3];
			EntityAI_state_flags(entity_ai_2) &= ~0x10u;
		}
		member_count = MEM32(ai_group + 0x5Cu);
		i_2++;
		local->at_34[3] = i_2;
	} while ((int32_t)i_2 < (int32_t)member_count);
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
	uint32_t contains = 0, entity_2 = 0, entity_ai = 0, handle_ptr = 0, i = 0, member_count = 0, member_handle = 0, target = 0, target_handle_2 = 0;

	entity_2 = entity;
	target_handle_2 = target_handle;
	contains = 0u;
	entity_ai = EntityGetAI(entity_2);
	if (entity_ai == 0u)
	{
		if (Entity_lock_on(entity_2) == 0u)
			return 0u;
		target = Entity_lock_targets(entity_2)[0];
	}
	else
		target = EntityAI_target(entity_ai);
	if (target == 0u)
		return 0u;
	if ((target_handle_2 & 0x7C0000u) != 0x2C0000u || (target_handle_2 & 0x3F800u) != 0x7800u)
	{
		if (target == target_handle_2 && target_handle_2 != 0u)
			contains = 1u;
		return contains;
	}
	handle_ptr = NodeGetOwnPart(target_handle_2);
	member_count = MEM32(handle_ptr + 0x350u);
	i = 0u;
	if ((int32_t)member_count <= 0)
		return contains;
	handle_ptr += 0x18u;
	for (;;)
	{
		if (MEM32(handle_ptr + 0x194u) != 0u)
		{
			member_handle = MEM32(handle_ptr);
			if (member_handle != 0u && target == member_handle)
				break;
		}
		i++;
		handle_ptr += 4u;
		if ((int32_t)member_count <= (int32_t)i)
			return contains;
	}
	contains = 1u;
	return contains;
}

/* For OnAITargetTrigger and HasLOSTrigger: turns a PlayerStandInEntityNode in either of the trigger's
   two handles into its player's entity (0 when there is none). */
void AITargetTriggerResolveTargetHandles(uint32_t object)
{
	uint32_t zero = 0;
	uint32_t carried = 0, carried_object = 0, family = 0, ignored = 0, ignored_2 = 0, target = 0, watched = 0;

	watched = OnAITargetTrigger_watched(object);
	if ((watched & 0x7C0000u) == 0x2C0000u && (watched & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(watched, &carried_object, &ignored);
		family = ((int32_t)carried_object >> 18) & 0x1Fu;
		if (family != 1u)
		{
			zero = family - 2u == 0u;
			OnAITargetTrigger_watched(object) = ((zero == 0u) - 1u) & carried_object;
		}
		else
		{
			if (carried_object != GameObjectLastHandle)
				GameObjectFromHandle(carried_object, &carried, &ignored, &ignored_2);
			else
				carried = GameObjectLastObject;
			if (carried == 0u)
			{
				OnAITargetTrigger_watched(object) = 0u;
				return;
			}
			OnAITargetTrigger_watched(object) = MEM32(carried + 0x44u);
		}
	}
	target = OnAITargetTrigger_target(object);
	if ((target & 0x7C0000u) != 0x2C0000u || (target & 0x3F800u) != 0x800u)
		return;
	PlayerStandInEntityNodeGetObject(target, &carried_object, &ignored);
	family = ((int32_t)carried_object >> 18) & 0x1Fu;
	if (family != 1u)
	{
		zero = family - 2u == 0u;
		OnAITargetTrigger_target(object) = ((zero == 0u) - 1u) & carried_object;
		return;
	}
	if (carried_object != GameObjectLastHandle)
		GameObjectFromHandle(carried_object, &carried, &ignored, &ignored_2);
	else
		carried = GameObjectLastObject;
	if (carried == 0u)
	{
		OnAITargetTrigger_target(object) = 0u;
		return;
	}
	OnAITargetTrigger_target(object) = MEM32(carried + 0x44u);
}

/* Evaluates an OnAITargetTrigger: true while the watched entity, or a member of the watched spawn group,
   targets the trigger's target or, when target_type is set, anything of that type. */
void AITargetTriggerEvaluate(uint32_t object, uint32_t data)
{
	uint32_t contains = 0, contains_2 = 0, entity_2 = 0, entity_4 = 0, entity_ai = 0, family = 0, handle_ptr = 0, ignored = 0, ignored_2 = 0, index = 0, member = 0, member_handle = 0, member_target = 0, on_ai_target_trigger = 0, own_part = 0, target = 0, target_2 = 0, watched = 0;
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
	family = ((int32_t)watched >> 18) & 0x1Fu;
	if (family != 2u)
	{
		if (family != 0xBu || (watched & 0x3F800u) != 0x7800u)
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
		handle_ptr = own_part + 0x18u;
		do
		{
			if (MEM32(handle_ptr + 0x194u) == 0u)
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
				member_handle = MEM32(handle_ptr);
				if (member_handle == 0u)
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
					if (member_handle != GameObjectLastHandle)
					{
						GameObjectFromHandle(member_handle, &object, &ignored, &ignored_2);
						member = object;
					}
					else
						member = GameObjectLastObject;
					if (member == 0u || MEM32(member + 0x1A0u) == 0u)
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
							entity_ai = EntityGetAI(member);
							if (entity_ai == 0u)
								member_target = MEM32(member + 0x1A8u);
							else
								member_target = EntityAI_target(entity_ai);
							if (member_target != 0u && (((int32_t)member_target >> 11) & 0x7Fu) == (uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger))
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
							contains_2 = AITargetTriggerContainsEntity(target, member);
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
			handle_ptr += 4u;
			index = stack + 1u;
			stack = index;
		} while ((int32_t)index < (int32_t)MEM32(own_part_2 + 0x350u));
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
		target_2 = Entity_lock_targets(entity_4)[0];
	}
	else
		target_2 = EntityAI_target(entity_ai);
	if (target_2 == contains || (((int32_t)target_2 >> 11) & 0x7Fu) != (uint32_t)OnAITargetTrigger_target_type(on_ai_target_trigger))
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
