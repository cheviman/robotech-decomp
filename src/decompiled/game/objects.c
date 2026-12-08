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

/* Gets the GameObject from the handle in object_handle (or GameObjectLastObject) and sets or clears bit
   2 of its flag word at +0xF4 according to paused; called by CinemaSkipSet with 1. */
void GameObjectSetPausedFlag(uint32_t object_handle, uint32_t paused)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_paused = 0;
	uint32_t t1 = 0;

	saved_paused = paused;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* Resolves the object from the handle and, when the given index is 0-3 and the target handle is zero or
   matches the object's field 0x48, sends message 0x3ED with GameObjectSendMessage. */
void GameObjectSendIndexedMessage(uint32_t object_handle, uint32_t index, uint32_t target_handle, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t esi = *p_esi;
	uint32_t eax = 0, ecx = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;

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
				eax = x86_call(GameObjectSendMessage, 0x00017AA6u, 0);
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

/* Calls GameObjectTypeUse for game object type 4 with ids 0x3A and 0x41, used by the *_Startup functions
   of the family's game objects. */
uint32_t GameObjectTypeUseShared(void)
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

/* Calls GameObjectTypeRelease for game object type 4 with ids 0x3A and 0x41, the counterpart of
   GameObjectTypeUseCommon used by the *_Shutdown functions. */
uint32_t GameObjectTypeReleaseShared(void)
{
	uint32_t eax = 0, family = 0, ignored = 0, ignored_2 = 0, type = 0;

	type = 0x3Au;
	family = 4u;
	x86_call(GameObjectTypeRelease, 0x00018A49u, 2, family, type);
	ignored = g_eax;
	ignored_2 = g_edx;
	type = 0x41u;
	family = 4u;
	x86_call(GameObjectTypeRelease, 0x00018A52u, 2, family, type);
	eax = g_eax;
	ignored_2 = g_edx;
	return eax;
}

/* Resolves the handle with GameObjectFromHandle and returns 1 only when the object exists and bit 0 of
   its byte at +4 is clear, else 0. */
uint32_t GameObjectHandleIsValid(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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

/* Copies position (+8/+0xC/+0x10) and the 3x3 orientation at +0x30..+0x50 into the object from the
   source struct at transform (matrix at +0, position at +0x24) and then calls SceneObjectSetTransform
   with the object's +0x194 component and those two fields. */
uint32_t GameObjectSetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix = 0, position = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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
		position = eax + 8u;
		edx = Entity_model(eax);
		Entity_orientation_BITS(eax)[7] = MEM32(ecx + 0x1Cu);
		matrix = eax + 0x30u;
		handle = edx;
		Entity_orientation_BITS(eax)[8] = MEM32(ecx + 0x20u);
		eax = SceneObjectSetTransform(handle, matrix, position);
	}
	return eax;
}

/* Reads the object's target handle with ObjectGetTargetHandle, then fills the caller's array with up to
   min(count, MEM16(object + 0x1A4)) handles from EntityLockOnGetHandle and calls EntityLockOnReset. */
uint32_t ObjectGetTargetHandles(uint32_t entity, uint32_t count, uint32_t handles)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, index = 0;
	uint32_t stack_1FFFF4 = 0, saved_count = 0;

	saved_count = count;
	stack_1FFFF4 = handles;
	ebp = entity;
	entity = ebp;
	eax = ObjectGetTargetHandle(entity);
	ecx = stack_1FFFF4;
	MEM32(ecx) = eax;
	eax = saved_count;
	if ((int32_t)eax <= 1)
	{
		eax = 1u;
		return eax;
	}
	ebx = Entity_lock_count(ebp);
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
		entity = ebp;
		EntityLockOnReset(entity);
		eax = stack_1FFFF4;
		return eax;
	}
	edi = ecx + 4u;
	do
	{
		index = esi;
		entity = ebp;
		eax = EntityLockOnGetHandle(entity, index);
		MEM32(edi) = eax;
		esi++;
		edi += 4u;
	} while ((int32_t)esi < (int32_t)ebx);
	entity = ebp;
	EntityLockOnReset(entity);
	eax = stack_1FFFF4;
	return eax;
}

/* Writes the object's position (+8/+0xC/+0x10) and orientation (+0x30..+0x50) back into the caller's
   struct at transform (position at +0x24, matrix at +0). */
uint32_t GameObjectGetTransform(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* Finds the first free slot among 0x32 entries of 0x20 bytes at 0x1D6A24 for pool index row
   (bounds-checked against 0x26 and the count at 0x1D6970), records it in 0x1D68D8 and returns it, or -1
   when none is free. */
uint32_t SlotPoolFindFirstUsedSlot(uint32_t row)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = row;
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x26 || TimedEventCounts(edx) <= 0)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	eax = 0u;
	ecx = edx * 0x640u + TimedEvent_in_use_VA(TimedEvents_VA);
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
	TimedEventCurrent(edx) = eax;
	return eax;
}

/* Not a function: the return of SlotPoolFindFirstUsedSlot, which the disassembler cut off as a function
   of its own: a lone ret. Nothing calls it. */
void SlotPoolFindFirstUsedSlotReturn(void)
{
}

/* Finds the next free slot after the index recorded in 0x1D68D8 for pool row (bounds-checked against
   0x26), records and returns it, or -1 when none is free. */
void SlotPoolFindNextUsedSlot(uint32_t row, uint32_t *p_eax, uint32_t *p_ebx)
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

/* Copies the 0x20-byte timer entry event into destination when both pointers are non-null. */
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

/* Clears all 1900 slots of the 0x1D6A08 slot pool and calls EntryPoolClearEntry on each of the 1900
   entries of the 0x1BE6E8 pool. */
void SlotPoolsReset(uint32_t *p_eax, uint32_t *p_ebx)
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
			eax = EntryPoolClearEntry(pool_entry);
			esi += 0x34u;
			t2 = edi;
			edi = t2 - 1u;
		} while (t2 != 1u);
	} while ((int32_t)esi < 0x1D68D8);
	*p_eax = eax;
}

/* Bounds-checks a row (0..0x25) and slot (0..0x31) index, stores the slot as the row's current slot at
   0x1D68D8 and returns the pointer to that slot of the 0x1D6A08 pool, or 0 when out of range. */
uint32_t SlotPoolRowSetCurrentSlot(uint32_t row, uint32_t slot)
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
	eax = 0u;
	return eax;
}

/* Recounts the slots of one row of the 0x1D6A08 pool whose +0x1C field is non-zero into the row's used
   count at 0x1D6970. */
void SlotPoolRowCountUsed(uint32_t pool_row)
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

/* Recounts the entries of one row of the 0x1BE6E8 pool whose +0x2C field is non-zero into the row's used
   count at 0x1BE650. */
void EntryPoolRowCountUsed(uint32_t pool_row)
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

/* Returns the index of the first slot of one row of the 0x1D6A08 pool whose +0x1C field is zero, or -1
   when the row is full or the row index is out of range. */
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

/* Returns the index of the first entry of one row of the 0x1BE6E8 pool whose +0x2C field is zero, or -1
   when the row is full or the row index is out of range. */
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

/* Returns the first free entry of one row of the 0x1BE6E8 pool, recounting the row with
   EntryPoolRowCountUsed when the cached used count at 0x1BE650 is out of range, then increments that
   used count. */
uint32_t EntryPoolAllocEntry(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, row = 0;

	esi = pool_row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	edx = EventDataCounts(esi);
	if ((int32_t)edx < 0 || (int32_t)edx >= 0x32)
	{
		pool_row = esi;
		EntryPoolRowCountUsed(pool_row);
		edx = EventDataCounts(esi);
		if ((int32_t)edx >= 0 && (int32_t)edx < 0x32)
		{
			row = esi;
			eax = EntryPoolRowFindFreeSlot(row);
			ecx = eax;
			if ((int32_t)ecx >= 0)
			{
				EventDataCounts(esi) = edx + 1u;
				eax = EventDatas(esi * 0x32u + ecx);
				return eax;
			}
		}
		eax = 0u;
		return eax;
	}
	row = esi;
	eax = EntryPoolRowFindFreeSlot(row);
	ecx = eax;
	if ((int32_t)ecx < 0)
	{
		eax = 0u;
		return eax;
	}
	EventDataCounts(esi) = edx + 1u;
	eax = EventDatas(esi * 0x32u + ecx);
	return eax;
}

/* Calls EntryPoolClearEntry on the entry's resource pointer at +0x10 and decrements the used count at
   0x1BE650 of the row named by the entry's +0x18 field. */
void EntryPoolFreeEntry(uint32_t pool_entry)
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
			pool_entry = ecx;
			EntryPoolClearEntry(pool_entry);
		}
	}
	GameObjectEntry_flags(esi) = 0u;
}

/* Advances the row's current slot at 0x1D68D8 and returns the first slot of the 0x1D6A08 pool whose
   +0x1C field is non-zero, whose +8 value is <= MEM32(0x1E5788) and whose +0x14 field is zero, or 0 when
   none is found. */
uint32_t SlotPoolFindReadySlot(uint32_t pool_row)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, row = 0;

	esi = pool_row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
	{
		eax = 0u;
		return eax;
	}
	row = esi;
	eax = SlotPoolFindFirstUsedSlot(row);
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
			{
				eax = 0u;
				return eax;
			}
		}
		TimedEventCurrent(esi) = eax;
		ecx = eax;
	} while (eax != 0xFFFFFFFFu);
	eax = 0u;
	return eax;
}

/* Scans the timer slots of group arg0 from the current index at 0x1D68D8 for an active slot whose time
   at offset 8 is <= the global time at 0x1E5788 and whose busy count at offset 0x14 is zero, returning
   its pointer via p_eax and calling SlotPoolFindNextUsedSlot to get the starting slot. */
void TimedEventFindNextDue(uint32_t pool_row, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, row = 0;

	esi = pool_row;
	if ((int32_t)esi < 0 || (int32_t)esi >= 0x26)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	row = esi;
	SlotPoolFindNextUsedSlot(row, &eax, p_ebx);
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

/* Clears the active flag at offset 0x1C of every timer slot in all 38 groups from 0x1D6A24 to 0x1E57A4
   and returns edi. */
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

/* Adds a timer to group esi_2 by getting a free slot via SlotPoolRowFindFreeSlot, copying the eight
   argument dwords into the slot via TimedEventCopy, and setting the slot's active flag at offset 0x1C,
   calling SlotPoolRowCountUsed to reset the group when its current index is invalid. */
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
		SlotPoolRowCountUsed(pool_row);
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

/* Removes the timer at (group row, slot slot) by calling EntryPoolFreeEntry, decrementing the group
   count at 0x1D6970, clearing the slot's busy count and active flag, and stepping the group's current
   index back by one when it underflows. */
uint32_t TimedEventRemove(uint32_t row, uint32_t slot)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, pool_entry = 0;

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
			{
				eax = 0u;
				return eax;
			}
			pool_entry = esi;
			EntryPoolFreeEntry(pool_entry);
			TimedEventCounts(ebx) = TimedEventCounts(ebx) - 1u;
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

/* Resolves the object from handle object_handle (or GameObjectLastObject), increments its counter at
   +0x14, calls the object's vtable method at +0x294 with the object, handle and entry, and then removes
   the entry with TimedEventRemove. */
uint32_t TimedEventDeliver(uint32_t event, uint32_t object_handle, uint32_t slot)
{
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, row = 0, slot_2 = 0;
	uint32_t saved_slot = 0, saved_event = 0;

	saved_event = event;
	saved_slot = slot;
	eax = GameObjectLastHandle;
	ebx = object_handle;
	if (ebx != eax)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		entity = edi;
		TimedEvent_delivered(esi)++;
		eax = EntityGetAI(entity);
		if (eax != 0u)
		{
			ecx = EntityAI_on_event(eax);
			if (ecx != 0u)
			{
				arg2 = esi;
				arg1 = edi;
				arg0 = eax;
				eax = x86_icall(ecx, 0x0001D235u, 0x0001D237u, 3, arg0, arg1, arg2);
			}
		}
		if ((int32_t)ebp >= 0)
		{
			slot_2 = saved_slot;
			row = ebp;
			eax = TimedEventRemove(row, slot_2);
		}
	}
	return eax;
}

/* Copies vcGameTime into the global timer time at 0x1E5788 and increments the global counter at
   0x20DCE0. */
uint32_t TimedEventsSetTime(void)
{
	uint32_t eax = 0;

	eax = vcGameTime;
	TimedEventsTime = eax;
	TimedEventsTicks = TimedEventsTicks + 1u;
	return eax;
}

/* Iterates the timers of group row and, for each entry whose handle at offset 4 equals object_handle,
   calls GameObjectTimerListInvoke; uses SlotPoolFindReadySlot to get the first entry and
   TimedEventFindNextDue to advance. */
uint32_t TimedEventsDeliverDueTo(uint32_t eax, uint32_t object_handle, uint32_t row)
{
	uint32_t ebx = 0, edi = 0, esi = 0, event = 0, object_handle_2 = 0, pool_row = 0, slot = 0;
	uint32_t saved_object_handle = 0;

	saved_object_handle = object_handle;
	esi = row;
	if ((int32_t)esi >= 0 && (int32_t)esi < 0x26)
	{
		edi = TimedEventCounts(esi);
		pool_row = esi;
		eax = SlotPoolFindReadySlot(pool_row);
		if (eax == 0u)
			return eax;
		ebx = saved_object_handle;
		do
		{
			if ((int32_t)edi <= 0)
				break;
			if (MEM32(eax + 4u) == ebx)
			{
				slot = TimedEventCurrent(esi);
				object_handle_2 = ebx;
				event = eax;
				eax = TimedEventDeliver(event, object_handle_2, slot);
			}
			edi--;
			if ((int32_t)edi <= 0)
				break;
			pool_row = esi;
			TimedEventFindNextDue(pool_row, &eax, &ebx);
		} while (eax != 0u);
	}
	return eax;
}

/* Removes every timer slot (0 through 0x31) in group row by calling TimedEventRemove. */
void TimedEventRowClear(uint32_t row)
{
	uint32_t edi = 0, esi = 0, slot = 0;

	edi = row;
	if ((int32_t)edi < 0 || (int32_t)edi >= 0x26)
		return;
	esi = 0u;
	do
	{
		slot = esi;
		row = edi;
		TimedEventRemove(row, slot);
		esi++;
	} while ((int32_t)esi < 0x32);
}

/* Removes the timer at the group row's current slot from 0x1D68D8 by calling TimedEventRemove. */
void TimedEventRemoveCurrent(uint32_t row)
{
	uint32_t eax = 0, ecx = 0, slot = 0;

	ecx = row;
	if ((int32_t)ecx >= 0 && (int32_t)ecx < 0x26)
	{
		eax = TimedEventCurrent(ecx);
		if ((int32_t)eax >= 0 && (int32_t)eax < 0x32)
		{
			slot = eax;
			row = ecx;
			TimedEventRemove(row, slot);
			return;
		}
	}
}

/* Removes every timer entry in the slot's timer list whose owner, kind and value match the arguments by
   calling TimedEventRemoveCurrent, then advances the current slot with SlotPoolRowSetCurrentSlot. */
uint32_t TimedEventRemoveMatching(uint32_t eax, uint32_t object_handle, uint32_t row, uint32_t arg2, uint32_t kind)
{
	uint32_t ebp = 0, ebx = 0, edi = 0, esi = 0, row_2 = 0, slot = 0;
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
			{
				row_2 = esi;
				TimedEventRemoveCurrent(row_2);
			}
			eax = TimedEventCurrent(esi) + 1u;
			if ((int32_t)eax < 0 || (int32_t)eax >= 0x32)
				break;
			slot = eax;
			row_2 = esi;
			eax = SlotPoolRowSetCurrentSlot(row_2, slot);
		} while (eax != 0u);
	}
	return eax;
}

/* Releases a slot pool entry by clearing its state fields, calling TimedEventDeliver, dropping the entry
   reference with EntryPoolClearEntry and decrementing the per-type refcount at 0x1BE650. */
uint32_t TimedEventDeliverNow(uint32_t event)
{
	uint32_t eax = 0, edi = 0, esi = 0, object_handle = 0, pool_entry = 0, slot = 0;

	esi = event;
	if (esi == 0u)
	{
		eax = 0u;
		return eax;
	}
	edi = TimedEvent_row(esi);
	slot = 0u;
	object_handle = TimedEvent_target(esi);
	event = esi;
	TimedEvent_delivered(esi) = 0u;
	TimedEvent_row(esi) = -1;
	TimedEventDeliver(event, object_handle, slot);
	eax = TimedEvent_data(esi);
	TimedEvent_row(esi) = edi;
	if (eax == 0u)
	{
		TimedEvent_data(esi) = 0u;
		eax = 1u;
		return eax;
	}
	if ((int32_t)edi >= 0 && (int32_t)edi < 0x26)
		EventDataCounts(edi) = EventDataCounts(edi) - 1u;
	pool_entry = eax;
	EntryPoolClearEntry(pool_entry);
	TimedEvent_data(esi) = 0u;
	eax = 1u;
	return eax;
}

/* Puts an object's entry at the head of its type's free list, off the ring of the objects alive. */
uint32_t GameObjectEntryFree(uint32_t eax)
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
	eax_2 = MEM32(ecx + 0x34u) - 1u;
	MEM32(ecx + 0x34u) = eax_2;
	return eax_2;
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

/* Copies a message and its data to the end of the current queue, which grows by 1 KB when full. Only
   GameObjectDeliverQueued calls it, for a message not due yet: nothing in the game queues one, so the
   queues stay empty. */
uint32_t GameObjectQueueMessage(uint32_t message, uint32_t data)
{
	uint8_t eax_2 = 0, edx_2 = 0;
	uint32_t count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ptr = 0, size = 0;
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
void GameObjectDeliver(uint32_t type_record, uint32_t entry_pointer, uint32_t message, uint32_t data, uint32_t *p_eax, uint32_t *p_edx)
{
	uint16_t ebx = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax = 0, ebp = 0, edi = 0, edx = 0, esi = 0;
	uint32_t saved_data = 0, saved_message = 0, saved_entry_pointer = 0, saved_type_record = 0;

	saved_type_record = type_record;
	saved_entry_pointer = entry_pointer;
	saved_message = message;
	saved_data = data;
	esi = GameObjectEntry_handle(entry_pointer);
	ebx = (uint16_t)MEM32(esi);
	arg5 = GameObjectTime;
	arg4 = data;
	arg3 = message;
	arg2 = (int16_t)MEM16(esi + 0xCu);
	edi = esi + 0x1Cu;
	arg1 = edi;
	arg0 = esi;
	ebp = 0u;
	eax = x86_icall(MEM32(esi + 4u), 0x0001D789u, 0x0001D78Cu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	if (eax != 0u)
	{
		ebp = 1u;
		eax = saved_type_record;
		edx = (GameObjectType_size(eax) + 0x1Cu) * (ebx & 0x7FFu);
		esi = edx + GameObjectType_entries(eax);
		GameObjectEntry_handle(saved_entry_pointer) = esi;
		if ((MEM8(esi + 0x10u) & 1u) != 0u)
		{
			edi = esi + 0x1Cu;
			g_edx = edx;
			g_esi = esi;
			g_edi = edi;
			x86_call(GameObjectChangeState, 0x0001D7EEu, 0);
			edx = g_edx;
		}
		eax = ebp;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	if (MEM16(esi + 0xCu) == 0x7FFFu)
	{
		eax = saved_type_record;
		edx = (GameObjectType_size(eax) + 0x1Cu) * (ebx & 0x7FFu);
		esi = edx + GameObjectType_entries(eax);
		GameObjectEntry_handle(saved_entry_pointer) = esi;
		if ((MEM8(esi + 0x10u) & 1u) != 0u)
		{
			edi = esi + 0x1Cu;
			g_edx = edx;
			g_esi = esi;
			g_edi = edi;
			x86_call(GameObjectChangeState, 0x0001D7EEu, 0);
			edx = g_edx;
		}
		eax = ebp;
		*p_eax = eax;
		*p_edx = edx;
		return;
	}
	arg5 = GameObjectTime;
	arg4 = saved_data;
	arg3 = saved_message;
	arg2 = 0x7FFFu;
	arg1 = edi;
	arg0 = esi;
	eax = x86_icall(MEM32(esi + 4u), 0x0001D7B3u, 0x0001D7B6u, 6, arg0, arg1, arg2, arg3, arg4, arg5);
	ebp = eax;
	eax = saved_type_record;
	edx = (GameObjectType_size(eax) + 0x1Cu) * (ebx & 0x7FFu);
	esi = edx + GameObjectType_entries(eax);
	GameObjectEntry_handle(saved_entry_pointer) = esi;
	if ((MEM8(esi + 0x10u) & 1u) != 0u)
	{
		edi = esi + 0x1Cu;
		g_edx = edx;
		g_esi = esi;
		g_edi = edi;
		x86_call(GameObjectChangeState, 0x0001D7EEu, 0);
		edx = g_edx;
	}
	eax = ebp;
	*p_eax = eax;
	*p_edx = edx;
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
					GameObjectDeliver(type_record, entry_pointer, message_2, data_2, &eax, &ignored_2);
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
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, to = 0;

	esi = file;
	g_esp = g_esp - 0x20u;
	to = g_esp;
	file = esi;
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
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0001DD04u, 2, file, to);
	ignored = g_edx;
	eax = MEM32(g_esp + 4u);
	if ((int32_t)eax >= 0)
	{
		*p_edx = MEM32(esi + 0x20u);
		eax = MEM32(*p_edx + eax * 4u);
		g_esp = g_esp + 0x20u;
		*p_eax = eax;
		return;
	}
	to = g_esp + 8u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0001DD27u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0xCu;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0001DD32u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0x1Cu;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0001DD3Du, 2, file, to);
	ignored = g_edx;
	file = esi;
	eax = x86_call(vcFileTell_entry, 0x0001DD43u, 1, file);
	to = (eax + 3u) & ~3u;
	file = esi;
	x86_call(vcFileSeek_entry, 0x0001DD50u, 2, file, to);
	to = g_esp + 0x10u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0001DD5Bu, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0x14u;
	file = esi;
	x86_call(vcFileReadU32_entry, 0x0001DD66u, 2, file, to);
	ignored = g_edx;
	to = g_esp + 0x18u;
	file = esi;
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
			arg0 = esi;
			eax = x86_icall(eax, 0x0001DDA7u, 0x0001DDA9u, 4, arg0, arg1, arg2, arg3);
			edi = eax;
			if (edi == 0u)
				edi = 0u;
			to = MEM32(g_esp + 0x18u);
			file = esi;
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
	file = esi;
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
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_list = 0;

	saved_list = list;
	eax = object_handle;
	ebx = 0u;
	if (eax == 0u)
		return eax;
	edi = MEM32(GameObjectFamilies(((int32_t)eax >> 18) & 0x1Fu) + (((int32_t)eax >> 11) & 0x7Fu) * 4u + 0x10u);
	esi = (MEM32(edi) + 0x1Cu) * (eax & 0x7FFu) + MEM32(edi + 0x24u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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
	uint32_t data = 0, eax = 0, ecx = 0, edx = 0, entry_pointer = 0, esi_2 = 0, ignored = 0, message = 0;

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
		GameObjectDeliver(type_record, entry_pointer, message, data, &ignored, p_edx);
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
	uint32_t count = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, message_id = 0, ptr = 0, receiver = 0, sender = 0, size = 0;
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
			g_ecx = ecx;
			g_edx = edx;
			x86_call(GameObjectSendMessage, 0x0001E164u, 5, message_id, sender, receiver, data, data_size);
			ecx = g_ecx;
			edx = g_edx;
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
		g_ecx = ecx;
		g_edx = edx;
		x86_call(GameObjectSendMessage, 0x0001E136u, 5, message_id, sender, receiver, data, data_size);
		ecx = g_ecx;
		edx = g_edx;
		data_size = edi_2;
		data = esi;
		receiver = ebx;
		sender = 0u;
		message_id = 0xFFF9u;
		g_ecx = ecx;
		g_edx = edx;
		x86_call(GameObjectSendMessage, 0x0001E145u, 5, message_id, sender, receiver, data, data_size);
		ecx = g_ecx;
		edx = g_edx;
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
	g_ecx = ecx;
	g_edx = edx;
	x86_call(GameObjectSendMessage, 0x0001E112u, 5, message_id, sender, receiver, data, data_size);
	ecx = g_ecx;
	edx = g_edx;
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
					g_ecx = ecx;
					x86_call(GameObjectEntryDestruct, 0x0001E54Eu, 0);
					edx = g_edx;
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
					g_ecx = ecx;
					x86_call(GameObjectEntryDestruct, 0x0001E57Cu, 0);
					edx = g_edx;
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
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, family_2 = 0, handle = 0, ignored = 0, start_data = 0, start_data_size = 0, type_2 = 0;
	uint32_t saved_file = 0;

	saved_file = file;
	ecx = data;
	edx = type;
	start_data_size = size;
	eax = family;
	start_data = ecx;
	type_2 = edx;
	family_2 = eax;
	GameObjectCreate(family_2, type_2, start_data, start_data_size, &eax, &ignored, &edx);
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

/* Resets the game object timer list with TimedEventsDeactivateAll, releases the pool at 0x2AEB60 with
   GameObjectPoolReleaseAll and destroys the movement pattern figure nodes with
   MovementPatternFigureNodesDestroy. */
void GameObjectResetTimersAndPools(uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t pool = 0;

	*p_edi = TimedEventsDeactivateAll(*p_edi);
	pool = EntityAIs_VA;
	GameObjectPoolReleaseAll(pool);
	*p_eax = MovementPatternFigureNodesDestroy();
}

/* Resolves the GameObject for the given handle, walks its child handle array and sends message 0x2EE0
   with the 4-byte object_handle to each child for which ScreenElementIsVisible returns nonzero. */
void GameObjectSendMessageToVisibleChildren(uint32_t ebx, uint32_t esi, uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, element_handle = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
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
				eax = x86_call(GameObjectSendMessage, 0x00020668u, 0);
				g_esp = g_esp + 0x14u;
			}
		}
		esi_2 += 4u;
		t1 = ebx_2;
		ebx_2 = t1 - 1u;
	} while (t1 != 1u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_edi = edi_2;
}

/* Same walk of the object's child handle array as GameObjectSendMessageToVisibleChildren, but sends
   message 0x2EE1 with the 4-byte arg0 to each visible child. */
void GameObjectBroadcastToVisibleChildren(uint32_t ebx, uint32_t esi, uint32_t parent, uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t edi = *p_edi;
	uint32_t eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, element_handle = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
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
				eax = x86_call(GameObjectSendMessage, 0x000206D8u, 0);
				g_esp = g_esp + 0x14u;
			}
		}
		esi_2 += 4u;
		t1 = ebx_2;
		ebx_2 = t1 - 1u;
	} while (t1 != 1u);
	edi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
	*p_edi = edi_2;
}

