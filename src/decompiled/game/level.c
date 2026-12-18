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
	uint32_t player_stand_in_entity_node_handle = 0;

	player_stand_in_entity_node_handle = PlayerStandInEntityNodeFindNthPlayer(0u);
	if (player_stand_in_entity_node_handle != 0u)
	{
		player_stand_in_entity_node_handle = PlayerStandInEntityNodeFindNthPlayer(1u);
		if (player_stand_in_entity_node_handle != 0u)
			return 1u;
	}
	return 0u;
}

/* Not a function: the return of LevelHasTwoPlayerStandIns, which the disassembler cut off as a function
   of its own: a lone ret. Nothing calls it. */
void LevelHasTwoPlayerStandInsReturn(void)
{
}

/* Sets a level's AI up: the path graph, the fire steps, the movement pattern figures and the target
   list, then every EntityAI (AIInitialize), their lock-on, and the first check of each one's target. */
uint32_t LevelAIInitialize(void)
{
	PathNodeGraphBuild();
	AIDataInitFireSteps();
	AIFireStepsInit();
	MovementPatternFiguresCreate();
	return AIsInitialize();
}

/* The last call of LevelAIInitialize (entered 0x14 bytes in): AIsInitialize with dummy output pointers,
   returning its eax. */
uint32_t LevelAIInitializeTail(void)
{
	return AIsInitialize();
}

/* The number of levels in Levels: the entries before the one whose flags are -1. */
uint32_t LevelCount(void)
{
	uint32_t count = 0, level = 0, next_flags = 0;

	count = 0u;
	if (Level_flags(Levels(0)) == 0xFFFFFFFFu)
		return count;
	level = Levels_VA;
	do
	{
		next_flags = MEM32(level + 0x54u);
		level += 0x54u;
		count++;
	} while (next_flags != 0xFFFFFFFFu);
	return count;
}

/* A level's entry in Levels, by its number. */
uint32_t LevelGet(uint32_t level)
{
	return Levels(level);
}

/* Sets the level being played (LevelCurrent). Hands back the one before. */
uint32_t LevelSetCurrent(uint32_t level)
{
	uint32_t previous = 0;

	previous = LevelCurrent;
	LevelCurrent = level;
	return previous;
}

/* The level being played (LevelCurrent). */
uint32_t LevelGetCurrent(void)
{
	return LevelCurrent;
}

/* Formats the level's file path from Level_file_VA(Levels(level_index)) into the static buffer at
   0x1E6358 with crt_sprintf and returns that buffer. */
uint32_t LevelBuildFilePath(uint32_t level_index)
{
	uint32_t arg2 = 0;

	arg2 = Level_file_VA(Levels(level_index));
	x86_call(crt_sprintf, 0x0002504Cu, 3, LevelFilePath_VA, LevelFileNameFormat_VA, arg2);
	return LevelFilePath_VA;
}

/* Returns the static level file path buffer at 0x1E6358 that LevelBuildFilePath fills. */
uint32_t LevelGetFilePath(void)
{
	return LevelFilePath_VA;
}

/* Whether a level can be chosen: never one not shown on its own; every other with the code that unlocks
   every mission (Cheats' 2) or while LevelsAllOpen is set; a versus arena with its flag 0x20 or
   MULTIMAYHEM's cheat (0x100); one with its flag 8 once every other level of its chapter shown on its
   own is finished; any other once the levels it requires are finished. */
uint32_t LevelIsOpen(uint32_t level)
{
	uint8_t other_flags = 0;
	uint16_t requires = 0, requires_also = 0;
	uint32_t cheat_on = 0, first_done = 0, flags = 0, i = 0, level_2 = 0, level_3 = 0, level_4 = 0, level_count = 0, second_done = 0;
	uint32_t t1 = 0;

	level_2 = level;
	t1 = Levels(level_2);
	level_3 = t1;
	if (t1 == 0u || (((uint8_t)Level_flags(level_3)) & 4u) != 0u)
		return 0u;
	cheat_on = CheatIsOn(2u);
	if (cheat_on != 0u || LevelsAllOpen != 0u)
		return 1u;
	flags = Level_flags(level_3);
	if ((flags & 0x80000u) != 0u)
	{
		if ((flags & 0x20u) == 0u)
		{
			cheat_on = CheatIsOn(0x100u);
			if (cheat_on == 0u)
				return 0u;
		}
		return 1u;
	}
	if ((flags & 8u) == 0u)
	{
		requires = (uint16_t)Level_requires(level_3);
		first_done = 1u;
		second_done = 1u;
		if (requires != 0xFFFFu)
		{
			if ((((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires))) & 1u) == 0u)
				first_done = 0u;
		}
		else
		{
			if ((uint16_t)Level_requires_also(level_3) == requires)
				return 1u;
			if (requires != requires)
			{
				if ((((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires))) & 1u) == 0u)
					first_done = 0u;
				requires_also = (uint16_t)Level_requires_also(level_3);
				if (requires_also != 0xFFFFu && (((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires_also))) & 1u) == 0u)
					second_done = 0u;
				if (first_done == 0u || second_done == 0u)
					return 0u;
				return 1u;
			}
		}
		requires_also = (uint16_t)Level_requires_also(level_3);
		if (requires_also != 0xFFFFu && (((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires_also))) & 1u) == 0u)
			second_done = 0u;
		if (first_done == 0u || second_done == 0u)
			return 0u;
		return 1u;
	}
	level_count = LevelCount();
	i = 0u;
	if ((int32_t)level_count <= 0)
		return 1u;
	level_4 = Levels_VA;
	do
	{
		if (i != level_2)
		{
			other_flags = (uint8_t)MEM32(level_4);
			if ((other_flags & 4u) == 0u && Level_chapter(level_3) == MEM32(level_4 + 0x50u) && (other_flags & 1u) == 0u)
				return 0u;
		}
		level_4 += 0x54u;
		i++;
	} while ((int32_t)i < (int32_t)level_count);
	return 1u;
}

/* Whether a level is finished (its flag 1). */
uint32_t LevelIsFinished(uint32_t level)
{
	uint32_t level_2 = 0;
	uint32_t t1 = 0;

	t1 = Levels(level);
	level_2 = t1;
	if (t1 != 0u)
		return Level_flags(level_2) & 1u;
	return 0u;
}

/* Marks a level finished or not. */
void LevelSetFinished(uint32_t level, uint32_t finished)
{
	uint32_t flags = 0, level_2 = 0;
	uint32_t t1 = 0;

	level_2 = Levels(level);
	t1 = finished;
	flags = Level_flags(level_2);
	if (t1 == 0u)
	{
		Level_flags(level_2) = flags & ~1u;
		return;
	}
	Level_flags(level_2) = flags | 1u;
}

/* Whether a level is a boss mission (its flag 0x10). */
uint32_t LevelIsBoss(uint32_t level)
{
	uint32_t level_2 = 0;
	uint32_t t1 = 0;

	t1 = Levels(level);
	level_2 = t1;
	if (t1 != 0u)
		return Level_flags(level_2) & 0x10u;
	return 0u;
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
	return Level_chapter(Levels(level));
}

/* Whether a level is finished, or every one is with the code that unlocks every mission (Cheats' 2). */
uint32_t LevelCountsAsFinished(uint32_t level)
{
	uint32_t cheat_on = 0, level_2 = 0;
	uint32_t level_3 = 0;
	uint32_t t1 = 0;

	level_3 = level;
	cheat_on = CheatIsOn(2u);
	if (cheat_on != 0u)
		return 1u;
	t1 = Levels(level_3);
	level_2 = t1;
	if (t1 != 0u)
		return Level_flags(level_2) & 1u;
	return 0u;
}

