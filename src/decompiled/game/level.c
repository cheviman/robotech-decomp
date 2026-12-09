/**
 *    Name:        game/level.c
 *    Description: the level: loading it, its settings, its bounds and what a mission needs of it
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Whether the level has two PlayerStandInEntityNodes (the first two found), as a two player level has. */
uint32_t LevelHasTwoPlayerStandIns(void)
{
	uint32_t eax = 0, index = 0;

	index = 0u;
	eax = PlayerStandInEntityNodeFindNthPlayer(index);
	if (eax != 0u)
	{
		index = 1u;
		eax = PlayerStandInEntityNodeFindNthPlayer(index);
		if (eax != 0u)
		{
			eax = 1u;
			return eax;
		}
	}
	eax = 0u;
	return eax;
}

/* Not a function: the return of LevelHasTwoPlayerStandIns, which the disassembler cut off as a function
   of its own: a lone ret. Nothing calls it. */
void LevelHasTwoPlayerStandInsReturn(void)
{
}

/* Sets a level's AI up: the path graph, the fire steps, the movement pattern figures and the target
   list, then every EntityAI (AIInitialize), their lock-on, and the first check of each one's target. */
void LevelAIInitialize(uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	PathNodeGraphBuild();
	AIDataInitFireSteps();
	AIFireStepsInit();
	MovementPatternFiguresCreate(p_ebp, p_esi, p_edi);
	AIsInitialize(p_eax, p_ebx);
}

/* The last call of LevelAIInitialize (entered 0x14 bytes in): AIsInitialize with dummy output pointers,
   returning its eax. */
uint32_t LevelAIInitializeTail(void)
{
	uint32_t eax = 0, ignored = 0;

	AIsInitialize(&eax, &ignored);
	return eax;
}

/* The number of levels in Levels: the entries before the one whose flags are -1. */
uint32_t LevelCount(void)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	eax = 0u;
	if (Level_flags(Levels(0)) == 0xFFFFFFFFu)
		return eax;
	ecx = Levels_VA;
	do
	{
		edx = MEM32(ecx + 0x54u);
		ecx += 0x54u;
		eax++;
	} while (edx != 0xFFFFFFFFu);
	return eax;
}

/* A level's entry in Levels, by its number. */
uint32_t LevelGet(uint32_t level)
{
	uint32_t eax = 0;

	eax = Levels(level);
	return eax;
}

/* Sets the level being played (LevelCurrent). Hands back the one before. */
uint32_t LevelSetCurrent(uint32_t level)
{
	uint32_t eax = 0;

	eax = LevelCurrent;
	LevelCurrent = level;
	return eax;
}

/* The level being played (LevelCurrent). */
uint32_t LevelGetCurrent(void)
{
	uint32_t eax = 0;

	eax = LevelCurrent;
	return eax;
}

/* Formats the level's file path from Level_file_VA(Levels(level_index)) into the static buffer at
   0x1E6358 with crt_sprintf and returns that buffer. */
uint32_t LevelBuildFilePath(uint32_t edx, uint32_t level_index)
{
	uint32_t arg2 = 0, buffer = 0, eax = 0, format = 0;

	arg2 = Level_file_VA(Levels(level_index));
	format = LevelFileNameFormat_VA;
	buffer = LevelFilePath_VA;
	g_edx = edx;
	x86_call(crt_sprintf, 0x0002504Cu, 3, buffer, format, arg2);
	eax = LevelFilePath_VA;
	return eax;
}

/* Returns the static level file path buffer at 0x1E6358 that LevelBuildFilePath fills. */
uint32_t LevelGetFilePath(void)
{
	uint32_t eax = 0;

	eax = LevelFilePath_VA;
	return eax;
}

/* Whether a level can be chosen: never one not shown on its own; every other with the code that unlocks
   every mission (Cheats' 2) or while LevelsAllOpen is set; a versus arena with its flag 0x20 or
   MULTIMAYHEM's cheat (0x100); one with its flag 8 once every other level of its chapter shown on its
   own is finished; any other once the levels it requires are finished. */
uint32_t LevelIsOpen(uint32_t level)
{
	uint8_t ebx = 0;
	uint16_t eax_2 = 0, esi_2 = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, level_2 = 0, mask = 0;
	uint32_t t1 = 0;

	level_2 = level;
	t1 = Levels(level_2);
	esi = t1;
	if (t1 == 0u || (MEM8(esi) & 4u) != 0u)
	{
		eax = 0u;
		return eax;
	}
	mask = 2u;
	eax = CheatIsOn(mask);
	if (eax != 0u || LevelsAllOpen != 0u)
	{
		eax = 1u;
		return eax;
	}
	eax = MEM32(esi);
	if ((eax & 0x80000u) != 0u)
	{
		if ((eax & 0x20u) == 0u)
		{
			mask = 0x100u;
			eax = CheatIsOn(mask);
			if (eax == 0u)
			{
				eax = 0u;
				return eax;
			}
		}
		eax = 1u;
		return eax;
	}
	if ((eax & 8u) == 0u)
	{
		eax_2 = MEM16(esi + 4u);
		ecx = 1u;
		edx = 1u;
		if (eax_2 != 0xFFFFu)
		{
			if ((MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)eax_2))) & 1u) == 0u)
				ecx = 0u;
		}
		else
		{
			if (MEM16(esi + 6u) == eax_2)
			{
				eax = 1u;
				return eax;
			}
			if (eax_2 != eax_2)
			{
				if ((MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)eax_2))) & 1u) == 0u)
					ecx = 0u;
				esi_2 = MEM16(esi + 6u);
				if (esi_2 != 0xFFFFu && (MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)esi_2))) & 1u) == 0u)
					edx = 0u;
				if (ecx == 0u || edx == 0u)
				{
					eax = 0u;
					return eax;
				}
				eax = 1u;
				return eax;
			}
		}
		esi_2 = MEM16(esi + 6u);
		if (esi_2 != 0xFFFFu && (MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)esi_2))) & 1u) == 0u)
			edx = 0u;
		if (ecx == 0u || edx == 0u)
		{
			eax = 0u;
			return eax;
		}
		eax = 1u;
		return eax;
	}
	eax = LevelCount();
	ecx = 0u;
	if ((int32_t)eax <= 0)
	{
		eax = 1u;
		return eax;
	}
	edx = Levels_VA;
	do
	{
		if (ecx != level_2)
		{
			ebx = (uint8_t)MEM32(edx);
			if ((ebx & 4u) == 0u && MEM32(esi + 0x50u) == MEM32(edx + 0x50u) && (ebx & 1u) == 0u)
			{
				eax = 0u;
				return eax;
			}
		}
		edx += 0x54u;
		ecx++;
	} while ((int32_t)ecx < (int32_t)eax);
	eax = 1u;
	return eax;
}

