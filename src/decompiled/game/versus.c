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
void VersusCheckMatchEnd(uint32_t *p_eax, uint32_t *p_ecx)
{
	uint32_t ecx = *p_ecx;
	uint32_t eax = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, object_handle = 0, player = 0, player_handle = 0, player_handle_2 = 0, stat_index = 0;
	uint32_t saved_eax = 0;

	if (PlayerCount >= 2)
	{
		stat_index = 0x41u;
		eax = StatsGetValue(stat_index);
		if ((int32_t)eax < VersusKillLimit)
		{
			stat_index = 0x42u;
			eax = StatsGetValue(stat_index);
			ecx = VersusKillLimit;
			if ((int32_t)eax < (int32_t)ecx)
			{
				eax = 0u;
				*p_eax = eax;
				*p_ecx = ecx;
				return;
			}
			player_handle_2 = Players(1);
			VersusWinner = 1u;
			if (player_handle_2 == 0u)
				eax = 0u;
			else if (player_handle_2 != GameObjectLastHandle)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &player, &ecx, &ignored);
				eax = Player_entity_handle(player);
			}
			else
				eax = Player_entity_handle(GameObjectLastObject);
			saved_eax = eax;
			if ((eax & 0x3F800u) != 0xC000u)
			{
				entity_handle = saved_eax;
				ecx = VeritechAskVictory(ecx, entity_handle);
			}
			else
			{
				object_handle = saved_eax;
				ecx = FemalePowerArmorAskVictory(ecx, object_handle);
			}
		}
		else
		{
			player_handle_2 = Players(0);
			VersusWinner = 0u;
			if (player_handle_2 == 0u)
				eax = 0u;
			else if (player_handle_2 != GameObjectLastHandle)
			{
				player_handle = player_handle_2;
				GameObjectFromHandle(player_handle, &player, &ignored_2, &ignored);
				eax = Player_entity_handle(player);
			}
			else
				eax = Player_entity_handle(GameObjectLastObject);
			ecx = eax & 0x3F800u;
			saved_eax = eax;
			if (ecx != 0xC000u)
			{
				entity_handle = saved_eax;
				ecx = VeritechAskVictory(ecx, entity_handle);
				HUDVisible = 0u;
				eax = 1u;
				*p_eax = eax;
				*p_ecx = ecx;
				return;
			}
			object_handle = saved_eax;
			ecx = FemalePowerArmorAskVictory(ecx, object_handle);
		}
		HUDVisible = 0u;
		eax = 1u;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	player_handle_2 = Players(0);
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ecx, &ignored);
	}
	else
		player = GameObjectLastObject;
	entity_handle = Player_entity_handle(player);
	ObjectHandleIsAlive(entity_handle, &eax, &ecx, &ignored);
	if (eax != 0u)
	{
		eax = 0u;
		*p_eax = eax;
		*p_ecx = ecx;
		return;
	}
	eax = 1u;
	*p_eax = eax;
	*p_ecx = ecx;
}

/* The second entry of VersusCheckMatchEnd, the one the compiler split off: with fewer than two players,
   the match is over (1) when the first player's entity no longer answers the check of
   ObjectHandleIsAlive. */
