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
	uint32_t award_2 = 0, earned = 0, incremented = 0, incremented_2 = 0, level_2 = 0, mission_unlock_offset = 0, paint_design_2 = 0, unlock_count = 0, unlocked = 0;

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
		unlock_count = MissionUnlockCount;
		mission_unlock_offset = (unlock_count * 3u) << 2;
		MEM32(mission_unlock_offset + MissionUnlocks_VA) = award_2;
		MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = paint_design_2;
		MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = level_2;
		MissionUnlockCount = unlock_count + 1u;
		return incremented_2;
	}
	unlocked = LevelIsUnlocked(level_2);
	if (unlocked != 0u)
	{
		level_2 = 0xFFFFFFFFu;
		unlock_count = MissionUnlockCount;
		mission_unlock_offset = (unlock_count * 3u) << 2;
		MEM32(mission_unlock_offset + MissionUnlocks_VA) = award_2;
		MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = paint_design_2;
		MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = level_2;
		MissionUnlockCount = unlock_count + 1u;
		return incremented_2;
	}
	LevelFinishMark(level_2);
	unlock_count = MissionUnlockCount;
	mission_unlock_offset = (unlock_count * 3u) << 2;
	MEM32(mission_unlock_offset + MissionUnlocks_VA) = award_2;
	MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = paint_design_2;
	MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = level_2;
	MissionUnlockCount = unlock_count + 1u;
	return incremented_2;
}

/* Checks each AwardRank against LevelGetCurrent, LevelIsOpen, StatsGetValue, AwardRankIncrement and
   LevelGroupCompletedCountMinimum progress, queues the newly unlocked award entries into the 0x2B5E00
   table, and hands them to AwardGrant, earning paint designs with PaintDesignEarn when
   PaintDesignIsEarned says they are not held. */
