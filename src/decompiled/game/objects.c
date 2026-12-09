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
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_paused = 0;
	uint32_t t1 = 0;

	saved_paused = paused;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	t1 = saved_paused;
	ecx = CinemaNode_flags(eax);
	if (t1 == 0u)
	{
		CinemaNode_flags(eax) = ecx & ~2u;
		return;
	}
	CinemaNode_flags(eax) = ecx | 2u;
}

/* Asks the entity of a player for a mode (0 to 3, as PlayerRequestModeChange) only while the player's
   controls are the number given, or whatever they are when it is 0; the pads' functions use it to force
   the fighter near the level's floor. */
void PlayerRequestModeInControls(uint32_t object_handle, uint32_t index, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
				GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &eax, &ignored, &ignored_2, &esi_2);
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 4u) & 1u) != 0u)
		return 0u;
	return 1u;
}

/* Puts an entity where a transform says: its position, orientation and scene object. */
uint32_t EntitySetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = saved_transform;
		Entity_position_BITS(eax)[0] = MEM32(ecx + 0x24u);
		Entity_position_BITS(eax)[1] = MEM32(ecx + 0x28u);
		Entity_position_BITS(eax)[2] = MEM32(ecx + 0x2Cu);
		Entity_orientation_BITS(eax)[0] = MEM32(ecx);
		Entity_orientation_BITS(eax)[1] = MEM32(ecx + 4u);
		Entity_orientation_BITS(eax)[2] = MEM32(ecx + 8u);
		Entity_orientation_BITS(eax)[3] = MEM32(ecx + 0xCu);
		Entity_orientation_BITS(eax)[4] = MEM32(ecx + 0x10u);
		Entity_orientation_BITS(eax)[5] = MEM32(ecx + 0x14u);
		Entity_orientation_BITS(eax)[6] = MEM32(ecx + 0x18u);
		edx = Entity_model(eax);
		Entity_orientation_BITS(eax)[7] = MEM32(ecx + 0x1Cu);
		Entity_orientation_BITS(eax)[8] = MEM32(ecx + 0x20u);
		eax = SceneObjectSetTransform(edx, eax + 0x30u, eax + 8u);
	}
	return eax;
}

/* Fills a list with the entity's target and then its lock-ons, up to the number asked and the entity's
   lock-on count, resets the lock-ons, and returns how many it wrote. */
uint32_t ObjectGetTargetHandles(uint32_t entity, uint32_t count, uint32_t handles)
{
	uint32_t arg0 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0;
	uint32_t stack_1FFFF4 = 0, saved_count = 0;

	saved_count = count;
	stack_1FFFF4 = handles;
	ebp = entity;
	ObjectGetTargetHandle(arg0, ebp, &eax, &ignored);
	ecx = stack_1FFFF4;
	MEM32(ecx) = eax;
	eax = saved_count;
	if ((int32_t)eax <= 1)
		return 1u;
	ebx = Entity_lock_count(ebp);
	if ((int32_t)eax <= (int32_t)ebx)
	{
		stack_1FFFF4 = eax;
		ebx = eax;
	}
	else
		stack_1FFFF4 = ebx;
	if ((int32_t)ebx <= 1)
		return 1u;
	esi = 0u;
	ebx--;
	if ((int32_t)ebx <= 0)
	{
		EntityLockOnKeepFirst(ebp);
		return stack_1FFFF4;
	}
	edi = ecx + 4u;
	do
	{
		eax = EntityLockOnGetHandle(ebp, esi);
		MEM32(edi) = eax;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < (int32_t)ebx);
	EntityLockOnKeepFirst(ebp);
	return stack_1FFFF4;
}

/* Writes an entity's orientation and position as one transform. */
uint32_t EntityGetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = saved_transform;
		MEM32(ecx + 0x24u) = Entity_position_BITS(eax)[0];
		MEM32(ecx + 0x28u) = Entity_position_BITS(eax)[1];
		MEM32(ecx + 0x2Cu) = Entity_position_BITS(eax)[2];
		MEM32(ecx) = Entity_orientation_BITS(eax)[0];
		MEM32(ecx + 4u) = Entity_orientation_BITS(eax)[1];
		MEM32(ecx + 8u) = Entity_orientation_BITS(eax)[2];
		MEM32(ecx + 0xCu) = Entity_orientation_BITS(eax)[3];
		MEM32(ecx + 0x10u) = Entity_orientation_BITS(eax)[4];
		MEM32(ecx + 0x14u) = Entity_orientation_BITS(eax)[5];
		MEM32(ecx + 0x18u) = Entity_orientation_BITS(eax)[6];
		MEM32(ecx + 0x1Cu) = Entity_orientation_BITS(eax)[7];
		eax = Entity_orientation_BITS(eax)[8];
		MEM32(ecx + 0x20u) = eax;
	}
	return eax;
}

/* The slot of the first event queued in an AI's row, made the row's current one; -1 when it has none. */
uint32_t TimedEventRowFindFirst(uint32_t row)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = row;
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x26 || TimedEventCounts(edx) <= 0)
		return 0xFFFFFFFFu;
	eax = 0u;
	ecx = edx * 0x640u + TimedEvent_in_use_VA(TimedEvents_VA);
	while (MEM32(ecx) == 0u)
	{
		eax++;
		ecx += 0x20u;
		if ((int32_t)eax >= 0x32)
			return 0xFFFFFFFFu;
	}
	TimedEventCurrent(edx) = eax;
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
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = row;
	if ((int32_t)edx >= 0 && (int32_t)edx < 0x26)
	{
		eax = TimedEventCurrent(edx) + 1u;
		if ((int32_t)eax >= 0x32)
		{
			eax = 0xFFFFFFFFu;
			*p_eax = eax;
			return;
		}
		ecx = TimedEvent_in_use_VA(TimedEvents(edx * 0x32u + eax));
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
		TimedEventCurrent(edx) = eax;
		*p_eax = eax;
		return;
	}
	eax = 0xFFFFFFFFu;
	*p_eax = eax;
}

/* Copies one TimedEvent. */
void TimedEventCopy(uint32_t destination, uint32_t event)
{
	uint32_t eax = 0, ecx = 0;

	ecx = event;
	if (ecx != 0u)
	{
		eax = destination;
		if (eax != 0u)
		{
			TimedEvent_category(eax) = TimedEvent_category(ecx);
			TimedEvent_due_time(eax) = TimedEvent_due_time(ecx);
			TimedEvent_target(eax) = TimedEvent_target(ecx);
			TimedEvent_sender(eax) = TimedEvent_sender(ecx);
			TimedEvent_delivered(eax) = TimedEvent_delivered(ecx);
			TimedEvent_row(eax) = TimedEvent_row(ecx);
			TimedEvent_data(eax) = TimedEvent_data(ecx);
			TimedEvent_in_use(eax) = TimedEvent_in_use(ecx);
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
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
			eax = EventDataClear(esi);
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
	uint32_t eax = 0, ecx = 0;

	eax = row;
	if ((int32_t)eax >= 0 && (int32_t)eax < 0x26)
	{
		ecx = slot;
		if ((int32_t)ecx >= 0 && (int32_t)ecx < 0x32)
		{
			TimedEventCurrent(eax) = ecx;
			eax = TimedEvents(eax * 0x32u + ecx);
			return eax;
		}
	}
	return 0u;
}

/* Counts anew the events queued in a row (TimedEventCounts), for when the count is out of range. */
void TimedEventRowCount(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t t1 = 0;

	ecx = pool_row;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x26)
		return;
	TimedEventCounts(ecx) = 0u;
	eax = ecx * 0x640u + TimedEvent_in_use_VA(TimedEvents(1));
	edx = 5u;
	do
	{
		if (MEM32(eax - 0x20u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0x20u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0x40u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0x60u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0x80u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0xA0u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0xC0u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0xE0u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		if (MEM32(eax + 0x100u) != 0u)
			TimedEventCounts(ecx) = TimedEventCounts(ecx) + 1u;
		eax += 0x140u;
		t1 = edx;
		edx = t1 - 1u;
	} while (t1 != 1u);
}

/* Counts anew the EventData in use in a row (EventDataCounts), for when the count is out of range. */
void EventDataRowCount(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t t1 = 0;

	ecx = pool_row;
	if ((int32_t)ecx < 0 || (int32_t)ecx >= 0x26)
		return;
	EventDataCounts(ecx) = 0u;
	eax = ecx * 0xA28u + EventData_in_use_VA(EventDatas(1));
	edx = 5u;
	do
	{
		if (MEM32(eax - 0x34u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x34u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x68u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x9Cu) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0xD0u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x104u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x138u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x16Cu) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
		if (MEM32(eax + 0x1A0u) != 0u)
			EventDataCounts(ecx) = EventDataCounts(ecx) + 1u;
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
	return 0xFFFFFFFFu;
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	esi = pool_row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
		return 0u;
	edx = EventDataCounts(esi);
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x32)
	{
		EventDataRowCount(esi);
		edx = EventDataCounts(esi);
		if ((int32_t)edx >= 0 && (int32_t)edx < 0x32)
		{
			eax = EntryPoolRowFindFreeSlot(esi);
			ecx = eax;
			if ((int32_t)ecx >= 0)
			{
				EventDataCounts(esi) = edx + 1u;
				return EventDatas(esi * 0x32u + ecx);
			}
		}
		return 0u;
	}
	eax = EntryPoolRowFindFreeSlot(esi);
	ecx = eax;
	if ((int32_t)ecx < 0)
		return 0u;
	EventDataCounts(esi) = edx + 1u;
	return EventDatas(esi * 0x32u + ecx);
}

/* Gives a timed event's EventData back to the pool and forgets it. */
void TimedEventFreeData(uint32_t pool_entry)
{
	uint32_t eax = 0, ecx = 0, esi = 0;

	esi = pool_entry;
	if (esi != 0u)
	{
		ecx = GameObjectEntry_flags(esi);
		if (ecx != 0u)
		{
			eax = GameObjectEntry_timer(esi);
			if ((int32_t)eax >= 0 && (int32_t)eax < 0x26)
				EventDataCounts(eax) = EventDataCounts(eax) - 1u;
			EventDataClear(ecx);
		}
	}
	GameObjectEntry_flags(esi) = 0u;
}

/* The first event of a row that is due (due_time not after TimedEventsTime) and not delivered yet; 0 for
   none. */
uint32_t TimedEventFindFirstDue(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	esi = pool_row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	eax = TimedEventRowFindFirst(esi);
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
			TimedEventCurrent(esi) = ecx;
			eax = TimedEvents(esi * 0x32u + ecx);
		}
		if (MEM32(eax + 0x1Cu) != 0u && MEM32(eax + 8u) <= edx && MEM32(eax + 0x14u) == 0u)
			return eax;
		eax = TimedEventCurrent(esi) + 1u;
		if ((int32_t)eax >= 0x32)
			break;
		ecx = TimedEvent_in_use_VA(TimedEvents(esi * 0x32u + eax));
		while (MEM32(ecx) == 0u)
		{
			eax++;
			ecx += 0x20u;
			if ((int32_t)eax >= 0x32)
				return 0u;
		}
		TimedEventCurrent(esi) = eax;
		ecx = eax;
	} while (eax != 0xFFFFFFFFu);
	eax = 0u;
	return eax;
}

/* The next event of a row, after its current one, that is due and not delivered yet; 0 for none. */
void TimedEventFindNextDue(uint32_t pool_row, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	esi = pool_row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	TimedEventRowFindNext(esi, &eax, p_ebx);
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
			TimedEventCurrent(esi) = ecx;
			eax = TimedEvents(esi * 0x32u + ecx);
		}
		if (MEM32(eax + 0x1Cu) != 0u && MEM32(eax + 8u) <= edx && MEM32(eax + 0x14u) == 0u)
		{
			*p_eax = eax;
			return;
		}
		eax = TimedEventCurrent(esi) + 1u;
		if ((int32_t)eax >= 0x32)
			break;
		ecx = TimedEvent_in_use_VA(TimedEvents(esi * 0x32u + eax));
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
		TimedEventCurrent(esi) = eax;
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
	uint32_t eax = 0, edx = 0, esi_2 = 0;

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
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x28u;
		return 0u;
	}
	edx = TimedEventCounts(esi_2);
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x32)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		TimedEventRowCount(MEM32(g_esp));
		g_esp = g_esp + 4u;
		if (TimedEventCounts(esi_2) < 0)
			TimedEventCounts(esi_2) = 0u;
		edx = TimedEventCounts(esi_2);
		if ((int32_t)edx >= 0x32)
		{
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x28u;
			return 0u;
		}
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi_2;
	eax = SlotPoolRowFindFreeSlot(MEM32(g_esp));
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
		TimedEventCopy(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 8u;
		MEM32(esi_2 + TimedEvent_in_use_VA(TimedEvents_VA)) = 1u;
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x28u;
	return 1u;
}

/* Takes the event in a row's slot out of the queue and frees its EventData. */
uint32_t TimedEventRemove(uint32_t row, uint32_t slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0;

	ebx = row;
	if ((int32_t)ebx >= 0 && (int32_t)ebx < 0x26)
	{
		eax = slot;
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x32)
		{
			edi = ebx * 4u + TimedEventCurrent_VA;
			MEM32(edi) = eax;
			esi = TimedEvents(ebx * 0x32u + eax);
			if (esi == 0u)
				return 0u;
			TimedEventFreeData(esi);
			TimedEventCounts(ebx) = TimedEventCounts(ebx) - 1u;
			overflow = 0u;
			eax = MEM32(edi) - 1u;
			negative = eax >> 31;
			MEM32(esi + 0x10u) = 0u;
			MEM32(esi + 0x1Cu) = 0u;
			MEM32(edi) = eax & ((negative ^ overflow) - 1u);
			return 1u;
		}
	}
	return 0u;
}

/* Queues a copy of a timed event record as not yet delivered: clears its +0x14 and hands it to
   TimedEventAdd for the row in its +0x18. */
uint32_t TimedEventAddUndelivered(uint32_t esi, uint32_t edi, uint32_t arg0)
{
	uint32_t eax = 0, edi_2 = 0, esi_2 = 0;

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
	esi_2 += 0x20u;
	eax = TimedEventAdd(esi_2, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u), MEM32(g_esp + 0x1Cu), MEM32(g_esp + 0x20u));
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_slot = 0, saved_event = 0;

	saved_event = event;
	saved_slot = slot;
	eax = GameObjectLastHandle;
	ebx = object_handle;
	if (ebx != eax)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi != 0u)
	{
		esi = saved_event;
		if (esi == 0u)
			return eax;
		ebp = TimedEvent_row(esi);
		TimedEvent_delivered(esi)++;
		eax = EntityGetAI(edi);
		if (eax != 0u)
		{
			ecx = EntityAI_on_event(eax);
			if (ecx != 0u)
				eax = x86_icall(ecx, 0x0001D235u, 0x0001D237u, 3, eax, edi, esi);
		}
		if ((int32_t)ebp >= 0)
			eax = TimedEventRemove(ebp, saved_slot);
	}
	return eax;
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
	uint32_t ebx = 0, edi = 0, esi = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	esi = row;
	if ((int32_t)esi >= 0 && (int32_t)esi < 0x26)
	{
		edi = TimedEventCounts(esi);
		eax = TimedEventFindFirstDue(esi);
		if (eax == 0u)
			return eax;
		ebx = saved_object_handle;
		do
		{
			if ((int32_t)edi <= 0)
				break;
			if (MEM32(eax + 4u) == ebx)
				eax = TimedEventDeliver(eax, ebx, TimedEventCurrent(esi));
			edi--;
			if ((int32_t)edi <= 0)
				break;
			TimedEventFindNextDue(esi, &eax, &ebx);
		} while (eax != 0u);
	}
	return eax;
}

/* Drops all the events queued in one AI's row. */
void TimedEventRowClear(uint32_t row)
{
	uint32_t edi = 0, esi = 0;

	edi = row;
	if ((int32_t)edi < 0 || (int32_t)edi >= 0x26)
		return;
	esi = 0u;
	do
	{
		TimedEventRemove(edi, esi);
		esi++;
	} while ((int32_t)esi < 0x32);
}

/* Drops the event in the current slot of a row. */
void TimedEventRemoveCurrent(uint32_t row)
{
	uint32_t eax = 0, ecx = 0;

	ecx = row;
	if ((int32_t)ecx >= 0 && (int32_t)ecx < 0x26)
	{
		eax = TimedEventCurrent(ecx);
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x32)
		{
			TimedEventRemove(ecx, eax);
			return;
		}
	}
}

/* Drops from a row the events not yet delivered that have the target, category and EventData kind given. */
uint32_t TimedEventRemoveMatching(uint32_t eax, uint32_t object_handle, uint32_t row, uint32_t arg2, uint32_t kind)
{
	uint32_t ebp = 0, ebx = 0, edi = 0, esi = 0;
	uint32_t t1 = 0;

	esi = row;
	if ((int32_t)esi >= 0 && (int32_t)esi < 0x26)
	{
		t1 = esi * 0x640u + TimedEvents_VA;
		eax = t1;
		TimedEventCurrent(esi) = 0u;
		if (t1 == 0u)
			return eax;
		ebx = arg2;
		ebp = object_handle;
		edi = kind;
		do
		{
			if (MEM32(eax + 0x1Cu) != 0u && MEM32(eax + 0xCu) == ebx && MEM32(eax + 4u) == ebp && MEM32(eax + 0x14u) == 0u && MEM32(MEM32(eax + 0x10u)) == edi)
				TimedEventRemoveCurrent(esi);
			eax = TimedEventCurrent(esi) + 1u;
			if ((int32_t)eax < 0 || (int32_t)eax >= 0x32)
				break;
			eax = TimedEventRowGetSlot(esi, eax);
		} while (eax != 0u);
	}
	return eax;
}

/* Delivers an event at once, without waiting for its time or queueing it, and frees its EventData. */
uint32_t TimedEventDeliverNow(uint32_t event)
{
	uint32_t eax = 0, edi = 0, esi = 0, object_handle = 0;

	esi = event;
	if (esi == 0u)
		return 0u;
	edi = TimedEvent_row(esi);
	object_handle = TimedEvent_target(esi);
	TimedEvent_delivered(esi) = 0u;
	TimedEvent_row(esi) = -1;
	TimedEventDeliver(esi, object_handle, 0u);
	eax = TimedEvent_data(esi);
	TimedEvent_row(esi) = edi;
	if (eax == 0u)
	{
		TimedEvent_data(esi) = 0u;
		return 1u;
	}
	if ((int32_t)edi >= 0 && (int32_t)edi < 0x26)
		EventDataCounts(edi) = EventDataCounts(edi) - 1u;
	EventDataClear(eax);
	TimedEvent_data(esi) = 0u;
	return 1u;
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
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0;

	eax = definition;
	ecx = family;
	esi = 0u;
	GameObjectFamilies(ecx) = eax;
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
		edx = MEM32(eax + GameObjectFamilies(ecx));
		if (edx != esi)
		{
			MEM32(edx + 0x24u) = esi;
			MEM32(MEM32(eax + GameObjectFamilies(ecx)) + 0x28u) = esi;
			MEM32(MEM32(eax + GameObjectFamilies(ecx)) + 0x2Cu) = esi;
			MEM16(MEM32(eax + GameObjectFamilies(ecx)) + 0x30u) = edi;
			MEM16(MEM32(eax + GameObjectFamilies(ecx)) + 0x32u) = edi;
			MEM32(MEM32(eax + GameObjectFamilies(ecx)) + 0x38u) = 1u;
			edx = MEM32(eax + GameObjectFamilies(ecx));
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
	uint32_t eax = 0, ecx = 0;
	uint32_t t1 = 0;

	ecx = handle;
	if (ecx != 0u && (ecx & 0x7F800000u) != 0u)
	{
		*p_edx = MEM32(GameObjectFamilies(((int32_t)ecx >> 18) & 0x1Fu) + (((int32_t)ecx >> 11) & 0x7Fu) * 4u + 0x10u);
		t1 = (MEM32(*p_edx) + 0x1Cu) * (ecx & 0x7FFu) + MEM32(*p_edx + 0x24u);
		eax = t1;
		if (t1 != 0u && MEM32(eax) == ecx)
		{
			eax += 0x1Cu;
			GameObjectLastHandle = ecx;
			GameObjectLastObject = eax;
			*p_eax = eax;
			*p_ecx = ecx;
			return;
		}
	}
	eax = 0u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* While an object has a change of state pending: tells its state it is left (0xFFFC), moves it to the
   next one with its timer off, and tells that one it is entered (0xFFFD). */
void GameObjectChangeState(uint32_t esi, uint32_t edi, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint16_t ecx = 0;
	uint32_t arg2 = 0, arg5 = 0, eax = 0, ebp = 0;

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
		arg2 = (int16_t)MEM16(esi + 0xCu);
		MEM16(g_esp + 0x10u) = 0u;
		MEM32(g_esp) = 0xFFFCu;
		x86_icall(MEM32(esi + 4u), 0x0001D62Bu, 0x0001D62Eu, 6, esi, edi, arg2, g_esp, 0u, arg5);
		ecx = MEM16(esi + 0xEu);
		MEM16(esi + 0xCu) = ecx;
		MEM16(esi + 0xEu) = ebp;
		MEM32(esi + 0x18u) = ebp;
		arg5 = GameObjectTime;
		MEM32(g_esp) = 0xFFFDu;
		x86_icall(MEM32(esi + 4u), 0x0001D659u, 0x0001D65Cu, 6, esi, edi, (int16_t)ecx, g_esp, 0u, arg5);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_eax = 0, saved_data = 0, saved_message = 0;

	saved_message = message;
	saved_data = data;
	edx = message;
	eax = GameObjectQueueCurrent << 2;
	ebp = MEM32(eax + GameObjectQueueCapacity_VA);
	ebx = (GameObjectMessage_data_size(edx) + 0x17u) & ~3u;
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
		edx = saved_message;
		MEM32(eax + GameObjectQueueCapacity_VA) = ebp;
	}
	ebp = MEM32(eax + GameObjectQueues_VA) + (MEM32(eax + GameObjectQueueUsed_VA) >> 2) * 4u;
	x86_rep_movs32(ebp, edx, 5u);
	ecx = GameObjectMessage_data_size(edx);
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
	uint32_t arg3 = 0, arg4 = 0, eax = 0, ebp = 0, edi = 0, esi = 0;
	uint32_t saved_data = 0, saved_message = 0, saved_entry_pointer = 0, saved_type_record = 0;

	saved_type_record = type_record;
	saved_entry_pointer = entry_pointer;
	saved_message = message;
	saved_data = data;
	esi = GameObjectEntry_handle(entry_pointer);
	ebx = (uint16_t)MEM32(esi);
	arg4 = data;
	arg3 = message;
	edi = esi + 0x1Cu;
	ebp = 0u;
	eax = x86_icall(MEM32(esi + 4u), 0x0001D789u, 0x0001D78Cu, 6, esi, edi, (int16_t)MEM16(esi + 0xCu), arg3, arg4, GameObjectTime);
	if (eax != 0u)
	{
		ebp = 1u;
		eax = saved_type_record;
		*p_ecx = saved_entry_pointer;
		*p_edx = (GameObjectType_size(eax) + 0x1Cu) * (ebx & 0x7FFu);
		esi = *p_edx + GameObjectType_entries(eax);
		GameObjectEntry_handle(*p_ecx) = esi;
		if ((MEM8(esi + 0x10u) & 1u) != 0u)
			GameObjectChangeState(esi, esi + 0x1Cu, p_ecx, p_edx);
		eax = ebp;
		*p_eax = eax;
		return;
	}
	if (MEM16(esi + 0xCu) == 0x7FFFu)
	{
		eax = saved_type_record;
		*p_ecx = saved_entry_pointer;
		*p_edx = (GameObjectType_size(eax) + 0x1Cu) * (ebx & 0x7FFu);
		esi = *p_edx + GameObjectType_entries(eax);
		GameObjectEntry_handle(*p_ecx) = esi;
		if ((MEM8(esi + 0x10u) & 1u) != 0u)
			GameObjectChangeState(esi, esi + 0x1Cu, p_ecx, p_edx);
		eax = ebp;
		*p_eax = eax;
		return;
	}
	eax = x86_icall(MEM32(esi + 4u), 0x0001D7B3u, 0x0001D7B6u, 6, esi, edi, 0x7FFFu, saved_message, saved_data, GameObjectTime);
	ebp = eax;
	eax = saved_type_record;
	*p_ecx = saved_entry_pointer;
	*p_edx = (GameObjectType_size(eax) + 0x1Cu) * (ebx & 0x7FFu);
	esi = *p_edx + GameObjectType_entries(eax);
	GameObjectEntry_handle(*p_ecx) = esi;
	if ((MEM8(esi + 0x10u) & 1u) != 0u)
		GameObjectChangeState(esi, esi + 0x1Cu, p_ecx, p_edx);
	eax = ebp;
	*p_eax = eax;
}

/* Sends a message to an object now, in any state, with GameObjectTime for its time. Hands back whether
   it was answered; 0 with no object. */
void GameObjectSendMessage(uint32_t message_id, uint32_t sender, uint32_t receiver, uint32_t data, uint32_t data_size, uint32_t arg5, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx, uint32_t *p_esi)
{
	uint32_t edx = *p_edx;
	uint16_t eax_2 = 0;
	uint32_t eax = 0, edx_2 = 0;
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
	GameObjectDeliver(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &eax, p_ecx, &edx_2);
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
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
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
			eax = GameObjectQueueMessage(esi, esi + 0x14u);
		else
		{
			eax = MEM32(esi + 8u);
			if (eax != GameObjectLastHandle)
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
					GameObjectDeliver(MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u), g_esp, esi, esi + 0x14u, &eax, &ignored, &ignored_2);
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
	GameObjectQueuedCount = 0u;
	GameObjectQueueUsed(0) = 0u;
	GameObjectQueueUsed(1) = 0u;
	return 0u;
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
	uint32_t eax = 0, ecx = 0, edx = 0;

	ecx = handle;
	edx = MEM32(GameObjectFamilies(((int32_t)ecx >> 18) & 0x1Fu) + (((int32_t)ecx >> 11) & 0x7Fu) * 4u + 0x10u);
	eax = (MEM32(edx) + 0x1Cu) * (ecx & 0x7FFu);
	ecx = MEM32(edx + 0x24u);
	MEM32(eax + ecx + 0x10u) = MEM32(eax + ecx + 0x10u) | flags;
}

/* Clears flags of an object's entry. */
void GameObjectClearFlags(uint32_t handle, uint32_t flags)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	ecx = handle;
	edx = MEM32(GameObjectFamilies(((int32_t)ecx >> 18) & 0x1Fu) + (((int32_t)ecx >> 11) & 0x7Fu) * 4u + 0x10u);
	eax = (MEM32(edx) + 0x1Cu) * (ecx & 0x7FFu);
	ecx = MEM32(edx + 0x24u);
	MEM32(eax + ecx + 0x10u) = MEM32(eax + ecx + 0x10u) & ~flags;
}

/* Pauses every type of a family, or lets them go on (their flag 2): GameObjectsUpdate leaves their
   objects as they are. */
void GameObjectPauseFamily(uint32_t family, uint32_t paused, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, esi = 0;

	*p_edx = family;
	esi = paused;
	ecx = 0x10u;
	do
	{
		eax = MEM32(ecx + GameObjectFamilies(*p_edx));
		if (eax != 0u)
		{
			ebp = MEM32(eax + 0x20u);
			if (esi == 0u)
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;

	esi = file;
	g_esp = g_esp - 0x20u;
	edi = 0u;
	vcFileReadU32(esi, g_esp);
	*p_edx = g_edx;
	if (MEM32(g_esp) == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x20u;
		*p_eax = eax;
		return;
	}
	vcFileReadU32(esi, g_esp + 4u);
	eax = MEM32(g_esp + 4u);
	if ((int32_t)eax >= 0)
	{
		*p_edx = MEM32(esi + 0x20u);
		eax = MEM32(*p_edx + eax * 4u);
		g_esp = g_esp + 0x20u;
		*p_eax = eax;
		return;
	}
	vcFileReadU32(esi, g_esp + 8u);
	vcFileReadU32(esi, g_esp + 0xCu);
	vcFileReadU32(esi, g_esp + 0x1Cu);
	eax = vcFileTell(esi);
	vcFileSeek(esi, (eax + 3u) & ~3u);
	vcFileReadU32(esi, g_esp + 0x10u);
	vcFileReadU32(esi, g_esp + 0x14u);
	vcFileReadU32(esi, g_esp + 0x18u);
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
			eax = x86_icall(eax, 0x0001DDA7u, 0x0001DDA9u, 4, esi, ebx, edi, ecx);
			edi = eax;
			if (edi == 0u)
				edi = 0u;
			vcFileSeek(esi, MEM32(g_esp + 0x18u));
			*p_edx = g_edx;
			eax = edi;
			g_esp = g_esp + 0x20u;
			*p_eax = eax;
			return;
		}
	}
	edi = 0u;
	vcFileSeek(esi, MEM32(g_esp + 0x18u));
	*p_edx = g_edx;
	eax = edi;
	g_esp = g_esp + 0x20u;
	*p_eax = eax;
}

/* Has an object's type collect what it refers to that has to be saved, unless it is being collected
   already (its flag 4 meanwhile). Hands back what that hands back; 0 with no object. */
uint32_t GameObjectCollect(uint32_t object_handle, uint32_t list)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	eax = object_handle;
	ebx = 0u;
	if (eax == 0u)
		return eax;
	edi = MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u);
	esi = (MEM32(edi) + 0x1Cu) * (eax & 0x7FFu) + MEM32(edi + 0x24u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
			eax = x86_icall(eax, 0x0001DE4Du, 0x0001DE4Fu, 2, MEM32(esi), saved_list);
			ebx = eax;
		}
		MEM32(esi + 0x10u) = MEM32(esi + 0x10u) & ~4u;
		return ebx;
	}
	return 0u;
}

/* Sends an object the destroyed message (0xFFFA) with a flag its state machine may clear to stay alive;
   unless it does, or when forced (then in no state first), its handle's serial is cleared and
   GameObjectsUpdate frees its entry. */
void GameObjectEntryDestroy(uint32_t esi, uint32_t forced, uint32_t type_record, uint32_t entry, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;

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
		GameObjectDeliver(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored, &ignored_2, p_edx);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, ignored = 0;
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
		MEM32(ebp + 0x28u) = MEM32(ebp + 0x28u) + 1u;
		stack_200000 = 0xFFFFu;
		GameObjectTypeUse(eax, ecx);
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
			GameObjectSendMessage(0xFFFFu, eax, ebx, esi, edx, 0u, &ignored, &ecx, &edx, &esi);
			eax = ebx;
			*p_eax = eax;
			*p_ecx = ecx;
			*p_edx = edx;
			return;
		}
		edi_2 = saved_start_data_size;
		GameObjectSendMessage(0xFFFFu, eax, ebx, esi, edi_2, 0u, &ignored, &ecx, &edx, &esi);
		GameObjectSendMessage(0xFFF9u, 0u, ebx, esi, edi_2, 0u, &ignored, &ecx, &edx, &esi);
		eax = ebx;
		*p_eax = eax;
		*p_ecx = ecx;
		*p_edx = edx;
		return;
	}
	ecx = saved_start_data_size;
	GameObjectSendMessage(0xFFF9u, eax, ebx, esi, ecx, 0u, &ignored, &ecx, &edx, &esi);
	eax = ebx;
	*p_eax = eax;
	*p_ecx = ecx;
	*p_edx = edx;
}

/* Destroys an object, unless its state machine keeps it alive (GameObjectEntryDestroy, not forced). */
void GameObjectDestroy(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0, edx = 0, esi = 0;

	edx = handle;
	if (edx != 0u)
	{
		eax = MEM32(GameObjectFamilies(((int32_t)edx >> 18) & 0x1Fu) + (((int32_t)edx >> 11) & 0x7Fu) * 4u + 0x10u);
		esi = edx & 0x7FFu;
		*p_ecx = (MEM32(eax) + 0x1Cu) * esi + MEM32(eax + 0x24u);
		GameObjectEntryDestroy(esi, 0u, eax, *p_ecx, p_eax, p_ecx, &edx);
	}
	*p_edx = edx;
}