/* For a level index in 0x3B..0x49 whose Levels entry exists, sets the 0x20 bit of its flags when the
   0x80000 bit is already set. */
void LevelUnlock(uint32_t level_index)
{
	uint32_t flags = 0, level = 0, level_index_2 = 0;
	uint32_t t1 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 >= 0x3B && (int32_t)level_index_2 <= 0x49)
	{
		t1 = Levels(level_index_2);
		level = t1;
		if (t1 != 0u)
		{
			flags = Level_flags(level);
			if ((flags & 0x80000u) != 0u)
				Level_flags(level) = flags | 0x20u;
		}
	}
}

/* Returns 1 when the level index is in 0x3B..0x49 and its Levels entry has both the 0x80000 and 0x20
   flag bits set, else 0. */
uint32_t LevelIsUnlocked(uint32_t level_index)
{
	uint32_t flags = 0, level = 0, level_index_2 = 0;
	uint32_t t1 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 >= 0x3B && (int32_t)level_index_2 <= 0x49)
	{
		t1 = Levels(level_index_2);
		level = t1;
		if (t1 != 0u)
		{
			flags = Level_flags(level);
			if ((flags & 0x80000u) != 0u && (flags & 0x20u) != 0u)
				return 1u;
		}
	}
	return 0u;
}

/* Clears bit 0 of every level's flags, clears the 0x20 bit from Levels(59) through the end of the array,
   re-sets 0x20 on Levels(59), and sets LevelCurrent to 0. */
void LevelProgressReset(void)
{
	uint32_t level = 0;

	level = Levels_VA;
	do
	{
		MEM32(level) = MEM32(level) & ~1u;
		level += 0x54u;
	} while ((int32_t)level < 0x1B0554);
	level = Levels(59);
	do
	{
		MEM32(level) = MEM32(level) & ~0x20u;
		level += 0x54u;
	} while ((int32_t)level <= 0x1B04AC);
	Level_flags(Levels(59)) = Level_flags(Levels(59)) | 0x20u;
	LevelCurrent = 0u;
}

/* Whether no level of a chapter is finished yet. */
void LevelChapterNotStarted(uint32_t chapter, uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t chapter_2 = 0, level = 0;

	chapter_2 = chapter;
	*p_eax = 1u;
	level = Levels_VA;
	while (MEM32(level + 0x50u) != chapter_2 || (MEM8(level) & 1u) == 0u)
	{
		level += 0x54u;
		if ((int32_t)level >= 0x1B0554)
		{
			return;
		}
	}
	*p_eax = 0u;
}

/* Meant to say whether the chapter has a level not finished: goes over Levels for one whose
   Level.chapter is the given chapter and whose flag 1 (finished) is clear, then hands back 1 whether it
   found one or reached the end of the table. MissionCompleteScreenBuildSections calls it with the
   screen's chapter and only tests that 1, so it is always true. */
uint32_t ChapterAlwaysHasUnfinishedLevel(uint32_t chapter)
{
	uint32_t chapter_2 = 0, level = 0;

	chapter_2 = chapter;
	level = Levels_VA;
	do
	{
		if (MEM32(level + 0x50u) == chapter_2 && (MEM8(level) & 1u) == 0u)
			break;
		level += 0x54u;
	} while ((int32_t)level < 0x1B0554);
	return 1u;
}

/* Plays the story's movie that goes before a level: a chapter's (M100, M200, M300, M400, M500) before
   its first levels while LevelChapterNotStarted, and M103 and M104 before levels 2 and 4. */
void LevelPlayMovie(uint32_t level, uint32_t *p_eax, uint32_t *p_edi)
{
	uint32_t eax = 0, ecx = 0, level_2 = 0;

	if (Level_flags(Levels(0)) != 0xFFFFFFFFu)
	{
		level_2 = Levels_VA;
		do
		{
			ecx = MEM32(level_2 + 0x54u);
			level_2 += 0x54u;
		} while (ecx != 0xFFFFFFFFu);
	}
	eax = level;
	if (eax <= 0x2Cu)
	{
		eax = MEM8(eax + 0x254E0u);
		switch (eax)
		{
		case 0:
			LevelChapterNotStarted(0u, &eax, p_edi);
			if (eax != 0u)
			{
				eax = MoviePlay(M100Text_VA, 1u, 0u);
				*p_eax = eax;
				return;
			}
			break;
		case 1:
			eax = MoviePlay(M103Text_VA, 1u, 0u);
			*p_eax = eax;
			return;
		case 2:
			eax = MoviePlay(M104Text_VA, 1u, 0u);
			*p_eax = eax;
			return;
		case 3:
			LevelChapterNotStarted(1u, &eax, p_edi);
			if (eax != 0u)
			{
				eax = MoviePlay(M200Text_VA, 1u, 0u);
				*p_eax = eax;
				return;
			}
			break;
		case 4:
			LevelChapterNotStarted(2u, &eax, p_edi);
			if (eax != 0u)
			{
				eax = MoviePlay(M300Text_VA, 1u, 0u);
				*p_eax = eax;
				return;
			}
			break;
		case 5:
			LevelChapterNotStarted(3u, &eax, p_edi);
			if (eax != 0u)
			{
				eax = MoviePlay(M400Text_VA, 1u, 0u);
				*p_eax = eax;
				return;
			}
			break;
		case 6:
			LevelChapterNotStarted(4u, &eax, p_edi);
			if (eax != 0u)
				eax = MoviePlay(M500Text_VA, 1u, 0u);
			break;
		case 7:
			break;
		}
	}
	*p_eax = eax;
}

/* Plays the story's last movie (M500Post) once the last level is finished. */
uint32_t LevelPlayEndMovie(uint32_t level)
{
	uint32_t result = 0;

	result = LevelCurrent * 0x54u;
	if ((MEM8(result + Levels_VA) & 1u) != 0u && level == 0x31u)
		result = MoviePlay(M500PostText_VA, 1u, 0u);
	return result;
}

/* Returns the flags word of Levels(level_index), or of Levels(LevelCurrent) when level_index is
   negative, and 0 when the level entry is null. */
uint32_t LevelGetFlags(uint32_t level_index)
{
	uint32_t level_index_2 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 < 0)
		level_index_2 = LevelCurrent;
	level_index_2 = Levels(level_index_2);
	if (level_index_2 == 0u)
		return 0u;
	return Level_flags(level_index_2);
}

/* Whether what a level requires is done: never for one not shown on its own; one with its flag 8 once
   every other level of its chapter shown on its own is finished; any other once the levels it requires
   are finished. */
uint32_t LevelRequirementsMet(uint32_t level)
{
	uint8_t flags = 0, other_flags = 0;
	uint16_t requires = 0, requires_also = 0;
	uint32_t first_done = 0, i = 0, level_2 = 0, level_3 = 0, level_4 = 0, level_count = 0, second_done = 0;
	uint32_t t1 = 0;

	level_2 = level;
	t1 = Levels(level_2);
	level_3 = t1;
	if (t1 != 0u)
	{
		flags = (uint8_t)Level_flags(level_3);
		if ((flags & 4u) != 0u)
			return 0u;
		if ((flags & 8u) == 0u)
		{
			requires = (uint16_t)Level_requires(level_3);
			first_done = 1u;
			second_done = 1u;
			if (requires != 0xFFFFu)
			{
				if ((((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires))) & 1u) == 0u)
					first_done = 0u;
			}
			else
			{
				if ((uint16_t)Level_requires_also(level_3) == requires)
					return 1u;
				if (requires != requires)
				{
					if ((((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires))) & 1u) == 0u)
						first_done = 0u;
					requires_also = (uint16_t)Level_requires_also(level_3);
					if (requires_also != 0xFFFFu && (((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires_also))) & 1u) == 0u)
						second_done = 0u;
					if (first_done == 0u || second_done == 0u)
						return 0u;
					return 1u;
				}
			}
			requires_also = (uint16_t)Level_requires_also(level_3);
			if (requires_also != 0xFFFFu && (((uint8_t)Level_flags(Levels((uint32_t)(int16_t)requires_also))) & 1u) == 0u)
				second_done = 0u;
			if (first_done == 0u || second_done == 0u)
				return 0u;
			return 1u;
		}
		level_count = LevelCount();
		i = 0u;
		if ((int32_t)level_count <= 0)
			return 1u;
		level_4 = Levels_VA;
		do
		{
			if (i != level_2)
			{
				other_flags = (uint8_t)MEM32(level_4);
				if ((other_flags & 4u) == 0u && Level_chapter(level_3) == MEM32(level_4 + 0x50u) && (other_flags & 1u) == 0u)
					return 0u;
			}
			level_4 += 0x54u;
			i++;
		} while ((int32_t)i < (int32_t)level_count);
		return 1u;
	}
	return 0u;
}

