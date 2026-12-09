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
	uint32_t award_2 = 0, design = 0, eax = 0, ebp = 0, ecx = 0, edi = 0, esi = 0, level_index = 0;
	uint32_t saved_level = 0, saved_paint_design = 0;

	saved_paint_design = paint_design;
	saved_level = level;
	award_2 = award;
	award = award_2;
	eax = AwardRankIncrement(award);
	ebp = eax;
	if (ebp == 0u)
	{
		eax = ebp;
		return eax;
	}
	if ((uint32_t)MissionUnlockCount == 8u)
	{
		eax = 0u;
		return eax;
	}
	edi = saved_paint_design;
	if (edi != 0xFFFFFFFFu)
	{
		design = edi;
		eax = PaintDesignIsEarned(design);
		if (eax != 0u)
			edi = 0xFFFFFFFFu;
		else
		{
			design = edi;
			PaintDesignEarn(design);
		}
	}
	esi = saved_level;
	if (esi == 0xFFFFFFFFu)
	{
		ecx = MissionUnlockCount;
		eax = (ecx * 3u) << 2;
		MEM32(eax + MissionUnlocks_VA) = award_2;
		MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
		MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi;
		MissionUnlockCount = ecx + 1u;
		eax = ebp;
		return eax;
	}
	level_index = esi;
	eax = LevelIsUnlocked(level_index);
	if (eax != 0u)
	{
		esi = 0xFFFFFFFFu;
		ecx = MissionUnlockCount;
		eax = (ecx * 3u) << 2;
		MEM32(eax + MissionUnlocks_VA) = award_2;
		MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
		MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi;
		MissionUnlockCount = ecx + 1u;
		eax = ebp;
		return eax;
	}
	level_index = esi;
	LevelFinishMark(level_index);
	ecx = MissionUnlockCount;
	eax = (ecx * 3u) << 2;
	MEM32(eax + MissionUnlocks_VA) = award_2;
	MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
	MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi;
	MissionUnlockCount = ecx + 1u;
	eax = ebp;
	return eax;
}

/* Checks each AwardRank against LevelGetCurrent, LevelIsOpen, StatsGetValue, AwardRankIncrement and
   LevelGroupCompletedCountMinimum progress, queues the newly unlocked award entries into the 0x2B5E00
   table, and hands them to AwardGrant, earning paint designs with PaintDesignEarn when
   PaintDesignIsEarned says they are not held. */
uint32_t AwardCheckUnlocks(void)
{
	uint16_t ebp = 0, edi = 0, esi = 0, value = 0;
	uint32_t award = 0, design = 0, eax = 0, ebx = 0, ecx = 0, edi_2 = 0, esi_2 = 0, level = 0, level_2 = 0, level_index = 0, paint_design = 0, player_index = 0, stat_index = 0, unlock = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	uint32_t jump_target = 0;

	eax = MissionCompleted;
	ebx = 0u;
	MissionUnlockCount = 0u;
	if (eax == 0u)
		return eax;
	eax = LevelGetCurrent();
	level_index = eax;
	eax = LevelGroupCompletedCountIncrement(level_index);
	player_index = ebx;
	esi = (uint16_t)eax;
	eax = VeritechChoiceOfPlayer(player_index);
	unlock = eax;
	SavedGameRecordVeritechUsed(unlock);
	eax = LevelGetCurrent();
	eax--;
	if (eax <= 0x30u)
	{
		jump_target = MEM32(MEM8(eax + 0x184FCu) * 4u + 0x184D0u);
		switch (jump_target)
		{
		case 0x0180B1u:
			value = 1u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				stack = 0xFFFFFFFFu;
				stack_14 = 0xFFFFFFFFu;
				stack_18 = 0x12u;
				award = stack_18;
				paint_design = stack_14;
				level_2 = stack;
				AwardGrant(award, paint_design, level_2);
			}
			break;
		case 0x0180CEu:
			stack = 0xFFFFFFFFu;
			stack_14 = 3u;
			stack_18 = ebx;
			award = stack_18;
			paint_design = stack_14;
			level_2 = stack;
			AwardGrant(award, paint_design, level_2);
			break;
		case 0x0180D8u:
			value = 2u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				level_2 = 0xFFFFFFFFu;
				paint_design = 0xFFFFFFFFu;
				award = 0x12u;
				AwardGrant(award, paint_design, level_2);
			}
			stack = 0xFFFFFFFFu;
			stack_14 = 0xFFFFFFFFu;
			stack_18 = 5u;
			award = stack_18;
			paint_design = stack_14;
			level_2 = stack;
			AwardGrant(award, paint_design, level_2);
			break;
		case 0x0180FFu:
			value = 3u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				level = 0x1Eu;
				eax = LevelIsOpen(level);
				if (eax != 0u)
				{
					level_2 = 0xFFFFFFFFu;
					paint_design = 0xFFFFFFFFu;
					award = 0x12u;
					AwardGrant(award, paint_design, level_2);
				}
			}
			stack = 0xFFFFFFFFu;
			stack_14 = 4u;
			stack_18 = 1u;
			award = stack_18;
			paint_design = stack_14;
			level_2 = stack;
			AwardGrant(award, paint_design, level_2);
			break;
		case 0x018134u:
			value = 4u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				stack = 0xFFFFFFFFu;
				stack_14 = 0xFFFFFFFFu;
				stack_18 = 0x12u;
				award = stack_18;
				paint_design = stack_14;
				level_2 = stack;
				AwardGrant(award, paint_design, level_2);
			}
			break;
		case 0x018151u:
			award = 0xCu;
			eax = AwardRank(award);
			edi = (uint16_t)eax;
			if ((int32_t)(((int16_t)edi + 1u) * 3u) <= (int32_t)(int16_t)esi)
			{
				level_2 = 0xFFFFFFFFu;
				paint_design = 0xFFFFFFFFu;
				award = 0xCu;
				eax = AwardGrant(award, paint_design, level_2);
				if (eax != 0u && (uint16_t)edi == 2u)
				{
					stack = 0x49u;
					stack_14 = 7u;
					stack_18 = 0xDu;
					award = stack_18;
					paint_design = stack_14;
					level_2 = stack;
					AwardGrant(award, paint_design, level_2);
				}
			}
			break;
		case 0x018193u:
			stack = 0x43u;
			stack_14 = 0xFFFFFFFFu;
			stack_18 = 0xBu;
			award = stack_18;
			paint_design = stack_14;
			level_2 = stack;
			AwardGrant(award, paint_design, level_2);
			break;
		case 0x01819Bu:
			value = 5u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				level_2 = 0xFFFFFFFFu;
				paint_design = 0xFFFFFFFFu;
				award = 0x12u;
				AwardGrant(award, paint_design, level_2);
			}
			stack = 0xFFFFFFFFu;
			stack_14 = 9u;
			stack_18 = 0xFu;
			award = stack_18;
			paint_design = stack_14;
			level_2 = stack;
			AwardGrant(award, paint_design, level_2);
			break;
		case 0x0181BFu:
			player_index = ebx;
			eax = VeritechChoiceOfPlayer(player_index);
			if (eax == 1u)
			{
				stack = 0x41u;
				stack_14 = 6u;
				stack_18 = 0xAu;
				award = stack_18;
				paint_design = stack_14;
				level_2 = stack;
				AwardGrant(award, paint_design, level_2);
			}
			break;
		case 0x0181D5u:
			eax = LevelGetCurrent();
			level_index = eax;
			eax = LevelGroupCompletedCountGet(level_index);
			award = 0x11u;
			esi = (uint16_t)eax;
			eax = AwardRank(award);
			if ((int32_t)(((int16_t)eax + 1u) * 3u) <= (int32_t)(int16_t)esi)
			{
				stack = 0x3Fu;
				stack_14 = 0xAu;
				stack_18 = 0x11u;
				award = stack_18;
				paint_design = stack_14;
				level_2 = stack;
				AwardGrant(award, paint_design, level_2);
			}
			break;
		case 0x018208u:
			break;
		}
	}
	award = 2u;
	eax = AwardRank(award);
	stat_index = 0xDu;
	esi = (uint16_t)eax;
	eax = StatsGetValue(stat_index);
	if ((int32_t)(((int16_t)esi + 1u) * 0x64u) <= (int32_t)eax)
	{
		award = 2u;
		eax = AwardRankIncrement(award);
		if (eax != ebx)
		{
			ecx = MissionUnlockCount;
			if (ecx != 8u)
			{
				eax = (ecx * 3u) << 2;
				MEM32(eax + MissionUnlocks_VA) = 2u;
				MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
				MissionUnlockCount = ecx + 1u;
				if ((uint16_t)esi == 2u)
				{
					level_2 = 0x47u;
					paint_design = 5u;
					award = 3u;
					AwardGrant(award, paint_design, level_2);
				}
			}
		}
	}
	award = 4u;
	eax = AwardRank(award);
	esi = (uint16_t)eax;
	eax = LevelGroupCompletedCountMinimum();
	if ((int32_t)((int16_t)esi * 2u + 2u) <= (int32_t)eax)
	{
		award = 4u;
		esi_2 = 0x3Du;
		eax = AwardRankIncrement(award);
		if (eax != 0u && (uint32_t)MissionUnlockCount != 8u)
		{
			level_index = esi_2;
			eax = LevelIsUnlocked(level_index);
			if (eax != 0u)
				esi_2 = 0xFFFFFFFFu;
			else
			{
				level_index = esi_2;
				LevelFinishMark(level_index);
			}
			ecx = MissionUnlockCount;
			eax = (ecx * 3u) << 2;
			MEM32(eax + MissionUnlocks_VA) = 4u;
			MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
			MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi_2;
			MissionUnlockCount = ecx + 1u;
		}
	}
	ebp = 6u;
	award = 6u;
	eax = AwardRank(award);
	edi_2 = 0x32u;
	esi = (uint16_t)eax;
	if ((uint16_t)esi == 3u)
	{
		ebp = 7u;
		award = 7u;
		eax = AwardRank(award);
		edi_2 = 0x4Bu;
		ebx = 0x96u;
		esi = (uint16_t)eax;
		if ((uint16_t)esi == 3u)
		{
			ebp = 8u;
			award = 8u;
			eax = AwardRank(award);
			edi_2 = 0x64u;
			ebx = 0x12Cu;
			esi = (uint16_t)eax;
		}
	}
	stat_index = 0xEu;
	eax = StatsGetValue(stat_index);
	if ((int32_t)eax < (int32_t)(((int16_t)esi + 1u) * edi_2 + ebx))
		edi_2 = 0xFFFFFFFFu;
	else
	{
		esi_2 = (int16_t)ebp;
		award = esi_2;
		eax = AwardRankIncrement(award);
		if (eax == 0u)
			edi_2 = 0xFFFFFFFFu;
		else
		{
			ecx = MissionUnlockCount;
			edi_2 = 0xFFFFFFFFu;
			if (ecx != 8u)
			{
				eax = (ecx * 3u) << 2;
				MEM32(eax + MissionUnlocks_VA) = esi_2;
				MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi_2;
				MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi_2;
				MissionUnlockCount = ecx + 1u;
			}
		}
	}
	award = 6u;
	eax = AwardRank(award);
	if ((uint16_t)eax == 3u)
	{
		award = 7u;
		eax = AwardRank(award);
		if ((uint16_t)eax == 3u)
		{
			award = 8u;
			eax = AwardRank(award);
			if ((uint16_t)eax == 3u)
			{
				award = 9u;
				eax = AwardRank(award);
				if ((uint16_t)eax == 0u)
				{
					level_2 = 0x45u;
					paint_design = edi_2;
					award = 9u;
					AwardGrant(award, paint_design, level_2);
				}
			}
		}
	}
	award = 0xEu;
	eax = AwardRank(award);
	stat_index = 0x2Cu;
	esi = (uint16_t)eax;
	eax = StatsGetValue(stat_index);
	if ((int32_t)(((int16_t)esi + 1u) * 0x32u) <= (int32_t)eax)
	{
		award = 0xEu;
		esi_2 = 8u;
		eax = AwardRankIncrement(award);
		if (eax != 0u && (uint32_t)MissionUnlockCount != esi_2)
		{
			design = esi_2;
			eax = PaintDesignIsEarned(design);
			if (eax != 0u)
				esi_2 = edi_2;
			else
			{
				design = esi_2;
				PaintDesignEarn(design);
			}
			ecx = MissionUnlockCount;
			eax = (ecx * 3u) << 2;
			MEM32(eax + MissionUnlocks_VA) = 0xEu;
			MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = esi_2;
			MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi_2;
			MissionUnlockCount = ecx + 1u;
		}
	}
	award = 0x10u;
	eax = AwardRank(award);
	stat_index = 0xFu;
	esi = (uint16_t)eax;
	eax = StatsGetValue(stat_index);
	if ((int32_t)(((int16_t)esi + 1u) * 0x32u) <= (int32_t)eax)
	{
		award = 0x10u;
		eax = AwardRankIncrement(award);
		if (eax != 0u)
		{
			ecx = MissionUnlockCount;
			if (ecx != 8u)
			{
				eax = (ecx * 3u) << 2;
				MEM32(eax + MissionUnlocks_VA) = 0x10u;
				MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi_2;
				MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi_2;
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
	uint32_t always_shown = 0, delay_ms = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, hud = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, picture = 0, player = 0, player_handle = 0, player_handle_2 = 0, sound_name_2 = 0, text_number = 0, text_number_2 = 0, time_ms = 0, timed_text_screen_handle = 0, timed_text_screen_handle_2 = 0;
	uint32_t saved_sound_name = 0, saved_portrait = 0, saved_urgent = 0, saved_show_time = 0, saved_text = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	saved_text = text;
	saved_show_time = show_time;
	saved_urgent = urgent;
	saved_portrait = portrait;
	saved_sound_name = sound_name;
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		return;
	ebp = saved_text;
	text_number = ebp;
	ebp = MissionLogAddText(ebp, text_number);
	if ((uint32_t)CinemaSkipping != 0u)
		return;
	ebx = saved_sound_name;
	if (ebx == 0u || MEM8(ebx) == 0u)
		return;
	ecx = saved_urgent;
	if (ecx < 0x64u)
	{
		esi = 0u;
		eax = MissionMessages_VA;
		while (MEM32(eax) != 0u)
		{
			esi++;
			eax += 0x118u;
			if ((int32_t)eax >= 0x1BE640)
				return;
		}
		esi = esi * 0x118u;
		MEM32(esi + MissionMessage_queued_at_VA(MissionMessages_VA)) = vcGameTime;
		MEM32(esi + MissionMessage_show_time_VA(MissionMessages_VA)) = saved_show_time;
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
		handle = saved_portrait;
		x86_call(vcObjectAddRef_entry, 0x0001C804u, 1, handle);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi + MissionMessage_portrait_VA(MissionMessages_VA)) = eax;
		return;
	}
	timed_text_screen_handle = TimedTextScreenHandle;
	if (timed_text_screen_handle != 0u)
	{
		timed_text_screen_handle_2 = timed_text_screen_handle;
		GameObjectDestroy(timed_text_screen_handle_2, &ignored, &ignored_2, &ignored_3);
	}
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
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored_2, &edx);
	}
	else
		player = GameObjectLastObject;
	always_shown = esi;
	esi = saved_show_time;
	time_ms = esi;
	text_number_2 = ebp;
	hud = Player_hud(player);
	HUDScreenShowMessageBox(hud, text_number_2, time_ms, always_shown, &ignored, &edx, &ebx);
	edi = saved_portrait;
	if (edi == 0u)
	{
		if (MEM8(ebx) == 0u)
			return;
		sound_name_2 = ebx;
		SpeechOpen(edx, sound_name_2, &ignored, &ignored_2, &ebp, &esi);
		MissionMessageSoundPending = 1u;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored_2, &edx);
	}
	else
		player = GameObjectLastObject;
	delay_ms = esi;
	picture = edi;
	hud = Player_hud(player);
	HUDScreenShowMessagePortrait(hud, picture, delay_ms, &ignored, &edx);
	if (MEM8(ebx) == 0u)
		return;
	sound_name_2 = ebx;
	SpeechOpen(edx, sound_name_2, &ignored, &ignored_2, &ebp, &esi);
	MissionMessageSoundPending = 1u;
}

