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
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, esi = 0;
	uint32_t saved_level = 0, saved_paint_design = 0;

	saved_paint_design = paint_design;
	saved_level = level;
	ebx = award;
	eax = AwardRankIncrement(ebx);
	ebp = eax;
	if (ebp == 0u)
		return ebp;
	if ((uint32_t)MissionUnlockCount == 8u)
		return 0u;
	edi = saved_paint_design;
	if (edi != 0xFFFFFFFFu)
	{
		eax = PaintDesignIsEarned(edi);
		if (eax != 0u)
			edi = 0xFFFFFFFFu;
		else
			PaintDesignEarn(edi);
	}
	esi = saved_level;
	if (esi == 0xFFFFFFFFu)
	{
		ecx = MissionUnlockCount;
		eax = (ecx * 3u) << 2;
		MEM32(eax + MissionUnlocks_VA) = ebx;
		MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
		MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi;
		MissionUnlockCount = ecx + 1u;
		return ebp;
	}
	eax = LevelIsUnlocked(esi);
	if (eax != 0u)
	{
		esi = 0xFFFFFFFFu;
		ecx = MissionUnlockCount;
		eax = (ecx * 3u) << 2;
		MEM32(eax + MissionUnlocks_VA) = ebx;
		MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
		MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi;
		MissionUnlockCount = ecx + 1u;
		return ebp;
	}
	LevelFinishMark(esi);
	ecx = MissionUnlockCount;
	eax = (ecx * 3u) << 2;
	MEM32(eax + MissionUnlocks_VA) = ebx;
	MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = edi;
	MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi;
	MissionUnlockCount = ecx + 1u;
	return ebp;
}

/* Checks each AwardRank against LevelGetCurrent, LevelIsOpen, StatsGetValue, AwardRankIncrement and
   LevelGroupCompletedCountMinimum progress, queues the newly unlocked award entries into the 0x2B5E00
   table, and hands them to AwardGrant, earning paint designs with PaintDesignEarn when
   PaintDesignIsEarned says they are not held. */
