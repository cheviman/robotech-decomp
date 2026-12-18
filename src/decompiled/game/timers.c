/**
 *    Name:        game/timers.c
 *    Description: the game's timers: the countdowns a mission shows
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Clears the timer table (0x50 slots of 0x18 bytes at 0x1E5838) and the block at 0x1E57B8, called from
   the game reset paths. */
uint32_t TimerTableReset(void)
{
	uint32_t mission_timer = 0;

	x86_rep_stos32(MissionTimers_VA, 0u, 0x1E0u);
	x86_rep_stos32(MissionTimersUnused_VA, 0u, 0x20u);
	mission_timer = MissionTimers_VA;
	do
	{
		MEM32(mission_timer) = 0u;
		mission_timer += 0x18u;
	} while ((int32_t)mission_timer < 0x1E5FB8);
	return 1u;
}

/* Returns the timer slot for an index (index * 0x18 + 0x1E5838). */
uint32_t TimerGet(uint32_t timer_slot)
{
	return timer_slot * 3u * 8u + MissionTimers_VA;
}

/* Advances a timer slot by the vcGameTime elapsed since its last update times its rate, and when its
   display flag is set formats minutes:seconds with vcFormatAppend/vcFormatLast and draws it through
   PlayerTimerSetText. */
uint32_t TimerUpdate(uint32_t timer_slot)
{
	uint32_t formatted_text = 0, game_time = 0, mission_timer = 0, seconds = 0, seconds_floor = 0, seconds_sign = 0;
	uint32_t t1 = 0, t2 = 0;

	mission_timer = timer_slot * 3u * 8u + MissionTimers_VA;
	if (mission_timer == 0u || MissionTimer_running(mission_timer) == 0u)
		return mission_timer;
	game_time = vcGameTime;
	t1 = MissionTimer_value(mission_timer) + (game_time - MissionTimer_updated_at(mission_timer)) * MissionTimer_rate(mission_timer);
	MissionTimer_value(mission_timer) = t1;
	if ((int32_t)t1 < 0)
		MissionTimer_value(mission_timer) = 0;
	MissionTimer_updated_at(mission_timer) = game_time;
	if (MissionTimer_shown(mission_timer) != 0u)
	{
		seconds_floor = (int32_t)(((uint64_t)(int64_t)(int32_t)0x10624DD3u * (uint64_t)(int64_t)MissionTimer_value(mission_timer)) >> 32) >> 6;
		vcFormatClear();
		seconds = seconds_floor + (seconds_floor >> 31);
		seconds_sign = (int32_t)seconds >> 31;
		t2 = x86_srem64(seconds_sign, seconds, 0x3Cu);
		x86_call(vcFormatAppend_entry, 0x0001E7A2u, 3, ClockFormat_VA, x86_sdiv64(seconds_sign, seconds, 0x3Cu), t2);
		formatted_text = vcFormatLast();
		mission_timer = PlayerTimerSetText(0u, formatted_text, 0xFFFFFFFFu, 0x41A00000u, 1u);
	}
	return mission_timer;
}

/* Calls PlayerTimerSetVisible and then TimerUpdate for each of the 0x50 timer slots. */
uint32_t TimerUpdateAll(void)
{
	uint32_t i = 0, mission_timer = 0;

	PlayerTimerSetVisible(0u, 0u);
	i = 0u;
	do
	{
		mission_timer = TimerUpdate(i);
		i++;
	} while ((int32_t)i < 0x50);
	return mission_timer;
}

/* Finds a free timer slot from index 0x10 on and stores arg0 in it, returning the slot index or
   0xFFFFFFFF when none is free. */
uint32_t TimerSlotAllocate(uint32_t allocated)
{
	uint32_t mission_timer = 0, object_group_component_handle = 0, slot_index = 0;

	slot_index = 0x10u;
	mission_timer = MissionTimers(16);
	for (;;)
	{
		if (mission_timer == 0u || MEM32(mission_timer) != 0u)
		{
			mission_timer += 0x18u;
			slot_index++;
			if ((int32_t)mission_timer >= 0x1E5FB8)
				break;
			continue;
		}
		object_group_component_handle = allocated;
		if (object_group_component_handle == 0u)
			break;
		MEM32(mission_timer) = object_group_component_handle;
		break;
	}
	if (slot_index == 0x50u)
		slot_index = 0xFFFFFFFFu;
	return slot_index;
}

/* Activates the timer slot, storing vcGameTime, the remaining time, the rate and the display flag. */
void TimerStart(uint32_t timer_slot, uint32_t time_ms, uint32_t rate, uint32_t shown)
{
	uint32_t mission_timer = 0;

	mission_timer = timer_slot * 3u * 8u + MissionTimers_VA;
	if (mission_timer != 0u)
	{
		MissionTimer_updated_at(mission_timer) = vcGameTime;
		MissionTimer_value(mission_timer) = time_ms;
		MissionTimer_running(mission_timer) = 1u;
		MissionTimer_rate(mission_timer) = rate;
		MissionTimer_shown(mission_timer) = shown;
	}
}

/* Deactivates the timer slot by clearing its active field. */
void TimerStop(uint32_t timer)
{
	uint32_t mission_timer = 0;

	mission_timer = timer * 3u * 8u + MissionTimers_VA;
	if (mission_timer != 0u)
		MissionTimer_running(mission_timer) = 0u;
}

void TimerTableReset_entry(void)
{
	g_eax = TimerTableReset();
	g_esp += 4u;
}

void TimerGet_entry(void)
{
	g_eax = TimerGet(ARG32(0));
	g_esp += 4u;
}

void TimerUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimerUpdate(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimerUpdateAll_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = TimerUpdateAll();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void TimerSlotAllocate_entry(void)
{
	g_eax = TimerSlotAllocate(ARG32(0));
	g_esp += 4u;
}

void TimerStart_entry(void)
{
	TimerStart(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void TimerStop_entry(void)
{
	TimerStop(ARG32(0));
	g_esp += 4u;
}