/* Sends an object's entry the freed message (0xFFFE), in no state, and lets go of the use of its type
   the entry held: the family's and the type's shutdown at their last. */
uint32_t GameObjectEntryDestruct(uint32_t ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0;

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
		MEM32(g_esp + 0xCu) = edx;
		MEM16(g_esp + 0x10u) = ebx;
		MEM32(g_esp) = 0xFFFEu;
		MEM32(g_esp + 4u) = ebx;
		MEM32(g_esp + 8u) = ebp;
		x86_icall(eax, 0x0001E38Au, 0x0001E38Cu, 6, ecx, ecx + 0x1Cu, 0x7FFFu, g_esp, ebx, edx);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ptr = 0;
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0;
	uint32_t saved_file = 0;

	saved_file = file;
	ecx = data;
	edx = type;
	eax = family;
	GameObjectCreate(eax, edx, ecx, size, &eax, &ignored, &edx);
	esi = eax;
	if (esi != 0u)
		vcFileAddObject(saved_file, esi);
	return esi;
}

/* At a level's end: drops every timed event, releases all the AIs and destroys the nodes of the movement
   pattern figures. */
void LevelAIShutdown(uint32_t *p_eax, uint32_t *p_edi)
{
	*p_edi = TimedEventsDeactivateAll(*p_edi);
	EntityAIPoolReleaseAll(EntityAIs_VA);
	*p_eax = MovementPatternFigureNodesDestroy();
}

/* A screen's first draw pass, before the 3D scene: tells each of its visible elements to draw (message
   0x2EE0). */
void ScreenDrawElementsUnderScene(uint32_t ebx, uint32_t object_handle, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
			eax = ScreenElementIsVisible(MEM32(g_esp));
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
				GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &eax, &ignored, &ignored_2, &esi_2);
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
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
			eax = ScreenElementIsVisible(MEM32(g_esp));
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
				GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &eax, &ignored, &ignored_2, &esi_2);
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_position = 0, saved_matrix = 0;

	saved_matrix = matrix;
	saved_position = position;
	eax = PlayerView_player(object);
	ecx = GameObjectLastHandle;
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		esi = GameObjectLastObject;
	}
	else
	{
		esi = GameObjectLastObject;
		eax = esi;
	}
	if (Player_entity(eax) == ecx)
	{
		eax = esi;
		if (eax != 0u)
			SceneObjectGetAttachedTransform(MEM32(eax + 0x194u), PlayerView_gun_text_slot(object), saved_matrix, saved_position, &ignored_3, &ignored);
		return;
	}
	edx = PlayerView_player(object);
	if (edx != ecx)
		GameObjectFromHandle(edx, &eax, &ignored, &ignored_2);
	else
		eax = esi;
	GameObjectFromHandle(Player_entity(eax), &eax, &ignored, &ignored_2);
	if (eax != 0u)
		SceneObjectGetAttachedTransform(MEM32(eax + 0x194u), PlayerView_gun_text_slot(object), saved_matrix, saved_position, &ignored_3, &ignored);
}

/* Works out how the chase camera swings toward the unit's locked target. */
void CameraSwingTowardTarget(uint32_t eax, uint32_t direction)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_direction = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0xA4u;
	saved_direction = direction;
	eax_2 = MEM32(eax + 8u);
	ebp = direction;
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	eax_2 = MEM32(edi + 0x44u);
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	ObjectGetTargetHandle(MEM32(edi + 0x44u), esi, &eax_2, &ignored);
	if (eax_2 != 0u)
	{
		eax_2 = ObjectHandleGetPosition(eax_2, g_esp + 0x1Cu);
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
		VectorNormalize(ecx, g_esp + 0x10u, &ignored_3, &ebx, &ebp, &ignored64);
		OrthonormalBasisBuildFromDirection(g_esp + 0x5Cu, ebp, &ignored_3, &ignored, &ebp);
		Matrix3x3MultiplyVectorTransposed(g_esp + 0x28u, g_esp + 0x5Cu, g_esp + 0x10u, &ignored_3, &ignored);
		MatrixGetPitchHeading(g_esp + 0x28u, g_esp + 4u, g_esp);
		edx = MEM32(esi);
		f0 = CameraSwingForAngle(MEM32(MEM32(edx + 0xD8u)), MEM32(MEM32(edx + 0xDCu)), MEM32(g_esp + 4u));
		MEMF(g_esp + 4u) = (float)f0;
		f0 = CameraSwingForAngle(MEM32(MEM32(edx + 0xE0u)), MEM32(MEM32(edx + 0xE4u)), MEM32(g_esp));
		MEMF(g_esp) = (float)f0;
		MEM32(g_esp + 0xCu) = g_esp + 0x10u;
		ebx = MEM32(g_esp + 0xCu);
		ecx = saved_direction;
		t2 = x87_round(FLOAT_AT(ebx + 8u) * FLOAT_AT(ecx + 8u));
		MEMF(g_esp + 8u) = (float)x87_round(t2 + x87_round(x87_round(FLOAT_AT(ebx + 4u) * FLOAT_AT(ecx + 4u)) + x87_round(FLOAT_AT(ebx) * FLOAT_AT(ecx))));
		if (FLOAT_AT(g_esp + 8u) < 0.0f)
			MEM32(g_esp) = 0u;
		MatrixSetEulerAngles(g_esp + 0x80u, MEM32(g_esp + 4u), MEM32(g_esp), 0u);
		Matrix3x3Multiply(g_esp + 0x38u, g_esp + 0x5Cu, g_esp + 0x80u);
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack_1C = 0, saved_edi = 0, saved_position = 0, saved_matrix = 0, saved_view = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x18u;
	saved_view = view;
	saved_matrix = matrix;
	saved_position = position;
	esi = saved_view;
	eax = MEM32(esi + 8u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	eax = MEM32(eax + 0x44u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
		ebp = CameraBuildLookAt(ebp, MEM32(esi), edx, edi, g_esp + 0xCu);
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
			SceneHitTreeRaycast(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &eax, &ecx);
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
			VectorScaleAdd(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored_3, &ignored);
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
			VectorScaleAdd(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), &ignored_3, &ignored);
			g_esp = g_esp + 0x10u;
			if (fabs(FLOAT_AT(esi_2 + 0x338u)) > 9e+01)
				MEMF(esi_2 + 0x2ECu) = (float)x87_round(x87_round(6.0 - FLOAT_AT(g_esp + 0x10u)) + FLOAT_AT(esi_2 + 0x2ECu));
		}
		ecx = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		CameraSwingTowardTarget(esi_2, MEM32(g_esp));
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
		MatrixRotateY(MEM32(g_esp), MEM32(g_esp + 4u));
		g_esp = g_esp + 4u;
		eax = g_esp + 0xD4u;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(esi_2 + 0x304u) * 0.017453292f);
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		MatrixRotateX(MEM32(g_esp), MEM32(g_esp + 4u));
		ecx = g_esp + 0x30u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edi_2 = ebp_2 + 0x30u;
		edx = g_esp + 0x58u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		Matrix3x3MultiplyVectorTransposed(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored_3, &ignored);
		eax = g_esp + 0x60u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0xE8u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x44u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		eax = g_esp + 0x48u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x88u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		edx = g_esp + 0x74u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edx;
		Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		eax = g_esp + 0x78u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		ecx = g_esp + 0x58u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = edi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ecx;
		Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
			MatrixRotateY(MEM32(g_esp), MEM32(g_esp + 4u));
			eax = g_esp + 0x54u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			ecx = g_esp + 0x70u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			edx = g_esp + 0x38u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			Matrix3x3MultiplyVector(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
			g_esp = g_esp + 0x14u;
		}
		eax = g_esp + 0x28u;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		CameraUpdateHistoryAndSmoothing(MEM32(g_esp), MEM32(g_esp + 4u));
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
		eax = SceneSweepSphere(MEM32(g_esp), MEM32(g_esp + 4u));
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
		OrthonormalBasisBuildFromDirection(MEM32(g_esp), MEM32(g_esp + 4u), &ignored_3, &ignored, &ebp_2);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_4C = 0, stack = 0, stack_54 = 0, saved_position = 0;
	double f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	g_esp = g_esp - 0x48u;
	saved_position = position;
	eax = MEM32(edi + 8u);
	ecx = GameObjectLastHandle;
	ebp = matrix;
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
			GameObjectFromHandle(edx, &eax, &ignored, &ignored_2);
		else
			eax = esi;
		GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
	}
	else
		eax = esi;
	MEM32(g_esp + 0x18u) = 0u;
	MEM32(g_esp + 0x1Cu) = 0x3F800000u;
	MEM32(g_esp + 0x20u) = 0u;
	if (eax != 0u && MEM32(eax + 0xA4u) == 0u)
	{
		SceneObjectGetAttachedTransform(MEM32(eax + 0x194u), MEM32(edi + 0x2FCu), g_esp + 0x24u, saved_position, &ignored_3, &ignored);
		f0 = MatrixGetForwardHeading(g_esp + 0x24u);
		stack_54 = float_to_bits((float)f0);
		MatrixSetEulerAngles(g_esp + 0x24u, stack_54, MEM32(edi + 0x2F8u), 0u);
		ecx = MEM32(g_esp + 0x2Cu);
		edx = MEM32(g_esp + 0x38u);
		MEM32(g_esp + 8u) = MEM32(g_esp + 0x44u);
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 4u) = edx;
		VectorListAddAverage(edi, g_esp);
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
		ebp = CameraBuildLookAt(ebp, MEM32(edi), edx, g_esp + 0xCu, g_esp + 0x18u);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, saved_ebx = 0, saved_position = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0;

	g_esp = g_esp - 0x84u;
	saved_position = position;
	eax = PlayerView_player(player_view);
	ecx = GameObjectLastHandle;
	ebp = matrix;
	if (eax != ecx)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		eax = edi;
	}
	if (Player_entity(eax) != ecx)
	{
		eax = PlayerView_player(player_view);
		if (eax != ecx)
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		else
			eax = edi;
		GameObjectFromHandle(Player_entity(eax), &eax, &ignored, &ignored_2);
		edi = eax;
	}
	if (edi == 0u)
	{
		g_esp = g_esp + 0x84u;
		*p_player_view = player_view;
		return;
	}
	CameraUpdateView(player_view, g_esp + 0x60u, g_esp + 0x30u, p_ebx, &ebp, &player_view, &edi);
	ecx = MEM32(g_esp + 0x74u);
	edx = MEM32(g_esp + 0x80u);
	MEM32(g_esp) = MEM32(g_esp + 0x68u);
	eax = MEM32(player_view + 0x340u);
	MEM32(g_esp + 4u) = ecx;
	MEM32(g_esp + 8u) = edx;
	if (eax == 0u)
	{
		OrthonormalBasisBuildFromDirection(ebp, g_esp, &ignored_3, &ignored, &ebp);
		g_esp = g_esp + 0x84u;
		*p_player_view = player_view;
		return;
	}
	saved_ebx = *p_ebx;
	SceneObjectGetAttachedTransform(MEM32(edi + 0x194u), MEM32(player_view + 0x2FCu), g_esp + 0x3Cu, g_esp + 0x18u, &ignored_3, &ignored);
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
	VectorNormalize(ecx, g_esp + 0x24u, &ignored_3, &ebx, &ebp, &ignored64);
	OrthonormalBasisBuildFromDirection(ebp, g_esp + 0x24u, &ignored_3, &ignored, &ebp);
	*p_ebx = saved_ebx;
	g_esp = g_esp + 0x84u;
	*p_player_view = player_view;
}

/* Gives a confirm dialog its message and makes the box and what is in it tall enough for it. */
void GameObjectSetTextAndLayout(uint32_t screen, uint32_t text)
{
	uint8_t edx = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_eax = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	stack = screen;
	stack_1FFFFC = text;
	eax = stack;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = stack_1FFFFC;
	ConfirmDialogScreen_text(esi) = eax;
	if (eax == 0u)
	{
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (uint32_t)ConfirmDialogScreen_box_rect(esi)[2] - ConfirmDialogScreen_box_rect(esi)[0] - 0x20u;
	edi = ConfirmDialogScreen_box_rect(esi)[3];
	ebp = edi - ConfirmDialogScreen_box_rect(esi)[1];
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
		if ((uint32_t)ConfirmDialogScreen_style(esi) != 4u)
		{
			vcRectSet(esi + 0x140u, ConfirmDialogScreen_box_rect(esi)[0] + 0x10u, ConfirmDialogScreen_box_rect(esi)[1] + 0x10u, ConfirmDialogScreen_box_rect(esi)[2] - 0x10u, ConfirmDialogScreen_box_rect(esi)[3] - 0x28u);
			g_esp = g_esp + 0xCu;
			return;
		}
		vcRectSet(esi + 0x140u, ConfirmDialogScreen_box_rect(esi)[0] + 0x10u, ConfirmDialogScreen_box_rect(esi)[1] + 0x10u, ConfirmDialogScreen_box_rect(esi)[2] - 0x10u, ConfirmDialogScreen_box_rect(esi)[3] - 0x10u);
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (eax - ecx) << 4;
	saved_eax = eax;
	stack_1FFFFC = eax + ebp;
	eax = ConfirmDialogScreen_box_rect(esi)[1];
	stack_1FFFFC = float_to_bits((float)(double)(int32_t)stack_1FFFFC);
	stack = ((int32_t)(edi - eax) >> 1) + eax;
	stack = float_to_bits((float)(double)(int32_t)stack);
	ScreenElementSetHeight(ConfirmDialogScreen_box(esi), stack_1FFFFC);
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.5);
	ConfirmDialogScreen_box_rect(esi)[3] = x87_ftol(x87_round(x87_float(stack) + f0));
	eax = x87_ftol(x87_round(x87_float(stack) - f0));
	f0 = (double)(int32_t)ConfirmDialogScreen_box_rect(esi)[0];
	stack_1FFFFC = eax;
	ConfirmDialogScreen_box_rect(esi)[1] = eax;
	eax = ConfirmDialogScreen_box(esi);
	MEMF(g_esp) = (float)f0;
	MEM32(g_esp + 4u) = 0u;
	MEMF(g_esp + 8u) = (float)(double)(int32_t)stack_1FFFFC;
	ScreenElementSetPosition(eax, g_esp);
	eax = ConfirmDialogScreen_confirm_prompt(esi);
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
		{
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		MEM32(edi + 8u) = MEM32(edi + 8u) + x87_ftol(x87_round((double)(int32_t)saved_eax * 0.5));
	}
	eax = ConfirmDialogScreen_back_prompt(esi);
	if (eax == 0u)
	{
		if ((uint32_t)ConfirmDialogScreen_style(esi) != 4u)
		{
			vcRectSet(esi + 0x140u, ConfirmDialogScreen_box_rect(esi)[0] + 0x10u, ConfirmDialogScreen_box_rect(esi)[1] + 0x10u, ConfirmDialogScreen_box_rect(esi)[2] - 0x10u, ConfirmDialogScreen_box_rect(esi)[3] - 0x28u);
			g_esp = g_esp + 0xCu;
			return;
		}
		vcRectSet(esi + 0x140u, ConfirmDialogScreen_box_rect(esi)[0] + 0x10u, ConfirmDialogScreen_box_rect(esi)[1] + 0x10u, ConfirmDialogScreen_box_rect(esi)[2] - 0x10u, ConfirmDialogScreen_box_rect(esi)[3] - 0x10u);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	MEM32(edi + 8u) = MEM32(edi + 8u) + x87_ftol(x87_round((double)(int32_t)saved_eax * 0.5));
	if ((uint32_t)ConfirmDialogScreen_style(esi) != 4u)
	{
		vcRectSet(esi + 0x140u, ConfirmDialogScreen_box_rect(esi)[0] + 0x10u, ConfirmDialogScreen_box_rect(esi)[1] + 0x10u, ConfirmDialogScreen_box_rect(esi)[2] - 0x10u, ConfirmDialogScreen_box_rect(esi)[3] - 0x28u);
		g_esp = g_esp + 0xCu;
		return;
	}
	vcRectSet(esi + 0x140u, ConfirmDialogScreen_box_rect(esi)[0] + 0x10u, ConfirmDialogScreen_box_rect(esi)[1] + 0x10u, ConfirmDialogScreen_box_rect(esi)[2] - 0x10u, ConfirmDialogScreen_box_rect(esi)[3] - 0x10u);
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	ecx = player;
	eax = MEM32(ecx + 0x48u);
	g_esp = g_esp - 0x30u;
	if (eax == 5u || eax == 0xAu || eax == 9u)
	{
		esi = ecx + 0x50u;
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
			GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
			MEM32(esi + 0x348u) = edi;
		}
		edx = MEM32(esi);
		MEM32(esi + 4u) = edi;
		MEM32(esi + 0xCu) = edi;
		MEM32(esi + 0x10u) = edi;
		MEM32(esi + 0x14u) = edi;
		MEM32(esi + 0x2F8u) = edi;
		CameraSetProjection(edx, LevelNearPlane_BITS, LevelFarPlane_BITS, 0x42820000u, &ignored, p_ebp);
		CameraUpdateView(esi, g_esp + 0xCu, g_esp, p_ebx, p_ebp, &esi, &edi);
		CameraBuildViewProjectionMatrices(MEM32(esi), g_esp + 0xCu, g_esp);
		vcSoundSetListener(g_esp + 0xCu, g_esp, edi, &eax, p_edx);
	}
	g_esp = g_esp + 0x30u;
	*p_eax = eax;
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

/* Whether an object lies in the cone ahead of an entity that its view_angle opens, whatever the
   distance. */
void EntityViewConeContains(uint32_t entity, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_1FFFF8 = 0, saved_entity = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_entity = entity;
	stack_1FFFF8 = target_handle;
	eax = stack_1FFFF8;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x18u;
		*p_eax = eax;
		return;
	}
	esi = saved_entity;
	stack_24 = esi + 8u;
	stack = eax + 8u;
	stack_1FFFF8 = g_esp + 0xCu;
	ebx = stack;
	ecx = stack_24;
	eax = stack_1FFFF8;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	VectorNormalize(ecx, g_esp + 0xCu, &ignored_3, &ebx, p_ebp, &ignored64);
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
	uint32_t eax = 0, ecx = 0;

	eax = object;
	if (eax != 0u)
	{
		ecx = out;
		Vector3_x_BITS(ecx) = Entity_position_BITS(eax)[0];
		Vector3_y_BITS(ecx) = Entity_position_BITS(eax)[1];
		Vector3_z_BITS(ecx) = Entity_position_BITS(eax)[2];
	}
}

/* Copies an entity's orientation matrix. */
void EntityCopyOrientation(uint32_t object, uint32_t out)
{
	uint32_t eax = 0, ecx = 0;

	eax = object;
	if (eax != 0u)
	{
		ecx = out;
		Matrix3x3_xx_BITS(ecx) = Entity_orientation_BITS(eax)[0];
		Matrix3x3_xy_BITS(ecx) = Entity_orientation_BITS(eax)[1];
		Matrix3x3_xz_BITS(ecx) = Entity_orientation_BITS(eax)[2];
		Matrix3x3_yx_BITS(ecx) = Entity_orientation_BITS(eax)[3];
		Matrix3x3_yy_BITS(ecx) = Entity_orientation_BITS(eax)[4];
		Matrix3x3_yz_BITS(ecx) = Entity_orientation_BITS(eax)[5];
		Matrix3x3_zx_BITS(ecx) = Entity_orientation_BITS(eax)[6];
		Matrix3x3_zy_BITS(ecx) = Entity_orientation_BITS(eax)[7];
		Matrix3x3_zz_BITS(ecx) = Entity_orientation_BITS(eax)[8];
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
	uint32_t eax = 0;

	eax = object;
	if (eax != 0u)
	{
		ecx = out;
		Vector3_x_BITS(ecx) = Entity_velocity_BITS(eax)[0];
		Vector3_y_BITS(ecx) = Entity_velocity_BITS(eax)[1];
		eax = Entity_velocity_BITS(eax)[2];
		Vector3_z_BITS(ecx) = eax;
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Reads the two low bits of an object's word at +0x10: 1, 2 or 0. Its one caller, the pickup reticles,
   gives it a player's entity, whose word there is the z of its position. */
uint32_t GameObjectGetFlagState(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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

/* Sends an object the message 0x3F1 with one word, the mode to be in (the VF1SX fighter answers it with
   VF1SXFighterSetMode); AIInitialize sends its owner the mode the AI's theme gives. */
uint32_t GameObjectSendSetMode(uint32_t esi, uint32_t object_handle, uint32_t mode)
{
	uint32_t eax = 0, ecx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
		GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &ignored_3, &ignored, &ignored_2, &esi_2);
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
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
		return 0u;
	ScreenClearViewport(Screen_camera(esi), 1u, 0xFF000000u, 1u, 0x3F800000u, &ignored_3, &ignored_2);
	ScreenFrameUpdate(Screen_camera(esi));
	ScreenUpdate(Screen_camera(esi), &ignored_3, &ignored);
	LightingRenderStatesReset(Screen_camera(esi), &ignored_3, &ignored, &ebx, &ebp, &esi, &edi);
	GameObjectSendMessage(0x32CAu, 0u, edi, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	GameObjectSendMessage(0x32CBu, 0u, edi, 0u, 0u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow(&ignored_3, &ignored_2);
	SoundUpdate(&ignored_3, &ignored_2);
	return 1u;
}

/* Whether A or Start has been pressed on the chapter's loading screen. */
uint32_t ChapterLoadingScreenIsConfirmed(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return MEM32(eax + 0x194u);
	}
	return MEM32(GameObjectLastObject + 0x194u);
}

/* Shows or hides one of the Veritechs the menu level displays, by its number in VeritechEntityNames,
   with its collision and its armour pack. */
void MenuVeritechSetVisible(uint32_t selected, uint32_t index, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	eax = NodeFindByName(VeritechEntityNames(index));
	esi = eax;
	if (esi != 0u)
	{
		*p_ebp = NodeSetVisible(*p_ebp, esi, selected);
		NodeSetCollidable(esi, selected, &eax, p_ebp);
		if (index != 5u)
		{
			PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
			t1 = ((int32_t)eax >> 11) & 0x7Fu;
			eax = t1;
			if (t1 != 0u && ((int32_t)eax <= 0x19 || (int32_t)eax > 0x1D))
			{
				*p_eax = eax;
				return;
			}
			PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
			if (eax != GameObjectLastHandle)
			{
				PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t ebx = 0, edi = 0, esi = 0, ignored = 0;
	uint32_t saved_sender_handle = 0;

	saved_sender_handle = sender_handle;
	ebx = object_handle;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, p_eax, &ignored, p_edx);
		esi = *p_eax;
	}
	else
		esi = GameObjectLastObject;
	GameObjectSendMessage(0x2AF9u, saved_sender_handle, ebx, 0u, 0u, 0u, p_eax, &ignored, p_edx, &esi);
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
				GameObjectFromHandle(esi, p_eax, &ignored, p_edx);
				edi = *p_eax;
			}
			else
				edi = GameObjectLastObject;
			NodeSendMovedToSubtree(ebx, esi, p_eax, p_edx);
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
}

/* Draws, for a node, an arrow out of the front face of a box: which way it faces. */
uint32_t NodeDrawFacingArrow(uint32_t object_handle, uint32_t bounds, uint32_t color)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_color = 0, stack_1FFFF8 = 0, stack = 0;
	double f0 = 0, f1 = 0, t1 = 0;

	g_esp = g_esp - 0x24u;
	stack = object_handle;
	stack_1FFFF8 = bounds;
	saved_color = color;
	eax = stack;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	esi = stack_1FFFF8;
	ecx = MEM32(esi + 0x14u);
	ebp = saved_color;
	edi = eax + 0x7Cu;
	MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(esi + 0xCu) - FLOAT_AT(esi));
	ebx = eax + 0x88u;
	MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(esi + 0x10u) - FLOAT_AT(esi + 4u));
	f0 = x87_round(FLOAT_AT(esi + 0x14u) - FLOAT_AT(esi + 8u));
	MEM32(g_esp + 0x14u) = ecx;
	MEMF(g_esp + 0x20u) = (float)f0;
	f0 = x87_round(FLOAT_AT(g_esp + 0x18u) * 0.5);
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
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &ignored_3, &ignored, &ebp);
	eax = MEM32(esi + 0x14u);
	MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(g_esp + 0x18u) + FLOAT_AT(esi));
	f0 = x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 0x10u) = (float)f0;
	MEMF(g_esp) = (float)x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	MEMF(g_esp + 4u) = (float)f0;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	eax = MEM32(esi + 0x14u);
	MEM32(g_esp + 0xCu) = MEM32(esi);
	MEMF(g_esp + 0x10u) = (float)f0;
	MEMF(g_esp) = (float)x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 4u) = (float)f0;
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &ignored_3, &ignored, &ebp);
	eax = MEM32(esi + 0x14u);
	f0 = x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	edx = MEM32(esi);
	MEMF(g_esp + 0x10u) = (float)f0;
	f1 = x87_round(FLOAT_AT(g_esp + 0x18u) + FLOAT_AT(esi));
	MEM32(g_esp + 0xCu) = edx;
	MEMF(g_esp) = (float)f1;
	MEM32(g_esp + 0x14u) = eax;
	MEM32(g_esp + 8u) = eax;
	MEMF(g_esp + 4u) = (float)f0;
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	eax = MEM32(esi + 0x14u);
	MEMF(g_esp + 0xCu) = (float)f0;
	f1 = x87_round(FLOAT_AT(g_esp + 0x1Cu) + FLOAT_AT(esi + 4u));
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 0x10u) = (float)f1;
	MEMF(g_esp) = (float)f0;
	MEMF(g_esp + 4u) = (float)x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	eax = MEM32(esi + 0x14u);
	MEM32(g_esp + 0x10u) = MEM32(esi + 4u);
	MEM32(g_esp + 0x14u) = eax;
	MEMF(g_esp + 0xCu) = (float)f0;
	MEMF(g_esp) = (float)f0;
	MEMF(g_esp + 4u) = (float)x87_round(x87_float(stack) + FLOAT_AT(esi + 4u));
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + FLOAT_AT(esi + 0x14u));
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &ignored_3, &ignored, &ebp);
	f0 = x87_round(x87_float(stack_1FFFF8) + FLOAT_AT(esi));
	eax = MEM32(esi + 0x14u);
	edx = MEM32(esi + 4u);
	MEMF(g_esp + 0xCu) = (float)f0;
	MEMF(g_esp) = (float)f0;
	f0 = x87_round(FLOAT_AT(g_esp + 0x1Cu) + FLOAT_AT(esi + 4u));
	MEM32(g_esp + 0x10u) = edx;
	MEMF(g_esp + 4u) = (float)f0;
	MEM32(g_esp + 0x14u) = eax;
	MEM32(g_esp + 8u) = eax;
	LineVerticesDrawTransformed(g_esp + 0xCu, g_esp, ebp, ebx, edi, &eax, &ignored, &ebp);
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Draws a red box at a place, its size the factor given times the draw message's marker size. */
void IndexedLineListDrawScaled(uint32_t object, uint32_t box, uint32_t color, uint32_t percent, uint32_t *p_ecx, uint32_t *p_ebp)
{
	uint32_t ignored = 0, rotation = 0, translation = 0;
	double f0 = 0, f1 = 0;

	translation = color;
	f0 = x87_round(x87_round(x87_float(percent) * FLOAT_AT(object + 0x10u)) * 0.01f);
	rotation = box;
	g_esp = g_esp - 0x18u;
	f1 = -f0;
	MEMF(g_esp) = (float)f1;
	MEMF(g_esp + 4u) = (float)f1;
	MEMF(g_esp + 8u) = (float)f1;
	MEMF(g_esp + 0xCu) = (float)f0;
	MEMF(g_esp + 0x10u) = (float)f0;
	MEMF(g_esp + 0x14u) = (float)f0;
	IndexedLineListDrawTransformed(g_esp, 0xFFFF0000u, rotation, translation, &ignored, p_ecx, p_ebp);
	g_esp = g_esp + 0x18u;
}

/* Passes a node's draw (message 11000) on to each of its children. */
void GameObjectSendMessageToChildren(uint32_t object_handle, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	ebx = object_handle;
	if (ebx != GameObjectLastHandle)
		GameObjectFromHandle(ebx, p_eax, p_ecx, &ignored);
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
				GameObjectFromHandle(esi, p_eax, p_ecx, &ignored);
				edi = *p_eax;
			}
			else
				edi = GameObjectLastObject;
			GameObjectSendMessage(0x2AF8u, ebx, esi, ebp, 0x14u, 0u, p_eax, p_ecx, &ignored, &esi);
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
}

/* A node's name (the object starts with it), for the labels and for what copies it. */
uint32_t NodeGetName(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return eax;
	}
	return GameObjectLastObject;
}

/* A node's name and its handle's index as a text, for the actions' status lines; 0 with no node. */
void NodeFormatNameAndIndex(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, esi = 0, ignored = 0;

	esi = object_handle;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, p_edx);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	g_edx = *p_edx;
	x86_call(vcFormat_entry, 0x000382B4u, 3, HandleTextFormat_VA, eax, esi & 0x7FFu);
	eax = g_eax;
	*p_edx = g_edx;
	*p_eax = eax;
}

/* Gives a node a name (Node.name, 64 characters). */
uint32_t NodeSetName(uint32_t edx, uint32_t object_handle, uint32_t text)
{
	uint32_t eax = 0, ignored = 0;
	uint32_t saved_text = 0;

	saved_text = text;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &edx);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		g_edx = edx;
		x86_call(crt_strncpy, 0x000382EDu, 3, eax, saved_text, 0x40u);
		edx = g_edx;
	}
	return edx;
}

/* Sets and clears bits of a node's flags. */
void NodeChangeFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_clear_flags = 0, saved_set_flags = 0;

	saved_set_flags = set_flags;
	saved_clear_flags = clear_flags;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx == 0u)
		return;
	MEM32(ecx + 0x40u) = (MEM32(ecx + 0x40u) | saved_set_flags) & ~saved_clear_flags;
}

/* Tells an object to be on, off or the other (message 0x2AFA with the state given). */
void GameObjectSendSetOrToggleState(uint32_t object_handle, uint32_t state, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;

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
	GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, p_eax, &ignored, &ignored_2, p_esi);
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0xCu;
}

