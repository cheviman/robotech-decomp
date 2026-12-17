/**
 *    Name:        game/mission.c
 *    Description: the mission: its objectives, its messages and how it ends
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Raises an award one rank (AwardRankIncrement) and, when it went up and MissionUnlocks has room, earns
   the paint design and opens the versus arena given (-1 for none, or one already had) and adds the line
   to MissionUnlocks. Hands back whether the award went up. */
uint32_t AwardGrant(uint32_t award, uint32_t paint_design, uint32_t level)
{
	uint32_t award_2 = 0, earned = 0, ecx = 0, incremented = 0, incremented_2 = 0, level_2 = 0, mission_unlock_offset = 0, paint_design_2 = 0, unlocked = 0;

	award_2 = award;
	incremented = AwardRankIncrement(award_2);
	incremented_2 = incremented;
	if (incremented_2 == 0u)
		return incremented_2;
	if ((uint32_t)MissionUnlockCount == 8u)
		return 0u;
	paint_design_2 = paint_design;
	if (paint_design_2 != 0xFFFFFFFFu)
	{
		earned = PaintDesignIsEarned(paint_design_2);
		if (earned != 0u)
			paint_design_2 = 0xFFFFFFFFu;
		else
			PaintDesignEarn(paint_design_2);
	}
	level_2 = level;
	if (level_2 == 0xFFFFFFFFu)
	{
		ecx = MissionUnlockCount;
		mission_unlock_offset = (ecx * 3u) << 2;
		MEM32(mission_unlock_offset + MissionUnlocks_VA) = award_2;
		MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = paint_design_2;
		MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = level_2;
		MissionUnlockCount = ecx + 1u;
		return incremented_2;
	}
	unlocked = LevelIsUnlocked(level_2);
	if (unlocked != 0u)
	{
		level_2 = 0xFFFFFFFFu;
		ecx = MissionUnlockCount;
		mission_unlock_offset = (ecx * 3u) << 2;
		MEM32(mission_unlock_offset + MissionUnlocks_VA) = award_2;
		MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = paint_design_2;
		MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = level_2;
		MissionUnlockCount = ecx + 1u;
		return incremented_2;
	}
	LevelFinishMark(level_2);
	ecx = MissionUnlockCount;
	mission_unlock_offset = (ecx * 3u) << 2;
	MEM32(mission_unlock_offset + MissionUnlocks_VA) = award_2;
	MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = paint_design_2;
	MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = level_2;
	MissionUnlockCount = ecx + 1u;
	return incremented_2;
}

/* Checks each AwardRank against LevelGetCurrent, LevelIsOpen, StatsGetValue, AwardRankIncrement and
   LevelGroupCompletedCountMinimum progress, queues the newly unlocked award entries into the 0x2B5E00
   table, and hands them to AwardGrant, earning paint designs with PaintDesignEarn when
   PaintDesignIsEarned says they are not held. */
uint32_t AwardCheckUnlocks(void)
{
	uint16_t completed_count_2 = 0, ebp = 0, esi = 0, rank_2 = 0, rank_3 = 0, value = 0;
	uint32_t completed_count = 0, earned = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, esi_2 = 0, incremented = 0, level = 0, mission_unlock_offset = 0, open = 0, raised = 0, rank = 0, stat_value = 0, unlocked = 0, veritech_choice = 0;
	uint32_t level_4 = 0, paint_design = 0, award_2 = 0;
	uint32_t jump_target = 0;

	eax = MissionCompleted;
	ebx = 0u;
	MissionUnlockCount = 0u;
	if (eax == 0u)
		return eax;
	level = LevelGetCurrent();
	eax = LevelGroupCompletedCountIncrement(level);
	esi = (uint16_t)eax;
	veritech_choice = VeritechChoiceOfPlayer(ebx);
	SavedGameRecordVeritechUsed(veritech_choice);
	eax = LevelGetCurrent();
	eax--;
	if (eax <= 0x30u)
	{
		jump_target = MEM32(MEM8(eax + 0x184FCu) * 4u + 0x184D0u);
		switch (jump_target)
		{
		case 0x0180B1u:
			value = 1u;
			raised = PilotRankRaise(value);
			if (raised != 0u)
			{
				level_4 = 0xFFFFFFFFu;
				paint_design = 0xFFFFFFFFu;
				award_2 = 0x12u;
				AwardGrant(award_2, paint_design, level_4);
			}
			break;
		case 0x0180CEu:
			level_4 = 0xFFFFFFFFu;
			paint_design = 3u;
			award_2 = ebx;
			AwardGrant(award_2, paint_design, level_4);
			break;
		case 0x0180D8u:
			value = 2u;
			raised = PilotRankRaise(value);
			if (raised != 0u)
				AwardGrant(0x12u, 0xFFFFFFFFu, 0xFFFFFFFFu);
			level_4 = 0xFFFFFFFFu;
			paint_design = 0xFFFFFFFFu;
			award_2 = 5u;
			AwardGrant(award_2, paint_design, level_4);
			break;
		case 0x0180FFu:
			value = 3u;
			raised = PilotRankRaise(value);
			if (raised != 0u)
			{
				open = LevelIsOpen(0x1Eu);
				if (open != 0u)
					AwardGrant(0x12u, 0xFFFFFFFFu, 0xFFFFFFFFu);
			}
			level_4 = 0xFFFFFFFFu;
			paint_design = 4u;
			award_2 = 1u;
			AwardGrant(award_2, paint_design, level_4);
			break;
		case 0x018134u:
			value = 4u;
			raised = PilotRankRaise(value);
			if (raised != 0u)
			{
				level_4 = 0xFFFFFFFFu;
				paint_design = 0xFFFFFFFFu;
				award_2 = 0x12u;
				AwardGrant(award_2, paint_design, level_4);
			}
			break;
		case 0x018151u:
			rank = AwardRank(0xCu);
			rank_3 = (uint16_t)rank;
			if ((int32_t)(((int16_t)rank_3 + 1u) * 3u) <= (int32_t)(int16_t)esi)
			{
				eax = AwardGrant(0xCu, 0xFFFFFFFFu, 0xFFFFFFFFu);
				if (eax != 0u && (uint16_t)rank_3 == 2u)
				{
					level_4 = 0x49u;
					paint_design = 7u;
					award_2 = 0xDu;
					AwardGrant(award_2, paint_design, level_4);
				}
			}
			break;
		case 0x018193u:
			level_4 = 0x43u;
			paint_design = 0xFFFFFFFFu;
			award_2 = 0xBu;
			AwardGrant(award_2, paint_design, level_4);
			break;
		case 0x01819Bu:
			value = 5u;
			raised = PilotRankRaise(value);
			if (raised != 0u)
				AwardGrant(0x12u, 0xFFFFFFFFu, 0xFFFFFFFFu);
			level_4 = 0xFFFFFFFFu;
			paint_design = 9u;
			award_2 = 0xFu;
			AwardGrant(award_2, paint_design, level_4);
			break;
		case 0x0181BFu:
			veritech_choice = VeritechChoiceOfPlayer(ebx);
			if (veritech_choice == 1u)
			{
				level_4 = 0x41u;
				paint_design = 6u;
				award_2 = 0xAu;
				AwardGrant(award_2, paint_design, level_4);
			}
			break;
		case 0x0181D5u:
			level = LevelGetCurrent();
			completed_count = LevelGroupCompletedCountGet(level);
			completed_count_2 = (uint16_t)completed_count;
			rank = AwardRank(0x11u);
			if ((int32_t)(((int16_t)rank + 1u) * 3u) <= (int32_t)(int16_t)completed_count_2)
			{
				level_4 = 0x3Fu;
				paint_design = 0xAu;
				award_2 = 0x11u;
				AwardGrant(award_2, paint_design, level_4);
			}
			break;
		case 0x018208u:
			break;
		}
	}
	rank = AwardRank(2u);
	rank_2 = (uint16_t)rank;
	stat_value = StatsGetValue(0xDu);
	if ((int32_t)(((int16_t)rank_2 + 1u) * 0x64u) <= (int32_t)stat_value)
	{
		incremented = AwardRankIncrement(2u);
		if (incremented != ebx)
		{
			ecx = MissionUnlockCount;
			if (ecx != 8u)
			{
				mission_unlock_offset = (ecx * 3u) << 2;
				MEM32(mission_unlock_offset + MissionUnlocks_VA) = 2u;
				MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MissionUnlockCount = ecx + 1u;
				if ((uint16_t)rank_2 == 2u)
					AwardGrant(3u, 5u, 0x47u);
			}
		}
	}
	rank = AwardRank(4u);
	rank_2 = (uint16_t)rank;
	completed_count = LevelGroupCompletedCountMinimum();
	if ((int32_t)((int16_t)rank_2 * 2u + 2u) <= (int32_t)completed_count)
	{
		esi_2 = 0x3Du;
		incremented = AwardRankIncrement(4u);
		if (incremented != 0u && (uint32_t)MissionUnlockCount != 8u)
		{
			unlocked = LevelIsUnlocked(esi_2);
			if (unlocked != 0u)
				esi_2 = 0xFFFFFFFFu;
			else
				LevelFinishMark(esi_2);
			ecx = MissionUnlockCount;
			mission_unlock_offset = (ecx * 3u) << 2;
			MEM32(mission_unlock_offset + MissionUnlocks_VA) = 4u;
			MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
			MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi_2;
			MissionUnlockCount = ecx + 1u;
		}
	}
	ebp = 6u;
	rank = AwardRank(6u);
	edi = 0x32u;
	esi = (uint16_t)rank;
	if ((uint16_t)esi == 3u)
	{
		ebp = 7u;
		rank = AwardRank(7u);
		edi = 0x4Bu;
		ebx = 0x96u;
		esi = (uint16_t)rank;
		if ((uint16_t)esi == 3u)
		{
			ebp = 8u;
			rank = AwardRank(8u);
			edi = 0x64u;
			ebx = 0x12Cu;
			esi = (uint16_t)rank;
		}
	}
	stat_value = StatsGetValue(0xEu);
	if ((int32_t)stat_value < (int32_t)(((int16_t)esi + 1u) * edi + ebx))
		edi = 0xFFFFFFFFu;
	else
	{
		esi_2 = (int16_t)ebp;
		incremented = AwardRankIncrement(esi_2);
		if (incremented == 0u)
			edi = 0xFFFFFFFFu;
		else
		{
			ecx = MissionUnlockCount;
			edi = 0xFFFFFFFFu;
			if (ecx != 8u)
			{
				mission_unlock_offset = (ecx * 3u) << 2;
				MEM32(mission_unlock_offset + MissionUnlocks_VA) = esi_2;
				MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
				MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi;
				MissionUnlockCount = ecx + 1u;
			}
		}
	}
	rank = AwardRank(6u);
	if ((uint16_t)rank == 3u)
	{
		rank = AwardRank(7u);
		if ((uint16_t)rank == 3u)
		{
			rank = AwardRank(8u);
			if ((uint16_t)rank == 3u)
			{
				rank = AwardRank(9u);
				if ((uint16_t)rank == 0u)
					AwardGrant(9u, edi, 0x45u);
			}
		}
	}
	rank = AwardRank(0xEu);
	rank_2 = (uint16_t)rank;
	stat_value = StatsGetValue(0x2Cu);
	if ((int32_t)(((int16_t)rank_2 + 1u) * 0x32u) <= (int32_t)stat_value)
	{
		esi_2 = 8u;
		incremented = AwardRankIncrement(0xEu);
		if (incremented != 0u && (uint32_t)MissionUnlockCount != esi_2)
		{
			earned = PaintDesignIsEarned(esi_2);
			if (earned != 0u)
				esi_2 = edi;
			else
				PaintDesignEarn(esi_2);
			ecx = MissionUnlockCount;
			mission_unlock_offset = (ecx * 3u) << 2;
			MEM32(mission_unlock_offset + MissionUnlocks_VA) = 0xEu;
			MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = esi_2;
			MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi;
			MissionUnlockCount = ecx + 1u;
		}
	}
	rank = AwardRank(0x10u);
	rank_2 = (uint16_t)rank;
	eax = StatsGetValue(0xFu);
	if ((int32_t)(((int16_t)rank_2 + 1u) * 0x32u) <= (int32_t)eax)
	{
		eax = AwardRankIncrement(0x10u);
		if (eax != 0u)
		{
			ecx = MissionUnlockCount;
			if (ecx != 8u)
			{
				eax = (ecx * 3u) << 2;
				MEM32(eax + MissionUnlocks_VA) = 0x10u;
				MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
				MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi;
				MissionUnlockCount = ecx + 1u;
			}
		}
	}
	return eax;
}

/* A message of the mission, by its text's number: adds the text to the mission log (MissionLogAddText);
   then, unless the word at 0x1BC470 is set or it comes with no sound file, either keeps it in the first
   free of the 24 records at 0x1BCC00 with vcGameTime (a third argument under 100) or destroys the timed
   text on screen and shows it now in player 1's HUD (the message box, the speaker's piece) and plays its
   sound. ObjectiveEntrySet and CompleteObjectiveActionFinishObjective call it. */