/* Whether a level is finished (its flag 1). */
uint32_t LevelIsFinished(uint32_t level)
{
	uint32_t eax = 0;
	uint32_t t1 = 0;

	t1 = Levels(level);
	eax = t1;
	if (t1 != 0u)
	{
		eax = MEM32(eax) & 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Marks a level finished or not. */
void LevelSetFinished(uint32_t level, uint32_t finished)
{
	uint32_t eax = 0, ecx = 0;
	uint32_t t1 = 0;

	eax = Levels(level);
	t1 = finished;
	ecx = MEM32(eax);
	if (t1 == 0u)
	{
		MEM32(eax) = ecx & ~1u;
		return;
	}
	MEM32(eax) = ecx | 1u;
}

/* Whether a level is a boss mission (its flag 0x10). */
uint32_t LevelIsBoss(uint32_t level)
{
	uint32_t eax = 0;
	uint32_t t1 = 0;

	t1 = Levels(level);
	eax = t1;
	if (t1 != 0u)
	{
		eax = MEM32(eax) & 0x10u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* Sets LevelsAllOpen. */
uint32_t LevelsSetAllOpen(uint32_t open)
{
	uint32_t open_2 = 0;

	open_2 = open;
	LevelsAllOpen = open_2;
	return open_2;
}

/* A level's chapter. */
uint32_t LevelGetChapter(uint32_t level)
{
	uint32_t eax = 0;

	eax = Level_chapter(Levels(level));
	return eax;
}

/* Whether a level is finished, or every one is with the code that unlocks every mission (Cheats' 2). */
uint32_t LevelCountsAsFinished(uint32_t level)
{
	uint32_t eax = 0, mask = 0;
	uint32_t saved_level = 0;
	uint32_t t1 = 0;

	saved_level = level;
	mask = 2u;
	eax = CheatIsOn(mask);
	if (eax != 0u)
	{
		eax = 1u;
		return eax;
	}
	t1 = Levels(saved_level);
	eax = t1;
	if (t1 != 0u)
	{
		eax = MEM32(eax) & 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* For a level index in 0x3B..0x49 whose Levels entry exists, sets the 0x20 bit of its flags when the
   0x80000 bit is already set. */
void LevelUnlock(uint32_t level_index)
{
	uint32_t eax = 0, ecx = 0, level_index_2 = 0;
	uint32_t t1 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 >= 0x3B && (int32_t)level_index_2 <= 0x49)
	{
		t1 = Levels(level_index_2);
		ecx = t1;
		if (t1 != 0u)
		{
			eax = MEM32(ecx);
			if ((eax & 0x80000u) != 0u)
				MEM32(ecx) = eax | 0x20u;
		}
	}
}

/* Returns 1 when the level index is in 0x3B..0x49 and its Levels entry has both the 0x80000 and 0x20
   flag bits set, else 0. */
uint32_t LevelIsUnlocked(uint32_t level_index)
{
	uint32_t eax = 0, level_index_2 = 0;
	uint32_t t1 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 >= 0x3B && (int32_t)level_index_2 <= 0x49)
	{
		t1 = Levels(level_index_2);
		eax = t1;
		if (t1 != 0u)
		{
			eax = MEM32(eax);
			if ((eax & 0x80000u) != 0u && (eax & 0x20u) != 0u)
			{
				eax = 1u;
				return eax;
			}
		}
	}
	eax = 0u;
	return eax;
}

/* Clears bit 0 of every level's flags, clears the 0x20 bit from Levels(59) through the end of the array,
   re-sets 0x20 on Levels(59), and sets LevelCurrent to 0. */
void LevelProgressReset(void)
{
	uint32_t eax = 0;

	eax = Levels_VA;
	do
	{
		MEM32(eax) = MEM32(eax) & ~1u;
		eax += 0x54u;
	} while ((int32_t)eax < 0x1B0554);
	eax = Levels(59);
	do
	{
		MEM32(eax) = MEM32(eax) & ~0x20u;
		eax += 0x54u;
	} while ((int32_t)eax <= 0x1B04AC);
	Level_flags(Levels(59)) = Level_flags(Levels(59)) | 0x20u;
	LevelCurrent = 0u;
}

/* Whether no level of a chapter is finished yet. */
uint32_t LevelChapterNotStarted(uint32_t chapter)
{
	uint32_t chapter_2 = 0, eax = 0, ecx = 0;

	chapter_2 = chapter;
	eax = 1u;
	ecx = Levels_VA;
	while (MEM32(ecx + 0x50u) != chapter_2 || (MEM8(ecx) & 1u) == 0u)
	{
		ecx += 0x54u;
		if ((int32_t)ecx >= 0x1B0554)
			return eax;
	}
	eax = 0u;
	return eax;
}

/* Meant to say whether the chapter has a level not finished: goes over Levels for one whose
   Level.chapter is the given chapter and whose flag 1 (finished) is clear, then hands back 1 whether it
   found one or reached the end of the table. MissionCompleteScreenBuildSections calls it with the
   screen's chapter and only tests that 1, so it is always true. */
uint32_t ChapterAlwaysHasUnfinishedLevel(uint32_t chapter)
{
	uint32_t chapter_2 = 0, eax = 0;

	chapter_2 = chapter;
	eax = Levels_VA;
	do
	{
		if (MEM32(eax + 0x50u) == chapter_2 && (MEM8(eax) & 1u) == 0u)
			break;
		eax += 0x54u;
	} while ((int32_t)eax < 0x1B0554);
	eax = 1u;
	return eax;
}

/* Returns the flags word of Levels(level_index), or of Levels(LevelCurrent) when level_index is
   negative, and 0 when the level entry is null. */
uint32_t LevelGetFlags(uint32_t level_index)
{
	uint32_t eax = 0;

	eax = level_index;
	if ((int32_t)eax < 0)
		eax = LevelCurrent;
	eax = Levels(eax);
	if (eax == 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = MEM32(eax);
	return eax;
}

/* Whether what a level requires is done: never for one not shown on its own; one with its flag 8 once
   every other level of its chapter shown on its own is finished; any other once the levels it requires
   are finished. */
uint32_t LevelRequirementsMet(uint32_t level)
{
	uint8_t eax_2 = 0, ebx = 0;
	uint16_t eax_3 = 0, esi_2 = 0;
	uint32_t eax = 0, ecx = 0, edx = 0, esi = 0, level_2 = 0;
	uint32_t t1 = 0;

	level_2 = level;
	t1 = Levels(level_2);
	esi = t1;
	if (t1 != 0u)
	{
		eax_2 = (uint8_t)MEM32(esi);
		if ((eax_2 & 4u) != 0u)
		{
			eax = 0u;
			return eax;
		}
		if ((eax_2 & 8u) == 0u)
		{
			eax_3 = MEM16(esi + 4u);
			ecx = 1u;
			edx = 1u;
			if (eax_3 != 0xFFFFu)
			{
				if ((MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)eax_3))) & 1u) == 0u)
					ecx = 0u;
			}
			else
			{
				if (MEM16(esi + 6u) == eax_3)
				{
					eax = 1u;
					return eax;
				}
				if (eax_3 != eax_3)
				{
					if ((MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)eax_3))) & 1u) == 0u)
						ecx = 0u;
					esi_2 = MEM16(esi + 6u);
					if (esi_2 != 0xFFFFu && (MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)esi_2))) & 1u) == 0u)
						edx = 0u;
					if (ecx == 0u || edx == 0u)
					{
						eax = 0u;
						return eax;
					}
					eax = 1u;
					return eax;
				}
			}
			esi_2 = MEM16(esi + 6u);
			if (esi_2 != 0xFFFFu && (MEM8(Level_flags_VA(Levels((uint32_t)(int16_t)esi_2))) & 1u) == 0u)
				edx = 0u;
			if (ecx == 0u || edx == 0u)
			{
				eax = 0u;
				return eax;
			}
			eax = 1u;
			return eax;
		}
		eax = LevelCount();
		ecx = 0u;
		if ((int32_t)eax <= 0)
		{
			eax = 1u;
			return eax;
		}
		edx = Levels_VA;
		do
		{
			if (ecx != level_2)
			{
				ebx = (uint8_t)MEM32(edx);
				if ((ebx & 4u) == 0u && MEM32(esi + 0x50u) == MEM32(edx + 0x50u) && (ebx & 1u) == 0u)
				{
					eax = 0u;
					return eax;
				}
			}
			edx += 0x54u;
			ecx++;
		} while ((int32_t)ecx < (int32_t)eax);
		eax = 1u;
		return eax;
	}
	eax = 0u;
	return eax;
}

/* The level the game goes on to after one: a story's level, with WEWILLWIN's cheat (Cheats' 2) the next
   shown on its own (0 past the last), otherwise the next whose requirements are met and that is not
   finished, after it and then from the first; the training's 50 to 52 and 52 to 54; a versus arena
   itself. -1 for none. */
uint32_t LevelNext(uint32_t level)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, esi = 0, mask = 0;
	uint32_t saved_level = 0;

	saved_level = level;
	ebx = saved_level;
	if ((int32_t)ebx >= 0x32)
	{
		if ((int32_t)ebx >= 0x3B)
		{
			eax = ebx;
			return eax;
		}
		if (ebx == 0x32u)
		{
			eax = 0x34u;
			return eax;
		}
		if (ebx != 0x34u)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
		eax = 0x36u;
		return eax;
	}
	mask = 2u;
	eax = CheatIsOn(mask);
	if (eax == 0u)
	{
		edi = ebx + 1u;
		if ((int32_t)edi < 0x32)
		{
			esi = Levels(edi);
			do
			{
				level = edi;
				eax = LevelRequirementsMet(level);
				if (eax != 0u && (esi == 0u || (MEM32(esi) & 1u) == 0u))
				{
					eax = edi;
					return eax;
				}
				esi += 0x54u;
				edi++;
			} while ((int32_t)esi < 0x1AFD20);
		}
		esi = 0u;
		if ((int32_t)ebx <= 0)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
		edi = Levels_VA;
		for (;;)
		{
			level = esi;
			eax = LevelRequirementsMet(level);
			if (eax != 0u && (edi == 0u || (MEM32(edi) & 1u) == 0u))
				break;
			esi++;
			edi += 0x54u;
			if ((int32_t)ebx <= (int32_t)esi)
			{
				eax = 0xFFFFFFFFu;
				return eax;
			}
		}
		eax = esi;
		return eax;
	}
	eax = ebx + 1u;
	if ((int32_t)eax >= 0x32)
	{
		eax = 0u;
		return eax;
	}
	ecx = Levels(eax);
	do
	{
		if ((MEM8(ecx) & 4u) == 0u)
			return eax;
		ecx += 0x54u;
		eax++;
	} while ((int32_t)ecx < 0x1AFD20);
	eax = 0u;
	return eax;
}