/* Resolves the object from the handle at +8 (or GameObjectLastObject), follows its parent handle at
   +0x44 through GameObjectFromHandle, and calls SceneObjectGetAttachedTransform on the parent's scene
   object at +0x194 with the index at +0x2FC, returning the transform. */
void GameObjectGetParentAttachedTransform(uint32_t object, uint32_t matrix, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix_2 = 0, position_2 = 0, slot = 0;
	uint32_t saved_position = 0, saved_matrix = 0;

	saved_matrix = matrix;
	saved_position = position;
	eax = PlayerView_player(object);
	ecx = GameObjectLastHandle;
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
	if (Player_entity(eax) == ecx)
	{
		eax = esi;
		if (eax != 0u)
		{
			position_2 = saved_position;
			matrix_2 = saved_matrix;
			slot = PlayerView_gun_text_slot(object);
			handle = MEM32(eax + 0x194u);
			SceneObjectGetAttachedTransform(handle, slot, matrix_2, position_2, &ignored_3, &ignored);
		}
		return;
	}
	edx = PlayerView_player(object);
	if (edx != ecx)
	{
		handle = edx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = esi;
	handle = Player_entity(eax);
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	if (eax != 0u)
	{
		position_2 = saved_position;
		matrix_2 = saved_matrix;
		slot = PlayerView_gun_text_slot(object);
		handle = MEM32(eax + 0x194u);
		SceneObjectGetAttachedTransform(handle, slot, matrix_2, position_2, &ignored_3, &ignored);
	}
}

/* Resolves an object and its target with ObjectGetTargetHandle, gets both positions with
   GameObjectGetVector, builds a basis from their direction with OrthonormalBasisBuildFromDirection,
   converts it to pitch/heading with MatrixGetPitchHeading, and writes the resulting orientation through
   MatrixSetEulerAngles and Matrix3x3Multiply. */
void GameObjectGetAimOrientationTowardTarget(uint32_t eax, uint32_t direction)
{
	uint32_t a = 0, b = 0, dead_zone = 0, direction_2 = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, object_handle = 0, offset = 0, out = 0, pitch = 0, ramp = 0, roll = 0, vector = 0, vector_2 = 0, vector_3 = 0;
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
	eax_2 = ObjectGetTargetHandle(entity);
	if (eax_2 != 0u)
	{
		vector_2 = g_esp + 0x1Cu;
		object_handle = eax_2;
		eax_2 = GameObjectGetVector(object_handle, vector_2);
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
		f0 = SignedTriangularFalloff(dead_zone, ramp, offset);
		MEMF(g_esp + 4u) = (float)f0;
		offset = MEM32(g_esp);
		ramp = MEM32(MEM32(edx + 0xE4u));
		dead_zone = MEM32(MEM32(edx + 0xE0u));
		f0 = SignedTriangularFalloff(dead_zone, ramp, offset);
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

/* Resolves the object from its handle, adds 5.0 to a caller-supplied float, scales the object position
   by 30.0, calls CameraBuildLookAt to fill a matrix, and copies the resulting 3x3 matrix to the output. */
uint32_t GameObjectGetRenderTransform(uint32_t ebp, uint32_t view, uint32_t matrix, uint32_t position)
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

/* Updates an entity's camera view: resolves the camera object from the entity's handles, reads pad state
   with vcPad_twice_black/vcPads, raycasts the scene with SceneHitTreeRaycast, and builds the view
   orientation through MatrixRotateY, MatrixRotateX and OrthonormalBasisBuildFromDirection. */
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
		GameObjectGetAimOrientationTowardTarget(eax, direction);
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

/* Resolves the object's parent via GameObjectFromHandle and, when the parent exists without the flag at
   offset 0xA4, composes the object's transform using MatrixGetForwardHeading, MatrixSetEulerAngles,
   VectorListAddAverage and CameraBuildLookAt, then writes the result out through the out-parameters. */
void GameObjectUpdateWorldTransform(uint32_t edi, uint32_t matrix, uint32_t position)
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

/* Reads the object's start time (+0x33C) and duration (+0x340), computes the elapsed fraction of
   vcGameTime over that duration clamped to 0..1, interpolates two stored positions by it, and passes the
   result to VectorNormalize and OrthonormalBasisBuildFromDirection. */
void GameObjectInterpolatePositionByTime(uint32_t matrix, uint32_t position, uint32_t *p_ebx, uint32_t *p_player_view)
{
	uint32_t player_view = *p_player_view;
	uint32_t arg1 = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix_2 = 0, position_2 = 0, position_3 = 0, slot = 0, vector = 0, view = 0;
	uint32_t stack = 0, stack_8C = 0, stack_90 = 0, stack_94 = 0, saved_ebx = 0, saved_position = 0;
	double f0 = 0, f1 = 0, ignored64 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0, t11 = 0, t12 = 0, t13 = 0, t14 = 0, t15 = 0, t16 = 0, t17 = 0;

	g_esp = g_esp - 0x84u;
	saved_position = position;
	eax = PlayerView_player(player_view);
	ecx = GameObjectLastHandle;
	ebp = matrix;
	if (eax != ecx)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = edi;
		handle = Player_entity(eax);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	if (edi == 0u)
	{
		g_esp = g_esp + 0x84u;
		*p_player_view = player_view;
		return;
	}
	position_2 = g_esp + 0x30u;
	arg1 = g_esp + 0x60u;
	view = player_view;
	CameraUpdateView(view, arg1, position_2, p_ebx, &ebp, &player_view, &edi);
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

/* Sets the text string at offset 0x154 on the object from handle arg0 (or the last object), measures it,
   lays out its rectangle field 0x140 via vcRectSet, and shifts objects referenced by fields 0x138 and
   0x13C. */
void GameObjectSetTextAndLayout(uint32_t screen, uint32_t text)
{
	uint8_t edx = 0;
	uint32_t bottom = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, height = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, object_handle = 0, point = 0, rect = 0, right = 0, top = 0;
	uint32_t saved_eax = 0, stack_1FFFFC = 0, stack = 0;
	double f0 = 0;

	g_esp = g_esp - 0xCu;
	stack = screen;
	stack_1FFFFC = text;
	eax = stack;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			bottom = ConfirmDialogScreen_box_rect(esi)[3] - 0x28u;
			right = ConfirmDialogScreen_box_rect(esi)[2] - 0x10u;
			top = ConfirmDialogScreen_box_rect(esi)[1] + 0x10u;
			left = ConfirmDialogScreen_box_rect(esi)[0] + 0x10u;
			rect = esi + 0x140u;
			ignored_3 = x86_call(vcRectSet_entry, 0x00023FE0u, 5, rect, left, top, right, bottom);
			g_esp = g_esp + 0xCu;
			return;
		}
		bottom = ConfirmDialogScreen_box_rect(esi)[3] - 0x10u;
		right = ConfirmDialogScreen_box_rect(esi)[2] - 0x10u;
		top = ConfirmDialogScreen_box_rect(esi)[1] + 0x10u;
		left = ConfirmDialogScreen_box_rect(esi)[0] + 0x10u;
		rect = esi + 0x140u;
		ignored_3 = x86_call(vcRectSet_entry, 0x00023FA4u, 5, rect, left, top, right, bottom);
		g_esp = g_esp + 0xCu;
		return;
	}
	eax = (eax - ecx) << 4;
	saved_eax = eax;
	stack_1FFFFC = eax + ebp;
	eax = ConfirmDialogScreen_box_rect(esi)[1];
	stack_1FFFFC = float_to_bits((float)(double)(int32_t)stack_1FFFFC);
	stack = ((int32_t)(edi - eax) >> 1) + eax;
	height = stack_1FFFFC;
	object_handle = ConfirmDialogScreen_box(esi);
	stack = float_to_bits((float)(double)(int32_t)stack);
	ScreenElementSetHeight(object_handle, height);
	f0 = x87_round(x87_float(stack_1FFFFC) * 0.5);
	ConfirmDialogScreen_box_rect(esi)[3] = x87_ftol(x87_round(x87_float(stack) + f0));
	eax = x87_ftol(x87_round(x87_float(stack) - f0));
	f0 = (double)(int32_t)ConfirmDialogScreen_box_rect(esi)[0];
	stack_1FFFFC = eax;
	ConfirmDialogScreen_box_rect(esi)[1] = eax;
	eax = ConfirmDialogScreen_box(esi);
	MEMF(g_esp) = (float)f0;
	point = g_esp;
	object_handle = eax;
	MEM32(g_esp + 4u) = 0u;
	MEMF(g_esp + 8u) = (float)(double)(int32_t)stack_1FFFFC;
	ScreenElementSetPosition(object_handle, point);
	eax = ConfirmDialogScreen_confirm_prompt(esi);
	if (eax != 0u)
	{
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			bottom = ConfirmDialogScreen_box_rect(esi)[3] - 0x28u;
			right = ConfirmDialogScreen_box_rect(esi)[2] - 0x10u;
			top = ConfirmDialogScreen_box_rect(esi)[1] + 0x10u;
			left = ConfirmDialogScreen_box_rect(esi)[0] + 0x10u;
			rect = esi + 0x140u;
			ignored_3 = x86_call(vcRectSet_entry, 0x00023FE0u, 5, rect, left, top, right, bottom);
			g_esp = g_esp + 0xCu;
			return;
		}
		bottom = ConfirmDialogScreen_box_rect(esi)[3] - 0x10u;
		right = ConfirmDialogScreen_box_rect(esi)[2] - 0x10u;
		top = ConfirmDialogScreen_box_rect(esi)[1] + 0x10u;
		left = ConfirmDialogScreen_box_rect(esi)[0] + 0x10u;
		rect = esi + 0x140u;
		ignored_3 = x86_call(vcRectSet_entry, 0x00023FA4u, 5, rect, left, top, right, bottom);
		g_esp = g_esp + 0xCu;
		return;
	}
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	MEM32(edi + 8u) = MEM32(edi + 8u) + x87_ftol(x87_round((double)(int32_t)saved_eax * 0.5));
	if ((uint32_t)ConfirmDialogScreen_style(esi) != 4u)
	{
		bottom = ConfirmDialogScreen_box_rect(esi)[3] - 0x28u;
		right = ConfirmDialogScreen_box_rect(esi)[2] - 0x10u;
		top = ConfirmDialogScreen_box_rect(esi)[1] + 0x10u;
		left = ConfirmDialogScreen_box_rect(esi)[0] + 0x10u;
		rect = esi + 0x140u;
		ignored_3 = x86_call(vcRectSet_entry, 0x00023FE0u, 5, rect, left, top, right, bottom);
		g_esp = g_esp + 0xCu;
		return;
	}
	bottom = ConfirmDialogScreen_box_rect(esi)[3] - 0x10u;
	right = ConfirmDialogScreen_box_rect(esi)[2] - 0x10u;
	top = ConfirmDialogScreen_box_rect(esi)[1] + 0x10u;
	left = ConfirmDialogScreen_box_rect(esi)[0] + 0x10u;
	rect = esi + 0x140u;
	ignored_3 = x86_call(vcRectSet_entry, 0x00023FA4u, 5, rect, left, top, right, bottom);
	g_esp = g_esp + 0xCu;
}

/* Sets the timer field at offset 0x158 of GameObjectLastObject to ecx times 1000 and returns that
   object. */
uint32_t GameObjectLastSetTimer(uint32_t seconds)
{
	uint32_t eax = 0;

	eax = GameObjectLastObject;
	MEM32(eax + 0x158u) = seconds * 0x3E8u;
	return eax;
}

/* For a game object whose type at +0x48 is 5, 10 or 9 (probably a player), destroys the object at
   +0x348, clears its fields and re-initializes its view with LevelNearPlane, LevelFarPlane, 65.0f,
   CameraUpdateView, CameraBuildViewProjectionMatrices and vcSoundSetListener. */
void GameObjectViewReset(uint32_t player, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t arg1 = 0, camera = 0, eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, far_plane = 0, fov_degrees = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, near_plane = 0, orientation = 0, orientation_2 = 0, player_2 = 0, position = 0, position_2 = 0, view = 0;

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
		ignored = x86_call(CameraSetProjection, 0x00024B6Du, 4, camera, near_plane, far_plane, fov_degrees);
		position = g_esp;
		arg1 = g_esp + 0xCu;
		view = esi;
		CameraUpdateView(view, arg1, position, p_ebx, p_ebp, &esi, &edi);
		position = g_esp;
		orientation = g_esp + 0xCu;
		camera = MEM32(esi);
		CameraBuildViewProjectionMatrices(camera, orientation, position);
		player_2 = edi;
		position_2 = g_esp;
		orientation_2 = g_esp + 0xCu;
		eax = vcSoundSetListener(orientation_2, position_2, player_2);
	}
	g_esp = g_esp + 0x30u;
	*p_eax = eax;
}

/* If the given pointer is non-null and its field at 0x140 is non-null, calls TimerElementSetVisible on
   that element with visible and returns its result. */
uint32_t GameObjectScreenElementSetVisible(uint32_t object, uint32_t visible)
{
	uint32_t element_handle = 0;

	if (object != 0u)
	{
		object = HUDScreen_timer(object);
		if (object != 0u)
		{
			element_handle = object;
			return TimerElementSetVisible(element_handle, visible);
		}
	}
	return object;
}

/* Returns 1 when the object for the handle target_handle lies inside the view cone of object object,
   using GameObjectFromHandle, normalizing the position difference with VectorNormalize, and comparing
   the dot product with object's forward vector against the cosine of half the angle in
   MEM32(MEM32(object)+0xEC). */
uint32_t GameObjectIsInViewCone(uint32_t ebp, uint32_t entity, uint32_t target_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, vector = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_1FFFF8 = 0, saved_entity = 0;
	double f1 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x18u;
	saved_entity = entity;
	stack_1FFFF8 = target_handle;
	eax = stack_1FFFF8;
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
		g_esp = g_esp + 0x18u;
		return eax;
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
	vector = g_esp + 0xCu;
	VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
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
		return eax;
	}
	eax = 1u;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Copies the game object's three dwords at +0x8, +0xC and +0x10 into the caller's vector, used by
   GameObjectGetVector and AIGroupSortNearestFirst. */
void GameObjectCopyVector(uint32_t object, uint32_t out)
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

/* Copies the nine dwords at +0x30..+0x50 of the game object object into the nine-dword destination out,
   doing nothing when the object is null. */
void GameObjectCopyMatrix(uint32_t object, uint32_t out)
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

/* Stores edx in the destination's second dword and copies the game object's seven dwords at +0x38..+0x50
   into the destination's +8..+0x20, returning the last copied dword. */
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

/* Copies the game object's three dwords at +0x14, +0x18 and +0x1C into the destination out, doing
   nothing when the object is null. */
void GameObjectCopyVectorInto(uint32_t object, uint32_t out, uint32_t *p_eax, uint32_t *p_ecx)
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

/* Resolves the handle object_handle with GameObjectFromHandle and returns 1 if bit 0 of the object's
   field at offset 0x10 is set, 2 if only bit 1 is set, otherwise 0. */
uint32_t GameObjectGetFlagState(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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
	uint32_t eax = 0, ecx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;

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
		x86_call(GameObjectSendMessage, 0x0002D36Du, 0);
		g_esp = g_esp + 0x14u;
	}
	esi_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0xCu;
	return esi_2;
}

/* Renders one frame for the game object from the given handle: clears the viewport, updates the screen,
   sends messages 0x32CA and 0x32CB with GameObjectSendMessage, shows the screen and updates sound. */
uint32_t GameObjectRenderFrame(uint32_t object_handle)
{
	uint32_t arg0 = 0, camera = 0, clear_color = 0, clear_depth = 0, color = 0, data = 0, data_size = 0, depth = 0, eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, receiver = 0, sender = 0;

	edi = object_handle;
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
		eax = 0u;
		return eax;
	}
	depth = 0x3F800000u;
	clear_depth = 1u;
	color = 0xFF000000u;
	clear_color = 1u;
	camera = Screen_camera(esi);
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth);
	camera = Screen_camera(esi);
	ScreenFrameUpdate(camera);
	camera = Screen_camera(esi);
	ScreenUpdate(camera, &ignored_3, &ignored);
	arg0 = Screen_camera(esi);
	LightingRenderStatesReset(arg0, &ignored_3, &ignored);
	data_size = 0u;
	data = 0u;
	receiver = edi;
	sender = 0u;
	message_id = 0x32CAu;
	x86_call(GameObjectSendMessage, 0x00030AAEu, 5, message_id, sender, receiver, data, data_size);
	data_size = 0u;
	data = 0u;
	receiver = edi;
	sender = 0u;
	message_id = 0x32CBu;
	x86_call(GameObjectSendMessage, 0x00030ABFu, 5, message_id, sender, receiver, data, data_size);
	RenderStatesGetPrevious();
	DoNothingStub();
	ScreenShow();
	SoundUpdate(&ignored_3, &ignored_2);
	eax = 1u;
	return eax;
}

/* Returns the flag at offset 0x194 of the game object named by object_handle, resolving it with
   GameObjectFromHandle or GameObjectLastObject when object_handle is GameObjectLastHandle. */
uint32_t GameObjectConfirmFlagGet(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		eax = MEM32(eax + 0x194u);
		return eax;
	}
	eax = MEM32(GameObjectLastObject + 0x194u);
	return eax;
}

/* Finds the game object named for index edi in the 0x1B10E0 table, calls
   SceneObjectSetVisibilityFlagsRecursive and SceneObjectSetCollisionFlagsRecursive with ebx, and unless
   the index is 5 clears the child scene object clone's flags with ArmourPackWeaponSetVisible, returning
   the object's field D0 type. */
void GameObjectSetVisibilityAndCollisionByIndex(uint32_t selected, uint32_t index, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t collidable = 0, eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0, node_handle = 0, object_handle = 0, root_handle = 0, visible = 0;
	uint32_t t1 = 0;

	name = VeritechEntityNames(index);
	eax = GameObjectFindByName(name);
	esi = eax;
	if (esi != 0u)
	{
		visible = selected;
		root_handle = esi;
		*p_ebp = SceneObjectSetVisibilityFlagsRecursive(*p_ebp, root_handle, visible);
		collidable = selected;
		root_handle = esi;
		SceneObjectSetCollisionFlagsRecursive(root_handle, collidable, &eax, p_ebp);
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

/* Sends message 0x2AF9 with the given argument to the game object for handle object_handle via
   GameObjectSendMessage, then recurses over that object's children (first child +0xBC, next sibling
   +0xC0). */
void GameObjectSendMessageRecursive(uint32_t sender_handle, uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t data = 0, data_size = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t saved_sender_handle = 0;

	saved_sender_handle = sender_handle;
	ebx = object_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, p_eax, &ignored, p_edx);
		esi = *p_eax;
	}
	else
		esi = GameObjectLastObject;
	data_size = 0u;
	data = 0u;
	receiver = ebx;
	sender = saved_sender_handle;
	message_id = 0x2AF9u;
	g_edx = *p_edx;
	x86_call(GameObjectSendMessage, 0x00037C86u, 5, message_id, sender, receiver, data, data_size);
	*p_eax = g_eax;
	*p_edx = g_edx;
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
			sender_handle = ebx;
			GameObjectSendMessageRecursive(sender_handle, object_handle, p_eax, p_edx);
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
}

/* Resolves the object from its handle with GameObjectFromHandle (falling back to GameObjectLastObject)
   and draws the edges of its transformed bounding box, built from the min/max fields at offsets
   0x0-0x14, through repeated LineVerticesDrawTransformed calls. */
uint32_t GameObjectDrawTransformedBoundingBox(uint32_t object_handle, uint32_t bounds, uint32_t color)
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored_3, &ignored);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &eax, &ignored);
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Builds a uniform scale transform from a float field (at object+0x10) multiplied by a percentage
   argument and rounded, then passes it to IndexedLineListDrawTransformed to draw the indexed line list
   given by its arguments. */
uint32_t IndexedLineListDrawScaled(uint32_t object, uint32_t box, uint32_t color, uint32_t percent)
{
	uint32_t ecx = 0, ignored = 0, line_box = 0, line_color = 0, rotation = 0, translation = 0;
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
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ecx);
	g_esp = g_esp + 0x18u;
	return ecx;
}

/* Resolves handle object_handle with GameObjectFromHandle (or GameObjectLastObject) and walks the child
   chain at +0xBC/+0xC0, sending message 0x2AF8 with the parent, each child handle and data through
   GameObjectSendMessage. */
void GameObjectSendMessageToChildren(uint32_t object_handle, uint32_t data, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t data_2 = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	ebx = object_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		esi = MEM32(eax + 0xBCu);
		if (esi == 0u)
		{
			*p_eax = eax;
			return;
		}
		ebp = saved_data;
		do
		{
			if (esi != GameObjectLastHandle)
			{
				handle = esi;
				GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
				edi = eax;
			}
			else
				edi = GameObjectLastObject;
			data_size = 0x14u;
			data_2 = ebp;
			receiver = esi;
			sender = ebx;
			message_id = 0x2AF8u;
			g_ecx = *p_ecx;
			x86_call(GameObjectSendMessage, 0x0003824Du, 5, message_id, sender, receiver, data_2, data_size);
			eax = g_eax;
			*p_ecx = g_ecx;
			esi = MEM32(edi + 0xC0u);
		} while (esi != 0u);
	}
	*p_eax = eax;
}

/* Resolves handle object_handle to a game object with GameObjectFromHandle, returning
   GameObjectLastObject when object_handle equals GameObjectLastHandle. */
uint32_t GameObjectResolveHandle(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		return eax;
	}
	eax = GameObjectLastObject;
	return eax;
}

/* Formats the game object named by the handle into text with vcFormat from a constant format string,
   returning 0 when GameObjectFromHandle resolves no object. */
void GameObjectFormatHandleText(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t arg1 = 0, arg2 = 0, eax = 0, esi = 0, format = 0, handle = 0, ignored = 0;

	esi = object_handle;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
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
	arg2 = esi & 0x7FFu;
	arg1 = eax;
	format = HandleTextFormat_VA;
	g_edx = *p_edx;
	x86_call(vcFormat_entry, 0x000382B4u, 3, format, arg1, arg2);
	eax = g_eax;
	*p_edx = g_edx;
	*p_eax = eax;
}

/* Resolves object_handle to a GameObject with GameObjectFromHandle (or GameObjectLastObject) and copies
   at most 0x40 characters of text into it with crt_strncpy, returning edx. */
uint32_t GameObjectSetString(uint32_t edx, uint32_t object_handle, uint32_t text)
{
	uint32_t count = 0, destination = 0, eax = 0, handle = 0, ignored = 0, source = 0;
	uint32_t saved_text = 0;

	saved_text = text;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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

/* Resolves handle object_handle to a game object and sets the bits set_flags while clearing the bits
   clear_flags in the flag word at +0x40. */
void GameObjectModifyFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_clear_flags = 0, saved_set_flags = 0;

	saved_set_flags = set_flags;
	saved_clear_flags = clear_flags;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = eax;
	}
	else
		ecx = GameObjectLastObject;
	if (ecx == 0u)
		return;
	MEM32(ecx + 0x40u) = (MEM32(ecx + 0x40u) | saved_set_flags) & ~saved_clear_flags;
}

/* Sends message 0x2AFA through GameObjectSendMessage to the object object_handle with arg1 and a pointer
   to the four remaining arguments plus a count of 4. */
uint32_t GameObjectSendSetOrToggleState(uint32_t object_handle, uint32_t state)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	g_esp = g_esp - 0xCu;
	MEM32(g_esp + 4u) = object_handle;
	MEM32(g_esp + 8u) = state;
	edx = MEM32(g_esp + 4u);
	eax = MEM32(g_esp + 8u);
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
	MEM32(g_esp + 0x1Cu) = eax;
	eax = x86_call(GameObjectSendMessage, 0x00038360u, 0);
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Copies the three floats at +0xAC of the object resolved from handle object_handle into arg1 and the
   three floats at +0x7C into arg2, probably position and target vectors. */
void GameObjectGetVectors(uint32_t object_handle, uint32_t angles, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_position = 0, saved_angles = 0;

	saved_angles = angles;
	saved_position = position;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* Sends message 0 to the GameObject object_handle with GameObjectSendMessageRecursive and returns the
   message's out value. */
uint32_t GameObjectSendRecursiveMessageResult(uint32_t object_handle)
{
	uint32_t eax = 0, ignored = 0, object_handle_2 = 0, sender_handle = 0;

	object_handle_2 = object_handle;
	sender_handle = 0u;
	GameObjectSendMessageRecursive(sender_handle, object_handle_2, &eax, &ignored);
	return eax;
}

/* Switches on the object type encoded in arg0's handle and writes a 3-float vector into arg1, taking it
   from GameObjectSendMessage with message 0xF003 and a 0x30-byte buffer (for the linked object returned
   by PlayerStandInEntityNodeGetObject, or the object itself), and writing LevelBoundsMax_VA when the
   object is missing or the message fails. */
uint32_t GameObjectGetMessageVector3(uint32_t object_handle, uint32_t position, uint32_t point)
{
	uint32_t data = 0, data_size = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, node_handle = 0, receiver = 0, sender = 0;
	uint32_t stack = 0, stack_44 = 0, stack_48 = 0, saved_point = 0, saved_position = 0;
	uint32_t jump_target = 0;

	g_esp = g_esp - 0x30u;
	saved_position = position;
	saved_point = point;
	ebx = object_handle;
	if (ebx != GameObjectLastHandle)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	esi = saved_position;
	if (esi == 0u)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	x86_rep_stos32(g_esp, 0u, 0xCu);
	eax = (((int32_t)ebx >> 11) & 0x7Fu) - 1u;
	if (eax > 0xEu)
	{
		g_esp = g_esp + 0x30u;
		return eax;
	}
	jump_target = MEM32(MEM8(eax + 0x38588u) * 4u + 0x38578u);
	switch (jump_target)
	{
	case 0x038474u:
		node_handle = ebx;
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
			eax = LevelBoundsMax_BITS(0);
			MEM32(esi) = eax;
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return eax;
		}
		stack = 0x30u;
		stack_44 = g_esp;
		stack_48 = edi;
		sender = 0u;
		message_id = 0xF003u;
		receiver = stack_48;
		data = stack_44;
		data_size = stack;
		eax = x86_call(GameObjectSendMessage, 0x00038534u, 5, message_id, sender, receiver, data, data_size);
		if (eax == 0u)
		{
			eax = LevelBoundsMax_BITS(0);
			MEM32(esi) = eax;
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return eax;
		}
		eax = MEM32(g_esp + 0x24u);
		ecx = MEM32(g_esp + 0x28u);
		edx = MEM32(g_esp + 0x2Cu);
		MEM32(esi) = eax;
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
		g_esp = g_esp + 0x30u;
		return eax;
	case 0x0384AAu:
		eax = saved_point;
		if (eax == 0u)
		{
			g_esp = g_esp + 0x30u;
			return eax;
		}
		ecx = MEM32(eax);
		edx = MEM32(eax + 4u);
		eax = MEM32(eax + 8u);
		data_size = 0x30u;
		MEM32(g_esp + 0x24u) = ecx;
		data = g_esp;
		receiver = ebx;
		sender = 0u;
		message_id = 0xF003u;
		MEM32(g_esp + 0x28u) = edx;
		MEM32(g_esp + 0x2Cu) = eax;
		eax = x86_call(GameObjectSendMessage, 0x000384DEu, 5, message_id, sender, receiver, data, data_size);
		if (eax == 0u)
		{
			MEM32(esi) = LevelBoundsMax_BITS(0);
			eax = LevelBoundsMax_BITS(1);
			MEM32(esi + 4u) = eax;
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return eax;
		}
		eax = MEM32(g_esp + 0x28u);
		ecx = MEM32(g_esp + 0x2Cu);
		MEM32(esi) = MEM32(g_esp + 0x24u);
		MEM32(esi + 4u) = eax;
		MEM32(esi + 8u) = ecx;
		g_esp = g_esp + 0x30u;
		return eax;
	case 0x038520u:
		stack = 0x30u;
		stack_44 = g_esp;
		stack_48 = ebx;
		sender = 0u;
		message_id = 0xF003u;
		receiver = stack_48;
		data = stack_44;
		data_size = stack;
		eax = x86_call(GameObjectSendMessage, 0x00038534u, 5, message_id, sender, receiver, data, data_size);
		if (eax == 0u)
		{
			eax = LevelBoundsMax_BITS(0);
			MEM32(esi) = eax;
			MEM32(esi + 4u) = LevelBoundsMax_BITS(1);
			MEM32(esi + 8u) = LevelBoundsMax_BITS(2);
			g_esp = g_esp + 0x30u;
			return eax;
		}
		eax = MEM32(g_esp + 0x24u);
		ecx = MEM32(g_esp + 0x28u);
		edx = MEM32(g_esp + 0x2Cu);
		MEM32(esi) = eax;
		MEM32(esi + 4u) = ecx;
		MEM32(esi + 8u) = edx;
		g_esp = g_esp + 0x30u;
		return eax;
	case 0x03856Fu:
		g_esp = g_esp + 0x30u;
		return eax;
	}
	unreachable();
}