void MissionMessageShow(uint32_t text, uint32_t show_time, uint32_t urgent, uint32_t portrait, uint32_t sound_name)
{
	uint32_t zero = 0;
	uint8_t ecx_2 = 0;
	uint32_t always_shown = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_on = 0, mission_message = 0, object_handle = 0, player = 0, player_handle = 0, timed_text_screen_handle = 0;
	uint32_t sound_name_3 = 0, portrait_2 = 0, urgent_2 = 0, show_time_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	show_time_2 = show_time;
	urgent_2 = urgent;
	portrait_2 = portrait;
	sound_name_3 = sound_name;
	level_on = GameplayLevelIsOn();
	if (level_on != 0u)
		return;
	ebp = text;
	ebp = MissionLogAddText(ebp, ebp);
	if ((uint32_t)CinemaSkipping != 0u)
		return;
	ebx = sound_name_3;
	if (ebx == 0u || MEM8(ebx) == 0u)
		return;
	ecx = urgent_2;
	if (ecx < 0x64u)
	{
		esi = 0u;
		mission_message = MissionMessages_VA;
		while (MEM32(mission_message) != 0u)
		{
			esi++;
			mission_message += 0x118u;
			if ((int32_t)mission_message >= 0x1BE640)
				return;
		}
		esi = esi * 0x118u;
		MEM32(esi + MissionMessage_queued_at_VA(MissionMessages_VA)) = vcGameTime;
		MEM32(esi + MissionMessage_show_time_VA(MissionMessages_VA)) = show_time_2;
		MEM32(esi + MissionMessage_urgent_VA(MissionMessages_VA)) = ecx;
		MEM32(esi + MissionMessages_VA) = ebp;
		eax = ebx;
		edx = esi + MissionMessage_sound_VA(MissionMessages_VA) - ebx;
		do
		{
			ecx_2 = MEM8(eax);
			MEM8(edx + eax) = ecx_2;
			eax++;
		} while (ecx_2 != 0u);
		object_handle = vcObjectAddRef(portrait_2);
		MEM32(esi + MissionMessage_portrait_VA(MissionMessages_VA)) = object_handle;
		return;
	}
	timed_text_screen_handle = TimedTextScreenHandle;
	if (timed_text_screen_handle != 0u)
		GameObjectDestroy(timed_text_screen_handle, &ignored, &ignored_2, &ignored_3);
	player_handle = Players(0);
	if (player_handle == 0u)
		return;
	esi = ebx;
	edx = 0u;
	t1 = x86_repe_cmps8(esi, 0x18F474u, 0x15u);
	zero = MEM8(esi + (t1 - 1u)) == MEM8(0x18F474u + (t1 - 1u));
	if (zero)
		esi = 1u;
	else
	{
		esi = ebx;
		edx = 0u;
		t2 = x86_repe_cmps8(esi, 0x18F464u, 0x10u);
		zero = MEM8(esi + (t2 - 1u)) == MEM8(0x18F464u + (t2 - 1u));
		if (zero)
			esi = 1u;
		else
		{
			esi = ebx;
			edx = 0u;
			t3 = x86_repe_cmps8(esi, 0x18F44Cu, 0x16u);
			zero = MEM8(esi + (t3 - 1u)) == MEM8(0x18F44Cu + (t3 - 1u));
			if (zero)
				esi = 1u;
			else
				esi = 0u;
		}
	}
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored_2, &edx);
	else
		player = GameObjectLastObject;
	always_shown = esi;
	esi = show_time_2;
	HUDScreenShowMessageBox(Player_hud(player), ebp, esi, always_shown, &ignored, &edx);
	edi = portrait_2;
	if (edi == 0u)
	{
		if (MEM8(ebx) == 0u)
			return;
		SpeechOpen(edx, ebx, &ignored, &ignored_2, &ebp, &esi);
		MissionMessageSoundPending = 1u;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored_2, &edx);
	else
		player = GameObjectLastObject;
	HUDScreenShowMessagePortrait(Player_hud(player), edi, esi, &ignored, &edx);
	if (MEM8(ebx) == 0u)
		return;
	SpeechOpen(edx, ebx, &ignored, &ignored_2, &ebp, &esi);
	MissionMessageSoundPending = 1u;
}

typedef volatile struct
{
	uint8_t gap_0[20];
	uint32_t at_14;
	uint8_t gap_18[8];
	uint32_t at_20;
} MissionMessageQueueUpdate_Locals;

/* Run each frame (GameUpdate): starts the sound of a message once its stream is read; and when the
   player's HUD has no message up, takes the queued message with the earlier time (the ones marked urgent
   first), shows it in the player's HUD (HUDScreenShowMessageBox, its portrait with
   HUDScreenShowMessagePortrait), plays its sound, and frees its record and its portrait. */
void MissionMessageQueueUpdate(uint32_t *p_eax, uint32_t *p_ecx)
{
	MissionMessageQueueUpdate_Locals *local = NULL;
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, loaded = 0, player = 0, player_handle = 0, right = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (MissionMessageQueueUpdate_Locals *)XBOX_PTR(frame);
	eax = MissionMessageSoundPending;
	ebx = 0u;
	ebp = 0xFFFFFFFFu;
	esi = 0xF423Fu;
	if ((int32_t)eax > 0 && eax == 1u)
	{
		SpeechIsLoaded(&loaded, p_ecx);
		if (loaded != 0u)
		{
			MissionMessageSoundPending = ebx;
			SpeechPlay(&ignored, p_ecx);
		}
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, p_ecx, &ignored_2);
	else
		player = GameObjectLastObject;
	HUDScreenIsMessageShowing(Player_hud(player), &eax, p_ecx);
	if (eax != 0u)
	{
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		return;
	}
	edx = 0u;
	eax = MissionMessage_queued_at_VA(MissionMessages_VA);
	do
	{
		if (MEM32(eax - 0xCu) != ebx)
		{
			*p_ecx = MEM32(eax);
			if (*p_ecx < esi || ebx < MEM32(eax - 4u))
			{
				esi = *p_ecx;
				MEM32(eax - 4u) = ebx;
				ebp = edx;
			}
		}
		edx++;
		eax += 0x118u;
	} while ((int32_t)eax < 0x1BE64C);
	if (ebp == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		return;
	}
	ChatterLineStop(eax, edx);
	x86_rep_stos32(frame, 0u, 9u);
	right = vcScreenSafeWidth;
	local->at_14 = 5u;
	vcRectSet(frame, ebx, ebx, right, 0x64u);
	vcRectInflate(frame, 0xFFFFFFF1u, ebx);
	vcRectOffset(frame, ebx, 0x14u);
	ebp = ebp * 0x118u;
	eax = Players(0);
	local->at_20 = MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA));
	if (eax == ebx)
	{
		*p_ecx = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
		MEM32(ebp + MissionMessages_VA) = ebx;
		MEM8(ebp + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
		g_eax = eax;
		eax = vcObjectRelease(*p_ecx);
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		return;
	}
	ebx = ebp + MissionMessage_sound_VA(MissionMessages_VA);
	esi = ebx;
	t1 = x86_repe_cmps8(esi, 0x18F474u, 0x15u);
	zero = MEM8(esi + (t1 - 1u)) == MEM8(0x18F474u + (t1 - 1u));
	if (zero)
		esi = 1u;
	else
	{
		esi = ebx;
		t2 = x86_repe_cmps8(esi, 0x18F464u, 0x10u);
		zero = MEM8(esi + (t2 - 1u)) == MEM8(0x18F464u + (t2 - 1u));
		if (zero)
			esi = 1u;
		else
		{
			esi = ebx;
			t3 = x86_repe_cmps8(esi, 0x18F44Cu, 0x16u);
			zero = MEM8(esi + (t3 - 1u)) == MEM8(0x18F44Cu + (t3 - 1u));
			if (zero)
				esi = 1u;
			else
				esi = 0u;
		}
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &player, &ignored_3, &ignored_2);
	else
		player = GameObjectLastObject;
	edx = MEM32(ebp + MissionMessages_VA);
	HUDScreenShowMessageBox(Player_hud(player), edx, MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA)), esi, &ignored, &edx);
	eax = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
	if (eax != 0u)
	{
		player_handle = Players(0);
		if (player_handle != GameObjectLastHandle)
			GameObjectFromHandle(player_handle, &player, &ignored_3, &ignored_2);
		else
			player = GameObjectLastObject;
		edx = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
		HUDScreenShowMessagePortrait(Player_hud(player), edx, MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA)), &eax, &edx);
	}
	if (MEM8(ebx) != 0u)
	{
		SpeechOpen(edx, ebx, &eax, &ignored_3, &ebp, &esi);
		MissionMessageSoundPending = 1u;
	}
	ebx = 0u;
	*p_ecx = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
	MEM32(ebp + MissionMessages_VA) = ebx;
	MEM8(ebp + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
	g_eax = eax;
	eax = vcObjectRelease(*p_ecx);
	g_esp = g_esp + 0x24u;
	*p_eax = eax;
}

/* Clears the mission end timer's flags (0x1E62F4 started, 0x1E62F0 running, 0x1E6310 the end screen is
   up). */
void MissionEndTimerReset(void)
{
	MissionEnding = 0u;
	MissionEndTimerOn = 0u;
	MissionEndScreenUp = 0u;
}

/* Starts the countdown to the end of the mission: records the time it ends at (vcGameTime plus the
   delay: 4750 ms alone, 3000 ms for two players when it is negative) and whether to check for a failure
   (check_failure). */
uint32_t MissionEndTimerStart(uint32_t check_failure, uint32_t delay_ms)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t check_failure_2 = 0, eax = 0, edx = 0, mission_end_time = 0;

	eax = delay_ms;
	if ((int32_t)eax < 0)
	{
		edx = PlayerCount;
		overflow = x86_overflow_sub32(edx, 2u, 0u);
		negative = (edx - 2u) >> 31;
		eax = ((((negative ^ overflow) == 0u) - 1u) & ~0x6D5u) + 0x128Eu;
	}
	mission_end_time = vcGameTime + eax;
	check_failure_2 = check_failure;
	MissionEnding = 1u;
	MissionEndTime = mission_end_time;
	MissionEndChecksFailure = check_failure_2;
	MissionEndTimerOn = 1u;
	return check_failure_2;
}

/* Looks at the players and at the 32 objectives: MissionPlayerAlive when a player's object is there,
   MissionRequiredDone 0 when a required objective has no result, MissionOptionalDone 0 when another has
   none; clears MissionCompleted unless both a player lives and the required ones are done. */
uint32_t MissionStatusFlagsRefresh(void)
{
	uint32_t alive = 0, eax = 0, ebx = 0, i = 0, ignored = 0, ignored_2 = 0, objective = 0, player_entry = 0, required = 0;

	player_entry = Players_VA;
	ebx = 0u;
	do
	{
		eax = MEM32(player_entry);
		if (eax != ebx)
		{
			ObjectHandleIsAlive(eax, &alive, &ignored, &ignored_2);
			if (alive != 0u)
				MissionPlayerAlive = 1u;
		}
		player_entry += 4u;
	} while ((int32_t)player_entry < 0x1BC988);
	MissionRequiredDone = 1u;
	i = 0u;
	do
	{
		objective = ObjectiveGetEntry(i);
		if (objective != ebx)
		{
			required = Objective_required(objective);
			if (required == ebx)
			{
				if ((uint32_t)Objective_result(objective) == ebx)
					MissionOptionalDone = ebx;
			}
			else if ((uint32_t)Objective_result(objective) != ebx)
			{
				if (required == ebx)
				{
					if ((uint32_t)Objective_result(objective) == ebx)
						MissionOptionalDone = ebx;
				}
			}
			else
				MissionRequiredDone = ebx;
		}
		i++;
	} while ((int32_t)i < 0x20);
	if ((uint32_t)MissionPlayerAlive == ebx || (uint32_t)MissionRequiredDone == ebx)
		MissionCompleted = ebx;
	return objective;
}

/* Run each frame from the HUD's draws: when the mission end timer's time has passed it either pauses
   with the end screen (a failure to check for, and a player dead or a required objective with no result:
   MissionEndScreenUp) or ends the session (the loop's stop flag) and unpauses the mission's objects.
   With two players it acts only when called for the second player's draw. */
void MissionEndTimerUpdate(uint32_t view, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t alive = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle = 0;

	*p_eax = MissionEndTimerOn;
	esi = 0u;
	if (*p_eax == 0u)
	{
		MissionEnding = esi;
		MissionEndScreenUp = esi;
	}
	if (PlayerCount >= 2)
	{
		if (*p_eax != esi)
		{
			*p_eax = MissionEndTime;
			if (*p_eax < vcGameTime)
			{
				*p_eax = Players(1);
				if (*p_eax == esi || MEM32(view + 8u) == *p_eax)
				{
					MissionEnding = esi;
					GameLoopExit = 1u;
					GameObjectPauseFamily(7u, esi, p_eax, p_edx);
					MissionEndTimerOn = esi;
				}
			}
		}
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, p_edx);
	else
		player = GameObjectLastObject;
	PlayerViewResetFromSniper(player, &ignored_2, p_edx);
	*p_eax = MissionEndTimerOn;
	if (*p_eax == esi)
	{
		return;
	}
	*p_eax = MissionEndTime;
	if (vcGameTime <= *p_eax)
	{
		return;
	}
	if ((uint32_t)MissionEndChecksFailure == esi || (uint32_t)MissionEndScreenUp != esi)
	{
		*p_eax = GameIsPaused();
		if (*p_eax != 0u)
		{
			return;
		}
		MissionEnding = esi;
		GameLoopExit = 1u;
		GameObjectPauseFamily(7u, esi, p_eax, p_edx);
		MissionEndScreenUp = esi;
		MissionEndTimerOn = esi;
		return;
	}
	ObjectHandleIsAlive(Players(0), &alive, &ignored, p_edx);
	if (alive != 0u && (uint32_t)MissionRequiredDone != esi)
	{
		*p_eax = GameIsPaused();
		if (*p_eax != 0u)
		{
			return;
		}
		MissionEnding = esi;
		GameLoopExit = 1u;
		GameObjectPauseFamily(7u, esi, p_eax, p_edx);
		MissionEndScreenUp = esi;
		MissionEndTimerOn = esi;
		return;
	}
	MissionEndScreenUp = 1u;
	GameObjectPauseFamily(7u, esi, &ignored_2, &ignored_3);
	GameSetPaused(1u, PlayerPorts(0), 1u, p_eax, p_edx);
}

typedef volatile struct
{
	uint32_t at_0;
} MissionEndStart_Locals;

/* Begins the end of a mission once: resets the players' views, sends each player's object message 1000,
   refreshes the mission flags (MissionStatusFlagsRefresh), starts the countdown (MissionEndTimerStart)
   and pauses the mission's objects (family 7). Called by the complete objective action, by
   GameSessionCheckEnd when the match is over and when a demo ends. */
