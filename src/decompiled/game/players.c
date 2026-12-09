/**
 *    Name:        game/players.c
 *    Description: the game's players, by type
 *    Version:     0.1.0
 *    Created:     26-10-2026
 *    Modified:    26-10-2026
 *    Author:      Sebastian Toyos
 *
 *    Written by tools/decompile.py: edit the tool or symbols/symbols.txt, never this file.
 */
#include "decompiled.h"

/* Sets up and registers the family of the Player object type, with no players counted yet. */
void PlayerFamilyInit(void)
{
	uint32_t definition = 0, family = 0, ignored = 0, ignored_2 = 0;

	x86_rep_stos32(PlayerFamily_VA, 0u, 0x86u);
	family = PlayerFamily_VA;
	GameObjectFamily_name(PlayerFamily_VA) = PlayerText_VA;
	GameObjectFamily_startup(PlayerFamily_VA) = 0u;
	GameObjectFamily_shutdown(PlayerFamily_VA) = 0u;
	GameObjectFamily_version(PlayerFamily_VA) = 0u;
	GameObjectFamily_type_count(PlayerFamily_VA) = 1u;
	Player_Register(family);
	definition = PlayerFamily_VA;
	family = 1u;
	PlayerCount = 0u;
	GameObjectRegisterFamily(family, definition, &ignored, &ignored_2);
}

/* Gives a player its unit and pad port, and tells the unit that the player is now its controller. */
void PlayerSetUnitHandle(uint32_t player_handle, uint32_t entity_handle, uint32_t port)
{
	uint32_t arg5 = 0, data = 0, data_size = 0, ecx = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, player = 0, player_handle_2 = 0, receiver = 0;
	uint32_t saved_port = 0, saved_entity_handle = 0;

	saved_entity_handle = entity_handle;
	saved_port = port;
	esi = player_handle;
	if (esi != GameObjectLastHandle)
	{
		player_handle = esi;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	ecx = saved_entity_handle;
	data_size = 0u;
	data = 0u;
	receiver = ecx;
	player_handle_2 = esi;
	message_id = 0x3E8u;
	Player_entity_handle(player) = ecx;
	Player_pad(player) = saved_port;
	arg5 = 0u;
	GameObjectSendMessage(message_id, player_handle_2, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi);
}

/* Runs a player's read_pad function, which turns the pad into the unit's controls for this update. */
uint32_t PlayerReadPad(uint32_t player_handle)
{
	uint32_t eax = 0, ignored = 0, ignored_2 = 0, player = 0, player_handle_2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	eax = Player_read_pad(player);
	if (eax != 0u)
	{
		player_handle = player_handle_2;
		eax = x86_icall(eax, 0x000177D9u, 0x000177DBu, 1, player_handle);
	}
	return eax;
}

/* Draws a player's view. In split screen, while the view is the sniper view, it first hides the player's
   own unit model. */
void PlayerRenderView(uint32_t player_handle, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t clear = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, model = 0, player = 0, player_handle_2 = 0, set = 0, slot = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		edi = player;
	}
	else
		edi = GameObjectLastObject;
	entity_2 = 0u;
	if (PlayerCount <= 1 || (uint32_t)PlayerView_mode(Player_view_VA(edi)) != 3u)
	{
		edi += 0x50u;
		slot = edi;
		PlayerViewRender(edi, slot, p_eax, p_edx, p_ebx, p_ebp);
		if (entity_2 != 0u)
		{
			clear = 4u;
			set = 0u;
			handle = MEM32(entity_2 + 0x194u);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00017868u, 3, handle, set, clear);
			*p_eax = g_eax;
			ignored = g_ecx;
			*p_edx = g_edx;
		}
		return;
	}
	entity_handle = Player_entity_handle(edi);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	if (entity_2 == 0u)
	{
		edi += 0x50u;
		slot = edi;
		PlayerViewRender(edi, slot, p_eax, p_edx, p_ebx, p_ebp);
		if (entity_2 != 0u)
		{
			clear = 4u;
			set = 0u;
			handle = MEM32(entity_2 + 0x194u);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00017868u, 3, handle, set, clear);
			*p_eax = g_eax;
			ignored = g_ecx;
			*p_edx = g_edx;
		}
		return;
	}
	clear = 0u;
	set = 4u;
	model = Entity_model(entity_2);
	x86_call(vcSceneObjectChangeFlags_entry, 0x00017845u, 3, model, set, clear);
	ignored_3 = g_eax;
	ignored = g_ecx;
	ignored_2 = g_edx;
	edi += 0x50u;
	slot = edi;
	PlayerViewRender(edi, slot, p_eax, p_edx, p_ebx, p_ebp);
	if (entity_2 != 0u)
	{
		clear = 4u;
		set = 0u;
		handle = MEM32(entity_2 + 0x194u);
		x86_call(vcSceneObjectChangeFlags_entry, 0x00017868u, 3, handle, set, clear);
		*p_eax = g_eax;
		ignored = g_ecx;
		*p_edx = g_edx;
	}
}

/* Updates the camera of the view of the player with that handle. */
void PlayerCameraUpdateByHandle(uint32_t edi, uint32_t player_handle, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t ignored = 0, ignored_2 = 0, player = 0, player_handle_2 = 0, view = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		view = player + 0x50u;
		PlayerCameraUpdate(edi, view, p_eax, p_ebx, p_ebp);
		return;
	}
	view = GameObjectLastObject + 0x50u;
	PlayerCameraUpdate(edi, view, p_eax, p_ebx, p_ebp);
}

/* Loads a player from the level file: reads its record, creates the Player from it and counts it in
   PlayerCount. */
uint32_t PlayerCreateFromFile(uint32_t file, uint32_t object_type)
{
	uint32_t bytes = 0, data = 0, eax = 0, family = 0, file_2 = 0, ignored = 0, size = 0, to = 0, type = 0;
	uint32_t saved_object_type = 0;

	g_esp = g_esp - 0x48u;
	saved_object_type = object_type;
	file_2 = file;
	x86_rep_stos32(g_esp, 0u, 0x12u);
	bytes = 0x40u;
	to = g_esp + 4u;
	file = file_2;
	x86_call(vcFileReadBytes_entry, 0x00017A03u, 3, file, to, bytes);
	to = g_esp + 0x44u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00017A0Eu, 2, file, to);
	ignored = g_edx;
	to = g_esp;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x00017A19u, 2, file, to);
	ignored = g_edx;
	size = 0x48u;
	data = g_esp;
	type = saved_object_type;
	family = 1u;
	file = file_2;
	eax = GameObjectCreateInFile(file, family, type, data, size);
	if (eax != 0u)
	{
		PlayerCount = PlayerCount + 1u;
		g_esp = g_esp + 0x48u;
		return eax;
	}
	g_esp = g_esp + 0x48u;
	return eax;
}

/* Makes a player's unit at their stand-in node (the craft chosen in the menus or the level's, with its
   pack, paint, start speed and mode), gives it to the Player with the pad port, and sets up lock-on, the
   camera and the HUD. */
uint32_t PlayerSetupUnit(uint32_t player_index, uint32_t two_players)
{
	uint32_t zero = 0;
	uint32_t arg5 = 0, data = 0, data_size = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, enabled = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, esi = 0, family = 0, handle = 0, heading = 0, hud = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, matrix = 0, message_id = 0, mode = 0, mode_2 = 0, name = 0, node_handle = 0, pitch = 0, player = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, point = 0, port = 0, receiver = 0, roll = 0, skin = 0, start_data = 0, start_data_size = 0, type = 0, type_2 = 0, unit_type = 0, visible = 0;
	uint32_t stack_7C = 0, saved_esi = 0, stack = 0, saved_two_players = 0, stack_200000 = 0;
	uint32_t jump_target = 0, jump_target_2 = 0, jump_target_3 = 0;
	double f0 = 0, f0_2 = 0;

	g_esp = g_esp - 0x68u;
	stack_200000 = player_index;
	saved_two_players = two_players;
	ebx = stack_200000;
	eax = PlayerUnitObjects(ebx);
	ebp = 0u;
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x00017AFDu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		PlayerUnitObjects(ebx) = ebp;
	}
	index = ebx;
	eax = PlayerStandInEntityNodeFindNthPlayer(index);
	esi = eax;
	if (esi == ebp)
	{
		g_esp = g_esp + 0x68u;
		return eax;
	}
	node_handle = esi;
	PlayerStandInEntityNodeGetObject(node_handle, &eax, &ignored_2);
	mode = g_esp + 8u;
	unit_type = g_esp;
	player_handle_2 = eax;
	Players(ebx) = eax;
	PlayerGetStartingUnit(player_handle_2, unit_type, mode);
	eax = PlayerChosenEntityTypes(ebx);
	if (eax != 0xFFFFFFFFu)
		MEM32(g_esp) = eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		esi = eax;
	}
	else
		esi = GameObjectLastObject;
	x86_rep_stos32(g_esp + 0xCu, 0u, 0x17u);
	MEM32(g_esp + 0x40u) = 0u;
	MEM32(g_esp + 0x48u) = Players(ebx);
	eax = PlayerChosenPacks(ebx);
	stack_200000 = ebp;
	MEM32(g_esp + 0x54u) = eax;
	if (eax == 2u)
		MEM32(g_esp + 8u) = ebp;
	edi = esi + 0xB4u;
	roll = edi;
	ebp = esi + 0xB0u;
	pitch = ebp;
	heading = esi + 0xACu;
	matrix = esi + 0x88u;
	MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
	MEM32(g_esp + 0x18u) = MEM32(esi + 0xACu);
	MEM32(g_esp + 0x1Cu) = MEM32(ebp);
	MEM32(g_esp + 0x20u) = MEM32(edi);
	MEM32(g_esp + 0xCu) = MEM32(esi + 0x7Cu);
	MEM32(g_esp + 0x10u) = MEM32(esi + 0x80u);
	MEM32(g_esp + 0x14u) = MEM32(esi + 0x84u);
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	MEM32(g_esp + 0x2Cu) = 0u;
	MEM32(g_esp + 0x4Cu) = 0u;
	if (saved_two_players != 0u)
	{
		eax = MEM32(g_esp);
		if (eax <= 0x1Du)
		{
			jump_target = MEM32(MEM8(eax + 0x17E9Cu) * 4u + 0x17E84u);
			switch (jump_target)
			{
			case 0x017C32u:
				MEM32(g_esp) = 0x3Bu;
				break;
			case 0x017C3Cu:
				MEM32(g_esp) = 0x3Cu;
				break;
			case 0x017C46u:
				MEM32(g_esp) = 0x3Du;
				break;
			case 0x017C50u:
				MEM32(g_esp) = 0x3Eu;
				break;
			case 0x017C5Au:
				MEM32(g_esp) = 0x3Fu;
				break;
			case 0x017C62u:
				break;
			}
		}
	}
	eax = x86_call(vcDefault_ReturnOne_entry, 0x00017C67u, 0);
	if (eax != 0u)
	{
		eax = MEM32(g_esp);
		if (eax <= 0x3Fu)
		{
			jump_target_2 = MEM32(MEM8(eax + 0x17EECu) * 4u + 0x17EBCu);
			switch (jump_target_2)
			{
			case 0x017C82u:
				stack_7C = Vt1dText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017C89u:
				stack_7C = Vf1aText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017C90u:
				stack_7C = Vf1bText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017C97u:
				stack_7C = Vf1jText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017C9Eu:
				stack_7C = Vf1sText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CA5u:
				stack_7C = Mp1dText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CACu:
				stack_7C = Mp1aText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CB3u:
				stack_7C = Mp1bText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CBAu:
				stack_7C = Mp1jText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CC1u:
				stack_7C = Mp1sText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CC8u:
				stack_7C = PfpaText_VA;
				type = 0x1Cu;
				name = stack_7C;
				eax = x86_call(vcObjectGet_entry, 0x00017CD4u, 2, type, name);
				stack_200000 = eax;
				break;
			case 0x017CDBu:
				break;
			}
		}
	}
	zero = ebx == 0u;
	start_data_size = 0x5Cu;
	start_data = g_esp + 0xCu;
	type_2 = MEM32(g_esp);
	family = 2u;
	MEM32(g_esp + 0x58u) = 1u;
	MEM32(g_esp + 0x50u) = zero * 2u - 1u;
	GameObjectCreate(family, type_2, start_data, start_data_size, &eax, &ignored_2, &ignored_3);
	esi = eax;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored_2, &ignored_3);
		edi = eax;
	}
	else
		edi = GameObjectLastObject;
	player_handle_2 = Players(ebx);
	f0 = PlayerGetStartSpeed(player_handle_2);
	MEMF(edi + 0x260u) = (float)f0;
	point = edi + 8u;
	LevelTerrainGetHeight(point, &ignored, &ebx, &ebp, &esi, &f0);
	MEMF(g_esp + 4u) = (float)f0;
	if (f0 != -1.0)
	{
		eax = MEM32(edi);
		if (eax == 0u)
			f0_2 = 0.0f;
		else
			f0_2 = FLOAT_AT(MEM32(eax + 0x30u));
		if (x87_round(FLOAT_AT(edi + 0xCu) - f0_2) < FLOAT_AT(g_esp + 4u))
			MEMF(edi + 0xCu) = (float)x87_round(f0_2 + FLOAT_AT(g_esp + 4u));
	}
	eax = GameplayLevelIsOn();
	if (eax == 0u)
	{
		stack_7C = PlayerPorts(ebx);
		saved_esi = esi;
		stack = Players(ebx);
	}
	else
	{
		stack_7C = PlayerPorts(ebx) + 4u;
		saved_esi = esi;
		stack = Players(ebx);
	}
	player_handle_2 = stack;
	entity_handle_2 = saved_esi;
	port = stack_7C;
	PlayerSetUnitHandle(player_handle_2, entity_handle_2, port);
	eax = MEM32(g_esp + 8u);
	if ((int32_t)eax > 0)
	{
		mode_2 = eax;
		entity = esi;
		EntityRequestMode(entity, mode_2, &ignored, &esi);
	}
	ecx = PlayerChosenPaints(ebx);
	if (ecx != 0xFFFFFFFFu)
	{
		eax = ((int32_t)esi >> 11) & 0x7Fu;
		if (eax <= 0x3Fu)
		{
			jump_target_3 = MEM32(MEM8(eax + 0x17F34u) * 4u + 0x17F2Cu);
			switch (jump_target_3)
			{
			case 0x017DF5u:
				skin = ecx;
				entity_handle = esi;
				SkinTextApplyToHandle(entity_handle, skin);
				break;
			case 0x017DFFu:
				break;
			}
		}
	}
	enabled = 1u;
	entity_2 = edi;
	EntitySetLockOnEnabled(entity_2, enabled);
	data_size = 0u;
	data = 0u;
	receiver = esi;
	player_handle_3 = Players(ebx);
	message_id = 0x3EEu;
	arg5 = 0u;
	GameObjectSendMessage(message_id, player_handle_3, receiver, data, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
	TargetListBuild(&ignored, &edx);
	eax = stack_200000;
	if (eax != 0u)
		PlayerUnitObjects(ebx) = eax;
	mode_2 = 0u;
	player_handle_2 = Players(ebx);
	PlayerCameraCreate(edx, player_handle_2, mode_2);
	player_handle = Players(ebx);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored_2, &ignored_3);
	}
	else
		player = GameObjectLastObject;
	visible = 1u;
	hud = Player_hud(player);
	eax = HUDScreenSetEnemyTargetVisible(hud, visible);
	g_esp = g_esp + 0x68u;
	return eax;
}

/* Releases the objects PlayerSetupUnit took for the players' craft. */
uint32_t PlayerUnitObjectsRelease(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0;

	eax = PlayerUnitObjects(0);
	if (eax != 0u)
	{
		handle = eax;
		x86_call(vcObjectRelease_entry, 0x00017F8Fu, 1, handle);
		ignored = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		PlayerUnitObjects(0) = 0u;
	}
	eax = PlayerUnitObjects(1);
	if (eax != 0u)
	{
		handle = eax;
		g_eax = eax;
		x86_call(vcObjectRelease_entry, 0x00017FABu, 1, handle);
		eax = g_eax;
		ignored_2 = g_ecx;
		ignored_3 = g_edx;
		PlayerUnitObjects(1) = 0u;
	}
	return eax;
}

/* Stores whether the level leaves the player's controls on in PlayerControlsOn: GameSessionRun sets 1
   after clearing the controller items' disabled flags (ControllerItemsDisabledClear) and 0 after a level
   that disables all twelve. PlayerControlsOn's one reader, ChatterPlayRandomLine, plays an entity's
   chatter only while it is 1. */
void PlayerControlsOnSet(uint32_t disabled)
{
	PlayerControlsOn = disabled;
}

/* Not a function: the return of PlayerControlsOnSet, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
void PlayerControlsOnSetReturn(void)
{
}

/* Gives how far the chase camera swings for a target at that angle: nothing up to a start angle, rising
   and then falling again beyond it, with the angle's sign. */
double CameraSwingForAngle(uint32_t dead_zone, uint32_t ramp, uint32_t offset)
{
	uint32_t stack = 0, stack_1FFFF0 = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0;

	stack_1FFFF0 = offset;
	f0 = x87_float(ramp);
	stack = float_to_bits((float)x87_round(f0 + f0));
	f0 = 1.0;
	if (x87_float(stack_1FFFF0) < 0.0f)
	{
		f0 = -1.0;
		stack_1FFFF0 = float_to_bits((float)-x87_float(stack_1FFFF0));
	}
	if (!(x87_float(stack_1FFFF0) < x87_float(dead_zone)))
		f1 = x87_round(x87_float(stack_1FFFF0) - x87_float(dead_zone));
	else
		f1 = 0.0f;
	if (f1 < x87_float(ramp))
	{
		t1 = x87_round(x87_round(x87_float(dead_zone) + x87_float(ramp)) - 32.5);
		t2 = x87_round(t1 * x87_round(f1 / x87_float(ramp)));
		f0 = x87_round(f0 * t2);
		return f0;
	}
	if (f1 > x87_float(ramp) && f1 < x87_float(stack))
	{
		t3 = x87_round(x87_round(x87_round(x87_float(stack) - f1) / x87_float(ramp)) * x87_round(x87_round(x87_float(dead_zone) + x87_float(ramp)) - 32.5));
		f0 = x87_round(f0 * t3);
		return f0;
	}
	if (f1 >= x87_float(stack))
		f1 = 0.0f;
	t4 = f1;
	f0 = x87_round(f0 * t4);
	return f0;
}

/* Destroys what a player's view holds: its camera, radar, sniper screen and HUD. */
void PlayerViewDestroy(uint32_t edx, uint32_t view)
{
	uint32_t camera = 0, camera_2 = 0, eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player_view = 0, radar = 0, radar_element_handle = 0, sniper_screen_handle = 0, sniper_screen_handle_2 = 0;

	player_view = view;
	camera = PlayerView_camera(player_view);
	if (camera != 0u)
	{
		camera_2 = camera;
		CameraFree(camera_2, &ignored, &edx);
	}
	radar = PlayerView_radar(player_view);
	if (radar != 0u)
	{
		radar_element_handle = radar;
		GameObjectDestroy(radar_element_handle, &ignored, &ignored_2, &ignored_3);
		PlayerView_radar(player_view) = 0u;
	}
	sniper_screen_handle = PlayerView_sniper_screen_handle(player_view);
	if (sniper_screen_handle != 0u)
	{
		sniper_screen_handle_2 = sniper_screen_handle;
		GameObjectDestroy(sniper_screen_handle_2, &ignored, &ignored_2, &ignored_3);
		PlayerView_sniper_screen_handle(player_view) = 0u;
	}
	eax = MEM32(player_view + 0x34Cu);
	if (eax != 0u)
	{
		handle = eax;
		GameObjectDestroy(handle, &ignored, &ignored_2, &ignored_3);
		MEM32(player_view + 0x34Cu) = 0u;
	}
}

/* Draws one player's view: the world through its camera, then the radar, sniper screen, letterbox,
   reticles, HUD, texts and pause or reconnect screen, and shows the frame after the last view. */
void PlayerViewRender(uint32_t edi, uint32_t slot, uint32_t *p_eax, uint32_t *p_edx, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t arg0 = 0, arg5 = 0, camera = 0, clear_color = 0, clear_depth = 0, color = 0, confirm_dialog_screen_handle = 0, confirm_dialog_screen_handle_2 = 0, data = 0, data_size = 0, depth = 0, draw_flags = 0, draw_view = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi_2 = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, node_handle = 0, object = 0, object_handle = 0, player_handle = 0, receiver = 0, rect = 0, screen_handle = 0, screen_handle_2 = 0, sender = 0, use_flat_color = 0, view = 0, view_2 = 0;
	uint32_t saved_eax = 0, saved_eax_2 = 0, stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0;
	uint32_t t1 = 0;

	esi = slot;
	camera = MEM32(esi);
	g_esp = g_esp - 0x10u;
	ObjectListsReset(camera);
	object = MEM32(esi);
	SceneBoundsTreeQueueDraws(object);
	camera = MEM32(esi);
	CameraSortDrawLists(camera);
	if (PlayerCount <= 1)
	{
		stack = 0x3F800000u;
		stack_24 = 1u;
		stack_28 = 0xFF000000u;
		stack_2C = 0u;
		stack_30 = MEM32(esi);
	}
	else
	{
		eax = MEM32(esi + 4u);
		if (eax == 6u || eax == 7u)
		{
			stack = 0x3F800000u;
			stack_24 = 1u;
			stack_28 = 0xFF000000u;
			stack_2C = 1u;
			stack_30 = MEM32(esi);
		}
		else
		{
			stack = 0x3F800000u;
			stack_24 = 1u;
			t1 = MissionEndTimerOn;
			eax = MEM32(esi);
			stack_28 = 0xFF000000u;
			if (t1 != 0u)
			{
				clear_color = 1u;
				camera = eax;
				color = stack_28;
				clear_depth = stack_24;
				depth = stack;
				ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored, p_edx);
				eax = Players(1);
				if (MEM32(esi + 8u) != eax)
				{
					g_esp = g_esp + 0x10u;
					*p_eax = eax;
					return;
				}
				*p_edx = MEM32(esi);
				ScreenShow(&ignored, p_edx);
				view = esi;
				MissionEndTimerUpdate(view, &eax, p_edx, p_ebx, p_ebp);
				g_esp = g_esp + 0x10u;
				*p_eax = eax;
				return;
			}
			stack_2C = 0u;
			stack_30 = eax;
		}
	}
	camera = stack_30;
	clear_color = stack_2C;
	color = stack_28;
	clear_depth = stack_24;
	depth = stack;
	ScreenClearViewport(camera, clear_color, color, clear_depth, depth, &ignored, &ignored_2);
	camera = MEM32(esi);
	ScreenFrameUpdate(camera);
	camera = MEM32(esi);
	SkyNodesRender(camera);
	draw_flags = 0u;
	use_flat_color = 0u;
	draw_view = MEM32(esi);
	LevelTerrainDraw(draw_view, use_flat_color, draw_flags, &ignored, &esi, &edi);
	camera = MEM32(esi);
	CameraDrawQueued(camera, &ignored, &ignored_3);
	ecx = MEM32(esi);
	camera = ecx;
	WaterNodesUpdateWithThunder(ecx, camera);
	if (MEM32(esi + 4u) != 3u)
	{
		eax = MEM32(esi + 0x344u);
		if (eax != 0u && Players(1) == 0u)
		{
			data_size = 0u;
			data = 0u;
			receiver = eax;
			sender = 0u;
			message_id = 0x2EE1u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ignored_3, &ignored_2, &esi);
		}
	}
	stack = *p_ebx;
	stack_24 = *p_ebp;
	camera = MEM32(esi);
	ScreenUpdate(camera, &ignored, &ignored_3);
	arg0 = MEM32(esi);
	LightingRenderStatesReset(arg0, &ignored, &ignored_3, p_ebx, p_ebp, &esi, &edi);
	ecx = GameObjectFamilies(11);
	ebx = MEM32(ecx + 0x50u);
	eax = MEM32(ebx + 0x28u);
	ebp = 0u;
	saved_eax = eax;
	if ((int32_t)eax > 0)
	{
		do
		{
			ecx = MEM32(ebx + 0x24u);
			edi_2 = MEM32((MEM32(ebx) + 0x1Cu) * ebp + ecx);
			if ((int32_t)(edi_2 & 0x7F800000u) > 0)
			{
				object_handle = edi_2;
				GameObjectGetAttachedObject(object_handle, &eax, &ecx);
				node_handle = edi_2;
				saved_eax_2 = eax;
				WaterNodeGetKind(node_handle, &eax, &ecx);
				if (eax == 2u)
				{
					view_2 = MEM32(esi);
					handle = saved_eax_2;
					LensFlareDraw(edi_2, handle, view_2, &ignored, &ecx, &ebx, &ebp, &esi);
				}
			}
			ebp++;
		} while ((int32_t)ebp < (int32_t)saved_eax);
	}
	screen_handle = GameRootHandleGet();
	*p_ebp = stack_24;
	*p_ebx = stack;
	if (screen_handle != 0u)
	{
		screen_handle = GameRootHandleGet();
		screen_handle_2 = screen_handle;
		sender = 0u;
		message_id = 0x32CAu;
		data = 0u;
		data_size = 0u;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, screen_handle_2, data, data_size, arg5, &ignored, &ecx, &ignored_2, &esi);
	}
	if (MEM32(esi + 4u) != 3u)
		HudPlainGunAmmoGauge = 1u;
	else
	{
		HudPlainGunAmmoGauge = 0u;
		eax = MEM32(esi + 0x348u);
		if (eax != 0u)
		{
			data_size = 0u;
			data = 0u;
			receiver = eax;
			sender = 0u;
			message_id = 0x32CAu;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ecx, &ignored_2, &esi);
		}
	}
	LetterboxDraw(&ignored, &ecx, &esi);
	CinemaNodesDraw(&ignored, &ecx);
	eax = MEM32(esi + 0x34Cu);
	if (eax != 0u)
	{
		data_size = 0u;
		data = 0u;
		receiver = eax;
		sender = 0u;
		message_id = 0x32CAu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored, &ecx, &ignored_2, &esi);
	}
	confirm_dialog_screen_handle = PadReconnectText;
	if (confirm_dialog_screen_handle == 0u)
	{
		if (GamePauseScreen != 0u)
		{
			player_handle = Players(1);
			if (player_handle == 0u || MEM32(esi + 8u) == player_handle)
			{
				rect = g_esp;
				ignored = x86_call(vcScreenGetRect_entry, 0x000212E9u, 1, rect);
				rect = g_esp;
				x86_call(vcScreenSetViewport_entry, 0x000212F3u, 1, rect);
				ignored_2 = g_edx;
				data_size = 0u;
				data = 0u;
				screen_handle_2 = GamePauseScreen;
				sender = 0u;
				message_id = 0x32CAu;
				arg5 = 0u;
				GameObjectSendMessage(message_id, sender, screen_handle_2, data, data_size, arg5, &ignored, &ignored_3, &ignored_2, &esi);
				camera = MEM32(esi);
				ScreenUpdate(camera, &ignored, &ecx);
			}
		}
	}
	else
	{
		data_size = 0u;
		data = 0u;
		confirm_dialog_screen_handle_2 = confirm_dialog_screen_handle;
		sender = 0u;
		message_id = 0x32CAu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, confirm_dialog_screen_handle_2, data, data_size, arg5, &ignored, &ignored_3, &ignored_2, &esi);
		ecx = PadReconnectText;
		data_size = 0u;
		data = 0u;
		confirm_dialog_screen_handle_2 = ecx;
		sender = 0u;
		message_id = 0x32CBu;
		arg5 = 0u;
		GameObjectSendMessage(message_id, sender, confirm_dialog_screen_handle_2, data, data_size, arg5, &ignored, &ecx, &ignored_2, &esi);
	}
	eax = GameIsPaused();
	if (eax == 0u)
		TimedTextDraw(&eax, &ecx, &esi);
	TextObjectDrawPendingAligned(eax, ecx);
	RenderStatesGetPrevious();
	*p_edx = MEM32(esi);
	DoNothingStub();
	eax = Players(1);
	if (eax == 0u || MEM32(esi + 8u) == eax)
		ScreenShow(&eax, p_edx);
	g_esp = g_esp + 0x10u;
	*p_eax = eax;
}

/* Sets the field of view of a view's camera in degrees, keeping the level's near and far planes; the
   sniper zoom uses it. */
void PlayerViewSetFieldOfView(uint32_t object, uint32_t fov, uint32_t *p_eax, uint32_t *p_ebp)
{
	uint32_t camera = 0, far_plane = 0, fov_degrees = 0, near_plane = 0;

	fov_degrees = fov;
	far_plane = LevelFarPlane_BITS;
	near_plane = LevelNearPlane_BITS;
	camera = PlayerView_camera(object);
	CameraSetProjection(camera, near_plane, far_plane, fov_degrees, p_eax, p_ebp);
}

/* Sets the view's gun_tilt, the angle that pitches the sniper view up or down. */
uint32_t PlayerViewSetGunTilt(uint32_t object, uint32_t time)
{
	uint32_t player_view = 0;

	player_view = object;
	PlayerView_gun_tilt(player_view) = (float)x87_float(time);
	return player_view;
}

/* Smooths the chase camera: averages the unit's direction over the last camera_lag updates and eases
   distance, height and look-ahead toward the spec's, with double distance in split screen. */