/* Run each frame (GameUpdate): starts the sound of a message once its stream is read; and when the
   player's HUD has no message up, takes the queued message with the earlier time (the ones marked urgent
   first), shows it in the player's HUD (HUDScreenShowMessageBox, its portrait with
   HUDScreenShowMessagePortrait), plays its sound, and frees its record and its portrait. */
void MissionMessageQueueUpdate(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t zero = 0;
	uint32_t across = 0, always_shown = 0, bottom = 0, delay_ms = 0, down = 0, eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, handle = 0, hud = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, picture = 0, player = 0, player_handle = 0, player_handle_2 = 0, rect = 0, right = 0, sound_name = 0, text_number = 0, time_ms = 0, top = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	eax = MissionMessageSoundPending;
	ebx = 0u;
	ebp = 0xFFFFFFFFu;
	esi = 0xF423Fu;
	g_esp = g_esp - 0x24u;
	if ((int32_t)eax > 0 && eax == 1u)
	{
		SpeechIsLoaded(&eax, &ecx);
		if (eax != 0u)
		{
			MissionMessageSoundPending = ebx;
			SpeechPlay(&ignored, &ecx);
		}
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ecx, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	hud = Player_hud(player);
	HUDScreenIsMessageShowing(hud, &eax, &ecx);
	if (eax != 0u)
	{
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	edx = 0u;
	eax = MissionMessage_queued_at_VA(MissionMessages_VA);
	do
	{
		if (MEM32(eax - 0xCu) != ebx)
		{
			ecx = MEM32(eax);
			if (ecx < esi || ebx < MEM32(eax - 4u))
			{
				esi = ecx;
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
		*p_ecx = ecx;
		return;
	}
	ChatterLineStop(eax, edx);
	x86_rep_stos32(g_esp, 0u, 9u);
	bottom = 0x64u;
	right = vcScreenSafeWidth;
	top = ebx;
	left = ebx;
	rect = g_esp;
	MEM32(g_esp + 0x14u) = 5u;
	ignored = x86_call(vcRectSet_entry, 0x0001C8ECu, 5, rect, left, top, right, bottom);
	down = ebx;
	across = 0xFFFFFFF1u;
	rect = g_esp;
	x86_call(vcRectInflate_entry, 0x0001C8F9u, 3, rect, across, down);
	down = 0x14u;
	across = ebx;
	rect = g_esp;
	ignored = x86_call(vcRectOffset_entry, 0x0001C906u, 3, rect, across, down);
	ebp = ebp * 0x118u;
	eax = Players(0);
	MEM32(g_esp + 0x20u) = MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA));
	if (eax == ebx)
	{
		ecx = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
		handle = ecx;
		MEM32(ebp + MissionMessages_VA) = ebx;
		MEM8(ebp + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
		g_eax = eax;
		g_ecx = ecx;
		x86_call(vcObjectRelease_entry, 0x0001CA18u, 1, handle);
		eax = g_eax;
		ecx = g_ecx;
		ignored_2 = g_edx;
		g_esp = g_esp + 0x24u;
		*p_eax = eax;
		*p_ecx = ecx;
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
	{
		player_handle_2 = eax;
		GameObjectFromHandle(player_handle_2, &player, &ignored_3, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	edx = MEM32(ebp + MissionMessages_VA);
	always_shown = esi;
	time_ms = MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA));
	text_number = edx;
	hud = Player_hud(player);
	HUDScreenShowMessageBox(hud, text_number, time_ms, always_shown, &ignored, &edx, &ebx);
	eax = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
	if (eax != 0u)
	{
		player_handle = Players(0);
		if (player_handle != GameObjectLastHandle)
		{
			player_handle_2 = player_handle;
			GameObjectFromHandle(player_handle_2, &player, &ignored_3, &ignored_2);
		}
		else
			player = GameObjectLastObject;
		edx = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
		delay_ms = MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA));
		picture = edx;
		hud = Player_hud(player);
		HUDScreenShowMessagePortrait(hud, picture, delay_ms, &eax, &edx);
	}
	if (MEM8(ebx) != 0u)
	{
		sound_name = ebx;
		SpeechOpen(edx, sound_name, &eax, &ignored_3, &ebp, &esi);
		MissionMessageSoundPending = 1u;
	}
	ebx = 0u;
	ecx = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
	handle = ecx;
	MEM32(ebp + MissionMessages_VA) = ebx;
	MEM8(ebp + MissionMessage_sound_VA(MissionMessages_VA)) = 0u;
	g_eax = eax;
	g_ecx = ecx;
	x86_call(vcObjectRelease_entry, 0x0001CA18u, 1, handle);
	eax = g_eax;
	ecx = g_ecx;
	ignored_2 = g_edx;
	g_esp = g_esp + 0x24u;
	*p_eax = eax;
	*p_ecx = ecx;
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
	uint32_t check_failure_2 = 0, eax = 0, edx = 0;

	eax = delay_ms;
	if ((int32_t)eax < 0)
	{
		edx = PlayerCount;
		overflow = x86_overflow_sub32(edx, 2u, 0u);
		negative = (edx - 2u) >> 31;
		eax = ((((negative ^ overflow) == 0u) - 1u) & ~0x6D5u) + 0x128Eu;
	}
	edx = vcGameTime + eax;
	check_failure_2 = check_failure;
	MissionEnding = 1u;
	MissionEndTime = edx;
	MissionEndChecksFailure = check_failure_2;
	MissionEndTimerOn = 1u;
	return check_failure_2;
}

/* Looks at the players and at the 32 objectives: MissionPlayerAlive when a player's object is there,
   MissionRequiredDone 0 when a required objective has no result, MissionOptionalDone 0 when another has
   none; clears MissionCompleted unless both a player lives and the required ones are done. */
uint32_t MissionStatusFlagsRefresh(void)
{
	uint32_t eax = 0, ebx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, objective = 0, objective_index = 0, required = 0;

	esi = Players_VA;
	ebx = 0u;
	do
	{
		eax = MEM32(esi);
		if (eax != ebx)
		{
			handle = eax;
			ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
			if (eax != 0u)
				MissionPlayerAlive = 1u;
		}
		esi += 4u;
	} while ((int32_t)esi < 0x1BC988);
	MissionRequiredDone = 1u;
	esi = 0u;
	do
	{
		objective_index = esi;
		objective = ObjectiveGetEntry(objective_index);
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
		esi++;
	} while ((int32_t)esi < 0x20);
	if ((uint32_t)MissionPlayerAlive == ebx || (uint32_t)MissionRequiredDone == ebx)
		MissionCompleted = ebx;
	return objective;
}

/* Run each frame from the HUD's draws: when the mission end timer's time has passed it either pauses
   with the end screen (a failure to check for, and a player dead or a required objective with no result:
   MissionEndScreenUp) or ends the session (the loop's stop flag) and unpauses the mission's objects.
   With two players it acts only when called for the second player's draw. */
void MissionEndTimerUpdate(uint32_t view, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t eax = 0, esi = 0, family = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, max_players = 0, pad_port = 0, pause_flag = 0, paused = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0;

	eax = MissionEndTimerOn;
	esi = 0u;
	if (eax == 0u)
	{
		MissionEnding = esi;
		MissionEndScreenUp = esi;
	}
	if (PlayerCount >= 2)
	{
		if (eax != esi)
		{
			eax = MissionEndTime;
			if (eax < vcGameTime)
			{
				eax = Players(1);
				if (eax == esi || MEM32(view + 8u) == eax)
				{
					paused = esi;
					family = 7u;
					MissionEnding = esi;
					GameLoopExit = 1u;
					GameObjectPauseFamily(family, paused, &eax, p_edx);
					MissionEndTimerOn = esi;
				}
			}
		}
		*p_eax = eax;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, p_edx);
	}
	else
		player = GameObjectLastObject;
	player_2 = player;
	PlayerViewResetFromSniper(player_2, &ignored_2, p_edx, p_ebx, p_ebp);
	eax = MissionEndTimerOn;
	if (eax == esi)
	{
		*p_eax = eax;
		return;
	}
	eax = MissionEndTime;
	if (vcGameTime <= eax)
	{
		*p_eax = eax;
		return;
	}
	if ((uint32_t)MissionEndChecksFailure == esi || (uint32_t)MissionEndScreenUp != esi)
	{
		eax = GameIsPaused();
		if (eax != 0u)
		{
			*p_eax = eax;
			return;
		}
		paused = esi;
		family = 7u;
		MissionEnding = esi;
		GameLoopExit = 1u;
		GameObjectPauseFamily(family, paused, &eax, p_edx);
		MissionEndScreenUp = esi;
		MissionEndTimerOn = esi;
		*p_eax = eax;
		return;
	}
	player_handle_2 = Players(0);
	ObjectHandleIsAlive(player_handle_2, &eax, &ignored, p_edx);
	if (eax != 0u && (uint32_t)MissionRequiredDone != esi)
	{
		eax = GameIsPaused();
		if (eax != 0u)
		{
			*p_eax = eax;
			return;
		}
		paused = esi;
		family = 7u;
		MissionEnding = esi;
		GameLoopExit = 1u;
		GameObjectPauseFamily(family, paused, &eax, p_edx);
		MissionEndScreenUp = esi;
		MissionEndTimerOn = esi;
		*p_eax = eax;
		return;
	}
	paused = esi;
	family = 7u;
	MissionEndScreenUp = 1u;
	GameObjectPauseFamily(family, paused, &ignored_2, &ignored_3);
	max_players = 1u;
	pad_port = PlayerPorts(0);
	pause_flag = 1u;
	*p_eax = eax;
	GameSetPaused(pause_flag, pad_port, max_players, p_eax, p_edx);
}

/* Begins the end of a mission once: resets the players' views, sends each player's object message 1000,
   refreshes the mission flags (MissionStatusFlagsRefresh), starts the countdown (MissionEndTimerStart)
   and pauses the mission's objects (family 7). Called by the complete objective action, by
   GameSessionCheckEnd when the match is over and when a demo ends. */
void MissionEndStart(uint32_t check_failure, uint32_t delay_ms, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, family = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, paused = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, sender = 0;
	uint32_t saved_delay_ms = 0, saved_check_failure = 0;

	g_esp = g_esp - 4u;
	saved_check_failure = check_failure;
	saved_delay_ms = delay_ms;
	MEM32(g_esp) = *p_ecx;
	eax = MissionEnding;
	if (eax != 0u)
	{
		MissionEndUnused = 0u;
		*p_ecx = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_eax = eax;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_3 = player_handle;
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	player_2 = player;
	PlayerViewResetFromSniper(player_2, &ignored_3, &ignored_2, p_ebx, p_ebp);
	player_handle_2 = Players(0);
	MEM32(g_esp) = 0u;
	if (player_handle_2 == 0u)
		eax = 0u;
	else if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle_3 = player_handle_2;
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		player_handle_2 = Players(0);
		eax = Player_entity_handle(player);
	}
	else
		eax = Player_entity_handle(GameObjectLastObject);
	data_size = 4u;
	data = g_esp;
	player_handle_4 = player_handle_2;
	sender = eax;
	message_id = 0x3E8u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, player_handle_4, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, p_esi);
	player_handle = Players(1);
	if (player_handle == 0u)
	{
		MissionStatusFlagsRefresh();
		delay_ms = saved_delay_ms;
		check_failure = saved_check_failure;
		MissionEndTimerStart(check_failure, delay_ms);
		paused = 1u;
		family = 7u;
		GameObjectPauseFamily(family, paused, &eax, &ignored_2);
		MissionEndUnused = 0u;
		*p_ecx = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_eax = eax;
		return;
	}
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_3 = player_handle;
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	player_2 = player;
	PlayerViewResetFromSniper(player_2, &ignored_3, &ignored_2, p_ebx, p_ebp);
	player_handle_2 = Players(1);
	if (player_handle_2 == 0u)
		eax = 0u;
	else if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle_3 = player_handle_2;
		GameObjectFromHandle(player_handle_3, &player, &ignored, &ignored_2);
		player_handle_2 = Players(1);
		eax = Player_entity_handle(player);
	}
	else
		eax = Player_entity_handle(GameObjectLastObject);
	data_size = 4u;
	data = g_esp;
	player_handle_4 = player_handle_2;
	sender = eax;
	message_id = 0x3E8u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, player_handle_4, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, p_esi);
	MissionStatusFlagsRefresh();
	delay_ms = saved_delay_ms;
	check_failure = saved_check_failure;
	MissionEndTimerStart(check_failure, delay_ms);
	paused = 1u;
	family = 7u;
	GameObjectPauseFamily(family, paused, &eax, &ignored_2);
	MissionEndUnused = 0u;
	*p_ecx = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax;
}