void MissionEndStart(uint32_t check_failure, uint32_t delay_ms, uint32_t *p_eax, uint32_t *p_ecx)
{
	MissionEndStart_Locals *local = NULL;
	uint32_t entity_handle = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle = 0, player_handle_2 = 0;
	uint32_t delay_ms_2 = 0, check_failure_2 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (MissionEndStart_Locals *)XBOX_PTR(frame);
	check_failure_2 = check_failure;
	delay_ms_2 = delay_ms;
	local->at_0 = *p_ecx;
	*p_eax = MissionEnding;
	if (*p_eax != 0u)
	{
		MissionEndUnused = 0u;
		*p_ecx = local->at_0;
		g_esp = g_esp + 4u;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	PlayerViewResetFromSniper(player, &ignored_3, &ignored_2);
	player_handle_2 = Players(0);
	local->at_0 = 0u;
	if (player_handle_2 == 0u)
		entity_handle = 0u;
	else if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		player_handle_2 = Players(0);
		entity_handle = Player_entity_handle(player);
	}
	else
		entity_handle = Player_entity_handle(GameObjectLastObject);
	GameObjectSendMessage(0x3E8u, entity_handle, player_handle_2, frame, 4u, 0u, &ignored_3, &ignored, &ignored_2);
	player_handle = Players(1);
	if (player_handle == 0u)
	{
		MissionStatusFlagsRefresh();
		MissionEndTimerStart(check_failure_2, delay_ms_2);
		GameObjectPauseFamily(7u, 1u, p_eax, &ignored_2);
		MissionEndUnused = 0u;
		*p_ecx = local->at_0;
		g_esp = g_esp + 4u;
		return;
	}
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	else
		player = GameObjectLastObject;
	PlayerViewResetFromSniper(player, &ignored_3, &ignored_2);
	player_handle_2 = Players(1);
	if (player_handle_2 == 0u)
		entity_handle = 0u;
	else if (player_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
		player_handle_2 = Players(1);
		entity_handle = Player_entity_handle(player);
	}
	else
		entity_handle = Player_entity_handle(GameObjectLastObject);
	GameObjectSendMessage(0x3E8u, entity_handle, player_handle_2, frame, 4u, 0u, &ignored_3, &ignored, &ignored_2);
	MissionStatusFlagsRefresh();
	MissionEndTimerStart(check_failure_2, delay_ms_2);
	GameObjectPauseFamily(7u, 1u, p_eax, &ignored_2);
	MissionEndUnused = 0u;
	*p_ecx = local->at_0;
	g_esp = g_esp + 4u;
}

/* Draws a line of the level's MissionFailedVoiceSet: from the dead_lines when Players(0) is not alive,
   else from the alive_lines; 0 with no set or an empty list. */
void MissionFailedVoicePickLine(uint32_t *p_voice_line, uint32_t *p_edx)
{
	uint32_t alive = 0, eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, mission_failed_voice_list_index = 0, random_number = 0;

	mission_failed_voice_list_index = MissionFailedVoiceSet;
	edi = 0u;
	esi = 0u;
	if ((int32_t)mission_failed_voice_list_index < 0)
	{
		eax = 0u;
		*p_voice_line = eax;
		return;
	}
	eax = MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists(mission_failed_voice_list_index));
	if (eax != 0u && MEM32(eax) != 0u)
	{
		do
		{
			*p_edx = MEM32(eax + 4u);
			edi++;
			eax += 4u;
		} while (*p_edx != 0u);
	}
	eax = MissionFailedVoiceRow_alive_lines(MissionFailedVoiceLists(mission_failed_voice_list_index));
	if (eax != 0u)
	{
		esi = 0u;
		if (MEM32(eax) != 0u)
		{
			do
			{
				ecx = MEM32(eax + 4u);
				esi++;
				eax += 4u;
			} while (ecx != 0u);
		}
	}
	ObjectHandleIsAlive(Players(0), &alive, &ignored, p_edx);
	if (alive != 0u)
	{
		if ((int32_t)esi <= 0)
		{
			eax = 0u;
			*p_voice_line = eax;
			return;
		}
		random_number = vcRandom();
		*p_edx = x86_urem64(0u, random_number, esi);
		eax = MEM32(MissionFailedVoiceRow_alive_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
		*p_voice_line = eax;
		return;
	}
	if ((int32_t)edi <= 0)
	{
		eax = 0u;
		*p_voice_line = eax;
		return;
	}
	random_number = vcRandom();
	*p_edx = x86_urem64(0u, random_number, edi);
	eax = MEM32(MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
	*p_voice_line = eax;
}

/* Once a frame: opens the failure line once nothing is being said (MissionFailedVoiceState 0), plays it
   when loaded (1) and marks it over (-1) when it has played (2). */
uint32_t MissionFailedVoiceUpdate(uint32_t ecx, uint32_t edx, uint32_t ebp, uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, loaded = 0, object = 0, object_handle_2 = 0, playing = 0, voice_line = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ecx, &edx);
		esi = object;
	}
	else
		esi = GameObjectLastObject;
	if (esi == 0u)
		return ebp;
	eax = MissionFailedVoiceState;
	if (eax == 0xFFFFFFFFu)
		return ebp;
	if (eax == 0u)
	{
		playing = SpeechIsPlaying();
		if (playing == 0u)
		{
			MissionFailedVoicePickLine(&voice_line, &edx);
			if (voice_line == 0u)
				return ebp;
			SpeechOpen(edx, voice_line, &ignored, &ignored_2, &ebp, &esi);
			MissionFailedVoiceState = 1u;
			return ebp;
		}
		eax = MissionFailedVoiceState;
	}
	if (eax != 1u)
	{
		if (eax != 2u)
			return ebp;
		playing = SpeechIsPlaying();
		if (playing != 0u)
			return ebp;
		MissionFailedVoiceState = 0xFFFFFFFFu;
		return ebp;
	}
	SpeechIsLoaded(&loaded, &ecx);
	if (loaded == 0u)
		return ebp;
	SpeechPlay(&ignored, &ignored_2);
	MissionFailedVoiceState = 2u;
	return ebp;
}

/* Zeroes the 0xC0 dwords of the objective table at 0x1E6500 and the six dwords at 0x1E6800 through
   0x1E6814, returning 1. */
uint32_t ObjectiveListReset(void)
{
	x86_rep_stos32(Objectives_VA, 0u, 0xC0u);
	ObjectiveCount = 0u;
	ObjectiveTargetOn = 0u;
	ObjectiveTargetPosition(0) = 0.0f;
	ObjectiveTargetPosition(1) = 0.0f;
	ObjectiveTargetPosition(2) = 0.0f;
	ObjectiveTargetObject = 0u;
	return 1u;
}

/* Returns the address of objective entry objective_index in the table at 0x1E6500 (24 bytes per entry). */
uint32_t ObjectiveGetEntry(uint32_t objective_index)
{
	return objective_index * 3u * 8u + Objectives_VA;
}

/* Stores an objective in the table at 0x1E6500 for index objective_index (active flag, text_number at
   +4, arg2 at +8, required at +0x14), increments the count at 0x1E6800 if the entry was inactive, and
   calls MissionMessageShow(text_number, 0x1770, 0, arg5, arg6) when show_message is set. */
void ObjectiveEntrySet(uint32_t objective_index, uint32_t text_number, uint32_t detail_text, uint32_t show_message, uint32_t required, uint32_t sound, uint32_t sound_name)
{
	uint32_t ecx = 0, edx = 0, objective = 0, text_number_2 = 0;

	objective = objective_index * 3u;
	ecx = MEM32(objective * 8u + Objectives_VA);
	objective = objective * 8u + Objectives_VA;
	edx = 0u;
	if (ecx == 0u)
		ObjectiveCount = ObjectiveCount + 1u;
	text_number_2 = text_number;
	MEM32(objective + 8u) = detail_text;
	MEM32(objective + 0x14u) = required;
	MEM32(objective) = 1u;
	MEM32(objective + 4u) = text_number_2;
	MEM32(objective + 0xCu) = edx;
	MEM32(objective + 0x10u) = edx;
	if (show_message != edx)
		MissionMessageShow(text_number_2, 0x1770u, edx, sound, sound_name);
}

/* If the objective entry objective_index's +0xC field is zero, stores result there, sets +0x10 to 1 and
   reports 1 through *p_eax; otherwise reports 0. */
void ObjectiveEntrySetOnce(uint32_t objective_index, uint32_t result, uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t objective = 0;

	objective = objective_index * 3u;
	*p_ecx = MEM32(objective * 8u + Objective_has_result_VA(Objectives_VA));
	objective = objective * 8u + Objectives_VA;
	if (*p_ecx == 0u)
	{
		*p_ecx = result;
		MEM32(objective + 0x10u) = *p_ecx;
		MEM32(objective + 0xCu) = 1u;
		*p_eax = 1u;
		return;
	}
	*p_eax = 0u;
}

/* Stores the objective id objective_index at 0x1E6804, the three-dword vector at target_position into
   0x1E6808 through 0x1E6810, and the target target_id at 0x1E6814. */
void ObjectiveSetTargetPosition(uint32_t objective_index, uint32_t target_position, uint32_t target_id)
{
	uint32_t vector3 = 0;

	ObjectiveTargetOn = objective_index;
	vector3 = target_position;
	ObjectiveTargetPosition(0) = Vector3_x(vector3);
	ObjectiveTargetPosition(1) = Vector3_y(vector3);
	ObjectiveTargetPosition(2) = Vector3_z(vector3);
	ObjectiveTargetObject = target_id;
}

typedef volatile struct
{
	uint8_t gap_0[36];
	uint32_t at_24[3];
} ObjectiveGetTargetPosition_Locals;

/* Fills the output vector at p_ebx with the current objective's position from 0x1E6808, then, when the
   target at 0x1E6814 resolves through GameObjectFromHandle (or PlayerStandInEntityNodeGetObject and
   GameObjectSendMessage 0xF003), copies that object's position instead, and returns the objective id
   from 0x1E6804 through *p_eax. */