/* The level the game goes on to after one: a story's level, with WEWILLWIN's cheat (Cheats' 2) the next
   shown on its own (0 past the last), otherwise the next whose requirements are met and that is not
   finished, after it and then from the first; the training's 50 to 52 and 52 to 54; a versus arena
   itself. -1 for none. */
uint32_t LevelNext(uint32_t level)
{
	uint32_t cheat_on = 0, i = 0, level_2 = 0, level_3 = 0, level_entry = 0, level_entry_2 = 0, level_index = 0, level_index_2 = 0, met = 0;

	level_2 = level;
	if ((int32_t)level_2 >= 0x32)
	{
		if ((int32_t)level_2 >= 0x3B)
		{
			level_index = level_2;
			return level_index;
		}
		if (level_2 == 0x32u)
			return 0x34u;
		if (level_2 != 0x34u)
			return 0xFFFFFFFFu;
		return 0x36u;
	}
	cheat_on = CheatIsOn(2u);
	if (cheat_on == 0u)
	{
		level_index_2 = level_2 + 1u;
		if ((int32_t)level_index_2 < 0x32)
		{
			level_entry_2 = Levels(level_index_2);
			do
			{
				met = LevelRequirementsMet(level_index_2);
				if (met != 0u && (level_entry_2 == 0u || (Level_flags(level_entry_2) & 1u) == 0u))
					return level_index_2;
				level_entry_2 += 0x54u;
				level_index_2++;
			} while ((int32_t)level_entry_2 < 0x1AFD20);
		}
		i = 0u;
		if ((int32_t)level_2 <= 0)
			return 0xFFFFFFFFu;
		level_3 = Levels_VA;
		for (;;)
		{
			met = LevelRequirementsMet(i);
			if (met != 0u && (level_3 == 0u || (MEM32(level_3) & 1u) == 0u))
				break;
			i++;
			level_3 += 0x54u;
			if ((int32_t)level_2 <= (int32_t)i)
				return 0xFFFFFFFFu;
		}
		return i;
	}
	level_index = level_2 + 1u;
	if ((int32_t)level_index >= 0x32)
		return 0u;
	level_entry = Levels(level_index);
	do
	{
		if ((((uint8_t)Level_flags(level_entry)) & 4u) == 0u)
			return level_index;
		level_entry += 0x54u;
		level_index++;
	} while ((int32_t)level_entry < 0x1AFD20);
	return 0u;
}

/* Walks the 32 (type, id) entries at offset 0x90 of the level structure passed in and calls
   GameObjectTypeUse for each, then calls GameObjectTypeUse for a fixed set of level object types. */
void LevelUseObjectTypes(uint32_t level_object)
{
	uint32_t object_type = 0, slots_left = 0, type_slot = 0;
	uint32_t t1 = 0;

	type_slot = level_object + 0x90u;
	slots_left = 0x20u;
	do
	{
		object_type = MEM32(type_slot);
		if (object_type != 0u)
			GameObjectTypeUse(MEM16(type_slot + 2u), object_type & 0xFFFFu);
		type_slot += 4u;
		t1 = slots_left;
		slots_left = t1 - 1u;
	} while (t1 != 1u);
	GameObjectTypeUse(0xDu, 4u);
	GameObjectTypeUse(0xDu, 0x1Bu);
	GameObjectTypeUse(0xAu, 0xBu);
	GameObjectTypeUse(0xAu, 0xEu);
	GameObjectTypeUse(0xAu, 0xAu);
	GameObjectTypeUse(0xAu, 0x10u);
	GameObjectTypeUse(0xAu, 0xDu);
}

/* Releases every non-zero game object type held by the level: each entry of the 32-slot table at +0x90
   as (MEM16(+2), MEM32 & 0xFFFF) and the fixed pairs (0x0D,4), (0x0D,0x1B), (0x0A,0x0B), (0x0A,0x0E),
   (0x0A,0x0A), (0x0A,0x10), (0x0A,0x0D) through GameObjectTypeRelease. */
void LevelReleaseObjectTypes(uint32_t level_object)
{
	uint32_t object_type = 0, slots_left = 0, type_slot = 0;
	uint32_t t1 = 0;

	type_slot = level_object + 0x90u;
	slots_left = 0x20u;
	do
	{
		object_type = MEM32(type_slot);
		if (object_type != 0u)
			GameObjectTypeRelease(MEM16(type_slot + 2u), object_type & 0xFFFFu);
		type_slot += 4u;
		t1 = slots_left;
		slots_left = t1 - 1u;
	} while (t1 != 1u);
	GameObjectTypeRelease(0xDu, 4u);
	GameObjectTypeRelease(0xDu, 0x1Bu);
	GameObjectTypeRelease(0xAu, 0xBu);
	GameObjectTypeRelease(0xAu, 0xEu);
	GameObjectTypeRelease(0xAu, 0xAu);
	GameObjectTypeRelease(0xAu, 0x10u);
	GameObjectTypeRelease(0xAu, 0xDu);
}

typedef volatile struct
{
	union { uint32_t u; float f; } bounds_min_x;
	float bounds_min_y;
	union { uint32_t u; float f; } bounds_min_z;
	union { uint32_t u; float f; } bounds_max_x;
	float bounds_max_y;
	union { uint32_t u; float f; } bounds_max_z;
} LevelCreateSceneBounds_Locals;

/* Stores the two vec3s ebx and edi into the level's bounds at +0x40 and +0x4C, builds six ?100-expanded
   corner vectors into the scene objects 0x1E64D0..0x1E64E4 via vcVolumeObjectSetHitBounds, sets their
   flags with vcSceneObjectChangeFlags and vcSceneObjectSetCollisionGroups, and calls LevelBoundsSet(ebx,
   edi); called from gcLevel_Create. */