uint32_t AwardCheckUnlocks(void)
{
	uint16_t ebp = 0, edi = 0, esi = 0, value = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi_2 = 0, esi_2 = 0;
	uint32_t stack = 0, stack_14 = 0, stack_18 = 0;
	uint32_t jump_target = 0;

	eax = MissionCompleted;
	ebx = 0u;
	MissionUnlockCount = 0u;
	if (eax == 0u)
		return eax;
	eax = LevelGetCurrent();
	eax = LevelGroupCompletedCountIncrement(eax);
	esi = (uint16_t)eax;
	eax = VeritechChoiceOfPlayer(ebx);
	SavedGameRecordVeritechUsed(eax);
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
				AwardGrant(stack_18, stack_14, stack);
			}
			break;
		case 0x0180CEu:
			stack = 0xFFFFFFFFu;
			stack_14 = 3u;
			stack_18 = ebx;
			AwardGrant(stack_18, stack_14, stack);
			break;
		case 0x0180D8u:
			value = 2u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
				AwardGrant(0x12u, 0xFFFFFFFFu, 0xFFFFFFFFu);
			stack = 0xFFFFFFFFu;
			stack_14 = 0xFFFFFFFFu;
			stack_18 = 5u;
			AwardGrant(stack_18, stack_14, stack);
			break;
		case 0x0180FFu:
			value = 3u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				eax = LevelIsOpen(0x1Eu);
				if (eax != 0u)
					AwardGrant(0x12u, 0xFFFFFFFFu, 0xFFFFFFFFu);
			}
			stack = 0xFFFFFFFFu;
			stack_14 = 4u;
			stack_18 = 1u;
			AwardGrant(stack_18, stack_14, stack);
			break;
		case 0x018134u:
			value = 4u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
			{
				stack = 0xFFFFFFFFu;
				stack_14 = 0xFFFFFFFFu;
				stack_18 = 0x12u;
				AwardGrant(stack_18, stack_14, stack);
			}
			break;
		case 0x018151u:
			eax = AwardRank(0xCu);
			edi = (uint16_t)eax;
			if ((int32_t)(((int16_t)edi + 1u) * 3u) <= (int32_t)(int16_t)esi)
			{
				eax = AwardGrant(0xCu, 0xFFFFFFFFu, 0xFFFFFFFFu);
				if (eax != 0u && (uint16_t)edi == 2u)
				{
					stack = 0x49u;
					stack_14 = 7u;
					stack_18 = 0xDu;
					AwardGrant(stack_18, stack_14, stack);
				}
			}
			break;
		case 0x018193u:
			stack = 0x43u;
			stack_14 = 0xFFFFFFFFu;
			stack_18 = 0xBu;
			AwardGrant(stack_18, stack_14, stack);
			break;
		case 0x01819Bu:
			value = 5u;
			eax = PilotRankRaise(value);
			if (eax != 0u)
				AwardGrant(0x12u, 0xFFFFFFFFu, 0xFFFFFFFFu);
			stack = 0xFFFFFFFFu;
			stack_14 = 9u;
			stack_18 = 0xFu;
			AwardGrant(stack_18, stack_14, stack);
			break;
		case 0x0181BFu:
			eax = VeritechChoiceOfPlayer(ebx);
			if (eax == 1u)
			{
				stack = 0x41u;
				stack_14 = 6u;
				stack_18 = 0xAu;
				AwardGrant(stack_18, stack_14, stack);
			}
			break;
		case 0x0181D5u:
			eax = LevelGetCurrent();
			eax = LevelGroupCompletedCountGet(eax);
			esi = (uint16_t)eax;
			eax = AwardRank(0x11u);
			if ((int32_t)(((int16_t)eax + 1u) * 3u) <= (int32_t)(int16_t)esi)
			{
				stack = 0x3Fu;
				stack_14 = 0xAu;
				stack_18 = 0x11u;
				AwardGrant(stack_18, stack_14, stack);
			}
			break;
		case 0x018208u:
			break;
		}
	}
	eax = AwardRank(2u);
	esi = (uint16_t)eax;
	eax = StatsGetValue(0xDu);
	if ((int32_t)(((int16_t)esi + 1u) * 0x64u) <= (int32_t)eax)
	{
		eax = AwardRankIncrement(2u);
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
					AwardGrant(3u, 5u, 0x47u);
			}
		}
	}
	eax = AwardRank(4u);
	esi = (uint16_t)eax;
	eax = LevelGroupCompletedCountMinimum();
	if ((int32_t)((int16_t)esi * 2u + 2u) <= (int32_t)eax)
	{
		esi_2 = 0x3Du;
		eax = AwardRankIncrement(4u);
		if (eax != 0u && (uint32_t)MissionUnlockCount != 8u)
		{
			eax = LevelIsUnlocked(esi_2);
			if (eax != 0u)
				esi_2 = 0xFFFFFFFFu;
			else
				LevelFinishMark(esi_2);
			ecx = MissionUnlockCount;
			eax = (ecx * 3u) << 2;
			MEM32(eax + MissionUnlocks_VA) = 4u;
			MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = 0xFFFFFFFFu;
			MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = esi_2;
			MissionUnlockCount = ecx + 1u;
		}
	}
	ebp = 6u;
	eax = AwardRank(6u);
	edi_2 = 0x32u;
	esi = (uint16_t)eax;
	if ((uint16_t)esi == 3u)
	{
		ebp = 7u;
		eax = AwardRank(7u);
		edi_2 = 0x4Bu;
		ebx = 0x96u;
		esi = (uint16_t)eax;
		if ((uint16_t)esi == 3u)
		{
			ebp = 8u;
			eax = AwardRank(8u);
			edi_2 = 0x64u;
			ebx = 0x12Cu;
			esi = (uint16_t)eax;
		}
	}
	eax = StatsGetValue(0xEu);
	if ((int32_t)eax < (int32_t)(((int16_t)esi + 1u) * edi_2 + ebx))
		edi_2 = 0xFFFFFFFFu;
	else
	{
		esi_2 = (int16_t)ebp;
		eax = AwardRankIncrement(esi_2);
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
	eax = AwardRank(6u);
	if ((uint16_t)eax == 3u)
	{
		eax = AwardRank(7u);
		if ((uint16_t)eax == 3u)
		{
			eax = AwardRank(8u);
			if ((uint16_t)eax == 3u)
			{
				eax = AwardRank(9u);
				if ((uint16_t)eax == 0u)
					AwardGrant(9u, edi_2, 0x45u);
			}
		}
	}
	eax = AwardRank(0xEu);
	esi = (uint16_t)eax;
	eax = StatsGetValue(0x2Cu);
	if ((int32_t)(((int16_t)esi + 1u) * 0x32u) <= (int32_t)eax)
	{
		esi_2 = 8u;
		eax = AwardRankIncrement(0xEu);
		if (eax != 0u && (uint32_t)MissionUnlockCount != esi_2)
		{
			eax = PaintDesignIsEarned(esi_2);
			if (eax != 0u)
				esi_2 = edi_2;
			else
				PaintDesignEarn(esi_2);
			ecx = MissionUnlockCount;
			eax = (ecx * 3u) << 2;
			MEM32(eax + MissionUnlocks_VA) = 0xEu;
			MEM32(eax + UnlockEntry_paint_design_VA(MissionUnlocks_VA)) = esi_2;
			MEM32(eax + UnlockEntry_level_VA(MissionUnlocks_VA)) = edi_2;
			MissionUnlockCount = ecx + 1u;
		}
	}
	eax = AwardRank(0x10u);
	esi = (uint16_t)eax;
	eax = StatsGetValue(0xFu);
	if ((int32_t)(((int16_t)esi + 1u) * 0x32u) <= (int32_t)eax)
	{
		eax = AwardRankIncrement(0x10u);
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
	uint32_t always_shown = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0;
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
	ebp = MissionLogAddText(ebp, ebp);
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
		eax = vcObjectAddRef(saved_portrait);
		MEM32(esi + MissionMessage_portrait_VA(MissionMessages_VA)) = eax;
		return;
	}
	eax = TimedTextScreenHandle;
	if (eax != 0u)
		GameObjectDestroy(eax, &ignored, &ignored_2, &ignored_3);
	eax = Players(0);
	if (eax == 0u)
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
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &player, &ignored_2, &edx);
	else
		player = GameObjectLastObject;
	always_shown = esi;
	esi = saved_show_time;
	HUDScreenShowMessageBox(Player_hud(player), ebp, esi, always_shown, &ignored, &edx, &ebx);
	edi = saved_portrait;
	if (edi == 0u)
	{
		if (MEM8(ebx) == 0u)
			return;
		SpeechOpen(edx, ebx, &ignored, &ignored_2, &ebp, &esi);
		MissionMessageSoundPending = 1u;
		return;
	}
	eax = Players(0);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &player, &ignored_2, &edx);
	else
		player = GameObjectLastObject;
	HUDScreenShowMessagePortrait(Player_hud(player), edi, esi, &ignored, &edx);
	if (MEM8(ebx) == 0u)
		return;
	SpeechOpen(edx, ebx, &ignored, &ignored_2, &ebp, &esi);
	MissionMessageSoundPending = 1u;
}