uint32_t ObjectiveGetTargetPosition(uint32_t position, uint32_t target_handle)
{
	ObjectiveGetTargetPosition_Locals *local = NULL;
	uint32_t answered = 0, carried_object = 0, carried_object_2 = 0, eax = 0, ecx = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, position_2 = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (ObjectiveGetTargetPosition_Locals *)XBOX_PTR(frame);
	position_2 = position;
	MEMF(position_2) = (float)(double)ObjectiveTargetPosition(0);
	MEMF(position_2 + 4u) = ObjectiveTargetPosition(1);
	MEMF(position_2 + 8u) = ObjectiveTargetPosition(2);
	node_handle = ObjectiveTargetObject;
	MEM32(target_handle) = node_handle;
	if (node_handle == 0u)
	{
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	if (node_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		node_handle = ObjectiveTargetObject;
	}
	else
		node = GameObjectLastObject;
	if (node == 0u)
	{
		g_esp = g_esp + 0x30u;
		return 0u;
	}
	if ((node_handle & 0x3F800u) != 0x800u)
	{
		if (node_handle != GameObjectLastHandle)
			GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		else
			node = GameObjectLastObject;
		if (node != 0u)
		{
			MEMF(position_2) = Node_position(node)[0];
			MEMF(position_2 + 4u) = Node_position(node)[1];
			MEMF(position_2 + 8u) = Node_position(node)[2];
		}
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
	node_handle = ObjectiveTargetObject;
	if (carried_object == 0u)
	{
		if (node_handle != GameObjectLastHandle)
			GameObjectFromHandle(node_handle, &node, &ignored, &ignored_2);
		else
			node = GameObjectLastObject;
		if (node != 0u)
		{
			MEMF(position_2) = Node_position(node)[0];
			MEMF(position_2 + 4u) = Node_position(node)[1];
			MEMF(position_2 + 8u) = Node_position(node)[2];
		}
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
	carried_object_2 = carried_object;
	if (carried_object_2 != GameObjectLastHandle)
		GameObjectFromHandle(carried_object_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x30u;
		return 0u;
	}
	x86_rep_stos32(frame, 0u, 0xCu);
	GameObjectSendMessage(0xF003u, 0u, carried_object_2, frame, 0x30u, 0u, &answered, &ignored, &ignored_2);
	if (answered == 0u)
	{
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	ecx = local->at_24[1];
	edx = local->at_24[2];
	MEM32(position_2) = local->at_24[0];
	eax = ObjectiveTargetOn;
	MEM32(position_2 + 4u) = ecx;
	MEM32(position_2 + 8u) = edx;
	g_esp = g_esp + 0x30u;
	return eax;
}

/* Moves the mission-select cursor to a neighbouring menu item chosen from the row table at 0x1B1900
   indexed by the group at esi+0x124 and the direction flags arg2-arg5, skips items whose LevelIsOpen is
   false unless the group is 7, sums MissionMenuItemIsSelected over the entry, sets the visibility of the
   object at esi+0x138 with ScreenElementSetVisible, and refreshes the entry through
   MissionMenuElementStartPulse. */
uint32_t MissionMenuCursorMove(uint32_t arg0, uint32_t level_select, uint32_t left, uint32_t right, uint32_t up, uint32_t down)
{
	bool L_0A2732 = false, L_0A2757 = false;
	uint32_t chapter = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, index = 0, level_select_chapter_range_offset = 0, level_select_screen = 0, mission_menu_cursor_neighbour_index = 0, open = 0, right_2 = 0, selected = 0;
	uint32_t visible = 0, select_prompt = 0, saved_edi = 0, screen_handle = 0;

	screen_handle = arg0;
	level_select_screen = level_select;
	eax = x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen) * 0.5));
	if (right == 0u)
	{
		if (left == 0u)
		{
			if (up == 0u)
			{
				if (down == 0u)
					return eax;
				eax = eax << 4;
				ebx = MEM32(eax + LevelSelectCellNeighbours_down_VA(MissionMenuCursorNeighbours_VA));
			}
			else
			{
				eax = eax << 4;
				ebx = MEM32(eax + MissionMenuCursorNeighbours_VA);
			}
		}
		else
		{
			eax = eax << 4;
			ebx = MEM32(eax + LevelSelectCellNeighbours_left_VA(MissionMenuCursorNeighbours_VA));
		}
	}
	else
	{
		eax = eax << 4;
		ebx = MEM32(eax + LevelSelectCellNeighbours_right_VA(MissionMenuCursorNeighbours_VA));
	}
	if (ebx == 0xFFFFFFFFu)
		return eax;
	selected = MissionMenuItemIsSelected(LevelSelectScreen_cells(level_select_screen)[(int32_t)ebx]);
	edi = selected + ebx * 2u;
	level_select_chapter_range_offset = (uint32_t)LevelSelectScreen_chapter(level_select_screen) << 3;
	ebp = MEM32(level_select_chapter_range_offset + LevelSelectChapterRanges_VA) + edi;
	saved_edi = edi;
	if ((int32_t)edi < (int32_t)MEM32(level_select_chapter_range_offset + ChapterLevelRange_level_count_VA(LevelSelectChapterRanges_VA)))
	{
		open = LevelIsOpen(ebp);
		L_0A2757 = open != 0u;
	}
	if (!L_0A2757)
	{
		if ((uint32_t)LevelSelectScreen_chapter(level_select_screen) == 7u)
			L_0A2757 = true;
		else
		{
			mission_menu_cursor_neighbour_index = x87_ftol(x87_round((double)(int32_t)edi * 0.5));
			right_2 = right;
			if (right_2 == 0u)
			{
				if (left == 0u)
				{
					if (up == 0u)
					{
						if (down != 0u)
						{
							eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
							if (eax != edi)
								ebx = eax;
						}
					}
					else
					{
						ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
						if (ecx == edi)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
							ebx = ecx;
					}
				}
				else
				{
					ecx = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
					if (ecx == edi)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
							if (ecx == edi)
							{
								if (down != 0u)
								{
									eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
									if (eax != edi)
										ebx = eax;
								}
							}
							else
								ebx = ecx;
						}
					}
					else
						ebx = ecx;
				}
			}
			else
			{
				ecx = LevelSelectCellNeighbours_right(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
				if (ecx == edi)
				{
					if (left == 0u)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
							if (ecx == edi)
							{
								if (down != 0u)
								{
									eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
									if (eax != edi)
										ebx = eax;
								}
							}
							else
								ebx = ecx;
						}
					}
					else
					{
						ecx = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
						if (ecx == edi)
						{
							if (up == 0u)
							{
								if (down != 0u)
								{
									eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
									if (eax != edi)
										ebx = eax;
								}
							}
							else
							{
								ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (ecx == edi)
								{
									if (down != 0u)
									{
										eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
										if (eax != edi)
											ebx = eax;
									}
								}
								else
									ebx = ecx;
							}
						}
						else
							ebx = ecx;
					}
				}
				else
					ebx = ecx;
			}
			chapter = LevelSelectScreen_chapter(level_select_screen);
			edi = ebx * 2u;
			eax = ChapterLevelRange_first_level(LevelSelectChapterRanges(chapter)) + edi;
			if ((int32_t)edi < ChapterLevelRange_level_count(LevelSelectChapterRanges(chapter)))
			{
				open = LevelIsOpen(eax);
				L_0A2732 = open != 0u;
			}
			if (!L_0A2732)
			{
				if (right_2 == 0u)
				{
					if (left == 0u)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							eax = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(ebx));
							if (eax != edi)
								ebx = eax;
							else if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
					}
					else
					{
						eax = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(ebx));
						if (eax != edi)
							ebx = eax;
						else if (up == 0u)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							eax = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(ebx));
							if (eax != edi)
								ebx = eax;
							else if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
					}
				}
				else
				{
					eax = LevelSelectCellNeighbours_right(MissionMenuCursorNeighbours(ebx));
					if (eax != edi)
						ebx = eax;
					else if (left == 0u)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							eax = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(ebx));
							if (eax != edi)
								ebx = eax;
							else if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
					}
					else
					{
						eax = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(ebx));
						if (eax != edi)
							ebx = eax;
						else if (up == 0u)
						{
							if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							eax = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(ebx));
							if (eax != edi)
								ebx = eax;
							else if (down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(ebx));
								if (eax != edi)
									ebx = eax;
							}
						}
					}
				}
				eax = (uint32_t)LevelSelectScreen_chapter(level_select_screen) << 3;
				edi = ebx * 2u;
				ecx = MEM32(eax + LevelSelectChapterRanges_VA) + edi;
			}
			if (L_0A2732 || (int32_t)edi < (int32_t)MEM32(eax + ChapterLevelRange_level_count_VA(LevelSelectChapterRanges_VA)))
			{
				if (!L_0A2732)
				{
					eax = LevelIsOpen(ecx);
					if (eax == 0u)
						return eax;
				}
				selected = MissionMenuItemIsSelected(LevelSelectScreen_cells(level_select_screen)[(int32_t)ebx]);
				edi += selected;
				saved_edi = edi;
				ebp = ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen))) + edi;
				L_0A2757 = true;
			}
			if (!L_0A2757)
				return eax;
		}
	}
	if (L_0A2757)
	{
		if ((int32_t)edi <= -1 || edi == (uint32_t)LevelSelectScreen_selected(level_select_screen))
		{
			eax = MissionMenuElementStartPulse(Screen_rect(level_select_screen)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)saved_edi * -0.5))))]);
			return eax;
		}
		index = edi;
		MenuListSetSelectedIndex(level_select_screen, screen_handle, index);
		ebp &= ~1u;
		open = LevelIsOpen(ebp);
		if (open == 0u)
		{
			visible = 0u;
			select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
		}
		else
		{
			open = LevelIsOpen(ebp + 1u);
			if (open == 0u)
			{
				visible = 0u;
				select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
				ScreenElementSetVisible(select_prompt, visible, &ignored, &ignored_2);
				eax = MissionMenuElementStartPulse(Screen_rect(level_select_screen)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)saved_edi * -0.5))))]);
				return eax;
			}
			visible = 1u;
			select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
		}
		ScreenElementSetVisible(select_prompt, visible, &ignored, &ignored_2);
		eax = MissionMenuElementStartPulse(Screen_rect(level_select_screen)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)saved_edi * -0.5))))]);
		return eax;
	}
}

typedef volatile struct
{
	uint32_t at_0;
} MissionSelectMenuUpdate_Locals;

/* Handles mission-select input: confirms with vcPad_pressed_a/vcPad_pressed_start through LevelIsOpen
   and LevelSetCurrent, cancels on b/back, moves with the d-pad, toggles MissionMenuItemToggleSelected on
   x, and updates level visibility and selection. */