/* Hands back a node's rotation_angles and position. */
void NodeGetPlacement(uint32_t object_handle, uint32_t angles, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_position = 0, saved_angles = 0;

	saved_angles = angles;
	saved_position = position;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = saved_angles;
		Vector3_x_BITS(ecx) = Node_rotation_angles_BITS(eax)[0];
		Vector3_y_BITS(ecx) = Node_rotation_angles_BITS(eax)[1];
		Vector3_z_BITS(ecx) = Node_rotation_angles_BITS(eax)[2];
		ecx = saved_position;
		Vector3_x_BITS(ecx) = Node_position_BITS(eax)[0];
		Vector3_y_BITS(ecx) = Node_position_BITS(eax)[1];
		Vector3_z_BITS(ecx) = Node_position_BITS(eax)[2];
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

/* Writes where what a node stands for is: a stand-in's, model's or scene object's transform, or a spawn
   group's point; LevelBoundsMax when it has no place. */
void NodeGetObjectPosition(uint32_t object_handle, uint32_t position, uint32_t point)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, saved_point = 0, saved_position = 0;
	uint32_t jump_target = 0;

	g_esp = g_esp - 0x30u;
	saved_position = position;
	saved_point = point;
	ebx = object_handle;
	if (ebx != GameObjectLastHandle)
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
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
	eax = (((int32_t)ebx >> 11) & 0x7Fu) - 1u;
	if (eax > 0xEu)
	{
		g_esp = g_esp + 0x30u;
		return;
	}
	jump_target = MEM32(MEM8(eax + 0x38588u) * 4u + 0x38578u);
	switch (jump_target)
	{
	case 0x038474u:
		PlayerStandInEntityNodeGetObject(ebx, &eax, &ignored);
		edi = eax;
		if (edi != GameObjectLastHandle)
			GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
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
		GameObjectSendMessage(0xF003u, 0u, stack_48, stack_44, stack, 0u, &eax, &ignored, &ignored_2, &esi);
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
		MEM32(g_esp + 0x24u) = ecx;
		MEM32(g_esp + 0x28u) = edx;
		MEM32(g_esp + 0x2Cu) = eax;
		GameObjectSendMessage(0xF003u, 0u, ebx, g_esp, 0x30u, 0u, &eax, &ignored, &ignored_2, &esi);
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
		stack_48 = ebx;
		GameObjectSendMessage(0xF003u, 0u, stack_48, stack_44, stack, 0u, &eax, &ignored, &ignored_2, &esi);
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
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
		return eax;
	for (;;)
	{
		eax = MEM32(esi + 0xBCu);
		if (eax == 0u)
			break;
		GameObjectDestroy(eax, &ignored_3, &ignored, &ignored_2);
	}
	return eax;
}

/* Hangs a node under another, after its last child. */
uint32_t GameObjectAttachChild(uint32_t edx, uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, ignored = 0;
	uint32_t saved_child_handle = 0, saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	saved_child_handle = child_handle;
	eax = parent_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &edx);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	ebp = saved_child_handle;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &edx);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = MEM32(ebx + 0xBCu);
	eax = 0u;
	if (edi == 0u)
	{
		MEM32(ebx + 0xBCu) = ebp;
		Node_previous_sibling(esi) = eax;
		Node_next_sibling(esi) = eax;
		Node_parent(esi) = saved_parent_handle;
		return edx;
	}
	if (edi == ebp)
	{
		edx_2 = saved_parent_handle;
		Node_parent(esi) = edx_2;
		return edx_2;
	}
	for (;;)
	{
		if (edi != GameObjectLastHandle)
			GameObjectFromHandle(edi, &eax, &ignored, &edx);
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 0xC0u);
		if (ecx == 0u)
			break;
		edi = ecx;
	}
	MEM32(eax + 0xC0u) = ebp;
	Node_previous_sibling(esi) = edi;
	Node_next_sibling(esi) = 0u;
	Node_parent(esi) = saved_parent_handle;
	return edx;
}

/* The node itself or its nearest ancestor of a node type; 0 for none. */
void NodeFindSelfOrAncestorOfType(uint32_t object_handle, uint32_t type, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = object_handle;
	edi = type;
	do
	{
		if (esi != GameObjectLastHandle)
			GameObjectFromHandle(esi, p_eax, &ignored, &ignored_2);
		else
			*p_eax = GameObjectLastObject;
		if ((((int32_t)esi >> 11) & 0x7Fu) == edi)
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, saved_name = 0;

	saved_name = name;
	eax = GameObjectFamilies(11);
	stack = 0u;
	if ((int32_t)MEM32(eax + 0x20Cu) <= 0)
		return 0u;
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
							GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
						else
							eax = GameObjectLastObject;
						eax = x86_call(crt_stricmp, 0x000388DFu, 2, saved_name, eax);
						if (eax == 0u)
							return esi;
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
			return 0u;
	}
}

/* What a node puts in the world, asked with message 0xF006; 0 when it does not answer. */
void NodeGetSceneObject(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_esi)
{
	uint32_t ecx = *p_ecx;
	uint32_t carry = 0;
	uint32_t eax = 0, ecx_2 = 0, ignored = 0, ignored_2 = 0, receiver = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	receiver = object_handle;
	MEM32(g_esp) = 0u;
	GameObjectSendMessage(0xF006u, 0u, receiver, g_esp, 4u, MEM32(g_esp), &eax, &ignored, &ignored_2, p_esi);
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
	uint32_t eax = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_ebp = 0, saved_visible = 0, stack = 0;
	uint32_t jump_target = 0;

	stack = root_handle;
	saved_visible = visible;
	esi = stack;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
			ModelNodeSetVisible(esi, edi);
			break;
		case 0x0389BBu:
			NodeGetSceneObject(esi, &eax, &ecx, &esi);
			ebx = eax;
			if (ebx != 0u)
			{
				ecx = edi;
				carry = ecx != 0u;
				ecx = 0u - ecx;
				zero = edi == 0u;
				vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
			}
			break;
		case 0x0389E9u:
			break;
		case 0x038A17u:
			PlayerStandInEntityNodeGetObject(esi, &eax, &ecx);
			ebp_2 = ((int32_t)eax >> 18) & 0x1Fu;
			NodeGetSceneObject(esi, &eax, &ecx, &esi);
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
						vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
					}
				}
				else
				{
					PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
					ObjectHandleIsAlive(eax, &eax, &ignored, &ignored_2);
					if (eax != 0u)
					{
						if (ebx != 0u)
						{
							ecx = edi;
							carry = ecx != 0u;
							ecx = 0u - ecx;
							zero = edi == 0u;
							vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
						}
					}
				}
			}
			else
			{
				PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
				if ((eax & 0x3F800u) != 0x800u)
				{
					if (ebx != 0u)
					{
						ecx = edi;
						carry = ecx != 0u;
						ecx = 0u - ecx;
						zero = edi == 0u;
						vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
					}
				}
				else
				{
					PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
					if (eax != GameObjectLastHandle)
					{
						PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
						GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
						vcSceneObjectChangeFlags(eax, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
					}
					ebx = MEM32(esi + 0xCCu);
					if (ebx != 0u)
					{
						eax = edi;
						carry = eax != 0u;
						eax = 0u - eax;
						zero = edi == 0u;
						vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (eax - eax - carry) & 0x14u);
						if (ebx != 0u)
						{
							ecx = edi;
							carry = ecx != 0u;
							ecx = 0u - ecx;
							zero = edi == 0u;
							vcSceneObjectChangeFlags(ebx, ((zero == 0u) - 1u) & 0x14u, (ecx - ecx - carry) & 0x14u);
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
			SpawnGroupNodeChangeMembersFlags(esi, ((zero == 0u) - 1u) & 0x14u, (edx - edx - carry) & 0x14u);
			break;
		case 0x038B1Fu:
			CiviliansNodeSetVisible(esi, edi);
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
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			ebx = eax;
		}
		else
			ebx = GameObjectLastObject;
		if (ebx == 0u)
			break;
		ebp = NodeSetVisible(ebp, esi, edi);
		esi = MEM32(ebx + 0xC0u);
	} while (esi != 0u);
	return ebp;
}

/* Turns collision on or off (flag 0x10 of the scene objects) for what a node and its descendants put in
   the world. */
void NodeSetCollidable(uint32_t root_handle, uint32_t collidable, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t zero = 0, carry = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_ebp = 0, saved_collidable = 0, stack = 0;
	uint32_t jump_target = 0;

	stack = root_handle;
	saved_collidable = collidable;
	esi = stack;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
			eax = ModelNodeSetCollidable(esi, ebx);
			break;
		case 0x038BEBu:
			NodeGetSceneObject(esi, &eax, &ecx, &esi);
			ebp = eax;
			if (ebp != 0u)
			{
				edx = ebx;
				carry = edx != 0u;
				edx = 0u - edx;
				zero = ebx == 0u;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, ebp, ((zero == 0u) - 1u) & 0x10u, (edx - edx - carry) & 0x10u);
				eax = g_eax;
			}
			break;
		case 0x038C19u:
			break;
		case 0x038C40u:
			PlayerStandInEntityNodeGetObject(esi, &eax, &ecx);
			edi = ((int32_t)eax >> 18) & 0x1Fu;
			NodeGetSceneObject(esi, &eax, &ecx, &esi);
			ebp = eax;
			if (edi != 2u)
			{
				if (ebp != 0u)
				{
					edx = ebx;
					carry = edx != 0u;
					edx = 0u - edx;
					zero = ebx == 0u;
					x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, ebp, ((zero == 0u) - 1u) & 0x10u, (edx - edx - carry) & 0x10u);
					eax = g_eax;
				}
			}
			else
			{
				PlayerStandInEntityNodeGetObject(esi, &eax, &ignored);
				ObjectHandleIsAlive(eax, &eax, &ignored, &ignored_2);
				if (eax != 0u)
				{
					if (ebp != 0u)
					{
						edx = ebx;
						carry = edx != 0u;
						edx = 0u - edx;
						zero = ebx == 0u;
						x86_call(vcSceneObjectChangeFlags_entry, 0x00038C16u, 3, ebp, ((zero == 0u) - 1u) & 0x10u, (edx - edx - carry) & 0x10u);
						eax = g_eax;
					}
				}
			}
			break;
		case 0x038C73u:
			eax = ebx;
			carry = eax != 0u;
			eax = 0u - eax;
			zero = ebx == 0u;
			eax = SpawnGroupNodeChangeMembersFlags(esi, ((zero == 0u) - 1u) & 0x10u, (eax - eax - carry) & 0x10u);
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
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			edi = eax;
		}
		else
			edi = GameObjectLastObject;
		if (edi == 0u)
			break;
		NodeSetCollidable(esi, ebx, &eax, p_ebp);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_5C = 0, saved_position_delta = 0, saved_angle_delta = 0, saved_object_handle = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	g_esp = g_esp - 0x54u;
	stack_200000 = parent_handle;
	saved_object_handle = object_handle;
	saved_angle_delta = angle_delta;
	saved_position_delta = position_delta;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0xB8u);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi != 0u)
	{
		do
		{
			if ((MEM32(edi + 0x40u) & 0x1000000u) != 0u)
				break;
			edi = MEM32(edi + 0xB8u);
			if (edi != GameObjectLastHandle)
			{
				GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
		} while (edi != 0u);
	}
	edx = stack_200000;
	if (edx == 0u || edi == 0u)
	{
		eax = esi + 0xACu;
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
	if (edx == 0u)
	{
		if (edi == 0u)
		{
			ebp = esi + 0x88u;
			MatrixSetEulerAngles(ebp, MEM32(esi + 0xACu), MEM32(esi + 0xB0u), MEM32(esi + 0xB4u));
		}
		else
		{
			MatrixSetEulerAngles(g_esp + 0x30u, MEM32(esi + 0xACu), MEM32(esi + 0xB0u), MEM32(esi + 0xB4u));
			Matrix3x3Multiply(g_esp + 0xCu, g_esp + 0x30u, esi + 0x58u);
			ebp = esi + 0x88u;
			Matrix3x3Multiply(ebp, edi + 0x88u, g_esp + 0xCu);
		}
	}
	else if (edi == 0u)
	{
		ebp = esi + 0x88u;
		MatrixSetEulerAngles(ebp, MEM32(esi + 0xACu), MEM32(esi + 0xB0u), MEM32(esi + 0xB4u));
	}
	else
	{
		MatrixSetEulerAngles(g_esp + 0x30u, MEM32(esi + 0xACu), MEM32(esi + 0xB0u), MEM32(esi + 0xB4u));
		Matrix3x3Multiply(g_esp + 0xCu, g_esp + 0x30u, esi + 0x58u);
		ebx = edi + 0x88u;
		ebp = esi + 0x88u;
		Matrix3x3Multiply(ebp, ebx, g_esp + 0xCu);
		vcTransformPoint(esi + 0x7Cu, ebx, esi + 0x4Cu, edi + 0x7Cu);
	}
	eax = MEM32(esi + 0x40u);
	edx = 0u;
	if ((eax & 0x1000000u) != 0u)
	{
		if (stack_200000 != edx)
		{
			L_038F67 = edi != edx;
			if (!L_038F67)
				L_038F2E = true;
		}
		else
		{
			L_038F2E = edi == edx;
			if (!L_038F2E)
			{
				edx = esi + 0x7Cu;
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
				stack = edi + 0x7Cu;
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
				Matrix3x3MultiplyVectorTransposed(esi + 0x4Cu, edi + 0x88u, g_esp, &eax, &ignored);
				edx = 0u;
			}
		}
		if (!L_038F67)
		{
			if (L_038F2E)
			{
				eax = esi + 0x7Cu;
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
	if (L_038F67 || edi != edx)
	{
		eax = MEM32(esi + 0xB8u) & 0x3F800u;
		if (eax == 0x2000u)
		{
			MEM32(ebp) = MEM32(edi + 0x88u);
			MEM32(esi + 0x8Cu) = MEM32(edi + 0x8Cu);
			MEM32(esi + 0x90u) = MEM32(edi + 0x90u);
			MEM32(esi + 0x94u) = MEM32(edi + 0x94u);
			MEM32(esi + 0x98u) = MEM32(edi + 0x98u);
			MEM32(esi + 0x9Cu) = MEM32(edi + 0x9Cu);
			MEM32(esi + 0xA0u) = MEM32(edi + 0xA0u);
			MEM32(esi + 0xA4u) = MEM32(edi + 0xA4u);
			MEM32(esi + 0xA8u) = MEM32(edi + 0xA8u);
			MEM32(esi + 0x7Cu) = MEM32(edi + 0x7Cu);
			MEM32(esi + 0x80u) = MEM32(edi + 0x80u);
			MEM32(esi + 0x84u) = MEM32(edi + 0x84u);
			eax = 0x3F800000u;
			MEM32(esi + 0x58u) = 0x3F800000u;
			MEM32(esi + 0x5Cu) = edx;
			MEM32(esi + 0x60u) = edx;
			MEM32(esi + 0x64u) = edx;
			MEM32(esi + 0x68u) = 0x3F800000u;
			MEM32(esi + 0x6Cu) = edx;
			MEM32(esi + 0x70u) = edx;
			MEM32(esi + 0x74u) = edx;
			MEM32(esi + 0x78u) = 0x3F800000u;
			MEM32(esi + 0x4Cu) = edx;
			MEM32(esi + 0x50u) = edx;
			MEM32(esi + 0x54u) = edx;
		}
	}
	esi = MEM32(esi + 0xBCu);
	if (esi == edx)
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
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			edi = eax;
			edx = 0u;
		}
		else
			edi = GameObjectLastObject;
		if ((MEM32(edi + 0x40u) & 0x2001000u) == 0u)
		{
			GameObjectUpdateHierarchyTransforms(saved_object_handle, esi, ebp, ebx, &eax, &ignored_2);
			edx = 0u;
		}
		esi = MEM32(edi + 0xC0u);
	} while (esi != edx);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_template = 0;

	saved_template = template;
	ebp = object_handle;
	if (ebp == GameObjectLastHandle)
		edx = GameObjectLastObject;
	else
	{
		GameObjectFromHandle(ebp, &ignored, &ignored_2, &ignored_3);
		if (ebp != GameObjectLastHandle)
		{
			GameObjectFromHandle(ebp, &eax, &ignored_2, &ignored_3);
			edx = eax;
		}
		else
			edx = GameObjectLastObject;
	}
	esi = saved_template;
	ebx = 0u;
	if (esi == 0u)
		return edx;
	x86_rep_stos32(edx, 0u, 0x34u);
	eax = esi;
	edi = edx - esi;
	do
	{
		ecx = MEM8(eax);
		MEM8(edi + eax) = ecx;
		eax++;
	} while (ecx != ebx);
	Node_position_BITS(edx)[0] = NodeStart_position_BITS(esi)[0];
	Node_position_BITS(edx)[1] = NodeStart_position_BITS(esi)[1];
	Node_position_BITS(edx)[2] = NodeStart_position_BITS(esi)[2];
	Node_rotation_BITS(edx)[0] = NodeStart_rotation_BITS(esi)[0];
	Node_rotation_BITS(edx)[1] = NodeStart_rotation_BITS(esi)[1];
	Node_rotation_BITS(edx)[2] = NodeStart_rotation_BITS(esi)[2];
	Node_rotation_BITS(edx)[3] = NodeStart_rotation_BITS(esi)[3];
	Node_rotation_BITS(edx)[4] = NodeStart_rotation_BITS(esi)[4];
	Node_rotation_BITS(edx)[5] = NodeStart_rotation_BITS(esi)[5];
	Node_rotation_BITS(edx)[6] = NodeStart_rotation_BITS(esi)[6];
	Node_rotation_BITS(edx)[7] = NodeStart_rotation_BITS(esi)[7];
	Node_rotation_BITS(edx)[8] = NodeStart_rotation_BITS(esi)[8];
	Node_rotation_in_parent_BITS(edx)[0] = 0x3F800000u;
	Node_rotation_in_parent_BITS(edx)[1] = ebx;
	Node_rotation_in_parent_BITS(edx)[2] = ebx;
	Node_rotation_in_parent_BITS(edx)[3] = ebx;
	Node_rotation_in_parent_BITS(edx)[4] = 0x3F800000u;
	Node_rotation_in_parent_BITS(edx)[5] = ebx;
	Node_rotation_in_parent_BITS(edx)[6] = ebx;
	Node_rotation_in_parent_BITS(edx)[7] = ebx;
	Node_rotation_in_parent_BITS(edx)[8] = 0x3F800000u;
	Node_flags(edx) = 0x9008040u;
	Node_state(edx) = 2;
	esi = NodeStart_parent(esi);
	if (esi != ebx)
		edx = GameObjectAttachChild(edx, esi, ebp);
	return edx;
}

/* Draws a circle of a radius around a point, in the plane a matrix turns it to, in a colour: the
   editor's marks and ranges. */
void NodeDrawCircle(uint32_t object_handle, uint32_t center, uint32_t radius, uint32_t color, uint32_t matrix, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_matrix = 0, saved_color = 0, saved_radius = 0, saved_center = 0;
	uint32_t t1 = 0, t11 = 0, t12 = 0;
	double f1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x1A0u;
	saved_center = center;
	saved_radius = radius;
	saved_color = color;
	saved_matrix = matrix;
	eax = object_handle;
	t1 = GameObjectLastHandle;
	MEM32(g_esp) = 0u;
	if (eax != t1)
		GameObjectFromHandle(eax, &ignored, &ignored_2, &ignored_3);
	MEM32(g_esp + 0xCu) = saved_radius;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = 0u;
	MatrixGetPitchHeading(saved_matrix, g_esp, g_esp + 4u);
	MatrixSetEulerAngles(g_esp + 0x50u, MEM32(g_esp), MEM32(g_esp + 4u), 0u);
	MEM32(g_esp) = 0x41700000u;
	MatrixSetEulerAngles(g_esp + 0x2Cu, 0x41700000u, 0u, 0u);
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
		LineVerticesDrawTransformed(esi - 0xCu, esi, edi, 0u, 0u, &ignored, &ignored_2, &ebp);
		esi += 0xCu;
		t12 = ebp;
		ebp = t12 - 1u;
	} while (t12 != 1u);
	LineVerticesDrawTransformed(g_esp + 0x188u, g_esp + 0x74u, edi, 0u, 0u, &eax, &ecx, &ebp);
	g_esp = g_esp + 0x1A0u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Turns a node by the angles given (added to rotation_angles) and moves it to the position given, if
   any, its descendants with it, and tells them they moved. */
uint32_t GameObjectSetPlacement(uint32_t placed_handle, uint32_t angle_delta, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, saved_position = 0, saved_angle_delta = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = placed_handle;
	saved_angle_delta = angle_delta;
	saved_position = position;
	esi = stack_200000;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		NodeSendMovedToSubtree(0u, esi, &eax, &ignored_2);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	if (saved_position == 0u)
	{
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		GameObjectUpdateHierarchyTransforms(0u, esi, saved_angle_delta, g_esp, &ignored_3, &ignored_2);
		NodeSendMovedToSubtree(0u, esi, &eax, &ignored_2);
		g_esp = g_esp + 0xCu;
		return eax;
	}
	stack = eax + 0x7Cu;
	stack_200000 = g_esp;
	ebx = saved_position;
	ecx = stack;
	eax = stack_200000;
	f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
	t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	GameObjectUpdateHierarchyTransforms(0u, esi, saved_angle_delta, g_esp, &ignored_3, &ignored_2);
	NodeSendMovedToSubtree(0u, esi, &eax, &ignored_2);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Moves a node to a position, its descendants with it, and tells them they moved. */
uint32_t GameObjectMoveTo(uint32_t edx, uint32_t moved_handle, uint32_t position)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack_1C = 0, saved_position = 0, stack = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0x18u;
	stack = moved_handle;
	saved_position = position;
	eax = GameObjectLastHandle;
	esi = stack;
	MEM32(g_esp) = 0u;
	MEM32(g_esp + 4u) = 0u;
	MEM32(g_esp + 8u) = 0u;
	if (esi != eax)
		GameObjectFromHandle(esi, &eax, &ignored, &edx);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		stack_1C = eax + 0x7Cu;
		stack = g_esp + 0xCu;
		ebx = saved_position;
		ecx = stack_1C;
		eax = stack;
		f1 = x87_round(FLOAT_AT(ebx + 4u) - FLOAT_AT(ecx + 4u));
		t1 = x87_round(FLOAT_AT(ebx + 8u) - FLOAT_AT(ecx + 8u));
		MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) - FLOAT_AT(ecx));
		MEMF(eax + 4u) = (float)f1;
		MEMF(eax + 8u) = (float)t1;
		GameObjectUpdateHierarchyTransforms(0u, esi, g_esp, g_esp + 0xCu, &ignored_2, &edx);
		NodeSendMovedToSubtree(0u, esi, &ignored_2, &edx);
	}
	g_esp = g_esp + 0x18u;
	return edx;
}

/* Clears an action's done word (Action.done): CinemaNodeBegin and CinemaNodeEnd use it on a cinema
   event's action, so that it can run again. */
uint32_t GameObjectResetFlagWord(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		MEM32(eax + 0x40u) = 0u;
		return eax;
	}
	eax = GameObjectLastObject;
	MEM32(eax + 0x40u) = 0u;
	return eax;
}

/* Returns the vc object a node holds (the first word of its type's part), 0 when the handle resolves to
   nothing; no type is read. */
uint32_t GameObjectGetType(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
		return MEM32(eax + 0xD0u);
	return eax;
}

/* A position on a SplineNode's spline moved on by the node's speed and wrapped within its range. */
uint32_t GameObjectWrapOffsetInRange(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_offset = 0;

	saved_offset = offset;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edx = eax;
	}
	else
		edx = GameObjectLastObject;
	eax = saved_offset + SplineNode_position_step(edx);
	ecx = SplineNode_position_max(edx);
	if ((int32_t)ecx < (int32_t)eax)
		eax += SplineNode_position_min(edx) - ecx;
	edx = SplineNode_position_min(edx);
	if ((int32_t)eax < (int32_t)edx)
		eax += ecx - edx;
	return eax;
}

/* A spline's control point was moved: writes the point's new place into the vcSpline, in the spline
   object's frame, its two handles going with it, and recomputes the bounds. */
void SplineNodeMovePoint(uint32_t object_handle, uint32_t target_handle, uint32_t point_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_esi = 0, stack = 0, stack_8C = 0, saved_point_index = 0, saved_target_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x80u;
	saved_target_handle = target_handle;
	saved_point_index = point_index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		MEM32(g_esp + 0x30u) = eax;
		edi = eax;
	}
	else
	{
		edi = GameObjectLastObject;
		MEM32(g_esp + 0x30u) = edi;
	}
	eax = saved_target_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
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
	vcSceneObjectGetTransform(MEM32(edi + 0xD0u), g_esp + 0x38u, g_esp);
	if (esi == 0u)
	{
		g_esp = g_esp + 0x80u;
		return;
	}
	eax = saved_point_index;
	if (eax != 0xFFFFFFFFu)
	{
		esi = eax * 0x2Cu + MEM32(esi + 0x28u);
		saved_esi = esi;
		Matrix3x3Invert(g_esp + 0x5Cu, g_esp + 0x38u);
		stack_8C = g_esp;
		stack = ebx + 0x7Cu;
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
		Matrix3x3MultiplyVector(esi, g_esp + 0x5Cu, g_esp + 0x18u);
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
	SplineComputeBounds(MEM32(edi + 0xD4u));
	vcObjectMarkChanged(MEM32(edi + 0xD4u));
	vcObjectMarkChanged(MEM32(edi + 0xD0u));
	g_esp = g_esp + 0x80u;
}

/* Writes a moved handle marker back into its spline: the in or out handle of a control point, from where
   the PointNode now is, in the spline's own axes. */
void GameObjectTargetActionApplyTransform(uint32_t object_handle, uint32_t target_handle, uint32_t point_index, uint32_t which_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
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
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = stack_1FFFFC;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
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
	vcSceneObjectGetTransform(MEM32(edi + 0xD0u), g_esp + 0x3Cu, g_esp + 0xCu);
	if (esi != 0u)
	{
		eax = saved_point_index;
		if (eax != 0xFFFFFFFFu)
		{
			esi = eax * 0x2Cu + MEM32(esi + 0x28u);
			Matrix3x3Invert(g_esp + 0x18u, g_esp + 0x3Cu);
			stack_1FFFFC = g_esp + 0xCu;
			stack = ebx + 0x7Cu;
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
				Matrix3x3MultiplyVector(esi, stack_78, stack_74);
			}
			else if (eax == 1u)
			{
				stack_74 = g_esp;
				stack_78 = g_esp + 0x18u;
				esi += 0x18u;
				Matrix3x3MultiplyVector(esi, stack_78, stack_74);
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
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_index = 0, saved_source_handle = 0;

	saved_source_handle = source_handle;
	saved_index = index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_source_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ecx = saved_index << 5;
		MEM32(ecx + MEM32(esi + 0xD8u)) = Node_position_BITS(eax)[0];
		MEM32(ecx + MEM32(esi + 0xD8u) + 4u) = Node_position_BITS(eax)[1];
		MEM32(ecx + MEM32(esi + 0xD8u) + 8u) = Node_position_BITS(eax)[2];
	}
}

/* A fraction of a PathNode's length moved on by the node's speed and wrapped within 0 to 1. */
double PathNodeStepFraction(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_offset = 0;
	double f0 = 0;

	saved_offset = offset;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t eax = 0, ignored = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, p_ecx, &ignored);
		eax = MEM32(eax + 0x4Cu);
		*p_eax = eax;
		return;
	}
	eax = MEM32(GameObjectLastObject + 0x4Cu);
	*p_eax = eax;
}

/* Unused: the end of PlayerGetPad split off by the disassembler; reads the pad of the last object
   resolved. */
uint32_t GameObjectLastGetName(void)
{
	return MEM32(GameObjectLastObject + 0x4Cu);
}

/* Destroys the elements and the fourteen widgets of the screen that picks a Veritech. */
void VeritechChoiceScreenDestroyWidgets(uint32_t eax, uint32_t object, uint32_t edx)
{
	uint32_t eax_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	esi = object;
	ScreenDestroyElements(eax, &ignored, &edx);
	eax_2 = VeritechChoiceScreen_widgets(esi)[0];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[1];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[3];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[2];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[5];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[6];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[7];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[8];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[9];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[10];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[11];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[12];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	eax_2 = VeritechChoiceScreen_widgets(esi)[13];
	if (eax_2 != 0u)
		GameObjectDestroy(eax_2, &ignored, &ignored_2, &ignored_3);
	esi = VeritechChoiceScreen_widgets(esi)[4];
	if (esi != 0u)
		GameObjectDestroy(esi, &ignored, &ignored_2, &ignored_3);
}

/* Makes the Structure a stand-in node carries, at its position and rotation. */
uint32_t GameObjectCreateAtSourceTransform(uint32_t eax, uint32_t type)
{
	uint32_t eax_2 = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x38u;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
		edx = eax_2;
	}
	else
		edx = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 0xEu);
	MEM32(g_esp) = Node_position_BITS(edx)[0];
	MEM32(g_esp + 4u) = Node_position_BITS(edx)[1];
	MEM32(g_esp + 8u) = Node_position_BITS(edx)[2];
	MEM32(g_esp + 0xCu) = Node_rotation_BITS(edx)[0];
	MEM32(g_esp + 0x10u) = Node_rotation_BITS(edx)[1];
	MEM32(g_esp + 0x14u) = Node_rotation_BITS(edx)[2];
	MEM32(g_esp + 0x18u) = Node_rotation_BITS(edx)[3];
	MEM32(g_esp + 0x1Cu) = Node_rotation_BITS(edx)[4];
	MEM32(g_esp + 0x20u) = Node_rotation_BITS(edx)[5];
	MEM32(g_esp + 0x24u) = Node_rotation_BITS(edx)[6];
	MEM32(g_esp + 0x28u) = Node_rotation_BITS(edx)[7];
	MEM32(g_esp + 0x2Cu) = Node_rotation_BITS(edx)[8];
	MEM32(g_esp + 0x30u) = 0x42C80000u;
	MEM32(g_esp + 0x34u) = 0x42C80000u;
	GameObjectCreate(5u, saved_type, g_esp, 0x38u, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x38u;
	return eax_2;
}

/* Makes the Entity a stand-in node carries, at the node's place, lifted (node and all) when it would
   start under the terrain. */
uint32_t GameObjectCreatePlacedAtSourceTransform(uint32_t ebx, uint32_t type, uint32_t source_handle, uint32_t arg3, uint32_t arg4)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0;
	uint32_t stack = 0, saved_arg4 = 0, saved_arg3 = 0, saved_type = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x74u;
	saved_type = type;
	saved_arg3 = arg3;
	saved_arg4 = arg4;
	ebp = source_handle;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	x86_rep_stos32(g_esp + 0x18u, 0u, 0x17u);
	MEM32(g_esp + 0x4Cu) = 0u;
	MEM32(g_esp + 0x6Cu) = saved_arg4;
	MEM32(g_esp + 0x54u) = 0u;
	MatrixGetHeadingPitchRoll(esi + 0x88u, g_esp, g_esp + 4u, g_esp + 8u);
	eax = MEM32(g_esp + 4u);
	ecx = MEM32(g_esp + 8u);
	MEM32(g_esp + 0x24u) = MEM32(g_esp);
	MEM32(g_esp + 0x28u) = eax;
	MEM32(g_esp + 0x2Cu) = ecx;
	MEM32(g_esp + 0x58u) = 0u;
	MEM32(g_esp + 0x18u) = Node_position_BITS(esi)[0];
	MEM32(g_esp + 0x1Cu) = Node_position_BITS(esi)[1];
	MEM32(g_esp + 0x20u) = Node_position_BITS(esi)[2];
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0u;
	MEM32(g_esp + 0x38u) = 0u;
	if (ebx != 0u)
		MEM32(g_esp + 0x5Cu) = ebx;
	MEM32(g_esp + 0x60u) = saved_arg3;
	GameObjectCreate(2u, saved_type, g_esp + 0x18u, 0x5Cu, &eax, &ignored, &ignored_2);
	MEM32(g_esp + 0xCu) = Node_position_BITS(esi)[0];
	edi = eax;
	MEM32(g_esp + 0x10u) = Node_position_BITS(esi)[1];
	MEM32(g_esp + 0x14u) = Node_position_BITS(esi)[2];
	LevelTerrainGetHeight(g_esp + 0xCu, &ignored_3, &ebx, &ebp, &ignored_4, &f0);
	stack = float_to_bits((float)f0);
	if (f0 == -1.0)
	{
		g_esp = g_esp + 0x74u;
		return edi;
	}
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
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
			MEMF(g_esp + 0x10u) = (float)f0_2;
			GameObjectMoveTo(edx, ebp, g_esp + 0xCu);
		}
	}
	g_esp = g_esp + 0x74u;
	return edi;
}

/* Makes the Player a stand-in node carries, named as the node, on the first open pad port
   (PadGetNthOpenPort). */