/* Run each frame (GameUpdate): starts the sound of a message once its stream is read; and when the
   player's HUD has no message up, takes the queued message with the earlier time (the ones marked urgent
   first), shows it in the player's HUD (HUDScreenShowMessageBox, its portrait with
   HUDScreenShowMessagePortrait), plays its sound, and frees its record and its portrait. */
void MissionMessageQueueUpdate(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, right = 0;
	uint32_t t1 = 0, t2 = 0, t3 = 0;

	eax = MissionMessageSoundPending;
	ebx = 0u;
	ebp = 0xFFFFFFFFu;
	esi = 0xF423Fu;
	g_esp = g_esp - 0x24u;
	if ((int32_t)eax > 0 && eax == 1u)
	{
		SpeechIsLoaded(&eax, p_ecx);
		if (eax != 0u)
		{
			MissionMessageSoundPending = ebx;
			SpeechPlay(&ignored, p_ecx);
		}
	}
	eax = Players(0);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &player, p_ecx, &ignored_2);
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
	x86_rep_stos32(g_esp, 0u, 9u);
	right = vcScreenSafeWidth;
	MEM32(g_esp + 0x14u) = 5u;
	vcRectSet(g_esp, ebx, ebx, right, 0x64u);
	vcRectInflate(g_esp, 0xFFFFFFF1u, ebx);
	vcRectOffset(g_esp, ebx, 0x14u);
	ebp = ebp * 0x118u;
	eax = Players(0);
	MEM32(g_esp + 0x20u) = MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA));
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
	HUDScreenShowMessageBox(Player_hud(player), edx, MEM32(ebp + MissionMessage_show_time_VA(MissionMessages_VA)), esi, &ignored, &edx, &ebx);
	eax = MEM32(ebp + MissionMessage_portrait_VA(MissionMessages_VA));
	if (eax != 0u)
	{
		eax = Players(0);
		if (eax != GameObjectLastHandle)
			GameObjectFromHandle(eax, &player, &ignored_3, &ignored_2);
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
	uint32_t eax = 0, edx = 0;

	eax = delay_ms;
	if ((int32_t)eax < 0)
	{
		edx = PlayerCount;
		overflow = x86_overflow_sub32(edx, 2u, 0u);
		negative = (edx - 2u) >> 31;
		eax = ((((negative ^ overflow) == 0u) - 1u) & ~0x6D5u) + 0x128Eu;
	}
	edx = vcGameTime + eax;
	eax = check_failure;
	MissionEnding = 1u;
	MissionEndTime = edx;
	MissionEndChecksFailure = eax;
	MissionEndTimerOn = 1u;
	return eax;
}

/* Looks at the players and at the 32 objectives: MissionPlayerAlive when a player's object is there,
   MissionRequiredDone 0 when a required objective has no result, MissionOptionalDone 0 when another has
   none; clears MissionCompleted unless both a player lives and the required ones are done. */
uint32_t MissionStatusFlagsRefresh(void)
{
	uint32_t eax = 0, ebx = 0, esi = 0, ignored = 0, ignored_2 = 0, objective = 0, required = 0;

	esi = Players_VA;
	ebx = 0u;
	do
	{
		eax = MEM32(esi);
		if (eax != ebx)
		{
			ObjectHandleIsAlive(eax, &eax, &ignored, &ignored_2);
			if (eax != 0u)
				MissionPlayerAlive = 1u;
		}
		esi += 4u;
	} while ((int32_t)esi < 0x1BC988);
	MissionRequiredDone = 1u;
	esi = 0u;
	do
	{
		objective = ObjectiveGetEntry(esi);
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
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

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
					MissionEnding = esi;
					GameLoopExit = 1u;
					GameObjectPauseFamily(7u, esi, &eax, p_edx);
					MissionEndTimerOn = esi;
				}
			}
		}
		*p_eax = eax;
		return;
	}
	eax = Players(0);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, p_edx);
	else
		eax = GameObjectLastObject;
	PlayerViewResetFromSniper(eax, &ignored_2, p_edx, p_ebx, p_ebp);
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
		MissionEnding = esi;
		GameLoopExit = 1u;
		GameObjectPauseFamily(7u, esi, &eax, p_edx);
		MissionEndScreenUp = esi;
		MissionEndTimerOn = esi;
		*p_eax = eax;
		return;
	}
	ObjectHandleIsAlive(Players(0), &eax, &ignored, p_edx);
	if (eax != 0u && (uint32_t)MissionRequiredDone != esi)
	{
		eax = GameIsPaused();
		if (eax != 0u)
		{
			*p_eax = eax;
			return;
		}
		MissionEnding = esi;
		GameLoopExit = 1u;
		GameObjectPauseFamily(7u, esi, &eax, p_edx);
		MissionEndScreenUp = esi;
		MissionEndTimerOn = esi;
		*p_eax = eax;
		return;
	}
	MissionEndScreenUp = 1u;
	GameObjectPauseFamily(7u, esi, &ignored_2, &ignored_3);
	*p_eax = eax;
	GameSetPaused(1u, PlayerPorts(0), 1u, p_eax, p_edx);
}

/* Begins the end of a mission once: resets the players' views, sends each player's object message 1000,
   refreshes the mission flags (MissionStatusFlagsRefresh), starts the countdown (MissionEndTimerStart)
   and pauses the mission's objects (family 7). Called by the complete objective action, by
   GameSessionCheckEnd when the match is over and when a demo ends. */