/* Walks the 32 (type, id) entries at offset 0x90 of the level structure passed in and calls
   GameObjectTypeUse for each, then calls GameObjectTypeUse for a fixed set of level object types. */
void LevelUseObjectTypes(uint32_t level_object)
{
	uint32_t eax = 0, edi = 0, esi = 0, family = 0, type = 0;
	uint32_t t1 = 0;

	esi = level_object + 0x90u;
	edi = 0x20u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			type = eax & 0xFFFFu;
			family = MEM16(esi + 2u);
			GameObjectTypeUse(family, type);
		}
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	type = 4u;
	family = 0xDu;
	GameObjectTypeUse(family, type);
	type = 0x1Bu;
	family = 0xDu;
	GameObjectTypeUse(family, type);
	type = 0xBu;
	family = 0xAu;
	GameObjectTypeUse(family, type);
	type = 0xEu;
	family = 0xAu;
	GameObjectTypeUse(family, type);
	type = 0xAu;
	family = 0xAu;
	GameObjectTypeUse(family, type);
	type = 0x10u;
	family = 0xAu;
	GameObjectTypeUse(family, type);
	type = 0xDu;
	family = 0xAu;
	GameObjectTypeUse(family, type);
}

/* Releases every non-zero game object type held by the level: each entry of the 32-slot table at +0x90
   as (MEM16(+2), MEM32 & 0xFFFF) and the fixed pairs (0x0D,4), (0x0D,0x1B), (0x0A,0x0B), (0x0A,0x0E),
   (0x0A,0x0A), (0x0A,0x10), (0x0A,0x0D) through GameObjectTypeRelease. */
uint32_t LevelReleaseObjectTypes(uint32_t level_object, uint32_t edx)
{
	uint32_t eax = 0, edi = 0, esi = 0, family = 0, ignored = 0, type = 0;
	uint32_t t1 = 0;

	esi = level_object + 0x90u;
	edi = 0x20u;
	do
	{
		eax = MEM32(esi);
		if (eax != 0u)
		{
			type = eax & 0xFFFFu;
			family = MEM16(esi + 2u);
			GameObjectTypeRelease(family, type, &ignored, &edx);
		}
		esi += 4u;
		t1 = edi;
		edi = t1 - 1u;
	} while (t1 != 1u);
	type = 4u;
	family = 0xDu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	type = 0x1Bu;
	family = 0xDu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	type = 0xBu;
	family = 0xAu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	type = 0xEu;
	family = 0xAu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	type = 0xAu;
	family = 0xAu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	type = 0x10u;
	family = 0xAu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	type = 0xDu;
	family = 0xAu;
	GameObjectTypeRelease(family, type, &ignored, &edx);
	return edx;
}

/* Stores the two vec3s ebx and edi into the level's bounds at +0x40 and +0x4C, builds six ?100-expanded
   corner vectors into the scene objects 0x1E64D0..0x1E64E4 via vcVolumeObjectSetHitBounds, sets their
   flags with vcSceneObjectChangeFlags and vcSceneObjectSetCollisionGroups, and calls LevelBoundsSet(ebx,
   edi); called from gcLevel_Create. */
void LevelCreateSceneBounds(uint32_t level_object, uint32_t bounds_min, uint32_t bounds_max)
{
	uint32_t bounds = 0, clear = 0, eax = 0, ecx = 0, edx = 0, esi = 0, groups = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, set = 0, vector3 = 0, vector3_2 = 0;
	uint32_t stack_1C = 0, stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_34 = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0;
	double f1 = 0, y = 0;

	gcLevel_scene_bounds_min_BITS(level_object)[0] = Vector3_x_BITS(bounds_min);
	gcLevel_scene_bounds_min_BITS(level_object)[1] = Vector3_y_BITS(bounds_min);
	gcLevel_scene_bounds_min_BITS(level_object)[2] = Vector3_z_BITS(bounds_min);
	gcLevel_scene_bounds_max_BITS(level_object)[0] = Vector3_x_BITS(bounds_max);
	gcLevel_scene_bounds_max_BITS(level_object)[1] = Vector3_y_BITS(bounds_max);
	gcLevel_scene_bounds_max_BITS(level_object)[2] = Vector3_z_BITS(bounds_max);
	y = (double)Vector3_y(bounds_max);
	g_esp = g_esp - 0x18u;
	stack_28 = Vector3_x_BITS(bounds_min);
	f1 = x87_round(x87_float(stack_28) - 1e+02);
	stack_2C = Vector3_y_BITS(bounds_min);
	stack_1C = Vector3_z_BITS(bounds_min);
	stack_30 = float_to_bits((float)f1);
	stack_24 = Vector3_x_BITS(bounds_max);
	stack = Vector3_z_BITS(bounds_max);
	stack_40 = float_to_bits((float)x87_round(x87_float(stack_2C) - 1e+02));
	stack_3C = float_to_bits((float)x87_round(x87_float(stack_1C) - 1e+02));
	MEM32(g_esp + 8u) = stack_3C;
	stack_38 = float_to_bits((float)x87_round(x87_float(stack_24) + 1e+02));
	MEM32(g_esp + 0xCu) = stack_38;
	bounds = g_esp;
	stack_34 = float_to_bits((float)x87_round(y + 1e+02));
	MEM32(g_esp + 0x10u) = stack_34;
	handle = LevelBoundsFaces(0);
	stack_44 = float_to_bits((float)x87_round(x87_float(stack) + 1e+02));
	MEMF(g_esp) = (float)f1;
	MEM32(g_esp + 0x14u) = stack_44;
	MEMF(g_esp + 4u) = (float)y;
	vcVolumeObjectSetHitBounds(handle, bounds);
	MEM32(g_esp) = stack_30;
	MEM32(g_esp + 4u) = stack_40;
	MEM32(g_esp + 0xCu) = stack_38;
	MEM32(g_esp + 0x10u) = stack_2C;
	eax = LevelBoundsFaces(1);
	MEM32(g_esp + 8u) = stack_3C;
	bounds = g_esp;
	handle = eax;
	MEM32(g_esp + 0x14u) = stack_44;
	vcVolumeObjectSetHitBounds(handle, bounds);
	MEM32(g_esp) = stack_30;
	MEM32(g_esp + 4u) = stack_40;
	MEM32(g_esp + 8u) = stack_3C;
	MEM32(g_esp + 0xCu) = stack_28;
	MEM32(g_esp + 0x10u) = stack_34;
	bounds = g_esp;
	handle = LevelBoundsFaces(2);
	MEM32(g_esp + 0x14u) = stack_44;
	vcVolumeObjectSetHitBounds(handle, bounds);
	MEM32(g_esp) = stack_24;
	MEM32(g_esp + 4u) = stack_40;
	MEM32(g_esp + 0xCu) = stack_38;
	MEM32(g_esp + 0x10u) = stack_34;
	ecx = LevelBoundsFaces(3);
	MEM32(g_esp + 8u) = stack_3C;
	bounds = g_esp;
	handle = ecx;
	MEM32(g_esp + 0x14u) = stack_44;
	vcVolumeObjectSetHitBounds(handle, bounds);
	MEM32(g_esp) = stack_30;
	MEM32(g_esp + 4u) = stack_40;
	MEM32(g_esp + 0xCu) = stack_38;
	MEM32(g_esp + 0x10u) = stack_34;
	eax = LevelBoundsFaces(4);
	MEM32(g_esp + 8u) = stack;
	bounds = g_esp;
	handle = eax;
	MEM32(g_esp + 0x14u) = stack_44;
	vcVolumeObjectSetHitBounds(handle, bounds);
	MEM32(g_esp) = stack_30;
	MEM32(g_esp + 4u) = stack_40;
	MEM32(g_esp + 0xCu) = stack_38;
	MEM32(g_esp + 0x10u) = stack_34;
	edx = LevelBoundsFaces(5);
	MEM32(g_esp + 8u) = stack_3C;
	bounds = g_esp;
	handle = edx;
	MEM32(g_esp + 0x14u) = stack_1C;
	vcVolumeObjectSetHitBounds(handle, bounds);
	esi = LevelBoundsFaces_VA;
	do
	{
		clear = 0x10u;
		set = 0u;
		handle = MEM32(esi);
		x86_call(vcSceneObjectChangeFlags_entry, 0x00026D2Cu, 3, handle, set, clear);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		groups = 1u;
		handle = MEM32(esi);
		vcSceneObjectSetCollisionGroups(handle, groups);
		esi += 4u;
	} while ((int32_t)esi < 0x1E64E8);
	vector3 = bounds_max;
	vector3_2 = bounds_min;
	LevelBoundsSet(vector3_2, vector3);
	g_esp = g_esp + 0x18u;
}