uint32_t PlayerStandInEntityNodeCreatePlayer(uint32_t eax, uint32_t type)
{
	uint8_t ecx = 0;
	uint32_t eax_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x48u;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	x86_rep_stos32(g_esp, 0u, 0x12u);
	if (saved_type != 0u)
	{
		g_esp = g_esp + 0x48u;
		return 0u;
	}
	eax_2 = PadGetNthOpenPort(1u);
	MEM32(g_esp) = eax_2;
	eax_2 = esi;
	edx = g_esp + 4u - esi;
	do
	{
		ecx = MEM8(eax_2);
		MEM8(edx + eax_2) = ecx;
		eax_2++;
	} while (ecx != 0u);
	MEM32(g_esp + 0x44u) = 0u;
	GameObjectCreate(1u, 0u, g_esp, 0x48u, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x48u;
	return eax_2;
}

/* Makes the component a stand-in node carries, named as the node. */
uint32_t GameObjectCreateWithString(uint32_t source_handle, uint32_t type)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_source_handle = 0, saved_type = 0;

	g_esp = g_esp - 0x44u;
	saved_type = type;
	if (source_handle != GameObjectLastHandle)
		GameObjectFromHandle(source_handle, &ignored, &ignored_2, &ignored_3);
	saved_source_handle = source_handle;
	x86_rep_stos32(g_esp, 0u, 0x11u);
	eax = NodeGetName(saved_source_handle);
	edx = g_esp + 4u;
	do
	{
		ecx = MEM8(eax);
		MEM8(edx) = ecx;
		edx++;
		eax++;
	} while (ecx != 0u);
	MEM32(g_esp) = source_handle;
	GameObjectCreate(7u, saved_type, g_esp, 0x44u, &eax, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x44u;
	return eax;
}

/* A stand-in node was moved: sends its position and rotation to what it carries (message 0xF000), unless
   it is only following it (PlayerStandInEntityNodeSendTransform). */
void PlayerStandInEntityNodeSendPlacement(uint32_t eax, uint32_t esi)
{
	uint32_t ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
		MEM32(g_esp + 0x1Cu) = ecx;
		MEM32(g_esp + 0x20u) = edx;
		GameObjectSendMessage(0xF000u, 0u, PlayerStandInEntityNode_object(eax), g_esp, 0x30u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
	}
	g_esp = g_esp + 0x30u;
}

/* The change of a hovering entity's turn speeds this frame: yaw towards the spec's rate times turn, less
   the faster it goes, and the roll's. */
uint32_t EntityComputeHoverTurnAcceleration(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t mass)
{
	uint32_t ecx = 0, edx = 0, ignored = 0;
	uint32_t stack = 0, saved_mass = 0, saved_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_handle = handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, g_esp, &ignored, &ebx, &ebp, &f0);
	ecx = EntitySpec_boost(edi);
	if (!(FLOAT_AT(ecx) > 1.0))
	{
		ecx = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(ecx) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.75 * f0)) / FLOAT_AT(ecx)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.75 * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(ecx))));
	if (!(f0 > 0.75))
		f0 = 0.75;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) == 0.0f && (double)Entity_yaw_speed(esi) == 0.0f)
	{
		f0_2 = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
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
			f0_2 = (double)Entity_roll_angle(esi);
			Entity_flags(esi) &= ~0x800u;
			Entity_control_roll_BITS(esi) = edx;
			Entity_roll_target_BITS(esi) = edx;
			if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
			{
				EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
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
			f0_2 = (double)Entity_roll_angle(esi);
			Entity_flags(esi) &= ~0x800u;
			Entity_control_roll_BITS(esi) = edx;
			Entity_roll_target_BITS(esi) = edx;
			if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
			{
				EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
				MEMF(ebx + 8u) = (float)f0;
			}
			g_esp = g_esp + 0xCu;
			return ebp;
		}
	}
	if (f0 > FLOAT_AT(ecx))
		f0 = FLOAT_AT(ecx);
	MEMF(ebx + 4u) = (float)f0;
	f0_2 = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* The change of a walking entity's turn speeds this frame, from its turn control, its speed and its
   spec's turn rates, with the roll's. */
uint32_t EntityComputeGroundTurnAcceleration(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t mass)
{
	uint32_t ecx = 0, edx = 0, ignored = 0;
	uint32_t stack = 0, saved_mass = 0, saved_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_handle = handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, g_esp, &ignored, &ebx, &ebp, &f0);
	ecx = EntitySpec_boost(edi);
	if (!(FLOAT_AT(ecx) > 1.0))
	{
		ecx = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(ecx) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.7f * f0)) / FLOAT_AT(ecx)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.7f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(ecx))));
	if (!(f0 > 0.7f))
		f0 = 0.7f;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) == 0.0f && (double)Entity_yaw_speed(esi) == 0.0f)
	{
		f0_2 = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
	f0_2 = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		EntityComputeRollAcceleration(saved_handle, esi, edi, saved_mass, edx, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* A collision hull's update while switched on: once the ship it belongs to is gone it goes back to state
   0, switched off. */
uint32_t CollisionHullCheckShip(uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	eax = CollisionHullEntity_ship(object);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		eax = saved_entry;
		ecx = GameObjectEntry_flags(eax) | 1u;
		GameObjectEntry_next_state(eax) = 0;
		GameObjectEntry_flags(eax) = ecx;
	}
	return eax;
}

/* The nearest entity not on the armour's side within TargetInConeRange and TargetInConeHalfAngle of the
   way it aims; with its second argument 0, of the way player 1's camera looks. 0 for none. */
void FemalePowerArmorFindTargetInCone(uint32_t ebx, uint32_t ebp, uint32_t entity, uint32_t own_aim, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0;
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
		eax = Players(0);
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
		Matrix3x3MultiplyTransposeRight(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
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
						GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = entity;
	ecx = MEM32(esi + 0x298u);
	eax = 0xFFFFFFFFu;
	if (ecx == 0u)
	{
		edx = Entity_incoming_missiles(esi)[0];
		if (edx != 0u)
		{
			ecx = Entity_incoming_since(esi)[0];
			if (ecx < 0xFFFFFFFFu)
			{
				eax = ecx;
				MEM32(esi + 0x298u) = edx;
			}
		}
		edx = Entity_incoming_missiles(esi)[1];
		if (edx != 0u)
		{
			ecx = Entity_incoming_since(esi)[1];
			if (ecx < eax)
			{
				eax = ecx;
				MEM32(esi + 0x298u) = edx;
			}
		}
		edx = Entity_incoming_missiles(esi)[2];
		if (edx != 0u)
		{
			ecx = Entity_incoming_since(esi)[2];
			if (ecx < eax)
			{
				eax = ecx;
				MEM32(esi + 0x298u) = edx;
			}
		}
		ecx = Entity_incoming_missiles(esi)[3];
		if (ecx != 0u && Entity_incoming_since(esi)[3] < eax)
			MEM32(esi + 0x298u) = ecx;
		eax = MEM32(esi + 0x298u);
	}
	else if (ecx != GameObjectLastHandle)
		GameObjectFromHandle(ecx, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		FemalePowerArmorFindTargetInCone(ebx, ebp, esi, 1u, &eax, &esi, &edi);
		MEM32(esi + 0x298u) = eax;
	}
	return edi;
}

/* Aims a male power armour's model at its target: turns its aim nodes to where each weapon's shot would
   meet it, or straight ahead when the target is outside the angle they turn. */
uint32_t GameObjectUpdateNodeTowardsTarget(uint32_t node_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = node_handle;
	ebp = stack_200000;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	ObjectGetTargetHandle(ebp, esi, &eax, &ignored);
	stack_200000 = eax;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0x24u;
		return eax;
	}
	ecx = MEM32(esi + 0xACu);
	WeaponComputeInterceptAimPoint(eax, ecx, esi, ebx, MEM32(MEM32(ecx + 0x14u)), g_esp + 0xCu);
	EntityComputeLeadPoint(esi + 8u, esi + 0x14u, ebx, MEM32(MEM32(MEM32(esi + 0xB4u) + 0x14u)), g_esp);
	ObjectPairIsVisibleByHandle(ebp, edi, stack_200000, &eax, &ebp);
	if (eax != 0u)
	{
		MEM32(edi + 0x2A8u) = MEM32(ebx + 0xB8u);
		MEM32(edi + 0x2ACu) = MEM32(ebx + 0xBCu);
		MEM32(edi + 0x2B0u) = MEM32(ebx + 0xC0u);
		MEM32(edi + 0x2B4u) = vcGameTime;
	}
	t1 = MEM32(edi + 0x2A0u);
	eax = t1;
	if (t1 == 0u)
	{
		ObjectSetNodePosition(MEM32(esi + 0x194u), 1u, g_esp + 0xCu);
		ObjectSetNodePosition(MEM32(esi + 0x194u), 2u, g_esp);
		if (MEM32(edi + 0x2B8u) != 0u)
		{
			stack = ebx + 0xB8u;
			eax = ObjectSetNodePosition(MEM32(esi + 0x194u), 0u, stack);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		VectorAngleLessThan(esi, ebx + 0xB8u, MEM32(MEM32(edi + 0x2A4u) + 0x650u), &eax, &ebp);
		if (eax != 0u)
		{
			stack = ebx + 0xB8u;
			eax = ObjectSetNodePosition(MEM32(esi + 0x194u), 0u, stack);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		eax = MEM32(esi + 0x44u);
		ecx = MEM32(esi + 0x50u);
		MEM32(g_esp + 0x18u) = MEM32(esi + 0x38u);
		MEM32(g_esp + 0x1Cu) = eax;
		MEM32(g_esp + 0x20u) = ecx;
		VectorScaleAdd(g_esp + 0xCu, esi + 8u, g_esp + 0x18u, 0x447A0000u, &ignored_3, &ignored);
		eax = ObjectSetNodePosition(MEM32(esi + 0x194u), 0u, g_esp + 0xCu);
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
	ObjectSetNodePosition(MEM32(esi + 0x194u), 1u, g_esp + 0xCu);
	if (MEM32(edi + 0x2B8u) == 0u)
	{
		VectorAngleLessThan(esi, g_esp, MEM32(MEM32(edi + 0x2A4u) + 0x650u), &eax, &ebp);
		if (eax == 0u)
		{
			ecx = MEM32(esi + 0x44u);
			edx = MEM32(esi + 0x50u);
			MEM32(g_esp + 0x18u) = MEM32(esi + 0x38u);
			MEM32(g_esp + 0x1Cu) = ecx;
			MEM32(g_esp + 0x20u) = edx;
			VectorScaleAdd(g_esp, esi + 8u, g_esp + 0x18u, 0x447A0000u, &ignored_3, &ignored);
		}
	}
	stack = g_esp;
	eax = ObjectSetNodePosition(MEM32(esi + 0x194u), 0u, stack);
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Gives a Pod officer's sled its scene object, a clone of PodOfficerSledModel, and its shadow on the
   terrain below. */
void GameObjectCreateNodeFromClone(uint32_t esi)
{
	uint32_t eax = 0, ecx = 0, edx = 0;
	uint32_t stack = 0, stack_20 = 0, saved_eax = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	eax = vcObjectClone(PodOfficerSledModel);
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
	ShadowCreateForObject(eax, saved_eax, stack_20, 0x435C0000u, stack, 0x42340000u, 0x42870000u);
	g_esp = g_esp + 0xCu;
}

/* Points the Gladiator's aim node at where its shot would meet the target. */
uint32_t GameObjectSetNodePositionFromTarget(uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	edi = object_handle;
	g_esp = g_esp - 0xCu;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	ObjectGetTargetHandle(edi, esi, &eax, &ignored);
	if (eax != GameObjectLastHandle)
	{
		ObjectGetTargetHandle(edi, esi, &eax, &ignored);
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = MEM32(MEM32(esi + 0xACu) + 0x14u);
		WeaponComputeInterceptAimPoint(eax, ecx, esi, eax, MEM32(ecx), g_esp);
		eax = ObjectSetNodePosition(MEM32(esi + 0x194u), 0u, g_esp);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* The first AI in use of the pool, which it makes the current one for EntityAIPoolFindNextActive; 0 when
   none is. */
uint32_t EntityAIPoolFindFirstActive(uint32_t pool)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = pool;
	eax = 0u;
	if (edx == 0u)
		return eax;
	AIPool_current(edx) = eax;
	ecx = edx + 0x4Cu;
	do
	{
		if (MEM32(ecx) != 0xFFFFFFFFu)
		{
			AIPool_current(edx) = eax;
			eax = ((eax * 3u) << 8) + edx;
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
	uint32_t eax = 0, ecx = 0;

	eax = entity;
	if (eax == 0u)
		return;
	ecx = ai;
	if (ecx != 0u)
	{
		Entity_ai(eax) = EntityAI_pool_index(ecx);
		Entity_side(eax) = EntityAI_team(ecx);
		return;
	}
	Entity_ai(eax) = -1;
	Entity_side(eax) = 0;
}

/* Sets an AI's target, unless the AI holds to its assigned_target or its flags forbid a new one. */
void AISetTarget(uint32_t object, uint32_t target_handle)
{
	uint16_t eax = 0;
	uint32_t eax_2 = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = object;
	if (esi != 0u)
	{
		edi = target_handle;
		if ((MEM8(EntityAI_target_flags_VA(esi)) & 0x20u) == 0u || edi == EntityAI_assigned_target(esi))
		{
			eax = (uint16_t)EntityAI_flags(esi);
			if (((eax >> 8) & 1u) != 0u)
				return;
			if (edi == 0u || ((eax >> 8) & 2u) == 0u || (edi & 0x3F800u) == 0x10000u)
			{
				if (EntityAI_target(esi) == edi)
					return;
				EntityAI_state_flags(esi) &= ~0x40000u;
				EntityAI_target(esi) = edi;
				return;
			}
			if (edi != GameObjectLastHandle)
				GameObjectFromHandle(edi, &eax_2, &ignored, &ignored_2);
			else
				eax_2 = GameObjectLastObject;
			if (MEM32(MEM32(MEM32(eax_2) + 0xE8u)) != 0u)
			{
				if (EntityAI_target(esi) != edi)
				{
					EntityAI_state_flags(esi) &= ~0x40000u;
					EntityAI_target(esi) = edi;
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
	uint32_t ebx = 0, edi = 0, esi = 0;

	edi = pool;
	AIPoolReleasingAll = 1u;
	esi = 0u;
	ebx = edi;
	do
	{
		if (edi != 0u && (int32_t)esi >= 0 && (int32_t)esi < 0x26 && ebx != 0u)
		{
			AIPool_current(edi) = esi;
			EntityAIPoolReleaseCurrent(edi);
		}
		esi++;
		ebx += 0x300u;
	} while ((int32_t)esi < 0x26);
	AIPoolReleasingAll = 0u;
	MEM32(edi + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(edi) = 0;
	AIPool_live_count(edi) = 0;
}

/* Whether the object of a handle is alive, by its family (bits 18 to 22): family 1 through its entity,
   family 2 an entity not destroyed and with hit points above 0, 5 and 6 by StructureIsAlive and
   ItemIsAlive, 11 (path points) always, any other never. */
void ObjectHandleIsAlive(uint32_t handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0;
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
			GameObjectFromHandle(eax, &eax, p_ecx, p_edx);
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
		*p_eax = eax;
		StructureIsAlive(eax, p_eax, p_ecx, p_edx);
		return;
	case 0x09C76Bu:
		*p_eax = eax;
		ItemIsAlive(eax, p_eax, p_ecx, p_edx);
		return;
	case 0x09C774u:
		eax = 0u;
		*p_eax = eax;
		return;
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, p_ecx, p_edx);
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
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_vector = 0;
	uint32_t jump_target = 0;

	saved_vector = vector;
	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
	if (eax == 0u)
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
			ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
			if (eax != 0u)
				continue;
			return 0u;
		case 0x09C7FAu:
			return 0u;
		case 0x09C7FEu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			EntityCopyPosition(eax, saved_vector);
			return 1u;
		case 0x09C82Cu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			ecx = saved_vector;
			Vector3_x_BITS(ecx) = MEM32(eax);
			Vector3_y_BITS(ecx) = MEM32(eax + 4u);
			Vector3_z_BITS(ecx) = MEM32(eax + 8u);
			return 1u;
		case 0x09C85Fu:
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			ecx = saved_vector;
			Vector3_x_BITS(ecx) = MEM32(eax + 0xCu);
			Vector3_y_BITS(ecx) = MEM32(eax + 0x10u);
			Vector3_z_BITS(ecx) = MEM32(eax + 0x14u);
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
			eax = NodeGetOwnPart(esi);
			if (eax == 0u || MEM32(eax) == 0u)
				return 0u;
			ecx = saved_vector;
			Vector3_x_BITS(ecx) = MEM32(MEM32(eax + 8u));
			Vector3_y_BITS(ecx) = MEM32(MEM32(eax + 8u) + 4u);
			Vector3_z_BITS(ecx) = MEM32(MEM32(eax + 8u) + 8u);
			return 1u;
		}
		ecx = saved_vector;
		Vector3_x_BITS(ecx) = MEM32(eax + 0x7Cu);
		Vector3_y_BITS(ecx) = MEM32(eax + 0x80u);
		Vector3_z_BITS(ecx) = MEM32(eax + 0x84u);
		return 1u;
	}
	eax = NodeGetOwnPart(esi);
	if (eax == 0u || MEM32(eax) == 0u)
		return 0u;
	ecx = saved_vector;
	Vector3_x_BITS(ecx) = MEM32(MEM32(eax + 8u));
	Vector3_y_BITS(ecx) = MEM32(MEM32(eax + 8u) + 4u);
	Vector3_z_BITS(ecx) = MEM32(MEM32(eax + 8u) + 8u);
	return 1u;
}

/* Whose side the object of a handle is on: an entity's side (+0x184), a structure's is 1, a player's is
   its entity's; 0 for the rest or for a handle that is not valid (ObjectHandleIsAlive). */
uint32_t GameObjectHandleGetSide(uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0, t2 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
	if (eax == 0u)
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
		ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
		if (eax == 0u)
			return 0u;
	}
	t2 = eax;
	eax = t2 - 1u;
	if (t2 == 1u)
	{
		if (esi != GameObjectLastHandle)
		{
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			return MEM32(eax + 0x184u);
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
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t jump_target = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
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
				return 0u;
			case 0x09CBFEu:
				if (esi != GameObjectLastHandle)
				{
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
					return MEM32(eax + 0x194u);
				}
				return MEM32(GameObjectLastObject + 0x194u);
			case 0x09CC24u:
				if (esi != GameObjectLastHandle)
				{
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
					return MEM32(eax + 0x54u);
				}
				return MEM32(GameObjectLastObject + 0x54u);
			case 0x09CC44u:
				NodeGetSceneObject(esi, &eax, &ecx, &esi);
				return eax;
			}
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				break;
			esi = MEM32(eax + 0x44u);
			ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
		} while (eax != 0u);
	}
	return 0u;
}

/* The hit points an object of a handle has now: an entity's (+0x174), a structure's (+0x34), an item's
   (+0x48), a player's entity's; 0 for an invalid handle and 1 for any other family. */
double GameObjectHandleGetHitPoints(uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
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
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(eax + 0x174u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x174u);
			return f0;
		case 4:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(eax + 0x34u);
				return f0;
			}
			f0 = FLOAT_AT(GameObjectLastObject + 0x34u);
			return f0;
		case 5:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
		esi = MEM32(eax + 0x44u);
		ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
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
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	double f0 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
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
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				f0 = FLOAT_AT(MEM32(MEM32(eax)));
				return f0;
			}
			f0 = FLOAT_AT(MEM32(MEM32(GameObjectLastObject)));
			return f0;
		case 4:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				f0 = x87_round((double)(int32_t)MEM32(eax + 0x3Cu) * FLOAT_AT(eax + 0x38u));
				return f0;
			}
			eax = GameObjectLastObject;
			f0 = x87_round((double)(int32_t)MEM32(eax + 0x3Cu) * FLOAT_AT(eax + 0x38u));
			return f0;
		case 5:
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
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
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		if (eax == 0u)
		{
			f0 = 0.0f;
			return f0;
		}
		esi = MEM32(eax + 0x44u);
		ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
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
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t t1 = 0;

	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
	if (eax == 0u)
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
		ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
		if (eax == 0u)
			return 0u;
	}
	if (eax != 1u)
		return 0u;
	if (esi != GameObjectLastHandle)
	{
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		return MEM32(MEM32(MEM32(eax) + 0xE8u));
	}
	return MEM32(MEM32(MEM32(GameObjectLastObject) + 0xE8u));
}

/* Writes the orientation matrix of what a handle names (a player's entity, an entity, a structure or an
   item); 0 for anything else. */
uint32_t ObjectHandleGetOrientation(uint32_t object_handle, uint32_t matrix)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_matrix = 0;

	saved_matrix = matrix;
	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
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
				return 0u;
			case 1:
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				EntityCopyOrientation(eax, saved_matrix);
				return 1u;
			case 4:
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				ecx = saved_matrix;
				Matrix3x3_xx_BITS(ecx) = MEM32(eax + 0xCu);
				Matrix3x3_xy_BITS(ecx) = MEM32(eax + 0x10u);
				Matrix3x3_xz_BITS(ecx) = MEM32(eax + 0x14u);
				Matrix3x3_yx_BITS(ecx) = MEM32(eax + 0x18u);
				Matrix3x3_yy_BITS(ecx) = MEM32(eax + 0x1Cu);
				Matrix3x3_yz_BITS(ecx) = MEM32(eax + 0x20u);
				Matrix3x3_zx_BITS(ecx) = MEM32(eax + 0x24u);
				Matrix3x3_zy_BITS(ecx) = MEM32(eax + 0x28u);
				Matrix3x3_zz_BITS(ecx) = MEM32(eax + 0x2Cu);
				return 1u;
			case 5:
				if (esi != GameObjectLastHandle)
					GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				ecx = saved_matrix;
				Matrix3x3_xx_BITS(ecx) = MEM32(eax + 0x18u);
				Matrix3x3_xy_BITS(ecx) = MEM32(eax + 0x1Cu);
				Matrix3x3_xz_BITS(ecx) = MEM32(eax + 0x20u);
				Matrix3x3_yx_BITS(ecx) = MEM32(eax + 0x24u);
				Matrix3x3_yy_BITS(ecx) = MEM32(eax + 0x28u);
				Matrix3x3_yz_BITS(ecx) = MEM32(eax + 0x2Cu);
				Matrix3x3_zx_BITS(ecx) = MEM32(eax + 0x30u);
				Matrix3x3_zy_BITS(ecx) = MEM32(eax + 0x34u);
				Matrix3x3_zz_BITS(ecx) = MEM32(eax + 0x38u);
				return 1u;
			}
			if (esi != GameObjectLastHandle)
				GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
			else
				eax = GameObjectLastObject;
			if (eax == 0u)
				break;
			esi = MEM32(eax + 0x44u);
			ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
		} while (eax != 0u);
	}
	return 0u;
}

/* Writes the unit vector a player, entity, structure or item faces along, from its heading and pitch
   (its roll left out). */
void ObjectHandleGetForward(uint32_t object_handle, uint32_t direction, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_direction = 0;
	uint32_t jump_target = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x30u;
	saved_direction = direction;
	esi = object_handle;
	ObjectHandleIsAlive(esi, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
		if (eax <= 5u)
		{
			jump_target = MEM32(MEM8(eax + 0x9D0C4u) * 4u + 0x9D0BCu);
			switch (jump_target)
			{
			case 0x09D071u:
				ObjectHandleGetOrientation(esi, g_esp + 0xCu);
				MatrixGetHeadingPitchRoll(g_esp + 0xCu, g_esp + 4u, g_esp, g_esp + 8u);
				ecx = MEM32(g_esp);
				esi = saved_direction;
				VectorSetFromHeadingPitch(esi, MEM32(g_esp + 4u), ecx);
				VectorNormalize(ecx, esi, &ignored_3, p_ebx, p_ebp, &ignored64);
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
	uint32_t eax = 0, ecx = 0;

	eax = pool_entry;
	ecx = 0u;
	if (eax != 0u)
	{
		EventData_kind(eax) = ecx;
		EventData_value(eax) = ecx;
		EventData_rule(eax) = ecx;
		EventData_unused_word(eax) = ecx;
		EventData_distance_squared_BITS(eax) = ecx;
		EventData_in_use(eax) = ecx;
		EventData_point_BITS(eax)[0] = ecx;
		EventData_point_BITS(eax)[1] = ecx;
		EventData_point_BITS(eax)[2] = ecx;
		EventData_position_BITS(eax)[0] = ecx;
		EventData_position_BITS(eax)[1] = ecx;
		EventData_position_BITS(eax)[2] = ecx;
	}
	return eax;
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
	uint32_t eax = 0, ecx = 0;
	uint32_t saved_arg6 = 0, saved_point = 0, saved_rule = 0, saved_value = 0, saved_arg2 = 0, saved_position = 0, saved_kind = 0;

	saved_kind = kind;
	saved_position = position;
	saved_arg2 = arg2;
	saved_value = value;
	saved_rule = rule;
	saved_point = point;
	saved_arg6 = arg6;
	eax = row;
	if (eax == 0xFFFFFFFFu)
		return 0u;
	eax = EventDataAlloc(eax);
	ecx = 0u;
	if (eax != 0u)
	{
		EventData_kind(eax) = ecx;
		EventData_value(eax) = ecx;
		EventData_rule(eax) = ecx;
		EventData_unused_word(eax) = ecx;
		EventData_distance_squared_BITS(eax) = ecx;
		EventData_in_use(eax) = ecx;
		EventData_point_BITS(eax)[0] = ecx;
		EventData_point_BITS(eax)[1] = ecx;
		EventData_point_BITS(eax)[2] = ecx;
		EventData_position_BITS(eax)[0] = ecx;
		EventData_position_BITS(eax)[1] = ecx;
		EventData_position_BITS(eax)[2] = ecx;
	}
	EventData_kind(eax) = saved_kind;
	EventData_rule(eax) = saved_rule;
	EventData_value(eax) = saved_value;
	EventData_distance_squared_BITS(eax) = saved_arg6;
	ecx = saved_position;
	EventData_unused_word(eax) = saved_arg2;
	EventData_in_use(eax) = 1u;
	EventData_position_BITS(eax)[0] = Vector3_x_BITS(ecx);
	EventData_position_BITS(eax)[1] = Vector3_y_BITS(ecx);
	EventData_position_BITS(eax)[2] = Vector3_z_BITS(ecx);
	ecx = saved_point;
	EventData_point_BITS(eax)[0] = Vector3_x_BITS(ecx);
	EventData_point_BITS(eax)[1] = Vector3_y_BITS(ecx);
	EventData_point_BITS(eax)[2] = Vector3_z_BITS(ecx);
	return eax;
}

/* Builds a timed event from an EventData, its sender, its target, its due time and its row (+0xC set)
   and queues it (TimedEventAddUndelivered): what AIScheduleRule and AIScheduleStateStart end with. */
uint32_t TimedEventQueue(uint32_t esi, uint32_t edi, uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time, uint32_t row)
{
	uint32_t eax = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp) = sender;
	MEM32(g_esp + 8u) = due_time;
	eax = data;
	MEM32(g_esp + 4u) = target;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp + 0x10u) = eax;
	MEM32(g_esp + 0x18u) = row;
	eax = TimedEventAddUndelivered(esi, edi, g_esp);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* Builds a timed event from a sender, a target and an EventData and delivers it at once
   (TimedEventDeliverNow) without queueing it. */
uint32_t TimedEventSendNow(uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time)
{
	uint32_t eax = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = target;
	MEM32(g_esp + 8u) = due_time;
	eax = data;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp) = sender;
	MEM32(g_esp + 0x10u) = eax;
	eax = TimedEventDeliverNow(g_esp);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* The leader's role handler: runs the leader's behaviour and keeps the way it is moving, its velocity
   made a unit vector, in the group. */
uint32_t AIGroupRunLeader(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t object, uint32_t entity_ai)
{
	uint32_t eax_2 = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	double ignored64 = 0;

	esi = object;
	if (esi == 0u)
		return eax;
	edi = entity_ai;
	eax_2 = EntityAI_owner(edi);
	if (eax_2 != GameObjectLastHandle)
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
	else
		eax_2 = GameObjectLastObject;
	AIThink(edi, eax_2);
	eax_2 = EntityAI_owner(edi);
	ecx = GameObjectLastHandle;
	if (eax_2 != ecx)
		GameObjectFromHandle(eax_2, &eax_2, &ecx, &ignored_2);
	else
		eax_2 = GameObjectLastObject;
	esi += 0x60u;
	EntityCopyVelocity(eax_2, esi, &eax, &ecx);
	VectorNormalize(ecx, esi, &eax, &ebx, &ebp, &ignored64);
	return eax;
}

/* Draws a spawn group in the editor: what is under it, and a line from each of its points to the next. */
void SpawnGroupNodeDraw(uint32_t object_handle, uint32_t object, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0;

	ebp = data;
	GameObjectSendMessageToChildren(object_handle, ebp, &ignored, &ignored_2);
	eax = SpawnGroupNode_point_count(object);
	ecx = 0u;
	if ((int32_t)eax <= 0)
		return;
	edi = 0u;
	do
	{
		ebx = ecx + 1u;
		if ((int32_t)ebx < (int32_t)eax)
		{
			eax = SpawnGroupNode_points(object) + edi;
			LineVerticesDrawTransformed(eax, eax + 0x30u, 0xFF00B400u, 0u, 0u, &ignored, &ignored_2, &ebp);
		}
		eax = SpawnGroupNode_point_count(object);
		ecx = ebx;
		edi += 0x30u;
	} while ((int32_t)ecx < (int32_t)eax);
}

/* A spawn group's point was moved or turned (in the editor, EditorModeOn): copies the PointNode's
   position and matrix into the SpawnGroupNode's point. */
void SpawnGroupNodeMovePoint(uint32_t object_handle, uint32_t source_handle, uint32_t slot)
{
	uint32_t eax = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_slot = 0, saved_source_handle = 0;

	saved_source_handle = source_handle;
	saved_slot = slot;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_source_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (EditorModeOn != 0u)
	{
		ecx = (saved_slot * 3u) << 4;
		MEM32(ecx + MEM32(esi + 0xD8u)) = Node_position_BITS(eax)[0];
		MEM32(ecx + MEM32(esi + 0xD8u) + 4u) = Node_position_BITS(eax)[1];
		MEM32(ecx + MEM32(esi + 0xD8u) + 8u) = Node_position_BITS(eax)[2];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0xCu) = Node_rotation_BITS(eax)[0];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x10u) = Node_rotation_BITS(eax)[1];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x14u) = Node_rotation_BITS(eax)[2];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x18u) = Node_rotation_BITS(eax)[3];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x1Cu) = Node_rotation_BITS(eax)[4];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x20u) = Node_rotation_BITS(eax)[5];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x24u) = Node_rotation_BITS(eax)[6];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x28u) = Node_rotation_BITS(eax)[7];
		MEM32(ecx + MEM32(esi + 0xD8u) + 0x2Cu) = Node_rotation_BITS(eax)[8];
	}
}

/* Sets and clears scene object flags of every entity a spawn group has made. */
uint32_t SpawnGroupNodeChangeMembersFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_clear_flags = 0, saved_set_flags = 0;

	saved_set_flags = set_flags;
	saved_clear_flags = clear_flags;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi != 0u)
	{
		eax = SpawnGroupNode_members_made(edi);
		ebx = 0u;
		if ((int32_t)eax <= 0)
			return eax;
		ebp = saved_clear_flags;
		esi = edi + 0xE8u;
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
						vcSceneObjectChangeFlags(MEM32(eax + 0x194u), saved_set_flags, ebp);
				}
			}
			eax = SpawnGroupNode_members_made(edi);
			ebx++;
			esi += 4u;
		} while ((int32_t)ebx < (int32_t)eax);
	}
	return eax;
}

/* A water node's answer to being copied: gives the copy its own clone of the water, under the same name. */
void WaterNodeCopy(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	if (WaterNode_object(object) == 0u)
		return;
	eax = MEM32(data);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = vcObjectClone(WaterNode_object(object));
	esi = eax;
	eax = vcObjectGetName(WaterNode_object(object));
	vcObjectSetName(esi, eax);
	MEM32(edi + 0xD4u) = esi;
}

/* The handle a node keeps at +0xD4: a WaterNode's object, or the AnimationNode a MSO stand-in is
   playing. */
void GameObjectGetAttachedObject(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ignored = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, p_ecx, &ignored);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		eax = MEM32(eax + 0xD4u);
		*p_eax = eax;
		return;
	}
	*p_eax = eax;
}