/* Resolves the handle object_handle to a game object and repeatedly calls GameObjectDestroy on the
   object at field 0xBC until that field is 0, emptying a linked list of objects. */
uint32_t GameObjectDestroyChildren(uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		handle = eax;
		GameObjectDestroy(handle, &ignored_3, &ignored, &ignored_2);
	}
	return eax;
}

/* Resolves both handles and appends the second object as the last child in the first object's 0xBC child
   list, setting the child's owner (0xB8) and its sibling links (0xC0/0xC4), or just resets the owner
   when it is already attached. */
uint32_t GameObjectAttachChild(uint32_t edx, uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx_2 = 0, esi = 0, handle = 0, ignored = 0;
	uint32_t saved_child_handle = 0, saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	saved_child_handle = child_handle;
	eax = parent_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &edx);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	ebp = saved_child_handle;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &edx);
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
		{
			handle = edi;
			GameObjectFromHandle(handle, &eax, &ignored, &edx);
		}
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

/* Walks the 0xB8 owner chain starting at object_handle and writes to *p_eax the first object whose
   handle type field equals type, or 0 when none matches. */
void GameObjectFindSelfOrOwnerOfType(uint32_t object_handle, uint32_t type, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	esi = object_handle;
	edi = type;
	do
	{
		if (esi != GameObjectLastHandle)
		{
			handle = esi;
			GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
		}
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

/* Walks the objects of GameObjectFamilies(11) and, for each, the handles in its array at +0x24 (count at
   +0x28), resolving each with GameObjectFromHandle and returning the first handle whose name matches
   arg0 per crt_stricmp, else 0. */
uint32_t GameObjectFindByName(uint32_t name)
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

/* Sends message 0xF006 to arg0 with a 4-byte output buffer and returns the filled value, or 0 when
   GameObjectSendMessage fails; SceneObjectSetVisibilityFlagsRecursive and
   SceneObjectSetCollisionFlagsRecursive use the result (probably the object's flags). */
void SceneObjectGetModel(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t carry = 0;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx_2 = 0, message_id = 0, receiver = 0, sender = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ecx;
	data_size = 4u;
	data = g_esp;
	receiver = object_handle;
	sender = 0u;
	message_id = 0xF006u;
	MEM32(g_esp) = 0u;
	arg5 = MEM32(g_esp);
	eax = x86_call(GameObjectSendMessage, 0x00038951u, 6, message_id, sender, receiver, data, data_size, arg5);
	ecx_2 = MEM32(g_esp);
	carry = eax != 0u;
	eax = 0u - eax;
	eax = (eax - eax - carry) & ecx_2;
	g_esp = g_esp + 4u;
	*p_eax = eax;
	*p_ecx = ecx_2;
}

/* Applies a visibility flag to a scene object and its type-specific parts through
   vcSceneObjectChangeFlags, then recurses into its children found via GameObjectFromHandle. */
uint32_t SceneObjectSetVisibilityFlagsRecursive(uint32_t ebp, uint32_t root_handle, uint32_t visible)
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
			SceneObjectSetChildrenVisibleFlag(object_handle, set_flag);
			break;
		case 0x0389BBu:
			object_handle = esi;
			SceneObjectGetModel(object_handle, &eax, &ecx);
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
			SceneObjectGetModel(object_handle, &eax, &ecx);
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
					x86_call(ObjectHandleIsAlive, 0x00038AEEu, 1, handle);
					eax = g_eax;
					ignored = g_ecx;
					ignored_2 = g_edx;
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
			GameObjectChildrenChangeSceneFlags(object_handle, set_flags, clear_flags);
			break;
		case 0x038B1Fu:
			visible = edi;
			node_handle = esi;
			SceneObjectChangeFlagsFromBool(node_handle, visible);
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
		ebp = SceneObjectSetVisibilityFlagsRecursive(ebp, root_handle, visible);
		esi = MEM32(ebx + 0xC0u);
	} while (esi != 0u);
	return ebp;
}

/* Applies a collision flag to a scene object and its type-specific parts through
   vcSceneObjectChangeFlags, then recurses into its children found via GameObjectFromHandle. */
void SceneObjectSetCollisionFlagsRecursive(uint32_t root_handle, uint32_t collidable, uint32_t *p_eax, uint32_t *p_ebp)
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
			eax = SceneObjectSetChildrenCollisionFlag(object_handle, set_flag);
			break;
		case 0x038BEBu:
			object_handle = esi;
			SceneObjectGetModel(object_handle, &eax, &ecx);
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
			SceneObjectGetModel(object_handle, &eax, &ecx);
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
				x86_call(ObjectHandleIsAlive, 0x00038C6Au, 1, handle);
				eax = g_eax;
				ignored = g_ecx;
				ignored_2 = g_edx;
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
			eax = GameObjectChildrenChangeSceneFlags(object_handle, set_flags, clear_flags);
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
		SceneObjectSetCollisionFlagsRecursive(root_handle, collidable, &eax, p_ebp);
		esi = MEM32(edi + 0xC0u);
	} while (esi != 0u);
	*p_eax = eax;
}

/* Recursively computes an object's world rotation and position from its parent (MatrixSetEulerAngles,
   Matrix3x3Multiply, Matrix3x3MultiplyVectorTransposed, vcTransformPoint) and descends into the child
   objects reached through its +0xBC list, skipping any child whose flags at +0x40 include 0x2001000. */
void GameObjectUpdateHierarchyTransforms(uint32_t parent_handle, uint32_t object_handle, uint32_t angle_delta, uint32_t position_delta, uint32_t *p_eax, uint32_t *p_edx)
{
	bool L_038F2E = false, L_038F67 = false;
	uint32_t a = 0, b = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, pitch = 0, point = 0, position = 0, roll = 0, rotation = 0, vector = 0;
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0xB8u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
				handle = edi;
				GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			roll = MEM32(esi + 0xB4u);
			pitch = MEM32(esi + 0xB0u);
			heading = MEM32(esi + 0xACu);
			ebp = esi + 0x88u;
			out = ebp;
			MatrixSetEulerAngles(out, heading, pitch, roll);
		}
		else
		{
			roll = MEM32(esi + 0xB4u);
			pitch = MEM32(esi + 0xB0u);
			heading = MEM32(esi + 0xACu);
			out = g_esp + 0x30u;
			MatrixSetEulerAngles(out, heading, pitch, roll);
			b = esi + 0x58u;
			a = g_esp + 0x30u;
			out = g_esp + 0xCu;
			Matrix3x3Multiply(out, a, b);
			b = g_esp + 0xCu;
			a = edi + 0x88u;
			ebp = esi + 0x88u;
			out = ebp;
			Matrix3x3Multiply(out, a, b);
		}
	}
	else if (edi == 0u)
	{
		roll = MEM32(esi + 0xB4u);
		pitch = MEM32(esi + 0xB0u);
		heading = MEM32(esi + 0xACu);
		ebp = esi + 0x88u;
		out = ebp;
		MatrixSetEulerAngles(out, heading, pitch, roll);
	}
	else
	{
		roll = MEM32(esi + 0xB4u);
		pitch = MEM32(esi + 0xB0u);
		heading = MEM32(esi + 0xACu);
		out = g_esp + 0x30u;
		MatrixSetEulerAngles(out, heading, pitch, roll);
		b = esi + 0x58u;
		a = g_esp + 0x30u;
		out = g_esp + 0xCu;
		Matrix3x3Multiply(out, a, b);
		b = g_esp + 0xCu;
		ebx = edi + 0x88u;
		ebp = esi + 0x88u;
		a = ebx;
		out = ebp;
		Matrix3x3Multiply(out, a, b);
		position = edi + 0x7Cu;
		point = esi + 0x4Cu;
		rotation = ebx;
		out = esi + 0x7Cu;
		ignored_3 = x86_call(vcTransformPoint_entry, 0x00038E06u, 4, out, rotation, point, position);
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
				vector = g_esp;
				matrix = edi + 0x88u;
				out = esi + 0x4Cu;
				Matrix3x3MultiplyVectorTransposed(out, matrix, vector, &eax, &ignored);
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
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			edi = eax;
			edx = 0u;
		}
		else
			edi = GameObjectLastObject;
		if ((MEM32(edi + 0x40u) & 0x2001000u) == 0u)
		{
			position_delta = ebx;
			angle_delta = ebp;
			object_handle = esi;
			parent_handle = saved_object_handle;
			GameObjectUpdateHierarchyTransforms(parent_handle, object_handle, angle_delta, position_delta, &eax, &ignored_2);
			edx = 0u;
		}
		esi = MEM32(edi + 0xC0u);
	} while (esi != edx);
	g_esp = g_esp + 0x54u;
	*p_eax = eax;
	*p_edx = edx;
}

/* Gets the object for arg0 with GameObjectFromHandle, zeroes it, copies the name string, fields
   0x44-0x70, an identity matrix and flags 0x9008040 from the template at arg1, and attaches the
   template's child object with GameObjectAttachChild. */
uint32_t GameObjectCopyFromTemplate(uint32_t object_handle, uint32_t template)
{
	uint8_t ecx = 0;
	uint32_t child_handle = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, parent_handle = 0;
	uint32_t saved_template = 0;

	saved_template = template;
	ebp = object_handle;
	if (ebp == GameObjectLastHandle)
		edx = GameObjectLastObject;
	else
	{
		handle = ebp;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
		if (ebp != GameObjectLastHandle)
		{
			handle = ebp;
			GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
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
	{
		child_handle = ebp;
		parent_handle = esi;
		edx = GameObjectAttachChild(edx, parent_handle, child_handle);
	}
	return edx;
}

/* Reads a game object handle and, unless it equals GameObjectLastHandle, fetches the object with
   GameObjectFromHandle, takes its pitch/heading with MatrixGetPitchHeading, builds rotation matrices
   with MatrixSetEulerAngles (one with 15.0f), transforms 24 vertices by those matrices and a position
   offset, and draws them as a closed loop of LineVerticesDrawTransformed lines in the caller's colour. */
void GameObjectDrawOrientedOutline(uint32_t object_handle, uint32_t center, uint32_t radius, uint32_t color, uint32_t matrix, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, line_color = 0, line_end = 0, line_start = 0, matrix_2 = 0, out = 0, pitch = 0, roll = 0, rotation = 0, translation = 0;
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
	{
		handle = eax;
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
		LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored, &ignored_2);
		esi += 0xCu;
		t12 = ebp;
		ebp = t12 - 1u;
	} while (t12 != 1u);
	translation = 0u;
	rotation = 0u;
	line_color = edi;
	line_end = g_esp + 0x74u;
	line_start = g_esp + 0x188u;
	LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &eax, &ecx);
	g_esp = g_esp + 0x1A0u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Places the object of handle arg0 and its children: GameObjectUpdateHierarchyTransforms with the
   rotation vector arg1 and the move from its position (+0x7C) to the one arg2 points at (none when arg2
   is null), then message 0x2AF9 over them with GameObjectSendMessageRecursive. */
uint32_t GameObjectSetPlacement(uint32_t placed_handle, uint32_t angle_delta, uint32_t position)
{
	uint32_t angle_delta_2 = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, parent_handle = 0, position_delta = 0, sender_handle = 0;
	uint32_t stack = 0, saved_position = 0, saved_angle_delta = 0, stack_200000 = 0;
	double f1 = 0, t1 = 0;

	g_esp = g_esp - 0xCu;
	stack_200000 = placed_handle;
	saved_angle_delta = angle_delta;
	saved_position = position;
	esi = stack_200000;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		object_handle = esi;
		sender_handle = 0u;
		GameObjectSendMessageRecursive(sender_handle, object_handle, &eax, &ignored_2);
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
		object_handle = esi;
		parent_handle = 0u;
		GameObjectUpdateHierarchyTransforms(parent_handle, object_handle, angle_delta_2, position_delta, &ignored_3, &ignored_2);
		object_handle = esi;
		sender_handle = 0u;
		GameObjectSendMessageRecursive(sender_handle, object_handle, &eax, &ignored_2);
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
	position_delta = g_esp;
	angle_delta_2 = saved_angle_delta;
	object_handle = esi;
	parent_handle = 0u;
	GameObjectUpdateHierarchyTransforms(parent_handle, object_handle, angle_delta_2, position_delta, &ignored_3, &ignored_2);
	object_handle = esi;
	sender_handle = 0u;
	GameObjectSendMessageRecursive(sender_handle, object_handle, &eax, &ignored_2);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Moves the object of handle arg0 and its children to the position arg1 points at:
   GameObjectUpdateHierarchyTransforms with no rotation and the move from its position (+0x7C), then
   message 0x2AF9 over them with GameObjectSendMessageRecursive. */
uint32_t GameObjectMoveTo(uint32_t edx, uint32_t moved_handle, uint32_t position)
{
	uint32_t angle_delta = 0, eax = 0, ebx = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, parent_handle = 0, position_delta = 0, sender_handle = 0;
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
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &edx);
	}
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
		position_delta = g_esp + 0xCu;
		angle_delta = g_esp;
		object_handle = esi;
		parent_handle = 0u;
		GameObjectUpdateHierarchyTransforms(parent_handle, object_handle, angle_delta, position_delta, &ignored_2, &edx);
		object_handle = esi;
		sender_handle = 0u;
		GameObjectSendMessageRecursive(sender_handle, object_handle, &ignored_2, &edx);
	}
	g_esp = g_esp + 0x18u;
	return edx;
}

/* Resolves the handle with GameObjectFromHandle and clears the object's flags word at field 0x40. */
uint32_t GameObjectResetFlagWord(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MEM32(eax + 0x40u) = 0u;
		return eax;
	}
	eax = GameObjectLastObject;
	MEM32(eax + 0x40u) = 0u;
	return eax;
}

/* Resolves object_handle with GameObjectFromHandle and returns the object's 0xD0 field, the value
   callers compare against type constants such as 0x3800. */
uint32_t GameObjectGetType(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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

/* Resolves the GameObject handle and adds the given offset to the field at +0xEC, wrapping the result
   into the range bounded by the fields at +0xDC and +0xE0, returning the wrapped value and the range end
   through p_eax and p_ecx. */
uint32_t GameObjectWrapOffsetInRange(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_offset = 0;

	saved_offset = offset;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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

/* Using the scene object transform of the game object at field 0xD0 (via vcSceneObjectGetTransform and
   Matrix3x3Invert) it rewrites the spline control points of the object at field 0xD4 (via
   Matrix3x3MultiplyVector) for the point indexed by arg2, then calls SplineComputeBounds and
   vcObjectMarkChanged on both objects. */
void GameObjectSplineTransformUpdate(uint32_t object_handle, uint32_t target_handle, uint32_t point_index)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, position = 0, rotation = 0, vector = 0;
	uint32_t saved_esi = 0, stack = 0, stack_8C = 0, saved_point_index = 0, saved_target_handle = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

	g_esp = g_esp - 0x80u;
	saved_target_handle = target_handle;
	saved_point_index = point_index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
	ignored_3 = x86_call(vcObjectMarkChanged_entry, 0x0003B0B8u, 1, handle);
	handle = MEM32(edi + 0xD0u);
	ignored_3 = x86_call(vcObjectMarkChanged_entry, 0x0003B0C4u, 1, handle);
	g_esp = g_esp + 0x80u;
}

/* Resolves the two GameObjects named by the handles with GameObjectFromHandle, reads the first object's
   vcObjects at fields 0xD0 and 0xD4 through vcSceneObjectGetTransform, computes the target node's offset
   with Matrix3x3Invert and Matrix3x3MultiplyVector, and marks both of those vcObjects changed with
   vcObjectMarkChanged. */
void GameObjectTargetActionApplyTransform(uint32_t object_handle, uint32_t target_handle, uint32_t point_index, uint32_t which_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, position = 0, rotation = 0, vector = 0;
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
	eax = stack_1FFFFC;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
				ignored_3 = x86_call(vcObjectMarkChanged_entry, 0x0003B276u, 1, handle);
				handle = MEM32(edi + 0xD0u);
				ignored_3 = x86_call(vcObjectMarkChanged_entry, 0x0003B282u, 1, handle);
				g_esp = g_esp + 0x60u;
				return;
			}
		}
	}
	handle = MEM32(edi + 0xD4u);
	ignored_3 = x86_call(vcObjectMarkChanged_entry, 0x0003B276u, 1, handle);
	handle = MEM32(edi + 0xD0u);
	ignored_3 = x86_call(vcObjectMarkChanged_entry, 0x0003B282u, 1, handle);
	g_esp = g_esp + 0x60u;
}

/* When global 0x1BC474 is set, copies the position (offsets 0x7C/0x80/0x84) of the game object for
   source_handle into the path point at index index of the game object for object_handle. */
void GameObjectSetPathPoint(uint32_t object_handle, uint32_t source_handle, uint32_t index)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_index = 0, saved_source_handle = 0;

	saved_source_handle = source_handle;
	saved_index = index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_source_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* Converts the game object handle to its object and returns offset plus the object's float at 0xE0,
   wrapped into [0,1). */
double GameObjectWrapPathFraction(uint32_t object_handle, uint32_t offset)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_offset = 0;
	double f0 = 0;

	saved_offset = offset;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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

/* Reads the game object's field 0x4C through GameObjectFromHandle and returns it to the caller, which
   the text-label and widget creators use as the object's text. */
void GameObjectGetName(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, handle = 0, ignored = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
		eax = MEM32(eax + 0x4Cu);
		*p_eax = eax;
		return;
	}
	eax = MEM32(GameObjectLastObject + 0x4Cu);
	*p_eax = eax;
}

/* Returns field 0x4C of GameObjectLastObject, the same field GameObjectGetName reads for a handle. */
uint32_t GameObjectLastGetName(void)
{
	uint32_t eax = 0;

	eax = MEM32(GameObjectLastObject + 0x4Cu);
	return eax;
}

/* clears the pad and destroys the children of arg0 with ScreenDestroyElements, then destroys each game
   object held in the object's fields with GameObjectDestroy. */
void GameObjectDestroyStoredObjects(uint32_t eax, uint32_t object, uint32_t edx)
{
	uint32_t eax_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen = 0;

	screen = eax;
	esi = object;
	ScreenDestroyElements(screen, &ignored, &edx);
	eax_2 = VeritechChoiceScreen_widgets(esi)[0];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[1];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[3];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[2];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[5];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[6];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[7];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[8];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[9];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[10];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[11];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[12];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax_2 = VeritechChoiceScreen_widgets(esi)[13];
	if (eax_2 != 0u)
	{
		handle = eax_2;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	esi = VeritechChoiceScreen_widgets(esi)[4];
	if (esi != 0u)
	{
		handle = esi;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
}

/* Resolves the source game object by handle and copies its transform fields 0x7C-0xA8 into a parameter
   block for GameObjectCreate, creating a game object of type 5 with size 0x38 and two 100.0 float
   fields, and writes the new handle back through p_eax. */
uint32_t GameObjectCreateAtSourceTransform(uint32_t eax, uint32_t type)
{
	uint32_t eax_2 = 0, edx = 0, family = 0, handle = 0, ignored = 0, ignored_2 = 0, start_data = 0, start_data_size = 0;
	uint32_t saved_type = 0;

	g_esp = g_esp - 0x38u;
	saved_type = type;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
	start_data_size = 0x38u;
	start_data = g_esp;
	type = saved_type;
	family = 5u;
	MEM32(g_esp + 0x2Cu) = Node_rotation_BITS(edx)[8];
	MEM32(g_esp + 0x30u) = 0x42C80000u;
	MEM32(g_esp + 0x34u) = 0x42C80000u;
	GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 0x38u;
	return eax_2;
}

/* Resolves the source game object by handle, copies its position and transform fields, derives
   heading/pitch/roll with MatrixGetHeadingPitchRoll, then calls GameObjectCreate for a type-2, 0x5C-byte
   object and passes its position to LevelTerrainGetHeight, raising the created object's height with
   GameObjectMoveTo when the placement result is not -1.0. */
uint32_t GameObjectCreatePlacedAtSourceTransform(uint32_t ebx, uint32_t type, uint32_t source_handle, uint32_t arg3, uint32_t arg4)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, edi = 0, edx = 0, esi = 0, family = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, ignored_4 = 0, matrix = 0, moved_handle = 0, pitch = 0, point = 0, position = 0, roll = 0, start_data = 0, start_data_size = 0;
	uint32_t stack = 0, saved_arg4 = 0, saved_arg3 = 0, saved_type = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x74u;
	saved_type = type;
	saved_arg3 = arg3;
	saved_arg4 = arg4;
	ebp = source_handle;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	x86_rep_stos32(g_esp + 0x18u, 0u, 0x17u);
	MEM32(g_esp + 0x4Cu) = 0u;
	roll = g_esp + 8u;
	MEM32(g_esp + 0x6Cu) = saved_arg4;
	pitch = g_esp + 4u;
	heading = g_esp;
	matrix = esi + 0x88u;
	MEM32(g_esp + 0x54u) = 0u;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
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
	start_data_size = 0x5Cu;
	start_data = g_esp + 0x18u;
	type = saved_type;
	family = 2u;
	MEM32(g_esp + 0x60u) = saved_arg3;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_2);
	MEM32(g_esp + 0xCu) = Node_position_BITS(esi)[0];
	edi = eax;
	MEM32(g_esp + 0x10u) = Node_position_BITS(esi)[1];
	point = g_esp + 0xCu;
	MEM32(g_esp + 0x14u) = Node_position_BITS(esi)[2];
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

/* Resolves the source game object by handle, copies its NUL-terminated name into a parameter block
   together with PadGetNthOpenPort(1), and calls GameObjectCreate for a type-1, 0x48-byte game object,
   returning the new handle through p_eax. */
uint32_t GameObjectCreatePlayerOnOpenPort(uint32_t eax, uint32_t type)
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

/* Creates a game object of type 7 through GameObjectCreate from a 0x44-byte descriptor whose string
   comes from GameObjectResolveHandle for the handle, returning the new handle in *p_eax. */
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
	eax = GameObjectResolveHandle(object_handle);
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

/* Sends the object's position and orientation (0x7C-0xA8, 0x30 bytes) to the object referenced by its
   field 0xD0 with GameObjectSendMessage message 0xF000. */
void GameObjectSendTransformToChild(uint32_t eax)
{
	uint32_t data = 0, data_size = 0, ecx = 0, edx = 0, message_id = 0, receiver = 0, sender = 0;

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
		receiver = PlayerStandInEntityNode_object(eax);
		sender = 0u;
		message_id = 0xF000u;
		x86_call(GameObjectSendMessage, 0x0004C9D0u, 5, message_id, sender, receiver, data, data_size);
	}
	g_esp = g_esp + 0x30u;
}

/* Computes the object's turn damping factor and clamps it to 0.75, scales the object's turn fields into
   a rate clamped between the config's negative and positive turn limits, writes it into the output
   vector, and when the object's turn/yaw values are set calls GameObjectUpdateRollTurn to fill the
   output's yaw value. */