void MissionEndStart(uint32_t check_failure, uint32_t delay_ms, uint32_t *p_eax, uint32_t *p_ecx, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, ecx_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0;
	uint32_t saved_delay_ms = 0, saved_check_failure = 0;

	g_esp = g_esp - 4u;
	saved_check_failure = check_failure;
	saved_delay_ms = delay_ms;
	MEM32(g_esp) = ecx;
	eax = MissionEnding;
	if (eax != 0u)
	{
		MissionEndUnused = 0u;
		ecx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_eax = eax;
		*p_ecx = ecx_2;
		return;
	}
	eax = Players(0);
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	PlayerViewResetFromSniper(eax, &ignored_3, &ignored_2, p_ebx, p_ebp);
	ecx_2 = Players(0);
	MEM32(g_esp) = 0u;
	if (ecx_2 == 0u)
		eax = 0u;
	else if (ecx_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ecx_2, &player, &ignored, &ignored_2);
		ecx_2 = Players(0);
		eax = Player_entity(player);
	}
	else
		eax = Player_entity(GameObjectLastObject);
	GameObjectSendMessage(0x3E8u, eax, ecx_2, g_esp, 4u, 0u, &ignored_3, &ignored, &ignored_2, p_esi);
	eax = Players(1);
	if (eax == 0u)
	{
		MissionStatusFlagsRefresh();
		MissionEndTimerStart(saved_check_failure, saved_delay_ms);
		GameObjectPauseFamily(7u, 1u, &eax, &ignored_2);
		MissionEndUnused = 0u;
		ecx_2 = MEM32(g_esp);
		g_esp = g_esp + 4u;
		*p_eax = eax;
		*p_ecx = ecx_2;
		return;
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	PlayerViewResetFromSniper(eax, &ignored_3, &ignored_2, p_ebx, p_ebp);
	ecx_2 = Players(1);
	if (ecx_2 == 0u)
		eax = 0u;
	else if (ecx_2 != GameObjectLastHandle)
	{
		GameObjectFromHandle(ecx_2, &player, &ignored, &ignored_2);
		ecx_2 = Players(1);
		eax = Player_entity(player);
	}
	else
		eax = Player_entity(GameObjectLastObject);
	GameObjectSendMessage(0x3E8u, eax, ecx_2, g_esp, 4u, 0u, &ignored_3, &ignored, &ignored_2, p_esi);
	MissionStatusFlagsRefresh();
	MissionEndTimerStart(saved_check_failure, saved_delay_ms);
	GameObjectPauseFamily(7u, 1u, &eax, &ignored_2);
	MissionEndUnused = 0u;
	ecx_2 = MEM32(g_esp);
	g_esp = g_esp + 4u;
	*p_eax = eax;
	*p_ecx = ecx_2;
}

/* Draws a line of the level's MissionFailedVoiceSet: from the dead_lines when Players(0) is not alive,
   else from the alive_lines; 0 with no set or an empty list. */