void CameraUpdateHistoryAndSmoothing(uint32_t view, uint32_t position)
{
	uint8_t eax_2 = 0;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, position_2 = 0;
	uint32_t saved_position = 0, stack = 0;
	double f0 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0;

	g_esp = g_esp - 0x14u;
	stack = view;
	saved_position = position;
	ecx = GameObjectLastHandle;
	position_2 = position;
	ebp = stack;
	eax = MEM32(ebp + 8u);
	if (eax != ecx)
	{
		handle = eax;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
	{
		edx = GameObjectLastObject;
		eax = edx;
	}
	if (MEM32(eax + 0x44u) != ecx)
	{
		eax = MEM32(ebp + 8u);
		if (eax != ecx)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = edx;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edx = eax;
	}
	ecx = MEM32(MEM32(MEM32(edx) + 0xD4u));
	if ((int32_t)ecx > 0x3C)
		ecx = 0x3Cu;
	eax = MEM32(ebp + 0x18u);
	if (eax != ecx)
	{
		if ((int32_t)eax <= (int32_t)ecx)
		{
			MEM32(ebp + eax * 3u * 4u + 0x1Cu) = MEM32(position_2);
			MEM32(ebp + MEM32(ebp + 0x18u) * 3u * 4u + 0x20u) = MEM32(position_2 + 4u);
			MEM32(ebp + (MEM32(ebp + 0x18u) + 3u) * 3u * 4u) = MEM32(position_2 + 8u);
			eax = MEM32(ebp + 0x18u) + 1u;
		}
		else
		{
			ecx = (eax * 3u - 6u) << 2;
			eax_2 = (uint8_t)ecx;
			ecx = ecx >> 2;
			esi = ebp + 0x34u;
			edi = ebp + 0x1Cu;
			x86_rep_movs32(edi, esi, ecx);
			x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, 0u);
			MEM32(ebp + MEM32(ebp + 0x18u) * 3u * 4u + 4u) = MEM32(position_2);
			MEM32(ebp + MEM32(ebp + 0x18u) * 3u * 4u + 8u) = MEM32(position_2 + 4u);
			MEM32(ebp + (MEM32(ebp + 0x18u) + 1u) * 3u * 4u) = MEM32(position_2 + 8u);
			eax = MEM32(ebp + 0x18u) - 1u;
		}
		MEM32(ebp + 0x18u) = eax;
	}
	else
	{
		ecx = eax * 3u * 4u - 0xCu;
		eax_2 = (uint8_t)ecx;
		ecx = ecx >> 2;
		esi = ebp + 0x28u;
		edi = ebp + 0x1Cu;
		x86_rep_movs32(edi, esi, ecx);
		x86_rep_movs8(edi + ecx * 4u, esi + ecx * 4u, eax_2 & 3u);
		MEM32(ebp + MEM32(ebp + 0x18u) * 3u * 4u + 0x10u) = MEM32(position_2);
		MEM32(ebp + MEM32(ebp + 0x18u) * 3u * 4u + 0x14u) = MEM32(position_2 + 4u);
		MEM32(ebp + (MEM32(ebp + 0x18u) + 2u) * 3u * 4u) = MEM32(position_2 + 8u);
	}
	eax = MEM32(ebp + 0x18u);
	esi = 0u;
	MEM32(g_esp + 8u) = 0u;
	MEM32(g_esp + 0xCu) = 0u;
	MEM32(g_esp + 0x10u) = 0u;
	if ((int32_t)eax > 0)
	{
		MEM32(g_esp + 4u) = g_esp + 8u;
		stack = g_esp + 8u;
		edi = ebp + 0x1Cu;
		do
		{
			MEM32(g_esp) = edi;
			ebx = MEM32(g_esp + 4u);
			ecx = MEM32(g_esp);
			eax = stack;
			f1 = x87_round(FLOAT_AT(ebx + 4u) + FLOAT_AT(ecx + 4u));
			t1 = x87_round(FLOAT_AT(ebx + 8u) + FLOAT_AT(ecx + 8u));
			MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) + FLOAT_AT(ecx));
			MEMF(eax + 4u) = (float)f1;
			MEMF(eax + 8u) = (float)t1;
			esi++;
			edi += 0xCu;
		} while ((int32_t)esi < (int32_t)MEM32(ebp + 0x18u));
	}
	f0 = (double)(int32_t)MEM32(ebp + 0x18u);
	MEM32(g_esp + 4u) = g_esp + 8u;
	stack = float_to_bits((float)x87_round(1.0 / f0));
	ebx = MEM32(g_esp + 4u);
	eax = saved_position;
	f1 = x87_round(FLOAT_AT(ebx + 4u) * x87_float(stack));
	t2 = x87_round(FLOAT_AT(ebx + 8u) * x87_float(stack));
	MEMF(eax) = (float)x87_round(FLOAT_AT(ebx) * x87_float(stack));
	MEMF(eax + 4u) = (float)f1;
	MEMF(eax + 8u) = (float)t2;
	f0 = x87_round(FLOAT_AT(MEM32(MEM32(edx) + 0xC4u)) + FLOAT_AT(ebp + 0xCu));
	if (Players(1) != 0u)
		f0 = x87_round(f0 + f0);
	if (fabs(x87_round(FLOAT_AT(ebp + 0x2ECu) - f0)) > 1.0)
	{
		t3 = f0;
		f0 = FLOAT_AT(ebp + 0x2ECu);
		if (!(t3 > FLOAT_AT(ebp + 0x2ECu)))
			f0 = x87_round(f0 - 2.5);
		else
			f0 = x87_round(f0 + 2.5);
	}
	MEMF(ebp + 0x2ECu) = (float)f0;
	f0 = x87_round(FLOAT_AT(MEM32(MEM32(edx) + 0xCCu)) + FLOAT_AT(ebp + 0x10u));
	f1 = fabs(x87_round(FLOAT_AT(ebp + 0x2F0u) - f0));
	if (!(f1 > 0.05000000074505806))
	{
		if (f1 > 0.019999999552965164)
		{
			t4 = f0;
			f0 = FLOAT_AT(ebp + 0x2F0u);
			if (!(t4 > FLOAT_AT(ebp + 0x2F0u)))
				f0 = x87_round(f0 - 0.02f);
			else
				f0 = x87_round(f0 + 0.02f);
		}
	}
	else
	{
		t5 = f0;
		f0 = FLOAT_AT(ebp + 0x2F0u);
		if (!(t5 > FLOAT_AT(ebp + 0x2F0u)))
			f0 = x87_round(f0 - 0.05f);
		else
			f0 = x87_round(f0 + 0.05f);
	}
	MEMF(ebp + 0x2F0u) = (float)f0;
	f0 = x87_round(FLOAT_AT(MEM32(MEM32(edx) + 0xD0u)) + FLOAT_AT(ebp + 0x14u));
	f1 = fabs(x87_round(FLOAT_AT(ebp + 0x2F4u) - f0));
	if (f1 > 0.15000000596046448)
	{
		t6 = f0;
		f0 = FLOAT_AT(ebp + 0x2F4u);
		if (!(t6 > FLOAT_AT(ebp + 0x2F4u)))
		{
			MEMF(ebp + 0x2F4u) = (float)x87_round(f0 - 0.15f);
			g_esp = g_esp + 0x14u;
			return;
		}
		MEMF(ebp + 0x2F4u) = (float)x87_round(f0 + 0.15f);
		g_esp = g_esp + 0x14u;
		return;
	}
	if (!(f1 > 0.02500000037252903))
	{
		MEMF(ebp + 0x2F4u) = (float)f0;
		g_esp = g_esp + 0x14u;
		return;
	}
	t7 = f0;
	f0 = FLOAT_AT(ebp + 0x2F4u);
	if (t7 > FLOAT_AT(ebp + 0x2F4u))
	{
		MEMF(ebp + 0x2F4u) = (float)x87_round(f0 + 0.025f);
		g_esp = g_esp + 0x14u;
		return;
	}
	f0 = x87_round(f0 - 0.025f);
	MEMF(ebp + 0x2F4u) = (float)f0;
	g_esp = g_esp + 0x14u;
}

/* Puts a player's view in a camera mode: sets the viewport (half the screen with two players) and the
   HUD's place, resets the projection and updates the view and the sound listener. */
void PlayerCameraSetMode(uint32_t view, uint32_t mode, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp, uint32_t *p_esi, uint32_t *p_edi)
{
	uint32_t ebx = *p_ebx;
	uint32_t edi = *p_edi;
	bool L_0229C2 = false;
	uint32_t arg1 = 0, camera = 0, camera_2 = 0, eax = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, far_plane = 0, fov_degrees = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, near_plane = 0, orientation = 0, orientation_2 = 0, player = 0, player_handle = 0, player_handle_2 = 0, player_view = 0, position = 0, position_2 = 0, rect = 0, rect_bottom = 0, rect_left = 0, rect_right = 0, rect_top = 0, widget = 0;
	uint32_t saved_mode = 0;

	g_esp = g_esp - 0x5Cu;
	saved_mode = mode;
	MEM32(g_esp + 0x18u) = ebx;
	MEM32(g_esp + 0x14u) = *p_esi;
	player_view = view;
	eax = PlayerView_player_handle(player_view);
	ebx_2 = 0u;
	MEM32(g_esp + 0x10u) = edi;
	if (eax == 0u)
	{
		edi_2 = MEM32(g_esp + 0x10u);
		*p_esi = MEM32(g_esp + 0x14u);
		ebx_2 = MEM32(g_esp + 0x18u);
		g_esp = g_esp + 0x5Cu;
		*p_eax = eax;
		*p_ebx = ebx_2;
		*p_edi = edi_2;
		return;
	}
	ecx = GameObjectLastHandle;
	if (eax != ecx)
	{
		MEM32(g_esp + 0xCu) = eax;
		handle = MEM32(g_esp + 0xCu);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edx = GameObjectLastObject;
	}
	else
	{
		edx = GameObjectLastObject;
		eax = edx;
	}
	if (MEM32(eax + 0x44u) != ecx)
	{
		player_handle = PlayerView_player_handle(player_view);
		if (player_handle != ecx)
		{
			MEM32(g_esp + 0xCu) = player_handle;
			handle = MEM32(g_esp + 0xCu);
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = edx;
		MEM32(g_esp + 0xCu) = MEM32(eax + 0x44u);
		handle = MEM32(g_esp + 0xCu);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = edx;
	if (eax == ebx_2)
	{
		edi_2 = MEM32(g_esp + 0x10u);
		*p_esi = MEM32(g_esp + 0x14u);
		ebx_2 = MEM32(g_esp + 0x18u);
		g_esp = g_esp + 0x5Cu;
		*p_eax = eax;
		*p_ebx = ebx_2;
		*p_edi = edi_2;
		return;
	}
	if (PlayerCount > 1)
	{
		MEM32(g_esp + 0xCu) = g_esp + 0x28u;
		rect = MEM32(g_esp + 0xCu);
		ignored_3 = x86_call(vcScreenGetRect_entry, 0x00022998u, 1, rect);
		player_handle_2 = PlayerView_player_handle(player_view);
		L_0229C2 = player_handle_2 != Players(0);
		if (!L_0229C2)
		{
			camera = PlayerView_camera(player_view);
			eax = Camera_viewport(camera)[3];
			L_0229C2 = eax != MEM32(g_esp + 0x34u);
			if (!L_0229C2)
			{
				Camera_viewport(camera)[3] = (int32_t)(eax - ((int32_t)eax >> 31)) >> 1;
				edx = PlayerView_camera(player_view) + 0x2C0u;
				eax = g_esp;
				MEM32(eax) = MEM32(edx);
				MEM32(eax + 4u) = MEM32(edx + 4u);
				ecx = MEM32(edx + 8u);
				edx = MEM32(edx + 0xCu);
				MEM32(eax + 8u) = ecx;
				MEM32(eax + 0xCu) = edx;
				widget = MEM32(player_view + 0x34Cu);
				rect_left = MEM32(g_esp);
				rect_top = MEM32(g_esp + 4u);
				rect_right = MEM32(g_esp + 8u);
				rect_bottom = MEM32(g_esp + 0xCu);
				HUDScreenPlaceElements(widget, rect_left, rect_top, rect_right, rect_bottom, &ebx_2, p_ebp, &player_view, &edi);
			}
		}
		if (L_0229C2)
		{
			if (player_handle_2 == Players(1))
			{
				camera = PlayerView_camera(player_view);
				edi = Camera_viewport(camera)[1];
				if (edi == MEM32(g_esp + 0x2Cu))
				{
					eax = Camera_viewport(camera)[3];
					Camera_viewport(camera)[1] = ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1) + edi;
					edx = PlayerView_camera(player_view) + 0x2C0u;
					eax = g_esp;
					MEM32(eax) = MEM32(edx);
					MEM32(eax + 4u) = MEM32(edx + 4u);
					ecx = MEM32(edx + 8u);
					edx = MEM32(edx + 0xCu);
					MEM32(eax + 8u) = ecx;
					MEM32(eax + 0xCu) = edx;
					widget = MEM32(player_view + 0x34Cu);
					rect_left = MEM32(g_esp);
					rect_top = MEM32(g_esp + 4u);
					rect_right = MEM32(g_esp + 8u);
					rect_bottom = MEM32(g_esp + 0xCu);
					HUDScreenPlaceElements(widget, rect_left, rect_top, rect_right, rect_bottom, &ebx_2, p_ebp, &player_view, &edi);
				}
			}
		}
	}
	if (MEM32(player_view + 4u) == 3u)
		MEM32(player_view + 0x18u) = ebx_2;
	MEM32(player_view + 4u) = saved_mode;
	ecx = MEM32(player_view);
	MEM32(player_view + 0x304u) = ebx_2;
	MEM32(player_view + 0x300u) = ebx_2;
	MEM32(player_view + 0xCu) = ebx_2;
	MEM32(player_view + 0x10u) = ebx_2;
	MEM32(player_view + 0x14u) = ebx_2;
	MEM32(player_view + 0x2F8u) = ebx_2;
	edx = LevelFarPlane_BITS;
	eax = LevelNearPlane_BITS;
	MEM32(g_esp + 0xCu) = 0x42820000u;
	MEM32(g_esp + 8u) = edx;
	MEM32(g_esp + 4u) = eax;
	MEM32(g_esp) = ecx;
	camera_2 = MEM32(g_esp);
	near_plane = MEM32(g_esp + 4u);
	far_plane = MEM32(g_esp + 8u);
	fov_degrees = MEM32(g_esp + 0xCu);
	CameraSetProjection(camera_2, near_plane, far_plane, fov_degrees, &ignored_3, p_ebp);
	position_2 = g_esp + 0x1Cu;
	arg1 = g_esp + 0x38u;
	view = player_view;
	CameraUpdateView(view, arg1, position_2, &ebx_2, p_ebp, &player_view, &edi);
	position_2 = g_esp + 0x1Cu;
	orientation_2 = g_esp + 0x38u;
	camera_2 = MEM32(player_view);
	CameraBuildViewProjectionMatrices(camera_2, orientation_2, position_2);
	player = ebx_2;
	position = g_esp + 0x1Cu;
	orientation = g_esp + 0x38u;
	vcSoundSetListener(orientation, position, player, &eax, &ignored_2);
	edi_2 = MEM32(g_esp + 0x10u);
	*p_esi = MEM32(g_esp + 0x14u);
	ebx_2 = MEM32(g_esp + 0x18u);
	g_esp = g_esp + 0x5Cu;
	*p_eax = eax;
	*p_ebx = ebx_2;
	*p_edi = edi_2;
}

/* Updates a player's camera each frame: moves the viewport edges for the versus wipe, works out the view
   for its mode (or from CameraNode), builds the view and projection matrices and puts the sound listener
   there. */
void PlayerCameraUpdate(uint32_t edi, uint32_t view, uint32_t *p_eax, uint32_t *p_ebx, uint32_t *p_ebp)
{
	uint32_t a = 0, arg1 = 0, b = 0, camera = 0, camera_2 = 0, camera_3 = 0, camera_4 = 0, eax = 0, ecx = 0, edx = 0, esi = 0, far_plane = 0, fov_degrees = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, mode = 0, near_plane = 0, orientation = 0, orientation_2 = 0, out = 0, pitch = 0, player = 0, player_handle = 0, player_view = 0, player_view_2 = 0, player_view_3 = 0, position = 0, position_2 = 0, rect = 0, roll = 0;
	uint32_t t1 = 0, t2 = 0;

	player_view = view;
	g_esp = g_esp - 0x88u;
	if (PlayerCount > 1 && (uint32_t)MissionEndTimerOn != 0u && (uint32_t)VersusWinner != 0xFFFFFFFFu)
	{
		rect = g_esp + 0x54u;
		ignored = x86_call(vcScreenGetRect_entry, 0x00022AE0u, 1, rect);
		t1 = Players((uint32_t)VersusWinner);
		camera_3 = PlayerView_camera(player_view);
		if (PlayerView_player_handle(player_view) != t1)
		{
			PlayerView_mode(player_view) = 6;
			t2 = Camera_viewport(camera_3)[1];
			ecx = VersusWinnerWipeEdge;
			if (t2 != 0u)
			{
				Camera_viewport(camera_3)[1] = ecx;
				camera = PlayerView_camera(player_view);
				if ((uint32_t)Camera_viewport(camera)[3] != ecx)
				{
					g_esp = g_esp + 0x88u;
					*p_eax = camera_3;
					return;
				}
				Camera_viewport(camera)[1] = ecx - 1u;
				g_esp = g_esp + 0x88u;
				*p_eax = camera_3;
				return;
			}
			Camera_viewport(camera_3)[3] = ecx;
			camera = PlayerView_camera(player_view);
			camera_3 = Camera_viewport(camera)[3];
			if (camera_3 != 0u)
			{
				g_esp = g_esp + 0x88u;
				*p_eax = camera_3;
				return;
			}
			Camera_viewport(camera)[3] = 1;
			g_esp = g_esp + 0x88u;
			*p_eax = camera_3;
			return;
		}
		PlayerView_mode(player_view) = 7;
		ecx = Camera_viewport(camera_3)[1];
		if (ecx != 0u)
		{
			edx = MEM32(g_esp + 0x58u);
			ecx -= 7u;
			if ((int32_t)ecx <= (int32_t)edx)
				ecx = edx;
			Camera_viewport(camera_3)[1] = ecx;
			camera_3 = PlayerView_camera(player_view);
			VersusWinnerWipeEdge = Camera_viewport(camera_3)[1];
		}
		else
		{
			edx = MEM32(g_esp + 0x60u);
			ecx = Camera_viewport(camera_3)[3] + 7u;
			if ((int32_t)edx <= (int32_t)ecx)
				ecx = edx;
			Camera_viewport(camera_3)[3] = ecx;
			camera_3 = PlayerView_camera(player_view);
			VersusWinnerWipeEdge = Camera_viewport(camera_3)[3];
		}
		fov_degrees = 0x42820000u;
		far_plane = LevelFarPlane_BITS;
		near_plane = LevelNearPlane_BITS;
		camera_2 = camera_3;
		CameraSetProjection(camera_2, near_plane, far_plane, fov_degrees, &ignored, p_ebp);
	}
	CameraNodesBuildWorldTransforms();
	if ((uint32_t)CameraNodeActive == 0u)
	{
		camera_3 = PlayerView_player_handle(player_view);
		if (camera_3 == 0u)
		{
			g_esp = g_esp + 0x88u;
			*p_eax = camera_3;
			return;
		}
		player_handle = camera_3;
		ObjectHandleIsAlive(player_handle, &camera_3, &ignored_3, &ignored_2);
		if (camera_3 == 0u)
		{
			g_esp = g_esp + 0x88u;
			*p_eax = camera_3;
			return;
		}
		mode = PlayerView_mode(player_view);
		if (mode <= 7u)
		{
			switch (mode)
			{
			case 0:
				position = g_esp;
				arg1 = g_esp + 0xCu;
				player_view_2 = player_view;
				CameraUpdateView(player_view_2, arg1, position, p_ebx, p_ebp, &player_view, &edi);
				break;
			case 1:
				position_2 = g_esp;
				matrix = g_esp + 0xCu;
				player_view_3 = player_view;
				PlayerViewUpdateFromNode(player_view_3, matrix, position_2);
				break;
			case 3:
				position_2 = g_esp;
				matrix = g_esp + 0xCu;
				player_view_3 = player_view;
				PlayerViewUpdateSniper(player_view_3, matrix, position_2);
				break;
			case 4:
				position_2 = g_esp;
				matrix = g_esp + 0xCu;
				PlayerViewUpdateIntoSniper(matrix, position_2, p_ebx, &player_view);
				break;
			case 5:
				position_2 = g_esp;
				matrix = g_esp + 0xCu;
				PlayerViewUpdateOutOfSniper(matrix, position_2, p_ebx, &player_view);
				break;
			case 7:
				position = g_esp;
				matrix_2 = g_esp + 0xCu;
				player_view_2 = player_view;
				*p_ebp = PlayerViewUpdateWinner(*p_ebp, player_view_2, matrix_2, position);
				break;
			case 2:
			case 6:
				break;
			}
		}
		eax = MEM32(player_view + 4u);
		if (eax != 3u && eax != 4u && eax != 5u && FLOAT_AT(player_view + 0x2F8u) != 0.0f)
		{
			ecx = MEM32(g_esp + 0x10u);
			edx = MEM32(g_esp + 0x14u);
			MEM32(g_esp + 0x30u) = MEM32(g_esp + 0xCu);
			eax = MEM32(g_esp + 0x18u);
			MEM32(g_esp + 0x34u) = ecx;
			ecx = MEM32(g_esp + 0x1Cu);
			MEM32(g_esp + 0x3Cu) = eax;
			eax = MEM32(g_esp + 0x24u);
			MEM32(g_esp + 0x40u) = ecx;
			ecx = MEM32(g_esp + 0x28u);
			MEM32(g_esp + 0x48u) = eax;
			eax = MEM32(player_view + 0x2F8u);
			roll = 0u;
			MEM32(g_esp + 0x38u) = edx;
			edx = MEM32(g_esp + 0x20u);
			pitch = eax;
			MEM32(g_esp + 0x4Cu) = ecx;
			MEM32(g_esp + 0x44u) = edx;
			heading = 0u;
			out = g_esp + 0x64u;
			MEM32(g_esp + 0x50u) = MEM32(g_esp + 0x2Cu);
			MatrixSetEulerAngles(out, heading, pitch, roll);
			b = g_esp + 0x64u;
			a = g_esp + 0x30u;
			out = g_esp + 0xCu;
			Matrix3x3Multiply(out, a, b);
		}
		position = g_esp;
		orientation_2 = g_esp + 0xCu;
		camera_2 = MEM32(player_view);
		CameraBuildViewProjectionMatrices(camera_2, orientation_2, position);
		esi = MEM32(player_view + 8u);
		eax = 0u;
		if (esi != Players(0) && esi == Players(1))
			eax = 1u;
		player = eax;
		position_2 = g_esp;
		orientation = g_esp + 0xCu;
		vcSoundSetListener(orientation, position_2, player, &camera_3, &ignored_2);
		g_esp = g_esp + 0x88u;
		*p_eax = camera_3;
		return;
	}
	camera_4 = PlayerView_camera(player_view);
	MEM32(player_view + 0x18u) = 0u;
	fov_degrees = 0x42820000u;
	far_plane = LevelFarPlane_BITS;
	near_plane = LevelNearPlane_BITS;
	camera_2 = camera_4;
	CameraSetProjection(camera_2, near_plane, far_plane, fov_degrees, &ignored, p_ebp);
	position = CameraNodeTransform_VA;
	orientation_2 = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
	camera_2 = PlayerView_camera(player_view);
	CameraBuildViewProjectionMatrices(camera_2, orientation_2, position);
	player = 0u;
	position_2 = CameraNodeTransform_VA;
	orientation = CameraTransform_rotation_00_VA(CameraNodeTransform_VA);
	vcSoundSetListener(orientation, position_2, player, &eax, &ignored_2);
	g_esp = g_esp + 0x88u;
	*p_eax = eax;
}

/* Builds a player's view: the camera on the whole or half screen, the sniper screen, HUD and radar, the
   camera distances from the unit's spec, and the camera mode. */
void PlayerCameraCreate(uint32_t edx, uint32_t player_handle, uint32_t mode)
{
	uint32_t across = 0, bottom = 0, camera = 0, camera_2 = 0, down = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity = 0, entity_handle = 0, esi = 0, family = 0, far_plane = 0, field_of_view = 0, from = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, left = 0, near_plane = 0, player = 0, player_2 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, rect = 0, right = 0, screen_rect = 0, start_data = 0, start_data_size = 0, to = 0, top = 0, type = 0, view = 0;
	uint32_t stack = 0, saved_mode = 0, stack_200000 = 0;
	uint32_t t1 = 0;

	g_esp = g_esp - 0x50u;
	stack_200000 = player_handle;
	saved_mode = mode;
	ecx = GameObjectLastHandle;
	ebx = stack_200000;
	PlayerCameraUnused(0) = 0u;
	if (ebx != ecx)
	{
		player_handle = ebx;
		GameObjectFromHandle(player_handle, &player, &ignored, &edx);
		ecx = GameObjectLastHandle;
		ebp = GameObjectLastObject;
		stack_200000 = player;
	}
	else
	{
		ebp = GameObjectLastObject;
		stack_200000 = ebp;
	}
	if (ebx != ecx)
	{
		player_handle = ebx;
		GameObjectFromHandle(player_handle, &player, &ignored, &edx);
		ecx = GameObjectLastHandle;
		ebp = GameObjectLastObject;
	}
	else
		player = ebp;
	if (Player_entity_handle(player) != ecx)
	{
		if (ebx != ecx)
		{
			player_handle = ebx;
			GameObjectFromHandle(player_handle, &player, &ignored, &edx);
		}
		else
			player = ebp;
		entity_handle = Player_entity_handle(player);
		GameObjectFromHandle(entity_handle, &entity, &ignored, &edx);
		ebp = entity;
	}
	if (ebp == 0u)
	{
		g_esp = g_esp + 0x50u;
		return;
	}
	esi = stack_200000 + 0x50u;
	x86_rep_stos32(esi, 0u, 0xD4u);
	camera_2 = CameraCreate(edx);
	MEM32(esi) = camera_2;
	MEM32(esi + 8u) = ebx;
	MEM32(esi + 0x2FCu) = 0xFFFFFFFFu;
	edi = 0u;
	MEM32(esi + 0x18u) = 0u;
	MEM32(esi + 0x2ECu) = MEM32(MEM32(MEM32(ebp) + 0xC4u));
	MEM32(esi + 0x2F0u) = MEM32(MEM32(MEM32(ebp) + 0xCCu));
	MEM32(esi + 0x2F4u) = MEM32(MEM32(MEM32(ebp) + 0xD0u));
	eax = esi + 0x20u;
	ecx = 0x3Cu;
	do
	{
		MEM32(eax - 4u) = edi;
		MEM32(eax) = edi;
		MEM32(eax + 4u) = edi;
		t1 = ecx;
		ecx = t1 - 1u;
		eax += 0xCu;
	} while (t1 != 1u);
	rect = g_esp;
	ignored_2 = x86_call(vcScreenGetRect_entry, 0x00022F0Bu, 1, rect);
	player_handle_2 = Players(0);
	if (player_handle_2 != edi)
	{
		player_handle_4 = Players(1);
		if (player_handle_4 != edi)
		{
			player_handle_3 = MEM32(esi + 8u);
			if (player_handle_3 != player_handle_2)
			{
				if (player_handle_3 == player_handle_4)
				{
					eax = MEM32(g_esp + 0xCu);
					MEM32(g_esp + 4u) = MEM32(g_esp + 4u) + ((int32_t)(eax - ((int32_t)eax >> 31)) >> 1);
				}
			}
			else
			{
				eax = MEM32(g_esp + 0xCu);
				MEM32(g_esp + 0xCu) = (int32_t)(eax - ((int32_t)eax >> 31)) >> 1;
			}
		}
	}
	screen_rect = g_esp;
	field_of_view = 0x42820000u;
	far_plane = LevelFarPlane_BITS;
	near_plane = LevelNearPlane_BITS;
	camera = MEM32(esi);
	CameraSetPerspective(camera, near_plane, far_plane, field_of_view, screen_rect);
	player_2 = stack_200000;
	x86_rep_stos32(g_esp + 0x2Cu, 0u, 9u);
	MEM32(g_esp + 0x48u) = 0u;
	MEM32(g_esp + 0x44u) = Player_pad(player_2);
	MEM32(g_esp + 0x4Cu) = ebx;
	from = MEM32(esi) + 0x2C0u;
	to = g_esp + 0x2Cu;
	x86_call(vcRectCopy_entry, 0x00022FA2u, 2, to, from);
	ignored_2 = g_eax;
	ignored_3 = g_edx;
	start_data_size = 0x24u;
	start_data = g_esp + 0x2Cu;
	type = 3u;
	family = 0xDu;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
	MEM32(esi + 0x348u) = eax;
	x86_rep_stos32(g_esp + 0x2Cu, 0u, 9u);
	MEM32(g_esp + 0x48u) = 0u;
	MEM32(g_esp + 0x44u) = Player_pad(player_2);
	MEM32(g_esp + 0x4Cu) = ebx;
	from = MEM32(esi) + 0x2C0u;
	to = g_esp + 0x2Cu;
	x86_call(vcRectCopy_entry, 0x00022FF0u, 2, to, from);
	ignored_2 = g_eax;
	ignored_3 = g_edx;
	start_data_size = 0x24u;
	start_data = g_esp + 0x2Cu;
	type = 0xAu;
	family = 0xDu;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
	MEM32(esi + 0x34Cu) = eax;
	stack = g_esp;
	x86_rep_stos32(g_esp + 0x10u, 0u, 7u);
	rect = stack;
	ignored_2 = x86_call(vcScreenGetRect_entry, 0x00023020u, 1, rect);
	bottom = 0xE6u;
	right = 0x12Cu;
	edi = 0u;
	top = 0u;
	left = 0u;
	rect = g_esp + 0x10u;
	ignored_2 = x86_call(vcRectSet_entry, 0x00023038u, 5, rect, left, top, right, bottom);
	down = 0u;
	across = MEM32(g_esp + 8u) - MEM32(g_esp) - 0x12Cu;
	rect = g_esp + 0x10u;
	ignored_2 = x86_call(vcRectOffset_entry, 0x00023052u, 3, rect, across, down);
	MEM32(g_esp + 0x28u) = ebx;
	MEM32(g_esp + 0x20u) = 0xFu;
	start_data_size = 0x1Cu;
	start_data = g_esp + 0x10u;
	type = 0u;
	family = 0xCu;
	GameObjectCreate(family, type, start_data, start_data_size, &eax, &ignored, &ignored_3);
	mode = saved_mode;
	view = esi;
	MEM32(esi + 0x344u) = eax;
	PlayerCameraSetMode(view, mode, &ignored_2, &ebx, &player_2, &esi, &edi);
	eax = PlayerCameraMade;
	PlayerCameraUnused(2) = edi;
	PlayerCameraUnused(3) = edi;
	if (eax == edi)
		PlayerCameraMade = 1u;
	g_esp = g_esp + 0x50u;
}

/* Turns every pad item back on (clears ControllerItemsDisabled): as a level starts, and for a
   DisableControllerItemsAction with no items. */
uint32_t ControllerItemsDisabledClear(void)
{
	uint32_t eax = 0;

	eax = 0u;
	x86_rep_stos32(ControllerItemsDisabled_VA, 0u, 0xCu);
	return eax;
}

/* Counts and returns how many of the four pad ports give a nonzero result from vcPadIsOpen. */
uint32_t PadCountOpenPorts(void)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, port = 0;

	edi = 0u;
	esi = 0u;
	do
	{
		port = esi;
		vcPadIsOpen(port, &eax, &ignored);
		if (eax != 0u)
			edi++;
		esi++;
	} while ((int32_t)esi < 4);
	eax = edi;
	return eax;
}