/* Draws a line of the level's MissionFailedVoiceSet: from the dead_lines when Players(0) is not alive,
   else from the alive_lines; 0 with no set or an empty list. */
void MissionFailedVoicePickLine(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0, player_handle = 0;

	ecx = MissionFailedVoiceSet;
	edi = 0u;
	esi = 0u;
	if ((int32_t)ecx < 0)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	eax = MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists(ecx));
	if (eax != 0u && MEM32(eax) != 0u)
	{
		do
		{
			*p_edx = MEM32(eax + 4u);
			edi++;
			eax += 4u;
		} while (*p_edx != 0u);
	}
	eax = MissionFailedVoiceRow_alive_lines(MissionFailedVoiceLists(ecx));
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
	player_handle = Players(0);
	ObjectHandleIsAlive(player_handle, &eax, &ignored, p_edx);
	if (eax != 0u)
	{
		if ((int32_t)esi <= 0)
		{
			eax = 0u;
			*p_eax = eax;
			return;
		}
		x86_call(vcRandom_entry, 0x000257A8u, 0);
		eax = g_eax;
		ignored = g_ecx;
		*p_edx = x86_urem64(0u, eax, esi);
		eax = MEM32(MissionFailedVoiceRow_alive_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
		*p_eax = eax;
		return;
	}
	if ((int32_t)edi <= 0)
	{
		eax = 0u;
		*p_eax = eax;
		return;
	}
	x86_call(vcRandom_entry, 0x00025788u, 0);
	eax = g_eax;
	ignored = g_ecx;
	*p_edx = x86_urem64(0u, eax, edi);
	eax = MEM32(MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
	*p_eax = eax;
}

/* Once a frame: opens the failure line once nothing is being said (MissionFailedVoiceState 0), plays it
   when loaded (1) and marks it over (-1) when it has played (2). */
uint32_t MissionFailedVoiceUpdate(uint32_t ecx, uint32_t edx, uint32_t ebp, uint32_t object_handle)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, object_handle_2 = 0, sound_name = 0;

	object_handle_2 = object_handle;
	if (object_handle_2 != GameObjectLastHandle)
	{
		handle = object_handle_2;
		GameObjectFromHandle(handle, &eax, &ecx, &edx);
		esi = eax;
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
		eax = SpeechIsPlaying();
		if (eax == 0u)
		{
			MissionFailedVoicePickLine(&eax, &edx);
			if (eax == 0u)
				return ebp;
			sound_name = eax;
			SpeechOpen(edx, sound_name, &ignored, &ignored_2, &ebp, &esi);
			MissionFailedVoiceState = 1u;
			return ebp;
		}
		eax = MissionFailedVoiceState;
	}
	if (eax != 1u)
	{
		if (eax != 2u)
			return ebp;
		eax = SpeechIsPlaying();
		if (eax != 0u)
			return ebp;
		MissionFailedVoiceState = 0xFFFFFFFFu;
		return ebp;
	}
	SpeechIsLoaded(&eax, &ecx);
	if (eax == 0u)
		return ebp;
	SpeechPlay(&ignored, &ignored_2);
	MissionFailedVoiceState = 2u;
	return ebp;
}

/* Zeroes the 0xC0 dwords of the objective table at 0x1E6500 and the six dwords at 0x1E6800 through
   0x1E6814, returning 1. */
uint32_t ObjectiveListReset(void)
{
	uint32_t eax = 0;

	x86_rep_stos32(Objectives_VA, 0u, 0xC0u);
	ObjectiveCount = 0u;
	ObjectiveTargetOn = 0u;
	ObjectiveTargetPosition_BITS(0) = 0u;
	ObjectiveTargetPosition_BITS(1) = 0u;
	ObjectiveTargetPosition_BITS(2) = 0u;
	ObjectiveTargetObject = 0u;
	eax = 1u;
	return eax;
}

/* Returns the address of objective entry objective_index in the table at 0x1E6500 (24 bytes per entry). */
uint32_t ObjectiveGetEntry(uint32_t objective_index)
{
	uint32_t eax = 0;

	eax = objective_index * 3u * 8u + Objectives_VA;
	return eax;
}

/* Stores an objective in the table at 0x1E6500 for index objective_index (active flag, text_number at
   +4, arg2 at +8, required at +0x14), increments the count at 0x1E6800 if the entry was inactive, and
   calls MissionMessageShow(text_number, 0x1770, 0, arg5, arg6) when show_message is set. */
void ObjectiveEntrySet(uint32_t objective_index, uint32_t text_number, uint32_t detail_text, uint32_t show_message, uint32_t required, uint32_t sound, uint32_t sound_name)
{
	uint32_t ecx = 0, edx = 0, objective = 0, portrait = 0, show_time = 0, sound_name_2 = 0, text = 0, text_number_2 = 0, urgent = 0;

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
	{
		sound_name_2 = sound_name;
		portrait = sound;
		urgent = edx;
		show_time = 0x1770u;
		text = text_number_2;
		MissionMessageShow(text, show_time, urgent, portrait, sound_name_2);
	}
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
	ObjectiveTargetPosition_BITS(0) = Vector3_x_BITS(vector3);
	ObjectiveTargetPosition_BITS(1) = Vector3_y_BITS(vector3);
	ObjectiveTargetPosition_BITS(2) = Vector3_z_BITS(vector3);
	ObjectiveTargetObject = target_id;
}

/* Fills the output vector at p_ebx with the current objective's position from 0x1E6808, then, when the
   target at 0x1E6814 resolves through GameObjectFromHandle (or PlayerStandInEntityNodeGetObject and
   GameObjectSendMessage 0xF003), copies that object's position instead, and returns the objective id
   from 0x1E6804 through *p_eax. */