uint32_t VersusCheckMatchEndSinglePlayer(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, player_handle = 0;

	player_handle = Players(0);
	if (player_handle != GameObjectLastHandle)
	{
		g_esp = g_esp - 4u;
		MEM32(g_esp) = player_handle;
		handle = MEM32(g_esp);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		g_esp = g_esp + 4u;
	}
	else
		eax = GameObjectLastObject;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(eax + 0x44u);
	handle = MEM32(g_esp);
	ObjectHandleIsAlive(handle, &eax, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	if (eax != 0u)
	{
		eax = 0u;
		return eax;
	}
	eax = 1u;
	return eax;
}

/* The tail of VersusCheckMatchEnd's one-player branch, entered with the player's handle already in eax:
   the same end as VersusCheckMatchEndSinglePlayer. */
uint32_t VersusCheckMatchEndSinglePlayerFromHandle(uint32_t eax)
{
	uint32_t eax_2 = 0, handle = 0, ignored = 0, ignored_2 = 0;

	g_esp = g_esp - 4u;
	MEM32(g_esp) = eax;
	handle = MEM32(g_esp);
	GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = MEM32(eax_2 + 0x44u);
	handle = MEM32(g_esp);
	ObjectHandleIsAlive(handle, &eax_2, &ignored, &ignored_2);
	g_esp = g_esp + 4u;
	if (eax_2 != 0u)
	{
		eax_2 = 0u;
		return eax_2;
	}
	eax_2 = 1u;
	return eax_2;
}

/* Sets the fog of a two-player match when its Reduced Visibility option is on (VersusHighFogDistance
   above 0): a colour by LevelCurrent (levels 0x3B, 0x3D, 0x41, 0x43, 0x45), starting at 60 and ending at
   that distance (FogParametersSet); in other levels, the fog off. With one player, no level object or
   the option off it leaves the fog as it is. */
uint32_t VersusFogSet(void)
{
	uint32_t color = 0, eax = 0, ecx = 0, fog_end = 0, fog_start = 0, ignored = 0;
	uint32_t jump_target = 0;
	double f0 = 0, t1 = 0;

	eax = gcLevelObject;
	if (eax == 0u || PlayerCount < 2)
		return eax;
	vcObjectCacheResolve(&eax, &ignored);
	f0 = (double)VersusHighFogDistance;
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (!(f0 > t1))
		return eax;
	eax = LevelCurrent - 0x3Bu;
	if (eax > 0xAu)
	{
		LevelFogOn = 0u;
		return eax;
	}
	eax = MEM8(eax + 0x273A0u);
	jump_target = MEM32(eax * 4u + 0x27388u);
	switch (jump_target)
	{
	case 0x027325u:
		eax = 0xFFC8D1F2u;
		ecx = VersusHighFogDistance_BITS;
		color = eax;
		fog_end = ecx;
		fog_start = 0x42700000u;
		LevelFogColor = eax;
		LevelFogOn = 1u;
		LevelFogStart_BITS = 0x42700000u;
		LevelFogEnd_BITS = ecx;
		eax = FogParametersSet(fog_start, fog_end, color);
		return eax;
	case 0x027361u:
		eax = 0xFF625762u;
		ecx = VersusHighFogDistance_BITS;
		color = eax;
		fog_end = ecx;
		fog_start = 0x42700000u;
		LevelFogColor = eax;
		LevelFogOn = 1u;
		LevelFogStart_BITS = 0x42700000u;
		LevelFogEnd_BITS = ecx;
		eax = FogParametersSet(fog_start, fog_end, color);
		return eax;
	case 0x027368u:
		eax = 0xFF3A254Bu;
		ecx = VersusHighFogDistance_BITS;
		color = eax;
		fog_end = ecx;
		fog_start = 0x42700000u;
		LevelFogColor = eax;
		LevelFogOn = 1u;
		LevelFogStart_BITS = 0x42700000u;
		LevelFogEnd_BITS = ecx;
		eax = FogParametersSet(fog_start, fog_end, color);
		return eax;
	case 0x02736Fu:
		eax = 0xFFDC7927u;
		ecx = VersusHighFogDistance_BITS;
		color = eax;
		fog_end = ecx;
		fog_start = 0x42700000u;
		LevelFogColor = eax;
		LevelFogOn = 1u;
		LevelFogStart_BITS = 0x42700000u;
		LevelFogEnd_BITS = ecx;
		eax = FogParametersSet(fog_start, fog_end, color);
		return eax;
	case 0x027376u:
		eax = 0xFF8C1808u;
		ecx = VersusHighFogDistance_BITS;
		color = eax;
		fog_end = ecx;
		fog_start = 0x42700000u;
		LevelFogColor = eax;
		LevelFogOn = 1u;
		LevelFogStart_BITS = 0x42700000u;
		LevelFogEnd_BITS = ecx;
		eax = FogParametersSet(fog_start, fog_end, color);
		return eax;
	case 0x02737Du:
		LevelFogOn = 0u;
		return eax;
	}
	unreachable();
}

/* Zeroes both players' counts of shots and missiles fired and hit (PlayerShotsFired, PlayerShotsHit,
   PlayerMissilesFired, PlayerMissilesHit) and sets VersusSurprisePlayer to none, as every session
   starts. */
uint32_t PlayerShotStatsReset(void)
{
	uint32_t eax = 0;

	eax = 0u;
	PlayerShotsFired(0) = 0u;
	PlayerShotsFired(1) = 0u;
	PlayerShotsHit(0) = 0u;
	PlayerShotsHit(1) = 0u;
	PlayerMissilesFired(0) = 0u;
	PlayerMissilesFired(1) = 0u;
	PlayerMissilesHit(0) = 0u;
	PlayerMissilesHit(1) = 0u;
	VersusSurprisePlayer = 0xFFFFFFFFu;
	return eax;
}

/* Copies the versus score pairs 0x1E6834/0x1E6838, 0x1E682C/0x1E6830, 0x1E6824/0x1E6828 and
   0x1E681C/0x1E6820 into the four caller-provided pairs and returns the comparison of
   StatsGetValue(0x42) with StatsGetValue(0x41), reversed when 0x1E6818 is 1. */
uint32_t VersusResultGetScores(uint32_t shots_fired, uint32_t shots_hit, uint32_t missiles_fired, uint32_t missiles_hit)
{
	uint32_t negative = 0, overflow = 0;
	uint32_t eax = 0, esi = 0, missiles_fired_2 = 0, missiles_hit_2 = 0, shots_fired_2 = 0, shots_hit_2 = 0, stat_index = 0;

	shots_fired_2 = shots_fired;
	if (shots_fired_2 != 0u)
	{
		MEM32(shots_fired_2) = PlayerShotsFired(0);
		MEM32(shots_fired_2 + 4u) = PlayerShotsFired(1);
	}
	shots_hit_2 = shots_hit;
	if (shots_hit_2 != 0u)
	{
		MEM32(shots_hit_2) = PlayerShotsHit(0);
		MEM32(shots_hit_2 + 4u) = PlayerShotsHit(1);
	}
	missiles_fired_2 = missiles_fired;
	if (missiles_fired_2 != 0u)
	{
		MEM32(missiles_fired_2) = PlayerMissilesFired(0);
		MEM32(missiles_fired_2 + 4u) = PlayerMissilesFired(1);
	}
	missiles_hit_2 = missiles_hit;
	if (missiles_hit_2 != 0u)
	{
		MEM32(missiles_hit_2) = PlayerMissilesHit(0);
		MEM32(missiles_hit_2 + 4u) = PlayerMissilesHit(1);
	}
	eax = VersusSurprisePlayer;
	if (eax != 0u)
	{
		if (eax != 1u)
		{
			eax = 0u;
			return eax;
		}
		stat_index = 0x42u;
		eax = StatsGetValue(stat_index);
		stat_index = 0x41u;
		esi = eax;
		eax = StatsGetValue(stat_index);
		overflow = x86_overflow_sub32(eax, esi, 0u);
		negative = (eax - esi) >> 31;
		eax = negative ^ overflow;
		return eax;
	}
	stat_index = 0x42u;
	eax = StatsGetValue(stat_index);
	stat_index = 0x41u;
	esi = eax;
	eax = StatsGetValue(stat_index);
	overflow = x86_overflow_sub32(esi, eax, 0u);
	negative = (esi - eax) >> 31;
	eax = negative ^ overflow;
	return eax;
}

/* Not a function: the return of VersusResultGetScores, which the disassembler cut off as a function of
   its own: a lone ret. Nothing calls it. */
uint32_t VersusResultGetScoresReturn(uint32_t eax)
{
	return eax;
}

/* Sets VersusSurprisePlayer to the player (0 or 1) whose first kill came when the other was one kill
   from the limit; EntityTakeDamage calls it, and VersusResultGetScores later says whether that player
   won (the SURPRISE VICTORY of the mission complete screen). */
void VersusSurprisePlayerSet(uint32_t player)
{
	VersusSurprisePlayer = player;
}

/* Draws a numeric player stat into the element's rect: picks string id 0x41 or 0x42 for StatsAllocSlot
   (0x41 when the element's handle at +0x28 is Players(0)), converts the value at +8 with crt_itoa, sizes
   it with vcTextSetSize(32.0) and draws it black-shadowed via vcRectCopy/vcRectOffset/vcTextDrawInRect
   (probably the player's score text). */
void VersusKillsDraw(uint32_t element_object)
{
	uint32_t across = 0, buffer = 0, color = 0, count = 0, down = 0, flags = 0, from = 0, ignored = 0, ignored_2 = 0, indent_bits = 0, player_handle = 0, radix = 0, rect = 0, size = 0, stat_entry = 0, stat_index = 0, text = 0, to = 0, versus_kills_element = 0;
	uint32_t stack = 0, stack_28 = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	versus_kills_element = element_object;
	player_handle = VersusKillsElement_player_handle(versus_kills_element);
	g_esp = g_esp - 0x1Cu;
	MEM32(g_esp + 2u) = 0u;
	MEM32(g_esp + 6u) = 0u;
	t1 = Players(0);
	MEM16(g_esp) = 0x30u;
	if (player_handle != t1)
		stack_28 = 0x42u;
	else
		stack_28 = 0x41u;
	stat_index = stack_28;
	stat_entry = StatsAllocSlot(stat_index);
	radix = 0xAu;
	buffer = g_esp;
	count = StatEntry_count(stat_entry);
	x86_call(crt_itoa, 0x000E80B0u, 3, count, buffer, radix);
	x86_call(vcTextGetSize_entry, 0x000E80B5u, 0);
	f0 = x87_pop();
	stack = float_to_bits((float)f0);
	size = 0x41800000u;
	stat_entry = x86_call(vcTextSetSize_entry, 0x000E80C3u, 1, size);
	x87_pop();
	from = versus_kills_element + 4u;
	to = g_esp + 0xCu;
	x86_call(vcRectCopy_entry, 0x000E80D3u, 2, to, from);
	ignored = g_eax;
	ignored_2 = g_edx;
	down = 2u;
	across = 0u;
	rect = g_esp + 0xCu;
	ignored = x86_call(vcRectOffset_entry, 0x000E80E1u, 3, rect, across, down);
	down = 2u;
	across = 2u;
	rect = g_esp + 0xCu;
	ignored = x86_call(vcRectOffset_entry, 0x000E80EFu, 3, rect, across, down);
	indent_bits = 0u;
	flags = 3u;
	text = g_esp;
	color = 0xFF000000u;
	rect = g_esp + 0xCu;
	ignored = x86_call(vcTextDrawInRect_entry, 0x000E8107u, 5, rect, color, text, flags, indent_bits);
	down = 0xFFFFFFFEu;
	across = 0xFFFFFFFEu;
	rect = g_esp + 0xCu;
	ignored = x86_call(vcRectOffset_entry, 0x000E8118u, 3, rect, across, down);
	indent_bits = 0u;
	flags = 3u;
	text = g_esp;
	color = 0xFFFF0000u;
	rect = g_esp + 0xCu;
	ignored = x86_call(vcTextDrawInRect_entry, 0x000E8130u, 5, rect, color, text, flags, indent_bits);
	size = stack;
	ignored = x86_call(vcTextSetSize_entry, 0x000E813Au, 1, size);
	x87_pop();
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
