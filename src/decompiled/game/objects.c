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
	uint32_t cinema_node = 0, cinema_node_handle = 0, cinema_node_handle_2 = 0, flags = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_paused = 0;
	uint32_t t1 = 0;

	saved_paused = paused;
	cinema_node_handle = object_handle;
	if (cinema_node_handle != GameObjectLastHandle)
	{
		cinema_node_handle_2 = cinema_node_handle;
		GameObjectFromHandle(cinema_node_handle_2, &cinema_node, &ignored, &ignored_2);
	}
	else
		cinema_node = GameObjectLastObject;
	t1 = saved_paused;
	flags = CinemaNode_flags(cinema_node);
	if (t1 == 0u)
	{
		CinemaNode_flags(cinema_node) = flags & ~2u;
		return;
	}
	CinemaNode_flags(cinema_node) = flags | 2u;
}

/* Asks the entity of a player for a mode (0 to 3, as PlayerRequestModeChange) only while the player's
   controls are the number given, or whatever they are when it is 0; the pads' functions use it to force
   the fighter near the level's floor. */
void PlayerRequestModeInControls(uint32_t object_handle, uint32_t index, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t esi = *p_esi;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = object_handle;
	MEM32(g_esp + 8u) = index;
	MEM32(g_esp + 0xCu) = target_handle;
	eax = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 8u);
	if (esi_2 != eax)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		edx = MEM32(g_esp + 0xCu);
		if ((int32_t)edx >= 0 && (int32_t)edx <= 3)
		{
			ecx = MEM32(g_esp + 0x10u);
			if (ecx == 0u || MEM32(eax + 0x48u) == ecx)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 4u;
				ecx = g_esp + 0xCu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				MEM32(g_esp + 0x10u) = edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(eax + 0x44u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x3EDu;
				message_id = MEM32(g_esp);
				sender = MEM32(g_esp + 4u);
				receiver = MEM32(g_esp + 8u);
				data = MEM32(g_esp + 0xCu);
				data_size = MEM32(g_esp + 0x10u);
				arg5 = 0u;
				GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi_2);
				g_esp = g_esp + 0x14u;
			}
		}
	}
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
	*p_esi = esi_2;
}

/* Takes a reference on the foot dust and dust flyby effect types, for the startups of the Veritech and
   of the vehicles that raise dust. */
uint32_t DustEffectTypesUse(void)
{
	uint32_t eax = 0, family = 0, type = 0;

	type = 0x3Au;
	family = 4u;
	GameObjectTypeUse(family, type);
	type = 0x41u;
	family = 4u;
	eax = GameObjectTypeUse(family, type);
	return eax;
}

/* Gives back the references DustEffectTypesUse takes. */
uint32_t DustEffectTypesRelease(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, type = 0;

	type = 0x3Au;
	family = 4u;
	GameObjectTypeRelease(family, type, &ignored, &ignored_2);
	type = 0x41u;
	family = 4u;
	GameObjectTypeRelease(family, type, &eax, &ignored_2);
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and returns 1 only when the object exists and bit 0 of
   its byte at +4 is clear, else 0. */
uint32_t GameObjectHandleIsValid(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Puts an entity where a transform says: its position, orientation and scene object. */
uint32_t EntitySetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t ecx = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, matrix = 0, model = 0, position = 0, vc_scene_object_handle = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	entity_handle = object_handle;
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		ecx = saved_transform;
		Entity_position_BITS(entity)[0] = MEM32(ecx + 0x24u);
		Entity_position_BITS(entity)[1] = MEM32(ecx + 0x28u);
		Entity_position_BITS(entity)[2] = MEM32(ecx + 0x2Cu);
		Entity_orientation_BITS(entity)[0] = MEM32(ecx);
		Entity_orientation_BITS(entity)[1] = MEM32(ecx + 4u);
		Entity_orientation_BITS(entity)[2] = MEM32(ecx + 8u);
		Entity_orientation_BITS(entity)[3] = MEM32(ecx + 0xCu);
		Entity_orientation_BITS(entity)[4] = MEM32(ecx + 0x10u);
		Entity_orientation_BITS(entity)[5] = MEM32(ecx + 0x14u);
		Entity_orientation_BITS(entity)[6] = MEM32(ecx + 0x18u);
		position = entity + 8u;
		model = Entity_model(entity);
		Entity_orientation_BITS(entity)[7] = MEM32(ecx + 0x1Cu);
		matrix = entity + 0x30u;
		vc_scene_object_handle = model;
		Entity_orientation_BITS(entity)[8] = MEM32(ecx + 0x20u);
		entity = SceneObjectSetTransform(vc_scene_object_handle, matrix, position);
	}
	return entity;
}

/* Fills a list with the entity's target and then its lock-ons, up to the number asked and the entity's
   lock-on count, resets the lock-ons, and returns how many it wrote. */
uint32_t ObjectGetTargetHandles(uint32_t entity, uint32_t count, uint32_t handles)
{
	uint32_t arg0 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, entity_2 = 0, esi = 0, ignored = 0, index = 0;
	uint32_t stack_1FFFF4 = 0, saved_count = 0;

	saved_count = count;
	stack_1FFFF4 = handles;
	entity_2 = entity;
	entity = entity_2;
	ObjectGetTargetHandle(arg0, entity, &eax, &ignored);
	ecx = stack_1FFFF4;
	MEM32(ecx) = eax;
	eax = saved_count;
	if ((int32_t)eax <= 1)
	{
		eax = 1u;
		return eax;
	}
	ebx = Entity_lock_count(entity_2);
	if ((int32_t)eax <= (int32_t)ebx)
	{
		stack_1FFFF4 = eax;
		ebx = eax;
	}
	else
		stack_1FFFF4 = ebx;
	if ((int32_t)ebx <= 1)
	{
		eax = 1u;
		return eax;
	}
	esi = 0u;
	ebx--;
	if ((int32_t)ebx <= 0)
	{
		entity = entity_2;
		EntityLockOnKeepFirst(entity);
		eax = stack_1FFFF4;
		return eax;
	}
	edi = ecx + 4u;
	do
	{
		index = esi;
		entity = entity_2;
		eax = EntityLockOnGetHandle(entity, index);
		MEM32(edi) = eax;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < (int32_t)ebx);
	entity = entity_2;
	EntityLockOnKeepFirst(entity);
	eax = stack_1FFFF4;
	return eax;
}

/* Writes an entity's orientation and position as one transform. */
uint32_t EntityGetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t ecx = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	entity_handle = object_handle;
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		ecx = saved_transform;
		MEM32(ecx + 0x24u) = Entity_position_BITS(entity)[0];
		MEM32(ecx + 0x28u) = Entity_position_BITS(entity)[1];
		MEM32(ecx + 0x2Cu) = Entity_position_BITS(entity)[2];
		MEM32(ecx) = Entity_orientation_BITS(entity)[0];
		MEM32(ecx + 4u) = Entity_orientation_BITS(entity)[1];
		MEM32(ecx + 8u) = Entity_orientation_BITS(entity)[2];
		MEM32(ecx + 0xCu) = Entity_orientation_BITS(entity)[3];
		MEM32(ecx + 0x10u) = Entity_orientation_BITS(entity)[4];
		MEM32(ecx + 0x14u) = Entity_orientation_BITS(entity)[5];
		MEM32(ecx + 0x18u) = Entity_orientation_BITS(entity)[6];
		MEM32(ecx + 0x1Cu) = Entity_orientation_BITS(entity)[7];
		entity = Entity_orientation_BITS(entity)[8];
		MEM32(ecx + 0x20u) = entity;
	}
	return entity;
}

/* The slot of the first event queued in an AI's row, made the row's current one; -1 when it has none. */
uint32_t TimedEventRowFindFirst(uint32_t row)
{
	uint32_t eax = 0, ecx = 0, row_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 < 0 || (int32_t)row_2 >= 0x26 || TimedEventCounts(row_2) <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	eax = 0u;
	ecx = row_2 * 0x640u + TimedEvent_in_use_VA(TimedEvents_VA);
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 0x20u;
		if ((int32_t)eax >= 0x32)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	TimedEventCurrent(row_2) = eax;
	return eax;
}

/* Not a function: the return of TimedEventRowFindFirst, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
void SlotPoolFindFirstUsedSlotReturn(void)
{
}

/* The slot of the next event queued in a row after its current one; -1 when there is no other. */
void TimedEventRowFindNext(uint32_t row, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t eax = 0, ecx = 0, row_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		eax = TimedEventCurrent(row_2) + 1u;
		if ((int32_t)eax >= 0x32)
		{
			eax = 0xFFFFFFFFu;
			*p_eax = eax;
			return;
		}
		ecx = TimedEvent_in_use_VA(TimedEvents(row_2 * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
			{
				eax = 0xFFFFFFFFu;
				*p_eax = eax;
				return;
			}
		}
		TimedEventCurrent(row_2) = eax;
		*p_eax = eax;
		return;
	}
	eax = 0xFFFFFFFFu;
	*p_eax = eax;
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
void TimedEventCopyTail(uint32_t eax, uint32_t ecx)
{
	TimedEvent_data(eax) = TimedEvent_data(ecx);
	TimedEvent_in_use(eax) = TimedEvent_in_use(ecx);
}

/* Empties the queue of timed events of every AI and the pool of their EventData. */
void TimedEventPoolsReset(uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, pool_entry = 0;
	uint32_t t1 = 0, t2 = 0;

	ecx = 0u;
	eax = TimedEvent_due_time_VA(TimedEvents_VA);
	esi = 0xFFFFFFFFu;
	do
	{
		edx = 0x32u;
		do
		{
			if (eax - 8u != 0u)
			{
				MEM32(eax + 4u) = ecx;
				MEM32(eax) = ecx;
				MEM32(eax - 4u) = ecx;
				MEM32(eax - 8u) = ecx;
				MEM32(eax + 0xCu) = ecx;
				MEM32(eax + 0x10u) = esi;
				MEM32(eax + 8u) = ecx;
				MEM32(eax + 0x14u) = ecx;
			}
			eax += 0x20u;
			t1 = edx;
			edx = t1 - 1u;
		} while (t1 != 1u);
	} while ((int32_t)eax < 0x1E5790);
	esi = EventDatas_VA;
	do
	{
		edi = 0x32u;
		do
		{
			pool_entry = esi;
			eax = EventDataClear(pool_entry);
			esi += 0x34u;
			t2 = edi;
			edi = t2 - 1u;
		} while (t2 != 1u);
	} while ((int32_t)esi < 0x1D68D8);
	*p_eax = eax;
}

/* The TimedEvent in a row's slot, made the row's current one; 0 outside the 38 rows of 50. */
uint32_t TimedEventRowGetSlot(uint32_t row, uint32_t slot)
{
	uint32_t eax = 0, slot_2 = 0;

	eax = row;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0x26)
	{
		slot_2 = slot;
		if ((int32_t)slot_2 >= 0 && (int32_t)slot_2 < 0x32)
		{
			TimedEventCurrent(eax) = slot_2;
			eax = TimedEvents(eax * 0x32u + slot_2);
			return eax;
		}
	}
	eax = 0u;
	return eax;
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
	uint32_t eax = 0, ecx = 0;

	ecx = row;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x26)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	eax = 0u;
	ecx = ecx * 0x640u + TimedEvent_in_use_VA(TimedEvents_VA);
	do
	{
		if (MEM32(ecx) == 0u)
			return eax;
		eax++;
		ecx += 0x20u;
	} while ((int32_t)eax < 0x32);
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Not a function: the end of SlotPoolRowFindFreeSlot where no slot is free: it hands back -1. Nothing
   calls it. */
uint32_t SlotPoolRowFindFreeSlotTail(void)
{
	uint32_t eax = 0;

	eax = 0xFFFFFFFFu;
	return eax;
}

/* The first free EventData slot of an AI's row; -1 when its 50 are taken. */
uint32_t EntryPoolRowFindFreeSlot(uint32_t row)
{
	uint32_t eax = 0, ecx = 0;

	ecx = row;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x26)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	eax = 0u;
	ecx = ecx * 0xA28u + EventData_in_use_VA(EventDatas_VA);
	do
	{
		if (MEM32(ecx) == 0u)
			return eax;
		eax++;
		ecx += 0x34u;
	} while ((int32_t)eax < 0x32);
	eax = 0xFFFFFFFFu;
	return eax;
}

/* Takes a free EventData from an AI's row and counts it; 0 when the row is full. */
uint32_t EventDataAlloc(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, pool_row_2 = 0, row = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	edx = EventDataCounts(pool_row_2);
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x32)
	{
		pool_row = pool_row_2;
		EventDataRowCount(pool_row);
		edx = EventDataCounts(pool_row_2);
		if ((int32_t)edx >= 0 && (int32_t)edx < 0x32)
		{
			row = pool_row_2;
			eax = EntryPoolRowFindFreeSlot(row);
			ecx = eax;
			if ((int32_t)ecx >= 0)
			{
				EventDataCounts(pool_row_2) = edx + 1u;
				eax = EventDatas(pool_row_2 * 0x32u + ecx);
				return eax;
			}
		}
		eax = 0u;
		return eax;
	}
	row = pool_row_2;
	eax = EntryPoolRowFindFreeSlot(row);
	ecx = eax;
	if ((int32_t)ecx < 0)
	{
		eax = 0u;
		return eax;
	}
	EventDataCounts(pool_row_2) = edx + 1u;
	eax = EventDatas(pool_row_2 * 0x32u + ecx);
	return eax;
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
			pool_entry = flags;
			EventDataClear(pool_entry);
		}
	}
	GameObjectEntry_flags(game_object_entry) = 0u;
}

/* The first event of a row that is due (due_time not after TimedEventsTime) and not delivered yet; 0 for
   none. */
uint32_t TimedEventFindFirstDue(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, pool_row_2 = 0, row = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	row = pool_row_2;
	eax = TimedEventRowFindFirst(row);
	ecx = eax;
	if (ecx == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	edx = TimedEventsTime;
	do
	{
		if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x32)
			eax = 0u;
		else
		{
			TimedEventCurrent(pool_row_2) = ecx;
			eax = TimedEvents(pool_row_2 * 0x32u + ecx);
		}
		if (MEM32(eax + 0x1Cu) != 0u && MEM32(eax + 8u) <= edx && MEM32(eax + 0x14u) == 0u)
			return eax;
		eax = TimedEventCurrent(pool_row_2) + 1u;
		if ((int32_t)eax >= 0x32)
			break;
		ecx = TimedEvent_in_use_VA(TimedEvents(pool_row_2 * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
			{
				eax = 0u;
				return eax;
			}
		}
		TimedEventCurrent(pool_row_2) = eax;
		ecx = eax;
	} while (eax != 0xFFFFFFFFu);
	eax = 0u;
	return eax;
}

/* The next event of a row, after its current one, that is due and not delivered yet; 0 for none. */
void TimedEventFindNextDue(uint32_t pool_row, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, pool_row_2 = 0, row = 0;

	pool_row_2 = pool_row;
	if ((int32_t)pool_row_2 < 0 || (int32_t)pool_row_2 >= 0x26)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	row = pool_row_2;
	TimedEventRowFindNext(row, &eax, p_ebx);
	ecx = eax;
	if (ecx == 0xFFFFFFFFu)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	edx = TimedEventsTime;
	do
	{
		if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x32)
			eax = 0u;
		else
		{
			TimedEventCurrent(pool_row_2) = ecx;
			eax = TimedEvents(pool_row_2 * 0x32u + ecx);
		}
		if (MEM32(eax + 0x1Cu) != 0u && MEM32(eax + 8u) <= edx && MEM32(eax + 0x14u) == 0u)
		{
			*p_eax = eax;
			return;
		}
		eax = TimedEventCurrent(pool_row_2) + 1u;
		if ((int32_t)eax >= 0x32)
			break;
		ecx = TimedEvent_in_use_VA(TimedEvents(pool_row_2 * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
			{
				eax = 0u;
				*p_eax = eax;
				return;
			}
		}
		TimedEventCurrent(pool_row_2) = eax;
		ecx = eax;
	} while (eax != 0xFFFFFFFFu);
	eax = 0u;
	*p_eax = eax;
}

/* Drops every queued event, of every AI, by marking all slots free. */
uint32_t TimedEventsDeactivateAll(uint32_t edi)
{
	uint32_t eax = 0, ecx = 0;
	uint32_t t1 = 0;

	eax = TimedEvent_in_use_VA(TimedEvents_VA);
	do
	{
		ecx = 0x32u;
		do
		{
			MEM32(eax) = 0u;
			eax += 0x20u;
			t1 = ecx;
			ecx = t1 - 1u;
		} while (t1 != 1u);
	} while ((int32_t)eax < 0x1E57A4);
	return edi;
}

/* Queues a copy of a TimedEvent in the first free slot of an AI's row; 0 when the row is out of range or
   full. */
uint32_t TimedEventAdd(uint32_t esi, uint32_t row, uint32_t sender, uint32_t object_handle, uint32_t due_time, uint32_t arg4, uint32_t data, uint32_t delivered, uint32_t ai_number, uint32_t in_use)
{
	uint32_t destination = 0, eax = 0, edx = 0, esi_2 = 0, event = 0, pool_row = 0;

	g_esp = g_esp - 0x28u;
	MEM32(g_esp + 4u) = row;
	MEM32(g_esp + 8u) = sender;
	MEM32(g_esp + 0xCu) = object_handle;
	MEM32(g_esp + 0x10u) = due_time;
	MEM32(g_esp + 0x14u) = arg4;
	MEM32(g_esp + 0x18u) = data;
	MEM32(g_esp + 0x1Cu) = delivered;
	MEM32(g_esp + 0x20u) = ai_number;
	MEM32(g_esp + 0x24u) = in_use;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 8u);
	if ((int32_t)esi_2 < 0 || (int32_t)esi_2 >= 0x26)
	{
		eax = 0u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x28u;
		return eax;
	}
	edx = TimedEventCounts(esi_2);
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x32)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		pool_row = MEM32(g_esp);
		TimedEventRowCount(pool_row);
		g_esp = g_esp + 4u;
		if (TimedEventCounts(esi_2) < 0)
			TimedEventCounts(esi_2) = 0u;
		edx = TimedEventCounts(esi_2);
		if ((int32_t)edx >= 0x32)
		{
			eax = 0u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x28u;
			return eax;
		}
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	row = MEM32(g_esp);
	eax = SlotPoolRowFindFreeSlot(row);
	g_esp = g_esp + 4u;
	if ((int32_t)eax >= 0)
	{
		TimedEventCounts(esi_2) = edx + 1u;
		esi_2 = esi_2 * 0x32u + eax;
		eax = g_esp + 0xCu;
		esi_2 = esi_2 << 5;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2 + TimedEvents_VA;
		destination = MEM32(g_esp);
		event = MEM32(g_esp + 4u);
		TimedEventCopy(destination, event);
		g_esp = g_esp + 8u;
		MEM32(esi_2 + TimedEvent_in_use_VA(TimedEvents_VA)) = 1u;
	}
	eax = 1u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x28u;
	return eax;
}

/* Takes the event in a row's slot out of the queue and frees its EventData. */
uint32_t TimedEventRemove(uint32_t row, uint32_t slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, edi = 0, esi = 0, pool_entry = 0, row_2 = 0, slot_2 = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		slot_2 = slot;
		if ((int32_t)slot_2 >= 0 && (int32_t)slot_2 < 0x32)
		{
			edi = row_2 * 4u + TimedEventCurrent_VA;
			MEM32(edi) = slot_2;
			esi = TimedEvents(row_2 * 0x32u + slot_2);
			if (esi == 0u)
			{
				eax = 0u;
				return eax;
			}
			pool_entry = esi;
			TimedEventFreeData(pool_entry);
			TimedEventCounts(row_2) = TimedEventCounts(row_2) - 1u;
			overflow = 0u;
			eax = MEM32(edi) - 1u;
			negative = eax >> 31;
			MEM32(esi + 0x10u) = 0u;
			MEM32(esi + 0x1Cu) = 0u;
			MEM32(edi) = eax & ((negative ^ overflow) - 1u);
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Queues a copy of a timed event record as not yet delivered: clears its +0x14 and hands it to
   TimedEventAdd for the row in its +0x18. */
uint32_t TimedEventAddUndelivered(uint32_t esi, uint32_t edi, uint32_t arg0)
{
	uint32_t ai_number = 0, arg4 = 0, data = 0, delivered = 0, due_time = 0, eax = 0, edi_2 = 0, esi_2 = 0, in_use = 0, object_handle = 0, row = 0, sender = 0;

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
	esi_2 = eax;
	g_esp = g_esp - 0x20u;
	edi_2 = g_esp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(eax + 0x18u);
	x86_rep_movs32(edi_2, esi_2, 8u);
	row = MEM32(g_esp);
	sender = MEM32(g_esp + 4u);
	object_handle = MEM32(g_esp + 8u);
	due_time = MEM32(g_esp + 0xCu);
	arg4 = MEM32(g_esp + 0x10u);
	data = MEM32(g_esp + 0x14u);
	delivered = MEM32(g_esp + 0x18u);
	ai_number = MEM32(g_esp + 0x1Cu);
	in_use = MEM32(g_esp + 0x20u);
	esi_2 += 0x20u;
	eax = TimedEventAdd(esi_2, row, sender, object_handle, due_time, arg4, data, delivered, ai_number, in_use);
	g_esp = g_esp + 0x24u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	return eax;
}

/* Hands a timed event to the AI of its target (EntityAI.on_event, AIOnEvent), then removes it from the
   queue unless it was never in it. */
uint32_t TimedEventDeliver(uint32_t event, uint32_t object_handle, uint32_t slot)
{
	uint32_t entity = 0, entity_2 = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, on_event = 0, row = 0, row_2 = 0, slot_2 = 0, timed_event = 0, timed_event_2 = 0;
	uint32_t saved_slot = 0, saved_event = 0;

	saved_event = event;
	saved_slot = slot;
	entity_ai = GameObjectLastHandle;
	entity_handle = object_handle;
	if (entity_handle != entity_ai)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity_ai, &ignored, &ignored_2);
		entity = entity_ai;
	}
	else
		entity = GameObjectLastObject;
	if (entity != 0u)
	{
		timed_event = saved_event;
		if (timed_event == 0u)
			return entity_ai;
		row_2 = TimedEvent_row(timed_event);
		entity_2 = entity;
		TimedEvent_delivered(timed_event)++;
		entity_ai = EntityGetAI(entity_2);
		if (entity_ai != 0u)
		{
			on_event = EntityAI_on_event(entity_ai);
			if (on_event != 0u)
			{
				timed_event_2 = timed_event;
				entity_2 = entity;
				entity_ai_2 = entity_ai;
				entity_ai = x86_icall(on_event, 0x0001D235u, 0x0001D237u, 3, entity_ai_2, entity_2, timed_event_2);
			}
		}
		if ((int32_t)row_2 >= 0)
		{
			slot_2 = saved_slot;
			row = row_2;
			entity_ai = TimedEventRemove(row, slot_2);
		}
	}
	return entity_ai;
}

/* Takes the frame's time for the queue (TimedEventsTime = vcGameTime), by which events fall due, and
   counts the frame. */
uint32_t TimedEventsSetTime(void)
{
	uint32_t eax = 0;

	eax = vcGameTime;
	TimedEventsTime = eax;
	TimedEventsTicks = TimedEventsTicks + 1u;
	return eax;
}

/* Delivers (TimedEventDeliver) the events of one AI's row that are due and addressed to the object
   given. */
uint32_t TimedEventsDeliverDueTo(uint32_t eax, uint32_t object_handle, uint32_t row)
{
	uint32_t edi = 0, entity_handle = 0, event = 0, object_handle_2 = 0, pool_row = 0, row_2 = 0, slot = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		edi = TimedEventCounts(row_2);
		pool_row = row_2;
		eax = TimedEventFindFirstDue(pool_row);
		if (eax == 0u)
			return eax;
		entity_handle = saved_object_handle;
		do
		{
			if ((int32_t)edi <= 0)
				break;
			if (MEM32(eax + 4u) == entity_handle)
			{
				slot = TimedEventCurrent(row_2);
				object_handle_2 = entity_handle;
				event = eax;
				eax = TimedEventDeliver(event, object_handle_2, slot);
			}
			edi--;
			if ((int32_t)edi <= 0)
				break;
			pool_row = row_2;
			TimedEventFindNextDue(pool_row, &eax, &entity_handle);
		} while (eax != 0u);
	}
	return eax;
}

/* Drops all the events queued in one AI's row. */
void TimedEventRowClear(uint32_t row)
{
	uint32_t esi = 0, row_2 = 0, slot = 0;

	row_2 = row;
	if ((int32_t)row_2 < 0 || (int32_t)row_2 >= 0x26)
		return;
	esi = 0u;
	do
	{
		slot = esi;
		row = row_2;
		TimedEventRemove(row, slot);
		esi++;
	} while ((int32_t)esi < 0x32);
}

/* Drops the event in the current slot of a row. */
void TimedEventRemoveCurrent(uint32_t row)
{
	uint32_t eax = 0, row_2 = 0, slot = 0;

	row_2 = row;
	if ((int32_t)row_2 >= 0 && (int32_t)row_2 < 0x26)
	{
		eax = TimedEventCurrent(row_2);
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x32)
		{
			slot = eax;
			row = row_2;
			TimedEventRemove(row, slot);
			return;
		}
	}
}

/* Drops from a row the events not yet delivered that have the target, category and EventData kind given. */
uint32_t TimedEventRemoveMatching(uint32_t eax, uint32_t object_handle, uint32_t row, uint32_t arg2, uint32_t kind)
{
	uint32_t ebx = 0, entity_handle = 0, kind_2 = 0, row_2 = 0, row_3 = 0, slot = 0;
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
			{
				row_3 = row_2;
				TimedEventRemoveCurrent(row_3);
			}
			eax = TimedEventCurrent(row_2) + 1u;
			if ((int32_t)eax < 0 || (int32_t)eax >= 0x32)
				break;
			slot = eax;
			row_3 = row_2;
			eax = TimedEventRowGetSlot(row_3, slot);
		} while (eax != 0u);
	}
	return eax;
}

/* Delivers an event at once, without waiting for its time or queueing it, and frees its EventData. */
uint32_t TimedEventDeliverNow(uint32_t event)
{
	uint32_t data = 0, eax = 0, event_data = 0, row = 0, slot = 0, target = 0, timed_event = 0, timed_event_2 = 0;

	timed_event = event;
	if (timed_event == 0u)
	{
		eax = 0u;
		return eax;
	}
	row = TimedEvent_row(timed_event);
	slot = 0u;
	target = TimedEvent_target(timed_event);
	timed_event_2 = timed_event;
	TimedEvent_delivered(timed_event) = 0u;
	TimedEvent_row(timed_event) = -1;
	TimedEventDeliver(timed_event_2, target, slot);
	data = TimedEvent_data(timed_event);
	TimedEvent_row(timed_event) = row;
	if (data == 0u)
	{
		TimedEvent_data(timed_event) = 0u;
		eax = 1u;
		return eax;
	}
	if ((int32_t)row >= 0 && (int32_t)row < 0x26)
		EventDataCounts(row) = EventDataCounts(row) - 1u;
	event_data = data;
	EventDataClear(event_data);
	TimedEvent_data(timed_event) = 0u;
	eax = 1u;
	return eax;
}

/* Puts an object's entry at the head of its type's free list, off the ring of the objects alive. */
void GameObjectEntryFree(uint32_t eax)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t stack = 0;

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
		stack = edx * ebx + ebp;
		MEM16((int16_t)MEM16(eax_2 + 0x16u) * ebx + ebp + 0x14u) = MEM16(eax_2 + 0x14u);
		MEM16(stack + 0x16u) = MEM16(eax_2 + 0x16u);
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
void GameObjectFromHandle(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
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
			*p_eax = eax;
			*p_ecx = handle_2;
			return;
		}
	}
	eax = 0u;
	*p_eax = eax;
	*p_ecx = handle_2;
}

/* While an object has a change of state pending: tells its state it is left (0xFFFC), moves it to the
   next one with its timer off, and tells that one it is entered (0xFFFD). */
void GameObjectChangeState(uint32_t esi, uint32_t edi, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t ecx = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax = 0, ebp = 0;

	g_esp = g_esp - 0x14u;
	if ((MEM8(esi + 0x10u) & 1u) == 0u)
	{
		g_esp = g_esp + 0x14u;
		return;
	}
	ebp = 0xFFFFFFFFu;
	do
	{
		MEM32(g_esp + 0xCu) = GameObjectTime;
		eax = MEM32(esi);
		MEM32(g_esp + 8u) = eax;
		MEM32(g_esp + 4u) = eax;
		MEM32(esi + 0x10u) = MEM32(esi + 0x10u) & ~1u;
		arg5 = GameObjectTime;
		arg4 = 0u;
		arg3 = g_esp;
		arg2 = (int16_t)MEM16(esi + 0xCu);
		arg1 = edi;
		arg0 = esi;
		MEM16(g_esp + 0x10u) = 0u;
		MEM32(g_esp) = 0xFFFCu;
		x86_icall(MEM32(esi + 4u), 0x0001D62Bu, 0x0001D62Eu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
		ecx = MEM16(esi + 0xEu);
		MEM16(esi + 0xCu) = ecx;
		MEM16(esi + 0xEu) = ebp;
		MEM32(esi + 0x18u) = ebp;
		arg5 = GameObjectTime;
		arg4 = 0u;
		arg3 = g_esp;
		arg2 = (int16_t)ecx;
		arg1 = edi;
		arg0 = esi;
		MEM32(g_esp) = 0xFFFDu;
		x86_icall(MEM32(esi + 4u), 0x0001D659u, 0x0001D65Cu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
		*p_ecx = g_ecx;
		*p_edx = g_edx;
	} while ((MEM8(esi + 0x10u) & 1u) != 0u);
	g_esp = g_esp + 0x14u;
}

/* Copies a message and its data to the end of the current queue, which grows by 1 KB when full. Only
   GameObjectDeliverQueued calls it, for a message not due yet: nothing in the game queues one, so the
   queues stay empty. */
uint32_t GameObjectQueueMessage(uint32_t message, uint32_t data)
{
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, game_object_message = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
	uint32_t saved_eax = 0, saved_data = 0, saved_message = 0;

	saved_message = message;
	saved_data = data;
	game_object_message = message;
	eax = GameObjectQueueCurrent << 2;
	ebp = MEM32(eax + GameObjectQueueCapacity_VA);
	ebx = (GameObjectMessage_data_size(game_object_message) + 0x17u) & ~3u;
	if (ebp < MEM32(eax + GameObjectQueueUsed_VA) + ebx)
	{
		ebp += 0x400u;
		edx = ebp >> 2;
		size = 4u;
		count = edx;
		g_edx = edx;
		x86_call(crt_calloc, 0x0001D6B0u, 2, count, size);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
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
		ptr = MEM32(edx);
		g_edx = edx;
		x86_call(crt_free, 0x0001D6E7u, 1, ptr);
		ignored_2 = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		eax = GameObjectQueueCurrent << 2;
		MEM32(eax + GameObjectQueues_VA) = saved_eax;
		game_object_message = saved_message;
		MEM32(eax + GameObjectQueueCapacity_VA) = ebp;
	}
	ebp = MEM32(eax + GameObjectQueues_VA) + (MEM32(eax + GameObjectQueueUsed_VA) >> 2) * 4u;
	x86_rep_movs32(ebp, game_object_message, 5u);
	ecx = GameObjectMessage_data_size(game_object_message);
	esi = saved_data;
	edx_2 = (uint8_t)ecx;
	ecx = ecx >> 2;
	edi = ebp + 0x14u;
	x86_rep_movs32(edi, esi, ecx);
	x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, edx_2 & 3u);
	MEM32(eax + GameObjectQueueUsed_VA) = MEM32(eax + GameObjectQueueUsed_VA) + ebx;
	eax = GameObjectQueuedCount + 1u;
	GameObjectQueuedCount = eax;
	return eax;
}

/* Hands a message to an object's state machine in its state and, if that does not answer it, in none
   (0x7FFF); then does the change of state it asked for, if any. Hands back whether it was answered. */
void GameObjectDeliver(uint32_t type_record, uint32_t entry_pointer, uint32_t message, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t ebx = 0;
	uint32_t arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, data_2 = 0, eax = 0, ebp = 0, edi = 0, esi = 0, game_object_type = 0, handle = 0, handle_2 = 0, message_2 = 0;
	uint32_t saved_data = 0, saved_message = 0, saved_entry_pointer = 0, saved_type_record = 0;

	saved_type_record = type_record;
	saved_entry_pointer = entry_pointer;
	saved_message = message;
	saved_data = data;
	handle = GameObjectEntry_handle(entry_pointer);
	ebx = (uint16_t)MEM32(handle);
	arg5 = GameObjectTime;
	data_2 = data;
	message_2 = message;
	arg2 = (int16_t)MEM16(handle + 0xCu);
	edi = handle + 0x1Cu;
	arg1 = edi;
	handle_2 = handle;
	ebp = 0u;
	eax = x86_icall(MEM32(handle + 4u), 0x0001D789u, 0x0001D78Cu, 6, handle_2, arg1, arg2, message_2, data_2, arg5);
	if (eax != 0u)
	{
		ebp = 1u;
		game_object_type = saved_type_record;
		*p_ecx = saved_entry_pointer;
		*p_edx = (GameObjectType_size(game_object_type) + 0x1Cu) * (ebx & 0x7FFu);
		esi = *p_edx + GameObjectType_entries(game_object_type);
		GameObjectEntry_handle(*p_ecx) = esi;
		if ((MEM8(esi + 0x10u) & 1u) != 0u)
		{
			edi = esi + 0x1Cu;
			GameObjectChangeState(esi, edi, p_ecx, p_edx);
		}
		eax = ebp;
		*p_eax = eax;
		return;
	}
	if (MEM16(handle + 0xCu) == 0x7FFFu)
	{
		game_object_type = saved_type_record;
		*p_ecx = saved_entry_pointer;
		*p_edx = (GameObjectType_size(game_object_type) + 0x1Cu) * (ebx & 0x7FFu);
		esi = *p_edx + GameObjectType_entries(game_object_type);
		GameObjectEntry_handle(*p_ecx) = esi;
		if ((MEM8(esi + 0x10u) & 1u) != 0u)
		{
			edi = esi + 0x1Cu;
			GameObjectChangeState(esi, edi, p_ecx, p_edx);
		}
		eax = ebp;
		*p_eax = eax;
		return;
	}
	arg5 = GameObjectTime;
	arg4 = saved_data;
	arg3 = saved_message;
	arg2 = 0x7FFFu;
	arg1 = edi;
	handle_2 = handle;
	eax = x86_icall(MEM32(handle + 4u), 0x0001D7B3u, 0x0001D7B6u, 6, handle_2, arg1, arg2, arg3, arg4, arg5);
	ebp = eax;
	game_object_type = saved_type_record;
	*p_ecx = saved_entry_pointer;
	*p_edx = (GameObjectType_size(game_object_type) + 0x1Cu) * (ebx & 0x7FFu);
	esi = *p_edx + GameObjectType_entries(game_object_type);
	GameObjectEntry_handle(*p_ecx) = esi;
	if ((MEM8(esi + 0x10u) & 1u) != 0u)
	{
		edi = esi + 0x1Cu;
		GameObjectChangeState(esi, edi, p_ecx, p_edx);
	}
	eax = ebp;
	*p_eax = eax;
}

/* Sends a message to an object now, in any state, with GameObjectTime for its time. Hands back whether
   it was answered; 0 with no object. */
void GameObjectSendMessage(uint32_t message_id, uint32_t sender, uint32_t receiver, uint32_t data, uint32_t data_size, uint32_t arg5, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx, uint32_t *p_esi)
{
	uint32_t edx = *p_edx;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, edx_2 = 0, entry_pointer = 0, message = 0, type_record = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 4u) = message_id;
	MEM32(g_esp + 8u) = sender;
	MEM32(g_esp + 0xCu) = receiver;
	MEM32(g_esp + 0x10u) = data;
	MEM32(g_esp + 0x14u) = data_size;
	MEM32(g_esp + 0x18u) = arg5;
	eax = MEM32(g_esp + 0xCu);
	g_esp = g_esp - 0x14u;
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 0x1Cu;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	*p_ecx = MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u);
	edx_2 = MEM32(*p_ecx);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_esi;
	t1 = (edx_2 + 0x1Cu) * (eax & 0x7FFu) + MEM32(*p_ecx + 0x24u);
	edx = t1;
	MEM32(g_esp + 0x24u) = edx;
	*p_esi = MEM32(g_esp);
	g_esp = g_esp + 4u;
	if (t1 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 0x1Cu;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	MEM32(g_esp) = MEM32(g_esp + 0x18u);
	edx_2 = MEM32(g_esp + 0x1Cu);
	MEM32(g_esp + 8u) = eax;
	eax_2 = MEM16(g_esp + 0x28u);
	MEM32(g_esp + 4u) = edx_2;
	edx_2 = GameObjectTime;
	MEM16(g_esp + 0x10u) = eax_2;
	eax = MEM32(g_esp + 0x24u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	MEM32(g_esp + 0x10u) = edx_2;
	edx_2 = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx_2;
	eax = g_esp + 0x28u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = *p_ecx;
	MEM16(g_esp + 0x22u) = 0xFFFFu;
	type_record = MEM32(g_esp);
	entry_pointer = MEM32(g_esp + 4u);
	message = MEM32(g_esp + 8u);
	data = MEM32(g_esp + 0xCu);
	GameObjectDeliver(type_record, entry_pointer, message, data, &eax, p_ecx, &edx_2);
	g_esp = g_esp + 0x10u;
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0x1Cu;
	*p_eax = eax;
	*p_edx = edx_2;
}

/* Swaps the queues and goes through the one filled: delivers each message that is due to its receiver,
   if it lives and is in the state the message asks for, and queues again the ones not due. */
void GameObjectDeliverQueued(uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t ecx = *p_ecx;
	uint32_t data = 0, data_2 = 0, eax = 0, ebx = 0, ecx_2 = 0, edx = 0, entry_pointer = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message = 0, message_2 = 0, type_record = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	ecx_2 = GameObjectQueuedCount;
	eax = GameObjectQueueCurrent;
	edx = GameObjectQueueOther;
	esi = GameObjectQueues(eax);
	GameObjectQueueCurrent = edx;
	GameObjectQueueOther = eax;
	GameObjectQueueUsed(edx) = 0u;
	GameObjectQueuedCount = 0u;
	if ((int32_t)ecx_2 <= 0)
	{
		ecx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_eax = eax;
		*p_ecx = ecx_2;
		*p_edx = edx;
		return;
	}
	ebx = ecx_2;
	do
	{
		if (GameObjectTime < MEM32(esi + 0xCu))
		{
			data = esi + 0x14u;
			message = esi;
			eax = GameObjectQueueMessage(message, data);
		}
		else
		{
			eax = MEM32(esi + 8u);
			if (eax != GameObjectLastHandle)
			{
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax != 0u)
			{
				ecx_2 = eax - 0x1Cu;
				eax = (eax & ~0xFFFFu) | MEM16(esi + 0x12u);
				MEM32(g_esp) = ecx_2;
				if ((int16_t)eax < 0 || MEM16(ecx_2 + 0xCu) == (uint16_t)eax)
				{
					eax = MEM32(esi + 8u);
					data_2 = esi + 0x14u;
					message_2 = esi;
					entry_pointer = g_esp;
					type_record = MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u);
					GameObjectDeliver(type_record, entry_pointer, message_2, data_2, &eax, &ignored, &ignored_2);
				}
			}
		}
		t1 = ebx;
		ebx = t1 - 1u;
		edx = MEM16(esi + 0x10u);
		esi = esi + edx + 0x14u;
	} while (t1 != 1u);
	ecx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax;
	*p_ecx = ecx_2;
	*p_edx = edx;
}

/* Empties the current queue. */
uint32_t GameObjectClearQueue(void)
{
	uint32_t eax = 0;

	eax = 0u;
	GameObjectQueuedCount = 0u;
	GameObjectQueueUsed(0) = 0u;
	GameObjectQueueUsed(1) = 0u;
	return eax;
}

/* Takes a use of a type of a family: the family's startup at its first use, the type's at its own. */
uint32_t GameObjectTypeUse(uint32_t family, uint32_t type)
{
	uint32_t eax = 0, esi = 0;
	uint32_t saved_type = 0;

	saved_type = type;
	esi = GameObjectFamilies(family);
	if (MEM32(esi + 0x214u) == 0u)
	{
		eax = MEM32(esi + 4u);
		if (eax != 0u)
			x86_icall(eax, 0x0001DB7Du, 0x0001DB7Fu, 0);
	}
	MEM32(esi + 0x214u) = MEM32(esi + 0x214u) + 1u;
	esi = MEM32(esi + saved_type * 4u + 0x10u);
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
	uint32_t eax = 0, esi = 0;
	uint32_t saved_type = 0;

	saved_type = type;
	esi = GameObjectFamilies(family);
	eax = MEM32(esi + 0x214u);
	if ((int32_t)eax > 0)
	{
		eax--;
		MEM32(esi + 0x214u) = eax;
		if (eax == 0u)
		{
			eax = MEM32(esi + 8u);
			if (eax != 0u)
			{
				x86_icall(eax, 0x0001DBD8u, 0x0001DBDAu, 0);
				*p_edx = g_edx;
			}
		}
	}
	esi = MEM32(esi + saved_type * 4u + 0x10u);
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

/* Reads an object from a file: none (0); one read before from it, by its index; or a new one read by its
   type's load, if the file's versions of its family and type are no newer than theirs, the file then
   moved on to the object's end. Hands back its handle, 0 for none. */
void GameObjectLoad(uint32_t file, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, file_2 = 0, ignored = 0, to = 0;

	file_2 = file;
	g_esp = g_esp - 0x20u;
	to = g_esp;
	file = file_2;
	edi = 0u;
	x86_call(vcFileReadU32_entry, 0x0001DCE6u, 2, file, to);
	*p_edx = g_edx;
	if (MEM32(g_esp) == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x20u;
		*p_eax = eax;
		return;
	}
	to = g_esp + 4u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD04u, 2, file, to);
	ignored = g_edx;
	eax = MEM32(g_esp + 4u);
	if ((int32_t)eax >= 0)
	{
		*p_edx = MEM32(file_2 + 0x20u);
		eax = MEM32(*p_edx + eax * 4u);
		g_esp = g_esp + 0x20u;
		*p_eax = eax;
		return;
	}
	to = g_esp + 8u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD27u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0xCu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD32u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0x1Cu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD3Du, 2, file, to);
	ignored = g_edx;
	file = file_2;
	eax = x86_call(vcFileTell_entry, 0x0001DD43u, 1, file);
	to = (eax + 3u) & ~3u;
	file = file_2;
	x86_call(vcFileSeek_entry, 0x0001DD50u, 2, file, to);
	to = g_esp + 0x10u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD5Bu, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0x14u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD66u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0x18u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0001DD71u, 2, file, to);
	ignored = g_edx;
	ecx = GameObjectFamilies(MEM32(g_esp + 8u));
	ebx = MEM32(g_esp + 0xCu);
	*p_edx = MEM32(ecx + ebx * 4u + 0x10u);
	eax = MEM32(*p_edx + 0x10u);
	if (eax == 0u)
	{
		eax = edi;
		g_esp = g_esp + 0x20u;
		*p_eax = eax;
		return;
	}
	edi = MEM32(g_esp + 0x10u);
	if ((int32_t)edi <= (int32_t)MEM32(ecx + 0x210u))
	{
		ecx = MEM32(g_esp + 0x14u);
		if ((int32_t)ecx <= (int32_t)MEM32(*p_edx + 0x1Cu))
		{
			arg3 = ecx;
			arg2 = edi;
			arg1 = ebx;
			file = file_2;
			eax = x86_icall(eax, 0x0001DDA7u, 0x0001DDA9u, 4, file, arg1, arg2, arg3);
			edi = eax;
			if (edi == 0u)
				edi = 0u;
			to = MEM32(g_esp + 0x18u);
			file = file_2;
			x86_call(vcFileSeek_entry, 0x0001DDBFu, 2, file, to);
			*p_edx = g_edx;
			eax = edi;
			g_esp = g_esp + 0x20u;
			*p_eax = eax;
			return;
		}
	}
	edi = 0u;
	to = MEM32(g_esp + 0x18u);
	file = file_2;
	x86_call(vcFileSeek_entry, 0x0001DDBFu, 2, file, to);
	*p_edx = g_edx;
	eax = edi;
	g_esp = g_esp + 0x20u;
	*p_eax = eax;
}

/* Has an object's type collect what it refers to that has to be saved, unless it is being collected
   already (its flag 4 meanwhile). Hands back what that hands back; 0 with no object. */
uint32_t GameObjectCollect(uint32_t object_handle, uint32_t list)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	object_handle_2 = object_handle;
	ebx = 0u;
	if (object_handle_2 == 0u)
		return object_handle_2;
	edi = MEM32(GameObjectFamilies(((int32_t)object_handle_2 >> 18) & 0x1Fu) + (((int32_t)object_handle_2 >> 11) & 0x7Fu) * 4u + 0x10u);
	esi = (MEM32(edi) + 0x1Cu) * (object_handle_2 & 0x7FFu) + MEM32(edi + 0x24u);
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = MEM32(esi + 0x10u);
		if ((eax & 4u) != 0u)
		{
			eax = 0u;
			return eax;
		}
		MEM32(esi + 0x10u) = eax | 4u;
		eax = MEM32(edi + 0x18u);
		if (eax != 0u)
		{
			arg1 = saved_list;
			arg0 = MEM32(esi);
			eax = x86_icall(eax, 0x0001DE4Du, 0x0001DE4Fu, 2, arg0, arg1);
			ebx = eax;
		}
		MEM32(esi + 0x10u) = MEM32(esi + 0x10u) & ~4u;
		eax = ebx;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Sends an object the destroyed message (0xFFFA) with a flag its state machine may clear to stay alive;
   unless it does, or when forced (then in no state first), its handle's serial is cleared and
   GameObjectsUpdate frees its entry. */
void GameObjectEntryDestroy(uint32_t esi, uint32_t forced, uint32_t type_record, uint32_t entry, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t data = 0, eax = 0, ecx = 0, edx = 0, entry_pointer = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, message = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = type_record;
	MEM32(g_esp + 8u) = entry;
	g_esp = g_esp - 0x18u;
	eax = MEM32(g_esp + 0x20u);
	MEM32(g_esp) = 1u;
	if ((MEM32(eax) & 0x7F800000u) == 0u)
	{
		g_esp = g_esp + 0x18u;
		g_esp = g_esp + 0xCu;
		*p_eax = eax;
		return;
	}
	ecx = MEM32(eax + 4u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = 0u;
	if (ecx != 0u)
	{
		ecx = GameObjectTime;
		MEM16(g_esp + 0x18u) = esi_2;
		MEM32(g_esp + 0x14u) = ecx;
		MEM32(g_esp + 8u) = 0xFFFAu;
		MEM32(g_esp + 0xCu) = esi_2;
		MEM32(g_esp + 0x10u) = *p_edx;
		if (forced != esi_2)
			MEM16(eax + 0xCu) = 0x7FFFu;
		eax = g_esp + 4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		eax = MEM32(g_esp + 0x24u);
		ecx = g_esp + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		type_record = MEM32(g_esp);
		entry_pointer = MEM32(g_esp + 4u);
		message = MEM32(g_esp + 8u);
		data = MEM32(g_esp + 0xCu);
		GameObjectDeliver(type_record, entry_pointer, message, data, &ignored, &ignored_2, p_edx);
		eax = MEM32(g_esp + 0x34u);
		g_esp = g_esp + 0x10u;
	}
	*p_ecx = MEM32(eax);
	if (*p_ecx == GameObjectLastHandle)
	{
		GameObjectLastHandle = esi_2;
		GameObjectLastObject = esi_2;
	}
	if (MEM32(g_esp + 4u) != esi_2 || forced != esi_2)
		MEM32(eax) = MEM32(eax) & 0x807FFFFFu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
}

/* Creates an object of a type of a family: an entry from the type's free list, or a new one (a use of
   the type taken, the pool doubled when full); a handle with the type's next serial; the type's state
   machine, no state, no update, no timer. Given data, sends it the entry made message (0xFFFF) for a new
   entry and the started one (0xFFF9) with the data. Hands back its handle, 0 if the pool is full and may
   not grow. */
void GameObjectCreate(uint32_t family, uint32_t type, uint32_t start_data, uint32_t start_data_size, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t edi = 0, edx_2 = 0;
	uint32_t arg5 = 0, count = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, message_id = 0, ptr = 0, receiver = 0, sender = 0, size = 0;
	uint32_t saved_eax = 0, stack = 0, saved_start_data_size = 0, saved_start_data = 0, saved_type = 0, stack_200000 = 0;

	stack_200000 = family;
	saved_type = type;
	saved_start_data = start_data;
	saved_start_data_size = start_data_size;
	eax = stack_200000;
	ecx = type;
	ebp = MEM32(GameObjectFamilies(eax) + ecx * 4u + 0x10u);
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
				*p_eax = eax;
				*p_ecx = ecx;
				*p_edx = edx;
				return;
			}
			if (edx == 0u)
				stack = 0x10u;
			else
				stack = edx * 2u;
			edx = stack;
			size = MEM32(ebp) + 0x1Cu;
			count = edx;
			g_edx = edx;
			x86_call(crt_calloc, 0x0001DFCBu, 2, count, size);
			eax = g_eax;
			ignored = g_ecx;
			edx = g_edx;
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
				ptr = ecx;
				g_edx = edx;
				x86_call(crt_free, 0x0001DFFEu, 1, ptr);
				ignored_2 = g_eax;
				ignored = g_ecx;
				edx = g_edx;
				eax = saved_eax;
			}
			ecx = saved_type;
			MEM32(ebp + 0x24u) = eax;
			MEM32(ebp + 0x2Cu) = stack;
			eax = stack_200000;
			GameObjectLastHandle = esi;
			GameObjectLastObject = esi;
		}
		edi = MEM16(ebp + 0x28u);
		ebx = ((((((ebx | 0xFFFFFF00u) << 5) | eax) << 7) | ecx) << 11) | (int16_t)edi;
		esi = (MEM32(ebp) + 0x1Cu) * (MEM32(ebp + 0x28u) & 0x7FFu) + MEM32(ebp + 0x24u);
		type = ecx;
		family = eax;
		MEM32(ebp + 0x28u) = MEM32(ebp + 0x28u) + 1u;
		stack_200000 = 0xFFFFu;
		GameObjectTypeUse(family, type);
	}
	else
	{
		ebx = ((((((ebx | 0xFFFFFF00u) << 5) | eax) << 7) | ecx) << 11) | (int16_t)edi;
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
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	esi = saved_start_data;
	if (esi == eax)
	{
		eax = ebx;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	if (stack_200000 != 0xFFF9u)
	{
		if (MEM32(ebp + 0x40u) != ecx)
		{
			edx = saved_start_data_size;
			data_size = edx;
			data = esi;
			receiver = ebx;
			sender = eax;
			message_id = 0xFFFFu;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_2, &ecx, &edx, &esi);
			eax = ebx;
			*p_eax = eax;
			*p_ecx = ecx;
			*p_edx = edx;
			return;
		}
		edi_2 = saved_start_data_size;
		data_size = edi_2;
		data = esi;
		receiver = ebx;
		sender = eax;
		message_id = 0xFFFFu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_2, &ecx, &edx, &esi);
		data_size = edi_2;
		data = esi;
		receiver = ebx;
		sender = 0u;
		message_id = 0xFFF9u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_2, &ecx, &edx, &esi);
		eax = ebx;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	ecx = saved_start_data_size;
	data_size = ecx;
	data = esi;
	receiver = ebx;
	sender = eax;
	message_id = 0xFFF9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_2, &ecx, &edx, &esi);
	eax = ebx;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_edx = edx;
}

/* Destroys an object, unless its state machine keeps it alive (GameObjectEntryDestroy, not forced). */
void GameObjectDestroy(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, edx = 0, entry = 0, esi = 0, forced = 0, type_record = 0;

	edx = handle;
	if (edx != 0u)
	{
		eax = MEM32(GameObjectFamilies(((int32_t)edx >> 18) & 0x1Fu) + (((int32_t)edx >> 11) & 0x7Fu) * 4u + 0x10u);
		esi = edx & 0x7FFu;
		*p_ecx = (MEM32(eax) + 0x1Cu) * esi + MEM32(eax + 0x24u);
		entry = *p_ecx;
		type_record = eax;
		forced = 0u;
		GameObjectEntryDestroy(esi, forced, type_record, entry, p_eax, p_ecx, &edx);
	}
	*p_edx = edx;
}

/* Sends an object's entry the freed message (0xFFFE), in no state, and lets go of the use of its type
   the entry held: the family's and the type's shutdown at their last. */
uint32_t GameObjectEntryDestruct(uint32_t ecx)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0;

	eax = MEM32(ecx);
	edx = GameObjectLastHandle;
	esi = ((int32_t)eax >> 18) & 0x1Fu;
	edi = ((int32_t)eax >> 11) & 0x7Fu;
	ebx = 0u;
	g_esp = g_esp - 0x14u;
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
		arg5 = edx;
		MEM32(g_esp + 0xCu) = edx;
		arg4 = ebx;
		arg3 = g_esp;
		arg2 = 0x7FFFu;
		arg1 = ecx + 0x1Cu;
		arg0 = ecx;
		MEM16(g_esp + 0x10u) = ebx;
		MEM32(g_esp) = 0xFFFEu;
		MEM32(g_esp + 4u) = ebx;
		MEM32(g_esp + 8u) = ebp;
		x86_icall(eax, 0x0001E38Au, 0x0001E38Cu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
		edx = g_edx;
	}
	esi = GameObjectFamilies(esi);
	eax = MEM32(esi + 0x214u);
	if ((int32_t)ebx < (int32_t)eax)
	{
		eax--;
		MEM32(esi + 0x214u) = eax;
		if (eax == ebx)
		{
			eax = MEM32(esi + 8u);
			if (eax != ebx)
			{
				x86_icall(eax, 0x0001E3B3u, 0x0001E3B5u, 0);
				edx = g_edx;
			}
		}
	}
	esi = MEM32(esi + edi * 4u + 0x10u);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0;
	uint32_t saved_esi = 0, stack = 0, stack_C = 0, saved_family = 0;
	uint32_t t1 = 0;

	saved_family = family;
	eax = GameObjectFamilies(family);
	ebp = 0u;
	esi = eax;
	saved_esi = esi;
	stack = 0u;
	if ((int32_t)MEM32(eax + 0x20Cu) <= 0)
	{
		if ((int32_t)ebp < (int32_t)MEM32(esi + 0x214u))
		{
			eax = MEM32(esi + 8u);
			if (eax != ebp)
			{
				x86_icall(eax, 0x0001E63Eu, 0x0001E640u, 0);
				eax = g_eax;
				edx = g_edx;
			}
		}
		MEM32(esi + 0x214u) = ebp;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	ecx = 0x10u;
	stack_C = 0x10u;
	do
	{
		eax = MEM32(ecx + eax);
		if (eax != ebp && (int32_t)ebp < (int32_t)MEM32(eax + 0x3Cu))
		{
			esi = MEM32(ecx + esi);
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
			ignored = g_eax;
			ignored_2 = g_ecx;
			edx = g_edx;
			eax = MEM32(esi + 0x3Cu);
			MEM32(esi + 0x24u) = ebp;
			MEM32(esi + 0x28u) = ebp;
			MEM32(esi + 0x2Cu) = ebp;
			MEM16(esi + 0x30u) = ebx;
			MEM16(esi + 0x32u) = ebx;
			if ((int32_t)ebp < (int32_t)eax)
				MEM32(esi + 0x3Cu) = 1u;
			edi = GameObjectFamilies(saved_family);
			eax = MEM32(edi + 0x214u);
			if ((int32_t)ebp < (int32_t)eax)
			{
				eax--;
				MEM32(edi + 0x214u) = eax;
				if (eax == ebp)
				{
					eax = MEM32(edi + 8u);
					if (eax != ebp)
						x86_icall(eax, 0x0001E5D8u, 0x0001E5DAu, 0);
				}
			}
			edi = MEM32(stack_C + edi);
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
			esi = saved_esi;
		}
		eax = GameObjectFamilies(saved_family);
		ecx += 4u;
		edx = stack + 1u;
		stack = edx;
		stack_C = ecx;
	} while ((int32_t)edx < (int32_t)MEM32(eax + 0x20Cu));
	if ((int32_t)ebp < (int32_t)MEM32(esi + 0x214u))
	{
		eax = MEM32(esi + 8u);
		if (eax != ebp)
		{
			x86_icall(eax, 0x0001E63Eu, 0x0001E640u, 0);
			eax = g_eax;
			edx = g_edx;
		}
	}
	MEM32(esi + 0x214u) = ebp;
	*p_eax = eax;
	*p_edx = edx;
}

/* Creates an object (GameObjectCreate) and adds it to a file's table of the objects read from it, where
   the file's later references find it. Hands back its handle. */
uint32_t GameObjectCreateInFile(uint32_t file, uint32_t family, uint32_t type, uint32_t data, uint32_t size)
{
	uint32_t data_2 = 0, eax = 0, edx = 0, esi = 0, family_2 = 0, family_3 = 0, handle = 0, ignored = 0, start_data = 0, start_data_size = 0, type_2 = 0, type_3 = 0;
	uint32_t saved_file = 0;

	saved_file = file;
	data_2 = data;
	type_2 = type;
	start_data_size = size;
	family_2 = family;
	start_data = data_2;
	type_3 = type_2;
	family_3 = family_2;
	GameObjectCreate(family_3, type_3, start_data, start_data_size, &eax, &ignored, &edx);
	esi = eax;
	if (esi != 0u)
	{
		handle = esi;
		file = saved_file;
		g_edx = edx;
		x86_call(vcFileAddObject_entry, 0x0001E6CEu, 2, file, handle);
	}
	eax = esi;
	return eax;
}

/* At a level's end: drops every timed event, releases all the AIs and destroys the nodes of the movement
   pattern figures. */
void LevelAIShutdown(uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t pool = 0;

	*p_edi = TimedEventsDeactivateAll(*p_edi);
	pool = EntityAIs_VA;
	EntityAIPoolReleaseAll(pool);
	*p_eax = MovementPatternFigureNodesDestroy();
}

/* A screen's first draw pass, before the 3D scene: tells each of its visible elements to draw (message
   0x2EE0). */
void ScreenDrawElementsUnderScene(uint32_t ebx, uint32_t object_handle, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, element_handle = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = object_handle;
	eax = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x10u);
	if (edi_2 != eax)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	MEM32(g_esp + 0x10u) = edi_2;
	esi_2 = eax + 0x24u;
	ebx_2 = 0x40u;
	do
	{
		eax = MEM32(esi_2);
		if (eax != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			element_handle = MEM32(g_esp);
			eax = ScreenElementIsVisible(element_handle);
			g_esp = g_esp + 4u;
			if (eax != 0u)
			{
				ecx = MEM32(esi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 4u;
				eax = g_esp + 0x14u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x2EE0u;
				message_id = MEM32(g_esp);
				sender = MEM32(g_esp + 4u);
				receiver = MEM32(g_esp + 8u);
				data = MEM32(g_esp + 0xCu);
				data_size = MEM32(g_esp + 0x10u);
				arg5 = 0u;
				GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi_2);
				g_esp = g_esp + 0x14u;
			}
		}
		esi_2 += 4u;
		t1 = ebx_2;
		ebx_2 = t1 - 1u;
	} while (t1 != 1u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* A screen's second draw pass, after the 3D scene: tells each of its visible elements to draw over it
   (message 0x2EE1). */
void ScreenDrawElementsOverScene(uint32_t ebx, uint32_t parent, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, element_handle = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = parent;
	eax = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	edi_2 = MEM32(g_esp + 0x10u);
	if (edi_2 != eax)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	MEM32(g_esp + 0x10u) = edi_2;
	esi_2 = eax + 0x24u;
	ebx_2 = 0x40u;
	do
	{
		eax = MEM32(esi_2);
		if (eax != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			element_handle = MEM32(g_esp);
			eax = ScreenElementIsVisible(element_handle);
			g_esp = g_esp + 4u;
			if (eax != 0u)
			{
				ecx = MEM32(esi_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 4u;
				eax = g_esp + 0x14u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x2EE1u;
				message_id = MEM32(g_esp);
				sender = MEM32(g_esp + 4u);
				receiver = MEM32(g_esp + 8u);
				data = MEM32(g_esp + 0xCu);
				data_size = MEM32(g_esp + 0x10u);
				arg5 = 0u;
				GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi_2);
				g_esp = g_esp + 0x14u;
			}
		}
		esi_2 += 4u;
		t1 = ebx_2;
		ebx_2 = t1 - 1u;
	} while (t1 != 1u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Places the camera at the node the view follows. */
void PlayerViewUpdateFromNode(uint32_t object, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, entity_handle = 0, gun_text_slot = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix_2 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, position_2 = 0;
	uint32_t saved_position = 0, saved_matrix = 0;

	saved_matrix = matrix;
	saved_position = position;
	player_handle = PlayerView_player_handle(object);
	ecx = GameObjectLastHandle;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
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
			position_2 = saved_position;
			matrix_2 = saved_matrix;
			gun_text_slot = PlayerView_gun_text_slot(object);
			handle = MEM32(eax + 0x194u);
			SceneObjectGetAttachedTransform(handle, gun_text_slot, matrix_2, position_2, &ignored_3, &ignored);
		}
		return;
	}
	player_handle_3 = PlayerView_player_handle(object);
	if (player_handle_3 != ecx)
	{
		player_handle_2 = player_handle_3;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = player_2;
	entity_handle = Player_entity_handle(player);
	GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		position_2 = saved_position;
		matrix_2 = saved_matrix;
		gun_text_slot = PlayerView_gun_text_slot(object);
		handle = MEM32(eax + 0x194u);
		SceneObjectGetAttachedTransform(handle, gun_text_slot, matrix_2, position_2, &ignored_3, &ignored);
	}
}

/* Works out how the chase camera swings toward the unit's locked target. */
void CameraSwingTowardTarget(uint32_t eax, uint32_t direction)
{
	uint32_t a = 0, b = 0, dead_zone = 0, direction_2 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, object_handle = 0, offset = 0, out = 0, pitch = 0, ramp = 0, roll = 0, vector = 0, vector_2 = 0, vector_3 = 0;
	uint32_t saved_direction = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA4u;
	saved_direction = direction;
	eax_2 = MEM32(eax + 8u);
	ebp = direction;
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	eax_2 = MEM32(edi + 0x44u);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	entity = esi;
	entity_handle = MEM32(edi + 0x44u);
	ObjectGetTargetHandle(entity_handle, entity, &eax_2, &ignored);
	if (eax_2 != 0u)
	{
		vector_2 = g_esp + 0x1Cu;
		object_handle = eax_2;
		eax_2 = ObjectHandleGetPosition(object_handle, vector_2);
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0xA4u;
			return;
		}
		MEM32(g_esp + 8u) = esi + 8u;
		MEM32(g_esp + 0xCu) = g_esp + 0x1Cu;
		MEM32(g_esp + 0x34u) = g_esp + 0x10u;
		ebx = MEM32(g_esp + 0xCu);
		ecx = MEM32(g_esp + 8u);
		eax_2 = MEM32(g_esp + 0x34u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		vector = g_esp + 0x10u;
		VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
		direction_2 = ebp;
		matrix = g_esp + 0x5Cu;
		OrthonormalBasisBuildFromDirection(matrix, direction_2, &ignored_3, &ignored, &ebp);
		vector_3 = g_esp + 0x10u;
		matrix_2 = g_esp + 0x5Cu;
		out = g_esp + 0x28u;
		Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector_3, &ignored_3, &ignored);
		pitch = g_esp;
		heading = g_esp + 4u;
		matrix = g_esp + 0x28u;
		MatrixGetPitchHeading(matrix, heading, pitch);
		edx = MEM32(esi);
		offset = MEM32(g_esp + 4u);
		ramp = MEM32(MEM32(edx + 0xDCu));
		dead_zone = MEM32(MEM32(edx + 0xD8u));
		f0 = CameraSwingForAngle(dead_zone, ramp, offset);
		MEMF(g_esp + 4u) = (float)f0;
		offset = MEM32(g_esp);
		ramp = MEM32(MEM32(edx + 0xE4u));
		dead_zone = MEM32(MEM32(edx + 0xE0u));
		f0 = CameraSwingForAngle(dead_zone, ramp, offset);
		MEMF(g_esp) = (float)f0;
		MEM32(g_esp + 0xCu) = g_esp + 0x10u;
		ebx = MEM32(g_esp + 0xCu);
		ecx = saved_direction;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(g_esp + 8u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		if (FLOAT_AT(g_esp + 8u) < 0.0f)
			MEM32(g_esp) = 0u;
		roll = 0u;
		pitch = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		out = g_esp + 0x80u;
		MatrixSetEulerAngles(out, heading, pitch, roll);
		b = g_esp + 0x80u;
		a = g_esp + 0x5Cu;
		out = g_esp + 0x38u;
		Matrix3x3Multiply(out, a, b);
		eax_2 = MEM32(g_esp + 0x4Cu);
		ecx = MEM32(g_esp + 0x58u);
		MEM32(ebp) = MEM32(g_esp + 0x40u);
		MEM32(ebp + 4u) = eax_2;
		MEM32(ebp + 8u) = ecx;
	}
	g_esp = g_esp + 0xA4u;
}

/* Places the camera for the versus winner: ahead of the unit, looking back at it. */
uint32_t PlayerViewUpdateWinner(uint32_t ebp, uint32_t view, uint32_t matrix, uint32_t position)
{
	uint32_t camera_object = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, eye = 0, handle = 0, ignored = 0, ignored_2 = 0, target = 0, up = 0;
	uint32_t stack_1C = 0, saved_edi = 0, saved_position = 0, saved_matrix = 0, saved_view = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	saved_view = view;
	saved_matrix = matrix;
	saved_position = position;
	esi = saved_view;
	eax = MEM32(esi + 8u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	eax = MEM32(eax + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = MEM32(eax + 0x38u);
		MEM32(g_esp + 4u) = MEM32(eax + 0x44u);
		edx = saved_position;
		f0 = FLOAT_AT(edx + 4u);
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 8u) = MEM32(eax + 0x50u);
		MEMF(edx + 4u) = (float)x87_round(f0 + 5.0);
		edi = eax + 8u;
		MEM32(g_esp + 0xCu) = 0u;
		MEM32(g_esp + 0x10u) = 0x3F800000u;
		MEM32(g_esp + 0x14u) = 0u;
		stack_1C = g_esp;
		saved_edi = edi;
		ebx = stack_1C;
		ecx = saved_edi;
		eax = saved_position;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x41F00000u));
		t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x41F00000u)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x41F00000u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
		up = g_esp + 0xCu;
		target = edi;
		eye = edx;
		camera_object = MEM32(esi);
		ebp = CameraBuildLookAt(ebp, camera_object, eye, target, up);
		eax = saved_matrix;
		MEM32(eax) = MEM32(MEM32(esi) + 0xCu);
		MEM32(eax + 4u) = MEM32(MEM32(esi) + 0x10u);
		MEM32(eax + 8u) = MEM32(MEM32(esi) + 0x14u);
		MEM32(eax + 0xCu) = MEM32(MEM32(esi) + 0x18u);
		MEM32(eax + 0x10u) = MEM32(MEM32(esi) + 0x1Cu);
		MEM32(eax + 0x14u) = MEM32(MEM32(esi) + 0x20u);
		MEM32(eax + 0x18u) = MEM32(MEM32(esi) + 0x24u);
		MEM32(eax + 0x1Cu) = MEM32(MEM32(esi) + 0x28u);
		MEM32(eax + 0x20u) = MEM32(MEM32(esi) + 0x2Cu);
	}
	g_esp = g_esp + 0x18u;
	return ebp;
}

/* Works out the chase view behind the unit: swings toward a locked target, smooths the motion and pulls
   in front of scenery; a double press of black resets it. */
void CameraUpdateView(uint32_t view, uint32_t arg1, uint32_t position, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t angle = 0, base = 0, direction = 0, direction_2 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, filter = 0, handle = 0, hit = 0, hit_position = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, out = 0, position_2 = 0, ray = 0, scale = 0, trace = 0, vector = 0;
	uint32_t t1 = 0, t10 = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x10u;
	MEM32(g_esp + 4u) = view;
	MEM32(g_esp + 8u) = arg1;
	MEM32(g_esp + 0xCu) = position;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0x14Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 0x15Cu);
	eax = MEM32(esi_2 + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		edi_2 = GameObjectLastObject;
	eax = MEM32(edi_2 + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebp_2 = eax;
		g_esp = g_esp + 4u;
	}
	else
		ebp_2 = GameObjectLastObject;
	ebx_2 = 0u;
	if (ebp_2 != 0u)
	{
		if (vcPad_twice_black(vcPads(MEM32(edi_2 + 0x4Cu))) != ebx_2)
		{
			MEM32(esi_2 + 0x300u) = ebx_2;
			MEM32(esi_2 + 0x304u) = ebx_2;
			MEM32(esi_2 + 0xCu) = ebx_2;
			MEM32(esi_2 + 0x10u) = ebx_2;
			MEM32(esi_2 + 0x14u) = ebx_2;
			MEM32(esi_2 + 0x2F8u) = ebx_2;
		}
		f0 = FLOAT_AT(ebp_2 + 0x44u);
		eax = MEM32(ebp_2 + 0x4Cu);
		ecx = MEM32(ebp_2 + 0x34u);
		MEMF(g_esp + 0x2Cu) = (float)f0;
		edx = MEM32(ebp_2 + 0x40u);
		MEM32(g_esp + 0x3Cu) = eax;
		MEM32(g_esp + 0x34u) = ecx;
		ecx = MEM32(ebp_2 + 0x38u);
		MEM32(g_esp + 0x38u) = edx;
		edx = MEM32(ebp_2 + 0x50u);
		MEM32(g_esp + 0xA4u) = ebx_2;
		MEM32(g_esp + 0xA8u) = ebx_2;
		MEM32(g_esp + 0xACu) = ebx_2;
		MEM32(g_esp + 0xB0u) = ebx_2;
		MEM32(g_esp + 0xB4u) = 0u;
		MEM32(g_esp + 0xB8u) = 0u;
		MEM32(g_esp + 0xBCu) = 0u;
		MEM32(g_esp + 0xC0u) = 0u;
		MEM32(g_esp + 0xC4u) = 0u;
		MEM32(g_esp + 0xC8u) = 0u;
		MEM32(g_esp + 0xCCu) = 0u;
		MEM32(g_esp + 0x28u) = ecx;
		MEM32(g_esp + 0x30u) = edx;
		MEM32(g_esp + 0x10u) = 0x3F800000u;
		if (!(f0 > 0.0f))
			MEM32(g_esp + 0x10u) = 0xBF800000u;
		ecx = MEM32(ebp_2 + 0xCu);
		edx = MEM32(ebp_2 + 0x10u);
		MEM32(g_esp + 0x14u) = MEM32(ebp_2 + 8u);
		t1 = MEM32(ebp_2 + 0x218u);
		MEM32(g_esp + 0x18u) = ecx;
		MEM32(g_esp + 0x1Cu) = edx;
		if (t1 != ebx_2)
		{
			f0 = FLOAT_AT(g_esp + 0x10u);
			MEM32(esi_2 + 0x18u) = ebx_2;
			f0 = x87_round(x87_round(f0 * 1.8e+02) + FLOAT_AT(esi_2 + 0x338u));
			MEMF(esi_2 + 0x338u) = (float)f0;
			if (f0 > 1.8e+02)
			{
				f0 = FLOAT_AT(esi_2 + 0x338u);
				do
				{
					f0 = x87_round(f0 - 3.6e+02);
				} while (f0 > 1.8e+02);
				MEMF(esi_2 + 0x338u) = (float)f0;
			}
			if (FLOAT_AT(esi_2 + 0x338u) < -1.8e+02)
			{
				f0 = FLOAT_AT(esi_2 + 0x338u);
				do
				{
					f0 = x87_round(f0 + 3.6e+02);
				} while (f0 < -1.8e+02);
				MEMF(esi_2 + 0x338u) = (float)f0;
			}
			MEM32(ebp_2 + 0x218u) = ebx_2;
		}
		if (FLOAT_AT(esi_2 + 0x338u) == 0.0f)
		{
			edx = MEM32(g_esp + 0x3Cu);
			f0 = x87_round(FLOAT_AT(esi_2 + 0x2F4u) + 4.1f);
			x86_rep_stos32(g_esp + 0xA4u, 0u, 0xBu);
			MEMF(g_esp + 0xA0u) = (float)f0;
			eax = MEM32(g_esp + 0x34u);
			MEM32(g_esp + 0x98u) = MEM32(g_esp + 0x38u);
			ecx = MEM32(g_esp + 0x18u);
			MEM32(g_esp + 0x9Cu) = edx;
			edx = MEM32(g_esp + 0x1Cu);
			MEM32(g_esp + 0x8Cu) = ecx;
			MEM32(g_esp + 0x94u) = eax;
			eax = MEM32(g_esp + 0x14u);
			ecx = g_esp + 0xA4u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x94u) = edx;
			MEM32(g_esp + 0x8Cu) = eax;
			eax = MEM32(ebp_2 + 0x194u);
			edx = g_esp + 0x8Cu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0xB0u) = eax;
			MEM32(g_esp + 0xB8u) = 0x19FD5u;
			ray = MEM32(g_esp);
			filter = MEM32(g_esp + 4u);
			hit = MEM32(g_esp + 8u);
			SceneHitTreeRaycast(ray, filter, hit, &eax, &ecx);
			g_esp = g_esp + 0xCu;
			edx = g_esp + 0x14u;
			if (eax == 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(esi_2 + 0x2F4u);
				ecx = g_esp + 0x38u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				eax = g_esp + 0x20u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
			}
			else
			{
				f0 = FLOAT_AT(g_esp + 0xB4u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				eax = g_esp + 0x38u;
				ecx = g_esp + 0x18u;
				MEMF(g_esp) = (float)x87_round(f0 - 4.1f);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
			}
			out = MEM32(g_esp);
			base = MEM32(g_esp + 4u);
			vector = MEM32(g_esp + 8u);
			scale = MEM32(g_esp + 0xCu);
			VectorScaleAdd(out, base, vector, scale, &ignored_3, &ignored);
			g_esp = g_esp + 0x10u;
		}
		else
		{
			f0 = FLOAT_AT(esi_2 + 0x338u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			eax = g_esp + 0x38u;
			ecx = g_esp + 0x18u;
			edx = g_esp + 0x18u;
			MEMF(g_esp) = (float)x87_round(x87_cos(x87_round(f0 * 0.017453292f)) * FLOAT_AT(esi_2 + 0x2F4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			out = MEM32(g_esp);
			base = MEM32(g_esp + 4u);
			vector = MEM32(g_esp + 8u);
			scale = MEM32(g_esp + 0xCu);
			VectorScaleAdd(out, base, vector, scale, &ignored_3, &ignored);
			g_esp = g_esp + 0x10u;
			if (fabs(FLOAT_AT(esi_2 + 0x338u)) > 9e+01)
				MEMF(esi_2 + 0x2ECu) = (float)x87_round(x87_round(6.0 - FLOAT_AT(g_esp + 0x10u)) + FLOAT_AT(esi_2 + 0x2ECu));
		}
		ecx = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		eax = esi_2;
		direction = MEM32(g_esp);
		CameraSwingTowardTarget(eax, direction);
		f0 = x87_round(FLOAT_AT(esi_2 + 0x300u) * 0.017453292f);
		edx = g_esp + 0x68u;
		MEM32(g_esp + 0xD4u) = 0x3F800000u;
		MEM32(g_esp + 0xD8u) = 0u;
		MEMF(g_esp) = (float)f0;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		MEM32(g_esp + 0xE0u) = 0u;
		MEM32(g_esp + 0xE4u) = 0u;
		MEM32(g_esp + 0xE8u) = 0x3F800000u;
		MEM32(g_esp + 0xECu) = 0u;
		MEM32(g_esp + 0xF0u) = 0u;
		MEM32(g_esp + 0xF4u) = 0u;
		MEM32(g_esp + 0xF8u) = 0x3F800000u;
		MEM32(g_esp + 0x6Cu) = 0x3F800000u;
		MEM32(g_esp + 0x70u) = 0u;
		MEM32(g_esp + 0x74u) = 0u;
		MEM32(g_esp + 0x78u) = 0u;
		MEM32(g_esp + 0x7Cu) = 0x3F800000u;
		MEM32(g_esp + 0x80u) = 0u;
		MEM32(g_esp + 0x84u) = 0u;
		MEM32(g_esp + 0x88u) = 0u;
		MEM32(g_esp + 0x8Cu) = 0x3F800000u;
		matrix = MEM32(g_esp);
		angle = MEM32(g_esp + 4u);
		MatrixRotateY(matrix, angle);
		g_esp = g_esp + 4u;
		eax = g_esp + 0xD4u;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(esi_2 + 0x304u) * 0.017453292f);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		matrix = MEM32(g_esp);
		angle = MEM32(g_esp + 4u);
		MatrixRotateX(matrix, angle);
		ecx = g_esp + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edi_2 = ebp_2 + 0x30u;
		edx = g_esp + 0x58u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		out = MEM32(g_esp);
		matrix_2 = MEM32(g_esp + 4u);
		vector = MEM32(g_esp + 8u);
		Matrix3x3MultiplyVectorTransposed(out, matrix_2, vector, &ignored_3, &ignored);
		eax = g_esp + 0x60u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0xE8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		out = MEM32(g_esp);
		matrix_2 = MEM32(g_esp + 4u);
		vector = MEM32(g_esp + 8u);
		Matrix3x3MultiplyVector(out, matrix_2, vector);
		eax = g_esp + 0x48u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x88u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x74u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		out = MEM32(g_esp);
		matrix_2 = MEM32(g_esp + 4u);
		vector = MEM32(g_esp + 8u);
		Matrix3x3MultiplyVector(out, matrix_2, vector);
		eax = g_esp + 0x78u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x58u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		out = MEM32(g_esp);
		matrix_2 = MEM32(g_esp + 4u);
		vector = MEM32(g_esp + 8u);
		Matrix3x3MultiplyVector(out, matrix_2, vector);
		g_esp = g_esp + 0x38u;
		if (FLOAT_AT(esi_2 + 0x338u) != 0.0f)
		{
			edx = MEM32(g_esp + 0x28u);
			f0 = x87_round(fabs(FLOAT_AT(esi_2 + 0x338u)) * 0.01308997f);
			ecx = MEM32(g_esp + 0x30u);
			MEM32(g_esp + 0x50u) = MEM32(g_esp + 0x2Cu);
			MEM32(g_esp + 0x4Cu) = edx;
			MEM32(g_esp + 0x54u) = ecx;
			f0 = x87_round(FLOAT_AT(esi_2 + 0x338u) - x87_round(x87_round(x87_sin(f0) * x87_round(FLOAT_AT(g_esp + 0x10u) - 0.1f)) * 1e+01));
			MEMF(esi_2 + 0x338u) = (float)f0;
			if (x87_round(FLOAT_AT(g_esp + 0x10u) * f0) < 1.0)
				MEM32(esi_2 + 0x338u) = ebx_2;
			f0 = FLOAT_AT(esi_2 + 0x338u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x68u;
			MEM32(g_esp + 0x68u) = 0x3F800000u;
			MEM32(g_esp + 0x6Cu) = 0u;
			MEMF(g_esp) = (float)x87_round(f0 * 0.017453292f);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 0x74u) = 0u;
			MEM32(g_esp + 0x78u) = 0u;
			MEM32(g_esp + 0x7Cu) = 0x3F800000u;
			MEM32(g_esp + 0x80u) = 0u;
			MEM32(g_esp + 0x84u) = 0u;
			MEM32(g_esp + 0x88u) = 0u;
			MEM32(g_esp + 0x8Cu) = 0x3F800000u;
			matrix = MEM32(g_esp);
			angle = MEM32(g_esp + 4u);
			MatrixRotateY(matrix, angle);
			eax = g_esp + 0x54u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			ecx = g_esp + 0x70u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			out = MEM32(g_esp);
			matrix_2 = MEM32(g_esp + 4u);
			vector = MEM32(g_esp + 8u);
			Matrix3x3MultiplyVector(out, matrix_2, vector);
			g_esp = g_esp + 0x14u;
		}
		eax = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		view = MEM32(g_esp);
		position_2 = MEM32(g_esp + 4u);
		CameraUpdateHistoryAndSmoothing(view, position_2);
		ecx = g_esp + 0x30u;
		edx = g_esp + 0x48u;
		g_esp = g_esp + 8u;
		MEM32(g_esp + 0x10u) = 0xBF800000u;
		MEM32(g_esp + 0x20u) = ecx;
		MEM32(g_esp + 0x24u) = edx;
		ebx_2 = MEM32(g_esp + 0x20u);
		eax = MEM32(g_esp + 0x24u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x10u));
		t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x10u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x10u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		MEM32(g_esp + 0x20u) = MEM32(esi_2 + 0x2ECu);
		MEM32(g_esp + 0x10u) = g_esp + 0x40u;
		MEM32(g_esp + 0x24u) = g_esp + 0x14u;
		ebx_2 = MEM32(g_esp + 0x10u);
		ecx = MEM32(g_esp + 0x24u);
		eax = MEM32(g_esp + 0x168u);
		t3 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x20u));
		t4 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x20u)) + FLOAT_AT(ecx));
		t5 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x20u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t3 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t4;
		MEMF(eax + 4u) = (float)t5;
		MEM32(g_esp + 0x20u) = MEM32(esi_2 + 0x2F0u);
		MEM32(g_esp + 0x24u) = g_esp + 0x34u;
		ebx_2 = MEM32(g_esp + 0x24u);
		ecx = MEM32(g_esp + 0x168u);
		eax = MEM32(g_esp + 0x168u);
		t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x20u));
		t7 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x20u)) + FLOAT_AT(ecx));
		t8 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x20u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t7;
		MEMF(eax + 4u) = (float)t8;
		eax = MEM32(g_esp + 0x18u);
		ecx = MEM32(g_esp + 0x1Cu);
		MEM32(g_esp + 0xF4u) = MEM32(g_esp + 0x14u);
		MEM32(g_esp + 0xF8u) = eax;
		MEM32(g_esp + 0xFCu) = ecx;
		MEM32(g_esp + 0x100u) = 0x40800000u;
		MEM32(g_esp + 0x14Cu) = 0u;
		MEM32(g_esp + 0x150u) = 0u;
		MEM32(g_esp + 0x154u) = 0u;
		MEM32(g_esp + 0x24u) = g_esp + 0x14u;
		MEM32(g_esp + 0x20u) = g_esp + 0x104u;
		ebx_2 = MEM32(g_esp + 0x168u);
		ecx = MEM32(g_esp + 0x24u);
		eax = MEM32(g_esp + 0x20u);
		f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
		t9 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t9;
		ecx = MEM32(ebp_2 + 0x194u);
		edx = g_esp + 0xF4u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		MEM32(g_esp + 0x118u) = ecx;
		MEM32(g_esp + 0x11Cu) = 0x19FD1u;
		MEM32(g_esp + 0x120u) = 0xFFFFFFFFu;
		MEM32(g_esp + 0x124u) = 0u;
		trace = MEM32(g_esp);
		hit_position = MEM32(g_esp + 4u);
		eax = SceneSweepSphere(trace, hit_position);
		t10 = eax;
		g_esp = g_esp + 8u;
		eax = MEM32(g_esp + 0x168u);
		if (t10 != 0u)
			MEM32(eax) = MEM32(g_esp + 0xF4u);
		ecx = MEM32(g_esp + 0xFCu);
		MEM32(eax + 4u) = MEM32(g_esp + 0xF8u);
		edx = g_esp + 0x28u;
		MEM32(eax + 8u) = ecx;
		eax = MEM32(g_esp + 0x164u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		matrix = MEM32(g_esp);
		direction_2 = MEM32(g_esp + 4u);
		OrthonormalBasisBuildFromDirection(matrix, direction_2, &ignored_3, &ignored, &ebp_2);
		g_esp = g_esp + 8u;
	}
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x14Cu;
	g_esp = g_esp + 0x10u;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Places the camera for the sniper view: just behind the gun node, pitched by gun_tilt and smoothed. */
void PlayerViewUpdateSniper(uint32_t edi, uint32_t matrix, uint32_t position)
{
	uint32_t camera_object = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, eye = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix_2 = 0, out = 0, pitch = 0, position_2 = 0, roll = 0, slot = 0, target = 0, up = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, saved_position = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x48u;
	saved_position = position;
	eax = MEM32(edi + 8u);
	ecx = GameObjectLastHandle;
	ebp = matrix;
	if (eax != ecx)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
	{
		esi = GameObjectLastObject;
		eax = esi;
	}
	if (MEM32(eax + 0x44u) != ecx)
	{
		edx = MEM32(edi + 8u);
		if (edx != ecx)
		{
			handle = edx;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = esi;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = esi;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0x3F800000u;
	MEM32(g_esp + 0x20u) = 0u;
	if (eax != 0u && MEM32(eax + 0xA4u) == 0u)
	{
		position_2 = saved_position;
		matrix_2 = g_esp + 0x24u;
		slot = MEM32(edi + 0x2FCu);
		handle = MEM32(eax + 0x194u);
		SceneObjectGetAttachedTransform(handle, slot, matrix_2, position_2, &ignored_3, &ignored);
		matrix = g_esp + 0x24u;
		f0 = MatrixGetForwardHeading(matrix);
		stack_54 = float_to_bits((float)f0);
		roll = 0u;
		pitch = MEM32(edi + 0x2F8u);
		heading = stack_54;
		out = g_esp + 0x24u;
		MatrixSetEulerAngles(out, heading, pitch, roll);
		ecx = MEM32(g_esp + 0x2Cu);
		edx = MEM32(g_esp + 0x38u);
		MEM32(g_esp + 8u) = MEM32(g_esp + 0x44u);
		esi = g_esp;
		eax = edi;
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 4u) = edx;
		VectorListAddAverage(eax, esi);
		stack_4C = g_esp;
		stack = g_esp + 0xCu;
		ebx = stack_4C;
		ecx = saved_position;
		eax = stack;
		t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xC1100000u));
		t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0xC1100000u)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xC1100000u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t2;
		MEMF(eax + 4u) = (float)t3;
		edx = saved_position;
		ecx = MEM32(g_esp + 0x10u);
		MEM32(edx) = MEM32(g_esp + 0xCu);
		eax = MEM32(g_esp + 0x14u);
		MEM32(edx + 4u) = ecx;
		MEM32(edx + 8u) = eax;
		stack_54 = g_esp;
		stack = g_esp + 0xCu;
		ebx = stack_54;
		ecx = saved_position;
		eax = stack;
		t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x447A0000u));
		t5 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x447A0000u)) + FLOAT_AT(ecx));
		t6 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x447A0000u)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t4 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t5;
		MEMF(eax + 4u) = (float)t6;
		up = g_esp + 0x18u;
		target = g_esp + 0xCu;
		eye = edx;
		camera_object = MEM32(edi);
		ebp = CameraBuildLookAt(ebp, camera_object, eye, target, up);
		MEM32(ebp) = MEM32(MEM32(edi) + 0xCu);
		MEM32(ebp + 4u) = MEM32(MEM32(edi) + 0x10u);
		MEM32(ebp + 8u) = MEM32(MEM32(edi) + 0x14u);
		MEM32(ebp + 0xCu) = MEM32(MEM32(edi) + 0x18u);
		MEM32(ebp + 0x10u) = MEM32(MEM32(edi) + 0x1Cu);
		MEM32(ebp + 0x14u) = MEM32(MEM32(edi) + 0x20u);
		MEM32(ebp + 0x18u) = MEM32(MEM32(edi) + 0x24u);
		MEM32(ebp + 0x1Cu) = MEM32(MEM32(edi) + 0x28u);
		MEM32(ebp + 0x20u) = MEM32(MEM32(edi) + 0x2Cu);
	}
	g_esp = g_esp + 0x48u;
}

/* Moves the camera from the gun node back to the chase view over the time the unit takes to leave
   sniper. */
void PlayerViewUpdateOutOfSniper(uint32_t matrix, uint32_t position, uint32_t *p_ebx, uint32_t *p_player_view)
{
	uint32_t player_view = *p_player_view;
	uint32_t arg1 = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix_2 = 0, player = 0, player_handle = 0, player_handle_2 = 0, player_view_2 = 0, position_2 = 0, position_3 = 0, slot = 0, vector = 0;
	uint32_t stack = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, saved_ebx = 0, saved_position = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0;

	g_esp = g_esp - 0x84u;
	saved_position = position;
	player_handle = PlayerView_player_handle(player_view);
	ecx = GameObjectLastHandle;
	ebp = matrix;
	if (player_handle != ecx)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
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
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = edi;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		edi = entity;
	}
	if (edi == 0u)
	{
		g_esp = g_esp + 0x84u;
		*p_player_view = player_view;
		return;
	}
	position_2 = g_esp + 0x30u;
	arg1 = g_esp + 0x60u;
	player_view_2 = player_view;
	CameraUpdateView(player_view_2, arg1, position_2, p_ebx, &ebp, &player_view, &edi);
	ecx = MEM32(g_esp + 0x74u);
	edx = MEM32(g_esp + 0x80u);
	MEM32(g_esp) = MEM32(g_esp + 0x68u);
	eax = MEM32(player_view + 0x340u);
	MEM32(g_esp + 4u) = ecx;
	MEM32(g_esp + 8u) = edx;
	if (eax == 0u)
	{
		direction = g_esp;
		matrix = ebp;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &ebp);
		g_esp = g_esp + 0x84u;
		*p_player_view = player_view;
		return;
	}
	saved_ebx = *p_ebx;
	position_3 = g_esp + 0x18u;
	matrix_2 = g_esp + 0x3Cu;
	slot = MEM32(player_view + 0x2FCu);
	handle = MEM32(edi + 0x194u);
	SceneObjectGetAttachedTransform(handle, slot, matrix_2, position_3, &ignored_3, &ignored);
	eax = MEM32(g_esp + 0x50u);
	ecx = MEM32(g_esp + 0x5Cu);
	MEM32(g_esp + 0xCu) = MEM32(g_esp + 0x44u);
	MEM32(g_esp + 0x10u) = eax;
	MEM32(g_esp + 0x14u) = ecx;
	stack_90 = g_esp + 0xCu;
	stack_8C = g_esp + 0x18u;
	stack = g_esp + 0x18u;
	ebx = stack_90;
	ecx = stack_8C;
	eax = stack;
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xC1100000u));
	t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0xC1100000u)) + FLOAT_AT(ecx));
	t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xC1100000u)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t2;
	MEMF(eax + 4u) = (float)t3;
	edx = vcGameTime - MEM32(player_view + 0x33Cu);
	stack_90 = edx;
	f0 = (double)(int32_t)stack_90;
	if ((int32_t)edx < 0)
		f0 = x87_round(f0 + 4.2949673e+09f);
	f1 = (double)(int32_t)MEM32(player_view + 0x340u);
	if ((int32_t)MEM32(player_view + 0x340u) < 0)
		f1 = x87_round(f1 + 4.2949673e+09f);
	f0 = x87_round(f0 / f1);
	stack_94 = float_to_bits((float)f0);
	if (!(f0 < 0.0f))
	{
		if (x87_float(stack_94) > 1.0)
			stack_94 = 0x3F800000u;
	}
	else
		stack_94 = 0u;
	stack_90 = g_esp + 0x30u;
	stack_8C = g_esp + 0x18u;
	ebx = stack_8C;
	ecx = stack_90;
	eax = saved_position;
	t4 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u));
	t5 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(stack_94));
	t6 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(stack_94));
	t7 = x87_round(t4 * x87_float(stack_94));
	t8 = x87_round(t5 + FLOAT_AT(ebx));
	t9 = x87_round(t6 + FLOAT_AT(ebx + 4u));
	t10 = x87_round(t7 + FLOAT_AT(ebx + 8u));
	MEMF(eax) = (float)t8;
	MEMF(eax + 4u) = (float)t9;
	MEMF(eax + 8u) = (float)t10;
	stack_8C = g_esp;
	stack = g_esp + 0xCu;
	stack_90 = g_esp + 0x24u;
	ebx = stack;
	ecx = stack_8C;
	eax = stack_90;
	t11 = x87_round(FLOAT_AT(ecx + 8u) - FLOAT_AT(ebx + 8u));
	t12 = x87_round(x87_round(FLOAT_AT(ecx) - FLOAT_AT(ebx)) * x87_float(stack_94));
	t13 = x87_round(x87_round(FLOAT_AT(ecx + 4u) - FLOAT_AT(ebx + 4u)) * x87_float(stack_94));
	t14 = x87_round(t11 * x87_float(stack_94));
	t15 = x87_round(t12 + FLOAT_AT(ebx));
	t16 = x87_round(t13 + FLOAT_AT(ebx + 4u));
	t17 = x87_round(t14 + FLOAT_AT(ebx + 8u));
	MEMF(eax) = (float)t15;
	MEMF(eax + 4u) = (float)t16;
	MEMF(eax + 8u) = (float)t17;
	vector = g_esp + 0x24u;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
	direction = g_esp + 0x24u;
	matrix = ebp;
	OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &ebp);
	*p_ebx = saved_ebx;
	g_esp = g_esp + 0x84u;
	*p_player_view = player_view;
}

/* Gives a confirm dialog its message and makes the box and what is in it tall enough for it. */
void GameObjectSetTextAndLayout(uint32_t screen_handle, uint32_t text)
{
	uint8_t edx = 0;
	uint32_t back_prompt = 0, bottom = 0, box = 0, box_2 = 0, button_prompt_element = 0, button_prompt_element_2 = 0, button_prompt_element_handle = 0, confirm_dialog_screen = 0, confirm_dialog_screen_2 = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_2 = 0, confirm_prompt = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, point = 0, rect = 0, right = 0, scrolled_text_element_handle = 0, top = 0;
	uint32_t saved_eax = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	stack = screen_handle;
	stack_1FFFFC = text;
	confirm_dialog_screen_handle = stack;
	if (confirm_dialog_screen_handle != GameObjectLastHandle)
	{
		confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
		GameObjectFromHandle(confirm_dialog_screen_handle_2, &confirm_dialog_screen, &ignored, &ignored_2);
		confirm_dialog_screen_2 = confirm_dialog_screen;
	}
	else
		confirm_dialog_screen_2 = GameObjectLastObject;
	eax = stack_1FFFFC;
	ConfirmDialogScreen_text(confirm_dialog_screen_2) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (uint32_t)ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] - 0x20u;
	edi = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3];
	ebp = edi - ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1];
	stack = ebp;
	ebx = (int32_t)(eax + (((int32_t)eax >> 31) & 0xFu)) >> 4;
	eax = x87_ftol(x87_round((double)(int32_t)stack * 0.5));
	ecx = eax + (((int32_t)eax >> 31) & 0xFu);
	eax = stack_1FFFFC;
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
			bottom = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x28u;
			right = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u;
			top = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u;
			left = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u;
			rect = confirm_dialog_screen_2 + 0x140u;
			ignored_3 = x86_call(vcRectSet_entry, 0x00023FE0u, 5, rect, left, top, right, bottom);
			g_esp = g_esp + 0xCu;
			return;
		}
		bottom = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x10u;
		right = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u;
		top = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u;
		left = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u;
		rect = confirm_dialog_screen_2 + 0x140u;
		ignored_3 = x86_call(vcRectSet_entry, 0x00023FA4u, 5, rect, left, top, right, bottom);
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (eax - ecx) << 4;
	saved_eax = eax;
	stack_1FFFFC = eax + ebp;
	eax = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1];
	stack_1FFFFC = float_to_bits((float)(double)(int32_t)stack_1FFFFC);
	stack = ((int32_t)(edi - eax) >> 1) + eax;
	height = stack_1FFFFC;
	box_2 = ConfirmDialogScreen_box(confirm_dialog_screen_2);
	stack = float_to_bits((float)(double)(int32_t)stack);
	ScreenElementSetHeight(box_2, height);
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.5);
	ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] = x87_ftol(x87_round(x87_float(stack) + f0));
	eax = x87_ftol(x87_round(x87_float(stack) - f0));
	f0 = (double)(int32_t)ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0];
	stack_1FFFFC = eax;
	ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] = eax;
	box = ConfirmDialogScreen_box(confirm_dialog_screen_2);
	MEMF(g_esp) = (float)f0;
	point = g_esp;
	scrolled_text_element_handle = box;
	MEM32(g_esp + 4u) = 0u;
	MEMF(g_esp + 8u) = (float)(double)(int32_t)stack_1FFFFC;
	ScreenElementSetPosition(scrolled_text_element_handle, point);
	confirm_prompt = ConfirmDialogScreen_confirm_prompt(confirm_dialog_screen_2);
	if (confirm_prompt != 0u)
	{
		if (confirm_prompt != GameObjectLastHandle)
		{
			button_prompt_element_handle = confirm_prompt;
			GameObjectFromHandle(button_prompt_element_handle, &button_prompt_element, &ignored, &ignored_2);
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
			bottom = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x28u;
			right = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u;
			top = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u;
			left = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u;
			rect = confirm_dialog_screen_2 + 0x140u;
			ignored_3 = x86_call(vcRectSet_entry, 0x00023FE0u, 5, rect, left, top, right, bottom);
			g_esp = g_esp + 0xCu;
			return;
		}
		bottom = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x10u;
		right = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u;
		top = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u;
		left = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u;
		rect = confirm_dialog_screen_2 + 0x140u;
		ignored_3 = x86_call(vcRectSet_entry, 0x00023FA4u, 5, rect, left, top, right, bottom);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (back_prompt != GameObjectLastHandle)
	{
		button_prompt_element_handle = back_prompt;
		GameObjectFromHandle(button_prompt_element_handle, &button_prompt_element, &ignored, &ignored_2);
		button_prompt_element_2 = button_prompt_element;
	}
	else
		button_prompt_element_2 = GameObjectLastObject;
	ScreenElement_rect(button_prompt_element_2)[1] += x87_ftol(x87_round((double)(int32_t)saved_eax * 0.5));
	if ((uint32_t)ConfirmDialogScreen_style(confirm_dialog_screen_2) != 4u)
	{
		bottom = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x28u;
		right = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u;
		top = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u;
		left = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u;
		rect = confirm_dialog_screen_2 + 0x140u;
		ignored_3 = x86_call(vcRectSet_entry, 0x00023FE0u, 5, rect, left, top, right, bottom);
		g_esp = g_esp + 0xCu;
		return;
	}
	bottom = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[3] - 0x10u;
	right = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[2] - 0x10u;
	top = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[1] + 0x10u;
	left = ConfirmDialogScreen_box_rect(confirm_dialog_screen_2)[0] + 0x10u;
	rect = confirm_dialog_screen_2 + 0x140u;
	ignored_3 = x86_call(vcRectSet_entry, 0x00023FA4u, 5, rect, left, top, right, bottom);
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
void PlayerViewResetFromSniper(uint32_t player, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t arg1 = 0, camera = 0, eax = 0, edi = 0, edx = 0, esi = 0, far_plane = 0, fov_degrees = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, near_plane = 0, orientation = 0, orientation_2 = 0, player_2 = 0, player_3 = 0, position = 0, position_2 = 0, view = 0;

	player_2 = player;
	eax = MEM32(player_2 + 0x48u);
	g_esp = g_esp - 0x30u;
	if (eax == 5u || eax == 0xAu || eax == 9u)
	{
		esi = player_2 + 0x50u;
		edi = 0u;
		if (esi == 0u)
		{
			g_esp = g_esp + 0x30u;
			*p_eax = eax;
			return;
		}
		eax = MEM32(esi + 0x348u);
		if (eax != edi)
		{
			handle = eax;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			MEM32(esi + 0x348u) = edi;
		}
		edx = MEM32(esi);
		MEM32(esi + 4u) = edi;
		MEM32(esi + 0xCu) = edi;
		MEM32(esi + 0x10u) = edi;
		MEM32(esi + 0x14u) = edi;
		MEM32(esi + 0x2F8u) = edi;
		fov_degrees = 0x42820000u;
		far_plane = LevelFarPlane_BITS;
		near_plane = LevelNearPlane_BITS;
		camera = edx;
		CameraSetProjection(camera, near_plane, far_plane, fov_degrees, &ignored, p_ebp);
		position = g_esp;
		arg1 = g_esp + 0xCu;
		view = esi;
		CameraUpdateView(view, arg1, position, p_ebx, p_ebp, &esi, &edi);
		position = g_esp;
		orientation = g_esp + 0xCu;
		camera = MEM32(esi);
		CameraBuildViewProjectionMatrices(camera, orientation, position);
		player_3 = edi;
		position_2 = g_esp;
		orientation_2 = g_esp + 0xCu;
		vcSoundSetListener(orientation_2, position_2, player_3, &eax, p_edx);
	}
	g_esp = g_esp + 0x30u;
	*p_eax = eax;
}

/* If the given pointer is non-null and its field at 0x140 is non-null, calls TimerElementSetVisible on
   that element with visible and returns its result. */
uint32_t GameObjectScreenElementSetVisible(uint32_t object, uint32_t visible)
{
	uint32_t timer_element_handle = 0;

	if (object != 0u)
	{
		object = HUDScreen_timer(object);
		if (object != 0u)
		{
			timer_element_handle = object;
			return TimerElementSetVisible(timer_element_handle, visible);
		}
	}
	return object;
}

/* Whether an object lies in the cone ahead of an entity that its view_angle opens, whatever the
   distance. */
void EntityViewConeContains(uint32_t entity, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_1FFFF8 = 0, saved_entity = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_entity = entity;
	stack_1FFFF8 = target_handle;
	entity_handle = stack_1FFFF8;
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity_2, &ignored, &ignored_2);
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		return;
	}
	esi = saved_entity;
	stack_24 = esi + 8u;
	stack = entity_2 + 8u;
	stack_1FFFF8 = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_24;
	eax = stack_1FFFF8;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	vector = g_esp + 0xCu;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, p_ebp, &ignored64);
	edx = MEM32(esi + 0x44u);
	eax = MEM32(esi + 0x50u);
	MEM32(g_esp) = MEM32(esi + 0x38u);
	ecx = MEM32(esi);
	MEM32(g_esp + 8u) = eax;
	MEM32(g_esp + 4u) = edx;
	stack_1FFFF8 = g_esp;
	stack = g_esp + 0xCu;
	stack_1C = float_to_bits((float)x87_cos(x87_round(x87_round(FLOAT_AT(MEM32(ecx + 0xECu)) * 0.5) * 0.017453292f)));
	ebx = stack;
	ecx = stack_1FFFF8;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
	stack_24 = float_to_bits((float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx)))));
	if (!(x87_float(stack_24) > x87_float(stack_1C)))
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		return;
	}
	eax = 1u;
	g_esp = g_esp + 0x18u;
	*p_eax = eax;
}

/* Copies an entity's position. */
void EntityCopyPosition(uint32_t object, uint32_t out)
{
	uint32_t entity = 0, vector3 = 0;

	entity = object;
	if (entity != 0u)
	{
		vector3 = out;
		Vector3_x_BITS(vector3) = Entity_position_BITS(entity)[0];
		Vector3_y_BITS(vector3) = Entity_position_BITS(entity)[1];
		Vector3_z_BITS(vector3) = Entity_position_BITS(entity)[2];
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
		Matrix3x3_xx_BITS(matrix3x3) = Entity_orientation_BITS(entity)[0];
		Matrix3x3_xy_BITS(matrix3x3) = Entity_orientation_BITS(entity)[1];
		Matrix3x3_xz_BITS(matrix3x3) = Entity_orientation_BITS(entity)[2];
		Matrix3x3_yx_BITS(matrix3x3) = Entity_orientation_BITS(entity)[3];
		Matrix3x3_yy_BITS(matrix3x3) = Entity_orientation_BITS(entity)[4];
		Matrix3x3_yz_BITS(matrix3x3) = Entity_orientation_BITS(entity)[5];
		Matrix3x3_zx_BITS(matrix3x3) = Entity_orientation_BITS(entity)[6];
		Matrix3x3_zy_BITS(matrix3x3) = Entity_orientation_BITS(entity)[7];
		Matrix3x3_zz_BITS(matrix3x3) = Entity_orientation_BITS(entity)[8];
	}
}

/* Not a function of its own: the end of EntityCopyOrientation, split off by the disassembler. */
uint32_t GameObjectCopyFieldsToBufferTail(uint32_t object, uint32_t buffer, uint32_t value)
{
	Matrix3x3_xy_BITS(buffer) = value;
	Matrix3x3_xz_BITS(buffer) = Entity_orientation_BITS(object)[2];
	Matrix3x3_yx_BITS(buffer) = Entity_orientation_BITS(object)[3];
	Matrix3x3_yy_BITS(buffer) = Entity_orientation_BITS(object)[4];
	Matrix3x3_yz_BITS(buffer) = Entity_orientation_BITS(object)[5];
	Matrix3x3_zx_BITS(buffer) = Entity_orientation_BITS(object)[6];
	Matrix3x3_zy_BITS(buffer) = Entity_orientation_BITS(object)[7];
	object = Entity_orientation_BITS(object)[8];
	Matrix3x3_zz_BITS(buffer) = object;
	return object;
}

/* Copies an entity's velocity. */
void EntityCopyVelocity(uint32_t object, uint32_t out, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t entity = 0;

	entity = object;
	if (entity != 0u)
	{
		ecx = out;
		Vector3_x_BITS(ecx) = Entity_velocity_BITS(entity)[0];
		Vector3_y_BITS(ecx) = Entity_velocity_BITS(entity)[1];
		entity = Entity_velocity_BITS(entity)[2];
		Vector3_z_BITS(ecx) = entity;
	}
	*p_eax = entity;
	*p_ecx = ecx;
}

/* Reads the two low bits of an object's word at +0x10: 1, 2 or 0. Its one caller, the pickup reticles,
   gives it a player's entity, whose word there is the z of its position. */
uint32_t GameObjectGetFlagState(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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
	eax = 1u;
	return eax;
}

/* Sends an object the message 0x3F1 with one word, the mode to be in (the VF1SX fighter answers it with
   VF1SXFighterSetMode); AIInitialize sends its owner the mode the AI's theme gives. */
uint32_t GameObjectSendSetMode(uint32_t esi, uint32_t object_handle, uint32_t mode)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = object_handle;
	MEM32(g_esp + 8u) = mode;
	eax = GameObjectLastHandle;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(g_esp + 8u);
	if (esi_2 != eax)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = MEM32(g_esp + 0xCu);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 4u;
		ecx = g_esp + 0xCu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x3F1u;
		MEM32(g_esp + 0x1Cu) = eax;
		message_id = MEM32(g_esp);
		sender = MEM32(g_esp + 4u);
		receiver = MEM32(g_esp + 8u);
		data = MEM32(g_esp + 0xCu);
		data_size = MEM32(g_esp + 0x10u);
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi_2);
		g_esp = g_esp + 0x14u;
	}
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	return esi_2;
}

/* Draws one frame of a screen on black and shows it, outside the game loop. */
uint32_t ScreenRenderFrame(uint32_t ebx, uint32_t ebp, uint32_t object_handle)
{
	uint32_t arg5 = 0, camera = 0, clear_color = 0, clear_depth = 0, color = 0, data = 0, data_size = 0, depth = 0, eax = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, mission_complete_screen = 0, mission_complete_screen_2 = 0, mission_complete_screen_handle = 0, receiver = 0, sender = 0;

	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		mission_complete_screen_handle = edi;
		GameObjectFromHandle(mission_complete_screen_handle, &mission_complete_screen, &ignored, &ignored_2);
		mission_complete_screen_2 = mission_complete_screen;
	}
	else
		mission_complete_screen_2 = GameObjectLastObject;
	if (mission_complete_screen_2 == 0u)
	{
		eax = 0u;
		return eax;
	}
	depth = 0x3F800000u;
	clear_depth = 1u;
	color = 0xFF000000u;
	clear_color = 1u;
	camera = Screen_camera(mission_complete_screen_2);
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored_3, &ignored_2);
	camera = Screen_camera(mission_complete_screen_2);
	ScreenFrameUpdate(camera);
	camera = Screen_camera(mission_complete_screen_2);
	ScreenUpdate(camera, &ignored_3, &ignored);
	camera = Screen_camera(mission_complete_screen_2);
	LightingRenderStatesReset(camera, &ignored_3, &ignored, &ebx, &ebp, &mission_complete_screen_2, &edi);
	data_size = 0u;
	data = 0u;
	receiver = edi;
	sender = 0u;
	message_id = 0x32CAu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &mission_complete_screen_2);
	data_size = 0u;
	data = 0u;
	receiver = edi;
	sender = 0u;
	message_id = 0x32CBu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &mission_complete_screen_2);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow(&ignored_3, &ignored_2);
	SoundUpdate(&ignored_3, &ignored_2);
	eax = 1u;
	return eax;
}

/* Whether A or Start has been pressed on the chapter's loading screen. */
uint32_t ChapterLoadingScreenIsConfirmed(uint32_t object_handle)
{
	uint32_t chapter_loading_screen = 0, chapter_loading_screen_handle = 0, chapter_loading_screen_handle_2 = 0, confirmed = 0, ignored = 0, ignored_2 = 0;

	chapter_loading_screen_handle = object_handle;
	if (chapter_loading_screen_handle != GameObjectLastHandle)
	{
		chapter_loading_screen_handle_2 = chapter_loading_screen_handle;
		GameObjectFromHandle(chapter_loading_screen_handle_2, &chapter_loading_screen, &ignored, &ignored_2);
		confirmed = ChapterLoadingScreen_confirmed(chapter_loading_screen);
		return confirmed;
	}
	confirmed = ChapterLoadingScreen_confirmed(GameObjectLastObject);
	return confirmed;
}

/* Shows or hides one of the Veritechs the menu level displays, by its number in VeritechEntityNames,
   with its collision and its armour pack. */
void MenuVeritechSetVisible(uint32_t selected, uint32_t index, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t collidable = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, node_handle = 0, object_handle = 0, root_handle = 0, visible = 0;
	uint32_t t1 = 0;

	name = VeritechEntityNames(index);
	eax = NodeFindByName(name);
	esi = eax;
	if (esi != 0u)
	{
		visible = selected;
		root_handle = esi;
		*p_ebp = NodeSetVisible(*p_ebp, root_handle, visible);
		collidable = selected;
		root_handle = esi;
		NodeSetCollidable(root_handle, collidable, &eax, p_ebp);
		if (index != 5u)
		{
			node_handle = esi;
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
			t1 = ((int32_t)eax >> 11) & 0x7Fu;
			eax = t1;
			if (t1 != 0u && ((int32_t)eax <= 0x19 || (int32_t)eax > 0x1D))
			{
				*p_eax = eax;
				return;
			}
			node_handle = esi;
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
			if (eax != GameObjectLastHandle)
			{
				node_handle = esi;
				PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
				handle = eax;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x2A4u);
			if (eax != 0u)
			{
				visible = selected;
				object_handle = eax;
				eax = ArmourPackWeaponSetVisible(object_handle, visible);
			}
		}
	}
	*p_eax = eax;
}

/* Tells a node and all its descendants that they were moved (message 0x2AF9). */
void NodeSendMovedToSubtree(uint32_t sender_handle, uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, edi = 0, esi = 0, handle = 0, ignored = 0, message_id = 0, node = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, sender = 0;
	uint32_t saved_sender_handle = 0;

	saved_sender_handle = sender_handle;
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, p_edx);
		esi = node;
	}
	else
		esi = GameObjectLastObject;
	data_size = 0u;
	data = 0u;
	node_handle_3 = node_handle;
	sender = saved_sender_handle;
	message_id = 0x2AF9u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, node_handle_3, data, data_size, arg5, p_eax, &ignored, p_edx, &esi);
	if (esi != 0u)
	{
		esi = MEM32(esi + 0xBCu);
		if (esi == 0u)
		{
			return;
		}
		do
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, p_eax, &ignored, p_edx);
				edi = *p_eax;
			}
			else
				edi = GameObjectLastObject;
			object_handle = esi;
			node_handle_2 = node_handle;
			NodeSendMovedToSubtree(node_handle_2, object_handle, p_eax, p_edx);
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
}

/* Draws, for a node, an arrow out of the front face of a box: which way it faces. */
uint32_t NodeDrawFacingArrow(uint32_t object_handle, uint32_t bounds, uint32_t color)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, line_color = 0, line_end = 0, line_start = 0, rotation = 0, translation = 0;
	uint32_t saved_color = 0, stack_1FFFF8 = 0, stack = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x24u;
	stack = object_handle;
	stack_1FFFF8 = bounds;
	saved_color = color;
	eax = stack;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	esi = stack_1FFFF8;
	ecx = MEM32(esi + 0x14u);
	ebp = saved_color;
	edi = eax + 0x7Cu;
	MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(esi + 0xCu) - FLOAT_AT(esi));
	translation = edi;
	ebx = eax + 0x88u;
	rotation = ebx;
	line_color = ebp;
	MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(esi + 0x10u) - FLOAT_AT(esi + 4u));
	f0 = x87_round(FLOAT_AT(esi + 0x14u) - FLOAT_AT(esi + 8u));
	line_end = g_esp;
	MEM32(g_esp + 0x14u) = ecx;
	MEMF(g_esp + 0x20u) = (float)f0;
	f0 = x87_round(FLOAT_AT(g_esp + 0x18u) * 0.5);
	line_start = g_esp + 0xCu;
	stack_1FFFF8 = float_to_bits((float)f0);
	f0 = x87_round(f0 + FLOAT_AT(esi));
	MEMF(g_esp + 0xCu) = (float)f0;
	f1 = x87_round(FLOAT_AT(g_esp + 0x1Cu) * 0.5);
	stack = float_to_bits((float)f1);
	f1 = x87_round(f1 + FLOAT_AT(esi + 4u));
	MEMF(g_esp + 0x10u) = (float)f1;
	t1 = f1;
	MEMF(g_esp) = (float)f0;
	MEMF(g_esp + 4u) = (float)t1;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	eax = MEM32(esi + 0x14u);
	translation = edi;
	rotation = ebx;
	line_color = ebp;
	MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(g_esp + 0x18u) + FLOAT_AT(esi));
	line_end = g_esp;
	f0 = x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 0x10u) = (float)f0;
	line_start = g_esp + 0xCu;
	MEMF(g_esp) = (float)x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	MEMF(g_esp + 4u) = (float)f0;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	eax = MEM32(esi + 0x14u);
	MEM32(g_esp + 0xCu) = MEM32(esi);
	MEMF(g_esp + 0x10u) = (float)f0;
	translation = edi;
	rotation = ebx;
	line_color = ebp;
	MEMF(g_esp) = (float)x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	line_end = g_esp;
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 4u) = (float)f0;
	line_start = g_esp + 0xCu;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	eax = MEM32(esi + 0x14u);
	f0 = x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	edx = MEM32(esi);
	translation = edi;
	MEMF(g_esp + 0x10u) = (float)f0;
	rotation = ebx;
	f1 = x87_round(FLOAT_AT(g_esp + 0x18u) + FLOAT_AT(esi));
	MEM32(g_esp + 0xCu) = edx;
	line_color = ebp;
	line_end = g_esp;
	MEMF(g_esp) = (float)f1;
	MEM32(g_esp + 0x14u) = eax;
	MEM32(g_esp + 8u) = eax;
	MEMF(g_esp + 4u) = (float)f0;
	line_start = g_esp + 0xCu;
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	eax = MEM32(esi + 0x14u);
	translation = edi;
	rotation = ebx;
	MEMF(g_esp + 0xCu) = (float)f0;
	line_color = ebp;
	f1 = x87_round(FLOAT_AT(g_esp + 0x1Cu) + FLOAT_AT(esi + 4u));
	line_end = g_esp;
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 0x10u) = (float)f1;
	MEMF(g_esp) = (float)f0;
	line_start = g_esp + 0xCu;
	MEMF(g_esp + 4u) = (float)x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	eax = MEM32(esi + 0x14u);
	MEM32(g_esp + 0x10u) = MEM32(esi + 4u);
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 0xCu) = (float)f0;
	MEMF(g_esp) = (float)f0;
	MEMF(g_esp + 4u) = (float)x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	translation = edi;
	rotation = ebx;
	line_color = ebp;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	line_end = g_esp;
	line_start = g_esp + 0xCu;
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	eax = MEM32(esi + 0x14u);
	edx = MEM32(esi + 4u);
	translation = edi;
	MEMF(g_esp + 0xCu) = (float)f0;
	rotation = ebx;
	MEMF(g_esp) = (float)f0;
	f0 = x87_round(FLOAT_AT(g_esp + 0x1Cu) + FLOAT_AT(esi + 4u));
	MEM32(g_esp + 0x10u) = edx;
	line_color = ebp;
	line_end = g_esp;
	MEMF(g_esp + 4u) = (float)f0;
	MEM32(g_esp + 0x14u) = eax;
	MEM32(g_esp + 8u) = eax;
	line_start = g_esp + 0xCu;
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &eax, &ignored, &ebp);
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Draws a red box at a place, its size the factor given times the draw message's marker size. */
void IndexedLineListDrawScaled(uint32_t object, uint32_t box, uint32_t color, uint32_t percent, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t ignored = 0, line_box = 0, line_color = 0, rotation = 0, translation = 0;
	double f0 = 0, f1 = 0;

	translation = color;
	f0 = x87_round(x87_round(x87_float(percent) * FLOAT_AT(object + 0x10u)) * 0.01f);
	rotation = box;
	line_color = 0xFFFF0000u;
	g_esp = g_esp - 0x18u;
	f1 = -f0;
	line_box = g_esp;
	MEMF(g_esp) = (float)f1;
	MEMF(g_esp + 4u) = (float)f1;
	MEMF(g_esp + 8u) = (float)f1;
	MEMF(g_esp + 0xCu) = (float)f0;
	MEMF(g_esp + 0x10u) = (float)f0;
	MEMF(g_esp + 0x14u) = (float)f0;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, p_ecx, p_ebp);
	g_esp = g_esp + 0x18u;
}

/* Passes a node's draw (message 11000) on to each of its children. */
void GameObjectSendMessageToChildren(uint32_t object_handle, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg5 = 0, data_2 = 0, data_size = 0, ebp = 0, edi = 0, esi = 0, handle = 0, ignored = 0, message_id = 0, object_handle_2 = 0, receiver = 0, sender = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, p_eax, p_ecx, &ignored);
	}
	else
		*p_eax = GameObjectLastObject;
	if (*p_eax != 0u)
	{
		esi = MEM32(*p_eax + 0xBCu);
		if (esi == 0u)
		{
			return;
		}
		ebp = saved_data;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, p_eax, p_ecx, &ignored);
				edi = *p_eax;
			}
			else
				edi = GameObjectLastObject;
			data_size = 0x14u;
			data_2 = ebp;
			receiver = esi;
			sender = object_handle_2;
			message_id = 0x2AF8u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data_2, data_size, arg5, p_eax, p_ecx, &ignored, &esi);
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
}

/* A node's name (the object starts with it), for the labels and for what copies it. */
uint32_t NodeGetName(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		return eax;
	}
	eax = GameObjectLastObject;
	return eax;
}

/* A node's name and its handle's index as a text, for the actions' status lines; 0 with no node. */
void NodeFormatNameAndIndex(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t arg1 = 0, arg2 = 0, eax = 0, format = 0, handle = 0, ignored = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, p_edx);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	arg2 = object_handle_2 & 0x7FFu;
	arg1 = eax;
	format = HandleTextFormat_VA;
	g_edx = *p_edx;
	x86_call(vcFormat_entry, 0x000382B4u, 3, format, arg1, arg2);
	eax = g_eax;
	*p_edx = g_edx;
	*p_eax = eax;
}

/* Gives a node a name (Node.name, 64 characters). */
uint32_t NodeSetName(uint32_t edx, uint32_t object_handle, uint32_t text)
{
	uint32_t count = 0, destination = 0, eax = 0, handle = 0, ignored = 0, object_handle_2 = 0, source = 0;
	uint32_t saved_text = 0;

	saved_text = text;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &edx);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		count = 0x40u;
		source = saved_text;
		destination = eax;
		g_edx = edx;
		x86_call(crt_strncpy, 0x000382EDu, 3, destination, source, count);
		edx = g_edx;
	}
	return edx;
}

/* Sets and clears bits of a node's flags. */
void NodeChangeFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0;
	uint32_t saved_clear_flags = 0, saved_set_flags = 0;

	saved_set_flags = set_flags;
	saved_clear_flags = clear_flags;
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	if (node_2 == 0u)
		return;
	Node_flags(node_2) = (Node_flags(node_2) | saved_set_flags) & ~saved_clear_flags;
}

/* Tells an object to be on, off or the other (message 0x2AFA with the state given). */
void GameObjectSendSetOrToggleState(uint32_t object_handle, uint32_t state, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = object_handle;
	MEM32(g_esp + 8u) = state;
	edx = MEM32(g_esp + 4u);
	*p_eax = MEM32(g_esp + 8u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 4u;
	ecx = g_esp + 0xCu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0x2AFAu;
	MEM32(g_esp + 0x1Cu) = *p_eax;
	message_id = MEM32(g_esp);
	sender = MEM32(g_esp + 4u);
	receiver = MEM32(g_esp + 8u);
	data = MEM32(g_esp + 0xCu);
	data_size = MEM32(g_esp + 0x10u);
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, p_eax, &ignored, &ignored_2, p_esi);
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0xCu;
}

/* Hands back a node's rotation_angles and position. */
void NodeGetPlacement(uint32_t object_handle, uint32_t angles, uint32_t position)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, node_handle_2 = 0, vector3 = 0;
	uint32_t saved_position = 0, saved_angles = 0;

	saved_angles = angles;
	saved_position = position;
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
	}
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		vector3 = saved_angles;
		Vector3_x_BITS(vector3) = Node_rotation_angles_BITS(node)[0];
		Vector3_y_BITS(vector3) = Node_rotation_angles_BITS(node)[1];
		Vector3_z_BITS(vector3) = Node_rotation_angles_BITS(node)[2];
		vector3 = saved_position;
		Vector3_x_BITS(vector3) = Node_position_BITS(node)[0];
		Vector3_y_BITS(vector3) = Node_position_BITS(node)[1];
		Vector3_z_BITS(vector3) = Node_position_BITS(node)[2];
	}
}

/* NodeSendMovedToSubtree with no sender. */
uint32_t NodeSendMoved(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, object_handle_2 = 0, sender_handle = 0;

	object_handle_2 = object_handle;
	sender_handle = 0u;
	NodeSendMovedToSubtree(sender_handle, object_handle_2, &eax, &ignored);
	return eax;
}

/* Writes where what a node stands for is: a stand-in's, model's or scene object's transform, or a spawn
   group's point; LevelBoundsMax when it has no place. */
void NodeGetObjectPosition(uint32_t object_handle, uint32_t position, uint32_t point)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, node_handle = 0, object_handle_2 = 0, receiver = 0, sender = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, saved_point = 0, saved_position = 0;
	uint32_t jump_target = 0;

	g_esp = g_esp - 0x30u;
	saved_position = position;
	saved_point = point;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	esi = saved_position;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	x86_rep_stos32(g_esp, 0u, 0xCu);
	eax = (((int32_t)object_handle_2 >> 11) & 0x7Fu) - 1u;
	if (eax > 0xEu)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	jump_target = MEM32(MEM8(eax + 0x38588u) * 4u + 0x38578u);
	switch (jump_target)
	{
	case 0x038474u:
		node_handle = object_handle_2;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		edi = eax;
		if (edi != GameObjectLastHandle)
		{
			handle = edi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			MEM32(esi) = LevelBoundsMax_BITS(0);
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		stack = 0x30u;
		stack_44 = g_esp;
		stack_48 = edi;
		sender = 0u;
		message_id = 0xF003u;
		receiver = stack_48;
		data = stack_44;
		data_size = stack;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
		if (eax == 0u)
		{
			MEM32(esi) = LevelBoundsMax_BITS(0);
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		ecx = MEM32(g_esp + 0x28u);
		edx = MEM32(g_esp + 0x2Cu);
		MEM32(esi) = MEM32(g_esp + 0x24u);
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
		g_esp = g_esp + 0x30u;
		return;
	case 0x0384AAu:
		eax = saved_point;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x30u;
			return;
		}
		ecx = MEM32(eax);
		edx = MEM32(eax + 4u);
		eax = MEM32(eax + 8u);
		data_size = 0x30u;
		MEM32(g_esp + 0x24u) = ecx;
		data = g_esp;
		receiver = object_handle_2;
		sender = 0u;
		message_id = 0xF003u;
		MEM32(g_esp + 0x28u) = edx;
		MEM32(g_esp + 0x2Cu) = eax;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
		if (eax == 0u)
		{
			MEM32(esi) = LevelBoundsMax_BITS(0);
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		eax = MEM32(g_esp + 0x28u);
		ecx = MEM32(g_esp + 0x2Cu);
		MEM32(esi) = MEM32(g_esp + 0x24u);
		MEM32(esi + 4u) = eax;
		MEM32(esi + 8u) = ecx;
		g_esp = g_esp + 0x30u;
		return;
	case 0x038520u:
		stack = 0x30u;
		stack_44 = g_esp;
		stack_48 = object_handle_2;
		sender = 0u;
		message_id = 0xF003u;
		receiver = stack_48;
		data = stack_44;
		data_size = stack;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
		if (eax == 0u)
		{
			MEM32(esi) = LevelBoundsMax_BITS(0);
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return;
		}
		ecx = MEM32(g_esp + 0x28u);
		edx = MEM32(g_esp + 0x2Cu);
		MEM32(esi) = MEM32(g_esp + 0x24u);
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		node_handle = eax;
		GameObjectFromHandle(node_handle, &eax, &ignored, &ignored_2);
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
		node_handle = eax;
		GameObjectDestroy(node_handle, &ignored_3, &ignored, &ignored_2);
	}
	return eax;
}

/* Hangs a node under another, after its last child. */
uint32_t GameObjectAttachChild(uint32_t edx, uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ignored = 0, next_sibling = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, node_handle_4 = 0, node_handle_5 = 0;
	uint32_t saved_child_handle = 0, saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	saved_child_handle = child_handle;
	node_handle = parent_handle;
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &edx);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	node_handle_4 = saved_child_handle;
	if (node_handle_4 != GameObjectLastHandle)
	{
		node_handle_2 = node_handle_4;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &edx);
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
		Node_parent(node_3) = saved_parent_handle;
		return edx;
	}
	if (node_handle_5 == node_handle_4)
	{
		node_handle_3 = saved_parent_handle;
		Node_parent(node_3) = node_handle_3;
		return node_handle_3;
	}
	for (;;)
	{
		if (node_handle_5 != GameObjectLastHandle)
		{
			node_handle_2 = node_handle_5;
			GameObjectFromHandle(node_handle_2, &node, &ignored, &edx);
		}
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
	Node_parent(node_3) = saved_parent_handle;
	return edx;
}

/* The node itself or its nearest ancestor of a node type; 0 for none. */
void NodeFindSelfOrAncestorOfType(uint32_t object_handle, uint32_t type, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t esi = 0, handle = 0, ignored = 0, ignored_2 = 0, type_2 = 0;

	esi = object_handle;
	type_2 = type;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
		}
		else
			*p_eax = GameObjectLastObject;
		if ((((int32_t)esi >> 11) & 0x7Fu) == type_2)
		{
			*p_eax = esi;
			return;
		}
		esi = MEM32(*p_eax + 0xB8u);
	} while (esi != 0u);
	*p_eax = 0u;
}

/* The first node of any type with a name, whatever its case; 0 for none. */
uint32_t NodeFindByName(uint32_t name)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, first = 0, handle = 0, ignored = 0, ignored_2 = 0, second = 0;
	uint32_t stack = 0, stack_8 = 0, saved_name = 0;

	saved_name = name;
	eax = GameObjectFamilies(11);
	stack = 0u;
	if ((int32_t)MEM32(eax + 0x20Cu) <= 0)
	{
		eax = 0u;
		return eax;
	}
	stack_8 = 0x10u;
	for (;;)
	{
		edi = MEM32(stack_8 + eax);
		if (edi != 0u)
		{
			ebp = MEM32(edi + 0x28u);
			ebx = 0u;
			if ((int32_t)ebp > 0)
			{
				do
				{
					esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						}
						else
							eax = GameObjectLastObject;
						second = eax;
						first = saved_name;
						eax = x86_call(crt_stricmp, 0x000388DFu, 2, first, second);
						if (eax == 0u)
						{
							eax = esi;
							return eax;
						}
					}
					ebx++;
				} while ((int32_t)ebx < (int32_t)ebp);
				eax = GameObjectFamilies(11);
			}
		}
		ecx = stack + 1u;
		stack = ecx;
		stack_8 = stack_8 + 4u;
		if ((int32_t)MEM32(eax + 0x20Cu) <= (int32_t)ecx)
		{
			eax = 0u;
			return eax;
		}
	}
}

/* What a node puts in the world, asked with message 0xF006; 0 when it does not answer. */
void NodeGetSceneObject(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t ecx = *p_ecx;
	uint32_t carry = 0;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx_2 = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	data_size = 4u;
	data = g_esp;
	receiver = object_handle;
	sender = 0u;
	message_id = 0xF006u;
	MEM32(g_esp) = 0u;
	arg5 = MEM32(g_esp);
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, p_esi);
	ecx_2 = MEM32(g_esp);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = (eax - eax - carry) & ecx_2;
	g_esp = g_esp + 4u;
	*p_eax = eax;
	*p_ecx = ecx_2;
}

/* Shows or hides what a node and its descendants put in the world (flags 0x14 of their scene objects): a
   stand-in's, an MSO's or a scene object node's, a ModelNode's, a SpawnGroupNode's members', a
   CiviliansNode's. */
uint32_t NodeSetVisible(uint32_t ebp, uint32_t root_handle, uint32_t visible)
{
	uint32_t zero = 0, carry = 0;
	uint32_t clear = 0, clear_flags = 0, eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_handle = 0, set = 0, set_flag = 0, set_flags = 0;
	uint32_t saved_ebp = 0, saved_visible = 0, stack = 0;
	uint32_t jump_target = 0;

	stack = root_handle;
	saved_visible = visible;
	esi = stack;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	stack = eax;
	if (eax == 0u)
		return ebp;
	ecx = ((int32_t)esi >> 11) & 0x7Fu;
	eax = ecx - 1u;
	edi = saved_visible;
	if (eax <= 0x17u)
	{
		saved_ebp = ebp;
		jump_target = MEM32(MEM8(eax + 0x38B74u) * 4u + 0x38B5Cu);
		switch (jump_target)
		{
		case 0x0389AFu:
			set_flag = edi;
			object_handle = esi;
			ModelNodeSetVisible(object_handle, set_flag);
			break;
		case 0x0389BBu:
			object_handle = esi;
			NodeGetSceneObject(object_handle, &eax, &ecx, &esi);
			ebx = eax;
			if (ebx != 0u)
			{
				ecx = edi;
				carry = ecx != 0u;
				ecx = 0u - ecx;
				zero = edi == 0u;
				clear = (ecx - ecx - carry) & 0x14u;
				set = ((zero == 0u) - 1u) & 0x14u;
				handle = ebx;
				x86_call(vcSceneObjectChangeFlags_entry, 0x000389E6u, 3, handle, set, clear);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
			}
			break;
		case 0x0389E9u:
			break;
		case 0x038A17u:
			node_handle = esi;
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ecx);
			object_handle = esi;
			ebp_2 = ((int32_t)eax >> 18) & 0x1Fu;
			NodeGetSceneObject(object_handle, &eax, &ecx, &esi);
			ebx = eax;
			if (ebp_2 != 5u)
			{
				if (ebp_2 != 2u)
				{
					if (ebx != 0u)
					{
						ecx = edi;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = edi == 0u;
						clear = (ecx - ecx - carry) & 0x14u;
						set = ((zero == 0u) - 1u) & 0x14u;
						handle = ebx;
						x86_call(vcSceneObjectChangeFlags_entry, 0x000389E6u, 3, handle, set, clear);
						ignored_3 = g_eax;
						ignored = g_ecx;
						ignored_2 = g_edx;
					}
				}
				else
				{
					node_handle = esi;
					PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
					handle = eax;
					ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
					if (eax != 0u)
					{
						if (ebx != 0u)
						{
							ecx = edi;
							carry = ecx != 0u;
							ecx = 0u - ecx;
							zero = edi == 0u;
							clear = (ecx - ecx - carry) & 0x14u;
							set = ((zero == 0u) - 1u) & 0x14u;
							handle = ebx;
							x86_call(vcSceneObjectChangeFlags_entry, 0x000389E6u, 3, handle, set, clear);
							ignored_3 = g_eax;
							ignored = g_ecx;
							ignored_2 = g_edx;
						}
					}
				}
			}
			else
			{
				node_handle = esi;
				PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
				if ((eax & 0x3F800u) != 0x800u)
				{
					if (ebx != 0u)
					{
						ecx = edi;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = edi == 0u;
						clear = (ecx - ecx - carry) & 0x14u;
						set = ((zero == 0u) - 1u) & 0x14u;
						handle = ebx;
						x86_call(vcSceneObjectChangeFlags_entry, 0x000389E6u, 3, handle, set, clear);
						ignored_3 = g_eax;
						ignored = g_ecx;
						ignored_2 = g_edx;
					}
				}
				else
				{
					node_handle = esi;
					PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
					if (eax != GameObjectLastHandle)
					{
						node_handle = esi;
						PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
						esi = eax;
					}
					else
						esi = GameObjectLastObject;
					eax = MEM32(esi + 0x88u);
					if (eax != 0u)
					{
						ecx = edi;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = edi == 0u;
						clear = (ecx - ecx - carry) & 0x14u;
						set = ((zero == 0u) - 1u) & 0x14u;
						handle = eax;
						x86_call(vcSceneObjectChangeFlags_entry, 0x00038AA4u, 3, handle, set, clear);
						ignored_3 = g_eax;
						ignored = g_ecx;
						ignored_2 = g_edx;
					}
					ebx = MEM32(esi + 0xCCu);
					if (ebx != 0u)
					{
						eax = edi;
						carry = eax != 0u;
						eax = 0u - eax;
						zero = edi == 0u;
						clear = (eax - eax - carry) & 0x14u;
						set = ((zero == 0u) - 1u) & 0x14u;
						handle = ebx;
						x86_call(vcSceneObjectChangeFlags_entry, 0x00038AD1u, 3, handle, set, clear);
						ignored_3 = g_eax;
						ignored = g_ecx;
						ignored_2 = g_edx;
						if (ebx != 0u)
						{
							ecx = edi;
							carry = ecx != 0u;
							ecx = 0u - ecx;
							zero = edi == 0u;
							clear = (ecx - ecx - carry) & 0x14u;
							set = ((zero == 0u) - 1u) & 0x14u;
							handle = ebx;
							x86_call(vcSceneObjectChangeFlags_entry, 0x000389E6u, 3, handle, set, clear);
							ignored_3 = g_eax;
							ignored = g_ecx;
							ignored_2 = g_edx;
						}
					}
				}
			}
			break;
		case 0x038AFEu:
			edx = edi;
			carry = edx != 0u;
			edx = 0u - edx;
			zero = edi == 0u;
			clear_flags = (edx - edx - carry) & 0x14u;
			set_flags = ((zero == 0u) - 1u) & 0x14u;
			object_handle = esi;
			SpawnGroupNodeChangeMembersFlags(object_handle, set_flags, clear_flags);
			break;
		case 0x038B1Fu:
			visible = edi;
			node_handle = esi;
			CiviliansNodeSetVisible(node_handle, visible);
			break;
		}
		ebp = saved_ebp;
	}
	esi = MEM32(stack + 0xBCu);
	if (esi == 0u)
		return ebp;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			ebx = eax;
		}
		else
			ebx = GameObjectLastObject;
		if (ebx == 0u)
			break;
		visible = edi;
		root_handle = esi;
		ebp = NodeSetVisible(ebp, root_handle, visible);
		esi = MEM32(ebx + 0xC0u);
	} while (esi != 0u);
	return ebp;
}

/* Turns collision on or off (flag 0x10 of the scene objects) for what a node and its descendants put in
   the world. */
void NodeSetCollidable(uint32_t root_handle, uint32_t collidable, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t zero = 0, carry = 0;
	uint32_t clear = 0, clear_flags = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object_handle = 0, set = 0, set_flag = 0, set_flags = 0;
	uint32_t saved_ebp = 0, saved_collidable = 0, stack = 0;
	uint32_t jump_target = 0;

	stack = root_handle;
	saved_collidable = collidable;
	esi = stack;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	stack = eax;
	if (eax == 0u)
	{
		*p_eax = eax;
		return;
	}
	ecx = ((int32_t)esi >> 11) & 0x7Fu;
	ebx = saved_collidable;
	eax = ecx - 1u;
	if (eax <= 0xEu)
	{
		saved_ebp = *p_ebp;
		jump_target = MEM32(MEM8(eax + 0x38CD0u) * 4u + 0x38CBCu);
		switch (jump_target)
		{
		case 0x038BDFu:
			set_flag = ebx;
			object_handle = esi;
			eax = ModelNodeSetCollidable(object_handle, set_flag);
			break;
		case 0x038BEBu:
			object_handle = esi;
			NodeGetSceneObject(object_handle, &eax, &ecx, &esi);
			ebp = eax;
			if (ebp != 0u)
			{
				edx = ebx;
				carry = edx != 0u;
				edx = 0u - edx;
				zero = ebx == 0u;
				clear = (edx - edx - carry) & 0x10u;
				set = ((zero == 0u) - 1u) & 0x10u;
				handle = ebp;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, handle, set, clear);
				eax = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
			}
			break;
		case 0x038C19u:
			break;
		case 0x038C40u:
			node_handle = esi;
			PlayerStandInEntityNodeGetObject(node_handle, &eax, &ecx);
			object_handle = esi;
			edi = ((int32_t)eax >> 18) & 0x1Fu;
			NodeGetSceneObject(object_handle, &eax, &ecx, &esi);
			ebp = eax;
			if (edi != 2u)
			{
				if (ebp != 0u)
				{
					edx = ebx;
					carry = edx != 0u;
					edx = 0u - edx;
					zero = ebx == 0u;
					clear = (edx - edx - carry) & 0x10u;
					set = ((zero == 0u) - 1u) & 0x10u;
					handle = ebp;
					x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, handle, set, clear);
					eax = g_eax;
					ignored = g_ecx;
					ignored_2 = g_edx;
				}
			}
			else
			{
				node_handle = esi;
				PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
				handle = eax;
				ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
				if (eax != 0u)
				{
					if (ebp != 0u)
					{
						edx = ebx;
						carry = edx != 0u;
						edx = 0u - edx;
						zero = ebx == 0u;
						clear = (edx - edx - carry) & 0x10u;
						set = ((zero == 0u) - 1u) & 0x10u;
						handle = ebp;
						x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, handle, set, clear);
						eax = g_eax;
						ignored = g_ecx;
						ignored_2 = g_edx;
					}
				}
			}
			break;
		case 0x038C73u:
			eax = ebx;
			carry = eax != 0u;
			eax = 0u - eax;
			zero = ebx == 0u;
			clear_flags = (eax - eax - carry) & 0x10u;
			set_flags = ((zero == 0u) - 1u) & 0x10u;
			object_handle = esi;
			eax = SpawnGroupNodeChangeMembersFlags(object_handle, set_flags, clear_flags);
			break;
		}
		*p_ebp = saved_ebp;
	}
	esi = MEM32(stack + 0xBCu);
	if (esi == 0u)
	{
		*p_eax = eax;
		return;
	}
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if (edi == 0u)
			break;
		collidable = ebx;
		root_handle = esi;
		NodeSetCollidable(root_handle, collidable, &eax, p_ebp);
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
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, heading = 0, ignored = 0, ignored_2 = 0, matrix = 0, node = 0, node_2 = 0, node_3 = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, node_handle_4 = 0, node_handle_5 = 0, out = 0, parent = 0, parent_2 = 0, pitch = 0, point = 0, position = 0, roll = 0, rotation = 0, vector = 0;
	uint32_t stack = 0, stack_5C = 0, saved_position_delta = 0, saved_angle_delta = 0, saved_object_handle = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x54u;
	stack_200000 = parent_handle;
	saved_object_handle = object_handle;
	saved_angle_delta = angle_delta;
	saved_position_delta = position_delta;
	node_handle = object_handle;
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		node_2 = node;
	}
	else
		node_2 = GameObjectLastObject;
	parent = Node_parent(node_2);
	if (parent != GameObjectLastHandle)
	{
		node_handle_2 = parent;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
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
				node_handle_2 = parent_2;
				GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
				node_3 = node;
			}
			else
				node_3 = GameObjectLastObject;
		} while (node_3 != 0u);
	}
	node_handle_3 = stack_200000;
	if (node_handle_3 == 0u || node_3 == 0u)
	{
		eax = node_2 + 0xACu;
		stack = eax;
		stack_5C = eax;
		ebx = stack;
		ecx = saved_angle_delta;
		eax = stack_5C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
	}
	if (node_handle_3 == 0u)
	{
		if (node_3 == 0u)
		{
			roll = Node_rotation_angles_BITS(node_2)[2];
			pitch = Node_rotation_angles_BITS(node_2)[1];
			heading = Node_rotation_angles_BITS(node_2)[0];
			ebp = node_2 + 0x88u;
			out = ebp;
			MatrixSetEulerAngles(out, heading, pitch, roll);
		}
		else
		{
			roll = Node_rotation_angles_BITS(node_2)[2];
			pitch = Node_rotation_angles_BITS(node_2)[1];
			heading = Node_rotation_angles_BITS(node_2)[0];
			out = g_esp + 0x30u;
			MatrixSetEulerAngles(out, heading, pitch, roll);
			b = node_2 + 0x58u;
			a = g_esp + 0x30u;
			out = g_esp + 0xCu;
			Matrix3x3Multiply(out, a, b);
			b = g_esp + 0xCu;
			a = node_3 + 0x88u;
			ebp = node_2 + 0x88u;
			out = ebp;
			Matrix3x3Multiply(out, a, b);
		}
	}
	else if (node_3 == 0u)
	{
		roll = Node_rotation_angles_BITS(node_2)[2];
		pitch = Node_rotation_angles_BITS(node_2)[1];
		heading = Node_rotation_angles_BITS(node_2)[0];
		ebp = node_2 + 0x88u;
		out = ebp;
		MatrixSetEulerAngles(out, heading, pitch, roll);
	}
	else
	{
		roll = Node_rotation_angles_BITS(node_2)[2];
		pitch = Node_rotation_angles_BITS(node_2)[1];
		heading = Node_rotation_angles_BITS(node_2)[0];
		out = g_esp + 0x30u;
		MatrixSetEulerAngles(out, heading, pitch, roll);
		b = node_2 + 0x58u;
		a = g_esp + 0x30u;
		out = g_esp + 0xCu;
		Matrix3x3Multiply(out, a, b);
		b = g_esp + 0xCu;
		ebx = node_3 + 0x88u;
		ebp = node_2 + 0x88u;
		a = ebx;
		out = ebp;
		Matrix3x3Multiply(out, a, b);
		position = node_3 + 0x7Cu;
		point = node_2 + 0x4Cu;
		rotation = ebx;
		out = node_2 + 0x7Cu;
		x86_call(vcTransformPoint_entry, 0x00038E06u, 4, out, rotation, point, position);
		ignored_2 = g_edx;
	}
	eax = Node_flags(node_2);
	edx = 0u;
	if ((eax & 0x1000000u) != 0u)
	{
		if (stack_200000 != edx)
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
				edx = node_2 + 0x7Cu;
				stack = edx;
				stack_200000 = edx;
				ebx = stack;
				ecx = saved_position_delta;
				eax = stack_200000;
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t2;
				stack = node_3 + 0x7Cu;
				stack_5C = edx;
				stack_200000 = g_esp;
				ebx = stack_5C;
				ecx = stack;
				eax = stack_200000;
				f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
				t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
				MEMF(eax + 4u) = (float)f1;
				MEMF(eax + 8u) = (float)t3;
				vector = g_esp;
				matrix = node_3 + 0x88u;
				out = node_2 + 0x4Cu;
				Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored);
				edx = 0u;
			}
		}
		if (!L_038F67)
		{
			if (L_038F2E)
			{
				eax = node_2 + 0x7Cu;
				stack = eax;
				stack_200000 = eax;
				ebx = stack;
				ecx = saved_position_delta;
				eax = stack_200000;
				f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
				t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
				MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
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
			MEM32(ebp) = Node_rotation_BITS(node_3)[0];
			Node_rotation_BITS(node_2)[1] = Node_rotation_BITS(node_3)[1];
			Node_rotation_BITS(node_2)[2] = Node_rotation_BITS(node_3)[2];
			Node_rotation_BITS(node_2)[3] = Node_rotation_BITS(node_3)[3];
			Node_rotation_BITS(node_2)[4] = Node_rotation_BITS(node_3)[4];
			Node_rotation_BITS(node_2)[5] = Node_rotation_BITS(node_3)[5];
			Node_rotation_BITS(node_2)[6] = Node_rotation_BITS(node_3)[6];
			Node_rotation_BITS(node_2)[7] = Node_rotation_BITS(node_3)[7];
			Node_rotation_BITS(node_2)[8] = Node_rotation_BITS(node_3)[8];
			Node_position_BITS(node_2)[0] = Node_position_BITS(node_3)[0];
			Node_position_BITS(node_2)[1] = Node_position_BITS(node_3)[1];
			Node_position_BITS(node_2)[2] = Node_position_BITS(node_3)[2];
			eax = 0x3F800000u;
			Node_rotation_in_parent_BITS(node_2)[0] = 0x3F800000u;
			Node_rotation_in_parent_BITS(node_2)[1] = edx;
			Node_rotation_in_parent_BITS(node_2)[2] = edx;
			Node_rotation_in_parent_BITS(node_2)[3] = edx;
			Node_rotation_in_parent_BITS(node_2)[4] = 0x3F800000u;
			Node_rotation_in_parent_BITS(node_2)[5] = edx;
			Node_rotation_in_parent_BITS(node_2)[6] = edx;
			Node_rotation_in_parent_BITS(node_2)[7] = edx;
			Node_rotation_in_parent_BITS(node_2)[8] = 0x3F800000u;
			Node_position_in_parent_BITS(node_2)[0] = edx;
			Node_position_in_parent_BITS(node_2)[1] = edx;
			Node_position_in_parent_BITS(node_2)[2] = edx;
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
	ebx = saved_position_delta;
	ebp = saved_angle_delta;
	do
	{
		if (node_handle_4 != GameObjectLastHandle)
		{
			node_handle_2 = node_handle_4;
			GameObjectFromHandle(node_handle_2, &eax, &ignored, &ignored_2);
			node_3 = eax;
			edx = 0u;
		}
		else
			node_3 = GameObjectLastObject;
		if ((Node_flags(node_3) & 0x2001000u) == 0u)
		{
			position_delta = ebx;
			angle_delta = ebp;
			node_handle_5 = node_handle_4;
			node_handle_2 = saved_object_handle;
			GameObjectUpdateHierarchyTransforms(node_handle_2, node_handle_5, angle_delta, position_delta, &eax, &ignored_2);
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
	uint32_t eax = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_2 = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, node_start = 0, parent = 0, parent_handle = 0;
	uint32_t saved_template = 0;

	saved_template = template;
	node_handle = object_handle;
	if (node_handle == GameObjectLastHandle)
		node = GameObjectLastObject;
	else
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &ignored, &ignored_2, &ignored_3);
		if (node_handle != GameObjectLastHandle)
		{
			node_handle_2 = node_handle;
			GameObjectFromHandle(node_handle_2, &node_2, &ignored_2, &ignored_3);
			node = node_2;
		}
		else
			node = GameObjectLastObject;
	}
	node_start = saved_template;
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
	Node_position_BITS(node)[0] = NodeStart_position_BITS(node_start)[0];
	Node_position_BITS(node)[1] = NodeStart_position_BITS(node_start)[1];
	Node_position_BITS(node)[2] = NodeStart_position_BITS(node_start)[2];
	Node_rotation_BITS(node)[0] = NodeStart_rotation_BITS(node_start)[0];
	Node_rotation_BITS(node)[1] = NodeStart_rotation_BITS(node_start)[1];
	Node_rotation_BITS(node)[2] = NodeStart_rotation_BITS(node_start)[2];
	Node_rotation_BITS(node)[3] = NodeStart_rotation_BITS(node_start)[3];
	Node_rotation_BITS(node)[4] = NodeStart_rotation_BITS(node_start)[4];
	Node_rotation_BITS(node)[5] = NodeStart_rotation_BITS(node_start)[5];
	Node_rotation_BITS(node)[6] = NodeStart_rotation_BITS(node_start)[6];
	Node_rotation_BITS(node)[7] = NodeStart_rotation_BITS(node_start)[7];
	Node_rotation_BITS(node)[8] = NodeStart_rotation_BITS(node_start)[8];
	Node_rotation_in_parent_BITS(node)[0] = 0x3F800000u;
	Node_rotation_in_parent_BITS(node)[1] = ebx;
	Node_rotation_in_parent_BITS(node)[2] = ebx;
	Node_rotation_in_parent_BITS(node)[3] = ebx;
	Node_rotation_in_parent_BITS(node)[4] = 0x3F800000u;
	Node_rotation_in_parent_BITS(node)[5] = ebx;
	Node_rotation_in_parent_BITS(node)[6] = ebx;
	Node_rotation_in_parent_BITS(node)[7] = ebx;
	Node_rotation_in_parent_BITS(node)[8] = 0x3F800000u;
	Node_flags(node) = 0x9008040u;
	Node_state(node) = 2;
	parent = NodeStart_parent(node_start);
	if (parent != ebx)
	{
		node_handle_3 = node_handle;
		parent_handle = parent;
		node = GameObjectAttachChild(node, parent_handle, node_handle_3);
	}
	return node;
}

/* Draws a circle of a radius around a point, in the plane a matrix turns it to, in a colour: the
   editor's marks and ranges. */
void NodeDrawCircle(uint32_t object_handle, uint32_t center, uint32_t radius, uint32_t color, uint32_t matrix, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, line_color = 0, line_end = 0, line_start = 0, matrix_2 = 0, object_handle_2 = 0, out = 0, pitch = 0, roll = 0, rotation = 0, translation = 0;
	uint32_t saved_matrix = 0, saved_color = 0, saved_radius = 0, saved_center = 0;
	uint32_t t1 = 0, t11 = 0, t12 = 0;
	double f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x1A0u;
	saved_center = center;
	saved_radius = radius;
	saved_color = color;
	saved_matrix = matrix;
	object_handle_2 = object_handle;
	t1 = GameObjectLastHandle;
	MEM32(g_esp) = 0u;
	if (object_handle_2 != t1)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	pitch = g_esp + 4u;
	MEM32(g_esp + 0xCu) = saved_radius;
	heading = g_esp;
	matrix_2 = saved_matrix;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MatrixGetPitchHeading(matrix_2, heading, pitch);
	roll = 0u;
	pitch = MEM32(g_esp + 4u);
	heading = MEM32(g_esp);
	out = g_esp + 0x50u;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	roll = 0u;
	pitch = 0u;
	heading = 0x41700000u;
	out = g_esp + 0x2Cu;
	MEM32(g_esp) = 0x41700000u;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	MEM32(g_esp + 0x1Cu) = g_esp + 0xCu;
	MEM32(g_esp + 0x28u) = g_esp + 0x50u;
	MEM32(g_esp + 0x20u) = g_esp + 0x2Cu;
	MEM32(g_esp + 0x18u) = g_esp + 0xCu;
	edx = g_esp + 0x74u;
	esi = 0x18u;
	do
	{
		MEM32(g_esp + 8u) = edx;
		eax = MEM32(g_esp + 8u);
		ebx = MEM32(g_esp + 0x20u);
		ecx = MEM32(g_esp + 0x1Cu);
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		t3 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t4 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t5 = x87_round(t4 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		ecx = MEM32(edx + 4u);
		MEM32(g_esp + 0xCu) = MEM32(edx);
		eax = MEM32(edx + 8u);
		MEM32(g_esp + 0x10u) = ecx;
		MEM32(g_esp + 0x14u) = eax;
		MEM32(g_esp + 8u) = edx;
		eax = MEM32(g_esp + 8u);
		ebx = MEM32(g_esp + 0x28u);
		ecx = MEM32(g_esp + 0x18u);
		t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		t7 = x87_round(FLOAT_AT(ebx + 0x14u) * FLOAT_AT(ecx + 8u));
		f1 = x87_round(t7 + x87_round(x87_round(FLOAT_AT(ebx + 0x10u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0xCu) * FLOAT_AT(ecx))));
		t8 = x87_round(FLOAT_AT(ebx + 0x20u) * FLOAT_AT(ecx + 8u));
		t9 = x87_round(t8 + x87_round(x87_round(FLOAT_AT(ebx + 0x1Cu) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx + 0x18u) * FLOAT_AT(ecx))));
		MEMF(eax) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t9;
		MEM32(g_esp + 0x24u) = edx;
		MEM32(g_esp + 8u) = edx;
		ebx = MEM32(g_esp + 0x24u);
		ecx = saved_center;
		eax = MEM32(g_esp + 8u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t10 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t10;
		edx += 0xCu;
		t11 = esi;
		esi = t11 - 1u;
	} while (t11 != 1u);
	edi = saved_color - 0x1000000u;
	esi = g_esp + 0x80u;
	ebp = 0x17u;
	do
	{
		translation = 0u;
		rotation = 0u;
		line_color = edi;
		line_end = esi;
		line_start = esi - 0xCu;
		LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
		esi += 0xCu;
		t12 = ebp;
		ebp = t12 - 1u;
	} while (t12 != 1u);
	translation = 0u;
	rotation = 0u;
	line_color = edi;
	line_end = g_esp + 0x74u;
	line_start = g_esp + 0x188u;
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &eax, &ecx, &ebp);
	g_esp = g_esp + 0x1A0u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Turns a node by the angles given (added to rotation_angles) and moves it to the position given, if
   any, its descendants with it, and tells them they moved. */
uint32_t GameObjectSetPlacement(uint32_t placed_handle, uint32_t angle_delta, uint32_t position)
{
	uint32_t angle_delta_2 = 0, eax = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, parent_handle = 0, position_delta = 0, sender_handle = 0;
	uint32_t stack = 0, saved_position = 0, saved_angle_delta = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = placed_handle;
	saved_angle_delta = angle_delta;
	saved_position = position;
	node_handle = stack_200000;
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
	}
	else
		node = GameObjectLastObject;
	if (node == 0u)
	{
		node_handle_3 = node_handle;
		sender_handle = 0u;
		NodeSendMovedToSubtree(sender_handle, node_handle_3, &eax, &ignored_2);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (saved_position == 0u)
	{
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		position_delta = g_esp;
		angle_delta_2 = saved_angle_delta;
		node_handle_3 = node_handle;
		parent_handle = 0u;
		GameObjectUpdateHierarchyTransforms(parent_handle, node_handle_3, angle_delta_2, position_delta, &ignored_3, &ignored_2);
		node_handle_3 = node_handle;
		sender_handle = 0u;
		NodeSendMovedToSubtree(sender_handle, node_handle_3, &eax, &ignored_2);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	stack = node + 0x7Cu;
	stack_200000 = g_esp;
	ebx = saved_position;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	position_delta = g_esp;
	angle_delta_2 = saved_angle_delta;
	node_handle_3 = node_handle;
	parent_handle = 0u;
	GameObjectUpdateHierarchyTransforms(parent_handle, node_handle_3, angle_delta_2, position_delta, &ignored_3, &ignored_2);
	node_handle_3 = node_handle;
	sender_handle = 0u;
	NodeSendMovedToSubtree(sender_handle, node_handle_3, &eax, &ignored_2);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Moves a node to a position, its descendants with it, and tells them they moved. */
uint32_t GameObjectMoveTo(uint32_t edx, uint32_t moved_handle, uint32_t position)
{
	uint32_t angle_delta = 0, eax = 0, ebx = 0, ecx = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, node_handle_2 = 0, node_handle_3 = 0, parent_handle = 0, position_delta = 0, sender_handle = 0;
	uint32_t stack_1C = 0, saved_position = 0, stack = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	stack = moved_handle;
	saved_position = position;
	eax = GameObjectLastHandle;
	node_handle = stack;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (node_handle != eax)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &edx);
	}
	else
		node = GameObjectLastObject;
	if (node != 0u)
	{
		stack_1C = node + 0x7Cu;
		stack = g_esp + 0xCu;
		ebx = saved_position;
		ecx = stack_1C;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		position_delta = g_esp + 0xCu;
		angle_delta = g_esp;
		node_handle_3 = node_handle;
		parent_handle = 0u;
		GameObjectUpdateHierarchyTransforms(parent_handle, node_handle_3, angle_delta, position_delta, &ignored_2, &edx);
		node_handle_3 = node_handle;
		sender_handle = 0u;
		NodeSendMovedToSubtree(sender_handle, node_handle_3, &ignored_2, &edx);
	}
	g_esp = g_esp + 0x18u;
	return edx;
}

/* Clears an action's done word (Action.done): CinemaNodeBegin and CinemaNodeEnd use it on a cinema
   event's action, so that it can run again. */
uint32_t GameObjectResetFlagWord(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MEM32(eax + 0x40u) = 0u;
		return eax;
	}
	eax = GameObjectLastObject;
	MEM32(eax + 0x40u) = 0u;
	return eax;
}

/* Returns the vc object a node holds (the first word of its type's part), 0 when the handle resolves to
   nothing; no type is read. */
uint32_t NodeGetVcObject(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = MEM32(eax + 0xD0u);
		return eax;
	}
	return eax;
}

/* A position on a SplineNode's spline moved on by the node's speed and wrapped within its range. */
uint32_t GameObjectWrapOffsetInRange(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, position_max = 0, position_min = 0, spline_node = 0, spline_node_2 = 0, spline_node_handle = 0, spline_node_handle_2 = 0;
	uint32_t saved_offset = 0;

	saved_offset = offset;
	spline_node_handle = object_handle;
	if (spline_node_handle != GameObjectLastHandle)
	{
		spline_node_handle_2 = spline_node_handle;
		GameObjectFromHandle(spline_node_handle_2, &spline_node, &ignored, &ignored_2);
		spline_node_2 = spline_node;
	}
	else
		spline_node_2 = GameObjectLastObject;
	eax = saved_offset + SplineNode_position_step(spline_node_2);
	position_max = SplineNode_position_max(spline_node_2);
	if ((int32_t)position_max < (int32_t)eax)
		eax += SplineNode_position_min(spline_node_2) - position_max;
	position_min = SplineNode_position_min(spline_node_2);
	if ((int32_t)eax < (int32_t)position_min)
		eax += position_max - position_min;
	return eax;
}

/* A spline's control point was moved: writes the point's new place into the vcSpline, in the spline
   object's frame, its two handles going with it, and recomputes the bounds. */
void SplineNodeMovePoint(uint32_t object_handle, uint32_t target_handle, uint32_t point_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, object_handle_2 = 0, out = 0, point_node = 0, point_node_2 = 0, point_node_handle = 0, point_node_handle_2 = 0, position = 0, rotation = 0, vector = 0;
	uint32_t saved_esi = 0, stack = 0, stack_8C = 0, saved_point_index = 0, saved_target_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x80u;
	saved_target_handle = target_handle;
	saved_point_index = point_index;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MEM32(g_esp + 0x30u) = eax;
		edi = eax;
	}
	else
	{
		edi = GameObjectLastObject;
		MEM32(g_esp + 0x30u) = edi;
	}
	point_node_handle = saved_target_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
		point_node_2 = point_node;
	}
	else
		point_node_2 = GameObjectLastObject;
	eax = MEM32(edi + 0xD0u);
	ecx = vcObjectCacheHandle;
	if (eax != ecx && eax != 0u && (eax & ~0xFFFFFFu) == 0u)
	{
		ecx = eax;
		edx = vcClassByType(eax >> 16);
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	}
	eax = MEM32(edi + 0xD4u);
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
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
	position = g_esp;
	rotation = g_esp + 0x38u;
	handle = MEM32(edi + 0xD0u);
	x86_call(vcSceneObjectGetTransform_entry, 0x0003AF43u, 3, handle, rotation, position);
	ignored_3 = g_eax;
	ignored = g_ecx;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	eax = saved_point_index;
	if (eax != 0xFFFFFFFFu)
	{
		esi = eax * 0x2Cu + MEM32(esi + 0x28u);
		matrix = g_esp + 0x38u;
		out = g_esp + 0x5Cu;
		saved_esi = esi;
		Matrix3x3Invert(out, matrix);
		stack_8C = g_esp;
		stack = point_node_2 + 0x7Cu;
		MEM32(g_esp + 0x34u) = g_esp + 0x18u;
		ebx = stack;
		ecx = stack_8C;
		eax = MEM32(g_esp + 0x34u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		edi = esi + 0xCu;
		stack_8C = edi;
		stack = g_esp + 0xCu;
		ebx = stack_8C;
		ecx = saved_esi;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t2;
		ebp = esi + 0x18u;
		stack_8C = ebp;
		stack = g_esp + 0x24u;
		ebx = stack_8C;
		ecx = saved_esi;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		vector = g_esp + 0x18u;
		matrix = g_esp + 0x5Cu;
		out = esi;
		Matrix3x3MultiplyVector(out, matrix, vector);
		stack_8C = g_esp + 0xCu;
		stack = edi;
		ebx = stack_8C;
		ecx = saved_esi;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		stack_8C = g_esp + 0x24u;
		stack = ebp;
		ebx = stack_8C;
		ecx = saved_esi;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
		t5 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		edi = MEM32(g_esp + 0x30u);
	}
	handle = MEM32(edi + 0xD4u);
	SplineComputeBounds(handle);
	handle = MEM32(edi + 0xD4u);
	x86_call(vcObjectMarkChanged_entry, 0x0003B0B8u, 1, handle);
	ignored_3 = g_eax;
	ignored_2 = g_edx;
	handle = MEM32(edi + 0xD0u);
	x86_call(vcObjectMarkChanged_entry, 0x0003B0C4u, 1, handle);
	ignored_3 = g_eax;
	ignored_2 = g_edx;
	g_esp = g_esp + 0x80u;
}

/* Writes a moved handle marker back into its spline: the in or out handle of a control point, from where
   the PointNode now is, in the spline's own axes. */
void GameObjectTargetActionApplyTransform(uint32_t object_handle, uint32_t target_handle, uint32_t point_index, uint32_t which_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, point_node = 0, point_node_2 = 0, point_node_handle = 0, point_node_handle_2 = 0, position = 0, rotation = 0, vector = 0;
	uint32_t stack = 0, stack_74 = 0, stack_78 = 0, saved_which_handle = 0, saved_point_index = 0, stack_1FFFFC = 0, stack_200000 = 0;
	uint32_t t2 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x60u;
	stack_200000 = object_handle;
	stack_1FFFFC = target_handle;
	saved_point_index = point_index;
	saved_which_handle = which_handle;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	point_node_handle = stack_1FFFFC;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
		point_node_2 = point_node;
	}
	else
		point_node_2 = GameObjectLastObject;
	eax = MEM32(edi + 0xD0u);
	ecx = vcObjectCacheHandle;
	if (eax != ecx && eax != 0u && (eax & ~0xFFFFFFu) == 0u)
	{
		ecx = eax;
		edx = vcClassByType(eax >> 16);
		vcObjectCacheHandle = ecx;
		vcObjectCacheData = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
	}
	eax = MEM32(edi + 0xD4u);
	if (eax != ecx)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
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
	position = g_esp + 0xCu;
	rotation = g_esp + 0x3Cu;
	handle = MEM32(edi + 0xD0u);
	x86_call(vcSceneObjectGetTransform_entry, 0x0003B1C5u, 3, handle, rotation, position);
	ignored_3 = g_eax;
	ignored = g_ecx;
	if (esi != 0u)
	{
		eax = saved_point_index;
		if (eax != 0xFFFFFFFFu)
		{
			esi = eax * 0x2Cu + MEM32(esi + 0x28u);
			matrix = g_esp + 0x3Cu;
			out = g_esp + 0x18u;
			Matrix3x3Invert(out, matrix);
			stack_1FFFFC = g_esp + 0xCu;
			stack = point_node_2 + 0x7Cu;
			stack_200000 = g_esp;
			ebx = stack;
			ecx = stack_1FFFFC;
			eax = stack_200000;
			f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			t2 = saved_which_handle;
			eax = t2;
			if (t2 == 0u)
			{
				stack_74 = g_esp;
				stack_78 = g_esp + 0x18u;
				esi += 0xCu;
				out = esi;
				matrix = stack_78;
				vector = stack_74;
				Matrix3x3MultiplyVector(out, matrix, vector);
			}
			else if (eax == 1u)
			{
				stack_74 = g_esp;
				stack_78 = g_esp + 0x18u;
				esi += 0x18u;
				out = esi;
				matrix = stack_78;
				vector = stack_74;
				Matrix3x3MultiplyVector(out, matrix, vector);
				handle = MEM32(edi + 0xD4u);
				x86_call(vcObjectMarkChanged_entry, 0x0003B276u, 1, handle);
				ignored_3 = g_eax;
				ignored_2 = g_edx;
				handle = MEM32(edi + 0xD0u);
				x86_call(vcObjectMarkChanged_entry, 0x0003B282u, 1, handle);
				ignored_3 = g_eax;
				ignored_2 = g_edx;
				g_esp = g_esp + 0x60u;
				return;
			}
		}
	}
	handle = MEM32(edi + 0xD4u);
	x86_call(vcObjectMarkChanged_entry, 0x0003B276u, 1, handle);
	ignored_3 = g_eax;
	ignored_2 = g_edx;
	handle = MEM32(edi + 0xD0u);
	x86_call(vcObjectMarkChanged_entry, 0x0003B282u, 1, handle);
	ignored_3 = g_eax;
	ignored_2 = g_edx;
	g_esp = g_esp + 0x60u;
}

/* A path's point was moved (in the editor, EditorModeOn): copies the PointNode's position into the
   PathNode's point. */
void PathNodeMovePoint(uint32_t object_handle, uint32_t source_handle, uint32_t index)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, path_node = 0, path_node_2 = 0, path_node_handle = 0, path_node_handle_2 = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t saved_index = 0, saved_source_handle = 0;

	saved_source_handle = source_handle;
	saved_index = index;
	path_node_handle = object_handle;
	if (path_node_handle != GameObjectLastHandle)
	{
		path_node_handle_2 = path_node_handle;
		GameObjectFromHandle(path_node_handle_2, &path_node, &ignored, &ignored_2);
		path_node_2 = path_node;
	}
	else
		path_node_2 = GameObjectLastObject;
	point_node_handle = saved_source_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
	}
	else
		point_node = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ecx = saved_index << 5;
		MEM32(ecx + PathNode_points(path_node_2)) = Node_position_BITS(point_node)[0];
		MEM32(ecx + PathNode_points(path_node_2) + 4u) = Node_position_BITS(point_node)[1];
		MEM32(ecx + PathNode_points(path_node_2) + 8u) = Node_position_BITS(point_node)[2];
	}
}

/* A fraction of a PathNode's length moved on by the node's speed and wrapped within 0 to 1. */
double PathNodeStepFraction(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0;
	uint32_t saved_offset = 0;
	double f0 = 0;

	saved_offset = offset;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	f0 = x87_round(x87_float(saved_offset) + FLOAT_AT(eax + 0xE0u));
	if (f0 > 1.0)
		f0 = x87_round(f0 - 1.0);
	if (f0 < 0.0f)
		f0 = x87_round(f0 + 1.0);
	return f0;
}

/* The pad port of a Player (Player.pad), for its rumble and to tell whose screen is whose. */
void PlayerGetPad(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t handle = 0, ignored = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, p_eax, p_ecx, &ignored);
		*p_eax = MEM32(*p_eax + 0x4Cu);
		return;
	}
	*p_eax = MEM32(GameObjectLastObject + 0x4Cu);
}

/* Unused: the end of PlayerGetPad split off by the disassembler; reads the pad of the last object
   resolved. */
uint32_t GameObjectLastGetName(void)
{
	uint32_t eax = 0;

	eax = MEM32(GameObjectLastObject + 0x4Cu);
	return eax;
}

/* Destroys the elements and the fourteen widgets of the screen that picks a Veritech. */
void VeritechChoiceScreenDestroyWidgets(uint32_t eax, uint32_t object, uint32_t edx)
{
	uint32_t eax_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen_handle = 0, veritech_choice_screen = 0;

	screen_handle = eax;
	veritech_choice_screen = object;
	ScreenDestroyElements(screen_handle, &ignored, &edx);
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[0];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[1];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[3];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[2];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[5];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[6];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[7];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[8];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[9];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[10];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[11];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[12];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(veritech_choice_screen)[13];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	esi = VeritechChoiceScreen_widgets(veritech_choice_screen)[4];
	if (esi != 0u)
	{
		handle = esi;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
}

/* Makes the Structure a stand-in node carries, at its position and rotation. */
uint32_t GameObjectCreateAtSourceTransform(uint32_t eax, uint32_t type)
{
	uint32_t eax_2 = 0, family = 0, ignored = 0, ignored_2 = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_handle = 0, start_data = 0, start_data_size = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x38u;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		player_stand_in_entity_node_handle = eax;
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 0xEu);
	MEM32(g_esp) = Node_position_BITS(player_stand_in_entity_node_2)[0];
	MEM32(g_esp + 4u) = Node_position_BITS(player_stand_in_entity_node_2)[1];
	MEM32(g_esp + 8u) = Node_position_BITS(player_stand_in_entity_node_2)[2];
	MEM32(g_esp + 0xCu) = Node_rotation_BITS(player_stand_in_entity_node_2)[0];
	MEM32(g_esp + 0x10u) = Node_rotation_BITS(player_stand_in_entity_node_2)[1];
	MEM32(g_esp + 0x14u) = Node_rotation_BITS(player_stand_in_entity_node_2)[2];
	MEM32(g_esp + 0x18u) = Node_rotation_BITS(player_stand_in_entity_node_2)[3];
	MEM32(g_esp + 0x1Cu) = Node_rotation_BITS(player_stand_in_entity_node_2)[4];
	MEM32(g_esp + 0x20u) = Node_rotation_BITS(player_stand_in_entity_node_2)[5];
	MEM32(g_esp + 0x24u) = Node_rotation_BITS(player_stand_in_entity_node_2)[6];
	MEM32(g_esp + 0x28u) = Node_rotation_BITS(player_stand_in_entity_node_2)[7];
	start_data_size = 0x38u;
	start_data = g_esp;
	type = saved_type;
	family = 5u;
	MEM32(g_esp + 0x2Cu) = Node_rotation_BITS(player_stand_in_entity_node_2)[8];
	MEM32(g_esp + 0x30u) = 0x42C80000u;
	MEM32(g_esp + 0x34u) = 0x42C80000u;
	GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x38u;
	return eax_2;
}

/* Makes the Entity a stand-in node carries, at the node's place, lifted (node and all) when it would
   start under the terrain. */
uint32_t GameObjectCreatePlacedAtSourceTransform(uint32_t ebx, uint32_t type, uint32_t source_handle, uint32_t arg3, uint32_t arg4)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, family = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, matrix = 0, moved_handle = 0, pitch = 0, player_stand_in_entity_node = 0, player_stand_in_entity_node_2 = 0, player_stand_in_entity_node_handle = 0, point = 0, position = 0, roll = 0, start_data = 0, start_data_size = 0;
	uint32_t stack = 0, saved_arg4 = 0, saved_arg3 = 0, saved_type = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x74u;
	saved_type = type;
	saved_arg3 = arg3;
	saved_arg4 = arg4;
	ebp = source_handle;
	if (ebp != GameObjectLastHandle)
	{
		player_stand_in_entity_node_handle = ebp;
		GameObjectFromHandle(player_stand_in_entity_node_handle, &player_stand_in_entity_node, &ignored, &ignored_2);
		player_stand_in_entity_node_2 = player_stand_in_entity_node;
	}
	else
		player_stand_in_entity_node_2 = GameObjectLastObject;
	x86_rep_stos32(g_esp + 0x18u, 0u, 0x17u);
	MEM32(g_esp + 0x4Cu) = 0u;
	roll = g_esp + 8u;
	MEM32(g_esp + 0x6Cu) = saved_arg4;
	pitch = g_esp + 4u;
	heading = g_esp;
	matrix = player_stand_in_entity_node_2 + 0x88u;
	MEM32(g_esp + 0x54u) = 0u;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	eax = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp + 8u);
	MEM32(g_esp + 0x24u) = MEM32(g_esp);
	MEM32(g_esp + 0x28u) = eax;
	MEM32(g_esp + 0x2Cu) = ecx;
	MEM32(g_esp + 0x58u) = 0u;
	MEM32(g_esp + 0x18u) = Node_position_BITS(player_stand_in_entity_node_2)[0];
	MEM32(g_esp + 0x1Cu) = Node_position_BITS(player_stand_in_entity_node_2)[1];
	MEM32(g_esp + 0x20u) = Node_position_BITS(player_stand_in_entity_node_2)[2];
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	if (ebx != 0u)
		MEM32(g_esp + 0x5Cu) = ebx;
	start_data_size = 0x5Cu;
	start_data = g_esp + 0x18u;
	type = saved_type;
	family = 2u;
	MEM32(g_esp + 0x60u) = saved_arg3;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
	MEM32(g_esp + 0xCu) = Node_position_BITS(player_stand_in_entity_node_2)[0];
	edi = eax;
	MEM32(g_esp + 0x10u) = Node_position_BITS(player_stand_in_entity_node_2)[1];
	point = g_esp + 0xCu;
	MEM32(g_esp + 0x14u) = Node_position_BITS(player_stand_in_entity_node_2)[2];
	LevelTerrainGetHeight(point, &ignored_3, &ebx, &ebp, &ignored_4, &f0);
	stack = float_to_bits((float)f0);
	if (f0 == -1.0)
	{
		eax = edi;
		g_esp = g_esp + 0x74u;
		return eax;
	}
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx != 0u)
	{
		edx = MEM32(MEM32(ecx) + 0x30u);
		if (x87_round(FLOAT_AT(ecx + 0xCu) - FLOAT_AT(edx)) < x87_float(stack))
		{
			f0_2 = x87_round(x87_float(stack) + FLOAT_AT(edx));
			MEMF(ecx + 0xCu) = (float)f0_2;
			position = g_esp + 0xCu;
			MEMF(g_esp + 0x10u) = (float)f0_2;
			moved_handle = ebp;
			GameObjectMoveTo(edx, moved_handle, position);
		}
	}
	eax = edi;
	g_esp = g_esp + 0x74u;
	return eax;
}

/* Makes the Player a stand-in node carries, named as the node, on the first open pad port
   (PadGetNthOpenPort). */
uint32_t PlayerStandInEntityNodeCreatePlayer(uint32_t eax, uint32_t type)
{
	uint8_t ecx = 0;
	uint32_t eax_2 = 0, edx = 0, esi = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, nth = 0, start_data = 0, start_data_size = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x48u;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 0x12u);
	if (saved_type != 0u)
	{
		eax_2 = 0u;
		g_esp = g_esp + 0x48u;
		return eax_2;
	}
	nth = 1u;
	eax_2 = PadGetNthOpenPort(nth);
	MEM32(g_esp) = eax_2;
	eax_2 = esi;
	edx = g_esp + 4u - esi;
	do
	{
		ecx = MEM8(eax_2);
		MEM8(edx + eax_2) = ecx;
		eax_2++;
	} while (ecx != 0u);
	start_data_size = 0x48u;
	start_data = g_esp;
	type = 0u;
	family = 1u;
	MEM32(g_esp + 0x44u) = 0u;
	GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x48u;
	return eax_2;
}

/* Makes the component a stand-in node carries, named as the node. */
uint32_t GameObjectCreateWithString(uint32_t source_handle, uint32_t type)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, start_data = 0, start_data_size = 0;
	uint32_t saved_source_handle = 0, saved_type = 0;

	g_esp = g_esp - 0x44u;
	saved_type = type;
	if (source_handle != GameObjectLastHandle)
	{
		handle = source_handle;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	saved_source_handle = source_handle;
	x86_rep_stos32(g_esp, 0u, 0x11u);
	object_handle = saved_source_handle;
	eax = NodeGetName(object_handle);
	edx = g_esp + 4u;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx) = ecx;
		edx++;
		eax++;
	} while (ecx != 0u);
	start_data_size = 0x44u;
	start_data = g_esp;
	type = saved_type;
	family = 7u;
	MEM32(g_esp) = source_handle;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x44u;
	return eax;
}

/* A stand-in node was moved: sends its position and rotation to what it carries (message 0xF000), unless
   it is only following it (PlayerStandInEntityNodeSendTransform). */
void PlayerStandInEntityNodeSendPlacement(uint32_t eax, uint32_t esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, object = 0, sender = 0;

	g_esp = g_esp - 0x30u;
	if ((uint32_t)PlayerStandInEntityNodeSendTransform != 0u)
	{
		edx = Node_position_BITS(eax)[1];
		MEM32(g_esp + 0x24u) = Node_position_BITS(eax)[0];
		ecx = Node_position_BITS(eax)[2];
		MEM32(g_esp + 0x28u) = edx;
		edx = Node_rotation_BITS(eax)[0];
		MEM32(g_esp + 0x2Cu) = ecx;
		ecx = Node_rotation_BITS(eax)[1];
		MEM32(g_esp) = edx;
		edx = Node_rotation_BITS(eax)[2];
		MEM32(g_esp + 4u) = ecx;
		ecx = Node_rotation_BITS(eax)[3];
		MEM32(g_esp + 8u) = edx;
		edx = Node_rotation_BITS(eax)[4];
		MEM32(g_esp + 0xCu) = ecx;
		ecx = Node_rotation_BITS(eax)[5];
		MEM32(g_esp + 0x10u) = edx;
		edx = Node_rotation_BITS(eax)[6];
		MEM32(g_esp + 0x14u) = ecx;
		ecx = Node_rotation_BITS(eax)[7];
		MEM32(g_esp + 0x18u) = edx;
		edx = Node_rotation_BITS(eax)[8];
		data_size = 0x30u;
		MEM32(g_esp + 0x1Cu) = ecx;
		data = g_esp;
		MEM32(g_esp + 0x20u) = edx;
		object = PlayerStandInEntityNode_object(eax);
		sender = 0u;
		message_id = 0xF000u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, object, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	}
	g_esp = g_esp + 0x30u;
}

/* The change of a hovering entity's turn speeds this frame: yaw towards the spec's rate times turn, less
   the faster it goes, and the roll's. */
uint32_t EntityComputeHoverTurnAcceleration(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t mass)
{
	uint32_t boost = 0, ecx = 0, edx = 0, entity = 0, entity_handle = 0, entity_spec = 0, ignored = 0, mass_2 = 0, mode = 0, speed_forward = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_handle = 0;
	double f0 = 0, roll_angle = 0;

	g_esp = g_esp - 0xCu;
	saved_handle = handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
	boost = EntitySpec_boost(edi);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.75 * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.75 * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(boost))));
	if (!(f0 > 0.75))
		f0 = 0.75;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) == 0.0f && (double)Entity_yaw_speed(esi) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			mode = 1u;
			mass_2 = saved_mass;
			entity_spec = edi;
			entity = esi;
			entity_handle = saved_handle;
			EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
			MEMF(ebx + 8u) = (float)f0;
		}
		g_esp = g_esp + 0xCu;
		return ebp;
	}
	f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(edi)) * (double)Entity_turn(esi))) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
	if (!(x87_round(f0 * (double)Entity_yaw_speed(esi)) >= 0.0f))
	{
		ecx = EntitySpec_yaw_brake(edi);
		stack = float_to_bits((float)-FLOAT_AT(ecx));
		if (f0 < x87_float(stack))
		{
			MEMF(ebx + 4u) = (float)x87_float(stack);
			roll_angle = (double)Entity_roll_angle(esi);
			Entity_flags(esi) &= ~0x800u;
			Entity_control_roll_BITS(esi) = edx;
			Entity_roll_target_BITS(esi) = edx;
			if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
			{
				mode = 1u;
				mass_2 = saved_mass;
				entity_spec = edi;
				entity = esi;
				entity_handle = saved_handle;
				EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
				MEMF(ebx + 8u) = (float)f0;
			}
			g_esp = g_esp + 0xCu;
			return ebp;
		}
	}
	else
	{
		ecx = EntitySpec_yaw_thrust(edi);
		stack = float_to_bits((float)-FLOAT_AT(ecx));
		if (f0 < x87_float(stack))
		{
			MEMF(ebx + 4u) = (float)x87_float(stack);
			roll_angle = (double)Entity_roll_angle(esi);
			Entity_flags(esi) &= ~0x800u;
			Entity_control_roll_BITS(esi) = edx;
			Entity_roll_target_BITS(esi) = edx;
			if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
			{
				mode = 1u;
				mass_2 = saved_mass;
				entity_spec = edi;
				entity = esi;
				entity_handle = saved_handle;
				EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
				MEMF(ebx + 8u) = (float)f0;
			}
			g_esp = g_esp + 0xCu;
			return ebp;
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	MEMF(ebx + 4u) = (float)f0;
	roll_angle = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		mode = 1u;
		mass_2 = saved_mass;
		entity_spec = edi;
		entity = esi;
		entity_handle = saved_handle;
		EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* The change of a walking entity's turn speeds this frame, from its turn control, its speed and its
   spec's turn rates, with the roll's. */
uint32_t EntityComputeGroundTurnAcceleration(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t mass)
{
	uint32_t boost = 0, ecx = 0, edx = 0, entity = 0, entity_handle = 0, entity_spec = 0, ignored = 0, mass_2 = 0, mode = 0, speed_forward = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_handle = 0;
	double f0 = 0, roll_angle = 0;

	g_esp = g_esp - 0xCu;
	saved_handle = handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
	boost = EntitySpec_boost(edi);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.7f * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.7f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(boost))));
	if (!(f0 > 0.7f))
		f0 = 0.7f;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) == 0.0f && (double)Entity_yaw_speed(esi) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			mode = edx;
			mass_2 = saved_mass;
			entity_spec = edi;
			entity = esi;
			entity_handle = saved_handle;
			EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
			MEMF(ebx + 8u) = (float)f0;
		}
		g_esp = g_esp + 0xCu;
		return ebp;
	}
	if ((MEM8(Entity_last_motion_flags_VA(esi)) & 1u) == 0u)
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate_air(edi)) * (double)Entity_turn(esi))) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(esi)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake_air(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust_air(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
	}
	else
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(edi)) * (double)Entity_turn(esi))) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(esi)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	MEMF(ebx + 4u) = (float)f0;
	roll_angle = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		mode = edx;
		mass_2 = saved_mass;
		entity_spec = edi;
		entity = esi;
		entity_handle = saved_handle;
		EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* A collision hull's update while switched on: once the ship it belongs to is gone it goes back to state
   0, switched off. */
uint32_t CollisionHullCheckShip(uint32_t entry, uint32_t object)
{
	uint32_t ecx = 0, game_object_entry = 0, handle = 0, ignored = 0, ignored_2 = 0, ship = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	ship = CollisionHullEntity_ship(object);
	if (ship != GameObjectLastHandle)
	{
		handle = ship;
		GameObjectFromHandle(handle, &game_object_entry, &ignored, &ignored_2);
	}
	else
		game_object_entry = GameObjectLastObject;
	if (game_object_entry == 0u)
	{
		game_object_entry = saved_entry;
		ecx = GameObjectEntry_flags(game_object_entry) | 1u;
		GameObjectEntry_next_state(game_object_entry) = 0;
		GameObjectEntry_flags(game_object_entry) = ecx;
	}
	return game_object_entry;
}

/* The nearest entity not on the armour's side within TargetInConeRange and TargetInConeHalfAngle of the
   way it aims; with its second argument 0, of the way player 1's camera looks. 0 for none. */
void FemalePowerArmorFindTargetInCone(uint32_t ebx, uint32_t ebp, uint32_t entity, uint32_t own_aim, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t a = 0, b = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, out = 0, player_handle = 0;
	double f0 = 0, f1 = 0, f3 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = entity;
	MEM32(g_esp + 8u) = own_aim;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp - 0x70u;
	ecx = TargetInConeRange_BITS;
	MEM32(ebp_2 + 0x28u) = TargetInConeNearerBy_BITS;
	eax = MEM32(ebp_2 + 0x7Cu);
	f0 = x87_cos(x87_round(8e+01 * 0.017453292f));
	MEM32(ebp_2 + 0x68u) = ecx;
	MEM32(ebp_2 + 0x50u) = 0u;
	MEMF(ebp_2 + 0x34u) = (float)f0;
	MEMF(ebp_2 + 0x4Cu) = (float)f0;
	g_esp = g_esp - 0x90u;
	if (eax == 0u)
	{
		player_handle = Players(0);
		if (player_handle != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = player_handle;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
		}
		else
			eax = GameObjectLastObject;
		if (eax != 0u)
		{
			eax = MEM32(eax + 0x50u);
			if (eax != 0u)
			{
				MEM32(ebp_2 + 0x58u) = MEM32(eax + 0x14u);
				MEM32(ebp_2 + 0x5Cu) = MEM32(eax + 0x20u);
				eax = MEM32(eax + 0x2Cu);
				MEM32(ebp_2 + 0x60u) = eax;
			}
		}
	}
	else
	{
		eax = MEM32(MEM32(ebp_2 + 0x78u) + 0x194u);
		if (eax != vcObjectCacheHandle)
		{
			if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
				eax = 0u;
			else
			{
				vcObjectCacheHandle = eax;
				eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
				vcObjectCacheData = eax;
			}
		}
		else
			eax = vcObjectCacheData;
		MEMF(ebp_2 + 4u) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u));
		MEMF(ebp_2 + 8u) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 0x10u);
		MEMF(ebp_2 + 0xCu) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 0x20u);
		MEMF(ebp_2 + 0x10u) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 4u);
		MEMF(ebp_2 + 0x14u) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 0x14u);
		MEMF(ebp_2 + 0x18u) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 0x24u);
		MEMF(ebp_2 + 0x1Cu) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 8u);
		MEMF(ebp_2 + 0x20u) = (float)FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 0x18u);
		f0 = FLOAT_AT((MEM32(eax + 0x294u) << 6) + MEM32(eax + 0xD0u) + 0x28u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 + 4u;
		MEMF(ebp_2 + 0x24u) = (float)f0;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2 - 0x20u;
		out = MEM32(g_esp);
		a = MEM32(g_esp + 4u);
		b = MEM32(g_esp + 8u);
		Matrix3x3MultiplyTransposeRight(out, a, b);
		edx = MEM32(ebp_2 - 0xCu);
		eax = MEM32(ebp_2);
		MEM32(ebp_2 + 0x58u) = MEM32(ebp_2 - 0x18u);
		MEM32(ebp_2 + 0x5Cu) = edx;
		g_esp = g_esp + 0xCu;
		MEM32(ebp_2 + 0x60u) = eax;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	edx = 0x128u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	MEM32(ebp_2 + 0x3Cu) = 0x128u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	do
	{
		edi_2 = MEM32(edx + GameObjectFamilies(2));
		eax = MEM32(edi_2 + 0x28u);
		ecx = 0u;
		MEM32(ebp_2 + 0x2Cu) = eax;
		MEM32(ebp_2 + 0x38u) = 0u;
		if ((int32_t)eax > 0)
		{
			do
			{
				esi_2 = MEM32((MEM32(edi_2) + 0x1Cu) * ecx + MEM32(edi_2 + 0x24u));
				if ((int32_t)(esi_2 & 0x7F800000u) > 0)
				{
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
					if (eax != 0u)
					{
						ecx = MEM32(ebp_2 + 0x78u);
						if (MEM32(eax + 0x2ACu) != MEM32(ecx + 0x184u))
						{
							MEM32(ebp_2 + 0x6Cu) = eax + 8u;
							MEM32(ebp_2 + 0x54u) = ecx + 8u;
							MEM32(ebp_2 + 0x30u) = ebp_2 + 0x40u;
							ebx_2 = MEM32(ebp_2 + 0x6Cu);
							ecx = MEM32(ebp_2 + 0x54u);
							eax = MEM32(ebp_2 + 0x30u);
							f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
							t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
							MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
							MEMF(eax + 4u) = (float)f1;
							MEMF(eax + 8u) = (float)t1;
							MEM32(ebp_2 + 0x6Cu) = ebp_2 + 0x40u;
							ebx_2 = MEM32(ebp_2 + 0x6Cu);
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
								MEMF(ebp_2 + 0x64u) = (float)f0;
							}
							else
								MEMF(ebp_2 + 0x64u) = (float)f0;
							MEM32(ebp_2 + 0x6Cu) = ebp_2 + 0x40u;
							MEM32(ebp_2 + 0x54u) = ebp_2 + 0x58u;
							ebx_2 = MEM32(ebp_2 + 0x54u);
							ecx = MEM32(ebp_2 + 0x6Cu);
							t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx + 8u));
							MEMF(ebp_2 + 0x7Cu) = (float)x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx))));
							if (!(x87_round(FLOAT_AT(ebp_2 + 0x68u) - FLOAT_AT(ebp_2 + 0x28u)) > FLOAT_AT(ebp_2 + 0x64u)) || !(FLOAT_AT(ebp_2 + 0x7Cu) > FLOAT_AT(ebp_2 + 0x34u)))
							{
								if (FLOAT_AT(ebp_2 + 0x64u) < FLOAT_AT(ebp_2 + 0x68u) && FLOAT_AT(ebp_2 + 0x7Cu) > FLOAT_AT(ebp_2 + 0x4Cu))
								{
									ecx = MEM32(ebp_2 + 0x64u);
									MEM32(ebp_2 + 0x4Cu) = MEM32(ebp_2 + 0x7Cu);
									MEM32(ebp_2 + 0x68u) = ecx;
									MEM32(ebp_2 + 0x50u) = esi_2;
								}
							}
							else
							{
								edx = MEM32(ebp_2 + 0x64u);
								MEM32(ebp_2 + 0x4Cu) = MEM32(ebp_2 + 0x7Cu);
								MEM32(ebp_2 + 0x68u) = edx;
								MEM32(ebp_2 + 0x50u) = esi_2;
							}
						}
					}
				}
				eax = MEM32(ebp_2 + 0x2Cu);
				ecx = MEM32(ebp_2 + 0x38u) + 1u;
				MEM32(ebp_2 + 0x38u) = ecx;
			} while ((int32_t)ecx < (int32_t)eax);
			edx = MEM32(ebp_2 + 0x3Cu);
		}
		edx += 4u;
		MEM32(ebp_2 + 0x3Cu) = edx;
	} while ((int32_t)edx <= 0x144);
	eax = MEM32(ebp_2 + 0x50u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = ebp_2 + 0x70u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_eax = eax;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Keeps a female power armour's target: the missile that has chased it longest, or else, once what it
   had is gone, the one FemalePowerArmorFindTargetInCone finds. */
uint32_t FemalePowerArmorUpdateTarget(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, entity_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, missile_handle = 0, missile_handle_2 = 0, own_aim = 0;

	entity_2 = entity;
	ecx = MEM32(entity_2 + 0x298u);
	eax = 0xFFFFFFFFu;
	if (ecx == 0u)
	{
		missile_handle_2 = Entity_incoming_missiles(entity_2)[0];
		if (missile_handle_2 != 0u)
		{
			ecx = Entity_incoming_since(entity_2)[0];
			if (ecx < 0xFFFFFFFFu)
			{
				eax = ecx;
				MEM32(entity_2 + 0x298u) = missile_handle_2;
			}
		}
		missile_handle_2 = Entity_incoming_missiles(entity_2)[1];
		if (missile_handle_2 != 0u)
		{
			ecx = Entity_incoming_since(entity_2)[1];
			if (ecx < eax)
			{
				eax = ecx;
				MEM32(entity_2 + 0x298u) = missile_handle_2;
			}
		}
		missile_handle_2 = Entity_incoming_missiles(entity_2)[2];
		if (missile_handle_2 != 0u)
		{
			ecx = Entity_incoming_since(entity_2)[2];
			if (ecx < eax)
			{
				eax = ecx;
				MEM32(entity_2 + 0x298u) = missile_handle_2;
			}
		}
		missile_handle = Entity_incoming_missiles(entity_2)[3];
		if (missile_handle != 0u && Entity_incoming_since(entity_2)[3] < eax)
			MEM32(entity_2 + 0x298u) = missile_handle;
		eax = MEM32(entity_2 + 0x298u);
	}
	else if (ecx != GameObjectLastHandle)
	{
		handle = ecx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		own_aim = 1u;
		entity = entity_2;
		FemalePowerArmorFindTargetInCone(ebx, ebp, entity, own_aim, &eax, &entity_2, &edi);
		MEM32(entity_2 + 0x298u) = eax;
	}
	return edi;
}

/* Aims a male power armour's model at its target: turns its aim nodes to where each weapon's shot would
   meet it, or straight ahead when the target is outside the angle they turn. */
uint32_t GameObjectUpdateNodeTowardsTarget(uint32_t node_handle)
{
	uint32_t aim_point = 0, aim_point_2 = 0, angle = 0, base = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, entity_5 = 0, entity_handle = 0, gun_spec = 0, handle = 0, handle_b = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, node = 0, out = 0, point = 0, position = 0, scale = 0, shooter_position = 0, shooter_velocity = 0, speed = 0, speed_2 = 0, target = 0, target_2 = 0, vector = 0;
	uint32_t stack = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = node_handle;
	ebp = stack_200000;
	if (ebp != GameObjectLastHandle)
	{
		entity_handle = ebp;
		GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
		entity_3 = entity_2;
	}
	else
		entity_3 = GameObjectLastObject;
	if (ebp != GameObjectLastHandle)
	{
		entity_handle = ebp;
		GameObjectFromHandle(entity_handle, &entity_2, &ignored, &ignored_2);
		entity_4 = entity_2;
	}
	else
		entity_4 = GameObjectLastObject;
	entity_5 = entity_4;
	entity_handle = ebp;
	ObjectGetTargetHandle(entity_handle, entity_5, &eax, &ignored);
	stack_200000 = eax;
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
		g_esp = g_esp + 0x24u;
		return eax;
	}
	gun_spec = Entity_gun_spec(entity_4);
	aim_point = g_esp + 0xCu;
	speed_2 = MEM32(WeaponSpec_speed(gun_spec));
	target = ebx;
	entity = entity_4;
	WeaponComputeInterceptAimPoint(eax, gun_spec, entity, target, speed_2, aim_point);
	aim_point_2 = g_esp;
	speed = MEM32(WeaponSpec_speed(Entity_launcher_spec(entity_4)));
	target_2 = ebx;
	shooter_velocity = entity_4 + 0x14u;
	shooter_position = entity_4 + 8u;
	EntityComputeLeadPoint(shooter_position, shooter_velocity, target_2, speed, aim_point_2);
	handle_b = stack_200000;
	entity_5 = entity_3;
	entity_handle = ebp;
	ObjectPairIsVisibleByHandle(entity_handle, entity_5, handle_b, &eax, &ebp);
	if (eax != 0u)
	{
		MEM32(entity_3 + 0x2A8u) = MEM32(ebx + 0xB8u);
		MEM32(entity_3 + 0x2ACu) = MEM32(ebx + 0xBCu);
		MEM32(entity_3 + 0x2B0u) = MEM32(ebx + 0xC0u);
		MEM32(entity_3 + 0x2B4u) = vcGameTime;
	}
	t1 = MEM32(entity_3 + 0x2A0u);
	eax = t1;
	if (t1 == 0u)
	{
		position = g_esp + 0xCu;
		node = 1u;
		model = Entity_model(entity_4);
		ObjectSetNodePosition(model, node, position);
		position = g_esp;
		node = 2u;
		model = Entity_model(entity_4);
		ObjectSetNodePosition(model, node, position);
		if (MEM32(entity_3 + 0x2B8u) != 0u)
		{
			stack = ebx + 0xB8u;
			node = 0u;
			model = Entity_model(entity_4);
			position = stack;
			eax = ObjectSetNodePosition(model, node, position);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		angle = MEM32(MEM32(entity_3 + 0x2A4u) + 0x650u);
		point = ebx + 0xB8u;
		entity_5 = entity_4;
		VectorAngleLessThan(entity_5, point, angle, &eax, &ebp);
		if (eax != 0u)
		{
			stack = ebx + 0xB8u;
			node = 0u;
			model = Entity_model(entity_4);
			position = stack;
			eax = ObjectSetNodePosition(model, node, position);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		eax = Entity_orientation_BITS(entity_4)[5];
		ecx = Entity_orientation_BITS(entity_4)[8];
		MEM32(g_esp + 0x18u) = Entity_orientation_BITS(entity_4)[2];
		scale = 0x447A0000u;
		MEM32(g_esp + 0x1Cu) = eax;
		vector = g_esp + 0x18u;
		base = entity_4 + 8u;
		out = g_esp + 0xCu;
		MEM32(g_esp + 0x20u) = ecx;
		VectorScaleAdd(out, base, vector, scale, &ignored_3, &ignored);
		position = g_esp + 0xCu;
		node = 0u;
		model = Entity_model(entity_4);
		eax = ObjectSetNodePosition(model, node, position);
		g_esp = g_esp + 0x24u;
		return eax;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 != 1u)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	position = g_esp + 0xCu;
	node = 1u;
	model = Entity_model(entity_4);
	ObjectSetNodePosition(model, node, position);
	if (MEM32(entity_3 + 0x2B8u) == 0u)
	{
		angle = MEM32(MEM32(entity_3 + 0x2A4u) + 0x650u);
		point = g_esp;
		entity_5 = entity_4;
		VectorAngleLessThan(entity_5, point, angle, &eax, &ebp);
		if (eax == 0u)
		{
			ecx = Entity_orientation_BITS(entity_4)[5];
			edx = Entity_orientation_BITS(entity_4)[8];
			MEM32(g_esp + 0x18u) = Entity_orientation_BITS(entity_4)[2];
			scale = 0x447A0000u;
			vector = g_esp + 0x18u;
			MEM32(g_esp + 0x1Cu) = ecx;
			base = entity_4 + 8u;
			out = g_esp;
			MEM32(g_esp + 0x20u) = edx;
			VectorScaleAdd(out, base, vector, scale, &ignored_3, &ignored);
		}
	}
	stack = g_esp;
	node = 0u;
	model = Entity_model(entity_4);
	position = stack;
	eax = ObjectSetNodePosition(model, node, position);
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Gives a Pod officer's sled its scene object, a clone of PodOfficerSledModel, and its shadow on the
   terrain below. */
void GameObjectCreateNodeFromClone(uint32_t esi)
{
	uint32_t arg4 = 0, arg5 = 0, arg6 = 0, eax = 0, ecx = 0, edx = 0, ground_object = 0, handle = 0, height_limit = 0, radius = 0, scene_object = 0;
	uint32_t stack = 0, stack_20 = 0, saved_eax = 0;
	double f0 = 0;

	handle = PodOfficerSledModel;
	g_esp = g_esp - 0xCu;
	eax = x86_call(vcObjectClone_entry, 0x000769FEu, 1, handle);
	f0 = (double)Entity_position(esi)[1];
	ecx = Entity_position_BITS(esi)[0];
	edx = Entity_position_BITS(esi)[2];
	Entity_model(esi) = eax;
	MEMF(g_esp + 4u) = (float)x87_round(f0 - 25.982f);
	MEM32(g_esp) = ecx;
	f0 = 25.982f;
	stack = g_esp;
	stack_20 = float_to_bits((float)x87_round(f0 + f0));
	saved_eax = eax;
	MEM32(g_esp + 8u) = edx;
	eax = LevelTerrainGetObject();
	ground_object = eax;
	scene_object = saved_eax;
	radius = stack_20;
	height_limit = 0x435C0000u;
	arg4 = stack;
	arg5 = 0x42340000u;
	arg6 = 0x42870000u;
	ShadowCreateForObject(ground_object, scene_object, radius, height_limit, arg4, arg5, arg6);
	g_esp = g_esp + 0xCu;
}

/* Points the Gladiator's aim node at where its shot would meet the target. */
uint32_t GameObjectSetNodePositionFromTarget(uint32_t object_handle)
{
	uint32_t aim_point = 0, eax = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, model = 0, node = 0, position = 0, speed = 0, speed_2 = 0, target = 0;

	entity_handle = object_handle;
	g_esp = g_esp - 0xCu;
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity_2, &ignored, &ignored_2);
		entity_3 = entity_2;
	}
	else
		entity_3 = GameObjectLastObject;
	entity_4 = entity_3;
	entity_handle_2 = entity_handle;
	ObjectGetTargetHandle(entity_handle_2, entity_4, &eax, &ignored);
	if (eax != GameObjectLastHandle)
	{
		entity_4 = entity_3;
		entity_handle_2 = entity_handle;
		ObjectGetTargetHandle(entity_handle_2, entity_4, &eax, &ignored);
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		aim_point = g_esp;
		speed = WeaponSpec_speed(Entity_gun_spec(entity_3));
		speed_2 = MEM32(speed);
		target = eax;
		entity = entity_3;
		WeaponComputeInterceptAimPoint(eax, speed, entity, target, speed_2, aim_point);
		position = g_esp;
		node = 0u;
		model = Entity_model(entity_3);
		eax = ObjectSetNodePosition(model, node, position);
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
	eax = 0u;
	return eax;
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
	uint32_t eax = 0, entity_ai = 0, handle = 0, ignored = 0, ignored_2 = 0, target_handle_2 = 0;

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
			{
				handle = target_handle_2;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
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
	uint32_t ai_pool = 0, ai_pool_2 = 0, ebx = 0, esi = 0;

	ai_pool = pool;
	AIPoolReleasingAll = 1u;
	esi = 0u;
	ebx = ai_pool;
	do
	{
		if (ai_pool != 0u && (int32_t)esi >= 0 && (int32_t)esi < 0x26 && ebx != 0u)
		{
			ai_pool_2 = ai_pool;
			AIPool_current(ai_pool) = esi;
			EntityAIPoolReleaseCurrent(ai_pool_2);
		}
		esi++;
		ebx += 0x300u;
	} while ((int32_t)esi < 0x26);
	AIPoolReleasingAll = 0u;
	MEM32(ai_pool + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(ai_pool) = 0;
	AIPool_live_count(ai_pool) = 0;
}

/* Whether the object of a handle is alive, by its family (bits 18 to 22): family 1 through its entity,
   family 2 an entity not destroyed and with hit points above 0, 5 and 6 by StructureIsAlive and
   ItemIsAlive, 11 (path points) always, any other never. */
void ObjectHandleIsAlive(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, object_handle = 0, structure_handle = 0;
	uint32_t jump_target = 0;

	eax = handle;
	if (eax == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	*p_ecx = (((int32_t)eax >> 18) & 0x1Fu) - 1u;
	if (*p_ecx > 0xAu)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	*p_edx = MEM8(*p_ecx + 0x9C790u);
	jump_target = MEM32(*p_edx * 4u + 0x9C778u);
	switch (jump_target)
	{
	case 0x09C708u:
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, p_ecx, p_edx);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			eax = 0u;
			*p_eax = eax;
			return;
		}
		eax = MEM32(eax + 0x44u);
		break;
	case 0x09C727u:
		break;
	case 0x09C75Cu:
		eax = 1u;
		*p_eax = eax;
		return;
	case 0x09C762u:
		structure_handle = eax;
		*p_eax = eax;
		StructureIsAlive(structure_handle, p_eax, p_ecx, p_edx);
		return;
	case 0x09C76Bu:
		object_handle = eax;
		*p_eax = eax;
		ItemIsAlive(object_handle, p_eax, p_ecx, p_edx);
		return;
	case 0x09C774u:
		eax = 0u;
		*p_eax = eax;
		return;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, p_ecx, p_edx);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u || !(FLOAT_AT(eax + 0x174u) > 0.0f))
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	eax = 1u;
	*p_eax = eax;
}

/* Writes where the object of a handle is: a player's entity, an entity, a structure, an item or a node
   (the first point of a path or spawn group); 0 when it is not alive or has no place. */
uint32_t ObjectHandleGetPosition(uint32_t object_handle, uint32_t vector)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object = 0, vector3 = 0, vector3_2 = 0;
	uint32_t saved_vector = 0;
	uint32_t jump_target = 0;

	saved_vector = vector;
	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	for (;;)
	{
		eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
		if (eax > 0xAu)
		{
			eax = 0u;
			return eax;
		}
		jump_target = MEM32(MEM8(eax + 0x9C948u) * 4u + 0x9C930u);
		switch (jump_target)
		{
		case 0x09C7CEu:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
			{
				eax = 0u;
				return eax;
			}
			esi = MEM32(eax + 0x44u);
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
				continue;
			eax = 0u;
			return eax;
		case 0x09C7FAu:
			eax = 0u;
			return eax;
		case 0x09C7FEu:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			vector3_2 = saved_vector;
			object = eax;
			EntityCopyPosition(object, vector3_2);
			eax = 1u;
			return eax;
		case 0x09C82Cu:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			vector3 = saved_vector;
			Vector3_x_BITS(vector3) = MEM32(eax);
			Vector3_y_BITS(vector3) = MEM32(eax + 4u);
			Vector3_z_BITS(vector3) = MEM32(eax + 8u);
			eax = 1u;
			return eax;
		case 0x09C85Fu:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			vector3 = saved_vector;
			Vector3_x_BITS(vector3) = MEM32(eax + 0xCu);
			Vector3_y_BITS(vector3) = MEM32(eax + 0x10u);
			Vector3_z_BITS(vector3) = MEM32(eax + 0x14u);
			eax = 1u;
			return eax;
		case 0x09C893u:
			break;
		}
		break;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	ecx = ((int32_t)esi >> 11) & 0x7Fu;
	if (ecx != 0xFu)
	{
		if (ecx == 0xEu)
		{
			node_handle = esi;
			eax = NodeGetOwnPart(node_handle);
			if (eax == 0u || MEM32(eax) == 0u)
			{
				eax = 0u;
				return eax;
			}
			vector3 = saved_vector;
			Vector3_x_BITS(vector3) = MEM32(MEM32(eax + 8u));
			Vector3_y_BITS(vector3) = MEM32(MEM32(eax + 8u) + 4u);
			Vector3_z_BITS(vector3) = MEM32(MEM32(eax + 8u) + 8u);
			eax = 1u;
			return eax;
		}
		vector3 = saved_vector;
		Vector3_x_BITS(vector3) = MEM32(eax + 0x7Cu);
		Vector3_y_BITS(vector3) = MEM32(eax + 0x80u);
		Vector3_z_BITS(vector3) = MEM32(eax + 0x84u);
		eax = 1u;
		return eax;
	}
	node_handle = esi;
	eax = NodeGetOwnPart(node_handle);
	if (eax == 0u || MEM32(eax) == 0u)
	{
		eax = 0u;
		return eax;
	}
	vector3 = saved_vector;
	Vector3_x_BITS(vector3) = MEM32(MEM32(eax + 8u));
	Vector3_y_BITS(vector3) = MEM32(MEM32(eax + 8u) + 4u);
	Vector3_z_BITS(vector3) = MEM32(MEM32(eax + 8u) + 8u);
	eax = 1u;
	return eax;
}

/* Whose side the object of a handle is on: an entity's side (+0x184), a structure's is 1, a player's is
   its entity's; 0 for the rest or for a handle that is not valid (ObjectHandleIsAlive). */
uint32_t GameObjectHandleGetSide(uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	for (;;)
	{
		t1 = ((int32_t)esi >> 18) & 0x1Fu;
		eax = t1 - 1u;
		if (t1 != 1u)
			break;
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			eax = 0u;
			return eax;
		}
		esi = MEM32(eax + 0x44u);
		handle = esi;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax == 0u)
		{
			eax = 0u;
			return eax;
		}
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			eax = MEM32(eax + 0x184u);
			return eax;
		}
		eax = MEM32(GameObjectLastObject + 0x184u);
		return eax;
	}
	if (eax != 3u)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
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
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t jump_target = 0;

	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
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
				eax = 0u;
				return eax;
			case 0x09CBFEu:
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					eax = MEM32(eax + 0x194u);
					return eax;
				}
				eax = MEM32(GameObjectLastObject + 0x194u);
				return eax;
			case 0x09CC24u:
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					eax = MEM32(eax + 0x54u);
					return eax;
				}
				eax = MEM32(GameObjectLastObject + 0x54u);
				return eax;
			case 0x09CC44u:
				object_handle = esi;
				NodeGetSceneObject(object_handle, &eax, &ecx, &esi);
				return eax;
			}
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				break;
			esi = MEM32(eax + 0x44u);
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		} while (eax != 0u);
	}
	eax = 0u;
	return eax;
}

/* The hit points an object of a handle has now: an entity's (+0x174), a structure's (+0x34), an item's
   (+0x48), a player's entity's; 0 for an invalid handle and 1 for any other family. */
double GameObjectHandleGetHitPoints(uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0;

	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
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
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(eax + 0x174u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x174u);
			return f0;
		case 4:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(eax + 0x34u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x34u);
			return f0;
		case 5:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(eax + 0x48u);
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
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
		esi = MEM32(eax + 0x44u);
		handle = esi;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax == 0u)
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
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0;

	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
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
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(MEM32(MEM32(eax)));
				return f0;
			}
			f0 = FLOAT_AT(MEM32(MEM32(GameObjectLastObject)));
			return f0;
		case 4:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				f0 = x87_round((double)(int32_t)MEM32(eax + 0x3Cu) * FLOAT_AT(eax + 0x38u));
				return f0;
			}
			eax = GameObjectLastObject;
			f0 = x87_round((double)(int32_t)MEM32(eax + 0x3Cu) * FLOAT_AT(eax + 0x38u));
			return f0;
		case 5:
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(MEM32(MEM32(eax)));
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
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
		esi = MEM32(eax + 0x44u);
		handle = esi;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax == 0u)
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
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	for (;;)
	{
		t1 = ((int32_t)esi >> 18) & 0x1Fu;
		eax = t1 - 1u;
		if (t1 != 1u)
			break;
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			eax = 0u;
			return eax;
		}
		esi = MEM32(eax + 0x44u);
		handle = esi;
		ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		if (eax == 0u)
		{
			eax = 0u;
			return eax;
		}
	}
	if (eax != 1u)
	{
		eax = 0u;
		return eax;
	}
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		eax = MEM32(MEM32(MEM32(eax) + 0xE8u));
		return eax;
	}
	eax = MEM32(MEM32(MEM32(GameObjectLastObject) + 0xE8u));
	return eax;
}

/* Writes the orientation matrix of what a handle names (a player's entity, an entity, a structure or an
   item); 0 for anything else. */
uint32_t ObjectHandleGetOrientation(uint32_t object_handle, uint32_t matrix)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix3x3 = 0, matrix3x3_2 = 0, object = 0;
	uint32_t saved_matrix = 0;

	saved_matrix = matrix;
	esi = object_handle;
	handle = esi;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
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
				eax = 0u;
				return eax;
			case 1:
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				matrix3x3_2 = saved_matrix;
				object = eax;
				EntityCopyOrientation(object, matrix3x3_2);
				eax = 1u;
				return eax;
			case 4:
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				matrix3x3 = saved_matrix;
				Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax + 0xCu);
				Matrix3x3_xy_BITS(matrix3x3) = MEM32(eax + 0x10u);
				Matrix3x3_xz_BITS(matrix3x3) = MEM32(eax + 0x14u);
				Matrix3x3_yx_BITS(matrix3x3) = MEM32(eax + 0x18u);
				Matrix3x3_yy_BITS(matrix3x3) = MEM32(eax + 0x1Cu);
				Matrix3x3_yz_BITS(matrix3x3) = MEM32(eax + 0x20u);
				Matrix3x3_zx_BITS(matrix3x3) = MEM32(eax + 0x24u);
				Matrix3x3_zy_BITS(matrix3x3) = MEM32(eax + 0x28u);
				Matrix3x3_zz_BITS(matrix3x3) = MEM32(eax + 0x2Cu);
				eax = 1u;
				return eax;
			case 5:
				if (esi != GameObjectLastHandle)
				{
					handle = esi;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
				else
					eax = GameObjectLastObject;
				matrix3x3 = saved_matrix;
				Matrix3x3_xx_BITS(matrix3x3) = MEM32(eax + 0x18u);
				Matrix3x3_xy_BITS(matrix3x3) = MEM32(eax + 0x1Cu);
				Matrix3x3_xz_BITS(matrix3x3) = MEM32(eax + 0x20u);
				Matrix3x3_yx_BITS(matrix3x3) = MEM32(eax + 0x24u);
				Matrix3x3_yy_BITS(matrix3x3) = MEM32(eax + 0x28u);
				Matrix3x3_yz_BITS(matrix3x3) = MEM32(eax + 0x2Cu);
				Matrix3x3_zx_BITS(matrix3x3) = MEM32(eax + 0x30u);
				Matrix3x3_zy_BITS(matrix3x3) = MEM32(eax + 0x34u);
				Matrix3x3_zz_BITS(matrix3x3) = MEM32(eax + 0x38u);
				eax = 1u;
				return eax;
			}
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			}
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				break;
			esi = MEM32(eax + 0x44u);
			handle = esi;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
		} while (eax != 0u);
	}
	eax = 0u;
	return eax;
}

/* Writes the unit vector a player, entity, structure or item faces along, from its heading and pitch
   (its roll left out). */
void ObjectHandleGetForward(uint32_t object_handle, uint32_t direction, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, object_handle_2 = 0, out = 0, pitch = 0, roll = 0, vector = 0;
	uint32_t saved_direction = 0;
	uint32_t jump_target = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x30u;
	saved_direction = direction;
	object_handle_2 = object_handle;
	handle = object_handle_2;
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		eax = (((int32_t)object_handle_2 >> 18) & 0x1Fu) - 1u;
		if (eax <= 5u)
		{
			jump_target = MEM32(MEM8(eax + 0x9D0C4u) * 4u + 0x9D0BCu);
			switch (jump_target)
			{
			case 0x09D071u:
				matrix_2 = g_esp + 0xCu;
				object_handle = object_handle_2;
				ObjectHandleGetOrientation(object_handle, matrix_2);
				roll = g_esp + 8u;
				pitch = g_esp;
				heading = g_esp + 4u;
				matrix = g_esp + 0xCu;
				MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
				ecx = MEM32(g_esp);
				esi = saved_direction;
				pitch = ecx;
				heading = MEM32(g_esp + 4u);
				out = esi;
				VectorSetFromHeadingPitch(out, heading, pitch);
				vector = esi;
				VectorNormalize(ecx, vector, &ignored_3, p_ebx, p_ebp, &ignored64);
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
		EventData_distance_squared_BITS(event_data) = ecx;
		EventData_in_use(event_data) = ecx;
		EventData_point_BITS(event_data)[0] = ecx;
		EventData_point_BITS(event_data)[1] = ecx;
		EventData_point_BITS(event_data)[2] = ecx;
		EventData_position_BITS(event_data)[0] = ecx;
		EventData_position_BITS(event_data)[1] = ecx;
		EventData_position_BITS(event_data)[2] = ecx;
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
uint32_t EventDataCreate(uint32_t kind, uint32_t position, uint32_t arg2, uint32_t value, uint32_t rule, uint32_t point, uint32_t arg6, uint32_t row)
{
	uint32_t eax = 0, ecx = 0, event_data = 0, pool_row = 0, row_2 = 0, vector3 = 0;
	uint32_t saved_arg6 = 0, saved_point = 0, saved_rule = 0, saved_value = 0, saved_arg2 = 0, saved_position = 0, saved_kind = 0;

	saved_kind = kind;
	saved_position = position;
	saved_arg2 = arg2;
	saved_value = value;
	saved_rule = rule;
	saved_point = point;
	saved_arg6 = arg6;
	row_2 = row;
	if (row_2 == 0xFFFFFFFFu)
	{
		eax = 0u;
		return eax;
	}
	pool_row = row_2;
	event_data = EventDataAlloc(pool_row);
	ecx = 0u;
	if (event_data != 0u)
	{
		EventData_kind(event_data) = ecx;
		EventData_value(event_data) = ecx;
		EventData_rule(event_data) = ecx;
		EventData_unused_word(event_data) = ecx;
		EventData_distance_squared_BITS(event_data) = ecx;
		EventData_in_use(event_data) = ecx;
		EventData_point_BITS(event_data)[0] = ecx;
		EventData_point_BITS(event_data)[1] = ecx;
		EventData_point_BITS(event_data)[2] = ecx;
		EventData_position_BITS(event_data)[0] = ecx;
		EventData_position_BITS(event_data)[1] = ecx;
		EventData_position_BITS(event_data)[2] = ecx;
	}
	EventData_kind(event_data) = saved_kind;
	EventData_rule(event_data) = saved_rule;
	EventData_value(event_data) = saved_value;
	EventData_distance_squared_BITS(event_data) = saved_arg6;
	vector3 = saved_position;
	EventData_unused_word(event_data) = saved_arg2;
	EventData_in_use(event_data) = 1u;
	EventData_position_BITS(event_data)[0] = Vector3_x_BITS(vector3);
	EventData_position_BITS(event_data)[1] = Vector3_y_BITS(vector3);
	EventData_position_BITS(event_data)[2] = Vector3_z_BITS(vector3);
	vector3 = saved_point;
	EventData_point_BITS(event_data)[0] = Vector3_x_BITS(vector3);
	EventData_point_BITS(event_data)[1] = Vector3_y_BITS(vector3);
	EventData_point_BITS(event_data)[2] = Vector3_z_BITS(vector3);
	return event_data;
}

/* Builds a timed event from an EventData, its sender, its target, its due time and its row (+0xC set)
   and queues it (TimedEventAddUndelivered): what AIScheduleRule and AIScheduleStateStart end with. */
uint32_t TimedEventQueue(uint32_t esi, uint32_t edi, uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time, uint32_t row)
{
	uint32_t arg0 = 0, data_2 = 0, eax = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp) = sender;
	MEM32(g_esp + 8u) = due_time;
	data_2 = data;
	MEM32(g_esp + 4u) = target;
	arg0 = g_esp;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp + 0x10u) = data_2;
	MEM32(g_esp + 0x18u) = row;
	eax = TimedEventAddUndelivered(esi, edi, arg0);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* Builds a timed event from a sender, a target and an EventData and delivers it at once
   (TimedEventDeliverNow) without queueing it. */
uint32_t TimedEventSendNow(uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time)
{
	uint32_t data_2 = 0, eax = 0, event = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = target;
	MEM32(g_esp + 8u) = due_time;
	data_2 = data;
	event = g_esp;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp) = sender;
	MEM32(g_esp + 0x10u) = data_2;
	eax = TimedEventDeliverNow(event);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The leader's role handler: runs the leader's behaviour and keeps the way it is moving, its velocity
   made a unit vector, in the group. */
uint32_t AIGroupRunLeader(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t object, uint32_t entity_ai)
{
	uint32_t ecx = 0, entity = 0, entity_2 = 0, entity_ai_2 = 0, entity_ai_3 = 0, entity_handle = 0, esi = 0, ignored = 0, ignored_2 = 0, out = 0, owner = 0, vector = 0;
	double ignored64 = 0;

	esi = object;
	if (esi == 0u)
		return eax;
	entity_ai_2 = entity_ai;
	owner = EntityAI_owner(entity_ai_2);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	entity_2 = entity;
	entity_ai_3 = entity_ai_2;
	AIThink(entity_ai_3, entity_2);
	owner = EntityAI_owner(entity_ai_2);
	ecx = GameObjectLastHandle;
	if (owner != ecx)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ecx, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	esi += 0x60u;
	out = esi;
	entity_2 = entity;
	EntityCopyVelocity(entity_2, out, &eax, &ecx);
	vector = esi;
	VectorNormalize(ecx, vector, &eax, &ebx, &ebp, &ignored64);
	return eax;
}

/* Draws a spawn group in the editor: what is under it, and a line from each of its points to the next. */
void SpawnGroupNodeDraw(uint32_t object_handle, uint32_t object, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, line_color = 0, line_end = 0, line_start = 0, object_handle_2 = 0, point_count = 0, rotation = 0, translation = 0;

	ebp = data;
	data_2 = ebp;
	object_handle_2 = object_handle;
	GameObjectSendMessageToChildren(object_handle_2, data_2, &ignored, &ignored_2);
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
			translation = 0u;
			eax = SpawnGroupNode_points(object) + edi;
			rotation = 0u;
			line_color = 0xFF00B400u;
			line_end = eax + 0x30u;
			line_start = eax;
			LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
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
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t saved_slot = 0, saved_source_handle = 0;

	saved_source_handle = source_handle;
	saved_slot = slot;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	point_node_handle = saved_source_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
	}
	else
		point_node = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ecx = (saved_slot * 3u) << 4;
		MEM32(ecx + MEM32(esi + 0xD8u)) = Node_position_BITS(point_node)[0];
		MEM32(ecx + MEM32(esi + 0xD8u) + 4u) = Node_position_BITS(point_node)[1];
		MEM32(ecx + MEM32(esi + 0xD8u) + 8u) = Node_position_BITS(point_node)[2];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0xCu) = Node_rotation_BITS(point_node)[0];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x10u) = Node_rotation_BITS(point_node)[1];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x14u) = Node_rotation_BITS(point_node)[2];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x18u) = Node_rotation_BITS(point_node)[3];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x1Cu) = Node_rotation_BITS(point_node)[4];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x20u) = Node_rotation_BITS(point_node)[5];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x24u) = Node_rotation_BITS(point_node)[6];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x28u) = Node_rotation_BITS(point_node)[7];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x2Cu) = Node_rotation_BITS(point_node)[8];
	}
}

/* Sets and clears scene object flags of every entity a spawn group has made. */
uint32_t SpawnGroupNodeChangeMembersFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t clear = 0, eax = 0, ebp = 0, ebx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0, spawn_group_node = 0, spawn_group_node_handle = 0;
	uint32_t saved_clear_flags = 0, saved_set_flags = 0;

	saved_set_flags = set_flags;
	saved_clear_flags = clear_flags;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		spawn_group_node_handle = eax;
		GameObjectFromHandle(spawn_group_node_handle, &eax, &ignored, &ignored_2);
		spawn_group_node = eax;
	}
	else
		spawn_group_node = GameObjectLastObject;
	if (spawn_group_node != 0u)
	{
		eax = SpawnGroupNode_members_made(spawn_group_node);
		ebx = 0u;
		if ((int32_t)eax <= 0)
			return eax;
		ebp = saved_clear_flags;
		esi = spawn_group_node + 0xE8u;
		do
		{
			if (MEM32(esi + 0x194u) != 0u)
			{
				eax = MEM32(esi);
				if (eax != 0u)
				{
					if (eax != GameObjectLastHandle)
					{
						handle = eax;
						GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
					}
					else
						eax = GameObjectLastObject;
					if (eax != 0u)
					{
						clear = ebp;
						set = saved_set_flags;
						handle = MEM32(eax + 0x194u);
						x86_call(vcSceneObjectChangeFlags_entry, 0x0009F14Eu, 3, handle, set, clear);
						ignored_3 = g_eax;
						ignored = g_ecx;
						ignored_2 = g_edx;
					}
				}
			}
			eax = SpawnGroupNode_members_made(spawn_group_node);
			ebx++;
			esi += 4u;
		} while ((int32_t)ebx < (int32_t)eax);
	}
	return eax;
}

/* A water node's answer to being copied: gives the copy its own clone of the water, under the same name. */
void WaterNodeCopy(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, object_2 = 0;

	if (WaterNode_object(object) == 0u)
		return;
	eax = MEM32(data);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	object_2 = WaterNode_object(object);
	eax = x86_call(vcObjectClone_entry, 0x000A36F9u, 1, object_2);
	object_2 = WaterNode_object(object);
	esi = eax;
	eax = x86_call(vcObjectGetName_entry, 0x000A3707u, 1, object_2);
	name = eax;
	handle = esi;
	x86_call(vcObjectSetName_entry, 0x000A370Eu, 2, handle, name);
	MEM32(edi + 0xD4u) = esi;
}

/* The handle a node keeps at +0xD4: a WaterNode's object, or the AnimationNode a MSO stand-in is
   playing. */
void GameObjectGetAttachedObject(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t handle = 0, ignored = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, p_eax, p_ecx, &ignored);
	}
	else
		*p_eax = GameObjectLastObject;
	if (*p_eax != 0u)
	{
		*p_eax = MEM32(*p_eax + 0xD4u);
		return;
	}
}

/* Sets the rectangle of a screen element; VeritechChoiceScreenInit places its widgets with it. */
void GameObjectSetRect(uint32_t object_handle, uint32_t rect)
{
	uint32_t bottom = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object_handle_2 = 0, rect_2 = 0, right = 0, top = 0, vc_rect = 0;
	uint32_t saved_rect = 0;

	saved_rect = rect;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	vc_rect = saved_rect;
	bottom = vcRect_bottom(vc_rect);
	right = vcRect_right(vc_rect);
	top = vcRect_top(vc_rect);
	left = vcRect_left(vc_rect);
	rect_2 = eax + 4u;
	ignored_3 = x86_call(vcRectSet_entry, 0x000A5168u, 5, rect_2, left, top, right, bottom);
}

/* The AI's periodic check of its target (its event of kind 8): takes the assigned or the linked target
   when it is to, or one from its group, sends the owner 0x3EE when it gains a valid target and 0x3EF
   when it loses it, and schedules the next check (AIScheduleStateStart). */
void AIUpdateTarget(uint32_t ai_data, uint32_t owner_entity)
{
	uint32_t ai = 0, arg5 = 0, data = 0, data_size = 0, delay_ms = 0, eax = 0, edi = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, group = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, owner = 0, owner_2 = 0, owner_entity_2 = 0, target = 0, target_handle = 0;
	uint32_t stack = 0;

	entity_ai = ai_data;
	stack = 0u;
	if (entity_ai != 0u)
	{
		owner_entity_2 = owner_entity;
		if (owner_entity_2 == 0u || ((EntityAI_flags(entity_ai) >> 8) & 1u) != 0u)
			return;
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 4u) != 0u)
		{
			entity = owner_entity_2;
			entity_ai_2 = entity_ai;
			AITakeAssignedTarget(entity_ai_2, entity);
		}
		if ((MEM8(EntityAI_target_flags_VA(entity_ai)) & 2u) != 0u)
		{
			entity = owner_entity_2;
			entity_ai_2 = entity_ai;
			AITakeLinkedTarget(entity_ai_2, entity);
		}
		target = EntityAI_target(entity_ai);
		HandleIsValidTarget(target, &eax, &ignored);
		if ((uint32_t)EntityAI_detail(entity_ai) != 0u && (EntityAI_channels(entity_ai) & AIChannelMask) != 0u)
		{
			group = EntityAI_group(entity_ai);
			if (eax == 0u || AIGroup_count(group) > 1)
			{
				entity = owner_entity_2;
				EntityAI_target(entity_ai) = 0u;
				EntitySetTarget(entity);
				entity = owner_entity_2;
				owner = EntityAI_owner(entity_ai);
				ObjectGetTargetHandle(owner, entity, &eax, &ignored);
				target_handle = eax;
				entity_ai_2 = entity_ai;
				AISetTarget(entity_ai_2, target_handle);
				target = EntityAI_target(entity_ai);
				ObjectHandleIsAlive(target, &eax, &ignored, &ignored_3);
				if (eax == 0u)
				{
					edi = 0x100000u;
					if ((0x100000u & EntityAI_state_flags(entity_ai)) != 0u)
					{
						owner_2 = EntityAI_owner(entity_ai);
						data_size = 0u;
						data = 0u;
						entity_handle_2 = owner_2;
						entity_handle = owner_2;
						message_id = 0x3EFu;
						arg5 = 0u;
						GameObjectSendMessage(message_id, entity_handle, entity_handle_2, data, data_size, arg5, &ignored_2, &ignored, &ignored_3, &entity_ai);
						eax = MEM32(entity_ai + 4u) & ~0x100000u;
						MEM32(entity_ai + 4u) = eax;
						delay_ms = stack + 0x14u;
						entity = owner_entity_2;
						ai = entity_ai;
						AIScheduleStateStart(eax, ai, entity, delay_ms);
						return;
					}
					if (eax != 0u)
					{
						if ((EntityAI_state_flags(entity_ai) & edi) == 0u)
						{
							owner_2 = EntityAI_owner(entity_ai);
							data_size = 0u;
							data = 0u;
							entity_handle_2 = owner_2;
							entity_handle = owner_2;
							message_id = 0x3EEu;
							arg5 = 0u;
							GameObjectSendMessage(message_id, entity_handle, entity_handle_2, data, data_size, arg5, &ignored_2, &ignored, &ignored_3, &entity_ai);
							eax = MEM32(entity_ai + 4u) | edi;
							MEM32(entity_ai + 4u) = eax;
						}
					}
					delay_ms = stack + 0x14u;
					entity = owner_entity_2;
					ai = entity_ai;
					AIScheduleStateStart(eax, ai, entity, delay_ms);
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
				owner_2 = EntityAI_owner(entity_ai);
				data_size = 0u;
				data = 0u;
				entity_handle_2 = owner_2;
				entity_handle = owner_2;
				message_id = 0x3EEu;
				arg5 = 0u;
				GameObjectSendMessage(message_id, entity_handle, entity_handle_2, data, data_size, arg5, &ignored_2, &ignored, &ignored_3, &entity_ai);
				eax = MEM32(entity_ai + 4u) | edi;
				MEM32(entity_ai + 4u) = eax;
			}
			delay_ms = stack + 0x14u;
			entity = owner_entity_2;
			ai = entity_ai;
			AIScheduleStateStart(eax, ai, entity, delay_ms);
			return;
		}
		edi = 0x100000u;
		if ((0x100000u & EntityAI_state_flags(entity_ai)) != 0u)
		{
			owner_2 = EntityAI_owner(entity_ai);
			data_size = 0u;
			data = 0u;
			entity_handle_2 = owner_2;
			entity_handle = owner_2;
			message_id = 0x3EFu;
			arg5 = 0u;
			GameObjectSendMessage(message_id, entity_handle, entity_handle_2, data, data_size, arg5, &ignored_2, &ignored, &ignored_3, &entity_ai);
			eax = MEM32(entity_ai + 4u) & ~0x100000u;
			MEM32(entity_ai + 4u) = eax;
			delay_ms = stack + 0x14u;
			entity = owner_entity_2;
			ai = entity_ai;
			AIScheduleStateStart(eax, ai, entity, delay_ms);
			return;
		}
		if (eax != 0u)
		{
			if ((EntityAI_state_flags(entity_ai) & edi) == 0u)
			{
				owner_2 = EntityAI_owner(entity_ai);
				data_size = 0u;
				data = 0u;
				entity_handle_2 = owner_2;
				entity_handle = owner_2;
				message_id = 0x3EEu;
				arg5 = 0u;
				GameObjectSendMessage(message_id, entity_handle, entity_handle_2, data, data_size, arg5, &ignored_2, &ignored, &ignored_3, &entity_ai);
				eax = MEM32(entity_ai + 4u) | edi;
				MEM32(entity_ai + 4u) = eax;
			}
		}
		delay_ms = stack + 0x14u;
		entity = owner_entity_2;
		ai = entity_ai;
		AIScheduleStateStart(eax, ai, entity, delay_ms);
		return;
	}
}

/* Sorts a path graph node's neighbours for the route search: those still open first, the nearest to the
   goal before the others. */
void PathGraphNodeSortNeighbours(uint32_t node)
{
	uint32_t zero = 0;
	uint32_t base = 0, compare = 0, count = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, node_2 = 0, size = 0;

	node_2 = node;
	esi = 0u;
	g_esp = g_esp - 0x78u;
	eax = g_esp + 4u;
	edi = node_2 + 0x18u;
	do
	{
		if ((int32_t)MEM32(node_2 + 0x40u) <= (int32_t)esi)
		{
			MEM32(eax - 4u) = 0x49742400u;
			MEM32(eax) = 0xFFFFFFFFu;
			MEM32(eax + 4u) = 1u;
		}
		else
		{
			edx = MEM32(edi);
			ecx = edx * 0x54u;
			MEM32(eax - 4u) = MEM32(ecx + PathGraphNode_distance_to_goal_VA(PathNodes_VA));
			ebx = MEM32(ecx + PathGraphNode_open_VA(PathNodes_VA));
			MEM32(eax) = edx;
			zero = ebx == 0u;
			MEM32(eax + 4u) = zero;
		}
		edi += 4u;
		eax += 0xCu;
		esi++;
	} while ((int32_t)esi < 0xA);
	compare = 0xA8AA0u;
	size = 0xCu;
	count = 0xAu;
	base = g_esp;
	x86_call(crt_qsort, 0x000A9B63u, 4, base, count, size, compare);
	edx = 0u;
	if ((int32_t)MEM32(node_2 + 0x40u) <= 0)
	{
		g_esp = g_esp + 0x78u;
		return;
	}
	ecx = g_esp + 4u;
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
		edx++;
	} while ((int32_t)edx < (int32_t)MEM32(node_2 + 0x40u));
	g_esp = g_esp + 0x78u;
}

/* Whether a point is far from where the AI's route starts: at least four of the entity's radii away, and
   at least 10. */
uint32_t AIRouteStartIsFar(uint32_t object, uint32_t entity, uint32_t point)
{
	uint32_t eax = 0, ebx = 0, spec = 0, vector3 = 0;
	uint32_t stack = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = object;
	stack = stack_200000 + 0xD8u;
	ebx = stack;
	vector3 = point;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(vector3));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(vector3));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(vector3));
	stack_200000 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	spec = Entity_spec(entity);
	if ((spec == 0u || !(x87_round(FLOAT_AT(EntitySpec_radius(spec)) * 4.0) > x87_float(stack_200000))) && !(x87_float(stack_200000) < 1e+01))
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Takes an AI off its path: counts itself off it, keeps it as previous_path and stops the AI
   (AIActionStop). */
uint32_t AILeavePath(uint32_t ai_data)
{
	uint32_t eax = 0, edx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0, path = 0;

	entity_ai = ai_data;
	path = EntityAI_path(entity_ai);
	eax = NodeGetOwnPart(path);
	if (eax != 0u)
		MEM32(eax + 0x38u) = MEM32(eax + 0x38u) - 1u;
	owner = EntityAI_owner(entity_ai);
	edx = EntityAI_state_flags(entity_ai) & ~0x20400u;
	EntityAI_previous_path(entity_ai) = EntityAI_path(entity_ai);
	EntityAI_path(entity_ai) = 0u;
	EntityAI_state_flags(entity_ai) = edx;
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		entity_ai_2 = entity_ai;
		entity = AIActionStop(entity, entity_ai_2);
		return entity;
	}
	entity = GameObjectLastObject;
	entity_ai_2 = entity_ai;
	entity = AIActionStop(entity, entity_ai_2);
	return entity;
}

/* Brings an AI's path_node back into its path when past an end: round to the other end on a loop, turned
   about on a back-and-forth path; on any other path the AI leaves it where it is and 0 comes back. */
uint32_t AIValidatePathNode(uint32_t ai_data, uint32_t part)
{
	uint32_t eax = 0, ecx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, owner = 0, part_2 = 0, path_node = 0, state_flags = 0;

	part_2 = part;
	entity_ai = ai_data;
	path_node = EntityAI_path_node(entity_ai);
	if ((int32_t)path_node >= 0 && (int32_t)path_node < (int32_t)MEM32(part_2))
	{
		eax = 1u;
		return eax;
	}
	state_flags = EntityAI_state_flags(entity_ai);
	if (((state_flags >> 8) & 0x18u) != 0u)
	{
		if (((state_flags >> 8) & 0x10u) == 0u)
		{
			if ((int32_t)path_node < 0)
			{
				EntityAI_state_flags(entity_ai) = state_flags & ~0x200u;
				EntityAI_path_node(entity_ai) = 0;
				eax = 1u;
				return eax;
			}
			EntityAI_path_node(entity_ai) = MEM32(part_2) - 1u;
			EntityAI_state_flags(entity_ai) = state_flags | 0x200u;
			eax = 1u;
			return eax;
		}
		if (((state_flags >> 8) & 2u) == 0u)
		{
			EntityAI_path_node(entity_ai) = 0;
			eax = 1u;
			return eax;
		}
		EntityAI_path_node(entity_ai) = MEM32(part_2) - 1u;
		eax = 1u;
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
	EntityAI_destination_BITS(entity_ai)[0] = Entity_position_BITS(entity)[0];
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	ecx = Entity_position_BITS(entity)[1];
	owner = EntityAI_owner(entity_ai);
	EntityAI_destination_BITS(entity_ai)[1] = ecx;
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	entity_ai_2 = entity_ai;
	EntityAI_destination_BITS(entity_ai)[2] = Entity_position_BITS(entity)[2];
	AILeavePath(entity_ai_2);
	eax = 0u;
	return eax;
}

/* Adds to a route the neighbour of a node that is open and nearest the goal; 0 when there is none. */
void PathRouteAddBestNeighbour(uint32_t object, uint32_t path)
{
	uint32_t eax = 0, neighbour_count = 0, node_index = 0, path_2 = 0, path_graph_node = 0, path_graph_node_2 = 0;
	uint32_t saved_path = 0;

	saved_path = path;
	path_graph_node = object;
	neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
	if ((int32_t)neighbour_count <= 0)
		return;
	if ((int32_t)neighbour_count > 1)
	{
		path_graph_node_2 = path_graph_node;
		PathGraphNodeSortNeighbours(path_graph_node_2);
	}
	eax = PathGraphNode_neighbours(path_graph_node)[0];
	if (PathGraphNode_open(PathNodes(eax)) == 0u)
		return;
	node_index = eax;
	path_2 = saved_path;
	PathRouteAddNode(path_2, node_index);
}

/* Sets the node of its path the AI heads to (AIValidatePathNode brings it into range) and makes that
   point its origin. */
uint32_t AISetPathNode(uint32_t object, uint32_t table, uint32_t slot)
{
	uint32_t eax = 0, entity_ai = 0, entity_ai_2 = 0, part = 0, table_2 = 0;

	entity_ai = object;
	table_2 = table;
	part = table_2;
	entity_ai_2 = entity_ai;
	EntityAI_path_node(entity_ai) = slot;
	eax = AIValidatePathNode(entity_ai_2, part);
	if (eax != 0u)
	{
		eax = EntityAI_path_node(entity_ai);
		if ((int32_t)eax < (int32_t)MEM32(table_2))
		{
			eax = eax << 5;
			EntityAI_origin_BITS(entity_ai)[0] = MEM32(eax + MEM32(table_2 + 8u));
			EntityAI_origin_BITS(entity_ai)[1] = MEM32(eax + MEM32(table_2 + 8u) + 4u);
			EntityAI_origin_BITS(entity_ai)[2] = MEM32(eax + MEM32(table_2 + 8u) + 8u);
		}
	}
	return eax;
}

/* Puts an AI on a path (0 for none), forward or backward with the flags given: drops its route, stops
   it, leaves its old path, counts itself on the new one and starts at the nearest of its points it can
   see. */
uint32_t AIAssignPath(uint32_t ai_data, uint32_t target_node, uint32_t direction, uint32_t attach_flags)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, flags = 0, flags_2 = 0, from_position = 0, ignored = 0, ignored_2 = 0, mask = 0, max_distance = 0, node_handle = 0, object = 0, owner = 0, set = 0, slot = 0, table = 0, target_handle = 0, to_position = 0;
	uint32_t stack = 0, saved_edx_2 = 0, saved_edx = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_attach_flags = 0, saved_direction = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = ai_data;
	stack_1FFFFC = target_node;
	saved_direction = direction;
	saved_attach_flags = attach_flags;
	entity_ai = stack_200000;
	owner = EntityAI_owner(entity_ai);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ebx = saved_attach_flags;
	stack_200000 = eax;
	if (EntityAI_path(entity_ai) == stack_1FFFFC)
	{
		eax = saved_direction;
		if (eax != 1u)
		{
			if (eax == 0xFFFFFFFFu)
			{
				eax = EntityAI_state_flags(entity_ai);
				if (((eax >> 8) & 2u) != 0u)
				{
					if ((((eax ^ ebx) >> 8) & 4u) == 0u && (((eax ^ ebx) >> 8) & 8u) == 0u && (((eax ^ ebx) >> 8) & 0x10u) == 0u)
					{
						eax ^= ebx;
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
				if ((((eax ^ ebx) >> 8) & 4u) == 0u && (((eax ^ ebx) >> 8) & 8u) == 0u && (((eax ^ ebx) >> 8) & 0x10u) == 0u)
				{
					eax ^= ebx;
					if ((eax & 0x20000u) == 0u)
						return eax;
				}
			}
		}
	}
	ebp = 0u;
	EntityAI_route_start_BITS(entity_ai)[0] = 0u;
	EntityAI_route_start_BITS(entity_ai)[1] = 0u;
	EntityAI_route_start_BITS(entity_ai)[2] = 0u;
	x86_rep_stos32(entity_ai + 0xE4u, 0u, 0x64u);
	entity_ai_2 = entity_ai;
	EntityAI_route_count(entity_ai) = 0;
	EntityAI_route_cost_BITS(entity_ai) = 0u;
	EntityAI_route_found(entity_ai) = 0u;
	EntityAI_route_index(entity_ai) = 0;
	AIActionStop(eax, entity_ai_2);
	if (EntityAI_path(entity_ai) != 0u)
	{
		entity_ai_2 = entity_ai;
		AILeavePath(entity_ai_2);
	}
	eax = stack_1FFFFC;
	if (eax == ebp)
		return eax;
	node_handle = eax;
	eax = NodeGetOwnPart(node_handle);
	edi = eax;
	eax = saved_direction;
	EntityAI_path(entity_ai) = stack_1FFFFC;
	if (eax != 1u)
	{
		if (eax == 0xFFFFFFFFu)
		{
			eax = EntityAI_state_flags(entity_ai);
			EntityAI_path_node(entity_ai) = MEM32(edi) - 1u;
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
	set = ebx & 0x400u;
	MEM32(edi + 0x38u) = MEM32(edi + 0x38u) + 1u;
	ebp = entity_ai + 4u;
	mask = 0x400u;
	flags = ebp;
	FlagsSetMask(flags, mask, set);
	set = ebx & 0x800u;
	mask = 0x800u;
	flags = ebp;
	FlagsSetMask(flags, mask, set);
	set = ebx & 0x1000u;
	mask = 0x1000u;
	flags = ebp;
	FlagsSetMask(flags, mask, set);
	if ((ebx & 0x20000u) != 0u || (MEM8(edi + 0x2Cu) & 2u) != 0u)
		eax = 1u;
	else
		eax = 0u;
	set = eax;
	mask = 0x20000u;
	flags = ebp;
	FlagsSetMask(flags, mask, set);
	set = ebx & 0x800000u;
	mask = 0x800000u;
	flags = ebp;
	FlagsSetMask(flags, mask, set);
	set = ebx & 0x1000000u;
	mask = 0x1000000u;
	flags = ebp;
	FlagsSetMask(flags, mask, set);
	eax = 0u;
	stack_10 = 0u;
	stack_14 = 0x501502F9u;
	stack_18 = 0u;
	if ((int32_t)MEM32(edi) <= 0)
	{
		if (MEM32(entity_ai + 0xC8u) != MEM32(entity_ai + 0xD0u))
			MEM32(ebp) = MEM32(ebp) | 0x100u;
		return eax;
	}
	edx = stack_200000 + 8u;
	saved_edx = edx;
	stack_200000 = eax;
	for (;;)
	{
		saved_edx_2 = edx;
		stack = MEM32(edi + 8u) + eax;
		ebx = stack;
		ecx = saved_edx_2;
		f0 = x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		f2 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		stack_1FFFFC = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
		flags_2 = 0u;
		max_distance = float_to_bits((float)x87_round(x87_float(stack_1FFFFC) + 1.0));
		target_handle = 0u;
		entity_handle_2 = MEM32(entity_ai + 0x44u);
		to_position = MEM32(edi + 8u) + eax;
		from_position = edx;
		EntityLineOfSightClear(from_position, to_position, entity_handle_2, target_handle, max_distance, flags_2, &eax, &ebx, &ebp, &entity_ai);
		if (eax != 0u && x87_float(stack_1FFFFC) < x87_float(stack_14))
		{
			stack_14 = stack_1FFFFC;
			stack_10 = stack_18;
		}
		ecx = MEM32(edi);
		eax = stack_18 + 1u;
		stack_18 = eax;
		stack_200000 = stack_200000 + 0x20u;
		if ((int32_t)ecx <= (int32_t)eax)
			break;
		eax = stack_200000;
		edx = saved_edx;
	}
	eax = stack_10;
	if ((int32_t)ecx <= (int32_t)eax)
	{
		if (MEM32(entity_ai + 0xC8u) != MEM32(entity_ai + 0xD0u))
			MEM32(ebp) = MEM32(ebp) | 0x100u;
		return eax;
	}
	slot = eax;
	table = edi;
	object = entity_ai;
	eax = AISetPathNode(object, table, slot);
	if (MEM32(entity_ai + 0xC8u) != MEM32(entity_ai + 0xD0u))
		MEM32(ebp) = MEM32(ebp) | 0x100u;
	return eax;
}

/* Gives an AI a route through the path graph to a point: from the node nearest it (or the one it heads
   to) to the node nearest the point; a route that already ends there just goes on to its next node. */
void AIFindRouteToPoint(uint32_t edi, uint32_t ai, uint32_t point, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t ebx = *p_ebx;
	uint32_t ebp = *p_ebp;
	uint32_t esi = *p_esi;
	bool L_0AA6FF = false;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edx = 0, entity = 0, esi_2 = 0, goal_node = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, route = 0, route_list = 0, start_node = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = ai;
	MEM32(g_esp + 8u) = point;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	ecx = GameObjectLastHandle;
	g_esp = g_esp - 0xFD4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = MEM32(ebp_2 + 8u);
	eax = MEM32(esi_2 + 0x44u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	if (eax != ecx)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(ebp_2 + 0xCu);
	position = MEM32(g_esp);
	eax = PathNodeFindNearest(position);
	ecx = eax;
	eax = MEM32(esi_2 + 0x274u);
	ebx_2 = 0u;
	g_esp = g_esp + 4u;
	MEM32(g_esp + 0x10u) = ecx;
	if ((int32_t)eax <= 0 || ecx != MEM32(esi_2 + eax * 4u + 0xE0u))
	{
		L_0AA6FF = MEM32(esi_2 + 0x280u) == ebx_2;
		if (!L_0AA6FF)
		{
			ecx = MEM32(esi_2 + 0x278u);
			L_0AA6FF = (int32_t)ecx < (int32_t)ebx_2 || (int32_t)eax <= (int32_t)ebx_2 || (int32_t)eax <= (int32_t)ecx;
			if (!L_0AA6FF)
				edx = MEM32(esi_2 + ecx * 4u + 0xE4u);
		}
		if (L_0AA6FF)
		{
			eax = MEM32(esi_2 + 0x44u);
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			ecx = MEM32(eax + 8u);
			eax = MEM32(esi_2 + 0x44u);
			MEM32(g_esp + 0x14u) = ecx;
			if (eax != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			edx = MEM32(eax + 0xCu);
			eax = MEM32(esi_2 + 0x44u);
			t1 = GameObjectLastHandle;
			MEM32(g_esp + 0x18u) = edx;
			if (eax != t1)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x10u);
			ecx = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x20u) = eax;
			position = MEM32(g_esp);
			eax = PathNodeFindNearest(position);
			edx = eax;
			g_esp = g_esp + 4u;
		}
		esi_2 += 0xD8u;
		MEM32(esi_2) = ebx_2;
		MEM32(esi_2 + 4u) = ebx_2;
		MEM32(esi_2 + 8u) = ebx_2;
		x86_rep_stos32(esi_2 + 0xCu, 0u, 0x64u);
		x86_rep_stos32(g_esp + 0x2Cu, 0u, 0x3E8u);
		MEM32(g_esp + 0xFD4u) = 0u;
		eax = MEM32(ebp_2 + 0xCu);
		MEM32(esi_2 + 0x19Cu) = ebx_2;
		MEM32(esi_2 + 0x1A4u) = ebx_2;
		MEM32(esi_2 + 0x1A8u) = ebx_2;
		MEM32(esi_2 + 0x1A0u) = ebx_2;
		MEM32(g_esp + 0x20u) = MEM32(eax);
		ecx = MEM32(eax + 4u);
		eax = MEM32(eax + 8u);
		MEM32(g_esp + 0x24u) = ecx;
		ecx = MEM32(g_esp + 0x10u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		edx = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		MEM32(g_esp + 0xFD8u) = ebx_2;
		MEM32(g_esp + 0xFE4u) = ebx_2;
		MEM32(g_esp + 0xFDCu) = ebx_2;
		MEM32(g_esp + 0x34u) = eax;
		route_list = MEM32(g_esp);
		start_node = MEM32(g_esp + 4u);
		goal_node = MEM32(g_esp + 8u);
		eax = PathFindNodeRoute(route_list, start_node, goal_node);
		MEM32(g_esp + 0xFE4u) = eax;
		eax = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		route = MEM32(g_esp);
		entity = MEM32(g_esp + 4u);
		PathFindRouteCopyToEntity(route, entity);
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		return;
	}
	ecx = MEM32(esi_2 + 0x278u);
	if ((int32_t)(eax - 1u) <= (int32_t)ecx)
	{
		g_esp = g_esp + 4u;
		esi_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		ebx_2 = MEM32(g_esp);
		g_esp = ebp_2;
		ebp_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0xCu;
		*p_ebx = ebx_2;
		*p_ebp = ebp_2;
		*p_esi = esi_2;
		return;
	}
	MEM32(esi_2 + 0x278u) = ecx + 1u;
	g_esp = g_esp + 4u;
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	ebx_2 = MEM32(g_esp);
	g_esp = ebp_2;
	ebp_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	*p_ebx = ebx_2;
	*p_ebp = ebp_2;
	*p_esi = esi_2;
}

/* A CameraNode's draw: its children, then a green box with an arrow that shows where it faces. */
void CameraNodeDraw(uint32_t object, uint32_t esi, uint32_t node_handle, uint32_t sender)
{
	uint32_t bounds = 0, box = 0, color = 0, color_2 = 0, data = 0, ebp = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, object_2 = 0, object_handle = 0, percent = 0, rotation = 0, translation = 0;
	uint32_t saved_node_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_node_handle = node_handle;
	ebp = sender;
	ebx = object;
	data = esi;
	GameObjectSendMessageToChildren(node_handle, data, &ignored, &ignored_2);
	edi = ebx + 0x7Cu;
	translation = edi;
	ebx += 0x88u;
	rotation = ebx;
	line_color = 0xFF00B400u;
	line_box = g_esp;
	MEM32(g_esp) = 0xBF800000u;
	MEM32(g_esp + 4u) = 0xBF800000u;
	MEM32(g_esp + 8u) = 0xBF800000u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	MEM32(g_esp + 0x14u) = 0x3F800000u;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
	color_2 = 0xFF00B400u;
	bounds = g_esp;
	object_handle = saved_node_handle;
	NodeDrawFacingArrow(object_handle, bounds, color_2);
	if (ebp == 0u)
	{
		percent = 0x40400000u;
		color = edi;
		box = ebx;
		object_2 = esi;
		IndexedLineListDrawScaled(object_2, box, color, percent, &ignored_2, &ebp);
	}
	g_esp = g_esp + 0x18u;
}

/* A camera node that is on was moved: copies its position to CameraNodeTransform, and its matrix when it
   neither looks at a target nor follows the player. */
void CameraNodeCopyTransform(uint32_t eax)
{
	if ((uint32_t)Node_state(eax) == 1u)
	{
		CameraTransform_position_x_BITS(CameraNodeTransform_VA) = Node_position_BITS(eax)[0];
		CameraTransform_position_y_BITS(CameraNodeTransform_VA) = Node_position_BITS(eax)[1];
		CameraTransform_position_z_BITS(CameraNodeTransform_VA) = Node_position_BITS(eax)[2];
		if (CameraNode_follow_player(eax) == 0u && CameraNode_target(eax) == 0u)
		{
			CameraTransform_rotation_00_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[0];
			CameraTransform_rotation_01_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[1];
			CameraTransform_rotation_02_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[2];
			CameraTransform_rotation_10_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[3];
			CameraTransform_rotation_11_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[4];
			CameraTransform_rotation_12_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[5];
			CameraTransform_rotation_20_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[6];
			CameraTransform_rotation_21_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[7];
			CameraTransform_rotation_22_BITS(CameraNodeTransform_VA) = Node_rotation_BITS(eax)[8];
		}
	}
}

/* Builds CameraNodeTransform from a camera node: at its position, looking at its target plus
   target_offset or at the first player's entity (follow_player), the node turned to match; with neither,
   the node's own matrix. */
void CameraNodeBuildTransform(uint32_t eax, uint32_t ebp, uint32_t arg0)
{
	uint32_t a = 0, angle_delta = 0, arg5 = 0, b = 0, camera_object = 0, data = 0, data_size = 0, eax_2 = 0, ebp_2 = 0, ebx = 0, ecx = 0, edx = 0, entity_handle = 0, esi = 0, eye = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, matrix = 0, message_id = 0, node_handle = 0, object_handle = 0, out = 0, pitch = 0, placed_handle = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, position = 0, receiver = 0, roll = 0, sender = 0, target = 0, up = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, saved_eax = 0, saved_arg0 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x48u;
	saved_arg0 = arg0;
	esi = eax;
	eax_2 = esi + 0x7Cu;
	saved_eax = eax_2;
	CameraTransform_position_x_BITS(CameraNodeTransform_VA) = MEM32(eax_2);
	CameraTransform_position_y_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x80u);
	CameraTransform_position_z_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x84u);
	eax_2 = MEM32(esi + 0xD0u);
	if (eax_2 == 0u || MEM32(esi + 0xE0u) != 0u)
	{
		if (MEM32(esi + 0xE0u) == 0u)
		{
			CameraTransform_rotation_00_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x88u);
			CameraTransform_rotation_01_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x8Cu);
			CameraTransform_rotation_02_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x90u);
			CameraTransform_rotation_10_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x94u);
			CameraTransform_rotation_11_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x98u);
			CameraTransform_rotation_12_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x9Cu);
			CameraTransform_rotation_20_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA0u);
			CameraTransform_rotation_21_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA4u);
			CameraTransform_rotation_22_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA8u);
			g_esp = g_esp + 0x48u;
			return;
		}
		player_handle = Players(0);
		if (player_handle == 0u)
		{
			CameraTransform_rotation_00_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x88u);
			CameraTransform_rotation_01_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x8Cu);
			CameraTransform_rotation_02_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x90u);
			CameraTransform_rotation_10_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x94u);
			CameraTransform_rotation_11_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x98u);
			CameraTransform_rotation_12_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x9Cu);
			CameraTransform_rotation_20_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA0u);
			CameraTransform_rotation_21_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA4u);
			CameraTransform_rotation_22_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA8u);
			g_esp = g_esp + 0x48u;
			return;
		}
		edx = GameObjectLastHandle;
		if (player_handle != edx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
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
			CameraTransform_rotation_00_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x88u);
			CameraTransform_rotation_01_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x8Cu);
			CameraTransform_rotation_02_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x90u);
			CameraTransform_rotation_10_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x94u);
			CameraTransform_rotation_11_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x98u);
			CameraTransform_rotation_12_BITS(CameraNodeTransform_VA) = MEM32(esi + 0x9Cu);
			CameraTransform_rotation_20_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA0u);
			CameraTransform_rotation_21_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA4u);
			CameraTransform_rotation_22_BITS(CameraNodeTransform_VA) = MEM32(esi + 0xA8u);
			g_esp = g_esp + 0x48u;
			return;
		}
		if (player_handle != edx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
			player_handle = Players(0);
			edx = GameObjectLastHandle;
			player_2 = GameObjectLastObject;
		}
		else
			player = player_2;
		if (Player_entity_handle(player) != edx)
		{
			if (player_handle != edx)
			{
				player_handle_2 = player_handle;
				GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
			}
			else
				player = player_2;
			entity_handle = Player_entity_handle(player);
			GameObjectFromHandle(entity_handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = player_2;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0x3F800000u;
		MEM32(g_esp + 8u) = 0u;
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		b = esi + 0xD4u;
		a = eax_2 + 8u;
		out = g_esp + 0xCu;
		VectorAdd(out, a, b);
		up = g_esp;
		target = g_esp + 0xCu;
		eye = CameraNodeTransform_VA;
		camera_object = CameraNodeTransform_VA;
		CameraBuildLookAt(ebp, camera_object, eye, target, up);
		roll = g_esp + 0x14u;
		pitch = g_esp + 0x10u;
		heading = g_esp + 0xCu;
		matrix = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
		MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
		stack = esi + 0xACu;
		stack_54 = g_esp + 0xCu;
		stack_4C = g_esp;
		ebx = stack_54;
		ecx = stack;
		eax_2 = stack_4C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax_2 + 4u) = (float)f1;
		MEMF(eax_2 + 8u) = (float)t1;
		position = saved_eax;
		angle_delta = g_esp;
		placed_handle = saved_arg0;
		GameObjectSetPlacement(placed_handle, angle_delta, position);
		g_esp = g_esp + 0x48u;
		return;
	}
	ecx = MEM32(esi + 0xD4u);
	ebp_2 = esi + 0xD4u;
	MEM32(g_esp + 4u) = MEM32(esi + 0xD8u);
	MEM32(g_esp) = ecx;
	ecx = MEM32(esi + 0xDCu);
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	MEM32(g_esp + 0x14u) = 0u;
	MEM32(g_esp + 8u) = ecx;
	if ((eax_2 & 0x3F800u) != 0x800u)
	{
		if (eax_2 != GameObjectLastHandle)
		{
			handle = eax_2;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 != 0u)
		{
			stack = ebp_2;
			stack_4C = eax_2 + 0x7Cu;
			stack_54 = g_esp;
			ebx = stack_4C;
			ecx = stack;
			eax_2 = stack_54;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t2;
		}
	}
	else
	{
		node_handle = eax_2;
		PlayerStandInEntityNodeGetObject(node_handle, &eax_2, &ignored);
		ebx = eax_2;
		if (ebx != GameObjectLastHandle)
		{
			handle = ebx;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		x86_rep_stos32(g_esp + 0x18u, 0u, 0xCu);
		data_size = 0x30u;
		data = g_esp + 0x18u;
		receiver = ebx;
		sender = saved_arg0;
		message_id = 0xF003u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax_2, &ignored, &ignored_2, &esi);
		if (eax_2 != 0u)
		{
			b = ebp_2;
			a = g_esp + 0x3Cu;
			out = g_esp;
			VectorAdd(out, a, b);
		}
	}
	up = g_esp + 0xCu;
	target = g_esp;
	eye = CameraNodeTransform_VA;
	camera_object = CameraNodeTransform_VA;
	CameraBuildLookAt(ebp_2, camera_object, eye, target, up);
	roll = g_esp + 8u;
	pitch = g_esp + 4u;
	heading = g_esp;
	matrix = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	stack = esi + 0xACu;
	stack_54 = g_esp;
	stack_4C = g_esp + 0xCu;
	ebx = stack_54;
	ecx = stack;
	eax_2 = stack_4C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t3;
	esi = saved_arg0;
	position = saved_eax;
	angle_delta = g_esp + 0xCu;
	placed_handle = esi;
	GameObjectSetPlacement(placed_handle, angle_delta, position);
	object_handle = esi;
	NodeSendMoved(object_handle);
	g_esp = g_esp + 0x48u;
}

/* Enables or greys out an entry of a menu list (MenuListScreen.enabled and its label); if the cursor is
   on it, the cursor moves one entry off. */
void MenuListScreenSetEntryEnabled(uint32_t object_handle, uint32_t index, uint32_t value, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, edi = 0, element_handle = 0, enabled = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, menu_list_screen = 0, menu_list_screen_2 = 0, menu_list_screen_handle = 0, menu_list_screen_handle_2 = 0;
	uint32_t saved_value = 0, saved_index = 0;

	saved_index = index;
	saved_value = value;
	eax = GameObjectLastHandle;
	menu_list_screen_handle = object_handle;
	if (menu_list_screen_handle != eax)
	{
		menu_list_screen_handle_2 = menu_list_screen_handle;
		GameObjectFromHandle(menu_list_screen_handle_2, &eax, &ignored, &ignored_2);
		menu_list_screen = eax;
	}
	else
		menu_list_screen = GameObjectLastObject;
	edi = saved_index;
	if ((int32_t)edi >= 0 || (int32_t)edi < MenuListScreen_count(menu_list_screen))
	{
		eax = saved_value;
		if (MEM32(menu_list_screen + edi * 4u + 0x2C0u) == eax)
		{
			*p_eax = eax;
			return;
		}
		enabled = eax;
		MEM32(menu_list_screen + edi * 4u + 0x2C0u) = eax;
		element_handle = MEM32(menu_list_screen + edi * 4u + 0x374u);
		TextLabelElementSetEnabled(element_handle, enabled);
		eax = MenuListScreen_selected(menu_list_screen);
		if (eax != edi)
		{
			*p_eax = eax;
			return;
		}
		if ((int32_t)eax > 0)
		{
			menu_list_screen_2 = menu_list_screen;
			menu_list_screen_handle_2 = menu_list_screen_handle;
			MenuListScreen_selected(menu_list_screen) = eax - 1u;
			*p_eax = eax;
			MenuListScreenRefresh(menu_list_screen_handle_2, menu_list_screen_2, p_eax, &ignored_3, p_ebp);
			return;
		}
		menu_list_screen_2 = menu_list_screen;
		menu_list_screen_handle_2 = menu_list_screen_handle;
		MenuListScreen_selected(menu_list_screen) = eax + 1u;
		*p_eax = eax;
		MenuListScreenRefresh(menu_list_screen_handle_2, menu_list_screen_2, p_eax, &ignored_3, p_ebp);
		return;
	}
	*p_eax = eax;
}

/* Lets the story mode menu be answered again: accepted back to 0 and its list's choice cleared
   (MenuListScreenClearChosen). */
uint32_t StoryModeMenuScreenClearChoice(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, list = 0, story_mode_menu_screen = 0, story_mode_menu_screen_handle = 0, story_mode_menu_screen_handle_2 = 0;

	story_mode_menu_screen_handle = object_handle;
	if (story_mode_menu_screen_handle != GameObjectLastHandle)
	{
		story_mode_menu_screen_handle_2 = story_mode_menu_screen_handle;
		GameObjectFromHandle(story_mode_menu_screen_handle_2, &story_mode_menu_screen, &ignored, &ignored_2);
	}
	else
		story_mode_menu_screen = GameObjectLastObject;
	StoryModeMenuScreen_accepted(story_mode_menu_screen) = 0u;
	list = StoryModeMenuScreen_list(story_mode_menu_screen);
	return MenuListScreenClearChosen(list);
}

/* Tells the object behind a scene object that something ran into it (message 0xF002), with who it was,
   its velocity and the direction of the contact. */
void SceneObjectSendUserMessage(uint32_t sender, uint32_t hit, uint32_t scene_object, uint32_t hit_position)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender_2 = 0;
	uint32_t saved_hit_position = 0, saved_hit = 0, saved_sender = 0;

	g_esp = g_esp - 0x1Cu;
	saved_sender = sender;
	saved_hit = hit;
	saved_hit_position = hit_position;
	handle = scene_object;
	eax = x86_call(vcSceneObjectGetUser_entry, 0x000C75BDu, 1, handle);
	edx = eax;
	if (edx != 0u)
	{
		x86_rep_stos32(g_esp, 0u, 7u);
		eax = saved_hit;
		ecx = saved_sender;
		MEM32(g_esp + 0x10u) = MEM32(eax + 0x14u);
		esi = MEM32(eax + 0x18u);
		MEM32(g_esp + 0x18u) = MEM32(eax + 0x1Cu);
		eax = saved_hit_position;
		MEM32(g_esp + 0x14u) = esi;
		MEM32(g_esp + 4u) = MEM32(eax);
		esi = MEM32(eax + 4u);
		data_size = 0x1Cu;
		MEM32(g_esp + 0xCu) = MEM32(eax + 8u);
		data = g_esp;
		receiver = edx;
		sender_2 = ecx;
		message_id = 0xF002u;
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 8u) = esi;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender_2, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Works out how an entity banks this frame: its roll_target (from turn, or a full roll when control_roll
   asks) and the change of roll_speed towards it. */
void EntityComputeRollAcceleration(uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t mass, uint32_t mode, uint32_t *p_ebx, double *p_f0)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity_2 = 0, entity_spec = 0, ignored = 0, ignored_2 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1FFFF0 = 0, saved_mass = 0, saved_spec = 0, stack_1FFFFC = 0, saved_entity_handle = 0;
	uint32_t t1 = 0;
	double control_boost = 0, control_roll = 0, f0 = 0, f1 = 0, roll_target = 0, t2 = 0;

	saved_entity_handle = entity_handle;
	stack_1FFFFC = entity;
	saved_spec = spec;
	saved_mass = mass;
	stack_1FFFF0 = mode;
	player_handle = Players(0);
	entity_2 = stack_1FFFFC;
	f0 = (double)Entity_roll_angle(entity_2);
	stack_1FFFFC = float_to_bits((float)f0);
	stack_18 = 0u;
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		f0 = x87_float(stack_1FFFFC);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	player_handle = Players(1);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		f0 = x87_float(stack_1FFFFC);
	}
	else
		player = GameObjectLastObject;
	edx = 0u;
	if (stack_1FFFF0 != 2u)
		Entity_roll_target_BITS(entity_2) = edx;
	else
	{
		ecx = saved_entity_handle;
		if ((player_2 == edx || ecx != Player_entity_handle(player_2)) && (player == edx || ecx != Player_entity_handle(player)))
			Entity_roll_target_BITS(entity_2) = edx;
		else
		{
			control_roll = (double)Entity_control_roll(entity_2);
			eax = Entity_motion_flags(entity_2) & ~0x30u;
			Entity_motion_flags(entity_2) = eax;
			ecx = eax;
			if (control_roll == 0.0f)
				Entity_roll_target(entity_2) = (float)x87_round((double)Entity_turn(entity_2) * 6e+01);
			else
			{
				if (!((double)Entity_control_roll(entity_2) < 0.0f))
				{
					Entity_roll_target_BITS(entity_2) = 0x42B40000u;
					ecx |= 0x20u;
				}
				else
				{
					Entity_roll_target_BITS(entity_2) = 0xC2B40000u;
					ecx |= 0x10u;
				}
				control_boost = (double)Entity_control_boost(entity_2);
				Entity_motion_flags(entity_2) = ecx;
				if (control_boost == 0.0f)
					Entity_control_roll_BITS(entity_2) = edx;
			}
		}
	}
	if ((double)Entity_roll_target(entity_2) < 0.0001f && (double)Entity_roll_target(entity_2) > -0.0001f)
		Entity_roll_target_BITS(entity_2) = edx;
	t1 = Entity_flags(entity_2) & 0x800u;
	ecx = t1;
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
		stack_1FFFFC = float_to_bits((float)f1);
		if (f1 < 0.0001f && x87_float(stack_1FFFFC) > -0.0001f)
		{
			if ((double)Entity_control_roll(entity_2) != 0.0f || (double)Entity_roll_speed(entity_2) != 0.0f || !(x87_float(stack_1FFFFC) < 0.0001f) || !(x87_float(stack_1FFFFC) > -0.0001f))
			{
				f0 = x87_float(stack_18);
				*p_f0 = f0;
				return;
			}
			if (ecx == edx)
			{
				f0 = x87_float(stack_18);
				Entity_roll_angle_BITS(entity_2) = Entity_roll_target_BITS(entity_2);
				*p_f0 = f0;
				return;
			}
			t2 = (double)Entity_roll_target(entity_2);
			roll_target = (double)Entity_roll_target(entity_2);
			if (!(t2 > 0.0f))
			{
				Entity_roll_angle(entity_2) = (float)x87_round(roll_target + 1.8e+02);
				f0 = x87_float(stack_18);
				*p_f0 = f0;
				return;
			}
			Entity_roll_angle(entity_2) = (float)x87_round(roll_target - 1.8e+02);
			f0 = x87_float(stack_18);
			*p_f0 = f0;
			return;
		}
	}
	entity_spec = saved_spec;
	stack = float_to_bits((float)FLOAT_AT(EntitySpec_roll_rate(entity_spec)));
	stack_14 = float_to_bits((float)FLOAT_AT(EntitySpec_roll_thrust(entity_spec)));
	stack_1FFFF0 = float_to_bits((float)FLOAT_AT(EntitySpec_roll_brake(entity_spec)));
	if ((double)Entity_control_roll(entity_2) == 0.0f)
	{
		f1 = x87_round(f0 - (double)Entity_roll_target(entity_2));
		stack_1FFFFC = float_to_bits((float)f1);
		f1 = fabs(f1);
		stack_10 = float_to_bits((float)f1);
		f1 = x87_round(f1 * 0.05f);
		if (!(1.0 < f1))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = 0x3F800000u;
		if ((double)Entity_roll_speed(entity_2) != 0.0f)
		{
			if (!((double)Entity_roll_speed(entity_2) < 0.0f))
				f0 = 1.0;
			else
				f0 = -1.0;
			f1 = fabs((double)Entity_roll_speed(entity_2));
			stack_C = float_to_bits((float)f1);
			stack_8 = float_to_bits((float)x87_round(x87_round(f1 / x87_float(stack_1FFFF0)) * x87_float(saved_mass)));
			if (!(x87_round(x87_round(x87_round(FLOAT_AT(EntitySpec_roll_angle(entity_spec)) * f0) - x87_float(stack_1FFFFC)) / (double)Entity_roll_speed(entity_2)) < x87_float(stack_8)))
			{
				if (x87_round(x87_float(stack_1FFFFC) * f0) < 0.0f && x87_round(x87_round(x87_float(stack_10) - 2.0) / x87_float(stack_C)) > x87_float(stack_8))
					Entity_control_roll(entity_2) = (float)x87_round(f0 * x87_float(stack_18));
			}
			else
				Entity_control_roll(entity_2) = (float)f0;
		}
		else if (!(f0 > (double)Entity_roll_target(entity_2)))
			Entity_control_roll(entity_2) = (float)x87_round(1.0 * x87_float(stack_18));
		else
			Entity_control_roll(entity_2) = (float)x87_round(-1.0 * x87_float(stack_18));
	}
	f0 = x87_round(x87_round(x87_round(x87_round(x87_float(stack) * (double)Entity_control_roll(entity_2)) - (double)Entity_roll_speed(entity_2)) * x87_float(saved_mass)) * 30.30303f);
	stack_18 = float_to_bits((float)f0);
	if (!(x87_round(f0 * (double)Entity_roll_speed(entity_2)) >= 0.0f))
	{
		f0 = -x87_float(stack_1FFFF0);
		if (x87_float(stack_18) < f0)
		{
			stack_18 = float_to_bits((float)f0);
			f0 = x87_float(stack_18);
			*p_f0 = f0;
			return;
		}
		if (x87_float(stack_18) > x87_float(stack_1FFFF0))
			stack_18 = stack_1FFFF0;
		f0 = x87_float(stack_18);
		*p_f0 = f0;
		return;
	}
	f0 = -x87_float(stack_14);
	if (x87_float(stack_18) < f0)
	{
		stack_18 = float_to_bits((float)f0);
		f0 = x87_float(stack_18);
		*p_f0 = f0;
		return;
	}
	if (!(x87_float(stack_18) > x87_float(stack_14)))
	{
		f0 = x87_float(stack_18);
		*p_f0 = f0;
		return;
	}
	stack_18 = stack_14;
	f0 = x87_float(stack_18);
	*p_f0 = f0;
}

/* A LightNode's start: copies the template and takes the start record's light, or makes a white vcLight
   of range 1000. */
void LightNodeInit(uint32_t eax, uint32_t template, uint32_t object)
{
	uint32_t argument = 0, eax_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, node_start = 0, object_handle = 0, type = 0;

	node_start = template;
	object_handle = eax;
	NodeInitFromStart(object_handle, node_start);
	argument = NodeStart_argument(template);
	if (argument != 0u)
	{
		if ((int32_t)argument > 0)
		{
			handle = argument;
			x86_call(vcObjectAddRef_entry, 0x000C818Du, 1, handle);
			eax_2 = g_eax;
			ignored_2 = g_ecx;
			ignored = g_edx;
			LightNode_light(object) = eax_2;
		}
		Node_flags(object) |= 0x40u;
		return;
	}
	type = 3u;
	x86_call(vcObjectCreate_entry, 0x000C8118u, 1, type);
	eax_2 = g_eax;
	ignored = g_edx;
	LightNode_light(object) = eax_2;
	if (eax_2 == vcObjectCacheHandle)
	{
		eax_2 = vcObjectCacheData;
		if (eax_2 == 0u)
		{
			Node_flags(object) |= 0x40u;
			return;
		}
		MEM32(eax_2) = 0x3F800000u;
		MEM32(eax_2 + 4u) = 0x3F800000u;
		MEM32(eax_2 + 8u) = 0x3F800000u;
		MEM32(eax_2 + 0x18u) = 0x447A0000u;
		MEM32(eax_2 + 0x24u) = 4u;
		Node_flags(object) |= 0x40u;
		return;
	}
	if (eax_2 == 0u || (eax_2 & ~0xFFFFFFu) != 0u)
	{
		Node_flags(object) |= 0x40u;
		return;
	}
	vcObjectCacheHandle = eax_2;
	eax_2 = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax_2;
	if (eax_2 == 0u)
	{
		Node_flags(object) |= 0x40u;
		return;
	}
	MEM32(eax_2) = 0x3F800000u;
	MEM32(eax_2 + 4u) = 0x3F800000u;
	MEM32(eax_2 + 8u) = 0x3F800000u;
	MEM32(eax_2 + 0x18u) = 0x447A0000u;
	MEM32(eax_2 + 0x24u) = 4u;
	Node_flags(object) |= 0x40u;
}

/* A LightNode's draw, in its light's colour: a line and a box for a directional light, four circles for
   the others. */
void LightNodeDraw(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t draw_data)
{
	uint32_t box = 0, center = 0, color = 0, data = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, heading = 0, ignored = 0, ignored_2 = 0, light = 0, light_node = 0, line_box = 0, line_color = 0, line_color_2 = 0, line_end = 0, line_start = 0, matrix = 0, object_handle = 0, object_handle_2 = 0, out = 0, pitch = 0, position = 0, radius = 0, result = 0, roll = 0, rotation = 0, rotation_2 = 0, rotation_3 = 0, translation = 0, translation_2 = 0;
	uint32_t t5 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = draw_data;
	g_esp = g_esp - 0x80u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	light_node = eax;
	eax_2 = MEM32(g_esp + 0x94u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	object_handle = MEM32(g_esp + 4u);
	data = MEM32(g_esp + 8u);
	GameObjectSendMessageToChildren(object_handle, data, &ignored, &ignored_2);
	light = LightNode_light(light_node);
	g_esp = g_esp + 0xCu;
	if (light != vcObjectCacheHandle)
	{
		if (light == 0u || (light & ~0xFFFFFFu) != 0u)
			ebp_2 = 0u;
		else
		{
			vcObjectCacheHandle = light;
			eax_2 = MEM32((light & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(light >> 16) + 0x6Cu));
			vcObjectCacheData = eax_2;
			ebp_2 = eax_2;
		}
	}
	else
		ebp_2 = vcObjectCacheData;
	edi_2 = (((((uint8_t)x87_ftol(x87_round(FLOAT_AT(ebp_2) * 255.0)) | 0xFFFFFF00u) << 8) | (uint8_t)x87_ftol(x87_round(FLOAT_AT(ebp_2 + 4u) * 255.0))) << 8) | (uint8_t)x87_ftol(x87_round(FLOAT_AT(ebp_2 + 8u) * 255.0));
	if ((MEM8(ebp_2 + 0x24u) & 8u) == 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0x42480000u;
		edx = g_esp + 0x70u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		MEM32(g_esp + 0x30u) = 0u;
		MEM32(g_esp + 0x34u) = 0x3F800000u;
		MEM32(g_esp + 0x38u) = 0u;
		out = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch = MEM32(g_esp + 8u);
		roll = MEM32(g_esp + 0xCu);
		MatrixSetEulerAngles(out, heading, pitch, roll);
		g_esp = g_esp + 0x10u;
		MEM32(g_esp + 0x18u) = g_esp + 0x20u;
		MEM32(g_esp + 0x14u) = g_esp + 0x68u;
		MEM32(g_esp + 0x10u) = g_esp + 0x2Cu;
		MEM32(g_esp + 0x1Cu) = light_node + 0x7Cu;
		MEM32(g_esp + 0xCu) = 4u;
		do
		{
			eax_2 = MEM32(g_esp + 0x10u);
			ebx_2 = MEM32(g_esp + 0x14u);
			ecx_2 = MEM32(g_esp + 0x18u);
			t1 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(ecx_2 + 8u));
			t2 = x87_round(FLOAT_AT(ebx_2 + 0x14u) * FLOAT_AT(ecx_2 + 8u));
			f1 = x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x10u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0xCu) * FLOAT_AT(ecx_2))));
			t3 = x87_round(FLOAT_AT(ebx_2 + 0x20u) * FLOAT_AT(ecx_2 + 8u));
			t4 = x87_round(t3 + x87_round(x87_round(FLOAT_AT(ebx_2 + 0x1Cu) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2 + 0x18u) * FLOAT_AT(ecx_2))));
			MEMF(eax_2) = (float)x87_round(t1 + x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(ecx_2 + 4u)) + x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(ecx_2))));
			MEMF(eax_2 + 4u) = (float)f1;
			MEMF(eax_2 + 8u) = (float)t4;
			ecx_2 = MEM32(g_esp + 0x30u);
			edx = MEM32(g_esp + 0x34u);
			MEM32(g_esp + 0x20u) = MEM32(g_esp + 0x2Cu);
			eax_2 = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			eax_2 = MEM32(g_esp + 0x98u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			MEM32(g_esp + 0x2Cu) = ecx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MEM32(ebp_2 + 0x18u);
			MEM32(g_esp + 0x34u) = edx;
			edx = MEM32(g_esp + 0x28u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			object_handle_2 = MEM32(g_esp);
			center = MEM32(g_esp + 8u);
			radius = MEM32(g_esp + 0xCu);
			color = MEM32(g_esp + 0x10u);
			matrix = MEM32(g_esp + 0x14u);
			NodeDrawCircle(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
			eax_2 = MEM32(g_esp + 0x24u);
			g_esp = g_esp + 0x18u;
			t5 = eax_2;
			MEM32(g_esp + 0xCu) = t5 - 1u;
		} while (t5 != 1u);
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x80u;
		g_esp = g_esp + 0xCu;
		return;
	}
	ebp_2 += 0xCu;
	f0 = x87_round(FLOAT_AT(esi + 0x10u) * 0.33333334f);
	edx = esi + 4u;
	MEM32(g_esp + 0x18u) = ebp_2;
	MEMF(g_esp + 0xCu) = (float)f0;
	MEM32(g_esp + 0x14u) = edx;
	MEM32(g_esp + 0x10u) = g_esp + 0x2Cu;
	ebx_2 = MEM32(g_esp + 0x18u);
	ecx_2 = MEM32(g_esp + 0x14u);
	eax_2 = MEM32(g_esp + 0x10u);
	t6 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0xCu));
	t7 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0xCu)) + FLOAT_AT(ecx_2));
	t8 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0xCu)) + FLOAT_AT(ecx_2 + 4u));
	MEMF(eax_2 + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx_2 + 8u));
	MEMF(eax_2) = (float)t7;
	MEMF(eax_2 + 4u) = (float)t8;
	f0 = x87_round(FLOAT_AT(esi + 0x10u) * -0.33333334f);
	MEM32(g_esp + 0xCu) = ebp_2;
	MEM32(g_esp + 0x10u) = edx;
	MEMF(g_esp + 0x18u) = (float)f0;
	MEM32(g_esp + 0x14u) = g_esp + 0x20u;
	ebx_2 = MEM32(g_esp + 0xCu);
	ecx_2 = MEM32(g_esp + 0x10u);
	eax_2 = MEM32(g_esp + 0x14u);
	t9 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x18u));
	t10 = x87_round(x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x18u)) + FLOAT_AT(ecx_2));
	t11 = x87_round(x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x18u)) + FLOAT_AT(ecx_2 + 4u));
	MEMF(eax_2 + 8u) = (float)x87_round(t9 + FLOAT_AT(ecx_2 + 8u));
	MEMF(eax_2) = (float)t10;
	MEMF(eax_2 + 4u) = (float)t11;
	ecx_2 = MEM32(esi);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	edx = g_esp + 0x2Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	eax_2 = g_esp + 0x3Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx_2;
	line_start = MEM32(g_esp + 4u);
	line_end = MEM32(g_esp + 8u);
	line_color_2 = MEM32(g_esp + 0xCu);
	rotation_3 = MEM32(g_esp + 0x10u);
	translation_2 = MEM32(g_esp + 0x14u);
	LineVerticesDrawTransformed(line_start, line_end, line_color_2, rotation_3, translation_2, &ignored, &ignored_2, &ebp_2);
	f0 = x87_round(FLOAT_AT(esi + 0x10u) * 0.01f);
	edx = g_esp + 0x38u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	eax_2 = g_esp + 0x84u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	f1 = -f0;
	ecx_2 = g_esp + 0x58u;
	MEMF(g_esp + 0x58u) = (float)f1;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx_2;
	MEMF(g_esp + 0x60u) = (float)f1;
	edx = g_esp + 0x74u;
	MEMF(g_esp + 0x64u) = (float)f1;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edx;
	MEM32(g_esp + 0x90u) = 0x3F800000u;
	MEMF(g_esp + 0x6Cu) = (float)f0;
	MEM32(g_esp + 0x94u) = 0u;
	MEMF(g_esp + 0x70u) = (float)f0;
	MEM32(g_esp + 0x98u) = 0u;
	MEMF(g_esp + 0x74u) = (float)f0;
	MEM32(g_esp + 0x9Cu) = 0u;
	MEM32(g_esp + 0xA0u) = 0x3F800000u;
	MEM32(g_esp + 0xA4u) = 0u;
	MEM32(g_esp + 0xA8u) = 0u;
	MEM32(g_esp + 0xACu) = 0u;
	MEM32(g_esp + 0xB0u) = 0x3F800000u;
	result = MEM32(g_esp);
	box = MEM32(g_esp + 4u);
	rotation = MEM32(g_esp + 8u);
	position = MEM32(g_esp + 0xCu);
	BoundingBoxTransformByMatrix(result, box, rotation, position);
	ecx_2 = MEM32(esi);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi_2;
	eax_2 = g_esp + 0x84u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx_2;
	line_box = MEM32(g_esp + 4u);
	line_color = MEM32(g_esp + 8u);
	rotation_2 = MEM32(g_esp + 0xCu);
	translation = MEM32(g_esp + 0x10u);
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2, &ebp_2);
	g_esp = g_esp + 0x3Cu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x80u;
	g_esp = g_esp + 0xCu;
}

/* A Mac II cannon shell's landing: damages what it hit and what is around it, lets the AIs near notice,
   and makes the blast by what it struck. */
uint32_t MacIICannonWeaponImpact(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t object_handle)
{
	uint32_t arg5 = 0, attacker = 0, attacker_handle = 0, box = 0, center = 0, damage = 0, data = 0, data_size = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, inner_radius = 0, line_of_sight = 0, mac_ii_cannon_weapon = 0, mac_ii_cannon_weapon_2 = 0, mac_ii_cannon_weapon_handle = 0, mac_ii_cannon_weapon_handle_2 = 0, matrix = 0, matrix_2 = 0, message_id = 0, node = 0, outer_radius = 0, owner = 0, parent = 0, position = 0, position_2 = 0, radius = 0, receiver = 0, scale = 0, sender = 0, skip_count = 0, skip_handles = 0, source_handle = 0, type = 0;
	uint32_t stack = 0, stack_5C = 0, saved_object_handle = 0, saved_hit_direction = 0, saved_hit_position = 0, saved_hit = 0;
	double f0 = 0;

	g_esp = g_esp - 0x54u;
	saved_hit = hit;
	saved_hit_position = hit_position;
	saved_hit_direction = hit_direction;
	saved_object_handle = object_handle;
	mac_ii_cannon_weapon_handle = object_handle;
	if (mac_ii_cannon_weapon_handle != GameObjectLastHandle)
	{
		mac_ii_cannon_weapon_handle_2 = mac_ii_cannon_weapon_handle;
		GameObjectFromHandle(mac_ii_cannon_weapon_handle_2, &mac_ii_cannon_weapon, &ignored, &ignored_2);
		mac_ii_cannon_weapon_2 = mac_ii_cannon_weapon;
	}
	else
		mac_ii_cannon_weapon_2 = GameObjectLastObject;
	stack = HitRadialInnerRadius_BITS;
	stack_5C = HitRadialOuterRadius_BITS;
	if (mac_ii_cannon_weapon_2 == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x54u;
		return eax;
	}
	ebx = saved_hit;
	handle = MEM32(ebx + 0xCu);
	eax = x86_call(vcSceneObjectGetUser_entry, 0x000C9173u, 1, handle);
	ebp = eax;
	if (ebp != 0u)
	{
		owner = Weapon_owner(mac_ii_cannon_weapon_2);
		x86_rep_stos32(g_esp + 0x2Cu, 0u, 0xAu);
		data_size = 0x28u;
		f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(mac_ii_cannon_weapon_2)));
		MEM32(g_esp + 0x38u) = MEM32(ebx + 0xCu);
		eax = saved_hit_position;
		ecx = MEM32(eax);
		MEM32(g_esp + 0x30u) = owner;
		edx = MEM32(eax + 4u);
		MEM32(g_esp + 0x44u) = MEM32(eax + 8u);
		eax = saved_hit_direction;
		MEM32(g_esp + 0x3Cu) = ecx;
		MEMF(g_esp + 0x34u) = (float)f0;
		data = g_esp + 0x2Cu;
		receiver = ebp;
		MEMF(g_esp + 0x48u) = (float)-FLOAT_AT(eax);
		sender = 0u;
		message_id = 0xF001u;
		f0 = -FLOAT_AT(eax + 4u);
		MEM32(g_esp + 0x40u) = edx;
		MEMF(g_esp + 0x4Cu) = (float)f0;
		MEMF(g_esp + 0x50u) = (float)-FLOAT_AT(eax + 8u);
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &mac_ii_cannon_weapon_2);
	}
	ecx = GameObjectLastHandle;
	MEM32(g_esp) = ebp;
	MEM32(g_esp + 4u) = MEM32(mac_ii_cannon_weapon_2 + 4u);
	eax = MEM32(mac_ii_cannon_weapon_2 + 4u);
	if (eax != ecx)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	line_of_sight = 0u;
	skip_count = 2u;
	skip_handles = g_esp;
	outer_radius = stack_5C;
	inner_radius = stack;
	edi = ebx + 0x20u;
	damage = float_to_bits((float)FLOAT_AT(MEM32(MEM32(mac_ii_cannon_weapon_2) + 0x10u)));
	center = edi;
	attacker = eax;
	attacker_handle = MEM32(mac_ii_cannon_weapon_2 + 4u);
	GameObjectsSendRadialMessage(attacker_handle, attacker, center, damage, inner_radius, outer_radius, skip_handles, skip_count, line_of_sight, &ignored_3, &ebx, &ebp, &mac_ii_cannon_weapon_2, &edi);
	radius = float_to_bits((float)FLOAT_AT(MEM32(MEM32(mac_ii_cannon_weapon_2) + 0x18u)));
	position_2 = edi;
	source_handle = MEM32(mac_ii_cannon_weapon_2 + 4u);
	mac_ii_cannon_weapon_handle_2 = saved_object_handle;
	AIAlertNearPoint(mac_ii_cannon_weapon_handle_2, source_handle, position_2, radius);
	direction = ebx + 0x14u;
	matrix = g_esp + 8u;
	OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &ebp);
	eax = MEM16(ebx + 0xEu);
	if (eax != 0xEu)
	{
		if (eax == 0x13u)
		{
			eax = 1u;
			g_esp = g_esp + 0x54u;
			return eax;
		}
		box = 0u;
		matrix_2 = g_esp + 8u;
		position = edi;
		scale = 0u;
		node = 0xFFFFFFFFu;
		parent = 0u;
		type = 1u;
		EffectCreateInstance(type, parent, node, scale, position, matrix_2, box, &ignored_3, &ignored);
		eax = 1u;
		g_esp = g_esp + 0x54u;
		return eax;
	}
	box = 0u;
	matrix_2 = g_esp + 8u;
	position = edi;
	scale = 0u;
	node = 0xFFFFFFFFu;
	parent = 0u;
	type = 1u;
	EffectCreateInstance(type, parent, node, scale, position, matrix_2, box, &ignored_3, &ignored);
	box = 0u;
	matrix_2 = g_esp + 8u;
	position = edi;
	scale = 0u;
	node = 0xFFFFFFFFu;
	parent = 0u;
	type = 0x36u;
	EffectCreateInstance(type, parent, node, scale, position, matrix_2, box, &ignored_3, &ignored);
	box = 0u;
	matrix_2 = g_esp + 8u;
	position = edi;
	scale = 0u;
	node = 0xFFFFFFFFu;
	parent = 0u;
	type = 0x38u;
	EffectCreateInstance(type, parent, node, scale, position, matrix_2, box, &ignored_3, &ignored);
	eax = 1u;
	g_esp = g_esp + 0x54u;
	return eax;
}

/* Puts a trigger at the end of its owner's list of triggers and records the owner in it. */
void GameObjectListAdd(uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, parent_handle_2 = 0, trigger = 0, trigger_2 = 0, trigger_handle = 0, trigger_handle_2 = 0;
	uint32_t saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	parent_handle_2 = parent_handle;
	trigger_handle = child_handle;
	if (parent_handle_2 != GameObjectLastHandle)
	{
		handle = parent_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (trigger_handle != GameObjectLastHandle)
	{
		trigger_handle_2 = trigger_handle;
		GameObjectFromHandle(trigger_handle_2, &trigger, &ignored, &ignored_2);
		trigger_2 = trigger;
	}
	else
		trigger_2 = GameObjectLastObject;
	eax = 0u;
	if (ebx == 0u || trigger_2 == eax)
		return;
	esi = MEM32(ebx + 0x34u);
	if (esi == eax)
	{
		MEM32(ebx + 0x34u) = trigger_handle;
		Trigger_previous_listed(trigger_2) = eax;
		Trigger_next_listed(trigger_2) = eax;
		Trigger_owner(trigger_2) = saved_parent_handle;
		return;
	}
	if (esi == trigger_handle)
	{
		Trigger_owner(trigger_2) = saved_parent_handle;
		return;
	}
	for (;;)
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 0x38u);
		if (ecx == 0u)
			break;
		esi = ecx;
	}
	MEM32(eax + 0x38u) = trigger_handle;
	Trigger_previous_listed(trigger_2) = esi;
	Trigger_next_listed(trigger_2) = 0u;
	Trigger_owner(trigger_2) = saved_parent_handle;
}

/* Takes a trigger out of its owner's list of triggers. */
void GameObjectListRemove(uint32_t eax, uint32_t ebx)
{
	uint32_t eax_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, next_listed = 0, trigger = 0, trigger_2 = 0, trigger_handle = 0;

	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	if (ebx != GameObjectLastHandle)
	{
		trigger_handle = ebx;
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
	if (esi != ebx)
	{
		for (;;)
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
				edi = eax_2;
			}
			else
				edi = GameObjectLastObject;
			if (esi == ebx)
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
		eax_2 = MEM32(edi + 0x38u);
		if (eax_2 != 0u)
		{
			if (eax_2 != GameObjectLastHandle)
			{
				handle = eax_2;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
			}
			else
				eax_2 = GameObjectLastObject;
			MEM32(eax_2 + 0x3Cu) = MEM32(edi + 0x3Cu);
		}
		eax_2 = MEM32(edi + 0x3Cu);
		if (eax_2 == 0u)
		{
			Trigger_owner(trigger_2) = 0u;
			Trigger_next_listed(trigger_2) = 0u;
			Trigger_previous_listed(trigger_2) = 0u;
			return;
		}
		if (eax_2 != GameObjectLastHandle)
		{
			handle = eax_2;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = GameObjectLastObject;
		MEM32(eax_2 + 0x38u) = MEM32(edi + 0x38u);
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
		trigger_handle = next_listed;
		GameObjectFromHandle(trigger_handle, &trigger, &ignored, &ignored_2);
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
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;

	ecx = object_handle;
	do
	{
		if (ecx != GameObjectLastHandle)
		{
			handle = ecx;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 0x30u);
	} while ((ecx & 0x7C0000u) != 0x1C0000u);
	eax = ecx;
	return eax;
}

/* Gives a MoveToPointSteering a new destination; when it differs, its arrival is to be reported again. */
uint32_t MoveToPointSteeringSetDestination(uint32_t object_handle, uint32_t position)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, move_to_point_steering = 0, move_to_point_steering_handle = 0, vector3 = 0;
	uint32_t saved_position = 0;

	saved_position = position;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		move_to_point_steering_handle = eax;
		GameObjectFromHandle(move_to_point_steering_handle, &eax, &ignored, &ignored_2);
		move_to_point_steering = eax;
	}
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering == 0u)
		return eax;
	vector3 = saved_position;
	if ((double)MoveToPointSteering_destination(move_to_point_steering)[0] != (double)Vector3_x(vector3) || (double)MoveToPointSteering_destination(move_to_point_steering)[1] != (double)Vector3_y(vector3) || (double)MoveToPointSteering_destination(move_to_point_steering)[2] != (double)Vector3_z(vector3))
		MoveToPointSteering_arrival_sent(move_to_point_steering) = 0u;
	MoveToPointSteering_destination_BITS(move_to_point_steering)[0] = Vector3_x_BITS(vector3);
	eax = Vector3_y_BITS(vector3);
	MoveToPointSteering_destination_BITS(move_to_point_steering)[1] = eax;
	MoveToPointSteering_destination_BITS(move_to_point_steering)[2] = Vector3_z_BITS(vector3);
	return eax;
}

/* Sets the vector by which a MoveToPointSteering (flag 0x10) knows it has passed its destination. */
uint32_t MoveToPointSteeringSetPassDirection(uint32_t object_handle, uint32_t vector)
{
	uint32_t ignored = 0, ignored_2 = 0, move_to_point_steering = 0, move_to_point_steering_handle = 0, move_to_point_steering_handle_2 = 0, vector3 = 0;
	uint32_t saved_vector = 0;

	saved_vector = vector;
	move_to_point_steering_handle = object_handle;
	if (move_to_point_steering_handle != GameObjectLastHandle)
	{
		move_to_point_steering_handle_2 = move_to_point_steering_handle;
		GameObjectFromHandle(move_to_point_steering_handle_2, &move_to_point_steering, &ignored, &ignored_2);
	}
	else
		move_to_point_steering = GameObjectLastObject;
	if (move_to_point_steering != 0u)
	{
		vector3 = saved_vector;
		MoveToPointSteering_velocity_BITS(move_to_point_steering)[0] = Vector3_x_BITS(vector3);
		MoveToPointSteering_velocity_BITS(move_to_point_steering)[1] = Vector3_y_BITS(vector3);
		MoveToPointSteering_velocity_BITS(move_to_point_steering)[2] = Vector3_z_BITS(vector3);
	}
	return move_to_point_steering;
}

/* The MoveToPointSteering's seek force: the change of velocity that takes the entity to the destination
   at its top speed (times boost while it boosts; level for walkers), eased inside the arrival radius or
   cut to a stop when braking must start (flag 2), reversed with flag 1. */
uint32_t MoveToPointSteeringSeekForce(uint32_t steering_handle)
{
	uint8_t eax_2 = 0;
	uint32_t a = 0, a_2 = 0, b = 0, b_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, out = 0, result = 0, scale = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = steering_handle;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	eax = MEM32(edi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	ebp = edi + 0x7Cu;
	stack_30 = esi + 8u;
	stack_2C = ebp;
	stack_200000 = g_esp;
	ebx = stack_2C;
	ecx = stack_30;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	if (MEM32(MEM32(MEM32(esi) + 0xE8u)) != 0u)
		MEM32(g_esp + 4u) = 0u;
	ecx = g_esp;
	vector = ecx;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &f0);
	stack_200000 = float_to_bits((float)f0);
	stack_2C = float_to_bits((float)FLOAT_AT(MEM32(MEM32(esi) + 0x68u)));
	stack = g_esp;
	stack_30 = g_esp;
	ebx = stack;
	eax = stack_30;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_2C));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_2C));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_2C));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	if (FLOAT_AT(esi + 0x2Cu) > 0.0f)
	{
		stack = float_to_bits((float)FLOAT_AT(MEM32(MEM32(esi) + 0x50u)));
		stack_30 = g_esp;
		stack_2C = g_esp;
		ebx = stack_30;
		eax = stack_2C;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack));
		t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
	}
	eax_2 = (uint8_t)MEM32(edi + 0x78u);
	if ((eax_2 & 2u) != 0u)
	{
		if ((eax_2 & 4u) == 0u)
		{
			if (x87_float(stack_200000) < FLOAT_AT(edi + 0x94u))
			{
				b = edi + 0x88u;
				a_2 = ebp;
				out = g_esp + 0xCu;
				VectorSubtract(out, a_2, b);
				scale = float_to_bits((float)x87_round(x87_float(stack_200000) / FLOAT_AT(edi + 0x94u)));
				vector_2 = g_esp;
				out = g_esp;
				VectorScale(out, vector_2, scale);
				vector_2 = g_esp;
				result = g_esp + 0x18u;
				Vector3NormalizeReturnLength(result, vector_2, &ignored, &f0);
				stack_200000 = float_to_bits((float)f0);
				b_2 = g_esp + 0xCu;
				a = g_esp + 0x18u;
				f0 = Vector3DotProduct(a, b_2);
				stack_30 = float_to_bits((float)f0);
				if (x87_round(x87_float(stack_200000) + 0.0001f) < x87_float(stack_30) && x87_float(stack_200000) > 0.0f)
				{
					scale = float_to_bits((float)x87_round(x87_float(stack_30) / x87_float(stack_200000)));
					vector_2 = g_esp;
					out = g_esp;
					VectorScale(out, vector_2, scale);
				}
			}
		}
		else
		{
			if (MEM32(edi + 0xA8u) != 0u)
			{
				scale = 0xBF800000u;
				vector_2 = esi + 0x14u;
				out = edi + 0x10u;
				VectorScale(out, vector_2, scale);
				eax = 1u;
				g_esp = g_esp + 0x24u;
				return eax;
			}
			edx = MEM32(esi + 0x18u);
			eax = MEM32(esi + 0x1Cu);
			MEM32(g_esp + 0xCu) = MEM32(esi + 0x14u);
			ecx = MEM32(esi);
			MEM32(g_esp + 0x10u) = edx;
			MEM32(g_esp + 0x14u) = eax;
			if (MEM32(MEM32(ecx + 0xE8u)) != 0u)
				MEM32(g_esp + 0x10u) = 0u;
			vector = g_esp + 0xCu;
			f0 = VectorLength(vector);
			if (f0 > 0.0001f)
			{
				eax = MEM32(esi);
				if (x87_round(x87_round(x87_round(x87_round(FLOAT_AT(MEM32(eax + 0x2Cu)) * f0) * 0.4f) / FLOAT_AT(MEM32(eax + 0x3Cu))) + 0.033f) > x87_round(x87_round(x87_float(stack_200000) - x87_round(FLOAT_AT(MEM32(eax + 0x30u)) * 0.5)) / f0))
				{
					MEM32(g_esp) = 0u;
					MEM32(g_esp + 4u) = 0u;
					MEM32(g_esp + 8u) = 0u;
					MEM32(edi + 0xA8u) = 1u;
				}
			}
		}
	}
	if ((MEM8(edi + 0x78u) & 1u) != 0u)
	{
		stack_2C = g_esp;
		stack = g_esp;
		ebx = stack_2C;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(0xBF800000u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0xBF800000u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(0xBF800000u));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
	}
	vector_2 = g_esp;
	result = esi + 0x20Cu;
	Vector3NormalizeReturnLength(result, vector_2, &ignored, &ignored64);
	stack = esi + 0x14u;
	stack_2C = g_esp;
	stack_200000 = edi + 0x10u;
	ebx = stack_2C;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t5 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	eax = 1u;
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Runs the functions of a MoveToPointSteering's four force records and gives the mean of the forces of
   those that answer, by their weights. */
void MoveToPointSteeringBlendForces(uint32_t eax, uint32_t position)
{
	uint32_t arg0 = 0, eax_2 = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, vector3_4 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_position = 0;
	uint32_t t4 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	saved_position = position;
	vector3 = position;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	stack_C = 0u;
	if (esi == 0u)
		return;
	eax_2 = MEM32(esi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	if (eax_2 == 0u)
		return;
	Vector3_x_BITS(vector3) = 0u;
	Vector3_y_BITS(vector3) = 0u;
	Vector3_z_BITS(vector3) = 0u;
	esi += 0x1Cu;
	edi = 4u;
	do
	{
		if (MEM32(esi - 0x14u) != 0u)
		{
			arg0 = MEM32(esi + 4u);
			eax_2 = x86_icall(MEM32(esi), 0x000D3F20u, 0x000D3F22u, 1, arg0);
			if (eax_2 != 0u)
			{
				stack_8 = MEM32(esi - 0x10u);
				stack = esi - 0xCu;
				ebx = stack;
				vector3_3 = saved_position;
				vector3_2 = saved_position;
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
		stack = float_to_bits((float)x87_round(1.0 / x87_float(stack_C)));
		vector3_4 = saved_position;
		vector3_2 = saved_position;
		f1 = x87_round((double)Vector3_y(vector3_4) * x87_float(stack));
		t5 = x87_round((double)Vector3_z(vector3_4) * x87_float(stack));
		Vector3_x(vector3_2) = (float)x87_round((double)Vector3_x(vector3_4) * x87_float(stack));
		Vector3_y(vector3_2) = (float)f1;
		Vector3_z(vector3_2) = (float)t5;
	}
}

/* Takes a point for a MaintainDistSteering when the way to it and the way from it to the other object
   are clear (EntityLineOfSightClear): stores it and hands back 1. */
void MaintainDistSteeringTryPoint(uint32_t start_position, uint32_t arg0, uint32_t arg1, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_steering)
{
	uint32_t steering = *p_steering;
	uint32_t entity_handle = 0, entity_handle_2 = 0, entity_handle_3 = 0, flags = 0, max_distance = 0, target_handle = 0, to_position = 0, vector3 = 0;
	uint32_t saved_arg1 = 0;

	saved_arg1 = arg1;
	entity_handle = Steering_entity_handle(steering);
	flags = 0u;
	max_distance = 0u;
	entity_handle_2 = entity_handle;
	entity_handle_3 = entity_handle;
	to_position = arg0;
	vector3 = start_position;
	EntityLineOfSightClear(vector3, to_position, entity_handle_3, entity_handle_2, max_distance, flags, p_eax, p_ebx, p_ebp, &steering);
	if (*p_eax != 0u)
	{
		flags = 0u;
		max_distance = 0u;
		target_handle = MEM32(steering + 8u);
		entity_handle_3 = MEM32(steering);
		to_position = saved_arg1;
		vector3 = start_position;
		EntityLineOfSightClear(vector3, to_position, entity_handle_3, target_handle, max_distance, flags, p_eax, p_ebx, p_ebp, &steering);
		if (*p_eax != 0u)
		{
			MEM32(steering + 0x10u) = Vector3_x_BITS(start_position);
			MEM32(steering + 0x14u) = Vector3_y_BITS(start_position);
			MEM32(steering + 0x18u) = Vector3_z_BITS(start_position);
			*p_eax = 1u;
			*p_steering = steering;
			return;
		}
	}
	*p_eax = 0u;
	*p_steering = steering;
}

/* Picks where a MaintainDistSteering goes: ends it when the other object is 3 radii away or more; else
   the point 3 radii behind the entity when the other can be seen from there, else one to either side
   (turn_side 0, 1, -1), and gives up when none will do. */
void MaintainDistSteeringPickPoint(uint32_t eax)
{
	uint32_t a = 0, a_2 = 0, arg0 = 0, arg1 = 0, arg3 = 0, b = 0, b_2 = 0, bitangent = 0, destroy = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, object = 0, object_2 = 0, out = 0, scale = 0, start_position = 0, steering_handle = 0, tangent = 0, vector = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, stack_64 = 0, stack_68 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	esi = eax;
	eax_2 = MEM32(esi);
	g_esp = g_esp - 0x54u;
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		ebp = eax_2;
	}
	else
		ebp = GameObjectLastObject;
	eax_2 = MEM32(esi + 8u);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		ebx = eax_2;
	}
	else
		ebx = GameObjectLastObject;
	if (ebp == 0u || ebx == 0u)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	MEM32(esi + 0x1Cu) = 0u;
	f0 = FLOAT_AT(MEM32(MEM32(ebp) + 0x30u));
	MEM32(g_esp) = MEM32(ebx + 8u);
	MEM32(g_esp + 4u) = MEM32(ebx + 0xCu);
	MEM32(g_esp + 8u) = MEM32(ebx + 0x10u);
	stack_68 = float_to_bits((float)x87_round(f0 * 3.0));
	b = g_esp;
	edi = ebp + 8u;
	a = edi;
	MEM32(g_esp + 4u) = MEM32(ebp + 0xCu);
	f0_2 = VectorDistance(a, b);
	if (f0_2 >= x87_float(stack_68))
	{
		destroy = 1u;
		arg3 = 1u;
		kind = 0u;
		object = esi;
		steering_handle = MEM32(ebp + 0xA0u);
		SteeringFinish(steering_handle, object, kind, arg3, destroy, &ignored_3, &ignored);
	}
	object_2 = ebx;
	out = g_esp + 0x48u;
	EntityGetForward(out, object_2, &ebx, &ebp);
	object_2 = ebp;
	out = g_esp + 0x24u;
	EntityGetForward(out, object_2, &ebx, &ebp);
	f0 = x87_round(x87_float(stack_68) * -1.0);
	stack = float_to_bits((float)f0);
	stack_5C = g_esp + 0x24u;
	stack_64 = float_to_bits((float)f0);
	stack_60 = g_esp + 0xCu;
	ebx = stack_5C;
	eax_2 = stack_60;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_64));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_64));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_64));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t1;
	stack_60 = g_esp + 0xCu;
	stack_64 = edi;
	stack_5C = g_esp + 0x18u;
	ebx = stack_64;
	ecx = stack_60;
	eax_2 = stack_5C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t2 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t2;
	arg1 = g_esp;
	arg0 = edi;
	start_position = g_esp + 0x18u;
	MaintainDistSteeringTryPoint(start_position, arg0, arg1, &eax_2, &ebx, &ebp, &esi);
	if (eax_2 != 0u)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	bitangent = g_esp + 0x30u;
	tangent = g_esp + 0x3Cu;
	direction = g_esp + 0x24u;
	Vector3BuildBasis(direction, tangent, bitangent);
	stack_60 = g_esp + 0x30u;
	stack_5C = g_esp + 0xCu;
	ebx = stack_60;
	eax_2 = stack_5C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_68));
	t3 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_68));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_68));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t3;
	edx = ebp + 8u;
	stack_60 = g_esp + 0xCu;
	stack_64 = edx;
	stack_5C = g_esp + 0x18u;
	ebx = stack_64;
	ecx = stack_60;
	eax_2 = stack_5C;
	f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
	MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
	MEMF(eax_2 + 4u) = (float)f1;
	MEMF(eax_2 + 8u) = (float)t4;
	arg1 = g_esp;
	arg0 = edx;
	start_position = g_esp + 0x18u;
	MaintainDistSteeringTryPoint(start_position, arg0, arg1, &eax_2, &ebx, &ebp, &esi);
	if (eax_2 != 0u)
	{
		MEM32(esi + 0x1Cu) = 1u;
		g_esp = g_esp + 0x54u;
		return;
	}
	scale = stack;
	vector = g_esp + 0x30u;
	out = g_esp + 0xCu;
	VectorScale(out, vector, scale);
	b_2 = g_esp + 0xCu;
	edi = ebp + 8u;
	a_2 = edi;
	out = g_esp + 0x18u;
	VectorAdd(out, a_2, b_2);
	arg1 = g_esp;
	arg0 = edi;
	start_position = g_esp + 0x18u;
	MaintainDistSteeringTryPoint(start_position, arg0, arg1, &eax_2, &ebx, &ebp, &esi);
	if (eax_2 != 0u)
	{
		MEM32(esi + 0x1Cu) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x54u;
		return;
	}
	destroy = 1u;
	arg3 = 0u;
	kind = 0u;
	object = esi;
	steering_handle = MEM32(ebp + 0xA0u);
	SteeringFinish(steering_handle, object, kind, arg3, destroy, &ignored_3, &ignored);
	g_esp = g_esp + 0x54u;
}

/* Frees the timers a component owns but no longer lists in its timers. */
void ObjectGroupComponentReleaseUnusedTimers(uint32_t object_handle)
{
	uint32_t allocated = 0, eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, mission_timer = 0, mission_timer_2 = 0, object_group_component_handle = 0, object_group_component_handle_2 = 0, timer_slot = 0;

	object_group_component_handle = object_handle;
	esi = 0x10u;
	do
	{
		timer_slot = esi;
		mission_timer = TimerGet(timer_slot);
		mission_timer_2 = mission_timer;
		if (mission_timer_2 != 0u)
		{
			allocated = MissionTimer_allocated(mission_timer_2);
			if (allocated == object_group_component_handle)
			{
				if (allocated != GameObjectLastHandle)
				{
					object_group_component_handle_2 = allocated;
					GameObjectFromHandle(object_group_component_handle_2, &eax, &ignored, &ignored_2);
				}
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
						if (MEM32(eax - 4u) == esi)
							break;
						if (MEM32(eax) == esi)
						{
							ecx++;
							break;
						}
						if (MEM32(eax + 4u) == esi)
						{
							ecx += 2u;
							break;
						}
						if (MEM32(eax + 8u) == esi)
						{
							ecx += 3u;
							break;
						}
						if (MEM32(eax + 0xCu) == esi)
						{
							ecx += 4u;
							break;
						}
						if (MEM32(eax + 0x10u) == esi)
						{
							ecx += 5u;
							break;
						}
						if (MEM32(eax + 0x14u) == esi)
						{
							ecx += 6u;
							break;
						}
						if (MEM32(eax + 0x18u) == esi)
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
		esi++;
	} while ((int32_t)esi < 0x50);
}

/* Puts an item, and its model, where a transform says. */
void ItemSetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, item = 0, item_handle = 0, item_handle_2 = 0, matrix = 0, position = 0, scene = 0, vc_scene_object_handle = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	item_handle = object_handle;
	if (item_handle != GameObjectLastHandle)
	{
		item_handle_2 = item_handle;
		GameObjectFromHandle(item_handle_2, &item, &ignored, &ignored_2);
	}
	else
		item = GameObjectLastObject;
	ecx = saved_transform;
	Item_position_BITS(item)[0] = MEM32(ecx + 0x24u);
	Item_position_BITS(item)[1] = MEM32(ecx + 0x28u);
	Item_position_BITS(item)[2] = MEM32(ecx + 0x2Cu);
	edx = item + 0xCu;
	Item_rotation_BITS(item)[0] = MEM32(ecx);
	Item_rotation_BITS(item)[1] = MEM32(ecx + 4u);
	esi = item + 0x18u;
	Item_rotation_BITS(item)[2] = MEM32(ecx + 8u);
	Item_rotation_BITS(item)[3] = MEM32(ecx + 0xCu);
	Item_rotation_BITS(item)[4] = MEM32(ecx + 0x10u);
	Item_rotation_BITS(item)[5] = MEM32(ecx + 0x14u);
	Item_rotation_BITS(item)[6] = MEM32(ecx + 0x18u);
	Item_rotation_BITS(item)[7] = MEM32(ecx + 0x1Cu);
	Item_rotation_BITS(item)[8] = MEM32(ecx + 0x20u);
	scene = Item_scene(item);
	if (scene != 0u)
	{
		position = edx;
		matrix = esi;
		vc_scene_object_handle = scene;
		SceneObjectSetTransform(vc_scene_object_handle, matrix, position);
	}
}

/* Writes an item's transform, taken from its model. */
void GameObjectGetTransformInto(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle_2 = 0, position = 0, rotation = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = saved_transform;
	position = ecx + 0x24u;
	rotation = ecx;
	handle = MEM32(eax + 0x54u);
	x86_call(vcSceneObjectGetTransform_entry, 0x000D77FEu, 3, handle, rotation, position);
	ignored_3 = g_eax;
	ignored = g_ecx;
}

/* Lets go of an item that was carried: detaches its model, keeps where that left it and the time its
   fall counts from. */
void SceneObjectAttach(uint32_t object, uint32_t data, uint32_t time)
{
	uint32_t data_2 = 0, ignored = 0, ignored_2 = 0, item = 0, parent = 0, position = 0, rotation = 0, scene = 0, slot = 0;
	uint32_t saved_time = 0;

	saved_time = time;
	data_2 = data;
	item = object;
	slot = 0xFFFFFFFFu;
	MEM32(data_2) = 1u;
	parent = 0u;
	scene = Item_scene(item);
	x86_call(vcSceneObjectAttach_entry, 0x000D782Cu, 3, scene, parent, slot);
	position = item + 0xCu;
	rotation = item + 0x18u;
	scene = Item_scene(item);
	x86_call(vcSceneObjectGetTransform_entry, 0x000D783Du, 3, scene, rotation, position);
	ignored = g_eax;
	ignored_2 = g_ecx;
	Item_attach_time(item) = saved_time;
}

/* Whether a handle names an item that is not destroyed. */
void ItemIsAlive(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, handle = 0, object_handle_2 = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, p_ecx, p_edx);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 8u) & 1u) != 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	eax = 1u;
	*p_eax = eax;
}

/* An item's start: full hit points, placed and turned as its ItemStart says, its model shown and
   collidable as an item. */
void ItemInitialize(uint32_t object, uint32_t data)
{
	uint32_t clear = 0, ebx = 0, groups = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, item_start = 0, matrix = 0, out = 0, pitch = 0, position = 0, roll = 0, scene = 0, set = 0, spec = 0;
	double f0 = 0;

	item = object;
	spec = Item_spec(item);
	Item_flags(item) = 0u;
	f0 = FLOAT_AT(ItemSpec_hit_points(spec));
	item_start = data;
	Item_hit_points(item) = (float)f0;
	Item_present(item) = ItemStart_start_state(item_start);
	Item_present_at_start(item) = ItemStart_start_state(item_start);
	Item_attach_time(item) = 0u;
	Item_motions(item) = 0u;
	Item_attach_offset_BITS(item)[0] = 0u;
	Item_attach_offset_BITS(item)[1] = 0u;
	Item_attach_offset_BITS(item)[2] = 0u;
	Item_position_BITS(item)[0] = ItemStart_position_BITS(item_start)[0];
	Item_position_BITS(item)[1] = ItemStart_position_BITS(item_start)[1];
	Item_position_BITS(item)[2] = ItemStart_position_BITS(item_start)[2];
	roll = ItemStart_angles_BITS(item_start)[2];
	pitch = ItemStart_angles_BITS(item_start)[1];
	heading = ItemStart_angles_BITS(item_start)[0];
	ebx = item + 0x18u;
	out = ebx;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	position = item + 0xCu;
	matrix = ebx;
	scene = Item_scene(item);
	SceneObjectSetTransform(scene, matrix, position);
	clear = 4u;
	set = 0u;
	scene = Item_scene(item);
	x86_call(vcSceneObjectChangeFlags_entry, 0x000D78F5u, 3, scene, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	groups = 0x20u;
	scene = Item_scene(item);
	vcSceneObjectSetCollisionGroups(scene, groups);
}

/* Takes a hit's damage off a munitions crate; when its hit points run out it blasts what is around (when
   its flags say so), and answers 1. */
void ZenCratesMunitionsPickupTakeDamage(uint32_t ebp, uint32_t object, uint32_t time, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_edi)
{
	uint32_t attacker = 0, attacker_handle = 0, blast = 0, blast_2 = 0, center = 0, damage = 0, edx = 0, esi = 0, ignored = 0, inner_radius = 0, item = 0, line_of_sight = 0, outer_radius = 0, skip_count = 0, skip_handles = 0;
	double f0 = 0;

	item = object;
	g_esp = g_esp - 8u;
	if ((double)Item_hit_points(item) < 0.0f)
	{
		*p_eax = 0u;
		g_esp = g_esp + 8u;
		return;
	}
	f0 = x87_round((double)Item_hit_points(item) - FLOAT_AT(time + 8u));
	Item_hit_points(item) = (float)f0;
	if (!(f0 < 0.0f))
	{
		*p_eax = 0u;
		g_esp = g_esp + 8u;
		return;
	}
	if ((MEM8(Item_flags_VA(item)) & 4u) != 0u)
	{
		blast_2 = ItemSpec_blast(Item_spec(item));
		edx = 0u;
		if (blast_2 != 0u)
		{
			line_of_sight = edx;
			skip_count = edx;
			blast = blast_2;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 4u) = edx;
			skip_handles = g_esp;
			outer_radius = MEM32(MEM32(blast + 8u));
			esi = MEM32(MEM32(blast + 4u));
			inner_radius = esi;
			damage = MEM32(MEM32(blast));
			center = item + 0xCu;
			attacker = edx;
			attacker_handle = edx;
			GameObjectsSendRadialMessage(attacker_handle, attacker, center, damage, inner_radius, outer_radius, skip_handles, skip_count, line_of_sight, &ignored, p_ebx, &ebp, &esi, p_edi);
		}
	}
	*p_eax = 1u;
	g_esp = g_esp + 8u;
}

/* Plays on an item's model the motion that fits its flags, of those in Item.motions, unless it is
   playing already. */
uint32_t ItemStartMotion(uint32_t ebp, uint32_t edi, uint32_t object)
{
	uint8_t flags = 0;
	uint32_t arg2 = 0, blend_ms = 0, eax = 0, ebx = 0, ecx = 0, flags_2 = 0, item = 0, motion = 0, motion_handle = 0, motion_list_entry = 0, motion_list_entry_2 = 0, motions = 0, priority = 0, scene = 0, vc_scene_object_handle = 0;
	uint32_t stack_C = 0, stack = 0, stack_14 = 0, saved_ecx = 0, saved_ecx_2 = 0, stack_20 = 0;
	uint8_t t1 = 0;

	item = object;
	scene = Item_scene(item);
	motion_list_entry = MotionListFindFreeSlot(scene);
	ebx = 0x3F800000u;
	if (motion_list_entry == 0u)
	{
		motion_list_entry_2 = motion_list_entry;
		scene = Item_scene(item);
		motion_list_entry = MotionListCreateEntry(scene, motion_list_entry_2);
		MotionListEntry_motion(motion_list_entry) = MEM32(Item_motions(item));
		MotionListEntry_second_motion(motion_list_entry) = MEM32(Item_motions(item));
		MotionListEntry_flags(motion_list_entry) = 0x25u;
		MotionListEntry_weight_BITS(motion_list_entry) = ebx;
	}
	flags = (uint8_t)Item_flags(item);
	if ((flags & 2u) == 0u)
	{
		motion = MotionListEntry_motion(motion_list_entry);
		t1 = flags & 8u;
		motions = Item_motions(item);
		if (t1 == 0u)
			ecx = MEM32(motions);
		else
			ecx = MEM32(motions + 8u);
		if (motion != ecx)
		{
			stack_C = 0u;
			stack = 0x25u;
			stack_14 = 0xFAu;
			saved_ecx = ecx;
			saved_ecx_2 = ecx;
			stack_20 = Item_scene(item);
			vc_scene_object_handle = stack_20;
			motion_handle = saved_ecx_2;
			arg2 = saved_ecx;
			blend_ms = stack_14;
			flags_2 = stack;
			priority = stack_C;
			motion_list_entry = ObjectMotionStart(vc_scene_object_handle, motion_handle, arg2, blend_ms, flags_2, priority);
		}
	}
	else
	{
		ecx = MEM32(Item_motions(item) + 4u);
		if (MotionListEntry_motion(motion_list_entry) != ecx)
		{
			stack_C = 0u;
			stack = 0x25u;
			stack_14 = 0xFAu;
			saved_ecx = ecx;
			saved_ecx_2 = ecx;
			stack_20 = Item_scene(item);
			vc_scene_object_handle = stack_20;
			motion_handle = saved_ecx_2;
			arg2 = saved_ecx;
			blend_ms = stack_14;
			flags_2 = stack;
			priority = stack_C;
			motion_list_entry = ObjectMotionStart(vc_scene_object_handle, motion_handle, arg2, blend_ms, flags_2, priority);
			MotionListEntry_speed_BITS(motion_list_entry) = ebx;
			MEM32(motion_list_entry + 0x18u) = 0u;
			scene = Item_scene(item);
			LinkedObjectUnload(edi, scene, &eax, &ebp);
			return eax;
		}
	}
	MotionListEntry_speed_BITS(motion_list_entry) = ebx;
	MEM32(motion_list_entry + 0x18u) = 0u;
	scene = Item_scene(item);
	LinkedObjectUnload(edi, scene, &eax, &ebp);
	return eax;
}

/* Hangs an item that is not lying in the world on one of an entity's attach points, places its model
   there and remembers who carries it. */
void GameObjectCreateAttachedSceneObject(uint32_t object, uint32_t data)
{
	uint32_t attach_scene_object_data = 0, eax = 0, ebp = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, matrix = 0, matrix_2 = 0, model = 0, model_2 = 0, out = 0, owner = 0, point = 0, position = 0, position_2 = 0, rotation = 0, scene = 0, slot = 0, slot_2 = 0;
	uint32_t stack_1FFFF8 = 0, saved_object = 0;

	saved_object = object;
	stack_1FFFF8 = data;
	attach_scene_object_data = stack_1FFFF8;
	owner = AttachSceneObjectData_owner(attach_scene_object_data);
	if (owner != GameObjectLastHandle)
	{
		entity_handle = owner;
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	item = saved_object;
	stack_1FFFF8 = entity;
	AttachSceneObjectData_done(attach_scene_object_data) = 0u;
	if (Item_present(item) == 0u)
	{
		edi = item + 0xCu;
		position = edi;
		Item_present_at_start(item) = AttachSceneObjectData_owner(attach_scene_object_data);
		ebp = item + 0x18u;
		matrix = ebp;
		slot_2 = AttachSceneObjectData_slot(attach_scene_object_data);
		handle = MEM32(stack_1FFFF8 + 0x194u);
		SceneObjectGetAttachedTransform(handle, slot_2, matrix, position, &ignored_3, &ignored);
		position = edi;
		point = item + 0x3Cu;
		rotation = ebp;
		out = edi;
		x86_call(vcTransformPoint_entry, 0x000D7B17u, 4, out, rotation, point, position);
		ignored_2 = g_edx;
		position_2 = edi;
		matrix_2 = ebp;
		scene = Item_scene(item);
		SceneObjectSetTransform(scene, matrix_2, position_2);
		entity_2 = stack_1FFFF8;
		slot_2 = AttachSceneObjectData_slot(attach_scene_object_data);
		model = Entity_model(entity_2);
		eax = ObjectGetAttachPointBone(model, slot_2);
		slot = eax;
		model_2 = Entity_model(entity_2);
		scene = Item_scene(item);
		x86_call(vcSceneObjectAttach_entry, 0x000D7B47u, 3, scene, model_2, slot);
		AttachSceneObjectData_done(attach_scene_object_data) = 1u;
	}
}

/* The nearest item on show within reach of a point, its own radius counted in; 0 for none. The guardian
   picks up with it. */
uint32_t ItemFindNearestWithinRange(uint32_t position, uint32_t range)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, vector3 = 0;
	uint32_t saved_eax = 0, stack = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1C = 0, stack_20 = 0, saved_range = 0, saved_position = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	saved_position = position;
	saved_range = range;
	edx = GameObjectFamilies(6);
	eax = 0u;
	stack_18 = 0x7F7FFFFFu;
	stack_C = 0u;
	stack_10 = 0u;
	if ((int32_t)MEM32(edx + 0x20Cu) <= 0)
		return eax;
	stack_1C = 0x10u;
	do
	{
		ebp = MEM32(stack_1C + edx);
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
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							edi = eax;
						}
						else
							edi = GameObjectLastObject;
						if ((MEM8(edi + 8u) & 1u) == 0u)
						{
							handle = MEM32(edi + 0x54u);
							x86_call(vcSceneObjectGetFlags_entry, 0x000D7C07u, 1, handle);
							eax = g_eax;
							ignored = g_ecx;
							if ((eax & 4u) == 0u)
							{
								stack = edi + 0xCu;
								vector3 = saved_position;
								ecx = stack;
								f0 = x87_round((double)Vector3_x(vector3) - FLOAT_AT(ecx));
								f1 = x87_round((double)Vector3_y(vector3) - FLOAT_AT(ecx + 4u));
								f2 = x87_round((double)Vector3_z(vector3) - FLOAT_AT(ecx + 8u));
								stack_20 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
								if (x87_float(stack_20) < x87_float(stack_18) && x87_round(x87_round(x87_float(stack_20) - x87_float(saved_range)) - FLOAT_AT(MEM32(MEM32(edi) + 4u))) < 0.0f)
								{
									stack_18 = stack_20;
									stack_C = esi;
								}
							}
						}
					}
					ecx = stack_14 + 1u;
					stack_14 = ecx;
				} while ((int32_t)ecx < (int32_t)saved_eax);
				edx = GameObjectFamilies(6);
			}
		}
		eax = stack_10 + 1u;
		stack_10 = eax;
		stack_1C = stack_1C + 4u;
	} while ((int32_t)eax < (int32_t)MEM32(edx + 0x20Cu));
	eax = stack_C;
	return eax;
}

/* One frame of a dropped item's fall: gravity carries it until the terrain or something solid stops it,
   where it comes to rest. */
uint32_t ItemUpdateFall(uint32_t own_handle, uint32_t object, uint32_t time_ms)
{
	uint32_t a = 0, a_2 = 0, attach_time = 0, b = 0, b_2 = 0, base = 0, clear = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, filter = 0, handle = 0, hit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, item = 0, matrix = 0, matrix_2 = 0, out = 0, point = 0, position = 0, present_at_start = 0, ray = 0, scale = 0, scale_2 = 0, set = 0, vector = 0, vector_2 = 0, vector_3 = 0;
	uint32_t stack_A0 = 0, stack_A4 = 0, saved_time_ms = 0, saved_own_handle = 0;
	double f0 = 0, f0_2 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x9Cu;
	saved_own_handle = own_handle;
	saved_time_ms = time_ms;
	item = object;
	present_at_start = Item_present_at_start(item);
	if (present_at_start != GameObjectLastHandle)
	{
		handle = present_at_start;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = GameObjectLastObject;
	attach_time = Item_attach_time(item);
	ebx = 0u;
	edx = Item_flags(item) & ~8u;
	MEM32(g_esp + 0x78u) = PlaceOnGridGravityY_BITS;
	MEM32(g_esp + 0x74u) = 0u;
	MEM32(g_esp + 0x7Cu) = 0u;
	MEM32(g_esp + 0x3Cu) = 0u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	MEM32(g_esp + 0x48u) = 0u;
	MEM32(g_esp + 0x4Cu) = 0u;
	MEM32(g_esp + 0x50u) = 0u;
	MEM32(g_esp + 0x54u) = 0u;
	MEM32(g_esp + 0x58u) = 0u;
	MEM32(g_esp + 0x5Cu) = 0u;
	MEM32(g_esp + 0x60u) = 0u;
	MEM32(g_esp + 0x64u) = 0u;
	Item_flags(item) = edx;
	eax = edx;
	if ((attach_time != 0u || (eax & 0x10u) != 0u) && (eax & 3u) == 0u)
	{
		edi = item + 0xCu;
		point = edi;
		LevelTerrainGetHeight(point, &eax, &ebx, &ebp, &item, &f0);
		stack_A4 = float_to_bits((float)f0);
		t1 = -1.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 == t1 || MEM32(item + 0x54u) == ebx)
		{
			g_esp = g_esp + 0x9Cu;
			return eax;
		}
		direction = g_esp + 0x68u;
		matrix = g_esp + 0xCu;
		MEM32(g_esp + 0x68u) = 0x3F800000u;
		MEM32(g_esp + 0x6Cu) = 0u;
		MEM32(g_esp + 0x70u) = 0u;
		OrthonormalBasisBuildFromDirection(matrix, direction, &ignored_3, &ignored, &ebp);
		if (!(FLOAT_AT(item + 0x10u) < x87_float(stack_A4)))
		{
			eax = MEM32(item + 0x20u);
			edx = MEM32(item + 0x38u);
			MEM32(item + 8u) = MEM32(item + 8u) | 8u;
			ecx = MEM32(item + 0x2Cu);
			MEM32(g_esp + 0x30u) = eax;
			eax = MEM32(item);
			MEM32(g_esp + 0x34u) = ecx;
			MEM32(g_esp + 0x38u) = edx;
			scale = MEM32(MEM32(eax + 8u));
			vector_2 = g_esp + 0x30u;
			out = g_esp + 0x30u;
			VectorScale(out, vector_2, scale);
			edx = saved_time_ms - MEM32(item + 0x58u);
			stack_A0 = edx;
			f0_2 = (double)(int32_t)stack_A0;
			if ((int32_t)edx < 0)
				f0_2 = x87_round(f0_2 + 4.2949673e+09f);
			stack_A0 = float_to_bits((float)x87_round(f0_2 * 0.001f));
			scale_2 = stack_A0;
			vector_3 = g_esp + 0x30u;
			base = edi;
			out = g_esp;
			VectorScaleAdd(out, base, vector_3, scale_2, &ignored_3, &ignored);
			f0 = LevelGravityGet();
			if (f0 != 0.0f)
			{
				scale_2 = float_to_bits((float)x87_round(x87_float(stack_A0) * x87_float(stack_A0)));
				vector_3 = g_esp + 0x74u;
				base = g_esp;
				out = g_esp;
				VectorScaleAdd(out, base, vector_3, scale_2, &ignored_3, &ignored);
			}
			b_2 = edi;
			a_2 = g_esp;
			out = g_esp + 0x8Cu;
			ecx = VectorSubtract(out, a_2, b_2);
			vector = g_esp + 0x8Cu;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			ecx = MEM32(item + 0x10u);
			edx = MEM32(item + 0x14u);
			MEM32(g_esp + 0x80u) = MEM32(edi);
			MEM32(g_esp + 0x84u) = ecx;
			MEM32(g_esp + 0x88u) = edx;
			if ((saved_own_handle & 0x3F800u) == 0x800u)
				MEMF(g_esp + 0x84u) = (float)x87_round(FLOAT_AT(g_esp + 0x84u) + 1.01719f);
			if (ebp != ebx)
			{
				clear = ebx;
				set = 0x10u;
				handle = MEM32(ebp + 0x194u);
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D7F75u, 3, handle, set, clear);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
			}
			b = edi;
			a = g_esp;
			f0 = VectorDistance(a, b);
			MEMF(g_esp + 0x98u) = (float)f0;
			hit = g_esp + 0x3Cu;
			filter = ebx;
			ray = g_esp + 0x80u;
			MEM32(g_esp + 0x3Cu) = MEM32(item + 0x54u);
			MEM32(g_esp + 0x44u) = 0xF04u;
			SceneHitTreeRaycast(ray, filter, hit, &eax, &ignored);
			if (eax != 0u)
			{
				ecx = MEM32(g_esp + 0x60u);
				edx = MEM32(g_esp + 0x64u);
				MEM32(g_esp) = MEM32(g_esp + 0x5Cu);
				t2 = FLOAT_AT(g_esp + 0x60u);
				MEM32(g_esp + 4u) = ecx;
				MEM32(g_esp + 8u) = edx;
				eax = MEM32(item + 8u);
				if (!(x87_round(x87_float(stack_A4) + 0.0001f) > t2))
					MEM32(item + 8u) = eax | 0x10u;
				else
				{
					MEM32(item + 8u) = eax & ~0x10u;
					MEM32(g_esp + 4u) = stack_A4;
				}
				eax = MEM32(item + 8u) & ~8u;
				MEM32(item + 0x58u) = ebx;
				MEM32(item + 8u) = eax;
			}
			if (ebp != ebx)
			{
				clear = 0x10u;
				set = ebx;
				handle = MEM32(ebp + 0x194u);
				x86_call(vcSceneObjectChangeFlags_entry, 0x000D8018u, 3, handle, set, clear);
				ignored_3 = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
			}
			eax = MEM32(g_esp + 4u);
			ecx = MEM32(g_esp + 8u);
			MEM32(edi) = MEM32(g_esp);
			edx = MEM32(g_esp + 0xCu);
			MEM32(item + 0x10u) = eax;
			MEM32(item + 0x18u) = edx;
			edx = MEM32(g_esp + 0x14u);
			MEM32(item + 0x14u) = ecx;
			MEM32(item + 0x1Cu) = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x18u);
			MEM32(item + 0x20u) = edx;
			edx = MEM32(g_esp + 0x1Cu);
			MEM32(item + 0x24u) = ecx;
			ecx = MEM32(g_esp + 0x20u);
			MEM32(item + 0x28u) = edx;
			edx = MEM32(g_esp + 0x24u);
			position = edi;
			matrix_2 = item + 0x18u;
			eax = MEM32(item + 0x54u);
			MEM32(item + 0x2Cu) = ecx;
			ecx = MEM32(g_esp + 0x28u);
			MEM32(item + 0x30u) = edx;
			edx = MEM32(g_esp + 0x2Cu);
			handle = eax;
			MEM32(item + 0x34u) = ecx;
			MEM32(item + 0x38u) = edx;
			eax = SceneObjectSetTransform(handle, matrix_2, position);
			g_esp = g_esp + 0x9Cu;
			return eax;
		}
		ecx = MEM32(g_esp + 0xCu);
		MEM32(item + 0x1Cu) = MEM32(g_esp + 0x10u);
		edx = MEM32(g_esp + 0x18u);
		MEM32(item + 0x10u) = stack_A4;
		eax = item + 0x18u;
		MEM32(eax) = ecx;
		ecx = MEM32(g_esp + 0x14u);
		MEM32(item + 0x24u) = edx;
		edx = MEM32(g_esp + 0x20u);
		MEM32(item + 0x20u) = ecx;
		ecx = MEM32(g_esp + 0x1Cu);
		MEM32(item + 0x2Cu) = edx;
		edx = MEM32(g_esp + 0x28u);
		MEM32(item + 0x28u) = ecx;
		ecx = MEM32(g_esp + 0x24u);
		position = edi;
		MEM32(item + 0x34u) = edx;
		edx = MEM32(item + 0x54u);
		MEM32(item + 0x30u) = ecx;
		ecx = MEM32(g_esp + 0x2Cu);
		matrix_2 = eax;
		handle = edx;
		MEM32(item + 0x58u) = ebx;
		MEM32(item + 0x38u) = ecx;
		SceneObjectSetTransform(handle, matrix_2, position);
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
void CiviliansLaneTrackEntity(uint32_t ebx, uint32_t candidate_handle)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0;
	uint32_t stack = 0, saved_eax = 0, stack_200000 = 0;
	uint32_t t1 = 0;

	stack_200000 = candidate_handle;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	ebp = ebx + 0x34u;
	stack = 3u;
	do
	{
		edi = MEM32(ebp);
		if (edi != 0u)
		{
			if (edi != GameObjectLastHandle)
			{
				handle = edi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				esi = eax;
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
				object_handle = edi;
				eax = GameObjectHandleIsValid(object_handle);
				if (eax == 0u)
				{
					MEM32(ebp) = 0u;
					edi = 0u;
				}
				else
				{
					ecx = 0u;
					if (FLOAT_AT(esi + 8u) < (double)LevelBox_min_x(ebx))
						ecx = 1u;
					if (FLOAT_AT(esi + 8u) > (double)LevelBox_max_x(ebx))
						ecx |= 2u;
					if (FLOAT_AT(esi + 0x10u) < (double)LevelBox_min_z(ebx))
						ecx |= 4u;
					if (FLOAT_AT(esi + 0x10u) > (double)LevelBox_max_z(ebx))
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
			edx = saved_eax;
			ecx = 0u;
			if (FLOAT_AT(edx + 8u) < (double)LevelBox_min_x(ebx))
				ecx = 1u;
			if (FLOAT_AT(edx + 8u) > (double)LevelBox_max_x(ebx))
				ecx |= 2u;
			if (FLOAT_AT(edx + 0x10u) < (double)LevelBox_min_z(ebx))
				ecx |= 4u;
			if (FLOAT_AT(edx + 0x10u) > (double)LevelBox_max_z(ebx))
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
	uint32_t civilians_node_handle = 0, civilians_node_handle_2 = 0, eax = 0, ecx = 0, ignored = 0, ignored_2 = 0, level_box = 0, vector3 = 0;
	uint32_t saved_direction = 0, saved_flags = 0, saved_bounds = 0, saved_index = 0;

	saved_index = index;
	saved_bounds = bounds;
	saved_flags = flags;
	saved_direction = direction;
	civilians_node_handle = object_handle;
	if (civilians_node_handle != GameObjectLastHandle)
	{
		civilians_node_handle_2 = civilians_node_handle;
		GameObjectFromHandle(civilians_node_handle_2, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	ecx = saved_index;
	if (ecx >= 0x10u)
	{
		eax = 0u;
		return eax;
	}
	eax += ecx * 0x4Cu;
	if (MEM32(eax + 0xF0u) == 0u)
	{
		eax = 0u;
		return eax;
	}
	level_box = saved_bounds;
	LevelBox_min_x_BITS(level_box) = MEM32(eax + 0xD8u);
	LevelBox_min_y_BITS(level_box) = MEM32(eax + 0xDCu);
	LevelBox_min_z_BITS(level_box) = MEM32(eax + 0xE0u);
	LevelBox_max_x_BITS(level_box) = MEM32(eax + 0xE4u);
	LevelBox_max_y_BITS(level_box) = MEM32(eax + 0xE8u);
	LevelBox_max_z_BITS(level_box) = MEM32(eax + 0xECu);
	ecx = saved_flags;
	if (ecx != 0u)
		MEM32(ecx) = MEM32(eax + 0xF0u);
	vector3 = saved_direction;
	Vector3_x_BITS(vector3) = MEM32(eax + 0xF4u);
	Vector3_y_BITS(vector3) = MEM32(eax + 0xF8u);
	Vector3_z_BITS(vector3) = MEM32(eax + 0xFCu);
	eax = 1u;
	return eax;
}

/* A collision volume node's start: gives its volume a box of 50 on each side, its collision groups (8
   when none) and the node as its user. */
void GameObjectSceneObjectSetBoundsAndUser(uint32_t eax, uint32_t esi, uint32_t edi)
{
	uint32_t bounds = 0, clear = 0, collision_flags = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, set = 0, template = 0, user = 0, volume = 0, volume_2 = 0;

	template = eax;
	object_handle = edi;
	g_esp = g_esp - 0x18u;
	NodeInitFromStart(object_handle, template);
	volume_2 = CollisionVolumeNode_volume(esi);
	if (volume_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	bounds = g_esp;
	handle = volume_2;
	MEM32(g_esp) = 0xC1C80000u;
	MEM32(g_esp + 4u) = 0xC1C80000u;
	MEM32(g_esp + 8u) = 0xC1C80000u;
	MEM32(g_esp + 0xCu) = 0x41C80000u;
	MEM32(g_esp + 0x10u) = 0x41C80000u;
	MEM32(g_esp + 0x14u) = 0x41C80000u;
	vcVolumeObjectSetHitBounds(handle, bounds);
	clear = 0x10u;
	set = 0u;
	volume = CollisionVolumeNode_volume(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x000DACD6u, 3, volume, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	if (CollisionVolumeNode_collision_flags(esi) == 0u)
		CollisionVolumeNode_collision_flags(esi) = 8u;
	collision_flags = CollisionVolumeNode_collision_flags(esi);
	if ((collision_flags & 8u) != 0u)
	{
		groups = 8u;
		volume = CollisionVolumeNode_volume(esi);
		vcSceneObjectSetCollisionGroups(volume, groups);
		CollisionVolumeNode_collision_flags(esi) = 8u;
	}
	else
	{
		groups = collision_flags;
		volume = CollisionVolumeNode_volume(esi);
		vcSceneObjectSetCollisionGroups(volume, groups);
	}
	user = edi;
	volume = CollisionVolumeNode_volume(esi);
	x86_call(vcSceneObjectSetUser_entry, 0x000DAD2Eu, 2, volume, user);
	g_esp = g_esp + 0x18u;
}

/* Draws a collision volume's box in red, where and as the node is. */
void CollisionVolumeNodeDraw(uint32_t object, uint32_t ebp)
{
	uint32_t bounds = 0, collision_volume_node = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, rotation = 0, translation = 0, volume = 0;

	collision_volume_node = object;
	g_esp = g_esp - 0x18u;
	bounds = g_esp;
	volume = CollisionVolumeNode_volume(collision_volume_node);
	SceneObjectGetBounds(volume, bounds);
	translation = collision_volume_node + 0x7Cu;
	rotation = collision_volume_node + 0x88u;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
	g_esp = g_esp + 0x18u;
}

/* A sound node's destruction: destroys what is under it, takes its sound out of the quadtree or stops
   it, and releases it. */
void GameObjectReleaseSceneObject(uint32_t eax, uint32_t edx, uint32_t object)
{
	uint32_t eax_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, sound = 0, sound_2 = 0, vc_sound_handle = 0;
	uint32_t stack = 0;

	node_handle = eax;
	NodeDestroySubtree(node_handle, &ignored, &edx);
	sound_2 = SoundNode_sound(object);
	if (sound_2 != vcObjectCacheHandle)
	{
		if (sound_2 == 0u || (sound_2 & ~0xFFFFFFu) != 0u)
		{
			stack = SoundNode_sound(object);
			vc_sound_handle = stack;
			x86_call(vcObjectRelease_entry, 0x000DB6B1u, 1, vc_sound_handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
			return;
		}
		vcObjectCacheHandle = sound_2;
		edx = vcClassByType(sound_2 >> 16);
		eax_2 = MEM32((sound_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax_2;
	}
	else
		eax_2 = vcObjectCacheData;
	if (eax_2 == 0u)
	{
		stack = SoundNode_sound(object);
		vc_sound_handle = stack;
		x86_call(vcObjectRelease_entry, 0x000DB6B1u, 1, vc_sound_handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		return;
	}
	if ((MEM8(eax_2 + 4u) & 1u) == 0u)
	{
		sound = SoundNode_sound(object);
		ObjectStopSoundChannelBuffer(edx, sound);
		stack = SoundNode_sound(object);
		vc_sound_handle = stack;
		x86_call(vcObjectRelease_entry, 0x000DB6B1u, 1, vc_sound_handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		return;
	}
	sound = SoundNode_sound(object);
	ObjectRemoveFromQuadtree(sound);
	stack = SoundNode_sound(object);
	vc_sound_handle = stack;
	x86_call(vcObjectRelease_entry, 0x000DB694u, 1, vc_sound_handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
}

/* Gives an effect node another particle system, releasing the one it had. */
void GameObjectSetSceneObject(uint32_t object_handle, uint32_t scene_object)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle_2 = 0, state = 0;
	uint32_t saved_scene_object = 0;

	saved_scene_object = scene_object;
	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	handle = MEM32(esi + 0xD0u);
	x86_call(vcObjectRelease_entry, 0x000DBB7Eu, 1, handle);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	handle = saved_scene_object;
	x86_call(vcObjectAddRef_entry, 0x000DBB88u, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	state = 0u;
	object_handle = object_handle_2;
	MEM32(esi + 0xD0u) = eax;
	GameObjectSendSetOrToggleState(object_handle, state, &ignored_3, &esi);
	state = 0u;
	object_handle = object_handle_2;
	GameObjectSendSetOrToggleState(object_handle, state, &ignored_3, &esi);
}

/* Draws an effect node in the editor: its scene object's bounds in red, the box of its particle system's
   size in green and the facing arrow. */
void EffectNodeDraw(uint32_t object, uint32_t edi, uint32_t node_handle)
{
	uint32_t bounds = 0, color = 0, corners = 0, data = 0, eax = 0, ebp = 0, ebx = 0, effect_handle = 0, effect_handle_2 = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, object_handle = 0, rotation = 0, translation = 0;
	uint32_t saved_node_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_node_handle = node_handle;
	data = edi;
	GameObjectSendMessageToChildren(node_handle, data, &ignored, &ignored_2);
	corners = g_esp;
	effect_handle_2 = EffectNode_effect_handle(object);
	x86_call(vcSceneObjectGetBounds_entry, 0x000DBBD2u, 2, effect_handle_2, corners);
	ebx = object + 0x7Cu;
	translation = ebx;
	ebp = object + 0x88u;
	rotation = ebp;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
	effect_handle = EffectNode_effect_handle(object);
	if (effect_handle == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		translation = ebx;
		rotation = ebp;
		line_color = 0xFF00B400u;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * -0.5);
		line_box = g_esp;
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * -0.5);
		MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * -0.5);
		MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * 0.5);
		MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * 0.5);
		MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * 0.5);
		IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
		color = 0xFFFF0000u;
		bounds = g_esp;
		object_handle = saved_node_handle;
		NodeDrawFacingArrow(object_handle, bounds, color);
		g_esp = g_esp + 0x18u;
		return;
	}
	if (effect_handle == 0u || (effect_handle & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		translation = ebx;
		rotation = ebp;
		line_color = 0xFF00B400u;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * -0.5);
		line_box = g_esp;
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * -0.5);
		MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * -0.5);
		MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * 0.5);
		MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * 0.5);
		MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * 0.5);
		IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
		color = 0xFFFF0000u;
		bounds = g_esp;
		object_handle = saved_node_handle;
		NodeDrawFacingArrow(object_handle, bounds, color);
		g_esp = g_esp + 0x18u;
		return;
	}
	vcObjectCacheHandle = effect_handle;
	eax = MEM32((effect_handle & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(effect_handle >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	translation = ebx;
	rotation = ebp;
	line_color = 0xFF00B400u;
	MEMF(g_esp) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * -0.5);
	line_box = g_esp;
	MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * -0.5);
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * -0.5);
	MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * 0.5);
	MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * 0.5);
	MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * 0.5);
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2, &ebp);
	color = 0xFFFF0000u;
	bounds = g_esp;
	object_handle = saved_node_handle;
	NodeDrawFacingArrow(object_handle, bounds, color);
	g_esp = g_esp + 0x18u;
}

/* An effect node's answer to being copied: gives the copy a clone of its particle system and the same
   placement. */
void GameObjectCloneSceneObject(uint32_t source, uint32_t ebx, uint32_t edi, uint32_t source_handle)
{
	uint32_t eax = 0, effect_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, scene_object = 0, source_handle_2 = 0, target_handle = 0;
	uint32_t saved_source_handle = 0;

	saved_source_handle = source_handle;
	effect_handle = EffectNode_effect_handle(source);
	eax = x86_call(vcObjectClone_entry, 0x000DBD9Du, 1, effect_handle);
	esi = eax;
	if (esi != 0u)
	{
		scene_object = esi;
		object_handle = MEM32(edi);
		GameObjectSetSceneObject(object_handle, scene_object);
		handle = esi;
		x86_call(vcObjectRelease_entry, 0x000DBDB5u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
	}
	target_handle = MEM32(edi);
	source_handle_2 = saved_source_handle;
	GameObjectCopyPlacement(ebx, source_handle_2, target_handle, &esi, &edi);
}

/* What a PointNode is a point of (PointNode.kind); PlayerRespawnUnit looks for the multiplayer spawn
   points (kind 7) with it. */
uint32_t PointNodeGetKind(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, kind = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;

	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
		kind = PointNode_kind(point_node);
		return kind;
	}
	kind = PointNode_kind(GameObjectLastObject);
	return kind;
}

/* Makes a PointNode one of a spline's control points: kind 0, index which point; sets its flag 0x80000. */
void PointNodeSetSplinePoint(uint32_t object_handle, uint32_t spline)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t saved_spline = 0;

	saved_spline = spline;
	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
	}
	else
		point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = saved_spline;
	ecx = Node_flags(point_node) | 0x80000u;
	PointNode_kind(point_node) = 0;
	Node_flags(point_node) = ecx;
}

/* Makes a PointNode the marker of a spline control point's handle: which point, and which side (0 in, 1
   out). */
void GameObjectSetSplineKindWithData(uint32_t object_handle, uint32_t spline, uint32_t data)
{
	uint32_t ecx = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t saved_data = 0, saved_spline = 0;

	saved_spline = spline;
	saved_data = data;
	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
	}
	else
		point_node = GameObjectLastObject;
	PointNode_target_index(point_node) = saved_spline;
	ecx = Node_flags(point_node) | 0x80000u;
	PointNode_kind(point_node) = 1;
	PointNode_handle_side(point_node) = saved_data;
	Node_flags(point_node) = ecx;
}

/* Makes a PointNode one of a path's points: kind 2, index which point. */
uint32_t PointNodeSetPathPoint(uint32_t edx, uint32_t object_handle, uint32_t path)
{
	uint32_t edx_2 = 0, ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t saved_path = 0;

	saved_path = path;
	point_node_handle = object_handle;
	if (point_node_handle == GameObjectLastHandle)
	{
		point_node = GameObjectLastObject;
		PointNode_target_index(point_node) = path;
		PointNode_kind(point_node) = 2;
		return edx;
	}
	point_node_handle_2 = point_node_handle;
	GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
	edx_2 = saved_path;
	PointNode_target_index(point_node) = edx_2;
	PointNode_kind(point_node) = 2;
	return edx_2;
}

/* Makes a PointNode the marker of one of a CiviliansNode's lanes: kind 6, index which lane. */
void PointNodeSetCivilianLane(uint32_t object_handle, uint32_t entry_index)
{
	uint32_t ignored = 0, ignored_2 = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t saved_entry_index = 0;

	saved_entry_index = entry_index;
	point_node_handle = object_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
		PointNode_target_index(point_node) = saved_entry_index;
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, kind = 0, parent = 0, point_node = 0, point_node_handle = 0, point_node_handle_2 = 0;
	uint32_t jump_target = 0;

	point_node_handle = node_handle;
	if (point_node_handle != GameObjectLastHandle)
	{
		point_node_handle_2 = point_node_handle;
		GameObjectFromHandle(point_node_handle_2, &point_node, &ignored, &ignored_2);
	}
	else
		point_node = GameObjectLastObject;
	kind = PointNode_kind(point_node);
	if (kind > 7u)
	{
		eax = 0u;
		return eax;
	}
	jump_target = MEM32(MEM8(kind + 0xDC38Cu) * 4u + 0xDC384u);
	switch (jump_target)
	{
	case 0x0DC355u:
		parent = Node_parent(point_node);
		if (parent == GameObjectLastHandle)
		{
			parent = Node_parent(GameObjectLastObject);
			return parent;
		}
		node_handle = parent;
		GameObjectFromHandle(node_handle, &point_node, &ignored, &ignored_2);
		eax = MEM32(point_node + 0xB8u);
		return eax;
	case 0x0DC378u:
		eax = MEM32(point_node + 0xB8u);
		return eax;
	}
	unreachable();
}

/* The case of PointNodeGetOwner for a spline handle: the parent of its parent. */
uint32_t PointNodeGetOwnerOfHandleTail(uint32_t object)
{
	uint32_t ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, parent = 0;

	parent = Node_parent(object);
	if (parent != GameObjectLastHandle)
	{
		node_handle = parent;
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		parent = Node_parent(node);
		return parent;
	}
	parent = Node_parent(GameObjectLastObject);
	return parent;
}

/* The case of PointNodeGetOwner for the other kinds: the node's parent. */
uint32_t PointNodeGetOwnerParentTail(uint32_t object)
{
	uint32_t parent = 0;

	parent = Node_parent(object);
	return parent;
}

/* A PointNode's draw: by its kind, outlines the point and its number and has its owner
   (PointNodeGetOwner) draw itself, with a spline handle's line, a path point's graph links or a
   civilians lane's box. */
void PointNodeDraw(uint32_t eax, uint32_t ecx, uint32_t edi, uint32_t sender)
{
	uint32_t arg1 = 0, arg5 = 0, bounds = 0, box = 0, box_2 = 0, camera = 0, center = 0, centre = 0, color = 0, color_2 = 0, color_3 = 0, data = 0, data_2 = 0, data_size = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, end_color = 0, esi = 0, flags = 0, font = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, kind = 0, kind_2 = 0, line_box = 0, line_color = 0, line_color_2 = 0, line_end = 0, line_segment = 0, line_start = 0, matrix = 0, message_id = 0, neighbour_count = 0, node_handle = 0, node_index = 0, object = 0, object_handle = 0, object_handle_2 = 0, parent = 0, path_graph_node = 0, path_graph_node_2 = 0, percent = 0, points = 0, position = 0, position_2 = 0, radius = 0, receiver = 0, result = 0, rotation = 0, rotation_2 = 0, rotation_3 = 0, scale = 0, screen_x = 0, screen_y = 0, sender_2 = 0, size = 0, text = 0, translation = 0, translation_2 = 0, world_point = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_98 = 0, stack_9C = 0, stack_A0 = 0, stack_A4 = 0, saved_ebp = 0, stack_AC = 0;
	double f0 = 0;

	ebp = sender;
	esi = ecx;
	node_handle = esi;
	ebx = eax;
	g_esp = g_esp - 0x84u;
	eax_2 = PointNodeGetOwner(node_handle);
	node_handle = eax_2;
	eax_2 = NodeGetOwnPart(node_handle);
	MEM32(g_esp + 0x14u) = eax_2;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0x3F800000u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x3Cu) = 0x3F800000u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	if (ebp != 0u)
	{
		data = edi;
		object_handle_2 = esi;
		GameObjectSendMessageToChildren(object_handle_2, data, &ignored, &ignored_2);
		if ((uint32_t)PointNode_kind(ebx) == 2u && (MEM8(MEM32(g_esp + 0x14u) + 0x2Cu) & 1u) != 0u)
		{
			stack = PointNode_target_index(ebx);
			node_handle = esi;
			eax_2 = PointNodeGetOwner(node_handle);
			object_handle = eax_2;
			index = stack;
			eax_2 = EntityListContainsPair(object_handle, index);
			if (eax_2 == 0u)
			{
				matrix = g_esp + 0x30u;
				color_3 = 0xFF00u;
				radius = 0x40A00000u;
				ebp = ebx + 0x7Cu;
				center = ebp;
				object_handle = esi;
				NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
				matrix = g_esp + 0x3Cu;
				color_3 = 0xFF00u;
				radius = 0x40A00000u;
				center = ebp;
				object_handle = esi;
				NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			}
		}
		kind_2 = PointNode_kind(ebx);
		if (kind_2 == 0u || kind_2 == 2u || kind_2 == 3u || kind_2 == 4u || kind_2 == 5u)
		{
			matrix = g_esp;
			color_3 = 0xFF0000FFu;
			radius = 0x40400000u;
			ebp = ebx + 0x7Cu;
			center = ebp;
			object_handle = esi;
			MEM32(g_esp) = 0u;
			MEM32(g_esp + 4u) = 0x3F800000u;
			MEM32(g_esp + 8u) = 0u;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			matrix = g_esp;
			color_3 = 0xFF0000FFu;
			radius = 0x40400000u;
			center = ebp;
			object_handle = esi;
			MEM32(g_esp) = 0x3F800000u;
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 8u) = 0u;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			screen_y = g_esp + 0x10u;
			screen_x = g_esp + 0xCu;
			world_point = ebp;
			camera = MEM32(edi);
			CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x000DCB66u, 1, font);
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x000DCB70u, 1, scale);
			x87_pop();
			size = 0x41800000u;
			ignored = x86_call(vcTextSetSize_entry, 0x000DCB7Cu, 1, size);
			x87_pop();
			arg1 = PointNode_target_index(ebx) + 1u;
			format = DecimalFormat_VA;
			eax_2 = x86_call(vcFormat_entry, 0x000DCB90u, 2, format, arg1);
			text = eax_2;
			color = 0xFF373737u;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 3.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 4.0));
			x86_call(vcTextDraw_entry, 0x000DCBBCu, 4, x, y, color, text);
			ignored = g_eax;
			ignored_2 = g_ecx;
			arg1 = PointNode_target_index(ebx) + 1u;
			format = DecimalFormat_VA;
			eax_2 = x86_call(vcFormat_entry, 0x000DCBCEu, 2, format, arg1);
			text = eax_2;
			color = 0xFFFFFFFFu;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 2.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 3.0));
			x86_call(vcTextDraw_entry, 0x000DCBF7u, 4, x, y, color, text);
			ignored = g_eax;
			ignored_2 = g_ecx;
			kind = PointNode_kind(ebx);
			MEM32(g_esp + 0x18u) = 0xBFC00000u;
			MEM32(g_esp + 0x1Cu) = 0xBFC00000u;
			MEM32(g_esp + 0x20u) = 0xBFC00000u;
			MEM32(g_esp + 0x24u) = 0x3FC00000u;
			MEM32(g_esp + 0x28u) = 0x3FC00000u;
			MEM32(g_esp + 0x2Cu) = 0x3FC00000u;
			if (kind == 3u || kind == 5u)
			{
				color_2 = 0xFF0000FFu;
				bounds = g_esp + 0x18u;
				object_handle = esi;
				NodeDrawFacingArrow(object_handle, bounds, color_2);
			}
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
				stack = g_esp;
				stack_98 = g_esp + 0x14u;
				stack_9C = g_esp + 0x6Cu;
				stack_A0 = PointNode_target_index(ebx);
				node_handle = esi;
				eax_2 = PointNodeGetOwner(node_handle);
				object_handle = eax_2;
				index = stack_A0;
				bounds = stack_9C;
				flags = stack_98;
				direction = stack;
				eax_2 = CiviliansNodeGetLane(object_handle, index, bounds, flags, direction);
				if (eax_2 == 0u || MEM32(g_esp + 0x14u) == 0u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				translation = g_esp + 0x18u;
				esi = ebx + 0x88u;
				rotation_2 = esi;
				line_color = 0xFF00FF00u;
				line_box = g_esp + 0x6Cu;
				MEM32(g_esp + 0x18u) = 0u;
				MEM32(g_esp + 0x1Cu) = 0u;
				MEM32(g_esp + 0x20u) = 0u;
				IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2, &ebp);
				if (FLOAT_AT(g_esp) < 0.0001f && FLOAT_AT(g_esp) > -0.0001f && FLOAT_AT(g_esp + 4u) < 0.0001f && FLOAT_AT(g_esp + 4u) > -0.0001f && FLOAT_AT(g_esp + 8u) < 0.0001f && FLOAT_AT(g_esp + 8u) > -0.0001f)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				eax_2 = MEM32(g_esp + 4u);
				ecx_2 = MEM32(g_esp + 8u);
				MEM32(g_esp + 0x54u) = MEM32(g_esp);
				MEM32(g_esp + 0x58u) = eax_2;
				centre = g_esp + 0x48u;
				box = g_esp + 0x6Cu;
				MEM32(g_esp + 0x5Cu) = ecx_2;
				x86_call(vcBoxCenter_entry, 0x000DCAA2u, 2, box, centre);
				points = g_esp + 0x6Cu;
				f0 = VectorHalfDistance(points);
				translation_2 = g_esp + 0x18u;
				MEMF(g_esp + 0x60u) = (float)x87_round(f0 * 0.75);
				rotation_3 = esi;
				end_color = 0xFF0000FFu;
				line_color = 0xFF00FF00u;
				line_segment = g_esp + 0x48u;
				LineListDrawTransformed(ebp, line_segment, line_color, end_color, rotation_3, translation_2);
				g_esp = g_esp + 0x84u;
				return;
			}
			node_handle = esi;
			eax_2 = PointNodeGetOwner(node_handle);
			object_handle = eax_2;
			eax_2 = NodeGetVcObject(object_handle);
			vcObjectCacheResolve(&eax_2, &ignored_3);
			esi = eax_2;
			eax_2 = MEM32(esi + 0xBCu);
			vcObjectCacheResolve(&eax_2, &ignored_3);
			ecx_2 = PointNode_target_index(ebx) * 0x2Cu;
			MEM32(g_esp + 0x48u) = 0x3F800000u;
			MEM32(g_esp + 0x4Cu) = 0u;
			MEM32(g_esp + 0x50u) = 0u;
			MEM32(g_esp + 0x54u) = 0u;
			MEM32(g_esp + 0x58u) = 0x3F800000u;
			MEM32(g_esp + 0x5Cu) = 0u;
			MEM32(g_esp + 0x60u) = 0u;
			MEM32(g_esp + 0x64u) = 0u;
			MEM32(g_esp + 0x68u) = 0x3F800000u;
			MEM32(g_esp + 0x18u) = 0xBFC00000u;
			MEM32(g_esp + 0x1Cu) = 0xBFC00000u;
			MEM32(g_esp + 0x20u) = 0xBFC00000u;
			MEM32(g_esp + 0x24u) = 0x3FC00000u;
			MEM32(g_esp + 0x28u) = 0x3FC00000u;
			MEM32(g_esp + 0x2Cu) = 0x3FC00000u;
			ecx_2 += MEM32(eax_2 + 0x28u);
			if ((uint32_t)PointNode_handle_side(ebx) != 0u)
			{
				MEM32(g_esp) = MEM32(ecx_2 + 0x18u);
				MEM32(g_esp + 4u) = MEM32(ecx_2 + 0x1Cu);
				MEM32(g_esp + 8u) = MEM32(ecx_2 + 0x20u);
			}
			else
			{
				MEM32(g_esp) = MEM32(ecx_2 + 0xCu);
				MEM32(g_esp + 4u) = MEM32(ecx_2 + 0x10u);
				MEM32(g_esp + 8u) = MEM32(ecx_2 + 0x14u);
			}
			ebx = esi + 0x24u;
			translation_2 = ebx;
			rotation_3 = esi;
			line_color_2 = 0xFFC864C8u;
			line_end = g_esp;
			line_start = ecx_2;
			LineVerticesDrawTransformed(line_start, line_end, line_color_2, rotation_3, translation_2, &ignored, &ignored_2, &ebp);
			position_2 = g_esp;
			rotation = g_esp + 0x48u;
			box_2 = g_esp + 0x18u;
			result = g_esp + 0x6Cu;
			BoundingBoxTransformByMatrix(result, box_2, rotation, position_2);
			translation = ebx;
			rotation_2 = esi;
			line_color = 0xFFC864C8u;
			line_box = g_esp + 0x6Cu;
			IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2, &ebp);
			g_esp = g_esp + 0x84u;
			return;
		}
		matrix = g_esp;
		color_3 = 0xFF0000FFu;
		radius = 0x40400000u;
		ebx += 0x7Cu;
		center = ebx;
		object_handle = esi;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0x3F800000u;
		MEM32(g_esp + 8u) = 0u;
		NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
		matrix = g_esp;
		color_3 = 0xFF0000FFu;
		radius = 0x40400000u;
		center = ebx;
		object_handle = esi;
		MEM32(g_esp) = 0x3F800000u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
		screen_y = g_esp + 0x10u;
		screen_x = g_esp + 0xCu;
		world_point = ebx;
		camera = MEM32(edi);
		CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp);
		g_esp = g_esp + 0x84u;
		return;
	}
	stack_98 = edi;
	node_handle = esi;
	eax_2 = PointNodeGetOwner(node_handle);
	receiver = eax_2;
	sender_2 = ebp;
	message_id = 0x2AF8u;
	data_2 = stack_98;
	data_size = 0x14u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender_2, receiver, data_2, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	percent = 0x40000000u;
	ebp = ebx + 0x7Cu;
	color = ebp;
	box_2 = ebx + 0x88u;
	object = edi;
	IndexedLineListDrawScaled(object, box_2, color, percent, &ignored_2, &ebp);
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
				stack_98 = edi;
				node_handle = esi;
				eax_2 = PointNodeGetOwner(node_handle);
				receiver = eax_2;
				parent = Node_parent(ebx);
				message_id = 0x2AF8u;
				data_2 = stack_98;
				data_size = 0x14u;
				arg5 = 0u;
				GameObjectSendMessage(message_id, parent, receiver, data_2, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
				g_esp = g_esp + 0x84u;
				return;
			}
			stack_98 = edi;
			node_handle = esi;
			eax_2 = PointNodeGetOwner(node_handle);
			receiver = eax_2;
			parent = Node_parent(ebx);
			message_id = 0x2AF8u;
			data_2 = stack_98;
			data_size = 0x14u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, parent, receiver, data_2, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
			matrix = g_esp + 0x30u;
			color_3 = 0xFF00FF00u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			matrix = g_esp + 0x3Cu;
			color_3 = 0xFF00FF00u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x000DC63Fu, 1, font);
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x000DC649u, 1, scale);
			x87_pop();
			size = 0x41800000u;
			ignored = x86_call(vcTextSetSize_entry, 0x000DC655u, 1, size);
			x87_pop();
			stack_A0 = g_esp + 0x10u;
			stack_A4 = g_esp + 0xCu;
			saved_ebp = ebp;
			stack_AC = MEM32(edi);
		}
		else
		{
			stack_98 = edi;
			node_handle = esi;
			eax_2 = PointNodeGetOwner(node_handle);
			receiver = eax_2;
			parent = Node_parent(ebx);
			message_id = 0x2AF8u;
			data_2 = stack_98;
			data_size = 0x14u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, parent, receiver, data_2, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
			matrix = g_esp + 0x30u;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			matrix = g_esp + 0x3Cu;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x000DC5B2u, 1, font);
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x000DC5BCu, 1, scale);
			x87_pop();
			size = 0x41800000u;
			ignored = x86_call(vcTextSetSize_entry, 0x000DC5C8u, 1, size);
			x87_pop();
			stack_A0 = g_esp + 0x10u;
			stack_A4 = g_esp + 0xCu;
			saved_ebp = ebp;
			stack_AC = MEM32(edi);
		}
		camera = stack_AC;
		world_point = saved_ebp;
		screen_x = stack_A4;
		screen_y = stack_A0;
		CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored, &ebp);
		object_handle = esi;
		eax_2 = NodeGetName(object_handle);
		arg1 = eax_2;
		format = StringFormat_VA;
		eax_2 = x86_call(vcFormat_entry, 0x000DC67Bu, 2, format, arg1);
		text = eax_2;
		color = 0xFF373737u;
		y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 3.0));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 4.0));
		x86_call(vcTextDraw_entry, 0x000DC6A7u, 4, x, y, color, text);
		ignored = g_eax;
		ignored_2 = g_ecx;
		object_handle = esi;
		eax_2 = NodeGetName(object_handle);
		arg1 = eax_2;
		format = StringFormat_VA;
		eax_2 = x86_call(vcFormat_entry, 0x000DC6B8u, 2, format, arg1);
		text = eax_2;
		color = 0xFFFFFFFFu;
		y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 2.0));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 3.0));
		x86_call(vcTextDraw_entry, 0x000DC6E1u, 4, x, y, color, text);
		ignored = g_eax;
		ignored_2 = g_ecx;
		g_esp = g_esp + 0x84u;
		return;
	}
	eax_2 = MEM32(g_esp + 0x14u);
	if (eax_2 == 0u || (MEM8(eax_2 + 0x2Cu) & 1u) == 0u)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	stack = PointNode_target_index(ebx);
	node_handle = esi;
	eax_2 = PointNodeGetOwner(node_handle);
	handle = eax_2;
	index = stack;
	path_graph_node_2 = PathNodeFindByObjectAndIndex(handle, index);
	path_graph_node = path_graph_node_2;
	if (path_graph_node == 0u)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	ebp = 0u;
	if (PathGraphNode_neighbour_count(path_graph_node) <= 0)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	MEM32(g_esp + 0x14u) = path_graph_node + 0x18u;
	do
	{
		position = g_esp + 0x18u;
		node_index = MEM32(MEM32(g_esp + 0x14u));
		eax_2 = PathGraphNodeGetPosition(node_index, position);
		if (eax_2 != 0u)
		{
			matrix = g_esp + 0x30u;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = g_esp + 0x18u;
			object_handle = esi;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
			matrix = g_esp + 0x3Cu;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = g_esp + 0x18u;
			object_handle = esi;
			NodeDrawCircle(object_handle, center, radius, color_3, matrix, &ignored, &ignored_2);
		}
		neighbour_count = PathGraphNode_neighbour_count(path_graph_node);
		ebp++;
		MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x14u) + 4u;
	} while ((int32_t)ebp < (int32_t)neighbour_count);
	g_esp = g_esp + 0x84u;
}

/* A PointNode's answer to being moved: writes its new place back into what owns it, by its kind (spline
   point or handle, path point, spawn group point, box corner, civilian lane). */
void GameObjectDispatchStateTargetAction(uint32_t eax, uint32_t object)
{
	uint32_t box_handle = 0, corner = 0, eax_2 = 0, entry_index = 0, index = 0, kind = 0, node_handle = 0, object_handle = 0, point_handle = 0, point_index = 0, slot = 0, source_handle = 0, target_handle = 0, volume_handle = 0, which_handle = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_eax = 0;

	kind = PointNode_kind(object);
	if (kind > 6u)
		return;
	switch (kind)
	{
	case 0:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = PointNodeGetOwner(node_handle);
		object_handle = eax_2;
		target_handle = stack_8;
		point_index = stack;
		SplineNodeMovePoint(object_handle, target_handle, point_index);
		return;
	case 1:
		stack_8 = PointNode_handle_side(object);
		stack_C = PointNode_target_index(object);
		saved_eax = eax;
		node_handle = eax;
		eax_2 = PointNodeGetOwner(node_handle);
		object_handle = eax_2;
		target_handle = saved_eax;
		point_index = stack_C;
		which_handle = stack_8;
		GameObjectTargetActionApplyTransform(object_handle, target_handle, point_index, which_handle);
		return;
	case 2:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = PointNodeGetOwner(node_handle);
		object_handle = eax_2;
		source_handle = stack_8;
		index = stack;
		PathNodeMovePoint(object_handle, source_handle, index);
		return;
	case 3:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = PointNodeGetOwner(node_handle);
		object_handle = eax_2;
		source_handle = stack_8;
		slot = stack;
		SpawnGroupNodeMovePoint(object_handle, source_handle, slot);
		return;
	case 4:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = PointNodeGetOwner(node_handle);
		box_handle = eax_2;
		point_handle = stack_8;
		corner = stack;
		BoxVolumeNodeCornerMoved(box_handle, point_handle, corner);
		return;
	case 6:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = PointNodeGetOwner(node_handle);
		node_handle = eax_2;
		volume_handle = stack_8;
		entry_index = stack;
		CiviliansNodeUpdateEntryBounds(node_handle, volume_handle, entry_index);
		return;
	case 5:
		return;
	}
}

/* Starts the highlight of a mission menu item growing, from its first step. */
uint32_t MissionMenuElementStartPulse(uint32_t object_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0, mission_menu_element_handle_2 = 0;

	mission_menu_element_handle = object_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
	{
		mission_menu_element_handle_2 = mission_menu_element_handle;
		GameObjectFromHandle(mission_menu_element_handle_2, &mission_menu_element, &ignored, &ignored_2);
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
	uint32_t arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle = 0, player_handle_2 = 0, position = 0, radar_element = 0, radar_element_2 = 0, radar_element_handle = 0, radar_element_handle_2 = 0, rotation = 0, target_handle = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, saved_player = 0, stack_4C = 0, saved_proximity = 0, saved_above = 0, saved_element_handle = 0;

	g_esp = g_esp - 0x30u;
	saved_element_handle = element_handle;
	saved_above = above;
	saved_proximity = proximity;
	radar_element_handle = element_handle;
	if (radar_element_handle != GameObjectLastHandle)
	{
		radar_element_handle_2 = radar_element_handle;
		GameObjectFromHandle(radar_element_handle_2, &radar_element, &ignored, &ignored_2);
		radar_element_2 = radar_element;
	}
	else
		radar_element_2 = GameObjectLastObject;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	saved_player = player;
	player_handle = RadarElement_player_handle(radar_element_2);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (Player_entity_handle(player) != ecx)
	{
		player_handle = RadarElement_player_handle(radar_element_2);
		if (player_handle != ecx)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		}
		else
			player = GameObjectLastObject;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &ignored_2);
		stack_4C = entity;
	}
	else
		stack_4C = GameObjectLastObject;
	if (stack_4C == 0u)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	ecx = GameObjectFamilies(2);
	stack_3C = 0u;
	if ((int32_t)MEM32(ecx + 0x20Cu) > 0)
	{
		stack_44 = 0x10u;
		do
		{
			esi = MEM32(stack_44 + ecx);
			stack_38 = esi;
			if (esi != 0u)
			{
				eax = MEM32(esi + 0x28u);
				edi = 0u;
				stack = eax;
				stack_40 = 0u;
				if ((int32_t)eax > 0)
				{
					do
					{
						ebx = MEM32((MEM32(esi) + 0x1Cu) * edi + MEM32(esi + 0x24u));
						if ((int32_t)(ebx & 0x7F800000u) > 0)
						{
							if (ebx != GameObjectLastHandle)
							{
								handle = ebx;
								GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
								ebp = eax;
							}
							else
								ebp = GameObjectLastObject;
							eax = ((int32_t)ebx >> 11) & 0x7Fu;
							if (((int32_t)eax < 0x46 || (int32_t)eax > 0x4D) && eax != 0x22u && eax != 0x31u && eax != 0x32u && eax != 0x33u && MEM32(ebp + 0x244u) == 0u && ebx != MEM32(saved_player + 0x44u))
							{
								target_handle = ebx;
								HandleIsValidTarget(target_handle, &eax, &ignored);
								if (eax != 0u)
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
									entity_2 = stack_4C;
									entity_handle = MEM32(saved_player + 0x44u);
									ObjectGetTargetHandle(entity_handle, entity_2, &eax, &ignored);
									zero = ebx - eax == 0u;
									arg5 = saved_proximity;
									arg4 = saved_above;
									arg3 = edi;
									arg2 = (((zero == 0u) - 1u) & 0xAu) - 1u;
									arg1 = esi;
									eax = ebp + 8u;
									radar_element_handle_2 = saved_element_handle;
									GameObjectDrawRadarMarker(eax, radar_element_handle_2, arg1, arg2, arg3, arg4, arg5);
									edi = stack_40;
									esi = stack_38;
								}
							}
						}
						edi++;
						stack_40 = edi;
					} while ((int32_t)edi < (int32_t)stack);
					ecx = GameObjectFamilies(2);
				}
			}
			eax = stack_3C + 1u;
			stack_3C = eax;
			stack_44 = stack_44 + 4u;
		} while ((int32_t)eax < (int32_t)MEM32(ecx + 0x20Cu));
	}
	ecx = GameObjectFamilies(6);
	stack_40 = 0u;
	if ((int32_t)MEM32(ecx + 0x20Cu) <= 0)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	stack_44 = 0x10u;
	do
	{
		edi = MEM32(stack_44 + ecx);
		stack = edi;
		if (edi != 0u)
		{
			eax = MEM32(edi + 0x28u);
			ebx = 0u;
			stack_38 = eax;
			stack_3C = 0u;
			if ((int32_t)eax > 0)
			{
				do
				{
					esi = MEM32((MEM32(edi) + 0x1Cu) * ebx + MEM32(edi + 0x24u));
					if ((int32_t)(esi & 0x7F800000u) > 0)
					{
						if (esi != GameObjectLastHandle)
						{
							handle = esi;
							GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
							ebp = eax;
						}
						else
							ebp = GameObjectLastObject;
						if (ebp != 0u)
						{
							handle = MEM32(ebp + 0x54u);
							x86_call(vcSceneObjectGetFlags_entry, 0x000EE4D4u, 1, handle);
							eax = g_eax;
							ignored = g_ecx;
							if ((eax & 4u) == 0u)
							{
								edi = 6u;
								ebx = 0xFF00FF00u;
								if ((esi & 0x3F800u) == 0x1800u)
								{
									edi = 4u;
									ebx = 0xFFFF0000u;
								}
								position = g_esp;
								rotation = g_esp + 0xCu;
								handle = MEM32(ebp + 0x54u);
								x86_call(vcSceneObjectGetTransform_entry, 0x000EE510u, 3, handle, rotation, position);
								ignored_3 = g_eax;
								ignored = g_ecx;
								arg5 = saved_proximity;
								arg4 = saved_above;
								arg3 = ebx;
								arg2 = 0xFFFFFFFFu;
								arg1 = edi;
								radar_element_handle_2 = saved_element_handle;
								eax = g_esp;
								GameObjectDrawRadarMarker(eax, radar_element_handle_2, arg1, arg2, arg3, arg4, arg5);
								ebx = stack_3C;
								edi = stack;
							}
						}
					}
					ebx++;
					stack_3C = ebx;
				} while ((int32_t)ebx < (int32_t)stack_38);
				ecx = GameObjectFamilies(6);
			}
		}
		eax = stack_40 + 1u;
		stack_40 = eax;
		stack_44 = stack_44 + 4u;
	} while ((int32_t)eax < (int32_t)MEM32(ecx + 0x20Cu));
	g_esp = g_esp + 0x30u;
}

/* The change of a flying entity's yaw and pitch speed this frame, towards its turn and control_pitch
   within the spec's rates and pitch limits. */
void EntityComputeFlyingTurnAcceleration(uint32_t ecx, uint32_t edx, uint32_t edi, uint32_t mass)
{
	uint8_t motion_flags = 0;
	uint32_t edx_2 = 0, yaw_rate = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	double f0 = 0;

	Vector3_z_BITS(edi) = 0u;
	Vector3_y_BITS(edi) = 0u;
	Vector3_x_BITS(edi) = 0u;
	if ((double)Entity_turn(ecx) != 0.0f || (double)Entity_yaw_speed(ecx) != 0.0f)
	{
		f0 = 1.0;
		yaw_rate = EntitySpec_yaw_rate(edx);
		stack = MEM32(yaw_rate);
		stack_C = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_thrust(edx)));
		motion_flags = (uint8_t)Entity_motion_flags(ecx);
		stack_8 = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_brake(edx)));
		if ((motion_flags & 0x10u) == 0u)
		{
			if ((motion_flags & 0x20u) != 0u)
			{
				if (!((double)Entity_turn(ecx) > 0.0f))
					f0 = x87_round(x87_round(1.0 - fabs((double)Entity_turn(ecx))) * 0.6666667f);
				else
					f0 = 1.5;
			}
		}
		else if ((double)Entity_turn(ecx) < 0.0f)
			f0 = 1.5;
		else
			f0 = x87_round(x87_round(1.0 - fabs((double)Entity_turn(ecx))) * 0.6666667f);
		stack = float_to_bits((float)x87_round(x87_float(stack) * f0));
		stack_C = float_to_bits((float)x87_round(x87_float(stack_C) * f0));
		f0 = x87_round(fabs((double)Entity_yaw_speed(ecx)) / FLOAT_AT(yaw_rate));
		if (1.0 > f0)
			f0 = 1.0;
		stack_8 = float_to_bits((float)x87_round(f0 * x87_float(stack_8)));
		f0 = x87_round(x87_round(x87_round(x87_round(x87_float(stack) * (double)Entity_turn(ecx)) - (double)Entity_yaw_speed(ecx)) * x87_float(mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(ecx)) >= 0.0f))
		{
			stack = float_to_bits((float)-x87_float(stack_8));
			if (!(f0 < x87_float(stack)))
			{
				if (f0 > x87_float(stack_8))
					f0 = x87_float(stack_8);
			}
			else
				f0 = x87_float(stack);
		}
		else
		{
			stack = float_to_bits((float)-x87_float(stack_C));
			if (!(f0 < x87_float(stack)))
			{
				if (f0 > x87_float(stack_C))
					f0 = x87_float(stack_C);
			}
			else
				f0 = x87_float(stack);
		}
		Vector3_y(edi) = (float)f0;
	}
	if ((double)Entity_control_pitch(ecx) == 0.0f && (double)Entity_pitch_speed(ecx) == 0.0f)
		return;
	f0 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(edx)) * (double)Entity_control_pitch(ecx));
	if (((Entity_flags(ecx) >> 8) & 8u) != 0u)
		f0 = x87_round(f0 * 1.25);
	f0 = x87_round(x87_round(x87_round(f0 - (double)Entity_pitch_speed(ecx)) * x87_float(mass)) * 30.30303f);
	if (!(x87_round(f0 * (double)Entity_pitch_speed(ecx)) >= 0.0f))
	{
		edx_2 = EntitySpec_pitch_brake(edx);
		stack = float_to_bits((float)-FLOAT_AT(edx_2));
		if (f0 < x87_float(stack))
		{
			Vector3_x(edi) = (float)x87_float(stack);
			return;
		}
		if (f0 > FLOAT_AT(edx_2))
			f0 = FLOAT_AT(edx_2);
		Vector3_x(edi) = (float)f0;
		return;
	}
	edx_2 = EntitySpec_pitch_thrust(edx);
	stack = float_to_bits((float)-FLOAT_AT(edx_2));
	if (f0 < x87_float(stack))
	{
		Vector3_x(edi) = (float)x87_float(stack);
		return;
	}
	if (f0 > FLOAT_AT(edx_2))
		f0 = FLOAT_AT(edx_2);
	Vector3_x(edi) = (float)f0;
}

/* The change of a Veritech fighter's roll, yaw and pitch speed this frame from the stick, within the
   spec's rates and pitch limits. */
void VeritechComputeFighterTurnAcceleration(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t esi, uint32_t mass)
{
	uint8_t motion_flags = 0;
	uint32_t edi = 0, entity = 0, entity_handle = 0, entity_spec = 0, entity_spec_2 = 0, mass_2 = 0, mode = 0, yaw_rate = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_mass = 0;
	double f0 = 0, f0_2 = 0;

	saved_mass = mass;
	entity_spec = eax;
	mode = 2u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	mass_2 = mass;
	entity_spec_2 = entity_spec;
	entity = esi;
	entity_handle = ecx;
	EntityComputeRollAcceleration(entity_handle, entity, entity_spec_2, mass_2, mode, &ebx, &f0);
	MEMF(ebx + 8u) = (float)f0;
	if ((double)Entity_turn(esi) != 0.0f || (double)Entity_yaw_speed(esi) != 0.0f)
	{
		yaw_rate = EntitySpec_yaw_rate(entity_spec);
		f0_2 = 1.0;
		motion_flags = (uint8_t)Entity_motion_flags(esi);
		stack = MEM32(yaw_rate);
		stack_C = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_thrust(entity_spec)));
		stack_8 = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_brake(entity_spec)));
		if ((motion_flags & 0x10u) == 0u)
		{
			if ((motion_flags & 0x20u) != 0u)
			{
				if (!((double)Entity_turn(esi) > 0.0f))
					f0_2 = 0.6666667f;
				else
					f0_2 = 1.5;
			}
		}
		else if ((double)Entity_turn(esi) < 0.0f)
			f0_2 = 1.5;
		else
			f0_2 = 0.6666667f;
		stack = float_to_bits((float)x87_round(x87_float(stack) * f0_2));
		stack_C = float_to_bits((float)x87_round(x87_float(stack_C) * f0_2));
		f0_2 = x87_round(fabs((double)Entity_yaw_speed(esi)) / FLOAT_AT(yaw_rate));
		if (1.0 > f0_2)
			f0_2 = 1.0;
		stack_8 = float_to_bits((float)x87_round(f0_2 * x87_float(stack_8)));
		f0_2 = x87_round(x87_round(x87_round(x87_round(x87_float(stack) * (double)Entity_turn(esi)) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
		if (!(x87_round(f0_2 * (double)Entity_yaw_speed(esi)) >= 0.0f))
		{
			stack = float_to_bits((float)-x87_float(stack_8));
			if (!(f0_2 < x87_float(stack)))
			{
				if (f0_2 > x87_float(stack_8))
					f0_2 = x87_float(stack_8);
			}
			else
				f0_2 = x87_float(stack);
		}
		else
		{
			stack = float_to_bits((float)-x87_float(stack_C));
			if (!(f0_2 < x87_float(stack)))
			{
				if (f0_2 > x87_float(stack_C))
					f0_2 = x87_float(stack_C);
			}
			else
				f0_2 = x87_float(stack);
		}
		MEMF(ebx + 4u) = (float)f0_2;
	}
	if ((double)Entity_control_pitch(esi) == 0.0f && (double)Entity_pitch_speed(esi) == 0.0f)
		return;
	f0_2 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(entity_spec)) * (double)Entity_control_pitch(esi));
	if (((Entity_flags(esi) >> 8) & 8u) != 0u)
		f0_2 = x87_round(f0_2 * 1.25);
	f0_2 = x87_round(x87_round(x87_round(f0_2 - (double)Entity_pitch_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
	if (!(x87_round(f0_2 * (double)Entity_pitch_speed(esi)) >= 0.0f))
	{
		edi = EntitySpec_pitch_brake(entity_spec);
		stack = float_to_bits((float)-FLOAT_AT(edi));
		if (f0_2 < x87_float(stack))
		{
			MEMF(ebx) = (float)x87_float(stack);
			return;
		}
		if (f0_2 > FLOAT_AT(edi))
			f0_2 = FLOAT_AT(edi);
		MEMF(ebx) = (float)f0_2;
		return;
	}
	edi = EntitySpec_pitch_thrust(entity_spec);
	stack = float_to_bits((float)-FLOAT_AT(edi));
	if (f0_2 < x87_float(stack))
	{
		MEMF(ebx) = (float)x87_float(stack);
		return;
	}
	if (f0_2 > FLOAT_AT(edi))
		f0_2 = FLOAT_AT(edi);
	MEMF(ebx) = (float)f0_2;
}

/* Works out a vehicle's velocity along its own three axes and keeps none of it: it has no effect.
   EntityMoveVehicle calls it last. */
uint32_t GameObjectGetSceneTransform(uint32_t object)
{
	object += 0x14u;
	return object;
}

/* The change of a vehicle's turn speeds this frame, from turn, its speed and whether it is on the
   ground. */
uint32_t EntityComputeVehicleTurnAcceleration(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entity_handle, uint32_t mass)
{
	uint32_t boost = 0, ecx = 0, edx = 0, entity = 0, entity_spec = 0, ignored = 0, mass_2 = 0, mode = 0, speed_forward = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_entity_handle = 0;
	double f0 = 0, roll_angle = 0;

	g_esp = g_esp - 0xCu;
	saved_entity_handle = entity_handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
	boost = EntitySpec_boost(edi);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(boost))));
	if (!(f0 > 0.65f))
		f0 = 0.65f;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) == 0.0f && (double)Entity_yaw_speed(esi) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			mode = edx;
			mass_2 = saved_mass;
			entity_spec = edi;
			entity = esi;
			entity_handle = saved_entity_handle;
			EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
			MEMF(ebx + 8u) = (float)f0;
		}
		g_esp = g_esp + 0xCu;
		return ebp;
	}
	if ((MEM8(Entity_last_motion_flags_VA(esi)) & 1u) == 0u)
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate_air(edi)) * (double)Entity_turn(esi))) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(esi)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake_air(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust_air(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
	}
	else
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(edi)) * (double)Entity_turn(esi))) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(esi)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
		else
		{
			ecx = EntitySpec_yaw_thrust(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (f0 < x87_float(stack))
			{
				MEMF(ebx + 4u) = (float)x87_float(stack);
				roll_angle = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					mode = edx;
					mass_2 = saved_mass;
					entity_spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
					MEMF(ebx + 8u) = (float)f0;
				}
				g_esp = g_esp + 0xCu;
				return ebp;
			}
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	MEMF(ebx + 4u) = (float)f0;
	roll_angle = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		mode = edx;
		mass_2 = saved_mass;
		entity_spec = edi;
		entity = esi;
		entity_handle = saved_entity_handle;
		EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Adds one frame of turn acceleration to a vehicle's turn speeds, turns its orientation by the yaw and
   carries its roll_angle on, wrapped to 180 either way. */
void EntityIntegrateVehicleTurn(uint32_t entity, uint32_t orientation, uint32_t turn_force, uint32_t mass, uint32_t new_orientation, uint32_t transposed_matrix, uint32_t turn_rates, uint32_t roll)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, transposed_matrix_2 = 0, turn_force_2 = 0, turn_rates_2 = 0, vector = 0;
	uint32_t stack = 0, stack_14 = 0, saved_roll = 0, saved_turn_rates = 0, saved_transposed_matrix = 0, stack_1FFFE8 = 0, stack_1FFFEC = 0, stack_1FFFF4 = 0, stack_1FFFFC = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	g_esp = g_esp - 0xCu;
	stack_1FFFFC = entity;
	stack_1FFFF4 = orientation;
	stack_1FFFEC = mass;
	stack_1FFFE8 = new_orientation;
	saved_transposed_matrix = transposed_matrix;
	saved_turn_rates = turn_rates;
	saved_roll = roll;
	edx = stack_1FFFF4;
	f0 = x87_round(1.0 / x87_float(stack_1FFFEC));
	ebp = stack_1FFFE8;
	transposed_matrix_2 = transposed_matrix;
	stack_1FFFEC = g_esp;
	stack_1FFFE8 = float_to_bits((float)f0);
	turn_force_2 = turn_force;
	eax = stack_1FFFEC;
	f1 = x87_round(FLOAT_AT(turn_force_2 + 4u) * x87_float(stack_1FFFE8));
	t1 = x87_round(FLOAT_AT(turn_force_2 + 8u) * x87_float(stack_1FFFE8));
	MEMF(eax) = (float)x87_round(FLOAT_AT(turn_force_2) * x87_float(stack_1FFFE8));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_14 = g_esp;
	stack_1FFFEC = stack_1FFFFC + 0x54u;
	ebx = stack_14;
	ecx = stack_1FFFEC;
	turn_rates_2 = turn_rates;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx + 4u));
	MEMF(turn_rates_2 + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
	MEMF(turn_rates_2) = (float)t3;
	MEMF(turn_rates_2 + 4u) = (float)t4;
	ecx = turn_rates;
	edi = 0u;
	if (FLOAT_AT(ecx + 4u) < 0.0001f && FLOAT_AT(ecx + 4u) > -0.0001f)
		MEM32(ecx + 4u) = edi;
	if (FLOAT_AT(ecx + 8u) < 0.0001f && FLOAT_AT(ecx + 8u) > -0.0001f)
		MEM32(ecx + 8u) = edi;
	MEM32(transposed_matrix_2) = MEM32(edx);
	MEM32(transposed_matrix_2 + 4u) = MEM32(edx + 4u);
	MEM32(transposed_matrix_2 + 8u) = MEM32(edx + 8u);
	MEM32(transposed_matrix_2 + 0xCu) = MEM32(edx + 0xCu);
	MEM32(transposed_matrix_2 + 0x10u) = MEM32(edx + 0x10u);
	MEM32(transposed_matrix_2 + 0x14u) = MEM32(edx + 0x14u);
	ebx = edx + 0x18u;
	MEM32(transposed_matrix_2 + 0x18u) = MEM32(edx + 0x18u);
	edi = transposed_matrix_2 + 0x18u;
	MEM32(transposed_matrix_2 + 0x1Cu) = MEM32(edx + 0x1Cu);
	MEM32(transposed_matrix_2 + 0x20u) = MEM32(edx + 0x20u);
	stack = MEM32(stack_1FFFFC + 0x6Cu);
	if (FLOAT_AT(ecx + 4u) != 0.0f)
	{
		stack_14 = ebx;
		f0 = x87_round(FLOAT_AT(ecx + 4u) * 0.00057595863f);
		stack_1FFFEC = edi;
		stack_1FFFFC = float_to_bits((float)f0);
		stack_1FFFE8 = float_to_bits((float)x87_cos(f0));
		ebx = stack_14;
		eax = stack_1FFFEC;
		f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFE8));
		t5 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFE8));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFE8));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t5;
		stack_1FFFEC = edi;
		stack_1FFFE8 = edi;
		stack_1FFFFC = float_to_bits((float)x87_sin(x87_float(stack_1FFFFC)));
		ebx = stack_1FFFF4;
		ecx = stack_1FFFEC;
		eax = stack_1FFFE8;
		t6 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFFC));
		t7 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFFC)) + FLOAT_AT(ecx));
		t8 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFFC)) + FLOAT_AT(ecx + 4u));
		MEMF(eax + 8u) = (float)x87_round(t6 + FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)t7;
		MEMF(eax + 4u) = (float)t8;
		vector = edi;
		VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
		stack_1FFFFC = edi;
		stack_1FFFF4 = transposed_matrix_2 + 0xCu;
		ebx = stack_1FFFF4;
		ecx = stack_1FFFFC;
		eax = saved_transposed_matrix;
		f0 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 8u)) - x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 4u)));
		f1 = x87_round(x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx)) - x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 8u)));
		MEMF(eax + 8u) = (float)x87_round(x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx + 4u)) - x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx)));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax) = (float)f0;
		ecx = saved_turn_rates;
	}
	f0 = x87_round(x87_round(FLOAT_AT(ecx + 8u) * 0.033f) + x87_float(stack));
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
	MEM32(ebp) = MEM32(transposed_matrix_2);
	MEM32(ebp + 4u) = MEM32(transposed_matrix_2 + 0xCu);
	MEM32(ebp + 8u) = MEM32(edi);
	MEM32(ebp + 0xCu) = MEM32(transposed_matrix_2 + 4u);
	MEM32(ebp + 0x10u) = MEM32(transposed_matrix_2 + 0x10u);
	MEM32(ebp + 0x14u) = MEM32(transposed_matrix_2 + 0x1Cu);
	MEM32(ebp + 0x18u) = MEM32(transposed_matrix_2 + 8u);
	MEM32(ebp + 0x1Cu) = MEM32(transposed_matrix_2 + 0x14u);
	MEM32(ebp + 0x20u) = MEM32(transposed_matrix_2 + 0x20u);
	MEMF(saved_roll) = (float)f0;
	g_esp = g_esp + 0xCu;
}

/* Moves an entity through one frame's velocity against the scene, up to four hits
   (EntityHitSceneObject), and writes where it ends up and the velocity it is left with. */
void EntitySweepCollisions(uint32_t ebx, uint32_t ebp, uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t position, uint32_t velocity, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t carry = 0;
	uint32_t arg1 = 0, arg10 = 0, arg11 = 0, arg12 = 0, arg13 = 0, arg14 = 0, arg15 = 0, arg16 = 0, arg17 = 0, arg18 = 0, arg19 = 0, arg2 = 0, arg20 = 0, arg21 = 0, arg22 = 0, arg23 = 0, arg24 = 0, arg25 = 0, arg26 = 0, arg27 = 0, arg3 = 0, arg4 = 0, arg5 = 0, arg6 = 0, arg7 = 0, arg8 = 0, arg9 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, hit = 0, hit_position = 0, hit_position_2 = 0, ignored = 0, object_handle = 0, scene_object = 0, sender = 0, trace = 0, velocity_2 = 0;
	uint32_t stack_FC = 0, saved_velocity = 0, saved_position = 0, saved_spec = 0, saved_entity_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0xF8u;
	saved_entity_handle = entity_handle;
	saved_spec = spec;
	saved_position = position;
	saved_velocity = velocity;
	MEM32(g_esp + 0x78u) = ebx;
	MEM32(g_esp + 0x74u) = ebp;
	ebp_2 = entity;
	eax = MEM32(ebp_2 + 8u);
	ecx = MEM32(ebp_2 + 0xCu);
	edx = MEM32(ebp_2 + 0x10u);
	MEM32(g_esp + 0x70u) = esi;
	esi_2 = velocity;
	f0 = FLOAT_AT(esi_2);
	MEM32(g_esp + 0x84u) = eax;
	MEM32(g_esp + 0x6Cu) = edi;
	MEM32(g_esp + 0x88u) = ecx;
	MEM32(g_esp + 0x8Cu) = edx;
	if (f0 == 0.0f && FLOAT_AT(esi_2 + 4u) == 0.0f)
	{
		f0 = FLOAT_AT(esi_2 + 8u);
		t1 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 == t1)
		{
			edi_2 = MEM32(g_esp + 0x6Cu);
			esi_2 = MEM32(g_esp + 0x70u);
			g_esp = g_esp + 0xF8u;
			*p_eax = eax;
			*p_esi = esi_2;
			*p_edi = edi_2;
			return;
		}
	}
	edx = MEM32(ebp_2 + 0xCu);
	ecx = MEM32(ebp_2 + 0x18Cu) & 0x7C0000u;
	MEM32(g_esp + 0x90u) = MEM32(ebp_2 + 8u);
	eax = MEM32(ebp_2 + 0x10u);
	MEM32(g_esp + 0x94u) = edx;
	ecx -= 0x40000u;
	carry = ecx != 0u;
	ecx = 0u - ecx;
	MEM32(g_esp + 0x98u) = eax;
	MEMF(g_esp + 0x9Cu) = (float)FLOAT_AT(MEM32(spec + 0x30u));
	MEM32(g_esp + 0xE8u) = 0u;
	MEM32(g_esp + 0xECu) = 0u;
	MEM32(g_esp + 0xF0u) = 0u;
	MEM32(g_esp + 0x7Cu) = 0x3D072B02u;
	MEM32(g_esp + 0x80u) = g_esp + 0xA0u;
	velocity_2 = velocity;
	eax = MEM32(g_esp + 0x80u);
	f1 = x87_round(FLOAT_AT(velocity_2 + 4u) * FLOAT_AT(g_esp + 0x7Cu));
	t2 = x87_round(FLOAT_AT(velocity_2 + 8u) * FLOAT_AT(g_esp + 0x7Cu));
	MEMF(eax) = (float)x87_round(FLOAT_AT(velocity_2) * FLOAT_AT(g_esp + 0x7Cu));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	ebx_2 = 0u;
	MEM32(g_esp + 0xACu) = MEM32(ebp_2 + 0x194u);
	MEM32(g_esp + 0xB0u) = (((ecx - ecx - carry) & 0x100u) + 0x100u) | 0x1CCC4u;
	MEM32(g_esp + 0xB4u) = 0xFFFFFFFFu;
	MEM32(g_esp + 0xB8u) = 0u;
	for (;;)
	{
		MEM32(g_esp + 0x68u) = 1u;
		MEM32(g_esp + 0x64u) = g_esp + 0x90u;
		trace = MEM32(g_esp + 0x64u);
		hit_position = MEM32(g_esp + 0x68u);
		eax = SceneSweepSphere(trace, hit_position);
		if (eax == 0u)
			break;
		MEM32(g_esp + 0x68u) = MEM32(g_esp + 0xBCu);
		handle = MEM32(g_esp + 0x68u);
		x86_call(vcSceneObjectGetFlags_entry, 0x000F2957u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		if ((eax & 0x20u) == 0u)
		{
			MEM32(g_esp + 0x68u) = esi_2;
			edi_2 = g_esp;
			esi_2 = g_esp + 0x90u;
			stack_FC = saved_entity_handle;
			x86_rep_movs32(edi_2, esi_2, 0x1Au);
			esi_2 += 0x68u;
			object_handle = stack_FC;
			arg1 = MEM32(g_esp);
			arg2 = MEM32(g_esp + 4u);
			arg3 = MEM32(g_esp + 8u);
			arg4 = MEM32(g_esp + 0xCu);
			arg5 = MEM32(g_esp + 0x10u);
			arg6 = MEM32(g_esp + 0x14u);
			arg7 = MEM32(g_esp + 0x18u);
			arg8 = MEM32(g_esp + 0x1Cu);
			arg9 = MEM32(g_esp + 0x20u);
			arg10 = MEM32(g_esp + 0x24u);
			arg11 = MEM32(g_esp + 0x28u);
			arg12 = MEM32(g_esp + 0x2Cu);
			arg13 = MEM32(g_esp + 0x30u);
			arg14 = MEM32(g_esp + 0x34u);
			arg15 = MEM32(g_esp + 0x38u);
			arg16 = MEM32(g_esp + 0x3Cu);
			arg17 = MEM32(g_esp + 0x40u);
			arg18 = MEM32(g_esp + 0x44u);
			arg19 = MEM32(g_esp + 0x48u);
			arg20 = MEM32(g_esp + 0x4Cu);
			arg21 = MEM32(g_esp + 0x50u);
			arg22 = MEM32(g_esp + 0x54u);
			arg23 = MEM32(g_esp + 0x58u);
			arg24 = MEM32(g_esp + 0x5Cu);
			arg25 = MEM32(g_esp + 0x60u);
			arg26 = MEM32(g_esp + 0x64u);
			arg27 = MEM32(g_esp + 0x68u);
			edi_2 += 0x68u;
			EntityHitSceneObject(esi_2, edi_2, object_handle, arg1, arg2, arg3, arg4, arg5, arg6, arg7, arg8, arg9, arg10, arg11, arg12, arg13, arg14, arg15, arg16, arg17, arg18, arg19, arg20, arg21, arg22, arg23, arg24, arg25, arg26, arg27, &ebx_2, &ebp_2);
			if (x87_round(FLOAT_AT(MEM32(saved_spec + 0x30u)) * 0.5) < x87_round(FLOAT_AT(g_esp + 0x94u) - FLOAT_AT(g_esp + 0xD8u)))
				MEM32(ebp_2 + 0x84u) = MEM32(ebp_2 + 0x84u) | 1u;
		}
		ecx = MEM32(g_esp + 0xBCu);
		MEM32(g_esp + 0x68u) = g_esp + 0xD4u;
		MEM32(g_esp + 0x64u) = ecx;
		MEM32(g_esp + 0x60u) = ebp_2;
		MEM32(g_esp + 0x5Cu) = saved_entity_handle;
		sender = MEM32(g_esp + 0x5Cu);
		hit = MEM32(g_esp + 0x60u);
		scene_object = MEM32(g_esp + 0x64u);
		hit_position_2 = MEM32(g_esp + 0x68u);
		SceneObjectSendUserMessage(sender, hit, scene_object, hit_position_2);
		ebx_2++;
		if ((int32_t)ebx_2 >= 4)
			break;
		esi_2 = saved_velocity;
	}
	eax = saved_position;
	edx = MEM32(g_esp + 0x94u);
	MEM32(eax) = MEM32(g_esp + 0x90u);
	ecx = MEM32(g_esp + 0x98u);
	MEM32(eax + 4u) = edx;
	MEM32(eax + 8u) = ecx;
	MEM32(g_esp + 0x80u) = g_esp + 0x84u;
	ebx_2 = saved_position;
	ecx = MEM32(g_esp + 0x80u);
	eax = saved_velocity;
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t3 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t3;
	MEM32(g_esp + 0x80u) = g_esp + 0xE8u;
	ebx_2 = saved_velocity;
	ecx = MEM32(g_esp + 0x80u);
	eax = saved_velocity;
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
	t4 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t4;
	MEM32(g_esp + 0x80u) = 0x41F26C9Bu;
	ebx_2 = saved_velocity;
	eax = saved_velocity;
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x80u));
	t5 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x80u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x80u));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t5;
	edi_2 = MEM32(g_esp + 0x6Cu);
	esi_2 = MEM32(g_esp + 0x70u);
	g_esp = g_esp + 0xF8u;
	*p_eax = eax;
	*p_esi = esi_2;
	*p_edi = edi_2;
}

/* Which stretch of the path to follow is nearest to a place, and whether the place lies past its end; -1
   with no path. */
void FollowPathSteeringFindNearestSegment(uint32_t position, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t esi = *p_esi;
	uint16_t flags = 0;
	uint32_t a = 0, a_2 = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, b = 0, b_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_object = 0, out = 0, path = 0, position_2 = 0, vector = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	entity_handle = Steering_entity_handle(esi);
	MEM32(esi + 0x34u) = 0u;
	t1 = GameObjectLastHandle;
	position_2 = position;
	g_esp = g_esp - 0x94u;
	MEM32(g_esp + 0x4Cu) = 0x7F7FFFFFu;
	MEM32(g_esp + 0x50u) = 0xFFFFFFFFu;
	if (entity_handle != t1)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	path = FollowPathSteering_path(esi);
	MEM32(g_esp + 0x60u) = path;
	if (eax == 0u || path == 0u || PathPointList_point_count(path) < 1)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0x94u;
		*p_eax = eax;
		return;
	}
	ebx = PathPointList_points(path);
	MEM32(g_esp + 0x80u) = ebx;
	if (ebx == 0u)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0x94u;
		*p_eax = eax;
		return;
	}
	linked_object = FollowPathSteering_linked_object(esi);
	if (linked_object != GameObjectLastHandle)
	{
		handle = linked_object;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MEM32(g_esp + 0x1Cu) = eax;
		ecx = eax;
	}
	else
	{
		ecx = GameObjectLastObject;
		MEM32(g_esp + 0x1Cu) = ecx;
	}
	edx = MEM32(position_2 + 4u);
	MEM32(g_esp + 0x20u) = MEM32(position_2);
	eax = MEM32(position_2 + 8u);
	MEM32(g_esp + 0x24u) = edx;
	flags = (uint16_t)FollowPathSteering_flags(esi);
	MEM32(g_esp + 0x28u) = eax;
	eax = PathPointList_point_count(path) - 1u;
	MEM32(g_esp + 0x48u) = eax;
	if (((flags >> 8) & 0x20u) != 0u)
	{
		eax++;
		MEM32(g_esp + 0x48u) = eax;
	}
	ebp = 0u;
	if ((int32_t)eax <= 0)
	{
		eax = MEM32(g_esp + 0x50u);
		g_esp = g_esp + 0x94u;
		*p_eax = eax;
		*p_esi = esi;
		return;
	}
	MEM32(g_esp + 0x70u) = g_esp + 0xCu;
	MEM32(g_esp + 0x78u) = g_esp;
	MEM32(g_esp + 0x68u) = g_esp + 0x3Cu;
	MEM32(g_esp + 0x74u) = g_esp + 0xCu;
	MEM32(g_esp + 0x64u) = g_esp + 0x20u;
	MEM32(g_esp + 0x58u) = g_esp + 0x2Cu;
	MEM32(g_esp + 0x84u) = g_esp + 0x2Cu;
	MEM32(g_esp + 0x6Cu) = g_esp + 0x3Cu;
	edi = ebx + 8u;
	for (;;)
	{
		eax = MEM32(MEM32(g_esp + 0x60u)) - 1u;
		MEM32(g_esp + 0xCu) = MEM32(edi - 8u);
		t2 = eax;
		MEM32(g_esp + 0x10u) = MEM32(edi - 4u);
		edx = MEM32(edi);
		MEM32(g_esp + 0x38u) = 0u;
		MEM32(g_esp + 0x14u) = edx;
		if (ebp != t2)
		{
			MEM32(g_esp) = MEM32(edi + 0x18u);
			MEM32(g_esp + 4u) = MEM32(edi + 0x1Cu);
			eax = MEM32(edi + 0x20u);
		}
		else
		{
			MEM32(g_esp) = MEM32(ebx);
			edx = MEM32(ebx + 4u);
			ebx += 8u;
			MEM32(g_esp + 4u) = edx;
			eax = MEM32(ebx);
		}
		MEM32(g_esp + 8u) = eax;
		if (ecx != 0u)
		{
			arg4 = g_esp + 0xCu;
			arg3 = g_esp + 0xCu;
			arg2 = ecx;
			arg1 = 0u;
			arg0 = MEM32(esi + 0xCu) & 0x8000u;
			ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &esi);
			arg4 = g_esp;
			arg3 = g_esp;
			arg2 = MEM32(g_esp + 0x1Cu);
			arg1 = 0u;
			arg0 = MEM32(esi + 0xCu) & 0x8000u;
			ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &esi);
		}
		ebx = MEM32(g_esp + 0x78u);
		ecx = MEM32(g_esp + 0x70u);
		eax = MEM32(g_esp + 0x68u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t3 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t3;
		ebx = MEM32(g_esp + 0x64u);
		ecx = MEM32(g_esp + 0x74u);
		eax = MEM32(g_esp + 0x58u);
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t4 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t4;
		MEM32(g_esp + 0x54u) = MEM32(edi + 0x14u);
		ebx = MEM32(g_esp + 0x6Cu);
		ecx = MEM32(g_esp + 0x84u);
		t5 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(g_esp + 0x7Cu) = (float)x87_round(t5 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		f0 = x87_round(1.0 / FLOAT_AT(g_esp + 0x54u));
		MEMF(g_esp + 0x18u) = (float)f0;
		f0 = x87_round(f0 * FLOAT_AT(g_esp + 0x7Cu));
		if (!(f0 <= 0.0f))
		{
			if (!(f0 >= FLOAT_AT(g_esp + 0x54u)))
			{
				b = g_esp + 0x2Cu;
				a_2 = g_esp + 0x3Cu;
				out = g_esp + 0x88u;
				Vector3CrossProduct(out, a_2, b, &ignored_3, &ignored);
				vector = g_esp + 0x88u;
				f0_2 = VectorLength(vector);
				f0_2 = x87_round(f0_2 * FLOAT_AT(g_esp + 0x18u));
			}
			else
			{
				b_2 = g_esp;
				a = g_esp + 0x20u;
				f0_2 = VectorDistance(a, b_2);
				if ((int32_t)MEM32(esi + 0x20u) < 0)
					MEM32(g_esp + 0x38u) = 1u;
			}
		}
		else
		{
			MEM32(g_esp + 0x18u) = g_esp + 0x2Cu;
			ebx = MEM32(g_esp + 0x18u);
			t6 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ebx + 8u));
			MEMF(g_esp + 0x5Cu) = (float)x87_round(sqrt(x87_round(t6 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ebx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ebx))))));
			f0_2 = FLOAT_AT(g_esp + 0x5Cu);
			if ((int32_t)MEM32(esi + 0x20u) > 0)
				MEM32(g_esp + 0x38u) = 1u;
		}
		if (f0_2 < FLOAT_AT(g_esp + 0x4Cu))
		{
			edx = MEM32(g_esp + 0x38u);
			MEMF(g_esp + 0x4Cu) = (float)f0_2;
			MEM32(g_esp + 0x50u) = ebp;
			MEM32(esi + 0x34u) = edx;
		}
		ebp++;
		edi += 0x20u;
		if ((int32_t)MEM32(g_esp + 0x48u) <= (int32_t)ebp)
			break;
		ebx = MEM32(g_esp + 0x80u);
		ecx = MEM32(g_esp + 0x1Cu);
	}
	eax = MEM32(g_esp + 0x50u);
	g_esp = g_esp + 0x94u;
	*p_eax = eax;
	*p_esi = esi;
}

/* Sends a FollowPathSteering's entity to a point of its path with a new MoveToPointSteering, offset by
   the linked object when there is one. */
void FollowPathSteeringMoveToPoint(uint32_t eax, uint32_t follow_handle, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t a = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, b = 0, data = 0, direction = 0, direction_2 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, follow_path_steering = 0, follow_path_steering_2 = 0, follow_path_steering_handle = 0, follow_path_steering_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_object = 0, out = 0, path = 0, point_count = 0, scale = 0, steering_handle = 0, steps = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, saved_entity = 0, saved_follow_handle = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	saved_follow_handle = follow_handle;
	saved_entity = entity;
	ebx = eax;
	follow_path_steering_handle = follow_handle;
	if (follow_path_steering_handle != GameObjectLastHandle)
	{
		follow_path_steering_handle_2 = follow_path_steering_handle;
		GameObjectFromHandle(follow_path_steering_handle_2, &follow_path_steering, &ignored, &ignored_2);
		follow_path_steering_2 = follow_path_steering;
	}
	else
		follow_path_steering_2 = GameObjectLastObject;
	if (follow_path_steering_2 != 0u && saved_entity != 0u)
	{
		path = FollowPathSteering_path(follow_path_steering_2);
		if (path == 0u || PathPointList_points(path) == 0u)
		{
			g_esp = g_esp + 0x44u;
			return;
		}
		x86_rep_stos32(g_esp, 0u, 0x11u);
		path = FollowPathSteering_path(follow_path_steering_2);
		ebp = PathPointList_points(path);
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
					eax_2 = point_count - 1u;
					if ((int32_t)eax_2 < (int32_t)ecx)
						ecx = eax_2;
				}
				else
					ecx = 0u;
				if ((int32_t)ebx >= 0)
				{
					eax_2 = point_count - 1u;
					if ((int32_t)eax_2 < (int32_t)ebx)
						ebx = eax_2;
				}
				else
					ebx = 0u;
			}
			else
			{
				eax_2 = ecx + point_count;
				edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, point_count);
				eax_2 = ebx + point_count;
				ecx = edx;
				ebx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, point_count);
			}
		}
		else
		{
			ecx = ebx;
			FollowPathSteering_steps(follow_path_steering_2) = 1;
		}
		ecx = ecx << 5;
		edi = ecx + ebp;
		MEM32(g_esp + 0x1Cu) = MEM32(ecx + ebp);
		MEM32(g_esp + 0x20u) = MEM32(edi + 4u);
		ecx = GameObjectLastHandle;
		MEM32(g_esp + 0x24u) = MEM32(edi + 8u);
		linked_object = FollowPathSteering_linked_object(follow_path_steering_2);
		if (linked_object != ecx)
		{
			handle = linked_object;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 != 0u)
		{
			arg4 = g_esp + 0x1Cu;
			arg3 = edi;
			arg2 = eax_2;
			arg1 = 0u;
			arg0 = FollowPathSteering_flags(follow_path_steering_2) & 0x8000u;
			ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &follow_path_steering_2);
		}
		if ((MEM8(follow_path_steering_2 + 0xCu) & 0x10u) != 0u)
		{
			if (MEM32(follow_path_steering_2 + 0x1Cu) != 1u)
			{
				stack = edi;
				ebx = (ebx << 5) + ebp;
				stack_5C = ebx;
				stack_60 = g_esp + 0x30u;
			}
			else
			{
				stack = saved_entity + 8u;
				stack_5C = edi;
				stack_60 = g_esp + 0x30u;
			}
			out = stack_60;
			a = stack_5C;
			b = stack;
			ecx = VectorSubtract(out, a, b);
			vector = g_esp + 0x30u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			scale = MEM32(MEM32(follow_path_steering_2 + 0x10u) + 0x34u);
			vector_2 = g_esp + 0x30u;
			out = g_esp + 0x30u;
			VectorScale(out, vector_2, scale);
		}
		if (MEM32(follow_path_steering_2 + 0x1Cu) == 1u)
		{
			edx = MEM32(follow_path_steering_2 + 0x28u);
			eax_2 = MEM32(follow_path_steering_2 + 0x24u);
			carry = edx != 0u;
			edx = 0u - edx;
			edx = (edx - edx - carry) & 4u;
			carry = eax_2 != 0u;
			eax_2 = 0u - eax_2;
			MEM32(follow_path_steering_2 + 0xCu) = MEM32(follow_path_steering_2 + 0xCu) | edx | ((eax_2 - eax_2 - carry) & 2u);
		}
		MEM32(g_esp) = MEM32(follow_path_steering_2);
		MEM32(g_esp + 4u) = saved_follow_handle;
		MEM32(g_esp + 0x18u) = MEM32(follow_path_steering_2 + 0xCu);
		MEM32(g_esp + 0x2Cu) = MEM32(follow_path_steering_2 + 0x4Cu);
		MEM32(g_esp + 0x28u) = MEM32(follow_path_steering_2 + 0x48u);
		MEM32(g_esp + 0x40u) = 0u;
		MEM32(g_esp + 0x3Cu) = 0u;
		MEM32(g_esp + 8u) = MEM32(follow_path_steering_2 + 0x38u);
		MEM32(g_esp + 0xCu) = MEM32(follow_path_steering_2 + 0x3Cu);
		MEM32(g_esp + 0x10u) = MEM32(follow_path_steering_2 + 0x40u);
		MEM32(g_esp + 0x14u) = MEM32(follow_path_steering_2 + 0x44u);
		data = g_esp;
		steering_handle = MEM32(follow_path_steering_2 + 8u);
		eax_2 = MoveToPointSteeringReplace(steering_handle, data);
		MEM32(follow_path_steering_2 + 8u) = eax_2;
		eax_2 = MEM32(follow_path_steering_2 + 0x1Cu);
		if ((int32_t)eax_2 > 0)
			MEM32(follow_path_steering_2 + 0x1Cu) = eax_2 - 1u;
	}
	g_esp = g_esp + 0x44u;
}

/* Moves a FollowPathSteering's MoveToPointSteering on to a point of its path: its destination, pass
   direction and flags. */
void FollowPathSteeringRetargetPoint(uint32_t eax, uint32_t steering_handle, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t a = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, b = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, flags = 0, follow_path_steering = 0, follow_path_steering_2 = 0, follow_path_steering_handle = 0, follow_path_steering_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, linked_object = 0, object_handle = 0, out = 0, path = 0, point_count = 0, position = 0, scale = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, saved_entity = 0, saved_steering_handle = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	saved_steering_handle = steering_handle;
	saved_entity = entity;
	ebx = eax;
	follow_path_steering_handle = steering_handle;
	if (follow_path_steering_handle != GameObjectLastHandle)
	{
		follow_path_steering_handle_2 = follow_path_steering_handle;
		GameObjectFromHandle(follow_path_steering_handle_2, &follow_path_steering, &ignored, &ignored_2);
		follow_path_steering_2 = follow_path_steering;
	}
	else
		follow_path_steering_2 = GameObjectLastObject;
	if (follow_path_steering_2 != 0u && saved_entity != 0u)
	{
		path = FollowPathSteering_path(follow_path_steering_2);
		if (path == 0u || PathPointList_points(path) == 0u)
		{
			g_esp = g_esp + 0x44u;
			return;
		}
		x86_rep_stos32(g_esp, 0u, 0x11u);
		path = FollowPathSteering_path(follow_path_steering_2);
		ebp = PathPointList_points(path);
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
					eax_2 = point_count - 1u;
					if ((int32_t)eax_2 < (int32_t)ecx)
						ecx = eax_2;
				}
				else
					ecx = 0u;
				if ((int32_t)ebx >= 0)
				{
					eax_2 = point_count - 1u;
					if ((int32_t)eax_2 < (int32_t)ebx)
						ebx = eax_2;
				}
				else
					ebx = 0u;
			}
			else
			{
				eax_2 = ecx + point_count;
				edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, point_count);
				eax_2 = ebx + point_count;
				ecx = edx;
				ebx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, point_count);
			}
		}
		else
		{
			ecx = ebx;
			FollowPathSteering_steps(follow_path_steering_2) = 1;
		}
		ecx = ecx << 5;
		edi = ecx + ebp;
		MEM32(g_esp + 0x1Cu) = MEM32(ecx + ebp);
		MEM32(g_esp + 0x20u) = MEM32(edi + 4u);
		ecx = GameObjectLastHandle;
		MEM32(g_esp + 0x24u) = MEM32(edi + 8u);
		linked_object = FollowPathSteering_linked_object(follow_path_steering_2);
		if (linked_object != ecx)
		{
			handle = linked_object;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 != 0u)
		{
			arg4 = g_esp + 0x1Cu;
			arg3 = edi;
			arg2 = eax_2;
			arg1 = 0u;
			arg0 = FollowPathSteering_flags(follow_path_steering_2) & 0x8000u;
			ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &follow_path_steering_2);
		}
		if ((MEM8(follow_path_steering_2 + 0xCu) & 0x10u) != 0u)
		{
			if (MEM32(follow_path_steering_2 + 0x1Cu) != 1u)
			{
				stack = edi;
				ebx = (ebx << 5) + ebp;
				stack_5C = ebx;
				stack_60 = g_esp + 0x30u;
			}
			else
			{
				stack = saved_entity + 8u;
				stack_5C = edi;
				stack_60 = g_esp + 0x30u;
			}
			out = stack_60;
			a = stack_5C;
			b = stack;
			ecx = VectorSubtract(out, a, b);
			vector = g_esp + 0x30u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			scale = MEM32(MEM32(follow_path_steering_2 + 0x10u) + 0x34u);
			vector_2 = g_esp + 0x30u;
			out = g_esp + 0x30u;
			VectorScale(out, vector_2, scale);
		}
		if (MEM32(follow_path_steering_2 + 0x1Cu) == 1u)
		{
			edx = MEM32(follow_path_steering_2 + 0x28u);
			eax_2 = MEM32(follow_path_steering_2 + 0x24u);
			carry = edx != 0u;
			edx = 0u - edx;
			edx = (edx - edx - carry) & 4u;
			carry = eax_2 != 0u;
			eax_2 = 0u - eax_2;
			MEM32(follow_path_steering_2 + 0xCu) = MEM32(follow_path_steering_2 + 0xCu) | edx | ((eax_2 - eax_2 - carry) & 2u);
		}
		MEM32(g_esp) = MEM32(follow_path_steering_2);
		MEM32(g_esp + 4u) = saved_steering_handle;
		MEM32(g_esp + 0x18u) = MEM32(follow_path_steering_2 + 0xCu);
		MEM32(g_esp + 0x2Cu) = MEM32(follow_path_steering_2 + 0x4Cu);
		MEM32(g_esp + 0x28u) = MEM32(follow_path_steering_2 + 0x48u);
		MEM32(g_esp + 0x40u) = 0u;
		MEM32(g_esp + 0x3Cu) = 0u;
		MEM32(g_esp + 8u) = MEM32(follow_path_steering_2 + 0x38u);
		MEM32(g_esp + 0xCu) = MEM32(follow_path_steering_2 + 0x3Cu);
		MEM32(g_esp + 0x10u) = MEM32(follow_path_steering_2 + 0x40u);
		MEM32(g_esp + 0x14u) = MEM32(follow_path_steering_2 + 0x44u);
		position = g_esp + 0x1Cu;
		object_handle = MEM32(follow_path_steering_2 + 8u);
		MoveToPointSteeringSetDestination(object_handle, position);
		vector_2 = g_esp + 0x30u;
		object_handle = MEM32(follow_path_steering_2 + 8u);
		MoveToPointSteeringSetPassDirection(object_handle, vector_2);
		flags = MEM32(g_esp + 0x18u);
		steering_handle = MEM32(follow_path_steering_2 + 8u);
		MoveToPointSteeringSetFlags(steering_handle, flags);
		eax_2 = MEM32(follow_path_steering_2 + 0x1Cu);
		if ((int32_t)eax_2 > 0)
			MEM32(follow_path_steering_2 + 0x1Cu) = eax_2 - 1u;
	}
	g_esp = g_esp + 0x44u;
}

/* A FollowPathSteering's answer to its move's report: on to the next point, back the other way at the
   end of a back-and-forth path, or, at the end of any other or when the move failed, takes the AI off
   the path and finishes (SteeringFinish). */
void FollowPathSteeringOnArrival(uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t control_handle, uint32_t data, uint32_t arg3, uint32_t arg4)
{
	uint32_t ai_data = 0, arg3_2 = 0, arg5 = 0, data_2 = 0, data_size = 0, destroy = 0, direction = 0, eax = 0, ecx_2 = 0, edx = 0, entity = 0, entity_ai = 0, entity_ai_2 = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, kind = 0, last_segment = 0, message_id = 0, next_segment = 0, next_segment_2 = 0, object = 0, point_count = 0, receiver = 0, sender = 0, steering_handle = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = control_handle;
	MEM32(g_esp + 0xCu) = data;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	entity_handle = Steering_entity_handle(esi);
	if (entity_handle != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_handle;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	eax = MEM32(g_esp + 0x1Cu);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	entity = MEM32(g_esp + 4u);
	entity_ai = EntityGetAI(entity);
	next_segment_2 = FollowPathSteering_next_segment(esi);
	direction = FollowPathSteering_direction(esi);
	entity_ai_2 = entity_ai;
	point_count = PathPointList_point_count(FollowPathSteering_path(esi));
	eax = direction + next_segment_2 + point_count;
	edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
	eax = MEM32(g_esp + 0x24u);
	g_esp = g_esp + 8u;
	t1 = MEM32(eax + 4u);
	MEM32(g_esp + 0xCu) = edx;
	if (t1 != 0u)
	{
		if ((uint32_t)FollowPathSteering_steps(esi) == 0u)
		{
			eax = FollowPathSteering_flags(esi);
			MEM32(g_esp + 0x1Cu) = eax;
			if (((eax >> 8) & 0x40u) == 0u)
			{
				FollowPathSteering_looping(esi) = 1u;
				if (entity_ai_2 != 0u)
				{
					entity_handle = Steering_entity_handle(esi);
					ecx_2 = MEM32(g_esp + 0x18u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 4u;
					MEM32(g_esp + 0x20u) = edx;
					edx = g_esp + 0x20u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = entity_handle;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xF007u;
					message_id = MEM32(g_esp);
					sender = MEM32(g_esp + 4u);
					receiver = MEM32(g_esp + 8u);
					data_2 = MEM32(g_esp + 0xCu);
					data_size = MEM32(g_esp + 0x10u);
					arg5 = 0u;
					GameObjectSendMessage(message_id, sender, receiver, data_2, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = entity_ai_2;
					ai_data = MEM32(g_esp);
					AILeavePath(ai_data);
					g_esp = g_esp + 0x18u;
				}
				edx = MEM32(g_esp + 0x18u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 1u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 1u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				steering_handle = MEM32(g_esp);
				object = MEM32(g_esp + 4u);
				kind = MEM32(g_esp + 8u);
				arg3_2 = MEM32(g_esp + 0xCu);
				destroy = MEM32(g_esp + 0x10u);
				SteeringFinish(steering_handle, object, kind, arg3_2, destroy, &ignored_3, &ignored);
				g_esp = g_esp + 0x14u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x18u;
				return;
			}
			if (FollowPathSteering_last_segment(esi) > 0)
			{
				eax = next_segment_2 + direction * 2u + point_count;
				edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, point_count);
				eax = MEM32(g_esp + 0x1Cu);
				FollowPathSteering_next_segment(esi) = edx;
				edx = MEM32(g_esp + 0xCu);
			}
			last_segment = FollowPathSteering_last_segment(esi);
			FollowPathSteering_direction(esi) = 0u - direction;
			FollowPathSteering_steps(esi) = last_segment;
			FollowPathSteering_flags(esi) = eax & ~6u;
		}
		if (PathPointList_point_count(FollowPathSteering_path(esi)) >= 1)
		{
			entity_handle = Steering_entity_handle(esi);
			FollowPathSteering_next_segment(esi) = edx;
			if (entity_handle == GameObjectLastHandle)
			{
				eax = GameObjectLastObject;
				ecx_2 = MEM32(g_esp + 0x18u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				next_segment = FollowPathSteering_next_segment(esi);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx_2;
				steering_handle = MEM32(g_esp);
				entity = MEM32(g_esp + 4u);
				FollowPathSteeringRetargetPoint(next_segment, steering_handle, entity);
				g_esp = g_esp + 8u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x18u;
				return;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = entity_handle;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
			ecx_2 = MEM32(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			next_segment = FollowPathSteering_next_segment(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			steering_handle = MEM32(g_esp);
			entity = MEM32(g_esp + 4u);
			FollowPathSteeringRetargetPoint(next_segment, steering_handle, entity);
			g_esp = g_esp + 8u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x18u;
			return;
		}
		if (entity_ai_2 != 0u)
		{
			entity_handle_2 = Steering_entity_handle(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
			eax = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x24u) = edx;
			edx = MEM32(g_esp + 0x20u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = entity_handle_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xF007u;
			message_id = MEM32(g_esp);
			sender = MEM32(g_esp + 4u);
			receiver = MEM32(g_esp + 8u);
			data_2 = MEM32(g_esp + 0xCu);
			data_size = MEM32(g_esp + 0x10u);
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data_2, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = entity_ai_2;
			ai_data = MEM32(g_esp);
			AILeavePath(ai_data);
			g_esp = g_esp + 0x18u;
		}
		eax = MEM32(g_esp + 0x18u);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 1u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = 0u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		steering_handle = MEM32(g_esp);
		object = MEM32(g_esp + 4u);
		kind = MEM32(g_esp + 8u);
		arg3_2 = MEM32(g_esp + 0xCu);
		destroy = MEM32(g_esp + 0x10u);
		SteeringFinish(steering_handle, object, kind, arg3_2, destroy, &ignored_3, &ignored);
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	FollowPathSteering_looping(esi) = 0u;
	if (entity_ai_2 != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = entity_ai_2;
		ai_data = MEM32(g_esp);
		AILeavePath(ai_data);
		g_esp = g_esp + 4u;
	}
	ecx_2 = MEM32(g_esp + 0x18u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 1u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx_2;
	steering_handle = MEM32(g_esp);
	object = MEM32(g_esp + 4u);
	kind = MEM32(g_esp + 8u);
	arg3_2 = MEM32(g_esp + 0xCu);
	destroy = MEM32(g_esp + 0x10u);
	SteeringFinish(steering_handle, object, kind, arg3_2, destroy, &ignored_3, &ignored);
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
}

/* The change of a ship's pitch, yaw and roll speed this frame, towards its controls within its spec's
   rates. */
uint32_t EntityComputeShipTurnAcceleration(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entity_handle, uint32_t mass)
{
	uint32_t boost = 0, ecx = 0, edx = 0, entity = 0, entity_spec = 0, ignored = 0, mass_2 = 0, mode = 0, speed_forward = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_entity_handle = 0;
	double f0 = 0, f0_2 = 0, roll_angle = 0;

	g_esp = g_esp - 0xCu;
	saved_entity_handle = entity_handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
	boost = EntitySpec_boost(edi);
	if (!(FLOAT_AT(boost) > 1.0))
	{
		speed_forward = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(speed_forward) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / FLOAT_AT(speed_forward)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(boost))));
	if (!(f0 > 0.65f))
		f0 = 0.65f;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) != 0.0f || (double)Entity_yaw_speed(esi) != 0.0f)
	{
		f0 = x87_round(x87_round(x87_round(x87_round(f0 * x87_round(FLOAT_AT(EntitySpec_yaw_rate(edi)) * (double)Entity_turn(esi))) - (double)Entity_yaw_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
		if (!(x87_round(f0 * (double)Entity_yaw_speed(esi)) >= 0.0f))
		{
			ecx = EntitySpec_yaw_brake(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (!(f0 < x87_float(stack)))
			{
				if (f0 > FLOAT_AT(ecx))
					f0 = FLOAT_AT(ecx);
				MEMF(ebx + 4u) = (float)f0;
			}
			else
				MEMF(ebx + 4u) = (float)x87_float(stack);
		}
		else
		{
			ecx = EntitySpec_yaw_thrust(edi);
			stack = float_to_bits((float)-FLOAT_AT(ecx));
			if (!(f0 < x87_float(stack)))
			{
				if (f0 > FLOAT_AT(ecx))
					f0 = FLOAT_AT(ecx);
				MEMF(ebx + 4u) = (float)f0;
			}
			else
				MEMF(ebx + 4u) = (float)x87_float(stack);
		}
	}
	if ((double)Entity_control_pitch(esi) == 0.0f && (double)Entity_pitch_speed(esi) == 0.0f)
	{
		roll_angle = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			mode = 1u;
			mass_2 = saved_mass;
			entity_spec = edi;
			entity = esi;
			entity_handle = saved_entity_handle;
			EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
			MEMF(ebx + 8u) = (float)f0;
		}
		g_esp = g_esp + 0xCu;
		return ebp;
	}
	f0_2 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(edi)) * (double)Entity_control_pitch(esi));
	if (((Entity_flags(esi) >> 8) & 8u) != 0u)
		f0_2 = x87_round(f0_2 * 1.25);
	f0_2 = x87_round(x87_round(x87_round(f0_2 - (double)Entity_pitch_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
	if (!(x87_round(f0_2 * (double)Entity_pitch_speed(esi)) >= 0.0f))
	{
		ecx = EntitySpec_pitch_brake(edi);
		stack = float_to_bits((float)-FLOAT_AT(ecx));
		if (!(f0_2 < x87_float(stack)))
		{
			if (f0_2 > FLOAT_AT(ecx))
				f0_2 = FLOAT_AT(ecx);
		}
		else
			f0_2 = x87_float(stack);
	}
	else
	{
		ecx = EntitySpec_pitch_thrust(edi);
		stack = float_to_bits((float)-FLOAT_AT(ecx));
		if (!(f0_2 < x87_float(stack)))
		{
			if (f0_2 > FLOAT_AT(ecx))
				f0_2 = FLOAT_AT(ecx);
			MEMF(ebx) = (float)f0_2;
			roll_angle = (double)Entity_roll_angle(esi);
			Entity_flags(esi) &= ~0x800u;
			Entity_control_roll_BITS(esi) = edx;
			Entity_roll_target_BITS(esi) = edx;
			if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
			{
				mode = 1u;
				mass_2 = saved_mass;
				entity_spec = edi;
				entity = esi;
				entity_handle = saved_entity_handle;
				EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
				MEMF(ebx + 8u) = (float)f0;
			}
			g_esp = g_esp + 0xCu;
			return ebp;
		}
		f0_2 = x87_float(stack);
	}
	MEMF(ebx) = (float)f0_2;
	roll_angle = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (roll_angle != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		mode = 1u;
		mass_2 = saved_mass;
		entity_spec = edi;
		entity = esi;
		entity_handle = saved_entity_handle;
		EntityComputeRollAcceleration(entity_handle, entity, entity_spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Adds one frame of a force, over the entity's mass, to its velocity and holds the result inside the
   level's bounds. */
uint32_t EntityIntegrateForce(uint32_t entity_spec, uint32_t esi, uint32_t force, uint32_t position, uint32_t out)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, entity = 0, force_2 = 0, out_2 = 0, out_3 = 0, velocity = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	out_2 = out;
	g_esp = g_esp - 0xCu;
	stack_14 = g_esp;
	stack_18 = float_to_bits((float)x87_round(1.0 / FLOAT_AT(EntitySpec_mass(entity_spec))));
	force_2 = force;
	eax = stack_14;
	f1 = x87_round(FLOAT_AT(force_2 + 4u) * x87_float(stack_18));
	t1 = x87_round(FLOAT_AT(force_2 + 8u) * x87_float(stack_18));
	MEMF(eax) = (float)x87_round(FLOAT_AT(force_2) * x87_float(stack_18));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack = g_esp;
	stack_18 = esi + 0x14u;
	ebx = stack;
	ecx = stack_18;
	out_3 = out;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx + 4u));
	MEMF(out_3 + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
	MEMF(out_3) = (float)t3;
	MEMF(out_3 + 4u) = (float)t4;
	ecx = 0u;
	if (FLOAT_AT(out_2) < 0.0001f && FLOAT_AT(out_2) > -0.0001f)
		MEM32(out_2) = ecx;
	if (FLOAT_AT(out_2 + 4u) < 0.0001f && FLOAT_AT(out_2 + 4u) > -0.0001f)
		MEM32(out_2 + 4u) = ecx;
	if (FLOAT_AT(out_2 + 8u) < 0.0001f && FLOAT_AT(out_2 + 8u) > -0.0001f)
		MEM32(out_2 + 8u) = ecx;
	velocity = out_2;
	entity = esi;
	eax = LevelClampObjectToBounds(entity, velocity, position);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Makes the number given of blasts (Explosion01BlastEffect) at random places inside a box, as a building
   is destroyed. */
void BuildingCreateBlasts(uint32_t box_min, uint32_t box_max, uint32_t count)
{
	uint32_t ebx = 0, ecx = 0, edi = 0, esi = 0, family = 0, ignored = 0, ignored_2 = 0, start_data = 0, start_data_size = 0, type = 0;
	uint32_t saved_box_max = 0, saved_box_min = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x54u;
	saved_box_min = box_min;
	saved_box_max = box_max;
	ebx = count;
	x86_rep_stos32(g_esp, 0u, 0x15u);
	ecx = 0u;
	MEM32(g_esp + 0x4Cu) = 0u;
	MEM32(g_esp + 0x50u) = 0xFFFFFFFFu;
	if ((int32_t)ebx <= 0)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	edi = saved_box_max;
	esi = saved_box_min;
	do
	{
		g_ecx = ecx;
		x86_call(vcRandomUnit_entry, 0x000FDFF8u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		MEMF(g_esp) = (float)x87_round(x87_round(f0 * x87_round(FLOAT_AT(edi) - FLOAT_AT(esi))) + FLOAT_AT(esi));
		g_ecx = ecx;
		x86_call(vcRandomUnit_entry, 0x000FE009u, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 * x87_round(FLOAT_AT(edi + 4u) - FLOAT_AT(esi + 4u))) + FLOAT_AT(esi + 4u));
		x86_call(vcRandomUnit_entry, 0x000FE01Du, 0);
		ecx = g_ecx;
		f0 = x87_pop();
		start_data_size = 0x54u;
		start_data = g_esp;
		type = 0u;
		f0 = x87_round(f0 * x87_round(FLOAT_AT(edi + 8u) - FLOAT_AT(esi + 8u)));
		family = 4u;
		MEM32(g_esp + 0xCu) = 0x3F800000u;
		f0 = x87_round(f0 + FLOAT_AT(esi + 8u));
		MEM32(g_esp + 0x10u) = 0u;
		MEM32(g_esp + 0x14u) = 0u;
		MEM32(g_esp + 0x18u) = 0u;
		MEMF(g_esp + 8u) = (float)f0;
		MEM32(g_esp + 0x1Cu) = 0x3F800000u;
		MEM32(g_esp + 0x20u) = 0u;
		MEM32(g_esp + 0x24u) = 0u;
		MEM32(g_esp + 0x28u) = 0u;
		MEM32(g_esp + 0x2Cu) = 0x3F800000u;
		MEM32(g_esp + 0x30u) = 0u;
		GameObjectCreate(family, type, start_data, start_data_size, &ignored, &ecx, &ignored_2);
		t1 = ebx;
		ebx = t1 - 1u;
	} while (t1 != 1u);
	g_esp = g_esp + 0x54u;
}

/* Turns an EntityToEntityProximityTrigger's stand-in nodes into the objects they carry, puts the two in
   order (an entity first) and sets pair_kind. */
void EntityToEntityProximityTriggerClassifyPair(uint32_t esi)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0;

	eax = MEM32(esi + 0x40u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	edi = 0u;
	if (eax == 0u)
		MEM32(esi + 0x40u) = edi;
	eax = MEM32(esi + 0x44u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == edi)
		MEM32(esi + 0x44u) = edi;
	eax = MEM32(esi + 0x40u);
	if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u)
	{
		node_handle = eax;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		ecx = ((int32_t)eax >> 18) & 0x1Fu;
		if (ecx != 1u)
		{
			if (ecx != 2u)
			{
				zero = ecx - 5u == 0u;
				MEM32(esi + 0x40u) = ((zero == 0u) - 1u) & eax;
			}
			else
				MEM32(esi + 0x40u) = eax;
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
			if (eax == edi)
				MEM32(esi + 0x40u) = edi;
			else
				MEM32(esi + 0x40u) = MEM32(eax + 0x44u);
		}
	}
	eax = MEM32(esi + 0x44u);
	if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u)
	{
		node_handle = eax;
		PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored);
		ecx = ((int32_t)eax >> 18) & 0x1Fu;
		if (ecx != 1u)
		{
			if (ecx != 2u)
			{
				zero = ecx - 5u == 0u;
				MEM32(esi + 0x44u) = ((zero == 0u) - 1u) & eax;
			}
			else
				MEM32(esi + 0x44u) = eax;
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
			if (eax == edi)
				MEM32(esi + 0x44u) = edi;
			else
				MEM32(esi + 0x44u) = MEM32(eax + 0x44u);
		}
	}
	ecx = MEM32(esi + 0x40u);
	eax = ecx & 0x7C0000u;
	MEM32(esi + 0x50u) = edi;
	if (eax == 0x80000u && (MEM32(esi + 0x44u) & 0x7C0000u) == eax)
	{
		MEM32(esi + 0x50u) = 1u;
		return;
	}
	eax = MEM32(esi + 0x44u);
	if ((eax & 0x7C0000u) == 0x80000u)
	{
		MEM32(esi + 0x40u) = eax;
		MEM32(esi + 0x44u) = ecx;
	}
	ecx = MEM32(esi + 0x40u);
	eax = ((int32_t)ecx >> 18) & 0x1Fu;
	if (eax == 2u)
	{
		if ((MEM32(esi + 0x44u) & 0x7C0000u) == 0x140000u)
		{
			MEM32(esi + 0x50u) = eax;
			return;
		}
		if (eax == 2u)
		{
			eax = MEM32(esi + 0x44u);
			if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x7800u)
			{
				MEM32(esi + 0x50u) = 3u;
				return;
			}
		}
	}
	eax = MEM32(esi + 0x44u);
	if ((eax & 0x7C0000u) == 0x140000u)
	{
		MEM32(esi + 0x40u) = eax;
		MEM32(esi + 0x44u) = ecx;
	}
	edx = MEM32(esi + 0x40u);
	eax = ((int32_t)edx >> 18) & 0x1Fu;
	if (eax == 5u)
	{
		ecx = MEM32(esi + 0x44u);
		if ((ecx & 0x7C0000u) == 0x2C0000u && (ecx & 0x3F800u) == 0x7800u)
		{
			MEM32(esi + 0x50u) = 4u;
			return;
		}
	}
	if (eax == 0xBu)
	{
		edx &= 0x3F800u;
		if (edx == 0x7800u)
		{
			eax = MEM32(esi + 0x44u);
			if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == edx)
				MEM32(esi + 0x50u) = 5u;
		}
	}
}

/* The pilot's update: ItemUpdateFall, then the motion that fits what he is doing. */
uint32_t PunyHumanPickupUpdate(uint32_t ebp, uint32_t handle_ref, uint32_t pickup, uint32_t time)
{
	uint32_t eax = 0, own_handle = 0, puny_human_pickup = 0, puny_human_pickup_2 = 0;

	puny_human_pickup = pickup;
	puny_human_pickup_2 = puny_human_pickup;
	own_handle = MEM32(handle_ref);
	ItemUpdateFall(own_handle, puny_human_pickup_2, time);
	puny_human_pickup_2 = puny_human_pickup;
	eax = ItemStartMotion(ebp, puny_human_pickup, puny_human_pickup_2);
	return eax;
}

/* The update the crate, nosecone and capsule pickups install: ItemUpdateFall. */
uint32_t ItemUpdate(uint32_t handle_ref, uint32_t object, uint32_t time)
{
	uint32_t eax = 0, own_handle = 0;

	own_handle = MEM32(handle_ref);
	eax = ItemUpdateFall(own_handle, object, time);
	return eax;
}

/* Starts a burst effect: emits its record's burst_count particles at its place, in random directions of
   the system's cone about its matrix at the system's speed plus the effect's scale (without gravity in
   the level, with the system's vertical pull zeroed), plays one of its sounds, makes a ripple too for a
   WaterSplashEffect handed a water, and destroys itself. */
void BurstEffectStart(uint32_t entry_handle, uint32_t effect, uint32_t start)
{
	uint32_t center = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, effect_start = 0, effect_start_2 = 0, effect_start_3 = 0, effect_start_4 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, matrix = 0, parent = 0, particle_velocity = 0, size = 0, sound_handle = 0, spread = 0, spread_2 = 0, vc_scene_object_handle = 0, velocity = 0;
	uint32_t stack_1C = 0, saved_ecx = 0, stack = 0, saved_start = 0, stack_1FFFF8 = 0, saved_entry_handle = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	saved_entry_handle = entry_handle;
	stack_1FFFF8 = effect;
	saved_start = start;
	ebp = stack_1FFFF8;
	f0 = LevelGravityGet();
	stack_1FFFF8 = 1u;
	if (f0 == 0.0f)
		stack_1FFFF8 = 0u;
	eax = MEM32(MEM32(ebp + 0x58u));
	if (eax != vcObjectCacheHandle)
	{
		if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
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
	edi = 0u;
	if ((int32_t)MEM32(MEM32(ebp + 0x58u) + 0x4Cu) > 0)
	{
		ecx = g_esp;
		stack_1C = g_esp;
		saved_ecx = ecx;
		do
		{
			effect_start_2 = saved_start;
			if (stack_1FFFF8 == 0u)
				MEM32(esi + 0xC0u) = 0u;
			spread = MEM32(esi + 0x12Cu);
			matrix = effect_start_2 + 0xCu;
			direction = g_esp;
			ebp = DirectionBuildRandomSpread(ecx, ebp, direction, matrix, spread);
			ecx = MEM32(esi + 0x124u);
			spread_2 = ecx;
			center = MEM32(esi + 0x120u);
			RandomSpreadRange(center, spread_2, &ecx, &f0);
			stack = float_to_bits((float)x87_round(f0 + (double)EffectStart_scale(effect_start_2)));
			ebx = stack_1C;
			eax = saved_ecx;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack));
			t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			ecx = MEM32(esi + 0x108u);
			spread_2 = MEM32(esi + 0x10Cu);
			center = ecx;
			RandomSpreadRange(center, spread_2, &ecx, &f0);
			size = float_to_bits((float)f0);
			velocity = g_esp;
			effect_start_3 = saved_start;
			handle = MEM32(MEM32(ebp + 0x58u));
			vcParticleSystemEmitParticle(handle, effect_start_3, velocity, size);
			ecx = MEM32(MEM32(ebp + 0x58u) + 0x4Cu);
			edi++;
		} while ((int32_t)edi < (int32_t)ecx);
	}
	LevelGravityGet();
	ebp = MEM32(ebp + 0x58u);
	if ((int32_t)MEM32(ebp + 0x44u) <= 0)
		effect_start = saved_start;
	else
	{
		list = ebp + 4u;
		eax = vcObjectListGetNext(list);
		effect_start = saved_start;
		effect_start_4 = effect_start;
		sound_handle = eax;
		vcSoundPlayAtPoint(sound_handle, effect_start_4);
	}
	edi = saved_entry_handle;
	if ((edi & 0x3F800u) == 0x1B800u)
	{
		parent = EffectStart_parent(effect_start);
		if (parent != 0u)
		{
			particle_velocity = g_esp + 0xCu;
			effect_start_4 = effect_start;
			vc_scene_object_handle = parent;
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x10u) = 0u;
			MEM32(g_esp + 0x14u) = 0u;
			WaterEmitRipple(vc_scene_object_handle, effect_start_4, particle_velocity);
		}
	}
	handle = edi;
	GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x18u;
}

/* Draws what a camera has queued: calls the draw function of every record of its two sorted lists. */
void CameraDrawQueued(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg1 = 0, camera_2 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0;

	camera_2 = camera;
	esi = Camera_first_list_sorted(camera_2);
	eax = Camera_first_list_count(camera_2);
	ebx = esi + eax * 4u;
	if (esi == ebx)
	{
		esi = Camera_second_list_sorted(camera_2);
		ecx = Camera_second_list_count(camera_2);
		ebx = esi + ecx * 4u;
		if (esi != ebx)
		{
			do
			{
				eax = MEM32(esi);
				arg1 = eax;
				camera = camera_2;
				x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, camera, arg1);
				eax = g_eax;
				ecx = g_ecx;
				esi += 4u;
			} while (esi != ebx);
		}
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	do
	{
		eax = MEM32(esi);
		arg1 = eax;
		camera = camera_2;
		eax = x86_icall(MEM32(eax + 0x58u), 0x001130D4u, 0x001130D7u, 2, camera, arg1);
		esi += 4u;
	} while (esi != ebx);
	esi = Camera_second_list_sorted(camera_2);
	ecx = Camera_second_list_count(camera_2);
	ebx = esi + ecx * 4u;
	if (esi != ebx)
	{
		do
		{
			eax = MEM32(esi);
			arg1 = eax;
			camera = camera_2;
			x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, camera, arg1);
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
			eax = MEM32((handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(handle_2 >> 16) + 0x6Cu));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	PlayerRequestModeInControls(ARG32(0), ARG32(1), ARG32(2), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimedEventRowFindNext(ARG32(0), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimedEventPoolsReset(&eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimedEventFindNextDue(ARG32(0), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void TimedEventsDeactivateAll_entry(void)
{
	g_edi = TimedEventsDeactivateAll(g_edi);
	g_esp += 4u;
}

void TimedEventAdd_entry(void)
{
	g_eax = TimedEventAdd(g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8));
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t edx_out = g_edx;
	uint32_t esi_out = g_esi;
	GameObjectSendMessage(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ecx_out, &edx_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_edx = edx_out;
	g_esi = esi_out;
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
	GameObjectEntryDestroy(g_esi, g_edi, ARG32(0), ARG32(1), &eax_out, &ecx_out, &edx_out);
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	ScreenDrawElementsUnderScene(g_ebx, ARG32(0), &eax_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void ScreenDrawElementsOverScene_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	ScreenDrawElementsOverScene(g_ebx, ARG32(0), &eax_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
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
	g_ebp = PlayerViewUpdateWinner(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void CameraUpdateView_entry(void)
{
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	CameraUpdateView(ARG32(0), ARG32(1), ARG32(2), &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PlayerViewUpdateSniper_entry(void)
{
	PlayerViewUpdateSniper(g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerViewUpdateOutOfSniper_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	PlayerViewUpdateOutOfSniper(ARG32(0), ARG32(1), &ebx_out, &esi_out);
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_esi = esi_out;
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
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	PlayerViewResetFromSniper(ARG32(0), &eax_out, &edx_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void GameObjectScreenElementSetVisible_entry(void)
{
	g_eax = GameObjectScreenElementSetVisible(g_eax, ARG32(1));
	g_esp += 4u;
}

void EntityViewConeContains_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	EntityViewConeContains(ARG32(1), ARG32(2), &eax_out, &ebp_out);
	g_eax = eax_out;
	g_ebp = ebp_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	EntityCopyVelocity(ARG32(1), ARG32(2), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void GameObjectGetFlagState_entry(void)
{
	g_eax = GameObjectGetFlagState(ARG32(0));
	g_esp += 4u;
}

void GameObjectSendSetMode_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = GameObjectSendSetMode(g_esi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ScreenRenderFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ScreenRenderFrame(g_ebx, g_ebp, ARG32(0));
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
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t ecx_out = g_ecx;
	uint32_t ebp_out = g_ebp;
	IndexedLineListDrawScaled(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &ecx_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_ecx = ecx_out;
	g_ebp = ebp_out;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	GameObjectSendSetOrToggleState(ARG32(0), ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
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
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	NodeFindSelfOrAncestorOfType(ARG32(0), ARG32(1), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t esi_out = g_esi;
	NodeGetSceneObject(ARG32(0), &eax_out, &ecx_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esi = esi_out;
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
	PlayerStandInEntityNodeSendPlacement(g_eax, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityComputeHoverTurnAcceleration_entry(void)
{
	g_ebp = EntityComputeHoverTurnAcceleration(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void EntityComputeGroundTurnAcceleration_entry(void)
{
	g_ebp = EntityComputeGroundTurnAcceleration(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void CollisionHullCheckShip_entry(void)
{
	g_eax = CollisionHullCheckShip(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void FemalePowerArmorFindTargetInCone_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	FemalePowerArmorFindTargetInCone(g_ebx, g_ebp, ARG32(0), ARG32(1), &eax_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void FemalePowerArmorUpdateTarget_entry(void)
{
	g_edi = FemalePowerArmorUpdateTarget(g_ebx, g_ebp, g_edi, ARG32(0));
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
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	ObjectHandleGetForward(ARG32(0), ARG32(1), &ebx_out, &ebp_out);
	g_ebx = ebx_out;
	g_ebp = ebp_out;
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
	g_eax = AIGroupRunLeader(g_eax, g_ebx, g_ebp, ARG32(0), ARG32(1));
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
	uint32_t edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	AIFindRouteToPoint(g_edi, ARG32(0), ARG32(1), &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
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
	CameraNodeBuildTransform(g_eax, g_ebp, ARG32(0));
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
	uint32_t ebx_out = g_ebx;
	double f0_out;
	EntityComputeRollAcceleration(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &ebx_out, &f0_out);
	g_ebx = ebx_out;
	x87_push(f0_out);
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
	LightNodeDraw(g_eax, g_ecx, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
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
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	MaintainDistSteeringTryPoint(g_edi, ARG32(0), ARG32(1), &eax_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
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
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t edi_out = g_edi;
	ZenCratesMunitionsPickupTakeDamage(g_ebp, ARG32(1), ARG32(2), &eax_out, &ebx_out, &edi_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void ItemStartMotion_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ItemStartMotion(g_ebp, g_edi, ARG32(1));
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
	CollisionVolumeNodeDraw(g_eax, g_ebp);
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
	GameObjectCloneSceneObject(g_eax, g_ebx, g_edi, ARG32(1));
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
	g_ebp = EntityComputeVehicleTurnAcceleration(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void EntityIntegrateVehicleTurn_entry(void)
{
	EntityIntegrateVehicleTurn(ARG32(1), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9));
	g_esp += 4u;
}

void EntitySweepCollisions_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	EntitySweepCollisions(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void FollowPathSteeringFindNearestSegment_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	FollowPathSteeringFindNearestSegment(ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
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
	FollowPathSteeringOnArrival(g_ecx, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void EntityComputeShipTurnAcceleration_entry(void)
{
	g_ebp = EntityComputeShipTurnAcceleration(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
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
	g_eax = PunyHumanPickupUpdate(g_ebp, ARG32(0), ARG32(1), ARG32(2));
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