uint32_t ObjectiveGetTargetPosition(uint32_t position, uint32_t target_handle)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ecx = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, node = 0, node_handle = 0, node_handle_2 = 0, position_2 = 0, receiver = 0, sender = 0;
	uint32_t stack = 0, saved_esi = 0, stack_4C = 0;

	position_2 = position;
	MEMF(position_2) = (float)(double)ObjectiveTargetPosition(0);
	MEM32(position_2 + 4u) = ObjectiveTargetPosition_BITS(1);
	MEM32(position_2 + 8u) = ObjectiveTargetPosition_BITS(2);
	node_handle = ObjectiveTargetObject;
	MEM32(target_handle) = node_handle;
	g_esp = g_esp - 0x30u;
	if (node_handle == 0u)
	{
		eax = ObjectiveTargetOn;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	if (node_handle != GameObjectLastHandle)
	{
		node_handle_2 = node_handle;
		GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		node_handle = ObjectiveTargetObject;
	}
	else
		node = GameObjectLastObject;
	if (node == 0u)
	{
		eax = 0u;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	if ((node_handle & 0x3F800u) != 0x800u)
	{
		if (node_handle != GameObjectLastHandle)
		{
			node_handle_2 = node_handle;
			GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		}
		else
			node = GameObjectLastObject;
		if (node != 0u)
		{
			MEM32(position_2) = Node_position_BITS(node)[0];
			MEM32(position_2 + 4u) = Node_position_BITS(node)[1];
			MEM32(position_2 + 8u) = Node_position_BITS(node)[2];
		}
		eax = ObjectiveTargetOn;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	node_handle_2 = node_handle;
	PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored);
	node_handle = ObjectiveTargetObject;
	if (eax == 0u)
	{
		if (node_handle != GameObjectLastHandle)
		{
			node_handle_2 = node_handle;
			GameObjectFromHandle(node_handle_2, &node, &ignored, &ignored_2);
		}
		else
			node = GameObjectLastObject;
		if (node != 0u)
		{
			MEM32(position_2) = Node_position_BITS(node)[0];
			MEM32(position_2 + 4u) = Node_position_BITS(node)[1];
			MEM32(position_2 + 8u) = Node_position_BITS(node)[2];
		}
		eax = ObjectiveTargetOn;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	node_handle_2 = node_handle;
	PlayerStandInEntityNodeGetObject(node_handle_2, &eax, &ignored);
	esi = eax;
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
		g_esp = g_esp + 0x30u;
		return eax;
	}
	stack = g_esp;
	saved_esi = esi;
	stack_4C = 0u;
	x86_rep_stos32(g_esp, 0u, 0xCu);
	message_id = 0xF003u;
	sender = stack_4C;
	receiver = saved_esi;
	data = stack;
	data_size = 0x30u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &esi);
	if (eax == 0u)
	{
		eax = ObjectiveTargetOn;
		g_esp = g_esp + 0x30u;
		return eax;
	}
	ecx = MEM32(g_esp + 0x28u);
	edx = MEM32(g_esp + 0x2Cu);
	MEM32(position_2) = MEM32(g_esp + 0x24u);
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
	uint32_t chapter = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, element_handle = 0, ignored = 0, ignored_2 = 0, index = 0, level = 0, level_select_screen = 0, object_handle = 0, visible = 0;
	uint32_t stack = 0, stack_18 = 0, saved_down = 0, saved_up = 0, saved_right = 0, saved_left = 0, stack_1FFFFC = 0, saved_arg0 = 0;

	saved_arg0 = arg0;
	stack_1FFFFC = level_select;
	saved_left = left;
	saved_right = right;
	saved_up = up;
	saved_down = down;
	level_select_screen = stack_1FFFFC;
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
	element_handle = MEM32(level_select_screen + ebx * 4u + 0x164u);
	eax = MissionMenuItemIsSelected(element_handle);
	edi = eax + ebx * 2u;
	eax = (uint32_t)LevelSelectScreen_chapter(level_select_screen) << 3;
	ebp = MEM32(eax + LevelSelectChapterRanges_VA) + edi;
	stack_1FFFFC = edi;
	if ((int32_t)edi < (int32_t)MEM32(eax + ChapterLevelRange_level_count_VA(LevelSelectChapterRanges_VA)))
	{
		level = ebp;
		eax = LevelIsOpen(level);
		L_0A2757 = eax != 0u;
	}
	if (!L_0A2757)
	{
		if ((uint32_t)LevelSelectScreen_chapter(level_select_screen) == 7u)
			L_0A2757 = true;
		else
		{
			eax = x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * 0.5));
			ebp = saved_right;
			if (ebp == 0u)
			{
				if (saved_left == 0u)
				{
					if (saved_up == 0u)
					{
						if (saved_down != 0u)
						{
							eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
							if (eax != edi)
								ebx = eax;
						}
					}
					else
					{
						ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(eax));
						if (ecx == edi)
						{
							if (saved_down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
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
					ecx = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(eax));
					if (ecx == edi)
					{
						if (saved_up == 0u)
						{
							if (saved_down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(eax));
							if (ecx == edi)
							{
								if (saved_down != 0u)
								{
									eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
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
				ecx = LevelSelectCellNeighbours_right(MissionMenuCursorNeighbours(eax));
				if (ecx == edi)
				{
					if (saved_left == 0u)
					{
						if (saved_up == 0u)
						{
							if (saved_down != 0u)
							{
								eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
								if (eax != edi)
									ebx = eax;
							}
						}
						else
						{
							ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(eax));
							if (ecx == edi)
							{
								if (saved_down != 0u)
								{
									eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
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
						ecx = LevelSelectCellNeighbours_left(MissionMenuCursorNeighbours(eax));
						if (ecx == edi)
						{
							if (saved_up == 0u)
							{
								if (saved_down != 0u)
								{
									eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
									if (eax != edi)
										ebx = eax;
								}
							}
							else
							{
								ecx = LevelSelectCellNeighbours_up(MissionMenuCursorNeighbours(eax));
								if (ecx == edi)
								{
									if (saved_down != 0u)
									{
										eax = LevelSelectCellNeighbours_down(MissionMenuCursorNeighbours(eax));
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
				level = eax;
				eax = LevelIsOpen(level);
				L_0A2732 = eax != 0u;
			}
			if (!L_0A2732)
			{
				if (ebp == 0u)
				{
					if (saved_left == 0u)
					{
						if (saved_up == 0u)
						{
							if (saved_down != 0u)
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
							else if (saved_down != 0u)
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
						else if (saved_up == 0u)
						{
							if (saved_down != 0u)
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
							else if (saved_down != 0u)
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
					else if (saved_left == 0u)
					{
						if (saved_up == 0u)
						{
							if (saved_down != 0u)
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
							else if (saved_down != 0u)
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
						else if (saved_up == 0u)
						{
							if (saved_down != 0u)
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
							else if (saved_down != 0u)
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
					level = ecx;
					eax = LevelIsOpen(level);
					if (eax == 0u)
						return eax;
				}
				element_handle = MEM32(level_select_screen + ebx * 4u + 0x164u);
				eax = MissionMenuItemIsSelected(element_handle);
				edi += eax;
				stack_1FFFFC = edi;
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
			object_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * -0.5))) * 4u));
			eax = MissionMenuElementStartPulse(object_handle);
			return eax;
		}
		index = edi;
		edi = saved_arg0;
		MenuListSetSelectedIndex(edi, index, &ignored, &level_select_screen);
		ebp &= ~1u;
		level = ebp;
		eax = LevelIsOpen(level);
		if (eax == 0u)
		{
			stack = 0u;
			stack_18 = MEM32(level_select_screen + 0x138u);
		}
		else
		{
			level = ebp + 1u;
			eax = LevelIsOpen(level);
			if (eax == 0u)
			{
				stack = 0u;
				stack_18 = MEM32(level_select_screen + 0x138u);
				element_handle = stack_18;
				visible = stack;
				ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_2);
				object_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * -0.5))) * 4u));
				eax = MissionMenuElementStartPulse(object_handle);
				return eax;
			}
			stack = 1u;
			stack_18 = MEM32(level_select_screen + 0x138u);
		}
		element_handle = stack_18;
		visible = stack;
		ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_2);
		object_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * -0.5))) * 4u));
		eax = MissionMenuElementStartPulse(object_handle);
		return eax;
	}
}

/* Handles mission-select input: confirms with vcPad_pressed_a/vcPad_pressed_start through LevelIsOpen
   and LevelSetCurrent, cancels on b/back, moves with the d-pad, toggles MissionMenuItemToggleSelected on
   x, and updates level visibility and selection. */
void MissionSelectMenuUpdate(uint32_t eax, uint32_t own_handle, uint32_t arg3)
{
	bool L_0A2A9D = false, L_0A2B94 = false, L_0A2C25 = false;
	uint32_t zero = 0;
	uint32_t active = 0, arg0 = 0, arg5 = 0, backward = 0, chapter_switch = 0, chapter_switch_screen_handle = 0, data = 0, data_size = 0, down = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, element_handle = 0, found_port = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, left = 0, level = 0, level_select = 0, level_select_screen = 0, list = 0, message_id = 0, opened = 0, own_handle_2 = 0, position = 0, right = 0, screen = 0, screen_handle = 0, sender = 0, sound_handle = 0, up = 0, visible = 0;
	uint32_t saved_ebp = 0, stack_C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_arg3 = 0, saved_own_handle = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	saved_own_handle = own_handle;
	saved_arg3 = arg3;
	own_handle_2 = own_handle;
	level_select_screen = eax;
	edi = arg3;
	MEM32(g_esp) = Screen_port(level_select_screen);
	DoNothing();
	if ((uint32_t)LevelSelectScreen_chapter(level_select_screen) == 7u)
		PadCountOpenPorts();
	chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen);
	if (chapter_switch != 0u)
	{
		data_size = 0u;
		data = 0u;
		chapter_switch_screen_handle = chapter_switch;
		sender = own_handle_2;
		message_id = 0x32CBu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, chapter_switch_screen_handle, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &level_select_screen);
	}
	ebp = MEM32(level_select_screen + 0x18u);
	saved_ebp = ebp;
	do
	{
		do
		{
			do
			{
				if (L_0A2A9D || L_0A2A9D || L_0A2A9D || (int32_t)ebp < 0)
				{
					if (L_0A2A9D || L_0A2A9D || L_0A2A9D || vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || vcPad_pressed_a(vcPads(2)) != 0u || vcPad_pressed_start(vcPads(2)) != 0u || vcPad_pressed_a(vcPads(3)) != 0u || vcPad_pressed_start(vcPads(3)) != 0u)
					{
						edi = 1u;
						MenuConfirmSoundAsked = 1u;
						level = ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u);
						eax_2 = LevelIsOpen(level);
						if (eax_2 == 0u)
						{
							g_esp = g_esp + 4u;
							return;
						}
						level = ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u);
						LevelSetCurrent(level);
						active = 0u;
						screen_handle = own_handle_2;
						ScreenSetActive(screen_handle, active);
						active = edi;
						screen_handle = MEM32(level_select_screen + 0x20u);
						ScreenSetActive(screen_handle, active);
						found_port = g_esp;
						eax_2 = AnyPadStartOrAPressed(found_port);
						if (eax_2 == 0u)
						{
							eax_2 = MEM32(level_select_screen + 0x18u);
							if ((int32_t)eax_2 >= 0)
							{
								eax_2 = eax_2 * 0x210u;
								if (MEM32(eax_2 + vcPad_pressed_b_VA(vcPads_VA)) != 0u)
								{
									MEM32(level_select_screen + 0x224u) = edi;
									MenuCancelSoundAsked = edi;
									MenuPlayer1PadWatched = 0u;
									g_esp = g_esp + 4u;
									return;
								}
								zero = MEM32(eax_2 + vcPad_pressed_back_VA(vcPads_VA)) == 0u;
								if (zero == 0u)
								{
									MEM32(level_select_screen + 0x224u) = edi;
									MenuCancelSoundAsked = edi;
									MenuPlayer1PadWatched = 0u;
								}
								g_esp = g_esp + 4u;
								return;
							}
							if (vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u)
							{
								MEM32(level_select_screen + 0x224u) = edi;
								MenuCancelSoundAsked = edi;
								MenuPlayer1PadWatched = 0u;
							}
							else
							{
								zero = vcPad_pressed_back(vcPads(3)) == 0u;
								if (zero == 0u)
								{
									MEM32(level_select_screen + 0x224u) = edi;
									MenuCancelSoundAsked = edi;
									MenuPlayer1PadWatched = 0u;
									g_esp = g_esp + 4u;
									return;
								}
							}
							g_esp = g_esp + 4u;
							return;
						}
						eax_2 = MEM32(g_esp);
						MEM32(level_select_screen + 0x220u) = edi;
						MEM32(level_select_screen + 0x1Cu) = eax_2;
						MenuPlayer1PadWatched = edi;
						PlayerPorts(0) = eax_2;
						g_esp = g_esp + 4u;
						return;
					}
					L_0A2B94 = true;
				}
				else
				{
					eax_2 = ebp * 0x210u;
					L_0A2A9D = MEM32(eax_2 + vcPad_pressed_a_VA(vcPads_VA)) != 0u || MEM32(eax_2 + vcPad_pressed_start_VA(vcPads_VA)) != 0u;
					if (!L_0A2A9D)
						L_0A2B94 = true;
				}
			} while (L_0A2A9D);
			if (L_0A2B94)
			{
				L_0A2B94 = false;
				if ((int32_t)ebp < 0)
				{
					L_0A2A9D = vcPad_pressed_b(vcPads(0)) != 0u || vcPad_pressed_back(vcPads(0)) != 0u || vcPad_pressed_b(vcPads(1)) != 0u || vcPad_pressed_back(vcPads(1)) != 0u || vcPad_pressed_b(vcPads(2)) != 0u || vcPad_pressed_back(vcPads(2)) != 0u || vcPad_pressed_b(vcPads(3)) != 0u || vcPad_pressed_back(vcPads(3)) != 0u;
					if (!L_0A2A9D)
						L_0A2C25 = true;
				}
				else
				{
					eax_2 = ebp * 0x210u;
					L_0A2A9D = MEM32(eax_2 + vcPad_pressed_b_VA(vcPads_VA)) != 0u || MEM32(eax_2 + vcPad_pressed_back_VA(vcPads_VA)) != 0u;
					if (!L_0A2A9D)
						L_0A2C25 = true;
				}
				if (!L_0A2A9D)
				{
					if (!L_0A2A9D)
					{
						if (L_0A2C25)
						{
							if (edi <= MEM32(level_select_screen + 0x21Cu))
							{
								g_esp = g_esp + 4u;
								return;
							}
							MEM32(level_select_screen + 0x21Cu) = edi + 0x18u;
							edi = vcPad_pressed_left_y(vcPads(3));
							ebx = vcPad_pressed_left_y(vcPads(2));
							edx = vcPad_pressed_left_y(vcPads(1));
							ecx = vcPad_pressed_left_y(vcPads(0));
							if ((int32_t)ebp < 0)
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
								eax_2 = ebp * 0x210u;
								if (MEM32(eax_2 + vcPad_pressed_up_VA(vcPads_VA)) != 0u)
									stack_C = 1u;
								else if (MEM32(eax_2 + vcPad_pressed_left_y_VA(vcPads_VA)) == 0u)
									stack_C = 0u;
								else
								{
									f0 = FLOAT_AT(eax_2 + vcPad_left_y_VA(vcPads_VA));
									if (f0 > 0.0f)
										stack_C = 1u;
									else
										stack_C = 0u;
								}
							}
							if ((int32_t)ebp < 0)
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
								eax_2 = ebp * 0x210u;
								if (MEM32(eax_2 + vcPad_pressed_down_VA(vcPads_VA)) != 0u)
									stack = 1u;
								else if (MEM32(eax_2 + vcPad_pressed_left_y_VA(vcPads_VA)) == 0u)
									stack = 0u;
								else
								{
									f0 = FLOAT_AT(eax_2 + vcPad_left_y_VA(vcPads_VA));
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
							if ((int32_t)ebp < 0)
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
								eax_2 = ebp * 0x210u;
								if (MEM32(eax_2 + vcPad_pressed_right_VA(vcPads_VA)) != 0u)
									ebp = 1u;
								else if (MEM32(eax_2 + vcPad_pressed_left_x_VA(vcPads_VA)) == 0u)
									ebp = 0u;
								else
								{
									f0 = FLOAT_AT(eax_2 + vcPads_VA);
									if (f0 > 0.0f)
										ebp = 1u;
									else
										ebp = 0u;
								}
							}
							eax_2 = saved_ebp;
							if ((int32_t)eax_2 < 0)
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
								eax_2 = eax_2 * 0x210u;
								if (MEM32(eax_2 + vcPad_pressed_left_VA(vcPads_VA)) != 0u)
									ebx = 1u;
								else if (MEM32(eax_2 + vcPad_pressed_left_x_VA(vcPads_VA)) == 0u)
									ebx = 0u;
								else
								{
									f0 = FLOAT_AT(eax_2 + vcPads_VA);
									if (f0 < 0.0f)
										ebx = 1u;
									else
										ebx = 0u;
								}
							}
							eax_2 = stack_C;
							if (eax_2 != 0u || stack != 0u || ebp != 0u || ebx != 0u)
								MEM32(level_select_screen + 0x218u) = saved_arg3 + 0x1EFu;
							if (saved_arg3 <= MEM32(level_select_screen + 0x218u))
							{
								if (eax_2 != 0u || stack != 0u)
									MenuCursorSoundAsked = 1u;
								else if (ebx != 0u || ebp != 0u)
									MenuCursorSoundAsked = 1u;
							}
							else if (eax_2 != 0u || stack != 0u)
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
								eax_2 = saved_ebp;
								if ((int32_t)eax_2 < 0)
								{
									if (vcPad_read_before(vcPads(0))[6] != 0u || (double)vcPad_left_y(vcPads(0)) > 0.0f || vcPad_read_before(vcPads(1))[6] != 0u || (double)vcPad_left_y(vcPads(1)) > 0.0f || vcPad_read_before(vcPads(2))[6] != 0u || (double)vcPad_left_y(vcPads(2)) > 0.0f || vcPad_read_before(vcPads(3))[6] != 0u)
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
									eax_2 = eax_2 * 0x210u;
									if (MEM8(eax_2 + (vcPad_read_before_VA(vcPads_VA) + 0x6u)) != 0u)
										stack_C = 1u;
									else
									{
										f0 = FLOAT_AT(eax_2 + vcPad_left_y_VA(vcPads_VA));
										stack_C = 0u;
										if (f0 > 0.0f)
											stack_C = 1u;
									}
								}
								ecx = saved_ebp;
								ebx = 0u;
								if ((int32_t)ecx < 0)
								{
									if (vcPad_read_before(vcPads(0))[7] != 0u || (double)vcPad_left_y(vcPads(0)) < 0.0f || vcPad_read_before(vcPads(1))[7] != 0u || (double)vcPad_left_y(vcPads(1)) < 0.0f || vcPad_read_before(vcPads(2))[7] != 0u || (double)vcPad_left_y(vcPads(2)) < 0.0f || vcPad_read_before(vcPads(3))[7] != 0u)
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
									eax_2 = ecx * 0x210u;
									if (MEM8(eax_2 + (vcPad_read_before_VA(vcPads_VA) + 0x7u)) != 0u)
										stack = 1u;
									else
									{
										f0 = FLOAT_AT(eax_2 + vcPad_left_y_VA(vcPads_VA));
										stack = ebx;
										if (f0 < 0.0f)
											stack = 1u;
									}
								}
								if ((int32_t)ecx < (int32_t)ebx)
								{
									if (vcPad_read_before(vcPads(0))[9] != 0u || (double)vcPad_left_x(vcPads(0)) > 0.0f || vcPad_read_before(vcPads(1))[9] != 0u || (double)vcPad_left_x(vcPads(1)) > 0.0f || vcPad_read_before(vcPads(2))[9] != 0u || (double)vcPad_left_x(vcPads(2)) > 0.0f || vcPad_read_before(vcPads(3))[9] != 0u)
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
									eax_2 = ecx * 0x210u;
									if (MEM8(eax_2 + (vcPad_read_before_VA(vcPads_VA) + 0x9u)) != 0u)
										ebp = 1u;
									else
									{
										f0 = FLOAT_AT(eax_2 + vcPads_VA);
										if (f0 > 0.0f)
											ebp = 1u;
										else
											ebp = 0u;
									}
								}
								if ((int32_t)ecx < (int32_t)ebx)
								{
									if (vcPad_read_before(vcPads(0))[8] != 0u || (double)vcPad_left_x(vcPads(0)) < 0.0f || vcPad_read_before(vcPads(1))[8] != 0u || (double)vcPad_left_x(vcPads(1)) < 0.0f || vcPad_read_before(vcPads(2))[8] != 0u || (double)vcPad_left_x(vcPads(2)) < 0.0f || vcPad_read_before(vcPads(3))[8] != 0u)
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
									eax_2 = ecx * 0x210u;
									if (MEM8(eax_2 + (vcPad_read_before_VA(vcPads_VA) + 0x8u)) != 0u)
										ebx = 1u;
									else
									{
										f0 = FLOAT_AT(eax_2 + vcPads_VA);
										if (f0 < 0.0f)
											ebx = 1u;
									}
								}
								MEM32(level_select_screen + 0x218u) = saved_arg3 + 0x1EFu;
								eax_2 = stack_C;
								if (eax_2 != 0u || stack != 0u)
									MenuCursorSoundAsked = 1u;
								else if (ebx != 0u || ebp != 0u)
									MenuCursorSoundAsked = 1u;
							}
							eax_2 = MEM32(level_select_screen + 0x140u);
							if (eax_2 != 0u)
							{
								screen_handle = eax_2;
								eax_2 = ChapterSwitchScreenGetRightTrigger(screen_handle);
								stack_24 = eax_2;
								screen_handle = MEM32(level_select_screen + 0x140u);
								eax_2 = ScreenGetOpenedFlag(screen_handle);
								backward = eax_2;
								screen = level_select_screen;
								screen_handle = saved_own_handle;
								opened = stack_24;
								LevelCycleUntilOpen(screen_handle, screen, backward, opened);
							}
							down = stack;
							up = stack_C;
							right = ebp;
							left = ebx;
							level_select = level_select_screen;
							arg0 = saved_own_handle;
							MissionMenuCursorMove(arg0, level_select, left, right, up, down);
							ebx = (ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u)) & ~1u;
							level = ebx;
							eax_2 = LevelIsOpen(level);
							if (eax_2 == 0u)
							{
								stack_24 = 0u;
								stack_28 = MEM32(level_select_screen + 0x138u);
							}
							else
							{
								level = ebx + 1u;
								eax_2 = LevelIsOpen(level);
								if (eax_2 == 0u)
								{
									stack_24 = 0u;
									stack_28 = MEM32(level_select_screen + 0x138u);
								}
								else
								{
									stack_24 = 1u;
									stack_28 = MEM32(level_select_screen + 0x138u);
								}
							}
							element_handle = stack_28;
							visible = stack_24;
							ScreenElementSetVisible(element_handle, visible, &ignored, &ignored_3);
							eax_2 = MEM32(level_select_screen + 0x18u);
							if ((int32_t)eax_2 < 0)
							{
								if (vcPad_pressed_x(vcPads(0)) != 0u || vcPad_pressed_x(vcPads(1)) != 0u || vcPad_pressed_x(vcPads(2)) != 0u)
								{
									element_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u));
									MissionMenuItemToggleSelected(element_handle);
									element_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u));
									eax_2 = MissionMenuItemIsSelected(element_handle);
									index = eax_2 - (x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5)) << 1);
									edi = saved_own_handle;
									MenuListSetSelectedIndex(edi, index, &ignored, &level_select_screen);
									stack_24 = MEM32(level_select_screen + 0x10u);
									list = LevelSelectScreenToggleSounds_VA;
									eax_2 = vcObjectListGetNext(list);
									sound_handle = eax_2;
									position = stack_24;
									vcSoundPlayAtPoint(sound_handle, position);
									g_esp = g_esp + 4u;
									return;
								}
								ecx = vcPad_pressed_x(vcPads(3));
							}
							else
								ecx = vcPad_pressed_x(vcPads(eax_2));
							if (ecx == 0u)
							{
								if ((int32_t)eax_2 < 0)
								{
									if (vcPad_pressed_y(vcPads(0)) != 0u || vcPad_pressed_y(vcPads(1)) != 0u || vcPad_pressed_y(vcPads(2)) != 0u)
									{
										if (MEM32(level_select_screen + 0x13Cu) == 0u)
										{
											g_esp = g_esp + 4u;
											return;
										}
										MenuCursorSoundAsked = 1u;
										level = ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u);
										LevelSetCurrent(level);
										MEM32(level_select_screen + 0x228u) = 1u;
										g_esp = g_esp + 4u;
										return;
									}
									eax_2 = vcPad_pressed_y(vcPads(3));
								}
								else
									eax_2 = vcPad_pressed_y(vcPads(eax_2));
								if (eax_2 == 0u)
								{
									g_esp = g_esp + 4u;
									return;
								}
								if (MEM32(level_select_screen + 0x13Cu) == 0u)
								{
									g_esp = g_esp + 4u;
									return;
								}
								MenuCursorSoundAsked = 1u;
								level = ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u);
								LevelSetCurrent(level);
								MEM32(level_select_screen + 0x228u) = 1u;
								g_esp = g_esp + 4u;
								return;
							}
							element_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u));
							MissionMenuItemToggleSelected(element_handle);
							element_handle = MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u));
							eax_2 = MissionMenuItemIsSelected(element_handle);
							index = eax_2 - (x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5)) << 1);
							edi = saved_own_handle;
							MenuListSetSelectedIndex(edi, index, &ignored, &level_select_screen);
							stack_24 = MEM32(level_select_screen + 0x10u);
							list = LevelSelectScreenToggleSounds_VA;
							eax_2 = vcObjectListGetNext(list);
							sound_handle = eax_2;
							position = stack_24;
							vcSoundPlayAtPoint(sound_handle, position);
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
	uint32_t count = 0, count_2 = 0, ecx = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, mission_log_screen = 0, mission_log_screen_handle = 0, mission_log_screen_handle_2 = 0, text_number_2 = 0, texts = 0;

	mission_log_screen_handle = MissionLogScreenHandle;
	g_esp = g_esp - 0x80u;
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
	{
		mission_log_screen_handle_2 = mission_log_screen_handle;
		GameObjectFromHandle(mission_log_screen_handle_2, &mission_log_screen, &ignored, &ignored_2);
	}
	else
		mission_log_screen = GameObjectLastObject;
	count = MissionLogScreen_count(mission_log_screen);
	if ((int32_t)(count + 1u) >= 0x20)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	MEM32(mission_log_screen + count * 4u + 0x124u) = text_number_2;
	MissionLogScreen_count(mission_log_screen)++;
	ecx = 0u;
	edx = mission_log_screen + 0x124u;
	do
	{
		if (MissionLogScreen_count(mission_log_screen) <= (int32_t)ecx)
			MEM32(g_esp + ecx * 4u) = 0u;
		else
			MEM32(g_esp + ecx * 4u) = MEM32(edx);
		ecx++;
		edx += 4u;
	} while ((int32_t)ecx < 0x20);
	kind = 2u;
	count_2 = MissionLogScreen_count(mission_log_screen);
	texts = g_esp;
	list = MissionLogScreen_list(mission_log_screen);
	MenuListScreenSetTexts(list, texts, count_2, kind, &ignored_3, &ebp);
	g_esp = g_esp + 0x80u;
	return ebp;
}