/* Returns the port index of the nth-th open pad, or 0xFFFFFFFF when fewer than nth of the four
   vcPadIsOpen ports are open. */
uint32_t PadGetNthOpenPort(uint32_t nth)
{
	uint32_t eax = 0, edi = 0, esi = 0, ignored = 0, port = 0;

	edi = nth;
	if ((int32_t)edi >= 4)
	{
		eax = 0xFFFFFFFFu;
		return eax;
	}
	esi = 0u;
	for (;;)
	{
		port = esi;
		vcPadIsOpen(port, &eax, &ignored);
		if (eax != 0u)
		{
			edi--;
			if ((int32_t)edi <= 0)
				break;
		}
		esi++;
		if ((int32_t)esi >= 4)
		{
			eax = 0xFFFFFFFFu;
			return eax;
		}
	}
	eax = esi;
	return eax;
}

/* Whether any of the four pads just pressed A or START; puts that pad's port in the argument. */
uint32_t AnyPadStartOrAPressed(uint32_t found_port)
{
	uint32_t zero = 0;
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, esi = 0;

	edx = vcPad_pressed_start(vcPads(3));
	ebx = vcPad_pressed_a(vcPads(2));
	esi = vcPad_pressed_a(vcPads(3));
	edi = vcPad_pressed_start(vcPads(2));
	ecx = 0u;
	eax = vcPad_pressed_start_VA(vcPads_VA);
	for (;;)
	{
		if ((int32_t)eax < 0x2BE1F0)
		{
			if (vcPad_pressed_a(vcPads(0)) != 0u || vcPad_pressed_start(vcPads(0)) != 0u || vcPad_pressed_a(vcPads(1)) != 0u || vcPad_pressed_start(vcPads(1)) != 0u || ebx != 0u || edi != 0u || esi != 0u)
				break;
			zero = edx == 0u;
		}
		else
		{
			if (MEM32(eax - 0x14u) != 0u)
				break;
			zero = MEM32(eax) == 0u;
		}
		if (zero == 0u)
			break;
		eax += 0x210u;
		ecx++;
		if ((int32_t)eax >= 0x2BEA30)
		{
			eax = 0u;
			return eax;
		}
	}
	MEM32(found_port) = ecx;
	eax = 1u;
	return eax;
}

/* Empties a player's two sniper model slots. */
uint32_t SniperModelsClear(uint32_t list)
{
	uint32_t eax = 0, list_2 = 0;

	list_2 = list;
	eax = 0u;
	MEM32(list_2) = 0u;
	MEM32(list_2 + 4u) = 0u;
	return eax;
}

/* Stores item in the first empty of the two slots at list and returns 1, or returns 0 when both slots
   are taken. */
void SniperModelsAdd(uint32_t list, uint32_t item)
{
	uint32_t eax = 0, list_2 = 0;

	list_2 = list;
	eax = 0u;
	do
	{
		if (MEM32(list_2 + eax * 4u) == 0u)
		{
			MEM32(list_2 + eax * 4u) = item;
			return;
		}
		eax++;
	} while ((int32_t)eax < 2);
}

/* The end of SniperModelsAdd. */
uint32_t SniperModelsAddTail(uint32_t slot, uint32_t list, uint32_t item)
{
	MEM32(list + slot * 4u) = item;
	slot = 1u;
	return slot;
}

/* Takes a model out of a player's sniper model slots. */
uint32_t SniperModelsRemove(uint32_t ebx, uint32_t list, uint32_t item)
{
	uint32_t eax = 0, item_2 = 0, list_2 = 0;

	item_2 = item;
	list_2 = list;
	eax = 0u;
	do
	{
		if (MEM32(list_2 + eax * 4u) == item_2)
			MEM32(list_2 + eax * 4u) = 0u;
		eax++;
	} while ((int32_t)eax < 2);
	return ebx;
}

/* Shows (arg 1) or hides the sniper models in the two-slot list: GameSessionFrame draws each player's
   view with that player's own sniper model hidden (scene flag 4). */
void SniperModelsSetVisible(uint32_t list, uint32_t visible, uint32_t *p_eax, uint32_t *p_edx)
{
	uint32_t clear = 0, eax = 0, esi = 0, handle = 0, ignored = 0, list_2 = 0, set = 0, visible_2 = 0;
	uint32_t stack = 0, stack_14 = 0;

	list_2 = list;
	visible_2 = visible;
	esi = 0u;
	do
	{
		eax = MEM32(list_2 + esi * 4u);
		if (eax != 0u)
		{
			if (visible_2 != 0u)
			{
				if (visible_2 == 1u)
				{
					stack = 4u;
					stack_14 = 0u;
					handle = eax;
					set = stack_14;
					clear = stack;
					x86_call(vcSceneObjectChangeFlags_entry, 0x00027B8Fu, 3, handle, set, clear);
					eax = g_eax;
					ignored = g_ecx;
					*p_edx = g_edx;
				}
			}
			else
			{
				stack = visible_2;
				stack_14 = 4u;
				handle = eax;
				set = stack_14;
				clear = stack;
				x86_call(vcSceneObjectChangeFlags_entry, 0x00027B8Fu, 3, handle, set, clear);
				eax = g_eax;
				ignored = g_ecx;
				*p_edx = g_edx;
			}
		}
		esi++;
	} while ((int32_t)esi < 2);
	*p_eax = eax;
}

/* Adds hits to a player's count: shots_hit shots, missiles missiles. */
void PlayerHitsAdd(uint32_t player_index, uint32_t shots_hit, uint32_t missiles)
{
	uint32_t ecx = 0, player_index_2 = 0;

	player_index_2 = player_index;
	ecx = PlayerMissilesHit(player_index_2);
	PlayerShotsHit(player_index_2) = PlayerShotsHit(player_index_2) + shots_hit;
	PlayerMissilesHit(player_index_2) = ecx + missiles;
}

/* Sets the text, the colour and the size of a player's HUD timer and whether it shows. */
void PlayerTimerSetText(uint32_t player_index, uint32_t text, uint32_t colour, uint32_t size, uint32_t visible, uint32_t *p_eax, uint32_t *p_ebx)
{
	uint32_t hud = 0, hud_screen_handle = 0, ignored = 0, ignored_2 = 0, player = 0, player_handle = 0, player_handle_2 = 0, text_buffer = 0, timer_element_handle = 0;
	uint32_t saved_visible = 0, saved_size = 0, saved_colour = 0, saved_text = 0;

	saved_text = text;
	saved_colour = colour;
	saved_size = size;
	saved_visible = visible;
	player_handle = Players(player_index);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	hud = Player_hud(player);
	if (hud != GameObjectLastHandle)
	{
		hud_screen_handle = hud;
		GameObjectFromHandle(hud_screen_handle, p_eax, &ignored, &ignored_2);
	}
	else
		*p_eax = GameObjectLastObject;
	if (*p_eax != 0u)
	{
		*p_eax = HUDScreen_timer(*p_eax);
		if (*p_eax == 0u)
		{
			return;
		}
		timer_element_handle = *p_eax;
		text_buffer = saved_text;
		colour = saved_colour;
		size = saved_size;
		visible = saved_visible;
		TimerElementSetText(timer_element_handle, text_buffer, colour, size, visible, p_eax, p_ebx);
		return;
	}
}

/* Shows or hides a player's HUD timer. */
void PlayerTimerSetVisible(uint32_t player, uint32_t visible)
{
	uint32_t hud = 0, hud_screen = 0, hud_screen_handle = 0, ignored = 0, ignored_2 = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, timer = 0, timer_element_handle = 0;
	uint32_t saved_visible = 0;

	saved_visible = visible;
	player_handle = Players(player);
	if (player_handle != GameObjectLastHandle)
	{
		player_handle_2 = player_handle;
		GameObjectFromHandle(player_handle_2, &player_2, &ignored, &ignored_2);
	}
	else
		player_2 = GameObjectLastObject;
	hud = Player_hud(player_2);
	if (hud != GameObjectLastHandle)
	{
		hud_screen_handle = hud;
		GameObjectFromHandle(hud_screen_handle, &hud_screen, &ignored, &ignored_2);
	}
	else
		hud_screen = GameObjectLastObject;
	if (hud_screen != 0u)
	{
		timer = HUDScreen_timer(hud_screen);
		if (timer != 0u)
		{
			timer_element_handle = timer;
			visible = saved_visible;
			TimerElementSetVisible(timer_element_handle, visible);
			return;
		}
	}
}

/* Moves a player's lock to the next enemy that is on screen and in sight (the nearest never targeted,
   else the one targeted longest ago), and drops it in cinema, with buttons off, or in versus with auto
   target off. */
