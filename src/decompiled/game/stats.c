/**
 *    Name:        game/stats.c
 *    Description: the statistics a mission and a profile keep: kills, shots, medals
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Walks the stat ids in the table at 0x1B09C8, restoring each saved value at 0x1EA46C with StatsSetValue
   when allocate is 0, or allocating a fresh slot with StatsAllocSlot and storing its value when allocate
   is not 0. */
void StatsSlotValuesRestoreOrAllocate(uint32_t allocate, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t ebx = *p_ebx;
	uint32_t allocate_2 = 0, count = 0, eax = 0, esi = 0, stat_entry = 0, stat_index = 0, sum = 0;

	allocate_2 = allocate;
	esi = 0u;
	do
	{
		eax = MEM32(esi + SavedStatIds_VA);
		if (allocate_2 == 0u)
		{
			count = MEM32(esi + SavedGameStats_VA);
			sum = 0u;
			stat_index = eax;
			stat_entry = StatsSetValue(stat_index, sum, count);
		}
		else
		{
			stat_index = eax;
			stat_entry = StatsAllocSlot(stat_index);
			if (stat_entry != 0u)
				MEM32(esi + SavedGameStats_VA) = StatEntry_count(stat_entry);
		}
		esi += 4u;
	} while ((int32_t)esi < 0x74);
	*p_eax = stat_entry;
}

/* returns its argument plus 0x60, converting an object handle into a Stats array index (the caller
   passes it to StatsGetSlot) */
uint32_t StatsIndexFromHandle(uint32_t handle)
{
	uint32_t eax = 0;

	eax = handle + 0x60u;
	return eax;
}

/* allocates the Stats array of StatsCount entries (count, default 0x80) of 12 bytes each, stores arg1 in
   0x1EA63C and marks every slot free */
uint32_t StatsInit(uint32_t count, uint32_t arg1)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, ecx = 0, edi = 0, edx = 0, esi = 0, size = 0;
	uint32_t t1 = 0;

	eax = count;
	StatsFirstEmpty = 0xFFFFFFFFu;
	Stats = 0u;
	StatsReady = 0u;
	if ((int32_t)eax <= 0)
		eax = 0x80u;
	ecx = arg1;
	overflow = 0u;
	negative = ecx >> 31;
	esi = (eax * 3u) << 2;
	size = esi;
	StatsCount = eax;
	edx = ((negative ^ overflow) - 1u) & ecx;
	StatsInitArgument = edx;
	g_edx = edx;
	x86_call(crt_malloc, 0x00030411u, 1, size);
	eax = g_eax;
	edx = g_edx;
	edx = eax;
	eax = 0u;
	Stats = edx;
	if (edx == 0u)
		return eax;
	ecx = esi >> 2;
	edi = edx;
	StatsFirstEmpty = eax;
	x86_rep_stos32(edi, eax, ecx);
	x86_rep_stos8(edi + ecx * 4u, eax, 0u);
	ecx = StatsCount;
	if ((int32_t)ecx > 0)
	{
		eax = edx;
		do
		{
			MEM32(eax) = 0xFFFFFFFFu;
			t1 = ecx;
			ecx = t1 - 1u;
			eax += 0xCu;
		} while (t1 != 1u);
	}
	eax = 1u;
	return eax;
}

/* frees the Stats array and clears 0x1EA634 */
uint32_t StatsShutdown(uint32_t edx)
{
	uint32_t eax = 0, ignored = 0, ptr = 0;

	eax = Stats;
	StatsReady = 0u;
	if (eax != 0u)
	{
		ptr = eax;
		g_edx = edx;
		x86_call(crt_free, 0x00030479u, 1, ptr);
		eax = g_eax;
		ignored = g_ecx;
		edx = g_edx;
		Stats = 0u;
	}
	return eax;
}

/* bounds-checks an index against StatsCount, returns the Stats slot, and marks it used (0xFFFFFFFE) if
   it was free (0xFFFFFFFF) */
uint32_t StatsAllocSlot(uint32_t stat_index)
{
	uint32_t stat_entry = 0;

	stat_entry = stat_index;
	if ((int32_t)stat_entry < 0 || StatsCount <= (int32_t)stat_entry)
	{
		stat_entry = 0u;
		return stat_entry;
	}
	stat_entry = Stats + stat_entry * 3u * 4u;
	if (MEM32(stat_entry) != 0xFFFFFFFFu)
		return stat_entry;
	MEM32(stat_entry) = 0xFFFFFFFEu;
	return stat_entry;
}

/* adds 0x60 to its argument and then runs the Stats slot allocation and bounds check */
uint32_t StatsAllocSlotByHandle(uint32_t handle)
{
	uint32_t stat_entry = 0;

	stat_entry = handle + 0x60u;
	if ((int32_t)stat_entry < 0 || StatsCount <= (int32_t)stat_entry)
	{
		stat_entry = 0u;
		return stat_entry;
	}
	stat_entry = Stats + stat_entry * 3u * 4u;
	if (MEM32(stat_entry) != 0xFFFFFFFFu)
		return stat_entry;
	MEM32(stat_entry) = 0xFFFFFFFEu;
	return stat_entry;
}

/* bounds-checks an index against StatsCount, returns the Stats slot, and marks it used (0xFFFFFFFE) if
   it was free (0xFFFFFFFF) */