/* Sends the draw message (0x32CA) to the mission log, if there is one. */
uint32_t MissionLogDraw(uint32_t esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, mission_log_screen_handle = 0, mission_log_screen_handle_2 = 0, mission_log_screen_handle_3 = 0;

	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle != 0u)
	{
		data_size = 0u;
		data = 0u;
		mission_log_screen_handle_2 = mission_log_screen_handle;
		mission_log_screen_handle_3 = mission_log_screen_handle;
		message_id = 0x32CAu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, mission_log_screen_handle_3, mission_log_screen_handle_2, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	}
	return esi;
}

/* Places the mission log's list at a point, 520 x 280 (MenuListScreenSetBounds). */
void MissionLogPlace(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t list_position, uint32_t placement)
{
	uint32_t height = 0, ignored = 0, ignored_2 = 0, list = 0, mission_log_screen = 0, mission_log_screen_handle = 0, mission_log_screen_handle_2 = 0, place = 0, position = 0, text_kind = 0, text_size = 0, width = 0;
	uint32_t saved_placement = 0, saved_list_position = 0;

	saved_list_position = list_position;
	saved_placement = placement;
	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle == 0u)
		return;
	if (mission_log_screen_handle != GameObjectLastHandle)
	{
		mission_log_screen_handle_2 = mission_log_screen_handle;
		GameObjectFromHandle(mission_log_screen_handle_2, &mission_log_screen, &ignored, &ignored_2);
	}
	else
		mission_log_screen = GameObjectLastObject;
	text_kind = 2u;
	text_size = 0x10u;
	height = 0x118u;
	width = 0x208u;
	place = saved_placement;
	position = saved_list_position;
	list = MissionLogScreen_list(mission_log_screen);
	MenuListScreenSetBounds(list, position, place, width, height, text_size, text_kind, &ebx, &ebp, &esi, &edi);
}