uint32_t PlayerUpdateLockOnTarget(uint32_t player, uint32_t entity)
{
	uint32_t a = 0, a_2 = 0, b = 0, b_2 = 0, camera = 0, camera_2 = 0, eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, entity_2 = 0, entity_record = 0, esi = 0, handle = 0, handle_b = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, object_a = 0, object_b = 0, out = 0, play_sound = 0, player_2 = 0, remaining_ms = 0, screen_x = 0, screen_y = 0, stick_down = 0, stick_left = 0, stick_right = 0, stick_up = 0, world_point = 0;
	uint32_t stack = 0, stack_24 = 0, stack_28 = 0, stack_2C = 0, stack_30 = 0, stack_44 = 0, stack_48 = 0, stack_4C = 0, stack_50 = 0, stack_54 = 0, saved_entity = 0, saved_player = 0;
	uint32_t t1 = 0;
	double f0 = 0;

	g_esp = g_esp - 0x1Cu;
	saved_player = player;
	saved_entity = entity;
	player_2 = player;
	edi = 0u;
	stack_30 = PlayerView_camera(Player_view_VA(player_2));
	t1 = ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA);
	MEM32(g_esp + 0xCu) = 0x4CBEBC20u;
	stack_24 = 0u;
	stack_2C = 0xFFFFFFFFu;
	stack = 0u;
	if (t1 != 0u || CinemaPlaying != edi)
	{
		entity_2 = entity;
		MEM32(entity_2 + 0x1A8u) = edi;
		MEM16(entity_2 + 0x1A4u) = edi;
		eax = 0u;
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	ebx = 1u;
	if (PlayerCount <= 1 || (uint32_t)VersusAutoTargetOff == edi)
	{
		TargetListBuild(&ignored, &ignored_2);
		esi = saved_entity;
		if (MEM32(esi + 0x184u) != ebx)
		{
			ebx = TargetListPositive_VA;
			stack_28 = TargetListPositiveCount;
		}
		else
		{
			ebx = TargetListNegative_VA;
			stack_28 = TargetListNegativeCount;
		}
		eax = MEM32(esi + 0x1A8u);
		if (eax == edi)
		{
			stack_44 = 1u;
			stack_48 = edi;
			stack_4C = edi;
			stack_50 = edi;
			stack_54 = edi;
			entity_record = esi;
			player = player_2;
			stick_left = stack_54;
			stick_right = stack_50;
			stick_up = stack_4C;
			stick_down = stack_48;
			play_sound = stack_44;
			AimTargetSelectNearest(player, entity_record, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &player_2, &esi, &edi);
			eax = MEM32(esi + 0x1A8u);
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		if (eax != GameObjectLastHandle)
		{
			handle = eax;
			GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
		}
		else
			eax = GameObjectLastObject;
		if (eax == edi)
		{
			stack_44 = 1u;
			stack_48 = edi;
			stack_4C = edi;
			stack_50 = edi;
			stack_54 = edi;
			entity_record = esi;
			player = player_2;
			stick_left = stack_54;
			stick_right = stack_50;
			stick_up = stack_4C;
			stick_down = stack_48;
			play_sound = stack_44;
			AimTargetSelectNearest(player, entity_record, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &player_2, &esi, &edi);
			eax = MEM32(esi + 0x1A8u);
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		if ((int32_t)stack_28 <= 0)
		{
			stack_44 = 1u;
			stack_48 = 0u;
			stack_4C = 0u;
			stack_50 = 0u;
			stack_54 = 0u;
			entity_record = esi;
			player = player_2;
			stick_left = stack_54;
			stick_right = stack_50;
			stick_up = stack_4C;
			stick_down = stack_48;
			play_sound = stack_44;
			AimTargetSelectNearest(player, entity_record, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &player_2, &esi, &edi);
			eax = MEM32(esi + 0x1A8u);
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		for (;;)
		{
			eax = MEM32(ebx + edi * 4u);
			if (eax != MEM32(esi + 0x1A8u))
			{
				if (eax != GameObjectLastHandle)
				{
					handle = eax;
					GameObjectFromHandle(handle, &eax, &ignored_3, &ignored_2);
					esi = eax;
				}
				else
					esi = GameObjectLastObject;
				if (esi != 0u)
				{
					eax = GameplayLevelIsOn();
					if (eax != 0u)
					{
						MEM32(g_esp) = 0xFFFFFFFFu;
						MEM32(g_esp + 4u) = 0xFFFFFFFFu;
						MEM32(esi + 0x1D8u) = 0u;
					}
					else
					{
						eax = DemoPlaybackIsActive();
						if (eax != 0u)
						{
							MEM32(g_esp) = 0xFFFFFFFFu;
							MEM32(g_esp + 4u) = 0xFFFFFFFFu;
							MEM32(esi + 0x1D8u) = 0u;
						}
						else
						{
							screen_y = g_esp + 4u;
							screen_x = g_esp;
							ebp = esi + 8u;
							world_point = ebp;
							camera_2 = stack_30;
							CameraProjectToScreen(camera_2, world_point, screen_x, screen_y, &ignored, &ebp);
							ecx = MEM32(g_esp);
							if ((int32_t)ecx < 0)
								MEM32(esi + 0x1D8u) = 0u;
							else
							{
								eax = MEM32(g_esp + 4u);
								if ((int32_t)eax < 0)
									MEM32(esi + 0x1D8u) = 0u;
								else
								{
									camera = stack_30;
									if (Camera_viewport(camera)[2] < (int32_t)ecx || Camera_viewport(camera)[3] < (int32_t)eax)
										MEM32(esi + 0x1D8u) = 0u;
									else
									{
										eax = MEM32(esi + 0x1D8u);
										if (eax != 0u)
										{
											if (eax < stack_2C)
											{
												remaining_ms = 0u;
												object_b = esi;
												handle_b = MEM32(ebx + edi * 4u);
												object_a = saved_entity;
												ObjectPairIsVisible(object_a, handle_b, object_b, remaining_ms, &eax, &ebp);
												if (eax != 0u)
												{
													stack_2C = MEM32(esi + 0x1D8u);
													stack_24 = MEM32(ebx + edi * 4u);
													stack = esi;
												}
												else
													MEM32(esi + 0x1D8u) = 0u;
											}
										}
										else
										{
											b_2 = saved_entity + 8u;
											a_2 = ebp;
											out = g_esp + 0x10u;
											VectorSubtract(out, a_2, b_2);
											b = g_esp + 0x10u;
											a = g_esp + 0x10u;
											f0 = Vector3DotProduct(a, b);
											MEMF(g_esp + 8u) = (float)f0;
											if (f0 < FLOAT_AT(g_esp + 0xCu))
											{
												remaining_ms = 0u;
												object_b = esi;
												handle_b = MEM32(ebx + edi * 4u);
												object_a = saved_entity;
												ObjectPairIsVisible(object_a, handle_b, object_b, remaining_ms, &eax, &ebp);
												if (eax == 0u)
													MEM32(esi + 0x1D8u) = 0u;
												else
												{
													MEM32(g_esp + 0xCu) = MEM32(g_esp + 8u);
													stack_2C = MEM32(esi + 0x1D8u);
													stack_24 = MEM32(ebx + edi * 4u);
													stack = esi;
												}
											}
										}
									}
								}
							}
						}
					}
				}
			}
			edi++;
			if ((int32_t)stack_28 <= (int32_t)edi)
				break;
			esi = saved_entity;
		}
		ecx = stack_24;
		if (ecx == 0u)
		{
			esi = saved_entity;
			player_2 = saved_player;
			stack_44 = 1u;
			stack_48 = 0u;
			stack_4C = 0u;
			stack_50 = 0u;
			stack_54 = 0u;
			entity_record = esi;
			player = player_2;
			stick_left = stack_54;
			stick_right = stack_50;
			stick_up = stack_4C;
			stick_down = stack_48;
			play_sound = stack_44;
			AimTargetSelectNearest(player, entity_record, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &player_2, &esi, &edi);
			eax = MEM32(esi + 0x1A8u);
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		eax = stack;
		if (eax == 0u)
		{
			esi = saved_entity;
			player_2 = saved_player;
			stack_44 = 1u;
			stack_48 = 0u;
			stack_4C = 0u;
			stack_50 = 0u;
			stack_54 = 0u;
			entity_record = esi;
			player = player_2;
			stick_left = stack_54;
			stick_right = stack_50;
			stick_up = stack_4C;
			stick_down = stack_48;
			play_sound = stack_44;
			AimTargetSelectNearest(player, entity_record, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &player_2, &esi, &edi);
			eax = MEM32(esi + 0x1A8u);
			g_esp = g_esp + 0x1Cu;
			return eax;
		}
		esi = saved_entity;
		MEM16(esi + 0x1A4u) = 1u;
		MEM32(esi + 0x1A8u) = ecx;
		MEM32(eax + 0x1D8u) = vcGameTime;
		SoundPlayTargetSwitch();
		eax = MEM32(esi + 0x1A8u);
		g_esp = g_esp + 0x1Cu;
		return eax;
	}
	entity_2 = entity;
	MEM32(entity_2 + 0x1A8u) = edi;
	MEM16(entity_2 + 0x1A4u) = edi;
	eax = 0u;
	g_esp = g_esp + 0x1Cu;
	return eax;
}

/* When the controller of a watched player (MenuPlayer1PadWatched, MenuPlayer2PadWatched) is out, shows
   the screen that asks to reconnect it into its port and press START. */
uint32_t PlayerPadCheck(void)
{
	uint32_t arg2 = 0, arg2_2 = 0, arg3 = 0, buffer = 0, eax = 0, edx = 0, esi = 0, format = 0, ignored = 0, ignored_2 = 0, manager = 0, mode = 0, number = 0, parent = 0, port = 0, port_2 = 0, seconds = 0, text = 0;
	uint32_t stack = 0;

	eax = StringTableGet();
	esi = eax;
	if ((uint32_t)MenuPlayer1PadWatched != 0u)
	{
		port = PlayerPorts(0);
		vcPadIsOpen(port, &eax, &ignored);
		if (eax == 0u)
		{
			stack = PlayerPorts(0) + 1u;
			number = 0x7EEu;
			manager = esi;
			vcStringManagerGetText(manager, number, &eax, &ignored_2, &edx);
			format = eax;
			buffer = PlayerPadReconnectMessage_VA;
			arg2 = 1u;
			arg3 = stack;
			g_edx = edx;
			x86_call(crt_sprintf, 0x000358E6u, 4, buffer, format, arg2, arg3);
			edx = PlayerPorts(0);
			port_2 = edx;
			mode = 1u;
			seconds = 0u;
			arg2_2 = 3u;
			text = PlayerPadReconnectMessage_VA;
			parent = 0u;
			ScreenCreateTextObject(parent, text, arg2_2, seconds, mode, port_2, &eax, &ignored);
			return eax;
		}
	}
	eax = MenuPlayer2PadWatched;
	if (eax == 0u)
		return eax;
	port = PlayerPorts(1);
	vcPadIsOpen(port, &eax, &ignored);
	if (eax != 0u)
		return eax;
	stack = PlayerPorts(1) + 1u;
	number = 0x7EEu;
	manager = esi;
	vcStringManagerGetText(manager, number, &eax, &ignored_2, &edx);
	format = eax;
	buffer = PlayerPadReconnectMessage_VA;
	arg2 = 2u;
	arg3 = stack;
	g_edx = edx;
	x86_call(crt_sprintf, 0x0003592Cu, 4, buffer, format, arg2, arg3);
	edx = PlayerPorts(1);
	port_2 = edx;
	mode = 1u;
	seconds = 0u;
	arg2_2 = 3u;
	text = PlayerPadReconnectMessage_VA;
	parent = 0u;
	ScreenCreateTextObject(parent, text, arg2_2, seconds, mode, port_2, &eax, &ignored);
	return eax;
}

/* Sends the entity the player controls the message that asks for another mode: 0 battloid, 1 guardian, 2
   fighter, 3 sniper (VeritechBattloidChangeMode, VeritechGuardianChangeMode, VeritechFighterChangeMode
   answer it). */
void PlayerRequestModeChange(uint32_t ecx, uint32_t mode, uint32_t *p_eax, uint32_t *p_esi)
{
	uint32_t esi = *p_esi;
	uint32_t arg5 = 0, data = 0, data_size = 0, handle = 0, ignored = 0, ignored_2 = 0, message_id = 0, receiver = 0, sender = 0;
	uint32_t saved_mode = 0;

	g_esp = g_esp - 4u;
	saved_mode = mode;
	MEM32(g_esp) = ecx;
	if (esi != GameObjectLastHandle)
	{
		handle = esi;
		GameObjectFromHandle(handle, p_eax, &ignored, &ignored_2);
	}
	else
		*p_eax = GameObjectLastObject;
	data_size = 4u;
	data = g_esp;
	MEM32(g_esp) = saved_mode;
	receiver = MEM32(*p_eax + 0x44u);
	sender = esi;
	message_id = 0x3EDu;
	arg5 = MEM32(g_esp);
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, p_eax, &ignored, &ignored_2, &esi);
	g_esp = g_esp + 4u;
	*p_esi = esi;
}

/* Sets a player's view up for sniper mode (PlayerSetControls): the zoom at 0.3, the pitch from the
   model's node named by "GunEffectsText", the camera sound. */
void PlayerSniperEnter(uint32_t ebp, uint32_t player)
{
	uint32_t eax = 0, edi = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, fov = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, matrix = 0, matrix_2 = 0, model = 0, name = 0, object = 0, pitch = 0, position = 0, slot = 0, sound_handle = 0, time = 0;
	uint32_t t1 = 0;

	entity_handle = Player_entity_handle(player);
	g_esp = g_esp - 0x38u;
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	t1 = PlayerView_gun_text_slot(Player_view_VA(player));
	Player_sniper_zoom_BITS(player) = 0x3E99999Au;
	if (t1 == 0xFFFFFFFFu)
	{
		name = GunEffectsText_VA;
		model = Entity_model(entity_2);
		eax = ObjectFindEmbeddedChildIndex(model, name);
		PlayerView_gun_text_slot(Player_view_VA(player)) = eax;
	}
	position = g_esp + 8u;
	matrix_2 = g_esp + 0x14u;
	slot = PlayerView_gun_text_slot(Player_view_VA(player));
	model = Entity_model(entity_2);
	SceneObjectGetAttachedTransform(model, slot, matrix_2, position, &ignored_3, &ignored);
	pitch = g_esp;
	heading = g_esp + 4u;
	matrix = g_esp + 0x14u;
	MatrixGetHeadingPitch(matrix, heading, pitch);
	if (!(FLOAT_AT(g_esp) < -6e+01))
	{
		if (FLOAT_AT(g_esp) > 6e+01)
			MEM32(g_esp) = 0x42700000u;
	}
	else
		MEM32(g_esp) = 0xC2700000u;
	sound_handle = PlayerCameraSound;
	Player_sniper_pitch(player) = (float)x87_round(FLOAT_AT(g_esp) * 0.016666668f);
	SoundSlotPlayBuffer(sound_handle);
	edi = player + 0x50u;
	fov = float_to_bits((float)x87_round(65.0 - x87_round((double)Player_sniper_zoom(player) * 63.0)));
	object = edi;
	PlayerViewSetFieldOfView(object, fov, &ignored_3, &ebp);
	time = MEM32(g_esp);
	object = edi;
	PlayerViewSetGunTilt(object, time);
	Player_sniper_zoom_speed_BITS(player) = 0u;
	Player_sniper_pitch_speed_BITS(player) = 0u;
	Player_sniper_yaw_speed_BITS(player) = 0u;
	g_esp = g_esp + 0x38u;
}

/* Starts the camera's half-second turn into or out of the sniper view: finds the unit's "gun effects"
   node if the view has not yet and records the time and the duration. */
void PlayerViewStartSniperTurn(uint32_t player)
{
	uint32_t eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, model = 0, name = 0;

	entity_handle = Player_entity_handle(player);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
	}
	else
		entity = GameObjectLastObject;
	if ((uint32_t)PlayerView_gun_text_slot(Player_view_VA(player)) != 0xFFFFFFFFu)
	{
		MEM32(Player_view_VA(player) + 0x33Cu) = vcGameTime;
		MEM32(Player_view_VA(player) + 0x340u) = 0x1F4u;
		return;
	}
	name = GunEffectsText_VA;
	model = Entity_model(entity);
	eax = ObjectFindEmbeddedChildIndex(model, name);
	PlayerView_gun_text_slot(Player_view_VA(player)) = eax;
	MEM32(Player_view_VA(player) + 0x33Cu) = vcGameTime;
	MEM32(Player_view_VA(player) + 0x340u) = 0x1F4u;
}

/* Writes the 22 just-pressed flags of a pad (vcPad.pressed_left_x to pressed_back) into stats 0x46 to
   0x5B, counters the level's logic reads by number. */
uint32_t StatsSetPadPresses(uint32_t port)
{
	uint32_t count = 0, eax = 0, edi = 0, esi = 0, stat_index = 0, sum = 0;

	esi = 0x46u;
	edi = vcPad_pressed_left_x_VA(vcPads(port));
	do
	{
		count = MEM32(edi);
		sum = 0u;
		stat_index = esi;
		eax = StatsSetValue(stat_index, sum, count);
		esi++;
		edi += 4u;
	} while ((int32_t)esi <= 0x5B);
	return eax;
}

/* Within PlayerBoundsMargin of the level's ceiling with the nose up, or of its floor with the nose down,
   overrides the unit's pitch control to turn it back (capping its boost near the floor) and shows the
   HUD's boundary warning. */
uint32_t PlayerKeepInsideHeight(uint32_t entity)
{
	uint32_t controller = 0, eax = 0, ecx = 0, entity_2 = 0, ignored = 0, ignored_2 = 0, index = 0, object_handle = 0, player = 0, player_handle = 0, value = 0;
	double control_boost = 0, control_pitch = 0, f0 = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0, t7 = 0, t8 = 0;

	entity_2 = entity;
	player = Entity_flags(entity_2);
	if ((int8_t)(player >> 8) >= 0)
		ecx = entity;
	else
	{
		controller = Entity_controller(entity_2);
		if (controller != GameObjectLastHandle)
		{
			player_handle = controller;
			GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
			ecx = Player_hud(player);
		}
		else
		{
			player = GameObjectLastObject;
			ecx = Player_hud(player);
		}
	}
	f0 = (double)PlayerBoundsMargin;
	t1 = 0.0001f;
	eax = (player & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 <= t1)
		return eax;
	if (!((double)Entity_orientation(entity_2)[5] > -0.1f) || !(x87_round((double)LevelBox_max_y(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Entity_position(entity_2)[1]))
	{
		f0 = (double)Entity_orientation(entity_2)[5];
		t2 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (!(f0 < t2))
		{
			if (ecx != 0u)
			{
				value = 0u;
				index = 1u;
				object_handle = ecx;
				eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
			}
			return eax;
		}
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin);
		t3 = (double)Entity_position(entity_2)[1];
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (!(f0 >= t3))
		{
			if (ecx != 0u)
			{
				value = 0u;
				index = 1u;
				object_handle = ecx;
				eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
			}
			return eax;
		}
		if (!((double)Entity_position(entity_2)[1] <= (double)LevelBox_min_y(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(x87_round(1.0 - x87_round(x87_round((double)Entity_position(entity_2)[1] - (double)LevelBox_min_y(PlayerLevelBounds_VA)) / (double)PlayerBoundsMargin)) * 5.0);
			if (!(f0 > (double)Entity_control_pitch(entity_2)))
			{
				if (!((double)Entity_control_pitch(entity_2) > 1.0))
					f0 = (double)Entity_control_pitch(entity_2);
				else
					f0 = 1.0;
			}
			Entity_control_pitch(entity_2) = (float)f0;
		}
		else
			Entity_control_pitch_BITS(entity_2) = 0x3F800000u;
		control_boost = (double)Entity_control_boost(entity_2);
		t4 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(control_boost, t4, 0u);
		if (control_boost < t4)
		{
			f0 = 0.0f;
			Entity_control_boost(entity_2) = (float)f0;
			if (ecx == 0u)
				return eax;
			value = 1u;
			index = 1u;
			object_handle = ecx;
			eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
			return eax;
		}
		control_boost = (double)Entity_control_boost(entity_2);
		t5 = 0.3f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(control_boost, t5, 0u);
		if (!(control_boost > t5))
		{
			f0 = (double)Entity_control_boost(entity_2);
			Entity_control_boost(entity_2) = (float)f0;
			if (ecx == 0u)
				return eax;
			value = 1u;
			index = 1u;
			object_handle = ecx;
			eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
			return eax;
		}
		f0 = 0.3f;
		Entity_control_boost(entity_2) = (float)f0;
		if (ecx == 0u)
			return eax;
		value = 1u;
		index = 1u;
		object_handle = ecx;
		eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
		return eax;
	}
	f0 = (double)Entity_position(entity_2)[1];
	t6 = (double)LevelBox_max_y(PlayerLevelBounds_VA);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
	if (f0 >= t6)
	{
		Entity_control_pitch_BITS(entity_2) = 0xBF800000u;
		if (ecx == 0u)
			return eax;
		value = 1u;
		index = 1u;
		object_handle = ecx;
		eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
		return eax;
	}
	f0 = x87_round(1.0 - x87_round(x87_round((double)LevelBox_max_y(PlayerLevelBounds_VA) - (double)Entity_position(entity_2)[1]) / (double)PlayerBoundsMargin));
	control_pitch = (double)Entity_control_pitch(entity_2);
	t7 = -1.0;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(control_pitch, t7, 1u);
	if (!(control_pitch < t7))
	{
		f0 = x87_round(f0 * -5.0);
		t8 = (double)Entity_control_pitch(entity_2);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t8, 1u);
		if (!(f0 < t8))
			f0 = (double)Entity_control_pitch(entity_2);
	}
	else
		f0 = -1.0;
	Entity_control_pitch(entity_2) = (float)f0;
	if (ecx == 0u)
		return eax;
	value = 1u;
	index = 1u;
	object_handle = ecx;
	eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
	return eax;
}

/* Within PlayerBoundsMargin of the sides of the level's box, turns the unit back (overriding its turn,
   sideways and boost controls and stopping the ones that would carry it out) and shows the HUD's
   boundary warning, keeping the edges it is near in the Player's bounds_bits. */
uint32_t PlayerKeepInsideBounds(uint32_t player, uint32_t entity)
{
	uint32_t controller = 0, eax = 0, ebp = 0, edi = 0, edx = 0, entity_2 = 0, ignored = 0, ignored_2 = 0, index = 0, object_handle = 0, player_2 = 0, player_3 = 0, player_handle = 0, value = 0;
	uint32_t stack = 0, stack_1FFFF8 = 0, saved_player = 0;
	double control_forward = 0, f0 = 0, t1 = 0;

	saved_player = player;
	stack_1FFFF8 = entity;
	entity_2 = stack_1FFFF8;
	eax = Entity_flags(entity_2);
	ebp = 0u;
	edi = 0u;
	stack = 0x3F800000u;
	if ((int8_t)(eax >> 8) < 0)
	{
		controller = Entity_controller(entity_2);
		if (controller != GameObjectLastHandle)
		{
			player_handle = controller;
			GameObjectFromHandle(player_handle, &player_2, &ignored, &ignored_2);
		}
		else
			player_2 = GameObjectLastObject;
		eax = Player_hud(player_2);
		stack_1FFFF8 = eax;
	}
	f0 = (double)PlayerBoundsMargin;
	t1 = 0.0001f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 <= t1)
		return eax;
	player_3 = saved_player;
	if (!((double)Entity_orientation(entity_2)[2] > -0.1f) || !(x87_round((double)LevelBox_max_x(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Entity_position(entity_2)[0]))
	{
		eax = Player_bounds_bits(player_3);
		if ((eax & 2u) == 0u)
			eax &= ~2u;
		else
		{
			eax = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[2] < -0.9f)
				eax &= ~2u;
			else
				eax |= 2u;
		}
	}
	else
	{
		eax = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[2] < -0.9f)
			eax &= ~2u;
		else
			eax |= 2u;
	}
	Player_bounds_bits(player_3) = eax;
	if (!((double)Entity_orientation(entity_2)[2] < 0.1f) || !(x87_round((double)LevelBox_min_x(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Entity_position(entity_2)[0]))
	{
		eax = Player_bounds_bits(player_3);
		if ((eax & 1u) == 0u)
			eax &= ~1u;
		else
		{
			eax = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[2] > 0.9f)
				eax &= ~1u;
			else
				eax |= 1u;
		}
	}
	else
	{
		eax = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[2] > 0.9f)
			eax &= ~1u;
		else
			eax |= 1u;
	}
	Player_bounds_bits(player_3) = eax;
	if ((double)Entity_control_forward(entity_2) < -0.0001f)
	{
		if ((x87_round((double)LevelBox_min_z(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Entity_position(entity_2)[2] && (double)Entity_orientation(entity_2)[8] > 0.0f) || (x87_round((double)LevelBox_max_z(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Entity_position(entity_2)[2] && (double)Entity_orientation(entity_2)[8] < 0.0f))
		{
			Entity_control_forward_BITS(entity_2) = ebp;
			edi = 1u;
		}
		if ((x87_round((double)LevelBox_min_x(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Entity_position(entity_2)[0] && (double)Entity_orientation(entity_2)[2] > 0.0f) || (x87_round((double)LevelBox_max_x(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Entity_position(entity_2)[0] && (double)Entity_orientation(entity_2)[2] < 0.0f))
		{
			Entity_control_forward_BITS(entity_2) = ebp;
			edi = 1u;
		}
	}
	if (!((double)Entity_control_jetpack(entity_2) < -0.0001f))
	{
		if ((double)Entity_control_jetpack(entity_2) > 0.0001f && x87_round((double)LevelBox_max_y(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Entity_position(entity_2)[1])
		{
			Entity_control_jetpack_BITS(entity_2) = ebp;
			edi = 1u;
		}
	}
	else if (x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Entity_position(entity_2)[1])
	{
		Entity_control_jetpack_BITS(entity_2) = ebp;
		edi = 1u;
	}
	edx = 4u;
	if (!((double)Entity_orientation(entity_2)[8] < 0.1f) || !(x87_round((double)LevelBox_min_z(PlayerLevelBounds_VA) + (double)PlayerBoundsMargin) >= (double)Entity_position(entity_2)[2]))
	{
		eax = Player_bounds_bits(player_3);
		if ((edx & eax) == 0u)
			eax &= ~4u;
		else
		{
			eax = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[8] > 0.9f)
				eax &= ~4u;
			else
				eax |= edx;
		}
	}
	else
	{
		eax = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[8] > 0.9f)
			eax &= ~4u;
		else
			eax |= edx;
	}
	Player_bounds_bits(player_3) = eax;
	if (!((double)Entity_orientation(entity_2)[8] > -0.1f) || !(x87_round((double)LevelBox_max_z(PlayerLevelBounds_VA) - (double)PlayerBoundsMargin) <= (double)Entity_position(entity_2)[2]))
	{
		eax = Player_bounds_bits(player_3);
		if ((eax & 8u) == 0u)
			eax &= ~8u;
		else
		{
			eax = Player_bounds_bits(player_3);
			if ((double)Entity_orientation(entity_2)[8] < -0.9f)
				eax &= ~8u;
			else
				eax |= 8u;
		}
	}
	else
	{
		eax = Player_bounds_bits(player_3);
		if ((double)Entity_orientation(entity_2)[8] < -0.9f)
			eax &= ~8u;
		else
			eax |= 8u;
	}
	Player_bounds_bits(player_3) = eax;
	if ((eax & 2u) != 0u)
	{
		if ((double)Entity_orientation(entity_2)[8] > 0.0f)
			stack = 0xBF800000u;
		if (!((double)Entity_position(entity_2)[0] >= (double)LevelBox_max_x(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)LevelBox_max_x(PlayerLevelBounds_VA) - (double)Entity_position(entity_2)[0]) / (double)PlayerBoundsMargin));
			if (!(x87_float(stack) > 0.0f))
			{
				if (!((double)Entity_turn(entity_2) < -1.0))
				{
					f0 = x87_round(f0 * -5.0);
					if (!(f0 < (double)Entity_turn(entity_2)))
						f0 = (double)Entity_turn(entity_2);
				}
				else
					f0 = -1.0;
			}
			else
			{
				f0 = x87_round(f0 * 5.0);
				if (!(f0 > (double)Entity_turn(entity_2)))
				{
					if (!((double)Entity_turn(entity_2) > 1.0))
						f0 = (double)Entity_turn(entity_2);
					else
						f0 = 1.0;
				}
			}
		}
		else
			f0 = x87_round(x87_float(stack) * 5.0);
		Entity_turn(entity_2) = (float)f0;
		edi = 1u;
	}
	if ((MEM8(Player_bounds_bits_VA(player_3)) & 1u) != 0u)
	{
		if ((double)Entity_orientation(entity_2)[8] < 0.0f)
			stack = 0xBF800000u;
		if (!((double)Entity_position(entity_2)[0] <= (double)LevelBox_min_x(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)Entity_position(entity_2)[0] - (double)LevelBox_min_x(PlayerLevelBounds_VA)) / (double)PlayerBoundsMargin));
			if (!(x87_float(stack) > 0.0f))
			{
				if (!((double)Entity_turn(entity_2) < -1.0))
				{
					f0 = x87_round(f0 * -5.0);
					if (!(f0 < (double)Entity_turn(entity_2)))
						f0 = (double)Entity_turn(entity_2);
				}
				else
					f0 = -1.0;
			}
			else
			{
				f0 = x87_round(f0 * 5.0);
				if (!(f0 > (double)Entity_turn(entity_2)))
				{
					if (!((double)Entity_turn(entity_2) > 1.0))
						f0 = (double)Entity_turn(entity_2);
					else
						f0 = 1.0;
				}
			}
		}
		else
			f0 = x87_round(x87_float(stack) * 5.0);
		Entity_turn(entity_2) = (float)f0;
		edi = 1u;
	}
	if ((MEM8(Player_bounds_bits_VA(player_3)) & edx) != 0u)
	{
		if ((double)Entity_orientation(entity_2)[2] > 0.0f)
			stack = 0xBF800000u;
		if (!((double)Entity_position(entity_2)[2] <= (double)LevelBox_min_z(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)Entity_position(entity_2)[2] - (double)LevelBox_min_z(PlayerLevelBounds_VA)) / (double)PlayerBoundsMargin));
			if (!(x87_float(stack) > 0.0f))
			{
				if (!((double)Entity_turn(entity_2) < -1.0))
				{
					f0 = x87_round(f0 * -5.0);
					if (!(f0 < (double)Entity_turn(entity_2)))
						f0 = (double)Entity_turn(entity_2);
				}
				else
					f0 = -1.0;
			}
			else
			{
				f0 = x87_round(f0 * 5.0);
				if (!(f0 > (double)Entity_turn(entity_2)))
				{
					if (!((double)Entity_turn(entity_2) > 1.0))
						f0 = (double)Entity_turn(entity_2);
					else
						f0 = 1.0;
				}
			}
		}
		else
			f0 = x87_round(x87_float(stack) * 5.0);
		Entity_turn(entity_2) = (float)f0;
		edi = 1u;
	}
	if ((MEM8(Player_bounds_bits_VA(player_3)) & 8u) == 0u)
	{
		if (edi == ebp)
		{
			eax = stack_1FFFF8;
			if (eax != ebp)
			{
				value = ebp;
				index = ebp;
				object_handle = eax;
				eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
			}
			return eax;
		}
	}
	else
	{
		if ((double)Entity_orientation(entity_2)[2] < 0.0f)
			stack = 0xBF800000u;
		if (!((double)Entity_position(entity_2)[2] >= (double)LevelBox_max_z(PlayerLevelBounds_VA)))
		{
			f0 = x87_round(1.0 - x87_round(x87_round((double)LevelBox_max_z(PlayerLevelBounds_VA) - (double)Entity_position(entity_2)[2]) / (double)PlayerBoundsMargin));
			if (!(x87_float(stack) > 0.0f))
			{
				if (!((double)Entity_turn(entity_2) < -1.0))
				{
					f0 = x87_round(f0 * -5.0);
					if (!(f0 < (double)Entity_turn(entity_2)))
						f0 = (double)Entity_turn(entity_2);
					Entity_turn(entity_2) = (float)f0;
				}
				else
					Entity_turn(entity_2) = (float)-1.0;
			}
			else
			{
				f0 = x87_round(f0 * 5.0);
				if (f0 > (double)Entity_turn(entity_2))
					Entity_turn(entity_2) = (float)f0;
				else if (!((double)Entity_turn(entity_2) > 1.0))
				{
					f0 = (double)Entity_turn(entity_2);
					Entity_turn(entity_2) = (float)f0;
				}
				else
					Entity_turn(entity_2) = (float)1.0;
			}
		}
		else
			Entity_turn(entity_2) = (float)x87_round(x87_float(stack) * 5.0);
	}
	control_forward = (double)Entity_control_forward(entity_2);
	Entity_control_sideways_BITS(entity_2) = ebp;
	if (!(control_forward < 0.0f))
	{
		if (!((double)Entity_control_forward(entity_2) > 1.0))
			f0 = (double)Entity_control_forward(entity_2);
		else
			f0 = 1.0;
	}
	else
		f0 = 0.0f;
	Entity_control_forward(entity_2) = (float)f0;
	if ((double)Entity_control_boost(entity_2) < 0.0f)
	{
		f0 = 0.0f;
		eax = stack_1FFFF8;
		Entity_control_boost(entity_2) = (float)f0;
		if (eax == ebp)
			return eax;
		value = 1u;
		index = ebp;
		object_handle = eax;
		eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
		return eax;
	}
	if (!((double)Entity_control_boost(entity_2) > 0.3f))
	{
		f0 = (double)Entity_control_boost(entity_2);
		eax = stack_1FFFF8;
		Entity_control_boost(entity_2) = (float)f0;
		if (eax == ebp)
			return eax;
		value = 1u;
		index = ebp;
		object_handle = eax;
		eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
		return eax;
	}
	f0 = 0.3f;
	eax = stack_1FFFF8;
	Entity_control_boost(entity_2) = (float)f0;
	if (eax == ebp)
		return eax;
	value = 1u;
	index = ebp;
	object_handle = eax;
	eax = HUDScreenSetBoundaryWarning(object_handle, index, value);
	return eax;
}

/* Handles B in the modes that lock several targets: pressing it drops the locks, holding it adds one
   every 200 ms (EntityAcquireTarget), and letting it go pulls the entity's second trigger, so the
   missiles fire at them. */
void PlayerControlsReadSecondTrigger(uint32_t entity_handle, uint32_t player, uint32_t port, uint32_t *p_eax, uint32_t *p_lock_entity)
{
	uint32_t lock_entity = *p_lock_entity;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, handle = 0, ignored = 0, ignored_2 = 0, player_2 = 0, player_3 = 0;
	uint32_t stack = 0, saved_port = 0, saved_player = 0, stack_200000 = 0;
	double f0 = 0, t1 = 0;

	stack_200000 = entity_handle;
	saved_player = player;
	saved_port = port;
	ebp = stack_200000;
	edi = vcGameTime;
	if (ebp != GameObjectLastHandle)
	{
		handle = ebp;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
	}
	else
		eax = GameObjectLastObject;
	stack_200000 = eax;
	eax = Entity_flags(lock_entity);
	if ((eax & 4u) == 0u)
		eax &= ~0x18u;
	else
		eax &= ~8u;
	Entity_flags(lock_entity) = eax;
	ecx = ControllerItems_b(ControllerItemsDisabled_VA);
	if (ecx == 0u)
	{
		ebx = saved_port * 0x210u;
		if (MEM32(ebx + vcPad_pressed_b_VA(vcPads_VA)) == 0u)
		{
			player_3 = saved_player;
			if (FLOAT_AT(ebx + vcPad_b_VA(vcPads_VA)) == 0.0f || edi < Player_lock_on_time(player_3))
			{
				eax = MEM32(ebx + vcPad_released_b_VA(vcPads_VA));
				if (eax != 0u)
				{
					eax = MEM32(lock_entity + 4u) | 0x18u;
					MEM32(lock_entity + 4u) = eax;
					*p_eax = eax;
					*p_lock_entity = lock_entity;
					return;
				}
			}
			else
			{
				edi += 0xC8u;
				Player_lock_on_time(player_3) = edi;
				entity = lock_entity;
				player_2 = stack_200000;
				EntityAcquireTarget(player_2, entity, &eax, &ebx, &ebp, &lock_entity, &edi);
				ecx = ControllerItems_b(ControllerItemsDisabled_VA);
				if (ecx == 0u)
				{
					eax = MEM32(ebx + vcPad_released_b_VA(vcPads_VA));
					if (eax != 0u)
					{
						eax = MEM32(lock_entity + 4u) | 0x18u;
						MEM32(lock_entity + 4u) = eax;
						*p_eax = eax;
						*p_lock_entity = lock_entity;
						return;
					}
				}
			}
		}
		else
		{
			entity = lock_entity;
			eax = EntityLockOnKeepFirst(entity);
			player_3 = saved_player;
			Player_lock_on_time(player_3) = edi + 0xC8u;
			ecx = ControllerItems_b(ControllerItemsDisabled_VA);
			if (ecx == 0u)
			{
				if (FLOAT_AT(ebx + vcPad_b_VA(vcPads_VA)) == 0.0f || edi < Player_lock_on_time(player_3))
				{
					eax = MEM32(ebx + vcPad_released_b_VA(vcPads_VA));
					if (eax != 0u)
					{
						eax = MEM32(lock_entity + 4u) | 0x18u;
						MEM32(lock_entity + 4u) = eax;
						*p_eax = eax;
						*p_lock_entity = lock_entity;
						return;
					}
				}
				else
				{
					edi += 0xC8u;
					Player_lock_on_time(player_3) = edi;
					entity = lock_entity;
					player_2 = stack_200000;
					EntityAcquireTarget(player_2, entity, &eax, &ebx, &ebp, &lock_entity, &edi);
					ecx = ControllerItems_b(ControllerItemsDisabled_VA);
					if (ecx == 0u)
					{
						eax = MEM32(ebx + vcPad_released_b_VA(vcPads_VA));
						if (eax != 0u)
						{
							eax = MEM32(lock_entity + 4u) | 0x18u;
							MEM32(lock_entity + 4u) = eax;
							*p_eax = eax;
							*p_lock_entity = lock_entity;
							return;
						}
					}
				}
			}
		}
	}
	edx = 1u;
	if ((int16_t)MEM16(lock_entity + 0x1A4u) <= 1 || ecx != 0u)
	{
		*p_eax = eax;
		*p_lock_entity = lock_entity;
		return;
	}
	ecx = saved_port * 0x210u;
	if (FLOAT_AT(ecx + vcPad_b_VA(vcPads_VA)) != 0.0f)
		stack = 0u;
	else
	{
		eax = MEM32(ecx + vcPad_released_b_VA(vcPads_VA));
		stack = edx;
		if (eax != 0u)
		{
			stack = 0u;
			f0 = (double)(int32_t)stack;
			t1 = 0.0f;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
			if (f0 != t1)
			{
				entity = lock_entity;
				eax = EntityLockOnKeepFirst(entity);
			}
			*p_eax = eax;
			*p_lock_entity = lock_entity;
			return;
		}
	}
	f0 = (double)(int32_t)stack;
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 != t1)
	{
		entity = lock_entity;
		eax = EntityLockOnKeepFirst(entity);
	}
	*p_eax = eax;
	*p_lock_entity = lock_entity;
}

/* The sniper view's pad: the triggers zoom, the left stick looks up and down (ControlsInvertSniper) and
   turns the unit, more slowly the more it is zoomed in; X or B held charges the shot and letting go
   fires it with a random recoil; the lock-on buttons and the right stick choose a target and START
   pauses. Y, or sinking to 60 units over the level's floor, leaves the mode. */
uint32_t PlayerSniperControls(uint32_t player_handle)
{
	bool L_03E40F = false, L_03E415 = false, L_03E4B6 = false, L_03E5D0 = false;
	uint32_t eax = 0, ebp = 0, ebx = 0, ecx = 0, edx = 0, effect = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, entity_handle_2 = 0, entity_record = 0, entity_spec = 0, esi = 0, fov = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, intensity = 0, max_players = 0, object = 0, pad = 0, pad_port = 0, pause_flag = 0, play_sound = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, stick_down = 0, stick_left = 0, stick_right = 0, stick_up = 0, time = 0;
	uint32_t saved_ebp = 0, stack = 0, saved_eax = 0, stack_200000 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, hit_points = 0, sniper_zoom_speed = 0, turn = 0, t1 = 0, t2 = 0;

	stack_200000 = player_handle;
	player_handle_2 = stack_200000;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	entity_handle = Player_entity_handle(player_3);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_2 = entity;
	}
	else
		entity_2 = GameObjectLastObject;
	ebp = Player_pad(player_3);
	eax = vcGameTime;
	ecx = 0u;
	saved_ebp = ebp;
	saved_eax = eax;
	if (entity_2 != 0u)
	{
		hit_points = (double)Entity_hit_points(entity_2);
		t1 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return eax;
		ebp = ebp * 0x210u;
		Entity_control_forward_BITS(entity_2) = ecx;
		Entity_control_sideways_BITS(entity_2) = ecx;
		Entity_control_jetpack_BITS(entity_2) = ecx;
		stack_200000 = ebp;
		sniper_zoom_speed = (double)Player_sniper_zoom_speed(player_3);
		f1 = x87_round(x87_round(x87_round(x87_round(x87_round(fabs(x87_round(FLOAT_AT(ebp + vcPad_right_trigger_VA(vcPads_VA)) - FLOAT_AT(ebp + vcPad_left_trigger_VA(vcPads_VA)))) * FLOAT_AT(ebp + vcPad_right_trigger_VA(vcPads_VA))) - FLOAT_AT(ebp + vcPad_left_trigger_VA(vcPads_VA))) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.85f))) * 0.01f) + (double)Player_sniper_zoom_speed(player_3));
		Player_sniper_zoom_speed(player_3) = (float)f1;
		if (!(f1 < -0.15f))
		{
			if (f1 > 0.15f)
				f1 = 0.15f;
		}
		else
			f1 = -0.15f;
		Player_sniper_zoom_speed(player_3) = (float)f1;
		f1 = x87_round(f1 + (double)Player_sniper_zoom(player_3));
		Player_sniper_zoom(player_3) = (float)f1;
		if (!(f1 < 0.0f))
		{
			if (f1 > 1.0)
			{
				Player_sniper_zoom_speed(player_3) = (float)sniper_zoom_speed;
				Player_sniper_zoom_BITS(player_3) = 0x3F800000u;
			}
		}
		else
		{
			Player_sniper_zoom_BITS(player_3) = ecx;
			Player_sniper_zoom_speed(player_3) = (float)sniper_zoom_speed;
		}
		f0 = x87_round((double)Player_sniper_zoom_speed(player_3) * 0.7f);
		Player_sniper_zoom_speed(player_3) = (float)f0;
		if (fabs(f0) < 0.0001f)
			Player_sniper_zoom_speed_BITS(player_3) = ecx;
		ebx = player_3 + 0x50u;
		fov = float_to_bits((float)x87_round(65.0 - x87_round((double)Player_sniper_zoom(player_3) * 63.0)));
		object = ebx;
		PlayerViewSetFieldOfView(object, fov, &ignored_3, &ebp);
		f0 = x87_round(fabs(FLOAT_AT(ebp + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ebp + vcPad_left_y_VA(vcPads_VA)));
		if ((uint32_t)ControlsInvertSniper != 0u)
			f0 = -f0;
		ecx = Player_sniper_pitch_speed_BITS(player_3);
		stack = ecx;
		f0 = x87_round(x87_round(x87_round(f0 * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.975f))) * 0.007f) + (double)Player_sniper_pitch_speed(player_3));
		Player_sniper_pitch_speed(player_3) = (float)f0;
		if (!(f0 < -0.07f))
		{
			if (f0 > 0.07f)
				f0 = 0.07f;
		}
		else
			f0 = -0.07f;
		Player_sniper_pitch_speed(player_3) = (float)f0;
		Player_sniper_pitch(player_3) = (float)x87_round(x87_round((double)Player_sniper_pitch(player_3) - f0) + (double)Player_sniper_recoil_pitch(player_3));
		if (!(fabs((double)Player_sniper_recoil_pitch(player_3)) < 0.0001f))
			Player_sniper_recoil_pitch(player_3) = (float)x87_round((double)Player_sniper_recoil_decay(player_3) * (double)Player_sniper_recoil_pitch(player_3));
		else
			Player_sniper_recoil_pitch_BITS(player_3) = 0u;
		if (!((double)Player_sniper_pitch(player_3) < -1.0))
		{
			if ((double)Player_sniper_pitch(player_3) > 1.0)
			{
				Player_sniper_pitch_speed_BITS(player_3) = stack;
				Player_sniper_pitch_BITS(player_3) = 0x3F800000u;
			}
		}
		else
		{
			Player_sniper_pitch_speed_BITS(player_3) = stack;
			Player_sniper_pitch_BITS(player_3) = 0xBF800000u;
		}
		f0 = x87_round((double)Player_sniper_pitch_speed(player_3) * 0.7f);
		Player_sniper_pitch_speed(player_3) = (float)f0;
		if (fabs(f0) < 0.0001f)
			Player_sniper_pitch_speed_BITS(player_3) = 0u;
		time = float_to_bits((float)x87_round((double)Player_sniper_pitch(player_3) * 6e+01));
		object = ebx;
		PlayerViewSetGunTilt(object, time);
		turn = (double)Entity_turn(entity_2);
		f1 = x87_round(x87_round(x87_round(x87_round(fabs(FLOAT_AT(ebp + vcPads_VA)) * FLOAT_AT(ebp + vcPads_VA)) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.975f))) * 0.1f) + (double)Player_sniper_yaw_speed(player_3));
		Player_sniper_yaw_speed(player_3) = (float)f1;
		if (!(f1 < -0.5))
		{
			if (f1 > 0.5)
				f1 = 0.5;
		}
		else
			f1 = -0.5;
		Player_sniper_yaw_speed(player_3) = (float)f1;
		ebx = 0u;
		f1 = x87_round(f1 + (double)Entity_turn(entity_2));
		Entity_turn(entity_2) = (float)f1;
		Entity_turn(entity_2) = (float)x87_round(f1 + (double)Player_sniper_recoil_yaw(player_3));
		if (!(fabs((double)Player_sniper_recoil_yaw(player_3)) < 0.0001f))
			Player_sniper_recoil_yaw(player_3) = (float)x87_round((double)Player_sniper_recoil_decay(player_3) * (double)Player_sniper_recoil_yaw(player_3));
		else
			Player_sniper_recoil_yaw_BITS(player_3) = ebx;
		if (!((double)Entity_turn(entity_2) < -1.0))
		{
			if ((double)Entity_turn(entity_2) > 1.0)
			{
				Player_sniper_yaw_speed(player_3) = (float)turn;
				Entity_turn_BITS(entity_2) = 0x3F800000u;
			}
		}
		else
		{
			Player_sniper_yaw_speed(player_3) = (float)turn;
			Entity_turn_BITS(entity_2) = 0xBF800000u;
		}
		f0 = x87_round((double)Player_sniper_yaw_speed(player_3) * 0.65f);
		Player_sniper_yaw_speed(player_3) = (float)f0;
		if (fabs(f0) < 0.0001f)
			Player_sniper_yaw_speed_BITS(player_3) = ebx;
		f0 = x87_round((double)Entity_turn(entity_2) * 0.65f);
		Entity_turn(entity_2) = (float)f0;
		if (fabs(f0) < 0.0001f)
			Entity_turn_BITS(entity_2) = ebx;
		if ((ControllerItems_x(ControllerItemsDisabled_VA) != ebx || !(FLOAT_AT(ebp + vcPad_x_VA(vcPads_VA)) > 0.0f)) && (ControllerItems_b(ControllerItemsDisabled_VA) != ebx || !(FLOAT_AT(ebp + vcPad_b_VA(vcPads_VA)) > 0.0f)))
		{
			if ((double)Entity_sniper_charge(entity_2) > 0.0f)
			{
				Entity_flags(entity_2) |= 0x14u;
				g_ecx = ecx;
				x86_call(vcRandomUnit_entry, 0x0003E259u, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				stack = 0x3F800000u;
				if (!(f0_2 >= 0.5))
					stack = 0xBF800000u;
				x86_call(vcRandomUnit_entry, 0x0003E27Bu, 0);
				ecx = g_ecx;
				f0_2 = x87_pop();
				entity_spec = Entity_spec(entity_2);
				Player_sniper_recoil_pitch(player_3) = (float)x87_round(x87_round(x87_round(x87_round(x87_round(f0_2 * x87_round((double)Entity_sniper_charge(entity_2) / FLOAT_AT(EntitySpec_gun_ammo(entity_spec)))) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.9f))) * 0.01f) + 0.001f) * x87_float(stack));
				g_ecx = entity_spec;
				x86_call(vcRandomUnit_entry, 0x0003E2B9u, 0);
				entity_spec = g_ecx;
				f0_2 = x87_pop();
				stack = 0x3F800000u;
				if (!(f0_2 >= 0.5))
					stack = 0xBF800000u;
				x86_call(vcRandomUnit_entry, 0x0003E2DBu, 0);
				entity_spec = g_ecx;
				f0_2 = x87_pop();
				Player_sniper_recoil_yaw(player_3) = (float)x87_round(x87_round(x87_round(x87_round(x87_round(f0_2 * x87_round((double)Entity_sniper_charge(entity_2) / FLOAT_AT(EntitySpec_gun_ammo(Entity_spec(entity_2))))) * x87_round(1.0 - x87_round((double)Player_sniper_zoom(player_3) * 0.9f))) * 0.2f) + 0.005f) * x87_float(stack));
				Player_sniper_recoil_decay(player_3) = (float)x87_round(x87_round((double)Player_sniper_zoom(player_3) * 0.1f) + 0.6f);
			}
		}
		else
		{
			f0 = x87_round((double)Entity_sniper_charge(entity_2) + 0.65999997f);
			Entity_sniper_charge(entity_2) = (float)f0;
			if (f0 > (double)Entity_gun_ammo(entity_2))
				Entity_sniper_charge_BITS(entity_2) = Entity_gun_ammo_BITS(entity_2);
			intensity = x87_ftol(x87_round(x87_round((double)Entity_sniper_charge(entity_2) / FLOAT_AT(EntitySpec_gun_ammo(Entity_spec(entity_2)))) * 255.0));
			effect = 0xFu;
			pad = Player_pad(player_3);
			vcPadRumbleStart(pad, effect, intensity, &ignored_3, &ignored);
		}
		if (ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == ebx)
		{
			if (FLOAT_AT(ebp + vcPad_white_VA(vcPads_VA)) > 0.0f || FLOAT_AT(ebp + vcPad_black_VA(vcPads_VA)) > 0.0f)
				stack = 1u;
			else
			{
				stack = ebx;
				if (FLOAT_AT(ebp + vcPad_right_thumb_VA(vcPads_VA)) > 0.0f)
					stack = 1u;
			}
			L_03E40F = !((double)(int32_t)stack > 0.0f);
			if (!L_03E40F)
			{
				ebx = saved_eax;
				if (ebx - PlayerSniperLockOnButtonTime <= 0xC8u)
				{
					ebx = 0u;
					L_03E4B6 = true;
				}
				if (!L_03E4B6)
				{
					entity_3 = entity_2;
					player_2 = player_3;
					PlayerUpdateLockOnTarget(player_2, entity_3);
					PlayerSniperLockOnButtonTime = ebx;
					ebx = 0u;
					L_03E415 = true;
				}
			}
		}
		if (L_03E40F || !L_03E4B6)
		{
			if (L_03E40F || !L_03E415)
				PlayerSniperLockOnButtonTime = ebx;
		}
		if (L_03E4B6 || ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == ebx)
		{
			if (fabs(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA))) > 0.5 || fabs(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA))) > 0.5)
			{
				L_03E5D0 = Player_lock_stick_held(player_3) != ebx;
				if (!L_03E5D0)
				{
					entity_3 = entity_2;
					eax = EntityLockOnIsEnabled(entity_3);
					if (eax != 0u)
					{
						ebx = ControllerItems_right_stick(ControllerItemsDisabled_VA);
						edx = 0u;
						if (ebx != 0u || !(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
						{
							stack = edx;
							if (ebx != edx)
							{
								ecx = 0u;
								if (ebx != 0u)
									eax = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax = 0u;
								else
									eax = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								if (ebx != edx)
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
							else
							{
								edx = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
						}
						else
						{
							stack = 1u;
							if (!(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								if (ebx != edx)
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
							else
							{
								edx = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
						}
						ebx = stack;
						play_sound = 1u;
						stick_down = ebx;
						stick_up = edx;
						stick_right = ecx;
						stick_left = eax;
						entity_3 = entity_2;
						player_2 = player_3;
						AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored_3, &ebx, &ebp, &player_3, &entity_2);
						MEM32(player_3 + 0x3A4u) = 1u;
						MEM32(player_3 + 0x3A8u) = saved_eax;
						MEM32(player_3 + 0x3ACu) = 0x1F4u;
						ebx = 0u;
					}
					L_03E5D0 = MEM32(player_3 + 0x3A4u) != ebx;
				}
				if (L_03E5D0)
				{
					if (MEM32(player_3 + 0x3ACu) < saved_eax - MEM32(player_3 + 0x3A8u))
					{
						ebx = ControllerItems_right_stick(ControllerItemsDisabled_VA);
						if (ebx != 0u || !(FLOAT_AT(stack_200000 + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
						{
							ebp = 0u;
							if (ebx != 0u)
							{
								edx = 0u;
								if (ebx != 0u)
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
							else if (!(FLOAT_AT(stack_200000 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								edx = 0u;
								if (ebx != 0u)
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
							else
							{
								edx = 1u;
								if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
						}
						else
						{
							ebp = 1u;
							if (!(FLOAT_AT(stack_200000 + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
							{
								edx = 0u;
								if (ebx != 0u)
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
							else
							{
								edx = 1u;
								if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
								{
									ecx = 0u;
									if (ebx != 0u)
										eax = 0u;
									else if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
								else
								{
									ecx = 1u;
									if (!(FLOAT_AT(stack_200000 + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
										eax = 0u;
									else
										eax = 1u;
								}
							}
						}
						play_sound = 1u;
						stick_down = ebp;
						stick_up = edx;
						stick_right = ecx;
						stick_left = eax;
						entity_record = entity_2;
						player_2 = player_3;
						AimTargetSelectNearest(player_2, entity_record, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored_3, &ebx, &ebp, &player_3, &entity_2);
						MEM32(player_3 + 0x3A8u) = saved_eax;
						MEM32(player_3 + 0x3ACu) = 0x1F4u;
					}
				}
			}
			else
				Player_lock_stick_held(player_3) = ebx;
		}
		else
			Player_lock_stick_held(player_3) = ebx;
		esi = stack_200000;
		if (MEM32(esi + vcPad_pressed_start_VA(vcPads_VA)) != 0u)
		{
			eax = GameIsPaused();
			if (eax == 0u)
			{
				eax = GameplayLevelIsOn();
				if (eax == 0u)
				{
					max_players = eax;
					pad_port = saved_ebp;
					pause_flag = 1u;
					GameSetPaused(pause_flag, pad_port, max_players, &ignored_3, &ignored_2);
				}
			}
		}
		eax = ControllerItems_y(ControllerItemsDisabled_VA);
		if (eax != 0u)
			stack_200000 = 0u;
		else
		{
			eax = MEM32(esi + vcPad_pressed_y_VA(vcPads_VA));
			stack_200000 = 1u;
			if (eax == 0u)
			{
				stack_200000 = 0u;
				ecx = 0x20u;
				if ((double)(int32_t)stack_200000 > 0.0f)
					MEM32(entity_2 + 4u) = MEM32(entity_2 + 4u) | ecx;
				f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
				t2 = FLOAT_AT(entity_2 + 0xCu);
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
				if (f0 >= t2)
					MEM32(entity_2 + 4u) = MEM32(entity_2 + 4u) | ecx;
				return eax;
			}
		}
		ecx = 0x20u;
		if ((double)(int32_t)stack_200000 > 0.0f)
			MEM32(entity_2 + 4u) = MEM32(entity_2 + 4u) | ecx;
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t2 = FLOAT_AT(entity_2 + 0xCu);
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 >= t2)
			MEM32(entity_2 + 4u) = MEM32(entity_2 + 4u) | ecx;
	}
	return eax;
}

/* Reads an object of the Player type from a file (GameObjectLoad). Hands back its handle. */
uint32_t Player_Load(uint32_t file, uint32_t type, uint32_t version)
{
	uint32_t eax = 0, file_2 = 0, ignored = 0, ignored_2 = 0, player = 0, player_2 = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, to = 0, version_2 = 0;

	version_2 = version;
	file_2 = file;
	file = file_2;
	player_handle_2 = PlayerCreateFromFile(file, type);
	player_handle_3 = player_handle_2;
	if (player_handle_3 == 0u)
		return player_handle_2;
	if ((int32_t)version_2 < 1)
	{
		player_handle_2 = player_handle_3;
		return player_handle_2;
	}
	if (player_handle_3 != GameObjectLastHandle)
	{
		player_handle = player_handle_3;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	to = player_2 + 0x3F0u;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0003E70Bu, 2, file, to);
	ignored_2 = g_edx;
	to = player_2 + 0x3ECu;
	file = file_2;
	x86_call(vcFileReadU32_entry, 0x0003E718u, 2, file, to);
	ignored_2 = g_edx;
	if ((int32_t)version_2 >= 2)
	{
		to = player_2 + 0x3F4u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0003E72Du, 2, file, to);
		ignored_2 = g_edx;
	}
	eax = GameplayLevelIsOn();
	if (eax != 0u)
		Player_pad(player_2) += 4u;
	if ((int32_t)version_2 > 2)
	{
		to = player_2 + 0x3F8u;
		file = file_2;
		x86_call(vcFileReadU32_entry, 0x0003E74Fu, 2, file, to);
		ignored_2 = g_edx;
		player_handle_2 = player_handle_3;
		return player_handle_2;
	}
	Player_start_speed_BITS(player_2) = 0u;
	player_handle_2 = player_handle_3;
	return player_handle_2;
}

/* The Player type's first use (GameObjectTypeUse): gets what its objects share. */
uint32_t Player_Startup(void)
{
	uint32_t count = 0, eax = 0, list = 0, range_max = 0, range_min = 0, snd_name = 0, snd_name_2 = 0;

	snd_name = CameraWavText_VA;
	eax = ObjectCreateFromDefinition(snd_name);
	snd_name = ClickWavText_VA;
	PlayerCameraSound = eax;
	eax = ObjectCreateFromDefinition(snd_name);
	range_max = 0x43480000u;
	range_min = 0x42C80000u;
	snd_name_2 = PlayerDisabledControlClickWavText_VA;
	count = 8u;
	list = PlayerDisabledControlSounds_VA;
	PlayerClickSound = eax;
	vcObjectListCreate(list, count, snd_name_2, range_min, range_max);
	range_max = 0x447A0000u;
	range_min = 0x43FA0000u;
	snd_name_2 = PlayerNoAmmoClickWavText_VA;
	count = 2u;
	list = PlayerNoAmmoSounds_VA;
	eax = vcObjectListCreate(list, count, snd_name_2, range_min, range_max);
	LevelBox_min_x_BITS(PlayerLevelBounds_VA) = 0xC7435000u;
	LevelBox_min_y_BITS(PlayerLevelBounds_VA) = 0xC7435000u;
	LevelBox_min_z_BITS(PlayerLevelBounds_VA) = 0xC7435000u;
	LevelBox_max_x_BITS(PlayerLevelBounds_VA) = 0x47435000u;
	LevelBox_max_y_BITS(PlayerLevelBounds_VA) = 0x47435000u;
	LevelBox_max_z_BITS(PlayerLevelBounds_VA) = 0x47435000u;
	return eax;
}

/* The Player type's last release (GameObjectTypeRelease): lets go of what its objects share. */
uint32_t Player_Shutdown(void)
{
	uint32_t eax = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0;

	handle = PlayerCameraSound;
	x86_call(vcObjectRelease_entry, 0x0003E81Bu, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = PlayerSpareSound;
	PlayerCameraSound = 0u;
	x86_call(vcObjectRelease_entry, 0x0003E831u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	handle = PlayerClickSound;
	PlayerSpareSound = 0u;
	x86_call(vcObjectRelease_entry, 0x0003E847u, 1, handle);
	ignored = g_eax;
	ignored_2 = g_ecx;
	ignored_3 = g_edx;
	list = PlayerNoAmmoSounds_VA;
	PlayerClickSound = 0u;
	vcObjectListRelease(list);
	list = PlayerDisabledControlSounds_VA;
	eax = vcObjectListRelease(list);
	return eax;
}

/* Not a function: the return of Player_Shutdown, which the disassembler cut off as a function of its
   own: a lone ret. Nothing calls it. */
uint32_t Player_ShutdownReturn(uint32_t eax)
{
	return eax;
}

/* What a player's object has from its level: the number of the Entity type it starts as (+0x3EC) and the
   mode it asks for (+0x3F0) PlayerSetupUnit makes it with and PlayerRespawnUnit reads; with a demo
   playing or GameplayLevelIsOn set it is the VF-1J (0x1C). */
uint32_t PlayerGetStartingUnit(uint32_t player_handle, uint32_t unit_type, uint32_t mode)
{
	uint32_t eax = 0, esi = 0, ignored = 0, ignored_2 = 0, player = 0, player_handle_2 = 0;
	uint32_t saved_mode = 0, saved_unit_type = 0;

	saved_unit_type = unit_type;
	saved_mode = mode;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	esi = saved_unit_type;
	MEM32(esi) = Player_start_unit(player);
	MEM32(saved_mode) = Player_start_mode(player);
	eax = GameplayLevelIsOn();
	if (eax == 0u)
	{
		eax = DemoPlaybackIsActive();
		if (eax != 0u)
			MEM32(esi) = 0x1Cu;
		return eax;
	}
	MEM32(esi) = 0x1Cu;
	return eax;
}

/* A Player's start speed (its +0x3F8, read from the level's file): the fraction of its top speed its
   unit starts moving at; PlayerSetupUnit stores it in the unit's launch_speed. */
double PlayerGetStartSpeed(uint32_t player_handle)
{
	uint32_t ignored = 0, ignored_2 = 0, player = 0, player_handle_2 = 0;
	double start_speed = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		start_speed = (double)Player_start_speed(player);
		return start_speed;
	}
	start_speed = (double)Player_start_speed(GameObjectLastObject);
	return start_speed;
}

/* Reads the buttons every mode shares for a unit that is alive: the d-pad asks for battloid, guardian or
   fighter (with the sumo pack the request waits half a second for Y to confirm it), X and B hold the
   entity's first and second trigger, Y asks for the special action, white, black, the right stick
   pressed or tilted choose a locked target and START pauses; a button the level switched off plays a
   click. It leaves the movement controls at zero for the caller to fill. */
uint32_t PlayerControlsReadButtons(uint32_t eax, uint32_t ecx, uint32_t entity_record)
{
	bool L_03EEA4 = false, L_03EEAA = false, L_03EEB6 = false, L_03EFDB = false;
	uint32_t controls = 0, eax_2 = 0, ebp = 0, ebx = 0, ecx_2 = 0, edi = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, esi = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, list = 0, max_players = 0, mode = 0, pad_port = 0, pause_flag = 0, play_sound = 0, player = 0, player_2 = 0, port = 0, position = 0, sound_handle = 0, stick_down = 0, stick_left = 0, stick_right = 0, stick_up = 0;
	uint32_t stack = 0, saved_edx = 0, saved_ecx = 0, stack_20 = 0, saved_entity_record = 0;
	double f0 = 0, hit_points = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	saved_entity_record = entity_record;
	edx = vcGameTime;
	entity = entity_record;
	hit_points = (double)Entity_hit_points(entity);
	t1 = 0.0f;
	player = eax;
	esi = ecx;
	ecx_2 = Player_pad(player);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
	saved_ecx = ecx_2;
	saved_edx = edx;
	if (hit_points <= t1)
		return eax;
	controls = Player_controls(player);
	if (controls == 6u || controls == 8u)
	{
		ebp = 0u;
		if ((uint32_t)PlayerModeRequestPending != 0u)
		{
			if (edx < PlayerModeRequestTime)
			{
				if (ControllerItems_y(ControllerItemsDisabled_VA) != ebp)
					stack = ebp;
				else
				{
					stack = 1u;
					if (vcPad_pressed_y(vcPads(ecx_2)) == ebp)
						stack = ebp;
				}
				if ((double)(int32_t)stack > 0.0f)
				{
					stack_20 = PlayerModeRequestMode;
					mode = stack_20;
					PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
					ecx_2 = saved_ecx;
				}
			}
			else
				PlayerModeRequestPending = ebp;
		}
		else if (ControllerItems_dpad_left(ControllerItemsDisabled_VA) != ebp || vcPad_pressed_left(vcPads(ecx_2)) == ebp)
		{
			if (ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) != ebp)
			{
				if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == ebp && vcPad_pressed_right(vcPads(ecx_2)) != ebp)
				{
					PlayerModeRequestPending = 1u;
					PlayerModeRequestTime = edx + 0x1F4u;
					PlayerModeRequestMode = 2u;
				}
			}
			else
			{
				eax_2 = ecx_2 * 0x210u;
				if (MEM32(eax_2 + vcPad_pressed_up_VA(vcPads_VA)) == ebp)
				{
					if (MEM32(eax_2 + vcPad_pressed_down_VA(vcPads_VA)) == ebp)
					{
						if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == ebp && vcPad_pressed_right(vcPads(ecx_2)) != ebp)
						{
							PlayerModeRequestPending = 1u;
							PlayerModeRequestTime = edx + 0x1F4u;
							PlayerModeRequestMode = 2u;
						}
					}
					else
					{
						PlayerModeRequestPending = 1u;
						PlayerModeRequestTime = edx + 0x1F4u;
						PlayerModeRequestMode = 1u;
						Entity_control_forward_BITS(entity) = ebp;
					}
				}
				else
				{
					PlayerModeRequestPending = 1u;
					PlayerModeRequestTime = edx + 0x1F4u;
					PlayerModeRequestMode = 1u;
					Entity_control_forward_BITS(entity) = 0x3F800000u;
				}
			}
		}
		else
		{
			PlayerModeRequestPending = 1u;
			PlayerModeRequestTime = edx + 0x1F4u;
			PlayerModeRequestMode = ebp;
		}
	}
	else
	{
		ebp = 0u;
		if (ControllerItems_dpad_left(ControllerItemsDisabled_VA) != 0u || vcPad_pressed_left(vcPads(ecx_2)) == ebp)
		{
			if (ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) != ebp)
			{
				if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == ebp && vcPad_pressed_right(vcPads(ecx_2)) != ebp)
				{
					stack_20 = 2u;
					mode = stack_20;
					PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
					ecx_2 = saved_ecx;
				}
			}
			else
			{
				eax_2 = ecx_2 * 0x210u;
				if (MEM32(eax_2 + vcPad_pressed_up_VA(vcPads_VA)) == ebp)
				{
					if (MEM32(eax_2 + vcPad_pressed_down_VA(vcPads_VA)) == ebp)
					{
						if (ControllerItems_dpad_right(ControllerItemsDisabled_VA) == ebp && vcPad_pressed_right(vcPads(ecx_2)) != ebp)
						{
							stack_20 = 2u;
							mode = stack_20;
							PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
							ecx_2 = saved_ecx;
						}
					}
					else
					{
						Entity_control_forward_BITS(entity) = ebp;
						stack_20 = 1u;
						mode = stack_20;
						PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
						ecx_2 = saved_ecx;
					}
				}
				else
				{
					Entity_control_forward_BITS(entity) = 0x3F800000u;
					stack_20 = 1u;
					mode = stack_20;
					PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
					ecx_2 = saved_ecx;
				}
			}
		}
		else
		{
			stack_20 = ebp;
			mode = stack_20;
			PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
			ecx_2 = saved_ecx;
		}
	}
	if (ControllerItems_x(ControllerItemsDisabled_VA) == ebp && (double)vcPad_x(vcPads(ecx_2)) > 0.0f)
		Entity_flags(entity) |= 0x14u;
	if (ControllerItems_b(ControllerItemsDisabled_VA) == ebp && (double)vcPad_b(vcPads(ecx_2)) > 0.0f)
		Entity_flags(entity) |= 0x18u;
	if (ControllerItems_y(ControllerItemsDisabled_VA) != ebp)
		stack = ebp;
	else
	{
		stack = 1u;
		if (vcPad_pressed_y(vcPads(ecx_2)) == ebp)
			stack = ebp;
	}
	if ((double)(int32_t)stack > 0.0f)
	{
		controls = Player_controls(player);
		if (controls == 6u || controls == 8u)
		{
			if ((uint32_t)PlayerModeRequestPending == ebp)
			{
				mode = 3u;
				PlayerRequestModeChange(ecx_2, mode, &ignored, &esi);
				ecx_2 = saved_ecx;
			}
		}
		else if (Entity_carried(entity) == ebp)
		{
			Entity_flags(entity) |= 0x20u;
			ecx_2 = saved_ecx;
		}
		else
		{
			entity_2 = entity;
			eax_2 = VeritechGuardianCanPutDown(entity_2);
			if (eax_2 != 0u)
			{
				Entity_flags(entity) |= 0x20u;
				ecx_2 = saved_ecx;
			}
			else
			{
				sound_handle = PlayerClickSound;
				SoundSlotPlayObject(sound_handle, &ignored, &ignored_2);
				ecx_2 = saved_ecx;
			}
		}
	}
	if (ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == ebp)
	{
		ecx_2 = ecx_2 * 0x210u;
		if (FLOAT_AT(ecx_2 + vcPad_white_VA(vcPads_VA)) > 0.0f || FLOAT_AT(ecx_2 + vcPad_black_VA(vcPads_VA)) > 0.0f)
			stack = 1u;
		else
		{
			stack = ebp;
			if (FLOAT_AT(ecx_2 + vcPad_right_thumb_VA(vcPads_VA)) > 0.0f)
				stack = 1u;
		}
		L_03EEA4 = !((double)(int32_t)stack > 0.0f);
		if (!L_03EEA4)
		{
			L_03EEB6 = saved_edx - PlayerLockOnButtonTime <= 0xC8u;
			if (!L_03EEB6)
			{
				entity_3 = entity;
				player_2 = player;
				PlayerUpdateLockOnTarget(player_2, entity_3);
				PlayerLockOnButtonTime = saved_edx;
				L_03EEAA = true;
			}
		}
	}
	if (L_03EEA4 || !L_03EEB6)
	{
		if (L_03EEA4 || !L_03EEAA)
			PlayerLockOnButtonTime = ebp;
	}
	if (!L_03EEB6 && ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) != ebp)
		Player_lock_stick_held(player) = 0u;
	else
	{
		ebp = saved_ecx * 0x210u;
		if (fabs(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA))) > 0.5 || fabs(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA))) > 0.5)
		{
			L_03EFDB = Player_lock_stick_held(player) != 0u;
			if (!L_03EFDB)
			{
				entity_3 = entity;
				eax_2 = EntityLockOnIsEnabled(entity_3);
				if (eax_2 != 0u)
				{
					esi = ControllerItems_right_stick(ControllerItemsDisabled_VA);
					if (esi != 0u || !(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
					{
						ebx = 0u;
						if (esi != 0u)
						{
							edx = 0u;
							if (esi != 0u)
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
						else if (!(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							edx = 0u;
							if (esi != 0u)
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
						else
						{
							edx = 1u;
							if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
					}
					else
					{
						ebx = 1u;
						if (!(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							edx = 0u;
							if (esi != 0u)
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
						else
						{
							edx = 1u;
							if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
					}
					play_sound = 1u;
					stick_down = ebx;
					stick_up = edx;
					stick_right = ecx_2;
					stick_left = eax_2;
					entity_3 = saved_entity_record;
					player_2 = player;
					AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &ebp, &esi, &player);
					entity = saved_entity_record;
					MEM32(player + 0x3A4u) = 1u;
					MEM32(player + 0x3A8u) = saved_edx;
					MEM32(player + 0x3ACu) = 0x1F4u;
				}
				L_03EFDB = MEM32(player + 0x3A4u) != 0u;
			}
			if (L_03EFDB)
			{
				if (MEM32(player + 0x3ACu) < saved_edx - MEM32(player + 0x3A8u))
				{
					esi = ControllerItems_right_stick(ControllerItemsDisabled_VA);
					if (esi != 0u || !(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
					{
						ebx = 0u;
						if (esi != 0u)
						{
							edx = 0u;
							if (esi != 0u)
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
						else if (!(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							edx = 0u;
							if (esi != 0u)
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
						else
						{
							edx = 1u;
							if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
					}
					else
					{
						ebx = 1u;
						if (!(FLOAT_AT(ebp + vcPad_right_y_VA(vcPads_VA)) > 0.0f))
						{
							edx = 0u;
							if (esi != 0u)
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
						else
						{
							edx = 1u;
							if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) > 0.0f))
							{
								ecx_2 = 0u;
								if (esi != 0u)
									eax_2 = 0u;
								else if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
							else
							{
								ecx_2 = 1u;
								if (!(FLOAT_AT(ebp + vcPad_right_x_VA(vcPads_VA)) < 0.0f))
									eax_2 = 0u;
								else
									eax_2 = 1u;
							}
						}
					}
					play_sound = 1u;
					stick_down = ebx;
					stick_up = edx;
					stick_right = ecx_2;
					stick_left = eax_2;
					entity_3 = saved_entity_record;
					player_2 = player;
					AimTargetSelectNearest(player_2, entity_3, stick_left, stick_right, stick_up, stick_down, play_sound, &ignored, &ebx, &ebp, &esi, &player);
					entity = saved_entity_record;
					MEM32(player + 0x3A8u) = saved_edx;
					MEM32(player + 0x3ACu) = 0x1F4u;
				}
			}
		}
		else
			Player_lock_stick_held(player) = 0u;
	}
	edi = saved_ecx;
	port = edi;
	StatsSetPadPresses(port);
	esi = edi * 0x210u;
	eax = MEM32(esi + vcPad_pressed_start_VA(vcPads_VA));
	ebp = 0u;
	if (eax != 0u)
	{
		eax = GameIsPaused();
		if (eax == 0u)
		{
			eax = GameplayLevelIsOn();
			if (eax == 0u && (uint32_t)MissionEndTimerOn == ebp)
			{
				max_players = ebp;
				pad_port = edi;
				pause_flag = 1u;
				GameSetPaused(pause_flag, pad_port, max_players, &eax_2, &ignored_3);
				Entity_control_forward_BITS(entity) = ebp;
				Entity_control_sideways_BITS(entity) = ebp;
				Entity_control_jetpack_BITS(entity) = ebp;
				Entity_control_boost_BITS(entity) = ebp;
				return eax_2;
			}
		}
	}
	if ((ControllerItems_dpad_left(ControllerItemsDisabled_VA) != ebp && MEM32(esi + vcPad_pressed_left_VA(vcPads_VA)) != ebp) || (ControllerItems_dpad_up_down(ControllerItemsDisabled_VA) != ebp && MEM32(esi + vcPad_pressed_up_VA(vcPads_VA)) != ebp) || (ControllerItems_dpad_right(ControllerItemsDisabled_VA) != ebp && MEM32(esi + vcPad_pressed_right_VA(vcPads_VA)) != ebp))
	{
		stack_20 = entity + 8u;
		list = PlayerDisabledControlSounds_VA;
		eax_2 = vcObjectListGetNext(list);
		sound_handle = eax_2;
		position = stack_20;
		eax = vcSoundPlayAtPoint(sound_handle, position);
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		Entity_control_boost_BITS(entity) = ebp;
		return eax;
	}
	if (ControllerItems_x(ControllerItemsDisabled_VA) != ebp)
	{
		f0 = FLOAT_AT(esi + vcPad_x_VA(vcPads_VA));
		t2 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
		if (f0 > t2)
		{
			stack_20 = entity + 8u;
			list = PlayerDisabledControlSounds_VA;
			eax_2 = vcObjectListGetNext(list);
			sound_handle = eax_2;
			position = stack_20;
			eax = vcSoundPlayAtPoint(sound_handle, position);
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
	}
	if (ControllerItems_b(ControllerItemsDisabled_VA) != ebp)
	{
		f0 = FLOAT_AT(esi + vcPad_b_VA(vcPads_VA));
		t3 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 > t3)
		{
			stack_20 = entity + 8u;
			list = PlayerDisabledControlSounds_VA;
			eax_2 = vcObjectListGetNext(list);
			sound_handle = eax_2;
			position = stack_20;
			eax = vcSoundPlayAtPoint(sound_handle, position);
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
	}
	if (ControllerItems_y(ControllerItemsDisabled_VA) != ebp && MEM32(esi + vcPad_pressed_y_VA(vcPads_VA)) != ebp)
	{
		stack_20 = entity + 8u;
		list = PlayerDisabledControlSounds_VA;
		eax_2 = vcObjectListGetNext(list);
		sound_handle = eax_2;
		position = stack_20;
		eax = vcSoundPlayAtPoint(sound_handle, position);
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		Entity_control_boost_BITS(entity) = ebp;
		return eax;
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) != ebp)
	{
		f0 = FLOAT_AT(esi + vcPad_a_VA(vcPads_VA));
		t4 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
		if (f0 > t4)
		{
			stack_20 = entity + 8u;
			list = PlayerDisabledControlSounds_VA;
			eax_2 = vcObjectListGetNext(list);
			sound_handle = eax_2;
			position = stack_20;
			eax = vcSoundPlayAtPoint(sound_handle, position);
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
	}
	if (ControllerItems_white_black_right_thumb(ControllerItemsDisabled_VA) == ebp)
	{
		if (ControllerItems_right_stick(ControllerItemsDisabled_VA) == ebp)
		{
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
		if (FLOAT_AT(esi + vcPad_right_x_VA(vcPads_VA)) < 0.0f || FLOAT_AT(esi + vcPad_right_x_VA(vcPads_VA)) > 0.0f || FLOAT_AT(esi + vcPad_right_y_VA(vcPads_VA)) < 0.0f)
		{
			stack_20 = entity + 8u;
			list = PlayerDisabledControlSounds_VA;
			eax_2 = vcObjectListGetNext(list);
			sound_handle = eax_2;
			position = stack_20;
			eax = vcSoundPlayAtPoint(sound_handle, position);
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
		f0 = FLOAT_AT(esi + vcPad_right_y_VA(vcPads_VA));
		t5 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
		stack_20 = entity + 8u;
		list = PlayerDisabledControlSounds_VA;
		eax_2 = vcObjectListGetNext(list);
		sound_handle = eax_2;
		position = stack_20;
		eax = vcSoundPlayAtPoint(sound_handle, position);
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		Entity_control_boost_BITS(entity) = ebp;
		return eax;
	}
	if (fabs(FLOAT_AT(esi + vcPad_right_x_VA(vcPads_VA))) > 0.5)
	{
		stack_20 = entity + 8u;
		list = PlayerDisabledControlSounds_VA;
		eax_2 = vcObjectListGetNext(list);
		sound_handle = eax_2;
		position = stack_20;
		eax = vcSoundPlayAtPoint(sound_handle, position);
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		Entity_control_boost_BITS(entity) = ebp;
		return eax;
	}
	f0 = fabs(FLOAT_AT(esi + vcPad_right_y_VA(vcPads_VA)));
	t6 = 0.5;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
	if (f0 > t6)
	{
		stack_20 = entity + 8u;
		list = PlayerDisabledControlSounds_VA;
		eax_2 = vcObjectListGetNext(list);
		sound_handle = eax_2;
		position = stack_20;
		eax = vcSoundPlayAtPoint(sound_handle, position);
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		Entity_control_boost_BITS(entity) = ebp;
		return eax;
	}
	if (ControllerItems_right_stick(ControllerItemsDisabled_VA) == ebp)
	{
		Entity_control_forward_BITS(entity) = ebp;
		Entity_control_sideways_BITS(entity) = ebp;
		Entity_control_jetpack_BITS(entity) = ebp;
		Entity_control_boost_BITS(entity) = ebp;
		return eax;
	}
	if (!(FLOAT_AT(esi + vcPad_right_x_VA(vcPads_VA)) < 0.0f) && !(FLOAT_AT(esi + vcPad_right_x_VA(vcPads_VA)) > 0.0f) && !(FLOAT_AT(esi + vcPad_right_y_VA(vcPads_VA)) < 0.0f))
	{
		f0 = FLOAT_AT(esi + vcPad_right_y_VA(vcPads_VA));
		t5 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
		if (!(f0 > t5))
		{
			Entity_control_forward_BITS(entity) = ebp;
			Entity_control_sideways_BITS(entity) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			return eax;
		}
	}
	stack_20 = entity + 8u;
	list = PlayerDisabledControlSounds_VA;
	eax_2 = vcObjectListGetNext(list);
	sound_handle = eax_2;
	position = stack_20;
	eax = vcSoundPlayAtPoint(sound_handle, position);
	Entity_control_forward_BITS(entity) = ebp;
	Entity_control_sideways_BITS(entity) = ebp;
	Entity_control_jetpack_BITS(entity) = ebp;
	Entity_control_boost_BITS(entity) = ebp;
	return eax;
}

/* Gives a player without a unit a new one, of the craft, pack and paint chosen, at one of the level's
   multiplayer spawn points (picked at random by their weights) or else at the player's stand-in node,
   fading in with a new camera and HUD. The other player's unit gets its hit points back (not in a
   survivor versus) and is pushed away when it is too close. */
uint32_t PlayerRespawnUnit(uint32_t eax, uint32_t ebx, uint32_t ebp, uint32_t esi, uint32_t edi, uint32_t player)
{
	uint32_t zero = 0;
	uint32_t arg2 = 0, arg5 = 0, data = 0, data_size = 0, eax_2 = 0, ebp_2 = 0, ebx_2 = 0, ecx = 0, edi_2 = 0, edx = 0, enabled = 0, entity = 0, entity_2 = 0, entity_handle = 0, entity_handle_2 = 0, esi_2 = 0, family = 0, handle = 0, heading = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, matrix = 0, message_id = 0, mode = 0, mode_2 = 0, object_handle = 0, out = 0, pitch = 0, player_handle = 0, player_handle_2 = 0, player_handle_3 = 0, point = 0, port = 0, receiver = 0, rect_bottom = 0, rect_left = 0, rect_right = 0, rect_top = 0, roll = 0, scale = 0, sender = 0, skin = 0, start_data = 0, start_data_size = 0, type = 0, unit_type = 0, used = 0, value = 0, vector = 0, vector_2 = 0, view = 0, visible = 0, widget = 0;
	uint32_t jump_target = 0, jump_target_2 = 0;
	double f0 = 0, f0_2 = 0, f1 = 0, t1 = 0, t2 = 0, t3 = 0;

	g_esp = g_esp - 8u;
	MEM32(g_esp + 4u) = player;
	g_esp = g_esp - 0x9Cu;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebx;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = ebp;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = esi;
	esi_2 = eax;
	eax_2 = MEM32(g_esp + 0xACu);
	ebx_2 = 0u;
	g_esp = g_esp - 4u;
	MEM32(g_esp) = edi;
	MEM32(g_esp + 0x24u) = 0u;
	MEM32(g_esp + 0x28u) = 0u;
	if (eax_2 != 0u && esi_2 != 0u)
	{
		if (Players(1) == esi_2)
		{
			MEM32(g_esp + 0x24u) = 1u;
			ebx_2 = MEM32(g_esp + 0x24u);
		}
		g_esp = g_esp - 4u;
		MEM32(g_esp) = ebx_2;
		index = MEM32(g_esp);
		eax_2 = PlayerStandInEntityNodeFindNthPlayer(index);
		g_esp = g_esp + 4u;
		if (eax_2 != GameObjectLastHandle)
		{
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ebx_2;
			index = MEM32(g_esp);
			eax_2 = PlayerStandInEntityNodeFindNthPlayer(index);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			handle = MEM32(g_esp);
			GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
			ebp_2 = eax_2;
			g_esp = g_esp + 8u;
		}
		else
			ebp_2 = GameObjectLastObject;
		if (ebp_2 != 0u)
		{
			eax_2 = g_esp + 0x18u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			ecx = g_esp + 0x14u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = esi_2;
			player_handle_2 = MEM32(g_esp);
			unit_type = MEM32(g_esp + 4u);
			mode_2 = MEM32(g_esp + 8u);
			PlayerGetStartingUnit(player_handle_2, unit_type, mode_2);
			eax_2 = PlayerChosenEntityTypes(ebx_2);
			g_esp = g_esp + 0xCu;
			if (eax_2 != 0xFFFFFFFFu)
				MEM32(g_esp + 0x10u) = eax_2;
			eax_2 = GameplayLevelIsOn();
			if (eax_2 != 0u)
				MEM32(g_esp + 0x10u) = 0x1Cu;
			else
			{
				eax_2 = DemoPlaybackIsActive();
				if (eax_2 != 0u)
					MEM32(g_esp + 0x10u) = 0x1Cu;
			}
			x86_rep_stos32(g_esp + 0x50u, 0u, 0x17u);
			MEM32(g_esp + 0x84u) = 0u;
			eax_2 = PlayerChosenPacks(ebx_2);
			MEM32(g_esp + 0x8Cu) = esi_2;
			MEM32(g_esp + 0x98u) = eax_2;
			if (eax_2 == 2u)
				MEM32(g_esp + 0x18u) = 0u;
			eax_2 = GameObjectFamilies(11);
			ecx = MEM32(eax_2 + 0x20Cu);
			MEM32(g_esp + 0x1Cu) = 0u;
			if ((int32_t)ecx > 0)
			{
				MEM32(g_esp + 0x14u) = 0x10u;
				do
				{
					edi_2 = MEM32(MEM32(g_esp + 0x14u) + eax_2);
					if (edi_2 != 0u)
					{
						eax_2 = MEM32(edi_2 + 0x28u);
						ebx_2 = 0u;
						MEM32(g_esp + 0x20u) = eax_2;
						if ((int32_t)eax_2 > 0)
						{
							do
							{
								esi_2 = MEM32((MEM32(edi_2) + 0x1Cu) * ebx_2 + MEM32(edi_2 + 0x24u));
								if ((int32_t)(esi_2 & 0x7F800000u) > 0 && (esi_2 & 0x3F800u) == 0x5000u)
								{
									g_esp = g_esp - 4u;
									MEM32(g_esp) = esi_2;
									object_handle = MEM32(g_esp);
									eax_2 = PointNodeGetKind(object_handle);
									g_esp = g_esp + 4u;
									if (eax_2 == 7u)
									{
										if (MEM32(g_esp + 0x28u) == 0u)
											MEM32(g_esp + 0x28u) = esi_2;
										if (esi_2 != GameObjectLastHandle)
										{
											g_esp = g_esp - 4u;
											MEM32(g_esp) = esi_2;
											handle = MEM32(g_esp);
											GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
											ebp_2 = eax_2;
											g_esp = g_esp + 4u;
										}
										else
											ebp_2 = GameObjectLastObject;
										if (ebp_2 != 0u)
										{
											eax_2 = x86_call(vcRandomCosmetic_entry, 0x0003F404u, 0);
											if (x86_urem64(0u, eax_2, 0x64u) < MEM32(ebp_2 + 0x48u))
											{
												MEM32(g_esp + 0x28u) = esi_2;
												break;
											}
										}
									}
								}
								ebx_2++;
							} while ((int32_t)ebx_2 < (int32_t)MEM32(g_esp + 0x20u));
						}
					}
					eax_2 = GameObjectFamilies(11);
					edx = MEM32(eax_2 + 0x20Cu);
					esi_2 = MEM32(g_esp + 0x14u) + 4u;
					ecx = MEM32(g_esp + 0x1Cu) + 1u;
					MEM32(g_esp + 0x1Cu) = ecx;
					MEM32(g_esp + 0x14u) = esi_2;
				} while ((int32_t)ecx < (int32_t)edx);
			}
			eax_2 = MEM32(g_esp + 0x28u);
			if (eax_2 != GameObjectLastHandle)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
				esi_2 = eax_2;
				g_esp = g_esp + 4u;
			}
			else
				esi_2 = GameObjectLastObject;
			if (esi_2 == 0u)
			{
				esi_2 = ebp_2 + 0xB4u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				edi_2 = ebp_2 + 0xB0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				ebx_2 = ebp_2 + 0xACu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2 + 0x88u;
				matrix = MEM32(g_esp);
				heading = MEM32(g_esp + 4u);
				pitch = MEM32(g_esp + 8u);
				roll = MEM32(g_esp + 0xCu);
				MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
				MEM32(g_esp + 0x6Cu) = MEM32(ebx_2);
				MEM32(g_esp + 0x70u) = MEM32(edi_2);
				MEM32(g_esp + 0x74u) = MEM32(esi_2);
				MEM32(g_esp + 0x60u) = MEM32(ebp_2 + 0x7Cu);
				MEM32(g_esp + 0x64u) = MEM32(ebp_2 + 0x80u);
				MEM32(g_esp + 0x68u) = MEM32(ebp_2 + 0x84u);
			}
			else
			{
				edi_2 = esi_2 + 0xB4u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				ebx_2 = esi_2 + 0xB0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				ebp_2 = esi_2 + 0xACu;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebp_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2 + 0x88u;
				matrix = MEM32(g_esp);
				heading = MEM32(g_esp + 4u);
				pitch = MEM32(g_esp + 8u);
				roll = MEM32(g_esp + 0xCu);
				MatrixGetHeadingPitchRoll(matrix, heading, pitch, roll);
				MEM32(g_esp + 0x6Cu) = MEM32(ebp_2);
				MEM32(g_esp + 0x70u) = MEM32(ebx_2);
				MEM32(g_esp + 0x74u) = MEM32(edi_2);
				MEM32(g_esp + 0x60u) = MEM32(esi_2 + 0x7Cu);
				MEM32(g_esp + 0x64u) = MEM32(esi_2 + 0x80u);
				MEM32(g_esp + 0x68u) = MEM32(esi_2 + 0x84u);
			}
			ebx_2 = MEM32(g_esp + 0x34u);
			eax_2 = MEM32(g_esp + 0x20u);
			zero = ebx_2 == 0u;
			g_esp = g_esp + 0x10u;
			MEM32(g_esp + 0x68u) = 0u;
			MEM32(g_esp + 0x6Cu) = 0u;
			MEM32(g_esp + 0x70u) = 0u;
			MEM32(g_esp + 0x90u) = 0u;
			MEM32(g_esp + 0x9Cu) = 1u;
			MEM32(g_esp + 0x94u) = zero * 2u - 1u;
			if (eax_2 != 0x18u && eax_2 <= 0x1Du)
			{
				jump_target = MEM32(MEM8(eax_2 + 0x3F918u) * 4u + 0x3F900u);
				switch (jump_target)
				{
				case 0x03F56Du:
					MEM32(g_esp + 0x10u) = 0x3Bu;
					break;
				case 0x03F577u:
					MEM32(g_esp + 0x10u) = 0x3Cu;
					break;
				case 0x03F581u:
					MEM32(g_esp + 0x10u) = 0x3Du;
					break;
				case 0x03F58Bu:
					MEM32(g_esp + 0x10u) = 0x3Eu;
					break;
				case 0x03F595u:
					MEM32(g_esp + 0x10u) = 0x3Fu;
					break;
				case 0x03F59Du:
					break;
				}
			}
			ecx = MEM32(g_esp + 0x10u);
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 0x5Cu;
			eax_2 = g_esp + 0x54u;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = eax_2;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = ecx;
			g_esp = g_esp - 4u;
			MEM32(g_esp) = 2u;
			family = MEM32(g_esp);
			type = MEM32(g_esp + 4u);
			start_data = MEM32(g_esp + 8u);
			start_data_size = MEM32(g_esp + 0xCu);
			GameObjectCreate(family, type, start_data, start_data_size, &eax_2, &ignored, &ignored_2);
			esi_2 = eax_2;
			eax_2 = GameObjectLastHandle;
			g_esp = g_esp + 0x10u;
			if (esi_2 != eax_2)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				handle = MEM32(g_esp);
				GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
				edi_2 = eax_2;
				g_esp = g_esp + 4u;
			}
			else
				edi_2 = GameObjectLastObject;
			if (edi_2 != 0u)
			{
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2 + 8u;
				point = MEM32(g_esp);
				LevelTerrainGetHeight(point, &ignored_3, &ebx_2, &ebp_2, &esi_2, &f0);
				MEMF(g_esp + 0x18u) = (float)f0;
				g_esp = g_esp + 4u;
				if (f0 != -1.0)
				{
					eax_2 = MEM32(edi_2);
					if (eax_2 == 0u)
						f0_2 = 0.0f;
					else
						f0_2 = FLOAT_AT(MEM32(eax_2 + 0x30u));
					if (x87_round(FLOAT_AT(edi_2 + 0xCu) - f0_2) < FLOAT_AT(g_esp + 0x14u))
						MEMF(edi_2 + 0xCu) = (float)x87_round(f0_2 + FLOAT_AT(g_esp + 0x14u));
				}
				player_handle_3 = Players(ebx_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = PlayerPorts(ebx_2);
				ebp_2 = ebx_2 * 4u + Players_VA;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = player_handle_3;
				player_handle_2 = MEM32(g_esp);
				entity_handle_2 = MEM32(g_esp + 4u);
				port = MEM32(g_esp + 8u);
				PlayerSetUnitHandle(player_handle_2, entity_handle_2, port);
				eax_2 = MEM32(g_esp + 0x24u);
				g_esp = g_esp + 0xCu;
				if ((int32_t)eax_2 > 0)
				{
					g_esp = g_esp - 4u;
					MEM32(g_esp) = eax_2;
					g_esp = g_esp - 4u;
					MEM32(g_esp) = esi_2;
					entity = MEM32(g_esp);
					mode = MEM32(g_esp + 4u);
					EntityRequestMode(entity, mode, &ignored_3, &esi_2);
					g_esp = g_esp + 8u;
				}
				ecx = PlayerChosenPaints(ebx_2);
				if (ecx != 0xFFFFFFFFu)
				{
					eax_2 = ((int32_t)esi_2 >> 11) & 0x7Fu;
					if (eax_2 <= 0x3Fu)
					{
						jump_target_2 = MEM32(MEM8(eax_2 + 0x3F940u) * 4u + 0x3F938u);
						switch (jump_target_2)
						{
						case 0x03F67Du:
							g_esp = g_esp - 4u;
							MEM32(g_esp) = ecx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2;
							entity_handle = MEM32(g_esp);
							skin = MEM32(g_esp + 4u);
							SkinTextApplyToHandle(entity_handle, skin);
							g_esp = g_esp + 8u;
							break;
						case 0x03F687u:
							break;
						}
					}
				}
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 1u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				entity_2 = MEM32(g_esp + 4u);
				enabled = MEM32(g_esp + 8u);
				EntitySetLockOnEnabled(entity_2, enabled);
				ecx = MEM32(ebp_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = esi_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x3EEu;
				message_id = MEM32(g_esp);
				sender = MEM32(g_esp + 4u);
				receiver = MEM32(g_esp + 8u);
				data = MEM32(g_esp + 0xCu);
				data_size = MEM32(g_esp + 0x10u);
				arg5 = MEM32(g_esp + 0x14u);
				GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &ignored_3, &ignored, &ignored_2, &esi_2);
				TargetListBuild(&ignored_3, &ignored_2);
				edx = MEM32(ebp_2);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				player_handle_2 = MEM32(g_esp);
				mode = MEM32(g_esp + 4u);
				PlayerCameraCreate(edx, player_handle_2, mode);
				ebp_2 = MEM32(g_esp + 0xD8u);
				ebx_2 = ebp_2 + 0x50u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ebx_2;
				view = MEM32(g_esp);
				mode = MEM32(g_esp + 4u);
				PlayerCameraSetMode(view, mode, &ignored_3, &ebx_2, &ebp_2, &esi_2, &edi_2);
				eax_2 = MEM32(ebx_2) + 0x2C0u;
				g_esp = g_esp + 0x20u;
				ecx = g_esp;
				MEM32(ecx) = MEM32(eax_2);
				MEM32(ecx + 4u) = MEM32(eax_2 + 4u);
				edx = MEM32(eax_2 + 8u);
				eax_2 = MEM32(eax_2 + 0xCu);
				MEM32(ecx + 8u) = edx;
				MEM32(ecx + 0xCu) = eax_2;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = MEM32(ebp_2 + 0x39Cu);
				widget = MEM32(g_esp);
				rect_left = MEM32(g_esp + 4u);
				rect_top = MEM32(g_esp + 8u);
				rect_right = MEM32(g_esp + 0xCu);
				rect_bottom = MEM32(g_esp + 0x10u);
				HUDScreenPlaceElements(widget, rect_left, rect_top, rect_right, rect_bottom, &ebx_2, &ebp_2, &esi_2, &edi_2);
				edx = MEM32(ebp_2 + 0x39Cu);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = edx;
				object_handle = MEM32(g_esp);
				visible = MEM32(g_esp + 4u);
				HUDScreenSetEnemyTargetVisible(object_handle, visible);
				eax_2 = MEM32(edi_2 + 0x194u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0x10u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = eax_2;
				x86_call(vcSceneObjectChangeFlags_entry, 0x0003F711u, 0);
				ecx = MEM32(edi_2 + 0x194u);
				g_esp = g_esp - 4u;
				MEM32(g_esp) = 0xFA0u;
				g_esp = g_esp - 4u;
				MEM32(g_esp) = ecx;
				handle = MEM32(g_esp);
				value = MEM32(g_esp + 4u);
				ObjectFadeIn(handle, value);
				eax_2 = MEM32(g_esp + 0x40u);
				g_esp = g_esp + 0x30u;
				if (eax_2 != 0x18u)
				{
					if (esi_2 != GameObjectLastHandle)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = esi_2;
						handle = MEM32(g_esp);
						GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
						g_esp = g_esp + 4u;
					}
					else
						eax_2 = GameObjectLastObject;
					if (eax_2 != 0u)
					{
						eax_2 = MEM32(eax_2 + 0x2A4u);
						if (eax_2 != 0u)
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0xFA0u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 1u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = eax_2;
							object_handle = MEM32(g_esp);
							used = MEM32(g_esp + 4u);
							arg2 = MEM32(g_esp + 8u);
							ArmourPackWeaponSetPiecesUsed(object_handle, used, arg2);
							g_esp = g_esp + 0xCu;
						}
					}
				}
				zero = MEM32(g_esp + 0x24u) - 1u == 0u;
				eax_2 = zero == 0u;
				MEM32(ebp_2 + 0x3B8u) = vcGameTime + 0xBB8u;
				player_handle = Players(eax_2);
				if (player_handle != 0u)
				{
					ecx = GameObjectLastHandle;
					if (player_handle != ecx)
					{
						g_esp = g_esp - 4u;
						MEM32(g_esp) = player_handle;
						handle = MEM32(g_esp);
						GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
						ecx = GameObjectLastHandle;
						edx = GameObjectLastObject;
						g_esp = g_esp + 4u;
					}
					else
					{
						edx = GameObjectLastObject;
						eax_2 = edx;
					}
					if (MEM32(eax_2 + 0x44u) != ecx)
					{
						if (player_handle != ecx)
						{
							g_esp = g_esp - 4u;
							MEM32(g_esp) = player_handle;
							handle = MEM32(g_esp);
							GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
							g_esp = g_esp + 4u;
						}
						else
							eax_2 = edx;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = MEM32(eax_2 + 0x44u);
						handle = MEM32(g_esp);
						GameObjectFromHandle(handle, &eax_2, &ignored, &ignored_2);
						esi_2 = eax_2;
						g_esp = g_esp + 4u;
					}
					else
						esi_2 = edx;
					if (esi_2 != 0u)
					{
						if ((uint32_t)VersusSurvivorOn == 0u)
							MEMF(esi_2 + 0x174u) = (float)FLOAT_AT(MEM32(MEM32(esi_2)));
						MEM32(g_esp + 0x18u) = g_esp + 0x50u;
						MEM32(g_esp + 0x1Cu) = esi_2 + 8u;
						MEM32(g_esp + 0x20u) = g_esp + 0x38u;
						ebx_2 = MEM32(g_esp + 0x1Cu);
						ecx = MEM32(g_esp + 0x18u);
						eax_2 = MEM32(g_esp + 0x20u);
						f1 = x87_round(FLOAT_AT(ebx_2 + 4u) - FLOAT_AT(ecx + 4u));
						t1 = x87_round(FLOAT_AT(ebx_2 + 8u) - FLOAT_AT(ecx + 8u));
						MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) - FLOAT_AT(ecx));
						MEMF(eax_2 + 4u) = (float)f1;
						MEMF(eax_2 + 8u) = (float)t1;
						ecx = g_esp + 0x38u;
						g_esp = g_esp - 4u;
						MEM32(g_esp) = ecx;
						vector = MEM32(g_esp);
						VectorNormalize(ecx, vector, &eax_2, &ebx_2, &ebp_2, &f0);
						t2 = 25.0;
						eax_2 = (eax_2 & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
						g_esp = g_esp + 4u;
						if (f0 < t2)
						{
							g_ecx = ecx;
							x86_call(vcRandomUnit_entry, 0x0003F85Fu, 0);
							ecx = g_ecx;
							f0 = x87_pop();
							MEMF(g_esp + 0x10u) = (float)x87_round(f0 * 0.45f);
							g_ecx = ecx;
							x86_call(vcRandomUnit_entry, 0x0003F86Eu, 0);
							ecx = g_ecx;
							f0 = x87_pop();
							MEMF(g_esp + 0x2Cu) = (float)x87_round(FLOAT_AT(g_esp + 0x10u) - x87_round(f0 * FLOAT_AT(g_esp + 0x10u)));
							MEMF(g_esp + 0x30u) = (float)x87_round(1.0 - FLOAT_AT(g_esp + 0x10u));
							x86_call(vcRandomUnit_entry, 0x0003F88Du, 0);
							f0 = x87_pop();
							f0 = x87_round(FLOAT_AT(g_esp + 0x10u) - x87_round(f0 * FLOAT_AT(g_esp + 0x10u)));
							MEM32(g_esp + 0x18u) = g_esp + 0x2Cu;
							MEM32(g_esp + 0x1Cu) = g_esp + 0x38u;
							MEMF(g_esp + 0x34u) = (float)f0;
							MEM32(g_esp + 0x20u) = g_esp + 0x44u;
							ebx_2 = MEM32(g_esp + 0x1Cu);
							ecx = MEM32(g_esp + 0x18u);
							eax_2 = MEM32(g_esp + 0x20u);
							f1 = x87_round(FLOAT_AT(ebx_2 + 4u) + FLOAT_AT(ecx + 4u));
							t3 = x87_round(FLOAT_AT(ebx_2 + 8u) + FLOAT_AT(ecx + 8u));
							MEMF(eax_2) = (float)x87_round(FLOAT_AT(ebx_2) + FLOAT_AT(ecx));
							MEMF(eax_2 + 4u) = (float)f1;
							MEMF(eax_2 + 8u) = (float)t3;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = 0x47F42400u;
							edx = g_esp + 0x48u;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = edx;
							g_esp = g_esp - 4u;
							MEM32(g_esp) = esi_2 + 0x78u;
							out = MEM32(g_esp);
							vector_2 = MEM32(g_esp + 4u);
							scale = MEM32(g_esp + 8u);
							eax_2 = VectorScale(out, vector_2, scale);
							MEM32(esi_2 + 0x74u) = 0x19u;
							g_esp = g_esp + 0xCu;
						}
					}
				}
			}
		}
	}
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 4u;
	g_esp = g_esp + 0x9Cu;
	g_esp = g_esp + 8u;
	return eax_2;
}

/* The controls of a player in no mode (a transformation, or no unit): zeroes the unit's boost, turn,
   pitch and roll, and when the player has been without a unit for 3 seconds of a mission not yet ending,
   makes it a new one (PlayerRespawnUnit). */
uint32_t PlayerIdleControls(uint32_t ebx, uint32_t ebp, uint32_t player_handle)
{
	uint32_t eax = 0, ecx = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 == GameObjectLastHandle)
		player = GameObjectLastObject;
	else
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &ignored, &ignored_2, &ignored_3);
		if (player_handle_2 != GameObjectLastHandle)
		{
			player_handle = player_handle_2;
			GameObjectFromHandle(player_handle, &player_3, &ignored_2, &ignored_3);
			player = player_3;
		}
		else
			player = GameObjectLastObject;
	}
	entity_handle_2 = Player_entity_handle(player);
	if (entity_handle_2 != GameObjectLastHandle)
	{
		entity_handle = entity_handle_2;
		GameObjectFromHandle(entity_handle, &entity, &ignored_2, &ignored_3);
	}
	else
		entity = GameObjectLastObject;
	ecx = 0u;
	if (entity != 0u)
	{
		Entity_control_boost_BITS(entity) = ecx;
		Entity_turn_BITS(entity) = ecx;
		Entity_control_roll_BITS(entity) = ecx;
		Entity_control_pitch_BITS(entity) = ecx;
	}
	if ((uint32_t)MissionEndTimerOn != ecx || entity != ecx)
		return entity;
	entity = Player_no_unit_time(player);
	if (entity == ecx)
	{
		Player_no_unit_time(player) = vcGameTime;
		return entity;
	}
	if (vcGameTime - entity <= 0xBB8u)
		return entity;
	player_2 = player;
	eax = player_handle_2;
	eax = PlayerRespawnUnit(eax, ebx, ebp, player, player_handle_2, player_2);
	return eax;
}

/* The battloid's pad: the left stick walks forward and back and turns, the triggers strafe and A boosts;
   A pressed while it stands still fires the jetpack until A is let go. Keeps it inside the level's box
   and turns it into a fighter within 60 units of the level's floor. */
uint32_t PlayerBattloidControls(uint32_t player_handle)
{
	uint32_t eax = 0, ebp = 0, ecx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, index = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_4 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, target_handle = 0;
	uint32_t saved_player = 0, stack = 0;
	double f0 = 0, f1 = 0, f2 = 0, hit_points = 0, t1 = 0, t2 = 0, t3 = 0;

	stack = player_handle;
	player_handle_2 = stack;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
	}
	else
		player = GameObjectLastObject;
	saved_player = player;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	eax = Player_entity_handle(player_3);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	ebp = 0u;
	if (entity != 0u)
	{
		hit_points = (double)Entity_hit_points(entity);
		t1 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return eax;
		eax = player_3;
		player_handle_4 = stack;
		entity_2 = entity;
		player_handle_3 = player_handle_4;
		PlayerControlsReadButtons(eax, player_handle_3, entity_2);
		if (ControllerItems_left_y(ControllerItemsDisabled_VA) == ebp)
		{
			ecx = pad * 0x210u;
			f0 = x87_round(fabs(FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			f0 = 0.0f;
		Entity_control_forward(entity) = (float)f0;
		if (ControllerItems_triggers(ControllerItemsDisabled_VA) == ebp)
		{
			eax = pad * 0x210u;
			f1 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
			f2 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
		}
		else
		{
			f1 = 0.0f;
			f2 = 0.0f;
		}
		t2 = f2;
		stack = float_to_bits((float)x87_round(f1 - t2));
		Entity_control_sideways_BITS(entity) = stack;
		if (ControllerItems_left_x(ControllerItemsDisabled_VA) == ebp)
		{
			eax = pad * 0x210u;
			f1 = x87_round(fabs(FLOAT_AT(eax + vcPads_VA)) * FLOAT_AT(eax + vcPads_VA));
		}
		else
			f1 = 0.0f;
		Entity_turn(entity) = (float)f1;
		if (!((double)Entity_boost_energy(entity) > 0.0f))
		{
			MEM32(saved_player + 0x3DCu) = ebp;
			Entity_control_jetpack_BITS(entity) = ebp;
			Entity_control_boost_BITS(entity) = ebp;
			entity_3 = entity;
			player_4 = saved_player;
			eax = PlayerKeepInsideBounds(player_4, entity_3);
			f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
			t3 = (double)Entity_position(entity)[1];
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (!(f0 >= t3))
				return eax;
			target_handle = 1u;
			index = 2u;
			player_handle = player_handle_4;
			PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
			return eax;
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == ebp && (double)vcPad_a(vcPads(pad)) != 0.0f && f0 == 0.0f && x87_float(stack) == 0.0f)
			MEM32(saved_player + 0x3DCu) = 1u;
		player_2 = saved_player;
		if (Player_jetpack_latch(player_2) != ebp)
		{
			if (ControllerItems_a(ControllerItemsDisabled_VA) != ebp)
				Player_jetpack_latch(player_2) = ebp;
			else
			{
				eax = pad * 0x210u;
				ecx = eax + vcPad_a_VA(vcPads_VA);
				if (FLOAT_AT(eax + vcPad_a_VA(vcPads_VA)) == 0.0f)
				{
					Player_jetpack_latch(player_2) = ebp;
					if (ControllerItems_a(ControllerItemsDisabled_VA) == ebp)
						Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
					else
						Entity_control_boost(entity) = (float)0.0f;
					entity_3 = entity;
					player_4 = saved_player;
					eax = PlayerKeepInsideBounds(player_4, entity_3);
					f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
					t3 = (double)Entity_position(entity)[1];
					eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
					if (f0 >= t3)
					{
						target_handle = 1u;
						index = 2u;
						player_handle = player_handle_4;
						PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
					}
					return eax;
				}
				Entity_control_jetpack_BITS(entity) = MEM32(ecx);
			}
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == ebp)
		{
			Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
			entity_3 = entity;
			player_4 = saved_player;
			eax = PlayerKeepInsideBounds(player_4, entity_3);
			f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
			t3 = (double)Entity_position(entity)[1];
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
			if (f0 >= t3)
			{
				target_handle = 1u;
				index = 2u;
				player_handle = player_handle_4;
				PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
			}
			return eax;
		}
		Entity_control_boost(entity) = (float)0.0f;
		entity_3 = entity;
		player_4 = saved_player;
		eax = PlayerKeepInsideBounds(player_4, entity_3);
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t3 = (double)Entity_position(entity)[1];
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 >= t3)
		{
			target_handle = 1u;
			index = 2u;
			player_handle = player_handle_4;
			PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
		}
		return eax;
	}
	return eax;
}

/* The pad of a battloid wearing the sumo pack: as PlayerBattloidControls, but B locks several targets
   (PlayerControlsReadSecondTrigger) and the level's floor does not turn it into a fighter. */
uint32_t PlayerSumoBattloidControls(uint32_t player_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_4 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, port = 0;
	uint32_t stack = 0;
	double f0 = 0, f1 = 0, f2 = 0, hit_points = 0, t1 = 0, t2 = 0;

	stack = player_handle;
	player_handle_2 = stack;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	eax = Player_entity_handle(player_3);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	if (entity != 0u)
	{
		hit_points = (double)Entity_hit_points(entity);
		t1 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return eax;
		eax = player_3;
		player_handle_4 = stack;
		entity_2 = entity;
		player_handle_3 = player_handle_4;
		PlayerControlsReadButtons(eax, player_handle_3, entity_2);
		edx = 0u;
		if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
		{
			eax = pad * 0x210u;
			f0 = x87_round(fabs(FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			f0 = 0.0f;
		Entity_control_forward(entity) = (float)f0;
		if (ControllerItems_triggers(ControllerItemsDisabled_VA) == edx)
		{
			eax = pad * 0x210u;
			f1 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
			f2 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
		}
		else
		{
			f1 = 0.0f;
			f2 = 0.0f;
		}
		t2 = f2;
		stack = float_to_bits((float)x87_round(f1 - t2));
		Entity_control_sideways_BITS(entity) = stack;
		if (ControllerItems_left_x(ControllerItemsDisabled_VA) == edx)
		{
			eax = pad * 0x210u;
			f1 = x87_round(fabs(FLOAT_AT(eax + vcPads_VA)) * FLOAT_AT(eax + vcPads_VA));
		}
		else
			f1 = 0.0f;
		Entity_turn(entity) = (float)f1;
		if (!((double)Entity_boost_energy(entity) > 0.0f))
		{
			Player_jetpack_latch(player_2) = edx;
			Entity_control_jetpack_BITS(entity) = edx;
			Entity_control_boost_BITS(entity) = edx;
			port = pad;
			player_4 = player_2;
			player_handle = player_handle_4;
			PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
			entity_3 = entity;
			player_4 = player_2;
			eax = PlayerKeepInsideBounds(player_4, entity_3);
			return eax;
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == edx && (double)vcPad_a(vcPads(pad)) != 0.0f && f0 == 0.0f && x87_float(stack) == 0.0f)
			Player_jetpack_latch(player_2) = 1u;
		if (Player_jetpack_latch(player_2) != edx)
		{
			if (ControllerItems_a(ControllerItemsDisabled_VA) != edx)
				Player_jetpack_latch(player_2) = edx;
			else
			{
				eax = pad * 0x210u;
				ecx = eax + vcPad_a_VA(vcPads_VA);
				if (FLOAT_AT(eax + vcPad_a_VA(vcPads_VA)) == 0.0f)
				{
					Player_jetpack_latch(player_2) = edx;
					if (ControllerItems_a(ControllerItemsDisabled_VA) == edx)
						Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
					else
						Entity_control_boost(entity) = (float)0.0f;
					port = pad;
					player_4 = player_2;
					player_handle = player_handle_4;
					PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
					entity_3 = entity;
					player_4 = player_2;
					eax = PlayerKeepInsideBounds(player_4, entity_3);
					return eax;
				}
				Entity_control_jetpack_BITS(entity) = MEM32(ecx);
			}
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) == edx)
		{
			Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
			port = pad;
			player_4 = player_2;
			player_handle = player_handle_4;
			PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
			entity_3 = entity;
			player_4 = player_2;
			eax = PlayerKeepInsideBounds(player_4, entity_3);
			return eax;
		}
		Entity_control_boost(entity) = (float)0.0f;
		port = pad;
		player_4 = player_2;
		player_handle = player_handle_4;
		PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
		entity_3 = entity;
		player_4 = player_2;
		eax = PlayerKeepInsideBounds(player_4, entity_3);
		return eax;
	}
	return eax;
}

/* The guardian's pad: the d-pad's up and down raise or lower a forward speed it keeps (by half, again
   each second held), the left stick turns and climbs or dives (ControlsInvertFlight), the triggers
   strafe, A boosts and B locks several targets. Keeps it inside the level and turns it into a fighter
   within 60 units of the level's floor. */
uint32_t PlayerGuardianControls(uint32_t player_handle)
{
	uint32_t eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_4 = 0, entity_handle = 0, entity_handle_2 = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, index = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_4 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, port = 0, target_handle = 0;
	uint32_t saved_eax = 0, stack = 0, saved_player_handle = 0;
	double f0 = 0, f1 = 0, f2 = 0, hit_points = 0, t1 = 0, t2 = 0;

	saved_player_handle = player_handle;
	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		stack = player;
		player_2 = player;
	}
	else
	{
		player_2 = GameObjectLastObject;
		stack = player_2;
	}
	entity_handle = Player_entity_handle(player_2);
	if (entity_handle != GameObjectLastHandle)
	{
		entity_handle_2 = entity_handle;
		GameObjectFromHandle(entity_handle_2, &entity, &ignored, &ignored_2);
		entity_3 = entity;
	}
	else
		entity_3 = GameObjectLastObject;
	hit_points = (double)Entity_hit_points(entity_3);
	eax = Entity_control_forward_BITS(entity_3);
	t1 = 0.0f;
	pad = Player_pad(player_2);
	edi = vcGameTime;
	saved_eax = eax;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
	if (hit_points <= t1)
		return eax;
	player_handle_3 = saved_player_handle;
	entity_2 = entity_3;
	eax = player_2;
	PlayerControlsReadButtons(eax, player_handle_3, entity_2);
	f0 = x87_float(saved_eax);
	Entity_control_forward(entity_3) = (float)f0;
	ecx = 0u;
	if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
	{
		edx = pad * 0x210u;
		f1 = x87_round(fabs(FLOAT_AT(edx + vcPads_VA)) * FLOAT_AT(edx + vcPads_VA));
	}
	else
		f1 = 0.0f;
	Entity_turn(entity_3) = (float)f1;
	if (ControllerItems_left_y(ControllerItemsDisabled_VA) == ecx)
	{
		eax = pad * 0x210u;
		f1 = -x87_round(fabs(FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA)));
	}
	else
		f1 = 0.0f;
	Entity_control_jetpack(entity_3) = (float)f1;
	if (ControllerItems_triggers(ControllerItemsDisabled_VA) == ecx)
	{
		eax = pad * 0x210u;
		f2 = x87_round(FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA)) - FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA)));
	}
	else
		f2 = 0.0f;
	Entity_control_sideways(entity_3) = (float)f2;
	if ((uint32_t)ControlsInvertFlight != ecx)
		Entity_control_jetpack(entity_3) = (float)-f1;
	ebx = pad * 0x210u;
	if (FLOAT_AT(ebx + vcPad_up_VA(vcPads_VA)) == 0.0f)
		PlayerGuardianSpeedUpHeld = ecx;
	if (FLOAT_AT(ebx + vcPad_down_VA(vcPads_VA)) == 0.0f)
		PlayerGuardianSpeedDownHeld = ecx;
	if (MEM32(ebx + vcPad_pressed_up_VA(vcPads_VA)) == ecx)
		eax = PlayerGuardianSpeedUpTime;
	else
	{
		eax = edi;
		PlayerGuardianSpeedUpTime = eax;
		PlayerGuardianSpeedUpHeld = 1u;
	}
	if (MEM32(ebx + vcPad_pressed_down_VA(vcPads_VA)) == ecx)
		ecx = PlayerGuardianSpeedDownTime;
	else
	{
		ecx = edi;
		PlayerGuardianSpeedDownTime = ecx;
		PlayerGuardianSpeedDownHeld = 1u;
	}
	if ((uint32_t)PlayerGuardianSpeedUpHeld != 0u && (eax == edi || edi - eax > 0x3E8u))
	{
		f0 = x87_round(f0 + 0.5);
		PlayerGuardianSpeedUpTime = edi;
		if (f0 > 1.0)
			f0 = 1.0;
	}
	if ((uint32_t)PlayerGuardianSpeedDownHeld != 0u && (ecx == edi || edi - ecx > 0x3E8u))
	{
		f0 = x87_round(f0 - 0.5);
		PlayerGuardianSpeedDownTime = edi;
		if (f0 < 0.0f)
			f0 = 0.0f;
	}
	player_handle_4 = saved_player_handle;
	Entity_control_forward(entity_3) = (float)f0;
	port = pad;
	player_3 = stack;
	player_4 = player_3;
	player_handle = player_handle_4;
	PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity_3);
	if (!(FLOAT_AT(entity_3 + 0x178u) > 0.0f))
	{
		ecx = MEM32(entity_3 + 0x20u);
		eax = 0u;
		MEM32(entity_3 + 0x2Cu) = 0u;
		if (ecx == 0x3DCCCCCDu)
			MEM32(entity_3 + 0x20u) = eax;
	}
	else
	{
		if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
			f0 = FLOAT_AT(ebx + vcPad_a_VA(vcPads_VA));
		else
			f0 = 0.0f;
		MEMF(entity_3 + 0x2Cu) = (float)f0;
		if (f0 == 0.0f)
		{
			if (MEM32(entity_3 + 0x20u) == 0x3DCCCCCDu)
				MEM32(entity_3 + 0x20u) = 0u;
		}
		else if (FLOAT_AT(entity_3 + 0x20u) == 0.0f)
			MEM32(entity_3 + 0x20u) = 0x3DCCCCCDu;
	}
	entity_2 = entity_3;
	PlayerKeepInsideHeight(entity_2);
	entity_4 = entity_3;
	player_4 = player_3;
	eax = PlayerKeepInsideBounds(player_4, entity_4);
	f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
	t2 = FLOAT_AT(entity_3 + 0xCu);
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t2, 0u);
	if (f0 >= t2)
	{
		target_handle = 3u;
		index = 2u;
		player_handle = player_handle_4;
		PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity_3);
	}
	return eax;
}

/* The fighter's pad: it always flies forward; the left stick turns and pitches (ControlsInvertFlight),
   the triggers strafe and roll (a full roll while A is held), A boosts and B locks several targets. The
   stick pulled down with both triggers makes it flip (entity flag 0x800, pitch_speed negated), during
   which the level's limits are not enforced. */
uint32_t PlayerFighterControls(uint32_t player_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, player_handle_3 = 0, port = 0;
	double f0 = 0, f1 = 0, hit_points = 0, t1 = 0, t2 = 0, t3 = 0, t4 = 0, t5 = 0, t6 = 0;

	player_handle_2 = player_handle;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	eax = Player_entity_handle(player_2);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity_2 = eax;
	}
	else
		entity_2 = GameObjectLastObject;
	pad = Player_pad(player_2);
	if (entity_2 != 0u)
	{
		hit_points = (double)Entity_hit_points(entity_2);
		t1 = 0.0f;
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(hit_points, t1, 0u);
		if (hit_points <= t1)
			return eax;
		entity = entity_2;
		eax = player_2;
		player_handle_3 = player_handle_2;
		PlayerControlsReadButtons(eax, player_handle_3, entity);
		if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
		{
			eax = pad * 0x210u;
			f0 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
			f1 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
		}
		else
		{
			f0 = 0.0f;
			f1 = 0.0f;
		}
		t2 = f1;
		Entity_control_sideways(entity_2) = (float)x87_round(f0 - t2);
		if (ControllerItems_left_x(ControllerItemsDisabled_VA) == 0u)
		{
			eax = pad * 0x210u;
			f0 = x87_round(fabs(FLOAT_AT(eax + vcPads_VA)) * FLOAT_AT(eax + vcPads_VA));
		}
		else
			f0 = 0.0f;
		Entity_turn(entity_2) = (float)f0;
		if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
		{
			ecx = pad * 0x210u;
			f0 = -x87_round(fabs(-FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			f0 = 0.0f;
		Entity_control_pitch(entity_2) = (float)f0;
		Entity_control_forward_BITS(entity_2) = 0x3F800000u;
		if ((uint32_t)ControlsInvertFlight != 0u)
			Entity_control_pitch(entity_2) = (float)-f0;
		port = pad;
		player_3 = player_2;
		player_handle = player_handle_2;
		PlayerControlsReadSecondTrigger(player_handle, player_3, port, &ignored_3, &entity_2);
		if (!(FLOAT_AT(entity_2 + 0x178u) > 0.0f))
			MEM32(entity_2 + 0x2Cu) = 0u;
		else if (ControllerItems_a(ControllerItemsDisabled_VA) == 0u)
			MEMF(entity_2 + 0x2Cu) = (float)(double)vcPad_a(vcPads(pad));
		else
			MEMF(entity_2 + 0x2Cu) = (float)0.0f;
		if (Player_flip_latch(player_2) == 0u)
		{
			entity = entity_2;
			PlayerKeepInsideHeight(entity);
			entity_3 = entity_2;
			player_3 = player_2;
			PlayerKeepInsideBounds(player_3, entity_3);
		}
		if (ControllerItems_a(ControllerItemsDisabled_VA) != 0u)
		{
			if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
			{
				eax = pad * 0x210u;
				f0 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
				f1 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
			}
			else
			{
				f0 = 0.0f;
				f1 = 0.0f;
			}
		}
		else
		{
			ecx = pad * 0x210u;
			if (!(FLOAT_AT(ecx + vcPad_a_VA(vcPads_VA)) > 0.0001f))
			{
				if (ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u)
				{
					eax = pad * 0x210u;
					f0 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
					f1 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
				}
				else
				{
					f0 = 0.0f;
					f1 = 0.0f;
				}
			}
			else
			{
				edx = ControllerItems_triggers(ControllerItemsDisabled_VA);
				if (edx != 0u || !(FLOAT_AT(ecx + vcPad_right_trigger_VA(vcPads_VA)) > 0.0001f))
				{
					f0 = 0.0f;
					if (edx != 0u)
						f1 = 0.0f;
					else if (!(FLOAT_AT(ecx + vcPad_left_trigger_VA(vcPads_VA)) > 0.0001f))
						f1 = 0.0f;
					else
						f1 = 1.0;
				}
				else
				{
					f0 = 1.0;
					if (!(FLOAT_AT(ecx + vcPad_left_trigger_VA(vcPads_VA)) > 0.0001f))
						f1 = 0.0f;
					else
						f1 = 1.0;
				}
			}
		}
		t3 = f1;
		MEMF(entity_2 + 0x68u) = (float)x87_round(f0 - t3);
		if (Player_flip_latch(player_2) == 0u)
		{
			if (ControllerItems_left_y(ControllerItemsDisabled_VA) == 0u)
			{
				ecx = pad * 0x210u;
				if (-x87_round(fabs(-FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) > 0.5 && ControllerItems_triggers(ControllerItemsDisabled_VA) == 0u && FLOAT_AT(ecx + vcPad_left_trigger_VA(vcPads_VA)) > 0.5 && FLOAT_AT(ecx + vcPad_right_trigger_VA(vcPads_VA)) > 0.5)
				{
					eax = 0x800u;
					if ((0x800u & MEM32(entity_2 + 4u)) == 0u)
					{
						Player_flip_latch(player_2) = 1u;
						f0 = x87_round(FLOAT_AT(entity_2 + 0x54u) * -1.0);
						MEM32(entity_2 + 4u) = MEM32(entity_2 + 4u) | eax;
						MEMF(entity_2 + 0x54u) = (float)f0;
					}
				}
			}
			eax = Player_flip_latch(player_2);
			if (eax == 0u)
				return eax;
		}
		eax = ControllerItems_left_y(ControllerItemsDisabled_VA);
		if (eax == 0u)
		{
			ecx = pad * 0x210u;
			f0 = -x87_round(fabs(-FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA)));
			t4 = 0.5;
			eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t4, 0u);
			if (f0 > t4)
			{
				eax = ControllerItems_triggers(ControllerItemsDisabled_VA);
				if (eax == 0u)
				{
					f0 = FLOAT_AT(ecx + vcPad_left_trigger_VA(vcPads_VA));
					t5 = 0.5;
					eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t5, 0u);
					if (f0 > t5)
					{
						f0 = FLOAT_AT(ecx + vcPad_right_trigger_VA(vcPads_VA));
						t6 = 0.5;
						eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t6, 0u);
						if (f0 > t6)
							return eax;
					}
				}
			}
		}
		Player_flip_latch(player_2) = 0u;
	}
	return eax;
}

/* The battloid's pad in a level without terrain: the left stick turns, and moves it up and down
   (ControlsInvertFlight), or forward and back while A is held, when A also pushes the jetpack; the
   triggers strafe. Keeps it inside the level's box. */
uint32_t PlayerBattloidNoTerrainControls(uint32_t player_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, index = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_4 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, target_handle = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, t2 = 0, t3 = 0;

	stack = player_handle;
	player_handle_2 = stack;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	eax = Player_entity_handle(player_3);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	if (entity == 0u)
		return eax;
	eax = player_3;
	player_handle_4 = stack;
	entity_2 = entity;
	player_handle_3 = player_handle_4;
	PlayerControlsReadButtons(eax, player_handle_3, entity_2);
	edx = 0u;
	t1 = Player_jetpack_latch(player_2);
	eax = ControllerItems_left_y(ControllerItemsDisabled_VA);
	if (t1 == 0u)
	{
		if (eax == edx)
		{
			ecx = pad * 0x210u;
			f0 = x87_round(fabs(FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			f0 = 0.0f;
		f0 = -f0;
		Entity_control_boost_BITS(entity) = 0x3F800000u;
		Entity_control_jetpack(entity) = (float)f0;
		if ((uint32_t)ControlsInvertFlight != edx)
			Entity_control_jetpack(entity) = (float)-f0;
	}
	else if (eax == edx)
	{
		eax = pad * 0x210u;
		Entity_control_forward(entity) = (float)x87_round(fabs(FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA)));
	}
	else
		Entity_control_forward(entity) = (float)0.0f;
	if (ControllerItems_triggers(ControllerItemsDisabled_VA) == edx)
	{
		eax = pad * 0x210u;
		f0 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
		f1 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
	}
	else
	{
		f0 = 0.0f;
		f1 = 0.0f;
	}
	t2 = f1;
	stack = float_to_bits((float)x87_round(f0 - t2));
	Entity_control_sideways_BITS(entity) = stack;
	if (ControllerItems_left_x(ControllerItemsDisabled_VA) == edx)
	{
		ecx = pad * 0x210u;
		f0 = x87_round(fabs(FLOAT_AT(ecx + vcPads_VA)) * FLOAT_AT(ecx + vcPads_VA));
	}
	else
		f0 = 0.0f;
	Entity_turn(entity) = (float)f0;
	if (!((double)Entity_boost_energy(entity) > 0.0f))
	{
		Player_jetpack_latch(player_2) = edx;
		Entity_control_jetpack_BITS(entity) = edx;
		Entity_control_boost_BITS(entity) = edx;
		entity_3 = entity;
		player_4 = player_2;
		eax = PlayerKeepInsideBounds(player_4, entity_3);
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t3 = (double)Entity_position(entity)[1];
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 >= t3)
		{
			target_handle = 1u;
			index = 2u;
			player_handle = player_handle_4;
			PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
		}
		return eax;
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == edx && (double)vcPad_a(vcPads(pad)) != 0.0f && (double)Entity_control_forward(entity) == 0.0f && x87_float(stack) == 0.0f)
		Player_jetpack_latch(player_2) = 1u;
	if (Player_jetpack_latch(player_2) != edx)
	{
		if (ControllerItems_a(ControllerItemsDisabled_VA) != edx)
			Player_jetpack_latch(player_2) = edx;
		else
		{
			ecx = pad * 0x210u;
			f0 = FLOAT_AT(ecx + vcPad_a_VA(vcPads_VA));
			ecx += 0x2BE17Cu;
			if (f0 == 0.0f)
			{
				Player_jetpack_latch(player_2) = edx;
				if (ControllerItems_a(ControllerItemsDisabled_VA) == edx)
					Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
				else
					Entity_control_boost(entity) = (float)0.0f;
				entity_3 = entity;
				player_4 = player_2;
				eax = PlayerKeepInsideBounds(player_4, entity_3);
				f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
				t3 = (double)Entity_position(entity)[1];
				eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
				if (f0 >= t3)
				{
					target_handle = 1u;
					index = 2u;
					player_handle = player_handle_4;
					PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
				}
				return eax;
			}
			Entity_control_jetpack_BITS(entity) = MEM32(ecx);
		}
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == edx)
	{
		Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
		entity_3 = entity;
		player_4 = player_2;
		eax = PlayerKeepInsideBounds(player_4, entity_3);
		f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
		t3 = (double)Entity_position(entity)[1];
		eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
		if (f0 >= t3)
		{
			target_handle = 1u;
			index = 2u;
			player_handle = player_handle_4;
			PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
		}
		return eax;
	}
	Entity_control_boost(entity) = (float)0.0f;
	entity_3 = entity;
	player_4 = player_2;
	eax = PlayerKeepInsideBounds(player_4, entity_3);
	f0 = x87_round((double)LevelBox_min_y(PlayerLevelBounds_VA) + 6e+01);
	t3 = (double)Entity_position(entity)[1];
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t3, 0u);
	if (f0 >= t3)
	{
		target_handle = 1u;
		index = 2u;
		player_handle = player_handle_4;
		PlayerRequestModeInControls(player_handle, index, target_handle, &eax, &entity);
	}
	return eax;
}

/* The pad of a battloid wearing the sumo pack in a level without terrain: as
   PlayerBattloidNoTerrainControls, with B locking several targets (PlayerControlsReadSecondTrigger). */
uint32_t PlayerSumoBattloidNoTerrainControls(uint32_t player_handle)
{
	uint32_t eax = 0, ecx = 0, edx = 0, entity = 0, entity_2 = 0, entity_3 = 0, entity_handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, pad = 0, player = 0, player_2 = 0, player_3 = 0, player_4 = 0, player_handle_2 = 0, player_handle_3 = 0, player_handle_4 = 0, port = 0;
	uint32_t stack = 0;
	uint32_t t1 = 0;
	double f0 = 0, f1 = 0, t2 = 0;

	stack = player_handle;
	player_handle_2 = stack;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_2 = player;
	}
	else
		player_2 = GameObjectLastObject;
	if (player_handle_2 != GameObjectLastHandle)
	{
		player_handle = player_handle_2;
		GameObjectFromHandle(player_handle, &player, &ignored, &ignored_2);
		player_3 = player;
	}
	else
		player_3 = GameObjectLastObject;
	eax = Player_entity_handle(player_3);
	if (eax != GameObjectLastHandle)
	{
		entity_handle = eax;
		GameObjectFromHandle(entity_handle, &eax, &ignored, &ignored_2);
		entity = eax;
	}
	else
		entity = GameObjectLastObject;
	pad = Player_pad(player_3);
	if (entity == 0u)
		return eax;
	eax = player_3;
	player_handle_4 = stack;
	entity_2 = entity;
	player_handle_3 = player_handle_4;
	PlayerControlsReadButtons(eax, player_handle_3, entity_2);
	edx = 0u;
	t1 = Player_jetpack_latch(player_2);
	eax = ControllerItems_left_y(ControllerItemsDisabled_VA);
	if (t1 == 0u)
	{
		if (eax == edx)
		{
			ecx = pad * 0x210u;
			f0 = x87_round(fabs(FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(ecx + vcPad_left_y_VA(vcPads_VA)));
		}
		else
			f0 = 0.0f;
		f0 = -f0;
		Entity_control_boost_BITS(entity) = 0x3F800000u;
		Entity_control_jetpack(entity) = (float)f0;
		if ((uint32_t)ControlsInvertFlight != edx)
			Entity_control_jetpack(entity) = (float)-f0;
	}
	else if (eax == edx)
	{
		eax = pad * 0x210u;
		Entity_control_forward(entity) = (float)x87_round(fabs(FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA))) * FLOAT_AT(eax + vcPad_left_y_VA(vcPads_VA)));
	}
	else
		Entity_control_forward(entity) = (float)0.0f;
	if (ControllerItems_triggers(ControllerItemsDisabled_VA) == edx)
	{
		eax = pad * 0x210u;
		f0 = FLOAT_AT(eax + vcPad_right_trigger_VA(vcPads_VA));
		f1 = FLOAT_AT(eax + vcPad_left_trigger_VA(vcPads_VA));
	}
	else
	{
		f0 = 0.0f;
		f1 = 0.0f;
	}
	t2 = f1;
	stack = float_to_bits((float)x87_round(f0 - t2));
	Entity_control_sideways_BITS(entity) = stack;
	if (ControllerItems_left_x(ControllerItemsDisabled_VA) == edx)
	{
		ecx = pad * 0x210u;
		f0 = x87_round(fabs(FLOAT_AT(ecx + vcPads_VA)) * FLOAT_AT(ecx + vcPads_VA));
	}
	else
		f0 = 0.0f;
	Entity_turn(entity) = (float)f0;
	if (!((double)Entity_boost_energy(entity) > 0.0f))
	{
		Player_jetpack_latch(player_2) = edx;
		Entity_control_jetpack_BITS(entity) = edx;
		Entity_control_boost_BITS(entity) = edx;
		port = pad;
		player_4 = player_2;
		player_handle = player_handle_4;
		PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
		entity_3 = entity;
		player_4 = player_2;
		eax = PlayerKeepInsideBounds(player_4, entity_3);
		return eax;
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == edx && (double)vcPad_a(vcPads(pad)) != 0.0f && (double)Entity_control_forward(entity) == 0.0f && x87_float(stack) == 0.0f)
		Player_jetpack_latch(player_2) = 1u;
	if (Player_jetpack_latch(player_2) != edx)
	{
		if (ControllerItems_a(ControllerItemsDisabled_VA) != edx)
			Player_jetpack_latch(player_2) = edx;
		else
		{
			ecx = pad * 0x210u;
			f0 = FLOAT_AT(ecx + vcPad_a_VA(vcPads_VA));
			ecx += 0x2BE17Cu;
			if (f0 == 0.0f)
			{
				Player_jetpack_latch(player_2) = edx;
				if (ControllerItems_a(ControllerItemsDisabled_VA) == edx)
					Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
				else
					Entity_control_boost(entity) = (float)0.0f;
				port = pad;
				player_4 = player_2;
				player_handle = player_handle_4;
				PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
				entity_3 = entity;
				player_4 = player_2;
				eax = PlayerKeepInsideBounds(player_4, entity_3);
				return eax;
			}
			Entity_control_jetpack_BITS(entity) = MEM32(ecx);
		}
	}
	if (ControllerItems_a(ControllerItemsDisabled_VA) == edx)
	{
		Entity_control_boost(entity) = (float)(double)vcPad_a(vcPads(pad));
		port = pad;
		player_4 = player_2;
		player_handle = player_handle_4;
		PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
		entity_3 = entity;
		player_4 = player_2;
		eax = PlayerKeepInsideBounds(player_4, entity_3);
		return eax;
	}
	Entity_control_boost(entity) = (float)0.0f;
	port = pad;
	player_4 = player_2;
	player_handle = player_handle_4;
	PlayerControlsReadSecondTrigger(player_handle, player_4, port, &ignored_3, &entity);
	entity_3 = entity;
	player_4 = player_2;
	eax = PlayerKeepInsideBounds(player_4, entity_3);
	return eax;
}

/* A Player's update, every frame (its GameObjectEntry's update, set by PlayerStateMachineInit): while
   its entity's flag 0x2000 is on, a sound of the set at 0x1EB398 every 165 ms; with two players, once
   its +0x3B8's time has passed, its entity's model's scene flag 0x10 off; with one player and
   DEATHGRIP's cheat (Cheats' 0x4000), once its entity's first target locked on (the entity's +0x1A8) has
   stayed the same for 250 ms, X on its pad (unless ControllerItemsDisabled has it off) sends that target
   a damage of 100000. With its entity gone, its +0x3A0 becomes PlayerIdleControls. */
uint32_t Player_Update(uint32_t ebp, uint32_t entry, uint32_t player, uint32_t time)
{
	uint32_t arg5 = 0, clear = 0, data = 0, data_size = 0, eax = 0, ebx = 0, ecx = 0, edi = 0, edx = 0, entity_handle = 0, esi = 0, handle = 0, ignored = 0, ignored_2 = 0, list = 0, mask = 0, message_id = 0, player_2 = 0, player_handle = 0, position = 0, receiver = 0, sender = 0, set = 0, sound_handle = 0;
	uint32_t stack = 0, saved_time = 0, saved_player = 0;
	double f0 = 0, t1 = 0;

	g_esp = g_esp - 0x28u;
	saved_player = player;
	saved_time = time;
	ecx = GameObjectLastHandle;
	esi = MEM32(entry);
	if (esi != ecx)
	{
		handle = esi;
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		ecx = GameObjectLastHandle;
		edi = GameObjectLastObject;
	}
	else
	{
		edi = GameObjectLastObject;
		eax = edi;
	}
	if (MEM32(eax + 0x44u) != ecx)
	{
		if (esi != ecx)
		{
			handle = esi;
			GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		}
		else
			eax = edi;
		handle = MEM32(eax + 0x44u);
		GameObjectFromHandle(handle, &eax, &ignored, &ignored_2);
		edi = eax;
	}
	player_handle = esi;
	eax = PlayerUpdateAiming(ebp, player_handle);
	if (edi == 0u)
	{
		MEM32(saved_player + 0x3A0u) = 0x3F980u;
		g_esp = g_esp + 0x28u;
		return eax;
	}
	eax = MEM32(edi + 4u);
	player_2 = saved_player;
	ebx = saved_time;
	if (((eax >> 8) & 0x20u) != 0u && Player_no_ammo_sound_time(player_2) + 0xA5u < ebx)
	{
		stack = edi + 8u;
		list = PlayerNoAmmoSounds_VA;
		eax = vcObjectListGetNext(list);
		sound_handle = eax;
		position = stack;
		eax = vcSoundPlayAtPoint(sound_handle, position);
		Player_no_ammo_sound_time(player_2) = ebx;
	}
	if (PlayerCount > 1)
	{
		eax = Player_respawn_flag_until(player_2);
		if (eax != 0u && eax < ebx)
		{
			clear = 0x10u;
			set = 0u;
			handle = MEM32(edi + 0x194u);
			x86_call(vcSceneObjectChangeFlags_entry, 0x00040A71u, 3, handle, set, clear);
			eax = g_eax;
			ignored = g_ecx;
			ignored_2 = g_edx;
			Player_respawn_flag_until(player_2) = 0u;
		}
	}
	if (PlayerCount >= 2)
	{
		g_esp = g_esp + 0x28u;
		return eax;
	}
	mask = 0x4000u;
	eax = CheatIsOn(mask);
	if (eax == 0u)
	{
		g_esp = g_esp + 0x28u;
		return eax;
	}
	edx = MEM32(edi + 0x1A8u);
	if (edx == 0u || edx != Player_cheat_target(player_2))
	{
		Player_cheat_target(player_2) = edx;
		Player_cheat_target_time(player_2) = ebx + 0xFAu;
		g_esp = g_esp + 0x28u;
		return eax;
	}
	if (ebx <= Player_cheat_target_time(player_2))
	{
		g_esp = g_esp + 0x28u;
		return eax;
	}
	eax = ControllerItems_x(ControllerItemsDisabled_VA);
	if (eax != 0u)
	{
		g_esp = g_esp + 0x28u;
		return eax;
	}
	eax = Player_pad(player_2) * 0x210u;
	f0 = FLOAT_AT(eax + vcPad_x_VA(vcPads_VA));
	t1 = 0.0f;
	eax = (eax & ~0xFFFFu) | (uint16_t)x87_status(f0, t1, 0u);
	if (f0 == t1)
	{
		g_esp = g_esp + 0x28u;
		return eax;
	}
	x86_rep_stos32(g_esp, 0u, 0xAu);
	entity_handle = Player_entity_handle(player_2);
	data_size = 0x28u;
	data = g_esp;
	receiver = edx;
	sender = 0u;
	message_id = 0xF001u;
	MEM32(g_esp) = 1u;
	MEM32(g_esp + 4u) = entity_handle;
	MEM32(g_esp + 8u) = 0x47C35000u;
	arg5 = 0u;
	GameObjectSendMessage(message_id, sender, receiver, data, data_size, arg5, &eax, &ignored, &ignored_2, &player_2);
	g_esp = g_esp + 0x28u;
	return eax;
}

/* Sets up a new Player from its creation record, with no unit or controls yet, and takes the level's
   bounds into PlayerLevelBounds. */
void PlayerStateMachineInit(uint32_t player_object, uint32_t start, uint32_t entry, uint32_t time)
{
	uint32_t bounds_inset_a = 0, bounds_inset_b = 0, bounds_out = 0, game_object_entry = 0, handle = 0, level_handle = 0;
	uint32_t saved_time = 0;

	saved_time = time;
	game_object_entry = entry;
	Player_read_pad(player_object) = 0u;
	Player_entity_handle(player_object) = 0u;
	Player_controls(player_object) = 0u;
	Player_pad(player_object) = MEM32(start);
	x86_rep_movs32(player_object, start + 4u, 0x11u);
	Player_lock_stick_held(player_object) = 0u;
	Player_no_unit_time(player_object) = 0u;
	Player_respawn_flag_until(player_object) = 0u;
	Player_sniper_zoom_BITS(player_object) = 0x3E99999Au;
	Player_jetpack_latch(player_object) = 0u;
	Player_flip_latch(player_object) = 0u;
	MEM32(player_object + 0x3B0u) = 0u;
	Player_start_mode(player_object) = 0u;
	Player_start_unit(player_object) = 0x1Cu;
	Player_no_ammo_sound_time(player_object) = saved_time;
	Player_bounds_bits(player_object) = 0u;
	Player_cheat_target(player_object) = 0u;
	Player_cheat_target_time(player_object) = 0u;
	bounds_out = PlayerLevelBounds_VA;
	level_handle = LevelInPlay;
	LevelGetBounds(level_handle, bounds_out);
	bounds_inset_b = 0u;
	bounds_inset_a = PlayerBoundsMargin_VA;
	handle = LevelInPlay;
	vcObjectCacheResolveFields(handle, bounds_inset_a, bounds_inset_b);
	GameObjectEntry_update(game_object_entry) = 0x409A0u;
	GameObjectEntry_timer(game_object_entry) = -1;
}

/* Gives a player a set of controls: stores controls and the read_pad function for it and puts the view
   in the camera mode that goes with it; with no controls and while turning into or out of sniper it also
   clears the unit's controls. */
void PlayerSetControls(uint32_t player_handle, uint32_t ecx, uint32_t ebx, uint32_t ebp, uint32_t edi)
{
	uint32_t eax = 0, ecx_2 = 0, entity_handle = 0, handle = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, mode = 0, player = 0, player_2 = 0, player_3 = 0, player_handle_2 = 0, view = 0;
	uint32_t stack = 0, stack_C = 0;

	player = ecx;
	if (player_handle != GameObjectLastHandle)
	{
		handle = player_handle;
		GameObjectFromHandle(handle, &ignored, &ignored_2, &ignored_3);
	}
	eax = MEM32(ebx);
	if (eax > 0xAu)
	{
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	}
	switch (eax)
	{
	case 0:
		Player_read_pad(player) = 0x3F980u;
		ecx_2 = GameObjectLastHandle;
		if (edi != ecx_2)
		{
			player_handle_2 = edi;
			GameObjectFromHandle(player_handle_2, &player_2, &ignored_2, &ignored_3);
			ecx_2 = GameObjectLastHandle;
			player_3 = GameObjectLastObject;
		}
		else
		{
			player_3 = GameObjectLastObject;
			player_2 = player_3;
		}
		if (Player_entity_handle(player_2) == ecx_2)
		{
			eax = player_3;
			ecx_2 = 0u;
			if (eax == 0u)
			{
				MEM32(player + 0x48u) = MEM32(ebx);
				return;
			}
			MEM32(eax + 0x28u) = ecx_2;
			MEM32(eax + 0x20u) = ecx_2;
			MEM32(eax + 0x24u) = ecx_2;
			MEM32(eax + 0x2Cu) = ecx_2;
			MEM32(eax + 0x60u) = ecx_2;
			MEM32(eax + 0x68u) = ecx_2;
			MEM32(eax + 0x64u) = ecx_2;
			Player_controls(player) = MEM32(ebx);
			return;
		}
		if (edi != ecx_2)
		{
			player_handle_2 = edi;
			GameObjectFromHandle(player_handle_2, &player_2, &ignored_2, &ignored_3);
		}
		else
			player_2 = player_3;
		entity_handle = Player_entity_handle(player_2);
		GameObjectFromHandle(entity_handle, &eax, &ignored_2, &ignored_3);
		ecx_2 = 0u;
		if (eax == 0u)
		{
			MEM32(player + 0x48u) = MEM32(ebx);
			return;
		}
		MEM32(eax + 0x28u) = ecx_2;
		MEM32(eax + 0x20u) = ecx_2;
		MEM32(eax + 0x24u) = ecx_2;
		MEM32(eax + 0x2Cu) = ecx_2;
		MEM32(eax + 0x60u) = ecx_2;
		MEM32(eax + 0x68u) = ecx_2;
		MEM32(eax + 0x64u) = ecx_2;
		Player_controls(player) = MEM32(ebx);
		return;
	case 1:
		mode = 0u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x3FA30u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 6:
		mode = 0u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x3FC80u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 7:
		mode = 0u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x404D0u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 8:
		mode = 0u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x40740u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 3:
		mode = 0u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x3FEA0u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 4:
		mode = 0u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x40190u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 5:
		mode = 3u;
		view = player + 0x50u;
		Player_read_pad(player) = 0x3DDE0u;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		PlayerSniperEnter(ebp, player);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 9:
		Player_read_pad(player) = 0x3F980u;
		ecx_2 = GameObjectLastHandle;
		if (edi != ecx_2)
		{
			player_handle_2 = edi;
			GameObjectFromHandle(player_handle_2, &player_2, &ignored_2, &ignored_3);
			ecx_2 = GameObjectLastHandle;
			player_3 = GameObjectLastObject;
		}
		else
		{
			player_3 = GameObjectLastObject;
			player_2 = player_3;
		}
		if (Player_entity_handle(player_2) != ecx_2)
		{
			if (edi != ecx_2)
			{
				player_handle_2 = edi;
				GameObjectFromHandle(player_handle_2, &player_2, &ignored_2, &ignored_3);
			}
			else
				player_2 = player_3;
			entity_handle = Player_entity_handle(player_2);
			GameObjectFromHandle(entity_handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = player_3;
		ecx_2 = 0u;
		if (eax == 0u)
		{
			MEM32(player + 0x48u) = MEM32(ebx);
			return;
		}
		MEM32(eax + 0x28u) = ecx_2;
		MEM32(eax + 0x20u) = ecx_2;
		MEM32(eax + 0x24u) = ecx_2;
		MEM32(eax + 0x2Cu) = ecx_2;
		MEM32(eax + 0x60u) = ecx_2;
		MEM32(eax + 0x68u) = ecx_2;
		MEM32(eax + 0x64u) = ecx_2;
		stack = 4u;
		stack_C = player + 0x50u;
		view = stack_C;
		mode = stack;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		PlayerViewStartSniperTurn(player);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 10:
		Player_read_pad(player) = 0x3F980u;
		ecx_2 = GameObjectLastHandle;
		if (edi != ecx_2)
		{
			player_handle_2 = edi;
			GameObjectFromHandle(player_handle_2, &player_2, &ignored_2, &ignored_3);
			ecx_2 = GameObjectLastHandle;
			player_3 = GameObjectLastObject;
		}
		else
		{
			player_3 = GameObjectLastObject;
			player_2 = player_3;
		}
		if (Player_entity_handle(player_2) != ecx_2)
		{
			if (edi != ecx_2)
			{
				player_handle_2 = edi;
				GameObjectFromHandle(player_handle_2, &player_2, &ignored_2, &ignored_3);
			}
			else
				player_2 = player_3;
			entity_handle = Player_entity_handle(player_2);
			GameObjectFromHandle(entity_handle, &eax, &ignored_2, &ignored_3);
		}
		else
			eax = player_3;
		ecx_2 = 0u;
		if (eax == 0u)
		{
			MEM32(player + 0x48u) = MEM32(ebx);
			return;
		}
		stack = 5u;
		MEM32(eax + 0x28u) = ecx_2;
		MEM32(eax + 0x20u) = ecx_2;
		MEM32(eax + 0x24u) = ecx_2;
		MEM32(eax + 0x2Cu) = ecx_2;
		MEM32(eax + 0x60u) = ecx_2;
		MEM32(eax + 0x68u) = ecx_2;
		MEM32(eax + 0x64u) = ecx_2;
		stack_C = player + 0x50u;
		view = stack_C;
		mode = stack;
		PlayerCameraSetMode(view, mode, &ignored, &ebx, &ebp, &player, &edi);
		PlayerViewStartSniperTurn(player);
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	case 2:
		MEM32(player + 0x48u) = MEM32(ebx);
		return;
	}
}

/* The Player type's state machine: how its objects answer each message in each state
   (GameObjectDeliver). Hands back whether one was answered. */
uint32_t Player_StateMachine(uint32_t ebp, uint32_t esi, uint32_t entry, uint32_t object, uint32_t state, uint32_t message, uint32_t data, uint32_t time)
{
	uint32_t arg5 = 0, data_2 = 0, data_3 = 0, data_4 = 0, data_size = 0, eax = 0, entity = 0, entity_handle = 0, entity_handle_2 = 0, entity_handle_3 = 0, game_object_entry = 0, game_object_entry_2 = 0, game_object_message = 0, handle = 0, id = 0, ignored = 0, ignored_2 = 0, ignored_3 = 0, message_id = 0, player = 0, player_2 = 0, sender = 0, sender_2 = 0, start = 0, time_2 = 0, view = 0;
	uint32_t saved_data = 0;

	saved_data = data;
	game_object_entry = entry;
	game_object_message = message;
	sender = GameObjectMessage_sender(game_object_message);
	handle = GameObjectEntry_handle(game_object_entry);
	if (state != 0x7FFFu)
	{
		eax = 0u;
		return eax;
	}
	id = GameObjectMessage_id(game_object_message);
	if (id == 0xFFFFu)
	{
		eax = 1u;
		return eax;
	}
	if (id != 0xFFF9u)
	{
		if (id == 0xFFFAu)
		{
			entity_handle_3 = Player_entity_handle(object);
			GameObjectDestroy(entity_handle_3, &ignored, &ignored_2, &ignored_3);
			TargetListRequestRebuild();
			eax = 1u;
			return eax;
		}
		if (id == 0xFFFEu)
		{
			view = object + 0x50u;
			PlayerViewDestroy(game_object_entry, view);
			eax = 1u;
			return eax;
		}
		if (id == 0x3E8u)
		{
			data_3 = data;
			player = object;
			PlayerSetControls(sender, player, data_3, ebp, handle);
			eax = 1u;
			return eax;
		}
		if (id == 0xF003u)
		{
			entity_handle = Player_entity_handle(object);
			if (entity_handle == 0u)
			{
				eax = 1u;
				return eax;
			}
			data_2 = data;
			data_size = 0x30u;
			data_4 = data_2;
			entity_handle_2 = entity_handle;
			sender_2 = handle;
			message_id = 0xF003u;
			arg5 = 0u;
			GameObjectSendMessage(message_id, sender_2, entity_handle_2, data_4, data_size, arg5, &ignored, &ignored_2, &ignored_3, &esi);
			eax = 1u;
			return eax;
		}
		if (id != 0xF006u)
		{
			eax = 0u;
			return eax;
		}
		entity_handle = Player_entity_handle(object);
		if (entity_handle != GameObjectLastHandle)
		{
			entity_handle_3 = entity_handle;
			GameObjectFromHandle(entity_handle_3, &entity, &ignored_2, &ignored_3);
		}
		else
			entity = GameObjectLastObject;
		if (entity != 0u)
			MEM32(saved_data) = Entity_model(entity);
		eax = 1u;
		return eax;
	}
	start = data;
	time_2 = time;
	player_2 = object;
	game_object_entry_2 = game_object_entry;
	PlayerStateMachineInit(player_2, start, game_object_entry_2, time_2);
	eax = 1u;
	return eax;
}

/* Registers the Player type (Player 0): fills its GameObjectType and stores it in its family. */
void Player_Register(uint32_t family)
{
	GameObjectType_size(PlayerType_VA) = 0x40Cu;
	GameObjectType_startup(PlayerType_VA) = 0x3E770u;
	GameObjectType_shutdown(PlayerType_VA) = 0x3E810u;
	GameObjectType_state_machine(PlayerType_VA) = 0x40EE0u;
	GameObjectType_load(PlayerType_VA) = 0x3E6B0u;
	GameObjectType_collect(PlayerType_VA) = 0x147480u;
	GameObjectType_version(PlayerType_VA) = 3u;
	GameObjectType_flags(PlayerType_VA) = 1u;
	GameObjectFamily_types(family)[0] = PlayerType_VA;
}

/* The tail of Player_Register, entered at its second instruction (0x41024, after the load of the family
   from the stack): fills the Player type's GameObjectType and hangs it in the family's table. Nothing
   calls it: a data word that happens to hold its address is all that mentions it. */
void Player_RegisterTail(uint32_t family)
{
	GameObjectType_size(PlayerType_VA) = 0x40Cu;
	GameObjectType_startup(PlayerType_VA) = 0x3E770u;
	GameObjectType_shutdown(PlayerType_VA) = 0x3E810u;
	GameObjectType_state_machine(PlayerType_VA) = 0x40EE0u;
	GameObjectType_load(PlayerType_VA) = 0x3E6B0u;
	GameObjectType_collect(PlayerType_VA) = 0x147480u;
	GameObjectType_version(PlayerType_VA) = 3u;
	GameObjectType_flags(PlayerType_VA) = 1u;
	GameObjectFamily_types(family)[0] = PlayerType_VA;
}

void PlayerFamilyInit_entry(void)
{
	PlayerFamilyInit();
	g_esp += 4u;
}

void PlayerSetUnitHandle_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerSetUnitHandle(ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerReadPad_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerReadPad(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRenderView_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	PlayerRenderView(ARG32(0), &eax_out, &edx_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerCameraUpdateByHandle_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	PlayerCameraUpdateByHandle(g_edi, ARG32(0), &eax_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerCreateFromFile_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerCreateFromFile(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerSetupUnit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerSetupUnit(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerUnitObjectsRelease_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerUnitObjectsRelease();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerControlsOnSet_entry(void)
{
	PlayerControlsOnSet(ARG32(0));
	g_esp += 4u;
}

void PlayerControlsOnSetReturn_entry(void)
{
	PlayerControlsOnSetReturn();
	g_esp += 4u;
}

void CameraSwingForAngle_entry(void)
{
	x87_push(CameraSwingForAngle(ARG32(0), ARG32(1), ARG32(4)));
	g_esp += 4u;
}

void PlayerViewDestroy_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerViewDestroy(g_edx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerViewRender_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	PlayerViewRender(g_edi, ARG32(0), &eax_out, &edx_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerViewSetFieldOfView_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebp_out = g_ebp;
	PlayerViewSetFieldOfView(ARG32(0), ARG32(1), &eax_out, &ebp_out);
	g_eax = eax_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerViewSetGunTilt_entry(void)
{
	g_eax = PlayerViewSetGunTilt(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void CameraUpdateHistoryAndSmoothing_entry(void)
{
	CameraUpdateHistoryAndSmoothing(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerCameraSetMode_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	uint32_t esi_out = g_esi;
	uint32_t edi_out = g_edi;
	PlayerCameraSetMode(ARG32(0), ARG32(1), &eax_out, &ebx_out, &ebp_out, &esi_out, &edi_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esi = esi_out;
	g_edi = edi_out;
	g_esp += 4u;
}

void PlayerCameraUpdate_entry(void)
{
	uint32_t esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	uint32_t ebp_out = g_ebp;
	PlayerCameraUpdate(g_edi, ARG32(0), &eax_out, &ebx_out, &ebp_out);
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_ebp = ebp_out;
	g_esp += 4u;
}

void PlayerCameraCreate_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerCameraCreate(g_edx, ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void ControllerItemsDisabledClear_entry(void)
{
	g_eax = ControllerItemsDisabledClear();
	g_esp += 4u;
}

void PadCountOpenPorts_entry(void)
{
	g_eax = PadCountOpenPorts();
	g_esp += 4u;
}

void PadGetNthOpenPort_entry(void)
{
	g_eax = PadGetNthOpenPort(ARG32(0));
	g_esp += 4u;
}

void AnyPadStartOrAPressed_entry(void)
{
	g_eax = AnyPadStartOrAPressed(ARG32(0));
	g_esp += 4u;
}

void SniperModelsClear_entry(void)
{
	g_eax = SniperModelsClear(ARG32(0));
	g_esp += 4u;
}

void SniperModelsAdd_entry(void)
{
	SniperModelsAdd(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SniperModelsAddTail_entry(void)
{
	g_eax = SniperModelsAddTail(g_eax, g_ecx, g_edx);
	g_esp += 4u;
}

void SniperModelsRemove_entry(void)
{
	g_ebx = SniperModelsRemove(g_ebx, ARG32(0), ARG32(1));
	g_esp += 4u;
}

void SniperModelsSetVisible_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t edx_out = g_edx;
	SniperModelsSetVisible(ARG32(0), ARG32(1), &eax_out, &edx_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_edx = edx_out;
	g_esp += 4u;
}

void PlayerHitsAdd_entry(void)
{
	PlayerHitsAdd(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PlayerTimerSetText_entry(void)
{
	uint32_t eax_out = g_eax;
	uint32_t ebx_out = g_ebx;
	PlayerTimerSetText(ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), &eax_out, &ebx_out);
	g_eax = eax_out;
	g_ebx = ebx_out;
	g_esp += 4u;
}

void PlayerTimerSetVisible_entry(void)
{
	PlayerTimerSetVisible(ARG32(0), ARG32(1));
	g_esp += 4u;
}

void PlayerUpdateLockOnTarget_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerUpdateLockOnTarget(ARG32(0), ARG32(1));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerPadCheck_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerPadCheck();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRequestModeChange_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	PlayerRequestModeChange(g_ecx, ARG32(0), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void PlayerSniperEnter_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerSniperEnter(g_ebp, g_esi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerViewStartSniperTurn_entry(void)
{
	PlayerViewStartSniperTurn(g_esi);
	g_esp += 4u;
}

void StatsSetPadPresses_entry(void)
{
	g_eax = StatsSetPadPresses(g_eax);
	g_esp += 4u;
}

void PlayerKeepInsideHeight_entry(void)
{
	g_eax = PlayerKeepInsideHeight(ARG32(0));
	g_esp += 4u;
}

void PlayerKeepInsideBounds_entry(void)
{
	g_eax = PlayerKeepInsideBounds(ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PlayerControlsReadSecondTrigger_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, edi_kept = g_edi;
	uint32_t eax_out = g_eax;
	uint32_t esi_out = g_esi;
	PlayerControlsReadSecondTrigger(ARG32(0), ARG32(1), ARG32(2), &eax_out, &esi_out);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_edi = edi_kept;
	g_eax = eax_out;
	g_esi = esi_out;
	g_esp += 4u;
}

void PlayerSniperControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerSniperControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_Load_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Player_Load(ARG32(0), ARG32(1), ARG32(3));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_Startup_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Player_Startup();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_Shutdown_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Player_Shutdown();
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_ShutdownReturn_entry(void)
{
	g_eax = Player_ShutdownReturn(g_eax);
	g_esp += 4u;
}

void PlayerGetStartingUnit_entry(void)
{
	g_eax = PlayerGetStartingUnit(ARG32(0), ARG32(1), ARG32(2));
	g_esp += 4u;
}

void PlayerGetStartSpeed_entry(void)
{
	x87_push(PlayerGetStartSpeed(ARG32(0)));
	g_esp += 4u;
}

void PlayerControlsReadButtons_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerControlsReadButtons(g_eax, g_ecx, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerRespawnUnit_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerRespawnUnit(g_eax, g_ebx, g_ebp, g_esi, g_edi, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerIdleControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerIdleControls(g_ebx, g_ebp, ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerBattloidControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerBattloidControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerSumoBattloidControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerSumoBattloidControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerGuardianControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerGuardianControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerFighterControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerFighterControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerBattloidNoTerrainControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerBattloidNoTerrainControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerSumoBattloidNoTerrainControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = PlayerSumoBattloidNoTerrainControls(ARG32(0));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_Update_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Player_Update(g_ebp, ARG32(0), ARG32(1), ARG32(2));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void PlayerStateMachineInit_entry(void)
{
	PlayerStateMachineInit(g_eax, g_ecx, ARG32(0), ARG32(2));
	g_esp += 4u;
}

void PlayerSetControls_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	PlayerSetControls(g_eax, g_ecx, g_ebx, g_ebp, g_edi);
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_StateMachine_entry(void)
{
	uint32_t ebx_kept = g_ebx, ebp_kept = g_ebp, esi_kept = g_esi, edi_kept = g_edi;
	g_eax = Player_StateMachine(g_ebp, g_esi, ARG32(0), ARG32(1), ARG32(2), ARG32(3), ARG32(4), ARG32(5));
	g_ebx = ebx_kept;
	g_ebp = ebp_kept;
	g_esi = esi_kept;
	g_edi = edi_kept;
	g_esp += 4u;
}

void Player_Register_entry(void)
{
	Player_Register(ARG32(0));
	g_esp += 4u;
}

void Player_RegisterTail_entry(void)
{
	Player_RegisterTail(g_eax);
	g_esp += 4u;
}