/* Releases LevelMusic with MusicRelease then vcObjectRelease and clears it, then releases each object in
   the table at 0x1E64D0..0x1E64E8 and zeroes the slots. */
void LevelReleaseMusicAndObjects(uint32_t edx, uint32_t edi)
{
	uint32_t eax = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = LevelMusic;
	if (eax != 0u)
	{
		handle = eax;
		MusicRelease(handle, &ignored, &edx, &edi);
		handle = LevelMusic;
		x86_call(vcObjectRelease_entry, 0x00026F1Au, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		LevelMusic = 0u;
	}
	esi = LevelBoundsFaces_VA;
	do
	{
		handle = MEM32(esi);
		x86_call(vcObjectRelease_entry, 0x00026F38u, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		MEM32(esi) = 0u;
		esi += 4u;
	} while ((int32_t)esi < 0x1E64E8);
}

/* Pauses LevelMusic with MusicPause when LevelMusic is not null. */
uint32_t LevelMusicPause(uint32_t edx)
{
	uint32_t eax = 0, handle = 0;
	uint32_t saved_eax = 0;

	eax = LevelMusic;
	if (eax != 0u)
	{
		saved_eax = eax;
		handle = saved_eax;
		eax = MusicPause(edx, handle);
	}
	return eax;
}

/* Resumes LevelMusic with MusicResume when LevelMusic is not null. */
uint32_t LevelMusicResume(void)
{
	uint32_t eax = 0, handle = 0;
	uint32_t saved_eax = 0;

	eax = LevelMusic;
	if (eax != 0u)
	{
		saved_eax = eax;
		handle = saved_eax;
		eax = MusicResume(handle);
	}
	return eax;
}

/* Calls MusicResume on the music object passed in eax when it is not null. */
uint32_t MusicResumeObject(uint32_t eax)
{
	uint32_t handle = 0;
	uint32_t saved_eax = 0;

	if (eax != 0u)
	{
		saved_eax = eax;
		handle = saved_eax;
		eax = MusicResume(handle);
	}
	return eax;
}

/* If LevelMusic is set, passes it and the given value to MusicSetBufferVolumes; the callers compute that
   value as a 0..1 menu setting (index * 0.071428575f), so it probably sets the level music volume. */
uint32_t LevelMusicSetVolume(uint32_t volume)
{
	uint32_t eax = 0, handle = 0, volume_2 = 0;

	eax = LevelMusic;
	if (eax != 0u)
	{
		volume_2 = volume;
		handle = eax;
		eax = MusicSetBufferVolumes(handle, volume_2);
	}
	return eax;
}

/* Resolves the object given by arg0 through the vcObjectCache (vcObjectCacheHandle, vcObjectCacheData,
   vcClassByType) and passes the resolved object to LevelCreateSceneBounds along with bounds_min, esi and
   bounds_max, using a null object for an invalid handle. */
void LevelCreateSceneBoundsResolved(uint32_t level_handle, uint32_t bounds_min, uint32_t bounds_max)
{
	uint32_t bounds_max_2 = 0, bounds_min_2 = 0, eax = 0, level_handle_2 = 0, level_object = 0;

	level_handle_2 = level_handle;
	if (level_handle_2 == vcObjectCacheHandle)
	{
		level_object = vcObjectCacheData;
		bounds_min_2 = bounds_min;
		bounds_max_2 = bounds_max;
		LevelCreateSceneBounds(level_object, bounds_min_2, bounds_max_2);
		return;
	}
	if (level_handle_2 == 0u || (level_handle_2 & ~0xFFFFFFu) != 0u)
	{
		bounds_min_2 = bounds_min;
		bounds_max_2 = bounds_max;
		level_object = 0u;
		LevelCreateSceneBounds(level_object, bounds_min_2, bounds_max_2);
		return;
	}
	vcObjectCacheHandle = level_handle_2;
	eax = MEM32((level_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(level_handle_2 >> 16) + 0x6Cu));
	bounds_min_2 = bounds_min;
	bounds_max_2 = bounds_max;
	vcObjectCacheData = eax;
	LevelCreateSceneBounds(eax, bounds_min_2, bounds_max_2);
}

/* Reads the level object from the object cache and copies its six bounds fields at +0x40..+0x54 into the
   caller's buffer, falling back to LevelFileBoundsMin/LevelFileBoundsMax when there is no object. */
void LevelGetBounds(uint32_t level_handle, uint32_t bounds_out)
{
	uint32_t eax = 0, level_box = 0, level_box_2 = 0, level_handle_2 = 0;

	level_handle_2 = level_handle;
	if (level_handle_2 == vcObjectCacheHandle)
	{
		eax = vcObjectCacheData;
		if (eax == 0u)
		{
			level_box = bounds_out;
			LevelBox_min_x(level_box) = (float)(double)LevelFileBoundsMin(0);
			LevelBox_min_y_BITS(level_box) = LevelFileBoundsMin_BITS(1);
			LevelBox_min_z_BITS(level_box) = LevelFileBoundsMin_BITS(2);
			LevelBox_max_x_BITS(level_box) = LevelFileBoundsMax_BITS(0);
			LevelBox_max_y_BITS(level_box) = LevelFileBoundsMax_BITS(1);
			LevelBox_max_z_BITS(level_box) = LevelFileBoundsMax_BITS(2);
			return;
		}
		level_box_2 = bounds_out;
		LevelBox_min_x_BITS(level_box_2) = MEM32(eax + 0x40u);
		LevelBox_min_y_BITS(level_box_2) = MEM32(eax + 0x44u);
		LevelBox_min_z_BITS(level_box_2) = MEM32(eax + 0x48u);
		LevelBox_max_x_BITS(level_box_2) = MEM32(eax + 0x4Cu);
		LevelBox_max_y_BITS(level_box_2) = MEM32(eax + 0x50u);
		LevelBox_max_z_BITS(level_box_2) = MEM32(eax + 0x54u);
		return;
	}
	if (level_handle_2 == 0u || (level_handle_2 & ~0xFFFFFFu) != 0u)
	{
		level_box = bounds_out;
		LevelBox_min_x(level_box) = (float)(double)LevelFileBoundsMin(0);
		LevelBox_min_y_BITS(level_box) = LevelFileBoundsMin_BITS(1);
		LevelBox_min_z_BITS(level_box) = LevelFileBoundsMin_BITS(2);
		LevelBox_max_x_BITS(level_box) = LevelFileBoundsMax_BITS(0);
		LevelBox_max_y_BITS(level_box) = LevelFileBoundsMax_BITS(1);
		LevelBox_max_z_BITS(level_box) = LevelFileBoundsMax_BITS(2);
		return;
	}
	vcObjectCacheHandle = level_handle_2;
	eax = MEM32((level_handle_2 & 0xFFFFu) * 0x4Cu + MEM32(vcClassByType(level_handle_2 >> 16) + 0x6Cu));
	vcObjectCacheData = eax;
	if (eax == 0u)
	{
		level_box = bounds_out;
		LevelBox_min_x(level_box) = (float)(double)LevelFileBoundsMin(0);
		LevelBox_min_y_BITS(level_box) = LevelFileBoundsMin_BITS(1);
		LevelBox_min_z_BITS(level_box) = LevelFileBoundsMin_BITS(2);
		LevelBox_max_x_BITS(level_box) = LevelFileBoundsMax_BITS(0);
		LevelBox_max_y_BITS(level_box) = LevelFileBoundsMax_BITS(1);
		LevelBox_max_z_BITS(level_box) = LevelFileBoundsMax_BITS(2);
		return;
	}
	level_box_2 = bounds_out;
	LevelBox_min_x_BITS(level_box_2) = MEM32(eax + 0x40u);
	LevelBox_min_y_BITS(level_box_2) = MEM32(eax + 0x44u);
	LevelBox_min_z_BITS(level_box_2) = MEM32(eax + 0x48u);
	LevelBox_max_x_BITS(level_box_2) = MEM32(eax + 0x4Cu);
	LevelBox_max_y_BITS(level_box_2) = MEM32(eax + 0x50u);
	LevelBox_max_z_BITS(level_box_2) = MEM32(eax + 0x54u);
}

/* Stores ecx and the level file bounds (LevelFileBoundsMin_VA and LevelFileBoundsMax_VA) into the fields
   at +4 through +0x14 of the object at eax. */
void LevelStoreFileBounds(uint32_t eax, uint32_t ecx)
{
	MEM32(eax + 4u) = ecx;
	MEM32(eax + 8u) = LevelFileBoundsMin_BITS(2);
	MEM32(eax + 0xCu) = LevelFileBoundsMax_BITS(0);
	MEM32(eax + 0x10u) = LevelFileBoundsMax_BITS(1);
	MEM32(eax + 0x14u) = LevelFileBoundsMax_BITS(2);
}

/* Applies an action code to LevelMusic: 0xFFFFFFFE calls MusicRelease, 0xFFFFFFFF resolves the
   level_handle handle with vcObjectCacheResolve and calls MusicPlayPart with the part at +0x110, and any
   other code is passed to MusicPlayPart as the part index. */
void LevelMusicPlayAction(uint32_t level_handle, uint32_t action, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_edi)
{
	uint32_t action_2 = 0, esi = 0, handle = 0, part = 0;

	esi = LevelMusic;
	if (esi == 0u)
	{
		return;
	}
	action_2 = action;
	if (action_2 == 0xFFFFFFFEu)
	{
		handle = esi;
		MusicRelease(handle, p_eax, p_edx, p_edi);
		return;
	}
	if (action_2 != 0xFFFFFFFFu)
	{
		part = action_2;
		handle = esi;
		MusicPlayPart(handle, part, p_eax, p_edx);
		return;
	}
	*p_eax = level_handle;
	vcObjectCacheResolve(p_eax, p_edx);
	if (*p_eax == 0u)
	{
		return;
	}
	part = MEM32(*p_eax + 0x110u);
	handle = esi;
	MusicPlayPart(handle, part, p_eax, p_edx);
}

/* Lower-cases gcLevelObject's name from vcObjectGetName and sets the flag word at 0x1E64F4: bit 3 when
   the name contains MenuText_VA, bit 2 when it contains M2402Text_VA or V2402Text_VA, bit 1 when the
   object's +0x88 field is set, and bit 0 when LevelTerrainGetObject returns non-zero. */
uint32_t LevelObjectGetTypeFlags(void)
{
	uint32_t count = 0, destination = 0, eax = 0, edi = 0, edx = 0, esi = 0, handle = 0, source = 0, string = 0, substring = 0;

	eax = gcLevelObject;
	edi = 0u;
	g_esp = g_esp - 0x18u;
	if (eax == 0u)
	{
		eax = LevelTypeFlags;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	if (eax != vcObjectCacheHandle)
	{
		if ((eax & ~0xFFFFFFu) != 0u)
			esi = 0u;
		else
		{
			edx = vcClassByType(((uint16_t)(gcLevelObject >> 16)));
			vcObjectCacheHandle = eax;
			esi = MEM32((eax & 0xFFFFu) * 0x4Cu + MEM32(edx + 0x6Cu));
			vcObjectCacheData = esi;
		}
	}
	else
		esi = vcObjectCacheData;
	handle = eax;
	eax = x86_call(vcObjectGetName_entry, 0x00027237u, 1, handle);
	source = eax;
	destination = g_esp;
	count = 0x14u;
	x86_call(crt_strncpy, 0x00027245u, 3, destination, source, count);
	edx = g_edx;
	string = g_esp;
	x86_call(crt_strlwr, 0x0002724Fu, 1, string);
	substring = MenuText_VA;
	string = g_esp;
	eax = x86_call(crt_strstr, 0x0002725Eu, 2, string, substring);
	if (eax != 0u)
		edi = 8u;
	substring = M2402Text_VA;
	string = g_esp;
	eax = x86_call(crt_strstr, 0x00027279u, 2, string, substring);
	if (eax != 0u)
	{
		edi |= 4u;
		LevelTypeFlags = edi;
		eax = edi;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	substring = V2402Text_VA;
	string = g_esp;
	eax = x86_call(crt_strstr, 0x0002728Fu, 2, string, substring);
	if (eax != 0u)
	{
		edi |= 4u;
		LevelTypeFlags = edi;
		eax = edi;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	eax = LevelTerrainGetObject();
	if (eax != 0u)
	{
		edi |= 1u;
		LevelTypeFlags = edi;
		eax = edi;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	if (MEM32(esi + 0x88u) == 0u)
	{
		edi |= 4u;
		LevelTypeFlags = edi;
		eax = edi;
		g_esp = g_esp + 0x18u;
		return eax;
	}
	edi |= 2u;
	LevelTypeFlags = edi;
	eax = edi;
	g_esp = g_esp + 0x18u;
	return eax;
}

/* Clears the level's table of 0xEC-byte entries from 0x1E6DA0 up to 0x1EA230 and zeroes the counters at
   0x1E6D98, 0x1E6D94, 0x1E6D64 and 0x1E6D60. */
void LevelResetObjectTable(void)
{
	uint32_t ebx = 0, edx = 0, esi = 0;

	esi = ObjectPairCache_VA;
	edx = ObjectPairCache_VA;
	ebx = 0u;
	do
	{
		x86_rep_stos32(edx, 0u, 0x3Au);
		MEM32(esi) = ebx;
		esi += 0xECu;
		edx += 0xE8u;
	} while ((int32_t)edx < 0x1EA230);
	ObjectPairNextFree = ebx;
	ObjectPairUnusedCount = ebx;
	ObjectPairMeasureCount = ebx;
	ObjectPairCacheHits = ebx;
}

/* When the given level index is between 0x3B and 0x49, calls LevelUnlock, marks it finished with
   LevelSetFinished and sets its entry in the finished array at 0x1EA340. */
void LevelFinishMark(uint32_t level_index)
{
	uint32_t finished = 0, level = 0, level_index_2 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 >= 0x3B && (int32_t)level_index_2 <= 0x49)
	{
		level_index = level_index_2;
		LevelUnlock(level_index);
		finished = 1u;
		level = level_index_2;
		LevelSetFinished(level, finished);
		SavedGameFinished(level_index_2) = 1u;
	}
}

/* Finds the entry among the eight level ids at 0x1B0A3C that equals the given level, increments its
   completed count at 0x1EA5C8 and returns the new count, or 0 when no entry matches. */
uint32_t LevelGroupCompletedCountIncrement(uint32_t level_index)
{
	uint32_t eax = 0, level_index_2 = 0;

	level_index_2 = level_index;
	eax = 0u;
	do
	{
		if (level_index_2 == LevelGroupLevels(eax))
		{
			SavedGameGroupCounts(eax) = SavedGameGroupCounts(eax) + 1u;
			eax = SavedGameGroupCounts(eax);
			return eax;
		}
		eax++;
	} while ((int32_t)eax < 8);
	eax = 0u;
	return eax;
}

/* Returns the completed count at 0x1EA5C8 of the entry among the eight level ids at 0x1B0A3C that equals
   the given level, or 0 when no entry matches. */
uint32_t LevelGroupCompletedCountGet(uint32_t level_index)
{
	uint32_t eax = 0, level_index_2 = 0;

	level_index_2 = level_index;
	eax = 0u;
	do
	{
		if (level_index_2 == LevelGroupLevels(eax))
		{
			eax = SavedGameGroupCounts(eax);
			return eax;
		}
		eax++;
	} while ((int32_t)eax < 8);
	eax = 0u;
	return eax;
}

/* Returns the smallest completed count at 0x1EA5C8 among the eight level ids at 0x1B0A3C whose level
   passes LevelIsBoss, starting from 0xF423F. */
uint32_t LevelGroupCompletedCountMinimum(void)
{
	uint32_t eax = 0, ebx = 0, edi = 0, esi = 0, level = 0;

	ebx = 0xF423Fu;
	edi = SavedGameGroupCounts_VA;
	esi = LevelGroupLevels_VA;
	do
	{
		level = MEM32(esi);
		eax = LevelIsBoss(level);
		if (eax != 0u)
		{
			eax = (int16_t)MEM16(edi);
			if ((int32_t)eax <= (int32_t)ebx)
				ebx = eax;
		}
		esi += 4u;
		edi += 2u;
	} while ((int32_t)esi < 0x1B0A5C);
	eax = ebx;
	return eax;
}

/* Releases the level with LevelReleaseMusicAndObjects, calls DoNothing and then AIShutdown. */
uint32_t LevelShutdown(uint32_t edx, uint32_t edi)
{
	LevelReleaseMusicAndObjects(edx, edi);
	DoNothing();
	return AIShutdown();
}

/* Called by gcLevel_Load, it resets Stats entries from index 0x60 up to StatsCount-1 to {-1,0,0} and
   sets the global at 0x1EA644 to 0x60. */
void LevelStatsReset(void)
{
	uint32_t eax = 0, ecx = 0, edx = 0;

	edx = StatsCount;
	ecx = 0x60u;
	if ((int32_t)edx <= 0x60)
	{
		StatsFirstEmpty = 0x60u;
		return;
	}
	eax = Stats + 0x488u;
	do
	{
		if ((int32_t)ecx >= 0 && (int32_t)ecx < (int32_t)edx)
		{
			MEM32(eax - 8u) = 0xFFFFFFFFu;
			MEM32(eax - 4u) = 0u;
			MEM32(eax) = 0u;
		}
		eax += 0xCu;
		ecx++;
	} while ((int32_t)ecx < (int32_t)edx);
	StatsFirstEmpty = 0x60u;
}

/* Scans levels 0 through 0x31 calling LevelIsOpen and LevelIsFinished and returns the first level that
   is open and not finished, or 0 if none is. */
uint32_t LevelFindFirstOpenUnfinished(void)
{
	uint32_t eax = 0, esi = 0, level = 0;

	esi = 0u;
	for (;;)
	{
		level = esi;
		eax = LevelIsOpen(level);
		if (eax != 0u)
		{
			level = esi;
			eax = LevelIsFinished(level);
			if (eax == 0u)
				break;
		}
		esi++;
		if ((int32_t)esi >= 0x32)
		{
			eax = 0u;
			return eax;
		}
	}
	eax = esi;
	return eax;
}

/* Destroys the nine GameObject handles at offset 0x164 and the handles at 0x12C, 0x130, 0x134, 0x138 and
   0x140 with GameObjectDestroy, resets the globals at 0x1B1A38 and 0x1B1A3C to -1, and releases the text
   object at 0x20DFE4 with vcObjectReleaseField. */
void LevelSelectDestroy(uint32_t eax, uint32_t edx, uint32_t screen_handle)
{
	uint32_t button_prompt_element_handle = 0, chapter_switch = 0, chapter_switch_screen_handle = 0, eax_2 = 0, ebx = 0, esi = 0, field = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, info_box = 0, level_picture_handle = 0, level_picture_screen_handle = 0, level_select_screen = 0, list_box = 0, screen_handle_2 = 0, scrolled_text_element_handle = 0, select_prompt = 0;
	uint32_t t1 = 0;

	level_select_screen = eax;
	LevelSelectFirstEntry = 0xFFFFFFFFu;
	LevelSelectLastEntry = 0xFFFFFFFFu;
	screen_handle_2 = screen_handle;
	ScreenDestroyElements(screen_handle_2, &ignored, &edx);
	esi = level_select_screen + 0x164u;
	ebx = 9u;
	do
	{
		eax_2 = MEM32(esi);
		if (eax_2 != 0u)
		{
			handle = eax_2;
			GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
			MEM32(esi) = 0u;
		}
		t1 = ebx;
		ebx = t1 - 1u;
		esi += 4u;
	} while (t1 != 1u);
	level_picture_handle = LevelSelectScreen_level_picture_handle(level_select_screen);
	if (level_picture_handle != 0u)
	{
		level_picture_screen_handle = level_picture_handle;
		GameObjectDestroy(level_picture_screen_handle, &ignored, &ignored_2, &ignored_3);
	}
	select_prompt = LevelSelectScreen_select_prompt(level_select_screen);
	if (select_prompt != 0u)
	{
		button_prompt_element_handle = select_prompt;
		GameObjectDestroy(button_prompt_element_handle, &ignored, &ignored_2, &ignored_3);
	}
	info_box = LevelSelectScreen_info_box(level_select_screen);
	if (info_box != 0u)
	{
		scrolled_text_element_handle = info_box;
		GameObjectDestroy(scrolled_text_element_handle, &ignored, &ignored_2, &ignored_3);
	}
	list_box = LevelSelectScreen_list_box(level_select_screen);
	if (list_box != 0u)
	{
		handle = list_box;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
	}
	chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen);
	if (chapter_switch != 0u)
	{
		chapter_switch_screen_handle = chapter_switch;
		GameObjectDestroy(chapter_switch_screen_handle, &ignored, &ignored_2, &ignored_3);
	}
	field = LevelSelectScreenHeadingSprite_VA;
	vcObjectReleaseField(field, &ignored, &ignored_3);
}

/* Steps the game object's level index at offset 0x124 forward when backward is 0 (backward otherwise),
   bounded by the globals at 0x1B1A38 and 0x1B1A3C, repeating until LevelIsOpen returns true and then
   calling LevelSelectScreenShowLevel for the newly selected level. */
uint32_t LevelCycleUntilOpen(uint32_t screen_handle, uint32_t screen, uint32_t backward, uint32_t opened)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t arg0 = 0, eax = 0, ebp = 0, ebx = 0, edi = 0, level = 0, level_index = 0, level_select_screen = 0;
	uint32_t saved_screen_handle = 0;

	saved_screen_handle = screen_handle;
	eax = LevelSelectFirstEntry;
	level_select_screen = screen;
	ebp = LevelSelectScreen_chapter(level_select_screen);
	ebx = 0u;
	edi = 7u;
	if (eax != 0xFFFFFFFFu)
	{
		overflow = 0u;
		negative = eax >> 31;
		ebx = negative ^ overflow;
		ebx = (ebx - 1u) & eax;
	}
	eax = LevelSelectLastEntry;
	if (eax != 0xFFFFFFFFu)
	{
		edi = eax;
		if ((int32_t)eax >= 7)
			edi = 7u;
	}
	if (backward == 0u)
	{
		eax = opened;
		if (eax == 0u)
			return eax;
		do
		{
			eax = LevelSelectScreen_chapter(level_select_screen) + 1u;
			if ((int32_t)edi < (int32_t)eax)
				LevelSelectScreen_chapter(level_select_screen) = ebx;
			else
				LevelSelectScreen_chapter(level_select_screen) = eax;
			level = ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen)));
			eax = LevelIsOpen(level);
		} while (eax == 0u);
		eax = LevelSelectScreen_chapter(level_select_screen);
		if (ebp != eax)
		{
			level_index = ChapterLevelRange_first_level(LevelSelectChapterRanges(eax));
			arg0 = saved_screen_handle;
			eax = level_select_screen;
			LevelSelectScreenShowLevel(ebx, level_select_screen, edi, arg0, level_index, &eax, &ebp);
		}
		return eax;
	}
	do
	{
		eax = LevelSelectScreen_chapter(level_select_screen) - 1u;
		if ((int32_t)ebx <= (int32_t)eax)
			LevelSelectScreen_chapter(level_select_screen) = eax;
		else
			LevelSelectScreen_chapter(level_select_screen) = edi;
		level = ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen)));
		eax = LevelIsOpen(level);
	} while (eax == 0u);
	eax = LevelSelectScreen_chapter(level_select_screen);
	if (ebp == eax)
		return eax;
	level_index = ChapterLevelRange_first_level(LevelSelectChapterRanges(eax));
	arg0 = saved_screen_handle;
	eax = level_select_screen;
	LevelSelectScreenShowLevel(ebx, level_select_screen, edi, arg0, level_index, &eax, &ebp);
	return eax;
}