/* Sets the rectangle of a screen element; VeritechChoiceScreenInit places its widgets with it. */
void GameObjectSetRect(uint32_t object_handle, uint32_t rect)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_rect = 0;

	saved_rect = rect;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = saved_rect;
	vcRectSet(eax + 4u, vcRect_left(ecx), vcRect_top(ecx), vcRect_right(ecx), vcRect_bottom(ecx));
}

/* The AI's periodic check of its target (its event of kind 8): takes the assigned or the linked target
   when it is to, or one from its group, sends the owner 0x3EE when it gains a valid target and 0x3EF
   when it loses it, and schedules the next check (AIScheduleStateStart). */
void AIUpdateTarget(uint32_t ai_data, uint32_t owner_entity)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0;

	esi = ai_data;
	stack = 0u;
	if (esi != 0u)
	{
		ebx = owner_entity;
		if (ebx == 0u || ((EntityAI_flags(esi) >> 8) & 1u) != 0u)
			return;
		if ((MEM8(EntityAI_target_flags_VA(esi)) & 4u) != 0u)
			AITakeAssignedTarget(esi, ebx);
		if ((MEM8(EntityAI_target_flags_VA(esi)) & 2u) != 0u)
			AITakeLinkedTarget(esi, ebx);
		HandleIsValidTarget(EntityAI_target(esi), &eax, &ignored);
		if ((uint32_t)EntityAI_detail(esi) != 0u && (EntityAI_channels(esi) & AIChannelMask) != 0u)
		{
			edi = EntityAI_group(esi);
			if (eax == 0u || AIGroup_count(edi) > 1)
			{
				EntityAI_target(esi) = 0u;
				EntitySetTarget(ebx);
				ObjectGetTargetHandle(EntityAI_owner(esi), ebx, &eax, &ignored);
				AISetTarget(esi, eax);
				ObjectHandleIsAlive(EntityAI_target(esi), &eax, &ignored, &ignored_3);
				if (eax == 0u)
				{
					edi = 0x100000u;
					if ((0x100000u & EntityAI_state_flags(esi)) != 0u)
					{
						eax = EntityAI_owner(esi);
						GameObjectSendMessage(0x3EFu, eax, eax, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3, &esi);
						eax = MEM32(esi + 4u) & ~0x100000u;
						MEM32(esi + 4u) = eax;
						AIScheduleStateStart(eax, esi, ebx, stack + 0x14u);
						return;
					}
					if (eax != 0u)
					{
						if ((EntityAI_state_flags(esi) & edi) == 0u)
						{
							eax = EntityAI_owner(esi);
							GameObjectSendMessage(0x3EEu, eax, eax, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3, &esi);
							eax = MEM32(esi + 4u) | edi;
							MEM32(esi + 4u) = eax;
						}
					}
					AIScheduleStateStart(eax, esi, ebx, stack + 0x14u);
					return;
				}
				if (AIGroup_count(edi) > 1)
					stack = 0x21u;
			}
		}
		if (eax != 0u)
		{
			edi = 0x100000u;
			if ((EntityAI_state_flags(esi) & edi) == 0u)
			{
				eax = EntityAI_owner(esi);
				GameObjectSendMessage(0x3EEu, eax, eax, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3, &esi);
				eax = MEM32(esi + 4u) | edi;
				MEM32(esi + 4u) = eax;
			}
			AIScheduleStateStart(eax, esi, ebx, stack + 0x14u);
			return;
		}
		edi = 0x100000u;
		if ((0x100000u & EntityAI_state_flags(esi)) != 0u)
		{
			eax = EntityAI_owner(esi);
			GameObjectSendMessage(0x3EFu, eax, eax, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3, &esi);
			eax = MEM32(esi + 4u) & ~0x100000u;
			MEM32(esi + 4u) = eax;
			AIScheduleStateStart(eax, esi, ebx, stack + 0x14u);
			return;
		}
		if (eax != 0u)
		{
			if ((EntityAI_state_flags(esi) & edi) == 0u)
			{
				eax = EntityAI_owner(esi);
				GameObjectSendMessage(0x3EEu, eax, eax, 0u, 0u, 0u, &ignored_2, &ignored, &ignored_3, &esi);
				eax = MEM32(esi + 4u) | edi;
				MEM32(esi + 4u) = eax;
			}
		}
		AIScheduleStateStart(eax, esi, ebx, stack + 0x14u);
		return;
	}
}

/* Sorts a path graph node's neighbours for the route search: those still open first, the nearest to the
   goal before the others. */
void PathGraphNodeSortNeighbours(uint32_t node)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	ebp = node;
	esi = 0u;
	g_esp = g_esp - 0x78u;
	eax = g_esp + 4u;
	edi = ebp + 0x18u;
	do
	{
		if ((int32_t)MEM32(ebp + 0x40u) <= (int32_t)esi)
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
	x86_call(crt_qsort, 0x000A9B63u, 4, g_esp, 0xAu, 0xCu, NodeCompare_VA);
	edx = 0u;
	if ((int32_t)MEM32(ebp + 0x40u) <= 0)
	{
		g_esp = g_esp + 0x78u;
		return;
	}
	ecx = g_esp + 4u;
	esi = ebp + 0x18u;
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
	} while ((int32_t)edx < (int32_t)MEM32(ebp + 0x40u));
	g_esp = g_esp + 0x78u;
}

/* Whether a point is far from where the AI's route starts: at least four of the entity's radii away, and
   at least 10. */
uint32_t AIRouteStartIsFar(uint32_t object, uint32_t entity, uint32_t point)
{
	uint32_t eax = 0, ebx = 0, ecx = 0;
	uint32_t stack = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = object;
	stack = stack_200000 + 0xD8u;
	ebx = stack;
	ecx = point;
	f0 = x87_round(FLOAT_AT(ebx) - (double)Vector3_x(ecx));
	f1 = x87_round(FLOAT_AT(ebx + 4u) - (double)Vector3_y(ecx));
	f2 = x87_round(FLOAT_AT(ebx + 8u) - (double)Vector3_z(ecx));
	stack_200000 = float_to_bits((float)x87_round(sqrt(x87_round(x87_round(f0 * f0) + x87_round(x87_round(f1 * f1) + x87_round(f2 * f2))))));
	eax = Entity_spec(entity);
	if ((eax == 0u || !(x87_round(FLOAT_AT(EntitySpec_radius(eax)) * 4.0) > x87_float(stack_200000))) && !(x87_float(stack_200000) < 1e+01))
		return 1u;
	return 0u;
}

/* Takes an AI off its path: counts itself off it, keeps it as previous_path and stops the AI
   (AIActionStop). */
uint32_t AILeavePath(uint32_t ai_data)
{
	uint32_t eax = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	esi = ai_data;
	eax = NodeGetOwnPart(EntityAI_path(esi));
	if (eax != 0u)
		MEM32(eax + 0x38u) = MEM32(eax + 0x38u) - 1u;
	eax = EntityAI_owner(esi);
	edx = EntityAI_state_flags(esi) & ~0x20400u;
	EntityAI_previous_path(esi) = EntityAI_path(esi);
	EntityAI_path(esi) = 0u;
	EntityAI_state_flags(esi) = edx;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		eax = AIActionStop(eax, esi);
		return eax;
	}
	eax = GameObjectLastObject;
	eax = AIActionStop(eax, esi);
	return eax;
}

/* Brings an AI's path_node back into its path when past an end: round to the other end on a loop, turned
   about on a back-and-forth path; on any other path the AI leaves it where it is and 0 comes back. */
uint32_t AIValidatePathNode(uint32_t ai_data, uint32_t part)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;

	edx = part;
	esi = ai_data;
	ecx = EntityAI_path_node(esi);
	if ((int32_t)ecx >= 0 && (int32_t)ecx < (int32_t)MEM32(edx))
		return 1u;
	eax = EntityAI_state_flags(esi);
	if (((eax >> 8) & 0x18u) != 0u)
	{
		if (((eax >> 8) & 0x10u) == 0u)
		{
			if ((int32_t)ecx < 0)
			{
				EntityAI_state_flags(esi) = eax & ~0x200u;
				EntityAI_path_node(esi) = 0;
				return 1u;
			}
			EntityAI_path_node(esi) = MEM32(edx) - 1u;
			EntityAI_state_flags(esi) = eax | 0x200u;
			return 1u;
		}
		if (((eax >> 8) & 2u) == 0u)
		{
			EntityAI_path_node(esi) = 0;
			return 1u;
		}
		EntityAI_path_node(esi) = MEM32(edx) - 1u;
		return 1u;
	}
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	EntityAI_destination_BITS(esi)[0] = Entity_position_BITS(eax)[0];
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = Entity_position_BITS(eax)[1];
	eax = EntityAI_owner(esi);
	EntityAI_destination_BITS(esi)[1] = ecx;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	EntityAI_destination_BITS(esi)[2] = Entity_position_BITS(eax)[2];
	AILeavePath(esi);
	return 0u;
}

/* Adds to a route the neighbour of a node that is open and nearest the goal; 0 when there is none. */
void PathRouteAddBestNeighbour(uint32_t object, uint32_t path)
{
	uint32_t eax = 0, esi = 0;
	uint32_t saved_path = 0;

	saved_path = path;
	esi = object;
	eax = PathGraphNode_neighbour_count(esi);
	if ((int32_t)eax <= 0)
		return;
	if ((int32_t)eax > 1)
		PathGraphNodeSortNeighbours(esi);
	eax = PathGraphNode_neighbours(esi)[0];
	if (PathGraphNode_open(PathNodes(eax)) == 0u)
		return;
	PathRouteAddNode(saved_path, eax);
}

/* Sets the node of its path the AI heads to (AIValidatePathNode brings it into range) and makes that
   point its origin. */
uint32_t AISetPathNode(uint32_t object, uint32_t table, uint32_t slot)
{
	uint32_t eax = 0, edi = 0, esi = 0;

	esi = object;
	edi = table;
	EntityAI_path_node(esi) = slot;
	eax = AIValidatePathNode(esi, edi);
	if (eax != 0u)
	{
		eax = EntityAI_path_node(esi);
		if ((int32_t)eax < (int32_t)MEM32(edi))
		{
			eax = eax << 5;
			EntityAI_origin_BITS(esi)[0] = MEM32(eax + MEM32(edi + 8u));
			EntityAI_origin_BITS(esi)[1] = MEM32(eax + MEM32(edi + 8u) + 4u);
			EntityAI_origin_BITS(esi)[2] = MEM32(eax + MEM32(edi + 8u) + 8u);
		}
	}
	return eax;
}

/* Puts an AI on a path (0 for none), forward or backward with the flags given: drops its route, stops
   it, leaves its old path, counts itself on the new one and starts at the nearest of its points it can
   see. */
uint32_t AIAssignPath(uint32_t ai_data, uint32_t target_node, uint32_t direction, uint32_t attach_flags)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_edx_2 = 0, saved_edx = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_attach_flags = 0, saved_direction = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = ai_data;
	stack_1FFFFC = target_node;
	saved_direction = direction;
	saved_attach_flags = attach_flags;
	esi = stack_200000;
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ebx = saved_attach_flags;
	stack_200000 = eax;
	if (EntityAI_path(esi) == stack_1FFFFC)
	{
		eax = saved_direction;
		if (eax != 1u)
		{
			if (eax == 0xFFFFFFFFu)
			{
				eax = EntityAI_state_flags(esi);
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
			eax = EntityAI_state_flags(esi);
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
	EntityAI_route_start_BITS(esi)[0] = 0u;
	EntityAI_route_start_BITS(esi)[1] = 0u;
	EntityAI_route_start_BITS(esi)[2] = 0u;
	x86_rep_stos32(esi + 0xE4u, 0u, 0x64u);
	EntityAI_route_count(esi) = 0;
	EntityAI_route_cost_BITS(esi) = 0u;
	EntityAI_route_found(esi) = 0u;
	EntityAI_route_index(esi) = 0;
	AIActionStop(eax, esi);
	if (EntityAI_path(esi) != 0u)
		AILeavePath(esi);
	eax = stack_1FFFFC;
	if (eax == ebp)
		return eax;
	eax = NodeGetOwnPart(eax);
	edi = eax;
	eax = saved_direction;
	EntityAI_path(esi) = stack_1FFFFC;
	if (eax != 1u)
	{
		if (eax == 0xFFFFFFFFu)
		{
			eax = EntityAI_state_flags(esi);
			EntityAI_path_node(esi) = MEM32(edi) - 1u;
			eax |= 0x200u;
			EntityAI_state_flags(esi) = eax;
		}
	}
	else
	{
		eax = EntityAI_state_flags(esi);
		EntityAI_path_node(esi) = ebp;
		eax &= ~0x200u;
		EntityAI_state_flags(esi) = eax;
	}
	MEM32(edi + 0x38u) = MEM32(edi + 0x38u) + 1u;
	ebp = esi + 4u;
	FlagsSetMask(ebp, 0x400u, ebx & 0x400u);
	FlagsSetMask(ebp, 0x800u, ebx & 0x800u);
	FlagsSetMask(ebp, 0x1000u, ebx & 0x1000u);
	if ((ebx & 0x20000u) != 0u || (MEM8(edi + 0x2Cu) & 2u) != 0u)
		eax = 1u;
	else
		eax = 0u;
	FlagsSetMask(ebp, 0x20000u, eax);
	FlagsSetMask(ebp, 0x800000u, ebx & 0x800000u);
	FlagsSetMask(ebp, 0x1000000u, ebx & 0x1000000u);
	eax = 0u;
	stack_10 = 0u;
	stack_14 = 0x501502F9u;
	stack_18 = 0u;
	if ((int32_t)MEM32(edi) <= 0)
	{
		if (MEM32(esi + 0xC8u) != MEM32(esi + 0xD0u))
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
		EntityLineOfSightClear(edx, MEM32(edi + 8u) + eax, MEM32(esi + 0x44u), 0u, float_to_bits((float)x87_round(x87_float(stack_1FFFFC) + 1.0)), 0u, &eax, &ebx, &ebp, &esi);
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
		if (MEM32(esi + 0xC8u) != MEM32(esi + 0xD0u))
			MEM32(ebp) = MEM32(ebp) | 0x100u;
		return eax;
	}
	eax = AISetPathNode(esi, edi, eax);
	if (MEM32(esi + 0xC8u) != MEM32(esi + 0xD0u))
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edx = 0, esi_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
		GameObjectFromHandle(MEM32(g_esp), &ignored, &ignored_2, &ignored_3);
		g_esp = g_esp + 4u;
	}
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(ebp_2 + 0xCu);
	eax = PathNodeFindNearest(MEM32(g_esp));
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
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_2, &ignored_3);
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
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_2, &ignored_3);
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
				GameObjectFromHandle(MEM32(g_esp), &eax, &ignored_2, &ignored_3);
				g_esp = g_esp + 4u;
			}
			else
				eax = GameObjectLastObject;
			eax = MEM32(eax + 0x10u);
			ecx = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			MEM32(g_esp + 0x20u) = eax;
			eax = PathNodeFindNearest(MEM32(g_esp));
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
		eax = PathFindNodeRoute(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u));
		MEM32(g_esp + 0xFE4u) = eax;
		eax = g_esp + 0x2Cu;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = esi_2;
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		PathFindRouteCopyToEntity(MEM32(g_esp), MEM32(g_esp + 4u));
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
	uint32_t ebp = 0, ebx = 0, edi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_node_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_node_handle = node_handle;
	ebp = sender;
	ebx = object;
	GameObjectSendMessageToChildren(node_handle, esi, &ignored, &ignored_2);
	edi = ebx + 0x7Cu;
	ebx += 0x88u;
	MEM32(g_esp) = 0xBF800000u;
	MEM32(g_esp + 4u) = 0xBF800000u;
	MEM32(g_esp + 8u) = 0xBF800000u;
	MEM32(g_esp + 0xCu) = 0x3F800000u;
	MEM32(g_esp + 0x10u) = 0x3F800000u;
	MEM32(g_esp + 0x14u) = 0x3F800000u;
	IndexedLineListDrawTransformed(g_esp, 0xFF00B400u, ebx, edi, &ignored, &ignored_2, &ebp);
	NodeDrawFacingArrow(saved_node_handle, g_esp, 0xFF00B400u);
	if (ebp == 0u)
		IndexedLineListDrawScaled(esi, ebx, edi, 0x40400000u, &ignored_2, &ebp);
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
	uint32_t eax_2 = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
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
		ecx = Players(0);
		if (ecx == 0u)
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
		if (ecx != edx)
		{
			GameObjectFromHandle(ecx, &eax_2, &ignored, &ignored_2);
			ecx = Players(0);
			edx = GameObjectLastHandle;
			edi = GameObjectLastObject;
		}
		else
		{
			edi = GameObjectLastObject;
			eax_2 = edi;
		}
		if (eax_2 == 0u)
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
		if (ecx != edx)
		{
			GameObjectFromHandle(ecx, &eax_2, &ignored, &ignored_2);
			ecx = Players(0);
			edx = GameObjectLastHandle;
			edi = GameObjectLastObject;
		}
		else
			eax_2 = edi;
		if (Player_entity(eax_2) != edx)
		{
			if (ecx != edx)
				GameObjectFromHandle(ecx, &eax_2, &ignored, &ignored_2);
			else
				eax_2 = edi;
			GameObjectFromHandle(Player_entity(eax_2), &eax_2, &ignored, &ignored_2);
		}
		else
			eax_2 = edi;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0x3F800000u;
		MEM32(g_esp + 8u) = 0u;
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		VectorAdd(g_esp + 0xCu, eax_2 + 8u, esi + 0xD4u);
		CameraBuildLookAt(ebp, CameraNodeTransform_VA, CameraNodeTransform_VA, g_esp + 0xCu, g_esp);
		MatrixGetHeadingPitchRoll(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), g_esp + 0xCu, g_esp + 0x10u, g_esp + 0x14u);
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
		GameObjectSetPlacement(saved_arg0, g_esp, saved_eax);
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
			GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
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
		PlayerStandInEntityNodeGetObject(eax_2, &eax_2, &ignored);
		ebx = eax_2;
		if (ebx != GameObjectLastHandle)
			GameObjectFromHandle(ebx, &eax_2, &ignored, &ignored_2);
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 == 0u)
		{
			g_esp = g_esp + 0x48u;
			return;
		}
		x86_rep_stos32(g_esp + 0x18u, 0u, 0xCu);
		GameObjectSendMessage(0xF003u, saved_arg0, ebx, g_esp + 0x18u, 0x30u, 0u, &eax_2, &ignored, &ignored_2, &esi);
		if (eax_2 != 0u)
			VectorAdd(g_esp, g_esp + 0x3Cu, ebp_2);
	}
	CameraBuildLookAt(ebp_2, CameraNodeTransform_VA, CameraNodeTransform_VA, g_esp, g_esp + 0xCu);
	MatrixGetHeadingPitchRoll(CameraTransform_rotation_00_VA(CameraNodeTransform_VA), g_esp, g_esp + 4u, g_esp + 8u);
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
	GameObjectSetPlacement(esi, g_esp + 0xCu, saved_eax);
	NodeSendMoved(esi);
	g_esp = g_esp + 0x48u;
}

/* Enables or greys out an entry of a menu list (MenuListScreen.enabled and its label); if the cursor is
   on it, the cursor moves one entry off. */
void MenuListScreenSetEntryEnabled(uint32_t object_handle, uint32_t index, uint32_t value, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_value = 0, saved_index = 0;

	saved_index = index;
	saved_value = value;
	eax = GameObjectLastHandle;
	ebx = object_handle;
	if (ebx != eax)
	{
		GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	edi = saved_index;
	if ((int32_t)edi >= 0 || (int32_t)edi < MenuListScreen_count(esi))
	{
		eax = saved_value;
		if (MEM32(esi + edi * 4u + 0x2C0u) == eax)
		{
			*p_eax = eax;
			return;
		}
		MEM32(esi + edi * 4u + 0x2C0u) = eax;
		TextLabelElementSetEnabled(MEM32(esi + edi * 4u + 0x374u), eax);
		eax = MenuListScreen_selected(esi);
		if (eax != edi)
		{
			*p_eax = eax;
			return;
		}
		if ((int32_t)eax > 0)
		{
			MenuListScreen_selected(esi) = eax - 1u;
			*p_eax = eax;
			MenuListScreenRefresh(ebx, esi, p_eax, &ignored_3, p_ebp);
			return;
		}
		MenuListScreen_selected(esi) = eax + 1u;
		*p_eax = eax;
		MenuListScreenRefresh(ebx, esi, p_eax, &ignored_3, p_ebp);
		return;
	}
	*p_eax = eax;
}

/* Lets the story mode menu be answered again: accepted back to 0 and its list's choice cleared
   (MenuListScreenClearChosen). */
uint32_t StoryModeMenuScreenClearChoice(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	MEM32(eax + 0x140u) = 0u;
	return MenuListScreenClearChosen(MEM32(eax + 0x13Cu));
}

/* Tells the object behind a scene object that something ran into it (message 0xF002), with who it was,
   its velocity and the direction of the contact. */
void SceneObjectSendUserMessage(uint32_t sender, uint32_t hit, uint32_t scene_object, uint32_t hit_position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_hit_position = 0, saved_hit = 0, saved_sender = 0;

	g_esp = g_esp - 0x1Cu;
	saved_sender = sender;
	saved_hit = hit;
	saved_hit_position = hit_position;
	eax = vcSceneObjectGetUser(scene_object);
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
		MEM32(g_esp + 0xCu) = MEM32(eax + 8u);
		MEM32(g_esp) = ecx;
		MEM32(g_esp + 8u) = esi;
		GameObjectSendMessage(0xF002u, ecx, edx, g_esp, 0x1Cu, 0u, &ignored, &ignored_2, &ignored_3, &esi);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Works out how an entity banks this frame: its roll_target (from turn, or a full roll when control_roll
   asks) and the change of roll_speed towards it. */
void EntityComputeRollAcceleration(uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t mass, uint32_t mode, uint32_t *p_ebx, double *p_f0)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, stack_1FFFF0 = 0, saved_mass = 0, saved_spec = 0, stack_1FFFFC = 0, saved_entity_handle = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, t2 = 0;

	saved_entity_handle = entity_handle;
	stack_1FFFFC = entity;
	saved_spec = spec;
	saved_mass = mass;
	stack_1FFFF0 = mode;
	eax = Players(0);
	esi = stack_1FFFFC;
	f0 = (double)Entity_roll_angle(esi);
	stack_1FFFFC = float_to_bits((float)f0);
	stack_18 = 0u;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		f0 = x87_float(stack_1FFFFC);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = Players(1);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		f0 = x87_float(stack_1FFFFC);
	}
	else
		eax = GameObjectLastObject;
	edx = 0u;
	if (stack_1FFFF0 != 2u)
		Entity_roll_target_BITS(esi) = edx;
	else
	{
		ecx = saved_entity_handle;
		if ((edi == edx || ecx != Player_entity(edi)) && (eax == edx || ecx != Player_entity(eax)))
			Entity_roll_target_BITS(esi) = edx;
		else
		{
			f1 = (double)Entity_control_roll(esi);
			eax = Entity_motion_flags(esi) & ~0x30u;
			Entity_motion_flags(esi) = eax;
			ecx = eax;
			if (f1 == 0.0f)
				Entity_roll_target(esi) = (float)x87_round((double)Entity_turn(esi) * 6e+01);
			else
			{
				if (!((double)Entity_control_roll(esi) < 0.0f))
				{
					Entity_roll_target_BITS(esi) = 0x42B40000u;
					ecx |= 0x20u;
				}
				else
				{
					Entity_roll_target_BITS(esi) = 0xC2B40000u;
					ecx |= 0x10u;
				}
				f1 = (double)Entity_control_boost(esi);
				Entity_motion_flags(esi) = ecx;
				if (f1 == 0.0f)
					Entity_control_roll_BITS(esi) = edx;
			}
		}
	}
	if ((double)Entity_roll_target(esi) < 0.0001f && (double)Entity_roll_target(esi) > -0.0001f)
		Entity_roll_target_BITS(esi) = edx;
	t1 = Entity_flags(esi) & 0x800u;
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
	if ((double)Entity_control_roll(esi) == 0.0f && (double)Entity_roll_speed(esi) == 0.0f)
	{
		f1 = x87_round(f0 - (double)Entity_roll_target(esi));
		stack_1FFFFC = float_to_bits((float)f1);
		if (f1 < 0.0001f && x87_float(stack_1FFFFC) > -0.0001f)
		{
			if ((double)Entity_control_roll(esi) != 0.0f || (double)Entity_roll_speed(esi) != 0.0f || !(x87_float(stack_1FFFFC) < 0.0001f) || !(x87_float(stack_1FFFFC) > -0.0001f))
			{
				f0 = x87_float(stack_18);
				*p_f0 = f0;
				return;
			}
			if (ecx == edx)
			{
				f0 = x87_float(stack_18);
				Entity_roll_angle_BITS(esi) = Entity_roll_target_BITS(esi);
				*p_f0 = f0;
				return;
			}
			t2 = (double)Entity_roll_target(esi);
			f0 = (double)Entity_roll_target(esi);
			if (!(t2 > 0.0f))
			{
				Entity_roll_angle(esi) = (float)x87_round(f0 + 1.8e+02);
				f0 = x87_float(stack_18);
				*p_f0 = f0;
				return;
			}
			Entity_roll_angle(esi) = (float)x87_round(f0 - 1.8e+02);
			f0 = x87_float(stack_18);
			*p_f0 = f0;
			return;
		}
	}
	ecx = saved_spec;
	stack = float_to_bits((float)FLOAT_AT(EntitySpec_roll_rate(ecx)));
	stack_14 = float_to_bits((float)FLOAT_AT(EntitySpec_roll_thrust(ecx)));
	stack_1FFFF0 = float_to_bits((float)FLOAT_AT(EntitySpec_roll_brake(ecx)));
	if ((double)Entity_control_roll(esi) == 0.0f)
	{
		f1 = x87_round(f0 - (double)Entity_roll_target(esi));
		stack_1FFFFC = float_to_bits((float)f1);
		f1 = fabs(f1);
		stack_10 = float_to_bits((float)f1);
		f1 = x87_round(f1 * 0.05f);
		if (!(1.0 < f1))
			stack_18 = float_to_bits((float)f1);
		else
			stack_18 = 0x3F800000u;
		if ((double)Entity_roll_speed(esi) != 0.0f)
		{
			if (!((double)Entity_roll_speed(esi) < 0.0f))
				f0 = 1.0;
			else
				f0 = -1.0;
			f1 = fabs((double)Entity_roll_speed(esi));
			stack_C = float_to_bits((float)f1);
			stack_8 = float_to_bits((float)x87_round(x87_round(f1 / x87_float(stack_1FFFF0)) * x87_float(saved_mass)));
			if (!(x87_round(x87_round(x87_round(FLOAT_AT(EntitySpec_roll_angle(ecx)) * f0) - x87_float(stack_1FFFFC)) / (double)Entity_roll_speed(esi)) < x87_float(stack_8)))
			{
				if (x87_round(x87_float(stack_1FFFFC) * f0) < 0.0f && x87_round(x87_round(x87_float(stack_10) - 2.0) / x87_float(stack_C)) > x87_float(stack_8))
					Entity_control_roll(esi) = (float)x87_round(f0 * x87_float(stack_18));
			}
			else
				Entity_control_roll(esi) = (float)f0;
		}
		else if (!(f0 > (double)Entity_roll_target(esi)))
			Entity_control_roll(esi) = (float)x87_round(1.0 * x87_float(stack_18));
		else
			Entity_control_roll(esi) = (float)x87_round(-1.0 * x87_float(stack_18));
	}
	f0 = x87_round(x87_round(x87_round(x87_round(x87_float(stack) * (double)Entity_control_roll(esi)) - (double)Entity_roll_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
	stack_18 = float_to_bits((float)f0);
	if (!(x87_round(f0 * (double)Entity_roll_speed(esi)) >= 0.0f))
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
	uint32_t eax_2 = 0;

	NodeInitFromStart(eax, template);
	eax_2 = NodeStart_argument(template);
	if (eax_2 != 0u)
	{
		if ((int32_t)eax_2 > 0)
		{
			eax_2 = vcObjectAddRef(eax_2);
			LightNode_light(object) = eax_2;
		}
		Node_flags(object) |= 0x40u;
		return;
	}
	eax_2 = vcObjectCreate(3u);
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
	uint32_t eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, ignored = 0, ignored_2 = 0;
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
	ebx_2 = eax;
	eax_2 = MEM32(g_esp + 0x94u);
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax_2;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	GameObjectSendMessageToChildren(MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2);
	eax_2 = LightNode_light(ebx_2);
	g_esp = g_esp + 0xCu;
	if (eax_2 != vcObjectCacheHandle)
	{
		if (eax_2 == 0u || (eax_2 & ~0xFFFFFFu) != 0u)
			ebp_2 = 0u;
		else
		{
			vcObjectCacheHandle = eax_2;
			eax_2 = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax_2 >> 16) + 0x6Cu));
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
		MatrixSetEulerAngles(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
		g_esp = g_esp + 0x10u;
		MEM32(g_esp + 0x18u) = g_esp + 0x20u;
		MEM32(g_esp + 0x14u) = g_esp + 0x68u;
		MEM32(g_esp + 0x10u) = g_esp + 0x2Cu;
		MEM32(g_esp + 0x1Cu) = ebx_2 + 0x7Cu;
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
			NodeDrawCircle(MEM32(g_esp), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored, &ignored_2);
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
	LineVerticesDrawTransformed(MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), &ignored, &ignored_2, &ebp_2);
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
	BoundingBoxTransformByMatrix(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu));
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
	IndexedLineListDrawTransformed(MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), &ignored, &ignored_2, &ebp_2);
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_5C = 0, saved_object_handle = 0, saved_hit_direction = 0, saved_hit_position = 0, saved_hit = 0;
	double f0 = 0;

	g_esp = g_esp - 0x54u;
	saved_hit = hit;
	saved_hit_position = hit_position;
	saved_hit_direction = hit_direction;
	saved_object_handle = object_handle;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	stack = HitRadialInnerRadius_BITS;
	stack_5C = HitRadialOuterRadius_BITS;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x54u;
		return 0u;
	}
	ebx = saved_hit;
	eax = vcSceneObjectGetUser(MEM32(ebx + 0xCu));
	ebp = eax;
	if (ebp != 0u)
	{
		edx = Weapon_owner(esi);
		x86_rep_stos32(g_esp + 0x2Cu, 0u, 0xAu);
		f0 = FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(esi)));
		MEM32(g_esp + 0x38u) = MEM32(ebx + 0xCu);
		eax = saved_hit_position;
		ecx = MEM32(eax);
		MEM32(g_esp + 0x30u) = edx;
		edx = MEM32(eax + 4u);
		MEM32(g_esp + 0x44u) = MEM32(eax + 8u);
		eax = saved_hit_direction;
		MEM32(g_esp + 0x3Cu) = ecx;
		MEMF(g_esp + 0x34u) = (float)f0;
		MEMF(g_esp + 0x48u) = (float)-FLOAT_AT(eax);
		f0 = -FLOAT_AT(eax + 4u);
		MEM32(g_esp + 0x40u) = edx;
		MEMF(g_esp + 0x4Cu) = (float)f0;
		MEMF(g_esp + 0x50u) = (float)-FLOAT_AT(eax + 8u);
		GameObjectSendMessage(0xF001u, 0u, ebp, g_esp + 0x2Cu, 0x28u, 0u, &ignored_3, &ignored, &ignored_2, &esi);
	}
	ecx = GameObjectLastHandle;
	MEM32(g_esp) = ebp;
	MEM32(g_esp + 4u) = MEM32(esi + 4u);
	eax = MEM32(esi + 4u);
	if (eax != ecx)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	edi = ebx + 0x20u;
	GameObjectsSendRadialMessage(MEM32(esi + 4u), eax, edi, float_to_bits((float)FLOAT_AT(MEM32(MEM32(esi) + 0x10u))), stack, stack_5C, g_esp, 2u, 0u, &ignored_3, &ebx, &ebp, &esi, &edi);
	AIAlertNearPoint(saved_object_handle, MEM32(esi + 4u), edi, float_to_bits((float)FLOAT_AT(MEM32(MEM32(esi) + 0x18u))));
	OrthonormalBasisBuildFromDirection(g_esp + 8u, ebx + 0x14u, &ignored_3, &ignored, &ebp);
	eax = MEM16(ebx + 0xEu);
	if (eax != 0xEu)
	{
		if (eax == 0x13u)
		{
			g_esp = g_esp + 0x54u;
			return 1u;
		}
		EffectCreateInstance(1u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp + 8u, 0u, &ignored_3, &ignored);
		g_esp = g_esp + 0x54u;
		return 1u;
	}
	EffectCreateInstance(1u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp + 8u, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x36u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp + 8u, 0u, &ignored_3, &ignored);
	EffectCreateInstance(0x38u, 0u, 0xFFFFFFFFu, 0u, edi, g_esp + 8u, 0u, &ignored_3, &ignored);
	g_esp = g_esp + 0x54u;
	return 1u;
}