void MissionFailedVoicePickLine(uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t eax = 0, ecx = 0, edi = 0, esi = 0, ignored = 0;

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
	ObjectHandleIsAlive(Players(0), &eax, &ignored, p_edx);
	if (eax != 0u)
	{
		if ((int32_t)esi <= 0)
		{
			eax = 0u;
			*p_eax = eax;
			return;
		}
		eax = vcRandom();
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
	eax = vcRandom();
	*p_edx = x86_urem64(0u, eax, edi);
	eax = MEM32(MissionFailedVoiceRow_dead_lines(MissionFailedVoiceLists((uint32_t)MissionFailedVoiceSet)) + *p_edx * 4u);
	*p_eax = eax;
}

/* Once a frame: opens the failure line once nothing is being said (MissionFailedVoiceState 0), plays it
   when loaded (1) and marks it over (-1) when it has played (2). */
uint32_t MissionFailedVoiceUpdate(uint32_t ecx, uint32_t edx, uint32_t ebp, uint32_t object_handle)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, ignored_2 = 0;

	edi = object_handle;
	if (edi != GameObjectLastHandle)
	{
		GameObjectFromHandle(edi, &eax, &ecx, &edx);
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
			SpeechOpen(edx, eax, &ignored, &ignored_2, &ebp, &esi);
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
	x86_rep_stos32(Objectives_VA, 0u, 0xC0u);
	ObjectiveCount = 0u;
	ObjectiveTargetOn = 0u;
	ObjectiveTargetPosition_BITS(0) = 0u;
	ObjectiveTargetPosition_BITS(1) = 0u;
	ObjectiveTargetPosition_BITS(2) = 0u;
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
	uint32_t ecx = 0, edx = 0, objective = 0;

	objective = objective_index * 3u;
	ecx = MEM32(objective * 8u + Objectives_VA);
	objective = objective * 8u + Objectives_VA;
	edx = 0u;
	if (ecx == 0u)
		ObjectiveCount = ObjectiveCount + 1u;
	ecx = text_number;
	MEM32(objective + 8u) = detail_text;
	MEM32(objective + 0x14u) = required;
	MEM32(objective) = 1u;
	MEM32(objective + 4u) = ecx;
	MEM32(objective + 0xCu) = edx;
	MEM32(objective + 0x10u) = edx;
	if (show_message != edx)
		MissionMessageShow(ecx, 0x1770u, edx, sound, sound_name);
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
	uint32_t eax = 0, ebx = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, node = 0;
	uint32_t stack = 0, saved_esi = 0, stack_4C = 0;

	ebx = position;
	MEMF(ebx) = (float)(double)ObjectiveTargetPosition(0);
	MEM32(ebx + 4u) = ObjectiveTargetPosition_BITS(1);
	MEM32(ebx + 8u) = ObjectiveTargetPosition_BITS(2);
	ecx = ObjectiveTargetObject;
	MEM32(target_handle) = ecx;
	g_esp = g_esp - 0x30u;
	if (ecx == 0u)
	{
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	if (ecx != GameObjectLastHandle)
	{
		GameObjectFromHandle(ecx, &eax, &ignored, &ignored_2);
		ecx = ObjectiveTargetObject;
	}
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x30u;
		return 0u;
	}
	if ((ecx & 0x3F800u) != 0x800u)
	{
		if (ecx != GameObjectLastHandle)
			GameObjectFromHandle(ecx, &node, &ignored, &ignored_2);
		else
			node = GameObjectLastObject;
		if (node != 0u)
		{
			MEM32(ebx) = Node_position_BITS(node)[0];
			MEM32(ebx + 4u) = Node_position_BITS(node)[1];
			MEM32(ebx + 8u) = Node_position_BITS(node)[2];
		}
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	PlayerStandInEntityNodeGetObject(ecx, &eax, &ignored);
	ecx = ObjectiveTargetObject;
	if (eax == 0u)
	{
		if (ecx != GameObjectLastHandle)
			GameObjectFromHandle(ecx, &node, &ignored, &ignored_2);
		else
			node = GameObjectLastObject;
		if (node != 0u)
		{
			MEM32(ebx) = Node_position_BITS(node)[0];
			MEM32(ebx + 4u) = Node_position_BITS(node)[1];
			MEM32(ebx + 8u) = Node_position_BITS(node)[2];
		}
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	PlayerStandInEntityNodeGetObject(ecx, &eax, &ignored);
	esi = eax;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &eax, &ignored, &ignored_2);
	else
		eax = GameObjectLastObject;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x30u;
		return 0u;
	}
	stack = g_esp;
	saved_esi = esi;
	stack_4C = 0u;
	x86_rep_stos32(g_esp, 0u, 0xCu);
	GameObjectSendMessage(0xF003u, stack_4C, saved_esi, stack, 0x30u, 0u, &eax, &ignored, &ignored_2, &esi);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x30u;
		return ObjectiveTargetOn;
	}
	ecx = MEM32(g_esp + 0x28u);
	edx = MEM32(g_esp + 0x2Cu);
	MEM32(ebx) = MEM32(g_esp + 0x24u);
	eax = ObjectiveTargetOn;
	MEM32(ebx + 4u) = ecx;
	MEM32(ebx + 8u) = edx;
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
	uint32_t chapter = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, index = 0, level_select_screen = 0;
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
	eax = MissionMenuItemIsSelected(MEM32(level_select_screen + ebx * 4u + 0x164u));
	edi = eax + ebx * 2u;
	eax = (uint32_t)LevelSelectScreen_chapter(level_select_screen) << 3;
	ebp = MEM32(eax + LevelSelectChapterRanges_VA) + edi;
	stack_1FFFFC = edi;
	if ((int32_t)edi < (int32_t)MEM32(eax + ChapterLevelRange_level_count_VA(LevelSelectChapterRanges_VA)))
	{
		eax = LevelIsOpen(ebp);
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
				eax = LevelIsOpen(eax);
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
					eax = LevelIsOpen(ecx);
					if (eax == 0u)
						return eax;
				}
				eax = MissionMenuItemIsSelected(MEM32(level_select_screen + ebx * 4u + 0x164u));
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
			eax = MissionMenuElementStartPulse(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * -0.5))) * 4u)));
			return eax;
		}
		index = edi;
		MenuListSetSelectedIndex(saved_arg0, index, &ignored, &level_select_screen);
		ebp &= ~1u;
		eax = LevelIsOpen(ebp);
		if (eax == 0u)
		{
			stack = 0u;
			stack_18 = MEM32(level_select_screen + 0x138u);
		}
		else
		{
			eax = LevelIsOpen(ebp + 1u);
			if (eax == 0u)
			{
				stack = 0u;
				stack_18 = MEM32(level_select_screen + 0x138u);
				ScreenElementSetVisible(stack_18, stack, &ignored, &ignored_2);
				eax = MissionMenuElementStartPulse(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * -0.5))) * 4u)));
				return eax;
			}
			stack = 1u;
			stack_18 = MEM32(level_select_screen + 0x138u);
		}
		ScreenElementSetVisible(stack_18, stack, &ignored, &ignored_2);
		eax = MissionMenuElementStartPulse(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)stack_1FFFFC * -0.5))) * 4u)));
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
	uint32_t chapter_switch = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, level_select_screen = 0;
	uint32_t saved_ebp = 0, stack_C = 0, stack = 0, stack_24 = 0, stack_28 = 0, saved_arg3 = 0, saved_own_handle = 0;
	double f0 = 0;

	g_esp = g_esp - 4u;
	saved_own_handle = own_handle;
	saved_arg3 = arg3;
	ebx = own_handle;
	level_select_screen = eax;
	edi = arg3;
	MEM32(g_esp) = Screen_port(level_select_screen);
	DoNothing();
	if ((uint32_t)LevelSelectScreen_chapter(level_select_screen) == 7u)
		PadCountOpenPorts();
	chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen);
	if (chapter_switch != 0u)
		GameObjectSendMessage(0x32CBu, ebx, chapter_switch, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3, &level_select_screen);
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
						eax_2 = LevelIsOpen(ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u));
						if (eax_2 == 0u)
						{
							g_esp = g_esp + 4u;
							return;
						}
						LevelSetCurrent(ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u));
						ScreenSetActive(ebx, 0u);
						ScreenSetActive(MEM32(level_select_screen + 0x20u), edi);
						eax_2 = AnyPadStartOrAPressed(g_esp);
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
								eax_2 = ChapterSwitchScreenGetRightTrigger(eax_2);
								stack_24 = eax_2;
								eax_2 = ScreenGetOpenedFlag(MEM32(level_select_screen + 0x140u));
								LevelCycleUntilOpen(saved_own_handle, level_select_screen, eax_2, stack_24);
							}
							MissionMenuCursorMove(saved_own_handle, level_select_screen, ebx, ebp, stack_C, stack);
							ebx = (ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u)) & ~1u;
							eax_2 = LevelIsOpen(ebx);
							if (eax_2 == 0u)
							{
								stack_24 = 0u;
								stack_28 = MEM32(level_select_screen + 0x138u);
							}
							else
							{
								eax_2 = LevelIsOpen(ebx + 1u);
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
							ScreenElementSetVisible(stack_28, stack_24, &ignored, &ignored_3);
							eax_2 = MEM32(level_select_screen + 0x18u);
							if ((int32_t)eax_2 < 0)
							{
								if (vcPad_pressed_x(vcPads(0)) != 0u || vcPad_pressed_x(vcPads(1)) != 0u || vcPad_pressed_x(vcPads(2)) != 0u)
								{
									MissionMenuItemToggleSelected(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u)));
									eax_2 = MissionMenuItemIsSelected(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u)));
									MenuListSetSelectedIndex(saved_own_handle, eax_2 - (x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5)) << 1), &ignored, &level_select_screen);
									stack_24 = MEM32(level_select_screen + 0x10u);
									eax_2 = vcObjectListGetNext(LevelSelectScreenToggleSounds_VA);
									vcSoundPlayAtPoint(eax_2, stack_24);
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
										LevelSetCurrent(ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u));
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
								LevelSetCurrent(ChapterLevelRange_first_level(LevelSelectChapterRanges(MEM32(level_select_screen + 0x124u))) + MEM32(level_select_screen + 0x128u));
								MEM32(level_select_screen + 0x228u) = 1u;
								g_esp = g_esp + 4u;
								return;
							}
							MissionMenuItemToggleSelected(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u)));
							eax_2 = MissionMenuItemIsSelected(MEM32((uint32_t)(level_select_screen + (0x59u - x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5))) * 4u)));
							MenuListSetSelectedIndex(saved_own_handle, eax_2 - (x87_ftol(x87_round((double)(int32_t)MEM32(level_select_screen + 0x128u) * -0.5)) << 1), &ignored, &level_select_screen);
							stack_24 = MEM32(level_select_screen + 0x10u);
							eax_2 = vcObjectListGetNext(LevelSelectScreenToggleSounds_VA);
							vcSoundPlayAtPoint(eax_2, stack_24);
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
	uint32_t count = 0, eax = 0, ecx = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_log_screen = 0;

	eax = MissionLogScreenHandle;
	g_esp = g_esp - 0x80u;
	if (eax == 0u)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	esi = text_number;
	if ((int32_t)esi < 0)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &mission_log_screen, &ignored, &ignored_2);
	else
		mission_log_screen = GameObjectLastObject;
	count = MissionLogScreen_count(mission_log_screen);
	if ((int32_t)(count + 1u) >= 0x20)
	{
		g_esp = g_esp + 0x80u;
		return ebp;
	}
	MEM32(mission_log_screen + count * 4u + 0x124u) = esi;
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
	MenuListScreenSetTexts(MissionLogScreen_list(mission_log_screen), g_esp, MissionLogScreen_count(mission_log_screen), kind, &ignored_3, &ebp);
	g_esp = g_esp + 0x80u;
	return ebp;
}