uint32_t StatsAllocSlotForIndex(uint32_t stat_index)
{
	if ((int32_t)stat_index < 0 || StatsCount <= (int32_t)stat_index)
	{
		stat_index = 0u;
		return stat_index;
	}
	stat_index = Stats + stat_index * 3u * 4u;
	if (MEM32(stat_index) != 0xFFFFFFFFu)
		return stat_index;
	MEM32(stat_index) = 0xFFFFFFFEu;
	return stat_index;
}

/* bounds-checks an index against StatsCount, marks the slot used, and returns the slot's value field at
   offset 8 */
uint32_t StatsGetValue(uint32_t stat_index)
{
	uint32_t eax = 0, stat_entry = 0;

	stat_entry = stat_index;
	if ((int32_t)stat_entry < 0 || StatsCount <= (int32_t)stat_entry)
	{
		eax = 0u;
		return eax;
	}
	stat_entry = Stats + stat_entry * 3u * 4u;
	if (MEM32(stat_entry) == 0xFFFFFFFFu)
		MEM32(stat_entry) = 0xFFFFFFFEu;
	if (stat_entry == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(stat_entry + 8u);
	return eax;
}

/* returns the Stats slot for an index without any bounds check */
uint32_t StatsGetSlot(uint32_t stat_index)
{
	uint32_t eax = 0;

	eax = Stats + stat_index * 3u * 4u;
	return eax;
}

/* frees every Stats slot from index 0 up to StatsCount and sets 0x1EA644 to 0 */
void StatsResetAllSlots(void)
{
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0;

	edx = StatsCount;
	esi = 0u;
	ecx = 0u;
	if ((int32_t)edx <= 0)
	{
		StatsFirstEmpty = esi;
		return;
	}
	eax = Stats + 8u;
	do
	{
		if ((int32_t)esi <= (int32_t)ecx && (int32_t)ecx < (int32_t)edx)
		{
			MEM32(eax - 8u) = 0xFFFFFFFFu;
			MEM32(eax - 4u) = esi;
			MEM32(eax) = esi;
		}
		eax += 0xCu;
		ecx++;
	} while ((int32_t)ecx < (int32_t)edx);
	StatsFirstEmpty = esi;
}

/* Adds sum as a float and count as an int into the Stats entry at index stat_index after marking it
   0xFFFFFFFE, and clears the 0x1EA644 index when it matched. */
void StatsAccumulateValue(uint32_t stat_index, uint32_t sum, uint32_t count)
{
	uint32_t stat_entry = 0, stat_index_2 = 0;

	stat_index_2 = stat_index;
	if ((int32_t)stat_index_2 >= 0 && (int32_t)stat_index_2 < StatsCount)
	{
		stat_entry = Stats + stat_index_2 * 3u * 4u;
		MEM32(stat_entry) = 0xFFFFFFFEu;
		MEMF(stat_entry + 4u) = (float)x87_round(x87_float(sum) + FLOAT_AT(stat_entry + 4u));
		MEM32(stat_entry + 8u) = MEM32(stat_entry + 8u) + count;
		if (stat_index_2 == (uint32_t)StatsFirstEmpty)
		{
			StatsFirstEmpty = 0xFFFFFFFFu;
			return;
		}
	}
}

/* Stores flag 0xFFFFFFFE with sum and count into the Stats entry at index stat_index, returning the
   index (or -1 when out of range) and clearing the 0x1EA644 index when it matched. */
uint32_t StatsSetValue(uint32_t stat_index, uint32_t sum, uint32_t count)
{
	uint32_t eax = 0, stat_entry = 0;

	eax = stat_index;
	if ((int32_t)eax < 0 || StatsCount <= (int32_t)eax)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	stat_entry = Stats + eax * 3u * 4u;
	MEM32(stat_entry) = 0xFFFFFFFEu;
	MEM32(stat_entry + 4u) = sum;
	MEM32(stat_entry + 8u) = count;
	if (eax != (uint32_t)StatsFirstEmpty)
		return eax;
	StatsFirstEmpty = 0xFFFFFFFFu;
	return eax;
}

void StatsSlotValuesRestoreOrAllocate_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	StatsSlotValuesRestoreOrAllocate(ARG32(0), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void StatsIndexFromHandle_entry(void)
{
	g_eax = StatsIndexFromHandle(ARG32(0));
	g_esp += 4u;
}

void StatsInit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StatsInit(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StatsShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = StatsShutdown(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void StatsAllocSlot_entry(void)
{
	g_eax = StatsAllocSlot(ARG32(0));
	g_esp += 4u;
}

void StatsAllocSlotByHandle_entry(void)
{
	g_eax = StatsAllocSlotByHandle(ARG32(0));
	g_esp += 4u;
}

void StatsAllocSlotForIndex_entry(void)
{
	g_eax = StatsAllocSlotForIndex(g_eax);
	g_esp += 4u;
}

void StatsGetValue_entry(void)
{
	g_eax = StatsGetValue(ARG32(0));
	g_esp += 4u;
}

void StatsGetSlot_entry(void)
{
	g_eax = StatsGetSlot(ARG32(0));
	g_esp += 4u;
}

void StatsResetAllSlots_entry(void)
{
	StatsResetAllSlots();
	g_esp += 4u;
}

void StatsAccumulateValue_entry(void)
{
	StatsAccumulateValue(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void StatsSetValue_entry(void)
{
	g_eax = StatsSetValue(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}