void MissionSelectMenuUpdate(uint32_t level_select_screen, uint32_t own_handle, uint32_t time)
{
	MissionSelectMenuUpdate_Locals *local = NULL;
	bool L_0A2A9D = false, L_0A2B94 = false, L_0A2C25 = false;
	uint32_t zero = 0;
	uint32_t chapter_switch = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_select_screen_2 = 0, object_handle = 0, open = 0, opened = 0, own_handle_2 = 0, port = 0, port_2 = 0, pressed = 0, selected = 0, start_port = 0, time_2 = 0, vc_pad_offset = 0;
	uint32_t port_3 = 0, stack_C = 0, stack = 0, stack_24 = 0, select_prompt = 0, time_3 = 0, own_handle_3 = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (MissionSelectMenuUpdate_Locals *)XBOX_PTR(frame);
	own_handle_3 = own_handle;
	time_3 = time;
	own_handle_2 = own_handle;
	level_select_screen_2 = level_select_screen;
	time_2 = time;
	local->at_0 = Screen_port(level_select_screen_2);
	DoNothing();
	if ((uint32_t)LevelSelectScreen_chapter(level_select_screen_2) == 7u)
		PadCountOpenPorts();
	chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen_2);
	if (chapter_switch != 0u)
		GameObjectSendMessage(0x32CBu, own_handle_2, chapter_switch, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
	port_2 = Screen_port(level_select_screen_2);
	port_3 = port_2;
	do
	{
		do
		{
			do
			{
				if (L_0A2A9D || L_0A2A9D || L_0A2A9D || (int32_t)port_2 < 0)
				{
					if (L_0A2A9D || L_0A2A9D || L_0A2A9D || vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || vcPad_pressed_a(vcPads(2)) != 0u || vcPad_pressed_start(vcPads(2)) != 0u || vcPad_pressed_a(vcPads(3)) != 0u || vcPad_pressed_start(vcPads(3)) != 0u)
					{
						edi = 1u;
						MenuConfirmSoundAsked = 1u;
						open = LevelIsOpen((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2));
						if (open == 0u)
						{
							g_esp = g_esp + 4u;
							return;
						}
						LevelSetCurrent((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2));
						ScreenSetActive(own_handle_2, 0u);
						ScreenSetActive(Screen_parent(level_select_screen_2), edi);
						pressed = AnyPadStartOrAPressed(frame);
						if (pressed == 0u)
						{
							eax = Screen_port(level_select_screen_2);
							if ((int32_t)eax >= 0)
							{
								eax = eax * 0x210u;
								if (MEM32(eax + vcPad_pressed_b_VA(vcPads_VA)) != 0u)
								{
									LevelSelectScreen_cancelled(level_select_screen_2) = edi;
									MenuCancelSoundAsked = edi;
									MenuPlayer1PadWatched = 0u;
									g_esp = g_esp + 4u;
									return;
								}
								zero = MEM32(eax + vcPad_pressed_back_VA(vcPads_VA)) == 0u;
								if (zero == 0u)
								{
									LevelSelectScreen_cancelled(level_select_screen_2) = edi;
									MenuCancelSoundAsked = edi;
									MenuPlayer1PadWatched = 0u;
								}
								g_esp = g_esp + 4u;
								return;
							}
							if (vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u)
							{
								LevelSelectScreen_cancelled(level_select_screen_2) = edi;
								MenuCancelSoundAsked = edi;
								MenuPlayer1PadWatched = 0u;
							}
							else
							{
								zero = vcPad_pressed_back(vcPads(3)) == 0u;
								if (zero == 0u)
								{
									LevelSelectScreen_cancelled(level_select_screen_2) = edi;
									MenuCancelSoundAsked = edi;
									MenuPlayer1PadWatched = 0u;
									g_esp = g_esp + 4u;
									return;
								}
							}
							g_esp = g_esp + 4u;
							return;
						}
						start_port = local->at_0;
						LevelSelectScreen_confirmed(level_select_screen_2) = edi;
						Screen_start_port(level_select_screen_2) = start_port;
						MenuPlayer1PadWatched = edi;
						PlayerPorts(0) = start_port;
						g_esp = g_esp + 4u;
						return;
					}
					L_0A2B94 = true;
				}
				else
				{
					vc_pad_offset = port_2 * 0x210u;
					L_0A2A9D = MEM32(vc_pad_offset + vcPad_pressed_a_VA(vcPads_VA)) != 0u || MEM32(vc_pad_offset + vcPad_pressed_start_VA(vcPads_VA)) != 0u;
					if (!L_0A2A9D)
						L_0A2B94 = true;
				}
			} while (L_0A2A9D);
			if (L_0A2B94)
			{
				L_0A2B94 = false;
				if ((int32_t)port_2 < 0)
				{
					L_0A2A9D = vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u || vcPad_pressed_back(vcPads(3)) != 0u;
					if (!L_0A2A9D)
						L_0A2C25 = true;
				}
				else
				{
					vc_pad_offset = port_2 * 0x210u;
					L_0A2A9D = MEM32(vc_pad_offset + vcPad_pressed_b_VA(vcPads_VA)) != 0u || MEM32(vc_pad_offset + vcPad_pressed_back_VA(vcPads_VA)) != 0u;
					if (!L_0A2A9D)
						L_0A2C25 = true;
				}
				if (!L_0A2A9D)
				{
					if (!L_0A2A9D)
					{
						if (L_0A2C25)
						{
							if (time_2 <= LevelSelectScreen_step_time(level_select_screen_2))
							{
								g_esp = g_esp + 4u;
								return;
							}
							LevelSelectScreen_step_time(level_select_screen_2) = time_2 + 0x18u;
							edi = vcPad_pressed_left_y(vcPads(3));
							ebx = vcPad_pressed_left_y(vcPads(2));
							edx = vcPad_pressed_left_y(vcPads(1));
							ecx = vcPad_pressed_left_y(vcPads(0));
							if ((int32_t)port_2 < 0)
							{
								if (vcPad_pressed_up(vcPads(0)) != 0u || (ecx != 0u && (double)vcPad_left_y(vcPads(0)) > 0.0f) || vcPad_pressed_up(vcPads(1)) != 0u || (edx != 0u && (double)vcPad_left_y(vcPads(1)) > 0.0f) || vcPad_pressed_up(vcPads(2)) != 0u || (ebx != 0u && (double)vcPad_left_y(vcPads(2)) > 0.0f) || vcPad_pressed_up(vcPads(3)) != 0u)
									stack_C = 1u;
								else if (edi == 0u)
									stack_C = 0u;
								else
								{
									f0 = (double)vcPad_left_y(vcPads(3));
									if (f0 > 0.0f)
										stack_C = 1u;
									else
										stack_C = 0u;
								}
							}
							else
							{
								vc_pad_offset = port_2 * 0x210u;
								if (MEM32(vc_pad_offset + vcPad_pressed_up_VA(vcPads_VA)) != 0u)
									stack_C = 1u;
								else if (MEM32(vc_pad_offset + vcPad_pressed_left_y_VA(vcPads_VA)) == 0u)
									stack_C = 0u;
								else
								{
									f0 = FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA));
									if (f0 > 0.0f)
										stack_C = 1u;
									else
										stack_C = 0u;
								}
							}
							if ((int32_t)port_2 < 0)
							{
								if (vcPad_pressed_down(vcPads(0)) != 0u || (ecx != 0u && (double)vcPad_left_y(vcPads(0)) < 0.0f) || vcPad_pressed_down(vcPads(1)) != 0u || (edx != 0u && (double)vcPad_left_y(vcPads(1)) < 0.0f) || vcPad_pressed_down(vcPads(2)) != 0u || (ebx != 0u && (double)vcPad_left_y(vcPads(2)) < 0.0f) || vcPad_pressed_down(vcPads(3)) != 0u)
									stack = 1u;
								else if (edi == 0u)
									stack = 0u;
								else
								{
									f0 = (double)vcPad_left_y(vcPads(3));
									if (f0 < 0.0f)
										stack = 1u;
									else
										stack = 0u;
								}
							}
							else
							{
								vc_pad_offset = port_2 * 0x210u;
								if (MEM32(vc_pad_offset + vcPad_pressed_down_VA(vcPads_VA)) != 0u)
									stack = 1u;
								else if (MEM32(vc_pad_offset + vcPad_pressed_left_y_VA(vcPads_VA)) == 0u)
									stack = 0u;
								else
								{
									f0 = FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA));
									if (f0 < 0.0f)
										stack = 1u;
									else
										stack = 0u;
								}
							}
							edi = vcPad_pressed_left_x(vcPads(3));
							ebx = vcPad_pressed_left_x(vcPads(2));
							edx = vcPad_pressed_left_x(vcPads(1));
							ecx = vcPad_pressed_left_x(vcPads(0));
							if ((int32_t)port_2 < 0)
							{
								if (vcPad_pressed_right(vcPads(0)) != 0u || (ecx != 0u && (double)vcPad_left_x(vcPads(0)) > 0.0f) || vcPad_pressed_right(vcPads(1)) != 0u || (edx != 0u && (double)vcPad_left_x(vcPads(1)) > 0.0f) || vcPad_pressed_right(vcPads(2)) != 0u || (ebx != 0u && (double)vcPad_left_x(vcPads(2)) > 0.0f) || vcPad_pressed_right(vcPads(3)) != 0u)
									ebp = 1u;
								else if (edi == 0u)
									ebp = 0u;
								else
								{
									f0 = (double)vcPad_left_x(vcPads(3));
									if (f0 > 0.0f)
										ebp = 1u;
									else
										ebp = 0u;
								}
							}
							else
							{
								vc_pad_offset = port_2 * 0x210u;
								if (MEM32(vc_pad_offset + vcPad_pressed_right_VA(vcPads_VA)) != 0u)
									ebp = 1u;
								else if (MEM32(vc_pad_offset + vcPad_pressed_left_x_VA(vcPads_VA)) == 0u)
									ebp = 0u;
								else
								{
									f0 = FLOAT_AT(vc_pad_offset + vcPads_VA);
									if (f0 > 0.0f)
										ebp = 1u;
									else
										ebp = 0u;
								}
							}
							eax = port_3;
							if ((int32_t)eax < 0)
							{
								if (vcPad_pressed_left(vcPads(0)) != 0u || (ecx != 0u && (double)vcPad_left_x(vcPads(0)) < 0.0f) || vcPad_pressed_left(vcPads(1)) != 0u || (edx != 0u && (double)vcPad_left_x(vcPads(1)) < 0.0f) || vcPad_pressed_left(vcPads(2)) != 0u || (ebx != 0u && (double)vcPad_left_x(vcPads(2)) < 0.0f) || vcPad_pressed_left(vcPads(3)) != 0u)
									ebx = 1u;
								else if (edi == 0u)
									ebx = 0u;
								else
								{
									f0 = (double)vcPad_left_x(vcPads(3));
									if (f0 < 0.0f)
										ebx = 1u;
									else
										ebx = 0u;
								}
							}
							else
							{
								eax = eax * 0x210u;
								if (MEM32(eax + vcPad_pressed_left_VA(vcPads_VA)) != 0u)
									ebx = 1u;
								else if (MEM32(eax + vcPad_pressed_left_x_VA(vcPads_VA)) == 0u)
									ebx = 0u;
								else
								{
									f0 = FLOAT_AT(eax + vcPads_VA);
									if (f0 < 0.0f)
										ebx = 1u;
									else
										ebx = 0u;
								}
							}
							eax = stack_C;
							if (eax != 0u || stack != 0u || ebp != 0u || ebx != 0u)
								LevelSelectScreen_hold_time(level_select_screen_2) = time_3 + 0x1EFu;
							if (time_3 <= LevelSelectScreen_hold_time(level_select_screen_2))
							{
								if (eax != 0u || stack != 0u)
									MenuCursorSoundAsked = 1u;
								else if (ebx != 0u || ebp != 0u)
									MenuCursorSoundAsked = 1u;
							}
							else if (eax != 0u || stack != 0u)
								MenuCursorSoundAsked = 1u;
							else if (ebp != 0u)
							{
								if (ebx != 0u || ebp != 0u)
									MenuCursorSoundAsked = 1u;
							}
							else if (ebx != 0u)
								MenuCursorSoundAsked = 1u;
							else
							{
								eax = port_3;
								if ((int32_t)eax < 0)
								{
									if (vcPadReading_up(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_y(vcPads(0)) > 0.0f || vcPadReading_up(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_y(vcPads(1)) > 0.0f || vcPadReading_up(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_y(vcPads(2)) > 0.0f || vcPadReading_up(vcPad_read_before_VA(vcPads(3))) != 0u)
										stack_C = 1u;
									else
									{
										f0 = (double)vcPad_left_y(vcPads(3));
										stack_C = 0u;
										if (f0 > 0.0f)
											stack_C = 1u;
									}
								}
								else
								{
									eax = eax * 0x210u;
									if (MEM8(eax + vcPadReading_up_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										stack_C = 1u;
									else
									{
										f0 = FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA));
										stack_C = 0u;
										if (f0 > 0.0f)
											stack_C = 1u;
									}
								}
								ecx = port_3;
								ebx = 0u;
								if ((int32_t)ecx < 0)
								{
									if (vcPadReading_down(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_y(vcPads(0)) < 0.0f || vcPadReading_down(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_y(vcPads(1)) < 0.0f || vcPadReading_down(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_y(vcPads(2)) < 0.0f || vcPadReading_down(vcPad_read_before_VA(vcPads(3))) != 0u)
										stack = 1u;
									else
									{
										f0 = (double)vcPad_left_y(vcPads(3));
										stack = ebx;
										if (f0 < 0.0f)
											stack = 1u;
									}
								}
								else
								{
									vc_pad_offset = ecx * 0x210u;
									if (MEM8(vc_pad_offset + vcPadReading_down_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										stack = 1u;
									else
									{
										f0 = FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA));
										stack = ebx;
										if (f0 < 0.0f)
											stack = 1u;
									}
								}
								if ((int32_t)ecx < (int32_t)ebx)
								{
									if (vcPadReading_right(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_x(vcPads(0)) > 0.0f || vcPadReading_right(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_x(vcPads(1)) > 0.0f || vcPadReading_right(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_x(vcPads(2)) > 0.0f || vcPadReading_right(vcPad_read_before_VA(vcPads(3))) != 0u)
										ebp = 1u;
									else
									{
										f0 = (double)vcPad_left_x(vcPads(3));
										if (f0 > 0.0f)
											ebp = 1u;
										else
											ebp = 0u;
									}
								}
								else
								{
									vc_pad_offset = ecx * 0x210u;
									if (MEM8(vc_pad_offset + vcPadReading_right_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										ebp = 1u;
									else
									{
										f0 = FLOAT_AT(vc_pad_offset + vcPads_VA);
										if (f0 > 0.0f)
											ebp = 1u;
										else
											ebp = 0u;
									}
								}
								if ((int32_t)ecx < (int32_t)ebx)
								{
									if (vcPadReading_left(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_x(vcPads(0)) < 0.0f || vcPadReading_left(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_x(vcPads(1)) < 0.0f || vcPadReading_left(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_x(vcPads(2)) < 0.0f || vcPadReading_left(vcPad_read_before_VA(vcPads(3))) != 0u)
										ebx = 1u;
									else
									{
										f0 = (double)vcPad_left_x(vcPads(3));
										if (f0 < 0.0f)
											ebx = 1u;
									}
								}
								else
								{
									vc_pad_offset = ecx * 0x210u;
									if (MEM8(vc_pad_offset + vcPadReading_left_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										ebx = 1u;
									else
									{
										f0 = FLOAT_AT(vc_pad_offset + vcPads_VA);
										if (f0 < 0.0f)
											ebx = 1u;
									}
								}
								LevelSelectScreen_hold_time(level_select_screen_2) = time_3 + 0x1EFu;
								eax = stack_C;
								if (eax != 0u || stack != 0u)
									MenuCursorSoundAsked = 1u;
								else if (ebx != 0u || ebp != 0u)
									MenuCursorSoundAsked = 1u;
							}
							chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen_2);
							if (chapter_switch != 0u)
							{
								pressed = ChapterSwitchScreenGetRightTrigger(chapter_switch);
								stack_24 = pressed;
								opened = ScreenGetOpenedFlag(LevelSelectScreen_chapter_switch(level_select_screen_2));
								LevelCycleUntilOpen(own_handle_3, level_select_screen_2, opened, stack_24);
							}
							MissionMenuCursorMove(own_handle_3, level_select_screen_2, ebx, ebp, stack_C, stack);
							ebx = ((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2)) & ~1u;
							open = LevelIsOpen(ebx);
							if (open == 0u)
							{
								stack_24 = 0u;
								select_prompt = LevelSelectScreen_select_prompt(level_select_screen_2);
							}
							else
							{
								open = LevelIsOpen(ebx + 1u);
								if (open == 0u)
								{
									stack_24 = 0u;
									select_prompt = LevelSelectScreen_select_prompt(level_select_screen_2);
								}
								else
								{
									stack_24 = 1u;
									select_prompt = LevelSelectScreen_select_prompt(level_select_screen_2);
								}
							}
							ScreenElementSetVisible(select_prompt, stack_24, &ignored, &ignored_3);
							port = Screen_port(level_select_screen_2);
							if ((int32_t)port < 0)
							{
								if (vcPad_pressed_x(vcPads(0)) != 0u || vcPad_pressed_x(vcPads(1)) != 0u || vcPad_pressed_x(vcPads(2)) != 0u)
								{
									MissionMenuItemToggleSelected(Screen_rect(level_select_screen_2)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5))))]);
									selected = MissionMenuItemIsSelected(Screen_rect(level_select_screen_2)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5))))]);
									MenuListSetSelectedIndex(level_select_screen_2, own_handle_3, selected - (x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5)) << 1));
									stack_24 = Screen_camera(level_select_screen_2);
									object_handle = vcObjectListGetNext(LevelSelectScreenToggleSounds_VA);
									vcSoundPlayAtPoint(object_handle, stack_24);
									g_esp = g_esp + 4u;
									return;
								}
								ecx = vcPad_pressed_x(vcPads(3));
							}
							else
								ecx = vcPad_pressed_x(vcPads(port));
							if (ecx == 0u)
							{
								if ((int32_t)port < 0)
								{
									if (vcPad_pressed_y(vcPads(0)) != 0u || vcPad_pressed_y(vcPads(1)) != 0u || vcPad_pressed_y(vcPads(2)) != 0u)
									{
										if (LevelSelectScreen_awards_prompt(level_select_screen_2) == 0u)
										{
											g_esp = g_esp + 4u;
											return;
										}
										MenuCursorSoundAsked = 1u;
										LevelSetCurrent((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2));
										LevelSelectScreen_awards_asked(level_select_screen_2) = 1u;
										g_esp = g_esp + 4u;
										return;
									}
									eax = vcPad_pressed_y(vcPads(3));
								}
								else
									eax = vcPad_pressed_y(vcPads(port));
								if (eax == 0u)
								{
									g_esp = g_esp + 4u;
									return;
								}
								if (LevelSelectScreen_awards_prompt(level_select_screen_2) == 0u)
								{
									g_esp = g_esp + 4u;
									return;
								}
								MenuCursorSoundAsked = 1u;
								LevelSetCurrent((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2));
								LevelSelectScreen_awards_asked(level_select_screen_2) = 1u;
								g_esp = g_esp + 4u;
								return;
							}
							MissionMenuItemToggleSelected(Screen_rect(level_select_screen_2)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5))))]);
							selected = MissionMenuItemIsSelected(Screen_rect(level_select_screen_2)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5))))]);
							MenuListSetSelectedIndex(level_select_screen_2, own_handle_3, selected - (x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5)) << 1));
							stack_24 = Screen_camera(level_select_screen_2);
							object_handle = vcObjectListGetNext(LevelSelectScreenToggleSounds_VA);
							vcSoundPlayAtPoint(object_handle, stack_24);
							g_esp = g_esp + 4u;
							return;
						}
					}
				}
			}
		} while (L_0A2A9D);
	} while (L_0A2A9D);
}

/* Adds a text's number to the mission log, up to 31, and hands the list again to its MenuListScreen
   (MenuListScreenSetTexts). Hands back whether it did. */