uint32_t GameObjectUpdateTurnRate(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t mass)
{
	uint32_t ecx = 0, edx = 0, entity = 0, entity_handle = 0, ignored = 0, mass_2 = 0, mode = 0, spec = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_handle = handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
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
			mode = 1u;
			mass_2 = saved_mass;
			spec = edi;
			entity = esi;
			entity_handle = saved_handle;
			GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
				mode = 1u;
				mass_2 = saved_mass;
				spec = edi;
				entity = esi;
				entity_handle = saved_handle;
				GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
				mode = 1u;
				mass_2 = saved_mass;
				spec = edi;
				entity = esi;
				entity_handle = saved_handle;
				GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
		mode = 1u;
		mass_2 = saved_mass;
		spec = edi;
		entity = esi;
		entity_handle = saved_handle;
		GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Normalizes the object's direction with VectorNormalize, derives a damping factor and clamps the aim
   value to the limits held by the target object, then calls GameObjectUpdateRollTurn and stores its
   result. */
uint32_t GameObjectUpdateAimRotation(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t handle, uint32_t mass)
{
	uint32_t ecx = 0, edx = 0, entity = 0, entity_handle = 0, ignored = 0, mass_2 = 0, mode = 0, spec = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_handle = handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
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
			mode = edx;
			mass_2 = saved_mass;
			spec = edi;
			entity = esi;
			entity_handle = saved_handle;
			GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
		mode = edx;
		mass_2 = saved_mass;
		spec = edi;
		entity = esi;
		entity_handle = saved_handle;
		GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Resolves the GameObject handle stored at offset 0x278 of object through GameObjectFromHandle (falling
   back to GameObjectLastObject), and when that resolves to null sets bit 1 of the flags at offset 0x10
   of entry and clears the word at offset 0xE. */
uint32_t GameObjectResolveHandleField(uint32_t entry, uint32_t object)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry = 0;

	saved_entry = entry;
	eax = CollisionHullEntity_ship(object);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* Searches the GameObjectFamilies object lists for the game object nearest to the caller's position that
   is within a maximum distance and inside a cos(80?) cone of its facing, returning that object's handle
   through p_eax. */
void GameObjectFindNearestTargetInCone(uint32_t ebx, uint32_t ebp, uint32_t entity, uint32_t own_aim, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t a = 0, b = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, out = 0;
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

/* Returns the object's current target at slot 0x298, otherwise picks among the candidate handles at
   0x1DC..0x1E8 the one with the smallest timer at 0x1EC..0x1F8, or calls
   GameObjectFindNearestTargetInCone to search for one when none resolves. */
uint32_t GameObjectResolveTarget(uint32_t ebx, uint32_t ebp, uint32_t edi, uint32_t entity)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, own_aim = 0;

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
	{
		handle = ecx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		own_aim = 1u;
		entity = esi;
		GameObjectFindNearestTargetInCone(ebx, ebp, entity, own_aim, &eax, &esi, &edi);
		MEM32(esi + 0x298u) = eax;
	}
	return edi;
}

/* Resolves the object named by the handle with GameObjectFromHandle and its target with
   ObjectGetTargetHandle, then places the node at object+0x194 at or toward the target's position with
   ObjectSetNodePosition, caching the target position at object+0x2A8 and using VectorAngleLessThan and
   VectorScaleAdd, driven by the state at object+0x2A0. */
uint32_t GameObjectUpdateNodeTowardsTarget(uint32_t node_handle)
{
	uint32_t aim_point = 0, aim_point_2 = 0, angle = 0, base = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, esi = 0, handle = 0, handle_a = 0, handle_b = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node = 0, object = 0, object_a = 0, out = 0, point = 0, position = 0, scale = 0, shooter = 0, shooter_position = 0, shooter_velocity = 0, speed = 0, speed_2 = 0, target = 0, target_2 = 0, vector = 0;
	uint32_t stack = 0, stack_200000 = 0;
	uint32_t t1 = 0, t2 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = node_handle;
	ebp = stack_200000;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	entity = esi;
	eax = ObjectGetTargetHandle(entity);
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
	ecx = MEM32(esi + 0xACu);
	aim_point = g_esp + 0xCu;
	speed_2 = MEM32(MEM32(ecx + 0x14u));
	target = ebx;
	shooter = esi;
	WeaponComputeInterceptAimPoint(eax, ecx, shooter, target, speed_2, aim_point);
	aim_point_2 = g_esp;
	speed = MEM32(MEM32(MEM32(esi + 0xB4u) + 0x14u));
	target_2 = ebx;
	shooter_velocity = esi + 0x14u;
	shooter_position = esi + 8u;
	EntityComputeLeadPoint(shooter_position, shooter_velocity, target_2, speed, aim_point_2);
	handle_b = stack_200000;
	object_a = edi;
	handle_a = ebp;
	ObjectPairIsVisibleByHandle(handle_a, object_a, handle_b, &eax, &ebp);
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
		position = g_esp + 0xCu;
		node = 1u;
		handle = MEM32(esi + 0x194u);
		ObjectSetNodePosition(handle, node, position);
		position = g_esp;
		node = 2u;
		handle = MEM32(esi + 0x194u);
		ObjectSetNodePosition(handle, node, position);
		if (MEM32(edi + 0x2B8u) != 0u)
		{
			stack = ebx + 0xB8u;
			node = 0u;
			handle = MEM32(esi + 0x194u);
			position = stack;
			eax = ObjectSetNodePosition(handle, node, position);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		angle = MEM32(MEM32(edi + 0x2A4u) + 0x650u);
		point = ebx + 0xB8u;
		object = esi;
		VectorAngleLessThan(object, point, angle, &eax, &ebp);
		if (eax != 0u)
		{
			stack = ebx + 0xB8u;
			node = 0u;
			handle = MEM32(esi + 0x194u);
			position = stack;
			eax = ObjectSetNodePosition(handle, node, position);
			g_esp = g_esp + 0x24u;
			return eax;
		}
		eax = MEM32(esi + 0x44u);
		ecx = MEM32(esi + 0x50u);
		MEM32(g_esp + 0x18u) = MEM32(esi + 0x38u);
		scale = 0x447A0000u;
		MEM32(g_esp + 0x1Cu) = eax;
		vector = g_esp + 0x18u;
		base = esi + 8u;
		out = g_esp + 0xCu;
		MEM32(g_esp + 0x20u) = ecx;
		VectorScaleAdd(out, base, vector, scale, &ignored_3, &ignored);
		position = g_esp + 0xCu;
		node = 0u;
		handle = MEM32(esi + 0x194u);
		eax = ObjectSetNodePosition(handle, node, position);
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
	handle = MEM32(esi + 0x194u);
	ObjectSetNodePosition(handle, node, position);
	if (MEM32(edi + 0x2B8u) == 0u)
	{
		angle = MEM32(MEM32(edi + 0x2A4u) + 0x650u);
		point = g_esp;
		object = esi;
		VectorAngleLessThan(object, point, angle, &eax, &ebp);
		if (eax == 0u)
		{
			ecx = MEM32(esi + 0x44u);
			edx = MEM32(esi + 0x50u);
			MEM32(g_esp + 0x18u) = MEM32(esi + 0x38u);
			scale = 0x447A0000u;
			vector = g_esp + 0x18u;
			MEM32(g_esp + 0x1Cu) = ecx;
			base = esi + 8u;
			out = g_esp;
			MEM32(g_esp + 0x20u) = edx;
			VectorScaleAdd(out, base, vector, scale, &ignored_3, &ignored);
		}
	}
	stack = g_esp;
	node = 0u;
	handle = MEM32(esi + 0x194u);
	position = stack;
	eax = ObjectSetNodePosition(handle, node, position);
	g_esp = g_esp + 0x24u;
	return eax;
}

/* Clones the global vcObject template with vcObjectClone into the object's node slot at +0x194 and
   configures it from the object's vector at +8 with LevelTerrainGetObject and ShadowCreateForObject. */
uint32_t GameObjectCreateNodeFromClone(uint32_t esi)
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
	eax = x86_call(ShadowCreateForObject, 0x00076A4Eu, 7, ground_object, scene_object, radius, height_limit, arg4, arg5, arg6);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Gets the object for the handle with GameObjectFromHandle, resolves its target with
   ObjectGetTargetHandle, and when a target exists calls WeaponComputeInterceptAimPoint and
   ObjectSetNodePosition to set the object's node position from the target. */
uint32_t GameObjectSetNodePositionFromTarget(uint32_t object_handle)
{
	uint32_t aim_point = 0, eax = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node = 0, position = 0, shooter = 0, speed = 0, target = 0;

	edi = object_handle;
	g_esp = g_esp - 0xCu;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	entity = esi;
	eax = ObjectGetTargetHandle(entity);
	if (eax != GameObjectLastHandle)
	{
		entity = esi;
		eax = ObjectGetTargetHandle(entity);
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax != 0u)
	{
		aim_point = g_esp;
		ecx = MEM32(MEM32(esi + 0xACu) + 0x14u);
		speed = MEM32(ecx);
		target = eax;
		shooter = esi;
		WeaponComputeInterceptAimPoint(eax, ecx, shooter, target, speed, aim_point);
		position = g_esp;
		node = 0u;
		handle = MEM32(esi + 0x194u);
		eax = ObjectSetNodePosition(handle, node, position);
	}
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Scans the 0x26 entries of the object array at 0x2AEB60 (stride 0x300, free when MEM32(entry + 0x4C) is
   0xFFFFFFFF), stores the found index in MEM32(pool + 0x7200) and returns the entry pointer, or 0 when
   none is free. */
uint32_t GameObjectAllocate(uint32_t pool)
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
	eax = 0u;
	return eax;
}

/* Stores MEM32(ai + 0x4C) into MEM32(entity + 0x198) and MEM32(ai + 0x298) into MEM32(entity + 0x184),
   or -1 and 0 when ai is null. */
void GameObjectSetRegistryIndex(uint32_t entity, uint32_t ai)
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

/* Stores the handle target_handle into MEM32(object + 0xBC) and clears bit 0x40000 of +4, after checking
   the object's flags at +8 and +0x70 and, for non-special handles, resolving it with
   GameObjectFromHandle and requiring its vtable slot 0xE8 to be non-null. */
void GameObjectSetTargetHandle(uint32_t object, uint32_t target_handle)
{
	uint16_t eax = 0;
	uint32_t eax_2 = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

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
			{
				handle = edi;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
			}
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

/* Sets the global at 0x20DCE4, calls EntityAIPoolReleaseCurrent on each of 0x26 objects 0x300 bytes
   apart, then resets the pool's fields at +0x7200/+0x7204/+0x7208. */
void GameObjectPoolReleaseAll(uint32_t pool)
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
			pool = edi;
			AIPool_current(edi) = esi;
			EntityAIPoolReleaseCurrent(pool);
		}
		esi++;
		ebx += 0x300u;
	} while ((int32_t)esi < 0x26);
	AIPoolReleasingAll = 0u;
	MEM32(edi + 0x7208u) = 0xFFFFFFFFu;
	AIPool_current(edi) = 0;
	AIPool_live_count(edi) = 0;
}

/* Resolves a game object handle with GameObjectFromHandle (following the parent handle at +0x44 for one
   object type, or NodeGetOwnPart for attached types) and copies three floats out of that object into the
   caller's vector, delegating to GameObjectCopyVector for one type; which object field the three floats
   come from depends on the handle's type bits, so whether this is position, velocity or another vector
   is uncertain. */
uint32_t GameObjectGetVector(uint32_t object_handle, uint32_t vector)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0, object = 0, out = 0;
	uint32_t saved_vector = 0;
	uint32_t jump_target = 0;

	saved_vector = vector;
	esi = object_handle;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x0009C7ABu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
			x86_call(ObjectHandleIsAlive, 0x0009C7F3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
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
			out = saved_vector;
			object = eax;
			GameObjectCopyVector(object, out);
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
			ecx = saved_vector;
			Vector3_x_BITS(ecx) = MEM32(eax);
			Vector3_y_BITS(ecx) = MEM32(eax + 4u);
			Vector3_z_BITS(ecx) = MEM32(eax + 8u);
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
			ecx = saved_vector;
			Vector3_x_BITS(ecx) = MEM32(eax + 0xCu);
			Vector3_y_BITS(ecx) = MEM32(eax + 0x10u);
			Vector3_z_BITS(ecx) = MEM32(eax + 0x14u);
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
			ecx = saved_vector;
			Vector3_x_BITS(ecx) = MEM32(MEM32(eax + 8u));
			Vector3_y_BITS(ecx) = MEM32(MEM32(eax + 8u) + 4u);
			Vector3_z_BITS(ecx) = MEM32(MEM32(eax + 8u) + 8u);
			eax = 1u;
			return eax;
		}
		ecx = saved_vector;
		Vector3_x_BITS(ecx) = MEM32(eax + 0x7Cu);
		Vector3_y_BITS(ecx) = MEM32(eax + 0x80u);
		Vector3_z_BITS(ecx) = MEM32(eax + 0x84u);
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
	ecx = saved_vector;
	Vector3_x_BITS(ecx) = MEM32(MEM32(eax + 8u));
	Vector3_y_BITS(ecx) = MEM32(MEM32(eax + 8u) + 4u);
	Vector3_z_BITS(ecx) = MEM32(MEM32(eax + 8u) + 8u);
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
	x86_call(ObjectHandleIsAlive, 0x0009C96Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
		x86_call(ObjectHandleIsAlive, 0x0009C9A2u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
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
   answer to message 0xF006, SceneObjectGetModel), a player's entity's; EntityLineOfSightClear compares
   it with what its ray hits. */
uint32_t GameObjectHandleGetModel(uint32_t object_handle)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t jump_target = 0;

	esi = object_handle;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x0009CBABu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
				SceneObjectGetModel(object_handle, &eax, &ecx);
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
			x86_call(ObjectHandleIsAlive, 0x0009CBF3u, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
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
	x86_call(ObjectHandleIsAlive, 0x0009CC8Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
		x86_call(ObjectHandleIsAlive, 0x0009CCD0u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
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
	x86_call(ObjectHandleIsAlive, 0x0009CD7Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
		x86_call(ObjectHandleIsAlive, 0x0009CDC0u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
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
	x86_call(ObjectHandleIsAlive, 0x0009CE7Bu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
		x86_call(ObjectHandleIsAlive, 0x0009CEB2u, 1, handle);
		eax = g_eax;
		ignored = g_ecx;
		ignored_2 = g_edx;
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

/* Resolves a handle with GameObjectFromHandle/GameObjectLastObject, follows the object chain at +0x44
   until an object whose handle type carries a rotation, and copies that 9-float matrix into the caller's
   out pointer (calling GameObjectCopyMatrix for one of the types), returning 1 on success and 0
   otherwise. */
uint32_t GameObjectHandleGetOrientationMatrix(uint32_t object_handle, uint32_t matrix)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object = 0, out = 0;
	uint32_t saved_matrix = 0;

	saved_matrix = matrix;
	esi = object_handle;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x0009CEFBu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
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
				out = saved_matrix;
				object = eax;
				GameObjectCopyMatrix(object, out);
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
			x86_call(ObjectHandleIsAlive, 0x0009CF3Cu, 1, handle);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
		} while (eax != 0u);
	}
	eax = 0u;
	return eax;
}

/* Resolves a handle, gets its orientation matrix with GameObjectHandleGetOrientationMatrix, converts it
   with MatrixGetHeadingPitchRoll and VectorSetFromHeadingPitch, and normalizes the resulting vector with
   VectorNormalize. */
void GameObjectHandleGetHeadingVector(uint32_t object_handle, uint32_t direction, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, out = 0, pitch = 0, roll = 0, vector = 0;
	uint32_t saved_direction = 0;
	uint32_t jump_target = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x30u;
	saved_direction = direction;
	esi = object_handle;
	handle = esi;
	x86_call(ObjectHandleIsAlive, 0x0009D04Eu, 1, handle);
	eax = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	if (eax != 0u)
	{
		eax = (((int32_t)esi >> 18) & 0x1Fu) - 1u;
		if (eax <= 5u)
		{
			jump_target = MEM32(MEM8(eax + 0x9D0C4u) * 4u + 0x9D0BCu);
			switch (jump_target)
			{
			case 0x09D071u:
				matrix_2 = g_esp + 0xCu;
				object_handle = esi;
				GameObjectHandleGetOrientationMatrix(object_handle, matrix_2);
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
	eax = 0u;
	g_esp = g_esp + 0x30u;
	*p_eax = eax;
}

/* Zeroes all twelve fields of a pool entry, as used by EntryPoolFreeEntry and SlotPoolsReset. */
uint32_t EntryPoolClearEntry(uint32_t pool_entry)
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

/* Not a function: the end of EntryPoolClearEntry: the same word stored at +4, +8 and +0xC. Nothing calls
   it. */
void EntryPoolClearEntryTail(uint32_t eax, uint32_t ecx)
{
	MEM32(eax + 4u) = ecx;
	MEM32(eax + 8u) = ecx;
	MEM32(eax + 0xCu) = ecx;
}

/* Allocates a pool entry with EntryPoolAllocEntry and fills its fields and two vectors from the
   arguments, returning the entry. */
uint32_t EntryPoolAllocInitializedEntry(uint32_t kind, uint32_t position, uint32_t arg2, uint32_t value, uint32_t rule, uint32_t point, uint32_t arg6, uint32_t row)
{
	uint32_t eax = 0, ecx = 0, pool_row = 0;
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
	{
		eax = 0u;
		return eax;
	}
	pool_row = eax;
	eax = EntryPoolAllocEntry(pool_row);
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
uint32_t TimedEventQueue(uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time, uint32_t row)
{
	uint32_t arg0 = 0, eax = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp) = sender;
	MEM32(g_esp + 8u) = due_time;
	eax = data;
	MEM32(g_esp + 4u) = target;
	arg0 = g_esp;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp + 0x10u) = eax;
	MEM32(g_esp + 0x18u) = row;
	eax = x86_call(TimedEventAddUndelivered, 0x0009D1DDu, 1, arg0);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* Builds a timed event from a sender, a target and an EventData and delivers it at once
   (TimedEventDeliverNow) without queueing it. */
uint32_t TimedEventSendNow(uint32_t data, uint32_t sender, uint32_t target, uint32_t due_time)
{
	uint32_t eax = 0, event = 0;

	g_esp = g_esp - 0x20u;
	MEM32(g_esp + 4u) = target;
	MEM32(g_esp + 8u) = due_time;
	eax = data;
	event = g_esp;
	MEM32(g_esp + 0xCu) = 1u;
	MEM32(g_esp) = sender;
	MEM32(g_esp + 0x10u) = eax;
	eax = TimedEventDeliverNow(event);
	g_esp = g_esp + 0x20u;
	return eax;
}

/* Resolves the object of arg1's handle field 0x44 with GameObjectFromHandle, builds the vector at
   object+0x60 from it through EntityApplyDamageAndInvokeTimers and GameObjectCopyVectorInto, and
   normalizes it with VectorNormalize (probably a direction toward that object). */
uint32_t GameObjectNormalizeDirectionToHandle(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t object, uint32_t entity_ai)
{
	uint32_t ai = 0, eax_2 = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_2 = 0, out = 0, vector = 0;
	double ignored64 = 0;

	esi = object;
	if (esi == 0u)
		return eax;
	edi = entity_ai;
	eax_2 = EntityAI_owner(edi);
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	entity = eax_2;
	ai = edi;
	EntityApplyDamageAndInvokeTimers(ai, entity);
	eax_2 = EntityAI_owner(edi);
	ecx = GameObjectLastHandle;
	if (eax_2 != ecx)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ecx, &ignored_2);
	}
	else
		eax_2 = GameObjectLastObject;
	esi += 0x60u;
	out = esi;
	object_2 = eax_2;
	GameObjectCopyVectorInto(object_2, out, &eax, &ecx);
	vector = esi;
	VectorNormalize(ecx, vector, &eax, &ebx, &ebp, &ignored64);
	return eax;
}

/* Sends data to the object's children with GameObjectSendMessageToChildren and draws each consecutive
   pair of the 0x30-byte vertices at esi+0xD8 (count at esi+0xD0) with LineVerticesDrawTransformed. */
void GameObjectDrawLineStrip(uint32_t object_handle, uint32_t object, uint32_t data)
{
	uint32_t data_2 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, line_color = 0, line_end = 0, line_start = 0, object_handle_2 = 0, rotation = 0, translation = 0;

	data_2 = data;
	object_handle_2 = object_handle;
	GameObjectSendMessageToChildren(object_handle_2, data_2, &ignored, &ignored_2);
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
			translation = 0u;
			eax = SpawnGroupNode_points(object) + edi;
			rotation = 0u;
			line_color = 0xFF00B400u;
			line_end = eax + 0x30u;
			line_start = eax;
			LineVerticesDrawTransformed(line_start, line_end, line_color, rotation, translation, &ignored, &ignored_2);
		}
		eax = SpawnGroupNode_point_count(object);
		ecx = ebx;
		edi += 0x30u;
	} while ((int32_t)ecx < (int32_t)eax);
}

/* Resolves object_handle and source_handle with GameObjectFromHandle and, when the global at 0x1BC474 is
   set, copies the twelve-dword block at source+0x7C into the destination's array at 0xD8 at slot slot. */
void GameObjectCopyMatrixToSlot(uint32_t object_handle, uint32_t source_handle, uint32_t slot)
{
	uint32_t eax = 0, ecx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_slot = 0, saved_source_handle = 0;

	saved_source_handle = source_handle;
	saved_slot = slot;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = saved_source_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* Walks the child handles at +0xE8 whose +0x194 scene object is set, resolves each with
   GameObjectFromHandle and calls vcSceneObjectChangeFlags with the object's +0x194 and the two flag
   masks. */
uint32_t GameObjectChildrenChangeSceneFlags(uint32_t object_handle, uint32_t set_flags, uint32_t clear_flags)
{
	uint32_t clear = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0;
	uint32_t saved_clear_flags = 0, saved_set_flags = 0;

	saved_set_flags = set_flags;
	saved_clear_flags = clear_flags;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
			eax = SpawnGroupNode_members_made(edi);
			ebx++;
			esi += 4u;
		} while ((int32_t)ebx < (int32_t)eax);
	}
	return eax;
}

/* Clones the vcObject at ebx+0xD4 with vcObjectClone, copies its name over with
   vcObjectGetName/vcObjectSetName, and stores the clone at +0xD4 of the object named by the arg2 handle. */
void GameObjectCloneAttachedObject(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, name = 0;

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
	handle = WaterNode_object(object);
	eax = x86_call(vcObjectClone_entry, 0x000A36F9u, 1, handle);
	handle = WaterNode_object(object);
	esi = eax;
	eax = x86_call(vcObjectGetName_entry, 0x000A3707u, 1, handle);
	name = eax;
	handle = esi;
	x86_call(vcObjectSetName_entry, 0x000A370Eu, 2, handle, name);
	MEM32(edi + 0xD4u) = esi;
}

/* Returns the attached vcObject stored at +0xD4 of the object named by object_handle, or 0 when the
   handle resolves to no object. */
void GameObjectGetAttachedObject(uint32_t object_handle, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t eax = 0, handle = 0, ignored = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, p_ecx, &ignored);
	}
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

/* Gets the GameObject from object_handle and calls vcRectSet to set its rect at offset 4 from the four
   ints at rect. */
void GameObjectSetRect(uint32_t object_handle, uint32_t rect)
{
	uint32_t bottom = 0, eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, rect_2 = 0, right = 0, top = 0;
	uint32_t saved_rect = 0;

	saved_rect = rect;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = saved_rect;
	bottom = vcRect_bottom(ecx);
	right = vcRect_right(ecx);
	top = vcRect_top(ecx);
	left = vcRect_left(ecx);
	rect_2 = eax + 4u;
	ignored_3 = x86_call(vcRectSet_entry, 0x000A5168u, 5, rect_2, left, top, right, bottom);
}

/* Validates and reattaches the object's target handle with AITakeAssignedTarget, AITakeLinkedTarget and
   HandleIsValidTarget, sets the owner entity's target through EntitySetTarget and
   GameObjectSetTargetHandle, and sends message 0x3EE or 0x3EF depending on whether a target was found. */
void GameObjectUpdateTarget(uint32_t ai_data, uint32_t owner_entity)
{
	uint32_t ai = 0, data = 0, data_size = 0, delay_ms = 0, eax = 0, ebx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_3 = 0, message_id = 0, object = 0, receiver = 0, sender = 0, target_handle = 0, target_handle_2 = 0;
	uint32_t stack = 0;

	esi = ai_data;
	stack = 0u;
	if (esi != 0u)
	{
		ebx = owner_entity;
		if (ebx == 0u || ((EntityAI_flags(esi) >> 8) & 1u) != 0u)
			return;
		if ((MEM8(EntityAI_target_flags_VA(esi)) & 4u) != 0u)
		{
			entity = ebx;
			ai = esi;
			AITakeAssignedTarget(ai, entity);
		}
		if ((MEM8(EntityAI_target_flags_VA(esi)) & 2u) != 0u)
		{
			entity = ebx;
			ai = esi;
			AITakeLinkedTarget(ai, entity);
		}
		target_handle_2 = EntityAI_target(esi);
		eax = HandleIsValidTarget(target_handle_2);
		if ((uint32_t)EntityAI_detail(esi) != 0u && (EntityAI_channels(esi) & AIChannelMask) != 0u)
		{
			edi = EntityAI_group(esi);
			if (eax == 0u || AIGroup_count(edi) > 1)
			{
				entity = ebx;
				EntityAI_target(esi) = 0u;
				EntitySetTarget(entity);
				entity = ebx;
				eax = ObjectGetTargetHandle(entity);
				target_handle = eax;
				object = esi;
				GameObjectSetTargetHandle(object, target_handle);
				handle = EntityAI_target(esi);
				x86_call(ObjectHandleIsAlive, 0x000A6455u, 1, handle);
				eax = g_eax;
				ignored = g_ecx;
				ignored_3 = g_edx;
				if (eax == 0u)
				{
					edi = 0x100000u;
					if ((0x100000u & EntityAI_state_flags(esi)) != 0u)
					{
						eax = EntityAI_owner(esi);
						data_size = 0u;
						data = 0u;
						receiver = eax;
						sender = eax;
						message_id = 0x3EFu;
						x86_call(GameObjectSendMessage, 0x000A648Du, 5, message_id, sender, receiver, data, data_size);
						eax = EntityAI_state_flags(esi) & ~0x100000u;
						EntityAI_state_flags(esi) = eax;
						delay_ms = stack + 0x14u;
						entity = ebx;
						ai = esi;
						AIScheduleStateStart(eax, ai, entity, delay_ms);
						return;
					}
					if (eax != 0u)
					{
						if ((EntityAI_state_flags(esi) & edi) == 0u)
						{
							eax = EntityAI_owner(esi);
							data_size = 0u;
							data = 0u;
							receiver = eax;
							sender = eax;
							message_id = 0x3EEu;
							x86_call(GameObjectSendMessage, 0x000A64BDu, 5, message_id, sender, receiver, data, data_size);
							eax = EntityAI_state_flags(esi) | edi;
							EntityAI_state_flags(esi) = eax;
						}
					}
					delay_ms = stack + 0x14u;
					entity = ebx;
					ai = esi;
					AIScheduleStateStart(eax, ai, entity, delay_ms);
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
				data_size = 0u;
				data = 0u;
				receiver = eax;
				sender = eax;
				message_id = 0x3EEu;
				x86_call(GameObjectSendMessage, 0x000A64BDu, 5, message_id, sender, receiver, data, data_size);
				eax = EntityAI_state_flags(esi) | edi;
				EntityAI_state_flags(esi) = eax;
			}
			delay_ms = stack + 0x14u;
			entity = ebx;
			ai = esi;
			AIScheduleStateStart(eax, ai, entity, delay_ms);
			return;
		}
		edi = 0x100000u;
		if ((0x100000u & EntityAI_state_flags(esi)) != 0u)
		{
			eax = EntityAI_owner(esi);
			data_size = 0u;
			data = 0u;
			receiver = eax;
			sender = eax;
			message_id = 0x3EFu;
			x86_call(GameObjectSendMessage, 0x000A648Du, 5, message_id, sender, receiver, data, data_size);
			eax = EntityAI_state_flags(esi) & ~0x100000u;
			EntityAI_state_flags(esi) = eax;
			delay_ms = stack + 0x14u;
			entity = ebx;
			ai = esi;
			AIScheduleStateStart(eax, ai, entity, delay_ms);
			return;
		}
		if (eax != 0u)
		{
			if ((EntityAI_state_flags(esi) & edi) == 0u)
			{
				eax = EntityAI_owner(esi);
				data_size = 0u;
				data = 0u;
				receiver = eax;
				sender = eax;
				message_id = 0x3EEu;
				x86_call(GameObjectSendMessage, 0x000A64BDu, 5, message_id, sender, receiver, data, data_size);
				eax = EntityAI_state_flags(esi) | edi;
				EntityAI_state_flags(esi) = eax;
			}
		}
		delay_ms = stack + 0x14u;
		entity = ebx;
		ai = esi;
		AIScheduleStateStart(eax, ai, entity, delay_ms);
		return;
	}
}

/* Builds a 10-entry table of the object's +0x18 handles with each referenced object's +0x4C float and
   +0x44 handle flag, sorts it with crt_qsort, and writes the ordered handles back into +0x18. */
void GameObjectSortLinkedHandlesByKey(uint32_t node)
{
	uint32_t zero = 0;
	uint32_t base = 0, compare = 0, count = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, size = 0;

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
	compare = 0xA8AA0u;
	size = 0xCu;
	count = 0xAu;
	base = g_esp;
	x86_call(crt_qsort, 0x000A9B63u, 4, base, count, size, compare);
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

/* Computes the distance from this+0xD8 to the point point and returns 1 when it is at least four times
   arg1's object +0x30 and at least 10, else 0. */
uint32_t GameObjectIsPointFarFromPosition(uint32_t object, uint32_t entity, uint32_t point)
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
	{
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Decrements the +0x38 count of the object referenced by this+0xC8, clears +0xC8 into +0xD0 and the +4
   flags, then calls AIActionStop on the object resolved from this+0x44 (or GameObjectLastObject) with
   this. */
uint32_t GameObjectDetachAttachment(uint32_t ai_data)
{
	uint32_t ai = 0, eax = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, node_handle = 0;

	esi = ai_data;
	node_handle = EntityAI_path(esi);
	eax = NodeGetOwnPart(node_handle);
	if (eax != 0u)
		MEM32(eax + 0x38u) = MEM32(eax + 0x38u) - 1u;
	eax = EntityAI_owner(esi);
	edx = EntityAI_state_flags(esi) & ~0x20400u;
	EntityAI_previous_path(esi) = EntityAI_path(esi);
	EntityAI_path(esi) = 0u;
	EntityAI_state_flags(esi) = edx;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ai = esi;
		eax = AIActionStop(eax, ai);
		return eax;
	}
	eax = GameObjectLastObject;
	ai = esi;
	eax = AIActionStop(eax, ai);
	return eax;
}

/* Validates this+0xCC against arg1's count, clamps it to 0 or count-1 according to the +4 flags, and
   otherwise copies the position of the object resolved from this+0x44 into +0x58/+0x5C/+0x60 before
   calling GameObjectDetachAttachment. */
uint32_t GameObjectValidateAttachmentSlotIndex(uint32_t ai_data, uint32_t part)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

	edx = part;
	esi = ai_data;
	ecx = EntityAI_path_node(esi);
	if ((int32_t)ecx >= 0 && (int32_t)ecx < (int32_t)MEM32(edx))
	{
		eax = 1u;
		return eax;
	}
	eax = EntityAI_state_flags(esi);
	if (((eax >> 8) & 0x18u) != 0u)
	{
		if (((eax >> 8) & 0x10u) == 0u)
		{
			if ((int32_t)ecx < 0)
			{
				EntityAI_state_flags(esi) = eax & ~0x200u;
				EntityAI_path_node(esi) = 0;
				eax = 1u;
				return eax;
			}
			EntityAI_path_node(esi) = MEM32(edx) - 1u;
			EntityAI_state_flags(esi) = eax | 0x200u;
			eax = 1u;
			return eax;
		}
		if (((eax >> 8) & 2u) == 0u)
		{
			EntityAI_path_node(esi) = 0;
			eax = 1u;
			return eax;
		}
		EntityAI_path_node(esi) = MEM32(edx) - 1u;
		eax = 1u;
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
	EntityAI_destination_BITS(esi)[0] = Entity_position_BITS(eax)[0];
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = Entity_position_BITS(eax)[1];
	eax = EntityAI_owner(esi);
	EntityAI_destination_BITS(esi)[1] = ecx;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ai_data = esi;
	EntityAI_destination_BITS(esi)[2] = Entity_position_BITS(eax)[2];
	GameObjectDetachAttachment(ai_data);
	eax = 0u;
	return eax;
}

/* Sorts the object's linked handles with GameObjectSortLinkedHandlesByKey when there is more than one,
   then, if the object's node entry is set, calls PathAddNode to add that node to the path. */
void GameObjectAddNodeToPath(uint32_t object, uint32_t path)
{
	uint32_t eax = 0, esi = 0, node = 0, node_index = 0, path_2 = 0;
	uint32_t saved_path = 0;

	saved_path = path;
	esi = object;
	eax = PathGraphNode_neighbour_count(esi);
	if ((int32_t)eax <= 0)
		return;
	if ((int32_t)eax > 1)
	{
		node = esi;
		GameObjectSortLinkedHandlesByKey(node);
	}
	eax = PathGraphNode_neighbours(esi)[0];
	if (PathGraphNode_open(PathNodes(eax)) == 0u)
		return;
	node_index = eax;
	path_2 = saved_path;
	PathAddNode(path_2, node_index);
}

/* Sets the object's attachment slot index at offset 0xCC, validates it with
   GameObjectValidateAttachmentSlotIndex, and copies the slot's three vectors from the attachment table
   into the object. */
uint32_t GameObjectSetAttachmentSlotIndex(uint32_t object, uint32_t table, uint32_t slot)
{
	uint32_t ai_data = 0, eax = 0, edi = 0, esi = 0, part = 0;

	esi = object;
	edi = table;
	part = edi;
	ai_data = esi;
	EntityAI_path_node(esi) = slot;
	eax = GameObjectValidateAttachmentSlotIndex(ai_data, part);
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

/* Resolves the handle with GameObjectFromHandle, stores it as the object's target at 0xC8, resets the
   tracking state at 0xD8-0xE0/0xE4/0x274-0x280, sets the 0x400/0x800/0x1000/0x20000/0x800000/0x1000000
   bits via FlagsSetMask, then picks the nearest point of the target from NodeGetOwnPart and applies it
   with GameObjectSetAttachmentSlotIndex. */
uint32_t GameObjectSetTarget(uint32_t ai_data, uint32_t target_node, uint32_t direction, uint32_t attach_flags)
{
	uint32_t ai = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_handle = 0, esi = 0, flags = 0, flags_2 = 0, from_position = 0, handle = 0, ignored = 0, ignored_2 = 0, mask = 0, max_distance = 0, node_handle = 0, object = 0, set = 0, slot = 0, table = 0, target_handle = 0, to_position = 0;
	uint32_t stack = 0, saved_edx_2 = 0, saved_edx = 0, stack_10 = 0, stack_14 = 0, stack_18 = 0, saved_attach_flags = 0, saved_direction = 0, stack_1FFFFC = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, f2 = 0;

	stack_200000 = ai_data;
	stack_1FFFFC = target_node;
	saved_direction = direction;
	saved_attach_flags = attach_flags;
	esi = stack_200000;
	eax = EntityAI_owner(esi);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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
	ai = esi;
	EntityAI_route_count(esi) = 0;
	EntityAI_route_cost_BITS(esi) = 0u;
	EntityAI_route_found(esi) = 0u;
	EntityAI_route_index(esi) = 0;
	AIActionStop(eax, ai);
	if (EntityAI_path(esi) != 0u)
	{
		ai_data = esi;
		GameObjectDetachAttachment(ai_data);
	}
	eax = stack_1FFFFC;
	if (eax == ebp)
		return eax;
	node_handle = eax;
	eax = NodeGetOwnPart(node_handle);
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
	set = ebx & 0x400u;
	MEM32(edi + 0x38u) = MEM32(edi + 0x38u) + 1u;
	ebp = esi + 4u;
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
		flags_2 = 0u;
		max_distance = float_to_bits((float)x87_round(x87_float(stack_1FFFFC) + 1.0));
		target_handle = 0u;
		entity_handle = MEM32(esi + 0x44u);
		to_position = MEM32(edi + 8u) + eax;
		from_position = edx;
		EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle, max_distance, flags_2, &eax, &ebx, &ebp, &esi);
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
	slot = eax;
	table = edi;
	object = esi;
	eax = GameObjectSetAttachmentSlotIndex(object, table, slot);
	if (MEM32(esi + 0xC8u) != MEM32(esi + 0xD0u))
		MEM32(ebp) = MEM32(ebp) | 0x100u;
	return eax;
}

/* Finds the entity nearest a point with EntityListFindNearestByMaxAxisDistance, clears the object's node
   list, computes the route with PathFindNodeRoute and copies the result into the object's state with
   PathFindRouteCopyToEntity. */
void GameObjectComputePathToNearestEntity(uint32_t edi, uint32_t ai, uint32_t point, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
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
	eax = EntityListFindNearestByMaxAxisDistance(position);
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
			eax = EntityListFindNearestByMaxAxisDistance(position);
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

/* Forwards the event to the object's children with GameObjectSendMessageToChildren, then draws its
   indexed line list transformed with color 0xFF00B400 and bounds (-1,-1,-1)..(1,1,1) through
   IndexedLineListDrawTransformed and GameObjectDrawTransformedBoundingBox, calling
   IndexedLineListDrawScaled with 3.0 when ebp_2 is 0. */
void GameObjectDrawIndexedLineList(uint32_t object, uint32_t esi, uint32_t node_handle, uint32_t sender)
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
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	color_2 = 0xFF00B400u;
	bounds = g_esp;
	object_handle = saved_node_handle;
	GameObjectDrawTransformedBoundingBox(object_handle, bounds, color_2);
	if (ebp == 0u)
	{
		percent = 0x40400000u;
		color = edi;
		box = ebx;
		object_2 = esi;
		IndexedLineListDrawScaled(object_2, box, color, percent);
	}
	g_esp = g_esp + 0x18u;
}

/* When the object's field 0xC8 is 1 it copies its position (0x7C-0x84) and, while 0xE0 and 0xD0 are 0,
   its 3x3 matrix (0x88-0xA8) into the globals at 0x24EC00. */
void GameObjectSaveTransformToGlobals(uint32_t eax)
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

/* Builds the global transform at 0x24EC00 from the object's +0x7C position and +0x88 orientation,
   resolving its +0xD0 parent through GameObjectFromHandle and sending GameObjectSendMessage 0xF003
   before composing with CameraBuildLookAt and MatrixGetHeadingPitchRoll. */
void GameObjectBuildWorldTransform(uint32_t eax, uint32_t ebp, uint32_t arg0)
{
	uint32_t a = 0, angle_delta = 0, b = 0, camera_object = 0, data = 0, data_size = 0, eax_2 = 0, ebp_2 = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, eye = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, matrix = 0, message_id = 0, node_handle = 0, object_handle = 0, out = 0, pitch = 0, placed_handle = 0, position = 0, receiver = 0, roll = 0, sender = 0, target = 0, up = 0;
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
			handle = ecx;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
			handle = ecx;
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
			ecx = Players(0);
			edx = GameObjectLastHandle;
			edi = GameObjectLastObject;
		}
		else
			eax_2 = edi;
		if (Player_entity(eax_2) != edx)
		{
			if (ecx != edx)
			{
				handle = ecx;
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
			}
			else
				eax_2 = edi;
			handle = Player_entity(eax_2);
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		eax_2 = x86_call(GameObjectSendMessage, 0x000AD5C7u, 5, message_id, sender, receiver, data, data_size);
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
	GameObjectSendRecursiveMessageResult(object_handle);
	g_esp = g_esp + 0x48u;
}

/* Sets the indexed value at index, calls TextLabelElementSetEnabled for the matching indexed object, and
   moves the selection with MenuListScreenRefresh when that index is selected. */
void GameObjectSetIndexedValue(uint32_t object_handle, uint32_t index, uint32_t value, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ebx = 0, edi = 0, element_handle = 0, enabled = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen_handle = 0, screen_object = 0;
	uint32_t saved_value = 0, saved_index = 0;

	saved_index = index;
	saved_value = value;
	eax = GameObjectLastHandle;
	ebx = object_handle;
	if (ebx != eax)
	{
		handle = ebx;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		enabled = eax;
		MEM32(esi + edi * 4u + 0x2C0u) = eax;
		element_handle = MEM32(esi + edi * 4u + 0x374u);
		TextLabelElementSetEnabled(element_handle, enabled);
		eax = MenuListScreen_selected(esi);
		if (eax != edi)
		{
			*p_eax = eax;
			return;
		}
		if ((int32_t)eax > 0)
		{
			screen_object = esi;
			screen_handle = ebx;
			MenuListScreen_selected(esi) = eax - 1u;
			*p_eax = eax;
			MenuListScreenRefresh(screen_handle, screen_object, p_eax, &ignored_3, p_ebp);
			return;
		}
		screen_object = esi;
		screen_handle = ebx;
		MenuListScreen_selected(esi) = eax + 1u;
		*p_eax = eax;
		MenuListScreenRefresh(screen_handle, screen_object, p_eax, &ignored_3, p_ebp);
		return;
	}
	*p_eax = eax;
}

/* Resolves a game object from a handle with GameObjectFromHandle (or uses GameObjectLastObject), clears
   its selection field, and passes its selection id to MenuListScreenClearChosen. */
uint32_t GameObjectClearSelection(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	MEM32(eax + 0x140u) = 0u;
	list = MEM32(eax + 0x13Cu);
	return MenuListScreenClearChosen(list);
}

/* Gets the game object from vcSceneObjectGetUser for scene_object and sends it message 0xF002 through
   GameObjectSendMessage with a 0x1C-byte payload built from the user data and arg0, arg1, arg3. */
void SceneObjectSendUserMessage(uint32_t sender, uint32_t hit, uint32_t scene_object, uint32_t hit_position)
{
	uint32_t data = 0, data_size = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, message_id = 0, receiver = 0, sender_2 = 0;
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
		x86_call(GameObjectSendMessage, 0x000C7621u, 5, message_id, sender_2, receiver, data, data_size);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Banks the entity at arg1. Its target roll (+0x70) is 0 unless mode (arg4) is 2 and a player controls
   it (a Player's +0x44 is arg0); then it is +-90 by the sign of the roll command +0x68 (motion_flags
   0x20/0x10), or the stick's turn (+0x60) times a constant. It wraps the roll (+0x6C, plus 180 with flag
   0x800) to +-180 and snaps it onto the target when it is there and at rest; otherwise it sets the
   command +0x68 toward the target and returns the roll torque, clamped by the spec's roll thrust (its
   brake when that opposes the spin). */
void GameObjectUpdateRollTurn(uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t mass, uint32_t mode, uint32_t *p_ebx, double *p_f0)
{
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		f0 = x87_float(stack_1FFFFC);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	eax = Players(1);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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

/* Sets the 0xD0 vcObject slot of game object edi to the vcObject at esi+0x74 (referenced with
   vcObjectAddRef) or to a new vcObjectCreate of type 3 initialized to unit scale with 0x447A0000 and 4,
   then sets bit 0x40 of edi+0x40, after GameObjectCopyFromTemplate. */
void GameObjectInitModel(uint32_t eax, uint32_t template, uint32_t object)
{
	uint32_t eax_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, template_2 = 0, type = 0;

	template_2 = template;
	object_handle = eax;
	GameObjectCopyFromTemplate(object_handle, template_2);
	eax_2 = NodeStart_argument(template);
	if (eax_2 != 0u)
	{
		if ((int32_t)eax_2 > 0)
		{
			handle = eax_2;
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

/* Forwards the message with GameObjectSendMessageToChildren, then draws the object's bounding box with
   its color (read through vcClassByType) using LineVerticesDrawTransformed, BoundingBoxTransformByMatrix
   and IndexedLineListDrawTransformed, or the MatrixSetEulerAngles/4-vertex path when the +0x24 flag bit
   8 is clear. */
void GameObjectDrawBoundingBox(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t draw_data)
{
	uint32_t box = 0, center = 0, color = 0, data = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, heading = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, line_color_2 = 0, line_end = 0, line_start = 0, matrix = 0, object_handle = 0, object_handle_2 = 0, out = 0, pitch = 0, position = 0, radius = 0, result = 0, roll = 0, rotation = 0, rotation_2 = 0, rotation_3 = 0, translation = 0, translation_2 = 0;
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
	object_handle = MEM32(g_esp + 4u);
	data = MEM32(g_esp + 8u);
	GameObjectSendMessageToChildren(object_handle, data, &ignored, &ignored_2);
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
		out = MEM32(g_esp);
		heading = MEM32(g_esp + 4u);
		pitch = MEM32(g_esp + 8u);
		roll = MEM32(g_esp + 0xCu);
		MatrixSetEulerAngles(out, heading, pitch, roll);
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
			object_handle_2 = MEM32(g_esp);
			center = MEM32(g_esp + 8u);
			radius = MEM32(g_esp + 0xCu);
			color = MEM32(g_esp + 0x10u);
			matrix = MEM32(g_esp + 0x14u);
			GameObjectDrawOrientedOutline(object_handle_2, center, radius, color, matrix, &ignored, &ignored_2);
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
	LineVerticesDrawTransformed(line_start, line_end, line_color_2, rotation_3, translation_2, &ignored, &ignored_2);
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
	IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored, &ignored_2);
	g_esp = g_esp + 0x3Cu;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x80u;
	g_esp = g_esp + 0xCu;
}

/* For the game object named by the last argument, sends message 0xF001 to its vcSceneObjectGetUser
   result and a GameObjectsSendRadialMessage with a position/direction matrix, then creates
   EffectCreateInstance effects chosen by the object's type field (0xE, 0x13 or other) and returns 1. */
uint32_t GameObjectSendRadialMessageAndCreateEffects(uint32_t hit, uint32_t hit_position, uint32_t hit_direction, uint32_t object_handle)
{
	uint32_t attacker = 0, attacker_handle = 0, box = 0, center = 0, damage = 0, data = 0, data_size = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, inner_radius = 0, line_of_sight = 0, matrix = 0, matrix_2 = 0, message_id = 0, node = 0, outer_radius = 0, parent = 0, position = 0, position_2 = 0, radius = 0, receiver = 0, scale = 0, sender = 0, sender_2 = 0, skip_count = 0, skip_handles = 0, source_handle = 0, type = 0;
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	stack = HitRadialInnerRadius_BITS;
	stack_5C = HitRadialOuterRadius_BITS;
	if (esi == 0u)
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
		edx = Weapon_owner(esi);
		x86_rep_stos32(g_esp + 0x2Cu, 0u, 0xAu);
		data_size = 0x28u;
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
		data = g_esp + 0x2Cu;
		receiver = ebp;
		MEMF(g_esp + 0x48u) = (float)-FLOAT_AT(eax);
		sender_2 = 0u;
		message_id = 0xF001u;
		f0 = -FLOAT_AT(eax + 4u);
		MEM32(g_esp + 0x40u) = edx;
		MEMF(g_esp + 0x4Cu) = (float)f0;
		MEMF(g_esp + 0x50u) = (float)-FLOAT_AT(eax + 8u);
		x86_call(GameObjectSendMessage, 0x000C91EFu, 5, message_id, sender_2, receiver, data, data_size);
	}
	ecx = GameObjectLastHandle;
	MEM32(g_esp) = ebp;
	MEM32(g_esp + 4u) = Weapon_owner(esi);
	eax = Weapon_owner(esi);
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
	damage = float_to_bits((float)FLOAT_AT(WeaponSpec_damage(Weapon_weapon_spec(esi))));
	center = edi;
	attacker = eax;
	attacker_handle = Weapon_owner(esi);
	GameObjectsSendRadialMessage(attacker_handle, attacker, center, damage, inner_radius, outer_radius, skip_handles, skip_count, line_of_sight, &ignored_3, &ebx, &ebp, &esi, &edi);
	radius = float_to_bits((float)FLOAT_AT(MEM32(MEM32(esi) + 0x18u)));
	position_2 = edi;
	source_handle = MEM32(esi + 4u);
	sender = saved_object_handle;
	EntityApplyRadiusEffect(sender, source_handle, position_2, radius);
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

/* Adds the object for handle child_handle to the end of the list headed at parent_handle's +0x34,
   setting child_handle's owner field to parent_handle, using GameObjectFromHandle to resolve handles. */
void GameObjectListAdd(uint32_t parent_handle, uint32_t child_handle)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_parent_handle = 0;

	saved_parent_handle = parent_handle;
	eax = parent_handle;
	ebp = child_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ebx = eax;
	}
	else
		ebx = GameObjectLastObject;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
	MEM32(eax + 0x38u) = ebp;
	Trigger_previous_listed(edi) = esi;
	Trigger_next_listed(edi) = 0u;
	Trigger_owner(edi) = saved_parent_handle;
}

/* Removes the object for handle arg1 from the list owned by the object for handle arg0, clearing its
   owner and list links, using GameObjectFromHandle. */
void GameObjectListRemove(uint32_t eax, uint32_t ebx)
{
	uint32_t eax_2 = 0, ebp = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;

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
		handle = ebx;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
			Trigger_owner(ebp) = 0u;
			Trigger_next_listed(ebp) = 0u;
			Trigger_previous_listed(ebp) = 0u;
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
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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

/* Walks the game object's parent chain (field 0x30) from the given handle, resolving each link with
   GameObjectFromHandle, and returns the handle of the ancestor whose handle type bits are 7 (probably
   the entity that owns the object). */
uint32_t GameObjectFindAncestor(uint32_t object_handle)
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

/* Copies the three floats at position into the game object's fields 0x7C..0x84 and clears field 0xAC
   when they change. */
uint32_t GameObjectSetPosition(uint32_t object_handle, uint32_t position)
{
	uint32_t eax = 0, ecx = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_position = 0;

	saved_position = position;
	eax = object_handle;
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
	edx = saved_position;
	if ((double)MoveToPointSteering_destination(ecx)[0] != (double)Vector3_x(edx) || (double)MoveToPointSteering_destination(ecx)[1] != (double)Vector3_y(edx) || (double)MoveToPointSteering_destination(ecx)[2] != (double)Vector3_z(edx))
		MoveToPointSteering_arrival_sent(ecx) = 0u;
	MoveToPointSteering_destination_BITS(ecx)[0] = Vector3_x_BITS(edx);
	eax = Vector3_y_BITS(edx);
	MoveToPointSteering_destination_BITS(ecx)[1] = eax;
	MoveToPointSteering_destination_BITS(ecx)[2] = Vector3_z_BITS(edx);
	return eax;
}

/* Resolves a game object handle with GameObjectFromHandle and copies the three dwords at vector into the
   object's fields at offsets 0x9C, 0xA0 and 0xA4. */
uint32_t GameObjectSetVector(uint32_t object_handle, uint32_t vector)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_vector = 0;

	saved_vector = vector;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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

/* GameObjectFollowLinkedObject resolves the object's handle with GameObjectFromHandle, computes a
   flag-controlled vector from its position toward the object in its first handle field, and stores it as
   the object's movement vector, setting the arrival flag when within range. */
uint32_t GameObjectFollowLinkedObject(uint32_t steering_handle)
{
	uint8_t eax_2 = 0;
	uint32_t a = 0, a_2 = 0, b = 0, b_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, out = 0, result = 0, scale = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_2C = 0, stack_30 = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0;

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
				VectorSubtract(out, a_2, b, &ignored_3, &ignored);
				scale = float_to_bits((float)x87_round(x87_float(stack_200000) / FLOAT_AT(edi + 0x94u)));
				vector_2 = g_esp;
				out = g_esp;
				VectorScale(out, vector_2, scale);
				vector_2 = g_esp;
				result = g_esp + 0x18u;
				f0 = Vector3NormalizeReturnLength(result, vector_2);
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
	Vector3NormalizeReturnLength(result, vector_2);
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

/* Resolves the handle with GameObjectFromHandle, then for each of four entries whose x86_icall slot test
   returns nonzero adds the entry's weight (esi-0x10) scaled position into the vec3 at arg0 and finally
   divides that vec3 by the summed weight when it is positive, so arg0 ends up holding the weighted
   average of the accepted entry positions. */
void GameObjectBlendWeightedPositions(uint32_t eax, uint32_t position)
{
	uint32_t arg0 = 0, eax_2 = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_position = 0;
	uint32_t t4 = 0;
	double f1 = 0, t1 = 0, t2 = 0, t3 = 0, t5 = 0;

	saved_position = position;
	edi = position;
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
	Vector3_x_BITS(edi) = 0u;
	Vector3_y_BITS(edi) = 0u;
	Vector3_z_BITS(edi) = 0u;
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

/* Tests line of sight between two entities with EntityLineOfSightClear, and on success stores the
   position into esi+0x10..0x18 and returns 1. */
void GameObjectPairTestLineOfSight(uint32_t start_position, uint32_t arg0, uint32_t arg1, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_steering)
{
	uint32_t steering = *p_steering;
	uint32_t eax = 0, entity_handle = 0, flags = 0, from_position = 0, max_distance = 0, target_handle = 0, to_position = 0;
	uint32_t saved_arg1 = 0;

	saved_arg1 = arg1;
	eax = Steering_entity(steering);
	flags = 0u;
	max_distance = 0u;
	target_handle = eax;
	entity_handle = eax;
	to_position = arg0;
	from_position = start_position;
	EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle, max_distance, flags, &eax, p_ebx, p_ebp, &steering);
	if (eax != 0u)
	{
		flags = 0u;
		max_distance = 0u;
		target_handle = MEM32(steering + 8u);
		entity_handle = MEM32(steering);
		to_position = saved_arg1;
		from_position = start_position;
		EntityLineOfSightClear(from_position, to_position, entity_handle, target_handle, max_distance, flags, &eax, p_ebx, p_ebp, &steering);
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

/* Resolves the two game object handles held at offsets 0 and 8 with GameObjectFromHandle and tests
   whether the two objects' volumes overlap (comparing VectorDistance's distance against three times the
   first object's vtable[0x30] value, then
   GameObjectPairTestLineOfSight/Vector3BuildBasis/VectorScale/VectorAdd box tests), calling
   SteeringSendControlInput to notify and storing 0, 1 or -1 in the second object's field 0x1C. */
void GameObjectPairTestOverlap(uint32_t eax)
{
	uint32_t a = 0, a_2 = 0, arg0 = 0, arg1 = 0, arg3 = 0, b = 0, b_2 = 0, bitangent = 0, destroy = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, object = 0, object_2 = 0, out = 0, scale = 0, start_position = 0, steering_handle = 0, tangent = 0, vector = 0;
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
		SteeringSendControlInput(steering_handle, object, kind, arg3, destroy);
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
	GameObjectPairTestLineOfSight(start_position, arg0, arg1, &eax_2, &ebx, &ebp, &esi);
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
	GameObjectPairTestLineOfSight(start_position, arg0, arg1, &eax_2, &ebx, &ebp, &esi);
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
	GameObjectPairTestLineOfSight(start_position, arg0, arg1, &eax_2, &ebx, &ebp, &esi);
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
	SteeringSendControlInput(steering_handle, object, kind, arg3, destroy);
	g_esp = g_esp + 0x54u;
}

/* For each timer slot from 0x10 to 0x4F whose first word is the handle arg0: when that object's array of
   sixteen timer ids at +0xA04 does not list the slot, clears the timer; when the object is gone, clears
   it too. */
void GameObjectTimersClearUnused(uint32_t object_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, timer_slot = 0;

	ebx = object_handle;
	esi = 0x10u;
	do
	{
		timer_slot = esi;
		eax = TimerGet(timer_slot);
		edi = eax;
		if (edi != 0u)
		{
			eax = MissionTimer_allocated(edi);
			if (eax == ebx)
			{
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
				}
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

/* Copies the three angles at transform+0x24 and the 3x3 orientation at transform into the game object's
   0xC and 0x18 fields and applies them to its scene object with SceneObjectSetTransform. */
void GameObjectSetTransformFrom(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, matrix = 0, position = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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
	{
		position = edx;
		matrix = esi;
		handle = eax;
		SceneObjectSetTransform(handle, matrix, position);
	}
}

/* Resolves the handle with GameObjectFromHandle and reads the object's scene object transform into
   transform and transform+0x24 with vcSceneObjectGetTransform. */
void GameObjectGetTransformInto(uint32_t object_handle, uint32_t transform)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, rotation = 0;
	uint32_t saved_transform = 0;

	saved_transform = transform;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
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

/* Sets a flag, attaches the pickup's scene object with vcSceneObjectAttach, gets its transform with
   vcSceneObjectGetTransform, and stores arg3 at +0x58. */
void SceneObjectAttach(uint32_t object, uint32_t data, uint32_t time)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, parent = 0, position = 0, rotation = 0, slot = 0;
	uint32_t saved_time = 0;

	saved_time = time;
	eax = data;
	esi = object;
	slot = 0xFFFFFFFFu;
	MEM32(eax) = 1u;
	parent = 0u;
	handle = Item_scene(esi);
	x86_call(vcSceneObjectAttach_entry, 0x000D782Cu, 3, handle, parent, slot);
	position = esi + 0xCu;
	rotation = esi + 0x18u;
	handle = Item_scene(esi);
	x86_call(vcSceneObjectGetTransform_entry, 0x000D783Du, 3, handle, rotation, position);
	ignored = g_eax;
	ignored_2 = g_ecx;
	Item_attach_time(esi) = saved_time;
}

/* Resolves the handle with GameObjectFromHandle and returns 1 when the object exists and bit 0 of its
   flag byte at +8 is clear, otherwise 0. */
uint32_t GameObjectIsAlive(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u || (MEM8(eax + 8u) & 1u) != 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* Resets the object's counters, lifetime and scene flags, sets its position from data, builds its
   rotation matrix with MatrixSetEulerAngles, applies it with SceneObjectSetTransform and clears a scene
   flag with vcSceneObjectChangeFlags. */
void GameObjectInitTransform(uint32_t object, uint32_t data)
{
	uint32_t clear = 0, eax = 0, ebx = 0, esi = 0, groups = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, out = 0, pitch = 0, position = 0, roll = 0, set = 0;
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
	roll = ItemStart_angles_BITS(eax)[2];
	pitch = ItemStart_angles_BITS(eax)[1];
	heading = ItemStart_angles_BITS(eax)[0];
	ebx = esi + 0x18u;
	out = ebx;
	MatrixSetEulerAngles(out, heading, pitch, roll);
	position = esi + 0xCu;
	matrix = ebx;
	handle = Item_scene(esi);
	SceneObjectSetTransform(handle, matrix, position);
	clear = 4u;
	set = 0u;
	handle = Item_scene(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x000D78F5u, 3, handle, set, clear);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	groups = 0x20u;
	handle = Item_scene(esi);
	vcSceneObjectSetCollisionGroups(handle, groups);
}

/* Subtracts the frame delta at time+8 from the object's 0x48 lifetime and, when it drops below zero with
   flag bit 4 set, runs GameObjectsSendRadialMessage, returning 1 when the timer has just expired. */
void GameObjectTickLifetimeTimer(uint32_t ebp, uint32_t object, uint32_t time, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_edi)
{
	uint32_t attacker = 0, attacker_handle = 0, center = 0, damage = 0, eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, inner_radius = 0, line_of_sight = 0, outer_radius = 0, skip_count = 0, skip_handles = 0;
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
			line_of_sight = edx;
			skip_count = edx;
			eax = esi;
			MEM32(g_esp) = edx;
			MEM32(g_esp + 4u) = edx;
			skip_handles = g_esp;
			outer_radius = MEM32(MEM32(eax + 8u));
			esi = MEM32(MEM32(eax + 4u));
			inner_radius = esi;
			damage = MEM32(MEM32(eax));
			center = ecx + 0xCu;
			attacker = edx;
			attacker_handle = edx;
			GameObjectsSendRadialMessage(attacker_handle, attacker, center, damage, inner_radius, outer_radius, skip_handles, skip_count, line_of_sight, &ignored, p_ebx, &ebp, &esi, p_edi);
		}
	}
	eax = 1u;
	g_esp = g_esp + 8u;
	*p_eax = eax;
}

/* Finds or creates a free motion slot for the scene object with MotionListFindFreeSlot and
   MotionListCreateEntry, sets its target from the object's fields, and starts the motion with
   ObjectMotionStart and LinkedObjectUnload. */
uint32_t MotionStart(uint32_t object)
{
	uint8_t ecx = 0;
	uint32_t arg2 = 0, blend_ms = 0, eax = 0, ebx = 0, ecx_2 = 0, edx = 0, esi = 0, flags = 0, handle = 0, motion_handle = 0, priority = 0, priority_2 = 0;
	uint32_t stack_C = 0, stack = 0, stack_14 = 0, saved_ecx = 0, saved_ecx_2 = 0, stack_20 = 0;
	uint8_t t1 = 0;

	esi = object;
	handle = Item_scene(esi);
	eax = MotionListFindFreeSlot(handle);
	ebx = 0x3F800000u;
	if (eax == 0u)
	{
		priority = eax;
		handle = Item_scene(esi);
		eax = MotionListCreateEntry(handle, priority);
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
			handle = stack_20;
			motion_handle = saved_ecx_2;
			arg2 = saved_ecx;
			blend_ms = stack_14;
			flags = stack;
			priority_2 = stack_C;
			eax = ObjectMotionStart(handle, motion_handle, arg2, blend_ms, flags, priority_2);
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
			handle = stack_20;
			motion_handle = saved_ecx_2;
			arg2 = saved_ecx;
			blend_ms = stack_14;
			flags = stack;
			priority_2 = stack_C;
			eax = ObjectMotionStart(handle, motion_handle, arg2, blend_ms, flags, priority_2);
			MotionListEntry_speed_BITS(eax) = ebx;
			MEM32(eax + 0x18u) = 0u;
			handle = Item_scene(esi);
			eax = LinkedObjectUnload(handle);
			return eax;
		}
	}
	MotionListEntry_speed_BITS(eax) = ebx;
	MEM32(eax + 0x18u) = 0u;
	handle = Item_scene(esi);
	eax = LinkedObjectUnload(handle);
	return eax;
}

/* Resolves the handle stored in data with GameObjectFromHandle (or GameObjectLastObject) and, when
   object's field at 0x4C is zero, stores that handle in object+0x50, computes a transform via
   SceneObjectGetAttachedTransform and vcTransformPoint, creates the scene object with
   SceneObjectSetTransform, attaches it with vcSceneObjectAttach, and sets data+8 to 1. */
void GameObjectCreateAttachedSceneObject(uint32_t object, uint32_t data)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, out = 0, parent = 0, point = 0, position = 0, position_2 = 0, rotation = 0, slot = 0, slot_2 = 0;
	uint32_t stack_1FFFF8 = 0, saved_object = 0;

	saved_object = object;
	stack_1FFFF8 = data;
	ebx = stack_1FFFF8;
	eax = AttachSceneObjectData_owner(ebx);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	esi = saved_object;
	stack_1FFFF8 = eax;
	AttachSceneObjectData_done(ebx) = 0u;
	if (Item_present(esi) == 0u)
	{
		edi = esi + 0xCu;
		position = edi;
		Item_present_at_start(esi) = AttachSceneObjectData_owner(ebx);
		ebp = esi + 0x18u;
		matrix = ebp;
		slot_2 = AttachSceneObjectData_slot(ebx);
		handle = MEM32(stack_1FFFF8 + 0x194u);
		SceneObjectGetAttachedTransform(handle, slot_2, matrix, position, &ignored_3, &ignored);
		position = edi;
		point = esi + 0x3Cu;
		rotation = ebp;
		out = edi;
		ignored_3 = x86_call(vcTransformPoint_entry, 0x000D7B17u, 4, out, rotation, point, position);
		position_2 = edi;
		matrix_2 = ebp;
		handle = Item_scene(esi);
		SceneObjectSetTransform(handle, matrix_2, position_2);
		edi = stack_1FFFF8;
		slot_2 = AttachSceneObjectData_slot(ebx);
		handle = Entity_model(edi);
		eax = ObjectGetAttachPointBone(handle, slot_2);
		slot = eax;
		parent = Entity_model(edi);
		handle = Item_scene(esi);
		x86_call(vcSceneObjectAttach_entry, 0x000D7B47u, 3, handle, parent, slot);
		AttachSceneObjectData_done(ebx) = 1u;
	}
}

/* Scans the objects of GameObjectFamilies(6), skips those flagged at +8 or with vcSceneObjectGetFlags
   bit 4, and returns the handle nearest to arg0 whose distance is under arg1 plus the object's vtable
   radius. */
uint32_t GameObjectFindNearestWithinRange(uint32_t position, uint32_t range)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0;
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
							eax = x86_call(vcSceneObjectGetFlags_entry, 0x000D7C07u, 1, handle);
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

/* Resolves the GameObject handle at object+0x50 and, when the local grid cell at its position changes
   (LevelTerrainGetHeight), builds an orthonormal basis (OrthonormalBasisBuildFromDirection), raycasts
   the scene hit tree (SceneHitTreeRaycast) to fix its position and ground flag, and creates the object
   at the aligned transform (SceneObjectSetTransform). */
uint32_t GameObjectPlaceOnLocalGrid(uint32_t own_handle, uint32_t object, uint32_t time_ms)
{
	uint32_t a = 0, a_2 = 0, b = 0, b_2 = 0, base = 0, clear = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, filter = 0, handle = 0, hit = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, out = 0, point = 0, position = 0, ray = 0, scale = 0, scale_2 = 0, set = 0, vector = 0, vector_2 = 0, vector_3 = 0;
	uint32_t stack_A0 = 0, stack_A4 = 0, saved_time_ms = 0, saved_own_handle = 0;
	double f0 = 0, f0_2 = 0, ignored64 = 0, t1 = 0, t2 = 0;

	g_esp = g_esp - 0x9Cu;
	saved_own_handle = own_handle;
	saved_time_ms = time_ms;
	esi = object;
	eax = MEM32(esi + 0x50u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
		point = edi;
		LevelTerrainGetHeight(point, &eax, &ebx, &ebp, &esi, &f0);
		stack_A4 = float_to_bits((float)f0);
		t1 = -1.0;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
		if (f0 == t1 || MEM32(esi + 0x54u) == ebx)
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
			scale = MEM32(MEM32(eax + 8u));
			vector_2 = g_esp + 0x30u;
			out = g_esp + 0x30u;
			VectorScale(out, vector_2, scale);
			edx = saved_time_ms - MEM32(esi + 0x58u);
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
			VectorSubtract(out, a_2, b_2, &ignored_3, &ecx);
			vector = g_esp + 0x8Cu;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			ecx = MEM32(esi + 0x10u);
			edx = MEM32(esi + 0x14u);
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
			MEM32(g_esp + 0x3Cu) = MEM32(esi + 0x54u);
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
			position = edi;
			matrix_2 = esi + 0x18u;
			eax = MEM32(esi + 0x54u);
			MEM32(esi + 0x2Cu) = ecx;
			ecx = MEM32(g_esp + 0x28u);
			MEM32(esi + 0x30u) = edx;
			edx = MEM32(g_esp + 0x2Cu);
			handle = eax;
			MEM32(esi + 0x34u) = ecx;
			MEM32(esi + 0x38u) = edx;
			eax = SceneObjectSetTransform(handle, matrix_2, position);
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
		position = edi;
		MEM32(esi + 0x34u) = edx;
		edx = MEM32(esi + 0x54u);
		MEM32(esi + 0x30u) = ecx;
		ecx = MEM32(g_esp + 0x2Cu);
		matrix_2 = eax;
		handle = edx;
		MEM32(esi + 0x58u) = ebx;
		MEM32(esi + 0x38u) = ecx;
		SceneObjectSetTransform(handle, matrix_2, position);
		eax = MEM32(esi + 8u) & ~0x10u;
		MEM32(esi + 8u) = eax;
		g_esp = g_esp + 0x9Cu;
		return eax;
	}
	g_esp = g_esp + 0x9Cu;
	return eax;
}

/* Refreshes the three game-object handle slots at ebx+0x34, dropping entries whose object fails
   GameObjectHandleIsValid or lies outside the float bounds at ebx+8..ebx+0x14, and stores the object of
   arg0 in an empty slot when it is inside those bounds. */
void GameObjectSlotsRefreshInBounds(uint32_t ebx, uint32_t candidate_handle)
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

/* Resolves a GameObject handle, indexes its subobject record by index (<0x10), and copies the record's
   +0xD8..+0xEC data plus +0xF0/+0xF4..+0xFC into the caller's output buffers. */
uint32_t GameObjectGetSubobjectData(uint32_t object_handle, uint32_t index, uint32_t bounds, uint32_t flags, uint32_t direction)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_direction = 0, saved_flags = 0, saved_bounds = 0, saved_index = 0;

	saved_index = index;
	saved_bounds = bounds;
	saved_flags = flags;
	saved_direction = direction;
	eax = object_handle;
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
	eax = 1u;
	return eax;
}

/* Configures the game object's scene object by setting a -25..25 bounding box via
   vcVolumeObjectSetHitBounds, changing flags, and setting the user with vcSceneObjectSetUser. */
void GameObjectSceneObjectSetBoundsAndUser(uint32_t eax, uint32_t esi, uint32_t edi)
{
	uint32_t bounds = 0, clear = 0, eax_2 = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, set = 0, template = 0, user = 0;

	template = eax;
	object_handle = edi;
	g_esp = g_esp - 0x18u;
	GameObjectCopyFromTemplate(object_handle, template);
	eax_2 = CollisionVolumeNode_volume(esi);
	if (eax_2 == 0u)
	{
		g_esp = g_esp + 0x18u;
		return;
	}
	bounds = g_esp;
	handle = eax_2;
	MEM32(g_esp) = 0xC1C80000u;
	MEM32(g_esp + 4u) = 0xC1C80000u;
	MEM32(g_esp + 8u) = 0xC1C80000u;
	MEM32(g_esp + 0xCu) = 0x41C80000u;
	MEM32(g_esp + 0x10u) = 0x41C80000u;
	MEM32(g_esp + 0x14u) = 0x41C80000u;
	vcVolumeObjectSetHitBounds(handle, bounds);
	clear = 0x10u;
	set = 0u;
	handle = CollisionVolumeNode_volume(esi);
	x86_call(vcSceneObjectChangeFlags_entry, 0x000DACD6u, 3, handle, set, clear);
	ignored_2 = g_eax;
	ignored_3 = g_ecx;
	ignored = g_edx;
	if (CollisionVolumeNode_collision_flags(esi) == 0u)
		CollisionVolumeNode_collision_flags(esi) = 8u;
	eax_2 = CollisionVolumeNode_collision_flags(esi);
	if ((eax_2 & 8u) != 0u)
	{
		groups = 8u;
		handle = CollisionVolumeNode_volume(esi);
		vcSceneObjectSetCollisionGroups(handle, groups);
		CollisionVolumeNode_collision_flags(esi) = 8u;
	}
	else
	{
		groups = eax_2;
		handle = CollisionVolumeNode_volume(esi);
		vcSceneObjectSetCollisionGroups(handle, groups);
	}
	user = edi;
	handle = CollisionVolumeNode_volume(esi);
	x86_call(vcSceneObjectSetUser_entry, 0x000DAD2Eu, 2, handle, user);
	g_esp = g_esp + 0x18u;
}

/* Gets the object's scene bounds with SceneObjectGetBounds and draws them as an indexed line list with
   IndexedLineListDrawTransformed using the object's transforms and color 0xFFFF0000. */
void GameObjectDrawBoundsLines(uint32_t object)
{
	uint32_t bounds = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, rotation = 0, translation = 0;

	esi = object;
	g_esp = g_esp - 0x18u;
	bounds = g_esp;
	handle = CollisionVolumeNode_volume(esi);
	SceneObjectGetBounds(handle, bounds);
	translation = esi + 0x7Cu;
	rotation = esi + 0x88u;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	g_esp = g_esp + 0x18u;
}

/* Releases the scene object in the object's 0xD0 slot through vcObjectRelease after looking it up
   against vcObjectCacheHandle/vcObjectCacheData, calling ObjectRemoveFromQuadtree when the cached
   object's flag bit 0 is set and ObjectStopSoundChannelBuffer otherwise. */
void GameObjectReleaseSceneObject(uint32_t eax, uint32_t edx, uint32_t object)
{
	uint32_t eax_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, node_handle = 0, object_2 = 0, object_handle = 0;
	uint32_t stack = 0;

	node_handle = eax;
	NodeDestroySubtree(node_handle, &ignored, &edx);
	eax_2 = SoundNode_sound(object);
	if (eax_2 != vcObjectCacheHandle)
	{
		if (eax_2 == 0u || (eax_2 & ~0xFFFFFFu) != 0u)
		{
			stack = SoundNode_sound(object);
			handle = stack;
			x86_call(vcObjectRelease_entry, 0x000DB6B1u, 1, handle);
			ignored = g_eax;
			ignored_2 = g_ecx;
			ignored_3 = g_edx;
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
		handle = stack;
		x86_call(vcObjectRelease_entry, 0x000DB6B1u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		return;
	}
	if ((MEM8(eax_2 + 4u) & 1u) == 0u)
	{
		object_handle = SoundNode_sound(object);
		ObjectStopSoundChannelBuffer(edx, object_handle);
		stack = SoundNode_sound(object);
		handle = stack;
		x86_call(vcObjectRelease_entry, 0x000DB6B1u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		return;
	}
	object_2 = SoundNode_sound(object);
	ObjectRemoveFromQuadtree(object_2);
	stack = SoundNode_sound(object);
	handle = stack;
	x86_call(vcObjectRelease_entry, 0x000DB694u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
}

/* Replaces the scene object at offset 0xD0 of the game object for object_handle with scene_object,
   releasing the old one with vcObjectRelease and adding a reference with vcObjectAddRef, then notifies
   via GameObjectSendSetOrToggleState. */
void GameObjectSetSceneObject(uint32_t object_handle, uint32_t scene_object)
{
	uint32_t eax = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, state = 0;
	uint32_t saved_scene_object = 0;

	saved_scene_object = scene_object;
	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		handle = edi;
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
	object_handle = edi;
	MEM32(esi + 0xD0u) = eax;
	GameObjectSendSetOrToggleState(object_handle, state);
	state = 0u;
	object_handle = edi;
	GameObjectSendSetOrToggleState(object_handle, state);
}

/* Updates the object's bounding box using vcSceneObjectGetBounds and the cached vcObject dimensions at
   +0xF4..+0xFC, calling IndexedLineListDrawTransformed and GameObjectDrawTransformedBoundingBox. */
void GameObjectUpdateBounds(uint32_t object, uint32_t edi, uint32_t node_handle)
{
	uint32_t bounds = 0, color = 0, corners = 0, data = 0, eax = 0, ebp = 0, ebx = 0, handle = 0, ignored = 0, ignored_2 = 0, line_box = 0, line_color = 0, object_handle = 0, rotation = 0, translation = 0;
	uint32_t saved_node_handle = 0;

	g_esp = g_esp - 0x18u;
	saved_node_handle = node_handle;
	data = edi;
	GameObjectSendMessageToChildren(node_handle, data, &ignored, &ignored_2);
	corners = g_esp;
	handle = EffectNode_effect(object);
	x86_call(vcSceneObjectGetBounds_entry, 0x000DBBD2u, 2, handle, corners);
	ebx = object + 0x7Cu;
	translation = ebx;
	ebp = object + 0x88u;
	rotation = ebp;
	line_color = 0xFFFF0000u;
	line_box = g_esp;
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	eax = EffectNode_effect(object);
	if (eax == vcObjectCacheHandle)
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
		IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
		color = 0xFFFF0000u;
		bounds = g_esp;
		object_handle = saved_node_handle;
		GameObjectDrawTransformedBoundingBox(object_handle, bounds, color);
		g_esp = g_esp + 0x18u;
		return;
	}
	if (eax == 0u || (eax & ~0xFFFFFFu) != 0u)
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
		IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
		color = 0xFFFF0000u;
		bounds = g_esp;
		object_handle = saved_node_handle;
		GameObjectDrawTransformedBoundingBox(object_handle, bounds, color);
		g_esp = g_esp + 0x18u;
		return;
	}
	vcObjectCacheHandle = eax;
	eax = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(eax >> 16) + 0x6Cu));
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
	IndexedLineListDrawTransformed(line_box, line_color, rotation, translation, &ignored, &ignored_2);
	color = 0xFFFF0000u;
	bounds = g_esp;
	object_handle = saved_node_handle;
	GameObjectDrawTransformedBoundingBox(object_handle, bounds, color);
	g_esp = g_esp + 0x18u;
}

/* Clones the source object's scene object with vcObjectClone and assigns it to the target object at
   MEM32(edi) via GameObjectSetSceneObject, then releases the clone and calls GameObjectCopyPlacement. */
void GameObjectCloneSceneObject(uint32_t source, uint32_t ebx, uint32_t edi, uint32_t source_handle)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, scene_object = 0, source_handle_2 = 0, target_handle = 0;
	uint32_t saved_source_handle = 0;

	saved_source_handle = source_handle;
	handle = EffectNode_effect(source);
	eax = x86_call(vcObjectClone_entry, 0x000DBD9Du, 1, handle);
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

/* Resolves the handle through GameObjectFromHandle and returns the object's state word at 0xD0. */
uint32_t GameObjectGetStateCode(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		eax = MEM32(eax + 0xD0u);
		return eax;
	}
	eax = MEM32(GameObjectLastObject + 0xD0u);
	return eax;
}

/* Resolves object_handle to a GameObject through GameObjectFromHandle (or GameObjectLastObject when it
   equals GameObjectLastHandle), stores spline at +0xD4, sets the kind at +0xD0 to 0 and raises the
   0x80000 bit in the flags at +0x40. */
void GameObjectSetSplineKind(uint32_t object_handle, uint32_t spline)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_spline = 0;

	saved_spline = spline;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	PointNode_target_index(eax) = saved_spline;
	ecx = Node_flags(eax) | 0x80000u;
	PointNode_kind(eax) = 0;
	Node_flags(eax) = ecx;
}

/* Resolves object_handle to a GameObject through GameObjectFromHandle (or GameObjectLastObject when it
   equals GameObjectLastHandle), stores spline at +0xD4 and data at +0xD8, sets the kind at +0xD0 to 1
   and raises the 0x80000 bit in the flags at +0x40. */
void GameObjectSetSplineKindWithData(uint32_t object_handle, uint32_t spline, uint32_t data)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_data = 0, saved_spline = 0;

	saved_spline = spline;
	saved_data = data;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	PointNode_target_index(eax) = saved_spline;
	ecx = Node_flags(eax) | 0x80000u;
	PointNode_kind(eax) = 1;
	PointNode_handle_side(eax) = saved_data;
	Node_flags(eax) = ecx;
}

/* Resolves object_handle to a GameObject through GameObjectFromHandle (or GameObjectLastObject when it
   equals GameObjectLastHandle), stores path at +0xD4 and sets the kind at +0xD0 to 2. */
uint32_t GameObjectSetPathKind(uint32_t edx, uint32_t object_handle, uint32_t path)
{
	uint32_t eax = 0, edx_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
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
	handle = eax;
	GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	edx_2 = saved_path;
	PointNode_target_index(eax) = edx_2;
	PointNode_kind(eax) = 2;
	return edx_2;
}

/* Resolves object_handle to a GameObject through GameObjectFromHandle (or GameObjectLastObject when it
   equals GameObjectLastHandle), stores arg1 at +0xD4 and sets the kind at +0xD0 to 6. */
void GameObjectSetCivilianKind(uint32_t object_handle, uint32_t entry_index)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_entry_index = 0;

	saved_entry_index = entry_index;
	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		PointNode_target_index(eax) = saved_entry_index;
		PointNode_kind(eax) = 6;
		return;
	}
	eax = GameObjectLastObject;
	PointNode_target_index(eax) = entry_index;
	PointNode_kind(eax) = 6;
}

/* Resolves the handle through GameObjectFromHandle and switches on the object's 0xD0 state word,
   returning the game-object handle at 0xB8 (following that handle one further level for state 0) and 0
   for states above 7. */
uint32_t GameObjectGetStateTarget(uint32_t node_handle)
{
	uint32_t eax = 0, ecx = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t jump_target = 0;

	eax = node_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = MEM32(eax + 0xD0u);
	if (ecx > 7u)
	{
		eax = 0u;
		return eax;
	}
	jump_target = MEM32(MEM8(ecx + 0xDC38Cu) * 4u + 0xDC384u);
	switch (jump_target)
	{
	case 0x0DC355u:
		eax = MEM32(eax + 0xB8u);
		if (eax == GameObjectLastHandle)
		{
			eax = MEM32(GameObjectLastObject + 0xB8u);
			return eax;
		}
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		eax = MEM32(eax + 0xB8u);
		return eax;
	case 0x0DC378u:
		eax = MEM32(eax + 0xB8u);
		return eax;
	}
	unreachable();
}

/* Reads the handle at 0xB8 of the object and, resolving it through GameObjectFromHandle, returns that
   object's 0xB8 handle. */
uint32_t GameObjectGetStateTargetViaLinkTail(uint32_t object)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = Node_parent(object);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		object = Node_parent(eax);
		return object;
	}
	object = Node_parent(GameObjectLastObject);
	return object;
}