/* Sends the draw message (0x32CA) to the mission log, if there is one. */
uint32_t MissionLogDraw(uint32_t esi)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = MissionLogScreenHandle;
	if (eax != 0u)
		GameObjectSendMessage(0x32CAu, eax, eax, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
	return esi;
}

/* Places the mission log's list at a point, 520 x 280 (MenuListScreenSetBounds). */
void MissionLogPlace(uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t list_position, uint32_t placement)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, mission_log_screen = 0;
	uint32_t saved_placement = 0, saved_list_position = 0;

	saved_list_position = list_position;
	saved_placement = placement;
	eax = MissionLogScreenHandle;
	if (eax == 0u)
		return;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &mission_log_screen, &ignored, &ignored_2);
	else
		mission_log_screen = GameObjectLastObject;
	MenuListScreenSetBounds(MissionLogScreen_list(mission_log_screen), saved_list_position, saved_placement, 0x208u, 0x118u, 0x10u, 2u, &ebx, &ebp, &esi, &edi);
}

/* Tells the mission log to read the pad (0x32CB), if there is one. */
uint32_t MissionLogReadPad(uint32_t esi)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = MissionLogScreenHandle;
	if (eax != 0u)
		GameObjectSendMessage(0x32CBu, eax, eax, 0u, 0u, 0u, &ignored, &ignored_2, &ignored_3, &esi);
	return esi;
}

/* Initializes a screen element with ScreenInitialize, sets scrollbar flags, creates a GameObject with
   GameObjectCreate, sets its size with TextLabelElementSetSize, and inserts it into a list with
   ScreenAddElement. */
