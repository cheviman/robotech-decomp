/**
 *    Name:        game/versus.c
 *    Description: the versus mode: its rounds, its kills and its end
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* In a two-player game compares each player's kill count from StatsGetValue against VersusKillLimit,
   sets VersusWinner to the player who reached the limit and clears the flag at 0x1B09B0, returning 1
   when the match is decided and 0 while both players are below the limit; with fewer than two players it
   returns 1 when ObjectHandleIsAlive on player 0's field at 0x44 returns 0. */
void VersusCheckMatchEnd(uint32_t *p_match_over, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t alive = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, player_handle = 0, stat_value = 0;
	uint32_t entity_handle_3 = 0;

	if (PlayerCount >= 2)
	{
		stat_value = StatsGetValue(0x41u);
		if ((int32_t)stat_value < VersusKillLimit)
		{
			stat_value = StatsGetValue(0x42u);
			ecx = VersusKillLimit;
			if ((int32_t)stat_value < (int32_t)ecx)
			{
				*p_match_over = 0u;
				*p_ecx = ecx;
				return;
			}
			player_handle = Players(1);
			VersusWinner = 1u;
			if (player_handle == 0u)
				entity_handle = 0u;
			else if (player_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(player_handle, p_match_over, &ecx, &ignored);
				entity_handle = Player_entity_handle(*p_match_over);
			}
			else
				entity_handle = Player_entity_handle(GameObjectLastObject);
			entity_handle_3 = entity_handle;
			if ((entity_handle & 0x3F800u) != 0xC000u)
				ecx = VeritechAskVictory(ecx, entity_handle_3);
			else
				ecx = FemalePowerArmorAskVictory(ecx, entity_handle_3);
		}
		else
		{
			player_handle = Players(0);
			VersusWinner = 0u;
			if (player_handle == 0u)
				entity_handle = 0u;
			else if (player_handle != GameObjectLastHandle)
			{
				GameObjectFromHandle(player_handle, p_match_over, &ignored_2, &ignored);
				entity_handle = Player_entity_handle(*p_match_over);
			}
			else
				entity_handle = Player_entity_handle(GameObjectLastObject);
			ecx = entity_handle & 0x3F800u;
			entity_handle_3 = entity_handle;
			if (ecx != 0xC000u)
			{
				ecx = VeritechAskVictory(ecx, entity_handle_3);
				HUDVisible = 0u;
				*p_match_over = 1u;
				*p_ecx = ecx;
				return;
			}
			ecx = FemalePowerArmorAskVictory(ecx, entity_handle_3);
		}
		HUDVisible = 0u;
		*p_match_over = 1u;
		*p_ecx = ecx;
		return;
	}
	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
		GameObjectFromHandle(player_handle, p_match_over, &ecx, &ignored);
	else
		*p_match_over = GameObjectLastObject;
	ObjectHandleIsAlive(Player_entity_handle(*p_match_over), &alive, &ecx, &ignored);
	if (alive != 0u)
	{
		*p_match_over = 0u;
		*p_ecx = ecx;
		return;
	}
	*p_match_over = 1u;
	*p_ecx = ecx;
}

/* The second entry of VersusCheckMatchEnd, the one the compiler split off: with fewer than two players,
   the match is over (1) when the first player's entity no longer answers the check of
   ObjectHandleIsAlive. */