/* Returns the game-object handle stored at the object's 0xB8 field. */
uint32_t GameObjectGetStateTargetLinkTail(uint32_t object)
{
	object = Node_parent(object);
	return object;
}

/* Draws a debug overlay for a game object, branching on its state at +0xD0 to send message 0x2AF8 to the
   GameObjectGetStateTarget result, draw formatted handle/state text with vcFormat and vcTextDraw, and
   project and draw bounding boxes with CameraProjectToScreen and BoundingBoxTransformByMatrix. */
void GameObjectDrawDebugOverlay(uint32_t eax, uint32_t ecx, uint32_t edi, uint32_t sender)
{
	uint32_t arg1 = 0, bounds = 0, box = 0, box_2 = 0, camera = 0, center = 0, centre = 0, color = 0, color_2 = 0, color_3 = 0, data = 0, data_2 = 0, data_size = 0, direction = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, end_color = 0, esi = 0, flags = 0, font = 0, format = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, line_box = 0, line_color = 0, line_color_2 = 0, line_end = 0, line_segment = 0, line_start = 0, matrix = 0, message_id = 0, node_handle = 0, node_index = 0, object = 0, object_handle = 0, object_handle_2 = 0, percent = 0, points = 0, position = 0, position_2 = 0, radius = 0, receiver = 0, result = 0, rotation = 0, rotation_2 = 0, rotation_3 = 0, scale = 0, screen_x = 0, screen_y = 0, sender_2 = 0, size = 0, text = 0, translation = 0, translation_2 = 0, world_point = 0, x = 0, y = 0;
	uint32_t stack = 0, stack_98 = 0, stack_9C = 0, stack_A0 = 0, stack_A4 = 0, saved_ebp = 0, stack_AC = 0;
	double f0 = 0;

	ebp = sender;
	esi = ecx;
	node_handle = esi;
	ebx = eax;
	g_esp = g_esp - 0x84u;
	eax_2 = GameObjectGetStateTarget(node_handle);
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
		GameObjectSendMessageToChildren(object_handle_2, data, &ignored_2, &ignored);
		if ((uint32_t)PointNode_kind(ebx) == 2u && (MEM8(MEM32(g_esp + 0x14u) + 0x2Cu) & 1u) != 0u)
		{
			stack = PointNode_target_index(ebx);
			node_handle = esi;
			eax_2 = GameObjectGetStateTarget(node_handle);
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
				GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
				matrix = g_esp + 0x3Cu;
				color_3 = 0xFF00u;
				radius = 0x40A00000u;
				center = ebp;
				object_handle = esi;
				GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			}
		}
		eax_2 = PointNode_kind(ebx);
		if (eax_2 == 0u || eax_2 == 2u || eax_2 == 3u || eax_2 == 4u || eax_2 == 5u)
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
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			matrix = g_esp;
			color_3 = 0xFF0000FFu;
			radius = 0x40400000u;
			center = ebp;
			object_handle = esi;
			MEM32(g_esp) = 0x3F800000u;
			MEM32(g_esp + 4u) = 0u;
			MEM32(g_esp + 8u) = 0u;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			screen_y = g_esp + 0x10u;
			screen_x = g_esp + 0xCu;
			world_point = ebp;
			camera = MEM32(edi);
			CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_2, &ebp);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x000DCB66u, 1, font);
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x000DCB70u, 1, scale);
			x87_pop();
			size = 0x41800000u;
			ignored_2 = x86_call(vcTextSetSize_entry, 0x000DCB7Cu, 1, size);
			x87_pop();
			arg1 = PointNode_target_index(ebx) + 1u;
			format = DecimalFormat_VA;
			eax_2 = x86_call(vcFormat_entry, 0x000DCB90u, 2, format, arg1);
			text = eax_2;
			color = 0xFF373737u;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 3.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 4.0));
			x86_call(vcTextDraw_entry, 0x000DCBBCu, 4, x, y, color, text);
			ignored_2 = g_eax;
			ignored = g_ecx;
			arg1 = PointNode_target_index(ebx) + 1u;
			format = DecimalFormat_VA;
			eax_2 = x86_call(vcFormat_entry, 0x000DCBCEu, 2, format, arg1);
			text = eax_2;
			color = 0xFFFFFFFFu;
			y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 2.0));
			x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 3.0));
			x86_call(vcTextDraw_entry, 0x000DCBF7u, 4, x, y, color, text);
			ignored_2 = g_eax;
			ignored = g_ecx;
			ebx = PointNode_kind(ebx);
			MEM32(g_esp + 0x18u) = 0xBFC00000u;
			MEM32(g_esp + 0x1Cu) = 0xBFC00000u;
			MEM32(g_esp + 0x20u) = 0xBFC00000u;
			MEM32(g_esp + 0x24u) = 0x3FC00000u;
			MEM32(g_esp + 0x28u) = 0x3FC00000u;
			MEM32(g_esp + 0x2Cu) = 0x3FC00000u;
			if (ebx == 3u || ebx == 5u)
			{
				color_2 = 0xFF0000FFu;
				bounds = g_esp + 0x18u;
				object_handle = esi;
				GameObjectDrawTransformedBoundingBox(object_handle, bounds, color_2);
			}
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
				node_handle = esi;
				eax_2 = GameObjectGetStateTarget(node_handle);
				object_handle = eax_2;
				index = stack_A0;
				bounds = stack_9C;
				flags = stack_98;
				direction = stack;
				eax_2 = GameObjectGetSubobjectData(object_handle, index, bounds, flags, direction);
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
				IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored_2, &ignored);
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
				LineListDrawTransformed(line_segment, line_color, end_color, rotation_3, translation_2);
				g_esp = g_esp + 0x84u;
				return;
			}
			node_handle = esi;
			eax_2 = GameObjectGetStateTarget(node_handle);
			object_handle = eax_2;
			eax_2 = GameObjectGetType(object_handle);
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
			LineVerticesDrawTransformed(line_start, line_end, line_color_2, rotation_3, translation_2, &ignored_2, &ignored);
			position_2 = g_esp;
			rotation = g_esp + 0x48u;
			box_2 = g_esp + 0x18u;
			result = g_esp + 0x6Cu;
			BoundingBoxTransformByMatrix(result, box_2, rotation, position_2);
			translation = ebx;
			rotation_2 = esi;
			line_color = 0xFFC864C8u;
			line_box = g_esp + 0x6Cu;
			IndexedLineListDrawTransformed(line_box, line_color, rotation_2, translation, &ignored_2, &ignored);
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
		GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
		matrix = g_esp;
		color_3 = 0xFF0000FFu;
		radius = 0x40400000u;
		center = ebx;
		object_handle = esi;
		MEM32(g_esp) = 0x3F800000u;
		MEM32(g_esp + 4u) = 0u;
		MEM32(g_esp + 8u) = 0u;
		GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
		screen_y = g_esp + 0x10u;
		screen_x = g_esp + 0xCu;
		world_point = ebx;
		camera = MEM32(edi);
		CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_2, &ebp);
		g_esp = g_esp + 0x84u;
		return;
	}
	stack_98 = edi;
	node_handle = esi;
	eax_2 = GameObjectGetStateTarget(node_handle);
	receiver = eax_2;
	sender_2 = ebp;
	message_id = 0x2AF8u;
	data_2 = stack_98;
	data_size = 0x14u;
	x86_call(GameObjectSendMessage, 0x000DC467u, 5, message_id, sender_2, receiver, data_2, data_size);
	percent = 0x40000000u;
	ebp = ebx + 0x7Cu;
	color = ebp;
	box_2 = ebx + 0x88u;
	object = edi;
	IndexedLineListDrawScaled(object, box_2, color, percent);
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
				node_handle = esi;
				eax_2 = GameObjectGetStateTarget(node_handle);
				receiver = eax_2;
				sender_2 = Node_parent(ebx);
				message_id = 0x2AF8u;
				data_2 = stack_98;
				data_size = 0x14u;
				x86_call(GameObjectSendMessage, 0x000DC715u, 5, message_id, sender_2, receiver, data_2, data_size);
				g_esp = g_esp + 0x84u;
				return;
			}
			stack_98 = edi;
			node_handle = esi;
			eax_2 = GameObjectGetStateTarget(node_handle);
			receiver = eax_2;
			sender_2 = Node_parent(ebx);
			message_id = 0x2AF8u;
			data_2 = stack_98;
			data_size = 0x14u;
			x86_call(GameObjectSendMessage, 0x000DC602u, 5, message_id, sender_2, receiver, data_2, data_size);
			matrix = g_esp + 0x30u;
			color_3 = 0xFF00FF00u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			matrix = g_esp + 0x3Cu;
			color_3 = 0xFF00FF00u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x000DC63Fu, 1, font);
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x000DC649u, 1, scale);
			x87_pop();
			size = 0x41800000u;
			ignored_2 = x86_call(vcTextSetSize_entry, 0x000DC655u, 1, size);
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
			eax_2 = GameObjectGetStateTarget(node_handle);
			receiver = eax_2;
			sender_2 = Node_parent(ebx);
			message_id = 0x2AF8u;
			data_2 = stack_98;
			data_size = 0x14u;
			x86_call(GameObjectSendMessage, 0x000DC575u, 5, message_id, sender_2, receiver, data_2, data_size);
			matrix = g_esp + 0x30u;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			matrix = g_esp + 0x3Cu;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = ebp;
			object_handle = esi;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			font = NodeLabelFont;
			x86_call(vcTextSetFont_entry, 0x000DC5B2u, 1, font);
			scale = 0x3F800000u;
			x86_call(vcTextSetScale_entry, 0x000DC5BCu, 1, scale);
			x87_pop();
			size = 0x41800000u;
			ignored_2 = x86_call(vcTextSetSize_entry, 0x000DC5C8u, 1, size);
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
		CameraProjectToScreen(camera, world_point, screen_x, screen_y, &ignored_2, &ebp);
		object_handle = esi;
		eax_2 = GameObjectResolveHandle(object_handle);
		arg1 = eax_2;
		format = StringFormat_VA;
		eax_2 = x86_call(vcFormat_entry, 0x000DC67Bu, 2, format, arg1);
		text = eax_2;
		color = 0xFF373737u;
		y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 3.0));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 4.0));
		x86_call(vcTextDraw_entry, 0x000DC6A7u, 4, x, y, color, text);
		ignored_2 = g_eax;
		ignored = g_ecx;
		object_handle = esi;
		eax_2 = GameObjectResolveHandle(object_handle);
		arg1 = eax_2;
		format = StringFormat_VA;
		eax_2 = x86_call(vcFormat_entry, 0x000DC6B8u, 2, format, arg1);
		text = eax_2;
		color = 0xFFFFFFFFu;
		y = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0x10u) + 2.0));
		x = float_to_bits((float)x87_round((double)(int32_t)MEM32(g_esp + 0xCu) + 3.0));
		x86_call(vcTextDraw_entry, 0x000DC6E1u, 4, x, y, color, text);
		ignored_2 = g_eax;
		ignored = g_ecx;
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
	eax_2 = GameObjectGetStateTarget(node_handle);
	handle = eax_2;
	index = stack;
	eax_2 = PathNodeFindByObjectAndIndex(handle, index);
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
		position = g_esp + 0x18u;
		node_index = MEM32(MEM32(g_esp + 0x14u));
		eax_2 = NodeGetPosition(node_index, position);
		if (eax_2 != 0u)
		{
			matrix = g_esp + 0x30u;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = g_esp + 0x18u;
			object_handle = esi;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
			matrix = g_esp + 0x3Cu;
			color_3 = 0xFFFF0000u;
			radius = 0x40A00000u;
			center = g_esp + 0x18u;
			object_handle = esi;
			GameObjectDrawOrientedOutline(object_handle, center, radius, color_3, matrix, &ignored_2, &ignored);
		}
		eax_2 = PathGraphNode_neighbour_count(ebx);
		ebp++;
		MEM32(g_esp + 0x14u) = MEM32(g_esp + 0x14u) + 4u;
	} while ((int32_t)ebp < (int32_t)eax_2);
	g_esp = g_esp + 0x84u;
}