/* Tells the mission log to read the pad (0x32CB), if there is one. */
uint32_t MissionLogReadPad(uint32_t esi)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, mission_log_screen_handle = 0, mission_log_screen_handle_2 = 0, mission_log_screen_handle_3 = 0;

	mission_log_screen_handle = MissionLogScreenHandle;
	if (mission_log_screen_handle != 0u)
	{
		data_size = 0u;
		data = 0u;
		mission_log_screen_handle_2 = mission_log_screen_handle;
		mission_log_screen_handle_3 = mission_log_screen_handle;
		message_id = 0x32CBu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, mission_log_screen_handle_3, mission_log_screen_handle_2, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	}
	return esi;
}

/* Initializes a screen element with ScreenInitialize, sets scrollbar flags, creates a GameObject with
   GameObjectCreate, sets its size with TextLabelElementSetSize, and inserts it into a list with
   ScreenAddElement. */
void MissionMenuScrollBarCreate(uint32_t eax, uint32_t edx, uint32_t esi, uint32_t screen_handle)
{
	uint32_t chapter_switch_screen = 0, eax_2 = 0, ecx = 0, edi = 0, element = 0, element_handle = 0, family = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen_handle_2 = 0, screen_handle_3 = 0, scroll_label = 0, size = 0, start = 0, start_data = 0, start_data_size = 0, to = 0, type = 0;

	screen_handle_2 = screen_handle;
	start = eax;
	screen_handle_3 = screen_handle_2;
	g_esp = g_esp - 0x1Cu;
	ScreenInitialize(edx, screen_handle_3, start);
	x86_rep_stos32(g_esp, 0u, 7u);
	edi = esi + 0x14Cu;
	chapter_switch_screen = esi;
	to = edi;
	ChapterSwitchScreen_scroll_left(esi) = 0u;
	ChapterSwitchScreen_scroll_right(esi) = 0u;
	ChapterSwitchScreen_left_trigger(esi) = 0u;
	ChapterSwitchScreen_right_trigger(esi) = 0u;
	ChapterSwitchScreen_step_time(esi) = 0u;
	ChapterSwitchScreen_hold_time(esi) = 0u;
	ChapterSwitchScreen_buttons_shown(esi) = 1u;
	ChapterSwitchScreen_left_arrow(esi) = 1u;
	ChapterSwitchScreen_right_arrow(esi) = 1u;
	MEM32(g_esp + 0x18u) = 1u;
	MEM32(g_esp + 0x10u) = 0u;
	MEM32(g_esp + 0x14u) = screen_handle_2;
	x86_call(vcRectCopy_entry, 0x000B8CB4u, 2, to, chapter_switch_screen);
	ignored = g_eax;
	ignored_2 = g_edx;
	from = edi;
	to = g_esp;
	x86_call(vcRectCopy_entry, 0x000B8CBFu, 2, to, from);
	ignored = g_eax;
	ignored_2 = g_edx;
	ecx = MEM32(g_esp + 4u);
	eax_2 = MEM32(g_esp + 8u);
	edi = MEM32(g_esp + 0xCu);
	MEM32(g_esp) = MEM32(g_esp) + 0x3Bu;
	start_data_size = 0x1Cu;
	start_data = g_esp;
	type = 1u;
	family = 0xCu;
	MEM32(g_esp + 4u) = ecx + 2u;
	MEM32(g_esp + 8u) = eax_2 - 0x83u;
	MEM32(g_esp + 0xCu) = edi + 0x10u;
	GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored_3, &ignored_2);
	ChapterSwitchScreen_scroll_label(esi) = eax_2;
	if (eax_2 != 0u)
	{
		size = 0x41800000u;
		element_handle = eax_2;
		TextLabelElementSetSize(element_handle, size);
		scroll_label = ChapterSwitchScreen_scroll_label(esi);
		screen_handle_3 = screen_handle_2;
		ScreenAddElement(screen_handle_3, scroll_label, &ignored, &ignored_3);
		scroll_label = ChapterSwitchScreen_scroll_label(esi);
		element = screen_handle_2;
		ScreenElementSendSelect(element, scroll_label, &ignored, &ignored_3, &esi);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Draws the mission menu scrollbar arrows and track by calling QuadDrawClipped with various static
   rectangles, and calls ScreenDrawElements at the end. */
void MissionMenuScrollBarDraw(uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t screen_handle)
{
	uint32_t arg1 = 0, element = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, screen = 0, size = 0, x = 0, y = 0;
	uint32_t stack = 0, saved_screen_handle = 0;

	saved_screen_handle = screen_handle;
	StringTableGet();
	vcSprite_width_BITS(ChapterSwitchScreenHeaderLeftSprite_VA) = 0x43220000u;
	vcSprite_width_BITS(ChapterSwitchScreenHeaderRightSprite_VA) = 0x43222666u;
	y = float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi));
	stack = ChapterSwitchScreen_bar_x(esi) + 0x10u;
	x = float_to_bits((float)x87_round((double)(int32_t)stack - 1.15f));
	element = ChapterSwitchScreenHeaderLeftSprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	y = float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi));
	x = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + (double)vcSprite_width(ChapterSwitchScreenHeaderLeftSprite_VA)) + 16.0) - 2.15f));
	element = ChapterSwitchScreenHeaderRightSprite_VA;
	QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_left_arrow(esi) != 0u)
	{
		y = float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi));
		x = float_to_bits((float)x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 24.0) - 3.0));
		element = ChapterSwitchScreenScrollLeftSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	if (ChapterSwitchScreen_right_arrow(esi) != 0u)
	{
		y = float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi));
		x = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 265.0) - 16.0) + 4.0));
		element = ChapterSwitchScreenScrollRightSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	size = 0x41800000u;
	ignored = x86_call(vcTextSetSize_entry, 0x000B8E42u, 1, size);
	x87_pop();
	size = 0x41600000u;
	ignored = x86_call(vcTextSetSize_entry, 0x000B8E4Eu, 1, size);
	x87_pop();
	if (ChapterSwitchScreen_buttons_shown(esi) != 0u)
	{
		y = float_to_bits((float)x87_round((double)(int32_t)ChapterSwitchScreen_bar_y(esi) - 2.0));
		x = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 24.0) - 3.0) + 21.0));
		element = ChapterSwitchScreenButtonLeftSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
		y = float_to_bits((float)x87_round((double)(int32_t)ChapterSwitchScreen_bar_y(esi) - 2.0));
		x = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 322.0) - 16.0) - 18.0));
		element = ChapterSwitchScreenButtonRightSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	if (ChapterSwitchScreen_scroll_left(esi) != 0u && ChapterSwitchScreen_buttons_shown(esi) != 0u && ChapterSwitchScreen_left_arrow(esi) != 0u)
	{
		y = float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi));
		x = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 24.0) - 3.0) + 2.0));
		element = ChapterSwitchScreenScrollLeftActiveSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	if (ChapterSwitchScreen_scroll_right(esi) != 0u && ChapterSwitchScreen_buttons_shown(esi) != 0u && ChapterSwitchScreen_right_arrow(esi) != 0u)
	{
		y = float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi));
		x = float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 265.0) - 16.0) + 4.0));
		element = ChapterSwitchScreenScrollRightActiveSprite_VA;
		QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
	}
	screen = saved_screen_handle;
	arg1 = stack;
	ScreenDrawElements(screen, arg1, &ignored, &ebx, &esi, &edi);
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
	double f0 = 0, first_offset_x = 0, second_offset_y = 0, t3 = 0, t4 = 0, t5 = 0;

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
		f0 = x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) + 1.0);
		MissionMenuElement_second_offset_y(mission_menu_element) = (float)f0;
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
		f0 = x87_round((double)MissionMenuElement_first_offset_x(mission_menu_element) - 1.0);
		MissionMenuElement_first_offset_x(mission_menu_element) = (float)f0;
		if (!(f0 > -6.0))
			f0 = -6.0;
		MissionMenuElement_first_offset_x(mission_menu_element) = (float)f0;
	}
	if ((double)MissionMenuElement_first_offset_y(mission_menu_element) > -6.0)
	{
		f0 = x87_round((double)MissionMenuElement_first_offset_y(mission_menu_element) - 1.0);
		MissionMenuElement_first_offset_y(mission_menu_element) = (float)f0;
		if (!(f0 > -6.0))
			f0 = -6.0;
		MissionMenuElement_first_offset_y(mission_menu_element) = (float)f0;
	}
	if ((double)MissionMenuElement_second_offset_x(mission_menu_element) < 6.0)
	{
		f0 = x87_round((double)MissionMenuElement_second_offset_x(mission_menu_element) + 1.0);
		MissionMenuElement_second_offset_x(mission_menu_element) = (float)f0;
		if (!(f0 < 6.0))
			f0 = 6.0;
		MissionMenuElement_second_offset_x(mission_menu_element) = (float)f0;
	}
	second_offset_y = (double)MissionMenuElement_second_offset_y(mission_menu_element);
	t4 = 6.0;
	eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(second_offset_y, t4, 0u);
	if (!(second_offset_y < t4))
		return eax_2;
	f0 = x87_round((double)MissionMenuElement_second_offset_y(mission_menu_element) + 1.0);
	t5 = 6.0;
	MissionMenuElement_second_offset_y(mission_menu_element) = (float)f0;
	eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 1u);
	if (!(f0 < t5))
	{
		MissionMenuElement_second_offset_y(mission_menu_element) = (float)6.0;
		return eax_2;
	}
	MissionMenuElement_second_offset_y(mission_menu_element) = (float)f0;
	return eax_2;
}