/* Stores first_level and last_level into the level-range globals 0x1B1A38 and 0x1B1A3C, clamps the game
   object's level index at 0x124 into that range (using LevelFindFirstOpenUnfinished and LevelGet when
   the range lies within 0..4), and calls LevelSelectScreenShowLevel with the resulting level. */
void LevelRangeSet(uint32_t edi, uint32_t screen_handle, uint32_t first_level, uint32_t last_level, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t eax = 0, ecx = 0, edi_2 = 0, ignored = 0, ignored_2 = 0, level = 0, level_2 = 0, level_index = 0, level_select_screen = 0, level_select_screen_2 = 0, level_select_screen_handle = 0, level_select_screen_handle_2 = 0;
	uint32_t saved_last_level = 0, saved_first_level = 0;

	saved_first_level = first_level;
	saved_last_level = last_level;
	level_select_screen_handle = screen_handle;
	if (level_select_screen_handle != GameObjectLastHandle)
	{
		level_select_screen_handle_2 = level_select_screen_handle;
		GameObjectFromHandle(level_select_screen_handle_2, &level_select_screen, &ignored, &ignored_2);
		level_select_screen_2 = level_select_screen;
	}
	else
		level_select_screen_2 = GameObjectLastObject;
	eax = saved_first_level;
	ecx = saved_last_level;
	LevelSelectFirstEntry = eax;
	LevelSelectLastEntry = ecx;
	if ((int32_t)eax < 0 || (int32_t)ecx > 4)
	{
		if (LevelSelectScreen_chapter(level_select_screen_2) < (int32_t)eax)
			LevelSelectScreen_chapter(level_select_screen_2) = eax;
		if ((int32_t)ecx < LevelSelectScreen_chapter(level_select_screen_2))
			LevelSelectScreen_chapter(level_select_screen_2) = ecx;
		level_index = ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2)));
		level_select_screen_handle_2 = level_select_screen_handle;
		eax = level_select_screen_2;
		*p_eax = eax;
		LevelSelectScreenShowLevel(level_select_screen_handle, level_select_screen_2, edi, level_select_screen_handle_2, level_index, p_eax, p_ebp);
		return;
	}
	eax = LevelFindFirstOpenUnfinished();
	edi_2 = eax;
	level = edi_2;
	level_2 = LevelGet(level);
	if (level_2 == 0u)
		eax = 0xFFFFFFFFu;
	else
		eax = Level_chapter(level_2);
	LevelSelectScreen_chapter(level_select_screen_2) = eax;
	if ((int32_t)eax > 4)
		LevelSelectScreen_chapter(level_select_screen_2) = 0;
	level_index = edi_2;
	level_select_screen_handle_2 = level_select_screen_handle;
	eax = level_select_screen_2;
	*p_eax = eax;
	LevelSelectScreenShowLevel(level_select_screen_handle, level_select_screen_2, edi_2, level_select_screen_handle_2, level_index, p_eax, p_ebp);
}