/* Reads the state index at object+0xD0 and applies the matching action to GameObjectGetStateTarget,
   calling GameObjectSetPathPoint, GameObjectCopyMatrixToSlot, CiviliansNodeUpdateEntryBounds,
   GameObjectSplineTransformUpdate, GameObjectTargetActionApplyTransform or BoxVolumeNodeCornerMoved. */
void GameObjectDispatchStateTargetAction(uint32_t eax, uint32_t object)
{
	uint32_t box_handle = 0, corner = 0, eax_2 = 0, edx = 0, entry_index = 0, index = 0, node_handle = 0, object_handle = 0, point_handle = 0, point_index = 0, slot = 0, source_handle = 0, target_handle = 0, volume_handle = 0, which_handle = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_eax = 0;

	edx = PointNode_kind(object);
	if (edx > 6u)
		return;
	switch (edx)
	{
	case 0:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = GameObjectGetStateTarget(node_handle);
		object_handle = eax_2;
		target_handle = stack_8;
		point_index = stack;
		GameObjectSplineTransformUpdate(object_handle, target_handle, point_index);
		return;
	case 1:
		stack_8 = PointNode_handle_side(object);
		stack_C = PointNode_target_index(object);
		saved_eax = eax;
		node_handle = eax;
		eax_2 = GameObjectGetStateTarget(node_handle);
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
		eax_2 = GameObjectGetStateTarget(node_handle);
		object_handle = eax_2;
		source_handle = stack_8;
		index = stack;
		GameObjectSetPathPoint(object_handle, source_handle, index);
		return;
	case 3:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = GameObjectGetStateTarget(node_handle);
		object_handle = eax_2;
		source_handle = stack_8;
		slot = stack;
		GameObjectCopyMatrixToSlot(object_handle, source_handle, slot);
		return;
	case 4:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = GameObjectGetStateTarget(node_handle);
		box_handle = eax_2;
		point_handle = stack_8;
		corner = stack;
		BoxVolumeNodeCornerMoved(box_handle, point_handle, corner);
		return;
	case 6:
		stack = PointNode_target_index(object);
		stack_8 = eax;
		node_handle = eax;
		eax_2 = GameObjectGetStateTarget(node_handle);
		node_handle = eax_2;
		volume_handle = stack_8;
		entry_index = stack;
		CiviliansNodeUpdateEntryBounds(node_handle, volume_handle, entry_index);
		return;
	case 5:
		return;
	}
}