uint32_t MissionLogAddText(uint32_t ebp, uint32_t text_number)
{
	uint8_t kind = 0;
	uint32_t count = 0, edx = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_log_screen = 0, mission_log_screen_handle = 0, text_number_2 = 0;

	g_esp = g_esp - 0x80u;
	frame = g_esp;
	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle == 0u)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	text_number_2 = text_number;
	if ((int32_t)text_number_2 < 0)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	if (mission_log_screen_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_log_screen_handle, &mission_log_screen, &ignored, &ignored_2);
	else
		mission_log_screen = GameObjectLastObject;
	count = MissionLogScreen_count(mission_log_screen);
	if ((int32_t)(count + 1u) >= 0x20)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	MissionLogScreen_texts(mission_log_screen)[(int32_t)count] = text_number_2;
	MissionLogScreen_count(mission_log_screen)++;
	i = 0u;
	edx = mission_log_screen + 0x124u;
	do
	{
		if (MissionLogScreen_count(mission_log_screen) <= (int32_t)i)
			MEM32(frame + i * 4u) = 0u;
		else
			MEM32(frame + i * 4u) = MEM32(edx);
		i++;
		edx += 4u;
	} while ((int32_t)i < 0x20);
	kind = 2u;
	MenuListScreenSetTexts(MissionLogScreen_list(mission_log_screen), frame, MissionLogScreen_count(mission_log_screen), kind, &ignored_3, &ebp);
	g_esp = g_esp + 0x80u;
	return ebp;
}

/* Sends the draw message (0x32CA) to the mission log, if there is one. */
void MissionLogDraw(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_log_screen_handle = 0;

	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle != 0u)
		GameObjectSendMessage(0x32CAu, mission_log_screen_handle, mission_log_screen_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
}

/* Places the mission log's list at a point, 520 x 280 (MenuListScreenSetBounds). */
void MissionLogPlace(uint32_t edi, uint32_t list_position, uint32_t placement)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_log_screen = 0, mission_log_screen_handle = 0, place = 0;
	uint32_t list_position_2 = 0;

	list_position_2 = list_position;
	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle == 0u)
		return;
	if (mission_log_screen_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_log_screen_handle, &mission_log_screen, &ignored, &ignored_2);
	else
		mission_log_screen = GameObjectLastObject;
	place = placement;
	MenuListScreenSetBounds(edi, MissionLogScreen_list(mission_log_screen), list_position_2, place, 0x208u, 0x118u, 0x10u, 2u);
}

/* Tells the mission log to read the pad (0x32CB), if there is one. */
void MissionLogReadPad(void)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_log_screen_handle = 0;

	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle != 0u)
		GameObjectSendMessage(0x32CBu, mission_log_screen_handle, mission_log_screen_handle, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3);
}

typedef volatile struct
{
	uint32_t at_0[5];
	uint32_t screen_handle;
	uint32_t at_18;
} MissionMenuScrollBarCreate_Locals;

/* Initializes a screen element with ScreenInitialize, sets scrollbar flags, creates a GameObject with
   GameObjectCreate, sets its size with TextLabelElementSetSize, and inserts it into a list with
   ScreenAddElement. */
void MissionMenuScrollBarCreate(uint32_t data, uint32_t time, uint32_t chapter_switch_screen, uint32_t screen_handle)
{
	MissionMenuScrollBarCreate_Locals *local = NULL;
	uint32_t bar_x_ptr = 0, eax = 0, ecx = 0, edi = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen_handle_2 = 0, scroll_label = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (MissionMenuScrollBarCreate_Locals *)XBOX_PTR(frame);
	screen_handle_2 = screen_handle;
	ScreenInitialize(time, screen_handle_2, data);
	x86_rep_stos32(frame, 0u, 7u);
	bar_x_ptr = chapter_switch_screen + 0x14Cu;
	ChapterSwitchScreen_scroll_left(chapter_switch_screen) = 0u;
	ChapterSwitchScreen_scroll_right(chapter_switch_screen) = 0u;
	ChapterSwitchScreen_left_trigger(chapter_switch_screen) = 0u;
	ChapterSwitchScreen_right_trigger(chapter_switch_screen) = 0u;
	ChapterSwitchScreen_step_time(chapter_switch_screen) = 0u;
	ChapterSwitchScreen_hold_time(chapter_switch_screen) = 0u;
	ChapterSwitchScreen_buttons_shown(chapter_switch_screen) = 1u;
	ChapterSwitchScreen_left_arrow(chapter_switch_screen) = 1u;
	ChapterSwitchScreen_right_arrow(chapter_switch_screen) = 1u;
	local->at_18 = 1u;
	local->at_0[4] = 0u;
	local->screen_handle = screen_handle_2;
	vcRectCopy(bar_x_ptr, chapter_switch_screen);
	vcRectCopy(frame, bar_x_ptr);
	ecx = local->at_0[1];
	eax = local->at_0[2];
	edi = local->at_0[3];
	local->at_0[0] = local->at_0[0] + 0x3Bu;
	local->at_0[1] = ecx + 2u;
	local->at_0[2] = eax - 0x83u;
	local->at_0[3] = edi + 0x10u;
	GameObjectCreate(0xCu, 1u, frame, 0x1Cu, &scroll_label, &ignored_3, &ignored_2);
	ChapterSwitchScreen_scroll_label(chapter_switch_screen) = scroll_label;
	if (scroll_label != 0u)
	{
		TextLabelElementSetSize(scroll_label, 0x41800000u);
		ScreenAddElement(screen_handle_2, ChapterSwitchScreen_scroll_label(chapter_switch_screen), &ignored, &ignored_3);
		ScreenElementSendSelect(screen_handle_2, ChapterSwitchScreen_scroll_label(chapter_switch_screen), &ignored, &ignored_3);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Draws the mission menu scrollbar arrows and track by calling QuadDrawClipped with various static
   rectangles, and calls ScreenDrawElements at the end. */
void MissionMenuScrollBarDraw(uint32_t chapter_switch_screen, uint32_t screen_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t saved_eax = 0, screen_handle_2 = 0;
	double ignored64 = 0;

	screen_handle_2 = screen_handle;
	StringTableGet();
	vcSprite_width(ChapterSwitchScreenHeaderLeftSprite_VA) = 162.0;
	vcSprite_width(ChapterSwitchScreenHeaderRightSprite_VA) = 162.15f;
	eax = ChapterSwitchScreen_bar_x(chapter_switch_screen) + 0x10u;
	saved_eax = eax;
	QuadDrawClipped(ChapterSwitchScreenHeaderLeftSprite_VA, float_to_bits((float)x87_round((double)(int32_t)eax - 1.15f)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
	QuadDrawClipped(ChapterSwitchScreenHeaderRightSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + (double)vcSprite_width(ChapterSwitchScreenHeaderLeftSprite_VA)) + 16.0) - 2.15f)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_left_arrow(chapter_switch_screen) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollLeftSprite_VA, float_to_bits((float)x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + 24.0) - 3.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_right_arrow(chapter_switch_screen) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollRightSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + 265.0) - 16.0) + 4.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
	ignored64 = vcTextSetSize(0x41800000u);
	ignored64 = vcTextSetSize(0x41600000u);
	if (ChapterSwitchScreen_buttons_shown(chapter_switch_screen) != 0u)
	{
		QuadDrawClipped(ChapterSwitchScreenButtonLeftSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + 24.0) - 3.0) + 21.0)), float_to_bits((float)x87_round((double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen) - 2.0)), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(ChapterSwitchScreenButtonRightSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + 322.0) - 16.0) - 18.0)), float_to_bits((float)x87_round((double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen) - 2.0)), &ignored, &ignored_2, &ignored_3);
	}
	if (ChapterSwitchScreen_scroll_left(chapter_switch_screen) != 0u && ChapterSwitchScreen_buttons_shown(chapter_switch_screen) != 0u && ChapterSwitchScreen_left_arrow(chapter_switch_screen) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollLeftActiveSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + 24.0) - 3.0) + 2.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_scroll_right(chapter_switch_screen) != 0u && ChapterSwitchScreen_buttons_shown(chapter_switch_screen) != 0u && ChapterSwitchScreen_right_arrow(chapter_switch_screen) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollRightActiveSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(chapter_switch_screen) + 265.0) - 16.0) + 4.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
	ScreenDrawElements(screen_handle_2, saved_eax);
}

/* It updates the scroll offsets at +0x78 and +0x7C of a mission menu item based on the item's flag at
   +0x18 and its current offsets at +0x70 and +0x74, setting them to 0, 6, or -6 to bring the item within
   the 220-pixel boundary. */
void MissionMenuItemUpdateScrollOffsets(uint32_t menu_item)
{
	uint8_t edx = 0;
	uint32_t ecx = 0, edx_2 = 0;

	edx = MEM8(ScreenElement_flags_VA(menu_item));
	ecx = 0u;
	MissionMenuElement_first_scroll_step(menu_item) = 0;
	MissionMenuElement_second_scroll_step(menu_item) = 0;
	if ((edx & 1u) == 0u)
	{
		ecx = 0xDCu;
		edx_2 = 6u;
		if (MissionMenuElement_first_scroll(menu_item) < 0xDC)
			MissionMenuElement_first_scroll_step(menu_item) = edx_2;
		if (MissionMenuElement_second_scroll(menu_item) < (int32_t)ecx)
			MissionMenuElement_second_scroll_step(menu_item) = edx_2;
		return;
	}
	if (MissionMenuElement_selected(menu_item) == ecx)
	{
		if ((int32_t)ecx < MissionMenuElement_first_scroll(menu_item))
			MissionMenuElement_first_scroll_step(menu_item) = -6;
		if (MissionMenuElement_second_scroll(menu_item) >= 0xDC)
			return;
		MissionMenuElement_second_scroll_step(menu_item) = 6;
		return;
	}
	if ((int32_t)ecx < MissionMenuElement_second_scroll(menu_item))
		MissionMenuElement_second_scroll_step(menu_item) = -6;
	if (MissionMenuElement_first_scroll(menu_item) >= 0xDC)
		return;
	MissionMenuElement_first_scroll_step(menu_item) = 6;
}

/* Advances the mission menu screen element: moves the scroll offsets at 0x70/0x74 by the velocities at
   0x78/0x7C clamped to 0xDC, and, while the element is active (0x38), steps the four offsets at
   0x44/0x4C/0x50/0x58 one unit toward ?6 with x87_round according to the pressed flag at 0x18 and the
   key-repeat state/timing at 0x68/0x6C. */
