/**
 *    Name:        game/objects.c
 *    Description: the game's objects: families of types, handles, pools, messages and states
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets or clears bit 2 of a cinema's flags, set when it is skipped (CinemaSkipSet) and cleared when it
   ends. */
void CinemaNodeSetSkipped(uint32_t object_handle, uint32_t paused)
{
	uint32_t cinema_node = 0, cinema_node_handle = 0, flags = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	cinema_node_handle = object_handle;
	if (cinema_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(cinema_node_handle, &cinema_node, &ignored, &ignored_2);
	else
		cinema_node = GameObjectLastObject;
	t1 = paused;
	flags = CinemaNode_flags(cinema_node);
	if (t1 == 0u)
	{
		CinemaNode_flags(cinema_node) = flags & ~2u;
		return;
	}
	CinemaNode_flags(cinema_node) = flags | 2u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t index;
	uint32_t target_handle;
} PlayerRequestModeInControls_Locals;

/* Asks the entity of a player for a mode (0 to 3, as PlayerRequestModeChange) only while the player's
   controls are the number given, or whatever they are when it is 0; the pads' functions use it to force
   the fighter near the level's floor. */
uint32_t PlayerRequestModeInControls(uint32_t object_handle, uint32_t index, uint32_t target_handle)
{
	PlayerRequestModeInControls_Locals *local = NULL;
	uint32_t eax = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, index_2 = 0, target_handle_2 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (PlayerRequestModeInControls_Locals *)XBOX_PTR(frame);
	local->at_0 = object_handle;
	local->index = index;
	local->target_handle = target_handle;
	esi = local->at_0;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		index_2 = local->index;
		if ((int32_t)index_2 >= 0 && (int32_t)index_2 <= 3)
		{
			target_handle_2 = local->target_handle;
			if (target_handle_2 == 0u || MEM32(eax + 0x48u) == target_handle_2)
			{
				local->at_0 = index_2;
				GameObjectSendMessage(0x3EDu, esi, MEM32(eax + 0x44u), frame, 4u, 0u, &eax, &ignored, &ignored_2);
			}
		}
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Takes a reference on the foot dust and dust flyby effect types, for the startups of the Veritech and
   of the vehicles that raise dust. */
uint32_t DustEffectTypesUse(void)
{
	GameObjectTypeUse(4u, 0x3Au);
	return GameObjectTypeUse(4u, 0x41u);
}

/* Gives back the references DustEffectTypesUse takes. */
uint32_t DustEffectTypesRelease(void)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	GameObjectTypeRelease(4u, 0x3Au, &ignored, &ignored_2);
	GameObjectTypeRelease(4u, 0x41u, &eax, &ignored_2);
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and returns 1 only when the object exists and bit 0 of
   its byte at +4 is clear, else 0. */
uint32_t GameObjectHandleIsValid(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u)
		return 0u;
	return 1u;
}

/* Puts an entity where a transform says: its position, orientation and scene object. */
uint32_t EntitySetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, model = 0, object_transform = 0;

	entity_handle = object_handle;
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		object_transform = transform;
		Entity_position(entity)[0] = ObjectTransform_position(object_transform)[0];
		Entity_position(entity)[1] = ObjectTransform_position(object_transform)[1];
		Entity_position(entity)[2] = ObjectTransform_position(object_transform)[2];
		Entity_orientation(entity)[0] = ObjectTransform_rotation(object_transform)[0];
		Entity_orientation(entity)[1] = ObjectTransform_rotation(object_transform)[1];
		Entity_orientation(entity)[2] = ObjectTransform_rotation(object_transform)[2];
		Entity_orientation(entity)[3] = ObjectTransform_rotation(object_transform)[3];
		Entity_orientation(entity)[4] = ObjectTransform_rotation(object_transform)[4];
		Entity_orientation(entity)[5] = ObjectTransform_rotation(object_transform)[5];
		Entity_orientation(entity)[6] = ObjectTransform_rotation(object_transform)[6];
		model = Entity_model(entity);
		Entity_orientation(entity)[7] = ObjectTransform_rotation(object_transform)[7];
		Entity_orientation(entity)[8] = ObjectTransform_rotation(object_transform)[8];
		entity = SceneObjectSetTransform(model, entity + 0x30u, entity + 8u);
	}
	return entity;
}

/* Fills a list with the entity's target and then its lock-ons, up to the number asked and the entity's
   lock-on count, resets the lock-ons, and returns how many it wrote. */
uint32_t ObjectGetTargetHandles(uint32_t entity, uint32_t count, uint32_t handles)
{
	uint32_t count_2 = 0, ebx = 0, edi = 0, entity_2 = 0, entity_handle = 0, handles_2 = 0, i = 0, locked_handle = 0;
	uint32_t stack_1FFFF4 = 0;

	entity_2 = entity;
	entity_handle = ObjectGetTargetHandle(entity_2);
	handles_2 = handles;
	MEM32(handles_2) = entity_handle;
	count_2 = count;
	if ((int32_t)count_2 <= 1)
		return 1u;
	ebx = Entity_lock_count(entity_2);
	if ((int32_t)count_2 <= (int32_t)ebx)
	{
		stack_1FFFF4 = count_2;
		ebx = count_2;
	}
	else
		stack_1FFFF4 = ebx;
	if ((int32_t)ebx <= 1)
		return 1u;
	i = 0u;
	ebx--;
	if ((int32_t)ebx <= 0)
	{
		EntityLockOnKeepFirst(entity_2);
		return stack_1FFFF4;
	}
	edi = handles_2 + 4u;
	do
	{
		locked_handle = EntityLockOnGetHandle(entity_2, i);
		MEM32(edi) = locked_handle;
		i++;
		edi += 4u;
	} while ((int32_t)i < (int32_t)ebx);
	EntityLockOnKeepFirst(entity_2);
	return stack_1FFFF4;
}

/* Writes an entity's orientation and position as one transform. */
uint32_t EntityGetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, object_transform = 0;

	entity_handle = object_handle;
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		object_transform = transform;
		ObjectTransform_position(object_transform)[0] = Entity_position(entity)[0];
		ObjectTransform_position(object_transform)[1] = Entity_position(entity)[1];
		ObjectTransform_position(object_transform)[2] = Entity_position(entity)[2];
		ObjectTransform_rotation(object_transform)[0] = Entity_orientation(entity)[0];
		ObjectTransform_rotation(object_transform)[1] = Entity_orientation(entity)[1];
		ObjectTransform_rotation(object_transform)[2] = Entity_orientation(entity)[2];
		ObjectTransform_rotation(object_transform)[3] = Entity_orientation(entity)[3];
		ObjectTransform_rotation(object_transform)[4] = Entity_orientation(entity)[4];
		ObjectTransform_rotation(object_transform)[5] = Entity_orientation(entity)[5];
		ObjectTransform_rotation(object_transform)[6] = Entity_orientation(entity)[6];
		ObjectTransform_rotation(object_transform)[7] = Entity_orientation(entity)[7];
		entity = Entity_orientation_BITS(entity)[8];
		ObjectTransform_rotation_BITS(object_transform)[8] = entity;
	}
	return entity;
}

/* The slot of the first event queued in an AI's row, made the row's current one; -1 when it has none. */
uint32_t TimedEventRowFindFirst(uint32_t row)
{
	uint32_t ecx = 0, i = 0, row_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 < 0 || (int32_t)row_2 >= 0x26 || TimedEventCounts(row_2) <= 0)
		return 0xFFFFFFFFu;
	i = 0u;
	ecx = row_2 * 0x640u + TimedEvent_in_use_VA(TimedEvents_VA);
	while (MEM32(ecx) == 0u)
	{
		i++;
		ecx += 0x20u;
		if ((int32_t)i >= 0x32)
			return 0xFFFFFFFFu;
	}
	TimedEventCurrent(row_2) = i;
	return i;
}

/* Not a function: the return of TimedEventRowFindFirst, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
void SlotPoolFindFirstUsedSlotReturn(void)
{
}

/* The slot of the next event queued in a row after its current one; -1 when there is no other. */
uint32_t TimedEventRowFindNext(uint32_t row)
{
	uint32_t eax = 0, ecx = 0, row_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		eax = TimedEventCurrent(row_2) + 1u;
		if ((int32_t)eax >= 0x32)
			return 0xFFFFFFFFu;
		ecx = TimedEvent_in_use_VA(TimedEvents(row_2 * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
				return 0xFFFFFFFFu;
		}
		TimedEventCurrent(row_2) = eax;
		return eax;
	}
	return 0xFFFFFFFFu;
}

/* Copies one TimedEvent. */
void TimedEventCopy(uint32_t destination, uint32_t event)
{
	uint32_t timed_event = 0, timed_event_2 = 0;

	timed_event = event;
	if (timed_event != 0u)
	{
		timed_event_2 = destination;
		if (timed_event_2 != 0u)
		{
			TimedEvent_category(timed_event_2) = TimedEvent_category(timed_event);
			TimedEvent_due_time(timed_event_2) = TimedEvent_due_time(timed_event);
			TimedEvent_target(timed_event_2) = TimedEvent_target(timed_event);
			TimedEvent_sender(timed_event_2) = TimedEvent_sender(timed_event);
			TimedEvent_delivered(timed_event_2) = TimedEvent_delivered(timed_event);
			TimedEvent_row(timed_event_2) = TimedEvent_row(timed_event);
			TimedEvent_data(timed_event_2) = TimedEvent_data(timed_event);
			TimedEvent_in_use(timed_event_2) = TimedEvent_in_use(timed_event);
		}
	}
}

/* Not a function: the end of TimedEventCopy: the last two words copied (+0x10, +0x1C). Nothing calls it. */
void TimedEventCopyTail(uint32_t out, uint32_t timed_event)
{
	TimedEvent_data(out) = TimedEvent_data(timed_event);
	TimedEvent_in_use(out) = TimedEvent_in_use(timed_event);
}

/* Empties the queue of timed events of every AI and the pool of their EventData. */
uint32_t TimedEventPoolsReset(void)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, timed_event_due_time_ptr = 0;
	uint32_t t1 = 0, t2 = 0;

	ecx = 0u;
	timed_event_due_time_ptr = TimedEvent_due_time_VA(TimedEvents_VA);
	esi = 0xFFFFFFFFu;
	do
	{
		edx = 0x32u;
		do
		{
			if (timed_event_due_time_ptr - 8u != 0u)
			{
				MEM32(timed_event_due_time_ptr + 4u) = ecx;
				MEM32(timed_event_due_time_ptr) = ecx;
				MEM32(timed_event_due_time_ptr - 4u) = ecx;
				MEM32(timed_event_due_time_ptr - 8u) = ecx;
				MEM32(timed_event_due_time_ptr + 0xCu) = ecx;
				MEM32(timed_event_due_time_ptr + 0x10u) = esi;
				MEM32(timed_event_due_time_ptr + 8u) = ecx;
				MEM32(timed_event_due_time_ptr + 0x14u) = ecx;
			}
			timed_event_due_time_ptr += 0x20u;
			t1 = edx;
			edx = t1 - 1u;
		} while (t1 != 1u);
	} while ((int32_t)timed_event_due_time_ptr < 0x1E5790);
	esi = EventDatas_VA;
	do
	{
		edi = 0x32u;
		do
		{
			eax = EventDataClear(esi);
			esi += 0x34u;
			t2 = edi;
			edi = t2 - 1u;
		} while (t2 != 1u);
	} while ((int32_t)esi < 0x1D68D8);
	return eax;
}

/* The TimedEvent in a row's slot, made the row's current one; 0 outside the 38 rows of 50. */
uint32_t TimedEventRowGetSlot(uint32_t row, uint32_t slot)
{
	uint32_t slot_2 = 0, timed_event_current_index = 0;

	timed_event_current_index = row;
	if ((int32_t)timed_event_current_index >= 0 && (int32_t)timed_event_current_index < 0x26)
	{
		slot_2 = slot;
		if ((int32_t)slot_2 >= 0 && (int32_t)slot_2 < 0x32)
		{
			TimedEventCurrent(timed_event_current_index) = slot_2;
			timed_event_current_index = TimedEvents(timed_event_current_index * 0x32u + slot_2);
			return timed_event_current_index;
		}
	}
	return 0u;
}

/* Counts anew the events queued in a row (TimedEventCounts), for when the count is out of range. */
void TimedEventRowCount(uint32_t pool_row)
{
	uint32_t eax = 0, edx = 0, pool_row_2 = 0;
	uint32_t t1 = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
		return;
	TimedEventCounts(pool_row_2) = 0u;
	eax = pool_row_2 * 0x640u + TimedEvent_in_use_VA(TimedEvents(1));
	edx = 5u;
	do
	{
		if (MEM32(eax - 0x20u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x20u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x40u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x60u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x80u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0xA0u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0xC0u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0xE0u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x100u) != 0u)
			TimedEventCounts(pool_row_2) = TimedEventCounts(pool_row_2) + 1u;
		eax += 0x140u;
		t1 = edx;
		edx = t1 - 1u;
	} while (t1 != 1u);
}

/* Counts anew the EventData in use in a row (EventDataCounts), for when the count is out of range. */
void EventDataRowCount(uint32_t pool_row)
{
	uint32_t eax = 0, edx = 0, pool_row_2 = 0;
	uint32_t t1 = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
		return;
	EventDataCounts(pool_row_2) = 0u;
	eax = pool_row_2 * 0xA28u + EventData_in_use_VA(EventDatas(1));
	edx = 5u;
	do
	{
		if (MEM32(eax - 0x34u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x34u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x68u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x9Cu) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0xD0u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x104u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x138u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x16Cu) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		if (MEM32(eax + 0x1A0u) != 0u)
			EventDataCounts(pool_row_2) = EventDataCounts(pool_row_2) + 1u;
		eax += 0x208u;
		t1 = edx;
		edx = t1 - 1u;
	} while (t1 != 1u);
}

/* The first free slot of an AI's row of timed events; -1 when its 50 are taken. */
uint32_t SlotPoolRowFindFreeSlot(uint32_t row)
{
	uint32_t ecx = 0, i = 0;

	ecx = row;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x26)
	{
		i = 0xFFFFFFFFu;
		return i;
	}
	i = 0u;
	ecx = ecx * 0x640u + TimedEvent_in_use_VA(TimedEvents_VA);
	do
	{
		if (MEM32(ecx) == 0u)
			return i;
		i++;
		ecx += 0x20u;
	} while ((int32_t)i < 0x32);
	i = 0xFFFFFFFFu;
	return i;
}

/* Not a function: the end of SlotPoolRowFindFreeSlot where no slot is free: it hands back -1. Nothing
   calls it. */
uint32_t SlotPoolRowFindFreeSlotTail(void)
{
	return 0xFFFFFFFFu;
}

/* The first free EventData slot of an AI's row; -1 when its 50 are taken. */
uint32_t EntryPoolRowFindFreeSlot(uint32_t row)
{
	uint32_t ecx = 0, i = 0;

	ecx = row;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x26)
	{
		i = 0xFFFFFFFFu;
		return i;
	}
	i = 0u;
	ecx = ecx * 0xA28u + EventData_in_use_VA(EventDatas_VA);
	do
	{
		if (MEM32(ecx) == 0u)
			return i;
		i++;
		ecx += 0x34u;
	} while ((int32_t)i < 0x32);
	i = 0xFFFFFFFFu;
	return i;
}

/* Takes a free EventData from an AI's row and counts it; 0 when the row is full. */
uint32_t EventDataAlloc(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, pool_row_2 = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
		return 0u;
	edx = EventDataCounts(pool_row_2);
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x32)
	{
		EventDataRowCount(pool_row_2);
		edx = EventDataCounts(pool_row_2);
		if ((int32_t)edx >= 0 && (int32_t)edx < 0x32)
		{
			eax = EntryPoolRowFindFreeSlot(pool_row_2);
			ecx = eax;
			if ((int32_t)ecx >= 0)
			{
				EventDataCounts(pool_row_2) = edx + 1u;
				return EventDatas(pool_row_2 * 0x32u + ecx);
			}
		}
		return 0u;
	}
	eax = EntryPoolRowFindFreeSlot(pool_row_2);
	ecx = eax;
	if ((int32_t)ecx < 0)
		return 0u;
	EventDataCounts(pool_row_2) = edx + 1u;
	return EventDatas(pool_row_2 * 0x32u + ecx);
}

/* Gives a timed event's EventData back to the pool and forgets it. */
void TimedEventFreeData(uint32_t pool_entry)
{
	uint32_t flags = 0, game_object_entry = 0, timer = 0;

	game_object_entry = pool_entry;
	if (game_object_entry != 0u)
	{
		flags = GameObjectEntry_flags(game_object_entry);
		if (flags != 0u)
		{
			timer = GameObjectEntry_timer(game_object_entry);
			if ((int32_t)timer >= 0 && (int32_t)timer < 0x26)
				EventDataCounts(timer) = EventDataCounts(timer) - 1u;
			EventDataClear(flags);
		}
	}
	GameObjectEntry_flags(game_object_entry) = 0u;
}

/* The first event of a row that is due (due_time not after TimedEventsTime) and not delivered yet; 0 for
   none. */
uint32_t TimedEventFindFirstDue(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, pool_row_2 = 0, slot_index = 0, timed_event = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
	{
		timed_event = 0u;
		return timed_event;
	}
	slot_index = TimedEventRowFindFirst(pool_row_2);
	ecx = slot_index;
	if (ecx == 0xFFFFFFFFu)
	{
		timed_event = 0u;
		return timed_event;
	}
	edx = TimedEventsTime;
	do
	{
		if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x32)
			timed_event = 0u;
		else
		{
			TimedEventCurrent(pool_row_2) = ecx;
			timed_event = TimedEvents(pool_row_2 * 0x32u + ecx);
		}
		if (MEM32(timed_event + 0x1Cu) != 0u && MEM32(timed_event + 8u) <= edx && MEM32(timed_event + 0x14u) == 0u)
			return timed_event;
		eax = TimedEventCurrent(pool_row_2) + 1u;
		if ((int32_t)eax >= 0x32)
			break;
		ecx = TimedEvent_in_use_VA(TimedEvents(pool_row_2 * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
				return 0u;
		}
		TimedEventCurrent(pool_row_2) = eax;
		ecx = eax;
	} while (eax != 0xFFFFFFFFu);
	timed_event = 0u;
	return timed_event;
}

/* The next event of a row, after its current one, that is due and not delivered yet; 0 for none. */
uint32_t TimedEventFindNextDue(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, pool_row_2 = 0, slot_index = 0, timed_event = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
	{
		timed_event = 0u;
		return timed_event;
	}
	slot_index = TimedEventRowFindNext(pool_row_2);
	ecx = slot_index;
	if (ecx == 0xFFFFFFFFu)
	{
		timed_event = 0u;
		return timed_event;
	}
	edx = TimedEventsTime;
	do
	{
		if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x32)
			timed_event = 0u;
		else
		{
			TimedEventCurrent(pool_row_2) = ecx;
			timed_event = TimedEvents(pool_row_2 * 0x32u + ecx);
		}
		if (MEM32(timed_event + 0x1Cu) != 0u && MEM32(timed_event + 8u) <= edx && MEM32(timed_event + 0x14u) == 0u)
			return timed_event;
		eax = TimedEventCurrent(pool_row_2) + 1u;
		if ((int32_t)eax >= 0x32)
			break;
		ecx = TimedEvent_in_use_VA(TimedEvents(pool_row_2 * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
				return 0u;
		}
		TimedEventCurrent(pool_row_2) = eax;
		ecx = eax;
	} while (eax != 0xFFFFFFFFu);
	timed_event = 0u;
	return timed_event;
}

/* Drops every queued event, of every AI, by marking all slots free. */
uint32_t TimedEventsDeactivateAll(uint32_t edi)
{
	uint32_t ecx = 0, timed_event_in_use_ptr = 0;
	uint32_t t1 = 0;

	timed_event_in_use_ptr = TimedEvent_in_use_VA(TimedEvents_VA);
	do
	{
		ecx = 0x32u;
		do
		{
			MEM32(timed_event_in_use_ptr) = 0u;
			timed_event_in_use_ptr += 0x20u;
			t1 = ecx;
			ecx = t1 - 1u;
		} while (t1 != 1u);
	} while ((int32_t)timed_event_in_use_ptr < 0x1E57A4);
	return edi;
}

typedef volatile struct
{
	uint32_t row;
	uint32_t at_4;
	uint32_t object_handle;    /* the handle of an Entity */
	uint32_t due_time;
	uint32_t at_10;
	uint32_t data;
	uint32_t delivered;
	uint32_t ai_number;
	uint32_t in_use;
} TimedEventAdd_Locals;

/* Queues a copy of a TimedEvent in the first free slot of an AI's row; 0 when the row is out of range or
   full. */
uint32_t TimedEventAdd(uint32_t row, uint32_t sender, uint32_t object_handle, uint32_t due_time, uint32_t arg4, uint32_t data, uint32_t delivered, uint32_t ai_number, uint32_t in_use)
{
	TimedEventAdd_Locals *local = NULL;
	uint32_t eax = 0, edx = 0, esi = 0, frame = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (TimedEventAdd_Locals *)XBOX_PTR(frame);
	local->row = row;
	local->at_4 = sender;
	local->object_handle = object_handle;
	local->due_time = due_time;
	local->at_10 = arg4;
	local->data = data;
	local->delivered = delivered;
	local->ai_number = ai_number;
	local->in_use = in_use;
	esi = local->row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	edx = TimedEventCounts(esi);
	if ((int32_t)edx >= 0 && (int32_t)edx < 0x32)
	{
		eax = SlotPoolRowFindFreeSlot(esi);
		if ((int32_t)eax >= 0)
		{
			TimedEventCounts(esi) = edx + 1u;
			esi = (esi * 0x32u + eax) << 5;
			TimedEventCopy(esi + TimedEvents_VA, frame + 4u);
			MEM32(esi + TimedEvent_in_use_VA(TimedEvents_VA)) = 1u;
		}
		g_esp = g_esp + 0x24u;
		return 1u;
	}
	TimedEventRowCount(esi);
	if (TimedEventCounts(esi) < 0)
		TimedEventCounts(esi) = 0u;
	edx = TimedEventCounts(esi);
	if ((int32_t)edx >= 0x32)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	eax = SlotPoolRowFindFreeSlot(esi);
	if ((int32_t)eax >= 0)
	{
		TimedEventCounts(esi) = edx + 1u;
		esi = (esi * 0x32u + eax) << 5;
		TimedEventCopy(esi + TimedEvents_VA, frame + 4u);
		MEM32(esi + TimedEvent_in_use_VA(TimedEvents_VA)) = 1u;
	}
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Takes the event in a row's slot out of the queue and frees its EventData. */
uint32_t TimedEventRemove(uint32_t row, uint32_t slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, row_2 = 0, slot_2 = 0, timed_event = 0, timed_event_current_entry = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		slot_2 = slot;
		if ((int32_t)slot_2 >= 0 && (int32_t)slot_2 < 0x32)
		{
			timed_event_current_entry = row_2 * 4u + TimedEventCurrent_VA;
			MEM32(timed_event_current_entry) = slot_2;
			timed_event = TimedEvents(row_2 * 0x32u + slot_2);
			if (timed_event == 0u)
				return 0u;
			TimedEventFreeData(timed_event);
			TimedEventCounts(row_2) = TimedEventCounts(row_2) - 1u;
			overflow = 0u;
			eax = MEM32(timed_event_current_entry) - 1u;
			negative = eax >> 31;
			MEM32(timed_event + 0x10u) = 0u;
			MEM32(timed_event + 0x1Cu) = 0u;
			MEM32(timed_event_current_entry) = eax & ((negative ^ overflow) - 1u);
			return 1u;
		}
	}
	return 0u;
}

/* Queues a copy of a timed event record as not yet delivered: clears its +0x14 and hands it to
   TimedEventAdd for the row in its +0x18. */
uint32_t TimedEventAddUndelivered(uint32_t esi, uint32_t edi, uint32_t arg0)
{
	uint32_t eax = 0, edi_2 = 0, queued = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = arg0;
	eax = MEM32(g_esp + 4u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax == 0u)
	{
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 8u;
		return eax;
	}
	MEM32(eax + 0x14u) = 0u;
	g_esp = g_esp - 0x20u;
	edi_2 = g_esp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(eax + 0x18u);
	x86_rep_movs32(edi_2, eax, 8u);
	queued = TimedEventAdd(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u), MEM32(g_esp + 0x1Cu), MEM32(g_esp + 0x20u));
	g_esp = g_esp + 0x24u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	return queued;
}

/* Hands a timed event to the AI of its target (EntityAI.on_event, AIOnEvent), then removes it from the
   queue unless it was never in it. */
uint32_t TimedEventDeliver(uint32_t event, uint32_t object_handle, uint32_t slot)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, on_event = 0, row = 0, timed_event = 0;
	uint32_t slot_3 = 0, event_2 = 0;

	event_2 = event;
	slot_3 = slot;
	eax = GameObjectLastHandle;
	entity_handle = object_handle;
	if (entity_handle != eax)
	{
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		timed_event = event_2;
		if (timed_event == 0u)
			return eax;
		row = TimedEvent_row(timed_event);
		TimedEvent_delivered(timed_event)++;
		eax = EntityGetAI(entity);
		if (eax != 0u)
		{
			on_event = EntityAI_on_event(eax);
			if (on_event != 0u)
				eax = x86_icall(on_event, 0x0001D235u, 0x0001D237u, 3, eax, entity, timed_event);
		}
		if ((int32_t)row >= 0)
			eax = TimedEventRemove(row, slot_3);
	}
	return eax;
}

/* Takes the frame's time for the queue (TimedEventsTime = vcGameTime), by which events fall due, and
   counts the frame. */
uint32_t TimedEventsSetTime(void)
{
	uint32_t timed_events_time = 0;

	timed_events_time = vcGameTime;
	TimedEventsTime = timed_events_time;
	TimedEventsTicks = TimedEventsTicks + 1u;
	return timed_events_time;
}

/* Delivers (TimedEventDeliver) the events of one AI's row that are due and addressed to the object
   given. */
uint32_t TimedEventsDeliverDueTo(uint32_t eax, uint32_t object_handle, uint32_t row)
{
	uint32_t entity_handle = 0, i = 0, row_2 = 0;
	uint32_t object_handle_2 = 0;

	object_handle_2 = object_handle;
	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		i = TimedEventCounts(row_2);
		eax = TimedEventFindFirstDue(row_2);
		if (eax == 0u)
			return eax;
		entity_handle = object_handle_2;
		do
		{
			if ((int32_t)i <= 0)
				break;
			if (TimedEvent_target(eax) == entity_handle)
				eax = TimedEventDeliver(eax, entity_handle, TimedEventCurrent(row_2));
			i--;
			if ((int32_t)i <= 0)
				break;
			eax = TimedEventFindNextDue(row_2);
		} while (eax != 0u);
	}
	return eax;
}

/* Drops all the events queued in one AI's row. */
void TimedEventRowClear(uint32_t row)
{
	uint32_t i = 0, row_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 < 0 || (int32_t)row_2 >= 0x26)
		return;
	i = 0u;
	do
	{
		TimedEventRemove(row_2, i);
		i++;
	} while ((int32_t)i < 0x32);
}

/* Drops the event in the current slot of a row. */
void TimedEventRemoveCurrent(uint32_t row)
{
	uint32_t eax = 0, row_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		eax = TimedEventCurrent(row_2);
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x32)
		{
			TimedEventRemove(row_2, eax);
			return;
		}
	}
}

/* Drops from a row the events not yet delivered that have the target, category and EventData kind given. */
uint32_t TimedEventRemoveMatching(uint32_t eax, uint32_t object_handle, uint32_t row, uint32_t arg2, uint32_t kind)
{
	uint32_t ebx = 0, entity_handle = 0, kind_2 = 0, row_2 = 0;
	uint32_t t1 = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		t1 = row_2 * 0x640u + TimedEvents_VA;
		eax = t1;
		TimedEventCurrent(row_2) = 0u;
		if (t1 == 0u)
			return eax;
		ebx = arg2;
		entity_handle = object_handle;
		kind_2 = kind;
		do
		{
			if (MEM32(eax + 0x1Cu) != 0u && MEM32(eax + 0xCu) == ebx && MEM32(eax + 4u) == entity_handle && MEM32(eax + 0x14u) == 0u && MEM32(MEM32(eax + 0x10u)) == kind_2)
				TimedEventRemoveCurrent(row_2);
			eax = TimedEventCurrent(row_2) + 1u;
			if ((int32_t)eax < 0 || (int32_t)eax >= 0x32)
				break;
			eax = TimedEventRowGetSlot(row_2, eax);
		} while (eax != 0u);
	}
	return eax;
}

/* Delivers an event at once, without waiting for its time or queueing it, and frees its EventData. */
uint32_t TimedEventDeliverNow(uint32_t event)
{
	uint32_t data = 0, row = 0, target = 0, timed_event = 0;

	timed_event = event;
	if (timed_event == 0u)
		return 0u;
	row = TimedEvent_row(timed_event);
	target = TimedEvent_target(timed_event);
	TimedEvent_delivered(timed_event) = 0u;
	TimedEvent_row(timed_event) = -1;
	TimedEventDeliver(timed_event, target, 0u);
	data = TimedEvent_data(timed_event);
	TimedEvent_row(timed_event) = row;
	if (data == 0u)
	{
		TimedEvent_data(timed_event) = 0u;
		return 1u;
	}
	if ((int32_t)row >= 0 && (int32_t)row < 0x26)
		EventDataCounts(row) = EventDataCounts(row) - 1u;
	EventDataClear(data);
	TimedEvent_data(timed_event) = 0u;
	return 1u;
}

/* Puts an object's entry at the head of its type's free list, off the ring of the objects alive. */
void GameObjectEntryFree(uint32_t eax)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	edi = eax;
	ecx = MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)edi >> 11) & 0x7Fu) * 4u + 0x10u);
	ebp = MEM32(ecx + 0x24u);
	esi = edi & 0x7FFu;
	ebx = MEM32(ecx) + 0x1Cu;
	eax_2 = esi * ebx;
	edx = (int16_t)MEM16(eax_2 + ebp + 0x14u);
	eax_2 += ebp;
	if (edx != esi)
	{
		MEM16((int16_t)MEM16(eax_2 + 0x16u) * ebx + ebp + 0x14u) = MEM16(eax_2 + 0x14u);
		MEM16(edx * ebx + ebp + 0x16u) = MEM16(eax_2 + 0x16u);
		if ((uint32_t)(int16_t)MEM16(ecx + 0x32u) == esi)
			MEM16(ecx + 0x32u) = MEM16(eax_2 + 0x14u);
	}
	else
		MEM16(ecx + 0x32u) = 0xFFFFu;
	MEM16(eax_2 + 0x14u) = MEM16(ecx + 0x30u);
	MEM16(eax_2 + 0x16u) = 0xFFFFu;
	MEM16(ecx + 0x30u) = edi & 0x7FFu;
	MEM32(eax_2 + 8u) = 0u;
	MEM32(ecx + 0x34u) = MEM32(ecx + 0x34u) - 1u;
}

/* Registers a family of object types under its number (GameObjectFamilies) and empties each of its
   types' pools. */
void GameObjectRegisterFamily(uint32_t family, uint32_t definition, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, edi = 0, esi = 0, family_2 = 0;

	eax = definition;
	family_2 = family;
	esi = 0u;
	GameObjectFamilies(family_2) = eax;
	if (eax == 0u)
	{
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	eax = 0x10u;
	edi = 0xFFFFFFFFu;
	do
	{
		edx = MEM32(eax + GameObjectFamilies(family_2));
		if (edx != esi)
		{
			MEM32(edx + 0x24u) = esi;
			MEM32(MEM32(eax + GameObjectFamilies(family_2)) + 0x28u) = esi;
			MEM32(MEM32(eax + GameObjectFamilies(family_2)) + 0x2Cu) = esi;
			MEM16(MEM32(eax + GameObjectFamilies(family_2)) + 0x30u) = edi;
			MEM16(MEM32(eax + GameObjectFamilies(family_2)) + 0x32u) = edi;
			MEM32(MEM32(eax + GameObjectFamilies(family_2)) + 0x38u) = 1u;
			edx = MEM32(eax + GameObjectFamilies(family_2));
			MEM32(edx + 0x40u) = edi;
		}
		eax += 4u;
	} while ((int32_t)eax < 0x20C);
	*p_eax = eax;
	*p_edx = edx;
}

/* The object a handle names while it lives (its entry holds the same handle); 0 if none. Keeps the pair
   in GameObjectLastHandle and GameObjectLastObject, which many callers look at before calling it. */
void GameObjectFromHandle(uint32_t handle, uint32_t *p_object, uint32_t *p_looked_up_handle, uint32_t *p_edx)
{
	uint32_t eax = 0, handle_2 = 0;
	uint32_t t1 = 0;

	handle_2 = handle;
	if (handle_2 != 0u && (handle_2 & 0x7F800000u) != 0u)
	{
		*p_edx = MEM32(GameObjectFamilies(((int32_t)handle_2 >> 18) & 0x1Fu) + (((int32_t)handle_2 >> 11) & 0x7Fu) * 4u + 0x10u);
		t1 = (MEM32(*p_edx) + 0x1Cu) * (handle_2 & 0x7FFu) + MEM32(*p_edx + 0x24u);
		eax = t1;
		if (t1 != 0u && MEM32(eax) == handle_2)
		{
			eax += 0x1Cu;
			GameObjectLastHandle = handle_2;
			GameObjectLastObject = eax;
			*p_object = eax;
			*p_looked_up_handle = handle_2;
			return;
		}
	}
	eax = 0u;
	*p_object = eax;
	*p_looked_up_handle = handle_2;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t handle;
	uint32_t handle_2;
	uint32_t at_C;
	uint16_t at_10;
} GameObjectChangeState_Locals;

/* While an object has a change of state pending: tells its state it is left (0xFFFC), moves it to the
   next one with its timer off, and tells that one it is entered (0xFFFD). */
void GameObjectChangeState(uint32_t entry, uint32_t edi, uint32_t *p_ecx, uint32_t *p_edx)
{
	GameObjectChangeState_Locals *local = NULL;
	uint16_t next_state = 0;
	uint32_t arg5 = 0, ebp = 0, frame = 0, handle = 0, state = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (GameObjectChangeState_Locals *)XBOX_PTR(frame);
	if ((MEM8(GameObjectEntry_flags_VA(entry)) & 1u) == 0u)
	{
		g_esp = g_esp + 0x14u;
		return;
	}
	ebp = 0xFFFFFFFFu;
	do
	{
		local->at_C = GameObjectTime;
		handle = GameObjectEntry_handle(entry);
		local->handle_2 = handle;
		local->handle = handle;
		GameObjectEntry_flags(entry) &= ~1u;
		arg5 = GameObjectTime;
		state = GameObjectEntry_state(entry);
		local->at_10 = 0u;
		local->at_0 = 0xFFFCu;
		x86_icall(GameObjectEntry_state_machine(entry), 0x0001D62Bu, 0x0001D62Eu, 6, entry, edi, state, frame, 0u, arg5);
		next_state = (uint16_t)GameObjectEntry_next_state(entry);
		GameObjectEntry_state(entry) = next_state;
		GameObjectEntry_next_state(entry) = ebp;
		GameObjectEntry_timer(entry) = ebp;
		arg5 = GameObjectTime;
		local->at_0 = 0xFFFDu;
		x86_icall(GameObjectEntry_state_machine(entry), 0x0001D659u, 0x0001D65Cu, 6, entry, edi, (int16_t)next_state, frame, 0u, arg5);
		*p_ecx = g_ecx;
		*p_edx = g_edx;
	} while ((MEM8(GameObjectEntry_flags_VA(entry)) & 1u) != 0u);
	g_esp = g_esp + 0x14u;
}

/* Copies a message and its data to the end of the current queue, which grows by 1 KB when full. Only
   GameObjectDeliverQueued calls it, for a message not due yet: nothing in the game queues one, so the
   queues stay empty. */
uint32_t GameObjectQueueMessage(uint32_t message, uint32_t data)
{
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, game_object_message = 0, game_object_queued_count = 0;
	uint32_t saved_eax = 0, data_2 = 0, message_2 = 0;

	message_2 = message;
	data_2 = data;
	game_object_message = message;
	eax = GameObjectQueueCurrent << 2;
	ebp = MEM32(eax + GameObjectQueueCapacity_VA);
	ebx = (GameObjectMessage_data_size(game_object_message) + 0x17u) & ~3u;
	if (ebp < MEM32(eax + GameObjectQueueUsed_VA) + ebx)
	{
		ebp += 0x400u;
		edx = ebp >> 2;
		g_edx = edx;
		x86_call(crt_calloc, 0x0001D6B0u, 2, edx, 4u);
		eax = g_eax;
		ecx = GameObjectQueueCurrent;
		esi = GameObjectQueues(ecx);
		edx = ecx * 4u + GameObjectQueues_VA;
		ecx = GameObjectQueueUsed(ecx);
		edi = eax;
		saved_eax = eax;
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		x86_rep_movs32(edi, esi, ecx);
		x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, eax_2 & 3u);
		g_edx = edx;
		x86_call(crt_free, 0x0001D6E7u, 1, MEM32(edx));
		eax = GameObjectQueueCurrent << 2;
		MEM32(eax + GameObjectQueues_VA) = saved_eax;
		game_object_message = message_2;
		MEM32(eax + GameObjectQueueCapacity_VA) = ebp;
	}
	ebp = MEM32(eax + GameObjectQueues_VA) + (MEM32(eax + GameObjectQueueUsed_VA) >> 2) * 4u;
	x86_rep_movs32(ebp, game_object_message, 5u);
	ecx = GameObjectMessage_data_size(game_object_message);
	esi = data_2;
	edx_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	edi = ebp + 0x14u;
	x86_rep_movs32(edi, esi, ecx);
	x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, edx_2 & 3u);
	MEM32(eax + GameObjectQueueUsed_VA) = MEM32(eax + GameObjectQueueUsed_VA) + ebx;
	game_object_queued_count = GameObjectQueuedCount + 1u;
	GameObjectQueuedCount = game_object_queued_count;
	return game_object_queued_count;
}

/* Hands a message to an object's state machine in its state and, if that does not answer it, in none
   (0x7FFF); then does the change of state it asked for, if any. Hands back whether it was answered. */
void GameObjectDeliver(uint32_t type_record, uint32_t entry_pointer, uint32_t message, uint32_t data, uint32_t *p_answered, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t ebx = 0;
	uint32_t data_2 = 0, eax = 0, ebp = 0, edi = 0, game_object_type = 0, handle = 0, message_2 = 0;
	uint32_t data_3 = 0, message_3 = 0, entry_pointer_2 = 0, type_record_2 = 0;

	type_record_2 = type_record;
	entry_pointer_2 = entry_pointer;
	message_3 = message;
	data_3 = data;
	handle = GameObjectEntry_handle(entry_pointer);
	ebx = (uint16_t)MEM32(handle);
	data_2 = data;
	message_2 = message;
	edi = handle + 0x1Cu;
	ebp = 0u;
	eax = x86_icall(MEM32(handle + 4u), 0x0001D789u, 0x0001D78Cu, 6, handle, edi, (int16_t)MEM16(handle + 0xCu), message_2, data_2, GameObjectTime);
	if (eax != 0u)
	{
		ebp = 1u;
		game_object_type = type_record_2;
		*p_ecx = entry_pointer_2;
		*p_edx = (GameObjectType_size(game_object_type) + 0x1Cu) * (ebx & 0x7FFu);
		handle = *p_edx + GameObjectType_entries(game_object_type);
		GameObjectEntry_handle(*p_ecx) = handle;
		if ((MEM8(handle + 0x10u) & 1u) != 0u)
			GameObjectChangeState(handle, handle + 0x1Cu, p_ecx, p_edx);
		eax = ebp;
		*p_answered = eax;
		return;
	}
	if (MEM16(handle + 0xCu) == 0x7FFFu)
	{
		game_object_type = type_record_2;
		*p_ecx = entry_pointer_2;
		*p_edx = (GameObjectType_size(game_object_type) + 0x1Cu) * (ebx & 0x7FFu);
		handle = *p_edx + GameObjectType_entries(game_object_type);
		GameObjectEntry_handle(*p_ecx) = handle;
		if ((MEM8(handle + 0x10u) & 1u) != 0u)
			GameObjectChangeState(handle, handle + 0x1Cu, p_ecx, p_edx);
		eax = ebp;
		*p_answered = eax;
		return;
	}
	eax = x86_icall(MEM32(handle + 4u), 0x0001D7B3u, 0x0001D7B6u, 6, handle, edi, 0x7FFFu, message_3, data_3, GameObjectTime);
	ebp = eax;
	game_object_type = type_record_2;
	*p_ecx = entry_pointer_2;
	*p_edx = (GameObjectType_size(game_object_type) + 0x1Cu) * (ebx & 0x7FFu);
	handle = *p_edx + GameObjectType_entries(game_object_type);
	GameObjectEntry_handle(*p_ecx) = handle;
	if ((MEM8(handle + 0x10u) & 1u) != 0u)
		GameObjectChangeState(handle, handle + 0x1Cu, p_ecx, p_edx);
	eax = ebp;
	*p_answered = eax;
}

/* Sends a message to an object now, in any state, with GameObjectTime for its time. Hands back whether
   it was answered; 0 with no object. */
void GameObjectSendMessage(uint32_t message_id, uint32_t sender, uint32_t receiver, uint32_t data, uint32_t data_size, uint32_t arg5, uint32_t *p_answered, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t eax_2 = 0;
	uint32_t answered = 0, eax = 0, frame = 0, sender_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	MEM32(frame + 0x18u) = message_id;
	MEM32(frame + 0x1Cu) = sender;
	MEM32(frame + 0x20u) = receiver;
	MEM32(frame + 0x24u) = data;
	MEM32(frame + 0x28u) = data_size;
	MEM32(frame + 0x2Cu) = arg5;
	eax = MEM32(frame + 0x20u);
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x30u;
		*p_answered = eax;
		return;
	}
	*p_ecx = MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u);
	t1 = (MEM32(*p_ecx) + 0x1Cu) * (eax & 0x7FFu) + MEM32(*p_ecx + 0x24u);
	*p_edx = t1;
	MEM32(frame + 0x20u) = *p_edx;
	if (t1 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x30u;
		*p_answered = eax;
		return;
	}
	MEM32(frame) = MEM32(frame + 0x18u);
	sender_2 = MEM32(frame + 0x1Cu);
	MEM32(frame + 8u) = eax;
	eax_2 = MEM16(frame + 0x28u);
	MEM32(frame + 4u) = sender_2;
	*p_edx = GameObjectTime;
	MEM16(frame + 0x10u) = eax_2;
	data = MEM32(frame + 0x24u);
	MEM32(frame + 0xCu) = *p_edx;
	MEM16(frame + 0x12u) = 0xFFFFu;
	GameObjectDeliver(*p_ecx, frame + 0x20u, frame, data, &answered, p_ecx, p_edx);
	g_esp = g_esp + 0x30u;
	*p_answered = answered;
}

typedef volatile struct
{
	uint32_t at_0;
} GameObjectDeliverQueued_Locals;

/* Swaps the queues and goes through the one filled: delivers each message that is due to its receiver,
   if it lives and is in the state the message asks for, and queues again the ones not due. */
void GameObjectDeliverQueued(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	GameObjectDeliverQueued_Locals *local = NULL;
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, esi = 0, frame = 0, game_object_queue_index = 0, game_object_queue_used_index = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (GameObjectDeliverQueued_Locals *)XBOX_PTR(frame);
	local->at_0 = ecx;
	ecx_2 = GameObjectQueuedCount;
	game_object_queue_index = GameObjectQueueCurrent;
	game_object_queue_used_index = GameObjectQueueOther;
	esi = GameObjectQueues(game_object_queue_index);
	GameObjectQueueCurrent = game_object_queue_used_index;
	GameObjectQueueOther = game_object_queue_index;
	GameObjectQueueUsed(game_object_queue_used_index) = 0u;
	GameObjectQueuedCount = 0u;
	if ((int32_t)ecx_2 <= 0)
	{
		ecx_2 = local->at_0;
		g_esp = g_esp + 4u;
		*p_eax = game_object_queue_index;
		*p_ecx = ecx_2;
		*p_edx = game_object_queue_used_index;
		return;
	}
	ebx = ecx_2;
	do
	{
		if (GameObjectTime < MEM32(esi + 0xCu))
			game_object_queue_index = GameObjectQueueMessage(esi, esi + 0x14u);
		else
		{
			eax = MEM32(esi + 8u);
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &game_object_queue_index, &ignored, &ignored_2);
			else
				game_object_queue_index = GameObjectLastObject;
			if (game_object_queue_index != 0u)
			{
				ecx_2 = game_object_queue_index - 0x1Cu;
				game_object_queue_index = (game_object_queue_index & ~0xFFFFu) | MEM16(esi + 0x12u);
				local->at_0 = ecx_2;
				if ((int16_t)game_object_queue_index < 0 || MEM16(ecx_2 + 0xCu) == (uint16_t)game_object_queue_index)
				{
					eax = MEM32(esi + 8u);
					GameObjectDeliver(MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u), frame, esi, esi + 0x14u, &game_object_queue_index, &ignored, &ignored_2);
				}
			}
		}
		t1 = ebx;
		ebx = t1 - 1u;
		game_object_queue_used_index = MEM16(esi + 0x10u);
		esi = esi + game_object_queue_used_index + 0x14u;
	} while (t1 != 1u);
	ecx_2 = local->at_0;
	g_esp = g_esp + 4u;
	*p_eax = game_object_queue_index;
	*p_ecx = ecx_2;
	*p_edx = game_object_queue_used_index;
}

/* Empties the current queue. */
uint32_t GameObjectClearQueue(void)
{
	GameObjectQueuedCount = 0u;
	GameObjectQueueUsed(0) = 0u;
	GameObjectQueueUsed(1) = 0u;
	return 0u;
}

/* Takes a use of a type of a family: the family's startup at its first use, the type's at its own. */
uint32_t GameObjectTypeUse(uint32_t family, uint32_t type)
{
	uint32_t eax = 0, esi = 0, game_object_family = 0, startup = 0;

	game_object_family = GameObjectFamilies(family);
	if ((uint32_t)GameObjectFamily_users(game_object_family) == 0u)
	{
		startup = GameObjectFamily_startup(game_object_family);
		if (startup != 0u)
			x86_icall(startup, 0x0001DB7Du, 0x0001DB7Fu, 0);
	}
	GameObjectFamily_users(game_object_family)++;
	esi = GameObjectFamily_types(game_object_family)[(int32_t)type];
	eax = MEM32(esi + 0x3Cu);
	if (eax == 0u)
	{
		eax = MEM32(esi + 4u);
		if (eax != 0u)
			eax = x86_icall(eax, 0x0001DB9Bu, 0x0001DB9Du, 0);
	}
	MEM32(esi + 0x3Cu) = MEM32(esi + 0x3Cu) + 1u;
	return eax;
}

/* Lets go of a use of a type of a family: the family's shutdown at its last, the type's at its own. */
void GameObjectTypeRelease(uint32_t family, uint32_t type, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, esi = 0, game_object_family = 0, shutdown = 0;

	game_object_family = GameObjectFamilies(family);
	eax = GameObjectFamily_users(game_object_family);
	if ((int32_t)eax > 0)
	{
		eax--;
		GameObjectFamily_users(game_object_family) = eax;
		if (eax == 0u)
		{
			shutdown = GameObjectFamily_shutdown(game_object_family);
			if (shutdown != 0u)
			{
				x86_icall(shutdown, 0x0001DBD8u, 0x0001DBDAu, 0);
				*p_edx = g_edx;
			}
		}
	}
	esi = GameObjectFamily_types(game_object_family)[(int32_t)type];
	eax = MEM32(esi + 0x3Cu);
	if (eax != 0u)
	{
		eax--;
		MEM32(esi + 0x3Cu) = eax;
		if (eax == 0u)
		{
			esi = MEM32(esi + 8u);
			if (esi != 0u)
			{
				x86_icall(esi, 0x0001DBF8u, 0x0001DBFAu, 0);
				eax = g_eax;
				*p_edx = g_edx;
			}
		}
	}
	*p_eax = eax;
}

/* Sets flags of an object's entry. */
void GameObjectSetFlags(uint32_t handle, uint32_t flags)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0;

	handle_2 = handle;
	edx = MEM32(GameObjectFamilies(((int32_t)handle_2 >> 18) & 0x1Fu) + (((int32_t)handle_2 >> 11) & 0x7Fu) * 4u + 0x10u);
	eax = (MEM32(edx) + 0x1Cu) * (handle_2 & 0x7FFu);
	ecx = MEM32(edx + 0x24u);
	MEM32(eax + ecx + 0x10u) = MEM32(eax + ecx + 0x10u) | flags;
}

/* Clears flags of an object's entry. */
void GameObjectClearFlags(uint32_t handle, uint32_t flags)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle_2 = 0;

	handle_2 = handle;
	edx = MEM32(GameObjectFamilies(((int32_t)handle_2 >> 18) & 0x1Fu) + (((int32_t)handle_2 >> 11) & 0x7Fu) * 4u + 0x10u);
	eax = (MEM32(edx) + 0x1Cu) * (handle_2 & 0x7FFu);
	ecx = MEM32(edx + 0x24u);
	MEM32(eax + ecx + 0x10u) = MEM32(eax + ecx + 0x10u) & ~flags;
}

/* Pauses every type of a family, or lets them go on (their flag 2): GameObjectsUpdate leaves their
   objects as they are. */
void GameObjectPauseFamily(uint32_t family, uint32_t paused, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, paused_2 = 0;

	*p_edx = family;
	paused_2 = paused;
	ecx = 0x10u;
	do
	{
		eax = MEM32(ecx + GameObjectFamilies(*p_edx));
		if (eax != 0u)
		{
			ebp = MEM32(eax + 0x20u);
			if (paused_2 == 0u)
				ebp &= ~2u;
			else
				ebp |= 2u;
			MEM32(eax + 0x20u) = ebp;
		}
		ecx += 4u;
	} while ((int32_t)ecx < 0x20C);
	*p_eax = eax;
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
} GameObjectLoad_Locals;

/* Reads an object from a file: none (0); one read before from it, by its index; or a new one read by its
   type's load, if the file's versions of its family and type are no newer than theirs, the file then
   moved on to the object's end. Hands back its handle, 0 for none. */
void GameObjectLoad(uint32_t file, uint32_t *p_object_handle, uint32_t *p_edx)
{
	GameObjectLoad_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edi = 0, file_2 = 0, frame = 0, game_object_family = 0, type_index = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (GameObjectLoad_Locals *)XBOX_PTR(frame);
	file_2 = file;
	edi = 0u;
	vcFileReadU32(file_2, frame);
	*p_edx = g_edx;
	if (local->at_0 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x20u;
		*p_object_handle = eax;
		return;
	}
	vcFileReadU32(file_2, frame + 4u);
	eax = local->at_4;
	if ((int32_t)eax >= 0)
	{
		*p_edx = MEM32(file_2 + 0x20u);
		eax = MEM32(*p_edx + eax * 4u);
		g_esp = g_esp + 0x20u;
		*p_object_handle = eax;
		return;
	}
	vcFileReadU32(file_2, frame + 8u);
	vcFileReadU32(file_2, frame + 0xCu);
	vcFileReadU32(file_2, frame + 0x1Cu);
	eax = vcFileTell(file_2);
	vcFileSeek(file_2, (eax + 3u) & ~3u);
	vcFileReadU32(file_2, frame + 0x10u);
	vcFileReadU32(file_2, frame + 0x14u);
	vcFileReadU32(file_2, frame + 0x18u);
	game_object_family = GameObjectFamilies(local->at_8);
	type_index = local->at_C;
	*p_edx = GameObjectFamily_types(game_object_family)[(int32_t)type_index];
	eax = MEM32(*p_edx + 0x10u);
	if (eax == 0u)
	{
		eax = edi;
		g_esp = g_esp + 0x20u;
		*p_object_handle = eax;
		return;
	}
	edi = local->at_10;
	if ((int32_t)edi <= GameObjectFamily_version(game_object_family))
	{
		ecx = local->at_14;
		if ((int32_t)ecx <= (int32_t)MEM32(*p_edx + 0x1Cu))
		{
			eax = x86_icall(eax, 0x0001DDA7u, 0x0001DDA9u, 4, file_2, type_index, edi, ecx);
			edi = eax;
			if (edi == 0u)
				edi = 0u;
			vcFileSeek(file_2, local->at_18);
			*p_edx = g_edx;
			eax = edi;
			g_esp = g_esp + 0x20u;
			*p_object_handle = eax;
			return;
		}
	}
	edi = 0u;
	vcFileSeek(file_2, local->at_18);
	*p_edx = g_edx;
	eax = edi;
	g_esp = g_esp + 0x20u;
	*p_object_handle = eax;
}

/* Has an object's type collect what it refers to that has to be saved, unless it is being collected
   already (its flag 4 meanwhile). Hands back what that hands back; 0 with no object. */
uint32_t GameObjectCollect(uint32_t object_handle, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	ebx = 0u;
	if (object_handle_2 == 0u)
		return object_handle_2;
	edi = MEM32(GameObjectFamilies(((int32_t)object_handle_2 >> 18) & 0x1Fu) + (((int32_t)object_handle_2 >> 11) & 0x7Fu) * 4u + 0x10u);
	esi = (MEM32(edi) + 0x1Cu) * (object_handle_2 & 0x7FFu) + MEM32(edi + 0x24u);
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = MEM32(esi + 0x10u);
		if ((eax & 4u) != 0u)
			return 0u;
		MEM32(esi + 0x10u) = eax | 4u;
		eax = MEM32(edi + 0x18u);
		if (eax != 0u)
		{
			eax = x86_icall(eax, 0x0001DE4Du, 0x0001DE4Fu, 2, MEM32(esi), list);
			ebx = eax;
		}
		MEM32(esi + 0x10u) = MEM32(esi + 0x10u) & ~4u;
		return ebx;
	}
	return 0u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4[4];
	uint16_t at_14;
	uint8_t gap_16[6];
	uint32_t type_record;
	uint32_t at_20;
} GameObjectEntryDestroy_Locals;

/* Sends an object the destroyed message (0xFFFA) with a flag its state machine may clear to stay alive;
   unless it does, or when forced (then in no state first), its handle's serial is cleared and
   GameObjectsUpdate frees its entry. */
void GameObjectEntryDestroy(uint32_t forced, uint32_t type_record, uint32_t entry, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	GameObjectEntryDestroy_Locals *local = NULL;
	uint32_t ecx = 0, esi = 0, frame = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (GameObjectEntryDestroy_Locals *)XBOX_PTR(frame);
	local->type_record = type_record;
	local->at_20 = entry;
	game_object_entry = local->at_20;
	local->at_0 = 1u;
	if ((GameObjectEntry_handle(game_object_entry) & 0x7F800000u) == 0u)
	{
		g_esp = g_esp + 0x24u;
		*p_eax = game_object_entry;
		return;
	}
	esi = 0u;
	if (GameObjectEntry_state_machine(game_object_entry) != 0u)
	{
		ecx = GameObjectTime;
		local->at_14 = esi;
		local->at_4[3] = ecx;
		local->at_4[0] = 0xFFFAu;
		local->at_4[1] = esi;
		local->at_4[2] = *p_edx;
		if (forced != esi)
			GameObjectEntry_state(game_object_entry) = 0x7FFF;
		GameObjectDeliver(local->type_record, frame + 0x20u, frame + 4u, frame, &ignored, &ignored_2, p_edx);
		game_object_entry = local->at_20;
	}
	*p_ecx = MEM32(game_object_entry);
	if (*p_ecx == GameObjectLastHandle)
	{
		GameObjectLastHandle = esi;
		GameObjectLastObject = esi;
	}
	if (local->at_0 != esi || forced != esi)
		MEM32(game_object_entry) = MEM32(game_object_entry) & 0x807FFFFFu;
	g_esp = g_esp + 0x24u;
	*p_eax = game_object_entry;
}

/* Creates an object of a type of a family: an entry from the type's free list, or a new one (a use of
   the type taken, the pool doubled when full); a handle with the type's next serial; the type's state
   machine, no state, no update, no timer. Given data, sends it the entry made message (0xFFFF) for a new
   entry and the started one (0xFFF9) with the data. Hands back its handle, 0 if the pool is full and may
   not grow. */
void GameObjectCreate(uint32_t family, uint32_t type, uint32_t start_data, uint32_t start_data_size, uint32_t *p_object_handle, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t edi = 0, edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, game_object_family_index = 0, ignored = 0, start_data_2 = 0, start_data_size_2 = 0;
	uint32_t saved_eax = 0, stack = 0, type_2 = 0, stack_200000 = 0;

	stack_200000 = family;
	type_2 = type;
	game_object_family_index = family;
	ecx = type;
	ebp = MEM32(GameObjectFamilies(game_object_family_index) + ecx * 4u + 0x10u);
	ebx = MEM32(ebp + 0x38u);
	edx = ebx + 1u;
	MEM32(ebp + 0x38u) = edx;
	if ((uint8_t)edx == 0u)
		MEM32(ebp + 0x38u) = 1u;
	edi = MEM16(ebp + 0x30u);
	if ((int16_t)edi < 0)
	{
		edx = MEM32(ebp + 0x2Cu);
		if (MEM32(ebp + 0x28u) == edx)
		{
			if (MEM32(ebp + 0x40u) != 0xFFFFFFFFu)
			{
				eax = 0u;
				*p_object_handle = eax;
				*p_ecx = ecx;
				*p_edx = edx;
				return;
			}
			if (edx == 0u)
				stack = 0x10u;
			else
				stack = edx * 2u;
			edx = stack;
			g_edx = edx;
			x86_call(crt_calloc, 0x0001DFCBu, 2, edx, MEM32(ebp) + 0x1Cu);
			eax = g_eax;
			esi = MEM32(ebp + 0x24u);
			ecx = (MEM32(ebp) + 0x1Cu) * MEM32(ebp + 0x2Cu);
			edx = ecx;
			ecx = ecx >> 2;
			edi_2 = eax;
			x86_rep_movs32(edi_2, esi, ecx);
			x86_rep_movs8(edi_2 + ecx * 4u, esi + ecx * 4u, edx & 3u);
			ecx = MEM32(ebp + 0x24u);
			esi = 0u;
			saved_eax = eax;
			if (ecx != 0u)
			{
				g_edx = edx;
				x86_call(crt_free, 0x0001DFFEu, 1, ecx);
				eax = saved_eax;
			}
			ecx = type_2;
			MEM32(ebp + 0x24u) = eax;
			MEM32(ebp + 0x2Cu) = stack;
			game_object_family_index = stack_200000;
			GameObjectLastHandle = esi;
			GameObjectLastObject = esi;
		}
		edi = MEM16(ebp + 0x28u);
		ebx = ((((((ebx | 0xFFFFFF00u) << 5) | game_object_family_index) << 7) | ecx) << 11) | (int16_t)edi;
		esi = (MEM32(ebp) + 0x1Cu) * (MEM32(ebp + 0x28u) & 0x7FFu) + MEM32(ebp + 0x24u);
		MEM32(ebp + 0x28u) = MEM32(ebp + 0x28u) + 1u;
		stack_200000 = 0xFFFFu;
		GameObjectTypeUse(game_object_family_index, ecx);
	}
	else
	{
		ebx = ((((((ebx | 0xFFFFFF00u) << 5) | game_object_family_index) << 7) | ecx) << 11) | (int16_t)edi;
		eax = MEM32(ebp + 0x24u);
		esi = (MEM32(ebp) + 0x1Cu) * (ebx & 0x7FFu);
		edx_2 = MEM16(esi + eax + 0x14u);
		esi += eax;
		MEM16(ebp + 0x30u) = edx_2;
		stack_200000 = 0xFFF9u;
	}
	MEM32(ebp + 0x34u) = MEM32(ebp + 0x34u) + 1u;
	eax = MEM16(ebp + 0x32u);
	ecx = 0xFFFFFFFFu;
	if (eax != 0xFFFFu)
	{
		edx = MEM32(ebp) + 0x1Cu;
		eax = (int16_t)eax * edx + MEM32(ebp + 0x24u);
		ecx = (int16_t)MEM16(eax + 0x16u) * edx + MEM32(ebp + 0x24u);
		MEM16(esi + 0x14u) = MEM16(ebp + 0x32u);
		MEM16(esi + 0x16u) = MEM16(eax + 0x16u);
		MEM16(ecx + 0x14u) = edi;
		MEM16(eax + 0x16u) = edi;
		ecx = 0xFFFFFFFFu;
	}
	else
	{
		MEM16(esi + 0x14u) = edi;
		MEM16(esi + 0x16u) = edi;
		MEM16(ebp + 0x32u) = edi;
	}
	MEM32(esi + 4u) = MEM32(ebp + 0xCu);
	edx = MEM32(esi + 4u);
	eax = 0u;
	MEM32(esi + 8u) = 0u;
	MEM16(esi + 0xEu) = ecx;
	MEM32(esi) = ebx;
	MEM32(esi + 0x10u) = 0u;
	MEM16(esi + 0xCu) = 0x7FFFu;
	MEM32(esi + 0x18u) = ecx;
	if (edx == 0u)
	{
		eax = ebx;
		*p_object_handle = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	start_data_2 = start_data;
	if (start_data_2 == eax)
	{
		eax = ebx;
		*p_object_handle = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	if (stack_200000 != 0xFFF9u)
	{
		if (MEM32(ebp + 0x40u) != ecx)
		{
			edx = start_data_size;
			GameObjectSendMessage(0xFFFFu, eax, ebx, start_data_2, edx, 0u, &ignored, &ecx, &edx);
			eax = ebx;
			*p_object_handle = eax;
			*p_ecx = ecx;
			*p_edx = edx;
			return;
		}
		start_data_size_2 = start_data_size;
		GameObjectSendMessage(0xFFFFu, eax, ebx, start_data_2, start_data_size_2, 0u, &ignored, &ecx, &edx);
		GameObjectSendMessage(0xFFF9u, 0u, ebx, start_data_2, start_data_size_2, 0u, &ignored, &ecx, &edx);
		eax = ebx;
		*p_object_handle = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	ecx = start_data_size;
	GameObjectSendMessage(0xFFF9u, eax, ebx, start_data_2, ecx, 0u, &ignored, &ecx, &edx);
	eax = ebx;
	*p_object_handle = eax;
	*p_ecx = ecx;
	*p_edx = edx;
}

/* Destroys an object, unless its state machine keeps it alive (GameObjectEntryDestroy, not forced). */
void GameObjectDestroy(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, edx = 0;

	edx = handle;
	if (edx != 0u)
	{
		eax = MEM32(GameObjectFamilies(((int32_t)edx >> 18) & 0x1Fu) + (((int32_t)edx >> 11) & 0x7Fu) * 4u + 0x10u);
		*p_ecx = (MEM32(eax) + 0x1Cu) * (edx & 0x7FFu) + MEM32(eax + 0x24u);
		GameObjectEntryDestroy(0u, eax, *p_ecx, p_eax, p_ecx, &edx);
	}
	*p_edx = edx;
}

typedef volatile struct
{
	uint32_t at_0[4];
	uint16_t at_10;
} GameObjectEntryDestruct_Locals;

/* Sends an object's entry the freed message (0xFFFE), in no state, and lets go of the use of its type
   the entry held: the family's and the type's shutdown at their last. */
uint32_t GameObjectEntryDestruct(uint32_t ecx)
{
	GameObjectEntryDestruct_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, frame = 0, game_object_family = 0, game_object_family_index = 0, shutdown = 0, type_index = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (GameObjectEntryDestruct_Locals *)XBOX_PTR(frame);
	eax = MEM32(ecx);
	edx = GameObjectLastHandle;
	game_object_family_index = ((int32_t)eax >> 18) & 0x1Fu;
	type_index = ((int32_t)eax >> 11) & 0x7Fu;
	ebx = 0u;
	if (eax == edx)
	{
		GameObjectLastHandle = ebx;
		GameObjectLastObject = ebx;
	}
	eax = MEM32(ecx + 4u);
	if (eax != ebx)
	{
		edx = GameObjectTime;
		ebp = MEM32(ecx);
		local->at_0[3] = edx;
		local->at_10 = ebx;
		local->at_0[0] = 0xFFFEu;
		local->at_0[1] = ebx;
		local->at_0[2] = ebp;
		x86_icall(eax, 0x0001E38Au, 0x0001E38Cu, 6, ecx, ecx + 0x1Cu, 0x7FFFu, frame, ebx, edx);
		edx = g_edx;
	}
	game_object_family = GameObjectFamilies(game_object_family_index);
	eax = GameObjectFamily_users(game_object_family);
	if ((int32_t)ebx < (int32_t)eax)
	{
		eax--;
		GameObjectFamily_users(game_object_family) = eax;
		if (eax == ebx)
		{
			shutdown = GameObjectFamily_shutdown(game_object_family);
			if (shutdown != ebx)
			{
				x86_icall(shutdown, 0x0001E3B3u, 0x0001E3B5u, 0);
				edx = g_edx;
			}
		}
	}
	esi = GameObjectFamily_types(game_object_family)[(int32_t)type_index];
	eax = MEM32(esi + 0x3Cu);
	if (eax != ebx)
	{
		eax--;
		MEM32(esi + 0x3Cu) = eax;
		if (eax == ebx)
		{
			esi = MEM32(esi + 8u);
			if (esi != ebx)
			{
				x86_icall(esi, 0x0001E3CFu, 0x0001E3D1u, 0);
				edx = g_edx;
			}
		}
	}
	g_esp = g_esp + 0x14u;
	return edx;
}

/* For each type of a family in use: frees every entry, alive or free, and the pool, and lets go of the
   type's uses; then of the family's. */
void GameObjectUnloadFamily(uint32_t family, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t edx = *p_edx;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, game_object_family = 0, game_object_family_2 = 0, game_object_family_3 = 0, ptr = 0, shutdown = 0;
	uint32_t game_object_family_4 = 0, stack = 0, stack_C = 0, family_2 = 0;
	uint32_t t1 = 0;

	family_2 = family;
	game_object_family = GameObjectFamilies(family);
	ebp = 0u;
	game_object_family_2 = game_object_family;
	game_object_family_4 = game_object_family_2;
	stack = 0u;
	if (GameObjectFamily_type_count(game_object_family) <= 0)
	{
		if ((int32_t)ebp < GameObjectFamily_users(game_object_family_2))
		{
			game_object_family = GameObjectFamily_shutdown(game_object_family_2);
			if (game_object_family != ebp)
			{
				x86_icall(game_object_family, 0x0001E63Eu, 0x0001E640u, 0);
				game_object_family = g_eax;
				edx = g_edx;
			}
		}
		GameObjectFamily_users(game_object_family_2) = ebp;
		*p_eax = game_object_family;
		*p_edx = edx;
		return;
	}
	ecx = 0x10u;
	stack_C = 0x10u;
	do
	{
		eax = MEM32(ecx + game_object_family);
		if (eax != ebp && (int32_t)ebp < (int32_t)MEM32(eax + 0x3Cu))
		{
			esi = MEM32(ecx + game_object_family_2);
			ebx = MEM32(esi + 0x34u);
			eax = (int16_t)MEM16(esi + 0x32u);
			if ((int32_t)ebp < (int32_t)ebx)
			{
				do
				{
					edx_2 = MEM32(esi + 0x24u);
					ecx = (MEM32(esi) + 0x1Cu) * eax;
					edi = (int16_t)MEM16(ecx + edx_2 + 0x14u);
					ecx += edx_2;
					edx = GameObjectEntryDestruct(ecx);
					t1 = ebx;
					ebx = t1 - 1u;
					eax = edi;
				} while (t1 != 1u);
			}
			eax = (int16_t)MEM16(esi + 0x30u);
			ebx = 0xFFFFFFFFu;
			MEM32(esi + 0x34u) = ebp;
			MEM16(esi + 0x32u) = 0xFFFFu;
			if (eax != 0xFFFFFFFFu)
			{
				do
				{
					edx_2 = MEM32(esi + 0x24u);
					ecx = (MEM32(esi) + 0x1Cu) * eax;
					edi = (int16_t)MEM16(ecx + edx_2 + 0x14u);
					ecx += edx_2;
					edx = GameObjectEntryDestruct(ecx);
					eax = edi;
				} while (edi != ebx);
			}
			ptr = MEM32(esi + 0x24u);
			MEM16(esi + 0x30u) = ebx;
			g_edx = edx;
			x86_call(crt_free, 0x0001E58Fu, 1, ptr);
			eax = MEM32(esi + 0x3Cu);
			MEM32(esi + 0x24u) = ebp;
			MEM32(esi + 0x28u) = ebp;
			MEM32(esi + 0x2Cu) = ebp;
			MEM16(esi + 0x30u) = ebx;
			MEM16(esi + 0x32u) = ebx;
			if ((int32_t)ebp < (int32_t)eax)
				MEM32(esi + 0x3Cu) = 1u;
			game_object_family_3 = GameObjectFamilies(family_2);
			eax = GameObjectFamily_users(game_object_family_3);
			if ((int32_t)ebp < (int32_t)eax)
			{
				eax--;
				GameObjectFamily_users(game_object_family_3) = eax;
				if (eax == ebp)
				{
					shutdown = GameObjectFamily_shutdown(game_object_family_3);
					if (shutdown != ebp)
						x86_icall(shutdown, 0x0001E5D8u, 0x0001E5DAu, 0);
				}
			}
			edi = MEM32(stack_C + game_object_family_3);
			eax = MEM32(edi + 0x3Cu);
			if (eax != ebp)
			{
				eax--;
				MEM32(edi + 0x3Cu) = eax;
				if (eax == ebp)
				{
					edi = MEM32(edi + 8u);
					if (edi != ebp)
						x86_icall(edi, 0x0001E5F7u, 0x0001E5F9u, 0);
				}
			}
			ecx = stack_C;
			MEM32(esi + 0x3Cu) = ebp;
			game_object_family_2 = game_object_family_4;
		}
		game_object_family = GameObjectFamilies(family_2);
		ecx += 4u;
		edx = stack + 1u;
		stack = edx;
		stack_C = ecx;
	} while ((int32_t)edx < GameObjectFamily_type_count(game_object_family));
	if ((int32_t)ebp < GameObjectFamily_users(game_object_family_2))
	{
		game_object_family = GameObjectFamily_shutdown(game_object_family_2);
		if (game_object_family != ebp)
		{
			x86_icall(game_object_family, 0x0001E63Eu, 0x0001E640u, 0);
			game_object_family = g_eax;
			edx = g_edx;
		}
	}
	GameObjectFamily_users(game_object_family_2) = ebp;
	*p_eax = game_object_family;
	*p_edx = edx;
}

/* Creates an object (GameObjectCreate) and adds it to a file's table of the objects read from it, where
   the file's later references find it. Hands back its handle. */
uint32_t GameObjectCreateInFile(uint32_t file, uint32_t family, uint32_t type, uint32_t data, uint32_t size)
{
	uint32_t data_2 = 0, edx = 0, family_2 = 0, ignored = 0, object_handle = 0, object_handle_2 = 0, type_2 = 0;
	uint32_t file_2 = 0;

	file_2 = file;
	data_2 = data;
	type_2 = type;
	family_2 = family;
	GameObjectCreate(family_2, type_2, data_2, size, &object_handle, &ignored, &edx);
	object_handle_2 = object_handle;
	if (object_handle_2 != 0u)
		vcFileAddObject(file_2, object_handle_2);
	return object_handle_2;
}

/* At a level's end: drops every timed event, releases all the AIs and destroys the nodes of the movement
   pattern figures. */
void LevelAIShutdown(uint32_t *p_eax, uint32_t *p_edi)
{
	*p_edi = TimedEventsDeactivateAll(*p_edi);
	EntityAIPoolReleaseAll(EntityAIs_VA);
	*p_eax = MovementPatternFigureNodesDestroy();
}

typedef volatile struct
{
	uint32_t at_0;
} ScreenDrawElementsUnderScene_Locals;

/* A screen's first draw pass, before the 3D scene: tells each of its visible elements to draw (message
   0x2EE0). */
uint32_t ScreenDrawElementsUnderScene(uint32_t object_handle)
{
	ScreenDrawElementsUnderScene_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (ScreenDrawElementsUnderScene_Locals *)XBOX_PTR(frame);
	local->at_0 = object_handle;
	edi = local->at_0;
	if (edi != GameObjectLastHandle)
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	local->at_0 = edi;
	esi = eax + 0x24u;
	ebx = 0x40u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			eax = ScreenElementIsVisible(eax);
			if (eax != 0u)
				GameObjectSendMessage(0x2EE0u, edi, MEM32(esi), frame, 4u, 0u, &eax, &ignored, &ignored_2);
		}
		esi += 4u;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	g_esp = g_esp + 4u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
} ScreenDrawElementsOverScene_Locals;

/* A screen's second draw pass, after the 3D scene: tells each of its visible elements to draw over it
   (message 0x2EE1). */
uint32_t ScreenDrawElementsOverScene(uint32_t parent)
{
	ScreenDrawElementsOverScene_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (ScreenDrawElementsOverScene_Locals *)XBOX_PTR(frame);
	local->at_0 = parent;
	edi = local->at_0;
	if (edi != GameObjectLastHandle)
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	local->at_0 = edi;
	esi = eax + 0x24u;
	ebx = 0x40u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			eax = ScreenElementIsVisible(eax);
			if (eax != 0u)
				GameObjectSendMessage(0x2EE1u, edi, MEM32(esi), frame, 4u, 0u, &eax, &ignored, &ignored_2);
		}
		esi += 4u;
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	g_esp = g_esp + 4u;
	return eax;
}

/* Places the camera at the node the view follows. */
void PlayerViewUpdateFromNode(uint32_t object, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0, position_2 = 0;
	uint32_t matrix_3 = 0;

	matrix_3 = matrix;
	player_handle = PlayerView_player_handle(object);
	ecx = GameObjectLastHandle;
	if (player_handle != ecx)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) == ecx)
	{
		eax = player_2;
		if (eax != 0u)
		{
			position_2 = position;
			SceneObjectGetAttachedTransform(MEM32(eax + 0x194u), PlayerView_gun_text_slot(object), matrix_3, position_2, &ignored_3, &ignored);
		}
		return;
	}
	player_handle_3 = PlayerView_player_handle(object);
	if (player_handle_3 != ecx)
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
	else
		player = player_2;
	GameObjectFromHandle(Player_entity_handle(player), &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		position_2 = position;
		SceneObjectGetAttachedTransform(MEM32(eax + 0x194u), PlayerView_gun_text_slot(object), matrix_3, position_2, &ignored_3, &ignored);
	}
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	union { uint32_t u; float f; } at_4[2];
	uint32_t at_C;
	uint8_t gap_10[36];
	uint32_t at_34;
	uint8_t gap_38[8];
	float at_40;
	uint8_t gap_44[8];
	float at_4C;
	uint8_t gap_50[8];
	float at_58;
} CameraSwingTowardTarget_Locals;

/* Works out how the chase camera swings toward the unit's locked target. */
void CameraSwingTowardTarget(uint32_t view, uint32_t direction)
{
	CameraSwingTowardTarget_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, has_position = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0, player_handle = 0, spec = 0, vector3 = 0, vector3_2 = 0;
	uint32_t direction_2 = 0;
	float y = 0, z = 0;
	double f1 = 0, ignored64 = 0, swing = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA4u;
	frame = g_esp;
	local = (CameraSwingTowardTarget_Locals *)XBOX_PTR(frame);
	direction_2 = direction;
	player_handle = PlayerView_player_handle(view);
	vector3 = direction;
	if (player_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	entity_handle = Player_entity_handle(player_2);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	entity_handle = ObjectGetTargetHandle(entity_2);
	if (entity_handle != 0u)
	{
		has_position = ObjectHandleGetPosition(entity_handle, frame + 0x1Cu);
		if (has_position == 0u)
		{
			g_esp = g_esp + 0xA4u;
			return;
		}
		local->at_4[1].u = entity_2 + 8u;
		local->at_C = frame + 0x1Cu;
		local->at_34 = frame + 0x10u;
		ebx = local->at_C;
		ecx = local->at_4[1].u;
		eax = local->at_34;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		VectorNormalize(frame + 0x10u, &ignored_3, &ignored64);
		OrthonormalBasisBuildFromDirection(frame + 0x5Cu, vector3, &ignored_3, &ignored);
		Matrix3x3MultiplyVectorTransposed(frame + 0x28u, frame + 0x5Cu, frame + 0x10u, &ignored_3, &ignored);
		MatrixGetPitchHeading(frame + 0x28u, frame + 4u, frame);
		spec = Entity_spec(entity_2);
		swing = CameraSwingForAngle(MEM32(EntitySpec_camera_swing_yaw_start(spec)), MEM32(EntitySpec_camera_swing_yaw_width(spec)), local->at_4[0].u);
		local->at_4[0].f = (float)swing;
		swing = CameraSwingForAngle(MEM32(EntitySpec_camera_swing_pitch_start(spec)), MEM32(EntitySpec_camera_swing_pitch_width(spec)), local->at_0.u);
		local->at_0.f = (float)swing;
		local->at_C = frame + 0x10u;
		ebx = local->at_C;
		vector3_2 = direction_2;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * (double)Vector3_z(vector3_2));
		local->at_4[1].f = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * (double)Vector3_y(vector3_2)) + x87_round(FLOAT_AT(ebx) * (double)Vector3_x(vector3_2))));
		if (x87_float(local->at_4[1].u) < 0.0f)
			local->at_0.u = 0u;
		MatrixSetEulerAngles(frame + 0x80u, local->at_4[0].u, local->at_0.u, 0u);
		Matrix3x3Multiply(frame + 0x38u, frame + 0x5Cu, frame + 0x80u);
		y = local->at_4C;
		z = local->at_58;
		Vector3_x(vector3) = local->at_40;
		Vector3_y(vector3) = y;
		Vector3_z(vector3) = z;
	}
	g_esp = g_esp + 0xA4u;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[3];
} PlayerViewUpdateWinner_Locals;

/* Places the camera for the versus winner: ahead of the unit, looking back at it. */
void PlayerViewUpdateWinner(uint32_t view, uint32_t matrix, uint32_t position)
{
	PlayerViewUpdateWinner_Locals *local = NULL;
	uint32_t ebx = 0, entity = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, matrix3x3 = 0, player = 0, player_handle = 0, player_view = 0, position_2 = 0, position_3 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t matrix_2 = 0;
	float orientation = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (PlayerViewUpdateWinner_Locals *)XBOX_PTR(frame);
	matrix_2 = matrix;
	player_view = view;
	player_handle = PlayerView_player_handle(player_view);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		orientation = Entity_orientation(entity)[2];
		local->at_0[1] = Entity_orientation(entity)[5];
		vector3_2 = position;
		y = (double)Vector3_y(vector3_2);
		local->at_0[0] = orientation;
		local->at_0[2] = Entity_orientation(entity)[8];
		Vector3_y(vector3_2) = (float)x87_round(y + 5.0);
		position_3 = entity + 8u;
		local->at_C[0] = 0u;
		local->at_C[1] = 0x3F800000u;
		local->at_C[2] = 0u;
		ebx = frame;
		position_2 = position_3;
		vector3 = position;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x41F00000u));
		t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x41F00000u)) + FLOAT_AT(position_2));
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x41F00000u)) + FLOAT_AT(position_2 + 4u));
		Vector3_z(vector3) = (float)x87_round(t1 + FLOAT_AT(position_2 + 8u));
		Vector3_x(vector3) = (float)t2;
		Vector3_y(vector3) = (float)t3;
		CameraBuildLookAt(PlayerView_camera(player_view), vector3_2, position_3, frame + 0xCu);
		matrix3x3 = matrix_2;
		Matrix3x3_xx(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[0];
		Matrix3x3_xy(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[1];
		Matrix3x3_xz(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[2];
		Matrix3x3_yx(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[3];
		Matrix3x3_yy(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[4];
		Matrix3x3_yz(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[5];
		Matrix3x3_zx(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[6];
		Matrix3x3_zy(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[7];
		Matrix3x3_zz(matrix3x3) = Camera_rotation(PlayerView_camera(player_view))[8];
	}
	g_esp = g_esp + 0x18u;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[3];
	uint32_t at_C[2];
	union { uint32_t u; float f; } at_14[3];
	union { uint32_t u; float f; } at_20[3];
	uint8_t gap_2C[12];
	uint32_t at_38[3];
	uint8_t gap_44[12];
	uint32_t at_50[9];
	uint32_t at_74[6];
	float at_8C;
	uint32_t at_90[11];
	uint32_t at_BC[9];
	union { uint32_t u; float f; } at_E0[3];
	uint32_t at_EC;
	uint8_t gap_F0[12];
	uint32_t model;    /* the handle of a vcMultiSubObject */
	uint32_t at_100[3];
	uint8_t gap_10C[44];
	uint32_t at_138[3];
} CameraUpdateView_Locals;

/* Works out the chase view behind the unit: swings toward a locked target, smooths the motion and pulls
   in front of scenery; a double press of black resets it. */
void CameraUpdateView(uint32_t view, uint32_t arg1, uint32_t position)
{
	CameraUpdateView_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, hit_found = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, orientation = 0, player = 0, player_2 = 0, player_handle = 0, player_view = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t stack_14C = 0, stack = 0, stack_164 = 0, stack_168 = 0, stack_16C = 0, position_5 = 0, matrix = 0;
	uint32_t t1 = 0, t10 = 0;
	float orientation_2 = 0, orientation_3 = 0, orientation_4 = 0, position_3 = 0, position_4 = 0, z = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x148u;
	frame = g_esp;
	local = (CameraUpdateView_Locals *)XBOX_PTR(frame);
	matrix = arg1;
	position_5 = position;
	player_view = view;
	player_handle = PlayerView_player_handle(player_view);
	if (player_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	entity_handle = Player_entity_handle(player_2);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ebx = 0u;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x148u;
		return;
	}
	if (vcPad_twice_black(vcPads((uint32_t)Player_pad(player_2))) != ebx)
	{
		MEM32(player_view + 0x300u) = ebx;
		MEM32(player_view + 0x304u) = ebx;
		MEM32(player_view + 0xCu) = ebx;
		MEM32(player_view + 0x10u) = ebx;
		MEM32(player_view + 0x14u) = ebx;
		PlayerView_gun_tilt(player_view) = 0.0f;
	}
	f0 = (double)Entity_orientation(entity_2)[5];
	orientation_2 = Entity_orientation(entity_2)[7];
	orientation_3 = Entity_orientation(entity_2)[1];
	local->at_14[1].f = (float)f0;
	orientation_4 = Entity_orientation(entity_2)[4];
	local->at_20[2].f = orientation_2;
	local->at_20[0].f = orientation_3;
	orientation_3 = Entity_orientation(entity_2)[2];
	local->at_20[1].f = orientation_4;
	orientation_4 = Entity_orientation(entity_2)[8];
	local->at_90[0] = ebx;
	local->at_90[1] = ebx;
	local->at_90[2] = ebx;
	local->at_90[3] = ebx;
	local->at_90[4] = 0u;
	local->at_90[5] = 0u;
	local->at_90[6] = 0u;
	local->at_90[7] = 0u;
	local->at_90[8] = 0u;
	local->at_90[9] = 0u;
	local->at_90[10] = 0u;
	local->at_14[0].f = orientation_3;
	local->at_14[2].f = orientation_4;
	stack_14C = 0x3F800000u;
	if (!(f0 > 0.0f))
		stack_14C = 0xBF800000u;
	position_3 = Entity_position(entity_2)[1];
	position_4 = Entity_position(entity_2)[2];
	local->at_0[0].f = Entity_position(entity_2)[0];
	t1 = MEM32(entity_2 + 0x218u);
	local->at_0[1].f = position_3;
	local->at_0[2].f = position_4;
	if (t1 != ebx)
	{
		MEM32(player_view + 0x18u) = ebx;
		f0 = x87_round(x87_round(x87_float(stack_14C) * 1.8e+02) + FLOAT_AT(player_view + 0x338u));
		MEMF(player_view + 0x338u) = (float)f0;
		if (f0 > 1.8e+02)
		{
			f0 = FLOAT_AT(player_view + 0x338u);
			do
			{
				f0 = x87_round(f0 - 3.6e+02);
			} while (f0 > 1.8e+02);
			MEMF(player_view + 0x338u) = (float)f0;
		}
		if (FLOAT_AT(player_view + 0x338u) < -1.8e+02)
		{
			f0 = FLOAT_AT(player_view + 0x338u);
			do
			{
				f0 = x87_round(f0 + 3.6e+02);
			} while (f0 < -1.8e+02);
			MEMF(player_view + 0x338u) = (float)f0;
		}
		MEM32(entity_2 + 0x218u) = ebx;
	}
	if (FLOAT_AT(player_view + 0x338u) == 0.0f)
	{
		edx = local->at_20[2].u;
		f0 = x87_round(FLOAT_AT(player_view + 0x2F4u) + 4.1f);
		x86_rep_stos32(frame + 0x90u, 0u, 0xBu);
		local->at_8C = (float)f0;
		eax = local->at_20[0].u;
		local->at_74[4] = local->at_20[1].u;
		ecx = local->at_0[1].u;
		local->at_74[5] = edx;
		edx = local->at_0[2].u;
		local->at_74[1] = ecx;
		local->at_74[3] = eax;
		eax = local->at_0[0].u;
		local->at_74[2] = edx;
		local->at_74[0] = eax;
		local->at_90[0] = Entity_model(entity_2);
		local->at_90[2] = 0x19FD5u;
		SceneHitTreeRaycast(frame + 0x74u, ebx, frame + 0x90u, &eax, &ignored);
		edx = frame;
		if (eax == 0u)
		{
			stack = MEM32(player_view + 0x2F4u);
			stack_164 = frame + 0x20u;
			stack_168 = edx;
			stack_16C = frame;
		}
		else
		{
			stack = float_to_bits((float)x87_round(x87_float(local->at_90[4]) - 4.1f));
			stack_164 = frame + 0x20u;
			stack_168 = frame;
			stack_16C = edx;
		}
		VectorScaleAdd(stack_16C, stack_168, stack_164, stack);
	}
	else
	{
		VectorScaleAdd(frame, frame, frame + 0x20u, float_to_bits((float)x87_round(x87_cos(x87_round(FLOAT_AT(player_view + 0x338u) * 0.017453292f)) * FLOAT_AT(player_view + 0x2F4u))));
		if (fabs(FLOAT_AT(player_view + 0x338u)) > 9e+01)
			MEMF(player_view + 0x2ECu) = (float)x87_round(x87_round(6.0 - x87_float(stack_14C)) + FLOAT_AT(player_view + 0x2ECu));
	}
	CameraSwingTowardTarget(player_view, frame + 0x14u);
	f0 = x87_round(FLOAT_AT(player_view + 0x300u) * 0.017453292f);
	local->at_BC[0] = 0x3F800000u;
	local->at_BC[1] = 0u;
	local->at_BC[2] = 0u;
	local->at_BC[3] = 0u;
	local->at_BC[4] = 0x3F800000u;
	local->at_BC[5] = 0u;
	local->at_BC[6] = 0u;
	local->at_BC[7] = 0u;
	local->at_BC[8] = 0x3F800000u;
	local->at_50[0] = 0x3F800000u;
	local->at_50[1] = 0u;
	local->at_50[2] = 0u;
	local->at_50[3] = 0u;
	local->at_50[4] = 0x3F800000u;
	local->at_50[5] = 0u;
	local->at_50[6] = 0u;
	local->at_50[7] = 0u;
	local->at_50[8] = 0x3F800000u;
	MatrixRotateY(frame + 0x50u, float_to_bits((float)f0));
	MatrixRotateX(frame + 0xBCu, float_to_bits((float)x87_round(FLOAT_AT(player_view + 0x304u) * 0.017453292f)));
	orientation = entity_2 + 0x30u;
	Matrix3x3MultiplyVectorTransposed(frame + 0x38u, orientation, frame + 0x14u, &ignored_3, &ignored);
	Matrix3x3MultiplyVector(frame + 0x14u, frame + 0xBCu, frame + 0x38u);
	Matrix3x3MultiplyVector(frame + 0x38u, frame + 0x50u, frame + 0x14u);
	Matrix3x3MultiplyVector(frame + 0x14u, orientation, frame + 0x38u);
	if (FLOAT_AT(player_view + 0x338u) != 0.0f)
	{
		edx = local->at_14[0].u;
		f0 = x87_round(fabs(FLOAT_AT(player_view + 0x338u)) * 0.01308997f);
		ecx = local->at_14[2].u;
		local->at_38[1] = local->at_14[1].u;
		local->at_38[0] = edx;
		local->at_38[2] = ecx;
		f0 = x87_round(FLOAT_AT(player_view + 0x338u) - x87_round(x87_round(x87_sin(f0) * x87_round(x87_float(stack_14C) - 0.1f)) * 1e+01));
		MEMF(player_view + 0x338u) = (float)f0;
		if (x87_round(x87_float(stack_14C) * f0) < 1.0)
			MEM32(player_view + 0x338u) = ebx;
		f0 = x87_round(FLOAT_AT(player_view + 0x338u) * 0.017453292f);
		local->at_50[0] = 0x3F800000u;
		local->at_50[1] = 0u;
		local->at_50[2] = 0u;
		local->at_50[3] = 0u;
		local->at_50[4] = 0x3F800000u;
		local->at_50[5] = 0u;
		local->at_50[6] = 0u;
		local->at_50[7] = 0u;
		local->at_50[8] = 0x3F800000u;
		MatrixRotateY(frame + 0x50u, float_to_bits((float)f0));
		Matrix3x3MultiplyVector(frame + 0x14u, frame + 0x50u, frame + 0x38u);
	}
	CameraUpdateHistoryAndSmoothing(player_view, frame + 0x14u);
	local->at_C[0] = frame + 0x14u;
	local->at_C[1] = frame + 0x2Cu;
	ebx = local->at_C[0];
	eax = local->at_C[1];
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF800000u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF800000u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF800000u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	local->at_C[0] = MEM32(player_view + 0x2ECu);
	local->at_C[1] = frame;
	ebx = frame + 0x2Cu;
	ecx = local->at_C[1];
	vector3 = position_5;
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_C[0]));
	t4 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(local->at_C[0])) + FLOAT_AT(ecx));
	t5 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_C[0])) + FLOAT_AT(ecx + 4u));
	Vector3_z(vector3) = (float)x87_round(t3 + FLOAT_AT(ecx + 8u));
	Vector3_x(vector3) = (float)t4;
	Vector3_y(vector3) = (float)t5;
	local->at_C[0] = MEM32(player_view + 0x2F0u);
	local->at_C[1] = frame + 0x20u;
	ebx = local->at_C[1];
	vector3_2 = position_5;
	vector3 = position_5;
	t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(local->at_C[0]));
	t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(local->at_C[0])) + (double)Vector3_x(vector3_2));
	t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(local->at_C[0])) + (double)Vector3_y(vector3_2));
	Vector3_z(vector3) = (float)x87_round(t6 + (double)Vector3_z(vector3_2));
	Vector3_x(vector3) = (float)t7;
	Vector3_y(vector3) = (float)t8;
	eax = local->at_0[1].u;
	ecx = local->at_0[2].u;
	local->at_E0[0].u = local->at_0[0].u;
	local->at_E0[1].u = eax;
	local->at_E0[2].u = ecx;
	local->at_EC = 0x40800000u;
	local->at_138[0] = 0u;
	local->at_138[1] = 0u;
	local->at_138[2] = 0u;
	local->at_C[1] = frame;
	local->at_C[0] = frame + 0xF0u;
	vector3_3 = position_5;
	ecx = local->at_C[1];
	eax = local->at_C[0];
	f1 = x87_round((double)Vector3_y(vector3_3) - FLOAT_AT(ecx + 4u));
	t9 = x87_round((double)Vector3_z(vector3_3) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round((double)Vector3_x(vector3_3) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t9;
	local->model = Entity_model(entity_2);
	local->at_100[0] = 0x19FD1u;
	local->at_100[1] = 0xFFFFFFFFu;
	local->at_100[2] = 0u;
	hit_found = SceneSweepSphere(frame + 0xE0u, 1u);
	t10 = hit_found;
	vector3 = position_5;
	if (t10 != 0u)
		Vector3_x(vector3) = local->at_E0[0].f;
	z = local->at_E0[2].f;
	Vector3_y(vector3) = local->at_E0[1].f;
	Vector3_z(vector3) = z;
	OrthonormalBasisBuildFromDirection(matrix, frame + 0x14u, &ignored_3, &ignored);
	g_esp = g_esp + 0x148u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	float at_C[3];
	uint32_t at_18[3];
	uint8_t gap_24[8];
	uint32_t at_2C;
	uint8_t gap_30[8];
	uint32_t at_38;
	uint8_t gap_3C[8];
	uint32_t at_44;
} PlayerViewUpdateSniper_Locals;

/* Places the camera for the sniper view: just behind the gun node, pitched by gun_tilt and smoothed. */
void PlayerViewUpdateSniper(uint32_t view, uint32_t matrix, uint32_t position)
{
	PlayerViewUpdateSniper_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix3x3 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_3 = 0, vector3 = 0, vector3_2 = 0, vector3_4 = 0;
	uint32_t position_2 = 0;
	float y = 0, z = 0;
	double heading = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (PlayerViewUpdateSniper_Locals *)XBOX_PTR(frame);
	position_2 = position;
	player_handle = PlayerView_player_handle(view);
	ecx = GameObjectLastHandle;
	matrix3x3 = matrix;
	if (player_handle != ecx)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		player_2 = GameObjectLastObject;
	}
	else
	{
		player_2 = GameObjectLastObject;
		player = player_2;
	}
	if (Player_entity_handle(player) != ecx)
	{
		player_handle_3 = PlayerView_player_handle(view);
		if (player_handle_3 != ecx)
			GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		else
			player = player_2;
		GameObjectFromHandle(Player_entity_handle(player), &eax, &ignored, &ignored_2);
	}
	else
		eax = player_2;
	local->at_18[0] = 0u;
	local->at_18[1] = 0x3F800000u;
	local->at_18[2] = 0u;
	if (eax != 0u && MEM32(eax + 0xA4u) == 0u)
	{
		vector3_4 = position;
		SceneObjectGetAttachedTransform(MEM32(eax + 0x194u), PlayerView_gun_text_slot(view), frame + 0x24u, vector3_4, &ignored_3, &ignored);
		heading = MatrixGetForwardHeading(frame + 0x24u);
		MatrixSetEulerAngles(frame + 0x24u, float_to_bits((float)heading), PlayerView_gun_tilt_BITS(view), 0u);
		ecx = local->at_2C;
		edx = local->at_38;
		local->at_0[2] = local->at_44;
		local->at_0[0] = ecx;
		local->at_0[1] = edx;
		VectorListAddAverage(view, frame);
		ebx = frame;
		vector3 = position_2;
		eax = frame + 0xCu;
		t1 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0xC1100000u)) + (double)Vector3_x(vector3));
		t2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xC1100000u)) + (double)Vector3_y(vector3));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xC1100000u)) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)t1;
		MEMF(eax + 4u) = (float)t2;
		vector3_2 = position_2;
		y = local->at_C[1];
		Vector3_x(vector3_2) = local->at_C[0];
		z = local->at_C[2];
		Vector3_y(vector3_2) = y;
		Vector3_z(vector3_2) = z;
		ebx = frame;
		vector3 = position_2;
		eax = frame + 0xCu;
		t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x447A0000u)) + (double)Vector3_x(vector3));
		t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x447A0000u)) + (double)Vector3_y(vector3));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x447A0000u)) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)t3;
		MEMF(eax + 4u) = (float)t4;
		CameraBuildLookAt(PlayerView_camera(view), vector3_2, frame + 0xCu, frame + 0x18u);
		Matrix3x3_xx(matrix3x3) = Camera_rotation(PlayerView_camera(view))[0];
		Matrix3x3_xy(matrix3x3) = Camera_rotation(PlayerView_camera(view))[1];
		Matrix3x3_xz(matrix3x3) = Camera_rotation(PlayerView_camera(view))[2];
		Matrix3x3_yx(matrix3x3) = Camera_rotation(PlayerView_camera(view))[3];
		Matrix3x3_yy(matrix3x3) = Camera_rotation(PlayerView_camera(view))[4];
		Matrix3x3_yz(matrix3x3) = Camera_rotation(PlayerView_camera(view))[5];
		Matrix3x3_zx(matrix3x3) = Camera_rotation(PlayerView_camera(view))[6];
		Matrix3x3_zy(matrix3x3) = Camera_rotation(PlayerView_camera(view))[7];
		Matrix3x3_zz(matrix3x3) = Camera_rotation(PlayerView_camera(view))[8];
	}
	g_esp = g_esp + 0x48u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
	uint8_t gap_18[44];
	uint32_t at_44;
	uint8_t gap_48[8];
	uint32_t at_50;
	uint8_t gap_54[8];
	uint32_t at_5C;
	uint8_t gap_60[8];
	uint32_t at_68;
	uint8_t gap_6C[8];
	uint32_t at_74;
	uint8_t gap_78[8];
	uint32_t at_80;
} PlayerViewUpdateOutOfSniper_Locals;

/* Moves the camera from the gun node back to the chase view over the time the unit takes to leave
   sniper. */
void PlayerViewUpdateOutOfSniper(uint32_t player_view, uint32_t matrix, uint32_t position)
{
	PlayerViewUpdateOutOfSniper_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix3x3 = 0, player = 0, player_handle = 0, vector3 = 0;
	uint32_t stack = 0, position_4 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (PlayerViewUpdateOutOfSniper_Locals *)XBOX_PTR(frame);
	position_4 = position;
	player_handle = PlayerView_player_handle(player_view);
	ecx = GameObjectLastHandle;
	matrix3x3 = matrix;
	if (player_handle != ecx)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		player = edi;
	}
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = PlayerView_player_handle(player_view);
		if (player_handle != ecx)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = edi;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		edi = entity;
	}
	if (edi == 0u)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	CameraUpdateView(player_view, frame + 0x60u, frame + 0x30u);
	ecx = local->at_74;
	edx = local->at_80;
	local->at_0[0] = local->at_68;
	eax = MEM32(player_view + 0x340u);
	local->at_0[1] = ecx;
	local->at_0[2] = edx;
	if (eax == 0u)
	{
		OrthonormalBasisBuildFromDirection(matrix3x3, frame, &ignored_3, &ignored);
		g_esp = g_esp + 0x84u;
		return;
	}
	SceneObjectGetAttachedTransform(MEM32(edi + 0x194u), PlayerView_gun_text_slot(player_view), frame + 0x3Cu, frame + 0x18u, &ignored_3, &ignored);
	eax = local->at_50;
	ecx = local->at_5C;
	local->at_C[0] = local->at_44;
	local->at_C[1] = eax;
	local->at_C[2] = ecx;
	ebx = frame + 0xCu;
	ecx = frame + 0x18u;
	eax = frame + 0x18u;
	t1 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0xC1100000u)) + FLOAT_AT(ecx));
	t2 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xC1100000u)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xC1100000u)) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t1;
	MEMF(eax + 4u) = (float)t2;
	edx = vcGameTime - MEM32(player_view + 0x33Cu);
	f0 = (double)(int32_t)edx;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f1 = (double)(int32_t)MEM32(player_view + 0x340u);
	if ((int32_t)MEM32(player_view + 0x340u) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	f0 = x87_round(f0 / f1);
	stack = float_to_bits((float)f0);
	if (!(f0 < 0.0f))
	{
		if (x87_float(stack) > 1.0)
			stack = 0x3F800000u;
	}
	else
		stack = 0u;
	ebx = frame + 0x18u;
	ecx = frame + 0x30u;
	vector3 = position_4;
	t3 = x87_round(x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(stack)) + FLOAT_AT(ebx + 4u));
	t4 = x87_round(x87_round(x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u)) * x87_float(stack)) + FLOAT_AT(ebx + 8u));
	Vector3_x(vector3) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(stack)) + FLOAT_AT(ebx));
	Vector3_y(vector3) = (float)t3;
	Vector3_z(vector3) = (float)t4;
	ebx = frame + 0xCu;
	ecx = frame;
	eax = frame + 0x24u;
	t5 = x87_round(x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(stack)) + FLOAT_AT(ebx + 4u));
	t6 = x87_round(x87_round(x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u)) * x87_float(stack)) + FLOAT_AT(ebx + 8u));
	MEMF(eax) = (float)x87_round(x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(stack)) + FLOAT_AT(ebx));
	MEMF(eax + 4u) = (float)t5;
	MEMF(eax + 8u) = (float)t6;
	VectorNormalize(frame + 0x24u, &ignored_3, &ignored64);
	OrthonormalBasisBuildFromDirection(matrix3x3, frame + 0x24u, &ignored_3, &ignored);
	g_esp = g_esp + 0x84u;
}

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float at_8;
} GameObjectSetTextAndLayout_Locals;

/* Gives a confirm dialog its message and makes the box and what is in it tall enough for it. */
void GameObjectSetTextAndLayout(uint32_t screen_handle, uint32_t text)
{
	GameObjectSetTextAndLayout_Locals *local = NULL;
	uint8_t edx = 0;
	uint32_t back_prompt = 0, box = 0, button_prompt_element = 0, button_prompt_element_2 = 0, confirm_dialog_screen = 0, confirm_dialog_screen_2 = 0, confirm_dialog_screen_handle = 0, confirm_prompt = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, text_2 = 0;
	uint32_t saved_eax = 0, stack_1FFFFC = 0;
	float stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (GameObjectSetTextAndLayout_Locals *)XBOX_PTR(frame);
	confirm_dialog_screen_handle = screen_handle;
	if (confirm_dialog_screen_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(confirm_dialog_screen_handle, &confirm_dialog_screen, &ignored, &ignored_2);
		confirm_dialog_screen_2 = confirm_dialog_screen;
	}
	else
		confirm_dialog_screen_2 = GameObjectLastObject;
	text_2 = text;
	ConfirmDialogScreen_text(confirm_dialog_screen_2) = text_2;
	if (text_2 == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (uint32_t)ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] - 0x20u;
	edi = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3];
	ebp = edi - ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1];
	ebx = (int32_t)(eax + (((int32_t)eax >> 31) & 0xFu)) >> 4;
	eax = x87_ftol(x87_round((double)(int32_t)ebp * 0.5));
	ecx = eax + (((int32_t)eax >> 31) & 0xFu);
	eax = text;
	ecx = (int32_t)ecx >> 4;
	stack_1FFFFC = eax + 1u;
	do
	{
		edx = MEM8(eax);
		eax++;
	} while (edx != 0u);
	eax -= stack_1FFFFC;
	eax = x86_sdiv64((uint32_t)((int32_t)eax >> 31), eax, ebx);
	if ((int32_t)eax <= (int32_t)ecx)
	{
		if ((uint32_t)ConfirmDialogScreen_style(confirm_dialog_screen_2) != 4u)
		{
			vcRectSet(confirm_dialog_screen_2 + 0x140u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x28u);
			g_esp = g_esp + 0xCu;
			return;
		}
		vcRectSet(confirm_dialog_screen_2 + 0x140u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x10u);
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (eax - ecx) << 4;
	saved_eax = eax;
	stack_1FFFFC = eax + ebp;
	eax = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1];
	stack_1FFFFC = float_to_bits((float)(double)(int32_t)stack_1FFFFC);
	stack = (float)(double)(int32_t)(((int32_t)(edi - eax) >> 1) + eax);
	ScreenElementSetHeight(ConfirmDialogScreen_box(confirm_dialog_screen_2), stack_1FFFFC);
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.5);
	ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] = x87_ftol(x87_round(stack + f0));
	eax = x87_ftol(x87_round(stack - f0));
	f0 = (double)(int32_t)ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0];
	stack_1FFFFC = eax;
	ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] = eax;
	box = ConfirmDialogScreen_box(confirm_dialog_screen_2);
	local->at_0 = (float)f0;
	local->at_4 = 0u;
	local->at_8 = (float)(double)(int32_t)stack_1FFFFC;
	ScreenElementSetPosition(box, frame);
	confirm_prompt = ConfirmDialogScreen_confirm_prompt(confirm_dialog_screen_2);
	if (confirm_prompt != 0u)
	{
		if (confirm_prompt != GameObjectLastHandle)
		{
			GameObjectFromHandle(confirm_prompt, &button_prompt_element, &ignored, &ignored_2);
			button_prompt_element_2 = button_prompt_element;
		}
		else
			button_prompt_element_2 = GameObjectLastObject;
		ScreenElement_rect(button_prompt_element_2)[1] += x87_ftol(x87_round((double)(int32_t)saved_eax * 0.5));
	}
	back_prompt = ConfirmDialogScreen_back_prompt(confirm_dialog_screen_2);
	if (back_prompt == 0u)
	{
		if ((uint32_t)ConfirmDialogScreen_style(confirm_dialog_screen_2) != 4u)
		{
			vcRectSet(confirm_dialog_screen_2 + 0x140u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x28u);
			g_esp = g_esp + 0xCu;
			return;
		}
		vcRectSet(confirm_dialog_screen_2 + 0x140u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x10u);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (back_prompt != GameObjectLastHandle)
	{
		GameObjectFromHandle(back_prompt, &button_prompt_element, &ignored, &ignored_2);
		button_prompt_element_2 = button_prompt_element;
	}
	else
		button_prompt_element_2 = GameObjectLastObject;
	ScreenElement_rect(button_prompt_element_2)[1] += x87_ftol(x87_round((double)(int32_t)saved_eax * 0.5));
	if ((uint32_t)ConfirmDialogScreen_style(confirm_dialog_screen_2) != 4u)
	{
		vcRectSet(confirm_dialog_screen_2 + 0x140u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x28u);
		g_esp = g_esp + 0xCu;
		return;
	}
	vcRectSet(confirm_dialog_screen_2 + 0x140u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u, ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x10u);
	g_esp = g_esp + 0xCu;
}

/* A piece of ConfirmDialogScreenSetTimeout split off by the disassembler: sets the deadline, in seconds,
   of the last object resolved. */
uint32_t GameObjectLastSetTimer(uint32_t seconds)
{
	uint32_t eax = 0;

	eax = GameObjectLastObject;
	MEM32(eax + 0x158u) = seconds * 0x3E8u;
	return eax;
}

/* Takes a player's view out of the sniper view: destroys the sniper screen and goes back to the chase
   camera. */
void PlayerViewResetFromSniper(uint32_t player, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t camera = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player_2 = 0, sniper_screen_handle = 0, view = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	player_2 = player;
	*p_eax = Player_controls(player_2);
	if (*p_eax == 5u || *p_eax == 0xAu || *p_eax == 9u)
	{
		view = player_2 + 0x50u;
		edi = 0u;
		if (view == 0u)
		{
			g_esp = g_esp + 0x30u;
			return;
		}
		sniper_screen_handle = MEM32(view + 0x348u);
		if (sniper_screen_handle != edi)
		{
			GameObjectDestroy(sniper_screen_handle, &ignored, &ignored_2, &ignored_3);
			MEM32(view + 0x348u) = edi;
		}
		camera = MEM32(view);
		MEM32(view + 4u) = edi;
		MEM32(view + 0xCu) = edi;
		MEM32(view + 0x10u) = edi;
		MEM32(view + 0x14u) = edi;
		MEM32(view + 0x2F8u) = edi;
		CameraSetProjection(camera, LevelNearPlane_BITS, LevelFarPlane_BITS, 0x42820000u);
		CameraUpdateView(view, frame + 0xCu, frame);
		CameraBuildViewProjectionMatrices(MEM32(view), frame + 0xCu, frame);
		vcSoundSetListener(frame + 0xCu, frame, edi, p_eax, p_edx);
	}
	g_esp = g_esp + 0x30u;
}

/* If the given pointer is non-null and its field at 0x140 is non-null, calls TimerElementSetVisible on
   that element with visible and returns its result. */
uint32_t GameObjectScreenElementSetVisible(uint32_t object, uint32_t visible)
{
	if (object != 0u)
	{
		object = HUDScreen_timer(object);
		if (object != 0u)
			return TimerElementSetVisible(object, visible);
	}
	return object;
}

typedef volatile struct
{
	float at_0[3];
} EntityViewConeContains_Locals;

/* Whether an object lies in the cone ahead of an entity that its view_angle opens, whatever the
   distance. */
uint32_t EntityViewConeContains(uint32_t entity, uint32_t target_handle)
{
	EntityViewConeContains_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, position_2 = 0, spec = 0;
	float stack_1C = 0;
	float orientation = 0, orientation_2 = 0;
	double f1 = 0, ignored64 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (EntityViewConeContains_Locals *)XBOX_PTR(frame);
	entity_handle = target_handle;
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	entity_3 = entity;
	position_2 = entity_2 + 8u;
	position = entity_3 + 8u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(position_2 + 4u) - FLOAT_AT(position + 4u));
	t1 = x87_round(FLOAT_AT(position_2 + 8u) - FLOAT_AT(position + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) - FLOAT_AT(position));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	VectorNormalize(frame + 0xCu, &ignored_3, &ignored64);
	orientation = Entity_orientation(entity_3)[5];
	orientation_2 = Entity_orientation(entity_3)[8];
	local->at_0[0] = Entity_orientation(entity_3)[2];
	spec = Entity_spec(entity_3);
	local->at_0[2] = orientation_2;
	local->at_0[1] = orientation;
	stack_1C = (float)x87_cos(x87_round(x87_round(FLOAT_AT(EntitySpec_view_angle(spec)) * 0.5) * 0.017453292f));
	ebx = frame + 0xCu;
	ecx = frame;
	if (!((float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))) > stack_1C))
	{
		g_esp = g_esp + 0x18u;
		return 0u;
	}
	g_esp = g_esp + 0x18u;
	return 1u;
}

/* Copies an entity's position. */
void EntityCopyPosition(uint32_t object, uint32_t out)
{
	uint32_t entity = 0, vector3 = 0;

	entity = object;
	if (entity != 0u)
	{
		vector3 = out;
		Vector3_x(vector3) = Entity_position(entity)[0];
		Vector3_y(vector3) = Entity_position(entity)[1];
		Vector3_z(vector3) = Entity_position(entity)[2];
	}
}

/* Copies an entity's orientation matrix. */
void EntityCopyOrientation(uint32_t object, uint32_t out)
{
	uint32_t entity = 0, matrix3x3 = 0;

	entity = object;
	if (entity != 0u)
	{
		matrix3x3 = out;
		Matrix3x3_xx(matrix3x3) = Entity_orientation(entity)[0];
		Matrix3x3_xy(matrix3x3) = Entity_orientation(entity)[1];
		Matrix3x3_xz(matrix3x3) = Entity_orientation(entity)[2];
		Matrix3x3_yx(matrix3x3) = Entity_orientation(entity)[3];
		Matrix3x3_yy(matrix3x3) = Entity_orientation(entity)[4];
		Matrix3x3_yz(matrix3x3) = Entity_orientation(entity)[5];
		Matrix3x3_zx(matrix3x3) = Entity_orientation(entity)[6];
		Matrix3x3_zy(matrix3x3) = Entity_orientation(entity)[7];
		Matrix3x3_zz(matrix3x3) = Entity_orientation(entity)[8];
	}
}

/* Not a function of its own: the end of EntityCopyOrientation, split off by the disassembler. */
uint32_t GameObjectCopyFieldsToBufferTail(uint32_t object, uint32_t buffer, uint32_t value)
{
	Matrix3x3_xy_BITS(buffer) = value;
	Matrix3x3_xz(buffer) = Entity_orientation(object)[2];
	Matrix3x3_yx(buffer) = Entity_orientation(object)[3];
	Matrix3x3_yy(buffer) = Entity_orientation(object)[4];
	Matrix3x3_yz(buffer) = Entity_orientation(object)[5];
	Matrix3x3_zx(buffer) = Entity_orientation(object)[6];
	Matrix3x3_zy(buffer) = Entity_orientation(object)[7];
	object = Entity_orientation_BITS(object)[8];
	Matrix3x3_zz_BITS(buffer) = object;
	return object;
}

/* Copies an entity's velocity. */
uint32_t EntityCopyVelocity(uint32_t object, uint32_t out)
{
	uint32_t entity = 0, vector3 = 0;

	entity = object;
	if (entity != 0u)
	{
		vector3 = out;
		Vector3_x(vector3) = Entity_velocity(entity)[0];
		Vector3_y(vector3) = Entity_velocity(entity)[1];
		entity = Entity_velocity_BITS(entity)[2];
		Vector3_z_BITS(vector3) = entity;
	}
	return entity;
}

/* Reads the two low bits of an object's word at +0x10: 1, 2 or 0. Its one caller, the pickup reticles,
   gives it a player's entity, whose word there is the z of its position. */
uint32_t GameObjectGetFlagState(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return eax;
	eax = MEM32(eax + 0x10u);
	if ((eax & 1u) == 0u)
	{
		eax = (uint8_t)eax & 2u;
		return eax;
	}
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t mode;
} GameObjectSendSetMode_Locals;

/* Sends an object the message 0x3F1 with one word, the mode to be in (the VF1SX fighter answers it with
   VF1SXFighterSetMode); AIInitialize sends its owner the mode the AI's theme gives. */
void GameObjectSendSetMode(uint32_t object_handle, uint32_t mode)
{
	GameObjectSendSetMode_Locals *local = NULL;
	uint32_t eax = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (GameObjectSendSetMode_Locals *)XBOX_PTR(frame);
	local->at_0 = object_handle;
	local->mode = mode;
	esi = local->at_0;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		local->at_0 = local->mode;
		GameObjectSendMessage(0x3F1u, esi, esi, frame, 4u, 0u, &ignored_3, &ignored, &ignored_2);
	}
	g_esp = g_esp + 8u;
}

/* Draws one frame of a screen on black and shows it, outside the game loop. */
uint32_t ScreenRenderFrame(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_complete_screen = 0, mission_complete_screen_2 = 0, mission_complete_screen_handle = 0;

	mission_complete_screen_handle = object_handle;
	if (mission_complete_screen_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(mission_complete_screen_handle, &mission_complete_screen, &ignored, &ignored_2);
		mission_complete_screen_2 = mission_complete_screen;
	}
	else
		mission_complete_screen_2 = GameObjectLastObject;
	if (mission_complete_screen_2 == 0u)
		return 0u;
	ScreenClearViewport(Screen_camera(mission_complete_screen_2), 1u, 0xFF000000u, 1u, 0x3F800000u, &ignored_3, &ignored_2);
	ScreenFrameUpdate(Screen_camera(mission_complete_screen_2));
	ScreenUpdate(Screen_camera(mission_complete_screen_2), &ignored_3, &ignored);
	LightingRenderStatesReset(Screen_camera(mission_complete_screen_2), &ignored_3, &ignored);
	GameObjectSendMessage(0x32CAu, 0u, mission_complete_screen_handle, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2);
	GameObjectSendMessage(0x32CBu, 0u, mission_complete_screen_handle, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow(&ignored_3, &ignored_2);
	SoundUpdate(&ignored_3, &ignored_2);
	return 1u;
}

/* Whether A or Start has been pressed on the chapter's loading screen. */
uint32_t ChapterLoadingScreenIsConfirmed(uint32_t object_handle)
{
	uint32_t chapter_loading_screen = 0, chapter_loading_screen_handle = 0, ignored = 0, ignored_2 = 0;

	chapter_loading_screen_handle = object_handle;
	if (chapter_loading_screen_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(chapter_loading_screen_handle, &chapter_loading_screen, &ignored, &ignored_2);
		return ChapterLoadingScreen_confirmed(chapter_loading_screen);
	}
	return ChapterLoadingScreen_confirmed(GameObjectLastObject);
}

/* Shows or hides one of the Veritechs the menu level displays, by its number in VeritechEntityNames,
   with its collision and its armour pack. */
void MenuVeritechSetVisible(uint32_t selected, uint32_t index, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t carried_object = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	eax = NodeFindByName(VeritechEntityNames(index));
	esi = eax;
	if (esi != 0u)
	{
		*p_ebp = NodeSetVisible(*p_ebp, esi, selected);
		NodeSetCollidable(esi, selected, &eax, p_ebp);
		if (index != 5u)
		{
			PlayerStandInEntityNodeGetObject(esi, &carried_object, &ignored);
			t1 = ((int32_t)carried_object >> 11) & 0x7Fu;
			eax = t1;
			if (t1 != 0u && ((int32_t)eax <= 0x19 || (int32_t)eax > 0x1D))
			{
				*p_eax = eax;
				return;
			}
			PlayerStandInEntityNodeGetObject(esi, &carried_object, &ignored);
			if (carried_object != GameObjectLastHandle)
			{
				PlayerStandInEntityNodeGetObject(esi, &carried_object, &ignored);
				GameObjectFromHandle(carried_object, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x2A4u);
			if (eax != 0u)
				eax = ArmourPackWeaponSetVisible(eax, selected);
		}
	}
	*p_eax = eax;
}

/* Tells a node and all its descendants that they were moved (message 0x2AF9). */
void NodeSendMovedToSubtree(uint32_t sender_handle, uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t ignored = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, node_handle_3 = 0;
	uint32_t sender_handle_2 = 0;

	sender_handle_2 = sender_handle;
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &node, &ignored, p_edx);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	GameObjectSendMessage(0x2AF9u, sender_handle_2, node_handle, 0u, 0u, 0u, p_eax, &ignored, p_edx);
	if (node_2 != 0u)
	{
		node_handle_3 = Node_first_child(node_2);
		if (node_handle_3 == 0u)
		{
			return;
		}
		do
		{
			if (node_handle_3 != GameObjectLastHandle)
			{
				GameObjectFromHandle(node_handle_3, &node, &ignored, p_edx);
				node_3 = node;
			}
			else
				node_3 = GameObjectLastObject;
			NodeSendMovedToSubtree(node_handle, node_handle_3, p_eax, p_edx);
			node_handle_3 = Node_next_sibling(node_3);
		} while (node_handle_3 != 0u);
	}
}

typedef volatile struct
{
	float at_0[3];
	float at_C[2];
	float max_z;
	float at_18[3];
} NodeDrawFacingArrow_Locals;

/* Draws, for a node, an arrow out of the front face of a box: which way it faces. */
uint32_t NodeDrawFacingArrow(uint32_t object_handle, uint32_t bounds, uint32_t color)
{
	NodeDrawFacingArrow_Locals *local = NULL;
	uint32_t color_2 = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_box = 0, node = 0, node_handle = 0, position = 0, rotation = 0;
	float stack_1FFFF8 = 0, stack = 0;
	float max_z = 0, max_z_2 = 0, min_x = 0, min_y = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (NodeDrawFacingArrow_Locals *)XBOX_PTR(frame);
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	level_box = bounds;
	max_z_2 = LevelBox_max_z(level_box);
	color_2 = color;
	position = node + 0x7Cu;
	local->at_18[0] = (float)x87_round((double)LevelBox_max_x(level_box) - (double)LevelBox_min_x(level_box));
	rotation = node + 0x88u;
	local->at_18[1] = (float)x87_round((double)LevelBox_max_y(level_box) - (double)LevelBox_min_y(level_box));
	f0 = x87_round((double)LevelBox_max_z(level_box) - (double)LevelBox_min_z(level_box));
	local->max_z = max_z_2;
	local->at_18[2] = (float)f0;
	f0 = x87_round((double)local->at_18[0] * 0.5);
	stack_1FFFF8 = (float)f0;
	f0 = x87_round(f0 + (double)LevelBox_min_x(level_box));
	local->at_C[0] = (float)f0;
	f1 = x87_round((double)local->at_18[1] * 0.5);
	stack = (float)f1;
	f1 = x87_round(f1 + (double)LevelBox_min_y(level_box));
	local->at_C[1] = (float)f1;
	t1 = f1;
	local->at_0[0] = (float)f0;
	local->at_0[1] = (float)t1;
	local->at_0[2] = (float)x87_round((double)local->at_18[2] + (double)LevelBox_max_z(level_box));
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &ignored_3, &ignored);
	max_z = LevelBox_max_z(level_box);
	local->at_C[0] = (float)x87_round((double)local->at_18[0] + (double)LevelBox_min_x(level_box));
	f0 = x87_round(stack + (double)LevelBox_min_y(level_box));
	local->max_z = max_z;
	local->at_C[1] = (float)f0;
	local->at_0[0] = (float)x87_round(stack_1FFFF8 + (double)LevelBox_min_x(level_box));
	local->at_0[1] = (float)f0;
	local->at_0[2] = (float)x87_round((double)local->at_18[2] + (double)LevelBox_max_z(level_box));
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &ignored_3, &ignored);
	f0 = x87_round(stack + (double)LevelBox_min_y(level_box));
	max_z = LevelBox_max_z(level_box);
	local->at_C[0] = LevelBox_min_x(level_box);
	local->at_C[1] = (float)f0;
	local->at_0[0] = (float)x87_round(stack_1FFFF8 + (double)LevelBox_min_x(level_box));
	local->max_z = max_z;
	local->at_0[1] = (float)f0;
	local->at_0[2] = (float)x87_round((double)local->at_18[2] + (double)LevelBox_max_z(level_box));
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &ignored_3, &ignored);
	max_z = LevelBox_max_z(level_box);
	f0 = x87_round(stack + (double)LevelBox_min_y(level_box));
	min_x = LevelBox_min_x(level_box);
	local->at_C[1] = (float)f0;
	f1 = x87_round((double)local->at_18[0] + (double)LevelBox_min_x(level_box));
	local->at_C[0] = min_x;
	local->at_0[0] = (float)f1;
	local->max_z = max_z;
	local->at_0[2] = max_z;
	local->at_0[1] = (float)f0;
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &ignored_3, &ignored);
	f0 = x87_round(stack_1FFFF8 + (double)LevelBox_min_x(level_box));
	max_z = LevelBox_max_z(level_box);
	local->at_C[0] = (float)f0;
	f1 = x87_round((double)local->at_18[1] + (double)LevelBox_min_y(level_box));
	local->max_z = max_z;
	local->at_C[1] = (float)f1;
	local->at_0[0] = (float)f0;
	local->at_0[1] = (float)x87_round(stack + (double)LevelBox_min_y(level_box));
	local->at_0[2] = (float)x87_round((double)local->at_18[2] + (double)LevelBox_max_z(level_box));
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &ignored_3, &ignored);
	f0 = x87_round(stack_1FFFF8 + (double)LevelBox_min_x(level_box));
	max_z = LevelBox_max_z(level_box);
	local->at_C[1] = LevelBox_min_y(level_box);
	local->max_z = max_z;
	local->at_C[0] = (float)f0;
	local->at_0[0] = (float)f0;
	local->at_0[1] = (float)x87_round(stack + (double)LevelBox_min_y(level_box));
	local->at_0[2] = (float)x87_round((double)local->at_18[2] + (double)LevelBox_max_z(level_box));
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &ignored_3, &ignored);
	f0 = x87_round(stack_1FFFF8 + (double)LevelBox_min_x(level_box));
	max_z = LevelBox_max_z(level_box);
	min_y = LevelBox_min_y(level_box);
	local->at_C[0] = (float)f0;
	local->at_0[0] = (float)f0;
	f0 = x87_round((double)local->at_18[1] + (double)LevelBox_min_y(level_box));
	local->at_C[1] = min_y;
	local->at_0[1] = (float)f0;
	local->max_z = max_z;
	local->at_0[2] = max_z;
	LineVerticesDrawTransformed(frame + 0xCu, frame, color_2, rotation, position, &eax, &ignored);
	g_esp = g_esp + 0x24u;
	return eax;
}

typedef volatile struct
{
	float at_0[6];
} IndexedLineListDrawScaled_Locals;

/* Draws a red box at a place, its size the factor given times the draw message's marker size. */
uint32_t IndexedLineListDrawScaled(uint32_t object, uint32_t box, uint32_t color, uint32_t percent)
{
	IndexedLineListDrawScaled_Locals *local = NULL;
	uint32_t ecx = 0, frame = 0, ignored = 0, rotation = 0, translation = 0;
	double f0 = 0, f1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (IndexedLineListDrawScaled_Locals *)XBOX_PTR(frame);
	translation = color;
	f0 = x87_round(x87_round(x87_float(percent) * FLOAT_AT(object + 0x10u)) * 0.01f);
	rotation = box;
	f1 = -f0;
	local->at_0[0] = (float)f1;
	local->at_0[1] = (float)f1;
	local->at_0[2] = (float)f1;
	local->at_0[3] = (float)f0;
	local->at_0[4] = (float)f0;
	local->at_0[5] = (float)f0;
	IndexedLineListDrawTransformed(frame, 0xFFFF0000u, rotation, translation, &ignored, &ecx);
	g_esp = g_esp + 0x18u;
	return ecx;
}

/* Passes a node's draw (message 11000) on to each of its children. */
void GameObjectSendMessageToChildren(uint32_t object_handle, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t data_2 = 0, edi = 0, esi = 0, ignored = 0, object = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, p_eax, p_ecx, &ignored);
	else
		*p_eax = GameObjectLastObject;
	if (*p_eax != 0u)
	{
		esi = MEM32(*p_eax + 0xBCu);
		if (esi == 0u)
		{
			return;
		}
		data_2 = data;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, p_ecx, &ignored);
				edi = object;
			}
			else
				edi = GameObjectLastObject;
			GameObjectSendMessage(0x2AF8u, object_handle_2, esi, data_2, 0x14u, 0u, p_eax, p_ecx, &ignored);
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
}

/* A node's name (the object starts with it), for the labels and for what copies it. */
uint32_t NodeGetName(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, node_handle = 0, object = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &object, &ignored, &ignored_2);
		return object;
	}
	return GameObjectLastObject;
}

/* A node's name and its handle's index as a text, for the actions' status lines; 0 with no node. */
void NodeFormatNameAndIndex(uint32_t object_handle, uint32_t *p_node_text, uint32_t *p_edx)
{
	uint32_t ignored = 0, node = 0, node_handle = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, p_edx);
	else
		node = GameObjectLastObject;
	if (node == 0u)
	{
		*p_node_text = 0u;
		return;
	}
	g_edx = *p_edx;
	x86_call(vcFormat_entry, 0x000382B4u, 3, HandleTextFormat_VA, node, node_handle & 0x7FFu);
	*p_node_text = g_eax;
	*p_edx = g_edx;
}

/* Gives a node a name (Node.name, 64 characters). */
uint32_t NodeSetName(uint32_t edx, uint32_t object_handle, uint32_t text)
{
	uint32_t ignored = 0, node = 0, node_handle = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &edx);
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		g_edx = edx;
		x86_call(crt_strncpy, 0x000382EDu, 3, node, text, 0x40u);
		edx = g_edx;
	}
	return edx;
}

/* Sets and clears bits of a node's flags. */
void NodeChangeFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	if (node_2 == 0u)
		return;
	Node_flags(node_2) = (Node_flags(node_2) | set_flags) & ~clear_flags;
}

typedef volatile struct
{
	uint32_t object_handle;
	uint32_t at_4;
} GameObjectSendSetOrToggleState_Locals;

/* Tells an object to be on, off or the other (message 0x2AFA with the state given). */
uint32_t GameObjectSendSetOrToggleState(uint32_t object_handle, uint32_t state)
{
	GameObjectSendSetOrToggleState_Locals *local = NULL;
	uint32_t answered = 0, frame = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (GameObjectSendSetOrToggleState_Locals *)XBOX_PTR(frame);
	local->object_handle = object_handle;
	local->at_4 = state;
	object_handle_2 = local->object_handle;
	local->at_4 = local->at_4;
	GameObjectSendMessage(0x2AFAu, 0u, object_handle_2, frame + 4u, 4u, 0u, &answered, &ignored, &ignored_2);
	g_esp = g_esp + 8u;
	return answered;
}

/* Hands back a node's rotation_angles and position. */
void NodeGetPlacement(uint32_t object_handle, uint32_t angles, uint32_t position)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, vector3 = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		vector3 = angles;
		Vector3_x(vector3) = Node_rotation_angles(node)[0];
		Vector3_y(vector3) = Node_rotation_angles(node)[1];
		Vector3_z(vector3) = Node_rotation_angles(node)[2];
		vector3 = position;
		Vector3_x(vector3) = Node_position(node)[0];
		Vector3_y(vector3) = Node_position(node)[1];
		Vector3_z(vector3) = Node_position(node)[2];
	}
}

/* NodeSendMovedToSubtree with no sender. */
uint32_t NodeSendMoved(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	NodeSendMovedToSubtree(0u, object_handle_2, &eax, &ignored);
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	float at_24[3];
} NodeGetObjectPosition_Locals;

/* Writes where what a node stands for is: a stand-in's, model's or scene object's transform, or a spawn
   group's point; LevelBoundsMax when it has no place. */
void NodeGetObjectPosition(uint32_t object_handle, uint32_t position, uint32_t point)
{
	NodeGetObjectPosition_Locals *local = NULL;
	uint32_t answered = 0, carried_object = 0, carried_object_2 = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack = 0, receiver = 0;
	uint32_t jump_target = 0;
	float x = 0, y = 0, y_2 = 0, y_3 = 0, z = 0, z_2 = 0, z_3 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (NodeGetObjectPosition_Locals *)XBOX_PTR(frame);
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	vector3_2 = position;
	if (vector3_2 == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	x86_rep_stos32(frame, 0u, 0xCu);
	eax = (((int32_t)node_handle >> 11) & 0x7Fu) - 1u;
	if (eax > 0xEu)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	jump_target = MEM32(MEM8(eax + 0x38588u) * 4u + 0x38578u);
	switch (jump_target)
	{
	case 0x038474u:
		PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
		carried_object_2 = carried_object;
		if (carried_object_2 != GameObjectLastHandle)
			GameObjectFromHandle(carried_object_2, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			Vector3_x(vector3_2) = LevelBoundsMax(0);
			Vector3_y(vector3_2) = LevelBoundsMax(1);
			Vector3_z(vector3_2) = LevelBoundsMax(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		stack = frame;
		receiver = carried_object_2;
		GameObjectSendMessage(0xF003u, 0u, receiver, stack, 0x30u, 0u, &answered, &ignored, &ignored_2);
		if (answered == 0u)
		{
			Vector3_x(vector3_2) = LevelBoundsMax(0);
			Vector3_y(vector3_2) = LevelBoundsMax(1);
			Vector3_z(vector3_2) = LevelBoundsMax(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		y_2 = local->at_24[1];
		z_3 = local->at_24[2];
		Vector3_x(vector3_2) = local->at_24[0];
		Vector3_y(vector3_2) = y_2;
		Vector3_z(vector3_2) = z_3;
		g_esp = g_esp + 0x30u;
		return;
	case 0x0384AAu:
		vector3 = point;
		if (vector3 == 0u)
		{
			g_esp = g_esp + 0x30u;
			return;
		}
		x = Vector3_x(vector3);
		y_3 = Vector3_y(vector3);
		z = Vector3_z(vector3);
		local->at_24[0] = x;
		local->at_24[1] = y_3;
		local->at_24[2] = z;
		GameObjectSendMessage(0xF003u, 0u, node_handle, frame, 0x30u, 0u, &answered, &ignored, &ignored_2);
		if (answered == 0u)
		{
			Vector3_x(vector3_2) = LevelBoundsMax(0);
			Vector3_y(vector3_2) = LevelBoundsMax(1);
			Vector3_z(vector3_2) = LevelBoundsMax(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		y = local->at_24[1];
		z_2 = local->at_24[2];
		Vector3_x(vector3_2) = local->at_24[0];
		Vector3_y(vector3_2) = y;
		Vector3_z(vector3_2) = z_2;
		g_esp = g_esp + 0x30u;
		return;
	case 0x038520u:
		stack = frame;
		receiver = node_handle;
		GameObjectSendMessage(0xF003u, 0u, receiver, stack, 0x30u, 0u, &answered, &ignored, &ignored_2);
		if (answered == 0u)
		{
			Vector3_x(vector3_2) = LevelBoundsMax(0);
			Vector3_y(vector3_2) = LevelBoundsMax(1);
			Vector3_z(vector3_2) = LevelBoundsMax(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		y_2 = local->at_24[1];
		z_3 = local->at_24[2];
		Vector3_x(vector3_2) = local->at_24[0];
		Vector3_y(vector3_2) = y_2;
		Vector3_z(vector3_2) = z_3;
		g_esp = g_esp + 0x30u;
		return;
	case 0x03856Fu:
		g_esp = g_esp + 0x30u;
		return;
	}
}

/* Destroys all the nodes under a node. */
uint32_t GameObjectDestroyChildren(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		node = eax;
	}
	else
		node = GameObjectLastObject;
	if (node == 0u)
		return eax;
	for (;;)
	{
		eax = Node_first_child(node);
		if (eax == 0u)
			break;
		GameObjectDestroy(eax, &ignored_3, &ignored, &ignored_2);
	}
	return eax;
}

/* Hangs a node under another, after its last child. */
uint32_t GameObjectAttachChild(uint32_t edx, uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ignored = 0, next_sibling = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, node_handle_3 = 0, node_handle_4 = 0, node_handle_5 = 0;
	uint32_t parent_handle_2 = 0;

	parent_handle_2 = parent_handle;
	node_handle = parent_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &node, &ignored, &edx);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	node_handle_4 = child_handle;
	if (node_handle_4 != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle_4, &node, &ignored, &edx);
		node_3 = node;
	}
	else
		node_3 = GameObjectLastObject;
	node_handle_5 = Node_first_child(node_2);
	eax = 0u;
	if (node_handle_5 == 0u)
	{
		Node_first_child(node_2) = node_handle_4;
		Node_previous_sibling(node_3) = eax;
		Node_next_sibling(node_3) = eax;
		Node_parent(node_3) = parent_handle_2;
		return edx;
	}
	if (node_handle_5 == node_handle_4)
	{
		node_handle_3 = parent_handle_2;
		Node_parent(node_3) = node_handle_3;
		return node_handle_3;
	}
	for (;;)
	{
		if (node_handle_5 != GameObjectLastHandle)
			GameObjectFromHandle(node_handle_5, &node, &ignored, &edx);
		else
			node = GameObjectLastObject;
		next_sibling = Node_next_sibling(node);
		if (next_sibling == 0u)
			break;
		node_handle_5 = next_sibling;
	}
	Node_next_sibling(node) = node_handle_4;
	Node_previous_sibling(node_3) = node_handle_5;
	Node_next_sibling(node_3) = 0u;
	Node_parent(node_3) = parent_handle_2;
	return edx;
}

/* The node itself or its nearest ancestor of a node type; 0 for none. */
uint32_t NodeFindSelfOrAncestorOfType(uint32_t object_handle, uint32_t type)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, type_2 = 0;

	node_handle = object_handle;
	type_2 = type;
	do
	{
		if (node_handle != GameObjectLastHandle)
			GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		else
			node = GameObjectLastObject;
		if ((((int32_t)node_handle >> 11) & 0x7Fu) == type_2)
			return node_handle;
		node_handle = Node_parent(node);
	} while (node_handle != 0u);
	return 0u;
}

/* The first node of any type with a name, whatever its case; 0 for none. */
uint32_t NodeFindByName(uint32_t name)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, game_object_family = 0, i = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, name_2 = 0;

	name_2 = name;
	game_object_family = GameObjectFamilies(11);
	stack = 0u;
	if (GameObjectFamily_type_count(game_object_family) <= 0)
		return 0u;
	stack_8 = 0x10u;
	for (;;)
	{
		edi = MEM32(stack_8 + game_object_family);
		if (edi != 0u)
		{
			ebp = MEM32(edi + 0x28u);
			i = 0u;
			if ((int32_t)ebp > 0)
			{
				do
				{
					esi = MEM32((MEM32(edi) + 0x1Cu) * i + MEM32(edi + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
							GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
						else
							eax = GameObjectLastObject;
						eax = x86_call(crt_stricmp, 0x000388DFu, 2, name_2, eax);
						if (eax == 0u)
							return esi;
					}
					i++;
				} while ((int32_t)i < (int32_t)ebp);
				game_object_family = GameObjectFamilies(11);
			}
		}
		ecx = stack + 1u;
		stack = ecx;
		stack_8 = stack_8 + 4u;
		if (GameObjectFamily_type_count(game_object_family) <= (int32_t)ecx)
			return 0u;
	}
}

typedef volatile struct
{
	uint32_t at_0;
} NodeGetSceneObject_Locals;

/* What a node puts in the world, asked with message 0xF006; 0 when it does not answer. */
void NodeGetSceneObject(uint32_t object_handle, uint32_t *p_scene_object, uint32_t *p_ecx)
{
	NodeGetSceneObject_Locals *local = NULL;
	uint32_t ecx = *p_ecx;
	uint32_t carry = 0;
	uint32_t eax = 0, ecx_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, receiver = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (NodeGetSceneObject_Locals *)XBOX_PTR(frame);
	local->at_0 = ecx;
	receiver = object_handle;
	local->at_0 = 0u;
	GameObjectSendMessage(0xF006u, 0u, receiver, frame, 4u, local->at_0, &eax, &ignored, &ignored_2);
	ecx_2 = local->at_0;
	carry = eax != 0u;
	eax = 0u - eax;
	eax = (eax - eax - carry) & ecx_2;
	g_esp = g_esp + 4u;
	*p_scene_object = eax;
	*p_ecx = ecx_2;
}

/* Shows or hides what a node and its descendants put in the world (flags 0x14 of their scene objects): a
   stand-in's, an MSO's or a scene object node's, a ModelNode's, a SpawnGroupNode's members', a
   CiviliansNode's. */
uint32_t NodeSetVisible(uint32_t ebp, uint32_t root_handle, uint32_t visible)
{
	uint32_t zero = 0, carry = 0;
	uint32_t alive = 0, carried_object = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, object = 0, scene_object = 0, visible_2 = 0;
	uint32_t saved_ebp = 0, node_2 = 0;
	uint32_t jump_target = 0;

	node_handle = root_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	node_2 = node;
	if (node == 0u)
		return ebp;
	ecx = ((int32_t)node_handle >> 11) & 0x7Fu;
	eax = ecx - 1u;
	visible_2 = visible;
	if (eax <= 0x17u)
	{
		saved_ebp = ebp;
		jump_target = MEM32(MEM8(eax + 0x38B74u) * 4u + 0x38B5Cu);
		switch (jump_target)
		{
		case 0x0389AFu:
			ModelNodeSetVisible(node_handle, visible_2);
			break;
		case 0x0389BBu:
			NodeGetSceneObject(node_handle, &scene_object, &ecx);
			ebx = scene_object;
			if (ebx != 0u)
			{
				ecx = visible_2;
				carry = ecx != 0u;
				ecx = 0u - ecx;
				zero = visible_2 == 0u;
				vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
			}
			break;
		case 0x0389E9u:
			break;
		case 0x038A17u:
			PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ecx);
			ebp_2 = ((int32_t)carried_object >> 18) & 0x1Fu;
			NodeGetSceneObject(node_handle, &scene_object, &ecx);
			ebx = scene_object;
			if (ebp_2 != 5u)
			{
				if (ebp_2 != 2u)
				{
					if (ebx != 0u)
					{
						ecx = visible_2;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = visible_2 == 0u;
						vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
					}
				}
				else
				{
					PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
					ObjectHandleIsAlive(carried_object, &alive, &ignored, &ignored_2);
					if (alive != 0u)
					{
						if (ebx != 0u)
						{
							ecx = visible_2;
							carry = ecx != 0u;
							ecx = 0u - ecx;
							zero = visible_2 == 0u;
							vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
						}
					}
				}
			}
			else
			{
				PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
				if ((carried_object & 0x3F800u) != 0x800u)
				{
					if (ebx != 0u)
					{
						ecx = visible_2;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = visible_2 == 0u;
						vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
					}
				}
				else
				{
					PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
					if (carried_object != GameObjectLastHandle)
					{
						PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
						GameObjectFromHandle(carried_object, &object, &ignored, &ignored_2);
						esi = object;
					}
					else
						esi = GameObjectLastObject;
					eax = MEM32(esi + 0x88u);
					if (eax != 0u)
					{
						ecx = visible_2;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = visible_2 == 0u;
						vcSceneObjectChangeFlags(eax, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
					}
					ebx = MEM32(esi + 0xCCu);
					if (ebx != 0u)
					{
						eax = visible_2;
						carry = eax != 0u;
						eax = 0u - eax;
						zero = visible_2 == 0u;
						vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (eax - eax - carry) & 0x14u);
						if (ebx != 0u)
						{
							ecx = visible_2;
							carry = ecx != 0u;
							ecx = 0u - ecx;
							zero = visible_2 == 0u;
							vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
						}
					}
				}
			}
			break;
		case 0x038AFEu:
			edx = visible_2;
			carry = edx != 0u;
			edx = 0u - edx;
			zero = visible_2 == 0u;
			SpawnGroupNodeChangeMembersFlags(node_handle, ((zero == 0u) - 1u) & 0x14u, (edx - edx - carry) & 0x14u);
			break;
		case 0x038B1Fu:
			CiviliansNodeSetVisible(node_handle, visible_2);
			break;
		}
		ebp = saved_ebp;
	}
	esi = MEM32(node_2 + 0xBCu);
	if (esi == 0u)
		return ebp;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
			ebx = object;
		}
		else
			ebx = GameObjectLastObject;
		if (ebx == 0u)
			break;
		ebp = NodeSetVisible(ebp, esi, visible_2);
		esi = MEM32(ebx + 0xC0u);
	} while (esi != 0u);
	return ebp;
}

/* Turns collision on or off (flag 0x10 of the scene objects) for what a node and its descendants put in
   the world. */
void NodeSetCollidable(uint32_t root_handle, uint32_t collidable, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t zero = 0, carry = 0;
	uint32_t carried_object = 0, collidable_2 = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, node_handle = 0;
	uint32_t saved_ebp = 0, saved_eax = 0;
	uint32_t jump_target = 0;

	node_handle = root_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	if (eax == 0u)
	{
		*p_eax = eax;
		return;
	}
	ecx = ((int32_t)node_handle >> 11) & 0x7Fu;
	collidable_2 = collidable;
	eax = ecx - 1u;
	if (eax <= 0xEu)
	{
		saved_ebp = *p_ebp;
		jump_target = MEM32(MEM8(eax + 0x38CD0u) * 4u + 0x38CBCu);
		switch (jump_target)
		{
		case 0x038BDFu:
			eax = ModelNodeSetCollidable(node_handle, collidable_2);
			break;
		case 0x038BEBu:
			NodeGetSceneObject(node_handle, &eax, &ecx);
			ebp = eax;
			if (ebp != 0u)
			{
				edx = collidable_2;
				carry = edx != 0u;
				edx = 0u - edx;
				zero = collidable_2 == 0u;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, ebp, ((zero == 0u) - 1u) & 0x10u, (edx - edx - carry) & 0x10u);
				eax = g_eax;
			}
			break;
		case 0x038C19u:
			break;
		case 0x038C40u:
			PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ecx);
			edi = ((int32_t)carried_object >> 18) & 0x1Fu;
			NodeGetSceneObject(node_handle, &eax, &ecx);
			ebp = eax;
			if (edi != 2u)
			{
				if (ebp != 0u)
				{
					edx = collidable_2;
					carry = edx != 0u;
					edx = 0u - edx;
					zero = collidable_2 == 0u;
					x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, ebp, ((zero == 0u) - 1u) & 0x10u, (edx - edx - carry) & 0x10u);
					eax = g_eax;
				}
			}
			else
			{
				PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
				ObjectHandleIsAlive(carried_object, &eax, &ignored, &ignored_2);
				if (eax != 0u)
				{
					if (ebp != 0u)
					{
						edx = collidable_2;
						carry = edx != 0u;
						edx = 0u - edx;
						zero = collidable_2 == 0u;
						x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, ebp, ((zero == 0u) - 1u) & 0x10u, (edx - edx - carry) & 0x10u);
						eax = g_eax;
					}
				}
			}
			break;
		case 0x038C73u:
			eax = collidable_2;
			carry = eax != 0u;
			eax = 0u - eax;
			zero = collidable_2 == 0u;
			eax = SpawnGroupNodeChangeMembersFlags(node_handle, ((zero == 0u) - 1u) & 0x10u, (eax - eax - carry) & 0x10u);
			break;
		}
		*p_ebp = saved_ebp;
	}
	esi = MEM32(saved_eax + 0xBCu);
	if (esi == 0u)
	{
		*p_eax = eax;
		return;
	}
	do
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if (edi == 0u)
			break;
		NodeSetCollidable(esi, collidable_2, &eax, p_ebp);
		esi = MEM32(edi + 0xC0u);
	} while (esi != 0u);
	*p_eax = eax;
}

/* Recomputes a node's matrix and position after a turn and a move are given to it, from the nearest
   ancestor that is a frame (flags 0x1000000), then the same for its descendants, but those with flags
   0x2001000; a HelperNode's child takes the frame's own place. */
void GameObjectUpdateHierarchyTransforms(uint32_t parent_handle, uint32_t object_handle, uint32_t angle_delta, uint32_t position_delta, uint32_t *p_eax, uint32_t *p_edx)
{
	bool L_038F2E = false, L_038F67 = false;
	uint32_t eax = 0, ebx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, node_handle_3 = 0, node_handle_4 = 0, parent = 0, parent_2 = 0, position = 0, position_2 = 0, position_3 = 0, position_4 = 0, rotation = 0, rotation_3 = 0, vector3 = 0, vector3_2 = 0, vector3_5 = 0;
	uint32_t position_delta_2 = 0, angle_delta_2 = 0, object_handle_2 = 0, parent_handle_2 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	parent_handle_2 = parent_handle;
	object_handle_2 = object_handle;
	angle_delta_2 = angle_delta;
	position_delta_2 = position_delta;
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	parent = Node_parent(node_2);
	if (parent != GameObjectLastHandle)
	{
		GameObjectFromHandle(parent, &node, &ignored, &ignored_2);
		node_3 = node;
	}
	else
		node_3 = GameObjectLastObject;
	if (node_3 != 0u)
	{
		do
		{
			if ((Node_flags(node_3) & 0x1000000u) != 0u)
				break;
			parent_2 = Node_parent(node_3);
			if (parent_2 != GameObjectLastHandle)
			{
				GameObjectFromHandle(parent_2, &node, &ignored, &ignored_2);
				node_3 = node;
			}
			else
				node_3 = GameObjectLastObject;
		} while (node_3 != 0u);
	}
	node_handle_3 = parent_handle_2;
	if (node_handle_3 == 0u || node_3 == 0u)
	{
		eax = node_2 + 0xACu;
		ebx = eax;
		vector3 = angle_delta;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
	}
	if (node_handle_3 == 0u)
	{
		if (node_3 == 0u)
		{
			rotation_3 = node_2 + 0x88u;
			MatrixSetEulerAngles(rotation_3, Node_rotation_angles_BITS(node_2)[0], Node_rotation_angles_BITS(node_2)[1], Node_rotation_angles_BITS(node_2)[2]);
		}
		else
		{
			MatrixSetEulerAngles(frame + 0x30u, Node_rotation_angles_BITS(node_2)[0], Node_rotation_angles_BITS(node_2)[1], Node_rotation_angles_BITS(node_2)[2]);
			Matrix3x3Multiply(frame + 0xCu, frame + 0x30u, node_2 + 0x58u);
			rotation_3 = node_2 + 0x88u;
			Matrix3x3Multiply(rotation_3, node_3 + 0x88u, frame + 0xCu);
		}
	}
	else if (node_3 == 0u)
	{
		rotation_3 = node_2 + 0x88u;
		MatrixSetEulerAngles(rotation_3, Node_rotation_angles_BITS(node_2)[0], Node_rotation_angles_BITS(node_2)[1], Node_rotation_angles_BITS(node_2)[2]);
	}
	else
	{
		MatrixSetEulerAngles(frame + 0x30u, Node_rotation_angles_BITS(node_2)[0], Node_rotation_angles_BITS(node_2)[1], Node_rotation_angles_BITS(node_2)[2]);
		Matrix3x3Multiply(frame + 0xCu, frame + 0x30u, node_2 + 0x58u);
		rotation = node_3 + 0x88u;
		rotation_3 = node_2 + 0x88u;
		Matrix3x3Multiply(rotation_3, rotation, frame + 0xCu);
		vcTransformPoint(node_2 + 0x7Cu, rotation, node_2 + 0x4Cu, node_3 + 0x7Cu);
	}
	eax = Node_flags(node_2);
	edx = 0u;
	if ((eax & 0x1000000u) != 0u)
	{
		if (parent_handle_2 != edx)
		{
			L_038F67 = node_3 != edx;
			if (!L_038F67)
				L_038F2E = true;
		}
		else
		{
			L_038F2E = node_3 == edx;
			if (!L_038F2E)
			{
				position_3 = node_2 + 0x7Cu;
				position_4 = position_3;
				vector3 = position_delta_2;
				position = position_3;
				f1 = x87_round(FLOAT_AT(position_4 + 4u) + (double)Vector3_y(vector3));
				t2 = x87_round(FLOAT_AT(position_4 + 8u) + (double)Vector3_z(vector3));
				MEMF(position) = (float)x87_round(FLOAT_AT(position_4) + (double)Vector3_x(vector3));
				MEMF(position + 4u) = (float)f1;
				MEMF(position + 8u) = (float)t2;
				position_4 = position_3;
				position_2 = node_3 + 0x7Cu;
				eax = frame;
				f1 = x87_round(FLOAT_AT(position_4 + 4u) - FLOAT_AT(position_2 + 4u));
				t3 = x87_round(FLOAT_AT(position_4 + 8u) - FLOAT_AT(position_2 + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(position_4) - FLOAT_AT(position_2));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t3;
				Matrix3x3MultiplyVectorTransposed(node_2 + 0x4Cu, node_3 + 0x88u, frame, &eax, &ignored);
				edx = 0u;
			}
		}
		if (!L_038F67)
		{
			if (L_038F2E)
			{
				eax = node_2 + 0x7Cu;
				ebx = eax;
				vector3 = position_delta_2;
				f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
				t4 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t4;
			}
		}
	}
	if (L_038F67 || node_3 != edx)
	{
		eax = Node_parent(node_2) & 0x3F800u;
		if (eax == 0x2000u)
		{
			MEMF(rotation_3) = Node_rotation(node_3)[0];
			Node_rotation(node_2)[1] = Node_rotation(node_3)[1];
			Node_rotation(node_2)[2] = Node_rotation(node_3)[2];
			Node_rotation(node_2)[3] = Node_rotation(node_3)[3];
			Node_rotation(node_2)[4] = Node_rotation(node_3)[4];
			Node_rotation(node_2)[5] = Node_rotation(node_3)[5];
			Node_rotation(node_2)[6] = Node_rotation(node_3)[6];
			Node_rotation(node_2)[7] = Node_rotation(node_3)[7];
			Node_rotation(node_2)[8] = Node_rotation(node_3)[8];
			Node_position(node_2)[0] = Node_position(node_3)[0];
			Node_position(node_2)[1] = Node_position(node_3)[1];
			Node_position(node_2)[2] = Node_position(node_3)[2];
			eax = 0x3F800000u;
			Node_rotation_in_parent(node_2)[0] = 1.0;
			Node_rotation_in_parent(node_2)[1] = 0.0f;
			Node_rotation_in_parent(node_2)[2] = 0.0f;
			Node_rotation_in_parent(node_2)[3] = 0.0f;
			Node_rotation_in_parent(node_2)[4] = 1.0;
			Node_rotation_in_parent(node_2)[5] = 0.0f;
			Node_rotation_in_parent(node_2)[6] = 0.0f;
			Node_rotation_in_parent(node_2)[7] = 0.0f;
			Node_rotation_in_parent(node_2)[8] = 1.0;
			Node_position_in_parent(node_2)[0] = 0.0f;
			Node_position_in_parent(node_2)[1] = 0.0f;
			Node_position_in_parent(node_2)[2] = 0.0f;
		}
	}
	node_handle_4 = Node_first_child(node_2);
	if (node_handle_4 == edx)
	{
		g_esp = g_esp + 0x54u;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	vector3_2 = position_delta_2;
	vector3_5 = angle_delta_2;
	do
	{
		if (node_handle_4 != GameObjectLastHandle)
		{
			GameObjectFromHandle(node_handle_4, &eax, &ignored, &ignored_2);
			node_3 = eax;
			edx = 0u;
		}
		else
			node_3 = GameObjectLastObject;
		if ((Node_flags(node_3) & 0x2001000u) == 0u)
		{
			GameObjectUpdateHierarchyTransforms(object_handle_2, node_handle_4, vector3_5, vector3_2, &eax, &ignored_2);
			edx = 0u;
		}
		node_handle_4 = Node_next_sibling(node_3);
	} while (node_handle_4 != edx);
	g_esp = g_esp + 0x54u;
	*p_eax = eax;
	*p_edx = edx;
}

/* The part of every Node's start: clears it, takes its name, position and rotation from the start
   record, rotation_in_parent identity, off, and attaches it to the parent the record names
   (GameObjectAttachChild). */
uint32_t NodeInitFromStart(uint32_t object_handle, uint32_t template)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, node_start = 0, parent = 0;

	node_handle = object_handle;
	if (node_handle == GameObjectLastHandle)
		node = GameObjectLastObject;
	else
	{
		GameObjectFromHandle(node_handle, &ignored, &ignored_2, &ignored_3);
		if (node_handle != GameObjectLastHandle)
		{
			GameObjectFromHandle(node_handle, &node_2, &ignored_2, &ignored_3);
			node = node_2;
		}
		else
			node = GameObjectLastObject;
	}
	node_start = template;
	ebx = 0u;
	if (node_start == 0u)
		return node;
	x86_rep_stos32(node, 0u, 0x34u);
	eax = node_start;
	edi = node - node_start;
	do
	{
		ecx = MEM8(eax);
		MEM8(edi + eax) = ecx;
		eax++;
	} while (ecx != ebx);
	Node_position(node)[0] = NodeStart_position(node_start)[0];
	Node_position(node)[1] = NodeStart_position(node_start)[1];
	Node_position(node)[2] = NodeStart_position(node_start)[2];
	Node_rotation(node)[0] = NodeStart_rotation(node_start)[0];
	Node_rotation(node)[1] = NodeStart_rotation(node_start)[1];
	Node_rotation(node)[2] = NodeStart_rotation(node_start)[2];
	Node_rotation(node)[3] = NodeStart_rotation(node_start)[3];
	Node_rotation(node)[4] = NodeStart_rotation(node_start)[4];
	Node_rotation(node)[5] = NodeStart_rotation(node_start)[5];
	Node_rotation(node)[6] = NodeStart_rotation(node_start)[6];
	Node_rotation(node)[7] = NodeStart_rotation(node_start)[7];
	Node_rotation(node)[8] = NodeStart_rotation(node_start)[8];
	Node_rotation_in_parent(node)[0] = 1.0;
	Node_rotation_in_parent(node)[1] = 0.0f;
	Node_rotation_in_parent(node)[2] = 0.0f;
	Node_rotation_in_parent(node)[3] = 0.0f;
	Node_rotation_in_parent(node)[4] = 1.0;
	Node_rotation_in_parent(node)[5] = 0.0f;
	Node_rotation_in_parent(node)[6] = 0.0f;
	Node_rotation_in_parent(node)[7] = 0.0f;
	Node_rotation_in_parent(node)[8] = 1.0;
	Node_flags(node) = 0x9008040u;
	Node_state(node) = 2;
	parent = NodeStart_parent(node_start);
	if (parent != ebx)
		node = GameObjectAttachChild(node, parent, node_handle);
	return node;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4[2];
	uint32_t at_C[8];
} NodeDrawCircle_Locals;

/* Draws a circle of a radius around a point, in the plane a matrix turns it to, in a colour: the
   editor's marks and ranges. */
void NodeDrawCircle(uint32_t object_handle, uint32_t center, uint32_t radius, uint32_t color, uint32_t matrix, uint32_t *p_eax, uint32_t *p_ecx)
{
	NodeDrawCircle_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, vector3 = 0;
	uint32_t center_2 = 0;
	uint32_t t1 = 0, t11 = 0, t12 = 0;
	double f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x1A0u;
	frame = g_esp;
	local = (NodeDrawCircle_Locals *)XBOX_PTR(frame);
	center_2 = center;
	node_handle = object_handle;
	t1 = GameObjectLastHandle;
	local->at_0 = 0u;
	if (node_handle != t1)
		GameObjectFromHandle(node_handle, &ignored, &ignored_2, &ignored_3);
	local->at_C[0] = radius;
	local->at_C[1] = 0u;
	local->at_C[2] = 0u;
	MatrixGetPitchHeading(matrix, frame, frame + 4u);
	MatrixSetEulerAngles(frame + 0x50u, local->at_0, local->at_4[0], 0u);
	local->at_0 = 0x41700000u;
	MatrixSetEulerAngles(frame + 0x2Cu, 0x41700000u, 0u, 0u);
	local->at_C[4] = frame + 0xCu;
	local->at_C[7] = frame + 0x50u;
	local->at_C[5] = frame + 0x2Cu;
	local->at_C[3] = frame + 0xCu;
	edx = frame + 0x74u;
	esi = 0x18u;
	do
	{
		local->at_4[1] = edx;
		eax = local->at_4[1];
		ebx = local->at_C[5];
		ecx = local->at_C[4];
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		t3 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		ecx = MEM32(edx + 4u);
		local->at_C[0] = MEM32(edx);
		eax = MEM32(edx + 8u);
		local->at_C[1] = ecx;
		local->at_C[2] = eax;
		local->at_4[1] = edx;
		eax = local->at_4[1];
		ebx = local->at_C[7];
		ecx = local->at_C[3];
		t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		t7 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t8 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t9 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t9;
		local->at_C[6] = edx;
		local->at_4[1] = edx;
		ebx = local->at_C[6];
		vector3 = center_2;
		eax = local->at_4[1];
		f1 = x87_round(FLOAT_AT(ebx + 4u) + (double)Vector3_y(vector3));
		t10 = x87_round(FLOAT_AT(ebx + 8u) + (double)Vector3_z(vector3));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + (double)Vector3_x(vector3));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t10;
		edx += 0xCu;
		t11 = esi;
		esi = t11 - 1u;
	} while (t11 != 1u);
	edi = color - 0x1000000u;
	esi = frame + 0x80u;
	ebp = 0x17u;
	do
	{
		LineVerticesDrawTransformed(esi - 0xCu, esi, edi, 0u, 0u, &ignored, &ignored_2);
		esi += 0xCu;
		t12 = ebp;
		ebp = t12 - 1u;
	} while (t12 != 1u);
	LineVerticesDrawTransformed(frame + 0x188u, frame + 0x74u, edi, 0u, 0u, &eax, &ecx);
	g_esp = g_esp + 0x1A0u;
	*p_eax = eax;
	*p_ecx = ecx;
}

typedef volatile struct
{
	uint32_t at_0[3];
} GameObjectSetPlacement_Locals;

/* Turns a node by the angles given (added to rotation_angles) and moves it to the position given, if
   any, its descendants with it, and tells them they moved. */
uint32_t GameObjectSetPlacement(uint32_t placed_handle, uint32_t angle_delta, uint32_t position)
{
	GameObjectSetPlacement_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, position_2 = 0, vector3 = 0, vector3_2 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (GameObjectSetPlacement_Locals *)XBOX_PTR(frame);
	node_handle = placed_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node == 0u)
	{
		NodeSendMovedToSubtree(0u, node_handle, &eax, &ignored_2);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (position != 0u)
	{
		vector3 = position;
		position_2 = node + 0x7Cu;
		eax = frame;
		f1 = x87_round((double)Vector3_y(vector3) - FLOAT_AT(position_2 + 4u));
		t1 = x87_round((double)Vector3_z(vector3) - FLOAT_AT(position_2 + 8u));
		MEMF(eax) = (float)x87_round((double)Vector3_x(vector3) - FLOAT_AT(position_2));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
	}
	else
	{
		local->at_0[0] = 0u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0u;
	}
	vector3_2 = angle_delta;
	GameObjectUpdateHierarchyTransforms(0u, node_handle, vector3_2, frame, &ignored_3, &ignored_2);
	NodeSendMovedToSubtree(0u, node_handle, &eax, &ignored_2);
	g_esp = g_esp + 0xCu;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0[3];
} GameObjectMoveTo_Locals;

/* Moves a node to a position, its descendants with it, and tells them they moved. */
uint32_t GameObjectMoveTo(uint32_t edx, uint32_t moved_handle, uint32_t position)
{
	GameObjectMoveTo_Locals *local = NULL;
	uint32_t eax = 0, frame = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, position_2 = 0, vector3 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (GameObjectMoveTo_Locals *)XBOX_PTR(frame);
	eax = GameObjectLastHandle;
	node_handle = moved_handle;
	local->at_0[0] = 0u;
	local->at_0[1] = 0u;
	local->at_0[2] = 0u;
	if (node_handle != eax)
		GameObjectFromHandle(node_handle, &node, &ignored, &edx);
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		vector3 = position;
		position_2 = node + 0x7Cu;
		eax = frame + 0xCu;
		f1 = x87_round((double)Vector3_y(vector3) - FLOAT_AT(position_2 + 4u));
		t1 = x87_round((double)Vector3_z(vector3) - FLOAT_AT(position_2 + 8u));
		MEMF(eax) = (float)x87_round((double)Vector3_x(vector3) - FLOAT_AT(position_2));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		GameObjectUpdateHierarchyTransforms(0u, node_handle, frame, frame + 0xCu, &ignored_2, &edx);
		NodeSendMovedToSubtree(0u, node_handle, &ignored_2, &edx);
	}
	g_esp = g_esp + 0x18u;
	return edx;
}

/* Clears an action's done word (Action.done): CinemaNodeBegin and CinemaNodeEnd use it on a cinema
   event's action, so that it can run again. */
uint32_t GameObjectResetFlagWord(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		MEM32(object + 0x40u) = 0u;
		return object;
	}
	eax = GameObjectLastObject;
	MEM32(eax + 0x40u) = 0u;
	return eax;
}

/* Returns the vc object a node holds (the first word of its type's part), 0 when the handle resolves to
   nothing; no type is read. */
uint32_t NodeGetVcObject(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_handle = 0;

	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
	else
		node = GameObjectLastObject;
	if (node != 0u)
		return MEM32(node + 0xD0u);
	return node;
}

/* A position on a SplineNode's spline moved on by the node's speed and wrapped within its range. */
uint32_t GameObjectWrapOffsetInRange(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, position_max = 0, position_min = 0, spline_node = 0, spline_node_2 = 0, spline_node_handle = 0;

	spline_node_handle = object_handle;
	if (spline_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spline_node_handle, &spline_node, &ignored, &ignored_2);
		spline_node_2 = spline_node;
	}
	else
		spline_node_2 = GameObjectLastObject;
	eax = offset + SplineNode_position_step(spline_node_2);
	position_max = SplineNode_position_max(spline_node_2);
	if ((int32_t)position_max < (int32_t)eax)
		eax += SplineNode_position_min(spline_node_2) - position_max;
	position_min = SplineNode_position_min(spline_node_2);
	if ((int32_t)eax < (int32_t)position_min)
		eax += position_max - position_min;
	return eax;
}

typedef volatile struct
{
	uint8_t gap_0[48];
	uint32_t at_30[2];
} SplineNodeMovePoint_Locals;

/* A spline's control point was moved: writes the point's new place into the vcSpline, in the spline
   object's frame, its two handles going with it, and recomputes the bounds. */
void SplineNodeMovePoint(uint32_t object_handle, uint32_t target_handle, uint32_t point_index)
{
	SplineNodeMovePoint_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0, spline = 0, spline_node = 0, spline_node_2 = 0, spline_node_handle = 0, spline_object = 0, vc_class = 0, vc_spline = 0;
	uint32_t point_index_2 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	local = (SplineNodeMovePoint_Locals *)XBOX_PTR(frame);
	point_index_2 = point_index;
	spline_node_handle = object_handle;
	if (spline_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spline_node_handle, &spline_node, &ignored, &ignored_2);
		local->at_30[0] = spline_node;
		spline_node_2 = spline_node;
	}
	else
	{
		spline_node_2 = GameObjectLastObject;
		local->at_30[0] = spline_node_2;
	}
	point_node_handle = target_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		ebx = point_node;
	}
	else
		ebx = GameObjectLastObject;
	spline_object = SplineNode_spline_object(spline_node_2);
	ecx = vcObjectCacheHandle;
	if (spline_object != ecx && spline_object != 0u && (spline_object & ~0xFFFFFFu) == 0u)
	{
		ecx = spline_object;
		vc_class = vcClassByType(spline_object >> 16);
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((spline_object & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	spline = SplineNode_spline(spline_node_2);
	if (spline != ecx)
	{
		if (spline == 0u || (spline & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = spline;
			vc_spline = MEM32((spline & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(spline >> 16)));
			vcObjectCacheData = vc_spline;
			esi = vc_spline;
		}
	}
	else
		esi = vcObjectCacheData;
	vcSceneObjectGetTransform(SplineNode_spline_object(spline_node_2), frame + 0x38u, frame);
	if (esi == 0u)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	eax = point_index_2;
	if (eax != 0xFFFFFFFFu)
	{
		esi = eax * 0x2Cu + MEM32(esi + 0x28u);
		Matrix3x3Invert(frame + 0x5Cu, frame + 0x38u);
		local->at_30[1] = frame + 0x18u;
		ecx = frame;
		eax = local->at_30[1];
		ebx += 0x7Cu;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		edi = esi + 0xCu;
		ebx = edi;
		ecx = esi;
		eax = frame + 0xCu;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ebp = esi + 0x18u;
		ebx = ebp;
		ecx = esi;
		eax = frame + 0x24u;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		Matrix3x3MultiplyVector(esi, frame + 0x5Cu, frame + 0x18u);
		ebx = frame + 0xCu;
		ecx = esi;
		eax = edi;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		ebx = frame + 0x24u;
		ecx = esi;
		eax = ebp;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		spline_node_2 = local->at_30[0];
	}
	SplineComputeBounds(SplineNode_spline(spline_node_2));
	vcObjectMarkChanged(SplineNode_spline(spline_node_2));
	vcObjectMarkChanged(SplineNode_spline_object(spline_node_2));
	g_esp = g_esp + 0x80u;
}

/* Writes a moved handle marker back into its spline: the in or out handle of a control point, from where
   the PointNode now is, in the spline's own axes. */
void GameObjectTargetActionApplyTransform(uint32_t object_handle, uint32_t target_handle, uint32_t point_index, uint32_t which_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle_2 = 0, point_node = 0, point_node_handle = 0, vc_class = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack = 0, stack_78 = 0, point_index_2 = 0;
	uint32_t t2 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x60u;
	frame = g_esp;
	point_index_2 = point_index;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		edi = object;
	}
	else
		edi = GameObjectLastObject;
	point_node_handle = target_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		ebx = point_node;
	}
	else
		ebx = GameObjectLastObject;
	eax = MEM32(edi + 0xD0u);
	ecx = vcObjectCacheHandle;
	if (eax != ecx && eax != 0u && (eax & ~0xFFFFFFu) == 0u)
	{
		ecx = eax;
		vc_class = vcClassByType(eax >> 16);
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
	}
	vc_object_cache_handle = MEM32(edi + 0xD4u);
	if (vc_object_cache_handle != ecx)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	vcSceneObjectGetTransform(MEM32(edi + 0xD0u), frame + 0x3Cu, frame + 0xCu);
	if (esi != 0u)
	{
		eax = point_index_2;
		if (eax != 0xFFFFFFFFu)
		{
			esi = eax * 0x2Cu + MEM32(esi + 0x28u);
			Matrix3x3Invert(frame + 0x18u, frame + 0x3Cu);
			ebx += 0x7Cu;
			ecx = frame + 0xCu;
			eax = frame;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			t2 = which_handle;
			eax = t2;
			if (t2 == 0u)
			{
				stack = frame;
				stack_78 = frame + 0x18u;
				esi += 0xCu;
				Matrix3x3MultiplyVector(esi, stack_78, stack);
			}
			else if (eax == 1u)
			{
				stack = frame;
				stack_78 = frame + 0x18u;
				esi += 0x18u;
				Matrix3x3MultiplyVector(esi, stack_78, stack);
				vcObjectMarkChanged(MEM32(edi + 0xD4u));
				vcObjectMarkChanged(MEM32(edi + 0xD0u));
				g_esp = g_esp + 0x60u;
				return;
			}
		}
	}
	vcObjectMarkChanged(MEM32(edi + 0xD4u));
	vcObjectMarkChanged(MEM32(edi + 0xD0u));
	g_esp = g_esp + 0x60u;
}

/* A path's point was moved (in the editor, EditorModeOn): copies the PointNode's position into the
   PathNode's point. */
void PathNodeMovePoint(uint32_t object_handle, uint32_t source_handle, uint32_t index)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, path_node = 0, path_node_2 = 0, path_node_handle = 0, point_node = 0, point_node_handle = 0;

	path_node_handle = object_handle;
	if (path_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(path_node_handle, &path_node, &ignored, &ignored_2);
		path_node_2 = path_node;
	}
	else
		path_node_2 = GameObjectLastObject;
	point_node_handle = source_handle;
	if (point_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
	else
		point_node = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ecx = index << 5;
		MEMF(ecx + PathNode_points(path_node_2)) = Node_position(point_node)[0];
		MEMF(ecx + PathNode_points(path_node_2) + 4u) = Node_position(point_node)[1];
		MEMF(ecx + PathNode_points(path_node_2) + 8u) = Node_position(point_node)[2];
	}
}

/* A fraction of a PathNode's length moved on by the node's speed and wrapped within 0 to 1. */
double PathNodeStepFraction(uint32_t object_handle, uint32_t offset)
{
	uint32_t ignored = 0, ignored_2 = 0, path_node = 0, path_node_handle = 0;
	double f0 = 0;

	path_node_handle = object_handle;
	if (path_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(path_node_handle, &path_node, &ignored, &ignored_2);
	else
		path_node = GameObjectLastObject;
	f0 = x87_round(x87_float(offset) + (double)PathNode_speed(path_node));
	if (f0 > 1.0)
		f0 = x87_round(f0 - 1.0);
	if (f0 < 0.0f)
		f0 = x87_round(f0 + 1.0);
	return f0;
}

/* The pad port of a Player (Player.pad), for its rumble and to tell whose screen is whose. */
void PlayerGetPad(uint32_t object_handle, uint32_t *p_pad, uint32_t *p_ecx)
{
	uint32_t ignored = 0, object = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, p_ecx, &ignored);
		*p_pad = MEM32(object + 0x4Cu);
		return;
	}
	*p_pad = MEM32(GameObjectLastObject + 0x4Cu);
}

/* Unused: the end of PlayerGetPad split off by the disassembler; reads the pad of the last object
   resolved. */
uint32_t GameObjectLastGetName(void)
{
	return MEM32(GameObjectLastObject + 0x4Cu);
}

/* Destroys the elements and the fourteen widgets of the screen that picks a Veritech. */
void VeritechChoiceScreenDestroyWidgets(uint32_t handle, uint32_t object, uint32_t edx)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, veritech_choice_screen = 0;

	veritech_choice_screen = object;
	ScreenDestroyElements(handle, &ignored, &edx);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[0];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[1];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[3];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[2];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[5];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[6];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[7];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[8];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[9];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[10];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[11];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[12];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = VeritechChoiceScreen_widgets(veritech_choice_screen)[13];
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	esi = VeritechChoiceScreen_widgets(veritech_choice_screen)[4];
	if (esi != 0u)
		GameObjectDestroy(esi, &ignored, &ignored_2, &ignored_3);
}

typedef volatile struct
{
	float at_0[3];
	float rotation[9];
	uint32_t at_30[2];
} GameObjectCreateAtSourceTransform_Locals;

/* Makes the Structure a stand-in node carries, at its position and rotation. */
uint32_t GameObjectCreateAtSourceTransform(uint32_t handle, uint32_t type)
{
	GameObjectCreateAtSourceTransform_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, object_handle = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0;

	g_esp = g_esp - 0x38u;
	frame = g_esp;
	local = (GameObjectCreateAtSourceTransform_Locals *)XBOX_PTR(frame);
	if (handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	x86_rep_stos32(frame, 0u, 0xEu);
	local->at_0[0] = Node_position(player_stand_in_entity_node_2)[0];
	local->at_0[1] = Node_position(player_stand_in_entity_node_2)[1];
	local->at_0[2] = Node_position(player_stand_in_entity_node_2)[2];
	local->rotation[0] = Node_rotation(player_stand_in_entity_node_2)[0];
	local->rotation[1] = Node_rotation(player_stand_in_entity_node_2)[1];
	local->rotation[2] = Node_rotation(player_stand_in_entity_node_2)[2];
	local->rotation[3] = Node_rotation(player_stand_in_entity_node_2)[3];
	local->rotation[4] = Node_rotation(player_stand_in_entity_node_2)[4];
	local->rotation[5] = Node_rotation(player_stand_in_entity_node_2)[5];
	local->rotation[6] = Node_rotation(player_stand_in_entity_node_2)[6];
	local->rotation[7] = Node_rotation(player_stand_in_entity_node_2)[7];
	local->rotation[8] = Node_rotation(player_stand_in_entity_node_2)[8];
	local->at_30[0] = 0x42C80000u;
	local->at_30[1] = 0x42C80000u;
	GameObjectCreate(5u, type, frame, 0x38u, &object_handle, &ignored, &ignored_2);
	g_esp = g_esp + 0x38u;
	return object_handle;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
	uint32_t at_8;
	float at_C[3];
	float at_18[3];
	uint32_t at_24[6];
	uint8_t gap_3C[16];
	uint32_t at_4C;
	uint8_t gap_50[4];
	uint32_t at_54[4];
	uint8_t gap_64[8];
	uint32_t at_6C;
} GameObjectCreatePlacedAtSourceTransform_Locals;

/* Makes the Entity a stand-in node carries, at the node's place, lifted (node and all) when it would
   start under the terrain. */
uint32_t GameObjectCreatePlacedAtSourceTransform(uint32_t ebx, uint32_t type, uint32_t source_handle, uint32_t pack, uint32_t arg4)
{
	GameObjectCreatePlacedAtSourceTransform_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, object = 0, object_handle = 0, object_handle_2 = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_handle = 0;
	uint32_t pack_2 = 0, type_2 = 0;
	float stack = 0;
	double f0 = 0, height = 0;

	g_esp = g_esp - 0x74u;
	frame = g_esp;
	local = (GameObjectCreatePlacedAtSourceTransform_Locals *)XBOX_PTR(frame);
	type_2 = type;
	pack_2 = pack;
	player_stand_in_entity_node_handle = source_handle;
	if (player_stand_in_entity_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	x86_rep_stos32(frame + 0x18u, 0u, 0x17u);
	local->at_4C = 0u;
	local->at_6C = arg4;
	local->at_54[0] = 0u;
	MatrixGetHeadingPitchRoll(player_stand_in_entity_node_2 + 0x88u, frame, frame + 4u, frame + 8u);
	eax = local->at_4;
	ecx = local->at_8;
	local->at_24[0] = local->at_0;
	local->at_24[1] = eax;
	local->at_24[2] = ecx;
	local->at_54[1] = 0u;
	local->at_18[0] = Node_position(player_stand_in_entity_node_2)[0];
	local->at_18[1] = Node_position(player_stand_in_entity_node_2)[1];
	local->at_18[2] = Node_position(player_stand_in_entity_node_2)[2];
	local->at_24[3] = 0u;
	local->at_24[4] = 0u;
	local->at_24[5] = 0u;
	if (ebx != 0u)
		local->at_54[2] = ebx;
	local->at_54[3] = pack_2;
	GameObjectCreate(2u, type_2, frame + 0x18u, 0x5Cu, &object_handle, &ignored, &ignored_2);
	local->at_C[0] = Node_position(player_stand_in_entity_node_2)[0];
	object_handle_2 = object_handle;
	local->at_C[1] = Node_position(player_stand_in_entity_node_2)[1];
	local->at_C[2] = Node_position(player_stand_in_entity_node_2)[2];
	LevelTerrainGetHeight(frame + 0xCu, &ignored_3, &ebx, &ignored_4, &height);
	stack = (float)height;
	if (height == -1.0)
	{
		g_esp = g_esp + 0x74u;
		return object_handle_2;
	}
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		ecx = object;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx != 0u)
	{
		edx = MEM32(MEM32(ecx) + 0x30u);
		if (x87_round(FLOAT_AT(ecx + 0xCu) - FLOAT_AT(edx)) < stack)
		{
			f0 = x87_round(stack + FLOAT_AT(edx));
			MEMF(ecx + 0xCu) = (float)f0;
			local->at_C[1] = (float)f0;
			GameObjectMoveTo(edx, player_stand_in_entity_node_handle, frame + 0xCu);
		}
	}
	g_esp = g_esp + 0x74u;
	return object_handle_2;
}

typedef volatile struct
{
	uint32_t at_0;
	uint8_t gap_4[64];
	uint32_t at_44;
} PlayerStandInEntityNodeCreatePlayer_Locals;

/* Makes the Player a stand-in node carries, named as the node, on the first open pad port
   (PadGetNthOpenPort). */
uint32_t PlayerStandInEntityNodeCreatePlayer(uint32_t handle, uint32_t type)
{
	PlayerStandInEntityNodeCreatePlayer_Locals *local = NULL;
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle = 0, port = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (PlayerStandInEntityNodeCreatePlayer_Locals *)XBOX_PTR(frame);
	if (handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(handle, &object, &ignored, &ignored_2);
		esi = object;
	}
	else
		esi = GameObjectLastObject;
	x86_rep_stos32(frame, 0u, 0x12u);
	if (type != 0u)
	{
		g_esp = g_esp + 0x48u;
		return 0u;
	}
	port = PadGetNthOpenPort(1u);
	local->at_0 = port;
	eax = esi;
	edx = frame + 4u - esi;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx + eax) = ecx;
		eax++;
	} while (ecx != 0u);
	local->at_44 = 0u;
	GameObjectCreate(1u, 0u, frame, 0x48u, &object_handle, &ignored, &ignored_2);
	g_esp = g_esp + 0x48u;
	return object_handle;
}

typedef volatile struct
{
	uint32_t at_0;
} GameObjectCreateWithString_Locals;

/* Makes the component a stand-in node carries, named as the node. */
uint32_t GameObjectCreateWithString(uint32_t source_handle, uint32_t type)
{
	GameObjectCreateWithString_Locals *local = NULL;
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0;

	g_esp = g_esp - 0x44u;
	frame = g_esp;
	local = (GameObjectCreateWithString_Locals *)XBOX_PTR(frame);
	if (source_handle != GameObjectLastHandle)
		GameObjectFromHandle(source_handle, &ignored, &ignored_2, &ignored_3);
	x86_rep_stos32(frame, 0u, 0x11u);
	eax = NodeGetName(source_handle);
	edx = frame + 4u;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx) = ecx;
		eax++;
		edx++;
	} while (ecx != 0u);
	local->at_0 = source_handle;
	GameObjectCreate(7u, type, frame, 0x44u, &object_handle, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x44u;
	return object_handle;
}

typedef volatile struct
{
	float at_0[9];
	float position[3];
} PlayerStandInEntityNodeSendPlacement_Locals;

/* A stand-in node was moved: sends its position and rotation to what it carries (message 0xF000), unless
   it is only following it (PlayerStandInEntityNodeSendTransform). */
void PlayerStandInEntityNodeSendPlacement(uint32_t object)
{
	PlayerStandInEntityNodeSendPlacement_Locals *local = NULL;
	uint32_t frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	float position = 0, position_2 = 0, rotation = 0, rotation_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (PlayerStandInEntityNodeSendPlacement_Locals *)XBOX_PTR(frame);
	if ((uint32_t)PlayerStandInEntityNodeSendTransform != 0u)
	{
		position = Node_position(object)[1];
		local->position[0] = Node_position(object)[0];
		position_2 = Node_position(object)[2];
		local->position[1] = position;
		rotation = Node_rotation(object)[0];
		local->position[2] = position_2;
		rotation_2 = Node_rotation(object)[1];
		local->at_0[0] = rotation;
		rotation = Node_rotation(object)[2];
		local->at_0[1] = rotation_2;
		rotation_2 = Node_rotation(object)[3];
		local->at_0[2] = rotation;
		rotation = Node_rotation(object)[4];
		local->at_0[3] = rotation_2;
		rotation_2 = Node_rotation(object)[5];
		local->at_0[4] = rotation;
		rotation = Node_rotation(object)[6];
		local->at_0[5] = rotation_2;
		rotation_2 = Node_rotation(object)[7];
		local->at_0[6] = rotation;
		rotation = Node_rotation(object)[8];
		local->at_0[7] = rotation_2;
		local->at_0[8] = rotation;
		GameObjectSendMessage(0xF000u, 0u, PlayerStandInEntityNode_object(object), frame, 0x30u, 0u, &ignored, &ignored_2, &ignored_3);
	}
	g_esp = g_esp + 0x30u;
}

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float at_8;
} EntityComputeHoverTurnAcceleration_Locals;

/* The change of a hovering entity's turn speeds this frame: yaw towards the spec's rate times turn, less
   the faster it goes, and the roll's. */
void EntityComputeHoverTurnAcceleration(uint32_t turn_change, uint32_t entity, uint32_t spec, uint32_t handle, uint32_t mass)
{
	EntityComputeHoverTurnAcceleration_Locals *local = NULL;
	uint32_t boost = 0, ecx = 0, frame = 0, ignored = 0, mass_2 = 0, speed_forward = 0;
	uint32_t handle_2 = 0;
	float stack = 0;
	float velocity = 0;
	double f0 = 0, roll_angle = 0, z = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (EntityComputeHoverTurnAcceleration_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	velocity = Entity_velocity(entity)[2];
	local->at_0 = Entity_velocity(entity)[0];
	local->at_8 = velocity;
	local->at_4 = 0u;
	VectorNormalize(frame, &ignored, &f0);
	boost = EntitySpec_boost(spec);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(spec);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.75 * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.75 * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(spec)) * FLOAT_AT(boost))));
	if (!(f0 > 0.75))
		f0 = 0.75;
	Vector3_z(turn_change) = 0.0f;
	Vector3_y(turn_change) = 0.0f;
	Vector3_x(turn_change) = 0.0f;
	if ((double)Entity_turn(entity) == 0.0f && (double)Entity_yaw_speed(entity) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(entity);
		Entity_flags(entity) &= ~0x800u;
		Entity_control_roll(entity) = 0.0f;
		Entity_roll_target(entity) = 0.0f;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
		{
			mass_2 = mass;
			z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, 1u);
			Vector3_z(turn_change) = (float)z;
		}
		g_esp = g_esp + 0xCu;
		return;
	}
	f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(spec)) * (double)Entity_turn(entity))) - (double)Entity_yaw_speed(entity)) * x87_float(mass)) * 30.30303f);
	if (!(x87_round(f0 * (double)Entity_yaw_speed(entity)) >= 0.0f))
	{
		ecx = EntitySpec_yaw_brake(spec);
		stack = (float)-FLOAT_AT(ecx);
		if (f0 < stack)
		{
			Vector3_y(turn_change) = stack;
			roll_angle = (double)Entity_roll_angle(entity);
			Entity_flags(entity) &= ~0x800u;
			Entity_control_roll(entity) = 0.0f;
			Entity_roll_target(entity) = 0.0f;
			if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
			{
				mass_2 = mass;
				z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, 1u);
				Vector3_z(turn_change) = (float)z;
			}
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	else
	{
		ecx = EntitySpec_yaw_thrust(spec);
		stack = (float)-FLOAT_AT(ecx);
		if (f0 < stack)
		{
			Vector3_y(turn_change) = stack;
			roll_angle = (double)Entity_roll_angle(entity);
			Entity_flags(entity) &= ~0x800u;
			Entity_control_roll(entity) = 0.0f;
			Entity_roll_target(entity) = 0.0f;
			if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
			{
				mass_2 = mass;
				z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, 1u);
				Vector3_z(turn_change) = (float)z;
			}
			g_esp = g_esp + 0xCu;
			return;
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	Vector3_y(turn_change) = (float)f0;
	roll_angle = (double)Entity_roll_angle(entity);
	Entity_flags(entity) &= ~0x800u;
	Entity_control_roll(entity) = 0.0f;
	Entity_roll_target(entity) = 0.0f;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
	{
		mass_2 = mass;
		z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, 1u);
		Vector3_z(turn_change) = (float)z;
	}
	g_esp = g_esp + 0xCu;
}

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float at_8;
} EntityComputeGroundTurnAcceleration_Locals;

/* The change of a walking entity's turn speeds this frame, from its turn control, its speed and its
   spec's turn rates, with the roll's. */
void EntityComputeGroundTurnAcceleration(uint32_t turn_change, uint32_t entity, uint32_t spec, uint32_t handle, uint32_t mass)
{
	EntityComputeGroundTurnAcceleration_Locals *local = NULL;
	uint32_t boost = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, mass_2 = 0, speed_forward = 0;
	uint32_t handle_2 = 0;
	float stack = 0;
	float velocity = 0;
	double f0 = 0, roll_angle = 0, z = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (EntityComputeGroundTurnAcceleration_Locals *)XBOX_PTR(frame);
	handle_2 = handle;
	velocity = Entity_velocity(entity)[2];
	local->at_0 = Entity_velocity(entity)[0];
	local->at_8 = velocity;
	local->at_4 = 0u;
	VectorNormalize(frame, &ignored, &f0);
	boost = EntitySpec_boost(spec);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(spec);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.7f * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.7f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(spec)) * FLOAT_AT(boost))));
	if (!(f0 > 0.7f))
		f0 = 0.7f;
	edx = 0u;
	Vector3_z(turn_change) = 0.0f;
	Vector3_y(turn_change) = 0.0f;
	Vector3_x(turn_change) = 0.0f;
	if ((double)Entity_turn(entity) == 0.0f && (double)Entity_yaw_speed(entity) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(entity);
		Entity_flags(entity) &= ~0x800u;
		Entity_control_roll(entity) = 0.0f;
		Entity_roll_target(entity) = 0.0f;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
		{
			mass_2 = mass;
			z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, edx);
			Vector3_z(turn_change) = (float)z;
		}
		g_esp = g_esp + 0xCu;
		return;
	}
	if ((MEM8(Entity_last_motion_flags_VA(entity)) & 1u) == 0u)
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate_air(spec)) * (double)Entity_turn(entity))) - (double)Entity_yaw_speed(entity)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(entity)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake_air(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(entity);
				Entity_flags(entity) &= ~0x800u;
				Entity_control_roll(entity) = 0.0f;
				Entity_roll_target(entity) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust_air(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(entity);
				Entity_flags(entity) &= ~0x800u;
				Entity_control_roll(entity) = 0.0f;
				Entity_roll_target(entity) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
	}
	else
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(spec)) * (double)Entity_turn(entity))) - (double)Entity_yaw_speed(entity)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(entity)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(entity);
				Entity_flags(entity) &= ~0x800u;
				Entity_control_roll(entity) = 0.0f;
				Entity_roll_target(entity) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(entity);
				Entity_flags(entity) &= ~0x800u;
				Entity_control_roll(entity) = 0.0f;
				Entity_roll_target(entity) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	Vector3_y(turn_change) = (float)f0;
	roll_angle = (double)Entity_roll_angle(entity);
	Entity_flags(entity) &= ~0x800u;
	Entity_control_roll(entity) = 0.0f;
	Entity_roll_target(entity) = 0.0f;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
	{
		mass_2 = mass;
		z = EntityComputeRollAcceleration(handle_2, entity, spec, mass_2, edx);
		Vector3_z(turn_change) = (float)z;
	}
	g_esp = g_esp + 0xCu;
}

/* A collision hull's update while switched on: once the ship it belongs to is gone it goes back to state
   0, switched off. */
uint32_t CollisionHullCheckShip(uint32_t entry, uint32_t object)
{
	uint32_t flags = 0, game_object_entry = 0, ignored = 0, ignored_2 = 0, ship = 0;
	uint32_t entry_2 = 0;

	entry_2 = entry;
	ship = CollisionHullEntity_ship(object);
	if (ship != GameObjectLastHandle)
		GameObjectFromHandle(ship, &game_object_entry, &ignored, &ignored_2);
	else
		game_object_entry = GameObjectLastObject;
	if (game_object_entry == 0u)
	{
		game_object_entry = entry_2;
		flags = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = 0;
		GameObjectEntry_flags(game_object_entry) = flags;
	}
	return game_object_entry;
}

typedef volatile struct
{
	uint8_t gap_0[8];
	uint32_t at_8;
	uint8_t gap_C[8];
	uint32_t at_14;
	uint8_t gap_18[8];
	float at_20;
	float at_24[10];
	uint32_t at_4C[2];
	float at_54;
	uint32_t at_58[2];
	uint8_t gap_60[12];
	float at_6C;
	uint32_t at_70[2];
	union { uint32_t u; float f; } at_78[2];
	float at_80;
	union { uint32_t u; float f; } at_84[2];
	uint32_t at_8C;
} FemalePowerArmorFindTargetInCone_Locals;

/* The nearest entity not on the armour's side within TargetInConeRange and TargetInConeHalfAngle of the
   way it aims; with its second argument 0, of the way player 1's camera looks. 0 for none. */
uint32_t FemalePowerArmorFindTargetInCone(uint32_t entity, uint32_t own_aim)
{
	FemalePowerArmorFindTargetInCone_Locals *local = NULL;
	uint32_t camera = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_2 = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, model = 0, player = 0, player_handle = 0, vc_multi_sub_object = 0;
	uint32_t entity_3 = 0;
	float stack_1FFFFC = 0;
	float rotation = 0, target_in_cone_range = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (FemalePowerArmorFindTargetInCone_Locals *)XBOX_PTR(frame);
	entity_3 = entity;
	target_in_cone_range = TargetInConeRange;
	local->at_24[9] = TargetInConeNearerBy;
	f0 = x87_cos(x87_round(8e+01 * 0.017453292f));
	local->at_84[1].f = target_in_cone_range;
	local->at_70[0] = 0u;
	local->at_54 = (float)f0;
	local->at_6C = (float)f0;
	if (own_aim == 0u)
	{
		player_handle = Players(0);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		if (player != 0u)
		{
			camera = PlayerView_camera(Player_view_VA(player));
			if (camera != 0u)
			{
				local->at_78[0].f = Camera_rotation(camera)[2];
				local->at_78[1].f = Camera_rotation(camera)[5];
				rotation = Camera_rotation(camera)[8];
				local->at_80 = rotation;
			}
		}
	}
	else
	{
		model = Entity_model(entity);
		if (model != vcObjectCacheHandle)
		{
			if (model == 0u || (model & ~0xFFFFFFu) != 0u)
				vc_multi_sub_object = 0u;
			else
			{
				vcObjectCacheHandle = model;
				vc_multi_sub_object = MEM32((model & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(model >> 16)));
				vcObjectCacheData = vc_multi_sub_object;
			}
		}
		else
			vc_multi_sub_object = vcObjectCacheData;
		local->at_24[0] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object));
		local->at_24[1] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 0x10u);
		local->at_24[2] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 0x20u);
		local->at_24[3] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 4u);
		local->at_24[4] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 0x14u);
		local->at_24[5] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 0x24u);
		local->at_24[6] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 8u);
		local->at_24[7] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 0x18u);
		local->at_24[8] = (float)FLOAT_AT(((uint32_t)AimNode_bone(vcMultiSubObject_aim_nodes(vc_multi_sub_object, 0)) << 6) + vcMultiSubObject_bone_matrices(vc_multi_sub_object) + 0x28u);
		Matrix3x3MultiplyTransposeRight(frame, vc_multi_sub_object, frame + 0x24u);
		edx = local->at_14;
		rotation = local->at_20;
		local->at_78[0].u = local->at_8;
		local->at_78[1].u = edx;
		local->at_80 = rotation;
	}
	edx = 0x128u;
	local->at_58[1] = 0x128u;
	do
	{
		edi = MEM32(edx + GameObjectFamilies(2));
		eax = MEM32(edi + 0x28u);
		ecx = 0u;
		local->at_4C[0] = eax;
		local->at_58[0] = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				esi = MEM32((MEM32(edi) + 0x1Cu) * ecx + MEM32(edi + 0x24u));
				if ((int32_t)(esi & 0x7F800000u) > 0)
				{
					if (esi != GameObjectLastHandle)
						GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
					else
						eax = GameObjectLastObject;
					if (eax != 0u)
					{
						entity_2 = entity_3;
						if (MEM32(eax + 0x2ACu) != (uint32_t)Entity_side(entity_2))
						{
							local->at_8C = eax + 8u;
							local->at_70[1] = entity_2 + 8u;
							local->at_4C[1] = frame + 0x60u;
							ebx = local->at_8C;
							ecx = local->at_70[1];
							eax = local->at_4C[1];
							f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
							t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t1;
							local->at_8C = frame + 0x60u;
							ebx = local->at_8C;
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
								local->at_84[0].f = (float)f0;
							}
							else
								local->at_84[0].f = (float)f0;
							local->at_8C = frame + 0x60u;
							local->at_70[1] = frame + 0x78u;
							ebx = local->at_70[1];
							ecx = local->at_8C;
							t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
							stack_1FFFFC = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
							if (!(x87_round(x87_float(local->at_84[1].u) - (double)local->at_24[9]) > x87_float(local->at_84[0].u)) || !(stack_1FFFFC > (double)local->at_54))
							{
								if (x87_float(local->at_84[0].u) < x87_float(local->at_84[1].u) && stack_1FFFFC > (double)local->at_6C)
								{
									ecx = local->at_84[0].u;
									local->at_6C = stack_1FFFFC;
									local->at_84[1].u = ecx;
									local->at_70[0] = esi;
								}
							}
							else
							{
								edx = local->at_84[0].u;
								local->at_6C = stack_1FFFFC;
								local->at_84[1].u = edx;
								local->at_70[0] = esi;
							}
						}
					}
				}
				eax = local->at_4C[0];
				ecx = local->at_58[0] + 1u;
				local->at_58[0] = ecx;
			} while ((int32_t)ecx < (int32_t)eax);
			edx = local->at_58[1];
		}
		edx += 4u;
		local->at_58[1] = edx;
	} while ((int32_t)edx <= 0x144);
	g_esp = g_esp + 0x94u;
	return local->at_70[0];
}

/* Keeps a female power armour's target: the missile that has chased it longest, or else, once what it
   had is gone, the one FemalePowerArmorFindTargetInCone finds. */
void FemalePowerArmorUpdateTarget(uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, female_power_armor = 0, ignored = 0, ignored_2 = 0, missile_handle = 0, missile_handle_2 = 0, target = 0, target_2 = 0;

	female_power_armor = entity;
	target = FemalePowerArmor_target(female_power_armor);
	eax = 0xFFFFFFFFu;
	if (target == 0u)
	{
		missile_handle_2 = Entity_incoming_missiles(female_power_armor)[0];
		if (missile_handle_2 != 0u)
		{
			ecx = Entity_incoming_since(female_power_armor)[0];
			if (ecx < 0xFFFFFFFFu)
			{
				eax = ecx;
				FemalePowerArmor_target(female_power_armor) = missile_handle_2;
			}
		}
		missile_handle_2 = Entity_incoming_missiles(female_power_armor)[1];
		if (missile_handle_2 != 0u)
		{
			ecx = Entity_incoming_since(female_power_armor)[1];
			if (ecx < eax)
			{
				eax = ecx;
				FemalePowerArmor_target(female_power_armor) = missile_handle_2;
			}
		}
		missile_handle_2 = Entity_incoming_missiles(female_power_armor)[2];
		if (missile_handle_2 != 0u)
		{
			ecx = Entity_incoming_since(female_power_armor)[2];
			if (ecx < eax)
			{
				eax = ecx;
				FemalePowerArmor_target(female_power_armor) = missile_handle_2;
			}
		}
		missile_handle = Entity_incoming_missiles(female_power_armor)[3];
		if (missile_handle != 0u && Entity_incoming_since(female_power_armor)[3] < eax)
			FemalePowerArmor_target(female_power_armor) = missile_handle;
		eax = FemalePowerArmor_target(female_power_armor);
	}
	else if (target != GameObjectLastHandle)
		GameObjectFromHandle(target, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		target_2 = FemalePowerArmorFindTargetInCone(female_power_armor, 1u);
		FemalePowerArmor_target(female_power_armor) = target_2;
	}
}

typedef volatile struct
{
	uint8_t gap_0[24];
	float at_18[3];
} GameObjectUpdateNodeTowardsTarget_Locals;

/* Aims a male power armour's model at its target: turns its aim nodes to where each weapon's shot would
   meet it, or straight ahead when the target is outside the angle they turn. */
uint32_t GameObjectUpdateNodeTowardsTarget(uint32_t node_handle)
{
	GameObjectUpdateNodeTowardsTarget_Locals *local = NULL;
	uint32_t eax = 0, entity = 0, entity_3 = 0, entity_4 = 0, entity_6 = 0, entity_handle = 0, frame = 0, gun_spec = 0, ignored = 0, ignored_2 = 0, node_record = 0, visible = 0, within_angle = 0;
	uint32_t stack = 0, entity_handle_4 = 0;
	uint32_t t1 = 0, t2 = 0;
	float orientation = 0, orientation_2 = 0, orientation_3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (GameObjectUpdateNodeTowardsTarget_Locals *)XBOX_PTR(frame);
	entity_handle = node_handle;
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_4 = entity;
	}
	else
		entity_4 = GameObjectLastObject;
	eax = ObjectGetTargetHandle(entity_4);
	entity_handle_4 = eax;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		entity_6 = eax;
	}
	else
		entity_6 = GameObjectLastObject;
	if (entity_6 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	gun_spec = Entity_gun_spec(entity_4);
	WeaponComputeInterceptAimPoint(eax, gun_spec, entity_4, entity_6, MEM32(WeaponSpec_speed(gun_spec)), frame + 0xCu);
	EntityComputeLeadPoint(entity_4 + 8u, entity_4 + 0x14u, entity_6, MEM32(WeaponSpec_speed(Entity_launcher_spec(entity_4))), frame);
	visible = ObjectPairIsVisibleByHandle(entity_handle, entity_3, entity_handle_4);
	if (visible != 0u)
	{
		MEMF(entity_3 + 0x2A8u) = Entity_target_point(entity_6)[0];
		MEMF(entity_3 + 0x2ACu) = Entity_target_point(entity_6)[1];
		MEMF(entity_3 + 0x2B0u) = Entity_target_point(entity_6)[2];
		MEM32(entity_3 + 0x2B4u) = vcGameTime;
	}
	t1 = MEM32(entity_3 + 0x2A0u);
	eax = t1;
	if (t1 == 0u)
	{
		ObjectSetNodePosition(Entity_model(entity_4), 1u, frame + 0xCu);
		ObjectSetNodePosition(Entity_model(entity_4), 2u, frame);
		if (MEM32(entity_3 + 0x2B8u) != 0u)
		{
			stack = entity_6 + 0xB8u;
			eax = ObjectSetNodePosition(Entity_model(entity_4), 0u, stack);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		within_angle = VectorAngleLessThan(entity_4, entity_6 + 0xB8u, MEM32(MEM32(entity_3 + 0x2A4u) + 0x650u));
		if (within_angle != 0u)
		{
			stack = entity_6 + 0xB8u;
			eax = ObjectSetNodePosition(Entity_model(entity_4), 0u, stack);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		orientation_3 = Entity_orientation(entity_4)[5];
		orientation = Entity_orientation(entity_4)[8];
		local->at_18[0] = Entity_orientation(entity_4)[2];
		local->at_18[1] = orientation_3;
		local->at_18[2] = orientation;
		VectorScaleAdd(frame + 0xCu, entity_4 + 8u, frame + 0x18u, 0x447A0000u);
		node_record = ObjectSetNodePosition(Entity_model(entity_4), 0u, frame + 0xCu);
		g_esp = g_esp + 0x24u;
		return node_record;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 != 1u)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	ObjectSetNodePosition(Entity_model(entity_4), 1u, frame + 0xCu);
	if (MEM32(entity_3 + 0x2B8u) == 0u)
	{
		within_angle = VectorAngleLessThan(entity_4, frame, MEM32(MEM32(entity_3 + 0x2A4u) + 0x650u));
		if (within_angle == 0u)
		{
			orientation = Entity_orientation(entity_4)[5];
			orientation_2 = Entity_orientation(entity_4)[8];
			local->at_18[0] = Entity_orientation(entity_4)[2];
			local->at_18[1] = orientation;
			local->at_18[2] = orientation_2;
			VectorScaleAdd(frame, entity_4 + 8u, frame + 0x18u, 0x447A0000u);
		}
	}
	stack = frame;
	eax = ObjectSetNodePosition(Entity_model(entity_4), 0u, stack);
	g_esp = g_esp + 0x24u;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
} GameObjectCreateNodeFromClone_Locals;

/* Gives a Pod officer's sled its scene object, a clone of PodOfficerSledModel, and its shadow on the
   terrain below. */
void GameObjectCreateNodeFromClone(uint32_t entity)
{
	GameObjectCreateNodeFromClone_Locals *local = NULL;
	uint32_t frame = 0, model = 0, terrain = 0;
	uint32_t model_2 = 0;
	float position = 0, position_3 = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (GameObjectCreateNodeFromClone_Locals *)XBOX_PTR(frame);
	model = vcObjectClone(PodOfficerSledModel);
	f0 = (double)Entity_position(entity)[1];
	position = Entity_position(entity)[0];
	position_3 = Entity_position(entity)[2];
	Entity_model(entity) = model;
	local->at_0[1] = (float)x87_round(f0 - 25.982f);
	local->at_0[0] = position;
	f0 = 25.982f;
	model_2 = model;
	local->at_0[2] = position_3;
	terrain = LevelTerrainGetObject();
	ShadowCreateForObject(terrain, model_2, float_to_bits((float)x87_round(f0 + f0)), 0x435C0000u, frame, 0x42340000u, 0x42870000u);
	g_esp = g_esp + 0xCu;
}

/* Points the Gladiator's aim node at where its shot would meet the target. */
uint32_t GameObjectSetNodePositionFromTarget(uint32_t object_handle)
{
	uint32_t eax = 0, entity = 0, entity_3 = 0, entity_handle = 0, entity_handle_3 = 0, frame = 0, ignored = 0, ignored_2 = 0, speed = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	entity_handle = object_handle;
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	entity_handle_3 = ObjectGetTargetHandle(entity_3);
	if (entity_handle_3 != GameObjectLastHandle)
	{
		entity_handle_3 = ObjectGetTargetHandle(entity_3);
		GameObjectFromHandle(entity_handle_3, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		speed = WeaponSpec_speed(Entity_gun_spec(entity_3));
		WeaponComputeInterceptAimPoint(eax, speed, entity_3, eax, MEM32(speed), frame);
		eax = ObjectSetNodePosition(Entity_model(entity_3), 0u, frame);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The first AI in use of the pool, which it makes the current one for EntityAIPoolFindNextActive; 0 when
   none is. */
uint32_t EntityAIPoolFindFirstActive(uint32_t pool)
{
	uint32_t ai_pool = 0, eax = 0, ecx = 0;

	ai_pool = pool;
	eax = 0u;
	if (ai_pool == 0u)
		return eax;
	AIPool_current(ai_pool) = eax;
	ecx = ai_pool + 0x4Cu;
	do
	{
		if (MEM32(ecx) != 0xFFFFFFFFu)
		{
			AIPool_current(ai_pool) = eax;
			eax = ((eax * 3u) << 8) + ai_pool;
			return eax;
		}
		ecx += 0x300u;
		eax++;
	} while ((int32_t)eax < 0x26);
	return 0u;
}

/* Gives an entity its AI: keeps the AI's number and team in the entity; with no AI, -1 and 0. */
void EntitySetAI(uint32_t entity, uint32_t ai)
{
	uint32_t entity_2 = 0, entity_ai = 0;

	entity_2 = entity;
	if (entity_2 == 0u)
		return;
	entity_ai = ai;
	if (entity_ai != 0u)
	{
		Entity_ai(entity_2) = EntityAI_pool_index(entity_ai);
		Entity_side(entity_2) = EntityAI_team(entity_ai);
		return;
	}
	Entity_ai(entity_2) = -1;
	Entity_side(entity_2) = 0;
}

/* Sets an AI's target, unless the AI holds to its assigned_target or its flags forbid a new one. */
void AISetTarget(uint32_t object, uint32_t target_handle)
{
	uint16_t flags = 0;
	uint32_t eax = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, target_handle_2 = 0;

	entity_ai = object;
	if (entity_ai != 0u)
	{
		target_handle_2 = target_handle;
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 0x20u) == 0u || target_handle_2 == EntityAI_assigned_target(entity_ai))
		{
			flags = (uint16_t)EntityAI_flags(entity_ai);
			if (((flags >> 8) & 1u) != 0u)
				return;
			if (target_handle_2 == 0u || ((flags >> 8) & 2u) == 0u || (target_handle_2 & 0x3F800u) == 0x10000u)
			{
				if (EntityAI_target(entity_ai) == target_handle_2)
					return;
				EntityAI_state_flags(entity_ai) &= ~0x40000u;
				EntityAI_target(entity_ai) = target_handle_2;
				return;
			}
			if (target_handle_2 != GameObjectLastHandle)
				GameObjectFromHandle(target_handle_2, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (MEM32(MEM32(MEM32(eax) + 0xE8u)) != 0u)
			{
				if (EntityAI_target(entity_ai) != target_handle_2)
				{
					EntityAI_state_flags(entity_ai) &= ~0x40000u;
					EntityAI_target(entity_ai) = target_handle_2;
				}
				return;
			}
		}
	}
}

/* Releases all the AIs of the pool and resets its counters, AIPoolReleasingAll set meanwhile so that
   none is taken off its path or target one by one. */
void EntityAIPoolReleaseAll(uint32_t pool)
{
	uint32_t ai_pool = 0, current = 0, ebx = 0;

	ai_pool = pool;
	AIPoolReleasingAll = 1u;
	current = 0u;
	ebx = ai_pool;
	do
	{
		if (ai_pool != 0u && (int32_t)current >= 0 && (int32_t)current < 0x26 && ebx != 0u)
		{
			AIPool_current(ai_pool) = current;
			EntityAIPoolReleaseCurrent(ai_pool);
		}
		current++;
		ebx += 0x300u;
	} while ((int32_t)current < 0x26);
	AIPoolReleasingAll = 0u;
	MEM32(ai_pool + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(ai_pool) = 0;
	AIPool_live_count(ai_pool) = 0;
}

/* Whether the object of a handle is alive, by its family (bits 18 to 22): family 1 through its entity,
   family 2 an entity not destroyed and with hit points above 0, 5 and 6 by StructureIsAlive and
   ItemIsAlive, 11 (path points) always, any other never. */
void ObjectHandleIsAlive(uint32_t handle, uint32_t *p_alive, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t alive = 0, eax = 0;
	uint32_t jump_target = 0;

	eax = handle;
	if (eax == 0u)
	{
		eax = 0u;
		*p_alive = eax;
		return;
	}
	*p_ecx = (((int32_t)eax >> 18) & 0x1Fu) - 1u;
	if (*p_ecx > 0xAu)
	{
		eax = 0u;
		*p_alive = eax;
		return;
	}
	*p_edx = MEM8(*p_ecx + 0x9C790u);
	jump_target = MEM32(*p_edx * 4u + 0x9C778u);
	switch (jump_target)
	{
	case 0x09C708u:
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, p_ecx, p_edx);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			eax = 0u;
			*p_alive = eax;
			return;
		}
		eax = MEM32(eax + 0x44u);
		break;
	case 0x09C727u:
		break;
	case 0x09C75Cu:
		eax = 1u;
		*p_alive = eax;
		return;
	case 0x09C762u:
		*p_alive = eax;
		StructureIsAlive(eax, p_alive, p_ecx, p_edx);
		return;
	case 0x09C76Bu:
		*p_alive = alive;
		ItemIsAlive(eax, p_alive, p_ecx, p_edx);
		return;
	case 0x09C774u:
		eax = 0u;
		*p_alive = eax;
		return;
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, p_ecx, p_edx);
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u || !(FLOAT_AT(eax + 0x174u) > 0.0f))
	{
		eax = 0u;
		*p_alive = eax;
		return;
	}
	eax = 1u;
	*p_alive = eax;
}

/* Writes where the object of a handle is: a player's entity, an entity, a structure, an item or a node
   (the first point of a path or spawn group); 0 when it is not alive or has no place. */
uint32_t ObjectHandleGetPosition(uint32_t object_handle, uint32_t vector)
{
	uint32_t alive = 0, eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, own_part = 0, vector3 = 0, vector3_2 = 0;
	uint32_t jump_target = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive == 0u)
		return 0u;
	for (;;)
	{
		eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
		if (eax > 0xAu)
			return 0u;
		jump_target = MEM32(MEM8(eax + 0x9C948u) * 4u + 0x9C930u);
		switch (jump_target)
		{
		case 0x09C7CEu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				return 0u;
			esi = MEM32(eax + 0x44u);
			ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
			if (alive != 0u)
				continue;
			return 0u;
		case 0x09C7FAu:
			return 0u;
		case 0x09C7FEu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			vector3_2 = vector;
			EntityCopyPosition(eax, vector3_2);
			return 1u;
		case 0x09C82Cu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			vector3 = vector;
			Vector3_x(vector3) = MEMF(eax);
			Vector3_y(vector3) = MEMF(eax + 4u);
			Vector3_z(vector3) = MEMF(eax + 8u);
			return 1u;
		case 0x09C85Fu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			vector3 = vector;
			Vector3_x(vector3) = MEMF(eax + 0xCu);
			Vector3_y(vector3) = MEMF(eax + 0x10u);
			Vector3_z(vector3) = MEMF(eax + 0x14u);
			return 1u;
		case 0x09C893u:
			break;
		}
		break;
	}
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return 0u;
	ecx = ((int32_t)esi >> 11) & 0x7Fu;
	if (ecx != 0xFu)
	{
		if (ecx == 0xEu)
		{
			own_part = NodeGetOwnPart(esi);
			if (own_part == 0u || MEM32(own_part) == 0u)
				return 0u;
			vector3 = vector;
			Vector3_x(vector3) = MEMF(MEM32(own_part + 8u));
			Vector3_y(vector3) = MEMF(MEM32(own_part + 8u) + 4u);
			Vector3_z(vector3) = MEMF(MEM32(own_part + 8u) + 8u);
			return 1u;
		}
		vector3 = vector;
		Vector3_x(vector3) = MEMF(eax + 0x7Cu);
		Vector3_y(vector3) = MEMF(eax + 0x80u);
		Vector3_z(vector3) = MEMF(eax + 0x84u);
		return 1u;
	}
	own_part = NodeGetOwnPart(esi);
	if (own_part == 0u || MEM32(own_part) == 0u)
		return 0u;
	vector3 = vector;
	Vector3_x(vector3) = MEMF(MEM32(own_part + 8u));
	Vector3_y(vector3) = MEMF(MEM32(own_part + 8u) + 4u);
	Vector3_z(vector3) = MEMF(MEM32(own_part + 8u) + 8u);
	return 1u;
}

/* Whose side the object of a handle is on: an entity's side (+0x184), a structure's is 1, a player's is
   its entity's; 0 for the rest or for a handle that is not valid (ObjectHandleIsAlive). */
uint32_t GameObjectHandleGetSide(uint32_t object_handle)
{
	uint32_t alive = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0;
	uint32_t t1 = 0, t2 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive == 0u)
		return 0u;
	for (;;)
	{
		t1 = ((int32_t)esi >> 18) & 0x1Fu;
		eax = t1 - 1u;
		if (t1 != 1u)
			break;
		if (esi != GameObjectLastHandle)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
			return 0u;
		esi = MEM32(eax + 0x44u);
		ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
		if (alive == 0u)
			return 0u;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
			return MEM32(object + 0x184u);
		}
		return MEM32(GameObjectLastObject + 0x184u);
	}
	if (eax != 3u)
		return 0u;
	return 1u;
}

/* Not a function: the return of GameObjectHandleGetSide, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
uint32_t GameObjectHandleGetSideReturn(uint32_t eax)
{
	return eax;
}

/* The object of the model of a handle's object: an entity's (+0x194), an item's (+0x54), a node's (the
   answer to message 0xF006, NodeGetSceneObject), a player's entity's; EntityLineOfSightClear compares it
   with what its ray hits. */
uint32_t GameObjectHandleGetModel(uint32_t object_handle)
{
	uint32_t alive = 0, eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, scene_object = 0;
	uint32_t jump_target = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		do
		{
			eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
			if (eax > 0xAu)
				break;
			ecx = MEM8(eax + 0x9CC68u);
			jump_target = MEM32(ecx * 4u + 0x9CC50u);
			switch (jump_target)
			{
			case 0x09CBCEu:
				break;
			case 0x09CBFAu:
				return 0u;
			case 0x09CBFEu:
				if (esi != GameObjectLastHandle)
				{
					GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
					return MEM32(object + 0x194u);
				}
				return MEM32(GameObjectLastObject + 0x194u);
			case 0x09CC24u:
				if (esi != GameObjectLastHandle)
				{
					GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
					return MEM32(object + 0x54u);
				}
				return MEM32(GameObjectLastObject + 0x54u);
			case 0x09CC44u:
				NodeGetSceneObject(esi, &scene_object, &ecx);
				return scene_object;
			}
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				break;
			esi = MEM32(eax + 0x44u);
			ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
		} while (alive != 0u);
	}
	return 0u;
}

/* The hit points an object of a handle has now: an entity's (+0x174), a structure's (+0x34), an item's
   (+0x48), a player's entity's; 0 for an invalid handle and 1 for any other family. */
double GameObjectHandleGetHitPoints(uint32_t object_handle)
{
	uint32_t alive = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0;
	double f0 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	for (;;)
	{
		eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
		if (eax > 5u)
		{
			f0 = 1.0;
			return f0;
		}
		switch (eax)
		{
		case 0:
			break;
		case 1:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				f0 = FLOAT_AT(object + 0x174u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x174u);
			return f0;
		case 4:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				f0 = FLOAT_AT(object + 0x34u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x34u);
			return f0;
		case 5:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				f0 = FLOAT_AT(object + 0x48u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x48u);
			return f0;
		case 2:
		case 3:
			f0 = 1.0;
			return f0;
		}
		if (esi != GameObjectLastHandle)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
		esi = MEM32(eax + 0x44u);
		ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
		if (alive == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
	}
}

/* The most hit points an object of a handle has: what its type's record points at (EntitySpec.hit_points
   for an entity), a structure's count times its amount (+0x3C, +0x38); 0 for an invalid handle and 1 for
   any other family. EntityHealthTrigger_CheckCondition divides by it. */
double GameObjectHandleGetMaxHitPoints(uint32_t object_handle)
{
	uint32_t alive = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0;
	double f0 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive == 0u)
	{
		f0 = 0.0f;
		return f0;
	}
	for (;;)
	{
		eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
		if (eax > 5u)
		{
			f0 = 1.0;
			return f0;
		}
		switch (eax)
		{
		case 0:
			break;
		case 1:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				f0 = FLOAT_AT(MEM32(MEM32(object)));
				return f0;
			}
			f0 = FLOAT_AT(MEM32(MEM32(GameObjectLastObject)));
			return f0;
		case 4:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				f0 = x87_round((double)(int32_t)MEM32(object + 0x3Cu) * FLOAT_AT(object + 0x38u));
				return f0;
			}
			eax = GameObjectLastObject;
			f0 = x87_round((double)(int32_t)MEM32(eax + 0x3Cu) * FLOAT_AT(eax + 0x38u));
			return f0;
		case 5:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				f0 = FLOAT_AT(MEM32(MEM32(object)));
				return f0;
			}
			f0 = FLOAT_AT(MEM32(MEM32(GameObjectLastObject)));
			return f0;
		case 2:
		case 3:
			f0 = 1.0;
			return f0;
		}
		if (esi != GameObjectLastHandle)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
		esi = MEM32(eax + 0x44u);
		ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
		if (alive == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
	}
}

/* Whether what a handle names walks on the ground: a Player's handle is followed to its entity
   (Player.entity), and for an entity it hands back the word EntitySpec.walks points at (1 for what
   walks, 0 for what flies, hovers or floats); 0 for a dead handle or any other kind of object.
   AIFollowAtRandomOffset places its point 600 to 900 from a target that walks and 900 to 1200 from one
   that does not, and the AI reads it before a strafe. */
uint32_t ObjectHandleWalks(uint32_t object_handle)
{
	uint32_t alive = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0;
	uint32_t t1 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive == 0u)
		return 0u;
	for (;;)
	{
		t1 = ((int32_t)esi >> 18) & 0x1Fu;
		eax = t1 - 1u;
		if (t1 != 1u)
			break;
		if (esi != GameObjectLastHandle)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
			return 0u;
		esi = MEM32(eax + 0x44u);
		ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
		if (alive == 0u)
			return 0u;
	}
	if (eax != 1u)
		return 0u;
	if (esi != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
		return MEM32(MEM32(MEM32(object) + 0xE8u));
	}
	return MEM32(MEM32(MEM32(GameObjectLastObject) + 0xE8u));
}

/* Writes the orientation matrix of what a handle names (a player's entity, an entity, a structure or an
   item); 0 for anything else. */
uint32_t ObjectHandleGetOrientation(uint32_t object_handle, uint32_t matrix)
{
	uint32_t alive = 0, eax = 0, esi = 0, ignored = 0, ignored_2 = 0, matrix3x3 = 0, matrix3x3_2 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		do
		{
			eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
			if (eax > 5u)
				break;
			switch (eax)
			{
			case 0:
				break;
			case 2:
			case 3:
				return 0u;
			case 1:
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				matrix3x3_2 = matrix;
				EntityCopyOrientation(eax, matrix3x3_2);
				return 1u;
			case 4:
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				matrix3x3 = matrix;
				Matrix3x3_xx(matrix3x3) = MEMF(eax + 0xCu);
				Matrix3x3_xy(matrix3x3) = MEMF(eax + 0x10u);
				Matrix3x3_xz(matrix3x3) = MEMF(eax + 0x14u);
				Matrix3x3_yx(matrix3x3) = MEMF(eax + 0x18u);
				Matrix3x3_yy(matrix3x3) = MEMF(eax + 0x1Cu);
				Matrix3x3_yz(matrix3x3) = MEMF(eax + 0x20u);
				Matrix3x3_zx(matrix3x3) = MEMF(eax + 0x24u);
				Matrix3x3_zy(matrix3x3) = MEMF(eax + 0x28u);
				Matrix3x3_zz(matrix3x3) = MEMF(eax + 0x2Cu);
				return 1u;
			case 5:
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				matrix3x3 = matrix;
				Matrix3x3_xx(matrix3x3) = MEMF(eax + 0x18u);
				Matrix3x3_xy(matrix3x3) = MEMF(eax + 0x1Cu);
				Matrix3x3_xz(matrix3x3) = MEMF(eax + 0x20u);
				Matrix3x3_yx(matrix3x3) = MEMF(eax + 0x24u);
				Matrix3x3_yy(matrix3x3) = MEMF(eax + 0x28u);
				Matrix3x3_yz(matrix3x3) = MEMF(eax + 0x2Cu);
				Matrix3x3_zx(matrix3x3) = MEMF(eax + 0x30u);
				Matrix3x3_zy(matrix3x3) = MEMF(eax + 0x34u);
				Matrix3x3_zz(matrix3x3) = MEMF(eax + 0x38u);
				return 1u;
			}
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				break;
			esi = MEM32(eax + 0x44u);
			ObjectHandleIsAlive(esi, &alive, &ignored, &ignored_2);
		} while (alive != 0u);
	}
	return 0u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t at_4;
} ObjectHandleGetForward_Locals;

/* Writes the unit vector a player, entity, structure or item faces along, from its heading and pitch
   (its roll left out). */
void ObjectHandleGetForward(uint32_t object_handle, uint32_t direction)
{
	ObjectHandleGetForward_Locals *local = NULL;
	uint32_t alive = 0, eax = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle_2 = 0;
	uint32_t direction_2 = 0;
	uint32_t jump_target = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (ObjectHandleGetForward_Locals *)XBOX_PTR(frame);
	direction_2 = direction;
	object_handle_2 = object_handle;
	ObjectHandleIsAlive(object_handle_2, &alive, &ignored, &ignored_2);
	if (alive != 0u)
	{
		eax = (((int32_t)object_handle_2 >> 18) & 0x1Fu) - 1u;
		if (eax <= 5u)
		{
			jump_target = MEM32(MEM8(eax + 0x9D0C4u) * 4u + 0x9D0BCu);
			switch (jump_target)
			{
			case 0x09D071u:
				ObjectHandleGetOrientation(object_handle_2, frame + 0xCu);
				MatrixGetHeadingPitchRoll(frame + 0xCu, frame + 4u, frame, frame + 8u);
				esi = direction_2;
				VectorSetFromHeadingPitch(esi, local->at_4, local->at_0);
				VectorNormalize(esi, &ignored_3, &ignored64);
				break;
			case 0x09D0B4u:
				break;
			}
		}
	}
	g_esp = g_esp + 0x30u;
}

/* Empties an EventData and marks it free. */
uint32_t EventDataClear(uint32_t pool_entry)
{
	uint32_t ecx = 0, event_data = 0;

	event_data = pool_entry;
	ecx = 0u;
	if (event_data != 0u)
	{
		EventData_kind(event_data) = ecx;
		EventData_value(event_data) = ecx;
		EventData_rule(event_data) = ecx;
		EventData_unused_word(event_data) = ecx;
		EventData_distance_squared(event_data) = 0.0f;
		EventData_in_use(event_data) = ecx;
		EventData_point(event_data)[0] = 0.0f;
		EventData_point(event_data)[1] = 0.0f;
		EventData_point(event_data)[2] = 0.0f;
		EventData_position(event_data)[0] = 0.0f;
		EventData_position(event_data)[1] = 0.0f;
		EventData_position(event_data)[2] = 0.0f;
	}
	return event_data;
}

/* Not a function: the end of EventDataClear: the same word stored at +4, +8 and +0xC. Nothing calls it. */
void EntryPoolClearEntryTail(uint32_t eax, uint32_t ecx)
{
	MEM32(eax + 4u) = ecx;
	MEM32(eax + 8u) = ecx;
	MEM32(eax + 0xCu) = ecx;
}

/* Takes an EventData from the row given and fills it: its kind, the sender's position, the value, the
   rule, the point and the squared distance. */
uint32_t EventDataCreate(uint32_t kind, uint32_t position, uint32_t unused_word, uint32_t value, uint32_t rule, uint32_t point, uint32_t distance_squared, uint32_t row)
{
	uint32_t ecx = 0, event_data = 0, row_2 = 0, vector3 = 0;
	uint32_t kind_2 = 0;

	kind_2 = kind;
	row_2 = row;
	if (row_2 == 0xFFFFFFFFu)
		return 0u;
	event_data = EventDataAlloc(row_2);
	ecx = 0u;
	if (event_data != 0u)
	{
		EventData_kind(event_data) = ecx;
		EventData_value(event_data) = ecx;
		EventData_rule(event_data) = ecx;
		EventData_unused_word(event_data) = ecx;
		EventData_distance_squared(event_data) = 0.0f;
		EventData_in_use(event_data) = ecx;
		EventData_point(event_data)[0] = 0.0f;
		EventData_point(event_data)[1] = 0.0f;
		EventData_point(event_data)[2] = 0.0f;
		EventData_position(event_data)[0] = 0.0f;
		EventData_position(event_data)[1] = 0.0f;
		EventData_position(event_data)[2] = 0.0f;
	}
	EventData_kind(event_data) = kind_2;
	EventData_rule(event_data) = rule;
	EventData_value(event_data) = value;
	EventData_distance_squared_BITS(event_data) = distance_squared;
	vector3 = position;
	EventData_unused_word(event_data) = unused_word;
	EventData_in_use(event_data) = 1u;
	EventData_position(event_data)[0] = Vector3_x(vector3);
	EventData_position(event_data)[1] = Vector3_y(vector3);
	EventData_position(event_data)[2] = Vector3_z(vector3);
	vector3 = point;
	EventData_point(event_data)[0] = Vector3_x(vector3);
	EventData_point(event_data)[1] = Vector3_y(vector3);
	EventData_point(event_data)[2] = Vector3_z(vector3);
	return event_data;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t target;    /* the handle of an Entity */
	uint32_t due_time;
	uint32_t at_C;
	uint32_t data;
	uint8_t gap_14[4];
	uint32_t row;
} TimedEventQueue_Locals;

/* Builds a timed event from an EventData, its sender, its target, its due time and its row (+0xC set)
   and queues it (TimedEventAddUndelivered): what AIScheduleRule and AIScheduleStateStart end with. */
uint32_t TimedEventQueue(uint32_t entity_ai, uint32_t edi, uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time, uint32_t row)
{
	TimedEventQueue_Locals *local = NULL;
	uint32_t data_2 = 0, eax = 0, frame = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (TimedEventQueue_Locals *)XBOX_PTR(frame);
	local->at_0 = sender;
	local->due_time = due_time;
	data_2 = data;
	local->target = target;
	local->at_C = 1u;
	local->data = data_2;
	local->row = row;
	eax = TimedEventAddUndelivered(entity_ai, edi, frame);
	g_esp = g_esp + 0x20u;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t target;    /* the handle of an Entity */
	uint32_t due_time;
	uint32_t at_C;
	uint32_t data;
} TimedEventSendNow_Locals;

/* Builds a timed event from a sender, a target and an EventData and delivers it at once
   (TimedEventDeliverNow) without queueing it. */
uint32_t TimedEventSendNow(uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time)
{
	TimedEventSendNow_Locals *local = NULL;
	uint32_t data_2 = 0, eax = 0, frame = 0;

	g_esp = g_esp - 0x20u;
	frame = g_esp;
	local = (TimedEventSendNow_Locals *)XBOX_PTR(frame);
	local->target = target;
	local->due_time = due_time;
	data_2 = data;
	local->at_C = 1u;
	local->at_0 = sender;
	local->data = data_2;
	eax = TimedEventDeliverNow(frame);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The leader's role handler: runs the leader's behaviour and keeps the way it is moving, its velocity
   made a unit vector, in the group. */
uint32_t AIGroupRunLeader(uint32_t eax, uint32_t object, uint32_t entity_ai)
{
	uint32_t entity = 0, entity_ai_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, owner = 0;
	double ignored64 = 0;

	esi = object;
	if (esi == 0u)
		return eax;
	entity_ai_2 = entity_ai;
	owner = EntityAI_owner(entity_ai_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	AIThink(entity_ai_2, entity);
	owner = EntityAI_owner(entity_ai_2);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	esi += 0x60u;
	eax = EntityCopyVelocity(entity, esi);
	VectorNormalize(esi, &eax, &ignored64);
	return eax;
}

/* Draws a spawn group in the editor: what is under it, and a line from each of its points to the next. */
void SpawnGroupNodeDraw(uint32_t object_handle, uint32_t object, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, point_count = 0;

	data_2 = data;
	GameObjectSendMessageToChildren(object_handle, data_2, &ignored, &ignored_2);
	point_count = SpawnGroupNode_point_count(object);
	ecx = 0u;
	if ((int32_t)point_count <= 0)
		return;
	edi = 0u;
	do
	{
		ebx = ecx + 1u;
		if ((int32_t)ebx < (int32_t)point_count)
		{
			eax = SpawnGroupNode_points(object) + edi;
			LineVerticesDrawTransformed(eax, eax + 0x30u, 0xFF00B400u, 0u, 0u, &ignored, &ignored_2);
		}
		point_count = SpawnGroupNode_point_count(object);
		ecx = ebx;
		edi += 0x30u;
	} while ((int32_t)ecx < (int32_t)point_count);
}

/* A spawn group's point was moved or turned (in the editor, EditorModeOn): copies the PointNode's
   position and matrix into the SpawnGroupNode's point. */
void SpawnGroupNodeMovePoint(uint32_t object_handle, uint32_t source_handle, uint32_t slot)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0, spawn_group_node = 0, spawn_group_node_2 = 0, spawn_group_node_handle = 0;

	spawn_group_node_handle = object_handle;
	if (spawn_group_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(spawn_group_node_handle, &spawn_group_node, &ignored, &ignored_2);
		spawn_group_node_2 = spawn_group_node;
	}
	else
		spawn_group_node_2 = GameObjectLastObject;
	point_node_handle = source_handle;
	if (point_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
	else
		point_node = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ecx = (slot * 3u) << 4;
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2)) = Node_position(point_node)[0];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 4u) = Node_position(point_node)[1];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 8u) = Node_position(point_node)[2];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0xCu) = Node_rotation(point_node)[0];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x10u) = Node_rotation(point_node)[1];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x14u) = Node_rotation(point_node)[2];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x18u) = Node_rotation(point_node)[3];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x1Cu) = Node_rotation(point_node)[4];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x20u) = Node_rotation(point_node)[5];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x24u) = Node_rotation(point_node)[6];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x28u) = Node_rotation(point_node)[7];
		MEMF(ecx + SpawnGroupNode_points(spawn_group_node_2) + 0x2Cu) = Node_rotation(point_node)[8];
	}
}

/* Sets and clears scene object flags of every entity a spawn group has made. */
uint32_t SpawnGroupNodeChangeMembersFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t clear_flags_2 = 0, eax = 0, esi = 0, i = 0, ignored = 0, ignored_2 = 0, spawn_group_node = 0;
	uint32_t set_flags_2 = 0;

	set_flags_2 = set_flags;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		spawn_group_node = eax;
	}
	else
		spawn_group_node = GameObjectLastObject;
	if (spawn_group_node != 0u)
	{
		eax = SpawnGroupNode_members_made(spawn_group_node);
		i = 0u;
		if ((int32_t)eax <= 0)
			return eax;
		clear_flags_2 = clear_flags;
		esi = spawn_group_node + 0xE8u;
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
						vcSceneObjectChangeFlags(MEM32(eax + 0x194u), set_flags_2, clear_flags_2);
				}
			}
			eax = SpawnGroupNode_members_made(spawn_group_node);
			i++;
			esi += 4u;
		} while ((int32_t)i < (int32_t)eax);
	}
	return eax;
}

/* A water node's answer to being copied: gives the copy its own clone of the water, under the same name. */
void WaterNodeCopy(uint32_t object, uint32_t data)
{
	uint32_t clone_handle = 0, clone_handle_2 = 0, eax = 0, edi = 0, ignored = 0, ignored_2 = 0, object_2 = 0, object_name = 0;

	if (WaterNode_object(object) == 0u)
		return;
	eax = MEM32(data);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &object_2, &ignored, &ignored_2);
		edi = object_2;
	}
	else
		edi = GameObjectLastObject;
	clone_handle = vcObjectClone(WaterNode_object(object));
	clone_handle_2 = clone_handle;
	object_name = vcObjectGetName(WaterNode_object(object));
	vcObjectSetName(clone_handle_2, object_name);
	MEM32(edi + 0xD4u) = clone_handle_2;
}

/* The handle a node keeps at +0xD4: a WaterNode's object, or the AnimationNode a MSO stand-in is
   playing. */
void GameObjectGetAttachedObject(uint32_t object_handle, uint32_t *p_attached_handle, uint32_t *p_ecx)
{
	uint32_t ignored = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, p_attached_handle, p_ecx, &ignored);
	else
		*p_attached_handle = GameObjectLastObject;
	if (*p_attached_handle != 0u)
	{
		*p_attached_handle = MEM32(*p_attached_handle + 0xD4u);
		return;
	}
}

/* Sets the rectangle of a screen element; VeritechChoiceScreenInit places its widgets with it. */
void GameObjectSetRect(uint32_t object_handle, uint32_t rect)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0, vc_rect = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	vc_rect = rect;
	vcRectSet(eax + 4u, vcRect_left(vc_rect), vcRect_top(vc_rect), vcRect_right(vc_rect), vcRect_bottom(vc_rect));
}

/* The AI's periodic check of its target (its event of kind 8): takes the assigned or the linked target
   when it is to, or one from its group, sends the owner 0x3EE when it gains a valid target and 0x3EF
   when it loses it, and schedules the next check (AIScheduleStateStart). */
void AIUpdateTarget(uint32_t ai_data, uint32_t owner_entity)
{
	uint32_t eax = 0, edi = 0, entity_ai = 0, entity_handle = 0, group = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, owner_entity_2 = 0;
	uint32_t stack = 0;

	entity_ai = ai_data;
	stack = 0u;
	if (entity_ai != 0u)
	{
		owner_entity_2 = owner_entity;
		if (owner_entity_2 == 0u || ((EntityAI_flags(entity_ai) >> 8) & 1u) != 0u)
			return;
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 4u) != 0u)
			AITakeAssignedTarget(entity_ai, owner_entity_2);
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 2u) != 0u)
			AITakeLinkedTarget(entity_ai, owner_entity_2);
		eax = HandleIsValidTarget(EntityAI_target(entity_ai));
		if ((uint32_t)EntityAI_detail(entity_ai) != 0u && (EntityAI_channels(entity_ai) & AIChannelMask) != 0u)
		{
			group = EntityAI_group(entity_ai);
			if (eax == 0u || AIGroup_count(group) > 1)
			{
				EntityAI_target(entity_ai) = 0u;
				EntitySetTarget(owner_entity_2);
				entity_handle = ObjectGetTargetHandle(owner_entity_2);
				AISetTarget(entity_ai, entity_handle);
				ObjectHandleIsAlive(EntityAI_target(entity_ai), &eax, &ignored_2, &ignored_3);
				if (eax == 0u)
				{
					edi = 0x100000u;
					if ((0x100000u & EntityAI_state_flags(entity_ai)) != 0u)
					{
						owner = EntityAI_owner(entity_ai);
						GameObjectSendMessage(0x3EFu, owner, owner, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
						eax = EntityAI_state_flags(entity_ai) & ~0x100000u;
						EntityAI_state_flags(entity_ai) = eax;
						AIScheduleStateStart(eax, entity_ai, owner_entity_2, stack + 0x14u);
						return;
					}
					if (eax != 0u)
					{
						if ((EntityAI_state_flags(entity_ai) & edi) == 0u)
						{
							owner = EntityAI_owner(entity_ai);
							GameObjectSendMessage(0x3EEu, owner, owner, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
							eax = EntityAI_state_flags(entity_ai) | edi;
							EntityAI_state_flags(entity_ai) = eax;
						}
					}
					AIScheduleStateStart(eax, entity_ai, owner_entity_2, stack + 0x14u);
					return;
				}
				if (AIGroup_count(group) > 1)
					stack = 0x21u;
			}
		}
		if (eax != 0u)
		{
			edi = 0x100000u;
			if ((EntityAI_state_flags(entity_ai) & edi) == 0u)
			{
				owner = EntityAI_owner(entity_ai);
				GameObjectSendMessage(0x3EEu, owner, owner, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
				eax = EntityAI_state_flags(entity_ai) | edi;
				EntityAI_state_flags(entity_ai) = eax;
			}
			AIScheduleStateStart(eax, entity_ai, owner_entity_2, stack + 0x14u);
			return;
		}
		edi = 0x100000u;
		if ((0x100000u & EntityAI_state_flags(entity_ai)) != 0u)
		{
			owner = EntityAI_owner(entity_ai);
			GameObjectSendMessage(0x3EFu, owner, owner, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
			eax = EntityAI_state_flags(entity_ai) & ~0x100000u;
			EntityAI_state_flags(entity_ai) = eax;
			AIScheduleStateStart(eax, entity_ai, owner_entity_2, stack + 0x14u);
			return;
		}
		if (eax != 0u)
		{
			if ((EntityAI_state_flags(entity_ai) & edi) == 0u)
			{
				owner = EntityAI_owner(entity_ai);
				GameObjectSendMessage(0x3EEu, owner, owner, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
				eax = EntityAI_state_flags(entity_ai) | edi;
				EntityAI_state_flags(entity_ai) = eax;
			}
		}
		AIScheduleStateStart(eax, entity_ai, owner_entity_2, stack + 0x14u);
		return;
	}
}

/* Sorts a path graph node's neighbours for the route search: those still open first, the nearest to the
   goal before the others. */
void PathGraphNodeSortNeighbours(uint32_t node)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, frame = 0, i = 0, i_2 = 0, node_2 = 0, path_node_offset = 0;

	g_esp = g_esp - 0x78u;
	frame = g_esp;
	node_2 = node;
	i = 0u;
	eax = frame + 4u;
	edi = node_2 + 0x18u;
	do
	{
		if ((int32_t)MEM32(node_2 + 0x40u) <= (int32_t)i)
		{
			MEM32(eax - 4u) = 0x49742400u;
			MEM32(eax) = 0xFFFFFFFFu;
			MEM32(eax + 4u) = 1u;
		}
		else
		{
			edx = MEM32(edi);
			path_node_offset = edx * 0x54u;
			MEM32(eax - 4u) = MEM32(path_node_offset + PathGraphNode_distance_to_goal_VA(PathNodes_VA));
			ebx = MEM32(path_node_offset + PathGraphNode_open_VA(PathNodes_VA));
			MEM32(eax) = edx;
			zero = ebx == 0u;
			MEM32(eax + 4u) = zero;
		}
		edi += 4u;
		eax += 0xCu;
		i++;
	} while ((int32_t)i < 0xA);
	x86_call(crt_qsort, 0x000A9B63u, 4, frame, 0xAu, 0xCu, NodeCompare_VA);
	i_2 = 0u;
	if ((int32_t)MEM32(node_2 + 0x40u) <= 0)
	{
		g_esp = g_esp + 0x78u;
		return;
	}
	ecx = frame + 4u;
	esi = node_2 + 0x18u;
	do
	{
		eax = MEM32(ecx);
		if (eax != 0xFFFFFFFFu)
		{
			MEM32(esi) = eax;
			esi += 4u;
		}
		ecx += 0xCu;
		i_2++;
	} while ((int32_t)i_2 < (int32_t)MEM32(node_2 + 0x40u));
	g_esp = g_esp + 0x78u;
}

/* Whether a point is far from where the AI's route starts: at least four of the entity's radii away, and
   at least 10. */
uint32_t AIRouteStartIsFar(uint32_t object, uint32_t entity, uint32_t point)
{
	uint32_t ebx = 0, spec = 0, vector3 = 0;
	float stack = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	ebx = object + 0xD8u;
	vector3 = point;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
	spec = Entity_spec(entity);
	if ((spec == 0u || !(x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0) > stack)) && !(stack < 1e+01))
		return 1u;
	return 0u;
}

/* Takes an AI off its path: counts itself off it, keeps it as previous_path and stops the AI
   (AIActionStop). */
uint32_t AILeavePath(uint32_t ai_data)
{
	uint32_t entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, own_part = 0, owner = 0, state_flags = 0;

	entity_ai = ai_data;
	own_part = NodeGetOwnPart(EntityAI_path(entity_ai));
	if (own_part != 0u)
		MEM32(own_part + 0x38u) = MEM32(own_part + 0x38u) - 1u;
	owner = EntityAI_owner(entity_ai);
	state_flags = EntityAI_state_flags(entity_ai) & ~0x20400u;
	EntityAI_previous_path(entity_ai) = EntityAI_path(entity_ai);
	EntityAI_path(entity_ai) = 0u;
	EntityAI_state_flags(entity_ai) = state_flags;
	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
		entity = AIActionStop(entity, entity_ai);
		return entity;
	}
	entity = GameObjectLastObject;
	entity = AIActionStop(entity, entity_ai);
	return entity;
}

/* Brings an AI's path_node back into its path when past an end: round to the other end on a loop, turned
   about on a back-and-forth path; on any other path the AI leaves it where it is and 0 comes back. */
uint32_t AIValidatePathNode(uint32_t ai_data, uint32_t part)
{
	uint32_t entity = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, owner = 0, part_2 = 0, path_node = 0, state_flags = 0;
	float destination = 0;

	part_2 = part;
	entity_ai = ai_data;
	path_node = EntityAI_path_node(entity_ai);
	if ((int32_t)path_node >= 0 && (int32_t)path_node < (int32_t)MEM32(part_2))
		return 1u;
	state_flags = EntityAI_state_flags(entity_ai);
	if (((state_flags >> 8) & 0x18u) != 0u)
	{
		if (((state_flags >> 8) & 0x10u) == 0u)
		{
			if ((int32_t)path_node < 0)
			{
				EntityAI_state_flags(entity_ai) = state_flags & ~0x200u;
				EntityAI_path_node(entity_ai) = 0;
				return 1u;
			}
			EntityAI_path_node(entity_ai) = MEM32(part_2) - 1u;
			EntityAI_state_flags(entity_ai) = state_flags | 0x200u;
			return 1u;
		}
		if (((state_flags >> 8) & 2u) == 0u)
		{
			EntityAI_path_node(entity_ai) = 0;
			return 1u;
		}
		EntityAI_path_node(entity_ai) = MEM32(part_2) - 1u;
		return 1u;
	}
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	EntityAI_destination(entity_ai)[0] = Entity_position(entity)[0];
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	destination = Entity_position(entity)[1];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination(entity_ai)[1] = destination;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	EntityAI_destination(entity_ai)[2] = Entity_position(entity)[2];
	AILeavePath(entity_ai);
	return 0u;
}

/* Adds to a route the neighbour of a node that is open and nearest the goal; 0 when there is none. */
void PathRouteAddBestNeighbour(uint32_t object, uint32_t path)
{
	uint32_t neighbour_count = 0, path_graph_node = 0, path_node_index = 0;
	uint32_t path_3 = 0;

	path_3 = path;
	path_graph_node = object;
	neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
	if ((int32_t)neighbour_count <= 0)
		return;
	if ((int32_t)neighbour_count > 1)
		PathGraphNodeSortNeighbours(path_graph_node);
	path_node_index = PathGraphNode_neighbours(path_graph_node)[0];
	if (PathGraphNode_open(PathNodes(path_node_index)) == 0u)
		return;
	PathRouteAddNode(path_3, path_node_index);
}

/* Sets the node of its path the AI heads to (AIValidatePathNode brings it into range) and makes that
   point its origin. */
uint32_t AISetPathNode(uint32_t object, uint32_t table, uint32_t slot)
{
	uint32_t eax = 0, entity_ai = 0, table_2 = 0;

	entity_ai = object;
	table_2 = table;
	EntityAI_path_node(entity_ai) = slot;
	eax = AIValidatePathNode(entity_ai, table_2);
	if (eax != 0u)
	{
		eax = EntityAI_path_node(entity_ai);
		if ((int32_t)eax < (int32_t)MEM32(table_2))
		{
			eax = eax << 5;
			EntityAI_origin(entity_ai)[0] = MEMF(eax + MEM32(table_2 + 8u));
			EntityAI_origin(entity_ai)[1] = MEMF(eax + MEM32(table_2 + 8u) + 4u);
			EntityAI_origin(entity_ai)[2] = MEMF(eax + MEM32(table_2 + 8u) + 8u);
		}
	}
	return eax;
}

/* Puts an AI on a path (0 for none), forward or backward with the flags given: drops its route, stops
   it, leaves its old path, counts itself on the new one and starts at the nearest of its points it can
   see. */
uint32_t AIAssignPath(uint32_t ai_data, uint32_t target_node, uint32_t direction, uint32_t attach_flags)
{
	uint32_t attach_flags_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, entity_ai = 0, ignored = 0, ignored_2 = 0, ignored_4 = 0, line_clear = 0, own_part = 0, own_part_2 = 0, owner = 0, state_flags_ptr = 0;
	uint32_t saved_edx = 0, stack = 0, stack_14 = 0, stack_18 = 0, direction_2 = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_1FFFFC = target_node;
	direction_2 = direction;
	entity_ai = ai_data;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	attach_flags_2 = attach_flags;
	stack_200000 = eax;
	if (EntityAI_path(entity_ai) == target_node)
	{
		eax = direction;
		if (eax != 1u)
		{
			if (eax == 0xFFFFFFFFu)
			{
				eax = EntityAI_state_flags(entity_ai);
				if (((eax >> 8) & 2u) != 0u)
				{
					if ((((eax ^ attach_flags_2) >> 8) & 4u) == 0u && (((eax ^ attach_flags_2) >> 8) & 8u) == 0u && (((eax ^ attach_flags_2) >> 8) & 0x10u) == 0u)
					{
						eax ^= attach_flags_2;
						if ((eax & 0x20000u) == 0u)
							return eax;
					}
				}
			}
		}
		else
		{
			eax = EntityAI_state_flags(entity_ai);
			if (((eax >> 8) & 2u) == 0u)
			{
				if ((((eax ^ attach_flags_2) >> 8) & 4u) == 0u && (((eax ^ attach_flags_2) >> 8) & 8u) == 0u && (((eax ^ attach_flags_2) >> 8) & 0x10u) == 0u)
				{
					eax ^= attach_flags_2;
					if ((eax & 0x20000u) == 0u)
						return eax;
				}
			}
		}
	}
	ebp = 0u;
	EntityAI_route_start(entity_ai)[0] = 0.0f;
	EntityAI_route_start(entity_ai)[1] = 0.0f;
	EntityAI_route_start(entity_ai)[2] = 0.0f;
	x86_rep_stos32(entity_ai + 0xE4u, 0u, 0x64u);
	EntityAI_route_count(entity_ai) = 0;
	EntityAI_route_cost(entity_ai) = 0.0f;
	EntityAI_route_found(entity_ai) = 0u;
	EntityAI_route_index(entity_ai) = 0;
	AIActionStop(eax, entity_ai);
	if (EntityAI_path(entity_ai) != 0u)
		AILeavePath(entity_ai);
	eax = stack_1FFFFC;
	if (eax == ebp)
		return eax;
	own_part = NodeGetOwnPart(eax);
	own_part_2 = own_part;
	eax = direction_2;
	EntityAI_path(entity_ai) = stack_1FFFFC;
	if (eax != 1u)
	{
		if (eax == 0xFFFFFFFFu)
		{
			eax = EntityAI_state_flags(entity_ai);
			EntityAI_path_node(entity_ai) = MEM32(own_part_2) - 1u;
			eax |= 0x200u;
			EntityAI_state_flags(entity_ai) = eax;
		}
	}
	else
	{
		eax = EntityAI_state_flags(entity_ai);
		EntityAI_path_node(entity_ai) = ebp;
		eax &= ~0x200u;
		EntityAI_state_flags(entity_ai) = eax;
	}
	MEM32(own_part_2 + 0x38u) = MEM32(own_part_2 + 0x38u) + 1u;
	state_flags_ptr = entity_ai + 4u;
	FlagsSetMask(state_flags_ptr, 0x400u, attach_flags_2 & 0x400u);
	FlagsSetMask(state_flags_ptr, 0x800u, attach_flags_2 & 0x800u);
	FlagsSetMask(state_flags_ptr, 0x1000u, attach_flags_2 & 0x1000u);
	if ((attach_flags_2 & 0x20000u) != 0u || (MEM8(own_part_2 + 0x2Cu) & 2u) != 0u)
		eax = 1u;
	else
		eax = 0u;
	FlagsSetMask(state_flags_ptr, 0x20000u, eax);
	FlagsSetMask(state_flags_ptr, 0x800000u, attach_flags_2 & 0x800000u);
	FlagsSetMask(state_flags_ptr, 0x1000000u, attach_flags_2 & 0x1000000u);
	eax = 0u;
	stack = 0u;
	stack_14 = 0x501502F9u;
	stack_18 = 0u;
	if ((int32_t)MEM32(own_part_2) <= 0)
	{
		if (MEM32(entity_ai + 0xC8u) != MEM32(entity_ai + 0xD0u))
			MEM32(state_flags_ptr) = MEM32(state_flags_ptr) | 0x100u;
		return eax;
	}
	edx = stack_200000 + 8u;
	saved_edx = edx;
	stack_200000 = eax;
	for (;;)
	{
		ebx = MEM32(own_part_2 + 8u) + eax;
		ecx = edx;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_1FFFFC = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		EntityLineOfSightClear(edx, MEM32(own_part_2 + 8u) + eax, MEM32(entity_ai + 0x44u), 0u, float_to_bits((float)x87_round(x87_float(stack_1FFFFC) + 1.0)), 0u, &line_clear, &ignored_4, &entity_ai);
		if (line_clear != 0u && x87_float(stack_1FFFFC) < x87_float(stack_14))
		{
			stack_14 = stack_1FFFFC;
			stack = stack_18;
		}
		ecx = MEM32(own_part_2);
		edx = stack_200000 + 0x20u;
		eax = stack_18 + 1u;
		stack_18 = eax;
		stack_200000 = edx;
		if ((int32_t)ecx <= (int32_t)eax)
			break;
		eax = edx;
		edx = saved_edx;
	}
	eax = stack;
	if ((int32_t)ecx <= (int32_t)eax)
	{
		if (MEM32(entity_ai + 0xC8u) != MEM32(entity_ai + 0xD0u))
			MEM32(state_flags_ptr) = MEM32(state_flags_ptr) | 0x100u;
		return eax;
	}
	eax = AISetPathNode(entity_ai, own_part_2, eax);
	if (MEM32(entity_ai + 0xC8u) != MEM32(entity_ai + 0xD0u))
		MEM32(state_flags_ptr) = MEM32(state_flags_ptr) | 0x100u;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
	float at_C;
	float y;
	float z;
	uint8_t gap_18[4000];
	uint32_t at_FB8[4];
} AIFindRouteToPoint_Locals;

/* Gives an AI a route through the path graph to a point: from the node nearest it (or the one it heads
   to) to the node nearest the point; a route that already ends there just goes on to its next node. */
void AIFindRouteToPoint(uint32_t ai, uint32_t point)
{
	AIFindRouteToPoint_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, owner = 0, route_count = 0, route_index = 0, vector3 = 0;
	uint32_t goal_node = 0;
	uint32_t t1 = 0;
	float position = 0, position_3 = 0, y = 0, z = 0;

	g_esp = g_esp - 0xFD0u;
	frame = g_esp;
	local = (AIFindRouteToPoint_Locals *)XBOX_PTR(frame);
	esi = ai;
	owner = EntityAI_owner(esi);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &ignored, &ignored_2, &ignored_3);
	eax = PathNodeFindNearest(point);
	ecx = eax;
	route_count = EntityAI_route_count(esi);
	ebx = 0u;
	goal_node = ecx;
	if ((int32_t)route_count > 0 && ecx == (uint32_t)EntityAI_route_nodes(esi)[(int32_t)(route_count - 1)])
	{
		route_index = EntityAI_route_index(esi);
		if ((int32_t)(route_count - 1u) <= (int32_t)route_index)
		{
			g_esp = g_esp + 0xFD0u;
			return;
		}
		EntityAI_route_index(esi) = route_index + 1u;
		g_esp = g_esp + 0xFD0u;
		return;
	}
	if (EntityAI_route_found(esi) != ebx)
	{
		route_index = EntityAI_route_index(esi);
		if ((int32_t)ebx <= (int32_t)route_index && (int32_t)ebx < (int32_t)route_count && (int32_t)route_index < (int32_t)route_count)
		{
			edx = EntityAI_route_nodes(esi)[(int32_t)route_index];
			esi += 0xD8u;
			MEM32(esi) = ebx;
			MEM32(esi + 4u) = ebx;
			MEM32(esi + 8u) = ebx;
			x86_rep_stos32(esi + 0xCu, 0u, 0x64u);
			x86_rep_stos32(frame + 0x18u, 0u, 0x3E8u);
			local->at_FB8[2] = 0u;
			vector3 = point;
			MEM32(esi + 0x19Cu) = ebx;
			MEM32(esi + 0x1A4u) = ebx;
			MEM32(esi + 0x1A8u) = ebx;
			MEM32(esi + 0x1A0u) = ebx;
			local->at_C = Vector3_x(vector3);
			y = Vector3_y(vector3);
			z = Vector3_z(vector3);
			local->y = y;
			local->at_FB8[0] = ebx;
			local->at_FB8[3] = ebx;
			local->at_FB8[1] = ebx;
			local->z = z;
			eax = PathFindNodeRoute(frame + 0xCu, edx, goal_node);
			local->at_FB8[3] = eax;
			PathFindRouteCopyToEntity(frame + 0xCu, esi);
			g_esp = g_esp + 0xFD0u;
			return;
		}
	}
	owner = EntityAI_owner(esi);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored_2, &ignored_3);
	else
		entity = GameObjectLastObject;
	position = Entity_position(entity)[0];
	owner = EntityAI_owner(esi);
	local->at_0[0] = position;
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored_2, &ignored_3);
	else
		entity = GameObjectLastObject;
	position_3 = Entity_position(entity)[1];
	owner = EntityAI_owner(esi);
	t1 = GameObjectLastHandle;
	local->at_0[1] = position_3;
	if (owner != t1)
		GameObjectFromHandle(owner, &entity, &ignored_2, &ignored_3);
	else
		entity = GameObjectLastObject;
	local->at_0[2] = Entity_position(entity)[2];
	eax = PathNodeFindNearest(frame);
	edx = eax;
	esi += 0xD8u;
	MEM32(esi) = ebx;
	MEM32(esi + 4u) = ebx;
	MEM32(esi + 8u) = ebx;
	x86_rep_stos32(esi + 0xCu, 0u, 0x64u);
	x86_rep_stos32(frame + 0x18u, 0u, 0x3E8u);
	local->at_FB8[2] = 0u;
	vector3 = point;
	MEM32(esi + 0x19Cu) = ebx;
	MEM32(esi + 0x1A4u) = ebx;
	MEM32(esi + 0x1A8u) = ebx;
	MEM32(esi + 0x1A0u) = ebx;
	local->at_C = Vector3_x(vector3);
	y = Vector3_y(vector3);
	z = Vector3_z(vector3);
	local->y = y;
	local->at_FB8[0] = ebx;
	local->at_FB8[3] = ebx;
	local->at_FB8[1] = ebx;
	local->z = z;
	eax = PathFindNodeRoute(frame + 0xCu, edx, goal_node);
	local->at_FB8[3] = eax;
	PathFindRouteCopyToEntity(frame + 0xCu, esi);
	g_esp = g_esp + 0xFD0u;
}

typedef volatile struct
{
	uint32_t at_0[6];
} CameraNodeDraw_Locals;

/* A CameraNode's draw: its children, then a green box with an arrow that shows where it faces. */
void CameraNodeDraw(uint32_t object, uint32_t data, uint32_t node_handle, uint32_t sender)
{
	CameraNodeDraw_Locals *local = NULL;
	uint32_t ebx = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, sender_2 = 0;
	uint32_t node_handle_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (CameraNodeDraw_Locals *)XBOX_PTR(frame);
	node_handle_2 = node_handle;
	sender_2 = sender;
	ebx = object;
	GameObjectSendMessageToChildren(node_handle, data, &ignored, &ignored_2);
	edi = ebx + 0x7Cu;
	ebx += 0x88u;
	local->at_0[0] = 0xBF800000u;
	local->at_0[1] = 0xBF800000u;
	local->at_0[2] = 0xBF800000u;
	local->at_0[3] = 0x3F800000u;
	local->at_0[4] = 0x3F800000u;
	local->at_0[5] = 0x3F800000u;
	IndexedLineListDrawTransformed(frame, 0xFF00B400u, ebx, edi, &ignored, &ignored_2);
	NodeDrawFacingArrow(node_handle_2, frame, 0xFF00B400u);
	if (sender_2 == 0u)
		IndexedLineListDrawScaled(data, ebx, edi, 0x40400000u);
	g_esp = g_esp + 0x18u;
}

/* A camera node that is on was moved: copies its position to CameraNodeTransform, and its matrix when it
   neither looks at a target nor follows the player. */
void CameraNodeCopyTransform(uint32_t object)
{
	if ((uint32_t)Node_state(object) == 1u)
	{
		CameraTransform_position_x(CameraNodeTransform_VA) = Node_position(object)[0];
		CameraTransform_position_y(CameraNodeTransform_VA) = Node_position(object)[1];
		CameraTransform_position_z(CameraNodeTransform_VA) = Node_position(object)[2];
		if (CameraNode_follow_player(object) == 0u && CameraNode_target(object) == 0u)
		{
			CameraTransform_rotation_00(CameraNodeTransform_VA) = Node_rotation(object)[0];
			CameraTransform_rotation_01(CameraNodeTransform_VA) = Node_rotation(object)[1];
			CameraTransform_rotation_02(CameraNodeTransform_VA) = Node_rotation(object)[2];
			CameraTransform_rotation_10(CameraNodeTransform_VA) = Node_rotation(object)[3];
			CameraTransform_rotation_11(CameraNodeTransform_VA) = Node_rotation(object)[4];
			CameraTransform_rotation_12(CameraNodeTransform_VA) = Node_rotation(object)[5];
			CameraTransform_rotation_20(CameraNodeTransform_VA) = Node_rotation(object)[6];
			CameraTransform_rotation_21(CameraNodeTransform_VA) = Node_rotation(object)[7];
			CameraTransform_rotation_22(CameraNodeTransform_VA) = Node_rotation(object)[8];
		}
	}
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0;
	union { uint32_t u; float f; } at_4;
	union { uint32_t u; float f; } at_8;
	uint32_t at_C;
	uint32_t at_10;
	uint32_t at_14;
} CameraNodeBuildTransform_Locals;

/* Builds CameraNodeTransform from a camera node: at its position, looking at its target plus
   target_offset or at the first player's entity (follow_player), the node turned to match; with neither,
   the node's own matrix. */
void CameraNodeBuildTransform(uint32_t camera_node, uint32_t arg0)
{
	CameraNodeBuildTransform_Locals *local = NULL;
	uint32_t answered = 0, camera_node_2 = 0, carried_object = 0, carried_object_2 = 0, eax = 0, ebx = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, player = 0, player_2 = 0, player_handle = 0, position = 0, rotation_angles = 0, target = 0, target_offset = 0, target_offset_2 = 0;
	uint32_t position_3 = 0, saved_arg0 = 0;
	float target_offset_3 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	frame = g_esp;
	local = (CameraNodeBuildTransform_Locals *)XBOX_PTR(frame);
	saved_arg0 = arg0;
	camera_node_2 = camera_node;
	position = camera_node_2 + 0x7Cu;
	position_3 = position;
	CameraTransform_position_x(CameraNodeTransform_VA) = MEMF(position);
	CameraTransform_position_y(CameraNodeTransform_VA) = Node_position(camera_node_2)[1];
	CameraTransform_position_z(CameraNodeTransform_VA) = Node_position(camera_node_2)[2];
	target = CameraNode_target(camera_node_2);
	if (target == 0u || CameraNode_follow_player(camera_node_2) != 0u)
	{
		if (CameraNode_follow_player(camera_node_2) == 0u)
		{
			CameraTransform_rotation_00(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[0];
			CameraTransform_rotation_01(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[1];
			CameraTransform_rotation_02(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[2];
			CameraTransform_rotation_10(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[3];
			CameraTransform_rotation_11(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[4];
			CameraTransform_rotation_12(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[5];
			CameraTransform_rotation_20(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[6];
			CameraTransform_rotation_21(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[7];
			CameraTransform_rotation_22(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[8];
			g_esp = g_esp + 0x48u;
			return;
		}
		player_handle = Players(0);
		if (player_handle == 0u)
		{
			CameraTransform_rotation_00(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[0];
			CameraTransform_rotation_01(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[1];
			CameraTransform_rotation_02(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[2];
			CameraTransform_rotation_10(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[3];
			CameraTransform_rotation_11(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[4];
			CameraTransform_rotation_12(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[5];
			CameraTransform_rotation_20(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[6];
			CameraTransform_rotation_21(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[7];
			CameraTransform_rotation_22(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[8];
			g_esp = g_esp + 0x48u;
			return;
		}
		edx = GameObjectLastHandle;
		if (player_handle != edx)
		{
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			player_handle = Players(0);
			edx = GameObjectLastHandle;
			player_2 = GameObjectLastObject;
		}
		else
		{
			player_2 = GameObjectLastObject;
			player = player_2;
		}
		if (player == 0u)
		{
			CameraTransform_rotation_00(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[0];
			CameraTransform_rotation_01(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[1];
			CameraTransform_rotation_02(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[2];
			CameraTransform_rotation_10(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[3];
			CameraTransform_rotation_11(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[4];
			CameraTransform_rotation_12(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[5];
			CameraTransform_rotation_20(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[6];
			CameraTransform_rotation_21(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[7];
			CameraTransform_rotation_22(CameraNodeTransform_VA) = Node_rotation(camera_node_2)[8];
			g_esp = g_esp + 0x48u;
			return;
		}
		if (player_handle != edx)
		{
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			player_handle = Players(0);
			edx = GameObjectLastHandle;
			player_2 = GameObjectLastObject;
		}
		else
			player = player_2;
		if (Player_entity_handle(player) != edx)
		{
			if (player_handle != edx)
				GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			else
				player = player_2;
			GameObjectFromHandle(Player_entity_handle(player), &eax, &ignored, &ignored_2);
		}
		else
			eax = player_2;
		local->at_0.u = 0u;
		local->at_4.u = 0x3F800000u;
		local->at_8.u = 0u;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		VectorAdd(frame + 0xCu, eax + 8u, camera_node_2 + 0xD4u);
		CameraBuildLookAt(CameraNodeTransform_VA, CameraNodeTransform_VA, frame + 0xCu, frame);
		MatrixGetHeadingPitchRoll(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), frame + 0xCu, frame + 0x10u, frame + 0x14u);
		ebx = frame + 0xCu;
		rotation_angles = camera_node_2 + 0xACu;
		eax = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(rotation_angles + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(rotation_angles + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(rotation_angles));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		GameObjectSetPlacement(saved_arg0, frame, position_3);
		g_esp = g_esp + 0x48u;
		return;
	}
	target_offset_3 = CameraNode_target_offset(camera_node_2)[0];
	target_offset_2 = camera_node_2 + 0xD4u;
	local->at_4.f = CameraNode_target_offset(camera_node_2)[1];
	local->at_0.f = target_offset_3;
	target_offset_3 = CameraNode_target_offset(camera_node_2)[2];
	local->at_C = 0u;
	local->at_10 = 0x3F800000u;
	local->at_14 = 0u;
	local->at_8.f = target_offset_3;
	if ((target & 0x3F800u) != 0x800u)
	{
		if (target != GameObjectLastHandle)
			GameObjectFromHandle(target, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
		{
			ebx = eax + 0x7Cu;
			target_offset = target_offset_2;
			eax = frame;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(target_offset + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(target_offset + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(target_offset));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t2;
		}
	}
	else
	{
		PlayerStandInEntityNodeGetObject(target, &carried_object, &ignored);
		carried_object_2 = carried_object;
		if (carried_object_2 != GameObjectLastHandle)
			GameObjectFromHandle(carried_object_2, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		x86_rep_stos32(frame + 0x18u, 0u, 0xCu);
		GameObjectSendMessage(0xF003u, saved_arg0, carried_object_2, frame + 0x18u, 0x30u, 0u, &answered, &ignored, &ignored_2);
		if (answered != 0u)
			VectorAdd(frame, frame + 0x3Cu, target_offset_2);
	}
	CameraBuildLookAt(CameraNodeTransform_VA, CameraNodeTransform_VA, frame, frame + 0xCu);
	MatrixGetHeadingPitchRoll(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), frame, frame + 4u, frame + 8u);
	ebx = frame;
	rotation_angles = camera_node_2 + 0xACu;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(rotation_angles + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(rotation_angles + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(rotation_angles));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	esi = saved_arg0;
	GameObjectSetPlacement(esi, frame + 0xCu, position_3);
	NodeSendMoved(esi);
	g_esp = g_esp + 0x48u;
}

/* Enables or greys out an entry of a menu list (MenuListScreen.enabled and its label); if the cursor is
   on it, the cursor moves one entry off. */
void MenuListScreenSetEntryEnabled(uint32_t object_handle, uint32_t index, uint32_t value, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index_2 = 0, menu_list_screen = 0, menu_list_screen_handle = 0;

	eax = GameObjectLastHandle;
	menu_list_screen_handle = object_handle;
	if (menu_list_screen_handle != eax)
	{
		GameObjectFromHandle(menu_list_screen_handle, &eax, &ignored, &ignored_2);
		menu_list_screen = eax;
	}
	else
		menu_list_screen = GameObjectLastObject;
	index_2 = index;
	if ((int32_t)index_2 >= 0 || (int32_t)index_2 < MenuListScreen_count(menu_list_screen))
	{
		eax = value;
		if (MenuListScreen_enabled(menu_list_screen)[(int32_t)index_2] == eax)
		{
			*p_eax = eax;
			return;
		}
		MenuListScreen_enabled(menu_list_screen)[(int32_t)index_2] = eax;
		TextLabelElementSetEnabled(MenuListScreen_labels(menu_list_screen)[(int32_t)index_2], eax);
		eax = MenuListScreen_selected(menu_list_screen);
		if (eax != index_2)
		{
			*p_eax = eax;
			return;
		}
		if ((int32_t)eax > 0)
		{
			MenuListScreen_selected(menu_list_screen) = eax - 1u;
			*p_eax = eax;
			MenuListScreenRefresh(menu_list_screen_handle, menu_list_screen, p_eax, &ignored_3, p_ebp);
			return;
		}
		MenuListScreen_selected(menu_list_screen) = eax + 1u;
		*p_eax = eax;
		MenuListScreenRefresh(menu_list_screen_handle, menu_list_screen, p_eax, &ignored_3, p_ebp);
		return;
	}
	*p_eax = eax;
}

/* Lets the story mode menu be answered again: accepted back to 0 and its list's choice cleared
   (MenuListScreenClearChosen). */
uint32_t StoryModeMenuScreenClearChoice(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, story_mode_menu_screen = 0, story_mode_menu_screen_handle = 0;

	story_mode_menu_screen_handle = object_handle;
	if (story_mode_menu_screen_handle != GameObjectLastHandle)
		GameObjectFromHandle(story_mode_menu_screen_handle, &story_mode_menu_screen, &ignored, &ignored_2);
	else
		story_mode_menu_screen = GameObjectLastObject;
	StoryModeMenuScreen_accepted(story_mode_menu_screen) = 0u;
	return MenuListScreenClearChosen(StoryModeMenuScreen_list(story_mode_menu_screen));
}

typedef volatile struct
{
	uint32_t at_0;
	float x;
	float y;
	float z;
	uint32_t at_10[3];
} SceneObjectSendUserMessage_Locals;

/* Tells the object behind a scene object that something ran into it (message 0xF002), with who it was,
   its velocity and the direction of the contact. */
void SceneObjectSendUserMessage(uint32_t sender, uint32_t hit, uint32_t scene_object, uint32_t hit_position)
{
	SceneObjectSendUserMessage_Locals *local = NULL;
	uint32_t ecx = 0, esi = 0, frame = 0, hit_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, user = 0, user_2 = 0, vector3 = 0;
	uint32_t sender_3 = 0;
	float y = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (SceneObjectSendUserMessage_Locals *)XBOX_PTR(frame);
	sender_3 = sender;
	user = vcSceneObjectGetUser(scene_object);
	user_2 = user;
	if (user_2 != 0u)
	{
		x86_rep_stos32(frame, 0u, 7u);
		hit_2 = hit;
		ecx = sender_3;
		local->at_10[0] = MEM32(hit_2 + 0x14u);
		esi = MEM32(hit_2 + 0x18u);
		local->at_10[2] = MEM32(hit_2 + 0x1Cu);
		vector3 = hit_position;
		local->at_10[1] = esi;
		local->x = Vector3_x(vector3);
		y = Vector3_y(vector3);
		local->z = Vector3_z(vector3);
		local->at_0 = ecx;
		local->y = y;
		GameObjectSendMessage(0xF002u, ecx, user_2, frame, 0x1Cu, 0u, &ignored, &ignored_2, &ignored_3);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Works out how an entity banks this frame: its roll_target (from turn, or a full roll when control_roll
   asks) and the change of roll_speed towards it. */
double EntityComputeRollAcceleration(uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t mass, uint32_t mode)
{
	uint32_t ecx = 0, edx = 0, entity_2 = 0, entity_spec = 0, flags_bits = 0, ignored = 0, ignored_2 = 0, motion_flags = 0, player = 0, player_2 = 0, player_handle = 0;
	uint32_t stack_18 = 0, entity_handle_2 = 0;
	float stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_1FFFF0 = 0, stack_1FFFFC = 0;
	uint32_t t1 = 0;
	double control_boost = 0, control_roll = 0, control_roll_2 = 0, f0 = 0, f1 = 0, roll_target = 0;

	entity_handle_2 = entity_handle;
	player_handle = Players(0);
	entity_2 = entity;
	f0 = (double)Entity_roll_angle(entity_2);
	stack_1FFFFC = (float)f0;
	stack_18 = 0u;
	if (player_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		f0 = stack_1FFFFC;
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	player_handle = Players(1);
	if (player_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		f0 = stack_1FFFFC;
	}
	else
		player = GameObjectLastObject;
	edx = 0u;
	if (mode != 2u)
		Entity_roll_target(entity_2) = 0.0f;
	else
	{
		ecx = entity_handle_2;
		if ((player_2 == edx || ecx != Player_entity_handle(player_2)) && (player == edx || ecx != Player_entity_handle(player)))
			Entity_roll_target(entity_2) = 0.0f;
		else
		{
			control_roll_2 = (double)Entity_control_roll(entity_2);
			motion_flags = Entity_motion_flags(entity_2) & ~0x30u;
			Entity_motion_flags(entity_2) = motion_flags;
			ecx = motion_flags;
			if (control_roll_2 == 0.0f)
				Entity_roll_target(entity_2) = (float)x87_round((double)Entity_turn(entity_2) * 6e+01);
			else
			{
				if (!((double)Entity_control_roll(entity_2) < 0.0f))
				{
					Entity_roll_target(entity_2) = 9e+01;
					ecx |= 0x20u;
				}
				else
				{
					Entity_roll_target(entity_2) = -9e+01;
					ecx |= 0x10u;
				}
				control_boost = (double)Entity_control_boost(entity_2);
				Entity_motion_flags(entity_2) = ecx;
				if (control_boost == 0.0f)
					Entity_control_roll(entity_2) = 0.0f;
			}
		}
	}
	if ((double)Entity_roll_target(entity_2) < 0.0001f && (double)Entity_roll_target(entity_2) > -0.0001f)
		Entity_roll_target(entity_2) = 0.0f;
	t1 = Entity_flags(entity_2) & 0x800u;
	flags_bits = t1;
	if (t1 != 0u)
		f0 = x87_round(f0 + 1.8e+02);
	if (f0 > 1.8e+02)
	{
		do
		{
			f0 = x87_round(f0 - 3.6e+02);
		} while (f0 > 1.8e+02);
	}
	if (f0 < -1.8e+02)
	{
		do
		{
			f0 = x87_round(f0 + 3.6e+02);
		} while (f0 < -1.8e+02);
	}
	if ((double)Entity_control_roll(entity_2) == 0.0f && (double)Entity_roll_speed(entity_2) == 0.0f)
	{
		f1 = x87_round(f0 - (double)Entity_roll_target(entity_2));
		stack_1FFFFC = (float)f1;
		if (f1 < 0.0001f && stack_1FFFFC > -0.0001f)
		{
			if ((double)Entity_control_roll(entity_2) != 0.0f || (double)Entity_roll_speed(entity_2) != 0.0f || !(stack_1FFFFC < 0.0001f) || !(stack_1FFFFC > -0.0001f))
			{
				f0 = x87_float(stack_18);
				return f0;
			}
			if (flags_bits == edx)
			{
				f0 = x87_float(0u);
				Entity_roll_angle(entity_2) = Entity_roll_target(entity_2);
				return f0;
			}
			roll_target = (double)Entity_roll_target(entity_2);
			if (!((double)Entity_roll_target(entity_2) > 0.0f))
			{
				Entity_roll_angle(entity_2) = (float)x87_round(roll_target + 1.8e+02);
				f0 = x87_float(0u);
				return f0;
			}
			Entity_roll_angle(entity_2) = (float)x87_round(roll_target - 1.8e+02);
			f0 = x87_float(0u);
			return f0;
		}
	}
	entity_spec = spec;
	stack = (float)FLOAT_AT(EntitySpec_roll_rate(entity_spec));
	stack_14 = (float)FLOAT_AT(EntitySpec_roll_thrust(entity_spec));
	stack_1FFFF0 = (float)FLOAT_AT(EntitySpec_roll_brake(entity_spec));
	if ((double)Entity_control_roll(entity_2) == 0.0f)
	{
		f1 = x87_round(f0 - (double)Entity_roll_target(entity_2));
		stack_1FFFFC = (float)f1;
		f1 = fabs(f1);
		stack_10 = (float)f1;
		f1 = x87_round(f1 * 0.05f);
		if (!(1.0 < f1))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = 0x3F800000u;
		if ((double)Entity_roll_speed(entity_2) != 0.0f)
		{
			if (!((double)Entity_roll_speed(entity_2) < 0.0f))
				control_roll = 1.0;
			else
				control_roll = -1.0;
			f1 = fabs((double)Entity_roll_speed(entity_2));
			stack_C = (float)f1;
			stack_8 = (float)x87_round(x87_round(f1 / stack_1FFFF0) * x87_float(mass));
			if (!(x87_round(x87_round(x87_round(FLOAT_AT(EntitySpec_roll_angle(entity_spec)) * control_roll) - stack_1FFFFC) / (double)Entity_roll_speed(entity_2)) < stack_8))
			{
				if (x87_round(stack_1FFFFC * control_roll) < 0.0f && x87_round(x87_round(stack_10 - 2.0) / stack_C) > stack_8)
					Entity_control_roll(entity_2) = (float)x87_round(control_roll * x87_float(stack_18));
			}
			else
				Entity_control_roll(entity_2) = (float)control_roll;
		}
		else if (!(f0 > (double)Entity_roll_target(entity_2)))
			Entity_control_roll(entity_2) = (float)x87_round(1.0 * x87_float(stack_18));
		else
			Entity_control_roll(entity_2) = (float)x87_round(-1.0 * x87_float(stack_18));
	}
	f0 = x87_round(x87_round(x87_round(x87_round(stack * (double)Entity_control_roll(entity_2)) - (double)Entity_roll_speed(entity_2)) * x87_float(mass)) * 30.30303f);
	stack_18 = float_to_bits((float)f0);
	if (!(x87_round(f0 * (double)Entity_roll_speed(entity_2)) >= 0.0f))
	{
		f0 = -stack_1FFFF0;
		if (x87_float(stack_18) < f0)
		{
			f0 = (float)f0;
			return f0;
		}
		if (x87_float(stack_18) > stack_1FFFF0)
			stack_18 = float_to_bits(stack_1FFFF0);
		f0 = x87_float(stack_18);
		return f0;
	}
	f0 = -stack_14;
	if (x87_float(stack_18) < f0)
	{
		f0 = (float)f0;
		return f0;
	}
	if (!(x87_float(stack_18) > stack_14))
	{
		f0 = x87_float(stack_18);
		return f0;
	}
	f0 = stack_14;
	return f0;
}

/* A LightNode's start: copies the template and takes the start record's light, or makes a white vcLight
   of range 1000. */
void LightNodeInit(uint32_t handle, uint32_t template, uint32_t object)
{
	uint32_t argument = 0, eax = 0, light = 0, object_handle = 0;

	NodeInitFromStart(handle, template);
	argument = NodeStart_argument(template);
	if (argument != 0u)
	{
		if ((int32_t)argument > 0)
		{
			light = vcObjectAddRef(argument);
			LightNode_light(object) = light;
		}
		Node_flags(object) |= 0x40u;
		return;
	}
	object_handle = vcObjectCreate(3u);
	LightNode_light(object) = object_handle;
	if (object_handle == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax == 0u)
		{
			Node_flags(object) |= 0x40u;
			return;
		}
		MEM32(eax) = 0x3F800000u;
		MEM32(eax + 4u) = 0x3F800000u;
		MEM32(eax + 8u) = 0x3F800000u;
		MEM32(eax + 0x18u) = 0x447A0000u;
		MEM32(eax + 0x24u) = 4u;
		Node_flags(object) |= 0x40u;
		return;
	}
	if (object_handle == 0u || (object_handle & ~0xFFFFFFu) != 0u)
	{
		Node_flags(object) |= 0x40u;
		return;
	}
	vcObjectCacheHandle = object_handle;
	eax = MEM32((object_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(object_handle >> 16)));
	vcObjectCacheData = eax;
	if (eax == 0u)
	{
		Node_flags(object) |= 0x40u;
		return;
	}
	MEM32(eax) = 0x3F800000u;
	MEM32(eax + 4u) = 0x3F800000u;
	MEM32(eax + 8u) = 0x3F800000u;
	MEM32(eax + 0x18u) = 0x447A0000u;
	MEM32(eax + 0x24u) = 4u;
	Node_flags(object) |= 0x40u;
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C[3];
	float at_18[6];
	uint8_t gap_30[24];
	uint32_t at_48[9];
} LightNodeDraw_Locals;

/* A LightNode's draw, in its light's colour: a line and a box for a directional light, four circles for
   the others. */
void LightNodeDraw(uint32_t light_node, uint32_t data, uint32_t draw_data)
{
	LightNodeDraw_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, light = 0, light_node_2 = 0, radius = 0, vc_light = 0;
	uint32_t center = 0, stack = 0, stack_78 = 0, stack_7C = 0, stack_80 = 0, draw_data_2 = 0;
	uint32_t t2 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x6Cu;
	frame = g_esp;
	local = (LightNodeDraw_Locals *)XBOX_PTR(frame);
	draw_data_2 = draw_data;
	light_node_2 = light_node;
	GameObjectSendMessageToChildren(draw_data, data, &ignored, &ignored_2);
	light = LightNode_light(light_node_2);
	if (light != vcObjectCacheHandle)
	{
		if (light == 0u || (light & ~0xFFFFFFu) != 0u)
			ebp = 0u;
		else
		{
			vcObjectCacheHandle = light;
			vc_light = MEM32((light & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(light >> 16)));
			vcObjectCacheData = vc_light;
			ebp = vc_light;
		}
	}
	else
		ebp = vcObjectCacheData;
	edi = (((((uint8_t)x87_ftol(x87_round(FLOAT_AT(ebp) * 255.0)) | 0xFFFFFF00u) << 8) | (uint8_t)x87_ftol(x87_round(FLOAT_AT(ebp + 4u) * 255.0))) << 8) | (uint8_t)x87_ftol(x87_round(FLOAT_AT(ebp + 8u) * 255.0));
	if ((MEM8(vcLight_flags_VA(ebp)) & 8u) == 0u)
	{
		local->at_0[0] = 0u;
		local->at_0[1] = 0x3F800000u;
		local->at_0[2] = 0u;
		MatrixSetEulerAngles(frame + 0x48u, 0u, 0x42480000u, 0u);
		stack = frame;
		stack_78 = frame + 0x48u;
		stack_7C = frame + 0xCu;
		center = light_node_2 + 0x7Cu;
		stack_80 = 4u;
		do
		{
			eax = stack_7C;
			ebx = stack_78;
			ecx = stack;
			f1 = x87_round(x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
			t1 = x87_round(x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
			MEMF(eax) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u)) + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			ecx = local->at_C[1];
			edx = local->at_C[2];
			local->at_0[0] = local->at_C[0];
			local->at_0[1] = ecx;
			radius = MEM32(ebp + 0x18u);
			local->at_0[2] = edx;
			NodeDrawCircle(draw_data_2, center, radius, edi, frame, &ignored, &ignored_2);
			t2 = stack_80;
			stack_80 = t2 - 1u;
		} while (t2 != 1u);
		g_esp = g_esp + 0x6Cu;
		return;
	}
	edx = data + 4u;
	ebp += 0xCu;
	stack_80 = float_to_bits((float)x87_round(FLOAT_AT(data + 0x10u) * 0.33333334f));
	ebx = ebp;
	ecx = edx;
	eax = frame + 0xCu;
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_80)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_80)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_80)) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t3;
	MEMF(eax + 4u) = (float)t4;
	stack = float_to_bits((float)x87_round(FLOAT_AT(data + 0x10u) * -0.33333334f));
	ebx = ebp;
	ecx = edx;
	eax = frame;
	t5 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack)) + FLOAT_AT(ecx));
	t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack)) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t5;
	MEMF(eax + 4u) = (float)t6;
	LineVerticesDrawTransformed(frame + 0xCu, frame, edi, 0u, 0u, &ignored, &ignored_2);
	f0 = x87_round(FLOAT_AT(data + 0x10u) * 0.01f);
	f1 = -f0;
	local->at_18[0] = (float)f1;
	local->at_18[1] = (float)f1;
	local->at_18[2] = (float)f1;
	local->at_48[0] = 0x3F800000u;
	local->at_18[3] = (float)f0;
	local->at_48[1] = 0u;
	local->at_18[4] = (float)f0;
	local->at_48[2] = 0u;
	local->at_18[5] = (float)f0;
	local->at_48[3] = 0u;
	local->at_48[4] = 0x3F800000u;
	local->at_48[5] = 0u;
	local->at_48[6] = 0u;
	local->at_48[7] = 0u;
	local->at_48[8] = 0x3F800000u;
	BoundingBoxTransformByMatrix(frame + 0x30u, frame + 0x18u, frame + 0x48u, frame);
	IndexedLineListDrawTransformed(frame + 0x30u, edi, 0u, 0u, &ignored, &ignored_2);
	g_esp = g_esp + 0x6Cu;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t owner;    /* the handle of an Entity */
	uint8_t gap_8[40];
	uint32_t owner_2;    /* the handle of an Entity */
	float at_34;
	uint32_t at_38;
	float x;
	float y;
	float z;
	float at_48[3];
} MacIICannonWeaponImpact_Locals;

/* A Mac II cannon shell's landing: damages what it hit and what is around it, lets the AIs near notice,
   and makes the blast by what it struck. */
uint32_t MacIICannonWeaponImpact(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t object_handle)
{
	MacIICannonWeaponImpact_Locals *local = NULL;
	uint32_t eax = 0, ecx = 0, edi = 0, entity = 0, frame = 0, hit_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mac_ii_cannon_weapon = 0, mac_ii_cannon_weapon_2 = 0, mac_ii_cannon_weapon_handle = 0, owner = 0, owner_3 = 0, user = 0, user_2 = 0, vector3 = 0;
	uint32_t inner_radius = 0, outer_radius = 0, object_handle_2 = 0;
	float x = 0, y = 0;
	double f0 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (MacIICannonWeaponImpact_Locals *)XBOX_PTR(frame);
	object_handle_2 = object_handle;
	mac_ii_cannon_weapon_handle = object_handle;
	if (mac_ii_cannon_weapon_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(mac_ii_cannon_weapon_handle, &mac_ii_cannon_weapon, &ignored, &ignored_2);
		mac_ii_cannon_weapon_2 = mac_ii_cannon_weapon;
	}
	else
		mac_ii_cannon_weapon_2 = GameObjectLastObject;
	inner_radius = HitRadialInnerRadius_BITS;
	outer_radius = HitRadialOuterRadius_BITS;
	if (mac_ii_cannon_weapon_2 == 0u)
	{
		g_esp = g_esp + 0x54u;
		return 0u;
	}
	hit_2 = hit;
	user = vcSceneObjectGetUser(MEM32(hit_2 + 0xCu));
	user_2 = user;
	if (user_2 != 0u)
	{
		owner_3 = Weapon_owner(mac_ii_cannon_weapon_2);
		x86_rep_stos32(frame + 0x2Cu, 0u, 0xAu);
		f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(mac_ii_cannon_weapon_2)));
		local->at_38 = MEM32(hit_2 + 0xCu);
		vector3 = hit_position;
		x = Vector3_x(vector3);
		local->owner_2 = owner_3;
		y = Vector3_y(vector3);
		local->z = Vector3_z(vector3);
		vector3 = hit_direction;
		local->x = x;
		local->at_34 = (float)f0;
		local->at_48[0] = (float)-(double)Vector3_x(vector3);
		f0 = -(double)Vector3_y(vector3);
		local->y = y;
		local->at_48[1] = (float)f0;
		local->at_48[2] = (float)-(double)Vector3_z(vector3);
		GameObjectSendMessage(0xF001u, 0u, user_2, frame + 0x2Cu, 0x28u, 0u, &ignored_3, &ignored, &ignored_2);
	}
	ecx = GameObjectLastHandle;
	local->at_0 = user_2;
	local->owner = Weapon_owner(mac_ii_cannon_weapon_2);
	owner = Weapon_owner(mac_ii_cannon_weapon_2);
	if (owner != ecx)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	edi = hit_2 + 0x20u;
	GameObjectsSendRadialMessage(Weapon_owner(mac_ii_cannon_weapon_2), entity, edi, float_to_bits((float)FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(mac_ii_cannon_weapon_2)))), inner_radius, outer_radius, frame, 2u, 0u);
	AIAlertNearPoint(object_handle_2, Weapon_owner(mac_ii_cannon_weapon_2), edi, float_to_bits((float)FLOAT_AT(WeaponSpec_alert_radius(Weapon_weapon_spec(mac_ii_cannon_weapon_2)))));
	OrthonormalBasisBuildFromDirection(frame + 8u, hit_2 + 0x14u, &ignored_3, &ignored);
	eax = MEM16(hit_2 + 0xEu);
	if (eax != 0xEu)
	{
		if (eax == 0x13u)
		{
			g_esp = g_esp + 0x54u;
			return 1u;
		}
		EffectCreateInstance(1u, 0u, 0xFFFFFFFFu, 0u, edi, frame + 8u, 0u, &ignored_3, &ignored);
		g_esp = g_esp + 0x54u;
		return 1u;
	}
	EffectCreateInstance(1u, 0u, 0xFFFFFFFFu, 0u, edi, frame + 8u, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, edi, frame + 8u, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, edi, frame + 8u, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x54u;
	return 1u;
}

/* Puts a trigger at the end of its owner's list of triggers and records the owner in it. */
void GameObjectListAdd(uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, object = 0, parent_handle_2 = 0, previous_listed = 0, trigger = 0, trigger_2 = 0, trigger_handle = 0;
	uint32_t parent_handle_3 = 0;

	parent_handle_3 = parent_handle;
	parent_handle_2 = parent_handle;
	trigger_handle = child_handle;
	if (parent_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(parent_handle_2, &object, &ignored, &ignored_2);
		ebx = object;
	}
	else
		ebx = GameObjectLastObject;
	if (trigger_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(trigger_handle, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	eax = 0u;
	if (ebx == 0u || trigger_2 == eax)
		return;
	previous_listed = MEM32(ebx + 0x34u);
	if (previous_listed == eax)
	{
		MEM32(ebx + 0x34u) = trigger_handle;
		Trigger_previous_listed(trigger_2) = eax;
		Trigger_next_listed(trigger_2) = eax;
		Trigger_owner(trigger_2) = parent_handle_3;
		return;
	}
	if (previous_listed == trigger_handle)
	{
		Trigger_owner(trigger_2) = parent_handle_3;
		return;
	}
	for (;;)
	{
		if (previous_listed != GameObjectLastHandle)
			GameObjectFromHandle(previous_listed, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 0x38u);
		if (ecx == 0u)
			break;
		previous_listed = ecx;
	}
	MEM32(eax + 0x38u) = trigger_handle;
	Trigger_previous_listed(trigger_2) = previous_listed;
	Trigger_next_listed(trigger_2) = 0u;
	Trigger_owner(trigger_2) = parent_handle_3;
}

/* Takes a trigger out of its owner's list of triggers. */
void GameObjectListRemove(uint32_t owner, uint32_t trigger_handle)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, next_listed = 0, object = 0, trigger = 0, trigger_2 = 0;

	if (owner != GameObjectLastHandle)
	{
		GameObjectFromHandle(owner, &object, &ignored, &ignored_2);
		edi = object;
	}
	else
		edi = GameObjectLastObject;
	if (trigger_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(trigger_handle, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	esi = MEM32(edi + 0x34u);
	if (esi == 0u)
	{
		Trigger_owner(trigger_2) = 0u;
		Trigger_next_listed(trigger_2) = 0u;
		Trigger_previous_listed(trigger_2) = 0u;
		return;
	}
	if (esi != trigger_handle)
	{
		for (;;)
		{
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
				edi = object;
			}
			else
				edi = GameObjectLastObject;
			if (esi == trigger_handle)
				break;
			esi = MEM32(edi + 0x38u);
			if (esi == 0u)
			{
				Trigger_owner(trigger_2) = 0u;
				Trigger_next_listed(trigger_2) = 0u;
				Trigger_previous_listed(trigger_2) = 0u;
				return;
			}
		}
		eax = MEM32(edi + 0x38u);
		if (eax != 0u)
		{
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			MEM32(eax + 0x3Cu) = MEM32(edi + 0x3Cu);
		}
		eax = MEM32(edi + 0x3Cu);
		if (eax == 0u)
		{
			Trigger_owner(trigger_2) = 0u;
			Trigger_next_listed(trigger_2) = 0u;
			Trigger_previous_listed(trigger_2) = 0u;
			return;
		}
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		MEM32(eax + 0x38u) = MEM32(edi + 0x38u);
		Trigger_owner(trigger_2) = 0u;
		Trigger_next_listed(trigger_2) = 0u;
		Trigger_previous_listed(trigger_2) = 0u;
		return;
	}
	MEM32(edi + 0x34u) = Trigger_next_listed(trigger_2);
	next_listed = Trigger_next_listed(trigger_2);
	if (next_listed == 0u)
	{
		Trigger_owner(trigger_2) = 0u;
		Trigger_next_listed(trigger_2) = 0u;
		Trigger_previous_listed(trigger_2) = 0u;
		return;
	}
	if (next_listed != GameObjectLastHandle)
	{
		GameObjectFromHandle(next_listed, &trigger, &ignored, &ignored_2);
		Trigger_previous_listed(trigger) = 0u;
		Trigger_next_listed(trigger_2) = 0u;
		Trigger_owner(trigger_2) = 0u;
		Trigger_next_listed(trigger_2) = 0u;
		Trigger_previous_listed(trigger_2) = 0u;
		return;
	}
	Trigger_previous_listed(GameObjectLastObject) = 0u;
	Trigger_next_listed(trigger_2) = 0u;
	Trigger_owner(trigger_2) = 0u;
	Trigger_next_listed(trigger_2) = 0u;
	Trigger_previous_listed(trigger_2) = 0u;
}

/* The component that holds a trigger: follows owner from the handle given, through Boolean triggers, to
   the first of the Component family. */
uint32_t TriggerFindComponent(uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;

	ecx = object_handle;
	do
	{
		if (ecx != GameObjectLastHandle)
			GameObjectFromHandle(ecx, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 0x30u);
	} while ((ecx & 0x7C0000u) != 0x1C0000u);
	return ecx;
}

/* Gives a MoveToPointSteering a new destination; when it differs, its arrival is to be reported again. */
uint32_t MoveToPointSteeringSetDestination(uint32_t object_handle, uint32_t position)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, move_to_point_steering = 0, vector3 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		move_to_point_steering = eax;
	}
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering == 0u)
		return eax;
	vector3 = position;
	if ((double)MoveToPointSteering_destination(move_to_point_steering)[0] != (double)Vector3_x(vector3) || (double)MoveToPointSteering_destination(move_to_point_steering)[1] != (double)Vector3_y(vector3) || (double)MoveToPointSteering_destination(move_to_point_steering)[2] != (double)Vector3_z(vector3))
		MoveToPointSteering_arrival_sent(move_to_point_steering) = 0u;
	MoveToPointSteering_destination(move_to_point_steering)[0] = Vector3_x(vector3);
	eax = Vector3_y_BITS(vector3);
	MoveToPointSteering_destination_BITS(move_to_point_steering)[1] = eax;
	MoveToPointSteering_destination(move_to_point_steering)[2] = Vector3_z(vector3);
	return eax;
}

/* Sets the vector by which a MoveToPointSteering (flag 0x10) knows it has passed its destination. */
uint32_t MoveToPointSteeringSetPassDirection(uint32_t object_handle, uint32_t vector)
{
	uint32_t ignored = 0, ignored_2 = 0, move_to_point_steering = 0, move_to_point_steering_handle = 0, vector3 = 0;

	move_to_point_steering_handle = object_handle;
	if (move_to_point_steering_handle != GameObjectLastHandle)
		GameObjectFromHandle(move_to_point_steering_handle, &move_to_point_steering, &ignored, &ignored_2);
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering != 0u)
	{
		vector3 = vector;
		MoveToPointSteering_velocity(move_to_point_steering)[0] = Vector3_x(vector3);
		MoveToPointSteering_velocity(move_to_point_steering)[1] = Vector3_y(vector3);
		MoveToPointSteering_velocity(move_to_point_steering)[2] = Vector3_z(vector3);
	}
	return move_to_point_steering;
}

typedef volatile struct
{
	uint32_t at_0[3];
	float at_C;
	union { uint32_t u; float f; } at_10;
	float at_14;
} MoveToPointSteeringSeekForce_Locals;

/* The MoveToPointSteering's seek force: the change of velocity that takes the entity to the destination
   at its top speed (times boost while it boosts; level for walkers), eased inside the arrival radius or
   cut to a stop when braking must start (flag 2), reversed with flag 1. */
uint32_t MoveToPointSteeringSeekForce(uint32_t steering_handle)
{
	MoveToPointSteeringSeekForce_Locals *local = NULL;
	uint8_t flags = 0;
	uint32_t destination = 0, destination_2 = 0, eax = 0, ebx = 0, entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, move_to_point_steering = 0, move_to_point_steering_2 = 0, move_to_point_steering_handle = 0, position = 0, spec = 0, spec_2 = 0, velocity = 0;
	float stack = 0, stack_2C = 0, stack_30 = 0, stack_200000 = 0;
	float velocity_2 = 0, velocity_3 = 0;
	double dot = 0, f1 = 0, length = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (MoveToPointSteeringSeekForce_Locals *)XBOX_PTR(frame);
	move_to_point_steering_handle = steering_handle;
	if (move_to_point_steering_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(move_to_point_steering_handle, &move_to_point_steering, &ignored, &ignored_2);
		move_to_point_steering_2 = move_to_point_steering;
	}
	else
		move_to_point_steering_2 = GameObjectLastObject;
	if (move_to_point_steering_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	entity_handle = Steering_entity_handle(move_to_point_steering_2);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	destination = move_to_point_steering_2 + 0x7Cu;
	destination_2 = destination;
	position = entity_2 + 8u;
	eax = frame;
	f1 = x87_round(FLOAT_AT(destination_2 + 4u) - FLOAT_AT(position + 4u));
	t1 = x87_round(FLOAT_AT(destination_2 + 8u) - FLOAT_AT(position + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(destination_2) - FLOAT_AT(position));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	if (MEM32(EntitySpec_walks(Entity_spec(entity_2))) != 0u)
		local->at_0[1] = 0u;
	VectorNormalize(frame, &ignored_3, &length);
	stack_200000 = (float)length;
	stack_2C = (float)FLOAT_AT(EntitySpec_speed_forward(Entity_spec(entity_2)));
	ebx = frame;
	eax = frame;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * stack_2C);
	t2 = x87_round(FLOAT_AT(ebx + 8u) * stack_2C);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack_2C);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	if ((double)Entity_control_boost(entity_2) > 0.0f)
	{
		stack = (float)FLOAT_AT(EntitySpec_boost(Entity_spec(entity_2)));
		ebx = frame;
		eax = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * stack);
		t3 = x87_round(FLOAT_AT(ebx + 8u) * stack);
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack);
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
	}
	flags = (uint8_t)MoveToPointSteering_flags(move_to_point_steering_2);
	if ((flags & 2u) != 0u)
	{
		if ((flags & 4u) == 0u)
		{
			if (stack_200000 < (double)MoveToPointSteering_speed(move_to_point_steering_2))
			{
				VectorSubtract(frame + 0xCu, destination, move_to_point_steering_2 + 0x88u);
				VectorScale(frame, frame, float_to_bits((float)x87_round(stack_200000 / (double)MoveToPointSteering_speed(move_to_point_steering_2))));
				length = Vector3NormalizeReturnLength(frame + 0x18u, frame);
				stack_200000 = (float)length;
				dot = Vector3DotProduct(frame + 0x18u, frame + 0xCu);
				stack_30 = (float)dot;
				if (x87_round(stack_200000 + 0.0001f) < stack_30 && stack_200000 > 0.0f)
					VectorScale(frame, frame, float_to_bits((float)x87_round((double)stack_30 / stack_200000)));
			}
		}
		else
		{
			if (MEM32(move_to_point_steering_2 + 0xA8u) != 0u)
			{
				VectorScale(move_to_point_steering_2 + 0x10u, entity_2 + 0x14u, 0xBF800000u);
				g_esp = g_esp + 0x24u;
				return 1u;
			}
			velocity_2 = Entity_velocity(entity_2)[1];
			velocity_3 = Entity_velocity(entity_2)[2];
			local->at_C = Entity_velocity(entity_2)[0];
			spec_2 = Entity_spec(entity_2);
			local->at_10.f = velocity_2;
			local->at_14 = velocity_3;
			if (MEM32(EntitySpec_walks(spec_2)) != 0u)
				local->at_10.u = 0u;
			length = VectorLength(frame + 0xCu);
			if (length > 0.0001f)
			{
				spec = Entity_spec(entity_2);
				if (x87_round(x87_round(x87_round(x87_round(FLOAT_AT(EntitySpec_mass(spec)) * length) * 0.4f) / FLOAT_AT(EntitySpec_brake(spec))) + 0.033f) > x87_round(x87_round(stack_200000 - x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 0.5)) / length))
				{
					local->at_0[0] = 0u;
					local->at_0[1] = 0u;
					local->at_0[2] = 0u;
					MEM32(move_to_point_steering_2 + 0xA8u) = 1u;
				}
			}
		}
	}
	if ((MEM8(MoveToPointSteering_flags_VA(move_to_point_steering_2)) & 1u) != 0u)
	{
		ebx = frame;
		eax = frame;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF800000u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF800000u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF800000u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
	}
	Vector3NormalizeReturnLength(entity_2 + 0x20Cu, frame);
	ebx = frame;
	velocity = entity_2 + 0x14u;
	eax = move_to_point_steering_2 + 0x10u;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(velocity + 4u));
	t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(velocity + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(velocity));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Runs the functions of a MoveToPointSteering's four force records and gives the mean of the forces of
   those that answer, by their weights. */
void MoveToPointSteeringBlendForces(uint32_t steering_handle, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, edi = 0, entity = 0, entity_handle = 0, esi = 0, ignored = 0, ignored_2 = 0, move_to_point_steering = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, vector3_4 = 0;
	uint32_t stack_8 = 0, stack_C = 0, position_2 = 0;
	float stack = 0;
	uint32_t t4 = 0;
	double y = 0, t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	position_2 = position;
	vector3 = position;
	if (steering_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(steering_handle, &move_to_point_steering, &ignored, &ignored_2);
		esi = move_to_point_steering;
	}
	else
		esi = GameObjectLastObject;
	stack_C = 0u;
	if (esi == 0u)
		return;
	entity_handle = Steering_entity_handle(esi);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	if (entity == 0u)
		return;
	Vector3_x(vector3) = 0.0f;
	Vector3_y(vector3) = 0.0f;
	Vector3_z(vector3) = 0.0f;
	esi += 0x1Cu;
	edi = 4u;
	do
	{
		if (MEM32(esi - 0x14u) != 0u)
		{
			eax = x86_icall(MEM32(esi), 0x000D3F20u, 0x000D3F22u, 1, MEM32(esi + 4u));
			if (eax != 0u)
			{
				stack_8 = MEM32(esi - 0x10u);
				ebx = esi - 0xCu;
				vector3_3 = position_2;
				vector3_2 = position_2;
				t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_8));
				t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_8)) + (double)Vector3_x(vector3_3));
				t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_8)) + (double)Vector3_y(vector3_3));
				Vector3_z(vector3_2) = (float)x87_round(t1 + (double)Vector3_z(vector3_3));
				Vector3_x(vector3_2) = (float)t2;
				Vector3_y(vector3_2) = (float)t3;
				stack_C = float_to_bits((float)x87_round(x87_float(stack_C) + FLOAT_AT(esi - 0x10u)));
			}
		}
		esi += 0x1Cu;
		t4 = edi;
		edi = t4 - 1u;
	} while (t4 != 1u);
	if (x87_float(stack_C) > 0.0f)
	{
		stack = (float)x87_round(1.0 / x87_float(stack_C));
		vector3_4 = position_2;
		vector3_2 = position_2;
		y = x87_round((double)Vector3_y(vector3_4) * stack);
		t5 = x87_round((double)Vector3_z(vector3_4) * stack);
		Vector3_x(vector3_2) = (float)x87_round((double)Vector3_x(vector3_4) * stack);
		Vector3_y(vector3_2) = (float)y;
		Vector3_z(vector3_2) = (float)t5;
	}
}

/* Takes a point for a MaintainDistSteering when the way to it and the way from it to the other object
   are clear (EntityLineOfSightClear): stores it and hands back 1. */
void MaintainDistSteeringTryPoint(uint32_t start_position, uint32_t to_position, uint32_t arg1, uint32_t *p_eax, uint32_t *p_steering)
{
	uint32_t steering = *p_steering;
	uint32_t entity_handle = 0, ignored = 0, line_clear = 0, to_position_2 = 0;
	uint32_t to_position_3 = 0;

	to_position_3 = arg1;
	entity_handle = Steering_entity_handle(steering);
	to_position_2 = to_position;
	EntityLineOfSightClear(start_position, to_position_2, entity_handle, entity_handle, 0u, 0u, &line_clear, &ignored, &steering);
	if (line_clear != 0u)
	{
		EntityLineOfSightClear(start_position, to_position_3, MEM32(steering), MEM32(steering + 8u), 0u, 0u, &line_clear, &ignored, &steering);
		if (line_clear != 0u)
		{
			MEMF(steering + 0x10u) = Vector3_x(start_position);
			MEMF(steering + 0x14u) = Vector3_y(start_position);
			MEMF(steering + 0x18u) = Vector3_z(start_position);
			*p_eax = 1u;
			*p_steering = steering;
			return;
		}
	}
	*p_eax = 0u;
	*p_steering = steering;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
} MaintainDistSteeringPickPoint_Locals;

/* Picks where a MaintainDistSteering goes: ends it when the other object is 3 radii away or more; else
   the point 3 radii behind the entity when the other can be seen from there, else one to either side
   (turn_side 0, 1, -1), and gives up when none will do. */
void MaintainDistSteeringPickPoint(uint32_t steering)
{
	MaintainDistSteeringPickPoint_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, ecx = 0, entity = 0, entity_2 = 0, entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, maintain_dist_steering = 0, object = 0, other = 0, position = 0, position_2 = 0, position_3 = 0, to_position = 0;
	float scale = 0, stack = 0, stack_68 = 0;
	double distance = 0, f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (MaintainDistSteeringPickPoint_Locals *)XBOX_PTR(frame);
	maintain_dist_steering = steering;
	entity_handle = Steering_entity_handle(maintain_dist_steering);
	if (entity_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	other = MaintainDistSteering_other(maintain_dist_steering);
	if (other != GameObjectLastHandle)
	{
		GameObjectFromHandle(other, &object, &ignored, &ignored_2);
		ebx = object;
	}
	else
		ebx = GameObjectLastObject;
	if (entity_2 == 0u || ebx == 0u)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	MaintainDistSteering_turn_side(maintain_dist_steering) = 0;
	f0 = FLOAT_AT(EntitySpec_radius(Entity_spec(entity_2)));
	local->at_0 = MEM32(ebx + 8u);
	local->at_4.u = MEM32(ebx + 0xCu);
	local->at_8 = MEM32(ebx + 0x10u);
	stack_68 = (float)x87_round(f0 * 3.0);
	position_3 = entity_2 + 8u;
	local->at_4.f = Entity_position(entity_2)[1];
	distance = VectorDistance(position_3, frame);
	if (distance >= stack_68)
		SteeringFinish(Entity_move_steering(entity_2), maintain_dist_steering, 0u, 1u, 1u);
	EntityGetForward(frame + 0x48u, ebx);
	EntityGetForward(frame + 0x24u, entity_2);
	f0 = x87_round(stack_68 * -1.0);
	scale = (float)f0;
	stack = (float)f0;
	ebx = frame + 0x24u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * stack);
	t1 = x87_round(FLOAT_AT(ebx + 8u) * stack);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	position_2 = position_3;
	ecx = frame + 0xCu;
	eax = frame + 0x18u;
	f1 = x87_round(FLOAT_AT(position_2 + 4u) + FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(position_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	to_position = position_3;
	MaintainDistSteeringTryPoint(frame + 0x18u, to_position, frame, &eax, &maintain_dist_steering);
	if (eax != 0u)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	Vector3BuildBasis(frame + 0x24u, frame + 0x3Cu, frame + 0x30u);
	ebx = frame + 0x30u;
	eax = frame + 0xCu;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * stack_68);
	t3 = x87_round(FLOAT_AT(ebx + 8u) * stack_68);
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack_68);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	position = entity_2 + 8u;
	position_2 = position;
	ecx = frame + 0xCu;
	eax = frame + 0x18u;
	f1 = x87_round(FLOAT_AT(position_2 + 4u) + FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(position_2 + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(position_2) + FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	MaintainDistSteeringTryPoint(frame + 0x18u, position, frame, &eax, &maintain_dist_steering);
	if (eax != 0u)
	{
		MEM32(maintain_dist_steering + 0x1Cu) = 1u;
		g_esp = g_esp + 0x54u;
		return;
	}
	VectorScale(frame + 0xCu, frame + 0x30u, float_to_bits(scale));
	position_3 = entity_2 + 8u;
	VectorAdd(frame + 0x18u, position_3, frame + 0xCu);
	to_position = position_3;
	MaintainDistSteeringTryPoint(frame + 0x18u, to_position, frame, &eax, &maintain_dist_steering);
	if (eax != 0u)
	{
		MEM32(maintain_dist_steering + 0x1Cu) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x54u;
		return;
	}
	SteeringFinish(Entity_move_steering(entity_2), maintain_dist_steering, 0u, 0u, 1u);
	g_esp = g_esp + 0x54u;
}

/* Frees the timers a component owns but no longer lists in its timers. */
void ObjectGroupComponentReleaseUnusedTimers(uint32_t object_handle)
{
	uint32_t allocated = 0, eax = 0, ecx = 0, i = 0, ignored = 0, ignored_2 = 0, mission_timer = 0, mission_timer_2 = 0, object_group_component_handle = 0;

	object_group_component_handle = object_handle;
	i = 0x10u;
	do
	{
		mission_timer = TimerGet(i);
		mission_timer_2 = mission_timer;
		if (mission_timer_2 != 0u)
		{
			allocated = MissionTimer_allocated(mission_timer_2);
			if (allocated == object_group_component_handle)
			{
				if (allocated != GameObjectLastHandle)
					GameObjectFromHandle(allocated, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				if (eax == 0u)
					MissionTimer_allocated(mission_timer_2) = 0u;
				else
				{
					ecx = 0u;
					eax += 0xA08u;
					do
					{
						if (MEM32(eax - 4u) == i)
							break;
						if (MEM32(eax) == i)
						{
							ecx++;
							break;
						}
						if (MEM32(eax + 4u) == i)
						{
							ecx += 2u;
							break;
						}
						if (MEM32(eax + 8u) == i)
						{
							ecx += 3u;
							break;
						}
						if (MEM32(eax + 0xCu) == i)
						{
							ecx += 4u;
							break;
						}
						if (MEM32(eax + 0x10u) == i)
						{
							ecx += 5u;
							break;
						}
						if (MEM32(eax + 0x14u) == i)
						{
							ecx += 6u;
							break;
						}
						if (MEM32(eax + 0x18u) == i)
						{
							ecx += 7u;
							break;
						}
						ecx += 8u;
						eax += 0x20u;
					} while ((int32_t)ecx < 0x10);
					if (ecx == 0x10u)
						MissionTimer_allocated(mission_timer_2) = 0u;
				}
			}
		}
		i++;
	} while ((int32_t)i < 0x50);
}

/* Puts an item, and its model, where a transform says. */
void ItemSetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t ignored = 0, ignored_2 = 0, item = 0, item_handle = 0, object_transform = 0, position = 0, rotation = 0, scene = 0;

	item_handle = object_handle;
	if (item_handle != GameObjectLastHandle)
		GameObjectFromHandle(item_handle, &item, &ignored, &ignored_2);
	else
		item = GameObjectLastObject;
	object_transform = transform;
	Item_position(item)[0] = ObjectTransform_position(object_transform)[0];
	Item_position(item)[1] = ObjectTransform_position(object_transform)[1];
	Item_position(item)[2] = ObjectTransform_position(object_transform)[2];
	position = item + 0xCu;
	Item_rotation(item)[0] = ObjectTransform_rotation(object_transform)[0];
	Item_rotation(item)[1] = ObjectTransform_rotation(object_transform)[1];
	rotation = item + 0x18u;
	Item_rotation(item)[2] = ObjectTransform_rotation(object_transform)[2];
	Item_rotation(item)[3] = ObjectTransform_rotation(object_transform)[3];
	Item_rotation(item)[4] = ObjectTransform_rotation(object_transform)[4];
	Item_rotation(item)[5] = ObjectTransform_rotation(object_transform)[5];
	Item_rotation(item)[6] = ObjectTransform_rotation(object_transform)[6];
	Item_rotation(item)[7] = ObjectTransform_rotation(object_transform)[7];
	Item_rotation(item)[8] = ObjectTransform_rotation(object_transform)[8];
	scene = Item_scene(item);
	if (scene != 0u)
		SceneObjectSetTransform(scene, rotation, position);
}

/* Writes an item's transform, taken from its model. */
void GameObjectGetTransformInto(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0, transform_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	transform_2 = transform;
	vcSceneObjectGetTransform(MEM32(eax + 0x54u), transform_2, transform_2 + 0x24u);
}

/* Lets go of an item that was carried: detaches its model, keeps where that left it and the time its
   fall counts from. */
void SceneObjectAttach(uint32_t object, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, item = 0;

	data_2 = data;
	item = object;
	MEM32(data_2) = 1u;
	vcSceneObjectAttach(Item_scene(item), 0u, 0xFFFFFFFFu);
	vcSceneObjectGetTransform(Item_scene(item), item + 0x18u, item + 0xCu);
	Item_attach_time(item) = time;
}

/* Whether a handle names an item that is not destroyed. */
void ItemIsAlive(uint32_t object_handle, uint32_t *p_alive, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(object_handle_2, &eax, p_ecx, p_edx);
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 8u) & 1u) != 0u)
	{
		eax = 0u;
		*p_alive = eax;
		return;
	}
	eax = 1u;
	*p_alive = eax;
}

/* An item's start: full hit points, placed and turned as its ItemStart says, its model shown and
   collidable as an item. */
void ItemInitialize(uint32_t object, uint32_t data)
{
	uint32_t item = 0, item_start = 0, rotation = 0, spec = 0;
	double hit_points = 0;

	item = object;
	spec = Item_spec(item);
	Item_flags(item) = 0u;
	hit_points = FLOAT_AT(ItemSpec_hit_points(spec));
	item_start = data;
	Item_hit_points(item) = (float)hit_points;
	Item_present(item) = ItemStart_start_state(item_start);
	Item_present_at_start(item) = ItemStart_start_state(item_start);
	Item_attach_time(item) = 0u;
	Item_motions(item) = 0u;
	Item_attach_offset(item)[0] = 0.0f;
	Item_attach_offset(item)[1] = 0.0f;
	Item_attach_offset(item)[2] = 0.0f;
	Item_position(item)[0] = ItemStart_position(item_start)[0];
	Item_position(item)[1] = ItemStart_position(item_start)[1];
	Item_position(item)[2] = ItemStart_position(item_start)[2];
	rotation = item + 0x18u;
	MatrixSetEulerAngles(rotation, ItemStart_angles_BITS(item_start)[0], ItemStart_angles_BITS(item_start)[1], ItemStart_angles_BITS(item_start)[2]);
	SceneObjectSetTransform(Item_scene(item), rotation, item + 0xCu);
	vcSceneObjectChangeFlags(Item_scene(item), 0u, 4u);
	vcSceneObjectSetCollisionGroups(Item_scene(item), 0x20u);
}

typedef volatile struct
{
	uint32_t at_0[2];
} ZenCratesMunitionsPickupTakeDamage_Locals;

/* Takes a hit's damage off a munitions crate; when its hit points run out it blasts what is around (when
   its flags say so), and answers 1. */
uint32_t ZenCratesMunitionsPickupTakeDamage(uint32_t object, uint32_t time)
{
	ZenCratesMunitionsPickupTakeDamage_Locals *local = NULL;
	uint32_t blast = 0, blast_2 = 0, edx = 0, frame = 0, item = 0;
	double hit_points = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	local = (ZenCratesMunitionsPickupTakeDamage_Locals *)XBOX_PTR(frame);
	item = object;
	if ((double)Item_hit_points(item) < 0.0f)
	{
		g_esp = g_esp + 8u;
		return 0u;
	}
	hit_points = x87_round((double)Item_hit_points(item) - FLOAT_AT(time + 8u));
	Item_hit_points(item) = (float)hit_points;
	if (!(hit_points < 0.0f))
	{
		g_esp = g_esp + 8u;
		return 0u;
	}
	if ((MEM8(Item_flags_VA(item)) & 4u) != 0u)
	{
		blast_2 = ItemSpec_blast(Item_spec(item));
		edx = 0u;
		if (blast_2 != 0u)
		{
			blast = blast_2;
			local->at_0[0] = edx;
			local->at_0[1] = edx;
			GameObjectsSendRadialMessage(edx, edx, item + 0xCu, MEM32(MEM32(blast)), MEM32(MEM32(blast + 4u)), MEM32(MEM32(blast + 8u)), frame, edx, edx);
		}
	}
	g_esp = g_esp + 8u;
	return 1u;
}

/* Plays on an item's model the motion that fits its flags, of those in Item.motions, unless it is
   playing already. */
uint32_t ItemStartMotion(uint32_t object)
{
	uint8_t flags = 0;
	uint32_t ecx = 0, item = 0, motion = 0, motion_list_entry = 0, motions = 0;
	uint32_t saved_ecx = 0, motion_handle = 0, scene = 0;
	uint8_t t1 = 0;

	item = object;
	motion_list_entry = MotionListFindFreeSlot(Item_scene(item));
	if (motion_list_entry == 0u)
	{
		motion_list_entry = MotionListCreateEntry(Item_scene(item), motion_list_entry);
		MotionListEntry_motion(motion_list_entry) = MEM32(Item_motions(item));
		MotionListEntry_second_motion(motion_list_entry) = MEM32(Item_motions(item));
		MotionListEntry_flags(motion_list_entry) = 0x25u;
		MotionListEntry_weight(motion_list_entry) = 1.0;
	}
	flags = (uint8_t)Item_flags(item);
	if ((flags & 2u) != 0u)
	{
		ecx = MEM32(Item_motions(item) + 4u);
		if (MotionListEntry_motion(motion_list_entry) == ecx)
		{
			MotionListEntry_speed(motion_list_entry) = 1.0;
			MEM32(motion_list_entry + 0x18u) = 0u;
			return LinkedObjectUnload(Item_scene(item));
		}
		saved_ecx = ecx;
		motion_handle = ecx;
		scene = Item_scene(item);
		motion_list_entry = ObjectMotionStart(scene, motion_handle, saved_ecx, 0xFAu, 0x25u, 0u);
		MotionListEntry_speed(motion_list_entry) = 1.0;
		MEM32(motion_list_entry + 0x18u) = 0u;
		return LinkedObjectUnload(Item_scene(item));
	}
	motion = MotionListEntry_motion(motion_list_entry);
	t1 = flags & 8u;
	motions = Item_motions(item);
	if (t1 == 0u)
		ecx = MEM32(motions);
	else
		ecx = MEM32(motions + 8u);
	if (motion == ecx)
	{
		MotionListEntry_speed(motion_list_entry) = 1.0;
		MEM32(motion_list_entry + 0x18u) = 0u;
		return LinkedObjectUnload(Item_scene(item));
	}
	saved_ecx = ecx;
	motion_handle = ecx;
	scene = Item_scene(item);
	motion_list_entry = ObjectMotionStart(scene, motion_handle, saved_ecx, 0xFAu, 0x25u, 0u);
	MotionListEntry_speed(motion_list_entry) = 1.0;
	MEM32(motion_list_entry + 0x18u) = 0u;
	return LinkedObjectUnload(Item_scene(item));
}

/* Hangs an item that is not lying in the world on one of an entity's attach points, places its model
   there and remembers who carries it. */
void GameObjectCreateAttachedSceneObject(uint32_t object, uint32_t data)
{
	uint32_t attach_bone = 0, attach_scene_object_data = 0, entity = 0, entity_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, owner = 0, position = 0, rotation = 0;
	uint32_t entity_3 = 0;

	attach_scene_object_data = data;
	owner = AttachSceneObjectData_owner(attach_scene_object_data);
	if (owner != GameObjectLastHandle)
		GameObjectFromHandle(owner, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	item = object;
	entity_3 = entity;
	AttachSceneObjectData_done(attach_scene_object_data) = 0u;
	if (Item_present(item) == 0u)
	{
		position = item + 0xCu;
		Item_present_at_start(item) = AttachSceneObjectData_owner(attach_scene_object_data);
		rotation = item + 0x18u;
		SceneObjectGetAttachedTransform(MEM32(entity_3 + 0x194u), AttachSceneObjectData_slot(attach_scene_object_data), rotation, position, &ignored_3, &ignored);
		vcTransformPoint(position, rotation, item + 0x3Cu, position);
		SceneObjectSetTransform(Item_scene(item), rotation, position);
		entity_2 = entity_3;
		attach_bone = ObjectGetAttachPointBone(Entity_model(entity_2), AttachSceneObjectData_slot(attach_scene_object_data));
		vcSceneObjectAttach(Item_scene(item), Entity_model(entity_2), attach_bone);
		AttachSceneObjectData_done(attach_scene_object_data) = 1u;
	}
}

/* The nearest item on show within reach of a point, its own radius counted in; 0 for none. The guardian
   picks up with it. */
uint32_t ItemFindNearestWithinRange(uint32_t position, uint32_t range)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, flags = 0, game_object_family = 0, ignored = 0, ignored_2 = 0, object = 0, vector3 = 0;
	uint32_t saved_eax = 0, stack_C = 0, stack = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, position_2 = 0;
	float stack_20 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	position_2 = position;
	game_object_family = GameObjectFamilies(6);
	eax = 0u;
	stack_18 = 0x7F7FFFFFu;
	stack_C = 0u;
	stack = 0u;
	if (GameObjectFamily_type_count(game_object_family) <= 0)
		return eax;
	stack_1C = 0x10u;
	do
	{
		ebp = MEM32(stack_1C + game_object_family);
		if (ebp != 0u)
		{
			eax = MEM32(ebp + 0x28u);
			ecx = 0u;
			saved_eax = eax;
			stack_14 = 0u;
			if ((int32_t)eax > 0)
			{
				do
				{
					esi = MEM32((MEM32(ebp) + 0x1Cu) * ecx + MEM32(ebp + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
							edi = object;
						}
						else
							edi = GameObjectLastObject;
						if ((MEM8(edi + 8u) & 1u) == 0u)
						{
							flags = vcSceneObjectGetFlags(MEM32(edi + 0x54u));
							if ((flags & 4u) == 0u)
							{
								vector3 = position_2;
								ecx = edi + 0xCu;
								f0 = x87_round((double)Vector3_x(vector3) - FLOAT_AT(ecx));
								f1 = x87_round((double)Vector3_y(vector3) - FLOAT_AT(ecx + 4u));
								f2 = x87_round((double)Vector3_z(vector3) - FLOAT_AT(ecx + 8u));
								stack_20 = (float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2)))));
								if (stack_20 < x87_float(stack_18) && x87_round(x87_round(stack_20 - x87_float(range)) - FLOAT_AT(MEM32(MEM32(edi) + 4u))) < 0.0f)
								{
									stack_18 = float_to_bits(stack_20);
									stack_C = esi;
								}
							}
						}
					}
					ecx = stack_14 + 1u;
					stack_14 = ecx;
				} while ((int32_t)ecx < (int32_t)saved_eax);
				game_object_family = GameObjectFamilies(6);
			}
		}
		eax = stack + 1u;
		stack = eax;
		stack_1C = stack_1C + 4u;
	} while ((int32_t)eax < GameObjectFamily_type_count(game_object_family));
	eax = stack_C;
	return eax;
}

typedef volatile struct
{
	uint32_t at_0;
	union { uint32_t u; float f; } at_4;
	uint32_t at_8;
	uint32_t at_C[9];
	uint32_t at_30[3];
	uint32_t at_3C[11];
	uint32_t at_68[3];
	uint32_t at_74;
	float at_78;
	uint32_t at_7C;
	uint32_t at_80;
	union { uint32_t u; float f; } at_84;
	uint32_t at_88;
	uint8_t gap_8C[12];
	float distance;
} ItemUpdateFall_Locals;

/* One frame of a dropped item's fall: gravity carries it until the terrain or something solid stops it,
   where it comes to rest. */
uint32_t ItemUpdateFall(uint32_t own_handle, uint32_t object, uint32_t time_ms)
{
	ItemUpdateFall_Locals *local = NULL;
	uint32_t attach_time = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, flags = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, object_2 = 0, position = 0, present_at_start = 0, rotation = 0;
	uint32_t time_ms_2 = 0, own_handle_2 = 0;
	float stack_A0 = 0, stack_A4 = 0;
	double distance = 0, f0 = 0, gravity = 0, height = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x9Cu;
	frame = g_esp;
	local = (ItemUpdateFall_Locals *)XBOX_PTR(frame);
	own_handle_2 = own_handle;
	time_ms_2 = time_ms;
	item = object;
	present_at_start = Item_present_at_start(item);
	if (present_at_start != GameObjectLastHandle)
	{
		GameObjectFromHandle(present_at_start, &object_2, &ignored, &ignored_2);
		ebp = object_2;
	}
	else
		ebp = GameObjectLastObject;
	attach_time = Item_attach_time(item);
	ebx = 0u;
	flags = Item_flags(item) & ~8u;
	local->at_78 = PlaceOnGridGravityY;
	local->at_74 = 0u;
	local->at_7C = 0u;
	local->at_3C[0] = 0u;
	local->at_3C[1] = 0u;
	local->at_3C[2] = 0u;
	local->at_3C[3] = 0u;
	local->at_3C[4] = 0u;
	local->at_3C[5] = 0u;
	local->at_3C[6] = 0u;
	local->at_3C[7] = 0u;
	local->at_3C[8] = 0u;
	local->at_3C[9] = 0u;
	local->at_3C[10] = 0u;
	Item_flags(item) = flags;
	eax = flags;
	if ((attach_time != 0u || (eax & 0x10u) != 0u) && (eax & 3u) == 0u)
	{
		position = item + 0xCu;
		LevelTerrainGetHeight(position, &eax, &ebx, &item, &height);
		stack_A4 = (float)height;
		t1 = -1.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(height, t1, 0u);
		if (height == t1 || MEM32(item + 0x54u) == ebx)
		{
			g_esp = g_esp + 0x9Cu;
			return eax;
		}
		local->at_68[0] = 0x3F800000u;
		local->at_68[1] = 0u;
		local->at_68[2] = 0u;
		OrthonormalBasisBuildFromDirection(frame + 0xCu, frame + 0x68u, &ignored_3, &ignored);
		if (!(FLOAT_AT(item + 0x10u) < stack_A4))
		{
			eax = MEM32(item + 0x20u);
			edx = MEM32(item + 0x38u);
			MEM32(item + 8u) = MEM32(item + 8u) | 8u;
			ecx = MEM32(item + 0x2Cu);
			local->at_30[0] = eax;
			eax = MEM32(item);
			local->at_30[1] = ecx;
			local->at_30[2] = edx;
			VectorScale(frame + 0x30u, frame + 0x30u, MEM32(MEM32(eax + 8u)));
			edx = time_ms_2 - MEM32(item + 0x58u);
			f0 = (double)(int32_t)edx;
			if ((int32_t)edx < 0)
				f0 = x87_round(f0 + 4.2949673e+09f);
			stack_A0 = (float)x87_round(f0 * 0.001f);
			VectorScaleAdd(frame, position, frame + 0x30u, float_to_bits(stack_A0));
			gravity = LevelGravityGet();
			if (gravity != 0.0f)
				VectorScaleAdd(frame, frame, frame + 0x74u, float_to_bits((float)x87_round((double)stack_A0 * stack_A0)));
			VectorSubtract(frame + 0x8Cu, frame, position);
			VectorNormalize(frame + 0x8Cu, &ignored_3, &ignored64);
			ecx = MEM32(item + 0x10u);
			edx = MEM32(item + 0x14u);
			local->at_80 = MEM32(position);
			local->at_84.u = ecx;
			local->at_88 = edx;
			if ((own_handle_2 & 0x3F800u) == 0x800u)
				local->at_84.f = (float)x87_round(x87_float(local->at_84.u) + 1.01719f);
			if (ebp != ebx)
				vcSceneObjectChangeFlags(MEM32(ebp + 0x194u), 0x10u, ebx);
			distance = VectorDistance(frame, position);
			local->distance = (float)distance;
			local->at_3C[0] = MEM32(item + 0x54u);
			local->at_3C[2] = 0xF04u;
			SceneHitTreeRaycast(frame + 0x80u, ebx, frame + 0x3Cu, &eax, &ignored);
			if (eax != 0u)
			{
				ecx = local->at_3C[9];
				edx = local->at_3C[10];
				local->at_0 = local->at_3C[8];
				t2 = x87_float(local->at_3C[9]);
				local->at_4.u = ecx;
				local->at_8 = edx;
				eax = MEM32(item + 8u);
				if (!(x87_round(stack_A4 + 0.0001f) > t2))
					MEM32(item + 8u) = eax | 0x10u;
				else
				{
					MEM32(item + 8u) = eax & ~0x10u;
					local->at_4.f = stack_A4;
				}
				eax = MEM32(item + 8u) & ~8u;
				MEM32(item + 0x58u) = ebx;
				MEM32(item + 8u) = eax;
			}
			if (ebp != ebx)
				vcSceneObjectChangeFlags(MEM32(ebp + 0x194u), ebx, 0x10u);
			eax = local->at_4.u;
			ecx = local->at_8;
			MEM32(position) = local->at_0;
			edx = local->at_C[0];
			MEM32(item + 0x10u) = eax;
			MEM32(item + 0x18u) = edx;
			edx = local->at_C[2];
			MEM32(item + 0x14u) = ecx;
			MEM32(item + 0x1Cu) = local->at_C[1];
			ecx = local->at_C[3];
			MEM32(item + 0x20u) = edx;
			edx = local->at_C[4];
			MEM32(item + 0x24u) = ecx;
			ecx = local->at_C[5];
			MEM32(item + 0x28u) = edx;
			edx = local->at_C[6];
			eax = MEM32(item + 0x54u);
			MEM32(item + 0x2Cu) = ecx;
			ecx = local->at_C[7];
			MEM32(item + 0x30u) = edx;
			edx = local->at_C[8];
			MEM32(item + 0x34u) = ecx;
			MEM32(item + 0x38u) = edx;
			eax = SceneObjectSetTransform(eax, item + 0x18u, position);
			g_esp = g_esp + 0x9Cu;
			return eax;
		}
		ecx = local->at_C[0];
		MEM32(item + 0x1Cu) = local->at_C[1];
		edx = local->at_C[3];
		MEMF(item + 0x10u) = stack_A4;
		rotation = item + 0x18u;
		MEM32(rotation) = ecx;
		ecx = local->at_C[2];
		MEM32(item + 0x24u) = edx;
		edx = local->at_C[5];
		MEM32(item + 0x20u) = ecx;
		ecx = local->at_C[4];
		MEM32(item + 0x2Cu) = edx;
		edx = local->at_C[7];
		MEM32(item + 0x28u) = ecx;
		ecx = local->at_C[6];
		MEM32(item + 0x34u) = edx;
		edx = MEM32(item + 0x54u);
		MEM32(item + 0x30u) = ecx;
		ecx = local->at_C[8];
		MEM32(item + 0x58u) = ebx;
		MEM32(item + 0x38u) = ecx;
		SceneObjectSetTransform(edx, rotation, position);
		eax = MEM32(item + 8u) & ~0x10u;
		MEM32(item + 8u) = eax;
		g_esp = g_esp + 0x9Cu;
		return eax;
	}
	g_esp = g_esp + 0x9Cu;
	return eax;
}

/* Keeps the up to three objects inside a civilians' lane: drops those gone or out of its box and takes
   in the one given. */
void CiviliansLaneTrackEntity(uint32_t level_box, uint32_t candidate_handle)
{
	uint32_t ebp = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle = 0, esi = 0, ignored = 0, ignored_2 = 0, object = 0, valid = 0;
	uint32_t stack = 0, entity_3 = 0, stack_200000 = 0;
	uint32_t t1 = 0;

	stack_200000 = candidate_handle;
	entity_handle = candidate_handle;
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_3 = entity;
	ebp = level_box + 0x34u;
	stack = 3u;
	do
	{
		edi = MEM32(ebp);
		if (edi != 0u)
		{
			if (edi != GameObjectLastHandle)
			{
				GameObjectFromHandle(edi, &object, &ignored, &ignored_2);
				esi = object;
			}
			else
				esi = GameObjectLastObject;
			if (esi == 0u)
			{
				MEM32(ebp) = 0u;
				edi = 0u;
			}
			else
			{
				valid = GameObjectHandleIsValid(edi);
				if (valid == 0u)
				{
					MEM32(ebp) = 0u;
					edi = 0u;
				}
				else
				{
					ecx = 0u;
					if (FLOAT_AT(esi + 8u) < (double)LevelBox_min_x(level_box))
						ecx = 1u;
					if (FLOAT_AT(esi + 8u) > (double)LevelBox_max_x(level_box))
						ecx |= 2u;
					if (FLOAT_AT(esi + 0x10u) < (double)LevelBox_min_z(level_box))
						ecx |= 4u;
					if (FLOAT_AT(esi + 0x10u) > (double)LevelBox_max_z(level_box))
						ecx |= 8u;
					if ((int32_t)ecx > 0)
					{
						MEM32(ebp) = 0u;
						edi = 0u;
					}
				}
			}
		}
		esi = stack_200000;
		if (esi != 0u)
		{
			entity_2 = entity_3;
			ecx = 0u;
			if ((double)Entity_position(entity_2)[0] < (double)LevelBox_min_x(level_box))
				ecx = 1u;
			if ((double)Entity_position(entity_2)[0] > (double)LevelBox_max_x(level_box))
				ecx |= 2u;
			if ((double)Entity_position(entity_2)[2] < (double)LevelBox_min_z(level_box))
				ecx |= 4u;
			if ((double)Entity_position(entity_2)[2] > (double)LevelBox_max_z(level_box))
				ecx |= 8u;
			if (ecx == 0u && edi == 0u)
			{
				MEM32(ebp) = esi;
				stack_200000 = edi;
			}
		}
		ebp += 4u;
		t1 = stack;
		stack = t1 - 1u;
	} while (t1 != 1u);
}

/* Hands back a CiviliansNode's lane by number: its box, active word and direction; 0 for no such lane or
   one that is not active. */
uint32_t CiviliansNodeGetLane(uint32_t object_handle, uint32_t index, uint32_t bounds, uint32_t flags, uint32_t direction)
{
	uint32_t civilians_node_handle = 0, eax = 0, flags_2 = 0, ignored = 0, ignored_2 = 0, index_2 = 0, level_box = 0, vector3 = 0;

	civilians_node_handle = object_handle;
	if (civilians_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(civilians_node_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return 0u;
	index_2 = index;
	if (index_2 >= 0x10u)
		return 0u;
	eax += index_2 * 0x4Cu;
	if (MEM32(eax + 0xF0u) == 0u)
		return 0u;
	level_box = bounds;
	LevelBox_min_x(level_box) = MEMF(eax + 0xD8u);
	LevelBox_min_y(level_box) = MEMF(eax + 0xDCu);
	LevelBox_min_z(level_box) = MEMF(eax + 0xE0u);
	LevelBox_max_x(level_box) = MEMF(eax + 0xE4u);
	LevelBox_max_y(level_box) = MEMF(eax + 0xE8u);
	LevelBox_max_z(level_box) = MEMF(eax + 0xECu);
	flags_2 = flags;
	if (flags_2 != 0u)
		MEM32(flags_2) = MEM32(eax + 0xF0u);
	vector3 = direction;
	Vector3_x(vector3) = MEMF(eax + 0xF4u);
	Vector3_y(vector3) = MEMF(eax + 0xF8u);
	Vector3_z(vector3) = MEMF(eax + 0xFCu);
	return 1u;
}

typedef volatile struct
{
	uint32_t at_0[6];
} GameObjectSceneObjectSetBoundsAndUser_Locals;

/* A collision volume node's start: gives its volume a box of 50 on each side, its collision groups (8
   when none) and the node as its user. */
void GameObjectSceneObjectSetBoundsAndUser(uint32_t data, uint32_t object, uint32_t handle)
{
	GameObjectSceneObjectSetBoundsAndUser_Locals *local = NULL;
	uint32_t collision_flags = 0, frame = 0, volume_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (GameObjectSceneObjectSetBoundsAndUser_Locals *)XBOX_PTR(frame);
	NodeInitFromStart(handle, data);
	volume_2 = CollisionVolumeNode_volume(object);
	if (volume_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	local->at_0[0] = 0xC1C80000u;
	local->at_0[1] = 0xC1C80000u;
	local->at_0[2] = 0xC1C80000u;
	local->at_0[3] = 0x41C80000u;
	local->at_0[4] = 0x41C80000u;
	local->at_0[5] = 0x41C80000u;
	vcVolumeObjectSetHitBounds(volume_2, frame);
	vcSceneObjectChangeFlags(CollisionVolumeNode_volume(object), 0u, 0x10u);
	if (CollisionVolumeNode_collision_flags(object) == 0u)
		CollisionVolumeNode_collision_flags(object) = 8u;
	collision_flags = CollisionVolumeNode_collision_flags(object);
	if ((collision_flags & 8u) != 0u)
	{
		vcSceneObjectSetCollisionGroups(CollisionVolumeNode_volume(object), 8u);
		CollisionVolumeNode_collision_flags(object) = 8u;
	}
	else
		vcSceneObjectSetCollisionGroups(CollisionVolumeNode_volume(object), collision_flags);
	vcSceneObjectSetUser(CollisionVolumeNode_volume(object), handle);
	g_esp = g_esp + 0x18u;
}

/* Draws a collision volume's box in red, where and as the node is. */
void CollisionVolumeNodeDraw(uint32_t object)
{
	uint32_t collision_volume_node = 0, frame = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	collision_volume_node = object;
	SceneObjectGetBounds(CollisionVolumeNode_volume(collision_volume_node), frame);
	IndexedLineListDrawTransformed(frame, 0xFFFF0000u, collision_volume_node + 0x88u, collision_volume_node + 0x7Cu, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* A sound node's destruction: destroys what is under it, takes its sound out of the quadtree or stops
   it, and releases it. */
void GameObjectReleaseSceneObject(uint32_t handle, uint32_t edx, uint32_t object)
{
	uint32_t ignored = 0, sound_2 = 0, vc_sound = 0;

	NodeDestroySubtree(handle, &ignored, &edx);
	sound_2 = SoundNode_sound(object);
	if (sound_2 != vcObjectCacheHandle)
	{
		if (sound_2 == 0u || (sound_2 & ~0xFFFFFFu) != 0u)
		{
			vcObjectRelease(SoundNode_sound(object));
			return;
		}
		vcObjectCacheHandle = sound_2;
		edx = vcClassByType(sound_2 >> 16);
		vc_sound = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(edx));
		vcObjectCacheData = vc_sound;
	}
	else
		vc_sound = vcObjectCacheData;
	if (vc_sound == 0u)
	{
		vcObjectRelease(SoundNode_sound(object));
		return;
	}
	if ((MEM8(vcSound_flags_VA(vc_sound)) & 1u) != 0u)
	{
		ObjectRemoveFromQuadtree(SoundNode_sound(object));
		vcObjectRelease(SoundNode_sound(object));
		return;
	}
	ObjectStopSoundChannelBuffer(edx, SoundNode_sound(object));
	vcObjectRelease(SoundNode_sound(object));
}

/* Gives an effect node another particle system, releasing the one it had. */
void GameObjectSetSceneObject(uint32_t object_handle, uint32_t scene_object)
{
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, object = 0, object_handle_2 = 0, object_handle_3 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ignored, &ignored_2);
		esi = object;
	}
	else
		esi = GameObjectLastObject;
	vcObjectRelease(MEM32(esi + 0xD0u));
	object_handle_3 = vcObjectAddRef(scene_object);
	MEM32(esi + 0xD0u) = object_handle_3;
	GameObjectSendSetOrToggleState(object_handle_2, 0u);
	GameObjectSendSetOrToggleState(object_handle_2, 0u);
}

typedef volatile struct
{
	float at_0[6];
} EffectNodeDraw_Locals;

/* Draws an effect node in the editor: its scene object's bounds in red, the box of its particle system's
   size in green and the facing arrow. */
void EffectNodeDraw(uint32_t object, uint32_t data, uint32_t node_handle)
{
	EffectNodeDraw_Locals *local = NULL;
	uint32_t effect_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, position = 0, rotation = 0, vc_particle_system = 0;
	uint32_t node_handle_2 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (EffectNodeDraw_Locals *)XBOX_PTR(frame);
	node_handle_2 = node_handle;
	GameObjectSendMessageToChildren(node_handle, data, &ignored, &ignored_2);
	vcSceneObjectGetBounds(EffectNode_effect_handle(object), frame);
	position = object + 0x7Cu;
	rotation = object + 0x88u;
	IndexedLineListDrawTransformed(frame, 0xFFFF0000u, rotation, position, &ignored, &ignored_2);
	effect_handle = EffectNode_effect_handle(object);
	if (effect_handle == vcObjectCacheHandle)
	{
		vc_particle_system = vcObjectCacheData;
		local->at_0[0] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[0] * -0.5);
		local->at_0[1] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[1] * -0.5);
		local->at_0[2] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[2] * -0.5);
		local->at_0[3] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[0] * 0.5);
		local->at_0[4] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[1] * 0.5);
		local->at_0[5] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[2] * 0.5);
		IndexedLineListDrawTransformed(frame, 0xFF00B400u, rotation, position, &ignored, &ignored_2);
		NodeDrawFacingArrow(node_handle_2, frame, 0xFFFF0000u);
		g_esp = g_esp + 0x18u;
		return;
	}
	if (effect_handle == 0u || (effect_handle & ~0xFFFFFFu) != 0u)
	{
		vc_particle_system = 0u;
		local->at_0[0] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[0] * -0.5);
		local->at_0[1] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[1] * -0.5);
		local->at_0[2] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[2] * -0.5);
		local->at_0[3] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[0] * 0.5);
		local->at_0[4] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[1] * 0.5);
		local->at_0[5] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[2] * 0.5);
		IndexedLineListDrawTransformed(frame, 0xFF00B400u, rotation, position, &ignored, &ignored_2);
		NodeDrawFacingArrow(node_handle_2, frame, 0xFFFF0000u);
		g_esp = g_esp + 0x18u;
		return;
	}
	vcObjectCacheHandle = effect_handle;
	vc_particle_system = MEM32((effect_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(effect_handle >> 16)));
	vcObjectCacheData = vc_particle_system;
	local->at_0[0] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[0] * -0.5);
	local->at_0[1] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[1] * -0.5);
	local->at_0[2] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[2] * -0.5);
	local->at_0[3] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[0] * 0.5);
	local->at_0[4] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[1] * 0.5);
	local->at_0[5] = (float)x87_round((double)vcParticleSystem_emitter_size(vc_particle_system)[2] * 0.5);
	IndexedLineListDrawTransformed(frame, 0xFF00B400u, rotation, position, &ignored, &ignored_2);
	NodeDrawFacingArrow(node_handle_2, frame, 0xFFFF0000u);
	g_esp = g_esp + 0x18u;
}

/* An effect node's answer to being copied: gives the copy a clone of its particle system and the same
   placement. */
void GameObjectCloneSceneObject(uint32_t source, uint32_t data, uint32_t source_handle)
{
	uint32_t clone_handle = 0, clone_handle_2 = 0;
	uint32_t source_handle_3 = 0;

	source_handle_3 = source_handle;
	clone_handle = vcObjectClone(EffectNode_effect_handle(source));
	clone_handle_2 = clone_handle;
	if (clone_handle_2 != 0u)
	{
		GameObjectSetSceneObject(MEM32(data), clone_handle_2);
		vcObjectRelease(clone_handle_2);
	}
	GameObjectCopyPlacement(source_handle_3, MEM32(data));
}

/* What a PointNode is a point of (PointNode.kind); PlayerRespawnUnit looks for the multiplayer spawn
   points (kind 7) with it. */
uint32_t PointNodeGetKind(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		return PointNode_kind(point_node);
	}
	return PointNode_kind(GameObjectLastObject);
}

/* Makes a PointNode one of a spline's control points: kind 0, index which point; sets its flag 0x80000. */
void PointNodeSetSplinePoint(uint32_t object_handle, uint32_t spline)
{
	uint32_t flags = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
	else
		point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = spline;
	flags = Node_flags(point_node) | 0x80000u;
	PointNode_kind(point_node) = 0;
	Node_flags(point_node) = flags;
}

/* Makes a PointNode the marker of a spline control point's handle: which point, and which side (0 in, 1
   out). */
void GameObjectSetSplineKindWithData(uint32_t object_handle, uint32_t spline, uint32_t data)
{
	uint32_t flags = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
	else
		point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = spline;
	flags = Node_flags(point_node) | 0x80000u;
	PointNode_kind(point_node) = 1;
	PointNode_handle_side(point_node) = data;
	Node_flags(point_node) = flags;
}

/* Makes a PointNode one of a path's points: kind 2, index which point. */
uint32_t PointNodeSetPathPoint(uint32_t edx, uint32_t object_handle, uint32_t path)
{
	uint32_t ignored = 0, ignored_2 = 0, path_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = object_handle;
	if (point_node_handle == GameObjectLastHandle)
	{
		point_node = GameObjectLastObject;
		PointNode_target_index(point_node) = path;
		PointNode_kind(point_node) = 2;
		return edx;
	}
	GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
	path_2 = path;
	PointNode_target_index(point_node) = path_2;
	PointNode_kind(point_node) = 2;
	return path_2;
}

/* Makes a PointNode the marker of one of a CiviliansNode's lanes: kind 6, index which lane. */
void PointNodeSetCivilianLane(uint32_t object_handle, uint32_t entry_index)
{
	uint32_t ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0;

	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = entry_index;
		PointNode_kind(point_node) = 6;
		return;
	}
	point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = entry_index;
	PointNode_kind(point_node) = 6;
}

/* The node a PointNode is a point of: its parent, or its parent's parent for a spline handle (a child of
   its control point); 0 for a kind over 7. */
uint32_t PointNodeGetOwner(uint32_t node_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, kind = 0, parent = 0, point_node = 0, point_node_handle = 0;
	uint32_t jump_target = 0;

	point_node_handle = node_handle;
	if (point_node_handle != GameObjectLastHandle)
		GameObjectFromHandle(point_node_handle, &point_node, &ignored, &ignored_2);
	else
		point_node = GameObjectLastObject;
	kind = PointNode_kind(point_node);
	if (kind > 7u)
		return 0u;
	jump_target = MEM32(MEM8(kind + 0xDC38Cu) * 4u + 0xDC384u);
	switch (jump_target)
	{
	case 0x0DC355u:
		parent = Node_parent(point_node);
		if (parent == GameObjectLastHandle)
			return Node_parent(GameObjectLastObject);
		GameObjectFromHandle(parent, &point_node, &ignored, &ignored_2);
		return MEM32(point_node + 0xB8u);
	case 0x0DC378u:
		return MEM32(point_node + 0xB8u);
	}
	unreachable();
}

/* The case of PointNodeGetOwner for a spline handle: the parent of its parent. */
uint32_t PointNodeGetOwnerOfHandleTail(uint32_t object)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, parent = 0;

	parent = Node_parent(object);
	if (parent != GameObjectLastHandle)
	{
		GameObjectFromHandle(parent, &node, &ignored, &ignored_2);
		return Node_parent(node);
	}
	return Node_parent(GameObjectLastObject);
}

/* The case of PointNodeGetOwner for the other kinds: the node's parent. */
uint32_t PointNodeGetOwnerParentTail(uint32_t object)
{
	return Node_parent(object);
}

typedef volatile struct
{
	uint32_t at_0[3];
	uint32_t at_C;
	uint32_t at_10;
	uint32_t at_14;
	uint32_t at_18[6];
	uint32_t at_30[3];
	uint32_t at_3C[3];
	uint32_t at_48[6];
	union { uint32_t u; float f; } at_60;
	uint32_t at_64[2];
} PointNodeDraw_Locals;

/* A PointNode's draw: by its kind, outlines the point and its number and has its owner
   (PointNodeGetOwner) draw itself, with a spline handle's line, a path point's graph links or a
   civilians lane's box. */
void PointNodeDraw(uint32_t object, uint32_t handle, uint32_t data, uint32_t sender)
{
	PointNodeDraw_Locals *local = NULL;
	uint32_t contains = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, frame = 0, handle_2 = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, kind_2 = 0, lane = 0, neighbour_count = 0, node_name = 0, own_part = 0, owner_handle = 0, path_graph_node = 0, path_graph_node_2 = 0, position = 0, rotation = 0, sender_2 = 0;
	uint32_t target_index = 0, stack_A0 = 0, stack_A4 = 0, position_4 = 0, camera = 0;
	double half_distance = 0, ignored64 = 0;

	g_esp = g_esp - 0x84u;
	frame = g_esp;
	local = (PointNodeDraw_Locals *)XBOX_PTR(frame);
	sender_2 = sender;
	handle_2 = handle;
	ebx = object;
	owner_handle = PointNodeGetOwner(handle_2);
	own_part = NodeGetOwnPart(owner_handle);
	local->at_14 = own_part;
	local->at_30[0] = 0u;
	local->at_30[1] = 0x3F800000u;
	local->at_30[2] = 0u;
	local->at_3C[0] = 0x3F800000u;
	local->at_3C[1] = 0u;
	local->at_3C[2] = 0u;
	if (sender_2 != 0u)
	{
		GameObjectSendMessageToChildren(handle_2, data, &ignored, &ignored_2);
		if ((uint32_t)PointNode_kind(ebx) == 2u && (MEM8(local->at_14 + 0x2Cu) & 1u) != 0u)
		{
			target_index = PointNode_target_index(ebx);
			owner_handle = PointNodeGetOwner(handle_2);
			contains = EntityListContainsPair(owner_handle, target_index);
			if (contains == 0u)
			{
				position = ebx + 0x7Cu;
				NodeDrawCircle(handle_2, position, 0x40A00000u, 0xFF00u, frame + 0x30u, &ignored, &ignored_2);
				NodeDrawCircle(handle_2, position, 0x40A00000u, 0xFF00u, frame + 0x3Cu, &ignored, &ignored_2);
			}
		}
		kind_2 = PointNode_kind(ebx);
		if (kind_2 == 0u || kind_2 == 2u || kind_2 == 3u || kind_2 == 4u || kind_2 == 5u)
		{
			position = ebx + 0x7Cu;
			local->at_0[0] = 0u;
			local->at_0[1] = 0x3F800000u;
			local->at_0[2] = 0u;
			NodeDrawCircle(handle_2, position, 0x40400000u, 0xFF0000FFu, frame, &ignored, &ignored_2);
			local->at_0[0] = 0x3F800000u;
			local->at_0[1] = 0u;
			local->at_0[2] = 0u;
			NodeDrawCircle(handle_2, position, 0x40400000u, 0xFF0000FFu, frame, &ignored, &ignored_2);
			CameraProjectToScreen(MEM32(data), position, frame + 0xCu, frame + 0x10u);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetScale_entry, 0x000DCB70u, 1, 0x3F800000u);
			x87_pop();
			ignored64 = vcTextSetSize(0x41800000u);
			eax = x86_call(vcFormat_entry, 0x000DCB90u, 2, DecimalFormat_VA, PointNode_target_index(ebx) + 1u);
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_C + 4.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_10 + 3.0)), 0xFF373737u, eax);
			eax = x86_call(vcFormat_entry, 0x000DCBCEu, 2, DecimalFormat_VA, PointNode_target_index(ebx) + 1u);
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_C + 3.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_10 + 2.0)), 0xFFFFFFFFu, eax);
			kind = PointNode_kind(ebx);
			local->at_18[0] = 0xBFC00000u;
			local->at_18[1] = 0xBFC00000u;
			local->at_18[2] = 0xBFC00000u;
			local->at_18[3] = 0x3FC00000u;
			local->at_18[4] = 0x3FC00000u;
			local->at_18[5] = 0x3FC00000u;
			if (kind == 3u || kind == 5u)
				NodeDrawFacingArrow(handle_2, frame + 0x18u, 0xFF0000FFu);
			g_esp = g_esp + 0x84u;
			return;
		}
		if (kind_2 != 7u)
		{
			if (kind_2 != 1u)
			{
				if (kind_2 != 6u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				stack_A0 = PointNode_target_index(ebx);
				owner_handle = PointNodeGetOwner(handle_2);
				lane = CiviliansNodeGetLane(owner_handle, stack_A0, frame + 0x6Cu, frame + 0x14u, frame);
				if (lane == 0u || local->at_14 == 0u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				rotation = ebx + 0x88u;
				local->at_18[0] = 0u;
				local->at_18[1] = 0u;
				local->at_18[2] = 0u;
				IndexedLineListDrawTransformed(frame + 0x6Cu, 0xFF00FF00u, rotation, frame + 0x18u, &ignored, &ignored_2);
				if (x87_float(local->at_0[0]) < 0.0001f && x87_float(local->at_0[0]) > -0.0001f && x87_float(local->at_0[1]) < 0.0001f && x87_float(local->at_0[1]) > -0.0001f && x87_float(local->at_0[2]) < 0.0001f && x87_float(local->at_0[2]) > -0.0001f)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				eax = local->at_0[1];
				ecx = local->at_0[2];
				local->at_48[3] = local->at_0[0];
				local->at_48[4] = eax;
				local->at_48[5] = ecx;
				vcBoxCenter(frame + 0x6Cu, frame + 0x48u);
				half_distance = VectorHalfDistance(frame + 0x6Cu);
				local->at_60.f = (float)x87_round(half_distance * 0.75);
				LineListDrawTransformed(frame + 0x48u, 0xFF00FF00u, 0xFF0000FFu, rotation, frame + 0x18u);
				g_esp = g_esp + 0x84u;
				return;
			}
			owner_handle = PointNodeGetOwner(handle_2);
			eax = NodeGetVcObject(owner_handle);
			vcObjectCacheResolve(&eax, &ignored_3);
			esi = eax;
			eax = MEM32(esi + 0xBCu);
			vcObjectCacheResolve(&eax, &ignored_3);
			ecx = PointNode_target_index(ebx) * 0x2Cu;
			local->at_48[0] = 0x3F800000u;
			local->at_48[1] = 0u;
			local->at_48[2] = 0u;
			local->at_48[3] = 0u;
			local->at_48[4] = 0x3F800000u;
			local->at_48[5] = 0u;
			local->at_60.u = 0u;
			local->at_64[0] = 0u;
			local->at_64[1] = 0x3F800000u;
			local->at_18[0] = 0xBFC00000u;
			local->at_18[1] = 0xBFC00000u;
			local->at_18[2] = 0xBFC00000u;
			local->at_18[3] = 0x3FC00000u;
			local->at_18[4] = 0x3FC00000u;
			local->at_18[5] = 0x3FC00000u;
			ecx += MEM32(eax + 0x28u);
			if ((uint32_t)PointNode_handle_side(ebx) != 0u)
			{
				local->at_0[0] = MEM32(ecx + 0x18u);
				local->at_0[1] = MEM32(ecx + 0x1Cu);
				local->at_0[2] = MEM32(ecx + 0x20u);
			}
			else
			{
				local->at_0[0] = MEM32(ecx + 0xCu);
				local->at_0[1] = MEM32(ecx + 0x10u);
				local->at_0[2] = MEM32(ecx + 0x14u);
			}
			ebx = esi + 0x24u;
			LineVerticesDrawTransformed(ecx, frame, 0xFFC864C8u, esi, ebx, &ignored, &ignored_2);
			BoundingBoxTransformByMatrix(frame + 0x6Cu, frame + 0x18u, frame + 0x48u, frame);
			IndexedLineListDrawTransformed(frame + 0x6Cu, 0xFFC864C8u, esi, ebx, &ignored, &ignored_2);
			g_esp = g_esp + 0x84u;
			return;
		}
		ebx += 0x7Cu;
		local->at_0[0] = 0u;
		local->at_0[1] = 0x3F800000u;
		local->at_0[2] = 0u;
		NodeDrawCircle(handle_2, ebx, 0x40400000u, 0xFF0000FFu, frame, &ignored, &ignored_2);
		local->at_0[0] = 0x3F800000u;
		local->at_0[1] = 0u;
		local->at_0[2] = 0u;
		NodeDrawCircle(handle_2, ebx, 0x40400000u, 0xFF0000FFu, frame, &ignored, &ignored_2);
		CameraProjectToScreen(MEM32(data), ebx, frame + 0xCu, frame + 0x10u);
		g_esp = g_esp + 0x84u;
		return;
	}
	owner_handle = PointNodeGetOwner(handle_2);
	GameObjectSendMessage(0x2AF8u, sender_2, owner_handle, data, 0x14u, 0u, &ignored, &ignored_2, &ignored_3);
	position = ebx + 0x7Cu;
	IndexedLineListDrawScaled(data, ebx + 0x88u, position, 0x40000000u);
	kind_2 = PointNode_kind(ebx);
	if (kind_2 != 2u)
	{
		if (kind_2 != 4u)
		{
			if (kind_2 != 5u)
			{
				if (kind_2 != 6u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				owner_handle = PointNodeGetOwner(handle_2);
				GameObjectSendMessage(0x2AF8u, Node_parent(ebx), owner_handle, data, 0x14u, 0u, &ignored, &ignored_2, &ignored_3);
				g_esp = g_esp + 0x84u;
				return;
			}
			owner_handle = PointNodeGetOwner(handle_2);
			GameObjectSendMessage(0x2AF8u, Node_parent(ebx), owner_handle, data, 0x14u, 0u, &ignored, &ignored_2, &ignored_3);
			NodeDrawCircle(handle_2, position, 0x40A00000u, 0xFF00FF00u, frame + 0x30u, &ignored, &ignored_2);
			NodeDrawCircle(handle_2, position, 0x40A00000u, 0xFF00FF00u, frame + 0x3Cu, &ignored, &ignored_2);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetScale_entry, 0x000DC649u, 1, 0x3F800000u);
			x87_pop();
			ignored64 = vcTextSetSize(0x41800000u);
			stack_A0 = frame + 0x10u;
			stack_A4 = frame + 0xCu;
			position_4 = position;
			camera = MEM32(data);
		}
		else
		{
			owner_handle = PointNodeGetOwner(handle_2);
			GameObjectSendMessage(0x2AF8u, Node_parent(ebx), owner_handle, data, 0x14u, 0u, &ignored, &ignored_2, &ignored_3);
			NodeDrawCircle(handle_2, position, 0x40A00000u, 0xFFFF0000u, frame + 0x30u, &ignored, &ignored_2);
			NodeDrawCircle(handle_2, position, 0x40A00000u, 0xFFFF0000u, frame + 0x3Cu, &ignored, &ignored_2);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetScale_entry, 0x000DC5BCu, 1, 0x3F800000u);
			x87_pop();
			ignored64 = vcTextSetSize(0x41800000u);
			stack_A0 = frame + 0x10u;
			stack_A4 = frame + 0xCu;
			position_4 = position;
			camera = MEM32(data);
		}
		CameraProjectToScreen(camera, position_4, stack_A4, stack_A0);
		node_name = NodeGetName(handle_2);
		eax = x86_call(vcFormat_entry, 0x000DC67Bu, 2, StringFormat_VA, node_name);
		vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_C + 4.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_10 + 3.0)), 0xFF373737u, eax);
		node_name = NodeGetName(handle_2);
		eax = x86_call(vcFormat_entry, 0x000DC6B8u, 2, StringFormat_VA, node_name);
		vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)local->at_C + 3.0)), float_to_bits((float)x87_round((double)(int32_t)local->at_10 + 2.0)), 0xFFFFFFFFu, eax);
		g_esp = g_esp + 0x84u;
		return;
	}
	eax = local->at_14;
	if (eax == 0u || (MEM8(eax + 0x2Cu) & 1u) == 0u)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	target_index = PointNode_target_index(ebx);
	owner_handle = PointNodeGetOwner(handle_2);
	path_graph_node_2 = PathNodeFindByObjectAndIndex(owner_handle, target_index);
	path_graph_node = path_graph_node_2;
	if (path_graph_node == 0u)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	i = 0u;
	if (PathGraphNode_neighbour_count(path_graph_node) <= 0)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	local->at_14 = path_graph_node + 0x18u;
	do
	{
		eax = PathGraphNodeGetPosition(MEM32(local->at_14), frame + 0x18u);
		if (eax != 0u)
		{
			NodeDrawCircle(handle_2, frame + 0x18u, 0x40A00000u, 0xFFFF0000u, frame + 0x30u, &ignored, &ignored_2);
			NodeDrawCircle(handle_2, frame + 0x18u, 0x40A00000u, 0xFFFF0000u, frame + 0x3Cu, &ignored, &ignored_2);
		}
		neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
		local->at_14 = local->at_14 + 4u;
		i++;
	} while ((int32_t)i < (int32_t)neighbour_count);
	g_esp = g_esp + 0x84u;
}

/* A PointNode's answer to being moved: writes its new place back into what owns it, by its kind (spline
   point or handle, path point, spawn group point, box corner, civilian lane). */
void GameObjectDispatchStateTargetAction(uint32_t handle, uint32_t object)
{
	uint32_t kind = 0, owner_handle = 0;
	uint32_t target_index = 0, stack = 0, target_index_2 = 0, handle_2 = 0;

	kind = PointNode_kind(object);
	if (kind > 6u)
		return;
	switch (kind)
	{
	case 0:
		target_index = PointNode_target_index(object);
		stack = handle;
		owner_handle = PointNodeGetOwner(handle);
		SplineNodeMovePoint(owner_handle, stack, target_index);
		return;
	case 1:
		stack = PointNode_handle_side(object);
		target_index_2 = PointNode_target_index(object);
		handle_2 = handle;
		owner_handle = PointNodeGetOwner(handle);
		GameObjectTargetActionApplyTransform(owner_handle, handle_2, target_index_2, stack);
		return;
	case 2:
		target_index = PointNode_target_index(object);
		stack = handle;
		owner_handle = PointNodeGetOwner(handle);
		PathNodeMovePoint(owner_handle, stack, target_index);
		return;
	case 3:
		target_index = PointNode_target_index(object);
		stack = handle;
		owner_handle = PointNodeGetOwner(handle);
		SpawnGroupNodeMovePoint(owner_handle, stack, target_index);
		return;
	case 4:
		target_index = PointNode_target_index(object);
		stack = handle;
		owner_handle = PointNodeGetOwner(handle);
		BoxVolumeNodeCornerMoved(owner_handle, stack, target_index);
		return;
	case 6:
		target_index = PointNode_target_index(object);
		stack = handle;
		owner_handle = PointNodeGetOwner(handle);
		CiviliansNodeUpdateEntryBounds(owner_handle, stack, target_index);
		return;
	case 5:
		return;
	}
}

/* Starts the highlight of a mission menu item growing, from its first step. */
uint32_t MissionMenuElementStartPulse(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = object_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
		MissionMenuElement_pulse(mission_menu_element) = 1u;
		MissionMenuElement_pulse_time(mission_menu_element) = vcGameTime;
		return mission_menu_element;
	}
	mission_menu_element = GameObjectLastObject;
	MissionMenuElement_pulse(mission_menu_element) = 1u;
	MissionMenuElement_pulse_time(mission_menu_element) = vcGameTime;
	return mission_menu_element;
}

/* Draws the radar's marks: the entities that may be targeted, by their side's colour with the player's
   target standing out, and the items on show. */
void RadarElementDrawBlips(uint32_t element_handle, uint32_t above, uint32_t proximity)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_handle = 0, esi = 0, flags = 0, frame = 0, game_object_family = 0, i = 0, i_2 = 0, ignored = 0, ignored_2 = 0, object = 0, player = 0, player_handle = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, valid_target = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, player_2 = 0, stack_4C = 0, proximity_2 = 0, above_2 = 0, element_handle_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	element_handle_2 = element_handle;
	above_2 = above;
	proximity_2 = proximity;
	radar_element_handle = element_handle;
	if (radar_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(radar_element_handle, &radar_element, &ignored, &ignored_2);
		radar_element_2 = radar_element;
	}
	else
		radar_element_2 = GameObjectLastObject;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	player_2 = player;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != ecx)
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		else
			player = GameObjectLastObject;
		GameObjectFromHandle(Player_entity_handle(player), &entity, &ignored, &ignored_2);
		stack_4C = entity;
	}
	else
		stack_4C = GameObjectLastObject;
	if (stack_4C == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	game_object_family = GameObjectFamilies(2);
	stack_3C = 0u;
	if (GameObjectFamily_type_count(game_object_family) > 0)
	{
		stack_44 = 0x10u;
		do
		{
			esi = MEM32(stack_44 + game_object_family);
			stack_38 = esi;
			if (esi != 0u)
			{
				eax = MEM32(esi + 0x28u);
				i = 0u;
				stack = eax;
				stack_40 = 0u;
				if ((int32_t)eax > 0)
				{
					do
					{
						ebx = MEM32((MEM32(esi) + 0x1Cu) * i + MEM32(esi + 0x24u));
						if ((int32_t)(ebx & 0x7F800000u) > 0)
						{
							if (ebx != GameObjectLastHandle)
							{
								GameObjectFromHandle(ebx, &object, &ignored, &ignored_2);
								ebp = object;
							}
							else
								ebp = GameObjectLastObject;
							eax = ((int32_t)ebx >> 11) & 0x7Fu;
							if (((int32_t)eax < 0x46 || (int32_t)eax > 0x4D) && eax != 0x22u && eax != 0x31u && eax != 0x32u && eax != 0x33u && MEM32(ebp + 0x244u) == 0u && ebx != MEM32(player_2 + 0x44u))
							{
								valid_target = HandleIsValidTarget(ebx);
								if (valid_target != 0u)
								{
									eax = MEM32(ebp + 0x184u);
									if (eax != 0xFFFFFFFFu)
									{
										esi = 5u;
										edi = 0xFF0000FFu;
										if (eax != 1u)
											edi = 0xFFFFFF00u;
									}
									else
									{
										esi = 4u;
										edi = 0xFFFF0000u;
									}
									entity_handle = ObjectGetTargetHandle(stack_4C);
									zero = ebx - entity_handle == 0u;
									GameObjectDrawRadarMarker(ebp + 8u, element_handle_2, esi, (((zero == 0u) - 1u) & 0xAu) - 1u, edi, above_2, proximity_2);
									i = stack_40;
									esi = stack_38;
								}
							}
						}
						i++;
						stack_40 = i;
					} while ((int32_t)i < (int32_t)stack);
					game_object_family = GameObjectFamilies(2);
				}
			}
			eax = stack_3C + 1u;
			stack_3C = eax;
			stack_44 = stack_44 + 4u;
		} while ((int32_t)eax < GameObjectFamily_type_count(game_object_family));
	}
	game_object_family = GameObjectFamilies(6);
	stack_40 = 0u;
	if (GameObjectFamily_type_count(game_object_family) <= 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	stack_44 = 0x10u;
	do
	{
		edi = MEM32(stack_44 + game_object_family);
		stack = edi;
		if (edi != 0u)
		{
			eax = MEM32(edi + 0x28u);
			i_2 = 0u;
			stack_38 = eax;
			stack_3C = 0u;
			if ((int32_t)eax > 0)
			{
				do
				{
					esi = MEM32((MEM32(edi) + 0x1Cu) * i_2 + MEM32(edi + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							GameObjectFromHandle(esi, &object, &ignored, &ignored_2);
							ebp = object;
						}
						else
							ebp = GameObjectLastObject;
						if (ebp != 0u)
						{
							flags = vcSceneObjectGetFlags(MEM32(ebp + 0x54u));
							if ((flags & 4u) == 0u)
							{
								edi = 6u;
								ebx = 0xFF00FF00u;
								if ((esi & 0x3F800u) == 0x1800u)
								{
									edi = 4u;
									ebx = 0xFFFF0000u;
								}
								vcSceneObjectGetTransform(MEM32(ebp + 0x54u), frame + 0xCu, frame);
								GameObjectDrawRadarMarker(frame, element_handle_2, edi, 0xFFFFFFFFu, ebx, above_2, proximity_2);
								i_2 = stack_3C;
								edi = stack;
							}
						}
					}
					i_2++;
					stack_3C = i_2;
				} while ((int32_t)i_2 < (int32_t)stack_38);
				game_object_family = GameObjectFamilies(6);
			}
		}
		eax = stack_40 + 1u;
		stack_40 = eax;
		stack_44 = stack_44 + 4u;
	} while ((int32_t)eax < GameObjectFamily_type_count(game_object_family));
	g_esp = g_esp + 0x30u;
}

/* The change of a flying entity's yaw and pitch speed this frame, towards its turn and control_pitch
   within the spec's rates and pitch limits. */
void EntityComputeFlyingTurnAcceleration(uint32_t entity, uint32_t spec, uint32_t vector3, uint32_t mass)
{
	uint8_t motion_flags = 0;
	uint32_t edx = 0, yaw_rate = 0;
	uint32_t stack = 0;
	float stack_8 = 0, stack_C = 0;
	double f0 = 0, y = 0;

	Vector3_z(vector3) = 0.0f;
	Vector3_y(vector3) = 0.0f;
	Vector3_x(vector3) = 0.0f;
	if ((double)Entity_turn(entity) != 0.0f || (double)Entity_yaw_speed(entity) != 0.0f)
	{
		f0 = 1.0;
		yaw_rate = EntitySpec_yaw_rate(spec);
		stack = MEM32(yaw_rate);
		stack_C = (float)FLOAT_AT(EntitySpec_yaw_thrust(spec));
		motion_flags = (uint8_t)Entity_motion_flags(entity);
		stack_8 = (float)FLOAT_AT(EntitySpec_yaw_brake(spec));
		if ((motion_flags & 0x10u) == 0u)
		{
			if ((motion_flags & 0x20u) != 0u)
			{
				if (!((double)Entity_turn(entity) > 0.0f))
					f0 = x87_round(x87_round(1.0 - fabs((double)Entity_turn(entity))) * 0.6666667f);
				else
					f0 = 1.5;
			}
		}
		else if ((double)Entity_turn(entity) < 0.0f)
			f0 = 1.5;
		else
			f0 = x87_round(x87_round(1.0 - fabs((double)Entity_turn(entity))) * 0.6666667f);
		stack = float_to_bits((float)x87_round(x87_float(stack) * f0));
		stack_C = (float)x87_round(stack_C * f0);
		f0 = x87_round(fabs((double)Entity_yaw_speed(entity)) / FLOAT_AT(yaw_rate));
		if (1.0 > f0)
			f0 = 1.0;
		stack_8 = (float)x87_round(f0 * stack_8);
		y = x87_round(x87_round(x87_round(x87_round(x87_float(stack) * (double)Entity_turn(entity)) - (double)Entity_yaw_speed(entity)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(y * (double)Entity_yaw_speed(entity)) >= 0.0f))
		{
			stack = float_to_bits(-stack_8);
			if (!(y < x87_float(stack)))
			{
				if (y > stack_8)
					y = stack_8;
			}
			else
				y = x87_float(stack);
		}
		else
		{
			stack = float_to_bits(-stack_C);
			if (!(y < x87_float(stack)))
			{
				if (y > stack_C)
					y = stack_C;
			}
			else
				y = x87_float(stack);
		}
		Vector3_y(vector3) = (float)y;
	}
	if ((double)Entity_control_pitch(entity) == 0.0f && (double)Entity_pitch_speed(entity) == 0.0f)
		return;
	f0 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(spec)) * (double)Entity_control_pitch(entity));
	if (((Entity_flags(entity) >> 8) & 8u) != 0u)
		f0 = x87_round(f0 * 1.25);
	f0 = x87_round(x87_round(x87_round(f0 - (double)Entity_pitch_speed(entity)) * x87_float(mass)) * 30.30303f);
	if (!(x87_round(f0 * (double)Entity_pitch_speed(entity)) >= 0.0f))
	{
		edx = EntitySpec_pitch_brake(spec);
		stack = float_to_bits((float)-FLOAT_AT(edx));
		if (f0 < x87_float(stack))
		{
			Vector3_x(vector3) = (float)x87_float(stack);
			return;
		}
		if (f0 > FLOAT_AT(edx))
			f0 = FLOAT_AT(edx);
		Vector3_x(vector3) = (float)f0;
		return;
	}
	edx = EntitySpec_pitch_thrust(spec);
	stack = float_to_bits((float)-FLOAT_AT(edx));
	if (f0 < x87_float(stack))
	{
		Vector3_x(vector3) = (float)x87_float(stack);
		return;
	}
	if (f0 > FLOAT_AT(edx))
		f0 = FLOAT_AT(edx);
	Vector3_x(vector3) = (float)f0;
}

/* The change of a Veritech fighter's roll, yaw and pitch speed this frame from the stick, within the
   spec's rates and pitch limits. */
void VeritechComputeFighterTurnAcceleration(uint32_t spec, uint32_t entity_handle, uint32_t turn_change, uint32_t entity, uint32_t mass)
{
	uint8_t motion_flags = 0;
	uint32_t edi = 0, entity_spec = 0, mass_2 = 0, yaw_rate = 0;
	uint32_t stack = 0, mass_3 = 0;
	float stack_8 = 0, stack_C = 0;
	double f0 = 0, y = 0, z = 0;

	mass_3 = mass;
	entity_spec = spec;
	Vector3_z(turn_change) = 0.0f;
	Vector3_y(turn_change) = 0.0f;
	Vector3_x(turn_change) = 0.0f;
	mass_2 = mass;
	z = EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, 2u);
	Vector3_z(turn_change) = (float)z;
	if ((double)Entity_turn(entity) != 0.0f || (double)Entity_yaw_speed(entity) != 0.0f)
	{
		yaw_rate = EntitySpec_yaw_rate(entity_spec);
		f0 = 1.0;
		motion_flags = (uint8_t)Entity_motion_flags(entity);
		stack = MEM32(yaw_rate);
		stack_C = (float)FLOAT_AT(EntitySpec_yaw_thrust(entity_spec));
		stack_8 = (float)FLOAT_AT(EntitySpec_yaw_brake(entity_spec));
		if ((motion_flags & 0x10u) == 0u)
		{
			if ((motion_flags & 0x20u) != 0u)
			{
				if (!((double)Entity_turn(entity) > 0.0f))
					f0 = 0.6666667f;
				else
					f0 = 1.5;
			}
		}
		else if ((double)Entity_turn(entity) < 0.0f)
			f0 = 1.5;
		else
			f0 = 0.6666667f;
		stack = float_to_bits((float)x87_round(x87_float(stack) * f0));
		stack_C = (float)x87_round(stack_C * f0);
		f0 = x87_round(fabs((double)Entity_yaw_speed(entity)) / FLOAT_AT(yaw_rate));
		if (1.0 > f0)
			f0 = 1.0;
		stack_8 = (float)x87_round(f0 * stack_8);
		y = x87_round(x87_round(x87_round(x87_round(x87_float(stack) * (double)Entity_turn(entity)) - (double)Entity_yaw_speed(entity)) * x87_float(mass_3)) * 30.30303f);
		if (!(x87_round(y * (double)Entity_yaw_speed(entity)) >= 0.0f))
		{
			stack = float_to_bits(-stack_8);
			if (!(y < x87_float(stack)))
			{
				if (y > stack_8)
					y = stack_8;
			}
			else
				y = x87_float(stack);
		}
		else
		{
			stack = float_to_bits(-stack_C);
			if (!(y < x87_float(stack)))
			{
				if (y > stack_C)
					y = stack_C;
			}
			else
				y = x87_float(stack);
		}
		Vector3_y(turn_change) = (float)y;
	}
	if ((double)Entity_control_pitch(entity) == 0.0f && (double)Entity_pitch_speed(entity) == 0.0f)
		return;
	f0 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(entity_spec)) * (double)Entity_control_pitch(entity));
	if (((Entity_flags(entity) >> 8) & 8u) != 0u)
		f0 = x87_round(f0 * 1.25);
	f0 = x87_round(x87_round(x87_round(f0 - (double)Entity_pitch_speed(entity)) * x87_float(mass_3)) * 30.30303f);
	if (!(x87_round(f0 * (double)Entity_pitch_speed(entity)) >= 0.0f))
	{
		edi = EntitySpec_pitch_brake(entity_spec);
		stack = float_to_bits((float)-FLOAT_AT(edi));
		if (f0 < x87_float(stack))
		{
			Vector3_x(turn_change) = (float)x87_float(stack);
			return;
		}
		if (f0 > FLOAT_AT(edi))
			f0 = FLOAT_AT(edi);
		Vector3_x(turn_change) = (float)f0;
		return;
	}
	edi = EntitySpec_pitch_thrust(entity_spec);
	stack = float_to_bits((float)-FLOAT_AT(edi));
	if (f0 < x87_float(stack))
	{
		Vector3_x(turn_change) = (float)x87_float(stack);
		return;
	}
	if (f0 > FLOAT_AT(edi))
		f0 = FLOAT_AT(edi);
	Vector3_x(turn_change) = (float)f0;
}

/* Works out a vehicle's velocity along its own three axes and keeps none of it: it has no effect.
   EntityMoveVehicle calls it last. */
uint32_t GameObjectGetSceneTransform(uint32_t object)
{
	object += 0x14u;
	return object;
}

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float at_8;
} EntityComputeVehicleTurnAcceleration_Locals;

/* The change of a vehicle's turn speeds this frame, from turn, its speed and whether it is on the
   ground. */
void EntityComputeVehicleTurnAcceleration(uint32_t turn_change, uint32_t vehicle, uint32_t spec, uint32_t entity_handle, uint32_t mass)
{
	EntityComputeVehicleTurnAcceleration_Locals *local = NULL;
	uint32_t boost = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, mass_2 = 0, speed_forward = 0;
	uint32_t entity_handle_2 = 0;
	float stack = 0;
	float velocity = 0;
	double f0 = 0, roll_angle = 0, z = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (EntityComputeVehicleTurnAcceleration_Locals *)XBOX_PTR(frame);
	entity_handle_2 = entity_handle;
	velocity = Entity_velocity(vehicle)[2];
	local->at_0 = Entity_velocity(vehicle)[0];
	local->at_8 = velocity;
	local->at_4 = 0u;
	VectorNormalize(frame, &ignored, &f0);
	boost = EntitySpec_boost(spec);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(spec);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(spec)) * FLOAT_AT(boost))));
	if (!(f0 > 0.65f))
		f0 = 0.65f;
	edx = 0u;
	Vector3_z(turn_change) = 0.0f;
	Vector3_y(turn_change) = 0.0f;
	Vector3_x(turn_change) = 0.0f;
	if ((double)Entity_turn(vehicle) == 0.0f && (double)Entity_yaw_speed(vehicle) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(vehicle);
		Entity_flags(vehicle) &= ~0x800u;
		Entity_control_roll(vehicle) = 0.0f;
		Entity_roll_target(vehicle) = 0.0f;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(vehicle) != 0.0f)
		{
			mass_2 = mass;
			z = EntityComputeRollAcceleration(entity_handle_2, vehicle, spec, mass_2, edx);
			Vector3_z(turn_change) = (float)z;
		}
		g_esp = g_esp + 0xCu;
		return;
	}
	if ((MEM8(Entity_last_motion_flags_VA(vehicle)) & 1u) == 0u)
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate_air(spec)) * (double)Entity_turn(vehicle))) - (double)Entity_yaw_speed(vehicle)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(vehicle)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake_air(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(vehicle);
				Entity_flags(vehicle) &= ~0x800u;
				Entity_control_roll(vehicle) = 0.0f;
				Entity_roll_target(vehicle) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(vehicle) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(entity_handle_2, vehicle, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust_air(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(vehicle);
				Entity_flags(vehicle) &= ~0x800u;
				Entity_control_roll(vehicle) = 0.0f;
				Entity_roll_target(vehicle) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(vehicle) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(entity_handle_2, vehicle, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
	}
	else
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(spec)) * (double)Entity_turn(vehicle))) - (double)Entity_yaw_speed(vehicle)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(vehicle)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(vehicle);
				Entity_flags(vehicle) &= ~0x800u;
				Entity_control_roll(vehicle) = 0.0f;
				Entity_roll_target(vehicle) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(vehicle) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(entity_handle_2, vehicle, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (f0 < stack)
			{
				Vector3_y(turn_change) = stack;
				roll_angle = (double)Entity_roll_angle(vehicle);
				Entity_flags(vehicle) &= ~0x800u;
				Entity_control_roll(vehicle) = 0.0f;
				Entity_roll_target(vehicle) = 0.0f;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(vehicle) != 0.0f)
				{
					mass_2 = mass;
					z = EntityComputeRollAcceleration(entity_handle_2, vehicle, spec, mass_2, edx);
					Vector3_z(turn_change) = (float)z;
				}
				g_esp = g_esp + 0xCu;
				return;
			}
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	Vector3_y(turn_change) = (float)f0;
	roll_angle = (double)Entity_roll_angle(vehicle);
	Entity_flags(vehicle) &= ~0x800u;
	Entity_control_roll(vehicle) = 0.0f;
	Entity_roll_target(vehicle) = 0.0f;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(vehicle) != 0.0f)
	{
		mass_2 = mass;
		z = EntityComputeRollAcceleration(entity_handle_2, vehicle, spec, mass_2, edx);
		Vector3_z(turn_change) = (float)z;
	}
	g_esp = g_esp + 0xCu;
}

/* Adds one frame of turn acceleration to a vehicle's turn speeds, turns its orientation by the yaw and
   carries its roll_angle on, wrapped to 180 either way. */
void EntityIntegrateVehicleTurn(uint32_t entity, uint32_t orientation, uint32_t turn_force, uint32_t mass, uint32_t new_orientation, uint32_t transposed_matrix, uint32_t turn_rates, uint32_t roll)
{
	uint32_t eax = 0, ebx = 0, frame = 0, ignored = 0, matrix3x3 = 0, matrix3x3_2 = 0, matrix3x3_3 = 0, matrix3x3_4 = 0, matrix3x3_5 = 0, pitch_speed_ptr = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, yx_ptr = 0, zx_ptr = 0, zx_ptr_2 = 0, zx_ptr_3 = 0;
	float stack_1FFFE8 = 0, stack_1FFFFC = 0;
	float roll_angle = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, xx = 0, xy = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	matrix3x3 = orientation;
	matrix3x3_2 = new_orientation;
	matrix3x3_3 = transposed_matrix;
	stack_1FFFE8 = (float)x87_round(1.0 / x87_float(mass));
	vector3 = turn_force;
	eax = frame;
	f1 = x87_round((double)Vector3_y(vector3) * stack_1FFFE8);
	t1 = x87_round((double)Vector3_z(vector3) * stack_1FFFE8);
	MEMF(eax) = (float)x87_round((double)Vector3_x(vector3) * stack_1FFFE8);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame;
	pitch_speed_ptr = entity + 0x54u;
	vector3_2 = turn_rates;
	t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u)) + FLOAT_AT(pitch_speed_ptr));
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(pitch_speed_ptr + 4u));
	Vector3_z(vector3_2) = (float)x87_round(x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u)) + FLOAT_AT(pitch_speed_ptr + 8u));
	Vector3_x(vector3_2) = (float)t2;
	Vector3_y(vector3_2) = (float)t3;
	vector3_3 = turn_rates;
	if ((double)Vector3_y(vector3_3) < 0.0001f && (double)Vector3_y(vector3_3) > -0.0001f)
		Vector3_y(vector3_3) = 0.0f;
	if ((double)Vector3_z(vector3_3) < 0.0001f && (double)Vector3_z(vector3_3) > -0.0001f)
		Vector3_z(vector3_3) = 0.0f;
	Matrix3x3_xx(matrix3x3_3) = Matrix3x3_xx(matrix3x3);
	Matrix3x3_xy(matrix3x3_3) = Matrix3x3_xy(matrix3x3);
	Matrix3x3_xz(matrix3x3_3) = Matrix3x3_xz(matrix3x3);
	Matrix3x3_yx(matrix3x3_3) = Matrix3x3_yx(matrix3x3);
	Matrix3x3_yy(matrix3x3_3) = Matrix3x3_yy(matrix3x3);
	Matrix3x3_yz(matrix3x3_3) = Matrix3x3_yz(matrix3x3);
	ebx = matrix3x3 + 0x18u;
	Matrix3x3_zx(matrix3x3_3) = Matrix3x3_zx(matrix3x3);
	zx_ptr_3 = matrix3x3_3 + 0x18u;
	Matrix3x3_zy(matrix3x3_3) = Matrix3x3_zy(matrix3x3);
	Matrix3x3_zz(matrix3x3_3) = Matrix3x3_zz(matrix3x3);
	roll_angle = Entity_roll_angle(entity);
	if ((double)Vector3_y(vector3_3) != 0.0f)
	{
		f0 = x87_round((double)Vector3_y(vector3_3) * 0.00057595863f);
		stack_1FFFE8 = (float)x87_cos(f0);
		zx_ptr = zx_ptr_3;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * stack_1FFFE8);
		t4 = x87_round(FLOAT_AT(ebx + 8u) * stack_1FFFE8);
		MEMF(zx_ptr) = (float)x87_round(FLOAT_AT(ebx) * stack_1FFFE8);
		MEMF(zx_ptr + 4u) = (float)f1;
		MEMF(zx_ptr + 8u) = (float)t4;
		stack_1FFFFC = (float)x87_sin((float)f0);
		matrix3x3_4 = orientation;
		zx_ptr_2 = zx_ptr_3;
		zx_ptr = zx_ptr_3;
		t5 = x87_round(x87_round((double)Matrix3x3_xx(matrix3x3_4) * stack_1FFFFC) + FLOAT_AT(zx_ptr_2));
		t6 = x87_round(x87_round((double)Matrix3x3_xy(matrix3x3_4) * stack_1FFFFC) + FLOAT_AT(zx_ptr_2 + 4u));
		MEMF(zx_ptr + 8u) = (float)x87_round(x87_round((double)Matrix3x3_xz(matrix3x3_4) * stack_1FFFFC) + FLOAT_AT(zx_ptr_2 + 8u));
		MEMF(zx_ptr) = (float)t5;
		MEMF(zx_ptr + 4u) = (float)t6;
		VectorNormalize(zx_ptr_3, &ignored, &ignored64);
		yx_ptr = matrix3x3_3 + 0xCu;
		zx_ptr_2 = zx_ptr_3;
		matrix3x3_5 = transposed_matrix;
		xx = x87_round(x87_round(FLOAT_AT(yx_ptr + 4u) * FLOAT_AT(zx_ptr_2 + 8u)) - x87_round(FLOAT_AT(yx_ptr + 8u) * FLOAT_AT(zx_ptr_2 + 4u)));
		xy = x87_round(x87_round(FLOAT_AT(yx_ptr + 8u) * FLOAT_AT(zx_ptr_2)) - x87_round(FLOAT_AT(yx_ptr) * FLOAT_AT(zx_ptr_2 + 8u)));
		Matrix3x3_xz(matrix3x3_5) = (float)x87_round(x87_round(FLOAT_AT(yx_ptr) * FLOAT_AT(zx_ptr_2 + 4u)) - x87_round(FLOAT_AT(yx_ptr + 4u) * FLOAT_AT(zx_ptr_2)));
		Matrix3x3_xy(matrix3x3_5) = (float)xy;
		Matrix3x3_xx(matrix3x3_5) = (float)xx;
		vector3_3 = turn_rates;
	}
	f0 = x87_round(x87_round((double)Vector3_z(vector3_3) * 0.033f) + (double)roll_angle);
	if (f0 < -1.8e+02)
	{
		do
		{
			f0 = x87_round(f0 + 3.6e+02);
		} while (f0 < -1.8e+02);
	}
	if (f0 > 1.8e+02)
	{
		do
		{
			f0 = x87_round(f0 - 3.6e+02);
		} while (f0 > 1.8e+02);
	}
	Matrix3x3_xx(matrix3x3_2) = Matrix3x3_xx(matrix3x3_3);
	Matrix3x3_xy(matrix3x3_2) = Matrix3x3_yx(matrix3x3_3);
	Matrix3x3_xz(matrix3x3_2) = MEMF(zx_ptr_3);
	Matrix3x3_yx(matrix3x3_2) = Matrix3x3_xy(matrix3x3_3);
	Matrix3x3_yy(matrix3x3_2) = Matrix3x3_yy(matrix3x3_3);
	Matrix3x3_yz(matrix3x3_2) = Matrix3x3_zy(matrix3x3_3);
	Matrix3x3_zx(matrix3x3_2) = Matrix3x3_xz(matrix3x3_3);
	Matrix3x3_zy(matrix3x3_2) = Matrix3x3_yz(matrix3x3_3);
	Matrix3x3_zz(matrix3x3_2) = Matrix3x3_zz(matrix3x3_3);
	MEMF(roll) = (float)f0;
	g_esp = g_esp + 0xCu;
}

typedef volatile struct
{
	uint32_t at_0[27];
	uint8_t gap_6C[16];
	uint32_t at_7C[2];
	uint32_t at_84;
	float at_88[2];
	float at_90[4];
	uint8_t gap_A0[12];
	uint32_t model;    /* the handle of a vcMultiSubObject */
	uint32_t at_B0[4];
	uint8_t gap_C0[24];
	float at_D8;
	uint8_t gap_DC[12];
	uint32_t at_E8[3];
} EntitySweepCollisions_Locals;

/* Moves an entity through one frame's velocity against the scene, up to four hits
   (EntityHitSceneObject), and writes where it ends up and the velocity it is left with. */
uint32_t EntitySweepCollisions(uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t position, uint32_t velocity)
{
	EntitySweepCollisions_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t eax = 0, ecx = 0, entity_2 = 0, flags = 0, frame = 0, hit_found = 0, i = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	uint32_t velocity_2 = 0, position_5 = 0, spec_2 = 0, entity_handle_2 = 0;
	float position_2 = 0, position_3 = 0, position_4 = 0, y = 0, z = 0;
	double f1 = 0, x = 0, y_2 = 0, z_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xF8u;
	frame = g_esp;
	local = (EntitySweepCollisions_Locals *)XBOX_PTR(frame);
	entity_handle_2 = entity_handle;
	spec_2 = spec;
	position_5 = position;
	velocity_2 = velocity;
	entity_2 = entity;
	eax = Entity_position_BITS(entity_2)[0];
	position_2 = Entity_position(entity_2)[1];
	position_3 = Entity_position(entity_2)[2];
	vector3_2 = velocity;
	x = (double)Vector3_x(vector3_2);
	local->at_84 = eax;
	local->at_88[0] = position_2;
	local->at_88[1] = position_3;
	if (x == 0.0f && (double)Vector3_y(vector3_2) == 0.0f)
	{
		z_2 = (double)Vector3_z(vector3_2);
		t1 = 0.0f;
		vector3 = (eax & ~0xFFFFu) | (uint16_t)x87_status(z_2, t1, 0u);
		if (z_2 == t1)
		{
			g_esp = g_esp + 0xF8u;
			return vector3;
		}
	}
	position_3 = Entity_position(entity_2)[1];
	ecx = Entity_controller(entity_2) & 0x7C0000u;
	local->at_90[0] = Entity_position(entity_2)[0];
	position_4 = Entity_position(entity_2)[2];
	local->at_90[1] = position_3;
	ecx -= 0x40000u;
	carry = ecx != 0u;
	ecx = 0u - ecx;
	local->at_90[2] = position_4;
	local->at_90[3] = (float)FLOAT_AT(EntitySpec_radius(spec));
	local->at_E8[0] = 0u;
	local->at_E8[1] = 0u;
	local->at_E8[2] = 0u;
	local->at_7C[0] = 0x3D072B02u;
	local->at_7C[1] = frame + 0xA0u;
	vector3_3 = velocity;
	eax = local->at_7C[1];
	f1 = x87_round((double)Vector3_y(vector3_3) * x87_float(local->at_7C[0]));
	t2 = x87_round((double)Vector3_z(vector3_3) * x87_float(local->at_7C[0]));
	MEMF(eax) = (float)x87_round((double)Vector3_x(vector3_3) * x87_float(local->at_7C[0]));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	i = 0u;
	local->model = Entity_model(entity_2);
	local->at_B0[0] = (((ecx - ecx - carry) & 0x100u) + 0x100u) | 0x1CCC4u;
	local->at_B0[1] = 0xFFFFFFFFu;
	local->at_B0[2] = 0u;
	for (;;)
	{
		local->at_0[26] = 1u;
		local->at_0[25] = frame + 0x90u;
		hit_found = SceneSweepSphere(local->at_0[25], local->at_0[26]);
		if (hit_found == 0u)
			break;
		local->at_0[26] = local->at_B0[3];
		flags = vcSceneObjectGetFlags(local->at_0[26]);
		if ((flags & 0x20u) == 0u)
		{
			local->at_0[26] = vector3_2;
			x86_rep_movs32(frame, frame + 0x90u, 0x1Au);
			EntityHitSceneObject(entity_handle_2, local->at_0[0], local->at_0[1], local->at_0[2], local->at_0[3], local->at_0[4], local->at_0[5], local->at_0[6], local->at_0[7], local->at_0[8], local->at_0[9], local->at_0[10], local->at_0[11], local->at_0[12], local->at_0[13], local->at_0[14], local->at_0[15], local->at_0[16], local->at_0[17], local->at_0[18], local->at_0[19], local->at_0[20], local->at_0[21], local->at_0[22], local->at_0[23], local->at_0[24], local->at_0[25], local->at_0[26]);
			if (x87_round(FLOAT_AT(MEM32(spec_2 + 0x30u)) * 0.5) < x87_round((double)local->at_90[1] - (double)local->at_D8))
				Entity_motion_flags(entity_2) |= 1u;
		}
		ecx = local->at_B0[3];
		local->at_0[26] = frame + 0xD4u;
		local->at_0[25] = ecx;
		local->at_0[24] = entity_2;
		local->at_0[23] = entity_handle_2;
		SceneObjectSendUserMessage(local->at_0[23], local->at_0[24], local->at_0[25], local->at_0[26]);
		i++;
		if ((int32_t)i >= 4)
			break;
		vector3_2 = velocity_2;
	}
	vector3 = position_5;
	y = local->at_90[1];
	Vector3_x(vector3) = local->at_90[0];
	z = local->at_90[2];
	Vector3_y(vector3) = y;
	Vector3_z(vector3) = z;
	local->at_7C[1] = frame + 0x84u;
	vector3_3 = position_5;
	ecx = local->at_7C[1];
	vector3 = velocity_2;
	y_2 = x87_round((double)Vector3_y(vector3_3) - FLOAT_AT(ecx + 4u));
	t3 = x87_round((double)Vector3_z(vector3_3) - FLOAT_AT(ecx + 8u));
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_3) - FLOAT_AT(ecx));
	Vector3_y(vector3) = (float)y_2;
	Vector3_z(vector3) = (float)t3;
	local->at_7C[1] = frame + 0xE8u;
	vector3_3 = velocity_2;
	ecx = local->at_7C[1];
	vector3 = velocity_2;
	y_2 = x87_round((double)Vector3_y(vector3_3) - FLOAT_AT(ecx + 4u));
	t4 = x87_round((double)Vector3_z(vector3_3) - FLOAT_AT(ecx + 8u));
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_3) - FLOAT_AT(ecx));
	Vector3_y(vector3) = (float)y_2;
	Vector3_z(vector3) = (float)t4;
	local->at_7C[1] = 0x41F26C9Bu;
	vector3_3 = velocity_2;
	vector3 = velocity_2;
	y_2 = x87_round((double)Vector3_y(vector3_3) * x87_float(local->at_7C[1]));
	t5 = x87_round((double)Vector3_z(vector3_3) * x87_float(local->at_7C[1]));
	Vector3_x(vector3) = (float)x87_round((double)Vector3_x(vector3_3) * x87_float(local->at_7C[1]));
	Vector3_y(vector3) = (float)y_2;
	Vector3_z(vector3) = (float)t5;
	g_esp = g_esp + 0xF8u;
	return vector3;
}

typedef volatile struct
{
	union { uint32_t u; float f; } at_0[2];
	float at_8;
	uint32_t at_C[3];
	union { uint32_t u; float f; } at_18;
	uint32_t at_1C;
	uint32_t at_20[3];
	uint8_t gap_2C[12];
	uint32_t at_38;
	uint8_t gap_3C[12];
	uint32_t at_48;
	union { uint32_t u; float f; } at_4C;
	uint32_t i;
	uint32_t at_54[2];
	float at_5C;
	uint32_t path;    /* PathPointList * */
	uint32_t at_64[6];
	float at_7C;
	uint32_t path_point;    /* PathPoint * */
	uint32_t at_84;
} FollowPathSteeringFindNearestSegment_Locals;

/* Which stretch of the path to follow is nearest to a place, and whether the place lies past its end; -1
   with no path. */
uint32_t FollowPathSteeringFindNearestSegment(uint32_t follow_path_steering, uint32_t position)
{
	FollowPathSteeringFindNearestSegment_Locals *local = NULL;
	uint16_t flags = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_handle = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, linked_object = 0, object = 0, path = 0, path_point = 0, position_2 = 0;
	uint32_t t1 = 0, t2 = 0;
	float z = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x94u;
	frame = g_esp;
	local = (FollowPathSteeringFindNearestSegment_Locals *)XBOX_PTR(frame);
	entity_handle = Steering_entity_handle(follow_path_steering);
	MEM32(follow_path_steering + 0x34u) = 0u;
	t1 = GameObjectLastHandle;
	position_2 = position;
	local->at_4C.u = 0x7F7FFFFFu;
	local->i = 0xFFFFFFFFu;
	if (entity_handle != t1)
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	path = FollowPathSteering_path(follow_path_steering);
	local->path = path;
	if (eax == 0u || path == 0u || PathPointList_point_count(path) < 1)
	{
		g_esp = g_esp + 0x94u;
		return 0xFFFFFFFFu;
	}
	path_point = PathPointList_points(path);
	local->path_point = path_point;
	if (path_point == 0u)
	{
		g_esp = g_esp + 0x94u;
		return 0xFFFFFFFFu;
	}
	linked_object = FollowPathSteering_linked_object(follow_path_steering);
	if (linked_object != GameObjectLastHandle)
	{
		GameObjectFromHandle(linked_object, &object, &ignored, &ignored_2);
		local->at_1C = object;
		ecx = object;
	}
	else
	{
		ecx = GameObjectLastObject;
		local->at_1C = ecx;
	}
	edx = MEM32(position_2 + 4u);
	local->at_20[0] = MEM32(position_2);
	eax = MEM32(position_2 + 8u);
	local->at_20[1] = edx;
	flags = (uint16_t)FollowPathSteering_flags(follow_path_steering);
	local->at_20[2] = eax;
	eax = PathPointList_point_count(path) - 1u;
	local->at_48 = eax;
	if (((flags >> 8) & 0x20u) != 0u)
	{
		eax++;
		local->at_48 = eax;
	}
	i = 0u;
	if ((int32_t)eax <= 0)
	{
		g_esp = g_esp + 0x94u;
		return local->i;
	}
	local->at_64[3] = frame + 0xCu;
	local->at_64[5] = frame;
	local->at_64[1] = frame + 0x3Cu;
	local->at_64[4] = frame + 0xCu;
	local->at_64[0] = frame + 0x20u;
	local->at_54[1] = frame + 0x2Cu;
	local->at_84 = frame + 0x2Cu;
	local->at_64[2] = frame + 0x3Cu;
	edi = path_point + 8u;
	for (;;)
	{
		eax = MEM32(local->path) - 1u;
		local->at_C[0] = MEM32(edi - 8u);
		t2 = eax;
		local->at_C[1] = MEM32(edi - 4u);
		edx = MEM32(edi);
		local->at_38 = 0u;
		local->at_C[2] = edx;
		if (i != t2)
		{
			local->at_0[0].u = MEM32(edi + 0x18u);
			local->at_0[1].u = MEM32(edi + 0x1Cu);
			z = MEMF(edi + 0x20u);
		}
		else
		{
			local->at_0[0].f = Vector3_x(PathPoint_position_VA(path_point));
			local->at_0[1].f = Vector3_y(PathPoint_position_VA(path_point));
			z = Vector3_z(PathPoint_position_VA(path_point));
		}
		local->at_8 = z;
		if (ecx != 0u)
		{
			ObjectPointAtOffset(FollowPathSteering_flags(follow_path_steering) & 0x8000u, 0u, ecx, frame + 0xCu, frame + 0xCu);
			ObjectPointAtOffset(FollowPathSteering_flags(follow_path_steering) & 0x8000u, 0u, local->at_1C, frame, frame);
		}
		ebx = local->at_64[5];
		ecx = local->at_64[3];
		eax = local->at_64[1];
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		ebx = local->at_64[0];
		ecx = local->at_64[4];
		eax = local->at_54[1];
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		local->at_54[0] = MEM32(edi + 0x14u);
		ebx = local->at_64[2];
		ecx = local->at_84;
		t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		local->at_7C = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		f0 = x87_round(1.0 / x87_float(local->at_54[0]));
		local->at_18.f = (float)f0;
		f0 = x87_round(f0 * (double)local->at_7C);
		if (!(f0 <= 0.0f))
		{
			if (!(f0 >= x87_float(local->at_54[0])))
			{
				Vector3CrossProduct(frame + 0x88u, frame + 0x3Cu, frame + 0x2Cu);
				f0_2 = VectorLength(frame + 0x88u);
				f0_2 = x87_round(f0_2 * x87_float(local->at_18.u));
			}
			else
			{
				f0_2 = VectorDistance(frame + 0x20u, frame);
				if (FollowPathSteering_direction(follow_path_steering) < 0)
					local->at_38 = 1u;
			}
		}
		else
		{
			local->at_18.u = frame + 0x2Cu;
			ebx = local->at_18.u;
			t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
			local->at_5C = (float)x87_round(sqrt(x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
			f0_2 = (double)local->at_5C;
			if (FollowPathSteering_direction(follow_path_steering) > 0)
				local->at_38 = 1u;
		}
		if (f0_2 < x87_float(local->at_4C.u))
		{
			edx = local->at_38;
			local->at_4C.f = (float)f0_2;
			local->i = i;
			MEM32(follow_path_steering + 0x34u) = edx;
		}
		i++;
		edi += 0x20u;
		if ((int32_t)local->at_48 <= (int32_t)i)
			break;
		path_point = local->path_point;
		ecx = local->at_1C;
	}
	g_esp = g_esp + 0x94u;
	return local->i;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t follow_path_steering_handle;    /* the handle of a FollowPathSteering */
	uint32_t at_8;
	float avoidance_weight;
	uint32_t at_10[2];
	uint32_t flags;
	uint32_t at_1C[3];
	float speed;
	uint32_t at_2C;
	uint8_t gap_30[12];
	uint32_t at_3C[2];
} FollowPathSteeringMoveToPoint_Locals;

/* Sends a FollowPathSteering's entity to a point of its path with a new MoveToPointSteering, offset by
   the linked object when there is one. */
void FollowPathSteeringMoveToPoint(uint32_t segment, uint32_t follow_handle, uint32_t entity)
{
	FollowPathSteeringMoveToPoint_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t direction = 0, direction_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, follow_path_steering = 0, follow_path_steering_2 = 0, follow_path_steering_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_object = 0, new_steering_handle = 0, path = 0, point_count = 0, points = 0, steps = 0;
	uint32_t b = 0, a_2 = 0, stack = 0, entity_2 = 0, follow_handle_2 = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	frame = g_esp;
	local = (FollowPathSteeringMoveToPoint_Locals *)XBOX_PTR(frame);
	follow_handle_2 = follow_handle;
	entity_2 = entity;
	ebx = segment;
	follow_path_steering_handle = follow_handle;
	if (follow_path_steering_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(follow_path_steering_handle, &follow_path_steering, &ignored, &ignored_2);
		follow_path_steering_2 = follow_path_steering;
	}
	else
		follow_path_steering_2 = GameObjectLastObject;
	if (follow_path_steering_2 != 0u && entity != 0u)
	{
		path = FollowPathSteering_path(follow_path_steering_2);
		if (path == 0u || PathPointList_points(path) == 0u)
		{
			g_esp = g_esp + 0x44u;
			return;
		}
		x86_rep_stos32(frame, 0u, 0x11u);
		path = FollowPathSteering_path(follow_path_steering_2);
		points = PathPointList_points(path);
		point_count = PathPointList_point_count(path);
		steps = FollowPathSteering_steps(follow_path_steering_2);
		if (steps != 0u)
		{
			if (MEM32(follow_path_steering_2 + 0x34u) != 0u)
			{
				direction_2 = FollowPathSteering_direction(follow_path_steering_2);
				ebx -= direction_2;
				FollowPathSteering_next_segment(follow_path_steering_2) -= direction_2;
				if ((int32_t)steps > 0)
				{
					if ((int32_t)direction_2 >= 0)
						FollowPathSteering_steps(follow_path_steering_2) = steps + 1u;
					else
					{
						FollowPathSteering_steps(follow_path_steering_2) = steps + 2u;
						FollowPathSteering_last_segment(follow_path_steering_2)++;
					}
				}
			}
			direction = FollowPathSteering_direction(follow_path_steering_2);
			ecx = direction + ebx;
			ebx = direction + ecx;
			if (((FollowPathSteering_flags(follow_path_steering_2) >> 8) & 0x20u) == 0u)
			{
				if ((int32_t)ecx >= 0)
				{
					eax = point_count - 1u;
					if ((int32_t)eax < (int32_t)ecx)
						ecx = eax;
				}
				else
					ecx = 0u;
				if ((int32_t)ebx >= 0)
				{
					eax = point_count - 1u;
					if ((int32_t)eax < (int32_t)ebx)
						ebx = eax;
				}
				else
					ebx = 0u;
			}
			else
			{
				eax = ecx + point_count;
				edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
				eax = ebx + point_count;
				ecx = edx;
				ebx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
			}
		}
		else
		{
			ecx = ebx;
			FollowPathSteering_steps(follow_path_steering_2) = 1;
		}
		ecx = ecx << 5;
		edi = ecx + points;
		local->at_1C[0] = MEM32(ecx + points);
		local->at_1C[1] = MEM32(edi + 4u);
		ecx = GameObjectLastHandle;
		local->at_1C[2] = MEM32(edi + 8u);
		linked_object = FollowPathSteering_linked_object(follow_path_steering_2);
		if (linked_object != ecx)
			GameObjectFromHandle(linked_object, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
			ObjectPointAtOffset(FollowPathSteering_flags(follow_path_steering_2) & 0x8000u, 0u, eax, edi, frame + 0x1Cu);
		if ((MEM8(FollowPathSteering_flags_VA(follow_path_steering_2)) & 0x10u) != 0u)
		{
			if ((uint32_t)FollowPathSteering_steps(follow_path_steering_2) != 1u)
			{
				b = edi;
				a_2 = (ebx << 5) + points;
				stack = frame + 0x30u;
			}
			else
			{
				b = entity_2 + 8u;
				a_2 = edi;
				stack = frame + 0x30u;
			}
			VectorSubtract(stack, a_2, b);
			VectorNormalize(frame + 0x30u, &ignored_3, &ignored64);
			VectorScale(frame + 0x30u, frame + 0x30u, MEM32(FollowPathSteering_path(follow_path_steering_2) + 0x34u));
		}
		if ((uint32_t)FollowPathSteering_steps(follow_path_steering_2) == 1u)
		{
			edx = FollowPathSteering_flag_4(follow_path_steering_2);
			eax = FollowPathSteering_flag_2(follow_path_steering_2);
			carry = edx != 0u;
			edx = 0u - edx;
			edx = (edx - edx - carry) & 4u;
			carry = eax != 0u;
			eax = 0u - eax;
			FollowPathSteering_flags(follow_path_steering_2) |= edx | ((eax - eax - carry) & 2u);
		}
		local->at_0 = Steering_entity_handle(follow_path_steering_2);
		local->follow_path_steering_handle = follow_handle_2;
		local->flags = FollowPathSteering_flags(follow_path_steering_2);
		local->at_2C = MEM32(follow_path_steering_2 + 0x4Cu);
		local->speed = FollowPathSteering_speed(follow_path_steering_2);
		local->at_3C[1] = 0u;
		local->at_3C[0] = 0u;
		local->at_8 = MEM32(follow_path_steering_2 + 0x38u);
		local->avoidance_weight = FollowPathSteering_avoidance_weight(follow_path_steering_2);
		local->at_10[0] = MEM32(follow_path_steering_2 + 0x40u);
		local->at_10[1] = MEM32(follow_path_steering_2 + 0x44u);
		new_steering_handle = MoveToPointSteeringReplace(MEM32(follow_path_steering_2 + 0x8u), frame);
		MEM32(follow_path_steering_2 + 0x8u) = new_steering_handle;
		steps = FollowPathSteering_steps(follow_path_steering_2);
		if ((int32_t)steps > 0)
			FollowPathSteering_steps(follow_path_steering_2) = steps - 1u;
	}
	g_esp = g_esp + 0x44u;
}

typedef volatile struct
{
	uint32_t at_0;
	uint32_t follow_path_steering_handle;    /* the handle of a FollowPathSteering */
	uint32_t at_8;
	float avoidance_weight;
	uint32_t at_10[2];
	uint32_t flags;
	uint32_t at_1C[3];
	float speed;
	uint32_t at_2C;
	uint8_t gap_30[12];
	uint32_t at_3C[2];
} FollowPathSteeringRetargetPoint_Locals;

/* Moves a FollowPathSteering's MoveToPointSteering on to a point of its path: its destination, pass
   direction and flags. */
void FollowPathSteeringRetargetPoint(uint32_t next_segment, uint32_t steering_handle, uint32_t entity)
{
	FollowPathSteeringRetargetPoint_Locals *local = NULL;
	uint32_t carry = 0;
	uint32_t direction = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, follow_path_steering = 0, follow_path_steering_2 = 0, follow_path_steering_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_object = 0, path = 0, point_count = 0, points = 0, steps = 0;
	uint32_t b = 0, a_2 = 0, stack = 0, entity_2 = 0, steering_handle_2 = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	frame = g_esp;
	local = (FollowPathSteeringRetargetPoint_Locals *)XBOX_PTR(frame);
	steering_handle_2 = steering_handle;
	entity_2 = entity;
	ebx = next_segment;
	follow_path_steering_handle = steering_handle;
	if (follow_path_steering_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(follow_path_steering_handle, &follow_path_steering, &ignored, &ignored_2);
		follow_path_steering_2 = follow_path_steering;
	}
	else
		follow_path_steering_2 = GameObjectLastObject;
	if (follow_path_steering_2 != 0u && entity != 0u)
	{
		path = FollowPathSteering_path(follow_path_steering_2);
		if (path == 0u || PathPointList_points(path) == 0u)
		{
			g_esp = g_esp + 0x44u;
			return;
		}
		x86_rep_stos32(frame, 0u, 0x11u);
		path = FollowPathSteering_path(follow_path_steering_2);
		points = PathPointList_points(path);
		point_count = PathPointList_point_count(path);
		if ((uint32_t)FollowPathSteering_steps(follow_path_steering_2) != 0u)
		{
			direction = FollowPathSteering_direction(follow_path_steering_2);
			ecx = direction + ebx;
			ebx = direction + ecx;
			if (((FollowPathSteering_flags(follow_path_steering_2) >> 8) & 0x20u) == 0u)
			{
				if ((int32_t)ecx >= 0)
				{
					eax = point_count - 1u;
					if ((int32_t)eax < (int32_t)ecx)
						ecx = eax;
				}
				else
					ecx = 0u;
				if ((int32_t)ebx >= 0)
				{
					eax = point_count - 1u;
					if ((int32_t)eax < (int32_t)ebx)
						ebx = eax;
				}
				else
					ebx = 0u;
			}
			else
			{
				eax = ecx + point_count;
				edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
				eax = ebx + point_count;
				ecx = edx;
				ebx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
			}
		}
		else
		{
			ecx = ebx;
			FollowPathSteering_steps(follow_path_steering_2) = 1;
		}
		ecx = ecx << 5;
		edi = ecx + points;
		local->at_1C[0] = MEM32(ecx + points);
		local->at_1C[1] = MEM32(edi + 4u);
		ecx = GameObjectLastHandle;
		local->at_1C[2] = MEM32(edi + 8u);
		linked_object = FollowPathSteering_linked_object(follow_path_steering_2);
		if (linked_object != ecx)
			GameObjectFromHandle(linked_object, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
			ObjectPointAtOffset(FollowPathSteering_flags(follow_path_steering_2) & 0x8000u, 0u, eax, edi, frame + 0x1Cu);
		if ((MEM8(FollowPathSteering_flags_VA(follow_path_steering_2)) & 0x10u) != 0u)
		{
			if ((uint32_t)FollowPathSteering_steps(follow_path_steering_2) != 1u)
			{
				b = edi;
				a_2 = (ebx << 5) + points;
				stack = frame + 0x30u;
			}
			else
			{
				b = entity_2 + 8u;
				a_2 = edi;
				stack = frame + 0x30u;
			}
			VectorSubtract(stack, a_2, b);
			VectorNormalize(frame + 0x30u, &ignored_3, &ignored64);
			VectorScale(frame + 0x30u, frame + 0x30u, MEM32(FollowPathSteering_path(follow_path_steering_2) + 0x34u));
		}
		if ((uint32_t)FollowPathSteering_steps(follow_path_steering_2) == 1u)
		{
			edx = FollowPathSteering_flag_4(follow_path_steering_2);
			eax = FollowPathSteering_flag_2(follow_path_steering_2);
			carry = edx != 0u;
			edx = 0u - edx;
			edx = (edx - edx - carry) & 4u;
			carry = eax != 0u;
			eax = 0u - eax;
			FollowPathSteering_flags(follow_path_steering_2) |= edx | ((eax - eax - carry) & 2u);
		}
		local->at_0 = Steering_entity_handle(follow_path_steering_2);
		local->follow_path_steering_handle = steering_handle_2;
		local->flags = FollowPathSteering_flags(follow_path_steering_2);
		local->at_2C = MEM32(follow_path_steering_2 + 0x4Cu);
		local->speed = FollowPathSteering_speed(follow_path_steering_2);
		local->at_3C[1] = 0u;
		local->at_3C[0] = 0u;
		local->at_8 = MEM32(follow_path_steering_2 + 0x38u);
		local->avoidance_weight = FollowPathSteering_avoidance_weight(follow_path_steering_2);
		local->at_10[0] = MEM32(follow_path_steering_2 + 0x40u);
		local->at_10[1] = MEM32(follow_path_steering_2 + 0x44u);
		MoveToPointSteeringSetDestination(MEM32(follow_path_steering_2 + 0x8u), frame + 0x1Cu);
		MoveToPointSteeringSetPassDirection(MEM32(follow_path_steering_2 + 0x8u), frame + 0x30u);
		MoveToPointSteeringSetFlags(MEM32(follow_path_steering_2 + 0x8u), local->flags);
		steps = FollowPathSteering_steps(follow_path_steering_2);
		if ((int32_t)steps > 0)
			FollowPathSteering_steps(follow_path_steering_2) = steps - 1u;
	}
	g_esp = g_esp + 0x44u;
}

typedef volatile struct
{
	uint32_t game_object_entry;
	uint32_t control_handle;
	uint32_t at_8;
	uint32_t time;
	uint32_t sender;
} FollowPathSteeringOnArrival_Locals;

/* A FollowPathSteering's answer to its move's report: on to the next point, back the other way at the
   end of a back-and-forth path, or, at the end of any other or when the move failed, takes the AI off
   the path and finishes (SteeringFinish). */
void FollowPathSteeringOnArrival(uint32_t follow_path_steering, uint32_t game_object_entry, uint32_t control_handle, uint32_t data, uint32_t time, uint32_t sender)
{
	FollowPathSteeringOnArrival_Locals *local = NULL;
	uint32_t control_handle_3 = 0, direction = 0, eax = 0, entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_3 = 0, entity_handle = 0, entity_handle_3 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, last_segment = 0, next_segment = 0, next_segment_3 = 0, point_count = 0;
	uint32_t next_segment_4 = 0;

	g_esp = g_esp - 0x14u;
	frame = g_esp;
	local = (FollowPathSteeringOnArrival_Locals *)XBOX_PTR(frame);
	local->game_object_entry = game_object_entry;
	local->control_handle = control_handle;
	local->at_8 = data;
	local->time = time;
	local->sender = sender;
	entity_handle = Steering_entity_handle(follow_path_steering);
	if (entity_handle != GameObjectLastHandle)
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	else
		entity = GameObjectLastObject;
	entity_ai = EntityGetAI(entity);
	next_segment_3 = FollowPathSteering_next_segment(follow_path_steering);
	direction = FollowPathSteering_direction(follow_path_steering);
	entity_ai_3 = entity_ai;
	point_count = PathPointList_point_count(FollowPathSteering_path(follow_path_steering));
	eax = direction + next_segment_3 + point_count;
	next_segment = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
	next_segment_4 = next_segment;
	if (MEM32(local->at_8 + 4u) == 0u)
	{
		FollowPathSteering_looping(follow_path_steering) = 0u;
		if (entity_ai_3 != 0u)
			AILeavePath(entity_ai_3);
		SteeringFinish(local->control_handle, follow_path_steering, 0u, 0u, 1u);
		g_esp = g_esp + 0x14u;
		return;
	}
	if ((uint32_t)FollowPathSteering_steps(follow_path_steering) == 0u)
	{
		eax = FollowPathSteering_flags(follow_path_steering);
		local->at_8 = eax;
		if (((eax >> 8) & 0x40u) == 0u)
		{
			FollowPathSteering_looping(follow_path_steering) = 1u;
			if (entity_ai_3 != 0u)
			{
				entity_handle = Steering_entity_handle(follow_path_steering);
				control_handle_3 = local->control_handle;
				local->at_8 = next_segment;
				GameObjectSendMessage(0xF007u, control_handle_3, entity_handle, frame + 8u, 4u, 0u, &ignored_3, &ignored, &ignored_2);
				AILeavePath(entity_ai_3);
			}
			SteeringFinish(local->control_handle, follow_path_steering, 0u, 1u, 1u);
			g_esp = g_esp + 0x14u;
			return;
		}
		if (FollowPathSteering_last_segment(follow_path_steering) > 0)
		{
			eax = next_segment_3 + direction * 2u + point_count;
			next_segment = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
			eax = local->at_8;
			FollowPathSteering_next_segment(follow_path_steering) = next_segment;
			next_segment = next_segment_4;
		}
		last_segment = FollowPathSteering_last_segment(follow_path_steering);
		FollowPathSteering_direction(follow_path_steering) = 0u - direction;
		FollowPathSteering_steps(follow_path_steering) = last_segment;
		FollowPathSteering_flags(follow_path_steering) = eax & ~6u;
	}
	if (PathPointList_point_count(FollowPathSteering_path(follow_path_steering)) >= 1)
	{
		entity_handle = Steering_entity_handle(follow_path_steering);
		FollowPathSteering_next_segment(follow_path_steering) = next_segment;
		if (entity_handle != GameObjectLastHandle)
			GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		else
			entity = GameObjectLastObject;
		entity_2 = entity;
		FollowPathSteeringRetargetPoint(FollowPathSteering_next_segment(follow_path_steering), local->control_handle, entity_2);
		g_esp = g_esp + 0x14u;
		return;
	}
	if (entity_ai_3 != 0u)
	{
		entity_handle_3 = Steering_entity_handle(follow_path_steering);
		local->at_8 = next_segment;
		GameObjectSendMessage(0xF007u, local->control_handle, entity_handle_3, frame + 8u, 4u, 0u, &ignored_3, &ignored, &ignored_2);
		AILeavePath(entity_ai_3);
	}
	SteeringFinish(local->control_handle, follow_path_steering, 0u, 0u, 1u);
	g_esp = g_esp + 0x14u;
}

typedef volatile struct
{
	float at_0;
	uint32_t at_4;
	float at_8;
} EntityComputeShipTurnAcceleration_Locals;

/* The change of a ship's pitch, yaw and roll speed this frame, towards its controls within its spec's
   rates. */
void EntityComputeShipTurnAcceleration(uint32_t turn_change, uint32_t entity, uint32_t spec, uint32_t entity_handle, uint32_t mass)
{
	EntityComputeShipTurnAcceleration_Locals *local = NULL;
	uint32_t boost = 0, ecx = 0, frame = 0, ignored = 0, mass_2 = 0, speed_forward = 0;
	uint32_t entity_handle_2 = 0;
	float stack = 0;
	float velocity = 0;
	double f0 = 0, f0_2 = 0, roll_angle = 0, z = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	local = (EntityComputeShipTurnAcceleration_Locals *)XBOX_PTR(frame);
	entity_handle_2 = entity_handle;
	velocity = Entity_velocity(entity)[2];
	local->at_0 = Entity_velocity(entity)[0];
	local->at_8 = velocity;
	local->at_4 = 0u;
	VectorNormalize(frame, &ignored, &f0);
	boost = EntitySpec_boost(spec);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(spec);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(spec)) * FLOAT_AT(boost))));
	if (!(f0 > 0.65f))
		f0 = 0.65f;
	Vector3_z(turn_change) = 0.0f;
	Vector3_y(turn_change) = 0.0f;
	Vector3_x(turn_change) = 0.0f;
	if ((double)Entity_turn(entity) != 0.0f || (double)Entity_yaw_speed(entity) != 0.0f)
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(spec)) * (double)Entity_turn(entity))) - (double)Entity_yaw_speed(entity)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(entity)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (!(f0 < stack))
			{
				if (f0 > FLOAT_AT(ecx))
					f0 = FLOAT_AT(ecx);
				Vector3_y(turn_change) = (float)f0;
			}
			else
				Vector3_y(turn_change) = stack;
		}
		else
		{
			ecx = EntitySpec_yaw_thrust(spec);
			stack = (float)-FLOAT_AT(ecx);
			if (!(f0 < stack))
			{
				if (f0 > FLOAT_AT(ecx))
					f0 = FLOAT_AT(ecx);
				Vector3_y(turn_change) = (float)f0;
			}
			else
				Vector3_y(turn_change) = stack;
		}
	}
	if ((double)Entity_control_pitch(entity) == 0.0f && (double)Entity_pitch_speed(entity) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(entity);
		Entity_flags(entity) &= ~0x800u;
		Entity_control_roll(entity) = 0.0f;
		Entity_roll_target(entity) = 0.0f;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
		{
			mass_2 = mass;
			z = EntityComputeRollAcceleration(entity_handle_2, entity, spec, mass_2, 1u);
			Vector3_z(turn_change) = (float)z;
		}
		g_esp = g_esp + 0xCu;
		return;
	}
	f0_2 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(spec)) * (double)Entity_control_pitch(entity));
	if (((Entity_flags(entity) >> 8) & 8u) != 0u)
		f0_2 = x87_round(f0_2 * 1.25);
	f0_2 = x87_round(x87_round(x87_round(f0_2 - (double)Entity_pitch_speed(entity)) * x87_float(mass)) * 30.30303f);
	if (!(x87_round(f0_2 * (double)Entity_pitch_speed(entity)) >= 0.0f))
	{
		ecx = EntitySpec_pitch_brake(spec);
		stack = (float)-FLOAT_AT(ecx);
		if (!(f0_2 < stack))
		{
			if (f0_2 > FLOAT_AT(ecx))
				f0_2 = FLOAT_AT(ecx);
		}
		else
			f0_2 = stack;
	}
	else
	{
		ecx = EntitySpec_pitch_thrust(spec);
		stack = (float)-FLOAT_AT(ecx);
		if (!(f0_2 < stack))
		{
			if (f0_2 > FLOAT_AT(ecx))
				f0_2 = FLOAT_AT(ecx);
			Vector3_x(turn_change) = (float)f0_2;
			roll_angle = (double)Entity_roll_angle(entity);
			Entity_flags(entity) &= ~0x800u;
			Entity_control_roll(entity) = 0.0f;
			Entity_roll_target(entity) = 0.0f;
			if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
			{
				mass_2 = mass;
				z = EntityComputeRollAcceleration(entity_handle_2, entity, spec, mass_2, 1u);
				Vector3_z(turn_change) = (float)z;
			}
			g_esp = g_esp + 0xCu;
			return;
		}
		f0_2 = stack;
	}
	Vector3_x(turn_change) = (float)f0_2;
	roll_angle = (double)Entity_roll_angle(entity);
	Entity_flags(entity) &= ~0x800u;
	Entity_control_roll(entity) = 0.0f;
	Entity_roll_target(entity) = 0.0f;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(entity) != 0.0f)
	{
		mass_2 = mass;
		z = EntityComputeRollAcceleration(entity_handle_2, entity, spec, mass_2, 1u);
		Vector3_z(turn_change) = (float)z;
	}
	g_esp = g_esp + 0xCu;
}

/* Adds one frame of a force, over the entity's mass, to its velocity and holds the result inside the
   level's bounds. */
uint32_t EntityIntegrateForce(uint32_t entity_spec, uint32_t entity, uint32_t force, uint32_t position, uint32_t out)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, frame = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0;
	float stack = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0xCu;
	frame = g_esp;
	vector3 = out;
	stack = (float)x87_round(1.0 / FLOAT_AT(EntitySpec_mass(entity_spec)));
	vector3_2 = force;
	eax = frame;
	f1 = x87_round((double)Vector3_y(vector3_2) * stack);
	t1 = x87_round((double)Vector3_z(vector3_2) * stack);
	MEMF(eax) = (float)x87_round((double)Vector3_x(vector3_2) * stack);
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	ebx = frame;
	ecx = entity + 0x14u;
	vector3_3 = out;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx + 4u));
	Vector3_z(vector3_3) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
	Vector3_x(vector3_3) = (float)t3;
	Vector3_y(vector3_3) = (float)t4;
	if ((double)Vector3_x(vector3) < 0.0001f && (double)Vector3_x(vector3) > -0.0001f)
		Vector3_x(vector3) = 0.0f;
	if ((double)Vector3_y(vector3) < 0.0001f && (double)Vector3_y(vector3) > -0.0001f)
		Vector3_y(vector3) = 0.0f;
	if ((double)Vector3_z(vector3) < 0.0001f && (double)Vector3_z(vector3) > -0.0001f)
		Vector3_z(vector3) = 0.0f;
	eax = LevelClampObjectToBounds(entity, vector3, position);
	g_esp = g_esp + 0xCu;
	return eax;
}

typedef volatile struct
{
	float at_0[3];
	uint32_t at_C[10];
	uint8_t gap_34[24];
	uint32_t at_4C[2];
} BuildingCreateBlasts_Locals;

/* Makes the number given of blasts (Explosion01BlastEffect) at random places inside a box, as a building
   is destroyed. */
void BuildingCreateBlasts(uint32_t box_min, uint32_t box_max, uint32_t count)
{
	BuildingCreateBlasts_Locals *local = NULL;
	uint32_t ebx = 0, ecx = 0, frame = 0, ignored = 0, ignored_2 = 0, vector3 = 0, vector3_2 = 0;
	uint32_t t1 = 0;
	double f0 = 0, random_unit = 0;

	g_esp = g_esp - 0x54u;
	frame = g_esp;
	local = (BuildingCreateBlasts_Locals *)XBOX_PTR(frame);
	ebx = count;
	x86_rep_stos32(frame, 0u, 0x15u);
	ecx = 0u;
	local->at_4C[0] = 0u;
	local->at_4C[1] = 0xFFFFFFFFu;
	if ((int32_t)ebx <= 0)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	vector3 = box_max;
	vector3_2 = box_min;
	do
	{
		random_unit = vcRandomUnit();
		local->at_0[0] = (float)x87_round(x87_round(random_unit * x87_round((double)Vector3_x(vector3) - (double)Vector3_x(vector3_2))) + (double)Vector3_x(vector3_2));
		random_unit = vcRandomUnit();
		local->at_0[1] = (float)x87_round(x87_round(random_unit * x87_round((double)Vector3_y(vector3) - (double)Vector3_y(vector3_2))) + (double)Vector3_y(vector3_2));
		f0 = vcRandomUnit();
		f0 = x87_round(f0 * x87_round((double)Vector3_z(vector3) - (double)Vector3_z(vector3_2)));
		local->at_C[0] = 0x3F800000u;
		f0 = x87_round(f0 + (double)Vector3_z(vector3_2));
		local->at_C[1] = 0u;
		local->at_C[2] = 0u;
		local->at_C[3] = 0u;
		local->at_0[2] = (float)f0;
		local->at_C[4] = 0x3F800000u;
		local->at_C[5] = 0u;
		local->at_C[6] = 0u;
		local->at_C[7] = 0u;
		local->at_C[8] = 0x3F800000u;
		local->at_C[9] = 0u;
		GameObjectCreate(4u, 0u, frame, 0x54u, &ignored, &ecx, &ignored_2);
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	g_esp = g_esp + 0x54u;
}

/* Turns an EntityToEntityProximityTrigger's stand-in nodes into the objects they carry, puts the two in
   order (an entity first) and sets pair_kind. */
void EntityToEntityProximityTriggerClassifyPair(uint32_t trigger)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, first = 0, first_2 = 0, ignored = 0, ignored_2 = 0, pair_kind = 0, second = 0, second_2 = 0;

	first = EntityToEntityProximityTrigger_first(trigger);
	if (first != GameObjectLastHandle)
		GameObjectFromHandle(first, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	edi = 0u;
	if (eax == 0u)
		EntityToEntityProximityTrigger_first(trigger) = edi;
	second = EntityToEntityProximityTrigger_second(trigger);
	if (second != GameObjectLastHandle)
		GameObjectFromHandle(second, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == edi)
		EntityToEntityProximityTrigger_second(trigger) = edi;
	first = EntityToEntityProximityTrigger_first(trigger);
	if ((first & 0x7C0000u) == 0x2C0000u && (first & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(first, &first, &ignored);
		ecx = ((int32_t)first >> 18) & 0x1Fu;
		if (ecx != 1u)
		{
			if (ecx != 2u)
			{
				zero = ecx - 5u == 0u;
				EntityToEntityProximityTrigger_first(trigger) = ((zero == 0u) - 1u) & first;
			}
			else
				EntityToEntityProximityTrigger_first(trigger) = first;
		}
		else
		{
			if (first != GameObjectLastHandle)
				GameObjectFromHandle(first, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == edi)
				EntityToEntityProximityTrigger_first(trigger) = edi;
			else
				EntityToEntityProximityTrigger_first(trigger) = MEM32(eax + 0x44u);
		}
	}
	second = EntityToEntityProximityTrigger_second(trigger);
	if ((second & 0x7C0000u) == 0x2C0000u && (second & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(second, &second, &ignored);
		ecx = ((int32_t)second >> 18) & 0x1Fu;
		if (ecx != 1u)
		{
			if (ecx != 2u)
			{
				zero = ecx - 5u == 0u;
				EntityToEntityProximityTrigger_second(trigger) = ((zero == 0u) - 1u) & second;
			}
			else
				EntityToEntityProximityTrigger_second(trigger) = second;
		}
		else
		{
			if (second != GameObjectLastHandle)
				GameObjectFromHandle(second, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == edi)
				EntityToEntityProximityTrigger_second(trigger) = edi;
			else
				EntityToEntityProximityTrigger_second(trigger) = MEM32(eax + 0x44u);
		}
	}
	first_2 = EntityToEntityProximityTrigger_first(trigger);
	eax = first_2 & 0x7C0000u;
	EntityToEntityProximityTrigger_pair_kind(trigger) = edi;
	if (eax == 0x80000u && (EntityToEntityProximityTrigger_second(trigger) & 0x7C0000u) == eax)
	{
		EntityToEntityProximityTrigger_pair_kind(trigger) = 1;
		return;
	}
	second = EntityToEntityProximityTrigger_second(trigger);
	if ((second & 0x7C0000u) == 0x80000u)
	{
		EntityToEntityProximityTrigger_first(trigger) = second;
		EntityToEntityProximityTrigger_second(trigger) = first_2;
	}
	first_2 = EntityToEntityProximityTrigger_first(trigger);
	pair_kind = ((int32_t)first_2 >> 18) & 0x1Fu;
	if (pair_kind == 2u)
	{
		if ((EntityToEntityProximityTrigger_second(trigger) & 0x7C0000u) == 0x140000u)
		{
			EntityToEntityProximityTrigger_pair_kind(trigger) = pair_kind;
			return;
		}
		if (pair_kind == 2u)
		{
			second = EntityToEntityProximityTrigger_second(trigger);
			if ((second & 0x7C0000u) == 0x2C0000u && (second & 0x3F800u) == 0x7800u)
			{
				EntityToEntityProximityTrigger_pair_kind(trigger) = 3;
				return;
			}
		}
	}
	second = EntityToEntityProximityTrigger_second(trigger);
	if ((second & 0x7C0000u) == 0x140000u)
	{
		EntityToEntityProximityTrigger_first(trigger) = second;
		EntityToEntityProximityTrigger_second(trigger) = first_2;
	}
	edx = EntityToEntityProximityTrigger_first(trigger);
	eax = ((int32_t)edx >> 18) & 0x1Fu;
	if (eax == 5u)
	{
		second_2 = EntityToEntityProximityTrigger_second(trigger);
		if ((second_2 & 0x7C0000u) == 0x2C0000u && (second_2 & 0x3F800u) == 0x7800u)
		{
			EntityToEntityProximityTrigger_pair_kind(trigger) = 4;
			return;
		}
	}
	if (eax == 0xBu)
	{
		edx &= 0x3F800u;
		if (edx == 0x7800u)
		{
			second = EntityToEntityProximityTrigger_second(trigger);
			if ((second & 0x7C0000u) == 0x2C0000u && (second & 0x3F800u) == edx)
				EntityToEntityProximityTrigger_pair_kind(trigger) = 5;
		}
	}
}

/* The pilot's update: ItemUpdateFall, then the motion that fits what he is doing. */
uint32_t PunyHumanPickupUpdate(uint32_t handle_ref, uint32_t pickup, uint32_t time)
{
	uint32_t puny_human_pickup = 0;

	puny_human_pickup = pickup;
	ItemUpdateFall(MEM32(handle_ref), puny_human_pickup, time);
	return ItemStartMotion(puny_human_pickup);
}

/* The update the crate, nosecone and capsule pickups install: ItemUpdateFall. */
uint32_t ItemUpdate(uint32_t handle_ref, uint32_t object, uint32_t time)
{
	return ItemUpdateFall(MEM32(handle_ref), object, time);
}

typedef volatile struct
{
	uint8_t gap_0[12];
	uint32_t at_C[3];
} BurstEffectStart_Locals;

/* Starts a burst effect: emits its record's burst_count particles at its place, in random directions of
   the system's cone about its matrix at the system's speed plus the effect's scale (without gravity in
   the level, with the system's vertical pull zeroed), plays one of its sounds, makes a ripple too for a
   WaterSplashEffect handed a water, and destroys itself. */
void BurstEffectStart(uint32_t entry_handle, uint32_t effect, uint32_t start)
{
	BurstEffectStart_Locals *local = NULL;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, effect_2 = 0, effect_start = 0, effect_start_2 = 0, esi = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, parent = 0, vc_object_cache_data = 0, vc_object_cache_handle = 0;
	uint32_t stack_1C = 0, saved_ecx = 0, start_2 = 0, stack_1FFFF8 = 0, entry_handle_2 = 0;
	float stack = 0;
	double f1 = 0, gravity = 0, random_value = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (BurstEffectStart_Locals *)XBOX_PTR(frame);
	entry_handle_2 = entry_handle;
	start_2 = start;
	effect_2 = effect;
	gravity = LevelGravityGet();
	stack_1FFFF8 = 1u;
	if (gravity == 0.0f)
		stack_1FFFF8 = 0u;
	vc_object_cache_handle = MEM32(MEM32(effect_2 + 0x58u));
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if (vc_object_cache_handle == 0u || (vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			vcObjectCacheHandle = vc_object_cache_handle;
			vc_object_cache_data = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(vc_object_cache_handle >> 16)));
			vcObjectCacheData = vc_object_cache_data;
			esi = vc_object_cache_data;
		}
	}
	else
		esi = vcObjectCacheData;
	i = 0u;
	if ((int32_t)MEM32(MEM32(effect_2 + 0x58u) + 0x4Cu) > 0)
	{
		ecx = frame;
		stack_1C = frame;
		saved_ecx = ecx;
		do
		{
			effect_start_2 = start_2;
			if (stack_1FFFF8 == 0u)
				MEM32(esi + 0xC0u) = 0u;
			DirectionBuildRandomSpread(ecx, frame, effect_start_2 + 0xCu, MEM32(esi + 0x12Cu));
			ecx = MEM32(esi + 0x124u);
			RandomSpreadRange(MEM32(esi + 0x120u), ecx, &ecx, &random_value);
			stack = (float)x87_round(random_value + (double)EffectStart_scale(effect_start_2));
			ebx = stack_1C;
			eax = saved_ecx;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * stack);
			t1 = x87_round(FLOAT_AT(ebx + 8u) * stack);
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack);
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			ecx = MEM32(esi + 0x108u);
			RandomSpreadRange(ecx, MEM32(esi + 0x10Cu), &ecx, &random_value);
			vcParticleSystemEmitParticle(MEM32(MEM32(effect_2 + 0x58u)), start_2, frame, float_to_bits((float)random_value));
			ecx = MEM32(MEM32(effect_2 + 0x58u) + 0x4Cu);
			i++;
		} while ((int32_t)i < (int32_t)ecx);
	}
	LevelGravityGet();
	ebp = MEM32(effect_2 + 0x58u);
	if ((int32_t)MEM32(ebp + 0x44u) <= 0)
		effect_start = start_2;
	else
	{
		object_handle = vcObjectListGetNext(ebp + 4u);
		effect_start = start_2;
		vcSoundPlayAtPoint(object_handle, effect_start);
	}
	edi = entry_handle_2;
	if ((edi & 0x3F800u) == 0x1B800u)
	{
		parent = EffectStart_parent(effect_start);
		if (parent != 0u)
		{
			local->at_C[0] = 0u;
			local->at_C[1] = 0u;
			local->at_C[2] = 0u;
			WaterEmitRipple(parent, effect_start, frame + 0xCu);
		}
	}
	GameObjectDestroy(edi, &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x18u;
}

/* Draws what a camera has queued: calls the draw function of every record of its two sorted lists. */
void CameraDrawQueued(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t camera_2 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0;

	camera_2 = camera;
	esi = Camera_first_list_sorted(camera_2);
	eax = Camera_first_list_count(camera_2);
	ebx = esi + eax * 4u;
	if (esi != ebx)
	{
		do
		{
			eax = MEM32(esi);
			eax = x86_icall(MEM32(eax + 0x58u), 0x001130D4u, 0x001130D7u, 2, camera_2, eax);
			esi += 4u;
		} while (esi != ebx);
	}
	esi = Camera_second_list_sorted(camera_2);
	ecx = Camera_second_list_count(camera_2);
	ebx = esi + ecx * 4u;
	if (esi != ebx)
	{
		do
		{
			eax = MEM32(esi);
			x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, camera_2, eax);
			eax = g_eax;
			ecx = g_ecx;
			esi += 4u;
		} while (esi != ebx);
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Starts fading a model out over the time given. */
void ObjectFadeOut(uint32_t handle, uint32_t value)
{
	uint32_t eax = 0, handle_2 = 0;

	handle_2 = handle;
	if (handle_2 != vcObjectCacheHandle)
	{
		if (handle_2 == 0u || (handle_2 & ~0xFFFFFFu) != 0u)
			eax = 0u;
		else
		{
			vcObjectCacheHandle = handle_2;
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(handle_2 >> 16)));
			vcObjectCacheData = eax;
		}
	}
	else
		eax = vcObjectCacheData;
	MEM32(eax + 0xC0u) = (MEM32(eax + 0xC0u) & ~0x10u) | 8u;
	MEM32(eax + 0x474u) = vcGameTime;
	MEM32(eax + 0x478u) = value;
}

void CinemaNodeSetSkipped_entry(void)
{
	CinemaNodeSetSkipped(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerRequestModeInControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRequestModeInControls(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DustEffectTypesUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DustEffectTypesUse();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void DustEffectTypesRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = DustEffectTypesRelease();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectHandleIsValid_entry(void)
{
	g_eax = GameObjectHandleIsValid(ARG32(0));
	g_esp += 4u;
}

void EntitySetTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntitySetTransform(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGetTargetHandles_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectGetTargetHandles(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityGetTransform_entry(void)
{
	g_eax = EntityGetTransform(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TimedEventRowFindFirst_entry(void)
{
	g_eax = TimedEventRowFindFirst(ARG32(0));
	g_esp += 4u;
}

void SlotPoolFindFirstUsedSlotReturn_entry(void)
{
	SlotPoolFindFirstUsedSlotReturn();
	g_esp += 4u;
}

void TimedEventRowFindNext_entry(void)
{
	g_eax = TimedEventRowFindNext(ARG32(0));
	g_esp += 4u;
}

void TimedEventCopy_entry(void)
{
	TimedEventCopy(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TimedEventCopyTail_entry(void)
{
	TimedEventCopyTail(g_eax, g_ecx);
	g_esp += 4u;
}

void TimedEventPoolsReset_entry(void)
{
	g_eax = TimedEventPoolsReset();
	g_esp += 4u;
}

void TimedEventRowGetSlot_entry(void)
{
	g_eax = TimedEventRowGetSlot(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TimedEventRowCount_entry(void)
{
	TimedEventRowCount(ARG32(0));
	g_esp += 4u;
}

void EventDataRowCount_entry(void)
{
	EventDataRowCount(ARG32(0));
	g_esp += 4u;
}

void SlotPoolRowFindFreeSlot_entry(void)
{
	g_eax = SlotPoolRowFindFreeSlot(ARG32(0));
	g_esp += 4u;
}

void SlotPoolRowFindFreeSlotTail_entry(void)
{
	g_eax = SlotPoolRowFindFreeSlotTail();
	g_esp += 4u;
}

void EntryPoolRowFindFreeSlot_entry(void)
{
	g_eax = EntryPoolRowFindFreeSlot(ARG32(0));
	g_esp += 4u;
}

void EventDataAlloc_entry(void)
{
	g_eax = EventDataAlloc(ARG32(0));
	g_esp += 4u;
}

void TimedEventFreeData_entry(void)
{
	TimedEventFreeData(ARG32(0));
	g_esp += 4u;
}

void TimedEventFindFirstDue_entry(void)
{
	g_eax = TimedEventFindFirstDue(ARG32(0));
	g_esp += 4u;
}

void TimedEventFindNextDue_entry(void)
{
	g_eax = TimedEventFindNextDue(ARG32(0));
	g_esp += 4u;
}

void TimedEventsDeactivateAll_entry(void)
{
	g_edi = TimedEventsDeactivateAll(g_edi);
	g_esp += 4u;
}

void TimedEventAdd_entry(void)
{
	g_eax = TimedEventAdd(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8));
	g_esp += 4u;
}

void TimedEventRemove_entry(void)
{
	g_eax = TimedEventRemove(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void TimedEventAddUndelivered_entry(void)
{
	g_eax = TimedEventAddUndelivered(g_esi, g_edi, ARG32(0));
	g_esp += 4u;
}

void TimedEventDeliver_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimedEventDeliver(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimedEventsSetTime_entry(void)
{
	g_eax = TimedEventsSetTime();
	g_esp += 4u;
}

void TimedEventsDeliverDueTo_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimedEventsDeliverDueTo(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimedEventRowClear_entry(void)
{
	TimedEventRowClear(ARG32(0));
	g_esp += 4u;
}

void TimedEventRemoveCurrent_entry(void)
{
	TimedEventRemoveCurrent(ARG32(0));
	g_esp += 4u;
}

void TimedEventRemoveMatching_entry(void)
{
	g_eax = TimedEventRemoveMatching(g_eax, ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TimedEventDeliverNow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimedEventDeliverNow(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectEntryFree_entry(void)
{
	GameObjectEntryFree(g_eax);
	g_esp += 4u;
}

void GameObjectRegisterFamily_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectRegisterFamily(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectFromHandle_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectFromHandle(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectChangeState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectChangeState(g_esi, g_edi, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectQueueMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectQueueMessage(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectDeliver_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectDeliver(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectSendMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectSendMessage(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectDeliverQueued_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectDeliverQueued(&eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectClearQueue_entry(void)
{
	g_eax = GameObjectClearQueue();
	g_esp += 4u;
}

void GameObjectTypeUse_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectTypeUse(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectTypeRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectTypeRelease(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectSetFlags_entry(void)
{
	GameObjectSetFlags(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectClearFlags_entry(void)
{
	GameObjectClearFlags(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectPauseFamily_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectPauseFamily(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectLoad_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectLoad(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectCollect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectCollect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectEntryDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectEntryDestroy(g_edi, ARG32(0), ARG32(1), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectCreate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	GameObjectDestroy(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectEntryDestruct_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = GameObjectEntryDestruct(g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectUnloadFamily_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectUnloadFamily(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectCreateInFile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectCreateInFile(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelAIShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	LevelAIShutdown(&eax_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void ScreenDrawElementsUnderScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenDrawElementsUnderScene(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenDrawElementsOverScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenDrawElementsOverScene(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerViewUpdateFromNode_entry(void)
{
	PlayerViewUpdateFromNode(g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void CameraSwingTowardTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CameraSwingTowardTarget(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerViewUpdateWinner_entry(void)
{
	PlayerViewUpdateWinner(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void CameraUpdateView_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CameraUpdateView(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerViewUpdateSniper_entry(void)
{
	PlayerViewUpdateSniper(g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerViewUpdateOutOfSniper_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerViewUpdateOutOfSniper(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSetTextAndLayout_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSetTextAndLayout(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectLastSetTimer_entry(void)
{
	g_eax = GameObjectLastSetTimer(g_ecx);
	g_esp += 4u;
}

void PlayerViewResetFromSniper_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	PlayerViewResetFromSniper(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectScreenElementSetVisible_entry(void)
{
	g_eax = GameObjectScreenElementSetVisible(g_eax, ARG32(1));
	g_esp += 4u;
}

void EntityViewConeContains_entry(void)
{
	g_eax = EntityViewConeContains(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void EntityCopyPosition_entry(void)
{
	EntityCopyPosition(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void EntityCopyOrientation_entry(void)
{
	EntityCopyOrientation(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectCopyFieldsToBufferTail_entry(void)
{
	g_eax = GameObjectCopyFieldsToBufferTail(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}

void EntityCopyVelocity_entry(void)
{
	g_eax = EntityCopyVelocity(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectGetFlagState_entry(void)
{
	g_eax = GameObjectGetFlagState(ARG32(0));
	g_esp += 4u;
}

void GameObjectSendSetMode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSendSetMode(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenRenderFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenRenderFrame(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ChapterLoadingScreenIsConfirmed_entry(void)
{
	g_eax = ChapterLoadingScreenIsConfirmed(ARG32(0));
	g_esp += 4u;
}

void MenuVeritechSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	MenuVeritechSetVisible(g_ebx, g_edi, &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void NodeSendMovedToSubtree_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	NodeSendMovedToSubtree(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void NodeDrawFacingArrow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeDrawFacingArrow(ARG32(0), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void IndexedLineListDrawScaled_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_ecx = IndexedLineListDrawScaled(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSendMessageToChildren_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	GameObjectSendMessageToChildren(ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void NodeGetName_entry(void)
{
	g_eax = NodeGetName(ARG32(0));
	g_esp += 4u;
}

void NodeFormatNameAndIndex_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	NodeFormatNameAndIndex(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void NodeSetName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = NodeSetName(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeChangeFlags_entry(void)
{
	NodeChangeFlags(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectSendSetOrToggleState_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSendSetOrToggleState(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeGetPlacement_entry(void)
{
	NodeGetPlacement(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void NodeSendMoved_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeSendMoved(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeGetObjectPosition_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	NodeGetObjectPosition(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectDestroyChildren_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectDestroyChildren(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectAttachChild_entry(void)
{
	g_edx = GameObjectAttachChild(g_edx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void NodeFindSelfOrAncestorOfType_entry(void)
{
	g_eax = NodeFindSelfOrAncestorOfType(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void NodeFindByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = NodeFindByName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeGetSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	NodeGetSceneObject(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void NodeSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = NodeSetVisible(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void NodeSetCollidable_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	NodeSetCollidable(ARG32(0), ARG32(1), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void GameObjectUpdateHierarchyTransforms_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectUpdateHierarchyTransforms(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void NodeInitFromStart_entry(void)
{
	g_edx = NodeInitFromStart(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void NodeDrawCircle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	NodeDrawCircle(ARG32(0), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void GameObjectSetPlacement_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSetPlacement(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectMoveTo_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = GameObjectMoveTo(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectResetFlagWord_entry(void)
{
	g_eax = GameObjectResetFlagWord(ARG32(0));
	g_esp += 4u;
}

void NodeGetVcObject_entry(void)
{
	g_eax = NodeGetVcObject(ARG32(0));
	g_esp += 4u;
}

void GameObjectWrapOffsetInRange_entry(void)
{
	g_eax = GameObjectWrapOffsetInRange(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SplineNodeMovePoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SplineNodeMovePoint(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectTargetActionApplyTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectTargetActionApplyTransform(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathNodeMovePoint_entry(void)
{
	PathNodeMovePoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PathNodeStepFraction_entry(void)
{
	x87_push(PathNodeStepFraction(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void PlayerGetPad_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	PlayerGetPad(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void GameObjectLastGetName_entry(void)
{
	g_eax = GameObjectLastGetName();
	g_esp += 4u;
}

void VeritechChoiceScreenDestroyWidgets_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	VeritechChoiceScreenDestroyWidgets(g_eax, g_ecx, g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCreateAtSourceTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectCreateAtSourceTransform(g_eax, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCreatePlacedAtSourceTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectCreatePlacedAtSourceTransform(g_ebx, ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeCreatePlayer_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerStandInEntityNodeCreatePlayer(g_eax, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCreateWithString_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectCreateWithString(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStandInEntityNodeSendPlacement_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerStandInEntityNodeSendPlacement(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityComputeHoverTurnAcceleration_entry(void)
{
	EntityComputeHoverTurnAcceleration(g_ebx, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void EntityComputeGroundTurnAcceleration_entry(void)
{
	EntityComputeGroundTurnAcceleration(g_ebx, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void CollisionHullCheckShip_entry(void)
{
	g_eax = CollisionHullCheckShip(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FemalePowerArmorFindTargetInCone_entry(void)
{
	g_eax = FemalePowerArmorFindTargetInCone(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FemalePowerArmorUpdateTarget_entry(void)
{
	FemalePowerArmorUpdateTarget(ARG32(0));
	g_esp += 4u;
}

void GameObjectUpdateNodeTowardsTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectUpdateNodeTowardsTarget(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCreateNodeFromClone_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCreateNodeFromClone(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSetNodePositionFromTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSetNodePositionFromTarget(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityAIPoolFindFirstActive_entry(void)
{
	g_eax = EntityAIPoolFindFirstActive(ARG32(0));
	g_esp += 4u;
}

void EntitySetAI_entry(void)
{
	EntitySetAI(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AISetTarget_entry(void)
{
	AISetTarget(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EntityAIPoolReleaseAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EntityAIPoolReleaseAll(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectHandleIsAlive_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	ObjectHandleIsAlive(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void ObjectHandleGetPosition_entry(void)
{
	g_eax = ObjectHandleGetPosition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectHandleGetSide_entry(void)
{
	g_eax = GameObjectHandleGetSide(ARG32(0));
	g_esp += 4u;
}

void GameObjectHandleGetSideReturn_entry(void)
{
	g_eax = GameObjectHandleGetSideReturn(g_eax);
	g_esp += 4u;
}

void GameObjectHandleGetModel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectHandleGetModel(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectHandleGetHitPoints_entry(void)
{
	x87_push(GameObjectHandleGetHitPoints(ARG32(0)));
	g_esp += 4u;
}

void GameObjectHandleGetMaxHitPoints_entry(void)
{
	x87_push(GameObjectHandleGetMaxHitPoints(ARG32(0)));
	g_esp += 4u;
}

void ObjectHandleWalks_entry(void)
{
	g_eax = ObjectHandleWalks(ARG32(0));
	g_esp += 4u;
}

void ObjectHandleGetOrientation_entry(void)
{
	g_eax = ObjectHandleGetOrientation(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void ObjectHandleGetForward_entry(void)
{
	ObjectHandleGetForward(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void EventDataClear_entry(void)
{
	g_eax = EventDataClear(ARG32(0));
	g_esp += 4u;
}

void EntryPoolClearEntryTail_entry(void)
{
	EntryPoolClearEntryTail(g_eax, g_ecx);
	g_esp += 4u;
}

void EventDataCreate_entry(void)
{
	g_eax = EventDataCreate(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7));
	g_esp += 4u;
}

void TimedEventQueue_entry(void)
{
	g_eax = TimedEventQueue(g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void TimedEventSendNow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimedEventSendNow(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIGroupRunLeader_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIGroupRunLeader(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SpawnGroupNodeDraw(g_eax, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SpawnGroupNodeMovePoint_entry(void)
{
	SpawnGroupNodeMovePoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void SpawnGroupNodeChangeMembersFlags_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = SpawnGroupNodeChangeMembersFlags(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void WaterNodeCopy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	WaterNodeCopy(g_ebx, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectGetAttachedObject_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	GameObjectGetAttachedObject(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void GameObjectSetRect_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSetRect(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIUpdateTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIUpdateTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathGraphNodeSortNeighbours_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PathGraphNodeSortNeighbours(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIRouteStartIsFar_entry(void)
{
	g_eax = AIRouteStartIsFar(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AILeavePath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AILeavePath(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIValidatePathNode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIValidatePathNode(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PathRouteAddBestNeighbour_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PathRouteAddBestNeighbour(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AISetPathNode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AISetPathNode(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIAssignPath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = AIAssignPath(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void AIFindRouteToPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	AIFindRouteToPoint(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CameraNodeDraw(g_eax, g_esi, ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraNodeCopyTransform_entry(void)
{
	CameraNodeCopyTransform(g_eax);
	g_esp += 4u;
}

void CameraNodeBuildTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CameraNodeBuildTransform(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MenuListScreenSetEntryEnabled_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	MenuListScreenSetEntryEnabled(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void StoryModeMenuScreenClearChoice_entry(void)
{
	g_eax = StoryModeMenuScreenClearChoice(ARG32(0));
	g_esp += 4u;
}

void SceneObjectSendUserMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectSendUserMessage(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityComputeRollAcceleration_entry(void)
{
	x87_push(EntityComputeRollAcceleration(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4)));
	g_esp += 4u;
}

void LightNodeInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LightNodeInit(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LightNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LightNodeDraw(g_eax, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MacIICannonWeaponImpact_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MacIICannonWeaponImpact(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectListAdd_entry(void)
{
	GameObjectListAdd(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectListRemove_entry(void)
{
	GameObjectListRemove(g_eax, g_ebx);
	g_esp += 4u;
}

void TriggerFindComponent_entry(void)
{
	g_eax = TriggerFindComponent(ARG32(0));
	g_esp += 4u;
}

void MoveToPointSteeringSetDestination_entry(void)
{
	g_eax = MoveToPointSteeringSetDestination(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MoveToPointSteeringSetPassDirection_entry(void)
{
	g_eax = MoveToPointSteeringSetPassDirection(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MoveToPointSteeringSeekForce_entry(void)
{
	g_eax = MoveToPointSteeringSeekForce(ARG32(0));
	g_esp += 4u;
}

void MoveToPointSteeringBlendForces_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MoveToPointSteeringBlendForces(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MaintainDistSteeringTryPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	MaintainDistSteeringTryPoint(g_edi, ARG32(0), ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void MaintainDistSteeringPickPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MaintainDistSteeringPickPoint(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectGroupComponentReleaseUnusedTimers_entry(void)
{
	ObjectGroupComponentReleaseUnusedTimers(ARG32(0));
	g_esp += 4u;
}

void ItemSetTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ItemSetTransform(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectGetTransformInto_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectGetTransformInto(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectAttach_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	SceneObjectAttach(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemIsAlive_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	ItemIsAlive(ARG32(0), &eax_out, &ecx_out, &edx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void ItemInitialize_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ItemInitialize(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ZenCratesMunitionsPickupTakeDamage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ZenCratesMunitionsPickupTakeDamage(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemStartMotion_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemStartMotion(ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCreateAttachedSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCreateAttachedSceneObject(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemFindNearestWithinRange_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemFindNearestWithinRange(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemUpdateFall_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemUpdateFall(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CiviliansLaneTrackEntity_entry(void)
{
	CiviliansLaneTrackEntity(g_ebx, ARG32(0));
	g_esp += 4u;
}

void CiviliansNodeGetLane_entry(void)
{
	g_eax = CiviliansNodeGetLane(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_esp += 4u;
}

void GameObjectSceneObjectSetBoundsAndUser_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSceneObjectSetBoundsAndUser(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CollisionVolumeNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	CollisionVolumeNodeDraw(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectReleaseSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectReleaseSceneObject(g_eax, g_edx, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSetSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSetSceneObject(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EffectNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	EffectNodeDraw(g_esi, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCloneSceneObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCloneSceneObject(g_eax, g_edi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PointNodeGetKind_entry(void)
{
	g_eax = PointNodeGetKind(ARG32(0));
	g_esp += 4u;
}

void PointNodeSetSplinePoint_entry(void)
{
	PointNodeSetSplinePoint(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectSetSplineKindWithData_entry(void)
{
	GameObjectSetSplineKindWithData(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PointNodeSetPathPoint_entry(void)
{
	g_edx = PointNodeSetPathPoint(g_edx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PointNodeSetCivilianLane_entry(void)
{
	PointNodeSetCivilianLane(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PointNodeGetOwner_entry(void)
{
	g_eax = PointNodeGetOwner(ARG32(0));
	g_esp += 4u;
}

void PointNodeGetOwnerOfHandleTail_entry(void)
{
	g_eax = PointNodeGetOwnerOfHandleTail(g_eax);
	g_esp += 4u;
}

void PointNodeGetOwnerParentTail_entry(void)
{
	g_eax = PointNodeGetOwnerParentTail(g_eax);
	g_esp += 4u;
}

void PointNodeDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PointNodeDraw(g_eax, g_ecx, g_edi, ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectDispatchStateTargetAction_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDispatchStateTargetAction(g_eax, g_ecx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuElementStartPulse_entry(void)
{
	g_eax = MissionMenuElementStartPulse(ARG32(0));
	g_esp += 4u;
}

void RadarElementDrawBlips_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	RadarElementDrawBlips(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityComputeFlyingTurnAcceleration_entry(void)
{
	EntityComputeFlyingTurnAcceleration(g_ecx, g_edx, g_edi, ARG32(2));
	g_esp += 4u;
}

void VeritechComputeFighterTurnAcceleration_entry(void)
{
	VeritechComputeFighterTurnAcceleration(g_eax, g_ecx, g_ebx, g_esi, ARG32(1));
	g_esp += 4u;
}

void GameObjectGetSceneTransform_entry(void)
{
	g_eax = GameObjectGetSceneTransform(g_eax);
	g_esp += 4u;
}

void EntityComputeVehicleTurnAcceleration_entry(void)
{
	EntityComputeVehicleTurnAcceleration(g_ebx, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void EntityIntegrateVehicleTurn_entry(void)
{
	EntityIntegrateVehicleTurn(ARG32(1), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9));
	g_esp += 4u;
}

void EntitySweepCollisions_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = EntitySweepCollisions(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteeringFindNearestSegment_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = FollowPathSteeringFindNearestSegment(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteeringMoveToPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowPathSteeringMoveToPoint(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteeringRetargetPoint_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowPathSteeringRetargetPoint(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void FollowPathSteeringOnArrival_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	FollowPathSteeringOnArrival(g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityComputeShipTurnAcceleration_entry(void)
{
	EntityComputeShipTurnAcceleration(g_ebx, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void EntityIntegrateForce_entry(void)
{
	g_eax = EntityIntegrateForce(g_eax, g_esi, ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void BuildingCreateBlasts_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BuildingCreateBlasts(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityToEntityProximityTriggerClassifyPair_entry(void)
{
	EntityToEntityProximityTriggerClassifyPair(g_esi);
	g_esp += 4u;
}

void PunyHumanPickupUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PunyHumanPickupUpdate(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ItemUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemUpdate(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void BurstEffectStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	BurstEffectStart(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void CameraDrawQueued_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	CameraDrawQueued(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ObjectFadeOut_entry(void)
{
	ObjectFadeOut(ARG32(0), ARG32(1));
	g_esp += 4u;
}
