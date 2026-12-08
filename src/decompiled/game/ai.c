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

/* Resolves two handles to objects with GameObjectFromHandle and passes them with the pair to
   ObjectPairIsVisible, returning zero when either handle or object is null. */
void ObjectPairIsVisibleByHandle(uint32_t handle_a, uint32_t object_a, uint32_t handle_b, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t ebx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_b = 0, remaining_ms = 0;

	ebx = object_a;
	if (ebx == 0u || handle_a == 0u)
	{
		*p_eax = 0u;
		return;
	}
	esi = handle_b;
	if (esi == 0u)
	{
		*p_eax = 1u;
		return;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
	}
	else
		*p_eax = GameObjectLastObject;
	if (*p_eax == 0u)
	{
		*p_eax = 0u;
		return;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
	}
	else
		*p_eax = GameObjectLastObject;
	remaining_ms = 0u;
	object_b = *p_eax;
	handle_b = esi;
	object_a = ebx;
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

/* Initializes the entity table at 0x2AEB60 with EntityAIPoolReset and calls DoNothing. */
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
	uint32_t ai_number = 0, eax = 0, ignored = 0, pool = 0;

	ai_number = index;
	pool = EntityAIs_VA;
	EntityAIPoolGet(pool, ai_number, &eax, &ignored);
	return eax;
}

/* Resolves the object owning handle at +0x44 and the given handle to game objects and checks a flag pair
   between them with ObjectPairIsVisible. */
void AICanSeeObject(uint32_t ai, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, edi = 0, handle = 0, handle_b = 0, ignored = 0, ignored_2 = 0, object_a = 0, object_b = 0, remaining_ms = 0;
	uint32_t saved_ai = 0;

	saved_ai = ai;
	ebx = target_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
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
	handle_b = ebx;
	object_a = eax;
	*p_eax = eax;
	ObjectPairIsVisible(object_a, handle_b, object_b, remaining_ms, p_eax, p_ebp);
}

/* Each frame: rebuilds the target list when asked and walks the 38 EntityAIs, releasing any whose entity
   (the handle at +0x44) is gone and counting the entities whose side (+0x184) is -1. */
uint32_t EntityAIPoolUpdate(void)
{
	uint32_t ai_number = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pool = 0, slot = 0;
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
		EntityAIPoolGet(pool, ai_number, &eax, &ignored_3);
		esi = eax;
		eax = EntityAI_pool_index(esi);
		if (eax != ebp)
		{
			eax = EntityAI_owner(esi);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				ebx = eax;
			}
			else
				ebx = GameObjectLastObject;
			handle = EntityAI_owner(esi);
			x86_call(ObjectHandleIsAlive, 0x0001E9F0u, 1, handle);
			eax = g_eax;
			ignored_3 = g_ecx;
			ignored_2 = g_edx;
			if (eax == 0u || ebx == 0u)
			{
				slot = edi;
				pool = EntityAIs_VA;
				eax = EntityAIPoolReleaseByIndex(pool, slot);
				edi--;
			}
			else if ((uint32_t)Entity_side(ebx) == ebp)
				AIEnemyTeamCount = AIEnemyTeamCount + 1u;
		}
		edi++;
	} while ((int32_t)edi < 0x26);
	return eax;
}

/* When the object's field at 0x288 is set, resolves the handle in its field at 0x44
   (GameObjectLastObject when it is GameObjectLastHandle, otherwise GameObjectFromHandle) and calls the
   handler at 0x288 with the object and the resolved object. */
void AICallResetBehaviour(uint32_t ai)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = ai;
	if (esi == 0u || EntityAI_reset_behaviour(esi) == 0u)
		return;
	eax = EntityAI_owner(esi);
	if (eax == GameObjectLastHandle)
	{
		arg1 = GameObjectLastObject;
		arg0 = esi;
		x86_icall(EntityAI_reset_behaviour(esi), 0x0001EAA5u, 0x0001EAABu, 2, arg0, arg1);
		return;
	}
	handle = eax;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	arg1 = eax;
	arg0 = esi;
	x86_icall(EntityAI_reset_behaviour(esi), 0x0001EABBu, 0x0001EAC1u, 2, arg0, arg1);
}

/* Not a function: the return of AICallResetBehaviour, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
uint32_t AICallResetBehaviourReturn(uint32_t eax)
{
	return eax;
}

/* When both objects are non-null and the first has a handler at 0x294, calls that handler with the first
   object, the second object and event. */