void MissionMenuScrollBarCreate(uint32_t eax, uint32_t edx, uint32_t esi, uint32_t screen_handle)
{
	uint32_t eax_2 = 0, ebp = 0, ecx = 0, edi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	ebp = screen_handle;
	g_esp = g_esp - 0x1Cu;
	ScreenInitialize(edx, ebp, eax);
	x86_rep_stos32(g_esp, 0u, 7u);
	edi = esi + 0x14Cu;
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
	MEM32(g_esp + 0x14u) = ebp;
	vcRectCopy(edi, esi);
	vcRectCopy(g_esp, edi);
	ecx = MEM32(g_esp + 4u);
	eax_2 = MEM32(g_esp + 8u);
	edi = MEM32(g_esp + 0xCu);
	MEM32(g_esp) = MEM32(g_esp) + 0x3Bu;
	MEM32(g_esp + 4u) = ecx + 2u;
	MEM32(g_esp + 8u) = eax_2 - 0x83u;
	MEM32(g_esp + 0xCu) = edi + 0x10u;
	GameObjectCreate(0xCu, 1u, g_esp, 0x1Cu, &eax_2, &ignored_3, &ignored_2);
	ChapterSwitchScreen_scroll_label(esi) = eax_2;
	if (eax_2 != 0u)
	{
		TextLabelElementSetSize(eax_2, 0x41800000u);
		ScreenAddElement(ebp, ChapterSwitchScreen_scroll_label(esi), &ignored, &ignored_3);
		ScreenElementSendSelect(ebp, ChapterSwitchScreen_scroll_label(esi), &ignored, &ignored_3, &esi);
	}
	g_esp = g_esp + 0x1Cu;
}

/* Draws the mission menu scrollbar arrows and track by calling QuadDrawClipped with various static
   rectangles, and calls ScreenDrawElements at the end. */