/* Puts a trigger at the end of its owner's list of triggers and records the owner in it. */
void GameObjectListAdd(uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	eax = parent_handle;
	ebp = child_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (ebp != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebp, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = 0u;
	if (ebx == 0u || edi == eax)
		return;
	esi = MEM32(ebx + 0x34u);
	if (esi == eax)
	{
		MEM32(ebx + 0x34u) = ebp;
		Trigger_previous_listed(edi) = eax;
		Trigger_next_listed(edi) = eax;
		Trigger_owner(edi) = saved_parent_handle;
		return;
	}
	if (esi == ebp)
	{
		Trigger_owner(edi) = saved_parent_handle;
		return;
	}
	for (;;)
	{
		if (esi != GameObjectLastHandle)
			GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		ecx = MEM32(eax + 0x38u);
		if (ecx == 0u)
			break;
		esi = ecx;
	}
	MEM32(eax + 0x38u) = ebp;
	Trigger_previous_listed(edi) = esi;
	Trigger_next_listed(edi) = 0u;
	Trigger_owner(edi) = saved_parent_handle;
}

/* Takes a trigger out of its owner's list of triggers. */
void GameObjectListRemove(uint32_t eax, uint32_t ebx)
{
	uint32_t eax_2 = 0, ebp = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
		edi = eax_2;
	}
	else
		edi = GameObjectLastObject;
	if (ebx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ebx, &eax_2, &ignored, &ignored_2);
		ebp = eax_2;
	}
	else
		ebp = GameObjectLastObject;
	esi = MEM32(edi + 0x34u);
	if (esi == 0u)
	{
		Trigger_owner(ebp) = 0u;
		Trigger_next_listed(ebp) = 0u;
		Trigger_previous_listed(ebp) = 0u;
		return;
	}
	if (esi != ebx)
	{
		for (;;)
		{
			if (esi != GameObjectLastHandle)
			{
				GameObjectFromHandle(esi, &eax_2, &ignored, &ignored_2);
				edi = eax_2;
			}
			else
				edi = GameObjectLastObject;
			if (esi == ebx)
				break;
			esi = MEM32(edi + 0x38u);
			if (esi == 0u)
			{
				Trigger_owner(ebp) = 0u;
				Trigger_next_listed(ebp) = 0u;
				Trigger_previous_listed(ebp) = 0u;
				return;
			}
		}
		eax_2 = MEM32(edi + 0x38u);
		if (eax_2 != 0u)
		{
			if (eax_2 != GameObjectLastHandle)
				GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
			else
				eax_2 = GameObjectLastObject;
			MEM32(eax_2 + 0x3Cu) = MEM32(edi + 0x3Cu);
		}
		eax_2 = MEM32(edi + 0x3Cu);
		if (eax_2 == 0u)
		{
			Trigger_owner(ebp) = 0u;
			Trigger_next_listed(ebp) = 0u;
			Trigger_previous_listed(ebp) = 0u;
			return;
		}
		if (eax_2 != GameObjectLastHandle)
			GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		else
			eax_2 = GameObjectLastObject;
		MEM32(eax_2 + 0x38u) = MEM32(edi + 0x38u);
		Trigger_owner(ebp) = 0u;
		Trigger_next_listed(ebp) = 0u;
		Trigger_previous_listed(ebp) = 0u;
		return;
	}
	MEM32(edi + 0x34u) = Trigger_next_listed(ebp);
	eax_2 = Trigger_next_listed(ebp);
	if (eax_2 == 0u)
	{
		Trigger_owner(ebp) = 0u;
		Trigger_next_listed(ebp) = 0u;
		Trigger_previous_listed(ebp) = 0u;
		return;
	}
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		MEM32(eax_2 + 0x3Cu) = 0u;
		Trigger_next_listed(ebp) = 0u;
		Trigger_owner(ebp) = 0u;
		Trigger_next_listed(ebp) = 0u;
		Trigger_previous_listed(ebp) = 0u;
		return;
	}
	Trigger_previous_listed(GameObjectLastObject) = 0u;
	Trigger_next_listed(ebp) = 0u;
	Trigger_owner(ebp) = 0u;
	Trigger_next_listed(ebp) = 0u;
	Trigger_previous_listed(ebp) = 0u;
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
	uint32_t eax = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_position = 0;

	saved_position = position;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx == 0u)
		return eax;
	edx = saved_position;
	if ((double)MoveToPointSteering_destination(ecx)[0] != (double)Vector3_x(edx) || (double)MoveToPointSteering_destination(ecx)[1] != (double)Vector3_y(edx) || (double)MoveToPointSteering_destination(ecx)[2] != (double)Vector3_z(edx))
		MoveToPointSteering_arrival_sent(ecx) = 0u;
	MoveToPointSteering_destination_BITS(ecx)[0] = Vector3_x_BITS(edx);
	eax = Vector3_y_BITS(edx);
	MoveToPointSteering_destination_BITS(ecx)[1] = eax;
	MoveToPointSteering_destination_BITS(ecx)[2] = Vector3_z_BITS(edx);
	return eax;
}

/* Sets the vector by which a MoveToPointSteering (flag 0x10) knows it has passed its destination. */
uint32_t MoveToPointSteeringSetPassDirection(uint32_t object_handle, uint32_t vector)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_vector = 0;

	saved_vector = vector;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		ecx = saved_vector;
		MoveToPointSteering_velocity_BITS(eax)[0] = Vector3_x_BITS(ecx);
		MoveToPointSteering_velocity_BITS(eax)[1] = Vector3_y_BITS(ecx);
		MoveToPointSteering_velocity_BITS(eax)[2] = Vector3_z_BITS(ecx);
	}
	return eax;
}

/* The MoveToPointSteering's seek force: the change of velocity that takes the entity to the destination
   at its top speed (times boost while it boosts; level for walkers), eased inside the arrival radius or
   cut to a stop when braking must start (flag 2), reversed with flag 1. */
uint32_t MoveToPointSteeringSeekForce(uint32_t steering_handle)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = steering_handle;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (edi == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
	}
	eax = MEM32(edi);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x24u;
		return 0u;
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
	VectorNormalize(ecx, ecx, &ignored_3, &ebx, &ebp, &f0);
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
				VectorSubtract(g_esp + 0xCu, ebp, edi + 0x88u);
				VectorScale(g_esp, g_esp, float_to_bits((float)x87_round(x87_float(stack_200000) / FLOAT_AT(edi + 0x94u))));
				Vector3NormalizeReturnLength(g_esp + 0x18u, g_esp, &ignored, &f0);
				stack_200000 = float_to_bits((float)f0);
				f0 = Vector3DotProduct(g_esp + 0x18u, g_esp + 0xCu);
				stack_30 = float_to_bits((float)f0);
				if (x87_round(x87_float(stack_200000) + 0.0001f) < x87_float(stack_30) && x87_float(stack_200000) > 0.0f)
					VectorScale(g_esp, g_esp, float_to_bits((float)x87_round(x87_float(stack_30) / x87_float(stack_200000))));
			}
		}
		else
		{
			if (MEM32(edi + 0xA8u) != 0u)
			{
				VectorScale(edi + 0x10u, esi + 0x14u, 0xBF800000u);
				g_esp = g_esp + 0x24u;
				return 1u;
			}
			edx = MEM32(esi + 0x18u);
			eax = MEM32(esi + 0x1Cu);
			MEM32(g_esp + 0xCu) = MEM32(esi + 0x14u);
			ecx = MEM32(esi);
			MEM32(g_esp + 0x10u) = edx;
			MEM32(g_esp + 0x14u) = eax;
			if (MEM32(MEM32(ecx + 0xE8u)) != 0u)
				MEM32(g_esp + 0x10u) = 0u;
			f0 = VectorLength(g_esp + 0xCu);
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
	Vector3NormalizeReturnLength(esi + 0x20Cu, g_esp, &ignored, &ignored64);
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
	g_esp = g_esp + 0x24u;
	return 1u;
}

/* Runs the functions of a MoveToPointSteering's four force records and gives the mean of the forces of
   those that answer, by their weights. */
void MoveToPointSteeringBlendForces(uint32_t eax, uint32_t position)
{
	uint32_t eax_2 = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_position = 0;
	uint32_t t4 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	saved_position = position;
	edi = position;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	stack_C = 0u;
	if (esi == 0u)
		return;
	eax_2 = MEM32(esi);
	if (eax_2 != GameObjectLastHandle)
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
	else
		eax_2 = GameObjectLastObject;
	if (eax_2 == 0u)
		return;
	Vector3_x_BITS(edi) = 0u;
	Vector3_y_BITS(edi) = 0u;
	Vector3_z_BITS(edi) = 0u;
	esi += 0x1Cu;
	edi = 4u;
	do
	{
		if (MEM32(esi - 0x14u) != 0u)
		{
			eax_2 = x86_icall(MEM32(esi), 0x000D3F20u, 0x000D3F22u, 1, MEM32(esi + 4u));
			if (eax_2 != 0u)
			{
				stack_8 = MEM32(esi - 0x10u);
				stack = esi - 0xCu;
				ebx = stack;
				ecx = saved_position;
				eax_2 = saved_position;
				t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_8));
				t2 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(stack_8)) + (double)Vector3_x(ecx));
				t3 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_8)) + (double)Vector3_y(ecx));
				Vector3_z(eax_2) = (float)x87_round(t1 + (double)Vector3_z(ecx));
				Vector3_x(eax_2) = (float)t2;
				Vector3_y(eax_2) = (float)t3;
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
		ebx = saved_position;
		eax_2 = saved_position;
		f1 = x87_round((double)Vector3_y(ebx) * x87_float(stack));
		t5 = x87_round((double)Vector3_z(ebx) * x87_float(stack));
		Vector3_x(eax_2) = (float)x87_round((double)Vector3_x(ebx) * x87_float(stack));
		Vector3_y(eax_2) = (float)f1;
		Vector3_z(eax_2) = (float)t5;
	}
}

/* Takes a point for a MaintainDistSteering when the way to it and the way from it to the other object
   are clear (EntityLineOfSightClear): stores it and hands back 1. */
void MaintainDistSteeringTryPoint(uint32_t start_position, uint32_t arg0, uint32_t arg1, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_steering)
{
	uint32_t steering = *p_steering;
	uint32_t eax = 0, to_position = 0;
	uint32_t saved_arg1 = 0;

	saved_arg1 = arg1;
	eax = Steering_entity(steering);
	to_position = arg0;
	EntityLineOfSightClear(start_position, to_position, eax, eax, 0u, 0u, &eax, p_ebx, p_ebp, &steering);
	if (eax != 0u)
	{
		EntityLineOfSightClear(start_position, saved_arg1, MEM32(steering), MEM32(steering + 8u), 0u, 0u, &eax, p_ebx, p_ebp, &steering);
		if (eax != 0u)
		{
			MEM32(steering + 0x10u) = Vector3_x_BITS(start_position);
			MEM32(steering + 0x14u) = Vector3_y_BITS(start_position);
			MEM32(steering + 0x18u) = Vector3_z_BITS(start_position);
			eax = 1u;
			*p_eax = eax;
			*p_steering = steering;
			return;
		}
	}
	eax = 0u;
	*p_eax = eax;
	*p_steering = steering;
}

/* Picks where a MaintainDistSteering goes: ends it when the other object is 3 radii away or more; else
   the point 3 radii behind the entity when the other can be seen from there, else one to either side
   (turn_side 0, 1, -1), and gives up when none will do. */
void MaintainDistSteeringPickPoint(uint32_t eax)
{
	uint32_t arg0 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, stack_64 = 0, stack_68 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	esi = eax;
	eax_2 = MEM32(esi);
	g_esp = g_esp - 0x54u;
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		ebp = eax_2;
	}
	else
		ebp = GameObjectLastObject;
	eax_2 = MEM32(esi + 8u);
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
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
	edi = ebp + 8u;
	MEM32(g_esp + 4u) = MEM32(ebp + 0xCu);
	f0_2 = VectorDistance(edi, g_esp);
	if (f0_2 >= x87_float(stack_68))
		SteeringFinish(MEM32(ebp + 0xA0u), esi, 0u, 1u, 1u, &ignored_3, &ignored);
	EntityGetForward(g_esp + 0x48u, ebx, &ebx, &ebp);
	EntityGetForward(g_esp + 0x24u, ebp, &ebx, &ebp);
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
	arg0 = edi;
	MaintainDistSteeringTryPoint(g_esp + 0x18u, arg0, g_esp, &eax_2, &ebx, &ebp, &esi);
	if (eax_2 != 0u)
	{
		g_esp = g_esp + 0x54u;
		return;
	}
	Vector3BuildBasis(g_esp + 0x24u, g_esp + 0x3Cu, g_esp + 0x30u);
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
	MaintainDistSteeringTryPoint(g_esp + 0x18u, edx, g_esp, &eax_2, &ebx, &ebp, &esi);
	if (eax_2 != 0u)
	{
		MEM32(esi + 0x1Cu) = 1u;
		g_esp = g_esp + 0x54u;
		return;
	}
	VectorScale(g_esp + 0xCu, g_esp + 0x30u, stack);
	edi = ebp + 8u;
	VectorAdd(g_esp + 0x18u, edi, g_esp + 0xCu);
	arg0 = edi;
	MaintainDistSteeringTryPoint(g_esp + 0x18u, arg0, g_esp, &eax_2, &ebx, &ebp, &esi);
	if (eax_2 != 0u)
	{
		MEM32(esi + 0x1Cu) = 0xFFFFFFFFu;
		g_esp = g_esp + 0x54u;
		return;
	}
	SteeringFinish(MEM32(ebp + 0xA0u), esi, 0u, 0u, 1u, &ignored_3, &ignored);
	g_esp = g_esp + 0x54u;
}

/* Frees the timers a component owns but no longer lists in its timers. */
void ObjectGroupComponentReleaseUnusedTimers(uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	ebx = object_handle;
	esi = 0x10u;
	do
	{
		eax = TimerGet(esi);
		edi = eax;
		if (edi != 0u)
		{
			eax = MissionTimer_allocated(edi);
			if (eax == ebx)
			{
				if (eax != GameObjectLastHandle)
					GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
				else
					eax = GameObjectLastObject;
				if (eax == 0u)
					MissionTimer_allocated(edi) = 0u;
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
						MissionTimer_allocated(edi) = 0u;
				}
			}
		}
		esi++;
	} while ((int32_t)esi < 0x50);
}

/* Puts an item, and its model, where a transform says. */
void ItemSetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = saved_transform;
	Item_position_BITS(eax)[0] = MEM32(ecx + 0x24u);
	Item_position_BITS(eax)[1] = MEM32(ecx + 0x28u);
	Item_position_BITS(eax)[2] = MEM32(ecx + 0x2Cu);
	edx = eax + 0xCu;
	Item_rotation_BITS(eax)[0] = MEM32(ecx);
	Item_rotation_BITS(eax)[1] = MEM32(ecx + 4u);
	esi = eax + 0x18u;
	Item_rotation_BITS(eax)[2] = MEM32(ecx + 8u);
	Item_rotation_BITS(eax)[3] = MEM32(ecx + 0xCu);
	Item_rotation_BITS(eax)[4] = MEM32(ecx + 0x10u);
	Item_rotation_BITS(eax)[5] = MEM32(ecx + 0x14u);
	Item_rotation_BITS(eax)[6] = MEM32(ecx + 0x18u);
	Item_rotation_BITS(eax)[7] = MEM32(ecx + 0x1Cu);
	Item_rotation_BITS(eax)[8] = MEM32(ecx + 0x20u);
	eax = Item_scene(eax);
	if (eax != 0u)
		SceneObjectSetTransform(eax, esi, edx);
}

/* Writes an item's transform, taken from its model. */
void GameObjectGetTransformInto(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = saved_transform;
	vcSceneObjectGetTransform(MEM32(eax + 0x54u), ecx, ecx + 0x24u);
}

/* Lets go of an item that was carried: detaches its model, keeps where that left it and the time its
   fall counts from. */
void SceneObjectAttach(uint32_t object, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, esi = 0;
	uint32_t saved_time = 0;

	saved_time = time;
	eax = data;
	esi = object;
	MEM32(eax) = 1u;
	vcSceneObjectAttach(Item_scene(esi), 0u, 0xFFFFFFFFu);
	vcSceneObjectGetTransform(Item_scene(esi), esi + 0x18u, esi + 0xCu);
	Item_attach_time(esi) = saved_time;
}

/* Whether a handle names an item that is not destroyed. */
void ItemIsAlive(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_edx)
{
	uint32_t eax = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, p_ecx, p_edx);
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
	uint32_t eax = 0, ebx = 0, esi = 0;
	double f0 = 0;

	esi = object;
	eax = Item_spec(esi);
	Item_flags(esi) = 0u;
	f0 = FLOAT_AT(ItemSpec_hit_points(eax));
	eax = data;
	Item_hit_points(esi) = (float)f0;
	Item_present(esi) = ItemStart_start_state(eax);
	Item_present_at_start(esi) = ItemStart_start_state(eax);
	Item_attach_time(esi) = 0u;
	Item_motions(esi) = 0u;
	Item_attach_offset_BITS(esi)[0] = 0u;
	Item_attach_offset_BITS(esi)[1] = 0u;
	Item_attach_offset_BITS(esi)[2] = 0u;
	Item_position_BITS(esi)[0] = ItemStart_position_BITS(eax)[0];
	Item_position_BITS(esi)[1] = ItemStart_position_BITS(eax)[1];
	Item_position_BITS(esi)[2] = ItemStart_position_BITS(eax)[2];
	ebx = esi + 0x18u;
	MatrixSetEulerAngles(ebx, ItemStart_angles_BITS(eax)[0], ItemStart_angles_BITS(eax)[1], ItemStart_angles_BITS(eax)[2]);
	SceneObjectSetTransform(Item_scene(esi), ebx, esi + 0xCu);
	vcSceneObjectChangeFlags(Item_scene(esi), 0u, 4u);
	vcSceneObjectSetCollisionGroups(Item_scene(esi), 0x20u);
}

/* Takes a hit's damage off a munitions crate; when its hit points run out it blasts what is around (when
   its flags say so), and answers 1. */
void ZenCratesMunitionsPickupTakeDamage(uint32_t ebp, uint32_t object, uint32_t time, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_edi)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0;
	double f0 = 0;

	ecx = object;
	g_esp = g_esp - 8u;
	if (FLOAT_AT(ecx + 0x48u) < 0.0f)
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		*p_eax = eax;
		return;
	}
	f0 = x87_round(FLOAT_AT(ecx + 0x48u) - FLOAT_AT(time + 8u));
	MEMF(ecx + 0x48u) = (float)f0;
	if (!(f0 < 0.0f))
	{
		eax = 0u;
		g_esp = g_esp + 8u;
		*p_eax = eax;
		return;
	}
	if ((MEM8(ecx + 8u) & 4u) != 0u)
	{
		esi = MEM32(MEM32(ecx) + 0xCu);
		edx = 0u;
		if (esi != 0u)
		{
			eax = esi;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 4u) = edx;
			esi = MEM32(MEM32(eax + 4u));
			GameObjectsSendRadialMessage(edx, edx, ecx + 0xCu, MEM32(MEM32(eax)), esi, MEM32(MEM32(eax + 8u)), g_esp, edx, edx, &ignored, p_ebx, &ebp, &esi, p_edi);
		}
	}
	eax = 1u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
}

/* Plays on an item's model the motion that fits its flags, of those in Item.motions, unless it is
   playing already. */
uint32_t ItemStartMotion(uint32_t ebp, uint32_t edi, uint32_t object)
{
	uint8_t ecx = 0;
	uint32_t eax = 0, ebx = 0, ecx_2 = 0, edx = 0, esi = 0;
	uint32_t stack_C = 0, stack = 0, stack_14 = 0, saved_ecx = 0, saved_ecx_2 = 0, stack_20 = 0;
	uint8_t t1 = 0;

	esi = object;
	eax = MotionListFindFreeSlot(Item_scene(esi));
	ebx = 0x3F800000u;
	if (eax == 0u)
	{
		eax = MotionListCreateEntry(Item_scene(esi), eax);
		MotionListEntry_motion(eax) = MEM32(Item_motions(esi));
		MotionListEntry_second_motion(eax) = MEM32(Item_motions(esi));
		MotionListEntry_flags(eax) = 0x25u;
		MotionListEntry_weight_BITS(eax) = ebx;
	}
	ecx = (uint8_t)Item_flags(esi);
	if ((ecx & 2u) == 0u)
	{
		edx = MotionListEntry_motion(eax);
		t1 = ecx & 8u;
		ecx_2 = Item_motions(esi);
		if (t1 == 0u)
			ecx_2 = MEM32(ecx_2);
		else
			ecx_2 = MEM32(ecx_2 + 8u);
		if (edx != ecx_2)
		{
			stack_C = 0u;
			stack = 0x25u;
			stack_14 = 0xFAu;
			saved_ecx = ecx_2;
			saved_ecx_2 = ecx_2;
			stack_20 = Item_scene(esi);
			eax = ObjectMotionStart(stack_20, saved_ecx_2, saved_ecx, stack_14, stack, stack_C);
		}
	}
	else
	{
		ecx_2 = MEM32(Item_motions(esi) + 4u);
		if (MotionListEntry_motion(eax) != ecx_2)
		{
			stack_C = 0u;
			stack = 0x25u;
			stack_14 = 0xFAu;
			saved_ecx = ecx_2;
			saved_ecx_2 = ecx_2;
			stack_20 = Item_scene(esi);
			eax = ObjectMotionStart(stack_20, saved_ecx_2, saved_ecx, stack_14, stack, stack_C);
			MotionListEntry_speed_BITS(eax) = ebx;
			MEM32(eax + 0x18u) = 0u;
			LinkedObjectUnload(edi, Item_scene(esi), &eax, &ebp);
			return eax;
		}
	}
	MotionListEntry_speed_BITS(eax) = ebx;
	MEM32(eax + 0x18u) = 0u;
	LinkedObjectUnload(edi, Item_scene(esi), &eax, &ebp);
	return eax;
}

/* Hangs an item that is not lying in the world on one of an entity's attach points, places its model
   there and remembers who carries it. */
void GameObjectCreateAttachedSceneObject(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_1FFFF8 = 0, saved_object = 0;

	saved_object = object;
	stack_1FFFF8 = data;
	ebx = stack_1FFFF8;
	eax = AttachSceneObjectData_owner(ebx);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	esi = saved_object;
	stack_1FFFF8 = eax;
	AttachSceneObjectData_done(ebx) = 0u;
	if (Item_present(esi) == 0u)
	{
		edi = esi + 0xCu;
		Item_present_at_start(esi) = AttachSceneObjectData_owner(ebx);
		ebp = esi + 0x18u;
		SceneObjectGetAttachedTransform(MEM32(stack_1FFFF8 + 0x194u), AttachSceneObjectData_slot(ebx), ebp, edi, &ignored_3, &ignored);
		vcTransformPoint(edi, ebp, esi + 0x3Cu, edi);
		SceneObjectSetTransform(Item_scene(esi), ebp, edi);
		edi = stack_1FFFF8;
		eax = ObjectGetAttachPointBone(Entity_model(edi), AttachSceneObjectData_slot(ebx));
		vcSceneObjectAttach(Item_scene(esi), Entity_model(edi), eax);
		AttachSceneObjectData_done(ebx) = 1u;
	}
}

/* The nearest item on show within reach of a point, its own radius counted in; 0 for none. The guardian
   picks up with it. */
uint32_t ItemFindNearestWithinRange(uint32_t position, uint32_t range)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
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
							GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
							edi = eax;
						}
						else
							edi = GameObjectLastObject;
						if ((MEM8(edi + 8u) & 1u) == 0u)
						{
							eax = vcSceneObjectGetFlags(MEM32(edi + 0x54u));
							if ((eax & 4u) == 0u)
							{
								stack = edi + 0xCu;
								ebx = saved_position;
								ecx = stack;
								f0 = x87_round((double)Vector3_x(ebx) - FLOAT_AT(ecx));
								f1 = x87_round((double)Vector3_y(ebx) - FLOAT_AT(ecx + 4u));
								f2 = x87_round((double)Vector3_z(ebx) - FLOAT_AT(ecx + 8u));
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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack_A0 = 0, stack_A4 = 0, saved_time_ms = 0, saved_own_handle = 0;
	double f0 = 0, f0_2 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x9Cu;
	saved_own_handle = own_handle;
	saved_time_ms = time_ms;
	esi = object;
	eax = MEM32(esi + 0x50u);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		ebp = eax;
	}
	else
		ebp = GameObjectLastObject;
	ecx = MEM32(esi + 0x58u);
	ebx = 0u;
	edx = MEM32(esi + 8u) & ~8u;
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
	MEM32(esi + 8u) = edx;
	eax = edx;
	if ((ecx != 0u || (eax & 0x10u) != 0u) && (eax & 3u) == 0u)
	{
		edi = esi + 0xCu;
		LevelTerrainGetHeight(edi, &eax, &ebx, &ebp, &esi, &f0);
		stack_A4 = float_to_bits((float)f0);
		t1 = -1.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 == t1 || MEM32(esi + 0x54u) == ebx)
		{
			g_esp = g_esp + 0x9Cu;
			return eax;
		}
		MEM32(g_esp + 0x68u) = 0x3F800000u;
		MEM32(g_esp + 0x6Cu) = 0u;
		MEM32(g_esp + 0x70u) = 0u;
		OrthonormalBasisBuildFromDirection(g_esp + 0xCu, g_esp + 0x68u, &ignored_3, &ignored, &ebp);
		if (!(FLOAT_AT(esi + 0x10u) < x87_float(stack_A4)))
		{
			eax = MEM32(esi + 0x20u);
			edx = MEM32(esi + 0x38u);
			MEM32(esi + 8u) = MEM32(esi + 8u) | 8u;
			ecx = MEM32(esi + 0x2Cu);
			MEM32(g_esp + 0x30u) = eax;
			eax = MEM32(esi);
			MEM32(g_esp + 0x34u) = ecx;
			MEM32(g_esp + 0x38u) = edx;
			VectorScale(g_esp + 0x30u, g_esp + 0x30u, MEM32(MEM32(eax + 8u)));
			edx = saved_time_ms - MEM32(esi + 0x58u);
			stack_A0 = edx;
			f0_2 = (double)(int32_t)stack_A0;
			if ((int32_t)edx < 0)
				f0_2 = x87_round(f0_2 + 4.2949673e+09f);
			stack_A0 = float_to_bits((float)x87_round(f0_2 * 0.001f));
			VectorScaleAdd(g_esp, edi, g_esp + 0x30u, stack_A0, &ignored_3, &ignored);
			f0 = LevelGravityGet();
			if (f0 != 0.0f)
				VectorScaleAdd(g_esp, g_esp, g_esp + 0x74u, float_to_bits((float)x87_round(x87_float(stack_A0) * x87_float(stack_A0))), &ignored_3, &ignored);
			ecx = VectorSubtract(g_esp + 0x8Cu, g_esp, edi);
			VectorNormalize(ecx, g_esp + 0x8Cu, &ignored_3, &ebx, &ebp, &ignored64);
			ecx = MEM32(esi + 0x10u);
			edx = MEM32(esi + 0x14u);
			MEM32(g_esp + 0x80u) = MEM32(edi);
			MEM32(g_esp + 0x84u) = ecx;
			MEM32(g_esp + 0x88u) = edx;
			if ((saved_own_handle & 0x3F800u) == 0x800u)
				MEMF(g_esp + 0x84u) = (float)x87_round(FLOAT_AT(g_esp + 0x84u) + 1.01719f);
			if (ebp != ebx)
				vcSceneObjectChangeFlags(MEM32(ebp + 0x194u), 0x10u, ebx);
			f0 = VectorDistance(g_esp, edi);
			MEMF(g_esp + 0x98u) = (float)f0;
			MEM32(g_esp + 0x3Cu) = MEM32(esi + 0x54u);
			MEM32(g_esp + 0x44u) = 0xF04u;
			SceneHitTreeRaycast(g_esp + 0x80u, ebx, g_esp + 0x3Cu, &eax, &ignored);
			if (eax != 0u)
			{
				ecx = MEM32(g_esp + 0x60u);
				edx = MEM32(g_esp + 0x64u);
				MEM32(g_esp) = MEM32(g_esp + 0x5Cu);
				t2 = FLOAT_AT(g_esp + 0x60u);
				MEM32(g_esp + 4u) = ecx;
				MEM32(g_esp + 8u) = edx;
				eax = MEM32(esi + 8u);
				if (!(x87_round(x87_float(stack_A4) + 0.0001f) > t2))
					MEM32(esi + 8u) = eax | 0x10u;
				else
				{
					MEM32(esi + 8u) = eax & ~0x10u;
					MEM32(g_esp + 4u) = stack_A4;
				}
				eax = MEM32(esi + 8u) & ~8u;
				MEM32(esi + 0x58u) = ebx;
				MEM32(esi + 8u) = eax;
			}
			if (ebp != ebx)
				vcSceneObjectChangeFlags(MEM32(ebp + 0x194u), ebx, 0x10u);
			eax = MEM32(g_esp + 4u);
			ecx = MEM32(g_esp + 8u);
			MEM32(edi) = MEM32(g_esp);
			edx = MEM32(g_esp + 0xCu);
			MEM32(esi + 0x10u) = eax;
			MEM32(esi + 0x18u) = edx;
			edx = MEM32(g_esp + 0x14u);
			MEM32(esi + 0x14u) = ecx;
			MEM32(esi + 0x1Cu) = MEM32(g_esp + 0x10u);
			ecx = MEM32(g_esp + 0x18u);
			MEM32(esi + 0x20u) = edx;
			edx = MEM32(g_esp + 0x1Cu);
			MEM32(esi + 0x24u) = ecx;
			ecx = MEM32(g_esp + 0x20u);
			MEM32(esi + 0x28u) = edx;
			edx = MEM32(g_esp + 0x24u);
			eax = MEM32(esi + 0x54u);
			MEM32(esi + 0x2Cu) = ecx;
			ecx = MEM32(g_esp + 0x28u);
			MEM32(esi + 0x30u) = edx;
			edx = MEM32(g_esp + 0x2Cu);
			MEM32(esi + 0x34u) = ecx;
			MEM32(esi + 0x38u) = edx;
			eax = SceneObjectSetTransform(eax, esi + 0x18u, edi);
			g_esp = g_esp + 0x9Cu;
			return eax;
		}
		ecx = MEM32(g_esp + 0xCu);
		MEM32(esi + 0x1Cu) = MEM32(g_esp + 0x10u);
		edx = MEM32(g_esp + 0x18u);
		MEM32(esi + 0x10u) = stack_A4;
		eax = esi + 0x18u;
		MEM32(eax) = ecx;
		ecx = MEM32(g_esp + 0x14u);
		MEM32(esi + 0x24u) = edx;
		edx = MEM32(g_esp + 0x20u);
		MEM32(esi + 0x20u) = ecx;
		ecx = MEM32(g_esp + 0x1Cu);
		MEM32(esi + 0x2Cu) = edx;
		edx = MEM32(g_esp + 0x28u);
		MEM32(esi + 0x28u) = ecx;
		ecx = MEM32(g_esp + 0x24u);
		MEM32(esi + 0x34u) = edx;
		edx = MEM32(esi + 0x54u);
		MEM32(esi + 0x30u) = ecx;
		ecx = MEM32(g_esp + 0x2Cu);
		MEM32(esi + 0x58u) = ebx;
		MEM32(esi + 0x38u) = ecx;
		SceneObjectSetTransform(edx, eax, edi);
		eax = MEM32(esi + 8u) & ~0x10u;
		MEM32(esi + 8u) = eax;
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
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, saved_eax = 0, stack_200000 = 0;
	uint32_t t1 = 0;

	stack_200000 = candidate_handle;
	eax = stack_200000;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
				GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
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
				eax = GameObjectHandleIsValid(edi);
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
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_direction = 0, saved_flags = 0, saved_bounds = 0, saved_index = 0;

	saved_index = index;
	saved_bounds = bounds;
	saved_flags = flags;
	saved_direction = direction;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
		return 0u;
	ecx = saved_index;
	if (ecx >= 0x10u)
		return 0u;
	eax += ecx * 0x4Cu;
	if (MEM32(eax + 0xF0u) == 0u)
		return 0u;
	ecx = saved_bounds;
	LevelBox_min_x_BITS(ecx) = MEM32(eax + 0xD8u);
	LevelBox_min_y_BITS(ecx) = MEM32(eax + 0xDCu);
	LevelBox_min_z_BITS(ecx) = MEM32(eax + 0xE0u);
	LevelBox_max_x_BITS(ecx) = MEM32(eax + 0xE4u);
	LevelBox_max_y_BITS(ecx) = MEM32(eax + 0xE8u);
	LevelBox_max_z_BITS(ecx) = MEM32(eax + 0xECu);
	ecx = saved_flags;
	if (ecx != 0u)
		MEM32(ecx) = MEM32(eax + 0xF0u);
	ecx = saved_direction;
	Vector3_x_BITS(ecx) = MEM32(eax + 0xF4u);
	Vector3_y_BITS(ecx) = MEM32(eax + 0xF8u);
	Vector3_z_BITS(ecx) = MEM32(eax + 0xFCu);
	return 1u;
}