uint32_t AIDeliverEvent(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t arg0 = 0, arg1 = 0, ecx = 0, edx = 0;

	ecx = ai;
	if (ecx != 0u)
	{
		edx = entity;
		if (edx != 0u)
		{
			eax = EntityAI_on_event(ecx);
			if (eax != 0u)
			{
				arg1 = edx;
				arg0 = ecx;
				eax = x86_icall(eax, 0x0001EB22u, 0x0001EB24u, 3, arg0, arg1, event);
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
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, edi = 0, esi = 0, rule = 0, slot = 0;
	uint32_t saved_ai = 0;

	saved_ai = ai;
	if (ai == 0u)
	{
		eax = 0u;
		return eax;
	}
	edi = ai_rule;
	if (edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	ebp = entity;
	if (ebp == 0u)
	{
		eax = 0u;
		return eax;
	}
	ebx = 0u;
	if (AIRule_condition_count(edi) <= 0)
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	do
	{
		slot = eax;
		rule = edi;
		eax = AIRuleGetCondition(rule, slot);
		esi = eax;
		if (esi != 0u)
		{
			arg2 = AICondition_parameter_BITS(esi);
			arg1 = ebp;
			arg0 = saved_ai;
			eax = x86_icall(AICondition_function(esi), 0x0001EB71u, 0x0001EB74u, 3, arg0, arg1, arg2);
			if (eax != AICondition_expected(esi))
			{
				eax = 0u;
				return eax;
			}
		}
		ebx++;
		eax = (int16_t)ebx;
	} while ((int32_t)eax < AIRule_condition_count(edi));
	eax = 1u;
	return eax;
}

/* Queues for the AI ai's owner an event of kind 6 with the entity's position, the state state_number and
   the rule's place rule_index, due delay_ms ms after the time at 0x1E5788 plus 100, 50 or 10 ms by the
   AI's +0x50 (0, 1, 2): EntryPoolAllocInitializedEntry and TimedEventQueue. */
uint32_t AIScheduleRule(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t state_number, uint32_t rule_index, uint32_t delay_ms)
{
	uint32_t arg2 = 0, arg6 = 0, data = 0, due_time = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, kind = 0, point = 0, pool_entry = 0, position = 0, row = 0, row_2 = 0, rule = 0, sender = 0, target = 0, value = 0;
	uint32_t stack_1FFFF0 = 0, saved_rule_index = 0, saved_state_number = 0;

	g_esp = g_esp - 0x34u;
	saved_state_number = state_number;
	saved_rule_index = rule_index;
	stack_1FFFF0 = delay_ms;
	esi = ai;
	if (esi != 0u)
	{
		edi = entity;
		if (edi == 0u)
		{
			g_esp = g_esp + 0x34u;
			return eax;
		}
		pool_entry = g_esp;
		EntryPoolClearEntry(pool_entry);
		ecx = MEM32(edi + 8u);
		edx = MEM32(edi + 0xCu);
		MEM32(g_esp + 0xCu) = MEM32(edi + 0x10u);
		eax_2 = MEM32(esi + 0x50u);
		MEM32(g_esp + 4u) = ecx;
		ecx = saved_state_number;
		MEM32(g_esp + 8u) = edx;
		edx = saved_rule_index;
		MEM32(g_esp + 0x10u) = 4u;
		MEM32(g_esp + 0x14u) = ecx;
		MEM32(g_esp) = 6u;
		MEM32(g_esp + 0x18u) = edx;
		if (eax_2 <= 4u)
		{
			switch (eax_2)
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
				row = MEM32(esi + 0x4Cu);
				arg6 = MEM32(g_esp + 0x28u);
				point = g_esp + 0x1Cu;
				rule = edx;
				value = ecx;
				arg2 = 4u;
				position = g_esp + 4u;
				kind = 6u;
				eax_2 = EntryPoolAllocInitializedEntry(kind, position, arg2, value, rule, point, arg6, row);
				ecx = MEM32(esi + 0x44u);
				row_2 = MEM32(esi + 0x4Cu);
				due_time = edi;
				target = ecx;
				sender = ecx;
				data = eax_2;
				eax = TimedEventQueue(data, sender, target, due_time, row_2);
				g_esp = g_esp + 0x34u;
				return eax;
			}
			stack_1FFFF0 = eax_2;
		}
		edi = stack_1FFFF0 + TimedEventsTime;
		row = MEM32(esi + 0x4Cu);
		arg6 = MEM32(g_esp + 0x28u);
		point = g_esp + 0x1Cu;
		rule = edx;
		value = ecx;
		arg2 = 4u;
		position = g_esp + 4u;
		kind = 6u;
		eax_2 = EntryPoolAllocInitializedEntry(kind, position, arg2, value, rule, point, arg6, row);
		ecx = MEM32(esi + 0x44u);
		row_2 = MEM32(esi + 0x4Cu);
		due_time = edi;
		target = ecx;
		sender = ecx;
		data = eax_2;
		eax = TimedEventQueue(data, sender, target, due_time, row_2);
		g_esp = g_esp + 0x34u;
		return eax;
	}
	g_esp = g_esp + 0x34u;
	return eax;
}

/* Unless bit 8 of the AI's +0 is set, drops the owner's pending events of kind 8
   (TimedEventRemoveMatching) and queues one with the state the AI is in (AIGetState), due delay_ms ms
   from vcGameTime plus the same 100, 50 or 10 ms: the event AIOnEvent answers with
   GameObjectUpdateTarget. */
uint32_t AIScheduleStateStart(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t delay_ms)
{
	uint32_t arg2 = 0, arg6 = 0, data = 0, due_time = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, kind = 0, kind_2 = 0, object_handle = 0, point = 0, pool_entry = 0, position = 0, row = 0, row_2 = 0, row_3 = 0, rule = 0, sender = 0, target = 0, value = 0;
	uint32_t stack_1FFFF8 = 0;

	g_esp = g_esp - 0x34u;
	stack_1FFFF8 = delay_ms;
	esi = ai;
	if (esi != 0u)
	{
		eax = MEM32(esi);
		if (((eax >> 8) & 1u) == 0u)
		{
			edi = entity;
			if (edi == 0u)
			{
				g_esp = g_esp + 0x34u;
				return eax;
			}
			pool_entry = g_esp;
			EntryPoolClearEntry(pool_entry);
			edx = MEM32(edi + 0xCu);
			eax_2 = MEM32(edi + 0x10u);
			ai = esi;
			MEM32(g_esp + 4u) = MEM32(edi + 8u);
			MEM32(g_esp + 8u) = edx;
			MEM32(g_esp + 0xCu) = eax_2;
			MEM32(g_esp + 0x10u) = 4u;
			eax_2 = AIGetState(ai);
			MEM32(g_esp + 0x14u) = eax_2;
			eax_2 = MEM32(esi + 0x50u);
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
			row = MEM32(esi + 0x4Cu);
			object_handle = MEM32(esi + 0x44u);
			TimedEventRemoveMatching(eax_2, object_handle, row, arg2, kind_2);
			row_2 = MEM32(esi + 0x4Cu);
			arg6 = MEM32(g_esp + 0x28u);
			point = g_esp + 0x1Cu;
			rule = MEM32(g_esp + 0x18u);
			value = MEM32(g_esp + 0x14u);
			arg2 = MEM32(g_esp + 0x10u);
			position = g_esp + 4u;
			kind = MEM32(g_esp);
			eax_2 = EntryPoolAllocInitializedEntry(kind, position, arg2, value, rule, point, arg6, row_2);
			ecx = MEM32(esi + 0x44u);
			row_3 = MEM32(esi + 0x4Cu);
			due_time = edi;
			target = ecx;
			sender = ecx;
			data = eax_2;
			eax = TimedEventQueue(data, sender, target, due_time, row_3);
		}
	}
	g_esp = g_esp + 0x34u;
	return eax;
}

/* Destroys all movement pattern figure nodes by calling MovementPatternFigureNodesDestroy and returning
   its result. */
uint32_t MovementPatternFigureNodesDestroyAll(void)
{
	return MovementPatternFigureNodesDestroy();
}

/* Builds the direction vector between the two object positions at arg0 and arg1, normalizes it, calls
   VectorNormalize and SceneHitTreeRaycast, and returns 1 when the raycast hits nothing. */
void SceneRaycastIsClear(uint32_t start, uint32_t end, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, filter = 0, hit = 0, ignored = 0, ignored_2 = 0, ray = 0, vector = 0;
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
	ebx = end;
	ecx = stack;
	eax = stack_4C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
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

/* Sets up the AI ai of the entity owner when the level starts: takes a behaviour instance
   (AIBehaviourInstanceAllocate), installs its functions by its kind, sends the owner its transform
   (EntityRequestMode) and 0x3EE, asks for Idle (AIRequestState 1) and changes to it at once, keeps the
   entity's position as its origin, resolves its +0x70 and sends 0x3EF. */
void AIInitialize(uint32_t ai, uint32_t owner)
{
	uint32_t arg0 = 0, arg1 = 0, data = 0, data_size = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, mode = 0, next_state = 0, object_handle = 0, receiver = 0, sender = 0;
	uint32_t saved_esi = 0;
	uint32_t t1 = 0;

	esi = ai;
	ebx = 0u;
	if (esi != 0u)
	{
		edi = owner;
		if (edi == ebx)
			return;
		t1 = EntityAI_behaviour_instance(esi);
		EntityAI_push_BITS(esi)[0] = ebx;
		EntityAI_push_BITS(esi)[1] = ebx;
		EntityAI_push_BITS(esi)[2] = ebx;
		if (t1 == 0xFFFFFFFFu)
		{
			ai = esi;
			AIBehaviourInstanceAllocate(ai);
		}
		if (EntityAI_group(esi) == ebx)
		{
			ai = esi;
			AIGroupCreate(ai);
		}
		saved_esi = esi;
		if ((uint32_t)EntityAI_kind(esi) == 2u)
		{
			ai = saved_esi;
			AIObjectInstallHandlers(ai);
		}
		else
		{
			ai = saved_esi;
			AIInstallFunctions(ai);
		}
		ai = esi;
		AICallResetBehaviour(ai);
		eax = EntityAI_choose_weapon(esi);
		if (eax != ebx)
		{
			arg1 = edi;
			arg0 = esi;
			x86_icall(eax, 0x0001F2AFu, 0x0001F2B1u, 2, arg0, arg1);
		}
		mode = EntityAI_transform(esi);
		entity = EntityAI_owner(esi);
		EntityRequestMode(entity, mode, &ignored, &esi);
		mode = MEM32(esi + 0x2A0u);
		object_handle = MEM32(esi + 0x44u);
		esi = GameObjectSendSetMode(esi, object_handle, mode);
		ai = esi;
		eax = TypeIndexGet(ai);
		ai = esi;
		MEM32(esi + 0x34u) = eax;
		AISetAimScatterFromSkill(ai);
		eax = MEM32(esi + 0x44u);
		data_size = ebx;
		data = ebx;
		receiver = eax;
		sender = eax;
		message_id = 0x3EEu;
		MEM32(esi + 0x50u) = ebx;
		x86_call(GameObjectSendMessage, 0x0001F2F7u, 5, message_id, sender, receiver, data, data_size);
		next_state = 1u;
		ai = esi;
		AIRequestState(eax, ai, next_state);
		if ((MEM32(esi + 4u) & 0x200000u) != 0u)
		{
			eax = MEM32(esi + 0x28Cu);
			if (eax != ebx)
			{
				arg1 = edi;
				arg0 = esi;
				x86_icall(eax, 0x0001F318u, 0x0001F31Au, 2, arg0, arg1);
			}
		}
		MEM32(esi + 0xA8u) = Entity_position_BITS(edi)[0];
		MEM32(esi + 0xACu) = Entity_position_BITS(edi)[1];
		MEM32(esi + 0xB0u) = Entity_position_BITS(edi)[2];
		eax = MEM32(esi + 0x70u);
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
						MEM32(esi + 0x70u) = ebx;
					else
						MEM32(esi + 0x70u) = MEM32(eax + 0x40u);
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
					MEM32(esi + 0x70u) = ebx;
				else
					MEM32(esi + 0x70u) = MEM32(eax + 0x44u);
			}
			if ((MEM8(esi + 8u) & 4u) != 0u)
			{
				entity_2 = edi;
				ai = esi;
				AITakeAssignedTarget(ai, entity_2);
			}
		}
		eax = MEM32(esi);
		if ((eax & 8u) != 0u)
			MEM32(esi) = eax | 0x10u;
		ai = esi;
		EntitySetTargetFromObjectHandle(ai);
		eax = MEM32(esi + 0x44u);
		data_size = ebx;
		data = ebx;
		receiver = eax;
		sender = eax;
		message_id = 0x3EFu;
		x86_call(GameObjectSendMessage, 0x0001F3CFu, 5, message_id, sender, receiver, data, data_size);
		eax = MEM32(esi + 0x24u);
		edi = MEM32(esi + 4u) & ~0x100000u;
		MEM32(esi + 4u) = edi;
		ecx = edi;
		if ((int32_t)eax < 0x3E8)
			eax = 0x3E8u;
		MEM32(esi + 0x2F8u) = eax;
		if (MEM32(esi + 0xC8u) == ebx)
			MEM32(esi + 4u) = ecx & ~0x21F00u;
	}
}

/* Runs rule number rule_index of the state the AI ai of entity entity is in (its behaviour instance's
   current): when the AI is awake (+0x50 not 0, bit 0 of +0 set, its +0x20 in the mask at 0x2B5D68),
   calls the rule's action with its parameter if every condition holds (AIRuleConditionsHold), and queues
   the rule again after its period, 5 at least, times 33 ms (AIScheduleRule). */
uint32_t AIRunRule(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t rule_index)
{
	uint32_t ai_rule = 0, arg0 = 0, arg1 = 0, arg2 = 0, delay_ms = 0, eax_2 = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, index = 0, rule_index_2 = 0, state = 0, state_number = 0;
	uint32_t saved_rule_index = 0;

	saved_rule_index = rule_index;
	edi = ai;
	if (edi != 0u)
	{
		ebp = entity;
		if (ebp != 0u)
		{
			eax = EntityAI_detail(edi);
			if (eax != 0u && (MEM8(EntityAI_flags_VA(edi)) & 1u) != 0u)
			{
				eax = AIChannelMask;
				if ((EntityAI_channels(edi) & eax) != 0u)
				{
					ai = edi;
					eax = AIGetBehaviourInstance(ai);
					ebx = eax;
					if (ebx != 0u)
					{
						index = saved_rule_index;
						state = AIBehaviour_current(ebx);
						eax = AIStateGetRule(state, index);
						esi = eax;
						if (esi == 0u)
							return eax;
						ai_rule = esi;
						entity = ebp;
						ai = edi;
						eax_2 = AIRuleConditionsHold(ai, entity, ai_rule);
						if (eax_2 != 0u)
						{
							eax_2 = AIRule_action_function(esi);
							if (eax_2 != 0u)
							{
								arg2 = AIRule_parameter_BITS(esi);
								arg1 = ebp;
								arg0 = edi;
								x86_icall(eax_2, 0x0001F487u, 0x0001F489u, 3, arg0, arg1, arg2);
							}
						}
						eax_2 = AIRule_period(esi);
						if ((int32_t)eax_2 <= 5)
							eax_2 = 5u;
						delay_ms = eax_2 * 0x21u;
						eax = AIBehaviour_state(ebx);
						rule_index_2 = saved_rule_index;
						state_number = eax;
						entity = ebp;
						ai = edi;
						eax = AIScheduleRule(eax, ai, entity, state_number, rule_index_2, delay_ms);
					}
				}
			}
		}
	}
	return eax;
}

/* Initializes all game objects from the entity table via EntityAIPoolFindNextActive and EntityAIPoolGet,
   calls GameObjectAllocate, GameObjectFromHandle, AIInitialize, EntitySetTargetHandle and
   AIScheduleStateStart, and sets the level far plane from LevelFarPlane. */
void AIsInitialize(uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t ai = 0, ai_number = 0, delay_ms = 0, eax = 0, edi = 0, enabled = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, pool = 0;
	double f0 = 0, t1 = 0;

	TargetListBuild(&ignored, &ignored_2);
	pool = EntityAIs_VA;
	eax = GameObjectAllocate(pool);
	esi = eax;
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
			owner = eax;
			ai = esi;
			AIInitialize(ai, owner);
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
			EntityAIPoolGet(pool, ai_number, &eax, &ignored_3);
			esi = eax;
			if (esi != 0u)
			{
				eax = EntityAI_owner(esi);
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				enabled = 1u;
				entity = eax;
				EntitySetTargetHandle(entity, enabled);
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
		EntityAIPoolGet(pool, ai_number, &eax, &ignored_3);
		esi = eax;
		if (esi != 0u)
		{
			eax = EntityAI_owner(esi);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			delay_ms = 0u;
			entity = eax;
			ai = esi;
			AIScheduleStateStart(eax, ai, entity, delay_ms);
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

/* Runs the rules of the AI's state by their actions' class (AIRunRulesOfClass): class 4, the ones that
   change the state, first; then, unless one asked for a state (the instance's next_state), classes 1, 2
   and 3. run_unscheduled and run_scheduled choose the unscheduled and the scheduled rules. */
uint32_t AIRunStateRules(uint32_t eax, uint32_t ai, uint32_t entity, uint32_t run_unscheduled, uint32_t run_scheduled)
{
	uint32_t action_class = 0, ebp = 0, ebx = 0, edi = 0, esi = 0;
	uint32_t saved_run_scheduled = 0, saved_run_unscheduled = 0, saved_entity = 0, stack = 0;

	stack = ai;
	saved_entity = entity;
	saved_run_unscheduled = run_unscheduled;
	saved_run_scheduled = run_scheduled;
	esi = stack;
	if (esi != 0u)
	{
		ai = esi;
		eax = AIGetBehaviourInstance(ai);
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
				ai = esi;
				eax = x86_call(AIRunRulesOfClass, 0x0001F738u, 5, ai, entity, run_unscheduled, run_scheduled, action_class);
				eax = stack;
				if ((uint32_t)AIBehaviour_next_state(eax) == 0u)
				{
					action_class = 1u;
					run_scheduled = ebx;
					run_unscheduled = ebp;
					entity = edi;
					ai = esi;
					g_eax = eax;
					eax = x86_call(AIRunRulesOfClass, 0x0001F751u, 5, ai, entity, run_unscheduled, run_scheduled, action_class);
					action_class = 2u;
					run_scheduled = ebx;
					run_unscheduled = ebp;
					entity = edi;
					ai = esi;
					g_eax = eax;
					eax = x86_call(AIRunRulesOfClass, 0x0001F75Cu, 5, ai, entity, run_unscheduled, run_scheduled, action_class);
					action_class = 3u;
					run_scheduled = ebx;
					run_unscheduled = ebp;
					entity = edi;
					ai = esi;
					g_eax = eax;
					eax = x86_call(AIRunRulesOfClass, 0x0001F767u, 5, ai, entity, run_unscheduled, run_scheduled, action_class);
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
	uint32_t arg2 = 0, delay_ms = 0, edi = 0, entity = 0, esi = 0, kind = 0, object_handle = 0, row = 0, run_scheduled = 0, run_unscheduled = 0;

	esi = ai;
	if (esi != 0u)
	{
		edi = owner;
		if (edi != 0u)
		{
			eax = EntityAI_pool_index(esi);
			kind = 6u;
			arg2 = 1u;
			row = eax;
			object_handle = EntityAI_owner(esi);
			eax = TimedEventRemoveMatching(eax, object_handle, row, arg2, kind);
			run_scheduled = 1u;
			run_unscheduled = 0u;
			entity = edi;
			ai = esi;
			eax = AIRunStateRules(eax, ai, entity, run_unscheduled, run_scheduled);
			delay_ms = 0u;
			entity = edi;
			ai = esi;
			eax = AIScheduleStateStart(eax, ai, entity, delay_ms);
		}
	}
	return eax;
}

/* Does nothing unless both the entity and the game object are non-null, then calls AIRunStateRules on
   the entity with the game object and flag 1. */
void AIRunUnscheduledRules(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, run_scheduled = 0, run_unscheduled = 0;

	ecx = ai;
	if (ecx != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			run_scheduled = 0u;
			run_unscheduled = 1u;
			entity = eax;
			ai = ecx;
			AIRunStateRules(eax, ai, entity, run_unscheduled, run_scheduled);
		}
	}
}

/* The end of a change of state: stops the AI where it is when it comes from a state (AIActionStop),
   takes the state asked for (AIBehaviourEnterNextState) and starts its rules (AIStartStateRules). */
uint32_t AIEnterNextState(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint32_t behaviour = 0, eax_2 = 0, ebx = 0, edi = 0, esi = 0;

	esi = ai;
	if (esi != 0u && (uint32_t)EntityAI_behaviour_instance(esi) != 0xFFFFFFFFu)
	{
		ebx = owner;
		if (ebx != 0u)
		{
			ai = esi;
			eax_2 = AIGetBehaviourInstance(ai);
			edi = eax_2;
			if ((uint32_t)AIBehaviour_previous_state(edi) != 0u)
			{
				ai = esi;
				AIActionStop(eax_2, ai);
			}
			behaviour = edi;
			eax = AIBehaviourEnterNextState(behaviour);
			owner = ebx;
			ai = esi;
			eax = AIStartStateRules(eax, ai, owner);
		}
	}
	return eax;
}

/* For the AI ai of entity owner: keeps the distance to the nearer of Players(0) and Players(1) in
   player_distance, to its target (ObjectGetTargetHandle) in target_distance, 0 and the target dropped
   when it has no position, to destination in destination_distance and to origin in origin_distance; sets
   detail from them (0x1E5FB8 counts the AIs at 1 to 3) and starts the state's rules (AIStartStateRules)
   when detail was 0. */
uint32_t AIUpdateDistances(uint32_t eax, uint32_t ai, uint32_t owner)
{
	uint8_t ecx_2 = 0;
	uint32_t a = 0, b = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, object_handle = 0, target_handle = 0, vector = 0;
	uint32_t saved_ecx = 0, stack = 0, stack_18 = 0, saved_owner = 0, stack_200000 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = ai;
	saved_owner = owner;
	esi = stack_200000;
	ebx = 0u;
	ebp = 0u;
	if (esi != 0u)
	{
		eax = owner;
		if (eax == 0u)
		{
			g_esp = g_esp + 0xCu;
			return eax;
		}
		eax_2 = MEM32(esi + 0x70u);
		if (eax_2 != 0u)
		{
			edi = esi + 0x74u;
			vector = edi;
			object_handle = eax_2;
			GameObjectGetVector(object_handle, vector);
			b = saved_owner + 8u;
			a = edi;
			f0 = VectorDistance(a, b);
			MEMF(esi + 0x80u) = (float)f0;
			handle = MEM32(esi + 0x70u);
			x86_call(ObjectHandleIsAlive, 0x0001F871u, 1, handle);
			eax_2 = g_eax;
			ignored = g_ecx;
			ignored_3 = g_edx;
			if (eax_2 == 0u)
			{
				MEM32(esi + 0x70u) = eax_2;
				if ((int32_t)MEM32(esi + 0x84u) < 0)
					MEM32(esi + 8u) = MEM32(esi + 8u) & ~8u;
			}
		}
		handle = Players(0);
		x86_call(ObjectHandleIsAlive, 0x0001F895u, 1, handle);
		eax_2 = g_eax;
		ignored = g_ecx;
		ignored_3 = g_edx;
		if (eax_2 != 0u)
		{
			eax_2 = Players(0);
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
				ebx = eax_2;
			}
			else
				ebx = GameObjectLastObject;
			eax_2 = Player_entity(ebx);
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
			}
			else
				eax_2 = GameObjectLastObject;
			b = eax_2 + 8u;
			a = saved_owner + 8u;
			f0 = VectorDistance(a, b);
			MEMF(esi + 0xB4u) = (float)f0;
		}
		handle = Players(1);
		x86_call(ObjectHandleIsAlive, 0x0001F8FDu, 1, handle);
		eax_2 = g_eax;
		ignored = g_ecx;
		ignored_3 = g_edx;
		if (eax_2 != 0u)
		{
			eax_2 = Players(1);
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
				ebp = eax_2;
			}
			else
				ebp = GameObjectLastObject;
			eax_2 = Player_entity(ebp);
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
			}
			else
				eax_2 = GameObjectLastObject;
			b = eax_2 + 8u;
			edi = saved_owner + 8u;
			a = edi;
			f0 = VectorDistance(a, b);
			if (!(f0 > FLOAT_AT(esi + 0xB4u)))
			{
				eax_2 = Player_entity(ebp);
				if (eax_2 != GameObjectLastHandle)
				{
					handle = eax_2;
					GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_3);
				}
				else
					eax_2 = GameObjectLastObject;
				b = eax_2 + 8u;
				a = edi;
				f0 = VectorDistance(a, b);
			}
			else
				f0 = FLOAT_AT(esi + 0xB4u);
			MEMF(esi + 0xB4u) = (float)f0;
		}
		if (ebx == 0u)
		{
			if (ebp == 0u)
				eax_2 = MEM32(esi) & ~2u;
			else
			{
				target_handle = MEM32(ebp + 0x44u);
				ai = esi;
				AICanSeeObject(ai, target_handle, &eax_2, &ebp);
				if (eax_2 == 0u)
					eax_2 = MEM32(esi) & ~2u;
				else
					eax_2 = MEM32(esi) | 2u;
			}
		}
		else
		{
			target_handle = MEM32(ebx + 0x44u);
			ai = esi;
			AICanSeeObject(ai, target_handle, &eax_2, &ebp);
			if (eax_2 != 0u)
				eax_2 = MEM32(esi) | 2u;
			else if (ebp == 0u)
				eax_2 = MEM32(esi) & ~2u;
			else
			{
				target_handle = MEM32(ebp + 0x44u);
				ai = esi;
				AICanSeeObject(ai, target_handle, &eax_2, &ebp);
				if (eax_2 == 0u)
					eax_2 = MEM32(esi) & ~2u;
				else
					eax_2 = MEM32(esi) | 2u;
			}
		}
		ecx = MEM32(esi + 0x50u);
		MEM32(esi) = eax_2;
		entity = saved_owner;
		saved_ecx = ecx;
		eax_2 = ObjectGetTargetHandle(entity);
		edi = eax_2;
		vector = g_esp;
		object_handle = edi;
		eax_2 = GameObjectGetVector(object_handle, vector);
		ebp = saved_owner;
		if (eax_2 == 0u)
		{
			MEM32(esi + 0xB8u) = 0u;
			MEM32(esi + 0xBCu) = 0u;
			MEM32(esi + 4u) = MEM32(esi + 4u) & ~0x80000u;
		}
		else
		{
			b = g_esp;
			a = ebp + 8u;
			f0 = VectorDistance(a, b);
			MEMF(esi + 0xB8u) = (float)f0;
		}
		eax_2 = ebp + 8u;
		stack_200000 = esi + 0x58u;
		stack_18 = eax_2;
		ebx = stack_18;
		ecx = stack_200000;
		f0_2 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0_2 * f0_2) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		MEM32(esi + 0x54u) = stack;
		stack_200000 = esi + 0xA8u;
		stack = eax_2;
		ebx = stack;
		ecx = stack_200000;
		f0_2 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_18 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0_2 * f0_2) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		MEM32(esi + 0xA0u) = stack_18;
		if (edi != 0u)
		{
			if (!((double)(int32_t)MEM32(esi + 0x24u) >= FLOAT_AT(esi + 0xB8u)) || !((double)(int32_t)MEM32(esi + 0x2F8u) >= FLOAT_AT(esi + 0xB4u)))
			{
				MEM32(esi + 0x50u) = 2u;
				AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
				eax = MEM32(esi + 0x50u);
				if ((int32_t)eax > 0 && (int32_t)eax <= 4)
				{
					eax = saved_ecx;
					if (eax == 0u)
					{
						owner = ebp;
						ai = esi;
						eax = AIStartStateRules(eax, ai, owner);
					}
				}
				g_esp = g_esp + 0xCu;
				return eax;
			}
			MEM32(esi + 0x50u) = 3u;
			AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
			eax = MEM32(esi + 0x50u);
			if ((int32_t)eax > 0 && (int32_t)eax <= 4)
			{
				eax = saved_ecx;
				if (eax == 0u)
				{
					owner = ebp;
					ai = esi;
					eax = AIStartStateRules(eax, ai, owner);
				}
			}
			g_esp = g_esp + 0xCu;
			return eax;
		}
		if ((double)(int32_t)MEM32(esi + 0x2F8u) >= FLOAT_AT(esi + 0xB4u))
		{
			MEM32(esi + 0x50u) = 2u;
			AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
		}
		else
		{
			ecx_2 = (uint8_t)MEM32(esi);
			if ((ecx_2 & 2u) != 0u || FLOAT_AT(esi + 0xB4u) <= (double)AIFarDistance || (ecx_2 & 0x20u) == 0u)
			{
				MEM32(esi + 0x50u) = 1u;
				AIsUpdatedThisTick = AIsUpdatedThisTick + 1u;
				eax = MEM32(esi + 0x50u);
				if ((int32_t)eax > 0 && (int32_t)eax <= 4)
				{
					eax = saved_ecx;
					if (eax == 0u)
					{
						owner = ebp;
						ai = esi;
						eax = AIStartStateRules(eax, ai, owner);
					}
				}
				g_esp = g_esp + 0xCu;
				return eax;
			}
			MEM32(esi + 0x50u) = 4u;
		}
		eax = MEM32(esi + 0x50u);
		if ((int32_t)eax > 0 && (int32_t)eax <= 4)
		{
			eax = saved_ecx;
			if (eax == 0u)
			{
				owner = ebp;
				ai = esi;
				eax = AIStartStateRules(eax, ai, owner);
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Refreshes an AI's distances and starts the rules of its state (EntitySetAIEnabled). */
uint32_t AIRefreshAndStartRules(uint32_t eax, uint32_t unit, uint32_t target)
{
	uint32_t ai = 0, edi = 0, esi = 0, owner = 0;

	edi = unit;
	if (edi != 0u)
	{
		esi = target;
		if (esi != 0u)
		{
			owner = esi;
			ai = edi;
			eax = AIUpdateDistances(eax, ai, owner);
			owner = esi;
			ai = edi;
			eax = AIStartStateRules(eax, ai, owner);
		}
	}
	return eax;
}

/* The AI's update each frame, called from the entity's own update (arg0 the AI, arg1 the entity): with
   the AI off or its owner gone it stops (AIActionStop); otherwise counts its two timers up, clears its
   target tracking out of range, updates its distances (AIUpdateDistances) and, while it is run at all
   (detail not 0), refreshes and runs its group (AIGroupUpdate) or applies the damage and its timers, and
   destroys the steering of an entity that is not attached and has a speed asked for. */
uint32_t AIUpdate(uint32_t ebx, uint32_t ebp, uint32_t entity_ai, uint32_t entity_record)
{
	uint32_t ai = 0, destroy_move = 0, destroy_turn = 0, eax = 0, ecx = 0, edi = 0, entity = 0, entity_handle = 0, esi = 0, group = 0, group_record = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, tracker = 0;

	esi = entity_ai;
	if (esi == 0u)
		return ebp;
	edi = entity_record;
	if (edi == 0u)
		return ebp;
	if ((MEM8(EntityAI_flags_VA(esi)) & 1u) == 0u || (EntityAI_channels(esi) & AIChannelMask) == 0u)
	{
		ai = esi;
		AIActionStop(eax, ai);
		return ebp;
	}
	handle = EntityAI_owner(esi);
	x86_call(ObjectHandleIsAlive, 0x0001FC4Au, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
		return ebp;
	ecx = EntityAI_second_timer(esi);
	EntityAI_timer(esi)++;
	tracker = edi + 0x1A0u;
	EntityAI_second_timer(esi) = ecx + 1u;
	EntityAI_move_flags(esi) = 0u;
	EntityAI_turn_flags(esi) = 0u;
	EntityDropTargetOutOfRange(tracker);
	owner = edi;
	ai = esi;
	AIUpdateDistances(eax, ai, owner);
	if ((uint32_t)EntityAI_detail(esi) == 0u)
	{
		ai = esi;
		AIActionStop(eax, ai);
		return ebp;
	}
	entity = edi;
	ai = esi;
	x86_call(AIAnswerStateRequest, 0x0001FCA5u, 2, ai, entity);
	group = EntityAI_group(esi);
	AIGroupRefresh(ebx, group, &ebp, &edi);
	group = EntityAI_group(esi);
	eax = EntityListHasEntries(group);
	if (eax != 0u)
	{
		group_record = EntityAI_group(esi);
		AIGroupUpdate(group_record);
		if (MEM32(edi + 0xA0u) == 0u && (FLOAT_AT(edi + 0x20u) != 0.0f || FLOAT_AT(edi + 0x24u) != 0.0f))
		{
			destroy_move = 0u;
			destroy_turn = 1u;
			entity_handle = EntityAI_owner(esi);
			SteeringDestroy(entity_handle, destroy_turn, destroy_move);
		}
		EntityAI_timers_start(esi) = TimedEventsTime;
		return ebp;
	}
	group = EntityAI_group(esi);
	eax = AIIsHeldByGroup(group);
	if (eax != 0u)
	{
		if (MEM32(edi + 0xA0u) == 0u && (FLOAT_AT(edi + 0x20u) != 0.0f || FLOAT_AT(edi + 0x24u) != 0.0f))
		{
			destroy_move = 0u;
			destroy_turn = 1u;
			entity_handle = EntityAI_owner(esi);
			SteeringDestroy(entity_handle, destroy_turn, destroy_move);
		}
		EntityAI_timers_start(esi) = TimedEventsTime;
		return ebp;
	}
	entity = edi;
	ai = esi;
	EntityApplyDamageAndInvokeTimers(ai, entity);
	if (MEM32(edi + 0xA0u) == 0u && (FLOAT_AT(edi + 0x20u) != 0.0f || FLOAT_AT(edi + 0x24u) != 0.0f))
	{
		destroy_move = 0u;
		destroy_turn = 1u;
		entity_handle = EntityAI_owner(esi);
		SteeringDestroy(entity_handle, destroy_turn, destroy_move);
	}
	EntityAI_timers_start(esi) = TimedEventsTime;
	return ebp;
}

/* Sets or clears bits of the global mask at 0x2B5D68 and refreshes matching entries in the game-object
   list by calling AIUpdateDistances and AIStartStateRules. */
void AIChannelActionSetEnabled(uint32_t mask, uint32_t enabled)
{
	uint32_t ai = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0;
	uint32_t t1 = 0;

	t1 = enabled;
	eax = AIChannelMask;
	if (t1 == 0u)
	{
		AIChannelMask = eax & ~mask;
		return;
	}
	ebp = mask;
	AIChannelMask = eax | ebp;
	edi = EntityAI_owner_VA(EntityAIs_VA);
	do
	{
		if (MEM32(edi + 8u) != 0xFFFFFFFFu && (MEM32(edi - 0x24u) & ebp) != 0u)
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

/* Clears the two 30-entry target handle lists at 0x1E6BD8/0x1E6C58 and their counts at
   0x1E6BD0/0x1E6C50, then walks GameObjectFamilies(2) and, for each object whose handle passes
   HandleIsValidTarget (resolved via GameObjectFromHandle/EntityGetAI, Players and
   TargetHandleClassIsTargetable), adds it to the list matching its 0x184 team field (1 or -1). */
void TargetListBuild(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle = 0;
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
						eax = EntityGetAI(entity);
						if (eax != 0u)
						{
							target_handle = esi;
							eax = HandleIsValidTarget(target_handle);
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
							eax = Players(0);
							edi = 0u;
							if (eax != 0u && MEM32(ebx + 0x18Cu) == eax)
								edi = 1u;
							eax = Players(1);
							if (eax != 0u && MEM32(ebx + 0x18Cu) == eax)
								edi = 1u;
							target_handle = esi;
							eax = TargetHandleClassIsTargetable(target_handle);
							if (eax != 0u || edi != 0u)
							{
								target_handle = esi;
								eax = HandleIsValidTarget(target_handle);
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

/* Stores value at table+0x40+index*0x300, where index is the dword at +0x198 of the object entity and is
   used only when it lies in 0..0x25. */
uint32_t EntityAISetKind(uint32_t eax, uint32_t table, uint32_t entity, uint32_t value)
{
	uint32_t ecx = 0;

	ecx = table;
	if (ecx != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			eax = Entity_ai(eax);
			if ((int32_t)eax >= 0 && (int32_t)eax < 0x26)
			{
				eax = (eax * 3u) << 8;
				MEM32(eax + ecx + 0x40u) = value;
			}
		}
	}
	return eax;
}

/* Reserves a slot in the 58-entry global pair table at 0x1E6DA0, clearing the slot's row, storing value
   in its diagonal entry and writing the slot index into the object's field at 0x21C; returns 1 when a
   slot was found, 0 when the table is full. */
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

/* Takes the slot index from the object's field at 0x21C, clears that row of the global pair table at
   0x1E6DA0 and zeroes its diagonal entry, then makes that index the table's next-free hint. */
void PairTableRemoveObject(uint32_t object)
{
	uint32_t edx = 0;

	edx = Entity_pair_slot(object);
	if (edx != 0xFFFFFFFFu)
	{
		ObjectPairNextFree = edx;
		x86_rep_stos32(edx * 0xE8u + ObjectPairCache_VA, 0u, 0x3Au);
		MEM32(edx * 0xECu + ObjectPairCache_VA) = 0u;
	}
}

/* Returns the global pair-table entry for the two objects' 0x21C slot indices (smaller index first) with
   the high bit masked off, or 0 when either object has no index. */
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

/* Used by the AI's CallStrike action: among the Node-family objects whose path object has 5 at +0x354
   and which hold no children, picks the one nearest the point at object+8 and sends it message 0x2B8E. */
uint32_t StrikeCallNearestNode(uint32_t object_handle, uint32_t object)
{
	uint32_t data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, message_id = 0, node_handle = 0, receiver = 0, sender = 0, vector = 0;
	uint32_t saved_eax = 0, stack = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_24 = 0, saved_object = 0, saved_object_handle = 0;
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
			return eax;
		}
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
						GameObjectGetVector(object_handle, vector);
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
		if (eax != 0u)
		{
			data_size = 0u;
			data = 0u;
			receiver = eax;
			sender = saved_object_handle;
			message_id = 0x2B8Eu;
			eax = x86_call(GameObjectSendMessage, 0x0002D85Au, 5, message_id, sender, receiver, data, data_size);
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* After ObjectHandleIsAlive accepts the first object, it takes the positions of the two objects given by
   *p_esi and *p_edi with EntityGetForward, normalizes the offset between them with VectorNormalize, and
   returns 1 when the dot product of that offset with the object's forward direction is greater than
   0.35, otherwise 0. */
uint32_t ObjectIsInFrontCone(uint32_t entity, uint32_t entity_handle, uint32_t target)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, out = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_200000 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = entity;
	esi = stack_200000;
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	edi = target;
	if (edi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	ebp = entity_handle;
	handle = ebp;
	x86_call(ObjectHandleIsAlive, 0x0002D898u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	stack = esi + 8u;
	stack_1C = edi + 8u;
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
	object = esi;
	out = g_esp + 0xCu;
	EntityGetForward(out, object, &ebx, &ebp);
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, filter = 0, hit = 0, ignored = 0, ignored_2 = 0, ray = 0, vector = 0;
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
	eax = object_b;
	if (eax == 0u)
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
	stack = eax + 0xB8u;
	esi = edx + 0xB8u;
	SceneHitQuery_ignore_b(ObjectPairLineQuery_VA) = MEM32(eax + 0x194u);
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

/* Resolves a target object from an index, enters state 0xF if allowed, and either calls
   MaintainDistSteeringSet when the target is within a scaled distance or calls ObjectIsInFrontCone
   first. */
uint32_t AIActionMaintainDistFaceTarget(uint32_t eax, uint32_t entity_handle, uint32_t entity, uint32_t target_handle, uint32_t turn_speed)
{
	uint32_t a = 0, activity = 0, ai = 0, amount = 0, b = 0, eax_2 = 0, ebx = 0, edi = 0, entity_2 = 0, entity_handle_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, object_handle = 0, redirect = 0, steering_handle = 0, target = 0, target_handle_2 = 0, turn_speed_2 = 0, vector = 0;
	uint32_t stack_1FFFF4 = 0, saved_target_handle = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_target_handle = target_handle;
	stack_1FFFF4 = turn_speed;
	esi = entity;
	if (esi != 0u)
	{
		ebx = entity_handle;
		entity = esi;
		eax = EntityGetAI(entity);
		edi = eax;
		if (edi != 0u)
		{
			amount = stack_1FFFF4;
			ai = edi;
			f0 = TypeIndexScaleValue(ai, amount);
			stack_1FFFF4 = float_to_bits((float)f0);
			eax = MEM32(MEM32(MEM32(esi) + 0xE8u));
			if (eax != 0u)
			{
				activity = 0xFu;
				ai = edi;
				eax = AIStartActivity(ai, activity);
				if (eax == 0u)
				{
					g_esp = g_esp + 0xCu;
					return eax;
				}
				edi = saved_target_handle;
				vector = g_esp;
				object_handle = edi;
				GameObjectGetVector(object_handle, vector);
				b = g_esp;
				a = esi + 8u;
				f0 = VectorDistance(a, b);
				if (x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x30u)) * 3.0) > f0)
				{
					turn_speed_2 = stack_1FFFF4;
					target_handle_2 = edi;
					redirect = 0u;
					entity_handle_2 = ebx;
					steering_handle = MEM32(esi + 0xA0u);
					eax = MaintainDistSteeringSet(steering_handle, entity_handle_2, redirect, target_handle_2, turn_speed_2);
					MEM32(esi + 0xA0u) = eax;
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
				entity_handle_2 = ebx;
				entity_2 = esi;
				eax = ObjectIsInFrontCone(entity_2, entity_handle_2, target);
				if (eax == 0u)
				{
					turn_speed_2 = stack_1FFFF4;
					target_handle_2 = edi;
					redirect = 0u;
					entity_handle_2 = ebx;
					steering_handle = MEM32(esi + 0xA0u);
					eax = MaintainDistSteeringSet(steering_handle, entity_handle_2, redirect, target_handle_2, turn_speed_2);
					MEM32(esi + 0xA0u) = eax;
					g_esp = g_esp + 0xCu;
					return eax;
				}
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Computes a value for a pair of objects' +0x21C indices through ObjectPairLineOfSightClear and writes
   it into the 0x1E6DA0 pair table (with the high bit set when ObjectPairLineOfSightClear's result is
   nonzero) beside a vcGameTime + 0x12C expiry, bumping the counter at 0x1E6D64. */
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

/* Returns the low 31 bits of the cached 0x1E6DA0 entry for the two objects' +0x21C indices, recomputing
   it through ObjectPairMeasure when the entry's expiry has passed vcGameTime. */
uint32_t ObjectPairGetDistance(uint32_t ebp, uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t expiry_out)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, larger_index = 0;

	edx = object_a;
	ecx = Entity_pair_slot(edx);
	ebx = object_b;
	edi = Entity_pair_slot(ebx);
	if ((int32_t)ecx < 0 || (int32_t)edi < 0)
	{
		eax = 0u;
		return eax;
	}
	eax = expiry_out;
	if ((int32_t)edi <= (int32_t)ecx)
	{
		if (eax != 0u)
			MEM32(eax) = ObjectPairCache(edi * 0x3Au + ecx);
		esi = (ecx * 0x3Au + edi) * 4u + ObjectPairCache_VA;
		if ((MEM32(esi) & 0x7FFFFFFFu) != 0u)
		{
			ebp = vcGameTime;
			if (ebp <= ObjectPairCache(edi * 0x3Au + ecx))
			{
				eax = MEM32(esi) & 0x7FFFFFFFu;
				return eax;
			}
		}
		object_b = ebx;
		object_a = edx;
		eax = ecx;
		ObjectPairMeasure(ecx, edi, object_a, handle_b, object_b, &eax, &ebp);
		eax = MEM32(esi) & 0x7FFFFFFFu;
		return eax;
	}
	if (eax != 0u)
		MEM32(eax) = ObjectPairCache(ecx * 0x3Au + edi);
	esi = (edi * 0x3Au + ecx) * 4u + ObjectPairCache_VA;
	if ((MEM32(esi) & 0x7FFFFFFFu) != 0u)
	{
		ebp = vcGameTime;
		if (ObjectPairCache(ecx * 0x3Au + edi) < ebp)
		{
			object_b = ebx;
			object_a = edx;
			eax = edi;
			larger_index = ecx;
			ObjectPairMeasure(ecx, larger_index, object_a, handle_b, object_b, &eax, &ebp);
		}
		eax = MEM32(esi) & 0x7FFFFFFFu;
		return eax;
	}
	object_b = ebx;
	object_a = edx;
	eax = edi;
	larger_index = ecx;
	ObjectPairMeasure(ecx, larger_index, object_a, handle_b, object_b, &eax, &ebp);
	eax = MEM32(esi) & 0x7FFFFFFFu;
	return eax;
}

/* Returns whether the pair's cached 0x1E6DA0 entry is still unexpired, giving the high bit of the value
   entry and the remaining vcGameTime in remaining_ms, and otherwise recomputes the entry through
   ObjectPairMeasure. */
void ObjectPairIsVisible(uint32_t object_a, uint32_t handle_b, uint32_t object_b, uint32_t remaining_ms, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t carry = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	esi = object_a;
	if (esi == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	edx = object_b;
	if (edx == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	edi = Entity_pair_slot(esi);
	eax = Entity_pair_slot(edx);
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
		edx = remaining_ms;
		if (edx != 0u)
			MEM32(edx) = ecx - ebx;
		carry = (ObjectPairCache(eax * 0x3Au + edi) & 0x80000000u) > 0u;
		eax = 0u - (0u - carry);
		*p_eax = eax;
		return;
	}
	ecx = handle_b;
	object_b = edx;
	handle_b = ecx;
	object_a = esi;
	*p_eax = eax;
	ObjectPairMeasure(ecx, edi, object_a, handle_b, object_b, p_eax, p_ebp);
}

/* Clears count records of 0xB8 bytes at behaviours (zeroing the dwords at 0, 4, 8, 0xC, 0xB0 and 0xB4,
   setting the dword at 0x10 to -1 and the byte at 0x14 to 0, and zeroing 0xE dwords at 0x78 with
   x86_rep_stos32), then calls AIStatesClear and AIRulesClear; AIDataCreate uses it on both AIData record
   arrays. */
void AIBehavioursClear(uint32_t behaviours, uint32_t count)
{
	uint16_t esi = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0;
	uint32_t saved_behaviours = 0;

	saved_behaviours = behaviours;
	ebp = count;
	ebx = 0u;
	esi = 0u;
	if ((int32_t)ebp <= 0)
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
	} while ((int32_t)eax < (int32_t)ebp);
	AIStatesClear();
	AIRulesClear();
}

/* Calls AIStatesClear and then AIRulesClear. */
uint32_t AIStatesAndRulesClear(void)
{
	AIStatesClear();
	return AIRulesClear();
}

/* Copies one 0xB8-byte AIData record from source to destination (dwords at 0, 4, 8, 0xC, 0x10, 0xB0, the
   string at 0x14 and 0xE dwords at 0x78), returning early when either pointer is null. */
void AIBehaviourCopy(uint32_t destination, uint32_t source)
{
	uint8_t edx = 0;
	uint32_t eax = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0;
	uint32_t t1 = 0;

	eax = destination;
	if (eax != 0u)
	{
		esi = source;
		if (esi == 0u)
			return;
		AIBehaviour_state(eax) = AIBehaviour_state(esi);
		AIBehaviour_next_state(eax) = AIBehaviour_next_state(esi);
		AIBehaviour_activity(eax) = AIBehaviour_activity(esi);
		AIBehaviour_current(eax) = AIBehaviour_current(esi);
		AIBehaviour_number(eax) = AIBehaviour_number(esi);
		AIBehaviour_previous_state(eax) = AIBehaviour_previous_state(esi);
		ecx = esi + 0x14u;
		edi = eax - ecx + 0x14u;
		do
		{
			edx = MEM8(ecx);
			MEM8(edi + ecx) = edx;
			ecx++;
		} while (edx != 0u);
		ecx = eax + 0x78u;
		edx_2 = esi - eax;
		edi = 0xEu;
		do
		{
			MEM32(ecx) = MEM32(edx_2 + ecx);
			ecx += 4u;
			t1 = edi;
			edi = t1 - 1u;
		} while (t1 != 1u);
		AIBehaviour_current(eax) = AIBehaviour_current(esi);
	}
}

/* Returns the AIData record at 0x2A87C0 + (ai's field 0x284)*0xB8 when that index is not -1 and not
   above 0x26 and the record's 0xB4 flag is set, otherwise 0. */
uint32_t AIGetBehaviourInstance(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = EntityAI_behaviour_instance(eax);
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

/* Uses the state index in the object's field at +0x284 (bounded by 0x26) to find the per-state entry in
   the table at 0x2A87C0 and stores activity in its field at +0xC; called from AIStartActivity. */
void AISetActivity(uint32_t ai, uint32_t activity)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = EntityAI_behaviour_instance(eax);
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

/* Releases the object in the AIData global with vcObjectRelease and sets AIData to 0. */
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

/* Creates the AIData object with vcObjectGet using AIDataText_VA, stores it in the AIData global, and
   first clears the 0x64-record array at 0x2AA320 and the 0x26-record array at 0x2A87C0 with
   AIBehavioursClear. */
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
	uint32_t eax = 0, ecx = 0, edx = 0;

	eax = behaviour;
	if (eax != 0u)
	{
		ecx = AIBehaviour_next_state(eax);
		if ((int32_t)ecx >= 0 && (int32_t)ecx < 0xE)
		{
			edx = MEM32(eax + ecx * 4u + 0x78u);
			if (edx != 0u)
				AIBehaviour_current(eax) = edx;
			AIBehaviour_previous_state(eax) = AIBehaviour_state(eax);
			AIBehaviour_state(eax) = ecx;
			AIBehaviour_next_state(eax) = 0;
		}
	}
	return eax;
}

/* The AI's instance's previous_state, 0 without one: what AIActionGoPreviousState asks for. */
uint32_t AIGetPreviousState(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = EntityAI_behaviour_instance(eax);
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

/* Finds the first free record in the 0x2A87C0 table, stores its index in the object's field 0x284,
   clears the record and marks it in use, incrementing the count at 0x1EA620. */
void AIBehaviourInstanceAllocate(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = 0u;
	eax = AIBehaviour_in_use_VA(AIBehaviourInstances_VA);
	do
	{
		if (MEM32(eax) == 0u)
		{
			eax = ai;
			if (eax == 0u || (int32_t)edx < 0 || (int32_t)edx >= 0x26)
				return;
			EntityAI_behaviour_instance(eax) = edx;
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
	eax = ai;
	if (eax == 0u || (int32_t)edx < 0 || (int32_t)edx >= 0x26)
		return;
	EntityAI_behaviour_instance(eax) = edx;
	edx = edx * 0xB8u;
	x86_rep_stos32(edx + AIBehaviourInstances_VA, 0u, 0x2Eu);
	ecx = AIBehaviourInstanceCount;
	MEM32(edx + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) = 1u;
	AIBehaviourInstanceCount = ecx + 1u;
}

/* Clears the used flag at +0xB4 of the object's slot record, decrements the count at 0x1EA620 and sets
   the object's +0x284 to 0xFFFFFFFF. */
void AIBehaviourInstanceRelease(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0;

	ecx = ai;
	if (ecx == 0u)
		return;
	eax = EntityAI_behaviour_instance(ecx);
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
	EntityAI_behaviour_instance(ecx) = -1;
}

/* Asks the AI ai for the state next_state: stores it in its behaviour instance's next_state and sets
   state_flags 0x200000, which its change_state answers; nothing when bit 7 of state_flags is set. The Go
   actions' and the event reactions' way into a state. */
uint32_t AIRequestState(uint32_t eax, uint32_t ai, uint32_t next_state)
{
	uint32_t ecx = 0;

	ecx = ai;
	if (ecx != 0u)
	{
		eax = EntityAI_behaviour_instance(ecx);
		if (eax != 0xFFFFFFFFu && (int32_t)eax <= 0x26)
		{
			eax = eax * 0xB8u;
			if (MEM32(eax + AIBehaviour_in_use_VA(AIBehaviourInstances_VA)) != 0u)
			{
				eax += 0x2A87C0u;
				if (eax != 0u && (int8_t)MEM8(EntityAI_state_flags_VA(ecx)) >= 0)
				{
					MEM32(eax + 4u) = next_state;
					EntityAI_state_flags(ecx) |= 0x200000u;
				}
			}
		}
	}
	return eax;
}

/* The kind of state the AI is in, by the table at 0x2FB10: 0 for none; 1 for Idle, Return, Pause, 10 and
   11; 2 for Alert, Attack, Pursue and Search, the ones with something noticed; 3 for 4, 5, 6 and 12.
   GoAlert runs from 1 alone; the event reactions ask for Alert unless it is 2. */
uint32_t AIGetStateCategory(uint32_t ai)
{
	uint32_t eax = 0;
	uint32_t jump_target = 0;

	eax = ai;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_behaviour_instance(eax);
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

/* Resolves the entity's index at +0x284 into the global entity table and returns its state field, or 0
   when the entity or slot is invalid. */
uint32_t AIGetState(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = EntityAI_behaviour_instance(eax);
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
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = EntityAI_behaviour_instance(eax);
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

/* Returns whether the object may enter state activity: it finds the object's state record via the index
   at +0x284 (0xB8-byte entries in the global table at 0x2A8874/0x2A87C0), compares its current state
   field at +0xC against activity through a switch, and also rejects when NodeGetOwnPart reports the
   flags at +0x2C or the object's +4 flags disallow the move. */
uint32_t AICanStartActivity(uint32_t ai, uint32_t activity)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, node_handle = 0;

	edi = ai;
	if (edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_behaviour_instance(edi);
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
	eax = EntityAI_path(edi);
	ebx = activity;
	if (eax != 0u)
	{
		node_handle = eax;
		eax = NodeGetOwnPart(node_handle);
		if (eax != 0u && ((MEM8(eax + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(edi) & 0x20000u) != 0u) && ebx != 6u && ebx != 0xDu && esi == 6u)
		{
			eax = 0u;
			return eax;
		}
	}
	if (ebx > 0x10u)
	{
		eax = 0u;
		return eax;
	}
	switch (ebx)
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
		if (esi == ebx || esi == 2u || esi == 0xCu || esi == 0xEu)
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
		if (esi == ebx || esi == 2u || esi == 0xCu || esi == 0xEu)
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

/* When AICanStartActivity allows the transition it calls AISetActivity to apply state activity to the
   object and returns 1, otherwise it returns the check's result. */
uint32_t AIStartActivity(uint32_t ai, uint32_t activity)
{
	uint32_t eax = 0, edi = 0, esi = 0;

	esi = ai;
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	edi = activity;
	activity = edi;
	ai = esi;
	eax = AICanStartActivity(ai, activity);
	if (eax != 0u)
	{
		activity = edi;
		ai = esi;
		AISetActivity(ai, activity);
		eax = 1u;
		return eax;
	}
	return eax;
}

/* Zeroes the group record given in state: the 0x1E dwords from +4 and the fields at +0x7C and +0x80,
   before gcAIDataReadBehaviours fills it in. */
void AIStateClear(uint32_t state)
{
	uint32_t edx = 0;

	edx = state;
	if (edx != 0u)
	{
		x86_rep_stos32(edx + 4u, 0u, 0x1Eu);
		AIState_rule_cursor(edx) = 0;
		AIState_rule_count(edx) = 0;
	}
}

/* The first part of gcAIData/aidata.spt: clears AIRules (AIRulesClear) and reads each rule, tag 0xC8,
   into the next AIRule (its action's number and AIActionFunctions' entry for it, three words, its name,
   its period), 0xC9 closing it with its number; each condition, tag 0xD0, into a record of its own (the
   value asked for as over 0, its parameter, its number and AIConditionFunctions' entry), 0xD5 adding it
   to AIConditions and to the rule (AIConditionsAdd, AIRuleAddCondition). 200 rules at most; 0xFDE8 ends
   the part. */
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

/* Returns the index of the name in name among the 0x1EA624 records at 0x2A72A4 whose name field is
   compared with crt_stricmp, or -1 when the count is zero or no record matches. */
uint32_t AIStateFindByName(uint32_t name)
{
	uint16_t esi = 0;
	uint32_t eax = 0, edi = 0, first = 0, second = 0;

	esi = 0u;
	if (AIStateCount <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	edi = name;
	eax = 0u;
	for (;;)
	{
		second = edi;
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

/* Clears the 30 AI data records of 0xB8 bytes each starting at 0x2A7224, setting the first field to -1
   and zeroing the rest. */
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

/* Clears the same 30 AI data records as AIStatesClear but returns zero; still uncertain why this
   alternate entry exists. */
uint32_t AIDataRecordsResetReturnZero(void)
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

/* Resets the pool of EntityAIs at pool: the first word (+0x4C) of each of its 0x26 entries of 0x300
   bytes to -1 and its counters and cursor (+0x7200, +0x7204, +0x7208) to their start values. */
uint32_t EntityAIPoolReset(uint32_t pool)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t t1 = 0;

	edx = pool;
	eax = edx + 0x4Cu;
	ecx = 0x26u;
	do
	{
		MEM32(eax) = 0xFFFFFFFFu;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 0x300u;
	} while (t1 != 1u);
	eax = 0u;
	MEM32(edx + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(edx) = 0;
	AIPool_live_count(edx) = 0;
	return eax;
}

/* Clears the entity's +0x98 and +0x9C fields, clears the 0x2 flag in its +4 flags, and stores vcGameTime
   in +0x94; what those fields mean is not shown. */
uint32_t AIRestartTimers(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0;

	eax = ai;
	ecx = 0u;
	if (eax != 0u)
	{
		EntityAI_timer(eax) = ecx;
		EntityAI_second_timer(eax) = ecx;
		EntityAI_state_flags(eax) &= ~2u;
		EntityAI_timers_start(eax) = vcGameTime;
	}
	return eax;
}

/* Returns a pointer to the entity table entry at the given index if the index is in [0, 0x26). */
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

/* Scans the entity table from the cursor at +0x7200 for the next slot whose first field equals its
   index, returning its pointer or 0. */
uint32_t EntityAIPoolFindNextActive(uint32_t pool)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = pool;
	if (edx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = AIPool_current(edx);
	if ((int32_t)eax < 0 && (int32_t)(eax + 1u) >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	eax++;
	if ((int32_t)eax >= 0x26)
	{
		AIPool_current(edx) = 0x26;
		eax = 0u;
		return eax;
	}
	ecx = ((eax * 3u) << 8) + edx + 0x4Cu;
	while (MEM32(ecx) != eax)
	{
		eax++;
		ecx += 0x300u;
		if ((int32_t)eax >= 0x26)
		{
			AIPool_current(edx) = 0x26;
			eax = 0u;
			return eax;
		}
	}
	AIPool_current(edx) = eax;
	eax = ((eax * 3u) << 8) + edx;
	return eax;
}

/* Releases the object at the index stored in MEM32(pool + 0x7200), running its cleanup
   (AIBehaviourInstanceRelease, the callback at 0x20DCE8, EntityAISetSlot, GameObjectSetTarget), marking
   its +0x4C as 0xFFFFFFFF, decrementing the manager count at +0x7204 and calling
   TargetListRequestRebuild. */
void EntityAIPoolReleaseCurrent(uint32_t pool)
{
	uint32_t ai = 0, ai_data = 0, arg0 = 0, attach_flags = 0, direction = 0, eax = 0, edi = 0, esi = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0, target_node = 0;
	uint32_t t1 = 0;

	edi = pool;
	if (edi == 0u)
		return;
	eax = AIPool_current(edi);
	if ((int32_t)eax >= 0 || (int32_t)eax < 0x26)
	{
		t1 = ((eax * 3u) << 8) + edi;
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
			GameObjectSetTarget(ai_data, target_node, direction, attach_flags);
		}
		MEM32(esi + 0x4Cu) = 0xFFFFFFFFu;
		AIPool_live_count(edi)--;
		TargetListRequestRebuild();
		return;
	}
}

/* Validates slot as an index below 0x26 into the array at pool, stores it in MEM32(pool + 0x7200) and
   calls EntityAIPoolReleaseCurrent, returning 1 on success and 0 otherwise. */
uint32_t EntityAIPoolReleaseByIndex(uint32_t pool, uint32_t slot)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = pool;
	if (edx != 0u)
	{
		ecx = slot;
		if ((int32_t)ecx >= 0 && (int32_t)ecx < 0x26 && ((ecx * 3u) << 8) + edx != 0u)
		{
			pool = edx;
			AIPool_current(edx) = ecx;
			EntityAIPoolReleaseCurrent(pool);
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Zeroes one 0x2C-byte table entry by clearing 10 dwords with x86_rep_stos32 and the dword at +0x28, as
   AIDataInitFireSteps and AIFireStepsInit do while walking their 0x2C-stride tables. */
void AIFireStepsRowClear(uint32_t callback)
{
	uint32_t edi = 0;

	edi = callback;
	if (edi != 0u)
	{
		AIFireStepRow_count(edi) = 0;
		x86_rep_stos32(edi, 0u, 0xAu);
	}
}

/* Resolves the object's handle at +0x44 with GameObjectFromHandle, then advances the row/column cursor
   at +0x2CC/+0x2D0 through the callback table in table (row size 0x2C with its count at +0x28) and
   invokes the next function pointer, calling the object's +0x2D4 callback when the row is out of range
   or the next slot is empty. */
uint32_t AIFireStepsRunNext(uint32_t table, uint32_t count, uint32_t object)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_table = 0;

	saved_table = table;
	esi = object;
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	edi = count;
	if (edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (ebx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_weapon_choice(esi);
	if ((int32_t)eax < 0 || (int32_t)edi <= (int32_t)eax)
	{
		eax = EntityAI_choose_weapon(esi);
		if (eax == 0u)
		{
			eax = 0u;
			return eax;
		}
		arg1 = ebx;
		arg0 = esi;
		x86_icall(eax, 0x0009B7CBu, 0x0009B7CDu, 2, arg0, arg1);
	}
	eax = EntityAI_weapon_choice(esi);
	if ((int32_t)eax < 0)
	{
		eax = 0u;
		return eax;
	}
	ecx = EntityAI_weapon_step(esi);
	if ((int32_t)ecx < 0)
	{
		eax = 0u;
		return eax;
	}
	edi = saved_table;
	if ((int32_t)MEM32(eax * 0x2Cu + edi + 0x28u) <= (int32_t)ecx)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(edi + (eax * 0xBu + ecx) * 4u);
	if (eax != 0u)
	{
		arg0 = esi;
		EntityAI_weapon_step(esi) = ecx + 1u;
		x86_icall(eax, 0x0009B807u, 0x0009B809u, 1, arg0);
	}
	if (MEM32(edi + (EntityAI_weapon_choice(esi) * 0xBu + EntityAI_weapon_step(esi)) * 4u) == 0u)
	{
		eax = EntityAI_choose_weapon(esi);
		if (eax != 0u)
		{
			arg1 = ebx;
			arg0 = esi;
			x86_icall(eax, 0x0009B82Fu, 0x0009B831u, 2, arg0, arg1);
		}
	}
	eax = 1u;
	return eax;
}

/* Sets or clears the bits of the flags word at flags according to mask mask and boolean set, returning
   flags. */
uint32_t FlagsSetMask(uint32_t flags, uint32_t mask, uint32_t set)
{
	uint32_t eax = 0;

	eax = flags;
	if (eax == 0u)
		return eax;
	if (set != 0u)
	{
		EntityAI_flags(eax) |= mask;
		return eax;
	}
	EntityAI_flags(eax) &= ~mask;
	return eax;
}

/* Copies the entity's type index at offset 0x34 into the field at offset 0x38 (0 through 4, doing
   nothing when the index is 5 or greater) and is called by EntityAIInit, EntityAICopy and
   PlayerStandInEntityNodeCreateGameObject right after the type index is set or copied. */
void EntityAISetTypeIndex(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0;

	eax = ai;
	ecx = EntityAI_skill(eax);
	if (ecx > 5u)
		return;
	switch (ecx)
	{
	case 0:
		EntityAI_skill_tier(eax) = 0;
		return;
	case 1:
	case 2:
		EntityAI_skill_tier(eax) = 1;
		return;
	case 3:
		EntityAI_skill_tier(eax) = 2;
		return;
	case 4:
		EntityAI_skill_tier(eax) = 3;
		return;
	case 5:
		EntityAI_skill_tier(eax) = 4;
		return;
	}
}

/* Copies the fields of the entity at source into the entity at destination and re-runs
   EntityAISetTypeIndex, EntityRouteCopy and AISetAimScatterFromSkill on the copy. */
void EntityAICopy(uint32_t destination, uint32_t source)
{
	uint32_t ai = 0, edi = 0, esi = 0, route = 0, source_route = 0;

	edi = source;
	if (edi != 0u)
	{
		esi = destination;
		if (esi != 0u)
		{
			EntityAI_move_destination_BITS(esi)[0] = EntityAI_move_destination_BITS(edi)[0];
			EntityAI_move_destination_BITS(esi)[1] = EntityAI_move_destination_BITS(edi)[1];
			EntityAI_move_destination_BITS(esi)[2] = EntityAI_move_destination_BITS(edi)[2];
			EntityAI_channels(esi) = EntityAI_channels(edi);
			EntityAI_state_flags(esi) = EntityAI_state_flags(edi);
			EntityAI_flags(esi) = EntityAI_flags(edi);
			EntityAI_unused_head(esi)[0] = EntityAI_unused_head(edi)[0];
			EntityAI_unused_head(esi)[1] = EntityAI_unused_head(edi)[1];
			EntityAI_target_flags(esi) = EntityAI_target_flags(edi);
			EntityAI_move_flags(esi) = EntityAI_move_flags(edi);
			EntityAI_turn_flags(esi) = EntityAI_turn_flags(edi);
			EntityAI_unused_head(esi)[2] = EntityAI_unused_head(edi)[2];
			EntityAI_target_type(esi) = EntityAI_target_type(edi);
			EntityAI_unused_before_number(esi) = EntityAI_unused_before_number(edi);
			EntityAI_attention_radius(esi) = EntityAI_attention_radius(edi);
			EntityAI_battle_range(esi) = EntityAI_battle_range(edi);
			EntityAI_detail(esi) = EntityAI_detail(edi);
			EntityAI_group_limit(esi) = EntityAI_group_limit(edi);
			EntityAI_owner(esi) = EntityAI_owner(edi);
			EntityAI_assigned_target(esi) = EntityAI_assigned_target(edi);
			ai = esi;
			EntityAI_skill(esi) = EntityAI_skill(edi);
			EntityAISetTypeIndex(ai);
			MEM32(esi + 0x30u) = MEM32(edi + 0x30u);
			EntityAI_behaviour(esi) = EntityAI_behaviour(edi);
			EntityAI_behaviour_instance(esi) = EntityAI_behaviour_instance(edi);
			EntityAI_destination_distance_BITS(esi) = EntityAI_destination_distance_BITS(edi);
			EntityAI_player_distance_BITS(esi) = EntityAI_player_distance_BITS(edi);
			EntityAI_origin_BITS(esi)[0] = EntityAI_origin_BITS(edi)[0];
			EntityAI_origin_BITS(esi)[1] = EntityAI_origin_BITS(edi)[1];
			EntityAI_origin_BITS(esi)[2] = EntityAI_origin_BITS(edi)[2];
			EntityAI_push_BITS(esi)[0] = EntityAI_push_BITS(edi)[0];
			EntityAI_push_BITS(esi)[1] = EntityAI_push_BITS(edi)[1];
			EntityAI_push_BITS(esi)[2] = EntityAI_push_BITS(edi)[2];
			EntityAI_path(esi) = EntityAI_path(edi);
			EntityAI_path_node(esi) = EntityAI_path_node(edi);
			EntityAI_previous_path(esi) = EntityAI_previous_path(edi);
			source_route = edi + 0xD8u;
			route = esi + 0xD8u;
			EntityAI_left_path(esi) = EntityAI_left_path(edi);
			EntityRouteCopy(route, source_route);
			EntityAI_destination_BITS(esi)[0] = EntityAI_destination_BITS(edi)[0];
			EntityAI_destination_BITS(esi)[1] = EntityAI_destination_BITS(edi)[1];
			EntityAI_destination_BITS(esi)[2] = EntityAI_destination_BITS(edi)[2];
			EntityAI_origin_distance_BITS(esi) = EntityAI_origin_distance_BITS(edi);
			EntityAI_activity_radius_BITS(esi) = EntityAI_activity_radius_BITS(edi);
			EntityAI_kind(esi) = EntityAI_kind(edi);
			EntityAI_timer(esi) = EntityAI_timer(edi);
			EntityAI_second_timer(esi) = EntityAI_second_timer(edi);
			EntityAI_reset_behaviour(esi) = EntityAI_reset_behaviour(edi);
			EntityAI_change_state(esi) = EntityAI_change_state(edi);
			EntityAI_on_event(esi) = EntityAI_on_event(edi);
			EntityAI_unused_between_handlers(esi) = EntityAI_unused_between_handlers(edi);
			EntityAI_team(esi) = EntityAI_team(edi);
			EntityAI_group_spacing(esi) = EntityAI_group_spacing(edi);
			EntityAI_target_distance_BITS(esi) = EntityAI_target_distance_BITS(edi);
			EntityAI_target(esi) = EntityAI_target(edi);
			EntityAI_facing_target(esi) = EntityAI_facing_target(edi);
			EntityAI_transform(esi) = EntityAI_transform(edi);
			EntityAI_start_mode(esi) = EntityAI_start_mode(edi);
			EntityAI_pool_index(esi) = EntityAI_pool_index(edi);
			EntityAI_last_hostile(esi) = EntityAI_last_hostile(edi);
			EntityAI_group(esi) = EntityAI_group(edi);
			EntityAI_role(esi) = EntityAI_role(edi);
			EntityAI_group_mode(esi) = EntityAI_group_mode(edi);
			EntityAI_formation(esi) = EntityAI_formation(edi);
			EntityAI_unused_after_formation_time(esi) = EntityAI_unused_after_formation_time(edi);
			EntityAI_figure_point(esi) = EntityAI_figure_point(edi);
			EntityAI_figure_kind(esi) = EntityAI_figure_kind(edi);
			EntityAI_formation_time(esi) = EntityAI_formation_time(edi);
			EntityAI_figure_slot(esi) = EntityAI_figure_slot(edi);
			EntityAI_weapon_choice(esi) = EntityAI_weapon_choice(edi);
			EntityAI_weapon_step(esi) = EntityAI_weapon_step(edi);
			EntityAI_choose_weapon(esi) = EntityAI_choose_weapon(edi);
			EntityAI_fire_on_target(esi) = EntityAI_fire_on_target(edi);
			EntityAI_theme(esi) = EntityAI_theme(edi);
			EntityAI_unused_before_approach(esi) = EntityAI_unused_before_approach(edi);
			EntityAI_engage_wait(esi) = EntityAI_engage_wait(edi);
			EntityAI_timers_start(esi) = EntityAI_timers_start(edi);
			EntityAI_assigned_target_position_BITS(esi)[0] = EntityAI_assigned_target_position_BITS(edi)[0];
			EntityAI_assigned_target_position_BITS(esi)[1] = EntityAI_assigned_target_position_BITS(edi)[1];
			EntityAI_assigned_target_position_BITS(esi)[2] = EntityAI_assigned_target_position_BITS(edi)[2];
			EntityAI_assigned_target_distance_BITS(esi) = EntityAI_assigned_target_distance_BITS(edi);
			EntityAI_next_update(esi) = EntityAI_next_update(edi);
			EntityAI_update_stagger(esi) = EntityAI_update_stagger(edi);
			EntityAI_player_radius(esi) = EntityAI_player_radius(edi);
			ai = esi;
			EntityAI_aim_scatter_BITS(esi) = EntityAI_aim_scatter_BITS(edi);
			AISetAimScatterFromSkill(ai);
		}
	}
}

/* Initializes the entity at ai with default field values, calling EntityAISetTypeIndex to set the state
   and EntityRouteClear and AISetAimScatterFromSkill to initialize sub-objects. */
void EntityAIInit(uint32_t ai)
{
	uint32_t ebx = 0, edi = 0, edx = 0, esi = 0, route = 0;

	esi = ai;
	edi = 0u;
	if (esi != 0u)
	{
		ai = esi;
		EntityAI_channels(esi) = 1u;
		EntityAI_unused_before_number(esi) = edi;
		EntityAI_move_destination_BITS(esi)[0] = edi;
		EntityAI_move_destination_BITS(esi)[1] = edi;
		EntityAI_move_destination_BITS(esi)[2] = edi;
		EntityAI_state_flags(esi) = edi;
		EntityAI_unused_head(esi)[0] = edi;
		EntityAI_unused_head(esi)[1] = edi;
		EntityAI_target_flags(esi) = edi;
		EntityAI_move_flags(esi) = edi;
		EntityAI_turn_flags(esi) = edi;
		EntityAI_unused_head(esi)[2] = edi;
		EntityAI_target_type(esi) = -1;
		EntityAI_flags(esi) = 1u;
		EntityAI_attention_radius(esi) = edi;
		EntityAI_battle_range(esi) = edi;
		EntityAI_detail(esi) = edi;
		EntityAISetTypeIndex(ai);
		edx = EntityAI_flags(esi) & ~2u;
		route = esi + 0xD8u;
		EntityAI_group_limit(esi) = edi;
		EntityAI_owner(esi) = edi;
		EntityAI_assigned_target(esi) = edi;
		EntityAI_destination_BITS(esi)[0] = edi;
		EntityAI_destination_BITS(esi)[1] = edi;
		EntityAI_destination_BITS(esi)[2] = edi;
		EntityAI_skill(esi) = 3;
		MEM32(esi + 0x30u) = edi;
		EntityAI_behaviour(esi) = edi;
		EntityAI_behaviour_instance(esi) = -1;
		EntityAI_player_distance_BITS(esi) = edi;
		EntityAI_flags(esi) = edx;
		EntityAI_kind(esi) = edi;
		EntityAI_target(esi) = edi;
		EntityAI_target_distance_BITS(esi) = edi;
		EntityAI_facing_target(esi) = edi;
		EntityAI_last_hostile(esi) = edi;
		EntityAI_destination_distance_BITS(esi) = edi;
		EntityAI_path(esi) = edi;
		EntityAI_previous_path(esi) = edi;
		EntityAI_path_node(esi) = edi;
		EntityAI_left_path(esi) = edi;
		EntityRouteClear(route);
		EntityAI_timer(esi) = edi;
		EntityAI_second_timer(esi) = edi;
		EntityAI_origin_BITS(esi)[0] = edi;
		EntityAI_origin_BITS(esi)[1] = edi;
		EntityAI_origin_BITS(esi)[2] = edi;
		EntityAI_push_BITS(esi)[0] = edi;
		EntityAI_push_BITS(esi)[1] = edi;
		EntityAI_push_BITS(esi)[2] = edi;
		EntityAI_origin_distance_BITS(esi) = edi;
		EntityAI_activity_radius_BITS(esi) = edi;
		EntityAI_reset_behaviour(esi) = edi;
		EntityAI_change_state(esi) = edi;
		EntityAI_on_event(esi) = edi;
		EntityAI_unused_between_handlers(esi) = edi;
		EntityAI_team(esi) = 2;
		EntityAI_group_spacing(esi) = edi;
		EntityAI_transform(esi) = edi;
		EntityAI_start_mode(esi) = edi;
		EntityAI_pool_index(esi) = -1;
		EntityAI_group(esi) = edi;
		EntityAI_role(esi) = edi;
		EntityAI_group_mode(esi) = edi;
		EntityAI_formation(esi) = edi;
		EntityAI_formation_time(esi) = edi;
		EntityAI_unused_after_formation_time(esi) = edi;
		EntityAI_figure_point(esi) = edi;
		EntityAI_figure_kind(esi) = edi;
		EntityAI_figure_slot(esi) = -1;
		EntityAI_weapon_choice(esi) = -1;
		EntityAI_weapon_step(esi) = -1;
		EntityAI_choose_weapon(esi) = edi;
		EntityAI_fire_on_target(esi) = edi;
		EntityAI_theme(esi) = -1;
		edx = EntityAI_state_flags(esi) & ~0x4001Fu;
		ebx = EntityAI_flags(esi) & ~4u;
		ai = esi;
		EntityAI_group_refresh(esi) = edi;
		EntityAI_group_id(esi) = edi;
		EntityAI_flags(esi) = ebx;
		EntityAI_unused_before_approach(esi) = edi;
		EntityAI_engage_wait(esi) = edi;
		EntityAI_timers_start(esi) = edi;
		EntityAI_state_flags(esi) = edx;
		EntityAI_assigned_target_position_BITS(esi)[0] = edi;
		EntityAI_assigned_target_position_BITS(esi)[1] = edi;
		EntityAI_assigned_target_position_BITS(esi)[2] = edi;
		EntityAI_assigned_target_distance_BITS(esi) = edi;
		EntityAI_next_update(esi) = edi;
		EntityAI_update_stagger(esi) = edi;
		EntityAI_player_radius(esi) = edi;
		AISetAimScatterFromSkill(ai);
	}
}

/* Allocates a free slot in the 38-entry pool at arg0+0x4C, initializes it with EntityAIInit and
   EntityAICopy, records the slot index in arg1+0x4C and slot index modulo 25 in arg1+0x2F4, increments
   the pool counter at arg0+0x7204, and calls TargetListRequestRebuild and TimedEventRowClear. */
uint32_t EntityAIPoolAdd(uint32_t pool, uint32_t entity_ai)
{
	uint32_t ai = 0, destination = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, row = 0, source = 0;
	uint32_t saved_entity_ai = 0;

	saved_entity_ai = entity_ai;
	ebp = pool;
	ecx = 0x26u;
	if (ebp == 0u || (int32_t)ecx <= AIPool_live_count(ebp))
	{
		esi = 0xFFFFFFFFu;
		if ((int32_t)ecx <= AIPool_live_count(ebp) || esi == 0xFFFFFFFFu)
		{
			eax = 0u;
			return eax;
		}
		ebx = ((esi * 3u) << 8) + ebp;
		ai = ebx;
		EntityAIInit(ai);
		edi = saved_entity_ai;
		source = edi;
		destination = ebx;
		EntityAI_pool_index(edi) = esi;
		EntityAI_update_stagger(edi) = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x19u);
		EntityAICopy(destination, source);
		AIPool_live_count(ebp)++;
		TargetListRequestRebuild();
		row = EntityAI_pool_index(edi);
		TimedEventRowClear(row);
		eax = 1u;
		return eax;
	}
	esi = 0u;
	eax = ebp + 0x4Cu;
	do
	{
		if (MEM32(eax) == 0xFFFFFFFFu)
		{
			if ((int32_t)ecx <= AIPool_live_count(ebp) || esi == 0xFFFFFFFFu)
			{
				eax = 0u;
				return eax;
			}
			ebx = ((esi * 3u) << 8) + ebp;
			ai = ebx;
			EntityAIInit(ai);
			edi = saved_entity_ai;
			source = edi;
			destination = ebx;
			EntityAI_pool_index(edi) = esi;
			EntityAI_update_stagger(edi) = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x19u);
			EntityAICopy(destination, source);
			AIPool_live_count(ebp)++;
			TargetListRequestRebuild();
			row = EntityAI_pool_index(edi);
			TimedEventRowClear(row);
			eax = 1u;
			return eax;
		}
		eax += 0x300u;
		esi++;
	} while ((int32_t)esi < (int32_t)ecx);
	esi = 0xFFFFFFFFu;
	if ((int32_t)ecx <= AIPool_live_count(ebp) || esi == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	ebx = ((esi * 3u) << 8) + ebp;
	ai = ebx;
	EntityAIInit(ai);
	edi = saved_entity_ai;
	source = edi;
	destination = ebx;
	EntityAI_pool_index(edi) = esi;
	EntityAI_update_stagger(edi) = x86_srem64((uint32_t)((int32_t)esi >> 31), esi, 0x19u);
	EntityAICopy(destination, source);
	AIPool_live_count(ebp)++;
	TargetListRequestRebuild();
	row = EntityAI_pool_index(edi);
	TimedEventRowClear(row);
	eax = 1u;
	return eax;
}

/* Copies a null-terminated string from source to destination, copies the word at source+0x100 to
   destination+0x100, and calls EntityAICopy to copy the data at source+0x104 to destination+0x104. */
void AIThemeCopy(uint32_t destination, uint32_t source)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0;

	edi = destination;
	if (edi != 0u)
	{
		esi = source;
		if (esi != 0u)
		{
			eax = esi;
			edx = edi - esi;
			do
			{
				ecx = MEM8(eax);
				MEM8(edx + eax) = ecx;
				eax++;
			} while (ecx != 0u);
			AITheme_number(edi) = AITheme_number(esi);
			source = esi + 0x104u;
			destination = edi + 0x104u;
			EntityAICopy(destination, source);
		}
	}
}

/* Finds a free entry in the table at 0x274FE0 (stride 0x404, sentinel 0xFFFFFFFF), copies new_theme into
   it with AIThemeCopy, stores the entry index at the entry's first word, and increments the counter at
   0x20DCEC. */
void AIThemesAdd(uint32_t new_theme)
{
	uint32_t destination = 0, eax = 0, ecx = 0, edi = 0, esi = 0, source = 0;

	ecx = new_theme;
	if (ecx == 0u)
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
	source = ecx;
	destination = esi + AIThemes_VA;
	AIThemeCopy(destination, source);
	eax = AIThemeCount;
	MEM32(esi + AITheme_number_VA(AIThemes_VA)) = edi;
	AIThemeCount = eax + 1u;
}

/* Reads one theme: its version, its name in 256 bytes, a word that says the values follow and 15 words,
   16 from version 2, into an EntityAI set up with EntityAIInit: behaviour +0x3C, +0x38, +0x34, +0x2C,
   attention_radius, +0x30, kind, activity_radius, +0x2AC, +0x2B0, +0x298 (2 read as -1), +0x29C, +0x2B4,
   battle_range (1000 when 0), bit 3 of +0 and +0x2A0, in the file's order. A theme whose behaviour is -1
   keeps its name alone. */
void AIThemeRead(uint32_t theme, uint32_t arg1, uint32_t file)
{
	uint8_t ecx_2 = 0;
	uint32_t ai = 0, bytes = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, file_2 = 0, flags = 0, ignored = 0, mask = 0, set = 0, to = 0;
	uint32_t saved_file = 0;

	g_esp = g_esp - 0x148u;
	saved_file = file;
	ebx = 0u;
	ebp = theme;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x44u) = 2u;
	MEM32(g_esp + 4u) = 0u;
	if (ebp != 0u)
	{
		esi = ebp + 0x104u;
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
		AITheme_number(ebp) = -1;
		edi = saved_file;
		to = g_esp + 0x44u;
		file_2 = edi;
		MEM8(AITheme_name_VA(ebp)) = ebx;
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
			edx = ebp - (g_esp + 0x48u);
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
		edx = ebp - (g_esp + 0x48u);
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

/* Resets every one of the 200 entries of the 0x404-byte table at 0x274EE0 through EntityAIInit and marks
   each free by writing 0xFFFFFFFF at offset 0x100. */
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

/* Gives the AI ai the theme of number theme_number: copies the theme's behaviour, ranges and the other
   values AIThemeRead filled (fourteen fields) into it, the owner's +0x184 from its +0x298, the number
   into theme, and AISetAimScatterFromSkill. EntityReadFromFile calls it with the number the level keeps
   for the entity, a spawner with its +0x498, and AISetThemeActionApply with the action's. */
uint32_t AISetTheme(uint32_t ai, uint32_t theme_number)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	ebx = theme_number;
	if ((int32_t)ebx < 0 || (int32_t)ebx >= 0xC8)
		edi = 0u;
	else
	{
		eax = ebx * 0x404u;
		if (MEM32(eax + AITheme_number_VA(AIThemes_VA)) == 0xFFFFFFFFu)
			edi = 0u;
		else
			edi = eax + AIThemes_VA;
	}
	esi = ai;
	if (esi == 0u || edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	EntityAI_behaviour(esi) = MEM32(edi + 0x140u);
	EntityAI_skill_tier(esi) = MEM32(edi + 0x13Cu);
	EntityAI_skill(esi) = MEM32(edi + 0x138u);
	EntityAI_group_limit(esi) = MEM32(edi + 0x130u);
	EntityAI_attention_radius(esi) = MEM32(edi + 0x128u);
	MEM32(esi + 0x30u) = MEM32(edi + 0x134u);
	EntityAI_transform(esi) = MEM32(edi + 0x3A0u);
	EntityAI_start_mode(esi) = MEM32(edi + 0x3A4u);
	EntityAI_activity_radius_BITS(esi) = MEM32(edi + 0x1A8u);
	EntityAI_battle_range(esi) = MEM32(edi + 0x12Cu);
	EntityAI_group_mode(esi) = MEM32(edi + 0x3B0u);
	EntityAI_group_spacing(esi) = MEM32(edi + 0x3B4u);
	ecx = MEM32(edi + 0x39Cu);
	if (ecx != 2u)
		EntityAI_team(esi) = ecx;
	else
		EntityAI_team(esi) = -1;
	Entity_side(eax) = EntityAI_team(esi);
	ai = esi;
	EntityAI_formation(esi) = MEM32(edi + 0x3B8u);
	EntityAI_theme(esi) = ebx;
	AISetAimScatterFromSkill(ai);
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

/* Adds the game object member to the child list at group if the list has fewer than 20 entries, storing
   it in the first empty slot and incrementing the count at offset 0x5C. */
uint32_t AIGroupAddMember(uint32_t group, uint32_t member)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = group;
	if (edx == 0u || AIGroup_count(edx) >= 0x14)
	{
		eax = 0u;
		return eax;
	}
	eax = 0u;
	ecx = edx + 8u;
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
		MEM32(edx + eax * 4u + 8u) = member;
		AIGroup_count(edx)++;
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Returns the child list element at index position in the list at group, setting the list's current
   index at offset 0x58, if the index is valid. */
uint32_t AIGroupGetMember(uint32_t group, uint32_t position)
{
	uint32_t eax = 0, ecx = 0;

	ecx = group;
	if (ecx != 0u)
	{
		eax = position;
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x14)
		{
			AIGroup_cursor(ecx) = eax;
			eax = MEM32(ecx + eax * 4u + 8u);
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Returns the first non-null child in the list at group, setting the list's current index at offset 0x58
   to that slot. */
uint32_t AIGroupGetFirstMember(uint32_t group)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = group;
	eax = 0u;
	if (edx == 0u)
		return eax;
	ecx = edx + 8u;
	do
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(edx) = eax;
			eax = MEM32(edx + eax * 4u + 8u);
			return eax;
		}
		eax++;
		ecx += 4u;
	} while ((int32_t)eax < 0x14);
	eax = 0u;
	return eax;
}

/* Returns the next non-null child after the list's current index at offset 0x58 in the list at group,
   updating the current index. */
uint32_t AIGroupGetNextMember(uint32_t group)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = group;
	if (edx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = AIGroup_cursor(edx) + 1u;
	if ((int32_t)eax >= 0x14)
	{
		eax = 0u;
		return eax;
	}
	ecx = edx + eax * 4u + 8u;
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
	AIGroup_cursor(edx) = eax;
	eax = MEM32(edx + eax * 4u + 8u);
	return eax;
}

/* Removes the game object member from the child list at group, detaching it from its parent at offset
   0x2A4 and clearing flags at offset 4, then decrementing the list count at offset 0x5C. */
uint32_t AIGroupRemoveMember(uint32_t group, uint32_t member)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	esi = group;
	edi = member;
	ebx = EntityAI_group(edi);
	eax = 0u;
	if (esi == 0u)
		return eax;
	ecx = 0u;
	edx = esi + 8u;
	while (MEM32(edx) != edi)
	{
		edx += 4u;
		ecx++;
		if ((int32_t)ecx >= 0x14)
			return eax;
	}
	if (ecx == 0xFFFFFFFFu)
		return eax;
	if (ebx != eax)
	{
		AIGroup_leads(ebx) = 1;
		AIGroup_parent(ebx) = eax;
	}
	EntityAI_state_flags(edi) &= ~0x81u;
	if ((int32_t)eax <= (int32_t)ecx && (int32_t)ecx < 0x14)
	{
		MEM32(esi + ecx * 4u + 8u) = eax;
		AIGroup_count(esi)--;
	}
	eax = 1u;
	return eax;
}

/* Clears the child list at group by iterating all 20 slots, removing each non-null entry via
   AIGroupRemoveMember if its handle at offset 0x44 is valid, and resets the count and current index. */
uint32_t AIGroupClear(uint32_t eax, uint32_t group)
{
	uint32_t ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, member = 0;

	ebx = group;
	if (ebx == 0u)
		return eax;
	edi = 0u;
	esi = ebx + 8u;
	do
	{
		eax = MEM32(esi);
		if (eax == 0u)
		{
			if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
			{
				MEM32(esi) = 0u;
				AIGroup_count(ebx)--;
			}
		}
		else
		{
			handle = MEM32(eax + 0x44u);
			x86_call(ObjectHandleIsAlive, 0x0009D45Fu, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax == 0u)
			{
				if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
				{
					MEM32(esi) = 0u;
					AIGroup_count(ebx)--;
				}
			}
			else
			{
				member = MEM32(esi);
				group = ebx;
				eax = AIGroupRemoveMember(group, member);
			}
		}
		edi++;
		esi += 4u;
	} while ((int32_t)edi < 0x14);
	AIGroup_count(ebx) = 0;
	AIGroup_cursor(ebx) = -1;
	AIGroup_formation(ebx) = 0;
	AIGroup_place_function(ebx) = 0u;
	return eax;
}

/* Initializes the entry allocated by PoolEntryAllocate: sets field 0 to 1, zeroes the fields at
   0x60-0x68, 0x78, 0x9C-0xA4 and the eight dwords at 0x7C, stores 5000.0 at 0x70 and 50000.0 at 0x74,
   sets 0xAC to 1, and clears the child list with AIGroupClear. */
uint32_t PoolEntryInitialize(uint32_t group_entry)
{
	uint32_t eax = 0, edx = 0, group = 0;

	edx = group_entry;
	eax = 0u;
	if (edx == 0u)
		return eax;
	AIGroup_leads(edx) = 1;
	AIGroup_mode(edx) = eax;
	AIGroup_unused_words(edx)[3] = eax;
	AIGroup_radius_BITS(edx) = 0x47435000u;
	AIGroup_assign_roles(edx) = eax;
	AIGroup_spacing_BITS(edx) = 0x459C4000u;
	AIGroup_formation(edx) = eax;
	AIGroup_place_function(edx) = eax;
	AIGroup_in_use(edx) = eax;
	AIGroup_unused_words(edx)[0] = eax;
	AIGroup_unused_words(edx)[1] = eax;
	AIGroup_unused_words(edx)[2] = eax;
	AIGroup_state(edx) = 1;
	AIGroup_parent(edx) = eax;
	x86_rep_stos32(edx + 0x7Cu, eax, 8u);
	group = edx;
	return AIGroupClear(eax, group);
}

/* Finds the group's first non-empty slot entry, stores its index at +0x58, then copies that entry's flag
   2 (FlagsSetMask) and its field 0x50 onto the given entity and, when the slot entry's AIGetState
   differs from the entity's, clears bit 0x80, sets the state with AIRequestState and notifies
   AIAnswerStateRequest with the game object from GameObjectFromHandle. */
void AIGroupCopyLeaderState(uint32_t ai_group, uint32_t member)
{
	uint32_t ai = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_3 = 0, mask = 0, next_state = 0, set = 0;

	edx = ai_group;
	if (edx == 0u)
		return;
	edi = member;
	if (edi == 0u)
		return;
	eax = 0u;
	ecx = edx + 8u;
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 0x14)
			return;
	}
	AIGroup_cursor(edx) = eax;
	esi = MEM32(edx + eax * 4u + 8u);
	if (esi == 0u)
		return;
	set = MEM32(esi) & 2u;
	mask = 2u;
	flags = edi;
	FlagsSetMask(flags, mask, set);
	ai = edi;
	EntityAI_detail(edi) = MEM32(esi + 0x50u);
	eax = AIGetBehaviourInstance(ai);
	if (eax == 0u)
		return;
	ai = esi;
	eax = AIGetState(ai);
	ai = edi;
	ebx = eax;
	eax = AIGetState(ai);
	if (eax == ebx)
		return;
	ai = esi;
	EntityAI_state_flags(edi) &= ~0x80u;
	eax = AIGetState(ai);
	next_state = eax;
	ai = edi;
	AIRequestState(eax, ai, next_state);
	eax = EntityAI_owner(edi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
	}
	else
		eax = GameObjectLastObject;
	entity = eax;
	ai = edi;
	x86_call(AIAnswerStateRequest, 0x0009D5E7u, 2, ai, entity);
	EntityAI_state_flags(edi) |= 0x80u;
}

/* Finds the group's first non-empty slot entry, resolves its game object with GameObjectFromHandle and
   its target handle with ObjectGetTargetHandle, then calls GameObjectSetTargetHandle on each child
   returned by AIGroupGetNextMember, cycling through the object's handle list at offset 0x1A0 (count at
   +4) and falling back to the single target handle when that count is zero. */
void AIGroupSetMemberTargets(uint32_t group)
{
	uint16_t ecx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, target_handle = 0;

	ebx = group;
	ebp = 0u;
	if (ebx == 0u || (uint32_t)AIGroup_mode(ebx) == 0u)
		return;
	eax = 0u;
	ecx = ebx + 8u;
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 4u;
		if ((int32_t)eax >= 0x14)
			return;
	}
	AIGroup_cursor(ebx) = eax;
	edi = MEM32(ebx + eax * 4u + 8u);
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
		eax = ObjectGetTargetHandle(entity);
		esi += 0x1A0u;
		edi = eax;
		if (esi != 0u)
		{
			group = ebx;
			eax = AIGroupGetNextMember(group);
			if (eax == 0u)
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
				object = eax;
				GameObjectSetTargetHandle(object, target_handle);
				group = ebx;
				eax = AIGroupGetNextMember(group);
			} while (eax != 0u);
		}
	}
}

/* Gives each entity of a group's 20 slots (the group's +8) its role at +0x2A8, which AIGroupUpdate picks
   its handler by: a role of 2 to 7 is kept, any other becomes 0, and the entities with none then get 1
   (the first), 3 (the next five) and 6 (the rest). */
void AIGroupAssignRoles(uint32_t group_record)
{
	bool L_09D754 = false, leave_loop = false;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	edx = group_record;
	g_esp = g_esp - 0x20u;
	if (edx == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	eax = 0u;
	x86_rep_stos32(g_esp, 0u, 8u);
	edi = edx + 8u;
	ecx = edi;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			MEM32(edx + 0x58u) = eax;
			esi = MEM32(edx + eax * 4u + 8u);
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
	eax = MEM32(edx + 0x58u) + 1u;
	if ((int32_t)eax < 0x14)
	{
		ecx = edx + eax * 4u + 8u;
		do
		{
			if (MEM32(ecx) != 0u)
			{
				MEM32(edx + 0x58u) = eax;
				eax = MEM32(edx + eax * 4u + 8u);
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
						eax = MEM32(edx + 0x58u) + 1u;
						if ((int32_t)eax >= 0x14)
						{
							leave_loop = true;
							break;
						}
						ecx = edx + eax * 4u + 8u;
						do
						{
							if (MEM32(ecx) != 0u)
							{
								MEM32(edx + 0x58u) = eax;
								eax = MEM32(edx + eax * 4u + 8u);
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
			MEM32(edx + 0x58u) = eax;
			break;
		}
		ecx += 4u;
		eax++;
	} while ((int32_t)eax < 0x14);
	eax = MEM32(edx + 0x58u) + 1u;
	if ((int32_t)eax >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	ecx = edx + eax * 4u + 8u;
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
	MEM32(edx + 0x58u) = eax;
	eax = MEM32(edx + eax * 4u + 8u);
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
		eax = MEM32(edx + 0x58u) + 1u;
		if ((int32_t)eax >= 0x14)
			break;
		ecx = edx + eax * 4u + 8u;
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
		MEM32(edx + 0x58u) = eax;
		eax = MEM32(edx + eax * 4u + 8u);
	} while (eax != 0u);
	g_esp = g_esp + 0x20u;
}

/* Walks the child list at +8, counts each child's +0x2A8 index value into a local 1..7 table, clears
   values outside 1..7, and then gives every cleared child a new index ? the first child 1, the others 7. */
void AIGroupAssignRolesSecondary(uint32_t group)
{
	bool L_09D8E5 = false, leave_loop = false;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	edx = group;
	g_esp = g_esp - 0x20u;
	if (edx == 0u)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	eax = 0u;
	x86_rep_stos32(g_esp, 0u, 8u);
	edi = edx + 8u;
	ecx = edi;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			MEM32(edx + 0x58u) = eax;
			esi = MEM32(edx + eax * 4u + 8u);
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
	eax = MEM32(edx + 0x58u) + 1u;
	if ((int32_t)eax < 0x14)
	{
		ecx = edx + eax * 4u + 8u;
		do
		{
			if (MEM32(ecx) != 0u)
			{
				MEM32(edx + 0x58u) = eax;
				eax = MEM32(edx + eax * 4u + 8u);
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
						eax = MEM32(edx + 0x58u) + 1u;
						if ((int32_t)eax >= 0x14)
						{
							leave_loop = true;
							break;
						}
						ecx = edx + eax * 4u + 8u;
						do
						{
							if (MEM32(ecx) != 0u)
							{
								MEM32(edx + 0x58u) = eax;
								eax = MEM32(edx + eax * 4u + 8u);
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
			MEM32(edx + 0x58u) = eax;
			break;
		}
		ecx += 4u;
		eax++;
	} while ((int32_t)eax < 0x14);
	eax = MEM32(edx + 0x58u) + 1u;
	if ((int32_t)eax >= 0x14)
	{
		g_esp = g_esp + 0x20u;
		return;
	}
	ecx = edx + eax * 4u + 8u;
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
	MEM32(edx + 0x58u) = eax;
	eax = MEM32(edx + eax * 4u + 8u);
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
		eax = MEM32(edx + 0x58u) + 1u;
		if ((int32_t)eax >= 0x14)
			break;
		ecx = edx + eax * 4u + 8u;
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
		MEM32(edx + 0x58u) = eax;
		eax = MEM32(edx + eax * 4u + 8u);
	} while (eax != 0u);
	g_esp = g_esp + 0x20u;
}

/* resets the list's +0x58 index to 0, resolves the entity from the handle at member+0x44 with
   GameObjectFromHandle (or GameObjectLastObject), calls AIRunUnscheduledRules, and invokes
   TimedEventsDeliverDueTo with the list's +0x4C timer list. */
uint32_t AIGroupMemberRunRules(uint32_t group, uint32_t member)
{
	uint32_t ai = 0, eax = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, row = 0;

	eax = group;
	if (eax != 0u)
	{
		esi = member;
		AIGroup_cursor(eax) = 0;
		if (esi == 0u)
			return eax;
		eax = EntityAI_owner(esi);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		entity = eax;
		ai = esi;
		AIRunUnscheduledRules(ai, entity);
		eax = EntityAI_pool_index(esi);
		row = eax;
		object_handle = EntityAI_owner(esi);
		eax = TimedEventsDeliverDueTo(eax, object_handle, row);
	}
	return eax;
}

/* Finds the first free 0xB0-byte entry in the 0x2734C0 pool of 0x26 entries, stores it in the object's
   0x2A4 field, calls PoolEntryInitialize on it and marks the entry's 0x27355C flag used. */
void PoolEntryAllocate(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, esi = 0, group_entry = 0;

	esi = 0u;
	eax = AIGroup_in_use_VA(AIGroups_VA);
	do
	{
		if (MEM32(eax) == 0u)
		{
			ecx = ai;
			if (ecx == 0u || (int32_t)esi < 0 || (int32_t)esi >= 0x26)
				return;
			esi = esi * 0xB0u;
			eax = esi + AIGroups_VA;
			group_entry = eax;
			EntityAI_group(ecx) = eax;
			PoolEntryInitialize(group_entry);
			MEM32(esi + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
			return;
		}
		esi++;
		eax += 0xB0u;
	} while ((int32_t)eax < 0x274F7C);
	esi = 0xFFFFFFFFu;
	ecx = ai;
	if (ecx == 0u || (int32_t)esi < 0 || (int32_t)esi >= 0x26)
		return;
	esi = esi * 0xB0u;
	eax = esi + AIGroups_VA;
	group_entry = eax;
	EntityAI_group(ecx) = eax;
	PoolEntryInitialize(group_entry);
	MEM32(esi + AIGroup_in_use_VA(AIGroups_VA)) = 1u;
}

/* Returns -1, 0 or 1 by comparing the floats at the two given pointers, and 0 when either pointer is
   null or the floats are equal. */
uint32_t FloatCompare(uint32_t first, uint32_t second)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = first;
	if (edx == 0u)
	{
		eax = 0u;
		return eax;
	}
	ecx = second;
	if (ecx == 0u || FLOAT_AT(edx) == FLOAT_AT(ecx))
	{
		eax = 0u;
		return eax;
	}
	if (FLOAT_AT(edx) < FLOAT_AT(ecx))
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	if (!(FLOAT_AT(edx) > FLOAT_AT(ecx)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Sets the child list's kind field 0xA0 and data pointer 0xA4 from the owning entity's field at 0x2B4
   (values 1..6 map to kinds 1,2,3,4,6,0), clearing both when the value is out of range. */
void AIGroupSetFormation(uint32_t group, uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	eax = group;
	edx = 0u;
	if (eax == 0u)
		return;
	ecx = ai;
	if (ecx == edx)
		return;
	ecx = EntityAI_formation(ecx) - 1u;
	if (ecx > 5u)
	{
		AIGroup_formation(eax) = edx;
		AIGroup_place_function(eax) = edx;
		return;
	}
	switch (ecx)
	{
	case 0:
		AIGroup_formation(eax) = 1;
		AIGroup_place_function(eax) = edx;
		return;
	case 1:
		AIGroup_formation(eax) = 2;
		AIGroup_place_function(eax) = 0xF6320u;
		return;
	case 2:
		AIGroup_formation(eax) = 3;
		AIGroup_place_function(eax) = 0xF6350u;
		return;
	case 3:
		AIGroup_formation(eax) = 4;
		AIGroup_place_function(eax) = 0xF6380u;
		return;
	case 5:
		AIGroup_formation(eax) = 6;
		AIGroup_place_function(eax) = 0xF63B0u;
		return;
	case 4:
		AIGroup_formation(eax) = edx;
		AIGroup_place_function(eax) = edx;
		return;
	}
}

/* Walks the child list's 20 slots from the index at 0x58 and removes the first child whose handle at
   0x44 equals owner_handle by clearing its slot and decrementing the count at 0x5C. */
void AIGroupRemoveMemberByHandle(uint32_t group, uint32_t owner_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0;

	ecx = group;
	ebx = 0u;
	if (ecx == 0u)
		return;
	eax = 0u;
	edx = ecx + 8u;
	do
	{
		if (MEM32(edx) != 0u)
		{
			AIGroup_cursor(ecx) = eax;
			break;
		}
		eax++;
		edx += 4u;
	} while ((int32_t)eax < 0x14);
	eax = AIGroup_cursor(ecx) + 1u;
	if ((int32_t)eax >= 0x14)
		return;
	edx = ecx + eax * 4u + 8u;
	while (MEM32(edx) == 0u)
	{
		eax++;
		edx += 4u;
		if ((int32_t)eax >= 0x14)
			return;
	}
	AIGroup_cursor(ecx) = eax;
	eax = MEM32(ecx + eax * 4u + 8u);
	if (eax == 0u)
		return;
	edi = owner_handle;
	do
	{
		if (ebx != 0u)
			break;
		if (MEM32(eax + 0x44u) == edi)
		{
			eax = AIGroup_cursor(ecx);
			ebx = 1u;
			if ((int32_t)eax >= 0 && (int32_t)eax < 0x14)
			{
				MEM32(ecx + eax * 4u + 8u) = 0u;
				AIGroup_count(ecx)--;
			}
		}
		eax = AIGroup_cursor(ecx) + 1u;
		if ((int32_t)eax >= 0x14)
			break;
		edx = ecx + eax * 4u + 8u;
		while (MEM32(edx) == 0u)
		{
			eax++;
			edx += 4u;
			if ((int32_t)eax >= 0x14)
				return;
		}
		AIGroup_cursor(ecx) = eax;
		eax = MEM32(ecx + eax * 4u + 8u);
	} while (eax != 0u);
}

/* For each child of the list at group from slot 1 up to the count at 0x5C, calls AIGroupRemoveMember and
   re-adds it with AIGroupJoin, guarded by member being non-null. */
void AIGroupRebuild(uint32_t member, uint32_t group)
{
	uint32_t ai_group = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, group_2 = 0, member_2 = 0;

	if (member != 0u)
	{
		ebx = group;
		if (ebx != 0u)
		{
			esi = 1u;
			if (AIGroup_count(ebx) <= 1)
				return;
			ebp = ebx + 0xCu;
			do
			{
				if ((int32_t)esi >= 0 && (int32_t)esi < 0x14)
				{
					AIGroup_cursor(ebx) = esi;
					edi = MEM32(ebp);
					if (edi != 0u)
					{
						member_2 = edi;
						group_2 = ebx;
						AIGroupRemoveMember(group_2, member_2);
						member_2 = edi;
						ai_group = ebx;
						AIGroupJoin(ai_group, member_2);
					}
				}
				ebp += 4u;
				esi++;
			} while ((int32_t)esi < AIGroup_count(ebx));
		}
	}
}

/* Clears the child list at +0x2A4 with AIGroupClear and then releases it with PoolEntryInitialize,
   zeroing the +0x2A4 pointer. */
uint32_t AIGroupDestroy(uint32_t eax, uint32_t ai)
{
	uint32_t esi = 0, group = 0, group_entry = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = EntityAI_group(esi);
		if (eax != 0u)
		{
			group = eax;
			AIGroupClear(eax, group);
			eax = EntityAI_group(esi);
			if (eax != 0u)
			{
				group_entry = eax;
				eax = PoolEntryInitialize(group_entry);
				EntityAI_group(esi) = 0u;
			}
		}
	}
	return eax;
}

/* Detaches member through AIGroupRebuild, adds it to ai_group with AIGroupAddMember, records ai_group in
   the child list found at member+0x2A4's field 0xA8, and sets member's flag 0x80. */
void AIGroupJoin(uint32_t ai_group, uint32_t member)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, group = 0, group_2 = 0, member_2 = 0;

	esi = member;
	if (esi == 0u)
		return;
	edi = ai_group;
	group = edi;
	member_2 = esi;
	AIGroupRebuild(member_2, group);
	member = esi;
	group_2 = edi;
	eax = AIGroupAddMember(group_2, member);
	ecx = EntityAI_group(esi);
	if (eax != 0u && ecx != 0u)
	{
		AIGroup_leads(ecx) = 0;
		AIGroup_parent(ecx) = edi;
	}
	EntityAI_state_flags(esi) |= 0x80u;
}

/* Updates a group of up to 0x14 slot entities: selects a target slot entity whose AIGetStateCategory is
   2 and assigns it with GameObjectSetTargetHandle and AIRequestState, sets the group state at +0xAC to 2
   or 1 depending on the slot flag 0x80000, then switches on the group mode at +0xA0 to attach slots to a
   game object with AIActionStop (or
   EntityStartMoveToPoint/EntityReplaceTurnSteering/EntityReplaceFollowAtOffsetSteering), calling
   AIGroupSetMemberTargets and AIGroupCopyLeaderState per slot and the per-slot handler table at +0x7C
   indexed by the slot entity's +0x2A8. */
void AIGroupUpdate(uint32_t group_record)
{
	uint32_t ai = 0, ai_group = 0, arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, entity_record = 0, esi = 0, followed_handle = 0, group = 0, handle = 0, ignored = 0, ignored_2 = 0, member = 0, next_state = 0, object = 0, offset = 0, position = 0, radius_scale = 0, speed = 0, target_handle = 0, target_handle_2 = 0, use_point = 0;
	uint32_t saved_ebp = 0, saved_eax_2 = 0, saved_eax = 0, saved_group_record = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	saved_group_record = group_record;
	ebx = group_record;
	if (ebx == 0u || (uint32_t)AIGroup_mode(ebx) == 0u)
		return;
	eax = 0u;
	ecx = ebx + 8u;
	for (;;)
	{
		if (MEM32(ecx) != 0u)
		{
			AIGroup_cursor(ebx) = eax;
			eax = MEM32(ebx + eax * 4u + 8u);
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
		edi = ebx + 0xCu;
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
					x86_call(ObjectHandleIsAlive, 0x0009DDCEu, 1, handle);
					eax = g_eax;
					ignored = g_ecx;
					ignored_2 = g_edx;
					if (eax == 0u)
						break;
					esi = MEM32(esi + 0xBCu);
					if (esi == 0u)
						break;
					target_handle_2 = esi;
					esi = saved_eax;
					object = esi;
					GameObjectSetTargetHandle(object, target_handle_2);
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
	eax = ebx + 0xCu;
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
			AIGroup_state(ebx) = 1;
			break;
		}
		AIGroup_state(ebx) = 2;
		break;
	}
	ebp = saved_eax;
	MEM32(ebp + 4u) = MEM32(ebp + 4u) & ~1u;
	if ((uint32_t)AIGroup_mode(ebx) != 0u)
	{
		eax = MEM32(ebp + 0x2A8u);
		if ((int32_t)eax > 0 && (int32_t)eax < 8)
		{
			eax = MEM32(ebx + eax * 4u + 0x7Cu);
			if (eax != 0u)
			{
				arg1 = ebp;
				arg0 = ebx;
				x86_icall(eax, 0x0009DE54u, 0x0009DE56u, 2, arg0, arg1);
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
				x86_call(AIAnswerStateRequest, 0x0009DE7Du, 2, ai, entity);
			}
		}
	}
	group = ebx;
	AIGroupSetMemberTargets(group);
	esi = ebx + 0xCu;
	edi = 0x13u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			member = eax;
			ai_group = ebx;
			AIGroupCopyLeaderState(ai_group, member);
		}
		t1 = edi;
		edi = t1 - 1u;
		esi += 4u;
	} while (t1 != 1u);
	eax = AIGroup_state(ebx);
	if (eax != 1u)
	{
		if (eax == 2u)
		{
			eax = 1u;
			if (AIGroup_count(ebx) > 1)
			{
				edx = ebx + 0xCu;
				do
				{
					if ((int32_t)eax >= 0 && (int32_t)eax < 0x14)
					{
						AIGroup_cursor(ebx) = eax;
						ecx = MEM32(edx);
						if (ecx != 0u)
							MEM32(ecx + 4u) = MEM32(ecx + 4u) & ~1u;
					}
					edx += 4u;
					eax++;
				} while ((int32_t)eax < AIGroup_count(ebx));
			}
		}
	}
	else
	{
		eax = TimedEventsTime;
		if (MEM32(ebp + 0x2B8u) + 0x294u < eax)
		{
			MEM32(ebp + 0x2B8u) = eax;
			eax = AIGroup_formation(ebx) - 1u;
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
					edx = ebx + 0xCu;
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
						group = ebx;
						ebx = AIGroupSpreadMembers(ebx, ebp, esi, edi, group);
						esi = ebx + 0xCu;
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
						esi = ebx + 0xCu;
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
					edi = saved_group_record;
					eax = edi + 0xCu;
					ebx = 1u;
					ebp = 0u;
					saved_eax_2 = eax;
					do
					{
						esi = MEM32(eax);
						if (esi != 0u)
						{
							MEM32(esi + 4u) = MEM32(esi + 4u) | 1u;
							eax = AIGroup_place_function(edi);
							if (eax != 0u)
							{
								arg2 = ebp;
								arg1 = ebx;
								arg0 = edi;
								x86_icall(eax, 0x0009E02Eu, 0x0009E030u, 3, arg0, arg1, arg2);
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
									edi = saved_group_record;
								}
							}
						}
						eax = saved_eax_2 + 4u;
						ebx++;
						saved_eax_2 = eax;
					} while ((int32_t)ebx < 0x14);
					ebx = saved_group_record;
					break;
				case 4:
					break;
				}
			}
		}
	}
	edi = 1u;
	if ((int32_t)MEM32(ebx + 0x5Cu) <= 1)
		return;
	ebp = ebx + 0xCu;
	do
	{
		if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
		{
			MEM32(ebx + 0x58u) = edi;
			esi = MEM32(ebp);
			if (esi != 0u && MEM32(ebx + 4u) != 0u)
			{
				eax = MEM32(esi + 0x2A8u);
				if ((int32_t)eax > 0 && (int32_t)eax < 8)
				{
					eax = MEM32(ebx + eax * 4u + 0x7Cu);
					if (eax != 0u)
					{
						arg1 = esi;
						arg0 = ebx;
						x86_icall(eax, 0x0009E138u, 0x0009E13Au, 2, arg0, arg1);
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
						x86_call(AIAnswerStateRequest, 0x0009E161u, 2, ai, entity);
					}
				}
			}
		}
		ebp += 4u;
		edi++;
	} while ((int32_t)edi < (int32_t)MEM32(ebx + 0x5Cu));
}

/* Returns nonzero when the group at group is valid (group+4 set), its parent pointer at +0xA8 is null or
   the parent's state at +0xAC is not 2, and its first field is zero; AIGroupRefreshNearby and
   AIGroupRefreshByGroupId use it as a guard before acting on the group. */
uint32_t AIIsHeldByGroup(uint32_t group)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ecx = 0;

	ecx = group;
	if (ecx != 0u && (uint32_t)AIGroup_mode(ecx) != 0u)
	{
		eax = AIGroup_parent(ecx);
		if (eax == 0u || (uint32_t)AIGroup_state(eax) != 2u)
		{
			zero = (uint32_t)AIGroup_leads(ecx) == 0u;
			eax = zero;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Builds a 20-entry array of each entity's distance from the position of the list's first entity
   (positions fetched with GameObjectCopyVector and GameObjectFromHandle), sorts the array with
   crt_qsort, and writes the reordered entity pointers back into the caller's list. */
uint32_t AIGroupSortNearestFirst(uint32_t edi, uint32_t group)
{
	uint32_t base = 0, compare = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, out = 0, size = 0;
	uint32_t stack_10C = 0, stack = 0, stack_114 = 0, saved_ebp = 0, saved_edi = 0, saved_group = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0x108u;
	saved_group = group;
	edx = group;
	esi = 0u;
	if (edx == 0u)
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
	ebp = edx + 8u;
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
	GameObjectCopyVector(object, out);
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
			GameObjectCopyVector(object, out);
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

/* Finds the child of the entity whose position (filled by GameObjectCopyVector) is nearest to the
   reference position, comparing distances over the 20 child slots, and returns the nearest child's
   index. */
uint32_t AIGroupFindNearestMember(uint32_t group, uint32_t reference_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, out = 0;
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
	edi = reference_index;
	eax = MEM32(MEM32(ebp + edi * 4u + 8u) + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	out = g_esp + 0xCu;
	object = eax;
	GameObjectCopyVector(object, out);
	stack_200000 = 0u;
	do
	{
		if ((int32_t)edi >= 0 && (int32_t)edi < 0x14)
		{
			MEM32(ebp + 0x58u) = edi;
			esi = MEM32(ebp + edi * 4u + 8u);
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
				GameObjectCopyVector(object, out);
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

/* Maintains the object's list of up to 20 nearby entities (slots at +8, count at +0x5C, cursor at
   +0x58), dropping entries whose ObjectHandleIsAlive is zero or whose position (read via
   GameObjectCopyVector) is beyond the radius at +0x74, then scanning the global table at 0x2AEB60 with
   EntityAIPoolGet for new candidates whose distance (VectorDistance) is within +0x70 and adding them
   (AIGroupJoin) up to 10. */
void AIGroupRefreshNearby(uint32_t ebx, uint32_t esi, uint32_t group, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t edi = *p_edi;
	bool L_09E5C2 = false, leave_loop = false;
	uint32_t a = 0, ai_group = 0, ai_number = 0, b = 0, eax = 0, ebp = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, member = 0, object = 0, out = 0, pool = 0;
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
	eax = AIGroupGetFirstMember(group);
	ecx = GameObjectLastHandle;
	ebx_2 = eax;
	eax = EntityAI_owner(ebx_2);
	g_esp = g_esp + 4u;
	MEM32(g_esp + 0x18u) = ebx_2;
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		esi_2 = GameObjectLastObject;
	ecx = EntityAI_owner(ebx_2);
	eax = g_esp + 0x30u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	object = MEM32(g_esp + 4u);
	out = MEM32(g_esp + 8u);
	GameObjectCopyVector(object, out);
	ebp = MEM32(MEM32(MEM32(esi_2) + 0xE8u));
	ecx = MEM32(esi_2 + 0x184u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	MEM32(g_esp + 0x30u) = ebp;
	MEM32(g_esp + 0x2Cu) = ecx;
	group = MEM32(g_esp);
	eax = AIGroupGetNextMember(group);
	esi_2 = eax;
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
				eax = x86_call(ObjectHandleIsAlive, 0x0009E5E9u, 0);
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
						GameObjectCopyVector(object, out);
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
		EntityAIPoolGet(pool, ai_number, &eax, &ignored);
		esi_2 = eax;
		g_esp = g_esp + 8u;
		if (esi_2 != 0u)
		{
			eax = EntityAI_owner(esi_2);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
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
				MEM32(g_esp) = EntityAI_owner(esi_2);
				eax = x86_call(ObjectHandleIsAlive, 0x0009E739u, 0);
				g_esp = g_esp + 4u;
				if (eax != 0u && (uint32_t)EntityAI_pool_index(esi_2) != MEM32(ebx_2 + 0x4Cu))
				{
					ebx_2 = MEM32(ebx_2 + 0x2Cu);
					if (EntityAI_group_limit(esi_2) < (int32_t)ebx_2)
					{
						ebp = EntityAI_group(esi_2);
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ebp;
						group = MEM32(g_esp);
						eax = AIIsHeldByGroup(group);
						g_esp = g_esp + 4u;
						if (eax == 0u)
						{
							ecx = MEM32(g_esp + 0x40u);
							if (MEM32(g_esp + 0x1Cu) == MEM32(ecx + 0x184u) && MEM32(g_esp + 0x20u) == MEM32(MEM32(MEM32(ecx) + 0xE8u)) && (uint32_t)AIGroup_leads(ebp) != 0u)
							{
								eax = ebx_2;
								if ((int32_t)ebx_2 >= 0xA)
									eax = 0xAu;
								if ((int32_t)(AIGroup_count(ebp) + MEM32(edi_2 + 0x5Cu)) <= (int32_t)eax)
								{
									eax = g_esp + 0x24u;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = eax;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = ecx;
									g_esp = g_esp - 4u;
									MEM32(g_esp) = EntityAI_owner(esi_2);
									object = MEM32(g_esp + 4u);
									out = MEM32(g_esp + 8u);
									GameObjectCopyVector(object, out);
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
										MEM32(g_esp) = esi_2;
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

/* Rebuilds an entity's child list: removes children whose 0x2E4 differs from the first child's via
   AIGroupRemoveMember after testing each with ObjectHandleIsAlive, then adds entities taken from the
   0x2AEB60 table with EntityAIPoolGet through AIGroupJoin, and finally calls the entity's 0x78 callback. */
void AIGroupRefreshByGroupId(uint32_t group)
{
	bool L_09E880 = false, leave_loop = false;
	uint32_t ai_group = 0, ai_number = 0, arg0 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, member = 0, pool = 0;
	uint32_t stack = 0, stack_8 = 0, stack_200000 = 0;

	stack_200000 = group;
	edi = stack_200000;
	ebp = 0u;
	if (edi == 0u || EntityAI_state_flags(edi) == ebp || (int32_t)EntityAI_destination_BITS(edi)[1] <= (int32_t)ebp)
		return;
	group = edi;
	eax = AIGroupGetFirstMember(group);
	ebx = eax;
	eax = EntityAI_owner(ebx);
	stack_200000 = ebx;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	group = edi;
	stack = Entity_side(eax);
	eax = AIGroupGetNextMember(group);
	esi = eax;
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
				x86_call(ObjectHandleIsAlive, 0x0009E89Du, 1, handle);
				eax = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
				if (eax == 0u)
				{
					eax = EntityAI_destination_BITS(edi)[0];
					if ((int32_t)ebp <= (int32_t)eax && (int32_t)eax < 0x14)
					{
						MEM32(edi + eax * 4u + 8u) = ebp;
						EntityAI_destination_BITS(edi)[1]--;
					}
				}
				if (MEM32(esi + 0x2E4u) != (uint32_t)EntityAI_group_id(ebx))
				{
					member = esi;
					group = edi;
					AIGroupRemoveMember(group, member);
				}
				eax = EntityAI_destination_BITS(edi)[0] + 1u;
				if ((int32_t)eax >= 0x14)
				{
					leave_loop = true;
					break;
				}
				ecx = edi + eax * 4u + 8u;
				do
				{
					if (MEM32(ecx) != ebp)
					{
						EntityAI_destination_BITS(edi)[0] = eax;
						esi = MEM32(edi + eax * 4u + 8u);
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
		ecx = EntityAI_destination_BITS(edi)[1];
		if ((int32_t)ecx >= 0xA)
			break;
		eax = EntityAI_group_limit(ebx);
		if ((int32_t)eax >= 0xA)
			eax = 0xAu;
		if ((int32_t)eax <= (int32_t)ecx)
			break;
		ai_number = edx;
		pool = EntityAIs_VA;
		EntityAIPoolGet(pool, ai_number, &eax, &ignored);
		esi = eax;
		if (esi != 0u)
		{
			eax = EntityAI_owner(esi);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				ebp = eax;
			}
			else
				ebp = GameObjectLastObject;
			if (ebp != 0u)
			{
				handle = EntityAI_owner(esi);
				x86_call(ObjectHandleIsAlive, 0x0009E970u, 1, handle);
				eax = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
				if (eax != 0u && (uint32_t)EntityAI_pool_index(esi) != (uint32_t)EntityAI_pool_index(ebx))
				{
					ebx = EntityAI_group_limit(ebx);
					if (EntityAI_group_limit(esi) < (int32_t)ebx && stack == (uint32_t)Entity_side(ebp))
					{
						ebp = EntityAI_group(esi);
						group = ebp;
						eax = AIIsHeldByGroup(group);
						if (eax == 0u)
						{
							if ((int32_t)ebx >= 0xA)
								ebx = 0xAu;
							if ((int32_t)(AIGroup_count(ebp) + EntityAI_destination_BITS(edi)[1]) <= (int32_t)ebx && (uint32_t)EntityAI_group_id(esi) == MEM32(stack_200000 + 0x2E4u))
							{
								member = esi;
								ai_group = edi;
								AIGroupJoin(ai_group, member);
							}
						}
					}
					ebx = stack_200000;
				}
			}
		}
		edx = stack_8 + 1u;
		stack_8 = edx;
	} while ((int32_t)edx < 0x14);
	eax = EntityAI_assigned_target_position_BITS(edi)[1];
	if (eax != 0u)
	{
		arg0 = edi;
		x86_icall(eax, 0x0009E9F6u, 0x0009E9F8u, 1, arg0);
	}
}

/* For an entity with children, calls AIIsHeldByGroup and then dispatches the refresh on the first
   child's 0x2E0 mode: AIGroupRefreshNearby when it is zero and AIGroupRefreshByGroupId when it is one. */
void AIGroupRefresh(uint32_t ebx, uint32_t group, uint32_t *p_ebp, uint32_t *p_edi)
{
	uint32_t eax = 0, esi = 0;

	esi = group;
	if (esi == 0u || (uint32_t)AIGroup_mode(esi) == 0u || AIGroup_count(esi) <= 0)
		return;
	group = esi;
	eax = AIIsHeldByGroup(group);
	if (eax != 0u)
		return;
	group = esi;
	eax = AIGroupGetFirstMember(group);
	eax = EntityAI_group_refresh(eax);
	if (eax == 0u)
	{
		group = esi;
		AIGroupRefreshNearby(ebx, esi, group, p_ebp, p_edi);
		return;
	}
	if (eax != 1u)
		return;
	group = esi;
	AIGroupRefreshByGroupId(group);
}

/* Initializes an entity's child-list container in mode 1, installing callbacks at 0x78/0x80/0x88/0x94,
   marking the entity active and calling AIGroupJoin and AIGroupAssignRoles. */
void AIGroupInitPrimary(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, edi = 0, esi = 0, group_record = 0;

	esi = group;
	if (esi != 0u)
	{
		edi = member;
		member = edi;
		ai_group = esi;
		AIGroup_role_handlers(esi)[1] = 0x9E1C0u;
		AIGroup_role_handlers(esi)[3] = 0x9D9F0u;
		AIGroup_role_handlers(esi)[6] = 0x9D9F0u;
		AIGroup_assign_roles(esi) = 0x9D6F0u;
		AIGroup_mode(esi) = 1;
		AIGroupJoin(ai_group, member);
		group_record = esi;
		EntityAI_state_flags(edi) &= ~0x80u;
		AIGroupAssignRoles(group_record);
	}
}

/* Initializes an entity's child-list container in mode 2, installing callbacks at 0x78/0x80/0x98,
   marking the entity active, calling AIGroupJoin and returning the result of
   AIGroupAssignRolesSecondary. */
void AIGroupInitSecondary(uint32_t group, uint32_t member)
{
	uint32_t ai_group = 0, edi = 0, esi = 0;

	esi = group;
	if (esi != 0u)
	{
		edi = member;
		member = edi;
		ai_group = esi;
		AIGroup_role_handlers(esi)[1] = 0x9E1C0u;
		AIGroup_role_handlers(esi)[7] = 0x9D9F0u;
		AIGroup_assign_roles(esi) = 0x9D880u;
		AIGroup_mode(esi) = 2;
		AIGroupJoin(ai_group, member);
		group = esi;
		EntityAI_state_flags(edi) &= ~0x80u;
		AIGroupAssignRolesSecondary(group);
	}
}

/* Allocates a pool entry and initializes the child list at the object's 0x2A4 with AIGroupInitPrimary or
   AIGroupInitSecondary chosen by field 0x2AC, sets its kind with AIGroupSetFormation, and stores the
   object's 0x2B0 value and the limit 50000.0 in the list. */
void AIGroupCreate(uint32_t ai)
{
	uint32_t ai_2 = 0, eax = 0, edi = 0, esi = 0, group = 0, member = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	edi = ai;
	ai = edi;
	PoolEntryAllocate(ai);
	esi = EntityAI_group(edi);
	if (esi == 0u)
		return;
	t1 = EntityAI_group_mode(edi);
	eax = t1 - 1u;
	if (t1 == 1u)
	{
		member = edi;
		group = esi;
		AIGroupInitPrimary(group, member);
	}
	else
	{
		if (eax != 1u)
			return;
		member = edi;
		group = esi;
		AIGroupInitSecondary(group, member);
	}
	ai_2 = edi;
	group = esi;
	AIGroupSetFormation(group, ai_2);
	if (AIGroup_count(esi) >= 1)
	{
		f0 = (double)(int32_t)EntityAI_group_spacing(edi);
		AIGroup_leads(esi) = 1;
		AIGroup_spacing(esi) = (float)f0;
	}
	AIGroup_radius_BITS(esi) = 0x47435000u;
}

/* Returns whether a vcRandom roll of 0..99 is below a threshold that Difficulty sets to -10, 0 or 10 and
   the value at +0x34 raises by 35, 45, 75, 85 or 100 (25 when that value is not 1..5). */
uint32_t AIRollSkillChance(uint32_t ai)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, edi = 0, edx = 0, esi = 0, ignored = 0;
	uint32_t t1 = 0, t2 = 0;

	edi = ai;
	esi = 0u;
	if (edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	x86_call(vcRandom_entry, 0x000A57D6u, 0);
	eax = g_eax;
	ignored = g_ecx;
	edx = x86_urem64(0u, eax, 0x64u);
	if ((uint32_t)EntityAI_team(edi) == 0xFFFFFFFFu)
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
	eax = EntityAI_skill(edi) - 1u;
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

/* Returns a double of a vcRandom value in a range chosen by the value at +0x34 (1: 1500..2699, 2:
   800..1599, 3: 400..799, 4: 200..399, 5: 50..149, otherwise 400..799), or 1.0 when ai is 0. */
double AIRandomDelayBySkill(uint32_t ai)
{
	uint32_t eax = 0, edx = 0, ignored = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	eax = stack;
	if (eax == 0u)
	{
		f0 = 1.0;
		return f0;
	}
	eax = MEM32(eax + 0x34u) - 1u;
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

/* Returns the given float scaled by 0.8, 0.85, 0.9, 0.95 or 1.0 chosen from the object's type index at
   +0x34 (1?5), and unchanged otherwise. */
double TypeIndexScaleValue(uint32_t ai, uint32_t amount)
{
	uint32_t eax = 0;
	double f0 = 0;

	eax = ai;
	if (eax == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	eax = EntityAI_skill(eax) - 1u;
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

/* Returns a value from a type-index-specific range using vcRandom (1: 3500?4999, 2: 3000?3799, 3:
   2400?3199, 4: 1800?2599, 5: 1200?1599) selected by the object's +0x34 field. */
double TypeIndexRandomValue(uint32_t ai)
{
	uint32_t eax = 0, edx = 0, ignored = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	eax = stack;
	if (eax == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	eax = MEM32(eax + 0x34u) - 1u;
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

/* Returns the constant tied to the object's type index at +0x34 (1, 4, 100000 or 2), 2 for other indices
   and 0 for a null object. */
uint32_t TypeIndexGetConstant(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_skill(eax) - 1u;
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

/* Returns the object's type index field at +0x34, or 0 for a null object. */
uint32_t TypeIndexGet(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = EntityAI_skill(eax);
		return eax;
	}
	return eax;
}

/* Sets the object's +0x2FC value from a per-type-index global, then adds 15 or subtracts 10 to it
   depending on the Difficulty global and clamps it to 0. */
void AISetAimScatterFromSkill(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	ecx = ai;
	eax = EntityAI_skill(ecx) - 1u;
	if (eax > 4u)
	{
		edx = AimScatterBySkill_unskilled_BITS(AISkillAimScatter_VA);
		EntityAI_aim_scatter_BITS(ecx) = edx;
	}
	else
	{
		switch (eax)
		{
		case 0:
			EntityAI_aim_scatter_BITS(ecx) = AimScatterBySkill_skill_1_BITS(AISkillAimScatter_VA);
			break;
		case 1:
			edx = AimScatterBySkill_skill_2_BITS(AISkillAimScatter_VA);
			EntityAI_aim_scatter_BITS(ecx) = edx;
			if ((uint32_t)EntityAI_team(ecx) != 0xFFFFFFFFu)
			{
				if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
					EntityAI_aim_scatter_BITS(ecx) = 0u;
				return;
			}
			t1 = Difficulty;
			eax = t1;
			if (t1 == 0u)
				f0 = x87_round((double)EntityAI_aim_scatter(ecx) + 15.0);
			else
			{
				if (eax != 2u)
				{
					if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
						EntityAI_aim_scatter_BITS(ecx) = 0u;
					return;
				}
				f0 = x87_round((double)EntityAI_aim_scatter(ecx) - 1e+01);
			}
			EntityAI_aim_scatter(ecx) = (float)f0;
			if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
				EntityAI_aim_scatter_BITS(ecx) = 0u;
			return;
		case 2:
			EntityAI_aim_scatter_BITS(ecx) = AimScatterBySkill_skill_3_BITS(AISkillAimScatter_VA);
			break;
		case 3:
			edx = AimScatterBySkill_skill_4_BITS(AISkillAimScatter_VA);
			EntityAI_aim_scatter_BITS(ecx) = edx;
			if ((uint32_t)EntityAI_team(ecx) != 0xFFFFFFFFu)
			{
				if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
					EntityAI_aim_scatter_BITS(ecx) = 0u;
				return;
			}
			t1 = Difficulty;
			eax = t1;
			if (t1 == 0u)
				f0 = x87_round((double)EntityAI_aim_scatter(ecx) + 15.0);
			else
			{
				if (eax != 2u)
				{
					if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
						EntityAI_aim_scatter_BITS(ecx) = 0u;
					return;
				}
				f0 = x87_round((double)EntityAI_aim_scatter(ecx) - 1e+01);
			}
			EntityAI_aim_scatter(ecx) = (float)f0;
			if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
				EntityAI_aim_scatter_BITS(ecx) = 0u;
			return;
		case 4:
			EntityAI_aim_scatter_BITS(ecx) = AimScatterBySkill_skill_5_BITS(AISkillAimScatter_VA);
			break;
		}
	}
	if ((uint32_t)EntityAI_team(ecx) != 0xFFFFFFFFu)
	{
		if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
			EntityAI_aim_scatter_BITS(ecx) = 0u;
		return;
	}
	t1 = Difficulty;
	eax = t1;
	if (t1 == 0u)
		f0 = x87_round((double)EntityAI_aim_scatter(ecx) + 15.0);
	else
	{
		if (eax != 2u)
		{
			if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
				EntityAI_aim_scatter_BITS(ecx) = 0u;
			return;
		}
		f0 = x87_round((double)EntityAI_aim_scatter(ecx) - 1e+01);
	}
	EntityAI_aim_scatter(ecx) = (float)f0;
	if ((double)EntityAI_aim_scatter(ecx) < 0.0f)
		EntityAI_aim_scatter_BITS(ecx) = 0u;
}

/* Invokes AIFireStepsRunNext on the callback table at 0x273300 with the global index at 0x20F7E0 and the
   caller's argument. */
uint32_t AIFireNextStep(uint32_t ai)
{
	uint32_t count = 0, eax = 0, object = 0, table = 0;

	object = ai;
	count = AIFireStepRowCount;
	table = AIFireStepRows_VA;
	eax = AIFireStepsRunNext(table, count, object);
	return eax;
}

/* For the AI ai of entity entity, answers the object of handle source_handle that an event came from
   (EntityEventDispatch): checks it with GameObjectIsInViewCone when it is already the target (+0xBC or
   ObjectGetTargetHandle); otherwise, when SidesAreHostile accepts their +0x184, takes it as the target
   (GameObjectSetTargetHandle, or EntitySetTimedField for 300 to 449 when the current one is alive),
   waits 1 to 2 s (EntityDelayTimer) and goes to state 3 or 2 with AIRequestState. */
void EntityAIReactToEventSource(uint32_t ai, uint32_t entity, uint32_t source_handle)
{
	uint32_t delay_ms = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, frames = 0, handle = 0, ignored = 0, ignored_2 = 0, next_state = 0, object = 0, other_side = 0, side = 0, target_handle = 0, target_handle_2 = 0;
	uint32_t stack = 0;

	esi = ai;
	ebp = 0u;
	if (esi == 0u)
		return;
	ebx = entity;
	if (ebx == 0u)
		return;
	edi = source_handle;
	handle = edi;
	x86_call(ObjectHandleIsAlive, 0x000A5EA8u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
		return;
	if (EntityAI_target(esi) == edi)
	{
		target_handle = edi;
		entity = ebx;
		EntityAI_state_flags(esi) |= 0x4000u;
		eax = GameObjectIsInViewCone(ebp, entity, target_handle);
		if (eax != 0u)
			return;
		EntityAI_state_flags(esi) |= 0x80000u;
		return;
	}
	entity = ebx;
	eax = ObjectGetTargetHandle(entity);
	if (edi == eax)
	{
		target_handle = edi;
		entity = ebx;
		EntityAI_state_flags(esi) |= 0x4000u;
		eax = GameObjectIsInViewCone(ebp, entity, target_handle);
		if (eax == 0u)
			EntityAI_state_flags(esi) |= 0x80000u;
		return;
	}
	handle = EntityAI_target(esi);
	x86_call(ObjectHandleIsAlive, 0x000A5EE0u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
		ebp = 1u;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return;
	other_side = MEM32(eax + 0x184u);
	side = Entity_side(ebx);
	eax = SidesAreHostile(side, other_side);
	if (eax == 0u)
		return;
	if (ebp != 0u)
	{
		x86_call(vcRandom_entry, 0x000A5F4Au, 0);
		eax = g_eax;
		ignored = g_ecx;
		frames = x86_urem64(0u, eax, 0x96u) + 0x12Cu;
		target_handle = edi;
		entity = ebx;
		EntitySetTimedField(entity, target_handle, frames);
		target_handle = edi;
		entity = ebx;
		eax = GameObjectIsInViewCone(ebp, entity, target_handle);
	}
	else
	{
		target_handle_2 = edi;
		object = esi;
		GameObjectSetTargetHandle(object, target_handle_2);
		target_handle = edi;
		entity = ebx;
		eax = GameObjectIsInViewCone(ebp, entity, target_handle);
	}
	if (eax == 0u)
		EntityAI_state_flags(esi) |= 0x80000u;
	x86_call(vcRandom_entry, 0x000A5F83u, 0);
	eax = g_eax;
	ignored = g_ecx;
	delay_ms = x86_urem64(0u, eax, 0x3E8u) + 0x3E8u;
	entity = ebx;
	EntityDelayTimer(entity, delay_ms);
	ai = esi;
	eax = AIGetState(ai);
	if (eax == 2u)
	{
		stack = 3u;
		ai = esi;
		next_state = stack;
		AIRequestState(eax, ai, next_state);
		EntityAI_state_flags(esi) |= 0x4000u;
		return;
	}
	ai = esi;
	eax = AIGetStateCategory(ai);
	if (eax != 2u)
	{
		stack = 2u;
		ai = esi;
		next_state = stack;
		AIRequestState(eax, ai, next_state);
	}
	EntityAI_state_flags(esi) |= 0x4000u;
}

/* Clears each 0x2C-byte entry of the callback table from 0x273300 to 0x2734B8 with AIFireStepsRowClear,
   then installs the two callbacks 0xA68C0 and 0xA68D0 and sets the count at 0x20F7E0 to 2. */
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

/* Installs the object's AI handler pointers at +0x288, +0x28C, +0x294, +0x2D4 and +0x2D8
   (AIResetBehaviour, EntityAttachAIForAIDataState, EntityEventDispatch, AIUpdateWeaponChoice,
   AIFireNextStep). */
void AIObjectInstallHandlers(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		EntityAI_reset_behaviour(eax) = 0xA6770u;
		EntityAI_change_state(eax) = 0xA6180u;
		EntityAI_on_event(eax) = 0xA6050u;
		EntityAI_choose_weapon(eax) = 0xA6E40u;
		EntityAI_fire_on_target(eax) = 0xA5E60u;
	}
}

/* Forwards the call to the next handler of callback table 0x273140 with the global at 0x20F7E4 via
   AIFireStepsRunNext. */
uint32_t AIDataFireNextStep(uint32_t object)
{
	uint32_t count = 0, eax = 0, object_2 = 0, table = 0;

	object_2 = object;
	count = AIDataFireStepRowCount;
	table = AIDataFireStepRows_VA;
	eax = AIFireStepsRunNext(table, count, object_2);
	return eax;
}

/* Gives the AI its behaviour again: copies AIBehaviours[behaviour] into its instance (AIBehaviourCopy),
   activity 0, no current state, next_state 1 (Idle), and calls its change_state. */
uint32_t AIResetBehaviour(uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, arg0 = 0, arg1 = 0, destination = 0, eax = 0, edi = 0, esi = 0, source = 0;
	uint32_t saved_entity = 0;

	saved_entity = entity;
	esi = ai;
	if ((uint32_t)EntityAI_behaviour_instance(esi) == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	ai = esi;
	eax = AIGetBehaviourInstance(ai);
	edi = eax;
	eax = EntityAI_behaviour(esi);
	if ((int32_t)eax >= 0 && (int32_t)eax < AIBehaviourCount)
	{
		source = AIBehaviours(eax);
		destination = edi;
		AIBehaviourCopy(destination, source);
	}
	activity = 0u;
	ai = esi;
	AIStartActivity(ai, activity);
	arg1 = saved_entity;
	arg0 = esi;
	AIBehaviour_current(edi) = 0u;
	AIBehaviour_next_state(edi) = 1;
	x86_icall(EntityAI_change_state(esi), 0x000A67D1u, 0x000A67D7u, 2, arg0, arg1);
	eax = 1u;
	return eax;
}

/* Pulls an AI entity's first trigger (flag 4, and 0x10 in one case) when its gun_ammo covers a shot of
   gun_spec. */
uint32_t AIPullGunTrigger(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, t1 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_owner(eax);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx == 0u)
		return eax;
	eax = Entity_gun_spec(ecx);
	if (eax != 0u)
	{
		edx = WeaponSpec_cost(eax);
		if (edx != 0u && FLOAT_AT(edx) > 0.0f)
		{
			f0 = (double)Entity_gun_ammo(ecx);
			t1 = FLOAT_AT(edx);
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
			if (!(f0 < t1))
			{
				eax = Entity_flags(ecx) | 4u;
				Entity_flags(ecx) = eax;
				if ((eax & 0x80000u) != 0u)
				{
					eax |= 0x10u;
					Entity_flags(ecx) = eax;
				}
			}
			return eax;
		}
	}
	eax = Entity_flags(ecx) | 4u;
	Entity_flags(ecx) = eax;
	if ((eax & 0x80000u) != 0u)
	{
		eax |= 0x10u;
		Entity_flags(ecx) = eax;
	}
	return eax;
}

/* Pulls an AI entity's second trigger (flag 8) when its missiles cover a shot of launcher_spec. */
uint32_t AIPullMissileTrigger(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	eax = EntityAI_owner(eax);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx == 0u)
		return eax;
	eax = Entity_launcher_spec(ecx);
	if (eax != 0u)
	{
		edx = WeaponSpec_cost(eax);
		if (edx != 0u)
		{
			f0 = FLOAT_AT(edx);
			t1 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
			if (f0 > t1)
			{
				f0 = (double)Entity_missiles(ecx);
				t2 = FLOAT_AT(edx);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
				if (!(f0 < t2))
					Entity_flags(ecx) |= 8u;
				return eax;
			}
		}
	}
	Entity_flags(ecx) |= 8u;
	return eax;
}

/* Sets the entity's threshold-reached flag by calling AIPullGunTrigger. */
uint32_t AIPullGunTriggerEntry(uint32_t ai)
{
	return AIPullGunTrigger(ai);
}

/* Sets the entity's second threshold-reached flag by calling AIPullMissileTrigger. */
uint32_t AIPullMissileTriggerEntry(uint32_t ai)
{
	return AIPullMissileTrigger(ai);
}

/* Chooses by the target's distance against the gun's and the launcher's ranges, the missiles left
   (against a share of EntitySpec.missiles set by skill_tier) and a random roll: 1 missiles, 0 gun, -1
   none. */
uint32_t AIChooseWeapon(uint32_t ai)
{
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0;
	double f0 = 0, f0_2 = 0, t1 = 0;

	ebx = ai;
	ebp = 0u;
	g_esp = g_esp - 0xCu;
	stack_20 = 0u;
	stack = 0u;
	stack_1C = 0xFFFFFFFFu;
	stack_14 = 0u;
	stack_18 = 0u;
	if (ebx == 0u)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = MEM32(ebx + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == ebp)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (MEM32(esi + 0xACu) != ebp)
		stack_14 = 1u;
	if (MEM32(esi + 0xB4u) != ebp)
		stack_18 = 1u;
	if (stack_14 != ebp || stack_18 != ebp)
	{
		entity = esi;
		eax = ObjectGetTargetHandle(entity);
		edi = eax;
		handle = edi;
		x86_call(ObjectHandleIsAlive, 0x000A697Du, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if (eax == 0u)
		{
			eax = 0xFFFFFFFFu;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		vector = g_esp;
		object_handle = edi;
		eax = GameObjectGetVector(object_handle, vector);
		if (eax == 0u)
		{
			eax = 0xFFFFFFFFu;
			g_esp = g_esp + 0xCu;
			return eax;
		}
		b = esi + 8u;
		a = g_esp;
		f0 = VectorDistance(a, b);
		ecx = MEM32(esi + 0xB4u);
		if (ecx != 0u && f0 <= FLOAT_AT(MEM32(ecx + 8u)) && f0 >= FLOAT_AT(MEM32(ecx + 4u)))
			stack_20 = 1u;
		ecx = MEM32(esi + 0xACu);
		if (ecx != 0u && f0 <= FLOAT_AT(MEM32(ecx + 8u)))
		{
			t1 = FLOAT_AT(MEM32(ecx + 4u));
			if (f0 >= t1)
				stack = 1u;
		}
		edi = stack_18;
		if (edi == 0u)
			stack_20 = edi;
		ai = ebx;
		eax = EntityRollRandomChance(ai);
		ecx = eax;
		eax = MEM32(ebx + 0x38u) - 1u;
		if (eax > 3u)
			f0_2 = x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x10u)) * 0.7f);
		else
		{
			switch (eax)
			{
			case 3:
				f0_2 = x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x10u)) * 0.1f);
				break;
			case 0:
				f0_2 = x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x10u)) * 0.9f);
				break;
			case 2:
				f0_2 = x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x10u)) * 0.3f);
				break;
			case 1:
				f0_2 = x87_round(FLOAT_AT(MEM32(MEM32(esi) + 0x10u)) * 0.7f);
				if (f0_2 < FLOAT_AT(esi + 0xB0u))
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
		if (f0_2 < FLOAT_AT(esi + 0xB0u))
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

/* Answers an event the owner got (event's +0x10 its data, whose first word is its kind): 2 and 3 a point
   to go to (EntitySetMoveDestination), 4 an object that made itself noticed (EntityEngageTarget), 5
   EntityStateEnterOnEvent, 6 a rule's turn: AIRunRule with the rule at +0x18 if the AI is still in the
   state at +0x14, 7 an activity to start in that state (AIStartActivity), 8 the state's start
   (GameObjectUpdateTarget). */
uint32_t AIOnEvent(uint32_t ai, uint32_t entity, uint32_t event)
{
	uint32_t a = 0, activity = 0, ai_data = 0, b = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, owner_entity = 0, position = 0, rule_index = 0, state = 0, target_handle = 0;

	ebp = event;
	if (ebp == 0u)
	{
		eax = 0u;
		return eax;
	}
	edi = ai;
	if (edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	ebx = entity;
	if (ebx == 0u)
	{
		eax = 0u;
		return eax;
	}
	esi = TimedEvent_data(ebp);
	b = esi + 4u;
	a = ebx + 8u;
	VectorDistance(a, b);
	eax = EventData_kind(esi) - 2u;
	if (eax > 6u)
	{
		eax = 1u;
		return eax;
	}
	switch (eax)
	{
	case 6:
		owner_entity = ebx;
		ai_data = edi;
		GameObjectUpdateTarget(ai_data, owner_entity);
		eax = 1u;
		return eax;
	case 4:
		ai = edi;
		eax = AIGetState(ai);
		if (EventData_value(esi) != eax)
		{
			eax = 1u;
			return eax;
		}
		rule_index = EventData_rule(esi);
		entity = ebx;
		ai = edi;
		AIRunRule(eax, ai, entity, rule_index);
		eax = 1u;
		return eax;
	case 3:
		state = EventData_value(esi);
		ai = edi;
		EntityStateEnterOnEvent(ai, state);
		eax = 1u;
		return eax;
	case 2:
		break;
	case 0:
	case 1:
		position = esi + 0x1Cu;
		ai = edi;
		EntitySetMoveDestination(ai, position);
		eax = 1u;
		return eax;
	case 5:
		ai = edi;
		eax = AIGetState(ai);
		if (EventData_value(esi) == eax)
		{
			activity = EventData_rule(esi);
			ai = edi;
			AIStartActivity(ai, activity);
		}
		eax = 1u;
		return eax;
	}
	target_handle = EventData_value(esi);
	owner_entity = ebx;
	ai = edi;
	EntityEngageTarget(ebp, ai, owner_entity, target_handle);
	eax = 1u;
	return eax;
}

/* Answers a state asked for (state_flags 0x200000, cleared here) for the AI ai: nothing when none is
   asked, when it is the one it is in or when the behaviour has no rules for it; else the state's own
   entry (Idle drops the target and takes the path it had left; Alert from Idle sends the owner 0x3F0,
   and with a target sets bit 0x200 of the owner's +4; Attack on a path leaves it, left_path keeping it,
   and aims at the target with EntityAssignTarget; Search sets the owner's 0x200 with a target), then
   clears the timer and bit 0x2000 of state_flags and AIEnterNextState. */
uint32_t AIChangeState(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t ai_data = 0, attach_flags = 0, data = 0, data_size = 0, direction = 0, eax_2 = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, node_handle = 0, owner = 0, receiver = 0, sender = 0, target_handle = 0, target_node = 0;
	uint32_t saved_edi = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = entity;
		if (eax == 0u)
			return eax;
		eax = EntityAI_owner(esi);
		EntityAI_state_flags(esi) &= ~0x200000u;
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if ((uint32_t)EntityAI_behaviour_instance(esi) != 0xFFFFFFFFu)
		{
			ai = esi;
			eax = AIGetBehaviourInstance(ai);
			ecx = AIBehaviour_next_state(eax);
			if (ecx == 0u)
				return eax;
			edx = AIBehaviour_state(eax);
			if (edx == ecx && AIBehaviour_current(eax) != 0u)
			{
				AIBehaviour_next_state(eax) = 0;
				return eax;
			}
			eax = MEM32(eax + ecx * 4u + 0x78u);
			if (eax == 0u || (int32_t)MEM32(eax + 0x80u) <= 0)
				return eax;
			if (ecx > 9u)
			{
				owner = edi;
				ebp = EntityAI_state_flags(esi) & ~0x2000u;
				ai = esi;
				EntityAI_timer(esi) = 0u;
				EntityAI_state_flags(esi) = ebp;
				eax = AIEnterNextState(eax, ai, owner);
			}
			else
			{
				switch (ecx)
				{
				case 1:
					eax = EntityAI_path(esi);
					EntityAI_target(esi) = 0u;
					if (eax != 0u || (MEM8(EntityAI_flags_VA(esi)) & 8u) != 0u)
					{
						owner = edi;
						ebp = EntityAI_state_flags(esi) & ~0x2000u;
						ai = esi;
						EntityAI_timer(esi) = 0u;
						EntityAI_state_flags(esi) = ebp;
						eax = AIEnterNextState(eax, ai, owner);
						return eax;
					}
					eax = EntityAI_left_path(esi);
					if (eax == 0u)
					{
						owner = edi;
						ebp = EntityAI_state_flags(esi) & ~0x2000u;
						ai = esi;
						EntityAI_timer(esi) = 0u;
						EntityAI_state_flags(esi) = ebp;
						eax = AIEnterNextState(eax, ai, owner);
						return eax;
					}
					attach_flags = 0u;
					direction = 1u;
					target_node = eax;
					ai_data = esi;
					eax = GameObjectSetTarget(ai_data, target_node, direction, attach_flags);
					owner = edi;
					ebp = EntityAI_state_flags(esi) & ~0x2000u;
					ai = esi;
					EntityAI_timer(esi) = 0u;
					EntityAI_state_flags(esi) = ebp;
					eax = AIEnterNextState(eax, ai, owner);
					return eax;
				case 2:
					if (edx == 1u)
					{
						eax_2 = EntityAI_owner(esi);
						data_size = 0u;
						data = 0u;
						receiver = eax_2;
						sender = eax_2;
						message_id = 0x3F0u;
						x86_call(GameObjectSendMessage, 0x000A6D25u, 5, message_id, sender, receiver, data, data_size);
					}
					saved_edi = edi;
					entity = saved_edi;
					eax = ObjectGetTargetHandle(entity);
					if (eax == 0u)
					{
						owner = edi;
						ebp = EntityAI_state_flags(esi) & ~0x2000u;
						ai = esi;
						EntityAI_timer(esi) = 0u;
						EntityAI_state_flags(esi) = ebp;
						eax = AIEnterNextState(eax, ai, owner);
						return eax;
					}
					Entity_flags(edi) |= 0x200u;
					owner = edi;
					ebp = EntityAI_state_flags(esi) & ~0x2000u;
					ai = esi;
					EntityAI_timer(esi) = 0u;
					EntityAI_state_flags(esi) = ebp;
					eax = AIEnterNextState(eax, ai, owner);
					return eax;
				case 3:
					eax = EntityAI_path(esi);
					if (eax == 0u)
					{
						owner = edi;
						ebp = EntityAI_state_flags(esi) & ~0x2000u;
						ai = esi;
						EntityAI_timer(esi) = 0u;
						EntityAI_state_flags(esi) = ebp;
						eax = AIEnterNextState(eax, ai, owner);
						return eax;
					}
					node_handle = eax;
					eax = NodeGetOwnPart(node_handle);
					if (eax == 0u || (MEM8(eax + 0x2Cu) & 2u) != 0u || (EntityAI_state_flags(esi) & 0x20000u) != 0u)
					{
						owner = edi;
						ebp = EntityAI_state_flags(esi) & ~0x2000u;
						ai = esi;
						EntityAI_timer(esi) = 0u;
						EntityAI_state_flags(esi) = ebp;
						eax = AIEnterNextState(eax, ai, owner);
						return eax;
					}
					ai_data = esi;
					EntityAI_left_path(esi) = EntityAI_path(esi);
					GameObjectDetachAttachment(ai_data);
					entity = edi;
					eax_2 = ObjectGetTargetHandle(entity);
					target_handle = eax_2;
					entity = edi;
					entity_handle = EntityAI_owner(esi);
					eax = EntityAssignTarget(entity_handle, entity, target_handle);
					owner = edi;
					ebp = EntityAI_state_flags(esi) & ~0x2000u;
					ai = esi;
					EntityAI_timer(esi) = 0u;
					EntityAI_state_flags(esi) = ebp;
					eax = AIEnterNextState(eax, ai, owner);
					return eax;
				case 9:
					saved_edi = edi;
					entity = saved_edi;
					eax = ObjectGetTargetHandle(entity);
					if (eax != 0u)
						Entity_flags(edi) |= 0x200u;
					owner = edi;
					ebp = EntityAI_state_flags(esi) & ~0x2000u;
					ai = esi;
					EntityAI_timer(esi) = 0u;
					EntityAI_state_flags(esi) = ebp;
					eax = AIEnterNextState(eax, ai, owner);
					return eax;
				case 4:
				case 5:
				case 6:
				case 7:
				case 8:
					owner = edi;
					ebp = EntityAI_state_flags(esi) & ~0x2000u;
					ai = esi;
					EntityAI_timer(esi) = 0u;
					EntityAI_state_flags(esi) = ebp;
					eax = AIEnterNextState(eax, ai, owner);
					return eax;
				case 0:
					break;
				}
			}
		}
	}
	return eax;
}

/* Clears the ten rows of fire steps at 0x273140 and sets the first two (the gun's pull and the
   missiles'), with the count at 0x20F7E4. */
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

/* Chooses the weapon an AI fires at its target (AIChooseWeapon), stores it at +0x2CC with its step at 0,
   and returns whether there is one. */
uint32_t AIUpdateWeaponChoice(uint32_t ai, uint32_t target_handle)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = target_handle;
		if (eax != 0u)
		{
			entity = eax;
			eax = ObjectGetTargetHandle(entity);
			handle = eax;
			x86_call(ObjectHandleIsAlive, 0x000A6E61u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax == 0u)
			{
				eax = 0u;
				return eax;
			}
			ai = esi;
			eax = AIChooseWeapon(ai);
			overflow = 0u;
			negative = eax >> 31;
			EntityAI_weapon_choice(esi) = eax;
			EntityAI_weapon_step(esi) = 0;
			eax = (negative ^ overflow) == 0u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Sets the entity's AI handler pointers at +0x288, +0x28C, +0x294, +0x2D4 and +0x2D8 to 0xA6770,
   0xA6C20, 0xA6AF0, 0xA6E40 and 0xA6380 when the entity is non-null. */
void AIInstallFunctions(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		EntityAI_reset_behaviour(eax) = 0xA6770u;
		EntityAI_change_state(eax) = 0xA6C20u;
		EntityAI_on_event(eax) = 0xA6AF0u;
		EntityAI_choose_weapon(eax) = 0xA6E40u;
		EntityAI_fire_on_target(eax) = 0xA6380u;
	}
}

/* The AI script's condition 0x21, which no rule of aidata.spt uses: whether the AI's assigned_target is
   alive (ObjectHandleIsAlive). */
uint32_t AIConditionHasAssignedTarget(uint32_t ai)
{
	uint32_t carry = 0;
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	handle = EntityAI_assigned_target(eax);
	x86_call(ObjectHandleIsAlive, 0x000A6EE2u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		zero = EntityAI_detail(eax) - 3u == 0u;
		eax = zero;
		return eax;
	}
	return eax;
}

/* The AI script's conditions 0x03 and 0x0F (the table at 0x1B1A48), which no rule of aidata.spt uses:
   whether the entity's attached-object field at +0xC8 is set (probably the path it follows). */
uint32_t AIConditionHasPath(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		zero = EntityAI_path(eax) == 0u;
		eax = zero == 0u;
		return eax;
	}
	return eax;
}

/* The AI script's condition 0x04, which no rule of aidata.spt uses: whether AIGetStateCategory is not 2,
   the AI in none of Alert, Attack, Pursue and Search. */
uint32_t AIConditionNotEngaged(uint32_t ai)
{
	uint32_t zero = 0;
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		ai = eax;
		eax = AIGetStateCategory(ai);
		zero = eax - 2u == 0u;
		eax = zero == 0u;
		return eax;
	}
	return eax;
}

/* The AI script's condition 0x05, which no rule of aidata.spt uses: bit 1 of the AI's flags, which
   AIUpdateDistances sets when a player and the entity see each other (AICanSeeObject) and clears when
   not. */
uint32_t AIConditionPlayerInSight(uint32_t ai)
{
	uint32_t eax = 0;

	eax = ai;
	if (eax != 0u)
	{
		eax = (MEM8(EntityAI_flags_VA(eax)) >> 1) & 1u;
		return eax;
	}
	return eax;
}

/* The AI script's condition 0x06 (aidata.spt, the table at 0x1B1A48): the MoveTowardsTarget_NotVisible
   rules ask for it false. Gets the target handle from the object's 0x44 field with
   ObjectGetTargetHandle, validates it with ObjectHandleIsAlive, and returns whether AICanSeeObject
   reports a flag for the object and target. */
uint32_t AIConditionTargetVisible(uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle = 0;

	edi = ai;
	if (edi != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity = eax;
			eax = ObjectGetTargetHandle(entity);
			esi = eax;
			handle = esi;
			x86_call(ObjectHandleIsAlive, 0x000A6F94u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				target_handle = esi;
				ai = edi;
				AICanSeeObject(ai, target_handle, &eax, &ebp);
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
	uint32_t eax = 0, entity_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0;

	if (ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity = eax;
			eax = ObjectGetTargetHandle(entity);
			esi = eax;
			handle = esi;
			x86_call(ObjectHandleIsAlive, 0x000A6FE3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				mode = 0u;
				entity_2 = esi;
				eax = VeritechIsInMode(entity_2, mode);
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
	uint32_t eax = 0, entity_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0;

	if (ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity = eax;
			eax = ObjectGetTargetHandle(entity);
			esi = eax;
			handle = esi;
			x86_call(ObjectHandleIsAlive, 0x000A7023u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				mode = 1u;
				entity_2 = esi;
				eax = VeritechIsInMode(entity_2, mode);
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
	uint32_t eax = 0, entity_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, mode = 0;

	if (ai != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity = eax;
			eax = ObjectGetTargetHandle(entity);
			esi = eax;
			handle = esi;
			x86_call(ObjectHandleIsAlive, 0x000A7063u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				mode = 2u;
				entity_2 = esi;
				eax = VeritechIsInMode(entity_2, mode);
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* The AI script's condition 0x0A (aidata.spt, the table at 0x1B1A48): GoIdle_TimedOut, CallStrike,
   FindOverrideTarget and Go_PreviousState_Timer_15 ask for it true. Accumulates vcGameTime deltas into
   the timer at 0x98 and returns true once the total reaches frames*33, resetting the timer. */
uint32_t AIConditionTimerElapsed(uint32_t ai, uint32_t frames)
{
	uint32_t eax = 0, ecx = 0, esi = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	esi = stack;
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	stack = vcGameTime - EntityAI_timers_start(esi);
	ecx = EntityAI_timer(esi) + x87_ftol(x87_round((double)(int32_t)stack * 0.033f));
	EntityAI_timer(esi) = ecx;
	f0 = (double)(int32_t)EntityAI_timer(esi);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	if (!(x87_round(x87_float(frames) * 33.0) <= f0))
	{
		eax = 0u;
		return eax;
	}
	EntityAI_timer(esi) = 0u;
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x13 (the table at 0x1B1A48), which no rule of aidata.spt uses:
   AIConditionTimerElapsed's twin on the AI's second_timer (+0x9C), which counts from the time kept at
   +0x94. */
uint32_t AIConditionSecondTimerElapsed(uint32_t ai, uint32_t frames)
{
	uint32_t eax = 0, ecx = 0, esi = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	esi = stack;
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	stack = vcGameTime - EntityAI_timers_start(esi);
	ecx = EntityAI_second_timer(esi) + x87_ftol(x87_round((double)(int32_t)stack * 0.033f));
	EntityAI_second_timer(esi) = ecx;
	f0 = (double)(int32_t)EntityAI_second_timer(esi);
	if ((int32_t)ecx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	if (x87_round(x87_float(frames) * 33.0) <= f0)
	{
		EntityAI_second_timer(esi) = 0u;
		eax = 1u;
		return eax;
	}
	EntityAI_second_timer(esi) = ecx + 1u;
	eax = 0u;
	return eax;
}

/* The AI script's conditions 0x14 and 0x1E (the table at 0x1B1A48, by aidata.spt's rules):
   MoveWithinBattleRange and MoveWithinRange_AttendActivityRad ask for it false. */
uint32_t AIConditionWithinBattleRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	double f0 = 0;

	edx = ai;
	if (edx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = entity;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = Entity_gun_spec(eax);
	if (eax == 0u)
		f0 = (double)(int32_t)EntityAI_battle_range(edx);
	else
	{
		ecx = WeaponSpec_range(eax);
		if (FLOAT_AT(ecx) == 0.0f)
		{
			f0 = (double)(int32_t)EntityAI_battle_range(edx);
			if (!(f0 >= (double)EntityAI_target_distance(edx)))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(edx);
		if (!(f0 < FLOAT_AT(ecx)))
			f0 = FLOAT_AT(ecx);
	}
	if (!(f0 >= (double)EntityAI_target_distance(edx)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x0B (the table at 0x1B1A48, by aidata.spt's rules): FireOnTarget and
   GoAttack_TargetInRange ask for it true, GoSearch_TargetOutOfRange false. */
uint32_t AIConditionTargetInRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	double f0 = 0;

	edx = ai;
	if (edx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = entity;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = Entity_gun_spec(eax);
	if (eax == 0u)
		f0 = (double)(int32_t)EntityAI_battle_range(edx);
	else
	{
		ecx = WeaponSpec_range(eax);
		if (FLOAT_AT(ecx) == 0.0f)
		{
			f0 = (double)(int32_t)EntityAI_battle_range(edx);
			if (!(f0 >= (double)EntityAI_target_distance(edx)))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(edx);
		if (!(f0 > FLOAT_AT(ecx)))
			f0 = FLOAT_AT(ecx);
	}
	if (!(f0 >= (double)EntityAI_target_distance(edx)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x15, which no rule of aidata.spt uses: AIConditionWithinBattleRange with
   the entity's +0xB4 weapon record in place of +0xAC: target_distance at most the lesser of battle_range
   and that record's range (+8, WeaponSpec.range). +0xAC follows the gun's ammo (+0xA8) and +0xB4 the
   missiles' count (+0xB0), which is all that says the first is the gun's and this one the missiles'. */
uint32_t AIConditionWithinMissileBattleRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	double f0 = 0;

	edx = ai;
	if (edx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = entity;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = Entity_launcher_spec(eax);
	if (eax == 0u)
		f0 = (double)(int32_t)EntityAI_battle_range(edx);
	else
	{
		ecx = WeaponSpec_range(eax);
		if (FLOAT_AT(ecx) == 0.0f)
		{
			f0 = (double)(int32_t)EntityAI_battle_range(edx);
			if (!(f0 >= (double)EntityAI_target_distance(edx)))
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		f0 = (double)(int32_t)EntityAI_battle_range(edx);
		if (!(f0 < FLOAT_AT(ecx)))
			f0 = FLOAT_AT(ecx);
	}
	if (!(f0 >= (double)EntityAI_target_distance(edx)))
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
	uint32_t eax = 0;

	eax = ai;
	if (eax == 0u || !((double)EntityAI_destination_distance(eax) <= x87_float(distance)))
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
	uint32_t eax = 0;
	uint32_t saved_activity = 0, stack = 0;

	stack = ai;
	saved_activity = activity;
	eax = stack;
	if (eax != 0u)
	{
		ai = eax;
		eax = AIGetActivity(ai);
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

/* The AI script's condition 0x18 (the table at 0x1B1A48), which no rule of aidata.spt uses: with the
   object non-null, whether VeritechIsInMode of its handle at +0x44 is the parameter mode as an integer. */
uint32_t AIConditionOwnerModeIs(uint32_t ai, uint32_t mode)
{
	uint32_t eax = 0, entity = 0, esi = 0, mode_2 = 0;

	esi = ai;
	if (esi != 0u)
	{
		mode_2 = x87_ftol(x87_float(mode));
		entity = EntityAI_owner(esi);
		eax = VeritechIsInMode(entity, mode_2);
		return eax;
	}
	eax = 0u;
	return eax;
}

/* The AI script's condition 0x1C (aidata.spt, the table at 0x1B1A48): GoAlerted and GoAttacking ask for
   it true, GoIdle_NoTarget and GoReturn_NoTarget false. Returns whether ObjectHandleIsAlive reports the
   object's handle at +0xBC as valid (non-zero), 0 if the object is null. */
uint32_t AIConditionHasTarget(uint32_t ai)
{
	uint32_t carry = 0;
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = ai;
	if (eax == 0u)
		return eax;
	handle = EntityAI_target(eax);
	x86_call(ObjectHandleIsAlive, 0x000A7335u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	carry = eax != 0u;
	eax = 0u - eax;
	eax = 0u - (eax - eax - carry);
	return eax;
}

/* The AI script's condition 0x1D (aidata.spt, the table at 0x1B1A48): GoReturn_HaveGoneTooFar asks for
   it false. Whether the float at +0xA0 less four times the one the type's record +0x30 points at is
   under the one at +0xA4. */
uint32_t AIConditionWithinOriginRange(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0;
	double f0 = 0;

	ecx = ai;
	f0 = 0.0f;
	if (ecx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = entity;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = Entity_spec(eax);
	if (eax != 0u)
		f0 = x87_round((double)EntityAI_origin_distance(ecx) - x87_round(FLOAT_AT(EntitySpec_radius(eax)) * 4.0));
	if (!(f0 < (double)EntityAI_activity_radius(ecx)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x17: GoIdle_HaveReturned asks for it true. Whether the float at ai+0xA0
   less twice the one the type's record +0x30 points at is under distance. */
uint32_t AIConditionHasReturned(uint32_t ai, uint32_t entity, uint32_t distance)
{
	uint32_t eax = 0, ecx = 0;
	double f0 = 0;

	eax = entity;
	f0 = 0.0f;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	ecx = ai;
	if (ecx == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = Entity_spec(eax);
	if (eax != 0u)
	{
		f0 = FLOAT_AT(EntitySpec_radius(eax));
		f0 = x87_round((double)EntityAI_origin_distance(ecx) - x87_round(f0 + f0));
	}
	if (!(f0 < x87_float(distance)))
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The AI script's condition 0x12, which no rule of aidata.spt uses: whether the entity's hit points (its
   +0x174, the weapons session's Entity.hit_points) are over the parameter hit_points. */
uint32_t AIConditionHitPointsOver(uint32_t ai, uint32_t entity, uint32_t hit_points)
{
	uint32_t eax = 0;

	if (ai != 0u)
	{
		eax = entity;
		if (eax != 0u && !((double)Entity_hit_points(eax) <= x87_float(hit_points)))
		{
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* zeroes the ten-entry array at +0x18 and the count at +0x40 and current index at +0x44 of the structure
   it is given. */
uint32_t AIRuleClearConditions(uint32_t rule)
{
	uint32_t eax = 0, edx = 0;

	edx = rule;
	eax = 0u;
	x86_rep_stos32(edx + 0x18u, 0u, 0xAu);
	AIRule_condition_cursor(edx) = 0;
	AIRule_condition_count(edx) = 0;
	return eax;
}

/* copies the five dwords at offsets 0, 4, 8, 0xC and 0x10 of source into destination, which its caller
   takes from the record table at 0x26E320. */
void AIConditionCopy(uint32_t destination, uint32_t source)
{
	uint32_t eax = 0, ecx = 0;

	ecx = source;
	if (ecx != 0u)
	{
		eax = destination;
		if (eax != 0u)
		{
			AICondition_parameter_BITS(eax) = AICondition_parameter_BITS(ecx);
			AICondition_function(eax) = AICondition_function(ecx);
			AICondition_expected(eax) = AICondition_expected(ecx);
			AICondition_number_in_file(eax) = AICondition_number_in_file(ecx);
			AICondition_number(eax) = AICondition_number(ecx);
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

/* if the count at +0x40 is below 10, stores condition in the array at +0x18 and increments the count. */
void AIRuleAddCondition(uint32_t rule, uint32_t condition)
{
	uint32_t eax = 0, ecx = 0;

	eax = rule;
	if (eax != 0u)
	{
		ecx = AIRule_condition_count(eax);
		if ((int32_t)(ecx + 1u) < 0xA)
		{
			MEM32(eax + ecx * 4u + 0x18u) = condition;
			AIRule_condition_count(eax)++;
			return;
		}
	}
}

/* if slot is below the count at +0x40 and below 10, stores it at +0x44 and returns the array element at
   +0x18 + slot*4. */
uint32_t AIRuleGetCondition(uint32_t rule, uint32_t slot)
{
	uint32_t eax = 0, ecx = 0;

	eax = slot;
	if ((int32_t)eax >= 0)
	{
		ecx = rule;
		if ((int32_t)eax < AIRule_condition_count(ecx) && (int32_t)eax < 0xA)
		{
			AIRule_condition_cursor(ecx) = eax;
			eax = MEM32(ecx + eax * 4u + 0x18u);
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* scans the 1000 records of 0x14 bytes at 0x26E320 for the first whose field at +0xC is zero and returns
   its index, or 0xFFFFFFFF. */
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

/* How many objects of the entity entity's team are within distance of it: walks TargetListBuild's list
   of team -1 when the entity's +0x184 is -1, of team 1 otherwise, and counts the ones whose position
   (GameObjectGetVector) is that near; the entity is not left out. arg0 is not used. */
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
		eax = GameObjectGetVector(object_handle, vector);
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

/* The AI script's condition 0x23 (the table at 0x1B1A48), which no rule of aidata.spt uses: whether
   TeamCountWithinRadius finds nobody within the attention_radius (+0x24) of the entity. */
uint32_t AIConditionNoTeammateNearby(uint32_t ai, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t distance = 0, eax = 0, ecx = 0;

	eax = ai;
	if (eax != 0u)
	{
		ecx = entity;
		if (ecx == 0u)
		{
			eax = 0u;
			return eax;
		}
		distance = EntityAI_attention_radius(eax);
		entity = ecx;
		eax = TeamCountWithinRadius(entity, distance);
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
	uint32_t distance = 0, eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	esi = ai;
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	edi = entity;
	if (edi == 0u)
	{
		eax = 0u;
		return eax;
	}
	handle = EntityAI_target(esi);
	x86_call(ObjectHandleIsAlive, 0x000A760Eu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	distance = EntityAI_attention_radius(esi);
	entity = edi;
	eax = TeamCountWithinRadius(entity, distance);
	edi = eax;
	eax = EntityAI_target(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	distance = EntityAI_attention_radius(esi);
	entity = eax;
	eax = TeamCountWithinRadius(entity, distance);
	t1 = eax - edi;
	overflow = x86_overflow_sub32(eax, edi, 0u);
	zero = t1 == 0u;
	negative = t1 >> 31;
	eax = ((negative ^ overflow) | zero) == 0u;
	return eax;
}

/* The AI script's condition 0x22 (aidata.spt, the table at 0x1B1A48): Flee_ReversePath asks for it true.
   With a path, takes the nearest live one of the entity's targets (the handles at its +0x1A8, +0x1A4 of
   them) and answers whether the node of the path the AI heads to (path_node) is nearer that target than
   the entity is: going on would bring it closer. */
uint32_t AIConditionPathLeadsToTarget(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object_handle = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = ai;
	eax = stack_200000;
	stack_20 = 0x49742400u;
	stack_18 = 0xFFFFFFFFu;
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	edi = entity;
	if (edi == 0u || MEM32(eax + 0xC8u) == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = 0u;
	if ((int16_t)MEM16(edi + 0x1A4u) <= 0)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	ebp = edi + 0x1A8u;
	do
	{
		handle = MEM32(ebp);
		x86_call(ObjectHandleIsAlive, 0x000A76CBu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if (eax != 0u)
		{
			vector = g_esp;
			object_handle = MEM32(ebp);
			GameObjectGetVector(object_handle, vector);
			stack_14 = g_esp;
			stack = edi + 8u;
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
	} while ((int32_t)esi < (int32_t)(int16_t)MEM16(edi + 0x1A4u));
	eax = stack_18;
	if (eax == 0xFFFFFFFFu)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	vector = g_esp;
	object_handle = MEM32(edi + eax * 4u + 0x1A8u);
	GameObjectGetVector(object_handle, vector);
	esi = stack_200000;
	node_handle = MEM32(esi + 0xC8u);
	eax = NodeGetOwnPart(node_handle);
	stack_200000 = g_esp;
	stack = (MEM32(esi + 0xCCu) << 5) + MEM32(eax + 8u);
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

/* The AI script's condition 0x20 (the table at 0x1B1A48), which no rule of aidata.spt uses: whether the
   object of the assigned-target handle at +0x70 is within the parameter radius of the entity's position
   (+8), as VectorDistance gives it. */
uint32_t AIConditionAssignedTargetWithin(uint32_t ai, uint32_t entity, uint32_t radius)
{
	uint32_t a = 0, b = 0, eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, vector = 0;
	uint32_t saved_radius = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_radius = radius;
	esi = ai;
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	edi = entity;
	if (edi != 0u)
	{
		handle = MEM32(esi + 0x70u);
		x86_call(ObjectHandleIsAlive, 0x000A7815u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if (eax != 0u)
		{
			vector = g_esp;
			object_handle = MEM32(esi + 0x70u);
			GameObjectGetVector(object_handle, vector);
			b = g_esp;
			a = edi + 8u;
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

/* The AI script's condition 0x0E (the table at 0x1B1A48), which no rule of aidata.spt uses: whether the
   distance between the point to be at (+0x58 of the AI) and the entity's position (+8) is at most the
   parameter radius. */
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

/* The AI script's condition 0x11 (aidata.spt, the table at 0x1B1A48): GoAlerted and
   GoAttacking_TargetInAttentionRadius ask for it true, GoPursue false. Returns 1 when the distance
   between the positions of the two game objects (ObjectGetTargetHandle, GameObjectGetVector), reduced by
   entity's +0x30 value times 4, is not greater than ai's +0x24, else 0. */
uint32_t AIConditionTargetInAttentionRadius(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, f2 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	stack_1FFFFC = entity;
	ebp = stack_1FFFFC;
	if (ebp == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	esi = ai;
	if (esi != 0u)
	{
		entity = ebp;
		eax = ObjectGetTargetHandle(entity);
		edi = eax;
		if (edi == 0u)
		{
			eax = 0u;
			g_esp = g_esp + 0x18u;
			return eax;
		}
		eax = MEM32(esi + 0x44u);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 8u);
		eax = MEM32(esi + 0x44u);
		MEM32(g_esp) = ecx;
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		edx = MEM32(eax + 0xCu);
		eax = MEM32(esi + 0x44u);
		t1 = GameObjectLastHandle;
		MEM32(g_esp + 4u) = edx;
		if (eax != t1)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		vector = g_esp + 0xCu;
		object_handle = edi;
		MEM32(g_esp + 8u) = MEM32(eax + 0x10u);
		GameObjectGetVector(object_handle, vector);
		stack = g_esp + 0xCu;
		stack_1C = g_esp;
		ebx = stack_1C;
		ecx = stack;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_1FFFFC = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		f0 = x87_float(stack_1FFFFC);
		eax = MEM32(ebp);
		if (eax != 0u)
			f0 = x87_round(x87_float(stack_1FFFFC) - x87_round(FLOAT_AT(MEM32(eax + 0x30u)) * 4.0));
		t2 = (double)(int32_t)MEM32(esi + 0x24u);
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

/* The AI script's condition 0x16 (aidata.spt, the table at 0x1B1A48): GoAlert_TargetWithinActivityRange
   asks for it true, GoReturn_HaveGoneTooFar false. Returns 1 when the distance from ai's +0xA8 point to
   the position of the object found by ObjectGetTargetHandle (ObjectHandleIsAlive, GameObjectGetVector,
   VectorDistance), reduced by entity's +0x30 value times 4, is less than ai's +0xA4, else 0. */
uint32_t AIConditionTargetInActivityRange(uint32_t ai, uint32_t entity)
{
	uint32_t a = 0, b = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, vector = 0;
	double f0 = 0;

	esi = ai;
	g_esp = g_esp - 0xCu;
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	ebx = entity;
	if (ebx == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	entity = ebx;
	eax = ObjectGetTargetHandle(entity);
	edi = eax;
	handle = edi;
	x86_call(ObjectHandleIsAlive, 0x000A7ACFu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	vector = g_esp;
	object_handle = edi;
	GameObjectGetVector(object_handle, vector);
	b = esi + 0xA8u;
	a = g_esp;
	f0 = VectorDistance(a, b);
	eax = MEM32(ebx);
	if (eax != 0u)
		f0 = x87_round(FLOAT_AT(esi + 0xA0u) - x87_round(FLOAT_AT(MEM32(eax + 0x30u)) * 4.0));
	if (!(f0 < FLOAT_AT(esi + 0xA4u)))
	{
		eax = 0u;
		g_esp = g_esp + 0xCu;
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* clears the four dwords of the record and sets its fifth dword to -1, as gcAIDataReadRules does before
   filling a type entry. */
void AIConditionClear(uint32_t condition)
{
	uint32_t eax = 0, ecx = 0;

	eax = condition;
	ecx = 0u;
	if (eax != 0u)
	{
		AICondition_parameter_BITS(eax) = ecx;
		AICondition_function(eax) = ecx;
		AICondition_expected(eax) = ecx;
		AICondition_number_in_file(eax) = ecx;
		AICondition_number(eax) = -1;
	}
}

/* copies a record into the global table at 0x26E320 with AIConditionCopy after AIConditionsFindFree,
   increments the count at 0x20F7E8, and returns the index or -1 when the table already holds 1000
   entries. */
uint32_t AIConditionsAdd(uint32_t condition)
{
	uint32_t destination = 0, eax = 0, edi = 0, esi = 0, source = 0;

	edi = condition;
	if (edi != 0u && AIConditionCount < 0x3E8)
	{
		eax = AIConditionsFindFree();
		esi = eax;
		if (esi == 0xFFFFFFFFu)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
		source = edi;
		destination = esi * 5u * 4u + AIConditions_VA;
		AIConditionCopy(destination, source);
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
	uint32_t activity = 0, ai = 0, data = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, esi = 0, node_handle = 0, old_handle = 0, steering_handle = 0;
	uint32_t stack_6C = 0, saved_owner_entity = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0x68u;
	stack = ai_data;
	saved_owner_entity = owner_entity;
	esi = stack;
	eax = MEM32(esi + 0xC8u);
	edi = 1u;
	stack_6C = 1u;
	if (eax != 0u)
	{
		node_handle = eax;
		eax = NodeGetOwnPart(node_handle);
		stack = eax;
		eax = (eax & ~0xFFu) | MEM8(esi);
		if ((eax & 0x40u) == 0u && (MEM8(esi + 4u) & 4u) == 0u)
		{
			activity = 6u;
			ai = esi;
			eax = AIStartActivity(ai, activity);
			if (eax == 0u)
			{
				g_esp = g_esp + 0x68u;
				return eax;
			}
			ebx = saved_owner_entity;
			ecx = MEM32(esi + 4u) & ~0x100u;
			entity = ebx;
			MEM32(esi + 0x18u) = 0u;
			MEM32(esi + 4u) = ecx;
			MEM32(esi + 0x1Cu) = edi;
			eax = ObjectGetTargetHandle(entity);
			if (eax == 0u || (MEM32(esi + 4u) & 0x20000u) != 0u)
				MEM32(esi + 0x1Cu) = MEM32(esi + 0x1Cu) | 0x10u;
			edx = MEM32(esi + 4u);
			if (((edx >> 8) & 0x10u) != 0u)
				MEM32(esi + 0x18u) = MEM32(esi + 0x18u) | 0x2000u;
			if (((edx >> 8) & 2u) != 0u)
				stack_6C = 0xFFFFFFFFu;
			if (((edx >> 8) & 8u) != 0u)
				MEM32(esi + 0x18u) = MEM32(esi + 0x18u) | 0x4000u;
			if ((edx & 0x1000000u) != 0u)
				MEM32(esi + 0x18u) = MEM32(esi + 0x18u) | 0x400u;
			x86_rep_stos32(g_esp + 0x2Cu, 0u, 0xFu);
			MEM32(g_esp + 0x2Cu) = MEM32(esi + 0x44u);
			ecx = MEM32(esi + 0x18u);
			MEM32(g_esp + 0x30u) = 0u;
			MEM32(g_esp + 0x44u) = ecx;
			MEM32(g_esp + 0x64u) = 0u;
			MEM32(g_esp + 0x48u) = stack;
			MEM32(g_esp + 0x4Cu) = 0xFFFFFFFFu;
			MEM32(g_esp + 0x50u) = 0xFFFFFFFFu;
			MEM32(g_esp + 0x54u) = stack_6C;
			MEM32(g_esp + 0x5Cu) = 0x3F800000u;
			MEM32(g_esp + 0x34u) = 0x3F800000u;
			if ((edx & 0x800000u) == 0u)
			{
				f0 = FLOAT_AT(MEM32(MEM32(ebx) + 0x30u));
				MEM32(g_esp + 0x38u) = 0x41200000u;
				f0 = x87_round(f0 * 4.0);
			}
			else
			{
				f0 = FLOAT_AT(MEM32(MEM32(ebx) + 0x30u));
				MEM32(g_esp + 0x38u) = 0u;
				f0 = x87_round(f0 * 2.5);
			}
			eax = MEM32(ebx + 0xA0u);
			MEMF(g_esp + 0x58u) = (float)f0;
			data = g_esp + 0x2Cu;
			old_handle = eax;
			eax = FollowPathSteeringReplace(old_handle, data);
			MEM32(ebx + 0xA0u) = eax;
			x86_rep_stos32(g_esp, 0u, 0xBu);
			ecx = MEM32(esi + 0x1Cu);
			entity = ebx;
			edi = 0u;
			MEM32(g_esp) = MEM32(esi + 0x44u);
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 8u) = ecx;
			eax = ObjectGetTargetHandle(entity);
			MEM32(g_esp + 0x10u) = eax;
			if ((MEM32(esi + 4u) & 0x20000u) != 0u)
				MEM32(g_esp + 0x10u) = edi;
			data = g_esp;
			steering_handle = MEM32(ebx + 0xA4u);
			MEM32(g_esp + 0x14u) = 0u;
			MEM32(g_esp + 0x18u) = 0u;
			MEM32(g_esp + 0x1Cu) = 0u;
			MEM32(g_esp + 0x20u) = 0u;
			MEM32(g_esp + 0x24u) = 0u;
			MEM32(g_esp + 0x28u) = 0u;
			MEM32(g_esp + 0xCu) = edi;
			eax = TurnToTargetSteeringReplace(steering_handle, data);
			MEM32(ebx + 0xA4u) = eax;
			edx = MEM32(esi + 4u) & ~0x12u;
			MEM32(esi + 4u) = edx;
			eax = edx;
			if (MEM32(ebx + 0xA0u) != edi)
			{
				eax |= 4u;
				MEM32(esi + 4u) = eax;
			}
		}
	}
	g_esp = g_esp + 0x68u;
	return eax;
}

/* Creates the MovementPatternFigure1Node, MovementPatternFigure3Node and MovementPatternFigure4Node game
   objects once via GameObjectCreate and fills each with a set of positions through PathNodeAddPoint,
   then marks them made. */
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

/* Increments the object's +0x2C0 counter (clamped at 0) and returns 1 when +0x2C4 is in [0,6), +0x2C0 in
   [0,8) and +0x2C8 is 0, 1 or 2, else 0. */
uint32_t MovementPatternFigureAdvancePoint(uint32_t ai)
{
	uint32_t eax = 0, ecx = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	eax = ai;
	t1 = EntityAI_figure_point(eax) + 1u;
	EntityAI_figure_point(eax) = t1;
	if ((int32_t)t1 < 0)
		EntityAI_figure_point(eax) = 0;
	t2 = EntityAI_figure_kind(eax);
	ecx = t2;
	if (t2 == 0u)
	{
		ecx = EntityAI_figure_slot(eax);
		if ((int32_t)ecx >= 0 && (int32_t)ecx < 6)
		{
			eax = EntityAI_figure_point(eax);
			if ((int32_t)eax >= 0 && (int32_t)eax < 8)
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
		ecx = EntityAI_figure_slot(eax);
		if ((int32_t)ecx < 0 || (int32_t)ecx >= 6)
		{
			eax = 0u;
			return eax;
		}
		eax = EntityAI_figure_point(eax);
		if ((int32_t)eax < 0 || (int32_t)eax >= 8)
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

/* Decrements the global count for the old (type, index) pair in the tables at
   0x26E280/0x26E2C0/0x26E300, increments the count for the new pair, and stores the new index at +0x2C4
   and type at +0x2C8. */
uint32_t EntityAISetSlot(uint32_t ai, uint32_t new_kind, uint32_t new_slot, uint32_t old_kind, uint32_t old_slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	t1 = old_kind;
	eax = t1;
	if (t1 == 0u)
	{
		ecx = old_slot;
		if ((int32_t)ecx >= 0 && (int32_t)ecx < 6)
		{
			overflow = 0u;
			eax = MovementPatternFigureSlotUsers(ecx) - 1u;
			negative = eax >> 31;
			MovementPatternFigureSlotUsers(ecx) = eax & ((negative ^ overflow) - 1u);
		}
	}
	else
	{
		t2 = eax;
		eax = t2 - 1u;
		if (t2 == 1u)
		{
			ecx = old_slot;
			if ((int32_t)ecx >= 0 && (int32_t)ecx < 6)
			{
				overflow = 0u;
				eax = MovementPatternFigure1SlotUsers(ecx) - 1u;
				negative = eax >> 31;
				MovementPatternFigure1SlotUsers(ecx) = eax & ((negative ^ overflow) - 1u);
			}
		}
		else if (eax == 1u)
		{
			ecx = old_slot;
			if ((int32_t)ecx >= 0 && (int32_t)ecx < 6)
			{
				overflow = 0u;
				eax = MovementPatternFigure2SlotUsers(ecx) - 1u;
				negative = eax >> 31;
				MovementPatternFigure2SlotUsers(ecx) = eax & ((negative ^ overflow) - 1u);
			}
		}
	}
	edx = new_kind;
	eax = new_slot;
	t3 = edx;
	ecx = t3;
	if (t3 == 0u)
	{
		if ((int32_t)eax >= 0 && (int32_t)eax < 6)
			MovementPatternFigureSlotUsers(eax) = MovementPatternFigureSlotUsers(eax) + 1u;
		ecx = ai;
		EntityAI_figure_slot(ecx) = eax;
		EntityAI_figure_kind(ecx) = edx;
		return eax;
	}
	t4 = ecx;
	ecx = t4 - 1u;
	if (t4 == 1u)
	{
		if ((int32_t)eax < 0 || (int32_t)eax >= 6)
		{
			ecx = ai;
			EntityAI_figure_slot(ecx) = eax;
			EntityAI_figure_kind(ecx) = edx;
			return eax;
		}
		MovementPatternFigure1SlotUsers(eax) = MovementPatternFigure1SlotUsers(eax) + 1u;
		ecx = ai;
		EntityAI_figure_slot(ecx) = eax;
		EntityAI_figure_kind(ecx) = edx;
		return eax;
	}
	if (ecx != 1u || (int32_t)eax < 0 || (int32_t)eax >= 6)
	{
		ecx = ai;
		EntityAI_figure_slot(ecx) = eax;
		EntityAI_figure_kind(ecx) = edx;
		return eax;
	}
	MovementPatternFigure2SlotUsers(eax) = MovementPatternFigure2SlotUsers(eax) + 1u;
	ecx = ai;
	EntityAI_figure_slot(ecx) = eax;
	EntityAI_figure_kind(ecx) = edx;
	return eax;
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

/* Writes 1 to sign_out, or -1 when bit 9 of flags is set, as used by AIAssignPathActionAssignTarget. */
void AIPathActionSetTargetSign(uint16_t flags, uint32_t sign_out)
{
	uint32_t eax = 0;

	eax = sign_out;
	if (eax != 0u)
	{
		MEM32(eax) = 1u;
		if (((flags >> 8) & 2u) != 0u)
			MEM32(eax) = 0xFFFFFFFFu;
	}
}

/* Writes 1 to the dword at eax, or -1 when bit 9 of flags is set. */
void AIPathActionSetTargetSignFromFlags(uint32_t sign_out, uint16_t flags)
{
	MEM32(sign_out) = 1u;
	if (((flags >> 8) & 2u) != 0u)
		MEM32(sign_out) = 0xFFFFFFFFu;
}

/* Copies the object's offset vector out with GameObjectCopyVector, takes the target's position with
   GameObjectGetVector, builds the direction between them and normalizes it with VectorNormalize, scales
   it by a vcRandom distance of 600-900, stores the resulting vector at the object's +0x58, and attaches
   the object to the target with EntityStartFollowAtOffset. */
uint32_t AIFollowAtRandomOffset(uint32_t eax, uint32_t ai_data, uint32_t followed_handle, uint32_t target_handle)
{
	uint32_t ai = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, followed_handle_2 = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, offset = 0, out = 0, owner_entity = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_1FFFF8 = 0, saved_followed_handle = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	saved_followed_handle = followed_handle;
	stack_1FFFF8 = target_handle;
	ebp = stack_1FFFF8;
	if (ebp != 0u)
	{
		esi = ai_data;
		if ((MEM8(esi) & 0x40u) != 0u)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		ebx = followed_handle;
		out = g_esp + 0x18u;
		object = ebx;
		GameObjectCopyVector(object, out);
		MEM32(g_esp + 0x1Cu) = MEM32(esi + 0x5Cu);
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
		GameObjectGetVector(object_handle, vector);
		stack_2C = ebx + 8u;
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
		eax = esi + 0x58u;
		offset = eax;
		MEM32(esi + 0x5Cu) = MEM32(g_esp + 0x10u);
		followed_handle_2 = ebp;
		MEM32(eax) = ecx;
		owner_entity = saved_followed_handle;
		ai = esi;
		MEM32(esi + 0x60u) = MEM32(g_esp + 0x14u);
		eax = EntityStartFollowAtOffset(eax, ai, owner_entity, followed_handle_2, offset);
	}
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Resolves the object from GameObjectLastHandle with GameObjectFromHandle and its target handle with
   ObjectGetTargetHandle, and when ObjectHandleIsAlive accepts that target, calls
   EntityStartFollowAtOffset with the object, the target and a fixed (0, 0, 150) point plus 0.8. */
uint32_t AIFollowTargetAtOffset(uint32_t object)
{
	uint32_t ai = 0, eax = 0, ebx = 0, edi = 0, entity = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, offset = 0, owner_entity = 0;

	ebx = object;
	eax = MEM32(ebx + 0x44u);
	g_esp = g_esp - 0xCu;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	entity = edi;
	eax = ObjectGetTargetHandle(entity);
	esi = eax;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x000A913Cu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0x43160000u;
		if (esi != 0u)
		{
			offset = g_esp;
			followed_handle = esi;
			owner_entity = edi;
			ai = ebx;
			eax = EntityStartFollowAtOffset(eax, ai, owner_entity, followed_handle, offset);
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* When the object's +4 flag bit 4 is clear, gets its target handle with ObjectGetTargetHandle and, if
   ObjectHandleIsAlive accepts it, calls AIFollowAtRandomOffset to compute and send a random point toward
   the target. */
uint32_t AIFollowTargetAtRandomOffset(uint32_t object)
{
	uint32_t ai_data = 0, eax = 0, ebx = 0, edi = 0, entity = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle = 0;

	ebx = object;
	eax = EntityAI_owner(ebx);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if ((MEM8(EntityAI_state_flags_VA(ebx)) & 4u) == 0u)
	{
		entity = edi;
		eax = ObjectGetTargetHandle(entity);
		esi = eax;
		handle = esi;
		x86_call(ObjectHandleIsAlive, 0x000A91BFu, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if (eax != 0u)
		{
			target_handle = esi;
			followed_handle = edi;
			ai_data = ebx;
			eax = AIFollowAtRandomOffset(eax, ai_data, followed_handle, target_handle);
		}
	}
	return eax;
}

/* Resolves the object with GameObjectFromHandle and, when ObjectHandleIsAlive accepts the handle held in
   the object's field 0x70, calls EntityStartFollowAtOffset with that handle and a fixed (0, 0, 150)
   point plus 0.8. */
uint32_t AIFollowAssignedTargetAtOffset(uint32_t object)
{
	uint32_t ai = 0, eax = 0, edi = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, offset = 0, owner_entity = 0;

	esi = object;
	eax = MEM32(esi + 0x44u);
	g_esp = g_esp - 0xCu;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	handle = MEM32(esi + 0x70u);
	x86_call(ObjectHandleIsAlive, 0x000A9212u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		eax = MEM32(esi + 0x70u);
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0x43160000u;
		if (eax != 0u)
		{
			offset = g_esp;
			followed_handle = eax;
			owner_entity = edi;
			ai = esi;
			eax = EntityStartFollowAtOffset(eax, ai, owner_entity, followed_handle, offset);
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* When the object's +0 flag bit 0x40 and +4 flag bit 4 are clear, calls AIFollowAtRandomOffset with the
   handle held in the object's field 0x70 if ObjectHandleIsAlive accepts it. */
uint32_t AIFollowAssignedTargetAtRandomOffset(uint32_t object)
{
	uint32_t ai_data = 0, eax = 0, edi = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle = 0;

	esi = object;
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if ((MEM8(EntityAI_flags_VA(esi)) & 0x40u) == 0u && (MEM8(EntityAI_state_flags_VA(esi)) & 4u) == 0u)
	{
		handle = EntityAI_assigned_target(esi);
		x86_call(ObjectHandleIsAlive, 0x000A929Au, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if (eax != 0u)
		{
			target_handle = EntityAI_assigned_target(esi);
			followed_handle = edi;
			ai_data = esi;
			eax = AIFollowAtRandomOffset(eax, ai_data, followed_handle, target_handle);
		}
	}
	return eax;
}

/* Selects a MovementPatternFigure node (Figure1Node, Figure3Node or Figure4Node) by pattern and index,
   gets its GameObject with GameObjectFromHandle, and transforms the point at the indexed entry of
   NodeGetOwnPart's result with vcTransformPoint. */
uint32_t MovementPatternFigureGetWorldPoint(uint32_t figure, uint32_t slot, uint32_t point_index, uint32_t world_point)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, out = 0, pitch = 0, point = 0, position = 0, roll = 0, rotation = 0;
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
	edi = point_index;
	if ((int32_t)edi < 0)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	t1 = figure;
	ecx = t1;
	if (t1 == 0u)
	{
		if ((int32_t)eax >= 6 || (int32_t)edi >= 8)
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
			if ((int32_t)eax >= 6 || (int32_t)edi >= 8)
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
			if (ecx != 1u || (int32_t)eax >= 6 || (int32_t)edi >= 8)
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
	point = (edi << 5) + MEM32(esi + 8u);
	rotation = g_esp;
	out = saved_world_point;
	ignored_3 = x86_call(vcTransformPoint_entry, 0x000A9414u, 4, out, rotation, point, position);
	eax = 1u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Picks the first of the six slots of the first movement pattern that no entity has
   (MovementPatternFigureSlotUsers), else the one with the fewest, and gives it to the entity with
   EntityAISetSlot; clears its +0x2C0. The first pattern's counterpart of
   MovementPatternFigure1AssignLeastUsedSlot. */
uint32_t MovementPatternFigureAssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t ai = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0;

	esi = ai_data;
	ebx = EntityAI_figure_slot(esi);
	edi = EntityAI_figure_kind(esi);
	edx = 0xFFFFFFFFu;
	EntityAI_figure_point(esi) = 0;
	eax = 0x989680u;
	ecx = 0u;
	do
	{
		if ((int32_t)MovementPatternFigureSlotUsers(ecx) <= 0)
		{
			edx = ecx;
			if (ecx != 0xFFFFFFFFu)
			{
				old_slot = ebx;
				old_kind = edi;
				new_slot = edx;
				new_kind = 0u;
				ai = esi;
				eax = EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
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
			old_slot = ebx;
			old_kind = edi;
			new_slot = edx;
			new_kind = 0u;
			ai = esi;
			eax = EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
		}
		return eax;
	}
	old_slot = ebx;
	old_kind = edi;
	new_slot = 5u;
	new_kind = 0u;
	ai = esi;
	eax = EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
	return eax;
}

/* The same for the second movement pattern (MovementPatternFigure1SlotUsers,
   MovementPatternFigure1WorldPointApply's). */
uint32_t MovementPatternFigure1AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t ai = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0;

	esi = ai_data;
	ebx = EntityAI_figure_slot(esi);
	edi = EntityAI_figure_kind(esi);
	edx = 0xFFFFFFFFu;
	EntityAI_figure_point(esi) = 0;
	ecx = 0x989680u;
	eax = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure1SlotUsers(eax) <= 0)
		{
			edx = eax;
			if (eax != 0xFFFFFFFFu)
			{
				old_slot = ebx;
				old_kind = edi;
				new_slot = edx;
				new_kind = 1u;
				ai = esi;
				eax = EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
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
			old_slot = ebx;
			old_kind = edi;
			new_slot = edx;
			new_kind = 1u;
			ai = esi;
			eax = EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
		}
		return eax;
	}
	old_slot = ebx;
	old_kind = edi;
	new_slot = 5u;
	new_kind = 1u;
	ai = esi;
	eax = EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
	return eax;
}

/* Resets the object's field at 0x2C0 and chooses the first of the six counters at 0x26E280 that is not
   positive, otherwise the one with the smallest value, then calls EntityAISetSlot with slot type 2, that
   index, and the object's fields at 0x2C4 and 0x2C8. */
void MovementPatternFigure2AssignLeastUsedSlot(uint32_t ai_data)
{
	uint32_t ai = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, new_kind = 0, new_slot = 0, old_kind = 0, old_slot = 0;

	esi = ai_data;
	ebx = EntityAI_figure_slot(esi);
	edi = EntityAI_figure_kind(esi);
	edx = 0xFFFFFFFFu;
	EntityAI_figure_point(esi) = 0;
	ecx = 0x989680u;
	eax = 0u;
	do
	{
		if ((int32_t)MovementPatternFigure2SlotUsers(eax) <= 0)
		{
			edx = eax;
			if (eax != 0xFFFFFFFFu)
			{
				old_slot = ebx;
				old_kind = edi;
				new_slot = edx;
				new_kind = 2u;
				ai = esi;
				EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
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
			old_slot = ebx;
			old_kind = edi;
			new_slot = edx;
			new_kind = 2u;
			ai = esi;
			EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
		}
		return;
	}
	old_slot = ebx;
	old_kind = edi;
	new_slot = 5u;
	new_kind = 2u;
	ai = esi;
	EntityAISetSlot(ai, new_kind, new_slot, old_kind, old_slot);
}

/* When the guard argument is nonzero, increments the object's slot counter with
   MovementPatternFigureAdvancePoint (calling MovementPatternFigureAssignLeastUsedSlot when that check
   fails) and, if the object's index at 0x2C4 is valid, gets the movement pattern figure's world point
   with MovementPatternFigureGetWorldPoint and calls EntityStartFollowAtOffset to attach the entity at
   that point. */
uint32_t MovementPatternFigureAttachEntity(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	uint32_t ai = 0, ai_data = 0, eax_2 = 0, edi = 0, esi = 0, figure = 0, followed_handle = 0, offset = 0, owner_entity = 0, point_index = 0, slot = 0, world_point = 0;
	uint32_t saved_owner = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_owner = owner;
	edi = target_handle;
	if (edi == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = object;
	ai = esi;
	eax_2 = MovementPatternFigureAdvancePoint(ai);
	if (eax_2 == 0u)
	{
		ai_data = esi;
		MovementPatternFigureAssignLeastUsedSlot(ai_data);
	}
	eax = MEM32(esi + 0x2C4u);
	if ((int32_t)eax >= 0)
	{
		world_point = g_esp;
		point_index = MEM32(esi + 0x2C0u);
		slot = eax;
		figure = 0u;
		MovementPatternFigureGetWorldPoint(figure, slot, point_index, world_point);
		eax = saved_owner;
		f0 = FLOAT_AT(MEM32(MEM32(eax) + 0x30u));
		offset = g_esp;
		followed_handle = edi;
		owner_entity = eax;
		ai = esi;
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 + f0) + FLOAT_AT(g_esp + 4u));
		eax = EntityStartFollowAtOffset(eax, ai, owner_entity, followed_handle, offset);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Gets movement figure 1's world point for the object with MovementPatternFigureGetWorldPoint, first
   adding the figure with MovementPatternFigure1AssignLeastUsedSlot when
   MovementPatternFigureAdvancePoint finds the movement pattern missing, and passes that point plus a
   scaled float to EntityStartFollowAtOffset. */
uint32_t MovementPatternFigure1WorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	uint32_t ai = 0, ai_data = 0, eax_2 = 0, edi = 0, esi = 0, figure = 0, followed_handle = 0, offset = 0, owner_entity = 0, point_index = 0, slot = 0, world_point = 0;
	uint32_t saved_owner = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_owner = owner;
	edi = target_handle;
	if (edi == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = object;
	ai = esi;
	eax_2 = MovementPatternFigureAdvancePoint(ai);
	if (eax_2 == 0u)
	{
		ai_data = esi;
		MovementPatternFigure1AssignLeastUsedSlot(ai_data);
	}
	eax = MEM32(esi + 0x2C4u);
	if ((int32_t)eax >= 0)
	{
		world_point = g_esp;
		point_index = MEM32(esi + 0x2C0u);
		slot = eax;
		figure = 1u;
		MovementPatternFigureGetWorldPoint(figure, slot, point_index, world_point);
		eax = saved_owner;
		f0 = FLOAT_AT(MEM32(MEM32(eax) + 0x30u));
		offset = g_esp;
		followed_handle = edi;
		owner_entity = eax;
		ai = esi;
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 + f0) + FLOAT_AT(g_esp + 4u));
		eax = EntityStartFollowAtOffset(eax, ai, owner_entity, followed_handle, offset);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Gets movement figure 2's world point for the object with MovementPatternFigureGetWorldPoint, first
   adding the figure with MovementPatternFigure2AssignLeastUsedSlot when
   MovementPatternFigureAdvancePoint finds the movement pattern missing, and passes that point plus a
   scaled float to EntityStartFollowAtOffset. */
uint32_t MovementPatternFigure2WorldPointApply(uint32_t eax, uint32_t object, uint32_t owner, uint32_t target_handle)
{
	uint32_t ai = 0, ai_data = 0, eax_2 = 0, edi = 0, esi = 0, figure = 0, followed_handle = 0, offset = 0, owner_entity = 0, point_index = 0, slot = 0, world_point = 0;
	uint32_t saved_owner = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	saved_owner = owner;
	edi = target_handle;
	if (edi == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	esi = object;
	ai = esi;
	eax_2 = MovementPatternFigureAdvancePoint(ai);
	if (eax_2 == 0u)
	{
		ai_data = esi;
		MovementPatternFigure2AssignLeastUsedSlot(ai_data);
	}
	eax = MEM32(esi + 0x2C4u);
	if ((int32_t)eax >= 0)
	{
		world_point = g_esp;
		point_index = MEM32(esi + 0x2C0u);
		slot = eax;
		figure = 2u;
		MovementPatternFigureGetWorldPoint(figure, slot, point_index, world_point);
		eax = saved_owner;
		f0 = FLOAT_AT(MEM32(MEM32(eax) + 0x30u));
		offset = g_esp;
		followed_handle = edi;
		owner_entity = eax;
		ai = esi;
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 + f0) + FLOAT_AT(g_esp + 4u));
		eax = EntityStartFollowAtOffset(eax, ai, owner_entity, followed_handle, offset);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Returns eax unchanged when the object at object has bit 0x40 at offset 0 or bit 4 at offset 4 set,
   otherwise resolves its own handle at 0x44 with GameObjectFromHandle, reads its target with
   ObjectGetTargetHandle and applies MovementPatternFigureAttachEntity to the resolved target object. */
uint32_t ObjectApplyTargetWorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, ebx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	ebx = object;
	if ((MEM8(EntityAI_flags_VA(ebx)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(ebx)) & 4u) != 0u)
		return eax;
	eax_2 = EntityAI_owner(ebx);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	entity = edi;
	eax_2 = ObjectGetTargetHandle(entity);
	esi = eax_2;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x000A9F62u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		target_handle = esi;
		owner = edi;
		object = ebx;
		eax = MovementPatternFigureAttachEntity(eax, object, owner, target_handle);
	}
	return eax;
}

/* Returns early when the object is flagged (byte +0 or byte +4), else resolves its owner object from the
   handle at +0x44, gets its target with ObjectGetTargetHandle and, when ObjectHandleIsAlive accepts that
   target, calls MovementPatternFigure1WorldPointApply on the object, target and owner. */
uint32_t ObjectTargetMovementPatternFigure1Apply(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, ebx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	ebx = object;
	if ((MEM8(EntityAI_flags_VA(ebx)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(ebx)) & 4u) != 0u)
		return eax;
	eax_2 = EntityAI_owner(ebx);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	entity = edi;
	eax_2 = ObjectGetTargetHandle(entity);
	esi = eax_2;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x000A9FC2u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		target_handle = esi;
		owner = edi;
		object = ebx;
		eax = MovementPatternFigure1WorldPointApply(eax, object, owner, target_handle);
	}
	return eax;
}

/* Returns early when the object is flagged (byte +0 or byte +4), else resolves its owner object from the
   handle at +0x44, gets its target with ObjectGetTargetHandle and, when ObjectHandleIsAlive accepts that
   target, calls MovementPatternFigure2WorldPointApply on the object, target and owner. */
uint32_t ObjectTargetMovementPatternFigure2Apply(uint32_t eax, uint32_t ai)
{
	uint32_t eax_2 = 0, ebx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, owner = 0, target_handle = 0;

	ebx = ai;
	if ((MEM8(EntityAI_flags_VA(ebx)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(ebx)) & 4u) != 0u)
		return eax;
	eax_2 = EntityAI_owner(ebx);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	entity = edi;
	eax_2 = ObjectGetTargetHandle(entity);
	esi = eax_2;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x000AA022u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		target_handle = esi;
		owner = edi;
		object = ebx;
		eax = MovementPatternFigure2WorldPointApply(eax, object, owner, target_handle);
	}
	return eax;
}

/* Returns eax unchanged when the object has bit 0x40 at offset 0 or bit 4 at offset 4 set, otherwise
   resolves its own handle at 0x44 with GameObjectFromHandle and applies
   MovementPatternFigure1WorldPointApply to the object resolved from the handle at 0x70. */
uint32_t ObjectApplyMovementPatternFigure1WorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	esi = object;
	if ((MEM8(EntityAI_flags_VA(esi)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(esi)) & 4u) != 0u)
		return eax;
	eax_2 = EntityAI_owner(esi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	handle = EntityAI_assigned_target(esi);
	x86_call(ObjectHandleIsAlive, 0x000AA078u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		target_handle = EntityAI_assigned_target(esi);
		owner = edi;
		object = esi;
		eax = MovementPatternFigure1WorldPointApply(eax, object, owner, target_handle);
	}
	return eax;
}

/* Returns eax unchanged when the object has bit 0x40 at offset 0 or bit 4 at offset 4 set, otherwise
   resolves its own handle at 0x44 with GameObjectFromHandle and applies
   MovementPatternFigure2WorldPointApply to the object resolved from the handle at 0x70. */
uint32_t ObjectApplyMovementPatternFigure2WorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	esi = object;
	if ((MEM8(EntityAI_flags_VA(esi)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(esi)) & 4u) != 0u)
		return eax;
	eax_2 = EntityAI_owner(esi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	handle = EntityAI_assigned_target(esi);
	x86_call(ObjectHandleIsAlive, 0x000AA0C8u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		target_handle = EntityAI_assigned_target(esi);
		owner = edi;
		object = esi;
		eax = MovementPatternFigure2WorldPointApply(eax, object, owner, target_handle);
	}
	return eax;
}

/* Returns eax unchanged when the object has bit 0x40 at offset 0 or bit 4 at offset 4 set, otherwise
   resolves its own handle at 0x44 with GameObjectFromHandle and applies
   MovementPatternFigureAttachEntity to the object resolved from the handle at 0x70. */
uint32_t ObjectApplyMovementPatternWorldPoint(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, owner = 0, target_handle = 0;

	esi = object;
	if ((MEM8(EntityAI_flags_VA(esi)) & 0x40u) != 0u || (MEM8(EntityAI_state_flags_VA(esi)) & 4u) != 0u)
		return eax;
	eax_2 = EntityAI_owner(esi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	handle = EntityAI_assigned_target(esi);
	x86_call(ObjectHandleIsAlive, 0x000AA118u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		target_handle = EntityAI_assigned_target(esi);
		owner = edi;
		object = esi;
		eax = MovementPatternFigureAttachEntity(eax, object, owner, target_handle);
	}
	return eax;
}

/* Moves the object whose position is at +0x58 one step toward the target whose handle is in *p_ebx,
   taking the direction from GameObjectGetVector and VectorNormalize and the step from VectorDistance
   scaled by the object's vtable speed field, then calls EntityMoveAndTurnToPoint (0.8f, 0.0f); when the
   object's flag bit 8 is set it delegates to EntityFollowPathToPoint. */
void AIMoveTowardTarget(uint32_t ai_data, uint32_t target_handle, uint32_t arg2)
{
	uint32_t a = 0, ai = 0, b = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, owner_entity = 0, point = 0, radius_scale = 0, speed = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, saved_edi = 0, saved_arg2 = 0, saved_target_handle = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = ai_data;
	saved_target_handle = target_handle;
	saved_arg2 = arg2;
	ebp = stack_200000;
	if ((MEM8(ebp) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	eax = MEM32(ebp + 0x44u);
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
	x86_call(ObjectHandleIsAlive, 0x000AAAECu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x24u;
		return;
	}
	if ((MEM8(ebp) & 8u) == 0u)
	{
		vector_2 = g_esp + 0x18u;
		object_handle = edi;
		GameObjectGetVector(object_handle, vector_2);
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
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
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
		edi = ebp + 0x58u;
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
			ai = ebp;
			MEM32(edi) = MEM32(g_esp);
			MEM32(ebp + 0x5Cu) = ecx;
			MEM32(ebp + 0x60u) = edx;
			EntityMoveAndTurnToPoint(eax, ai, owner_entity, point, speed, radius_scale);
		}
		g_esp = g_esp + 0x24u;
		return;
	}
	followed_handle = edi;
	entity = esi;
	ai_data = ebp;
	EntityFollowPathToPoint(ebp, ai_data, entity, followed_handle);
	g_esp = g_esp + 0x24u;
}

/* Resolves the object from its handle at +0x44, and when flag bit 8 is clear sets bit 1 of its +0x18
   flags, takes the target position with GameObjectGetVector and calls EntityMoveAndTurnToPoint (0.0f,
   1.0f), otherwise delegating to EntityFollowPathToPoint. */
uint32_t AIApproachTarget(uint32_t ebp, uint32_t object, uint32_t target_handle)
{
	uint32_t ai = 0, ai_data = 0, eax = 0, ebx = 0, edi = 0, entity = 0, esi = 0, followed_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, owner_entity = 0, point = 0, radius_scale = 0, speed = 0, vector = 0;
	uint32_t saved_target_handle = 0;

	g_esp = g_esp - 0xCu;
	saved_target_handle = target_handle;
	esi = object;
	eax = MEM32(esi + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	ebx = saved_target_handle;
	handle = ebx;
	x86_call(ObjectHandleIsAlive, 0x000AAC64u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if ((MEM8(esi) & 8u) == 0u)
	{
		vector = g_esp;
		object_handle = ebx;
		eax = GameObjectGetVector(object_handle, vector);
		radius_scale = 0u;
		speed = 0x3F800000u;
		point = g_esp;
		owner_entity = edi;
		ai = esi;
		MEM32(esi + 0x18u) = MEM32(esi + 0x18u) | 1u;
		eax = EntityMoveAndTurnToPoint(eax, ai, owner_entity, point, speed, radius_scale);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	followed_handle = ebx;
	entity = edi;
	ai_data = esi;
	eax = EntityFollowPathToPoint(ebp, ai_data, entity, followed_handle);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Resolves the handle in target_handle with ObjectHandleIsAlive and writes 0 through p_eax and returns
   when it is null or the float distance is less than the float limit, otherwise sets bits 6 at offset
   0x18 of object and calls AIMoveTowardTarget on the resolved object and writes 1 through p_eax. */
uint32_t AIMoveTowardTargetIfBeyond(uint32_t object, uint32_t limit, uint32_t target_handle, uint32_t distance)
{
	uint32_t ai_data = 0, arg2 = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle_2 = 0;
	uint32_t saved_distance = 0, saved_limit = 0, saved_object = 0;

	saved_object = object;
	saved_limit = limit;
	saved_distance = distance;
	esi = target_handle;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x000AACCBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u || !(x87_float(saved_distance) >= x87_float(saved_limit)))
	{
		eax = 0u;
		return eax;
	}
	eax = saved_object;
	Entity_velocity_BITS(eax)[1] |= 6u;
	arg2 = saved_limit;
	target_handle_2 = esi;
	ai_data = eax;
	AIMoveTowardTarget(ai_data, target_handle_2, arg2);
	eax = 1u;
	return eax;
}

/* Detaches the object's attachment with GameObjectDetachAttachment, computes heading/pitch/roll with
   MatrixGetHeadingPitchRoll and a direction with VectorSetFromHeadingPitch, and sets the object's
   action-state field to 1 (0x41 when flag bit 1 is set, or-ed with 4 when flag bit 2 is set), bailing
   out early when flag 0x40 is already set. */
void AIStartLanding(uint32_t ebp, uint32_t object, uint32_t owner_entity, uint32_t point)
{
	uint32_t ai = 0, ai_data = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, heading = 0, ignored = 0, matrix = 0, out = 0, pitch = 0, position = 0, radius_scale = 0, roll = 0, speed = 0, target_handle = 0, use_point = 0;
	uint32_t saved_point = 0, saved_owner_entity = 0;

	g_esp = g_esp - 0x18u;
	saved_owner_entity = owner_entity;
	saved_point = point;
	esi = object;
	if ((MEM8(esi) & 0x40u) != 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	ai_data = esi;
	GameObjectDetachAttachment(ai_data);
	eax = MEM32(esi);
	edi = saved_point;
	ebx = saved_owner_entity;
	if ((eax & 0x40u) == 0u)
	{
		if ((eax & 8u) == 0u)
		{
			radius_scale = 0x40400000u;
			speed = 0x3F800000u;
			point = edi;
			owner_entity = ebx;
			ai = esi;
			EntityMoveAndTurnToPoint(eax, ai, owner_entity, point, speed, radius_scale);
		}
		else
		{
			position = edi;
			entity = ebx;
			ai = esi;
			MEM32(esi + 4u) = MEM32(esi + 4u) | 0x400000u;
			EntityStepAlongPath(ai, entity, position, &ignored, &ebp);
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
	entity = ebx;
	target_handle = MEM32(esi + 0x44u);
	EntityReplaceTurnToTargetSteering(ignored, target_handle, entity, position, use_point);
	if (MEM32(ebx + 0xA0u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	ecx = 4u;
	MEM32(esi + 4u) = MEM32(esi + 4u) | 4u;
	MEM32(esi + 0x14u) = 1u;
	if ((MEM8(edi + 0x30u) & 1u) != 0u)
		MEM32(esi + 0x14u) = 0x41u;
	if ((MEM8(edi + 0x30u) & 2u) != 0u)
		MEM32(esi + 0x14u) = MEM32(esi + 0x14u) | ecx;
	g_esp = g_esp + 0x18u;
}

/* Clears flag 0x40 of the object, detaches its attachment with GameObjectDetachAttachment, aligns it
   with MatrixGetHeadingPitchRoll and VectorSetFromHeadingPitch, and sets its action-state field to 9
   (0x49 when flag bit 1 is set, or-ed with 4 when flag bit 2 is set). */
void AIStartTakeOff(uint32_t ebp, uint32_t object, uint32_t owner_entity, uint32_t point)
{
	uint32_t ai = 0, ai_data = 0, eax = 0, ebx = 0, edi = 0, edx = 0, entity = 0, esi = 0, heading = 0, ignored = 0, matrix = 0, out = 0, pitch = 0, position = 0, radius_scale = 0, roll = 0, speed = 0, target_handle = 0, use_point = 0;
	uint32_t saved_point = 0, saved_owner_entity = 0;

	g_esp = g_esp - 0x18u;
	saved_owner_entity = owner_entity;
	saved_point = point;
	esi = object;
	ai_data = esi;
	GameObjectDetachAttachment(ai_data);
	ebx = saved_point;
	edi = saved_owner_entity;
	edx = MEM32(esi) & ~0x40u;
	eax = edx;
	MEM32(esi) = edx;
	if (0u == 0u)
	{
		if ((eax & 8u) == 0u)
		{
			radius_scale = 0x40400000u;
			speed = 0x3F800000u;
			point = ebx;
			owner_entity = edi;
			ai = esi;
			EntityMoveAndTurnToPoint(eax, ai, owner_entity, point, speed, radius_scale);
		}
		else
		{
			position = ebx;
			entity = edi;
			ai = esi;
			MEM32(esi + 4u) = MEM32(esi + 4u) | 0x400000u;
			EntityStepAlongPath(ai, entity, position, &ignored, &ebp);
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
	entity = edi;
	target_handle = MEM32(esi + 0x44u);
	EntityReplaceTurnToTargetSteering(ignored, target_handle, entity, position, use_point);
	if (MEM32(edi + 0xA0u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	eax = 4u;
	MEM32(esi + 4u) = MEM32(esi + 4u) | 4u;
	MEM32(esi + 0x14u) = 9u;
	if ((MEM8(ebx + 0x30u) & 1u) != 0u)
		MEM32(esi + 0x14u) = 0x49u;
	if ((MEM8(ebx + 0x30u) & 2u) != 0u)
		MEM32(esi + 0x14u) = MEM32(esi + 0x14u) | eax;
	g_esp = g_esp + 0x18u;
}

/* The AI script's actions 0x01 and 0x03 (the table at 0x1B1BB8), which no rule of aidata.spt uses: when
   the object is not null and its flag bit 1 is clear, starts activity 2 (moving to its target) with
   AIStartActivity and hands back its answer. */
uint32_t AIActionStartMovingToTarget(uint32_t ai)
{
	uint32_t activity = 0, eax = 0;

	eax = ai;
	if (eax != 0u && (MEM8(EntityAI_state_flags_VA(eax)) & 1u) == 0u)
	{
		activity = 2u;
		ai = eax;
		eax = AIStartActivity(ai, activity);
	}
	return eax;
}

/* The AI script's action 0x02 (aidata.spt, the table at 0x1B1BB8), the rules MoveWithinBattleRange and
   MoveWithinRange_AttendActivityRad. Validates the object and target, gets the target handle with
   ObjectGetTargetHandle, enters state 2 with AIStartActivity, and calls AIMoveTowardTargetIfBeyond with
   the object's +0x28 value clamped down to the float at the target's +0xAC limit (or unclamped when that
   limit is absent or zero). */
uint32_t AIActionMoveWithinRange(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, distance = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, limit = 0, object = 0, target_handle = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	esi = stack;
	if (esi == 0u)
		return eax;
	edi = entity;
	if (edi == 0u || (MEM8(EntityAI_state_flags_VA(esi)) & 1u) != 0u)
		return eax;
	entity = edi;
	eax_2 = ObjectGetTargetHandle(entity);
	ebx = eax_2;
	handle = ebx;
	x86_call(ObjectHandleIsAlive, 0x000AAF27u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
		return eax;
	activity = 2u;
	ai = esi;
	eax = AIStartActivity(ai, activity);
	if (eax == 0u)
		return eax;
	eax_2 = Entity_gun_spec(edi);
	if (eax_2 == 0u)
	{
		distance = EntityAI_target_distance_BITS(esi);
		target_handle = ebx;
		limit = float_to_bits((float)(double)(int32_t)EntityAI_battle_range(esi));
		object = esi;
		eax = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
		return eax;
	}
	ecx = WeaponSpec_range(eax_2);
	if (FLOAT_AT(ecx) == 0.0f)
	{
		distance = EntityAI_target_distance_BITS(esi);
		target_handle = ebx;
		limit = float_to_bits((float)(double)(int32_t)EntityAI_battle_range(esi));
		object = esi;
		eax = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
		return eax;
	}
	f0 = (double)(int32_t)EntityAI_battle_range(esi);
	if (!(f0 < FLOAT_AT(ecx)))
	{
		distance = EntityAI_target_distance_BITS(esi);
		target_handle = ebx;
		limit = MEM32(ecx);
		object = esi;
		eax_2 = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
		return eax_2;
	}
	stack = float_to_bits((float)f0);
	distance = EntityAI_target_distance_BITS(esi);
	target_handle = ebx;
	limit = stack;
	object = esi;
	eax_2 = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
	return eax_2;
}

/* The AI script's action 0x2B (aidata.spt, the table at 0x1B1BB8), the rules
   MoveTowardsTarget_NotVisible and MoveTowardTarget_NotVisible_W_ActivityRng. Unless bit 0 of +4 is set,
   takes the target of the AI ai's object (ObjectGetTargetHandle), enters state 2 (AIStartActivity) and
   moves toward it with AIMoveTowardTargetIfBeyond, beyond a distance from the record at entity+0xAC, or
   twice the float the type's record +0x30 points at, or a quarter of +0x28. */
uint32_t AIActionMoveTowardsTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, distance = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, limit = 0, object = 0, target_handle = 0;
	uint32_t stack = 0;
	double f0 = 0;

	stack = ai;
	esi = stack;
	if (esi != 0u)
	{
		edi = entity;
		if (edi != 0u && (MEM8(EntityAI_state_flags_VA(esi)) & 1u) == 0u)
		{
			entity = edi;
			eax = ObjectGetTargetHandle(entity);
			ebx = eax;
			if (ebx != 0u)
			{
				activity = 2u;
				ai = esi;
				eax = AIStartActivity(ai, activity);
				if (eax == 0u)
					return eax;
				eax_2 = Entity_gun_spec(edi);
				if (eax_2 != 0u)
				{
					ecx = MEM32(eax_2 + 0x4u);
					if (FLOAT_AT(ecx) > 0.0f)
					{
						f0 = (double)(int32_t)EntityAI_battle_range(esi);
						if (!(f0 < FLOAT_AT(ecx)))
						{
							distance = EntityAI_target_distance_BITS(esi);
							target_handle = ebx;
							limit = MEM32(ecx);
							object = esi;
							eax_2 = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
							return eax_2;
						}
						stack = float_to_bits((float)f0);
						distance = EntityAI_target_distance_BITS(esi);
						target_handle = ebx;
						limit = stack;
						object = esi;
						eax_2 = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
						return eax_2;
					}
				}
				edi = Entity_spec(edi);
				if (edi != 0u)
				{
					ecx = EntitySpec_radius(edi);
					if (ecx == 0u || !(FLOAT_AT(ecx) > 0.0f))
					{
						distance = EntityAI_target_distance_BITS(esi);
						target_handle = ebx;
						limit = float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(esi) * 0.25));
						object = esi;
						eax = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
						return eax;
					}
					f0 = FLOAT_AT(ecx);
					distance = EntityAI_target_distance_BITS(esi);
					target_handle = ebx;
					limit = float_to_bits((float)x87_round(f0 + f0));
					object = esi;
					eax_2 = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
					return eax_2;
				}
				distance = EntityAI_target_distance_BITS(esi);
				target_handle = ebx;
				limit = float_to_bits((float)x87_round((double)(int32_t)EntityAI_battle_range(esi) * 0.25));
				object = esi;
				eax = AIMoveTowardTargetIfBeyond(object, limit, target_handle, distance);
				return eax;
			}
		}
	}
	return eax;
}

/* The AI script's action 0x2A (aidata.spt, the table at 0x1B1BB8), the rule FindOverrideTarget. When the
   entity is alive (int16 at +0x1A4 > 1) and its field at +0x1CC is zero, sets the timed field named by
   +0x1AC to 0x12C plus a vcRandom value mod 0x96 with EntitySetTimedField. */
uint32_t AIActionFindOverrideTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t eax_2 = 0, esi = 0, frames = 0, ignored = 0, target_handle = 0;

	if (ai != 0u)
	{
		esi = entity;
		if (esi != 0u && Entity_lock_count(esi) > 1)
		{
			eax = Entity_target_handle(esi);
			if (eax == 0u)
			{
				x86_call(vcRandom_entry, 0x000AB10Bu, 0);
				eax_2 = g_eax;
				ignored = g_ecx;
				frames = x86_urem64(0u, eax_2, 0x96u) + 0x12Cu;
				target_handle = Entity_lock_targets(esi)[1];
				entity = esi;
				eax = EntitySetTimedField(entity, target_handle, frames);
			}
		}
	}
	return eax;
}

/* The AI script's action 0x29 (aidata.spt, the table at 0x1B1BB8), the rule DropTarget. Clears the
   target at +0xBC where the entity's list at +0x1A4 holds more than one. */
uint32_t AIActionDropTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t ecx = 0;

	ecx = ai;
	if (ecx != 0u)
	{
		eax = entity;
		if (eax != 0u && Entity_lock_count(eax) > 1)
			EntityAI_target(ecx) = 0u;
	}
	return eax;
}

/* The AI script's action 0x04 (aidata.spt, the table at 0x1B1BB8), the rule FireOnTarget. Resolves the
   target handle with ObjectGetTargetHandle, calls the entity's +0x2D4 callback, and when
   HandleIsValidTarget and EntityAssignTarget succeed, calls the +0x2D8 callback if AIRollSkillChance
   passes. */
uint32_t AIActionFireOnTarget(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t arg0 = 0, arg1 = 0, eax_2 = 0, ebx = 0, edi = 0, entity_handle = 0, esi = 0, target_handle = 0, target_handle_2 = 0;

	esi = ai;
	if (esi != 0u)
	{
		edi = entity;
		if (edi == 0u)
			return eax;
		entity = edi;
		eax_2 = ObjectGetTargetHandle(entity);
		ebx = eax_2;
		if (EntityAI_fire_on_target(esi) == 0u)
		{
			eax_2 = EntityAI_choose_weapon(esi);
			if (eax_2 != 0u)
			{
				arg1 = edi;
				arg0 = esi;
				x86_icall(eax_2, 0x000AB1A8u, 0x000AB1AAu, 2, arg0, arg1);
			}
		}
		target_handle = ebx;
		eax = HandleIsValidTarget(target_handle);
		if (eax != 0u)
		{
			eax = EntityAI_fire_on_target(esi);
			if (eax != 0u)
			{
				target_handle_2 = ebx;
				entity = edi;
				entity_handle = EntityAI_owner(esi);
				EntityAssignTarget(entity_handle, entity, target_handle_2);
				ai = esi;
				eax = AIRollSkillChance(ai);
				if (eax != 0u)
				{
					arg0 = esi;
					eax = x86_icall(EntityAI_fire_on_target(esi), 0x000AB1DDu, 0x000AB1E3u, 1, arg0);
				}
			}
		}
	}
	return eax;
}

/* The AI script's action 0x08 (aidata.spt, the table at 0x1B1BB8), the rule LookAround. Calls
   EntityCreateAttachedObjectEnteringState. */
uint32_t AIActionLookAround(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, entity_handle = 0;

	eax = ai;
	if (eax != 0u)
	{
		ecx = entity;
		if (ecx != 0u && (MEM8(EntityAI_state_flags_VA(eax)) & 5u) == 0u)
		{
			eax = EntityAI_owner(eax);
			entity = ecx;
			entity_handle = eax;
			eax = EntityCreateAttachedObjectEnteringState(eax, entity_handle, entity);
		}
	}
	return eax;
}

/* The AI script's action 0x1C (aidata.spt, the table at 0x1B1BB8), the rule FollowPath. Calls
   AIStartFollowPath for the entity only when its destroyed flag (bit 0 of +4) is clear. */
uint32_t AIActionFollowPath(uint32_t ai, uint32_t entity)
{
	uint32_t ai_data = 0, eax = 0;

	eax = ai;
	if (eax != 0u && (MEM8(EntityAI_state_flags_VA(eax)) & 1u) == 0u)
	{
		ai_data = eax;
		eax = AIStartFollowPath(ai_data, entity);
	}
	return eax;
}

/* The AI script's action 0x0C (aidata.spt, the table at 0x1B1BB8), the rule ReturnToOrigin. Copies the
   cached transform at +0xA8/+0xAC/+0xB0 back into the entity's +0x58/+0x5C/+0x60, clears flag bit 0x10,
   calls EntityUpdateMovement with that transform, and sets bit 4 when the other object's +0xA0 is
   non-zero. */
uint32_t AIActionReturnToOrigin(uint32_t eax, uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, eax_2 = 0, ecx = 0, edi = 0, edx = 0, esi = 0, position = 0;
	uint32_t saved_entity = 0;

	saved_entity = entity;
	esi = ai;
	if (esi != 0u && (MEM8(EntityAI_state_flags_VA(esi)) & 1u) == 0u)
	{
		activity = 2u;
		ai = esi;
		eax = AIStartActivity(ai, activity);
		if (eax != 0u)
		{
			ecx = EntityAI_origin_BITS(esi)[0];
			edi = saved_entity;
			eax_2 = esi + 0x58u;
			EntityAI_destination_BITS(esi)[1] = EntityAI_origin_BITS(esi)[1];
			edx = EntityAI_state_flags(esi);
			position = eax_2;
			MEM32(eax_2) = ecx;
			entity = edi;
			ai = esi;
			EntityAI_destination_BITS(esi)[2] = EntityAI_origin_BITS(esi)[2];
			EntityAI_state_flags(esi) = edx & ~0x10u;
			EntityUpdateMovement(ebp, ai, entity, position);
			eax = Entity_move_steering(edi);
			if (eax != 0u)
				EntityAI_state_flags(esi) |= 4u;
		}
	}
	return eax;
}

/* The AI script's action 0x1E (table slot 0x1B1C30), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 11, one no behaviour of the file has (AIGetStateCategory puts it with
   Idle, Return and Pause): AIRequestState(ai, 11) and AIRestartTimers. Does nothing without an AI. */
uint32_t AIActionGoState11(uint32_t eax, uint32_t ai_data)
{
	uint32_t ai = 0, esi = 0, next_state = 0;

	esi = ai_data;
	if (esi != 0u)
	{
		next_state = 0xBu;
		ai = esi;
		AIRequestState(eax, ai, next_state);
		ai = esi;
		eax = AIRestartTimers(ai);
	}
	return eax;
}

/* The AI script's action 0x21 (the table at 0x1B1BB8), which no rule of aidata.spt uses: stops the AI
   where it is. Destroys its steering (SteeringDestroy), makes the owner's position (+8) its point to be
   at (+0x58), clears bits 0x40004 of state_flags and sets 0x10, starts activity 0 (AIStartActivity) and
   sets 0x100. */
uint32_t AIActionStop(uint32_t eax, uint32_t ai)
{
	uint32_t activity = 0, destroy_move = 0, destroy_turn = 0, eax_2 = 0, ecx = 0, edx = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = ai;
	if (esi == 0u)
		return eax;
	eax_2 = EntityAI_owner(esi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return eax;
	destroy_move = 1u;
	destroy_turn = 0u;
	entity_handle = EntityAI_owner(esi);
	SteeringDestroy(entity_handle, destroy_turn, destroy_move);
	eax_2 = EntityAI_owner(esi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	ecx = Entity_position_BITS(eax_2)[0];
	eax_2 = EntityAI_owner(esi);
	EntityAI_destination_BITS(esi)[0] = ecx;
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	edx = Entity_position_BITS(eax_2)[1];
	eax_2 = EntityAI_owner(esi);
	EntityAI_destination_BITS(esi)[1] = edx;
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	ecx = (EntityAI_state_flags(esi) & ~0x40004u) | 0x10u;
	activity = 0u;
	ai = esi;
	EntityAI_destination_BITS(esi)[2] = Entity_position_BITS(eax_2)[2];
	EntityAI_state_flags(esi) = ecx;
	AIStartActivity(ai, activity);
	eax = EntityAI_state_flags(esi) | 0x100u;
	EntityAI_state_flags(esi) = eax;
	return eax;
}

/* When the object has a linked object at +0x70 of the right kind, takes that object's target as its own
   (GameObjectSetTargetHandle), or the one EntityGetAI finds for it. */
void AITakeLinkedTarget(uint32_t ai, uint32_t entity)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, target_handle = 0;

	edi = ai;
	if (edi != 0u)
	{
		eax = EntityAI_assigned_target(edi);
		if (eax == 0u || entity == 0u || (eax & 0x7C0000u) != 0x80000u)
			return;
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		entity = eax;
		eax = ObjectGetTargetHandle(entity);
		if (eax != 0u)
		{
			target_handle = eax;
			object = edi;
			GameObjectSetTargetHandle(object, target_handle);
			return;
		}
		eax = EntityAI_assigned_target(edi);
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		entity = eax;
		eax = EntityGetAI(entity);
		esi = eax;
		if (esi != 0u)
		{
			handle = EntityAI_last_hostile(esi);
			x86_call(ObjectHandleIsAlive, 0x000AB5CCu, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				eax = EntityAI_last_hostile(esi);
				if (eax != 0u)
				{
					target_handle = eax;
					object = edi;
					GameObjectSetTargetHandle(object, target_handle);
					return;
				}
			}
		}
	}
}

/* Makes the AI's assigned_target its target (+0xBC): picks one first when it has none and its +0x84 is
   not negative (EntitySelectTarget), drops it when it is dead (and bit 3 of +8 when +0x84 is negative,
   else picks another), and with bit 3 of +8 set asks for Attack (AIRequestState 3) unless the state's
   category is 2. From AIInitialize when bit 2 of +8 is set and from GameObjectUpdateTarget, a state's
   start. */
void AITakeAssignedTarget(uint32_t ai, uint32_t entity)
{
	bool L_0AB624 = false;
	uint32_t eax = 0, edi = 0, entity_ai = 0, entity_record = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, next_state = 0;

	esi = ai;
	if (esi == 0u)
		return;
	eax = EntityAI_assigned_target(esi);
	edi = entity;
	if (eax != 0u)
		L_0AB624 = true;
	else if (EntityAI_target_type(esi) >= 0)
	{
		entity_record = edi;
		entity_ai = esi;
		EntitySelectTarget(entity_ai, entity_record);
		eax = EntityAI_assigned_target(esi);
		L_0AB624 = eax != 0u;
	}
	if (L_0AB624)
	{
		if (EntityAI_target(esi) == eax)
			return;
		handle = eax;
		x86_call(ObjectHandleIsAlive, 0x000AB632u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
		if (eax == 0u)
		{
			EntityAI_assigned_target(esi) = eax;
			if (EntityAI_target_type(esi) < 0)
			{
				EntityAI_target_flags(esi) &= ~8u;
				return;
			}
			entity_record = edi;
			entity_ai = esi;
			EntitySelectTarget(entity_ai, entity_record);
			if (EntityAI_assigned_target(esi) == 0u)
				return;
		}
		if ((MEM8(EntityAI_target_flags_VA(esi)) & 8u) != 0u)
		{
			ai = esi;
			eax = AIGetStateCategory(ai);
			if (eax != 2u)
			{
				next_state = 3u;
				ai = esi;
				AIRequestState(eax, ai, next_state);
			}
		}
		EntityAI_target(esi) = EntityAI_assigned_target(esi);
	}
}

/* The AI script's action 0x24 (aidata.spt, the table at 0x1B1BB8), the rule StrafeAttack. When
   AIUpdateAlert succeeds, either calls EntityCreateAttachedObjectIfStateAllowed with the entity's +0xBC
   value and the controller (with a 1 or 0 last flag), or, for the +8 flag with no +0xA0 on the target,
   calls EntityAttachToVisiblePathNode and AIActionStop. */
uint32_t AIActionStrafeAttack(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t zero = 0;
	uint32_t eax_2 = 0, edi = 0, entity_handle = 0, esi = 0, kind = 0, speed = 0, target_handle = 0, target_handle_2 = 0;

	esi = ai;
	if (esi == 0u)
		return eax;
	edi = entity;
	if (edi == 0u || (MEM8(EntityAI_state_flags_VA(esi)) & 1u) != 0u || (MEM8(EntityAI_flags_VA(esi)) & 0x40u) != 0u)
		return eax;
	ai = esi;
	eax_2 = x86_call(AIUpdateAlert, 0x000AB6C3u, 1, ai);
	if (eax_2 != 0u)
	{
		eax_2 = EntityAI_flags(esi);
		if ((eax_2 & 8u) == 0u)
		{
			if ((eax_2 & 0x10u) == 0u)
			{
				eax = EntityAI_target(esi);
				kind = 0u;
				speed = 0x3F800000u;
				target_handle_2 = eax;
				entity = edi;
				entity_handle = EntityAI_owner(esi);
				eax = EntityCreateAttachedObjectIfStateAllowed(eax, entity_handle, entity, target_handle_2, speed, kind);
				return eax;
			}
			kind = 1u;
			speed = 0x3F800000u;
			target_handle_2 = EntityAI_target(esi);
			entity = edi;
			entity_handle = EntityAI_owner(esi);
			eax_2 = EntityCreateAttachedObjectIfStateAllowed(eax_2, entity_handle, entity, target_handle_2, speed, kind);
			return eax_2;
		}
		eax = Entity_move_steering(edi);
		if (eax != 0u)
			return eax;
		target_handle = EntityAI_target(esi);
		ai = esi;
		eax = EntityAttachToVisiblePathNode(ai, target_handle);
		zero = eax == 0u;
		if (zero == 0u)
			return eax;
		ai = esi;
		eax = AIActionStop(eax, ai);
		return eax;
	}
	eax = Entity_move_steering(edi);
	if (eax == 0u)
		return eax;
	eax &= 0x3F800u;
	zero = eax - 0x2800u == 0u;
	if (zero == 0u)
		return eax;
	ai = esi;
	eax = AIActionStop(eax, ai);
	return eax;
}

/* The AI script's action 0x26 (the table at 0x1B1BB8), which no rule of aidata.spt uses: resolves the
   entity's target handle (ObjectGetTargetHandle) and moves it toward it (AIApproachTarget). */
uint32_t AIActionApproachTarget(uint32_t eax, uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t eax_2 = 0, esi = 0, object = 0, target_handle = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			entity = eax;
			eax_2 = ObjectGetTargetHandle(entity);
			target_handle = eax_2;
			object = esi;
			eax = AIApproachTarget(ebp, object, target_handle);
		}
	}
	return eax;
}

/* The AI script's action 0x27 (aidata.spt, the table at 0x1B1BB8), the rule Go_PreviousState_Timer_15.
   AIRequestState and AIRestartTimers. */
uint32_t AIActionGoPreviousState(uint32_t eax, uint32_t ai)
{
	uint32_t eax_2 = 0, esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		ai = esi;
		eax_2 = AIGetPreviousState(ai);
		next_state = eax_2;
		ai = esi;
		AIRequestState(eax_2, ai, next_state);
		ai = esi;
		eax = AIRestartTimers(ai);
	}
	return eax;
}

/* Appends rule to the array at +4 while the count at +0x80 is below 0x1E and increments that count. */
void AIStateAddRule(uint32_t state, uint32_t rule)
{
	uint32_t eax = 0, ecx = 0;

	eax = state;
	ecx = AIState_rule_count(eax);
	if ((int32_t)ecx < 0x1E)
	{
		MEM32(eax + ecx * 4u + 4u) = rule;
		AIState_rule_count(eax)++;
		return;
	}
}

/* When index is a valid index below the count at +0x80, records it at +0x7C and returns the array entry
   at +4, otherwise returns 0. */
uint32_t AIStateGetRule(uint32_t state, uint32_t index)
{
	uint32_t eax = 0, ecx = 0;

	ecx = state;
	if (ecx != 0u)
	{
		eax = index;
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x1E && (int32_t)eax < AIState_rule_count(ecx))
		{
			AIState_rule_cursor(ecx) = eax;
			eax = MEM32(ecx + eax * 4u + 4u);
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Scans the 0xB0-byte entries at 0x25110C up to the count at 0x20F804 with crt_stricmp and returns the
   matching entry's index, or 0xFFFFFFFF when none matches. */
uint32_t AIRuleFindByName(uint32_t name)
{
	uint16_t esi = 0;
	uint32_t eax = 0, edi = 0, first = 0, second = 0;

	esi = 0u;
	if (AIRuleCount <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	edi = name;
	eax = 0u;
	for (;;)
	{
		second = edi;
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

/* Re-initializes every 0xB0-byte entry from 0x2510D4 to below 0x259A54 through AIRuleClearConditions,
   zeroes its fields and sets the count at 0x20F804 to 0. */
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

/* The AI script's action 0x2F (aidata.spt, the table at 0x1B1BB8), the rule TurnTowardsSound. For
   entities with +0x98 at most 0x14A it enters state 0x10 with AIStartActivity and calls
   EntityReplaceTurnToTargetSteering, otherwise when AIGetActivity returns 0x10 it calls AIActionStop and
   SteeringDestroy. */
uint32_t AIActionTurnTowardsSound(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, destroy_move = 0, destroy_turn = 0, eax_2 = 0, edi = 0, entity_handle = 0, esi = 0, position = 0, target_handle = 0, use_point = 0;

	esi = ai;
	if (esi == 0u)
		return eax;
	edi = entity;
	if (edi == 0u)
		return eax;
	eax = EntityAI_state_flags(esi);
	if ((eax & 1u) != 0u)
		return eax;
	if (EntityAI_timer(esi) <= 0x14Au)
	{
		if ((eax & 4u) != 0u)
			return eax;
		activity = 0x10u;
		ai = esi;
		eax = AIStartActivity(ai, activity);
		if (eax == 0u)
			return eax;
		use_point = 0u;
		position = esi + 0x64u;
		entity = edi;
		target_handle = EntityAI_owner(esi);
		eax = EntityReplaceTurnToTargetSteering(eax, target_handle, entity, position, use_point);
		return eax;
	}
	ai = esi;
	eax = AIGetActivity(ai);
	if (eax != 0x10u)
		return eax;
	ai = esi;
	AIActionStop(eax, ai);
	destroy_move = 1u;
	destroy_turn = 1u;
	entity_handle = EntityAI_owner(esi);
	eax_2 = SteeringDestroy(entity_handle, destroy_turn, destroy_move);
	return eax_2;
}

/* The AI script's action 0x2E (the table at 0x1B1BB8), which no rule of aidata.spt uses: with a target
   handle that is valid, takes of the entities of GameObjectFamilies(11) the nearest to the target that
   the raycast sees clear (SceneRaycastIsClear, VectorDistance, a 1,000,000 limit) and stores its handle
   at +0x48 of the object. */
uint32_t AIActionFindNearestTarget(uint32_t ai, uint32_t entity)
{
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, end = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object_handle = 0, start = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, saved_entity = 0, saved_ai = 0;
	double f0 = 0;

	g_esp = g_esp - 0x18u;
	saved_ai = ai;
	saved_entity = entity;
	eax = ai;
	ebx = 0u;
	stack_1C = 0u;
	stack = 0x49742400u;
	if (eax != 0u)
	{
		ecx = entity;
		if (ecx != ebx && (MEM8(eax + 4u) & 5u) == 0u)
		{
			entity = ecx;
			eax = ObjectGetTargetHandle(entity);
			esi = eax;
			handle = esi;
			x86_call(ObjectHandleIsAlive, 0x000AB999u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			if (eax != 0u)
			{
				vector = g_esp + 0xCu;
				object_handle = esi;
				eax = GameObjectGetVector(object_handle, vector);
				edi = MEM32(GameObjectFamilies(11) + 0x68u);
				ebp = MEM32(edi + 0x28u);
				if ((int32_t)ebp <= 0)
				{
					g_esp = g_esp + 0x18u;
					return eax;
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
							eax = MEM32(saved_entity);
							if (eax != 0u)
							{
								eax = MEM32(eax + 0x30u);
								if (eax != 0u)
									MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 4u) + FLOAT_AT(eax));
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
				eax = stack_1C;
				if (eax != 0u)
					MEM32(saved_ai + 0x48u) = eax;
			}
		}
	}
	g_esp = g_esp + 0x18u;
	return eax;
}

/* The AI script's action 0x2D (aidata.spt, the table at 0x1B1BB8), the rule Flee_ReversePath. Attaches
   the given target entity to the entity and sets the entity's target to the object stored at offset 0xC8
   using GameObjectSetTarget with priority -1 or 1 based on flag bit 9. */
uint32_t AIActionFleeReversePath(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t ai_data = 0, attach_flags = 0, direction = 0, eax_2 = 0, esi = 0, target_node = 0;
	uint32_t saved_eax = 0;

	esi = ai;
	if (esi == 0u)
		return eax;
	eax = entity;
	if (eax == 0u || EntityAI_path(esi) == 0u)
		return eax;
	ai = esi;
	AIActionStop(eax, ai);
	eax_2 = EntityAI_state_flags(esi);
	saved_eax = eax_2;
	if (((eax_2 >> 8) & 2u) == 0u)
	{
		direction = 0xFFFFFFFFu;
		target_node = EntityAI_path(esi);
		ai_data = esi;
		attach_flags = saved_eax;
		eax = GameObjectSetTarget(ai_data, target_node, direction, attach_flags);
		return eax;
	}
	direction = 1u;
	target_node = EntityAI_path(esi);
	ai_data = esi;
	attach_flags = saved_eax;
	eax_2 = GameObjectSetTarget(ai_data, target_node, direction, attach_flags);
	return eax_2;
}

/* The AI script's action 0x28 (aidata.spt, the table at 0x1B1BB8), the rule MaintainDist. For a live
   entity whose float at +0xB8 is between 0 and 50, enters state 0xF with AIStartActivity, attaches it to
   the target's game object with AIActionStop, then calls EntityFollowPathToNearestEntity with 50.0f when
   bit 3 of its flags is set, otherwise AIActionMaintainDistFaceTarget. */
uint32_t AIActionMaintainDist(uint32_t eax, uint32_t ebp, uint32_t ai, uint32_t entity)
{
	uint32_t activity = 0, eax_2 = 0, ebx = 0, edi = 0, entity_handle = 0, esi = 0, min_distance = 0, target_handle = 0, turn_speed = 0;
	double f0 = 0, t1 = 0, t2 = 0;

	esi = ai;
	if (esi == 0u)
		return eax;
	edi = entity;
	if (edi == 0u || (MEM8(EntityAI_state_flags_VA(esi)) & 1u) != 0u)
		return eax;
	f0 = (double)EntityAI_target_distance(esi);
	t1 = 5e+01;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 >= t1)
		return eax;
	f0 = (double)EntityAI_target_distance(esi);
	t2 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 == t2)
		return eax;
	activity = 0xFu;
	ai = esi;
	eax = AIStartActivity(ai, activity);
	if (eax == 0u)
		return eax;
	entity = edi;
	eax = ObjectGetTargetHandle(entity);
	ai = esi;
	ebx = eax;
	eax = AIActionStop(eax, ai);
	eax = (eax & ~0xFFu) | MEM8(EntityAI_flags_VA(esi));
	if ((eax & 8u) != 0u)
	{
		target_handle = ebx;
		min_distance = 0x42480000u;
		ai = esi;
		eax_2 = EntityFollowPathToNearestEntity(ebp, ai, min_distance, target_handle);
		return eax_2;
	}
	turn_speed = 0x3F4CCCCDu;
	target_handle = ebx;
	entity = edi;
	entity_handle = EntityAI_owner(esi);
	eax = AIActionMaintainDistFaceTarget(eax, entity_handle, entity, target_handle, turn_speed);
	return eax;
}

/* The AI script's action 0x0D (aidata.spt, the table at 0x1B1BB8), the rules GoIdle_NoTarget,
   GoIdle_TimedOut and GoIdle_HaveReturned. Enters AI state 1, Idle (AIRequestState), with the target at
   +0xBC cleared, and AIRestartTimers. */
uint32_t AIActionGoIdle(uint32_t eax, uint32_t ai)
{
	uint32_t esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		next_state = 1u;
		ai = esi;
		EntityAI_target(esi) = 0u;
		AIRequestState(eax, ai, next_state);
		ai = esi;
		eax = AIRestartTimers(ai);
	}
	return eax;
}

/* The AI script's action 0x0E (aidata.spt, the table at 0x1B1BB8), the rules GoAlerted and
   GoAlert_TargetWithinActivityRange. Enters AI state 2, Alert (AIRequestState), unless
   AIGetStateCategory says it is there. */
uint32_t AIActionGoAlert(uint32_t eax, uint32_t ai)
{
	uint32_t esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		ai = esi;
		eax = AIGetStateCategory(ai);
		if (eax == 1u)
		{
			next_state = 2u;
			ai = esi;
			eax = AIRequestState(eax, ai, next_state);
		}
	}
	return eax;
}

/* The AI script's action 0x0F (aidata.spt, the table at 0x1B1BB8), the GoAttacking rules. Enters AI
   state 3, Attack (AIRequestState), and AIRestartTimers with +0x98 kept. */
uint32_t AIActionGoAttack(uint32_t eax, uint32_t ai, uint32_t entity)
{
	uint32_t edi = 0, esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = entity;
		if (eax != 0u)
		{
			next_state = 3u;
			ai = esi;
			AIRequestState(eax, ai, next_state);
			edi = EntityAI_timer(esi);
			ai = esi;
			eax = AIRestartTimers(ai);
			EntityAI_timer(esi) = edi;
		}
	}
	return eax;
}

/* The AI script's action 0x10 (aidata.spt, the table at 0x1B1BB8), the rule GoPursue. Enters AI state 8,
   Pursue (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoPursue(uint32_t eax, uint32_t ai)
{
	uint32_t esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = EntityAI_state_flags(esi);
		if ((eax & 1u) == 0u && (eax & 0x20000u) == 0u)
		{
			next_state = 8u;
			ai = esi;
			AIRequestState(eax, ai, next_state);
			ai = esi;
			eax = AIRestartTimers(ai);
		}
	}
	return eax;
}

/* The AI script's action 0x11 (aidata.spt, the table at 0x1B1BB8), the rule GoSearch_TargetOutOfRange.
   Enters AI state 9, Search (AIRequestState), and AIRestartTimers. */
uint32_t AIActionGoSearch(uint32_t eax, uint32_t ai)
{
	uint32_t esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = EntityAI_state_flags(esi);
		if ((eax & 1u) == 0u && (eax & 0x20000u) == 0u)
		{
			next_state = 9u;
			ai = esi;
			AIRequestState(eax, ai, next_state);
			ai = esi;
			eax = AIRestartTimers(ai);
		}
	}
	return eax;
}

/* The AI script's action 0x12 (aidata.spt, the table at 0x1B1BB8), the rules GoReturn_NoTarget and
   GoReturn_HaveGoneTooFar. Enters AI state 7, Return (AIRequestState), with the target at +0xBC cleared,
   and AIRestartTimers. */
uint32_t AIActionGoReturn(uint32_t eax, uint32_t ai)
{
	uint32_t esi = 0, next_state = 0;

	esi = ai;
	if (esi != 0u)
	{
		eax = ((int32_t)EntityAI_owner(esi) >> 11) & 0x7Fu;
		if (eax != 0x29u && eax != 0x37u)
		{
			eax = EntityAI_state_flags(esi);
			if ((eax & 1u) == 0u && (EntityAI_path(esi) == 0u || (eax & 0x20000u) == 0u))
			{
				next_state = 7u;
				ai = esi;
				EntityAI_target(esi) = 0u;
				AIRequestState(eax, ai, next_state);
				ai = esi;
				eax = AIRestartTimers(ai);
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
	uint32_t ai = 0, esi = 0, next_state = 0;

	esi = ai_data;
	if (esi != 0u)
	{
		next_state = 4u;
		ai = esi;
		AIRequestState(eax, ai, next_state);
		ai = esi;
		AIRestartTimers(ai);
		eax = EntityAI_state_flags(esi) & ~1u;
		EntityAI_state_flags(esi) = eax;
	}
	return eax;
}

/* The AI script's action 0x14 (table slot 0x1B1C08), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 5, one no behaviour of the file has (category 3): AIRequestState(ai, 5)
   and AIRestartTimers. */
uint32_t AIActionGoState5(uint32_t eax, uint32_t ai_data)
{
	uint32_t ai = 0, esi = 0, next_state = 0;

	esi = ai_data;
	if (esi != 0u)
	{
		next_state = 5u;
		ai = esi;
		AIRequestState(eax, ai, next_state);
		ai = esi;
		eax = AIRestartTimers(ai);
	}
	return eax;
}

/* The AI script's action 0x15 (table slot 0x1B1C0C), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 10, one no behaviour of the file has (category 1, with Idle, Return and
   Pause): AIRequestState(ai, 10) and AIRestartTimers. */
uint32_t AIActionGoState10(uint32_t eax, uint32_t ai_data)
{
	uint32_t ai = 0, esi = 0, next_state = 0;

	esi = ai_data;
	if (esi != 0u)
	{
		next_state = 0xAu;
		ai = esi;
		AIRequestState(eax, ai, next_state);
		ai = esi;
		eax = AIRestartTimers(ai);
	}
	return eax;
}

/* The AI script's action 0x16 (table slot 0x1B1C10), which no rule of aidata.spt uses: the Go actions'
   way into the behaviour state 12, one no behaviour of the file has (category 3): AIRequestState(ai, 12)
   and AIRestartTimers. */
uint32_t AIActionGoState12(uint32_t eax, uint32_t ai_data)
{
	uint32_t ai = 0, esi = 0, next_state = 0;

	esi = ai_data;
	if (esi != 0u)
	{
		next_state = 0xCu;
		ai = esi;
		AIRequestState(eax, ai, next_state);
		ai = esi;
		eax = AIRestartTimers(ai);
	}
	return eax;
}

/* The AI script's action 0x17 (table slot 0x1B1C14), which no rule of aidata.spt uses: starts activity
   6, the one AIActionFollowMovementPattern starts, and when it is taken steps path_node by one if the AI
   holds a path (+0xC8), then AIRestartTimers. */
uint32_t AIActionStartMovementPatternNextNode(uint32_t eax, uint32_t ai_data)
{
	uint32_t activity = 0, ai = 0, esi = 0;

	esi = ai_data;
	if (esi != 0u)
	{
		activity = 6u;
		ai = esi;
		eax = AIStartActivity(ai, activity);
		if (eax != 0u)
		{
			if (EntityAI_path(esi) != 0u)
				EntityAI_path_node(esi)++;
			ai = esi;
			eax = AIRestartTimers(ai);
		}
	}
	return eax;
}

/* The AI script's action 0x1D (the table at 0x1B1BB8), which no rule of aidata.spt uses: sends the owner
   the parameter mode as an integer with EntityRequestMode, what the level's "AI Set Transform" action
   does. */
uint32_t AIActionSetTransform(uint32_t eax, uint32_t ai, uint32_t mode)
{
	uint32_t entity = 0, esi = 0, mode_2 = 0;

	esi = ai;
	if (esi != 0u)
	{
		mode_2 = x87_ftol(x87_float(mode));
		entity = EntityAI_owner(esi);
		EntityRequestMode(entity, mode_2, &eax, &esi);
	}
	return eax;
}

/* The AI script's action 0x2C (the table at 0x1B1BB8), which no rule of aidata.spt uses: starts activity
   6 (a movement pattern, AIStartActivity) and then, by the mode (the parameter arg1 as an integer),
   follows at an offset from the stored target (1: AIFollowAssignedTargetAtOffset, 2: the same if not
   flagged) or, for 3, picks the movement pattern to apply from the type of the handle at +0x70 and the
   squared length of the vector at +0x14 against 22500 and 5625. */
uint32_t AIActionMovementPatternByMode(uint32_t eax, uint32_t ai, uint32_t mode)
{
	uint32_t a = 0, activity = 0, b = 0, eax_2 = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0;
	uint32_t saved_esi = 0, saved_mode = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;
	double f0 = 0, t4 = 0, t5 = 0;

	saved_mode = mode;
	esi = ai;
	if (esi == 0u)
		return eax;
	eax = EntityAI_state_flags(esi);
	if ((eax & 1u) != 0u || (eax & 0x20000u) != 0u)
		return eax;
	handle = EntityAI_assigned_target(esi);
	x86_call(ObjectHandleIsAlive, 0x000ABE0Cu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax == 0u)
		return eax;
	activity = 6u;
	ai = esi;
	eax = AIStartActivity(ai, activity);
	if (eax == 0u)
		return eax;
	t1 = x87_ftol(x87_float(saved_mode));
	eax_2 = t1 - 1u;
	if (t1 == 1u)
	{
		object = esi;
		eax = AIFollowAssignedTargetAtOffset(object);
		return eax;
	}
	t2 = eax_2;
	eax_2 = t2 - 1u;
	if (t2 == 1u)
	{
		object = esi;
		eax_2 = AIFollowAssignedTargetAtRandomOffset(object);
		return eax_2;
	}
	t3 = eax_2;
	eax = t3 - 1u;
	if (t3 != 1u)
		return eax;
	ecx = EntityAI_assigned_target(esi);
	eax = ((int32_t)ecx >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 5u)
			return eax;
		saved_esi = esi;
		object = saved_esi;
		eax = ObjectApplyMovementPatternWorldPoint(eax, object);
		return eax;
	}
	if (ecx != GameObjectLastHandle)
	{
		handle = ecx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	eax += 0x14u;
	b = eax;
	a = eax;
	f0 = Vector3DotProduct(a, b);
	t4 = 2.25e+04;
	saved_esi = esi;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 1u);
	if (f0 > t4)
	{
		object = saved_esi;
		eax = ObjectApplyMovementPatternFigure2WorldPoint(eax, object);
		return eax;
	}
	t5 = 5625.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
	if (!(f0 > t5))
	{
		object = saved_esi;
		eax = ObjectApplyMovementPatternWorldPoint(eax, object);
		return eax;
	}
	object = saved_esi;
	eax = ObjectApplyMovementPatternFigure1WorldPoint(eax, object);
	return eax;
}

/* The AI script's action 0x20 (aidata.spt, the table at 0x1B1BB8), the rule FollowMovementPattern. Reads
   the object's target handle with ObjectGetTargetHandle, bails out if the object's flags at +4 have bit
   1 or 0x20000 set, enters state 6 with AIStartActivity, then by the integer float argument spawns at
   the target offset (AIFollowTargetAtOffset), at a random target offset (AIFollowTargetAtRandomOffset),
   or, for a type-2 object, applies ObjectTargetMovementPatternFigure1Apply or
   ObjectTargetMovementPatternFigure2Apply depending on whether the object's self dot product
   (Vector3DotProduct) is above 5625.0 or 22500.0. */
uint32_t AIActionFollowMovementPattern(uint32_t esi, uint32_t edi, uint32_t ai, uint32_t entity, uint32_t mode)
{
	uint32_t a = 0, activity = 0, b = 0, eax = 0, ecx = 0, edi_2 = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0;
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
	entity = MEM32(g_esp + 4u);
	eax = ObjectGetTargetHandle(entity);
	esi_2 = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	eax = x86_call(ObjectHandleIsAlive, 0x000ABEECu, 0);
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
		eax = ObjectApplyTargetWorldPoint(eax, object);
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
			eax = ObjectApplyTargetWorldPoint(eax, object);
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
	uint32_t eax = 0, esi = 0, file_2 = 0;

	esi = file;
	file_2 = esi;
	gcAIDataReadRules(file_2);
	file_2 = esi;
	gcAIDataReadStates(file_2);
	file_2 = esi;
	gcAIDataReadBehaviours(file_2);
	file_2 = esi;
	gcAIDataReadThemes(file_2);
	eax = 1u;
	return eax;
}

/* Shuts down the AI subsystem by returning AIDataRelease, called from LevelShutdown. */
uint32_t AIShutdown(void)
{
	return AIDataRelease();
}

/* Copies a formation template, 30 floats: ten slots of an offset of three floats each, in the leader's
   frame, in units of twice the follower's radius. */
void FormationTemplateCopy(uint32_t destination, uint32_t source)
{
	uint32_t eax = 0, ecx = 0;

	ecx = destination;
	if (ecx != 0u)
	{
		eax = source;
		if (eax != 0u)
		{
			FormationTemplate_offsets_BITS(ecx)[0] = FormationTemplate_offsets_BITS(eax)[0];
			FormationTemplate_offsets_BITS(ecx)[1] = FormationTemplate_offsets_BITS(eax)[1];
			FormationTemplate_offsets_BITS(ecx)[2] = FormationTemplate_offsets_BITS(eax)[2];
			FormationTemplate_offsets_BITS(ecx)[3] = FormationTemplate_offsets_BITS(eax)[3];
			FormationTemplate_offsets_BITS(ecx)[4] = FormationTemplate_offsets_BITS(eax)[4];
			FormationTemplate_offsets_BITS(ecx)[5] = FormationTemplate_offsets_BITS(eax)[5];
			FormationTemplate_offsets_BITS(ecx)[6] = FormationTemplate_offsets_BITS(eax)[6];
			FormationTemplate_offsets_BITS(ecx)[7] = FormationTemplate_offsets_BITS(eax)[7];
			FormationTemplate_offsets_BITS(ecx)[8] = FormationTemplate_offsets_BITS(eax)[8];
			FormationTemplate_offsets_BITS(ecx)[9] = FormationTemplate_offsets_BITS(eax)[9];
			FormationTemplate_offsets_BITS(ecx)[10] = FormationTemplate_offsets_BITS(eax)[10];
			FormationTemplate_offsets_BITS(ecx)[11] = FormationTemplate_offsets_BITS(eax)[11];
			FormationTemplate_offsets_BITS(ecx)[12] = FormationTemplate_offsets_BITS(eax)[12];
			FormationTemplate_offsets_BITS(ecx)[13] = FormationTemplate_offsets_BITS(eax)[13];
			FormationTemplate_offsets_BITS(ecx)[14] = FormationTemplate_offsets_BITS(eax)[14];
			FormationTemplate_offsets_BITS(ecx)[15] = FormationTemplate_offsets_BITS(eax)[15];
			FormationTemplate_offsets_BITS(ecx)[16] = FormationTemplate_offsets_BITS(eax)[16];
			FormationTemplate_offsets_BITS(ecx)[17] = FormationTemplate_offsets_BITS(eax)[17];
			FormationTemplate_offsets_BITS(ecx)[18] = FormationTemplate_offsets_BITS(eax)[18];
			FormationTemplate_offsets_BITS(ecx)[19] = FormationTemplate_offsets_BITS(eax)[19];
			FormationTemplate_offsets_BITS(ecx)[20] = FormationTemplate_offsets_BITS(eax)[20];
			FormationTemplate_offsets_BITS(ecx)[21] = FormationTemplate_offsets_BITS(eax)[21];
			FormationTemplate_offsets_BITS(ecx)[22] = FormationTemplate_offsets_BITS(eax)[22];
			FormationTemplate_offsets_BITS(ecx)[23] = FormationTemplate_offsets_BITS(eax)[23];
			FormationTemplate_offsets_BITS(ecx)[24] = FormationTemplate_offsets_BITS(eax)[24];
			FormationTemplate_offsets_BITS(ecx)[25] = FormationTemplate_offsets_BITS(eax)[25];
			FormationTemplate_offsets_BITS(ecx)[26] = FormationTemplate_offsets_BITS(eax)[26];
			FormationTemplate_offsets_BITS(ecx)[27] = FormationTemplate_offsets_BITS(eax)[27];
			FormationTemplate_offsets_BITS(ecx)[28] = FormationTemplate_offsets_BITS(eax)[28];
			FormationTemplate_offsets_BITS(ecx)[29] = FormationTemplate_offsets_BITS(eax)[29];
		}
	}
}

/* Copies into the second argument the template of the formation kind (2, 3, 4 or 6) for the group's
   number of members (+0x5C, 2 to 10) from the tables at 0x1B77F0: kind 2 a wedge, 3 a single file, 4 two
   files side by side, 6 a wedge ahead of the leader. */
void FormationTemplateGet(uint32_t ai_group, uint32_t template, uint32_t formation)
{
	uint32_t destination = 0, eax = 0, ecx = 0, edx = 0, source = 0;

	eax = ai_group;
	if (eax == 0u)
		return;
	ecx = formation - 1u;
	if (ecx > 5u)
		return;
	switch (ecx)
	{
	case 1:
		eax = AIGroup_count(eax) - 2u;
		if (eax > 8u)
			return;
		switch (eax)
		{
		case 0:
			eax = template;
			source = FormationWedgeTemplates_VA;
			destination = eax;
			FormationTemplateCopy(destination, source);
			return;
		case 1:
			ecx = template;
			source = FormationWedgeTemplates(1);
			destination = ecx;
			FormationTemplateCopy(destination, source);
			return;
		case 2:
			edx = template;
			source = FormationWedgeTemplates(2);
			destination = edx;
			FormationTemplateCopy(destination, source);
			return;
		case 3:
			eax = template;
			source = FormationWedgeTemplates(3);
			destination = eax;
			FormationTemplateCopy(destination, source);
			return;
		case 4:
			ecx = template;
			source = FormationWedgeTemplates(4);
			destination = ecx;
			FormationTemplateCopy(destination, source);
			return;
		case 5:
			edx = template;
			source = FormationWedgeTemplates(5);
			destination = edx;
			FormationTemplateCopy(destination, source);
			return;
		case 6:
			eax = template;
			source = FormationWedgeTemplates(6);
			destination = eax;
			FormationTemplateCopy(destination, source);
			return;
		case 7:
			ecx = template;
			source = FormationWedgeTemplates(7);
			destination = ecx;
			FormationTemplateCopy(destination, source);
			return;
		case 8:
			edx = template;
			source = FormationWedgeTemplates(8);
			destination = edx;
			FormationTemplateCopy(destination, source);
			return;
		}
		break;
	case 2:
		eax = template;
		source = FormationColumnTemplate_VA;
		destination = eax;
		FormationTemplateCopy(destination, source);
		return;
	case 5:
		ecx = template;
		source = FormationInvertedWedgeTemplate_VA;
		destination = ecx;
		FormationTemplateCopy(destination, source);
		return;
	case 3:
		eax = AIGroup_count(eax) - 2u;
		if (eax > 8u)
			return;
		switch (eax)
		{
		case 0:
			edx = template;
			source = FormationBlockTemplates_VA;
			destination = edx;
			FormationTemplateCopy(destination, source);
			return;
		case 1:
			eax = template;
			source = FormationBlockTemplates(1);
			destination = eax;
			FormationTemplateCopy(destination, source);
			return;
		case 2:
			ecx = template;
			source = FormationBlockTemplates(2);
			destination = ecx;
			FormationTemplateCopy(destination, source);
			return;
		case 3:
			edx = template;
			source = FormationBlockTemplates(3);
			destination = edx;
			FormationTemplateCopy(destination, source);
			return;
		case 4:
			eax = template;
			source = FormationBlockTemplates(4);
			destination = eax;
			FormationTemplateCopy(destination, source);
			return;
		case 5:
			ecx = template;
			source = FormationBlockTemplates(5);
			destination = ecx;
			FormationTemplateCopy(destination, source);
			return;
		case 6:
			edx = template;
			source = FormationBlockTemplates(6);
			destination = edx;
			FormationTemplateCopy(destination, source);
			return;
		case 7:
			eax = template;
			source = FormationBlockTemplates(7);
			destination = eax;
			FormationTemplateCopy(destination, source);
			return;
		case 8:
			ecx = template;
			source = FormationBlockTemplates(8);
			destination = ecx;
			FormationTemplateCopy(destination, source);
			return;
		}
		break;
	case 0:
	case 4:
		return;
	}
}

/* Takes the entity group's child at the given index with AIGroupGetMember and AIGroupGetFirstMember,
   copies the child's fields with GameObjectCopyMatrix, builds a direction from its heading and pitch
   with MatrixGetHeadingPitchRoll and VectorSetFromHeadingPitch, normalizes it with VectorNormalize and
   adds it to the child's own vector field, so AIGroupSpreadMembers can spread the group's children
   apart. */
void AIGroupMemberAlignWithLeader(uint32_t group, uint32_t member_index, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi_2 = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object = 0, out = 0, out_2 = 0, pitch = 0, position = 0, roll = 0, vector = 0;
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
	eax = AIGroupGetMember(group, position);
	edi = eax;
	g_esp = g_esp + 8u;
	if (edi != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		group = MEM32(g_esp);
		eax = AIGroupGetFirstMember(group);
		esi_2 = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = EntityAI_owner(esi_2);
		eax = x86_call(ObjectHandleIsAlive, 0x000F5E0Au, 0);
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
		eax = EntityAI_owner(esi_2);
		if (eax != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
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
		MEM32(g_esp) = EntityAI_owner(esi_2);
		object = MEM32(g_esp + 4u);
		out_2 = MEM32(g_esp + 8u);
		GameObjectCopyMatrix(object, out_2);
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
		eax = edi + 0x88u;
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

/* One of the three rules of AIGroupSpreadMembers: adds to a child's steering sum (+0x88) the way to the
   point of its nearest neighbour, scaled by the distance, so that it turns away when it is nearer than 1
   and toward it when it is farther. */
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
	GameObjectCopyVector(object, out);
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

/* One of the three rules of AIGroupSpreadMembers: divides the sum of the group's positions by its number
   of members and adds to a child's steering sum (+0x88) the way to that centre. */
uint32_t AIGroupMemberSteerToCentre(uint32_t ebp, uint32_t ai_group, uint32_t member_index, uint32_t centre)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, group = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object = 0, out = 0, vector = 0;
	uint32_t saved_eax = 0, stack = 0, saved_centre = 0, stack_200000 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	stack_200000 = ai_group;
	saved_centre = centre;
	edi = stack_200000;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x18u;
		return ebp;
	}
	group = edi;
	eax = AIGroupGetMember(group, member_index);
	esi = eax;
	stack_200000 = float_to_bits((float)x87_round(1.0 / (double)(int32_t)MEM32(edi + 0x5Cu)));
	ebx = saved_centre;
	eax = saved_centre;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_200000));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	out = g_esp + 0xCu;
	object = eax;
	GameObjectCopyVector(object, out);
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
	eax = esi + 0x88u;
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

/* Places a child of a group in its formation: takes the template of the kind (FormationTemplateGet), the
   slot's offset, scales it by twice the child's radius and stores it as the child's wanted position
   (+0x58) in the group's frame. */
uint32_t AIGroupPlaceInFormation(uint32_t eax, uint32_t ai_group, uint32_t member_index, uint32_t slot, uint32_t formation)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, formation_2 = 0, group = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, pitch = 0, roll = 0, template = 0, vector = 0;
	uint32_t saved_formation = 0, saved_slot = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA8u;
	saved_slot = slot;
	saved_formation = formation;
	ebp = ai_group;
	if (ebp != 0u)
	{
		group = ebp;
		eax = AIGroupGetMember(group, member_index);
		esi = eax;
		if (esi != 0u)
		{
			group = ebp;
			eax = AIGroupGetFirstMember(group);
			if (eax == 0u)
			{
				g_esp = g_esp + 0xA8u;
				return eax;
			}
			eax_2 = EntityAI_owner(eax);
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
				ebx = eax_2;
			}
			else
				ebx = GameObjectLastObject;
			eax_2 = EntityAI_owner(esi);
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
				edi = eax_2;
			}
			else
				edi = GameObjectLastObject;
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
			f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(edi)));
			MEM32(g_esp + 0xCu) = g_esp + 0x10u;
			MEMF(g_esp + 0x20u) = (float)x87_round(f0 + f0);
			ebx = MEM32(g_esp + 0x1Cu);
			eax_2 = MEM32(g_esp + 0xCu);
			f1 = x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(g_esp + 0x20u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(g_esp + 0x20u));
			MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * FLOAT_AT(g_esp + 0x20u));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t2;
			EntityAI_destination_BITS(esi)[0] = MEM32(g_esp + 0x10u);
			EntityAI_destination_BITS(esi)[1] = MEM32(g_esp + 0x14u);
			EntityAI_destination_BITS(esi)[2] = MEM32(g_esp + 0x18u);
			eax = EntityAI_state_flags(esi) & ~0x10u;
			EntityAI_state_flags(esi) = eax;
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

/* For the child list of the entity group it is given, sums the children's GameObjectCopyVector
   positions, then for each child from index 1 up uses AIGroupSortNearestFirst and
   AIGroupFindNearestMember to take the direction away from its nearest neighbour, normalises it, scales
   it by 100.0 and writes the resulting position with AIGroupMemberKeepSpacing,
   AIGroupMemberAlignWithLeader and AIGroupMemberSteerToCentre, clearing bit 0x10 of the child's flags;
   called from AIGroupUpdate. */
uint32_t AIGroupSpreadMembers(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t group)
{
	uint32_t ai_group = 0, centre = 0, distance = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_3 = 0, member_index = 0, object = 0, out = 0, point = 0, position = 0, reference_index = 0;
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
	eax = AIGroupGetFirstMember(group);
	MEM32(ebp_2 - 0x18u) = eax;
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
		eax = AIGroupGetMember(group, position);
		ebx_2 = eax;
		g_esp = g_esp + 8u;
		if (ebx_2 != 0u)
		{
			eax = EntityAI_owner(ebx_2);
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
			edx = EntityAI_owner(ebx_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			object = MEM32(g_esp + 4u);
			out = MEM32(g_esp + 8u);
			GameObjectCopyVector(object, out);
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
		eax = AIGroupGetMember(group, position);
		esi_2 = eax;
		g_esp = g_esp + 8u;
		if (esi_2 != 0u)
		{
			eax = EntityAI_owner(esi_2);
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
			edx = EntityAI_owner(esi_2);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2 - 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			object = MEM32(g_esp + 4u);
			out = MEM32(g_esp + 8u);
			GameObjectCopyVector(object, out);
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
				eax = AIGroupGetMember(group, position);
				edi_2 = eax;
				eax = EntityAI_owner(edi_2);
				g_esp = g_esp + 8u;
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
				edx = EntityAI_owner(edi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 - 0x2Cu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				object = MEM32(g_esp + 4u);
				out = MEM32(g_esp + 8u);
				GameObjectCopyVector(object, out);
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
			edi_2 = esi_2 + 0x88u;
			MEM32(edi_2) = 0u;
			EntityAI_push_BITS(esi_2)[1] = 0u;
			EntityAI_push_BITS(esi_2)[2] = 0u;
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
			AIGroupMemberAlignWithLeader(group, member_index, &ebx_2, &ebp_2, &esi_2, &edi_2);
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
			GameObjectCopyVector(object, out);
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
			MEM32(esi_2 + 0x8Cu) = 0u;
			MEM32(ebp_2 - 0xCu) = edi_2;
			MEM32(ebp_2 - 0x20u) = ebp_2 - 0x2Cu;
			MEM32(ebp_2 - 0x10u) = esi_2 + 0x58u;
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
			MEM32(esi_2 + 4u) = MEM32(esi_2 + 4u) & ~0x10u;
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

/* Replaces the target handles at offsets 0x40 and 0x44 with a new handle when they match the old handle
   in the passed structure. */
void AITargetTriggerReplaceTargetHandles(uint32_t object, uint32_t data)
{
	uint32_t eax = 0;

	if (data == 0u)
		return;
	eax = OnAITargetTrigger_watched(object);
	if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u && eax == ObjectReplacedMessage_old_node(data))
	{
		OnAITargetTrigger_watched(object) = ObjectReplacedMessage_new_node(data);
		return;
	}
	eax = OnAITargetTrigger_target(object);
	if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u && eax == ObjectReplacedMessage_old_node(data))
		OnAITargetTrigger_target(object) = ObjectReplacedMessage_new_node(data);
}

/* Initializes the target trigger state from globals at 0x1A8638, clears the target handles, and calls
   TriggerInitialize. */
void AITargetTriggerReset(uint32_t data, uint32_t object, uint32_t entry, uint32_t trigger_handle)
{
	uint32_t data_2 = 0, eax = 0, ecx = 0, handle = 0, trigger = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	if (data != 0u)
	{
		data_2 = data;
		eax = trigger_handle;
		trigger = object;
		handle = eax;
		TriggerInitialize(handle, trigger, data_2);
		ecx = object;
		MEM32(Trigger_name_VA(ecx)) = MEM32(OnAITargetText_VA);
		MEM32(Trigger_name_VA(ecx) + 0x4u) = MEM32(OnAITargetText_VA + 0x4u);
		MEM32(Trigger_name_VA(ecx) + 0x8u) = MEM32(OnAITargetText_VA + 0x8u);
		MEM8(Trigger_name_VA(ecx) + 0xCu) = MEM8(OnAITargetText_VA + 0xCu);
		OnAITargetTrigger_watched(object) = 0u;
		OnAITargetTrigger_target(object) = 0u;
		OnAITargetTrigger_resolved(object) = 0u;
		OnAITargetTrigger_target_type(object) = -1;
		MEM32(saved_entry + 0x18u) = 0xFFFFFFFFu;
	}
}

/* Checks whether the entity resolved from the passed handle contains the given entity or handle, using
   EntityGetAI and NodeGetOwnPart. */
uint32_t AITargetTriggerContainsEntity(uint32_t target_handle, uint32_t entity)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, esi = 0, node_handle = 0;

	esi = entity;
	entity_2 = esi;
	edi = target_handle;
	ebx = 0u;
	eax = EntityGetAI(entity_2);
	if (eax == 0u)
	{
		if (Entity_lock_on(esi) == 0u)
		{
			eax = 0u;
			return eax;
		}
		esi = Entity_lock_targets(esi)[0];
	}
	else
		esi = EntityAI_target(eax);
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	if ((edi & 0x7C0000u) != 0x2C0000u || (edi & 0x3F800u) != 0x7800u)
	{
		if (esi == edi && edi != 0u)
			ebx = 1u;
		eax = ebx;
		return eax;
	}
	node_handle = edi;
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

/* Resolves the target handles at offsets 0x40 and 0x44 through PlayerStandInEntityNodeGetObject and
   GameObjectFromHandle, storing the resolved object's field at offset 0x44. */
void AITargetTriggerResolveTargetHandles(uint32_t object)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0;

	eax = OnAITargetTrigger_watched(object);
	if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u)
	{
		node_handle = eax;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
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
	eax = OnAITargetTrigger_target(object);
	if ((eax & 0x7C0000u) != 0x2C0000u || (eax & 0x3F800u) != 0x800u)
		return;
	node_handle = eax;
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

/* Updates an AITargetTrigger: copies its flags word to the caller's out pointer, and when it has a
   target handle, resolves it with AITargetTriggerResolveTargetHandles and checks it with
   AITargetTriggerContainsEntity, walking NodeGetOwnPart entries and GameObjectFromHandle/EntityGetAI
   results to decide whether to call TriggerFlagSet or TriggerFlagClear. */
void AITargetTriggerUpdateTargets(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, node_handle = 0, target_handle = 0, trigger = 0;
	uint32_t saved_eax = 0, stack = 0;

	esi = object;
	MEM32(data) = Trigger_state(esi);
	ebx = 0u;
	if (OnAITargetTrigger_watched(esi) == 0u)
	{
		if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
			return;
		trigger = esi;
		TriggerFlagClear(trigger);
		return;
	}
	if (OnAITargetTrigger_resolved(esi) == ebx)
	{
		AITargetTriggerResolveTargetHandles(esi);
		OnAITargetTrigger_resolved(esi) = 1u;
	}
	ecx = OnAITargetTrigger_watched(esi);
	eax = ((int32_t)ecx >> 18) & 0x1Fu;
	if (eax != 2u)
	{
		if (eax != 0xBu || (ecx & 0x3F800u) != 0x7800u)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) == 0u)
				return;
			trigger = esi;
			TriggerFlagClear(trigger);
			return;
		}
		node_handle = ecx;
		eax = NodeGetOwnPart(node_handle);
		saved_eax = eax;
		if (eax == ebx)
		{
			OnAITargetTrigger_watched(esi) = ebx;
			return;
		}
		stack = ebx;
		if ((int32_t)MEM32(eax + 0x350u) <= (int32_t)ebx)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			{
				trigger = esi;
				TriggerFlagClear(trigger);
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
					if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
						return;
					trigger = esi;
					TriggerFlagSet(trigger);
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
						if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
							return;
						trigger = esi;
						TriggerFlagSet(trigger);
						return;
					}
				}
				else
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
						edi = eax;
					}
					else
						edi = GameObjectLastObject;
					if (edi == 0u || MEM32(edi + 0x1A0u) == 0u)
					{
						if (ebx != 0u)
						{
							if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
								return;
							trigger = esi;
							TriggerFlagSet(trigger);
							return;
						}
					}
					else
					{
						ecx = OnAITargetTrigger_target(esi);
						if (ecx == 0u)
						{
							entity = edi;
							eax = EntityGetAI(entity);
							if (eax == 0u)
								edi = MEM32(edi + 0x1A8u);
							else
								edi = EntityAI_target(eax);
							if (edi != 0u && (((int32_t)edi >> 11) & 0x7Fu) == (uint32_t)OnAITargetTrigger_target_type(esi))
							{
								if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
									return;
								trigger = esi;
								TriggerFlagSet(trigger);
								return;
							}
							ebx = 0u;
						}
						else
						{
							entity_2 = edi;
							eax = AITargetTriggerContainsEntity(ecx, entity_2);
							ebx = eax;
							if (ebx != 0u)
							{
								if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
									return;
								trigger = esi;
								TriggerFlagSet(trigger);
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
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			trigger = esi;
			TriggerFlagClear(trigger);
		}
		return;
	}
	if (ecx != GameObjectLastHandle)
	{
		handle = ecx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_3);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi == ebx)
	{
		OnAITargetTrigger_watched(esi) = ebx;
		return;
	}
	if ((uint32_t)OnAITargetTrigger_target_type(esi) == 0xFFFFFFFFu)
	{
		target_handle = OnAITargetTrigger_target(esi);
		entity_2 = edi;
		eax = AITargetTriggerContainsEntity(target_handle, entity_2);
		if (eax == ebx)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			{
				trigger = esi;
				TriggerFlagClear(trigger);
			}
			return;
		}
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			return;
		trigger = esi;
		TriggerFlagSet(trigger);
		return;
	}
	entity = edi;
	eax = EntityGetAI(entity);
	if (eax == ebx)
	{
		if (Entity_lock_on(edi) == ebx)
		{
			if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
			{
				trigger = esi;
				TriggerFlagClear(trigger);
			}
			return;
		}
		edi = Entity_lock_targets(edi)[0];
	}
	else
		edi = EntityAI_target(eax);
	if (edi == ebx || (((int32_t)edi >> 11) & 0x7Fu) != (uint32_t)OnAITargetTrigger_target_type(esi))
	{
		if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		{
			trigger = esi;
			TriggerFlagClear(trigger);
		}
		return;
	}
	if ((MEM8(Trigger_state_VA(esi)) & 2u) != 0u)
		return;
	trigger = esi;
	TriggerFlagSet(trigger);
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIScheduleRule(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIScheduleStateStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIScheduleStateStart(g_eax, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void StrikeCallNearestNode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StrikeCallNearestNode(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectIsInFrontCone_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectIsInFrontCone(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void AIActionMaintainDistFaceTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIActionMaintainDistFaceTarget(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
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

void AIDataRecordsResetReturnZero_entry(void)
{
	g_eax = AIDataRecordsResetReturnZero();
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

void EntityAISetTypeIndex_entry(void)
{
	EntityAISetTypeIndex(ARG32(0));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIGroupClear(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PoolEntryInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PoolEntryInitialize(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void PoolEntryAllocate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PoolEntryAllocate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIGroupDestroy(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIGroupCreate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void TypeIndexScaleValue_entry(void)
{
	x87_push(TypeIndexScaleValue(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void TypeIndexRandomValue_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(TypeIndexRandomValue(ARG32(0)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TypeIndexGetConstant_entry(void)
{
	g_eax = TypeIndexGetConstant(ARG32(0));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionHasAssignedTarget(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionHasTarget(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TeamCountWithinRadius(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionNoTeammateNearby_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionNoTeammateNearby(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionOutnumbered_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionOutnumbered(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionPathLeadsToTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionPathLeadsToTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIConditionAssignedTargetWithin_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIConditionAssignedTargetWithin(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void AIPathActionSetTargetSign_entry(void)
{
	AIPathActionSetTargetSign(ARG32(0), ARG32(1));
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

void MovementPatternFigureAttachEntity_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MovementPatternFigureAttachEntity(g_eax, ARG32(0), ARG32(1), ARG32(2));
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

void ObjectApplyTargetWorldPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectApplyTargetWorldPoint(g_eax, ARG32(0));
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

void ObjectApplyMovementPatternWorldPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectApplyMovementPatternWorldPoint(g_eax, ARG32(0));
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

void AITargetTriggerUpdateTargets_entry(void)
{
	AITargetTriggerUpdateTargets(g_eax, g_ecx);
	g_esp += 4u;
}