void LevelCreateSceneBounds(uint32_t level_object, uint32_t bounds_min, uint32_t bounds_max)
{
	LevelCreateSceneBounds_Locals *local = NULL;
	uint32_t face_handle = 0, face_handle_2 = 0, face_handle_3 = 0, frame = 0, handle = 0, level_bounds_face_entry = 0, x = 0, z = 0, z_2 = 0;
	uint32_t z_3 = 0, z_4 = 0, x_3 = 0, x_2 = 0;
	float y_2 = 0, stack = 0, stack_34 = 0, stack_38 = 0, stack_3C = 0, stack_40 = 0, stack_44 = 0;
	double f1 = 0, y = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	local = (LevelCreateSceneBounds_Locals *)XBOX_PTR(frame);
	gcLevel_scene_bounds_min(level_object)[0] = Vector3_x(bounds_min);
	gcLevel_scene_bounds_min(level_object)[1] = Vector3_y(bounds_min);
	gcLevel_scene_bounds_min(level_object)[2] = Vector3_z(bounds_min);
	gcLevel_scene_bounds_max(level_object)[0] = Vector3_x(bounds_max);
	gcLevel_scene_bounds_max(level_object)[1] = Vector3_y(bounds_max);
	gcLevel_scene_bounds_max(level_object)[2] = Vector3_z(bounds_max);
	y = (double)Vector3_y(bounds_max);
	x = Vector3_x_BITS(bounds_min);
	z = Vector3_z_BITS(bounds_min);
	x_2 = x;
	f1 = x87_float(x);
	x = Vector3_x_BITS(bounds_max);
	f1 = x87_round(f1 - 1e+02);
	y_2 = Vector3_y(bounds_min);
	z_2 = Vector3_z_BITS(bounds_max);
	z_3 = z;
	stack = (float)f1;
	x_3 = x;
	z_4 = z_2;
	stack_40 = (float)x87_round(y_2 - 1e+02);
	stack_3C = (float)x87_round(x87_float(z) - 1e+02);
	local->bounds_min_z.f = stack_3C;
	stack_38 = (float)x87_round(x87_float(x) + 1e+02);
	local->bounds_max_x.f = stack_38;
	stack_34 = (float)x87_round(y + 1e+02);
	local->bounds_max_y = stack_34;
	handle = LevelBoundsFaces(0);
	stack_44 = (float)x87_round(x87_float(z_2) + 1e+02);
	local->bounds_min_x.f = (float)f1;
	local->bounds_max_z.f = stack_44;
	local->bounds_min_y = (float)y;
	vcVolumeObjectSetHitBounds(handle, frame);
	local->bounds_min_x.f = stack;
	local->bounds_min_y = stack_40;
	local->bounds_max_x.f = stack_38;
	local->bounds_max_y = y_2;
	face_handle = LevelBoundsFaces(1);
	local->bounds_min_z.f = stack_3C;
	local->bounds_max_z.f = stack_44;
	vcVolumeObjectSetHitBounds(face_handle, frame);
	local->bounds_min_x.f = stack;
	local->bounds_min_y = stack_40;
	local->bounds_min_z.f = stack_3C;
	local->bounds_max_x.u = x_2;
	local->bounds_max_y = stack_34;
	handle = LevelBoundsFaces(2);
	local->bounds_max_z.f = stack_44;
	vcVolumeObjectSetHitBounds(handle, frame);
	local->bounds_min_x.u = x_3;
	local->bounds_min_y = stack_40;
	local->bounds_max_x.f = stack_38;
	local->bounds_max_y = stack_34;
	face_handle_3 = LevelBoundsFaces(3);
	local->bounds_min_z.f = stack_3C;
	local->bounds_max_z.f = stack_44;
	vcVolumeObjectSetHitBounds(face_handle_3, frame);
	local->bounds_min_x.f = stack;
	local->bounds_min_y = stack_40;
	local->bounds_max_x.f = stack_38;
	local->bounds_max_y = stack_34;
	face_handle = LevelBoundsFaces(4);
	local->bounds_min_z.u = z_4;
	local->bounds_max_z.f = stack_44;
	vcVolumeObjectSetHitBounds(face_handle, frame);
	local->bounds_min_x.f = stack;
	local->bounds_min_y = stack_40;
	local->bounds_max_x.f = stack_38;
	local->bounds_max_y = stack_34;
	face_handle_2 = LevelBoundsFaces(5);
	local->bounds_min_z.f = stack_3C;
	local->bounds_max_z.u = z_3;
	vcVolumeObjectSetHitBounds(face_handle_2, frame);
	level_bounds_face_entry = LevelBoundsFaces_VA;
	do
	{
		vcSceneObjectChangeFlags(MEM32(level_bounds_face_entry), 0u, 0x10u);
		vcSceneObjectSetCollisionGroups(MEM32(level_bounds_face_entry), 1u);
		level_bounds_face_entry += 4u;
	} while ((int32_t)level_bounds_face_entry < 0x1E64E8);
	LevelBoundsSet(bounds_min, bounds_max);
	g_esp = g_esp + 0x18u;
}

/* Releases LevelMusic with MusicRelease then vcObjectRelease and clears it, then releases each object in
   the table at 0x1E64D0..0x1E64E8 and zeroes the slots. */
void LevelReleaseMusicAndObjects(void)
{
	uint32_t level_bounds_face_entry = 0, music = 0;

	music = LevelMusic;
	if (music != 0u)
	{
		MusicRelease(music);
		vcObjectRelease(LevelMusic);
		LevelMusic = 0u;
	}
	level_bounds_face_entry = LevelBoundsFaces_VA;
	do
	{
		vcObjectRelease(MEM32(level_bounds_face_entry));
		MEM32(level_bounds_face_entry) = 0u;
		level_bounds_face_entry += 4u;
	} while ((int32_t)level_bounds_face_entry < 0x1E64E8);
}

/* Pauses LevelMusic with MusicPause when LevelMusic is not null. */
uint32_t LevelMusicPause(void)
{
	uint32_t result = 0;

	result = LevelMusic;
	if (result != 0u)
		result = MusicPause(result);
	return result;
}

/* Resumes LevelMusic with MusicResume when LevelMusic is not null. */
uint32_t LevelMusicResume(void)
{
	uint32_t result = 0;

	result = LevelMusic;
	if (result != 0u)
		result = MusicResume(result);
	return result;
}

/* Calls MusicResume on the music object passed in eax when it is not null. */
uint32_t MusicResumeObject(uint32_t eax)
{
	if (eax != 0u)
		eax = MusicResume(eax);
	return eax;
}

/* If LevelMusic is set, passes it and the given value to MusicSetBufferVolumes; the callers compute that
   value as a 0..1 menu setting (index * 0.071428575f), so it probably sets the level music volume. */
uint32_t LevelMusicSetVolume(uint32_t volume)
{
	uint32_t result = 0, volume_2 = 0;

	result = LevelMusic;
	if (result != 0u)
	{
		volume_2 = volume;
		result = MusicSetBufferVolumes(result, volume_2);
	}
	return result;
}

/* Resolves the object given by arg0 through the vcObjectCache (vcObjectCacheHandle, vcObjectCacheData,
   vcClassByType) and passes the resolved object to LevelCreateSceneBounds along with bounds_min, esi and
   bounds_max, using a null object for an invalid handle. */
void LevelCreateSceneBoundsResolved(uint32_t level_handle, uint32_t bounds_min, uint32_t bounds_max)
{
	uint32_t level_handle_2 = 0, vc_object_cache_data = 0;

	level_handle_2 = level_handle;
	if (level_handle_2 == vcObjectCacheHandle)
	{
		LevelCreateSceneBounds(vcObjectCacheData, bounds_min, bounds_max);
		return;
	}
	if (level_handle_2 == 0u || (level_handle_2 & ~0xFFFFFFu) != 0u)
	{
		LevelCreateSceneBounds(0u, bounds_min, bounds_max);
		return;
	}
	vcObjectCacheHandle = level_handle_2;
	vc_object_cache_data = MEM32((level_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(level_handle_2 >> 16)));
	vcObjectCacheData = vc_object_cache_data;
	LevelCreateSceneBounds(vc_object_cache_data, bounds_min, bounds_max);
}

/* Reads the level object from the object cache and copies its six bounds fields at +0x40..+0x54 into the
   caller's buffer, falling back to LevelFileBoundsMin/LevelFileBoundsMax when there is no object. */
