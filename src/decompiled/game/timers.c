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
	uint32_t eax = 0;

	x86_rep_stos32(MissionTimers_VA, 0u, 0x1E0u);
	x86_rep_stos32(MissionTimersUnused_VA, 0u, 0x20u);
	eax = MissionTimers_VA;
	do
	{
		MEM32(eax) = 0u;
		eax += 0x18u;
	} while ((int32_t)eax < 0x1E5FB8);
	eax = 1u;
	return eax;
}

/* Returns the timer slot for an index (index * 0x18 + 0x1E5838). */
uint32_t TimerGet(uint32_t timer_slot)
{
	uint32_t eax = 0;

	eax = timer_slot * 3u * 8u + MissionTimers_VA;
	return eax;
}

/* Advances a timer slot by the vcGameTime elapsed since its last update times its rate, and when its
   display flag is set formats minutes:seconds with vcFormatAppend/vcFormatLast and draws it through
   PlayerTimerSetText. */
void TimerUpdate(uint32_t timer_slot, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t arg1 = 0, arg2 = 0, colour = 0, eax = 0, ecx = 0, edx = 0, format = 0, ignored = 0, mission_timer = 0, player_index = 0, size = 0, text = 0, visible = 0;
	uint32_t t1 = 0, t2 = 0;

	mission_timer = timer_slot * 3u * 8u + MissionTimers_VA;
	if (mission_timer == 0u || MEM32(mission_timer + 4u) == 0u)
	{
		*p_eax = mission_timer;
		return;
	}
	ecx = vcGameTime;
	t1 = MEM32(mission_timer + 0xCu) + (ecx - MEM32(mission_timer + 8u)) * MEM32(mission_timer + 0x10u);
	MEM32(mission_timer + 0xCu) = t1;
	if ((int32_t)t1 < 0)
		MEM32(mission_timer + 0xCu) = 0u;
	MEM32(mission_timer + 8u) = ecx;
	if (MEM32(mission_timer + 0x14u) != 0u)
	{
		edx = (int32_t)(((uint64_t)(int64_t)(int32_t)0x10624DD3u * (uint64_t)(int64_t)(int32_t)MEM32(mission_timer + 0xCu)) >> 32) >> 6;
		ignored = x86_call(vcFormatClear_entry, 0x0001E78Cu, 0);
		eax = edx + (edx >> 31);
		edx = (int32_t)eax >> 31;
		t2 = x86_srem64(edx, eax, 0x3Cu);
		arg2 = t2;
		arg1 = x86_sdiv64(edx, eax, 0x3Cu);
		format = ClockFormat_VA;
		x86_call(vcFormatAppend_entry, 0x0001E7A2u, 3, format, arg1, arg2);
		eax = x86_call(vcFormatLast_entry, 0x0001E7B3u, 0);
		text = eax;
		player_index = 0u;
		colour = 0xFFFFFFFFu;
		size = 0x41A00000u;
		visible = 1u;
		PlayerTimerSetText(player_index, text, colour, size, visible, &mission_timer, p_ebx);
	}
	*p_eax = mission_timer;
}

/* Calls PlayerTimerSetVisible and then TimerUpdate for each of the 0x50 timer slots. */
void TimerUpdateAll(uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t esi = 0, player = 0, timer_slot = 0, visible = 0;

	visible = 0u;
	player = 0u;
	PlayerTimerSetVisible(player, visible);
	esi = 0u;
	do
	{
		timer_slot = esi;
		TimerUpdate(timer_slot, p_eax, p_ebx);
		esi++;
	} while ((int32_t)esi < 0x50);
}

/* Finds a free timer slot from index 0x10 on and stores arg0 in it, returning the slot index or
   0xFFFFFFFF when none is free. */
void TimerSlotAllocate(uint32_t allocated, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t eax = 0, mission_timer = 0, object_group_component_handle = 0;

	eax = 0x10u;
	mission_timer = MissionTimers(16);
	for (;;)
	{
		if (mission_timer == 0u || MEM32(mission_timer) != 0u)
		{
			mission_timer += 0x18u;
			eax++;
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
	if (eax == 0x50u)
		eax = 0xFFFFFFFFu;
	*p_eax = eax;
}

/* Activates the timer slot, storing vcGameTime, the remaining time, the rate and the display flag. */
void TimerStart(uint32_t timer_slot, uint32_t time_ms, uint32_t rate, uint32_t shown)
{
	uint32_t mission_timer = 0;

	mission_timer = timer_slot * 3u * 8u + MissionTimers_VA;
	if (mission_timer != 0u)
	{
		MEM32(mission_timer + 8u) = vcGameTime;
		MEM32(mission_timer + 0xCu) = time_ms;
		MEM32(mission_timer + 4u) = 1u;
		MEM32(mission_timer + 0x10u) = rate;
		MEM32(mission_timer + 0x14u) = shown;
	}
}

/* Deactivates the timer slot by clearing its active field. */
void TimerStop(uint32_t timer)
{
	uint32_t mission_timer = 0;

	mission_timer = timer * 3u * 8u + MissionTimers_VA;
	if (mission_timer != 0u)
		MEM32(mission_timer + 4u) = 0u;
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
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimerUpdate(ARG32(0), &eax_out, &ebx_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void TimerUpdateAll_entry(void)
{
	uint32_t ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimerUpdateAll(&eax_out, &ebx_out);
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void TimerSlotAllocate_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	TimerSlotAllocate(ARG32(0), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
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
