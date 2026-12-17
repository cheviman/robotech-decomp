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
uint32_t StatsSlotValuesRestoreOrAllocate(uint32_t allocate)
{
	uint32_t allocate_2 = 0, stat_entry = 0, stat_number = 0, stat_offset = 0;

	allocate_2 = allocate;
	stat_offset = 0u;
	do
	{
		stat_number = MEM32(stat_offset + SavedStatIds_VA);
		if (allocate_2 == 0u)
			stat_entry = StatsSetValue(stat_number, 0u, MEM32(stat_offset + SavedGameStats_VA));
		else
		{
			stat_entry = StatsAllocSlot(stat_number);
			if (stat_entry != 0u)
				MEM32(stat_offset + SavedGameStats_VA) = StatEntry_count(stat_entry);
		}
		stat_offset += 4u;
	} while ((int32_t)stat_offset < 0x74);
	return stat_entry;
}

/* returns its argument plus 0x60, converting an object handle into a Stats array index (the caller
   passes it to StatsGetSlot) */
uint32_t StatsIndexFromHandle(uint32_t handle)
{
	return handle + 0x60u;
}

/* allocates the Stats array of StatsCount entries (count, default 0x80) of 12 bytes each, stores arg1 in
   0x1EA63C and marks every slot free */
uint32_t StatsInit(uint32_t count, uint32_t init_argument)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t byte_size = 0, clear_count = 0, eax = 0, init_argument_2 = 0, init_argument_3 = 0, stats = 0, stats_2 = 0, stats_count = 0, stats_left = 0;
	uint32_t t1 = 0;

	stats_count = count;
	StatsFirstEmpty = 0xFFFFFFFFu;
	Stats = 0u;
	StatsReady = 0u;
	if ((int32_t)stats_count <= 0)
		stats_count = 0x80u;
	init_argument_2 = init_argument;
	overflow = 0u;
	negative = init_argument_2 >> 31;
	byte_size = (stats_count * 3u) << 2;
	StatsCount = stats_count;
	init_argument_3 = ((negative ^ overflow) - 1u) & init_argument_2;
	StatsInitArgument = init_argument_3;
	g_edx = init_argument_3;
	x86_call(crt_malloc, 0x00030411u, 1, byte_size);
	eax = g_eax;
	stats = eax;
	eax = 0u;
	Stats = stats;
	if (stats == 0u)
		return eax;
	clear_count = byte_size >> 2;
	stats_2 = stats;
	StatsFirstEmpty = eax;
	x86_rep_stos32(stats_2, eax, clear_count);
	x86_rep_stos8(stats_2 + clear_count * 4u, eax, 0u);
	stats_left = StatsCount;
	if ((int32_t)stats_left > 0)
	{
		eax = stats;
		do
		{
			MEM32(eax) = 0xFFFFFFFFu;
			t1 = stats_left;
			stats_left = t1 - 1u;
			eax += 0xCu;
		} while (t1 != 1u);
	}
	eax = 1u;
	return eax;
}

/* frees the Stats array and clears 0x1EA634 */
uint32_t StatsShutdown(uint32_t edx)
{
	uint32_t block = 0;

	block = Stats;
	StatsReady = 0u;
	if (block != 0u)
	{
		g_edx = edx;
		x86_call(crt_free, 0x00030479u, 1, block);
		block = g_eax;
		Stats = 0u;
	}
	return block;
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
	if ((uint32_t)StatEntry_state(stat_entry) != 0xFFFFFFFFu)
		return stat_entry;
	StatEntry_state(stat_entry) = -2;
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
	if ((uint32_t)StatEntry_state(stat_entry) != 0xFFFFFFFFu)
		return stat_entry;
	StatEntry_state(stat_entry) = -2;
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
	if ((uint32_t)StatEntry_state(stat_index) != 0xFFFFFFFFu)
		return stat_index;
	StatEntry_state(stat_index) = -2;
	return stat_index;
}

/* bounds-checks an index against StatsCount, marks the slot used, and returns the slot's value field at
   offset 8 */
uint32_t StatsGetValue(uint32_t stat_index)
{
	uint32_t stat_entry = 0;

	stat_entry = stat_index;
	if ((int32_t)stat_entry < 0 || StatsCount <= (int32_t)stat_entry)
		return 0u;
	stat_entry = Stats + stat_entry * 3u * 4u;
	if ((uint32_t)StatEntry_state(stat_entry) == 0xFFFFFFFFu)
		StatEntry_state(stat_entry) = -2;
	if (stat_entry == 0u)
		return 0u;
	return StatEntry_count(stat_entry);
}

/* returns the Stats slot for an index without any bounds check */
uint32_t StatsGetSlot(uint32_t stat_index)
{
	return Stats + stat_index * 3u * 4u;
}

/* frees every Stats slot from index 0 up to StatsCount and sets 0x1EA644 to 0 */
void StatsResetAllSlots(void)
{
	uint32_t count_ptr = 0, esi = 0, i = 0, stat_count = 0;

	stat_count = StatsCount;
	esi = 0u;
	i = 0u;
	if ((int32_t)stat_count <= 0)
	{
		StatsFirstEmpty = esi;
		return;
	}
	count_ptr = Stats + 8u;
	do
	{
		if ((int32_t)esi <= (int32_t)i && (int32_t)i < (int32_t)stat_count)
		{
			MEM32(count_ptr - 8u) = 0xFFFFFFFFu;
			MEM32(count_ptr - 4u) = esi;
			MEM32(count_ptr) = esi;
		}
		count_ptr += 0xCu;
		i++;
	} while ((int32_t)i < (int32_t)stat_count);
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
		StatEntry_state(stat_entry) = -2;
		StatEntry_sum(stat_entry) = (float)x87_round(x87_float(sum) + (double)StatEntry_sum(stat_entry));
		StatEntry_count(stat_entry) += count;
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
	uint32_t stat_entry = 0, stat_index_2 = 0;

	stat_index_2 = stat_index;
	if ((int32_t)stat_index_2 < 0 || StatsCount <= (int32_t)stat_index_2)
	{
		stat_index_2 = 0xFFFFFFFFu;
		return stat_index_2;
	}
	stat_entry = Stats + stat_index_2 * 3u * 4u;
	StatEntry_state(stat_entry) = -2;
	StatEntry_sum_BITS(stat_entry) = sum;
	StatEntry_count(stat_entry) = count;
	if (stat_index_2 != (uint32_t)StatsFirstEmpty)
		return stat_index_2;
	StatsFirstEmpty = 0xFFFFFFFFu;
	return stat_index_2;
}

void StatsSlotValuesRestoreOrAllocate_entry(void)
{
	g_eax = StatsSlotValuesRestoreOrAllocate(ARG32(0));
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