void LevelGetBounds(uint32_t level_handle, uint32_t bounds_out)
{
	uint32_t level_box = 0, level_box_2 = 0, level_handle_2 = 0, level_object = 0;

	level_handle_2 = level_handle;
	if (level_handle_2 == vcObjectCacheHandle)
	{
		level_object = vcObjectCacheData;
		if (level_object == 0u)
		{
			level_box = bounds_out;
			LevelBox_min_x(level_box) = (float)(double)LevelFileBoundsMin(0);
			LevelBox_min_y(level_box) = LevelFileBoundsMin(1);
			LevelBox_min_z(level_box) = LevelFileBoundsMin(2);
			LevelBox_max_x(level_box) = LevelFileBoundsMax(0);
			LevelBox_max_y(level_box) = LevelFileBoundsMax(1);
			LevelBox_max_z(level_box) = LevelFileBoundsMax(2);
			return;
		}
		level_box_2 = bounds_out;
		LevelBox_min_x(level_box_2) = gcLevel_scene_bounds_min(level_object)[0];
		LevelBox_min_y(level_box_2) = gcLevel_scene_bounds_min(level_object)[1];
		LevelBox_min_z(level_box_2) = gcLevel_scene_bounds_min(level_object)[2];
		LevelBox_max_x(level_box_2) = gcLevel_scene_bounds_max(level_object)[0];
		LevelBox_max_y(level_box_2) = gcLevel_scene_bounds_max(level_object)[1];
		LevelBox_max_z(level_box_2) = gcLevel_scene_bounds_max(level_object)[2];
		return;
	}
	if (level_handle_2 == 0u || (level_handle_2 & ~0xFFFFFFu) != 0u)
	{
		level_box = bounds_out;
		LevelBox_min_x(level_box) = (float)(double)LevelFileBoundsMin(0);
		LevelBox_min_y(level_box) = LevelFileBoundsMin(1);
		LevelBox_min_z(level_box) = LevelFileBoundsMin(2);
		LevelBox_max_x(level_box) = LevelFileBoundsMax(0);
		LevelBox_max_y(level_box) = LevelFileBoundsMax(1);
		LevelBox_max_z(level_box) = LevelFileBoundsMax(2);
		return;
	}
	vcObjectCacheHandle = level_handle_2;
	level_object = MEM32((level_handle_2 & 0xFFFFu) * 0x4Cu + vcClass_instances(vcClassByType(level_handle_2 >> 16)));
	vcObjectCacheData = level_object;
	if (level_object == 0u)
	{
		level_box = bounds_out;
		LevelBox_min_x(level_box) = (float)(double)LevelFileBoundsMin(0);
		LevelBox_min_y(level_box) = LevelFileBoundsMin(1);
		LevelBox_min_z(level_box) = LevelFileBoundsMin(2);
		LevelBox_max_x(level_box) = LevelFileBoundsMax(0);
		LevelBox_max_y(level_box) = LevelFileBoundsMax(1);
		LevelBox_max_z(level_box) = LevelFileBoundsMax(2);
		return;
	}
	level_box_2 = bounds_out;
	LevelBox_min_x(level_box_2) = gcLevel_scene_bounds_min(level_object)[0];
	LevelBox_min_y(level_box_2) = gcLevel_scene_bounds_min(level_object)[1];
	LevelBox_min_z(level_box_2) = gcLevel_scene_bounds_min(level_object)[2];
	LevelBox_max_x(level_box_2) = gcLevel_scene_bounds_max(level_object)[0];
	LevelBox_max_y(level_box_2) = gcLevel_scene_bounds_max(level_object)[1];
	LevelBox_max_z(level_box_2) = gcLevel_scene_bounds_max(level_object)[2];
}

/* Stores ecx and the level file bounds (LevelFileBoundsMin_VA and LevelFileBoundsMax_VA) into the fields
   at +4 through +0x14 of the object at eax. */
void LevelStoreFileBounds(uint32_t eax, uint32_t ecx)
{
	MEM32(eax + 4u) = ecx;
	MEMF(eax + 8u) = LevelFileBoundsMin(2);
	MEMF(eax + 0xCu) = LevelFileBoundsMax(0);
	MEMF(eax + 0x10u) = LevelFileBoundsMax(1);
	MEMF(eax + 0x14u) = LevelFileBoundsMax(2);
}

/* Applies an action code to LevelMusic: 0xFFFFFFFE calls MusicRelease, 0xFFFFFFFF resolves the
   level_handle handle with vcObjectCacheResolve and calls MusicPlayPart with the part at +0x110, and any
   other code is passed to MusicPlayPart as the part index. */
uint32_t LevelMusicPlayAction(uint32_t eax, uint32_t level_handle, uint32_t action)
{
	uint32_t action_2 = 0, level_handle_2 = 0, music = 0;

	music = LevelMusic;
	if (music == 0u)
		return eax;
	action_2 = action;
	if (action_2 == 0xFFFFFFFEu)
	{
		eax = MusicRelease(music);
		return eax;
	}
	if (action_2 != 0xFFFFFFFFu)
		return MusicPlayPart(music, action_2);
	level_handle_2 = level_handle;
	eax = vcObjectCacheResolve(level_handle_2);
	if (eax == 0u)
		return eax;
	return MusicPlayPart(music, MEM32(eax + 0x110u));
}

/* Lower-cases gcLevelObject's name from vcObjectGetName and sets the flag word at 0x1E64F4: bit 3 when
   the name contains MenuText_VA, bit 2 when it contains M2402Text_VA or V2402Text_VA, bit 1 when the
   object's +0x88 field is set, and bit 0 when LevelTerrainGetObject returns non-zero. */
uint32_t LevelObjectGetTypeFlags(void)
{
	uint32_t frame = 0, level_record = 0, match = 0, object_name = 0, terrain = 0, type_flags = 0, vc_class = 0, vc_object_cache_handle = 0;

	g_esp = g_esp - 0x18u;
	frame = g_esp;
	vc_object_cache_handle = gcLevelObject;
	type_flags = 0u;
	if (vc_object_cache_handle == 0u)
	{
		g_esp = g_esp + 0x18u;
		return LevelTypeFlags;
	}
	if (vc_object_cache_handle != vcObjectCacheHandle)
	{
		if ((vc_object_cache_handle & ~0xFFFFFFu) != 0u)
			level_record = 0u;
		else
		{
			vc_class = vcClassByType(((uint16_t)(gcLevelObject >> 16)));
			vcObjectCacheHandle = vc_object_cache_handle;
			level_record = MEM32((vc_object_cache_handle & 0xFFFFu) * 0x4Cu + vcClass_instances(vc_class));
			vcObjectCacheData = level_record;
		}
	}
	else
		level_record = vcObjectCacheData;
	object_name = vcObjectGetName(vc_object_cache_handle);
	x86_call(crt_strncpy, 0x00027245u, 3, frame, object_name, 0x14u);
	x86_call(crt_strlwr, 0x0002724Fu, 1, frame);
	match = x86_call(crt_strstr, 0x0002725Eu, 2, frame, MenuText_VA);
	if (match != 0u)
		type_flags = 8u;
	match = x86_call(crt_strstr, 0x00027279u, 2, frame, M2402Text_VA);
	if (match != 0u)
	{
		type_flags |= 4u;
		LevelTypeFlags = type_flags;
		g_esp = g_esp + 0x18u;
		return type_flags;
	}
	match = x86_call(crt_strstr, 0x0002728Fu, 2, frame, V2402Text_VA);
	if (match != 0u)
	{
		type_flags |= 4u;
		LevelTypeFlags = type_flags;
		g_esp = g_esp + 0x18u;
		return type_flags;
	}
	terrain = LevelTerrainGetObject();
	if (terrain != 0u)
	{
		type_flags |= 1u;
		LevelTypeFlags = type_flags;
		g_esp = g_esp + 0x18u;
		return type_flags;
	}
	if (MEM32(level_record + 0x88u) == 0u)
	{
		type_flags |= 4u;
		LevelTypeFlags = type_flags;
		g_esp = g_esp + 0x18u;
		return type_flags;
	}
	type_flags |= 2u;
	LevelTypeFlags = type_flags;
	g_esp = g_esp + 0x18u;
	return type_flags;
}