/* A collision volume node's start: gives its volume a box of 50 on each side, its collision groups (8
   when none) and the node as its user. */
void GameObjectSceneObjectSetBoundsAndUser(uint32_t eax, uint32_t esi, uint32_t edi)
{
	uint32_t eax_2 = 0;

	g_esp = g_esp - 0x18u;
	NodeInitFromStart(edi, eax);
	eax_2 = CollisionVolumeNode_volume(esi);
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	MEM32(g_esp) = 0xC1C80000u;
	MEM32(g_esp + 4u) = 0xC1C80000u;
	MEM32(g_esp + 8u) = 0xC1C80000u;
	MEM32(g_esp + 0xCu) = 0x41C80000u;
	MEM32(g_esp + 0x10u) = 0x41C80000u;
	MEM32(g_esp + 0x14u) = 0x41C80000u;
	vcVolumeObjectSetHitBounds(eax_2, g_esp);
	vcSceneObjectChangeFlags(CollisionVolumeNode_volume(esi), 0u, 0x10u);
	if (CollisionVolumeNode_collision_flags(esi) == 0u)
		CollisionVolumeNode_collision_flags(esi) = 8u;
	eax_2 = CollisionVolumeNode_collision_flags(esi);
	if ((eax_2 & 8u) != 0u)
	{
		vcSceneObjectSetCollisionGroups(CollisionVolumeNode_volume(esi), 8u);
		CollisionVolumeNode_collision_flags(esi) = 8u;
	}
	else
		vcSceneObjectSetCollisionGroups(CollisionVolumeNode_volume(esi), eax_2);
	vcSceneObjectSetUser(CollisionVolumeNode_volume(esi), edi);
	g_esp = g_esp + 0x18u;
}

/* Draws a collision volume's box in red, where and as the node is. */
void CollisionVolumeNodeDraw(uint32_t object, uint32_t ebp)
{
	uint32_t esi = 0, ignored = 0, ignored_2 = 0;

	esi = object;
	g_esp = g_esp - 0x18u;
	SceneObjectGetBounds(CollisionVolumeNode_volume(esi), g_esp);
	IndexedLineListDrawTransformed(g_esp, 0xFFFF0000u, esi + 0x88u, esi + 0x7Cu, &ignored, &ignored_2, &ebp);
	g_esp = g_esp + 0x18u;
}

/* A sound node's destruction: destroys what is under it, takes its sound out of the quadtree or stops
   it, and releases it. */
void GameObjectReleaseSceneObject(uint32_t eax, uint32_t edx, uint32_t object)
{
	uint32_t eax_2 = 0, ignored = 0;
	uint32_t stack = 0;

	NodeDestroySubtree(eax, &ignored, &edx);
	eax_2 = SoundNode_sound(object);
	if (eax_2 != vcObjectCacheHandle)
	{
		if (eax_2 == 0u || (eax_2 & ~0xFFFFFFu) != 0u)
		{
			stack = SoundNode_sound(object);
			vcObjectRelease(stack);
			return;
		}
		vcObjectCacheHandle = eax_2;
		edx = vcClassByType(eax_2 >> 16);
		eax_2 = MEM32((eax_2 & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
		vcObjectCacheData = eax_2;
	}
	else
		eax_2 = vcObjectCacheData;
	if (eax_2 == 0u)
	{
		stack = SoundNode_sound(object);
		vcObjectRelease(stack);
		return;
	}
	if ((MEM8(eax_2 + 4u) & 1u) == 0u)
	{
		ObjectStopSoundChannelBuffer(edx, SoundNode_sound(object));
		stack = SoundNode_sound(object);
		vcObjectRelease(stack);
		return;
	}
	ObjectRemoveFromQuadtree(SoundNode_sound(object));
	stack = SoundNode_sound(object);
	vcObjectRelease(stack);
}

/* Gives an effect node another particle system, releasing the one it had. */
void GameObjectSetSceneObject(uint32_t object_handle, uint32_t scene_object)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_scene_object = 0;

	saved_scene_object = scene_object;
	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	vcObjectRelease(MEM32(esi + 0xD0u));
	eax = vcObjectAddRef(saved_scene_object);
	MEM32(esi + 0xD0u) = eax;
	GameObjectSendSetOrToggleState(edi, 0u, &ignored_3, &esi);
	GameObjectSendSetOrToggleState(edi, 0u, &ignored_3, &esi);
}

/* Draws an effect node in the editor: its scene object's bounds in red, the box of its particle system's
   size in green and the facing arrow. */
void EffectNodeDraw(uint32_t object, uint32_t edi, uint32_t node_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_node_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_node_handle = node_handle;
	GameObjectSendMessageToChildren(node_handle, edi, &ignored, &ignored_2);
	vcSceneObjectGetBounds(EffectNode_effect(object), g_esp);
	ebx = object + 0x7Cu;
	ebp = object + 0x88u;
	IndexedLineListDrawTransformed(g_esp, 0xFFFF0000u, ebp, ebx, &ignored, &ignored_2, &ebp);
	eax = EffectNode_effect(object);
	if (eax == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * -0.5);
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * -0.5);
		MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * -0.5);
		MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * 0.5);
		MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * 0.5);
		MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * 0.5);
		IndexedLineListDrawTransformed(g_esp, 0xFF00B400u, ebp, ebx, &ignored, &ignored_2, &ebp);
		NodeDrawFacingArrow(saved_node_handle, g_esp, 0xFFFF0000u);
		g_esp = g_esp + 0x18u;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
	{
		eax = 0u;
		MEMF(g_esp) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * -0.5);
		MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * -0.5);
		MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * -0.5);
		MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * 0.5);
		MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * 0.5);
		MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * 0.5);
		IndexedLineListDrawTransformed(g_esp, 0xFF00B400u, ebp, ebx, &ignored, &ignored_2, &ebp);
		NodeDrawFacingArrow(saved_node_handle, g_esp, 0xFFFF0000u);
		g_esp = g_esp + 0x18u;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	MEMF(g_esp) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * -0.5);
	MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * -0.5);
	MEMF(g_esp + 8u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * -0.5);
	MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(eax + 0xF4u) * 0.5);
	MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(eax + 0xF8u) * 0.5);
	MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(eax + 0xFCu) * 0.5);
	IndexedLineListDrawTransformed(g_esp, 0xFF00B400u, ebp, ebx, &ignored, &ignored_2, &ebp);
	NodeDrawFacingArrow(saved_node_handle, g_esp, 0xFFFF0000u);
	g_esp = g_esp + 0x18u;
}

/* An effect node's answer to being copied: gives the copy a clone of its particle system and the same
   placement. */
void GameObjectCloneSceneObject(uint32_t source, uint32_t ebx, uint32_t edi, uint32_t source_handle)
{
	uint32_t eax = 0, esi = 0;
	uint32_t saved_source_handle = 0;

	saved_source_handle = source_handle;
	eax = vcObjectClone(EffectNode_effect(source));
	esi = eax;
	if (esi != 0u)
	{
		GameObjectSetSceneObject(MEM32(edi), esi);
		vcObjectRelease(esi);
	}
	GameObjectCopyPlacement(ebx, saved_source_handle, MEM32(edi), &esi, &edi);
}

/* What a PointNode is a point of (PointNode.kind); PlayerRespawnUnit looks for the multiplayer spawn
   points (kind 7) with it. */
uint32_t PointNodeGetKind(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return MEM32(eax + 0xD0u);
	}
	return MEM32(GameObjectLastObject + 0xD0u);
}

/* Makes a PointNode one of a spline's control points: kind 0, index which point; sets its flag 0x80000. */
void PointNodeSetSplinePoint(uint32_t object_handle, uint32_t spline)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_spline = 0;

	saved_spline = spline;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	PointNode_target_index(eax) = saved_spline;
	ecx = Node_flags(eax) | 0x80000u;
	PointNode_kind(eax) = 0;
	Node_flags(eax) = ecx;
}

/* Makes a PointNode the marker of a spline control point's handle: which point, and which side (0 in, 1
   out). */
void GameObjectSetSplineKindWithData(uint32_t object_handle, uint32_t spline, uint32_t data)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_data = 0, saved_spline = 0;

	saved_spline = spline;
	saved_data = data;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	PointNode_target_index(eax) = saved_spline;
	ecx = Node_flags(eax) | 0x80000u;
	PointNode_kind(eax) = 1;
	PointNode_handle_side(eax) = saved_data;
	Node_flags(eax) = ecx;
}

/* Makes a PointNode one of a path's points: kind 2, index which point. */
uint32_t PointNodeSetPathPoint(uint32_t edx, uint32_t object_handle, uint32_t path)
{
	uint32_t eax = 0, edx_2 = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_path = 0;

	saved_path = path;
	eax = object_handle;
	if (eax == GameObjectLastHandle)
	{
		eax = GameObjectLastObject;
		PointNode_target_index(eax) = path;
		PointNode_kind(eax) = 2;
		return edx;
	}
	GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	edx_2 = saved_path;
	PointNode_target_index(eax) = edx_2;
	PointNode_kind(eax) = 2;
	return edx_2;
}

/* Makes a PointNode the marker of one of a CiviliansNode's lanes: kind 6, index which lane. */
void PointNodeSetCivilianLane(uint32_t object_handle, uint32_t entry_index)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry_index = 0;

	saved_entry_index = entry_index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		PointNode_target_index(eax) = saved_entry_index;
		PointNode_kind(eax) = 6;
		return;
	}
	eax = GameObjectLastObject;
	PointNode_target_index(eax) = entry_index;
	PointNode_kind(eax) = 6;
}

/* The node a PointNode is a point of: its parent, or its parent's parent for a spline handle (a child of
   its control point); 0 for a kind over 7. */
uint32_t PointNodeGetOwner(uint32_t node_handle)
{
	uint32_t eax = 0, ecx = 0, ignored = 0, ignored_2 = 0;
	uint32_t jump_target = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = MEM32(eax + 0xD0u);
	if (ecx > 7u)
		return 0u;
	jump_target = MEM32(MEM8(ecx + 0xDC38Cu) * 4u + 0xDC384u);
	switch (jump_target)
	{
	case 0x0DC355u:
		eax = MEM32(eax + 0xB8u);
		if (eax == GameObjectLastHandle)
			return MEM32(GameObjectLastObject + 0xB8u);
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return MEM32(eax + 0xB8u);
	case 0x0DC378u:
		return MEM32(eax + 0xB8u);
	}
	unreachable();
}

/* The case of PointNodeGetOwner for a spline handle: the parent of its parent. */
uint32_t PointNodeGetOwnerOfHandleTail(uint32_t object)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = Node_parent(object);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		return Node_parent(eax);
	}
	return Node_parent(GameObjectLastObject);
}

/* The case of PointNodeGetOwner for the other kinds: the node's parent. */
uint32_t PointNodeGetOwnerParentTail(uint32_t object)
{
	return Node_parent(object);
}

/* A PointNode's draw: by its kind, outlines the point and its number and has its owner
   (PointNodeGetOwner) draw itself, with a spline handle's line, a path point's graph links or a
   civilians lane's box. */
void PointNodeDraw(uint32_t eax, uint32_t ecx, uint32_t edi, uint32_t sender)
{
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_98 = 0, stack_9C = 0, stack_A0 = 0, stack_A4 = 0, saved_ebp = 0, stack_AC = 0;
	double f0 = 0;

	ebp = sender;
	esi = ecx;
	ebx = eax;
	g_esp = g_esp - 0x84u;
	eax_2 = PointNodeGetOwner(esi);
	eax_2 = NodeGetOwnPart(eax_2);
	MEM32(g_esp + 0x14u) = eax_2;
	MEM32(g_esp + 0x30u) = 0u;
	MEM32(g_esp + 0x34u) = 0x3F800000u;
	MEM32(g_esp + 0x38u) = 0u;
	MEM32(g_esp + 0x3Cu) = 0x3F800000u;
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x44u) = 0u;
	if (ebp != 0u)
	{
		GameObjectSendMessageToChildren(esi, edi, &ignored, &ignored_2);
		if ((uint32_t)PointNode_kind(ebx) == 2u && (MEM8(MEM32(g_esp + 0x14u) + 0x2Cu) & 1u) != 0u)
		{
			stack = PointNode_target_index(ebx);
			eax_2 = PointNodeGetOwner(esi);
			eax_2 = EntityListContainsPair(eax_2, stack);
			if (eax_2 == 0u)
			{
				ebp = ebx + 0x7Cu;
				NodeDrawCircle(esi, ebp, 0x40A00000u, 0xFF00u, g_esp + 0x30u, &ignored, &ignored_2);
				NodeDrawCircle(esi, ebp, 0x40A00000u, 0xFF00u, g_esp + 0x3Cu, &ignored, &ignored_2);
			}
		}
		eax_2 = PointNode_kind(ebx);
		if (eax_2 == 0u || eax_2 == 2u || eax_2 == 3u || eax_2 == 4u || eax_2 == 5u)
		{
			ebp = ebx + 0x7Cu;
			MEM32(g_esp) = 0u;
			MEM32(g_esp + 4u) = 0x3F800000u;
			MEM32(g_esp + 8u) = 0u;
			NodeDrawCircle(esi, ebp, 0x40400000u, 0xFF0000FFu, g_esp, &ignored, &ignored_2);
			MEM32(g_esp) = 0x3F800000u;
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 8u) = 0u;
			NodeDrawCircle(esi, ebp, 0x40400000u, 0xFF0000FFu, g_esp, &ignored, &ignored_2);
			CameraProjectToScreen(MEM32(edi), ebp, g_esp + 0xCu, g_esp + 0x10u, &ignored, &ebp);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetScale_entry, 0x000DCB70u, 1, 0x3F800000u);
			x87_pop();
			x86_call(vcTextSetSize_entry, 0x000DCB7Cu, 1, 0x41800000u);
			x87_pop();
			eax_2 = x86_call(vcFormat_entry, 0x000DCB90u, 2, DecimalFormat_VA, PointNode_target_index(ebx) + 1u);
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 4.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 3.0)), 0xFF373737u, eax_2);
			eax_2 = x86_call(vcFormat_entry, 0x000DCBCEu, 2, DecimalFormat_VA, PointNode_target_index(ebx) + 1u);
			vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 3.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 2.0)), 0xFFFFFFFFu, eax_2);
			ebx = PointNode_kind(ebx);
			MEM32(g_esp + 0x18u) = 0xBFC00000u;
			MEM32(g_esp + 0x1Cu) = 0xBFC00000u;
			MEM32(g_esp + 0x20u) = 0xBFC00000u;
			MEM32(g_esp + 0x24u) = 0x3FC00000u;
			MEM32(g_esp + 0x28u) = 0x3FC00000u;
			MEM32(g_esp + 0x2Cu) = 0x3FC00000u;
			if (ebx == 3u || ebx == 5u)
				NodeDrawFacingArrow(esi, g_esp + 0x18u, 0xFF0000FFu);
			g_esp = g_esp + 0x84u;
			return;
		}
		if (eax_2 != 7u)
		{
			if (eax_2 != 1u)
			{
				if (eax_2 != 6u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				stack = g_esp;
				stack_98 = g_esp + 0x14u;
				stack_9C = g_esp + 0x6Cu;
				stack_A0 = PointNode_target_index(ebx);
				eax_2 = PointNodeGetOwner(esi);
				eax_2 = CiviliansNodeGetLane(eax_2, stack_A0, stack_9C, stack_98, stack);
				if (eax_2 == 0u || MEM32(g_esp + 0x14u) == 0u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				esi = ebx + 0x88u;
				MEM32(g_esp + 0x18u) = 0u;
				MEM32(g_esp + 0x1Cu) = 0u;
				MEM32(g_esp + 0x20u) = 0u;
				IndexedLineListDrawTransformed(g_esp + 0x6Cu, 0xFF00FF00u, esi, g_esp + 0x18u, &ignored, &ignored_2, &ebp);
				if (FLOAT_AT(g_esp) < 0.0001f && FLOAT_AT(g_esp) > -0.0001f && FLOAT_AT(g_esp + 4u) < 0.0001f && FLOAT_AT(g_esp + 4u) > -0.0001f && FLOAT_AT(g_esp + 8u) < 0.0001f && FLOAT_AT(g_esp + 8u) > -0.0001f)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				eax_2 = MEM32(g_esp + 4u);
				ecx_2 = MEM32(g_esp + 8u);
				MEM32(g_esp + 0x54u) = MEM32(g_esp);
				MEM32(g_esp + 0x58u) = eax_2;
				MEM32(g_esp + 0x5Cu) = ecx_2;
				vcBoxCenter(g_esp + 0x6Cu, g_esp + 0x48u);
				f0 = VectorHalfDistance(g_esp + 0x6Cu);
				MEMF(g_esp + 0x60u) = (float)x87_round(f0 * 0.75);
				LineListDrawTransformed(ebp, g_esp + 0x48u, 0xFF00FF00u, 0xFF0000FFu, esi, g_esp + 0x18u);
				g_esp = g_esp + 0x84u;
				return;
			}
			eax_2 = PointNodeGetOwner(esi);
			eax_2 = GameObjectGetType(eax_2);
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
			LineVerticesDrawTransformed(ecx_2, g_esp, 0xFFC864C8u, esi, ebx, &ignored, &ignored_2, &ebp);
			BoundingBoxTransformByMatrix(g_esp + 0x6Cu, g_esp + 0x18u, g_esp + 0x48u, g_esp);
			IndexedLineListDrawTransformed(g_esp + 0x6Cu, 0xFFC864C8u, esi, ebx, &ignored, &ignored_2, &ebp);
			g_esp = g_esp + 0x84u;
			return;
		}
		ebx += 0x7Cu;
		MEM32(g_esp) = 0u;
		MEM32(g_esp + 4u) = 0x3F800000u;
		MEM32(g_esp + 8u) = 0u;
		NodeDrawCircle(esi, ebx, 0x40400000u, 0xFF0000FFu, g_esp, &ignored, &ignored_2);
		MEM32(g_esp) = 0x3F800000u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		NodeDrawCircle(esi, ebx, 0x40400000u, 0xFF0000FFu, g_esp, &ignored, &ignored_2);
		CameraProjectToScreen(MEM32(edi), ebx, g_esp + 0xCu, g_esp + 0x10u, &ignored, &ebp);
		g_esp = g_esp + 0x84u;
		return;
	}
	stack_98 = edi;
	eax_2 = PointNodeGetOwner(esi);
	GameObjectSendMessage(0x2AF8u, ebp, eax_2, stack_98, 0x14u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
	ebp = ebx + 0x7Cu;
	IndexedLineListDrawScaled(edi, ebx + 0x88u, ebp, 0x40000000u, &ignored_2, &ebp);
	eax_2 = PointNode_kind(ebx);
	if (eax_2 != 2u)
	{
		if (eax_2 != 4u)
		{
			if (eax_2 != 5u)
			{
				if (eax_2 != 6u)
				{
					g_esp = g_esp + 0x84u;
					return;
				}
				stack_98 = edi;
				eax_2 = PointNodeGetOwner(esi);
				GameObjectSendMessage(0x2AF8u, Node_parent(ebx), eax_2, stack_98, 0x14u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
				g_esp = g_esp + 0x84u;
				return;
			}
			stack_98 = edi;
			eax_2 = PointNodeGetOwner(esi);
			GameObjectSendMessage(0x2AF8u, Node_parent(ebx), eax_2, stack_98, 0x14u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
			NodeDrawCircle(esi, ebp, 0x40A00000u, 0xFF00FF00u, g_esp + 0x30u, &ignored, &ignored_2);
			NodeDrawCircle(esi, ebp, 0x40A00000u, 0xFF00FF00u, g_esp + 0x3Cu, &ignored, &ignored_2);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetScale_entry, 0x000DC649u, 1, 0x3F800000u);
			x87_pop();
			x86_call(vcTextSetSize_entry, 0x000DC655u, 1, 0x41800000u);
			x87_pop();
			stack_A0 = g_esp + 0x10u;
			stack_A4 = g_esp + 0xCu;
			saved_ebp = ebp;
			stack_AC = MEM32(edi);
		}
		else
		{
			stack_98 = edi;
			eax_2 = PointNodeGetOwner(esi);
			GameObjectSendMessage(0x2AF8u, Node_parent(ebx), eax_2, stack_98, 0x14u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
			NodeDrawCircle(esi, ebp, 0x40A00000u, 0xFFFF0000u, g_esp + 0x30u, &ignored, &ignored_2);
			NodeDrawCircle(esi, ebp, 0x40A00000u, 0xFFFF0000u, g_esp + 0x3Cu, &ignored, &ignored_2);
			vcTextSetFont(NodeLabelFont);
			x86_call(vcTextSetScale_entry, 0x000DC5BCu, 1, 0x3F800000u);
			x87_pop();
			x86_call(vcTextSetSize_entry, 0x000DC5C8u, 1, 0x41800000u);
			x87_pop();
			stack_A0 = g_esp + 0x10u;
			stack_A4 = g_esp + 0xCu;
			saved_ebp = ebp;
			stack_AC = MEM32(edi);
		}
		CameraProjectToScreen(stack_AC, saved_ebp, stack_A4, stack_A0, &ignored, &ebp);
		eax_2 = NodeGetName(esi);
		eax_2 = x86_call(vcFormat_entry, 0x000DC67Bu, 2, StringFormat_VA, eax_2);
		vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 4.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 3.0)), 0xFF373737u, eax_2);
		eax_2 = NodeGetName(esi);
		eax_2 = x86_call(vcFormat_entry, 0x000DC6B8u, 2, StringFormat_VA, eax_2);
		vcTextDraw(float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 3.0)), float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 2.0)), 0xFFFFFFFFu, eax_2);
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
	eax_2 = PointNodeGetOwner(esi);
	eax_2 = PathNodeFindByObjectAndIndex(eax_2, stack);
	ebx = eax_2;
	if (ebx == 0u)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	ebp = 0u;
	if (PathGraphNode_neighbour_count(ebx) <= 0)
	{
		g_esp = g_esp + 0x84u;
		return;
	}
	MEM32(g_esp + 0x14u) = ebx + 0x18u;
	do
	{
		eax_2 = PathGraphNodeGetPosition(MEM32(MEM32(g_esp + 0x14u)), g_esp + 0x18u);
		if (eax_2 != 0u)
		{
			NodeDrawCircle(esi, g_esp + 0x18u, 0x40A00000u, 0xFFFF0000u, g_esp + 0x30u, &ignored, &ignored_2);
			NodeDrawCircle(esi, g_esp + 0x18u, 0x40A00000u, 0xFFFF0000u, g_esp + 0x3Cu, &ignored, &ignored_2);
		}
		eax_2 = PathGraphNode_neighbour_count(ebx);
		ebp++;
		MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x14u) + 4u;
	} while ((int32_t)ebp < (int32_t)eax_2);
	g_esp = g_esp + 0x84u;
}

/* A PointNode's answer to being moved: writes its new place back into what owns it, by its kind (spline
   point or handle, path point, spawn group point, box corner, civilian lane). */
void GameObjectDispatchStateTargetAction(uint32_t eax, uint32_t object)
{
	uint32_t eax_2 = 0, edx = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_eax = 0;

	edx = PointNode_kind(object);
	if (edx > 6u)
		return;
	switch (edx)
	{
	case 0:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		eax_2 = PointNodeGetOwner(eax);
		SplineNodeMovePoint(eax_2, stack_8, stack);
		return;
	case 1:
		stack_8 = PointNode_handle_side(object);
		stack_C = PointNode_target_index(object);
		saved_eax = eax;
		eax_2 = PointNodeGetOwner(eax);
		GameObjectTargetActionApplyTransform(eax_2, saved_eax, stack_C, stack_8);
		return;
	case 2:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		eax_2 = PointNodeGetOwner(eax);
		PathNodeMovePoint(eax_2, stack_8, stack);
		return;
	case 3:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		eax_2 = PointNodeGetOwner(eax);
		SpawnGroupNodeMovePoint(eax_2, stack_8, stack);
		return;
	case 4:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		eax_2 = PointNodeGetOwner(eax);
		BoxVolumeNodeCornerMoved(eax_2, stack_8, stack);
		return;
	case 6:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		eax_2 = PointNodeGetOwner(eax);
		CiviliansNodeUpdateEntryBounds(eax_2, stack_8, stack);
		return;
	case 5:
		return;
	}
}

/* Starts the highlight of a mission menu item growing, from its first step. */
uint32_t MissionMenuElementStartPulse(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		MissionMenuElement_pulse(eax) = 1u;
		MissionMenuElement_pulse_time(eax) = vcGameTime;
		return eax;
	}
	eax = GameObjectLastObject;
	MissionMenuElement_pulse(eax) = 1u;
	MissionMenuElement_pulse_time(eax) = vcGameTime;
	return eax;
}

/* Draws the radar's marks: the entities that may be targeted, by their side's colour with the player's
   target standing out, and the items on show. */