uint32_t MissionMenuScreenElementUpdate(uint32_t object, uint32_t time)
{
	uint8_t eax = 0;
	uint32_t eax_2 = 0, ebx = 0, edx = 0, first_scroll_step = 0, mission_menu_element = 0, time_2 = 0, time_3 = 0;
	uint32_t t1 = 0, t2 = 0;
	double first_offset_x = 0, first_offset_y = 0, second_offset_x = 0, second_offset_y = 0, t3 = 0, t4 = 0, t5 = 0;

	mission_menu_element = object;
	eax = MissionMenuElement_pulse(mission_menu_element);
	ebx = 0u;
	if (eax <= 0u)
	{
		if (eax == ebx)
		{
			time_2 = time;
			if (MissionMenuElement_pulse_time(mission_menu_element) + 0x3E8u < time_2)
			{
				MissionMenuElement_pulse_time(mission_menu_element) = time_2;
				MissionMenuElement_pulse(mission_menu_element) = 1u;
			}
		}
	}
	else
	{
		time_3 = time;
		if (MissionMenuElement_pulse_time(mission_menu_element) + 0x32u < time_3)
		{
			eax++;
			MissionMenuElement_pulse_time(mission_menu_element) = time_3;
			MissionMenuElement_pulse(mission_menu_element) = eax;
			if (eax > 6u)
			{
				MissionMenuElement_pulse(mission_menu_element) = ebx;
				MissionMenuElement_pulse_time(mission_menu_element) = time_3;
			}
		}
	}
	first_scroll_step = MissionMenuElement_first_scroll_step(mission_menu_element);
	edx = 0xDCu;
	if (first_scroll_step != ebx)
	{
		t1 = MissionMenuElement_first_scroll(mission_menu_element) + first_scroll_step;
		MissionMenuElement_first_scroll(mission_menu_element) = t1;
		if ((int32_t)t1 < 0)
		{
			MissionMenuElement_first_scroll(mission_menu_element) = ebx;
			MissionMenuElement_first_scroll_step(mission_menu_element) = ebx;
		}
		if ((int32_t)edx < MissionMenuElement_first_scroll(mission_menu_element))
		{
			MissionMenuElement_first_scroll(mission_menu_element) = edx;
			MissionMenuElement_first_scroll_step(mission_menu_element) = ebx;
		}
	}
	eax_2 = MissionMenuElement_second_scroll_step(mission_menu_element);
	if (eax_2 != ebx)
	{
		t2 = MissionMenuElement_second_scroll(mission_menu_element) + eax_2;
		MissionMenuElement_second_scroll(mission_menu_element) = t2;
		if ((int32_t)t2 < 0)
		{
			MissionMenuElement_second_scroll(mission_menu_element) = ebx;
			MissionMenuElement_second_scroll_step(mission_menu_element) = ebx;
		}
		if ((int32_t)edx < MissionMenuElement_second_scroll(mission_menu_element))
		{
			MissionMenuElement_second_scroll(mission_menu_element) = edx;
			MissionMenuElement_second_scroll_step(mission_menu_element) = ebx;
		}
	}
	if (MissionMenuElement_second_shown(mission_menu_element) == ebx)
		return eax_2;
	if ((MEM8(ScreenElement_flags_VA(mission_menu_element)) & 1u) == 0u)
	{
		first_offset_x = (double)MissionMenuElement_first_offset_x(mission_menu_element);
		MissionMenuElement_toggled(mission_menu_element) = ebx;
		if (first_offset_x < 0.0f)
			MissionMenuElement_first_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_x(mission_menu_element) + 1.0);
		if ((double)MissionMenuElement_first_offset_x(mission_menu_element) > 0.0f)
			MissionMenuElement_first_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_x(mission_menu_element) - 1.0);
		if ((double)MissionMenuElement_first_offset_y(mission_menu_element) < 0.0f)
			MissionMenuElement_first_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_y(mission_menu_element) + 1.0);
		if ((double)MissionMenuElement_first_offset_y(mission_menu_element) > 0.0f)
			MissionMenuElement_first_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_y(mission_menu_element) - 1.0);
		if ((double)MissionMenuElement_second_offset_x(mission_menu_element) > 0.0f)
			MissionMenuElement_second_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_x(mission_menu_element) - 1.0);
		if ((double)MissionMenuElement_second_offset_x(mission_menu_element) < 0.0f)
			MissionMenuElement_second_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_x(mission_menu_element) + 1.0);
		if ((double)MissionMenuElement_second_offset_y(mission_menu_element) > 0.0f)
			MissionMenuElement_second_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) - 1.0);
		second_offset_y = (double)MissionMenuElement_second_offset_y(mission_menu_element);
		t3 = 0.0f;
		eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t3, 0u);
		if (!(second_offset_y < t3))
			return eax_2;
		second_offset_y = x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) + 1.0);
		MissionMenuElement_second_offset_y(mission_menu_element) = (float)second_offset_y;
		return eax_2;
	}
	eax_2 = (eax_2 & ~0xFFu) | MissionMenuElement_toggled(mission_menu_element);
	if ((uint8_t)eax_2 != ebx)
	{
		if ((uint8_t)eax_2 != 1u)
			return eax_2;
		edx = 0x40800000u;
		eax_2 = 1u;
		if (MissionMenuElement_first_offset_x_BITS(mission_menu_element) != 0x40800000u)
		{
			eax_2 = 0u;
			MissionMenuElement_first_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_x(mission_menu_element) + 1.0);
		}
		if (MissionMenuElement_first_offset_y_BITS(mission_menu_element) != edx)
		{
			eax_2 = 0u;
			MissionMenuElement_first_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_y(mission_menu_element) + 1.0);
		}
		edx = 0xC0800000u;
		if (MissionMenuElement_second_offset_x_BITS(mission_menu_element) != 0xC0800000u)
		{
			eax_2 = 0u;
			MissionMenuElement_second_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_x(mission_menu_element) - 1.0);
		}
		if (MissionMenuElement_second_offset_y_BITS(mission_menu_element) != edx)
		{
			MissionMenuElement_second_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) - 1.0);
			return eax_2;
		}
		if (eax_2 != 1u)
			return eax_2;
		MissionMenuElement_toggled(mission_menu_element) = ebx;
		return eax_2;
	}
	if ((double)MissionMenuElement_first_offset_x(mission_menu_element) > -6.0)
	{
		first_offset_x = x87_round((double)MissionMenuElement_first_offset_x(mission_menu_element) - 1.0);
		MissionMenuElement_first_offset_x(mission_menu_element) = (float)first_offset_x;
		if (!(first_offset_x > -6.0))
			first_offset_x = -6.0;
		MissionMenuElement_first_offset_x(mission_menu_element) = (float)first_offset_x;
	}
	if ((double)MissionMenuElement_first_offset_y(mission_menu_element) > -6.0)
	{
		first_offset_y = x87_round((double)MissionMenuElement_first_offset_y(mission_menu_element) - 1.0);
		MissionMenuElement_first_offset_y(mission_menu_element) = (float)first_offset_y;
		if (!(first_offset_y > -6.0))
			first_offset_y = -6.0;
		MissionMenuElement_first_offset_y(mission_menu_element) = (float)first_offset_y;
	}
	if ((double)MissionMenuElement_second_offset_x(mission_menu_element) < 6.0)
	{
		second_offset_x = x87_round((double)MissionMenuElement_second_offset_x(mission_menu_element) + 1.0);
		MissionMenuElement_second_offset_x(mission_menu_element) = (float)second_offset_x;
		if (!(second_offset_x < 6.0))
			second_offset_x = 6.0;
		MissionMenuElement_second_offset_x(mission_menu_element) = (float)second_offset_x;
	}
	second_offset_y = (double)MissionMenuElement_second_offset_y(mission_menu_element);
	t4 = 6.0;
	eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t4, 0u);
	if (!(second_offset_y < t4))
		return eax_2;
	second_offset_y = x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) + 1.0);
	t5 = 6.0;
	MissionMenuElement_second_offset_y(mission_menu_element) = (float)second_offset_y;
	eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t5, 1u);
	if (!(second_offset_y < t5))
	{
		MissionMenuElement_second_offset_y(mission_menu_element) = (float)6.0;
		return eax_2;
	}
	MissionMenuElement_second_offset_y(mission_menu_element) = (float)second_offset_y;
	return eax_2;
}

/* Initializes a MissionMenuScreenElement by calling ScreenElementInitialize, zeroing its fields, storing
   the parent's +0x18 and the passed argument, and installing the 0xE6B40 vtable pointer. */