/* Clears the level's table of 0xEC-byte entries from 0x1E6DA0 up to 0x1EA230 and zeroes the counters at
   0x1E6D98, 0x1E6D94, 0x1E6D64 and 0x1E6D60. */
void LevelResetObjectTable(void)
{
	uint32_t cache_record = 0, cache_slot = 0;

	cache_slot = ObjectPairCache_VA;
	cache_record = ObjectPairCache_VA;
	do
	{
		x86_rep_stos32(cache_record, 0u, 0x3Au);
		MEM32(cache_slot) = 0u;
		cache_record += 0xE8u;
		cache_slot += 0xECu;
	} while ((int32_t)cache_record < 0x1EA230);
	ObjectPairNextFree = 0u;
	ObjectPairUnusedCount = 0u;
	ObjectPairMeasureCount = 0u;
	ObjectPairCacheHits = 0u;
}

/* When the given level index is between 0x3B and 0x49, calls LevelUnlock, marks it finished with
   LevelSetFinished and sets its entry in the finished array at 0x1EA340. */
void LevelFinishMark(uint32_t level_index)
{
	uint32_t level_index_2 = 0;

	level_index_2 = level_index;
	if ((int32_t)level_index_2 >= 0x3B && (int32_t)level_index_2 <= 0x49)
	{
		LevelUnlock(level_index_2);
		LevelSetFinished(level_index_2, 1u);
		SavedGameFinished(level_index_2) = 1u;
	}
}

/* Finds the entry among the eight level ids at 0x1B0A3C that equals the given level, increments its
   completed count at 0x1EA5C8 and returns the new count, or 0 when no entry matches. */
uint32_t LevelGroupCompletedCountIncrement(uint32_t level_index)
{
	uint32_t i = 0, level_index_2 = 0;

	level_index_2 = level_index;
	i = 0u;
	do
	{
		if (level_index_2 == LevelGroupLevels(i))
		{
			SavedGameGroupCounts(i) = SavedGameGroupCounts(i) + 1u;
			return SavedGameGroupCounts(i);
		}
		i++;
	} while ((int32_t)i < 8);
	return 0u;
}

/* Returns the completed count at 0x1EA5C8 of the entry among the eight level ids at 0x1B0A3C that equals
   the given level, or 0 when no entry matches. */
uint32_t LevelGroupCompletedCountGet(uint32_t level_index)
{
	uint32_t i = 0, level_index_2 = 0;

	level_index_2 = level_index;
	i = 0u;
	do
	{
		if (level_index_2 == LevelGroupLevels(i))
			return SavedGameGroupCounts(i);
		i++;
	} while ((int32_t)i < 8);
	return 0u;
}

/* Returns the smallest completed count at 0x1EA5C8 among the eight level ids at 0x1B0A3C whose level
   passes LevelIsBoss, starting from 0xF423F. */
uint32_t LevelGroupCompletedCountMinimum(void)
{
	uint32_t completed_count = 0, is_boss = 0, level_group_level_entry = 0, minimum = 0, save_game_group_count_entry = 0;

	minimum = 0xF423Fu;
	save_game_group_count_entry = SavedGameGroupCounts_VA;
	level_group_level_entry = LevelGroupLevels_VA;
	do
	{
		is_boss = LevelIsBoss(MEM32(level_group_level_entry));
		if (is_boss != 0u)
		{
			completed_count = (int16_t)MEM16(save_game_group_count_entry);
			if ((int32_t)completed_count <= (int32_t)minimum)
				minimum = completed_count;
		}
		level_group_level_entry += 4u;
		save_game_group_count_entry += 2u;
	} while ((int32_t)level_group_level_entry < 0x1B0A5C);
	return minimum;
}

/* Releases the level with LevelReleaseMusicAndObjects, calls DoNothing and then AIShutdown. */
uint32_t LevelShutdown(void)
{
	LevelReleaseMusicAndObjects();
	DoNothing();
	return AIShutdown();
}

/* Called by gcLevel_Load, it resets Stats entries from index 0x60 up to StatsCount-1 to {-1,0,0} and
   sets the global at 0x1EA644 to 0x60. */
void LevelStatsReset(void)
{
	uint32_t i = 0, stat_record = 0, stats_count = 0;

	stats_count = StatsCount;
	i = 0x60u;
	if ((int32_t)stats_count <= 0x60)
	{
		StatsFirstEmpty = 0x60u;
		return;
	}
	stat_record = Stats + 0x488u;
	do
	{
		if ((int32_t)i >= 0 && (int32_t)i < (int32_t)stats_count)
		{
			MEM32(stat_record - 8u) = 0xFFFFFFFFu;
			MEM32(stat_record - 4u) = 0u;
			MEM32(stat_record) = 0u;
		}
		stat_record += 0xCu;
		i++;
	} while ((int32_t)i < (int32_t)stats_count);
	StatsFirstEmpty = 0x60u;
}

/* Scans levels 0 through 0x31 calling LevelIsOpen and LevelIsFinished and returns the first level that
   is open and not finished, or 0 if none is. */
uint32_t LevelFindFirstOpenUnfinished(void)
{
	uint32_t finished = 0, i = 0, open = 0;

	i = 0u;
	for (;;)
	{
		open = LevelIsOpen(i);
		if (open != 0u)
		{
			finished = LevelIsFinished(i);
			if (finished == 0u)
				break;
		}
		i++;
		if ((int32_t)i >= 0x32)
			return 0u;
	}
	return i;
}

/* Destroys the nine GameObject handles at offset 0x164 and the handles at 0x12C, 0x130, 0x134, 0x138 and
   0x140 with GameObjectDestroy, resets the globals at 0x1B1A38 and 0x1B1A3C to -1, and releases the text
   object at 0x20DFE4 with vcObjectReleaseField. */
void LevelSelectDestroy(uint32_t level_select_screen, uint32_t screen_handle)
{
	uint32_t chapter_switch = 0, element_handle = 0, element_slot = 0, ignored = 0, ignored_2 = 0, info_box = 0, level_picture_handle = 0, level_select_screen_2 = 0, list_box = 0, select_prompt = 0, slots_left = 0;
	uint32_t t1 = 0;

	level_select_screen_2 = level_select_screen;
	LevelSelectFirstEntry = 0xFFFFFFFFu;
	LevelSelectLastEntry = 0xFFFFFFFFu;
	ScreenDestroyElements(screen_handle);
	element_slot = level_select_screen_2 + 0x164u;
	slots_left = 9u;
	do
	{
		element_handle = MEM32(element_slot);
		if (element_handle != 0u)
		{
			GameObjectDestroy(element_handle, &ignored, &ignored_2);
			MEM32(element_slot) = 0u;
		}
		t1 = slots_left;
		slots_left = t1 - 1u;
		element_slot += 4u;
	} while (t1 != 1u);
	level_picture_handle = LevelSelectScreen_level_picture_handle(level_select_screen_2);
	if (level_picture_handle != 0u)
		GameObjectDestroy(level_picture_handle, &ignored, &ignored_2);
	select_prompt = LevelSelectScreen_select_prompt(level_select_screen_2);
	if (select_prompt != 0u)
		GameObjectDestroy(select_prompt, &ignored, &ignored_2);
	info_box = LevelSelectScreen_info_box(level_select_screen_2);
	if (info_box != 0u)
		GameObjectDestroy(info_box, &ignored, &ignored_2);
	list_box = LevelSelectScreen_list_box(level_select_screen_2);
	if (list_box != 0u)
		GameObjectDestroy(list_box, &ignored, &ignored_2);
	chapter_switch = LevelSelectScreen_chapter_switch(level_select_screen_2);
	if (chapter_switch != 0u)
		GameObjectDestroy(chapter_switch, &ignored, &ignored_2);
	vcObjectReleaseField(LevelSelectScreenHeadingSprite_VA);
}