/* Resolves the object from the handle, sets its byte 0x68 to 1 and its field 0x6C to vcGameTime, marking
   it shown at the current time (called next to ScreenElementSetVisible in MissionMenuCursorMove). */
uint32_t GameObjectSetVisibleTime(uint32_t object_handle)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0;

	eax = object_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MissionMenuElement_pulse(eax) = 1u;
		MissionMenuElement_pulse_time(eax) = vcGameTime;
		return eax;
	}
	eax = GameObjectLastObject;
	MissionMenuElement_pulse(eax) = 1u;
	MissionMenuElement_pulse_time(eax) = vcGameTime;
	return eax;
}

/* Iterates GameObjectFamilies(2) and GameObjectFamilies(6), and for each object draws a colored marker
   via vcSceneObjectGetTransform and GameObjectDrawRadarMarker, skipping objects with certain type IDs or
   flags. */
void GameObjectDrawMarkers(uint32_t element_handle, uint32_t above, uint32_t proximity)
{
	uint32_t zero = 0;
	uint32_t arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, arg5 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, position = 0, rotation = 0, target_handle = 0;
	uint32_t stack = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0, saved_eax = 0, stack_4C = 0, saved_proximity = 0, saved_above = 0, saved_element_handle = 0;

	g_esp = g_esp - 0x30u;
	saved_element_handle = element_handle;
	saved_above = above;
	saved_proximity = proximity;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	saved_eax = eax;
	eax = MEM32(esi + 0x28u);
	if (eax != GameObjectLastHandle)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	ecx = GameObjectLastHandle;
	if (MEM32(eax + 0x44u) != ecx)
	{
		eax = MEM32(esi + 0x28u);
		if (eax != ecx)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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
								handle = ebx;
								GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
								ebp = eax;
							}
							else
								ebp = GameObjectLastObject;
							eax = ((int32_t)ebx >> 11) & 0x7Fu;
							if (((int32_t)eax < 0x46 || (int32_t)eax > 0x4D) && eax != 0x22u && eax != 0x31u && eax != 0x32u && eax != 0x33u && MEM32(ebp + 0x244u) == 0u && ebx != MEM32(saved_eax + 0x44u))
							{
								target_handle = ebx;
								eax = HandleIsValidTarget(target_handle);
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
									entity = stack_4C;
									eax = ObjectGetTargetHandle(entity);
									zero = ebx - eax == 0u;
									arg5 = saved_proximity;
									arg4 = saved_above;
									arg3 = edi;
									arg2 = (((zero == 0u) - 1u) & 0xAu) - 1u;
									arg1 = esi;
									eax = ebp + 8u;
									arg0 = saved_element_handle;
									g_eax = eax;
									x86_call(GameObjectDrawRadarMarker, 0x000EE3FAu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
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
							eax = x86_call(vcSceneObjectGetFlags_entry, 0x000EE4D4u, 1, handle);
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
								arg0 = saved_element_handle;
								eax = g_esp;
								g_eax = eax;
								x86_call(GameObjectDrawRadarMarker, 0x000EE52Cu, 6, arg0, arg1, arg2, arg3, arg4, arg5);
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

/* Computes the per-frame yaw and pitch turn amounts of a GameObject toward its target from the object's
   0x54/0x58/0x60/0x64 fields, clamped by the turn rates at edx+0xB0/0x88/0x90 and the pitch limits at
   edx+0x98/0x9C, scaled by the delta time in arg2, and writes the three rotation components to edi. */
void GameObjectComputeAimTurn(uint32_t ecx, uint32_t edx, uint32_t edi, uint32_t mass)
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

/* Calls GameObjectUpdateRollTurn for the object and then computes the same per-frame yaw and pitch turn
   amounts, clamped by the turn rates and pitch limits, writing the three rotation components to ebx. */
void GameObjectUpdateAimTurn(uint32_t eax, uint32_t ecx, uint32_t ebx, uint32_t esi, uint32_t mass)
{
	uint8_t eax_2 = 0;
	uint32_t ecx_2 = 0, edi = 0, entity = 0, entity_handle = 0, mass_2 = 0, mode = 0, spec = 0;
	uint32_t stack = 0, stack_8 = 0, stack_C = 0, saved_mass = 0;
	double f0 = 0, f0_2 = 0;

	saved_mass = mass;
	edi = eax;
	mode = 2u;
	MEM32(ebx + 8u) = 0u;
	MEM32(ebx + 4u) = 0u;
	MEM32(ebx) = 0u;
	mass_2 = mass;
	spec = edi;
	entity = esi;
	entity_handle = ecx;
	GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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

/* Returns a pointer to the game object's scene transform data (the object pointer plus 0x14) for
   EntityMoveVehicle. */
uint32_t GameObjectGetSceneTransform(uint32_t object)
{
	object += 0x14u;
	return object;
}

/* Computes a clamped speed and turn value for a game object from its own fields and the fields of the
   object in edi, writes them to the three-float structure in ebx, and calls GameObjectUpdateRollTurn
   when the object's yaw/turn terms are non-zero. */
uint32_t GameObjectUpdateMovement(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entity_handle, uint32_t mass)
{
	uint32_t ecx = 0, edx = 0, entity = 0, ignored = 0, mass_2 = 0, mode = 0, spec = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_entity_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entity_handle = entity_handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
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
			mode = edx;
			mass_2 = saved_mass;
			spec = edi;
			entity = esi;
			entity_handle = saved_entity_handle;
			GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
					mode = edx;
					mass_2 = saved_mass;
					spec = edi;
					entity = esi;
					entity_handle = saved_entity_handle;
					GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
		mode = edx;
		mass_2 = saved_mass;
		spec = edi;
		entity = esi;
		entity_handle = saved_entity_handle;
		GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Copies the object's 3x3 transform, builds a rotation matrix from an angle with x87_sin/x87_cos and
   VectorNormalize, wraps the angle into [-180, 180], and writes the transposed matrix and wrapped angle
   out. */
void GameObjectBuildRotationMatrix(uint32_t entity, uint32_t orientation, uint32_t turn_force, uint32_t mass, uint32_t new_orientation, uint32_t transposed_matrix, uint32_t turn_rates, uint32_t roll)
{
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, vector = 0;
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
		vector = edi;
		VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &ignored64);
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

/* From the game object's position it casts up to four SceneSweepSphere rays along the given direction
   vector and, for each scene object hit whose vcSceneObjectGetFlags lacks 0x20, calls
   EntityHitSceneObject and SceneObjectSendUserMessage and sets bit 1 of the hit object's flags word
   (+0x84) when the hit distance is greater than half of a radius read from the hit object (probably a
   proximity/touch check driven by EntityMoveVehicle). */
void GameObjectProbeNearbySceneObjects(uint32_t ebx, uint32_t ebp, uint32_t entity_handle, uint32_t entity, uint32_t spec, uint32_t position, uint32_t velocity, uint32_t *p_eax, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t esi = *p_esi;
	uint32_t edi = *p_edi;
	uint32_t carry = 0;
	uint32_t arg1 = 0, arg10 = 0, arg11 = 0, arg12 = 0, arg13 = 0, arg14 = 0, arg15 = 0, arg16 = 0, arg17 = 0, arg18 = 0, arg19 = 0, arg2 = 0, arg20 = 0, arg21 = 0, arg22 = 0, arg23 = 0, arg24 = 0, arg25 = 0, arg26 = 0, arg27 = 0, arg3 = 0, arg4 = 0, arg5 = 0, arg6 = 0, arg7 = 0, arg8 = 0, arg9 = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, esi_2 = 0, handle = 0, hit = 0, hit_position = 0, hit_position_2 = 0, object_handle = 0, scene_object = 0, sender = 0, trace = 0;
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
		trace = MEM32(g_esp + 0x64u);
		hit_position = MEM32(g_esp + 0x68u);
		eax = SceneSweepSphere(trace, hit_position);
		if (eax == 0u)
			break;
		MEM32(g_esp + 0x68u) = MEM32(g_esp + 0xBCu);
		handle = MEM32(g_esp + 0x68u);
		eax = x86_call(vcSceneObjectGetFlags_entry, 0x000F2957u, 1, handle);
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

/* Walks the point/segment array reached from the object's +0x10 (count from the array header, entries of
   0x20 bytes, plus an extra entry when flag 0x20 is set in the object's +0xCu), resolving the reference
   object from the +0x50 handle and transforming each entry's start/end with ObjectPointAtOffset,
   measures each segment to the reference point via Vector3CrossProduct, VectorDistance and VectorLength,
   keeps the smallest distance, and returns that segment's index (also setting the object's +0x34 flag
   for the chosen entry). */
void GameObjectFindNearestPathSegment(uint32_t position, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t esi = *p_esi;
	uint16_t edx_2 = 0;
	uint32_t a = 0, a_2 = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, b = 0, b_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, out = 0, vector = 0;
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
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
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
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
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

/* Takes a game object handle and a grid index, resolves the object with GameObjectFromHandle, clamps or
   wraps the index against the 32-byte grid cells (clamped unless the object's flag 0x20 is set, then
   wrapped modulo the grid width), calls ObjectPointAtOffset with the object, cell and flags, and when
   the object's flag 0x10 is set builds a direction between the old and new cell with VectorSubtract,
   VectorNormalize and VectorScale, then re-creates the object from its copied state with
   MoveToPointSteeringReplace and stores the new handle in the object. */
void GameObjectMoveToGridCell(uint32_t eax, uint32_t follow_handle, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t a = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, b = 0, data = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, out = 0, scale = 0, steering_handle = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, saved_entity = 0, saved_follow_handle = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	saved_follow_handle = follow_handle;
	saved_entity = entity;
	ebx = eax;
	eax_2 = follow_handle;
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		{
			handle = eax_2;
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
			arg0 = FollowPathSteering_flags(esi) & 0x8000u;
			ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &esi);
		}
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
			out = stack_60;
			a = stack_5C;
			b = stack;
			VectorSubtract(out, a, b, &ignored_3, &ecx);
			vector = g_esp + 0x30u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			scale = MEM32(MEM32(esi + 0x10u) + 0x34u);
			vector_2 = g_esp + 0x30u;
			out = g_esp + 0x30u;
			VectorScale(out, vector_2, scale);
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
		data = g_esp;
		steering_handle = MEM32(esi + 8u);
		eax_2 = MoveToPointSteeringReplace(steering_handle, data);
		MEM32(esi + 8u) = eax_2;
		eax_2 = MEM32(esi + 0x1Cu);
		if ((int32_t)eax_2 > 0)
			MEM32(esi + 0x1Cu) = eax_2 - 1u;
	}
	g_esp = g_esp + 0x44u;
}

/* Resolves the game object from the handle with GameObjectFromHandle, computes its attachment entry as
   base index (+0x20) plus the passed delta (clamped 0..count-1, or wrapped modulo the count at +0x10 ?
   +8 when flag 0x2000 is set), calls ObjectPointAtOffset with the object and entry, and places the
   object with GameObjectSetPosition, GameObjectSetVector and MoveToPointSteeringSetFlags, offsetting
   along the normalized attachment direction (VectorSubtract, VectorNormalize, VectorScale) when flag
   0x10 is set. */
void GameObjectAttachmentAdvance(uint32_t eax, uint32_t steering_handle, uint32_t entity)
{
	uint32_t carry = 0;
	uint32_t a = 0, arg0 = 0, arg1 = 0, arg2 = 0, arg3 = 0, arg4 = 0, b = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, flags = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_handle = 0, out = 0, position = 0, scale = 0, vector = 0, vector_2 = 0;
	uint32_t stack = 0, stack_5C = 0, stack_60 = 0, saved_entity = 0, saved_steering_handle = 0;
	double ignored64 = 0;

	g_esp = g_esp - 0x44u;
	saved_steering_handle = steering_handle;
	saved_entity = entity;
	ebx = eax;
	eax_2 = steering_handle;
	if (eax_2 != GameObjectLastHandle)
	{
		handle = eax_2;
		GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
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
		{
			handle = eax_2;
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
			arg0 = FollowPathSteering_flags(esi) & 0x8000u;
			ObjectPointAtOffset(arg0, arg1, arg2, arg3, arg4, &ebx, &esi);
		}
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
			out = stack_60;
			a = stack_5C;
			b = stack;
			VectorSubtract(out, a, b, &ignored_3, &ecx);
			vector = g_esp + 0x30u;
			VectorNormalize(ecx, vector, &ignored_3, &ebx, &ebp, &ignored64);
			scale = MEM32(MEM32(esi + 0x10u) + 0x34u);
			vector_2 = g_esp + 0x30u;
			out = g_esp + 0x30u;
			VectorScale(out, vector_2, scale);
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
		position = g_esp + 0x1Cu;
		object_handle = MEM32(esi + 8u);
		GameObjectSetPosition(object_handle, position);
		vector_2 = g_esp + 0x30u;
		object_handle = MEM32(esi + 8u);
		GameObjectSetVector(object_handle, vector_2);
		flags = MEM32(g_esp + 0x18u);
		steering_handle = MEM32(esi + 8u);
		MoveToPointSteeringSetFlags(steering_handle, flags);
		eax_2 = MEM32(esi + 0x1Cu);
		if ((int32_t)eax_2 > 0)
			MEM32(esi + 0x1Cu) = eax_2 - 1u;
	}
	g_esp = g_esp + 0x44u;
}

/* Called from FollowPathSteering_StateMachine, it resolves the object in esi, wraps an attachment index
   with x86_srem64, sends GameObjectSendMessage(0xF007) with that index and calls
   GameObjectDetachAttachment on the EntityGetAI result, then updates the object's attachment fields and
   runs SteeringSendControlInput. */
void GameObjectAttachmentCycleCommand(uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t arg0, uint32_t control_handle, uint32_t data, uint32_t arg3, uint32_t arg4)
{
	uint32_t ai_data = 0, arg3_2 = 0, destroy = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx_2 = 0, edi_2 = 0, edx = 0, entity = 0, handle = 0, ignored = 0, ignored_2 = 0, kind = 0, object = 0, steering_handle = 0;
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
	eax = EntityGetAI(entity);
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
					x86_call(GameObjectSendMessage, 0x000F3810u, 0);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = ebp_2;
					ai_data = MEM32(g_esp);
					GameObjectDetachAttachment(ai_data);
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
				SteeringSendControlInput(steering_handle, object, kind, arg3_2, destroy);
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
				steering_handle = MEM32(g_esp);
				entity = MEM32(g_esp + 4u);
				GameObjectAttachmentAdvance(eax, steering_handle, entity);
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
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
			g_esp = g_esp + 4u;
			ecx_2 = MEM32(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			eax = FollowPathSteering_next_segment(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx_2;
			steering_handle = MEM32(g_esp);
			entity = MEM32(g_esp + 4u);
			GameObjectAttachmentAdvance(eax, steering_handle, entity);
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
			x86_call(GameObjectSendMessage, 0x000F37C6u, 0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebp_2;
			ai_data = MEM32(g_esp);
			GameObjectDetachAttachment(ai_data);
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
		SteeringSendControlInput(steering_handle, object, kind, arg3_2, destroy);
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
		ai_data = MEM32(g_esp);
		GameObjectDetachAttachment(ai_data);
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
	SteeringSendControlInput(steering_handle, object, kind, arg3_2, destroy);
	g_esp = g_esp + 0x14u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x18u;
}

/* Computes pitch and yaw turn rates from input (VectorNormalize) and speed scaling, clamps them, then
   calls GameObjectUpdateRollTurn to apply the yaw turn. */
uint32_t GameObjectUpdateTurnRates(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t entity_handle, uint32_t mass)
{
	uint32_t ecx = 0, edx = 0, entity = 0, ignored = 0, mass_2 = 0, mode = 0, spec = 0, vector = 0;
	uint32_t stack = 0, saved_mass = 0, saved_entity_handle = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0xCu;
	saved_entity_handle = entity_handle;
	saved_mass = mass;
	ecx = Entity_velocity_BITS(esi)[2];
	vector = g_esp;
	MEM32(g_esp) = Entity_velocity_BITS(esi)[0];
	MEM32(g_esp + 8u) = ecx;
	MEM32(g_esp + 4u) = 0u;
	VectorNormalize(ecx, vector, &ignored, &ebx, &ebp, &f0);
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
			mode = 1u;
			mass_2 = saved_mass;
			spec = edi;
			entity = esi;
			entity_handle = saved_entity_handle;
			GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
				mode = 1u;
				mass_2 = saved_mass;
				spec = edi;
				entity = esi;
				entity_handle = saved_entity_handle;
				GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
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
		mode = 1u;
		mass_2 = saved_mass;
		spec = edi;
		entity = esi;
		entity_handle = saved_entity_handle;
		GameObjectUpdateRollTurn(entity_handle, entity, spec, mass_2, mode, &ebx, &f0);
		MEMF(ebx + 8u) = (float)f0;
	}
	g_esp = g_esp + 0xCu;
	return ebp;
}

/* Moves a game object: takes the vector at arg1 (a force: EntityMoveFlying passes its thrusts plus the
   object's velocity), divides it by the object's mass (the first float of the record at entity+0x2C) and
   by 30 (times 0.033), adds it to the object's position (+0x14) into out, zeroes components under 0.0001
   and has LevelClampObjectToBounds keep the result inside the level. */
uint32_t GameObjectIntegrateScenePosition(uint32_t entity_spec, uint32_t esi, uint32_t force, uint32_t position, uint32_t out)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, entity = 0, velocity = 0;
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
	velocity = edx;
	entity = esi;
	eax = LevelClampObjectToBounds(entity, velocity, position);
	g_esp = g_esp + 0xCu;
	return eax;
}

/* Creates ebx game objects of type 0x54 with GameObjectCreate at positions chosen at random by
   vcRandomUnit between the min vector pointed to by p_esi and the max vector pointed to by p_edi. */
void GameObjectCreateRandomInBox(uint32_t box_min, uint32_t box_max, uint32_t count)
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

/* Resolves the two GameObject handles at +0x40 and +0x44 with GameObjectFromHandle, swaps them by object
   type, and writes the pair's state code (0?5) at +0x50 from the objects' type fields. */
void GameObjectPairClassifyState(uint32_t esi)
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

/* Reads the object from arg0, places it with GameObjectPlaceOnLocalGrid (which returns the placed object
   through edi) and starts it with MotionStart, returning MotionStart's result. */
uint32_t GameObjectPlaceOnLocalGridStartMotion(uint32_t handle_ref, uint32_t pickup, uint32_t time)
{
	uint32_t eax = 0, edi = 0, object = 0, own_handle = 0;

	edi = pickup;
	object = edi;
	own_handle = MEM32(handle_ref);
	GameObjectPlaceOnLocalGrid(own_handle, object, time);
	object = edi;
	eax = MotionStart(object);
	return eax;
}

/* Reads the handle stored at arg0 and calls GameObjectPlaceOnLocalGrid with that handle plus the
   incoming arguments, returning the call's out value. */
uint32_t GameObjectPlaceOnLocalGridFromRef(uint32_t handle_ref, uint32_t object, uint32_t time)
{
	uint32_t eax = 0, own_handle = 0;

	own_handle = MEM32(handle_ref);
	eax = GameObjectPlaceOnLocalGrid(own_handle, object, time);
	return eax;
}

/* For each of the object's effect slots it builds a random spread direction with
   DirectionBuildRandomSpread and a random range with RandomSpreadRange, spawns a particle system with
   ObjectSpawnParticleSystem, and when the handle's flag mask (0x3F800) equals 0x1B800 reads the primary
   scene object position with ObjectGetPrimarySceneObjectPosition before calling GameObjectDestroy. */
void GameObjectSpawnSpreadParticlesAndDestroy(uint32_t entry_handle, uint32_t effect, uint32_t start)
{
	uint32_t center = 0, direction = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, matrix = 0, particle_velocity = 0, position = 0, position_2 = 0, size = 0, sound_handle = 0, spread = 0, spread_2 = 0, velocity = 0;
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
			spread = MEM32(esi + 0x12Cu);
			matrix = ebx + 0xCu;
			direction = g_esp;
			ebp = DirectionBuildRandomSpread(ecx, ebp, direction, matrix, spread);
			ecx = MEM32(esi + 0x124u);
			spread_2 = ecx;
			center = MEM32(esi + 0x120u);
			RandomSpreadRange(center, spread_2, &ecx, &f0);
			stack = float_to_bits((float)x87_round(f0 + (double)EffectStart_scale(ebx)));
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
			position = saved_start;
			handle = MEM32(MEM32(ebp + 0x58u));
			ObjectSpawnParticleSystem(handle, position, velocity, size);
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
		list = ebp + 4u;
		eax = vcObjectListGetNext(list);
		esi = saved_start;
		position_2 = esi;
		sound_handle = eax;
		vcSoundPlayAtPoint(sound_handle, position_2);
	}
	edi = saved_entry_handle;
	if ((edi & 0x3F800u) == 0x1B800u)
	{
		eax = EffectStart_parent(esi);
		if (eax != 0u)
		{
			particle_velocity = g_esp + 0xCu;
			position_2 = esi;
			handle = eax;
			MEM32(g_esp + 0xCu) = 0u;
			MEM32(g_esp + 0x10u) = 0u;
			MEM32(g_esp + 0x14u) = 0u;
			ObjectGetPrimarySceneObjectPosition(handle, position_2, particle_velocity);
		}
	}
	handle = edi;
	GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	g_esp = g_esp + 0x18u;
}

/* Iterates the two object lists at +0x2E8 and +0x2EC (counts at +0x2D0 and +0x2D4) and calls the virtual
   method at +0x58 of each element, passing the object and the element. */
void GameObjectInvokeChildrenVirtual(uint32_t camera, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t arg0 = 0, arg1 = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;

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
				arg1 = eax;
				arg0 = edi;
				x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, arg0, arg1);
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
		arg0 = edi;
		eax = x86_icall(MEM32(eax + 0x58u), 0x001130D4u, 0x001130D7u, 2, arg0, arg1);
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
			arg1 = eax;
			arg0 = edi;
			x86_icall(MEM32(eax + 0x58u), 0x001130F8u, 0x001130FBu, 2, arg0, arg1);
			eax = g_eax;
			ecx = g_ecx;
			esi += 4u;
		} while (esi != ebx);
	}
	*p_eax = eax;
	*p_ecx = ecx;
}

/* Sets the object's flag 8 while clearing flag 0x10, then stores vcGameTime at +0x474 and arg1 at
   +0x478. */
void GameObjectSetTimedFlag(uint32_t handle, uint32_t value)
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

void GameObjectSetPausedFlag_entry(void)
{
	GameObjectSetPausedFlag(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectSendIndexedMessage_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	GameObjectSendIndexedMessage(ARG32(0), ARG32(1), ARG32(2), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void GameObjectTypeUseShared_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectTypeUseShared();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectTypeReleaseShared_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectTypeReleaseShared();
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

void GameObjectSetTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSetTransform(ARG32(0), ARG32(1));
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

void GameObjectGetTransform_entry(void)
{
	g_eax = GameObjectGetTransform(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SlotPoolFindFirstUsedSlot_entry(void)
{
	g_eax = SlotPoolFindFirstUsedSlot(ARG32(0));
	g_esp += 4u;
}

void SlotPoolFindFirstUsedSlotReturn_entry(void)
{
	SlotPoolFindFirstUsedSlotReturn();
	g_esp += 4u;
}

void SlotPoolFindNextUsedSlot_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	SlotPoolFindNextUsedSlot(ARG32(0), &eax_out, &ebx_out);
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

void SlotPoolsReset_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	SlotPoolsReset(&eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void SlotPoolRowSetCurrentSlot_entry(void)
{
	g_eax = SlotPoolRowSetCurrentSlot(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SlotPoolRowCountUsed_entry(void)
{
	SlotPoolRowCountUsed(ARG32(0));
	g_esp += 4u;
}

void EntryPoolRowCountUsed_entry(void)
{
	EntryPoolRowCountUsed(ARG32(0));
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

void EntryPoolAllocEntry_entry(void)
{
	g_eax = EntryPoolAllocEntry(ARG32(0));
	g_esp += 4u;
}

void EntryPoolFreeEntry_entry(void)
{
	EntryPoolFreeEntry(ARG32(0));
	g_esp += 4u;
}

void SlotPoolFindReadySlot_entry(void)
{
	g_eax = SlotPoolFindReadySlot(ARG32(0));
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
	g_eax = GameObjectEntryFree(g_eax);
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
	uint32_t edx_out = g_edx;
	GameObjectDeliver(ARG32(0), ARG32(1), ARG32(2), ARG32(3), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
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

void GameObjectResetTimersAndPools_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	GameObjectResetTimersAndPools(&eax_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void GameObjectSendMessageToVisibleChildren_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	GameObjectSendMessageToVisibleChildren(g_ebx, g_esi, ARG32(0), &eax_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void GameObjectBroadcastToVisibleChildren_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	GameObjectBroadcastToVisibleChildren(g_ebx, g_esi, ARG32(0), &eax_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void GameObjectGetParentAttachedTransform_entry(void)
{
	GameObjectGetParentAttachedTransform(g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectGetAimOrientationTowardTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectGetAimOrientationTowardTarget(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectGetRenderTransform_entry(void)
{
	g_ebp = GameObjectGetRenderTransform(g_ebp, ARG32(0), ARG32(1), ARG32(2));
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

void GameObjectUpdateWorldTransform_entry(void)
{
	GameObjectUpdateWorldTransform(g_edi, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectInterpolatePositionByTime_entry(void)
{
	uint32_t ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t esi_out = g_esi;
	GameObjectInterpolatePositionByTime(ARG32(0), ARG32(1), &ebx_out, &esi_out);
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

void GameObjectViewReset_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	GameObjectViewReset(ARG32(0), &eax_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void GameObjectScreenElementSetVisible_entry(void)
{
	g_eax = GameObjectScreenElementSetVisible(g_eax, ARG32(1));
	g_esp += 4u;
}

void GameObjectIsInViewCone_entry(void)
{
	g_eax = GameObjectIsInViewCone(g_ebp, ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectCopyVector_entry(void)
{
	GameObjectCopyVector(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectCopyMatrix_entry(void)
{
	GameObjectCopyMatrix(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectCopyFieldsToBufferTail_entry(void)
{
	g_eax = GameObjectCopyFieldsToBufferTail(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}

void GameObjectCopyVectorInto_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	GameObjectCopyVectorInto(ARG32(1), ARG32(2), &eax_out, &ecx_out);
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

void GameObjectRenderFrame_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectRenderFrame(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectConfirmFlagGet_entry(void)
{
	g_eax = GameObjectConfirmFlagGet(ARG32(0));
	g_esp += 4u;
}

void GameObjectSetVisibilityAndCollisionByIndex_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	GameObjectSetVisibilityAndCollisionByIndex(g_ebx, g_edi, &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void GameObjectSendMessageRecursive_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectSendMessageRecursive(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectDrawTransformedBoundingBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectDrawTransformedBoundingBox(ARG32(0), ARG32(2), ARG32(3));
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

void GameObjectResolveHandle_entry(void)
{
	g_eax = GameObjectResolveHandle(ARG32(0));
	g_esp += 4u;
}

void GameObjectFormatHandleText_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	GameObjectFormatHandleText(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void GameObjectSetString_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = GameObjectSetString(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectModifyFlags_entry(void)
{
	GameObjectModifyFlags(ARG32(0), ARG32(1), ARG32(2));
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

void GameObjectGetVectors_entry(void)
{
	GameObjectGetVectors(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectSendRecursiveMessageResult_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSendRecursiveMessageResult(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectGetMessageVector3_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectGetMessageVector3(ARG32(0), ARG32(1), ARG32(2));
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

void GameObjectFindSelfOrOwnerOfType_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	GameObjectFindSelfOrOwnerOfType(ARG32(0), ARG32(1), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void GameObjectFindByName_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectFindByName(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectGetModel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	SceneObjectGetModel(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void SceneObjectSetVisibilityFlagsRecursive_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = SceneObjectSetVisibilityFlagsRecursive(g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void SceneObjectSetCollisionFlagsRecursive_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	SceneObjectSetCollisionFlagsRecursive(ARG32(0), ARG32(1), &eax_out, &ebp_out);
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

void GameObjectCopyFromTemplate_entry(void)
{
	g_edx = GameObjectCopyFromTemplate(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectDrawOrientedOutline_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	GameObjectDrawOrientedOutline(ARG32(0), ARG32(2), ARG32(3), ARG32(4), ARG32(5), &eax_out, &ecx_out);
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

void GameObjectSplineTransformUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSplineTransformUpdate(ARG32(0), ARG32(1), ARG32(2));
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

void GameObjectSetPathPoint_entry(void)
{
	GameObjectSetPathPoint(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectWrapPathFraction_entry(void)
{
	x87_push(GameObjectWrapPathFraction(ARG32(0), ARG32(1)));
	g_esp += 4u;
}

void GameObjectGetName_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	GameObjectGetName(ARG32(0), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void GameObjectLastGetName_entry(void)
{
	g_eax = GameObjectLastGetName();
	g_esp += 4u;
}

void GameObjectDestroyStoredObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDestroyStoredObjects(g_eax, g_ecx, g_edx);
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

void GameObjectCreatePlayerOnOpenPort_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectCreatePlayerOnOpenPort(g_eax, ARG32(1));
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

void GameObjectSendTransformToChild_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSendTransformToChild(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectUpdateTurnRate_entry(void)
{
	g_ebp = GameObjectUpdateTurnRate(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void GameObjectUpdateAimRotation_entry(void)
{
	g_ebp = GameObjectUpdateAimRotation(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void GameObjectResolveHandleField_entry(void)
{
	g_eax = GameObjectResolveHandleField(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectFindNearestTargetInCone_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	GameObjectFindNearestTargetInCone(g_ebx, g_ebp, ARG32(0), ARG32(1), &eax_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void GameObjectResolveTarget_entry(void)
{
	g_edi = GameObjectResolveTarget(g_ebx, g_ebp, g_edi, ARG32(0));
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
	g_eax = GameObjectCreateNodeFromClone(g_esi);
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

void GameObjectAllocate_entry(void)
{
	g_eax = GameObjectAllocate(ARG32(0));
	g_esp += 4u;
}

void GameObjectSetRegistryIndex_entry(void)
{
	GameObjectSetRegistryIndex(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectSetTargetHandle_entry(void)
{
	GameObjectSetTargetHandle(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectPoolReleaseAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectPoolReleaseAll(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectGetVector_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectGetVector(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectHandleGetSide_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectHandleGetSide(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(GameObjectHandleGetHitPoints(ARG32(0)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectHandleGetMaxHitPoints_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	x87_push(GameObjectHandleGetMaxHitPoints(ARG32(0)));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectHandleWalks_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectHandleWalks(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectHandleGetOrientationMatrix_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectHandleGetOrientationMatrix(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectHandleGetHeadingVector_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	GameObjectHandleGetHeadingVector(ARG32(0), ARG32(1), &eax_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void EntryPoolClearEntry_entry(void)
{
	g_eax = EntryPoolClearEntry(ARG32(0));
	g_esp += 4u;
}

void EntryPoolClearEntryTail_entry(void)
{
	EntryPoolClearEntryTail(g_eax, g_ecx);
	g_esp += 4u;
}

void EntryPoolAllocInitializedEntry_entry(void)
{
	g_eax = EntryPoolAllocInitializedEntry(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7));
	g_esp += 4u;
}

void TimedEventQueue_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimedEventQueue(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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

void GameObjectNormalizeDirectionToHandle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectNormalizeDirectionToHandle(g_eax, g_ebx, g_ebp, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectDrawLineStrip_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawLineStrip(g_eax, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCopyMatrixToSlot_entry(void)
{
	GameObjectCopyMatrixToSlot(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectChildrenChangeSceneFlags_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectChildrenChangeSceneFlags(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectCloneAttachedObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCloneAttachedObject(g_ebx, ARG32(2));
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

void GameObjectUpdateTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectUpdateTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSortLinkedHandlesByKey_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSortLinkedHandlesByKey(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectIsPointFarFromPosition_entry(void)
{
	g_eax = GameObjectIsPointFarFromPosition(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectDetachAttachment_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectDetachAttachment(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectValidateAttachmentSlotIndex_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectValidateAttachmentSlotIndex(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectAddNodeToPath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectAddNodeToPath(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSetAttachmentSlotIndex_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSetAttachmentSlotIndex(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSetTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSetTarget(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectComputePathToNearestEntity_entry(void)
{
	uint32_t edi_kept = g_edi;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	GameObjectComputePathToNearestEntity(g_edi, ARG32(0), ARG32(1), &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void GameObjectDrawIndexedLineList_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawIndexedLineList(g_eax, g_esi, ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSaveTransformToGlobals_entry(void)
{
	GameObjectSaveTransformToGlobals(g_eax);
	g_esp += 4u;
}

void GameObjectBuildWorldTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectBuildWorldTransform(g_eax, g_ebp, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSetIndexedValue_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	GameObjectSetIndexedValue(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void GameObjectClearSelection_entry(void)
{
	g_eax = GameObjectClearSelection(ARG32(0));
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

void GameObjectUpdateRollTurn_entry(void)
{
	uint32_t ebx_out = g_ebx;
	double f0_out;
	GameObjectUpdateRollTurn(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &ebx_out, &f0_out);
	g_ebx = ebx_out;
	x87_push(f0_out);
	g_esp += 4u;
}

void GameObjectInitModel_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectInitModel(g_eax, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectDrawBoundingBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawBoundingBox(g_eax, g_ecx, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSendRadialMessageAndCreateEffects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectSendRadialMessageAndCreateEffects(ARG32(1), ARG32(2), ARG32(3), ARG32(5));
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

void GameObjectFindAncestor_entry(void)
{
	g_eax = GameObjectFindAncestor(ARG32(0));
	g_esp += 4u;
}

void GameObjectSetPosition_entry(void)
{
	g_eax = GameObjectSetPosition(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectSetVector_entry(void)
{
	g_eax = GameObjectSetVector(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectFollowLinkedObject_entry(void)
{
	g_eax = GameObjectFollowLinkedObject(ARG32(0));
	g_esp += 4u;
}

void GameObjectBlendWeightedPositions_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectBlendWeightedPositions(g_eax, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectPairTestLineOfSight_entry(void)
{
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	GameObjectPairTestLineOfSight(g_edi, ARG32(0), ARG32(1), &eax_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void GameObjectPairTestOverlap_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectPairTestOverlap(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectTimersClearUnused_entry(void)
{
	GameObjectTimersClearUnused(ARG32(0));
	g_esp += 4u;
}

void GameObjectSetTransformFrom_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSetTransformFrom(ARG32(0), ARG32(1));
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

void GameObjectIsAlive_entry(void)
{
	g_eax = GameObjectIsAlive(ARG32(0));
	g_esp += 4u;
}

void GameObjectInitTransform_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectInitTransform(ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectTickLifetimeTimer_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t edi_out = g_edi;
	GameObjectTickLifetimeTimer(g_ebp, ARG32(1), ARG32(2), &eax_out, &ebx_out, &edi_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void MotionStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MotionStart(ARG32(1));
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

void GameObjectFindNearestWithinRange_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectFindNearestWithinRange(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectPlaceOnLocalGrid_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectPlaceOnLocalGrid(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSlotsRefreshInBounds_entry(void)
{
	GameObjectSlotsRefreshInBounds(g_ebx, ARG32(0));
	g_esp += 4u;
}

void GameObjectGetSubobjectData_entry(void)
{
	g_eax = GameObjectGetSubobjectData(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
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

void GameObjectDrawBoundsLines_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawBoundsLines(g_eax);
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

void GameObjectUpdateBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectUpdateBounds(g_esi, g_edi, ARG32(1));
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

void GameObjectGetStateCode_entry(void)
{
	g_eax = GameObjectGetStateCode(ARG32(0));
	g_esp += 4u;
}

void GameObjectSetSplineKind_entry(void)
{
	GameObjectSetSplineKind(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectSetSplineKindWithData_entry(void)
{
	GameObjectSetSplineKindWithData(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void GameObjectSetPathKind_entry(void)
{
	g_edx = GameObjectSetPathKind(g_edx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectSetCivilianKind_entry(void)
{
	GameObjectSetCivilianKind(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void GameObjectGetStateTarget_entry(void)
{
	g_eax = GameObjectGetStateTarget(ARG32(0));
	g_esp += 4u;
}

void GameObjectGetStateTargetViaLinkTail_entry(void)
{
	g_eax = GameObjectGetStateTargetViaLinkTail(g_eax);
	g_esp += 4u;
}

void GameObjectGetStateTargetLinkTail_entry(void)
{
	g_eax = GameObjectGetStateTargetLinkTail(g_eax);
	g_esp += 4u;
}

void GameObjectDrawDebugOverlay_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawDebugOverlay(g_eax, g_ecx, g_edi, ARG32(2));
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

void GameObjectSetVisibleTime_entry(void)
{
	g_eax = GameObjectSetVisibleTime(ARG32(0));
	g_esp += 4u;
}

void GameObjectDrawMarkers_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectDrawMarkers(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectComputeAimTurn_entry(void)
{
	GameObjectComputeAimTurn(g_ecx, g_edx, g_edi, ARG32(2));
	g_esp += 4u;
}

void GameObjectUpdateAimTurn_entry(void)
{
	GameObjectUpdateAimTurn(g_eax, g_ecx, g_ebx, g_esi, ARG32(1));
	g_esp += 4u;
}

void GameObjectGetSceneTransform_entry(void)
{
	g_eax = GameObjectGetSceneTransform(g_eax);
	g_esp += 4u;
}

void GameObjectUpdateMovement_entry(void)
{
	g_ebp = GameObjectUpdateMovement(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void GameObjectBuildRotationMatrix_entry(void)
{
	GameObjectBuildRotationMatrix(ARG32(1), ARG32(3), ARG32(4), ARG32(5), ARG32(6), ARG32(7), ARG32(8), ARG32(9));
	g_esp += 4u;
}

void GameObjectProbeNearbySceneObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	GameObjectProbeNearbySceneObjects(g_ebx, g_ebp, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &esi_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void GameObjectFindNearestPathSegment_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	GameObjectFindNearestPathSegment(ARG32(1), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void GameObjectMoveToGridCell_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectMoveToGridCell(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectAttachmentAdvance_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectAttachmentAdvance(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectAttachmentCycleCommand_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectAttachmentCycleCommand(g_ecx, g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectUpdateTurnRates_entry(void)
{
	g_ebp = GameObjectUpdateTurnRates(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void GameObjectIntegrateScenePosition_entry(void)
{
	g_eax = GameObjectIntegrateScenePosition(g_eax, g_esi, ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void GameObjectCreateRandomInBox_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectCreateRandomInBox(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectPairClassifyState_entry(void)
{
	GameObjectPairClassifyState(g_esi);
	g_esp += 4u;
}

void GameObjectPlaceOnLocalGridStartMotion_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectPlaceOnLocalGridStartMotion(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectPlaceOnLocalGridFromRef_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = GameObjectPlaceOnLocalGridFromRef(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectSpawnSpreadParticlesAndDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	GameObjectSpawnSpreadParticlesAndDestroy(ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void GameObjectInvokeChildrenVirtual_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	GameObjectInvokeChildrenVirtual(ARG32(0), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void GameObjectSetTimedFlag_entry(void)
{
	GameObjectSetTimedFlag(ARG32(0), ARG32(1));
	g_esp += 4u;
}