/* Copies the three components of bounds_min and bounds_max into LevelBoundsMin_VA and LevelBoundsMax_VA. */
uint32_t LevelBoundsSet(uint32_t bounds_min, uint32_t bounds_max)
{
	uint32_t vector3 = 0, z = 0;

	vector3 = bounds_min;
	LevelBoundsMin_BITS(0) = Vector3_x_BITS(vector3);
	LevelBoundsMin_BITS(1) = Vector3_y_BITS(vector3);
	LevelBoundsMin_BITS(2) = Vector3_z_BITS(vector3);
	vector3 = bounds_max;
	LevelBoundsMax_BITS(0) = Vector3_x_BITS(vector3);
	LevelBoundsMax_BITS(1) = Vector3_y_BITS(vector3);
	z = Vector3_z_BITS(vector3);
	LevelBoundsMax_BITS(2) = z;
	return z;
}

/* Stores gravity into the global float read by LevelGravityGet, which gcLevel_Load resets to 0. */
void LevelGravitySet(uint32_t gravity)
{
	LevelGravity_BITS = gravity;
}

/* Returns the global float at 0x1B7708 that LevelGravitySet writes and that effect and motion update
   functions read. */
double LevelGravityGet(void)
{
	double f0 = 0;

	f0 = (double)LevelGravity;
	return f0;
}