uint32_t AwardCheckUnlocks(void)
{
	uint16_t completed_count_2 = 0, level_completed_count = 0, rank_2 = 0, rank_3 = 0, tier_rank = 0, value = 0;
	uint32_t completed_count = 0, earned = 0, eax = 0, ebx = 0, esi = 0, granted = 0, incremented = 0, level = 0, level_index = 0, mission_unlock_offset = 0, new_completed_count = 0, open = 0, raised = 0, raised_award = 0, rank = 0, rank_step = 0, stat_value = 0, tier_award = 0, unlock_count = 0, unlock_level = 0, unlocked = 0, veritech_choice = 0;
	uint32_t level_4 = 0, paint_design = 0, award_2 = 0;
	uint32_t jump_target = 0;

	eax = MissionCompleted;
	ebx = 0u;
	MissionUnlockCount = 0u;
	if (eax == 0u)
		return eax;
	level = LevelGetCurrent();
	new_completed_count = LevelGroupCompletedCountIncrement(level);
	level_completed_count = (uint16_t)new_completed_count;
	veritech_choice = VeritechChoiceOfPlayer(0u);
	SavedGameRecordVeritechUsed(veritech_choice);
	level_index = LevelGetCurrent();
	level_index--;
	if (level_index <= 0x30u)
	{
		jump_target = MEM32(MEM8(level_index + 0x184FCu) * 4u + 0x184D0u);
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
			award_2 = 0u;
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
			if ((int32_t)(((int16_t)rank_3 + 1u) * 3u) <= (int32_t)(int16_t)level_completed_count)
			{
				granted = AwardGrant(0xCu, 0xFFFFFFFFu, 0xFFFFFFFFu);
				if (granted != 0u && (uint16_t)rank_3 == 2u)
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
			veritech_choice = VeritechChoiceOfPlayer(0u);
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
		if (incremented != 0u)
		{
			unlock_count = MissionUnlockCount;
			if (unlock_count != 8u)
			{
				mission_unlock_offset = (unlock_count * 3u) << 2;
				MEM32(mission_unlock_offset + MissionUnlocks_VA) = 2u;
				MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MissionUnlockCount = unlock_count + 1u;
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
		unlock_level = 0x3Du;
		incremented = AwardRankIncrement(4u);
		if (incremented != 0u && (uint32_t)MissionUnlockCount != 8u)
		{
			unlocked = LevelIsUnlocked(0x3Du);
			if (unlocked != 0u)
				unlock_level = 0xFFFFFFFFu;
			else
				LevelFinishMark(0x3Du);
			unlock_count = MissionUnlockCount;
			mission_unlock_offset = (unlock_count * 3u) << 2;
			MEM32(mission_unlock_offset + MissionUnlocks_VA) = 4u;
			MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
			MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = unlock_level;
			MissionUnlockCount = unlock_count + 1u;
		}
	}
	tier_award = 6u;
	rank = AwardRank(6u);
	rank_step = 0x32u;
	tier_rank = (uint16_t)rank;
	if ((uint16_t)tier_rank == 3u)
	{
		tier_award = 7u;
		rank = AwardRank(7u);
		rank_step = 0x4Bu;
		ebx = 0x96u;
		tier_rank = (uint16_t)rank;
		if ((uint16_t)tier_rank == 3u)
		{
			tier_award = 8u;
			rank = AwardRank(8u);
			rank_step = 0x64u;
			ebx = 0x12Cu;
			tier_rank = (uint16_t)rank;
		}
	}
	stat_value = StatsGetValue(0xEu);
	if ((int32_t)(((int16_t)tier_rank + 1u) * rank_step + ebx) <= (int32_t)stat_value)
	{
		raised_award = (int16_t)tier_award;
		incremented = AwardRankIncrement(raised_award);
		if (incremented != 0u)
		{
			unlock_count = MissionUnlockCount;
			if (unlock_count != 8u)
			{
				mission_unlock_offset = (unlock_count * 3u) << 2;
				MEM32(mission_unlock_offset + MissionUnlocks_VA) = raised_award;
				MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MissionUnlockCount = unlock_count + 1u;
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
					AwardGrant(9u, 0xFFFFFFFFu, 0x45u);
			}
		}
	}
	rank = AwardRank(0xEu);
	rank_2 = (uint16_t)rank;
	stat_value = StatsGetValue(0x2Cu);
	if ((int32_t)(((int16_t)rank_2 + 1u) * 0x32u) <= (int32_t)stat_value)
	{
		esi = 8u;
		incremented = AwardRankIncrement(0xEu);
		if (incremented != 0u && (uint32_t)MissionUnlockCount != 8u)
		{
			earned = PaintDesignIsEarned(8u);
			if (earned != 0u)
				esi = 0xFFFFFFFFu;
			else
				PaintDesignEarn(8u);
			unlock_count = MissionUnlockCount;
			mission_unlock_offset = (unlock_count * 3u) << 2;
			MEM32(mission_unlock_offset + MissionUnlocks_VA) = 0xEu;
			MEM32(mission_unlock_offset + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = esi;
			MEM32(mission_unlock_offset + UnlockEntry_level_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
			MissionUnlockCount = unlock_count + 1u;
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
			unlock_count = MissionUnlockCount;
			if (unlock_count != 8u)
			{
				eax = (unlock_count * 3u) << 2;
				MEM32(eax + MissionUnlocks_VA) = 0x10u;
				MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MissionUnlockCount = unlock_count + 1u;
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
	uint8_t sound_char = 0;
	uint32_t always_shown = 0, compared_sound = 0, copy_distance = 0, display_time = 0, edx = 0, free_slot = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_on = 0, mission_message = 0, object_handle = 0, player = 0, player_handle = 0, portrait_object = 0, silent_message = 0, sound_file_name = 0, sound_read = 0, text_number = 0, timed_text_screen_handle = 0, urgency = 0;
	uint32_t sound_name_3 = 0, portrait_2 = 0, urgent_2 = 0, show_time_2 = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	show_time_2 = show_time;
	urgent_2 = urgent;
	portrait_2 = portrait;
	sound_name_3 = sound_name;
	level_on = GameplayLevelIsOn();
	if (level_on != 0u)
		return;
	text_number = text;
	text_number = MissionLogAddText(text_number, text_number);
	if ((uint32_t)CinemaSkipping != 0u)
		return;
	sound_file_name = sound_name_3;
	if (sound_file_name == 0u || MEM8(sound_file_name) == 0u)
		return;
	urgency = urgent_2;
	if (urgency < 0x64u)
	{
		free_slot = 0u;
		mission_message = MissionMessages_VA;
		while (MEM32(mission_message) != 0u)
		{
			free_slot++;
			mission_message += 0x118u;
			if ((int32_t)mission_message >= 0x1BE640)
				return;
		}
		free_slot = free_slot * 0x118u;
		MEM32(free_slot + MissionMessage_queued_at_VA(MissionMessages_VA)) = vcGameTime;
		MEM32(free_slot + MissionMessage_show_time_VA(MissionMessages_VA)) = show_time_2;
		MEM32(free_slot + MissionMessage_urgent_VA(MissionMessages_VA)) = urgency;
		MEM32(free_slot + MissionMessages_VA) = text_number;
		sound_read = sound_file_name;
		copy_distance = free_slot + MissionMessage_sound_VA(MissionMessages_VA) - sound_file_name;
		do
		{
			sound_char = MEM8(sound_read);
			MEM8(copy_distance + sound_read) = sound_char;
			sound_read++;
		} while (sound_char != 0u);
		object_handle = vcObjectAddRef(portrait_2);
		MEM32(free_slot + MissionMessage_portrait_VA(MissionMessages_VA)) = object_handle;
		return;
	}
	timed_text_screen_handle = TimedTextScreenHandle;
	if (timed_text_screen_handle != 0u)
		GameObjectDestroy(timed_text_screen_handle, &ignored, &ignored_2, &ignored_3);
	player_handle = Players(0);
	if (player_handle == 0u)
		return;
	compared_sound = sound_file_name;
	edx = 0u;
	t1 = x86_repe_cmps8(compared_sound, 0x18F474u, 0x15u);
	zero = MEM8(compared_sound + (t1 - 1u)) == MEM8(0x18F474u + (t1 - 1u));
	if (zero)
		silent_message = 1u;
	else
	{
		compared_sound = sound_file_name;
		edx = 0u;
		t2 = x86_repe_cmps8(compared_sound, 0x18F464u, 0x10u);
		zero = MEM8(compared_sound + (t2 - 1u)) == MEM8(0x18F464u + (t2 - 1u));
		if (zero)
			silent_message = 1u;
		else
		{
			compared_sound = sound_file_name;
			edx = 0u;
			t3 = x86_repe_cmps8(compared_sound, 0x18F44Cu, 0x16u);
			zero = MEM8(compared_sound + (t3 - 1u)) == MEM8(0x18F44Cu + (t3 - 1u));
			if (zero)
				silent_message = 1u;
			else
				silent_message = 0u;
		}
	}
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored_2, &edx);
	else
		player = GameObjectLastObject;
	always_shown = silent_message;
	display_time = show_time_2;
	HUDScreenShowMessageBox(Player_hud(player), text_number, display_time, always_shown, &ignored, &edx);
	portrait_object = portrait_2;
	if (portrait_object == 0u)
	{
		if (MEM8(sound_file_name) == 0u)
			return;
		SpeechOpen(edx, sound_file_name, &ignored, &ignored_2, &text_number, &display_time);
		MissionMessageSoundPending = 1u;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored_2, &edx);
	else
		player = GameObjectLastObject;
	HUDScreenShowMessagePortrait(Player_hud(player), portrait_object, display_time, &ignored, &edx);
	if (MEM8(sound_file_name) == 0u)
		return;
	SpeechOpen(edx, sound_file_name, &ignored, &ignored_2, &text_number, &display_time);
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
	uint32_t chosen_slot = 0, compared_sound = 0, earliest_time = 0, eax = 0, edx = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, loaded = 0, player = 0, player_handle = 0, right = 0, silent_message = 0, sound_file = 0, sound_pending = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (MissionMessageQueueUpdate_Locals *)XBOX_PTR(frame);
	sound_pending = MissionMessageSoundPending;
	chosen_slot = 0xFFFFFFFFu;
	earliest_time = 0xF423Fu;
	if ((int32_t)sound_pending > 0 && sound_pending == 1u)
	{
		SpeechIsLoaded(&loaded, p_ecx);
		if (loaded != 0u)
		{
			MissionMessageSoundPending = 0u;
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
	i = 0u;
	eax = MissionMessage_queued_at_VA(MissionMessages_VA);
	do
	{
		if (MEM32(eax - 0xCu) != 0u)
		{
			*p_ecx = MEM32(eax);
			if (*p_ecx < earliest_time || MEM32(eax - 4u) > 0u)
			{
				earliest_time = *p_ecx;
				MEM32(eax - 4u) = 0u;
				chosen_slot = i;
			}
		}
		eax += 0x118u;
		i++;
	} while ((int32_t)eax < 0x1BE64C);
	if (chosen_slot == 0xFFFFFFFFu)
	{
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		return;
	}
	ChatterLineStop(eax, i);
	x86_rep_stos32(frame, 0u, 9u);
	right = vcScreenSafeWidth;
	local->at_14 = 5u;
	vcRectSet(frame, 0u, 0u, right, 0x64u);
	vcRectInflate(frame, 0xFFFFFFF1u, 0u);
	vcRectOffset(frame, 0u, 0x14u);
	chosen_slot = chosen_slot * 0x118u;
	eax = Players(0);
	local->at_20 = MEM32(chosen_slot + MissionMessage_show_time_VA(MissionMessages_VA));
	if (eax == 0u)
	{
		*p_ecx = MEM32(chosen_slot + MissionMessage_portrait_VA(MissionMessages_VA));
		MEM32(chosen_slot + MissionMessages_VA) = 0u;
		MEM8(chosen_slot + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
		g_eax = eax;
		eax = vcObjectRelease(*p_ecx);
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		return;
	}
	sound_file = chosen_slot + MissionMessage_sound_VA(MissionMessages_VA);
	compared_sound = sound_file;
	t1 = x86_repe_cmps8(compared_sound, 0x18F474u, 0x15u);
	zero = MEM8(compared_sound + (t1 - 1u)) == MEM8(0x18F474u + (t1 - 1u));
	if (zero)
		silent_message = 1u;
	else
	{
		compared_sound = sound_file;
		t2 = x86_repe_cmps8(compared_sound, 0x18F464u, 0x10u);
		zero = MEM8(compared_sound + (t2 - 1u)) == MEM8(0x18F464u + (t2 - 1u));
		if (zero)
			silent_message = 1u;
		else
		{
			compared_sound = sound_file;
			t3 = x86_repe_cmps8(compared_sound, 0x18F44Cu, 0x16u);
			zero = MEM8(compared_sound + (t3 - 1u)) == MEM8(0x18F44Cu + (t3 - 1u));
			if (zero)
				silent_message = 1u;
			else
				silent_message = 0u;
		}
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &player, &ignored_3, &ignored_2);
	else
		player = GameObjectLastObject;
	edx = MEM32(chosen_slot + MissionMessages_VA);
	HUDScreenShowMessageBox(Player_hud(player), edx, MEM32(chosen_slot + MissionMessage_show_time_VA(MissionMessages_VA)), silent_message, &ignored, &edx);
	eax = MEM32(chosen_slot + MissionMessage_portrait_VA(MissionMessages_VA));
	if (eax == 0u)
	{
		if (MEM8(sound_file) == 0u)
		{
			*p_ecx = MEM32(chosen_slot + MissionMessage_portrait_VA(MissionMessages_VA));
			MEM32(chosen_slot + MissionMessages_VA) = 0u;
			MEM8(chosen_slot + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
			g_eax = eax;
			eax = vcObjectRelease(*p_ecx);
			g_esp = g_esp + 0x24u;
			*p_eax = eax;
			return;
		}
		SpeechOpen(edx, sound_file, &eax, &ignored_3, &chosen_slot, &silent_message);
		MissionMessageSoundPending = 1u;
		*p_ecx = MEM32(chosen_slot + MissionMessage_portrait_VA(MissionMessages_VA));
		MEM32(chosen_slot + MissionMessages_VA) = 0u;
		MEM8(chosen_slot + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
		g_eax = eax;
		eax = vcObjectRelease(*p_ecx);
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, &player, &ignored_3, &ignored_2);
	else
		player = GameObjectLastObject;
	edx = MEM32(chosen_slot + MissionMessage_portrait_VA(MissionMessages_VA));
	HUDScreenShowMessagePortrait(Player_hud(player), edx, MEM32(chosen_slot + MissionMessage_show_time_VA(MissionMessages_VA)), &eax, &edx);
	if (MEM8(sound_file) != 0u)
	{
		SpeechOpen(edx, sound_file, &eax, &ignored_3, &chosen_slot, &silent_message);
		MissionMessageSoundPending = 1u;
	}
	*p_ecx = MEM32(chosen_slot + MissionMessage_portrait_VA(MissionMessages_VA));
	MEM32(chosen_slot + MissionMessages_VA) = 0u;
	MEM8(chosen_slot + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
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
	uint32_t check_failure_2 = 0, end_delay = 0, mission_end_time = 0, player_count = 0;

	end_delay = delay_ms;
	if ((int32_t)end_delay < 0)
	{
		player_count = PlayerCount;
		overflow = x86_overflow_sub32(player_count, 2u, 0u);
		negative = (player_count - 2u) >> 31;
		end_delay = ((((negative ^ overflow) == 0u) - 1u) & ~0x6D5u) + 0x128Eu;
	}
	mission_end_time = vcGameTime + end_delay;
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
	uint32_t alive = 0, i = 0, ignored = 0, ignored_2 = 0, objective = 0, player_entry = 0, player_handle = 0, required = 0;

	player_entry = Players_VA;
	do
	{
		player_handle = MEM32(player_entry);
		if (player_handle != 0u)
		{
			ObjectHandleIsAlive(player_handle, &alive, &ignored, &ignored_2);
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
		if (objective != 0u)
		{
			required = Objective_required(objective);
			if (required == 0u)
			{
				if ((uint32_t)Objective_result(objective) == 0u)
					MissionOptionalDone = 0u;
			}
			else if ((uint32_t)Objective_result(objective) != 0u)
			{
				if (required == 0u)
				{
					if ((uint32_t)Objective_result(objective) == 0u)
						MissionOptionalDone = 0u;
				}
			}
			else
				MissionRequiredDone = 0u;
		}
		i++;
	} while ((int32_t)i < 0x20);
	if ((uint32_t)MissionPlayerAlive == 0u || (uint32_t)MissionRequiredDone == 0u)
		MissionCompleted = 0u;
	return objective;
}

/* Run each frame from the HUD's draws: when the mission end timer's time has passed it either pauses
   with the end screen (a failure to check for, and a player dead or a required objective with no result:
   MissionEndScreenUp) or ends the session (the loop's stop flag) and unpauses the mission's objects.
   With two players it acts only when called for the second player's draw. */
void MissionEndTimerUpdate(uint32_t view, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t alive = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_handle = 0;

	*p_eax = MissionEndTimerOn;
	if (*p_eax == 0u)
	{
		MissionEnding = 0u;
		MissionEndScreenUp = 0u;
	}
	if (PlayerCount >= 2)
	{
		if (*p_eax != 0u)
		{
			*p_eax = MissionEndTime;
			if (*p_eax < vcGameTime)
			{
				*p_eax = Players(1);
				if (*p_eax == 0u || PlayerView_player_handle(view) == *p_eax)
				{
					MissionEnding = 0u;
					GameLoopExit = 1u;
					GameObjectPauseFamily(7u, 0u, p_eax, p_edx);
					MissionEndTimerOn = 0u;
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
	if (*p_eax == 0u)
	{
		return;
	}
	*p_eax = MissionEndTime;
	if (vcGameTime <= *p_eax)
	{
		return;
	}
	if ((uint32_t)MissionEndChecksFailure == 0u || (uint32_t)MissionEndScreenUp != 0u)
	{
		*p_eax = GameIsPaused();
		if (*p_eax != 0u)
		{
			return;
		}
		MissionEnding = 0u;
		GameLoopExit = 1u;
		GameObjectPauseFamily(7u, 0u, p_eax, p_edx);
		MissionEndScreenUp = 0u;
		MissionEndTimerOn = 0u;
		return;
	}
	ObjectHandleIsAlive(Players(0), &alive, &ignored, p_edx);
	if (alive != 0u && (uint32_t)MissionRequiredDone != 0u)
	{
		*p_eax = GameIsPaused();
		if (*p_eax != 0u)
		{
			return;
		}
		MissionEnding = 0u;
		GameLoopExit = 1u;
		GameObjectPauseFamily(7u, 0u, p_eax, p_edx);
		MissionEndScreenUp = 0u;
		MissionEndTimerOn = 0u;
		return;
	}
	MissionEndScreenUp = 1u;
	GameObjectPauseFamily(7u, 0u, &ignored_2, &ignored_3);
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
	uint32_t alive = 0, alive_line_count = 0, alive_line_cursor = 0, dead_line_count = 0, dead_line_cursor = 0, ignored = 0, mission_failed_voice_list_index = 0, next_alive_line = 0, random_number = 0;

	mission_failed_voice_list_index = MissionFailedVoiceSet;
	dead_line_count = 0u;
	alive_line_count = 0u;
	if ((int32_t)mission_failed_voice_list_index < 0)
	{
		*p_voice_line = 0u;
		return;
	}
	dead_line_cursor = MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists(mission_failed_voice_list_index));
	if (dead_line_cursor != 0u && MEM32(dead_line_cursor) != 0u)
	{
		do
		{
			*p_edx = MEM32(dead_line_cursor + 4u);
			dead_line_count++;
			dead_line_cursor += 4u;
		} while (*p_edx != 0u);
	}
	alive_line_cursor = MissionFailedVoiceRow_alive_lines(MissionFailedVoiceLists(mission_failed_voice_list_index));
	if (alive_line_cursor != 0u)
	{
		alive_line_count = 0u;
		if (MEM32(alive_line_cursor) != 0u)
		{
			do
			{
				next_alive_line = MEM32(alive_line_cursor + 4u);
				alive_line_count++;
				alive_line_cursor += 4u;
			} while (next_alive_line != 0u);
		}
	}
	ObjectHandleIsAlive(Players(0), &alive, &ignored, p_edx);
	if (alive != 0u)
	{
		if ((int32_t)alive_line_count <= 0)
		{
			*p_voice_line = 0u;
			return;
		}
		random_number = vcRandom();
		*p_edx = x86_urem64(0u, random_number, alive_line_count);
		*p_voice_line = MEM32(MissionFailedVoiceRow_alive_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
		return;
	}
	if ((int32_t)dead_line_count <= 0)
	{
		*p_voice_line = 0u;
		return;
	}
	random_number = vcRandom();
	*p_edx = x86_urem64(0u, random_number, dead_line_count);
	*p_voice_line = MEM32(MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
}

/* Once a frame: opens the failure line once nothing is being said (MissionFailedVoiceState 0), plays it
   when loaded (1) and marks it over (-1) when it has played (2). */
uint32_t MissionFailedVoiceUpdate(uint32_t ecx, uint32_t edx, uint32_t ebp, uint32_t object_handle)
{
	uint32_t failed_screen = 0, ignored = 0, ignored_2 = 0, loaded = 0, object = 0, object_handle_2 = 0, playing = 0, voice_line = 0, voice_state = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(object_handle_2, &object, &ecx, &edx);
		failed_screen = object;
	}
	else
		failed_screen = GameObjectLastObject;
	if (failed_screen == 0u)
		return ebp;
	voice_state = MissionFailedVoiceState;
	if (voice_state == 0xFFFFFFFFu)
		return ebp;
	if (voice_state == 0u)
	{
		playing = SpeechIsPlaying();
		if (playing == 0u)
		{
			MissionFailedVoicePickLine(&voice_line, &edx);
			if (voice_line == 0u)
				return ebp;
			SpeechOpen(edx, voice_line, &ignored, &ignored_2, &ebp, &failed_screen);
			MissionFailedVoiceState = 1u;
			return ebp;
		}
		voice_state = MissionFailedVoiceState;
	}
	if (voice_state != 1u)
	{
		if (voice_state != 2u)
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
	uint32_t objective = 0, text_number_2 = 0, was_active = 0;

	objective = objective_index * 3u;
	was_active = MEM32(objective * 8u + Objectives_VA);
	objective = objective * 8u + Objectives_VA;
	if (was_active == 0u)
		ObjectiveCount = ObjectiveCount + 1u;
	text_number_2 = text_number;
	MEM32(objective + 8u) = detail_text;
	MEM32(objective + 0x14u) = required;
	MEM32(objective) = 1u;
	MEM32(objective + 4u) = text_number_2;
	MEM32(objective + 0xCu) = 0u;
	MEM32(objective + 0x10u) = 0u;
	if (show_message != 0u)
		MissionMessageShow(text_number_2, 0x1770u, 0u, sound, sound_name);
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
	float at_24[3];
} ObjectiveGetTargetPosition_Locals;

/* Fills the output vector at p_ebx with the current objective's position from 0x1E6808, then, when the
   target at 0x1E6814 resolves through GameObjectFromHandle (or PlayerStandInEntityNodeGetObject and
   GameObjectSendMessage 0xF003), copies that object's position instead, and returns the objective id
   from 0x1E6804 through *p_eax. */
uint32_t ObjectiveGetTargetPosition(uint32_t position, uint32_t target_handle)
{
	ObjectiveGetTargetPosition_Locals *local = NULL;
	uint32_t answered = 0, carried_game_object = 0, carried_object = 0, carried_object_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, node = 0, node_handle = 0, target_on = 0, vector3 = 0;
	float carried_position_y = 0, carried_position_z = 0;

	g_esp = g_esp - 0x30u;
	frame = g_esp;
	local = (ObjectiveGetTargetPosition_Locals *)XBOX_PTR(frame);
	vector3 = position;
	Vector3_x(vector3) = (float)(double)ObjectiveTargetPosition(0);
	Vector3_y(vector3) = ObjectiveTargetPosition(1);
	Vector3_z(vector3) = ObjectiveTargetPosition(2);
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
			Vector3_x(vector3) = Node_position(node)[0];
			Vector3_y(vector3) = Node_position(node)[1];
			Vector3_z(vector3) = Node_position(node)[2];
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
			Vector3_x(vector3) = Node_position(node)[0];
			Vector3_y(vector3) = Node_position(node)[1];
			Vector3_z(vector3) = Node_position(node)[2];
		}
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	PlayerStandInEntityNodeGetObject(node_handle, &carried_object, &ignored);
	carried_object_2 = carried_object;
	if (carried_object_2 != GameObjectLastHandle)
		GameObjectFromHandle(carried_object_2, &carried_game_object, &ignored, &ignored_2);
	else
		carried_game_object = GameObjectLastObject;
	if (carried_game_object == 0u)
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
	carried_position_y = local->at_24[1];
	carried_position_z = local->at_24[2];
	Vector3_x(vector3) = local->at_24[0];
	target_on = ObjectiveTargetOn;
	Vector3_y(vector3) = carried_position_y;
	Vector3_z(vector3) = carried_position_z;
	g_esp = g_esp + 0x30u;
	return target_on;
}

/* Moves the mission-select cursor to a neighbouring menu item chosen from the row table at 0x1B1900
   indexed by the group at esi+0x124 and the direction flags arg2-arg5, skips items whose LevelIsOpen is
   false unless the group is 7, sums MissionMenuItemIsSelected over the entry, sets the visibility of the
   object at esi+0x138 with ScreenElementSetVisible, and refreshes the entry through
   MissionMenuElementStartPulse. */
uint32_t MissionMenuCursorMove(uint32_t own_handle, uint32_t level_select, uint32_t left, uint32_t right, uint32_t up, uint32_t down)
{
	bool L_0A2732 = false, L_0A2757 = false;
	uint32_t candidate_level = 0, chapter = 0, chapter_level = 0, down_neighbour = 0, eax = 0, fallback_cell = 0, ignored = 0, ignored_2 = 0, index = 0, left_neighbour = 0, level_select_chapter_range_offset = 0, level_select_screen = 0, mission_menu_cursor_neighbour_index = 0, neighbour_cell = 0, neighbour_level = 0, neighbour_level_2 = 0, open = 0, right_2 = 0, right_neighbour = 0, selected = 0, up_neighbour = 0;
	uint32_t visible = 0, select_prompt = 0, chapter_level_2 = 0, own_handle_2 = 0;

	own_handle_2 = own_handle;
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
				neighbour_cell = MEM32(eax + LevelSelectCellNeighbours_down_VA(MissionMenuCursorNeighbours_VA));
			}
			else
			{
				eax = eax << 4;
				neighbour_cell = MEM32(eax + MissionMenuCursorNeighbours_VA);
			}
		}
		else
		{
			eax = eax << 4;
			neighbour_cell = MEM32(eax + LevelSelectCellNeighbours_left_VA(MissionMenuCursorNeighbours_VA));
		}
	}
	else
	{
		eax = eax << 4;
		neighbour_cell = MEM32(eax + LevelSelectCellNeighbours_right_VA(MissionMenuCursorNeighbours_VA));
	}
	if (neighbour_cell == 0xFFFFFFFFu)
		return eax;
	selected = MissionMenuItemIsSelected(LevelSelectScreen_cells(level_select_screen)[(int32_t)neighbour_cell]);
	chapter_level = selected + neighbour_cell * 2u;
	level_select_chapter_range_offset = (uint32_t)LevelSelectScreen_chapter(level_select_screen) << 3;
	candidate_level = MEM32(level_select_chapter_range_offset + LevelSelectChapterRanges_VA) + chapter_level;
	chapter_level_2 = chapter_level;
	if ((int32_t)chapter_level < (int32_t)MEM32(level_select_chapter_range_offset + ChapterLevelRange_level_count_VA(LevelSelectChapterRanges_VA)))
	{
		open = LevelIsOpen(candidate_level);
		L_0A2757 = open != 0u;
	}
	if (!L_0A2757)
	{
		if ((uint32_t)LevelSelectScreen_chapter(level_select_screen) == 7u)
			L_0A2757 = true;
		else
		{
			mission_menu_cursor_neighbour_index = x87_ftol(x87_round((double)(int32_t)chapter_level * 0.5));
			right_2 = right;
			if (right_2 == 0u)
			{
				if (left == 0u)
				{
					if (up == 0u)
					{
						if (down != 0u)
						{
							down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
							if (down_neighbour != chapter_level)
								neighbour_cell = down_neighbour;
						}
					}
					else
					{
						up_neighbour = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
						if (up_neighbour == chapter_level)
						{
							if (down != 0u)
							{
								down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (down_neighbour != chapter_level)
									neighbour_cell = down_neighbour;
							}
						}
						else
							neighbour_cell = up_neighbour;
					}
				}
				else
				{
					left_neighbour = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
					if (left_neighbour == chapter_level)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (down_neighbour != chapter_level)
									neighbour_cell = down_neighbour;
							}
						}
						else
						{
							up_neighbour = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
							if (up_neighbour == chapter_level)
							{
								if (down != 0u)
								{
									down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
									if (down_neighbour != chapter_level)
										neighbour_cell = down_neighbour;
								}
							}
							else
								neighbour_cell = up_neighbour;
						}
					}
					else
						neighbour_cell = left_neighbour;
				}
			}
			else
			{
				right_neighbour = LevelSelectCellNeighbours_right(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
				if (right_neighbour == chapter_level)
				{
					if (left == 0u)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (down_neighbour != chapter_level)
									neighbour_cell = down_neighbour;
							}
						}
						else
						{
							up_neighbour = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
							if (up_neighbour == chapter_level)
							{
								if (down != 0u)
								{
									down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
									if (down_neighbour != chapter_level)
										neighbour_cell = down_neighbour;
								}
							}
							else
								neighbour_cell = up_neighbour;
						}
					}
					else
					{
						left_neighbour = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
						if (left_neighbour == chapter_level)
						{
							if (up == 0u)
							{
								if (down != 0u)
								{
									down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
									if (down_neighbour != chapter_level)
										neighbour_cell = down_neighbour;
								}
							}
							else
							{
								up_neighbour = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
								if (up_neighbour == chapter_level)
								{
									if (down != 0u)
									{
										down_neighbour = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(mission_menu_cursor_neighbour_index));
										if (down_neighbour != chapter_level)
											neighbour_cell = down_neighbour;
									}
								}
								else
									neighbour_cell = up_neighbour;
							}
						}
						else
							neighbour_cell = left_neighbour;
					}
				}
				else
					neighbour_cell = right_neighbour;
			}
			chapter = LevelSelectScreen_chapter(level_select_screen);
			chapter_level = neighbour_cell * 2u;
			neighbour_level = ChapterLevelRange_first_level(LevelSelectChapterRanges(chapter)) + chapter_level;
			if ((int32_t)chapter_level < ChapterLevelRange_level_count(LevelSelectChapterRanges(chapter)))
			{
				open = LevelIsOpen(neighbour_level);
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
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
						else
						{
							fallback_cell = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(neighbour_cell));
							if (fallback_cell != chapter_level)
								neighbour_cell = fallback_cell;
							else if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
					}
					else
					{
						fallback_cell = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(neighbour_cell));
						if (fallback_cell != chapter_level)
							neighbour_cell = fallback_cell;
						else if (up == 0u)
						{
							if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
						else
						{
							fallback_cell = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(neighbour_cell));
							if (fallback_cell != chapter_level)
								neighbour_cell = fallback_cell;
							else if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
					}
				}
				else
				{
					fallback_cell = LevelSelectCellNeighbours_right(MissionMenuCursorNeighbours(neighbour_cell));
					if (fallback_cell != chapter_level)
						neighbour_cell = fallback_cell;
					else if (left == 0u)
					{
						if (up == 0u)
						{
							if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
						else
						{
							fallback_cell = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(neighbour_cell));
							if (fallback_cell != chapter_level)
								neighbour_cell = fallback_cell;
							else if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
					}
					else
					{
						fallback_cell = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(neighbour_cell));
						if (fallback_cell != chapter_level)
							neighbour_cell = fallback_cell;
						else if (up == 0u)
						{
							if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
						else
						{
							fallback_cell = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(neighbour_cell));
							if (fallback_cell != chapter_level)
								neighbour_cell = fallback_cell;
							else if (down != 0u)
							{
								fallback_cell = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(neighbour_cell));
								if (fallback_cell != chapter_level)
									neighbour_cell = fallback_cell;
							}
						}
					}
				}
				eax = (uint32_t)LevelSelectScreen_chapter(level_select_screen) << 3;
				chapter_level = neighbour_cell * 2u;
				neighbour_level_2 = MEM32(eax + LevelSelectChapterRanges_VA) + chapter_level;
			}
			if (L_0A2732 || (int32_t)chapter_level < (int32_t)MEM32(eax + ChapterLevelRange_level_count_VA(LevelSelectChapterRanges_VA)))
			{
				if (!L_0A2732)
				{
					eax = LevelIsOpen(neighbour_level_2);
					if (eax == 0u)
						return eax;
				}
				selected = MissionMenuItemIsSelected(LevelSelectScreen_cells(level_select_screen)[(int32_t)neighbour_cell]);
				chapter_level += selected;
				chapter_level_2 = chapter_level;
				candidate_level = ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen))) + chapter_level;
				L_0A2757 = true;
			}
			if (!L_0A2757)
				return eax;
		}
	}
	if (L_0A2757)
	{
		if ((int32_t)chapter_level <= -1 || chapter_level == (uint32_t)LevelSelectScreen_selected(level_select_screen))
		{
			eax = MissionMenuElementStartPulse(Screen_rect(level_select_screen)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)chapter_level_2 * -0.5))))]);
			return eax;
		}
		index = chapter_level;
		MenuListSetSelectedIndex(level_select_screen, own_handle_2, index);
		candidate_level &= ~1u;
		open = LevelIsOpen(candidate_level);
		if (open == 0u)
		{
			visible = 0u;
			select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
		}
		else
		{
			open = LevelIsOpen(candidate_level + 1u);
			if (open == 0u)
			{
				visible = 0u;
				select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
				ScreenElementSetVisible(select_prompt, visible, &ignored, &ignored_2);
				eax = MissionMenuElementStartPulse(Screen_rect(level_select_screen)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)chapter_level_2 * -0.5))))]);
				return eax;
			}
			visible = 1u;
			select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
		}
		ScreenElementSetVisible(select_prompt, visible, &ignored, &ignored_2);
		eax = MissionMenuElementStartPulse(Screen_rect(level_select_screen)[(int32_t)((uint32_t)(0x59u - x87_ftol(x87_round((double)(int32_t)chapter_level_2 * -0.5))))]);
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
	uint32_t cell_first_level = 0, chapter_switch = 0, eax = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_select_screen_2 = 0, move_left = 0, move_right = 0, move_up = 0, object_handle = 0, open = 0, opened = 0, own_handle_2 = 0, pad0_left_x_pressed = 0, pad0_left_y_pressed = 0, pad1_left_x_pressed = 0, pad1_left_y_pressed = 0, pad2_left_x_pressed = 0, pad2_left_y_pressed = 0, pad3_left_x_pressed = 0, pad3_left_y_pressed = 0, pad_port = 0, port = 0, port_2 = 0, pressed = 0, selected = 0, start_port = 0, time_2 = 0, vc_pad_offset = 0, x_pressed = 0, y_pressed = 0;
	uint32_t port_3 = 0, stack_C = 0, stack = 0, stack_24 = 0, select_prompt = 0, time_3 = 0, own_handle_4 = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	frame = g_esp;
	local = (MissionSelectMenuUpdate_Locals *)XBOX_PTR(frame);
	own_handle_4 = own_handle;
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
						MenuConfirmSoundAsked = 1u;
						open = LevelIsOpen((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2));
						if (open == 0u)
						{
							g_esp = g_esp + 4u;
							return;
						}
						LevelSetCurrent((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2));
						ScreenSetActive(own_handle_2, 0u);
						ScreenSetActive(Screen_parent(level_select_screen_2), 1u);
						pressed = AnyPadStartOrAPressed(frame);
						if (pressed == 0u)
						{
							eax = Screen_port(level_select_screen_2);
							if ((int32_t)eax >= 0)
							{
								eax = eax * 0x210u;
								if (MEM32(eax + vcPad_pressed_b_VA(vcPads_VA)) != 0u)
								{
									LevelSelectScreen_cancelled(level_select_screen_2) = 1u;
									MenuCancelSoundAsked = 1u;
									MenuPlayer1PadWatched = 0u;
									g_esp = g_esp + 4u;
									return;
								}
								zero = MEM32(eax + vcPad_pressed_back_VA(vcPads_VA)) == 0u;
								if (zero == 0u)
								{
									LevelSelectScreen_cancelled(level_select_screen_2) = 1u;
									MenuCancelSoundAsked = 1u;
									MenuPlayer1PadWatched = 0u;
								}
								g_esp = g_esp + 4u;
								return;
							}
							if (vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u)
							{
								LevelSelectScreen_cancelled(level_select_screen_2) = 1u;
								MenuCancelSoundAsked = 1u;
								MenuPlayer1PadWatched = 0u;
							}
							else
							{
								zero = vcPad_pressed_back(vcPads(3)) == 0u;
								if (zero == 0u)
								{
									LevelSelectScreen_cancelled(level_select_screen_2) = 1u;
									MenuCancelSoundAsked = 1u;
									MenuPlayer1PadWatched = 0u;
									g_esp = g_esp + 4u;
									return;
								}
							}
							g_esp = g_esp + 4u;
							return;
						}
						start_port = local->at_0;
						LevelSelectScreen_confirmed(level_select_screen_2) = 1u;
						Screen_start_port(level_select_screen_2) = start_port;
						MenuPlayer1PadWatched = 1u;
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
							pad3_left_y_pressed = vcPad_pressed_left_y(vcPads(3));
							pad2_left_y_pressed = vcPad_pressed_left_y(vcPads(2));
							pad1_left_y_pressed = vcPad_pressed_left_y(vcPads(1));
							pad0_left_y_pressed = vcPad_pressed_left_y(vcPads(0));
							if ((int32_t)port_2 < 0)
							{
								if (vcPad_pressed_up(vcPads(0)) != 0u || (pad0_left_y_pressed != 0u && (double)vcPad_left_y(vcPads(0)) > 0.0f) || vcPad_pressed_up(vcPads(1)) != 0u || (pad1_left_y_pressed != 0u && (double)vcPad_left_y(vcPads(1)) > 0.0f) || vcPad_pressed_up(vcPads(2)) != 0u || (pad2_left_y_pressed != 0u && (double)vcPad_left_y(vcPads(2)) > 0.0f) || vcPad_pressed_up(vcPads(3)) != 0u)
									stack_C = 1u;
								else if (pad3_left_y_pressed == 0u)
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
								if (vcPad_pressed_down(vcPads(0)) != 0u || (pad0_left_y_pressed != 0u && (double)vcPad_left_y(vcPads(0)) < 0.0f) || vcPad_pressed_down(vcPads(1)) != 0u || (pad1_left_y_pressed != 0u && (double)vcPad_left_y(vcPads(1)) < 0.0f) || vcPad_pressed_down(vcPads(2)) != 0u || (pad2_left_y_pressed != 0u && (double)vcPad_left_y(vcPads(2)) < 0.0f) || vcPad_pressed_down(vcPads(3)) != 0u)
									stack = 1u;
								else if (pad3_left_y_pressed == 0u)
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
							pad3_left_x_pressed = vcPad_pressed_left_x(vcPads(3));
							pad2_left_x_pressed = vcPad_pressed_left_x(vcPads(2));
							pad1_left_x_pressed = vcPad_pressed_left_x(vcPads(1));
							pad0_left_x_pressed = vcPad_pressed_left_x(vcPads(0));
							if ((int32_t)port_2 < 0)
							{
								if (vcPad_pressed_right(vcPads(0)) != 0u || (pad0_left_x_pressed != 0u && (double)vcPad_left_x(vcPads(0)) > 0.0f) || vcPad_pressed_right(vcPads(1)) != 0u || (pad1_left_x_pressed != 0u && (double)vcPad_left_x(vcPads(1)) > 0.0f) || vcPad_pressed_right(vcPads(2)) != 0u || (pad2_left_x_pressed != 0u && (double)vcPad_left_x(vcPads(2)) > 0.0f) || vcPad_pressed_right(vcPads(3)) != 0u)
									move_right = 1u;
								else if (pad3_left_x_pressed == 0u)
									move_right = 0u;
								else
								{
									f0 = (double)vcPad_left_x(vcPads(3));
									if (f0 > 0.0f)
										move_right = 1u;
									else
										move_right = 0u;
								}
							}
							else
							{
								vc_pad_offset = port_2 * 0x210u;
								if (MEM32(vc_pad_offset + vcPad_pressed_right_VA(vcPads_VA)) != 0u)
									move_right = 1u;
								else if (MEM32(vc_pad_offset + vcPad_pressed_left_x_VA(vcPads_VA)) == 0u)
									move_right = 0u;
								else
								{
									f0 = FLOAT_AT(vc_pad_offset + vcPads_VA);
									if (f0 > 0.0f)
										move_right = 1u;
									else
										move_right = 0u;
								}
							}
							eax = port_3;
							if ((int32_t)eax < 0)
							{
								if (vcPad_pressed_left(vcPads(0)) != 0u || (pad0_left_x_pressed != 0u && (double)vcPad_left_x(vcPads(0)) < 0.0f) || vcPad_pressed_left(vcPads(1)) != 0u || (pad1_left_x_pressed != 0u && (double)vcPad_left_x(vcPads(1)) < 0.0f) || vcPad_pressed_left(vcPads(2)) != 0u || (pad2_left_x_pressed != 0u && (double)vcPad_left_x(vcPads(2)) < 0.0f) || vcPad_pressed_left(vcPads(3)) != 0u)
									move_left = 1u;
								else if (pad3_left_x_pressed == 0u)
									move_left = 0u;
								else
								{
									f0 = (double)vcPad_left_x(vcPads(3));
									if (f0 < 0.0f)
										move_left = 1u;
									else
										move_left = 0u;
								}
							}
							else
							{
								eax = eax * 0x210u;
								if (MEM32(eax + vcPad_pressed_left_VA(vcPads_VA)) != 0u)
									move_left = 1u;
								else if (MEM32(eax + vcPad_pressed_left_x_VA(vcPads_VA)) == 0u)
									move_left = 0u;
								else
								{
									f0 = FLOAT_AT(eax + vcPads_VA);
									if (f0 < 0.0f)
										move_left = 1u;
									else
										move_left = 0u;
								}
							}
							move_up = stack_C;
							if (move_up != 0u || stack != 0u || move_right != 0u || move_left != 0u)
								LevelSelectScreen_hold_time(level_select_screen_2) = time_3 + 0x1EFu;
							if (time_3 <= LevelSelectScreen_hold_time(level_select_screen_2))
							{
								if (move_up != 0u || stack != 0u)
									MenuCursorSoundAsked = 1u;
								else if (move_left != 0u || move_right != 0u)
									MenuCursorSoundAsked = 1u;
							}
							else if (move_up != 0u || stack != 0u)
								MenuCursorSoundAsked = 1u;
							else if (move_right != 0u)
							{
								if (move_left != 0u || move_right != 0u)
									MenuCursorSoundAsked = 1u;
							}
							else if (move_left != 0u)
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
								pad_port = port_3;
								move_left = 0u;
								if ((int32_t)pad_port < 0)
								{
									if (vcPadReading_down(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_y(vcPads(0)) < 0.0f || vcPadReading_down(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_y(vcPads(1)) < 0.0f || vcPadReading_down(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_y(vcPads(2)) < 0.0f || vcPadReading_down(vcPad_read_before_VA(vcPads(3))) != 0u)
										stack = 1u;
									else
									{
										f0 = (double)vcPad_left_y(vcPads(3));
										stack = 0u;
										if (f0 < 0.0f)
											stack = 1u;
									}
								}
								else
								{
									vc_pad_offset = pad_port * 0x210u;
									if (MEM8(vc_pad_offset + vcPadReading_down_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										stack = 1u;
									else
									{
										f0 = FLOAT_AT(vc_pad_offset + vcPad_left_y_VA(vcPads_VA));
										stack = 0u;
										if (f0 < 0.0f)
											stack = 1u;
									}
								}
								if ((int32_t)pad_port < 0)
								{
									if (vcPadReading_right(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_x(vcPads(0)) > 0.0f || vcPadReading_right(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_x(vcPads(1)) > 0.0f || vcPadReading_right(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_x(vcPads(2)) > 0.0f || vcPadReading_right(vcPad_read_before_VA(vcPads(3))) != 0u)
										move_right = 1u;
									else
									{
										f0 = (double)vcPad_left_x(vcPads(3));
										if (f0 > 0.0f)
											move_right = 1u;
										else
											move_right = 0u;
									}
								}
								else
								{
									vc_pad_offset = pad_port * 0x210u;
									if (MEM8(vc_pad_offset + vcPadReading_right_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										move_right = 1u;
									else
									{
										f0 = FLOAT_AT(vc_pad_offset + vcPads_VA);
										if (f0 > 0.0f)
											move_right = 1u;
										else
											move_right = 0u;
									}
								}
								if ((int32_t)pad_port < 0)
								{
									if (vcPadReading_left(vcPad_read_before_VA(vcPads(0))) != 0u || (double)vcPad_left_x(vcPads(0)) < 0.0f || vcPadReading_left(vcPad_read_before_VA(vcPads(1))) != 0u || (double)vcPad_left_x(vcPads(1)) < 0.0f || vcPadReading_left(vcPad_read_before_VA(vcPads(2))) != 0u || (double)vcPad_left_x(vcPads(2)) < 0.0f || vcPadReading_left(vcPad_read_before_VA(vcPads(3))) != 0u)
										move_left = 1u;
									else
									{
										f0 = (double)vcPad_left_x(vcPads(3));
										if (f0 < 0.0f)
											move_left = 1u;
									}
								}
								else
								{
									vc_pad_offset = pad_port * 0x210u;
									if (MEM8(vc_pad_offset + vcPadReading_left_VA(vcPad_read_before_VA(vcPads_VA))) != 0u)
										move_left = 1u;
									else
									{
										f0 = FLOAT_AT(vc_pad_offset + vcPads_VA);
										if (f0 < 0.0f)
											move_left = 1u;
									}
								}
								LevelSelectScreen_hold_time(level_select_screen_2) = time_3 + 0x1EFu;
								move_up = stack_C;
								if (move_up != 0u || stack != 0u)
									MenuCursorSoundAsked = 1u;
								else if (move_left != 0u || move_right != 0u)
									MenuCursorSoundAsked = 1u;
							}
							chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen_2);
							if (chapter_switch != 0u)
							{
								pressed = ChapterSwitchScreenGetRightTrigger(chapter_switch);
								stack_24 = pressed;
								opened = ScreenGetOpenedFlag(LevelSelectScreen_chapter_switch(level_select_screen_2));
								LevelCycleUntilOpen(own_handle_4, level_select_screen_2, opened, stack_24);
							}
							MissionMenuCursorMove(own_handle_4, level_select_screen_2, move_left, move_right, stack_C, stack);
							cell_first_level = ((uint32_t)ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))) + LevelSelectScreen_selected(level_select_screen_2)) & ~1u;
							open = LevelIsOpen(cell_first_level);
							if (open == 0u)
							{
								stack_24 = 0u;
								select_prompt = LevelSelectScreen_select_prompt(level_select_screen_2);
							}
							else
							{
								open = LevelIsOpen(cell_first_level + 1u);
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
									MenuListSetSelectedIndex(level_select_screen_2, own_handle_4, selected - (x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5)) << 1));
									stack_24 = Screen_camera(level_select_screen_2);
									object_handle = vcObjectListGetNext(LevelSelectScreenToggleSounds_VA);
									vcSoundPlayAtPoint(object_handle, stack_24);
									g_esp = g_esp + 4u;
									return;
								}
								x_pressed = vcPad_pressed_x(vcPads(3));
							}
							else
								x_pressed = vcPad_pressed_x(vcPads(port));
							if (x_pressed == 0u)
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
									y_pressed = vcPad_pressed_y(vcPads(3));
								}
								else
									y_pressed = vcPad_pressed_y(vcPads(port));
								if (y_pressed == 0u)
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
							MenuListSetSelectedIndex(level_select_screen_2, own_handle_4, selected - (x87_ftol(x87_round((double)(int32_t)LevelSelectScreen_selected(level_select_screen_2) * -0.5)) << 1));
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
	uint32_t count = 0, frame = 0, i = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_log_screen = 0, mission_log_screen_handle = 0, text_number_2 = 0, texts_cursor = 0;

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
	texts_cursor = mission_log_screen + 0x124u;
	do
	{
		if (MissionLogScreen_count(mission_log_screen) <= (int32_t)i)
			MEM32(frame + i * 4u) = 0u;
		else
			MEM32(frame + i * 4u) = MEM32(texts_cursor);
		i++;
		texts_cursor += 4u;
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
	uint32_t bar_x_ptr = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, rect_bottom = 0, rect_right = 0, rect_top = 0, screen_handle_2 = 0, scroll_label = 0;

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
	rect_top = local->at_0[1];
	rect_right = local->at_0[2];
	rect_bottom = local->at_0[3];
	local->at_0[0] = local->at_0[0] + 0x3Bu;
	local->at_0[1] = rect_top + 2u;
	local->at_0[2] = rect_right - 0x83u;
	local->at_0[3] = rect_bottom + 0x10u;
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
	uint32_t header_x = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t header_x_2 = 0, screen_handle_2 = 0;
	double ignored64 = 0;

	screen_handle_2 = screen_handle;
	StringTableGet();
	vcSprite_width(ChapterSwitchScreenHeaderLeftSprite_VA) = 162.0;
	vcSprite_width(ChapterSwitchScreenHeaderRightSprite_VA) = 162.15f;
	header_x = ChapterSwitchScreen_bar_x(chapter_switch_screen) + 0x10u;
	header_x_2 = header_x;
	QuadDrawClipped(ChapterSwitchScreenHeaderLeftSprite_VA, float_to_bits((float)x87_round((double)(int32_t)header_x - 1.15f)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(chapter_switch_screen)), &ignored, &ignored_2, &ignored_3);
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
	ScreenDrawElements(screen_handle_2, header_x_2);
}

/* It updates the scroll offsets at +0x78 and +0x7C of a mission menu item based on the item's flag at
   +0x18 and its current offsets at +0x70 and +0x74, setting them to 0, 6, or -6 to bring the item within
   the 220-pixel boundary. */
void MissionMenuItemUpdateScrollOffsets(uint32_t menu_item)
{
	uint32_t element_flags = 0;

	element_flags = MEM8(ScreenElement_flags_VA(menu_item));
	MissionMenuElement_first_scroll_step(menu_item) = 0;
	MissionMenuElement_second_scroll_step(menu_item) = 0;
	if ((element_flags & 1u) == 0u)
	{
		if (MissionMenuElement_first_scroll(menu_item) < 0xDC)
			MissionMenuElement_first_scroll_step(menu_item) = 6;
		if (MissionMenuElement_second_scroll(menu_item) < 0xDC)
			MissionMenuElement_second_scroll_step(menu_item) = 6;
		return;
	}
	if (MissionMenuElement_selected(menu_item) == 0u)
	{
		if (MissionMenuElement_first_scroll(menu_item) > 0)
			MissionMenuElement_first_scroll_step(menu_item) = -6;
		if (MissionMenuElement_second_scroll(menu_item) >= 0xDC)
			return;
		MissionMenuElement_second_scroll_step(menu_item) = 6;
		return;
	}
	if (MissionMenuElement_second_scroll(menu_item) > 0)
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
	uint32_t eax = 0, first_scroll_step = 0, mission_menu_element = 0, pulse = 0, time_2 = 0, time_3 = 0;
	uint32_t t1 = 0, t2 = 0;
	double first_offset_x = 0, first_offset_y = 0, second_offset_x = 0, second_offset_y = 0, t3 = 0, t4 = 0, t5 = 0;

	mission_menu_element = object;
	pulse = MissionMenuElement_pulse(mission_menu_element);
	if (pulse <= 0u)
	{
		if (pulse == 0u)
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
			pulse = (uint8_t)(pulse + 1u);
			MissionMenuElement_pulse_time(mission_menu_element) = time_3;
			MissionMenuElement_pulse(mission_menu_element) = pulse;
			if (pulse > 6u)
			{
				MissionMenuElement_pulse(mission_menu_element) = 0u;
				MissionMenuElement_pulse_time(mission_menu_element) = time_3;
			}
		}
	}
	first_scroll_step = MissionMenuElement_first_scroll_step(mission_menu_element);
	if (first_scroll_step != 0u)
	{
		t1 = MissionMenuElement_first_scroll(mission_menu_element) + first_scroll_step;
		MissionMenuElement_first_scroll(mission_menu_element) = t1;
		if ((int32_t)t1 < 0)
		{
			MissionMenuElement_first_scroll(mission_menu_element) = 0;
			MissionMenuElement_first_scroll_step(mission_menu_element) = 0;
		}
		if (MissionMenuElement_first_scroll(mission_menu_element) > 0xDC)
		{
			MissionMenuElement_first_scroll(mission_menu_element) = 0xDC;
			MissionMenuElement_first_scroll_step(mission_menu_element) = 0;
		}
	}
	eax = MissionMenuElement_second_scroll_step(mission_menu_element);
	if (eax != 0u)
	{
		t2 = MissionMenuElement_second_scroll(mission_menu_element) + eax;
		MissionMenuElement_second_scroll(mission_menu_element) = t2;
		if ((int32_t)t2 < 0)
		{
			MissionMenuElement_second_scroll(mission_menu_element) = 0;
			MissionMenuElement_second_scroll_step(mission_menu_element) = 0;
		}
		if (MissionMenuElement_second_scroll(mission_menu_element) > 0xDC)
		{
			MissionMenuElement_second_scroll(mission_menu_element) = 0xDC;
			MissionMenuElement_second_scroll_step(mission_menu_element) = 0;
		}
	}
	if (MissionMenuElement_second_shown(mission_menu_element) == 0u)
		return eax;
	if ((MEM8(ScreenElement_flags_VA(mission_menu_element)) & 1u) == 0u)
	{
		first_offset_x = (double)MissionMenuElement_first_offset_x(mission_menu_element);
		MissionMenuElement_toggled(mission_menu_element) = 0u;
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
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t3, 0u);
		if (!(second_offset_y < t3))
			return eax;
		second_offset_y = x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) + 1.0);
		MissionMenuElement_second_offset_y(mission_menu_element) = (float)second_offset_y;
		return eax;
	}
	eax = (eax & ~0xFFu) | MissionMenuElement_toggled(mission_menu_element);
	if ((uint8_t)eax != 0u)
	{
		if ((uint8_t)eax != 1u)
			return eax;
		eax = 1u;
		if (MissionMenuElement_first_offset_x_BITS(mission_menu_element) != 0x40800000u)
		{
			eax = 0u;
			MissionMenuElement_first_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_x(mission_menu_element) + 1.0);
		}
		if (MissionMenuElement_first_offset_y_BITS(mission_menu_element) != 0x40800000u)
		{
			eax = 0u;
			MissionMenuElement_first_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_first_offset_y(mission_menu_element) + 1.0);
		}
		if (MissionMenuElement_second_offset_x_BITS(mission_menu_element) != 0xC0800000u)
		{
			eax = 0u;
			MissionMenuElement_second_offset_x(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_x(mission_menu_element) - 1.0);
		}
		if (MissionMenuElement_second_offset_y_BITS(mission_menu_element) != 0xC0800000u)
		{
			MissionMenuElement_second_offset_y(mission_menu_element) = (float)x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) - 1.0);
			return eax;
		}
		if (eax != 1u)
			return eax;
		MissionMenuElement_toggled(mission_menu_element) = 0u;
		return eax;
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
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t4, 0u);
	if (!(second_offset_y < t4))
		return eax;
	second_offset_y = x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) + 1.0);
	t5 = 6.0;
	MissionMenuElement_second_offset_y(mission_menu_element) = (float)second_offset_y;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t5, 1u);
	if (!(second_offset_y < t5))
	{
		MissionMenuElement_second_offset_y(mission_menu_element) = (float)6.0;
		return eax;
	}
	MissionMenuElement_second_offset_y(mission_menu_element) = (float)second_offset_y;
	return eax;
}