/* Initializes a MissionMenuScreenElement by calling ScreenElementInitialize, zeroing its fields, storing
   the parent's +0x18 and the passed argument, and installing the 0xE6B40 vtable pointer. */
void MissionMenuScreenElementConstruct(uint32_t eax, uint32_t esi, uint32_t edi, uint32_t entry, uint32_t time)
{
	uint32_t ecx = 0, element_handle = 0, screen_element_start = 0, with_camera = 0;
	uint32_t saved_time = 0, saved_entry = 0;

	saved_entry = entry;
	saved_time = time;
	with_camera = 0u;
	screen_element_start = edi;
	element_handle = eax;
	ScreenElementInitialize(element_handle, screen_element_start, with_camera);
	MissionMenuElement_toggled(esi) = 0u;
	MissionMenuElement_second_mark(esi) = 0u;
	MissionMenuElement_first_mark(esi) = 0u;
	ecx = ScreenElementStart_own(edi);
	MissionMenuElement_first_colour(esi) = 0xFFFFFFFFu;
	MissionMenuElement_second_colour(esi) = 0xFFFFFFFFu;
	MissionMenuElement_first_scroll(esi) = 0xDC;
	MissionMenuElement_second_scroll(esi) = 0xDC;
	MissionMenuElement_selected(esi) = 0u;
	MissionMenuElement_second_shown(esi) = 0u;
	MissionMenuElement_blank_quad(esi) = 0u;
	MissionMenuElement_first_picture(esi) = 0u;
	MissionMenuElement_first_offset_x_BITS(esi) = 0u;
	MEM32(esi + 0x48u) = 0u;
	MissionMenuElement_first_offset_y_BITS(esi) = 0u;
	MissionMenuElement_second_offset_x_BITS(esi) = 0u;
	MEM32(esi + 0x54u) = 0u;
	MissionMenuElement_second_offset_y_BITS(esi) = 0u;
	MissionMenuElement_first_scroll_step(esi) = 0;
	MissionMenuElement_second_scroll_step(esi) = 0;
	MissionMenuElement_start_word(esi) = ecx;
	MissionMenuElement_pulse(esi) = 1u;
	MissionMenuElement_pulse_time(esi) = saved_time;
	MEM32(saved_entry + 8u) = 0xE6B40u;
}

/* Draws a MissionMenuScreenElement by calling QuadDrawClipped for its quads and UiElementSetColor for
   its draw state, using the element's position, size and color fields. */