/* Checks an object's predicted position and current position against the box returned by LevelGetBounds
   and, when the object lies outside it, moves it back in by calling VectorScaleAdd with a direction
   scaled by the 0.033 constant. */
uint32_t LevelClampObjectToBounds(uint32_t entity, uint32_t velocity, uint32_t next_position)
{
	uint32_t base = 0, bounds_out = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, ignored = 0, ignored_2 = 0, level_handle = 0, next_position_2 = 0, out = 0, scale = 0, vector = 0, velocity_2 = 0, velocity_3 = 0;
	uint32_t stack = 0, stack_2C = 0, saved_next_position = 0, stack_200000 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0, t10 = 0;

	g_esp = g_esp - 0x24u;
	stack_200000 = entity;
	saved_next_position = next_position;
	esi = stack_200000;
	ecx = 0u;
	if (esi != 0u || MEM32(esi) != ecx)
	{
		velocity_2 = velocity;
		ecx = MEM32(velocity_2 + 4u);
		edx = MEM32(velocity_2 + 8u);
		edi = esi + 8u;
		MEM32(g_esp) = MEM32(velocity_2);
		MEM32(g_esp + 4u) = ecx;
		MEM32(g_esp + 8u) = edx;
		stack_2C = edi;
		velocity_3 = velocity;
		ecx = stack_2C;
		next_position_2 = next_position;
		t1 = x87_round(FLOAT_AT(velocity_3 + 8u) * x87_float(0x3D072B02u));
		t2 = x87_round(x87_round(FLOAT_AT(velocity_3) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx));
		t3 = x87_round(x87_round(FLOAT_AT(velocity_3 + 4u) * x87_float(0x3D072B02u)) + FLOAT_AT(ecx + 4u));
		MEMF(next_position_2 + 8u) = (float)x87_round(t1 + FLOAT_AT(ecx + 8u));
		MEMF(next_position_2) = (float)t2;
		MEMF(next_position_2 + 4u) = (float)t3;
		bounds_out = g_esp + 0xCu;
		level_handle = LevelInPlay;
		LevelGetBounds(level_handle, bounds_out);
		eax = MEM32(MEM32(esi) + 0x30u);
		f0 = x87_round(FLOAT_AT(eax) + 0.0001f);
		MEMF(g_esp + 0xCu) = (float)x87_round(FLOAT_AT(g_esp + 0xCu) + f0);
		MEMF(g_esp + 0x10u) = (float)x87_round(FLOAT_AT(g_esp + 0x10u) + f0);
		MEMF(g_esp + 0x14u) = (float)x87_round(FLOAT_AT(g_esp + 0x14u) + f0);
		MEMF(g_esp + 0x18u) = (float)x87_round(FLOAT_AT(g_esp + 0x18u) - f0);
		MEMF(g_esp + 0x1Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x1Cu) - f0);
		MEMF(g_esp + 0x20u) = (float)x87_round(FLOAT_AT(g_esp + 0x20u) - f0);
		f0 = FLOAT_AT(edi);
		t4 = FLOAT_AT(g_esp + 0xCu);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
		if (f0 < t4)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		f0 = FLOAT_AT(esi + 0xCu);
		t5 = FLOAT_AT(g_esp + 0x10u);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (f0 < t5)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		f0 = FLOAT_AT(esi + 0x10u);
		t6 = FLOAT_AT(g_esp + 0x14u);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
		if (f0 < t6)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		f0 = FLOAT_AT(edi);
		t7 = FLOAT_AT(g_esp + 0x18u);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t7, 0u);
		if (f0 > t7)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		f0 = FLOAT_AT(esi + 0xCu);
		t8 = FLOAT_AT(g_esp + 0x1Cu);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 0u);
		if (f0 > t8)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		f0 = FLOAT_AT(esi + 0x10u);
		t9 = FLOAT_AT(g_esp + 0x20u);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t9, 0u);
		if (f0 > t9)
		{
			g_esp = g_esp + 0x24u;
			return eax;
		}
		esi = saved_next_position;
		for (;;)
		{
			if (!(FLOAT_AT(esi) < FLOAT_AT(g_esp + 0xCu)))
			{
				if (!(FLOAT_AT(esi + 4u) < FLOAT_AT(g_esp + 0x10u)))
				{
					if (!(FLOAT_AT(esi + 8u) < FLOAT_AT(g_esp + 0x14u)))
					{
						if (!(FLOAT_AT(esi) > FLOAT_AT(g_esp + 0x18u)))
						{
							if (!(FLOAT_AT(esi + 4u) > FLOAT_AT(g_esp + 0x1Cu)))
							{
								if (!(FLOAT_AT(esi + 8u) > FLOAT_AT(g_esp + 0x20u)))
									break;
								f0 = x87_round(FLOAT_AT(esi + 8u) - FLOAT_AT(g_esp + 0x20u));
								f1 = FLOAT_AT(g_esp + 8u);
							}
							else
							{
								f0 = x87_round(FLOAT_AT(esi + 4u) - FLOAT_AT(g_esp + 0x1Cu));
								f1 = FLOAT_AT(g_esp + 4u);
							}
						}
						else
						{
							f0 = x87_round(FLOAT_AT(esi) - FLOAT_AT(g_esp + 0x18u));
							f1 = FLOAT_AT(g_esp);
						}
					}
					else
					{
						f0 = x87_round(FLOAT_AT(esi + 8u) - FLOAT_AT(g_esp + 0x14u));
						f1 = FLOAT_AT(g_esp + 8u);
					}
				}
				else
				{
					f0 = x87_round(FLOAT_AT(esi + 4u) - FLOAT_AT(g_esp + 0x10u));
					f1 = FLOAT_AT(g_esp + 4u);
				}
			}
			else
			{
				f0 = x87_round(FLOAT_AT(esi) - FLOAT_AT(g_esp + 0xCu));
				f1 = FLOAT_AT(g_esp);
			}
			stack = g_esp;
			stack_2C = g_esp;
			stack_200000 = float_to_bits((float)x87_round(1.0 - x87_round(f0 / x87_round(f1 * 0.033f))));
			ebx = stack;
			eax = stack_2C;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack_200000));
			t10 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack_200000));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack_200000));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t10;
			scale = 0x3D072B02u;
			vector = g_esp;
			base = edi;
			out = esi;
			VectorScaleAdd(out, base, vector, scale, &ignored, &ignored_2);
		}
		edx = MEM32(g_esp + 4u);
		eax = MEM32(g_esp + 8u);
		MEM32(velocity_2) = MEM32(g_esp);
		MEM32(velocity_2 + 4u) = edx;
		MEM32(velocity_2 + 8u) = eax;
		g_esp = g_esp + 0x24u;
		return eax;
	}
	next_position_2 = next_position;
	MEM32(next_position_2) = ecx;
	MEM32(next_position_2 + 4u) = ecx;
	MEM32(next_position_2 + 8u) = ecx;
	g_esp = g_esp + 0x24u;
	return next_position_2;
}