/* Steps the game object's level index at offset 0x124 forward when backward is 0 (backward otherwise),
   bounded by the globals at 0x1B1A38 and 0x1B1A3C, repeating until LevelIsOpen returns true and then
   calling LevelSelectScreenShowLevel for the newly selected level. */
uint32_t LevelCycleUntilOpen(uint32_t screen_handle, uint32_t screen, uint32_t backward, uint32_t opened)
{
	uint32_t chapter = 0, chapter_2 = 0, chapter_3 = 0, ebx = 0, first_entry = 0, ignored = 0, last_entry = 0, level_index = 0, level_select_chapter_range_index = 0, level_select_screen = 0, open = 0, result = 0;
	uint32_t screen_handle_2 = 0;

	screen_handle_2 = screen_handle;
	first_entry = LevelSelectFirstEntry;
	level_select_screen = screen;
	chapter_2 = LevelSelectScreen_chapter(level_select_screen);
	ebx = 0u;
	chapter_3 = 7u;
	if (first_entry != 0xFFFFFFFFu)
	{
		ebx = (int32_t)first_entry < 0;
		ebx = (ebx - 1u) & first_entry;
	}
	last_entry = LevelSelectLastEntry;
	if (last_entry != 0xFFFFFFFFu)
	{
		chapter_3 = last_entry;
		if ((int32_t)last_entry >= 7)
			chapter_3 = 7u;
	}
	if (backward == 0u)
	{
		level_select_chapter_range_index = opened;
		if (level_select_chapter_range_index == 0u)
			return level_select_chapter_range_index;
		do
		{
			chapter = LevelSelectScreen_chapter(level_select_screen) + 1u;
			if ((int32_t)chapter_3 < (int32_t)chapter)
				LevelSelectScreen_chapter(level_select_screen) = ebx;
			else
				LevelSelectScreen_chapter(level_select_screen) = chapter;
			open = LevelIsOpen(ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen))));
		} while (open == 0u);
		level_select_chapter_range_index = LevelSelectScreen_chapter(level_select_screen);
		if (chapter_2 != level_select_chapter_range_index)
		{
			level_index = ChapterLevelRange_first_level(LevelSelectChapterRanges(level_select_chapter_range_index));
			level_select_chapter_range_index = level_select_screen;
			LevelSelectScreenShowLevel(screen_handle_2, level_index, &level_select_chapter_range_index, &ignored);
		}
		return level_select_chapter_range_index;
	}
	do
	{
		chapter = LevelSelectScreen_chapter(level_select_screen) - 1u;
		if ((int32_t)ebx <= (int32_t)chapter)
			LevelSelectScreen_chapter(level_select_screen) = chapter;
		else
			LevelSelectScreen_chapter(level_select_screen) = chapter_3;
		open = LevelIsOpen(ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen))));
	} while (open == 0u);
	level_select_chapter_range_index = LevelSelectScreen_chapter(level_select_screen);
	if (chapter_2 == level_select_chapter_range_index)
		return level_select_chapter_range_index;
	level_index = ChapterLevelRange_first_level(LevelSelectChapterRanges(level_select_chapter_range_index));
	result = level_select_screen;
	LevelSelectScreenShowLevel(screen_handle_2, level_index, &result, &ignored);
	return result;
}

/* Stores first_level and last_level into the level-range globals 0x1B1A38 and 0x1B1A3C, clamps the game
   object's level index at 0x124 into that range (using LevelFindFirstOpenUnfinished and LevelGet when
   the range lies within 0..4), and calls LevelSelectScreenShowLevel with the resulting level. */
void LevelRangeSet(uint32_t screen_handle, uint32_t first_level, uint32_t last_level, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t chapter = 0, first_level_2 = 0, ignored = 0, last_level_2 = 0, level_2 = 0, level_3 = 0, level_select_screen = 0, level_select_screen_2 = 0, level_select_screen_handle = 0;

	level_select_screen_handle = screen_handle;
	if (level_select_screen_handle != GameObjectLastHandle)
	{
		GameObjectFromHandle(level_select_screen_handle, &level_select_screen, &ignored);
		level_select_screen_2 = level_select_screen;
	}
	else
		level_select_screen_2 = GameObjectLastObject;
	first_level_2 = first_level;
	last_level_2 = last_level;
	LevelSelectFirstEntry = first_level_2;
	LevelSelectLastEntry = last_level_2;
	if ((int32_t)first_level_2 < 0 || (int32_t)last_level_2 > 4)
	{
		if (LevelSelectScreen_chapter(level_select_screen_2) < (int32_t)first_level_2)
			LevelSelectScreen_chapter(level_select_screen_2) = first_level_2;
		if ((int32_t)last_level_2 < LevelSelectScreen_chapter(level_select_screen_2))
			LevelSelectScreen_chapter(level_select_screen_2) = last_level_2;
		*p_eax = level_select_screen_2;
		LevelSelectScreenShowLevel(level_select_screen_handle, ChapterLevelRange_first_level(LevelSelectChapterRanges((uint32_t)LevelSelectScreen_chapter(level_select_screen_2))), p_eax, p_ebp);
		return;
	}
	level_2 = LevelFindFirstOpenUnfinished();
	level_3 = level_2;
	level_2 = LevelGet(level_3);
	if (level_2 == 0u)
		chapter = 0xFFFFFFFFu;
	else
		chapter = Level_chapter(level_2);
	LevelSelectScreen_chapter(level_select_screen_2) = chapter;
	if ((int32_t)chapter > 4)
		LevelSelectScreen_chapter(level_select_screen_2) = 0;
	*p_eax = level_select_screen_2;
	LevelSelectScreenShowLevel(level_select_screen_handle, level_3, p_eax, p_ebp);
}

/* Copies the three components of bounds_min and bounds_max into LevelBoundsMin_VA and LevelBoundsMax_VA. */
uint32_t LevelBoundsSet(uint32_t bounds_min, uint32_t bounds_max)
{
	uint32_t vector3 = 0, z = 0;

	vector3 = bounds_min;
	LevelBoundsMin(0) = Vector3_x(vector3);
	LevelBoundsMin(1) = Vector3_y(vector3);
	LevelBoundsMin(2) = Vector3_z(vector3);
	vector3 = bounds_max;
	LevelBoundsMax(0) = Vector3_x(vector3);
	LevelBoundsMax(1) = Vector3_y(vector3);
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
	double gravity = 0;

	gravity = (double)LevelGravity;
	return gravity;
}

typedef volatile struct
{
	float vector3_x;
	float vector3_y;
	union { uint32_t u; float f; } vector3_z;
	float bounds_out_min_x;
	float bounds_out_min_y;
	float bounds_out_min_z;
	float bounds_out_max_x;
	float bounds_out_max_y;
	float bounds_out_max_z;
} LevelClampObjectToBounds_Locals;

/* Checks an object's predicted position and current position against the box returned by LevelGetBounds
   and, when the object lies outside it, moves it back in by calling VectorScaleAdd with a direction
   scaled by the 0.033 constant. */