void MissionMenuScreenElementConstruct(uint32_t handle, uint32_t mission_menu_element, uint32_t data, uint32_t entry, uint32_t time)
{
	uint32_t ecx = 0;
	uint32_t time_2 = 0, entry_2 = 0;

	entry_2 = entry;
	time_2 = time;
	ScreenElementInitialize(handle, data, 0u);
	MissionMenuElement_toggled(mission_menu_element) = 0u;
	MissionMenuElement_second_mark(mission_menu_element) = 0u;
	MissionMenuElement_first_mark(mission_menu_element) = 0u;
	ecx = ScreenElementStart_own(data);
	MissionMenuElement_first_colour(mission_menu_element) = 0xFFFFFFFFu;
	MissionMenuElement_second_colour(mission_menu_element) = 0xFFFFFFFFu;
	MissionMenuElement_first_scroll(mission_menu_element) = 0xDC;
	MissionMenuElement_second_scroll(mission_menu_element) = 0xDC;
	MissionMenuElement_selected(mission_menu_element) = 0u;
	MissionMenuElement_second_shown(mission_menu_element) = 0u;
	MissionMenuElement_blank_quad(mission_menu_element) = 0u;
	MissionMenuElement_first_picture(mission_menu_element) = 0u;
	MissionMenuElement_first_offset_x(mission_menu_element) = 0.0f;
	MEM32(mission_menu_element + 0x48u) = 0u;
	MissionMenuElement_first_offset_y(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_x(mission_menu_element) = 0.0f;
	MEM32(mission_menu_element + 0x54u) = 0u;
	MissionMenuElement_second_offset_y(mission_menu_element) = 0.0f;
	MissionMenuElement_first_scroll_step(mission_menu_element) = 0;
	MissionMenuElement_second_scroll_step(mission_menu_element) = 0;
	MissionMenuElement_start_word(mission_menu_element) = ecx;
	MissionMenuElement_pulse(mission_menu_element) = 1u;
	MissionMenuElement_pulse_time(mission_menu_element) = time_2;
	MEM32(entry_2 + 8u) = MissionMenuScreenElementUpdate_VA;
}

/* Draws a MissionMenuScreenElement by calling QuadDrawClipped for its quads and UiElementSetColor for
   its draw state, using the element's position, size and color fields. */
uint32_t MissionMenuScreenElementDraw(uint32_t edx, uint32_t object, uint32_t edi)
{
	bool L_0E6F04 = false, L_0E713A = false, L_0E7144 = false, L_0E7148 = false, L_0E71C4 = false, L_0E7240 = false, L_0E74F0 = false;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi_2 = 0, first_picture = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, second_picture = 0, selected = 0;
	uint32_t stack_20 = 0, stack_2C = 0, saved_edi = 0;
	float stack = 0, stack_10 = 0, stack_14 = 0, stack_1C = 0, stack_24 = 0, stack_28 = 0;
	uint64_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	eax = ScreenElement_rect(object)[0];
	ecx = ScreenElement_rect(object)[1];
	saved_edi = edi;
	stack_1C = (float)x87_round((double)(int32_t)eax + (double)MissionMenuElement_first_offset_x(object));
	f0 = (double)(int32_t)ecx;
	stack_20 = eax + 8u;
	selected = MissionMenuElement_selected(object);
	stack_14 = (float)x87_round(f0 + (double)MissionMenuElement_first_offset_y(object));
	stack_10 = (float)x87_round((double)(int32_t)stack_20 + (double)MissionMenuElement_second_offset_x(object));
	stack = (float)x87_round((double)(int32_t)(ecx + 8u) + (double)MissionMenuElement_second_offset_y(object));
	if (selected == 0u)
	{
		L_0E6F04 = MissionMenuElement_toggled(object) == 0u;
		if (!L_0E6F04)
			L_0E7240 = selected == 0u;
	}
	if (!L_0E6F04 && (L_0E7240 || MissionMenuElement_toggled(object) == 0u))
	{
		first_picture = MissionMenuElement_first_picture(object);
		if (first_picture != 0u)
		{
			edi_2 = float_to_bits(stack_14);
			ebx = float_to_bits(stack_1C);
			MEM32(frame + 4u) = edi_2;
			MEM32(frame) = ebx;
			QuadDrawClipped(first_picture, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
			UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, MissionMenuElement_first_colour(object));
			QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, ebx, edi_2, &ignored, &ignored_2, &edx);
			if (MissionMenuElement_second_shown(object) != 0u || (MEM8(ScreenElement_flags_VA(object)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
			{
				edx = MissionMenuElementColourBlue & 0xFFu;
				MEM32(frame + 4u) = ((((((uint32_t)MissionMenuElement_first_scroll(object) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx;
				MEM32(frame) = MissionMenuElementGUIMainMenuSprite_VA;
				UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, ebx, edi_2, &ignored, &ignored_2, &edx);
			}
			if (MissionMenuElement_first_mark(object) != 0u)
			{
				MEM32(frame + 4u) = 0xFFFFFFFFu;
				MEM32(frame) = MissionMenuElementPictureSprite_VA;
				UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				MEMF(frame + 4u) = (float)x87_round(stack_14 + 3.0);
				MEMF(frame) = (float)x87_round(stack_1C + 3.0);
				QuadDrawClipped(MissionMenuElementPictureSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
			}
		}
		eax = MissionMenuElement_second_shown(object);
		if (eax != 0u)
		{
			eax = MissionMenuElement_second_picture(object);
			if (eax == 0u)
			{
				g_esp = g_esp + 8u;
				return eax;
			}
			edi_2 = float_to_bits(stack);
			ebx = float_to_bits(stack_10);
			MEM32(frame + 4u) = edi_2;
			MEM32(frame) = ebx;
			QuadDrawClipped(eax, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
			if ((uint32_t)MenuHighlightOn == 0u || (MEM8(ScreenElement_flags_VA(object)) & 1u) == 0u)
				MEM32(frame + 4u) = MissionMenuElement_second_colour(object);
			else
			{
				f0 = (double)(int32_t)MissionMenuElement_pulse(object);
				stack_24 = (float)x87_round(f0 - 4.0);
				stack_20 = float_to_bits((float)f0);
				ecx = stack_20;
				stack_2C = ecx;
				if (stack_24 < f0)
				{
					do
					{
						if (x87_float(stack_2C) > 0.0f && x87_float(stack_2C) <= 4.0)
						{
							f0 = x87_float(stack_2C);
							f0 = x87_round(f0 + f0);
							stack_28 = (float)f0;
							vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(f0 + (double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA));
							vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(stack_28 + (double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA));
							MEMD(frame) = x87_round(x87_round(x87_round(x87_float(stack_2C) - stack_24) / x87_round(x87_float(stack_20) - stack_24)) * 255.0);
							g_ecx = ecx;
							g_edx = edx;
							x86_call(crt_floor, 0x000E7403u, 3, MEM32(frame), MEM32(frame + 4u), saved_edi);
							f0_2 = x87_pop();
							t1 = x87_ftol(f0_2);
							edx = t1 >> 32;
							UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, (t1 << 24) | 0x4FBEF2u);
							MEMF(frame + 4u) = (float)x87_round(stack - x87_float(stack_2C));
							MEMF(frame) = (float)x87_round(stack_10 - x87_float(stack_2C));
							QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &ecx, &edx);
							vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round((double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) - stack_28);
							vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round((double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) - stack_28);
						}
						f0 = x87_round(x87_float(stack_2C) - 1.0);
						stack_2C = float_to_bits((float)f0);
					} while (f0 > stack_24);
				}
				MEM32(frame + 4u) = MissionMenuElement_second_colour(object);
			}
			MEM32(frame) = MissionMenuElementGUIMissionMenuSprite_VA;
			UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
			QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, ebx, edi_2, &ignored, &ignored_2, &ignored_3);
			if (MissionMenuElement_second_mark(object) != 0u)
			{
				MEM32(frame + 4u) = 0xFFFFFFFFu;
				MEM32(frame) = MissionMenuElementPictureSprite_VA;
				UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				MEMF(frame + 4u) = (float)x87_round(stack + 3.0);
				MEMF(frame) = (float)x87_round(stack_10 + 3.0);
				QuadDrawClipped(MissionMenuElementPictureSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &ignored_3);
			}
			L_0E74F0 = (MEM8(ScreenElement_flags_VA(object)) & 1u) == 0u;
			if (!L_0E74F0)
			{
				eax = MenuHighlightOn;
				L_0E74F0 = eax == 0u;
			}
			if (L_0E74F0)
			{
				MEM32(frame + 4u) = ((((((uint32_t)MissionMenuElement_second_scroll(object) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | (MissionMenuElementColourBlue & 0xFFu);
				MEM32(frame) = MissionMenuElementGUIMainMenuSprite_VA;
				UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, ebx, edi_2, &ignored, &ignored_2, &ignored_3);
				eax = MissionMenuElement_second_mark(object);
				if (eax != 0u)
				{
					MEM32(frame + 4u) = 0xFFFFFFFFu;
					MEM32(frame) = MissionMenuElementPictureSprite_VA;
					eax = UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
					MEMF(frame + 4u) = (float)x87_round(stack + 3.0);
					f0 = stack_10;
					MEMF(frame) = (float)x87_round(f0 + 3.0);
					QuadDrawClipped(MissionMenuElementPictureSprite_VA, MEM32(frame), MEM32(frame + 4u), &eax, &ignored_2, &ignored_3);
				}
			}
		}
	}
	else
	{
		if (MissionMenuElement_second_shown(object) != 0u)
		{
			second_picture = MissionMenuElement_second_picture(object);
			if (second_picture != 0u)
			{
				edi_2 = float_to_bits(stack);
				ebx = float_to_bits(stack_10);
				MEM32(frame + 4u) = edi_2;
				MEM32(frame) = ebx;
				QuadDrawClipped(second_picture, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &ignored_3);
				UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, MissionMenuElement_second_colour(object));
				QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, ebx, edi_2, &ignored, &ignored_2, &ignored_3);
				edx = MissionMenuElementColourBlue & 0xFFu;
				UiElementSetColor(MissionMenuElementGUIMainMenuSprite_VA, ((((((uint32_t)MissionMenuElement_second_scroll(object) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx);
				QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, ebx, edi_2, &ignored, &ignored_2, &edx);
				if (MissionMenuElement_second_mark(object) != 0u)
				{
					MEM32(frame + 4u) = 0xFFFFFFFFu;
					MEM32(frame) = MissionMenuElementPictureSprite_VA;
					UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
					MEMF(frame + 4u) = (float)x87_round(stack + 3.0);
					MEMF(frame) = (float)x87_round(stack_10 + 3.0);
					QuadDrawClipped(MissionMenuElementPictureSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
				}
			}
		}
		first_picture = MissionMenuElement_first_picture(object);
		edi_2 = float_to_bits(stack_1C);
		ebx = float_to_bits(stack_14);
		if (first_picture != 0u)
		{
			MEM32(frame + 4u) = ebx;
			MEM32(frame) = edi_2;
			QuadDrawClipped(first_picture, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
		}
		first_picture = MissionMenuElement_first_picture(object);
		if (first_picture != 0u)
		{
			if ((uint32_t)MenuHighlightOn == 0u || (MEM8(ScreenElement_flags_VA(object)) & 1u) == 0u)
			{
				L_0E7144 = first_picture != 0u;
				if (!L_0E7144)
					L_0E713A = true;
			}
			if (!L_0E7144)
			{
				if (!L_0E713A)
				{
					f0 = (double)(int32_t)MissionMenuElement_pulse(object);
					stack_24 = (float)x87_round(f0 - 4.0);
					stack_20 = float_to_bits((float)f0);
					ecx = stack_20;
					stack_2C = ecx;
					if (stack_24 < f0)
					{
						do
						{
							if (x87_float(stack_2C) > 0.0f && x87_float(stack_2C) <= 4.0)
							{
								f0 = x87_float(stack_2C);
								f0 = x87_round(f0 + f0);
								stack_28 = (float)f0;
								vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(f0 + (double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA));
								vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(stack_28 + (double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA));
								MEMD(frame) = x87_round(x87_round(x87_round(x87_float(stack_2C) - stack_24) / x87_round(x87_float(stack_20) - stack_24)) * 255.0);
								g_ecx = ecx;
								g_edx = edx;
								x86_call(crt_floor, 0x000E70B4u, 3, MEM32(frame), MEM32(frame + 4u), saved_edi);
								f0_2 = x87_pop();
								t2 = x87_ftol(f0_2);
								edx = t2 >> 32;
								UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, (t2 << 24) | 0x4FBEF2u);
								MEMF(frame + 4u) = (float)x87_round(stack_14 - x87_float(stack_2C));
								MEMF(frame) = (float)x87_round(stack_1C - x87_float(stack_2C));
								QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &ecx, &edx);
								vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round((double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) - stack_28);
								vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round((double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) - stack_28);
							}
							f0 = x87_round(x87_float(stack_2C) - 1.0);
							stack_2C = float_to_bits((float)f0);
						} while (f0 > stack_24);
					}
					MEM32(frame + 4u) = MissionMenuElement_first_colour(object);
					L_0E7148 = true;
				}
			}
		}
		if (L_0E7144 || L_0E7148 || MissionMenuElement_blank_quad(object) != 0u)
		{
			if (L_0E7144 || !L_0E7148)
				MEM32(frame + 4u) = MissionMenuElement_first_colour(object);
			MEM32(frame) = MissionMenuElementGUIMissionMenuSprite_VA;
			UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
			QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, edi_2, ebx, &ignored, &ignored_2, &ignored_3);
			if (MissionMenuElement_first_mark(object) != 0u)
			{
				MEM32(frame + 4u) = 0xFFFFFFFFu;
				MEM32(frame) = MissionMenuElementPictureSprite_VA;
				UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				MEMF(frame + 4u) = (float)x87_round(stack_14 + 3.0);
				MEMF(frame) = (float)x87_round(stack_1C + 3.0);
				QuadDrawClipped(MissionMenuElementPictureSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &ignored_3);
			}
		}
		if ((MEM8(ScreenElement_flags_VA(object)) & 1u) != 0u)
		{
			eax = MenuHighlightOn;
			if (eax != 0u)
			{
				g_esp = g_esp + 8u;
				return eax;
			}
		}
		L_0E71C4 = MissionMenuElement_first_picture(object) != 0u;
		if (!L_0E71C4)
		{
			eax = MissionMenuElement_blank_quad(object);
			L_0E71C4 = eax != 0u;
		}
		if (L_0E71C4)
		{
			MEM32(frame + 4u) = ((((((uint32_t)MissionMenuElement_first_scroll(object) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | (MissionMenuElementColourBlue & 0xFFu);
			MEM32(frame) = MissionMenuElementGUIMainMenuSprite_VA;
			UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
			QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, edi_2, ebx, &ignored, &ignored_2, &ignored_3);
			eax = MissionMenuElement_first_mark(object);
			if (eax != 0u)
			{
				MEM32(frame + 4u) = 0xFFFFFFFFu;
				MEM32(frame) = MissionMenuElementPictureSprite_VA;
				eax = UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				MEMF(frame + 4u) = (float)x87_round(stack_14 + 3.0);
				f0 = stack_1C;
				MEMF(frame) = (float)x87_round(f0 + 3.0);
				QuadDrawClipped(MissionMenuElementPictureSprite_VA, MEM32(frame), MEM32(frame + 4u), &eax, &ignored_2, &ignored_3);
				g_esp = g_esp + 8u;
				return eax;
			}
		}
	}
	g_esp = g_esp + 8u;
	return eax;
}

/* Resolves the handle, toggles the +0x34 selected flag when +0x38 is set, marks +0x5C, and calls
   MissionMenuItemUpdateScrollOffsets. */
uint32_t MissionMenuItemToggleSelected(uint32_t element_handle)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
	if (MissionMenuElement_second_shown(mission_menu_element) != 0u)
	{
		zero = MissionMenuElement_selected(mission_menu_element) == 0u;
		MissionMenuElement_toggled(mission_menu_element) = 1u;
		MissionMenuElement_selected(mission_menu_element) = zero;
	}
	MissionMenuItemUpdateScrollOffsets(mission_menu_element);
	return mission_menu_element;
}

/* Resolves the handle, clears +0x38, +0x64, +0x60, +0x34 and +0x44 through +0x58, then calls
   ScreenElementSendDeselect. */
void MissionMenuItemReset(uint32_t element_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
	MissionMenuElement_second_shown(mission_menu_element) = 0u;
	MissionMenuElement_second_mark(mission_menu_element) = 0u;
	MissionMenuElement_first_mark(mission_menu_element) = 0u;
	MissionMenuElement_selected(mission_menu_element) = 0u;
	MissionMenuElement_first_offset_x(mission_menu_element) = 0.0f;
	MEM32(mission_menu_element + 0x48u) = 0u;
	MissionMenuElement_first_offset_y(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_x(mission_menu_element) = 0.0f;
	MEM32(mission_menu_element + 0x54u) = 0u;
	MissionMenuElement_second_offset_y(mission_menu_element) = 0.0f;
	ScreenElementSendDeselect(mission_menu_element_handle, mission_menu_element_handle);
}

/* Resolves the handle or GameObjectLastObject for the sentinel and returns whether +0x34 is nonzero. */
uint32_t MissionMenuItemIsSelected(uint32_t element_handle)
{
	uint32_t zero = 0;
	uint32_t element_handle_2 = 0, ignored = 0, ignored_2 = 0, object = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(element_handle_2, &object, &ignored, &ignored_2);
		zero = MEM32(object + 0x34u) == 0u;
		return zero == 0u;
	}
	zero = MEM32(GameObjectLastObject + 0x34u) == 0u;
	return zero == 0u;
}

/* Sets the colour a mission item draws one of its two tiles in: with a nonzero second argument the first
   tile's (+0x3C), with zero the second's (+0x40); LevelSelectScreenShowLevel sets white for the levels
   open. */
void MissionMenuItemSetColour(uint32_t element_handle, uint32_t item, uint32_t colour)
{
	uint32_t eax = 0, element_handle_2 = 0, ignored = 0, ignored_2 = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(element_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (item == 0u)
	{
		MEM32(eax + 0x40u) = colour;
		return;
	}
	MEM32(eax + 0x3Cu) = colour;
}

/* The tail of MissionMenuItemSetColour for the second tile: stores the colour in the item's +0x40. */
void MissionMenuItemSetColourTail(uint32_t eax, uint32_t colour)
{
	MEM32(eax + 0x40u) = colour;
}

/* Sets whether a mission item shows the mark of a level finished on one of its two tiles: the first's
   (+0x60) with a zero second argument, the second's (+0x64) with a nonzero one;
   LevelSelectScreenShowLevel sets it for each level LevelIsFinished. */
void MissionMenuItemSetFinishedMark(uint32_t element_handle, uint32_t item, uint32_t mark)
{
	uint32_t eax = 0, element_handle_2 = 0, ignored = 0, ignored_2 = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
		GameObjectFromHandle(element_handle_2, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (item != 0u)
	{
		MEM32(eax + 0x64u) = mark;
		return;
	}
	MEM32(eax + 0x60u) = mark;
}

/* Sets the word at +0x80 of a MissionMenuElement: LevelSelectScreenShowLevel sets it to 1 for a closed
   level of the group 7, and MissionMenuScreenElementDraw then draws the item's quad (the MainMenu sprite
   in the item's colour) even when it has no picture (+0x2C). */
void MissionMenuItemSetPlaceholder(uint32_t element_handle, uint32_t shown)
{
	uint32_t element_handle_2 = 0, ignored = 0, ignored_2 = 0, object = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(element_handle_2, &object, &ignored, &ignored_2);
		MEM32(object + 0x80u) = shown;
		return;
	}
	MEM32(GameObjectLastObject + 0x80u) = shown;
}

void AwardGrant_entry(void)
{
	g_eax = AwardGrant(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void AwardCheckUnlocks_entry(void)
{
	g_eax = AwardCheckUnlocks();
	g_esp += 4u;
}

void MissionMessageShow_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionMessageShow(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMessageQueueUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	MissionMessageQueueUpdate(&eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void MissionEndTimerReset_entry(void)
{
	MissionEndTimerReset();
	g_esp += 4u;
}

void MissionEndTimerStart_entry(void)
{
	g_eax = MissionEndTimerStart(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void MissionStatusFlagsRefresh_entry(void)
{
	g_eax = MissionStatusFlagsRefresh();
	g_esp += 4u;
}

void MissionEndTimerUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MissionEndTimerUpdate(ARG32(0), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void MissionEndStart_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	MissionEndStart(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void MissionFailedVoicePickLine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	MissionFailedVoicePickLine(&eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void MissionFailedVoiceUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = MissionFailedVoiceUpdate(g_ecx, g_edx, g_ebp, ARG32(0));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectiveListReset_entry(void)
{
	g_eax = ObjectiveListReset();
	g_esp += 4u;
}

void ObjectiveGetEntry_entry(void)
{
	g_eax = ObjectiveGetEntry(ARG32(0));
	g_esp += 4u;
}

void ObjectiveEntrySet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	ObjectiveEntrySet(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5), ARG32(6));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ObjectiveEntrySetOnce_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	ObjectiveEntrySetOnce(ARG32(0), ARG32(1), &eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void ObjectiveSetTargetPosition_entry(void)
{
	ObjectiveSetTargetPosition(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void ObjectiveGetTargetPosition_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = ObjectiveGetTargetPosition(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuCursorMove_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissionMenuCursorMove(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionSelectMenuUpdate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionSelectMenuUpdate(g_eax, ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionLogAddText_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	g_ebp = MissionLogAddText(g_ebp, ARG32(0));
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionLogDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionLogDraw();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionLogPlace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionLogPlace(g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionLogReadPad_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionLogReadPad();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuScrollBarCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionMenuScrollBarCreate(g_eax, g_edx, g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuScrollBarDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionMenuScrollBarDraw(g_esi, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuItemUpdateScrollOffsets_entry(void)
{
	MissionMenuItemUpdateScrollOffsets(g_eax);
	g_esp += 4u;
}

void MissionMenuScreenElementUpdate_entry(void)
{
	g_eax = MissionMenuScreenElementUpdate(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MissionMenuScreenElementConstruct_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionMenuScreenElementConstruct(g_eax, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuScreenElementDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MissionMenuScreenElementDraw(g_edx, g_esi, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuItemToggleSelected_entry(void)
{
	g_eax = MissionMenuItemToggleSelected(ARG32(0));
	g_esp += 4u;
}

void MissionMenuItemReset_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionMenuItemReset(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionMenuItemIsSelected_entry(void)
{
	g_eax = MissionMenuItemIsSelected(ARG32(0));
	g_esp += 4u;
}

void MissionMenuItemSetColour_entry(void)
{
	MissionMenuItemSetColour(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MissionMenuItemSetColourTail_entry(void)
{
	MissionMenuItemSetColourTail(g_eax, ARG32(2));
	g_esp += 4u;
}

void MissionMenuItemSetFinishedMark_entry(void)
{
	MissionMenuItemSetFinishedMark(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void MissionMenuItemSetPlaceholder_entry(void)
{
	MissionMenuItemSetPlaceholder(ARG32(0), ARG32(1));
	g_esp += 4u;
}