void LevelHasTwoPlayerStandIns_entry(void)
{
	g_eax = LevelHasTwoPlayerStandIns();
	g_esp += 4u;
}

void LevelHasTwoPlayerStandInsReturn_entry(void)
{
	LevelHasTwoPlayerStandInsReturn();
	g_esp += 4u;
}

void LevelAIInitialize_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	LevelAIInitialize(&eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void LevelAIInitializeTail_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelAIInitializeTail();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelCount_entry(void)
{
	g_eax = LevelCount();
	g_esp += 4u;
}

void LevelGet_entry(void)
{
	g_eax = LevelGet(ARG32(0));
	g_esp += 4u;
}

void LevelSetCurrent_entry(void)
{
	g_eax = LevelSetCurrent(ARG32(0));
	g_esp += 4u;
}

void LevelGetCurrent_entry(void)
{
	g_eax = LevelGetCurrent();
	g_esp += 4u;
}

void LevelBuildFilePath_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelBuildFilePath(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelGetFilePath_entry(void)
{
	g_eax = LevelGetFilePath();
	g_esp += 4u;
}

void LevelIsOpen_entry(void)
{
	g_eax = LevelIsOpen(ARG32(0));
	g_esp += 4u;
}

void LevelIsFinished_entry(void)
{
	g_eax = LevelIsFinished(ARG32(0));
	g_esp += 4u;
}

void LevelSetFinished_entry(void)
{
	LevelSetFinished(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void LevelIsBoss_entry(void)
{
	g_eax = LevelIsBoss(ARG32(0));
	g_esp += 4u;
}

void LevelsSetAllOpen_entry(void)
{
	g_eax = LevelsSetAllOpen(ARG32(0));
	g_esp += 4u;
}

void LevelGetChapter_entry(void)
{
	g_eax = LevelGetChapter(ARG32(0));
	g_esp += 4u;
}

void LevelCountsAsFinished_entry(void)
{
	g_eax = LevelCountsAsFinished(ARG32(0));
	g_esp += 4u;
}

void LevelUnlock_entry(void)
{
	LevelUnlock(ARG32(0));
	g_esp += 4u;
}

void LevelIsUnlocked_entry(void)
{
	g_eax = LevelIsUnlocked(ARG32(0));
	g_esp += 4u;
}

void LevelProgressReset_entry(void)
{
	LevelProgressReset();
	g_esp += 4u;
}

void LevelChapterNotStarted_entry(void)
{
	g_eax = LevelChapterNotStarted(ARG32(0));
	g_esp += 4u;
}

void ChapterAlwaysHasUnfinishedLevel_entry(void)
{
	g_eax = ChapterAlwaysHasUnfinishedLevel(ARG32(0));
	g_esp += 4u;
}

void LevelGetFlags_entry(void)
{
	g_eax = LevelGetFlags(ARG32(0));
	g_esp += 4u;
}

void LevelRequirementsMet_entry(void)
{
	g_eax = LevelRequirementsMet(ARG32(0));
	g_esp += 4u;
}

void LevelNext_entry(void)
{
	g_eax = LevelNext(ARG32(0));
	g_esp += 4u;
}

void LevelUseObjectTypes_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LevelUseObjectTypes(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelReleaseObjectTypes_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_edx = LevelReleaseObjectTypes(g_eax, g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelCreateSceneBounds_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LevelCreateSceneBounds(g_eax, g_ebx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelReleaseMusicAndObjects_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LevelReleaseMusicAndObjects(g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelMusicPause_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelMusicPause(g_edx);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelMusicResume_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelMusicResume();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void MusicResumeObject_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = MusicResumeObject(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelMusicSetVolume_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelMusicSetVolume(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelCreateSceneBoundsResolved_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LevelCreateSceneBoundsResolved(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelGetBounds_entry(void)
{
	LevelGetBounds(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void LevelStoreFileBounds_entry(void)
{
	LevelStoreFileBounds(g_eax, g_ecx);
	g_esp += 4u;
}

void LevelMusicPlayAction_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t edi_out = g_edi;
	LevelMusicPlayAction(ARG32(0), ARG32(1), &eax_out, &edx_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void LevelObjectGetTypeFlags_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelObjectGetTypeFlags();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelResetObjectTable_entry(void)
{
	LevelResetObjectTable();
	g_esp += 4u;
}

void LevelFinishMark_entry(void)
{
	LevelFinishMark(ARG32(0));
	g_esp += 4u;
}

void LevelGroupCompletedCountIncrement_entry(void)
{
	g_eax = LevelGroupCompletedCountIncrement(ARG32(0));
	g_esp += 4u;
}

void LevelGroupCompletedCountGet_entry(void)
{
	g_eax = LevelGroupCompletedCountGet(ARG32(0));
	g_esp += 4u;
}

void LevelGroupCompletedCountMinimum_entry(void)
{
	g_eax = LevelGroupCompletedCountMinimum();
	g_esp += 4u;
}

void LevelShutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelShutdown(g_edx, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelStatsReset_entry(void)
{
	LevelStatsReset();
	g_esp += 4u;
}

void LevelFindFirstOpenUnfinished_entry(void)
{
	g_eax = LevelFindFirstOpenUnfinished();
	g_esp += 4u;
}

void LevelSelectDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	LevelSelectDestroy(g_eax, g_edx, ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelCycleUntilOpen_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelCycleUntilOpen(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelRangeSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	LevelRangeSet(g_edi, ARG32(0), ARG32(1), ARG32(2), &eax_out, &ebp_out);
	g_ebx = ebx_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void LevelBoundsSet_entry(void)
{
	g_eax = LevelBoundsSet(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void LevelGravitySet_entry(void)
{
	LevelGravitySet(ARG32(0));
	g_esp += 4u;
}

void LevelGravityGet_entry(void)
{
	x87_push(LevelGravityGet());
	g_esp += 4u;
}

void LevelClampObjectToBounds_entry(void)
{
	g_eax = LevelClampObjectToBounds(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}