uint32_t LevelClampObjectToBounds(uint32_t entity, uint32_t velocity, uint32_t next_position)
{
	LevelClampObjectToBounds_Locals *local = NULL;
	uint32_t eax = 0, ebx = 0, entity_2 = 0, entity_position = 0, entity_position_2 = 0, frame = 0, next_position_vector = 0, radius = 0, result = 0, vector3 = 0, vector3_2 = 0, vector3_3 = 0, velocity_vector = 0;
	float stack = 0;
	float y = 0, y_2 = 0, z = 0;
	double f0 = 0, f1 = 0, x = 0, y_3 = 0, z_2 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0, t9 = 0;

	g_esp = g_esp - 0x24u;
	frame = g_esp;
	local = (LevelClampObjectToBounds_Locals *)XBOX_PTR(frame);
	entity_2 = entity;
	if (entity_2 != 0u || Entity_spec(entity_2) != 0u)
	{
		vector3_2 = velocity;
		y = Vector3_y(vector3_2);
		z = Vector3_z(vector3_2);
		entity_position_2 = entity_2 + 8u;
		local->vector3_x = Vector3_x(vector3_2);
		local->vector3_y = y;
		local->vector3_z.f = z;
		velocity_vector = velocity;
		entity_position = entity_position_2;
		next_position_vector = next_position;
		t1 = x87_round(x87_round((double)Vector3_x(velocity_vector) * x87_float(0x3D072B02u)) + (double)Vector3_x(entity_position));
		t2 = x87_round(x87_round((double)Vector3_y(velocity_vector) * x87_float(0x3D072B02u)) + (double)Vector3_y(entity_position));
		Vector3_z(next_position_vector) = (float)x87_round(x87_round((double)Vector3_z(velocity_vector) * x87_float(0x3D072B02u)) + (double)Vector3_z(entity_position));
		Vector3_x(next_position_vector) = (float)t1;
		Vector3_y(next_position_vector) = (float)t2;
		LevelGetBounds(LevelInPlay, frame + 0xCu);
		radius = EntitySpec_radius(Entity_spec(entity_2));
		f0 = x87_round(FLOAT_AT(radius) + 0.0001f);
		local->bounds_out_min_x = (float)x87_round((double)local->bounds_out_min_x + f0);
		local->bounds_out_min_y = (float)x87_round((double)local->bounds_out_min_y + f0);
		local->bounds_out_min_z = (float)x87_round((double)local->bounds_out_min_z + f0);
		local->bounds_out_max_x = (float)x87_round((double)local->bounds_out_max_x - f0);
		local->bounds_out_max_y = (float)x87_round((double)local->bounds_out_max_y - f0);
		local->bounds_out_max_z = (float)x87_round((double)local->bounds_out_max_z - f0);
		x = (double)Vector3_x(entity_position_2);
		t3 = (double)local->bounds_out_min_x;
		result = (radius & ~0xFFFFu) | (uint16_t)x87_status(x, t3, 0u);
		if (x < t3)
		{
			g_esp = g_esp + 0x24u;
			return result;
		}
		y_3 = (double)Vector3_y(Entity_position_VA(entity_2));
		t4 = (double)local->bounds_out_min_y;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(y_3, t4, 0u);
		if (y_3 < t4)
		{
			g_esp = g_esp + 0x24u;
			return result;
		}
		z_2 = (double)Vector3_z(Entity_position_VA(entity_2));
		t5 = (double)local->bounds_out_min_z;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(z_2, t5, 0u);
		if (z_2 < t5)
		{
			g_esp = g_esp + 0x24u;
			return result;
		}
		x = (double)Vector3_x(entity_position_2);
		t6 = (double)local->bounds_out_max_x;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(x, t6, 0u);
		if (x > t6)
		{
			g_esp = g_esp + 0x24u;
			return result;
		}
		y_3 = (double)Vector3_y(Entity_position_VA(entity_2));
		t7 = (double)local->bounds_out_max_y;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(y_3, t7, 0u);
		if (y_3 > t7)
		{
			g_esp = g_esp + 0x24u;
			return result;
		}
		z_2 = (double)Vector3_z(Entity_position_VA(entity_2));
		t8 = (double)local->bounds_out_max_z;
		result = (result & ~0xFFFFu) | (uint16_t)x87_status(z_2, t8, 0u);
		if (z_2 > t8)
		{
			g_esp = g_esp + 0x24u;
			return result;
		}
		vector3 = next_position;
		for (;;)
		{
			if (!((double)Vector3_x(vector3) < (double)local->bounds_out_min_x))
			{
				if (!((double)Vector3_y(vector3) < (double)local->bounds_out_min_y))
				{
					if (!((double)Vector3_z(vector3) < (double)local->bounds_out_min_z))
					{
						if (!((double)Vector3_x(vector3) > (double)local->bounds_out_max_x))
						{
							if (!((double)Vector3_y(vector3) > (double)local->bounds_out_max_y))
							{
								if (!((double)Vector3_z(vector3) > (double)local->bounds_out_max_z))
									break;
								f0 = x87_round((double)Vector3_z(vector3) - (double)local->bounds_out_max_z);
								f1 = x87_float(local->vector3_z.u);
							}
							else
							{
								f0 = x87_round((double)Vector3_y(vector3) - (double)local->bounds_out_max_y);
								f1 = (double)local->vector3_y;
							}
						}
						else
						{
							f0 = x87_round((double)Vector3_x(vector3) - (double)local->bounds_out_max_x);
							f1 = (double)local->vector3_x;
						}
					}
					else
					{
						f0 = x87_round((double)Vector3_z(vector3) - (double)local->bounds_out_min_z);
						f1 = x87_float(local->vector3_z.u);
					}
				}
				else
				{
					f0 = x87_round((double)Vector3_y(vector3) - (double)local->bounds_out_min_y);
					f1 = (double)local->vector3_y;
				}
			}
			else
			{
				f0 = x87_round((double)Vector3_x(vector3) - (double)local->bounds_out_min_x);
				f1 = (double)local->vector3_x;
			}
			stack = (float)x87_round(1.0 - x87_round(f0 / x87_round(f1 * 0.033f)));
			ebx = frame;
			eax = frame;
			f1 = x87_round(FLOAT_AT(ebx + 4u) * stack);
			t9 = x87_round(FLOAT_AT(ebx + 8u) * stack);
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * stack);
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t9;
			VectorScaleAdd(vector3, entity_position_2, frame, 0x3D072B02u);
		}
		y_2 = local->vector3_y;
		result = local->vector3_z.u;
		Vector3_x(vector3_2) = local->vector3_x;
		Vector3_y(vector3_2) = y_2;
		Vector3_z_BITS(vector3_2) = result;
		g_esp = g_esp + 0x24u;
		return result;
	}
	vector3_3 = next_position;
	Vector3_x(vector3_3) = 0.0f;
	Vector3_y(vector3_3) = 0.0f;
	Vector3_z(vector3_3) = 0.0f;
	g_esp = g_esp + 0x24u;
	return vector3_3;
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelAIInitialize();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = LevelBuildFilePath(ARG32(0));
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
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	LevelChapterNotStarted(ARG32(0), &eax_out, &edi_out);
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void ChapterAlwaysHasUnfinishedLevel_entry(void)
{
	g_eax = ChapterAlwaysHasUnfinishedLevel(ARG32(0));
	g_esp += 4u;
}

void LevelPlayMovie_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi;
	uint32_t eax_out = g_eax;
	uint32_t edi_out = g_edi;
	LevelPlayMovie(ARG32(0), &eax_out, &edi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_eax = eax_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void LevelPlayEndMovie_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelPlayEndMovie(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	LevelReleaseObjectTypes(g_eax);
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
	LevelReleaseMusicAndObjects();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void LevelMusicPause_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelMusicPause();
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
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = LevelMusicPlayAction(g_eax, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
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
	g_eax = LevelShutdown();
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
	LevelSelectDestroy(g_eax, ARG32(1));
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
	LevelRangeSet(ARG32(0), ARG32(1), ARG32(2), &eax_out, &ebp_out);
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