void RadarElementDrawBlips(uint32_t element_handle, uint32_t above, uint32_t proximity)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, saved_eax = 0, stack_4C = 0, saved_proximity = 0, saved_above = 0, saved_element_handle = 0;

	g_esp = g_esp - 0x30u;
	saved_element_handle = element_handle;
	saved_above = above;
	saved_proximity = proximity;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (MEM32(eax + 0x44u) != ecx)
	{
		eax = MEM32(esi + 0x28u);
		if (eax != ecx)
			GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		else
			eax = GameObjectLastObject;
		GameObjectFromHandle(MEM32(eax + 0x44u), &eax, &ignored, &ignored_2);
		stack_4C = eax;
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
								GameObjectFromHandle(ebx, &eax, &ignored, &ignored_2);
								ebp = eax;
							}
							else
								ebp = GameObjectLastObject;
							eax = ((int32_t)ebx >> 11) & 0x7Fu;
							if (((int32_t)eax < 0x46 || (int32_t)eax > 0x4D) && eax != 0x22u && eax != 0x31u && eax != 0x32u && eax != 0x33u && MEM32(ebp + 0x244u) == 0u && ebx != MEM32(saved_eax + 0x44u))
							{
								HandleIsValidTarget(ebx, &eax, &ignored);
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
									ObjectGetTargetHandle(MEM32(saved_eax + 0x44u), stack_4C, &eax, &ignored);
									zero = ebx - eax == 0u;
									GameObjectDrawRadarMarker(ebp + 8u, saved_element_handle, esi, (((zero == 0u) - 1u) & 0xAu) - 1u, edi, saved_above, saved_proximity);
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
							GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
							ebp = eax;
						}
						else
							ebp = GameObjectLastObject;
						if (ebp != 0u)
						{
							eax = vcSceneObjectGetFlags(MEM32(ebp + 0x54u));
							if ((eax & 4u) == 0u)
							{
								edi = 6u;
								ebx = 0xFF00FF00u;
								if ((esi & 0x3F800u) == 0x1800u)
								{
									edi = 4u;
									ebx = 0xFFFF0000u;
								}
								vcSceneObjectGetTransform(MEM32(ebp + 0x54u), g_esp + 0xCu, g_esp);
								GameObjectDrawRadarMarker(g_esp, saved_element_handle, edi, 0xFFFFFFFFu, ebx, saved_above, saved_proximity);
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
	uint8_t eax = 0;
	uint32_t edx_2 = 0, esi = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0;
	double f0 = 0;

	Vector3_z_BITS(edi) = 0u;
	Vector3_y_BITS(edi) = 0u;
	Vector3_x_BITS(edi) = 0u;
	if ((double)Entity_turn(ecx) != 0.0f || (double)Entity_yaw_speed(ecx) != 0.0f)
	{
		f0 = 1.0;
		esi = EntitySpec_yaw_rate(edx);
		stack = MEM32(esi);
		stack_C = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_thrust(edx)));
		eax = (uint8_t)Entity_motion_flags(ecx);
		stack_8 = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_brake(edx)));
		if ((eax & 0x10u) == 0u)
		{
			if ((eax & 0x20u) != 0u)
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
		f0 = x87_round(fabs((double)Entity_yaw_speed(ecx)) / FLOAT_AT(esi));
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
	uint8_t eax_2 = 0;
	uint32_t ecx_2 = 0, edi = 0, mass_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_mass = 0;
	double f0 = 0, f0_2 = 0;

	saved_mass = mass;
	edi = eax;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	mass_2 = mass;
	EntityComputeRollAcceleration(ecx, esi, edi, mass_2, 2u, &ebx, &f0);
	MEMF(ebx + 8u) = (float)f0;
	if ((double)Entity_turn(esi) != 0.0f || (double)Entity_yaw_speed(esi) != 0.0f)
	{
		ecx_2 = EntitySpec_yaw_rate(edi);
		f0_2 = 1.0;
		eax_2 = (uint8_t)Entity_motion_flags(esi);
		stack = MEM32(ecx_2);
		stack_C = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_thrust(edi)));
		stack_8 = float_to_bits((float)FLOAT_AT(EntitySpec_yaw_brake(edi)));
		if ((eax_2 & 0x10u) == 0u)
		{
			if ((eax_2 & 0x20u) != 0u)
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
		f0_2 = x87_round(fabs((double)Entity_yaw_speed(esi)) / FLOAT_AT(ecx_2));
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
	f0_2 = x87_round(FLOAT_AT(EntitySpec_pitch_rate(edi)) * (double)Entity_control_pitch(esi));
	if (((Entity_flags(esi) >> 8) & 8u) != 0u)
		f0_2 = x87_round(f0_2 * 1.25);
	f0_2 = x87_round(x87_round(x87_round(f0_2 - (double)Entity_pitch_speed(esi)) * x87_float(saved_mass)) * 30.30303f);
	if (!(x87_round(f0_2 * (double)Entity_pitch_speed(esi)) >= 0.0f))
	{
		edi = EntitySpec_pitch_brake(edi);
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
	edi = EntitySpec_pitch_thrust(edi);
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
	uint32_t ecx = 0, edx = 0, ignored = 0;
	uint32_t stack = 0, saved_mass = 0, saved_entity_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entity_handle = entity_handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, g_esp, &ignored, &ebx, &ebp, &f0);
	ecx = EntitySpec_boost(edi);
	if (!(FLOAT_AT(ecx) > 1.0))
	{
		ecx = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(ecx) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / FLOAT_AT(ecx)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(ecx))));
	if (!(f0 > 0.65f))
		f0 = 0.65f;
	edx = 0u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	if ((double)Entity_turn(esi) == 0.0f && (double)Entity_yaw_speed(esi) == 0.0f)
	{
		f0_2 = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
				f0_2 = (double)Entity_roll_angle(esi);
				Entity_flags(esi) &= ~0x800u;
				Entity_control_roll_BITS(esi) = edx;
				Entity_roll_target_BITS(esi) = edx;
				if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
				{
					EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, edx, &ebx, &f0);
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
	f0_2 = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, edx, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Adds one frame of turn acceleration to a vehicle's turn speeds, turns its orientation by the yaw and
   carries its roll_angle on, wrapped to 180 either way. */
void EntityIntegrateVehicleTurn(uint32_t entity, uint32_t orientation, uint32_t turn_force, uint32_t mass, uint32_t new_orientation, uint32_t transposed_matrix, uint32_t turn_rates, uint32_t roll)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0;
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
	esi = transposed_matrix;
	stack_1FFFEC = g_esp;
	stack_1FFFE8 = float_to_bits((float)f0);
	ebx = turn_force;
	eax = stack_1FFFEC;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_1FFFE8));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_1FFFE8));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_1FFFE8));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack_14 = g_esp;
	stack_1FFFEC = stack_1FFFFC + 0x54u;
	ebx = stack_14;
	ecx = stack_1FFFEC;
	eax = turn_rates;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t3;
	MEMF(eax + 4u) = (float)t4;
	ecx = turn_rates;
	edi = 0u;
	if (FLOAT_AT(ecx + 4u) < 0.0001f && FLOAT_AT(ecx + 4u) > -0.0001f)
		MEM32(ecx + 4u) = edi;
	if (FLOAT_AT(ecx + 8u) < 0.0001f && FLOAT_AT(ecx + 8u) > -0.0001f)
		MEM32(ecx + 8u) = edi;
	MEM32(esi) = MEM32(edx);
	MEM32(esi + 4u) = MEM32(edx + 4u);
	MEM32(esi + 8u) = MEM32(edx + 8u);
	MEM32(esi + 0xCu) = MEM32(edx + 0xCu);
	MEM32(esi + 0x10u) = MEM32(edx + 0x10u);
	MEM32(esi + 0x14u) = MEM32(edx + 0x14u);
	ebx = edx + 0x18u;
	MEM32(esi + 0x18u) = MEM32(edx + 0x18u);
	edi = esi + 0x18u;
	MEM32(esi + 0x1Cu) = MEM32(edx + 0x1Cu);
	MEM32(esi + 0x20u) = MEM32(edx + 0x20u);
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
		VectorNormalize(ecx, edi, &ignored, &ebx, &ebp, &ignored64);
		stack_1FFFFC = edi;
		stack_1FFFF4 = esi + 0xCu;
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
	MEM32(ebp) = MEM32(esi);
	MEM32(ebp + 4u) = MEM32(esi + 0xCu);
	MEM32(ebp + 8u) = MEM32(edi);
	MEM32(ebp + 0xCu) = MEM32(esi + 4u);
	MEM32(ebp + 0x10u) = MEM32(esi + 0x10u);
	MEM32(ebp + 0x14u) = MEM32(esi + 0x1Cu);
	MEM32(ebp + 0x18u) = MEM32(esi + 8u);
	MEM32(ebp + 0x1Cu) = MEM32(esi + 0x14u);
	MEM32(ebp + 0x20u) = MEM32(esi + 0x20u);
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
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0;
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
	ebx_2 = velocity;
	eax = MEM32(g_esp + 0x80u);
	f1 = x87_round(FLOAT_AT(ebx_2 + 4u) * FLOAT_AT(g_esp + 0x7Cu));
	t2 = x87_round(FLOAT_AT(ebx_2 + 8u) * FLOAT_AT(g_esp + 0x7Cu));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx_2) * FLOAT_AT(g_esp + 0x7Cu));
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
		eax = SceneSweepSphere(MEM32(g_esp + 0x64u), MEM32(g_esp + 0x68u));
		if (eax == 0u)
			break;
		MEM32(g_esp + 0x68u) = MEM32(g_esp + 0xBCu);
		eax = vcSceneObjectGetFlags(MEM32(g_esp + 0x68u));
		if ((eax & 0x20u) == 0u)
		{
			MEM32(g_esp + 0x68u) = esi_2;
			edi_2 = g_esp;
			esi_2 = g_esp + 0x90u;
			stack_FC = saved_entity_handle;
			x86_rep_movs32(edi_2, esi_2, 0x1Au);
			esi_2 += 0x68u;
			edi_2 += 0x68u;
			EntityHitSceneObject(esi_2, edi_2, stack_FC, MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), MEM32(g_esp + 0x14u), MEM32(g_esp + 0x18u), MEM32(g_esp + 0x1Cu), MEM32(g_esp + 0x20u), MEM32(g_esp + 0x24u), MEM32(g_esp + 0x28u), MEM32(g_esp + 0x2Cu), MEM32(g_esp + 0x30u), MEM32(g_esp + 0x34u), MEM32(g_esp + 0x38u), MEM32(g_esp + 0x3Cu), MEM32(g_esp + 0x40u), MEM32(g_esp + 0x44u), MEM32(g_esp + 0x48u), MEM32(g_esp + 0x4Cu), MEM32(g_esp + 0x50u), MEM32(g_esp + 0x54u), MEM32(g_esp + 0x58u), MEM32(g_esp + 0x5Cu), MEM32(g_esp + 0x60u), MEM32(g_esp + 0x64u), MEM32(g_esp + 0x68u), &ebx_2, &ebp_2);
			if (x87_round(FLOAT_AT(MEM32(saved_spec + 0x30u)) * 0.5) < x87_round(FLOAT_AT(g_esp + 0x94u) - FLOAT_AT(g_esp + 0xD8u)))
				MEM32(ebp_2 + 0x84u) = MEM32(ebp_2 + 0x84u) | 1u;
		}
		ecx = MEM32(g_esp + 0xBCu);
		MEM32(g_esp + 0x68u) = g_esp + 0xD4u;
		MEM32(g_esp + 0x64u) = ecx;
		MEM32(g_esp + 0x60u) = ebp_2;
		MEM32(g_esp + 0x5Cu) = saved_entity_handle;
		SceneObjectSendUserMessage(MEM32(g_esp + 0x5Cu), MEM32(g_esp + 0x60u), MEM32(g_esp + 0x64u), MEM32(g_esp + 0x68u));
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
	uint16_t edx_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	eax = Steering_entity(esi);
	MEM32(esi + 0x34u) = 0u;
	t1 = GameObjectLastHandle;
	ebp = position;
	g_esp = g_esp - 0x94u;
	MEM32(g_esp + 0x4Cu) = 0x7F7FFFFFu;
	MEM32(g_esp + 0x50u) = 0xFFFFFFFFu;
	if (eax != t1)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	edi = FollowPathSteering_path(esi);
	MEM32(g_esp + 0x60u) = edi;
	if (eax == 0u || edi == 0u || PathPointList_point_count(edi) < 1)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0x94u;
		*p_eax = eax;
		return;
	}
	ebx = PathPointList_points(edi);
	MEM32(g_esp + 0x80u) = ebx;
	if (ebx == 0u)
	{
		eax = 0xFFFFFFFFu;
		g_esp = g_esp + 0x94u;
		*p_eax = eax;
		return;
	}
	eax = FollowPathSteering_linked_object(esi);
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		MEM32(g_esp + 0x1Cu) = eax;
		ecx = eax;
	}
	else
	{
		ecx = GameObjectLastObject;
		MEM32(g_esp + 0x1Cu) = ecx;
	}
	edx = MEM32(ebp + 4u);
	MEM32(g_esp + 0x20u) = MEM32(ebp);
	eax = MEM32(ebp + 8u);
	MEM32(g_esp + 0x24u) = edx;
	edx_2 = (uint16_t)FollowPathSteering_flags(esi);
	MEM32(g_esp + 0x28u) = eax;
	eax = PathPointList_point_count(edi) - 1u;
	MEM32(g_esp + 0x48u) = eax;
	if (((edx_2 >> 8) & 0x20u) != 0u)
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
			ObjectPointAtOffset(MEM32(esi + 0xCu) & 0x8000u, 0u, ecx, g_esp + 0xCu, g_esp + 0xCu, &ebx, &esi);
			ObjectPointAtOffset(MEM32(esi + 0xCu) & 0x8000u, 0u, MEM32(g_esp + 0x1Cu), g_esp, g_esp, &ebx, &esi);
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
				Vector3CrossProduct(g_esp + 0x88u, g_esp + 0x3Cu, g_esp + 0x2Cu, &ignored_3, &ignored);
				f0_2 = VectorLength(g_esp + 0x88u);
				f0_2 = x87_round(f0_2 * FLOAT_AT(g_esp + 0x18u));
			}
			else
			{
				f0_2 = VectorDistance(g_esp + 0x20u, g_esp);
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
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, saved_entity = 0, saved_follow_handle = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	saved_follow_handle = follow_handle;
	saved_entity = entity;
	ebx = eax;
	eax_2 = follow_handle;
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	if (esi != 0u && saved_entity != 0u)
	{
		eax_2 = FollowPathSteering_path(esi);
		if (eax_2 == 0u || PathPointList_points(eax_2) == 0u)
		{
			g_esp = g_esp + 0x44u;
			return;
		}
		x86_rep_stos32(g_esp, 0u, 0x11u);
		eax_2 = FollowPathSteering_path(esi);
		ebp = PathPointList_points(eax_2);
		edi = PathPointList_point_count(eax_2);
		eax_2 = FollowPathSteering_steps(esi);
		if (eax_2 != 0u)
		{
			if (MEM32(esi + 0x34u) != 0u)
			{
				ecx = FollowPathSteering_direction(esi);
				ebx -= ecx;
				FollowPathSteering_next_segment(esi) -= ecx;
				if ((int32_t)eax_2 > 0)
				{
					if ((int32_t)ecx >= 0)
						FollowPathSteering_steps(esi) = eax_2 + 1u;
					else
					{
						FollowPathSteering_steps(esi) = eax_2 + 2u;
						FollowPathSteering_last_segment(esi)++;
					}
				}
			}
			eax_2 = FollowPathSteering_direction(esi);
			ecx = eax_2 + ebx;
			ebx = eax_2 + ecx;
			if (((FollowPathSteering_flags(esi) >> 8) & 0x20u) == 0u)
			{
				if ((int32_t)ecx >= 0)
				{
					eax_2 = edi - 1u;
					if ((int32_t)eax_2 < (int32_t)ecx)
						ecx = eax_2;
				}
				else
					ecx = 0u;
				if ((int32_t)ebx >= 0)
				{
					eax_2 = edi - 1u;
					if ((int32_t)eax_2 < (int32_t)ebx)
						ebx = eax_2;
				}
				else
					ebx = 0u;
			}
			else
			{
				eax_2 = ecx + edi;
				edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, edi);
				eax_2 = ebx + edi;
				ecx = edx;
				ebx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, edi);
			}
		}
		else
		{
			ecx = ebx;
			FollowPathSteering_steps(esi) = 1;
		}
		ecx = ecx << 5;
		edi = ecx + ebp;
		MEM32(g_esp + 0x1Cu) = MEM32(ecx + ebp);
		MEM32(g_esp + 0x20u) = MEM32(edi + 4u);
		ecx = GameObjectLastHandle;
		MEM32(g_esp + 0x24u) = MEM32(edi + 8u);
		eax_2 = FollowPathSteering_linked_object(esi);
		if (eax_2 != ecx)
			GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 != 0u)
			ObjectPointAtOffset(FollowPathSteering_flags(esi) & 0x8000u, 0u, eax_2, edi, g_esp + 0x1Cu, &ebx, &esi);
		if ((MEM8(esi + 0xCu) & 0x10u) != 0u)
		{
			if (MEM32(esi + 0x1Cu) != 1u)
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
			ecx = VectorSubtract(stack_60, stack_5C, stack);
			VectorNormalize(ecx, g_esp + 0x30u, &ignored_3, &ebx, &ebp, &ignored64);
			VectorScale(g_esp + 0x30u, g_esp + 0x30u, MEM32(MEM32(esi + 0x10u) + 0x34u));
		}
		if (MEM32(esi + 0x1Cu) == 1u)
		{
			edx = MEM32(esi + 0x28u);
			eax_2 = MEM32(esi + 0x24u);
			carry = edx != 0u;
			edx = 0u - edx;
			edx = (edx - edx - carry) & 4u;
			carry = eax_2 != 0u;
			eax_2 = 0u - eax_2;
			MEM32(esi + 0xCu) = MEM32(esi + 0xCu) | edx | ((eax_2 - eax_2 - carry) & 2u);
		}
		MEM32(g_esp) = MEM32(esi);
		MEM32(g_esp + 4u) = saved_follow_handle;
		MEM32(g_esp + 0x18u) = MEM32(esi + 0xCu);
		MEM32(g_esp + 0x2Cu) = MEM32(esi + 0x4Cu);
		MEM32(g_esp + 0x28u) = MEM32(esi + 0x48u);
		MEM32(g_esp + 0x40u) = 0u;
		MEM32(g_esp + 0x3Cu) = 0u;
		MEM32(g_esp + 8u) = MEM32(esi + 0x38u);
		MEM32(g_esp + 0xCu) = MEM32(esi + 0x3Cu);
		MEM32(g_esp + 0x10u) = MEM32(esi + 0x40u);
		MEM32(g_esp + 0x14u) = MEM32(esi + 0x44u);
		eax_2 = MoveToPointSteeringReplace(MEM32(esi + 8u), g_esp);
		MEM32(esi + 8u) = eax_2;
		eax_2 = MEM32(esi + 0x1Cu);
		if ((int32_t)eax_2 > 0)
			MEM32(esi + 0x1Cu) = eax_2 - 1u;
	}
	g_esp = g_esp + 0x44u;
}

/* Moves a FollowPathSteering's MoveToPointSteering on to a point of its path: its destination, pass
   direction and flags. */
void FollowPathSteeringRetargetPoint(uint32_t eax, uint32_t steering_handle, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, saved_entity = 0, saved_steering_handle = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	saved_steering_handle = steering_handle;
	saved_entity = entity;
	ebx = eax;
	eax_2 = steering_handle;
	if (eax_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		esi = eax_2;
	}
	else
		esi = GameObjectLastObject;
	if (esi != 0u && saved_entity != 0u)
	{
		eax_2 = FollowPathSteering_path(esi);
		if (eax_2 == 0u || PathPointList_points(eax_2) == 0u)
		{
			g_esp = g_esp + 0x44u;
			return;
		}
		x86_rep_stos32(g_esp, 0u, 0x11u);
		eax_2 = FollowPathSteering_path(esi);
		ebp = PathPointList_points(eax_2);
		edi = PathPointList_point_count(eax_2);
		if ((uint32_t)FollowPathSteering_steps(esi) != 0u)
		{
			eax_2 = FollowPathSteering_direction(esi);
			ecx = eax_2 + ebx;
			ebx = eax_2 + ecx;
			if (((FollowPathSteering_flags(esi) >> 8) & 0x20u) == 0u)
			{
				if ((int32_t)ecx >= 0)
				{
					eax_2 = edi - 1u;
					if ((int32_t)eax_2 < (int32_t)ecx)
						ecx = eax_2;
				}
				else
					ecx = 0u;
				if ((int32_t)ebx >= 0)
				{
					eax_2 = edi - 1u;
					if ((int32_t)eax_2 < (int32_t)ebx)
						ebx = eax_2;
				}
				else
					ebx = 0u;
			}
			else
			{
				eax_2 = ecx + edi;
				edx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, edi);
				eax_2 = ebx + edi;
				ecx = edx;
				ebx = x86_srem64((uint32_t)((int32_t)eax_2 >> 31), eax_2, edi);
			}
		}
		else
		{
			ecx = ebx;
			FollowPathSteering_steps(esi) = 1;
		}
		ecx = ecx << 5;
		edi = ecx + ebp;
		MEM32(g_esp + 0x1Cu) = MEM32(ecx + ebp);
		MEM32(g_esp + 0x20u) = MEM32(edi + 4u);
		ecx = GameObjectLastHandle;
		MEM32(g_esp + 0x24u) = MEM32(edi + 8u);
		eax_2 = FollowPathSteering_linked_object(esi);
		if (eax_2 != ecx)
			GameObjectFromHandle(eax_2, &eax_2, &ignored, &ignored_2);
		else
			eax_2 = GameObjectLastObject;
		if (eax_2 != 0u)
			ObjectPointAtOffset(FollowPathSteering_flags(esi) & 0x8000u, 0u, eax_2, edi, g_esp + 0x1Cu, &ebx, &esi);
		if ((MEM8(esi + 0xCu) & 0x10u) != 0u)
		{
			if (MEM32(esi + 0x1Cu) != 1u)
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
			ecx = VectorSubtract(stack_60, stack_5C, stack);
			VectorNormalize(ecx, g_esp + 0x30u, &ignored_3, &ebx, &ebp, &ignored64);
			VectorScale(g_esp + 0x30u, g_esp + 0x30u, MEM32(MEM32(esi + 0x10u) + 0x34u));
		}
		if (MEM32(esi + 0x1Cu) == 1u)
		{
			edx = MEM32(esi + 0x28u);
			eax_2 = MEM32(esi + 0x24u);
			carry = edx != 0u;
			edx = 0u - edx;
			edx = (edx - edx - carry) & 4u;
			carry = eax_2 != 0u;
			eax_2 = 0u - eax_2;
			MEM32(esi + 0xCu) = MEM32(esi + 0xCu) | edx | ((eax_2 - eax_2 - carry) & 2u);
		}
		MEM32(g_esp) = MEM32(esi);
		MEM32(g_esp + 4u) = saved_steering_handle;
		MEM32(g_esp + 0x18u) = MEM32(esi + 0xCu);
		MEM32(g_esp + 0x2Cu) = MEM32(esi + 0x4Cu);
		MEM32(g_esp + 0x28u) = MEM32(esi + 0x48u);
		MEM32(g_esp + 0x40u) = 0u;
		MEM32(g_esp + 0x3Cu) = 0u;
		MEM32(g_esp + 8u) = MEM32(esi + 0x38u);
		MEM32(g_esp + 0xCu) = MEM32(esi + 0x3Cu);
		MEM32(g_esp + 0x10u) = MEM32(esi + 0x40u);
		MEM32(g_esp + 0x14u) = MEM32(esi + 0x44u);
		MoveToPointSteeringSetDestination(MEM32(esi + 8u), g_esp + 0x1Cu);
		MoveToPointSteeringSetPassDirection(MEM32(esi + 8u), g_esp + 0x30u);
		MoveToPointSteeringSetFlags(MEM32(esi + 8u), MEM32(g_esp + 0x18u));
		eax_2 = MEM32(esi + 0x1Cu);
		if ((int32_t)eax_2 > 0)
			MEM32(esi + 0x1Cu) = eax_2 - 1u;
	}
	g_esp = g_esp + 0x44u;
}

/* A FollowPathSteering's answer to its move's report: on to the next point, back the other way at the
   end of a back-and-forth path, or, at the end of any other or when the move failed, takes the AI off
   the path and finishes (SteeringFinish). */
void FollowPathSteeringOnArrival(uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t control_handle, uint32_t data, uint32_t arg3, uint32_t arg4)
{
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x18u;
	MEM32(g_esp + 4u) = arg0;
	MEM32(g_esp + 8u) = control_handle;
	MEM32(g_esp + 0xCu) = data;
	MEM32(g_esp + 0x10u) = arg3;
	MEM32(g_esp + 0x14u) = arg4;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	eax = Steering_entity(esi);
	if (eax != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = eax;
		GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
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
	eax = EntityGetAI(MEM32(g_esp + 4u));
	ebx_2 = FollowPathSteering_next_segment(esi);
	edi_2 = FollowPathSteering_direction(esi);
	ebp_2 = eax;
	ecx_2 = PathPointList_point_count(FollowPathSteering_path(esi));
	eax = edi_2 + ebx_2 + ecx_2;
	edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, ecx_2);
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
				if (ebp_2 != 0u)
				{
					eax = Steering_entity(esi);
					ecx_2 = MEM32(g_esp + 0x18u);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 4u;
					MEM32(g_esp + 0x20u) = edx;
					edx = g_esp + 0x20u;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = edx;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ecx_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xF007u;
					GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &ignored_3, &ignored, &ignored_2, &esi);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2;
					AILeavePath(MEM32(g_esp));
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
				SteeringFinish(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), &ignored_3, &ignored);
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
				eax = ebx_2 + edi_2 * 2u + ecx_2;
				edx = x86_srem64((uint32_t)((int32_t)eax >> 31), eax, ecx_2);
				eax = MEM32(g_esp + 0x1Cu);
				FollowPathSteering_next_segment(esi) = edx;
				edx = MEM32(g_esp + 0xCu);
			}
			ecx_2 = FollowPathSteering_last_segment(esi);
			FollowPathSteering_direction(esi) = 0u - edi_2;
			FollowPathSteering_steps(esi) = ecx_2;
			FollowPathSteering_flags(esi) = eax & ~6u;
		}
		if (PathPointList_point_count(FollowPathSteering_path(esi)) >= 1)
		{
			eax = Steering_entity(esi);
			FollowPathSteering_next_segment(esi) = edx;
			if (eax == GameObjectLastHandle)
			{
				eax = GameObjectLastObject;
				ecx_2 = MEM32(g_esp + 0x18u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax;
				eax = FollowPathSteering_next_segment(esi);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx_2;
				FollowPathSteeringRetargetPoint(eax, MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp + 8u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 4u;
				g_esp = g_esp + 0x18u;
				return;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			GameObjectFromHandle(MEM32(g_esp), &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
			ecx_2 = MEM32(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = FollowPathSteering_next_segment(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			FollowPathSteeringRetargetPoint(eax, MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp + 8u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 4u;
			g_esp = g_esp + 0x18u;
			return;
		}
		if (ebp_2 != 0u)
		{
			ecx_2 = Steering_entity(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 4u;
			eax = g_esp + 0x20u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			MEM32(g_esp + 0x24u) = edx;
			edx = MEM32(g_esp + 0x20u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xF007u;
			GameObjectSendMessage(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), 0u, &ignored_3, &ignored, &ignored_2, &esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			AILeavePath(MEM32(g_esp));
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
		SteeringFinish(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), &ignored_3, &ignored);
		g_esp = g_esp + 0x14u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 4u;
		g_esp = g_esp + 0x18u;
		return;
	}
	FollowPathSteering_looping(esi) = 0u;
	if (ebp_2 != 0u)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebp_2;
		AILeavePath(MEM32(g_esp));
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
	SteeringFinish(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), MEM32(g_esp + 0xCu), MEM32(g_esp + 0x10u), &ignored_3, &ignored);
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
	uint32_t ecx = 0, edx = 0, ignored = 0;
	uint32_t stack = 0, saved_mass = 0, saved_entity_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entity_handle = entity_handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, g_esp, &ignored, &ebx, &ebp, &f0);
	ecx = EntitySpec_boost(edi);
	if (!(FLOAT_AT(ecx) > 1.0))
	{
		ecx = EntitySpec_speed_forward(edi);
		if (!(FLOAT_AT(ecx) > 0.0f))
			f0 = 1.0;
		else
			f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / FLOAT_AT(ecx)));
	}
	else
		f0 = x87_round(1.0 - x87_round(x87_round(f0 - x87_round(0.65f * f0)) / x87_round(FLOAT_AT(EntitySpec_speed_forward(edi)) * FLOAT_AT(ecx))));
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
		f0_2 = (double)Entity_roll_angle(esi);
		Entity_flags(esi) &= ~0x800u;
		Entity_control_roll_BITS(esi) = edx;
		Entity_roll_target_BITS(esi) = edx;
		if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
		{
			EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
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
			f0_2 = (double)Entity_roll_angle(esi);
			Entity_flags(esi) &= ~0x800u;
			Entity_control_roll_BITS(esi) = edx;
			Entity_roll_target_BITS(esi) = edx;
			if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
			{
				EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
				MEMF(ebx + 8u) = (float)f0;
			}
			g_esp = g_esp + 0xCu;
			return ebp;
		}
		f0_2 = x87_float(stack);
	}
	MEMF(ebx) = (float)f0_2;
	f0_2 = (double)Entity_roll_angle(esi);
	Entity_flags(esi) &= ~0x800u;
	Entity_control_roll_BITS(esi) = edx;
	Entity_roll_target_BITS(esi) = edx;
	if (f0_2 != 0.0f || (double)Entity_roll_speed(esi) != 0.0f)
	{
		EntityComputeRollAcceleration(saved_entity_handle, esi, edi, saved_mass, 1u, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Adds one frame of a force, over the entity's mass, to its velocity and holds the result inside the
   level's bounds. */
uint32_t EntityIntegrateForce(uint32_t entity_spec, uint32_t esi, uint32_t force, uint32_t position, uint32_t out)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	edx = out;
	g_esp = g_esp - 0xCu;
	stack_14 = g_esp;
	stack_18 = float_to_bits((float)x87_round(1.0 / FLOAT_AT(EntitySpec_mass(entity_spec))));
	ebx = force;
	eax = stack_14;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_18));
	t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_18));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_18));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t1;
	stack = g_esp;
	stack_18 = esi + 0x14u;
	ebx = stack;
	ecx = stack_18;
	eax = out;
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(0x3D072B02u));
	t3 = x87_round(x87_round(FLOAT_AT(ebx) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx));
	t4 = x87_round(x87_round(FLOAT_AT(ebx + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx + 4u));
	MEMF(eax + 8u) = (float)x87_round(t2 + FLOAT_AT(ecx + 8u));
	MEMF(eax) = (float)t3;
	MEMF(eax + 4u) = (float)t4;
	ecx = 0u;
	if (FLOAT_AT(edx) < 0.0001f && FLOAT_AT(edx) > -0.0001f)
		MEM32(edx) = ecx;
	if (FLOAT_AT(edx + 4u) < 0.0001f && FLOAT_AT(edx + 4u) > -0.0001f)
		MEM32(edx + 4u) = ecx;
	if (FLOAT_AT(edx + 8u) < 0.0001f && FLOAT_AT(edx + 8u) > -0.0001f)
		MEM32(edx + 8u) = ecx;
	eax = LevelClampObjectToBounds(esi, edx, position);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Makes the number given of blasts (Explosion01BlastEffect) at random places inside a box, as a building
   is destroyed. */
void BuildingCreateBlasts(uint32_t box_min, uint32_t box_max, uint32_t count)
{
	uint32_t ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;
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
		f0 = vcRandomUnit();
		MEMF(g_esp) = (float)x87_round(x87_round(f0 * x87_round(FLOAT_AT(edi) - FLOAT_AT(esi))) + FLOAT_AT(esi));
		f0 = vcRandomUnit();
		MEMF(g_esp + 4u) = (float)x87_round(x87_round(f0 * x87_round(FLOAT_AT(edi + 4u) - FLOAT_AT(esi + 4u))) + FLOAT_AT(esi + 4u));
		f0 = vcRandomUnit();
		f0 = x87_round(f0 * x87_round(FLOAT_AT(edi + 8u) - FLOAT_AT(esi + 8u)));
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
		GameObjectCreate(4u, 0u, g_esp, 0x54u, &ignored, &ecx, &ignored_2);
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
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0;

	eax = MEM32(esi + 0x40u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	edi = 0u;
	if (eax == 0u)
		MEM32(esi + 0x40u) = edi;
	eax = MEM32(esi + 0x44u);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == edi)
		MEM32(esi + 0x44u) = edi;
	eax = MEM32(esi + 0x40u);
	if ((eax & 0x7C0000u) == 0x2C0000u && (eax & 0x3F800u) == 0x800u)
	{
		PlayerStandInEntityNodeGetObject(eax, &eax, &ignored);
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
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
		PlayerStandInEntityNodeGetObject(eax, &eax, &ignored);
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
				GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t edi = 0;

	edi = pickup;
	ItemUpdateFall(MEM32(handle_ref), edi, time);
	return ItemStartMotion(ebp, edi, edi);
}

/* The update the crate, nosecone and capsule pickups install: ItemUpdateFall. */
uint32_t ItemUpdate(uint32_t handle_ref, uint32_t object, uint32_t time)
{
	return ItemUpdateFall(MEM32(handle_ref), object, time);
}

/* Starts a burst effect: emits its record's burst_count particles at its place, in random directions of
   the system's cone about its matrix at the system's speed plus the effect's scale (without gravity in
   the level, with the system's vertical pull zeroed), plays one of its sounds, makes a ripple too for a
   WaterSplashEffect handed a water, and destroys itself. */
void BurstEffectStart(uint32_t entry_handle, uint32_t effect, uint32_t start)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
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
			ebx = saved_start;
			if (stack_1FFFF8 == 0u)
				MEM32(esi + 0xC0u) = 0u;
			ebp = DirectionBuildRandomSpread(ecx, ebp, g_esp, ebx + 0xCu, MEM32(esi + 0x12Cu));
			ecx = MEM32(esi + 0x124u);
			RandomSpreadRange(MEM32(esi + 0x120u), ecx, &ecx, &f0);
			stack = float_to_bits((float)x87_round(f0 + (double)EffectStart_scale(ebx)));
			ebx = stack_1C;
			eax = saved_ecx;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack));
			t1 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			ecx = MEM32(esi + 0x108u);
			RandomSpreadRange(ecx, MEM32(esi + 0x10Cu), &ecx, &f0);
			vcParticleSystemEmitParticle(MEM32(MEM32(ebp + 0x58u)), saved_start, g_esp, float_to_bits((float)f0));
			ecx = MEM32(MEM32(ebp + 0x58u) + 0x4Cu);
			edi++;
		} while ((int32_t)edi < (int32_t)ecx);
	}
	LevelGravityGet();
	ebp = MEM32(ebp + 0x58u);
	if ((int32_t)MEM32(ebp + 0x44u) <= 0)
		esi = saved_start;
	else
	{
		eax = vcObjectListGetNext(ebp + 4u);
		esi = saved_start;
		vcSoundPlayAtPoint(eax, esi);
	}
	edi = saved_entry_handle;
	if ((edi & 0x3F800u) == 0x1B800u)
	{
		eax = EffectStart_parent(esi);
		if (eax != 0u)
		{
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x10u) = 0u;
			MEM32(g_esp + 0x14u) = 0u;
			WaterEmitRipple(eax, esi, g_esp + 0xCu);
		}
	}
	GameObjectDestroy(edi, &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x18u;
}

/* Draws what a camera has queued: calls the draw function of every record of its two sorted lists. */
void CameraDrawQueued(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;

	edi = camera;
	esi = Camera_first_list_sorted(edi);
	eax = Camera_first_list_count(edi);
	ebx = esi + eax * 4u;
	if (esi == ebx)
	{
		esi = Camera_second_list_sorted(edi);
		ecx = Camera_second_list_count(edi);
		ebx = esi + ecx * 4u;
		if (esi != ebx)
		{
			do
			{
				eax = MEM32(esi);
				x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, edi, eax);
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
		eax = x86_icall(MEM32(eax + 0x58u), 0x001130D4u, 0x001130D7u, 2, edi, eax);
		esi += 4u;
	} while (esi != ebx);
	esi = Camera_second_list_sorted(edi);
	ecx = Camera_second_list_count(edi);
	ebx = esi + ecx * 4u;
	if (esi != ebx)
	{
		do
		{
			eax = MEM32(esi);
			x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, edi, eax);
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
	uint32_t eax = 0;

	eax = handle;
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

void GameObjectGetType_entry(void)
{
	g_eax = GameObjectGetType(ARG32(0));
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