/* Initializes a MissionMenuScreenElement by calling ScreenElementInitialize, zeroing its fields, storing
   the parent's +0x18 and the passed argument, and installing the 0xE6B40 vtable pointer. */
void MissionMenuScreenElementConstruct(uint32_t handle, uint32_t mission_menu_element, uint32_t data, uint32_t entry, uint32_t time)
{
	uint32_t start_word = 0;
	uint32_t time_2 = 0, entry_2 = 0;

	entry_2 = entry;
	time_2 = time;
	ScreenElementInitialize(handle, data, 0u);
	MissionMenuElement_toggled(mission_menu_element) = 0u;
	MissionMenuElement_second_mark(mission_menu_element) = 0u;
	MissionMenuElement_first_mark(mission_menu_element) = 0u;
	start_word = ScreenElementStart_own(data);
	MissionMenuElement_first_colour(mission_menu_element) = 0xFFFFFFFFu;
	MissionMenuElement_second_colour(mission_menu_element) = 0xFFFFFFFFu;
	MissionMenuElement_first_scroll(mission_menu_element) = 0xDC;
	MissionMenuElement_second_scroll(mission_menu_element) = 0xDC;
	MissionMenuElement_selected(mission_menu_element) = 0u;
	MissionMenuElement_second_shown(mission_menu_element) = 0u;
	MissionMenuElement_blank_quad(mission_menu_element) = 0u;
	MissionMenuElement_first_picture(mission_menu_element) = 0u;
	MissionMenuElement_first_offset_x(mission_menu_element) = 0.0f;
	MissionMenuElement_first_offset_unused(mission_menu_element) = 0.0f;
	MissionMenuElement_first_offset_y(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_x(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_unused(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_y(mission_menu_element) = 0.0f;
	MissionMenuElement_first_scroll_step(mission_menu_element) = 0;
	MissionMenuElement_second_scroll_step(mission_menu_element) = 0;
	MissionMenuElement_start_word(mission_menu_element) = start_word;
	MissionMenuElement_pulse(mission_menu_element) = 1u;
	MissionMenuElement_pulse_time(mission_menu_element) = time_2;
	MEM32(entry_2 + 8u) = MissionMenuScreenElementUpdate_VA;
}

/* Draws a MissionMenuScreenElement by calling QuadDrawClipped for its quads and UiElementSetColor for
   its draw state, using the element's position, size and color fields. */
uint32_t MissionMenuScreenElementDraw(uint32_t edx, uint32_t object, uint32_t edi)
{
	bool L_0E6F04 = false, L_0E713A = false, L_0E7144 = false, L_0E7148 = false, L_0E71C4 = false, L_0E7240 = false, L_0E74F0 = false;
	uint32_t eax = 0, first_picture = 0, first_x_bits = 0, first_x_bits_2 = 0, first_y_bits = 0, first_y_bits_2 = 0, frame = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pulse_bits = 0, rect_left = 0, rect_top = 0, second_picture = 0, second_x_bits = 0, second_y_bits = 0, selected = 0;
	uint32_t stack_20 = 0, stack_2C = 0, saved_edi = 0;
	float stack = 0, stack_10 = 0, stack_14 = 0, stack_1C = 0, stack_24 = 0, stack_28 = 0;
	uint64_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 8u;
	frame = g_esp;
	rect_left = ScreenElement_rect(object)[0];
	rect_top = ScreenElement_rect(object)[1];
	saved_edi = edi;
	stack_1C = (float)x87_round((double)(int32_t)rect_left + (double)MissionMenuElement_first_offset_x(object));
	f0 = (double)(int32_t)rect_top;
	stack_20 = rect_left + 8u;
	selected = MissionMenuElement_selected(object);
	stack_14 = (float)x87_round(f0 + (double)MissionMenuElement_first_offset_y(object));
	stack_10 = (float)x87_round((double)(int32_t)stack_20 + (double)MissionMenuElement_second_offset_x(object));
	stack = (float)x87_round((double)(int32_t)(rect_top + 8u) + (double)MissionMenuElement_second_offset_y(object));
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
			first_y_bits = float_to_bits(stack_14);
			first_x_bits_2 = float_to_bits(stack_1C);
			MEM32(frame + 4u) = first_y_bits;
			MEM32(frame) = first_x_bits_2;
			QuadDrawClipped(first_picture, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
			UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, MissionMenuElement_first_colour(object));
			QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, first_x_bits_2, first_y_bits, &ignored, &ignored_2, &edx);
			if (MissionMenuElement_second_shown(object) != 0u || (MEM8(ScreenElement_flags_VA(object)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
			{
				edx = MissionMenuElementColourBlue & 0xFFu;
				MEM32(frame + 4u) = ((((((uint32_t)MissionMenuElement_first_scroll(object) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx;
				MEM32(frame) = MissionMenuElementGUIMainMenuSprite_VA;
				UiElementSetColor(MEM32(frame), MEM32(frame + 4u));
				QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, first_x_bits_2, first_y_bits, &ignored, &ignored_2, &edx);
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
			second_y_bits = float_to_bits(stack);
			second_x_bits = float_to_bits(stack_10);
			MEM32(frame + 4u) = second_y_bits;
			MEM32(frame) = second_x_bits;
			QuadDrawClipped(eax, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &edx);
			if ((uint32_t)MenuHighlightOn == 0u || (MEM8(ScreenElement_flags_VA(object)) & 1u) == 0u)
				MEM32(frame + 4u) = MissionMenuElement_second_colour(object);
			else
			{
				f0 = (double)(int32_t)MissionMenuElement_pulse(object);
				stack_24 = (float)x87_round(f0 - 4.0);
				stack_20 = float_to_bits((float)f0);
				pulse_bits = stack_20;
				stack_2C = pulse_bits;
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
							g_ecx = pulse_bits;
							g_edx = edx;
							x86_call(crt_floor, 0x000E7403u, 3, MEM32(frame), MEM32(frame + 4u), saved_edi);
							f0_2 = x87_pop();
							t1 = x87_ftol(f0_2);
							edx = t1 >> 32;
							UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, (t1 << 24) | 0x4FBEF2u);
							MEMF(frame + 4u) = (float)x87_round(stack - x87_float(stack_2C));
							MEMF(frame) = (float)x87_round(stack_10 - x87_float(stack_2C));
							QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &pulse_bits, &edx);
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
			QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, second_x_bits, second_y_bits, &ignored, &ignored_2, &ignored_3);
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
				QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, second_x_bits, second_y_bits, &ignored, &ignored_2, &ignored_3);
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
				second_y_bits = float_to_bits(stack);
				second_x_bits = float_to_bits(stack_10);
				MEM32(frame + 4u) = second_y_bits;
				MEM32(frame) = second_x_bits;
				QuadDrawClipped(second_picture, MEM32(frame), MEM32(frame + 4u), &ignored, &ignored_2, &ignored_3);
				UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, MissionMenuElement_second_colour(object));
				QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, second_x_bits, second_y_bits, &ignored, &ignored_2, &ignored_3);
				edx = MissionMenuElementColourBlue & 0xFFu;
				UiElementSetColor(MissionMenuElementGUIMainMenuSprite_VA, ((((((uint32_t)MissionMenuElement_second_scroll(object) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx);
				QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, second_x_bits, second_y_bits, &ignored, &ignored_2, &edx);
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
		first_x_bits = float_to_bits(stack_1C);
		first_y_bits_2 = float_to_bits(stack_14);
		if (first_picture != 0u)
		{
			MEM32(frame + 4u) = first_y_bits_2;
			MEM32(frame) = first_x_bits;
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
					pulse_bits = stack_20;
					stack_2C = pulse_bits;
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
								g_ecx = pulse_bits;
								g_edx = edx;
								x86_call(crt_floor, 0x000E70B4u, 3, MEM32(frame), MEM32(frame + 4u), saved_edi);
								f0_2 = x87_pop();
								t2 = x87_ftol(f0_2);
								edx = t2 >> 32;
								UiElementSetColor(MissionMenuElementGUIMissionMenuSprite_VA, (t2 << 24) | 0x4FBEF2u);
								MEMF(frame + 4u) = (float)x87_round(stack_14 - x87_float(stack_2C));
								MEMF(frame) = (float)x87_round(stack_1C - x87_float(stack_2C));
								QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, MEM32(frame), MEM32(frame + 4u), &ignored, &pulse_bits, &edx);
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
			QuadDrawClipped(MissionMenuElementGUIMissionMenuSprite_VA, first_x_bits, first_y_bits_2, &ignored, &ignored_2, &ignored_3);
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
			QuadDrawClipped(MissionMenuElementGUIMainMenuSprite_VA, first_x_bits, first_y_bits_2, &ignored, &ignored_2, &ignored_3);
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
	MissionMenuElement_first_offset_unused(mission_menu_element) = 0.0f;
	MissionMenuElement_first_offset_y(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_x(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_unused(mission_menu_element) = 0.0f;
	MissionMenuElement_second_offset_y(mission_menu_element) = 0.0f;
	ScreenElementSendDeselect(mission_menu_element_handle, mission_menu_element_handle);
}

/* Resolves the handle or GameObjectLastObject for the sentinel and returns whether +0x34 is nonzero. */
uint32_t MissionMenuItemIsSelected(uint32_t element_handle)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
		zero = MissionMenuElement_selected(mission_menu_element) == 0u;
		return zero == 0u;
	}
	zero = MissionMenuElement_selected(GameObjectLastObject) == 0u;
	return zero == 0u;
}

/* Sets the colour a mission item draws one of its two tiles in: with a nonzero second argument the first
   tile's (+0x3C), with zero the second's (+0x40); LevelSelectScreenShowLevel sets white for the levels
   open. */
void MissionMenuItemSetColour(uint32_t element_handle, uint32_t item, uint32_t colour)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
	if (item == 0u)
	{
		MissionMenuElement_second_colour(mission_menu_element) = colour;
		return;
	}
	MissionMenuElement_first_colour(mission_menu_element) = colour;
}

/* The tail of MissionMenuItemSetColour for the second tile: stores the colour in the item's +0x40. */
void MissionMenuItemSetColourTail(uint32_t mission_menu_element, uint32_t colour)
{
	MissionMenuElement_second_colour(mission_menu_element) = colour;
}

/* Sets whether a mission item shows the mark of a level finished on one of its two tiles: the first's
   (+0x60) with a zero second argument, the second's (+0x64) with a nonzero one;
   LevelSelectScreenShowLevel sets it for each level LevelIsFinished. */
void MissionMenuItemSetFinishedMark(uint32_t element_handle, uint32_t item, uint32_t mark)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
	if (item != 0u)
	{
		MissionMenuElement_second_mark(mission_menu_element) = mark;
		return;
	}
	MissionMenuElement_first_mark(mission_menu_element) = mark;
}

/* Sets the word at +0x80 of a MissionMenuElement: LevelSelectScreenShowLevel sets it to 1 for a closed
   level of the group 7, and MissionMenuScreenElementDraw then draws the item's quad (the MainMenu sprite
   in the item's colour) even when it has no picture (+0x2C). */
void MissionMenuItemSetPlaceholder(uint32_t element_handle, uint32_t shown)
{
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
		MissionMenuElement_blank_quad(mission_menu_element) = shown;
		return;
	}
	MissionMenuElement_blank_quad(GameObjectLastObject) = shown;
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