void MissionMenuScrollBarDraw(uint32_t ebx, uint32_t esi, uint32_t edi, uint32_t screen_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, ignored_3 = 0;
	uint32_t stack = 0, saved_screen_handle = 0;

	saved_screen_handle = screen_handle;
	StringTableGet();
	vcSprite_width_BITS(ChapterSwitchScreenHeaderLeftSprite_VA) = 0x43220000u;
	vcSprite_width_BITS(ChapterSwitchScreenHeaderRightSprite_VA) = 0x43222666u;
	stack = ChapterSwitchScreen_bar_x(esi) + 0x10u;
	QuadDrawClipped(ChapterSwitchScreenHeaderLeftSprite_VA, float_to_bits((float)x87_round((double)(int32_t)stack - 1.15f)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi)), &ignored, &ignored_2, &ignored_3);
	QuadDrawClipped(ChapterSwitchScreenHeaderRightSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + (double)vcSprite_width(ChapterSwitchScreenHeaderLeftSprite_VA)) + 16.0) - 2.15f)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi)), &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_left_arrow(esi) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollLeftSprite_VA, float_to_bits((float)x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 24.0) - 3.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi)), &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_right_arrow(esi) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollRightSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 265.0) - 16.0) + 4.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi)), &ignored, &ignored_2, &ignored_3);
	x86_call(vcTextSetSize_entry, 0x000B8E42u, 1, 0x41800000u);
	x87_pop();
	x86_call(vcTextSetSize_entry, 0x000B8E4Eu, 1, 0x41600000u);
	x87_pop();
	if (ChapterSwitchScreen_buttons_shown(esi) != 0u)
	{
		QuadDrawClipped(ChapterSwitchScreenButtonLeftSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 24.0) - 3.0) + 21.0)), float_to_bits((float)x87_round((double)(int32_t)ChapterSwitchScreen_bar_y(esi) - 2.0)), &ignored, &ignored_2, &ignored_3);
		QuadDrawClipped(ChapterSwitchScreenButtonRightSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 322.0) - 16.0) - 18.0)), float_to_bits((float)x87_round((double)(int32_t)ChapterSwitchScreen_bar_y(esi) - 2.0)), &ignored, &ignored_2, &ignored_3);
	}
	if (ChapterSwitchScreen_scroll_left(esi) != 0u && ChapterSwitchScreen_buttons_shown(esi) != 0u && ChapterSwitchScreen_left_arrow(esi) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollLeftActiveSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 24.0) - 3.0) + 2.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi)), &ignored, &ignored_2, &ignored_3);
	if (ChapterSwitchScreen_scroll_right(esi) != 0u && ChapterSwitchScreen_buttons_shown(esi) != 0u && ChapterSwitchScreen_right_arrow(esi) != 0u)
		QuadDrawClipped(ChapterSwitchScreenScrollRightActiveSprite_VA, float_to_bits((float)x87_round(x87_round(x87_round((double)(int32_t)ChapterSwitchScreen_bar_x(esi) + 265.0) - 16.0) + 4.0)), float_to_bits((float)(double)(int32_t)ChapterSwitchScreen_bar_y(esi)), &ignored, &ignored_2, &ignored_3);
	ScreenDrawElements(saved_screen_handle, stack, &ignored, &ebx, &esi, &edi);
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
	uint32_t eax_2 = 0, ebx = 0, edx = 0, first_scroll_step = 0, mission_menu_element = 0;
	uint32_t t1 = 0, t2 = 0;
	double f0 = 0, first_offset_x = 0, second_offset_y = 0, t3 = 0, t4 = 0, t5 = 0;

	mission_menu_element = object;
	eax = MissionMenuElement_pulse(mission_menu_element);
	ebx = 0u;
	if (eax <= 0u)
	{
		if (eax == ebx)
		{
			eax_2 = time;
			if (MissionMenuElement_pulse_time(mission_menu_element) + 0x3E8u < eax_2)
			{
				MissionMenuElement_pulse_time(mission_menu_element) = eax_2;
				MissionMenuElement_pulse(mission_menu_element) = 1u;
			}
		}
	}
	else
	{
		edx = time;
		if (MissionMenuElement_pulse_time(mission_menu_element) + 0x32u < edx)
		{
			eax++;
			MissionMenuElement_pulse_time(mission_menu_element) = edx;
			MissionMenuElement_pulse(mission_menu_element) = eax;
			if (eax > 6u)
			{
				MissionMenuElement_pulse(mission_menu_element) = ebx;
				MissionMenuElement_pulse_time(mission_menu_element) = edx;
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
	uint32_t ecx = 0;
	uint32_t saved_time = 0, saved_entry = 0;

	saved_entry = entry;
	saved_time = time;
	ScreenElementInitialize(eax, edi, 0u);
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
	MEM32(saved_entry + 8u) = MissionMenuScreenElementUpdate_VA;
}

/* Draws a MissionMenuScreenElement by calling QuadDrawClipped for its quads and UiElementSetColor for
   its draw state, using the element's position, size and color fields. */
uint32_t MissionMenuScreenElementDraw(uint32_t edx, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi)
{
	bool L_0E6F04 = false, L_0E713A = false, L_0E7144 = false, L_0E7148 = false, L_0E71C4 = false, L_0E7240 = false, L_0E74F0 = false;
	uint32_t eax = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, first_picture = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, second_picture = 0, selected = 0;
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
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElement_first_colour(esi);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
			g_esp = g_esp + 0x20u;
			if (MissionMenuElement_second_shown(esi) != 0u || (MEM8(ScreenElement_flags_VA(esi)) & 1u) == 0u || (uint32_t)MenuHighlightOn == 0u)
			{
				edx = MissionMenuElementColourBlue & 0xFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ((((((uint32_t)MissionMenuElement_first_scroll(esi) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
				g_esp = g_esp + 0x14u;
			}
			if (MissionMenuElement_first_mark(esi) != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 3.0);
				MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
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
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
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
							UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
							f0 = x87_round(FLOAT_AT(g_esp + 0x3Cu) - FLOAT_AT(g_esp + 0x18u));
							g_esp = g_esp + 8u;
							MEMF(g_esp + 4u) = (float)f0;
							MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) - FLOAT_AT(g_esp + 0x10u));
							g_esp = g_esp - 4u;
							MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
							QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ecx, &edx);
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
			UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
			g_esp = g_esp + 0x14u;
			if (MissionMenuElement_second_mark(esi) != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) + 3.0);
				MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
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
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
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
				eax = UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) + 3.0);
				f0 = FLOAT_AT(g_esp + 0x2Cu);
				MEMF(g_esp) = (float)x87_round(f0 + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &eax, &ignored_2, &ignored_3);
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
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElement_second_colour(esi);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
				edx = MissionMenuElementColourBlue & 0xFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ((((((uint32_t)MissionMenuElement_second_scroll(esi) << 8) | (MissionMenuElementColourRed & 0xFFu)) << 8) | (MissionMenuElementColourGreen & 0xFFu)) << 8) | edx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
				g_esp = g_esp + 0x34u;
				if (MissionMenuElement_second_mark(esi) != 0u)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = 0xFFFFFFFFu;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
					UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
					MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x34u) + 3.0);
					MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x2Cu) + 3.0);
					g_esp = g_esp - 4u;
					MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
					QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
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
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &edx);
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
								UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
								f0 = x87_round(FLOAT_AT(g_esp + 0x30u) - FLOAT_AT(g_esp + 0x18u));
								g_esp = g_esp + 8u;
								MEMF(g_esp + 4u) = (float)f0;
								MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) - FLOAT_AT(g_esp + 0x10u));
								g_esp = g_esp - 4u;
								MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
								QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ecx, &edx);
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
			UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMissionMenuSprite_VA;
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
			g_esp = g_esp + 0x14u;
			if (MissionMenuElement_first_mark(esi) != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFFFFFFFFu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
				MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 3.0);
				MEMF(g_esp) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) + 3.0);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
				QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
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
			UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = edi_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementGUIMainMenuSprite_VA;
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &ignored, &ignored_2, &ignored_3);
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
			eax = UiElementSetColor(MEM32(g_esp), MEM32(g_esp + 4u));
			MEMF(g_esp + 4u) = (float)x87_round(FLOAT_AT(g_esp + 0x28u) + 3.0);
			f0 = FLOAT_AT(g_esp + 0x20u);
			MEMF(g_esp) = (float)x87_round(f0 + 3.0);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = MissionMenuElementPictureSprite_VA;
			QuadDrawClipped(MEM32(g_esp), MEM32(g_esp + 4u), MEM32(g_esp + 8u), &eax, &ignored_2, &ignored_3);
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, mission_menu_element = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &mission_menu_element, &ignored, &ignored_2);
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
	uint32_t esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mission_menu_element = 0;

	esi = element_handle;
	if (esi != GameObjectLastHandle)
		GameObjectFromHandle(esi, &mission_menu_element, &ignored, &ignored_2);
	else
		mission_menu_element = GameObjectLastObject;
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
	ScreenElementSendDeselect(esi, esi, &ignored_3, &esi);
}

/* Resolves the handle or GameObjectLastObject for the sentinel and returns whether +0x34 is nonzero. */
uint32_t MissionMenuItemIsSelected(uint32_t element_handle)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;

	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
		zero = MEM32(eax + 0x34u) == 0u;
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_colour = 0, saved_item = 0;

	saved_item = item;
	saved_colour = colour;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_mark = 0, saved_item = 0;

	saved_item = item;
	saved_mark = mark;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
	uint32_t eax = 0, ignored = 0, ignored_2 = 0;
	uint32_t saved_shown = 0;

	saved_shown = shown;
	eax = element_handle;
	if (eax != GameObjectLastHandle)
	{
		GameObjectFromHandle(eax, &eax, &ignored, &ignored_2);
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