uint32_t VersusCheckMatchEndSinglePlayer(void)
{
	uint32_t alive = 0, ignored = 0, ignored_2 = 0, player = 0, player_handle = 0;

	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player_handle;
		GameObjectFromHandle(MEM32(g_esp), &player, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		player = GameObjectLastObject;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(player + 0x44u);
	ObjectHandleIsAlive(MEM32(g_esp), &alive, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	if (alive != 0u)
	{
		player = 0u;
		return player;
	}
	player = 1u;
	return player;
}

/* The tail of VersusCheckMatchEnd's one-player branch, entered with the player's handle already in eax:
   the same end as VersusCheckMatchEndSinglePlayer. */
uint32_t VersusCheckMatchEndSinglePlayerFromHandle(uint32_t player_handle)
{
	uint32_t alive = 0, ignored = 0, ignored_2 = 0, player = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = player_handle;
	GameObjectFromHandle(MEM32(g_esp), &player, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(player + 0x44u);
	ObjectHandleIsAlive(MEM32(g_esp), &alive, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	if (alive != 0u)
	{
		player = 0u;
		return player;
	}
	player = 1u;
	return player;
}

/* Sets the fog of a two-player match when its Reduced Visibility option is on (VersusHighFogDistance
   above 0): a colour by LevelCurrent (levels 0x3B, 0x3D, 0x41, 0x43, 0x45), starting at 60 and ending at
   that distance (FogParametersSet); in other levels, the fog off. With one player, no level object or
   the option off it leaves the fog as it is. */
uint32_t VersusFogSet(void)
{
	uint32_t fog_colour = 0, ignored = 0, level_fog_end = 0, result = 0;
	uint32_t jump_target = 0;
	double f0 = 0, t1 = 0;

	result = gcLevelObject;
	if (result == 0u || PlayerCount < 2)
		return result;
	vcObjectCacheResolve(&result, &ignored);
	f0 = (double)VersusHighFogDistance;
	t1 = 0.0f;
	result = (result & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 > t1))
		return result;
	result = LevelCurrent - 0x3Bu;
	if (result > 0xAu)
	{
		LevelFogOn = 0u;
		return result;
	}
	result = MEM8(result + 0x273A0u);
	jump_target = MEM32(result * 4u + 0x27388u);
	switch (jump_target)
	{
	case 0x027325u:
		fog_colour = 0xFFC8D1F2u;
		level_fog_end = VersusHighFogDistance_BITS;
		LevelFogColor = fog_colour;
		LevelFogOn = 1u;
		LevelFogStart = 6e+01;
		LevelFogEnd_BITS = level_fog_end;
		result = FogParametersSet(0x42700000u, level_fog_end, fog_colour);
		return result;
	case 0x027361u:
		fog_colour = 0xFF625762u;
		level_fog_end = VersusHighFogDistance_BITS;
		LevelFogColor = fog_colour;
		LevelFogOn = 1u;
		LevelFogStart = 6e+01;
		LevelFogEnd_BITS = level_fog_end;
		result = FogParametersSet(0x42700000u, level_fog_end, fog_colour);
		return result;
	case 0x027368u:
		fog_colour = 0xFF3A254Bu;
		level_fog_end = VersusHighFogDistance_BITS;
		LevelFogColor = fog_colour;
		LevelFogOn = 1u;
		LevelFogStart = 6e+01;
		LevelFogEnd_BITS = level_fog_end;
		result = FogParametersSet(0x42700000u, level_fog_end, fog_colour);
		return result;
	case 0x02736Fu:
		fog_colour = 0xFFDC7927u;
		level_fog_end = VersusHighFogDistance_BITS;
		LevelFogColor = fog_colour;
		LevelFogOn = 1u;
		LevelFogStart = 6e+01;
		LevelFogEnd_BITS = level_fog_end;
		result = FogParametersSet(0x42700000u, level_fog_end, fog_colour);
		return result;
	case 0x027376u:
		fog_colour = 0xFF8C1808u;
		level_fog_end = VersusHighFogDistance_BITS;
		LevelFogColor = fog_colour;
		LevelFogOn = 1u;
		LevelFogStart = 6e+01;
		LevelFogEnd_BITS = level_fog_end;
		result = FogParametersSet(0x42700000u, level_fog_end, fog_colour);
		return result;
	case 0x02737Du:
		LevelFogOn = 0u;
		return result;
	}
	unreachable();
}

/* Zeroes both players' counts of shots and missiles fired and hit (PlayerShotsFired, PlayerShotsHit,
   PlayerMissilesFired, PlayerMissilesHit) and sets VersusSurprisePlayer to none, as every session
   starts. */
uint32_t PlayerShotStatsReset(void)
{
	PlayerShotsFired(0) = 0u;
	PlayerShotsFired(1) = 0u;
	PlayerShotsHit(0) = 0u;
	PlayerShotsHit(1) = 0u;
	PlayerMissilesFired(0) = 0u;
	PlayerMissilesFired(1) = 0u;
	PlayerMissilesHit(0) = 0u;
	PlayerMissilesHit(1) = 0u;
	VersusSurprisePlayer = 0xFFFFFFFFu;
	return 0u;
}

/* Copies the versus score pairs 0x1E6834/0x1E6838, 0x1E682C/0x1E6830, 0x1E6824/0x1E6828 and
   0x1E681C/0x1E6820 into the four caller-provided pairs and returns the comparison of
   StatsGetValue(0x42) with StatsGetValue(0x41), reversed when 0x1E6818 is 1. */
uint32_t VersusResultGetScores(uint32_t shots_fired, uint32_t shots_hit, uint32_t missiles_fired, uint32_t missiles_hit)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t player_counts = 0, stat_value = 0, stat_value_2 = 0, surprise_player = 0;

	player_counts = shots_fired;
	if (player_counts != 0u)
	{
		PlayerCounts_by_player(player_counts)[0] = PlayerShotsFired(0);
		PlayerCounts_by_player(player_counts)[1] = PlayerShotsFired(1);
	}
	player_counts = shots_hit;
	if (player_counts != 0u)
	{
		PlayerCounts_by_player(player_counts)[0] = PlayerShotsHit(0);
		PlayerCounts_by_player(player_counts)[1] = PlayerShotsHit(1);
	}
	player_counts = missiles_fired;
	if (player_counts != 0u)
	{
		PlayerCounts_by_player(player_counts)[0] = PlayerMissilesFired(0);
		PlayerCounts_by_player(player_counts)[1] = PlayerMissilesFired(1);
	}
	player_counts = missiles_hit;
	if (player_counts != 0u)
	{
		PlayerCounts_by_player(player_counts)[0] = PlayerMissilesHit(0);
		PlayerCounts_by_player(player_counts)[1] = PlayerMissilesHit(1);
	}
	surprise_player = VersusSurprisePlayer;
	if (surprise_player != 0u)
	{
		if (surprise_player != 1u)
		{
			surprise_player = 0u;
			return surprise_player;
		}
		stat_value = StatsGetValue(0x42u);
		stat_value_2 = stat_value;
		stat_value = StatsGetValue(0x41u);
		overflow = x86_overflow_sub32(stat_value, stat_value_2, 0u);
		negative = (stat_value - stat_value_2) >> 31;
		surprise_player = negative ^ overflow;
		return surprise_player;
	}
	stat_value = StatsGetValue(0x42u);
	stat_value_2 = stat_value;
	stat_value = StatsGetValue(0x41u);
	overflow = x86_overflow_sub32(stat_value_2, stat_value, 0u);
	negative = (stat_value_2 - stat_value) >> 31;
	surprise_player = negative ^ overflow;
	return surprise_player;
}

/* Not a function: the return of VersusResultGetScores, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
uint32_t VersusResultGetScoresReturn(uint32_t result)
{
	return result;
}

/* Sets VersusSurprisePlayer to the player (0 or 1) whose first kill came when the other was one kill
   from the limit; EntityTakeDamage calls it, and VersusResultGetScores later says whether that player
   won (the SURPRISE VICTORY of the mission complete screen). */
void VersusSurprisePlayerSet(uint32_t player)
{
	VersusSurprisePlayer = player;
}

#pragma pack(push, 1)
typedef volatile struct
{
	uint16_t at_0;
	uint32_t at_2[2];
} VersusKillsDraw_Locals;
#pragma pack(pop)

/* Draws a numeric player stat into the element's rect: picks string id 0x41 or 0x42 for StatsAllocSlot
   (0x41 when the element's handle at +0x28 is Players(0)), converts the value at +8 with crt_itoa, sizes
   it with vcTextSetSize(32.0) and draws it black-shadowed via vcRectCopy/vcRectOffset/vcTextDrawInRect
   (probably the player's score text). */
void VersusKillsDraw(uint32_t element_object)
{
	VersusKillsDraw_Locals *local = NULL;
	uint32_t frame = 0, player_handle = 0, stat_entry = 0, versus_kills_element = 0;
	uint32_t stat_index = 0;
	float size = 0;
	uint32_t t1 = 0;
	double ignored64 = 0, text_size = 0;

	g_esp = g_esp - 0x1Cu;
	frame = g_esp;
	local = (VersusKillsDraw_Locals *)XBOX_PTR(frame);
	versus_kills_element = element_object;
	player_handle = VersusKillsElement_player_handle(versus_kills_element);
	local->at_2[0] = 0u;
	local->at_2[1] = 0u;
	t1 = Players(0);
	local->at_0 = 0x30u;
	if (player_handle != t1)
		stat_index = 0x42u;
	else
		stat_index = 0x41u;
	stat_entry = StatsAllocSlot(stat_index);
	x86_call(crt_itoa, 0x000E80B0u, 3, StatEntry_count(stat_entry), frame, 0xAu);
	text_size = vcTextGetSize();
	size = (float)text_size;
	ignored64 = vcTextSetSize(0x41800000u);
	vcRectCopy(frame + 0xCu, versus_kills_element + 4u);
	vcRectOffset(frame + 0xCu, 0u, 2u);
	vcRectOffset(frame + 0xCu, 2u, 2u);
	vcTextDrawInRect(frame + 0xCu, 0xFF000000u, frame, 3u, 0u);
	vcRectOffset(frame + 0xCu, 0xFFFFFFFEu, 0xFFFFFFFEu);
	vcTextDrawInRect(frame + 0xCu, 0xFFFF0000u, frame, 3u, 0u);
	ignored64 = vcTextSetSize(float_to_bits(size));
	g_esp = g_esp + 0x1Cu;
}

void VersusCheckMatchEnd_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ecx_out = g_ecx;
	VersusCheckMatchEnd(&eax_out, &ecx_out);
	g_eax = eax_out;
	g_ecx = ecx_out;
	g_esp += 4u;
}

void VersusCheckMatchEndSinglePlayer_entry(void)
{
	g_eax = VersusCheckMatchEndSinglePlayer();
	g_esp += 4u;
}

void VersusCheckMatchEndSinglePlayerFromHandle_entry(void)
{
	g_eax = VersusCheckMatchEndSinglePlayerFromHandle(g_eax);
	g_esp += 4u;
}

void VersusFogSet_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = VersusFogSet();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerShotStatsReset_entry(void)
{
	g_eax = PlayerShotStatsReset();
	g_esp += 4u;
}

void VersusResultGetScores_entry(void)
{
	g_eax = VersusResultGetScores(ARG32(0), ARG32(1), ARG32(2), ARG32(3));
	g_esp += 4u;
}

void VersusResultGetScoresReturn_entry(void)
{
	g_eax = VersusResultGetScoresReturn(g_eax);
	g_esp += 4u;
}

void VersusSurprisePlayerSet_entry(void)
{
	VersusSurprisePlayerSet(ARG32(0));
	g_esp += 4u;
}

void VersusKillsDraw_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	VersusKillsDraw(g_eax);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}