uint32_t MissionMenuScreenElementDraw(uint32_t edx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi)
{
	bool L_0E6F04 = false, L_0E713A = false, L_0E7144 = false, L_0E7148 = false, L_0E71C4 = false, L_0E7240 = false, L_0E74F0 = false;
	uint32_t color = 0, eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, element = 0, first_picture = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, second_picture = 0, selected = 0, x = 0, y = 0;
	uint64_t t1 = 0, t2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	ebp_2 = g_esp;
	g_esp = g_esp & ~7u;
	g_esp = g_esp - 0x28u;
	eax = ScreenElement_rect(esi)[0];
	ecx = ScreenElement_rect(esi)[1];
	MEM32(g_esp + 0xCu) = eax;
	f0 = (double)(int32_t)MEM32(g_esp + 0xCu);
	MEM32(g_esp + 0xCu) = ecx;
	f0 = x87_round(f0 + (double)MissionMenuElement_first_offset_x(esi));
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEMF(g_esp + 0x18u) = (float)f0;
	f0 = (double)(int32_t)MEM32(g_esp + 0x14u);
	MEM32(g_esp + 0x14u) = eax + 8u;
	selected = MissionMenuElement_selected(esi);
	MEMF(g_esp + 0x20u) = (float)x87_round(f0 + (double)MissionMenuElement_first_offset_y(esi));
	f0 = (double)(int32_t)MEM32(g_esp + 0x14u);
	MEM32(g_esp + 0x14u) = ecx + 8u;
	MEMF(g_esp + 0x24u) = (float)x87_round(f0 + (double)MissionMenuElement_second_offset_x(esi));
	MEMF(g_esp + 0x2Cu) = (float)x87_round((double)(int32_t)MEM32(g_esp + 0x14u) + (double)MissionMenuElement_second_offset_y(esi));
	if (selected == 0u)
	{
		L_0E6F04 = MissionMenuElement_toggled(esi) == 0u;
		if (!L_0E6F04)
			L_0E7240 = selected == 0u;
	}
	if (!L_0E6F04 && (L_0E7240 || MissionMenuElement_toggled(esi) == 0u))
	{
		first_picture = MissionMenuElement_first_picture(esi);
		if (first_picture != 0u)
		{
			edi_2 = MEM32(g_esp + 0x20u);
			ebx_2 = MEM32(g_esp + 0x18u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = first_picture;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElement_first_colour(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			element = MEM32(g_esp);
			color = MEM32(g_esp + 4u);
			UiElementSetColor(element, color);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
			g_esp = g_esp + 0x20u;
			if (MissionMenuElement_second_shown(esi) != 0u || (MEM8(ScreenElement_flags_VA(esi)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
			{
				edx = MissionMenuElementColourBlue & 0xFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ((((((uint32_t)MissionMenuElement_first_scroll(esi) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
				g_esp = g_esp + 0x14u;
			}
			if (MissionMenuElement_first_mark(esi) != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 3.0);
				MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
				g_esp = g_esp + 0xCu;
			}
		}
		eax = MissionMenuElement_second_shown(esi);
		if (eax != 0u)
		{
			eax = MissionMenuElement_second_picture(esi);
			if (eax == 0u)
			{
				g_esp = ebp_2;
				g_esp = g_esp + 4u;
				return eax;
			}
			edi_2 = MEM32(g_esp + 0x2Cu);
			ebx_2 = MEM32(g_esp + 0x24u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
			g_esp = g_esp + 0xCu;
			if ((uint32_t)MenuHighlightOn == 0u || (MEM8(ScreenElement_flags_VA(esi)) & 1u) == 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElement_second_colour(esi);
			}
			else
			{
				MEM32(g_esp + 0x14u) = MissionMenuElement_pulse(esi);
				f0 = (double)(int32_t)MEM32(g_esp + 0x14u);
				MEMF(g_esp + 0x10u) = (float)x87_round(f0 - 4.0);
				MEMF(g_esp + 0x14u) = (float)f0;
				f1 = FLOAT_AT(g_esp + 0x10u);
				ecx = MEM32(g_esp + 0x14u);
				MEM32(g_esp + 8u) = ecx;
				if (f1 < f0)
				{
					do
					{
						if (FLOAT_AT(g_esp + 8u) > 0.0f && FLOAT_AT(g_esp + 8u) <= 4.0)
						{
							f0 = FLOAT_AT(g_esp + 8u);
							g_esp = g_esp - 8u;
							f0 = x87_round(f0 + f0);
							MEMF(g_esp + 0x14u) = (float)f0;
							vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(f0 + (double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA));
							vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(FLOAT_AT(g_esp + 0x14u) + (double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA));
							MEMD(g_esp) = x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x10u) - FLOAT_AT(g_esp + 0x18u)) / x87_round(FLOAT_AT(g_esp + 0x1Cu) - FLOAT_AT(g_esp + 0x18u))) * 255.0);
							g_ecx = ecx;
							g_edx = edx;
							x86_call(crt_floor, 0x000E7403u, 0);
							f0_2 = x87_pop();
							t1 = x87_ftol(f0_2);
							edx = t1 >> 32;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = (t1 << 24) | 0x4FBEF2u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
							element = MEM32(g_esp);
							color = MEM32(g_esp + 4u);
							UiElementSetColor(element, color);
							f0 = x87_round(FLOAT_AT(g_esp + 0x3Cu) - FLOAT_AT(g_esp + 0x18u));
							g_esp = g_esp + 8u;
							MEMF(g_esp + 4u) = (float)f0;
							MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) - FLOAT_AT(g_esp + 0x10u));
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
							element = MEM32(g_esp);
							x = MEM32(g_esp + 4u);
							y = MEM32(g_esp + 8u);
							QuadDrawClipped(element, x, y, &ignored, &ecx, &edx);
							f0 = x87_round((double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) - FLOAT_AT(g_esp + 0x18u));
							g_esp = g_esp + 0xCu;
							vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)f0;
							vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round((double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) - FLOAT_AT(g_esp + 0xCu));
						}
						f0 = x87_round(FLOAT_AT(g_esp + 8u) - 1.0);
						MEMF(g_esp + 8u) = (float)f0;
					} while (f0 > FLOAT_AT(g_esp + 0x10u));
				}
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElement_second_colour(esi);
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			element = MEM32(g_esp);
			color = MEM32(g_esp + 4u);
			UiElementSetColor(element, color);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			g_esp = g_esp + 0x14u;
			if (MissionMenuElement_second_mark(esi) != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) + 3.0);
				MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
				g_esp = g_esp + 0xCu;
			}
			L_0E74F0 = (MEM8(ScreenElement_flags_VA(esi)) & 1u) == 0u;
			if (!L_0E74F0)
			{
				eax = MenuHighlightOn;
				L_0E74F0 = eax == 0u;
			}
			if (L_0E74F0)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ((((((uint32_t)MissionMenuElement_second_scroll(esi) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | (MissionMenuElementColourBlue & 0xFFu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
				eax = MissionMenuElement_second_mark(esi);
				g_esp = g_esp + 0x14u;
				if (eax == 0u)
				{
					g_esp = ebp_2;
					g_esp = g_esp + 4u;
					return eax;
				}
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				eax = UiElementSetColor(element, color);
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) + 3.0);
				f0 = FLOAT_AT(g_esp + 0x2Cu);
				MEMF(g_esp) = (float)x87_round(f0 + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &eax, &ignored_2, &ignored_3);
			}
		}
	}
	else
	{
		if (MissionMenuElement_second_shown(esi) != 0u)
		{
			second_picture = MissionMenuElement_second_picture(esi);
			if (second_picture != 0u)
			{
				edi_2 = MEM32(g_esp + 0x2Cu);
				ebx_2 = MEM32(g_esp + 0x24u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = second_picture;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElement_second_colour(esi);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
				edx = MissionMenuElementColourBlue & 0xFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ((((((uint32_t)MissionMenuElement_second_scroll(esi) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
				g_esp = g_esp + 0x34u;
				if (MissionMenuElement_second_mark(esi) != 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFFFFFFFFu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
					element = MEM32(g_esp);
					color = MEM32(g_esp + 4u);
					UiElementSetColor(element, color);
					MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) + 3.0);
					MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) + 3.0);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
					element = MEM32(g_esp);
					x = MEM32(g_esp + 4u);
					y = MEM32(g_esp + 8u);
					QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
					g_esp = g_esp + 0xCu;
				}
			}
		}
		first_picture = MissionMenuElement_first_picture(esi);
		edi_2 = MEM32(g_esp + 0x18u);
		ebx_2 = MEM32(g_esp + 0x20u);
		if (first_picture != 0u)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = first_picture;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &edx);
			g_esp = g_esp + 0xCu;
		}
		first_picture = MissionMenuElement_first_picture(esi);
		if (first_picture != 0u)
		{
			if ((uint32_t)MenuHighlightOn == 0u || (MEM8(ScreenElement_flags_VA(esi)) & 1u) == 0u)
			{
				L_0E7144 = first_picture != 0u;
				if (!L_0E7144)
					L_0E713A = true;
			}
			if (!L_0E7144)
			{
				if (!L_0E713A)
				{
					MEM32(g_esp + 0x14u) = MissionMenuElement_pulse(esi);
					f0 = (double)(int32_t)MEM32(g_esp + 0x14u);
					MEMF(g_esp + 0x10u) = (float)x87_round(f0 - 4.0);
					MEMF(g_esp + 0x14u) = (float)f0;
					f1 = FLOAT_AT(g_esp + 0x10u);
					ecx = MEM32(g_esp + 0x14u);
					MEM32(g_esp + 8u) = ecx;
					if (f1 < f0)
					{
						do
						{
							if (FLOAT_AT(g_esp + 8u) > 0.0f && FLOAT_AT(g_esp + 8u) <= 4.0)
							{
								f0 = FLOAT_AT(g_esp + 8u);
								g_esp = g_esp - 8u;
								f0 = x87_round(f0 + f0);
								MEMF(g_esp + 0x14u) = (float)f0;
								vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(f0 + (double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA));
								vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round(FLOAT_AT(g_esp + 0x14u) + (double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA));
								MEMD(g_esp) = x87_round(x87_round(x87_round(FLOAT_AT(g_esp + 0x10u) - FLOAT_AT(g_esp + 0x18u)) / x87_round(FLOAT_AT(g_esp + 0x1Cu) - FLOAT_AT(g_esp + 0x18u))) * 255.0);
								g_ecx = ecx;
								g_edx = edx;
								x86_call(crt_floor, 0x000E70B4u, 0);
								f0_2 = x87_pop();
								t2 = x87_ftol(f0_2);
								edx = t2 >> 32;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = (t2 << 24) | 0x4FBEF2u;
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
								element = MEM32(g_esp);
								color = MEM32(g_esp + 4u);
								UiElementSetColor(element, color);
								f0 = x87_round(FLOAT_AT(g_esp + 0x30u) - FLOAT_AT(g_esp + 0x18u));
								g_esp = g_esp + 8u;
								MEMF(g_esp + 4u) = (float)f0;
								MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) - FLOAT_AT(g_esp + 0x10u));
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
								element = MEM32(g_esp);
								x = MEM32(g_esp + 4u);
								y = MEM32(g_esp + 8u);
								QuadDrawClipped(element, x, y, &ignored, &ecx, &edx);
								f0 = x87_round((double)vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) - FLOAT_AT(g_esp + 0x18u));
								g_esp = g_esp + 0xCu;
								vcSprite_width(MissionMenuElementGUIMissionMenuSprite_VA) = (float)f0;
								vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) = (float)x87_round((double)vcSprite_height(MissionMenuElementGUIMissionMenuSprite_VA) - FLOAT_AT(g_esp + 0xCu));
							}
							f0 = x87_round(FLOAT_AT(g_esp + 8u) - 1.0);
							MEMF(g_esp + 8u) = (float)f0;
						} while (f0 > FLOAT_AT(g_esp + 0x10u));
					}
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MissionMenuElement_first_colour(esi);
					L_0E7148 = true;
				}
			}
		}
		if (L_0E7144 || L_0E7148 || MissionMenuElement_blank_quad(esi) != 0u)
		{
			if (L_0E7144 || !L_0E7148)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElement_first_colour(esi);
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			element = MEM32(g_esp);
			color = MEM32(g_esp + 4u);
			UiElementSetColor(element, color);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			g_esp = g_esp + 0x14u;
			if (MissionMenuElement_first_mark(esi) != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				color = MEM32(g_esp + 4u);
				UiElementSetColor(element, color);
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 3.0);
				MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				element = MEM32(g_esp);
				x = MEM32(g_esp + 4u);
				y = MEM32(g_esp + 8u);
				QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
				g_esp = g_esp + 0xCu;
			}
		}
		if ((MEM8(ScreenElement_flags_VA(esi)) & 1u) != 0u)
		{
			eax = MenuHighlightOn;
			if (eax != 0u)
			{
				g_esp = ebp_2;
				g_esp = g_esp + 4u;
				return eax;
			}
		}
		L_0E71C4 = MissionMenuElement_first_picture(esi) != 0u;
		if (!L_0E71C4)
		{
			eax = MissionMenuElement_blank_quad(esi);
			L_0E71C4 = eax != 0u;
		}
		if (L_0E71C4)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ((((((uint32_t)MissionMenuElement_first_scroll(esi) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | (MissionMenuElementColourBlue & 0xFFu);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
			element = MEM32(g_esp);
			color = MEM32(g_esp + 4u);
			UiElementSetColor(element, color);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &ignored, &ignored_2, &ignored_3);
			eax = MissionMenuElement_first_mark(esi);
			g_esp = g_esp + 0x14u;
			if (eax == 0u)
			{
				g_esp = ebp_2;
				g_esp = g_esp + 4u;
				return eax;
			}
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0xFFFFFFFFu;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
			element = MEM32(g_esp);
			color = MEM32(g_esp + 4u);
			eax = UiElementSetColor(element, color);
			MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 3.0);
			f0 = FLOAT_AT(g_esp + 0x20u);
			MEMF(g_esp) = (float)x87_round(f0 + 3.0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
			element = MEM32(g_esp);
			x = MEM32(g_esp + 4u);
			y = MEM32(g_esp + 8u);
			QuadDrawClipped(element, x, y, &eax, &ignored_2, &ignored_3);
			g_esp = ebp_2;
			g_esp = g_esp + 4u;
			return eax;
		}
	}
	g_esp = ebp_2;
	g_esp = g_esp + 4u;
	return eax;
}

/* Resolves the handle, toggles the +0x34 selected flag when +0x38 is set, marks +0x5C, and calls
   MissionMenuItemUpdateScrollOffsets. */
uint32_t MissionMenuItemToggleSelected(uint32_t element_handle)
{
	uint32_t zero = 0;
	uint32_t ignored = 0, ignored_2 = 0, mission_menu_element = 0, mission_menu_element_handle = 0, mission_menu_element_handle_2 = 0;

	mission_menu_element_handle = element_handle;
	if (mission_menu_element_handle != GameObjectLastHandle)
	{
		mission_menu_element_handle_2 = mission_menu_element_handle;
		GameObjectFromHandle(mission_menu_element_handle_2, &mission_menu_element, &ignored, &ignored_2);
	}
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
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_menu_element = 0, mission_menu_element_handle = 0, mission_menu_element_handle_2 = 0;

	esi = element_handle;
	if (esi != GameObjectLastHandle)
	{
		mission_menu_element_handle = esi;
		GameObjectFromHandle(mission_menu_element_handle, &mission_menu_element, &ignored, &ignored_2);
	}
	else
		mission_menu_element = GameObjectLastObject;
	mission_menu_element_handle_2 = esi;
	mission_menu_element_handle = esi;
	MissionMenuElement_second_shown(mission_menu_element) = 0u;
	MissionMenuElement_second_mark(mission_menu_element) = 0u;
	MissionMenuElement_first_mark(mission_menu_element) = 0u;
	MissionMenuElement_selected(mission_menu_element) = 0u;
	MissionMenuElement_first_offset_x_BITS(mission_menu_element) = 0u;
	MEM32(mission_menu_element + 0x48u) = 0u;
	MissionMenuElement_first_offset_y_BITS(mission_menu_element) = 0u;
	MissionMenuElement_second_offset_x_BITS(mission_menu_element) = 0u;
	MEM32(mission_menu_element + 0x54u) = 0u;
	MissionMenuElement_second_offset_y_BITS(mission_menu_element) = 0u;
	ScreenElementSendDeselect(mission_menu_element_handle, mission_menu_element_handle_2, &ignored_3, &esi);
}

/* Resolves the handle or GameObjectLastObject for the sentinel and returns whether +0x34 is nonzero. */
uint32_t MissionMenuItemIsSelected(uint32_t element_handle)
{
	uint32_t zero = 0;
	uint32_t eax = 0, element_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;

	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		zero = MEM32(eax + 0x34u) == 0u;
		eax = zero == 0u;
		return eax;
	}
	zero = MEM32(GameObjectLastObject + 0x34u) == 0u;
	eax = zero == 0u;
	return eax;
}

/* Sets the colour a mission item draws one of its two tiles in: with a nonzero second argument the first
   tile's (+0x3C), with zero the second's (+0x40); LevelSelectScreenShowLevel sets white for the levels
   open. */
void MissionMenuItemSetColour(uint32_t element_handle, uint32_t item, uint32_t colour)
{
	uint32_t eax = 0, element_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_colour = 0, saved_item = 0;

	saved_item = item;
	saved_colour = colour;
	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (saved_item == 0u)
	{
		MEM32(eax + 0x40u) = saved_colour;
		return;
	}
	MEM32(eax + 0x3Cu) = saved_colour;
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
	uint32_t eax = 0, element_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_mark = 0, saved_item = 0;

	saved_item = item;
	saved_mark = mark;
	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	if (saved_item != 0u)
	{
		MEM32(eax + 0x64u) = saved_mark;
		return;
	}
	MEM32(eax + 0x60u) = saved_mark;
}

/* Sets the word at +0x80 of a MissionMenuElement: LevelSelectScreenShowLevel sets it to 1 for a closed
   level of the group 7, and MissionMenuScreenElementDraw then draws the item's quad (the MainMenu sprite
   in the item's colour) even when it has no picture (+0x2C). */
void MissionMenuItemSetPlaceholder(uint32_t element_handle, uint32_t shown)
{
	uint32_t eax = 0, element_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_shown = 0;

	saved_shown = shown;
	element_handle_2 = element_handle;
	if (element_handle_2 != GameObjectLastHandle)
	{
		handle = element_handle_2;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		MEM32(eax + 0x80u) = saved_shown;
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
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	MissionEndTimerUpdate(ARG32(0), &eax_out, &edx_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void MissionEndStart_entry(void)
{
	uint32_t edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	MissionEndStart(ARG32(0), ARG32(1), &eax_out, &ecx_out, &ebx_out, &ebp_out, &esi_out);
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = MissionLogDraw(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionLogPlace_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	MissionLogPlace(g_ebx, g_ebp, g_esi, g_edi, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MissionLogReadPad_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	g_esi = MissionLogReadPad(g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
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
	MissionMenuScrollBarDraw(g_ebx, g_esi, g_edi, ARG32(1));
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
	g_eax = MissionMenuScreenElementDraw(g_edx, g_ebx, g_ebp, g_esi, g_edi);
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
